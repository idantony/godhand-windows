#ifndef GH_GAME_ENEMY_FALL_H
#define GH_GAME_ENEMY_FALL_H

#include "../assets/elf_file_span.h"

/* 253EB8 mirrors the side before looking up the live dependency in
 * 440300 or 4404E0. Two handlers can use the same pair while only one
 * sends the extra local voice. Neither the placement nor its room is a key. */
static inline unsigned gh_enemy_fall_row_00253de8(const void *elf, size_t bytes, uint32_t dependency,
                                                  unsigned variant, unsigned mirror, int *voice)
{
  if (variant > 1 || mirror > 1)
    return 0;
  const unsigned side = variant ^ mirror;
  const uint32_t index = dependency - 0x205u;
  uint32_t front = 0x253f04, back = 0x254080;
  if (index < 0x75u) {
    const uint8_t *a = gh_elf_file_span(elf, bytes, 0x440300 + 4 * index, 4);
    const uint8_t *b = gh_elf_file_span(elf, bytes, 0x4404e0 + 4 * index, 4);
    if (!a || !b)
      return 0;
    front = gh_elf_le32(a);
    back = gh_elf_le32(b);
  }
  /* Each row is a MOT/SEQ pair in the actor's own directory. In three
   * handlers the effect changes sides even though the animation does not. */
  static const struct {
    uint32_t front, back;
    uint16_t row[2];
  } handlers[] = {{0x253f04, 0x254080, {0x5e0, 0x5e8}},   {0x253f14, 0x254090, {0xabc, 0xac4}},
                  {0x253f24, 0x2540a0, {0xabc, 0xac4}},   {0x253f7c, 0x2540f8, {0xabc, 0xac4}},
                  {0x253f8c, 0x254108, {0x3300, 0x3300}}, {0x253f9c, 0x254118, {0x3818, 0x3818}},
                  {0x253fac, 0x254128, {0xefc, 0xf04}},   {0x253fbc, 0x254138, {0x1750, 0x1758}},
                  {0x253fcc, 0x254148, {0x1750, 0x1758}}, {0x253fdc, 0x254158, {0x5e0, 0x5e8}},
                  {0x253fec, 0x254168, {0x2e4c, 0x2e4c}}, {0x253ffc, 0x254178, {0x1328, 0x1330}}};
  for (size_t i = 0; i < sizeof handlers / sizeof *handlers; ++i)
    if (front == handlers[i].front && back == handlers[i].back) {
      if (voice)
        *voice = front == 0x253f24;
      return handlers[i].row[side];
    }
  return 0;
}
#endif
