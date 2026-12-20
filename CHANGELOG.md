<!-- Entries in each category are sorted by merge time, with the latest PRs appearing first. -->

# Changelog

All notable changes to this project will be documented in this file.

The format is based on a mixture of [Keep a Changelog] and [Common Changelog].
This project adheres to [Semantic Versioning], with the exception that minor
releases may include breaking changes.

## [Unreleased]

### Added

- ✨ Reuse an open QDMI device in Pulser's `QDMIConnection` with `device=`
  ([#86]) ([**@burgholzer**])
- 📦 Include MQT Core in `pasqal-qdmi[pulser]` so you can use `QDMIConnection`
  with a single extra ([#86]) ([**@burgholzer**])
- ✨ Use `pasqal-qdmi` to print the installed package version or locate the
  device catalogue, native library, headers, and CMake package ([#86])
  ([**@burgholzer**])
- ✨ Expose typed QDMI aliases in `pasqal.qdmi.constants` and accept `backend`
  and `project_id` in `open_device` and Pulser’s `QDMIConnection` ([#69])
  ([**@marcelwa**])
- 📦 Ship installable C++ archives for Linux, macOS, and Windows with GitHub
  Releases ([#55]) ([**@marcelwa**], [**@denialhaag**])
- ✨ Configure per-request timeouts for Pasqal Cloud device sessions. The Python
  integration requires MQT Core 4.3 ([#67]) ([**@burgholzer**])
- 🧪 Run the shared QDMI conformance checks against the Pasqal loopback fixture
  ([#21]) ([**@marcelwa**], [**@burgholzer**])
- 📦 Provide Windows ARM64 wheels for the Pasqal QDMI device ([#42])
  ([**@burgholzer**])

### Changed

- 💥 Replace the custom Pasqal backend selector with the standard QDMI `BACKEND`
  session parameter ([#70]) ([**@marcelwa**], [**@burgholzer**])
- ♻️ Select the Pasqal project with the standard QDMI device session parameter
  and the Python `project_id` keyword ([#68]) ([**@burgholzer**])
- ⬆️ Update [munich-quantum-toolkit/workflows] to `v3.0.0` ([#22])
  ([**@denialhaag**])
- ⬆️ Require CMake 3.28 or newer for source builds ([#41]) ([**@denialhaag**])

## [1.2.1] - 2026-11-15

### Changed

- ⬆️ Update MQT Core to 4.2.1 ([#32]) ([**@marcelwa**], [**@burgholzer**])
- ⬆️ Require Python 3.11.5 or newer ([#32]) ([**@burgholzer**])

## [1.2.0] - 2026-11-10

### Changed

- ⬆️ Update MQT Core to 4.2.0 ([#25]) ([**@denialhaag**])

## [1.1.0] - 2026-11-02

### Added

- 🚨 Set up clang-tidy for C++ static analysis ([#12]) ([**@denialhaag**])
- ✨ Expose regular QDMI sites for the selected backend's atom capacity, indexed
  by program register order ([#15]) ([**@denialhaag**])

### Changed

- ♻️ Rename the `core` extra to `mqt-core` ([#14]) ([**@denialhaag**])

## [1.0.0] - 2026-10-27

### Added

- ✨ Add a Pulser remote connection for `QPUBackend` ([#2])
  ([**@awennersteen**])

### Changed

- 📚 Document installation from PyPI and link to the hosted documentation ([#5])
  ([**@burgholzer**])
- ⚡️ Serialize repeated concrete Pulser sequences once per batch ([#3])
  ([**@burgholzer**])
- ⚡️ Avoid rescanning batches during indexed status and result reads ([#3])
  ([**@burgholzer**])
- ⬆️ Require uv 0.13.4 for development ([#1]) ([**@denialhaag**])

### Fixed

- 🐛 Limit concurrent cloud tests across CI runs to respect EMU_FREE capacity
  ([#9]) ([**@burgholzer**])
- 🐛 Use GitHub CI for credentialed PR documentation builds ([#5])
  ([**@burgholzer**])
- 🐛 Propagate Windows macro protection to native unit tests ([#5])
  ([**@burgholzer**])
- 🐛 Enable PyPI uploads when a GitHub release is published ([#5])
  ([**@burgholzer**])

<!-- Versions -->

[Unreleased]: https://github.com/munich-quantum-software/pasqal-qdmi-device/compare/v1.2.1...main
[1.2.1]: https://github.com/munich-quantum-software/pasqal-qdmi-device/releases/tag/v1.2.1
[1.2.0]: https://github.com/munich-quantum-software/pasqal-qdmi-device/releases/tag/v1.2.0
[1.1.0]: https://github.com/munich-quantum-software/pasqal-qdmi-device/releases/tag/v1.1.0
[1.0.0]: https://github.com/munich-quantum-software/pasqal-qdmi-device/releases/tag/v1.0.0

<!-- PR links (sorted by PR number in descending order) -->

[#86]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/86
[#70]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/70
[#69]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/69
[#68]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/68
[#67]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/67
[#55]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/55
[#42]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/42
[#41]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/41
[#32]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/32
[#25]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/25
[#22]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/22
[#21]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/21
[#15]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/15
[#14]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/14
[#12]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/12
[#9]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/9
[#5]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/5
[#3]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/3
[#2]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/2
[#1]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/1

<!-- Contributors -->

[**@awennersteen**]: https://github.com/awennersteen
[**@marcelwa**]: https://github.com/marcelwa
[**@burgholzer**]: https://github.com/burgholzer
[**@denialhaag**]: https://github.com/denialhaag

<!-- General links -->

[Keep a Changelog]: https://keepachangelog.com/en/1.1.0/
[Common Changelog]: https://common-changelog.org/
[Semantic Versioning]: https://semver.org/spec/v2.0.0.html
[munich-quantum-toolkit/workflows]: https://github.com/munich-quantum-toolkit/workflows
