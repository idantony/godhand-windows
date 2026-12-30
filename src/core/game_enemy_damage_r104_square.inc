/* R104 EM03. Keep the original attack, Take and resulting ledger together. */
/* The genuine21DEF4 short attack reaches20B960 in SEQ0 or800.
 * Neither bit selects the airborne branch. Depleted Give07 uses20BB80/9C,
 * before live counter probes; authenticate the same C1 and PL00 Take.
 * Only the clamped3-point lethal contact is admitted here. */
static int r104_front_take_sample(const gh_enemy_actor *, const uint8_t *, uint32_t);
static int r104_short_square_take(const gh_enemy_actor *enemy, const uint8_t *p, int committed)
{
  const gh_actor_motion *m = &enemy->motion.motion;
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  const gh_title_player_view *source = NULL;
  const uint32_t state = word(p + 0x2f4);
  const uint16_t seq = half(p + 0x3ac);
  if (!gh_actor_motion_r104_wall_resource(&m->b))
    return 0;
  /* 23BF50 chooses1A30/38/40.23C348 passes t1=0, releasing the
  * old SEQ just like21DEF4.20BB9C may already have replaced6B by02. */
  const int wait = state == 0x16b00u ||
                   (committed && state == 2 && m->b.resource_bytes >= 0x1a48 &&
                    (gh_actor_motion_r104_wall_row(m, 0x1a30) || gh_actor_motion_r104_wall_row(m, 0x1a38) ||
                     gh_actor_motion_r104_wall_row(m, 0x1a40)));
  /* 20BB80 checks remaining HP while the interrupted 24DD3C clip is still bound.
 * Keep its actual release, two-frame blend and zero interval through 271CF8. */
  const int front = committed && r104_front_take_sample(enemy, p, 2u);
  if ((!front && state != (wait ? 0x16b00u : 0x11500u) && (!committed || state != 2)) ||
      (wait ? seq != 0 : (seq != 0 && seq != 0x800)) || p[0x17bc] != 2 || p[0x17ba] != 2 ||
      p[0x17b9] != 2 || p[0x17bb] != 1 || p[0x17bd] != 2 || (word(p + 0x16d0) & 0x806020u) ||
      (word(p + 0x16d4) & 0x180040u) || !registered_reaction_call(&enemy->entry, m, 2u, 1) ||
      gh_hitarea_object_last_hit_actor(body, &source) || !source ||
      !registered_player_take(enemy, body, source, 0x203) || half(body->bytes + 0x46) != 7 ||
      half(body->bytes + 0x44) != 100 || word(body->bytes + 0x4c) != 3 || word(body->bytes + 0x60) != 3 ||
      word(source->bytes + 0x2f4) != 0x10b00u || word(source->bytes + 0x5e8) || body->state->heat[0x10])
    return 0;
  if (committed) {
    if (half(p + 0x54a) || !word(p + 0x17ac) || word(p + 0x17ac) > 3 || word(p + 0x17b4) != 3)
      return 0;
  } else if (!half(p + 0x54a) || half(p + 0x54a) > 3)
    return 0;
  if (front)
    return 1;
  return r104_square_track(m, p, wait ? R104_WAIT : R104_MELEE);
}

/* 24DD3C's native250 first-punch pair remains the outgoing C1 when
 * the next PL00 Square arrives. 20BB80 tests the new Take normally;
 * it does not require another attack/wait action between contacts. */
/* The own MD0 front rows store frame count at MTB3+4:9D0=101,
 *9D8=91. +6 is the packed track encoding, not a frame count. */
static int r104_front_clip(const gh_actor_motion *m, const uint8_t *p)
{
  return gh_actor_motion_r104_wall_call(m, 2) && !half(p + 0x3ac) &&
         ((m->motion.frames == 101 &&
           arena_motion_sample_pair(m, p, 0x9d0, 0x9d4, 2, 2u * p[0x17c3], 0, 0)) ||
          (m->motion.frames == 91 &&
           arena_motion_sample_pair(m, p, 0x9d8, 0x9dc, 2, 2u * p[0x17c3], 0, 0)));
}
/* The opening wait can be interrupted before 26314C enables the
 * attack selector. The next light or heavy recoil still owns its C1.
 * These two fields change together. Neither is the superarmor bit. */
static int r104_recoil_mode(const uint8_t *p)
{
  const unsigned behavior = word(p + 0x16d0), status = word(p + 0x16d4);
  return (behavior == 0x24000002u && status == 0x1000u) ||
         (behavior == 0x24200002u && status == 0x08001000u);
}

static int r104_front_take_call(const gh_enemy_actor *enemy, const uint8_t *p)
{
  return r104_front_take_sample(enemy, p, 0);
}
static int r104_front_take_sample(const gh_enemy_actor *enemy, const uint8_t *p, uint32_t replacement)
{
  const gh_actor_motion *m = &enemy->motion.motion;
  const int recoil =
      half(p + 0x2f4) == 0x0101 && !p[0x2f7] && (p[0x2f6] == 0 || p[0x2f6] == 1 || p[0x2f6] == 3);
  /* D324 can refund a hit and select guard before rebinding the model. */
  const int replaced = replacement && word(p + 0x2f4) == replacement;
  /* The chooser can publish 21 or 45 before the new C1 opens.
   * Receive still reads the 9D0/9D8 front sample and its paid ledger.
   * Only the issued action can set the next move's brace. */
  const unsigned next = word(p + 0x2f4);
  const int prebind = !replacement && (next == 0x2100u || next == 0x4500u);
  return (recoil || prebind || replaced) && r104_recoil_mode(p) && r104_front_clip(m,p);
}
/* Entry and paid consumers keep the prior debit. Only the actual28FB88
 * consumer may use20A524's intervening17AC=currentHP snapshot. */
static int r104_front_take_ledger(const uint8_t *p, int debit_ready)
{
  const unsigned hp = half(p + 0x54a), prior = word(p + 0x17ac), power = word(p + 0x17b4);
  return hp && prior && prior <= half(p + 0x548) && (power == 3 || power == 4 || power == 6 || power == 8 || power == 10 || power == 12) &&
         prior == (debit_ready ? hp : hp + power);
}
/* A final ordinary Give12 can exhaust HP while24CCA8's own front
 * recoil C1 is still bound.431664 selects20BBB0, then20CA90 writes
 *0701 before live counters. Keep the full12 even when HP was only1. */
static int r104_front_lethal_kick(const gh_enemy_actor *enemy, const uint8_t *p, unsigned remaining)
{
  if (!enemy || !p || enemy->entry.object.view.size < 0x1944 || half(p + 0x54a) ||
      !r104_front_take_sample(enemy, p, 0x701u) || half(p + 0x17ca) != remaining || p[0x17b9] != 2 ||
      p[0x17ba] != 2 || p[0x17bb] != 1 || p[0x17bc] != 2 || p[0x17bd] != 2)
    return 0;
  const unsigned saved = word(p + 0x17ac);
  if (!saved || saved > 12 || saved > half(p + 0x548) || word(p + 0x17b4) != 12)
    return 0;
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  const gh_title_player_view *source = NULL;
  return !gh_hitarea_object_last_hit_actor(body, &source) && source &&
         registered_player_take(enemy, body, source, 0x203) && word(body->bytes + 0x44) == 0x0012000au &&
         word(body->bytes + 0x4c) == 12 && word(source->bytes + 0x2f4) == 0x10b00u &&
         word(source->bytes + 0x5e8) == 29;
}

int gh_enemy_r104_fatal_kick(const gh_enemy_actor *enemy, const gh_title_player_view *player)
{
  const gh_title_player_view *source = NULL;
  if (!enemy || !player || !enemy->hitareas.created[0] || enemy->entry.object.view.size < 0x1944 ||
      gh_hitarea_object_last_hit_actor(&enemy->hitareas.units[0], &source) || source != player)
    return 0;
  const uint8_t *p = enemy->entry.object.view.bytes;
  /* The post-Take timer pass runs once before the first 253DE8 call. */
  return p && word(p + 0x2f4) == 0x701u && r104_front_lethal_kick(enemy, p, 9);
}

static int r104_recoil_square_take(const gh_enemy_actor *enemy, const uint8_t *p, int debit_ready)
{
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  const gh_title_player_view *source = NULL;
  return r104_front_take_call(enemy, p) && r104_front_take_ledger(p, debit_ready) &&
         !gh_hitarea_object_last_hit_actor(body, &source) && source &&
         registered_player_take(enemy, body, source, 0x203) && square_combo_packet(body) &&
         word(body->bytes + 0x4c) == 3 && half(body->bytes + 0x44) == 100 &&
         word(source->bytes + 0x2f4) == 0x10b00u && !word(source->bytes + 0x5e8);
}
/* 211DE4's idle can still own the sampled pose when the selector has
 * already chosen an attack. Bind the current clip independently of the
 * next action and leave each Take's damage and counter rules to its caller. */
static int r104_issued_idle(const gh_actor_motion *m, const uint8_t *p)
{
  return m->motion.frames == 91 && gh_actor_motion_r104_wall_call(m, 10) &&
         arena_motion_sample_pair(m, p, 0x18f0, 0x18f4, 10, 2u * p[0x17c3], 0, 0);
}

/* 2269F0 keeps 19C8 bound after the projectile and the brace have
 * ended. Both Give12 and Give19 may interrupt this recovery. */
static int r104_released_ranged_sample(const gh_actor_motion *m, const uint8_t *p)
{
  return !half(p + 0x3ac) && word(p + 0x16d0) == 0x24200002u && word(p + 0x16d4) == 0x08001000u &&
         m->motion.frames == 114 && gh_actor_motion_r104_wall_call(m, 10) &&
         r104_square_track(m, p, R104_RANGED);
}

static int r104_issued_attack_sample(const gh_enemy_actor *, const uint8_t *);
static int r104_critical_melee_sample(const gh_enemy_actor *, const uint8_t *, int give19);

/* 23BF50 and 23CDB0 bind the same wait table. 20A178 does not
 * reject a wait for the 8000 behavior bit. Validate the live call and
 * its sampled SEQ independently of the subsequent HP branch. */
static int r104_wait_action(uint32_t state)
{
  return state == 0x16b00u || state == 0x16c00u;
}

static int r104_attack_window(const gh_actor_motion *m, const uint8_t *p)
{
  const unsigned blocked=r104_wait_action(word(p+0x2f4))?0x6020u:0xe020u;
  return !(word(p + 0x16d0) & blocked) && !(word(p + 0x16d4) & 0x04080040u) && p[0x17b9] == 2 &&
         p[0x17ba] == 2 && p[0x17bb] == 1 && p[0x17bc] == 2 && p[0x17bd] == 2 &&
         isfinite(number(p + 0x1740)) && number(p + 0x1740) <= 0 && isfinite(number(p + 0x1734)) &&
         number(p + 0x1734) <= 0 && m->sequence_time >= 0 && m->sequence_time < m->motion.frames;
}

static int r104_guard_contact(const gh_enemy_actor *, const uint8_t *, uint16_t effect, int refunded);

static int r104_skill37_packet(const gh_enemy_actor *enemy, const gh_title_player_view *player)
{
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  gh_hitarea_player_contact contact;
  if (!player || player->size < 0x1684 || !registered_player_take(enemy, body, player, 0x203) ||
      word(body->bytes + 0x44) != 0x0019000au || word(body->bytes + 0x4c) != 10 ||
      gh_hitarea_contact_player(body, player, &contact))
    return 0;
  /* 1FD100 copies the Give before either fighter handles the trade.
   * The player may already be recoiling when 20A178 consumes it. */
  if (contact.recorded)
    return contact.action == 0x10b00u && contact.skill == 37;
  return word(player->bytes + 0x2f4) == 0x10b00u && word(player->bytes + 0x5e8) == 37;
}

/* 257948 opens B0C without releasing the old C1. Its first interval
 * carries SEQ8. Superarmor at 20B394 precedes the grounded branch.
 * 20A524 snapshots HP before 28FB88 replaces the old wall debit. */
static int r104_skill37_rise(const gh_enemy_actor *enemy, const uint8_t *p, int post)
{
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint32_t state = word(p + 0x2f4), behavior = word(p + 0x16d0);
  const unsigned seq = half(p + 0x3ac);
  /* After frame 45, SEQ8 and the brace have both expired. 20C484
   * can replace the action before the caller retires this rise. */
  const int stunned = behavior == 0x24a00082u && isfinite(number(p+0x17cc)) && number(p+0x17cc)>0;
  const int braced = seq == 8 && (behavior == 0x24a00002u || stunned) && state == 0x10d01u;
  const int exposed = !seq && behavior == 0x24200002u && state == (post == 1 ? 0x101u : 0x10d01u);
  if ((!braced && !exposed) || word(p + 0x16d4) != 0x08001000u || m->motion.frames != 76 ||
      !registered_reaction_call(&enemy->entry, m, 2u, 0) ||
      !arena_motion_sample_pair(m, p, 0xb0c, 0xb10, 10, 2u * p[0x17c3], 2, seq))
    return 0;
  const unsigned hp = half(p + 0x54a), saved = word(p + 0x17ac), power = word(p + 0x17b4);
  if (!hp || saved > half(p + 0x548))
    return 0;
  if (post == 2)
    return saved == hp && (power == 20 || power == 10);
  if (power == 10)
    return saved == hp + 10 || (!post && stunned && saved == hp + 20);
  return !post && power == 20 && (saved == hp + 20 || saved == hp + 30);
}

/* Resolve the issued clip before looking at the action. 20C484 may
 * have replaced that action with 0101 by the time the caller returns. */
static uint32_t r104_skill37_action(const gh_actor_motion *m, const uint8_t *p)
{
  if (word(p + 0x16d0) == 0x24200402u && word(p + 0x16d4) == 0x08001000u && !half(p + 0x3ac)) {
    if (m->blend_frames == 1 && m->motion.frames == 19 &&
        arena_motion_sample_pair(m, p, 0x1a28, 0x1a2c, 1, 2u * p[0x17c3], 1, 0))
      return 0x16f00u; /* 23D8F4 after the guard expired. */
    if (m->blend_frames == 10 && r104_square_track(m, p, R104_WAIT))
      return 0x16c00u;
    /* 18F0 can still be current before an idle decision or after it
     * has selected 15. The issued call authenticates the mirror bit. */
    if (r104_issued_idle(m, p))
      return word(p + 0x2f4) == 0x10000u ? 0x10000u : 0x1500u;
    return 0;
  }
  if (r104_released_ranged_sample(m, p))
    return 0x12300u;
  /* On the last 1A58 interval the grab has lost its brace. The
   * original Give19 can replace 4B with a front recoil before C1 changes. */
  if (word(p + 0x16d0) == 0x24200002u && word(p + 0x16d4) == 0x08001000u && half(p + 0x3ac) == 0x10 &&
      m->blend_frames == 10 && m->motion.frames == 73 && r104_square_track(m, p, R104_GRAB))
    return 0x14b00u;
  if (m->blend_frames == 10 && word(p + 0x16d0) == 0x24200002u && word(p + 0x16d4) == 0x08001400u &&
      r104_square_track(m, p, R104_MELEE))
    return 0x11500u;
  return 0;
}

/* 20C288 calls 26F1D8 before checking SEQ100. A live stun selects
 * 0301 on the original power10 debit. Both the interrupted front
 * reaction and 25821C's ADC can have the same actor-owned marker. */
static int r104_stunned19_sample(const gh_enemy_actor *enemy, const uint8_t *p, int post)
{
  const gh_actor_motion *m = &enemy->motion.motion;
  const unsigned state = word(p + 0x2f4), hp = half(p + 0x54a), saved = word(p + 0x17ac);
  if (!hp || saved > half(p + 0x548) || word(p + 0x17b4) != 10 || half(p + 0x3ac) ||
      word(p + 0x16d0) != 0x24200082u || word(p + 0x16d4) != 0x08001000u || !isfinite(number(p + 0x17cc)) ||
      number(p + 0x17cc) <= 0 || saved != (post == 2 ? hp : hp + 10u) || (post == 1 && state != 0x301u))
    return 0;
  /* During B0C, the brace and SEQ8 expire before the stun timer.
   * 20C290 still sees the live stun after 20B394 stops guarding. */
  if (gh_actor_motion_r104_wall_row(m, 0xb0c))
    return (post == 1 || state == 0x10d01u) && m->motion.frames == 76 &&
           registered_reaction_call(&enemy->entry, m, 2u, 0) &&
           arena_motion_sample_pair(m, p, 0xb0c, 0xb10, 10, 2u * p[0x17c3], 2, 0);
  if (m->blend_frames == 2)
    return (post == 1 || state == 0x10101u) && gh_actor_motion_r104_wall_row(m, 0x9d8) &&
           r104_front_clip(m, p);
  return (post == 1 || state == 0x10f01u) && gh_actor_motion_r104_wall_call(m, 3) &&
         m->motion.frames == 111 && arena_motion_sample_pair(m, p, 0xadc, 0xae0, 3, 2u * p[0x17c3], 0, 0);
}

/* Original R104203/250 Give19 from PL00's equipped37. The shared
 * 20C288 table reaches20C484 at rank1; the incoming21DEF4 C1 survives
 * the debit, stun and271810 calls until Move binds its own9D0/9D8. */
static int r104_combo19_take(const gh_enemy_actor *enemy, const gh_title_player_view *player, int post)
{
  if (!enemy || !enemy->entry.object.view.bytes || enemy->entry.object.view.size < 0x1944 ||
      !r104_skill37_packet(enemy, player))
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = enemy->entry.object.view.bytes;
  if (!gh_actor_motion_r104_wall_resource(&m->b))
    return 0;
  if (word(p + 0x16d0) == 0x24200082u)
    return r104_stunned19_sample(enemy, p, post);
  /* B0C and the 19E8 sweep both keep their preceding C1. Identify the
   * actual clip, including after 20C484 replaces the action. */
  if (gh_actor_motion_r104_wall_row(m, 0xb0c))
    return r104_skill37_rise(enemy, p, post);
  /* 20A574 doubles the registered Give. 20C298 tests SEQ100 before
   * the dep250 table. 20C2D4 selects 0301 while the old C1 survives. */
  if (half(p + 0x3ac) & 0x100u) {
    const unsigned hp = half(p + 0x54a), saved = word(p + 0x17ac);
    if (post == 1)
      return gh_r104_skill37_critical_sample(enemy);
    return hp > 20 && hp <= half(p + 0x548) && word(p + 0x2f4) != 0x301u && (post != 2 || saved == hp) &&
           r104_critical_melee_sample(enemy, p, 1);
  }
  /* The live 1A18 can span the guard timeout. At 28FB88 the saved HP
   * precedes the debit. At 208DC0 and 271810 the refund has run. */
  if (m->blend_frames == 3)
    return r104_guard_contact(enemy, p, 0x19, post == 1) &&
           (post != 2 || word(p + 0x17ac) == half(p + 0x54a)) && (post != 1 || word(p + 0x17b4) == 10);
  /* 20B394 precedes the Give19 reaction table. A live brace takes
   * the debit but keeps the same action and motion through 271810. */
  if (word(p + 0x16d0) & 0x800000u) {
    const unsigned hp = half(p + 0x54a), saved = word(p + 0x17ac);
    if (!hp || hp > half(p + 0x548) || (half(p + 0x3ac) & 0x12cu) || !r104_issued_attack_sample(enemy, p))
      return 0;
    if (post == 1)
      return saved == hp + 10u && saved <= half(p + 0x548) && word(p + 0x17b4) == 10;
    return post != 2 || saved == hp;
  }
  if (!gh_actor_motion_r104_wall_call(m, m->blend_frames) || p[0x17b9] != 2 || p[0x17ba] != 2 ||
      p[0x17bb] != 1 || p[0x17bc] != 2 || p[0x17bd] != 2 || p[0x2f7] || !isfinite(m->sequence_time) ||
      m->sequence_time < 0 || m->sequence_time >= m->motion.frames || (half(p + 0x3ac) & 0x12cu))
    return 0;
  /* A second Give19 can land on the opening recoil before the AI
   * refreshes its target. Its C1 and 10-point debit are already live. */
  const int opening = word(p + 0x16d0) == 0x24000002u && word(p + 0x16d4) == 0x1000u &&
                      word(p + 0x17b4) == 10 && half(p + 0x2f4) == 0x0101u &&
                      (p[0x2f6] == 0 || p[0x2f6] == 1 || p[0x2f6] == 3) && r104_front_clip(m, p);
  const int front = opening || r104_front_take_call(enemy, p);
  const uint32_t action = r104_skill37_action(m, p);
  /* 23CDB0 can leave the completed wait bound at action zero.
   * The ordinary opening 1A38 has not acquired a target yet. */
  const int ended = !action && word(p + 0x16d0) == 0x24008400u && word(p + 0x16d4) == 0x1000u &&
                    !half(p + 0x3ac) && p[0x436] && m->blend_frames == 10 && m->motion.frames == 76 &&
                    m->sequence_time == 75.0f && word(p + 0x41c) == 0x42960000u &&
                    word(p + 0x430) == 0x42960000u && gh_actor_motion_r104_wall_row(m, 0x1a38) &&
                    r104_square_track(m, p, R104_WAIT);
  if (!action && !front && !ended)
    return 0;
  const unsigned hp = half(p + 0x54a), before = word(p + 0x17ac);
  const int paid = half(p + 0x2f4) == 0x0101u && (p[0x2f6] == 0 || p[0x2f6] == 1 || p[0x2f6] == 3) && hp &&
                   word(p + 0x17b4) == 10 && before == hp + 10u && before <= half(p + 0x548);
  if (post == 1)
    return paid;
  /* 20A524 overwrites 17AC before the 28FB88 debit. */
  if (front)
    return r104_front_take_ledger(p, post == 2);
  return paid || (word(p + 0x2f4) == action && hp && (post != 2 || before == hp) &&
                  isfinite(number(p + 0x1734)) && number(p + 0x1734) <= 0 && isfinite(number(p + 0x1740)) &&
                  number(p + 0x1740) <= 0 && isfinite(number(p + 0x17cc)) && number(p + 0x17cc) <= 0);
}

/* The body Take is retired before a suspended 24F638 resumes. The
 * original sampled C1 and paid ledger survive until the recoil binds. */
int gh_r104_skill37_critical_sample(const gh_enemy_actor *enemy)
{
  if (!enemy || !enemy->entry.object.view.bytes || enemy->entry.object.view.size < 0x1944)
    return 0;
  const uint8_t *p = enemy->entry.object.view.bytes;
  const unsigned hp = half(p + 0x54a), saved = word(p + 0x17ac);
  if (word(p + 0x17b4) == 10)
    return r104_stunned19_sample(enemy, p, 1);
  return hp && saved == hp + 20u && saved <= half(p + 0x548) && word(p + 0x17b4) == 20 &&
         word(p + 0x2f4) == 0x301u && r104_critical_melee_sample(enemy, p, 1);
}

int gh_r104_skill37_critical_post(const gh_enemy_actor *enemy, const gh_title_player_view *player)
{
  return gh_r104_skill37_critical_sample(enemy) && r104_skill37_packet(enemy, player);
}

/* The 19BC sequence starts with SEQ800 and clears its critical
 * interval at frame 91. Both outside intervals accept ordinary damage. */
static int r104_unamplified_chain(const gh_enemy_actor *enemy, const uint8_t *p)
{
  const gh_actor_motion *m = &enemy->motion.motion;
  const unsigned state = word(p + 0x2f4), seq = half(p + 0x3ac), status = word(p + 0x16d4);
  if ((state != 0x11600u && !(state == 2 && !half(p + 0x54a))) || word(p + 0x16d0) != 0x24200002u ||
      !gh_actor_motion_r104_wall_call(m, 10) || m->motion.frames != 126)
    return 0;
  const float time = m->sequence_time;
  const int startup = seq == 0x800 && status == 0x08001400u && time >= 0 && time < 15;
  const int recovery = !seq && status == 0x08001000u && time >= 91 && time < 126;
  return (startup || recovery) &&
         (arena_motion_sample_pair(m, p, 0x19bc, 0x19c0, 10, 2u * p[0x17c3], 8, seq) ||
          arena_motion_sample_pair(m, p, 0x19bc, 0x19c4, 10, 2u * p[0x17c3], 8, seq));
}

/* PL00's starting four-hit chain. 3BC7D0 gives the base power
 * and the issued Give07 selects the matching program. A six-point
 * finisher is not the doubled opening punch from SEQ100. */
static int r104_combo_give(const gh_enemy_actor *enemy)
{
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  const gh_title_player_view *source = NULL;
  if (gh_hitarea_object_last_hit_actor(body, &source) || !source ||
      !registered_player_take(enemy, body, source, 0x203) || !square_combo_packet(body))
    return 0;
  gh_hitarea_player_contact contact;
  if (gh_hitarea_contact_player(body, source, &contact))
    return 0;
  /* During 0B00 the player can bind the next technique before EM03
   * reads the previous Give. In a trade PL00 may even be in recoil. */
  const unsigned action = contact.recorded ? contact.action : word(source->bytes + 0x2f4);
  if (action != 0x10b00u &&
      !(action == 0x0b00u && (contact.recorded || word(source->bytes + 0x15f4) == 0x420)))
    return 0;
  const unsigned power = word(body->bytes + 0x4c);
  switch (contact.recorded?contact.skill:word(source->bytes+0x5e8)) {
  case 0:
    return power == 3;
  case 4:
  case 10:
    return power == 4;
  case 13:
    return power == 6;
  default:
    return 0;
  }
}

/* 436120[250-205] selects21515C: own194C/1950, duration7.
 * 215234..248 binds start0 for variant1, blend3, flags40|mirror,
 * rawt1=0 (release previous). SEQ has only25..30 mask10. */
static int r104_rear_evade_square_sample(const gh_enemy_actor *enemy, const uint8_t *p)
{
  if (!enemy || !p || !gh_actor_motion_r104_wall_resource(&enemy->motion.motion.b) ||
      word(p + 0x16d0) != 0x24200002u || word(p + 0x16d4) != 0x08001000u || half(p + 0x3ac) ||
      p[0x17c3] > 1)
    return 0;
  const unsigned state = word(p + 0x2f4);
  if (state != 0x01010a00u && state != 1u && state != 0x101u)
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  if (m->sequence_offset > m->b.resource_bytes || m->b.resource_bytes - m->sequence_offset < 0x20)
    return 0;
  const uint8_t *h = m->b.resource + m->sequence_offset;
  return m->motion.frames == 30 && !m->original_call.start_frame_bits && m->blend_frames == 3 &&
         m->flags == (0x40u | 2u * p[0x17c3]) && owned_reaction_invocation_flags(enemy, 0x42u) &&
         word(h + 8) == 0x00010020u && half(h + 0x10) == 0x4c && half(h + 0x12) == 1 &&
         half(h + 0x14) == 0x54 && !half(h + 0x16) && word(h + 0x18) == 0x01010101u &&
         word(h + 0x1c) == 0xefefef01u &&
         arena_motion_sample_pair(m, p, 0x194c, 0x1950, 3, 0x40u | 2u * p[0x17c3], 1, 0);
}

/* 211DE4 selects original18F0/18F4 idle,91 frames with no flags.
 * A normal Give07 uses the same selector-two Take as an ordinary attack;
 * retain the published idle C1 until Move binds the selected reaction. */
static int r104_idle_square_sample(const gh_enemy_actor *enemy, const uint8_t *p, int debit_ready)
{
  if (!enemy || !p || !r104_combo_give(enemy) ||
      !gh_actor_motion_r104_wall_resource(&enemy->motion.motion.b) || half(p + 0x3ac) ||
      word(p + 0x16d4) != 0x08001000u || p[0x17c3] > 1 || p[0x17b9] != 2 || p[0x17ba] != 2 ||
      p[0x17bb] != 1 || p[0x17bc] != 2 || p[0x17bd] != 2 || !isfinite(number(p + 0x1740)) ||
      number(p + 0x1740) > 0 || !isfinite(number(p + 0x1734)) || number(p + 0x1734) > 0)
    return 0;
  const unsigned state = word(p + 0x2f4), hp = half(p + 0x54a),
                 raw = word(enemy->hitareas.units[0].bytes + 0x4c);
  if (!hp || hp > half(p + 0x548))
    return 0;
  if (state == 0x10000u) {
    if (word(p + 0x16d0) != 0x24200402u || hp <= raw)
      return 0;
  } else if ((state != 1u && state != 0x101u) || word(p + 0x16d0) != 0x24200002u ||
             word(p + 0x17ac) > half(p + 0x548) || word(p + 0x17ac) != hp + raw || word(p + 0x17b4) != raw)
    return 0;
  if (debit_ready && word(p + 0x17ac) != hp)
    return 0;
  return r104_issued_idle(&enemy->motion.motion, p);
}

/* The close draw in the dep250 attack table publishes one of these two selectors
 * before either 21A538 or 21FD50 binds a new motion. Both the guard
 * and light recoil can still receive a hit on the outgoing sample. */
static int r104_pending_melee(uint32_t state)
{
  return state == 0x1500u || state == 0x1600u;
}

static int r104_light_square_action(uint32_t state)
{
  /* 24CEC8 recovery can already have selected evade, short attack
   * or follow-up before that action binds its own clip. */
  return state == 0x10001u || state == 0x01000a00u || r104_pending_melee(state);
}

/* 24C658 selects the light front recoil with one draw. 24CEC8 can
 * choose an attack at 262AA8 while the last recoil sample still owns
 * the model. Only the following Move replaces that C1. */
static int r104_light_square_sample(const gh_actor_motion *m, const uint8_t *p, int debit_ready)
{
  const unsigned state = word(p + 0x2f4), seq = half(p + 0x3ac), mirror = 2u * p[0x17c3];
  if ((!r104_light_square_action(state) && state != 2) || !r104_recoil_mode(p) ||
      !gh_actor_motion_r104_wall_call(m, 2))
    return 0;
  const unsigned hp = half(p + 0x54a), saved = word(p + 0x17ac), power = word(p + 0x17b4);
  if ((power != 3 && power != 4 && power != 6) ||
      (hp && (saved > half(p + 0x548) || saved != (debit_ready ? hp : hp + power))))
    return 0;
  return (m->motion.frames == 21 && (arena_motion_sample_pair(m, p, 0x9b0, 0x9b4, 2, mirror, 0, 0) ||
                                     arena_motion_sample_pair(m, p, 0x9b8, 0x9bc, 2, mirror, 0, 0))) ||
         (m->motion.frames == 24 && (seq == 0 || seq == 0x10) &&
          arena_motion_sample_pair(m, p, 0x9c0, 0x9c4, 2, mirror, 1, seq));
}

/* 20A53C..20A578 doubles the incoming Give when the issued attack
 * publishes SEQ100. 19BC's15..91 interval and19D0's own authored
 * critical windows share the original debit/result path. The outgoing
 * Give can clear status400 or set behavior100000 without replacing C1. */
/* Original20A574 doubles Give, then20A578..588 clears800000.
 * That same issued20 C1 survives the debit and20BDDC's0101 selection.
 * The pre-clear24A receipt must not become a cached superarmor return. */
static int r104_braced20_critical_sample(const gh_enemy_actor *enemy, const uint8_t *p)
{
  if (!enemy || !p || !r104_combo_give(enemy) ||
      (word(p + 0x16d0) != 0x24a00002u && word(p + 0x16d0) != 0x24200002u) ||
      (word(p + 0x16d4) & ~0x400u) != 0x08001000u || half(p + 0x3ac) != 0x900 || p[0x17b9] != 2 ||
      p[0x17ba] != 2 || p[0x17bb] != 1 || p[0x17bc] != 2 || p[0x17bd] != 2 ||
      !isfinite(number(p + 0x1740)) || number(p + 0x1740) > 0 || !isfinite(number(p + 0x1734)) ||
      number(p + 0x1734) > 0)
    return 0;
  const unsigned state = word(p + 0x2f4), hp = half(p + 0x54a),
                 paid = 2u * word(enemy->hitareas.units[0].bytes + 0x4c);
  if (!hp || hp > half(p + 0x548))
    return 0;
  if (state == 0x101u) {
    if (word(p + 0x16d0) != 0x24200002u || word(p + 0x17ac) > half(p + 0x548) ||
        word(p + 0x17ac) != hp + paid || word(p + 0x17b4) != paid)
      return 0;
  } else if (state != 0x01012000u || hp <= paid)
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  if (!gh_actor_motion_r104_wall_call(m, 10) || m->b.resource_bytes < 0x19a0 || m->motion.frames != 79)
    return 0;
  return arena_motion_sample_pair(m, p, 0x1990, 0x1994, 10, 2u * p[0x17c3], 5, 0x900) ||
         arena_motion_sample_pair(m, p, 0x1990, 0x1998, 10, 2u * p[0x17c3], 5, 0x900) ||
         arena_motion_sample_pair(m, p, 0x1990, 0x199c, 10, 2u * p[0x17c3], 5, 0x900);
}

static int r104_critical_melee_combo_sample(const gh_enemy_actor *enemy, const uint8_t *p)
{
  return r104_critical_melee_sample(enemy, p, 0) && r104_combo_give(enemy);
}

static int r104_critical_melee_sample(const gh_enemy_actor *enemy, const uint8_t *p, int give19)
{
  if (!enemy || !p || enemy->entry.object.view.size < 0x1944 ||
      !gh_actor_motion_r104_wall_resource(&enemy->motion.motion.b))
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  const unsigned state = word(p + 0x2f4), seq = half(p + 0x3ac);
  if ((state != 0x11500u && state != 0x11600u && state != 0x14b00u &&
       (give19 ? state != 0x301u : (state != 0x101u && state != 2u))) ||
      (seq & ~3u) != 0x900u ||
      /* 24F638 raises bit 1000 before releasing the interrupted clip. */
      (word(p + 0x16d0) & ~(give19 && state == 0x301u ? 0x101000u : 0x100000u)) != 0x24200002u ||
      (word(p + 0x16d4) & ~0x400u) != 0x08001000u || !gh_actor_motion_r104_wall_call(m, 10) ||
      p[0x17b9] != 2 || p[0x17ba] != 2 || p[0x17bb] != 1 || p[0x17bc] != 2 || p[0x17bd] != 2 ||
      !isfinite(number(p + 0x1740)) || number(p + 0x1740) > 0 || !isfinite(number(p + 0x1734)) ||
      number(p + 0x1734) > 0 || m->b.resource_bytes < 0x19e0)
    return 0;
  if (m->motion.frames == 126 && state != 0x11500u)
    return arena_motion_sample_pair(m, p, 0x19bc, 0x19c0, 10, 2u * p[0x17c3], 8, seq) ||
           arena_motion_sample_pair(m, p, 0x19bc, 0x19c4, 10, 2u * p[0x17c3], 8, seq);
  /* 1A58/1A5C's35..41 mask100 overlaps21..41 mask800. The same
   * original20A574 debit and20BDDC/20BB9C result use this own73-frame C1. */
  if (m->motion.frames == 73 && state != 0x11500u && state != 0x11600u)
    return m->b.resource_bytes >= 0x1a60 && r104_square_track(m, p, R104_GRAB);
  /* The critical mask comes from the sampled interval of the issued
  * short-attack pair. 0924 also contains a critical interval. */
  return state != 0x11600u && state != 0x14b00u && r104_square_track(m, p, R104_MELEE);
}

/* Rank-one PL00 Give07. Damage, stun and impact use the same issued EM03 clip. */
/*20A3xx clears SEQ100 while17CA is active. The same Receive later
 * debits the undoubled Give; it must authenticate the issued SEQ900
 * without restoring the bit or treating arbitrary SEQ800 as critical. */
static int r104_suppressed_critical_sample(const gh_enemy_actor *enemy, const uint8_t *p)
{
  if (!enemy || !p || !r104_combo_give(enemy))
    return 0;
  const gh_enemy202_move *s = enemy->entry.reaction_move;
  const gh_actor_motion *m = &enemy->motion.motion;
  if (!s || s->enemy != enemy || s->stage != 2 || s->runtime.entry != &enemy->entry ||
      s->runtime.motion != m || s->runtime.hitareas != &enemy->hitareas ||
      !gh_actor_motion_r104_wall_call(m, 10) || m->b.resource_bytes < 0x19e0 ||
      (word(p + 0x16d0) & ~0x100000u) != 0x24200002u || (word(p + 0x16d4) & ~0x400u) != 0x08001000u ||
      !isfinite(number(p + 0x1740)) || number(p + 0x1740) > 0 || !isfinite(number(p + 0x1734)) ||
      number(p + 0x1734) > 0)
    return 0;
  const unsigned seq = half(p + 0x3ac), state = word(p + 0x2f4);
  const int before = !s->damage.phase && half(p + 0x17ca) && seq == 0x900;
  const int cleared =
      s->damage.phase && s->damage.cleared_amplification && half(p + 0x17ca) == 10 && seq == 0x800;
  if ((!before && !cleared) ||
      (state != 0x11600u && state != 0x11500u && state != 0x14b00u && state != 1u && state != 2u && state != 0x01006900u))
    return 0;
  const uint8_t *r = m->b.resource;
  unsigned expected;
  if (m->motion.frames == 126 && state != 0x11500u && m->motion.offset == word(r + 0x19bc) &&
      (m->sequence_offset == word(r + 0x19c0) || m->sequence_offset == word(r + 0x19c4)))
    expected = 8;
  else if (m->motion.frames == 62 && state != 0x11600u && m->motion.offset == word(r + 0x19d0) &&
           (m->sequence_offset == word(r + 0x19d4) || m->sequence_offset == word(r + 0x19dc)))
    expected = 5;
  else if(m->motion.frames==73&&state!=0x11600u&&state!=0x11500u&&m->b.resource_bytes>=0x1a60&&
          m->motion.offset==word(r+0x1a58)&&m->sequence_offset==word(r+0x1a5c))
    expected=4;
  else
    return 0;
  uint16_t count, flags;
  float next;
  const uint8_t *interval = gh_twin_sample_intervals(m, p, 1, &count, &flags);
  return interval && count == expected && flags == seq && isfinite(m->sequence_time) &&
         m->sequence_time >= 0 && m->sequence_time < m->motion.frames && isfinite(m->sequence_window) &&
         m->sequence_window >= 0 && m->sequence_window <= m->motion.frames &&
         gh_actor_sequence_interval_mask(interval, count, m->sequence_time, m->sequence_window) == 0x900 &&
         gh_twin_next_cursor(m, &next) && !memcmp(p + 0x430, &next, 4);
}

static int r104_attack_square_take(const gh_enemy_actor *enemy, const uint8_t *p, int debit_ready)
{
  if (!enemy || !p || enemy->entry.object.view.size < 0x1944 ||
      !gh_actor_motion_r104_wall_resource(&enemy->motion.motion.b) || !r104_combo_give(enemy))
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  if (r104_idle_square_sample(enemy, p, debit_ready))
    return 1;
  if (r104_braced20_critical_sample(enemy, p)) {
    const unsigned hp = half(p + 0x54a), paid = 2u * word(enemy->hitareas.units[0].bytes + 0x4c);
    /* Keep only the positive-HP branch; depleted20 remains unsupported. */
    return hp > paid && hp <= half(p + 0x548) && (!debit_ready || word(p + 0x17ac) == hp);
  }
  if (r104_suppressed_critical_sample(enemy, p)) {
    const unsigned hp = half(p + 0x54a), saved = word(p + 0x17ac),
                   raw = word(enemy->hitareas.units[0].bytes + 0x4c);
    if (hp > half(p + 0x548))
      return 0;
    if (debit_ready)
      return hp && saved == hp;
    if (hp)
      return word(p + 0x2f4) == 0x11600u || word(p + 0x2f4) == 0x11500u || word(p+0x2f4)==0x14b00u;
    return word(p + 0x2f4) == 2u && saved && saved <= raw && saved <= half(p + 0x548) &&
           word(p + 0x17b4) == raw;
  }
  /* Preserve the full paid power even when the critical Give clamps
   * to zero. Before28FB88,20A524 has copied currentHP into17AC. */
  if ((half(p + 0x3ac) & 0x100u) && word(p + 0x2f4) != 0x101u &&
      r104_critical_melee_combo_sample(enemy, p)) {
    const unsigned hp = half(p + 0x54a), saved = word(p + 0x17ac);
    const unsigned paid = 2u * word(enemy->hitareas.units[0].bytes + 0x4c);
    if (hp > half(p + 0x548))
      return 0;
    if (debit_ready)
      return hp && saved == hp;
    if (hp)
      return word(p + 0x2f4) == 0x11500u || word(p + 0x2f4) == 0x11600u || word(p+0x2f4)==0x14b00u;
    return saved && saved <= paid && saved <= half(p + 0x548) && word(p + 0x17b4) == paid;
  }
  /* The issued rear evade shares ordinary selector-two Take probes.
   * Do not turn a failed sidestep certificate into a flag-only admission. */
  if (r104_rear_evade_square_sample(enemy, p)) {
    const unsigned hp = half(p + 0x54a), saved = word(p + 0x17ac),
                   raw = word(enemy->hitareas.units[0].bytes + 0x4c);
    if (!hp || hp > half(p + 0x548))
      return 0;
    if (debit_ready)
      return saved == hp;
    if (word(p + 0x2f4) == 0x01010a00u)
      return hp > raw;
    return saved <= half(p + 0x548) && saved == hp + raw && word(p + 0x17b4) == raw;
  }
  const unsigned hp = half(p + 0x54a), saved = word(p + 0x17ac);
  if (hp > half(p + 0x548) || (word(p + 0x2f4) == 2 && hp))
    return 0;
  /* 20A524 snapshots HP. 28FB88 can clamp to zero while 17B4
   * retains the full power even if the target had less HP left. */
  const unsigned power = word(enemy->hitareas.units[0].bytes + 0x4c);
  if (!hp && (!saved || saved > power || saved > half(p + 0x548) || word(p + 0x17b4) != power))
    return 0;
  if (m->blend_frames == 2) {
    if (!r104_attack_window(m, p))
      return 0;
    /* 24DD3C front recoil can take the next equipped Give07 before
     * returning to neutral. Keep the outgoing sample through 20BB9C. */
    if (r104_front_take_sample(enemy, p, hp ? 0 : 2u))
      return !hp || r104_front_take_ledger(p, debit_ready);
    return r104_light_square_sample(m, p, debit_ready);
  }
  return r104_issued_attack_sample(enemy, p);
}

/* 235D04 latches attempted reach at +5FC and clears status 400 on
 * a miss.  The timed 800000 brace expires independently.  A zero
 * interval occurs on both sides of reach.  Keep the issued pair, not
 * the current rank or a guessed frame boundary, through 20BB9C. */
static int unpaired_grab_sample(const gh_actor_motion *m, const uint8_t *p)
{
  const uint32_t attempted = word(p + 0x5fc);
  const unsigned seq = half(p + 0x3ac);
  if (p[0x53c] || attempted > 1 || (word(p + 0x16d0) & ~0x800000u) != 0x24200002u ||
      word(p + 0x16d4) != (attempted ? 0x08001000u : 0x08001400u) || (seq & ~(0x800u | 0x10u)) ||
      (attempted && ((word(p + 0x16d0) & 0x800000u) || (seq & 0x800u))))
    return 0;
  return m->motion.frames == 73 && gh_actor_motion_r104_wall_call(m, 10) &&
         r104_square_track(m, p, R104_GRAB);
}

/* Validate the interrupted Move independently of the player's Give.
 * 232500 keeps the preceding call, whereas 226450 releases it. */
static int r104_issued_attack_sample(const gh_enemy_actor *enemy, const uint8_t *p)
{
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint32_t state = word(p + 0x2f4), behavior = word(p + 0x16d0), status = word(p + 0x16d4);
  const unsigned seq = half(p + 0x3ac);
  if (!r104_attack_window(m, p))
    return 0;
  /* Keep the 19BC chain sample until a new move replaces it. */
  if (state == 0x11600u || (state == 2 && m->motion.frames == 126))
    return r104_unamplified_chain(enemy, p);
  /* The 2261C8 windup keeps its own sequence during a braced Take.
   * 20BB9C can replace the action with death before the final debit check. */
  if (state == 0x01012000u || (state == 2 && m->motion.frames == 79))
    return behavior == 0x24a00002u && status == 0x08001400u && m->motion.frames == 79 &&
           gh_actor_motion_r104_wall_call(m, 10) && (seq == 0 || seq == 0x800) &&
           arena_motion_sample_pair(m, p, 0x1990, 0x1994, 10, 2u * p[0x17c3], 5, seq);
  /* 226450 selects19B4/19B8.2264F0/4F4 calls2A8578 with rawt1=0,
   * releasing the prior C1. Its25..26 Give can remove superarmor and
   *2266A8..D4 clears status400, while the same61-frame clip remains.
   *232500/19E8 below is a separate no-release wide-sweep invocation. */
  if (state == 0x12100u || (state == 2 && m->original_call.release_previous && m->motion.frames == 61))
    /* The original25..26 Give1 interval can hit PL00 first.260B30
     * leaves behavior100000 alongside the live800000 brace, while
     *2266A8..D4 clears status400 as soon as that actual interval is sampled.
     * The incoming published Take remains independently authenticated. */
    return ((((behavior == 0x24a00002u && status == 0x08001400u) ||
              (behavior == 0x24200002u && status == 0x08001000u)) &&
             (seq == 0 || seq == 0x10)) ||
            (behavior == 0x24b00002u && status == 0x08001000u && seq == 1)) &&
           m->motion.frames == 61 && gh_actor_motion_r104_wall_call(m, 10) &&
           arena_motion_sample_pair(m, p, 0x19b4, 0x19b8, 10, 2u * p[0x17c3], 2, seq);
  if (state == 0x14500u || (state == 2 && !m->original_call.release_previous))
    return ((behavior == 0x24a00002u && !seq) || (behavior == 0x24b00002u && seq == 1)) &&
           status == 0x08001400u && m->motion.frames == 43 &&
           registered_reaction_call(&enemy->entry, m, 2u, 0) &&
           arena_motion_sample_pair(m, p, 0x19e8, 0x19ec, 10, 2u * p[0x17c3], 1, seq);
  if (!gh_actor_motion_r104_wall_call(m, 10))
    return 0;
  /* 20BB9C changes the action, not the outgoing C1. Identify the
   * interrupted pair for 208DC0 and 271CF8 until 25E908 rebinds it. */
  uint32_t action = state;
  if (state == 2) {
    if (m->b.resource_bytes < 0x1a60)
      return 0;
    if (gh_actor_motion_r104_wall_row(m, 0x19c8))
      action = 0x12300;
    else if (gh_actor_motion_r104_wall_row(m, 0x1a58))
      action = 0x14b00;
    else if (status == 0x08001400u && behavior == 0x24200002u)
      action = 0x11500;
    else
      action = 0x16c00; /* R104_WAIT still requires its own pair below. */
  }
  enum r104_track track;
  switch (action) {
  case 0x11500:
    if ((seq && seq != 0x800) || behavior != 0x24200002u || status != 0x08001400u)
      return 0;
    track = R104_MELEE;
    break;
  case 0x12300: /* 2269F0, first ranged variant */
    if (seq || m->motion.frames != 114)
      return 0;
    track = R104_RANGED;
    break;
  case 0x16b00:
  case 0x16c00: /* 23CDB0 selects the same three pairs as 23BF50. */
    if (seq || (behavior & 0x800400u) != 0x400u || (status & 0x100400u))
      return 0;
    track = R104_WAIT;
    break;
  case 0x14b00:
    return unpaired_grab_sample(m, p);
  default:
    return 0;
  }
  return r104_square_track(m, p, track);
}

static int r104_square_death_result(const gh_enemy_actor *enemy, const uint8_t *p)
{
  return word(p + 0x2f4) == 2 &&
         (r104_attack_square_take(enemy, p, 0) || r104_short_square_take(enemy, p, 1));
}

/* 23AFD8 sets behavior bit 2000 on the 1A18 guard. A second
 * frontal hit is tested against the remaining 173C timer. */
static int r104_guard_contact(const gh_enemy_actor *enemy, const uint8_t *p, uint16_t effect, int refunded)
{
  if (!enemy || !p || enemy->entry.object.view.size < 0x1944)
    return 0;
  const uint32_t state = word(p + 0x2f4);
  if (refunded) {
    if ((state != 0x01006900u && !(state == 0x6f00 && number(p + 0x173c) <= 0)) || !half(p + 0x54a) ||
        half(p + 0x54a) > half(p + 0x548) || word(p + 0x17ac) != half(p + 0x54a))
      return 0;
  } else if ((state & ~0x01000000u) != 0x16900u &&
             !((effect == 7 || effect == 0x19) && r104_pending_melee(state) && number(p + 0x173c) <= 0)) {
    return 0;
  }
  if (word(p + 0x16d0) != 0x24202402u || word(p + 0x16d4) != 0x08001000u ||
      /* The clip can outlast its countdown. 20B140 distinguishes a
       * guard restart from the expired 20B1E8 handoff to 6F. */
      !isfinite(number(p + 0x173c)) || p[0x17b9] != 2 || p[0x17ba] != 2 || p[0x17bb] != 1 ||
      p[0x17bc] != 2 || p[0x17bd] != 2)
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  if (!gh_actor_motion_r104_wall_call(m, 3) || m->motion.frames != 31 ||
      !arena_motion_sample_pair(m, p, 0x1a18, 0x1a1c, 3, 2u * p[0x17c3], 0, 0))
    return 0;
  if (effect == 7)
    return r104_combo_give(enemy);
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  const gh_title_player_view *source = NULL;
  if (effect == 0x19)
    return !gh_hitarea_object_last_hit_actor(body, &source) && r104_skill37_packet(enemy, source);
  return effect == 0x12 && !gh_hitarea_object_last_hit_actor(body, &source) && source &&
         registered_player_take(enemy, body, source, 0x203) && word(body->bytes + 0x44) == 0x12000au &&
         word(body->bytes + 0x4c) == 12 && word(source->bytes + 0x5e8) == 29 &&
         word(source->bytes + 0x2f4) == 0x10b00u;
}

/* The ranged clip can cross the 20B390 brace boundary between punches.
 * A braced hit keeps the interrupted Move through 20B8A8 and 26A338. */
/* The genuine B14/B18 getup retains t1=1 (no C1 release).
 * 20AF18 ->20B390 tests live superarmor before20B52C's SEQ8 test. */
static int r104_getup_kick_sample(const gh_enemy_actor *enemy, const uint8_t *p)
{
  if (!enemy || !p || !r104_em03_damage_receiver(enemy, p) || word(p + 0x2f4) != 0x10d01u ||
      half(p + 0x54a) <= 12 || word(p + 0x16d4) != 0x08001000u || p[0x17c3] > 1)
    return 0;
  const unsigned seq = half(p + 0x3ac), behavior = word(p + 0x16d0);
  if (!((seq == 0x208 && behavior == 0x24a00002u) || (!seq && behavior == 0x24200002u)))
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  /*257948 also selects the original B04/B08 getup. Its89-frame
   *SEQ keeps208 on0..37, then10 on65..89. Both calls retain C1;
   *the existing live brace branch still precedes the grounded test. */
  return gh_actor_motion_r104_wall_resource(&m->b) && registered_reaction_call(&enemy->entry, m, 2u, 0) &&
         ((m->motion.frames == 79 &&
           arena_motion_sample_pair(m, p, 0xb14, 0xb18, 10, 2u * p[0x17c3], 2, seq)) ||
          (m->motion.frames == 89 &&
           arena_motion_sample_pair(m, p, 0xb04, 0xb08, 10, 2u * p[0x17c3], 2, seq)));
}

static int r104_attack_braced(const uint8_t *p)
{
  const uint32_t state = word(p + 0x2f4);
  return (state == 0x01012000u || state == 0x12300u || state == 0x14b00u || state == 0x14500u) && (word(p + 0x16d0) & 0x800000u);
}

static int r104_player_punch(const gh_enemy_actor *enemy, const uint8_t *actor, uint16_t effect)
{
  if (effect != 7 || !gh_enemy203_is_r104_entry(&enemy->entry.request, enemy->entry.b.work->room) ||
      half(actor + 0x2fe) != 0x203 || word(actor + 0x564) != 0x250)
    return 0;
  const uint16_t state = half(actor + 0x2f4);
  const unsigned phase = actor[0x2f6], variant = actor[0x2f7];
  const uint16_t flags = half(actor + 0x3ac);
  const int amplified = (flags & 0x100u) != 0;
  if (state != 2 && r104_attack_square_take(enemy, actor, 0))
    return 1;
  /* A failed issued-clip certificate must not fall through to the older
     * flag-only compatibility cases for the same native invocation. Keep
     * standalone component seams (no EntryEm/resource/C1) independent. */
  const gh_actor_motion *m = &enemy->motion.motion;
  const int native = enemy->entry.published || enemy->entry.resource.bytes ||
                     enemy->entry.initialize.model.model.enemy_entry || m->bound ||
                     m->original_call.complete;
  if (native && ((state == 0x1500 && phase == 1 && (flags == 0 || flags == 0x800)) || state == 0x2100 ||
                 state == 0x4500))
    return 0;
  /* These legacy branches describe only the opening Give07. In
     * particular, rejected combo skills/powers/programs cannot reuse them. */
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  const gh_title_player_view *source = NULL;
  if (!body->bytes || body->size < 0x64 || half(body->bytes + 0x46) != 7 ||
      half(body->bytes + 0x44) != 100 || word(body->bytes + 0x4c) != 3 ||
      gh_hitarea_object_last_hit_actor(body, &source) || !source || !source->bytes ||
      source->size < 0x5ec || word(source->bytes + 0x5e8))
    return 0;
  if (state == 0x0800)
    return r104_turn_is_exposed(actor);
  return r104_recoil_square_take(enemy, actor, 0) ||
         (!variant &&
          ((state == 0x1a00 && (phase == 3 || phase == 5)) ||
           (state == 0x6b00 && phase == 1 && r104_short_square_take(enemy, actor, !half(actor + 0x54a))) ||
           (state == 0x1500 && phase == 1 &&
            (amplified || flags == 0x800 || r104_ordinary_punch_probes(enemy, actor) ||
             r104_short_square_take(enemy, actor, !half(actor + 0x54a)))) ||
           (state == 0x1600 && phase == 1 && (amplified || r104_unamplified_chain(enemy, actor))) ||
           r104_brace_is_exposed(actor) || r104_square_brace_is_exposed(actor)));
}

/* 20BB9C has replaced only the state; the real amplified attack C1
 * and the retained Take ledger still own stun and271CF8. */
static int r104_critical_square_result(const gh_enemy_actor *enemy, const uint8_t *p, unsigned state)
{
  const gh_actor_motion *m = &enemy->motion.motion;
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  const gh_title_player_view *source = NULL;
  return gh_actor_motion_r104_wall_resource(&m->b) && word(p + 0x2f4) == state && !half(p + 0x54a) &&
         word(p + 0x17ac) > 0 && word(p + 0x17ac) <= 6 && word(p + 0x17b4) == 6 && p[0x17c3] <= 1 &&
         !gh_hitarea_object_last_hit_actor(body, &source) && source &&
         registered_player_take(enemy, body, source, 0x203) && half(body->bytes + 0x46) == 7 &&
         half(body->bytes + 0x44) == 0x64 && word(body->bytes + 0x4c) == 3 &&
         word(body->bytes + 0x60) == 3 && word(source->bytes + 0x2f4) == 0x10b00 &&
         !word(source->bytes + 0x5e8) && owned_reaction_invocation(enemy) &&
         arena_motion_sample_pair(m, p, 0x19bc, 0x19c4, 10, 2u * p[0x17c3], 8, 0x900);
}
