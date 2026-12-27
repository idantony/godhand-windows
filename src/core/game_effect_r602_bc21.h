#ifndef GH_GAME_EFFECT_R602_BC21_H
#define GH_GAME_EFFECT_R602_BC21_H
#include "game_effect_create.h"
#include <string.h>
static inline uint32_t gh_r602_bc21_word(const uint8_t *p)
{
  uint32_t n;
  memcpy(&n, p, 4);
  return n;
}
/* The complete BC21 EST/row, original EM64 factory handle and source epoch
 * are already captured by late_part profile3. Retain that receipt through
 * emitter retirement; do not require the boss's old attack to remain live. */
static inline int gh_effect_r602_bc21_esp_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (!v || !v->payload || v->payload_size != 0x400 || !v->record.bytes || v->record.size != 0x2f0 ||
      (gh_r602_bc21_word(v->payload + 0x23a) != 0x002100bcu &&
       gh_r602_bc21_word(v->payload + 0x23a) != 0x002200bcu &&
       gh_r602_bc21_word(v->payload + 0x23a) != 0x002300bcu) ||
      gh_r602_bc21_word(v->payload + 0x10c) != UINT32_MAX ||
      v->record.bytes[0xbe] != (gh_r602_bc21_word(v->payload + 0x23a) == 0x002100bcu ? 32 : 10) ||
      v->record.bytes[0xbf] || v->record.bytes[0x133] != v->type ||
      (v->type != 4 && v->type != 0x14 && v->type != 0x15 && v->type != 0x1a))
    return 0;
  return gh_effect_em03_esp_is_bound(e, v);
}
#endif
