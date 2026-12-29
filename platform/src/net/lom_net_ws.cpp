#include "lom_net_transport.h"

#include <arpa/inet.h>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string>
#include <vector>

namespace {
int fd = -1;
bool upgraded;
uint32_t masks = 0x6c6f6d73;
std::vector<uint8_t> in, out;

void ws_close()
{
    if (fd >= 0)
        close(fd);
    fd = -1;
    upgraded = false;
    in.clear();
    out.clear();
}

int flush()
{
    while (!out.empty()) {
        ssize_t n = ::send(fd, out.data(), out.size(), 0);
        if (n < 0)
            return errno == EAGAIN || errno == EINTR;
        out.erase(out.begin(), out.begin() + n);
    }
    return 1;
}

void frame(int opcode, const uint8_t *head, size_t head_size, const uint8_t *data, size_t size)
{
    size_t n = head_size + size;
    uint8_t mask[4];
    masks ^= masks << 13;
    masks ^= masks >> 17;
    masks ^= masks << 5;
    for (int i = 0; i < 4; i++)
        mask[i] = uint8_t(masks >> (8 * i));
    out.push_back(uint8_t(0x80 | opcode));
    if (n < 126) {
        out.push_back(uint8_t(0x80 | n));
    } else if (n < 65536) {
        out.insert(out.end(), {uint8_t(0x80 | 126), uint8_t(n >> 8), uint8_t(n)});
    } else {
        out.push_back(0x80 | 127);
        for (int shift = 56; shift >= 0; shift -= 8)
            out.push_back(uint8_t(uint64_t(n) >> shift));
    }
    out.insert(out.end(), mask, mask + 4);
    for (size_t i = 0; i < n; i++)
        out.push_back(uint8_t((i < head_size ? head[i] : data[i - head_size]) ^ mask[i & 3]));
}

int ws_send(int type, const uint8_t *data, size_t size)
{
    if (fd < 0 || size > LOM_NET_MAX_PAYLOAD)
        return 0;
    uint8_t t = uint8_t(type);
    frame(2, &t, 1, data, size);
    return upgraded ? flush() : 1;
}

int ws_open(const char *service, const char *room, int seat, const char *token, int move)
{
    ws_close();
    char host[128], port[8];
    if (std::sscanf(service, "ws://%127[^:/]:%7[0-9]", host, port) != 2)
        return 0;
    for (const char *p = room; *p; p++)
        if (*p < 'A' || *p > 'Z' || p - room >= 8)
            return 0;
    addrinfo hints{}, *list = nullptr;
    hints.ai_socktype = SOCK_STREAM;
    if (getaddrinfo(host, port, &hints, &list) != 0)
        return 0;
    for (addrinfo *a = list; a && fd < 0; a = a->ai_next) {
        fd = socket(a->ai_family, a->ai_socktype, a->ai_protocol);
        if (fd >= 0 && connect(fd, a->ai_addr, a->ai_addrlen) != 0) {
            close(fd);
            fd = -1;
        }
    }
    freeaddrinfo(list);
    if (fd < 0)
        return 0;
    int one = 1;
    setsockopt(fd, SOL_SOCKET, SO_NOSIGPIPE, &one, sizeof one);
    char request[512];
    int n = std::snprintf(request, sizeof request,
                          "GET /v1/room/%s?seat=%d&t=%s%s HTTP/1.1\r\nHost: %s:%s\r\nUpgrade: websocket\r\nConnection: Upgrade\r\n"
                          "Sec-WebSocket-Key: bG9tc2UtbmV0cGxheS0wMQ==\r\nSec-WebSocket-Version: 13\r\n\r\n",
                          room, seat, token, move ? "&move=1" : "", host, port);
    if (::send(fd, request, n, 0) != n) {
        ws_close();
        return 0;
    }
    fcntl(fd, F_SETFL, O_NONBLOCK);
    return 1;
}

int ws_poll(lom_net_on_message on_message)
{
    if (fd < 0 || (upgraded && !flush()))
        return 0;
    bool ended = false;
    for (;;) {
        uint8_t buf[65536];
        ssize_t n = recv(fd, buf, sizeof buf, 0);
        ended = n == 0 || (n < 0 && errno != EAGAIN && errno != EINTR);
        if (n <= 0)
            break;
        in.insert(in.end(), buf, buf + n);
        if (in.size() > 2u * LOM_NET_MAX_PAYLOAD + 65536)
            return 0;
    }
    if (!upgraded) {
        std::string head(in.begin(), in.end());
        size_t end = head.find("\r\n\r\n");
        if (end == std::string::npos)
            return !ended && head.size() < 4096;
        if (head.compare(0, 12, "HTTP/1.1 426") == 0)
            std::fprintf(stderr, "netplay: please update openlom to play online\n");
        if (head.compare(0, 12, "HTTP/1.1 101") != 0)
            return 0;
        in.erase(in.begin(), in.begin() + end + 4);
        upgraded = true;
    }
    while (in.size() >= 2) {
        int fin = in[0] & 0x80, opcode = in[0] & 0x0f;
        uint64_t size = in[1] & 0x7f;
        size_t at = 2;
        if (!fin || (in[1] & 0x80))
            return 0;
        if (size == 126 || size == 127) {
            size_t wide = size == 126 ? 2 : 8;
            if (in.size() < at + wide)
                break;
            size = 0;
            for (size_t i = 0; i < wide; i++)
                size = size << 8 | in[at + i];
            at += wide;
        }
        if (size > LOM_NET_MAX_PAYLOAD + 1)
            return 0;
        if (in.size() < at + size)
            break;
        std::vector<uint8_t> msg(in.begin() + at, in.begin() + at + size);
        in.erase(in.begin(), in.begin() + at + size);
        if (opcode == 8)
            return 0;
        if (opcode == 9 && size < 126)
            frame(10, msg.data(), msg.size(), nullptr, 0);
        if (opcode == 2 && !msg.empty())
            on_message(msg[0], msg.data() + 1, msg.size() - 1);
        if (fd < 0)
            return 0;
    }
    return !ended && flush();
}
}

extern const lom_net_transport lom_net_ws = {ws_open, ws_send, ws_poll, ws_close};
