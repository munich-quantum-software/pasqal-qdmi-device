# Pasqal QDMI Device Agent Guide

Follow the [development policy](docs/development.md) for code, testing and
contributions. Check [capabilities](docs/capabilities.md) before changing a
provider boundary. Use [maintenance](docs/maintenance.md) for builds, live
checks, documentation and releases.

## Scope and design

- Inspect the working tree and preserve unrelated changes. Keep reviews and
  audits read-only unless changes are requested. Complete authorized work
  through validation. If blocked, finish independent checks and report the gap.
- Trace a real sequence from Pulser through QDMI to the cloud request and back
  to the caller. Preserve released contracts and deliberate limits. Check
  whether a constraint comes only from a fixture or an unreleased design.
- Prevent unnecessary work at its source. Reuse C++20, existing dependencies and
  MQT Core's discovery and bindings. Check native and Python consumers
  independently.
- After a substantial change, revisit the largest remaining cost or complexity.
  Test the strongest simpler alternative with a real caller. Continue within
  scope while a feasible check could materially change the decision.

## Pasqal contracts

- Preserve the QDMI C ABI, `PASQAL_` prefix and installed
  [device IDs](docs/device_catalog.md). Keep exceptions inside the C++
  implementation. Check handles, buffer sizes and status codes. Keep sessions
  alive until their jobs are freed. Serialize calls on each session and its
  jobs.
- Keep pulse construction in Pulser. The native device in `src/` accepts bound,
  measured Pulser abstract JSON. Check the
  [Pulser connection](docs/pulser-api.md) in `python/pasqal/qdmi/` separately
  from direct QDMI use.
- Each submission creates one closed batch. Preserve input indices, accepted
  batch and job IDs, and [atom ordering](docs/usage.md#interpret-atom-ordering).
  With three atoms, exciting only the first gives `100` in Pulser and `001` in
  MQT Core. Preserve leading zeros.
- Follow the [recovery rules](docs/capabilities.md#submission-and-recovery). A
  lost response can hide an accepted submission. Never repeat a submission
  automatically. Retry safe reads or reopen a known batch. Check final status
  after requesting cancellation.

## Offline validation

- Extend tests in `test/` for observable behavior. Exercise malformed replies,
  timeouts and lost submissions with local HTTP fixtures. Check ordering and
  counts independently. Diagnose failures before changing assertions and verify
  surviving regression coverage before pruning tests.
- Run `cmake --preset release`, `cmake --build --preset release` and
  `ctest --preset release`. Use `-R DeviceConformance` for the shared suite and
  `cmake -P test/install.cmake` for the installed consumer.
- Start with `uvx nox -s tests-3.14`. Use `uvx nox -s tests minimums` for the
  supported matrix. Run `uvx nox -s lint` before submission. Inspect the final
  diff and rerun affected checks after edits.
- For performance claims, compare end-to-end cost and output quality against a
  baseline. Include an independent input and a case that could regress. Keep
  experiments, task reports and machine setup outside the repository. Keep
  generated output in `build/` and `docs/_build/`, outside commits.

## Live access

`EMU_FREE` is a cloud emulator. Keep live tests and authenticated notebook
execution explicit, small and bounded. Use `uvx nox -s live-tests` only for
`EMU_FREE`. Obtain separate authorization for hardware and billed emulators.
Never print or commit credentials or authentication responses.

## Documentation and contributions

- Use `///` for Doxygen and `//` for implementation comments. Preserve license
  notices. Explain current behavior in established terms and keep review history
  out of public text. Build with `uvx nox --non-interactive -s docs`. Mark cells
  requiring credentials with `:tags: [skip-execution]`.
- Group related user-visible changes in `CHANGELOG.md`. End entries with the PR
  and all human contributor links, e.g. `([#123]) ([**@username**])`, without a
  period. Define links at the bottom.
- Follow the
  [commit and PR rules](docs/development.md#commits-and-contributions). Use
  signed, gitmoji-led commits. Preserve human attribution and credit AI with
  `Assisted-by`, never `Co-authored-by`. Publish only within explicit
  authorization. Begin agent-authored or edited public bodies with
  `🤖 *AI text below* 🤖`. Titles are exempt. Report local, hosted, cloud and
  hardware validation separately from publication.
