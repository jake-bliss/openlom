#include "lom_net_transport.h"

// Fails to compile against a connection library built without packaging/patches.
#include <rtc/openlom_patch.h>
#include <rtc/rtc.hpp>
#if defined(_WIN32) || defined(__CYGWIN__)
#include <windows.h>
#include <wincrypt.h>
#endif

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <memory>
#include <mutex>
#include <string>
#include <variant>
#include <vector>

namespace {
enum { CHUNK = 16000, MAX_SIGNAL = 16384, DIRECT_WAIT = 6, RETRY = 3 };
enum { RELAY_OPEN = 100, RELAY_CLOSED, RELAY_DATA, DIRECT_UP, DIRECT_DOWN, DIRECT_DATA };
using Bytes = std::vector<uint8_t>;
using Clock = std::chrono::steady_clock;

struct Event {
    int kind;
    Bytes data;
};

struct Inbox {
    std::mutex lock;
    std::deque<Event> events;
    size_t held = 0;
    std::shared_ptr<rtc::DataChannel> channel;
    void put(int kind, Bytes data = {})
    {
        std::lock_guard<std::mutex> g(lock);
        if (held + data.size() > 4u * LOM_NET_MAX_PAYLOAD)
            return;
        held += data.size();
        events.push_back({ kind, std::move(data) });
    }
    bool take(Event &to)
    {
        std::lock_guard<std::mutex> g(lock);
        if (events.empty())
            return false;
        to = std::move(events.front());
        events.pop_front();
        held -= to.data.size();
        return true;
    }
};

struct Link {
    std::string url;
    int seat = 0;
    bool hide = false;
    std::shared_ptr<Inbox> relay_in, direct_in;
    std::shared_ptr<rtc::WebSocket> ws;
    std::shared_ptr<rtc::PeerConnection> pc;
    std::shared_ptr<rtc::DataChannel> dc;
    bool relay_up = false, relay_peer = false, peer_left = false, direct = false, told = false, waiting = false;
    Clock::time_point deadline, retry;
    Bytes partial;
};
std::unique_ptr<Link> link;

#define SAY(...) (std::fprintf(stderr, "netplay: " __VA_ARGS__), std::fputc('\n', stderr))

Bytes bytes_of(const rtc::binary &b)
{
    const uint8_t *p = reinterpret_cast<const uint8_t *>(b.data());
    return Bytes(p, p + b.size());
}

/** A file of trusted roots, or on Windows the system's roots as text: Mbed TLS reads no system store itself. */
std::string trusted_roots()
{
    if (const char *f = std::getenv("LOM_NET_CA"))
        return f;
#if defined(_WIN32) || defined(__CYGWIN__)
    std::string all;
    if (HCERTSTORE store = CertOpenSystemStoreA(0, "ROOT")) {
        for (PCCERT_CONTEXT c = nullptr; (c = CertEnumCertificatesInStore(store, c)) != nullptr;) {
            char pem[16384];
            DWORD n = sizeof pem;
            if (CryptBinaryToStringA(c->pbCertEncoded, c->cbCertEncoded, CRYPT_STRING_BASE64HEADER, pem, &n))
                all.append(pem, n);
        }
        CertCloseStore(store, 0);
    }
    return all;
#elif defined(__APPLE__)
    return "/etc/ssl/cert.pem";
#else
    const char *const bundles[] = { "/etc/ssl/certs/ca-certificates.crt", "/etc/pki/tls/certs/ca-bundle.crt",
                                    "/etc/pki/ca-trust/extracted/pem/tls-ca-bundle.pem", "/etc/ssl/ca-bundle.pem",
                                    "/etc/ssl/cert.pem" };
    for (const char *f : bundles)
        if (FILE *bundle = std::fopen(f, "r")) {
            std::fclose(bundle);
            return f;
        }
    return bundles[0];
#endif
}

void open_relay()
{
    Link &l = *link;
    l.relay_in = std::make_shared<Inbox>();
    l.relay_up = l.relay_peer = false;
    l.retry = Clock::now() + std::chrono::seconds(RETRY);
    try {
        rtc::WebSocket::Configuration config;
        config.maxMessageSize = LOM_NET_MAX_PAYLOAD + 1;
        if (l.url.rfind("wss:", 0) == 0)
            config.caCertificatePemFile = trusted_roots();
        l.ws = std::make_shared<rtc::WebSocket>(config);
        auto in = l.relay_in;
        l.ws->onOpen([in] { in->put(RELAY_OPEN); });
        l.ws->onClosed([in] { in->put(RELAY_CLOSED); });
        l.ws->onError([in](std::string e) {
            SAY("room service: %s", e.c_str());
            if (e.find("426") != std::string::npos)
                SAY("please update openlom to play online");
            in->put(RELAY_CLOSED);
        });
        l.ws->onMessage([in](rtc::message_variant m) {
            if (auto b = std::get_if<rtc::binary>(&m))
                in->put(RELAY_DATA, bytes_of(*b));
        });
        l.ws->open(l.url);
    } catch (const std::exception &e) {
        SAY("room service: %s", e.what());
        l.ws.reset();
    }
}

void drop_direct()
{
    Link &l = *link;
    if (l.dc)
        l.dc->resetCallbacks();
    if (l.pc)
        l.pc->resetCallbacks();
    if (l.direct_in) {
        std::shared_ptr<rtc::DataChannel> early;
        {
            std::lock_guard<std::mutex> g(l.direct_in->lock);
            early.swap(l.direct_in->channel);
        }
        if (early)
            early->resetCallbacks();
    }
    l.dc.reset();
    l.pc.reset();
    l.direct_in.reset();
    l.partial.clear();
    l.direct = false;
}

bool relay_send(int type, const uint8_t *data, size_t size)
{
    Link &l = *link;
    if (!l.ws || !l.ws->isOpen())
        return false;
    rtc::binary m(size + 1);
    m[0] = std::byte(type);
    if (size)
        std::memcpy(m.data() + 1, data, size);
    try {
        l.ws->send(std::move(m));
    } catch (const std::exception &e) {
        SAY("room service: %s", e.what());
        // Part of the message may be on the wire, so nothing more can follow it.
        l.ws->forceClose();
        return false;
    }
    return true;
}

void signal_peer(char kind, const std::string &a = {}, const std::string &b = {})
{
    std::string m = kind + a;
    m.push_back('\0');
    m += b;
    relay_send(LOM_NET_SIGNAL, reinterpret_cast<const uint8_t *>(m.data()), m.size());
}

void adopt(std::shared_ptr<rtc::DataChannel> dc, std::shared_ptr<Inbox> in)
{
    dc->onOpen([in] { in->put(DIRECT_UP); });
    dc->onClosed([in] { in->put(DIRECT_DOWN); });
    dc->onMessage([in](rtc::message_variant m) {
        if (auto b = std::get_if<rtc::binary>(&m))
            in->put(DIRECT_DATA, bytes_of(*b));
    });
}

/** Library threads send signals through their own handle to the room socket and never touch the link. */
void make_pc(bool offer)
{
    drop_direct();
    Link &l = *link;
    l.direct_in = std::make_shared<Inbox>();
    rtc::Configuration config;
    const char *stun = std::getenv("LOM_NET_STUN");
    if (!stun && l.url.rfind(LOM_NET_DEFAULT_SERVICE, 0) == 0)
        stun = "stun:stun.cloudflare.com:3478";
    try {
        if (stun && *stun)
            config.iceServers.emplace_back(stun);
        l.pc = std::make_shared<rtc::PeerConnection>(config);
        std::weak_ptr<rtc::WebSocket> ws = l.ws;
        auto post = [ws](char kind, std::string a, std::string b) {
            auto s = ws.lock();
            if (!s || !s->isOpen())
                return;
            std::string m = std::string(1, char(LOM_NET_SIGNAL)) + kind + a;
            m.push_back('\0');
            m += b;
            const std::byte *p = reinterpret_cast<const std::byte *>(m.data());
            s->send(rtc::binary(p, p + m.size()));
        };
        l.pc->onLocalDescription([post](rtc::Description d) { post('D', d.typeString(), std::string(d)); });
        l.pc->onLocalCandidate([post](rtc::Candidate c) { post('C', c.candidate(), c.mid()); });
        auto in = l.direct_in;
        l.pc->onStateChange([in](rtc::PeerConnection::State s) {
            if (s == rtc::PeerConnection::State::Failed || s == rtc::PeerConnection::State::Closed ||
                s == rtc::PeerConnection::State::Disconnected)
                in->put(DIRECT_DOWN);
        });
        if (offer) {
            l.dc = l.pc->createDataChannel("lom");
            adopt(l.dc, in);
        } else {
            l.pc->onDataChannel([in](std::shared_ptr<rtc::DataChannel> dc) {
                {
                    std::lock_guard<std::mutex> g(in->lock);
                    in->channel = dc;
                }
                adopt(dc, in);
                if (dc->isOpen())
                    in->put(DIRECT_UP);
            });
        }
    } catch (const std::exception &e) {
        SAY("direct connection: %s", e.what());
        drop_direct();
    }
}

void signalled(const uint8_t *p, size_t size)
{
    Link &l = *link;
    static Clock::time_point since;
    static unsigned count;
    if (Clock::now() - since > std::chrono::seconds(10)) {
        since = Clock::now();
        count = 0;
    }
    if (!size || size > MAX_SIGNAL || ++count > 100)
        return;
    std::string m(reinterpret_cast<const char *>(p + 1), size - 1);
    size_t cut = m.find('\0');
    if (cut == std::string::npos)
        return;
    std::string a = m.substr(0, cut), b = m.substr(cut + 1);
    try {
        if (p[0] == 'N') {
            drop_direct();
            l.waiting = false;
        } else if (l.hide) {
            if (p[0] == 'D' && a == "offer")
                signal_peer('N');
        } else if (p[0] == 'D' && a == "offer" && l.seat != 0) {
            make_pc(false);
            if (l.pc)
                l.pc->setRemoteDescription(rtc::Description(b, a));
        } else if (p[0] == 'D' && a == "answer" && l.seat == 0 && l.pc) {
            l.pc->setRemoteDescription(rtc::Description(b, a));
        } else if (p[0] == 'C' && l.pc) {
            l.pc->addRemoteCandidate(rtc::Candidate(a, b));
        }
    } catch (const std::exception &e) {
        SAY("direct connection: %s", e.what());
    }
}

/** Data from the other player, however it came; only game messages get through. */
void deliver(const Bytes &m, lom_net_on_message on_message)
{
    if (!m.empty() && m[0] >= LOM_NET_STATE && m[0] <= LOM_NET_HELLO)
        on_message(m[0], m.data() + 1, m.size() - 1);
}

void tell(int type, lom_net_on_message on_message)
{
    on_message(type, nullptr, 0);
}

void announce(lom_net_on_message on_message, bool again)
{
    Link &l = *link;
    bool there = l.direct || (l.relay_peer && !l.waiting);
    if (there && (!l.told || again)) {
        l.told = true;
        SAY("route: %s", l.direct ? "direct" : "through the room service");
        if (l.direct)
            tell(LOM_NET_ROUTE, on_message);
        if (link)
            tell(LOM_NET_PEER_UP, on_message);
    } else if (!there && l.told && !l.relay_peer) {
        l.told = false;
        tell(LOM_NET_PEER_DOWN, on_message);
    }
}

void rtc_close()
{
    if (!link)
        return;
    drop_direct();
    if (link->ws) {
        link->ws->resetCallbacks();
        link->ws->close();
    }
    link.reset();
}

int rtc_open(const char *service, const char *room, int seat, const char *token, int move)
{
    rtc_close();
    for (const char *p = room; *p; p++)
        if (*p < 'A' || *p > 'Z' || p - room >= 8)
            return 0;
    if (std::strncmp(service, "ws://", 5) && std::strncmp(service, "wss://", 6))
        return 0;
    link = std::make_unique<Link>();
    link->url = std::string(service) + "/v1/room/" + room + "?seat=" + std::to_string(seat) + "&t=" + token + (move ? "&move=1" : "");
    link->seat = seat;
    const char *d = std::getenv("LOM_NET_DIRECT");
    link->hide = lom_net_rtc_hide || (d && !std::strcmp(d, "0"));
    open_relay();
    return 1;
}

int rtc_send(int type, const uint8_t *data, size_t size)
{
    if (!link || size > LOM_NET_MAX_PAYLOAD)
        return 0;
    Link &l = *link;
    if (!l.direct || !l.dc || !l.dc->isOpen() || type == LOM_NET_KEEP_SEAT)
        return relay_send(type, data, size);
    Bytes m(1, uint8_t(type));
    m.insert(m.end(), data, data + size);
    try {
        for (size_t at = 0; at < m.size(); at += CHUNK) {
            size_t n = m.size() - at < CHUNK ? m.size() - at : CHUNK;
            rtc::binary c(n + 1);
            c[0] = std::byte(at + n < m.size());
            std::memcpy(c.data() + 1, m.data() + at, n);
            l.dc->send(std::move(c));
        }
    } catch (const std::exception &) {
        return 0;
    }
    return 1;
}

int rtc_poll(lom_net_on_message on_message)
{
    if (!link)
        return 0;
    Event e;
    while (link && link->relay_in && link->relay_in->take(e)) {
        Link &l = *link;
        if (e.kind == RELAY_OPEN) {
            l.relay_up = true;
            SAY("room service connected");
        } else if (e.kind == RELAY_CLOSED) {
            if (l.relay_up)
                SAY("room service lost");
            l.relay_up = l.relay_peer = l.waiting = false;
            if (l.ws) {
                l.ws->resetCallbacks();
                l.ws->close();
                l.ws.reset();
            }
            l.retry = Clock::now() + std::chrono::seconds(RETRY);
            l.relay_in = std::make_shared<Inbox>();
        } else if (e.data.size() == 1 && e.data[0] == LOM_NET_PEER_UP) {
            l.relay_peer = true;
            if (l.peer_left)
                drop_direct();
            l.peer_left = false;
            if (!l.direct) {
                l.waiting = !l.hide;
                l.deadline = Clock::now() + std::chrono::seconds(DIRECT_WAIT);
                if (l.hide)
                    signal_peer('N');
                else if (l.seat == 0)
                    make_pc(true);
            }
        } else if (e.data.size() == 1 && (e.data[0] == LOM_NET_SEAT_TAKEN || e.data[0] == LOM_NET_SEAT_MOVED)) {
            tell(e.data[0], on_message);
        } else if (e.data.size() == 1 && e.data[0] == LOM_NET_SEAT_CHANGED) {
            drop_direct();
            l.relay_peer = l.waiting = false;
            if (l.told) {
                l.told = false;
                tell(LOM_NET_PEER_DOWN, on_message);
            }
        } else if (e.data.size() == 1 && e.data[0] == LOM_NET_PEER_DOWN) {
            l.relay_peer = l.waiting = false;
            l.peer_left = true;
        } else if (!e.data.empty() && e.data[0] == LOM_NET_SIGNAL) {
            signalled(e.data.data() + 1, e.data.size() - 1);
        } else {
            deliver(e.data, on_message);
        }
        if (link)
            announce(on_message, false);
    }
    while (link && link->direct_in && link->direct_in->take(e)) {
        Link &l = *link;
        bool again = false;
        if (e.kind == DIRECT_UP) {
            if (l.seat != 0) {
                std::lock_guard<std::mutex> g(l.direct_in->lock);
                if (l.direct_in->channel)
                    l.dc = l.direct_in->channel;
            }
            if (l.dc && l.dc->isOpen() && !l.direct) {
                l.direct = true;
                l.waiting = false;
                again = l.told;
            }
        } else if (e.kind == DIRECT_DOWN) {
            bool was = l.direct;
            drop_direct();
            l.waiting = false;
            if (was) {
                SAY("direct connection lost");
                again = l.relay_peer;
                if (l.relay_peer && l.seat == 0 && !l.hide)
                    make_pc(true);
            }
        } else if (e.data.size() >= 1) {
            if (l.partial.size() + e.data.size() > LOM_NET_MAX_PAYLOAD + 2u) {
                drop_direct();
                continue;
            }
            l.partial.insert(l.partial.end(), e.data.begin() + 1, e.data.end());
            if (!e.data[0]) {
                Bytes whole;
                whole.swap(l.partial);
                deliver(whole, on_message);
            }
        }
        if (link)
            announce(on_message, again);
    }
    if (!link)
        return 1;
    Link &l = *link;
    if (l.waiting && Clock::now() > l.deadline) {
        SAY("no direct connection; using the room service");
        l.waiting = false;
        announce(on_message, false);
    }
    if (link && !link->ws && Clock::now() > link->retry)
        open_relay();
    return 1;
}
}

bool lom_net_rtc_hide;
void lom_net_rtc_undirect(void)
{
    if (!link)
        return;
    link->hide = true;
    if (link->dc)
        link->dc->close();
}
bool lom_net_rtc_direct(void) { return link && link->direct; }
bool lom_net_rtc_up(void) { return link && link->relay_up; }

extern const lom_net_transport lom_net_rtc = { rtc_open, rtc_send, rtc_poll, rtc_close };
