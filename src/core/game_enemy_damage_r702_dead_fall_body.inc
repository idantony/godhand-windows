#include "game_actor_motion_r702_lethal19_death.h"
/*20A340..20A3E0: Give2E refreshes the contact timer, then a
 * zero-HP receiver returns before28FB88, pressure and reaction selection.
 * Authenticate the real R702 fall/wall C1 on both registered actors. */
/*A real R802 wall collision publishes0401 phase2 before the next
 *wall continuation. The emitted Give5 can still contact another corpse
 *while its own previously issued recoil/landing C1 remains bound. */
static int r802_pending_wall_body_source(const gh_enemy_entry *e, const gh_actor_motion *m)
{
  if (!e || !m || !gh_r802_take19_binding(&m->b) || m->b.model != &e->initialize.model.model ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0))
    return 0;
  const uint8_t *p = e->object.view.bytes;
  const gh_enemy_actor *a = (const gh_enemy_actor *)e;
  if (half(p + 0x2f4) != 0x401 || p[0x2f6] != 2 || p[0x2f7] > 1 || p[0x17c3] > 1 || half(p + 0x54a) ||
      m->flags != 2u * p[0x17c3] || !gh_enemy_late_boss_19_retained(a, a->late19.source))
    return 0;
  if (gh_r702_19_wall_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                 m->blend_frames, m->flags))
    return 1;
  if (m->blend_frames == 2)
    return gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x548) ||
           gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x550) ||
           gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x558);
  return m->blend_frames == 5 && (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x560) ||
                                  gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x568));
}
/* The wall transition publishes 0401:2 before the next motion bind.
 * EM25's previous fall still owns Give5 when 20A3D8 refreshes the
 * already defeated receiver's contact timer. */
static int r702_em25_pending_wall_body(const gh_enemy_entry *e, const gh_actor_motion *m,
                                       const gh_hitarea_object *body, const gh_title_player_view *player)
{
  if (!e || !m || !gh_r702_em25_binding(&m->b) || m->b.model != &e->initialize.model.model ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0))
    return 0;
  const uint8_t *p = e->object.view.bytes;
  const gh_enemy_actor *a = (const gh_enemy_actor *)e;
  if (half(p + 0x2f4) != 0x401 || p[0x2f6] != 2 || p[0x2f7] > 1 || p[0x17c3] > 1 || half(p + 0x54a) ||
      m->start_frame_bits || m->flags != 2u * p[0x17c3] ||
      (!gh_enemy_late_boss_19_retained(a, player) && !gh_enemy_r702_body_retained(a)) ||
      !a->hitareas.created[5])
    return 0;
  const gh_hitarea_object *give = &a->hitareas.units[5];
  gh_title_player_view *giver = NULL;
  if (!give->bytes || give->size < 0x50 || give->fallback || give->group != 1 ||
      give->state != body->state || gh_hitarea_object_actor(give, &giver) || giver != &e->object.view ||
      word(give->bytes + 0x40) != UINT32_MAX || word(give->bytes + 0x44) != 0x002e0000u ||
      word(give->bytes + 0x4c) != word(body->bytes + 0x4c))
    return 0;
  if (m->blend_frames == 2)
    return gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1270) ||
           gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1278) ||
           gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1280);
  return (m->blend_frames == 5 && (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1288) ||
                                   gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1290))) ||
         gh_r702_19_wall_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                    m->blend_frames, m->flags);
}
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
  if (!p ||
      (!gh_r702_native_binding(&m->b) && !gh_r802_take19_binding(&m->b) &&
       !gh_r803_native_take19_binding(&m->b) && !gh_r803_em1c_take19_binding(&m->b) &&
       (!gh_r501_em17_resource(&m->b) && !gh_r600_reinforcement_resource(&m->b))) ||
      m->b.model != &e->initialize.model.model || !owned_reaction_invocation(enemy) || half(p + 0x54a) ||
      (!gh_r702_19_bound_recoil(m) && !gh_r702_19_bound_wall(m) && !gh_r702_19_bound_death(m)) ||
      (!gh_enemy_late_boss_19_retained(enemy, player) && !gh_enemy_r702_body_retained(enemy)))
    return 0;
  gh_title_player_view *owner = NULL;
  const gh_title_player_view *published = NULL;
  if (gh_hitarea_object_actor(body, &owner) || owner != &e->object.view ||
      gh_hitarea_object_last_hit_actor(body, &published) || published != source)
    return 0;
  const gh_enemy_entry *sender = registered_body_sender(e, source);
  if (!sender || sender == e)
    return 0;
  const gh_actor_model *model = &sender->initialize.model.model;
  const gh_actor_motion *a = model->motion_owner;
  /* EV6E/room owners can hold distinct EM44 DAT allocations. Each exact
   * native MD0/MD2/shield binding proves its own source, generation,
   * registered model and directory. Pointer equality between two valid
   * resources is not an original 20A3D8 zero-HP collision requirement. */
  const int r803_native_pair =
      a && (gh_r803_native_take19_binding(&m->b) || gh_r803_em1c_take19_binding(&m->b)) &&
      (gh_r803_native_take19_binding(&a->b) || gh_r803_em1c_take19_binding(&a->b)) && model == a->b.model &&
      model->root.bytes == source->bytes && sender->resource.kind == 0x244 && e->resource.kind == 0x244 &&
      sender->resource.file_extent == 5387008u && e->resource.file_extent == 5387008u;
  if (!r803_native_pair && (sender->resource.bytes != e->resource.bytes ||
                            sender->resource.file_extent != e->resource.file_extent))
    return 0;
  if (gh_r802_take19_binding(&m->b) || gh_r803_native_take19_binding(&m->b) ||
      gh_r803_em1c_take19_binding(&m->b)||(gh_r501_em17_resource(&m->b)||gh_r600_reinforcement_resource(&m->b))) {
    /* R802's real Give5/2E remains a typed physical sender. A dead
     * receiver only refreshes the contact timer; its old saturated HP
     * debit and original death C1 must not be replayed or overwritten. */
    if (!a || (gh_r802_take19_binding(&m->b)
                   ? (!gh_r802_take19_binding(&a->b) ||
                      (word(body->bytes + 0x4c) != 10 && !gh_r702_19_bound_wall(a)))
                   : (!gh_r803_native_take19_binding(&a->b) && !gh_r803_em1c_take19_binding(&a->b) &&
                      (!gh_r501_em17_resource(&a->b) && !gh_r600_reinforcement_resource(&a->b)))))
      return 0;
    const gh_enemy_actor *from = (const gh_enemy_actor *)sender;
    if (!from->hitareas.created[5])
      return 0;
    const gh_hitarea_object *give = &from->hitareas.units[5];
    gh_title_player_view *giver = NULL;
    /* Take publication precedes the next actor Move. By0401:5 the
     * original wall task has already cleared its Give5 descriptor, but
     * the receiver's published Take still owns the previous power1.
     * The zero-HP branch only refreshes17CA; never replay its HP debit. */
    const int retired_wall =
        give->bytes && give->size >= 0x50 &&
        ((gh_r802_take19_binding(&m->b) && gh_r802_take19_binding(&a->b)) ||
         gh_r803_native_take19_binding(&a->b) || gh_r803_em1c_take19_binding(&a->b) ||
         (gh_r501_em17_resource(&a->b)||gh_r600_reinforcement_resource(&a->b))) &&
        source->bytes && source->size >= 0x17b8 && word(source->bytes + 0x2f4) == 0x50401u &&
        !half(source->bytes + 0x54a) && gh_r702_19_bound_wall(a) &&
        (gh_enemy_late_boss_19_retained(from, player) || gh_enemy_r702_body_retained(from)) &&
        word(body->bytes + 0x4c) == 1 && !word(give->bytes + 0x44) && !word(give->bytes + 0x4c);
    /*2501D8 binds the real landing before a previously published Give5
     * is consumed. Its C1 release clears the sender descriptor, not the
     * receiver's already registered Take. This zero-HP branch may only
     * refresh the contact timer and must retain the old death ledger. */
    const int retired_r600_landing =
        /* The original2501D8 landing also applies to EM44's runtime22C
         * and shield21C. Their real Give5 may already be cleared when
         * this previously published Take is consumed. */
        (gh_r600_reinforcement_resource(&a->b) || r803_native_pair ||
         /* R501 EM17 MD0..3 uses the same2501D8 landing: C1 release
          * has cleared Give5, while this dead receiver still owns the
          * preceding real Take2E. Keep its zero-HP ledger unchanged. */
         (gh_r501_em17_resource(&m->b) && gh_r501_em17_resource(&a->b))) &&
        give->bytes && give->size >= 0x50 && source->bytes && source->size >= 0x17b8 &&
        word(source->bytes + 0x2f4) == 0x30301u && !half(source->bytes + 0x54a) && a->blend_frames == 5 &&
        gh_r702_19_bound_recoil(a) &&
        (gh_enemy_late_boss_19_retained(from, player) || gh_enemy_r702_body_retained(from)) &&
        word(body->bytes + 0x4c) == 10 && !word(give->bytes + 0x44) && !word(give->bytes + 0x4c);
    /* A 0401:3 sender has replaced its airborne Give5 (mode 0,
     * power 10) with the wall Give5 (mode 4, power 1). The dead target
     * still owns the contact published before that actor's Move. */
    const int r802_wall_reissued =
        gh_r802_take19_binding(&a->b) && gh_r802_take19_binding(&m->b) && give->bytes &&
        give->size >= 0x50 && source->bytes && source->size >= 0x17b8 &&
        half(source->bytes + 0x2f4) == 0x401 && source->bytes[0x2f6] == 3 && !half(source->bytes + 0x54a) &&
        gh_r702_19_bound_wall(a) && gh_enemy_late_boss_19_retained(from, player) &&
        word(body->bytes + 0x4c) == 10 && word(give->bytes + 0x44) == 0x002e0000u &&
        word(give->bytes + 0x4c) == 1;
    if (!give->bytes || give->size < 0x50 || give->fallback || give->group != 1 ||
        give->state != body->state || gh_hitarea_object_actor(give, &giver) || giver != source ||
        word(give->bytes + 0x40) != UINT32_MAX ||
        (!retired_wall && !retired_r600_landing && !r802_wall_reissued && (word(give->bytes + 0x44) != 0x002e0000u ||
         word(give->bytes + 0x4c) != word(body->bytes + 0x4c))))
      return 0;
  }
  return a && a->b.model == model &&
         (gh_r702_native_binding(&a->b) || gh_r802_take19_binding(&a->b) ||
          gh_r803_native_take19_binding(&a->b) || gh_r803_em1c_take19_binding(&a->b) ||
          (gh_r501_em17_resource(&a->b) || gh_r600_reinforcement_resource(&a->b))) &&
         (gh_r702_19_bound_recoil(a) || gh_r702_19_bound_wall(a) ||
          r702_em25_pending_wall_body(sender, a, body, player) ||
          r802_pending_wall_body_source(sender, a)) &&
         gh_actor_motion_matches_enemy_call(sender, a, 2, 1, 0);
}
