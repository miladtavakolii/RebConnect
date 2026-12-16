# Headless RebConnect: ghcr.io/rebeccapanel/rebconnect. https://github.com/rebeccapanel/RebConnect covers running it; compose.yaml is an example.
#
# The build context holds the bundled Linux builds as linux-amd64/ and linux-arm64/ (one is enough for a single platform):
#   - CI: each RebConnect-<tag>-linux-<arch>.zip unzipped, its RebConnect/ dir renamed to linux-<arch>/;
#   - locally: deployment/ after a build (Dockerfile.dockerignore sends only those dirs, without RebConnect.debug).
# REBCONNECT_API_REF is the ppouria/rebconnect-api commit rebctl is built from; CI passes build.yml's REBCONNECT_API_REF.
#   docker build -f docker/Dockerfile --build-arg REBCONNECT_API_REF=<commit> -t rebconnect deployment
#   docker buildx build --platform linux/amd64,linux/arm64 -f docker/Dockerfile --build-arg REBCONNECT_API_REF=<commit> <context>

# build.yml passes its GO_VERSION; this default is for local builds.
ARG GO_VERSION=1.27.5

FROM --platform=$BUILDPLATFORM golang:${GO_VERSION} AS rebctl
ARG REBCONNECT_API_REF
ARG TARGETOS
ARG TARGETARCH
WORKDIR /src
RUN set -e; \
    if [ -z "$REBCONNECT_API_REF" ]; then echo "pass --build-arg REBCONNECT_API_REF=<rebconnect-api commit>" >&2; exit 1; fi; \
    git init -q .; \
    git fetch -q --depth=1 https://github.com/ppouria/rebconnect-api "$REBCONNECT_API_REF" \
        || { echo "rebconnect-api $REBCONNECT_API_REF is not on GitHub" >&2; exit 1; }; \
    git checkout -q FETCH_HEAD
RUN CGO_ENABLED=0 GOOS=$TARGETOS GOARCH=$TARGETARCH go build -trimpath -o /out/rebctl ./cmd/rebctl

FROM ubuntu:24.04
ARG TARGETARCH
ARG DEBIAN_FRONTEND=noninteractive
LABEL org.opencontainers.image.title="RebConnect" \
      org.opencontainers.image.description="RebConnect proxy manager, headless; managed with rebctl" \
      org.opencontainers.image.source="https://github.com/rebeccapanel/RebConnect" \
      org.opencontainers.image.licenses="GPL-3.0-or-later"
# --headless runs the desktop binary, so the libraries Qt's GUI modules link must load even though no window ever opens.
# No libssl: the bundled Qt's TLS plugin links OpenSSL statically, and RebCore and rebctl bring their own TLS.
# No machine-id in the image: each container then generates its own HWID into the data dir instead of every pull sharing one.
RUN apt-get update \
 && apt-get install -y --no-install-recommends \
        ca-certificates tini \
        libegl1 libgl1 libopengl0 libglx0 libfontconfig1 libfreetype6 libxkbcommon0 libx11-6 libx11-xcb1 libxcb1 \
        libdbus-1-3 libglib2.0-0t64 \
 && rm -rf /var/lib/apt/lists/* /etc/machine-id /var/lib/dbus/machine-id \
 && install -d -m 0700 /var/lib/rebconnect
COPY linux-${TARGETARCH}/ /opt/RebConnect/
COPY --from=rebctl /out/rebctl /usr/local/bin/rebctl
# A missing library fails the build here rather than in the first container's dynamic loader.
RUN missing=$(ldd /opt/RebConnect/RebConnect /opt/RebConnect/RebCore 2>&1 | grep -F 'not found'); \
    if [ -n "$missing" ]; then echo "$missing" >&2; exit 1; fi
# With REBCONNECT_WEB_LISTEN set, rebctl web runs beside RebConnect in this container, so it shares RebConnect's network and
# restarts with it; it starts once --print-connection finds the API, and again whenever it exits.
RUN printf '%s\n' '#!/bin/sh' \
        'if [ -n "${REBCONNECT_WEB_LISTEN:-}" ]; then' \
        '    (' \
        '        while :; do' \
        '            if conn=$(/opt/RebConnect/RebConnect --print-connection 2>/dev/null); then' \
        '                (eval "$conn" && exec rebctl web)' \
        '            fi' \
        '            sleep 3' \
        '        done' \
        '    ) &' \
        'fi' \
        'exec /opt/RebConnect/RebConnect --headless "$@"' >/usr/local/bin/rebconnect-entrypoint \
 && chmod 0755 /usr/local/bin/rebconnect-entrypoint

# Change the data dir with REBCONNECT_DATA_DIR, not --data-dir: the health check finds the instance through it.
ENV REBCONNECT_DATA_DIR=/var/lib/rebconnect \
    REBCONNECT_RESTART_MODE=exit \
    REBCONNECT_WEB_STATE_DIR=/var/lib/rebconnect/web \
    HOME=/var/lib/rebconnect
VOLUME /var/lib/rebconnect
# --health exits 0 healthy, 1 unhealthy or starting, 2 no instance; Docker counts any non-zero as a failed probe.
HEALTHCHECK --interval=30s --timeout=10s --start-period=60s CMD ["/opt/RebConnect/RebConnect", "--health"]
STOPSIGNAL SIGTERM
# tini without -g: SIGTERM reaches RebConnect alone (the entrypoint execs it), which then stops the core and the kill switch
# in order.
ENTRYPOINT ["/usr/bin/tini", "--", "/usr/local/bin/rebconnect-entrypoint"]
