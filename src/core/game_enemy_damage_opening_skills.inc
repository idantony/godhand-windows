/* 24E75C issues one pair for either mirror. Move may still be
 * advancing the sample, while a new Take needs a completed interval. */
int gh_enemy_md2_issued_rear(const gh_enemy_actor *enemy)
{
  if (!enemy || !enemy->entry.object.view.bytes || enemy->entry.object.view.size < 0x17c4)
    return 0;
  const uint8_t *p = enemy->entry.object.view.bytes;
  const gh_actor_motion *m = &enemy->motion.motion;
  return (m->flags & 0x40u) && p[0x17c3] <= 1 && m->flags == (0x40u | 2u * p[0x17c3]) &&
         m->blend_frames == 2 && gh_actor_motion_registered_em0a_resource(&m->b) &&
         gh_enemy_entry_model_has_registered_resource(m->b.model) &&
         gh_actor_motion_matches_enemy_call(&enemy->entry, m, 0x42, 1, 0) &&
         m->motion.offset == word(m->b.resource + 0x9f0) &&
         m->sequence_offset == word(m->b.resource + 0x9f4);
}

static int md2_rear_recoil_sample(const gh_enemy_actor *enemy, const uint8_t *p)
{
  const gh_actor_motion *m = &enemy->motion.motion;
  return gh_enemy_md2_issued_rear(enemy) && m->sequence_time >= 0 && m->sequence_time < m->motion.frames &&
         completed_interval_mask(m, p, -1, 0);
}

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
      (!registered_interrupted_clip(e, m) && !(dependency == 0x20a && md2_rear_recoil_sample(enemy, p))))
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
  size_t sequence;
  const gh_md1_attack_row *row = gh_md1_issued_attack(m->b.resource, m->b.resource_bytes, m->motion.offset,
                                                     m->sequence_offset, GH_MD1_STANDARD, &sequence);
  return row && m->motion.frames == row->frames &&
         arena_motion_sample_pair(m, p, row->row, sequence, 10, m->flags, row->intervals, flags);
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
  if ((!reacted && dependency != 0x20a && word(p + 0x2f4) != 0x11500u) ||
      word(p + 0x16d0) != 0x04200002u ||
      (word(p + 0x16d4) != 0x08000400u && (!reacted || word(p + 0x16d4) != 0x08000000u)) || (seq & 0x12cu))
    return 0;
  if (dependency == 0x20a) {
    const gh_md2_attack_track *track = gh_md2_issued_strike(m, reacted ? 0 : word(p + 0x2f4));
    return track && m->flags == 2u * p[0x17c3] && completed_interval_mask(m, p, track->intervals, seq);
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

/* Match 257D80's issued pair after 257AC4 has already selected the
 * get-up. A later hit must never repeat the row selection or its draw. */
static int unarmed_ground_rise(const gh_enemy_actor *enemy, const uint8_t *p, unsigned effect)
{
  const gh_enemy_entry *entry = &enemy->entry;
  const unsigned seq = half(p + 0x3ac);
  if (!isfinite(number(p + 0x17cc)) || !gh_enemy_md2_issued_getup(enemy))
    return 0;
  /* A live recoil retains the whole get-up, including its current
   * phase. A successful counter instead returns through 20B6F0. */
  uint32_t action;
  return gh_enemy_ground_action(entry->b.boot_elf, entry->b.boot_elf_bytes, effect, word(p + 0x564),
                                half(p + 0x54a), word(p + 0x2f4), seq, &action) == GH_GROUND_RECOIL;
}

/* 20B02C selects the facing and timer check before any standing or
 * depleted dispatch. Qualify the issued guard, not the spawn's AI mode. */
static int unarmed_guard_interrupt(const gh_enemy_actor *enemy, const uint8_t *p, unsigned effect)
{
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_motion *m = &enemy->motion.motion;
  const float timer = number(p + 0x173c);
  if (word(p + 0x16d0) != 0x04202402u || word(p + 0x16d4) != 0x08000000u || !isfinite(timer) ||
      number(p + 0x760) >= 1.5707964f ||
      gh_enemy_switch_target(e->b.boot_elf, e->b.boot_elf_bytes, 0x430e20, 0x53, effect - 3u, 0x20b05c) !=
          0x20b05c)
    return 0;
  /* An expired timer refunds the debit without a probe or a 7C cue. */
  if (e->request.dependency_kind == 0x20a)
    return (timer <= 0 || !p[0x17bc]) && md2_guard_sample(m, p);
  return timer > 0 && !word(p + 0x16c4) &&
         (e->request.dependency_kind == 0x200
              ? arena_motion_sample_flags(m, p, 0x39c, 3, 2u * p[0x17c3], 1, 0xc0)
              : registered_em03_guard_sample(enemy, p));
}

#include "game_enemy_r700_wall_debit.h"

/* A later Take can arrive after the wall animation and get-up have
 * finished. The current motion authorizes the new contact. Only a real
 * 272134 debit can explain the prior balance. */
int gh_enemy_committed_wall_hit(const gh_enemy_actor *enemy, const uint8_t *p, unsigned power)
{
  const unsigned before = word(p + 0x17ac);
  const unsigned extra = gh_enemy_wall_debit(enemy->wall_hit.stage);
  return enemy->wall_hit.valid && extra && enemy->wall_hit.debit == extra &&
         enemy->wall_hit.before == (before > power ? before - power : 0) &&
         enemy->wall_hit.after == half(p + 0x54a) && gh_enemy_paid_hit_with_extra(p, power, extra);
}

/* 20A4CC reads the interval after 17CA may have cleared its
 * amplification bit. Validate the authored interval separately from
 * the effective power. Both a strike and a grab can author this bit. */
static int unarmed_amplified_interval(const gh_enemy_actor *enemy, const uint8_t *p, int reacted)
{
  const gh_actor_motion *m = &enemy->motion.motion;
  const unsigned seq = half(p + 0x3ac);
  if ((seq != 0x900 && !(seq == 0x800 && half(p + 0x17ca) == 10)) || p[0x17c3] > 1 ||
      (word(p + 0x16d4) != 0x08000400u && (!reacted || word(p + 0x16d4) != 0x08000000u)) ||
      m->flags != 2u * p[0x17c3])
    return 0;
  const unsigned behavior = word(p + 0x16d0) & ~0x04000000u;
  const unsigned state = reacted ? 0 : word(p + 0x2f4);
  if ((!state || state == 0x14b00) && (behavior == 0x00a00002u || behavior == 0x00200002u) &&
      issued_motion_interval(m, p, 0xc5c, 0xc60, 10, m->flags, 4, 0x900))
    return 1;
  const gh_md2_attack_track *track = gh_md2_issued_strike(m, state);
  return behavior == 0x00200002u && track && completed_interval_mask(m, p, track->intervals, 0x900);
}

/* 23566C publishes the grab pair. With the brace still active and
 * Heat off, 20AF20 takes the 20B390 recoil path and retains that call. */
static int unarmed_braced_grab(const gh_enemy_actor *enemy, const uint8_t *p, unsigned effect, int reacted)
{
  const gh_actor_motion *m = &enemy->motion.motion;
  const unsigned flags = half(p + 0x3ac);
  /* Move clears the brace before binding the depleted launch. Only
   * the paid, outgoing grab may outlive it. Keep checking its issued C1. */
  const unsigned behavior = word(p + 0x16d0) & ~0x04000000u;
  const int spent = reacted && !half(p + 0x54a) && word(p + 0x2f4) == 0x301;
  if (effect != 0x19 || enemy->entry.b.init->heat[0x10] || (!reacted && word(p + 0x2f4) != 0x14b00) ||
      (behavior != 0x00a00002u && !(spent && behavior == 0x00200002u)) ||
      (word(p + 0x16d4) != 0x08000400u && (!reacted || word(p + 0x16d4) != 0x08000000u)) ||
      (flags & ~0x800u) || p[0x17c3] > 1)
    return 0;
  return arena_motion_sample_flags(m, p, 0xc5c, 10, 2u * p[0x17c3], 4, flags) ||
         unarmed_amplified_interval(enemy, p, reacted);
}

/* Single-hit and refunded ledgers are distinct on both models. */
enum opening_skill_stage { OPENING_NEW, OPENING_DEBIT, OPENING_PAID, OPENING_REACTION, OPENING_REFUND };
/* 20A4CC doubles the published amount only if the effective bit
 * survives 17CA. By the debit stage the original has updated both. */
static unsigned opening_skill_power(const uint8_t *p, unsigned effect, unsigned base,
                                    enum opening_skill_stage stage)
{
  return effect == 0x19 && (half(p + 0x3ac) & 0x100u) && (stage != OPENING_NEW || !half(p + 0x17ca))
             ? base * 2u
             : base;
}

static uint32_t live_combo_action(const gh_enemy_entry *e, const uint8_t *p)
{
  const uint32_t target = gh_enemy_live_target(e->b.boot_elf, e->b.boot_elf_bytes, 0x19);
  if (target != 0x20c288 || !isfinite(number(p + 0x17cc)))
    return 0;
  return gh_enemy_standing_action(target, 0x19, word(p + 0x564), word(p + 0x2f4), half(p + 0x3ac),
                                  number(p + 0x17cc) > 0);
}

/* The stun and impact consumers run after 20A524. Both need the same
 * authenticated reaction and the actual doubled amount in the ledger. */
static int unarmed_amplified_hit(int reacted, const uint8_t *p, unsigned effect)
{
  return reacted && effect == 0x19 && word(p + 0x17b4) == 20;
}

static int opening_skill_take(const gh_enemy_actor *enemy, const gh_title_player_view *player,
                              unsigned effect, enum opening_skill_stage stage)
{
  unsigned damage = gh_enemy_unarmed_base_power(effect);
  if (!damage || !enemy)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const uint8_t *actor = e->object.view.bytes;
  if (!actor || e->object.view.size < 0x1944)
    return 0;
  const unsigned sequence = half(actor + 0x3ac);
  const int grounded = (sequence & 0x12cu) == 8 && e->request.dependency_kind == 0x20a &&
                       gh_enemy_unarmed_ground_power(damage);
  if (!half(actor + 0x54a) && (grounded || sequence == 4)) {
    /* Both a falling actor and an actor on the ground can receive a
     * fresh hit after HP runs out. 20A524 saves zero. Only the grounded
     * branch rolls 20B630 before choosing its reaction. */
    if ((!grounded && e->request.dependency_kind == 0x20a) ||
        !unarmed_skill_owner(enemy, player, e->request.dependency_kind, effect, damage) ||
        stage == OPENING_REFUND || e->b.init->heat[0x10] || word(player->bytes + 0x5fc) ||
        (word(actor + 0x16d0) & 0x846020u) || (word(actor + 0x16d4) & 0x04180040u) ||
        !(number(actor + 0x1734) <= 0) || !(number(actor + 0x1740) <= 0) ||
        !completed_interval_mask(&enemy->motion.motion, actor, -1, sequence))
      return 0;
    uint32_t action = 0;
    if (grounded) {
      /* Once 20A524 replaces the old balance, the issued C1 and the
       * completed interval above remain authoritative. A second hit
       * during the resulting flinch takes the very same ground switch. */
      const gh_actor_motion *m = &enemy->motion.motion;
      if ((stage == OPENING_NEW && !gh_actor_motion_bound_landed_wave(m) &&
           !(gh_actor_motion_bound_md2_wall(m) &&
             gh_enemy_committed_wall_hit(enemy, actor, word(actor + 0x17b4)))) ||
          m->blend_frames != 3 || m->flags != 2u * actor[0x17c3] ||
          gh_enemy_ground_action(e->b.boot_elf, e->b.boot_elf_bytes, effect, word(actor + 0x564), 0,
                                 word(actor + 0x2f4), sequence, &action) != GH_GROUND_ACTION ||
          action != 0x1301u)
        return 0;
    } else
      action = gh_enemy_hit_action(e->b.boot_elf, e->b.boot_elf_bytes, effect, actor, 1);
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
      !isfinite(number(p + 0x760)) || !isfinite(number(p + 0x5a8)) ||
      !(number(p + 0x1734) <= 0) || !(number(p + 0x1740) <= 0) || !isfinite(number(p + 0x17cc)))
    return 0;
  const unsigned state = word(p + 0x2f4), hp = half(p + 0x54a), saved = word(p + 0x17ac),
                 paid = word(p + 0x17b4);
  /* 2580B8 owns the active stun. A normal Give can interrupt it
   * before the timer expires. 26F1D8 tests the timer again at dispatch. */
  const int stunned = md2 && effect == 0x19 && (stage == OPENING_REACTION || state == 0x10f01u) &&
                      number(p + 0x17cc) > 0 && p[0x17c3] <= 1 &&
                      (word(p + 0x16d0) & ~0x04000000u) == 0x00200082u && word(p + 0x16d4) == 0x08000000u &&
                      arena_motion_sample_flags(m, p, 0xadc, 3, 2u * p[0x17c3], 0, 0);
  if (number(p + 0x17cc) > 0 && !stunned)
    return 0;
  const int pressure = md2 && effect == 0x19 && !e->b.init->heat[0x10] && !word(player->bytes + 0x5fc) &&
                       unarmed_amplified_interval(enemy, p, stage == OPENING_REACTION);
  if (pressure)
    damage = opening_skill_power(p, effect, damage, stage);
  if (pressure && (stage < OPENING_PAID ? hp <= damage : !hp))
    return 0;
  const int brace = md2 && !word(player->bytes + 0x5fc) &&
                    unarmed_braced_grab(enemy, p, effect, stage == OPENING_REACTION);
  /* 20B390 tests HP before deflecting a braced hit. A lethal grab
   * interruption continues into the normal depleted table. */
  const int depleted = stage != OPENING_REFUND &&
                       (stage < OPENING_PAID ? hp && hp <= damage : !hp) && !e->b.init->heat[0x10] &&
                       !word(player->bytes + 0x5fc) && !(half(p + 0x3ac) & 0x12cu) &&
                       !(word(p + 0x16d0) & (brace ? 0x6020u : 0x806020u)) && !(word(p + 0x16d4) & 0x180040u) &&
                       gh_enemy_hit_action(e->b.boot_elf, e->b.boot_elf_bytes, effect, p, 0);
  if ((!hp && !depleted) || hp > half(p + 0x548))
    return 0;
  /* An active strike can overlap the same actor again once 54C has
     * expired. 20A524 refreshes 17AC immediately before 28FB88. */
  const unsigned maximum = half(p + 0x548);
  const int reacted = stage == OPENING_REACTION;
  const int ground = md2 && (state == 0x10d01u || (stage == OPENING_REFUND && state == 0x1401u)) &&
                     unarmed_ground_rise(enemy, p, effect);
  const int rise = !md2 && unarmed_rise_interrupt(m, p, reacted);
  /* The wait and front hurt clips survive the frame reset of bit
   * 04000000. A hit can arrive before the first AI update sets bit 2. */
  const uint32_t live_behavior = word(p + 0x16d0) & ~0x04000002u;
  /* 6B/6C can finish between two hits. The final sample still belongs
   * to the outgoing call until a new motion is issued. */
  const int tail = !state && m->sequence_time + m->sequence_window >= m->motion.frames;
  const int wait = md2 && (reacted || tail || state == 0x16b00u || state == 0x16c00u) &&
                   (live_behavior == 0x00200400u || (reacted && live_behavior == 0x00200000u)) &&
                   word(p + 0x16d4) == 0x08000000u && !(half(p + 0x3ac) & 0x12cu) &&
                   m->blend_frames == 10 && m->flags == 2u * p[0x17c3] &&
                   completed_interval_mask(m, p, -1, half(p + 0x3ac)) &&
                   gh_md2_wait_pair(m->b.resource, m->b.resource_bytes, m->motion.offset,
                                    m->sequence_offset, !reacted && state == 0x16c00u);
  const int attack = pressure || unarmed_strike_interrupt(m, p, dependency, reacted);
  /* A fresh Give can land during a previous hurt clip after the
   * immunity timer expires. Authenticate the issued pair instead of
   * expecting the previous attack action or the previous power. */
  const int flinch = md2 && live_behavior == 0x00200000u && word(p + 0x16d4) == 0x08000000u &&
                     (((reacted || state == 0x10101u) && md2_front_recoil_sample(m, p)) ||
                      ((reacted || state == 0x30101u) && md2_rear_recoil_sample(enemy, p)));
  const int guard = effect == 0x19 && !word(player->bytes + 0x5fc) &&
                    unarmed_guard_interrupt(enemy, p, effect);
  if (md2 && !attack && !flinch && !ground && !guard && !wait && !brace && !stunned)
    return 0;
  if (stage == OPENING_REFUND) {
    if (hp != saved || paid != damage || saved <= damage)
      return 0;
    /* The sound can pause after the HP refund but before the guard
     * clears its cue. Ground recovery commits these fields together. */
    if (ground)
      return state == 0x1401u && word(p + 0x54c) == 0x40a00000u && !p[0x1866] &&
             word(p + 0x17c4) == UINT32_MAX && !half(p + 0x17c8);
    return guard && state == 0x01006900u && number(p + 0x173c) > 0;
  }
  if (guard && reacted)
    return number(p + 0x173c) <= 0 && state == 0x6f00u && paid == damage && saved == hp && saved > damage;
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
      /* 20B1E8 restores HP but leaves the queued sound fields alone. */
      const int deflected = wait && saved == hp && paid && word(p + 0x17c4) == 1 && half(p + 0x17c8) == 0x2a;
      if (!fresh && !refunded && !deflected && !gh_enemy_paid_hit(p, paid) &&
          !gh_enemy_committed_wall_hit(enemy, p, paid))
        return 0;
    }
  } else if (!gh_enemy_paid_hit(p, damage))
    return 0;
  if (ground)
    return !depleted;
  if (brace && !depleted)
    return state == 0x14b00;
  if (stage == OPENING_REACTION && state != (depleted ? gh_enemy_hit_action(e->b.boot_elf, e->b.boot_elf_bytes, effect, p, 0)
                                             : effect == 0x19  ? live_combo_action(e, p)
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
  if (attack || flinch || wait || brace || stunned)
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
  const int six_c = state == 0x16c00u;
  return (reacted || state == 0x16b00u || six_c || tail) && word(p + 0x16d0) == 0x04008400u &&
         word(p + 0x16d4) == 0x08000000u && m->blend_frames == 10 && m->flags == 2u * p[0x17c3] &&
         !(half(p + 0x3ac) & 0x12cu) && completed_interval_mask(m, p, -1, half(p + 0x3ac)) &&
         gh_default_wait_index(m->b.resource, m->b.resource_bytes, m->motion.offset, m->sequence_offset,
                               reacted || six_c || tail) < DEFAULT_6C_COUNT;
}
