# Toolchain only: mount the checkout at /work when running the container.
FROM debian:trixie-slim@sha256:d7e12182ce18b85b93007c1dedf31f2d29e01ccf3182cc4017c709b6259bc132

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        binutils-mipsel-linux-gnu gcc-mipsel-linux-gnu make \
        python3-venv ca-certificates libstdc++6 \
    && rm -rf /var/lib/apt/lists/*

# Keep Python packages outside the bind-mounted checkout and its host venv.
COPY requirements.txt /opt/dw2/requirements.txt
RUN python3 -m venv /opt/dw2/venv \
    && /opt/dw2/venv/bin/pip install --no-cache-dir -r /opt/dw2/requirements.txt

# Image-owned executables work even when Windows checkout permissions differ.
COPY tools/linux/gcc-2.8.1-psx/cc1 /opt/dw2/cc1
COPY tools/linux/mkpsxiso/mkpsxiso tools/linux/mkpsxiso/dumpsxiso /usr/local/bin/
RUN chmod 755 /opt/dw2/cc1 /usr/local/bin/mkpsxiso /usr/local/bin/dumpsxiso \
    && useradd --create-home --uid 1000 builder

ENV PATH="/opt/dw2/venv/bin:$PATH" \
    PYTHON=python3 \
    DW2_CPP=/usr/bin/mipsel-linux-gnu-cpp \
    DW2_CC1=/opt/dw2/cc1 \
    DW2_BINUTILS=/usr/bin \
    DW2_CROSS=mipsel-linux-gnu-

WORKDIR /work
USER builder
CMD ["make", "-j4"]
