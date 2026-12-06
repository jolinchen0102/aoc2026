cmake -S . -B build -G Ninja
ninja -C build # only need to call ninja if in build dir


ninja -C build day04_part1          # one target instead of all 18
ninja -C build -t targets all       # list what's available
ninja -C build -t clean             # wipe objects, keep the cmake config


# sanitizers (ASan + UBSan)
cmake -S . -B build-asan -G Ninja -DAOC_SANITIZE=ON
ninja -C build-asan

# optimized, no hardening, no logging
cmake -S . -B build-release -G Ninja -DCMAKE_BUILD_TYPE=Release
ninja -C build-release
