<!-- Entries in each category are sorted by merge time, with the latest PRs appearing first. -->

# Changelog

All notable changes to this project will be documented in this file.

The format is based on a mixture of [Keep a Changelog] and [Common Changelog].
This project adheres to [Semantic Versioning], with the exception that minor
releases may include breaking changes.

## [Unreleased]

### Added

- ✨ Request device status and queue length in parallel with
  `QDMI_DEVICE_PROPERTY_STATUSSNAPSHOT` ([#101]) ([**@burgholzer**])

### Fixed

- 🐛 Refresh the selected backend's status on each query in an open session
  ([#101]) ([**@burgholzer**])

## [1.3.0] - 2026-12-22

### Added

- ✨ Reuse an open QDMI device in Pulser's `QDMIConnection` with `device=`
  ([#86]) ([**@burgholzer**])
- 📦 Include MQT Core in `pasqal-qdmi[pulser]` so you can use `QDMIConnection`
  with a single extra ([#86]) ([**@burgholzer**])
- ✨ Use `pasqal-qdmi` to print the installed package version or locate the
  device catalogue, native library, headers, and CMake package ([#86])
  ([**@burgholzer**])
- ✨ Expose failure reasons per program through `JobProperty.FAILURE_REASONS`
  and include them in Pulser exceptions ([#57]) ([**@marcelwa**])
- ✨ Expose typed aliases for custom QDMI values in Python. Pass `backend` and
  `project_id` to `open_device` or Pulser’s `QDMIConnection` ([#69])
  ([**@marcelwa**])
- 📦 Ship installable C++ archives for Linux, macOS, and Windows with GitHub
  Releases ([#55]) ([**@marcelwa**], [**@denialhaag**])
- ✨ Set HTTP request timeouts in milliseconds. Use
  `QDMI_DEVICE_SESSION_PARAMETER_REQUESTTIMEOUT` with a `uint64_t` in C or
  `request_timeout_ms` in Python ([#67]) ([**@burgholzer**])
- 🧪 Run the shared QDMI device conformance tests with an offline fixture
  ([#21]) ([**@marcelwa**], [**@burgholzer**])
- 📦 Provide wheels for Windows ARM64 ([#42]) ([**@burgholzer**])

### Changed

- 💥 Select the backend with the standard QDMI `BACKEND` session parameter
  instead of the custom selector ([#70]) ([**@marcelwa**], [**@burgholzer**])
- 💥 Select the project with the standard QDMI `PROJECTID` session parameter or
  the Python `project_id` keyword ([#68]) ([**@burgholzer**])
- ⬆️ Require MQT Core 4.3.0 or later for the Python integrations ([#67])
  ([**@burgholzer**])
- ⬆️ Update [munich-quantum-toolkit/workflows] to `v3.1.1` ([#22], [#88])
  ([**@denialhaag**])
- ⬆️ Require CMake 3.28 or newer for source builds ([#41]) ([**@denialhaag**])

### Fixed

- 🐛 Retry a failed metadata or result request once for transient errors. Both
  attempts share the configured timeout ([#56]) ([**@marcelwa**])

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

[Unreleased]: https://github.com/munich-quantum-software/pasqal-qdmi-device/compare/v1.3.0...main
[1.3.0]: https://github.com/munich-quantum-software/pasqal-qdmi-device/releases/tag/v1.3.0
[1.2.1]: https://github.com/munich-quantum-software/pasqal-qdmi-device/releases/tag/v1.2.1
[1.2.0]: https://github.com/munich-quantum-software/pasqal-qdmi-device/releases/tag/v1.2.0
[1.1.0]: https://github.com/munich-quantum-software/pasqal-qdmi-device/releases/tag/v1.1.0
[1.0.0]: https://github.com/munich-quantum-software/pasqal-qdmi-device/releases/tag/v1.0.0

<!-- PR links (sorted by PR number in descending order) -->

[#101]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/101
[#88]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/88
[#86]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/86
[#70]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/70
[#69]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/69
[#68]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/68
[#67]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/67
[#57]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/57
[#56]: https://github.com/munich-quantum-software/pasqal-qdmi-device/pull/56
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
