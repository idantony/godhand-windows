#include "game_player_r204_3b7_take.h"
#include "game_enemy_r204_3b7_movement.h"
#include "game_actor_motion_r607_3b7.h"
/*109928 consumes the real260B30 committed power (including rank/Heat),
 *not the unscaled20/40/60 authoring field. Give3A/3B has no residual. */
static int r204_3b7_player_take(const gh_game_player_frame *s, const gh_actor_model *m,
                                const gh_title_player_view *source)
{
  if (!s || !m || !source || !s->b.player || !s->b.take_object || !s->b.model || !s->b.work ||
      (s->b.work->room != 0x204&&s->b.work->room != 0x607) || !m->enemy_entry || m->work != s->b.work ||
      m->enemy_entry->b.init != s->b.init || !m->motion_owner ||
      !(s->b.work->room==0x204?gh_r204_3b7_armed_bound(m->motion_owner):
        gh_r607_3b7_row(m->motion_owner)!=0) || source != &m->enemy_entry->object.view ||
      source->size < 0x1898)
    return 0;
  const gh_player_frame_bindings *b = &s->b;
  const uint8_t *t = b->take_object->bytes, *p = source->bytes;
  gh_title_player_view *receiver = NULL;
  if (b->take_object->state != b->init || b->take_object->group != 2 ||
      gh_hitarea_object_actor(b->take_object, &receiver) || receiver != &b->player->view ||
      w(t + 0x60) != 3 || w(t + 0x40) || half(t + 0x46) != s->pending_damage_kind || !w(t + 0x4c) ||
      w(t + 0x4c) > INT32_MAX || s->pending_damage != (int32_t)w(t + 0x4c) ||
      w(b->player->view.bytes + 0x160c))
    return 0;
  const unsigned give = s->pending_damage_kind, cue = half(t + 0x44);
  if (half(p + 0x2f4) == 0x1600 && (p[0x2f6] == 3 || p[0x2f6] == 5 || p[0x2f6] == 7) && cue == 0x11d) {
    const unsigned at = give == 0x3a ? 0x1870 : give == 0x3b ? 0x1884 : 0;
    return at && w(p + at) == (give == 0x3a ? 0x13u : 0x12u) &&
           w(p + at + 4) == (give == 0x3a ? 20u : 40u) && w(p + at + 8) == give && !w(p + at + 12) &&
           half(p + at + 16) == cue;
  }
  if (half(p + 0x2f4) == 0x4700 && p[0x2f6] == 1 && cue == 0x142) {
    const int sweep = m->motion_owner->motion.offset == w(m->enemy_entry->resource.bytes + 0x474);
    return give == (sweep ? 0x3bu : 0x3au) && w(p + 0x1870) == 0x12 &&
           w(p + 0x1874) == (sweep ? 60u : 40u) && w(p + 0x1878) == give && !w(p + 0x187c) &&
           half(p + 0x1880) == cue && !memcmp(p + 0x1870, p + 0x1884, 18);
  }
  return 0;
}
int gh_player_r204_3b7_take_sound_request(const gh_actor_model *model, const gh_motion_sound_request *q)
{
  const gh_game_player_frame *s = r700_projectile_sound_frame;
  if (!s || !q || q != &s->damage_sound_request || s->b.model != model || q->model != model ||
      q->actor != &s->b.player->view || q->bank || q->part || q->other_actor || q->argument7 ||
      q->argument8 || q->sequence_owner || model->native_identity != model || !model->bound ||
      !model->ready || !model->parts_ready || model->root.bytes != s->b.player->view.bytes ||
      model->root.original_vtable214 != 0x41d220 || half(model->root.bytes + 0x2fe) != 0x100 ||
      !((s->damage_stage == 6 && (q->program == 0x11d || q->program == 0x142)) ||
        (s->damage_stage == 15 && q->program == 0x137)))
    return 0;
  const gh_title_player_view *source = NULL;
  if (gh_hitarea_object_last_hit_actor(s->b.take_object, &source) || !source)
    return 0;
  const gh_actor_model *m = gh_enemy_ems_cem00_take_model(s->b.enemies, source);
  return r204_3b7_player_take(s, m, source) &&
         (q->program == 0x137 || q->program == (int16_t)half(s->b.take_object->bytes + 0x44));
}
