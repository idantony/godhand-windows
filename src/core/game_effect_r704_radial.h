#ifndef GH_GAME_EFFECT_R704_RADIAL_H
#define GH_GAME_EFFECT_R704_RADIAL_H
#include "game_effect_create.h"
#include "game_effect_r704_attack.h"
#include <string.h>
static inline uint32_t gh_r704_radial_word(const uint8_t *p)
{
  uint32_t n;
  memcpy(&n, p, 4);
  return n;
}
/* EM65 normal/Heat380C's BD26/27 rows11/12. Full ISO row hashes,
 * registered native factory, actual part and resource epoch remain the
 * existing r704_native certificate's responsibility. No loose type0 gate. */
static inline int gh_r704_radial_row(gh_effect_view r)
{
  return r.bytes && r.size == 0x2f0 && !r.bytes[0x133] && !r.bytes[0x128] &&
         (r.bytes[0xbe] == 40 || r.bytes[0xbe] == 41) && r.bytes[0xbf] == 1 &&
         gh_r704_radial_word(r.bytes + 4) == 0x00a00000u && !gh_r704_radial_word(r.bytes + 0x2a0);
}
static inline int gh_effect_r704_radial_emitter_bound(const gh_game_effects *e,
                                                      const gh_effect_emitter_view *v)
{
  if (!v || !v->payload || v->payload_size != 0x260 || !gh_r704_radial_row(v->record))
    return 0;
  const uint32_t tag = gh_r704_radial_word(v->payload + 0x18c);
  return (tag == 0x002600bdu || tag == 0x002700bdu) && !gh_r704_radial_word(v->payload + 0x110) &&
         gh_effect_r704_native_emitter_is_bound(e, v);
}
static inline int gh_effect_r704_radial_esp_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (!v || v->type || !v->payload || v->payload_size != 0x400 || !gh_r704_radial_row(v->record))
    return 0;
  const uint32_t tag = gh_r704_radial_word(v->payload + 0x23a);
  return (tag == 0x002600bdu || tag == 0x002700bdu) && !gh_r704_radial_word(v->payload + 0x10c) &&
         gh_effect_r704_native_esp_is_bound(e, v);
}
#endif
