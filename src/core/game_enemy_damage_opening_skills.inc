/* Ordinary unarmed CEm00 receivers share the PL00 Take, registration,
 * ownership and resource rules. The selected model determines the attack
 * table and selectors. Spawn indices are identity data, not dispatch keys. */
static int unarmed_skill_owner(const gh_enemy_actor *enemy, const gh_title_player_view *player,
                               unsigned dependency, unsigned effect, unsigned power)
{
  if (!enemy || !player)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_motion *m = &enemy->motion.motion;
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  const uint8_t *p = e->object.view.bytes;
  if (!p || e->object.view.size < 0x1944 || e->request.dependency_kind != dependency ||
      e->request.dependency_flags || !registered_player_ledger(enemy, body, player) ||
      word(body->bytes + 0x44) != (effect << 16 | 10u) || word(body->bytes + 0x4c) != power ||
      word(p + 0x6ec) || enemy->timers.held || enemy->timers.loose || enemy->timers.room_weapon_handle ||
      !gh_enemy_entry_model_is_default_counter(m->b.model) || !registered_interrupted_clip(e, m))
    return 0;
  /* The registered model checks the pool slot, occurrence, live stamp,
   * vtable, MD bytes and dependency against the original request. */
  return word(p + 0x564) == dependency && m->b.work == e->b.work && m->b.resource == e->resource.bytes &&
         m->b.resource_bytes == e->resource.file_extent;
}

/* 20A178 reads the issued SEQ mask, not the attack selector. At a
 * standing interrupt the authenticated C1 already owns the MOT, SEQ,
 * blend and flags. Keep exceptional SEQ branches on their own paths. */
static int unarmed_standing_sample(const gh_actor_motion *m, const uint8_t *p, int after)
{
  const uint32_t behavior = word(p + 0x16d0);
  return (after || (!p[0x2f4] && p[0x2f6] == 1 && !p[0x2f7])) && (behavior & ~0x400u) == 0x04200002u &&
         (word(p + 0x16d4) & ~0x400u) == 0x08000000u && !half(p + 0x3ac) && m->blend_frames == 10 &&
         m->flags == 2u * p[0x17c3] && completed_interval_mask(m, p, -1, 0);
}

/* The raw amount survives saturation at zero. A retried Take and its
 * following Move must agree on the same pre-hit balance and debit. */
static int paid_unarmed_hit(const uint8_t *p, unsigned power)
{
  const unsigned before = word(p + 0x17ac);
  return before && before <= half(p + 0x548) && power && word(p + 0x17b4) == power &&
         half(p + 0x54a) == (before > power ? before - power : 0u);
}

/* MD1 has distinct single-hit and refunded ledgers. */
enum opening_skill_stage { OPENING_NEW, OPENING_DEBIT, OPENING_PAID, OPENING_REACTION, OPENING_REFUND };
static int opening_skill_take(const gh_enemy_actor *enemy, const gh_title_player_view *player,
                              unsigned effect, enum opening_skill_stage stage)
{
  const unsigned damage = effect == 0x2d   ? 2
                          : effect == 0x19 ? 10
                          : effect == 8    ? 6
                          : effect == 0xf  ? 25
                                           : 0;
  if (!damage || !enemy)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const uint8_t *actor = e->object.view.bytes;
  if (actor && e->object.view.size >= 0x1944 && !half(actor + 0x54a) && half(actor + 0x3ac) == 4) {
    /* The prior hit exhausted HP. SEQ4 can still receive a player
     * strike. 20A524 saves zero and 20DA68 declines recovery before MT. */
    if (!unarmed_skill_owner(enemy, player, e->request.dependency_kind, effect, damage) ||
        stage == OPENING_REFUND || e->b.init->heat[0x10] || word(player->bytes + 0x5fc) ||
        (word(actor + 0x16d0) & 0x846020u) || (word(actor + 0x16d4) & 0x04180040u) ||
        !(number(actor + 0x1734) <= 0) || !(number(actor + 0x1740) <= 0) ||
        !completed_interval_mask(&enemy->motion.motion, actor, -1, 4))
      return 0;
    const uint32_t action = gh_enemy_hit_action(e->b.boot_elf, e->b.boot_elf_bytes, effect, actor, 1);
    if (!action || word(actor + 0x17ac) > word(actor + 0x17b4) ||
        (stage >= OPENING_DEBIT && word(actor + 0x17ac)))
      return 0;
    if (stage >= OPENING_PAID && (word(actor + 0x17b4) != damage ||
                                  word(actor + 0x54c) != (effect == 0xf ? 0x41200000u : 0x40400000u)))
      return 0;
    return stage != OPENING_REACTION || word(actor + 0x2f4) == action;
  }
  if (!unarmed_skill_owner(enemy, player, 0x203, effect, damage))
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = enemy->entry.object.view.bytes;
  if (p[0x1650] || word(p + 0x16c4) || p[0x17b9] || p[0x17ba] != 1 || p[0x17bb] != 1 || p[0x17bc] != 1 ||
      p[0x17bd] != 1 || (effect == 8 && (!isfinite(number(p + 0x1740)) || !isfinite(number(p + 0x17cc)))) ||
      !isfinite(number(p + 0x760)) || number(p + 0x760) > 1.5707964f || !isfinite(number(p + 0x5a8)) ||
      !(number(p + 0x1734) <= 0) || !(number(p + 0x1740) <= 0) || !(number(p + 0x17cc) <= 0))
    return 0;
  const unsigned state = word(p + 0x2f4), hp = half(p + 0x54a), saved = word(p + 0x17ac),
                 paid = word(p + 0x17b4);
  if (!hp || hp > half(p + 0x548))
    return 0;
  /* An active strike can overlap the same actor again once 54C has
     * expired. 20A524 refreshes 17AC immediately before 28FB88. */
  const unsigned maximum = half(p + 0x548);
  const unsigned seq = half(p + 0x3ac);
  const gh_md1_attack_row *issued =
      gh_md1_attack_pair(m->b.resource, m->b.resource_bytes, m->motion.offset, m->sequence_offset);
  const int attack =
      ((effect == 0x19 || effect == 0x2d) && unarmed_standing_sample(m,p,stage == OPENING_REACTION)) ||
      (issued && m->motion.frames == issued->frames && word(p + 0x16d0) == 0x04200002u &&
      word(p + 0x16d4) == 0x08000400u && (stage == OPENING_REACTION || state == 0x11500u) &&
      !(seq & ~0x8d0u) &&
      arena_motion_sample_pair(m, p, issued->row, issued->sequence, 10, m->flags, issued->intervals, seq));
  /* 20A524 replaces the last loss with the current HP before the
   * next debit. A light strike can precede the directional hit. */
  const int after_light = attack && effect == 0x2d && paid == 3;
  /* 20B140 performs the selector probe even when 20CC1C will
   * decline this effect. The pending 7C cue already owns the refund. */
  const int guard = effect == 0x19 && word(p + 0x16d0) == 0x04202402u && word(p + 0x16d4) == 0x08000000u &&
                    registered_em03_guard_sample(enemy, p) && number(p + 0x173c) > 0 &&
                    !word(player->bytes + 0x5fc);
  if (stage == OPENING_REFUND)
    return guard && state == 0x01006900u && paid == damage && hp == saved && saved > damage;
  if (guard && state == 0x01016900u && stage < OPENING_PAID)
    return hp > damage && paid == damage && saved == hp;
  /* A blocked 19 has 17AC == live HP and retains its incoming
   * power. The next real strike may interrupt the following 21A538. */
  if (attack && effect == 0x19 && stage < OPENING_PAID && hp < maximum && saved == hp && paid == damage)
    return hp > damage && word(p + 0x17c4) == UINT32_MAX && !half(p + 0x17c8);
  if (stage < OPENING_PAID) {
    if (hp <= damage)
      return 0;
    if (hp == maximum) {
      if (paid || saved != (stage == OPENING_DEBIT ? hp : 0))
        return 0;
    } else if ((!after_light && paid != damage) || saved != (stage == OPENING_DEBIT ? hp : hp + paid) || hp + paid > maximum)
      return 0;
  } else if (saved != hp + damage || saved > maximum || paid != damage)
    return 0;
  if (stage == OPENING_REACTION && state != (effect == 0x19  ? 0x101u
                                             : effect == 8   ? 0x801u
                                             : effect == 0xf ? 0x301u
                                                             : 1u))
    return 0;
  if (guard && (state==0x16900u||state==0x01016900u) && stage!=OPENING_REACTION)
     return 1;
  if (m->blend_frames == 2) {
    if ((word(p + 0x16d0) != 0x04000002u &&
         !((effect == 0x2d || effect == 0x19) && word(p + 0x16d0) == 0x04200002u)) ||
        word(p + 0x16d4) != 0x08000000u || paid != damage || (stage < OPENING_PAID ? hp : saved) >= maximum)
      return 0;
    if (effect == 0x2d && (stage == OPENING_REACTION || state == 0x10001u))
      return arena_motion_sample(m, p, 0x774, 2, 0, 0) || arena_motion_sample(m, p, 0x77c, 2, 0, 0);
    if (effect == 0x19 && (stage == OPENING_REACTION || state == 0x10101u)) {
      const unsigned flags = half(p + 0x3ac);
      return front_recoil_pair(m,p,0x784,flags);
    }
    return 0;
  }
  if(attack&&(effect==0x2d||effect==0x19))return 1;
  if ((stage < OPENING_PAID ? hp : saved) != maximum)
    return 0;
  if (attack && (effect == 8 || effect == 0xf))
    return 1;
  if (effect == 0xf)
    return 0;
  if (effect == 8 && (stage == OPENING_REACTION || state == 0x10000u) && word(p + 0x16d0) == 0x04000402u &&
      word(p + 0x16d4) == 0x08000000u && arena_motion_sample_flags(m, p, 0x648, 10, m->flags, 0, 0))
    return 1;
  if (effect == 8 && (stage == OPENING_REACTION || state == 0x14b00u) && word(p + 0x16d0) == 0x04200002u &&
      word(p + 0x16d4) == 0x08000400u && arena_motion_sample_flags(m, p, 0x7cc, 10, m->flags, 2, 0))
    return 1;
  return (stage == OPENING_REACTION || state == 0x16b00u) && word(p + 0x16d0) == 0x04008400u &&
         word(p + 0x16d4) == 0x08000000u && arena_motion_sample(m, p, 0x3cc, 10, 0, 0);
}
