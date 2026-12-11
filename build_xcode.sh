test -d build_macos_unit_test_xcode && rm -rf build_macos_unit_test_xcode
cmake -S . -B build_macos_unit_test_xcode -G Xcode \
                    -DCMAKE_OSX_ARCHITECTURES=arm64 \
                    -DIGL_WITH_METAL=OFF \
                    -DIGL_WITH_VULKAN=ON \
                    -DIGL_WITH_OPENGL=OFF \
                    -DIGL_WITH_TESTS=ON \
                    -DIGL_DEPLOY_DEPS=OFF \
                    -DIGL_WITH_SAMPLES=OFF \
                    -DIGL_WITH_SHELL=OFF \
                    -DIGL_WITH_IGLU=ON \
                    -DIGL_USE_GLSLANG=ON