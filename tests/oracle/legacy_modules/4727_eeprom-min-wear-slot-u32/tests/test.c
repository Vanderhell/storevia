#include "pc_eeprom_min_wear_slot_u32.h"
#include <assert.h>
#include <stdint.h>
#include <stddef.h>
int main(void){
 uint32_t a[]={9u,3u,3u,UINT32_MAX,UINT32_C(0x80000000)}; size_t i=77u;
 assert(pc_eeprom_min_wear_slot_u32(a,5u,&i)&&i==1u);
 assert(!pc_eeprom_min_wear_slot_u32(a,0u,&i)&&i==1u);
 assert(!pc_eeprom_min_wear_slot_u32(a,5u,NULL));
 assert(!pc_eeprom_min_wear_slot_u32(NULL,5u,&i)&&i==1u);
 return 0;
}
