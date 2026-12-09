test -d build_macos_unit_test && rm -rf build_macos_unit_test
cmake -S . -B build_macos_unit_test -G Ninja \
                    -DCMAKE_OSX_ARCHITECTURES=arm64 \
                    -DIGL_WITH_METAL=ON \
                    -DIGL_WITH_VULKAN=OFF \
                    -DIGL_WITH_OPENGL=OFF \
                    -DIGL_WITH_TESTS=ON \
                    -DIGL_DEPLOY_DEPS=OFF \
                    -DIGL_WITH_SAMPLES=OFF \
                    -DIGL_WITH_SHELL=OFF \
                    -DIGL_WITH_IGLU=ON

cmake --build build_macos_unit_test --target IGLTests --parallel "$(sysctl -n hw.ncpu)"
./build_macos_unit_test/src/igl/tests/IGLTests