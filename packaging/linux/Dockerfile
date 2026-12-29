FROM debian:trixie
RUN apt-get update && apt-get install -y --no-install-recommends ca-certificates curl git bzip2 clang lld llvm cmake ninja-build make pkg-config python3 zlib1g-dev file binutils \
    libx11-dev libxext-dev libxrandr-dev libxcursor-dev libxfixes-dev libxi-dev libxss-dev libxtst-dev libxkbcommon-dev libwayland-dev wayland-protocols libwayland-bin libdecor-0-dev \
    libdrm-dev libgbm-dev libegl1-mesa-dev libgl1-mesa-dev libgles2-mesa-dev libasound2-dev libpulse-dev libpipewire-0.3-dev libdbus-1-dev libudev-dev libibus-1.0-dev
COPY build-sdl.sh /tmp/build-sdl.sh
RUN LOM_JOBS=6 sh /tmp/build-sdl.sh /opt/sdl3 && rm /tmp/build-sdl.sh
