alias bn := build_novad
alias bm := build_manager

build_novad:
    cross build --target aarch64-linux-android --release

build_manager: build_novad
    cp target/aarch64-linux-android/release/novad manager/app/src/main/jniLibs/arm64-v8a/libnovad.so
    cd manager && ./gradlew aDebug

clippy:
    cargo fmt
    cross clippy --target aarch64-linux-android --release
