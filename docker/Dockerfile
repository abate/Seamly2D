# syntax=docker/dockerfile:1
FROM ubuntu:22.04 AS base

ENV DEBIAN_FRONTEND=noninteractive
ENV QT_VERSION=6.5.3
ENV QT_DIR=/opt/qt/${QT_VERSION}/gcc_64
ENV PATH="${QT_DIR}/bin:${PATH}"
ENV LD_LIBRARY_PATH="${QT_DIR}/lib"

# Install all packages in one layer: build deps, tools, rsync, xvfb
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    git \
    python3-pip \
    rsync \
    xvfb \
    wget \
    file \
    libxerces-c-dev \
    poppler-utils \
    libgl1-mesa-dev \
    libglib2.0-dev \
    libfontconfig1-dev \
    libfreetype6-dev \
    libx11-dev \
    libx11-xcb-dev \
    libxext-dev \
    libxfixes-dev \
    libxi-dev \
    libxrender-dev \
    libxcb1-dev \
    libxcb-cursor-dev \
    libxcb-glx0-dev \
    libxcb-keysyms1-dev \
    libxcb-image0-dev \
    libxcb-shm0-dev \
    libxcb-icccm4-dev \
    libxcb-sync-dev \
    libxcb-xfixes0-dev \
    libxcb-shape0-dev \
    libxcb-randr0-dev \
    libxcb-render-util0-dev \
    libxcb-util-dev \
    libxcb-xinerama0-dev \
    libxcb-xkb-dev \
    libxkbcommon-dev \
    libxkbcommon-x11-dev \
    libgstreamer1.0-dev \
    libgstreamer-plugins-base1.0-dev \
    libdbus-1-dev \
    libpulse-dev \
    libcups2 \
    libxrandr2 \
    gstreamer1.0-plugins-base \
    && rm -rf /var/lib/apt/lists/*

# Install Qt via aqtinstall
RUN pip3 install aqtinstall

RUN for i in 1 2 3; do \
        rm -rf /opt/qt && \
        aqt install-qt linux desktop ${QT_VERSION} gcc_64 \
            --outputdir /opt/qt \
            -m qtmultimedia \
        && test -x /opt/qt/${QT_VERSION}/gcc_64/bin/qmake \
        && break || echo "Attempt $i failed, retrying..."; \
    done && test -x /opt/qt/${QT_VERSION}/gcc_64/bin/qmake

# Download linuxdeploy + Qt plugin (cached as layer)
RUN wget -q https://github.com/linuxdeploy/linuxdeploy/releases/download/continuous/linuxdeploy-x86_64.AppImage \
        -O /usr/local/bin/linuxdeploy-x86_64.AppImage && \
    chmod +x /usr/local/bin/linuxdeploy-x86_64.AppImage && \
    wget -q https://github.com/linuxdeploy/linuxdeploy-plugin-qt/releases/download/continuous/linuxdeploy-plugin-qt-x86_64.AppImage \
        -O /usr/local/bin/linuxdeploy-plugin-qt-x86_64.AppImage && \
    chmod +x /usr/local/bin/linuxdeploy-plugin-qt-x86_64.AppImage

# ── Build stage ───────────────────────────────────────────────────────
#   DOCKER_BUILDKIT=1 docker build -f docker/Dockerfile --target build .
FROM base AS build
WORKDIR /build

COPY . /src-snapshot
RUN --mount=type=cache,target=/build/tree \
    rsync -a --delete /src-snapshot/ /build/tree/ && \
    cd /build/tree && \
    qmake -config release CONFIG+=noTests Seamly2D.pro && \
    make -j$(nproc)

# ── AppImage stage ────────────────────────────────────────────────────
#   DOCKER_BUILDKIT=1 docker build -f docker/Dockerfile --target appimage --output out .
FROM build AS appimage

ENV APPIMAGE_EXTRACT_AND_RUN=1
ENV OUTPUT=Seamly2D-x86_64.AppImage

RUN --mount=type=cache,target=/build/tree \
    cd /build/tree && \
    make INSTALL_ROOT=$(pwd)/AppDir install && \
    cp /usr/bin/pdftops AppDir/usr/bin/ && \
    mkdir -p AppDir/usr/share/X11/xkb && \
    cp -r /usr/share/X11/xkb/* AppDir/usr/share/X11/xkb/ && \
    linuxdeploy-x86_64.AppImage \
        --appdir AppDir \
        --desktop-file dist/seamly2d.desktop \
        --plugin qt \
        --output appimage && \
    mkdir -p /out && \
    mv Seamly2D-x86_64.AppImage /out/

# ── Test stage — docker build -f docker/Dockerfile --target test . ───
FROM build AS test

RUN --mount=type=cache,target=/build/tree \
    cd /build/tree && xvfb-run -a make check

# ── Export AppImage — docker build -f docker/Dockerfile --target export --output out .
FROM scratch AS export
COPY --from=appimage /out/ /
