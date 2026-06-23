# ----------  Stage 1: build everything in a full Debian toolchain ---------
FROM debian:stable-slim AS builder

ARG COUNT=100                       
RUN dpkg --add-architecture i386 && \
    apt-get update -y && \
    DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
        gcc-multilib build-essential make ca-certificates && \
    rm -rf /var/lib/apt/lists/*

WORKDIR /src
COPY build-dups-32.sh .
RUN chmod +x build-dups-32.sh && \
    ./build-dups-32.sh $COUNT && \
    mkdir /out && \
    mv dup-nm-demo-32/demo32 /out/

# ----------  Stage 2: minimal runtime image with just the binary ----------
FROM busybox:latest                  
COPY --from=builder /out/demo32 /demo32
ENTRYPOINT ["/demo32"]                
