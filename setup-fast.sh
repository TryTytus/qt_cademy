#!/usr/bin/env bash
# Install and warm the native macOS Qt-to-WebAssembly toolchain.
set -eo pipefail
cd "$(dirname "$0")"
root="$(pwd -P)"
sdk="$root/.qt-fast"
[[ "$(uname -s)" == Darwin ]] || { echo "Szybki build wymaga macOS."; exit 1; }

for tool in cmake ninja; do
    command -v "$tool" >/dev/null || brew install "$tool"
done
mkdir -p "$sdk"/{src,build,tmp}
cd "$sdk"
if [[ ! -x tools/bin/aqt ]]; then
    python3 -m venv tools
    tools/bin/python -m pip install 'aqtinstall==3.3.0'
fi
qt="$sdk/qt/6.8.3"
if [[ ! -f "$sdk/.qt-host-ready" ]]; then
    tools/bin/aqt install-qt mac desktop 6.8.3 clang_64 -O "$sdk/qt" --archives qtbase
    touch "$sdk/.qt-host-ready"
fi
if [[ ! -f "$sdk/.qt-wasm-ready" ]]; then
    tools/bin/aqt install-qt all_os wasm 6.8.3 wasm_singlethread -O "$sdk/qt" --archives qtbase
    touch "$sdk/.qt-wasm-ready"
fi
if [[ ! -d emsdk/.git ]]; then
    git clone --depth 1 --branch 3.1.56 https://github.com/emscripten-core/emsdk.git emsdk
fi
./emsdk/emsdk install 3.1.56
./emsdk/emsdk activate 3.1.56
source "$sdk/emsdk/emsdk_env.sh"
# Keep the kit relocatable across Qt archive naming conventions.
host="$qt/macos"
[[ -d "$host/lib/cmake/Qt6" ]] || host="$qt/clang_64"
cp "$root/compiler/"{CMakeLists.txt,main.cpp} src/
cmake -G Ninja -S src -B build \
    -DCMAKE_TOOLCHAIN_FILE="$qt/wasm_singlethread/lib/cmake/Qt6/qt.toolchain.cmake" \
    -DQT_HOST_PATH="$host" -DCMAKE_BUILD_TYPE=Release -DQT_LAB_FAST=ON
cmake --build build --parallel 4
for file in lesson.html lesson.js lesson.wasm qtloader.js qtlogo.svg; do test -s "build/$file"; done
# Only publish settings once the installed toolchain has linked a real Qt application.
python3 - "$sdk" "$(command -v ninja)" "$(command -v cmake)" "$(command -v python3)" <<'PY'
import json, os, sys, uuid
from pathlib import Path
sdk = Path(sys.argv[1])
config = {"generation": uuid.uuid4().hex, "ninja": sys.argv[2], "cmake": sys.argv[3],
          "python": sys.argv[4], "path": os.environ["PATH"],
          "env": {k:v for k,v in os.environ.items() if k in
                  {"EMSDK","EMSDK_NODE","EMSDK_PYTHON","EM_CONFIG","EM_CACHE"}}}
tmp = sdk / "kit.tmp"
tmp.write_text(json.dumps(config))
tmp.replace(sdk / "kit.json")
PY
echo "Natywny kompilator Qt WASM jest gotowy."
