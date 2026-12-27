#ifndef GH_GAME_RANDOM_RANGE_H
#define GH_GAME_RANDOM_RANGE_H
#include "game_init.h"
#include "frame_state.h"
#include <math.h>
#include <string.h>
/* Bounded finite binary32 chop, used only by the verified table domain.
 * A product of two binary32 operands is exact in binary64; the sums below
 * have <=25 significant bits. Never fuse the original MUL/ADD instructions. */
static inline float gh_casino_chop(double x)
{
  float r = (float)x;
  uint32_t bits;
  memcpy(&bits, &r, 4);
  if ((x > 0 && (double)r > x) || (x < 0 && (double)r < x)) {
    --bits;
    memcpy(&r, &bits, 4);
  }
  return r;
}
static inline float gh_casino_add(float a, float b)
{
  return gh_casino_chop((double)a + b);
}
static inline float gh_casino_mul(float a, float b)
{
  return gh_casino_chop((double)a * b);
}
static inline int gh_game_random_range_0031d050(gh_game_mt *mt, float a, float b, float *out)
{
  uint32_t n;
  if (!mt || !out || !isfinite(a) || !isfinite(b) || gh_game_mt_next_0030f348(mt, &n))
    return 1;
  uint32_t bits = gh_frame_jitter_bits_0031d020_word(n);
  float j;
  memcpy(&j, &bits, 4);
  float half = gh_casino_mul(gh_casino_add(b, -a), .5f);
  *out = gh_casino_add(gh_casino_mul(half, j), gh_casino_add(a, half));
  return !isfinite(*out);
}
#endif
