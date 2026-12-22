#include "game_actor_motion_r702_lethal19_death.h"
/*20A340..20A3E0: Give2E refreshes the contact timer, then a
 * zero-HP receiver returns before28FB88, pressure and reaction selection.
 * Authenticate the real R702 fall/wall C1 on both registered actors. */
static int r702_dead_fall_body_take(const gh_enemy_actor *enemy, const gh_hitarea_object *body,
                                    const gh_title_player_view *source, const gh_title_player_view *player)
{
  if (!enemy || !source || !body || body != &enemy->hitareas.units[0] || !enemy->hitareas.created[0] ||
      !body->bytes || body->size < 0x64 || body->fallback || body->group != 2 ||
      body->state != enemy->entry.b.init || half(body->bytes + 0x46) != 0x2e ||
      (word(body->bytes + 0x4c) != 1 && word(body->bytes + 0x4c) != 10) ||
      word(body->bytes + 0x40) != UINT32_MAX || half(body->bytes + 0x44) || word(body->bytes + 0x60) != 3)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = e->object.view.bytes;
  if (!p || (!gh_r702_native_binding(&m->b)&&!gh_r802_take19_binding(&m->b)&&
             !gh_r803_native_take19_binding(&m->b)&&!gh_r803_em1c_take19_binding(&m->b)) ||
      m->b.model != &e->initialize.model.model ||
      !owned_reaction_invocation(enemy) || half(p + 0x54a) ||
      (!gh_r702_19_bound_recoil(m) && !gh_r702_19_bound_wall(m) && !gh_r702_19_bound_death(m)) ||
      (!gh_enemy_late_boss_19_retained(enemy, player) && !gh_enemy_r702_body_retained(enemy)))
    return 0;
  gh_title_player_view *owner = NULL;
  const gh_title_player_view *published = NULL;
  if (gh_hitarea_object_actor(body, &owner) || owner != &e->object.view ||
      gh_hitarea_object_last_hit_actor(body, &published) || published != source)
    return 0;
  const gh_enemy_entry *sender = registered_body_sender(e, source);
  if (!sender || sender == e || sender->resource.bytes != e->resource.bytes ||
      sender->resource.file_extent != e->resource.file_extent)
    return 0;
  const gh_actor_model *model = &sender->initialize.model.model;
  const gh_actor_motion *a = model->motion_owner;
  if (gh_r802_take19_binding(&m->b) || gh_r803_native_take19_binding(&m->b) ||
      gh_r803_em1c_take19_binding(&m->b)) {
    /* R802's real Give5/2E remains a typed physical sender. A dead
     * receiver only refreshes the contact timer; its old saturated HP
     * debit and original death C1 must not be replayed or overwritten. */
    if (!a || (gh_r802_take19_binding(&m->b) ?
                 (!gh_r802_take19_binding(&a->b) || word(body->bytes + 0x4c) != 10) :
                 (!gh_r803_native_take19_binding(&a->b) && !gh_r803_em1c_take19_binding(&a->b))))
      return 0;
    const gh_enemy_actor *from = (const gh_enemy_actor *)sender;
    if (!from->hitareas.created[5])
      return 0;
    const gh_hitarea_object *give = &from->hitareas.units[5];
    gh_title_player_view *giver = NULL;
    if (!give->bytes || give->size < 0x50 || give->fallback || give->group != 1 ||
        give->state != body->state || gh_hitarea_object_actor(give, &giver) || giver != source ||
        word(give->bytes + 0x40) != UINT32_MAX || word(give->bytes + 0x44) != 0x002e0000u ||
        word(give->bytes + 0x4c) != word(body->bytes + 0x4c))
      return 0;
  }
  return a && a->b.model == model && (gh_r702_native_binding(&a->b) || gh_r802_take19_binding(&a->b) ||
          gh_r803_native_take19_binding(&a->b) || gh_r803_em1c_take19_binding(&a->b)) &&
         (gh_r702_19_bound_recoil(a) || gh_r702_19_bound_wall(a)) &&
         gh_actor_motion_matches_enemy_call(sender, a, 2, 1, 0);
}
