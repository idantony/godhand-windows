#include "game_player_r301_368_combo_sound.h"
#include "game_actor_motion_r301_armed16.h"
/*109A80 direct PL00 cue, after the real109928 Take and109A00 debit.
 *Existing synchronous hurt callback witness; never an enemy SEQ grant.*/
int gh_player_r301_368_combo_sound_request(const gh_actor_model *model, const gh_motion_sound_request *q,
                                           gh_object_view *resource)
{
  const gh_game_player_frame *s = r700_projectile_sound_frame;
  if (resource)
    *resource = (gh_object_view){0};
  if (!s || !s->bound || !model || !q || !resource)
    return 0;
  const gh_player_frame_bindings *b = &s->b;
  if (b->model != model || !b->player || !b->work || b->work->room != 0x301 || model->work != b->work ||
      model->native_identity != model || !model->bound || !model->ready || !model->parts_ready ||
      model->root.bytes != b->player->view.bytes || model->root.original_vtable214 != 0x41d220 ||
      model->root.size < 0x1610 || w(model->root.bytes + 0x214) != 0x41d220 ||
      half(model->root.bytes + 0x2fe) != 0x100 || !b->take_binding_known || !b->take_object ||
      b->take_object->fallback || b->take_object->size < 0x64 || b->take_object->state != b->init ||
      b->take_object->group != 2 || s->damage_stage != 6 ||
      (s->pending_damage_kind != 0x3a && s->pending_damage_kind != 0x3b) || s->pending_damage <= 0 ||
      w(model->root.bytes + 0x160c) || q != &s->damage_sound_request || q->model != model ||
      q->actor != &b->player->view || q->bank || q->program != 0x111 || q->part || q->other_actor ||
      q->argument7 || q->argument8 || q->sequence_owner || q->sequence_record_index ||
      q->sequence_surface || memcmp(q->sequence_record, (uint8_t[12]){0}, 12))
    return 0;
  gh_title_player_view *receiver = NULL, *give_owner = NULL;
  const gh_title_player_view *source = NULL;
  const uint8_t *take = b->take_object->bytes;
  if (gh_hitarea_object_actor(b->take_object, &receiver) || receiver != &b->player->view ||
      gh_hitarea_object_last_hit_actor(b->take_object, &source) || !source)
    return 0;
  const gh_actor_model *m = gh_enemy_ems_cem00_take_model(b->enemies, source);
  if (!m || m->work != b->work || !m->enemy_entry || m->enemy_entry->b.init != b->init ||
      source != &m->enemy_entry->object.view || !gh_r301_armed16_row(m->motion_owner) ||
      source->size < 0x1898)
    return 0;
  const gh_enemy_actor *enemy = (const gh_enemy_actor *)(const void *)m->enemy_entry;
  const gh_hitarea_object *give = &enemy->hitareas.units[4];
  const uint8_t *p = source->bytes;
  if (!enemy->hitareas.created[4] || give->fallback || !give->bytes || give->size < 0x50 ||
      gh_hitarea_object_actor(give, &give_owner) || give_owner != source || half(p + 0x2f4) != 0x1600 ||
      (p[0x2f6] != 3 && p[0x2f6] != 5 && p[0x2f6] != 7) || p[0x2f7] || w(p + 0x1870) != 0x13 ||
      w(p + 0x1874) != 20 || w(p + 0x1878) != 0x3a || w(p + 0x187c) || half(p + 0x1880) != 0x111 ||
      w(p + 0x1884) != 0x12 || w(p + 0x1888) != 40 || w(p + 0x188c) != 0x3b || w(p + 0x1890) ||
      half(p + 0x1894) != 0x111 || w(take + 0x40) || half(take + 0x44) != 0x111 ||
      half(take + 0x46) != s->pending_damage_kind || !w(take + 0x4c) || w(take + 0x4c) > INT32_MAX ||
      s->pending_damage != (int32_t)w(take + 0x4c) || w(take + 0x60) != 3 || w(give->bytes + 0x40) ||
      half(give->bytes + 0x44) != 0x111 || half(give->bytes + 0x46) != s->pending_damage_kind ||
      w(give->bytes + 0x4c) != w(take + 0x4c))
    return 0;
  *resource = m->enemy_entry->resource;
  return resource->source.owner && resource->file_extent_known && resource->file_extent == 5085312u &&
         !gh_game_objects_validate_source(resource->source.owner, &resource->source, resource->bytes,
                                          resource->file_extent);
}
