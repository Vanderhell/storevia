#include <storevia/eeprom_min_wear_slot_u32.h>
#include <assert.h>
#include <stdint.h>
#include <stddef.h>
static uint32_t state=UINT32_C(0x4727C0DE);
static uint32_t next_u32(void){state^=state<<13;state^=state>>17;state^=state<<5;return state;}
int main(void){
 uint32_t a[32],i,j,round; size_t index=77u;
 const uint32_t edge[]={0u,1u,UINT32_C(0x7fffffff),UINT32_C(0x80000000),UINT32_MAX};
 assert(storevia_eeprom_min_wear_slot_u32(edge,5u,&index)&&index==0u);
 {uint32_t tie[]={UINT32_MAX,7u,7u,8u};assert(storevia_eeprom_min_wear_slot_u32(tie,4u,&index)&&index==1u);}
 assert(!storevia_eeprom_min_wear_slot_u32(edge,0u,&index)&&index==1u);
 assert(!storevia_eeprom_min_wear_slot_u32(edge,5u,NULL));
 assert(!storevia_eeprom_min_wear_slot_u32(NULL,5u,&index)&&index==1u);
 for(round=0u;round<100000u;++round){size_t n=(size_t)(next_u32()%32u)+1u;size_t expected=0u;for(i=0u;i<(uint32_t)n;++i)a[i]=next_u32();for(j=1u;j<(uint32_t)n;++j)if(a[j]<a[expected])expected=j;index=SIZE_MAX;assert(storevia_eeprom_min_wear_slot_u32(a,n,&index)&&index==expected);}
 return 0;
}
