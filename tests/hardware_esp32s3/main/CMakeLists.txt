set(ROOT "${CMAKE_CURRENT_LIST_DIR}/../../..")
set(HW_TEST_SOURCES
"${ROOT}/tests/dma_chunk_count_u32_differential.c"
"${ROOT}/tests/dma_descriptor_span_u32_differential.c"
"${ROOT}/tests/dma_last_chunk_u32_differential.c"
"${ROOT}/tests/eeprom_max_wear_slot_u32_test.c"
"${ROOT}/tests/eeprom_min_wear_slot_u32_test.c"
"${ROOT}/tests/opt_budget_remaining_u32_differential.c"
"${ROOT}/tests/opt_stagnation_count_u32_test.c"
"${ROOT}/tests/pool_block_index_u32_test.c"
"${ROOT}/tests/package_consumer/main.c"
)
set(HW_LIBRARY_SOURCES
"${ROOT}/src/dma_descriptor_span_u32.c"
"${ROOT}/src/dma_chunk_count_u32.c"
"${ROOT}/src/dma_last_chunk_u32.c"
"${ROOT}/src/eeprom_max_wear_slot_u32.c"
"${ROOT}/src/eeprom_min_wear_slot_u32.c"
"${ROOT}/src/opt_budget_remaining_u32.c"
"${ROOT}/src/opt_stagnation_count_u32.c"
"${ROOT}/src/pool_block_index_u32.c"
)
idf_component_register(SRCS "runner.c" "hw_trace.c" ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  INCLUDE_DIRS "${ROOT}/include" "${ROOT}/src" "${ROOT}/tests")
set_source_files_properties("runner.c" ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG")
set_source_files_properties(${HW_LIBRARY_SOURCES}
  PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG;-finstrument-functions" )
set_source_files_properties("${ROOT}/tests/dma_chunk_count_u32_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_0)
set_source_files_properties("${ROOT}/tests/dma_descriptor_span_u32_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_1)
set_source_files_properties("${ROOT}/tests/dma_last_chunk_u32_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_2)
set_source_files_properties("${ROOT}/tests/eeprom_max_wear_slot_u32_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_3)
set_source_files_properties("${ROOT}/tests/eeprom_min_wear_slot_u32_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_4)
set_source_files_properties("${ROOT}/tests/opt_budget_remaining_u32_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_5)
set_source_files_properties("${ROOT}/tests/opt_stagnation_count_u32_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_6)
set_source_files_properties("${ROOT}/tests/pool_block_index_u32_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_7)
set_source_files_properties("${ROOT}/tests/package_consumer/main.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_9)
