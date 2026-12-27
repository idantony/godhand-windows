#ifndef GH_GAME_SLOT_REEL_H
#define GH_GAME_SLOT_REEL_H
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <math.h>
#include <fenv.h>
/* Typed computation state shared by Slot1 (R006) and Slot2 (R005/R006).
 * No objScroll transform, UI, random draw, payout or ticket transaction is
 * acknowledged here. The caller supplies the actual bounded REL pattern row. */
typedef struct {
  const void *scroll;
  uint32_t pattern[21], visible[3]; /* original +54, +A8/+AC/+B0: next/current/previous */
  uint16_t count;
  float speed; /* original +B8, subsequently written to objScroll rotation+340 */
} gh_slot_reel;
static inline float gh_slot_reel_float(uint32_t bits)
{
  float f;
  memcpy(&f, &bits, 4);
  return f;
}
/* 1E8DF0 is a void/no-op on bad pointer or count>=22; count0 is accepted by
 * binding but cannot be sampled (original later division would be undefined). */
static inline int gh_slot_reel_initialize_001e8df0(gh_slot_reel *w, const void *scroll, const void *row,
                                                   size_t bytes, uint16_t count)
{
  if (!w || !scroll || !row || count >= 22 || bytes < (size_t)count * 4)
    return 0;
  gh_slot_reel n = *w;
  const uint8_t *p = row;
  n.scroll = scroll;
  n.count = count;
  for (unsigned i = 0; i < count; i++)
    n.pattern[i] = (uint32_t)p[i * 4] | (uint32_t)p[i * 4 + 1] << 8 | (uint32_t)p[i * 4 + 2] << 16 |
                   (uint32_t)p[i * 4 + 3] << 24;
  *w = n;
  return 1;
}
/* 1E8E88 clears the entire original 21-entry array to ePattId(9). */
static inline void gh_slot_reel_reset_001e8e88(gh_slot_reel *w)
{
  if (w)
    for (unsigned i = 0; i < 21; i++)
      w->pattern[i] = 9;
}
/* 1E9078 reads objScroll+100. It converts radians using literal42652EE0,
 * adds360 once for negative values, then adds .01 and subtracts360 once.
 * This is deliberately not fmod or a general angle-normalization helper. */
static inline int gh_slot_reel_degrees_001e9078(float rotation, float *out)
{
  if (!out || !isfinite(rotation))
    return 0;
  fenv_t saved;
  if (fegetenv(&saved) || fesetround(FE_TONEAREST))
    return 0;
  volatile float degrees = rotation * gh_slot_reel_float(UINT32_C(0x42652ee0));
  if (degrees < 0)
    degrees = degrees + 360.f;
  degrees = degrees + gh_slot_reel_float(UINT32_C(0x3c23d70a));
  if (degrees >= 360.f)
    degrees = degrees - 360.f;
  float value = degrees;
  int valid = isfinite(value) && value >= 0 && value < 360.f;
  if (fesetenv(&saved))
    return 0;
  if (!valid)
    return 0;
  *out = value;
  return 1;
}
/* 1E8EB8 / 31ED08: the nonnegative quotient is truncated toward zero.
 * The two float divisions and the .01-degree bias remain separate operations. */
static inline int gh_slot_reel_sample_001e8eb8(gh_slot_reel *w, float rotation, unsigned *index)
{
  if (!w || !w->scroll || !w->count || w->count > 21 || !index)
    return 0;
  float degrees;
  if (!gh_slot_reel_degrees_001e9078(rotation, &degrees))
    return 0;
  fenv_t saved;
  if (fegetenv(&saved) || fesetround(FE_TONEAREST))
    return 0;
  volatile float width = 360.f / (float)w->count;
  volatile float quotient = degrees / width;
  unsigned at = (unsigned)quotient;
  if (fesetenv(&saved))
    return 0;
  if (at >= w->count)
    return 0;
  uint32_t next = w->pattern[at + 1 == w->count ? 0 : at + 1];
  uint32_t current = w->pattern[at];
  uint32_t previous = w->pattern[at ? at - 1 : w->count - 1];
  w->visible[0] = next;
  w->visible[1] = current;
  w->visible[2] = previous;
  *index = at;
  return 1;
}
/* 1E9028 only changes scalar speed. The owning reel must separately submit
 * 1E8F78's actual objScroll rotation/update. Zero limit follows the original
 * nonpositive branch; it is not interpreted as a universal stop request. */
static inline int gh_slot_reel_speed_001e9028(gh_slot_reel *w, float delta, float limit)
{
  if (!w || !w->scroll || !isfinite(w->speed) || !isfinite(delta) || !isfinite(limit))
    return 0;
  fenv_t saved;
  if (fegetenv(&saved) || fesetround(FE_TONEAREST))
    return 0;
  volatile float value = w->speed + delta;
  if (limit > 0) {
    if (value > limit)
      value = limit;
  } else if (value < limit)
    value = limit;
  float result = value;
  int valid = isfinite(result);
  if (fesetenv(&saved))
    return 0;
  if (!valid)
    return 0;
  w->speed = result;
  return 1;
}
#endif
