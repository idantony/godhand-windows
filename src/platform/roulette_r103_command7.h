#ifndef GH_ROULETTE_R103_COMMAND7_H
#define GH_ROULETTE_R103_COMMAND7_H
#include "roulette_r103_owner.h"
#include "../core/game_roulette.h"
#include "../core/game_player_frame_tail.h"
#include "../core/game_player_targets.h"
#include "../core/game_scene_step.h"
#include "../core/game_actor_matrix.h"
#include "../core/game_scene_at_geometry.h"
#include "../core/id_layout_rotation.h"
#include "../assets/elf_file_span.h"
#include <fenv.h>
#include <math.h>
#include <string.h>
/* 125F38. The first table controls the distance query independently of
 * placement. For instance the alternate attacks still align when a target
 * exists but do not require one. The second selects an action and variant.
 * Local Z == 0 means leave both actors' positions and facing alone. */
typedef struct gh_reel_cast {
  uint8_t action, variant, check_range, stop_voice, clear_target, require_cem00;
  float x, z;
} gh_reel_cast;

static inline int gh_reel_cast_lookup(const void *elf, size_t size, unsigned command, gh_reel_cast *out)
{
  if (!out || command >= GH_REEL_EMPTY)
    return 0;
  const uint8_t *range = gh_elf_file_span(elf, size, 0x41ca80 + command * 4, 4);
  const uint8_t *dispatch = gh_elf_file_span(elf, size, 0x41cb00 + command * 4, 4);
  if (!range || !dispatch)
    return 0;
  gh_reel_cast cast = {0};
  switch (gh_elf_le32(range)) {
  case 0x125fac:
    cast.check_range = 1;
    break;
  case 0x126068:
    break;
  default:
    return 0;
  }

  /* Branches sharing an action differ only in the +2F7 variant. The
   * original entry point is the key. Two command indices can alias one
   * entry, and the range table can change separately from this one. */
  enum { END_VOICE = 1, CLEAR = 2, CEM00 = 4 };
  static const struct {
    uint8_t action, flags;
    float x, z;
    uint32_t entry[6];
  } actions[] = {
      /* clang-format off */
    {0x18, 0,          0,     2.5f,  {0x1260d8, 0x1260e8}},
    {0x19, 0,          0,     0,     {0x12613c, 0x12614c}},
    {0x1a, 0,          0,     2.5f,  {0x126178}},
    {0x1b, 0,          0,     1.5f,  {0x126368}},
    {0x1c, 0,          0,     4.5f,  {0x126168}},
    {0x1d, 0,          0,     3.3f,  {0x1260fc, 0x126110}},
    {0x1e, 0,          0,     0,     {0x126188}},
    {0x1f, END_VOICE,  0,     0,     {0x1264c8}},
    {0x20, 0,         -.14f,  1.34f, {0x126198}},
    {0x21, END_VOICE,  0,     1.34f, {0x126218}},
    {0x22, END_VOICE,  0,     0,     {0x1262bc}},
    {0x23, END_VOICE,  0,     0,     {0x1262c8, 0x1262d4}},
    {0x24, END_VOICE,  0,     1.34f, {0x126284, 0x126390, 0x1263c8, 0x126408, 0x126448, 0x126488}},
    {0x25, END_VOICE,  0,     2.0f,  {0x126334}},
    {0x26, END_VOICE | CEM00, 0, 0,  {0x1264d4}},
    {0x27, END_VOICE | CLEAR, 0, 0,  {0x126088, 0x1260a8}},
    {0x28, END_VOICE | CLEAR, 0, 0,  {0x1261c8, 0x1261e8}},
    {0x29, END_VOICE,  0,     0,     {0x126250}},
    {0x2a, END_VOICE,  0,     2.0f,  {0x126300}},
      /* clang-format on */
  };
  const uint32_t branch = gh_elf_le32(dispatch);
  for (size_t i = 0; i < sizeof(actions) / sizeof(*actions); ++i) {
    const uint32_t *entries = actions[i].entry;
    for (unsigned v = 0; v < sizeof(actions[i].entry) / sizeof(*entries) && entries[v]; ++v) {
      if (entries[v] != branch)
        continue;
      cast.action = actions[i].action;
      cast.variant = (uint8_t)v;
      cast.stop_voice = !!(actions[i].flags & END_VOICE);
      cast.clear_target = !!(actions[i].flags & CLEAR);
      cast.require_cem00 = !!(actions[i].flags & CEM00);
      cast.x = actions[i].x;
      cast.z = actions[i].z;
      *out = cast;
      return 1;
    }
  }
  return 0;
}

static uint32_t gh_rc7_word(const void *p){uint32_t x;memcpy(&x,p,4);return x;}
static float gh_rc7_float(const void *p){float x;memcpy(&x,p,4);return x;}
static float gh_rc7_add(float a,float b){volatile float x=a+b;return x;}
static float gh_rc7_mul(float a,float b){volatile float x=a*b;return x;}
typedef gh_scene_step_status (*gh_roulette_end_sound)(void *,uint8_t *,uint32_t *);

/* Prepare numeric outputs before committing or stopping a voice. The
 * registered actor's GetPosition virtual retains its scratch writes. */
static int gh_roulette_turns_target(const gh_title_player_view *target)
{
  /* 1265D0 only rotates ordinary enemies. Large targets still steer PL00. */
  const unsigned type = gh_rc7_word(target->bytes + 0x2fe) & 0xffffu;
  const unsigned dep = gh_rc7_word(target->bytes + 0x564);
  return type >= 0x200 && type < 0x300 && dep != 0x264 && dep != 0x265 && dep != 0x26a;
}

static gh_scene_step_status gh_roulette_geometry(const gh_reel_cast *choice,
                                                 const gh_player_target_bindings *b,
                                                 const gh_title_player_view *target, float *player_yaw,
                                                 float *target_yaw, float out[4], int *accepted,
                                                 uint32_t *pc)
{
  const gh_title_player_view *player = b->player;
  float from[3], to[3];
  if (choice->check_range || (choice->z && target)) {
    memcpy(from, player->alias_f0, 12);
    for (unsigned i = 0; i < 3; i++)
      if (!isfinite(from[i])) {
        *pc = 0x1f7eb0;
        return GH_SCENE_STEP_UNSUPPORTED;
      }
  }
  if (choice->check_range) {
    if (gh_enemy_target_position_bound(b, target, to)) {
      *pc = 0x275978;
      return GH_SCENE_STEP_UNSUPPORTED;
    }
    float x = gh_rc7_add(from[0], -to[0]), z = gh_rc7_add(from[2], -to[2]);
    float distance = gh_rc7_add(gh_rc7_mul(x, x), gh_rc7_mul(z, z));
    if (!isfinite(distance)) {
      *pc = 0x1f7eb0;
      return GH_SCENE_STEP_UNSUPPORTED;
    }
    if (distance > gh_reel_range_squared(gh_rc7_word(target->bytes + 0x564), 1)) {
      *accepted = 0;
      *pc = 0;
      return GH_SCENE_STEP_OK;
    }
  }
  if (gh_rc7_word(player->bytes + 0x698) || gh_rc7_word(player->bytes + 0x6a0)) {
    *pc = gh_rc7_word(player->bytes + 0x698) ? 0x12ac28 : 0x12b928;
    return GH_SCENE_STEP_UNSUPPORTED;
  }
  if (!choice->z || !target) {
    *accepted = 1;
    *pc = 0;
    return GH_SCENE_STEP_OK;
  }
  float delta;
  if (gh_enemy_target_position_bound(b, target, to)) {
    *pc = 0x275978;
    return GH_SCENE_STEP_UNSUPPORTED;
  }
  if (gh_player_target_angle_002da038(b->elf, b->elf_bytes, from, to, gh_rc7_float(player->bytes + 0x104),
                                      3.1415927f, &delta, pc))
    return GH_SCENE_STEP_UNSUPPORTED;
  if (gh_id_angle_reference_001f7d48(gh_rc7_add(gh_rc7_float(player->bytes + 0x104), delta), player_yaw)) {
    *pc = 0x1f7d48;
    return GH_SCENE_STEP_UNSUPPORTED;
  }
  if (gh_roulette_turns_target(target)) {
    if (gh_enemy_target_position_bound(b, target, to)) {
      *pc = 0x275978;
      return GH_SCENE_STEP_UNSUPPORTED;
    }
    if (gh_player_target_angle_002da038(b->elf, b->elf_bytes, to, from, gh_rc7_float(target->bytes + 0x104),
                                        3.1415927f, &delta, pc))
      return GH_SCENE_STEP_UNSUPPORTED;
    if (gh_id_angle_reference_001f7d48(gh_rc7_add(gh_rc7_float(target->bytes + 0x104), delta),
                                       target_yaw)) {
      *pc = 0x1f7d48;
      return GH_SCENE_STEP_UNSUPPORTED;
    }
  }
  if (gh_enemy_target_position_bound(b, target, to)) {
    *pc = 0x275978;
    return GH_SCENE_STEP_UNSUPPORTED;
  }
  float bearing, euler[3] = {0}, rotation[16], local[3] = {choice->x, 0, choice->z};
  float x = gh_rc7_add(from[0], -to[0]), z = gh_rc7_add(from[2], -to[2]);
  if (gh_game_angle_001f8180(x, z, &bearing, GH_CAMERA_NATIVE_BINARY32_REFERENCE, pc))
    return GH_SCENE_STEP_UNSUPPORTED;
  euler[1] = bearing;
  if (gh_actor_matrix_rotation_00147728(euler, 0, rotation, GH_STATIC_BINARY32_REFERENCE, pc))
    return GH_SCENE_STEP_UNSUPPORTED;
  if (gh_scene_at_apply_world_001508d8(rotation, local, out)) {
    *pc = 0x30a2b0;
    return GH_SCENE_STEP_UNSUPPORTED;
  }
  if (gh_enemy_target_position_bound(b, target, to)) {
    *pc = 0x275978;
    return GH_SCENE_STEP_UNSUPPORTED;
  }
  for (unsigned i = 0; i < 3; i++) {
    out[i] = gh_rc7_add(to[i], out[i]);
    if (!isfinite(out[i])) {
      *pc = 0x30a2b0;
      return GH_SCENE_STEP_UNSUPPORTED;
    }
  }
  *accepted = 1;
  *pc = 0;
  return GH_SCENE_STEP_OK;
}
static gh_scene_step_status gh_roulette_command_00125f38(unsigned command,
 gh_roulette_end_sound stop_sound,void *context,const gh_enemy_ems_live *live,
 const gh_boot_work *work,uint32_t handle,const gh_player_tail_target_slot *slot,
 const gh_player_target_bindings *b,uint32_t *pc)
{
  if (!pc || !b)
    return GH_SCENE_STEP_ARGUMENT;
  *pc = 0x125f38;
  const gh_title_player_view *player = b->player;
  const void *elf = b->elf;
  size_t elf_bytes = b->elf_bytes;
  gh_reel_cast choice;
  if (!gh_reel_cast_lookup(elf, elf_bytes, command, &choice) || !work || !b->init || !player ||
      !player->bytes || player->size < 0x1660 || player->alias_f0 != player->bytes + 0xb0 ||
      player->original_vtable214 != 0x41d220 || gh_rc7_word(player->bytes + 0x214) != 0x41d220 ||
      gh_rc7_word(player->bytes + 0x2f4) != 0x00012b00 || gh_rc7_word(player->bytes + 0x640) != handle)
    return GH_SCENE_STEP_UNSUPPORTED;
  if (!handle && (choice.check_range || choice.require_cem00)) {
    *pc = 0;
    return GH_SCENE_STEP_OK;
  }
  const gh_title_player_view *target = NULL;
  if (handle && (choice.check_range || choice.require_cem00 || choice.z)) {
    if ((gh_rc7_word(player->bytes + 0x2fe) & 0xffffu) != 0x100)
      return GH_SCENE_STEP_UNSUPPORTED;
    target = gh_roulette_target_owner(live, work, b->init, handle);
    if (!target || !slot || slot->known != 1 || slot->view != target ||
        slot->expected_guest_token != handle || !target->bytes || target->size < 0x168c ||
        target->original_vtable214 != 0x4479c8 ||
        gh_rc7_word(target->bytes + 0x214) != target->original_vtable214)
      return GH_SCENE_STEP_UNSUPPORTED;
    /* 1264D4 compares strings, not the two distinct cEm00 literal addresses. */
    if (choice.require_cem00) {
      const uint32_t kind = gh_rc7_word(target->bytes + 0x4ac);
      const uint8_t *name = gh_elf_file_span(elf, elf_bytes, kind, 6);
      const uint8_t *expected = gh_elf_file_span(elf, elf_bytes, 0x41b940, 6);
      if (!name || kind != target->original_kind4ac || !expected || memcmp(expected, "cEm00", 6)) {
        *pc = 0x3a5678;
        return GH_SCENE_STEP_UNSUPPORTED;
      }
      if (memcmp(name, expected, 6)) {
        *pc = 0;
        return GH_SCENE_STEP_OK;
      }
    }
  }
 fenv_t env;if(feholdexcept(&env))return GH_SCENE_STEP_UNSUPPORTED;
 if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_SCENE_STEP_UNSUPPORTED;}
 int accepted=0;float pyaw=0,tyaw=0,out[4];
 const gh_scene_step_status status=gh_roulette_geometry(&choice,b,target,&pyaw,&tyaw,out,&accepted,pc);
 if(fesetenv(&env))return GH_SCENE_STEP_UNSUPPORTED;
 if(status||!accepted)return status;
 uint8_t *p=player->bytes;
 if(choice.stop_voice){
  if(!stop_sound){*pc=0x2cbba0;return GH_SCENE_STEP_UNSUPPORTED;}
  const gh_scene_step_status ended=stop_sound(context,p,pc);
  if(ended)return ended;
 }
 /* Only the action itself consumes stock. Commit once the fallible
  * service calls have succeeded, so retry cannot duplicate effects. */
 p[0x2f4]=0;p[0x2f5]=choice.action;p[0x2f6]=0;p[0x2f7]=choice.variant;
 memcpy(p+0x54c,&(uint32_t){0x41f00000},4);
 memset(p + 0x165c, 0, 4);
 if (choice.clear_target)
   memset(p + 0x640, 0, 4);
 else if (handle)
   p[0x648] = 0x5a;
 if (choice.z && target) {
   memcpy(p + 0x104, &pyaw, 4);
   if (gh_roulette_turns_target(target))
     memcpy(target->bytes + 0x104, &tyaw, 4);
   memcpy(player->alias_f0, out, 4);
   memcpy(player->alias_f0 + 8, out + 2, 4);
 }
 return GH_SCENE_STEP_OK;
}
#endif
