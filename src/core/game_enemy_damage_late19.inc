#include "game_actor_motion_r804_entry.h"
#include "game_actor_motion_r700_wave_take19.h"
/* Native cEm00 Take19: only the two proven ownMD0 boss factories.
 * Source ledger is independent of PL00's mutable action after publication. */
static int gh_em79_4b_receiver(const gh_actor_motion *m, const uint8_t *r)
{
  static const uint16_t rows[] = {0x20cc, 0x20f0, 0x210c};
  for (unsigned i = 0; i < 3; i++)
    if (m->motion.offset == word(r + rows[i]) &&
        (m->sequence_offset == word(r + rows[i] + 4) || m->sequence_offset == word(r + rows[i] + 8)))
      return 1;
  return 0;
}
/*22FEC0's paired23 uses blend3, unlike21D75C's blend10 strike.
 * Keep the issued MD0/SEQ pair after20CA90 publishes0301 for phase5. */
static int gh_em79_23_receiver(const gh_actor_motion *m, const uint8_t *r)
{
  if (!m || !gh_r804_entry_binding(&m->b) || m->blend_frames != 3)
    return 0;
  static const uint16_t rows[] = {0x203c, 0x2048, 0x2054};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
    if (m->motion.offset == word(r + rows[i]) &&
        (m->sequence_offset == word(r + rows[i] + 4) || m->sequence_offset == word(r + rows[i] + 8)))
      return 1;
  return 0;
}
static int gh_late_boss_19_receiver(const gh_enemy_actor *enemy)
{
  if (!enemy || enemy->stage != 13 || !enemy->entry.b.work || !enemy->entry.b.init)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_model *m = &e->initialize.model.model;
  const gh_actor_motion *c = &enemy->motion.motion;
  const uint8_t *p = e->object.view.bytes;
  if (!p || e->object.view.size < 0x1944 || m->root.bytes != p || m->motion_owner != c || c->b.model != m ||
      !gh_enemy_entry_model_has_registered_resource(m) || e->initialize.model.occurrence ||
      !owned_reaction_invocation(enemy) || c->start_frame_bits ||
      (c->blend_frames != 10 && !gh_em79_23_receiver(c,e->resource.bytes)) || p[0x17c3] > 1 ||
      c->flags != 2u * p[0x17c3] || c->b.borrowed_resource_owner || c->b.borrowed_resource_entry ||
      c->b.borrowed_resource_pools || c->b.borrowed_resource_handle || word(p + 0x6ec) || word(p + 0x6f0) ||
      enemy->timers.held || enemy->timers.loose || enemy->timers.room_weapon_handle || half(p + 0x640) ||
      e->request.entry_number)
    return 0;
  const uint8_t *r = e->resource.bytes;
  const unsigned kind = e->request.object_kind;
  if (e->b.work->room == 0x703 && kind == 0x21f && e->request.dependency_kind == 0x21f &&
      word(p + 0x564) == 0x21f && gh_enemy_stage7_is_cem00_entry(&e->request, 0x703) &&
      m->part_count == 29 && e->resource.file_extent == 1312256u) {
    static const unsigned rows[] = {0x3514, 0x3520, 0x352c, 0x3564, 0x35ac, 0x3550, 0x3570};
    for (unsigned i = 0; i < 7; i++)
      if (c->motion.offset == word(r + rows[i]) &&
          (c->sequence_offset == word(r + rows[i] + 4) || c->sequence_offset == word(r + rows[i] + 8)))
        return 1;
    /* 23BF24/23CD84 select a single SEQ pair while recovering.
     * The same issued pair survives the lethal Take up to phase 5. */
    if ((word(p + 0x2f4) == 0x16b00u || word(p + 0x2f4) == 0x16c00u || word(p + 0x2f4) == 0x301u) &&
        e->b.init->enemy_em1f_primary == &e->object &&
        ((c->motion.offset == word(r + 0x34fc) && c->sequence_offset == word(r + 0x3500)) ||
         (c->motion.offset == word(r + 0x35c0) && c->sequence_offset == word(r + 0x35c4))))
      return 1;
    /*265A48 publishes1600 before21FD50 replaces the issued3418 wait.
   * HitArea is consumed before the next AI tick, so the previous ownC1
   * is the legitimate receiver.0301 retains it for the phase5 proof. */
    if ((word(p + 0x2f4) == 0x1600u || word(p + 0x2f4) == 0x301u) && c->motion.offset == word(r + 0x3418) &&
        c->sequence_offset == word(r + 0x341c) && !p[0x17c3] && !c->flags && p[0x615] == 1 &&
        e->b.init->enemy_em1f_primary == &e->object)
      return 1;
  } else if (e->b.work->room == 0x804 && kind == 0x279 && gh_r804_entry_binding(&c->b) &&
             m->part_count == 30 && e->resource.file_extent == 2034944u &&
             (gh_em79_23_receiver(c,r) || gh_em79_attack_pair(&c->b, c->motion.offset, c->sequence_offset) ||
              /*234A6C/234AB4 own2030/2034/2038 through the lethal
               * Take and its0301 phase5 proof, before recoil replaces C1. */
              ((word(p+0x2f4)==0x14a00u||word(p+0x2f4)==0x301u)&&gh_r804_side4a_pair(c)) ||
              ((word(p+0x2f4)==0x14b00u||word(p+0x2f4)==0x301u)&&!p[0x17c3]&&gh_em79_4b_receiver(c,r))))
    return 1;
  return 0;
}
static int gh_late_boss_19_packet(const gh_enemy_actor *enemy, const gh_title_player_view *player)
{
  if (!gh_late_boss_19_receiver(enemy) || !player || !player->bytes || player->size < 0x15f8)
    return 0;
  const gh_hitarea_object *b = &enemy->hitareas.units[0];
  return registered_player_take(enemy, b, player, enemy->entry.request.object_kind) &&
         word(player->bytes + 0x5e8) == 37 && half(b->bytes + 0x46) == 0x19 &&
         half(b->bytes + 0x44) == 10 && word(b->bytes + 0x4c) == 10;
}
/* Phase5 proof shared by208F34 and271810. Retain the actual Take source,
 * source generation, own issued call and the published scaled-power ledger. */
static int gh_late_boss_19_post(const gh_enemy_actor *enemy, const gh_title_player_view *player)
{
  if (!gh_late_boss_19_packet(enemy, player))
    return 0;
  const uint8_t *p = enemy->entry.object.view.bytes;
  const unsigned power = word(p + 0x17b4), before = word(p + 0x17ac);
  return word(p + 0x2f4) == 0x0301u && !half(p + 0x54a) && before > 0 && before <= half(p + 0x548) &&
         power == ((half(p + 0x3ac) & 0x100u) ? 20u : 10u) && before <= power &&
         word(p + 0x17a4) >= power && word(p + 0x17a8) >= power && half(p + 0x17ca) == 10 &&
         word(p + 0x54c) == 0x40400000u;
}
int gh_enemy_late_boss_19_post(const gh_enemy_actor *enemy, const gh_title_player_view *player)
{
  /* Recoil runs after2090C4, which decremented17CA exactly once.
  * The original phase5 helper above remains unchanged for208F34/271810. */
  if (!gh_late_boss_19_packet(enemy, player))
    return 0;
  const uint8_t *p = enemy->entry.object.view.bytes;
  const unsigned power = word(p + 0x17b4), before = word(p + 0x17ac);
  const float cooldown = number(p + 0x54c);
  return word(p + 0x2f4) == 0x301u && !half(p + 0x54a) && before > 0 && before <= half(p + 0x548) &&
         power == ((half(p + 0x3ac) & 0x100u) ? 20u : 10u) && before <= power &&
         word(p + 0x17a4) >= power && word(p + 0x17a8) >= power && half(p + 0x17ca) == 9 &&
         isfinite(cooldown) && cooldown >= 0 && cooldown <= 3;
}

/* The actual producer captures this receipt only after HP debit and
 * ledger publication. No read of the expired HitArea packet is required. */
int gh_enemy_late_boss_19_retained(const gh_enemy_actor *enemy, const gh_title_player_view *player)
{
  if (!enemy || enemy->stage != 13 || !player || !player->bytes || !enemy->late19.valid ||
      enemy->late19.source != player || enemy->late19.source_bytes != player->bytes ||
      player->size < 0x5ec || player->original_vtable214 != 0x41d220 ||
      (word(player->bytes + 0x2fc) >> 16) != 0x100)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_model *m = &e->initialize.model.model;
  const gh_object_view *r = &e->resource;
  const gh_object_source_witness *a = &enemy->late19.resource, *b = &r->source;
  const uint8_t *p = e->object.view.bytes;
  if (!p || !e->b.work || !gh_enemy_entry_model_has_registered_resource(m) || a->owner != b->owner ||
      a->owner_identity != b->owner_identity || a->generation != b->generation || a->bytes != b->bytes ||
      a->size != b->size || a->kind != b->kind || !a->owner ||
      gh_game_objects_validate_source(a->owner, a, r->bytes, r->file_extent))
    return 0;
  const unsigned power = enemy->late19.power, before = enemy->late19.before;
  if (gh_r700_em26_take19_resource(&enemy->motion.motion.b)) {
    const unsigned hp = half(p + 0x54a);
    return (power == 10 || power == 20) && before > 0 && before <= half(p + 0x548) &&
           (hp == (before > power ? before - power : 0) ||
            (enemy->r700_wall19.valid && enemy->r700_wall19.stage <= 8 &&
             enemy->r700_wall19.before == (before > power ? before - power : 0) &&
             enemy->r700_wall19.debit ==
                 (const unsigned[]){10, 10, 13, 16, 20, 23, 26, 30, 33}[enemy->r700_wall19.stage] &&
             enemy->r700_wall19.after == (enemy->r700_wall19.before > enemy->r700_wall19.debit
                                              ? enemy->r700_wall19.before - enemy->r700_wall19.debit
                                              : 0) &&
             hp == enemy->r700_wall19.after)) &&
           word(p + 0x17ac) == before && word(p + 0x17b4) == power && word(p + 0x17a4) >= power &&
           word(p + 0x17a8) >= power;
  }
  return (power == 10 || power == 20) && before > 0 && before <= power && before <= half(p + 0x548) &&
         !half(p + 0x54a) && word(p + 0x17ac) == before && word(p + 0x17b4) == power &&
         word(p + 0x17a4) >= power && word(p + 0x17a8) >= power;
}
static gh_actor_motion_status gh_late_boss_hit19(gh_enemy202_hit_call *call, gh_enemy_actor *enemy,
                                                 const gh_title_player_view *player, unsigned rank,
                                                 uint32_t *frontier)
{
  if (rank != 1 || !gh_late_boss_19_packet(enemy, player))
    return stop(frontier, 0x20a178);
  uint8_t *p = enemy->entry.object.view.bytes;
  const gh_actor_motion *m = &enemy->motion.motion;
  if (call->phase == 5)
    return call->effect == 0x19 && call->reacted && gh_late_boss_19_post(enemy, player)
               ? GH_ACTOR_MOTION_OK
               : stop(frontier, 0x20a178);
  if (call->phase > 3 || call->reacted || (call->phase && call->effect != 0x19))
    return stop(frontier, 0x20a178);
  if (!call->phase) {
    const uint32_t state = word(p + 0x2f4);
    uint16_t count = 0, flags = 0;
    const uint8_t *records = gh_twin_sample_intervals(m, p, 1, &count, &flags);
    const int interrupted_wait = state == 0x1600u && enemy->entry.b.work->room == 0x703 &&
                                 m->motion.offset == word(enemy->entry.resource.bytes + 0x3418) &&
                                 m->sequence_offset == word(enemy->entry.resource.bytes + 0x341c) && !flags;
    const int recovery =
        enemy->entry.b.work->room == 0x703 && (state == 0x16b00u || state == 0x16c00u) && !flags;
    /* 20B390..20B3BC checks 800000 only while HP is positive.
     * The lethal preview below still precedes the first mutation. */
    const int heavy = state == 0x14b00u && enemy->entry.b.work->room == 0x804 &&
                      gh_em79_4b_receiver(m, enemy->entry.resource.bytes);
    const int paired=state==0x11700u && enemy->entry.b.work->room==0x804 &&
      gh_em79_23_receiver(m,enemy->entry.resource.bytes);
    const int side4a = state == 0x14a00u && enemy->entry.b.work->room == 0x804 && gh_r804_side4a_pair(m);
    if ((state != 0x11500u && state != 0x11600u && !interrupted_wait && !recovery && !heavy && !paired &&
         !side4a) ||
        !records || (side4a && count != 6) || !isfinite(m->sequence_time) ||
        !isfinite(m->sequence_window) || m->sequence_window < 0 ||
        gh_actor_sequence_interval_mask(records, count, m->sequence_time, m->sequence_window) != flags ||
        (flags & 0x2cu) || !half(p + 0x54a) || half(p + 0x54a) >= 0x8000 || p[0x17bd] > 2 ||
        (word(p + 0x16d0) & ((heavy || paired) ? 0x46020u : 0x846020u)) ||
        (word(p + 0x16d4) & 0x04140040u) || !isfinite(number(p + 0x770)) || number(p + 0x770) > 0 ||
        !isfinite(number(p + 0x54c)) || number(p + 0x54c) > 0 || !isfinite(number(p + 0x1734)) ||
        number(p + 0x1734) > 0 || !isfinite(number(p + 0x1740)) || number(p + 0x1740) > 0 ||
        !isfinite(number(p + 0x17cc)) || number(p + 0x17cc) > 0)
      return stop(frontier, 0x20a394);
    /*20A348 may clear authored100 before20A4CC. No armor-forced100 arm
   * is admitted by this shortest real lethal path. Preview before mutation. */
    if (half(p + 0x17ca))
      flags &= (uint16_t)~0x100u;
    int32_t prospective = 0;
    const int32_t power = (flags & 0x100u) ? 20 : 10;
    gh_actor_motion_status st =
        prospective_player_power_0028fb88(p, player, enemy->entry.b.init, power, 0, &prospective, frontier);
    if (st)
      return st;
    if (prospective < (int32_t)half(p + 0x54a))
      return stop(frontier, 0x20bce8);
    call->cleared_amplification = (uint8_t)(half(p + 0x17ca) && (half(p + 0x3ac) & 0x100u));
    put_half(p + 0x3ac, flags);
    put_half(p + 0x17ca, 10);
    call->effect = 0x19;
    call->phase = 1;
  }
  if (call->phase == 1) {
    /*430890[19-1] ->20A470; every liveHP Take19 awards2 Heat. */
    gh_actor_motion_status st = gain_heat_002a9978(&enemy->entry.b, 2.0f, frontier);
    if (st)
      return st;
    call->phase = 2;
  }
  if (call->phase == 2) {
    /*20A4CC/20A508: rank1 authored100 awards4 more Heat, before doubling. */
    if (half(p + 0x3ac) & 0x100u) {
      gh_actor_motion_status st = gain_heat_002a9978(&enemy->entry.b, 4.0f, frontier);
      if (st)
        return st;
    }
    call->phase = 3;
  }
  if (call->phase == 3) {
    const unsigned power = (half(p + 0x3ac) & 0x100u) ? 20u : 10u;
    put(p + 0x17ac, half(p + 0x54a));
    gh_actor_motion_status st =
        take_player_power_0028fb88(p, player, enemy->entry.b.init, (int32_t)power, 0, frontier);
    if (st)
      return st;
    if (half(p + 0x3ac) & 0x100u)
      put(p + 0x16d0, word(p + 0x16d0) & ~0x800000u);
    put(p + 0x17a4, word(p + 0x17a4) + power);
    put(p + 0x17a8, word(p + 0x17a8) + power);
    put(p + 0x17b4, power);
    put(p + 0x1940, 0xbd4ccccdu);
    /*20A6D8..20A6F8 includes278/279, but not21F. */
    if (word(p + 0x564) == 0x279) {
      put(p + 0x17c4, 1);
      put_half(p + 0x17c8, 0x2a);
    }
    put(p + 0x54c, 0x40400000u);
    put(p + 0x16dc, 0);
    /*17BD=1/2 at rank1 declines20A7E4 pressure: no random or cue.
   * DeadHP dispatch431620[19-1] ->20BC2C ->20CA90 writes0301. */
    if (half(p + 0x54a))
      return stop(frontier, 0x20bce8);
    enemy->late19.source = player;
    enemy->late19.source_bytes = player->bytes;
    enemy->late19.resource = enemy->entry.resource.source;
    enemy->late19.before = word(p + 0x17ac);
    enemy->late19.power = power;
    enemy->late19.valid = 1;
    enemy->r700_wall19.valid = 0;
    put(p + 0x2f4, 0x0301u);
    call->reacted = 1;
    call->phase = 5;
  }
  return GH_ACTOR_MOTION_OK;
}
