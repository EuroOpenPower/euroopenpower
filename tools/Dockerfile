FROM debian:bookworm-slim

ENV DEBIAN_FRONTEND=noninteractive
ENV TZ=Europe/Paris

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential cmake ninja-build git curl wget ca-certificates pkg-config \
    python3 python3-pip python3-venv python3-dev \
    gcc-powerpc64le-linux-gnu g++-powerpc64le-linux-gnu binutils-powerpc64le-linux-gnu \
    qemu-system-ppc qemu-user \
    verilator ghdl yosys gtkwave \
    && rm -rf /var/lib/apt/lists/*

RUN pip3 install --no-cache-dir --break-system-packages \
    fusesoc cocotb pytest pyyaml edalize

WORKDIR /workspace
CMD ["bash"]
