#ifndef GH_GAME_R600_OUTER_SOUND_H
#define GH_GAME_R600_OUTER_SOUND_H
#include "game_enemy_actor.h"
#include "game_enemy_3031.h"
/* REL0708/0798's original manager-owned EM31 wrappers. No AI phase is
 * imposed: StartAction precedes the call, finite tails may outlive its C1. */
static inline int gh_r600_outer_sound_resource(const gh_actor_model *m, unsigned stamp)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  return e && m->work && m->work->room == 0x600 && (stamp == 0x3c || stamp == 0x3d) &&
         m->native_identity == m && m == e->heavy_model && m->work == e->b.work && m->pools == e->b.pools &&
         m->root.bytes == e->object.view.bytes && m->parts_ready && m->part_count &&
         e->request.entry_number == stamp && e->request.object_kind == 0x231 &&
         e->request.dependency_kind == 0x231 && e->resource.kind == 0x231 &&
         (gh_enemy3031_model_owner(m) || gh_enemy3031_model_retained(m));
}
static inline int gh_r600_outer_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  if (!q || !m || m->r600_outer_sound_request != q || q->model != m || !m->enemy_entry ||
      q->actor != &m->enemy_entry->object.view || q->other_actor || q->part || q->bank != 2 ||
      q->argument7 || q->argument8 || q->sequence_owner || q->sequence_record_index || q->sequence_surface)
    return 0;
  for (unsigned i = 0; i < 12; i++)
    if (q->sequence_record[i])
      return 0;
  return (q->program == 0x69 && gh_r600_outer_sound_resource(m, 0x3d)) ||
         (q->program == 0x6a && gh_r600_outer_sound_resource(m, 0x3c));
}
#endif
