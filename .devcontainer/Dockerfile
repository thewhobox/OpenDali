# Build environment for the OpenDali firmware.
# Sets up ESP-IDF with toolchains for ESP32-H2 (test module) and ESP32-H21 (target hardware).

FROM ubuntu:24.04

ARG DEBIAN_FRONTEND=noninteractive

# ESP-IDF prerequisites (see ESP-IDF "Get Started" -> Linux) plus a few helpers
RUN apt-get update && apt-get install -y --no-install-recommends \
        git wget curl ca-certificates flex bison gperf \
        python3 python3-pip python3-venv \
        cmake ninja-build ccache libffi-dev libssl-dev \
        dfu-util libusb-1.0-0 \
        nano ssh sudo udev \
    && apt-get clean && rm -rf /var/lib/apt/lists/*

# Set environment variables for ESP-IDF and tools
ENV IDF_PATH=/opt/espressif/esp-idf
ENV IDF_TOOLS_PATH=/opt/espressif/tools

# ESP-IDF version. v5.5.x supports the ESP32-H2 fully.
# ESP32-H21 is a "preview" target in v5.5 (and still in v6.x as of 12/2026):
#   idf.py --preview set-target esp32h21
ARG IDF_CLONE_URL=https://github.com/espressif/esp-idf.git
ARG IDF_CHECKOUT_REF=tags/v5.5.6
# Targets whose toolchains get installed (both RISC-V)
ARG IDF_TARGETS=esp32h2,esp32h21

# Clone and setup the specified version of ESP-IDF
RUN set -x \
    && mkdir -p /opt/espressif/esp-idf \
    && cd /opt/espressif/esp-idf \
    && git init \
    && git remote add origin ${IDF_CLONE_URL} \
    && git fetch origin --depth=1 --recurse-submodules ${IDF_CHECKOUT_REF} \
    && git checkout FETCH_HEAD \
    && git submodule update --init --recursive --depth 1 \
    && ./install.sh ${IDF_TARGETS} \
    && rm -rf /opt/espressif/tools/dist /opt/espressif/tools/tmp \
    && : # last line as a placeholder

# --- Thread / OpenThread (optional, currently disabled) ----------------------
# The OpenThread stack itself is part of ESP-IDF (component "openthread"),
# enable it via sdkconfig (see sdkconfig.defaults). The lines below add
# host-side tooling for Thread development.
#
# pyspinel: talk to an RCP over Spinel (e.g. ESP32-H2 as Thread RCP)
# RUN /bin/bash -c ". ${IDF_PATH}/export.sh > /dev/null && pip install --no-cache-dir pyspinel"
#
# Espressif Thread Border Router SDK (ESP32-S3 host + ESP32-H2 RCP)
# ENV ESP_THREAD_BR_PATH=/opt/espressif/esp-thread-br
# ARG ESP_THREAD_BR_CLONE_URL=https://github.com/espressif/esp-thread-br.git
# ARG ESP_THREAD_BR_CHECKOUT_REF=main
# RUN set -x \
#     && git clone --depth 1 --branch ${ESP_THREAD_BR_CHECKOUT_REF} \
#        ${ESP_THREAD_BR_CLONE_URL} ${ESP_THREAD_BR_PATH} \
#     && : # last line as a placeholder
# ------------------------------------------------------------------------------

# Set the locale
ENV LANG=C.UTF-8
ENV LC_ALL=C.UTF-8

# Define user details
ARG USER=dali
ARG UID=1000
ARG GID=1000

# Rename the default "ubuntu" user (UID/GID 1000) and add it to the groups needed
# for USB/serial access; uucp/usbaccess group for ArchLinux USB support
RUN set -eux; \
    usermod -l "$USER" ubuntu; \
    usermod -d "/home/$USER" -m "$USER"; \
    groupmod -n "$USER" ubuntu || true; \
    usermod -a -G root "$USER"; \
    usermod -a -G dialout "$USER"; \
    groupadd -g 987 usbaccess || true; \
    usermod -a -G usbaccess "$USER"; \
    groupadd uucp || true; \
    usermod -a -G uucp "$USER"; \
    echo "$USER ALL=(ALL) NOPASSWD:ALL" > "/etc/sudoers.d/$USER"; \
    mkdir -p "/home/$USER/.vscode-server/extensions"; \
    chown -R "$USER:$USER" "/home/$USER" /opt/espressif;

# Source the ESP-IDF environment in interactive shells (similar to entrypoint.sh)
RUN echo "source $IDF_PATH/export.sh > /dev/null 2>&1" >> /home/$USER/.bashrc \
    && echo "export IDF_CCACHE_ENABLE=1" >> /home/$USER/.bashrc

# Copy the entrypoint script and set it as the container's entrypoint
COPY entrypoint.sh /opt/espressif/entrypoint.sh
RUN chmod +x /opt/espressif/entrypoint.sh
ENTRYPOINT [ "/opt/espressif/entrypoint.sh" ]

# Set the default command to be executed when the container starts
CMD [ "/bin/bash" ]

# Switch to the newly created user and set the working directory to their home directory
USER ${USER}
WORKDIR /home/${USER}
