#ifndef GH_GAME_DOGRACE_H
#define GH_GAME_DOGRACE_H
#include "game_init.h"
#include "frame_state.h"
#include "../assets/elf_file_span.h"
#include <math.h>
#include <string.h>
/* Original1E97B0/1EE780: borrow original tables, never bake the 25 dogs
 * into replacement content. All draws use the one original Game MT owner. */
typedef struct {
  const uint8_t *dogs, *odds;
} gh_dograce_rules;
static inline uint32_t gh_dograce_word(const void *p)
{
  uint32_t n;
  memcpy(&n, p, 4);
  return n;
}
static inline float gh_dograce_float(const void *p)
{
  float n;
  memcpy(&n, p, 4);
  return n;
}
static inline uint64_t gh_dograce_hash(const uint8_t *p, size_t n)
{
  uint64_t h = UINT64_C(0xcbf29ce484222325);
  while (n--) {
    h ^= *p++;
    h *= UINT64_C(0x100000001b3);
  }
  return h;
}
static inline int gh_dograce_rules_from_elf(gh_dograce_rules *out, const void *elf, size_t n)
{
  if (!out)
    return 1;
  gh_dograce_rules r = {gh_elf_file_span(elf, n, 0x3be1a0, 900), gh_elf_file_span(elf, n, 0x42bc88, 40)};
  const uint8_t *a = gh_elf_file_span(elf, n, 0x1e97b0, 0x690),
                *b = gh_elf_file_span(elf, n, 0x1ee780, 0x220);
  if (!r.dogs || !r.odds || !a || !b || gh_dograce_hash(r.dogs, 900) != UINT64_C(0xe70087ccc5281d23) ||
      gh_dograce_hash(r.odds, 40) != UINT64_C(0xb2642045db272fb1) ||
      gh_dograce_hash(a, 0x690) != UINT64_C(0x9495db3a05c9c3da) ||
      gh_dograce_hash(b, 0x220) != UINT64_C(0xf32da3891abe2f4a))
    return 1;
  *out = r;
  return 0;
}
/* Bounded finite binary32 chop, used only by the verified table domain.
 * A product of two binary32 operands is exact in binary64; the sums below
 * have <=25 significant bits. Never fuse the original MUL/ADD instructions. */
static inline float gh_dograce_chop(double x)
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
static inline float gh_dograce_add(float a, float b)
{
  return gh_dograce_chop((double)a + b);
}
static inline float gh_dograce_mul(float a, float b)
{
  return gh_dograce_chop((double)a * b);
}
static inline int gh_dograce_range(gh_game_mt *mt, float a, float b, float *out)
{
  uint32_t n;
  if (!mt || !out || !isfinite(a) || !isfinite(b) || gh_game_mt_next_0030f348(mt, &n))
    return 1;
  uint32_t bits = gh_frame_jitter_bits_0031d020_word(n);
  float j = gh_dograce_float(&bits);
  float half = gh_dograce_mul(gh_dograce_add(b, -a), .5f);
  *out = gh_dograce_add(gh_dograce_mul(half, j), gh_dograce_add(a, half));
  return !isfinite(*out);
}
/* The optional 0..100 draw precedes the factory, but the per-dog speed and
 * mishap draws follow the real OM371 virtual Init and texture exchange. */
static inline int gh_dograce_choose_001e9880(const gh_dograce_rules *r, gh_game_mt *mt, unsigned lane,
                                             uint8_t row[36])
{
  uint32_t n;
  if (!r || !r->dogs || lane >= 5 || !row || gh_game_mt_next_0030f348(mt, &n))
    return 1;
  memcpy(row, r->dogs + lane * 180 + (n % 5) * 36, 36);
  int32_t value = (int32_t)gh_dograce_word(row + 4);
  if (value < 16) {
    float draw;
    if (gh_dograce_range(mt, 0, 100, &draw))
      return 1;
    if (draw > (float)(value * 2))
      return 0;
  }
  uint32_t thirty = 30;
  memcpy(row + 4, &thirty, 4);
  return 0;
}
static inline int gh_dograce_finish_001ee868(gh_game_mt *mt, const uint8_t row[36], uint8_t dog[64])
{
  if (!mt || !row || !dog)
    return 1;
  memcpy(dog + 8, row, 36);
  float speed;
  if (gh_dograce_range(mt, gh_dograce_float(dog + 0x24), gh_dograce_float(dog + 0x28), &speed))
    return 1;
  memcpy(dog + 0x3c, &speed, 4);
  float a = gh_dograce_mul(gh_dograce_float(dog + 0x10), speed),
        b = gh_dograce_mul(gh_dograce_float(dog + 0x18), speed);
  memcpy(dog + 0x10, &a, 4);
  memcpy(dog + 0x18, &b, 4);
  uint32_t n;
  if (gh_game_mt_next_0030f348(mt, &n))
    return 1;
  if (gh_dograce_word(dog + 0x20) >= n % 100) {
    float slow;
    if (gh_dograce_range(mt, -43, -25, &slow))
      return 1;
    memcpy(dog + 0x1c, &slow, 4);
  }
  int32_t rating = (int32_t)gh_dograce_mul(a, 100) - (int32_t)gh_dograce_word(dog + 0xc) * 10 +
                   (int32_t)gh_dograce_mul(gh_dograce_float(dog + 0x14), 10) +
                   (int32_t)gh_dograce_mul(b, 100);
  uint32_t odds = 11, zero = 0;
  memcpy(dog + 0x2c, &odds, 4);
  memcpy(dog + 0x30, &zero, 4);
  memcpy(dog + 0x38, &rating, 4);
  return 0;
}
static inline int gh_dograce_odds_001e9954(const gh_dograce_rules *r, gh_game_mt *mt, uint8_t *dogs)
{
  if (!r || !r->odds || !mt || !dogs)
    return 1;
  unsigned order[5] = {0, 1, 2, 3, 4};
  /* Original pairwise swaps, including its tie order; not a replacement sort. */
  for (unsigned i = 0; i < 4; i++)
    for (unsigned j = i + 1; j < 5; j++)
      if ((int32_t)gh_dograce_word(dogs + order[i] * 64 + 0x38) <
          (int32_t)gh_dograce_word(dogs + order[j] * 64 + 0x38)) {
        unsigned t = order[i];
        order[i] = order[j];
        order[j] = t;
      }
  uint32_t previous = 0;
  for (unsigned i = 0; i < 5; i++) {
    uint32_t lo = gh_dograce_word(r->odds + i * 8), hi = gh_dograce_word(r->odds + i * 8 + 4), n;
    if (i && previous >= lo)
      lo = previous;
    if (hi <= lo || gh_game_mt_next_0030f348(mt, &n))
      return 1;
    previous = lo + n % (hi - lo);
    memcpy(dogs + order[i] * 64 + 0x2c, &previous, 4);
  }
  return 0;
}
#endif
