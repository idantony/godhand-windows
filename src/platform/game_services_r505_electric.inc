/* R505 REL898..F58 ElectricTask. Original work remains the canonical
 * zero-initialized48-byte allocation. Four SCP handles replace guest pointers.
 * REL2E70's alpha/beep printf is an empty varargs stub, not a UI producer. */
#include "../core/sdk_rotation_trig.h"
#include <fenv.h>
#include <math.h>
static float r505_electric_float(const uint8_t *p)
{
  float x;
  memcpy(&x, p, 4);
  return x;
}
static void r505_electric_store(uint8_t *p, float x)
{
  memcpy(p, &x, 4);
}
static int r505_electric_alpha(gh_game_services *s, float alpha, uint32_t *pc)
{
  for (unsigned i = 0; i < 4; i++) {
    if (!s->r505_scroll[i])
      break;
    const gh_scene_mesh_object *object = NULL;
    gh_title_player_view root;
    if (gh_scene_meshes_registered_root(&s->meshes, s->r505_scroll[i], &object, &root) || !root.bytes ||
        root.size < 0x250) {
      *pc = 0x2c5420;
      return 1;
    }
    r505_electric_store(root.bytes + 0x24c, alpha);
  }
  return 0;
}
/* R505 RELC24/C4C. Keep the room's real bank1 EST and native pools;
 * mode2 pauses matching ESP first, then requests emitter stop. */
static int r505_electric_est(gh_game_services *s, unsigned id, gh_effect_view *est, uint32_t *pc)
{
  static const uint64_t hashes[3] = {UINT64_C(0x04c92c6fd8672801), UINT64_C(0x0df566ee0620c077),
                                     UINT64_C(0x24a0cfe4f50b1d78)};
  const gh_effect_release_bindings b = player_effect_storage(s);
  if (!s->b.work || s->b.work->room != 0x505 || id < 1 || id > 3 || !b.effects ||
      gh_effect_est_at_00306030(b.effects, 1, id, est) || !est->bytes || est->size < 16 + 5 * 0x2f0 ||
      u32(est->bytes) != 0x545345 || u32(est->bytes + 4) != 5) {
    *pc = 0x306030;
    return 1;
  }
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < 16 + 5 * 0x2f0; i++)
    hash = (hash ^ est->bytes[i]) * UINT64_C(1099511628211);
  if (hash != hashes[id - 1]) {
    *pc = 0x3066d0;
    return 1;
  }
  return 0;
}
static int r505_electric_live(const uint8_t *mask, unsigned stride, unsigned slot)
{
  const unsigned off = (slot >> 5) * 4;
  const uint32_t bit = UINT32_C(0x80000000) >> (slot & 31);
  return (u32(mask + off) & bit) && !(u32(mask + off + stride) & bit) &&
         !(u32(mask + off + 2 * stride) & bit);
}
static int r505_electric_row(gh_effect_view est, gh_effect_view row)
{
  if (row.size != 0x2f0)
    return 0;
  for (unsigned i = 0; i < 5; i++)
    if (row.bytes == est.bytes + 16 + i * 0x2f0)
      return 1;
  return 0;
}
static int r505_electric_effect(gh_game_services *s, unsigned id, int create, uint32_t *pc)
{
  gh_effect_view est;
  if (r505_electric_est(s, id, &est, pc))
    return 1;
  const gh_effect_release_bindings storage = player_effect_storage(s);
  if (create) {
    gh_effect_create_call call = {0};
    const gh_effect_create_request request = {.bank = 1, .index = id, .mode = -1, .selector = -1};
    const gh_effect_create_bindings b = {
        .storage = storage,
        .work = s->b.work,
        .random = &s->b.init->random,
        .atan_coeff = s->b.camera_envelope ? s->b.camera_envelope->atan_coeff : NULL};
    if (gh_effect_create_begin(&call, &request) || gh_game_effect_create_00306528(&call, &b) ||
        !call.complete) {
      *pc = call.frontier ? call.frontier : 0x306528;
      return 1;
    }
    return 0;
  }
  *pc = 0x306168;
  if (!storage.esp || storage.esp_bytes < 0x100180 || !storage.emitters || storage.emitter_bytes < 0x26060)
    return 1;
  const uint32_t tag = (id << 16) | 1u;
  for (unsigned i = 0; i < 1024; i++) {
    const uint8_t *p = storage.esp + i * 0x400;
    if (!r505_electric_live(storage.esp + 0x100000, 0x80, i) || u32(p + 0x23a) != tag)
      continue;
    gh_effect_esp_view v;
    if (gh_effect_create_esp_at(storage.effects, i, &v) || v.actor || v.selector ||
        !r505_electric_row(est, v.record))
      return 1;
    if (gh_effect_create_esp_pause_002fbe50(storage.effects, i, v.serial, pc))
      return 1;
  }
  for (unsigned i = 0; i < 256; i++) {
    uint8_t *p = storage.emitters + i * 0x260;
    if (!r505_electric_live(storage.emitters + 0x26000, 0x20, i) || u32(p + 0x18c) != tag)
      continue;
    gh_effect_emitter_view v;
    if (gh_effect_create_emitter_at(storage.effects, i, &v) || v.actor || v.selector ||
        !r505_electric_row(est, v.record))
      return 1;
    w32(p + 0x114, u32(p + 0x114) | 0x40000000u);
  }
  *pc = 0;
  return 0;
}
static void room_r505_electric(void *context, int32_t arg)
{
  gh_game_services *s = context;
  (void)arg;
  uint32_t *pc = &s->r505_frontier;
  if (!s->r505_work.pointer) {
    *pc = 0x898;
    return;
  }
  uint8_t *p = s->r505_work.pointer;
  for (;;) {
    if (p[0x45] == 1 && !p[0x20]) {
      (void)r505_electric_alpha(s, 0, pc);
      return;
    }
    float speed;
    if (gh_enemy_manager_speed_rate_00292f50(s->b.init, s->b.work, &speed)) {
      *pc = 0x292f50;
      return;
    }
    fenv_t env;
    if (feholdexcept(&env) || fesetround(FE_TONEAREST)) {
      *pc = 0x950;
      return;
    }
    volatile float scaled = speed * s->b.work->canonical_rate574;
    float thirtieth;
    const uint32_t bits = 0x3d088889u;
    memcpy(&thirtieth, &bits, 4);
    volatile float step = scaled * thirtieth;
    volatile float time = r505_electric_float(p + 0x1c) + step;
    if (fesetenv(&env) || !isfinite(time)) {
      *pc = 0x960;
      return;
    }
    r505_electric_store(p + 0x1c, time);
    if (time < 5) {
      w32(p + 0x18, 0);
      w32(p + 0x40, 0);
    } else if (time < 9) {
      r505_electric_store(p + 0x18, 30);
      r505_electric_store(p + 0x40, 30);
    } else if (time < 11) {
      r505_electric_store(p + 0x18, 8);
      r505_electric_store(p + 0x40, 16);
    } else if (time < 12) {
      r505_electric_store(p + 0x18, 5);
      r505_electric_store(p + 0x40, -1);
    } else if (time < 13) {
      r505_electric_store(p + 0x18, 2.5f);
      w32(p + 0x40, 0);
      if (!p[0x20]) {
        p[0x20] = 1;
        for (unsigned i = 0; i < 3; i++) {
          w32(p + 0x24 + 4 * i, 0);
          w32(p + 0x30 + 4 * i, 2 * i);
        }
        if (room_set_area_enabled(s, 1, 1, pc) || room_set_area_enabled(s, 3, 1, pc) ||
            room_set_area_enabled(s, 4, 1, pc))
          return;
        int hit;
        if (room_script_area_hit(s, 0, &hit, pc))
          return;
        if (hit || p[0x44])
          if (room_r100_program_se(s, 0xd2, pc) || room_r100_program_se(s, 0xd3, pc))
            return;
      }
    } else {
      w32(p + 0x1c, 0);
      w32(p + 0x40, 0);
      if (p[0x20] == 1) {
        p[0x20] = 0;
        if (room_set_area_enabled(s, 1, 0, pc) || room_set_area_enabled(s, 3, 0, pc) ||
            room_set_area_enabled(s, 4, 0, pc))
          return;
        for (unsigned i = 1; i <= 3; i++)
          if (r505_electric_effect(s, i, 0, pc))
            return;
      }
    }
    if (p[0x20] == 1) {
      static const uint8_t authored[16] = {1, 4, 2, 2, 1, 2, 2, 8, 1, 16, 2, 8, 1, 16, 0, 60};
      for (unsigned i = 0; i < 3; i++) {
        const int32_t remaining = (int32_t)u32(p + 0x30 + 4 * i);
        if (remaining > 0) {
          w32(p + 0x30 + 4 * i, (uint32_t)(remaining - 1));
          continue;
        }
        const unsigned cursor = u32(p + 0x24 + 4 * i);
        if (cursor >= sizeof(authored)) {
          *pc = 0xbc0;
          return;
        }
        const unsigned action = authored[cursor];
        /* Advance only after the real original SetEffect/KillEffect returns. */
        if ((action == 1 || action == 2) && r505_electric_effect(s, i + 1, action == 1, pc))
          return;
        if (action <= 2 && cursor + 1 < sizeof(authored)) {
          w32(p + 0x30 + 4 * i, authored[cursor + 1]);
          w32(p + 0x24 + 4 * i, cursor + 2);
        }
      }
    }
    const uint32_t frame = u32(p + 0x14) + 1u;
    w32(p + 0x14, frame);
    const float period = r505_electric_float(p + 0x18);
    if (period > 0) {
      if (feholdexcept(&env) || fesetround(FE_TONEAREST)) {
        *pc = 0xcc0;
        return;
      }
      volatile float ratio = (float)(int32_t)frame / period;
      volatile float fraction = ratio - nearbyintf(ratio);
      float tau, pi;
      const uint32_t tb = 0x40c90fdbu, pb = 0x40490fdbu;
      memcpy(&tau, &tb, 4);
      memcpy(&pi, &pb, 4);
      volatile float turn = fraction * tau;
      volatile float angle = turn - pi;
      float sine, cosine;
      uint32_t trig_pc = 0;
      const gh_actor_matrix_status status = gh_sdk_rotation_sincos_reference_0030a5d0(
          angle, &sine, &cosine, GH_STATIC_BINARY32_REFERENCE, &trig_pc);
      volatile float half = sine * .5f;
      volatile float alpha = half + .5f;
      if (fesetenv(&env) || status) {
        *pc = trig_pc ? trig_pc : 0x1f7ef0;
        return;
      }
      if (r505_electric_alpha(s, alpha > .5f ? 1 : alpha, pc))
        return;
    } else if (r505_electric_alpha(s, 0, pc))
      return;
    const float beep = r505_electric_float(p + 0x40);
    if (beep > 0) {
      volatile float remaining = r505_electric_float(p + 0x3c) - 1;
      r505_electric_store(p + 0x3c, remaining);
      if (remaining <= 0) {
        int hit;
        if (room_script_area_hit(s, 0, &hit, pc))
          return;
        if ((hit || p[0x44]) && room_r100_program_se(s, 0x72, pc))
          return;
        r505_electric_store(p + 0x3c, beep);
      }
    } else if (beep == -1) {
      int hit;
      if (room_script_area_hit(s, 0, &hit, pc))
        return;
      if ((hit || p[0x44]) && room_r100_program_se(s, 0x74, pc))
        return;
      w32(p + 0x40, 0);
    } else
      w32(p + 0x3c, 0);
    if (room_script_sleep(s, 1, pc))
      return;
  }
}
