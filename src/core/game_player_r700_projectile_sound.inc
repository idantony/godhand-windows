#include "game_player_r700_projectile_sound.h"
#include "game_om_r700_36a_flight.h"
/* A synchronous witness, not another damage ledger. The ordinary stage6
 * callback has already committed109A00 HP and109A18 score. */
static _Thread_local const gh_game_player_frame *r700_projectile_sound_frame;
int gh_player_r700_projectile_sound_request(const gh_actor_model *model, const gh_motion_sound_request *q)
{
  const gh_game_player_frame *s = r700_projectile_sound_frame;
  if (!s || !s->bound || !model || !q)
    return 0;
  const gh_player_frame_bindings *b = &s->b;
  if (b->model != model || !b->player || !b->work ||
      (b->work->room != 0x700 && b->work->room != 0x401) || model->work != b->work ||
      model->native_identity != model || !model->bound || !model->ready || !model->parts_ready ||
      model->root.bytes != b->player->view.bytes || model->root.original_vtable214 != 0x41d220 ||
      model->root.size < 0x1610 || w(model->root.bytes + 0x214) != 0x41d220 ||
      half(model->root.bytes + 0x2fe) != 0x100 || !b->take_binding_known || !b->take_object ||
      b->take_object->fallback || b->take_object->size < 0x64 || b->take_object->state != b->init ||
      b->take_object->group != 2 || s->damage_stage != 6 || s->pending_damage_kind != 0x3e ||
      s->pending_damage != (b->work->room==0x401?45:90) ||
      w(model->root.bytes + 0x160c) != (b->work->room==0x401?15u:30u) || q != &s->damage_sound_request ||
      q->model != model || q->actor != &b->player->view || q->bank || q->program != 0x111 ||
      q->other_actor || q->part || q->argument7 || q->argument8 || q->sequence_owner ||
      q->sequence_record_index || q->sequence_surface || memcmp(q->sequence_record, (uint8_t[12]){0}, 12))
    return 0;
  gh_title_player_view *receiver = NULL;
  const gh_title_player_view *source = NULL;
  const uint8_t *take = b->take_object->bytes;
  return !gh_hitarea_object_actor(b->take_object, &receiver) && receiver == &b->player->view &&
         !gh_hitarea_object_last_hit_actor(b->take_object, &source) && source &&
         gh_om_r700_projectile_row(model->pools, b->work, source) == 0x111 && !w(take + 0x40) &&
         half(take + 0x44) == 0x111 && half(take + 0x46) == 0x3e &&
         w(take + 0x4c) == (b->work->room==0x401?60u:120u) &&
         w(take + 0x60) == 3;
}
