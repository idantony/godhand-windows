#ifndef GH_GAME_CASINO_BACKGROUND_SOURCE_H
#define GH_GAME_CASINO_BACKGROUND_SOURCE_H
#include <stddef.h>
#include <stdint.h>

/* Both the stage cache and the first GPU upload must recognize the same
 * original IDD members. Keep the draw-state checks separate from this list. */
static inline int gh_casino_background_source(const uint8_t *b, size_t bytes)
{
  if (!b || bytes != 0x405e0)
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (size_t i = 0; i < bytes; i++)
    hash = (hash ^ b[i]) * UINT64_C(1099511628211);
  return hash == UINT64_C(0xceb92532958ed69d) || hash == UINT64_C(0xfa92a5348a346bce) ||
         hash == UINT64_C(0x0b22467c0258a869) || hash == UINT64_C(0x912efbc62df5bd75) ||
         hash == UINT64_C(0x1ea8f29d322b021d);
}
#endif
