# Storevia audit register

## API inventory and provenance

- **8/8 callable public APIs** are declared in `include/storevia/` and have separate direct tests.
- Seven operations were already in the standalone library; their normalized implementation bodies match the preserved baseline. The saturating remaining-budget operation was part of the accepted Storevia inventory but missing from the standalone implementation. Its original header, source and test were hash-preserved under `tests/oracle/accepted_budget_reference/`; it is now included as an eighth API with a namespaced public header, implementation and independent widened-reference test.
- The remaining-budget operation returns `max(budget - consumed, 0)` for unsigned 32-bit values. It does not perform modular subtraction.
- Original module source, tests and hardware records are preserved under `tests/oracle/`. These snapshots are excluded from installation.

## Confirmed defects and corrections

1. **Product inventory omission:** the accepted remaining-budget primitive lacked a public implementation despite an accepted source and oracle record. Restored it and added a fixed-seed one-million-case differential test plus boundary Cartesian cases.
2. **MSVC test build path:** verbose generated oracle target/source names caused a reproducible MSVC C1083 `compiler generated file` failure. CMake now uses short hashed executable targets and short generated source filenames; the full MSVC Debug and Release builds now pass.

No other production algorithm was changed.

## Current local validation

- GCC 16.1.0 Debug/Release: **24/24 CTest PASS** each.
- MSVC 19.42.34444 Debug/Release: **24/24 PASS** each.
- ClangCL 19.1.5 Debug/Release: **24/24 PASS** each.
- Preserved module-source compile target: PASS on all six configurations.
- Installed CMake package consumer, including the restored API: **1/1 PASS**.
- GCC ASan/UBSan: **NOT RUN**; the installed Windows GCC cannot link `-lasan` or `-lubsan`.
- Remote CI for commit `a6ea34eb35cb7b974a5478a171303a43371df58e`: NOT RUN; all eight jobs were blocked before steps by GitHub's account payment/spending-limit restriction ([workflow](https://github.com/Vanderhell/storevia/actions/runs/45861529459)). Current ESP32-S3 API validation: HW NOT VERIFIED. Per-API timing and isolated memory: NOT MEASURED.

Passing these test matrices does not constitute exhaustive mathematical proof. Review remaining detailed contract and oracle-equivalence coverage before declaring the library release-ready.
