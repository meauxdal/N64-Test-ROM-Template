#!/usr/bin/env bash
# =============================================================================
# n64build.sh — Local N64 build helper
#
# Wraps Docker so you can build without installing the toolchain locally.
# The image is pulled from GHCR if not present.
#
# Usage:
#   ./n64build.sh               — build (runs: make all)
#   ./n64build.sh make clean    — run any make target
#   ./n64build.sh shell         — interactive shell inside the container
#   ./n64build.sh build-image   — build the Docker image locally from Dockerfile
#
# Set N64_DEV_IMAGE to override the default image, e.g.:
#   N64_DEV_IMAGE=n64-dev:local ./n64build.sh
# =============================================================================
set -euo pipefail

IMAGE="${N64_DEV_IMAGE:-ghcr.io/dragonminded/libdragon:latest}"
LOCAL_IMAGE="n64-dev:local"

need_docker() {
    if ! command -v docker &>/dev/null; then
        echo "Error: Docker is not installed or not on PATH." >&2
        echo "Install Docker Desktop: https://docs.docker.com/get-docker/" >&2
        exit 1
    fi
}

docker_run() {
    local img="${1}"; shift
    docker run --rm \
        -v "$(pwd):/project" \
        -w /project \
        -e N64_INST=/n64_toolchain \
        "${img}" "$@"
}

cmd="${1:-make}"

case "${cmd}" in

    build-image)
        echo "Building n64-dev image locally..."
        docker build -t "${LOCAL_IMAGE}" .
        echo ""
        echo "Done. Use with:"
        echo "  N64_DEV_IMAGE=${LOCAL_IMAGE} ./n64build.sh"
        ;;

    shell)
        need_docker
        echo "Opening shell in container (project mounted at /project)..."
        docker_run "${IMAGE}" bash
        ;;

    make|*)
        need_docker
        docker_run "${IMAGE}" "${cmd}" "${@:2}"
        ;;

esac
