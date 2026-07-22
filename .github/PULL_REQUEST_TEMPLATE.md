## Description

<!-- Brief description of the changes. -->

## Type of Change

- [ ] Bug fix (non-breaking change which fixes an issue)
- [ ] New feature (non-breaking change which adds functionality)
- [ ] Breaking change (fix or feature that would cause existing functionality to not work as expected)
- [ ] Refactor (code change that neither fixes a bug nor adds a feature)
- [ ] Documentation update
- [ ] CI/CD improvement

## Components Changed

- [ ] UAPI headers (`uapi/`)
- [ ] Kernel module (`kernel/`)
- [ ] Userspace daemon (`userspace/`)
- [ ] Manager app (`manager/`)
- [ ] JS library (`js/`)
- [ ] Build system / CI
- [ ] Documentation

## Testing

<!-- Describe how you tested your changes. -->

- [ ] `cargo build --target aarch64-linux-android --release` passes
- [ ] `cargo clippy --target aarch64-linux-android --release` passes
- [ ] `cargo fmt --check` passes
- [ ] Kernel module compiles
- [ ] Manager app builds (`./gradlew aDebug`)
- [ ] Tested on device (if applicable)

## Checklist

- [ ] My code follows the project's style guidelines
- [ ] I have performed a self-review of my code
- [ ] I have commented my code, particularly in hard-to-understand areas
- [ ] I have updated the documentation accordingly
- [ ] My changes generate no new warnings
- [ ] New and existing unit tests pass locally
