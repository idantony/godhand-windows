#include "game_actor_motion_r301_armed47.h"

/* Original 443FD0 mirror dispatch precedes 443FF0. Input authentication
 * belongs to the producer. Once accepted, actors share the same physical
 * shapes, independent of their room, motion row, weapon and AI caller.
 * For boxes, local Y is a multiplier of 1/scale. For a scalar, the
 * original offset is absolute and the radius belongs to the selected node. */
typedef enum { GIVE_FORWARD, GIVE_ZERO, GIVE_SWING_15, GIVE_SWING_30 } give_direction;
typedef struct {
  float local[3], size[3];
  give_direction direction;
  unsigned part;
} attack_box;

static const attack_box *attack_box_for(unsigned profile)
{
  static const attack_box boxes[] = {[0x00] = {{0, 1, .75f}, {.7f, 1, 1}, GIVE_FORWARD, 0},
                                     [0x01] = {{0, 0, 0}, {1, .5f, 1}, GIVE_ZERO, 0}, /* retain 688 base */
                                     [0x02] = {{0, .7f, .75f}, {.7f, 1, 1}, GIVE_FORWARD, 0},
                                     [0x03] = {{0, 0, .75f}, {.5f, 1, 1}, GIVE_FORWARD, 0},
                                     [0x04] = {{0, 1, 0}, {1.5f, 1, 1.5f}, GIVE_FORWARD, 0xe},
                                     [0x05] = {{0, 1, 0}, {1.5f, 1, 1.5f}, GIVE_FORWARD, 8},
                                     [0x06] = {{0, 0, 0}, {1.5f, 1, 1.5f}, GIVE_FORWARD, 0x18},
                                     [0x07] = {{0, 0, 0}, {1.5f, 1, 1.5f}, GIVE_FORWARD, 0x14},
                                     [0x08] = {{0, 1, 0}, {1.5f, 1, 1.5f}, GIVE_FORWARD, 0x18},
                                     [0x09] = {{0, 1, 0}, {1.5f, 1, 1.5f}, GIVE_FORWARD, 0x14},
                                     [0x0a] = {{0, 0, .75f}, {.7f, 2, 1}, GIVE_SWING_15, 0},
                                     [0x0c] = {{0, .6f, 0}, {1, .5f, 1}, GIVE_ZERO, 0},
                                     [0x0d] = {{0, 1, 2}, {.5f, 1, 2}, GIVE_FORWARD, 0},
                                     [0x12] = {{0, .5f, .75f}, {.3f, 1, 2}, GIVE_FORWARD, 0},
                                     [0x13] = {{0, 1, .75f}, {2, .3f, 2}, GIVE_FORWARD, 0},
                                     /* 2618C8 reads the zero at sp+0. 262394 writes f1 to both Y and Z. */
                                     [0x14] = {{0, 0, 1.5f}, {.5f, 2, 2}, GIVE_FORWARD, 0},
                                     [0x15] = {{0, .5f, 2}, {2.5f, .5f, 2.5f}, GIVE_FORWARD, 0},
                                     [0x16] = {{0, 1, 1.5f}, {2, 1, 2.5f}, GIVE_FORWARD, 0},
                                     [0x17] = {{0, .5f, 1.5f}, {2, 1, 2.5f}, GIVE_FORWARD, 0},
                                     [0x18] = {{0, 1, 2}, {.5f, 1, 4}, GIVE_FORWARD, 0},
                                     [0x19] = {{0, 1, 0}, {3.5f, 1, 3.5f}, GIVE_FORWARD, 0},
                                     [0x1a] = {{0, 0, 1.5f}, {.5f, 2, 2.5f}, GIVE_FORWARD, 0},
                                     [0x1e] = {{0, 0, 1.5f}, {2, 2, 3}, GIVE_FORWARD, 0},
                                     [0x1f] = {{0, 0, .9f}, {2, 2, .9f}, GIVE_FORWARD, 0},
                                     [0x20] = {{0, 0, 1.3f}, {2, 2, 1.3f}, GIVE_FORWARD, 0},
                                     [0x21] = {{0, 0, 4}, {4, 2, 4}, GIVE_FORWARD, 0},
                                     [0x23] = {{0, 1, 0}, {2, 1, 2}, GIVE_ZERO, 0},
                                     [0x25] = {{0, .8f, 0}, {1.5f, .8f, 1.5f}, GIVE_ZERO, 0},
                                     [0x26] = {{.5f, 0, 1}, {.5f, 2, 1}, GIVE_ZERO, 0},
                                     [0x27] = {{-.5f, 0, 1}, {.5f, 2, 1}, GIVE_ZERO, 0},
                                     [0x28] = {{0, 0, 1}, {1, 2, 1}, GIVE_ZERO, 0},
                                     [0x29] = {{0, 1, 0}, {2.2f, 1, 2.2f}, GIVE_ZERO, 0},
                                     [0x2a] = {{0, 0, 0}, {2.2f, 2, 2.2f}, GIVE_ZERO, 0},
                                     [0x2b] = {{0, 1, 1.5f}, {1, 1, 3}, GIVE_FORWARD, 0},
                                     [0x2c] = {{0, 1, 2.5f}, {1, 1, 4.5f}, GIVE_FORWARD, 0},
                                     [0x2d] = {{0, 0, 2.5f}, {1, 1, 4.5f}, GIVE_FORWARD, 0},
                                     [0x2e] = {{0, 1, .75f}, {3, .3f, 3}, GIVE_FORWARD, 0},
                                     [0x2f] = {{0, 0, 1}, {1.5f, 1, 2}, GIVE_FORWARD, 0},
                                     [0x30] = {{0, 1, .75f}, {1.5f, 1, 1.5f}, GIVE_FORWARD, 0},
                                     [0x31] = {{0, 0, .75f}, {1.5f, 1, 1.5f}, GIVE_FORWARD, 0},
                                     [0x32] = {{0, 0, .75f}, {1.5f, 1, 1}, GIVE_SWING_30, 0},
                                     [0x33] = {{0, 0, 2}, {1, 2, 1}, GIVE_FORWARD, 0},
                                     [0x34] = {{0, 1, 0}, {2, 2, 2}, GIVE_FORWARD, 5},
                                     [0x35] = {{0, 0, 0}, {2, 2, 2}, GIVE_FORWARD, 5},
                                     [0x36] = {{1, 0, 1}, {1, 2, 1.5f}, GIVE_FORWARD, 0},
                                     [0x37] = {{0, 0, 0}, {3, 2, 3}, GIVE_FORWARD, 0},
                                     [0x39] = {{0, 1, 2}, {4, 2, 2}, GIVE_FORWARD, 0}};
  /* Equal jump targets, not merely similar dimensions. */
  if (profile == 0xe)
    profile = 0;
  if (profile == 0x38)
    profile = 0x33;
  if (profile >= sizeof(boxes) / sizeof(*boxes) || !boxes[profile].size[0])
    return NULL;
  return &boxes[profile];
}

typedef struct {
  unsigned slot;
  float radius;
  float local[3];
} attack_scalar;

static const attack_scalar *attack_scalar_for(unsigned profile)
{
  static const attack_scalar scalars[] = {[0x0f] = {1, .7f, {0, .3f, .75f}},
                                          [0x10] = {1, 1, {0, .3f, .75f}},
                                          [0x11] = {0, .5f, {0, .3f, .75f}},
                                          [0x24] = {0, .7f, {0, .5f, -1}},
                                          /* 26265C keeps the existing 680 node and the caller's effect. */
                                          [0x1b] = {2, 2, {0}},
                                          [0x1c] = {2, 1.5f, {0}},
                                          [0x1d] = {2, 3, {0}},
                                          [0x22] = {2, 1.5f, {0}},
                                          [0x3a] = {2, 3.5f, {0}}};
  if (profile >= sizeof(scalars) / sizeof(*scalars) || !scalars[profile].radius)
    return NULL;
  return &scalars[profile];
}

/* 260BAC..260C88. The dependency is independent of the selected shape.
 * Preserve EE word wrap before conversion and truncate each half separately. */
static int32_t add_half_power(int32_t v)
{
  return (int32_t)((uint32_t)v + (uint32_t)(v / 2));
}

static int attack_metrics(const uint8_t *p, const uint8_t *work, unsigned params, float y, float *height,
                          int32_t *power)
{
  const unsigned kind = word(p + 0x564), flags = word(p + 0x16d4);
  int32_t damage = kind == 0x23b ? 0 : (int32_t)word(p + params + 4);
  if (((kind == 0x250 || kind == 0x251) && (flags & 0x10u)) ||
      ((kind == 0x256 || kind == 0x27e) && (flags & 0x04000000u)))
    damage = add_half_power(damage);
  if (word(p + 0x16ec))
    damage = add_half_power(damage);

  const float scale = number(word(p + 0x114)), rate = number(word(p + 0x76c));
  fenv_t env;
  if ((y != 0 && (!isfinite(scale) || scale == 0)) || !isfinite(rate) || !set_round(&env, FE_TOWARDZERO))
    return 0;
  volatile float reciprocal = y == 0 ? 1.0f : 1.0f / scale;
  *height = mul(reciprocal, y);
  const float scaled = mul((float)damage, rate);
  int valid = isfinite(*height) && isfinite(scaled) && scaled >= -2147483648.0f && scaled < 2147483648.0f;
  if (valid) {
    *power = (int32_t)scaled;
    if (word(work + 0x594) & 0x800u)
      *power = (int32_t)mul((float)*power, 0.8f);
  }
  return !fesetenv(&env) && valid;
}

static gh_actor_motion_status attack_direction(gh_enemy202_move *s, const uint8_t *p,
                                               give_direction direction, float out[3])
{
  if (direction == GIVE_ZERO) {
    const gh_game_math_globals *math = s->runtime.hitareas->b.math;
    if (!math->initialized)
      return stop(s, 0x1fd308, GH_ACTOR_MOTION_UNSUPPORTED);
    memcpy(out, math->zero_vector, 12);
    return GH_ACTOR_MOTION_OK;
  }
  float euler[3], rotation[16];
  memcpy(euler, p + 0x100, sizeof(euler));
  uint32_t pc = 0;
  if (direction == GIVE_SWING_15 || direction == GIVE_SWING_30) {
    uint32_t draw;
    if (gh_game_mt_next_0030f348(&s->runtime.entry->b.init->random, &draw))
      return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
    const float angle = number(direction == GIVE_SWING_30 ? 0x3f060a92 : 0x3e860a92);
    const float yaw = draw & 1u ? add(euler[1], angle) : sub(euler[1], angle);
    if (gh_id_angle_reference_001f7d48(yaw, euler + 1))
      return stop(s, 0x1f7d48, GH_ACTOR_MOTION_UNSUPPORTED);
  }
  if (gh_actor_matrix_rotation_00147728(euler, 0, rotation, GH_STATIC_BINARY32_REFERENCE, &pc))
    return stop(s, pc ? pc : 0x1fd338, GH_ACTOR_MOTION_UNSUPPORTED);
  memcpy(out, rotation + 8, 12);
  return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status apply_attack_shape(gh_enemy202_move *s, uint8_t *p, unsigned params,
                                                 unsigned profile)
{
  gh_enemy_move_actor *runtime = &s->runtime;
  if (profile >= 4 && profile <= 9 && p[0x17c3])
    profile ^= 1u;
  const attack_scalar *scalar = attack_scalar_for(profile);
  const attack_box *box = attack_box_for(profile);
  if (!scalar && !box)
    return stop(s, 0x260b30, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_hitarea_object *give = &runtime->hitareas->units[1];
  const uint8_t *node;
  gh_collision_pair_shape shapes[4];
  for (unsigned i = 0; i < 4; i++) {
    gh_title_player_view *actor;
    if (!runtime->hitareas->created[i + 1] || give[i].fallback ||
        gh_hitarea_object_actor(&give[i], &actor) || actor != &runtime->entry->object.view ||
        gh_hitarea_node_at(&give[i], 0, &node, &shapes[i]))
      return stop(s, 0x260b30, GH_ACTOR_MOTION_UNSUPPORTED);
  }
  if (word(shapes[3].record + 0xe0) != 4 || word(shapes[3].record + 0x1e0) != 0x44bb20)
    return stop(s, 0x1fd820, GH_ACTOR_MOTION_UNSUPPORTED);
  /* 26118C falls through into 2611FC on the same box. Resolve both
     * parts before changing either the shape or the actor. */
  const unsigned count = profile == 7 ? 2 : 1;
  const unsigned slot = scalar ? scalar->slot : 3;
  const give_direction direction = box ? box->direction : slot == 2 ? GIVE_ZERO : GIVE_FORWARD;
  float local[2][3], vector[3], height;
  int32_t power = 0;
  if (!attack_metrics(p, (const uint8_t *)runtime->entry->b.work, params, box ? box->local[1] : 0, &height,
                      &power))
    return stop(s, 0x260b30, GH_ACTOR_MOTION_UNSUPPORTED);
  for (unsigned i = 0; i < count; i++) {
    const attack_box *part = i ? attack_box_for(6) : box;
    memcpy(local[i], part ? part->local : scalar->local, sizeof(local[i]));
    if (part && part->part) {
      gh_actor_motion_status status = attack_node_local_00260a10(s, part->part, local[i]);
      if (status)
        return status;
    }
    if (part)
      local[i][1] = height;
  }
  /* 26125C draws after activation. 2622C4 draws before its offset.
     * Validate ordinary directions up front without consuming MT. */
  if (direction == GIVE_FORWARD || direction == GIVE_ZERO) {
    gh_actor_motion_status status = attack_direction(s, p, direction, vector);
    if (status)
      return status;
  }
  uint32_t pc = 0;
  const float base[] = {0, 1.3f, 0}, front[] = {0, 1.3f, .75f};
  if (gh_collision_pair_shape_offset_002bb258(&shapes[3], base, &pc) ||
      gh_collision_pair_shape_offset_002bb258(&shapes[0], front, &pc) ||
      gh_collision_pair_shape_offset_002bb258(&shapes[1], front, &pc))
    return stop(s, pc ? pc : 0x1fd888, GH_ACTOR_MOTION_UNSUPPORTED);
  put(p + 0x16d0, word(p + 0x16d0) | 0x100000u);
  for (unsigned i = 0; i < 4; i++) {
    put_half(give[i].bytes + 0x44, half(p + params + 16));
    put(give[i].bytes + 0x40, word(p + params + 12));
  }
  if (direction == GIVE_SWING_30) {
    gh_actor_motion_status status = attack_direction(s, p, direction, vector);
    if (status)
      return status;
  }
  gh_hitarea_object *area = &give[slot];
  for (unsigned i = 0; i < count; i++) {
    if (profile != 1 && slot != 2 && gh_collision_pair_shape_offset_002bb258(&shapes[slot], local[i], &pc))
      return stop(s, pc ? pc : 0x1fd888, GH_ACTOR_MOTION_UNSUPPORTED);
    put_half(area->bytes + 0x46, (uint16_t)word(p + params + 8));
    if (scalar && gh_hitarea_object_set_node_scalar_001fd7b0(area, (int16_t)half(p + 0x674 + 8 * slot),
                                                             bits(scalar->radius), &pc))
      return stop(s, pc ? pc : 0x1fd7b0, GH_ACTOR_MOTION_UNSUPPORTED);
    put(area->bytes + 0x4c, slot == 1 ? 0 : (uint32_t)power);
    if (gh_hitarea_object_set_active_001fd668(area, 1, &pc))
      return stop(s, pc ? pc : 0x1fd668, GH_ACTOR_MOTION_UNSUPPORTED);
    if (direction == GIVE_SWING_15) {
      gh_actor_motion_status status = attack_direction(s, p, direction, vector);
      if (status)
        return status;
    }
    memcpy(area->bytes + 0x10, vector, 12);
    if (box && gh_collision_pair_box_size_002baaa8(&shapes[3], box->size, &pc))
      return stop(s, pc ? pc : 0x1fd820, GH_ACTOR_MOTION_UNSUPPORTED);
  }
  return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_attack_area_00260b30(gh_enemy202_move *s)
{
    if(!s||!s->runtime.entry||!s->runtime.entry->object.view.bytes||
       s->runtime.entry->object.view.size<0x1898||!s->runtime.entry->b.work||
       !s->runtime.entry->b.pools||!s->runtime.entry->b.init||
       !s->runtime.hitareas||!s->runtime.motion||
       !s->runtime.hitareas->b.pairs||!s->runtime.hitareas->b.math)
        return GH_ACTOR_MOTION_ARGUMENT;
    s->frontier=0;
    uint8_t *p=s->runtime.entry->object.view.bytes;
    const unsigned hit_flags=half(p+0x3ac)&3u;
    if(!hit_flags)return GH_ACTOR_MOTION_OK;
    const unsigned params=hit_flags&2u?0x1884:0x1870;
    const unsigned profile=word(p+params);
    gh_enemy_actor *enemy=s->enemy;
    gh_enemy_move_actor *runtime=&s->runtime;
    /* 260B30 consumes the active Give. Validate its published clip
     * and the actual hand, also for a direct call outside Move. */
    const uint16_t cue=half(p+params+16);
    /* A sweep publishes identical halves. A combo must consume the
     * selected side of its actual Give, not the inactive neighbour. */
    const unsigned effect = word(p + params + 8);
    const int hand_swing =
        enemy && runtime->entry == &enemy->entry && runtime->motion == &enemy->motion.motion &&
        runtime->timers == &enemy->timers && runtime->hitareas == &enemy->hitareas &&
        ((s->pending_ai_pc == 0x21fd50 && cue < 0x140 && effect == (params == 0x1870 ? 0x3au : 0x3bu)) ||
         (s->pending_ai_pc == 0x233738 && cue >= 0x140)) &&
        gh_enemy_armed_give_model(enemy, effect, cue) == &enemy->entry.initialize.model.model;
    const unsigned em64_row=r602_em64_attack_owner(s,p,1)?gh_r602_em64_attack_row(runtime->motion):0;
    const int em64_box=em64_row&&profile==(em64_row==0x328c?0x33u:0x36u)&&
      word(p+params+4)==80&&word(p+params+8)==0x3e&&word(p+params+12)==UINT32_MAX&&!cue;
    const unsigned em64_reverse_row =
        r602_reverse44_owner(s, p, 1) ? gh_r602_em64_reverse_row(runtime->motion) : 0;
    const unsigned em64_reverse_count =
        (em64_reverse_row == 0x32c4 || em64_reverse_row == 0x32d0)
            ? 2u
            : (em64_reverse_row == 0x32f4 &&
                       runtime->motion->sequence_offset == word(runtime->motion->b.resource + 0x32fc)
                   ? 0u
                   : 1u);
    const int em64_reverse_box =
        em64_reverse_row &&
        profile == ((em64_reverse_row == 0x32c4 || em64_reverse_row == 0x32d0) ? 0x35u : 0x34u) &&
        word(p + params + 4) == 60 && word(p + params + 8) == 0x3e && word(p + params + 12) == UINT32_MAX &&
        !cue && completed_interval_sample(runtime->motion, p, em64_reverse_count);
    const int native276_give=r700_native15_give(s,p,params)||r700_native16_give(s,p,params);
    /* OM368's combination shares CORE111, but its sweep has its own
     * 498 motion. Neither is an OM361 attachment. */
    const int cannon_combo = enemy && s->pending_ai_pc == 0x21fd50 && cue == 0x111 &&
                             (profile == 0x12 || profile == 0x13) &&
                             gh_enemy_timers_weapon_kind(&enemy->timers) == 0x368 &&
                             registered_em02_equipped_owner(s, p) && equipped_resource_matches(s);
    const int r702_weapon_swing =
        s->pending_ai_pc == 0x21fd50 && s->substate67_stage == 186 && r702_armed_owner(s, p) &&
        half(p + 0x2f4) == 0x1600 && !p[0x2f7] && (p[0x2f6] == 3 || p[0x2f6] == 5 || p[0x2f6] == 7) &&
        cue == 0x111 && !word(p + params + 12) &&
        ((profile == 0x13 && word(p + params + 4) == 20 && word(p + params + 8) == 0x3a) ||
         (profile == 0x12 && word(p + params + 4) == 40 && word(p + params + 8) == 0x3b)) &&
        completed_registered_motion_call(s, 0, p[0x2f6] == 3 ? 5 : 2, 2u * p[0x17c3]) &&
        gh_r702_native_parameters(&runtime->motion->b, runtime->motion->motion.offset,
                                  runtime->motion->sequence_offset, 0, p[0x2f6] == 3 ? 5 : 2,
                                  2u * p[0x17c3]);
    const int r702_weapon_sweep =
        s->pending_ai_pc == 0x233738 && s->substate67_stage == 186 && r702_armed_owner(s, p) &&
        word(p + 0x2f4) == 0x14700u && profile == 0x12 && cue == 0x140 && !word(p + params + 12) &&
        completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
        ((bound_recovery_row(s, 0x474) && word(p + params + 4) == 60 && word(p + params + 8) == 0x3b) ||
         (bound_recovery_row(s, 0x4a4) && word(p + params + 4) == 40 && word(p + params + 8) == 0x3a));
    const int r804_side_weapon=s->pending_ai_pc==0x2349f8&&s->substate67_stage==219&&
      word(p+0x2f4)==0x14a00u&&gh_r804_side4a_pair(runtime->motion)&&profile==0x12&&
      word(p+params+4)==40&&word(p+params+8)==0x3a&&!word(p+params+12)&&cue==0x112;
    /* The same443FF0[12/13] box leaves consume R204's real3B7
     *20/40 combination or60/40 exchange. Keep both parameter slots exact. */
    const int r204_armed_owner = enemy && runtime->entry == &enemy->entry &&
                                 runtime->motion == &enemy->motion.motion && s->substate67_stage == 186 &&
                                 (gh_r204_3b7_armed_bound(runtime->motion)||
                                  gh_r607_3b7_row(runtime->motion)) && !word(p + params + 12);
    const int r204_combination = r204_armed_owner && s->pending_ai_pc == 0x21fd50 &&
                                 half(p + 0x2f4) == 0x1600 &&
                                 (p[0x2f6] == 3 || p[0x2f6] == 5 || p[0x2f6] == 7) && cue == 0x11d &&
                                 ((params == 0x1870 && profile == 0x13 && word(p + params + 4) == 20 &&
                                   word(p + params + 8) == 0x3a) ||
                                  (params == 0x1884 && profile == 0x12 && word(p + params + 4) == 40 &&
                                   word(p + params + 8) == 0x3b));
    const int r204_exchange =
        r204_armed_owner && s->pending_ai_pc == 0x233738 && half(p + 0x2f4) == 0x4700 && p[0x2f6] == 1 &&
        profile == 0x12 && cue == 0x142 &&
        ((bound_recovery_row(s, 0x474) && word(p + params + 4) == 60 && word(p + params + 8) == 0x3b) ||
         (bound_recovery_row(s, 0x4a4) && word(p + params + 4) == 40 && word(p + params + 8) == 0x3a));
    /*233830's real368 sweep uses443FF0[13]->261824: the same
     *688 box path, offset(0,1/scale,.75),size(2,.3,2). */
    const int r301_368_sweep =
        enemy && s->pending_ai_pc == 0x233738 && s->substate67_stage == 186 &&
        runtime->entry == &enemy->entry && runtime->motion == &enemy->motion.motion &&
        runtime->timers == &enemy->timers && gh_r301_armed47_bound(runtime->motion) &&
        word(p + 0x2f4) == 0x14700u && !p[0x17c3] && profile == 0x13 && cue == 0x111 &&
        word(p + params + 4) == 60 && word(p + params + 8) == 0x3b && !word(p + params + 12) &&
        !memcmp(p + 0x1870, p + 0x1884, 18) && completed_interval_sample(runtime->motion, p, 4);
    const int weapon_swing = r301_368_sweep || cannon_combo || hand_swing ||
                             r702_weapon_swing || r702_weapon_sweep ||
                             r804_side_weapon || r204_combination || r204_exchange;
    const int opening_em0a=runtime->entry->b.work->room==0x100&&word(p+0x564)==0x20a&&
        !half(p+0x640)&&p[0x1650]==3;
    const int em0a_long_kick=(opening_em0a||r102_gate_em0a(runtime->entry->b.work,p)||
        r103_arena_em0a(runtime->entry)||(profile==12&&!cue&&registered_md2_long_kick(s,p)))&&
        p[0x2f5]==0x15&&word(p+params+4)==15&&word(p+params+8)==0x37;
    const int boss_long_kick=s->pending_ai_pc==0x22fae0&&r103_arena_boss(runtime->entry)&&
        p[0x2f5]==0x17&&p[0x2f7]<=1&&word(p+params+4)==20&&word(p+params+8)==0x3e&&!cue;
    const int long_kick=profile==12&&!p[0x2f4]&&p[0x2f6]==1&&
        word(p+params+12)==UINT32_MAX&&(em0a_long_kick||boss_long_kick);
    const int arena_slide=profile==10&&s->pending_ai_pc==0x2236e8&&
        (r103_arena_em0a(runtime->entry)||em0a_slide_motion_owner(s,p))&&word(p+params+4)==40&&word(p+params+8)==0x41&&
        !word(p+params+12)&&half(p+params+16)==0xf5;
    const int charge=profile==10&&s->pending_ai_pc==0x224090&&
        charge_owner_00224090(runtime->entry,p)&&
        word(p+params+4)==40&&word(p+params+8)==0x42&&
        !word(p+params+12)&&cue==0xf5;
    const int em56_paired_charge =
        profile == 10 && s->pending_ai_pc == 0x22fae0 && gh_r406_ranged_binding(&runtime->motion->b) &&
        registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) && p[0x2f5] == 0x17 &&
        p[0x2f6] == 1 && word(p + params + 4) == 60 && word(p + params + 8) == 0x3e &&
        word(p + params + 12) == UINT32_MAX && !cue && bound_recovery_row(s, 0x2670) &&
        completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]);
    const int em79_pair = s->pending_ai_pc == 0x22fae0 && gh_r804_entry_binding(&runtime->motion->b) &&
                          registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) &&
                          word(p + 0x2f4) == 0x11700u &&
                          completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
                          !word(p + params + 12) && cue == 0xf5 && word(p + params + 4) == 40;
    const int em79_charge =
        em79_pair && profile == 10 &&
        ((bound_attack_pair(s, (const uint16_t[]){0x203c}, 1) && word(p + params + 8) == 0x43) ||
         (bound_attack_pair(s, (const uint16_t[]){0x2048}, 1) && word(p + params + 8) == 0x3e));
    /*The same strict row/descriptor/interval proof as15, with17's
     *own authored40/60 combinations and both issued SEQ alternatives. */
    const int native276_pair=r700_native17_give(s,p,params);
    const int em60_charge = profile == 50 && s->pending_ai_pc == 0x224090 &&
                            gh_em60_charge1a_bound(runtime->motion) && half(p + 0x2f4) == 0x1a00 &&
                            !p[0x2f7] && word(p + params + 4) == 60 && word(p + params + 8) == 0x43 &&
                            !word(p + params + 12) && cue == 0xf5;
    /*2261C8's40/0A/3E/0/F5 is the original26125C box. The
     * issued candidate survives changes in the player's Heat category. */
    int r104_20 = 0;
    if (enemy && profile == 10 && s->pending_ai_pc == 0x2261c8 && runtime->entry == &enemy->entry &&
        runtime->motion == &enemy->motion.motion && runtime->hitareas == &enemy->hitareas &&
        runtime->timers == &enemy->timers && word(p + 0x2f4) == 0x01012000u && positive_hp(p) &&
        p[0x17c3] <= 1 && gh_actor_motion_r104_wall_resource(&runtime->motion->b) &&
        registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) &&
        completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
        runtime->motion->motion.frames == 79 && completed_interval_sample(runtime->motion, p, 5) &&
        !word(p + 0x6ec) && !gh_enemy_timers_weapon_kind(&enemy->timers) &&
        !memcmp(p + 0x1870, p + 0x1884, 18) && word(p + 0x1870) == 10 && word(p + 0x1874) == 40 &&
        word(p + 0x1878) == 0x3e && !word(p + 0x187c) && half(p + 0x1880) == 0xf5) {
      const gh_actor_motion *m = runtime->motion;
      const gh_object_view *r = &runtime->entry->resource;
      if (r->file_extent >= 0x19a0 && m->motion.offset == word(r->bytes + 0x1990) &&
          m->motion.offset == 0x2cef40 && m->sequence_offset <= m->b.resource_bytes &&
          m->b.resource_bytes - m->sequence_offset >= 0x20) {
        const unsigned last = m->sequence_offset == word(r->bytes + 0x199c);
        const uint8_t *h = m->b.resource + m->sequence_offset;
        r104_20 = (m->sequence_offset == word(r->bytes + 0x1994) ||
                   m->sequence_offset == word(r->bytes + 0x1998) || last) &&
                  !memcmp(h, "SEQ\0", 4) && word(h + 8) == (last ? 0x30020u : 0x10020u) &&
                  half(h + 0xc) == (last ? 0x38u : 0x28u) && half(h + 0xe) == 6 &&
                  half(h + 0x10) == (last ? 0x80u : 0x70u) && half(h + 0x12) == 5 &&
                  half(h + 0x14) == (last ? 0xa8u : 0x98u) && half(h + 0x16) == 1 &&
                  word(h + 0x18) == 0x01010101u && word(h + 0x1c) == 0xefefef01u;
      }
    }
    const int randomized_charge =
        r104_20 || ((native276_pair||native276_give) && profile == 10) || em60_charge || arena_slide || charge || em56_paired_charge || em79_charge;
    if(randomized_charge&&!enemy)return GH_ACTOR_MOTION_ARGUMENT;
    const int em60_melee = em08_em60_attack_owner(s, p, 0) == 0x260 && p[0x2f6] == 1 &&
                           gh_em08_em60_melee_row(&runtime->motion->b, runtime->motion->motion.offset,
                                                  runtime->motion->sequence_offset) &&
                           word(p + params + 4) == 70 && word(p + params + 12) == 1 && cue == 40;
    const int em60_heavy=em60_heavy22_owner(s,p,1)&&
     ((params==0x1870&&profile==0x1f)||(params==0x1884&&profile==0x20))&&
     word(p+params+4)==70&&word(p+params+8)==0x3e&&word(p+params+12)==UINT32_MAX&&!cue;
    const int em60_box = em60_melee && (profile == 0x30 || profile == 0x31) &&
                         (word(p + params + 8) == 0x37 || word(p + params + 8) == 0x3e);
    const int em60_wide = em60_melee && profile == 0x1b && word(p + params + 8) == 0x45;
    const int r104_wide =
        em60_wide ||
        (em79_pair && profile == 0x1b && word(p + params + 8) == 0x3e &&
         bound_attack_pair(s, (const uint16_t[]){0x2054}, 1)) ||
        (profile == 0x1b && s->pending_ai_pc == 0x232500 &&
         gh_enemy203_is_r104_entry(&runtime->entry->request, runtime->entry->b.work->room) &&
         word(p + params + 4) == 50 && word(p + params + 8) == 0x45 &&
         word(p + params + 12) == UINT32_MAX && !cue);
    const int wide_kick = profile == 0x29 && s->pending_ai_pc == 0x232500 &&
                          (registered_em0a_wide_owner(runtime, p) || r702_md2_wide_owner(s, p) ||
                           r102_gate_em0a(runtime->entry->b.work, p) || r103_arena_em0a(runtime->entry)) &&
                          word(p + params + 4) == 20 && word(p + params + 8) == 0x42 &&
                          !word(p + params + 12) && half(p + params + 16) == 0xf6;
    const int boss_attack=s->pending_ai_pc==0x21a538&&r103_arena_boss(runtime->entry);
    /*443FF0[3]->26112C's profile3 box is shared by2289B8's real second clip.
     * Require the issued directory pair and both original Give descriptors. */
    int escort_combo_box = profile == 3 && s->pending_ai_pc == 0x2289b8 && (half(p + 0x2f4) == 0x2b00) &&
                           p[0x2f6] == 3 && !p[0x2f7] && escort_combo_clip(s, p, 1) &&
                           word(p + params + 4) == 20 && word(p + params + 8) == 0x37 &&
                           word(p + params + 12) == UINT32_MAX && !cue;
    const int em08_rush_box =
        profile == 3 && s->pending_ai_pc == 0x2284c8 && s->substate67_stage == 186 &&
        s->substate67_phase == 3 && r203_em08_shared_owner(s, p) && half(p + 0x2f4) == 0x2a00 &&
        p[0x2f6] >= 3 && p[0x2f6] <= 4 && !p[0x2f7] && completed_registered_motion_call(s, 0, 3, 0) &&
        bound_attack_pair(s, (const uint16_t[]){0x1e8c}, 1) && word(p + params + 4) == 20 &&
        word(p + params + 8) == 0x37 && word(p + params + 12) == UINT32_MAX && !cue;
    const int em56_counter_box = profile == 3 && s->pending_ai_pc == 0x23e6b0 &&
                                 s->substate67_stage == 116 && gh_em56_counter70_clip(runtime->motion) &&
                                 word(p + params + 4) == 20 && word(p + params + 8) == 0x44 &&
                                 word(p + params + 12) == UINT32_MAX && !cue;
    const int escort29 = em56_counter_box || (native276_pair && profile == 3) || escort_combo_box ||
                         em08_rush_box ||
                         (profile == 3 && s->pending_ai_pc == 0x2282b8 && escort29_pair(s, p));
    const int shield_combo_box =
        profile == 0x14 && s->pending_ai_pc == 0x21fd50 && r203_held_shield(s, p) &&
        gh_r203_shield_combo_pair(runtime->motion) == 0x117c && word(p + 0x2f4) == 0x00011600u &&
        word(p + params + 4) == (params == 0x1870 ? 10u : 20u) &&
        word(p + params + 8) == (params == 0x1870 ? 0x3du : 0x3eu) && !word(p + params + 12) && cue == 0xf5;
    const int shield48=r203_shield48_give(s,p,params,profile);
    const int shield_box=shield_combo_box||(shield48&&profile==0x14),shield_wide=shield48&&profile==0x15;
    const int em14_special=profile==0x11&&boss_attack&&word(p+0x564)==0x214&&
        word(p+params+4)==20&&word(p+params+8)==0x4e&&word(p+params+12)==UINT32_MAX&&!cue;
    const int formation_capture=profile==0xf&&s->pending_ai_pc==0x223470&&
        (registered_em02_capture(s,p,1)||(word(p+0x564)==0x202&&
          (r100_at2_formation(runtime->entry->b.work,p)||r100_at2_enemy(runtime->entry->b.work,p)||
           r100_at3_enemy(runtime->entry->b.work,p)))||
         (runtime->entry->b.work->room==0x100&&word(p+0x564)==0x203&&half(p+0x640)==19&&!p[0x1650]))&&
        !word(p+params+4)&&
        word(p+params+8)==0x4a&&word(p+params+12)==UINT32_MAX&&!cue;
    const unsigned devil222_row=s->pending_ai_pc==0x21a538?gh_r301_devil222_attack_row(runtime->motion):0;
    const int devil222_close=devil222_row==0x1c70&&profile==0x22&&
        word(p+params+4)==30&&word(p+params+8)==0x37&&!word(p+params+12)&&cue==0xf0;
    const int devil_melee = profile == 0xd && s->pending_ai_pc == 0x21a538 &&
                            (runtime->entry->b.work->room == 0x100 || registered_devil_attack_motion(s)) &&
                            ((word(p + 0x564) == 0x220 && word(p + params + 4) == 40) ||
                             (devil222_row == 0x1c44 && word(p + params + 4) == 60)) &&
                            half(p + 0x2fe) == 0x220 && half(p + 0x640) == 0xff &&
                            word(p + params + 8) == 0x3e && word(p + params + 12) == UINT32_MAX && !cue;
    const int em50_heavy=profile==0x1e&&s->pending_ai_pc==0x2266f0&&params==0x1870&&
        gh_r202_em50_row(runtime->motion,0x19ac)&&word(p+params+4)==80&&word(p+params+8)==0x3e&&
        word(p+params+12)==UINT32_MAX&&!cue;
    const int em08_guard=profile==0x10&&s->pending_ai_pc==0x229268&&s->substate67_stage==216&&
        r203_em08_guard_clip(s,p)&&!word(p+params+4)&&word(p+params+8)==0x4c&&
        word(p+params+12)==UINT32_MAX&&!cue;
    const int r104_brace=profile==0x10&&s->pending_ai_pc==0x226450&&
        (gh_enemy203_is_r104_entry(&runtime->entry->request,runtime->entry->b.work->room)||
         gh_actor_motion_bound_r202_brace(runtime->motion))&&
        !word(p+params+4)&&word(p+params+8)==0x4b&&word(p+params+12)==UINT32_MAX&&!cue;
    /* Original row 144 raises phase-1 Give37 with the shared profile 1. */
    const int wave4_short=profile==1&&s->pending_ai_pc==0x21a538&&
        r101_arena_em27(runtime->entry->b.work,p)&&half(p+0x2f4)==0x1500&&
        p[0x2f6]==1&&!p[0x2f7]&&word(p+params+4)==20&&word(p+params+8)==0x37;
    /*21A860's default144 keeps the original profile1/260FF0 box.
     *Authenticate the real R600201/228 C1, never just the numeric profile. */
    const int r600_short =
        profile == 1 && r600_em01_attack_owner(s, p) && s->substate67_stage == 166 &&
        word(p + 0x2f4) == 0x00011500u && completed_registered_motion_call(s, 0, 10, 0) &&
        bound_attack_pair(s, (const uint16_t[]){0x144}, 1) && word(p + params + 4) == 20 &&
        word(p + params + 8) == 0x37 && word(p + params + 12) == UINT32_MAX && !cue;
    const int r200_wave_far=profile==1&&s->pending_ai_pc==0x21a538&&
        word(p+0x564)==0x201&&(half(p+0x640)==6||half(p+0x640)==7)&&
        gh_enemy201_is_r200_entry(&runtime->entry->request,runtime->entry->b.work->room)&&
        word(p+0x2f4)==0x00011500u&&
        word(p+params+4)==20&&word(p+params+8)==0x37&&word(p+params+12)==UINT32_MAX&&!cue;
    const uint32_t dependency=word(p+0x564);
    const gh_actor_model *owned_model=&runtime->entry->initialize.model.model;
    const int alias_attack =
        (((dependency == 0x227 || dependency == 0x228) && gh_enemy_entry_model_is_r200(owned_model)) ||
         gh_r702_plain_binding(&runtime->motion->b)) &&
        s->pending_ai_pc == 0x21a538 && half(p + 0x2f4) == 0x1500 && p[0x2f6] == 1 &&
        runtime->motion->b.model == owned_model &&
        runtime->motion->b.resource == runtime->entry->resource.bytes && word(p + params + 4) == 20 &&
        word(p + params + 8) == 0x37 && word(p + params + 12) == UINT32_MAX && !cue;
    const uint8_t *r101_short_record=NULL;
    /* The entered R101 exchanged factory uses the same original row144
     * profile1 Give as its authenticated four-row short trail. */
    const int r101_card_short=profile==1&&
        gh_effect_r101_em27_attack_owner(owned_model,&runtime->entry->object.view)&&
        s->pending_ai_pc==0x21a538&&runtime->motion==owned_model->motion_owner&&
        (r101_short_record=gh_effect_registered_em27_short_source(owned_model,&runtime->entry->object.view))&&
        (r101_short_record[8]==0x2c||r101_short_record[8]==0x5a)&&
        word(p+params+4)==20&&word(p+params+8)==0x37&&
        word(p+params+12)==UINT32_MAX&&!cue;
    const int balcony_short=profile==1&&s->pending_ai_pc==0x21a538&&
        registered_em27_attack_sample(s,p)&&runtime->motion->motion.offset==word(runtime->entry->resource.bytes+0x144)&&
        word(p+params+4)==20&&word(p+params+8)==0x37&&
        word(p+params+12)==UINT32_MAX&&!cue;
    const int alias_short=alias_attack&&profile==1&&
        (s->reaction_resource_offset==0x144||
         (gh_r702_plain_binding(&runtime->motion->b)&&bound_recovery_row(s,0x144)));
    const int alias_node_kick=alias_attack&&(dependency==0x228||gh_r702_plain_binding(&runtime->motion->b))&&profile==7&&
        (s->reaction_resource_offset==0x1fc||
         (gh_r702_plain_binding(&runtime->motion->b)&&bound_recovery_row(s,0x1fc)));
    /*230B90 selected Give38/39 independently of the existing30 action.
     * Profile38 keeps262558; profile39 uses2625C8's wide688 box. */
    const unsigned r704_pair_row = (word(p + 0x16d4) & 0x20000000u) ? 0x3908 : 0x380c;
    const int r704_pair_box =
        s->pending_ai_pc == 0x22fae0 && s->substate67_stage == 207 &&
        gh_enemy_r704_model(runtime->motion->b.model) && word(p + 0x2f4) == 0x11700u && !p[0x17c3] &&
        profile == (r704_pair_row == 0x3908 ? 0x38u : 0x39u) && word(p + params + 4) == 80 &&
        word(p + params + 8) == 0x3e && !word(p + params + 12) &&
        cue == (r704_pair_row == 0x3908 ? 0x123u : 0xf0u) &&
        registered_motion_invocation(s, 0, 3, 0, 1, 1) &&
        runtime->motion->motion.offset == word(runtime->entry->resource.bytes + r704_pair_row) &&
        (runtime->motion->sequence_offset == word(runtime->entry->resource.bytes + r704_pair_row + 4) ||
         runtime->motion->sequence_offset == word(runtime->entry->resource.bytes + r704_pair_row + 8));
    int r704_melee_box = 0;
    if ((profile == 0x38 || profile == 0x39) && s->pending_ai_pc == 0x21a538 &&
        s->substate67_stage == 166 && word(p + 0x2f4) == 0x11500u && !word(p + params + 12) &&
        cue == 0xf0 && original_em65_attack_owner(s, p, 0)) {
      for (unsigned i = 0; i < 6; i++) {
        const em65_melee_row *row = &em65_melee[i];
        if (params == 0x1884 && row->motion == 0x37dc)
          row = &em65_second_37dc;
        if (row->profile == profile && row->power == word(p + params + 4) &&
            row->effect == word(p + params + 8) && bound_attack_pair(s, &row->motion, 1)) {
          r704_melee_box = 1;
          break;
        }
      }
    }
    const int r704_box =
        r704_pair_box || r704_melee_box ||
        (profile == 0x38 && s->pending_ai_pc == 0x229d08 && s->substate67_stage == 236 &&
         gh_enemy_r704_model(runtime->motion->b.model) && half(p + 0x2f4) == 0x3000 &&
         (p[0x2f6] == 3 || p[0x2f6] == 10) && !p[0x2f7] && !p[0x17c3] && !word(p + 0x744) &&
         word(p + params + 4) == 40 && word(p + params + 8) == 0x3e && !word(p + params + 12) &&
         cue == 240 && registered_motion_invocation(s, 0, 3, 0, 1, 1) &&
         runtime->motion->motion.offset == word(runtime->entry->resource.bytes + 0x37ac) &&
         (runtime->motion->sequence_offset == word(runtime->entry->resource.bytes + 0x37b0) ||
          runtime->motion->sequence_offset == word(runtime->entry->resource.bytes + 0x37b4)));
    const int r702_em24_kick =
        profile == 8 && half(p + 0x2f4) == 0x1500 && p[0x2f6] == 1 && !p[0x2f7] &&
        r702_em24_attack_pair(s, p) &&
        runtime->motion->motion.offset == word(runtime->motion->b.resource + 0x1610) &&
        word(p + params + 4) == 20 && word(p + params + 8) == 0x37 && word(p + params + 12) == UINT32_MAX &&
        !cue;
    /*443FF0[9]->260F80: original EM1C reverse kick uses node14,
     *1/scale height and the same1.5,1,1.5 box as profile8. */
    const int r803_reverse_node =
        profile == 9 && s->pending_ai_pc == 0x231ac0 && params == 0x1870 &&
        runtime->entry->b.work->room == 0x803 && word(p + 0x2f4) == 0x14400u && !p[0x17c3] &&
        gh_enemy_mixed_matches_runtime(&runtime->entry->request, 0x803, 0x21c) &&
        gh_enemy_entry_model_has_registered_resource(runtime->motion->b.model) &&
        registered_stage6_owner(s, p) && registered_own_motion_resource(s) &&
        !invalid_registered_motion_witness(s) && runtime->entry->resource.file_extent == 5387008u &&
        bound_attack_pair(s, (const uint16_t[]){0x1200}, 1) &&
        registered_motion_invocation(s, 0, 3, 0, 1, 1) && word(p + params + 4) == 20 &&
        word(p + params + 8) == 0x3e && word(p + params + 12) == UINT32_MAX && !cue;
    /* 220944..220BE0 publish the same left/right kicks. Keep the
     * live clip and active Give side together even when mirrored.
     * 260B30 applies the mirror exactly once in apply_attack_shape. */
    const int combo_kick =
        profile == (params == 0x1870 ? 9u : 8u) && s->pending_ai_pc == 0x21fd50 &&
        word(p + 0x2f4) == 0x11600 && word(p + params + 4) == 10 && effect == 0x37 &&
        word(p + params + 12) == UINT32_MAX && !cue && enemy && runtime->entry == &enemy->entry &&
        runtime->motion == &enemy->motion.motion &&
        ((r203_held_shield(s, p) && gh_r203_shield_combo_pair(runtime->motion) == 0x11c4) ||
         gh_r300_md3_combo_bound(runtime->motion));
    const int node_kick = r702_em24_kick || r803_reverse_node || combo_kick;
    const int em1f_give=r703_em1f_give_is_bound(s,p,params);
    const int em26_32_box = profile == 0x23 && s->pending_ai_pc == 0x22a3f8 && s->substate67_stage == 216 &&
                            gh_em26_32_bound(runtime->motion) && word(p + params + 4) == 5 &&
                            word(p + params + 8) == 0x3d && !word(p + params + 12) && cue == 0xf0;
    if ((profile > 2 && !em64_reverse_box && !em64_box && !native276_give && !em26_32_box && !em60_heavy && !r704_box && !node_kick &&
         !em1f_give && !em60_box && !escort29 && !weapon_swing && !long_kick && !wide_kick &&
         !randomized_charge && !em14_special && !formation_capture && !devil_melee && !devil222_close && !em50_heavy &&
         !em08_guard && !r104_brace && !r104_wide && !alias_node_kick && !shield_box && !shield_wide) ||
        (profile == 1 && word(p + 0x564) != 0x200 && !r105_exchanged_enemy(runtime->entry->b.work, p) &&
         !r102_east_em27(runtime->entry->b.work, p) && !boss_attack && !wave4_short && !r200_wave_far &&
         !r600_short && !alias_short && !r101_card_short && !balcony_short && !r402_md0_attack_owner(s, p)))
      return stop(s, 0x260b30, GH_ACTOR_MOTION_UNSUPPORTED);
    return apply_attack_shape(s,p,params,profile);
}
