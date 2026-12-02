#ifndef GH_SCREEN_TEXTURE_H
#define GH_SCREEN_TEXTURE_H
#include "display_state.h"
#ifdef __cplusplus
extern "C" {
#endif
/* MIT godhand/scrTex.h names the actual0xB0 screen texture records. Unknown
 * bytes remain retained state, never pointers into manufactured surfaces. */
typedef struct {
 uint8_t used,kind,flag,preserved03;uint16_t width,height;uint32_t field08;
 uint8_t preserved0c[12];uint64_t tex0,field20;uint8_t preserved28[0x88];
} gh_screen_texture;
typedef struct {gh_screen_texture slot[5];uint8_t initialized;} gh_screen_textures;
/* Exact known writes of30CF10. Width/height come from canonical display;
 * the fourth slot base comes from the live canonical3C11AC scalar, initially
 * read by display_state_from_elf. It is never a host pointer.
 * Does not allocate pixels, upload textures or perform presentation. */
gh_display_status gh_screen_textures_initialize_0030cf10(gh_screen_textures *,const gh_display_state *);
/* Current native512x448 display geometry can register these descriptors.
 * This validates metadata only, not availability of any GS texture content. */
gh_display_status gh_screen_textures_validate_native(const gh_screen_textures *);
#ifdef __cplusplus
}
#endif
#endif
