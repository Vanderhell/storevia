#ifdef HW_PROFILE_MODE
void hw_trace_dump(void);
#endif
#include <stdio.h>
#include <stddef.h>
typedef int (*hw_test_fn)(void);
typedef struct { const char *name; hw_test_fn run; } hw_test_case;
int hw_test_0(void);
static int invoke_0(void) { return hw_test_0(); }
int hw_test_1(void);
static int invoke_1(void) { return hw_test_1(); }
int hw_test_2(void);
static int invoke_2(void) { return hw_test_2(); }
int hw_test_3(void);
static int invoke_3(void) { return hw_test_3(); }
int hw_test_4(void);
static int invoke_4(void) { return hw_test_4(); }
int hw_test_5(void);
static int invoke_5(void) { return hw_test_5(); }
int hw_test_6(void);
static int invoke_6(void) { return hw_test_6(); }
int hw_test_7(void);
static int invoke_7(void) { return hw_test_7(); }
int hw_test_9(void);
static int invoke_9(void) { return hw_test_9(); }
static const hw_test_case tests[] = {
  { "dma_chunk_count_u32_differential", invoke_0 },
  { "dma_descriptor_span_u32_differential", invoke_1 },
  { "dma_last_chunk_u32_differential", invoke_2 },
  { "eeprom_max_wear_slot_u32_test", invoke_3 },
  { "eeprom_min_wear_slot_u32_test", invoke_4 },
  { "opt_budget_remaining_u32_differential", invoke_5 },
  { "opt_stagnation_count_u32_test", invoke_6 },
  { "pool_block_index_u32_test", invoke_7 },
  { "main", invoke_9 },
};
void app_main(void) {
  unsigned passed=0u, first_failed=0u;
  const unsigned total=(unsigned)(sizeof(tests)/sizeof(tests[0]));
  printf("HW_RUNNING|total=%u\n",total);
  for (unsigned i=0u; i<total; ++i) {
    const int rc=tests[i].run();
    if (rc==0) { ++passed; printf("HW_TEST_PASS|index=%u|test=%s\n",i+1u,tests[i].name); }
    else { if(first_failed==0u) first_failed=i+1u; printf("HW_FAIL|index=%u|test=%s|rc=%d\n",i+1u,tests[i].name,rc); }
  }
  if (passed==total) printf("STOREVIA_HW_ALL_PASS|passed=%u/%u|first_failed=0\n",passed,total);
  else printf("STOREVIA_HW_FAIL|passed=%u/%u|first_failed=%u\n",passed,total,first_failed);
#ifdef HW_PROFILE_MODE
  hw_trace_dump();
#endif
}
