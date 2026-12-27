#ifndef GH_GAME_SLOT_MACHINE_H
#define GH_GAME_SLOT_MACHINE_H
#include "game_slot_reel_move.h"
#include "game_casino_hall.h"
#include "game_custom_id.h"
/* Slot2's originalA90 allocation, shared byR005 andR006's+B60 member.
 * Original guest pointers are never replaced by truncated host pointers. */
typedef struct {
  uint8_t *bytes;
  size_t size;
  uint8_t constructed, bound;
  gh_slot_reel_move reels[3];
  const void *stick;
  gh_id_base hud, help;
  gh_custom_id_work hud_work[10], help_work[2];
  uint32_t layer[12];
  uint16_t area;
} gh_slot2_native;
static inline uint16_t gh_slot_machine_u16(const uint8_t *p)
{
  return (uint16_t)((uint16_t)p[0] | (uint16_t)p[1] << 8);
}
static inline void gh_slot_machine_half(uint8_t *p, uint16_t n)
{
  memcpy(p, &n, 2);
}
static inline void gh_slot_machine_custom_ctor(uint8_t *p, gh_custom_id_work *w)
{
  const unsigned offsets[] = {0, 4, 8, 0x28, 0x48, 0x5c};
  for (unsigned k = 0; k < 6; k++)
    gh_casino_hall_word(p + offsets[k], 0);
  gh_custom_id_construct_002d5d60(w);
}
static inline int gh_slot2_construct_001e4730(gh_slot2_native *s, uint8_t *p, size_t size)
{
  if (!s || !p || size != 0xa90)
    return 0;
  if (s->constructed)
    return s->bytes == p && s->size == size;
  memset(p, 0, 0x54);
  gh_casino_hall_word(p + 0x54, 0);
  for (unsigned i = 0; i < 3; i++) {
    uint8_t *r = p + 0x58 + i * 0xe8;
    memset(r, 0, 0x54);
    for (unsigned k = 0; k < 21; k++)
      gh_casino_hall_word(r + 0x54 + k * 4, 9);
    gh_casino_hall_word(r + 0xa8, 9);
    gh_casino_hall_word(r + 0xac, 9);
    /* Base constructor samples a null scroll before B4 has an authored count.
   * Its previous-result scratch is unspecified when that untouched count
   * points outside the21 cells; preserve it rather than manufacture a view. */
    unsigned count = gh_slot_machine_u16(r + 0xb4);
    if (count <= 21)
      gh_casino_hall_word(r + 0xb0, count ? 9 : 0);
    gh_casino_hall_word(r + 0xc0, 0);
    gh_casino_hall_word(r + 0xbc, 0x3e097a6e);
    memset(&s->reels[i], 0, sizeof(s->reels[i]));
    gh_slot_reel_reset_001e8e88(&s->reels[i].reel);
    s->reels[i].speed_limit = gh_slot_reel_float(0x3e097a6e);
  }
  memset(p + 0x310, 0, 0x58); /* stick constructor1E7960 */
  gh_casino_hall_id_ctor(p + 0x400, &s->hud);
  for (unsigned i = 0; i < 10; i++)
    gh_slot_machine_custom_ctor(p + 0x450 + i * 0x7c, &s->hud_work[i]);
  gh_casino_hall_id_ctor(p + 0x930, &s->help);
  for (unsigned i = 0; i < 2; i++)
    gh_slot_machine_custom_ctor(p + 0x980 + i * 0x7c, &s->help_work[i]);
  gh_slot_machine_half(p + 0x3d0, 0xffff);
  gh_slot_machine_half(p + 0xa80, 0);
  gh_casino_hall_word(p + 0x3dc, 0);
  s->bytes = p;
  s->size = size;
  s->area = 0xffff;
  s->constructed = 1;
  return 1;
}
static inline int gh_slot2_set_layers_001e6780(gh_slot2_native *s, const uint8_t *row, size_t bytes)
{
  if (!s || !s->constructed || !row || bytes != 48)
    return 0;
  for (unsigned i = 0; i < 12; i++) {
    uint32_t value = (uint32_t)row[i * 4] | (uint32_t)row[i * 4 + 1] << 8 | (uint32_t)row[i * 4 + 2] << 16 |
                     (uint32_t)row[i * 4 + 3] << 24;
    s->layer[i] = value;
    gh_casino_hall_word(s->bytes + 0x3a0 + i * 4, value);
  }
  return 1;
}
/* Actual1E47C0's data portion. The caller must execute1E67A8's native
 * layer operations before acknowledging completion of the whole initialize. */
static inline int gh_slot2_bind_001e47c0(gh_slot2_native *s, uint16_t area, const void *const scroll[3],
                                         const uint8_t *const rows[3], const size_t bytes[3],
                                         uint16_t count, const void *stick)
{
  if (!s || !s->constructed || !scroll || !rows || !bytes || !stick || count >= 22)
    return 0;
  for (unsigned i = 0; i < 3; i++)
    if (!scroll[i] || !rows[i] || bytes[i] < (size_t)count * 4)
      return 0;
  for (unsigned i = 0; i < 3; i++) {
    gh_slot_reel_move *r = &s->reels[i];
    uint8_t *p = s->bytes + 0x58 + i * 0xe8;
    if (!gh_slot_reel_initialize_001e8df0(&r->reel, scroll[i], rows[i], bytes[i], count))
      return 0;
    r->phase = r->subphase = r->subcounter = 0;
    r->active = r->done = r->stage = 0;
    memcpy(p + 0x54, rows[i], (size_t)count * 4);
    gh_slot_machine_half(p + 0xb4, count);
    gh_casino_hall_word(p + 4, 0);
    gh_casino_hall_word(p + 8, 0);
    gh_casino_hall_word(p + 0xc, 0);
  }
  memset(s->bytes + 0x310, 0, 0x54);
  s->stick = stick;
  s->area = area;
  gh_slot_machine_half(s->bytes + 0x3d0, area);
  s->bytes[0x3d8] = 0;
  for (unsigned i = 0; i < 5; i++)
    gh_slot_machine_half(s->bytes + 0x3e0 + i * 2, 0);
  s->bound = 1;
  return 1;
}
static inline int gh_slot2_abort_constructed(gh_slot2_native *s)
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
