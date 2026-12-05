FROM ubuntu:24.04
ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates git python3-venv cmake ninja-build make g++ xz-utils unzip \
    libgl1 libegl1 libfontconfig1 libxkbcommon0 libdbus-1-3 libglib2.0-0 \
    && rm -rf /var/lib/apt/lists/*
RUN python3 -m venv /opt/aqt && /opt/aqt/bin/pip install --no-cache-dir aqtinstall==3.3.0
RUN /opt/aqt/bin/aqt install-qt linux desktop 6.8.3 linux_gcc_64 -O /opt/qt --archives qtbase icu \
    && /opt/aqt/bin/aqt install-qt all_os wasm 6.8.3 wasm_singlethread -O /opt/qt --archives qtbase
RUN git clone --depth 1 https://github.com/emscripten-core/emsdk /opt/emsdk \
    && /opt/emsdk/emsdk install 3.1.56 && /opt/emsdk/emsdk activate 3.1.56
COPY main.cpp CMakeLists.txt /tmp/job/src/
COPY compile.sh /opt/compile.sh
# Build the starter once to validate the image and populate the Emscripten cache.
RUN bash /opt/compile.sh --prepare
ENV HOME=/tmp LANG=C.UTF-8
ENTRYPOINT ["/bin/bash", "/opt/compile.sh"]
