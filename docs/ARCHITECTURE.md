# Architecture

- `include/storevia/` contains the eight installed public operation headers and aggregate header.
- `src/` contains one C99 translation unit per public operation.
- `tests/` contains direct tests, an installed-package consumer, and test-only compatibility headers.
- `tests/oracle/legacy_modules/` retains historical source and oracle snapshots for opt-in validation; these are not installed or linked into the production target.
- `docs/` records public contracts, validation, and measurements.

CMake builds the static target `Storevia::Storevia`, exports package config files for `find_package(Storevia CONFIG)`, and provides unique `STOREVIA_*` options. Production source membership is explicit; tests and retained module checks are opt-in.

For direct integration, include `include/` and compile only the selected `src/<operation>.c` files. Public APIs use the `storevia_` prefix. The product target declares no required heap, operating-system, or external-library dependency.
