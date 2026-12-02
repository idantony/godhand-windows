#ifndef GH_NATIVE_EFFECT_SPRITE_H
#define GH_NATIVE_EFFECT_SPRITE_H
#include <stdint.h>
/* Both existing strip producers preserve their authored GS IIP bit. In
 * particular 2E1A08 emits flat54 for the grenade-gradient record as well as
 * Gouraud5C for its other gradient records. This does not rewrite PRIM. */
static inline int gh_native_effect_sprite_primitive(uint32_t callee,uint32_t prim)
{
    if(callee==0x2ec398||callee==0x2edf70||callee==0x2e1a08)
        return prim==0x54||prim==0x5c;
    return prim==(callee==0x2e4e70?0x5b:0x54);
}
#endif
