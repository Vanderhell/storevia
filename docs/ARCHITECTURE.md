# Architecture

- `include/storevia/` contains the seven installed public headers.
- `src/` contains one C99 translation unit per public operation.
- `tests/` contains direct tests, an installed-package consumer, and test-only compatibility headers.
- `modules/` retains source and test snapshots used by optional local validation; these are not installed.
- `docs/` records public contracts, validation, and measurements.

CMake builds the static target `Storevia::Storevia`, exports package config files for `find_package(Storevia CONFIG)`, and provides unique `STOREVIA_*` options. Production source membership is explicit; tests and retained module checks are opt-in.

For direct integration, include `include/` and compile only the selected `src/<operation>.c` files. Public APIs use the `storevia_` prefix. The product target declares no required heap, operating-system, or external-library dependency.
