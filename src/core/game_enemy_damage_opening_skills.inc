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
      !(dependency == 0x20a ? gh_actor_motion_registered_em0a_resource(&m->b)
                            : gh_enemy_entry_model_is_default_counter(m->b.model)) ||
      !registered_interrupted_clip(e, m))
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

static int md0_skill_binding(const gh_enemy_actor *enemy)
{
  const gh_enemy_entry *e = &enemy->entry;
  const uint8_t *p = e->object.view.bytes;
  return gh_enemy_placement_flags_match(e->request.flags, word(p + 0x1644)) &&
         word(p + 0x1648) == e->request.dependency_kind &&
         word(p + 0x164c) == e->request.dependency_flags && !word(p + 0x6e4) && !word(p + 0x6e8) &&
         !word(p + 0x6f0) && p[0x17c3] <= 1;
}

static int md0_strike_sample(const gh_actor_motion *m, const uint8_t *p, unsigned flags)
{
  const unsigned side = 2u * p[0x17c3];
  /* 21A538 selects a row; 21F658 chooses the sequence. The original
   * pair survives the timer pass, HP debit and reaction mode switch. */
  unsigned variant;
  const gh_em27_short_attack *row = gh_em27_short_pair(m->b.resource, m->b.resource_bytes, m->motion.offset,
                                                       m->sequence_offset, &variant);
  return row && m->motion.frames == row->frames &&
         arena_motion_sample_pair(m, p, row->row, row->row + 4 + 4 * variant, 10, side, row->intervals,
                                  flags);
}

static int md1_strike_sample(const gh_actor_motion *m, const uint8_t *p, unsigned flags)
{
  const gh_md1_attack_row *row =
      gh_md1_attack_pair(m->b.resource, m->b.resource_bytes, m->motion.offset, m->sequence_offset);
  return row && m->motion.frames == row->frames &&
         arena_motion_sample_pair(m, p, row->row, row->sequence, 10, m->flags, row->intervals, flags);
}

/* PL00 and an airborne body interrupt the same issued clip. The
 * completed SEQ can combine high event bits with a normal Take.
 * Keep critical, grounded and airborne intervals on their own paths. */
static int unarmed_strike_interrupt(const gh_actor_motion *m, const uint8_t *p, unsigned dependency,
                                    int reacted)
{
  const unsigned seq = half(p + 0x3ac);
  if (dependency != 0x20a && unarmed_standing_sample(m, p, reacted))
    return 1;
  if ((!reacted && word(p + 0x2f4) != 0x11500u) || word(p + 0x16d0) != 0x04200002u ||
      (word(p + 0x16d4) != 0x08000400u && (!reacted || word(p + 0x16d4) != 0x08000000u)) || (seq & 0x12cu))
    return 0;
  if (dependency == 0x20a) {
    const gh_md2_attack_track *track =
        gh_md2_attack_pair(m->b.resource, m->b.resource_bytes, m->motion.offset, m->sequence_offset);
    return track && m->sequence_valid && m->motion.frames == track->frames && m->blend_frames == 10 &&
           m->flags == 2u * p[0x17c3] && completed_interval_mask(m, p, track->intervals, seq);
  }
  return !(seq & ~0x8d0u) &&
         (dependency == 0x200 ? md0_strike_sample(m, p, seq) : md1_strike_sample(m, p, seq));
}

/* 257948 can choose any of the three get-up pairs. Only the current
 * standing interval may enter this path. The earlier grounded and
 * airborne intervals are dispatched separately. */
static int unarmed_rise_interrupt(const gh_actor_motion *m, const uint8_t *p, int reacted)
{
  const unsigned seq = half(p + 0x3ac);
  if ((!reacted && word(p + 0x2f4) != 0x10d01u) || (seq & ~0x10u) || word(p + 0x16d0) != 0x04200002u ||
      word(p + 0x16d4) != 0x08000000u || m->blend_frames != 10 || m->flags != 2u * p[0x17c3] ||
      m->b.resource_bytes < 0x370)
    return 0;
  for (size_t row = 0x358; row <= 0x368; row += 8)
    if (m->motion.offset == word(m->b.resource + row) &&
        m->sequence_offset == word(m->b.resource + row + 4))
      return completed_interval_mask(m, p, -1, seq);
  return 0;
}

/* Single-hit and refunded ledgers are distinct on both models. */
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
    if (e->request.dependency_kind == 0x20a ||
        !unarmed_skill_owner(enemy, player, e->request.dependency_kind, effect, damage) ||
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
  const unsigned dependency = e->request.dependency_kind;
  const int md0 = dependency == 0x200, md2 = dependency == 0x20a;
  if ((!md0 && !md2 && dependency != 0x203) ||
      !unarmed_skill_owner(enemy, player, dependency, effect, damage) || (md0 && !md0_skill_binding(enemy)))
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = enemy->entry.object.view.bytes;
  uint8_t selectors[6];
  /* 20A178 sees a live attack, independently of the spawn animation
   * and home mode. The appearance still belongs to this entry. */
  if (p[0x1650] != e->request.appearance || !gh_enemy_behavior_selectors(e, selectors) ||
      memcmp(p + 0x17b9, selectors + 1, 5) ||
      (effect == 8 && (!isfinite(number(p + 0x1740)) || !isfinite(number(p + 0x17cc)))) ||
      !isfinite(number(p + 0x760)) || number(p + 0x760) > 1.5707964f || !isfinite(number(p + 0x5a8)) ||
      !(number(p + 0x1734) <= 0) || !(number(p + 0x1740) <= 0) || !(number(p + 0x17cc) <= 0))
    return 0;
  const unsigned state = word(p + 0x2f4), hp = half(p + 0x54a), saved = word(p + 0x17ac),
                 paid = word(p + 0x17b4);
  const int depleted = !md0 && effect == 0x19 && stage != OPENING_REFUND &&
                       (stage < OPENING_PAID ? hp && hp <= damage : !hp) && !e->b.init->heat[0x10] &&
                       !word(player->bytes + 0x5fc) && !(half(p + 0x3ac) & 0x12cu) &&
                       !(word(p + 0x16d0) & 0x806020u) && !(word(p + 0x16d4) & 0x180040u);
  if ((!hp && !depleted) || hp > half(p + 0x548))
    return 0;
  /* An active strike can overlap the same actor again once 54C has
     * expired. 20A524 refreshes 17AC immediately before 28FB88. */
  const unsigned maximum = half(p + 0x548);
  const int reacted = stage == OPENING_REACTION;
  const int rise = !md2 && unarmed_rise_interrupt(m, p, reacted);
  const int attack = unarmed_strike_interrupt(m, p, dependency, reacted);
  /* A fresh Give can land during a previous hurt clip after the
   * immunity timer expires. Authenticate the issued pair instead of
   * expecting the previous attack action or the previous power. */
  const int flinch = md2 && (reacted || state == 0x10101u) && word(p + 0x16d0) == 0x04200002u &&
                     word(p + 0x16d4) == 0x08000000u && md2_front_recoil_sample(m, p);
  if (md2 && !attack && !flinch)
    return 0;
  /* 20B140 performs the selector probe even when 20CC1C will
   * decline this effect. The pending 7C cue already owns the refund. */
  const int guard = !word(p + 0x16c4) && effect == 0x19 && word(p + 0x16d0) == 0x04202402u && word(p + 0x16d4) == 0x08000000u &&
                    (md0 ? arena_motion_sample_flags(m, p, 0x39c, 3, 2u * p[0x17c3], 1, 0xc0) :
                           registered_em03_guard_sample(enemy, p)) && number(p + 0x173c) > 0 &&
                    !word(player->bytes + 0x5fc);
  if (stage == OPENING_REFUND)
    return guard && state == 0x01006900u && paid == damage && hp == saved && saved > damage;
  if (guard && state == 0x01016900u && stage < OPENING_PAID)
    return hp > damage && paid == damage && saved == hp;
  /* 20A524 replaces the previous balance just before 28FB88. A
   * previous debit or guard refund need not match the incoming power. */
  if (stage < OPENING_PAID) {
    if (hp <= damage && !depleted)
      return 0;
    if (stage == OPENING_DEBIT) {
      if (saved != hp)
        return 0;
    } else {
      const int fresh = hp == maximum && !saved && !paid;
      const int refunded = paid && saved == hp && word(p + 0x17c4) == UINT32_MAX && !half(p + 0x17c8);
      if (!fresh && !refunded && !gh_enemy_paid_hit(p, paid))
        return 0;
    }
  } else if (!gh_enemy_paid_hit(p, damage))
    return 0;
  if (stage == OPENING_REACTION && state != (depleted ? gh_enemy_hit_action(e->b.boot_elf, e->b.boot_elf_bytes, effect, p, 0)
                                             : effect == 0x19  ? 0x101u
                                             : effect == 8   ? 0x801u
                                             : effect == 0xf ? 0x301u
                                                             : 1u))
    return 0;
  if (guard && (state==0x16900u||state==0x01016900u) && stage!=OPENING_REACTION)
     return 1;
  if (rise)
    return 1;
  if (md0 && effect == 0x19)
    return 0; /* Dedicated critical and lethal launch ledger. */
  if (attack || flinch)
    return 1;
  if (md0)
    return 0;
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
