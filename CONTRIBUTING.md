# Contributing

Keep changes focused on the existing storage and transfer operations. Preserve C99 compatibility, public contracts, deterministic behavior, caller ownership, and the library's no-required-heap/no-OS design.

Before submitting a change, configure with strict warnings and tests enabled:

```sh
cmake -S . -B build -DSTOREVIA_BUILD_TESTS=ON -DSTOREVIA_BUILD_ARCHIVED_MODULE_TESTS=ON -DSTOREVIA_BUILD_MODULE_SOURCE_CHECKS=ON -DSTOREVIA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Run the suite in Release too. Add a deterministic regression test for each confirmed defect; do not weaken existing oracle checks. Keep platform-specific tooling optional and test-only.
