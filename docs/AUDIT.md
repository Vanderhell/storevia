# Storevia audit register

## Inventory and migration

- 7 public callable APIs and 7 implementation translation units.
- Every callable API has a direct maintained test and preserved module test source.
- Public names and installed headers use the `storevia_` namespace under `include/storevia/`.
- A normalized production body comparison verified identical behavior for 7/7 functions; internal path map is retained in the central audit catalog.

## Current validation

- The prior repository records a historical suite marker for an earlier test firmware. It is not current source revision API-level hardware verification.
- GCC 16.1.0 strict Debug and Release each pass **22/22 CTest** entries. The seven preserved module implementations compile as a separate target. The installed Release package consumer passes **1/1**.
- Clang/MSVC, sanitizer, and exact-commit Actions results remain pending; see [Testing](TESTING.md).
- ESP32-S3 per-API validation: **HW NOT VERIFIED** until the new firmware is run and its output recorded.
- Per-API cycles and isolated flash/RAM/stack: **NOT MEASURED** for this source revision.

## Remaining audit work

- Independently review all seven implementations and the actual numerical/error contracts; direct call coverage does not establish semantic completeness.
- Verify test-oracle independence, output preservation and boundary coverage against each public contract.
- Complete available host compiler/sanitizer checks and exact-commit Actions verification.
- Complete current hardware validation where the authorized test device can be positively identified and safely used.

No production algorithm change is intended in the namespace/build migration.
