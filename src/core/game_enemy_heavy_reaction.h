#ifndef GH_GAME_ENEMY_HEAVY_REACTION_H
#define GH_GAME_ENEMY_HEAVY_REACTION_H
#include "game_enemy_entry.h"
#include "game_actor_motion.h"
#include <string.h>

/* 288570 uses the two direct descriptors at 448C68 for the heavy
 * virtual class. Match the live registration, saved spawn fields and
 * resource generation. The model occurrence can differ within a DAT. */
static inline int gh_heavy_reaction_source(const gh_actor_model *model)
{
  if (!gh_enemy_entry_model_is_registered_heavy(model) || model->root.size < 0x1610)
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  const gh_enemy_request *q = &e->request;
  const gh_object_view *r = &e->resource;
  const gh_actor_motion *m = model->motion_owner;
  const uint8_t *p = model->root.bytes;
  if ((q->object_kind != 0x2a2 && q->object_kind != 0x2a3 && q->object_kind != 0x2a8) ||
      r->kind != q->object_kind || r->file_extent < 0xb8 || !r->source.owner ||
      gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent) || !m ||
      m->b.model != model || m->b.work != model->work || m->b.resource != r->bytes ||
      m->b.resource_bytes != r->file_extent || m->b.borrowed_resource_owner ||
      m->b.borrowed_resource_entry || m->b.borrowed_resource_handle || m->b.borrowed_resource_pools ||
      m->b.borrowed_resource_snapshot_known)
    return 0;
  const uint32_t fields[] = {q->flags, q->dependency_kind, q->dependency_flags};
  return !memcmp(p + 0x1554, fields, sizeof(fields)) && p[0x1560] == q->appearance &&
         p[0x1561] == q->entry_number;
}
#endif
