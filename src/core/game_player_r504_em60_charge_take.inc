#include "game_actor_motion_em60_charge1a.h"
/* 224220 publishes both original 60/50/43/CORE-F5 hands. PL00
 * consumes the committed collision power, including native scaling. */
static int r504_em60_charge_take(const gh_game_player_frame *s, const gh_title_player_view *source)
{
  const gh_player_frame_bindings *b = &s->b;
  gh_game_title_player *actor = NULL;
  gh_enemy_ems_live live;
  uint32_t handle = 0;
  if (!b->work || b->work->room != 0x504 || !b->enemies || !b->init || !b->model || !source ||
      gh_enemy_manager_get_00290868(b->init, 0, &actor) || !actor || source != &actor->view ||
      gh_enemy_ems_handle_for_actor(b->enemies, actor, &handle) || !handle ||
      gh_enemy_ems_live_at(b->enemies, handle, &live) || live.actor != actor || !live.enemy202 ||
      !live.model)
    return 0;
  const gh_actor_model *m = live.model;
  const gh_enemy_entry *e = m->enemy_entry;
  if (!e || e != &live.enemy202->entry || e->b.init != b->init || m->work != b->work ||
      m->pools != b->model->pools || !m->motion_owner || !gh_em60_charge1a_resource(&m->motion_owner->b) ||
      !gh_em60_charge1a_row(m->motion_owner) || !b->take_object || b->take_object->fallback ||
      !b->take_object->bytes || b->take_object->size < 0x64 || b->take_object->state != b->init ||
      b->take_object->group != 2)
    return 0;
  gh_title_player_view *receiver = NULL;
  const gh_title_player_view *from = NULL;
  if (gh_hitarea_object_actor(b->take_object, &receiver) || receiver != &b->player->view ||
      gh_hitarea_object_last_hit_actor(b->take_object, &from) || from != source)
    return 0;
  const uint8_t *p = source->bytes, *t = b->take_object->bytes;
  const uint32_t power = w(t + 0x4c), residual = w(b->player->view.bytes + 0x160c);
  if (half(p + 0x2f4) != 0x1a00 || p[0x2f6] < 1 || p[0x2f6] > 5 || p[0x2f7] || w(p + 0x1870) != 50 ||
      w(p + 0x1874) != 60 || w(p + 0x1878) != 0x43 || w(p + 0x187c) || half(p + 0x1880) != 0xf5 ||
      memcmp(p + 0x1870, p + 0x1884, 18))
    return 0;
  return s->pending_damage_kind == 0x43 && half(t + 0x46) == 0x43 && w(t + 0x60) == 3 && !w(t + 0x40) &&
         half(t + 0x44) == 0xf5 && power > 0 && power <= INT32_MAX && residual == power / 4u &&
         s->pending_damage == (int32_t)(power - residual);
}
