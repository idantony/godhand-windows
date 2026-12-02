#ifndef GH_FRAME_SYSTEM_WORDS_H
#define GH_FRAME_SYSTEM_WORDS_H
#include "boot.h"
#include <string.h>

/* 30B078 and 30B088 return to this five-word clear at the head of the
 * frame loop. The field sample at +214 has a separate lifetime. */
static inline void gh_frame_clear_system_words_0030ad10(gh_boot_work *work)
{
    memset((uint8_t *)work+0x58c,0,0x14);
}
#endif
