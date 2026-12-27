#ifndef GH_GAME_SLOT1_NATIVE_H
#define GH_GAME_SLOT1_NATIVE_H
#include "game_slot_machine.h"
/* Original1DFB98 B60 member. Slot2 remains the existing shared A90
 * implementation at R006 allocation+B60; never alias these controllers. */
typedef struct {
  uint8_t *bytes;
  size_t size;
  uint8_t constructed;
  gh_slot_reel_move reels[3];
  gh_id_base hud, help;
  gh_custom_id_work hud_work[10], help_work[2];
} gh_slot1_native;
static inline int gh_slot1_construct_001dfb98(gh_slot1_native *s, uint8_t *p, size_t size)
{
  if (!s || !p || size != 0xb60)
    return 0;
  if (s->constructed)
    return s->bytes == p && s->size == size;
  memset(p, 0, 0x54);
  gh_casino_hall_word(p + 0x54, 0);
  for (unsigned i = 0; i < 3; ++i) {
    uint8_t *r = p + 0x58 + i * 0x108;
    /* Shared original1E8DA8 base, followed by the actual1E7E18 subclass.
   * B4 and other untouched guest scratch retain allocation contents. */
    memset(r, 0, 0x54);
    for (unsigned k = 0; k < 21; ++k)
      gh_casino_hall_word(r + 0x54 + k * 4, 9);
    gh_casino_hall_word(r + 0xa8, 9);
    gh_casino_hall_word(r + 0xac, 9);
    unsigned count = gh_slot_machine_u16(r + 0xb4);
    if (count <= 21)
      gh_casino_hall_word(r + 0xb0, count ? 9 : 0);
    memset(&s->reels[i], 0, sizeof(s->reels[i]));
    gh_slot_reel_reset_001e8e88(&s->reels[i].reel);
    gh_casino_hall_word(r + 0xc0, 0);
    gh_casino_hall_word(r + 0xbc, 0x3e097a6e);
    gh_casino_hall_word(r + 4, 0);
    gh_casino_hall_word(r + 8, 0);
    gh_casino_hall_word(r + 12, 0);
    s->reels[i].speed_limit = gh_slot_reel_float(0x3e097a6e);
  }
  memset(p + 0x370, 0, 0x54); /* Original stick1E7960. */
  gh_casino_hall_id_ctor(p + 0x4d0, &s->hud);
  for (unsigned i = 0; i < 10; ++i)
    gh_slot_machine_custom_ctor(p + 0x520 + i * 0x7c, &s->hud_work[i]);
  gh_casino_hall_id_ctor(p + 0xa00, &s->help);
  for (unsigned i = 0; i < 2; ++i)
    gh_slot_machine_custom_ctor(p + 0xa50 + i * 0x7c, &s->help_work[i]);
  gh_slot_machine_half(p + 0x48c, 0xffff);
  gh_casino_hall_word(p + 0x490, 9);
  const unsigned zero[] = {0x4b0, 0x4b4, 0x4b8, 0x4bc, 0x498};
  for (unsigned i = 0; i < 5; ++i)
    gh_casino_hall_word(p + zero[i], 0);
  gh_slot_machine_half(p + 0x4c2, 0);
  gh_slot_machine_half(p + 0xb50, 0);
  gh_slot_machine_half(p + 0xb52, 0);
  s->bytes = p;
  s->size = size;
  s->constructed = 1;
  return 1;
}
static inline int gh_slot1_abort_constructed(gh_slot1_native *s)
{
  if (!s)
    return 1;
  if (s->hud.initialized || s->hud.owns_run || s->hud.entries || s->help.initialized || s->help.owns_run ||
      s->help.entries)
    return 1;
  memset(s, 0, sizeof(*s));
  return 0;
}
#endif
