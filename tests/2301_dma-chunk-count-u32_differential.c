#include <storevia/dma_chunk_count_u32.h>
#include <stdint.h>
#include <stddef.h>
static uint32_t state=UINT32_C(0x2301C0DE);static uint32_t next(void){state^=state<<13;state^=state>>17;state^=state<<5;return state;}
static int check(uint32_t total,uint32_t chunk){uint64_t ref;uint32_t got=UINT32_C(0xA55AA55A);int ok=storevia_dma_chunk_count_u32(total,chunk,&got);if(chunk==0u)return !ok&&got==UINT32_C(0xA55AA55A)?0:1;ref=((uint64_t)total+chunk-1u)/chunk;if(!ok||got!=ref)return 2;if((uint64_t)got*chunk<total||(got!=0u&&(uint64_t)(got-1u)*chunk>=total))return 3;return 0;}
int main(void){uint32_t i,total,chunk,c=0;static const uint32_t edge[]={0u,1u,2u,UINT32_MAX-1u,UINT32_MAX};for(total=0;total<256;total++)for(chunk=0;chunk<256;chunk++){if(check(total,chunk))return 1;++c;}for(i=0;i<25;i++){if(check(edge[i%5],edge[(i/5)%5]))return 2;++c;}for(i=0;i<1000000;i++){total=next();chunk=next();if(check(total,chunk))return 3;++c;}if(c!=UINT32_C(1065561))return 4;{uint32_t v=7;if(storevia_dma_chunk_count_u32(1,0,&v)||v!=7)return 5;if(storevia_dma_chunk_count_u32(1,1,NULL))return 6;}return 0;}
