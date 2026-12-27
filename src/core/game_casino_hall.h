#ifndef GH_CASINO_HALL_H
#define GH_CASINO_HALL_H
#include "id_base.h"
#include <string.h>
/* Typed companions for the five original embedded cIDBase objects. No
 * guest pointer word is used as a host address or constructor passport. */
typedef struct {
  uint8_t *bytes;
  size_t size;
  gh_id_base id[5];
  uint8_t constructed;
} gh_casino_hall;
static inline void gh_casino_hall_word(uint8_t *p, uint32_t value)
{
  memcpy(p, &value, 4);
}
static inline void gh_casino_hall_id_ctor(uint8_t *p, gh_id_base *id)
{
  memset(p, 0, 0x10);
  memset(p + 0x18, 0, 7);
  static const uint32_t identity[4] = {0, 0, 0, 0x3f800000};
  memcpy(p + 0x20, identity, 16);
  memcpy(p + 0x30, identity, 16);
  gh_casino_hall_word(p + 0x40, 0x3c23d70a);
  p[0x44] = 0x80;
  p[0x45] = 0;
  p[0x46] = 6;
  memset(id, 0, sizeof(*id));
  gh_id_base_clear_002a9df8(id);
}
static inline void gh_casino_hall_panel_ctor(uint8_t *p, unsigned count, gh_id_base *id)
{
  gh_casino_hall_word(p, 0);
  gh_casino_hall_id_ctor(p + 0x10, id);
  for (unsigned i = 0; i < count; i++) {
    uint8_t *item = p + 0x60 + (size_t)i * 0x7c;
    const unsigned offsets[6] = {0, 8, 0x28, 0x48, 0x5c, 4};
    for (unsigned k = 0; k < 6; k++)
      gh_casino_hall_word(item + offsets[k], 0);
  }
}
/* Original1E90F8,1F3580,1F5A58, in REL1AA8/1AB0/1AB8 order.
 * Preserve uninitialized padding; none of these calls reads assets or MT. */
static inline int gh_casino_hall_construct(gh_casino_hall *s, uint8_t *p, size_t size)
{
  if (!s || !p || size != 0x6280)
    return 1;
  if (s->constructed)
    return s->bytes == p && s->size == size ? 0 : 1;
  memset(p, 0, 0x54);
  gh_casino_hall_word(p + 0x54, 0);
  for (unsigned i = 0; i < 5; i++) {
    gh_casino_hall_word(p + 0x5c + i * 0x40, 0);
    gh_casino_hall_word(p + 0x8c + i * 0x40, 0);
  }
  gh_casino_hall_panel_ctor(p + 0x210, 45, &s->id[0]);
  gh_casino_hall_panel_ctor(p + 0x1840, 6, &s->id[1]);
  gh_casino_hall_panel_ctor(p + 0x1b90, 29, &s->id[2]);
  gh_casino_hall_word(p + 0x200, 0);
  p[0x1b0] = p[0x1b1] = 0xff;
  memset(p + 0x1c4, 0, 10 * 4);
  memset(p + 0x19c, 0, 5 * 4);
  memset(p + 0x1ec, 0, 5 * 4);
  memset(p + 0x2a10, 0, 0x54);
  gh_casino_hall_word(p + 0x2a64, 0);
  gh_casino_hall_panel_ctor(p + 0x2a70, 111, &s->id[3]);
  p[0x61f4] = 0;
  gh_casino_hall_id_ctor(p + 0x6220, &s->id[4]);
  gh_casino_hall_word(p + 0x6270, 0);
  s->bytes = p;
  s->size = size;
  s->constructed = 1;
  return 0;
}
static inline int gh_casino_hall_abort_constructed(gh_casino_hall *s)
{
  if (!s)
    return 1;
  for (unsigned i = 0; i < 5; i++)
    if (s->id[i].initialized || s->id[i].owns_run || s->id[i].entries)
      return 1;
  memset(s, 0, sizeof(*s));
  return 0;
}
#endif
