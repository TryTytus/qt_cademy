#!/usr/bin/env bash
set -eo pipefail
source /opt/emsdk/emsdk_env.sh >/dev/null
export EMCC_CORES=2
job=/tmp/job
if [[ ${1:-} == --prepare ]]; then
    cmake -G Ninja \
        -DCMAKE_TOOLCHAIN_FILE=/opt/qt/6.8.3/wasm_singlethread/lib/cmake/Qt6/qt.toolchain.cmake \
        -DQT_HOST_PATH=/opt/qt/6.8.3/gcc_64 -DCMAKE_BUILD_TYPE=Release \
        -S "$job/src" -B "$job/build"
    cmake --build "$job/build" -j2
    for asset in lesson.html lesson.js lesson.wasm qtloader.js qtlogo.svg; do
        test -s "$job/build/$asset"
    done
    # Remove the starter object so even equal source timestamps trigger a rebuild.
    rm "$job/build/lesson.wasm" "$job/build/CMakeFiles/lesson.dir/main.cpp.o"
    mv "$job" /opt/seed
    chmod -R a+rX /opt/seed
else
    export EM_FROZEN_CACHE=1
    # Keep the timestamps used by Ninja to track the cached CMake configuration.
    echo '[Qt] Przygotowanie projektu'
    cp -R --preserve=timestamps /opt/seed "$job"
    cat "${1:--}" > "$job/src/main.cpp"
    # Preview builds link all of static Qt again. Skip release-level optimization
    # of the whole module and bound Binaryen threads under amd64 emulation.
    # Generate Embind wrappers that work under the preview's script-src policy.
    export EMCC_CFLAGS="-O1 -sDYNAMIC_EXECUTION=0" BINARYEN_CORES=2
    echo '[Qt] Kompilacja main.cpp i linkowanie WebAssembly'
    cmake --build "$job/build" -j2
    echo '[Qt] Kopiowanie podglądu'
    cd "$job/build"
    cp lesson.wasm lesson.js lesson.html qtloader.js qtlogo.svg /output/
fi
