#ifndef GH_GAME_SAVED_SCALAR_H
#define GH_GAME_SAVED_SCALAR_H
#include <stdint.h>

/* Convert a serialized signed halfword times a positive binary32 scale.
 * The magnitude fits 16 bits; the exact product needs at most 39 bits.
 * Discarding low significand bits implements toward-zero for either sign. */
static inline uint32_t gh_saved_s16_scaled_chopzero(uint16_t encoded,uint32_t factor)
{
 const int value=encoded<0x8000?(int)encoded:(int)encoded-0x10000;
 if(!value)return 0;
 const unsigned magnitude=(unsigned)(value<0?-value:value);
 const uint64_t product=(uint64_t)magnitude*((factor&0x7fffffu)|0x800000u);
 unsigned high=0;
 for(uint64_t remaining=product;remaining>>=1;)high++;
 const int exponent=(int)high+(int)(factor>>23)-150;
 const uint64_t significand=high>23?product>>(high-23):product<<(23-high);
 return (value<0?0x80000000u:0)|((uint32_t)(exponent+127)<<23)|
        ((uint32_t)significand&0x7fffffu);
}
#endif
