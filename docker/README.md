# Docker Build Environment

Docker-based build environment for Seamly2D. Uses Ubuntu 22.04 with Qt 6.5.3 installed via aqtinstall. BuildKit cache mounts keep object files between builds, so subsequent runs only recompile changed sources.

All commands must be run from the **project root** (not this directory).

## Prerequisites

- Docker with BuildKit support (Docker 18.09+)

## Build (compile only)

```bash
DOCKER_BUILDKIT=1 docker build -f docker/Dockerfile --target build -t seamly2d-build .
```

First run does a full build (~5-10 min depending on hardware). Subsequent runs are incremental thanks to rsync + cache mounts.

## Build AppImage

```bash
DOCKER_BUILDKIT=1 docker build -f docker/Dockerfile --target export --output out .
```

Produces `out/Seamly2D-x86_64.AppImage`. Run it directly:

```bash
chmod +x out/Seamly2D-x86_64.AppImage
./out/Seamly2D-x86_64.AppImage
```

## Run Tests

```bash
DOCKER_BUILDKIT=1 docker build -f docker/Dockerfile --target test .
```

Runs `xvfb-run -a make check` inside the container (no display server needed on the host).

## How It Works

| Stage      | What it does                                                        |
|------------|---------------------------------------------------------------------|
| `base`     | Ubuntu 22.04 + build deps + Qt 6.5.3 via aqtinstall (cached layer) |
| `build`    | rsync sources into a cache-mounted tree, then `qmake + make`       |
| `appimage` | `make install` into AppDir, then linuxdeploy bundles an AppImage    |
| `test`     | `xvfb-run -a make check` inside the cached build tree              |
| `export`   | `FROM scratch` — copies just the AppImage out                       |

The build tree lives in a BuildKit cache mount (`--mount=type=cache,target=/build/tree`), so object files survive between Docker builds and `make` only recompiles what changed.

## Cleaning the Cache

To force a full rebuild (e.g., after changing Qt version or build deps):

```bash
docker builder prune --filter type=exec.cachemount
```
