#include "game_actor_motion_r700_em0f_reverse44.h"

/* 260B30 publishes the attack packet before PL00 consumes the contact.
 * Authenticate the pair once. Use the retained, difficulty-scaled power
 * for the split in 109928, not the raw power in the attacker. */
static int r700_wave_melee_take(const gh_game_player_frame *s, const gh_actor_model *model,
                                const gh_title_player_view *source)
{
  const gh_player_frame_bindings *b = &s->b;
  if (!model || !model->motion_owner || !source || !b->model || !model->enemy_entry ||
      source != &model->enemy_entry->object.view || model->work != b->work ||
      model->pools != b->model->pools || model->enemy_entry->b.init != b->init ||
      !b->take_object || b->take_object->fallback || !b->take_object->bytes ||
      b->take_object->size < 0x64 || b->take_object->state != b->init || b->take_object->group != 2)
    return 0;
  gh_title_player_view *receiver = NULL;
  const gh_title_player_view *from = NULL;
  if (gh_hitarea_object_actor(b->take_object, &receiver) || receiver != &b->player->view ||
      gh_hitarea_object_last_hit_actor(b->take_object, &from) || from != source)
    return 0;

  const uint8_t *t = b->take_object->bytes;
  const uint32_t power = w(t + 0x4c), residual = w(b->player->view.bytes + 0x160c);
  if (w(t + 0x60) != 3 || !power || power > INT32_MAX || half(t + 0x46) != s->pending_damage_kind)
    return 0;
  /* 216A34 publishes profile 0, Give 3D and CORE F0 without a split. */
  if (s->pending_damage_kind == 0x3d)
    return !w(t + 0x40) && half(t + 0x44) == 0xf0 && !residual && s->pending_damage == (int32_t)power &&
           gh_r700_em24_0d_strike(model, source);

  if (w(t + 0x40) != UINT32_MAX || half(t + 0x44) || residual != power / 4u ||
      s->pending_damage != (int32_t)(power - residual))
    return 0;
  /* 228328 publishes profile 3, Give 46 with no override. */
  if (s->pending_damage_kind == 0x46)
    return gh_r700_em24_0c_owner(&model->motion_owner->b) && w(source->bytes + 0x2f4) == 0x12900 &&
           gh_r202_escort29_clip(model, source);

  /* 4398E0[20F-209] selects 231BB0. Both hands publish 20/0/3E. */
  const uint8_t *p = source->bytes;
  return s->pending_damage_kind == 0x3e && gh_r700_em0f_reverse44_clip(model->motion_owner) &&
         !w(p + 0x1870) && w(p + 0x1874) == 20 && w(p + 0x1878) == 0x3e && w(p + 0x187c) == UINT32_MAX &&
         !half(p + 0x1880) && !memcmp(p + 0x1870, p + 0x1884, 18);
}

/*109928 consumes the published Take after260B30. Own15/17 may have
 *advanced their C1; neither their current AI nor a new power-rate sample
 *may re-author the committed hit. Native276 is distinct from tower224. */
static int r700_native_melee_take(const gh_game_player_frame *s, const gh_actor_model *model,
                                  const gh_title_player_view *source)
{
  const gh_player_frame_bindings *b = &s->b;
  const gh_late_boss *profile = gh_late_take_profile(model);
  if (!profile || profile->kind != 0x276 || profile->dependency != 0x276 || profile->stamp || !b->model ||
      !model->work || model->work != b->work || model->pools != b->model->pools ||
      model->enemy_entry->b.init != b->init || source != &model->enemy_entry->object.view ||
      !b->take_object || b->take_object->fallback || !b->take_object->bytes ||
      b->take_object->size < 0x64 || b->take_object->state != b->init || b->take_object->group != 2)
    return 0;
  gh_title_player_view *receiver = NULL;
  const gh_title_player_view *retained_source = NULL;
  if (gh_hitarea_object_actor(b->take_object, &receiver) || receiver != &b->player->view ||
      gh_hitarea_object_last_hit_actor(b->take_object, &retained_source) || retained_source != source)
    return 0;
  const uint8_t *take = b->take_object->bytes;
  const uint32_t power = w(take + 0x4c), kind = half(take + 0x46), bank = w(take + 0x40),
                 residual = w(b->player->view.bytes + 0x160c);
  if (w(take + 0x60) != 3 || kind != s->pending_damage_kind || power > INT32_MAX || s->pending_damage < 0)
    return 0;
  /*21EBFC's26/27/28/2A fist arms use CORE F5 and unsplit38/39.
  *Its default0 and distant0A arms, and22FAE0, use the quarter-retained3E. */
  if (kind == 0x38 || kind == 0x39)
    return !bank && half(take + 0x44) == 0xf5 && !residual && s->pending_damage == (int32_t)power;
  return kind == 0x3e && bank == UINT32_MAX && !half(take + 0x44) && residual == power / 4u &&
         s->pending_damage == (int32_t)(power - power / 4u);
}
