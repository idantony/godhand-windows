#ifndef GH_GAME_PLAYER_R301_CANNON_H
#define GH_GAME_PLAYER_R301_CANNON_H
#include "game_player_frame.h"
#include "game_player_factory.h"
#include <string.h>
static inline uint32_t gh_r301_cannon_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline int gh_r301_cannon_binding(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  if (!m || !b->work || b->work->room != 0x301 || m->work != b->work || !m->pools || m->enemy_entry ||
      m->native_identity != m || !m->ready || !m->parts_ready || !m->root.bytes ||
      m->root.size != GH_TITLE_PLAYER_BYTES || m->root.original_vtable214 != 0x41d220 ||
      gh_r301_cannon_word(m->root.bytes + 0x214) != 0x41d220 ||
      (gh_r301_cannon_word(m->root.bytes + 0x2fc) >> 16) != 0x100 || !b->resource ||
      b->resource_bytes != 1990496u || b->borrowed_resource_owner || b->borrowed_resource_entry ||
      b->borrowed_resource_pools || b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  gh_bundle bundle;
  gh_bundle_entry md;
  if (gh_bundle_open(b->resource, b->resource_bytes, &bundle) || gh_bundle_find(&bundle, "MD", 0, &md) ||
      md.bytes != m->script.bytes || md.size != m->script.size)
    return 0;
  for (size_t i = 0; i < m->pools->object_slots; i++) {
    const gh_room_object_binding *slot = m->pools->objects + i;
    if (slot->kind != GH_ROOM_OBJECT_PLAYER || !slot->object || !slot->handle)
      continue;
    const gh_game_title_player *owner = slot->object;
    void *registered = NULL;
    if (owner->ready && owner->view.bytes == m->root.bytes && owner->view.alias_f0 == m->root.alias_f0 &&
        !gh_room_object_lookup(m->pools, slot->handle, GH_ROOM_OBJECT_PLAYER, owner, &registered) &&
        registered == owner)
      return 1;
  }
  return 0;
}
static inline int gh_r301_cannon_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                            uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r301_cannon_binding(b) || start || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (p[0x2f4] != 6 || p[0x2f5])
    return 0;
  const unsigned phase = p[0x2f6];
  const unsigned rows[] = {0x28, 0x94c, 0x140, 0x4dc, 0x4e4};
  for (unsigned i = 0; i < 5; i++)
    if (((i == 0 && phase == 0 && blend == 5) || (i == 1 && phase == 2 && blend == 3) ||
         (i >= 2 && phase == 4 && blend == 1)) &&
        mot == gh_r301_cannon_word(b->resource + rows[i]) &&
        seq == gh_r301_cannon_word(b->resource + rows[i] + 4))
      return 1;
  return 0;
}
/* True only during the real PL06 world40 callback after the original568 clear. */
int gh_player_r301_cannon_effect_request(const gh_game_player_frame *,const uint32_t position[3]);
int gh_player_r301_cannon_sound_request(const gh_actor_model *,const gh_motion_sound_request *);
#endif
