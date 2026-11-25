#include <storevia/dma_last_chunk_u32.h>
#include <stdint.h>
#include <stddef.h>
static uint32_t state=UINT32_C(0x2302C0DE);static uint32_t next(void){state^=state<<13;state^=state>>17;state^=state<<5;return state;}
static int check(uint32_t total,uint32_t chunk){uint32_t out=UINT32_C(0xA55AA55A);int ok=storevia_dma_last_chunk_u32(total,chunk,&out);if(total==0||chunk==0)return !ok&&out==UINT32_C(0xA55AA55A)?0:1;if(!ok)return 2;{uint32_t want=total%chunk;if(want==0)want=chunk;if(out!=want||out==0||out>chunk||out>total||(uint64_t)(total-out)%chunk!=0)return 3;}return 0;}
int main(void){uint32_t i,t,c,n=0;static const uint32_t edge[]={0u,1u,2u,UINT32_MAX-1u,UINT32_MAX};for(t=0;t<256;t++)for(c=0;c<256;c++){if(check(t,c))return 1;++n;}for(i=0;i<25;i++){if(check(edge[i%5],edge[(i/5)%5]))return 2;++n;}for(i=0;i<1000000;i++){t=next();c=next();if(check(t,c))return 3;++n;}if(n!=UINT32_C(1065561))return 4;{uint32_t x=9;if(storevia_dma_last_chunk_u32(1,0,&x)||x!=9)return 5;if(storevia_dma_last_chunk_u32(0,1,&x)||x!=9)return 6;if(storevia_dma_last_chunk_u32(1,1,NULL))return 7;}return 0;}
