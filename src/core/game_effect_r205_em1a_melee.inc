#include "game_actor_motion_r205_em1a_melee.h"
/* The raw14FB48 wrapper is followed by the registered model consumer. */
static int r205_em1a_melee_actor(const gh_title_player_view *a)
{
  if (!a || !a->bytes || a->size < 0x1978 || a->original_vtable214 != 0x4479c8)
    return 0;
  const uint8_t *p = a->bytes;
  return w(p + 0x214) == 0x4479c8 && h(p + 0x2fe) == 0x201 && w(p + 0x564) == 0x21a &&
         h(p + 0x640) == p[0x1651] &&
         ((p[0x1651] == 4 && p[0x1650] == 4 && !w(p + 0x1644)) ||
          ((p[0x1651] == 2 || p[0x1651] == 3) && !p[0x1650] && w(p + 0x1644) == 8)) &&
         w(p + 0x1648) == 0x21a && !w(p + 0x164c);
}
/* An issued trail retains its registered source/parts after C1 changes. */
static int r205_em1a_melee_owner(const gh_actor_model *m, const gh_title_player_view *a)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || a != &e->object.view || !r205_em1a_melee_actor(a))
    return 0;
  const gh_actor_motion_bindings b = {.model = (gh_actor_model *)m,
                                      .work = m->work,
                                      .resource = e->resource.bytes,
                                      .resource_bytes = e->resource.file_extent};
  return gh_r205_em1a_melee_resource(&b) || gh_r205_em1a_shield_square_resource(&b);
}
