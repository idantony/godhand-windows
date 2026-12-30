#include "enemy_test_placement.h"
#include "frame_state.h"
#include "game_object_sound.h"
#include "game_camera.h"
#include "game_camera_projection.h"
#include "game_enemy_ems.h"
#include "game_enemy_hit_reaction.h"
#include "game_enemy_recovery_rows.h"
#include "game_enemy_prop_fall.h"
#include "game_enemy_prone_death.h"
#include "game_enemy_finalize.h"
#include "game_enemy_solids.h"
#include "game_enemy_motion.h"
#include "game_enemy_entry.h"
#include "game_enemy_guard_motion.h"
#include "game_esp14.h"
#include "game_esp_trail_draw.h"
#include "game_effects_trans.h"
#include "game_player_square_frame.h"
#include "game_player_idle_input.h"
#include "game_actor_motion_ik.h"
#include "game_effects_frame.h"
#include "game_enemy_retire.h"
#include "game_object_live_trans.h"
#include "game_enemy_damage.h"
#include "game_actor_motion_r102_take19_wall.h"
#include "game_enemy_r704.h"
#include "game_enemy_move.h"
#include "game_enemy_request.h"
#include "native_input.h"
#include "game_om303.h"
#include "game_om_factory.h"
#include "game_om307.h"
#include "game_hitarea_internal.h"
#include "game_om_initialize.h"
#include "id_layout_rotation.h"
#include "game_effect_create.h"
#include "game_effect_node.h"
#include "r100_live_tasks.h"
#include "game_effect_release.h"
#include "game_player_attack_hitarea.h"
#include "game_player_frame.h"
#include "game_actor_sequence.h"
#include "game_actor_attached_sound.h"
#include "game_player_abort.h"
#include "audio_startup.h"
#include "game_player_init_tail.h"
#include "game_player_child_tail.h"
#include "game_player_targets.h"
#include "game_hitarea_frame.h"
#include "game_enemy_row2.h"
#include "game_enemy_manager.h"
#include "game_camera_envelope.h"
#include "game_camera_projection.h"
#include "display_state.h"
#include "actor_world_queue.h"
#include "frame_state.h"
#include "screen_fade.h"
#include "game_world_light.h"
#include "game_ray_static.h"
#include "disc.h"
#include <fenv.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define CHECK(expr) do { if (!(expr)) { fprintf(stderr,"line %d: %s\n",__LINE__,#expr); return 1; } } while (0)

static int check_guard_native_proof(gh_enemy_actor *enemy, unsigned row, unsigned flags, unsigned count,
                                    unsigned mask)
{
  gh_actor_motion *m = &enemy->motion.motion;
  uint8_t *p = enemy->entry.object.view.bytes;
  const gh_actor_motion saved = *m;
  uint32_t time_bits, mask_bits;
  memcpy(&time_bits, p + 0x41c, 4);
  memcpy(&mask_bits, p + 0x3ac, 4);
  const gh_game_mt random = enemy->entry.b.init->random;
  CHECK(gh_enemy_guard_issued_row(&enemy->entry, m, flags) == row);
  CHECK(gh_enemy_guard_sampled(&enemy->entry, m, p, flags, count, mask));
  CHECK(!gh_enemy_guard_sampled(&enemy->entry, m, p, flags, count + 1, mask));
  CHECK(!gh_enemy_guard_sampled(&enemy->entry, m, p, flags, count, mask ^ 1u));
  for (unsigned bad = 0; bad < 13; bad++) {
    switch (bad) {
    case 0:
      m->original_call.candidate_offset += 4;
      break;
    case 1:
      m->original_call.motion_offset += 4;
      break;
    case 2:
      m->original_call.release_previous = 0;
      break;
    case 3:
      m->original_call.start_frame_bits = 0x3f800000;
      break;
    case 4:
      m->original_call.blend_frames = 2;
      break;
    case 5:
      m->original_call.resource++;
      break;
    case 6:
      m->original_call.complete = 0;
      break;
    case 7:
      m->motion.offset += 4;
      break;
    case 8:
      m->sequence_offset += 4;
      break;
    case 9:
      m->sequence_time += 1;
      break;
    case 10:
      p[0x41c] ^= 1;
      break;
    case 11:
      p[0x3ac] ^= 1;
      break;
    case 12:
      m->sequence_window = -1;
      break;
    }
    CHECK(!gh_enemy_guard_sampled(&enemy->entry, m, p, flags, count, mask));
    *m = saved;
    memcpy(p + 0x41c, &time_bits, 4);
    memcpy(p + 0x3ac, &mask_bits, 4);
  }
  m->sequence_time = (float)m->motion.frames;
  memcpy(p + 0x41c, &m->sequence_time, 4);
  CHECK(!gh_enemy_guard_sampled(&enemy->entry, m, p, flags, count, mask));
  *m = saved;
  memcpy(p + 0x41c, &time_bits, 4);
  memcpy(p + 0x3ac, &mask_bits, 4);
  CHECK(!memcmp(&random, &enemy->entry.b.init->random, sizeof(random)));
  return 0;
}

static uint8_t *load(gh_disc *disc,const char *path,size_t *size)
{
    size_t index;
    gh_disc_entry file;
    if (gh_disc_find(disc,path,&index) || gh_disc_entry_at(disc,index,&file)) return NULL;
    uint8_t *data=malloc((size_t)file.size);
    if (!data || gh_disc_read(disc,index,0,data,(size_t)file.size)) {free(data);return NULL;}
    *size=(size_t)file.size;
    return data;
}

static uint32_t word(const uint8_t *bytes)
{
    uint32_t value;
    memcpy(&value,bytes,4);
    return value;
}

#include "devil_scene_jump_binding_fixture.inc"

static int check_default_wait_pair(void)
{
  /* Fixture uses a deliberately different cue time. The SEQ, not the
   * current display frame, owns this event. */
  uint8_t data[0x480] = {0};
  const uint32_t pair[] = {0x30, 0x408};
  uint8_t *seq = data + pair[1];
  memcpy(seq, "SEQ", 4);
  seq[12] = 0x20;
  seq[14] = 2;
  seq[0x1a] = 1;
  const uint32_t cue[3] = {(11u << 16) | 23, 0, 1};
  uint8_t pending[12];
  memcpy(pending, cue, sizeof(pending));
  memcpy(seq + 0x20 + 12, pending, sizeof(pending));
  for (unsigned i = 0; i < DEFAULT_6C_COUNT; ++i) {
    const unsigned row = 0x3c4 + 8 * i;
    memcpy(data + row, pair, sizeof(pair));
    CHECK(gh_default_wait_index(data, sizeof(data), pair[0], pair[1], 1) == i);
    CHECK(gh_default_wait_index(data, sizeof(data), pair[0], pair[1], 0) ==
          (row == 0x3e4 ? DEFAULT_6C_COUNT : i));
    CHECK(gh_default_wait_index(data, row + 7, pair[0], pair[1], 1) == DEFAULT_6C_COUNT);
    CHECK(gh_default_wait_cue(data, sizeof(data), pair[0], pair[1], 1, 11, 1, pending));
    CHECK(!gh_default_wait_cue(data, sizeof(data), pair[0], pair[1], 1, 11, 0, pending));
    CHECK(!gh_default_wait_cue(data, sizeof(data), pair[0], pair[1], 1, 10, 1, pending));
    CHECK(!gh_default_wait_cue(data, sizeof(data), pair[0] + 4, pair[1], 1, 11, 1, pending));
    CHECK(!gh_default_wait_cue(data, pair[1] + 0x37, pair[0], pair[1], 1, 11, 1, pending));
    pending[0] ^= 1;
    CHECK(!gh_default_wait_cue(data, sizeof(data), pair[0], pair[1], 1, 11, 1, pending));
    pending[0] ^= 1;
    memset(data + row, 0, sizeof(pair));
  }
  return 0;
}

/* 20CE04 selects by effect twice; the second index is effect-0C,
 * not the dependency. The caller owns state checks and MT consumption. */
static int check_enemy_counter_roll(const uint8_t *elf, size_t size)
{
  const uint8_t *outer = gh_elf_file_span(elf, size, 0x431eb0, 0x55 * 4);
  const uint8_t *inner = gh_elf_file_span(elf, size, 0x432010, 0x4a * 4);
  CHECK(outer && inner && word(outer + 4 * (7 - 1)) == 0x20ce34 && word(outer + 4 * (5 - 1)) == 0x20d11c &&
        word(inner) == 0x20cf04 && word(inner + 4 * (0x15 - 0xc)) == 0x20cff0 &&
        word(inner + 4 * (0x1c - 0xc)) == 0x20d070);
  static const struct {
    unsigned effect;
    uint32_t dependency;
    unsigned selector, rank;
    unsigned divisor, target, mode, force;
  } cases[] = {
      {5, 0x220, 3, 5, 0, 0, 0, 0}, /* outer return precedes dependency exception */
      {0x55, 0x250, 2, 5, 0, 0, 0, 0},   {7, 0x250, 0, 5, 0, 0, 0, 0},
      {7, 0x250, 1, 1, 0, 0, 0, 0},      {7, 0x250, 1, 2, 32, 3, 0xa, 0},
      {7, 0x250, 2, 1, 32, 3, 0xa, 0},   {7, 0x250, 2, 2, 16, 3, 0xa, 0},
      {7, 0x250, 3, 5, 16, 3, 0xa, 0},   {7, 0x250, 4, 5, 0, 0, 0, 0},
      {7, 0x21f, 1, 1, 0, 0, 0, 0},      {7, 0x220, 0, 1, 8, 3, 0x12, 0},
      {7, 0x222, 3, 5, 8, 3, 0x12, 0},   {7, 0x223, 1, 1, 0, 0, 0, 0},
      {0xc, 0x250, 0, 5, 0, 0, 0xa, 1},  {0xc, 0x250, 1, 1, 0, 0, 0xa, 1},
      {0xc, 0x250, 1, 2, 32, 3, 0xa, 1}, {0xd, 0x250, 2, 1, 32, 3, 0xa, 1},
      {0xf, 0x250, 2, 2, 16, 3, 0xa, 1}, {0xc, 0x250, 3, 1, 8, 3, 0xa, 1},
      {0xc, 0x250, 3, 2, 3, 2, 0xa, 1},  {0x15, 0x200, 0, 5, 0, 0, 0xa, 1},
      {0x15, 0x250, 1, 1, 0, 0, 0xa, 1}, {0x18, 0x250, 1, 2, 8, 0, 0xa, 1},
      {0x1b, 0x250, 2, 1, 4, 0, 0xa, 1}, {0x15, 0x250, 3, 5, 4, 0, 0xa, 1},
      {0xc, 0x220, 3, 5, 8, 3, 0x12, 0} /* exception precedes second table */
  };
  for (unsigned i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
    gh_enemy_counter_roll roll = {0};
    CHECK(gh_enemy_counter_roll_0020ce04(elf, size, cases[i].effect, cases[i].dependency, cases[i].selector,
                                         cases[i].rank, &roll) == 1);
    CHECK(roll.divisor == cases[i].divisor && (!roll.divisor || roll.target == cases[i].target) &&
          roll.mode == cases[i].mode && roll.force == cases[i].force);
  }
  gh_enemy_counter_roll roll = {0};
  CHECK(!gh_enemy_counter_roll_0020ce04(NULL, size, 7, 0x250, 2, 2, &roll));
  CHECK(!gh_enemy_counter_roll_0020ce04(elf, 51, 7, 0x250, 2, 2, &roll));
  CHECK(!gh_enemy_counter_roll_0020ce04(elf, size, 7, 0x250, 2, 2, NULL));
  /* Truncate the selected word, independently in each real table. */
  CHECK(
      !gh_enemy_counter_roll_0020ce04(elf, (size_t)(outer - elf) + 4 * (7 - 1) + 3, 7, 0x250, 2, 2, &roll));
  CHECK(!gh_enemy_counter_roll_0020ce04(elf, (size_t)(inner - elf) + 3, 0xc, 0x250, 2, 2, &roll));
  uint8_t *bad = malloc(size);
  CHECK(bad);
  memcpy(bad, elf, size);
  const size_t a = (size_t)(outer - elf) + 4 * (7 - 1), b = (size_t)(inner - elf);
  memcpy(bad + a, &(uint32_t){0x20ce38}, 4);
  CHECK(!gh_enemy_counter_roll_0020ce04(bad, size, 7, 0x250, 2, 2, &roll));
  memcpy(bad + a, elf + a, 4);
  memcpy(bad + b, &(uint32_t){0x20cf08}, 4);
  CHECK(!gh_enemy_counter_roll_0020ce04(bad, size, 0xc, 0x250, 2, 2, &roll));
  free(bad);
  puts(
      "PASS 20CE04 real effect tables, selector/rank roll classes, dependency exception and force eligibility; malformed inputs rejected");
  return 0;
}

static int check_enemy_hit_dispatch(const uint8_t *elf, size_t elf_size)
{
  CHECK(!check_default_wait_pair());
  /* Exercise resource selection independently from identity and payment.
   * 20A and 250 share the MD2 labels. 222 used to be read for 20A. */
  uint8_t body[0x17b8] = {0};
  static const struct {
    uint32_t dependency;
    unsigned front, rear, stride;
  } wall_pairs[] = {{0x20a, 0xa30, 0xa50, 8},   {0x250, 0xa30, 0xa50, 8}, {0x222, 0x578, 0x59c, 12},
                    {0x203, 0x578, 0x59c, 12},  {0x226, 0xe74, 0xe94, 8}, {0x224, 0x16d8, 0x16f8, 8},
                    {0x225, 0x12a0, 0x12c0, 8}, {0x200, 0x578, 0x59c, 12}};
  for (size_t i = 0; i < sizeof(wall_pairs) / sizeof(*wall_pairs); ++i) {
    memcpy(body + 0x564, &wall_pairs[i].dependency, 4);
    for (unsigned face = 0; face < 2; ++face) {
      body[0x2f7] = (uint8_t)face;
      const unsigned first = face ? wall_pairs[i].rear : wall_pairs[i].front;
      CHECK(gh_enemy_wall_row(elf, elf_size, body, 0, 0) == first);
      CHECK(gh_enemy_wall_row(elf, elf_size, body, 0, 1) == first + wall_pairs[i].stride);
    }
  }
  CHECK(!gh_enemy_wall_row(elf, elf_size, body, 0x801, 0));
  memcpy(body + 0x564, &(uint32_t){0x279}, 4);
  body[0x2f7] = 0;
  CHECK(gh_enemy_wall_row(elf, elf_size, body, 0, 1) == 0x20bc);
  body[0x54a] = 1;
  CHECK(gh_enemy_wall_row(elf, elf_size, body, 0, 1) == 0x20b4);
  CHECK(!gh_enemy_wall_row(elf, 0, body, 0, 0) && !gh_enemy_wall_row(elf, elf_size, body, 0, 2));
  body[0x2f7] = 2;
  CHECK(!gh_enemy_wall_row(elf, elf_size, body, 0, 0));

  body[0x548] = 100;
  memcpy(body + 0x17b4, &(uint32_t){25}, 4);
  memcpy(body + 0x17ac, &(uint32_t){36}, 4);
  CHECK(gh_enemy_paid_hit_with_extra(body, 25, 10) && !gh_enemy_paid_hit(body, 25));
  CHECK(!gh_enemy_paid_hit_with_extra(body, 25, 9) && !gh_enemy_paid_hit_with_extra(body, 20, 15));
  body[0x54a] = 0;
  CHECK(!gh_enemy_paid_hit_with_extra(body, 25, 10));
  body[0x17ac] = 32;
  CHECK(gh_enemy_paid_hit_with_extra(body, 25, 10) && !gh_enemy_paid_hit(body, 25));
  body[0x17ac] = 24;
  CHECK(gh_enemy_paid_hit(body, 25) && gh_enemy_paid_hit_with_extra(body, 25, UINT32_MAX));
  body[0x17ac] = 101;
  CHECK(!gh_enemy_paid_hit_with_extra(body, 25, UINT32_MAX));
  /* Representative targets from the supplied boot image's 0x4314c0 table. */
  static const struct {
    unsigned effect;
    uint32_t state;
  } cases[] = {{0x19, 0x301},      {0x53, 0xa01}, {0x2e, 0x01000801}, {0x12, 0x701},
               {0x11, 0x01000701}, {0x0d, 0x401}, {0x54, 0x1301},     {0x55, 0x02000301}};
  uint8_t actor[0x550], before[sizeof(actor)];
  for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
    memset(actor, 0xa5, sizeof(actor));
    CHECK(gh_enemy_air_reaction(elf, elf_size, cases[i].effect, actor) == 1);
    CHECK(word(actor + 0x2f4) == cases[i].state);
    if (cases[i].effect == 0x54)
      CHECK(!actor[0x54a] && !actor[0x54b]);
    else
      CHECK(actor[0x54a] == 0xa5 && actor[0x54b] == 0xa5);
  }
  for (unsigned effect = 0x11; effect <= 0x12; ++effect) {
    memset(actor, 0xa5, sizeof(actor));
    memcpy(actor + 0x2f4, &(uint16_t){0x701}, 2);
    memcpy(actor + 0x3ac, &(uint16_t){4}, 2);
    memcpy(before, actor, sizeof(actor));
    CHECK(gh_enemy_air_reaction(elf, elf_size, effect, actor) == 1);
    CHECK(!memcmp(actor, before, sizeof(actor)));
  }
  for (unsigned grounded = 0; grounded < 2; ++grounded) {
    memset(actor, 0, sizeof(actor));
    actor[0x3ac] = grounded ? 8 : 0;
    CHECK(gh_enemy_depleted_reaction(elf, elf_size, 0x2e, actor));
    CHECK(word(actor + 0x2f4) == (grounded ? 0x102u : 2u));
  }
  memset(actor, 0, sizeof(actor));
  CHECK(gh_enemy_depleted_reaction(elf, elf_size, 0x19, actor) && word(actor + 0x2f4) == 0x301);
  CHECK(gh_enemy_depleted_reaction(elf, elf_size, 0x53, actor) && word(actor + 0x2f4) == 0xa01);
  /* Only two of the live dispatch arms take this standing wall path.
   * Test the selector counts independently of the action oracle below. */
  /* Use the extracted tables as an independent oracle. The gain and
   * shift paths diverge for 2D, which grants no Heat but doubles. */
  for (unsigned i = 0; i <= 0x56; i++) {
    const gh_enemy_take_terms terms = gh_enemy_take_terms_0020a3f8(i);
    const unsigned heat = gh_enemy_switch_target(elf, elf_size, 0x430890, 85, i - 1u, 0x20a490);
    const unsigned shift = gh_enemy_switch_target(elf, elf_size, 0x4309f0, 58, i - 0x1cu, 0x20a574);
    const unsigned timer = gh_enemy_switch_target(elf, elf_size, 0x430bd0, 73, i - 0xdu, 0x20a758);
    CHECK(heat == (terms.heat == 0.8f   ? 0x20a424u
                   : terms.heat == 0.6f ? 0x20a438u
                   : terms.heat == 0.4f ? 0x20a44cu
                   : terms.heat == 1.5f ? 0x20a460u
                   : terms.heat == 2    ? 0x20a470u
                   : terms.heat == 3    ? 0x20a480u
                                        : 0x20a490u));
    CHECK(shift == (terms.power_shift ? 0x20a574u : 0x20a578u));
    CHECK(timer == (terms.cooldown == 0x41200000u   ? 0x20a738u
                    : terms.cooldown == 0x41700000u ? 0x20a748u
                                                    : 0x20a758u));
  }
  unsigned voices = 0;
  for (unsigned dep = 0x200; dep < 0x280; dep++)
    voices += gh_enemy_queues_take_voice(dep);
  CHECK(voices == 15 && gh_enemy_queues_take_voice(0x24f) && !gh_enemy_queues_take_voice(0x252));
  unsigned punches = 0, kicks = 0, walls = 0;
  for (unsigned i = 1; i <= 0x55; ++i) {
    const uint32_t target = gh_enemy_live_target(elf, elf_size, i);
    CHECK(target && !gh_enemy_live_target(elf, 0, i));
    punches += target == 0x20bd6c;
    kicks += target == 0x20bee0;
  }
  CHECK(punches == 47 && kicks == 4);
  for (unsigned dep = 0x208; dep < 0x27f; ++dep) {
    const int ray = gh_enemy_needs_wall_ray(elf, elf_size, dep);
    CHECK((ray == 0 || ray == 1) && gh_enemy_needs_wall_ray(elf, 0, dep) < 0);
    walls += ray == 1;
  }
  CHECK(walls == 84 && !gh_enemy_needs_wall_ray(elf, elf_size, 0x27e));
  CHECK(gh_enemy_needs_wall_ray(NULL, 0, 0x207) == 1 && gh_enemy_needs_wall_ray(NULL, 0, 0x27f) == 1);
  CHECK(gh_enemy_live_target(NULL, 0, 0) == 0x20bd6c && gh_enemy_live_target(NULL, 0, 0x56) == 0x20bd6c);
  static const struct {
    unsigned effect, dependency, sequence, stunned;
    uint32_t expected;
  } standing[] = {{7, 0x200, 0, 0, 1},
                  {7, 0x200, 0, 1, 0x101},
                  {0x22, 0x203, 0x100, 0, 0x101},
                  {0x19, 0x20a, 0x800, 0, 0x101},
                  {0x19, 0x20a, 0x900, 0, 0x301},
                  {0x19, 0x203, 0, 1, 0x301},
                  {0x19, 0x20f, 0, 0, 0x301},
                  {0x19, 0x260, 0, 0, 1},
                  {0x19, 0x265, 0, 1, 0x101},
                  {2, 0x20e, 0, 0, 0x101},
                  {5, 0x212, 0, 0, 0x101},
                  {7, 0x20f, 0, 0, 0x04000801u},
                  {0x2d, 0x274, 0x100, 0, 0x04000801u},
                  {0x2d, 0x275, 0, 0, 1},
                  {0x12, 0x203, 0, 0, 0x101},
                  {0x12, 0x203, 0x100, 0, 0x701},
                  {0x12, 0x226, 0, 0, 0x701},
                  {0x12, 0x264, 0x100, 1, 1},
                  {0x11, 0x203, 0, 1, 0x01000701u},
                  {0x16, 0x203, 0, 0, 0x01000201u},
                  {0x15, 0x203, 0, 0, 0x201},
                  {0x12, 0x203, 4, 1, 0x01030701u},
                  {8, 0x203, 0, 0, 0}};
  for (size_t i = 0; i < sizeof(standing) / sizeof(standing[0]); ++i) {
    const unsigned effect = standing[i].effect;
    const uint32_t target = gh_enemy_live_target(elf, elf_size, effect);
    CHECK(gh_enemy_standing_action(target, effect, standing[i].dependency, 0x01030701u,
                                   standing[i].sequence, standing[i].stunned) == standing[i].expected);
  }
  /* Exercise the shared row reader with distinct synthetic offsets.
   * Six pairs belong to both waits, the final three to 6B only. */
  uint8_t waits[0xbcc] = {0};
  for (uint32_t row = 0xb84; row < sizeof(waits); row += 8) {
    const uint32_t pair[] = {row + 16, row + 20};
    memcpy(waits + row, pair, sizeof(pair));
    CHECK(gh_md2_wait_pair(waits, sizeof(waits), pair[0], pair[1], 0) == row);
    CHECK(gh_md2_wait_pair(waits, sizeof(waits), pair[0], pair[1], 1) == (row < 0xbb4 ? row : 0));
    CHECK(!gh_md2_wait_pair(waits, sizeof(waits), pair[0], pair[1] - 8, 0));
    CHECK(!gh_md2_wait_pair(waits, sizeof(waits) - 1, pair[0], pair[1], 0));
  }
  /* A Give selects one of the original grounded labels. The target,
   * not the sender, decides whether to retain, turn, restart or fall through. */
  static const struct {
    unsigned effect, dependency, hp, sequence;
    gh_enemy_ground_result result;
    uint32_t action;
  } grounded[] = {{0x19, 0x200, 1, 8, GH_GROUND_RECOIL, 0},
                  {7, 0x203, 0, 8, GH_GROUND_ACTION, 0x1301},
                  {0x32, 0x203, 1, 8, GH_GROUND_ACTION, 0x1301},
                  {0x12, 0x203, 1, 8, GH_GROUND_ACTION, 0x701},
                  {0x12, 0x203, 1, 12, GH_GROUND_KEEP, 0},
                  {0x11, 0x203, 1, 8, GH_GROUND_ACTION, 0x01000701},
                  {0x16, 0x203, 1, 12, GH_GROUND_KEEP, 0},
                  {0x53, 0x200, 1, 0x208, GH_GROUND_ACTION, 0xa01},
                  {0x14, 0x203, 1, 8, GH_GROUND_ACTION, 0x01000a01},
                  {0x54, 0x203, 1, 8, GH_GROUND_LETHAL, 0x01001301},
                  {0x2b, 0x203, 1, 8, GH_GROUND_ACTION, 0x1301},
                  {8, 0x209, 1, 8, GH_GROUND_CONTINUE, 0},
                  {8, 0x20a, 1, 8, GH_GROUND_RECOIL, 0},
                  {8, 0x20f, 0, 8, GH_GROUND_CONTINUE, 0},
                  {0xa, 0x279, 0, 8, GH_GROUND_ACTION, 0x1301},
                  {0xa, 0x27a, 0, 8, GH_GROUND_CONTINUE, 0},
                  {0x52, 0x200, 1, 8, GH_GROUND_CONTINUE, 0}};
  for (size_t i = 0; i < sizeof(grounded) / sizeof(grounded[0]); ++i) {
    uint32_t action = 0;
    CHECK(gh_enemy_ground_action(elf, elf_size, grounded[i].effect, grounded[i].dependency, grounded[i].hp,
                                 0x01030701, grounded[i].sequence, &action) == grounded[i].result);
    CHECK(action == grounded[i].action);
  }
  uint32_t untouched = 123;
  CHECK(gh_enemy_ground_action(NULL, 0, 0, 0, 0, 0, 0, &untouched) == GH_GROUND_CONTINUE);
  CHECK(gh_enemy_ground_action(NULL, 0, 0x56, 0, 0, 0, 0, &untouched) == GH_GROUND_CONTINUE);
  CHECK(untouched == 123);
  /* Default arms do not access a selector beyond the original range. */
  CHECK(gh_enemy_air_reaction(elf, elf_size, 0, actor) && word(actor+0x2f4)==0x01000801u);
  CHECK(gh_enemy_depleted_reaction(elf, elf_size, 86, actor) && word(actor+0x2f4)==0x301u);
  /* Exercise table decoding without reproducing the dispatch table. */
  for (unsigned effect = 1; effect <= 85; ++effect) {
    memset(actor, 0, sizeof(actor));
    uint32_t grounded_action = 0;
    CHECK(gh_enemy_ground_action(elf, elf_size, effect, 0x20a, 1, 0, 8, &grounded_action) !=
          GH_GROUND_INVALID);
    CHECK(gh_enemy_ground_action(elf, 0, effect, 0x20a, 1, 0, 8, &untouched) == GH_GROUND_INVALID);
    CHECK(untouched == 123);
    const uint32_t airborne = gh_enemy_hit_action(elf,elf_size,effect,actor,1);
    CHECK(airborne && !word(actor + 0x2f4));
    CHECK(gh_enemy_air_reaction(elf, elf_size, effect, actor) && word(actor + 0x2f4) == airborne);
    memset(actor, 0, sizeof(actor));
    const uint32_t depleted = gh_enemy_hit_action(elf,elf_size,effect,actor,0);
    CHECK(depleted && !word(actor + 0x2f4));
    CHECK(gh_enemy_depleted_reaction(elf, elf_size, effect, actor) && word(actor + 0x2f4) == depleted);
  }
  for (unsigned effect = 1; effect <= 85; ++effect) {
    memset(actor, 0xa5, sizeof(actor));
    memcpy(before, actor, sizeof(actor));
    CHECK(!gh_enemy_air_reaction(elf, 0, effect, actor));
    CHECK(!memcmp(actor, before, sizeof(actor)));
    CHECK(!gh_enemy_depleted_reaction(elf, 16, effect, actor));
    CHECK(!memcmp(actor, before, sizeof(actor)));
  }
  return 0;
}

static int check_devil_armored_take_post(void)
{
    gh_game_init_state *init=calloc(1,sizeof(*init));
    CHECK(init);
    for(unsigned mode=0;mode<9;++mode){
        uint8_t actor[GH_EM202_BYTES]={0},player_bytes[0x1600]={0};
        uint8_t body_bytes[0x64]={0},save[0xb0]={0};
        const uint32_t thresholds[5]={100,1000,2000,3000,4000};
        gh_boot_work work={0};
        work.room=0x100;
        memset(init,0,sizeof(*init));
        gh_game_mt_seed_0030f2b0(&init->random,4);
        gh_game_mt expected=init->random;
        uint32_t draw;
        CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
        const unsigned increment=(8u<<(draw&1u))*(mode>=6?1u:3u);
        const gh_game_mt after_stun=expected;
        for(unsigned i=0;i<3;++i)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));

        gh_enemy_entry entry={0};
        entry.b.init=init;
        entry.b.work=&work;
        entry.b.save=(gh_core_save_view){save,sizeof(save)};
        entry.object.view=(gh_title_player_view){.bytes=actor,.size=sizeof(actor),
            .alias_f0=actor+0xb0,.original_vtable214=0x4479c8};
        const gh_title_player_view player={.bytes=player_bytes,.size=sizeof(player_bytes)};
        gh_enemy_hitareas hitareas={0};
        hitareas.units[0].bytes=body_bytes;
        hitareas.units[0].size=sizeof(body_bytes);
        memcpy(actor+0x214,&(uint32_t){0x4479c8},4);
        memcpy(actor+0x2fe,&(uint16_t){0x220},2);
        memcpy(actor+0x564,&(uint32_t){0x220},4);
        memcpy(actor+0x640,&(uint16_t){0xff},2);
        memcpy(actor+0x54a,&(uint16_t){306},2);
        memcpy(actor+0x3ac,&(uint16_t){mode>=6?0:0x100},2);
        memcpy(actor+0x16c0,&(float){123},4);
        memcpy(actor+0x16c4,&(uint32_t){6},4);
        memcpy(actor+0x5b4,&(uint32_t){12},4);
        memcpy(body_bytes+0x20,&(float){1},4);
        if(mode==1||mode==8)memcpy(actor+0x17cc,&(float){1},4);
        if(mode==2)memcpy((uint8_t *)&work+0x590,&(uint32_t){0x800},4);
        if(mode==3)memcpy(actor+0x16d4,&(uint32_t){0x8000},4);
        init->enemies[0x538]=(uint8_t)(mode==4);
        actor[0x538]=(uint8_t)(mode!=4);
        if(mode==5)memcpy(body_bytes+0x24,&(float){NAN},4);
        gh_enemy202_hit_call call={.phase=5,.reacted=1,.effect=mode==6?0x12:0x2e};
        uint32_t frontier=0;
        gh_actor_motion_status status=gh_enemy_devil_take_post_00208be0(&call,&entry,
            &hitareas,&player,(const uint8_t *)thresholds,&frontier);
        if(mode==5){
            CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&frontier==0x271518&&call.phase==9&&
                !memcmp(&init->random,&after_stun,sizeof(after_stun))&&save[0x1c]==46);
            memcpy(body_bytes+0x24,&(float){0},4);
            status=gh_enemy_devil_take_post_00208be0(&call,&entry,&hitareas,&player,
                (const uint8_t *)thresholds,&frontier);
        }
        CHECK(!status&&!frontier&&call.phase==10&&actor[0x17b0]==15&&!word(actor+0x16c0));
        CHECK(save[0x1c]==(mode>=6?24:46)&&!save[0x1d]&&
            word(actor+0x5b4)==12+(mode==1||mode==8?0:increment)&&
            word(actor+0x5b8)==(mode==1||mode==8?0:0x42b40000)&&
            !memcmp(&init->random,&expected,sizeof(expected)));
        CHECK(actor[0x54a]==0x32&&actor[0x54b]==1&&!word(actor+0x17b4));
        if(mode==2||mode==3){
            CHECK(!call.impact.bank&&call.impact.index==0x40&&!call.impact.heat_after_critical);
        }else{
            CHECK(call.impact.bank==0x58&&call.impact.index==(mode==4?0:mode>=6?0x10:0x12)&&
                call.impact.heat_after_critical==(mode<6));
        }
        const gh_enemy202_hit_call completed=call;
        CHECK(!gh_enemy_devil_take_post_00208be0(&call,&entry,&hitareas,&player,
            (const uint8_t *)thresholds,&frontier)&&!memcmp(&call,&completed,sizeof(call))&&
            !memcmp(&init->random,&expected,sizeof(expected))&&save[0x1c]==(mode>=6?24:46));

        gh_enemy202_hit_call unsupported={.phase=5,.reacted=1,.effect=3};
        memcpy(actor+0x3ac,&(uint16_t){0x100},2);
        CHECK(gh_enemy_devil_take_post_00208be0(&unsupported,&entry,&hitareas,&player,
            (const uint8_t *)thresholds,&frontier)==GH_ACTOR_MOTION_UNSUPPORTED&&
            frontier==0x208ec0&&unsupported.phase==5&&
            !memcmp(&init->random,&expected,sizeof(expected))&&save[0x1c]==(mode>=6?24:46));
    }
    free(init);
    puts("PASS Devil ordinary/armored Give2E one dep0220 stun draw even with timer, rank, critical/Heat impact and resumable post-Take");
    return 0;
}


typedef struct {
    gh_actor_model model;
    gh_game_player_factory *factory;
    gh_heap *heap;
    const void *fog;
    gh_player_shared_vector vector;
    gh_player_child_tail child_tail;
    gh_game_player_child *child_publication;
    gh_core_save_view save;
    const uint8_t *elf;
    size_t elf_size;
} player_fixture;

static gh_player_init_status player_model(void *context, gh_game_title_player *player,
    gh_boot_work *work, const gh_bundle_entry *md, const gh_bundle_entry *tm, uint32_t mode,
    int *original, uint32_t *frontier)
{
    player_fixture *p = context;
    gh_actor_model_status status = gh_actor_model_initialize_00149738(&p->model, &player->view,
        work, p->factory->b.pools, md, tm, 0, mode, GH_STATIC_BINARY32_REFERENCE, original);
    *frontier = p->model.frontier;
    return status ? GH_PLAYER_INIT_UNSUPPORTED : GH_PLAYER_INIT_OK;
}

static gh_title_player_status player_child(void *context, gh_game_player_child *child,
    int *original, uint32_t *frontier)
{
    player_fixture *p = context;
    if (!child->model.bound && gh_actor_model_bind_packet_inputs(&child->model, p->heap, p->fog))
        return GH_PLAYER_ARGUMENT;
    gh_title_player_status status = gh_game_player_child_initialize_00100378(child, original);
    if (status == GH_PLAYER_UNSUPPORTED && child->frontier == 0x100420)
        status = gh_game_player_child_finish_00100420(&p->child_tail, child, &p->vector,
            &p->child_publication, p->save, p->elf, p->elf_size, GH_STATIC_BINARY32_REFERENCE, original);
    *frontier = status ? (p->child_tail.frontier ? p->child_tail.frontier : child->frontier) : 0;
    return status;
}

typedef struct {
    const gh_title_player_view *enemy;
    gh_actor_model *model;
    unsigned count;
    uint16_t reaction_program;
} impact_sound_check;

static gh_actor_motion_status impact_sound(void *context,const gh_motion_sound_request *request,
    uint32_t *handle,uint32_t *frontier)
{
    impact_sound_check *proof=context;
    fprintf(stderr,"fixture SE %u bank %d program %x\n",proof->count,request->bank,(uint16_t)request->program);
    if(request->actor->bytes!=proof->enemy->bytes || request->model!=proof->model ||
        request->bank!=1 || request->part || request->other_actor ||
        request->argument7 || request->argument8 ||
        (proof->count==0 ? request->program!=0x2a :
         proof->count==1 ? (uint16_t)request->program!=proof->reaction_program :
         proof->count!=2 || request->program!=0x11))
        return GH_ACTOR_MOTION_ARGUMENT;
    proof->count++;
    *handle=0;
    *frontier=0;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status release_held_effect(void *context,const gh_title_player_view *actor,
    int32_t kind,uint32_t mode,uint32_t *frontier)
{
    unsigned slot=0;
    gh_effect_status result=gh_game_effect_release_00306200(context,actor,kind,mode,frontier,&slot);
    return !result?GH_ACTOR_MOTION_OK:
        result==GH_EFFECT_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE;
}

typedef struct {
    gh_actor_world_queue *queue;
    unsigned fail_secondary,secondary;
} opacity_draw_fixture;

static gh_actor_model_status capture_opacity_draw(void *context,const gh_actor_draw_command *command,
    uint32_t *frontier)
{
    opacity_draw_fixture *fixture=context;
    if(command->kind==GH_ACTOR_DRAW_OPACITY_GEOMETRY&&fixture->fail_secondary){
        fixture->fail_secondary=0;
        *frontier=0x31a650;
        return GH_ACTOR_MODEL_UNSUPPORTED;
    }
    gh_static_transform_frontier transform={0};
    size_t group;
    gh_actor_world_status status=gh_actor_world_queue_append(fixture->queue,command,&group,&transform);
    if(status){
        fprintf(stderr,"opacity queue kind%u node%zu status%u ee=%08x vu=%08x\n",
            command->kind,command->node_index,status,transform.ee_entry,transform.vu_byte_pc);
        *frontier=transform.ee_entry?transform.ee_entry:0x31a650;
        return GH_ACTOR_MODEL_UNSUPPORTED;
    }
    if(command->kind==GH_ACTOR_DRAW_OPACITY_GEOMETRY)fixture->secondary++;
    return GH_ACTOR_MODEL_OK;
}

static int first_waiting_opacity_draw(const gh_enemy_ems_live *waiting,const gh_game_world_light *light,
    const uint8_t *elf,size_t elf_size)
{
    uint32_t pc=0;
    gh_actor_model *model=waiting->model;
    uint8_t *root=model->root.bytes;
    CHECK(root[0x640]==8&&word(root+0x564)==0x200&&model->part_count==30&&root[0x2b1]==9);
    const uint32_t old_flags=word(root+0x250),old_alpha=word(root+0x24c),old_bank=word(root+0x2c0);
    memcpy(root+0x250,&(uint32_t){0x30},4);
    memcpy(root+0x24c,&(uint32_t){0x3f666666},4);
    memcpy(root+0x2c0,&(uint32_t){10},4);
    gh_game_init_state *init=waiting->enemy202->b.entry.init;
    gh_game_pl_camera camera={0};
    CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
    float target[3],eye[3];
    memcpy(target,model->root.alias_f0,12);
    target[1]+=1;
    memcpy(eye,target,12);
    eye[0]+=2;eye[1]+=2;eye[2]+=7;
    memcpy(camera.fields+0x200,target,12);memcpy(camera.fields+0x210,eye,12);
    gh_display_state display;
    CHECK(!gh_display_state_from_elf(&display,elf,elf_size)&&
        !gh_display_static_initialize_002a48a8(&display,1,0xffff));
    const gh_camera_projection_display projection={&display.screen_width,&display.screen_height_bits,
        &display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
    CHECK(!gh_game_camera_project_00138740(&camera,&projection,&pc)&&!pc);
    gh_actor_light_globals globals={0};
    gh_player_shared_vector pivot={0};
    CHECK(!gh_actor_light_globals_from_elf(&globals,elf,elf_size)&&
        !gh_player_shared_vector_from_elf(&pivot,elf,elf_size));
    gh_stage_textures *textures=NULL;
    opacity_draw_fixture fixture={.fail_secondary=1};
    CHECK(!gh_stage_textures_create(&textures)&&!gh_actor_world_queue_create(&fixture.queue));
    const gh_actor_draw_bindings bindings={.camera=&camera,.light=light,
        .policy=GH_STATIC_BINARY32_REFERENCE,.textures=textures,.emit=capture_opacity_draw,
        .emit_context=&fixture,.light_globals=&globals,.pivot_owner=&pivot};
    gh_actor_draw_call draw={0};
    gh_actor_model_status status=gh_actor_model_draw_0014ac90(&draw,model,20,0,&bindings,&pc);
    if(status!=GH_ACTOR_MODEL_UNSUPPORTED||pc!=0x31a650||draw.phase!=12)
        fprintf(stderr,"opacity draw prefix status%u pc=%08x phase%u node%zu groups%zu\n",
            status,pc,draw.phase,draw.node_index,gh_actor_world_queue_count(fixture.queue));
    CHECK(status==GH_ACTOR_MODEL_UNSUPPORTED&&pc==0x31a650&&draw.phase==12&&!fixture.secondary);
    const size_t prefix=gh_actor_world_queue_count(fixture.queue);
    CHECK(prefix>1);
    gh_actor_world_group command;
    CHECK(!gh_actor_world_queue_group_at(fixture.queue,prefix-1,&command)&&
        command.command.kind==GH_ACTOR_DRAW_OPACITY_FRAME&&command.command.frame==0x00080070u&&
        !command.packets);
    status=gh_actor_model_draw_0014ac90(&draw,model,20,0,&bindings,&pc);
    if(status)fprintf(stderr,"opacity draw resume status%u pc=%08x phase%u node%zu\n",
        status,pc,draw.phase,draw.node_index);
    CHECK(!status&&!pc&&draw.complete&&fixture.secondary>0);
    const size_t count=gh_actor_world_queue_count(fixture.queue);
    CHECK(count==prefix+fixture.secondary+1);
    unsigned secondary_packets=0;
    for(size_t i=prefix;i+1<count;i++){
        CHECK(!gh_actor_world_queue_group_at(fixture.queue,i,&command)&&command.packets>0&&
            command.command.kind==GH_ACTOR_DRAW_OPACITY_GEOMETRY&&command.command.selected_program==2&&
            command.command.test==0x507fdu&&command.command.frame==UINT64_C(0xffffffff00080070)&&
            command.command.inputs.fog==255&&command.command.inputs.normal_light[7]==255);
        secondary_packets+=(unsigned)command.packets;
    }
    CHECK(!gh_actor_world_queue_group_at(fixture.queue,count-1,&command)&&!command.packets&&
        command.command.kind==GH_ACTOR_DRAW_OPACITY_SETUP&&command.command.object&&
        command.command.frame==UINT64_C(0xffffffff00080070)&&command.command.test==0x507fdu&&
        command.command.tex1==UINT64_C(0xffffff3800000360)&&command.command.alpha==UINT64_C(0x8000000044));
    printf("PASS actual R100 stamp8 opacity ordering and resume, %u secondary nodes, %u batches\n",
        fixture.secondary,secondary_packets);
    gh_actor_world_queue_destroy(fixture.queue);

    memcpy(root+0x250,&old_flags,4);memcpy(root+0x24c,&old_alpha,4);memcpy(root+0x2c0,&old_bank,4);
    return 0;
}

typedef struct {
    gh_enemy_ems *enemies;
    gh_game_player_factory *player;
    gh_game_player_child *child;
    uint32_t fail_handle;
    unsigned fail_at, resolves;
} camera_target_fixture;

static gh_player_target_status resolve_camera_target(void *context,uint32_t handle,
    gh_title_player_view *out,uint32_t *frontier)
{
    camera_target_fixture *fixture=context;
    if(frontier)*frontier=0;
    if(handle==fixture->fail_handle&&++fixture->resolves==fixture->fail_at){
        if(frontier)*frontier=0x291010;
        return GH_PLAYER_TARGET_UNSUPPORTED;
    }
    const gh_title_player_view *player=NULL;
    if(!gh_game_player_factory_scalar_view(fixture->player,handle,&player)){
        *out=*player;
        return GH_PLAYER_TARGET_OK;
    }
    if(fixture->child->handle==handle&&fixture->child->complete){
        void *registered=NULL;
        if(gh_room_object_lookup(fixture->child->b.pools,handle,GH_ROOM_OBJECT_PLAYER_CHILD,
            &fixture->child->object,&registered)||registered!=&fixture->child->object)
            return GH_PLAYER_TARGET_ARGUMENT;
        *out=fixture->child->object.view;
        return GH_PLAYER_TARGET_OK;
    }
    gh_enemy_ems_live live={0};
    if(gh_enemy_ems_live_at(fixture->enemies,handle,&live)||!live.actor)
        return GH_PLAYER_TARGET_ARGUMENT;
    *out=live.actor->view;
    return GH_PLAYER_TARGET_OK;
}

static int camera_target_00139ff8(gh_enemy_ems *owner,const gh_enemy_actor_bindings *binding,
    gh_game_player_factory *factory,gh_game_player_child *child,
    gh_game_title_player *player,gh_actor_model *model,
    gh_game_title_player *enemy,const uint8_t *elf,size_t elf_size)
{
    uint32_t frontier=0,handle=0;
    CHECK(!gh_enemy_ems_handle_for_actor(owner,enemy,&handle)&&handle);
    CHECK(enemy->view.original_vtable214==0x4479c8);
    const uint8_t *descriptor=elf+(0x4479c8u+0x68u-0xff000u);
    CHECK(!word(descriptor)&&word(descriptor+4)==0x275978u);
    gh_boot_work *work=binding->entry.work;
    const gh_boot_work prior_work=*work;
    work->phase569=1;
    work->canonical_rate574=0.5f;
    CHECK(!gh_frame_rate_policy(work)&&word((const uint8_t*)work+0x564)==1);
    uint8_t *p=player->view.bytes;
    float origin[3],prior_enemy[3],target[3];
    memcpy(origin,player->view.alias_f0,12);
    memcpy(prior_enemy,enemy->view.alias_f0,12);
    memcpy(target,origin,12);
    target[0]+=0.5f;
    target[1]+=2.75f;
    memcpy(enemy->view.alias_f0,target,12);
    uint32_t target_flags=word(enemy->view.bytes+0x250);
    CHECK(!(target_flags&0xe0000000u));
    const gh_actor_part *part0=NULL;
    CHECK(!gh_actor_model_part_at(model,0,&part0)&&part0);
    float prior_part_y,part_y=origin[1]+0.9f;
    memcpy(&prior_part_y,part0->alias_f0+4,4);
    memcpy(part0->alias_f0+4,&part_y,4);
    const uint32_t player_state=word(p+0x2f4),player_flags=word(p+0x15f4);
    const uint32_t old_target=word(p+0x640),old_focus=word(p+0x690);
    memcpy(p+0x2f4,&(uint32_t){0x00001100},4);
    memcpy(p+0x15f4,&(uint32_t){0},4);
    memcpy(p+0x640,&handle,4);
    memcpy(p+0x690,&handle,4);
    gh_game_init_state *init=binding->entry.init;
    gh_game_pl_camera camera={0};
    gh_camera_follow follow={0};
    CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
    CHECK(!gh_game_camera_bind_default_00139db8(&follow,&camera,init,&player->view,
        work,elf,elf_size,&frontier));
    memcpy(camera.fields+0x518,&(uint32_t){0},4);
    memcpy(camera.fields+0x51c,&(uint32_t){0},4);
    CHECK(gh_game_camera_follow_00139ff8(&follow,binding->actors,NULL,NULL,&frontier)==GH_CAMERA_UNSUPPORTED&&
        frontier==0x13a3c0&&follow.stage==6);
    gh_camera_envelope envelope={0};
    CHECK(!gh_game_camera_envelope_from_elf(&envelope,elf,elf_size,&frontier) &&
        !gh_game_camera_envelope_bind_model(&envelope,model));
    camera_target_fixture fixture={.enemies=owner,.player=factory,.child=child,
        .fail_handle=handle,.fail_at=2};
    const gh_player_target_bindings targets={.pools=binding->entry.pools,.actors=binding->actors,
        .player=&player->view,.resolve=resolve_camera_target,.context=&fixture,.elf=elf,.elf_bytes=elf_size};
    gh_frame_random random={.policy=GH_FRAME_CHOP_REFERENCE,.auxiliary_word=0x12345678u};
    gh_frame_random expected=random;
    uint8_t draw;
    CHECK(!gh_frame_random_byte_0031cef8(&expected,&draw));
    CHECK(gh_game_camera_finish_follow_target_00139c88(&envelope,&follow,&targets,init,&random,&frontier)==
        GH_CAMERA_UNSUPPORTED&&frontier==0x291010&&envelope.stage==3&&follow.stage==6);
    CHECK(fixture.resolves==2&&random.auxiliary_word==expected.auxiliary_word&&
        envelope.mode==(draw&1u)&&word(camera.fields+0x51c)==15);
    float height;
    memcpy(&height,camera.fields+0x510,4);
    CHECK(fabsf(height-1.375f)<0.00001f&&!memcmp(enemy->view.bytes+0x1680,target,12));
    gh_camera_status status=gh_game_camera_finish_follow_target_00139c88(&envelope,&follow,&targets,
        init,&random,&frontier);
    if(status)fprintf(stderr,"positive camera status%d pc=%08x stage%u\n",status,frontier,envelope.stage);
    CHECK(!status&&!frontier&&!envelope.stage&&!follow.stage&&envelope.mode==1&&
        word(camera.fields+0x51c)==14&&random.auxiliary_word==expected.auxiliary_word);
    printf("PASS actual R100 half-rate active target camera, height %.3f, mode %u, held Rnd across retry\n",
        height,envelope.mode);
    memcpy(enemy->view.alias_f0,prior_enemy,12);
    memcpy(part0->alias_f0+4,&prior_part_y,4);
    memcpy(p+0x2f4,&player_state,4);
    memcpy(p+0x15f4,&player_flags,4);
    memcpy(p+0x640,&old_target,4);
    memcpy(p+0x690,&old_focus,4);
    *work=prior_work;
    return 0;
}

typedef struct {
    const gh_motion_sound_request *pending[2];
    const gh_title_player_view *actor;
    unsigned attempts[2];
    unsigned sequence_count,turn_sound_count;
} scenery_sound_check;

static gh_actor_motion_status scenery_sound(void *context,const gh_motion_sound_request *request,
    uint32_t *handle,uint32_t *frontier)
{
    scenery_sound_check *proof=context;
    if(request->bank==0 && (request->program==0x8d || request->program==0xaa) &&
        request->actor->bytes==proof->actor->bytes && request->model &&
        !request->part && !request->other_actor && !request->argument7 && !request->argument8){
        if(request->program==0x8d)proof->turn_sound_count++;
        else proof->sequence_count++;
        *handle=1;
        *frontier=0;
        return GH_ACTOR_MOTION_OK;
    }
    if(request->actor!=proof->actor || !request->model ||
        (request->bank!=0&&request->bank!=1) ||
        request->program!=(request->bank?0:10) || request->part || request->other_actor ||
        request->argument7 || request->argument8)
        return GH_ACTOR_MOTION_ARGUMENT;
    const unsigned bank=(unsigned)request->bank;
    if(!proof->attempts[bank]++){
        proof->pending[bank]=request;
        *frontier=0x2cba48;
        return GH_ACTOR_MOTION_CALLEE;
    }
    if(request!=proof->pending[bank])return GH_ACTOR_MOTION_ARGUMENT;
    *handle=1;
    *frontier=0;
    return GH_ACTOR_MOTION_OK;
}

typedef struct {const gh_actor_model *model;const gh_title_player_view *actor;const gh_motion_sound_request *pending;unsigned calls;} scenery_counter_cue_check;
static gh_actor_motion_status scenery_counter_cue(void *opaque,const gh_motion_sound_request *r,uint32_t *handle,uint32_t *pc)
{
 scenery_counter_cue_check *p=opaque;
 if(r->model!=p->model||r->actor!=p->actor||r->bank||r->program!=0x7c||r->part||r->other_actor||r->argument7||r->argument8)return GH_ACTOR_MOTION_ARGUMENT;
 if(!p->calls++){p->pending=r;*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 if(r!=p->pending)return GH_ACTOR_MOTION_ARGUMENT;*handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
}
static int check_registered_scenery_counter(gh_enemy_actor *enemy,const gh_title_player_view *player,
 gh_om_object *source,const void *elf,size_t elf_size)
{
 uint8_t *e=enemy->entry.object.view.bytes;gh_hitarea_object *body=&enemy->hitareas.units[0];gh_game_init_state *init=enemy->entry.b.init;
 uint8_t *saved=malloc(enemy->entry.object.view.size);CHECK(saved);memcpy(saved,e,enemy->entry.object.view.size);
 uint8_t hit[0x64],heat[sizeof(init->heat)];memcpy(hit,body->bytes,sizeof(hit));memcpy(heat,init->heat,sizeof(heat));
 const gh_game_mt rng=init->random;gh_actor_model *model=&enemy->entry.initialize.model.model,*identity=model->native_identity;
 const gh_motion_sound_consumer sound=enemy->motion.motion.b.sound;void *sound_context=enemy->motion.motion.b.sound_context;
 const void *boot=enemy->entry.b.boot_elf;const size_t boot_size=enemy->entry.b.boot_elf_bytes;
 const uint8_t registered=source->registered;const uint32_t source_vtable=source->view.original_vtable214;
 float source_position[3];memcpy(source_position,source->view.alias_f0,12);
 enemy->entry.b.boot_elf=elf;enemy->entry.b.boot_elf_bytes=elf_size;
 for(unsigned test=0;test<9;++test){
  memcpy(e,saved,enemy->entry.object.view.size);memcpy(body->bytes,hit,sizeof(hit));memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
  model->native_identity=identity;source->registered=registered;source->view.original_vtable214=source_vtable;
  memcpy(source->view.alias_f0,source_position,12);memcpy(source->view.bytes+0x214,&source_vtable,4);
  memcpy(e+0x2f4,&(uint32_t){0x01016900},4);memcpy(e+0x548,&(uint32_t){0x004a004a},4);
  memset(e+0x54c,0,4);memset(e+0x3ac,0,2);memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);
  memcpy(e+0x16d0,&(uint32_t){0x24202402},4);memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
  const uint32_t timer=test==1?0xbf217f40u:test==2?0x40a00000u:0;
  memcpy(e+0x173c,&timer,4);memset(e+0x104,0,4);memcpy(e+0x760,&(float){test==4?2.0f:0.1f},4);
  float position[3];memcpy(position,source_position,12);position[2]+=test==3?1.0f:-1.0f;
  memcpy(enemy->entry.object.view.alias_f0,position,12);
  if(test==5)source->registered=0;if(test==6)model->native_identity=NULL;
  if(test==7)memcpy(body->bytes+0x60,&(uint32_t){1},4);if(test==8)memset(source->view.bytes+0x214,0,4);
  scenery_counter_cue_check cue={model,&enemy->entry.object.view,NULL,0};
  enemy->motion.motion.b.sound=scenery_counter_cue;enemy->motion.motion.b.sound_context=&cue;
  gh_game_mt_seed_0030f2b0(&init->random,77);gh_game_mt expected=init->random;
  gh_enemy202_hit_call call={0};uint32_t pc=0;gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,player,1,&pc);
  if(test>=5){CHECK(status&&!cue.calls&&word(e+0x2f4)==0x01016900&&!memcmp(&expected,&init->random,sizeof(expected)));continue;}
  if(test==2){
   uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(status&&pc==0x2cba48&&call.phase==33&&cue.calls==1&&word(e+0x2f4)==0x01006900&&(word(e+0x548)>>16)==74&&word(e+0x173c)==timer&&!memcmp(&expected,&init->random,sizeof(expected)));
   memcpy(e+0x54a,&(uint16_t){73},2);memcpy(e+0x17ac,&(uint32_t){1},4);
   position[2]+=2;memcpy(source->view.alias_f0,position,12);
   source->registered=0;
   CHECK(gh_enemy202_hit_0020a178(&call,enemy,player,1,&pc)&&pc==0x20a178&&call.phase==33&&cue.calls==1&&
     (word(e+0x548)>>16)==73&&word(e+0x17ac)==1&&!memcmp(&expected,&init->random,sizeof(expected)));
   source->registered=registered;
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!gh_enemy202_hit_0020a178(&call,enemy,player,1,&pc)&&call.phase==5&&cue.calls==2&&(word(e+0x548)>>16)==73&&word(e+0x17ac)==1&&word(e+0x173c)==timer&&!memcmp(&expected,&init->random,sizeof(expected)));
  }else{
   if(test==3||test==4){uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));}
   if(status)fprintf(stderr,"scenery counter case%u status%d pc%08X phase%u state%08X\n",test,status,pc,call.phase,word(e+0x2f4));
   CHECK(!status&&!pc&&call.phase==5&&call.reacted&&word(e+0x2f4)==(test==3||test==4?0x1101u:0x6f00u)&&(word(e+0x548)>>16)==74&&word(e+0x173c)==timer&&!cue.calls&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
  const uint32_t hp=word(e+0x548),state=word(e+0x2f4);const gh_game_mt after=init->random;
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,player,1,&pc)&&word(e+0x548)==hp&&word(e+0x2f4)==state&&!memcmp(&after,&init->random,sizeof(after)));
 }
 memcpy(e,saved,enemy->entry.object.view.size);memcpy(body->bytes,hit,sizeof(hit));memcpy(init->heat,heat,sizeof(heat));init->random=rng;model->native_identity=identity;
 source->registered=registered;source->view.original_vtable214=source_vtable;memcpy(source->view.bytes+0x214,&source_vtable,4);memcpy(source->view.alias_f0,source_position,12);
 enemy->motion.motion.b.sound=sound;enemy->motion.motion.b.sound_context=sound_context;enemy->entry.b.boot_elf=boot;enemy->entry.b.boot_elf_bytes=boot_size;
 free(saved);puts("PASS registered OM303 zero-power counter: expired6F/noMT, positive timer one+oneMT and paused refund once, rear/face ordinary recoil, forged source/receiver/payload rejected before counter effects");return 0;
}

static int west_boosted_scenery_impact(gh_enemy_actor *enemy,const gh_title_player_view *player,
    gh_title_player_view *source)
{
    uint8_t *actor=enemy->entry.object.view.bytes;
    gh_game_init_state *init=enemy->entry.b.init;
    gh_hitarea_object *body=&enemy->hitareas.units[0];
    uint8_t saved[0x1944],take[16];
    memcpy(saved,actor,sizeof(saved));memcpy(take,body->bytes+0x40,sizeof(take));
    const gh_game_mt random=init->random;
    const uint8_t heat=init->heat[0x10];
    const uint32_t boost=word(player->bytes+0x5fc),manager=word(init->enemies+0x514);
    const uint32_t work590=word((const uint8_t *)enemy->entry.b.work+0x590);
    const uint32_t request_dependency=enemy->entry.request.dependency_kind;
    const uint32_t source_vtable=source->original_vtable214,source_raw214=word(source->bytes+0x214);
    const uint32_t take_flags=word(body->bytes+0x60);
    const uint16_t source_kind=(uint16_t)(word(source->bytes+0x2fc)>>16);
    CHECK(source_kind==0x303&&source_vtable==0x423230&&source_raw214==source_vtable);
    for(unsigned receiver=0;receiver<2;++receiver)for(unsigned mode=0;mode<(receiver?20u:18u);++mode){
        memcpy(actor,saved,sizeof(saved));memcpy(body->bytes+0x40,take,sizeof(take));
        init->random=random;init->heat[0x10]=(uint8_t)(mode==3||mode==4||mode>=18);
        memcpy(body->bytes+0x60,&take_flags,4);
        memcpy(init->enemies+0x514,&(uint32_t){mode==17?1:0},4);
        memcpy(player->bytes+0x5fc,&(uint32_t){mode==1?600:mode==2?1:mode==4||mode==16||mode>=18?0:receiver?562:591},4);
        memcpy(actor+0x54a,&(uint16_t){receiver?74:14},2);
        memcpy(actor+0x2f4,&(uint32_t){mode==13?0x00011101:0x1101},4);
        enemy->entry.request.dependency_kind=mode==8?0x201:receiver?0x200:0x203;
        memcpy(actor+0x564,&enemy->entry.request.dependency_kind,4);
        memcpy(actor+0x640,&(uint16_t){mode==7?9:receiver?10:11},2);
        actor[0x1650]=mode==9?4:5;
        memcpy(actor+0x16c4,&(uint32_t){mode==10?5:6},4);
        memcpy(actor+0x3ac,&(uint16_t){mode==5||mode==6?0x100:0},2);
        if(receiver)memcpy(actor+0x16d0,&(uint32_t){0x04000500},4);
        memcpy(actor+0x16d4,&(uint32_t){0x08000000},4);
        memcpy((uint8_t *)enemy->entry.b.work+0x590,&(uint32_t){mode==6?work590|0x800u:work590&~0x800u},4);
        source->original_vtable214=mode==11?0x423338:source_vtable;
        memcpy(source->bytes+0x214,&source_raw214,4);
        memcpy(source->bytes+0x2fe,&(uint16_t){mode==14?0x304:source_kind},2);
        if(mode==14){source->original_vtable214=0x423338;memcpy(source->bytes+0x214,&(uint32_t){0x423338},4);}
        if(mode==12)memcpy(body->bytes+0x4c,&(uint32_t){1},4);
        if(mode==15)memcpy(body->bytes+0x40,&(uint32_t){0},4);
        if(mode==18)memcpy(body->bytes+0x44,&(uint16_t){1},2);
        if(mode==19)memcpy(body->bytes+0x60,&(uint32_t){1},4);
        gh_enemy202_hit_call call={.phase=9,.effect=0x2e};uint32_t pc;
        const gh_game_mt before=init->random;
        gh_actor_motion_status status=gh_enemy202_impact_00271810(&call,enemy,player,&pc);
        if(receiver&&(mode==5||mode==6)){
            CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x271cf8&&call.phase==9&&
                !memcmp(&before,&init->random,sizeof(before)));
        }else if((mode>=7&&mode<=15)||(receiver&&mode==3)||mode>=18){
            CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x271810&&call.phase==9&&
                !memcmp(&before,&init->random,sizeof(before)));
        }else if(mode==17){
            CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x271df4&&call.phase==9&&
                !memcmp(&before,&init->random,sizeof(before)));
        }else{
            gh_game_mt expected=before;uint32_t ignored;
            for(unsigned i=0;i<3;++i)CHECK(!gh_game_mt_next_0030f348(&expected,&ignored));
            CHECK(!status&&!pc&&call.phase==10&&(word(actor+0x548)>>16)==(receiver?74:14)&&
                call.impact.bank==(mode==5||mode==16?0x58:0)&&
                call.impact.index==(mode==5?0x12:mode==16?0x10:0x40)&&
                call.impact.heat_after_critical==(mode==5)&&call.impact.scale==1&&call.impact.mode==-1&&
                !memcmp(&expected,&init->random,sizeof(expected)));
            const gh_enemy202_hit_call completed=call;
            CHECK(!gh_enemy202_impact_00271810(&call,enemy,player,&pc)&&
                !memcmp(&call,&completed,sizeof(call))&&!memcmp(&expected,&init->random,sizeof(expected)));
        }
    }
    memcpy(actor,saved,sizeof(saved));memcpy(body->bytes+0x40,take,sizeof(take));
    init->random=random;init->heat[0x10]=heat;memcpy(body->bytes+0x60,&take_flags,4);
    memcpy(player->bytes+0x5fc,&boost,4);memcpy(init->enemies+0x514,&manager,4);
    memcpy((uint8_t *)enemy->entry.b.work+0x590,&work590,4);
    enemy->entry.request.dependency_kind=request_dependency;
    source->original_vtable214=source_vtable;memcpy(source->bytes+0x214,&source_raw214,4);
    memcpy(source->bytes+0x2fe,&source_kind,2);
    puts("PASS 38 cases actual stamp10/stamp11 OM303 Give2E/0 boost562/591 and stamp10 Heat1 impact, scoped identity/critical/request flags, three draws and retry");
    return 0;
}

/* Collision resolution and the original 20A178 reaction have already
 * run against the placed OM303. Verify the following unmanaged Heat arm. */
static int pursuit_heat_impact(gh_enemy_actor *enemy,const gh_title_player_view *player,
    gh_om_object *source,gh_enemy202_hit_call hit)
{
    gh_game_init_state *init=enemy->entry.b.init;
    uint8_t *actor=enemy->entry.object.view.bytes;
    const uint32_t flags=word(player->bytes+0x15f4),boost=word(player->bytes+0x5fc);
    const uint32_t manager=word(init->enemies+0x514);
    const uint8_t heat=init->heat[0x10];
    const gh_game_mt before=init->random;
    const uint32_t home=word(actor+0x16c4),hp=word(actor+0x548)>>16;
    CHECK(hit.reacted&&hit.phase==5&&hit.effect==0x2e&&word(actor+0x17ac)==hp&&!word(actor+0x17b4));
    CHECK(hp==(enemy->entry.request.dependency_kind==0x200?59u:74u));
    hit.phase=9;
    init->heat[0x10]=1;
    memset(init->enemies+0x514,0,4);memset(player->bytes+0x5fc,0,4);
    memcpy(player->bytes+0x15f4,&(uint32_t){flags|0x10u},4);
    memcpy(actor+0x16c4,&(uint32_t){1},4);
    uint32_t pc;
    for(unsigned bad=0;bad<7;bad++){
        gh_enemy202_hit_call denied=hit;
        if(!bad)source->resource.source.generation++;
        if(bad==1)enemy->entry.resource.source.generation++;
        if(bad==2)memcpy(actor+0x17ac,&(uint32_t){hp-1},4);
        if(bad==3)memcpy(actor+0x17b4,&(uint32_t){1},4);
        if(bad==4)denied.reacted=0;
        if(bad==5)memcpy(actor+0x16c4,&(uint32_t){5},4);
        if(bad==6)source->registered=0;
        CHECK(gh_enemy202_impact_00271810(&denied,enemy,player,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&
            pc==0x271810&&denied.phase==9&&!memcmp(&before,&init->random,sizeof(before)));
        if(!bad)source->resource.source.generation--;
        if(bad==1)enemy->entry.resource.source.generation--;
        memcpy(actor+0x17ac,&hp,4);memset(actor+0x17b4,0,4);
        memcpy(actor+0x16c4,&(uint32_t){1},4);source->registered=1;
    }
    gh_game_mt expected=before;uint32_t ignored;
    for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&ignored));
    CHECK(!gh_enemy202_impact_00271810(&hit,enemy,player,&pc)&&!pc&&hit.phase==10&&
        !hit.impact.bank&&hit.impact.index==0x40&&hit.impact.scale==1&&hit.impact.mode==-1&&
        !hit.impact.heat_after_critical&&!memcmp(&expected,&init->random,sizeof(expected)));
    CHECK(!gh_enemy202_impact_00271810(&hit,enemy,player,&pc)&&!pc&&hit.phase==10&&
        (word(actor+0x548)>>16)==hp&&!memcmp(&expected,&init->random,sizeof(expected)));
    memcpy(actor+0x16c4,&home,4);
    init->heat[0x10]=heat;init->random=before;
    memcpy(init->enemies+0x514,&manager,4);memcpy(player->bytes+0x5fc,&boost,4);
    memcpy(player->bytes+0x15f4,&flags,4);
    printf("PASS registered MD%u pursuit OM303 active Heat at HP%u, CORE40 once, 3 draws, 7 invalid contacts rejected\n",
        (unsigned)enemy->entry.initialize.model.occurrence,(unsigned)hp);
    return 0;
}

static int scenery_contact(const gh_bundle *room_bundle,unsigned kind,
    const gh_room_state *room, const gh_enemy_actor_bindings *b,
    gh_enemy_actor *waiting, const gh_title_player_view *player,
    const gh_hitarea_frame_bindings *ledger_bindings, gh_hitarea_frame *ledger,
    const gh_effect_create_bindings *effects,const gh_scene_nearcheck *navigation,
    const gh_object_opacity_environment *opacity)
{
    int original;
    gh_bundle_entry oms;
    gh_om_scene_placements placements={0};
    CHECK(!gh_bundle_find(room_bundle,"OMS",0,&oms));
    CHECK(gh_om_scene_bind_001c3cb8(&placements,&oms,&original)==GH_PLACE_UNSUPPORTED);
    gh_om_placement_record source_row;
    uint8_t *actor=waiting->entry.object.view.bytes;
    const int active_scenery=kind==0x303 && actor[0x640]==11;
    const int selector8_scenery=kind==0x303 && actor[0x640]==10;
    const gh_hitarea_object *body=&waiting->hitareas.units[0];
    float origin[3];
    memcpy(origin,waiting->entry.object.view.alias_f0,12);
    float nearest=1000000;
    unsigned row_index=0;
    for (unsigned i=kind==0x303?3:8;i<(kind==0x303?8:18);++i) {
        gh_om_placement_record row;
        float xyz[3];
        CHECK(!gh_om_scene_record_at(&placements,i,&row) && row.type==kind);
        memcpy(xyz,row.bytes,12);
        float dx=xyz[0]-origin[0], dz=xyz[2]-origin[2];
        float distance=dx*dx+dz*dz;
        if(distance<nearest){nearest=distance;source_row=row;row_index=i;}
    }
    if (active_scenery||selector8_scenery)
        CHECK(row_index==5 && nearest<4);
    else if (kind==0x303)
        CHECK(row_index==6 && nearest<9);
    else
        CHECK(row_index && nearest<4);
    gh_om_initializer_bindings initializer={.work=b->entry.work,.packet_heap=b->entry.packet_heap,
        .fog_rgb=b->entry.fog_rgb,.init=b->entry.init,.shapes=&b->shapes,.player=player};
    uint8_t serial=0;
    gh_object_resource_bindings resources={0};
    gh_om_factory_bindings bindings={.pools=b->entry.pools,.work=b->entry.work,.room_state=room,
        .objects=b->entry.global_objects,.room_objects=b->entry.room_objects,
        .factory_serial=&serial,.resources=&resources,.initializer=&initializer};
    gh_om_factory factory={0};
    CHECK(!gh_om_factory_bind(&factory,&bindings,1));
    gh_scene_placement_status created=gh_om_factory_create_record(&factory,&source_row,&original);
    if(created)fprintf(stderr,"OM%03x row%u init status=%d pc=%08x\n",kind,row_index,created,factory.frontier);
    CHECK(!created && original && factory.count==1);
    gh_om_object *source=&factory.objects[0];
    gh_om303_state *om=(gh_om303_state *)source->initialization;
    CHECK(om->sphere_created && source->view.original_vtable214==(kind==0x303?0x423230u:0x423338u));
    gh_hitarea_object *give=&om->sphere_unit;
    CHECK(give->group==1 && give->bytes[0x46]==0x2e);
    const uint8_t *give_node;
    gh_collision_pair_shape give_shape;
    CHECK(!gh_hitarea_node_at(give,0,&give_node,&give_shape) &&
        word(give_shape.record+0x1f0)==(kind==0x303?0x40400000u:0x3f800000u));

    uint32_t frontier;
    /* The intact OM304 Give is inactive after Init. This fixture tests its
     * active contact, entered through original SetDamageCollActive for both
     * OM304 and OM303, independently of either initializer's default state. */
    const uint32_t give_flags=word(give_shape.record),give_class=word(give_shape.record+0x10);
    if(kind==0x304)CHECK(!(give_flags&2u));
    CHECK(!gh_hitarea_object_set_active_001fd668(give,1,&frontier)&&!frontier&&
        word(give_shape.record)==(give_flags|2u)&&word(give_shape.record+0x10)==give_class);
    CHECK(!gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&frontier));
    gh_hitarea_status hit=gh_hitarea_frame_resume_bound_001fdfd8(b->entry.init,b->entry.work,1,
        GH_STATIC_BINARY32_REFERENCE,ledger,ledger_bindings,&frontier);
    const gh_title_player_view *resolved;
    if(hit || body->bytes[0x46]!=0x2e)
        fprintf(stderr,"OM%03x row%u distance=%f hit status=%d pc=%08x body=%02x flags=%08x\n",
            kind,row_index,(double)nearest,hit,frontier,body->bytes[0x46],word(body->bytes+0x60));
    CHECK(!hit && !frontier && !gh_hitarea_object_last_hit_actor(body,&resolved) &&
        resolved==&source->view && word(body->bytes+0x44)==0x002e0000 &&
        word(body->bytes+0x40)==UINT32_MAX && !word(body->bytes+0x4c));

    uint8_t actor_before[0x1944];
    memcpy(actor_before,actor,sizeof(actor_before));
    gh_game_mt rng=b->entry.init->random, expected=rng;
    uint32_t ignored;
    if(selector8_scenery){
        /* Actual title-load tick1897 used R100 stamp10 and OM303 row5. */
        CHECK(word(actor+0x564)==0x200 && actor[0x17bc]==1);
        memcpy(actor+0x2f4,&(uint32_t){0x01010800},4);
        memcpy(actor+0x3ac,&(uint16_t){0},2);
        memcpy(actor+0x16d0,&(uint32_t){0x04000000},4);
        memcpy(actor+0x16d4,&(uint32_t){1},4);
        memcpy(actor+0x54a,&(uint16_t){59},2);
        memcpy(actor+0x54c,&(uint32_t){0},4);
        CHECK(!gh_game_mt_next_0030f348(&expected,&ignored));
        gh_enemy202_hit_call call={0};
        CHECK(!gh_enemy202_hit_0020a178(&call,waiting,player,1,&frontier)&&!frontier&&
            call.reacted&&call.phase==5&&word(actor+0x2f4)==0x00001101&&
            (word(actor+0x548)>>16)==59&&word(actor+0x54c)==0x41700000&&
            !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
        CHECK(!gh_enemy202_hit_0020a178(&call,waiting,player,1,&frontier)&&
            !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
        CHECK(!pursuit_heat_impact(waiting,player,source,call));
        memcpy(actor,actor_before,sizeof(actor_before));
        b->entry.init->random=rng;
        CHECK(!gh_om_factory_release(&factory));
        CHECK(!gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&frontier));
        CHECK(!gh_hitarea_frame_resume_bound_001fdfd8(b->entry.init,b->entry.work,1,
            GH_STATIC_BINARY32_REFERENCE,ledger,ledger_bindings,&frontier));
        puts("PASS actual R100 stamp10 OM303 row5 contact, selector08 reaction, HP59 and one RNG draw");
        return 0;
    }
    CHECK(!word(actor+0x54c) && (word(actor+0x2f4)&0xffff)==0x0100);
    if(kind==0x303){
        memcpy(actor+0x2f4,&(uint32_t){active_scenery?0x00011300:0x00011101},4);
        memcpy(actor+0x16d0,&(uint32_t){active_scenery?0x04000400:0x04000202},4);
    }
    CHECK(actor[0x17bc]==1 && !gh_game_mt_next_0030f348(&expected,&ignored));
    gh_enemy202_hit_call call={0};
    gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,waiting,player,1,&frontier);
    if(status)fprintf(stderr,"OM304 response status=%d pc=%08x flags=%04x %08x %08x\n",
        status,frontier,word(actor+0x3ac)&0xffff,word(actor+0x16d0),word(actor+0x16d4));
    CHECK(!status && !frontier && call.reacted && call.phase==5 && call.effect==0x2e &&
        word(actor+0x2f4)==0x00001101 && word(actor+0x54c)==0x41700000 &&
        word(actor+0x17ac)==74 && (word(actor+0x548)>>16)==74 &&
        (word(actor+0x17ca)&0xffff)==10 && !word(actor+0x17b4) &&
        !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
    CHECK(!gh_enemy202_hit_0020a178(&call,waiting,player,1,&frontier) &&
        !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
    if (active_scenery) {
        CHECK(!pursuit_heat_impact(waiting,player,source,call));
        /* Original 271CA8 tests the manager for a positive value after
         * positioning the actual stamp11/OM303 contact. */
        uint8_t *manager_counter=b->entry.init->enemies+0x514;
        const uint32_t prior_counter=word(manager_counter);
        memcpy(manager_counter,&(uint32_t){2},4);
        call.phase=9;
        gh_game_mt impact_rng=expected;
        for (unsigned draw=0;draw<3;++draw)
            CHECK(!gh_game_mt_next_0030f348(&impact_rng,&ignored));
        CHECK(!gh_enemy202_impact_00271810(&call,waiting,player,&frontier) &&
            !frontier && call.phase==10 && call.impact.bank==0 && call.impact.index==0xc &&
            (word(actor+0x548)>>16)==74 && !memcmp(&impact_rng,&b->entry.init->random,sizeof(impact_rng)));
        CHECK(!gh_enemy202_impact_00271810(&call,waiting,player,&frontier) &&
            !memcmp(&impact_rng,&b->entry.init->random,sizeof(impact_rng)));
        memcpy(manager_counter,&prior_counter,4);
        puts("PASS actual R100 stamp11/OM303 CORE0:C during positive enemy manager count");
        CHECK(!west_boosted_scenery_impact(waiting,player,&source->view));
    }
    memcpy(actor,actor_before,sizeof(actor_before));
    b->entry.init->random=rng;
    if(kind==0x303&&actor[0x640]==8){
        /* Exact192 title Load stopped on stamp8 in pursuit with HP59. */
        memcpy(actor+0x2f4,&(uint32_t){0x00010600},4);
        memcpy(actor+0x16d0,&(uint32_t){0x04000602},4);
        memcpy(actor+0x54a,&(uint16_t){59},2);
        call=(gh_enemy202_hit_call){0};
        CHECK(!gh_enemy202_hit_0020a178(&call,waiting,player,1,&frontier)&&!frontier&&
            call.reacted&&call.phase==5&&word(actor+0x2f4)==0x00001101&&
            (word(actor+0x548)>>16)==59&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
        memcpy(actor,actor_before,sizeof(actor_before));
        b->entry.init->random=rng;
    }
    if(active_scenery){
        CHECK(!check_registered_scenery_counter(waiting,player,source,ledger_bindings->boot_elf,ledger_bindings->boot_elf_size));
        memcpy(actor+0x2f4,&(uint32_t){0x00011601},4);
        call=(gh_enemy202_hit_call){0};
        CHECK(gh_enemy202_hit_0020a178(&call,waiting,player,1,&frontier)==GH_ACTOR_MOTION_UNSUPPORTED &&
            frontier==0x20b394 && !call.reacted && !memcmp(&rng,&b->entry.init->random,sizeof(rng)));
        memcpy(actor,actor_before,sizeof(actor_before));
        b->entry.init->random=rng;
        memcpy(actor+0x2f4,&(uint32_t){0x00041601},4);
        call=(gh_enemy202_hit_call){0};
        CHECK(!gh_enemy202_hit_0020a178(&call,waiting,player,1,&frontier)&&!frontier&&
            call.reacted&&word(actor+0x2f4)==0x00001101&&
            !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
        memcpy(actor,actor_before,sizeof(actor_before));
        b->entry.init->random=rng;
    }
    uint8_t *score=b->entry.save.bytes+0x1c;
    const uint16_t original_score=(uint16_t)word(score);
    const uint8_t original_lock=score[2];
    memcpy(score,&(uint16_t){0},2);
    uint32_t behavior=word(actor+0x16d0);
    memcpy(actor+0x16d0,&(uint32_t){behavior|0x1000u},4);
    call=(gh_enemy202_hit_call){0};
    CHECK(!gh_enemy202_hit_0020a178(&call,waiting,player,1,&frontier) &&
        !call.reacted && call.phase==5 && (word(actor+0x17ca)&0xffff)==10 &&
        !word(actor+0x54c) && !memcmp(&rng,&b->entry.init->random,sizeof(rng)));
    memcpy(actor,actor_before,sizeof(actor_before));

    if(kind==0x303){
        memcpy(actor+0x2f4,&(uint32_t){active_scenery?0x00011300:0x00011101},4);
        memcpy(actor+0x16d0,&(uint32_t){active_scenery?0x04000400:0x04000202},4);
    }
    gh_enemy202_move move={0};
    const void *elf=ledger_bindings->boot_elf;
    size_t elf_size=ledger_bindings->boot_elf_size;
    status=gh_enemy202_move_00208be0(&move,waiting,player,elf,elf_size);
    if(move.frontier!=0x306838)fprintf(stderr,"OM304 Move status=%d pc=%08x phase=%u flags=%04x/%08x/%08x\n",
        status,move.frontier,move.damage.phase,word(actor+0x3ac)&0xffff,word(actor+0x16d0),word(actor+0x16d4));
    CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED && move.frontier==0x306838 &&
        move.damage.phase==10 && move.damage.impact.bank==0x58 && move.damage.impact.index==0x10 &&
        (uint16_t)word(score)==24 && actor[0x17b0]==15 &&
        !word(actor+0x5b4) && !word(actor+0x5b8));
    CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
    CHECK(!gh_enemy202_move_bind_opacity(&move,opacity));
    CHECK(!gh_enemy202_move_bind_impact(&move,effects));
    scenery_sound_check proof={.actor=&waiting->entry.object.view};
    gh_actor_motion *motion=&waiting->motion.motion;
    CHECK(!motion->b.sound);
    const gh_actor_motion prior_motion=*motion;
    motion->b.sound=scenery_sound;
    motion->b.sound_context=&proof;
    CHECK(gh_enemy202_move_00208be0(&move,waiting,player,elf,elf_size)==GH_ACTOR_MOTION_CALLEE &&
        move.frontier==0x2cba48 && move.damage.phase==11 && move.impact_create.complete && proof.attempts[0]==1);
    gh_game_mt after_clip=b->entry.init->random;
    uint32_t clip_draw;
    CHECK(!gh_game_mt_next_0030f348(&after_clip,&clip_draw));
    const uint32_t impact_serial=move.impact_create.serial;
    status=gh_enemy202_move_00208be0(&move,waiting,player,elf,elf_size);
    if(status!=GH_ACTOR_MOTION_CALLEE||move.state1_phase!=8)
        fprintf(stderr,"OM304 clip status=%d pc=%08x phase=%u\n",status,move.frontier,move.state1_phase);
    CHECK(status==GH_ACTOR_MOTION_CALLEE && move.frontier==0x2cba48 && move.state1_phase==8 &&
        move.damage.phase==12 && proof.attempts[0]==2 && proof.attempts[1]==1 &&
        move.impact_create.serial==impact_serial && (uint16_t)word(score)==24 &&
        !memcmp(&after_clip,&b->entry.init->random,sizeof(after_clip)));
    const unsigned offset=(clip_draw&1u)?0x5f8:0x600;
    const uint8_t *clip=waiting->entry.resource.bytes+offset;
    CHECK(move.reaction_resource_offset==offset && move.substate67_motion.blend_frames==3 &&
        move.substate67_motion.motion_offset==word(clip) && motion->sequence_offset==word(clip+4) &&
        motion->motion.frames==37 && !actor[0x2f6]);
    status=gh_enemy202_move_00208be0(&move,waiting,player,elf,elf_size);
    if(status)fprintf(stderr,"OM304 clip first step status=%d pc=%08x phase=%u tail=%u\n",
        status,move.frontier,move.state1_phase,move.substate67_stage);
    CHECK((!status||move.frontier==0x26ef60) && move.state1_phase==15 &&
        actor[0x2f6]==1 && word(actor+0x5f0)==9 &&
        !memcmp(actor+0x5d0,resolved->alias_f0,12) && word(actor+0x430)==0x3f800000 &&
        proof.attempts[0]==2 && proof.attempts[1]==2 &&
        !memcmp(&after_clip,&b->entry.init->random,sizeof(after_clip)));
    const uint32_t original_frame=word((const uint8_t *)b->entry.work+0x210);
    CHECK(!status && move.original_returned);
    if(actor[0x640]==8){
        /* Use the genuine OM304 ledger after the cooldown has expired.
         * Restore the first sample afterwards for the uninterrupted clip test. */
        uint8_t after_sample[sizeof(actor_before)];
        memcpy(after_sample,actor,sizeof(after_sample));
        memcpy(actor+0x54c,&(uint32_t){0},4);
        gh_game_mt after_repeat=after_clip;
        CHECK(!gh_game_mt_next_0030f348(&after_repeat,&ignored));
        gh_enemy202_hit_call repeat={0};
        CHECK(!gh_enemy202_hit_0020a178(&repeat,waiting,player,1,&frontier) && !frontier &&
            repeat.reacted && repeat.phase==5 && word(actor+0x2f4)==0x00001101 &&
            word(actor+0x54c)==0x41700000 && (word(actor+0x548)>>16)==74 &&
            !memcmp(&after_repeat,&b->entry.init->random,sizeof(after_repeat)));
        memcpy(actor,after_sample,sizeof(after_sample));
        b->entry.init->random=after_clip;
    }
    if(kind==0x303)goto restore_scenery_fixture;
    for(unsigned frame=1;frame<37;++frame){
        CHECK(!gh_frame_counter_advance(b->entry.work));
        move=(gh_enemy202_move){0};
        CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
        CHECK(!gh_enemy202_move_bind_opacity(&move,opacity));
        status=gh_enemy202_move_00208be0(&move,waiting,player,elf,elf_size);
        if(status)fprintf(stderr,"selector11 frame%u status%d pc%08x stage%u state%08x\n",
            frame,status,move.frontier,move.substate67_stage,word(actor+0x2f4));
        CHECK(!status && move.original_returned);
        CHECK(frame<36 ? actor[0x2f4]==1 && actor[0x2f5]==0x11 :
            !actor[0x2f4] && (actor[0x2f5]==0 || actor[0x2f5]==8) && !actor[0x2f6]);
    }
    if(actor[0x640]==11){
        CHECK(proof.sequence_count==3);
        unsigned updates=0;
        do{
            CHECK(!gh_frame_counter_advance(b->entry.work));
            move=(gh_enemy202_move){0};
            CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
            CHECK(!gh_enemy202_move_bind_opacity(&move,opacity));
            status=gh_enemy202_move_00208be0(&move,waiting,player,elf,elf_size);
            if(status)fprintf(stderr,"stamp11 follow tick%u status%d pc%08x stage%u state%08x\n",
                updates,status,move.frontier,move.substate67_stage,word(actor+0x2f4));
            CHECK(!status && move.original_returned);
            updates++;
        }while(actor[0x2f5]!=0x13 && updates<32);
        CHECK(updates<32 && word(actor+0x2f4)==0x00001300 &&
            word(actor+0x16c0)==0x43e10000 && word(actor+0x16c4)==6 &&
            !memcmp(actor+0x16b0,actor+0x1660,12) && !(word(actor+0x16d0)&2));
        printf("PASS actual R100 stamp11 OM304 row%u to selector13 in %u follow updates, return-home target and timer\n",
            row_index,updates);
        move=(gh_enemy202_move){0};
        CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
        CHECK(!gh_enemy202_move_bind_opacity(&move,opacity));
        status=gh_enemy202_move_00208be0(&move,waiting,player,elf,elf_size);
        if(status)fprintf(stderr,"selector13 first status%d pc%08x state%08x stage%u\n",
            status,move.frontier,word(actor+0x2f4),move.substate67_stage);
        CHECK(!status && move.original_returned && move.substate67_motion.blend_frames==10 &&
            move.substate67_motion.motion_offset==word(waiting->entry.resource.bytes+0x660) &&
            motion->sequence_offset==word(waiting->entry.resource.bytes+0x664));
        CHECK(word(actor+0x2f4)==0x00000300 && !word(actor+0x16c0) &&
            !(word(actor+0x16d0)&0x8002) && (word(actor+0x16d0)&0x400) &&
            word(actor+0x5f0)==90);
        CHECK(!gh_frame_counter_advance(b->entry.work));
        move=(gh_enemy202_move){0};
        CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
        CHECK(!gh_enemy202_move_bind_opacity(&move,opacity));
        status=gh_enemy202_move_00208be0(&move,waiting,player,elf,elf_size);
        if(status)fprintf(stderr,"selector3 mode5 first status%d pc%08x state%08x stage%u\n",
            status,move.frontier,word(actor+0x2f4),move.substate67_stage);
        CHECK(!status && move.original_returned && actor[0x1650]==5 &&
            actor[0x2f5]==3 && move.substate67_motion.blend_frames==10 &&
            move.substate67_motion.motion_offset==word(waiting->entry.resource.bytes+0x648) &&
            motion->sequence_offset==word(waiting->entry.resource.bytes+0x64c) &&
            word(actor+0x5f0)==9);
        for(unsigned frame=1;frame<64;++frame){
            CHECK(!gh_frame_counter_advance(b->entry.work));
            move=(gh_enemy202_move){0};
            CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
            CHECK(!gh_enemy202_move_bind_opacity(&move,opacity));
            status=gh_enemy202_move_00208be0(&move,waiting,player,elf,elf_size);
            if(status)fprintf(stderr,"selector3 mode5 frame%u status%d pc%08x state%08x stage%u\n",
                frame,status,move.frontier,word(actor+0x2f4),move.substate67_stage);
            CHECK(!status && move.original_returned);
        }
        printf("PASS actual stamp11 home arrival and 64 selector3 mode5 updates (state %08x)\n",
            word(actor+0x2f4));
        memcpy(actor+0x2f4,&(uint32_t){0x00020000},4);
        move=(gh_enemy202_move){0};
        CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
        CHECK(!gh_enemy202_move_bind_opacity(&move,opacity));
        status=gh_enemy202_move_00208be0(&move,waiting,player,elf,elf_size);
        CHECK(!status && move.original_returned &&
            move.substate67_motion.motion_offset==word(waiting->entry.resource.bytes+0x650) &&
            motion->sequence_offset==word(waiting->entry.resource.bytes+0x654));
    }else{
    CHECK(proof.sequence_count==3);
    const unsigned successor=actor[0x2f5];
    CHECK(!gh_frame_counter_advance(b->entry.work));
    move=(gh_enemy202_move){0};
    CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
    CHECK(!gh_enemy202_move_bind_opacity(&move,opacity));
    status=gh_enemy202_move_00208be0(&move,waiting,player,elf,elf_size);
    fprintf(stderr,"selector11 exit%u next status%d pc%08x stage%u state%08x distance%08x\n",
        successor,status,move.frontier,move.substate67_stage,word(actor+0x2f4),word(actor+0x618));
    CHECK(!status && move.original_returned);
    const unsigned follow_frames=motion->motion.frames;
    unsigned updates=1;
    while(actor[0x2f5]==8 && updates<follow_frames+2){
        CHECK(!gh_frame_counter_advance(b->entry.work));
        move=(gh_enemy202_move){0};
        CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
        CHECK(!gh_enemy202_move_bind_opacity(&move,opacity));
        status=gh_enemy202_move_00208be0(&move,waiting,player,elf,elf_size);
        if(status)fprintf(stderr,"selector8 tick%u/%u status%d pc%08x stage%u state%08x flags=%08x/%08x\n",
            updates,follow_frames,status,move.frontier,move.substate67_stage,word(actor+0x2f4),
            word(actor+0x16d0),word(actor+0x16d4));
        CHECK(!status && move.original_returned);
        updates++;
    }
    fprintf(stderr,"selector8 terminal ticks%u/%u state%08x\n",updates,follow_frames,word(actor+0x2f4));
    CHECK(updates==follow_frames && follow_frames==11 && !actor[0x2f4] && actor[0x2f5]==0 &&
        proof.turn_sound_count==1 && proof.sequence_count==5);
    CHECK(!gh_frame_counter_advance(b->entry.work));
    move=(gh_enemy202_move){0};
    CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
    CHECK(!gh_enemy202_move_bind_opacity(&move,opacity));
    status=gh_enemy202_move_00208be0(&move,waiting,player,elf,elf_size);
    if(status)fprintf(stderr,"selector0 far status%d pc%08x stage%u state%08x\n",
        status,move.frontier,move.substate67_stage,word(actor+0x2f4));
    CHECK(!status && move.original_returned && word(actor+0x2f4)==0x600 &&
        move.substate67_motion.motion_offset==word(waiting->entry.resource.bytes+0x98));
    gh_game_mt selector6_random=b->entry.init->random;
    uint32_t selector6_draw;
    CHECK(!gh_game_mt_next_0030f348(&selector6_random,&selector6_draw));
    uint8_t selector6_before[0x1944];
    memcpy(selector6_before,actor,sizeof(selector6_before));
    for(unsigned tick=0;tick<12;++tick){
        CHECK(!gh_frame_counter_advance(b->entry.work));
        move=(gh_enemy202_move){0};
        CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
        CHECK(!gh_enemy202_move_bind_opacity(&move,opacity));
        status=gh_enemy202_move_00208be0(&move,waiting,player,elf,elf_size);
        if(status)fprintf(stderr,"selector6 tick%u status%d pc%08x stage%u state%08x\n",
            tick,status,move.frontier,move.substate67_stage,word(actor+0x2f4));
        CHECK(!status && move.original_returned && word(actor+0x2f4)==0x10600 &&
            word(actor+0x5f0)==89-tick && word(actor+0x5f4)==120+selector6_draw%60u &&
            !memcmp(&selector6_random,&b->entry.init->random,sizeof(selector6_random)));
        if(!tick)CHECK(move.substate67_motion.motion_offset==word(waiting->entry.resource.bytes+0xc0) &&
            motion->sequence_offset==word(waiting->entry.resource.bytes+0xc4) &&
            move.substate67_motion.blend_frames==10 && move.substate67_motion.release_previous);
    }
    printf("PASS actual stamp8 selector6 C0/C4 pursuit, 12 moves, one MT word, hold 5F0/5F4\n");
    memcpy(actor,selector6_before,sizeof(selector6_before));
    memcpy(actor+0x2f4,&(uint32_t){0x00020000},4);
    move=(gh_enemy202_move){0};
    CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
    CHECK(!gh_enemy202_move_bind_opacity(&move,opacity));
    status=gh_enemy202_move_00208be0(&move,waiting,player,elf,elf_size);
    fprintf(stderr,"selector0 turn status%d pc%08x stage%u state%08x motion%zx\n",
        status,move.frontier,move.substate67_stage,word(actor+0x2f4),move.substate67_motion.motion_offset);
    CHECK(!status && move.original_returned && move.substate67_motion.motion_offset==
        word(waiting->entry.resource.bytes+0xb0));
    }
restore_scenery_fixture:
    memcpy((uint8_t *)b->entry.work+0x210,&original_frame,4);
    *motion=prior_motion;
    memcpy(score,&original_score,2);
    score[2]=original_lock;
    memcpy(actor,actor_before,sizeof(actor_before));
    b->entry.init->random=rng;
    CHECK(!gh_om_factory_release(&factory));
    CHECK(!gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&frontier));
    CHECK(!gh_hitarea_frame_resume_bound_001fdfd8(b->entry.init,b->entry.work,1,
        GH_STATIC_BINARY32_REFERENCE,ledger,ledger_bindings,&frontier));
    if(kind==0x303)
        printf("PASS actual R100 stamp%u OM303 row%u Give, selector11 phase reset and clip rebind %03x\n",
            (unsigned)actor[0x640],row_index,offset);
    else printf("PASS actual R100 stamp%u OM304 row%u, effect2E, 37-frame reaction row %03x and selector8/0 far continuation\n",
        actor[0x640],row_index,offset);
    return 0;
}

typedef struct {
    gh_enemy_ems *owner;
    gh_se_voice_engine *voices;
    gh_enemy_manager_remove remove;
    unsigned removed;
    uint8_t reject_once;
} stamp19_release_fixture;

static gh_actor_motion_status release_stamp19_effect(void *p,const gh_title_player_view *actor,
    int32_t kind,uint32_t mode,uint32_t *frontier)
{
    const gh_effect_create_bindings *binding=p;
    gh_effect_release_bindings storage=binding->storage;
    storage.actor_match=gh_effect_create_actor_match;
    storage.context=storage.effects;
    unsigned slot;
    gh_effect_status status=gh_game_effect_release_00306200(&storage,actor,kind,mode,frontier,&slot);
    return !status?GH_ACTOR_MOTION_OK:status==GH_EFFECT_UNSUPPORTED?
        GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE;
}

static gh_actor_motion_status release_stamp19_fixture(void *p,const gh_enemy_actor *enemy,uint32_t *frontier)
{
    stamp19_release_fixture *fixture=p;
    if(fixture->reject_once){
        fixture->reject_once=0;*frontier=0x290770;return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    uint32_t handle=0;
    if(gh_enemy_ems_handle_for_actor(fixture->owner,&enemy->entry.object,&handle)||!handle)
        return GH_ACTOR_MOTION_ARGUMENT;
    int removed=0;
    gh_actor_motion_status status=gh_enemy_ems_remove_00290770(fixture->owner,&fixture->remove,
        handle,fixture->voices,&removed,frontier);
    fixture->removed+=(unsigned)removed;
    return status;
}

/* Shared halfword reader is defined later in this large fixture file. */
static unsigned death_half(const uint8_t *p);
typedef struct {const gh_enemy_actor *owner;unsigned calls;uint16_t kind;int accept;} registered_drop_probe;
static gh_actor_motion_status registered_drop_pause(void *opaque,gh_om_box_item_drop *drop,
 const gh_enemy_actor *owner,uint16_t kind,uint32_t *frontier)
{
 registered_drop_probe *probe=opaque;
 CHECK(owner==probe->owner&&drop->selected_kind==kind);
 ++probe->calls;probe->kind=kind;
 if(!probe->accept){*frontier=0x30fa98;return GH_ACTOR_MOTION_UNSUPPORTED;}
 drop->stage=6;return GH_ACTOR_MOTION_OK;
}

/* Component initialization on a real registered actor. This is not a replay
 * input or a real child-factory success claim: the typed callback is a probe. */
static gh_actor_motion_status mapped_drop_pause(void *opaque, gh_om_box_item_drop *drop,
                                                const gh_enemy_actor *owner, uint16_t kind,
                                                uint32_t *frontier)
{
  registered_drop_probe *probe = opaque;
  CHECK(drop && owner == probe->owner);
  ++probe->calls;
  probe->kind = kind;
  *frontier = 0x30fa98;
  return GH_ACTOR_MOTION_UNSUPPORTED;
}
/* Capture a real producer before testing a corrupted or repeated spawn. */
static int check_registered_mapped_drop(gh_enemy_actor *enemy, const gh_title_player_view *player,
                                        const void *elf, size_t elf_size, const gh_room_state *room)
{
  static const struct {
    uint32_t item, kind;
  } cases[] = {{0x3c3, 0x3c3},
               {0x8ff, 0x8ff},
               {0x900, 0x3da},
               {0x93f, 0x3da},
               {0x940, 0x940},
               {0x9c0, 0x9c0},
               {0x9c1, 0x9c1},
               {0x9c2, 0x3dc},
               {0x9ff, 0x9ff},
               {0xa00, 0x3db},
               {0xaff, 0x3db},
               {0xb00, 0xffff},
               {0x80000000u, 0x80000000u},
               {0xffffffffu, 0xffffffffu}};
  for (unsigned i = 0; i < sizeof(cases) / sizeof(*cases); i++)
    CHECK(gh_enemy_drop_item_00292048(cases[i].item) == cases[i].kind);
  gh_enemy_entry *e = &enemy->entry;
  gh_game_init_state *init = e->b.init;
  const gh_core_save_view save = e->b.save;
  uint8_t *p = e->object.view.bytes;
  uint8_t *actor = malloc(e->object.view.size), *scene = malloc(room->size), *saved = malloc(save.size);
  gh_game_init_state *initial = malloc(sizeof(*initial));
  CHECK(actor && scene && saved && initial);
  memcpy(actor, p, e->object.view.size);
  memcpy(scene, room->active, room->size);
  memcpy(saved, save.bytes, save.size);
  *initial = *init;
  const gh_actor_motion motion = enemy->motion.motion;
  static const uint32_t original[] = {0x3c3, 0x900, 0x940, 0x3d0, 0x3d0, 0x3d0, 0x3d0, 0x3d0};
  static const uint16_t selected[] = {0x3c3, 0x3da, 0x940, 0x3d0, 0x3d0, 0x3d1, 0x3d0, 0x3d1};
  static const uint16_t heat[] = {0, 0, 0, 0, 1000, 3000, 4000, 4000};
  static const unsigned rank[] = {0, 0, 0, 1, 2, 3, 5, 5};
  for (unsigned i = 0; i < sizeof(original) / sizeof(*original); i++) {
    memcpy(p, actor, e->object.view.size);
    *init = *initial;
    memcpy(room->active, scene, room->size);
    memcpy(save.bytes, saved, save.size);
    enemy->motion.motion = motion;
    memcpy(p + 0x560, &original[i], 4);
    if (i >= 3)
      memcpy(save.bytes + 0x1c, &heat[i], 2);
    /* First words 1791095845 and 1872583848 exercise both low bits. */
    if (i >= 5)
      gh_game_mt_seed_0030f2b0(&init->random, selected[i] == 0x3d1 ? 1u : 2u);
    registered_drop_probe probe = {.owner = enemy};
    gh_enemy202_move move = {.stage = 8,
                             .death_phase = 1,
                             .dispatch_pc = 0x25e600,
                             .pending_ai_pc = 0x25f1f0,
                             .death_fade_phase = 4,
                             .death_item_spawn = mapped_drop_pause,
                             .death_item_context = &probe};
    CHECK(!gh_enemy202_move_bind_room_state(&move, room));
    gh_game_mt mt = init->random;
    uint32_t expected_draw = 0;
    if (i >= 5)
      CHECK(!gh_game_mt_next_0030f348(&mt, &expected_draw));
    CHECK(gh_enemy202_move_00208be0(&move, enemy, player, elf, elf_size) == GH_ACTOR_MOTION_UNSUPPORTED &&
          move.frontier == 0x30fa98 && probe.calls == 1 && probe.kind == selected[i] &&
          move.death_item == selected[i] && move.death_drop_entry == e &&
          move.death_drop_motion == &enemy->motion.motion && move.death_drop_bytes == p &&
          move.death_drop_original == original[i] && !memcmp(&mt, &init->random, sizeof(mt)));
    CHECK(move.death_drop_rank == rank[i] && move.death_drop_drawn == (i >= 5) &&
          move.death_drop_draw == expected_draw && move.death_drop_choice == selected[i]);
    if (i >= 3) {
      const unsigned choice = move.death_drop_choice, drawn = move.death_drop_drawn;
      move.death_drop_choice ^= 1u;
      CHECK(gh_enemy202_move_00208be0(&move, enemy, player, elf, elf_size) == GH_ACTOR_MOTION_UNSUPPORTED &&
            probe.calls == 1 && !memcmp(&mt, &init->random, sizeof(mt)));
      move.death_drop_choice = choice;
      move.death_drop_drawn ^= 1u;
      CHECK(gh_enemy202_move_00208be0(&move, enemy, player, elf, elf_size) == GH_ACTOR_MOTION_UNSUPPORTED &&
            probe.calls == 1 && !memcmp(&mt, &init->random, sizeof(mt)));
      move.death_drop_drawn = drawn;
    }
    if (!i) {
      CHECK(gh_enemy202_move_has_selected_currency_drop(&move, enemy, selected[i]));
      gh_enemy202_move wrong = move;
      wrong.runtime.entry = NULL;
      CHECK(!gh_enemy202_move_has_selected_currency_drop(&wrong, enemy, selected[i]));
      for (unsigned bad = 0; bad < 7; bad++) {
        wrong = move;
        if (bad == 0)
          wrong.enemy = NULL;
        if (bad == 1)
          wrong.death_drop_entry = NULL;
        if (bad == 2)
          wrong.death_drop_motion = NULL;
        if (bad == 3)
          wrong.death_drop_bytes = NULL;
        if (bad == 4)
          wrong.death_drop_original = 0x3c4;
        if (bad == 5)
          wrong.death_fade_phase = 7;
        if (bad == 6)
          wrong.death_drop.selected_kind = 0x3c4;
        CHECK(!gh_enemy202_move_has_selected_currency_drop(&wrong, enemy, selected[i]));
      }
      CHECK(!gh_enemy202_move_has_selected_currency_drop(&move, enemy, 0x3c4));
    }
    const uint64_t generation = e->resource.source.generation;
    e->resource.source.generation++;
    CHECK(gh_enemy202_move_00208be0(&move, enemy, player, elf, elf_size) == GH_ACTOR_MOTION_UNSUPPORTED &&
          probe.calls == 1 && !memcmp(&mt, &init->random, sizeof(mt)));
    e->resource.source.generation = generation;
    memcpy(p + 0x560, &(uint32_t){0xffff}, 4);
    CHECK(gh_enemy202_move_00208be0(&move, enemy, player, elf, elf_size) == GH_ACTOR_MOTION_UNSUPPORTED &&
          probe.calls == 1 && !memcmp(&mt, &init->random, sizeof(mt)));
    memcpy(p + 0x560, &original[i], 4);
    CHECK(gh_enemy202_move_00208be0(&move, enemy, player, elf, elf_size) == GH_ACTOR_MOTION_UNSUPPORTED &&
          move.frontier == 0x30fa98 && probe.calls == 2 && probe.kind == selected[i] &&
          !memcmp(&mt, &init->random, sizeof(mt)));
  }
  memcpy(p, actor, e->object.view.size);
  memcpy(room->active, scene, room->size);
  memcpy(save.bytes, saved, save.size);
  *init = *initial;
  enemy->motion.motion = motion;
  free(actor);
  free(scene);
  free(saved);
  free(initial);
  return 0;
}

static int check_registered_parent_drop_retry(gh_enemy_actor *enemy,
 const gh_title_player_view *player,const void *elf,size_t elf_size,const gh_room_state *room)
{
 gh_actor_model *model=&enemy->entry.initialize.model.model;
 CHECK((gh_enemy_entry_model_is_default_counter(model)||
  gh_actor_motion_registered_em0a_resource(&enemy->motion.motion.b))&&
  gh_enemy_entry_model_has_registered_resource(model)&&enemy->motion.motion.b.model==model);
 /* This test deliberately replaces an object generation. Use an independent
  * holder from acquisition through both callbacks so the other live actors
  * keep their original, still registered resource for subsequent Moves. */
 gh_stage_slots private_slots = {0};
 gh_game_objects *isolated = NULL;
 gh_game_objects **holder_slot =
     enemy->entry.resource_from_room ? &enemy->entry.b.room_objects : &enemy->entry.b.global_objects;
 gh_game_objects *shared = *holder_slot;
 const gh_object_view original_view = enemy->entry.resource;
 if (enemy->entry.request.dependency_kind != 0x20a) {
   int inserted = 0;
   CHECK(!gh_game_objects_create(&private_slots, enemy->entry.resource_from_room, &isolated) &&
         !gh_stage_slots_reset(&private_slots, NULL) &&
         !gh_game_objects_add_pinned_001fece0(isolated, original_view.kind, original_view.bytes,
                                              original_view.size, &inserted) &&
         inserted &&
         !gh_game_objects_set_file_extent(isolated, original_view.kind, original_view.bytes,
                                          original_view.file_extent) &&
         !gh_game_objects_find(isolated, original_view.kind, &enemy->entry.resource));
   *holder_slot = isolated;
   CHECK(gh_enemy_entry_model_has_registered_resource(model));
 }
 gh_game_init_state *init=enemy->entry.b.init;
 const gh_core_save_view save=enemy->entry.b.save;
 uint8_t *actor=enemy->entry.object.view.bytes;
 uint8_t *saved_actor=malloc(enemy->entry.object.view.size),*saved_room=malloc(room->size),
  *saved_save=malloc(save.size);gh_game_init_state *saved_init=malloc(sizeof(*init));
 CHECK(saved_actor&&saved_room&&saved_save&&saved_init);
 memcpy(saved_actor,actor,enemy->entry.object.view.size);memcpy(saved_room,room->active,room->size);
 memcpy(saved_save,save.bytes,save.size);*saved_init=*init;
 uint8_t *row=NULL;for(unsigned i=0;i<room->active[8];++i)
  if(room->active[12+i*24+0x13]==death_half(actor+0x640))row=room->active+12+i*24;
 CHECK(row&&row[0x14]==0);
 memcpy(actor+0x2f4,&(uint32_t){0x0202},4);memset(actor+0x54a,0,2);
 memcpy(actor+0x560,&(uint32_t){0xffff},4);memcpy(actor+0x16d4,&(uint32_t){0},4);
 /* Stop after successful drop and original death registration, before root
  * motion or real retirement can mutate the surrounding fixture. */
 memcpy(actor+0x6f4,&(uint32_t){1},4);
 memcpy(init->enemies+0x534,&(uint32_t){10},4);memset(init->enemies+0x5a8,0,4);
 CHECK(!check_registered_mapped_drop(enemy,player,elf,elf_size,room));
 /* Original 292828 replaces an ordinary enemy drop after four
  * continues. Seed 13 reaches 3E0, then rolls .8594 and .8243 for
  * the replacement. Both factory attempts must retain the fifth draw. */
 {
   init->continue_count = 4;
   save.bytes[0x1f] = 1;
   gh_game_mt_seed_0030f2b0(&init->random, 13);
   gh_game_mt after = init->random;
   uint32_t draw;
   for (unsigned i = 0; i < 5; ++i)
     CHECK(!gh_game_mt_next_0030f348(&after, &draw));
   registered_drop_probe resumed = {.owner = enemy};
   gh_enemy202_move drop = {.stage = 8,
                            .death_phase = 1,
                            .dispatch_pc = 0x25e600,
                            .pending_ai_pc = 0x25f1f0,
                            .death_fade_phase = 4,
                            .death_item_spawn = registered_drop_pause,
                            .death_item_context = &resumed};
   CHECK(!gh_enemy202_move_bind_room_state(&drop, room));
   for (unsigned n = 1; n <= 2; ++n) {
     CHECK(gh_enemy202_move_00208be0(&drop, enemy, player, elf, elf_size) == GH_ACTOR_MOTION_UNSUPPORTED);
     CHECK(drop.frontier == 0x30fa98 && resumed.calls == n && resumed.kind == 0x3c8 && !row[0x14]);
     CHECK(gh_enemy202_move_has_selected_fallback_drop(&drop, enemy, 0x3c8));
     CHECK(!memcmp(&after, &init->random, sizeof after));
   }
   memcpy(actor + 0x16d4, &(uint32_t){0}, 4);
   memcpy(init->enemies + 0x534, &(uint32_t){10}, 4);
 }
 init->continue_count=0;save.bytes[0x1f]=2;
 gh_game_mt expected;unsigned seed;
 for(seed=0;seed<10000;++seed){uint32_t draw,bits;float choice,finish;
  gh_game_mt_seed_0030f2b0(&expected,seed);
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw)); /* pity */
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw));bits=gh_frame_unit_bits_0030f518_word(draw);memcpy(&choice,&bits,4);
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw));bits=gh_frame_unit_bits_0030f518_word(draw);memcpy(&finish,&bits,4);
  if(choice>=.85f&&choice<.9f&&finish<.75f)break;
 }
 CHECK(seed<10000);gh_game_mt_seed_0030f2b0(&init->random,seed);
 registered_drop_probe probe={.owner=enemy};
 gh_enemy202_move move={.stage=8,.death_phase=1,.dispatch_pc=0x25e600,.pending_ai_pc=0x25f1f0,.death_fade_phase=4,
  .death_item_spawn=registered_drop_pause,.death_item_context=&probe};
 CHECK(!gh_enemy202_move_bind_room_state(&move,room));
 gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
 if(status!=GH_ACTOR_MOTION_UNSUPPORTED||move.frontier!=0x30fa98)
  fprintf(stderr,"registered parent drop status%d pc%08X phase%u calls%u\n",status,move.frontier,move.death_fade_phase,probe.calls);
 CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x30fa98&&probe.calls==1&&
  move.death_item==0x3e2&&move.death_drop.selected_kind==0x3e2&&move.death_fade_phase==13&&
  !row[0x14]&&!word(init->enemies+0x534)&&!memcmp(&expected,&init->random,sizeof(expected))&&
  !memcmp(saved_save+0x8c,save.bytes+0x8c,10)&&!memcmp(saved_save+0xbac,save.bytes+0xbac,10));
 CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
  move.frontier==0x30fa98&&probe.calls==2&&move.death_item==probe.kind&&
  move.death_drop.selected_kind==probe.kind&&!row[0x14]&&!memcmp(&expected,&init->random,sizeof(expected)));
 const gh_enemy202_move pending_cursor=move;
 CHECK(pending_cursor.death_drop_registered&&gh_enemy202_move_has_selected_fallback_drop(&pending_cursor,enemy,0x3e2));
 CHECK(!gh_enemy202_move_has_selected_fallback_drop(&pending_cursor,enemy,0x3c4));
 gh_enemy202_move wrong_cursor=pending_cursor;wrong_cursor.death_fade_phase=7;
 CHECK(!gh_enemy202_move_has_selected_fallback_drop(&wrong_cursor,enemy,0x3e2));
 probe.accept=1;
 status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
 fprintf(stderr,"REGISTERED_DROP_FINISH dep%X status%u pc%X phase%u calls%u row%u mt%u/%u\n",enemy->entry.request.dependency_kind,status,move.frontier,move.death_fade_phase,probe.calls,row[0x14],init->random.index,expected.index);
 CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&
  move.frontier==0x1cf4a8&&probe.calls==3&&row[0x14]==1&&move.death_drop.stage==6&&
  !memcmp(&expected,&init->random,sizeof(expected)));
 unsigned local_changes=0,total_changes=0;
 for(unsigned i=0;i<5;++i){
  const uint16_t before_local=death_half(saved_save+0x8c+2*i),after_local=death_half(save.bytes+0x8c+2*i);
  const uint16_t before_total=death_half(saved_save+0xbac+2*i),after_total=death_half(save.bytes+0xbac+2*i);
  CHECK(after_local==before_local||after_local==(uint16_t)(before_local+1));
  CHECK(after_total==before_total||after_total==(uint16_t)(before_total+1));
  local_changes+=after_local!=before_local;total_changes+=after_total!=before_total;
 }
 CHECK(local_changes==1&&total_changes==1);
 uint8_t counted_local[10],counted_total[10];memcpy(counted_local,save.bytes+0x8c,10);memcpy(counted_total,save.bytes+0xbac,10);
 CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
  move.frontier==0x1cf4a8&&probe.calls==3&&row[0x14]==1&&
  !memcmp(counted_local,save.bytes+0x8c,10)&&!memcmp(counted_total,save.bytes+0xbac,10)&&!memcmp(&expected,&init->random,sizeof(expected)));
 /* The actor/registry remain live while a genuine pinned A-to-B source
  * replacement reuses the same bytes/extent. Neither a pending lottery nor
  * an already-selected factory call may renew that old constructor source. */
 if(enemy->entry.request.dependency_kind==0x20a){
  /* Other live EM202s share kind202 in this fixture. Do not replace their
   * global acquisition merely to repeat the A-to-B test below. MD2 checks
   * stale acquisition/MD/identity at both new boundaries independently. */
  const gh_object_view acquired=enemy->entry.resource;const gh_model_view md=model->script;
  gh_actor_model *identity=model->native_identity;const gh_game_mt mt=init->random;
  uint8_t *before=malloc(enemy->entry.object.view.size);CHECK(before);
  memcpy(before,actor,enemy->entry.object.view.size);
  for(unsigned boundary=0;boundary<2;++boundary)for(unsigned bad=0;bad<3;++bad){
   enemy->entry.resource=acquired;model->script=md;model->native_identity=identity;
   if(!bad)enemy->entry.resource.source.generation++;
   if(bad==1)model->script.bytes++;
   if(bad==2)model->native_identity=NULL;
   move=pending_cursor;probe.calls=0;probe.accept=0;
   if(!boundary){move.death_fade_phase=12;move.death_item=0;move.death_drop=(gh_om_box_item_drop){0};}
   CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
    move.frontier==(boundary?0x30fa98u:0x292650u)&&!probe.calls&&
    !memcmp(before,actor,enemy->entry.object.view.size)&&!memcmp(&mt,&init->random,sizeof(mt)));
  }
  enemy->entry.resource=acquired;model->script=md;model->native_identity=identity;free(before);
  goto restore_parent_drop_fixture;
 }
 const gh_object_view admitted=enemy->entry.resource;
 gh_game_objects *holder=enemy->entry.resource_from_room?enemy->entry.b.room_objects:enemy->entry.b.global_objects;
 gh_object_view replacement;int added=0;
 CHECK(holder&&admitted.source.owner==holder&&
  !gh_game_objects_validate_source(holder,&admitted.source,admitted.bytes,admitted.file_extent)&&
  !gh_game_objects_add_pinned_001fece0(holder,admitted.kind,admitted.bytes,admitted.size,&added)&&added&&
  !gh_game_objects_set_file_extent(holder,admitted.kind,admitted.bytes,admitted.file_extent)&&
  !gh_game_objects_find(holder,admitted.kind,&replacement)&&replacement.bytes==admitted.bytes&&
  replacement.file_extent==admitted.file_extent&&replacement.source.generation!=admitted.source.generation&&
  !gh_game_objects_validate_source(holder,&replacement.source,replacement.bytes,replacement.file_extent)&&
  gh_game_objects_validate_source(holder,&admitted.source,admitted.bytes,admitted.file_extent));
 uint8_t *before_actor=malloc(enemy->entry.object.view.size),*before_room=malloc(room->size),*before_save=malloc(save.size);
 gh_game_init_state *before_init=malloc(sizeof(*init));CHECK(before_actor&&before_room&&before_save&&before_init);
 const gh_room_pools before_pools=*enemy->entry.b.pools;
 memcpy(before_actor,actor,enemy->entry.object.view.size);memcpy(before_room,room->active,room->size);
 memcpy(before_save,save.bytes,save.size);*before_init=*init;
 unsigned failed_boundaries=0;
 for(unsigned boundary=0;boundary<2;++boundary){
  move=pending_cursor;probe.calls=0;probe.accept=0;
  if(!boundary){move.death_fade_phase=12;move.death_item=0;move.death_drop=(gh_om_box_item_drop){0};}
  const gh_actor_motion_status denied=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
  const int same_random=!memcmp(&before_init->random,&init->random,sizeof(init->random));
  const int same_state=!memcmp(before_actor,actor,enemy->entry.object.view.size)&&
   !memcmp(before_room,room->active,room->size)&&!memcmp(before_save,save.bytes,save.size)&&
   !memcmp(before_init,init,sizeof(*init))&&!memcmp(&before_pools,enemy->entry.b.pools,sizeof(before_pools));
  fprintf(stderr,"DROP_SOURCE_REPLACED old%llu new%llu boundary%u sameAddress1 sameExtent1 status%u pc%08X phase%u calls%u MTsame%d stateSame%d\n",
   (unsigned long long)admitted.source.generation,(unsigned long long)replacement.source.generation,
   boundary,denied,move.frontier,move.death_fade_phase,probe.calls,same_random,same_state);
  failed_boundaries+=!(denied==GH_ACTOR_MOTION_UNSUPPORTED&&
   move.frontier==(boundary?0x30fa98u:0x292650u)&&!probe.calls&&same_random&&same_state);
  memcpy(actor,before_actor,enemy->entry.object.view.size);memcpy(room->active,before_room,room->size);
  memcpy(save.bytes,before_save,save.size);*init=*before_init;
 }
 CHECK(!failed_boundaries);
 CHECK(!gh_enemy_entry_model_has_registered_resource(model));
 gh_stage_slots foreign_slots={0};gh_game_objects *foreign=NULL;gh_object_view foreign_resource;
 CHECK(!gh_game_objects_create(&foreign_slots,1,&foreign)&&!gh_stage_slots_reset(&foreign_slots,NULL)&&
  !gh_game_objects_add_pinned_001fece0(foreign,admitted.kind,admitted.bytes,admitted.size,&added)&&added&&
  !gh_game_objects_set_file_extent(foreign,admitted.kind,admitted.bytes,admitted.file_extent)&&
  !gh_game_objects_find(foreign,admitted.kind,&foreign_resource)&&
  !gh_game_objects_validate_source(foreign,&foreign_resource.source,admitted.bytes,admitted.file_extent));
 enemy->entry.resource.source=foreign_resource.source;
 move=pending_cursor;probe.calls=0;
 CHECK(!gh_enemy_entry_model_has_registered_resource(model)&&
  gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
  move.frontier==0x30fa98&&!probe.calls&&!memcmp(before_init,init,sizeof(*init))&&
  !memcmp(before_actor,actor,enemy->entry.object.view.size)&&!memcmp(&before_pools,enemy->entry.b.pools,sizeof(before_pools)));
 gh_game_objects_destroy(foreign);
 /* Check the current valid B binding and MD certificate independently of
  * all discarded A invocations. No released motion/SEQ is needed. */
 enemy->entry.resource.source=replacement.source;
 CHECK(gh_enemy_entry_model_has_registered_resource(model));
 const gh_model_view script=model->script;
 ++model->script.bytes;CHECK(!gh_enemy_entry_model_has_registered_resource(model));model->script=script;
 /* A declared native call cannot escape via the old opening 3E0 exception
  * even when corruption makes default_counter itself return false. */
 gh_actor_model *identity=model->native_identity;model->native_identity=NULL;
 move=pending_cursor;move.death_item=0x3e0;move.death_drop.selected_kind=0x3e0;probe.calls=0;
 CHECK(!gh_enemy_entry_model_is_default_counter(model)&&move.death_drop_registered&&
  gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
  move.frontier==0x30fa98&&!probe.calls&&!memcmp(before_init,init,sizeof(*init))&&
  !memcmp(before_actor,actor,enemy->entry.object.view.size)&&!memcmp(&before_pools,enemy->entry.b.pools,sizeof(before_pools)));
 model->native_identity=identity;
 free(before_actor);free(before_room);free(before_save);free(before_init);
 /* Both old pending cursors are discarded before resetting the enclosing
  * fixture's witness for its independent original-death/retirement checks. */
 enemy->entry.resource.source=replacement.source;
restore_parent_drop_fixture:
  if (isolated) {
    *holder_slot = shared;
    enemy->entry.resource = original_view;
    gh_game_objects_destroy(isolated);
  }
 memcpy(actor,saved_actor,enemy->entry.object.view.size);memcpy(room->active,saved_room,room->size);
 memcpy(save.bytes,saved_save,save.size);*init=*saved_init;
 free(saved_actor);free(saved_room);free(saved_save);free(saved_init);
 puts("PASS registered ordinary parent 25F1F0 pity/fallback/typed callback: retained kind3E2/full MT across two pauses, death registration only after success and idempotent held-owner frontier");
 if(enemy->entry.request.dependency_kind==0x20a)
  puts("PASS registered MD2 parent fallback: stale acquisition, wrong MD and bad identity reject lottery/factory before draws or writes; matched kind/phase service certificate");
 else
 puts("PASS registered drop source: valid same-address/extent A-to-B blocks lottery/factory before MT/state/pool writes, valid foreign-holder and wrong MD rejected, declared native owner cannot use old opening fallback");
 return 0;
}

static gh_actor_motion_status record_stamp19_attack_sound(void *context,
    const gh_motion_sound_request *request,uint32_t *handle,uint32_t *frontier)
{
    const gh_enemy_actor *enemy=context;
    if(!request||!handle||!frontier||!request->actor||request->actor->bytes!=enemy->entry.object.view.bytes||
       request->model!=enemy->motion.motion.b.model)return GH_ACTOR_MOTION_ARGUMENT;
    fprintf(stderr,"stamp19 attack voice bank%d program%04x\n",request->bank,(uint16_t)request->program);
    *handle=0;
    *frontier=0;
    return GH_ACTOR_MOTION_OK;
}

typedef struct {
    gh_actor_motion motion;
    gh_actor_motion_call bind;
    gh_actor_attached_sound attached;
    gh_sound_control control;
    gh_sound_scene scene;
    gh_game_player_abort abort;
    const gh_effect_create_bindings *effects;
    gh_effect_create_call effect;
    const gh_motion_sound_request *sound_request;
    uint32_t first_voice,reaction_voice;
    unsigned sound_attempts;
    uint32_t expected_clip,expected_voice;
} player_hurt_fixture;

static gh_actor_motion_status hurt_sound_request(void *opaque,const gh_motion_sound_request *request,
    uint32_t *handle,uint32_t *frontier)
{
    player_hurt_fixture *fixture=opaque;
    if(!fixture->sound_attempts++){
        fixture->sound_request=request;
        *frontier=0x2cba48;
        return GH_ACTOR_MOTION_CALLEE;
    }
    if(request!=fixture->sound_request)return GH_ACTOR_MOTION_ARGUMENT;
    gh_actor_motion_status status=gh_actor_attached_sound_motion(&fixture->attached,request,handle,frontier);
    if(!status){
        if(request->program==0x6e)fixture->first_voice=*handle;
        else if(request->program==0xcf||request->program==0xd0)fixture->reaction_voice=*handle;
    }
    return status;
}

static gh_player_frame_status hurt_effect_create(void *opaque,const uint32_t position[3],uint32_t *pc)
{
    player_hurt_fixture *fixture=opaque;
    gh_effect_create_call *call=&fixture->effect;
    gh_effect_status status=GH_EFFECT_OK;
    if(!call->active)status=gh_effect_create_player_impact_begin_00306838(call,position);
    if(!status)status=gh_game_effect_create_00306528(call,fixture->effects);
    if(!status){
        gh_game_mt next=*fixture->effects->random;
        if(gh_game_mt_next_0030f348(&next,&fixture->expected_clip)||
           gh_game_mt_next_0030f348(&next,&fixture->expected_voice))return GH_PLAYER_FRAME_ARGUMENT;
    }
    *pc=call->frontier;
    return status?GH_PLAYER_FRAME_CALLEE:GH_PLAYER_FRAME_OK;
}

static gh_player_frame_status hurt_abort(void *opaque,const gh_player_frame_bindings *b,uint32_t *pc)
{
    player_hurt_fixture *fixture=opaque;
    const gh_player_abort_bindings bindings={.player=b->player,.sound=&fixture->control};
    gh_player_abort_status status=gh_game_player_abort_00126770(&fixture->abort,&bindings);
    *pc=fixture->abort.frontier;
    return status?GH_PLAYER_FRAME_CALLEE:GH_PLAYER_FRAME_OK;
}

static gh_player_init_status hurt_motion_begin(void *opaque,const gh_player_motion_request *r,uint32_t *pc)
{
    player_hurt_fixture *fixture=opaque;
    gh_actor_motion_call *call=&fixture->bind;
    gh_actor_motion *motion=&fixture->motion;
    gh_actor_motion_status status=GH_ACTOR_MOTION_OK;
    if(!call->active)status=gh_actor_motion_call_open_parameters_002a8578(call,motion,&motion->b,
        r->motion_offset,r->sequence_candidate_offset,r->start_frame_bits,r->blend_frames,
        r->flags,r->release_previous_sequence);
    if(!status)status=gh_actor_motion_call_step_002a8578(call);
    *pc=call->frontier;
    return status?GH_PLAYER_INIT_UNSUPPORTED:GH_PLAYER_INIT_OK;
}

static gh_player_frame_status hurt_motion_advance(void *opaque,const gh_player_motion_request *r,
    int *ended,uint32_t *pc)
{
    player_hurt_fixture *fixture=opaque;
    gh_actor_motion_status status=gh_actor_motion_step_00157c18(&fixture->motion,*r->rate,
        GH_STATIC_BINARY32_REFERENCE,ended,pc);
    return status?GH_PLAYER_FRAME_CALLEE:GH_PLAYER_FRAME_OK;
}

typedef struct {
    const gh_title_player_view *actor;
    uint16_t expected_first;
    unsigned first_count,button_attempts;
} player_stagger_sound;

static gh_actor_motion_status stagger_sound(void *opaque,const gh_motion_sound_request *r,
    uint32_t *handle,uint32_t *pc)
{
    player_stagger_sound *fixture=opaque;
    if(r->bank||r->actor!=fixture->actor||r->part||!r->model)return GH_ACTOR_MOTION_ARGUMENT;
    *handle=0;
    *pc=0;
    if(r->program==fixture->expected_first){
        if(fixture->first_count++)return GH_ACTOR_MOTION_ARGUMENT;
        return GH_ACTOR_MOTION_OK;
    }
    if(r->program!=0x8c)return GH_ACTOR_MOTION_ARGUMENT;
    if(!fixture->button_attempts++){
        *pc=0x2cba48;
        return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    return GH_ACTOR_MOTION_OK;
}

static int north_counter_player_take(const gh_player_frame_bindings *bindings,gh_enemy_actor *enemy)
{
    uint8_t *source=enemy->entry.object.view.bytes,*player=bindings->player->view.bytes;
    uint8_t *take=bindings->take_object->bytes,*save=bindings->save.bytes;
    gh_game_init_state *init=bindings->init;
    uint8_t source_before[0x1944],player_before[GH_TITLE_PLAYER_BYTES],take_before[0x64];
    uint8_t heat_before[sizeof(init->heat)];
    uint8_t *save_before=malloc(bindings->save.size);
    CHECK(save_before);
    memcpy(source_before,source,sizeof(source_before));
    memcpy(player_before,player,sizeof(player_before));
    memcpy(take_before,take,sizeof(take_before));
    memcpy(heat_before,init->heat,sizeof(heat_before));
    memcpy(save_before,save,bindings->save.size);
    const gh_game_mt random_before=init->random;
    gh_player_frame_bindings isolated=*bindings;
    isolated.damage_sound=NULL;
    for(unsigned variant=0;variant<17;++variant){
        memcpy(source,source_before,sizeof(source_before));
        memcpy(player,player_before,sizeof(player_before));
        memcpy(take,take_before,sizeof(take_before));
        memcpy(save,save_before,bindings->save.size);
        memcpy(init->heat,heat_before,sizeof(heat_before));
        memcpy(source+0x2fe,&(uint16_t){0x202},2);
        memcpy(source+0x564,&(uint32_t){0x200},4);
        memcpy(source+0x640,&(uint16_t){10},2);
        source[0x1650]=variant==4?4:5;
        memcpy(source+0x16c4,&(uint32_t){variant==5?5:6},4);
        memcpy(source+0x2f4,&(uint32_t){variant==6?0x00011500:0x00017000},4);
        memcpy(source+0x5f4,&(uint32_t){0},4);
        memcpy(source+0x16ec,&(uint32_t){variant==1?50:0},4);
        memcpy(source+0x1870,&(uint32_t){0},4);
        memcpy(source+0x1874,&(uint32_t){20},4);
        memcpy(source+0x1878,&(uint32_t){0x37},4);
        memcpy(source+0x187c,&(uint32_t){UINT32_MAX},4);
        memcpy(source+0x1880,&(uint16_t){0},2);
        const uint32_t power=variant==1||variant==3?30:20;
        memcpy(take+0x40,&(uint32_t){UINT32_MAX},4);
        memcpy(take+0x44,&(uint32_t){0x00370000},4);
        memcpy(take+0x4c,&power,4);
        memcpy(player+0x548,&(uint32_t){variant==2?0x000c0064:0x00640064},4);
        memcpy(player+0x160c,&(uint32_t){0},4);
        memcpy(save+0x1c,&(uint16_t){4500},2);
        save[0x1e]=0;
        save[0x1f]=1;
        memcpy(init->heat,&(float){100},4);
        memset(init->heat+4,0,sizeof(init->heat)-4);
        const int combo=variant>=7;
        const uint32_t selected_power=combo?(variant==8?10:5):power;
        const uint32_t selected_kind=combo&&variant!=8?0x3d:0x37;
        if(combo){
            source[0x1650]=variant==11?4:5;
            memcpy(source+0x640,&(uint16_t){variant==13?9:10},2);
            memcpy(source+0x16c4,&(uint32_t){variant==12?5:6},4);
            memcpy(source+0x2f4,&(uint32_t){variant==16?0x1600:0x00011600},4);
            memcpy(source+0x1874,&(uint32_t){variant==15?6:5},4);
            memcpy(source+0x1878,&(uint32_t){0x3d},4);
            memcpy(source+0x1884,&(uint32_t){0},4);
            memcpy(source+0x1888,&(uint32_t){10},4);
            memcpy(source+0x188c,&(uint32_t){0x37},4);
            memcpy(source+0x1890,&(uint32_t){UINT32_MAX},4);
            memcpy(source+0x1894,&(uint16_t){0},2);
            memcpy(take+0x46,&(uint16_t){(uint16_t)selected_kind},2);
            memcpy(take+0x4c,&(uint32_t){variant==14?6:selected_power},4);
            memcpy(player+0x54a,&(uint16_t){variant==9?1:variant==10?12:100},2);
        }
        gh_game_player_frame frame={.b=isolated,.bound=1,.stage=10,.damage_stage=4,
            .pending_damage=(int32_t)selected_power,.pending_damage_kind=(uint16_t)selected_kind};
        const gh_player_frame_status status=gh_game_player_frame_00108ab0(&frame,&isolated);
        const int rejected=(variant>=3&&variant<=5)||variant>=11;
        const unsigned old_hp=variant==2||variant==10?12:variant==9?1:100;
        if(rejected){
            CHECK(status==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x12c0f8&&
                frame.damage_stage==4&&(word(player+0x548)>>16)==old_hp&&
                (word(save+0x1c)&0xffffu)==4500&&!word(init->heat+4));
        }else{
            const unsigned next_hp=variant==9?0:variant==10?7:variant==8?91:variant==7?95:
                variant==2?1:variant==1?73:82;
            CHECK(status==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x2cba48&&
                frame.damage_stage==6&&(word(player+0x548)>>16)==next_hp&&
                (word(save+0x1c)&0xffffu)==4340&&word(init->heat+4));
            const uint32_t heat=word(init->heat+4);
            CHECK(gh_game_player_frame_00108ab0(&frame,&isolated)==GH_PLAYER_FRAME_UNSUPPORTED&&
                frame.frontier==0x2cba48&&(word(player+0x548)>>16)==next_hp&&
                (word(save+0x1c)&0xffffu)==4340&&word(init->heat+4)==heat);
        }
        CHECK(!memcmp(&init->random,&random_before,sizeof(random_before)));
    }
    memcpy(source,source_before,sizeof(source_before));
    memcpy(player,player_before,sizeof(player_before));
    memcpy(take,take_before,sizeof(take_before));
    memcpy(save,save_before,bindings->save.size);
    memcpy(init->heat,heat_before,sizeof(heat_before));
    free(save_before);
    puts("PASS north EM00 counter Take37 ledger20/boosted30 and combo16 Take3D/5 + Take37/10, lethal HP, score, retry and scoped rejection");
    return 0;
}

static int enemy_give_player_take(gh_disc *disc,const gh_bundle *room_bundle,gh_enemy_actor *enemy,gh_game_title_player *player,
    gh_game_player_init_tail *tail,gh_actor_model *player_model,const uint8_t *pl00,size_t pl00_bytes,
    const gh_hitarea_frame_bindings *ledger_bindings,gh_hitarea_frame *ledger,const gh_effect_create_bindings *effects)
{
    const gh_enemy_actor_bindings *b=&enemy->b;
    const gh_hitarea_object *take=&tail->take_object;
    uint8_t *p=enemy->entry.object.view.bytes;
    gh_game_init_state *init=b->entry.init;
    gh_actor_motion *motion=&enemy->motion.motion;
    gh_actor_motion prior_motion=*motion;
    uint8_t enemy_before[0x1944];
    memcpy(enemy_before,p,sizeof(enemy_before));
    uint32_t pc;
    CHECK(word(p+0x564)==0x20a && p[0x640]==0);
    const gh_object_view *resource=&enemy->entry.resource;
    const size_t mt=word(resource->bytes+0x918),seq=word(resource->bytes+0x91c);
    CHECK(mt==0x30e3c0 && seq==0x30fb80);
    gh_actor_motion_call bind={0};
    CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,motion,&motion->b,mt,seq,0,10,0,1));
    CHECK(!gh_actor_motion_call_step_002a8578(&bind));
    memcpy(p+0x430,&(float){26},4);
    gh_actor_motion_status status=gh_actor_motion_sequence_002c7fd0(motion,1,
        GH_STATIC_BINARY32_REFERENCE,&pc);
    if(status)fprintf(stderr,"enemy original selector15 sample26 status%d pc%08x bank%d program%04x\n",
        status,pc,motion->pending_sound.bank,(uint16_t)motion->pending_sound.program);
    CHECK(!status && (word(p+0x3ac)&3)==2);

    CHECK(!gh_actor_model_update_hierarchy_00149eb8(player_model,GH_STATIC_BINARY32_REFERENCE));
    CHECK(!gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc));
    gh_hitarea_object *give=&enemy->hitareas.units[4];
    const uint8_t *node,*target_position;
    gh_collision_pair_shape box,target;
    CHECK(give->group==1 && take->group==2 && !gh_hitarea_node_at(give,0,&node,&box));
    CHECK(!gh_hitarea_node_at(take,0,&node,&target) &&
        !gh_collision_pair_shape_position(&target,&target_position));
    float old_offset[3],old_size[3],old_origin[3],take_center[3];
    uint8_t old_metadata[16];
    memcpy(old_offset,box.record+0x130,12);memcpy(old_size,box.record+0x1f0,12);
    memcpy(old_origin,p+0xb0,12);memcpy(take_center,target_position,12);
    memcpy(old_metadata,give->bytes+0x40,sizeof(old_metadata));
    /* Original 260B30 class2 at SEQ bit2. Only the controlled test placement
     * changes actor position. The existing factory box and Take publish the hit. */
    float scale,damage_factor;
    memcpy(&scale,p+0x114,4);memcpy(&damage_factor,p+0x76c,4);
    CHECK(scale>0 && damage_factor==1);
    volatile float inverse=1.0f/scale,offset_y=inverse*.7f;
    const float give_offset[3]={0,offset_y,.75f},give_size[3]={.7f,1,1};
    float matrix[16],position[3];
    memcpy(matrix,p+0x80,sizeof(matrix));
    for(unsigned i=0;i<3;++i)position[i]=take_center[i]-matrix[4+i]*give_offset[1]-matrix[8+i]*give_offset[2];
    memcpy(p+0xb0,position,12);
    CHECK(!gh_collision_pair_shape_offset_002bb258(&box,give_offset,&pc));
    CHECK(!gh_collision_pair_box_size_002baaa8(&box,give_size,&pc));
    memcpy(give->bytes+0x10,matrix+8,12);
    memcpy(give->bytes+0x40,&(uint32_t){UINT32_MAX},4);
    memcpy(give->bytes+0x44,&(uint32_t){0x00370000},4);
    memcpy(give->bytes+0x4c,&(uint32_t){15},4);
    CHECK(!gh_hitarea_object_set_active_001fd668(give,1,&pc));
    CHECK(!gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc));
    const gh_hitarea_status hit=gh_hitarea_frame_resume_bound_001fdfd8(init,b->entry.work,1,
        GH_STATIC_BINARY32_REFERENCE,ledger,ledger_bindings,&pc);
    const gh_title_player_view *source=NULL;
    CHECK(!gh_hitarea_object_last_hit_actor(take,&source));
    fprintf(stderr,"enemy Give selector15 take: hit%d pc%08x source%u boxhits%u flags%08x kind%08x damage%u\n",
        hit,pc,source==&enemy->entry.object.view,word(box.record+0xd8),word(take->bytes+0x60),
        word(take->bytes+0x44),word(take->bytes+0x4c));
    CHECK(!hit && !pc && source==&enemy->entry.object.view &&
        word(take->bytes+0x44)==0x00370000 && word(take->bytes+0x4c)==15 &&
        word(take->bytes+0x40)==UINT32_MAX && (word(take->bytes+0x60)&1));
    uint8_t *pl=player->view.bytes;
    uint32_t prior_hp=word(pl+0x548),prior_cooldown=word(pl+0x54c);
    uint8_t heat[sizeof(init->heat)];
    memcpy(heat,init->heat,sizeof(heat));
    CHECK((prior_hp>>16)>15 && (prior_hp&0xffff)>15 && !prior_cooldown);
    gh_scene_at_manager scene_at={0};
    CHECK(!gh_scene_at_initialize_units_002c0f90(&scene_at,room_bundle,b->entry.room_heap,0x100,1));
    memcpy(init->heat,&(float){100},4);
    memset(init->heat+4,0,sizeof(init->heat)-4);
    player_hurt_fixture fixture={.effects=effects};
    gh_audio_registry *registry;
    gh_se_voice_engine *voices;
    gh_se_mix mix;
    max_align_t unused_transport;
    CHECK(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc));
    CHECK(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE));
    CHECK(!gh_se_voice_create(registry,(gh_audio_output *)&unused_transport,&mix,&voices));
    CHECK(!gh_sound_control_from_startup(&fixture.control,disc,registry));
    CHECK(!gh_sound_scene_from_startup(&fixture.scene,&fixture.control,registry));
    gh_actor_attached_sound_bindings audio={voices,&fixture.control,&fixture.scene,b->entry.work,&init->random};
    CHECK(!gh_actor_attached_sound_bind(&fixture.attached,&audio));
    CHECK(!gh_actor_attached_sound_bind_scene_tables(&fixture.attached,b->actors));
    gh_actor_motion_bindings motion_bindings={.model=player_model,.resource=pl00,.resource_bytes=pl00_bytes,
        .work=b->entry.work,.ik_globals=b->ik,.save=b->entry.save,.save_binding_known=1,
        .sound=gh_actor_attached_sound_motion,.sound_context=&fixture.attached};
    pl[0x570]=pl[0x571]=0xff;
    CHECK(!gh_actor_motion_begin_002a8578(&fixture.motion,&motion_bindings,word(pl00+0x28),word(pl00+0x2c),0));
    uint8_t vibration[32][16]={0};
    gh_player_frame_bindings bindings={.player=player,.work=b->entry.work,.init=init,
        .save=b->entry.save,.elf=ledger_bindings->boot_elf,.elf_bytes=ledger_bindings->boot_elf_size,
        .numeric_policy=GH_CAMERA_NATIVE_BINARY32_REFERENCE,.scene_at=&scene_at,.take_binding_known=1,.take_object=take,
        .solids=b->solids,.give_binding_known=1,.give_present_mask=31,.give_objects=tail->give_objects,
        .model=player_model,.resource=pl00,.resource_bytes=pl00_bytes,.rate=b->canonical_rate,
        .initialize_motion=hurt_motion_begin,.advance_motion=hurt_motion_advance,.motion_context=&fixture,
        .damage_sound=hurt_sound_request,.damage_sound_context=&fixture,
        .damage_effect=hurt_effect_create,.damage_abort=hurt_abort,.damage_context=&fixture,
        .damage_vibration_rows=vibration,.auxiliary_bindings_known=1};
    CHECK(!north_counter_player_take(&bindings,enemy));
    /* Earlier player frame owners are already isolated by this focused caller fixture. */
    uint8_t *points=b->entry.save.bytes+0x1c;
    const uint16_t old_points=(uint16_t)word(points);
    memcpy(points,&(uint16_t){200},2);
    gh_game_player_frame frame={.bound=1,.stage=10,.b=bindings};
    const gh_player_frame_status applied=gh_game_player_frame_00108ab0(&frame,&bindings);
    fprintf(stderr,"PL00 original hit prefix status%d pc%08x rawHP%08x original%08x heat%08x\n",
        applied,frame.frontier,word(pl+0x548),prior_hp,word(init->heat+4));
    CHECK(applied==GH_PLAYER_FRAME_CALLEE && frame.frontier==0x2cba48 &&
        frame.damage_stage==6 && frame.pending_damage_kind==0x37 && frame.pending_damage==15);
    const uint32_t next_hp=word(pl+0x548),next_heat=word(init->heat+4);
    CHECK(prior_hp==0x00640064 && next_hp==0x005d0064 && next_heat==0x3f333332 &&
        word(init->heat+8)==next_heat && !word(init->heat+0x14) && (uint16_t)word(points)==40);
    gh_game_mt impact_rng=init->random;
    uint32_t impact_choice;
    CHECK(!gh_game_mt_next_0030f348(&impact_rng,&impact_choice));
    gh_player_frame_status resumed=gh_game_player_frame_00108ab0(&frame,&bindings);
    fprintf(stderr,"PL00 original reaction status%d pc%08x phase%u outerstage%u damage%u effect%u/%u sample%08x sound%u/%u\n",
        resumed,frame.frontier,frame.hurt_phase,frame.stage,frame.damage_stage,fixture.effect.stage,
        fixture.effect.row,word(pl+0x430),fixture.first_voice,fixture.reaction_voice);
    CHECK(resumed==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x1236e8&&frame.stage==17&&
        word(pl+0x548)==next_hp&&word(init->heat+4)==next_heat&&(uint16_t)word(points)==40);
    CHECK(frame.state_entry==0x11aaa0&&frame.hurt_phase==10&&word(pl+0x2f4)==0x00010101&&
        word(pl+0x54c)==0x40400000&&word(pl+0x5f4)==40&&word(pl+0x5f8)==150&&
        word(pl+0x430)==0x3f800000&&fixture.effect.complete&&fixture.effect.count==4);
    static const unsigned hurt_rows[]={0x148,0x150,0x4ec,0x4f4};
    const unsigned hurt_row=hurt_rows[fixture.expected_clip&3u];
    CHECK(fixture.bind.motion_offset==word(pl00+hurt_row) &&
        fixture.motion.sequence_offset==word(pl00+hurt_row+4) && fixture.bind.blend_frames==1);
    const unsigned vibration_shift=word((const uint8_t *)b->entry.work+0x564)&31u;
    const uint32_t vibration_duration=0x60000u<<vibration_shift;
    CHECK(word(vibration[0])==0xff03&&word(vibration[0]+4)==(vibration_duration+1u));
    gh_se_voice_info voice;
    CHECK(fixture.first_voice&&fixture.reaction_voice&&fixture.sound_attempts==3&&
        !gh_se_voice_query(voices,fixture.first_voice,&voice)&&voice.pending&&voice.bank==0&&
        voice.program==(int16_t)(0x6e + impact_choice%9u)&&voice.position_mode==0);
    CHECK(!gh_se_voice_query(voices,fixture.reaction_voice,&voice)&&voice.pending&&voice.bank==3&&
        voice.program==(fixture.expected_voice&1u?7:8)&&voice.adsr1==0x80ff&&voice.adsr2==0x5fcb&&
        voice.position_mode==0&&voice.rate==11025);
    CHECK(gh_game_player_frame_00108ab0(&frame,&bindings)==GH_PLAYER_FRAME_UNSUPPORTED&&
        frame.frontier==0x1236e8&&frame.stage==17&&fixture.sound_attempts==3&&word(pl+0x430)==0x3f800000&&
        word(pl+0x548)==next_hp&&(uint16_t)word(points)==40&&!vibration[1][0]);
    /* Exercise the observed 0601 dispatcher on the same real PL00 model/clip
     * owner, with controlled phase and input at the earlier-frame boundary. */
    gh_game_action_buttons actions={0};
    gh_game_action_buttons_reset_001f72c0(&actions);
    const gh_player_idle_input_bindings idle={.action_buttons=&actions};
    bindings.idle_input_bindings=&idle;
    gh_game_mt after_draw=init->random;
    uint32_t draw;
    CHECK(!gh_game_mt_next_0030f348(&after_draw,&draw));
    player_stagger_sound stagger={.actor=&player->view,.expected_first=(draw&1)?0xcf:0xd0};
    bindings.damage_sound=stagger_sound;
    bindings.damage_sound_context=&stagger;
    fixture.bind=(gh_actor_motion_call){0};
    memset(vibration,0,sizeof(vibration));
    memcpy(pl+0x2f4,&(uint32_t){0x01000601},4);
    uint8_t *work=(uint8_t *)b->entry.work;
    const uint32_t old_buttons=word(work+8);
    memcpy(work+8,&(uint32_t){0},4);
    gh_game_player_frame stagger_frame={.bound=1,.stage=14,.state_entry=0x11a820,.b=bindings};
    CHECK(gh_game_player_frame_00108ab0(&stagger_frame,&bindings)==GH_PLAYER_FRAME_UNSUPPORTED&&
        stagger_frame.stage==15&&stagger_frame.hurt_phase==5&&stagger_frame.frontier==0x2cba48);
    unsigned stagger_row=(draw&1)?0x148:0x150;
    CHECK(fixture.bind.motion_offset==word(pl00+stagger_row)&&!fixture.bind.release_previous&&
        fixture.bind.blend_frames==1&&!memcmp(&init->random,&after_draw,sizeof(after_draw)));
    const gh_player_frame_status staggered=gh_game_player_frame_00108ab0(&stagger_frame,&bindings);
    fprintf(stderr,"PL00 stagger first status%d pc%08x stage%u phase%u frame%08x row%x\n",
        staggered,stagger_frame.frontier,stagger_frame.stage,stagger_frame.hurt_phase,word(pl+0x430),stagger_row);
    CHECK(staggered==GH_PLAYER_FRAME_UNSUPPORTED&&stagger_frame.frontier==0x306900&&
        stagger_frame.stage==16&&word(pl+0x2f4)==0x01010601&&word(pl+0x430)==0x3f800000&&
        (uint16_t)word(pl+0x568)==14&&word(pl+0x15b0)==150&&
        stagger.first_count==1&&stagger.button_attempts==2);
    CHECK(actions.entries[0].priority==11&&actions.entries[0].life==19&&
        actions.entries[0].unknown20==16&&actions.entries[0].flags==1&&
        word(vibration[0]+4)==((0x40000u<<vibration_shift)+1u));
    bindings.effects=&effects->storage;
    fixture.bind=(gh_actor_motion_call){0};
    pl[0x2f6]=2;
    memcpy(work+8,&(uint32_t){0x00100010},4);
    stagger_frame=(gh_game_player_frame){.bound=1,.stage=14,.state_entry=0x11a820,.b=bindings};
    const gh_player_frame_status stagger_loop=gh_game_player_frame_00108ab0(&stagger_frame,&bindings);
    fprintf(stderr,"PL00 stagger loop status%d pc%08x stage%u phase%u frame%08x\n",stagger_loop,
        stagger_frame.frontier,stagger_frame.stage,stagger_frame.hurt_phase,word(pl+0x430));
    CHECK(stagger_loop==GH_PLAYER_FRAME_UNSUPPORTED&&stagger_frame.frontier==0x1236e8&&
        word(pl+0x2f4)==0x01030601&&word(pl+0x15b0)==124&&fixture.bind.blend_frames==10&&
        !fixture.bind.release_previous&&fixture.bind.motion_offset==word(pl00+0x49c));
    memcpy(pl+0x15b0,&(uint32_t){1},4);
    stagger_frame=(gh_game_player_frame){.bound=1,.stage=14,.state_entry=0x11a820,.b=bindings};
    CHECK(gh_game_player_frame_00108ab0(&stagger_frame,&bindings)==GH_PLAYER_FRAME_UNSUPPORTED&&
        stagger_frame.frontier==0x1236e8&&!word(pl+0x2f4)&&(int32_t)word(pl+0x15b0)==-25&&
        !memcmp(&init->random,&after_draw,sizeof(after_draw)));
    memcpy(work+8,&old_buttons,4);
    puts("PASS actual PL00 selector06 motion entry and loop, prompt, inputs, retry and idle return");
    CHECK(!gh_actor_attached_sound_abort(&fixture.attached));
    gh_se_voice_destroy(voices);
    gh_audio_registry_destroy(registry);
    memcpy(points,&old_points,2);
    CHECK(!gh_scene_at_units_release(&scene_at));
    memcpy(pl+0x548,&prior_hp,4);
    memcpy(init->heat,heat,sizeof(heat));
    memcpy(p+0xb0,old_origin,12);memcpy(give->bytes+0x40,old_metadata,sizeof(old_metadata));
    CHECK(!gh_collision_pair_shape_offset_002bb258(&box,old_offset,&pc));
    CHECK(!gh_collision_pair_box_size_002baaa8(&box,old_size,&pc));
    CHECK(!gh_hitarea_object_set_active_001fd668(give,0,&pc));
    *motion=prior_motion;
    CHECK(!gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc));
    CHECK(!gh_hitarea_frame_resume_bound_001fdfd8(init,b->entry.work,1,
        GH_STATIC_BINARY32_REFERENCE,ledger,ledger_bindings,&pc));
    memcpy(p,enemy_before,sizeof(enemy_before));
    return 0;
}

static int selector9_first_steps(const gh_enemy_ems_live *live,const gh_title_player_view *player,
    const void *elf,size_t elf_size,const gh_room_state *room,const gh_scene_nearcheck *navigation,
    const gh_object_opacity_environment *opacity)
{
    gh_enemy_actor *enemy=live->enemy202;
    uint8_t *actor=live->actor->view.bytes;
    const gh_object_view *resource=&enemy->entry.resource;
    const unsigned dependency=word(actor+0x564);
    CHECK(actor[0x640]==10&&dependency==0x200&&!actor[0x17c3]);
    CHECK(gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model));
    CHECK(!gh_enemy_timers_held_weapon(&enemy->timers));
    for(unsigned variant=0;variant<3;variant++){
        memcpy(actor+0x2f4,&(uint32_t){0x00000900|(variant<<24)},4);
        gh_game_mt expected=enemy->entry.b.init->random;
        unsigned side=variant;
        if(variant==2){
            uint32_t draw;
            CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
            side=draw&1u;
        }
        const unsigned row=0xcc+8*side;
        for(unsigned frame=0;frame<2;frame++){
            gh_enemy202_move move={0};
            CHECK(!gh_enemy202_move_bind_opacity(&move,opacity));
            CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
            CHECK(!gh_enemy202_move_bind_room_state(&move,room));
            CHECK(!gh_enemy202_move_bind_player_aux_698(&move,NULL));
            const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
            if(status)fprintf(stderr,"stamp10 selector9 dependency%03x row%03x variant%u frame%u status%d pc%08x stage%u state%08x\n",
                dependency,row,variant,frame,status,move.frontier,move.substate67_stage,word(actor+0x2f4));
            CHECK(!status&&!move.frontier&&move.original_returned&&word(actor+0x2f4)==(0x00010900|(variant<<24)));
            CHECK(word(actor+0x600)==0x42b40000&&word(actor+0x604)==0x42b40000&&
                (word(actor+0x16d0)&0x400)&&word(actor+0x430)==(frame?0x40000000u:0x3f800000u));
            if(!frame)CHECK(move.reaction_resource_offset==row&&move.substate67_motion.blend_frames==10&&
                !move.substate67_motion.flags&&
                move.substate67_motion.motion_offset==word(resource->bytes+row));
            CHECK(!memcmp(&expected,&enemy->entry.b.init->random,sizeof(expected)));
        }
    }
    puts("PASS actual R100 stamp10 selector9 two clip rows, MT cadence, and continuing Move");
    return 0;
}
static int stamp10_return_home(const gh_enemy_ems_live *live,const gh_title_player_view *player,
    const void *elf,size_t elf_size,const gh_room_state *room,const gh_scene_nearcheck *navigation,
    const gh_object_opacity_environment *opacity)
{
    gh_enemy_actor *enemy=live->enemy202;
    uint8_t *actor=live->actor->view.bytes;
    const gh_object_view *resource=&enemy->entry.resource;
    CHECK(actor[0x640]==10&&word(actor+0x564)==0x200);
    memcpy(actor+0x2f4,&(uint32_t){0x00001300},4);
    memcpy(actor+0x16c0,&(uint32_t){0x43e10000},4);
    memcpy(actor+0x16c4,&(uint32_t){6},4);
    memcpy(actor+0x16b0,enemy->entry.object.view.alias_f0,12);
    gh_enemy202_move move={0};
    CHECK(!gh_enemy202_move_bind_opacity(&move,opacity));
    CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
    CHECK(!gh_enemy202_move_bind_room_state(&move,room));
    const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
    if(status)fprintf(stderr,"stamp10 selector13 status%d pc%08x stage%u\n",status,move.frontier,move.substate67_stage);
    CHECK(!status&&move.original_returned&&move.substate67_motion.motion_offset==word(resource->bytes+0xc0)&&
        enemy->motion.motion.sequence_offset==word(resource->bytes+0xc4)&&word(actor+0x2f4)==0x00000300);
    puts("PASS actual R100 stamp10 selector13 EM00 fallback and home arrival");
    return 0;
}
static uint32_t stamp19_effect_clock(void *);
static int retire_stamp19_trans(gh_enemy_ems *,const gh_enemy_ems_live *,uint32_t,
    const gh_effect_create_bindings *,const gh_title_player_view *,gh_game_init_state *,
    gh_game_scene_tables *,const void *,size_t,gh_room_pools *,gh_heap *);

typedef struct {
    gh_effect_create_call call;
    gh_effect_create_bindings bindings;
    unsigned calls;
} rise_effect_probe;

static gh_player_frame_status create_rise_effect(void *context,const gh_player_frame_effect_request *request,
    uint32_t *frontier)
{
    rise_effect_probe *probe=context;
    if(request->kind!=0x3e||request->parameter_bits||request->argument3||
        request->mode!=UINT32_MAX||request->selector!=-1||!request->sequence_scale)
        return GH_PLAYER_FRAME_ARGUMENT;
    const gh_effect_create_request create={.bank=0,.index=0x3e,.actor=request->actor,.mode=-1,.selector=-1};
    ++probe->calls;
    gh_effect_status status=gh_effect_create_actor_sequence_0014fb48(&probe->call,&create,request->sequence_scale);
    if(!status)status=gh_game_effect_create_00306528(&probe->call,&probe->bindings);
    *frontier=probe->call.frontier;
    return !status?GH_PLAYER_FRAME_OK:status==GH_EFFECT_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE;
}

static uint32_t rise_clock(void *context)
{
    return (*(uint32_t *)context)++;
}

typedef struct {unsigned sprite,trail;} player_stun_draw;

static gh_effect_status count_stun_draw(void *context,const gh_effect_trans_packet *packet)
{
    player_stun_draw *draw=context;
    if(!packet->quad_count)return GH_EFFECT_OK;
    if(packet->original_callee==0x2ec398)draw->trail++;
    else if(packet->original_callee==0x2fec38)draw->sprite++;
    return GH_EFFECT_OK;
}

static int player_rise_sequence(gh_disc *disc,const gh_bundle *room,gh_game_title_player *player,
    gh_actor_model *model,const uint8_t *pl,size_t pl_size,gh_game_init_state *init,gh_boot_work *work,
    const void *elf,size_t elf_size,gh_game_scene_tables *actors,const float *atan_coeff)
{
    size_t core_size;
    uint8_t *core=load(disc,"etc/core.dat",&core_size);
    gh_game_effects *effects=calloc(1,sizeof(*effects));
    uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
    CHECK(core&&effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(
        effects,esp,0x100180,emit,0x26060,core,core_size,room));
    uint8_t *raw=player->view.bytes;
    uint8_t before[GH_TITLE_PLAYER_BYTES];
    memcpy(before,raw,sizeof(before));
    const gh_game_mt random=init->random;
    memcpy(raw+0x430,&(uint32_t){0},4);
    memcpy(raw+0x41c,&(uint32_t){UINT32_MAX},4);
    memcpy(raw+0x444,&(uint32_t){0x3f800000},4);
    memcpy(raw+0x3a8,&(uint32_t){0x3f800000},4);
    memcpy(raw+0x434,&(uint32_t){0},4);
    raw[0x420]=0;
    gh_actor_motion motion={.bound=1,.complete=1,.sequence_valid=1,.sequence_offset=word(pl+0x178),
        .b={.model=model,.work=work,.resource=pl,.resource_bytes=pl_size}};
    uint32_t pc;
    CHECK(motion.sequence_offset==0xabd20&&!gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc));
    CHECK((word(raw+0x3ac)>>16)==1&&raw[0x3b0]==0&&raw[0x3b1]==0x3e&&
          word(raw+0x3b4)==UINT32_MAX&&raw[0x3b8]==0xff&&raw[0x3b9]==7);
    rise_effect_probe probe={.bindings={.storage={.effects=effects,.esp=esp,.emitters=emit,
        .esp_bytes=0x100180,.emitter_bytes=0x26060},.work=work,.random=&init->random,.model=model}};
    const gh_player_frame_bindings bindings={.player=player,.init=init,.work=work,.model=model,
        .effect_create=create_rise_effect,.effect_context=&probe};
    gh_game_player_frame frame={.b=bindings,.bound=1,.stage=24};
    const gh_player_frame_status status=gh_game_player_frame_00108ab0(&frame,&bindings);
    fprintf(stderr,"PL00 Rise FX actual status%u pc%08x stage%u effects%u create%08x/%u\n",
        status,frame.frontier,frame.stage,probe.calls,probe.call.frontier,probe.call.stage);
    CHECK(frame.stage==25&&frame.sequence_effect_index==1&&probe.calls==1&&probe.call.complete&&probe.call.original_return);
    gh_effect_emitter_view emitter;
    CHECK(!gh_effect_create_emitter_at(effects,0,&emitter)&&emitter.initialized&&
        emitter.actor==&player->view&&emitter.selector==&player->view&&
        emitter.model==model&&emitter.part==model->parts+27&&
        word(emitter.payload+0x18c)==0x003e0000&&word(emitter.payload+0x110)==UINT32_MAX&&
        word(emitter.payload+0x1e0)==word(raw+0x114));
    CHECK(gh_game_player_frame_00108ab0(&frame,&bindings)==status&&probe.calls==1);
    gh_effects_frame_globals globals={0};
    gh_game_scene_aux profile={0};
    gh_game_effects_frame update={0};
    uint32_t clock=0;
    CHECK(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size));
    const gh_effects_frame_bindings fx={.storage=probe.bindings.storage,.work=work,.init=init,
        .current_player=&player->view,.globals=&globals,.profile=&profile,.clock=rise_clock,
        .clock_context=&clock,.atan_coeff=atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.actors=actors};
    uint32_t seen_child=0;
    for(unsigned age=0;age<60;age++){
        const gh_effect_status result=gh_game_effects_frame_update_0030f228(&update,&fx);
        if(result)fprintf(stderr,"PL00 Rise FX update age%u status%u frontier%08x stage%u emitterStage%u espStage%u\n",
            age,result,update.frontier,update.stage,update.emitter_stage,update.esp_stage);
        CHECK(!result);
        gh_effect_esp_view child;
        if(gh_effect_create_esp_at(effects,0,&child)==GH_EFFECT_OK){
            CHECK(child.initialized&&child.type==0&&child.actor==&player->view&&
                  child.selector==&player->view&&gh_effect_player_attachment_esp_is_bound(effects,&child));
            if(!seen_child){
                gh_game_pl_camera camera={0};
                gh_display_state display={0};
                CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
                CHECK(!gh_display_state_from_elf(&display,elf,elf_size)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));
                float target[3],eye[3];
                memcpy(target,player->view.alias_f0,12);target[1]+=1;
                memcpy(eye,target,12);eye[0]+=2;eye[1]+=2;eye[2]+=7;
                memcpy(camera.fields+0x200,target,12);memcpy(camera.fields+0x210,eye,12);
                const gh_camera_projection_display settings={&display.screen_width,&display.screen_height_bits,
                    &display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
                CHECK(!gh_game_camera_project_00138740(&camera,&settings,&pc));
                gh_game_camera *previous_camera=init->active_camera;
                init->active_camera=camera.identity;
                const gh_effect_sprite_camera sprite={&camera,init,&display,
                    GH_STATIC_BINARY32_REFERENCE,GH_FRAME_CHOP_REFERENCE};
                gh_effect_sprite_projection projected={0};
                const gh_effect_status projected_status=gh_effect_sprite_project_002fe0d8(effects,0,child.serial,&sprite,&projected,&pc);
                init->active_camera=previous_camera;
                if(projected_status)fprintf(stderr,"PL00 Rise projection frontier %08x\n",pc);
                CHECK(!projected_status&&projected.visible);
                float alpha=0;
                float actor_alpha;
                memcpy(&actor_alpha,raw+0x24c,sizeof(actor_alpha));
                const double expected_alpha=(word(raw+0x250)&2u)?0.0:
                    128.0*(double)actor_alpha*raw[0x2b6]*raw[0x2b7]*raw[0x2bc]/(255.0*255.0*255.0);
                CHECK(!gh_effect_actor_sprite_alpha_002fec38(effects,&child,128,0.5f,&alpha,&pc)&&
                      fabs((double)alpha-expected_alpha)<0.0001);
            }
            CHECK(!seen_child||child.serial==seen_child);
            seen_child=child.serial;
        }
    }
    gh_effect_esp_view child;
    CHECK(seen_child&&gh_effect_create_emitter_at(effects,0,&emitter)!=GH_EFFECT_OK&&
          gh_effect_create_esp_at(effects,0,&child)!=GH_EFFECT_OK);
    const gh_effect_release_bindings release={.effects=effects,.esp=esp,.esp_bytes=0x100180,
        .emitters=emit,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=effects};
    const gh_player_frame_bindings stun_bind={.player=player,.init=init,.work=work,.model=model,.effects=&release,.take_binding_known=1};
    memcpy(raw+0x2f4,&(uint32_t){0x01000601},4);
    gh_game_player_frame stun={.b=stun_bind,.bound=1,.stage=16};
    CHECK(gh_game_player_frame_00108ab0(&stun,&stun_bind)==GH_PLAYER_FRAME_UNSUPPORTED&&
        stun.frontier==0x1236e8&&stun.stage==17&&stun.post_state.stun.complete&&stun.post_state.stun.row==2);
    const gh_actor_part *head;
    CHECK(!gh_actor_model_part_at(model,4,&head)&&!gh_effect_create_bind_trail_pools(effects,model->pools));
    for(unsigned slot=0;slot<2;slot++){
        CHECK(!gh_effect_create_emitter_at(effects,slot,&emitter)&&emitter.initialized&&
            emitter.part==head&&emitter.actor==&player->view&&emitter.selector==&player->view&&
            word(emitter.payload+0x18c)==0x00040000&&word(emitter.payload+0x110)==4&&emitter.payload[0x1ec]==4);
    }
    gh_game_pl_camera camera={0};
    gh_display_state display={0};
    CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
    CHECK(!gh_display_state_from_elf(&display,elf,elf_size)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));
    float target[3];
    memcpy(target,head->bytes+0xb0,12);
    const float eye[3]={target[0]+2,target[1]+1,target[2]+5};
    memcpy(camera.fields+0x200,target,12);memcpy(camera.fields+0x210,eye,12);
    const gh_camera_projection_display settings={&display.screen_width,&display.screen_height_bits,
        &display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
    CHECK(!gh_game_camera_project_00138740(&camera,&settings,&pc));
    gh_game_camera *previous_camera=init->active_camera;
    init->active_camera=camera.identity;
    gh_stage_textures *textures=NULL;
    CHECK(!gh_stage_textures_create(&textures));
    player_stun_draw drawn={0};
    const gh_effects_trans_bindings draw={.storage=release,.work=work,.globals=&globals,.display=&display,
        .policy=GH_STATIC_BINARY32_REFERENCE,.cvt_policy=GH_FRAME_CHOP_REFERENCE,.emit=count_stun_draw,
        .context=&drawn,.camera=&camera,.init=init,.textures=textures};
    unsigned stun_sprites=0,stun_trails=0;
    for(unsigned age=0;age<8;age++){
        const gh_effect_status result=gh_game_effects_frame_update_0030f228(&update,&fx);
        if(result)fprintf(stderr,"PL00 stun Update age%u status%u PC%08x em%u emStage%u esp%u espStage%u\n",
            age,result,update.frontier,update.emitter_index,update.emitter_stage,update.esp_index,update.esp_stage);
        CHECK(!result);
        for(unsigned slot=0;slot<1024;slot++){
            if(gh_effect_create_esp_at(effects,slot,&child))continue;
            CHECK(child.initialized&&child.actor==&player->view&&child.selector==&player->view&&
                gh_effect_player_attachment_esp_is_bound(effects,&child));
            if(child.type==0)stun_sprites++;
            else if(child.type==9)stun_trails++;
        }
        gh_game_effects_trans trans={0};
        const gh_effect_status drawn_status=gh_game_effects_trans_002fb310(&trans,&draw);
        if(drawn_status)fprintf(stderr,"PL00 stun Draw age%u status%u PC%08x esp%u\n",
            age,drawn_status,trans.frontier,trans.esp_index);
        CHECK(!drawn_status&&trans.complete);
    }
    CHECK(stun_sprites&&stun_trails&&drawn.sprite&&drawn.trail);
    gh_stage_textures_destroy(textures);
    init->active_camera=previous_camera;
    memcpy(raw+0x2f4,&(uint32_t){0},4);
    stun=(gh_game_player_frame){.b=stun_bind,.bound=1,.stage=16};
    CHECK(gh_game_player_frame_00108ab0(&stun,&stun_bind)==GH_PLAYER_FRAME_UNSUPPORTED&&
        stun.frontier==0x1236e8&&stun.stage==17&&!(word(raw+0x15f4)&0x40));
    for(unsigned slot=0;slot<2;slot++)CHECK(!gh_effect_create_emitter_at(effects,slot,&emitter)&&
        (word(emitter.payload+0x114)&0x40000000)&&emitter.first_esp_child==-1);
    for(unsigned age=0;age<5;age++)CHECK(!gh_game_effects_frame_update_0030f228(&update,&fx));
    for(unsigned slot=0;slot<2;slot++)CHECK(gh_effect_create_emitter_at(effects,slot,&emitter)!=GH_EFFECT_OK);
    for(unsigned slot=0;slot<1024;slot++)CHECK(gh_effect_create_esp_at(effects,slot,&child)!=GH_EFFECT_OK);
    printf("PASS PL00 stun bank0:4 part4, %u sprite / %u trail updates, %u/%u Draw packets, ordered release\n",
        stun_sprites,stun_trails,drawn.sprite,drawn.trail);
    memcpy(raw,before,sizeof(before));
    init->random=random;
    gh_effect_create_forget_on_owner_destroy(effects);
    free(effects);free(esp);free(emit);free(core);
    puts("PASS actual PL00 rise SEQ bank0:3E stage24, actor part27, 60 updates, and native retirement");
    return 0;
}

typedef struct {
    gh_game_effects *owner;
    unsigned warp,trails;
} stamp19_draw_probe;

static gh_effect_status stamp19_draw(void *context,const gh_effect_trans_packet *packet)
{
    stamp19_draw_probe *probe=context;
    gh_effect_esp_view child;
    if(!gh_effect_create_esp_at(probe->owner,packet->slot,&child)&&
       child.serial==packet->serial&&word(child.payload+0x23a)==0x002d0058u){
        if(packet->original_callee==0x2f02b8&&packet->kind==GH_EFFECT_PASS_SCENE_WARP)
            ++probe->warp;
        if((packet->original_callee==0x2ec398||packet->original_callee==0x2edf70)&&packet->quad_count)
            ++probe->trails;
    }
    return GH_EFFECT_OK;
}

static int verify_stamp19_attack_effect(const gh_enemy202_move *move,
    const gh_effect_create_bindings *effects,const gh_enemy_actor *enemy,
    const gh_title_player_view *player,gh_game_init_state *init,
    gh_game_scene_tables *actors,const void *elf,size_t elf_size)
{
    CHECK(move->death_effect_create.complete&&move->death_effect_create.row==4);
    const gh_title_player_view *actor=&enemy->entry.object.view;
    const gh_actor_model *model=&enemy->entry.initialize.model.model;
    const gh_actor_part *part;
    CHECK(!gh_actor_model_part_at(model,15,&part));
    unsigned matched=0;
    for(unsigned slot=0;slot<256;slot++){
        gh_effect_emitter_view emitter;
        if(gh_effect_create_emitter_at(effects->storage.effects,slot,&emitter)||
           word(emitter.payload+0x18c)!=0x002d0058u)continue;
        CHECK(emitter.initialized&&emitter.actor==actor&&emitter.selector==actor&&
            emitter.model==model&&emitter.part==part&&
            word(emitter.payload+0x1e0)==word(actor->bytes+0x114)&&!word(emitter.payload+0x110));
        matched++;
    }
    gh_effect_view est;
    CHECK(!gh_effect_est_at_00306030(effects->storage.effects,0x58,0x2d,&est)&&est.bytes);
    CHECK(word(est.bytes+4)==4&&est.size>=16+4*0x2f0);
    static const uint8_t types[]={0x12,9,9,0x12}, delays[]={45,45,45,50};
    for(unsigned i=0;i<4;i++){
        const uint8_t *row=est.bytes+16+i*0x2f0;
        CHECK(row[0xbe]==15&&row[0xc0]==delays[i]&&row[0x133]==types[i]&&
            word(row+4)==(types[i]==0x12?0x00c00000u:0x00e01000u));
    }
    CHECK(matched==4);
    gh_effects_frame_globals globals={0};
    gh_game_scene_aux profile={0};
    gh_game_effects_frame frame={0};
    uint32_t clock=0;
    CHECK(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size));
    const gh_effects_frame_bindings update={.storage=effects->storage,.work=effects->work,
        .init=init,.current_player=player,.globals=&globals,.profile=&profile,
        .clock=stamp19_effect_clock,.clock_context=&clock,.atan_coeff=effects->atan_coeff,
        .policy=GH_STATIC_BINARY32_REFERENCE,.actors=actors};
    CHECK(!gh_effect_create_bind_trail_pools(effects->storage.effects,model->pools));
    gh_display_state display={0};
    CHECK(!gh_display_state_from_elf(&display,elf,elf_size)&&
        !gh_display_static_initialize_002a48a8(&display,1,0xffff));
    const gh_camera_projection_display projection={&display.screen_width,&display.screen_height_bits,
        &display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
    gh_game_pl_camera camera={0};
    CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
    gh_game_camera *saved_camera=init->active_camera;
    init->active_camera=camera.identity;
    float target[3];
    memcpy(target,part->bytes+0xb0,12);
    const float eye[3]={target[0]+2,target[1]+1,target[2]+5};
    memcpy(camera.fields+0x200,target,12);memcpy(camera.fields+0x210,eye,12);
    uint32_t pc=0;
    CHECK(!gh_game_camera_project_00138740(&camera,&projection,&pc));
    gh_stage_textures *textures=NULL;
    CHECK(!gh_stage_textures_create(&textures));
    stamp19_draw_probe probe={.owner=effects->storage.effects};
    const gh_effects_trans_bindings draw={.storage=effects->storage,.work=effects->work,
        .globals=&globals,.display=&display,.policy=GH_STATIC_BINARY32_REFERENCE,
        .cvt_policy=GH_FRAME_CHOP_REFERENCE,.emit=stamp19_draw,.context=&probe,
        .camera=&camera,.init=init,.textures=textures};
    uint8_t seen=0;
    for(unsigned i=0;i<53;i++){
        gh_effect_status fx=gh_game_effects_frame_update_0030f228(&frame,&update);
        if(fx)fprintf(stderr,"2d Update frame%u status%d pc%08x emitter%u esp%u\n",i+1,fx,frame.frontier,frame.emitter_index,frame.esp_index);
        CHECK(!fx&&!frame.frontier);
        if(i<45)continue;
        for(unsigned slot=0;slot<1024;slot++){
            gh_effect_esp_view child;
            if(gh_effect_create_esp_at(effects->storage.effects,slot,&child)||
               word(child.payload+0x23a)!=0x002d0058u)continue;
            CHECK(child.initialized&&child.actor==actor&&child.selector==actor&&
                gh_effect_attack_esp_is_bound(effects->storage.effects,&child));
            for(unsigned row=0;row<4;row++)if(child.record.bytes==est.bytes+16+row*0x2f0)
                seen|=(uint8_t)(1u<<row);
        }
        gh_game_effects_trans trans={0};
        fx=gh_game_effects_trans_002fb310(&trans,&draw);
        if(fx)fprintf(stderr,"2d Draw f%u status%d pc%08x esp%u\n",i+1,fx,trans.frontier,trans.esp_index);
        CHECK(!fx&&trans.complete);
    }
    init->active_camera=saved_camera;
    gh_stage_textures_destroy(textures);
    fprintf(stderr,"2d seen %x warp%u trails%u\n",seen,probe.warp,probe.trails);
    CHECK(seen==15&&probe.warp>0&&probe.trails>0);
    gh_effect_release_bindings release=effects->storage;
    release.actor_match=gh_effect_create_actor_match;
    release.context=release.effects;
    uint8_t masks[96];
    memcpy(masks,release.emitters+0x26000,sizeof(masks));
    uint32_t frontier;
    unsigned last;
    unsigned active=0;
    for(unsigned slot=0;slot<256;slot++){
        gh_effect_emitter_view emitter;
        if(!gh_effect_create_emitter_at(release.effects,slot,&emitter)&&
            word(emitter.payload+0x18c)==0x002d0058u)++active;
    }
    CHECK(active);
    for(unsigned retry=0;retry<2;retry++){
        CHECK(!gh_game_effect_release_00306200(&release,actor,0,0,&frontier,&last)&&!frontier);
        CHECK(!memcmp(masks,release.emitters+0x26000,sizeof(masks)));
        unsigned stopped=0;
        for(unsigned slot=0;slot<256;slot++){
            gh_effect_emitter_view emitter;
            if(gh_effect_create_emitter_at(release.effects,slot,&emitter)||
               word(emitter.payload+0x18c)!=0x002d0058u)continue;
            CHECK(word(emitter.payload+0x114)&0x40000000u);
            stopped++;
        }
        CHECK(stopped==active);
    }
    puts("PASS original 58:2D scheduled warp and trail children and 306200/302918 release");
    for(unsigned i=0;i<90;i++)
        CHECK(!gh_game_effects_frame_update_0030f228(&frame,&update)&&!frame.frontier);
    for(unsigned slot=0;slot<256;slot++){
        gh_effect_emitter_view emitter;
        CHECK(gh_effect_create_emitter_at(release.effects,slot,&emitter)||
            word(emitter.payload+0x18c)!=0x002d0058u);
    }

    return 0;
}

#define VERIFY(expr) do { if (!(expr)) { fprintf(stderr,"line %d: %s\n",__LINE__,#expr); exit(1); } } while (0)
typedef struct {
 gh_actor_motion motion;
 gh_actor_motion_call call;
 gh_actor_motion_bindings bindings;
 unsigned begins,sounds;
 int block;
 unsigned triangle;
} bridge;
static gh_player_init_status begin_motion(void*ctx,const gh_player_motion_request*r,uint32_t*f)
{
 bridge *b=ctx;
 b->begins++;
 if(b->triangle)VERIFY(r->motion_offset==0x992e0&&r->sequence_candidate_offset==0x9ad20&&
   r->start_frame_bits==0x40a00000u&&r->blend_frames==7&&r->flags==0x40&&r->release_previous_sequence);
 else VERIFY(r->motion_offset==0x955a0&&r->sequence_candidate_offset==0x96520&&
   !r->start_frame_bits&&r->blend_frames==7&&r->flags==0x40&&r->release_previous_sequence);
 if(b->block){b->block=0;*f=0x2a8578;return GH_PLAYER_INIT_UNSUPPORTED;}
 gh_actor_motion_status e=gh_actor_motion_call_open_parameters_002a8578(
  &b->call,&b->motion,&b->bindings,r->motion_offset,r->sequence_candidate_offset,
  r->start_frame_bits,r->blend_frames,r->flags,r->release_previous_sequence);
 if(!e)e=gh_actor_motion_call_step_002a8578(&b->call);
 *f=b->call.frontier;
 return e?GH_PLAYER_INIT_UNSUPPORTED:GH_PLAYER_INIT_OK;
}
static gh_actor_motion_status sound(void *context,const gh_motion_sound_request *r,uint32_t *handle,uint32_t *frontier)
{
 bridge *b=context;
 VERIFY(r->actor==&b->bindings.model->root&&r->model==b->bindings.model&&!r->part);
 if(b->triangle){
  VERIFY(r->bank==0&&r->program==(b->sounds?243:203));
  ++b->sounds;*handle=17;return GH_ACTOR_MOTION_OK;
 }
 VERIFY(r->bank==0&&r->program==(b->sounds<2?203:24));
 b->sounds++;
 if(b->sounds==1){*frontier=0x2cba48;return GH_ACTOR_MOTION_BUSY;}
 *handle=17;
 return GH_ACTOR_MOTION_OK;
}
static gh_player_frame_status advance_motion(void *context,const gh_player_motion_request *r,
 int *ended,uint32_t *frontier)
{
 bridge *b=context;
 gh_actor_motion_status e=gh_actor_motion_step_00157c18(
  &b->motion,*r->rate,GH_STATIC_BINARY32_REFERENCE,ended,frontier);
 return e?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_OK;
}
static gh_player_frame_status strike(void *context,const gh_title_player_view *player,
 gh_hitarea_object give[5],uint32_t *frontier)
{
 (void)context;
 return gh_player_attack_hitarea_0010a438(player,give,frontier)?
        GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_OK;
}
static gh_actor_motion_status triangle_impact_sound(void *context,const gh_motion_sound_request *request,
    uint32_t *handle,uint32_t *frontier)
{
    gh_enemy_actor *enemy=context;
    fprintf(stderr,"Triangle sound %u:%u part %p\n",request->bank,request->program,(const void*)request->part);
    VERIFY(request->actor->bytes==enemy->entry.object.view.bytes&&request->model==enemy->motion.motion.b.model&&
        !request->part&&((request->bank==0&&(request->program==10||request->program==180))||
            (request->bank==1&&(request->program==(int16_t)(word(enemy->entry.object.view.bytes+0x424)&0xffff)||
             request->program==(int16_t)((word(enemy->entry.object.view.bytes+0x424)&0xffff)+8u)))));
    *handle=17;
    *frontier=0;
    return GH_ACTOR_MOTION_OK;
}

static gh_effect_status capture_knockdown(void *ctx,const gh_effect_trans_packet *p){
    unsigned *n=ctx;
    if(*n==15||*n==16){
        if(p->original_callee!=0x2edf70||p->quad_count!=5)return GH_EFFECT_ARGUMENT;
    }else if(p->original_callee!=0x2fec38||p->quad_count!=1)return GH_EFFECT_ARGUMENT;
    ++*n;
    return GH_EFFECT_OK;
}
static int stamp10_roulette_ledger(const gh_enemy_actor_bindings *b,gh_enemy_actor *enemy,
    const gh_title_player_view *player,const gh_hitarea_frame_bindings *lb,gh_hitarea_frame *ledger,
    gh_disc *disc,const gh_bundle *room_bundle,const gh_effect_create_bindings *effects)
{
    uint8_t *e=enemy->entry.object.view.bytes;
    uint8_t saved[0x1944],saved_heat[sizeof(b->entry.init->heat)],projectile_bytes[0x630]={0};
    memcpy(saved,e,sizeof(saved));
    memcpy(saved_heat,b->entry.init->heat,sizeof(saved_heat));
    const gh_game_mt saved_random=b->entry.init->random;
    const uint32_t saved_dependency=enemy->entry.request.dependency_kind;
    gh_title_player_view projectile={0};
    CHECK(!gh_om3be_construct_001b8ff8(projectile_bytes,sizeof(projectile_bytes),&projectile));
    memcpy(projectile_bytes+0x2fe,&(uint16_t){0x3be},2);
    memcpy(projectile_bytes+0x610,&(uint32_t){0x2c},4);
    memcpy(projectile_bytes+0x80,b->shapes.math->identity,64);
    const uint8_t *record,*center;
    gh_collision_pair_shape sphere;
    CHECK(!gh_hitarea_node_at(&enemy->hitareas.units[0],0,&record,&sphere)&&
        !gh_collision_pair_shape_position(&sphere,&center));
    memcpy(projectile_bytes+0xb0,center,12);
    gh_hitarea_object give={0};
    int present,index;
    uint32_t pc;
    const uint32_t zero[3]={0};
    CHECK(!gh_hitarea_object_create_001fe0e8(b->entry.init,&projectile,0,&give,&present,&pc)&&present);
    CHECK(!gh_hitarea_add_sphere_001fdaf0(&give,&b->shapes,projectile_bytes+0x80,
        zero,0x3f000000,&index,&pc)&&index>=0);
    memcpy(give.bytes+0x40,&(uint32_t){UINT32_MAX},4);
    memcpy(give.bytes+0x44,&(uint16_t){0},2);
    memcpy(give.bytes+0x46,&(uint16_t){0x27},2);
    memcpy(give.bytes+0x4c,&(uint32_t){80},4);
    /* The actual OM3BE subtype2C publishes its Give through the ordinary
     * pair/Take owner relation. Never substitute a PL00 source pointer. */
    memcpy(e+0x54c,&(float){0},4);
    CHECK(!gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc));
    CHECK(!gh_hitarea_frame_resume_bound_001fdfd8(b->entry.init,b->entry.work,1,
        GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
    const gh_hitarea_object *body=&enemy->hitareas.units[0];
    const gh_title_player_view *source;
    CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&projectile&&
        body->bytes[0x46]==0x27&&word(body->bytes+0x4c)==80&&word(body->bytes+0x40)==UINT32_MAX);
    for(unsigned mode=0;mode<12;++mode){
        memcpy(e,saved,sizeof(saved));
        memset(b->entry.init->heat,0,sizeof(saved_heat));
        memcpy(b->entry.init->heat,&(float){100},4);
        gh_game_mt_seed_0030f2b0(&b->entry.init->random,4);
        const gh_game_mt initial=b->entry.init->random;
        gh_game_mt expected=initial;
        uint32_t draw;
        CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
        const unsigned stun=15u<<(draw&1u);
        for(unsigned i=0;i<3;++i)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
        enemy->entry.request.dependency_kind=0x200;
        memcpy(e+0x564,&(uint32_t){mode==4?0x201:0x200},4);
        memcpy(e+0x640,&(uint16_t){mode==3?9:10},2);
        e[0x1650]=mode==1?4:5;
        memcpy(e+0x16c4,&(uint32_t){mode==2?5:6},4);
        memcpy(e+0x2f4,&(uint32_t){0x01010700},4);
        if(mode==5)e[0x2f5]=8;
        if(mode==6)e[0x2f6]=0;
        if(mode==7)e[0x2f7]=0;
        memcpy(e+0x54a,&(uint16_t){74},2);
        memcpy(e+0x54c,&(float){0},4);
        memset(e+0x3ac,0,2);
        memset(e+0x17ca,0,2);
        memset(e+0x770,0,4);
        memset(e+0x1734,0,4);
        memset(e+0x1740,0,4);
        memset(e+0x17cc,0,4);
        memset(e+0x5b4,0,4);
        memset(e+0x17a4,0,8);
        memcpy(e+0x16d0,&(uint32_t){0x04200102},4);
        memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
        memcpy(e+0x16e8,&(uint32_t){mode==11?195:175},4);
        memset(e+0x16ec,0,4);
        e[0x17bd]=1;
        memcpy(projectile_bytes+0x2fe,&(uint16_t){mode==9?0x3bd:0x3be},2);
        memcpy(body->bytes+0x4c,&(uint32_t){mode==10?79:80},4);
        gh_enemy202_hit_call hit={0};
        gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,player,mode==8?4:5,&pc);
        if(mode&&mode<11){
            CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x20a178&&!hit.phase&&
                (word(e+0x548)>>16)==74&&!word(b->entry.init->heat+4)&&
                !memcmp(&initial,&b->entry.init->random,sizeof(initial)));
            if(mode<=4){
                CHECK(gh_enemy202_hit_stun_0028ed28(enemy,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&
                    pc==0x208f34&&!word(e+0x5b4));
                gh_enemy202_hit_call impact={.phase=9,.effect=0x27};
                CHECK(gh_enemy202_impact_00271810(&impact,enemy,player,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&
                    pc==0x271810&&impact.phase==9&&!memcmp(&initial,&b->entry.init->random,sizeof(initial)));
            }
            continue;
        }
        if(mode==11){
            CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x26ecd0&&hit.phase==3&&
                !(word(e+0x548)>>16)&&word(e+0x17b4)==80&&word(b->entry.init->heat+4)==0x40400000);
            memcpy(e+0x16e8,&(uint32_t){175},4);
            status=gh_enemy202_hit_0020a178(&hit,enemy,player,5,&pc);
        }
        fprintf(stderr,"stamp10 Roulette mode%u status%u pc%08x phase%u hp%u old%u damage%u total%u/%u state%08x pressure%u heat%08x rng%u\n",
            mode,status,pc,hit.phase,word(e+0x548)>>16,word(e+0x17ac),word(e+0x17b4),
            word(e+0x17a4),word(e+0x17a8),word(e+0x2f4),word(e+0x16e8),
            word(b->entry.init->heat+4),b->entry.init->random.index);
        CHECK(!status&&!pc&&hit.phase==5&&hit.reacted&&hit.effect==0x27&&
            !(word(e+0x548)>>16)&&word(e+0x17ac)==74&&word(e+0x17b4)==80&&
            word(e+0x17a4)==80&&word(e+0x17a8)==80&&word(e+0x2f4)==0x301&&
            word(e+0x16e8)==195&&word(b->entry.init->heat+4)==0x40400000&&
            !memcmp(&initial,&b->entry.init->random,sizeof(initial)));
        CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,5,&pc)&&
            word(e+0x17a4)==80&&word(b->entry.init->heat+4)==0x40400000);
        CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(e+0x5b4)==stun);
        hit.phase=9;
        CHECK(!gh_enemy202_impact_00271810(&hit,enemy,player,&pc)&&hit.phase==10&&
            hit.impact.bank==0x58&&hit.impact.index==0x10&&hit.impact.scale==1&&
            hit.impact.mode==-1&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
        const gh_enemy202_hit_call completed=hit;
        CHECK(!gh_enemy202_impact_00271810(&hit,enemy,player,&pc)&&
            !memcmp(&completed,&hit,sizeof(hit))&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
    }
    /* Reuse this real factory/OM3BE Give->Take ledger to exercise the
     * caller-independent271CA8 manager fork. R103 replay covers the boss. */
    {
        uint8_t impact_actor[sizeof(saved)],impact_heat[sizeof(saved_heat)];
        memcpy(impact_actor,e,sizeof(impact_actor));
        memcpy(impact_heat,b->entry.init->heat,sizeof(impact_heat));
        const gh_game_mt impact_random=b->entry.init->random;
        const uint32_t manager=word(b->entry.init->enemies+0x514);
        const uint32_t boost=word(player->bytes+0x5fc);
        uint8_t *work=(uint8_t *)b->entry.work;
        const uint32_t work590=word(work+0x590),hit_x=word(body->bytes+0x20);
        for(unsigned branch=0;branch<10;++branch){
            memcpy(e,impact_actor,sizeof(impact_actor));
            memcpy(b->entry.init->heat,impact_heat,sizeof(impact_heat));
            b->entry.init->heat[0x10]=(uint8_t)(branch==5);
            memcpy(b->entry.init->enemies+0x514,&(uint32_t){branch==8?0:branch==9?UINT32_MAX:1},4);
            memcpy(player->bytes+0x5fc,&(uint32_t){branch==6?1:0},4);
            memcpy(work+0x590,&(uint32_t){branch==2?work590|0x800u:work590&~0x800u},4);
            memcpy(e+0x3ac,&(uint16_t){branch?0x100:0},2);
            memcpy(e+0x16d4,&(uint32_t){branch==3?word(e+0x16d4)|0x8000u:word(e+0x16d4)&~0x8000u},4);
            e[0x538]=(uint8_t)(branch==4);
            memcpy(body->bytes+0x20,&hit_x,4);
            if(branch==7)memcpy(body->bytes+0x20,&(uint32_t){0x7fc00000},4);
            b->entry.init->random=impact_random;
            gh_game_mt expected_impact=impact_random;uint32_t ignored;
            for(unsigned j=0;j<3;++j)CHECK(!gh_game_mt_next_0030f348(&expected_impact,&ignored));
            uint8_t before[sizeof(saved)];memcpy(before,e,sizeof(before));
            gh_enemy202_hit_call impact={.phase=9,.effect=0x27,.reacted=1};
            gh_actor_motion_status status=gh_enemy202_impact_00271810(&impact,enemy,player,&pc);
            if(branch>=5){
                const uint32_t expected_pc=branch<7?0x271df4:branch==7?0x271518:0x271cf8;
                CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&pc==expected_pc&&impact.phase==9&&
                    !memcmp(before,e,sizeof(before))&&!memcmp(&impact_random,&b->entry.init->random,sizeof(impact_random)));
                if(branch>=8)continue; /* Unknown nonmanager amplified path remains blocked. */
                b->entry.init->heat[0x10]=0;memset(player->bytes+0x5fc,0,4);
                memcpy(body->bytes+0x20,&hit_x,4);
                status=gh_enemy202_impact_00271810(&impact,enemy,player,&pc);
            }
            if(status)fprintf(stderr,"manager Shockwave branch%u status%u pc%08x\n",branch,status,pc);
            CHECK(!status&&!pc&&impact.phase==10&&impact.impact.bank==0&&impact.impact.index==0xc&&
                impact.impact.scale==1&&impact.impact.mode==-1&&!impact.impact.heat_after_critical&&
                !memcmp(before,e,sizeof(before))&&!memcmp(&expected_impact,&b->entry.init->random,sizeof(expected_impact)));
            const gh_enemy202_hit_call completed=impact;
            CHECK(!gh_enemy202_impact_00271810(&impact,enemy,player,&pc)&&!pc&&
                !memcmp(&completed,&impact,sizeof(impact))&&
                !memcmp(&expected_impact,&b->entry.init->random,sizeof(expected_impact)));
            if(branch==1){
                size_t core_size;uint8_t *core=load(disc,"etc/core.dat",&core_size);
                gh_game_effects *local=calloc(1,sizeof(*local));
                uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
                CHECK(core&&local&&esp&&emit&&!gh_game_effects_initialize_00305a68(
                    local,esp,0x100180,emit,0x26060,core,core_size,room_bundle));
                gh_effect_create_bindings bindings=*effects;
                bindings.storage=(gh_effect_release_bindings){.effects=local,.esp=esp,.esp_bytes=0x100180,
                    .emitters=emit,.emitter_bytes=0x26060};
                gh_enemy202_move move={.stage=2,.damage=impact};
                CHECK(!gh_enemy202_move_bind_impact(&move,&bindings));
                gh_actor_motion *motion=&enemy->motion.motion;
                const gh_actor_motion_bindings prior_bindings=motion->b;
                scenery_sound_check cue={.actor=&enemy->entry.object.view};
                motion->b.sound=scenery_sound;motion->b.sound_context=&cue;
                status=gh_enemy202_move_00208be0(&move,enemy,player,lb->boot_elf,lb->boot_elf_size);
                CHECK(status==GH_ACTOR_MOTION_CALLEE&&move.frontier==0x2cba48&&
                    move.damage.phase==11&&move.impact_create.complete&&move.impact_create.row==4&&
                    cue.attempts[0]==1&&move.hit_sound.bank==0&&move.hit_sound.program==10);
                const uint32_t serial=move.impact_create.serial;
                const gh_game_mt after_create=b->entry.init->random;
                const gh_motion_sound_request *pending=cue.pending[0];
                cue.attempts[0]=0; /* Keep the real ledger sound suspended once more. */
                status=gh_enemy202_move_00208be0(&move,enemy,player,lb->boot_elf,lb->boot_elf_size);
                CHECK(status==GH_ACTOR_MOTION_CALLEE&&move.damage.phase==11&&
                    move.impact_create.serial==serial&&cue.pending[0]==pending&&
                    !memcmp(&after_create,&b->entry.init->random,sizeof(after_create))&&
                    !memcmp(before,e,sizeof(before)));
                motion->b=prior_bindings;b->entry.init->random=expected_impact;
                gh_effect_create_forget_on_owner_destroy(local);
                free(emit);free(esp);free(local);free(core);
            }
        }
        memcpy(e,impact_actor,sizeof(impact_actor));
        memcpy(b->entry.init->heat,impact_heat,sizeof(impact_heat));
        b->entry.init->random=impact_random;
        memcpy(b->entry.init->enemies+0x514,&manager,4);memcpy(player->bytes+0x5fc,&boost,4);
        memcpy(work+0x590,&work590,4);memcpy(body->bytes+0x20,&hit_x,4);
    }
    CHECK(!gh_hitarea_shapes_abort_object(&give,&pc)&&!gh_hitarea_object_release_empty_001fe278(&give,&pc));
    CHECK(!gh_hitarea_forget_actor_native(b->entry.init,&projectile));
    memcpy(e,saved,sizeof(saved));
    memcpy(b->entry.init->heat,saved_heat,sizeof(saved_heat));
    b->entry.init->random=saved_random;
    enemy->entry.request.dependency_kind=saved_dependency;
    puts("PASS Roulette14 OM3BE Give27 power80 -> stamp10 lethal Take/stun/impact, 10 scoped negatives and pressure retry");
    return 0;
}
static int stamp10_recoil_devil_ledger(const gh_enemy_actor_bindings *b,gh_enemy_actor *enemy,
    const gh_title_player_view *player,const gh_hitarea_frame_bindings *lb,gh_hitarea_frame *ledger)
{
    gh_game_init_state *init=b->entry.init;
    uint8_t *from=enemy->entry.object.view.bytes;
    uint8_t source_before[0x1944],heat_before[sizeof(init->heat)],save_before[GH_CORE_SAVE_BYTES];
    CHECK(b->entry.save.size>=sizeof(save_before));
    memcpy(source_before,from,sizeof(source_before));
    memcpy(heat_before,init->heat,sizeof(heat_before));
    memcpy(save_before,b->entry.save.bytes,sizeof(save_before));
    const gh_game_mt random_before=init->random;
    const uint32_t manager_before=word(init->enemies+0x514);
    gh_enemy_entry entry={0};entry.b=b->entry;entry.request.dependency_kind=0x220;
    int present,index;uint32_t pc;
    CHECK(!gh_enemy202_allocate_003130e0(&entry.object,b->default_heap,b->entry.work,&present)&&present);
    uint8_t *p=entry.object.view.bytes;
    uint8_t baseline[GH_EM202_BYTES];memcpy(baseline,p,sizeof(baseline));
    gh_enemy_hitareas hitareas={0};
    gh_hitarea_object *body=&hitareas.units[0];
    CHECK(!gh_hitarea_object_create_001fe218(init,&entry.object.view,1,body,&present,&pc)&&present);
    hitareas.created[0]=1;
    const uint8_t *record,*center;gh_collision_pair_shape sphere;
    CHECK(!gh_hitarea_node_at(&enemy->hitareas.units[0],0,&record,&sphere)&&
        !gh_collision_pair_shape_position(&sphere,&center));
    float matrix[16];memcpy(matrix,b->shapes.math->identity,sizeof(matrix));memcpy(matrix+12,center,12);
    const uint32_t zero[3]={0};
    CHECK(!gh_hitarea_add_sphere_001fdaf0(body,&b->shapes,(const uint8_t *)matrix,
        zero,0x3f000000,&index,&pc));
    gh_hitarea_object give={0};
    CHECK(!gh_hitarea_object_create_001fe0e8(init,&enemy->entry.object.view,0,&give,&present,&pc)&&present);
    CHECK(!gh_hitarea_add_sphere_001fdaf0(&give,&b->shapes,(const uint8_t *)matrix,
        zero,0x3f000000,&index,&pc));
    memcpy(give.bytes+0x40,&(uint32_t){UINT32_MAX},4);
    memcpy(give.bytes+0x44,&(uint32_t){0x002e0000},4);
    memcpy(give.bytes+0x4c,&(uint32_t){10},4);
    /* Physical recoil Give publishes the canonical EM00 source to the
     * separately owned EM20 Take. The source remains an EMS actor. */
    memcpy(p+0x54c,&(float){0},4);
    memcpy(p+0x5a8,&(float){1},4);
    memcpy(entry.object.view.alias_f0,center,12);
    CHECK(!gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc));
    CHECK(!gh_hitarea_frame_resume_bound_001fdfd8(init,b->entry.work,1,
        GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
    const gh_title_player_view *source;
    CHECK(!gh_hitarea_object_last_hit_actor(body,&source));
    fprintf(stderr,"recoil ledger source%d kind%u power%u flags%08x actorflags%08x/%08x\n",
        source==&enemy->entry.object.view,body->bytes[0x46],word(body->bytes+0x4c),
        word(body->bytes+0x60),word(from+0x250),word(p+0x250));
    CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&enemy->entry.object.view&&
        body->bytes[0x46]==0x2e&&word(body->bytes+0x4c)==10&&word(body->bytes+0x60)==3);
    const uint32_t thresholds[5]={1000,3000,4000,4000,5000};
    for(unsigned mode=0;mode<12;++mode){
        memcpy(from,source_before,sizeof(source_before));memcpy(p,baseline,sizeof(baseline));
        memcpy(entry.object.view.alias_f0,center,12);
        memset(init->heat,0,sizeof(init->heat));memcpy(init->heat,&(float){100},4);
        memcpy(init->enemies+0x514,&(uint32_t){2},4);
        memcpy(b->entry.save.bytes+0x1c,&(uint16_t){4500},2);
        gh_game_mt_seed_0030f2b0(&init->random,4);
        const gh_game_mt initial=init->random;
        gh_game_mt after_stun=initial,expected;
        uint32_t draw;
        if(mode==2)CHECK(!gh_game_mt_next_0030f348(&after_stun,&draw));
        CHECK(!gh_game_mt_next_0030f348(&after_stun,&draw));
        const unsigned stun=8u<<(draw&1u);
        expected=after_stun;
        for(unsigned i=0;i<3;++i)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
        memcpy(from+0x564,&(uint32_t){0x200},4);memcpy(from+0x640,&(uint16_t){mode==5?9:10},2);
        from[0x1650]=mode==3?4:5;memcpy(from+0x16c4,&(uint32_t){mode==4?5:6},4);
        memcpy(from+0x54a,&(uint16_t){mode==6?1:0},2);
        memcpy(from+0x2f4,&(uint32_t){0x00010301},4);
        memcpy(from+0x17b4,&(uint32_t){mode==7?79:80},4);
        memcpy(p+0x2fe,&(uint16_t){0x220},2);memcpy(p+0x564,&(uint32_t){0x220},4);
        memcpy(p+0x640,&(uint16_t){0xff},2);
        memcpy(p+0x548,&(uint32_t){0x010e0132},4);
        memcpy(p+0x2f4,&(uint32_t){mode==9?0x00010700:0x00010000},4);
        memset(p+0x3ac,0,2);memset(p+0x54c,0,4);memset(p+0x770,0,4);
        memset(p+0x1734,0,4);memset(p+0x1740,0,4);memset(p+0x17ca,0,2);
        memset(p+0x17cc,0,4);if(mode==1)memcpy(p+0x17cc,&(float){1},4);
        memcpy(p+0x5b4,&(uint32_t){12},4);memset(p+0x5b8,0,4);memset(p+0x17a4,0,8);
        memcpy(p+0x16d0,&(uint32_t){0x04200502},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
        memcpy(p+0x16e8,&(uint32_t){175},4);memset(p+0x16ec,0,4);
        p[0x17bd]=1;p[0x17bc]=mode==2?1:0;
        memcpy(body->bytes+0x4c,&(uint32_t){mode==8?11:10},4);
        memcpy(body->bytes+0x44,&(uint16_t){mode==10?1:0},2);
        gh_enemy202_hit_call hit={0};
        gh_actor_motion_status status=gh_enemy_devil_hit_0020a178(&hit,&entry,&hitareas,
            b->actors,player,5,&pc);
        if(mode>=3&&mode<=10){
            CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x20a178&&!hit.phase&&
                (word(p+0x548)>>16)==270&&!memcmp(&initial,&init->random,sizeof(initial)));
            continue;
        }
        /* 20A7FC is slti s3,10. Power ten takes the +20 arm. */
        CHECK(!status&&!pc&&hit.phase==5&&hit.reacted&&hit.effect==0x2e&&
            (word(p+0x548)>>16)==260&&word(p+0x17ac)==270&&word(p+0x17b4)==10&&
            word(p+0x17a4)==10&&word(p+0x17a8)==10&&word(p+0x16e8)==195&&word(p+0x2f4)==0x1101);
        const uint32_t hit_x=word(body->bytes+0x20);
        if(mode==11)memcpy(body->bytes+0x20,&(float){NAN},4);
        status=gh_enemy_devil_take_post_00208be0(&hit,&entry,&hitareas,player,(const uint8_t *)thresholds,&pc);
        if(mode==11){
            CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x271518&&hit.phase==9&&
                !memcmp(&after_stun,&init->random,sizeof(after_stun)));
            memcpy(body->bytes+0x20,&hit_x,4);
            status=gh_enemy_devil_take_post_00208be0(&hit,&entry,&hitareas,player,(const uint8_t *)thresholds,&pc);
        }
        CHECK(!status&&!pc&&hit.phase==10&&hit.impact.bank==0&&hit.impact.index==0xc&&
            !hit.impact.heat_after_critical&&word(p+0x5b4)==12+(mode==1?0:stun)&&
            (word(b->entry.save.bytes+0x1c)&0xffff)==4508&&!memcmp(&expected,&init->random,sizeof(expected)));
        const gh_enemy202_hit_call completed=hit;
        CHECK(!gh_enemy_devil_take_post_00208be0(&hit,&entry,&hitareas,player,(const uint8_t *)thresholds,&pc)&&
            !memcmp(&hit,&completed,sizeof(hit))&&!memcmp(&expected,&init->random,sizeof(expected))&&
            (word(p+0x548)>>16)==260&&word(p+0x17a4)==10);
    }
    CHECK(!gh_hitarea_shapes_abort_object(&give,&pc)&&!gh_hitarea_object_release_empty_001fe278(&give,&pc));
    CHECK(!gh_hitarea_shapes_abort_object(body,&pc)&&!gh_hitarea_object_release_empty_001fe278(body,&pc));
    CHECK(!gh_hitarea_forget_actor_native(init,&entry.object.view)&&!gh_game_title_player_release(&entry.object));
    memcpy(from,source_before,sizeof(source_before));memcpy(init->heat,heat_before,sizeof(heat_before));
    memcpy(b->entry.save.bytes,save_before,sizeof(save_before));init->random=random_before;
    memcpy(init->enemies+0x514,&manager_before,4);
    puts("PASS canonical stamp10 recoil Give2E10 -> Devil HP270/260, ordinary base8 MT/timer, manager CORE0:C, 8 scoped negatives and post retry");
    return 0;
}
static int west_at3_boosted_triangle_impact(gh_enemy_actor *enemy,const gh_title_player_view *player)
{
    uint8_t *actor=enemy->entry.object.view.bytes;
    gh_game_init_state *init=enemy->entry.b.init;
    gh_hitarea_object *body=&enemy->hitareas.units[0];
    const gh_title_player_view *source=NULL;
    CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==player&&
        body->bytes[0x46]==0x12&&word(body->bytes+0x4c)==12&&!word(body->bytes+0x40));
    uint8_t saved[0x1944],take[16],saved_heat[sizeof(init->heat)];
    memcpy(saved,actor,sizeof(saved));memcpy(take,body->bytes+0x40,sizeof(take));
    memcpy(saved_heat,init->heat,sizeof(saved_heat));
    const gh_enemy_request request=enemy->entry.request;
    const gh_game_mt random=init->random;
    const uint8_t heat=init->heat[0x10];
    const uint32_t boost=word(player->bytes+0x5fc),manager=word(init->enemies+0x514);
    const gh_title_player_view foreign_player=*player;
    /* Actual m5880 tick8228 arrives through the real skill29 ledger with
     * HP2, boost77, and the ordinary EM02 attack before the lethal Take. */
    enemy->entry.request.dependency_kind=0x202;enemy->entry.request.entry_number=32;
    memcpy(actor+0x564,&(uint32_t){0x202},4);memcpy(actor+0x640,&(uint16_t){32},2);
    actor[0x1650]=0;memset(actor+0x16c4,0,4);
    memcpy(actor+0x2f4,&(uint32_t){0x00011500},4);
    memcpy(actor+0x54a,&(uint16_t){2},2);memset(actor+0x54c,0,4);
    memset(actor+0x3ac,0,2);memset(actor+0x17ca,0,2);
    memset(actor+0x770,0,4);memset(actor+0x1734,0,4);memset(actor+0x1740,0,4);
    memcpy(actor+0x16d0,&(uint32_t){0x24200102},4);
    memcpy(actor+0x16d4,&(uint32_t){0x08000400},4);
    memcpy(actor+0x16e8,&(uint32_t){175},4);memset(actor+0x16ec,0,4);
    actor[0x17bc]=actor[0x17bd]=1;
    memcpy(player->bytes+0x5fc,&(uint32_t){77},4);memset(init->enemies+0x514,0,4);
    init->heat[0x10]=0;
    gh_enemy202_hit_call lethal={0};uint32_t lethal_pc;
    CHECK(!gh_enemy202_hit_0020a178(&lethal,enemy,player,3,&lethal_pc)&&!lethal_pc&&
        lethal.phase==5&&lethal.reacted&&lethal.effect==0x12&&!(word(actor+0x548)>>16)&&
        word(actor+0x17ac)==2&&word(actor+0x17b4)==12&&word(actor+0x2f4)==0x701&&
        !memcmp(&random,&init->random,sizeof(random)));
    CHECK(!gh_enemy202_hit_0020a178(&lethal,enemy,player,3,&lethal_pc)&&
        !(word(actor+0x548)>>16)&&word(actor+0x17ac)==2&&!memcmp(&random,&init->random,sizeof(random)));
    lethal.phase=9;
    gh_game_mt expected_lethal=random;uint32_t ignored_lethal;
    for(unsigned i=0;i<3;++i)CHECK(!gh_game_mt_next_0030f348(&expected_lethal,&ignored_lethal));
    CHECK(!gh_enemy202_impact_00271810(&lethal,enemy,player,&lethal_pc)&&!lethal_pc&&
        lethal.phase==10&&lethal.impact.bank==0&&lethal.impact.index==0x40&&
        !memcmp(&expected_lethal,&init->random,sizeof(expected_lethal)));
    const gh_enemy202_hit_call completed_lethal=lethal;
    CHECK(!gh_enemy202_impact_00271810(&lethal,enemy,player,&lethal_pc)&&
        !memcmp(&completed_lethal,&lethal,sizeof(lethal))&&!memcmp(&expected_lethal,&init->random,sizeof(expected_lethal)));
    /* Three original frames later the still-published skill29 Give hits
     * the same HP0 actor in 0701/phase1. This is a new request, not a
     * retry of the first hit, and must retain its own original draws. */
    memcpy(actor+0x2f4,&(uint32_t){0x00010701},4);memcpy(actor+0x3ac,&(uint16_t){4},2);
    memcpy(actor+0x16d0,&(uint32_t){0x24201102},4);
    memcpy(actor+0x16d4,&(uint32_t){0x08000000},4);memset(actor+0x54c,0,4);
    memset(actor+0x17cc,0,4);memset(actor+0x5b4,0,4);
    memcpy(player->bytes+0x5fc,&(uint32_t){74},4);
    const uint32_t damage_total=word(actor+0x17a4),other_total=word(actor+0x17a8);
    gh_enemy202_hit_call repeated={0};
    CHECK(!gh_enemy202_hit_0020a178(&repeated,enemy,player,3,&lethal_pc)&&!lethal_pc&&
        repeated.phase==5&&repeated.reacted&&repeated.effect==0x12&&
        !(word(actor+0x548)>>16)&&!word(actor+0x17ac)&&word(actor+0x17b4)==12&&
        word(actor+0x17a4)==damage_total+12&&word(actor+0x17a8)==other_total+12&&
        word(actor+0x2f4)==0x00010701&&!memcmp(&expected_lethal,&init->random,sizeof(expected_lethal)));
    uint8_t repeated_actor[0x1944],repeated_heat[sizeof(init->heat)];
    memcpy(repeated_actor,actor,sizeof(repeated_actor));memcpy(repeated_heat,init->heat,sizeof(repeated_heat));
    CHECK(!gh_enemy202_hit_0020a178(&repeated,enemy,player,3,&lethal_pc)&&
        !memcmp(repeated_actor,actor,sizeof(repeated_actor))&&!memcmp(repeated_heat,init->heat,sizeof(repeated_heat))&&
        !memcmp(&expected_lethal,&init->random,sizeof(expected_lethal)));
    uint32_t stun_draw;CHECK(!gh_game_mt_next_0030f348(&expected_lethal,&stun_draw));
    CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&lethal_pc)&&
        word(actor+0x5b4)==(15u<<(stun_draw&1u))&&!memcmp(&expected_lethal,&init->random,sizeof(expected_lethal)));
    for(unsigned i=0;i<3;++i)CHECK(!gh_game_mt_next_0030f348(&expected_lethal,&ignored_lethal));
    repeated.phase=9;
    CHECK(!gh_enemy202_impact_00271810(&repeated,enemy,player,&lethal_pc)&&!lethal_pc&&
        repeated.phase==10&&repeated.impact.bank==0&&repeated.impact.index==0x40&&
        !memcmp(&expected_lethal,&init->random,sizeof(expected_lethal)));
    const gh_enemy202_hit_call completed_repeat=repeated;
    CHECK(!gh_enemy202_impact_00271810(&repeated,enemy,player,&lethal_pc)&&
        !memcmp(&completed_repeat,&repeated,sizeof(repeated))&&!memcmp(&expected_lethal,&init->random,sizeof(expected_lethal)));
    for(unsigned lethal_mode=0;lethal_mode<3;++lethal_mode)for(unsigned mode=0;mode<20;++mode){
        if(!lethal_mode&&mode==18)continue;
        memcpy(actor,saved,sizeof(saved));memcpy(body->bytes+0x40,take,sizeof(take));
        memcpy(init->heat,saved_heat,sizeof(saved_heat));
        init->random=random;init->heat[0x10]=(uint8_t)(mode==15);
        memcpy(init->enemies+0x514,&(uint32_t){mode==16?1:0},4);
        memcpy(player->bytes+0x5fc,&(uint32_t){mode==1?600:mode==2?1:mode==3?0:lethal_mode==2?74:lethal_mode?77:589},4);
        enemy->entry.request.dependency_kind=mode==5?0x203:0x202;
        enemy->entry.request.entry_number=32;
        memcpy(actor+0x564,&enemy->entry.request.dependency_kind,4);
        memcpy(actor+0x214,&(uint32_t){mode==17?0:0x4479c8},4);
        memcpy(actor+0x2fe,&(uint16_t){0x202},2);
        memcpy(actor+0x640,&(uint16_t){mode==4?31:32},2);
        actor[0x1650]=(uint8_t)(mode==6);
        memcpy(actor+0x16c4,&(uint32_t){mode==7?2:0},4);
        const uint32_t reaction=lethal_mode?0x701:0x101;
        memcpy(actor+0x2f4,&(uint32_t){reaction|(mode==8?0x20000:mode==9?0x1000000:lethal_mode==2?0x10000:0)},4);
        memcpy(actor+0x54a,&(uint16_t){lethal_mode?(mode==18?1:0):56},2);
        memcpy(actor+0x3ac,&(uint16_t){mode==14?0x100:0},2);
        memcpy(actor+0x16d0,&(uint32_t){0x24200102},4);
        memcpy(actor+0x16d4,&(uint32_t){0x08000400},4);
        if(mode==10)memcpy(body->bytes+0x4c,&(uint32_t){11},4);
        if(mode==11)memcpy(body->bytes+0x40,&(uint32_t){UINT32_MAX},4);
        if(mode==12)memcpy(body->bytes+0x46,&(uint16_t){7},2);
        if(mode==19)memcpy(actor+0x2f4,&(uint32_t){0x00010101},4);
        gh_enemy202_hit_call call={.phase=9,.effect=0x12};uint32_t pc;
        const gh_game_mt before=init->random;
        gh_actor_motion_status status=gh_enemy202_impact_00271810(&call,enemy,
            mode==13?&foreign_player:player,&pc);
        if(mode>=4){
            CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x271810&&call.phase==9&&
                !memcmp(&before,&init->random,sizeof(before)));
        }else{
            gh_game_mt expected=before;uint32_t ignored;
            for(unsigned i=0;i<3;++i)CHECK(!gh_game_mt_next_0030f348(&expected,&ignored));
            CHECK(!status&&!pc&&call.phase==10&&(word(actor+0x548)>>16)==(lethal_mode?0:56)&&
                call.impact.bank==(mode==3?0x58:0)&&call.impact.index==(mode==3?0x10:0x40)&&
                !call.impact.heat_after_critical&&call.impact.scale==1&&call.impact.mode==-1&&
                !memcmp(&expected,&init->random,sizeof(expected)));
            const gh_enemy202_hit_call completed=call;
            CHECK(!gh_enemy202_impact_00271810(&call,enemy,player,&pc)&&
                !memcmp(&completed,&call,sizeof(call))&&!memcmp(&expected,&init->random,sizeof(expected)));
        }
    }
    memcpy(actor,saved,sizeof(saved));memcpy(body->bytes+0x40,take,sizeof(take));
    enemy->entry.request=request;init->random=random;memcpy(init->heat,saved_heat,sizeof(saved_heat));init->heat[0x10]=heat;
    memcpy(player->bytes+0x5fc,&boost,4);memcpy(init->enemies+0x514,&manager,4);
    puts("PASS real at3 lethal/repeated dying Triangle ledger, 59 standing/lethal phase0/1 cases, 1+3 MT and per-request retry");
    return 0;
}

typedef struct {gh_enemy_actor *enemy;unsigned calls;} em0a_front_audio;
static gh_actor_motion_status em0a_front_record_sound(void *context,const gh_motion_sound_request *request,
    uint32_t *handle,uint32_t *pc)
{
    em0a_front_audio *q=context;
    VERIFY(request->model==&q->enemy->entry.initialize.model.model&&
      request->actor->bytes==q->enemy->entry.object.view.bytes&&!request->part);
    ++q->calls;*handle=q->calls;*pc=0;
    fprintf(stderr,"EM0A_FRONT_CUE %d:%d\n",request->bank,request->program);
    return GH_ACTOR_MOTION_OK;
}

typedef struct {const gh_actor_model *model;const gh_title_player_view *actor;unsigned calls;int blocked;} em0a_recover_cue;
static gh_actor_motion_status em0a_recover_sound(void *context,const gh_motion_sound_request *request,uint32_t *handle,uint32_t *pc)
{
 em0a_recover_cue *cue=context;
 CHECK(request->model==cue->model&&request->actor==cue->actor&&request->bank==0&&request->program==0x7c);
 cue->calls++;*handle=0;*pc=cue->blocked?0x2cba48:0;
 return cue->blocked?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_OK;
}
/* Retained real Triangle Take produced by the original player/collision path.
 * This isolates its recovery continuation; no fabricated owner or Take bytes. */
static int check_registered_em0a_recover(gh_enemy_actor *enemy,gh_game_title_player *player,const uint8_t *elf,size_t elf_size)
{
 uint8_t *e=enemy->entry.object.view.bytes,*p=player->view.bytes;
 gh_hitarea_object *body=&enemy->hitareas.units[0];gh_game_init_state *init=enemy->entry.b.init;
 const unsigned packet_effect=death_half(body->bytes+0x46);
 CHECK(packet_effect==7||gh_enemy_em0a_triangle_take(enemy,e));
 fprintf(stderr,"RECOVER_RESOURCE span%zu extent%zu motion%zu\n",enemy->entry.resource.size,enemy->entry.resource.file_extent,enemy->motion.motion.b.resource_bytes);
 uint8_t *saved=malloc(enemy->entry.object.view.size),*saved_player=malloc(player->view.size);
 CHECK(saved&&saved_player);memcpy(saved,e,enemy->entry.object.view.size);memcpy(saved_player,p,player->view.size);
 uint8_t saved_body[0x64],saved_heat[sizeof(init->heat)];memcpy(saved_body,body->bytes,sizeof(saved_body));memcpy(saved_heat,init->heat,sizeof(saved_heat));
 const uint8_t *boot=enemy->entry.b.boot_elf;const size_t boot_size=enemy->entry.b.boot_elf_bytes;
 enemy->entry.b.boot_elf=elf;enemy->entry.b.boot_elf_bytes=elf_size;
 const gh_game_mt random=init->random;const gh_actor_motion_bindings bindings=enemy->motion.motion.b;
 const gh_object_view resource=enemy->entry.resource;
 const uint8_t *initializer_resource=enemy->entry.initialize.model.resource;
 CHECK(resource.size<=SIZE_MAX-16);uint8_t *padded=malloc(resource.size+16);CHECK(padded);
 memcpy(padded,resource.bytes,resource.size);memset(padded+resource.size,0,16);
 gh_actor_model *model=&enemy->entry.initialize.model.model;
 gh_actor_model *identity=model->native_identity;const uint8_t published=enemy->entry.published;
 float epos[3],ppos[3];memcpy(epos,enemy->entry.object.view.alias_f0,12);memcpy(ppos,player->view.alias_f0,12);
 for(unsigned variant=0;variant<2;++variant)for(unsigned test=0;test<31;++test){
  memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);memcpy(body->bytes,saved_body,sizeof(saved_body));
  memcpy(init->heat,saved_heat,sizeof(saved_heat));init->heat[0x10]=0;gh_game_mt_seed_0030f2b0(&init->random,123);
  enemy->motion.motion.b=bindings;enemy->entry.resource=resource;enemy->entry.initialize.model.resource=initializer_resource;model->native_identity=identity;enemy->entry.published=published;
  memcpy(enemy->entry.object.view.alias_f0,(float[]){0,0,0},12);memcpy(player->view.alias_f0,(float[]){0,0,1},12);
  memcpy(e+0x104,&(float){0},4);memcpy(e+0x760,&(float){0.5f},4);memset(p+0x5fc,0,4);
  memcpy(e+0x2f4,&(uint32_t){0x00016900u|(variant<<24)},4);memcpy(e+0x54a,&(uint16_t){28},2);memcpy(e+0x548,&(uint16_t){74},2);
  memcpy(e+0x17ac,&(uint32_t){40},4);memcpy(e+0x17b4,&(uint32_t){12},4);
  memcpy(e+0x16d0,&(uint32_t){0x04202402},4);memcpy(e+0x16d4,&(uint32_t){0x08000000},4);memset(e+0x3ac,0,2);
  e[0x17bd]=1;e[0x17bc]=1;e[0x17b9]=e[0x17ba]=e[0x17bb]=1;
  memcpy(e+0x173c,&(float){test==1?0.0f:test==2?-0.0f:(test==3||test==26)?12.0f:-0.333f},4);
  memcpy(e+0x17c4,&(uint32_t){123},4);memcpy(e+0x17c8,&(uint32_t){0x56781234},4);e[0x17bf]=0xa5;
  em0a_recover_cue cue={.model=model,.actor=&enemy->entry.object.view,.blocked=1};
  enemy->motion.motion.b.sound=em0a_recover_sound;enemy->motion.motion.b.sound_context=&cue;
  if(test==4)model->native_identity=NULL;
  if(test==5)enemy->entry.published=0;
  if(test==6)enemy->motion.motion.b.model=NULL;
  if(test==7)enemy->motion.motion.b.resource=NULL;
  if(test==8)enemy->entry.resource.file_extent_known=0;
  if(test==9)enemy->entry.resource.file_extent=enemy->entry.resource.size+1;
  if(test==10)memcpy(body->bytes+0x4c,&(uint32_t){11},4);
  if(test==11)memcpy(body->bytes+0x44,&(uint16_t){11},2);
  if(test==12)memcpy(body->bytes+0x40,&(uint32_t){1},4);
  if(test==13)memcpy(body->bytes+0x60,&(uint32_t){1},4);
  if(test==14)memcpy(p+0x214,&(uint32_t){0},4);
  if(test==15)e[0x2f7]=(uint8_t)!variant;
  if(test==16)e[0x2f6]=2;
  if(test==17)memcpy(e+0x760,&(float){2},4);
  if(test==18)memcpy(player->view.alias_f0,(float[]){0,0,-1},12);
  if(test==19)init->heat[0x10]=1;
  if(test==20)memcpy(p+0x5fc,&(uint32_t){1},4);
  if(test==22)memcpy(e+0x173c,&(uint32_t){0x7fc12345},4);
  if(test==23)memcpy(e+0x760,&(uint32_t){0x3fc90fdb},4);
  if(test==24)memcpy(player->view.alias_f0,(float[]){1,0,0},12);
  if(test==25)memcpy(player->view.alias_f0,(float[]){-1,0,0},12);
  /* Same complete authored file, now borrowed inside a legitimately larger
   * allocated host span. This catches size-vs-file_extent confusion. */
  if(test==28||test==29){
   enemy->entry.resource.bytes=padded;enemy->entry.resource.size=resource.size+16;
   enemy->entry.initialize.model.resource=padded;enemy->motion.motion.b.resource=padded;
   enemy->motion.motion.b.resource_bytes=test==28?resource.file_extent:resource.size+16;
  }
  if(test==30)e[0x2f7]=2;
  unsigned rank=test==21?3:test>=26?2:1;
  const uint32_t timer_bits=word(e+0x173c);
  gh_game_mt before=init->random;gh_enemy202_hit_call call={.phase=3,.effect=(uint8_t)packet_effect};uint32_t pc;
  const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,rank,&pc);
  if(test<3||test==15||test==24||test==25||test==27||(test==28&&packet_effect==0x12)){
   fprintf(stderr,"RECOVER_CASE %u variant%u status%u pc%08X callphase%u reacted%u state%08X HP%u MT%u/%u owner%d\n",test,variant,status,pc,call.phase,call.reacted,word(e+0x2f4),word(e+0x548)>>16,init->random.index,before.index,gh_enemy_em0a_triangle_take(enemy,e));
   CHECK(!status&&!pc&&call.phase==5&&call.reacted&&word(e+0x2f4)==0x6f00&&word(e+0x173c)==timer_bits&&(word(e+0x548)>>16)==40&&!cue.calls&&!memcmp(&before,&init->random,sizeof(before)));
   const gh_enemy202_hit_call completed=call;CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,rank,&pc)&&!memcmp(&call,&completed,sizeof(call))&&!memcmp(&before,&init->random,sizeof(before)));
  }else if(test==3||test==26){
   uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&before,&draw));
   CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x2cba48&&call.phase==42&&cue.calls==1&&(word(e+0x548)>>16)==40&&word(e+0x2f4)==0x01006900&&word(e+0x173c)==0x41400000&&!memcmp(&before,&init->random,sizeof(before)));
   CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player->view,rank,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&cue.calls==2&&!memcmp(&before,&init->random,sizeof(before)));
   cue.blocked=0;CHECK(!gh_game_mt_next_0030f348(&before,&draw));
   CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,rank,&pc)&&call.phase==5&&cue.calls==3&&word(e+0x17c4)==UINT32_MAX&&word(e+0x17c8)==0x56780000&&e[0x17bf]==draw%3&&!memcmp(&before,&init->random,sizeof(before)));
  }else{
   fprintf(stderr,"RECOVER_REJECT test%u variant%u status%u state%08X pc%08X phase%u MT%u/%u\n",test,variant,status,word(e+0x2f4),pc,call.phase,init->random.index,before.index);
   if(test<=14||test==29||test==30||(test==28&&packet_effect==7))CHECK(!memcmp(&before,&init->random,sizeof(before))&&(word(e+0x548)>>16)==28);
   CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&word(e+0x2f4)!=0x6f00&&!cue.calls);
  }
 }
 if(packet_effect==7)printf("PASS MD2 recovery Give07/%u/%u variants0/1: all original30 vectors retained plus variant2 refusal; timer<=0 unchanged fullMT/6F, positive timer preserved/one probe MT then cue pause0MT/one finish MT\n",word(saved_body+0x4c),death_half(saved_body+0x44));
 enemy->motion.motion.b=bindings;enemy->entry.resource=resource;enemy->entry.initialize.model.resource=initializer_resource;model->native_identity=identity;enemy->entry.published=published;
 memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);memcpy(body->bytes,saved_body,sizeof(saved_body));memcpy(init->heat,saved_heat,sizeof(saved_heat));init->random=random;
 enemy->entry.b.boot_elf=boot;enemy->entry.b.boot_elf_bytes=boot_size;
 memcpy(enemy->entry.object.view.alias_f0,epos,12);memcpy(player->view.alias_f0,ppos,12);free(padded);free(saved);free(saved_player);
 puts("PASS registered EM0A recovery retained real Triangle: negative/zero timer0MT6F, positive2000skip timer and1+1MT cue pause/retry, padded-span extent boundary and owner/resource/source/context/rear/Heat/rank retained boundaries");return 0;
}

/* Publish the observed Square via the genuine registered body and collision ledger. */
#include "md2_square_counter_fixture.inc"
static int check_registered_em0a_square_recover(gh_enemy_actor *enemy,gh_game_title_player *player,
 const uint8_t *elf,size_t elf_size,unsigned power,unsigned program)
{
 gh_game_init_state *init=enemy->entry.b.init;gh_hitarea_object *body=&enemy->hitareas.units[0];
 uint8_t saved_body[0x64];memcpy(saved_body,body->bytes,sizeof(saved_body));
 gh_title_player_view *saved_source=init->hitarea_native->last_hit_actors[body->index];
 const uint32_t cooldown=word(enemy->entry.object.view.bytes+0x54c);memset(enemy->entry.object.view.bytes+0x54c,0,4);
 const uint8_t *record,*center;gh_collision_pair_shape shape;uint32_t pc=0;
 CHECK(!gh_hitarea_node_at(body,0,&record,&shape)&&!gh_collision_pair_shape_position(&shape,&center));
 float matrix[16];memcpy(matrix,enemy->b.shapes.math->identity,64);memcpy(matrix+12,center,12);
 gh_hitarea_object give={0};int present,index;const uint32_t zero[3]={0};
 CHECK(!gh_hitarea_object_create_001fe0e8(init,&player->view,0,&give,&present,&pc)&&present&&
  !gh_hitarea_object_set_excluded_actor(&give,&player->view)&&
  !gh_hitarea_add_sphere_001fdaf0(&give,&enemy->b.shapes,(const uint8_t*)matrix,zero,0x3f000000,&index,&pc));
 memcpy(give.bytes+0x40,&(uint32_t){0},4);memcpy(give.bytes+0x44,&(uint32_t){0x00070000u|program},4);memcpy(give.bytes+0x4c,&power,4);
 uint32_t pause[2];CHECK(!gh_hitarea_pause_words_from_elf(elf,elf_size,pause));gh_hitarea_frame ledger={0};
 const gh_hitarea_frame_bindings lb={enemy->b.actors,elf,elf_size,&player->view,pause};
 CHECK(!gh_collision_pairs_step_002b9d58(enemy->b.shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
  !gh_hitarea_frame_resume_bound_001fdfd8(init,enemy->entry.b.work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&pc));
 CHECK(death_half(body->bytes+0x46)==7&&word(body->bytes+0x4c)==power&&death_half(body->bytes+0x44)==program);
 CHECK(!check_registered_em0a_recover(enemy,player,elf,elf_size));
 CHECK(!check_md2_square_counter(enemy,player,power));
 CHECK(!gh_hitarea_shapes_abort_object(&give,&pc)&&!gh_hitarea_object_release_empty_001fe278(&give,&pc));
 memcpy(body->bytes,saved_body,sizeof(saved_body));init->hitarea_native->last_hit_actors[body->index]=saved_source;
 memcpy(enemy->entry.object.view.bytes+0x54c,&cooldown,4);
 puts("PASS registered EM0A recovery real Square7/3 ledger: full recovery refusal/retry matrix");return 0;
}

/* Real skill29 Triangle producer and production collision ledger, with the
 * original registered default receiver varied independently of home/pose. */
static int check_registered_default_triangle_owner(gh_enemy_actor *enemy,gh_game_title_player *player,const uint8_t *elf,size_t elf_size)
{
 uint8_t *e=enemy->entry.object.view.bytes,*p=player->view.bytes;
 gh_hitarea_object *body=&enemy->hitareas.units[0];gh_game_init_state *init=enemy->entry.b.init;
 gh_actor_model *model=&enemy->entry.initialize.model.model;gh_actor_model *identity=model->native_identity;
 const gh_enemy_request request=enemy->entry.request;const int16_t room=enemy->entry.b.work->room;
 const gh_game_mt random=init->random;uint8_t heat[sizeof(init->heat)],hit[0x64];
 uint8_t *saved=malloc(enemy->entry.object.view.size),*saved_player=malloc(player->view.size);CHECK(saved&&saved_player);
 memcpy(saved,e,enemy->entry.object.view.size);memcpy(saved_player,p,player->view.size);
 memcpy(heat,init->heat,sizeof(heat));memcpy(hit,body->bytes,sizeof(hit));
 CHECK((request.dependency_kind==0x200||request.dependency_kind==0x203)&&(word(hit+0x44)&0xffffu)==10&&(word(hit+0x44)>>16)==0x12&&word(hit+0x4c)==12&&!word(hit+0x40)&&word(hit+0x60)==3);
 for(unsigned placement=0;placement<2;++placement)for(unsigned test=0;test<10;++test){
  memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
  memcpy(body->bytes,hit,sizeof(hit));memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
  enemy->entry.request=request;model->native_identity=identity;enemy->entry.b.work->room=placement?0x107:0x105;
  enemy->entry.request.appearance=e[0x1650]=5;memcpy(e+0x16c4,&(uint32_t){test==9?2:test==8?6:1},4);
  memcpy(e+0x2f4,&(uint32_t){placement?0x03021400:0x00010700},4);memcpy(e+0x54a,&(uint16_t){74},2);
  memset(e+0x54c,0,4);memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);
  memcpy(e+0x16d0,&(uint32_t){0x24200402},4);memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
  memset(e+0x3ac,0,2);memset(e+0x17ca,0,2);memset(e+0x16e8,0,8);memset(e+0x5b4,0,4);
  e[0x17b9]=(uint8_t)(request.dependency_kind==0x203?0:1);e[0x17ba]=e[0x17bb]=e[0x17bc]=e[0x17bd]=1;e[0x17bf]=e[0x17c1]=0;
  memcpy(e+0x760,&(uint32_t){1026217984u},4);memcpy(p+0x2f4,&(uint32_t){0x00010600},4);memset(p+0x5e8,0,4);memset(p+0x5fc,0,4);
  if(test==1)model->native_identity=NULL;if(test==2)enemy->entry.request.dependency_kind=0x201;
  if(test==3)e[0x1650]=0;if(test==4)enemy->entry.request.dependency_flags=1;
  if(test==5)memcpy(body->bytes+0x4c,&(uint32_t){13},4);if(test==6)memcpy(body->bytes+0x60,&(uint32_t){1},4);
  if(test==7)memcpy(p+0x2fe,&(uint16_t){0x101},2);
  gh_game_mt_seed_0030f2b0(&init->random,123);gh_game_mt expected=init->random;gh_enemy202_hit_call call={0};uint32_t pc=0;
  const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc);
  if(test&&test!=8&&test!=9){CHECK(status&&!call.phase&&(word(e+0x548)>>16)==74&&!memcmp(&expected,&init->random,sizeof(expected)));continue;}
  uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw));
  if(status)fprintf(stderr,"registered default Triangle room%u test%u status%d pc%08X call%u\n",placement,test,status,pc,call.phase);
  CHECK(!status&&!pc&&call.phase==5&&call.reacted&&word(e+0x2f4)==0x101u&&(word(e+0x548)>>16)==62&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw));const unsigned stun=15u<<(draw&1u);
  CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(e+0x5b4)==stun&&!memcmp(&expected,&init->random,sizeof(expected)));
  uint8_t after_heat[sizeof(init->heat)];memcpy(after_heat,init->heat,sizeof(after_heat));
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&(word(e+0x548)>>16)==62&&word(e+0x5b4)==stun&&
    !memcmp(after_heat,init->heat,sizeof(after_heat))&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 /* Lethal amplified Give12 from the same actual skill29 collision ledger.
  * Baseline the post draw AFTER real Take, so its own counter probes are not
  * confused with the caller's single15/30 draw. Never fabricate a second hit. */
 for(unsigned test=0;test<7;++test){
  memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
  memcpy(body->bytes,hit,sizeof(hit));memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
  enemy->entry.request=request;model->native_identity=identity;enemy->entry.b.work->room=0x105;
  enemy->entry.request.appearance=e[0x1650]=5;memcpy(e+0x16c4,&(uint32_t){1},4);
  memcpy(e+0x2f4,&(uint32_t){0x00011500},4);memcpy(e+0x54a,&(uint16_t){23},2);
  memset(e+0x54c,0,4);memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);
  memset(e+0x17cc,0,4);memset(e+0x17ca,0,2);memset(e+0x16e8,0,8);
  memcpy(e+0x16d0,&(uint32_t){0x24200402},4);memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
  memcpy(e+0x3ac,&(uint16_t){0x100},2);memcpy(e+0x5b4,&(uint32_t){7},4);
  memcpy(e+0x5b8,&(uint32_t){0x3f800000},4);
  e[0x17b9]=(uint8_t)(request.dependency_kind==0x203?0:1);e[0x17ba]=e[0x17bb]=e[0x17bc]=e[0x17bd]=1;
  e[0x17bf]=e[0x17c1]=0;memcpy(e+0x760,&(uint32_t){1026217984u},4);
  memcpy(p+0x2f4,&(uint32_t){0x00010600},4);memset(p+0x5e8,0,4);memset(p+0x5fc,0,4);
  gh_game_mt_seed_0030f2b0(&init->random,123u+(test==1));
  gh_enemy202_hit_call lethal={0};uint32_t pc=0;
  const gh_actor_motion_status taken=gh_enemy202_hit_0020a178(&lethal,enemy,&player->view,1,&pc);
  if(taken)fprintf(stderr,"default lethal Triangle dep%03X test%u status%d pc%08X phase%u\n",request.dependency_kind,test,taken,pc,lethal.phase);
  CHECK(!taken&&!pc&&lethal.phase==5&&lethal.reacted&&!(word(e+0x548)>>16)&&word(e+0x2f4)==0x701&&
    word(e+0x17b4)==24&&(word(e+0x3ac)&0x100u));
  CHECK((word(body->bytes+0x44)>>16)==0x12&&word(body->bytes+0x4c)==12&&
    (word(body->bytes+0x44)&0xffffu)==10&&!word(body->bytes+0x40)&&word(body->bytes+0x60)==3);
  const gh_game_mt before=init->random;gh_game_mt expected=before;
  if(test==2)model->native_identity=NULL;
  if(test==3)memcpy(body->bytes+0x4c,&(uint32_t){13},4);
  if(test==4)memcpy(body->bytes+0x44,&(uint16_t){11},2);
  if(test==5)memcpy(body->bytes+0x60,&(uint32_t){1},4);
  if(test==6)memcpy(body->bytes+0x46,&(uint16_t){0x7fff},2);
  const uint32_t stun_before=word(e+0x5b4),timer_before=word(e+0x5b8);
  const gh_actor_motion_status posted=gh_enemy202_hit_stun_0028ed28(enemy,&pc);
  if(test>=2){
   CHECK(posted==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x208f34&&word(e+0x5b4)==stun_before&&
     word(e+0x5b8)==timer_before&&!memcmp(&before,&init->random,sizeof(before)));
  }else{
   uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!posted&&!pc&&word(e+0x5b4)==stun_before+3u*(15u<<(draw&1u))&&word(e+0x5b8)==0x42b40000&&
     !memcmp(&expected,&init->random,sizeof(expected))&&!(word(e+0x548)>>16)&&word(e+0x2f4)==0x701);
   /* Resume this exact retained Take at the manager's phase9 cursor. The
    * manager byte538 and actor byte538 deliberately disagree in BOTH arms. */
   uint8_t *work_bytes=(uint8_t*)enemy->entry.b.work;
   const uint32_t manager514=word(init->enemies+0x514),work590=word(work_bytes+0x590);
   const uint32_t status16d4=word(e+0x16d4);
   const uint8_t manager538=init->enemies[0x538],actor538=e[0x538];
   memcpy(init->enemies+0x514,&(uint32_t){0},4);
   memcpy(work_bytes+0x590,&(uint32_t){work590&~0x800u},4);
   memcpy(e+0x16d4,&(uint32_t){status16d4&~0x8000u},4);
   init->enemies[0x538]=(uint8_t)test;e[0x538]=(uint8_t)!test;
   lethal.phase=9;
   for(unsigned axis=0;axis<3;++axis)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!gh_enemy202_impact_00271810(&lethal,enemy,&player->view,&pc)&&!pc&&lethal.phase==10&&
     lethal.impact.bank==0x58&&lethal.impact.index==(test?0u:0x12u)&&
     lethal.impact.heat_after_critical==1&&lethal.impact.scale==1&&lethal.impact.mode==-1&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   const gh_enemy202_hit_call completed_impact=lethal;
   CHECK(!gh_enemy202_impact_00271810(&lethal,enemy,&player->view,&pc)&&!pc&&
     !memcmp(&completed_impact,&lethal,sizeof(lethal))&&!memcmp(&expected,&init->random,sizeof(expected)));
   memcpy(init->enemies+0x514,&manager514,4);init->enemies[0x538]=manager538;
   memcpy(work_bytes+0x590,&work590,4);memcpy(e+0x16d4,&status16d4,4);e[0x538]=actor538;
  }
 }
 puts("PASS real registered skill29 lethal23to0 amplified Take: one post MT,15/30x3 stun/timer90; forged owner/power/program/flags/effect reject without post writes or MT");
 /* Same real producer/Take ledger, now an original0701phase1/SEQ4 HP0
  * continuation.20A178 suppresses Heat on HP0;20DA18 sees newly saved0 and
  * declines before MT, preserving the already bound fall and state. */
 const gh_object_view resource=enemy->entry.resource;
 const gh_actor_motion motion=enemy->motion.motion;
 uint8_t *after=malloc(enemy->entry.object.view.size);CHECK(after);
 for(unsigned placement=0;placement<2;++placement)for(unsigned test=0;test<9;++test){
  memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
  memcpy(body->bytes,hit,sizeof(hit));memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
  enemy->entry.request=request;enemy->entry.resource=resource;model->native_identity=identity;
  enemy->entry.b.work->room=placement?0x107:0x105;
  enemy->entry.request.appearance=e[0x1650]=5;memcpy(e+0x16c4,&(uint32_t){placement?6:1},4);
  memcpy(e+0x2f4,&(uint32_t){0x00010701},4);memcpy(e+0x548,&(uint32_t){74},4);
  memcpy(e+0x3ac,&(uint16_t){test==7?0:4},2);memset(e+0x17ca,0,2);
  memcpy(e+0x16d0,&(uint32_t){0x24201002},4);memcpy(e+0x16d4,&(uint32_t){0x08000001},4);
  memset(e+0x54c,0,4);memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);
  memcpy(e+0x17ac,&(uint32_t){2},4);memcpy(e+0x17a4,&(uint32_t){11},4);memcpy(e+0x17a8,&(uint32_t){22},4);
  e[0x17b9]=(uint8_t)(request.dependency_kind==0x203?0:1);e[0x17ba]=e[0x17bb]=e[0x17bc]=e[0x17bd]=1;
  memset(p+0x5fc,0,4);
  if(test==1)model->native_identity=NULL;if(test==2)enemy->entry.request.dependency_kind=0x201;
  if(test==3)enemy->entry.request.dependency_flags=1;if(test==4)enemy->entry.resource.file_extent--;
  if(test==5)memcpy(body->bytes+0x4c,&(uint32_t){13},4);if(test==6)memcpy(p+0x2fe,&(uint16_t){0x101},2);
  gh_game_mt_seed_0030f2b0(&init->random,123);const gh_game_mt expected=init->random;
  uint8_t unchanged_heat[sizeof(init->heat)];memcpy(unchanged_heat,init->heat,sizeof(unchanged_heat));
  memcpy(after,e,enemy->entry.object.view.size);
  gh_enemy202_hit_call call={0};uint32_t pc=0;
  if(test==8){
   model->native_identity=NULL;
   CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&!call.phase&&
     !memcmp(after,e,enemy->entry.object.view.size)&&!memcmp(unchanged_heat,init->heat,sizeof(unchanged_heat))&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   model->native_identity=identity;
  }
  const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc);
  if(test&&test!=8){CHECK(status&&!call.phase&&!memcmp(after,e,enemy->entry.object.view.size)&&
     !memcmp(unchanged_heat,init->heat,sizeof(unchanged_heat))&&!memcmp(&expected,&init->random,sizeof(expected)));continue;}
  if(status)fprintf(stderr,"zero fall dep%03X test%u status%d pc%08X phase%u\n",request.dependency_kind,test,status,pc,call.phase);
  CHECK(!status&&!pc&&call.phase==5&&call.reacted&&word(e+0x2f4)==0x00010701&&
    !(word(e+0x548)>>16)&&!word(e+0x17ac)&&word(e+0x17a4)==23&&word(e+0x17a8)==34&&word(e+0x17b4)==12&&
    !memcmp(unchanged_heat,init->heat,sizeof(unchanged_heat))&&!memcmp(&expected,&init->random,sizeof(expected))&&
    !memcmp(&motion,&enemy->motion.motion,sizeof(motion)));
  memcpy(after,e,enemy->entry.object.view.size);
  memcpy(p+0x5e8,&(uint32_t){0},4);memcpy(p+0x2f4,&(uint32_t){0x00010600},4);
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&!pc&&
    !memcmp(after,e,enemy->entry.object.view.size)&&!memcmp(unchanged_heat,init->heat,sizeof(unchanged_heat))&&
    !memcmp(&expected,&init->random,sizeof(expected))&&!memcmp(&motion,&enemy->motion.motion,sizeof(motion)));
 }
 enemy->entry.resource=resource;free(after);
 puts("PASS actual MD0/MD1 Triangle zeroHP0701phase1 SEQ4 Take: savedHP0, unchangedHeat/HP/state/motion/MT, power accumulation once, paused owner restored and later source skill/state retry,7 owner/parameter/unsupportedSEQ rejects in2rooms");
 /* Bind the real default death MTB/SEQ with the original C1 wrapper. The
  * following published Take must execute SEQ8's one draw even at savedHP0. */
 uint8_t *part_bytes=malloc(model->part_count*0x220);CHECK(part_bytes);
 for(unsigned j=0;j<model->part_count;++j)memcpy(part_bytes+j*0x220,model->parts[j].bytes,0x220);
 const struct gh_actor_motion *old_motion_owner=model->motion_owner;
 const struct gh_motion_ik_globals *old_blend=model->blend_globals;
 gh_motion_ik_globals ik={0};CHECK(!gh_motion_ik_globals_from_elf(&ik,elf,elf_size));
 gh_actor_motion_bindings binding=motion.b;binding.ik_globals=old_blend?old_blend:&ik;
 memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
 enemy->entry.request=request;enemy->entry.resource=resource;model->native_identity=identity;
 memcpy(e+0x2f4,&(uint32_t){0x00010102},4);memcpy(e+0x548,&(uint32_t){74},4);
 memcpy(e+0x17b4,&(uint32_t){12},4);memcpy(e+0x5a8,&(float){1},4);
 memcpy(e+0x570,&(uint16_t){0xffff},2);memset(e+0x428,0,8);
 enemy->motion.motion=(gh_actor_motion){0};
 const uint32_t death_mtb=word(resource.bytes+0x388),death_seq=word(resource.bytes+0x38c);
 CHECK(!gh_actor_motion_begin_002a8578(&enemy->motion.motion,&binding,death_mtb,SIZE_MAX,0));
 gh_actor_motion_call death_bind={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&death_bind,&enemy->motion.motion,&binding,death_mtb,death_seq,0,5,0,1)&&
   !gh_actor_motion_call_step_002a8578(&death_bind)&&death_bind.complete&&enemy->motion.motion.original_call.complete);
 const gh_actor_motion bound_death=enemy->motion.motion;const gh_model_view script=model->script;
 for(unsigned test=0;test<12;++test){
  memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
  memcpy(body->bytes,hit,sizeof(hit));memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
  enemy->entry.request=request;enemy->entry.resource=resource;model->native_identity=identity;model->script=script;
  enemy->motion.motion=bound_death;model->motion_owner=&enemy->motion.motion;
  enemy->entry.b.work->room=test&1?0x107:0x105;
  memcpy(e+0x2f4,&(uint32_t){0x00010102},4);memcpy(e+0x548,&(uint32_t){74},4);
  memcpy(e+0x3ac,&(uint16_t){0x208},2);memset(e+0x17ca,0,2);
  memcpy(e+0x16d0,&(uint32_t){0x24200002},4);memcpy(e+0x16d4,&(uint32_t){0x08000001},4);
  memset(e+0x54c,0,4);memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);
  memcpy(e+0x17ac,&(uint32_t){9},4);memcpy(e+0x17a4,&(uint32_t){11},4);memcpy(e+0x17a8,&(uint32_t){22},4);
  e[0x17b9]=(uint8_t)(request.dependency_kind==0x203?0:1);e[0x17ba]=e[0x17bb]=e[0x17bc]=e[0x17bd]=1;
  memset(p+0x5fc,0,4);
  if(test==2)enemy->motion.motion.sequence_valid=0;
  if(test==3)enemy->entry.resource.file_extent--;
  if(test==4)model->motion_owner=NULL;
  if(test==5)enemy->motion.motion.motion.bytes++;
  if(test==6)memcpy(e+0x3ac,&(uint16_t){0x20c},2);
  if(test==7)memcpy(e+0x16d4,&(uint32_t){0x08100001},4);
  if(test==8)memcpy(body->bytes+0x4c,&(uint32_t){13},4);
  if(test==9)model->script.bytes++;
  if(test==10)memcpy(e+0x16d0,&(uint32_t){0x24202002},4);
  uint32_t seed=1,draw;gh_game_mt expected;
  for(;;++seed){gh_game_mt_seed_0030f2b0(&expected,seed);CHECK(!gh_game_mt_next_0030f348(&expected,&draw));if(((draw&7u)==0)==(test==0))break;}
  gh_game_mt_seed_0030f2b0(&init->random,seed);const gh_game_mt initial=init->random;
  uint8_t unchanged_heat[sizeof(init->heat)];memcpy(unchanged_heat,init->heat,sizeof(unchanged_heat));
  gh_enemy202_hit_call call={0};uint32_t pc=0;
  if(test==11){
   const unsigned published=enemy->entry.published;enemy->entry.published=0;
   CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&!call.phase&&
     word(e+0x17a4)==11&&!memcmp(&initial,&init->random,sizeof(initial)));
   enemy->entry.published=published;memcpy(p+0x5e8,&(uint32_t){0},4);
   memcpy(player->view.alias_f0,(float[3]){100,0,-100},12); /* originalSEQ8 does not read geometry. */
  }
  const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc);
  if(test>=2&&test<11){fprintf(stderr,"corpse negative dep%X test%u status%u pc%08X phase%u\n",request.dependency_kind,test,status,pc,call.phase);CHECK(status&&!call.phase&&!word(e+0x54c)&&word(e+0x17a4)==11&&
    !memcmp(unchanged_heat,init->heat,sizeof(unchanged_heat))&&!memcmp(&initial,&init->random,sizeof(initial)));continue;}
  if(status)fprintf(stderr,"corpseSEQ8 dep%X test%u status%d pc%08X phase%u\n",request.dependency_kind,test,status,pc,call.phase);
  CHECK(!status&&!pc&&call.reacted&&call.phase==5&&word(e+0x2f4)==0x0701&&!(word(e+0x548)>>16)&&!word(e+0x17ac)&&
    word(e+0x17a4)==23&&word(e+0x17a8)==34&&word(e+0x17b4)==12&&word(e+0x54c)==0x40400000&&
    !memcmp(unchanged_heat,init->heat,sizeof(unchanged_heat))&&!memcmp(&expected,&init->random,sizeof(expected))&&
    !memcmp(&bound_death,&enemy->motion.motion,sizeof(bound_death)));
  uint8_t *completed=malloc(enemy->entry.object.view.size);CHECK(completed);memcpy(completed,e,enemy->entry.object.view.size);
  memcpy(p+0x5e8,&(uint32_t){29},4);memcpy(p+0x2f4,&(uint32_t){0x00010600},4);
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&!memcmp(completed,e,enemy->entry.object.view.size)&&
    !memcmp(&expected,&init->random,sizeof(expected)));free(completed);
  if(!test){
   uint8_t saved_score[4];memcpy(saved_score,enemy->entry.b.save.bytes+0x1c,4);memset((uint8_t *)enemy->entry.b.save.bytes+0x1c,0,4);
   memset(e+0x5b4,0,4);uint32_t stun_draw;CHECK(!gh_game_mt_next_0030f348(&expected,&stun_draw));
   for(unsigned j=0;j<3;++j)CHECK(!gh_game_mt_next_0030f348(&expected,&stun_draw));
   gh_enemy202_move post={.stage=2,.damage=call};
   const gh_actor_motion_status post_status=gh_enemy202_move_00208be0(&post,enemy,&player->view,elf,elf_size);
   fprintf(stderr,"corpse post dep%X status%u pc%08X phase%u score%u MT%u/%u\n",request.dependency_kind,post_status,post.frontier,post.damage.phase,word(enemy->entry.b.save.bytes+0x1c)&0xffffu,init->random.index,expected.index);
   CHECK(post_status&&post.frontier==0x306838&&post.damage.phase==10&&
     (word(enemy->entry.b.save.bytes+0x1c)&0xffffu)==24&&!memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(gh_enemy202_move_00208be0(&post,enemy,&player->view,elf,elf_size)&&post.frontier==0x306838&&
     (word(enemy->entry.b.save.bytes+0x1c)&0xffffu)==24&&!memcmp(&expected,&init->random,sizeof(expected)));
   memcpy((uint8_t *)enemy->entry.b.save.bytes+0x1c,saved_score,4);
  }
  printf("corpseSEQ8 registeredMD%u dep%X original MTword%u ->0701, HP0/power12 once test%u\n",enemy->entry.initialize.model.occurrence,request.dependency_kind,draw,test);
 }
 enemy->entry.resource=resource;model->script=script;model->native_identity=identity;
 enemy->motion.motion=bound_death;model->motion_owner=&enemy->motion.motion;
 gh_actor_motion_call death_release={0};
 CHECK(!gh_actor_motion_call_open_release_002a84a8(&death_release,&enemy->motion.motion,binding.effect,binding.context)&&
   !gh_actor_motion_call_release_step_002a84a8(&death_release));
 enemy->motion.motion=motion;model->motion_owner=old_motion_owner;model->blend_globals=old_blend;
 for(unsigned j=0;j<model->part_count;++j)memcpy(model->parts[j].bytes,part_bytes+j*0x220,0x220);free(part_bytes);
 puts("PASS actual registered MD0/MD1 bound388/38C death0102 SEQ8 Give12: original one default draw even savedHP0, Heat0/bookkeeping once/0701, bound-resource and unsupportedflag negatives, owner pause/source-change and completed retry");

 memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);memcpy(body->bytes,hit,sizeof(hit));
 memcpy(init->heat,heat,sizeof(heat));init->random=random;enemy->entry.request=request;enemy->entry.b.work->room=room;model->native_identity=identity;
 free(saved);free(saved_player);return 0;
}

#include "registered_md2_stun_effect_fixture.inc"
#include "registered_md2_stun_offer_fixture.inc"
static int triangle_ledger(const gh_enemy_actor_bindings *b, gh_enemy_actor *enemy,
    gh_game_title_player *player, gh_actor_model *model, const uint8_t *pl, size_t pl_size,
    const uint8_t *elf, size_t elf_size, gh_game_player_init_tail *tail, camera_target_fixture *resolver,
    const gh_hitarea_frame_bindings *lb, gh_hitarea_frame *ledger, const gh_effect_create_bindings *effect, const gh_room_state *room, const gh_enemy_ems_live *live, int mode,
    gh_disc *disc,const gh_bundle *room_bundle)
{
    uint8_t *p=player->view.bytes, *e=enemy->entry.object.view.bytes;
    if(mode==2)CHECK(!stamp10_roulette_ledger(b,enemy,&player->view,lb,ledger,disc,room_bundle,effect));
    if(mode==2)CHECK(!stamp10_recoil_devil_ledger(b,enemy,&player->view,lb,ledger));
    gh_motion_ik_globals ik={0};
    gh_frame_random random={0};
    bridge backend={.triangle=1};
    uint32_t pc;
    CHECK(!gh_motion_ik_globals_from_elf(&ik,elf,elf_size));
    CHECK(!gh_frame_seed_0031ceb8(&random,&b->entry.init->random,GH_FRAME_CHOP_REFERENCE));
    backend.bindings=(gh_actor_motion_bindings){.model=model,.resource=pl,.resource_bytes=pl_size,
        .work=b->entry.work,.ik_globals=&ik,.sequence_random=&random,.sound=sound,.sound_context=&backend};
    const size_t idle=word(pl+0x28);
    p[0x570]=p[0x571]=0xff; /* PlayerInit sequence handle sentinel. */
    const gh_actor_motion_status started=gh_actor_motion_begin_002a8578(&backend.motion,&backend.bindings,idle,word(pl+0x2c),0);
    if(started)fprintf(stderr,"Triangle idle status%d PC%08x detail%08x speed%08x state%08x\n",started,
        backend.motion.frontier,backend.motion.detail,word(p+0x5a8),word(p+0x428));
    CHECK(!started);
    int ended;
    CHECK(!gh_actor_motion_step_00157c18(&backend.motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc));
    const float rate=1;
    const gh_player_frame_bindings frame={.player=player,.work=b->entry.work,.init=b->entry.init,
        .current_player=&player->view,.elf=elf,.elf_bytes=elf_size,.model=model,.resource=pl,
        .resource_bytes=pl_size,.rate=&rate,.initialize_motion=begin_motion,.advance_motion=advance_motion,
        .motion_context=&backend,.give_objects=tail->give_objects,.give_binding_known=1,.give_present_mask=31,
        .auxiliary_bindings_known=1,.effects=&effect->storage,.save=b->entry.save,
        .numeric_policy=GH_CAMERA_NATIVE_BINARY32_REFERENCE};
    const gh_player_target_bindings targets={.pools=b->entry.pools,.actors=b->actors,
        .player=&player->view,.elf=elf,.elf_bytes=elf_size,.resolve=resolve_camera_target,.context=resolver};
    gh_player_target selected={0};
    gh_player_square_frame_bindings attack={.frame=&frame,.target_bindings=&targets,
        .target_640=&selected,.hit_area_0010a438=strike};
    gh_player_square_frame call={0};
    gh_player_idle_input input={0};
    int chosen;
    p[0x622]=3; /* Edge buffer supplied by the normal input owner. */
    memcpy(p+0x15f4,&(uint32_t){0x20},4);
    const gh_player_idle_input_bindings input_bindings={.frame=frame,.targets=targets};
    const gh_player_frame_status picked=gh_game_player_idle_input_00123938(&input,&input_bindings,&chosen);
    if(picked)fprintf(stderr,"Triangle input status %d PC %08x phase %u\n",picked,input.frontier,input.phase);
    CHECK(!picked&&chosen&&p[0x5e2]==1);
    selected.handle=word(p+0x640);
    if(selected.handle)CHECK(!resolve_camera_target(resolver,selected.handle,&selected.view,&pc));
    p[0x622]=0;
    for(unsigned i=0;i<17;i++){
        CHECK(!gh_player_square_frame_reset(&call));
        const gh_player_frame_status status=gh_game_player_square_frame_0010d3a8(&call,&attack);
        if(status)fprintf(stderr,"Triangle player stage %u PC %08x frame %u\n",call.stage,call.frontier,i);
        CHECK(!status);
        if(p[0x5e6])break;
    }
    CHECK(p[0x5e6]&&backend.begins==1&&backend.sounds==2);
    CHECK(!gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc));
    CHECK(!gh_hitarea_frame_resume_bound_001fdfd8(b->entry.init,b->entry.work,1,
        GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
    const gh_hitarea_object *body=&enemy->hitareas.units[0];
    const gh_title_player_view *source;
    CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view&&
          body->bytes[0x46]==0x12&&word(body->bytes+0x4c)==12);
    if(mode==2||mode==3)CHECK(!check_registered_default_triangle_owner(enemy,player,elf,elf_size));
    if(mode==20){
        CHECK(!check_registered_md2_stun_effect(enemy,player,disc,room_bundle,elf,elf_size));
        CHECK(!check_registered_md2_stun_offer(enemy,player,effect,elf,elf_size));
        CHECK(gh_enemy_entry_model_is_registered(&enemy->entry.initialize.model.model));
        CHECK(!check_registered_em0a_recover(enemy,player,elf,elf_size));
        CHECK(!check_registered_em0a_square_recover(enemy,player,elf,elf_size,3,100));
        CHECK(!check_registered_em0a_square_recover(enemy,player,elf,elf_size,4,100));
        CHECK(!check_registered_em0a_square_recover(enemy,player,elf,elf_size,6,10));
        CHECK(word(p+0x5e8)==29&&word(body->bytes+0x40)==0&&
          (word(body->bytes+0x44)&0xffffu)==10&&word(body->bytes+0x60)==3);
        memcpy(e+0x2f4,&(uint32_t){0x00011500},4);memcpy(e+0x3ac,&(uint16_t){0x8800},2);
        memcpy(e+0x16d0,&(uint32_t){0x04200002},4);memcpy(e+0x16d4,&(uint32_t){0x08000400},4);
        memcpy(e+0x54c,&(uint32_t){0},4);memcpy(e+0x17ca,&(uint16_t){0},2);
        const gh_object_view original_resource=enemy->entry.resource;
        gh_actor_model *receiver_model=&enemy->entry.initialize.model.model;
        const gh_actor_model *identity=receiver_model->native_identity;
        const uint8_t *model_resource=enemy->entry.initialize.model.resource;
        const uint32_t state=word(e+0x2f4),hp_before=word(e+0x548);
        const gh_game_mt mt_before=b->entry.init->random;
        uint8_t heat_before[sizeof(b->entry.init->heat)],saved_body[0x64];
        memcpy(heat_before,b->entry.init->heat,sizeof(heat_before));memcpy(saved_body,body->bytes,sizeof(saved_body));
        for(unsigned bad=0;bad<10;bad++){
            if(bad==0)receiver_model->native_identity=NULL;
            if(bad==1)enemy->entry.published=0;
            if(bad==2)enemy->entry.initialize.model.resource=NULL;
            if(bad==3)enemy->entry.resource.kind=0x203;
            if(bad==4)memcpy(body->bytes+0x4c,&(uint32_t){11},4);
            if(bad==5)memcpy(body->bytes+0x44,&(uint16_t){11},2);
            if(bad==6)memcpy(body->bytes+0x40,&(uint32_t){1},4);
            if(bad==7)memcpy(body->bytes+0x46,&(uint16_t){0x13},2);
            if(bad==8)memcpy(body->bytes+0x60,&(uint32_t){1},4);
            if(bad==9)memcpy(p+0x214,&(uint32_t){0},4);
            gh_enemy202_hit_call rejected={0};
            for(unsigned retry=0;retry<2;retry++){
                CHECK(gh_enemy202_hit_0020a178(&rejected,enemy,&player->view,1,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&
                  pc==0x20a178&&!rejected.phase&&word(e+0x2f4)==state&&word(e+0x548)==hp_before&&
                  !memcmp(&mt_before,&b->entry.init->random,sizeof(mt_before))&&
                  !memcmp(heat_before,b->entry.init->heat,sizeof(heat_before)));
            }
            receiver_model->native_identity=(gh_actor_model *)identity;enemy->entry.published=1;
            enemy->entry.initialize.model.resource=model_resource;enemy->entry.resource=original_resource;
            memcpy(body->bytes,saved_body,sizeof(saved_body));memcpy(p+0x214,&(uint32_t){0x41d220},4);
        }
        /* The prior collision still names the authored skill29 producer after a new skill is selected. */
        memcpy(p+0x5e8,&(uint32_t){0},4);
        fprintf(stderr,"REGISTERED_TRIANGLE_PROBES %u/%u/%u/%u/%u mode%08X flags%X\n",e[0x17b9],e[0x17ba],e[0x17bb],e[0x17bc],e[0x17bd],word(e+0x2f4),word(e+0x3ac));
        gh_enemy202_hit_call contact={0};gh_game_mt before=b->entry.init->random;
        uint32_t hp=word(e+0x548)>>16;
        gh_actor_motion_status status=gh_enemy202_hit_0020a178(&contact,enemy,&player->view,1,&pc);
        fprintf(stderr,"REGISTERED_TRIANGLE_TAKE status%d pc%08X call%u state%08X hp%u/%u MT%u/%u\n",status,pc,contact.phase,word(e+0x2f4),word(e+0x548)>>16,hp,b->entry.init->random.index,before.index);
        CHECK(!status&&contact.phase==5&&contact.reacted&&(word(e+0x548)>>16)==hp-12&&word(e+0x2f4)==0x101);
        gh_game_mt expected=before;uint32_t draw;
        CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
        gh_enemy202_move move={.stage=2,.damage=contact}; /* resume the actual HIT_CHECK caller, after HEADINGS */
        status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
        fprintf(stderr,"REGISTERED_TRIANGLE_IMPACT status%d pc%08X phase%u effect%X:%X state%08X\n",status,move.frontier,move.damage.phase,move.damage.impact.bank,move.damage.impact.index,word(e+0x2f4));
        CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x306838&&move.damage.phase==10&&
          move.damage.impact.bank==0x58&&move.damage.impact.index==0x10);
        const uint32_t points=word(b->entry.save.bytes+0x1c),stun=word(e+0x5b4);
        gh_game_mt after=b->entry.init->random;uint8_t heat_after[sizeof(heat_before)];
        memcpy(heat_after,b->entry.init->heat,sizeof(heat_after));
        CHECK((points&0xffffu)==24&&(stun==15||stun==30));
        CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
          move.frontier==0x306838&&(word(e+0x548)>>16)==hp-12&&word(e+0x5b4)==stun&&
          word(b->entry.save.bytes+0x1c)==points&&!memcmp(&after,&b->entry.init->random,sizeof(after))&&
          !memcmp(heat_after,b->entry.init->heat,sizeof(heat_after)));
        CHECK(!gh_enemy202_move_bind_impact(&move,effect));
        status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
        fprintf(stderr,"REGISTERED_TRIANGLE_CREATED status%d pc%08X phase%u complete%u cue%d:%d\n",status,move.frontier,move.damage.phase,move.impact_create.complete,move.hit_sound.bank,move.hit_sound.program);
        CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2cba48&&move.impact_create.complete&&
          move.damage.phase==11&&move.hit_sound.bank==1&&move.hit_sound.program==0x2a);
        const gh_effect_create_call created=move.impact_create;after=b->entry.init->random;
        CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
          move.frontier==0x2cba48&&!memcmp(&created,&move.impact_create,sizeof(created))&&
          (word(e+0x548)>>16)==hp-12&&word(e+0x5b4)==stun&&word(b->entry.save.bytes+0x1c)==points&&
          !memcmp(&after,&b->entry.init->random,sizeof(after)));
        printf("PASS registered EM0A authored skill29 Triangle: 10 rejection/retry guards, retained producer, HP once, exact probe MT, score24/stun, actual58:10 and retained1:2A sound boundary\n");
        gh_game_pl_camera camera={0};CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&b->entry.init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
        memcpy(camera.fields+0x200,enemy->entry.object.view.alias_f0,12);memcpy(camera.fields+0x210,player->view.alias_f0,12);
        gh_object_opacity_environment opacity={b->entry.init,&camera,&player->view,1};
        gh_actor_motion_bindings original=enemy->motion.motion.b;em0a_front_audio audio={.enemy=enemy};
        enemy->motion.motion.b.sound=em0a_front_record_sound;enemy->motion.motion.b.sound_context=&audio;
        const uint32_t yaw=word(e+0x104);
        const gh_object_view resource=enemy->entry.resource;
        for(unsigned bad=0;bad<8;bad++){
            gh_actor_motion_bindings good=enemy->motion.motion.b;gh_actor_model copy=enemy->entry.initialize.model.model;
            gh_boot_work other=*b->entry.work;
            if(bad==0)enemy->motion.motion.b.model=&copy;
            if(bad==1)enemy->motion.motion.b.resource++;
            if(bad==2)enemy->motion.motion.b.work=&other;
            if(bad==3)enemy->entry.resource.file_extent_known=0;
            if(bad==4)enemy->entry.resource.size=0x9d8;
            if(bad==5)e[0x17c3]=1;
            if(bad==6)e[0x2f6]=2;
            if(bad==7){float rear,old_yaw;memcpy(&old_yaw,e+0x104,4);CHECK(!gh_id_angle_reference_001f7d48(old_yaw+3.14159274f,&rear));memcpy(e+0x104,&rear,4);}
            gh_game_mt rng=b->entry.init->random;uint32_t state=word(e+0x2f4),flags=word(e+0x16d0);
            gh_enemy202_move rejected={.stage=8};
            CHECK(gh_enemy202_move_00208be0(&rejected,enemy,&player->view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
              rejected.frontier==0x24c0f0&&!rejected.state1_phase&&word(e+0x2f4)==state&&word(e+0x16d0)==flags&&
              !memcmp(&rng,&b->entry.init->random,sizeof(rng)));
            enemy->motion.motion.b=good;enemy->entry.resource=resource;e[0x17c3]=0;e[0x2f6]=0;memcpy(e+0x104,&yaw,4);
        }
        gh_game_mt predicted=b->entry.init->random;uint32_t row_draw;CHECK(!gh_game_mt_next_0030f348(&predicted,&row_draw));
        gh_enemy202_move front={.stage=8,.player_aux_698_known=1};CHECK(!gh_enemy202_move_bind_opacity(&front,&opacity));
        status=gh_enemy202_move_00208be0(&front,enemy,&player->view,elf,elf_size);
        fprintf(stderr,"EM0A_FRONT_OPEN status%d pc%08X state%08X row%X statephase%u\n",status,front.frontier,word(e+0x2f4),front.reaction_resource_offset,front.state1_phase);
        CHECK(!status&&front.original_returned&&e[0x2f6]==1&&front.substate67_motion.complete&&
          front.reaction_resource_offset==(row_draw&1u?0x9d0u:0x9d8u)&&front.substate67_motion.blend_frames==2);
        /* A later update owns the bound front row after Take expiry. A forged
         * sequence cannot acquire that continuation. */
        const size_t sequence=enemy->motion.motion.sequence_offset;
        enemy->motion.motion.sequence_offset++;
        gh_game_mt paused_mt=b->entry.init->random;uint32_t paused_state=word(e+0x2f4);
        gh_enemy202_move forged={.stage=8};
        CHECK(gh_enemy202_move_00208be0(&forged,enemy,&player->view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
          forged.frontier==0x24c0f0&&word(e+0x2f4)==paused_state&&!memcmp(&paused_mt,&b->entry.init->random,sizeof(paused_mt)));
        enemy->motion.motion.sequence_offset=sequence;
        memcpy(body->bytes+0x60,&(uint32_t){0},4);
        unsigned frames=0;
        while(frames++<200&&word(e+0x2f4)==0x00010101){
            CHECK(!gh_frame_counter_advance(b->entry.work));front=(gh_enemy202_move){.stage=8,.player_aux_698_known=1};
            CHECK(!gh_enemy202_move_bind_opacity(&front,&opacity));
            status=gh_enemy202_move_00208be0(&front,enemy,&player->view,elf,elf_size);
            if(status)break;
        }
        fprintf(stderr,"EM0A_FRONT_END frames%u status%d pc%08X state%08X audio%u\n",frames,status,front.frontier,word(e+0x2f4),audio.calls);
        CHECK(!status&&frames<200&&word(e+0x2f4)!=0x00010101&&
          (word(e+0x548)>>16)==hp-12&&audio.calls==3);
        enemy->motion.motion.b=original;
        return 0;
    }
    if(mode==2)CHECK(!west_at3_boosted_triangle_impact(enemy,&player->view));
    if(mode==2){
        /* Reuse the real PL00 skill29 ledger for the north patrol's
         * tick12919 receiver identity and its untouched 74 HP. */
        uint8_t saved_actor[0x1944],saved_heat[sizeof(b->entry.init->heat)];
        memcpy(saved_actor,e,sizeof(saved_actor));
        memcpy(saved_heat,b->entry.init->heat,sizeof(saved_heat));
        const gh_game_mt saved_random=b->entry.init->random;
        gh_game_mt initial,expected;
        uint32_t seed;
        for(seed=1;seed<2048;++seed){
            gh_game_mt_seed_0030f2b0(&initial,seed);
            expected=initial;
            uint32_t draw[4];
            for(unsigned i=0;i<4;++i)CHECK(!gh_game_mt_next_0030f348(&expected,draw+i));
            if((draw[1]&3u)&&(draw[2]&31u)!=3u)break;
        }
        CHECK(seed<2048);
        for(unsigned variant=0;variant<3;++variant){
            memcpy(e,saved_actor,sizeof(saved_actor));
            memcpy(b->entry.init->heat,saved_heat,sizeof(saved_heat));
            b->entry.init->random=initial;
            memcpy(e+0x564,&(uint32_t){0x200},4);
            memcpy(e+0x640,&(uint16_t){10},2);
            e[0x1650]=variant==1?4:5;
            memcpy(e+0x16c4,&(uint32_t){variant==2?5:6},4);
            memcpy(e+0x2f4,&(uint32_t){0x00011101},4);
            memcpy(e+0x54a,&(uint16_t){74},2);
            memcpy(e+0x54c,&(uint32_t){0},4);
            memcpy(e+0x3ac,&(uint16_t){0},2);
            memcpy(e+0x17ca,&(uint16_t){0},2);
            memcpy(e+0x16d0,&(uint32_t){0x04200102},4);
            memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
            memcpy(e+0x16e8,&(uint32_t){175},4);
            memcpy(e+0x16ec,&(uint32_t){0},4);
            memcpy(e+0x760,&(float){0.5f},4);
            memcpy(e+0x5a8,&(float){1},4);
            memset(e+0x17cc,0,4);
            e[0x17b9]=e[0x17ba]=e[0x17bb]=e[0x17bc]=e[0x17bd]=1;
            e[0x17bf]=e[0x17c1]=0;
            gh_enemy202_hit_call contact={0};
            const gh_actor_motion_status hit=gh_enemy202_hit_0020a178(&contact,enemy,&player->view,5,&pc);
            if(variant){
                CHECK(hit==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x20a178&&!contact.phase&&
                    (word(e+0x548)>>16)==74&&!memcmp(&initial,&b->entry.init->random,sizeof(initial))&&
                    !memcmp(saved_heat,b->entry.init->heat,sizeof(saved_heat)));
            }else{
                CHECK(!hit&&!pc&&contact.phase==5&&contact.reacted&&contact.effect==0x12&&
                    (word(e+0x548)>>16)==62&&word(e+0x17b4)==12&&
                    word(e+0x16e8)==195&&word(e+0x2f4)==0x101&&
                    !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
                uint8_t after[0x1944],heat_after[sizeof(saved_heat)];
                memcpy(after,e,sizeof(after));
                memcpy(heat_after,b->entry.init->heat,sizeof(heat_after));
                CHECK(!gh_enemy202_hit_0020a178(&contact,enemy,&player->view,5,&pc)&&
                    !memcmp(after,e,sizeof(after))&&!memcmp(heat_after,b->entry.init->heat,sizeof(heat_after))&&
                    !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
            }
        }
        memcpy(e,saved_actor,sizeof(saved_actor));
        memcpy(b->entry.init->heat,saved_heat,sizeof(saved_heat));
        b->entry.init->random=saved_random;
        puts("PASS R100 stamp10 skill29 Triangle, rank5 pressure, four ordered probes and scoped patrol identity");
    }
    if(mode==5){
        /* Actual Windows stamp20 Take, HP24, selector 15, effect12 power12. */
        uint8_t saved_actor[0x1944], saved_heat[sizeof(b->entry.init->heat)];
        memcpy(saved_actor,e,sizeof(saved_actor));
        memcpy(saved_heat,b->entry.init->heat,sizeof(saved_heat));
        memcpy(e+0x54a,&(uint16_t){24},2);
        memcpy(e+0x3ac,&(uint16_t){0x900},2);
        memcpy(e+0x17ca,&(uint16_t){0},2);
        memcpy(e+0x2f4,&(uint32_t){0x1500},4);
        memcpy(e+0x16d0,&(uint32_t){0x04200002},4);
        memcpy(e+0x16d4,&(uint32_t){0x08000400},4);
        gh_enemy202_hit_call amplified={0};
        CHECK(!gh_enemy202_hit_0020a178(&amplified,enemy,&player->view,1,&pc)&&!pc&&
            amplified.reacted&&word(e+0x17ac)==24&&word(e+0x17b4)==24&&
            !(word(e+0x548)>>16)&&word(e+0x2f4)==0x701&&word(b->entry.init->heat+4)==0x40c00000);
        CHECK(!gh_enemy202_hit_0020a178(&amplified,enemy,&player->view,1,&pc)&&
            word(e+0x17b4)==24&&word(b->entry.init->heat+4)==0x40c00000);
        memcpy(e,saved_actor,sizeof(saved_actor));
        memcpy(b->entry.init->heat,saved_heat,sizeof(saved_heat));
    }
    const int active_fx=mode==14||mode==15;
    if(active_fx)mode-=10;
    const int lethal=mode==4||mode==5;
    if(mode>=6){
        const unsigned wanted=mode>=10?10u:mode>=8?0x70u:0;
        const unsigned rank=mode>=12?3:2;
        const size_t rank_table=0x3bf160-0xff000;
        CHECK(rank_table+8<=elf_size&&word(elf+rank_table)==1000&&word(elf+rank_table+4)==3000);
        const uint16_t points=(uint16_t)word(elf+rank_table+4*(rank-2));
        memcpy(b->entry.save.bytes+0x1c,&points,2);
        gh_game_mt predicted;
        uint32_t seed;
        for(seed=1;seed<2048;++seed){
            gh_game_mt_seed_0030f2b0(&predicted,seed);
            uint32_t draw[3];
            CHECK(!gh_game_mt_next_0030f348(&predicted,draw)&&
                !gh_game_mt_next_0030f348(&predicted,draw+1)&&!gh_game_mt_next_0030f348(&predicted,draw+2));
            const unsigned counter=!(draw[1]&3u)?0x70u:e[0x640]==20&&(draw[2]&31u)==3?10u:0;
            if(counter==wanted)break;
        }
        CHECK(seed<2048);
        gh_game_mt_seed_0030f2b0(&b->entry.init->random,seed);
        if(wanted){
            gh_enemy202_hit_call hit={0};
            const uint32_t hp=word(e+0x548);
            CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player->view,rank,&pc)&&!pc&&
                 !hit.reacted&&hit.phase==5&&word(e+0x548)==hp&&
                 word(e+0x2f4)==wanted*256u&&word(b->entry.init->heat+4)==0x40000000);
            CHECK(b->entry.init->random.index==(wanted==10?3u:2u)&&
                 word(e+0x54c)==(wanted==10?0x40400000u:0x40000000u));
            printf("PASS Triangle rank%u stamp%u original counter %X, HP restored, MT index %u\n",
                rank,e[0x640],wanted,b->entry.init->random.index);
            return 0;
        }
        gh_enemy202_hit_call hit={0};
        const unsigned hp=word(e+0x548)>>16;
        const unsigned excitement=word(e+0x16e8);
        CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player->view,rank,&pc)&&!pc&&hit.reacted&&hit.phase==5&&
             word(e+0x2f4)==0x101&&word(b->entry.init->heat+4)==0x40000000&&(word(e+0x548)>>16)==hp-12);
        CHECK(word(e+0x16e8)==excitement+(rank>=3?20u:0));
        printf("PASS Triangle rank%u stamp%u original counter miss, HP %u to %u\n",rank,e[0x640],hp,hp-12);
        return 0;
    }
    if(lethal)memcpy(e+0x54a,&(uint16_t){12},2); /* Controlled pre-contact HP edge. */
    const unsigned hp=word(e+0x548)>>16;
    gh_enemy202_move move={0};
    const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
    fprintf(stderr,"Triangle Take stamp%u status%d PC%08x phase%u hp%u/%u state%08x heat%08x rank%u stun%u\n",
        e[0x640],status,move.frontier,move.damage.phase,word(e+0x548)>>16,hp,word(e+0x2f4),
        word(b->entry.init->heat+4),word(b->entry.save.bytes+0x1c)&0xffff,word(e+0x5b4));
    CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x306838&&move.damage.effect==0x12);
    CHECK((word(e+0x548)>>16)==hp-12&&word(e+0x2f4)==(lethal?0x701u:0x101u)&&
        word(b->entry.init->heat+4)==0x40000000&&word(b->entry.init->heat+8)==0x40000000&&
        (word(b->entry.save.bytes+0x1c)&0xffff)==24&&(word(e+0x5b4)==15||word(e+0x5b4)==30));
    CHECK(move.damage.impact.bank==0x58&&move.damage.impact.index==0x10);
    CHECK(!gh_enemy202_move_bind_impact(&move,effect));
    gh_actor_motion *motion=&enemy->motion.motion;
    const gh_motion_sound_consumer old_sound=motion->b.sound;
    void *old_context=motion->b.sound_context;
    motion->b.sound=triangle_impact_sound;
    motion->b.sound_context=enemy;
    const gh_actor_motion_status resumed=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
    motion->b.sound=old_sound;
    motion->b.sound_context=old_context;
    fprintf(stderr,"Triangle reaction stamp%u status%d PC%08x stage%u phase%u\n",
        e[0x640],resumed,move.frontier,move.stage,move.damage.phase);
    fprintf(stderr,"reaction row%X frame%08x state%08x pos%08x clock%u %u flags%08x\n",
        move.reaction_resource_offset,word(e+0x430),word(e+0x2f4),word(e+0x600),
        word(e+0x5f0),word(e+0x5f4),word(e+0x434));
    gh_game_pl_camera camera={0};
    CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&b->entry.init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
    CHECK(b->entry.init->active_camera==&b->entry.init->camera);
    memcpy(camera.fields+0x200,enemy->entry.object.view.alias_f0,12);
    memcpy(camera.fields+0x210,player->view.alias_f0,12);
    gh_object_opacity_environment opacity={b->entry.init,&camera,&player->view,1};
    if(lethal){
        fprintf(stderr,"lethal scope effect stage%u complete%u EST%u marker%u frames%u\n",
            move.death_effect_create.stage,move.death_effect_create.complete,move.death_effect_create.count,
            move.death_effect_create.configuration_death_part_zero,enemy->motion.motion.motion.frames);
        CHECK(resumed==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x26ef60&&move.substate67_stage==13);
        CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
        CHECK(!gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&
            move.original_returned&&move.impact_create.complete&&move.death_effect_create.complete);
        CHECK(word(e+0x2f4)==0x00010701&&word(e+0x430)==0x3f800000);
        CHECK(!gh_hitarea_object_set_active_001fd668(&tail->give_objects[4],0,&pc));
        const gh_motion_effect_consumer old_effect=motion->b.effect;
        void *old_effect_context=motion->b.context;
        motion->b.effect=release_stamp19_effect;
        motion->b.context=(void *)effect;
        motion->b.sound=triangle_impact_sound;
        motion->b.sound_context=enemy;
        gh_effects_frame_globals fx_globals={0};
        gh_game_scene_aux fx_profile={0};
        gh_game_effects_frame fx_frame={0};
        uint32_t fx_clock=0;
        CHECK(!gh_effects_frame_globals_from_elf(&fx_globals,elf,elf_size));
        CHECK(!gh_effect_create_bind_trail_pools(effect->storage.effects,b->entry.pools));
        const gh_effects_frame_bindings fx={.storage=effect->storage,.work=effect->work,.init=b->entry.init,
            .current_player=&player->view,.globals=&fx_globals,.profile=&fx_profile,.clock=stamp19_effect_clock,
            .clock_context=&fx_clock,.atan_coeff=effect->atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.actors=b->actors};
        unsigned frames=0;
        while(frames<160&&(word(e+0x2f4)&0xffff)!=0x0202){
            CHECK(!gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc));
            CHECK(!gh_hitarea_frame_resume_bound_001fdfd8(b->entry.init,b->entry.work,1,
                GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
            gh_enemy202_move next={0};
            CHECK(!gh_enemy202_move_bind_impact(&next,effect));
            CHECK(!gh_enemy202_move_bind_opacity(&next,&opacity));
            const gh_actor_motion_status tick=gh_enemy202_move_00208be0(&next,enemy,&player->view,elf,elf_size);
            if(tick)fprintf(stderr,"lethal tick %u stamp%u frontier %08x stage%u mode%08x motion%zu frame%08x\n",
                frames+1,e[0x640],next.frontier,next.stage,word(e+0x2f4),motion->motion.offset,word(e+0x430));
            CHECK(!tick);
            if(active_fx){
                const gh_effect_status fx_status=gh_game_effects_frame_update_0030f228(&fx_frame,&fx);
                if(fx_status)fprintf(stderr,"lethal effects Update %u status%d at %08x\n",frames+1,fx_status,fx_frame.frontier);
                CHECK(!fx_status);
                if(frames==4){
                    gh_display_state display={0};
                    CHECK(!gh_display_state_from_elf(&display,elf,elf_size)&&
                          !gh_display_static_initialize_002a48a8(&display,1,0xffff));
                    const gh_camera_projection_display projection={&display.screen_width,&display.screen_height_bits,
                        &display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
                    float target[3],eye[3];
                    memcpy(target,enemy->entry.object.view.alias_f0,12);target[1]+=1;
                    eye[0]=target[0]+2;eye[1]=target[1]+2;eye[2]=target[2]+7;
                    memcpy(camera.fields+0x200,target,12);memcpy(camera.fields+0x210,eye,12);
                    CHECK(!gh_game_camera_project_00138740(&camera,&projection,&pc));
                    gh_stage_textures *textures=NULL;
                    CHECK(!gh_stage_textures_create(&textures));
                    unsigned packets=0;
                    const gh_effects_trans_bindings draw={.emit=capture_knockdown,.context=&packets,.storage=effect->storage,.work=effect->work,.globals=&fx_globals,
                       .display=&display,.policy=GH_STATIC_BINARY32_REFERENCE,.cvt_policy=GH_FRAME_CHOP_REFERENCE,
                       .camera=&camera,.init=b->entry.init,.textures=textures};
                    unsigned trails=0,ground=0;
                    for(unsigned slot=0;slot<1024;slot++){
                        gh_effect_esp_view v;
                        if(!gh_effect_create_esp_at(effect->storage.effects,slot,&v)&&v.type==0x1a&&
                           gh_effect_knockdown_esp_is_bound(effect->storage.effects,&v)){
                            CHECK(v.initialized&&v.actor->bytes==e&&v.parent_emitter==-1&&word(v.payload+0x228)>0);
                            const gh_effect_sprite_camera sprite={&camera,b->entry.init,&display,
                                GH_STATIC_BINARY32_REFERENCE,GH_FRAME_CHOP_REFERENCE};
                            gh_effect_sprite_projection projected={0};
                            float alpha=0;
                            CHECK(!gh_effect_sprite_project_002fe0d8(effect->storage.effects,slot,v.serial,
                                &sprite,&projected,&pc)&&projected.visible);
                            CHECK(!gh_effect_actor_sprite_alpha_002fec38(effect->storage.effects,&v,128,1,&alpha,&pc)
                                  &&alpha==128);
                            ground++;
                        }
                        if(!gh_effect_create_esp_at(effect->storage.effects,slot,&v)&&
                           gh_effect_esp_trail_is_bound(effect->storage.effects,&v)&&v.record.bytes[0xbe]==25){
                            const float *history=NULL;unsigned count=0;
                            CHECK(v.initialized&&v.actor->bytes==e&&
                                !gh_effect_create_esp_trail_view(effect->storage.effects,slot,v.serial,&history,&count)&&
                                count==6&&history[3]==1);
                            gh_effect_trans_packet packet={0};
                            gh_effect_status rendered=gh_esp09_draw_002ec398(&draw,slot,&v,0,&packet,&pc);
                            fprintf(stderr,"knockdown type09 %u stride%u draw status%d pc%08x count%u\n",
                                e[0x640],word(v.payload+0x2e4),rendered,pc,packet.quad_count);
                            CHECK(!rendered&&!pc&&packet.original_callee==0x2edf70&&packet.quad_count==5&&
                                  packet.material&&packet.material->source==v.texture.bytes&&
                                  packet.material->width==64&&packet.material->height==64&&
                                  packet.material->psm==19&&packet.tex0==UINT64_C(0x2000000599308000));
                            /* Independent physical CLUT check (swap the palette's bits 3/4).
                             * This compares the actual uploaded bytes, including raw GS alpha. */
                            const uint8_t *rgba=packet.material->rgba_gs;
                            for(unsigned pixel=0;pixel<4096;pixel++){
                                const unsigned src=v.texture.bytes[0x40+pixel];
                                const unsigned index=(src&0xe7)|((src&8)<<1)|((src&16)>>1);
                                CHECK(!memcmp(rgba+pixel*4,v.texture.bytes+0x1040+index*4,4));
                            }
                            trails++;
                        }
                    }
                    CHECK(trails==1&&ground==2);
                    gh_game_effects_trans trans={0};
                    gh_effect_status result=gh_game_effects_trans_002fb310(&trans,&draw);
                    CHECK(!result&&trans.complete&&packets==28);
                    gh_stage_textures_destroy(textures);
                    printf("PASS actual stamp%u 58:2F has %u original type09 trails and native type1A Init/Move through Update5\n",e[0x640],trails);

                }
            }
            ++frames;
        }
        motion->b.effect=old_effect;
        motion->b.context=old_effect_context;
        motion->b.sound=old_sound;
        motion->b.sound_context=old_context;
        fprintf(stderr,"lethal final stamp%u frames%u mode%08x\n",e[0x640],frames,word(e+0x2f4));
        CHECK(frames<160&&(word(e+0x2f4)&0xffff)==0x0202);
        uint8_t *save_row=NULL;
        for(unsigned i=0;i<room->active[8];i++){
            uint8_t *entry=room->active+12+i*24;
            if(entry[0x13]==e[0x640])save_row=entry;
        }
        CHECK(save_row&&!save_row[0x14]);
        motion->b.effect=release_stamp19_effect;
        motion->b.context=(void *)effect;
        const unsigned count=word(b->entry.init->enemies+0x508);
        gh_audio_registry *registry=NULL;
        gh_se_voice_engine *voices=NULL;
        gh_se_mix mix;
        max_align_t transport_identity;
        CHECK(!gh_audio_registry_create(&registry)&&
            !gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
            !gh_se_voice_create(registry,(gh_audio_output *)&transport_identity,&mix,&voices));
        stamp19_release_fixture removal={.owner=resolver->enemies,.voices=voices};
        uint32_t handle=0;
        CHECK(!gh_enemy_ems_handle_for_actor(resolver->enemies,&enemy->entry.object,&handle)&&handle);
        /* Select a deterministic no-drop test branch using the actual MT. */
        gh_game_mt_seed_0030f2b0(&b->entry.init->random,1);
        gh_game_mt expected=b->entry.init->random;
        uint32_t draw[2];
        CHECK(!gh_game_mt_next_0030f348(&expected,draw)&&!gh_game_mt_next_0030f348(&expected,draw+1)&&
            draw[0]%50>0&&(draw[1]&3u));
        unsigned fade=0;
        for(;fade<100&&!removal.removed;fade++){
            gh_enemy202_move next={0};
            CHECK(!gh_enemy202_move_bind_impact(&next,effect));
            CHECK(!gh_enemy202_move_bind_opacity(&next,&opacity));
            CHECK(!gh_enemy202_move_bind_room_state(&next,room));
            CHECK(!gh_enemy202_move_bind_death_release(&next,release_stamp19_fixture,&removal));
            const gh_actor_motion_status tick=gh_enemy202_move_00208be0(&next,enemy,&player->view,elf,elf_size);
            if(tick)fprintf(stderr,"Triangle fade frame%u stamp%u status%d PC%08x phase%u remove%u item%u\n",
                fade,e[0x640],tick,next.frontier,next.death_fade_phase,removal.remove.stage,next.death_item);
            CHECK(!tick&&next.original_returned);
            if(!fade)CHECK(!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
            if(active_fx)CHECK(!gh_game_effects_frame_update_0030f228(&fx_frame,&fx));
        }
        CHECK(removal.removed==1&&word(b->entry.init->enemies+0x508)==count-1&&save_row[0x14]==1);
        printf("PASS lethal Triangle stamp%u actual clips %u + fade %u, RoomSave and 290770\n",e[0x640],frames,fade);
        motion->b.effect=old_effect;
        motion->b.context=old_effect_context;
        gh_se_voice_destroy(voices);
        gh_audio_registry_destroy(registry);
        if(active_fx){
            int borrowed=1;
            CHECK(!gh_effect_create_actor_has_live_refs(effect->storage.effects,&enemy->entry.object.view,&borrowed)&&!borrowed);
            printf("PASS integrated lethal stamp%u effect lifetime: %u+%u updates, 28 Draw packets at Update5, actor refs cleared\n",e[0x640],frames,fade);
            return 0;
        }
        CHECK(!retire_stamp19_trans(resolver->enemies,live,handle,effect,&player->view,
            b->entry.init,b->actors,elf,elf_size,b->entry.pools,b->default_heap));
        return 0;
    }
    CHECK(resumed==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x26ef60&&move.impact_create.complete);
    CHECK(move.reaction_resource_offset==(e[0x640]==19?0x784u:0x2e0u)&&
        word(e+0x430)==0x3f800000&&word(e+0x2f4)==0x00010101&&word(e+0x600)==0x41700000&&
        word(e+0x5f0)==9&&word(e+0x5f4)==92&&!(word(e+0x434)&8u));
    CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
    const gh_actor_motion_status finished=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
    if(finished)fprintf(stderr,"Triangle final status%d PC%08x\n",finished,move.frontier);
    CHECK(!finished&&move.original_returned&&word(e+0x430)==0x3f800000);
    CHECK(!gh_hitarea_object_set_active_001fd668(&tail->give_objects[4],0,&pc));
    for(unsigned frame=2;frame<=3;frame++){
        CHECK(!gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc));
        CHECK(!gh_hitarea_frame_resume_bound_001fdfd8(b->entry.init,b->entry.work,1,
            GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
        gh_enemy202_move next={0};
        CHECK(!gh_enemy202_move_bind_opacity(&next,&opacity));
        const gh_actor_motion_status step=gh_enemy202_move_00208be0(&next,enemy,&player->view,elf,elf_size);
        if(step)fprintf(stderr,"Triangle continuation frame%u PC%08x stage%u\n",frame,next.frontier,next.stage);
        float sample;
        memcpy(&sample,e+0x430,4);
        CHECK(!step&&next.original_returned&&sample==(float)frame);
    }
    CHECK((word(e+0x548)>>16)==hp-12&&word(b->entry.init->heat+4)==0x40000000);

    puts("PASS actual PL00 Triangle clip -> R100 Give4 ledger -> original stamp Take");
    return 0;
}
#undef VERIFY

static gh_effect_status capture_em00_ground_sprite(void *context,const gh_effect_trans_packet *packet)
{
    unsigned *seen=context;
    if(packet->kind!=GH_EFFECT_PASS_SPRITE||!packet->material||packet->quad_count!=1||
       packet->quads[0].vertex_count!=4||packet->source!=GH_EFFECT_SURFACE_MATERIAL)
        return GH_EFFECT_UNSUPPORTED;
    if(packet->original_callee!=0x2fec38||packet->prim!=0x54||packet->order.bank!=2||
       packet->quads[0].vertices[0].q<=0||
       packet->quads[0].vertices[0].x12_4==packet->quads[0].vertices[3].x12_4)
        return GH_EFFECT_UNSUPPORTED;
    ++*seen;
    return GH_EFFECT_OK;
}

static int em00_attack_effect(gh_enemy_actor *enemy,gh_game_title_player *player,
    const gh_enemy_actor_bindings *b,const gh_effect_create_bindings *effects,
    const void *elf,size_t elf_size,int rank5)
{
    uint8_t *actor=enemy->entry.object.view.bytes;
    CHECK(actor[0x640]==20&&word(actor+0x564)==0x200);
    const unsigned effect_index=rank5?0x5a:0x2c;
    const unsigned sequence=rank5?0x19a440:0x19a380;
    if(rank5)memcpy(b->entry.save.bytes+0x1c,&(uint16_t){4000},2);
    float target[3],origin[3],yaw;
    memcpy(origin,enemy->entry.object.view.alias_f0,12);
    memcpy(target,origin,12);
    target[2]+=1.775f; /* Original observed row144 XZ² interval. */
    memcpy(player->view.alias_f0,target,12);
    memcpy(player->view.bytes+0x630,target,12);
    uint32_t pc;
    CHECK(!gh_player_target_angle_002da038(elf,elf_size,origin,target,0,3.1415927f,&yaw,&pc));
    memcpy(actor+0x104,&yaw,4);
    memcpy(actor+0x2f4,&(uint32_t){0x1500},4); /* Original Windows selected state. */
    gh_game_pl_camera camera={0};
    CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&b->entry.init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
    memcpy(camera.fields+0x200,origin,12);
    memcpy(camera.fields+0x210,target,12);
    const gh_object_opacity_environment opacity={b->entry.init,&camera,&player->view,1};
    enemy->motion.motion.b.sound=record_stamp19_attack_sound;
    enemy->motion.motion.b.sound_context=enemy;
    unsigned count=0;
    for(unsigned frame=0;frame<4&&!count;frame++){
        gh_enemy202_move move={0};
        CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
        CHECK(!gh_enemy202_move_bind_impact(&move,effects));
        const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
        if(status)fprintf(stderr,"EM00 effect frame%u status%d frontier %08x stage%u FX%u\n",
            frame,status,move.frontier,move.stage,word(actor+0x3ac)>>16);
        CHECK(!status&&move.original_returned);
        gh_actor_motion *motion=&enemy->motion.motion;
        fprintf(stderr,"EM00 observed row%x motion%zx seq%zx distance%08x mode%08x cooldown%08x\n",move.reaction_resource_offset,motion->motion.offset,motion->sequence_offset,word(actor+0x618),word(actor+0x2f4),word(actor+0x54c));
        CHECK(motion->motion.offset==0x198c00&&motion->sequence_offset==sequence);
        if(word(actor+0x3ac)>>16){
            CHECK(move.death_effect_create.complete&&move.death_effect_create.row==4&&
                 move.death_effect_create.request.index==effect_index);
            const unsigned parts[]={10,0,25,21};
            for(unsigned slot=0;slot<256;slot++){
                gh_effect_emitter_view v;
                if(gh_effect_create_emitter_at(effects->storage.effects,slot,&v)||word(v.payload+0x18c)!=((effect_index<<16)|0x58u))
                    continue;
                CHECK(count<4&&v.initialized&&v.model==motion->b.model&&v.part==v.model->parts+parts[count]&&
                    v.actor->bytes==actor&&v.selector==v.actor&&!word(v.payload+0x110)&&
                    word(v.payload+0x1e0)==word(actor+0x114));
                count++;
            }
        }
    }
    CHECK(count==4);
    gh_effects_frame_globals globals={0};
    gh_game_scene_aux profile={0};
    gh_game_effects_frame update={0};
    uint32_t clock=0;
    CHECK(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size));
    const gh_effects_frame_bindings fx={.storage=effects->storage,.work=effects->work,.init=b->entry.init,
        .current_player=&player->view,.globals=&globals,.profile=&profile,.clock=stamp19_effect_clock,
        .clock_context=&clock,.atan_coeff=effects->atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.actors=b->actors};
    gh_display_state display={0};
    CHECK(!gh_display_state_from_elf(&display,elf,elf_size)&&
        !gh_display_static_initialize_002a48a8(&display,1,0xffff));
    const gh_camera_projection_display projection={&display.screen_width,&display.screen_height_bits,
        &display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
    origin[1]+=1;float eye[3]={origin[0]+2,origin[1]+2,origin[2]+7};
    memcpy(camera.fields+0x200,origin,12);memcpy(camera.fields+0x210,eye,12);
    CHECK(!gh_game_camera_project_00138740(&camera,&projection,&pc));
    gh_stage_textures *textures=NULL;
    CHECK(!gh_stage_textures_create(&textures));
    unsigned drawn=0;
    const gh_effects_trans_bindings draw={.storage=effects->storage,.work=effects->work,.globals=&globals,
        .display=&display,.policy=GH_STATIC_BINARY32_REFERENCE,.cvt_policy=GH_FRAME_CHOP_REFERENCE,
        .emit=capture_em00_ground_sprite,.context=&drawn,.camera=&camera,.init=b->entry.init,.textures=textures};
    CHECK(!gh_effect_create_bind_trail_pools(effects->storage.effects,b->entry.pools));
    const unsigned boundary_frame=(rank5?12:16)+1;
    for(unsigned frame=1;frame<=boundary_frame;frame++){
        const gh_effect_status status=gh_game_effects_frame_update_0030f228(&update,&fx);
        if(frame<boundary_frame)CHECK(!status&&globals.emitter_count_3c3bc0==4);
        if(!rank5&&frame>=12&&frame<=14){
            gh_game_effects_trans trans={0};
            const gh_effect_status rendered=gh_game_effects_trans_002fb310(&trans,&draw);
            fprintf(stderr,"CPU ground Draw at frame%u status%d frontier%08x packet%u\n",
                frame,rendered,trans.frontier,drawn);
            CHECK(!rendered&&trans.complete);
        }
        if(frame==boundary_frame){fprintf(stderr,"TRAIL status %d frontier %08x\n",status,update.frontier);CHECK(!status);}
    }
    CHECK(drawn==(rank5?0u:4u));

    unsigned warp=0,ground=0,trail=0,nondegenerate=0;
    for(unsigned slot=0;slot<1024;slot++){
        gh_effect_esp_view child;
        if(gh_effect_create_esp_at(effects->storage.effects,slot,&child)||
           !gh_effect_em00_attack_esp_is_bound(effects->storage.effects,&child))continue;
        CHECK(child.initialized&&child.actor->bytes==actor&&child.selector==child.actor);
        if(child.type==0x12)warp++;
        else if(child.type==9){
            const float *pos=NULL;unsigned count=0;
            CHECK(!gh_effect_create_esp_trail_view(effects->storage.effects,slot,child.serial,&pos,&count)&&
                count==20&&pos[3]==1&&pos[79]==1&&child.parent_emitter>=0&&word(child.payload+0x2e4)==4);
            fprintf(stderr,"trail %08x %08x flags %08x widths %08x %08x bias %08x opacity %u %u mode %u\n",word(child.payload+0x2e0),word(child.payload+0x2e4),word(child.payload+0x11c),word(child.payload+0x20),word(child.payload+0x24),word(child.payload+0x254),child.payload[0x24c],child.payload[0x24d],child.payload[0x247]); gh_effect_trans_packet pkt; uint32_t drawpc=0; gh_effect_status drawstatus=gh_esp09_draw_002ec398(&draw,slot,&child,0,&pkt,&drawpc); CHECK(!drawstatus&&!drawpc&&pkt.original_callee==0x2edf70&&pkt.quad_count==19&&
                pkt.order.bank==2&&pkt.quads[0].vertex_count==6&&pkt.prim==0x54&&
                pkt.alpha==UINT64_C(0x8000000048)&&pkt.test==0x5000d&&pkt.zbuf==UINT64_C(0x10a0000f8)&&
                !pkt.frame_mask&&pkt.material&&pkt.material->source==child.texture.bytes);
            CHECK(pkt.quads[0].vertices[0].t==0&&pkt.quads[18].vertices[5].t==-1);
            for(unsigned segment=0;segment<pkt.quad_count;segment++){
                const gh_effect_trans_quad *q=pkt.quads+segment;
                for(unsigned i=0;i<q->vertex_count;i++){
                    CHECK(q->vertices[i].q==1&&q->vertices[i].z>0&&q->vertices[i].z<=65535);
                }
                for(unsigned i=0;i+2<q->vertex_count;i+=3){
                    const gh_effect_trans_vertex *v=q->vertices+i;
                    const int64_t ax=v[1].x12_4-v[0].x12_4,ay=v[1].y12_4-v[0].y12_4;
                    const int64_t bx=v[2].x12_4-v[0].x12_4,by=v[2].y12_4-v[0].y12_4;
                    if(ax*by-ay*bx)nondegenerate++;
                }
            }
            trail++;
        }else{CHECK(child.type==0x1a&&child.parent_emitter==-1&&word(child.payload+0x228)>0);ground++;}
    }
    gh_stage_textures_destroy(textures);
    CHECK(trail==6&&nondegenerate>0&&warp>0&&(rank5||ground>=2));
    printf("PASS 58:%02X original cubic type09 Draw: %u packets, 19 strips each, %u nondegenerate triangles\n",
        effect_index,trail,nondegenerate);
    printf("PASS native 58:%02X Effects Update through frame%u: %u type09 histories, %u warp, %u ground\n",
        effect_index,boundary_frame,trail,warp,ground);
    enemy->motion.motion.b.sound=NULL;
    enemy->motion.motion.b.sound_context=NULL;
    printf("PASS actual R100 stamp20 21A538 row144 SEQ%06X -> 14FB48 bank58:%02X, four authentic emitter parts\n",
        sequence,effect_index);
    return 0;
}

typedef struct {
    const gh_enemy_devil_entry *devil;
    const gh_motion_sound_request *pending;
    gh_game_mt before_common;uint32_t status_before;
    unsigned calls;
} devil_cue_proof;

static gh_actor_motion_status devil_cue(void *context,const gh_motion_sound_request *request,
    uint32_t *handle,uint32_t *frontier)
{
    devil_cue_proof *proof=context;
    const gh_enemy_entry *entry=&proof->devil->entry;
    CHECK(word(entry->object.view.bytes+0x16d4)&0x00100000u);
    if(request->model!=&entry->initialize.model.model||request->actor!=&entry->object.view||
        request->bank||request->program!=5||request->part||request->other_actor||
        request->argument7||request->argument8)return GH_ACTOR_MOTION_ARGUMENT;
    if(!proof->calls++){
        CHECK(word(entry->object.view.bytes+0x16d4)==(proof->status_before|0x100000u)&&
            !memcmp(&proof->before_common,&entry->b.init->random,sizeof(proof->before_common)));
        fprintf(stderr,"TRANSFORM_COMMON_OLD flags%08X status%08X->%08X fullMTunchanged beforeCORE05\n",
            entry->request.flags,proof->status_before,word(entry->object.view.bytes+0x16d4));
        proof->pending=request;
        *frontier=0x2cba48;
        return GH_ACTOR_MOTION_CALLEE;
    }
    if(proof->calls!=2||proof->pending!=request)return GH_ACTOR_MOTION_ARGUMENT;
    *handle=1;
    *frontier=0;
    return GH_ACTOR_MOTION_OK;
}

typedef struct {
    gh_enemy_ems *ems;
    const gh_effect_create_bindings *effect;
    const gh_motion_sound_request *pending;
    unsigned calls;
    gh_motion_sound_request rise_cue[2], approach_cue;
    unsigned rise_calls, approach_calls;
} ems_devil_fixture;

static gh_actor_motion_status ems_devil_cue(void *context,const gh_motion_sound_request *cue,
    uint32_t *handle,uint32_t *frontier)
{
    ems_devil_fixture *fixture=context;
    if(fixture->calls==2&&fixture->rise_calls<2){
        const int16_t program=fixture->rise_calls?4:0x0a;
        if(cue->bank==1&&cue->program==program&&cue->model&&cue->actor&&
            cue->model->root.bytes==cue->actor->bytes&&!cue->part&&!cue->other_actor&&
            !cue->argument7&&!cue->argument8){
            fixture->rise_cue[fixture->rise_calls++]=*cue;
            *handle=1;
            *frontier=0;
            return GH_ACTOR_MOTION_OK;
        }
    }
    if(fixture->calls==2&&fixture->rise_calls==2&&!fixture->approach_calls&&
        cue->model&&cue->actor&&cue->actor->size>=0x642&&cue->model->root.bytes==cue->actor->bytes&&
        cue->actor->bytes[0x2f5]==0x12&&cue->bank==1&&
        cue->program==(int16_t)((word(cue->actor->bytes+0x424)&0xffffu)+10u)&&
        !cue->part&&!cue->other_actor&&!cue->argument7&&!cue->argument8){
        fixture->approach_cue=*cue;
        fixture->approach_calls++;
        *handle=1;
        *frontier=0;
        return GH_ACTOR_MOTION_OK;
    }
    if(!cue->model||!cue->actor||cue->model->root.bytes!=cue->actor->bytes||
        cue->bank||cue->program!=5||cue->part||cue->other_actor||cue->argument7||cue->argument8)
        return GH_ACTOR_MOTION_ARGUMENT;
    if(!fixture->calls++){
        fixture->pending=cue;
        *frontier=0x2cba48;
        return GH_ACTOR_MOTION_CALLEE;
    }
    if(fixture->calls!=2||fixture->pending!=cue)return GH_ACTOR_MOTION_ARGUMENT;
    *handle=1;
    *frontier=0;
    return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status ems_devil_spawn(void *context,const gh_enemy_actor *parent,
    const gh_enemy_request *request,uint32_t *frontier)
{
    ems_devil_fixture *fixture=context;
    return gh_enemy_ems_spawn_devil_002905d0(fixture->ems,parent,request,fixture->effect,
        ems_devil_cue,fixture,frontier);
}

static gh_effect_status devil_draw_packet(void *context,const gh_effect_trans_packet *packet)
{
    uint32_t *counts=context;
    unsigned group=packet->original_callee==0x2e9d48?1:packet->original_callee==0x2ec398?2:0;
    ++counts[group];
    return GH_EFFECT_OK;
}

static int check_devil_manager_retirement(gh_disc *, gh_enemy_ems *, const gh_enemy_actor *,
                                          const gh_enemy_request *, const gh_effect_create_bindings *,
                                          const gh_enemy_actor_bindings *, gh_se_voice_engine *,
                                          gh_sound_control *, const void *, size_t, gh_heap *,
                                          const gh_title_player_view *, const gh_scene_nearcheck *, const gh_enemy_actor *);
static int check_registered_transform_player_take(gh_disc *, gh_enemy_ems *, const gh_enemy_ems_live *,
                                                  const gh_enemy_actor_bindings *, const void *, size_t);
typedef struct {
    gh_game_title_player *player;
    gh_sound_control sound;
    gh_game_player_abort abort;
    unsigned action_attempts,action_completed,voice_attempts[2],voice_completed[2],second_stop;
} devil_grab_player_fixture;
static gh_player_abort_status devil_grab_action(void *context,uint32_t handle,uint32_t *pc)
{
    devil_grab_player_fixture *f=context;
    if(handle!=11)return GH_PLAYER_ABORT_ARGUMENT;
    if(!f->action_attempts++){*pc=0x1f6f10;return GH_PLAYER_ABORT_CALLEE;}
    ++f->action_completed;*pc=0;return GH_PLAYER_ABORT_OK;
}
static gh_player_abort_status devil_grab_voice(void *context,uint32_t handle,uint32_t *pc)
{
    devil_grab_player_fixture *f=context;const unsigned i=handle==22?0:1;
    if(handle!=22&&handle!=33)return GH_PLAYER_ABORT_ARGUMENT;
    if(!f->voice_attempts[i]++){*pc=0x2cbba0;return GH_PLAYER_ABORT_CALLEE;}
    ++f->voice_completed[i];*pc=0;return GH_PLAYER_ABORT_OK;
}
static gh_player_frame_status devil_grab_abort(void *context,gh_game_title_player *player,uint32_t *pc)
{
    devil_grab_player_fixture *f=context;
    if(player!=f->player)return GH_PLAYER_FRAME_ARGUMENT;
    const gh_player_abort_bindings b={.player=player,.sound=&f->sound,
        .action_exit_001f6f10=devil_grab_action,.se_stop_002cbba0=devil_grab_voice,.context=f};
    const gh_player_abort_status status=gh_game_player_abort_00126770(&f->abort,&b);
    *pc=f->abort.frontier;
    return !status?GH_PLAYER_FRAME_OK:status==GH_PLAYER_ABORT_UNSUPPORTED?
        GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE;
}
static gh_player_frame_status devil_grab_second_stop(void *context,uint32_t handle,uint32_t *pc)
{
    devil_grab_player_fixture *f=context;(void)handle;++f->second_stop;*pc=0x2cbba0;
    return GH_PLAYER_FRAME_UNSUPPORTED;
}
static int check_devil_player_grab(gh_enemy_ems *owner,gh_enemy_entry *entry,gh_game_title_player *player)
{
    CHECK(entry&&entry->b.init&&entry->b.work&&entry->object.view.size>=0x1944);
    gh_game_init_state *init=entry->b.init;gh_boot_work *work=entry->b.work;
    uint8_t saved_player[GH_TITLE_PLAYER_BYTES],saved_enemy[0x1944];
    uint8_t *p=player->view.bytes,*e=entry->object.view.bytes;
    memcpy(saved_player,p,sizeof(saved_player));memcpy(saved_enemy,e,sizeof(saved_enemy));
    const gh_enemy_request request=entry->request;const gh_title_player_view enemy_view=entry->object.view;
    const uint32_t room=work->room,count=word(init->enemies+0x514);const uint8_t active=init->enemies[0x53c],published=entry->published;
    const gh_game_mt random=init->random;
    devil_grab_player_fixture f={.player=player,.sound={.initialized=1,.flags_ac=0x400001,.flags_b0=0x400002}};
    gh_player_devil_grab_bindings b={.player=player,.init=init,.work=work,.enemies=owner,.attacker=entry,
        .abort_00126770=devil_grab_abort,.se_stop_002cbba0=devil_grab_second_stop,.context=&f};
    memcpy(e+0x2f4,&(uint32_t){0x5000},4);memcpy(p+0x165c,&(uint32_t){11},4);
    memcpy(p+0x161c,&(uint32_t){22},4);memcpy(p+0x1620,&(uint32_t){33},4);
    memcpy(p+0x54c,&(uint32_t){0x40400000},4);memset(p+0x694,0,4);
    init->enemies[0x53c]=0;memcpy(init->enemies+0x514,&(int32_t){-3},4);
    const uint32_t hp=word(p+0x548);gh_player_devil_grab_call call={0};uint32_t pc;
    for(unsigned attempt=0;attempt<3;++attempt){
        CHECK(gh_game_player_devil_grab_00129718(&call,&b,5,&pc)==GH_PLAYER_FRAME_CALLEE&&
            pc==(attempt?0x2cbba0u:0x1f6f10u)&&call.stage==1&&word(p+0x2f4)==0x0d01&&
            word(p+0x54c)==0x40400000&&word(p+0x548)==hp&&!init->enemies[0x53c]&&
            word(init->enemies+0x514)==UINT32_C(0xfffffffd)&&!word(p+0x694)&&
            !memcmp(&random,&init->random,sizeof(random)));
    }
    CHECK(!gh_game_player_devil_grab_00129718(&call,&b,5,&pc)&&!pc&&call.stage==6&&
        call.attacker_handle==entry->handle&&word(p+0x694)==entry->handle&&
        !word(p+0x165c)&&!word(p+0x161c)&&!word(p+0x1620)&&word(p+0x54c)==0x40a00000&&
        word(p+0x548)==hp&&init->enemies[0x53c]==2&&word(init->enemies+0x514)==2&&
        f.action_attempts==2&&f.action_completed==1&&f.voice_attempts[0]==2&&f.voice_attempts[1]==2&&
        f.voice_completed[0]==1&&f.voice_completed[1]==1&&!f.second_stop&&
        f.sound.flags_ac==1&&f.sound.flags_b0==2&&!memcmp(&random,&init->random,sizeof(random)));
    uint8_t completed[GH_TITLE_PLAYER_BYTES];memcpy(completed,p,sizeof(completed));
    CHECK(!gh_game_player_devil_grab_00129718(&call,&b,5,&pc)&&!memcmp(completed,p,sizeof(completed))&&f.action_attempts==2);
    gh_player_devil_grab_bindings foreign=b;foreign.context=&call;
    CHECK(gh_game_player_devil_grab_00129718(&call,&foreign,5,&pc)==GH_PLAYER_FRAME_BUSY&&!memcmp(completed,p,sizeof(completed)));
    CHECK(!gh_game_player_devil_grab_00129718(&call,&b,5,&pc)&&!pc&&!call.frontier);
    call=(gh_player_devil_grab_call){0};memcpy(init->enemies+0x514,&(uint32_t){9},4);
    CHECK(!gh_game_player_devil_grab_00129718(&call,&b,5,&pc)&&word(init->enemies+0x514)==9&&!f.second_stop);
    for(unsigned mode=0;mode<14;++mode){
        memcpy(p,saved_player,sizeof(saved_player));memcpy(e,saved_enemy,sizeof(saved_enemy));
        entry->request=request;entry->object.view=enemy_view;entry->published=published;work->room=room;
        memcpy(e+0x2f4,&(uint32_t){0x5000},4);
        gh_enemy_entry copied=*entry;gh_player_devil_grab_bindings bad=b;unsigned argument=5;
        if(mode==0)argument=4;
        if(mode==1)work->room=0x101;
        if(mode==2)bad.attacker=&copied;
        if(mode==3)entry->published=0;
        if(mode==4)memcpy(e+0x564,&(uint32_t){0x21f},4);
        if(mode==5)memcpy(e+0x640,&(uint16_t){0xfe},2);
        if(mode==6)e[0x1650]=1;
        if(mode==7)memcpy(e+0x16c4,&(uint32_t){6},4);
        if(mode==8)memcpy(e+0x2f4,&(uint32_t){0x00015000},4);
        if(mode==9)entry->request.flags=0;
        if(mode==10)memcpy(e+0x214,&(uint32_t){0x4479c0},4);
        if(mode==11)entry->object.view.original_vtable214=0x4479c0;
        if(mode==12)memcpy(e+0x2fe,&(uint16_t){0x221},2);
        if(mode==13)bad.enemies=NULL;
        uint8_t before[GH_TITLE_PLAYER_BYTES];memcpy(before,p,sizeof(before));gh_player_devil_grab_call rejected={0};
        CHECK(gh_game_player_devil_grab_00129718(&rejected,&bad,argument,&pc)!=GH_PLAYER_FRAME_OK&&
            !rejected.bound&&!memcmp(before,p,sizeof(before))&&!memcmp(&random,&init->random,sizeof(random)));
    }
    memcpy(p,saved_player,sizeof(saved_player));memcpy(e,saved_enemy,sizeof(saved_enemy));
    entry->request=request;entry->object.view=enemy_view;entry->published=published;work->room=room;
    init->enemies[0x53c]=active;memcpy(init->enemies+0x514,&count,4);
    puts("PASS real canonical Devil arg5 player129718, original abort retries, signed manager min, typed694, unchanged HP/MT and14 owner rejects");
    return 0;
}

static unsigned death_half(const uint8_t *p);
/* CAC8's selector and final probability use separate MT draws. The
 * original table is indexed by rank, not by the actor's 17B9 selector. */
static int check_hit_roll_0020cac8(const void *elf, size_t bytes)
{
  const uint8_t *table = gh_elf_file_span(elf, bytes, 0x431e90, 20);
  CHECK(table && gh_elf_le32(table) == 0x20cc5c && gh_elf_le32(table + 4) == 0x20cc70 &&
        gh_elf_le32(table + 8) == 0x20cc80 && gh_elf_le32(table + 12) == 0x20cc80 &&
        gh_elf_le32(table + 16) == 0x20cc94);
  uint8_t actor[0x1944] = {0}, saved[sizeof(actor)];
  memcpy(actor + 0x17ac, &(uint32_t){100}, 4);
  memcpy(actor + 0x5a8, &(uint32_t){0x3f800000}, 4);
  for (unsigned selector = 1; selector <= 2; selector++)
    for (unsigned rank = 1; rank <= 5; rank++)
      for (unsigned force = 0; force <= 2; force++) {
        unsigned selected = 0, declined = 0, early = 0;
        for (unsigned seed = 1; seed <= 128; seed++) {
          gh_game_mt actual, expected;
          uint32_t draw = 0, pc = 0;
          unsigned mode = 99;
          gh_game_mt_seed_0030f2b0(&actual, seed);
          expected = actual;
          actor[0x17bc] = (uint8_t)selector;
          memcpy(saved, actor, sizeof(saved));
          int rejected = 0;
          if (selector == 1) {
            CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
            rejected = draw & 1u;
          }
          unsigned want = 0;
          if (!rejected) {
            CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
            const int roll = rank == 1   ? !(draw & 7u)
                             : rank == 2 ? draw % 6u == 0
                             : rank == 5 ? draw % 3u == 0
                                         : !(draw & 3u);
            want = (force == 1 || roll) ? 0x46u : 0u;
          }
          CHECK(
              gh_enemy_hit_roll_0020cac8(elf, bytes, actor, 0x17, rank, force, 0, 0, &actual, &mode, &pc) &&
              mode == want && !memcmp(&actual, &expected, sizeof(actual)) &&
              !memcmp(actor, saved, sizeof(actor)));
          if (rejected)
            early++;
          else if (want)
            selected++;
          else
            declined++;
        }
        CHECK(selected && ((force == 1) || declined) && (selector != 1 || early));
      }
  for (unsigned selector = 0; selector <= 3; selector += 3) {
    gh_game_mt actual, expected;
    uint32_t pc = 0;
    unsigned mode = 99;
    actor[0x17bc] = (uint8_t)selector;
    gh_game_mt_seed_0030f2b0(&actual, 7);
    expected = actual;
    CHECK(gh_enemy_hit_roll_0020cac8(NULL, 0, actor, 0x17, 2, 1, 0, 0, &actual, &mode, &pc) && !mode &&
          !memcmp(&actual, &expected, sizeof(actual)));
  }
  for (unsigned rank = 0; rank <= 6; rank += 6) {
    gh_game_mt actual, expected;
    uint32_t draw, pc = 0;
    unsigned mode = 99;
    actor[0x17bc] = 2;
    gh_game_mt_seed_0030f2b0(&actual, 7);
    expected = actual;
    CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
    CHECK(gh_enemy_hit_roll_0020cac8(NULL, 0, actor, 0x18, rank, 0, 0, 0, &actual, &mode, &pc) &&
          mode == (!(draw & 7u) ? 0x46u : 0u) && !memcmp(&actual, &expected, sizeof(actual)));
  }
  for (unsigned gate = 0; gate < 3; gate++) {
    gh_game_mt actual, expected;
    uint32_t pc = 0;
    unsigned mode = 99;
    actor[0x17bc] = 2;
    gh_game_mt_seed_0030f2b0(&actual, 7);
    expected = actual;
    CHECK(gh_enemy_hit_roll_0020cac8(elf, bytes, actor, gate == 2 ? 7 : 0x1b, 2, 1, gate == 0, gate == 1,
                                     &actual, &mode, &pc) &&
          !mode && !memcmp(&actual, &expected, sizeof(actual)));
  }
  {
    gh_game_mt actual, expected;
    uint32_t draw, pc = 0;
    unsigned mode = 99;
    actor[0x17bc] = 2;
    gh_game_mt_seed_0030f2b0(&actual, 7);
    expected = actual;
    CHECK(!gh_enemy_hit_roll_0020cac8(NULL, 0, actor, 0x17, 1, 0, 0, 0, &actual, &mode, &pc) &&
          pc == 0x20cc34 && !mode && !memcmp(&actual, &expected, sizeof(actual)));
    actor[0x17bc] = 1;
    do {
      gh_game_mt_seed_0030f2b0(&actual, ++mode);
      expected = actual;
      CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
    } while (draw & 1u);
    CHECK(!gh_enemy_hit_roll_0020cac8(NULL, 0, actor, 0x17, 1, 0, 0, 0, &actual, &mode, &pc) &&
          pc == 0x20cc34 && !memcmp(&actual, &expected, sizeof(actual)));
  }
  return 0;
}

static int check_devil_direct_pressure(const gh_enemy_actor_bindings *b,const gh_enemy_ems_live *live,
    gh_game_title_player *player,const gh_hitarea_frame_bindings *lb,gh_hitarea_frame *ledger)
{
    CHECK(live->devil&&live->devil_entry&&live->devil_hitareas&&!live->enemy202);
    CHECK(!check_hit_roll_0020cac8(live->devil_entry->b.boot_elf,live->devil_entry->b.boot_elf_bytes));
    gh_enemy_entry *entry=live->devil_entry;gh_game_init_state *init=entry->b.init;
    gh_hitarea_object *body=&live->devil_hitareas->units[0];
    uint8_t *p=entry->object.view.bytes,*pl=player->view.bytes;
    uint8_t saved[0x1944],saved_player[GH_TITLE_PLAYER_BYTES],saved_heat[sizeof(init->heat)],saved_body[0x70];
    memcpy(saved,p,sizeof(saved));memcpy(saved_player,pl,sizeof(saved_player));
    memcpy(saved_heat,init->heat,sizeof(saved_heat));CHECK(body->size<=sizeof(saved_body));
    memcpy(saved_body,body->bytes,body->size);const gh_game_mt random=init->random;
    const uint8_t *record,*center;gh_collision_pair_shape shape;uint32_t pc;
    CHECK(!gh_hitarea_node_at(body,0,&record,&shape)&&!gh_collision_pair_shape_position(&shape,&center));
    memcpy(player->view.alias_f0,entry->object.view.alias_f0,12);
    float matrix[16];memcpy(matrix,b->shapes.math->identity,64);memcpy(matrix+12,center,12);
    gh_hitarea_object give={0};int present,index;const uint32_t zero[3]={0};
    CHECK(!gh_hitarea_object_create_001fe0e8(init,&player->view,0,&give,&present,&pc)&&present&&
        !gh_hitarea_object_set_excluded_actor(&give,&player->view));
    CHECK(!gh_hitarea_add_sphere_001fdaf0(&give,&b->shapes,(const uint8_t *)matrix,zero,
        0x3f000000,&index,&pc)&&index>=0);
    memcpy(give.bytes+0x40,&(uint32_t){0},4);memcpy(give.bytes+0x44,&(uint32_t){0x0012000a},4);
    memcpy(give.bytes+0x4c,&(uint32_t){12},4);memset(p+0x54c,0,4);
    memcpy(p+0x250,&(uint32_t){word(p+0x250)&~0x8000u},4);
    memcpy(pl+0x250,&(uint32_t){word(pl+0x250)&~0x8000u},4);
    CHECK(!gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
        !gh_hitarea_frame_resume_bound_001fdfd8(init,entry->b.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
    const gh_title_player_view *source=NULL;
    (void)gh_hitarea_object_last_hit_actor(body,&source);
    fprintf(stderr,"Devil direct ledger player%d source%p give%u power%u bank%u program%u flags%x node%x bodymode%u playerflags%x enemyflags%x\n",
        source==&player->view,(const void *)source,body->bytes[0x46],word(body->bytes+0x4c),
        word(body->bytes+0x40),word(body->bytes+0x44)&0xffffu,word(body->bytes+0x60),
        word(shape.record),word(body->bytes+0x50),word(pl+0x250),word(p+0x250));
    CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view&&
        body->bytes[0x46]==0x12&&word(body->bytes+0x4c)==12&&word(body->bytes+0x40)==0&&
        (word(body->bytes+0x44)&0xffffu)==10&&(word(body->bytes+0x60)&3u)==3);
    uint8_t published[0x70];memcpy(published,body->bytes,body->size);
    static const uint32_t points[]={0,195,180,195,0,0};
    static const uint32_t timers[]={0,0,0,5,UINT32_MAX,0};
    static const uint32_t expected_points[]={20,0,200,195,20,0};
    static const uint32_t expected_timers[]={0,300,0,5,UINT32_MAX,0};
    for(unsigned mode=0;mode<6;++mode){
        memcpy(p,saved,sizeof(saved));memcpy(pl,saved_player,sizeof(saved_player));
        memcpy(body->bytes,published,body->size);memset(init->heat,0,sizeof(init->heat));
        memcpy(init->heat,&(uint32_t){0x42c80000},4);memset(pl+0x5fc,0,4);
        memcpy(p+0x548,&(uint32_t){0x01320132},4);memcpy(p+0x2f4,&(uint32_t){0x00014b00},4);
        memset(p+0x54c,0,4);memset(p+0x770,0,4);memset(p+0x1734,0,4);memset(p+0x1740,0,4);
        memset(p+0x3ac,0,2);memset(p+0x17ca,0,2);
        memcpy(p+0x16d0,&(uint32_t){0x04200102},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
        memcpy(p+0x17b8,&(uint32_t){0x01000301},4);memcpy(p+0x17bc,&(uint32_t){0x00000100},4);
        memcpy(p+0x16e8,points+mode,4);memcpy(p+0x16ec,timers+mode,4);
        memcpy(p+0x17cc,&(uint32_t){0x3f800000},4);memcpy(p+0x760,&(uint32_t){0x40400000},4);
        memcpy(p+0x5a8,&(uint32_t){0x3f800000},4);
        gh_game_mt_seed_0030f2b0(&init->random,4);const gh_game_mt initial=init->random;
        gh_enemy202_hit_call hit={0};const unsigned rank=mode==5?2:3;
        CHECK(gh_enemy_devil_hit_0020a178(&hit,entry,live->devil_hitareas,b->actors,&player->view,rank,&pc)==
            GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x20cac8&&hit.phase==16&&
            death_half(p+0x54a)==294&&word(p+0x16e8)==expected_points[mode]&&
            word(p+0x16ec)==expected_timers[mode]&&!memcmp(&initial,&init->random,sizeof(initial)));
        uint8_t paused[0x1944],heat_once[sizeof(init->heat)];memcpy(paused,p,sizeof(paused));
        memcpy(heat_once,init->heat,sizeof(heat_once));
        CHECK(gh_enemy_devil_hit_0020a178(&hit,entry,live->devil_hitareas,b->actors,&player->view,rank,&pc)==
            GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x20cac8&&!memcmp(paused,p,sizeof(paused))&&
            !memcmp(heat_once,init->heat,sizeof(heat_once))&&!memcmp(&initial,&init->random,sizeof(initial)));
        memset(p+0x17cc,0,4);gh_game_mt expected=initial;uint32_t draw;
        CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
        const gh_actor_motion_status resumed=gh_enemy_devil_hit_0020a178(&hit,entry,live->devil_hitareas,b->actors,&player->view,rank,&pc);
        fprintf(stderr,"Devil pressure mode%u resumed%u pc%08x phase%u state%08x rng%u/%u expected%u/%u pressure%u timer%u\n",
            mode,resumed,pc,hit.phase,word(p+0x2f4),init->random.index,init->random.words[0],expected.index,expected.words[0],
            word(p+0x16e8),word(p+0x16ec));
        CHECK(!resumed&&
            !pc&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==0x0101&&death_half(p+0x54a)==294&&
            word(p+0x16e8)==expected_points[mode]&&word(p+0x16ec)==expected_timers[mode]&&
            !memcmp(&expected,&init->random,sizeof(expected)));
        CHECK(!gh_enemy_devil_hit_0020a178(&hit,entry,live->devil_hitareas,b->actors,&player->view,rank,&pc)&&
            !memcmp(&expected,&init->random,sizeof(expected))&&death_half(p+0x54a)==294&&
            word(p+0x16e8)==expected_points[mode]);
    }
    CHECK(!gh_hitarea_shapes_abort_object(&give,&pc)&&!gh_hitarea_object_release_empty_001fe278(&give,&pc));
    memcpy(p,saved,sizeof(saved));memcpy(pl,saved_player,sizeof(saved_player));
    memcpy(body->bytes,saved_body,body->size);memcpy(init->heat,saved_heat,sizeof(saved_heat));init->random=random;
    puts("PASS real Devil playerTake12 ledger: pressure20, signed timers, threshold200/201 no voice/MT, paused counter retry and preserved single counter draw");
    return 0;
}

/* Same canonical Devil, real PL00 Give[4] producer and pair/LOS ledger as
 * the observed active Heat wave; no synthetic source pointer or Take publish. */
static gh_actor_motion_status fixture_heat_wave_take(gh_enemy202_hit_call *call,gh_enemy_entry *entry,
    gh_enemy_hitareas *areas,gh_enemy_actor *normal,const gh_title_player_view *player,unsigned rank,uint32_t *pc)
{
    return normal?gh_enemy202_hit_0020a178(call,normal,player,rank,pc):
        gh_enemy_devil_hit_0020a178(call,entry,areas,NULL,player,rank,pc);
}
/* The same 114120 Give/Take collision as the other activation receivers,
 * interrupting the two far attacks of the ordinary registered EM00. */
static gh_actor_motion_status heat_swing_sound(void *context,const gh_motion_sound_request *request,
    uint32_t *handle,uint32_t *frontier)
{
    scenery_sound_check *proof=context;
    if(!request->bank&&request->program==0x83&&request->actor->bytes==proof->actor->bytes&&
       request->model&&!request->part&&!request->other_actor&&!request->argument7&&!request->argument8){
        ++proof->sequence_count;*handle=1;*frontier=0;return GH_ACTOR_MOTION_OK;
    }
    return scenery_sound(context,request,handle,frontier);
}

static int check_em00_heat_recovery(gh_enemy_actor *enemy,gh_game_title_player *player)
{
    gh_actor_motion *m=&enemy->motion.motion;const gh_actor_motion saved_motion=*m;
    gh_actor_model *model=&enemy->entry.initialize.model.model;
    gh_game_init_state *init=enemy->entry.b.init;
    uint8_t *e=enemy->entry.object.view.bytes,*pl=player->view.bytes,*hit=enemy->hitareas.units[0].bytes;
    uint8_t *parts=malloc(model->part_count*0x220);CHECK(parts);
    for(unsigned j=0;j<model->part_count;++j)memcpy(parts+j*0x220,model->parts[j].bytes,0x220);
    uint8_t saved[0x1944];memcpy(saved,e,sizeof(saved));
    const uint32_t manager=word(init->enemies+0x514);memset(init->enemies+0x514,0,4);
    memset(pl+0x5fc,0,4);memcpy(pl+0x5e8,&(uint32_t){114},4);
    static const struct {unsigned row,sample,flags,steps,accept;} edges[]={
        {0x18c,20,0,1,1},{0x18c,27,0,1,1},{0x19c,23,0,0,1},{0x19c,30,0,0,1},
        {0x18c,12,0x800,0,1},{0x18c,13,0x900,0,0},{0x18c,18,0x900,0,0},
        {0x18c,19,0x800,0,1},{0x18c,32,0,0,0},{0x19c,37,0,0,0},
        {0x19c,8,0x800,0,1},{0x19c,15,0x800,1,1},{0x19c,16,0x802,0,0},
        {0x144,10,0x840,0,1},{0x144,17,0x840,0,1},{0x144,18,0x940,0,0},
        {0x144,23,0x141,0,0},{0x144,24,0x40,0,1},{0x144,31,0x40,0,1},{0x144,33,0x50,0,1}
    };
    for(unsigned test=0;test<12+sizeof(edges)/sizeof(edges[0]);++test){
        memcpy(e,saved,sizeof(saved));*m=saved_motion;
        for(unsigned j=0;j<model->part_count;++j)memcpy(model->parts[j].bytes,parts+j*0x220,0x220);
        const unsigned offset=test>=12?edges[test-12].row:test==1?0x19c:0x18c;
        const int second=offset==0x19c;
        const unsigned rank=offset==0x144?1:test==11?3:2;
        const uint8_t *row=enemy->entry.resource.bytes+offset;
        if(offset==0x144)CHECK(word(row)==0x198c00&&word(row+4)==0x19a380);
        else CHECK(word(row)==(second?0x1a8280:0x1a6dc0)&&word(row+4)==(second?0x1a9680:0x1a8100));
        memcpy(e+0x2f4,&(uint32_t){0x1500},4);e[0x17c3]=0;
        gh_actor_motion_call bind={0};uint32_t pc=0,draw;
        CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(row),word(row+4),0,10,0,1)&&
              !gh_actor_motion_call_step_002a8578(&bind));
        e[0x2f6]=1; /* 21F7D0, after binding and before the first sample. */
        float sample=test>=12?edges[test-12].sample:second?31:28;
        scenery_sound_check cue={.actor=&model->root};
        m->b.sound=heat_swing_sound;m->b.sound_context=&cue;
        memcpy(e+0x430,&sample,4);
        CHECK(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc));
        CHECK(death_half(e+0x3ac)==(test>=12?edges[test-12].flags:0x10)&&
              cue.sequence_count==(test>=12?edges[test-12].steps:0));
        sample+=1;memcpy(e+0x430,&sample,4);
        memcpy(e+0x548,&(uint32_t){(74u<<16)|74},4);memset(e+0x54c,0,4);memset(e+0x770,0,4);
        memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);memset(e+0x5b4,0,8);
        memset(e+0x17ca,0,2);memset(e+0x16e8,0,8);memset(e+0x17a4,0,8);memset(e+0x17b9,1,5);
        memcpy(e+0x16d0,&(uint32_t){0x04200002},4);memcpy(e+0x16d4,&(uint32_t){0x08000400},4);
        init->heat[0x10]=1;pl[0x1684]=1;
        memcpy(hit+0x4c,&(uint32_t){5},4);memcpy(hit+0x44,&(uint16_t){10},2);
        if(test==2)m->original_call.release_previous=0;
        if(test==3)m->original_call.candidate_offset+=4;
        if(test==4)memcpy(hit+0x4c,&(uint32_t){10},4);
        if(test==5)memcpy(hit+0x44,&(uint16_t){11},2);
        if(test==6)init->heat[0x10]=0;
        if(test==7)pl[0x1684]=0;
        if(test==8)memcpy(e+0x54a,&(uint16_t){5},2);
        if(test==9)e[0x17bc]=0;
        if(test==10)memset(e+0x3ac,0,2);
        gh_game_mt_seed_0030f2b0(&init->random,123);gh_game_mt expected=init->random;
        uint8_t before[0x1944],heat[sizeof(init->heat)];memcpy(before,e,sizeof(before));memcpy(heat,init->heat,sizeof(heat));
        gh_enemy202_hit_call call={0};
        const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,rank,&pc);
        CHECK(!memcmp(init->heat,heat,sizeof(heat)));
        if(test>=12?!edges[test-12].accept:(test>=2&&test!=11)){
            CHECK(status&&pc==0x20a178&&!call.phase&&!memcmp(e,before,sizeof(before))&&!memcmp(&expected,&init->random,sizeof(expected)));
            continue;
        }
        CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!status&&!pc&&call.phase==5&&call.reacted&&call.effect==0x2a&&
              death_half(e+0x54a)==69&&word(e+0x17ac)==74&&word(e+0x17b4)==5&&word(e+0x2f4)==0x101&&
              word(e+0x16e8)==(test==11?5u:0u)&&!memcmp(&expected,&init->random,sizeof(expected)));
        CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,rank,&pc)&&
              death_half(e+0x54a)==69&&!memcmp(&expected,&init->random,sizeof(expected)));
        CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&
              word(e+0x5b4)==(15u<<(draw&1))&&!memcmp(&expected,&init->random,sizeof(expected)));
        call.phase=9;
        for(unsigned i=0;i<3;++i)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
        CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player->view,&pc)&&call.phase==10&&
              !call.impact.bank&&call.impact.index==0x40&&!memcmp(&expected,&init->random,sizeof(expected)));
        if(test>=12&&edges[test-12].sample==(second?30u:27u)&&offset!=0x144){
            /* 21ACD4/21AD2C end on SEQ10. The next Take can precede
             * the first idle bind, with the completed far attack intact. */
            const uint8_t *row_end=enemy->entry.resource.bytes+offset;
            CHECK(word(row_end)==m->motion.offset&&m->motion.frames==(second?34:31));
            memcpy(pl+0x2f4,&(uint32_t){0x10b00},4);memcpy(pl+0x5e8,&(uint32_t){29},4);
            memcpy(pl+0x15f4,&(uint32_t){0x510},4);
            memcpy(hit+0x4c,&(uint32_t){12},4);memcpy(hit+0x46,&(uint16_t){0x12},2);
            memset(e+0x2f4,0,4);e[0x436]=1;memset(e+0x54c,0,4);
            memcpy(e+0x54a,&(uint16_t){69},2);memcpy(e+0x17ac,&(uint32_t){74},4);
            memcpy(e+0x17b4,&(uint32_t){5},4);
            memcpy(e+0x16d0,&(uint32_t){0x04200002},4);memcpy(e+0x16d4,&(uint32_t){0x08000400},4);
            memset(e+0x5b4,0,8);memset(e+0x17ca,0,2);memset(e+0x17cc,0,4);
            sample=(float)(m->motion.frames-1);memcpy(e+0x430,&sample,4);
            CHECK(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
                  death_half(e+0x3ac)==0x10);
            uint8_t finished[0x1944];memcpy(finished,e,sizeof(finished));
            const gh_actor_motion terminal=*m;
            for(unsigned bad=0;bad<6;++bad){
                *m=terminal;memcpy(e,finished,sizeof(finished));call=(gh_enemy202_hit_call){0};
                if(bad==0)e[0x436]=0;
                if(bad==1)memcpy(e+0x430,&(float){sample-1},4);
                if(bad==2)memset(e+0x3ac,0,2);
                if(bad==3)m->original_call.candidate_offset+=4;
                if(bad==4)memcpy(e+0x54a,&(uint16_t){24},2);
                memcpy(before,e,sizeof(before));pc=0;expected=init->random;
                gh_actor_motion_status result=gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc);
                if(bad<5){
                    CHECK(result&&pc==0x20a178&&!call.phase&&!memcmp(before,e,sizeof(before))&&
                        !memcmp(&expected,&init->random,sizeof(expected)));
                }else{
                    CHECK(!result&&!pc&&call.phase==5&&call.reacted&&call.effect==0x12&&
                        death_half(e+0x54a)==45&&word(e+0x17ac)==69&&word(e+0x17b4)==12&&
                        word(e+0x2f4)==0x101);
                    expected=init->random;
                    CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc)&&
                        death_half(e+0x54a)==45&&!memcmp(&expected,&init->random,sizeof(expected)));
                }
            }
            memcpy(pl+0x2f4,&(uint32_t){0x10800},4);memcpy(pl+0x5e8,&(uint32_t){114},4);
            memcpy(pl+0x15f4,&(uint32_t){0x10},4);memcpy(hit+0x46,&(uint16_t){0x2a},2);
        }
    }
    *m=saved_motion;memcpy(init->enemies+0x514,&manager,4);
    for(unsigned j=0;j<model->part_count;++j)memcpy(model->parts[j].bytes,parts+j*0x220,0x220);
    free(parts);return 0;
}

static int check_r101_registered_take(gh_enemy_actor *,gh_game_title_player *,unsigned,unsigned,const gh_hitarea_frame_bindings *);
static const unsigned r101_attached_rows[]={0x46c,0x464,0x454,0x4b8,0x45c,0x784,0x78c};

static int check_heat_wave_receiver(const gh_enemy_actor_bindings *b,gh_enemy_entry *entry,
    gh_enemy_hitareas *hitareas,gh_enemy_actor *normal_enemy,gh_game_title_player *player,
    gh_game_player_init_tail *tail,const gh_hitarea_frame_bindings *lb,gh_hitarea_frame *ledger)
{
    const int normal=normal_enemy!=NULL;gh_game_init_state *init=entry->b.init;
    const unsigned original_hp=normal?50u:306u;
    gh_hitarea_object *body=&hitareas->units[0];uint32_t pc=0;
    uint8_t *p=entry->object.view.bytes,*pl=player->view.bytes;
    uint8_t saved[0x1944],saved_player[GH_TITLE_PLAYER_BYTES],saved_heat[sizeof(init->heat)],saved_body[0x70];
    memcpy(saved,p,sizeof(saved));memcpy(saved_player,pl,sizeof(saved_player));
    memcpy(saved_heat,init->heat,sizeof(saved_heat));CHECK(body->size<=sizeof(saved_body));
    memcpy(saved_body,body->bytes,body->size);const gh_game_mt random=init->random;
    const uint32_t original_player_vtable=player->view.original_vtable214;
    gh_collision_pair_shape give_shape[5];uint8_t give_bytes[5][0x70],shape_bytes[5][GH_COLLISION_RECORD_BYTES];
    const uint8_t *node,*center;gh_collision_pair_shape receiver;
    CHECK(!gh_hitarea_node_at(body,0,&node,&receiver)&&!gh_collision_pair_shape_position(&receiver,&center));
    for(unsigned i=0;i<5;++i){
        CHECK(tail->give_objects[i].size<=sizeof(give_bytes[i])&&
            !gh_hitarea_node_at(&tail->give_objects[i],0,&node,&give_shape[i]));
        memcpy(give_bytes[i],tail->give_objects[i].bytes,tail->give_objects[i].size);
        memcpy(shape_bytes[i],give_shape[i].record,sizeof(shape_bytes[i]));
        CHECK(!gh_hitarea_object_set_active_001fd668(&tail->give_objects[i],0,&pc));
    }
    float matrix[16];memcpy(matrix,b->shapes.math->identity,sizeof(matrix));memcpy(matrix+12,center,12);
    memcpy(pl+0x80,matrix,sizeof(matrix));memcpy(player->view.alias_f0,center,12);memset(pl+0x100,0,12);
    memcpy(pl+0x2f4,&(uint32_t){0x00010800},4);memcpy(pl+0x15f4,&(uint32_t){0x10},4);
    memcpy(pl+0x3ac,&(uint16_t){1},2);memcpy(pl+0x1610,&(uint32_t){0x3f800000},4);pl[0x1684]=1;
    for(unsigned side=0;side<2;++side){
        memcpy(pl+0x1660+4*side,&(uint32_t){0x17},4);memcpy(pl+0x1668+4*side,&(uint32_t){5},4);
        memcpy(pl+0x1670+4*side,&(uint32_t){0x2a},4);memset(pl+0x1678+4*side,0,4);
        memcpy(pl+0x1680+2*side,&(uint16_t){10},2);
    }
    memset(p+0x54c,0,4);memcpy(p+0x250,&(uint32_t){word(p+0x250)&~0x8000u},4);
    memcpy(pl+0x250,&(uint32_t){word(pl+0x250)&~0x8000u},4);
    CHECK(!gh_player_attack_hitarea_0010a438(&player->view,tail->give_objects,&pc));
    CHECK(word(tail->give_objects[4].bytes+0x44)==0x002a000a&&
        !word(tail->give_objects[4].bytes+0x40)&&word(tail->give_objects[4].bytes+0x4c)==5&&
        !word(tail->give_objects[4].bytes+0x10)&&!word(tail->give_objects[4].bytes+0x14)&&
        !word(tail->give_objects[4].bytes+0x18));
    for(unsigned i=0;i<3;++i)CHECK(word(give_shape[4].record+0x1f0+4*i)==0x40000000u);
    CHECK(!gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
        !gh_hitarea_frame_resume_bound_001fdfd8(init,entry->b.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
    const gh_title_player_view *source=NULL;
    CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view&&
        word(body->bytes+0x44)==0x002a000a&&word(body->bytes+0x4c)==5&&
        !word(body->bytes+0x40)&&(word(body->bytes+0x60)&3u)==3);
    uint8_t published[0x70],wave_player[GH_TITLE_PLAYER_BYTES];memcpy(published,body->bytes,body->size);
    memcpy(wave_player,pl,sizeof(wave_player));
    const int ordinary_heat =
        normal && entry->request.object_kind == 0x203 && entry->request.dependency_kind == 0x250;
    if (ordinary_heat) {
      CHECK(!entry->request.appearance &&
            gh_enemy_entry_model_is_registered(&entry->initialize.model.model));
      memset(init->heat, 0, sizeof(init->heat));
      init->heat[0x10] = 1;
      memcpy(p + 0x548, &(uint32_t){0x03e803e8}, 4);
      memcpy(p + 0x2f4, &(uint32_t){0x00011500}, 4);
      memset(p + 0x54c, 0, 4);
      memset(p + 0x770, 0, 4);
      memset(p + 0x1734, 0, 4);
      memset(p + 0x1740, 0, 4);
      memset(p + 0x3ac, 0, 2);
      memset(p + 0x17ca, 0, 2);
      memset(p + 0x17cc, 0, 4);
      memset(p + 0x16e8, 0, 8);
      memset(p + 0x17a4, 0, 8);
      memcpy(p + 0x16d0, &(uint32_t){0x24200002}, 4);
      memcpy(p + 0x16d4, &(uint32_t){0x08001400}, 4);
      CHECK(p[0x17b9] == 2 && p[0x17ba] == 2 && p[0x17bb] == 1 && p[0x17bc] == 2 && p[0x17bd] == 2);
      /* The same original EM03 short melee as the short Square fixture.
         * Interrupt it before its active interval. */
      gh_actor_motion *motion = &normal_enemy->motion.motion;
      gh_actor_motion_call flight = {0};
      int ended = 0;
      CHECK(!gh_actor_motion_call_open_parameters_002a8578(&flight, motion, &motion->b, 0x14f800, 0x151000,
                                                           0, 10, 0, 1) &&
            !gh_actor_motion_call_step_002a8578(&flight) && flight.complete);
      memcpy(p + 0x430, &(float){13}, 4);
      memcpy(p + 0x3a8, &(float){1}, 4);
      memcpy(p + 0x444, &(float){1}, 4);
      CHECK(!gh_actor_motion_step_00157c18(motion, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) &&
            !ended && death_half(p + 0x3ac) == 0x800 &&
            gh_actor_motion_matches_enemy_call(entry, motion, 2, 1, 0));
      p[0x2f6] = 1;
      memset(pl + 0x5fc, 0, 4);
      memcpy(pl + 0x5e8, &(uint32_t){114}, 4);
      CHECK(pl[0x1684] == 1 && word(pl + 0x15f4) == 0x10 && word(pl + 0x2f4) == 0x10800);
      gh_game_mt_seed_0030f2b0(&init->random, 4);
      const gh_game_mt mt = init->random;
      uint8_t before[0x1944];
      memcpy(before, p, sizeof(before));
      gh_enemy202_hit_call hit = {0};
      gh_title_player_view other = player->view;
      CHECK(gh_enemy202_hit_0020a178(&hit, normal_enemy, &other, 1, &pc) == GH_ACTOR_MOTION_UNSUPPORTED &&
            pc == 0x20a178 && !hit.phase && !memcmp(before, p, sizeof(before)) &&
            !memcmp(&mt, &init->random, sizeof(mt)));
      gh_title_player_view **source_slot = &init->hitarea_native->last_hit_actors[body->index];
      gh_title_player_view *saved_source = *source_slot;
      *source_slot = NULL;
      CHECK(gh_enemy202_hit_0020a178(&hit, normal_enemy, &player->view, 1, &pc) ==
                GH_ACTOR_MOTION_UNSUPPORTED &&
            pc == 0x20a178 && !hit.phase && !memcmp(before, p, sizeof(before)) &&
            !memcmp(&mt, &init->random, sizeof(mt)));
      *source_slot = saved_source;
      /* 20B394 tests the brace before consulting live Heat. Exercise the
       * same issued clip and registered Take through both branches. */
      uint8_t issued[sizeof(before)];
      memcpy(issued, before, sizeof(issued));
      for (unsigned braced = 0; braced < 2; ++braced) {
        memcpy(p, issued, sizeof(issued));
        memcpy(p + 0x16d0, &(uint32_t){word(issued + 0x16d0) | (braced << 23)}, 4);
        hit = (gh_enemy202_hit_call){0};
        if (braced) {
          init->heat[0x10] = 0;
          memcpy(pl + 0x2f4, &(uint32_t){0x10900}, 4);
          memcpy(before, p, sizeof(before));
          CHECK(gh_enemy202_hit_0020a178(&hit, normal_enemy, &player->view, 1, &pc) ==
                    GH_ACTOR_MOTION_UNSUPPORTED &&
                pc == 0x20a178 && !hit.phase && !memcmp(before, p, sizeof(before)) &&
                !memcmp(&mt, &init->random, sizeof(mt)));
          init->heat[0x10] = 1;
          memcpy(pl + 0x2f4, &(uint32_t){0x10800}, 4);
        }
        CHECK(!gh_enemy202_hit_0020a178(&hit, normal_enemy, &player->view, 1, &pc) && !pc &&
              hit.phase == 5 && hit.reacted);
        CHECK(death_half(p + 0x54a) == 995 && word(p + 0x2f4) == 0x0101 && word(p + 0x17ac) == 1000 &&
              word(p + 0x17a4) == 5 && word(p + 0x17a8) == 5 && word(p + 0x17b4) == 5 &&
              word(p + 0x17c4) == 1 && death_half(p + 0x17c8) == 0x2a && word(p + 0x54c) == 0x40400000 &&
              !memcmp(&mt, &init->random, sizeof(mt)));
        memcpy(before, p, sizeof(before));
        CHECK(!gh_enemy202_hit_0020a178(&hit, normal_enemy, &player->view, 1, &pc) &&
              !memcmp(before, p, sizeof(before)) && !memcmp(&mt, &init->random, sizeof(mt)));
      }
      goto heat_restore;
    }
    const int md1=normal&&entry->request.dependency_kind==0x203;
    const int far_attack=normal&&(md1||entry->b.work->room==0x101);
    if(md1){
        for(unsigned i=0;i<sizeof(r101_attached_rows)/sizeof(r101_attached_rows[0]);++i){
            memcpy(p,saved,sizeof(saved));memcpy(pl,wave_player,sizeof(wave_player));
            memcpy(body->bytes,published,body->size);
            CHECK(!check_r101_registered_take(normal_enemy,player,r101_attached_rows[i],2,lb));
        }
    }else if(far_attack)CHECK(!check_em00_heat_recovery(normal_enemy,player));
    for(unsigned mode=0;!far_attack&&mode<(normal?22u:33u);++mode){
        memcpy(p,saved,sizeof(saved));memcpy(pl,wave_player,sizeof(wave_player));
        memcpy(body->bytes,published,body->size);memset(init->heat,0,sizeof(init->heat));
        memcpy(init->heat,&(uint32_t){0x42f00000},4);memcpy(init->heat+4,&(uint32_t){0x42ef3333},4);
        memcpy(init->heat+12,&(uint32_t){0x42f00000},4);init->heat[0x10]=1;
        memcpy(p+0x548,&(uint32_t){normal?0x0032004au:0x01320132u},4);
        memcpy(p+0x2f4,&(uint32_t){normal?0x00011500u:0x00051200u},4);
        memset(p+0x54c,0,4);memset(p+0x770,0,4);memset(p+0x1734,0,4);memset(p+0x1740,0,4);
        memset(p+0x3ac,0,2);memset(p+0x17ca,0,2);memset(p+0x16e8,0,8);memset(p+0x17a4,0,8);
        memcpy(p+0x16d0,&(uint32_t){0x0c200102},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
        memcpy(p+0x17b8,&(uint32_t){0x01000301},4);memcpy(p+0x17bc,&(uint32_t){0x00000100},4);
        memset(pl+0x5fc,0,4);player->view.original_vtable214=original_player_vtable;
        unsigned rank=normal?5u:2u;
        memset(p+0x17cc,0,4);memset(p+0x5b4,0,8);
        if(mode==1)memcpy(pl+0x5fc,&(uint32_t){600},4);
        if(mode==2)p[0x17bc]=1;
        if(mode==3)p[0x17bc]=2;
        if(mode==4){p[0x17ba]=3;p[0x17bb]=0;memcpy(p+0x17cc,&(uint32_t){0x3f800000},4);}
        if(mode==5)memcpy(p+0x2f4,&(uint32_t){normal?0x00051200u:0x00011500u},4);
        if(mode==6)pl[0x2f6]=0;
        if(mode==7)init->heat[0x10]=0;
        if(mode==8)memcpy(pl+0x15f4,&(uint32_t){0x20},4);
        if(mode==9)pl[0x1684]=0;
        if(mode==10)memcpy(body->bytes+0x4c,&(uint32_t){6},4);
        if(mode==11)memcpy(body->bytes+0x40,&(uint32_t){1},4);
        if(mode==12)memcpy(body->bytes+0x44,&(uint16_t){11},2);
        if(mode==13)memcpy(body->bytes+0x60,&(uint32_t){1},4);
        if(mode==14)p[0x1650]=1;
        if(mode==15)memcpy(p+0x16c4,&(uint32_t){6},4);
        if(mode==16)memcpy(pl+0x214,&(uint32_t){0x41d218},4);
        if(mode==17)player->view.original_vtable214=0x41d218;
        if(mode==18)rank=normal?2u:3u;
        if(mode==19)memcpy(p+0x564,&(uint32_t){0x21f},4);
        if(mode==20)memcpy(body->bytes+0x46,&(uint16_t){0x2b},2);
        if(mode==21)memcpy(pl+0x2fe,&(uint16_t){0x101},2);
        if(mode>=25){
            CHECK(lb->boot_elf_size>0x431828-0xff000&&word(lb->boot_elf+0x431824-0xff000)==0x20c8d8);
            rank=1;
            memcpy(p+0x2f4,&(uint32_t){mode==27?0x31600u:0x11500u},4);
            memcpy(p+0x16d0,&(uint32_t){0x04200102},4);
            memcpy(p+0x16d4,&(uint32_t){mode==26?0x08100000u:0x00100400u},4);
            memcpy(p+0x3ac,&(uint16_t){mode==26?0:0x40},2);
            if(mode==27)p[0x17bc]=1;
            if(mode==28)p[0x3ac]|=4;
            if(mode==29)p[0x6ec]=1;
            if(mode==30)p[0x17bc]=3;
            if(mode==31)p[0x16d2]|=4;
            if(mode==32)p[0x2f4]=1;
        }else if(mode>=22){
            memcpy(p+0x2f4,&(uint32_t){0x31600u+(mode-22)*0x20000u},4);
            memcpy(p+0x16d0,&(uint32_t){0x04200102},4);
            memcpy(p+0x16d4,&(uint32_t){0x08100000},4);
        }
        gh_game_mt_seed_0030f2b0(&init->random,4);gh_game_mt expected=init->random;uint32_t draw;
        if(mode==2||mode==27)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
        uint8_t before[0x1944],heat_before[sizeof(init->heat)];memcpy(before,p,sizeof(before));
        memcpy(heat_before,init->heat,sizeof(heat_before));gh_enemy202_hit_call hit={0};
        const gh_actor_motion_status status=fixture_heat_wave_take(&hit,entry,hitareas,normal_enemy,&player->view,rank,&pc); /* 2A must not need the ordinary wall probe. */
        if((mode>=5&&mode<22)||mode>=28){
            if(status!=GH_ACTOR_MOTION_UNSUPPORTED||pc!=0x20a178||hit.phase)
                fprintf(stderr,"Heat negative mode%u status%d pc%08X phase%u\n",mode,status,pc,hit.phase);
            CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x20a178&&!hit.phase&&
                !memcmp(before,p,sizeof(before))&&!memcmp(heat_before,init->heat,sizeof(heat_before))&&
                !memcmp(&expected,&init->random,sizeof(expected)));continue;
        }
        if(status)fprintf(stderr,"Devil Heat2A mode%u status%u pc%08x phase%u hp%u state%08x\n",
            mode,status,pc,hit.phase,death_half(p+0x54a),word(p+0x2f4));
        CHECK(!status&&!pc&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==0x0101&&
            death_half(p+0x54a)==original_hp-(mode==1?8u:5u)&&word(p+0x17ac)==original_hp&&
            word(p+0x17b4)==5&&word(p+0x17a4)==5&&word(p+0x17a8)==5&&
            word(p+0x16e8)==(normal?5u:0u)&&!word(p+0x16ec)&&word(p+0x54c)==0x40400000&&
            !memcmp(heat_before,init->heat,sizeof(heat_before))&&!memcmp(&expected,&init->random,sizeof(expected)));
        uint8_t completed[0x1944];memcpy(completed,p,sizeof(completed));
        CHECK(!fixture_heat_wave_take(&hit,entry,hitareas,normal_enemy,&player->view,rank,&pc)&&
            !memcmp(completed,p,sizeof(completed))&&!memcmp(&expected,&init->random,sizeof(expected)));
        const gh_enemy202_hit_call take_complete=hit;
        hit=(gh_enemy202_hit_call){0};
        CHECK(!fixture_heat_wave_take(&hit,entry,hitareas,normal_enemy,&player->view,rank,&pc)&&
            !hit.phase&&!hit.reacted&&!memcmp(completed,p,sizeof(completed))&&
            !memcmp(&expected,&init->random,sizeof(expected)));
        const size_t threshold_offset=0x3bf160-0xff000;
        CHECK(threshold_offset+20<=lb->boot_elf_size);
        const uint8_t *thresholds=lb->boot_elf+threshold_offset;
        const uint32_t manager=word(init->enemies+0x514);
        uint8_t saved_score[GH_CORE_SAVE_BYTES];CHECK(b->entry.save.size<=sizeof(saved_score));
        memcpy(saved_score,b->entry.save.bytes,b->entry.save.size);
        for(unsigned managed=0;managed<2;++managed){
            memcpy(p,completed,sizeof(completed));init->random=expected;hit=take_complete;
            memcpy(b->entry.save.bytes,saved_score,b->entry.save.size);b->entry.save.bytes[0xae]=0;
            memcpy(init->enemies+0x514,&(uint32_t){managed?2u:0u},4);
            gh_game_mt post=expected;uint32_t base_draw;
            CHECK(!gh_game_mt_next_0030f348(&post,&base_draw));
            for(unsigned j=0;j<3;++j)CHECK(!gh_game_mt_next_0030f348(&post,&draw));
            if(normal){
                CHECK(!gh_enemy202_hit_rank_points_001fa280(normal_enemy,thresholds,16,&pc));
                CHECK(!gh_enemy202_hit_stun_0028ed28(normal_enemy,&pc));hit.phase=9;
                CHECK(!gh_enemy202_impact_00271810(&hit,normal_enemy,&player->view,&pc));
            }else CHECK(!gh_enemy_devil_take_post_00208be0(&hit,entry,hitareas,&player->view,thresholds,&pc));
            CHECK(!pc&&hit.phase==10&&hit.impact.bank==0&&hit.impact.index==(managed?0xcu:0x40u)&&
                hit.impact.mode==-1&&hit.impact.scale==1.0f&&hit.impact.position[3]==1.0f&&
                word(p+0x5b4)==(mode==4?0u:(normal?15u:8u)<<(base_draw&1u))&&
                !memcmp(&post,&init->random,sizeof(post)));
            const gh_enemy202_impact_request packet=hit.impact;
            if(normal)CHECK(!gh_enemy202_impact_00271810(&hit,normal_enemy,&player->view,&pc));
            else CHECK(!gh_enemy_devil_take_post_00208be0(&hit,entry,hitareas,&player->view,thresholds,&pc));
            CHECK(!memcmp(&post,&init->random,sizeof(post))&&!memcmp(&packet,&hit.impact,sizeof(packet)));
        }
        memcpy(init->enemies+0x514,&manager,4);memcpy(b->entry.save.bytes,saved_score,b->entry.save.size);
    }
heat_restore:
    for(unsigned i=0;i<5;++i){
        memcpy(tail->give_objects[i].bytes,give_bytes[i],tail->give_objects[i].size);
        memcpy(give_shape[i].record,shape_bytes[i],sizeof(shape_bytes[i]));
    }
    memcpy(p,saved,sizeof(saved));memcpy(pl,saved_player,sizeof(saved_player));
    memcpy(body->bytes,saved_body,body->size);memcpy(init->heat,saved_heat,sizeof(saved_heat));init->random=random;
    player->view.original_vtable214=original_player_vtable;
    if(ordinary_heat){puts("PASS registered ordinary Heat Give2A: one debit, no MT and invalid owner rejected");return 0;}
    if(md1)puts("PASS real PL00 Heatbox Give2A/5 -> attached OM361 MD1 movement and short hurt");
    else if(far_attack)puts("PASS real PL00 Heatbox Give2A/5 -> EM00 18C/19C: rank2, damage5, 0101, stun, CORE40, retry and10 rejects");
    else printf("PASS real PL00 Heatbox Give2A/5 -> %s: damage5/boost8, pressure, counter MT, score16/base%u draw plus3 impact MT, CORE40/C, retry and %u rejects\n",normal?"canonicalRoomSave31":"canonicalDevil",normal?15u:8u,normal?17u:22u);
    return 0;
}

static int check_devil_heat_wave(const gh_enemy_actor_bindings *b,const gh_enemy_ems_live *live,
    gh_game_title_player *player,gh_game_player_init_tail *tail,
    const gh_hitarea_frame_bindings *lb,gh_hitarea_frame *ledger)
{
    CHECK(live->devil&&live->devil_entry&&live->devil_hitareas&&!live->enemy202);
    return check_heat_wave_receiver(b,live->devil_entry,live->devil_hitareas,NULL,player,tail,lb,ledger);
}
static int check_west31_heat_wave(const gh_room_state *room,const gh_enemy_actor_bindings *b,
    gh_game_title_player *player,gh_game_player_init_tail *tail,const uint8_t *elf,size_t elf_size)
{
    gh_hitarea_frame ledger={0};const uint32_t pause[2]={0};
    const gh_hitarea_frame_bindings lb={.tables=b->actors,.boot_elf=elf,.boot_elf_size=elf_size,
        .current_player=&player->view,.player_pause_words=pause};
    const size_t bytes=12+(size_t)room->active[8]*24;uint8_t *page=malloc(bytes);CHECK(page);
    memcpy(page,room->active,bytes);gh_room_state source=*room;source.active=page;source.size=bytes;
    unsigned row=0;while(row<page[8]&&page[12+24*row+0x13]!=31)++row;CHECK(row<page[8]);
    page[12+24*row+11]&=0x7f;
    gh_enemy_request request;int spawn;int16_t hp;uint32_t pc=0;
    CHECK(!gh_enemy_request_from_room_00294ca0(&source,row,b->numeric_policy,&request,&spawn,&hp,&pc)&&spawn&&
        request.object_kind==0x202&&request.dependency_kind==0x200&&request.entry_number==31&&!request.appearance);
    gh_game_init_state *init=b->entry.init;const gh_game_mt random=init->random;
    const uint32_t count=word(init->enemies+0x508);
    /* The real global ledger updates other registered actor timers too.
     * Roll back only this isolated fixture's surrounding actor state. */
    gh_game_title_player *peers[64];size_t peer_sizes[64];uint8_t *peer_bytes=malloc(64u*0x1944u);CHECK(peer_bytes);
    for(unsigned i=0;i<64;++i){
        peers[i]=init->enemy_actors[i];peer_sizes[i]=peers[i]&&peers[i]->view.bytes?
            (peers[i]->view.size<0x1944?peers[i]->view.size:0x1944):0;
        if(peer_sizes[i])memcpy(peer_bytes+0x1944u*i,peers[i]->view.bytes,peer_sizes[i]);
    }
    gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));CHECK(enemy);
    gh_game_title_player *actor=NULL;
    const gh_actor_motion_status created=gh_enemy_actor_enter_002905d0(enemy,b,&request,0,0,&actor);
    if(created)fprintf(stderr,"Heat2A RoomSave31 factory status%u frontier%08X stage%u\n",created,enemy->frontier,enemy->stage);
    CHECK(!created&&actor==&enemy->entry.object&&enemy->stage==13);
    CHECK(!check_heat_wave_receiver(b,&enemy->entry,&enemy->hitareas,enemy,player,tail,&lb,&ledger));
    CHECK(!gh_enemy_actor_shutdown_native(enemy)&&word(init->enemies+0x508)==count);
    for(unsigned i=0;i<64;++i)if(peer_sizes[i]){
        CHECK(init->enemy_actors[i]==peers[i]);memcpy(peers[i]->view.bytes,peer_bytes+0x1944u*i,peer_sizes[i]);
    }
    free(peer_bytes);free(enemy);free(page);init->random=random;return 0;
}

typedef struct {
    gh_game_title_player *player;const gh_object_view *resource;
    unsigned begins,cameras,sounds,deaths;int dead;
} devil_selector_d_fixture;
static unsigned death_half(const uint8_t *p);
static gh_player_init_status devil_selector_d_begin(void *context,const gh_player_motion_request *r,uint32_t *pc)
{
    devil_selector_d_fixture *f=context;
    if(r->player!=f->player||r->resource!=f->resource->bytes||r->resource_bytes!=f->resource->size||
       r->motion_offset!=0x129dc0||r->sequence_candidate_offset!=0x12c6c0||r->start_frame_bits||
       r->blend_frames||r->flags||!r->release_previous_sequence)return GH_PLAYER_INIT_ARGUMENT;
    *pc=0x2a8578;return f->begins++?GH_PLAYER_INIT_OK:GH_PLAYER_INIT_UNSUPPORTED;
}
static gh_player_frame_status devil_selector_d_camera(void *context,const gh_actor_model *model,uint32_t *pc)
{
    devil_selector_d_fixture *f=context;(void)model;++f->cameras;*pc=0x124ec0;
    return GH_PLAYER_FRAME_UNSUPPORTED;
}
static gh_actor_motion_status devil_selector_d_sound(void *context,const gh_motion_sound_request *r,
    uint32_t *handle,uint32_t *pc)
{
    devil_selector_d_fixture *f=context;
    if(r->actor!=&f->player->view||r->bank||r->program!=(f->dead?0xd6:0xd7))
        return GH_ACTOR_MOTION_ARGUMENT;
    *handle=0;*pc=0x2cba48;return f->sounds++?GH_ACTOR_MOTION_OK:GH_ACTOR_MOTION_UNSUPPORTED;
}
static gh_player_frame_status devil_selector_d_death(void *context,uint32_t *pc)
{
    devil_selector_d_fixture *f=context;*pc=0x2ca718;
    return f->deaths++?GH_PLAYER_FRAME_OK:GH_PLAYER_FRAME_UNSUPPORTED;
}
static int check_devil_player_selector_d(gh_enemy_ems *owner,gh_enemy_entry *entry,
    gh_game_title_player *player,gh_actor_model *model,gh_game_collision_solids *solids,
    const gh_object_view *pl,const void *elf,size_t elf_size)
{
    gh_game_init_state *init=entry->b.init;gh_boot_work *work=entry->b.work;
    uint8_t *p=player->view.bytes,*e=entry->object.view.bytes;
    uint8_t saved_player[GH_TITLE_PLAYER_BYTES],saved_enemy[0x1944],saved_heat[sizeof(init->heat)];
    uint8_t saved_save[GH_CORE_SAVE_BYTES];
    memcpy(saved_player,p,sizeof(saved_player));memcpy(saved_enemy,e,sizeof(saved_enemy));
    memcpy(saved_heat,init->heat,sizeof(saved_heat));memcpy(saved_save,entry->b.save.bytes,sizeof(saved_save));
    const gh_game_mt random=init->random;const uint32_t room=work->room,flags=work->flags;
    const uint8_t active=init->enemies[0x53c];
    gh_collision_native_sphere *spheres[32];uint32_t enabled[32];unsigned sphere_count=0;
    for(gh_collision_solid_unit *u=solids->native_units;u;u=u->next)if(u->object->bytes==p)
        for(gh_collision_native_sphere *v=u->spheres;v;v=v->next){
            CHECK(sphere_count<32);spheres[sphere_count]=v;enabled[sphere_count++]=word((uint8_t *)v->allocation.pointer+8);
        }
    CHECK(sphere_count&&entry->resource.file_extent_known&&entry->resource.file_extent>=0x1da8&&
        word(entry->resource.bytes+0x1da0)==0x129dc0&&word(entry->resource.bytes+0x1da4)==0x12c6c0);
    const float rate=1;devil_selector_d_fixture f={.player=player,.resource=&entry->resource};
    gh_player_frame_bindings b={.player=player,.init=init,.work=work,.enemies=owner,
        .current_player=&player->view,.model=model,.solids=solids,.grab_attacker=&entry->object.view,
        .grab_resource=entry->resource,.resource=pl->bytes,.resource_bytes=pl->size,.rate=&rate,
        .save=entry->b.save,.elf=elf,.elf_bytes=elf_size,.auxiliary_bindings_known=1,
        .initialize_motion=devil_selector_d_begin,.grab_camera=devil_selector_d_camera,.motion_context=&f,
        .damage_sound=devil_selector_d_sound,.damage_sound_context=&f,
        .death_fade=devil_selector_d_death,.damage_context=&f};
    memcpy(e+0x2f4,&(uint32_t){0x5000},4);memcpy(p+0x2f4,&(uint32_t){0xd01},4);
    memcpy(p+0x694,&entry->handle,4);memset(p+0x698,0,12);
    gh_game_player_frame frame={.b=b,.bound=1,.stage=14,.state_entry=0x11a820};
    CHECK(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&
        frame.state_entry==0x11cee8&&frame.frontier==0x2a8578&&frame.hurt_phase==2&&f.begins==1&&
        word(p+0x2f4)==0xd01&&word(p+0x54c)==0x40a00000&&word(p+0x548)==word(saved_player+0x548));
    uint8_t placed[GH_TITLE_PLAYER_BYTES];memcpy(placed,p,sizeof(placed));
    CHECK(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&
        frame.frontier==0x124ec0&&frame.hurt_phase==5&&f.begins==2&&f.cameras==1&&
        p[0x2f6]==1&&word(p+0x15b0)==1&&death_half(p+0x56e)==14&&
        !memcmp(&random,&init->random,sizeof(random)));
    uint8_t followed[GH_TITLE_PLAYER_BYTES];memcpy(followed,p,sizeof(followed));
    const uint16_t score=death_half(b.save.bytes+0x1c);
    CHECK(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&
        frame.frontier==0x124ec0&&f.begins==2&&f.cameras==2&&!memcmp(followed,p,sizeof(followed))&&
        death_half(b.save.bytes+0x1c)==score&&!memcmp(&random,&init->random,sizeof(random)));
    for(unsigned mode=0;mode<9;++mode){
        memcpy(p,placed,sizeof(placed));gh_player_frame_bindings bad=b;
        if(mode==0)work->room=0x101;
        if(mode==1)bad.grab_attacker=NULL;
        if(mode==2)bad.enemies=NULL;
        if(mode==3)memset(p+0x694,0,4);
        if(mode==4)memcpy(e+0x564,&(uint32_t){0x21f},4);
        if(mode==5)memcpy(e+0x640,&(uint16_t){0xfe},2);
        if(mode==6)e[0x1650]=1;
        if(mode==7)bad.grab_resource.bytes=pl->bytes;
        if(mode==8)p[0x2f7]=1;
        uint8_t before[GH_TITLE_PLAYER_BYTES];memcpy(before,p,sizeof(before));
        gh_game_player_frame rejected={.b=bad,.bound=1,.stage=15,.state_entry=0x11cee8};
        CHECK(gh_game_player_frame_00108ab0(&rejected,&bad)==GH_PLAYER_FRAME_UNSUPPORTED&&
            rejected.frontier==0x11cee8&&!memcmp(before,p,sizeof(before)));
        work->room=room;memcpy(e,saved_enemy,sizeof(saved_enemy));memcpy(e+0x2f4,&(uint32_t){0x5000},4);
    }
    uint8_t vibration[32][16]={{0}};b.damage_vibration_rows=vibration;
    for(unsigned dead=0;dead<2;++dead){
        memcpy(p,followed,sizeof(followed));memcpy(init->heat,saved_heat,sizeof(saved_heat));
        memcpy(b.save.bytes,saved_save,sizeof(saved_save));
        memcpy(b.save.bytes+0x1c,&(uint16_t){4500},2);b.save.bytes[0x1f]=1;
        memcpy(p+0x548,&(uint32_t){(dead?1u:100u)<<16|100u},4);
        memcpy(e+0x76c,&(uint32_t){0x3f800000},4);memset(init->heat,0,sizeof(init->heat));
        memcpy(init->heat,&(uint32_t){0x42c80000},4);
        f.sounds=f.deaths=0;f.dead=(int)dead;
        gh_game_player_frame hit={.b=b,.bound=1,.stage=15,.state_entry=0x11cee8,.hurt_phase=10,
            .pending_damage=23,.pending_damage_kind=0x41};
        CHECK(gh_game_player_frame_00108ab0(&hit,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&
            hit.frontier==0x2cba48&&hit.hurt_phase==11&&death_half(p+0x54a)==(dead?0:55));
        uint8_t heat_once[sizeof(init->heat)];memcpy(heat_once,init->heat,sizeof(heat_once));
        gh_player_frame_status status=gh_game_player_frame_00108ab0(&hit,&b);
        if(dead){
            CHECK(status==GH_PLAYER_FRAME_UNSUPPORTED&&hit.frontier==0x2ca718&&hit.hurt_phase==12&&
                !death_half(p+0x54a)&&f.sounds==2&&f.deaths==1);
            status=gh_game_player_frame_00108ab0(&hit,&b);
            CHECK(f.deaths==2&&(death_half(p+0x434)&8));
        }
        CHECK(status&&hit.stage>=16&&f.sounds==2&&!memcmp(init->heat,heat_once,sizeof(heat_once))&&
            !memcmp(&random,&init->random,sizeof(random))&&death_half(p+0x54a)==(dead?0:55));
    }
    memcpy(p,saved_player,sizeof(saved_player));memcpy(e,saved_enemy,sizeof(saved_enemy));
    memcpy(init->heat,saved_heat,sizeof(saved_heat));memcpy(b.save.bytes,saved_save,sizeof(saved_save));
    work->room=room;work->flags=flags;init->enemies[0x53c]=active;
    for(unsigned i=0;i<sphere_count;i++)memcpy((uint8_t *)spheres[i]->allocation.pointer+8,&enabled[i],4);
    puts("PASS canonical Devil selectorD original dispatch, EM20 arg0F request, paused bind/camera, owner rejects and real50power HP/death retries without staleTake or MT changes");
    return 0;
}

#include "registered_devil_hold_continuation_fixture.inc"

typedef struct {const gh_effect_create_bindings *effects;const gh_title_player_view *actor;
 unsigned reject,attempts,completed;} original_motion_release_fixture;
static gh_actor_motion_status original_motion_release(void *opaque,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *pc)
{
 original_motion_release_fixture *f=opaque;
 if(!actor||actor->bytes!=f->actor->bytes)return GH_ACTOR_MOTION_ARGUMENT;
 ++f->attempts;
 if(f->reject){--f->reject;*pc=0x306200;return GH_ACTOR_MOTION_CALLEE;}
 const gh_actor_motion_status status=release_stamp19_effect((void *)f->effects,actor,kind,mode,pc);
 if(!status)++f->completed;
 return status;
}
static int original_devil_previous_sequence(gh_actor_motion *motion,const gh_effect_create_bindings *effects)
{
 /* Bind an actual EM20 motion/SEQ with one authored release record. No
  * particle success or fake actor is supplied by this fixture setup. */
 CHECK(word(motion->b.resource+0x1cd0)==0xfddc0&&word(motion->b.resource+0x1cd4)==0xffa40&&
   death_half(motion->b.resource+0xffa56)==1);
 gh_actor_motion_bindings previous=motion->b;previous.effect=release_stamp19_effect;previous.context=(void *)effects;
 gh_actor_motion_call call={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&call,motion,&previous,0xfddc0,0xffa40,0,0,0,1)&&
   !gh_actor_motion_call_step_002a8578(&call)&&motion->sequence_valid&&motion->sequence_offset==0xffa40);
 return 0;
}

typedef struct {gh_enemy_actor *enemy;unsigned offers,sounds,reject_sound;} west31_grab_fixture;
static gh_actor_motion_status west31_grab_sound(void *opaque,const gh_motion_sound_request *cue,uint32_t *handle,uint32_t *pc)
{
 west31_grab_fixture *f=opaque;
 if(!cue->actor||cue->actor->bytes!=f->enemy->entry.object.view.bytes||cue->model!=&f->enemy->entry.initialize.model.model)
  return GH_ACTOR_MOTION_ARGUMENT;
 ++f->sounds;
 if(f->reject_sound){f->reject_sound=0;*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 *handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status west31_grab_offer(void *opaque,const gh_enemy_actor *enemy,unsigned argument,uint32_t *pc)
{
 west31_grab_fixture *f=opaque;const uint8_t *p=enemy->entry.object.view.bytes;void *registered=NULL;
 if(enemy!=f->enemy||argument!=0x1d||!enemy->entry.published||word(p+0x2f4)!=0x01001d01u||
    (int16_t)death_half(p+0x568)>0||!(death_half(p+0x3ac)&0x10u)||
    gh_room_object_lookup(enemy->entry.b.pools,enemy->entry.handle,GH_ROOM_OBJECT_ENEMY,&enemy->entry,&registered)||
    registered!=&enemy->entry.object)return GH_ACTOR_MOTION_ARGUMENT;
 ++f->offers;*pc=0x129718;
 /* Observe the real request without acknowledging or inventing escape. */
 return GH_ACTOR_MOTION_CALLEE;
}
static int check_west31_short_grab(gh_disc *disc,const gh_room_state *room,const gh_enemy_actor_bindings *b,
 const gh_effect_create_bindings *effects,const gh_title_player_view *player,const gh_scene_nearcheck *navigation,
 const void *elf,size_t elf_size)
{
 const size_t bytes=12+(size_t)room->active[8]*24;uint8_t *page=malloc(bytes);CHECK(page);
 memcpy(page,room->active,bytes);gh_room_state source=*room;source.active=page;source.size=bytes;
 unsigned row=0;while(row<page[8]&&page[12+24*row+0x13]!=31)++row;CHECK(row<page[8]);
 page[12+24*row+11]&=0x7f; /* Original SetEm2952D0 activation before CreateEm. */
 gh_enemy_request request;int spawn;int16_t saved_hp;uint32_t pc=0;
 CHECK(!gh_enemy_request_from_room_00294ca0(&source,row,b->numeric_policy,&request,&spawn,&saved_hp,&pc)&&spawn&&
   request.object_kind==0x202&&request.dependency_kind==0x200&&request.entry_number==31&&!request.appearance);
 gh_game_init_state *init=b->entry.init;gh_boot_work *work=b->entry.work;
 const gh_game_mt original_random=init->random;const uint32_t count=word(init->enemies+0x508);
 uint8_t saved_counter_heat[sizeof(init->heat)];memcpy(saved_counter_heat,init->heat,sizeof(saved_counter_heat));
 uint8_t saved_input[0x1f4];memcpy(saved_input,work,sizeof(saved_input));
 const uint16_t player_hp=death_half(player->bytes+0x54a),heat=death_half(b->entry.save.bytes+0x1c);
 memcpy(player->bytes+0x54a,&(uint16_t){1},2);
 for(unsigned mash=0;mash<2;++mash){
  gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));gh_game_title_player *actor=NULL;CHECK(enemy);
  gh_actor_motion_status status=gh_enemy_actor_enter_002905d0(enemy,b,&request,0,0,&actor);
  if(status)fprintf(stderr,"west31 factory status%d pc%08X stage%u\n",status,enemy->frontier,enemy->stage);
  CHECK(!status&&actor==&enemy->entry.object&&enemy->stage==13&&word(init->enemies+0x508)==count+1);
  uint8_t *p=actor->view.bytes;gh_actor_motion *motion=&enemy->motion.motion;
  CHECK(!word(p+0x16c4)&&word(motion->b.resource+0x518)==0x240d40&&word(motion->b.resource+0x51c)==0x2438c0);
  memcpy((uint8_t *)b->entry.save.bytes+0x1c,&(uint16_t){32000},2);memcpy(p+0x2f4,&(uint32_t){0x4d00},4);
  west31_grab_fixture f={.enemy=enemy,.reject_sound=1};motion->b.sound=west31_grab_sound;motion->b.sound_context=&f;
  gh_native_input_config config;gh_native_input_defaults(&config);gh_native_input_map map;gh_native_input input;
  CHECK(gh_native_input_map_from_elf(elf,elf_size,0,&map)&&gh_native_input_init(&input,&config,map));gh_native_input_focus(&input,1);
  gh_game_action_buttons buttons={0};gh_game_action_buttons_reset_001f72c0(&buttons);
  gh_game_pl_camera camera={0};CHECK(init->active_camera&&!gh_game_camera_construct_pl_00139bc8(&camera,init->active_camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
  gh_object_opacity_environment opacity={init,&camera,player,1};const gh_game_mt random=init->random;
  unsigned windows=0,completed=0,paused_sounds=0;gh_enemy202_move move={0};
  for(unsigned tick=0;tick<100;++tick){
   gh_native_gamepad_sample pad={.connected=1};
   if(mash&&tick<4){pad.left_x=tick&1?-32767:32767;pad.buttons=tick&1?0x8000:0x4000;}
   gh_native_input_snapshot snapshot;
   CHECK(gh_native_input_tick_device(&input,work,&pad,&snapshot)&&gh_native_input_store_work(work,&snapshot));
   if(mash&&tick<4)CHECK((snapshot.raw_pressed&0xf0u)&&(snapshot.raw_pressed&0xf00000u));
   move=(gh_enemy202_move){0};CHECK(!gh_enemy202_move_bind_navigation(&move,navigation)&&
     !gh_enemy202_move_bind_opacity(&move,&opacity)&&!gh_enemy202_move_bind_impact(&move,effects)&&
     !gh_enemy202_move_bind_player_aux_698(&move,NULL)&&!gh_enemy202_move_bind_player_grab(&move,west31_grab_offer,&f,&buttons));
   status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
   if(status&&move.frontier==0x2cba48){
    const uint16_t timer=death_half(p+0x568),follow=death_half(p+0x56e);++paused_sounds;
    status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
    CHECK(death_half(p+0x568)==timer&&death_half(p+0x56e)==follow);
   }
   if(status&&move.frontier==0x129718){
    CHECK(mash&&f.offers==1&&status==GH_ACTOR_MOTION_CALLEE&&word(p+0x2f4)==0x01001d01u);
    const uint16_t timer=death_half(p+0x568),follow=death_half(p+0x56e);const uint32_t sample=word(p+0x430);
    CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_CALLEE&&
      move.frontier==0x129718&&f.offers==2&&death_half(p+0x568)==timer&&death_half(p+0x56e)==follow&&word(p+0x430)==sample);
    break;
   }
   if(status)fprintf(stderr,"west31 hold mash%u tick%u status%d pc%08X stage%u sub%u flags%X timer%u\n",
     mash,tick,status,move.frontier,move.stage,move.substate67_stage,death_half(p+0x3ac),death_half(p+0x568));
   CHECK(!status&&move.original_returned&&word(p+0x2f4)==0x00014d00u&&
     motion->motion.offset==0x240d40&&motion->sequence_offset==0x2438c0&&death_half(player->bytes+0x54a)==1&&
     !memcmp(&random,&init->random,sizeof(random)));
   ++completed;
   if(death_half(p+0x3ac)&0x10u){++windows;if(!mash)CHECK(!f.offers&&death_half(p+0x568)==20);}
   else if(windows)break;
  }
  CHECK(paused_sounds==1&&(mash?f.offers==2:windows>0&&completed>20&&!f.offers));
  if(mash){
   /* The real CPU replay reached this same 1D01/variant1 boundary after
    * native arg1D. This separate callee fixture does not acknowledge escape
    * in the deliberately paused offer callback above. */
   const uint32_t player_state=word(player->bytes+0x2f4);memcpy(player->bytes+0x2f4,&(uint32_t){0x00013900},4);
   /* Own the callee fixture's effects separately from the longer battle
    * ledger. Native host teardown occurs before this prefix actor is freed. */
   size_t cn,rn;uint8_t *core=load(disc,"etc/core.dat",&cn),*rd=load(disc,"st1/r100.dat",&rn);
   uint8_t *counter_esp=calloc(1,0x100180),*counter_emit=calloc(1,0x26060);
   gh_game_effects *counter_owner=calloc(1,sizeof(*counter_owner));gh_bundle counter_room;
   CHECK(core&&rd&&counter_esp&&counter_emit&&counter_owner&&!gh_bundle_open(rd,rn,&counter_room)&&
     !gh_game_effects_initialize_00305a68(counter_owner,counter_esp,0x100180,counter_emit,0x26060,core,cn,&counter_room));
   gh_effect_create_bindings counter_effects=*effects;
   counter_effects.storage=(gh_effect_release_bindings){.effects=counter_owner,.esp=counter_esp,.esp_bytes=0x100180,
     .emitters=counter_emit,.emitter_bytes=0x26060};
   memcpy(p+0x54a,&(uint16_t){26},2);const gh_game_mt counter_random=init->random;
   CHECK(word(motion->b.resource+0x528)==0x246480&&word(motion->b.resource+0x52c)==0x248ec0&&
     word(motion->b.resource+0x530)==0x248f80&&word(motion->b.resource+0x534)==0x24b380);
   for(unsigned reject=0;reject<3;++reject){
    if(!reject)memcpy(p+0x640,&(uint16_t){30},2);
    if(reject==1)p[0x2f7]=0;if(reject==2)p[0x1650]=1;
    gh_enemy202_move denied={0};
    CHECK(gh_enemy202_move_00208be0(&denied,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
      denied.frontier==0x24c0f0&&death_half(p+0x54a)==26&&!memcmp(&counter_random,&init->random,sizeof(counter_random)));
    memcpy(p+0x640,&(uint16_t){31},2);p[0x2f7]=1;p[0x1650]=0;
   }
   gh_game_mt counter_expected=counter_random;gh_effect_view counter_est;
   CHECK(!gh_effect_est_at_00306030(counter_owner,0x58,0x59,&counter_est)&&word(counter_est.bytes+4)==10);
   uint32_t seeds[10];for(unsigned i=0;i<10;++i){seeds[i]=counter_est.bytes[16+i*0x2f0+0x28e];
    if(!seeds[i])CHECK(!gh_game_mt_next_0030f348(&counter_expected,seeds+i));}
   unsigned hits=0,frames=0;f.reject_sound=1;
   for(;frames<60;++frames){
    move=(gh_enemy202_move){0};CHECK(!gh_enemy202_move_bind_navigation(&move,navigation)&&
      !gh_enemy202_move_bind_opacity(&move,&opacity)&&!gh_enemy202_move_bind_impact(&move,&counter_effects));
    const uint16_t before=death_half(p+0x54a);
    status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
    if(status&&move.frontier==0x2cba48){
     const uint16_t paused_hp=death_half(p+0x54a);const uint32_t sample=word(p+0x430);
     f.reject_sound=1;
     CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_CALLEE&&
       move.frontier==0x2cba48&&death_half(p+0x54a)==paused_hp&&word(p+0x430)==sample&&
       !memcmp(&counter_expected,&init->random,sizeof(counter_expected)));
     status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
     CHECK(death_half(p+0x54a)==paused_hp);
    }
    if(status)fprintf(stderr,"west31 counter frame%u status%d pc%08X stage%u sub%u HP%u flags%X row%X\n",
      frames,status,move.frontier,move.stage,move.substate67_stage,death_half(p+0x54a),death_half(p+0x3ac),move.reaction_resource_offset);
    if(status)fprintf(stderr,"FXDETAIL stage%u pc%X row%u count%u\n",move.impact_create.stage,move.impact_create.frontier,move.impact_create.row,move.impact_create.count);
    CHECK(!status&&move.original_returned&&motion->motion.offset==0x248f80&&motion->sequence_offset==0x24b380&&
      !memcmp(&counter_expected,&init->random,sizeof(counter_expected))&&death_half(player->bytes+0x54a)==1);
    if(!frames){unsigned found=0;for(unsigned slot=0;slot<256;++slot){gh_effect_emitter_view emitter;
      if(gh_effect_create_emitter_at(counter_owner,slot,&emitter)||emitter.actor!=&actor->view||
         word(emitter.payload+0x18c)!=0x00590058u)continue;
      unsigned row=(unsigned)((emitter.record.bytes-counter_est.bytes-16)/0x2f0);
      CHECK(row<10&&emitter.record.bytes==counter_est.bytes+16+row*0x2f0&&
        word(emitter.payload+0x220)==seeds[row]&&gh_effect_player_attachment_emitter_is_bound(&emitter));++found;}
     CHECK(found==10);}
    if(before&& !death_half(p+0x54a)){++hits;CHECK((death_half(p+0x3ac)&2u)&&!word(p+0x5f4));break;}
    CHECK(death_half(p+0x54a)==26&&death_half(p+0x568)==1);
   }
   CHECK(hits==1&&frames>0);
   /* Interrupt the genuine row530/58:59 prefix with each restored caller.
    * Both must execute old-SEQ 2A84A8, including its real typed FX stop. */
   const gh_motion_effect_consumer old_release=motion->b.effect;void *old_context=motion->b.context;
   for(unsigned next=0;next<2;++next){
    CHECK(motion->sequence_offset==0x24b380);
    memcpy(p+0x2f4,&(uint32_t){next?0x4d00:0x01001d01},4);memcpy(p+0x54a,&(uint16_t){26},2);
    memset((uint8_t *)work+8,0,4);const uint32_t old_sample=word(p+0x430);
    original_motion_release_fixture release={&counter_effects,&actor->view,2,0,0};
    motion->b.effect=original_motion_release;motion->b.context=&release;
    move=(gh_enemy202_move){0};CHECK(!gh_enemy202_move_bind_navigation(&move,navigation)&&
      !gh_enemy202_move_bind_opacity(&move,&opacity)&&!gh_enemy202_move_bind_impact(&move,&counter_effects)&&
      !gh_enemy202_move_bind_player_grab(&move,west31_grab_offer,&f,&buttons));
    for(unsigned pause=0;pause<2;++pause){
     CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_CALLEE&&
       move.frontier==0x306200&&move.substate67_motion.release_previous==1&&!release.completed&&
       word(p+0x430)==old_sample&&death_half(p+0x54a)==26&&
       !memcmp(&counter_expected,&init->random,sizeof(counter_expected)));
    }
    gh_game_mt after=counter_expected;
    if(!next)for(unsigned i=0;i<10;++i)if(!counter_est.bytes[16+i*0x2f0+0x28e]){
      uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&after,&draw));}
    CHECK(!gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)&&move.original_returned&&
      release.completed==1&&release.attempts==3&&death_half(p+0x570)==0xffff&&
      motion->sequence_offset==(next?0x2438c0:0x24b380)&&!memcmp(&after,&init->random,sizeof(after)));
    counter_expected=after;
   }
   unsigned stopped=0;for(unsigned slot=0;slot<256;++slot){gh_effect_emitter_view emitter;
    if(gh_effect_create_emitter_at(counter_owner,slot,&emitter)||emitter.actor!=&actor->view||
       word(emitter.payload+0x18c)!=0x00590058u)continue;
    CHECK(word(emitter.payload+0x114)&0x40000000u);++stopped;}
   CHECK(stopped==20);motion->b.effect=old_release;motion->b.context=old_context;
   memcpy(player->bytes+0x2f4,&player_state,4);
   gh_effect_create_forget_on_owner_destroy(counter_owner);
   free(counter_owner);free(counter_esp);free(counter_emit);free(core);free(rd);
  }
  CHECK(!gh_enemy_actor_shutdown_native(enemy)&&word(init->enemies+0x508)==count);free(enemy);
  init->random=original_random;
 }
 memcpy(work,saved_input,sizeof(saved_input));memcpy(player->bytes+0x54a,&player_hp,2);
 memcpy(init->heat,saved_counter_heat,sizeof(saved_counter_heat));
 memcpy((uint8_t *)b->entry.save.bytes+0x1c,&heat,2);free(page);
 puts("PASS original RoomSave31 full native factory/EM02 4D, real pad mash vs neutral, SEQ-window arg1D request, paused retries without fake escape success");
 return 0;
}

static int check_north11_grab_opening(gh_disc *disc,const gh_enemy_ems_live *live,
 const gh_effect_create_bindings *effects,const gh_title_player_view *player,
 const gh_scene_nearcheck *navigation,const void *elf,size_t elf_size)
{
 gh_enemy_actor *enemy=live->enemy202;CHECK(enemy&&enemy->stage==13&&enemy->entry.published);
 gh_actor_motion *motion=&enemy->motion.motion;gh_game_init_state *init=enemy->entry.b.init;
 uint8_t *p=enemy->entry.object.view.bytes;const gh_enemy_request *request=&enemy->entry.request;
 gh_game_pl_camera camera={0};CHECK(init->active_camera&&
   !gh_game_camera_construct_pl_00139bc8(&camera,init->active_camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 gh_object_opacity_environment opacity_environment={init,&camera,player,1};
 gh_object_opacity_environment *opacity=&opacity_environment;
 const int r102=request->entry_number==8&&request->appearance==0&&enemy->entry.b.work->room==0x102;
 CHECK(request->object_kind==0x202&&request->dependency_kind==0x203&&
   (r102||(request->entry_number==11&&request->appearance==5)));
 const uint16_t expected_stamp=(uint16_t)request->entry_number;
 const uint8_t expected_appearance=request->appearance;
 const uint32_t original_home=r102?0u:6u;
 size_t en;uint8_t *em02=load(disc,"em/em02.dat",&en);CHECK(em02&&enemy->entry.resource.kind==0x202&&
   enemy->entry.resource.file_extent_known&&enemy->entry.resource.file_extent==en&&
   !memcmp(enemy->entry.resource.bytes,em02,en)&&motion->b.resource==enemy->entry.resource.bytes&&
   word(em02+0x7cc)==0x2d32c0&&word(em02+0x7d0)==0x2d5140&&word(em02+0x7d4)==0x2d51c0);
 const gh_actor_motion saved_motion=*motion;const gh_game_mt random=init->random;
 uint8_t *saved=malloc(enemy->entry.object.view.size);CHECK(saved);memcpy(saved,p,enemy->entry.object.view.size);
 float player_position[3];memcpy(player_position,player->alias_f0,12);
 const uint16_t heat=death_half(enemy->entry.b.save.bytes+0x1c),player_hp=death_half(player->bytes+0x54a);
 for(unsigned profile=0;profile<4;++profile){
  const unsigned rank5=profile&1u;
  const uint32_t expected_home=profile<2?original_home:1u;
  memcpy(p,saved,enemy->entry.object.view.size);*motion=saved_motion;init->random=random;
  memcpy(p+0x2f4,&(uint32_t){0x4b00},4);memcpy(p+0x16c4,&(uint32_t){expected_home},4);
  memcpy(p+0x54a,&(uint16_t){74},2);memcpy(p+0x16d0,&(uint32_t){0x04200002},4);
  memcpy(p+0x16d4,&(uint32_t){0x08000000},4);memset(p+0x17cc,0,4);
  memcpy((uint8_t *)enemy->entry.b.save.bytes+0x1c,&(uint16_t){rank5?32767:0},2);
  float far_player[3];memcpy(far_player,enemy->entry.object.view.alias_f0,12);far_player[0]+=100;
  memcpy(player->alias_f0,far_player,12);
  for(unsigned rejected=0;rejected<(r102?6u:5u);++rejected){
   if(!rejected)memcpy(p+0x640,&(uint16_t){10},2);
   if(rejected==1)p[0x1650]=(uint8_t)(expected_appearance+1);if(rejected==2)memcpy(p+0x6ec,&(uint32_t){1},4);
   if(rejected==3)memcpy(p+0x214,&(uint32_t){0},4);if(rejected==4)p[0x2f7]=1;
   gh_actor_model *registered_model=&enemy->entry.initialize.model.model;
   gh_actor_model *identity=registered_model->native_identity;const uint8_t published=enemy->entry.published;
   if(rejected==5)enemy->entry.published=0;
   gh_enemy202_move denied={.stage=10,.pending_ai_pc=0x234d30};
   const gh_actor_motion_status rejected_status=gh_enemy202_move_00208be0(&denied,enemy,player,elf,elf_size);
   /* Registration failures are rejected by the typed move-argument seam
    * before a frontier is assigned; valid owners with wrong poses reach4B. */
   CHECK((rejected>=5?(rejected_status==GH_ACTOR_MOTION_ARGUMENT&&!denied.frontier):
     (rejected_status==GH_ACTOR_MOTION_UNSUPPORTED&&denied.frontier==0x234d30))&&
     death_half(p+0x54a)==74&&!memcmp(&random,&init->random,sizeof(random)));
   enemy->entry.published=published;registered_model->native_identity=identity;
   memcpy(p+0x640,&(uint16_t){expected_stamp},2);p[0x1650]=expected_appearance;memcpy(p+0x16c4,&(uint32_t){expected_home},4);
   memcpy(p+0x214,&(uint32_t){0x4479c8},4);memset(p+0x6ec,0,4);p[0x2f7]=0;
  }
  west31_grab_fixture cue={.enemy=enemy,.reject_sound=1};motion->b.sound=west31_grab_sound;motion->b.sound_context=&cue;
  motion->b.effect=release_stamp19_effect;motion->b.context=(void *)effects;
  unsigned pauses=0;
  for(unsigned tick=0;tick<8;++tick){
   gh_enemy202_move move={.stage=10,.pending_ai_pc=0x234d30};
   CHECK(!gh_enemy202_move_bind_navigation(&move,navigation)&&!gh_enemy202_move_bind_opacity(&move,opacity)&&
     !gh_enemy202_move_bind_impact(&move,effects));
   gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
   if(status&&move.frontier==0x2cba48){
    const uint32_t sample=word(p+0x430),tracking=word(p+0x5f0);cue.reject_sound=1;
    CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_CALLEE&&
      move.frontier==0x2cba48&&word(p+0x430)==sample&&word(p+0x5f0)==tracking&&
      !memcmp(&random,&init->random,sizeof(random)));
    status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);++pauses;
   }
   if(status)fprintf(stderr,"north11 4B rank5%u tick%u status%d pc%08X sub%u\n",rank5,tick,status,move.frontier,move.substate67_stage);
   CHECK(!status&&move.original_returned&&word(p+0x2f4)==0x00014b00&&death_half(p+0x54a)==74&&
     death_half(player->bytes+0x54a)==player_hp&&motion->motion.offset==0x2d32c0&&
     motion->sequence_offset==(rank5?0x2d51c0u:0x2d5140u)&&!memcmp(&random,&init->random,sizeof(random)));
   if(!tick)CHECK(move.substate67_motion.release_previous==1&&move.substate67_motion.blend_frames==10&&
     !move.substate67_motion.start_frame_bits&&word(p+0x5f0)==(rank5?19u:14u));
  }
  CHECK(pauses==1&&cue.sounds==3);
 }
 memcpy(p,saved,enemy->entry.object.view.size);*motion=saved_motion;init->random=random;
 memcpy(player->alias_f0,player_position,12);memcpy((uint8_t *)enemy->entry.b.save.bytes+0x1c,&heat,2);
 free(saved);free(em02);
 puts("PASS canonical north stamp11 kind202 EM02: original4B rank1+5 rows, C1/blend10, voice retry,5 exclusions and unchanged HP/MT");
 return 0;
}

typedef struct {const gh_enemy_ems_live *live;unsigned rejects,attempts;} devil_weak_sound_fixture;
static gh_actor_motion_status devil_weak_sound(void *opaque,const gh_motion_sound_request *cue,uint32_t *handle,uint32_t *pc)
{
 devil_weak_sound_fixture *f=opaque;const uint8_t *p=f->live->actor->view.bytes;++f->attempts;
 if(cue->actor!=&f->live->devil_entry->object.view||cue->model!=f->live->model||cue->part||
    cue->other_actor||cue->argument7||cue->argument8||cue->bank!=1||cue->program!=(int16_t)death_half(p+0x424))
  return GH_ACTOR_MOTION_ARGUMENT;
 if(f->rejects){--f->rejects;*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 *handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
}
static int check_devil_weak_rear(gh_enemy_ems *owner,const gh_enemy_ems_live *live,
 const gh_effect_create_bindings *effects,const gh_enemy_actor_bindings *b,
 const gh_title_player_view *player,const gh_scene_nearcheck *navigation,gh_game_devil_camera *camera,
 gh_object_opacity_environment *opacity,const void *elf,size_t elf_size)
{
 CHECK(live->devil&&live->devil_entry&&live->devil_motion&&!live->enemy202&&live->devil_hitareas&&
   live->model->root.bytes==live->actor->view.bytes);
 gh_actor_motion *motion=live->devil_motion;gh_game_init_state *init=b->entry.init;
 uint8_t *p=live->actor->view.bytes,*saved=malloc(live->actor->view.size);CHECK(saved);
 memcpy(saved,p,live->actor->view.size);const gh_game_mt random=init->random;
 const uint8_t saved_ambient=init->enemies[0x518];
 uint8_t saved_heat[sizeof(init->heat)],saved_body[0x70];memcpy(saved_heat,init->heat,sizeof(saved_heat));
 gh_hitarea_object *body=&live->devil_hitareas->units[0];CHECK(body->size<=sizeof(saved_body));
 memcpy(saved_body,body->bytes,body->size);const uint16_t heat=death_half(b->entry.save.bytes+0x1c);
 const uint16_t player_hp=death_half(player->bytes+0x54a);
 const gh_motion_sound_consumer saved_sound=motion->b.sound;void *saved_context=motion->b.sound_context;
 const gh_motion_effect_consumer old_release=motion->b.effect;void *old_release_context=motion->b.context;
 const uint8_t *resource=live->devil_entry->resource.bytes;
 CHECK(word(resource+0x540)==0xa5600&&word(resource+0x544)==0xa6dc0&&
   !death_half(resource+0xa6dd6)&&resource[0xa6ddc]==1);
 for(unsigned mirror=0;mirror<2;++mirror){
  memcpy(p,saved,live->actor->view.size);memcpy(body->bytes,saved_body,body->size);
  memcpy(body->bytes+0x60,&(uint32_t){0},4);memcpy(p+0x2f4,&(uint32_t){0x00020101},4);
  memcpy(p+0x54a,&(uint16_t){301},2);memcpy(p+0x54c,&(float){3},4);
  memcpy(p+0x16d0,&(uint32_t){0x04200102},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
  memset(p+0x17cc,0,4);memcpy(p+0x5b4,&(uint32_t){16},4);p[0x17c3]=(uint8_t)mirror;
  memset((uint8_t *)b->entry.save.bytes+0x1c,0,2);init->heat[0x10]=1;init->random=random;
  init->enemies[0x518]=1; /* Match the actual 04200102 ambient-owner bit. */
  CHECK(!original_devil_previous_sequence(motion,effects));
  gh_game_mt expected=random;uint32_t draws[3];
  for(unsigned i=0;i<3;++i)CHECK(!gh_game_mt_next_0030f348(&expected,draws+i));
  devil_weak_sound_fixture sound={live,2,0};motion->b.sound=devil_weak_sound;motion->b.sound_context=&sound;
  original_motion_release_fixture release={effects,&live->devil_entry->object.view,2,0,0};
  motion->b.effect=original_motion_release;motion->b.context=&release;
  uint32_t pc=0,sample=0;
  CHECK(motion->sequence_offset==0xffa40);
  const uint32_t before_release_sample=word(p+0x430);
  for(unsigned pause=0;pause<2;++pause){
   CHECK(gh_enemy_ems_devil_step_00208be0(owner,live->devil_entry->handle,camera,NULL,opacity,navigation,
     effects,player,elf,elf_size,&pc)==GH_ACTOR_MOTION_CALLEE&&pc==0x306200&&!release.completed&&
     death_half(p+0x54a)==301&&word(p+0x430)==before_release_sample&&!memcmp(&random,&init->random,sizeof(random)));
  }
  for(unsigned pause=0;pause<2;++pause){
   gh_actor_motion_status status=gh_enemy_ems_devil_step_00208be0(owner,live->devil_entry->handle,camera,NULL,
     opacity,navigation,effects,player,elf,elf_size,&pc);
   if(status!=GH_ACTOR_MOTION_CALLEE||pc!=0x2cba48)
    fprintf(stderr,"Devil weak mirror%u pause%u status%d pc%08X state%08X motion%X seq%X\n",
      mirror,pause,status,pc,word(p+0x2f4),(unsigned)motion->motion.offset,(unsigned)motion->sequence_offset);
   CHECK(status==GH_ACTOR_MOTION_CALLEE&&pc==0x2cba48&&death_half(p+0x54a)==301&&
     motion->motion.offset==0xa5600&&motion->sequence_offset==0xa6dc0&&motion->flags==(0x40u|mirror*2u)&&
     motion->blend_frames==2&&!motion->start_frame_bits&&!memcmp(&random,&init->random,sizeof(random)));
   if(!pause)sample=word(p+0x430);else CHECK(word(p+0x430)==sample);
  }
  const gh_actor_motion_status status=gh_enemy_ems_devil_step_00208be0(owner,live->devil_entry->handle,camera,NULL,
    opacity,navigation,effects,player,elf,elf_size,&pc);
  if(status)fprintf(stderr,"Devil weak mirror%u resume status%d pc%08X state%08X\n",mirror,status,pc,word(p+0x2f4));
  const unsigned wait=draws[1]%8u?draws[0]%45u+60u:15u;
  CHECK(!status&&!pc&&sound.attempts==3&&word(p+0x2f4)==0x00030101&&
    death_half(p+0x54a)==301&&death_half(player->bytes+0x54a)==player_hp&&
    !memcmp(&expected,&init->random,sizeof(expected))&&word(p+0x5f4)==wait-1&&!death_half(p+0x3ae));
  CHECK(release.completed&&release.attempts==release.completed+2&&death_half(p+0x570)==0xffff);
 }
 motion->b.sound=saved_sound;motion->b.sound_context=saved_context;
 motion->b.effect=old_release;motion->b.context=old_release_context;
 memcpy(p,saved,live->actor->view.size);memcpy(body->bytes,saved_body,body->size);
 memcpy(init->heat,saved_heat,sizeof(saved_heat));init->random=random;
 init->enemies[0x518]=saved_ambient;
 memcpy((uint8_t *)b->entry.save.bytes+0x1c,&heat,2);free(saved);
 puts("PASS real EMS Devil NULL-enemy weak rear: original EM20 row540, flags40/42 blend2, two sound retries and exact three-draw delay; legacy Triangle29 trigger evidence only");
 return 0;
}

typedef struct {const gh_actor_model *model;const gh_title_player_view *actor;
 const gh_motion_sound_request *pending;unsigned attempts;} opening_counter_sound;
static gh_actor_motion_status opening_counter_cue(void *opaque,const gh_motion_sound_request *request,
 uint32_t *handle,uint32_t *frontier)
{
 opening_counter_sound *p=opaque;
 if(request->model!=p->model||request->actor!=p->actor||request->bank||request->program!=0x7c||
    request->part||request->other_actor||request->argument7||request->argument8)return GH_ACTOR_MOTION_ARGUMENT;
 if(!p->attempts++){p->pending=request;*frontier=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;}
 if(request!=p->pending)return GH_ACTOR_MOTION_ARGUMENT;
 *handle=1;*frontier=0;return GH_ACTOR_MOTION_OK;
}
typedef struct {
 gh_actor_model *model;const gh_title_player_view *actor;
 const gh_motion_sound_request *pending;unsigned program,attempts;
} stamp8_post_sound;
static gh_actor_motion_status stamp8_post_sound_pause(void *context,const gh_motion_sound_request *request,
 uint32_t *handle,uint32_t *frontier)
{
 stamp8_post_sound *s=context;
 if(request->model!=s->model||request->actor!=s->actor||request->bank||request->program!=(int)s->program||
    request->part||request->other_actor||request->argument7||request->argument8||
    (s->pending&&s->pending!=request))return GH_ACTOR_MOTION_ARGUMENT;
 s->pending=request;++s->attempts;*handle=0;*frontier=0x2cba48;
 return GH_ACTOR_MOTION_UNSUPPORTED;
}
#include "registered_em27_heat_square_fixture.inc"
#include "registered_em27_exhaustion_fixture.inc"
#include "registered_default_death_quota_fixture.inc"
#include "registered_em0a_turn_choice.inc"
static int check_r102_stamp8_grab_factory(gh_disc *disc,const gh_enemy_actor_bindings *bindings,
 const gh_effect_create_bindings *effects,gh_game_title_player *player,const gh_hitarea_object give[5],
 gh_hitarea_frame *ledger,const gh_hitarea_frame_bindings *lb,
 const gh_scene_nearcheck *navigation,const void *elf,size_t elf_size)
{
 gh_enemy_actor_bindings b=*bindings;const uint16_t room=b.entry.work->room;
 const gh_game_mt random=b.entry.init->random;b.entry.work->room=0x102;
 b.entry.boot_elf=elf;b.entry.boot_elf_bytes=elf_size;
 gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));CHECK(enemy);
 gh_enemy_request request={.object_kind=0x202,.dependency_kind=0x203,.entry_number=8,
  .appearance=0,.flags=0,.position_xyz={0x447a0000,0,0x447a0000}};
 gh_game_title_player *original=NULL;
 const gh_actor_motion_status entered=gh_enemy_actor_enter_002905d0(enemy,&b,&request,0,0,&original);
 if(entered)fprintf(stderr,"R102 stamp8 factory status%d PC%08X stage%u entry%u\n",entered,enemy->frontier,enemy->stage,enemy->entry.stage);
 CHECK(!entered&&original==&enemy->entry.object&&gh_enemy_entry_model_is_registered(&enemy->entry.initialize.model.model));
 gh_enemy_ems_live live={.enemy202=enemy};
 CHECK(!check_north11_grab_opening(disc,&live,effects,&player->view,navigation,elf,elf_size));
 const size_t bytes=enemy->entry.object.view.size;uint8_t *base=malloc(bytes);CHECK(base);memcpy(base,enemy->entry.object.view.bytes,bytes);
 uint8_t saved_player[GH_TITLE_PLAYER_BYTES],saved_give[5][0x50],saved_heat[sizeof(b.entry.init->heat)],saved_manager[sizeof(b.entry.init->enemies)];
 memcpy(saved_player,player->view.bytes,sizeof(saved_player));memcpy(saved_heat,b.entry.init->heat,sizeof(saved_heat));
 memcpy(saved_manager,b.entry.init->enemies,sizeof(saved_manager));for(unsigned i=0;i<5;i++)memcpy(saved_give[i],give[i].bytes,0x50);
 CHECK(!check_registered_em27_heat_square(enemy,player,give,ledger,lb,base,bytes,1));
 CHECK(!check_registered_heat_exhaustion(enemy,player,give,ledger,lb,base,bytes,NULL,NULL,NULL,1));
 CHECK(!check_registered_default_death_quota(enemy,player,elf,elf_size));
 memcpy(enemy->entry.object.view.bytes,base,bytes);free(base);memcpy(player->view.bytes,saved_player,sizeof(saved_player));
 memcpy(b.entry.init->heat,saved_heat,sizeof(saved_heat));memcpy(b.entry.init->enemies,saved_manager,sizeof(saved_manager));
 for(unsigned i=0;i<5;i++)memcpy(give[i].bytes,saved_give[i],0x50);
 CHECK(!gh_enemy_actor_shutdown_native(enemy));free(enemy);
 b.entry.work->room=room;b.entry.init->random=random;
 puts("PASS actual R102 stamp08 factory EM03: shared original grab rows rank1/5, voice retry and scoped pose exclusions");
 return 0;
}

static int check_stamp8_square_rank2(gh_enemy_actor *enemy,gh_game_title_player *player,
 const gh_hitarea_object give[5],gh_hitarea_frame *ledger,const gh_hitarea_frame_bindings *lb,
 const gh_effect_create_bindings *effects)
{
 uint8_t *e=enemy->entry.object.view.bytes,*p=player->view.bytes;
 gh_hitarea_object *body=&enemy->hitareas.units[0];gh_game_init_state *init=enemy->entry.b.init;
 CHECK(enemy->entry.request.object_kind==0x202&&enemy->entry.request.dependency_kind==0x200&&
   enemy->entry.request.entry_number==8&&death_half(e+0x640)==8&&e[0x1650]==5&&!word(e+0x16c4));
 /* These are actual factory2064FC selectors, not the native derived booleans
  * which rejected the original v37 contact before reading these fields. */
 CHECK(e[0x17b9]==1&&e[0x17ba]==1&&e[0x17bb]==1&&e[0x17bc]==1&&e[0x17bd]==1);
 uint8_t *saved=malloc(enemy->entry.object.view.size),*saved_player=malloc(player->view.size);
 CHECK(saved&&saved_player);memcpy(saved,e,enemy->entry.object.view.size);memcpy(saved_player,p,player->view.size);
 uint8_t saved_body[0x64],saved_heat[sizeof(init->heat)],saved_give[5][0x50];
 memcpy(saved_body,body->bytes,sizeof(saved_body));memcpy(saved_heat,init->heat,sizeof(saved_heat));
 uint8_t saved_save[0x20];memcpy(saved_save,enemy->entry.b.save.bytes,sizeof(saved_save));
 const uint32_t continues=init->continue_count;
 for(unsigned i=0;i<5;++i)memcpy(saved_give[i],give[i].bytes,0x50);
 const gh_game_mt original=init->random;const gh_enemy_request request=enemy->entry.request;
 const uint16_t room=enemy->entry.b.work->room;
 const uint32_t actor_vtable=enemy->entry.object.view.original_vtable214,player_vtable=player->view.original_vtable214;
 const gh_motion_sound_consumer sound=enemy->motion.motion.b.sound;void *sound_context=enemy->motion.motion.b.sound_context;
 const uint8_t *record,*center;gh_collision_pair_shape sphere;
 CHECK(!gh_hitarea_node_at(body,0,&record,&sphere)&&!gh_collision_pair_shape_position(&sphere,&center));
 float location[3],enemy_yaw,yaw,euler[3]={0},matrix[16];uint32_t pc=0;
 memcpy(&enemy_yaw,e+0x104,4);
 CHECK(!gh_id_angle_reference_001f7d48(enemy_yaw+3.14159274f,&yaw));euler[1]=yaw;
 CHECK(!gh_actor_matrix_rotation_00147728(euler,0,matrix,GH_STATIC_BINARY32_REFERENCE,&pc));
 memcpy(location,center,12);location[1]-=1.15f;location[0]-=matrix[8]*.7f;location[2]-=matrix[10]*.7f;
 static const unsigned skills[]={0,4,10,13},powers[]={3,4,4,6},programs[]={100,100,100,10};
 for(unsigned producer=0;producer<4;++producer){
  memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
  CHECK(!gh_hitarea_object_set_active_001fd668(&give[4],0,&pc)&&
    !gh_hitarea_frame_resume_bound_001fdfd8(init,enemy->entry.b.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
  memcpy(p+0x80,matrix,64);memcpy(p+0xb0,location,12);memcpy(player->view.alias_f0,location,12);memcpy(p+0x100,euler,12);
  p[0x3ac]=2;memcpy(p+0x1610,&(float){1},4);
  for(unsigned side=0;side<2;++side){
   memset(p+0x1660+side*4,0,4);memcpy(p+0x1668+side*4,&powers[producer],4);
   memcpy(p+0x1670+side*4,&(uint32_t){7},4);memset(p+0x1678+side*4,0,4);
   memcpy(p+0x1680+side*2,&(uint16_t){(uint16_t)programs[producer]},2);
  }
  CHECK(!gh_player_attack_hitarea_0010a438(&player->view,give,&pc)&&
    !gh_collision_pairs_step_002b9d58(enemy->b.shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    !gh_hitarea_frame_resume_bound_001fdfd8(init,enemy->entry.b.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
  const gh_title_player_view *source=NULL;
  CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view&&
    death_half(body->bytes+0x46)==7&&word(body->bytes+0x4c)==powers[producer]&&
    !word(body->bytes+0x40)&&death_half(body->bytes+0x44)==programs[producer]&&word(body->bytes+0x60)==3);
  uint8_t producer_body[0x64];memcpy(producer_body,body->bytes,sizeof(producer_body));
  for(unsigned sequence=0;sequence<17;++sequence)for(unsigned phase=0;phase<2;++phase)for(unsigned test=0;test<36;++test){
   static const uint16_t sequence_flags[]={0x840,0x800,0x880,0x8c0,0,
    1,2,0x10,0x40,0x80,0x200,0x400,0x1000,0x2000,0x4000,0x8000,0xfed3};
   /* The fourth combination is a same-state orthogonal flag control,
    * not a claim that8C0 was observed on the authored replay clip. */
   /* The fifth case is the actual fresh t2883 Take: HP63/count3/SEQ0.
    * A zero SEQ is preserved, not rewritten as the earlier bit800 frame. */
   static const unsigned previous_hp[]={74,71,67,67,63},previous_count[]={0,1,2,2,3};
   const unsigned before_hp=sequence<5?previous_hp[sequence]:63,before_count=sequence<5?previous_count[sequence]:3;
   memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
   memcpy(body->bytes,producer_body,sizeof(producer_body));memcpy(init->heat,saved_heat,sizeof(saved_heat));
   memcpy(enemy->entry.b.save.bytes,saved_save,sizeof(saved_save));
   memcpy(enemy->entry.b.save.bytes+0x1c,&(uint16_t){1000},2);enemy->entry.b.save.bytes[0x1e]=enemy->entry.b.save.bytes[0x1f]=0;
   memset(enemy->entry.b.save.bytes+0x14,0,4);init->continue_count=0;
   enemy->entry.request=request;enemy->entry.b.work->room=room;
   enemy->entry.object.view.original_vtable214=actor_vtable;player->view.original_vtable214=player_vtable;
   memcpy(e+0x2f4,&(uint32_t){0x00011500},4);memcpy(e+0x548,&(uint32_t){(before_hp<<16)|74u},4);
   memset(e+0x54c,0,4);memcpy(e+0x3ac,&sequence_flags[sequence],2);memset(e+0x17ca,0,2);
   memcpy(e+0x16d0,&(uint32_t){0x04200202},4);memcpy(e+0x16d4,&(uint32_t){0x08000400},4);
   memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);memset(e+0x770,0,4);
   memset(e+0x16e8,0,8);memset(e+0x17a4,0,8);memcpy(e+0x17ac,&(uint32_t){74},4);
   e[0x17bf]=(uint8_t)(test==2||test==3?100:before_count);e[0x17c1]=0;
   memcpy(e+0x760,&(float){test==3?2.0f:.01f},4);memcpy(e+0x5a8,&(float){1},4);
   memcpy(e+0x17c4,&(uint32_t){1},4);memcpy(e+0x17c8,&(uint32_t){0x13572468},4);memset(e+0x17ca,0,2);
   if(!test){memcpy(e+0x17c4,&(uint32_t){UINT32_MAX},4);memset(e+0x17c8,0,2);}
   memcpy(p+0x2f4,&(uint32_t){0xb00u+(phase<<16)},4);memcpy(p+0x5e8,&skills[producer],4);memset(p+0x5fc,0,4);init->heat[0x10]=0;
   uint32_t seed=1,draw[6];gh_game_mt expected,states[6];
   for(;;++seed){CHECK(seed<10000);gh_game_mt_seed_0030f2b0(&expected,seed);
    for(unsigned i=0;i<6;++i){CHECK(!gh_game_mt_next_0030f348(&expected,&draw[i]));states[i]=expected;}
    if((test==1?(draw[1]&31u)==3:(draw[1]&31u)!=3)&&((test==2||test==3)?!(draw[3]&3u):1)&&
       ((test==1||test==2||test==3)||4u+(draw[2]&3u)>before_count+1u))break;
   }
   gh_game_mt_seed_0030f2b0(&init->random,seed);const gh_game_mt before=init->random;
   if(test==4)enemy->entry.b.work->room=0x101;if(test==5)memcpy(e+0x640,&(uint16_t){7},2);
   if(test==6)e[0x1650]=4;if(test==7)memcpy(e+0x16c4,&(uint32_t){6},4);
   if(test==8)enemy->entry.object.view.original_vtable214=0;if(test==9)memset(e+0x214,0,4);
   if(test==10)memcpy(body->bytes+0x4c,&(uint32_t){5},4);if(test==11)memcpy(body->bytes+0x40,&(uint32_t){1},4);
   if(test==12)memcpy(body->bytes+0x44,&(uint16_t){1},2);if(test==13)player->view.original_vtable214=0;
   if(test==14)enemy->entry.request.entry_number=7;if(test==15)memcpy(p+0x2f4,&(uint32_t){0x20b00},4);
   if(test==16)memset(body->bytes+0x44,0,2);if(test==17)memset(p+0x214,0,4);
   if(test==18)memcpy(e+0x16d0,&(uint32_t){0x04200206},4);if(test==19)enemy->entry.request.object_kind=0x201;
   if(test==21)memcpy(body->bytes+0x44,&(uint16_t){programs[producer]==100?10:100},2);
   if(test==22)enemy->entry.request.dependency_kind=0x203;if(test==23)memcpy(body->bytes+0x60,&(uint32_t){1},4);
   if(test==24)init->heat[0x10]=1;if(test==25)memcpy(p+0x5fc,&(uint32_t){1},4);
   if(test==26)memcpy(e+0x3ac,&(uint16_t){0x100},2);if(test==27)e[0x2f6]=2;if(test==28)memset(e+0x54a,0,2);
   if(test==29)e[0x2f7]=1;if(test==30)memcpy(e+0x2fe,&(uint16_t){0x201},2);if(test==31)memcpy(e+0x564,&(uint32_t){0x203},4);
   if(test>=32){
    static const uint16_t other_bits[]={4,8,0x20,0x100};
    const uint16_t forbidden=(uint16_t)(sequence_flags[sequence]|other_bits[test-32]);memcpy(e+0x3ac,&forbidden,2);
   }
   opening_counter_sound cue={.model=enemy->motion.motion.b.model,.actor=&enemy->entry.object.view};
   enemy->motion.motion.b.sound=opening_counter_cue;enemy->motion.motion.b.sound_context=&cue;
   gh_enemy202_hit_call call={0};const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,test==20?1:2,&pc);
   /* Changing room, home mode or the later player phase preserves the
    * registered published Take. These cases now run the same real CAC8,
    * CD00 and D140 draws and completion checks as the ordinary controls. */
   if(test==20){
    CHECK(!status&&!pc&&call.phase==5&&call.reacted&&!cue.attempts&&word(e+0x2f4)==1&&
      death_half(e+0x54a)==before_hp-powers[producer]&&!memcmp(&states[1],&init->random,sizeof(before)));continue;
   }
   if(test>=4&&test!=4&&test!=7&&test!=15){CHECK(status&&!call.phase&&!cue.attempts&&!memcmp(&before,&init->random,sizeof(before)));continue;}
   if(test==2){
    CHECK(status&&pc==0x2cba48&&enemy->d140_invocation&&call.counter.phase==1&&
      call.counter.owner==&enemy->entry&&call.counter.rank==2&&cue.attempts==1&&word(e+0x2f4)==0x01006900&&
      death_half(e+0x54a)==before_hp&&word(e+0x173c)>=0x41f00000&&word(e+0x173c)<0x42080000&&
      word(e+0x17c4)==1&&death_half(e+0x17c8)==0x2468&&e[0x17bf]==100&&
      !memcmp(&states[4],&init->random,sizeof(before)));
    const uint32_t timer=word(e+0x173c);uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));
    CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc)&&!pc&&call.phase==5&&!call.reacted&&
      !enemy->d140_invocation&&cue.attempts==2&&death_half(e+0x54a)==before_hp&&
      word(e+0x173c)==timer&&word(e+0x17c4)==UINT32_MAX&&
      !death_half(e+0x17c8)&&e[0x17bf]==draw[5]%3u&&!memcmp(heat,init->heat,sizeof(heat))&&
      !memcmp(&states[5],&init->random,sizeof(before)));
   }else{
    if(status)fprintf(stderr,"stamp8Square producer%u phase%u seq%04X case%u status%d pc%08X cursor%u\n",producer,phase,sequence_flags[sequence],test,status,pc,call.phase);
    CHECK(!status&&!pc&&call.phase==5&&!cue.attempts&&call.reacted==(test!=1)&&
      death_half(e+0x54a)==(test==1?before_hp:before_hp-powers[producer])&&
      !memcmp(&states[test==1?1:test==3?3:2],&init->random,sizeof(before)));
    if(test==1)CHECK(word(e+0x2f4)==0x00000a00&&word(e+0x17c4)==UINT32_MAX&&!death_half(e+0x17c8)&&e[0x17bf]==before_count);
   }
   const gh_game_mt complete=init->random;const uint32_t hp=word(e+0x548),state=word(e+0x2f4),damage=word(e+0x17a4);
   CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc)&&word(e+0x548)==hp&&
     word(e+0x2f4)==state&&word(e+0x17a4)==damage&&damage==powers[producer]&&!memcmp(&complete,&init->random,sizeof(complete)));
   if(!test){
    /* The same original branch mask must reject at the retained post-Take
     * boundary without changing HP, score, stun, RNG or repeated-call state. */
    static const uint16_t unsupported[]={4,8,0x20,0x100};
    for(unsigned bit=0;bit<4;++bit){
     const uint16_t blocked=(uint16_t)(sequence_flags[sequence]|unsupported[bit]);
     memcpy(e+0x3ac,&blocked,2);
     uint8_t retained[0x1944];memcpy(retained,e,sizeof(retained));
     for(unsigned retry=0;retry<2;++retry)
      CHECK(gh_enemy202_hit_stun_0028ed28(enemy,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x208f34&&
       !memcmp(retained,e,sizeof(retained))&&!memcmp(&complete,&init->random,sizeof(complete)));
    }
    memcpy(e+0x3ac,&sequence_flags[sequence],2);
   }
   if(!test&&(sequence<5||sequence==16)){
    /* Bound impact allocations in this shared real-resource fixture. The
     * original four values, actual zero and all orthogonal bits together
     * exercise the retained suffix; every vector above exercises the Take.
     * Resume the real208BE0 caller at its retained Take result. Score4 at
     * rank2 is +4; Give7 adds10stun without RNG, then271518 uses3MT. */
    const size_t rank_table=0x3bf160-0xff000;
    CHECK(rank_table+8<=lb->boot_elf_size&&word((const uint8_t*)lb->boot_elf+rank_table)==1000&&
      word((const uint8_t*)lb->boot_elf+rank_table+4)==3000);
    memset(e+0x5b4,0,8);CHECK((int32_t)word(init->enemies+0x514)<=0);
    gh_enemy202_move post={.stage=2,.damage=call};
    gh_actor_motion_status suffix=gh_enemy202_move_00208be0(&post,enemy,&player->view,lb->boot_elf,lb->boot_elf_size);
    if(suffix!=GH_ACTOR_MOTION_UNSUPPORTED||post.frontier!=0x306838)
     fprintf(stderr,"stamp8post producer%u phase%u status%d pc%08X cursor%u\n",producer,phase,suffix,post.frontier,post.damage.phase);
    CHECK(suffix==GH_ACTOR_MOTION_UNSUPPORTED&&post.frontier==0x306838&&post.damage.phase==10&&
      death_half(enemy->entry.b.save.bytes+0x1c)==1004&&word(e+0x5b4)==10&&word(e+0x5b8)==0x42b40000&&
      post.damage.impact.bank==0x58&&post.damage.impact.index==0x10&&
      !memcmp(&states[5],&init->random,sizeof(complete)));
    const gh_enemy202_impact_request impact=post.damage.impact;
    CHECK(gh_enemy202_move_00208be0(&post,enemy,&player->view,lb->boot_elf,lb->boot_elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
      post.frontier==0x306838&&!memcmp(&states[5],&init->random,sizeof(complete))&&
      death_half(enemy->entry.b.save.bytes+0x1c)==1004&&word(e+0x5b4)==10&&!memcmp(&impact,&post.damage.impact,sizeof(impact)));
    stamp8_post_sound heard={.model=enemy->motion.motion.b.model,.actor=&enemy->entry.object.view,.program=programs[producer]};
    enemy->motion.motion.b.sound=stamp8_post_sound_pause;enemy->motion.motion.b.sound_context=&heard;
    CHECK(!gh_enemy202_move_bind_impact(&post,effects)&&
      gh_enemy202_move_00208be0(&post,enemy,&player->view,lb->boot_elf,lb->boot_elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
      post.frontier==0x2cba48&&post.damage.phase==11&&post.impact_create.complete&&heard.attempts==1);
    const uint32_t serial=post.impact_create.serial;const gh_game_mt after_fx=init->random;
    CHECK(gh_enemy202_move_00208be0(&post,enemy,&player->view,lb->boot_elf,lb->boot_elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
      post.frontier==0x2cba48&&heard.attempts==2&&post.impact_create.serial==serial&&
      death_half(enemy->entry.b.save.bytes+0x1c)==1004&&word(e+0x5b4)==10&&word(e+0x548)==hp&&
      !memcmp(&after_fx,&init->random,sizeof(complete))&&!memcmp(&impact,&post.damage.impact,sizeof(impact)));
   }
  }
 }
 enemy->entry.request=request;enemy->entry.b.work->room=room;enemy->entry.object.view.original_vtable214=actor_vtable;
 player->view.original_vtable214=player_vtable;enemy->motion.motion.b.sound=sound;enemy->motion.motion.b.sound_context=sound_context;
 CHECK(!gh_hitarea_object_set_active_001fd668(&give[4],0,&pc)&&
   !gh_hitarea_frame_resume_bound_001fdfd8(init,enemy->entry.b.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
 memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);memcpy(body->bytes,saved_body,sizeof(saved_body));
 memcpy(init->heat,saved_heat,sizeof(saved_heat));init->random=original;
 memcpy(enemy->entry.b.save.bytes,saved_save,sizeof(saved_save));init->continue_count=continues;
 for(unsigned i=0;i<5;++i)memcpy(give[i].bytes,saved_give[i],0x50);free(saved);free(saved_player);
 puts("PASS realfactory8 rank2 Square0/4/10/13 canonical collision ledger: ordinarySEQ mask12C=0 (17 orthogonal vectors) typedphase0/1,HP74count0/71count1/67count2/63count3,3MT ordinary,2MT CDfalse,4MT rear,6MT D140/cue retry,32 negatives per producer/phase/SEQ reject4originalbranchbits; real208BE0 score4/stun10(noMT)/impact3MT/58:10EST/body0:100or10 audio pause retries once;4originalbranchbits rejected without mutation on repeated post-Take");
 return 0;
}

static int check_opening_square_counter(gh_enemy_actor *enemy,gh_game_title_player *player,
 const gh_hitarea_object give[5],gh_hitarea_frame *ledger,const gh_hitarea_frame_bindings *lb,
 const uint8_t *elf,size_t elf_size)
{
 uint8_t *e=enemy->entry.object.view.bytes,*p=player->view.bytes;
 gh_hitarea_object *body=&enemy->hitareas.units[0];gh_game_init_state *init=enemy->entry.b.init;
 const gh_title_player_view *source=NULL;
 CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view&&
   body->bytes[0x46]==7&&word(body->bytes+0x4c)==3&&
   !word(body->bytes+0x40)&&death_half(body->bytes+0x44)==100);
 uint8_t *saved=malloc(enemy->entry.object.view.size),*saved_player=malloc(player->view.size);
 CHECK(saved&&saved_player);memcpy(saved,e,enemy->entry.object.view.size);memcpy(saved_player,p,player->view.size);
 uint8_t saved_body[0x64],saved_heat[sizeof(init->heat)];memcpy(saved_body,body->bytes,sizeof(saved_body));
 memcpy(saved_heat,init->heat,sizeof(saved_heat));const gh_game_mt original=init->random;
 const gh_enemy_request request=enemy->entry.request;const uint16_t room=enemy->entry.b.work->room;
 const uint8_t *boot_elf=enemy->entry.b.boot_elf;const size_t boot_bytes=enemy->entry.b.boot_elf_bytes;
 enemy->entry.b.boot_elf=elf;enemy->entry.b.boot_elf_bytes=elf_size;
 gh_actor_model *registered_model=&enemy->entry.initialize.model.model;
 gh_actor_model *saved_identity=registered_model->native_identity;
 const gh_enemy_entry *saved_registered_owner=registered_model->enemy_entry;
 const unsigned saved_published=enemy->entry.published;
 const uint32_t actor_vtable=enemy->entry.object.view.original_vtable214,player_vtable=player->view.original_vtable214;
 const gh_motion_sound_consumer sound=enemy->motion.motion.b.sound;void *sound_context=enemy->motion.motion.b.sound_context;
 uint8_t saved_give[5][0x50];for(unsigned i=0;i<5;++i)memcpy(saved_give[i],give[i].bytes,0x50);
 static const unsigned skills[]={0,4,10,13,1},powers[]={3,4,4,6},programs[]={100,100,100,10};
 for(unsigned producer=0;producer<4;++producer){
  /* Publish each supported producer through the actual Give, collision and
   * typed Take ledger. Only later negative tests corrupt their one field. */
  memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
  enemy->entry.b.work->room=room;uint32_t publish_pc=0;
  CHECK(!gh_hitarea_object_set_active_001fd668(&give[4],0,&publish_pc)&&
    !gh_hitarea_frame_resume_bound_001fdfd8(init,enemy->entry.b.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&publish_pc));
  p[0x3ac]=2;memcpy(p+0x1610,&(float){1},4);
  for(unsigned side=0;side<2;++side){
   memset(p+0x1660+side*4,0,4);memcpy(p+0x1668+side*4,&powers[producer],4);
   memcpy(p+0x1670+side*4,&(uint32_t){7},4);memset(p+0x1678+side*4,0,4);
   const uint16_t program=(uint16_t)programs[producer];memcpy(p+0x1680+side*2,&program,2);
  }
  CHECK(!gh_player_attack_hitarea_0010a438(&player->view,give,&publish_pc)&&
    !gh_collision_pairs_step_002b9d58(enemy->b.shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&publish_pc)&&
    !gh_hitarea_frame_resume_bound_001fdfd8(init,enemy->entry.b.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&publish_pc));
  CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view&&
    death_half(body->bytes+0x46)==7&&word(body->bytes+0x4c)==powers[producer]&&
    !word(body->bytes+0x40)&&death_half(body->bytes+0x44)==programs[producer]&&word(body->bytes+0x60)==3);
  uint8_t producer_body[0x64];memcpy(producer_body,body->bytes,sizeof(producer_body));
  /* A later input/animation update owns live skill and attack parameters.
   * Preserve the collision's Take snapshot while changing those live fields. */
 for(unsigned consumer=0;consumer<5;++consumer)
 for(unsigned player_phase=0;player_phase<2;++player_phase)for(unsigned test=0;test<26;++test){
  memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
  memcpy(body->bytes,producer_body,sizeof(producer_body));memcpy(init->heat,saved_heat,sizeof(saved_heat));
  registered_model->native_identity=saved_identity;registered_model->enemy_entry=saved_registered_owner;
  enemy->entry.published=(uint8_t)saved_published;
  enemy->entry.request=request;enemy->entry.b.work->room=room;
  enemy->entry.object.view.original_vtable214=actor_vtable;player->view.original_vtable214=player_vtable;
  memcpy(e+0x2f4,&(uint32_t){0x00011500},4);memcpy(e+0x54a,&(uint16_t){40},2);
  memcpy(e+0x54c,&(uint32_t){0},4);memcpy(e+0x3ac,&(uint16_t){0x800},2);
  memcpy(e+0x16d0,&(uint32_t){0x04200002},4);memcpy(e+0x16d4,&(uint32_t){0x08000400},4);
  memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);memset(e+0x770,0,4);
  e[0x17b9]=0;e[0x17ba]=e[0x17bb]=e[0x17bc]=e[0x17bd]=1;
  e[0x17bf]=test==3?0:100;e[0x17c1]=0;
  memcpy(e+0x760,&(float){(test==2||test==23)?2.0f:0.5f},4);
  memcpy(e+0x17c4,&(uint32_t){1},4);memcpy(e+0x17c8,&(uint16_t){10},2);
  const uint32_t player_state=0xb00u+(player_phase<<16);
  memcpy(p+0x2f4,&player_state,4);memcpy(p+0x5e8,&skills[consumer],4);memset(p+0x5fc,0,4);
  memset(p+0x1668,0x5a,8);memset(p+0x1680,0xa5,4);
  init->heat[0x10]=0;
  CHECK(!memcmp(body->bytes+0x40,producer_body+0x40,0x10));
  /* One selector1 probe precedes D140's threshold. Find deterministic
   * original MT streams for counter success/failure, without forcing RNG. */
  uint32_t seed=1,draws[5];gh_game_mt expected;
  for(;;++seed){gh_game_mt_seed_0030f2b0(&expected,seed);
   for(unsigned i=0;i<3;++i)CHECK(!gh_game_mt_next_0030f348(&expected,&draws[i]));
   if(((test==0||test==22)?(draws[2]&3u)!=0:(draws[2]&3u)==0))break;
  }
  gh_game_mt_seed_0030f2b0(&init->random,seed);
  if(test==4)enemy->entry.b.work->room=0x101;
  if(test==5)memcpy(e+0x640,&(uint16_t){18},2);
  if(test==6)e[0x1650]=1;
  if(test==7)enemy->entry.published=0;
  if(test==8)enemy->entry.object.view.original_vtable214=0;
  if(test==9)memcpy(e+0x564,&(uint32_t){0x2a2},4);
  if(test==10){const uint32_t wrong=5;memcpy(body->bytes+0x4c,&wrong,4);}
  if(test==11)memcpy(body->bytes+0x40,&(uint32_t){1},4);
  if(test==12)memcpy(body->bytes+0x44,&(uint16_t){1},2);
  if(test==13)player->view.original_vtable214=0;
  if(test==14)enemy->entry.request.entry_number=18;
  if(test==15)memcpy(p+0x2fe,&(uint16_t){0x101},2);
  if(test==16)memset(body->bytes+0x44,0,2);
  if(test==17)memcpy(body->bytes+0x60,&(uint32_t){1},4);
  if(test==18)registered_model->enemy_entry=NULL;
  if(test==19)enemy->entry.request.object_kind=0x201;
  if(test==21){const uint16_t wrong=(uint16_t)(programs[producer]==100?10:100);memcpy(body->bytes+0x44,&wrong,2);}
  /* Registered ownership binds the shared default timer/cue implementation,
   * including this different motion. A forged registration stays unbound. */
  if(test>=4)memcpy(e+0x2f4,&(uint32_t){0x00010700},4);
  if(test==24)registered_model->native_identity=NULL;
  opening_counter_sound cue={.model=enemy->motion.motion.b.model,.actor=&enemy->entry.object.view};
  enemy->motion.motion.b.sound=opening_counter_cue;enemy->motion.motion.b.sound_context=&cue;
  gh_enemy202_hit_call call={0};uint32_t pc=0;
  gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,test==20?6u:1u,&pc);
  if(test>=4&&test<22&&test!=4){if(!status||cue.attempts)fprintf(stderr,"counter reject producer%u skill%u test%u status%d pc%08X cue%u\n",producer,consumer,test,status,pc,cue.attempts);CHECK(status&&!cue.attempts&&word(e+0x2f4)!=0x01006900u);continue;}
  if(test==24){
   CHECK(status&&pc==0x20d2a0&&call.phase==6&&!cue.attempts&&
     death_half(e+0x54a)==40-powers[producer]&&!memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&pc==0x20d2a0&&
     !memcmp(&expected,&init->random,sizeof(expected)));continue;
  }
  /* The registered room101 owner is now a valid cross-room counter. */
  if(test==1||test==4||test==25){
   CHECK(!gh_game_mt_next_0030f348(&expected,&draws[3]));
   CHECK(status&&pc==0x2cba48&&call.counter.phase==1&&
     call.counter.sound.model==cue.model&&call.counter.sound.actor==cue.actor&&cue.attempts==1&&
     word(e+0x2f4)==0x01006900u&&death_half(e+0x54a)==40&&
     word(e+0x173c)>=0x42200000u&&word(e+0x173c)<0x42300000u&&
     word(e+0x17c4)==1&&death_half(e+0x17c8)==10&&e[0x17bf]==100&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   const uint32_t paused_timer=word(e+0x173c);
   memcpy(p+0x5e8,&skills[(consumer+1)%5],4);
   CHECK(!gh_game_mt_next_0030f348(&expected,&draws[4]));
   CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&!pc&&
     call.phase==5&&cue.attempts==2&&death_half(e+0x54a)==40&&
     word(e+0x173c)==paused_timer&&
     word(e+0x17c4)==UINT32_MAX&&!death_half(e+0x17c8)&&e[0x17bf]==draws[4]%3u&&
     !memcmp(&expected,&init->random,sizeof(expected)));
  }else{
   if(test==3){gh_game_mt_seed_0030f2b0(&expected,seed);
    for(unsigned i=0;i<2;++i)CHECK(!gh_game_mt_next_0030f348(&expected,&draws[i]));}
   if(status)fprintf(stderr,"openingSquare counter%u status%d pc%08X phase%u state%08X HP%u\n",test,status,pc,call.phase,word(e+0x2f4),death_half(e+0x54a));
   CHECK(!status&&!pc&&call.phase==5&&call.reacted&&death_half(e+0x54a)==40-powers[producer]&&
     !cue.attempts&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
  const gh_game_mt complete=init->random;const uint32_t hp=word(e+0x548),state=word(e+0x2f4);
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&
    word(e+0x548)==hp&&word(e+0x2f4)==state&&!memcmp(&complete,&init->random,sizeof(complete)));
 }
 /* Distinct actual2351 path: a fresh Give during active69 skips D140.
  * Reuse each genuinely published producer ledger with controlled poses. */
 for(unsigned receiver_variant=0;receiver_variant<2;++receiver_variant)
 for(unsigned consumer=0;consumer<5;++consumer)
 for(unsigned player_phase=0;player_phase<2;++player_phase)for(unsigned retake=0;retake<21u;++retake){
  /* The historical opening profile has a separate nonregistered owner
   * contract on variant1; preserve the original negative-matrix scope. */
  if(receiver_variant&&retake>=12&&retake<=17)continue;
  memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
  memcpy(body->bytes,producer_body,sizeof(producer_body));memcpy(init->heat,saved_heat,sizeof(saved_heat));
  registered_model->native_identity=saved_identity;registered_model->enemy_entry=saved_registered_owner;
  enemy->entry.published=(uint8_t)saved_published;
  enemy->entry.request=request;enemy->entry.b.work->room=room;
  enemy->entry.object.view.original_vtable214=actor_vtable;player->view.original_vtable214=player_vtable;
  const uint32_t receiver_state=0x00016900u|(receiver_variant<<24);
  memcpy(e+0x2f4,&receiver_state,4);memcpy(e+0x54a,&(uint16_t){33},2);
  memcpy(e+0x54c,&(uint32_t){0},4);memcpy(e+0x3ac,&(uint16_t){0},2);
  memcpy(e+0x16d0,&(uint32_t){0x04202402},4);memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
  memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);memset(e+0x770,0,4);
  e[0x17b9]=0;e[0x17ba]=e[0x17bb]=e[0x17bc]=e[0x17bd]=1;e[0x17be]=0x5a;e[0x17bf]=2;
  memcpy(e+0x760,&(float){retake==3?2.0f:.1f},4);
  const uint32_t timer=retake==1?0:retake==10?3185923072u:1103237182u;
  memcpy(e+0x173c,&timer,4);memcpy(e+0x17c4,&(uint32_t){1},4);
  memcpy(e+0x17c8,&(uint16_t){0x2468},2);memset(e+0x104,0,4);
  memcpy(enemy->entry.object.view.alias_f0,(float[3]){0,0,0},12);
  memcpy(player->view.alias_f0,(float[3]){0,0,retake==2?-1.0f:1.0f},12);
  const uint32_t player_state=0xb00u+(player_phase<<16);
  memcpy(p+0x2f4,&player_state,4);memcpy(p+0x5e8,&skills[consumer],4);memset(p+0x5fc,0,4);
  memset(p+0x1668,0x5a,8);memset(p+0x1680,0xa5,4);
  init->heat[0x10]=0;gh_game_mt_seed_0030f2b0(&init->random,12);gh_game_mt expected=init->random;
  if(retake==4)memcpy(e+0x173c,&(uint32_t){0x7fc00000},4);
  if(retake==5){const uint16_t wrong=(uint16_t)(programs[producer]==100?10:100);memcpy(body->bytes+0x44,&wrong,2);}
  if(retake==6)memcpy(p+0x2f4,&(uint32_t){0x00020b00},4);
  if(retake==7)memcpy(e+0x16d0,&(uint32_t){0x04202406},4);
  if(retake==8)enemy->entry.request.object_kind=0x201;
  if(retake==12)registered_model->native_identity=NULL;
  if(retake==13)enemy->entry.published=0;
  if(retake==14)registered_model->enemy_entry=NULL;
  if(retake==15)enemy->entry.request.dependency_kind=0x200;
  if(retake==16)memcpy(e+0x2f4,&(uint32_t){0x00026900},4);
  if(retake==17)memcpy(e+0x2f4,&(uint32_t){0x02016900},4);
  if(retake==18){
   /* Actual8059: pose bit0200 and SEQ C0 accompany the same original
    * frontal2000 recovery. Neither is an excluded parent/SEQ bit. */
   memcpy(e+0x16d0,&(uint32_t){0x04202602},4);memcpy(e+0x3ac,&(uint16_t){0xc0},2);
  }
  if(retake==19)memcpy(e+0x3ac,&(uint16_t){4},2);
  if(retake==20)memcpy(e+0x16d4,&(uint32_t){0x08000040},4);
  const uint32_t expected_state=word(e+0x2f4);
  const uint32_t expected_behavior=word(e+0x16d0);
  opening_counter_sound cue={.model=enemy->motion.motion.b.model,.actor=&enemy->entry.object.view};
  enemy->motion.motion.b.sound=opening_counter_cue;enemy->motion.motion.b.sound_context=&cue;
  gh_enemy202_hit_call call={0};uint32_t pc=0;
  gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,retake==9?2u:1u,&pc);
  if((retake>=2&&retake<=5)||(retake>=8&&retake<=9)||(retake>=12&&retake<=15)||retake>=19){
   if(!status||cue.attempts||memcmp(&expected,&init->random,sizeof(expected)))
    fprintf(stderr,"COUNTER RETAKE reject producer%u variant%u consumer%u phase%u test%u status%u pc%08X cue%u MT%u/%u\n",
     producer,receiver_variant,consumer,player_phase,retake,status,pc,cue.attempts,init->random.index,expected.index);
   CHECK(status&&!cue.attempts&&!memcmp(&expected,&init->random,sizeof(expected))&&
     word(e+0x2f4)==expected_state&&death_half(e+0x54a)==33-powers[producer]);continue;
  }
  if(retake==1||retake==10){
   CHECK(!status&&!pc&&call.reacted&&call.phase==5&&word(e+0x2f4)==0x6f00&&
     death_half(e+0x54a)==33&&word(e+0x173c)==timer&&!cue.attempts&&
     !memcmp(&expected,&init->random,sizeof(expected)));
  }else{
   uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   if(status!=GH_ACTOR_MOTION_UNSUPPORTED||pc!=0x2cba48)fprintf(stderr,"counter69 retake skill%u phase%u status%d pc%08X state%08X\n",skills[consumer],player_phase,status,pc,word(e+0x2f4));
   CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x2cba48&&cue.attempts==1&&call.phase==33&&
     word(e+0x2f4)==0x01006900u&&death_half(e+0x54a)==33&&word(e+0x17ac)==33&&
     word(e+0x173c)==timer&&word(e+0x16d0)==expected_behavior&&word(e+0x16d4)==0x08000000u&&
     word(e+0x17c4)==1&&death_half(e+0x17c8)==0x2468&&death_half(e+0x17ca)==10&&
     word(e+0x17bc)==0x025a0101u&&word(e+0x54c)==0x40400000u&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   uint8_t heat_after[sizeof(init->heat)];memcpy(heat_after,init->heat,sizeof(heat_after));
   memcpy(p+0x5e8,&skills[(consumer+1)%5],4);
   /* A distinct adversarial pause case proves the retry does not repeat
    * the earlier HP write, even if a caller changes those fields meanwhile. */
   if(retake==11){memcpy(e+0x54a,&(uint16_t){32},2);memcpy(e+0x17ac,&(uint32_t){1},4);}
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&!pc&&
     call.phase==5&&!call.reacted&&cue.attempts==2&&death_half(e+0x54a)==(retake==11?32:33)&&
     word(e+0x17ac)==(retake==11?1u:33u)&&
     word(e+0x173c)==timer&&word(e+0x16d0)==expected_behavior&&word(e+0x16d4)==0x08000000u&&
     word(e+0x17c4)==UINT32_MAX&&word(e+0x17c8)==0x000a0000u&&
     (word(e+0x17bc)&0xffffffu)==0x5a0101u&&e[0x17bf]==draw%3u&&
     word(e+0x54c)==0x40400000u&&!word(e+0x1740)&&!word(e+0x17cc)&&
     !memcmp(heat_after,init->heat,sizeof(heat_after))&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
  const gh_game_mt complete=init->random;const uint32_t hp=word(e+0x548),state=word(e+0x2f4);
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&
    word(e+0x548)==hp&&word(e+0x2f4)==state&&!memcmp(&complete,&init->random,sizeof(complete)));
 }
 }
 registered_model->native_identity=saved_identity;registered_model->enemy_entry=saved_registered_owner;
 enemy->entry.published=(uint8_t)saved_published;
 enemy->motion.motion.b.sound=sound;enemy->motion.motion.b.sound_context=sound_context;
 memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
 memcpy(body->bytes,saved_body,sizeof(saved_body));memcpy(init->heat,saved_heat,sizeof(saved_heat));
 for(unsigned i=0;i<5;++i)memcpy(give[i].bytes,saved_give[i],0x50);
 init->random=original;enemy->entry.request=request;enemy->entry.b.work->room=room;
 enemy->entry.b.boot_elf=boot_elf;enemy->entry.b.boot_elf_bytes=boot_bytes;
 enemy->entry.object.view.original_vtable214=actor_vtable;player->view.original_vtable214=player_vtable;
 free(saved);free(saved_player);
 puts("PASS actual collision ledgers Square0/4/10/13 retained across five live skills and changed attack fields, program100/10 phases0+1: original HP37/36/34 or counter40,2/3/5 ordered MT, pause timer/cue/reset once and720 identity/power/program/phase/rank rejects");
 puts("PASS registered default counter owner across motion and five later skills, real cue pause+retry, HP restore, timer jitter and ordered MT; forged model/registration/request rejected");
 puts("PASS unbound counter continuation: mandatory second MT before support check; rear/failed roll completes ordinary Take; selected call retains frontier and retry MT exactly once");
 puts("PASS counter69 retained real Square ledgers:33HP restore before cue, exact timer1103237182/flags,1+1MT, half/byte reset widths, no replayed HP/Heat/MT after pause,0MT expired6F and strict identity/SEQ/geometry rejects across both variants");return 0;
}

static int check_registered_counter_retake(gh_enemy_actor *enemy,gh_game_title_player *player)
{
 uint8_t *e=enemy->entry.object.view.bytes,*p=player->view.bytes;
 gh_hitarea_object *body=&enemy->hitareas.units[0];gh_game_init_state *init=enemy->entry.b.init;
 const gh_title_player_view *source=NULL;
 CHECK(gh_enemy_entry_model_is_default_counter(&enemy->entry.initialize.model.model)&&
   !gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view&&
   death_half(body->bytes+0x46)==7&&word(body->bytes+0x4c)==4&&
   !word(body->bytes+0x40)&&death_half(body->bytes+0x44)==100&&word(body->bytes+0x60)==3);
 uint8_t *saved=malloc(enemy->entry.object.view.size),*saved_player=malloc(player->view.size);
 CHECK(saved&&saved_player);memcpy(saved,e,enemy->entry.object.view.size);memcpy(saved_player,p,player->view.size);
 uint8_t saved_body[0x64],saved_heat[sizeof(init->heat)];memcpy(saved_body,body->bytes,sizeof(saved_body));
 memcpy(saved_heat,init->heat,sizeof(saved_heat));const gh_game_mt saved_random=init->random;
 gh_actor_model *model=&enemy->entry.initialize.model.model,*identity=model->native_identity;
 const gh_motion_sound_consumer sound=enemy->motion.motion.b.sound;void *context=enemy->motion.motion.b.sound_context;
 for(unsigned receiver_variant=0;receiver_variant<2;++receiver_variant)
 for(unsigned test=0;test<24;++test){
  memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
  memcpy(body->bytes,saved_body,sizeof(saved_body));memcpy(init->heat,saved_heat,sizeof(saved_heat));
  model->native_identity=identity;init->heat[0x10]=0;
  memcpy(e+0x2f4,&(uint32_t){0x00016900u|(receiver_variant<<24)},4);memcpy(e+0x548,&(uint32_t){(37u<<16)|74u},4);
  memset(e+0x54c,0,4);memset(e+0x17ca,0,2);memcpy(e+0x3ac,&(uint16_t){0xc0},2);
  memcpy(e+0x16d0,&(uint32_t){0x04202402},4);memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
  memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);
  e[0x17b9]=e[0x17ba]=e[0x17bb]=e[0x17bc]=e[0x17bd]=1;e[0x17bf]=10;
  memcpy(e+0x760,&(uint32_t){0x3d383800},4);
  const uint32_t timer=test==1?0:test==2?0xbf800000:0x41c660b8;
  memcpy(e+0x173c,&timer,4);memset(e+0x104,0,4);
  memcpy(enemy->entry.object.view.alias_f0,(float[3]){0,0,0},12);
  memcpy(player->view.alias_f0,(float[3]){0,0,1},12);
  memcpy(p+0x2f4,&(uint32_t){0xb00},4);memcpy(p+0x5e8,&(uint32_t){10},4);memset(p+0x5fc,0,4);
  if(test==4)memcpy(player->view.alias_f0,(float[3]){0,0,-1},12);
  if(test==5)memcpy(e+0x760,&(float){2},4);
  if(test==6)memcpy(e+0x3ac,&(uint16_t){0x100},2);
  if(test==7)init->heat[0x10]=1;if(test==8)memcpy(p+0x5fc,&(uint32_t){1},4);
  if(test==9)e[0x17bc]=2;if(test==10)memcpy(e+0x16d0,&(uint32_t){0x04202406},4);
  if(test==11)memcpy(e+0x16d4,&(uint32_t){0x08000040},4);
  if(test==12)model->native_identity=NULL;if(test==13)memcpy(body->bytes+0x44,&(uint16_t){10},2);
  if(test==15)e[0x17bd]=2;if(test==16)memset(e+0x54a,0,2);
  if(test==17)memcpy(e+0x173c,&(uint32_t){0x7fc00000},4);
  if(test==18)memcpy(e+0x760,&(uint32_t){0x7fc00000},4);
  if(test==19)memcpy(p+0x2f4,&(uint32_t){0x03000600},4);
  if(test==20)memcpy(e+0x16d0,&(uint32_t){0x04202602},4);
  if(test==21)memcpy(e+0x3ac,&(uint16_t){4},2);
  const int rank2=test==14||test>=22;
  if(test==22)memcpy(e+0x3ac,&(uint16_t){0x100},2);
  if(test==23)e[0x17b9]=0;
  const unsigned rank=rank2?2:1;
  gh_game_mt_seed_0030f2b0(&init->random,77);gh_game_mt expected=init->random;
  opening_counter_sound cue={.model=enemy->motion.motion.b.model,.actor=&enemy->entry.object.view};
  enemy->motion.motion.b.sound=opening_counter_cue;enemy->motion.motion.b.sound_context=&cue;
  gh_enemy202_hit_call call={0};uint32_t pc=0;
  gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,rank,&pc);
  if(test>=4&&test!=10&&test!=19&&test!=20&&!(test==14&&receiver_variant)){
   if(!status||cue.attempts||memcmp(&expected,&init->random,sizeof(expected)))fprintf(stderr,"registered retake reject case%u status%d pc%08X cue%u RNG%u/%u\n",test,status,pc,cue.attempts,init->random.index,expected.index);
   CHECK(status&&!cue.attempts&&!memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player->view,rank,&pc)&&
     !cue.attempts&&!memcmp(&expected,&init->random,sizeof(expected)));continue;
  }
  if(test==1||test==2){
   CHECK(!status&&!pc&&call.phase==5&&call.reacted&&word(e+0x2f4)==0x6f00&&death_half(e+0x54a)==37&&
     word(e+0x173c)==timer&&!cue.attempts&&!memcmp(&expected,&init->random,sizeof(expected)));
  }else{
   uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(status&&pc==0x2cba48&&call.phase==(rank2?54:33)&&cue.attempts==1&&word(e+0x2f4)==0x01006900&&
     death_half(e+0x54a)==37&&word(e+0x17ac)==37&&word(e+0x173c)==timer&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   if(test==3){memcpy(e+0x54a,&(uint16_t){36},2);memcpy(e+0x17ac,&(uint32_t){1},4);}
   memcpy(p+0x5e8,&(uint32_t){0},4);CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,rank,&pc)&&!pc&&call.phase==5&&
     !call.reacted&&cue.attempts==2&&death_half(e+0x54a)==(test==3?36:37)&&
     word(e+0x173c)==timer&&word(e+0x17c4)==UINT32_MAX&&!death_half(e+0x17c8)&&
     e[0x17bf]==draw%3u&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
 }
 model->native_identity=identity;enemy->motion.motion.b.sound=sound;enemy->motion.motion.b.sound_context=context;
 memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
 memcpy(body->bytes,saved_body,sizeof(saved_body));memcpy(init->heat,saved_heat,sizeof(saved_heat));init->random=saved_random;
 free(saved);free(saved_player);
 puts("PASS registered EM00 counter69 re-Take actual7/4/100, published owner vs later skill10/0, HP33->37 before cue, exact173C41C660B8 retained,1+1MT, paused HP not restored twice, zero/negative timer6F without MT;rank-two active MD0 and stale selector/sequence checks");return 0;
}

static int check_registered_counter_move(gh_enemy_actor *enemy,gh_game_title_player *player,
 const uint8_t *elf,size_t elf_size,const gh_object_opacity_environment *opacity,
 const gh_scene_nearcheck *navigation)
{
 gh_actor_model *model=&enemy->entry.initialize.model.model;
 gh_actor_motion saved_motion=enemy->motion.motion;
 uint8_t *e=enemy->entry.object.view.bytes,*p=player->view.bytes;
 const int em0a=gh_actor_motion_registered_em0a_resource(&saved_motion.b);
 CHECK(em0a||gh_enemy_entry_model_is_default_counter(model));
 uint8_t *saved=malloc(enemy->entry.object.view.size),*parts=malloc(model->part_count*0x220);
 CHECK(saved&&parts);memcpy(saved,e,enemy->entry.object.view.size);
 for(unsigned i=0;i<model->part_count;++i)memcpy(parts+i*0x220,model->parts[i].bytes,0x220);
 const gh_game_mt saved_random=enemy->entry.b.init->random;
 gh_actor_model *identity=model->native_identity;model->native_identity=NULL;
 CHECK(!(em0a?gh_actor_motion_registered_em0a_resource(&enemy->motion.motion.b):
     gh_enemy_entry_model_is_default_counter(model)));model->native_identity=identity;
 const uint8_t extent_known=enemy->entry.resource.file_extent_known;
 const size_t extent=enemy->entry.resource.file_extent;
 enemy->entry.resource.file_extent_known=0;
 CHECK(!(em0a?gh_actor_motion_registered_em0a_resource(&enemy->motion.motion.b):
     gh_enemy_entry_model_is_default_counter(model)));
 enemy->entry.resource.file_extent_known=extent_known;
 enemy->entry.resource.file_extent=enemy->entry.resource.size+1;
 CHECK(!(em0a?gh_actor_motion_registered_em0a_resource(&enemy->motion.motion.b):
     gh_enemy_entry_model_is_default_counter(model)));enemy->entry.resource.file_extent=extent;
 for(unsigned variant=em0a?0:1;variant<2;++variant)
 for(unsigned mirror=0;mirror<2;++mirror)for(unsigned entry_phase=0;entry_phase<=2;entry_phase+=2){
  memcpy(e,saved,enemy->entry.object.view.size);enemy->motion.motion=saved_motion;
  for(unsigned i=0;i<model->part_count;++i)memcpy(model->parts[i].bytes,parts+i*0x220,0x220);
  memcpy(e+0x2f4,&(uint32_t){0x6900u|(variant<<24)|(entry_phase<<16)},4);e[0x17c3]=(uint8_t)mirror;
  if(mirror){
   const gh_actor_motion_bindings *binding=&enemy->motion.motion.b;
   const size_t row=em0a?(entry_phase?0xb7c:0xb74):entry_phase?0x3a4:0x39c;
   const size_t motion=word(enemy->entry.resource.bytes+row),candidate=word(enemy->entry.resource.bytes+row+4);
   CHECK(gh_actor_motion_parameters_supported(binding,motion,candidate,0,entry_phase?10:3,2));
   /* MD0's common skeleton backend accepts caller-selected blend and a
    * non-SEQ candidate; AI/row selection remains the counter caller's job. */
   const int md0=enemy->entry.initialize.model.occurrence==0;
   if(!em0a){CHECK(gh_actor_motion_parameters_supported(binding,motion,candidate+4,0,entry_phase?10:3,2)==md0&&
     gh_actor_motion_parameters_supported(binding,motion,candidate,0,entry_phase?3:10,2)==md0&&
     !gh_actor_motion_parameters_supported(binding,motion,candidate,0x3f800000,entry_phase?10:3,2));
   e[0x17c3]=0;CHECK(gh_actor_motion_parameters_supported(binding,motion,candidate,0,entry_phase?10:3,2)==md0);}
   e[0x17c3]=1;
  }
  /* These are valid original component inputs, not edits to a live replay.
   * No held weapon or override/hazard is invented for this ordinary owner. */
  CHECK(!word(e+0x6f0)&&!word(e+0x708));
  if(em0a){
   /* These explicit component inputs keep the unrelated far-attack
    * cooldown closed while the complete original counter returns. */
   memcpy(e+0x16e0,&(uint32_t){300},4);memset(e+0x173c,0,4);
   memset(e+0x1734,0,4);memcpy(e+0x618,&(uint32_t){0x43c80000},4);
  }
  memcpy(p+0x630,player->view.alias_f0,12);
  gh_game_mt_seed_0030f2b0(&enemy->entry.b.init->random,77);
  gh_game_mt counter_random=enemy->entry.b.init->random;uint32_t counter_draw;
  if(!entry_phase)CHECK(!gh_game_mt_next_0030f348(&counter_random,&counter_draw)&&
    !gh_game_mt_next_0030f348(&counter_random,&counter_draw));
  unsigned frames=0,opening=0,exit=0;const uint32_t hp=word(e+0x548);
  for(;frames<160&&death_half(e+0x2f4)==0x6900;++frames){
   gh_enemy202_move move={0};
   CHECK(!gh_enemy202_move_bind_opacity(&move,opacity)&&
     !gh_enemy202_move_bind_navigation(&move,navigation)&&
     !gh_enemy202_move_bind_player_aux_698(&move,NULL));
   move.stage=3;
   gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
   if(status){fprintf(stderr,"registered counter Move mirror%u entry%u frame%u pc%08X stage%u cursor%u mode%08X motion%zx seq%zx flags%u\n",
     mirror,entry_phase,frames,move.frontier,move.stage,move.substate67_stage,word(e+0x2f4),
     enemy->motion.motion.motion.offset,enemy->motion.motion.sequence_offset,enemy->motion.motion.flags);}
   CHECK(!status&&!move.frontier&&move.original_returned&&word(e+0x548)==hp);
   if(move.substate67_motion.active){
    const size_t row=em0a?(move.substate67_motion.blend_frames==3?0xb74:0xb7c):
        move.substate67_motion.blend_frames==3?0x39c:0x3a4;
    CHECK(move.substate67_motion.start_frame_bits==0&&move.substate67_motion.release_previous&&
      move.substate67_motion.flags==(mirror?2u:0u)&&
      move.substate67_motion.motion_offset==word(enemy->entry.resource.bytes+row)&&
      move.substate67_motion.candidate_offset==word(enemy->entry.resource.bytes+row+4));
    if(move.substate67_motion.blend_frames==3)++opening;else ++exit;
   }
  }
  CHECK(frames&&frames<160&&death_half(e+0x2f4)!=0x6900);
  CHECK(entry_phase?exit>0:opening>0);
  if(em0a)CHECK(!memcmp(&counter_random,&enemy->entry.b.init->random,sizeof(counter_random)));
  fprintf(stderr,"registered counter Move complete mirror%u entry%u frames%u opening%u exit%u mode%08X RNG%u\n",
    mirror,entry_phase,frames,opening,exit,word(e+0x2f4),enemy->entry.b.init->random.index);
 }
 /* The two unported original weapon cleanup calls remain strict and
  * resumable after the real bind/two draws; no synthetic release succeeds. */
 for(unsigned which=0;which<2;++which){
  memcpy(e,saved,enemy->entry.object.view.size);enemy->motion.motion=saved_motion;
  for(unsigned i=0;i<model->part_count;++i)memcpy(model->parts[i].bytes,parts+i*0x220,0x220);
  memcpy(e+0x2f4,&(uint32_t){0x01006900},4);e[0x17c3]=0;
  memcpy(e+(which?0x708:0x6f0),&(uint32_t){1},4);
  gh_game_mt_seed_0030f2b0(&enemy->entry.b.init->random,77);
  gh_game_mt expected=enemy->entry.b.init->random;uint32_t draw;
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw));
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x23afd8};
  const int retained_gate=enemy->entry.request.entry_number==2&&enemy->entry.request.appearance==5;
  const uint32_t frontier=em0a&&!retained_gate&&!which?0x23afd8:which?0x1d05c0:0x1d04d0;
  if(frontier==0x23afd8)expected=enemy->entry.b.init->random;
  CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&move.frontier==frontier&&
    !memcmp(&expected,&enemy->entry.b.init->random,sizeof(expected)));
  CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&move.frontier==frontier&&
    !memcmp(&expected,&enemy->entry.b.init->random,sizeof(expected)));
 }
 memcpy(e,saved,enemy->entry.object.view.size);enemy->motion.motion=saved_motion;
 for(unsigned i=0;i<model->part_count;++i)memcpy(model->parts[i].bytes,parts+i*0x220,0x220);
 enemy->entry.b.init->random=saved_random;free(saved);free(parts);
 printf("PASS actual registered counter owner: full69 opening/turn/sample/root impulse/timer/exit decision, canonical%s rows, variants%s+mirror0/2 and original release/HP ownership\n",
    em0a?"B74+B7C":"39C+3A4",em0a?"0/1":"1");return 0;
}

/* Exercise the second real species/owner, not a forged stamp on EM02. */
typedef struct {const gh_actor_model *model;const gh_title_player_view *actor;unsigned count;} em03_reaction_pause;
static gh_actor_motion_status pause_em03_reaction(void *opaque,const gh_motion_sound_request *r,
 uint32_t *handle,uint32_t *frontier)
{
 em03_reaction_pause *p=opaque;(void)handle;
 if(r->model!=p->model||!r->actor||r->actor->bytes!=p->actor->bytes)return GH_ACTOR_MOTION_ARGUMENT;
 if(r->bank!=1){fprintf(stderr,"EM03 authored SEQ cue bank%d program%d\n",r->bank,r->program);*handle=0;*frontier=0;return GH_ACTOR_MOTION_OK;}
 p->count++;if(p->count<=2){*frontier=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 *handle=0;*frontier=0;return GH_ACTOR_MOTION_OK;
}

/* Reuse a real registered EM03 and its published PL00 Take in other rooms.
 * The actual R101 EMS owner is independently exercised by the CPU replay. */
static int check_registered_timer_material(gh_enemy_actor *enemy,const void *elf,size_t elf_size)
{
 gh_enemy_entry *entry=&enemy->entry;uint8_t *a=entry->object.view.bytes;
 const uint32_t dependency=word(a+0x564);
 CHECK(dependency==entry->request.dependency_kind&&gh_enemy_entry_model_is_registered(&entry->initialize.model.model)&&enemy->nodes.stage>=2);
 uint8_t saved[GH_EM202_BYTES];memcpy(saved,a,sizeof(saved));
 uint8_t tint[3][16];unsigned present=0;
 for(unsigned i=0;i<3;++i){
  const gh_player_mesh_reference *ref=&enemy->nodes.nodes[6+i];
  if(!ref->bytes)continue;
  const uint8_t *resolved=NULL;size_t mesh=0;
  CHECK(ref->owner==&entry->initialize.model.model&&
   !gh_actor_model_node_at(ref->owner,(unsigned)ref->mesh_index,&resolved,&mesh)&&
   resolved==ref->bytes&&mesh==ref->mesh_index);
  memcpy(tint[i],ref->bytes+0x3a0,16);++present;
 }
 const gh_game_mt random=entry->b.init->random;
 for(unsigned override=0;override<2;++override){
  memcpy(a,saved,sizeof(saved));memcpy(a+0x16ec,&(uint32_t){UINT32_MAX},4);
  memcpy(a+0x16f0,&(uint32_t){0x3ecccccd},4); /* .4 -> .5, visible interpolation */
  const uint32_t flags=(word(a+0x16d0)&~0x40800u)|(override?0x40000u:0);memcpy(a+0x16d0,&flags,4);
  uint8_t expected[GH_EM202_BYTES];memcpy(expected,a,sizeof(expected));
  memcpy(expected+0x16f0,&(uint32_t){0x3f000000},4);
  gh_enemy202_move move={.runtime={entry,&enemy->b,&enemy->nodes,&enemy->hitareas,
   &enemy->motion.motion,&enemy->timers},.elf=elf,.elf_bytes=elf_size};
  if(!override&&present==3){
   /* The second cached node is an unbound host reference. The first
    * write and the original fade remain committed while it is repaired. */
   gh_enemy_node_cache nodes=enemy->nodes;
   nodes.nodes[7].owner=NULL;move.runtime.nodes=&nodes;
   CHECK(gh_enemy_timer_effect_00268788(&move)==GH_ACTOR_MOTION_UNSUPPORTED&&
    move.frontier==0x268938&&move.timer_tint_node==1&&!memcmp(expected,a,sizeof(expected))&&
    word(nodes.nodes[6].bytes+0x3a0)==0x3f733333u&&
    !memcmp(nodes.nodes[7].bytes+0x3a0,tint[1],16)&&!memcmp(&random,&entry->b.init->random,sizeof(random)));
   move.runtime.nodes=&enemy->nodes;
  }
  CHECK(!gh_enemy_timer_effect_00268788(&move)&&!move.frontier&&
   !memcmp(expected,a,sizeof(expected))&&!memcmp(&random,&entry->b.init->random,sizeof(random)));
  for(unsigned i=0;i<3;++i){
   const gh_player_mesh_reference *ref=&enemy->nodes.nodes[6+i];if(!ref->bytes)continue;
   CHECK(word(ref->bytes+0x3a0)==(override?0x3f19999au:0x3f733333u)&&
    word(ref->bytes+0x3a4)==(override?0x3f19999au:0x3f400000u)&&
    word(ref->bytes+0x3a8)==(override?0x3f800000u:0x3f400000u)&&word(ref->bytes+0x3ac)==word(tint[i]+12));
  }
 }
 /* Exercise the 250/251 layout with genuine registered mesh references.
  * Alias an extra slot to the first group so a skipped or repeated write
  * cannot be hidden by three identical colours. */
 if(present==3)for(unsigned dep=0x250;dep<=0x251;++dep){
  gh_enemy_node_cache nodes=enemy->nodes;
  memset(nodes.nodes,0,6*sizeof(nodes.nodes[0]));
  nodes.nodes[0]=nodes.nodes[6];nodes.nodes[5]=nodes.nodes[7];
  memcpy(a,saved,sizeof(saved));memcpy(a+0x564,&dep,4);
  memset(a+0x1774,0,0x28);memcpy(a+0x16ec,&(uint32_t){UINT32_MAX},4);
  memcpy(a+0x16d0,&(uint32_t){0x40000u},4);memcpy(a+0x16f0,&(uint32_t){0x3ecccccd},4);
  gh_enemy202_move move={.runtime={entry,&enemy->b,&nodes,&enemy->hitareas,
   &enemy->motion.motion,&enemy->timers},.elf=elf,.elf_bytes=elf_size};
  nodes.nodes[0].owner=NULL;
  CHECK(gh_enemy_timer_effect_00268788(&move)==GH_ACTOR_MOTION_UNSUPPORTED&&
    move.frontier==0x2689f0&&move.timer_tint_node==3&&word(a+0x16f0)==0x3f000000&&
    word(nodes.nodes[6].bytes+0x3a0)==0x3f19999a);
  nodes.nodes[0]=nodes.nodes[6];nodes.nodes[5].owner=NULL;
  CHECK(gh_enemy_timer_effect_00268788(&move)==GH_ACTOR_MOTION_UNSUPPORTED&&
    move.frontier==0x268a70&&move.timer_tint_node==8&&
    word(nodes.nodes[6].bytes+0x3a0)==0x3f733333&&word(nodes.nodes[7].bytes+0x3a0)==0x3f19999a);
  nodes.nodes[5]=nodes.nodes[7];a[0x1798]=1;
  CHECK(gh_enemy_timer_effect_00268788(&move)==GH_ACTOR_MOTION_UNSUPPORTED&&
    move.frontier==0x268afc&&move.timer_tint_node==9);
  a[0x1798]=0;
  CHECK(!gh_enemy_timer_effect_00268788(&move)&&!move.frontier&&
    word(nodes.nodes[7].bytes+0x3a0)==0x3f733333&&word(nodes.nodes[8].bytes+0x3a0)==0x3f19999a&&
    word(a+0x16f0)==0x3f000000&&!memcmp(&random,&entry->b.init->random,sizeof(random)));
  for(unsigned i=0;i<3;++i)CHECK(word(nodes.nodes[6+i].bytes+0x3ac)==word(tint[i]+12));
 }
 for(unsigned i=0;i<3;++i)if(enemy->nodes.nodes[6+i].bytes)
  memcpy((uint8_t*)enemy->nodes.nodes[6+i].bytes+0x3a0,tint[i],16);
 memcpy(a,saved,sizeof(saved));
 printf("PASS actual registered%03X timer/material: %u real nodes, .5 RGB interpolation/40000 override, node alpha/full actor/fullMT exact\n",dependency,present);
 return 0;
}

static int check_registered_default_standing(gh_enemy_actor *enemy,gh_game_title_player *player,
 const uint8_t *elf,size_t elf_size,const gh_scene_nearcheck *navigation,
 const gh_object_opacity_environment *opacity)
{
 uint8_t *e=enemy->entry.object.view.bytes,*p=player->view.bytes;
 gh_actor_model *model=&enemy->entry.initialize.model.model;
 gh_game_init_state *init=enemy->entry.b.init;
 const gh_enemy_request request=enemy->entry.request;
 const gh_object_view resource=enemy->entry.resource;
 const gh_actor_motion motion=enemy->motion.motion;
 const gh_game_mt rng=init->random;const int16_t room=enemy->entry.b.work->room;
 uint8_t *saved=malloc(enemy->entry.object.view.size),*saved_player=malloc(player->view.size);
 uint8_t *parts=malloc(model->part_count*0x220);
 CHECK(saved&&saved_player&&parts&&request.dependency_kind==0x203);
 memcpy(saved,e,enemy->entry.object.view.size);memcpy(saved_player,p,player->view.size);
 for(unsigned j=0;j<model->part_count;++j)memcpy(parts+j*0x220,model->parts[j].bytes,0x220);
 gh_actor_model *identity=model->native_identity;
 const void *boot=enemy->entry.b.boot_elf;const size_t boot_bytes=enemy->entry.b.boot_elf_bytes;
 enemy->entry.b.boot_elf=elf;enemy->entry.b.boot_elf_bytes=elf_size;
 for(unsigned test=0;test<9;++test){
  memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
  for(unsigned j=0;j<model->part_count;++j)memcpy(model->parts[j].bytes,parts+j*0x220,0x220);
  enemy->entry.request=request;enemy->entry.resource=resource;enemy->motion.motion=motion;
  model->native_identity=identity;enemy->entry.b.work->room=test==1?0x105:0x101;
  memcpy(e+0x2f4,&(uint32_t){0x0101},4);memcpy(e+0x54a,&(uint16_t){56},2);
  memcpy(e+0x17b4,&(uint32_t){test>=7?12:6},4);memset(e+0x17cc,0,4);memset(e+0x6e4,0,12);
  memset(e+0x104,0,4);memcpy(enemy->entry.object.view.alias_f0,(float[3]){0,0,0},12);
  memcpy(player->view.alias_f0,(float[3]){0,0,test>=7?-1:1},12);
  e[0x17b9]=0;e[0x17ba]=e[0x17bb]=e[0x17bc]=e[0x17bd]=1;e[0x17c3]=0;
  if(test==2)model->native_identity=NULL;
  if(test==3)enemy->entry.request.dependency_flags=1;
  if(test==4)enemy->entry.resource.file_extent_known=0;
  if(test==5)e[0x17bc]=2;
  if(test==6)memcpy(e+0x6ec,&(uint32_t){1},4);
  if(test==8){
   memcpy(e+0x2f4,&(uint32_t){0x0701},4);memset(e+0x54a,0,2);
   memcpy(e+0x16d0,&(uint32_t){0x24200002},4);memcpy(e+0x16d4,&(uint32_t){0x08000001},4);
  }
  gh_game_mt_seed_0030f2b0(&init->random,123);const gh_game_mt before=init->random;
  em03_reaction_pause pause={model,&enemy->entry.object.view,0};
  enemy->motion.motion.b.sound=pause_em03_reaction;enemy->motion.motion.b.sound_context=&pause;
  gh_enemy202_move move={.stage=8,.dispatch_pc=0x24c0f0};
  CHECK(!gh_enemy202_move_bind_navigation(&move,navigation)&&!gh_enemy202_move_bind_opacity(&move,opacity));
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  if(test>=7)fprintf(stderr,"DEFAULT_TRIANGLE_REAR case%u status%u frontier%08X phase%u cue%u state%08X flags%04X call_stage%u call_flags%X release%u complete%u MT%u/%u\n",
   test,(unsigned)status,move.frontier,move.state1_phase,pause.count,word(e+0x2f4),death_half(e+0x434),
   move.substate67_motion.stage,move.substate67_motion.flags,move.substate67_motion.release_previous,
   move.substate67_motion.complete,init->random.index,before.index);
  if(test==8){
   CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2a8608&&move.state1_phase==8&&!pause.count&&
    move.substate67_motion.active&&move.substate67_motion.complete&&move.substate67_motion.release_previous&&
    !move.substate67_motion.start_frame_bits&&move.substate67_motion.blend_frames==5&&!move.substate67_motion.flags&&
    enemy->motion.motion.motion.offset==word(resource.bytes+0x5e0)&&enemy->motion.motion.sequence_offset==word(resource.bytes+0x5e4)&&
    !death_half(e+0x54a)&&!memcmp(&before,&init->random,sizeof(before)));
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
    move.frontier==0x2a8608&&move.state1_phase==8&&!pause.count&&!death_half(e+0x54a)&&
    !memcmp(&before,&init->random,sizeof(before)));continue;
  }
  if(test>=2&&test<7){CHECK(status&&move.frontier==0x24c0f0&&!pause.count&&
    !memcmp(&before,&init->random,sizeof(before)));continue;}
  CHECK(status&&move.frontier==0x2cba48&&move.state1_phase==(test>=7?31u:8u)&&pause.count==1);
  if(test>=7){
   CHECK(enemy->motion.motion.motion.offset==word(resource.bytes+0x540)&&enemy->motion.motion.sequence_offset==word(resource.bytes+0x544)&&
    move.substate67_motion.complete&&move.substate67_motion.release_previous==1&&move.substate67_motion.blend_frames==2&&
    !move.substate67_motion.start_frame_bits&&move.substate67_motion.flags==0x40u);
  }else CHECK(move.reaction_resource_offset==0x784||move.reaction_resource_offset==0x78c);
  const gh_game_mt paused=init->random;
  CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&
    move.frontier==0x2cba48&&!memcmp(&paused,&init->random,sizeof(paused)));
  status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  fprintf(stderr,"canonical standing test%u status%d pc%08X phase%u state%08X flags%04X MT%u\n",
    test,status,move.frontier,move.state1_phase,word(e+0x2f4),death_half(e+0x434),init->random.index);
  CHECK(!status&&
    !move.frontier&&e[0x2f6]==(test>=7?3:1)&&(test>=7||!death_half(e+0x434)));
  gh_game_mt expected=before;uint32_t draw;
  for(unsigned i=0;i<3;++i)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  CHECK(!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(death_half(e+0x54a)==56);
  if(test==7){
   gh_enemy202_move next={.stage=8,.dispatch_pc=0x24c0f0};
   CHECK(!gh_enemy202_move_bind_navigation(&next,navigation)&&!gh_enemy202_move_bind_opacity(&next,opacity));
   CHECK(!gh_enemy202_move_00208be0(&next,enemy,&player->view,elf,elf_size)&&!next.frontier&&e[0x2f6]==3&&
    !next.substate67_motion.active&&enemy->motion.motion.bound&&enemy->motion.motion.complete&&
    enemy->motion.motion.b.model==model&&model->motion_owner==&enemy->motion.motion&&
    enemy->motion.motion.b.resource==resource.bytes&&enemy->motion.motion.motion.offset==word(resource.bytes+0x540)&&
    enemy->motion.motion.sequence_offset==word(resource.bytes+0x544)&&death_half(e+0x54a)==56&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  }
 }
 memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
 for(unsigned j=0;j<model->part_count;++j)memcpy(model->parts[j].bytes,parts+j*0x220,0x220);
 enemy->entry.request=request;enemy->entry.resource=resource;enemy->motion.motion=motion;
 model->native_identity=identity;enemy->entry.b.work->room=room;init->random=rng;
 enemy->entry.b.boot_elf=boot;enemy->entry.b.boot_elf_bytes=boot_bytes;
 free(parts);free(saved);free(saved_player);return 0;
}

static int check_registered_em03_square(gh_enemy_actor *enemy,gh_game_title_player *player,
 const uint8_t *elf,size_t elf_size,const gh_scene_nearcheck *navigation,
 const gh_object_opacity_environment *opacity)
{
 uint8_t *e=enemy->entry.object.view.bytes,*p=player->view.bytes;
 gh_hitarea_object *body=&enemy->hitareas.units[0];gh_game_init_state *init=enemy->entry.b.init;
 gh_actor_model *model=&enemy->entry.initialize.model.model;
 CHECK(gh_enemy_entry_model_is_registered(model)&&word(e+0x564)==0x203);
 uint8_t *saved=malloc(enemy->entry.object.view.size),*saved_player=malloc(player->view.size);
 CHECK(saved&&saved_player);memcpy(saved,e,enemy->entry.object.view.size);memcpy(saved_player,p,player->view.size);
 uint8_t saved_body[0x64];memcpy(saved_body,body->bytes,sizeof(saved_body));
 const gh_game_mt rng=init->random;const gh_enemy_request request=enemy->entry.request;
 const void *saved_elf=enemy->entry.b.boot_elf;const size_t saved_elf_size=enemy->entry.b.boot_elf_bytes;
 enemy->entry.b.boot_elf=elf;enemy->entry.b.boot_elf_bytes=elf_size;
 const gh_object_view resource=enemy->entry.resource;const gh_actor_motion motion=enemy->motion.motion;
 gh_actor_model *identity=model->native_identity;const uint8_t parts_ready=model->parts_ready;
 const int16_t room=enemy->entry.b.work->room;const uint8_t heat=init->heat[0x10];
 uint8_t *parts=malloc(model->part_count*0x220);CHECK(parts);
 for(unsigned j=0;j<model->part_count;++j)memcpy(parts+j*0x220,model->parts[j].bytes,0x220);
 /* Stamp 19 has a real PL00 Take on the registered EM02 resource.
  * Issue an actual 23B968 motion, then vary only the incoming contract. */
 uint8_t before_heat[sizeof(init->heat)];
 memcpy(before_heat, init->heat, sizeof(before_heat));
 const gh_model_view before_script = model->script;
 /* Read the real standing, approach and melee SEQs. For 6A4
  * the hit must interrupt the active 8C0 interval, not the first sample. */
 static const struct {
   unsigned kind, row, mode, behavior, status, sample;
 } openings[] = {
     {0, 0x3cc, 0x6b00, 0x04008400, 0x08000000, 0},  {1, 0x3cc, 0x6b00, 0x04008400, 0x08000000, 0},
     {2, 0x3cc, 0x6b00, 0x04008400, 0x08000000, 0},  {3, 0x6b0, 0x1500, 0x04200002, 0x08000400, 0},
     {2, 0x648, 0x0000, 0x04000402, 0x08000000, 1},  {2, 0x7cc, 0x4b00, 0x04200002, 0x08000400, 0},
     {1, 0x6a4, 0x1500, 0x04200002, 0x08000400, 11}, {3, 0x6a4, 0x1500, 0x04200002, 0x08000400, 12}};
 for (unsigned sample = 0; sample < sizeof(openings) / sizeof(openings[0]); ++sample) {
   const unsigned kind = openings[sample].kind;
   const unsigned effects[] = {0x19, 0x2d, 8, 0x0f};
   const unsigned powers[] = {10, 2, 6, 25};
   const unsigned states[] = {0x101, 1, 0x801, 0x301};
   const unsigned effect = effects[kind], power = powers[kind];
   const unsigned row = openings[sample].row;
   const unsigned prior_trial = effect == 8 ? 29u : 13u;
   for (unsigned trial = 0; trial <= prior_trial + 1 + (effect == 0x19); ++trial) {
     /* Start each new strike with a different paid power. A stale
      * balance must fail before either the debit or the random draw. */
     const int prior = trial >= prior_trial;
     const int fatal = trial == prior_trial + 2;
     const unsigned previous_power = effect == 0x19 ? 2 : 10;
     const unsigned balance = fatal ? power - 1u : prior ? 74u - previous_power : 74u;
     for (unsigned j = 0; j < model->part_count; ++j)
       memcpy(model->parts[j].bytes, parts + j * 0x220, 0x220);
     memcpy(e, saved, enemy->entry.object.view.size);
     memcpy(p, saved_player, player->view.size);
     memcpy(body->bytes, saved_body, sizeof(saved_body));
     memcpy(init->heat, before_heat, sizeof(before_heat));
     init->random = rng;
     init->heat[0x10] = 0;
     enemy->entry.request = request;
     enemy->entry.resource = resource;
     enemy->motion.motion = motion;
     model->script = before_script;
     memcpy(e + 0x548, &(uint32_t){0x004a004a}, 4);
     memset(e + 0x54c, 0, 4);
     memset(e + 0x770, 0, 4);
     memcpy(e + 0x2f4, &openings[sample].mode, 4);
     memset(e + 0x3ac, 0, 2);
     memset(e + 0x1734, 0, 4);
     memset(e + 0x1740, 0, 4);
     memset(e + 0x17cc, 0, 4);
     memset(e + 0x17ac, 0, 12);
     memset(e + 0x17ca, 0, 2);
     e[0x17c3] = 0;
     e[0x17b8] = 0; /* No airborne escape lottery in this paid-hit contract. */
     e[0x17bf] = 0;
     e[0x17c1] = 0;
     e[0x17b9] = 0;
     e[0x17ba] = e[0x17bb] = e[0x17bc] = e[0x17bd] = 1;
     memcpy(e+0x16d0,&openings[sample].behavior,4);
     memcpy(e+0x16d4,&openings[sample].status,4);
     memcpy(e + 0x760, &(float){0.01f}, 4);
     memset(p + 0x5fc, 0, 4);
     memcpy(p + 0x2f4, &(uint32_t){0x10b00}, 4);
     memcpy(p + 0x5e8, &(uint32_t){effect == 0x0f ? 52 : effect == 8 ? 85 : kind ? 84 : 37}, 4);
     gh_actor_motion *m = &enemy->motion.motion;
     gh_actor_motion_call bind = {0};
     uint32_t pc = 0;
     int ended = 0;
     CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind, m, &m->b, word(resource.bytes + row),
                                                          word(resource.bytes + row + 4), 0, 10, 0, 1));
     CHECK(!gh_actor_motion_call_step_002a8578(&bind));
     e[0x2f6] = 1;
     for (unsigned i=0;i<=openings[sample].sample;i++)
        CHECK(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && !ended);
     if(row==0x6a4)CHECK(death_half(e+0x3ac)==0x8c0);
     memcpy(body->bytes + 0x44, &(uint32_t){(effect << 16) | 10u}, 4);
     memcpy(body->bytes + 0x4c, &power, 4);
     if (trial == 1)
       body->bytes[0x44]++;
     if (trial == 2)
       body->bytes[0x4c]++;
     if (trial == 3)
       m->sequence_offset++;
     if (trial == 4)
       m->original_call.release_previous = 0;
     if (trial == 5)
       enemy->entry.request.entry_number++;
     if (trial == 6)
       e[0x17bc] = 2;
     if (trial == 7)
       e[0x17ac] = 74;
     if (trial == 8)
       e[0x17b4] = 10;
     if (trial == 9)
       enemy->entry.resource.file_extent_known = 0;
     if (trial == 10)
       memcpy(e + 0x54a, &(uint16_t){power}, 2); /* Lethal is outside this admission. */
     if (trial == 11)
       memcpy(e + 0x6ec, &(uint32_t){1}, 4); /* Nonzero weapon handle. */
     if (!trial)
       memcpy(e + 0x16c4, &(uint32_t){1}, 4); /* Pursuit mode alone is unarmed. */
     if (trial == 12)
       m->sequence_time = NAN;
     gh_enemy202_hit_call call = {0};
     /* 20DB80 thresholds. Exercise both sides of every cutoff with
      * real MT streams after CAC8 and D140 have consumed their draws. */
     const int lottery = trial >= 13 && !prior;
     if (prior) {
       memcpy(e + 0x54a, &(uint16_t){(uint16_t)balance}, 2);
       memcpy(e + 0x17ac,
              &(uint32_t){fatal                  ? balance + previous_power
                          : trial == prior_trial ? 74u
                                                 : 73u},
              4);
       memcpy(e + 0x17b4, &previous_power, 4);
     }
     const int escape = lottery && ((trial - 13) & 1u);
     if (lottery) {
       const unsigned bucket = (trial - 13) / 2u;
       static const unsigned threshold[] = {1, 3, 7, 8, 3, 5, 8, 9};
       e[0x17b8] = (uint8_t)(1 + bucket / 4);
       e[0x1867] = (uint8_t)(bucket % 4);
       unsigned seed;
       for (seed = 1; seed < 1000; ++seed) {
         gh_game_mt_seed_0030f2b0(&init->random, seed);
         gh_game_mt preview = init->random;
         uint32_t value;
         for (unsigned j = 0; j < 3; j++)
           CHECK(!gh_game_mt_next_0030f348(&preview, &value));
         if (value % 10u == threshold[bucket] - (unsigned)escape)
           break;
       }
       CHECK(seed < 1000);
     }
     const gh_game_mt before = init->random;
     const uint32_t gauge = word(init->heat + 4);
     const gh_actor_motion_status hit = gh_enemy202_hit_0020a178(&call, enemy, &player->view, 1, &pc);
     if (fatal) {
       /* 20BB40 precedes every live selector. A resumed Take must keep
        * both the clamped debit and the untouched random stream. */
       for (unsigned attempt = 0; attempt < 2; ++attempt) {
         if (attempt)
           CHECK(!gh_enemy202_hit_0020a178(&call, enemy, &player->view, 1, &pc));
         CHECK(!hit && !pc && call.phase == 5 && call.reacted && call.effect == effect);
         CHECK(word(e + 0x2f4) == 0x301 && !death_half(e + 0x54a) && word(e + 0x17ac) == balance &&
               gh_enemy_paid_hit(e, power) && !memcmp(&before, &init->random, sizeof(before)));
       }
       CHECK(gh_enemy_unarmed_skill_entry(enemy, &player->view, effect, 0x301));
       e[0x17b4]++;
       CHECK(!gh_enemy_unarmed_skill_entry(enemy, &player->view, effect, 0x301));
       e[0x17b4]--;
     } else if (lottery) {
       gh_game_mt expected = before;
       uint32_t draw;
       for (unsigned j = 0; j < 3; ++j)
         CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
       CHECK(!hit && !pc && call.phase == 5 && call.effect == 8 && call.reacted == !escape);
       CHECK(!memcmp(&expected, &init->random, sizeof(expected)));
       CHECK(word(e + 0x2f4) == (escape ? 0x901u : 0x801u) && word(e + 0x17ac) == 74 &&
             word(e + 0x17b4) == 6 && death_half(e + 0x54a) == (escape ? 74 : 68) &&
             word(e + 0x54c) == (escape ? 0x40000000u : 0x40400000u));
       if (escape)
         CHECK(!e[0x1867] && word(e + 0x17c4) == UINT32_MAX && !death_half(e + 0x17c8));
     } else if (!trial || trial == prior_trial) {
       if (hit)
         fprintf(stderr, "opening Give%x failure pc%08x phase%u\n", effect, pc, call.phase);
       CHECK(!hit && !pc && call.phase == 5 && call.reacted && call.effect == effect);
       CHECK(word(e + 0x2f4) == states[kind] && word(e + 0x17ac) == balance &&
             word(e + 0x17b4) == power && death_half(e + 0x54a) == balance - power &&
             word(e + 0x54c) == (effect == 0x0f ? 0x41200000u : 0x40400000u));
       /* 20CAC8 consumes one selector draw. Give19 and Give08 advance the
     * D140 threshold, then roll the variable stun at 208E48. */
       gh_game_mt expected = before;
       uint32_t draw;
       CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
       if (!kind || effect == 8)
         CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
       CHECK(!memcmp(&expected, &init->random, sizeof(expected)) && e[0x17bf] == (effect == 8 || !kind));
       if(effect==0x2d){
         memcpy(e+0x5b4,&(uint32_t){100005u},4);memcpy(e+0x5b8,&(uint32_t){0x3f800000u},4);
       }
       const uint32_t prior_stun = word(e + 0x5b4);
       const uint32_t prior_decay = word(e + 0x5b8);
       CHECK(!gh_enemy202_hit_stun_0028ed28(enemy, &pc) && !pc);
       if(effect==0x2d)CHECK(word(e+0x5b8)==prior_decay);
       if (effect != 0x2d)
         CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
       CHECK(!memcmp(&expected, &init->random, sizeof(expected)));
       CHECK(word(e + 0x5b4) == prior_stun + (effect == 0x2d ? 0u : 15u << (draw & 1u)));
       if (effect == 0x2d)
         CHECK(word(init->heat + 4) == gauge);
     } else
       CHECK(hit == GH_ACTOR_MOTION_UNSUPPORTED && pc == 0x20a178 && !call.phase && !call.reacted &&
             death_half(e + 0x54a) == (trial == 10 ? power : balance) && !word(e + 0x54c) && !death_half(e + 0x17ca) &&
             word(init->heat + 4) == gauge && !memcmp(&before, &init->random, sizeof(before)));
   }
 }
 memcpy(init->heat, before_heat, sizeof(before_heat));
 init->random = rng;
 model->script = before_script;
 puts(
     "PASS opening Give19/2D/08/0F fresh, mixed-power and exhausted HP/reactions and post-Take MT/stun; stale motion, ledger, publisher, lethal and armed rejected");
 /* A fresh Give19 during the issued7C4 guard refreshes17AC to54,
  * then refunds the new debit. It must never resurrect the old64HP. */
 for (unsigned trial = 0; trial < 10; ++trial) {
   for (unsigned j = 0; j < model->part_count; ++j)
     memcpy(model->parts[j].bytes, parts + j * 0x220, 0x220);
   memcpy(e, saved, enemy->entry.object.view.size);
   memcpy(p, saved_player, player->view.size);
   memcpy(body->bytes, saved_body, sizeof(saved_body));
   memcpy(init->heat, before_heat, sizeof(before_heat));
   init->heat[0x10] = 0;
   init->random = rng;
   enemy->entry.request = request;
   enemy->entry.resource = resource;
   enemy->motion.motion = motion;
   model->script = before_script;
   model->native_identity = identity;
   model->parts_ready = parts_ready;
   enemy->entry.b.work->room = 0x100;
   memcpy(e + 0x548, &(uint32_t){0x0036004a}, 4); /* max74, live54 */
   memset(e + 0x54c, 0, 4);
   memset(e + 0x770, 0, 4);
   memset(e + 0x1734, 0, 4);
   memset(e + 0x1740, 0, 4);
   memset(e + 0x17cc, 0, 4);
   memcpy(e + 0x2f4, &(uint32_t){0x16900}, 4);
   memset(e + 0x3ac, 0, 2);
   memcpy(e + 0x17ac, &(uint32_t){64}, 4);
   memcpy(e + 0x17b4, &(uint32_t){10}, 4);
   memcpy(e + 0x173c, &(float){20.f}, 4);
   memcpy(e + 0x760, &(float){.01f}, 4);
   memcpy(e + 0x16d0, &(uint32_t){0x04202402}, 4);
   memcpy(e + 0x16d4, &(uint32_t){0x08000000}, 4);
   e[0x17b9] = 0;
   e[0x17ba] = e[0x17bb] = e[0x17bc] = e[0x17bd] = 1;
   e[0x17c3] = 0;
   e[0x17be] = 0x5a;
   e[0x17bf] = 2;
   memcpy(e + 0x17c4, &(uint32_t){1}, 4);
   memcpy(e + 0x17c8, &(uint32_t){0x000a2468}, 4);
   memset(p + 0x5fc, 0, 4);
   memcpy(p + 0x2f4, &(uint32_t){0x10b00}, 4);
   memcpy(p + 0x5e8, &(uint32_t){37}, 4);
   memset(e + 0x104, 0, 4);
   memcpy(enemy->entry.object.view.alias_f0, (float[3]){0, 0, 0}, 12);
   memcpy(player->view.alias_f0, (float[3]){0, 0, 1}, 12);
   gh_actor_motion *m = &enemy->motion.motion;
   gh_actor_motion_call bind = {0};
   uint32_t pc = 0;
   int ended = 0;
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind, m, &m->b, word(resource.bytes + 0x7c4),
                                                        word(resource.bytes + 0x7c8), 0, 3, 0, 1) &&
         !gh_actor_motion_call_step_002a8578(&bind));
   e[0x2f6] = 1;
   CHECK(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && !ended);
   memcpy(body->bytes + 0x44, &(uint32_t){0x19000a}, 4);
   memcpy(body->bytes + 0x4c, &(uint32_t){10}, 4);
   if (trial == 1)
     m->sequence_offset++;
   if (trial == 2)
     m->original_call.release_previous = 0;
   if (trial == 3)
     enemy->entry.request.entry_number++;
   if (trial == 4)
     body->bytes[0x44]++;
   if (trial == 5)
     body->bytes[0x4c]++;
   if (trial == 6)
     memcpy(e + 0x16c4, &(uint32_t){1}, 4);
   if (trial == 7)
     memcpy(e + 0x17b4, &(uint32_t){9}, 4);
   if (trial == 8)
     m->sequence_time = NAN;
   if (trial == 9)
     memcpy(p + 0x5fc, &(uint32_t){1}, 4);
   opening_counter_sound cue = {.model = model, .actor = &enemy->entry.object.view};
   m->b.sound = opening_counter_cue;
   m->b.sound_context = &cue;
   const gh_game_mt before = init->random;
   gh_game_mt expected = before;
   gh_enemy202_hit_call call = {0};
   const uint32_t gauge = word(init->heat + 4);
   gh_actor_motion_status status = gh_enemy202_hit_0020a178(&call, enemy, &player->view, 1, &pc);
   if (trial) {
     CHECK(status == GH_ACTOR_MOTION_UNSUPPORTED && pc == 0x20a178 && !call.phase && !call.reacted &&
           !cue.attempts && death_half(e + 0x54a) == 54 && !word(e + 0x54c) &&
           word(init->heat + 4) == gauge && !memcmp(&before, &init->random, sizeof(before)));
     continue;
   }
   uint32_t draw;
   CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
   CHECK(status == GH_ACTOR_MOTION_UNSUPPORTED && pc == 0x2cba48 && call.phase == 57 && !call.reacted &&
         call.effect == 0x19 && cue.attempts == 1 && word(e + 0x2f4) == 0x01006900 &&
         death_half(e + 0x54a) == 54 && word(e + 0x17ac) == 54 && word(e + 0x17b4) == 10 &&
         word(e + 0x173c) == 0x41a00000 && word(e + 0x17c4) == 1 && word(e + 0x17c8) == 0x000a2468 &&
         e[0x17bf] == 2 && word(e + 0x54c) == 0x40400000 &&
         !memcmp(&expected, &init->random, sizeof(expected)));
   uint8_t cue_heat[sizeof(init->heat)];
   memcpy(cue_heat, init->heat, sizeof(cue_heat));
   /* The paused callback must reject a damaged retained receipt without
   * repeating the selector draw, issuing sound or spending the reset draw. */
   memcpy(e + 0x17b4, &(uint32_t){9}, 4);
   CHECK(gh_enemy202_hit_0020a178(&call, enemy, &player->view, 1, &pc) == GH_ACTOR_MOTION_UNSUPPORTED &&
         pc == 0x274238 && cue.attempts == 1 && death_half(e + 0x54a) == 54 &&
         !memcmp(&expected, &init->random, sizeof(expected)));
   memcpy(e + 0x17b4, &(uint32_t){10}, 4);
   CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
   CHECK(!gh_enemy202_hit_0020a178(&call, enemy, &player->view, 1, &pc) && !pc && call.phase == 5 &&
         !call.reacted && call.effect == 0x19 && cue.attempts == 2 && death_half(e + 0x54a) == 54 &&
         word(e + 0x17ac) == 54 && word(e + 0x17b4) == 10 && word(e + 0x2f4) == 0x01006900 &&
         word(e + 0x173c) == 0x41a00000 && word(e + 0x17c4) == UINT32_MAX &&
         word(e + 0x17c8) == 0x000a0000 && e[0x17be] == 0x5a && e[0x17bf] == draw % 3u &&
         !memcmp(cue_heat, init->heat, sizeof(cue_heat)) &&
         !memcmp(&expected, &init->random, sizeof(expected)));
   CHECK(!gh_enemy202_hit_0020a178(&call, enemy, &player->view, 1, &pc) && cue.attempts == 2 &&
         death_half(e + 0x54a) == 54 && !memcmp(&expected, &init->random, sizeof(expected)));
 }
 memcpy(init->heat, before_heat, sizeof(before_heat));
 init->random = rng;
 model->script = before_script;
 puts(
     "PASS registered EM03 Give19 7C4 guard refresh/refund54, paused cue receipt, exact MT and stale contract rejection");
 for(unsigned amplified=0;amplified<2;++amplified)for(unsigned test=0;test<17;++test){
  for(unsigned j=0;j<model->part_count;++j)memcpy(model->parts[j].bytes,parts+j*0x220,0x220);
  memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
  memcpy(body->bytes,saved_body,sizeof(saved_body));enemy->entry.request=request;enemy->entry.resource=resource;
  enemy->motion.motion=motion;model->native_identity=identity;model->parts_ready=parts_ready;
  enemy->entry.b.work->room=test==1?0x105:0x101;init->heat[0x10]=0;
  memcpy(e+0x2f4,&(uint32_t){0x00014700},4);memcpy(e+0x54a,&(uint16_t){74},2);
  memset(e+0x54c,0,4);memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);
  memset(e+0x17cc,0,4);memcpy(e+0x3ac,&(uint16_t){amplified?0x0900:0x0800},2);
  memcpy(e+0x16d0,&(uint32_t){0x04200002},4);memcpy(e+0x16d4,&(uint32_t){0x08000400},4);
  memset(e+0x16e8,0,8);memcpy(e+0x760,&(float){0.01f},4);
  e[0x17b9]=0;e[0x17ba]=e[0x17bb]=e[0x17bc]=e[0x17bd]=1;e[0x17bf]=1;e[0x17c1]=0;
  memcpy(p+0x2f4,&(uint32_t){0x00010b00},4);memset(p+0x5fc,0,4);
  if(test==2)model->native_identity=NULL;
  if(test==3)enemy->entry.request.dependency_kind=0x202;
  if(test==4)enemy->entry.resource.file_extent_known=0;
  if(test==5)enemy->motion.motion.b.model=NULL;
  if(test==6)model->parts_ready=0;
  if(test==7)enemy->entry.request.entry_number++;
  if(test==8)e[0x17bc]=2;
  if(test==9)e[0x1650]=1;
  if(test==10)memcpy(e+0x6ec,&(uint32_t){1},4);
  if(test==11)e[0x17bd]=2;
  if(test==12||test==13||test>=15){
   /* Unit variation on the same real registered publisher and Take. The
    * actual R100 stamp11 factory/appearance5/home1 is replayed separately. */
   enemy->entry.b.work->room=0x100;
   enemy->entry.request.appearance=e[0x1650]=5;
   memcpy(e+0x16c4,&(uint32_t){test==12?1:6},4);
   memcpy(e+0x2f4,&(uint32_t){0x00011500},4);
   memcpy(e+0x16d0,&(uint32_t){0x24200002},4);
   memcpy(e+0x3ac,&(uint16_t){amplified?0x180:0x80},2);
   memcpy(e+0x760,&(uint32_t){1075828920},4);
   e[0x17bf]=2;
  }
  if(test==14)enemy->entry.request.appearance=5;
  if(test>=15){
   memcpy(e+0x2f4,&(uint32_t){0x1500},4);memset(e+0x3ac,0,2);
   memcpy(e+0x16d0,&(uint32_t){0x24202402},4);memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
   memcpy(e+0x173c,&(uint32_t){test==15?0:0xbf66ce80u},4);memset(e+0x760,0,4);memset(e+0x104,0,4);
   memcpy(enemy->entry.object.view.alias_f0,(float[3]){0,0,0},12);
   memcpy(player->view.alias_f0,(float[3]){0,0,1},12);
  }
  gh_game_mt_seed_0030f2b0(&init->random,123);gh_game_mt expected=init->random;
  gh_enemy202_hit_call call={0};uint32_t pc=0;
  gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc);
  if(test>=2&&test!=12&&test!=13&&test<15){CHECK(status&&pc==0x20a178&&call.phase==0&&death_half(e+0x54a)==74&&
    !memcmp(&expected,&init->random,sizeof(expected)));continue;}
  if(test>=15){
   fprintf(stderr,"EM03 expired window case%u status%d pc%08X phase%u reacted%u state%08X hp%u max%u timer%08X MT%u/%u\n",test,status,pc,call.phase,call.reacted,word(e+0x2f4),death_half(e+0x54a),death_half(e+0x548),word(e+0x173c),init->random.index,expected.index);
   CHECK(!status&&!pc&&call.phase==5&&call.reacted&&word(e+0x2f4)==0x6f00&&death_half(e+0x54a)==74&&
     !memcmp(&expected,&init->random,sizeof(expected))&&word(e+0x173c)==(test==15?0:0xbf66ce80u));
   CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&word(e+0x2f4)==0x6f00&&
     death_half(e+0x54a)==74&&!memcmp(&expected,&init->random,sizeof(expected)));continue;
  }
  uint32_t discarded;CHECK(!gh_game_mt_next_0030f348(&expected,&discarded));
  if(!amplified)CHECK(!gh_game_mt_next_0030f348(&expected,&discarded));
  fprintf(stderr,"registered EM03 Square test%u status%d pc%08X phase%u reacted%u state%08X hp%u mt%u expected%u power%u\n",test,status,pc,call.phase,call.reacted,word(e+0x2f4),death_half(e+0x54a),init->random.index,expected.index,word(body->bytes+0x4c));
  CHECK(!status&&!pc&&call.phase==5&&call.reacted&&death_half(e+0x54a)==(amplified?68:71)&&word(e+0x17b4)==(amplified?6u:3u)&&
    word(e+0x2f4)==(amplified?0x0101u:0x0001u)&&!memcmp(&expected,&init->random,sizeof(expected)));
  if(amplified){
   uint8_t after_heat[sizeof(init->heat)];memcpy(after_heat,init->heat,sizeof(after_heat));
   const gh_game_mt after_random=init->random;
   CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&!pc&&
    death_half(e+0x54a)==68&&word(e+0x17b4)==6&&word(e+0x2f4)==0x101u&&
    !memcmp(after_heat,init->heat,sizeof(after_heat))&&!memcmp(&after_random,&init->random,sizeof(after_random)));
  }
  if(!amplified&&(test==0||test==12||test==13)){
   if(test==13)e[0x2f6]=2;
   const unsigned expected_phase=test==13?32:8;
   em03_reaction_pause pause={model,&enemy->entry.object.view,0};
   enemy->motion.motion.b.sound=pause_em03_reaction;enemy->motion.motion.b.sound_context=&pause;
   /* Resume the actual observed SELECT_AI boundary, after Take postprocessing. */
   gh_enemy202_move move={.stage=8,.damage=call};CHECK(!gh_enemy202_move_bind_navigation(&move,navigation)&&
     !gh_enemy202_move_bind_opacity(&move,opacity));
   const gh_actor_motion_status first_reaction=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
   fprintf(stderr,"EM03 first reaction status%d pc%08X stage%u move%u count%u hp%u\n",first_reaction,move.frontier,move.state1_phase,move.stage,pause.count,death_half(e+0x54a));
   CHECK(first_reaction&&move.frontier==0x2cba48&&move.state1_phase==expected_phase&&pause.count==1&&move.substate67_motion.release_previous&&
     (test==13||(move.reaction_resource_offset==0x774||move.reaction_resource_offset==0x77c)));
   const uint8_t *row=enemy->entry.resource.bytes+(test==13?0x540:move.reaction_resource_offset);
   CHECK(enemy->motion.motion.motion.offset==word(row)&&enemy->motion.motion.sequence_offset==word(row+4));
   const gh_game_mt paused=init->random;const uint32_t hp=word(e+0x548);
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&
     move.frontier==0x2cba48&&move.state1_phase==expected_phase&&pause.count==2&&word(e+0x548)==hp&&
     !memcmp(&paused,&init->random,sizeof(paused)));
   const gh_actor_motion_status resumed=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
   fprintf(stderr,"EM03 sampler binding bound%u complete%u model%p work%p rate%g\n",enemy->motion.motion.bound,enemy->motion.motion.complete,(void*)enemy->motion.motion.b.model,(void*)enemy->motion.motion.b.work,*enemy->b.canonical_rate);
   fprintf(stderr,"EM03 resumed status%d pc%08X stage%u count%u flags%04X state%08X md%p flags%u blend%u\n",resumed,move.frontier,move.state1_phase,pause.count,death_half(e+0x434),word(e+0x2f4),(void*)model->script.bytes,enemy->motion.motion.flags,enemy->motion.motion.blend_frames);
   CHECK(!resumed&&!move.frontier&&pause.count>=3&&e[0x2f6]==(test==13?3:1)&&(death_half(e+0x434)&(test==13?0x40u:8u)));
   const gh_model_view script=model->script;const size_t sequence=enemy->motion.motion.sequence_offset;
   const uint32_t frame=word(e+0x430);const gh_game_mt sampled=init->random;
   for(unsigned bad=0;test==0&&bad<6;++bad){
    if(bad==0)model->native_identity=NULL;
    if(bad==1)enemy->motion.motion.sequence_offset++;
    if(bad==2)e[0x2f5]=1;
    if(bad==3)enemy->entry.resource.file_extent_known=0;
    if(bad==4)model->script.bytes++;
    if(bad==5)model->parts_ready=0;
    int ended=0;uint32_t sample_pc=0;
    CHECK(gh_actor_motion_step_00157c18(&enemy->motion.motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&sample_pc)&&
      sample_pc==0x157c18&&word(e+0x430)==frame&&!memcmp(&sampled,&init->random,sizeof(sampled)));
    model->native_identity=identity;enemy->motion.motion.sequence_offset=sequence;e[0x2f5]=0;
    enemy->entry.resource=resource;model->script=script;model->parts_ready=parts_ready;
   }
  }
 }
 /* Use the real OM361 factory, virtual Init and 26AB20 attachment, not a
  * fabricated held pointer. The constructor's authored stamp2 is only needed
  * while creating the weapon; contact keeps the original registered publisher. */
 gh_enemy_timers original_timers=enemy->timers,knife_timers={0};
 memcpy(e,saved,enemy->entry.object.view.size);enemy->entry.request=request;
 enemy->entry.request.entry_number=2;enemy->entry.request.appearance=0;
 memcpy(e+0x1644,&(uint32_t){1},4);
 const gh_actor_motion_status knife_status=gh_enemy_timers_with_weapon_00205ae4(&knife_timers,&enemy->nodes,enemy->b.numeric_policy,
   enemy->b.actors,enemy->b.weapon_scroll,&enemy->b.shapes);
 fprintf(stderr,"genuine knife factory status%d pc%08X stage%u nodes%u actors%p scroll%p\n",knife_status,knife_timers.frontier,knife_timers.stage,enemy->nodes.stage,(void*)enemy->b.actors,(void*)enemy->b.weapon_scroll);
 CHECK(knife_status==GH_ACTOR_MOTION_UNSUPPORTED&&knife_timers.frontier==0x2064fc&&knife_timers.stage==2);
 enemy->entry.request=request;enemy->timers=knife_timers;
 gh_enemy_weapon_init *knife=gh_enemy_timers_held_weapon_runtime(&enemy->timers);
 CHECK(knife&&knife->weapon->kind==0x361&&knife->attach_stage==5&&knife->parent_model==model);
 const gh_enemy_weapon_init knife_saved=*knife;const uint16_t knife_kind=knife->weapon->kind;
 for(unsigned test=0;test<6;++test){
  *knife=knife_saved;knife->weapon->kind=knife_kind;
  memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
  memcpy(body->bytes,saved_body,sizeof(saved_body));enemy->entry.request=request;
  enemy->entry.resource=resource;enemy->motion.motion=motion;model->native_identity=identity;
  enemy->entry.b.work->room=test==1?0x105:room;init->heat[0x10]=0;
  memcpy(e+0x2f4,&(uint32_t){0x00014700},4);memcpy(e+0x54a,&(uint16_t){74},2);
  memset(e+0x54c,0,4);memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);
  memset(e+0x17cc,0,4);memcpy(e+0x3ac,&(uint16_t){0x900},2);
  memcpy(e+0x16d0,&(uint32_t){0x04200002},4);memcpy(e+0x16d4,&(uint32_t){0x08000400},4);
  memset(e+0x16e8,0,8);memcpy(e+0x760,&(float){0.01f},4);
  e[0x17b9]=0;e[0x17ba]=e[0x17bb]=e[0x17bc]=e[0x17bd]=1;e[0x17bf]=1;e[0x17c1]=0;
  memcpy(p+0x2f4,&(uint32_t){0x10b00},4);memset(p+0x5fc,0,4);
  if(test==2)knife->parent=NULL;
  if(test==3)knife->model.external_parent=NULL;
  if(test==4)knife->attach_stage=4;
  if(test==5)knife->weapon->kind=0x363;
  gh_game_mt_seed_0030f2b0(&init->random,123);gh_game_mt expected=init->random;
  gh_enemy202_hit_call call={0};uint32_t pc=0;
  gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc);
  fprintf(stderr,"genuine OM361 amplified test%u status%d pc%08X hp%u state%08X MT%u\n",
    test,status,pc,death_half(e+0x54a),word(e+0x2f4),init->random.index);
  if(test>=2){CHECK(status&&pc==0x20a4e8&&death_half(e+0x54a)==74&&
    !memcmp(&expected,&init->random,sizeof(expected)));}
  else{uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!status&&!pc&&call.reacted&&death_half(e+0x54a)==68&&word(e+0x2f4)==0x101&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   const uint32_t stun=word(e+0x5b4);
   CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&!pc&&word(e+0x5b4)==stun+30&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   memcpy(e+0x17cc,&(float){1},4);
   CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&!pc&&word(e+0x5b4)==stun+30&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   const uint32_t manager=word(init->enemies+0x514),work590=word((uint8_t*)enemy->entry.b.work+0x590);
   const uint8_t manager538=init->enemies[0x538];
   memcpy(init->enemies+0x514,&(uint32_t){0},4);
   memcpy((uint8_t*)enemy->entry.b.work+0x590,&(uint32_t){work590&~0x800u},4);
   init->enemies[0x538]=(uint8_t)test;call.phase=9;
   for(unsigned axis=0;axis<3;++axis){uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));}
   CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player->view,&pc)&&!pc&&call.phase==10&&
     call.impact.bank==0x58&&call.impact.index==(test?0:0x12)&&call.impact.heat_after_critical&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   const gh_enemy202_hit_call completed=call;
   CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player->view,&pc)&&!pc&&
     !memcmp(&completed,&call,sizeof(call))&&!memcmp(&expected,&init->random,sizeof(expected)));
   memcpy(init->enemies+0x514,&manager,4);init->enemies[0x538]=manager538;
   memcpy((uint8_t*)enemy->entry.b.work+0x590,&work590,4);
  }
 }
 *knife=knife_saved;knife->weapon->kind=knife_kind;
 CHECK(!gh_enemy_timers_release_native(&enemy->timers));enemy->timers=original_timers;
 memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
 memcpy(body->bytes,saved_body,sizeof(saved_body));enemy->entry.request=request;enemy->entry.resource=resource;
 enemy->motion.motion=motion;model->native_identity=identity;model->parts_ready=parts_ready;
 enemy->entry.b.work->room=room;init->heat[0x10]=heat;init->random=rng;
 for(unsigned j=0;j<model->part_count;++j)memcpy(model->parts[j].bytes,parts+j*0x220,0x220);
 enemy->entry.b.boot_elf=saved_elf;enemy->entry.b.boot_elf_bytes=saved_elf_size;
 free(parts);free(saved);free(saved_player);
 puts("PASS registered EM03 Square same published Take across rooms/appearance/home, plain two MT/HP74->71, SEQ100 one MT/HP74->68, repeated amplified Take unchanged; eleven forged/unsupported owner profiles rejected before HP/MT; frontal MD1 sample and six bad bindings rejected");return 0;
}

/* Same actual published PL00 ledger on a registered EM00, independently
 * varied room/appearance/home and later skill; no copied Give parameters. */
typedef struct {
 const gh_actor_model *actor;
 int16_t program,bank;
 unsigned calls;
} close_sample_cue;

static gh_actor_motion_status close_sample_sound(void *context,const gh_motion_sound_request *r,
    uint32_t *handle,uint32_t *frontier)
{
 close_sample_cue *cue=context;
 if(!r||r->model!=cue->actor||!r->actor||r->actor->bytes!=r->model->root.bytes||
    !r->sequence_owner||cue->calls)return GH_ACTOR_MOTION_ARGUMENT;
 cue->calls++;cue->bank=r->bank;cue->program=r->program;
 *handle=1;*frontier=0;return GH_ACTOR_MOTION_OK;
}

/* Reuse the real published PL00 Square Take and registered MD0 actor.
 * R101 stamp12 was hit between samples 5 and 6 of 21A654's row 1AC.
 * R100 stamp8 uses 18C/19C then 1AC, 150 or 50C. Exercise the other
 * registered 1500 rows at the same sample as additional controls. */
static int check_em00_close_probe(gh_enemy_actor *enemy,gh_game_title_player *player,unsigned power,unsigned offset)
{
 gh_actor_motion *m=&enemy->motion.motion;gh_game_init_state *init=enemy->entry.b.init;
 uint8_t *e=enemy->entry.object.view.bytes,*p=player->view.bytes;
 const int slope=power!=3||offset!=0x1ac;
 const uint8_t *row=enemy->entry.resource.bytes+offset;
 const int recovery=offset==0x98||offset==0x3ec;
 const unsigned hp=recovery?29:power==6?70:power==3&&slope?64:74;
 const int lethal=power==4&&offset==0x150;
 const float sample=lethal?5:recovery?(offset==0x98?0:69):power==3&&slope?11:offset==0x19c?9:slope?7:5;
 const unsigned flags=recovery||offset==0x1ac?0:offset==0x150?0x880:offset==0x144||offset==0x12c?0x840:
    offset==0x6b8?0xc0:0x800;
 if(offset==0x150)CHECK(word(row)==0x19a500&&word(row+4)==0x19bcc0);
 if(offset==0x50c)CHECK(word(row)==0x23edc0&&word(row+4)==0x240c40);
 /* This tests Take on an existing sample. Bind the source clip on
  * the original owner first. The synthetic placement and next AI are
  * inputs to Take and must not be presented as the issuing action. */
 e[0x17c3] = 0;
 gh_actor_motion_call bind = {0};
 uint32_t pc = 0;
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind, m, &m->b, word(row),
                                                      word(row + (offset == 0x6b8 ? 8 : 4)), 0, 10, 0, 1) &&
       !gh_actor_motion_call_step_002a8578(&bind));
 const uint16_t stamp=slope?8:12;
 enemy->entry.b.work->room=slope?0x100:0x101;enemy->entry.request.entry_number=stamp;
 memcpy(e+0x640,&stamp,2);enemy->entry.request.appearance=e[0x1650]=slope?5:4;
 memcpy(e+0x16c4,&(uint32_t){slope?3u:0u},4);
 memcpy(e+0x2f4,&(uint32_t){offset==0x98?0x1500u:offset==0x3ec?0x16c00u:offset==0x50c?0x14b00u:0x11500u},4);e[0x17c3]=0;
 memcpy(e+0x430,&sample,4);
 close_sample_cue cue={.actor=m->b.model};
 const gh_motion_sound_consumer sound=m->b.sound;void *context=m->b.sound_context;
 m->b.sound=close_sample_sound;m->b.sound_context=&cue;
 const gh_actor_motion_status sampled=gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc);
 m->b.sound=sound;m->b.sound_context=context;
 /* Row 18C emits its bank 1 event at sample 7, before the counter. */
 CHECK(offset==0x18c?(cue.calls==1&&cue.bank==1&&cue.program==6):!cue.calls);
 if(sampled||death_half(e+0x3ac)!=flags)
  fprintf(stderr,"close row %X sample%.1f pc%08X error%d flags%04x\n",offset,sample,pc,sampled,death_half(e+0x3ac));
 CHECK(!sampled&&death_half(e+0x3ac)==flags);
 memcpy(e+0x430,&(float){sample+1},4);
 memcpy(e+0x548,&(uint32_t){(hp<<16)|74},4);
 memset(e+0x54c,0,4);memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);
 memcpy(e+0x16d0,&(uint32_t){recovery?0x24200602u:slope?0x24200202u:0x04200002u},4);
 memcpy(e+0x16d4,&(uint32_t){recovery?0x08000000u:0x08000400u},4);
 memset(e+0x17ca,0,2);memset(e+0x16e8,0,8);memset(e+0x17b9,1,5);e[0x17bf]=e[0x17c1]=0;
 memcpy(e+0x760,&(uint32_t){slope?1008637952u:924975104u},4);memcpy(e+0x5a8,&(float){1},4);
 memcpy(p+0x2f4,&(uint32_t){0x10b00},4);memset(p+0x5fc,0,4);init->heat[0x10]=0;
 uint8_t *saved=malloc(enemy->entry.object.view.size);CHECK(saved);
 memcpy(saved,e,enemy->entry.object.view.size);
 const gh_actor_motion bound=*m;
 if(lethal){
  /* Authentic Give07/4 during C1 sample 5. 20BB9C sets 02 with no
   * counter draw and does not credit the room until later Move. */
  const gh_game_mt before=init->random;
  memcpy(e+0x54a,&(uint16_t){2},2);
  gh_enemy202_hit_call take={0};
  CHECK(!gh_enemy202_hit_0020a178(&take,enemy,&player->view,2,&pc)&&!pc&&
        take.phase==5&&take.reacted&&word(e+0x2f4)==2&&!death_half(e+0x54a)&&
        word(e+0x17ac)==2&&word(e+0x17b4)==4&&!memcmp(&before,&init->random,sizeof(before)));
  memcpy(saved,e,enemy->entry.object.view.size);
  CHECK(!gh_enemy202_hit_0020a178(&take,enemy,&player->view,2,&pc)&&
        !memcmp(saved,e,enemy->entry.object.view.size)&&!memcmp(&before,&init->random,sizeof(before)));
  free(saved);
  return 0;
 }
 for(unsigned trial=0;trial<(offset==0x98?8u:6u);++trial){
  memcpy(e,saved,enemy->entry.object.view.size);*m=bound;
  if(trial>=6){
   memcpy(e+0x2f4,&(uint32_t){0x10000},4);
   memcpy(e+0x54a,&(uint16_t){5},2);memcpy(e+0x430,&(float){14},4);
   CHECK(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&!death_half(e+0x3ac));
   memcpy(e+0x430,&(float){15},4);
  }
  if(trial==2)m->original_call.release_previous=0;
  if(trial==3)m->original_call.candidate_offset+=4;
  if(trial==4)m->sequence_time=sample+1;
  if(trial==5)m->original_call.blend_frames=m->blend_frames=5;
  gh_game_mt expected;uint32_t draw;
  for(unsigned seed=1;;++seed){
   CHECK(seed<1024);gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw));
   if(((draw&31)==3)==(trial==1||trial==7))break;
  }
  gh_enemy202_hit_call call={0};
  const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc);
  if(trial>=2&&trial<6){
   CHECK(status&&pc==0x20cd00&&call.phase==3&&death_half(e+0x54a)==hp-power);
   const gh_game_mt paused=init->random;
   CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc)&&pc==0x20cd00&&
         death_half(e+0x54a)==hp-power&&!memcmp(&paused,&init->random,sizeof(paused)));
   continue;
  }
  const unsigned before=trial>=6?5:hp;
  const int counter=trial==1||trial==7;
  if(!counter)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  CHECK(!status&&!pc&&call.phase==5&&word(e+0x2f4)==(counter?0xa00u:1u)&&
        death_half(e+0x54a)==(counter?before:before-power)&&e[0x17bf]==(counter?0:1)&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc)&&
        death_half(e+0x54a)==(counter?before:before-power)&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 free(saved);
 return 0;
}

#include "registered_em00_idle_counter_fixture.inc"
/* The 23B074 variant-one windup is still sampled when a second
 * published Square hits. The caller supplies a fresh actor and Take. */
static int check_em00_approach_guard(gh_enemy_actor *enemy,gh_game_title_player *player,unsigned power)
{
 const int selected=power==3;
 gh_actor_motion *m=&enemy->motion.motion;gh_game_init_state *init=enemy->entry.b.init;
 uint8_t *e=enemy->entry.object.view.bytes,*p=player->view.bytes;
 const uint8_t *row=enemy->entry.resource.bytes+0x39c;
 CHECK(word(row)==0x1fc1c0&&word(row+4)==0x1fd200);
 enemy->entry.b.work->room=0x100;enemy->entry.request.entry_number=8;
 memcpy(e+0x640,&(uint16_t){8},2);enemy->entry.request.appearance=e[0x1650]=5;
 memcpy(e+0x16c4,&(uint32_t){3},4);memcpy(e+0x2f4,&(uint32_t){0x01016900},4);e[0x17c3]=0;
 gh_actor_motion_call bind={0};uint32_t pc=0;
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(row),word(row+4),0,3,0,1)&&
       !gh_actor_motion_call_step_002a8578(&bind));
 memcpy(e+0x430,&(float){23},4);
 CHECK(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&death_half(e+0x3ac)==0xc0);
 memcpy(e+0x430,&(float){24},4);
 memcpy(e+0x548,&(uint32_t){(57u<<16)|74u},4);
 memset(e+0x54c,0,4);memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);
 memcpy(e+0x16d0,&(uint32_t){0x24202602},4);memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
 memset(e+0x16e8,0,8);memset(e+0x17b9,1,5);e[0x17bf]=2;e[0x17c1]=0;
 memcpy(e+0x17c4,&(uint32_t){UINT32_MAX},4);memcpy(e+0x17c8,&(uint32_t){0xa0000},4);
 memcpy(e+0x760,&(uint32_t){1016396288},4);memcpy(e+0x5a8,&(float){1},4);
 memcpy(e+0x104,&(uint32_t){3209239880u},4);
 memcpy(enemy->entry.object.view.alias_f0,(uint32_t[3]){3245136219u,1060645294u,3255841882u},12);
 memcpy(player->view.alias_f0,(uint32_t[3]){3245924528u,1060645294u,3255637587u},12);
 memcpy(p+0x2f4,&(uint32_t){0x10b00},4);memset(p+0x5fc,0,4);init->heat[0x10]=0;
 if(selected){
  memcpy(e+0x2f4,&(uint32_t){0x1500},4);memset(e+0x600,0,4);
  memcpy(e+0x760,&(uint32_t){999798400},4);memcpy(e+0x104,&(uint32_t){3209051536u},4);
  memcpy(enemy->entry.object.view.alias_f0,(uint32_t[3]){3244366468u,1060645294u,3256042376u},12);
  memcpy(player->view.alias_f0,(uint32_t[3]){3245215262u,1060645294u,3255823429u},12);
 }
 const uint32_t timer=1092506132;
 uint8_t *saved=malloc(enemy->entry.object.view.size);CHECK(saved);
 memcpy(saved,e,enemy->entry.object.view.size);const gh_actor_motion bound=*m;
 for(unsigned t=0;t<8;t++){
  memcpy(e,saved,enemy->entry.object.view.size);*m=bound;
  /* A second Square can deplete the remaining 5 HP before the
   * original guard restores them. Exercise both timer branches. */
  const int lethal=!selected&&t>=6;
  const unsigned hp=lethal?5u:57u;
  const int timed=!selected&&(t==0||t==6);
  if(lethal){
   memcpy(e+0x54a,&(uint16_t){5},2);memcpy(e+0x430,&(float){19},4);
   CHECK(power==6&&!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
         death_half(e+0x3ac)==0xc0);
   memcpy(e+0x430,&(float){20},4);
  }
  memcpy(e+0x173c,&(uint32_t){selected?(t==6?timer:3184981504u):(t==1||t==7)?0:timer},4);
  if(selected&&!t)memset(e+0x173c,0,4);
  if(selected&&t==7)memcpy(e+0x600,&(float){1},4);
  if(t==2)m->original_call.release_previous=0;
  if(t==3)m->original_call.candidate_offset+=4;
  if(t==4)m->sequence_time=24;
  if(t==5)m->original_call.blend_frames=m->blend_frames=10;
  gh_game_mt_seed_0030f2b0(&init->random,77);gh_game_mt expected=init->random;
  opening_counter_sound cue={.model=m->b.model,.actor=&enemy->entry.object.view};
  m->b.sound=opening_counter_cue;m->b.sound_context=&cue;
  gh_enemy202_hit_call call={0};uint32_t draw;
  gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc);
  if(t>=2&&!lethal){
   CHECK(status&&pc==0x20a7e0&&call.phase==3&&death_half(e+0x54a)==hp-power&&!cue.attempts);
   CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc)&&pc==0x20a7e0&&
         death_half(e+0x54a)==hp-power&&!memcmp(&expected,&init->random,sizeof(expected)));
   continue;
  }
  if(pc!=(timed?0x2cba48u:0u))fprintf(stderr,"approach guard %u pc%08X hp%u phase%u cue%u\n",t,pc,death_half(e+0x54a),call.phase,cue.attempts);
  if(timed){
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(status&&pc==0x2cba48&&cue.attempts==1&&call.counter.phase==1&&word(e+0x2f4)==0x01006900&&
         death_half(e+0x54a)==hp&&word(e+0x173c)==timer&&!memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc);
   CHECK(cue.attempts==2&&word(e+0x173c)==timer&&e[0x17bf]==draw%3u&&!death_half(e+0x17c8));
  }else CHECK(!cue.attempts&&word(e+0x2f4)==0x6f00);
  CHECK(!status&&!pc&&call.phase==5&&death_half(e+0x54a)==hp&&word(e+0x17ac)==hp&&
        !memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc)&&death_half(e+0x54a)==hp&&
        !memcmp(&expected,&init->random,sizeof(expected)));
 }
 free(saved);
 return 0;
}

static int check_registered_em00_square_owner(gh_enemy_actor *enemy,gh_game_title_player *player,const void *elf,size_t elf_size,
 const gh_scene_nearcheck *navigation,const gh_object_opacity_environment *opacity)
{
 uint8_t *e=enemy->entry.object.view.bytes,*p=player->view.bytes;gh_hitarea_object *body=&enemy->hitareas.units[0];
 gh_game_init_state *init=enemy->entry.b.init;gh_actor_model *model=&enemy->entry.initialize.model.model;
 const gh_enemy_request request=enemy->entry.request;const int16_t room=enemy->entry.b.work->room;
 const gh_game_mt rng=init->random;gh_actor_model *identity=model->native_identity;
 const gh_actor_motion saved_motion=enemy->motion.motion;
 uint8_t *parts=malloc(model->part_count*0x220);CHECK(parts);
 for(unsigned j=0;j<model->part_count;++j)memcpy(parts+j*0x220,model->parts[j].bytes,0x220);
 uint8_t *saved=malloc(enemy->entry.object.view.size),*saved_player=malloc(player->view.size);CHECK(saved&&saved_player);
 memcpy(saved,e,enemy->entry.object.view.size);memcpy(saved_player,p,player->view.size);
 uint8_t hit[0x64],heat[sizeof(init->heat)];memcpy(hit,body->bytes,sizeof(hit));memcpy(heat,init->heat,sizeof(heat));
 const uint32_t power=word(hit+0x4c);CHECK(power==3||power==4||power==6);
 CHECK(!check_em00_idle_counter(enemy,player,power));
 static const unsigned attacks[]={0x1ac,0x150,0x50c,0x12c,0x144,0x21c,0x6b8,0x98,0x3ec};
 static const unsigned four[]={0x19c,0x18c,0x150};
 const unsigned count=power==3?1u+sizeof(attacks)/sizeof(*attacks):power==4?sizeof(four)/sizeof(*four):2u;
 for(unsigned i=0;i<count;i++){
  /* A negative invocation test leaves the preceding motion invalid.
   * Each candidate starts with the original actor, parts and ledger. */
  memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
  enemy->motion.motion=saved_motion;
  for(unsigned j=0;j<model->part_count;++j)memcpy(model->parts[j].bytes,parts+j*0x220,0x220);
  memcpy(body->bytes,hit,sizeof(hit));memcpy(init->heat,heat,sizeof(heat));
  enemy->entry.request=request;enemy->entry.b.work->room=room;init->random=rng;
  if(power!=4&&i==count-1)CHECK(!check_em00_approach_guard(enemy,player,power));
  else CHECK(!check_em00_close_probe(enemy,player,power,power==4?four[i]:attacks[i]));
 }
 for(unsigned amplified=0;amplified<3;++amplified)for(unsigned placement=0;placement<2;++placement)for(unsigned test=0;test<9;++test){
  memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
  enemy->motion.motion=saved_motion;
  for(unsigned j=0;j<model->part_count;++j)memcpy(model->parts[j].bytes,parts+j*0x220,0x220);
  memcpy(body->bytes,hit,sizeof(hit));memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
  enemy->entry.request=request;enemy->entry.b.work->room=placement?0x107:0x105;model->native_identity=identity;
  enemy->entry.request.appearance=e[0x1650]=5;memcpy(e+0x16c4,&(uint32_t){test==8?6:1},4);
  memcpy(e+0x2f4,&(uint32_t){amplified==2?0x03021400:amplified?0x00014b00:0x00011500},4);memcpy(e+0x54a,&(uint16_t){74},2);
  memset(e+0x54c,0,4);memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);
  memcpy(e+0x16d0,&(uint32_t){0x24200002},4);memcpy(e+0x16d4,&(uint32_t){0x08000400},4);
  memcpy(e+0x3ac,&(uint16_t){amplified==2?0x900:amplified?0x100:0x40},2);memset(e+0x17ca,0,2);memset(e+0x16e8,0,8);
  e[0x17b9]=e[0x17ba]=e[0x17bb]=e[0x17bc]=e[0x17bd]=1;e[0x17bf]=2;e[0x17c1]=0;
  memcpy(e+0x760,&(uint32_t){1026217984u},4);memcpy(p+0x2f4,&(uint32_t){0xb00},4);memcpy(p+0x5e8,&(uint32_t){10},4);memset(p+0x5fc,0,4);
  if(test==1)model->native_identity=NULL;if(test==2)enemy->entry.request.dependency_kind=0x201;
  if(test==3)e[0x1650]=0;if(test==4)enemy->entry.request.dependency_flags=1;
  if(test==5)memcpy(body->bytes+0x44,&(uint16_t){power==6?100:10},2);
  if(test==6)memcpy(body->bytes+0x60,&(uint32_t){1},4);if(test==7)memcpy(p+0x2fe,&(uint16_t){0x101},2);
  gh_game_mt_seed_0030f2b0(&init->random,123);gh_game_mt expected=init->random;
  gh_enemy202_hit_call call={0};uint32_t pc=0;const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc);
  if(test&&test!=8){CHECK(status&&(pc==0x20a178||pc==0x20bd94)&&!call.phase&&death_half(e+0x54a)==74&&!memcmp(&expected,&init->random,sizeof(expected)));continue;}
  uint32_t discarded;CHECK(!gh_game_mt_next_0030f348(&expected,&discarded));if(!amplified)CHECK(!gh_game_mt_next_0030f348(&expected,&discarded));
  const unsigned damage=power*(amplified?2:1);
  if(status)fprintf(stderr,"registered EM00 square power%u test%u status%d pc%08X phase%u\n",power,test,status,pc,call.phase);
  CHECK(!status&&!pc&&call.phase==5&&call.reacted&&word(e+0x2f4)==(amplified?0x101u:1u)&&death_half(e+0x54a)==74-damage&&!memcmp(&expected,&init->random,sizeof(expected)));
  if(amplified){
   const uint32_t reaction=word(e+0x2f4);memcpy(e+0x2f4,&(uint32_t){amplified==2?2u:0x00014b00u},4);
   const uint32_t stun=word(e+0x5b4);CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(e+0x5b4)==stun+30&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   memcpy(e+0x2f4,&reaction,4);
  }
  uint8_t after_heat[sizeof(init->heat)];memcpy(after_heat,init->heat,sizeof(after_heat));
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&death_half(e+0x54a)==74-damage&&
    !memcmp(&expected,&init->random,sizeof(expected))&&!memcmp(after_heat,init->heat,sizeof(after_heat)));
  if(!amplified&&!placement&&!test){
   em03_reaction_pause pause={model,&enemy->entry.object.view,0};
   enemy->motion.motion.b.sound=pause_em03_reaction;enemy->motion.motion.b.sound_context=&pause;
   gh_enemy202_move move={.stage=8,.damage=call};CHECK(!gh_enemy202_move_bind_navigation(&move,navigation)&&!gh_enemy202_move_bind_opacity(&move,opacity));
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&move.frontier==0x2cba48&&move.state1_phase==8&&pause.count==1&&
     (move.reaction_resource_offset==0x2d0||move.reaction_resource_offset==0x2d8));
   const uint8_t *row=enemy->entry.resource.bytes+move.reaction_resource_offset;
   CHECK(enemy->motion.motion.motion.offset==word(row)&&enemy->motion.motion.sequence_offset==word(row+4));
   const gh_game_mt paused=init->random;const uint32_t hp=word(e+0x548);
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&move.frontier==0x2cba48&&pause.count==2&&
     word(e+0x548)==hp&&!memcmp(&paused,&init->random,sizeof(paused)));
   CHECK(!gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&pause.count>=3&&e[0x2f6]==1&&(death_half(e+0x434)&8u));
  }
 }
 memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);memcpy(body->bytes,hit,sizeof(hit));
 memcpy(init->heat,heat,sizeof(heat));init->random=rng;enemy->entry.request=request;enemy->entry.b.work->room=room;model->native_identity=identity;
 enemy->motion.motion=saved_motion;
 for(unsigned j=0;j<model->part_count;++j)memcpy(model->parts[j].bytes,parts+j*0x220,0x220);
 free(parts);free(saved);free(saved_player);return 0;
}

/* The 213EA8 caller enters from the 44C idle with an attached
 * OM361. Suspend the first sample, then reuse the issued C1 for Take. */
static int check_r101_attached_chase(gh_enemy_actor *enemy,const gh_title_player_view *player,
    gh_enemy_weapon_init *held,unsigned variant,const gh_hitarea_frame_bindings *lb)
{
 gh_enemy_entry *entry=&enemy->entry;
 gh_actor_motion *m=&enemy->motion.motion;
 const uint8_t *r=entry->resource.bytes;uint8_t *p=entry->object.view.bytes;
 const void *elf=lb->boot_elf;const size_t n=lb->boot_elf_size;
 const gh_game_mt initial=entry->b.init->random;
 gh_actor_motion_call bind={0};uint32_t pc=0;
 CHECK(word(r+0x44c)==0x21c240&&word(r+0x450)==0x21eb00&&
       !gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r+0x44c),word(r+0x450),0,10,0,1)&&
       !gh_actor_motion_call_step_002a8578(&bind));
 memset(p+0x430,0,4);CHECK(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc));
 memcpy(p+0x430,&(float){1},4);memcpy(p+0x5a8,&(float){1},4);
 memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x618,&(float){10},4);
 const float *rate=enemy->b.canonical_rate;enemy->b.canonical_rate=NULL;
 for(unsigned test=0;test<4;++test){
  gh_enemy202_move bad={.stage=10};
  memcpy(p+0x2f4,&(uint32_t){0x01000700},4);
  if(test==0)p[0x2f7]=2;
  if(test==1)held->attach_stage=4;
  if(test==2)memcpy(p+0x6ec,&(uint32_t){1},4);
  if(test==3)p[0x2f6]=1;
  const gh_actor_motion_status status=gh_enemy202_move_00208be0(&bad,enemy,player,elf,n);
  const unsigned pc_expected=test==3?0x2140e8u:0x213ea8u;
  if(bad.frontier!=pc_expected)fprintf(stderr,"MD1 chase reject %u status%d pc%08X stage%u elf%zu\n",
     test,status,bad.frontier,bad.substate67_stage,n);
  CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&bad.frontier==pc_expected&&!bad.substate67_motion.active&&
        m->motion.offset==word(r+0x44c)&&!memcmp(&entry->b.init->random,&initial,sizeof(initial)));
  held->attach_stage=5;memset(p+0x6ec,0,4);
 }
 gh_enemy202_move frame={.stage=10};
 memcpy(p+0x2f4,&(uint32_t){0x700u|(variant<<24)},4);
 const gh_actor_motion_status result=gh_enemy202_move_00208be0(&frame,enemy,player,elf,n);
 if(frame.frontier!=0x157c18)fprintf(stderr,"MD1 chase status%d pc%08X stage%u\n",result,frame.frontier,frame.substate67_stage);
 CHECK(result==GH_ACTOR_MOTION_UNSUPPORTED&&frame.frontier==0x157c18&&frame.substate67_stage==202&&
       frame.pending_ai_pc==0x213ea8&&frame.substate67_motion.complete&&m->original_call.release_previous&&
       m->motion.offset==0x220d80&&m->sequence_offset==0x223040&&!m->flags&&m->blend_frames==10&&
       word(p+0x2f4)==(0x10700u|(variant<<24))&&word(p+0x16d0)==0x04200402);
 uint8_t paused[0x1944];memcpy(paused,p,sizeof(paused));
 CHECK(gh_enemy202_move_00208be0(&frame,enemy,player,elf,n)==GH_ACTOR_MOTION_UNSUPPORTED&&
       frame.frontier==0x157c18&&!memcmp(paused,p,sizeof(paused))&&!memcmp(&entry->b.init->random,&initial,sizeof(initial)));
 enemy->b.canonical_rate=rate;
 return 0;
}

/* Preserve the actual skill29 or activation collision ledger from the caller. */
static int check_r101_registered_take(gh_enemy_actor *enemy,gh_game_title_player *player,unsigned offset,unsigned rank,
    const gh_hitarea_frame_bindings *lb)
{
 gh_enemy_entry *entry=&enemy->entry;gh_game_init_state *init=entry->b.init;
 gh_actor_motion *m=&enemy->motion.motion;gh_actor_model *model=&entry->initialize.model.model;
 uint8_t *e=entry->object.view.bytes,*p=player->view.bytes,*hit=enemy->hitareas.units[0].bytes;
 const gh_actor_motion motion=*m;const gh_enemy_request request=entry->request;const int16_t room=entry->b.work->room;
 const gh_enemy_timers timers=enemy->timers;const uint32_t manager=word(init->enemies+0x514);
 uint8_t *parts=malloc(model->part_count*0x220);CHECK(parts);
 for(unsigned j=0;j<model->part_count;++j)memcpy(parts+j*0x220,model->parts[j].bytes,0x220);
 const int heat=entry->request.dependency_kind==0x200;
 const int activation=death_half(hit+0x46)==0x2a;
 const int active=heat||activation;
 const uint16_t damage=activation?5:heat?24:12;
 const int recovery=offset==0x784||offset==0x78c;
 const int finisher=offset==0x4e0;
 const int swing=offset==0x144;
 const uint16_t stamp=rank==1?11:heat?12:13,initial_hp=swing?45:heat?69:recovery?62:74;
 entry->b.work->room=rank==1?0x102:0x101;entry->request.entry_number=stamp;entry->request.appearance=e[0x1650]=heat?4:0;
 entry->request.flags=heat?0:1;memcpy(e+0x640,&stamp,2);memcpy(e+0x1644,&entry->request.flags,4);
 const uint8_t *row=entry->resource.bytes+offset;
 gh_enemy_weapon_init *held=NULL;
 if(!heat){
  enemy->timers=(gh_enemy_timers){0};
  CHECK(gh_enemy_timers_with_weapon_00205ae4(&enemy->timers,&enemy->nodes,enemy->b.numeric_policy,
    enemy->b.actors,enemy->b.weapon_scroll,&enemy->b.shapes)==GH_ACTOR_MOTION_UNSUPPORTED&&
    enemy->timers.frontier==0x2064fc);
  held=gh_enemy_timers_held_weapon_runtime(&enemy->timers);
  CHECK(held&&held->weapon->kind==0x361&&held->attach_stage==5&&held->parent_model==model);
  if(recovery){
   CHECK(word(row)==(offset==0x784?0x2c4380:0x2c6100)&&word(row+4)==(offset==0x784?0x2c6080:0x2c8c40));
   memcpy(e+0x17ac,&(uint32_t){74},4);memcpy(e+0x17b4,&(uint32_t){12},4);
   if(!activation)memcpy(p+0x15f4,&(uint32_t){0x520},4);
  }else if(finisher){
   CHECK(!activation&&word(row)==0x235fc0&&word(row+4)==0x2380c0);
   memcpy(p+0x15f4,&(uint32_t){0x520},4);
  }else if(offset==0x46c)CHECK(word(row)==0x225900&&word(row+4)==0x228380);
 }else{
  CHECK(!e[0x622]);
  if(swing)CHECK(word(row)==0x198c00&&word(row+4)==0x19a380);
  else CHECK(word(row)==(offset==0x2e8?0x1de640:0x1dc980)&&word(row+4)==(offset==0x2e8?0x1e0c40:0x1de5c0));
  memcpy(e+0x17ac,&(uint32_t){swing?69:74},4);memcpy(e+0x17b4,&(uint32_t){swing?12:5},4);
  memcpy(p+0x15f4,&(uint32_t){0x510},4);
 }
 const unsigned state=swing?0x11500:finisher?0x71600:heat||recovery?0x10101:offset==0x454?0x10500:offset==0x4b8?0x10600:
    offset==0x45c?(activation?0x10700:0x1010700):offset==0x464?0x10900:0x1010900;
 memcpy(e+0x2f4,&state,4);e[0x17c3]=0;
 gh_actor_motion_call bind={0};uint32_t pc=0,draw;
 if(offset==0x45c)CHECK(!check_r101_attached_chase(enemy,&player->view,held,!activation,lb));
 else CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(row),word(row+4),0,(heat&&!swing)||recovery||finisher?2:10,0,1)&&
            !gh_actor_motion_call_step_002a8578(&bind));
 float sample=swing?31:finisher?28:offset==0x2e8?(rank==1?71:73):heat?42:recovery?2:offset==0x46c?23:5;
 memcpy(e+0x430,&sample,4);
 CHECK(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&death_half(e+0x3ac)==(swing?0x40:heat?16:0));
 sample+=1;memcpy(e+0x430,&sample,4);memset(init->enemies+0x514,0,4);
 memcpy(e+0x548,&(uint32_t){((uint32_t)initial_hp<<16)|74},4);
 memset(e+0x54c,0,4);memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);
 memcpy(e+0x16d0,&(uint32_t){heat||recovery||finisher?0x04200002:0x04200402},4);memcpy(e+0x16d4,&(uint32_t){swing?0x08000400:0x08000000},4);
 memset(e+0x17ca,0,2);memset(e+0x16e8,0,8);memset(e+0x5b4,0,8);
 e[0x17b9]=(uint8_t)heat;memset(e+0x17ba,1,4);e[0x17bf]=e[0x17c1]=0;
 if(recovery){
  memcpy(e+0x17ca,&(uint16_t){7},2);e[0x17bf]=1;
  memcpy(e+0x5b4,&(uint32_t){15},4);
 }
 memcpy(e+0x760,&(uint32_t){1020735168},4);memcpy(e+0x5a8,&(float){1},4);
 if(activation)memcpy(p+0x5e8,&(uint32_t){114},4);
 else memcpy(p+0x2f4,&(uint32_t){0x10b00},4);
 memset(p+0x5fc,0,4);init->heat[0x10]=(uint8_t)active;
 const gh_actor_motion bound=*m;uint8_t saved[0x1944];memcpy(saved,e,sizeof(saved));
 for(unsigned test=0;test<(finisher?14u:recovery&&!activation?13u:rank==1?10u:9u);++test){
  memcpy(e,saved,sizeof(saved));*m=bound;
  if(held)held->attach_stage=test==2?4:5;
  if(heat)memcpy(p+0x15f4,&(uint32_t){test==1?0x500:0x510},4);
  if(activation&&test==1)e[0x2f7]^=offset==0x45c?2:1;
  if(heat&&test==2)e[0x622]=1;
  if(test==3)m->original_call.release_previous^=1;
  if(test==4)m->original_call.candidate_offset+=4;
  if(test==5)m->blend_frames=m->original_call.blend_frames=5;
  if(test==6)memcpy(e+0x54a,&damage,2);
  if(test==7)memcpy(e+0x3ac,&(uint16_t){0x100},2);
  if(test==9&&rank!=1){if(finisher)e[0x2f6]=5;else memcpy(e+0x17ac,&(uint32_t){73},4);}
  if(test==13){
   /* Frame 16 still carries the amplified contact flags. */
   m->sequence_time=16;memcpy(e+0x41c,&m->sequence_time,4);
  }
  if(test==10)memcpy(e+0x54c,&(float){1},4);
  if(test==11)memcpy(e+0x16d0,&(uint32_t){0x04200402},4);
  memcpy(hit+0x44,&(uint16_t){test==8?100:10},2);
  if(test==12)memcpy(hit+0x60,&(uint32_t){2},4);
  gh_game_mt expected;
  for(unsigned seed=1;;++seed){
   CHECK(seed<256);gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   if(active)break;
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   if(((draw&3u)==0)==(test==1))break;
  }
  const gh_game_mt initial=init->random;gh_enemy202_hit_call call={0};
  const unsigned tested_rank=test==9&&rank==1?3:rank;
  const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,tested_rank,&pc);
  if(test>=2||(active&&test==1)){
   /* The original cooldown returns without claiming a hit. */
   CHECK((test==10?(!status&&!pc):(status&&pc==0x20a178))&&!call.phase&&!call.reacted&&
         death_half(e+0x54a)==(test==6?damage:initial_hp)&&
         !memcmp(&initial,&init->random,sizeof(initial)));
   continue;
  }
  const int counter=!active&&test;
  const unsigned hp=counter?initial_hp:initial_hp-damage;
  if(!active&&!counter)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  CHECK(!status&&!pc&&call.phase==5&&call.reacted==!counter&&word(e+0x2f4)==(counter?0x7000u:0x101u)&&
        death_half(e+0x54a)==hp&&word(e+0x17ac)==initial_hp&&word(e+0x17b4)==(activation?5:12)&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,rank,&pc)&&
        death_half(e+0x54a)==hp&&!memcmp(&expected,&init->random,sizeof(expected)));
  if(counter)continue;
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&
        word(e+0x5b4)==(recovery?15u:0)+(15u<<(draw&1u)));
  call.phase=9;for(unsigned i=0;i<3;++i)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player->view,&pc)&&call.phase==10&&
        call.impact.bank==(active?0:0x58)&&call.impact.index==(active?0x40:0x10)&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 if(heat&&!swing){
  /* A previous Give12 has already removed 24. The next kick at
   * exactly or below that amount reaches 20BB80 without counter RNG. */
  memcpy(hit+0x44,&(uint16_t){10},2);
  for(unsigned hp=2;hp<=24;hp+=22){
   memcpy(e,saved,sizeof(saved));*m=bound;
   memcpy(e+0x17ac,&(uint32_t){hp+24},4);memcpy(e+0x17b4,&(uint32_t){12},4);
   memcpy(e+0x54a,&(uint16_t){hp},2);gh_enemy202_hit_call call={0};
   gh_game_mt expected=init->random;
   for(unsigned attempt=0;attempt<2;++attempt){
    gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,rank,&pc);
    if(status)fprintf(stderr,"Heat finish hp%u retry%u pc%08X phase%u\n",hp,attempt,pc,call.phase);
    CHECK(!status&&!pc&&call.phase==5&&call.reacted&&word(e+0x2f4)==0x701&&
     !death_half(e+0x54a)&&word(e+0x17ac)==hp&&word(e+0x17b4)==12&&!memcmp(&expected,&init->random,sizeof(expected)));
   }
   call.phase=9;for(unsigned i=0;i<3;++i)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player->view,&pc)&&call.phase==10&&
     !call.impact.bank&&call.impact.index==0x40&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
  const uint8_t *land=entry->resource.bytes+0x388;
  CHECK(word(land)==0x1f8840&&word(land+4)==0x1fa680);
  for(unsigned fault=0;fault<4;++fault){
   memcpy(e,saved,sizeof(saved));*m=bound;bind=(gh_actor_motion_call){0};
   memcpy(e+0x2f4,&(uint32_t){0x10102},4);memset(e+0x54a,0,2);
   memcpy(e+0x17ac,&(uint32_t){fault==1?25:2},4);memcpy(e+0x17b4,&(uint32_t){12},4);
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(land),word(land+4),0,5,0,1)&&
         !gh_actor_motion_call_step_002a8578(&bind));
   memcpy(e+0x430,&(float){9},4);
   CHECK(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&death_half(e+0x3ac)==0x208);
   memcpy(e+0x430,&(float){10},4);
   if(fault==2)m->original_call.candidate_offset+=4;
   if(fault==3)memcpy(e+0x3ac,&(uint16_t){8},2);
   gh_enemy202_hit_call call={0};gh_game_mt expected=init->random;
   if(!fault)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   for(unsigned attempt=0;attempt<2;++attempt){
    gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,rank,&pc);
    if(fault)CHECK(status&&pc==0x20a178&&!call.phase&&word(e+0x17ac)==(fault==1?25u:2u));
    else{
     if(status)fprintf(stderr,"Heat landing retry%u pc%08X phase%u\n",attempt,pc,call.phase);
     CHECK(!status&&!pc&&call.phase==5&&call.reacted&&word(e+0x2f4)==0x701&&!word(e+0x17ac));
    }
    CHECK(!death_half(e+0x54a)&&!memcmp(&expected,&init->random,sizeof(expected)));
   }
   if(!fault){
    call.phase=9;for(unsigned i=0;i<3;++i)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player->view,&pc)&&call.phase==10&&
          !call.impact.bank&&call.impact.index==0x40&&!memcmp(&expected,&init->random,sizeof(expected)));
   }
  }
 }
 if(held)CHECK(!gh_enemy_timers_release_native(&enemy->timers));
 enemy->timers=timers;
 memcpy(init->enemies+0x514,&manager,4);*m=motion;entry->request=request;entry->b.work->room=room;
 for(unsigned j=0;j<model->part_count;++j)memcpy(model->parts[j].bytes,parts+j*0x220,0x220);
 free(parts);printf("PASS registered row %X rank%u: %s, stun, impact and rejects\n",offset,rank,
    swing?"active Heat MD0 45->21":activation?"MD1 OM361 Heat activation":heat?"active Heat MD0 69->45":"MD1 OM361 0101 and 7000");
 return 0;
}

#include "linked_voice_test.inc"
#include "registered_critical_voice_fixture.inc"
#include "r101_attached_recovery_take_fixture.inc"

#include "r100_retry_wave_counter_fixture.inc"

static int check_registered_em00_counter(gh_enemy_ems *owner,gh_disc *disc,const gh_bundle *room_bundle,const gh_effect_create_bindings *effects,
 gh_enemy_actor *enemy,gh_enemy_actor *receiver,gh_game_title_player *player,
 const gh_hitarea_object give[5],gh_hitarea_frame *ledger,const gh_hitarea_frame_bindings *lb,
 const uint8_t *elf,size_t elf_size,const gh_object_opacity_environment *opacity,
 const gh_scene_nearcheck *navigation)
{
 uint8_t *e=enemy->entry.object.view.bytes,*p=player->view.bytes;
 gh_hitarea_object *body=&enemy->hitareas.units[0];gh_game_init_state *init=enemy->entry.b.init;
 const unsigned dependency=word(e+0x564);
 CHECK((dependency==0x200||dependency==0x203)&&gh_enemy_entry_model_is_registered(&enemy->entry.initialize.model.model));
 uint8_t *saved=malloc(enemy->entry.object.view.size),*saved_player=malloc(player->view.size);
 CHECK(saved&&saved_player);memcpy(saved,e,enemy->entry.object.view.size);memcpy(saved_player,p,player->view.size);
 uint8_t saved_body[0x64],saved_heat[sizeof(init->heat)],saved_give[5][0x50];
 memcpy(saved_body,body->bytes,sizeof(saved_body));memcpy(saved_heat,init->heat,sizeof(saved_heat));
 for(unsigned j=0;j<5;++j)memcpy(saved_give[j],give[j].bytes,0x50);
 const gh_game_mt saved_random=init->random;
 const gh_actor_motion guard_source_motion=enemy->motion.motion;
 const gh_motion_sound_consumer sound=enemy->motion.motion.b.sound;void *sound_context=enemy->motion.motion.b.sound_context;
 const uint8_t *boot=enemy->entry.b.boot_elf;const size_t boot_size=enemy->entry.b.boot_elf_bytes;
 enemy->entry.b.boot_elf=elf;enemy->entry.b.boot_elf_bytes=elf_size;
 const uint8_t *node,*center;gh_collision_pair_shape sphere;uint32_t pc=0;
 CHECK(!gh_hitarea_node_at(body,0,&node,&sphere)&&!gh_collision_pair_shape_position(&sphere,&center));
 float euler[3]={0},matrix[16],location[3],yaw,actor_yaw;memcpy(&actor_yaw,e+0x104,4);
 CHECK(!gh_id_angle_reference_001f7d48(actor_yaw+3.14159274f,&yaw));euler[1]=yaw;
 CHECK(!gh_actor_matrix_rotation_00147728(euler,0,matrix,GH_STATIC_BINARY32_REFERENCE,&pc));
 memcpy(location,center,12);location[1]-=1.15f;location[0]-=matrix[8]*.7f;location[2]-=matrix[10]*.7f;
 static const unsigned producer_skills[]={0,4,13,29,37};
 for(unsigned producer=0;producer<5;++producer){
  const unsigned kind=producer==4?0x19:producer==3?0x12:7;
  memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
  CHECK(!gh_hitarea_object_set_active_001fd668(&give[4],0,&pc)&&
    !gh_hitarea_frame_resume_bound_001fdfd8(init,enemy->entry.b.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
  memcpy(p+0x80,matrix,64);memcpy(p+0xb0,location,12);memcpy(player->view.alias_f0,location,12);memcpy(p+0x100,euler,12);
  const size_t power_offset=0x3bc7d0-0xff000+producer_skills[producer]*0x14;
  CHECK(power_offset+4<=elf_size);const uint32_t power=word(elf+power_offset);
  CHECK(power==(producer==0?3u:producer==1?4u:producer==2?6u:producer==3?12u:10u));p[0x3ac]=2;memcpy(p+0x1610,&(float){1},4);
  memcpy(p+0x5e8,&producer_skills[producer],4);
  for(unsigned side=0;side<2;++side){
   memset(p+0x1660+4*side,0,4);memcpy(p+0x1668+4*side,&power,4);
   memcpy(p+0x1670+4*side,&kind,4);memset(p+0x1678+4*side,0,4);
   memcpy(p+0x1680+2*side,&(uint16_t){producer>=2?10:100},2);
  }
  CHECK(!gh_player_attack_hitarea_0010a438(&player->view,give,&pc)&&
    !gh_collision_pairs_step_002b9d58(enemy->b.shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    !gh_hitarea_frame_resume_bound_001fdfd8(init,enemy->entry.b.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
  const gh_title_player_view *source=NULL;
  CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view&&
    death_half(body->bytes+0x46)==kind&&
    !word(body->bytes+0x40)&&death_half(body->bytes+0x44)==(producer>=2?10:100)&&word(body->bytes+0x4c)==power&&word(body->bytes+0x60)==3);
  if(dependency==0x203&&producer!=3){CHECK(!check_r101_attached_take(owner,disc,room_bundle,effects,enemy,player,receiver));continue;}
  if (producer == 4) {
    /* Exercise one registered MD0 Take across the issued short-attack
    * family. No placement, room number or actor handle is substituted. */
    gh_actor_motion *m = &enemy->motion.motion;
    const gh_actor_motion original = *m;
    gh_actor_model *model = &enemy->entry.initialize.model.model;
    uint8_t *parts = malloc(0x220u * model->part_count);
    CHECK(parts);
    for (unsigned j = 0; j < model->part_count; j++)
      memcpy(parts + j * 0x220, model->parts[j].bytes, 0x220);
    /* The same issuer must remain valid for deferred sound and FX.
     * A recycled handle, stale generation or truncated view cannot substitute. */
    const uint32_t handle = enemy->entry.handle;
    gh_object_source_witness birth = enemy->entry.resource.source;
    CHECK(gh_md0_wall_source_live(model, handle, &birth));
    CHECK(!gh_md0_wall_source_live(model, handle + 1u, &birth));
    birth.generation++;
    CHECK(!gh_md0_wall_source_live(model, handle, &birth));
    birth = enemy->entry.resource.source;
    birth.size--;
    CHECK(!gh_md0_wall_source_live(model, handle, &birth));
    birth = enemy->entry.resource.source;
    birth.owner = NULL;
    CHECK(!gh_md0_wall_source_live(model, handle, &birth));
    /* The standing death motion is selected before the mirror is
     * applied. A valid clip alone cannot authorize a crossed SEQ. */
    memcpy(e + 0x2f4, &(uint32_t){2}, 4);
    memset(e + 0x54a, 0, 2);
    for (unsigned mirror = 0; mirror < 2; ++mirror) {
      e[0x17c3] = (uint8_t)mirror;
      for (unsigned which = 0; which < 2; ++which) {
        const uint8_t *table = enemy->entry.resource.bytes + 0x338;
        const uint32_t mot = word(table + 8 * which), seq = word(table + 8 * which + 4);
        const uint32_t other = word(table + 8 * (1u - which) + 4);
        CHECK(gh_actor_motion_parameters_supported(&m->b, mot, seq, 0, 5, 2 * mirror));
        CHECK(!gh_actor_motion_parameters_supported(&m->b, mot, other, 0, 5, 2 * mirror));
        CHECK(!gh_actor_motion_parameters_supported(&m->b, mot, seq, 0, 5, 2 * (1u - mirror)));
        CHECK(!gh_actor_motion_parameters_supported(&m->b, mot, seq, 0, 2, 2 * mirror));
        CHECK(!gh_actor_motion_parameters_supported(&m->b, mot, seq, 0x3f800000, 5, 2 * mirror));
      }
    }
    const unsigned rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac, 0x21c};
    for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); i++)
      for (unsigned variant = 0; variant < 2; variant++) {
        *m = original;
        memcpy(e, saved, enemy->entry.object.view.size);
        for (unsigned j = 0; j < model->part_count; j++)
          memcpy(model->parts[j].bytes, parts + j * 0x220, 0x220);
        const uint8_t *row = enemy->entry.resource.bytes + rows[i];
        gh_actor_motion_call bind = {0};
        e[0x17c3] = 0;
        memcpy(e + 0x2f4, &(uint32_t){0x11500}, 4);
        memcpy(p + 0x2f4, &(uint32_t){0x10b00}, 4);
        memcpy(p + 0x5e8, &(uint32_t){37}, 4);
        memset(p + 0x5fc, 0, 4);
        init->heat[0x10] = 0;
        memset(e + 0x17cc, 0, 4);
        memset(e + 0x17b8, 1, 6);
        CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind, m, &m->b, word(row),
                                                             word(row + 4 + 4 * variant), 0, 10, 0, 1) &&
              !gh_actor_motion_call_step_002a8578(&bind));
        const float frame = rows[i] == 0x144 && !variant ? 18.0f : 0.0f;
        memcpy(e + 0x430, &frame, 4);
        close_sample_cue cue = {.actor = model};
        m->b.sound = close_sample_sound;
        m->b.sound_context = &cue;
        CHECK(!gh_actor_motion_sequence_002c7fd0(m, 1, GH_STATIC_BINARY32_REFERENCE, &pc));
        memcpy(e + 0x430, &(float){frame + 1}, 4);
        m->b.sound = sound;
        m->b.sound_context = sound_context;
        unsigned debit = death_half(e + 0x3ac) & 0x100u ? 20 : 10;
        if (frame == 18.0f)
          CHECK(debit == 20);
        const uint16_t hp = death_half(e + 0x548);
        CHECK(hp > debit);
        memcpy(e + 0x54a, &hp, 2);
        memcpy(e + 0x17ac, &(uint32_t){hp}, 4);
        const gh_game_mt before = init->random;
        CHECK(!gh_enemy202_damage_0028fb88(enemy, &player->view, (int)debit, &pc) && !pc &&
              death_half(e + 0x54a) == hp - debit && !memcmp(&before, &init->random, sizeof(before)));
        memcpy(e + 0x17b4, &debit, 4);
        memcpy(e + 0x2f4, &(uint32_t){debit == 20 ? 0x301 : 0x101}, 4);
        CHECK(gh_enemy_md0_combo19_recoil(enemy, &player->view));
        /* A valid binding alone cannot establish the current sample.
         * Corrupt the interval mask or its clock, then restore each. */
        e[0x3ac] ^= 8;
        CHECK(!gh_enemy_md0_combo19_recoil(enemy, &player->view));
        e[0x3ac] ^= 8;
        e[0x41c] ^= 1;
        CHECK(!gh_enemy_md0_combo19_recoil(enemy, &player->view));
        e[0x41c] ^= 1;
        CHECK(gh_enemy_md0_combo19_recoil(enemy, &player->view));
        m->original_call.candidate_offset++;
        CHECK(!gh_enemy_md0_combo19_recoil(enemy, &player->view));
        m->original_call.candidate_offset--;
        e[0x17ac]--;
        CHECK(!gh_enemy_md0_combo19_recoil(enemy, &player->view));
        e[0x17ac]++;
        enemy->entry.request.entry_number++;
        CHECK(!gh_enemy_md0_combo19_recoil(enemy, &player->view));
        enemy->entry.request.entry_number--;
      }
    *m = original;
    for (unsigned j = 0; j < model->part_count; j++)
      memcpy(model->parts[j].bytes, parts + j * 0x220, 0x220);
    free(parts);
    puts("PASS registered MD0 Give19 across short attack rows, alternate sequences and stale owners");
    continue;
  }
  if(producer!=3)CHECK(!check_registered_em00_square_owner(enemy,player,elf,elf_size,navigation,opacity));
  uint8_t published[0x64];memcpy(published,body->bytes,sizeof(published));
  if(producer==3){
   if(dependency==0x200&&enemy->entry.request.entry_number==20&&enemy->entry.b.work->room==0x100){
    CHECK(!check_retry_wave_counter(enemy,player,elf,elf_size,opacity,navigation,effects));
    memcpy(body->bytes,published,sizeof(published));
   }
   static const struct {unsigned row,rank;} md0[]={{0x2e0,2},{0x2e8,2},{0x2e8,1},{0x144,1}};
   for(unsigned i=0;i<(dependency==0x203?sizeof(r101_attached_rows)/sizeof(r101_attached_rows[0]):sizeof(md0)/sizeof(md0[0]));++i){
    CHECK(!check_r101_registered_take(enemy,player,dependency==0x203?r101_attached_rows[i]:md0[i].row,
        dependency==0x203?2:md0[i].rank,lb));
    memcpy(e,saved,enemy->entry.object.view.size);
    memcpy(body->bytes,published,sizeof(published));memcpy(init->heat,saved_heat,sizeof(saved_heat));
   }
   if(dependency==0x203){
    CHECK(!check_r101_registered_take(enemy,player,0x4e0,2,lb));
    memcpy(e,saved,enemy->entry.object.view.size);
    memcpy(body->bytes,published,sizeof(published));memcpy(init->heat,saved_heat,sizeof(saved_heat));
    CHECK(!check_r101_attached_take(owner,disc,room_bundle,effects,enemy,player,receiver));
   }
   memcpy(p,saved_player,player->view.size);
   /* Actual17221 parameters go through the existing ELF-backed2DA038,
    * never substitute stored760 for the source-present dynamic angle. */
   const uint32_t actual_from[3]={3228172785u,1060660188u,3253807125u};
   const uint32_t actual_to[3]={3228859575u,1060662968u,3252694613u};
   const uint32_t actual_heading=3186243979u;float from[3],to[3],heading,angle;
   memcpy(from,actual_from,12);memcpy(to,actual_to,12);memcpy(&heading,&actual_heading,4);
   CHECK(!gh_player_target_angle_002da038(elf,elf_size,from,to,heading,3.1415927f,&angle,&pc)&&fabsf(angle)<1.5707964f);
   uint32_t angle_bits;memcpy(&angle_bits,&angle,4);
   printf("registered recovery original17221 dynamic-angle bits%08X\n",angle_bits);
   const int16_t old_room=enemy->entry.b.work->room;
   gh_actor_model *model=&enemy->entry.initialize.model.model;gh_actor_model *identity=model->native_identity;
   for(unsigned expired=0;expired<10;++expired){
    memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
    memcpy(body->bytes,published,sizeof(published));memcpy(init->heat,saved_heat,sizeof(saved_heat));init->heat[0x10]=0;
    enemy->entry.b.work->room=0x105;model->native_identity=identity;
    memcpy(e+0x2f4,&(uint32_t){0x01016900},4);memcpy(e+0x548,&(uint32_t){(40u<<16)|74u},4);
    memset(e+0x54c,0,4);memcpy(e+0x3ac,&(uint16_t){0xc0},2);
    memcpy(e+0x16d0,&(uint32_t){0x24202402},4);memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
    memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);
    e[0x17b9]=(uint8_t)(dependency==0x203?0:1);e[0x17ba]=e[0x17bb]=e[0x17bc]=e[0x17bd]=1;
    memcpy(e+0x17c4,&(uint32_t){1},4);memcpy(e+0x17c8,&(uint32_t){0x000a2468},4);e[0x17bf]=2;
    memcpy(e+0x173c,&(uint32_t){expired==1?0u:0xbf4c3480u},4);memset(e+0x760,0,4);memset(e+0x104,0,4);
    memcpy(enemy->entry.object.view.alias_f0,(float[3]){0,0,0},12);
    memcpy(player->view.alias_f0,(float[3]){0,0,1},12);memcpy(p+0x5e8,&(uint32_t){29},4);memset(p+0x5fc,0,4);
    if(expired==2)memcpy(e+0x173c,&(float){1},4);
    if(expired==3)memcpy(e+0x173c,&(uint32_t){0x7fc00000},4);
    if(expired==4)memcpy(e+0x760,&(float){2},4);
    if(expired==5)memcpy(player->view.alias_f0,(float[3]){0,0,-1},12);
    if(expired==6)memcpy(e+0x16d4,&(uint32_t){0x08002000},4);
    if(expired==7)model->native_identity=NULL;
    if(expired==8)init->heat[0x10]=1;
    if(expired==9)enemy->entry.b.boot_elf=NULL;
    gh_game_mt_seed_0030f2b0(&init->random,123);const gh_game_mt expected=init->random;
    opening_counter_sound cue={.model=model,.actor=&enemy->entry.object.view};
    enemy->motion.motion.b.sound=opening_counter_cue;enemy->motion.motion.b.sound_context=&cue;
    gh_enemy202_hit_call call={0};gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc);
    if(expired>=2&&expired<9){CHECK(status&&!cue.attempts&&word(e+0x2f4)!=0x6f00);continue;}
    if(expired==9){
     CHECK(status&&pc==0x2da038&&call.phase==3&&death_half(e+0x54a)==28&&!cue.attempts&&
       word(e+0x17ac)==40&&!memcmp(&expected,&init->random,sizeof(expected)));
     enemy->entry.b.boot_elf=elf;memcpy(p+0x5e8,&(uint32_t){0},4);
     memcpy(player->view.alias_f0,(float[3]){0,0,-1},12);
     CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&pc==0x20b05c&&
       death_half(e+0x54a)==28&&!memcmp(&expected,&init->random,sizeof(expected)));
     memcpy(player->view.alias_f0,(float[3]){0,0,1},12);
     status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc);
    }
    CHECK(!status&&!pc&&call.phase==5&&call.reacted&&!cue.attempts&&word(e+0x2f4)==0x6f00&&
      death_half(e+0x54a)==40&&word(e+0x17ac)==40&&word(e+0x17c4)==1&&word(e+0x17c8)==0x000a2468&&e[0x17bf]==2&&
      !memcmp(&expected,&init->random,sizeof(expected)));
    CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&death_half(e+0x54a)==40&&
      word(e+0x2f4)==0x6f00&&!memcmp(&expected,&init->random,sizeof(expected)));
   }
   /* Published Give12 and registered MD0/39C: sound controls only the
    * pending boundary. Preserve selector-one and original rank RNG. */
   if (dependency == 0x200)
     for (unsigned approach = 0; approach < 2; ++approach)
       for (unsigned rank = 1; rank <= 5; ++rank) {
         memcpy(e, saved, enemy->entry.object.view.size);
         memcpy(p, saved_player, player->view.size);
         memcpy(body->bytes, published, sizeof(published));
         memcpy(init->heat, saved_heat, sizeof(saved_heat));
         init->heat[0x10] = 0;
         enemy->entry.b.boot_elf = elf;
         enemy->entry.b.work->room = old_room;
         model->native_identity = identity;
         /* Earlier helpers leave temporary sound callbacks; retain the real
     * entry motion and its live release provider for every bind. */
         enemy->motion.motion = guard_source_motion;
         gh_actor_motion *guard = &enemy->motion.motion;
         const uint8_t *row = enemy->entry.resource.bytes + 0x39c;
         gh_actor_motion_call bind = {0};
         CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind, guard, &guard->b, word(row),
                                                              word(row + 4), 0, 3, 0, 1) &&
               !gh_actor_motion_call_step_002a8578(&bind));
         guard->sequence_time = 23;
         guard->sequence_window = guard->step_dt = 1;
         memcpy(e + 0x41c, &(float){23}, 4);
         memcpy(e + 0x430, &(float){24}, 4);
         memcpy(e + 0x2f4, &(uint32_t){0x16900}, 4);
         memcpy(e + 0x548, &(uint32_t){(50u << 16) | 74u}, 4);
         memcpy(e + 0x3ac, &(uint16_t){0xc0}, 2);
         memset(e + 0x54c, 0, 4);
         memcpy(e + 0x16d0, &(uint32_t){0x24202402u | (approach ? 0x200u : 0)}, 4);
         memcpy(e + 0x16d4, &(uint32_t){0x08000000}, 4);
         memset(e + 0x770, 0, 4);
         memset(e + 0x1734, 0, 4);
         memset(e + 0x1740, 0, 4);
         memset(e + 0x17cc, 0, 4);
         memset(e + 0x17b9, 1, 5);
         e[0x17bf] = 2;
         e[0x17c3] = 0;
         memcpy(e + 0x17c4, &(uint32_t){1}, 4);
         memcpy(e + 0x17c8, &(uint32_t){0x000a2468}, 4);
         memcpy(e + 0x173c, &(float){7}, 4);
         memset(e + 0x760, 0, 4);
         memset(e + 0x104, 0, 4);
         memcpy(enemy->entry.object.view.alias_f0, (float[3]){0, 0, 0}, 12);
         memcpy(player->view.alias_f0, (float[3]){0, 0, 1}, 12);
         memcpy(p + 0x5e8, &(uint32_t){29}, 4);
         memset(p + 0x5fc, 0, 4);
         CHECK(death_half(body->bytes + 0x46) == 0x12 && word(body->bytes + 0x4c) == 12);
         gh_game_mt_seed_0030f2b0(&init->random, 123);
         gh_game_mt expected = init->random;
         uint32_t draw, timer = 0x40e00000;
         CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
         if (rank >= 3) {
           CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
           if (gh_frame_unit_bits_0030f518_word(draw) <= 0x3f000000u)
             timer = 0;
         }
         opening_counter_sound cue = {.model = model, .actor = &enemy->entry.object.view};
         guard->b.sound = opening_counter_cue;
         guard->b.sound_context = &cue;
         gh_enemy202_hit_call call = {0};
         CHECK(gh_enemy202_hit_0020a178(&call, enemy, &player->view, rank, &pc) ==
                   GH_ACTOR_MOTION_UNSUPPORTED &&
               pc == 0x2cba48 && cue.attempts == 1 && !call.reacted && call.effect == 0x12 &&
               word(e + 0x2f4) == 0x01006900 && death_half(e + 0x54a) == 50 && word(e + 0x17ac) == 50 &&
               word(e + 0x17b4) == 12 && word(e + 0x173c) == timer &&
               !memcmp(&expected, &init->random, sizeof(expected)));
         guard->original_call.candidate_offset += 4;
         CHECK(gh_enemy202_hit_0020a178(&call, enemy, &player->view, rank, &pc) ==
                   GH_ACTOR_MOTION_UNSUPPORTED &&
               pc == 0x274238 && cue.attempts == 1 && death_half(e + 0x54a) == 50 &&
               word(e + 0x17ac) == 50 && !memcmp(&expected, &init->random, sizeof(expected)));
         guard->original_call.candidate_offset -= 4;
         CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
         CHECK(!gh_enemy202_hit_0020a178(&call, enemy, &player->view, rank, &pc) && !pc &&
               call.phase == 5 && !call.reacted && cue.attempts == 2 && death_half(e + 0x54a) == 50 &&
               word(e + 0x173c) == timer && e[0x17bf] == draw % 3u && word(e + 0x17c4) == UINT32_MAX &&
               !death_half(e + 0x17c8) && !memcmp(&expected, &init->random, sizeof(expected)));
         CHECK(!gh_enemy202_hit_0020a178(&call, enemy, &player->view, rank, &pc) && cue.attempts == 2 &&
               death_half(e + 0x54a) == 50 && !memcmp(&expected, &init->random, sizeof(expected)));
       }
   enemy->motion.motion = guard_source_motion;
   enemy->entry.b.boot_elf=elf;enemy->entry.b.work->room=old_room;model->native_identity=identity;
   puts("PASS registered MD0/MD1 original nonpositive counter recovery: real Give12 ledger, dynamic-source angle, HP refund once, no MT/cue/reset; positive/NaN timer/rear/status/owner/Heat guarded and ELF/source-change retry preserved");
  }
  for(unsigned pose=0;pose<(producer==3?3u:2u);++pose)for(unsigned rear=0;rear<2;++rear){
   memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
   memcpy(body->bytes,published,sizeof(published));memcpy(init->heat,saved_heat,sizeof(saved_heat));init->heat[0x10]=0;
   memcpy(e+0x2f4,&(uint32_t){pose==2?0x00010101:pose?0x00010700:0x00011500},4);
   memcpy(e+0x548,&(uint32_t){(40u<<16)|74u},4);memset(e+0x54c,0,4);memset(e+0x3ac,0,2);
   memcpy(e+0x16d0,&(uint32_t){0x04200002},4);memcpy(e+0x16d4,&(uint32_t){0x08000400},4);
   memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);
   e[0x17b9]=(uint8_t)(dependency==0x203?0:1);e[0x17ba]=e[0x17bb]=e[0x17bc]=e[0x17bd]=1;e[0x17bf]=100;e[0x17c1]=0;
   memcpy(e+0x760,&(float){rear?2.0f:0.5f},4);memcpy(e+0x17c4,&(uint32_t){1},4);
   memcpy(e+0x17c8,&(uint16_t){10},2);memcpy(p+0x2f4,&(uint32_t){0x00010b00},4);
   memcpy(p+0x5e8,&(uint32_t){29},4);memset(p+0x5fc,0,4);
   uint32_t seed=1,draw[5];gh_game_mt expected;
   for(;;++seed){gh_game_mt_seed_0030f2b0(&expected,seed);
    for(unsigned k=0;k<3;++k)CHECK(!gh_game_mt_next_0030f348(&expected,&draw[k]));
    if(!(draw[2]&3u))break;
   }
   gh_game_mt_seed_0030f2b0(&init->random,seed);
   opening_counter_sound cue={.model=enemy->motion.motion.b.model,.actor=&enemy->entry.object.view};
   enemy->motion.motion.b.sound=opening_counter_cue;enemy->motion.motion.b.sound_context=&cue;
   gh_enemy202_hit_call call={0};gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc);
   if(rear){CHECK(!status&&!pc&&call.phase==5&&call.reacted&&!cue.attempts&&
     death_half(e+0x54a)==40-power&&!memcmp(&expected,&init->random,sizeof(expected)));}
   else{
    CHECK(!gh_game_mt_next_0030f348(&expected,&draw[3]));
    CHECK(status&&pc==0x2cba48&&call.counter.phase==1&&
      call.counter.sound.model==cue.model&&call.counter.sound.actor==cue.actor&&
      cue.attempts==1&&word(e+0x2f4)==0x01006900&&
      death_half(e+0x54a)==40&&word(e+0x173c)>=0x42200000u&&word(e+0x173c)<0x42300000u&&
      !memcmp(&expected,&init->random,sizeof(expected)));
    const uint32_t timer=word(e+0x173c);memcpy(e+0x54a,&(uint16_t){39},2);
    memcpy(p+0x5e8,&(uint32_t){0},4);CHECK(!gh_game_mt_next_0030f348(&expected,&draw[4]));
    CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&!pc&&call.phase==5&&
      cue.attempts==2&&death_half(e+0x54a)==39&&word(e+0x173c)==timer&&
      word(e+0x17c4)==UINT32_MAX&&!death_half(e+0x17c8)&&e[0x17bf]==draw[4]%3u&&
      !memcmp(&expected,&init->random,sizeof(expected)));
    CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&!pc&&call.phase==5&&
      cue.attempts==2&&death_half(e+0x54a)==39&&word(e+0x173c)==timer&&
      !memcmp(&expected,&init->random,sizeof(expected)));
    if(producer==1&&!pose){
     enemy->motion.motion.b.sound=sound;enemy->motion.motion.b.sound_context=sound_context;
     memcpy(player->view.alias_f0,location,12);
     CHECK(!check_registered_counter_retake(enemy,player));
     CHECK(!check_registered_counter_move(enemy,player,elf,elf_size,opacity,navigation));
    }
   }
  }
 }
 enemy->motion.motion.b.sound=sound;enemy->motion.motion.b.sound_context=sound_context;
 memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
 memcpy(body->bytes,saved_body,sizeof(saved_body));memcpy(init->heat,saved_heat,sizeof(saved_heat));init->random=saved_random;
 for(unsigned j=0;j<5;++j)memcpy(give[j].bytes,saved_give[j],0x50);
 enemy->entry.b.boot_elf=boot;enemy->entry.b.boot_elf_bytes=boot_size;free(saved);free(saved_player);
 puts("PASS real registered EM00 owner, ELF power0/4/13/29 -> collision Take (canonical dep200/203 Triangle included; cue contract only, not PCM), independent later skill29/0, attack+recovery poses, rear mandatoryMT, variant1 cue pause, HP/timer restored once and reset after cue");return 0;
}

#include "registered_md2_om307_fall_fixture.inc"
#include "registered_md2_om307_zero_retake_fixture.inc"
#include "registered_md2_om307_lethal_fixture.inc"

static int check_registered_om307_contact(gh_enemy_actor *enemy,gh_om_object *om,
 gh_om307_state *state,const gh_enemy_actor_bindings *b,gh_game_title_player *player,
 gh_hitarea_frame *ledger,const gh_hitarea_frame_bindings *lb,const uint8_t *elf,size_t elf_size)
{
 gh_game_init_state *init=b->entry.init;uint8_t *e=enemy->entry.object.view.bytes;
 gh_hitarea_object *body=&enemy->hitareas.units[0];uint32_t pc=0;
 CHECK(enemy->entry.request.dependency_kind==0x20a&&gh_enemy_entry_model_is_registered(&enemy->entry.initialize.model.model));
 uint8_t *saved=malloc(enemy->entry.object.view.size);CHECK(saved);memcpy(saved,e,enemy->entry.object.view.size);
 uint8_t old_body[0x64],old_matrix[64],old_position[12];memcpy(old_body,body->bytes,sizeof(old_body));
 memcpy(old_position,om->view.alias_f0,12);
 /* Fixture cleanup snapshots metadata; the tested source below is published
  * exclusively by the real collision/Take ledger, never assigned by a test. */
 gh_title_player_view *old_source=init->hitarea_native->last_hit_actors[body->index];
 uint8_t *matrix=state->common.model.parts[2].bytes+0x80;memcpy(old_matrix,matrix,64);
 const uint8_t *node,*center;gh_collision_pair_shape shape;
 CHECK(!gh_hitarea_node_at(body,0,&node,&shape)&&!gh_collision_pair_shape_position(&shape,&center));
 const uint32_t old_shape_flags=word(shape.record);
 memcpy(om->view.alias_f0,center,12);
 memset(matrix,0,64);for(unsigned i=0;i<4;++i)memcpy(matrix+i*20,&(float){1},4);memcpy(matrix+0x30,center,12);
 memcpy(e+0x54a,&(uint16_t){148},2);memcpy(e+0x2f4,&(uint32_t){0x00011500},4);
 memcpy(e+0x250,&(uint32_t){word(e+0x250)&~0x8000u},4);
 memset(e+0x54c,0,4);memset(body->bytes+0x60,0,4);
 CHECK(!gh_hitarea_object_set_active_001fd668(body,1,&pc));
 CHECK(!gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
   !gh_hitarea_frame_resume_bound_001fdfd8(init,b->entry.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
 const gh_title_player_view *source=NULL;
 CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&om->view&&
   death_half(body->bytes+0x46)==0x53&&word(body->bytes+0x4c)==10&&word(body->bytes+0x60)==3);
 uint8_t published[0x64];memcpy(published,body->bytes,sizeof(published));
 const gh_game_mt before=init->random;const uint32_t room=b->entry.work->room;
 uint8_t old_score[4];memcpy(old_score,b->entry.save.bytes+0x1c,4);
 gh_actor_model *identity=enemy->entry.initialize.model.model.native_identity;
 const uint8_t *resource=enemy->entry.initialize.model.resource;
 const unsigned om_stage=state->stage;const uint32_t producer_power=word(state->box_a.bytes+0x4c);
 const unsigned published_flag=enemy->entry.published;
 const uint8_t *old_elf=enemy->entry.b.boot_elf;const size_t old_elf_size=enemy->entry.b.boot_elf_bytes;
 enemy->entry.b.boot_elf=elf;enemy->entry.b.boot_elf_bytes=elf_size;
 for(unsigned test=0;test<14;++test){
  memcpy(e,saved,enemy->entry.object.view.size);memcpy(body->bytes,published,sizeof(published));
  memcpy(e+0x2f4,&(uint32_t){0x00011500},4);memcpy(e+0x54a,&(uint16_t){148},2);
  memset(e+0x54c,0,4);memcpy(e+0x3ac,&(uint16_t){0x10},2);
  memcpy(e+0x16d0,&(uint32_t){0x04200002},4);memcpy(e+0x16d4,&(uint32_t){0x08000400},4);
  memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);
  memset(e+0x17bc,0,1);e[0x17bd]=1;memset(e+0x17a4,0,8);
  init->random=before;b->entry.work->room=test==1?0x200:room;
  if(test==2)enemy->entry.initialize.model.model.native_identity=NULL;
  if(test==3)enemy->entry.initialize.model.resource=NULL;
  if(test==4)state->stage=7;
  if(test==5)memcpy(state->box_a.bytes+0x4c,&(uint32_t){9},4);
  if(test==6)enemy->entry.published=0;
  if(test==7)memcpy(body->bytes+0x60,&(uint32_t){1},4);
  if(test==8)memcpy(e+0x16d0,&(uint32_t){0x04202002},4);
  if(test==9)memcpy(e+0x16d4,&(uint32_t){0x08000440},4);
  if(test==10)memcpy(e+0x3ac,&(uint16_t){0x18},2);
  if(test==11)e[0x17bc]=1;
  if(test==12)memcpy(e+0x54a,&(uint16_t){0},2);
  if(test==13)memcpy(e+0x54a,&(uint16_t){10},2);
  gh_enemy202_hit_call call={0};gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc);
  if(test>=2){CHECK(status&&pc==0x20a178&&!memcmp(&before,&init->random,sizeof(before))&&
    death_half(e+0x54a)==(test==12?0:test==13?10:148)&&!word(e+0x17a4));}
  else{
   if(status)fprintf(stderr,"registered OM307 status%d pc%08X\n",status,pc);
   CHECK(!status&&call.reacted&&call.phase==5&&word(e+0x2f4)==0xa01&&death_half(e+0x54a)==138&&
     word(e+0x17ac)==148&&word(e+0x17a4)==10&&word(e+0x17a8)==10&&word(e+0x17b4)==10&&
     word(e+0x54c)==0x40400000&&!memcmp(&before,&init->random,sizeof(before)));
   CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&death_half(e+0x54a)==138&&
     word(e+0x17a4)==10&&!memcmp(&before,&init->random,sizeof(before)));
   memset((uint8_t *)b->entry.save.bytes+0x1c,0,4);memset(e+0x5b4,0,4);
   gh_game_mt expected=before;uint32_t draw;
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));const uint32_t stun=15u<<(draw&1u);
   for(unsigned i=0;i<3;++i)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   gh_enemy202_move move={.stage=2,.damage=call};
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&
     move.frontier==0x306838&&move.damage.phase==10&&death_half(e+0x54a)==138&&
     death_half(b->entry.save.bytes+0x1c)==24&&word(e+0x5b4)==stun&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&
     move.frontier==0x306838&&death_half(e+0x54a)==138&&word(e+0x17a4)==10&&
     death_half(b->entry.save.bytes+0x1c)==24&&word(e+0x5b4)==stun&&
     !memcmp(&expected,&init->random,sizeof(expected)));
  }
  enemy->entry.initialize.model.model.native_identity=identity;enemy->entry.initialize.model.resource=resource;
  state->stage=om_stage;memcpy(state->box_a.bytes+0x4c,&producer_power,4);enemy->entry.published=published_flag;
 }
 memcpy(e,saved,enemy->entry.object.view.size);memcpy(body->bytes,old_body,sizeof(old_body));
 init->hitarea_native->last_hit_actors[body->index]=old_source;
 memcpy(matrix,old_matrix,64);memcpy(om->view.alias_f0,old_position,12);
 memcpy(shape.record,&old_shape_flags,4);init->random=before;b->entry.work->room=room;
 memcpy((uint8_t *)b->entry.save.bytes+0x1c,old_score,4);
 enemy->entry.b.boot_elf=old_elf;enemy->entry.b.boot_elf_bytes=old_elf_size;free(saved);
 puts("PASS registered EM0A real OM307 Give53/10 ledger: two rooms, HP148->138/A01/cooldown3/zero Take MT, score24/stun1+impact3 MT once on retry and12 identity/branch negatives");
 return 0;
}

/* Second published Give53 during the phase-3 630 sample, including
 * retained calls after the original reaction overwrote 030A01. */
static int check_em03_fall_retake(gh_enemy_actor *enemy,gh_game_title_player *player,
 const uint8_t *elf,size_t elf_size)
{
 gh_enemy_entry *entry=&enemy->entry;
 gh_actor_motion *m=&enemy->motion.motion;
 gh_actor_model *model=&entry->initialize.model.model;
 uint8_t *p=entry->object.view.bytes;
 const gh_actor_motion original=*m;
 const gh_actor_model previous=*model;
 const gh_game_mt before=entry->b.init->random;
 const gh_object_view r=entry->resource;
 uint8_t *parts=malloc(0x220u*model->parts_allocated);
 CHECK(parts&&r.file_extent>=0x638&&elf_size>0x43256c-0xff000&&
   word(elf+0x432568-0xff000)==0x20dc50&&word(elf+0x431608-0xff000)==0x20bae0&&
   word(elf+0x4318c8-0xff000)==0x20c9a8&&word(elf+0x20cb18-0xff000)==0x0c0c73f8);
 for(unsigned i=0;i<model->parts_allocated;i++)memcpy(parts+i*0x220u,model->parts[i].bytes,0x220);
 p[0x17c3]=1;
 memcpy(p+0x2f4,&(uint32_t){0x20a01},4);
 gh_actor_motion_call fall={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&fall,m,&m->b,
    word(r.bytes+0x630),word(r.bytes+0x634),0,0,2,1)&&!gh_actor_motion_call_step_002a8578(&fall));
 p[0x2f6]=3;uint32_t pc=0;int ended=0;
 for(unsigned frame=0;frame<2;frame++){
  CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
  CHECK(death_half(p+0x3ac)==(frame?4:0)&&m->sequence_time==frame);
  const gh_actor_motion issued=*m;
  for(unsigned trial=0;trial<11;trial++){
   const unsigned hp=trial==1?10:trial==2?1:frame?31:21,remaining=hp>10?hp-10:0;
   *m=issued;
   memcpy(p+0x2f4,&(uint32_t){0x30a01},4);
   memcpy(p+0x54a,&(uint16_t){hp},2);memset(p+0x54c,0,4);
   memcpy(p+0x17ac,&(uint32_t){hp+10},4);memcpy(p+0x17b4,&(uint32_t){10},4);
   memcpy(p+0x17ca,&(uint16_t){6},2);
   memcpy(p+0x17a4,&(uint32_t){100},4);memcpy(p+0x17a8,&(uint32_t){200},4);
   if(trial==3)m->original_call.candidate_offset++;
   if(trial==4)m->original_call.release_previous=0;
   if(trial==5)p[0x17ac]--;
   if(trial==6)m->b.borrowed_resource_handle=1;
   if(trial==7)p[0x2f6]=2;
   if(trial==8)m->original_call.flags=0;
   if(trial==9)memcpy(p+0x54c,&(float){1.0f},4);
   memcpy(p+0x3ac,&(uint16_t){(frame^(trial==10))?4:0},2);
   gh_game_mt expected=before;entry->b.init->random=before;
   if(!frame&&!trial){uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));}
   gh_enemy202_hit_call call={0};
   for(unsigned retry=0;retry<2;retry++){
    const int status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc);
    CHECK(!memcmp(&entry->b.init->random,&expected,sizeof(expected)));
    if(trial==9){
     CHECK(!status&&!pc&&!call.phase&&death_half(p+0x54a)==hp&&word(p+0x17a4)==100&&
       word(p+0x54c)==0x3f800000&&word(p+0x2f4)==0x30a01);
     continue;
    }
    if(trial>=3){
     if(!status||pc!=0x20a178||call.phase||death_half(p+0x54a)!=hp||word(p+0x17a4)!=100)
      fprintf(stderr,"MD1 retake trial%u retry%u status%d pc%X phase%u hp%u points%u\n",
        trial,retry,status,pc,call.phase,death_half(p+0x54a),word(p+0x17a4));
     CHECK(status&&pc==0x20a178&&!call.phase&&death_half(p+0x54a)==hp&&word(p+0x17a4)==100);
     continue;
    }
    CHECK(!status&&!pc&&call.phase==5&&call.reacted&&call.effect==0x53&&word(p+0x2f4)==0xa01&&
      word(p+0x17ac)==hp&&death_half(p+0x54a)==remaining&&word(p+0x54c)==0x40400000&&
      word(p+0x17a4)==110&&word(p+0x17a8)==210&&death_half(p+0x17ca)==10);
   }
  }
  *m=issued;
  memcpy(p+0x3ac,&(uint16_t){frame?4:0},2);
 }
 entry->b.init->random=before;
 for(unsigned i=0;i<model->parts_allocated;i++)memcpy(model->parts[i].bytes,parts+i*0x220u,0x220);
 *m=original;*model=previous;free(parts);
 puts("PASS MD1 630 SEQ0/4 live and lethal OM307 retakes, one or zero draws, cooldown and seven invalid witnesses");
 return 0;
}
static int check_om307_counter_contact(gh_disc *disc,const gh_bundle *room_bundle,
 const gh_room_state *room,const gh_enemy_actor_bindings *b,gh_enemy_actor *enemy,
 gh_game_title_player *player,const gh_hitarea_object player_give[5],
 gh_hitarea_frame *ledger,const gh_hitarea_frame_bindings *lb,const uint8_t *elf,size_t elf_size,gh_enemy_actor *registered)
{
 uint8_t *e=enemy->entry.object.view.bytes,*p=player->view.bytes;
 gh_hitarea_object *body=&enemy->hitareas.units[0];gh_game_init_state *init=b->entry.init;
 uint8_t *saved=malloc(enemy->entry.object.view.size),*saved_player=malloc(player->view.size);
 CHECK(saved&&saved_player);memcpy(saved,e,enemy->entry.object.view.size);memcpy(saved_player,p,player->view.size);
 uint8_t saved_body[0x64],saved_heat[sizeof(init->heat)],saved_save[0xb0];
 CHECK(b->entry.save.bytes&&b->entry.save.size>=sizeof(saved_save));
 memcpy(saved_body,body->bytes,sizeof(saved_body));memcpy(saved_heat,init->heat,sizeof(saved_heat));
 memcpy(saved_save,b->entry.save.bytes,sizeof(saved_save));const gh_game_mt old_mt=init->random;
 const gh_enemy_request request=enemy->entry.request;
 const gh_motion_sound_consumer old_sound=enemy->motion.motion.b.sound;void *old_context=enemy->motion.motion.b.sound_context;
 const uint8_t *old_elf=enemy->entry.b.boot_elf;const size_t old_elf_size=enemy->entry.b.boot_elf_bytes;
 enemy->entry.b.boot_elf=elf;enemy->entry.b.boot_elf_bytes=elf_size;
 uint32_t *player_masks[5],saved_masks[5];uint32_t pc=0;
 for(unsigned i=0;i<5;++i){const uint8_t *node;gh_collision_pair_shape shape;
  CHECK(!gh_hitarea_node_at(&player_give[i],0,&node,&shape)&&
    !gh_collision_pair_shape_mode_pointer(&shape,&player_masks[i]));
  saved_masks[i]=*player_masks[i];CHECK(!gh_hitarea_object_set_active_001fd668(&player_give[i],0,&pc));}
 size_t file_size;uint8_t *file=load(disc,"om/om07.dat",&file_size);CHECK(file);
 gh_stage_slots slots={0};gh_game_objects *objects;int original;
 CHECK(!gh_game_objects_create(&slots,0,&objects)&&!gh_stage_slots_reset(&slots,NULL)&&
   !gh_game_objects_add_pinned_001fece0(objects,0x307,file,file_size,&original)&&original&&
   !gh_game_objects_set_file_extent(objects,0x307,file,file_size));
 gh_scene_dynamic_owner dynamic={0};CHECK(!gh_scene_dynamic_bind(&dynamic,b->actors,b->entry.packet_heap));
 gh_om_door_shared shared={0};CHECK(!gh_om_door_shared_from_elf(&shared,elf,elf_size));
 gh_om_initializer_bindings initializer={.work=b->entry.work,.packet_heap=b->entry.packet_heap,
   .fog_rgb=b->entry.fog_rgb,.init=init,.shapes=&b->shapes,.dynamic=&dynamic,.door_shared=&shared,.player=&player->view};
 uint8_t serial=0;gh_object_resource_bindings resources={0};
 gh_om_factory_bindings bindings={.pools=b->entry.pools,.work=b->entry.work,.room_state=room,
   .objects=objects,.room_objects=b->entry.room_objects,.factory_serial=&serial,.resources=&resources,.initializer=&initializer};
 gh_om_factory factory={0};CHECK(!gh_om_factory_bind(&factory,&bindings,1));
 gh_bundle_entry oms;gh_om_scene_placements placements={0};gh_om_placement_record row;
 CHECK(!gh_bundle_find(room_bundle,"OMS",0,&oms)&&
   gh_om_scene_bind_001c3cb8(&placements,&oms,&original)==GH_PLACE_UNSUPPORTED&&
   !gh_om_scene_record_at(&placements,24,&row)&&row.type==0x307);
 gh_scene_placement_status created=gh_om_factory_create_record(&factory,&row,&original);
 if(created)fprintf(stderr,"OM307 fixture create%d pc%08X\n",created,factory.frontier);
 CHECK(!created&&original&&factory.count==1);
 gh_om_object *om=&factory.objects[0];gh_om307_state *state=(gh_om307_state *)om->initialization;
 CHECK(state->stage==8&&om->view.size==0xce0&&om->view.original_vtable214==0x423608&&
   state->box_a.group==1&&state->box_a.bytes[0x46]==0x53&&word(state->box_a.bytes+0x4c)==10);
 /* Position the real authored bone-bound box over the real EMS body. The
  * later source pose changes exercise2DA038 without rewriting ledger owners. */
 const uint8_t *node,*center;gh_collision_pair_shape target_shape;
 CHECK(!gh_hitarea_node_at(body,0,&node,&target_shape)&&!gh_collision_pair_shape_position(&target_shape,&center));
 uint8_t *matrix=state->common.model.parts[2].bytes+0x80;
 memset(matrix,0,64);for(unsigned i=0;i<4;++i)memcpy(matrix+i*20,&(float){1},4);
 memcpy(matrix+0x30,center,12);memcpy(om->view.bytes+0x2f4,&(uint32_t){0x00000102},4);
 CHECK(!gh_hitarea_object_set_active_001fd668(&state->box_a,1,&pc)&&
   !gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
   !gh_hitarea_frame_resume_bound_001fdfd8(init,b->entry.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
 const gh_title_player_view *source=NULL;
 CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&om->view&&
   word(body->bytes+0x40)==UINT32_MAX&&death_half(body->bytes+0x44)==0&&
   death_half(body->bytes+0x46)==0x53&&word(body->bytes+0x4c)==10&&word(body->bytes+0x60)==3);
 uint8_t published[0x64];memcpy(published,body->bytes,sizeof(published));
 gh_title_player_view *published_source=init->hitarea_native->last_hit_actors[body->index];
 CHECK(!check_registered_om307_contact(registered,om,state,b,player,ledger,lb,elf,elf_size));
 CHECK(!check_registered_md2_om307_lethal(registered,om,state,b,player,ledger,lb,elf,elf_size,room_bundle,disc));
 memcpy(body->bytes,published,sizeof(published));
 init->hitarea_native->last_hit_actors[body->index]=published_source;
 const uint32_t om_vtable=om->view.original_vtable214;const size_t om_size=om->view.size;
 for(unsigned test=0;test<20;++test){
  memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
  memcpy(body->bytes,published,sizeof(published));enemy->entry.request=request;
  om->view.original_vtable214=om_vtable;om->view.size=om_size;
  memcpy(om->view.bytes+0x214,&om_vtable,4);memcpy(om->view.bytes+0x2fe,&(uint16_t){0x307},2);
  memcpy(om->view.bytes+0x2f4,&(uint32_t){0x102},4);
  memcpy(e+0x2f4,&(uint32_t){0x01016900},4);memcpy(e+0x54a,&(uint16_t){16},2);memset(e+0x54c,0,4);
  memset(e+0x3ac,0,2);memcpy(e+0x16d0,&(uint32_t){0x04202402},4);memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
  memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);memset(e+0x770,0,4);
  memcpy(e+0x173c,&(uint32_t){test==1?0u:1103237182u},4);memcpy(e+0x760,&(float){.1f},4);
  memcpy(e+0x17c4,&(uint32_t){1},4);memcpy(e+0x17c8,&(uint16_t){0x2468},2);
  e[0x17bc]=e[0x17bd]=1;e[0x17be]=0x5a;e[0x17bf]=2;
  memset(init->heat,0,sizeof(init->heat));memset(p+0x5fc,0,4);
  /* The player's deliberately opposite pose distinguishes a real OM source
   * angle from accidentally reusing PL00 in the counter's frontal test. */
  memcpy(e+0x104,&(float){0},4);float origin[3]={0,0,0},target[3]={0,0,test==2?-1.f:1.f};
  memcpy(enemy->entry.object.view.alias_f0,origin,12);memcpy(om->view.alias_f0,target,12);
  target[2]=-target[2];memcpy(player->view.alias_f0,target,12);
  gh_game_mt_seed_0030f2b0(&init->random,12);gh_game_mt expected=init->random;uint32_t draw;
  if(test==3)memcpy(e+0x640,&(uint16_t){18},2);
  if(test==4)enemy->entry.request.object_kind=0x201;
  if(test==5)enemy->entry.request.entry_number=18;
  if(test==6)e[0x1650]=5;
  if(test==7)memcpy(e+0x16c4,&(uint32_t){6},4);
  if(test==8)om->view.original_vtable214=0;
  if(test==9)memset(om->view.bytes+0x214,0,4);
  if(test==10)memcpy(om->view.bytes+0x2fe,&(uint16_t){0x303},2);
  if(test==11)om->view.size=0xcdf;
  if(test==12)memcpy(om->view.bytes+0x2f4,&(uint32_t){0x302},4);
  if(test==13)memcpy(body->bytes+0x4c,&(uint32_t){9},4);
  if(test==14)memset(body->bytes+0x40,0,4);
  if(test==15)memcpy(body->bytes+0x44,&(uint16_t){10},2);
  if(test==16)memcpy(e+0x2f4,&(uint32_t){0x01026900},4);
  if(test==17)init->heat[0x10]=1;
  if(test==18)memcpy(p+0x5fc,&(uint32_t){1},4);
  opening_counter_sound cue={.model=enemy->motion.motion.b.model,.actor=&enemy->entry.object.view};
  enemy->motion.motion.b.sound=opening_counter_cue;enemy->motion.motion.b.sound_context=&cue;
  gh_enemy202_hit_call call={0};gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,test==19?2u:1u,&pc);
  if(test>=3){CHECK(status&&!cue.attempts&&death_half(e+0x54a)==16&&!memcmp(&expected,&init->random,sizeof(expected)));continue;}
  if(test==0){
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   if(!status||pc!=0x2cba48)fprintf(stderr,"OM307 frontal status%d pc%08X state%08X\n",status,pc,word(e+0x2f4));
   CHECK(status&&pc==0x2cba48&&call.phase==33&&!call.reacted&&cue.attempts==1&&
    death_half(e+0x54a)==16&&word(e+0x17ac)==16&&word(e+0x173c)==1103237182u&&
    word(e+0x54c)==0x40400000u&&word(e+0x2f4)==0x01006900&&
    word(e+0x17c4)==1&&death_half(e+0x17c8)==0x2468&&e[0x17bf]==2&&
    !memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&
    !gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&!call.reacted&&call.phase==5&&
    cue.attempts==2&&word(e+0x17c4)==UINT32_MAX&&word(e+0x17c8)==0x000a0000&&
    e[0x17be]==0x5a&&e[0x17bf]==draw%3u&&!memcmp(&expected,&init->random,sizeof(expected)));
  }else{
   if(test==2)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   if(status)fprintf(stderr,"OM307 true%u status%d pc%08X state%08X\n",test,status,pc,word(e+0x2f4));
   CHECK(!status&&!pc&&call.reacted&&call.phase==5&&!cue.attempts&&
    word(e+0x2f4)==(test==1?0x6f00u:0xa01u)&&death_half(e+0x54a)==(test==1?16:6)&&
    word(e+0x54c)==0x40400000u&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
  const gh_game_mt completed=init->random;const uint32_t hp=word(e+0x548),state_word=word(e+0x2f4);
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&word(e+0x548)==hp&&
    word(e+0x2f4)==state_word&&!memcmp(&completed,&init->random,sizeof(completed)));
  if(test==2){
   /* Execute the real Move post cursor. Stop at the deliberately unbound
    * effect consumer, after score, stun and all three impact-position draws. */
   memset((uint8_t *)b->entry.save.bytes+0x1c,0,4);memcpy(e+0x5b4,&(uint32_t){0},4);
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));const uint32_t stun=15u<<(draw&1u);
   for(unsigned i=0;i<3;++i)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   gh_enemy202_move move={.stage=2,.damage=call}; /* actual HIT_CHECK cursor */
   status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
   if(move.frontier!=0x306838)fprintf(stderr,"OM307 post status%d pc%08X phase%u\n",status,move.frontier,move.damage.phase);
   CHECK(status&&move.frontier==0x306838&&move.damage.phase==10&&
    death_half(b->entry.save.bytes+0x1c)==24&&word(e+0x5b4)==stun&&
    !memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&
    move.frontier==0x306838&&death_half(b->entry.save.bytes+0x1c)==24&&word(e+0x5b4)==stun&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  }
 }
 /* Expose just the original depleted-hit table. The no-guard path
  * must still work with all geometry and angle data inaccessible. */
 enum { header_size = 52 + 32, table_size = 0x55 * 4 };
 uint8_t table_elf[header_size + table_size] = {0};
 const uint8_t *depleted = gh_elf_file_span(elf, elf_size, 0x431620, table_size);
 CHECK(depleted);
 memcpy(table_elf, elf, 52);
 memcpy(table_elf + 28, &(uint32_t){52}, 4);
 memcpy(table_elf + 42, (const uint16_t[]){32, 1}, 4);
 memcpy(table_elf + 52, (const uint32_t[]){1, header_size, 0x431620, 0, table_size, table_size, 4, 4}, 32);
 memcpy(table_elf + header_size, depleted, table_size);
 CHECK(gh_elf_file_span(table_elf, sizeof(table_elf), 0x431620, table_size) == table_elf + header_size);
 CHECK(!gh_elf_file_span(table_elf, sizeof(table_elf), 0x2da038, 4));
 /* Actual2512 uses a NEW Give53 request during phase3 of A01. The
  * original death table precedes CAC8, even with17BC=1 and a live timer. */
 for(unsigned test=0;test<18;++test){
  memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
  memcpy(body->bytes,published,sizeof(published));enemy->entry.request=request;
  om->view.size=om_size;om->view.original_vtable214=om_vtable;
  memcpy(om->view.bytes+0x214,&om_vtable,4);memcpy(om->view.bytes+0x2fe,&(uint16_t){0x307},2);
  const int initial_dead=test==4||test==16;
  memcpy(om->view.bytes+0x2f4,&(uint32_t){initial_dead?0x202u:0x102u},4);
  const uint16_t hp=test==0?1:test==2?10:test==3?11:initial_dead?0:6;
  const unsigned rank=test==15?3:initial_dead?2:1;
  memcpy(e+0x2f4,&(uint32_t){0x00030a01},4);memcpy(e+0x54a,&hp,2);memset(e+0x54c,0,4);
  memset(e+0x3ac,0,2);memcpy(e+0x16d0,&(uint32_t){0x04210002},4);memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
  memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);memset(e+0x770,0,4);
  const uint32_t timer=initial_dead?1080068688u:1087391016u;
  memcpy(e+0x173c,&timer,4);memcpy(e+0x17ac,&(uint32_t){initial_dead?6u:16u},4);
  memcpy(e+0x17a4,&(uint32_t){100},4);memcpy(e+0x17a8,&(uint32_t){200},4);
  memcpy(e+0x17c4,&(uint32_t){UINT32_MAX},4);memset(e+0x17c8,0,2);
  memcpy(e+0x17ca,&(uint16_t){7},2);e[0x17bc]=1;e[0x17bd]=test==16?2:1;
  memcpy(e+0x16e8,&(uint32_t){77},4);memset(e+0x16ec,0,4);
  memset(init->heat,0,sizeof(init->heat));memset(p+0x5fc,0,4);
  gh_game_mt_seed_0030f2b0(&init->random,12);gh_game_mt expected=init->random;
  enemy->entry.b.boot_elf=table_elf;
  enemy->entry.b.boot_elf_bytes=sizeof(table_elf);
  if(test==5)e[0x2f6]=2;if(test==6)e[0x2f7]=1;
  if(test==7)memcpy(e+0x16d0,&(uint32_t){0x04200002},4);
  if(test==8)memcpy(e+0x3ac,&(uint16_t){4},2);
  if(test==9)memcpy(e+0x3ac,&(uint16_t){0x100},2);
  if(test==10)init->heat[0x10]=1;if(test==11)memcpy(p+0x5fc,&(uint32_t){1},4);
  if(test==12)memcpy(om->view.bytes+0x2fe,&(uint16_t){0x303},2);
  if(test==13)om->view.original_vtable214=0;
  if(test==14)memcpy(body->bytes+0x4c,&(uint32_t){9},4);
  if(test==17)memcpy(om->view.bytes+0x2f4,&(uint32_t){0x302},4);
  opening_counter_sound cue={.model=enemy->motion.motion.b.model,.actor=&enemy->entry.object.view};
  enemy->motion.motion.b.sound=opening_counter_cue;enemy->motion.motion.b.sound_context=&cue;
  gh_enemy202_hit_call call={0};
  gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,rank,&pc);
  if(test>=3&&!initial_dead){CHECK(status&&!cue.attempts&&death_half(e+0x54a)==hp&&!memcmp(&expected,&init->random,sizeof(expected)));continue;}
  CHECK(!status&&!pc&&call.reacted&&call.phase==5&&call.effect==0x53&&
   word(e+0x2f4)==0x0a01&&!death_half(e+0x54a)&&word(e+0x17ac)==hp&&word(e+0x17b4)==10&&
   word(e+0x17a4)==110&&word(e+0x17a8)==210&&word(e+0x54c)==0x40400000&&
   word(e+0x173c)==timer&&word(e+0x16d0)==0x04210002u&&word(e+0x16d4)==0x08000000u&&word(e+0x16e8)==77&&
   word(e+0x17c4)==UINT32_MAX&&!death_half(e+0x17c8)&&death_half(e+0x17ca)==10&&
   !cue.attempts&&death_half(p+0x54a)==death_half(saved_player+0x54a)&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,rank,&pc)&&!death_half(e+0x54a)&&
   word(e+0x17a4)==110&&word(e+0x17a8)==210&&!memcmp(&expected,&init->random,sizeof(expected)));
  enemy->entry.b.boot_elf=elf;enemy->entry.b.boot_elf_bytes=elf_size;
  memset((uint8_t *)b->entry.save.bytes+0x1c,0,4);memset(e+0x5b4,0,4);
  if(rank==2)memcpy((uint8_t *)b->entry.save.bytes+0x1c,&(uint16_t){1000},2);
  const unsigned score=rank==2?1019:24;
  uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));const uint32_t stun=15u<<(draw&1u);
  for(unsigned i=0;i<3;++i)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  gh_enemy202_move move={.stage=2,.damage=call};
  status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  if(move.frontier!=0x306838)fprintf(stderr,"OM307 lethal%u post status%d pc%08X phase%u\n",hp,status,move.frontier,move.damage.phase);
  CHECK(status&&move.frontier==0x306838&&move.damage.phase==10&&
   death_half(b->entry.save.bytes+0x1c)==score&&word(e+0x5b4)==stun&&!death_half(e+0x54a)&&
   !memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&move.frontier==0x306838&&
   death_half(b->entry.save.bytes+0x1c)==score&&word(e+0x5b4)==stun&&!death_half(e+0x54a)&&
   word(e+0x17a4)==110&&word(e+0x17a8)==210&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 enemy->entry.b.boot_elf=elf;enemy->entry.b.boot_elf_bytes=elf_size;
 /* Use the original box publication, after the negative cases above. */
 memcpy(body->bytes,published,sizeof(published));
 memcpy(om->view.bytes+0x2f4,&(uint32_t){0x102},4);
 enemy->motion.motion.b.sound=old_sound;enemy->motion.motion.b.sound_context=old_context;
 CHECK(!check_em03_fall_retake(enemy,player,elf,elf_size));
 puts("PASS real OM307 Give53 A01phase3: HP1/6/10 to0 and new HP0/sourcephase2/rank2 TakeTrue, savedHP0 skips pressure,0TakeMT then original score16/stun1+impact3MT, no repeated HP/points/draws on retry,13 strict negatives");
 om->view.size=om_size;om->view.original_vtable214=om_vtable;memcpy(om->view.bytes+0x214,&om_vtable,4);
 CHECK(!gh_om_factory_release(&factory)&&!gh_scene_dynamic_release(&dynamic));
 gh_game_objects_destroy(objects);free(file);
 for(unsigned i=0;i<5;++i)*player_masks[i]=saved_masks[i];
 memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
 /* Last-source ownership also lives in the native ledger, beyond guest
  * bytes. Republish the caller's real PL00 contact after freeing OM307. */
 CHECK(!gh_player_attack_hitarea_0010a438(&player->view,player_give,&pc)&&
   !gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
   !gh_hitarea_frame_resume_bound_001fdfd8(init,b->entry.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc)&&
   !gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view);
 memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,player->view.size);
 memcpy(body->bytes,saved_body,sizeof(saved_body));memcpy(init->heat,saved_heat,sizeof(saved_heat));
 memcpy((uint8_t *)b->entry.save.bytes,saved_save,sizeof(saved_save));init->random=old_mt;enemy->entry.request=request;
 enemy->entry.b.boot_elf=old_elf;enemy->entry.b.boot_elf_bytes=old_elf_size;
 enemy->motion.motion.b.sound=old_sound;enemy->motion.motion.b.sound_context=old_context;
 free(saved);free(saved_player);
 puts("PASS real OM07/OM307 A-box Give53 ledger: source angle, original3 cooldown/nonplayer10, counter returnfalse two MT/cue retry, rearA01, true score16/stun15or30/three impact MT and exact-once retry, 17 identity negatives");
 return 0;
}

#include "released_formation_effect_fixture.inc"
#include "registered_ground_retirement_fixture.inc"
#include "released_formation_take_fixture.inc"
#include "registered_square_lethal_fixture.inc"
#include "r102_amplified_fixture.h"


#include "registered_em00_airborne_square.inc"

/* Original AT0B EM00: real factory, resource registration and Square ledger.
 * Only the contact pose/HP are controlled inputs of this narrow Take fixture. */
static int check_r102_seven_amplified(const gh_enemy_actor_bindings *bindings,
 gh_disc *disc,const gh_bundle *room_bundle,const gh_effect_create_bindings *effects,
 gh_game_title_player *player,const gh_hitarea_object give[5],gh_hitarea_frame *ledger,
 const gh_hitarea_frame_bindings *lb,const gh_room_state *room,const void *elf,size_t elf_size)
{
 gh_enemy_actor_bindings b=*bindings;gh_game_init_state *init=b.entry.init;
 const uint16_t old_room=b.entry.work->room;const gh_game_mt random=init->random;
 const uint32_t manager=word(init->enemies+0x514);uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));
 uint8_t old_player[GH_TITLE_PLAYER_BYTES],old_give[5][0x50];memcpy(old_player,player->view.bytes,sizeof(old_player));
 for(unsigned i=0;i<5;++i)memcpy(old_give[i],give[i].bytes,0x50);
 b.entry.work->room=0x102;b.entry.boot_elf=elf;b.entry.boot_elf_bytes=elf_size;
 /* Give the pressure timer its own pool so the five attached emitters
  * are retired with this factory before returning to the outer battle. */
 size_t core_size;uint8_t *core=load(disc,"etc/core.dat",&core_size);
 gh_game_effects *local=calloc(1,sizeof(*local));
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 CHECK(core&&local&&esp&&emit&&!gh_game_effects_initialize_00305a68(
     local,esp,0x100180,emit,0x26060,core,core_size,room_bundle));
 gh_effect_create_bindings owned=*effects;
 owned.storage=(gh_effect_release_bindings){.effects=local,.esp=esp,.esp_bytes=0x100180,
     .emitters=emit,.emitter_bytes=0x26060};
 b.entry.effects=local;
 gh_enemy_request request={.object_kind=0x202,.dependency_kind=0x200,.entry_number=7,
  .appearance=0,.position_xyz={0x447a0000,0,0x447a0000}};
 gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));CHECK(enemy);gh_game_title_player *original=NULL;
 CHECK(!gh_enemy_actor_enter_002905d0(enemy,&b,&request,0,0,&original)&&original==&enemy->entry.object&&
  gh_enemy_entry_model_is_registered(&enemy->entry.initialize.model.model));
 uint8_t *e=enemy->entry.object.view.bytes,*p=player->view.bytes;
 uint8_t *saved=malloc(enemy->entry.object.view.size);CHECK(saved);memcpy(saved,e,enemy->entry.object.view.size);
 gh_hitarea_object *body=&enemy->hitareas.units[0];const uint8_t *node,*center;gh_collision_pair_shape shape;uint32_t pc=0;
 CHECK(!gh_hitarea_node_at(body,0,&node,&shape)&&!gh_collision_pair_shape_position(&shape,&center));
 float xyz[3];memcpy(xyz,center,12);xyz[1]-=.75f;float matrix[16]={0};for(unsigned i=0;i<4;++i)matrix[5*i]=1;
 memcpy(p+0x80,matrix,64);memcpy(p+0xb0,xyz,12);memcpy(player->view.alias_f0,xyz,12);memset(p+0x100,0,12);
 p[0x3ac]=2;memcpy(p+0x1610,&(float){1},4);memset(p+0x5fc,0,4);
 memcpy(p+0x2f4,&(uint32_t){0x00010b00},4);memcpy(p+0x5e8,&(uint32_t){0},4);
 for(unsigned i=0;i<2;++i){memcpy(p+0x1660+4*i,&(uint32_t){1},4);memcpy(p+0x1668+4*i,&(uint32_t){3},4);
  memcpy(p+0x1670+4*i,&(uint32_t){7},4);memset(p+0x1678+4*i,0,4);memcpy(p+0x1680+2*i,&(uint16_t){100},2);}
 CHECK(!gh_hitarea_object_set_active_001fd668(&give[4],0,&pc)&&
  !gh_hitarea_frame_resume_bound_001fdfd8(init,b.entry.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
 memset(e+0x54c,0,4);CHECK(!gh_hitarea_object_set_active_001fd668(body,1,&pc));
 CHECK(!gh_player_attack_hitarea_0010a438(&player->view,give,&pc)&&
  !gh_collision_pairs_step_002b9d58(b.shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
  !gh_hitarea_frame_resume_bound_001fdfd8(init,b.entry.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
 const gh_title_player_view *source=NULL;CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view&&
  death_half(body->bytes+0x46)==7&&word(body->bytes+0x4c)==3&&death_half(body->bytes+0x44)==100);
 uint8_t published[0x64];memcpy(published,body->bytes,sizeof(published));
 const gh_actor_motion_bindings motion=enemy->motion.motion.b;const uint8_t was_published=enemy->entry.published;
 CHECK(room&&room->active&&room->size>=0x1614);const uint32_t defeats=word(room->active+0x1610);
 CHECK(!check_registered_airborne_square(enemy,player));
 for(unsigned pose=0;pose<2;++pose)for(unsigned bad=0;bad<4;++bad){
  memcpy(e,saved,enemy->entry.object.view.size);memcpy(body->bytes,published,sizeof(published));
  enemy->motion.motion.b=motion;enemy->entry.published=was_published;
  init->random=random;memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;memset(init->heat+4,0,4);
  memcpy(init->enemies+0x514,&(uint32_t){0},4);memcpy(e+0x16c4,&(uint32_t){2},4);
  memcpy(e+0x2f4,&(uint32_t){pose?0x00014b00:0x00011500},4);
  const uint16_t hp=bad==1?1:15;memcpy(e+0x54a,&hp,2);memset(e+0x54c,0,4);
  memcpy(e+0x3ac,&(uint16_t){0x180},2);memset(e+0x17ca,0,2);
  memcpy(e+0x16d0,&(uint32_t){0x24200002},4);memcpy(e+0x16d4,&(uint32_t){0x08000400},4);
  memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);
  e[0x17b9]=e[0x17ba]=e[0x17bb]=e[0x17bc]=e[0x17bd]=1;e[0x17bf]=0;
  if(bad==2)enemy->motion.motion.b.resource=NULL;
  gh_title_player_view copied=player->view;const gh_title_player_view *consumer=bad==3?&copied:&player->view;
  gh_enemy202_hit_call call={0};gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,consumer,1,&pc);
  if(status&&bad<2)fprintf(stderr,"seven Take pose%u case%u status%d pc%08X call%u hp%u state%08X power%u\n",
    pose,bad,status,pc,call.phase,death_half(e+0x54a),word(e+0x2f4),word(e+0x17b4));
  if(bad>=2)CHECK(status&&word(e+0x2f4)!=1u);
  else{
   CHECK(!status&&!pc&&call.phase==5&&call.reacted&&word(e+0x17b4)==6&&word(e+0x17ac)==hp&&
    death_half(e+0x54a)==(bad==1?0:9)&&word(e+0x2f4)==(bad==1?2u:0x101u));
   /* Original20BD94 default(dep200) amplifiedGive07 selects01/01;
    * matched20D140 rejectsSEQ100 before touching the counter or MT. */
   gh_game_mt expected_probe=random;uint32_t probe_word;
   /* Alive selector1 CAC8 draws before its SEQ100 return. CD00 and
    * D140 then decline without a draw; the dead-HP arm skips the probes. */
   if(!bad)CHECK(!gh_game_mt_next_0030f348(&expected_probe,&probe_word));
   CHECK(!e[0x17bf]&&!memcmp(&expected_probe,&init->random,sizeof(expected_probe)));
   const gh_game_mt after=init->random;const uint32_t state=word(e+0x2f4),health=word(e+0x548);
   CHECK(!gh_enemy202_hit_0020a178(&call,enemy,consumer,1,&pc)&&word(e+0x2f4)==state&&word(e+0x548)==health&&
    !memcmp(&after,&init->random,sizeof(after)));
   if(!bad)CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(e+0x5b4)>=30);
  }
  CHECK(word(room->active+0x1610)==defeats);
 }
 enemy->motion.motion.b=motion;enemy->entry.published=was_published;memcpy(e,saved,enemy->entry.object.view.size);
 memcpy(body->bytes,published,sizeof(published));
 CHECK(!check_air_recovery_entry(enemy,player,elf,elf_size,&owned)&&word(room->active+0x1610)==defeats);
 free(saved);
 gh_effect_create_forget_on_owner_destroy(local);
 CHECK(!gh_enemy_actor_shutdown_native(enemy));free(enemy);
 free(local);free(esp);free(emit);free(core);
 b.entry.work->room=old_room;init->random=random;memcpy(init->heat,heat,sizeof(heat));memcpy(init->enemies+0x514,&manager,4);
 memcpy(p,old_player,sizeof(old_player));for(unsigned i=0;i<5;++i)memcpy(give[i].bytes,old_give[i],0x50);
 puts("PASS actual R102 stamp07 Square Take: 15/4B amplified original power3->6, HP15->9/1->0, no early room count, retry and bad resource/source boundaries");
 return 0;
}

#include "md4_hand_weapon_fixture.inc"

static int check_equipped_approach(gh_enemy_ems *owner,gh_enemy_actor *enemy,const gh_title_player_view *player,
 const gh_scene_nearcheck *navigation,const gh_object_opacity_environment *opacity,
 const uint8_t *elf,size_t elf_size)
{
 gh_enemy_entry *entry=&enemy->entry;
 gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon_runtime(&enemy->timers);
 gh_actor_model *model=&entry->initialize.model.model;
 gh_actor_motion *motion=&enemy->motion.motion;
 const gh_actor_model saved_model=*model;
 const gh_actor_motion saved_motion=*motion;
 const gh_game_mt saved_rng=entry->b.init->random;
 const size_t bytes=entry->object.view.size,part_bytes=entry->b.pools->blocks[0].payload_bytes;
 uint8_t *p=entry->object.view.bytes,*before=malloc(bytes),*paused=malloc(bytes);
 uint8_t *parts=malloc(part_bytes*model->part_count);
 CHECK(before&&paused&&parts&&held&&held->parent==&entry->object.view&&held->parent_model==model&&
       held->weapon&&held->weapon->kind==0x363&&entry->request.dependency_kind==0x202);
 CHECK(!check_md4_hand_weapon(enemy, 0x363));
 memcpy(before,p,bytes);
 for(unsigned i=0;i<model->part_count;++i)memcpy(parts+i*part_bytes,model->parts[i].bytes,part_bytes);
 memcpy(p+0x2f4,&(uint32_t){0x500},4);
 memcpy(p+0x618,&(uint32_t){0x41827fc7},4);
 memcpy(p+0x16a0,player->alias_f0,12);
 gh_enemy202_move frame={.stage=10,.pending_ai_pc=0x2130c8};
 CHECK(!gh_enemy202_move_bind_navigation(&frame,navigation)&&!gh_enemy202_move_bind_opacity(&frame,opacity));
 held->parent=player;
 CHECK(gh_enemy202_move_00208be0(&frame,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
       frame.frontier==0x2130c8&&!frame.substate67_stage);
 held->parent=&entry->object.view;
 const size_t extent=entry->resource.file_extent;
 entry->resource.file_extent=0x45b;
 CHECK(gh_enemy202_move_00208be0(&frame,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_BOUNDS&&
       frame.frontier==0x213390&&!frame.substate67_motion.active&&!p[0x2f6]&&
       !memcmp(&saved_rng,&entry->b.init->random,sizeof(saved_rng)));
 entry->resource.file_extent=extent;
 const float *rate=enemy->b.canonical_rate;
 enemy->b.canonical_rate=NULL;
 gh_game_mt expected=saved_rng;
 uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
 CHECK(gh_enemy202_move_00208be0(&frame,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
       frame.frontier==0x157c18&&frame.substate67_motion.complete&&frame.substate67_motion.release_previous&&
       frame.substate67_motion.motion_offset==word(entry->resource.bytes+0x454)&&
       frame.substate67_motion.candidate_offset==word(entry->resource.bytes+0x458)&&
       !motion->start_frame_bits&&motion->blend_frames==10&&motion->flags==(p[0x17c3]?2u:0u)&&
       p[0x2f6]==1&&word(p+0x5f4)==120+draw%60u&&!memcmp(&expected,&entry->b.init->random,sizeof(expected)));
 memcpy(paused,p,bytes);
 CHECK(gh_enemy202_move_00208be0(&frame,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
       frame.frontier==0x157c18&&!memcmp(paused,p,bytes)&&!memcmp(&expected,&entry->b.init->random,sizeof(expected)));
 enemy->b.canonical_rate=rate;
 /* Exercise both 221E10 rows on this same published model, without a
  * room pickup. Changing just the Give, attachment or call must fail. */
 for(unsigned j=0;j<2;++j){
  const uint32_t kind=j?0x3b:0x3a;
  const unsigned offset=j?0x4e0:0x4cc;
  uint8_t *row=p+(j?0x1884:0x1870);
  const uint32_t fields[4]={j?0x12:0x13,j?40:20,kind,0};
  memcpy(p+0x2f4,&(uint32_t){j?0x71600:0x51600},4);
  memcpy(row,fields,16);memcpy(row+16,&(uint16_t){0x11d},2);
  CHECK(!gh_enemy_ems_armed_combo_take_model(owner,&entry->object.view,kind,0x11d));
  gh_actor_motion_call call={0};
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&call,motion,&motion->b,
    word(entry->resource.bytes+offset),word(entry->resource.bytes+offset+4),0,2,p[0x17c3]?2:0,1)&&
    !gh_actor_motion_call_step_002a8578(&call));
  CHECK(gh_enemy_ems_armed_combo_take_model(owner,&entry->object.view,kind,0x11d)==model);
  CHECK(!gh_enemy_ems_armed_combo_take_model(owner,&entry->object.view,kind,0x112));
  CHECK(!gh_enemy_ems_armed_combo_take_model(owner,&entry->object.view,j?0x3a:0x3b,0x11d));
  for(unsigned k=0;k<18;++k){
   row[k]^=1;CHECK(!gh_enemy_ems_armed_combo_take_model(owner,&entry->object.view,kind,0x11d));row[k]^=1;
  }
  held->parent=player;
  CHECK(!gh_enemy_ems_armed_combo_take_model(owner,&entry->object.view,kind,0x11d));
  held->parent=&entry->object.view;
  motion->original_call.candidate_offset^=4;
  CHECK(!gh_enemy_ems_armed_combo_take_model(owner,&entry->object.view,kind,0x11d));
  motion->original_call.candidate_offset^=4;
  CHECK(gh_enemy_ems_armed_combo_take_model(owner,&entry->object.view,kind,0x11d)==model&&
        !memcmp(&expected,&entry->b.init->random,sizeof(expected)));
 }
 puts("PASS EM02 registered OM363 source: both 221E10 Give rows, attachment, full tuple, C1 ownership and MT");
 for(unsigned i=0;i<model->part_count;++i)memcpy(model->parts[i].bytes,parts+i*part_bytes,part_bytes);
 memcpy(p,before,bytes);*model=saved_model;*motion=saved_motion;entry->b.init->random=saved_rng;
 free(parts);free(paused);free(before);
 puts("PASS EM02 equipped approach 213398: registered 454/458, wrong parent and short row rejected, single MT on retry");
 return 0;
}

static int check_md1_approach(const gh_enemy_ems_live *live,const gh_title_player_view *player,
 const gh_scene_nearcheck *navigation,const gh_object_opacity_environment *opacity,
 const uint8_t *elf,size_t elf_size,uint32_t mode)
{
 gh_enemy_actor *enemy=live->enemy202;gh_enemy_entry *entry=&enemy->entry;
 gh_actor_model *model=&entry->initialize.model.model;gh_actor_motion *motion=&enemy->motion.motion;
 uint8_t *actor=entry->object.view.bytes;const size_t bytes=entry->object.view.size;
 uint8_t *before=malloc(bytes);CHECK(before);memcpy(before,actor,bytes);
 const gh_actor_motion saved_motion=*motion;const gh_actor_model saved_model=*model;
 gh_game_mt saved_rng=entry->b.init->random;const uint8_t published=entry->published;
 const gh_object_view resource=entry->resource;const gh_enemy_request request=entry->request;
 CHECK(gh_enemy_entry_model_is_registered(model)&&request.entry_number==11&&request.appearance==5&&request.dependency_kind==0x203);
 for(unsigned bad=0;bad<7;++bad){
  memcpy(actor,before,bytes);*motion=saved_motion;*model=saved_model;entry->b.init->random=saved_rng;
  entry->published=published;entry->resource=resource;entry->request=request;
  memcpy(actor+0x2f4,&(uint32_t){0x0600},4);memcpy(actor+0x16c4,&mode,4);
  if(!bad)entry->resource.source.generation++;
  if(bad==1)actor[0x2f6]=2;
  if(bad==2)actor[0x2f7]=1;
  if(bad==3)memcpy(actor+0x6ec,&(uint32_t){1},4);
  if(bad==4)entry->published=0;
  if(bad==5)entry->resource.bytes++;
  if(bad==6)entry->request.dependency_flags=1;
  gh_enemy202_move frame={.stage=10};
  CHECK(!gh_enemy202_move_bind_navigation(&frame,navigation)&&!gh_enemy202_move_bind_opacity(&frame,opacity));
  CHECK(gh_enemy202_move_00208be0(&frame,enemy,player,elf,elf_size)!=GH_ACTOR_MOTION_OK&&
    !memcmp(&saved_rng,&entry->b.init->random,sizeof(saved_rng))&&word(actor+0x548)==word(before+0x548));
 }
 memcpy(actor,before,bytes);*motion=saved_motion;*model=saved_model;entry->b.init->random=saved_rng;
 entry->published=published;entry->resource=resource;entry->request=request;
 /* 213768 indexes 435500 by dependency. Unlike 218C48, this entire
  * function has no +16C4 read. Mode 3 must also issue 660/664. */
 memcpy(actor+0x2f4,&(uint32_t){0x0600},4);memcpy(actor+0x16c4,&mode,4);
 memset(actor+0x6ec,0,4);actor[0x17c3]=0;
 memcpy(actor+0x618,&(uint32_t){0x41a88173},4);memcpy(actor+0x16a0,player->alias_f0,12);
 memcpy(actor+0x5a8,&(float){1},4);
 const size_t part_bytes=entry->b.pools->blocks[0].payload_bytes;
 uint8_t *parts=malloc(part_bytes*model->part_count);CHECK(parts);
 for(unsigned i=0;i<model->part_count;i++)memcpy(parts+i*part_bytes,model->parts[i].bytes,part_bytes);
 const float *rate=enemy->b.canonical_rate;enemy->b.canonical_rate=NULL;
 gh_game_mt expected=saved_rng;uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
 gh_enemy202_move frame={.stage=10};
 CHECK(!gh_enemy202_move_bind_navigation(&frame,navigation)&&!gh_enemy202_move_bind_opacity(&frame,opacity));
 gh_actor_motion_status result=gh_enemy202_move_00208be0(&frame,enemy,player,elf,elf_size);
 CHECK(result==GH_ACTOR_MOTION_UNSUPPORTED&&frame.frontier==0x157c18&&frame.substate67_stage==75&&
   frame.substate67_motion.complete&&frame.substate67_motion.release_previous&&
   frame.substate67_motion.motion_offset==word(resource.bytes+0x660)&&frame.substate67_motion.candidate_offset==word(resource.bytes+0x664)&&
   !motion->flags&&!motion->start_frame_bits&&motion->blend_frames==10&&actor[0x2f6]==1&&word(actor+0x16c4)==mode&&
   word(actor+0x5f0)==90&&word(actor+0x5f4)==120+draw%60u&&!memcmp(&expected,&entry->b.init->random,sizeof(expected)));
 uint8_t *paused=malloc(bytes);CHECK(paused);memcpy(paused,actor,bytes);
 if(!mode){
  /* A resumed mode-zero walk needs the completed 2137A4 call. */
  motion->original_call.candidate_offset^=4;
  CHECK(gh_enemy202_move_00208be0(&frame,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
    frame.frontier==0x213710&&!memcmp(paused,actor,bytes)&&!memcmp(&expected,&entry->b.init->random,sizeof(expected)));
  motion->original_call.candidate_offset^=4;
 }
 CHECK(gh_enemy202_move_00208be0(&frame,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&frame.frontier==0x157c18&&
   !memcmp(paused,actor,bytes)&&!memcmp(&expected,&entry->b.init->random,sizeof(expected)));
 enemy->b.canonical_rate=rate;
 for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+i*part_bytes,part_bytes);
 memcpy(actor,before,bytes);*motion=saved_motion;*model=saved_model;entry->b.init->random=saved_rng;
 free(paused);free(parts);free(before);
 printf("PASS actual stamp11 mode%u registered660/664 bind, original C1/flags0/blend10, one MT draw, exact suspended retry and 7 owner/domain negatives\n",mode);
 return 0;
}

static int check_mode1_attack(const gh_enemy_ems_live *live,const gh_title_player_view *player,
 const gh_scene_nearcheck *navigation,const gh_object_opacity_environment *opacity,
 const uint8_t *elf,size_t elf_size)
{
 gh_enemy_actor *enemy=live->enemy202;gh_enemy_entry *entry=&enemy->entry;
 gh_actor_model *model=&entry->initialize.model.model;gh_actor_motion *motion=&enemy->motion.motion;
 uint8_t *actor=entry->object.view.bytes;const size_t bytes=entry->object.view.size;
 uint8_t *before=malloc(bytes);CHECK(before);memcpy(before,actor,bytes);
 const gh_actor_motion saved_motion=*motion;const gh_actor_model saved_model=*model;
 gh_game_mt saved_rng=entry->b.init->random;const uint8_t published=entry->published;
 const gh_object_view resource=entry->resource;const gh_enemy_request request=entry->request;
 CHECK(gh_enemy_entry_model_is_registered(model)&&request.entry_number==11&&request.appearance==5&&request.dependency_kind==0x203);
 for(unsigned bad=0;bad<10;++bad){
  memcpy(actor,before,bytes);*motion=saved_motion;*model=saved_model;entry->b.init->random=saved_rng;
  entry->published=published;entry->resource=resource;entry->request=request;
  memcpy(actor+0x2f4,&(uint32_t){0x1500},4);memcpy(actor+0x16c4,&(uint32_t){1},4);
  if(bad==0)memset(actor+0x16c4,0,4);
  if(bad==1)actor[0x2f6]=2;
  if(bad==2)actor[0x2f7]=1;
  if(bad==3)memcpy(actor+0x6ec,&(uint32_t){1},4);
  if(bad==4)entry->published=0;
  if(bad==5)entry->resource.bytes++;
  if(bad==6)entry->request.dependency_flags=1;
  if(bad==7)actor[0x17c3]=1;
  if(bad==8)entry->resource.file_extent_known=0;
  if(bad==9)entry->resource.file_extent++;
  gh_enemy202_move frame={.stage=10};
  CHECK(!gh_enemy202_move_bind_navigation(&frame,navigation)&&!gh_enemy202_move_bind_opacity(&frame,opacity));
  CHECK(gh_enemy202_move_00208be0(&frame,enemy,player,elf,elf_size)!=GH_ACTOR_MOTION_OK&&
    !memcmp(&saved_rng,&entry->b.init->random,sizeof(saved_rng))&&word(actor+0x548)==word(before+0x548));
 }
 memcpy(actor,before,bytes);*motion=saved_motion;*model=saved_model;entry->b.init->random=saved_rng;
 entry->published=published;entry->resource=resource;entry->request=request;
 memcpy(actor+0x2f4,&(uint32_t){0x1500},4);memcpy(actor+0x16c4,&(uint32_t){1},4);
 memset(actor+0x6ec,0,4);actor[0x17c3]=0;
 memcpy(actor+0x618,&(uint32_t){0x40000000},4);memcpy(actor+0x16a0,player->alias_f0,12);
 memcpy(actor+0x5a8,&(float){1},4);
 const size_t part_bytes=entry->b.pools->blocks[0].payload_bytes;
 uint8_t *parts=malloc(part_bytes*model->part_count);CHECK(parts);
 for(unsigned i=0;i<model->part_count;i++)memcpy(parts+i*part_bytes,model->parts[i].bytes,part_bytes);
 const float *rate=enemy->b.canonical_rate;enemy->b.canonical_rate=NULL;
 gh_game_mt expected=saved_rng;uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
 unsigned heat=0;CHECK(!gh_core_save_game_level_001fa010(entry->b.save,elf,elf_size,&heat)&&heat>=1&&heat<=5);
 const unsigned row=draw%3u==2?0x6b0:heat>1&&draw%3u!=1?0x6f4:0x6a4;
 const unsigned seq=row+((heat==5&&(row==0x6a4||row==0x6f4))?8:4);
 gh_enemy202_move frame={.stage=10};
 CHECK(!gh_enemy202_move_bind_navigation(&frame,navigation)&&!gh_enemy202_move_bind_opacity(&frame,opacity));
 gh_actor_motion_status result=gh_enemy202_move_00208be0(&frame,enemy,player,elf,elf_size);
 fprintf(stderr,"mode1 attack status%d pc%08X stage%u row%zx/%zx rng%d\n",result,frame.frontier,frame.substate67_stage,frame.substate67_motion.motion_offset,frame.substate67_motion.candidate_offset,memcmp(&expected,&entry->b.init->random,sizeof(expected)));
 CHECK(result==GH_ACTOR_MOTION_UNSUPPORTED&&frame.frontier==0x157c18&&frame.substate67_stage==163&&
   frame.substate67_motion.complete&&frame.substate67_motion.release_previous&&
   frame.substate67_motion.motion_offset==word(resource.bytes+row)&&frame.substate67_motion.candidate_offset==word(resource.bytes+seq)&&
   !motion->flags&&!motion->start_frame_bits&&motion->blend_frames==10&&actor[0x2f6]==1&&
   word(actor+0x5f4)==0&&word(actor+0x1874)==(draw%3u==2?60u:20u)&&
   word(actor+0x1878)==(draw%3u==2?0x3eu:0x37u)&&word(actor+0x548)==word(before+0x548)&&!memcmp(&expected,&entry->b.init->random,sizeof(expected)));
 uint8_t *paused=malloc(bytes);CHECK(paused);memcpy(paused,actor,bytes);
 CHECK(gh_enemy202_move_00208be0(&frame,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&frame.frontier==0x157c18&&
   !memcmp(paused,actor,bytes)&&!memcmp(&expected,&entry->b.init->random,sizeof(expected)));
 enemy->b.canonical_rate=rate;
 for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+i*part_bytes,part_bytes);
 memcpy(actor,before,bytes);*motion=saved_motion;*model=saved_model;entry->b.init->random=saved_rng;
 free(paused);free(parts);free(before);
 puts("PASS registered mode1 EM03 existing21A538 near selector, canonical resource pair/start0/blend10, oldSEQ release, one MT draw, unchangedHP/exact retry and10 owner/domain negatives");
 return 0;
}

static int check_mode1_short_catch(const gh_enemy_ems_live *live,const gh_title_player_view *player,
 const gh_scene_nearcheck *navigation,const gh_object_opacity_environment *opacity,const void *elf,size_t elf_size)
{
 gh_enemy_actor *enemy=live->enemy202;gh_enemy_entry *entry=&enemy->entry;
 gh_actor_model *model=&entry->initialize.model.model;gh_actor_motion *motion=&enemy->motion.motion;
 uint8_t *actor=entry->object.view.bytes;const size_t bytes=entry->object.view.size;
 uint8_t *before=malloc(bytes);CHECK(before);memcpy(before,actor,bytes);
 const gh_actor_motion saved_motion=*motion;const gh_actor_model saved_model=*model;
 const gh_game_mt random=entry->b.init->random;const gh_enemy_request request=entry->request;
 const gh_object_view resource=entry->resource;const uint8_t published=entry->published;
 CHECK(gh_enemy_entry_model_is_registered(model)&&request.entry_number==10&&request.appearance==5&&request.dependency_kind==0x200);
 for(unsigned bad=0;bad<7;++bad){
  memcpy(actor,before,bytes);*motion=saved_motion;*model=saved_model;entry->request=request;entry->resource=resource;entry->published=published;
  memcpy(actor+0x2f4,&(uint32_t){0x4d00},4);memcpy(actor+0x16c4,&(uint32_t){1},4);
  if(bad==0)memset(actor+0x16c4,0,4);
  if(bad==1)actor[0x2f6]=2;
  if(bad==2)actor[0x2f7]=1;
  if(bad==3)memcpy(actor+0x6ec,&(uint32_t){1},4);
  if(bad==4)entry->published=0;
  if(bad==5)entry->resource.bytes++;
  if(bad==6)entry->request.dependency_flags=1;
  gh_enemy202_move frame={.stage=10};
  CHECK(!gh_enemy202_move_bind_navigation(&frame,navigation)&&!gh_enemy202_move_bind_opacity(&frame,opacity));
  CHECK(gh_enemy202_move_00208be0(&frame,enemy,player,elf,elf_size)!=GH_ACTOR_MOTION_OK&&
    !memcmp(&random,&entry->b.init->random,sizeof(random))&&word(actor+0x548)==word(before+0x548));
 }
 memcpy(actor,before,bytes);*motion=saved_motion;*model=saved_model;entry->request=request;entry->resource=resource;entry->published=published;
 const size_t part_bytes=entry->b.pools->blocks[0].payload_bytes;
 uint8_t *parts=malloc(part_bytes*model->part_count);CHECK(parts);
 for(unsigned i=0;i<model->part_count;i++)memcpy(parts+i*part_bytes,model->parts[i].bytes,part_bytes);
 uint8_t *solid_flags[32];uint32_t saved_flags[32];unsigned solids=0;
 for(gh_collision_solid_unit *u=enemy->b.solids->native_units;u;u=u->next)if(u->object->bytes==actor)
  for(gh_collision_native_sphere *q=u->spheres;q;q=q->next){CHECK(solids<32);solid_flags[solids]=(uint8_t*)q->allocation.pointer+8;saved_flags[solids]=word(solid_flags[solids]);solids++;}
 uint8_t delta[12];memcpy(delta,player->bytes+0x550,12);memset(player->bytes+0x550,0,12);
 const uint16_t heat=death_half(entry->b.save.bytes+0x1c);memcpy((uint8_t*)entry->b.save.bytes+0x1c,&(uint16_t){32000},2);
 const uint32_t pressed=word((const uint8_t*)entry->b.work+8);memset((uint8_t*)entry->b.work+8,0,4);
 memcpy(actor+0x2f4,&(uint32_t){0x4d00},4);memcpy(actor+0x16c4,&(uint32_t){1},4);memset(actor+0x6ec,0,4);
 const float *rate=enemy->b.canonical_rate;enemy->b.canonical_rate=NULL;
 gh_enemy202_move frame={.stage=10};
 CHECK(!gh_enemy202_move_bind_navigation(&frame,navigation)&&!gh_enemy202_move_bind_opacity(&frame,opacity));
 gh_actor_motion_status status=gh_enemy202_move_00208be0(&frame,enemy,player,elf,elf_size);
 fprintf(stderr,"mode1 short status%d pc%08X stage%u row%zx/%zx\n",status,frame.frontier,frame.substate67_stage,frame.substate67_motion.motion_offset,frame.substate67_motion.candidate_offset);
 CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&frame.frontier==0x157c18&&frame.substate67_stage==233&&
   frame.substate67_motion.complete&&frame.substate67_motion.release_previous&&
   frame.substate67_motion.motion_offset==word(resource.bytes+0x518)&&frame.substate67_motion.candidate_offset==word(resource.bytes+0x51c)&&
   !motion->flags&&!motion->start_frame_bits&&!motion->blend_frames&&actor[0x2f6]==1&&
   death_half(actor+0x568)==20&&death_half(actor+0x56a)==4&&death_half(actor+0x56c)==1&&death_half(actor+0x56e)==14&&
   word(actor+0x54c)==0x40400000&&!memcmp(&random,&entry->b.init->random,sizeof(random)));
 uint8_t *paused=malloc(bytes);CHECK(paused);memcpy(paused,actor,bytes);
 CHECK(gh_enemy202_move_00208be0(&frame,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&frame.frontier==0x157c18&&
   !memcmp(paused,actor,bytes)&&!memcmp(&random,&entry->b.init->random,sizeof(random)));
 enemy->b.canonical_rate=rate;
 for(unsigned i=0;i<solids;i++)memcpy(solid_flags[i],saved_flags+i,4);
 for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+i*part_bytes,part_bytes);
 memcpy(player->bytes+0x550,delta,12);memcpy((uint8_t*)entry->b.save.bytes+0x1c,&heat,2);memcpy((uint8_t*)entry->b.work+8,&pressed,4);
 memcpy(actor,before,bytes);*motion=saved_motion;*model=saved_model;
 free(paused);free(parts);free(before);
 puts("PASS actual stamp10 mode1 short518/51C C1/flags0/blend0, original counters, noMT, exact suspended retry and7 owner/domain rejects");return 0;
}

#include "r100_transform_rise_fixture.inc"

static int first_punch(gh_disc *disc, const gh_bundle *room_bundle, const uint8_t *elf, size_t elf_size,
    const gh_enemy_ems_bindings *bindings, gh_enemy_ems *owner, gh_enemy_ems_live *first,
    const gh_enemy_ems_live *appearance2, const gh_enemy_ems_live *selector1,
    const gh_enemy_ems_live *stamp10,const gh_enemy_ems_live *stamp11,
    const gh_enemy_ems_live selector1_other[3], const gh_enemy_ems_live *weapon_live,
    const gh_room_state *room, const gh_scene_nearcheck *navigation,
    const gh_effect_create_bindings *effect_bind, const gh_game_world_light *light,
    gh_enemy202_impact_request *output,int attack_effect)
{
    const gh_enemy_actor_bindings *b = &bindings->actor;
    gh_game_init_state *init = b->entry.init;
    gh_collision_pairs *pairs = b->shapes.pairs;
    const gh_enemy_ems_live *target=attack_effect>=2&&attack_effect!=20?&selector1_other[1+(attack_effect&1)]:first;
    gh_game_title_player *enemy = target->actor;
    gh_heap *heap = b->entry.room_heap;
    gh_game_objects *global = b->entry.global_objects;
    const gh_hitarea_object *body = &target->enemy202->hitareas.units[0];
    CHECK((attack_effect>=2 || (first->physical_row == 0 && enemy->view.bytes[0x640] == 0)) &&
        body->state == init && body->group == 2 && target->enemy202->hitareas.created[0]);
    size_t pl_size, hair_size;
    uint8_t *pl = load(disc, "pl/pl00.dat", &pl_size), *hair = load(disc, "pl/pl01.dat", &hair_size);
    CHECK(pl && hair);
    int original;
    CHECK(!gh_game_objects_add_pinned_001fece0(global,0x100,pl,pl_size,&original) && original &&
        !gh_game_objects_set_file_extent(global,0x100,pl,pl_size));
    CHECK(!gh_game_objects_add_pinned_001fece0(global,0x101,hair,hair_size,&original) && original &&
        !gh_game_objects_set_file_extent(global,0x101,hair,hair_size));
    gh_game_title_player player = {0};
    gh_game_player_factory factory = {0};
    uint8_t serial = 160;
    gh_player_factory_bindings fb = {&player,b->entry.pools,global,b->entry.room_objects,
        b->entry.work,disc,b->entry.save,&serial};
    player_fixture setup = {.factory=&factory,.heap=heap,.fog=b->entry.fog_rgb,.save=b->entry.save,
        .elf=elf,.elf_size=elf_size};
    CHECK(!gh_player_shared_vector_from_elf(&setup.vector,elf,elf_size));
    CHECK(!gh_game_player_factory_create_0030fa98(&factory,&fb,&original) && original);
    CHECK(!gh_actor_model_bind_packet_inputs(&setup.model,heap,b->entry.fog_rgb));
    gh_game_player_init prefix = {0};
    gh_player_init_bindings pb = {.factory=&factory,.work=b->entry.work,.current_player=&player,
        .model_initialize_00149738=player_model,.model_context=&setup};
    CHECK(gh_game_player_initialize_00107f58(&prefix,&pb) == GH_PLAYER_INIT_UNSUPPORTED &&
        prefix.frontier == 0x30fa98);
    gh_game_player_child child = {0};
    gh_player_child_attachment attachment = {0};
    gh_game_player_init_tail tail = {0};
    gh_player_init_tail_bindings tb = {.prefix=&prefix,.parent_model=&setup.model,.child=&child,
        .attachment=&attachment,.solids=b->solids,.default_heap=heap,.save=b->entry.save,
        .initialize_child=player_child,.child_context=&setup,.init=init,.pairs=pairs,
        .math_globals=b->shapes.math,.shape_policy=GH_STATIC_BINARY32_REFERENCE};
    CHECK(gh_game_player_initialize_tail_00107f58(&tail,&tb) == GH_PLAYER_INIT_UNSUPPORTED &&
        tail.frontier == 0x14b730 && tail.give_step == 5);
    uint8_t *p = player.view.bytes, *e = enemy->view.bytes;
    if(!attack_effect){
        CHECK(!check_west31_short_grab(disc,room,b,effect_bind,&player.view,navigation,elf,elf_size));
        CHECK(!check_north11_grab_opening(disc,stamp11,effect_bind,&player.view,navigation,elf,elf_size));
        CHECK(!check_west31_heat_wave(room,b,&player,&tail,elf,elf_size));
    }
    uint32_t frontier;
    const uint8_t *record;
    gh_collision_pair_shape sphere, box;
    CHECK(!gh_hitarea_node_at(body,0,&record,&sphere) && (word(sphere.record) & 2));
    CHECK(!gh_hitarea_node_at(&tail.give_objects[4],0,&record,&box));
    const uint8_t *center;
    CHECK(!gh_collision_pair_shape_position(&sphere,&center));
    float location[3];
    memcpy(location,center,12);
    /* Position only the player so the original box overlaps the original
     * EMS actor's first active body sphere. Pair and LOS publish the hit. */
    float enemy_yaw, yaw, euler[3]={0}, matrix[16];
    memcpy(&enemy_yaw,e+0x104,4);
    CHECK(!gh_id_angle_reference_001f7d48(enemy_yaw+3.14159274f,&yaw));
    euler[1]=yaw;
    CHECK(!gh_actor_matrix_rotation_00147728(euler,0,matrix,GH_STATIC_BINARY32_REFERENCE,&frontier));
    memcpy(p+0x80,matrix,64);
    location[1] -= attack_effect>=2 ? 0.75f : 1.15f;
    location[0] -= matrix[8]*0.7f;
    location[2] -= matrix[10]*0.7f;
    memcpy(p+0xb0,location,12);
    memcpy(player.view.alias_f0,location,12);
    memcpy(p+0x100,euler,12);
    gh_hitarea_frame ledger = {0};
    const uint32_t pause[2] = {0};
    gh_hitarea_frame_bindings lb = {.tables=b->actors,.boot_elf=elf,.boot_elf_size=elf_size,
        .current_player=&player.view,.player_pause_words=pause};
    CHECK(attack_effect>=2 || word(e+0x54c) == 0x40a00000);
    for (unsigned i=0;i<5;i++) {
        CHECK(!gh_collision_pairs_step_002b9d58(pairs,GH_STATIC_BINARY32_REFERENCE,&frontier));
        CHECK(!gh_hitarea_frame_resume_bound_001fdfd8(
            init,b->entry.work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&frontier));
    }
    CHECK(!word(e+0x54c));
    if(!attack_effect)CHECK(!check_r102_amplified_fixture(b,&player,tail.give_objects,&ledger,&lb,elf,elf_size,room,disc,room_bundle,navigation));
    if(!attack_effect)CHECK(!check_r102_seven_amplified(b,disc,room_bundle,effect_bind,&player,tail.give_objects,&ledger,&lb,room,elf,elf_size));
    if(!attack_effect)CHECK(!check_em0a_turn_choice(b,&player,elf,elf_size,effect_bind));
    if(!attack_effect)CHECK(!check_r102_stamp8_grab_factory(disc,b,effect_bind,&player,tail.give_objects,&ledger,&lb,navigation,elf,elf_size));
    if(attack_effect==17||attack_effect==19){
        CHECK(!em00_attack_effect(target->enemy202,&player,b,effect_bind,elf,elf_size,attack_effect==19));
        goto release_player;
    }
    if(attack_effect>=2){
        camera_target_fixture resolver={.enemies=owner,.player=&factory,.child=&child};
        CHECK(!triangle_ledger(b,target->enemy202,&player,&setup.model,pl,pl_size,elf,elf_size,
            &tail,&resolver,&lb,&ledger,effect_bind,room,target,attack_effect,disc,room_bundle));
        goto release_player;
    }
    /* Original skill29 class1 Give4, before the class0 Square resets size. */
    const size_t triangle_power=0x3bc7d0-0xff000+29*0x14;
    CHECK(triangle_power+4<=elf_size&&word(elf+triangle_power)==12);
    p[0x3ac]=1;
    memcpy(p+0x1610,&(float){1},4);
    memcpy(p+0x1660,&(uint32_t){1},4);
    memcpy(p+0x1668,elf+triangle_power,4);
    memcpy(p+0x1670,&(uint32_t){0x12},4);
    p[0x1680]=10;
    CHECK(!gh_player_attack_hitarea_0010a438(&player.view,tail.give_objects,&frontier));
    CHECK(word(box.record+0xe0+0x44)==0x3f000000&&word(box.record+0xe0+0x48)==0x3f333333);
    CHECK(word(box.record+0xe0+0x110)==0x3fe66666&&word(box.record+0xe0+0x114)==0x3fc00000&&
        word(box.record+0xe0+0x118)==0x3fe66666);
    CHECK(tail.give_objects[4].bytes[0x46]==0x12&&word(tail.give_objects[4].bytes+0x4c)==12);
    puts("PASS actual R100/PL00 skill29 Give4 class1 size, offset, effect and power");
    const size_t sequence = word(pl+0xe8);
    CHECK(sequence == 0x96520 && sequence+0x48 <= pl_size &&
        !memcmp(pl+sequence,"SEQ",4) && word(pl+sequence+0x40) == 0x00080006);
    p[0x3ac] = (uint8_t)word(pl+sequence+0x44);
    CHECK(p[0x3ac] == 2);
    const size_t damage_record = 0x3bc7d0-0xff000;
    const size_t virtual_descriptor = 0x4479c8+0xa8-0xff000;
    CHECK(virtual_descriptor+8 <= elf_size && damage_record+4 <= elf_size &&
        !word(elf+virtual_descriptor) && word(elf+virtual_descriptor+4) == 0x28fb88 &&
        word(elf+damage_record) == 3);
    memcpy(p+0x1610,&(float){1},4);
    memcpy(p+0x166c,elf+damage_record,4);
    memcpy(p+0x1674,&(uint32_t){7},4);
    p[0x1682] = 100;
    CHECK(!gh_player_attack_hitarea_0010a438(&player.view,tail.give_objects,&frontier));
    CHECK(!gh_collision_pairs_step_002b9d58(pairs,GH_STATIC_BINARY32_REFERENCE,&frontier));
    CHECK(word(box.record+0xe0+0x110)==0x3f333333&&word(box.record+0xe0+0x114)==0x3f800000&&
        word(box.record+0xe0+0x118)==0x3f99999a);
    CHECK(word(box.record+0xd8));
    gh_hitarea_status hit = gh_hitarea_frame_resume_bound_001fdfd8(
        init,b->entry.work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&frontier);
    fprintf(stderr,"first punch ledger status %d frontier %08x box count %u flags %u\n",
        hit,frontier,word(box.record+0xd8),word(body->bytes+0x60));
    CHECK(!hit && !frontier);
    const gh_title_player_view *source;
    CHECK(!gh_hitarea_object_last_hit_actor(body,&source) && source == &player.view &&
        body->bytes[0x46] == 7 && word(body->bytes+0x4c) == 3);
    const unsigned hp_before = word(e+0x548)>>16, maximum = word(e+0x548)&0xffff;
    CHECK(hp_before > 3 && !init->heat[0x10] && !word(p+0x5fc));
    gh_enemy202_move move = {0};
    gh_actor_motion_status reaction = gh_enemy202_move_00208be0(&move,first->enemy202,&player.view,elf,elf_size);
    fprintf(stderr,"first reaction status %d frontier %08x phase %u flags %x hp %u\n",reaction,
        move.frontier,move.damage.phase,word(e+0x3ac),word(e+0x548)>>16);
    CHECK(reaction == GH_ACTOR_MOTION_UNSUPPORTED && move.frontier == 0x306838 && move.damage.reacted);
    CHECK((word(e+0x548)>>16) == hp_before-3 && (word(e+0x548)&0xffff) == maximum);
    CHECK(word(init->heat+4) == 0x3f4ccccd && word(init->heat+8) == 0x3f4ccccd &&
        !word(init->heat+0x14));
    CHECK(word(e+0x2f4) == 1 && word(e+0x54c) == 0x40400000 && word(e+0x17ac) == hp_before &&
        word(e+0x17a4) == 3 && word(e+0x17a8) == 3 && word(e+0x17b4) == 3 &&
        e[0x17b0] == 15 && word(e+0x17c4) == 1 && e[0x17c8] == 0x2a &&
        (word(b->entry.save.bytes+0x1c)&0xffff) == 6 && word(e+0x5b4) == 10 && word(e+0x5b8) == 0x42b40000);
    CHECK(move.damage.impact.bank == 0x58 && move.damage.impact.index == 0x10 &&
        move.damage.impact.scale == 1 && move.damage.impact.mode == -1 &&
        move.damage.impact.position[3] == 1 && !memcmp(move.damage.impact.position+1,body->bytes+0x24,4));
    const gh_enemy202_impact_request impact = move.damage.impact;
    *output = impact;
    const uint32_t mt_index = init->random.index;
    fprintf(stderr,"impact point %.9g %.9g %.9g\n",impact.position[0],impact.position[1],impact.position[2]);
    for (unsigned retry=0;retry<3;retry++) {
        CHECK(gh_enemy202_move_00208be0(&move,first->enemy202,&player.view,elf,elf_size) ==
            GH_ACTOR_MOTION_UNSUPPORTED && move.frontier == 0x306838 &&
            (word(e+0x548)>>16) == hp_before-3 && word(init->heat+4) == 0x3f4ccccd &&
            word(e+0x17a4) == 3 && (word(b->entry.save.bytes+0x1c)&0xffff) == 6 && word(e+0x5b4) == 10 && !memcmp(&impact,&move.damage.impact,sizeof(impact)) && init->random.index == mt_index);
    }

    CHECK(!gh_enemy202_move_bind_impact(&move,effect_bind));
    CHECK(gh_enemy202_move_00208be0(&move,first->enemy202,&player.view,elf,elf_size) ==
        GH_ACTOR_MOTION_UNSUPPORTED && move.frontier == 0x2cba48 &&
        move.damage.phase == 11 && move.impact_create.complete && move.impact_create.original_return);
    const uint32_t impact_serial = move.impact_create.serial;
    const uint32_t after_effect_rng = init->random.index;
    CHECK(gh_enemy202_move_00208be0(&move,first->enemy202,&player.view,elf,elf_size) ==
        GH_ACTOR_MOTION_UNSUPPORTED && move.frontier == 0x2cba48 &&
        move.impact_create.serial == impact_serial && init->random.index == after_effect_rng);

    impact_sound_check sound={.enemy=&enemy->view,.model=first->model,
        .reaction_program=(uint16_t)word(e+0x424)};
    gh_actor_motion *motion=&first->enemy202->motion.motion;
    motion->b.sound=impact_sound;
    motion->b.sound_context=&sound;
    const uint32_t old_frame=word(e+0x430);
    /* Predict the ORIGINAL dependency020A Square jump-table leaf from the
     * same pre-call MT, never from the selected row returned by the host.
     * The independent acquired DAT header supplies this clip's exact end. */
    CHECK(first->enemy202->entry.request.dependency_kind==0x20a);
    if(!attack_effect)CHECK(!verify_registered_ground_retirement(disc,room_bundle,first->enemy202,
        &player.view,effect_bind,elf,elf_size));
    gh_game_mt expected_reaction_rng=init->random;uint32_t reaction_draw;
    CHECK(!gh_game_mt_next_0030f348(&expected_reaction_rng,&reaction_draw));
    const size_t expected_reaction_row=0x9b0u+8u*(reaction_draw%3u);
    const gh_object_view *reaction_resource=&first->enemy202->entry.resource;
    CHECK(reaction_resource->bytes&&reaction_resource->file_extent_known&&
        reaction_resource->file_extent<=reaction_resource->size&&
        expected_reaction_row+8u<=reaction_resource->file_extent);
    const uint8_t *reaction_row=reaction_resource->bytes+expected_reaction_row;
    const size_t expected_reaction_motion=word(reaction_row);
    const size_t expected_reaction_sequence=word(reaction_row+4);
    CHECK(expected_reaction_motion<=reaction_resource->file_extent&&
        8u<=reaction_resource->file_extent-expected_reaction_motion&&
        !memcmp(reaction_resource->bytes+expected_reaction_motion,"mtb3",4));
    const uint8_t *reaction_header=reaction_resource->bytes+expected_reaction_motion;
    const unsigned reaction_frame_count=(unsigned)reaction_header[4]|(unsigned)reaction_header[5]<<8;
    /* Verified original em02.dat MTB headers:9B0=21,9B8=21,9C0=24. */
    static const unsigned original_reaction_frames[3]={21,21,24};
    CHECK(reaction_frame_count==original_reaction_frames[reaction_draw%3u]&&reaction_header[6]&&
        expected_reaction_sequence<=reaction_resource->file_extent&&
        4u<=reaction_resource->file_extent-expected_reaction_sequence&&
        !memcmp(reaction_resource->bytes+expected_reaction_sequence,"SEQ",3));
    const gh_actor_motion_status resumed=gh_enemy202_move_00208be0(
        &move,first->enemy202,&player.view,elf,elf_size);
    fprintf(stderr,"reaction animation status=%d pc=%08x phase=%u sound=%u yaw=%08x frame=%08x old=%08x\n",
        resumed,move.frontier,move.state1_phase,sound.count,word(e+0x75c),word(e+0x430),old_frame);
    CHECK(resumed == GH_ACTOR_MOTION_UNSUPPORTED && move.frontier == 0x26ef60 &&
        move.dispatch_pc == 0x24c0f0 && move.state1_phase == 18 &&
        move.damage.phase == 12 && sound.count == 2 && !e[0x1864] && !e[0x1867] &&
        (word(e+0x16d0)&0x8002)==2);
    CHECK(move.reaction_resource_offset==expected_reaction_row&&
        !memcmp(&expected_reaction_rng,&init->random,sizeof(expected_reaction_rng)));
    CHECK(motion->motion.frames==reaction_frame_count&&
        move.substate67_motion.motion_offset==expected_reaction_motion&&
        motion->motion.offset==expected_reaction_motion&&motion->sequence_offset==expected_reaction_sequence&&
        move.substate67_motion.release_previous==1&&!move.substate67_motion.start_frame_bits&&
        move.substate67_motion.blend_frames==2&&!move.substate67_motion.flags&&
        word(e+0x430)==0x3f800000&&e[0x2f6]==1);
    CHECK(gh_enemy202_move_00208be0(&move,first->enemy202,&player.view,elf,elf_size) ==
        GH_ACTOR_MOTION_UNSUPPORTED && move.frontier == 0x26ef60 && sound.count == 2 &&
        word(e+0x430)==0x3f800000 && (word(e+0x548)>>16) == hp_before-3 &&
        move.impact_create.serial == impact_serial);
    fprintf(stderr,"reaction row=%x motion=%x seq=%x frames=%u\n",
        move.reaction_resource_offset,word(reaction_row),word(reaction_row+4),motion->motion.frames);
    gh_game_pl_camera view_camera={0};
    CHECK(!gh_game_camera_construct_pl_00139bc8(&view_camera,&init->camera,
        GH_CAMERA_NATIVE_BINARY32_REFERENCE));
    CHECK(init->active_camera==&init->camera);
    memcpy(view_camera.fields+0x200,enemy->view.alias_f0,12);
    memcpy(view_camera.fields+0x210,player.view.alias_f0,12);
    gh_object_opacity_environment opacity={init,&view_camera,&player.view,1};
    CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
    const gh_actor_motion_status finished=gh_enemy202_move_00208be0(
        &move,first->enemy202,&player.view,elf,elf_size);
    fprintf(stderr,"reaction common status=%d pc=%08x body=%u frame=%08x returned=%u\n",
        finished,move.frontier,move.substate67_stage,word(e+0x430),move.original_returned);
    CHECK(!finished && !move.frontier && move.original_returned && word(e+0x430)==0x3f800000 && sound.count==2);
    CHECK(!gh_hitarea_object_set_active_001fd668(&tail.give_objects[4],0,&frontier));
    for(unsigned frame=2;frame<=reaction_frame_count;frame++){
        CHECK(!gh_collision_pairs_step_002b9d58(pairs,GH_STATIC_BINARY32_REFERENCE,&frontier));
        CHECK(!gh_hitarea_frame_resume_bound_001fdfd8(
            init,b->entry.work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&frontier));
        move=(gh_enemy202_move){0};
        CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
        gh_actor_motion_status step=gh_enemy202_move_00208be0(&move,first->enemy202,&player.view,elf,elf_size);
        fprintf(stderr,"reaction frame%u status%d pc=%08x phase=%u body=%u state=%08x sample=%08x sounds=%u\n",
            frame,step,move.frontier,move.state1_phase,move.substate67_stage,word(e+0x2f4),word(e+0x430),sound.count);
        const float expected_frame=(float)(frame<reaction_frame_count?frame:reaction_frame_count-1u);
        CHECK(!step && !move.frontier && move.original_returned &&
            !memcmp(e+0x430,&expected_frame,4) && sound.count==2 &&
            word(e+0x2f4)==(frame<reaction_frame_count?0x00010001u:0u) && (word(e+0x548)>>16)==145);
    }
    for(unsigned serial=0;serial<3;serial++){
        const float first_frame=(float)(serial==0?1:serial==1?21:61);
        memcpy(e+0x2f4,&(uint32_t){0x01007100u},4);
        memcpy(e+0x17d0,&serial,4);
        move=(gh_enemy202_move){0};
        CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
        gh_actor_motion_status run=gh_enemy202_move_00208be0(&move,first->enemy202,&player.view,elf,elf_size);
        fprintf(stderr,"state71 serial%u status%d pc=%08x phase=%u body=%u state=%08x sample=%08x m=%zx seq=%zx\n",
            serial,run,move.frontier,move.state71_phase,move.substate67_stage,word(e+0x2f4),
            word(e+0x430),motion->motion.offset,motion->sequence_offset);
        CHECK(!run && !move.frontier && move.original_returned && !memcmp(e+0x430,&first_frame,4));
        CHECK(init->enemies[0x540]==10 && move.substate67_motion.blend_frames==10 &&
            motion->motion.offset==word(first->enemy202->entry.resource.bytes+0x41c) &&
            motion->sequence_offset==word(first->enemy202->entry.resource.bytes+0x420));
    }
    const unsigned state71_clip_frames=motion->motion.frames;
    for(unsigned frame=61;frame<state71_clip_frames && e[0x2f5]==0x71;frame++){
        move=(gh_enemy202_move){0};
        CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
        gh_actor_motion_status run=gh_enemy202_move_00208be0(&move,first->enemy202,&player.view,elf,elf_size);
        if(run || frame+1==state71_clip_frames)fprintf(stderr,"state71 tick%u/%u status%d pc=%08x phase=%u state=%08x sample=%08x\n",
            frame,state71_clip_frames,run,move.frontier,move.state71_phase,word(e+0x2f4),word(e+0x430));
        CHECK(!run && !move.frontier && move.original_returned);
    }
    CHECK(e[0x2f4]==0 && e[0x2f5]==3 && e[0x2f6]==0 && sound.count==3);
    uint8_t *waiting=selector1->actor->view.bytes;
    gh_enemy_actor *waiting_enemy=selector1->enemy202;
    const gh_object_view *waiting_resource=&waiting_enemy->entry.resource;
    CHECK(waiting[0x1650]==5 && word(waiting+0x564)==0x200 &&
        word(waiting+0x2f4)==0x03000100 && word(waiting+0x1644)==0x48800000);
    uint8_t start_position[12];
    memcpy(start_position,selector1->actor->view.alias_f0,sizeof(start_position));
    move=(gh_enemy202_move){0};
    CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
    gh_actor_motion_status waiting_run=gh_enemy202_move_00208be0(&move,waiting_enemy,
        &player.view,elf,elf_size);
    if(waiting_run)fprintf(stderr,"selector1 status%d pc=%08x stage=%u state=%08x flags=%08x\n",
        waiting_run,move.frontier,move.substate67_stage,word(waiting+0x2f4),word(waiting+0x16d0));
    CHECK(!waiting_run && !move.frontier && move.original_returned);
    CHECK(word(waiting+0x2f4)==0x03010100 && word(waiting+0x5f0)==29 &&
        (word(waiting+0x16d0)&0x28400)==0x28400 &&
        !memcmp(waiting+0x5c0,start_position,sizeof(start_position)));
    CHECK(move.substate67_motion.motion_offset==word(waiting_resource->bytes+0x424) &&
        waiting_enemy->motion.motion.sequence_offset==word(waiting_resource->bytes+0x428));
    CHECK(!check_stamp8_square_rank2(waiting_enemy,&player,tail.give_objects,&ledger,&lb,effect_bind));
    CHECK(!first_waiting_opacity_draw(selector1,light,elf,elf_size));
    size_t scenery_bytes;
    uint8_t *scenery=load(disc,"om/om04.dat",&scenery_bytes);
    CHECK(scenery&&!gh_game_objects_add_pinned_001fece0(global,0x304,scenery,scenery_bytes,&original)&&
        original&&!gh_game_objects_set_file_extent(global,0x304,scenery,scenery_bytes));
    CHECK(!scenery_contact(room_bundle,0x304,room,b,waiting_enemy,&player.view,&lb,&ledger,effect_bind,navigation,&opacity));
    if(!attack_effect)for(uint32_t mode=0;mode<=3;++mode)
     CHECK(!check_md1_approach(stamp11,&player.view,navigation,&opacity,elf,elf_size,mode));
    if(!attack_effect)CHECK(!check_mode1_attack(stamp11,&player.view,navigation,&opacity,elf,elf_size));
    if(!attack_effect)CHECK(!check_mode1_short_catch(stamp10,&player.view,navigation,&opacity,elf,elf_size));
    CHECK(stamp11->actor->view.bytes[0x640]==11 && word(stamp11->actor->view.bytes+0x564)==0x203);
    if(!attack_effect)CHECK(!check_heat_wave_receiver(b,&stamp11->enemy202->entry,&stamp11->enemy202->hitareas,
        stamp11->enemy202,&player,&tail,&lb,&ledger));
    if(!attack_effect)CHECK(!check_registered_em00_counter(owner,disc,room_bundle,effect_bind,stamp11->enemy202,stamp10->enemy202,&player,tail.give_objects,&ledger,&lb,elf,elf_size,&opacity,navigation));
    move=(gh_enemy202_move){0};
    CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
    CHECK(!gh_enemy202_move_00208be0(&move,stamp11->enemy202,&player.view,elf,elf_size)&&move.original_returned);
    CHECK(!scenery_contact(room_bundle,0x304,room,b,stamp11->enemy202,&player.view,&lb,&ledger,effect_bind,navigation,&opacity));
    size_t barrel_bytes;
    uint8_t *barrel=load(disc,"om/om03.dat",&barrel_bytes);
    CHECK(barrel&&!gh_game_objects_add_pinned_001fece0(global,0x303,barrel,barrel_bytes,&original)&&
        original&&!gh_game_objects_set_file_extent(global,0x303,barrel,barrel_bytes));
    CHECK(!scenery_contact(room_bundle,0x303,room,b,waiting_enemy,&player.view,&lb,&ledger,effect_bind,navigation,&opacity));
    CHECK(!scenery_contact(room_bundle,0x303,room,b,stamp11->enemy202,&player.view,&lb,&ledger,effect_bind,navigation,&opacity));
    const uint32_t stamp10_contact[3]={0xc0266666,0x3f266666,0xc1cb3333};
    uint8_t *stamp10_position=stamp10->actor->view.alias_f0;
    uint8_t prior_stamp10_position[12];
    memcpy(prior_stamp10_position,stamp10_position,sizeof(prior_stamp10_position));
    memcpy(stamp10_position,stamp10_contact,sizeof(stamp10_contact));
    CHECK(!scenery_contact(room_bundle,0x303,room,b,stamp10->enemy202,&player.view,&lb,&ledger,effect_bind,navigation,&opacity));
    memcpy(stamp10_position,prior_stamp10_position,sizeof(prior_stamp10_position));
    free(barrel);
    free(scenery);
    uint8_t *saved_row=NULL;
    for(unsigned i=0;i<room->active[8];i++){
        uint8_t *row=room->active+12+(size_t)i*24;
        if(row[0x13]==8){saved_row=row;break;}
    }
    CHECK(saved_row && word(saved_row+8)==0x48800000);
    /* Original phase-1 activation also accepts the direct actor wake bit. */
    memcpy(waiting+0x16d0,&(uint32_t){word(waiting+0x16d0)|0x20000000u},4);
    for(unsigned phase=2;phase<=3;phase++){
        move=(gh_enemy202_move){0};
        CHECK(!gh_enemy202_move_bind_room_state(&move,room));
        CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
        waiting_run=gh_enemy202_move_00208be0(&move,waiting_enemy,&player.view,elf,elf_size);
        if(waiting_run)fprintf(stderr,"selector1 activation %u status%d pc=%08x stage=%u state=%08x flags=%08x\n",
            phase,waiting_run,move.frontier,move.substate67_stage,word(waiting+0x2f4),word(waiting+0x16d0));
        CHECK(!waiting_run && !move.frontier && move.original_returned && waiting[0x2f6]==phase);
    }
    CHECK(word(saved_row+8)==word(waiting+0x1644) && !(word(waiting+0x16d0)&0x8000u));
    CHECK(move.substate67_motion.motion_offset==word(waiting_resource->bytes+0x42c) &&
        waiting_enemy->motion.motion.sequence_offset==word(waiting_resource->bytes+0x430));
    const unsigned activation_frames=waiting_enemy->motion.motion.motion.frames;
    unsigned activation_ticks=1;
    while(waiting[0x2f5]==1 && activation_ticks<activation_frames){
        move=(gh_enemy202_move){0};
        CHECK(!gh_enemy202_move_bind_room_state(&move,room));
        CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
        waiting_run=gh_enemy202_move_00208be0(&move,waiting_enemy,&player.view,elf,elf_size);
        if(waiting_run)fprintf(stderr,"selector1 motion tick %u/%u status%d pc=%08x stage=%u state=%08x\n",
            activation_ticks,activation_frames,waiting_run,move.frontier,move.substate67_stage,
            word(waiting+0x2f4));
        CHECK(!waiting_run && !move.frontier && move.original_returned);
        activation_ticks++;
    }
    fprintf(stderr,"selector1 motion returned after %u/%u ticks, state %08x\n",
        activation_ticks,activation_frames,word(waiting+0x2f4));
    CHECK(activation_ticks==activation_frames && waiting[0x2f5]!=1 && waiting[0x2f6]==0);
    static const unsigned app[3]={9,0,0};
    static const unsigned dependency[3]={0x202,0x203,0x200};
    static const unsigned rows[3][2]={{0x490,0x494},{0x648,0x9c},{0x98,0x9c}};
    for(unsigned i=0;i<3;i++){
        gh_enemy_actor *entry=selector1_other[i].enemy202;
        uint8_t *actor=selector1_other[i].actor->view.bytes;
        CHECK(actor[0x1650]==app[i]&&word(actor+0x564)==dependency[i]&&
            word(actor+0x2f4)==0x00000100);
        CHECK((gh_enemy_timers_held_weapon(&entry->timers)!=NULL)==(i==0));
    }
    /* Both wait calls set t1=zero in the JAL delay slot. The callee
     * branches past 2A84A8 only for nonzero t1. Check the caller and
     * callee words from the actual boot image before testing the actors. */
    const uint8_t *wait6b = gh_elf_file_span(elf, elf_size, 0x23c344, 8);
    const uint8_t *wait6c = gh_elf_file_span(elf, elf_size, 0x23d134, 8);
    const uint8_t *wait_release = gh_elf_file_span(elf, elf_size, 0x2a85b0, 12);
    CHECK(wait6b && wait6c && wait_release && word(wait6b) == 0x0c0aa15e && word(wait6b + 4) == 0x482d &&
          !memcmp(wait6b, wait6c, 8) && word(wait_release) == 0x15200003 &&
          word(wait_release + 8) == 0x0c0aa12a);
    for(unsigned stamp=3;stamp<=5;stamp++){
        gh_game_title_player *scene_enemy=NULL;
        uint32_t scene_handle=0;
        gh_enemy_ems_live scene_live={0};
        CHECK(!gh_enemy_manager_get_00290868(init,(uint8_t)stamp,&scene_enemy)&&scene_enemy);
        CHECK(!gh_enemy_ems_handle_for_actor(owner,scene_enemy,&scene_handle)&&scene_handle);
        CHECK(!gh_enemy_ems_live_at(owner,scene_handle,&scene_live)&&scene_live.enemy202);
        gh_enemy_actor *entry=scene_live.enemy202;
        uint8_t *actor=entry->entry.object.view.bytes;
        uint8_t before[0x1978];memcpy(before,actor,sizeof(before));
        const gh_actor_motion saved_motion=entry->motion.motion;
        const gh_game_mt saved_rng=init->random;
        CHECK(actor[0x640]==stamp&&actor[0x1650]==2&&!gh_enemy_timers_held_weapon(&entry->timers));
        gh_game_mt expected=saved_rng;
        uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
        memcpy(actor+0x2f4,&(uint32_t){0x00006b00u},4);
        gh_enemy202_move frame={.stage=10};
        CHECK(!gh_enemy202_move_bind_navigation(&frame,navigation));
        CHECK(!gh_enemy202_move_bind_opacity(&frame,&opacity));
        const gh_actor_motion_status status=gh_enemy202_move_00208be0(&frame,entry,&player.view,elf,elf_size);
        if(status)fprintf(stderr,"stamp4 selector6B status%d pc%08x stage%u\n",status,frame.frontier,frame.substate67_stage);
        CHECK(!status&&frame.original_returned&&frame.pending_ai_pc==0x23b968);
        const unsigned rows[]={0x3c4,0x3cc,0x3d4,0x3dc,0x3ec};
        CHECK(frame.reaction_resource_offset==rows[draw%5]&&frame.substate67_motion.motion_offset==
              word(entry->entry.resource.bytes+rows[draw%5])&&
              frame.substate67_motion.release_previous==1);
        CHECK(!memcmp(&expected,&init->random,sizeof(expected)));
        memcpy(actor,before,sizeof(before));entry->motion.motion=saved_motion;init->random=saved_rng;
        CHECK(!verify_registered_square_lethal(b,entry,&player,tail.give_objects,&ledger,&lb,room,elf,elf_size,navigation,&opacity));
        if(stamp==4||stamp==5){
            /* Original23C620 default: real registered EM02/03 resources,
             * all six original MT-selected rows, no HP mutation. */
            /* 23D114 calls 276468 for both EM02 and EM03. The mirror
             * belongs to the actor, independently of the chosen row. */
            unsigned six_rows[2]={0};
            for(unsigned trial=0;trial<64;++trial){
                memcpy(actor,before,sizeof(before));entry->motion.motion=saved_motion;init->random=saved_rng;
                uint32_t ignored;for(unsigned skip=0;skip<trial;++skip)CHECK(!gh_game_mt_next_0030f348(&init->random,&ignored));
                gh_game_mt six_rng=init->random;uint32_t six_draw;CHECK(!gh_game_mt_next_0030f348(&six_rng,&six_draw));
                const unsigned mirror=trial&1u;
                actor[0x17c3]=(uint8_t)mirror;
                memcpy(actor+0x2f4,&(uint32_t){0x6c00},4);
                memset(actor+0x16c4,0,4);memcpy(actor+0x5a8,&(float){1},4);memset(actor+0x3ac,0,2);
                frame=(gh_enemy202_move){.stage=10};
                CHECK(!gh_enemy202_move_bind_navigation(&frame,navigation)&&!gh_enemy202_move_bind_opacity(&frame,&opacity));
                const gh_actor_motion_status six_c=gh_enemy202_move_00208be0(&frame,entry,&player.view,elf,elf_size);
                if(six_c)fprintf(stderr,"registered6C stamp%u status%d pc%08X stage%u\n",stamp,six_c,frame.frontier,frame.substate67_stage);
                const unsigned six_row=0x3c4+8*(six_draw%6u);six_rows[mirror]|=1u<<(six_draw%6u);
                CHECK(!six_c&&frame.original_returned&&frame.pending_ai_pc==0x23c620&&
                    frame.reaction_resource_offset==six_row&&frame.substate67_motion.release_previous&&
                    frame.substate67_motion.motion_offset==word(entry->entry.resource.bytes+six_row)&&
                    frame.substate67_motion.candidate_offset==word(entry->entry.resource.bytes+six_row+4)&&
                    frame.substate67_motion.flags==2u*mirror&&
                    frame.substate67_motion.blend_frames==10&&actor[0x2f6]==1&&
                    !memcmp(&six_rng,&init->random,sizeof(six_rng))&&word(actor+0x548)==word(before+0x548));
                uint8_t snapshot[sizeof(before)];memcpy(snapshot,actor,sizeof(snapshot));
                CHECK(!gh_enemy202_move_00208be0(&frame,entry,&player.view,elf,elf_size)&&
                    !memcmp(snapshot,actor,sizeof(snapshot))&&!memcmp(&six_rng,&init->random,sizeof(six_rng)));
            }
            CHECK(six_rows[0] == 63 && six_rows[1] == 63);
            /* 23C760 treats any nonzero detail as the override. Reject a
             * normally valid pair from the wrong row before issuing it. */
            memcpy(actor, before, sizeof(before));
            entry->motion.motion = saved_motion;
            init->random = saved_rng;
            memcpy(actor + 0x2f4, &(uint32_t){0xff006c00}, 4);
            const uint8_t *dir = entry->entry.resource.bytes;
            CHECK(!gh_actor_motion_parameters_supported(&entry->motion.motion.b, word(dir + 0x3c4),
                                                        word(dir + 0x3c8), 0, 10, 0));
            CHECK(gh_actor_motion_parameters_supported(&entry->motion.motion.b, word(dir + 0x3e4),
                                                       word(dir + 0x3e8), 0, 10, 0));
            if(stamp==5)for(unsigned invalid=0;invalid<4;++invalid){
                memcpy(actor,before,sizeof(before));entry->motion.motion=saved_motion;init->random=saved_rng;
                memcpy(actor+0x2f4,&(uint32_t){0x6c00},4);memset(actor+0x16c4,0,4);
                if(invalid==0)actor[0x2f6]=0xff;
                if(invalid==1)actor[0x2f6]=2;
                if(invalid==2)actor[0x17c3]=2;
                if(invalid==3)memcpy(actor+0x564,&(uint32_t){0x202},4);
                frame=(gh_enemy202_move){.stage=10};
                CHECK(!gh_enemy202_move_bind_navigation(&frame,navigation)&&!gh_enemy202_move_bind_opacity(&frame,&opacity));
                CHECK(gh_enemy202_move_00208be0(&frame,entry,&player.view,elf,elf_size)!=GH_ACTOR_MOTION_OK&&
                    !memcmp(&saved_rng,&init->random,sizeof(saved_rng))&&word(actor+0x548)==word(before+0x548));
            }
            memcpy(actor,before,sizeof(before));entry->motion.motion=saved_motion;init->random=saved_rng;
            /* The same released owners retain the original234E24 grab bind,
             * including the rank5 alternate SEQ and C1 previous release. */
            const uint16_t grab_heat=death_half(entry->entry.b.save.bytes+0x1c);
            float grab_player[3];memcpy(grab_player,player.view.alias_f0,12);
            /* 234D90 takes either side from 276468 before 23566C. */
            for(unsigned rank5=0;rank5<2;++rank5)for(unsigned side=0;side<2;++side){
                memcpy(actor,before,sizeof(before));entry->motion.motion=saved_motion;init->random=saved_rng;
                memcpy(actor+0x2f4,&(uint32_t){0x4b00},4);memset(actor+0x16c4,0,4);
                actor[0x17c3]=(uint8_t)side;
                memset(actor+0x17cc,0,4);memcpy(actor+0x5a8,&(float){1},4);
                memcpy((uint8_t *)entry->entry.b.save.bytes+0x1c,&(uint16_t){rank5?32767:0},2);
                float far[3];memcpy(far,entry->entry.object.view.alias_f0,12);far[0]+=100;
                memcpy(player.view.alias_f0,far,12);
                frame=(gh_enemy202_move){.stage=10};
                CHECK(!gh_enemy202_move_bind_navigation(&frame,navigation)&&!gh_enemy202_move_bind_opacity(&frame,&opacity));
                const gh_actor_motion_status grab=gh_enemy202_move_00208be0(&frame,entry,&player.view,elf,elf_size);
                if(grab)fprintf(stderr,"released4B stamp%u rank5%u status%d pc%08X stage%u\n",stamp,rank5,grab,frame.frontier,frame.substate67_stage);
                CHECK(!grab&&frame.original_returned&&frame.pending_ai_pc==0x234d30&&
                    frame.substate67_motion.flags==2u*side&&frame.substate67_motion.release_previous&&frame.substate67_motion.blend_frames==10&&
                    frame.substate67_motion.motion_offset==word(entry->entry.resource.bytes+0x7cc)&&
                    frame.substate67_motion.candidate_offset==word(entry->entry.resource.bytes+(rank5?0x7d4:0x7d0))&&
                    !memcmp(&saved_rng,&init->random,sizeof(saved_rng))&&word(actor+0x548)==word(before+0x548));
                uint8_t snapshot[sizeof(before)];memcpy(snapshot,actor,sizeof(snapshot));
                CHECK(!gh_enemy202_move_00208be0(&frame,entry,&player.view,elf,elf_size)&&
                    !memcmp(snapshot,actor,sizeof(snapshot))&&!memcmp(&saved_rng,&init->random,sizeof(saved_rng)));
            }
            for(unsigned invalid=0;invalid<4;++invalid){
                memcpy(actor,before,sizeof(before));entry->motion.motion=saved_motion;init->random=saved_rng;
                memcpy(actor+0x2f4,&(uint32_t){0x4b00},4);memset(actor+0x16c4,0,4);
                if(invalid==0)actor[0x2f7]=1;
                if(invalid==1)actor[0x2f6]=2;
                if(invalid==2)actor[0x17c3]=2;
                if(invalid==3)memcpy(actor+0x564,&(uint32_t){0x200},4);
                frame=(gh_enemy202_move){.stage=10};
                CHECK(!gh_enemy202_move_bind_navigation(&frame,navigation)&&!gh_enemy202_move_bind_opacity(&frame,&opacity));
                CHECK(gh_enemy202_move_00208be0(&frame,entry,&player.view,elf,elf_size)!=GH_ACTOR_MOTION_OK&&
                    !memcmp(&saved_rng,&init->random,sizeof(saved_rng))&&word(actor+0x548)==word(before+0x548));
            }
            memcpy(player.view.alias_f0,grab_player,12);memcpy((uint8_t *)entry->entry.b.save.bytes+0x1c,&grab_heat,2);
            memcpy(actor,before,sizeof(before));entry->motion.motion=saved_motion;init->random=saved_rng;
            /* Real AT02 EM02/EM03 can release mode6 to mode0 before 262AA8.
             * Its canonical descriptor still owns the common near checks. */
            for(unsigned trial=0;trial<11;++trial){
                memcpy(actor,before,sizeof(before));entry->motion.motion=saved_motion;init->random=saved_rng;
                memcpy(actor+0x2f4,&(uint32_t){0x00020000},4);memset(actor+0x16c4,0,4);
                memcpy(actor+0x16d0,&(uint32_t){0x04200402},4);memcpy(actor+0x16d4,&(uint32_t){0x08000000},4);
                memcpy(actor+0x618,&(uint32_t){0x42842eb3},4);memset(actor+0x760,0,4);
                memcpy(actor+0x16c0,&(float){1},4);memset(actor+0x1734,0,4);
                const uint32_t published=entry->entry.published;
                const gh_enemy_request request=entry->entry.request;
                const gh_actor_model *identity=entry->entry.initialize.model.model.native_identity;
                if(trial==6)memcpy(actor+0x2f4,&(uint32_t){0x00010000},4);
                if(trial==7)memcpy(actor+0x2f4,&(uint32_t){0},4);
                if(trial==8){
                    memcpy(actor+0x2f4,&(uint32_t){0x00030000},4);
                    memcpy(actor+0x618,&(uint32_t){0x4164fc33},4);
                }
                if(trial==9){
                    memcpy(actor+0x2f4,&(uint32_t){0x00010500},4);
                    memcpy(actor+0x618,&(uint32_t){0x41ded540},4);
                }
                if(trial==10){
                    memcpy(actor+0x2f4,&(uint32_t){0x01010700},4);
                    memcpy(actor+0x618,&(uint32_t){0x3f8a5579},4);
                }
                /* Each injected selector site owns a real directory and
                 * completed 157C18 sample before any negative mutation. */
                const unsigned idle_row = trial == 10                              ? 0x658
                                          : trial == 7 || trial == 8 || trial == 9 ? 0x650
                                                                                   : 0x648;
                gh_actor_motion_call idle_open = {0};
                memcpy(actor + 0x444, &(float){1}, 4);
                memcpy(actor + 0x3a8, &(float){1}, 4);
                memset(actor + 0x430, 0, 4);
                CHECK(!gh_actor_motion_call_open_parameters_002a8578(
                          &idle_open, &entry->motion.motion, &entry->motion.motion.b,
                          word(entry->entry.resource.bytes + idle_row),
                          word(entry->entry.resource.bytes + idle_row + 4), 0, 10, 2u * actor[0x17c3], 1) &&
                      !gh_actor_motion_call_step_002a8578(&idle_open) &&
                      sample_approach_before_choice(&entry->motion.motion));
                if(trial==1)entry->entry.published=0;
                if(trial==2)entry->entry.request.appearance=1;
                if(trial==3)memcpy(actor+0x6ec,&(uint32_t){1},4);
                if(trial==4)entry->entry.initialize.model.model.native_identity=NULL;
                if(trial==5)actor[0x17c3]=1;
                frame=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x211c08,.substate67_stage=46};
                if(trial==9){frame.pending_ai_pc=0x2130c8;frame.substate67_stage=188;}
                if(trial==10){frame.pending_ai_pc=0x213ea8;frame.substate67_stage=209;}
                CHECK(!gh_enemy202_move_bind_navigation(&frame,navigation)&&!gh_enemy202_move_bind_opacity(&frame,&opacity));
                const gh_actor_motion_status near=gh_enemy202_move_00208be0(&frame,entry,&player.view,elf,elf_size);
                if(!trial||trial>=6){
                    if(near)fprintf(stderr,"releasedEM03 near status%d pc%08X sub%u\n",near,frame.frontier,frame.substate67_stage);
                    CHECK(!near&&frame.original_returned&&word(actor+0x2f4)==0x1300);
                    const gh_game_mt once=init->random;uint8_t snapshot[sizeof(before)];memcpy(snapshot,actor,sizeof(snapshot));
                    CHECK(!gh_enemy202_move_00208be0(&frame,entry,&player.view,elf,elf_size)&&
                        !memcmp(snapshot,actor,sizeof(snapshot))&&!memcmp(&once,&init->random,sizeof(once)));
                }else{fprintf(stderr,"releasedEM03 rejected trial%u status%d pc%08X state%08X\n",trial,near,frame.frontier,word(actor+0x2f4));CHECK(
                    ((near==GH_ACTOR_MOTION_UNSUPPORTED&&frame.frontier==0x262aa8)||
                     ((trial==1||trial==2||trial==4)&&near==GH_ACTOR_MOTION_ARGUMENT&&!frame.frontier))&&word(actor+0x2f4)==0x00020000);}
                CHECK(word(actor+0x548)==word(before+0x548)&&!memcmp(&saved_rng,&init->random,sizeof(saved_rng)));
                entry->entry.published=published;entry->entry.request=request;entry->entry.initialize.model.model.native_identity=(gh_actor_model *)identity;
            }
            memcpy(actor,before,sizeof(before));entry->motion.motion=saved_motion;init->random=saved_rng;
            puts("PASS canonical released formation EM03 near262AA8 original early escape+idempotence, noMT/HP; unpublished/wrongdescriptor/weapon/model/mode rejected");
            /* Full 2147D0 entry: real EM02 rows and the original common
             * manager reaction; variant2 uses exactly its original one draw. */
            const uint8_t manager_reaction=init->enemies[0x53d];
            for(unsigned variant=0;variant<3;++variant){
                memcpy(actor,before,sizeof(before));entry->motion.motion=saved_motion;init->random=saved_rng;
                memcpy(actor+0x2f4,&(uint32_t){0x900|(variant<<24)},4);memset(actor+0x16c4,0,4);
                memcpy(actor+0x618,&(uint32_t){0x3fa981b1},4);memset(actor+0x16c0,0,4);
                memset(actor+0x1734,0,4);memset(actor+0x770,0,4);memset(actor+0x17cc,0,4);
                memset(actor+0x16d8,0,4);memcpy(actor+0x5a8,&(float){1},4);
                init->enemies[0x53d]=1;
                entry->motion.motion.b.sound=record_stamp19_attack_sound;entry->motion.motion.b.sound_context=entry;
                gh_game_mt side_rng=saved_rng;uint32_t side_draw=0;
                if(variant==2)CHECK(!gh_game_mt_next_0030f348(&side_rng,&side_draw));
                const unsigned row=0x66c+((variant==2?side_draw&1u:variant)?8:0);
                frame=(gh_enemy202_move){.stage=10};
                CHECK(!gh_enemy202_move_bind_navigation(&frame,navigation)&&!gh_enemy202_move_bind_opacity(&frame,&opacity));
                const gh_actor_motion_status side=gh_enemy202_move_00208be0(&frame,entry,&player.view,elf,elf_size);
                if(side)fprintf(stderr,"released sidestep variant%u status%d pc%08X stage%u row%X\n",variant,side,frame.frontier,frame.substate67_stage,frame.reaction_resource_offset);
                CHECK(!side&&frame.original_returned&&frame.pending_ai_pc==0x2147d0&&
                    frame.reaction_resource_offset==row&&frame.substate67_motion.release_previous&&
                    frame.substate67_motion.motion_offset==word(entry->entry.resource.bytes+row)&&
                    frame.substate67_motion.candidate_offset==word(entry->entry.resource.bytes+row+4)&&
                    word(actor+0x2f4)==0x01000700&&!memcmp(&side_rng,&init->random,sizeof(side_rng))&&
                    word(actor+0x548)==word(before+0x548));
                const gh_game_mt once=init->random;uint8_t snapshot[sizeof(before)];memcpy(snapshot,actor,sizeof(snapshot));
                CHECK(!gh_enemy202_move_00208be0(&frame,entry,&player.view,elf,elf_size)&&
                    !memcmp(snapshot,actor,sizeof(snapshot))&&!memcmp(&once,&init->random,sizeof(once)));
                /* Retry the original tail after its completed bind, with
                 * current state already changed by a native chooser. */
                frame.original_returned=0;frame.stage=10;frame.substate67_stage=109;
                const uint8_t *bound_resource=frame.substate67_motion.next.resource;
                frame.substate67_motion.next.resource=bound_resource+1;
                CHECK(gh_enemy202_move_00208be0(&frame,entry,&player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
                    frame.frontier==0x262aa8&&!memcmp(snapshot,actor,sizeof(snapshot))&&
                    !memcmp(&once,&init->random,sizeof(once)));
                frame.substate67_motion.next.resource=bound_resource;
                CHECK(!gh_enemy202_move_00208be0(&frame,entry,&player.view,elf,elf_size)&&
                    frame.original_returned&&word(actor+0x2f4)==0x01000700&&
                    word(actor+0x548)==word(snapshot+0x548)&&
                    !memcmp(&once,&init->random,sizeof(once)));
            }
            /* 214298 has a rank-gated tail for variant0, and an ended
             * motion call for variant1. Both use the actual67C/684 pairs. */
            for(unsigned variant=0;variant<2;++variant){
                memcpy(actor,before,sizeof(before));entry->motion.motion=saved_motion;init->random=saved_rng;
                memcpy(actor+0x2f4,&(uint32_t){0x800|(variant<<24)},4);memset(actor+0x16c4,0,4);
                memcpy(actor+0x618,&(uint32_t){0x3f12223a},4);memset(actor+0x16c0,0,4);
                memset(actor+0x1734,0,4);memset(actor+0x770,0,4);memset(actor+0x17cc,0,4);
                memset(actor+0x16d8,0,4);memcpy(actor+0x5a8,&(float){1},4);
                init->enemies[0x53d]=1;
                entry->motion.motion.b.sound=record_stamp19_attack_sound;entry->motion.motion.b.sound_context=entry;
                int chosen=0;
                for(unsigned tick=0;tick<60&&!chosen;++tick){
                    frame=(gh_enemy202_move){.stage=10};
                    CHECK(!gh_enemy202_move_bind_navigation(&frame,navigation)&&!gh_enemy202_move_bind_opacity(&frame,&opacity));
                    const gh_actor_motion_status turn=gh_enemy202_move_00208be0(&frame,entry,&player.view,elf,elf_size);
                    if(turn)fprintf(stderr,"released turn variant%u tick%u status%d pc%08X stage%u\n",variant,tick,turn,frame.frontier,frame.substate67_stage);
                    CHECK(!turn&&frame.original_returned&&frame.pending_ai_pc==0x214298&&
                        !memcmp(&saved_rng,&init->random,sizeof(saved_rng))&&word(actor+0x548)==word(before+0x548));
                    if(!tick)CHECK(frame.substate67_motion.release_previous&&frame.substate67_motion.blend_frames==5&&
                        (frame.substate67_motion.motion_offset==word(entry->entry.resource.bytes+0x67c)||
                         frame.substate67_motion.motion_offset==word(entry->entry.resource.bytes+0x684)));
                    chosen=word(actor+0x2f4)==0x01000700;
                }
                CHECK(chosen);
            }
            /* Original 23AFD8:264 is the same interface after15 native
             * timer ticks, with the already implemented7C4 counter resource. */
            for(unsigned variant=0;variant<2;++variant){
                memcpy(actor,before,sizeof(before));entry->motion.motion=saved_motion;init->random=saved_rng;
                memcpy(actor+0x2f4,&(uint32_t){0x6900|(variant<<24)},4);memset(actor+0x16c4,0,4);
                memcpy(actor+0x618,&(uint32_t){0x4140fcef},4);memset(actor+0x16c0,0,4);
                memset(actor+0x1734,0,4);memset(actor+0x173c,0,4);memset(actor+0x770,0,4);memset(actor+0x17cc,0,4);
                memcpy(actor+0x5a8,&(float){1},4);init->enemies[0x53d]=1;
                entry->motion.motion.b.sound=record_stamp19_attack_sound;entry->motion.motion.b.sound_context=entry;
                gh_game_mt counter_rng=saved_rng;uint32_t ignored;
                CHECK(!gh_game_mt_next_0030f348(&counter_rng,&ignored)&&!gh_game_mt_next_0030f348(&counter_rng,&ignored));
                int chosen=0;
                for(unsigned tick=0;tick<40&&!chosen;++tick){
                    frame=(gh_enemy202_move){.stage=10};
                    CHECK(!gh_enemy202_move_bind_navigation(&frame,navigation)&&!gh_enemy202_move_bind_opacity(&frame,&opacity));
                    const gh_actor_motion_status recover=gh_enemy202_move_00208be0(&frame,entry,&player.view,elf,elf_size);
                    if(recover)fprintf(stderr,"released counter variant%u tick%u status%d pc%08X stage%u\n",variant,tick,recover,frame.frontier,frame.substate67_stage);
                    CHECK(!recover&&frame.original_returned&&frame.pending_ai_pc==0x23afd8&&
                        !memcmp(&counter_rng,&init->random,sizeof(counter_rng))&&word(actor+0x548)==word(before+0x548));
                    if(!tick)CHECK(frame.substate67_motion.release_previous&&frame.substate67_motion.blend_frames==3&&
                        frame.substate67_motion.motion_offset==word(entry->entry.resource.bytes+0x7c4)&&
                        frame.substate67_motion.candidate_offset==word(entry->entry.resource.bytes+0x7c8));
                    chosen=word(actor+0x2f4)==0x6c00;
                }
                CHECK(chosen);
            }
            init->enemies[0x53d]=manager_reaction;
            memcpy(actor,before,sizeof(before));entry->motion.motion=saved_motion;init->random=saved_rng;
            puts("PASS registered EM02/EM03 original0900 variants0/1/2 rows66C/674 -> common262AA8 manager reaction, exact MT/C1/HP and idempotent completion");
            /* The same authored owner takes original selector06 row660/664. */
            memcpy(actor+0x2f4,&(uint32_t){0x600},4);memset(actor+0x16c4,0,4);
            memcpy(actor+0x618,&(uint32_t){0x428066c0},4);memset(actor+0x16c0,0,4);
            memcpy(actor+0x16d0,&(uint32_t){0x04000000},4);memset(actor+0x1734,0,4);
            memcpy(actor+0x16d8,&(uint32_t){3},4);memcpy(actor+0x16a0,player.view.alias_f0,12);
            memcpy(actor+0x17d0,&(uint32_t){word((const uint8_t *)b->entry.work+0x210)^1u},4);
            memcpy(actor+0x5a8,&(float){1},4);
            gh_game_mt chase_rng=saved_rng;uint32_t chase_draw;CHECK(!gh_game_mt_next_0030f348(&chase_rng,&chase_draw));
            frame=(gh_enemy202_move){.stage=10};
            CHECK(!gh_enemy202_move_bind_navigation(&frame,navigation)&&!gh_enemy202_move_bind_opacity(&frame,&opacity));
            const gh_actor_motion_status chase=gh_enemy202_move_00208be0(&frame,entry,&player.view,elf,elf_size);
            fprintf(stderr,"releasedEM03 selector06 status%d pc%08X sub%u returned%u ai%08X motion%zx/%X candidate%zx/%X release%u state%08X hold%u delay%u/%u rng%d\n",chase,frame.frontier,frame.substate67_stage,frame.original_returned,frame.pending_ai_pc,frame.substate67_motion.motion_offset,word(entry->entry.resource.bytes+0x660),frame.substate67_motion.candidate_offset,word(entry->entry.resource.bytes+0x664),frame.substate67_motion.release_previous,word(actor+0x2f4),word(actor+0x5f0),word(actor+0x5f4),120+chase_draw%60u,memcmp(&chase_rng,&init->random,sizeof(chase_rng)));
            CHECK(!chase&&frame.original_returned&&frame.pending_ai_pc==0x213710&&
                frame.substate67_motion.motion_offset==word(entry->entry.resource.bytes+0x660)&&
                frame.substate67_motion.candidate_offset==word(entry->entry.resource.bytes+0x664)&&
                frame.substate67_motion.release_previous&&word(actor+0x2f4)==0x1300&&word(actor+0x16c4)==6&&word(actor+0x5f0)==89&&
                word(actor+0x5f4)==120+chase_draw%60u&&!memcmp(&chase_rng,&init->random,sizeof(chase_rng)));
            memcpy(actor,before,sizeof(before));entry->motion.motion=saved_motion;init->random=saved_rng;
            puts("PASS released formation EM03 selector06 canonical row660/664, release previous, oneMT/hold90->89 then original home-range return13/6");
            /* Within actual melee range, reuse the normal dep202/203 selector. */
            memcpy(actor+0x2f4,&(uint32_t){0x1500},4);memset(actor+0x16c4,0,4);
            memcpy(actor+0x618,&(uint32_t){0x3fa5a77d},4);memset(actor+0x3ac,0,2);
            memcpy(actor+0x5a8,&(float){1},4);
            entry->motion.motion.b.sound=record_stamp19_attack_sound;entry->motion.motion.b.sound_context=entry;
            gh_game_mt strike_rng=saved_rng;uint32_t strike_draw;CHECK(!gh_game_mt_next_0030f348(&strike_rng,&strike_draw));
            unsigned strike_heat;CHECK(!gh_core_save_game_level_001fa010(b->entry.save,elf,elf_size,&strike_heat));
            const unsigned strike_row=strike_draw%3u==2?0x6b0:strike_heat>1&&strike_draw%3u!=1?0x6f4:0x6a4;
            frame=(gh_enemy202_move){.stage=10};
            CHECK(!gh_enemy202_move_bind_navigation(&frame,navigation)&&!gh_enemy202_move_bind_opacity(&frame,&opacity));
            const gh_actor_motion_status strike=gh_enemy202_move_00208be0(&frame,entry,&player.view,elf,elf_size);
            if(strike)fprintf(stderr,"released formation strike status%d pc%08X row%X phase%u\n",strike,frame.frontier,frame.reaction_resource_offset,actor[0x2f6]);
            CHECK(!strike&&frame.original_returned&&frame.pending_ai_pc==0x21a538&&actor[0x2f6]==1&&
                frame.reaction_resource_offset==strike_row&&frame.substate67_motion.motion_offset==word(entry->entry.resource.bytes+strike_row)&&
                frame.substate67_motion.release_previous&&entry->motion.motion.original_call.release_previous&&
                word(actor+0x1870)==2&&word(actor+0x1874)==(strike_draw%3u==2?60:20)&&
                word(actor+0x1878)==(strike_draw%3u==2?0x3e:0x37)&&word(actor+0x187c)==UINT32_MAX&&
                !(word(actor+0x1880)&0xffffu)&&!memcmp(&strike_rng,&init->random,sizeof(strike_rng)));
            memcpy(actor,before,sizeof(before));entry->motion.motion=saved_motion;init->random=saved_rng;
            puts("PASS actual released formation dep202/203 melee selector, canonical row/shape2/power/kind/default cue, exactly oneMT");
            CHECK(!verify_released_formation_effect(disc,room_bundle,entry,&player,navigation,&opacity,effect_bind,elf,elf_size));
            CHECK(!verify_released_formation_standing_death(entry));
            CHECK(!verify_registered_ground_retirement(disc,room_bundle,entry,&player.view,effect_bind,elf,elf_size));
            CHECK(!verify_released_formation_take(b,entry,&player,&tail,&lb,&ledger,elf,elf_size,navigation,&opacity,effect_bind,0,0));
        }
        if(stamp==4){
            /* Corrected replay: active AT02 EM02 has released home_mode0
             * and still calls the original far262AA8 prefix at distance1579. */
            float saved_player_position[3];memcpy(saved_player_position,player.view.alias_f0,12);
            for(unsigned trial=0;trial<5;++trial){
                memcpy(actor,before,sizeof(before));entry->motion.motion=saved_motion;init->random=saved_rng;
                memcpy(player.view.alias_f0,(float[]){0,0,0},12);
                memcpy(entry->entry.object.view.alias_f0,(float[]){40,0,0},12);
                memcpy(actor+0x2f4,&(uint32_t){0x00020000},4);memset(actor+0x16c4,0,4);
                memcpy(actor+0x16d0,&(uint32_t){0x04200402},4);memset(actor+0x16d4,0,4);
                memcpy(actor+0x618,&(uint32_t){0x44c57dbd},4);
                memset(actor+0x16c0,0,4);memset(actor+0x1734,0,4);memset(actor+0x770,0,4);memset(actor+0x17cc,0,4);
                memset(actor+0x16ec,0,4);memcpy(actor+0x1644,&(uint32_t){word(actor+0x1644)&~0x40000000u},4);
                memcpy(actor+0x5f4,&(uint32_t){15},4);memcpy(actor+0x16d8,&(uint32_t){3},4);
                memcpy(actor+0x1660,(float[]){trial?0:30,0,0},12);
                memcpy(actor+0x16c8,&(float){trial?100:5},4);
                gh_actor_motion_call idle_open = {0};
                memcpy(actor + 0x444, &(float){1}, 4);
                memcpy(actor + 0x3a8, &(float){1}, 4);
                memset(actor + 0x430, 0, 4);
                CHECK(!gh_actor_motion_call_open_parameters_002a8578(
                          &idle_open, &entry->motion.motion, &entry->motion.motion.b,
                          word(entry->entry.resource.bytes + 0x648),
                          word(entry->entry.resource.bytes + 0x64c), 0, 10, 2u * actor[0x17c3], 1) &&
                      !gh_actor_motion_call_step_002a8578(&idle_open) &&
                      sample_approach_before_choice(&entry->motion.motion));
                if(trial==2)actor[0x1650]=1;
                if(trial==3)memcpy(actor+0x16c4,&(uint32_t){9},4);
                if(trial==4)memcpy(actor+0x640,&(uint16_t){6},2);
                frame=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x211c08,.substate67_stage=46};
                CHECK(!gh_enemy202_move_bind_navigation(&frame,navigation)&&!gh_enemy202_move_bind_opacity(&frame,&opacity));
                const gh_actor_motion_status far=gh_enemy202_move_00208be0(&frame,entry,&player.view,elf,elf_size);
                /* 26E588 uses +16C0 and the home radius, not the prior
                 * +16C4 destination mode. Preserve mode 9 if no replacement
                 * destination was selected, with the same wait decrement. */
                if (trial < 2 || trial == 3) {
                  if (far)
                    fprintf(stderr, "stamp4 far trial%u status%d pc%08X sub%u\n", trial, far,
                            frame.frontier, frame.substate67_stage);
                  CHECK(!far && frame.original_returned && word(actor + 0x548) == word(before + 0x548) &&
                        !memcmp(&saved_rng, &init->random, sizeof(saved_rng)));
                  if (!trial)
                    CHECK(word(actor + 0x2f4) == 0x1300 && word(actor + 0x16c4) == 6 &&
                          word(actor + 0x16c0) == 0x43e10000u && !(word(actor + 0x16d0) & 2u) &&
                          !memcmp(actor + 0x16b0, actor + 0x1660, 12));
                  else
                    CHECK(word(actor + 0x2f4) == 0x00020000 &&
                          word(actor + 0x16c4) == (trial == 3 ? 9u : 0u) && word(actor + 0x5f4) == 14);
                } else
                  CHECK(far == GH_ACTOR_MOTION_UNSUPPORTED && frame.frontier == 0x262aa8 &&
                        !memcmp(&saved_rng, &init->random, sizeof(saved_rng)));
            }
            memcpy(player.view.alias_f0,saved_player_position,12);
            memcpy(actor,before,sizeof(before));entry->motion.motion=saved_motion;init->random=saved_rng;
            puts(
                "PASS real AT02 stamp4 active far262AA8: original home-range choice vs no attack, unchanged MT/HP, retained mode, wrong appearance/stamp rejected");
        }
        if(stamp==3){
            memcpy(actor+0x2f4,&(uint32_t){0x00001300},4);
            memcpy(actor+0x16c0,&(uint32_t){0x43e08000},4);
            memcpy(actor+0x16c4,&(uint32_t){6},4);
            memcpy(actor+0x16b0,entry->entry.object.view.alias_f0,12);
            frame=(gh_enemy202_move){0};
            CHECK(!gh_enemy202_move_bind_opacity(&frame,&opacity));
            CHECK(!gh_enemy202_move_bind_navigation(&frame,navigation));
            CHECK(!gh_enemy202_move_bind_room_state(&frame,room));
            const gh_actor_motion_status home=gh_enemy202_move_00208be0(&frame,entry,&player.view,elf,elf_size);
            CHECK(!home&&frame.original_returned&&frame.pending_ai_pc==0x218c48&&
                  frame.substate67_motion.motion_offset==word(entry->entry.resource.bytes+0xc0));
            memcpy(actor,before,sizeof(before));entry->motion.motion=saved_motion;init->random=saved_rng;
            /* Real registered MD0, original mode3 B0/B4 row and complete
             * Move through active camera/ground, root deltas and body tail. */
            memcpy(actor+0x2f4,&(uint32_t){0x1300},4);
            memcpy(actor+0x16c4,&(uint32_t){3},4);
            memcpy(actor+0x16c0,&(uint32_t){0x497423fe},4);
            float pursuit_target[3];memcpy(pursuit_target,entry->entry.object.view.alias_f0,12);
            pursuit_target[2]+=10;
            memcpy(actor+0x16a0,pursuit_target,12);memcpy(actor+0x16b0,pursuit_target,12);
            memcpy(actor+0x104,&(uint32_t){0},4);memcpy(actor+0x618,&(float){100},4);
            frame=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x218c48};
            CHECK(!gh_enemy202_move_bind_opacity(&frame,&opacity));
            CHECK(!gh_enemy202_move_bind_navigation(&frame,navigation));
            CHECK(!gh_enemy202_move_bind_room_state(&frame,room));
            const gh_actor_motion_status pursuit=gh_enemy202_move_00208be0(&frame,entry,&player.view,elf,elf_size);
            if(pursuit)fprintf(stderr,"registered MD0 pursuit status%u pc%X stage%u\n",pursuit,frame.frontier,frame.substate67_stage);
            CHECK(!pursuit&&frame.original_returned&&frame.pending_ai_pc==0x218c48&&
                  frame.substate67_motion.complete&&
                  frame.substate67_motion.motion_offset==word(entry->entry.resource.bytes+0xb0)&&
                  frame.substate67_motion.candidate_offset==word(entry->entry.resource.bytes+0xb4)&&
                  !memcmp(actor+0x54a,before+0x54a,2));
            memcpy(actor,before,sizeof(before));entry->motion.motion=saved_motion;init->random=saved_rng;
        }
        puts("PASS actual R100 stamps3–5 selector6B and canonical MT row");
    }
    gh_boot_work *work=b->entry.work;
    const uint32_t counter=word((const uint8_t*)work+0x210);
    CHECK(!word((const uint8_t*)work+0x1a0));
    CHECK(!gh_frame_rate_policy(work));
    gh_frame_random frame_random={.policy=GH_FRAME_CHOP_REFERENCE};
    gh_screen_fade fade={0};
    gh_screen_fade_context fade_context={512,2048-224,word((const uint8_t*)work+0x564),
        word((const uint8_t*)work+0x5e0)};
    CHECK(!gh_screen_fade_start_00307208(&fade,&fade_context,0,8,0,0xff000000u,0,15));
    gh_effect_release_bindings release=effect_bind->storage;
    release.actor_match=gh_effect_create_actor_match;
    release.context=release.effects;
    CHECK(weapon_live->weapon==gh_enemy_timers_held_weapon(&selector1_other[0].enemy202->timers));
    for(unsigned tick=0;tick<35;tick++){
        CHECK(!gh_frame_rate_policy(work)&&!gh_frame_counter_advance(work) &&
            !gh_frame_random_before_tasks_0030b008(&frame_random,&init->random,work));
        CHECK(word((const uint8_t*)work+0x210)==counter+tick+1);
        CHECK(!gh_collision_pairs_step_002b9d58(pairs,GH_STATIC_BINARY32_REFERENCE,&frontier));
        for(unsigned i=0;i<3;i++){
            gh_enemy_actor *entry=selector1_other[i].enemy202;
            uint8_t *actor=selector1_other[i].actor->view.bytes;
            gh_enemy202_move *frame=selector1_other[i].move202;
            if(frame->original_returned)*frame=(gh_enemy202_move){0};
            CHECK(!gh_enemy202_move_bind_room_state(frame,room));
            CHECK(!gh_enemy202_move_bind_navigation(frame,navigation));
            CHECK(!gh_enemy202_move_bind_opacity(frame,&opacity));
            gh_actor_motion_status status=gh_enemy202_move_00208be0(frame,entry,
                &player.view,elf,elf_size);
            if(status)fprintf(stderr,"selector1 stamp%u tick%u status%d pc=%08x stage=%u state=%08x\n",
                actor[0x640],tick,status,frame->frontier,frame->substate67_stage,word(actor+0x2f4));
            CHECK(!status && !frame->frontier && frame->original_returned);
            if(!tick)CHECK(word(actor+0x2f4)==0x00010100 && word(actor+0x5f0)==(i==0?30:29) &&
                frame->substate67_motion.motion_offset==word(entry->entry.resource.bytes+rows[i][0]) &&
                entry->motion.motion.sequence_offset==word(entry->entry.resource.bytes+rows[i][1]));
            if(i==0){
                gh_enemy_other_move *held=weapon_live->other_move;
                if(held->original_returned)*held=(gh_enemy_other_move){0};
                status=gh_enemy363_move_001c9860(held,weapon_live->weapon,release_held_effect,&release);
                if(status)fprintf(stderr,"selector1 held tick%u status%d pc=%08x\n",tick,status,held->frontier);
                CHECK(!status && !held->frontier && held->original_returned);
            }
        }
        int special;
        CHECK(!gh_enemy_manager_step_rates_00290250(init,work->canonical_rate574,&special));
        CHECK(!gh_hitarea_frame_resume_bound_001fdfd8(init,work,work->canonical_rate574,
            GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&frontier));
        gh_fade_draw draw;
        CHECK(!gh_screen_fade_step_00307388(&fade,&fade_context,&draw));
        CHECK(draw.visible==(tick<=15) && (!tick?draw.rgba==0xff000000u:1) &&
            (tick<15?fade.state==9:fade.state==0));
        if(tick==15)CHECK(!draw.rgba && draw.test==0x70000);
        if(tick==34)for(unsigned i=0;i<3;i++){
            const uint8_t *actor=selector1_other[i].actor->view.bytes;
            fprintf(stderr,"selector1 neutral stamp%u state=%08x cooldown=%u flags=%08x sample=%08x\n",
                actor[0x640],word(actor+0x2f4),word(actor+0x5f0),word(actor+0x16d0),word(actor+0x430));
            CHECK(word(actor+0x2f4)==0x00010100 && word(actor+0x5f0)==(i==0?30:0) &&
                word(actor+0x16d0)==(i==0?0x04009400u:0x04008400u) && word(actor+0x430)==0x41100000u);
        }
    }
    CHECK(!check_equipped_approach(owner,selector1_other[0].enemy202,&player.view,navigation,&opacity,elf,elf_size));
    const unsigned interrupted_attacks[]={0,0x4cc,0x4e0,0x474,0x4a4};
    for(unsigned i=0;i<sizeof(interrupted_attacks)/sizeof(*interrupted_attacks);i++)
        CHECK(!verify_released_formation_take(b,selector1_other[0].enemy202,&player,&tail,&lb,&ledger,elf,elf_size,navigation,&opacity,effect_bind,interrupted_attacks[i],0));
    CHECK(!verify_released_formation_take(b,selector1_other[0].enemy202,&player,&tail,&lb,&ledger,elf,elf_size,navigation,&opacity,effect_bind,0x4cc,1));
    gh_enemy_actor *turner=appearance2->enemy202;
    uint8_t *turning=appearance2->actor->view.bytes;
    uint8_t *raw_work=(uint8_t *)b->entry.work;
    const uint32_t old_tick=word(raw_work+0x210),old_rate=word(raw_work+0x55c);
    CHECK(turning[0x1650]==2 && word(turning+0x564)==0x200 &&
        turning[0x2f5]==0x71 && turning[0x2f6]==0);
    /* Exercise the selector reached by the separately verified 0x71 exit.
     * Use one nonperiodic Work tick and an initial yaw requiring a turn. */
    memcpy(raw_work+0x210,&(uint32_t){word(turning+0x17d0)^1u},4);
    memcpy(raw_work+0x55c,&(uint32_t){0x3f800000},4);
    memcpy(turning+0x2f4,&(uint32_t){0x00000300},4);
    float turn_origin[3],turn_target[3],bearing;
    memcpy(turn_origin,appearance2->actor->view.alias_f0,12);
    memcpy(turn_target,player.view.alias_f0,12);
    CHECK(!gh_player_target_angle_002da038(elf,elf_size,turn_origin,turn_target,0,3.1415927f,
        &bearing,&frontier));
    float initial_yaw=bearing-0.7f;
    CHECK(!gh_id_angle_reference_001f7d48(initial_yaw,&initial_yaw));
    memcpy(turning+0x104,&initial_yaw,4);
    unsigned turn_ticks=0;
    do{
        move=(gh_enemy202_move){0};
        CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
        CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
        gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,turner,&player.view,elf,elf_size);
        if(status)fprintf(stderr,"selector3 tick%u status%d pc=%08x stage=%u state=%08x\n",
            turn_ticks,status,move.frontier,move.substate67_stage,word(turning+0x2f4));
        CHECK(!status&&!move.frontier&&move.original_returned&&turning[0x2f5]==3);
        if(turn_ticks<2){
            const unsigned offset=turn_ticks?0xb0:0x98;
            CHECK(turning[0x2f6]==2+turn_ticks &&
                move.substate67_motion.motion_offset==word(turner->entry.resource.bytes+offset) &&
                turner->motion.motion.sequence_offset==word(turner->entry.resource.bytes+offset+4));
        }
        turn_ticks++;
    }while(turning[0x2f6]!=0 && turn_ticks<16);
    CHECK(turn_ticks>2 && turn_ticks<16 && turning[0x2f6]==0);
    /* Exercise the positive periodic route using the same native R100
     * collision table, with the player placed half a unit from the actor. */
    float old_player[3],old_previous[3];
    memcpy(old_player,player.view.alias_f0,12);
    memcpy(old_previous,player.view.bytes+0x630,12);
    memcpy(turn_origin,appearance2->actor->view.alias_f0,12);
    memcpy(turn_target,turn_origin,12);
    turn_target[0]+=0.5f;
    memcpy(player.view.alias_f0,turn_target,12);
    memcpy(player.view.bytes+0x630,turn_target,12);
    memcpy(raw_work+0x210,turning+0x17d0,4);
    const gh_game_mt saved_rng=init->random;
    gh_game_mt_seed_0030f2b0(&init->random,1);
    move=(gh_enemy202_move){0};
    CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
    CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
    const gh_actor_motion_status route=gh_enemy202_move_00208be0(&move,turner,
        &player.view,elf,elf_size);
    fprintf(stderr,"selector3 periodic status%d pc=%08x route=%u state=%08x flags=%08x\n",
        route,move.frontier,move.route.route_stage,word(turning+0x2f4),word(turning+0x16d0));
    CHECK(!route && !move.frontier && move.original_returned && move.route.route_stage==4 &&
        word(turning+0x2f4)==0x00006b00 && (word(turning+0x16d0)&0x8002u)==2u);
    CHECK(turning[0x530] && (word(turning+0x16d4)&0x08000000u) &&
        !memcmp(turning+0x16a0,turning+0x520,12));
    init->random=saved_rng;
    memcpy(player.view.alias_f0,old_player,12);
    memcpy(player.view.bytes+0x630,old_previous,12);
    memcpy(raw_work+0x210,&old_tick,4);
    memcpy(raw_work+0x55c,&old_rate,4);
    {
        gh_enemy_actor *entry=selector1_other[2].enemy202;
        uint8_t *actor=entry->entry.object.view.bytes;
        const uint32_t old_player_yaw=word(player.view.bytes+0x104);
        const uint32_t radius=word(actor+0x16c8);
        const uint8_t retreat=init->enemies[0x53b];
        const uint32_t shared_timer=word(init->enemies+0x510);
        uint8_t *score=b->entry.save.bytes+0x1c;
        uint16_t score_before;
        memcpy(&score_before,score,2);
        camera_target_fixture target_fixture={.enemies=owner,.player=&factory,.child=&child};
        const gh_player_target_bindings targets={.pools=b->entry.pools,.actors=b->actors,
            .player=&player.view,.resolve=resolve_camera_target,.context=&target_fixture,.elf=elf,.elf_bytes=elf_size};
        gh_title_player_view *peer=&selector1_other[1].actor->view;
        uint32_t peer_handle;
        CHECK(!gh_enemy_ems_handle_for_actor(owner,selector1_other[1].actor,&peer_handle)&&peer_handle);
        const uint32_t peer_state=word(peer->bytes+0x2f4);
        const uint8_t peer_hidden=peer->bytes[0x617];
        float peer_position[3];
        memcpy(peer_position,peer->alias_f0,12);
        const gh_game_mt rng=init->random;
        uint8_t actor_before[0x1944];
        memcpy(actor_before,actor,sizeof(actor_before));
        const gh_actor_motion motion_before=entry->motion.motion;
        CHECK(actor[0x640]==20&&word(actor+0x564)==0x200&&!word(actor+0x6ec));
        /* Retry, original 271D5C on the registered stamp20 recipient.
         * Exercise the real CORE01 transport with the observed HP delta. */
        if(!attack_effect){
            memcpy(actor+0x2f4,&(uint32_t){0x0701},4);
            memcpy(actor+0x548,&(uint32_t){(20u<<16)|74u},4);
            memcpy(actor+0x17ac,&(uint32_t){44},4);
            memcpy(actor+0x17b4,&(uint32_t){24},4);
            actor[0x3ad]|=1;
            CHECK(!arena_critical_voice(entry,disc,elf,elf_size));
            memcpy(actor,actor_before,sizeof(actor_before));
            for(unsigned i=1;i<=2;++i){
                gh_enemy_actor *receiver=selector1_other[i].enemy202;
                uint8_t *r=receiver->entry.object.view.bytes,copy[0x1944];
                CHECK(receiver->entry.object.view.size>=sizeof(copy)&&word(r+0x564)==(i==1?0x203u:0x200u));
                memcpy(copy,r,sizeof(copy));
                memcpy(r+0x2f4,&(uint32_t){0x0701},4);
                memcpy(r+0x548,&(uint32_t){74},4);
                memcpy(r+0x17ac,&(uint32_t){6},4);
                memcpy(r+0x17b4,&(uint32_t){24},4);
                memcpy(r+0x3ac,&(uint16_t){i==1?0x980:0x900},2);
                CHECK(!arena_critical_voice(receiver,disc,elf,elf_size));
                if(i==2){
                    const gh_enemy_request saved_request=receiver->entry.request;
                    receiver->entry.request.appearance=r[0x1650]=5;
                    receiver->entry.request.flags=0x04000000u;
                    memcpy(r+0x16c4,&(uint32_t){1},4);
                    memcpy(r+0x17ac,&(uint32_t){11},4);
                    CHECK(!arena_critical_voice(receiver,disc,elf,elf_size));
                    receiver->entry.request=saved_request;
                }
                memcpy(r,copy,sizeof(copy));
            }
        }
        float origin[3],target[3],enemy_yaw,player_yaw;
        memcpy(origin,entry->entry.object.view.alias_f0,12);
        memcpy(target,origin,12);
        target[2]+=4.645f;
        memcpy(player.view.alias_f0,target,12);
        memcpy(player.view.bytes+0x630,target,12);
        CHECK(!gh_player_target_angle_002da038(elf,elf_size,origin,target,0,3.1415927f,&enemy_yaw,&frontier));
        CHECK(!gh_player_target_angle_002da038(elf,elf_size,target,origin,0,3.1415927f,&player_yaw,&frontier));
        memcpy(player.view.bytes+0x104,&player_yaw,4);
        for(unsigned test=0;test<8;test++){
            memcpy(actor,actor_before,sizeof(actor_before));
            entry->motion.motion=motion_before;
            memcpy(actor+0x104,&enemy_yaw,4);
            /* Enter at phase zero so 211C08 itself issues the idle pair
             * before testing the phase-one chooser and peer query. */
            memset(actor+0x2f4,0,4);
            memcpy(actor+0x16d0,&(uint32_t){test>=3&&test<=5?0x04200402u:0x04000402u},4);
            memcpy(actor+0x16d4,&(uint32_t){0x08000000},4);
            memcpy(actor+0x16c0,&(uint32_t){0},4);
            memcpy(actor+0x16ec,&(uint32_t){0},4);
            if(test==1)memcpy(actor+0x16c8,&(float){1.0f},4);
            init->enemies[0x53b]=(uint8_t)(test==2);
            memcpy(raw_work+0x210,&(uint32_t){word(actor+0x17d0)^(test>=6?0u:1u)},4);
            if(test>=6){
                const float matrix[16]={1,0,0,0,0,1,0,0,0,0,1,0,origin[0],origin[1],origin[2],1};
                memcpy(actor+0x80,matrix,sizeof(matrix));
                memcpy(peer->alias_f0,peer_position,12);
                memcpy(peer->bytes+0x2f4,&peer_state,4);
                peer->bytes[0x617]=peer_hidden;
            }
            memcpy(score,&(uint16_t){test>=4&&test<=5?1000:score_before},2);
            if(test==4||test==5)memcpy(actor+0x17a0,&(uint32_t){peer_handle},4);
            if(test==5||test==7){
                const float close[3]={origin[0]-(test==7?.2f:0),origin[1],origin[2]+1};
                memcpy(peer->alias_f0,close,12);
                memset(peer->bytes+0x2f4,0,4);
                peer->bytes[0x617]=0;
            }
            move=(gh_enemy202_move){0};
            CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
            CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
            CHECK(!gh_enemy202_move_bind_player_aux_698(&move,NULL));
            CHECK(!gh_enemy202_move_bind_targets(&move,&targets));
            const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,entry,&player.view,elf,elf_size);
            fprintf(stderr,"actual stamp20 ordinary phase1 mode%u status%d pc%08x stage%u state%08x distance%08x rank%u heading%08x homeRadius%08x goto%08x/%u\n",
                test,status,move.frontier,move.substate67_stage,word(actor+0x2f4),word(actor+0x618),
                word(actor+0x16d8),word(actor+0x768),radius,word(actor+0x16c0),word(actor+0x16c4));
            CHECK(!status&&!move.frontier&&move.original_returned&&word(actor+0x618)>0x41800000&&
                word(actor+0x618)<0x41c80000);
            if(!test||test==3)CHECK(word(actor+0x2f4)==0x00010000&&word(actor+0x5f4)>=60&&word(actor+0x5f4)<=240);
            if(test==3)CHECK(word(actor+0x171c)==0x44160000&&word(actor+0x16d0)==0x04200402u);
            if(test>=4)fprintf(stderr,"stamp20 peer mode%u score%u peer%u state%08x lock%u shared%u delay%u\n",
                test,(uint16_t)word(score),word(actor+0x17a0),word(actor+0x2f4),
                word(actor+0x16dc),word(init->enemies+0x510),word(actor+0x16e0));
            if(test==4)CHECK(!word(actor+0x17a0)&&word(actor+0x2f4)==0x00000800&&(word(actor+0x16d4)&1u));
            /* 263C3C passes (0,30) to 26EE40 for a peer attack. The
             * (100,30) lock belongs to a later 267C4C near strike. */
            if(test==5)CHECK(word(actor+0x17a0)==peer_handle&&word(actor+0x2f4)==0x00004200&&
                !word(actor+0x16dc)&&word(init->enemies+0x510)>=15&&word(actor+0x16e0)==300);
            if(test>=6){
                fprintf(stderr,"periodic route mode%u flags%08x frame%u serial%u chosen%08x\n",
                    test,word(actor+0x16d4),word(raw_work+0x210),word(actor+0x17d0),word(actor+0x2f4));
                CHECK(((word(raw_work+0x210)^word(actor+0x17d0))&7u)==0);
                CHECK(word(actor+0x2f4)==(test==6?0x00010000u:0x01000900u));
            }
            if(test==2)CHECK(word(actor+0x2f4)==0x00006c00);
            if(test==1)CHECK(word(actor+0x2f4)==0x00001300&&word(actor+0x16c0)==0x43e10000&&
                word(actor+0x16c4)==6&&!(word(actor+0x16d0)&2u)&&!memcmp(actor+0x16b0,actor+0x1660,12));
        }
        memcpy(peer->alias_f0,peer_position,12);
        memcpy(peer->bytes+0x2f4,&peer_state,4);
        peer->bytes[0x617]=peer_hidden;
        gh_title_player_view *rank_peer[3];
        float rank_positions[3][3];
        uint8_t rank_hidden[3];
        unsigned rank_count=0;
        CHECK(!init->enemies[0x518]);
        for(unsigned i=0;i<64&&rank_count<3;i++){
            gh_game_title_player *candidate=init->enemy_actors[i];
            if(!candidate||candidate==&entry->entry.object||!candidate->view.alias_f0)continue;
            const unsigned kind=word(candidate->view.bytes+0x2fe)&0xffffu;
            if(kind<0x200||kind>=0x280)continue;
            rank_peer[rank_count]=&candidate->view;
            memcpy(rank_positions[rank_count],candidate->view.alias_f0,12);
            rank_hidden[rank_count++]=candidate->view.bytes[0x617];
        }
        CHECK(rank_count==3);
        memcpy(target,origin,12);
        target[2]+=6.787f;
        memcpy(player.view.alias_f0,target,12);
        memcpy(player.view.bytes+0x630,target,12);
        memcpy(score,&(uint16_t){0},2);
        for(unsigned selector=5;selector<=6;selector++)
        for(unsigned promoted=0;promoted<2;promoted++){
            memcpy(actor,actor_before,sizeof(actor_before));
            entry->motion.motion=motion_before;
            init->random=rng;
            for(unsigned i=0;i<rank_count;i++){
                const float closer[3]={target[0]+2.0f+i,target[1],target[2]};
                memcpy(rank_peer[i]->alias_f0,promoted?closer:rank_positions[i],12);
                rank_peer[i]->bytes[0x617]=promoted?0:rank_hidden[i];
            }
            init->enemies[0x53b]=0;
            memcpy(init->enemies+0x510,&shared_timer,4);
            memcpy(raw_work+0x210,&(uint32_t){word(actor+0x17d0)^1u},4);
            memcpy(actor+0x2f4,&(uint32_t){selector<<8},4);
            memcpy(actor+0x16d0,&(uint32_t){0x04000002},4);
            memcpy(actor+0x16d4,&(uint32_t){0x08000000},4);
            memcpy(actor+0x1760,&(uint32_t){0},4);
            memcpy(actor+0x104,&enemy_yaw,4);
            memcpy(actor+0x16a0,target,12);
            gh_game_mt expected=rng;
            uint32_t draw;
            CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
            move=(gh_enemy202_move){0};
            CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
            CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
            CHECK(!gh_enemy202_move_bind_player_aux_698(&move,NULL));
            CHECK(!gh_enemy202_move_bind_targets(&move,&targets));
            const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,entry,&player.view,elf,elf_size);
            fprintf(stderr,"stamp20 selector%u promoted%u status%d pc%08x state%08x distance%08x rank%u\n",
                selector,promoted,status,move.frontier,word(actor+0x2f4),word(actor+0x618),word(actor+0x16d8));
            CHECK(!status&&!move.frontier&&move.original_returned);
            CHECK(word(actor+0x618)>0x42340000&&word(actor+0x618)<0x42440000&&
                (selector==5||word(actor+0x5f0)==89)&&word(actor+0x5f4)==120+draw%60u&&
                move.substate67_motion.motion_offset==word(entry->entry.resource.bytes+(selector==5?0xb0:0xc0))&&
                !memcmp(&expected,&init->random,sizeof(expected)));
            CHECK(promoted?word(actor+0x16d8)>=3&&!actor[0x2f6]&&actor[0x2f5]!=selector:
                word(actor+0x16d8)<3&&word(actor+0x2f4)==(0x00010000u|selector<<8));
        }
        for(unsigned i=0;i<rank_count;i++){
            memcpy(rank_peer[i]->alias_f0,rank_positions[i],12);
            rank_peer[i]->bytes[0x617]=rank_hidden[i];
        }
        puts("PASS actual stamp20 selectors 5/6 in the original distance band, both original rank outcomes");
        {
            uint8_t before[0x1978];
            memcpy(before,actor,sizeof(before));
            const gh_actor_motion saved_motion=entry->motion.motion;
            const gh_game_mt saved_rng=init->random;
            memcpy(actor+0x2f4,&(uint32_t){0x00000700u},4);
            memcpy(actor+0x3ac,&(uint16_t){0},2);
            memcpy(actor+0x618,&(uint32_t){0x40dfeaa8u},4);
            memcpy(actor+0x16d8,&(uint32_t){100},4);
            for(unsigned phase=0;phase<2;phase++){
                move=(gh_enemy202_move){0};
                CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
                CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
                CHECK(!gh_enemy202_move_bind_player_aux_698(&move,NULL));
                CHECK(!gh_enemy202_move_bind_targets(&move,&targets));
                move.stage=10;
                const gh_actor_motion_status current=gh_enemy202_move_00208be0(&move,entry,&player.view,elf,elf_size);
                if(current)fprintf(stderr,"stamp20 selector07 phase%u status%d pc%08x stage%u\n",
                    phase,current,move.frontier,move.substate67_stage);
                CHECK(!current&&move.original_returned&&move.pending_ai_pc==0x213ea8);
                CHECK(actor[0x2f6]==1);
                if(!phase)CHECK(move.substate67_motion.motion_offset==word(entry->entry.resource.bytes+0xb8)&&
                    move.substate67_motion.candidate_offset==word(entry->entry.resource.bytes+0xbc)&&
                    move.substate67_motion.blend_frames==10&&move.substate67_motion.release_previous);
            }
            memcpy(actor,before,sizeof(before));
            entry->motion.motion=saved_motion;
            init->random=saved_rng;
            puts("PASS actual EM00 stamp20 selector07 rowB8/BC and two original Move returns");
        }

        for(unsigned selector=0;selector<7;selector++){
            uint32_t draw=0;
            gh_game_mt initial;
            gh_game_mt expected;
            for(uint32_t seed=0;;seed++){
                CHECK(seed<256);
                gh_game_mt_seed_0030f2b0(&initial,seed);
                expected=initial;
                CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
                if(draw%6u==selector%6u)break;
            }
            memcpy(actor,actor_before,sizeof(actor_before));
            entry->motion.motion=motion_before;
            init->random=initial;
            memcpy(actor+0x2f4,&(uint32_t){0x00006c00u|(selector==6?0x01000000u:0)},4);
            memcpy(actor+0x3ac,&(uint16_t){0x50},2);
            move=(gh_enemy202_move){0};
            CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
            CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
            CHECK(!gh_enemy202_move_bind_player_aux_698(&move,NULL));
            CHECK(!gh_enemy202_move_bind_targets(&move,&targets));
            move.stage=10;
            if(!selector){
                const size_t extent=entry->entry.resource.file_extent;
                entry->entry.resource.file_extent=0x3f3;
                CHECK(gh_enemy202_move_00208be0(&move,entry,&player.view,elf,elf_size)==GH_ACTOR_MOTION_BOUNDS);
                CHECK(move.frontier==0x23c6a4 && move.substate67_stage==101 &&
                    !move.substate67_motion.active && !memcmp(&init->random,&initial,sizeof(initial)));
                entry->entry.resource.file_extent=extent;
            }
            const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,entry,&player.view,elf,elf_size);
            fprintf(stderr,"stamp20 selector6C draw%u status%d pc%08x phase%u row%03x\n",
                selector,status,move.frontier,actor[0x2f6],move.reaction_resource_offset);
            CHECK(!status&&move.original_returned&&move.pending_ai_pc==0x23c620&&actor[0x2f6]==1);
            const uint32_t row=selector==6?0x3e4:0x3c4+8*selector;
            if(selector < 6)CHECK(move.substate67_motion.release_previous);
            CHECK(move.reaction_resource_offset==row&&move.substate67_motion.motion_offset==word(entry->entry.resource.bytes+row)&&
                !memcmp(&init->random,&expected,sizeof(expected))&&(word(actor+0x16d0)&0x400u));
        }
        memcpy(actor,actor_before,sizeof(actor_before));
        entry->motion.motion=motion_before;
        init->random=rng;
        puts("PASS actual EM00 stamp20 selector6C unsigned six-way clip and detail override");
        if(!attack_effect){
            const gh_test_placement prior=gh_test_placement_save(&entry->entry);
            entry->entry.b.work->room=0x101;entry->entry.request.entry_number=12;
            memcpy(actor+0x640,&(uint16_t){12},2);entry->entry.request.appearance=actor[0x1650]=4;
            /* This synthetic placement used to overwrite only the active
             * request. Prove that a stale spawn is refused before installing
             * a consistent pair of requests for the recovery samples. */
            const uint8_t *r = entry->entry.resource.bytes;
            memcpy(actor + 0x2f4, &(uint32_t){0x1500}, 4);
            CHECK(!gh_actor_motion_parameters_supported(&entry->motion.motion.b, word(r + 0x18c),
                                                        word(r + 0x190), 0, 10, 0));
            memcpy(actor + 0x2f4, actor_before + 0x2f4, 4);
            CHECK(gh_test_placement_bind(&entry->entry));
            CHECK(!check_heat_wave_receiver(b,&entry->entry,&entry->hitareas,entry,&player,&tail,&lb,&ledger));
            gh_test_placement_restore(&entry->entry,&prior);
            memcpy(actor,actor_before,sizeof(actor_before));
            CHECK(!check_registered_em00_counter(NULL,disc,room_bundle,effect_bind,entry,NULL,&player,tail.give_objects,&ledger,&lb,elf,elf_size,&opacity,navigation));
        }

        if(!attack_effect){
            gh_collision_pair_shape colliders[4];
            uint8_t give_before[4][0x60],shape_before[4][GH_COLLISION_RECORD_BYTES];
            for(unsigned i=0;i<4;i++){
                const uint8_t *node;
                gh_hitarea_object *give=&entry->hitareas.units[i+1];
                CHECK(!gh_hitarea_node_at(give,0,&node,&colliders[i]));
                memcpy(give_before[i],give->bytes,0x60);
                memcpy(shape_before[i],colliders[i].record,GH_COLLISION_RECORD_BYTES);
            }
            CHECK(word(entry->entry.resource.bytes+0x144)&&word(entry->entry.resource.bytes+0x19c));
            memcpy(score,&(uint16_t){0},2);
            for(unsigned i=0;i<3;i++){
                memcpy(actor,actor_before,sizeof(actor_before));
                entry->motion.motion=motion_before;
                memcpy(actor+0x2f4,&(uint32_t){0x00011500},4);
                memcpy(actor+0x3ac,&(uint16_t){i==2?2:1},2);
                memcpy(actor+0x5f4,&(uint32_t){i?1:0},4);
                memcpy(actor+0x5fc,&(uint32_t){i==2?1:0},4);
                memcpy(actor+0x16d4,&(uint32_t){0x400},4);
                memcpy(actor+0x16ec,&(uint32_t){0},4);
                memcpy(actor+0x76c,&(float){1},4);
                for(unsigned offset=0x1870;offset<=0x1884;offset+=0x14){
                    const uint32_t row[]={1,20,0x37,UINT32_MAX,0};
                    memcpy(actor+offset,row,sizeof(row));
                }
                /* Start at the genuine post-sample continuation. The
                 * live clip's prior effect submission is checked separately. */
                move=(gh_enemy202_move){0};
                CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
                CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
                CHECK(!gh_enemy202_move_bind_player_aux_698(&move,NULL));
                CHECK(!gh_enemy202_move_bind_targets(&move,&targets));
                move.stage=10;move.pending_ai_pc=0x21a538;move.substate67_stage=166;
                const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,entry,&player.view,elf,elf_size);
                uint8_t *box=colliders[3].record;
                uint8_t *give=entry->hitareas.units[4].bytes;
                fprintf(stderr,"EM00 attack continuation %u status %u pc %08x shape %u power %u kind %u box %08x/%08x/%08x\n",
                    i,status,move.frontier,word(actor+0x1870),word(give+0x4c),give[0x46],
                    word(box+0x1f0),word(box+0x1f4),word(box+0x1f8));
                CHECK(!status&&!move.frontier&&move.original_returned);
                CHECK((word(box)&2u)&&word(box+0x1f8)==0x3f800000);
                CHECK(give[0x46]==(i==1?0x3d:0x37)&&word(give+0x4c)==(i==1?15u:20u));
                if(!i){
                    CHECK(!word(box+0x130)&&word(box+0x134)==0x3fa66666&&!word(box+0x138));
                    CHECK(word(box+0x1f0)==0x3f800000&&word(box+0x1f4)==0x3f000000);
                    CHECK(!word(give+0x10)&&!word(give+0x14)&&!word(give+0x18));
                }else{
                    CHECK(word(actor+0x1870)==0&&word(actor+0x1884)==0);
                    CHECK(word(box+0x1f0)==0x3f333333&&word(box+0x1f4)==0x3f800000);
                    CHECK(word(actor+0x5f4)==1);
                }
                if(i==2)CHECK(!(word(actor+0x16d4)&0x400));
            }
            for(unsigned i=0;i<4;i++){
                float offset[3],size[3];
                memcpy(offset,shape_before[i]+0x130,12);
                CHECK(!gh_collision_pair_shape_offset_002bb258(&colliders[i],offset,&frontier));
                if(i==3){
                    memcpy(size,shape_before[i]+0x1f0,12);
                    CHECK(!gh_collision_pair_box_size_002baaa8(&colliders[i],size,&frontier));
                }
                memcpy(colliders[i].record,shape_before[i],GH_COLLISION_RECORD_BYTES);
                memcpy(entry->hitareas.units[i+1].bytes,give_before[i],0x60);
            }
            puts("PASS actual EM00 Give4 shape1 dimensions/zero vector and original timed row19C both power/kind branches");
        }

        memcpy(actor,actor_before,sizeof(actor_before));
        entry->motion.motion=motion_before;
        init->enemies[0x53b]=retreat;
        memcpy(init->enemies+0x510,&shared_timer,4);
        memcpy(score,&score_before,2);
        memcpy(peer->alias_f0,peer_position,12);
        memcpy(peer->bytes+0x2f4,&peer_state,4);
        peer->bytes[0x617]=peer_hidden;
        init->random=rng;
        memcpy(player.view.alias_f0,old_player,12);
        memcpy(player.view.bytes+0x630,old_previous,12);
        memcpy(player.view.bytes+0x104,&old_player_yaw,4);
        memcpy(raw_work+0x210,&old_tick,4);
    }
    {
        gh_enemy_actor *near=selector1_other[1].enemy202;
        uint8_t *actor=near->entry.object.view.bytes;
        const uint32_t old_player_yaw=word(player.view.bytes+0x104);
        float actor_xyz[3],target_xyz[3],enemy_yaw,player_yaw;
        memcpy(actor_xyz,near->entry.object.view.alias_f0,12);
        memcpy(target_xyz,actor_xyz,12);
        target_xyz[2]+=1.005f;
        memcpy(player.view.alias_f0,target_xyz,12);
        memcpy(player.view.bytes+0x630,target_xyz,12);
        CHECK(!gh_player_target_angle_002da038(elf,elf_size,actor_xyz,target_xyz,0,3.1415927f,&enemy_yaw,&frontier));
        CHECK(!gh_player_target_angle_002da038(elf,elf_size,target_xyz,actor_xyz,0,3.1415927f,&player_yaw,&frontier));
        memcpy(actor+0x104,&enemy_yaw,4);
        memcpy(player.view.bytes+0x104,&player_yaw,4);
        memcpy(actor+0x2f4,&(uint32_t){0},4);
        memcpy(raw_work+0x210,&(uint32_t){word(actor+0x17d0)^1u},4);
        CHECK(actor[0x640]==19 && word(actor+0x564)==0x203);
        move=(gh_enemy202_move){0};
        CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
        CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
        CHECK(!gh_enemy202_move_bind_player_aux_698(&move,NULL));
        gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,near,&player.view,elf,elf_size);
        fprintf(stderr,"stamp19 near status%d pc%08x stage%u state%08x dist=%08x route=%08x behavior=%08x rank=%u heading=%08x\n",
            status,move.frontier,move.substate67_stage,word(actor+0x2f4),word(actor+0x618),
            word(actor+0x16d4),word(actor+0x16d0),word(actor+0x16d8),word(actor+0x768));
        CHECK(!status&&!move.frontier&&move.original_returned &&
            word(actor+0x2f4)==0x00010000 && word(actor+0x16d0)==0x04000402 &&
            word(actor+0x5f4)>=60 && word(actor+0x5f4)<=240 && (word(actor+0x5f4)-60)%20==0);
        CHECK(!gh_id_angle_reference_001f7d48(player_yaw+3.1415927f,&player_yaw));
        memcpy(player.view.bytes+0x104,&player_yaw,4);
        memcpy(actor+0x16d4,&(uint32_t){0x08000000},4);
        move=(gh_enemy202_move){0};
        CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
        CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
        CHECK(!gh_enemy202_move_bind_player_aux_698(&move,NULL));
        status=gh_enemy202_move_00208be0(&move,near,&player.view,elf,elf_size);
        fprintf(stderr,"stamp19 near route status%d pc%08x stage%u state%08x route%08x heading%08x\n",
            status,move.frontier,move.substate67_stage,word(actor+0x2f4),word(actor+0x16d4),word(actor+0x768));
        CHECK(!status&&!move.frontier&&move.original_returned &&
            word(actor+0x2f4)==0x00000900 && (word(actor+0x16d4)&0x08000000u));
        camera_target_fixture target_fixture={.enemies=owner,.player=&factory,.child=&child};
        const gh_player_target_bindings targets={.pools=b->entry.pools,.actors=b->actors,
            .player=&player.view,.resolve=resolve_camera_target,.context=&target_fixture,.elf=elf,.elf_bytes=elf_size};
        CHECK(weapon_live->actor&&weapon_live->weapon);
        const gh_title_player_view *weapon=&weapon_live->actor->view;
        CHECK((word(weapon->bytes+0x2fc)>>16)==0x363 && !weapon->bytes[0x664]);
        uint8_t old_weapon_position[12];
        memcpy(old_weapon_position,weapon->alias_f0,12);
        const uint32_t old_weapon_flags=word(weapon->bytes+0x250);
        const uint32_t old_weapon_timer=word(weapon->bytes+0x66c);
        float weapon_xyz[3]={actor_xyz[0],actor_xyz[1],actor_xyz[2]-3};
        memcpy(weapon->alias_f0,weapon_xyz,12);
        memcpy(weapon->bytes+0x250,&(uint32_t){old_weapon_flags&~0x80008000u},4);
        memcpy(weapon->bytes+0x66c,&(uint32_t){0},4);
        weapon->bytes[0x664]=1; /* Original 1D07E0 available floor-weapon input. */

        memcpy(actor+0x2f4,&(uint32_t){0x00010000},4);
        memcpy(raw_work+0x210,actor+0x17d0,4);
        move=(gh_enemy202_move){0};
        CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
        CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
        CHECK(!gh_enemy202_move_bind_player_aux_698(&move,NULL));
        CHECK(!gh_enemy202_move_bind_targets(&move,&targets));
        status=gh_enemy202_move_00208be0(&move,near,&player.view,elf,elf_size);
        fprintf(stderr,"stamp19 periodic weapon status%d pc%08x stage%u state%08x available=%u timer=%08x goto=%08x/%u\n",
            status,move.frontier,move.substate67_stage,word(actor+0x2f4),weapon->bytes[0x664],
            word(weapon->bytes+0x66c),word(actor+0x16c0),word(actor+0x16c4));
        CHECK(!status&&!move.frontier&&move.original_returned && word(actor+0x2f4)==0x00001300);
        CHECK(word(weapon->bytes+0x66c)==0x43e10000 && word(actor+0x16c0)==0x43960000 &&
            word(actor+0x16c4)==8 && !memcmp(actor+0x16b0,weapon_xyz,12));
        memcpy(weapon->alias_f0,old_weapon_position,12);
        memcpy(weapon->bytes+0x250,&old_weapon_flags,4);
        memcpy(weapon->bytes+0x66c,&old_weapon_timer,4);
        weapon->bytes[0x664]=0;
        memcpy(actor+0x16c0,&(uint32_t){0},4);
        memcpy(actor+0x16c4,&(uint32_t){0},4);

        float current_actor[3];
        memcpy(current_actor,near->entry.object.view.alias_f0,12);
        memcpy(target_xyz,current_actor,12);
        target_xyz[2]+=1.005f;
        memcpy(player.view.alias_f0,target_xyz,12);
        memcpy(player.view.bytes+0x630,target_xyz,12);
        CHECK(!gh_player_target_angle_002da038(elf,elf_size,current_actor,target_xyz,0,3.1415927f,&enemy_yaw,&frontier));
        CHECK(!gh_player_target_angle_002da038(elf,elf_size,target_xyz,current_actor,0,3.1415927f,&player_yaw,&frontier));
        memcpy(actor+0x104,&enemy_yaw,4);
        memcpy(player.view.bytes+0x104,&player_yaw,4);
        memcpy(actor+0x2f4,&(uint32_t){0x00010000},4);
        memcpy(actor+0x16d4,&(uint32_t){0x08000000},4);
        memcpy(init->enemies+0x510,&(uint32_t){0},4);
        memcpy(init->enemies+0x514,&(uint32_t){0},4);
        gh_game_mt_seed_0030f2b0(&init->random,attack_effect?1:4);
        move=(gh_enemy202_move){0};
        CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
        CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
        CHECK(!gh_enemy202_move_bind_player_aux_698(&move,NULL));
        CHECK(!gh_enemy202_move_bind_targets(&move,&targets));
        status=gh_enemy202_move_00208be0(&move,near,&player.view,elf,elf_size);
        fprintf(stderr,"stamp19 periodic attack status%d pc%08x stage%u state%08x distance=%08x flags=%08x phase=%u class=%u rng=%u timer=%u/%u\n",
            status,move.frontier,move.substate67_stage,word(actor+0x2f4),word(actor+0x618),
            word(actor+0x16d0),actor[0x2f6],word(actor+0x474),init->random.index,
            word(actor+0x16dc),word(init->enemies+0x510));
        CHECK(!status&&!move.frontier&&move.original_returned);
        CHECK(word(actor+0x2f4)==0x00001500 && (word(actor+0x16d0)&0x200000u) &&
            word(actor+0x16dc)==50 && word(init->enemies+0x510)==15 &&
            word(actor+0x171c)==0x44160000u);

        {
            uint8_t before[0x1978];
            memcpy(before,actor,sizeof(before));
            const gh_actor_motion saved_motion=near->motion.motion;
            const gh_game_mt saved_rng=init->random;
            gh_game_mt expected=saved_rng;
            uint32_t draw;
            CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
            memcpy(actor+0x2f4,&(uint32_t){0x00000600u},4);
            memcpy(actor+0x3ac,&(uint16_t){0},2);
            memcpy(actor+0x618,&(uint32_t){0x40dfeaa8u},4);
            memcpy(actor+0x16d8,&(uint32_t){0},4);
            memcpy(actor+0x16a0,target_xyz,12);
            move=(gh_enemy202_move){0};
            CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
            CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
            CHECK(!gh_enemy202_move_bind_player_aux_698(&move,NULL));
            CHECK(!gh_enemy202_move_bind_targets(&move,&targets));
            move.stage=10;
            const gh_actor_motion_status current=gh_enemy202_move_00208be0(&move,near,&player.view,elf,elf_size);
            fprintf(stderr,"stamp19 selector06 status%d pc%08x phase%u motion%zx candidate%zx\n",
                current,move.frontier,actor[0x2f6],move.substate67_motion.motion_offset,
                move.substate67_motion.candidate_offset);
            CHECK(!current&&move.original_returned&&move.pending_ai_pc==0x213710);
            CHECK(move.substate67_motion.motion_offset==word(near->entry.resource.bytes+0x660)&&
                move.substate67_motion.candidate_offset==word(near->entry.resource.bytes+0x664)&&
                !memcmp(&init->random,&expected,sizeof(expected)));
            CHECK(actor[0x2f6]==1&&word(actor+0x5f0)==89&&word(actor+0x5f4)==120+draw%60u);
            memcpy(actor,before,sizeof(before));
            near->motion.motion=saved_motion;
            init->random=saved_rng;
            puts("PASS actual EM02 stamp19 selector06 row660/664 and original Move return");
        }
        {
            uint8_t before[0x1978];
            memcpy(before,actor,sizeof(before));
            const gh_actor_motion saved_motion=near->motion.motion;
            const gh_game_mt saved_rng=init->random;
            memcpy(actor+0x2f4,&(uint32_t){0x00000700u},4);
            memcpy(actor+0x3ac,&(uint16_t){0},2);
            memcpy(actor+0x618,&(uint32_t){0x40dfeaa8u},4);
            memcpy(actor+0x16d8,&(uint32_t){100},4);
            for(unsigned phase=0;phase<2;phase++){
                move=(gh_enemy202_move){0};
                CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
                CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
                CHECK(!gh_enemy202_move_bind_player_aux_698(&move,NULL));
                CHECK(!gh_enemy202_move_bind_targets(&move,&targets));
                move.stage=10;
                const gh_actor_motion_status current=gh_enemy202_move_00208be0(&move,near,&player.view,elf,elf_size);
                if(current)fprintf(stderr,"stamp19 selector07 phase%u status%d pc%08x stage%u\n",
                    phase,current,move.frontier,move.substate67_stage);
                CHECK(!current&&move.original_returned&&move.pending_ai_pc==0x213ea8);
                CHECK(actor[0x2f6]==1);
                if(!phase)CHECK(move.substate67_motion.motion_offset==word(near->entry.resource.bytes+0x658)&&
                    move.substate67_motion.candidate_offset==word(near->entry.resource.bytes+0x65c)&&
                    move.substate67_motion.blend_frames==10&&move.substate67_motion.release_previous);
            }
            memcpy(actor,before,sizeof(before));
            near->motion.motion=saved_motion;
            init->random=saved_rng;
            puts("PASS actual EM02 stamp19 selector07 row658/65C and two original Move returns");
        }
        /* Original 43AEE0 dependency table routes 0203 through the same 23C6A4
         * unsigned-six-way branch. Exercise actual EM02 assets for stamp19. */
        {
            uint8_t before[0x1978];
            memcpy(before,actor,sizeof(before));
            const gh_actor_motion saved_motion=near->motion.motion;
            const gh_game_mt saved_rng=init->random;
            for(unsigned selector=0;selector<7;selector++){
                gh_game_mt expected;
                for(uint32_t seed=0;;seed++){
                    CHECK(seed<256);
                    gh_game_mt_seed_0030f2b0(&init->random,seed);
                    expected=init->random;
                    uint32_t draw;
                    CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
                    if(draw%6u==selector%6u)break;
                }
                memcpy(actor,before,sizeof(before));
                near->motion.motion=saved_motion;
                memcpy(actor+0x2f4,&(uint32_t){0x00006c00u|(selector==6?0x01000000u:0)},4);
                memcpy(actor+0x3ac,&(uint16_t){0x50},2);
                move=(gh_enemy202_move){0};
                CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
                CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
                CHECK(!gh_enemy202_move_bind_player_aux_698(&move,NULL));
                CHECK(!gh_enemy202_move_bind_targets(&move,&targets));
                move.stage=10;
                const gh_actor_motion_status current=gh_enemy202_move_00208be0(&move,near,&player.view,elf,elf_size);
                const uint32_t row=selector==6?0x3e4:0x3c4+8*selector;
                fprintf(stderr,"stamp19 selector6C %u status%d pc%08x row%03x\n",
                    selector,current,move.frontier,move.reaction_resource_offset);
                CHECK(!current&&move.original_returned&&move.pending_ai_pc==0x23c620&&actor[0x2f6]==1);
                CHECK(move.reaction_resource_offset==row&&
                    move.substate67_motion.motion_offset==word(near->entry.resource.bytes+row)&&
                    move.substate67_motion.candidate_offset==word(near->entry.resource.bytes+row+4)&&
                    !memcmp(&init->random,&expected,sizeof(expected)));
            }
            memcpy(actor,before,sizeof(before));
            near->motion.motion=saved_motion;
            init->random=saved_rng;
            puts("PASS actual EM02 stamp19 selector6C all six clips and detail override");
        }
        near->motion.motion.b.sound=record_stamp19_attack_sound;
        near->motion.motion.b.sound_context=near;
        uint32_t first_attack_row=0;
        unsigned attack_frames=0, active_frames=0;
        for(;attack_frames<(attack_effect?240u:100u)&&actor[0x2f5]==0x15;attack_frames++){
            memcpy(raw_work+0x210,&(uint32_t){word(actor+0x17d0)^1u},4);
            move=(gh_enemy202_move){0};
            CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
            CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
            CHECK(!gh_enemy202_move_bind_player_aux_698(&move,NULL));
            CHECK(!gh_enemy202_move_bind_targets(&move,&targets));
            CHECK(!gh_enemy202_move_bind_impact(&move,effect_bind));
            status=gh_enemy202_move_00208be0(&move,near,&player.view,elf,elf_size);
            if(!attack_frames)first_attack_row=move.reaction_resource_offset;
            if(attack_effect&&attack_frames==1)
                CHECK(!verify_stamp19_attack_effect(&move,effect_bind,near,&player.view,init,
                    b->actors,elf,elf_size));
            if(near->hitareas.units[4].bytes[0x46]) {
                CHECK(near->hitareas.units[4].bytes[0x46]==(attack_effect?0x3e:0x37) && word(near->hitareas.units[4].bytes+0x4c)==(attack_effect?60u:20u));
                active_frames++;
            }
            fprintf(stderr,"stamp19 attack15 frame%u status%d pc%08x stage%u row%04x motion%08zx seq%08zx state%08x flags%04x sample%08x Give4 %02x/%u\n",
                attack_frames,status,move.frontier,move.substate67_stage,move.reaction_resource_offset,
                move.substate67_motion.motion_offset,near->motion.motion.sequence_offset,
                word(actor+0x2f4),word(actor+0x3ac)&0xffff,word(actor+0x430),
                near->hitareas.units[4].bytes[0x46],word(near->hitareas.units[4].bytes+0x4c));
            CHECK(!status&&!move.frontier&&move.original_returned);
        }
        fprintf(stderr,"stamp19 attack15 terminal row %04x frames %u active %u state %08x\n",
            first_attack_row,attack_frames,active_frames,word(actor+0x2f4));
        if(attack_effect){
            CHECK(attack_frames>1&&attack_frames<240&&active_frames&&first_attack_row==0x6b0&&!word(actor+0x2f4));
            puts("PASS actual stamp19 selector15 58:2D part15 four emitter publication");
            /* Original235670 releases that preceding SEQ before opening4B. */
            const gh_motion_effect_consumer old_effect=near->motion.motion.b.effect;
            void *old_effect_context=near->motion.motion.b.context;
            near->motion.motion.b.effect=release_stamp19_effect;
            near->motion.motion.b.context=(void *)effect_bind;
            memcpy(actor+0x2f4,&(uint32_t){0x00004b00},4);
            for(unsigned frame=0;frame<3;++frame){
                move=(gh_enemy202_move){0};
                CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
                CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
                CHECK(!gh_enemy202_move_bind_player_aux_698(&move,NULL));
                CHECK(!gh_enemy202_move_bind_targets(&move,&targets));
                CHECK(!gh_enemy202_move_bind_impact(&move,effect_bind));
                status=gh_enemy202_move_00208be0(&move,near,&player.view,elf,elf_size);
                if(status)fprintf(stderr,"stamp19 selector4B frame%u status%d pc%08x stage%u\n",
                    frame,status,move.frontier,move.substate67_stage);
                CHECK(!status&&move.original_returned&&word(actor+0x2f4)==0x00014b00&&
                    (word(actor+0x16d4)&0x400)&&word(actor+0x5f0)==14-frame);
                if(!frame)CHECK(move.substate67_motion.motion_offset==word(near->entry.resource.bytes+0x7cc)&&
                    near->motion.motion.sequence_offset==word(near->entry.resource.bytes+0x7d0));
            }
            near->motion.motion.b.effect=old_effect;
            near->motion.motion.b.context=old_effect_context;
            puts("PASS actual stamp19 selector4B motion, tracking, and three Move returns");
        }else CHECK(attack_frames==64 && active_frames==2 && first_attack_row==0x6a4 && word(actor+0x2f4)==0);
        if(!attack_effect){
            /* Only the HP and position are controlled. The original player box,
             * native collision ledger and original Take select the death mode. */
            const gh_hitarea_object *death_body=&near->hitareas.units[0];
            gh_collision_pair_shape death_sphere;
            CHECK(!gh_hitarea_node_at(death_body,0,&record,&death_sphere));
            CHECK(!gh_collision_pair_shape_position(&death_sphere,&center));
            memcpy(location,center,12);
            location[1]-=1.15f;location[0]-=matrix[8]*.7f;location[2]-=matrix[10]*.7f;
            memcpy(p+0xb0,location,12);
            memcpy(player.view.alias_f0,location,12);memcpy(player.view.bytes+0x630,location,12);
            memcpy(p+0x100,euler,12);
            p[0x3ac]=2;
            memcpy(actor+0x54a,&(uint16_t){1},2);
            memcpy(actor+0x54c,&(uint32_t){0},4);
            CHECK(!gh_player_attack_hitarea_0010a438(&player.view,tail.give_objects,&frontier));
            CHECK(!gh_collision_pairs_step_002b9d58(pairs,GH_STATIC_BINARY32_REFERENCE,&frontier));
            CHECK(!gh_hitarea_frame_resume_bound_001fdfd8(init,work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&frontier));
            CHECK(!gh_hitarea_object_last_hit_actor(death_body,&source)&&source==&player.view&&
                death_body->bytes[0x46]==7&&word(death_body->bytes+0x4c)==3);
            CHECK(!check_registered_timer_material(near,elf,elf_size));
            CHECK(!check_registered_default_standing(near,&player,elf,elf_size,navigation,&opacity));
            CHECK(!check_registered_em03_square(near,&player,elf,elf_size,navigation,&opacity));
            CHECK(!check_opening_square_counter(near,&player,tail.give_objects,&ledger,&lb,elf,elf_size));
            CHECK(!check_om307_counter_contact(disc,room_bundle,room,b,near,&player,tail.give_objects,&ledger,&lb,elf,elf_size,first->enemy202));
            gh_enemy202_hit_call lethal={0};
            status=gh_enemy202_hit_0020a178(&lethal,near,&player.view,1,&frontier);
            fprintf(stderr,"stamp19 lethal Take status%d pc%08x flags%04x behavior%08x statusflags%08x state%08x HP%u\n",
                status,frontier,word(actor+0x3ac)&0xffff,word(actor+0x16d0),word(actor+0x16d4),
                word(actor+0x2f4),word(actor+0x548)>>16);
            CHECK(!status&&lethal.reacted&&!frontier&&word(actor+0x2f4)==2&&!(word(actor+0x548)>>16));
            CHECK(!gh_hitarea_object_set_active_001fd668(&tail.give_objects[4],0,&frontier));
            CHECK(!gh_hitarea_frame_resume_bound_001fdfd8(init,work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&frontier));
            unsigned death_frames=0;
            uint32_t death_row=0;
            for(;death_frames<200&&actor[0x2f5]==0;death_frames++){
                move=(gh_enemy202_move){0};
                CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
                CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
                CHECK(!gh_enemy202_move_bind_player_aux_698(&move,NULL));
                CHECK(!gh_enemy202_move_bind_targets(&move,&targets));
                CHECK(!gh_enemy202_move_bind_impact(&move,effect_bind));
                status=gh_enemy202_move_00208be0(&move,near,&player.view,elf,elf_size);
                if(!death_frames)death_row=move.reaction_resource_offset;
                if(status)fprintf(stderr,"stamp19 death frame%u status%d pc%08x phase%u row%04x flags%08x\n",
                    death_frames,status,move.frontier,move.death_phase,death_row,word(actor+0x16d0));
                CHECK(!status&&!move.frontier&&move.original_returned);
            }
            fprintf(stderr,"stamp19 death terminal after %u complete frames state%08x\n",death_frames,word(actor+0x2f4));
            CHECK(death_frames==39&&word(actor+0x2f4)==0x0202);
            unsigned emitters=0;
            for(unsigned slot=0;slot<256;++slot){
                gh_effect_emitter_view emitter;
                if(gh_effect_create_emitter_at(effect_bind->storage.effects,slot,&emitter)||
                   emitter.actor!=&near->entry.object.view)continue;
                CHECK(emitter.initialized&&emitter.selector==emitter.actor&&
                    emitter.model==selector1_other[1].model&&emitter.part==emitter.model->parts&&
                    emitter.payload[0x18c]==0x58&&emitter.payload[0x18e]==2&&emitter.payload[0x1ec]==0&&
                    word(emitter.payload+0x1e0)==0x3f800000);
                ++emitters;
            }
            CHECK(emitters==1);
            move=(gh_enemy202_move){0};
            CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
            CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
            CHECK(!gh_enemy202_move_bind_player_aux_698(&move,NULL));
            CHECK(!gh_enemy202_move_bind_targets(&move,&targets));
            gh_audio_registry *death_registry;
            gh_se_voice_engine *death_voices;
            gh_se_mix death_mix;
            unsigned transport_identity=0;
            CHECK(!gh_audio_registry_create(&death_registry)&&
                !gh_se_mix_boot_defaults_002c9e78(&death_mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
                !gh_se_voice_create(death_registry,(gh_audio_output *)&transport_identity,&death_mix,&death_voices));
            stamp19_release_fixture removal={.owner=owner,.voices=death_voices,.reject_once=1};
            uint8_t *save_row=room->active+12+14*24;
            CHECK(save_row[0x13]==19&&!save_row[0x14]);
            uint32_t retiring_handle=0;
            CHECK(!gh_enemy_ems_handle_for_actor(owner,&near->entry.object,&retiring_handle)&&retiring_handle);
            const uint32_t prior_count=word(init->enemies+0x508);
            CHECK(!check_registered_parent_drop_retry(near,&player.view,elf,elf_size,room));
            const unsigned prior_pity=word(init->enemies+0x534);
            gh_game_mt predicted=init->random;
            uint32_t first_draw,second_draw;
            CHECK(!gh_game_mt_next_0030f348(&predicted,&first_draw)&&
                !gh_game_mt_next_0030f348(&predicted,&second_draw)&&first_draw%50>0&&(second_draw&3u));
            near->motion.motion.b.effect=release_stamp19_effect;
            near->motion.motion.b.context=(void*)effect_bind;
            unsigned fade_frames=0;
            for(;fade_frames<120&&!removal.removed;++fade_frames){
                int special=0;
                CHECK(!gh_enemy_manager_step_rates_00290250(init,work->canonical_rate574,&special));
                move=(gh_enemy202_move){0};
                CHECK(!gh_enemy202_move_bind_navigation(&move,navigation));
                CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
                CHECK(!gh_enemy202_move_bind_player_aux_698(&move,NULL));
                CHECK(!gh_enemy202_move_bind_targets(&move,&targets));
                CHECK(!gh_enemy202_move_bind_room_state(&move,room));
                CHECK(!gh_enemy202_move_bind_death_release(&move,release_stamp19_fixture,&removal));
                status=gh_enemy202_move_00208be0(&move,near,&player.view,elf,elf_size);
                if(status){
                    fprintf(stderr,"stamp19 fade frame%u status%d pc%08x phase%u original%u effects%08x\n",
                        fade_frames,status,move.frontier,move.death_fade_phase,actor[0x2f6],word(actor+0x16d4));
                    if(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x290770)
                        status=gh_enemy202_move_00208be0(&move,near,&player.view,elf,elf_size);
                }
                if(status)fprintf(stderr,"fade retry status%d pc%08x remove stage%u mark%u removed%u\n",
                    status,move.frontier,removal.remove.stage,removal.remove.mark.stage,removal.removed);
                CHECK(!status&&!move.frontier&&move.original_returned);
                if(!fade_frames)CHECK(!memcmp(&init->random,&predicted,sizeof(predicted))&&
                    word(init->enemies+0x534)==prior_pity+1&&save_row[0x14]==1);
            }
            fprintf(stderr,"fade result frames%u removed%u state%08x alpha%08x timer%08x rate%08x flags%08x\n",
                fade_frames,removal.removed,word(actor+0x2f4),word(actor+0x24c),word(actor+0x600),word(actor+0x5a8),word(actor+0x250));
            CHECK(fade_frames&&fade_frames<120&&removal.removed==1&&word(init->enemies+0x508)==prior_count-1&&
                !word(actor+0x24c)&&actor[0x2f6]==4&&(word(actor+0x250)&0x80000000u));
            printf("PASS stamp19 original no-drop, %u fade frames, real 290770\n",fade_frames);
            gh_se_voice_destroy(death_voices);
            gh_audio_registry_destroy(death_registry);
            near->motion.motion.b.sound=NULL;
            near->motion.motion.b.sound_context=NULL;
            CHECK(!retire_stamp19_trans(owner,&selector1_other[1],retiring_handle,effect_bind,
                &player.view,init,b->actors,elf,elf_size,b->entry.pools,b->default_heap));

        }
        memcpy(player.view.alias_f0,old_player,12);
        memcpy(player.view.bytes+0x630,old_previous,12);
        memcpy(player.view.bytes+0x104,&old_player_yaw,4);
        memcpy(raw_work+0x210,&old_tick,4);
    }
    CHECK(!selector9_first_steps(stamp10,&player.view,elf,elf_size,room,navigation,&opacity));
    CHECK(!stamp10_return_home(stamp10,&player.view,elf,elf_size,room,navigation,&opacity));
    CHECK(!camera_target_00139ff8(owner,b,&factory,&child,&player,&setup.model,enemy,elf,elf_size));
    motion->b.sound=NULL;
    motion->b.sound_context=NULL;

    CHECK(!enemy_give_player_take(disc,room_bundle,first->enemy202,&player,&tail,&setup.model,pl,pl_size,&lb,&ledger,effect_bind));
    if(!attack_effect)CHECK(!player_rise_sequence(disc,room_bundle,&player,&setup.model,pl,pl_size,init,b->entry.work,elf,elf_size,b->actors,b->atan_coeff));
    if(!attack_effect){
        /* Start at the original lethal dispatcher with the actual R100
         * placement and EM02 model. Use its actual request for the child factory. */
        gh_enemy_actor *dying=selector1->enemy202;
        uint8_t *p=selector1->actor->view.bytes;
        CHECK(p[0x640]==8&&word(p+0x564)==0x200&&!(word(p+0x16d4)&0x20));
        const uint8_t lethal_state[]={2,3,0,0};
        memcpy(p+0x2f4,lethal_state,sizeof(lethal_state));
        p[0x54a]=p[0x54b]=0;
        p[0x3ad]|=2;
        init->enemies[0x53e]=0;
        gh_game_mt predicted=init->random;
        uint32_t draw;
        CHECK(!gh_game_mt_next_0030f348(&predicted,&draw));
        gh_enemy202_move death={0};
        gh_actor_motion_status status=gh_enemy202_move_00208be0(&death,dying,&player.view,elf,elf_size);
        fprintf(stderr,"stamp8 transform status%d frontier%08x phase%u\n",status,death.frontier,death.death_phase);
        CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&death.frontier==0x2905d0&&death.death_phase==3);
        CHECK(!memcmp(p+0x2f4,lethal_state,sizeof(lethal_state))&&word(p+0x54c)==0x40400000&&
            p[0x617]==1&&!(p[0x3ad]&2)&&init->enemies[0x53e]==7);
        const gh_enemy_request *child=&death.death_transform_request;
        CHECK(child->object_kind==0x220&&child->dependency_kind==0x220&&child->entry_number==0xff&&
            child->flags==0x400000&&!child->dependency_flags&&!child->appearance&&
            child->yaw_bits==word(p+0x104)&&!memcmp(child->position_xyz,selector1->actor->view.alias_f0,12));
        CHECK(!memcmp(&init->random,&predicted,sizeof(predicted)));
        status=gh_enemy202_move_00208be0(&death,dying,&player.view,elf,elf_size);
        CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&death.frontier==0x2905d0&&
            !memcmp(&init->random,&predicted,sizeof(predicted)));

        gh_audio_registry *registry;
        gh_sound_control control={0};
        gh_dvd_jobs dvd;
        gh_se_mix mix;
        gh_se_voice_engine *voices;
        unsigned output_identity=0;
        CHECK(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc)&&
            !gh_sound_control_from_startup(&control,disc,registry)&&
            !gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
            !gh_se_voice_create(registry,(gh_audio_output *)&output_identity,&mix,&voices));
        gh_dvd_jobs_init(&dvd,disc);
        gh_enemy_se_bindings bank_bind={.control=&control,.registry=registry,.disc=disc,.dvd=&dvd,
            .default_heap=heap,.room_heap=heap,.voices=voices};
        gh_enemy_se_banks *banks;
        CHECK(!gh_enemy_se_banks_from_startup(&bank_bind,&banks));
        uint8_t *work=(uint8_t *)b->entry.work;
        const uint32_t saved_sound_flags=word(work+0x5e4);
        const uint32_t enabled_sound_flags=saved_sound_flags&~0x20000000u;
        memcpy(work+0x5e4,&enabled_sound_flags,4);
        int32_t bank;
        const gh_enemy_se_status requested=gh_enemy_se_request_002cb278(banks,b->entry.work,0x220,&bank);
        fprintf(stderr,"stamp8 devil bank status%d slot%d frontier%08x\n",
            requested,bank,gh_enemy_se_frontier(banks));
        CHECK(!requested&&bank>=1);
        int ready=0;
        for(unsigned i=0;i<16&&!ready;++i){
            CHECK(!gh_dvd_pump(&dvd)&&!gh_enemy_se_banks_update_002cf440(banks)&&
                !gh_enemy_se_ready_002cb778(banks,bank,&ready));
        }
        CHECK(ready&&!gh_game_objects_append_sound_slot(b->entry.room_objects,0x220,bank));
        gh_enemy_entry_bindings devil_bind=b->entry;
        devil_bind.banks=banks;
        devil_bind.resources.sound_check=gh_enemy_se_object_sound_check;
        devil_bind.resources.sound_context=banks;
        const uint32_t manager_count=word(init->enemies+0x508);
        const uint8_t serial_before=*b->entry.factory_serial;
        gh_enemy_devil_entry devil={0};
        gh_actor_model_status created=gh_enemy_devil_entry_002905d0(&devil,&devil_bind,child,&dying->entry);
        fprintf(stderr,"stamp8 devil status%d frontier%08x entry-stage%u model-stage%u\n",
            created,devil.entry.frontier,devil.entry.stage,devil.entry.initialize.model.stage);
        CHECK(created==GH_ACTOR_MODEL_UNSUPPORTED&&devil.entry.frontier==0x28ebf0);
        const gh_enemy_entry *e=&devil.entry;
        const uint8_t *d=e->object.view.bytes;
        const gh_enemy_model *m=&e->initialize.model;
        CHECK(devil.parent==&dying->entry&&e->published&&e->resource_from_room&&
            e->resource.kind==0x220&&e->resource.file_extent==1240192&&e->initialize.stage==3&&
            m->model.ready&&m->occurrence==0&&m->geometry.bytes&&m->texture.bytes&&
            e->object.view.original_vtable214==0x4479c8&&e->object.view.size==GH_EM202_BYTES&&
            (word(d+0x2fc)>>16)==0x220&&(word(d+0x640)&0xffff)==0xff&&word(d+0x564)==0x220&&
            word(d+0x1644)==0x400000&&!memcmp(d+0x1630,child->position_xyz,12)&&
            d[0x2fc]==serial_before&&*b->entry.factory_serial==(uint8_t)(serial_before+1)&&
            word(init->enemies+0x508)==manager_count+1&&init->enemy_actors[e->slot]==&e->object);
        uint32_t sound_count;
        int32_t sound_slots[10];
        CHECK(!gh_game_objects_sound_slots(b->entry.room_objects,0x220,&sound_count,sound_slots)&&
            sound_count==1&&sound_slots[0]==bank);
        fprintf(stderr,"stamp8 devil model parts%u\n",(unsigned)m->model.part_count);
        const uint32_t handle=e->handle;
        CHECK(gh_enemy_devil_entry_002905d0(&devil,&devil_bind,child,&dying->entry)==
            GH_ACTOR_MODEL_UNSUPPORTED&&e->frontier==0x28ebf0&&e->handle==handle&&
            *b->entry.factory_serial==(uint8_t)(serial_before+1)&&word(init->enemies+0x508)==manager_count+1);
        uint8_t program[48];
        CHECK(!gh_audio_get_program(registry,0,5,0,program));
        gh_sound_span descriptor,sample;
        CHECK(!gh_audio_sample_at(registry,0,program[4]|(unsigned)program[5]<<8,&descriptor,&sample));
        gh_adpcm_pcm pcm={0};
        CHECK(!gh_audio_decode_ps_adpcm(sample.data,sample.size,&pcm)&&pcm.frames);
        fprintf(stderr,"stamp8 devil CORE05 slot%u rate%u frames%zu\n",
            program[4]|(unsigned)program[5]<<8,word(descriptor.data+4),pcm.frames);
        gh_audio_pcm_release(&pcm);

        gh_enemy_devil_initialize construct={0};
        devil_cue_proof cue={.devil=&devil};
        gh_enemy_devil_bindings continuation={.cockpit=b->cockpit,.solids=b->solids,.ik=b->ik,
            .sound=devil_cue,.sound_context=&cue,.rate=*b->canonical_rate};
        const uint32_t counter=word(init->enemies+0x55c);
        /* Certify the2042E0 common write after the real base-prefix consumer;
         * its possible original HUD randomness is outside this zeroMT slice. */
        CHECK(gh_enemy_devil_continue_002022d0(&construct.tail,&devil,b->cockpit)==GH_ACTOR_MODEL_UNSUPPORTED&&construct.tail.stage==3&&construct.tail.frontier==0x202b88);
        cue.before_common=init->random;cue.status_before=word(d+0x16d4);
        gh_actor_motion_status initialized=gh_enemy_devil_initialize_0028ebf0(&construct,&devil,&continuation);
        fprintf(stderr,"stamp8 devil init status%d frontier%08x stage%u hp%u\n",
            initialized,construct.frontier,construct.stage,construct.hp.hp);
        CHECK(initialized==GH_ACTOR_MOTION_CALLEE&&construct.frontier==0x2cba48&&cue.calls==1);
        const unsigned difficulty=b->entry.save.bytes[0x1f];
        const unsigned hp=difficulty==0?264u:difficulty==2?350u:330u;
        CHECK(word(d+0x104)==child->yaw_bits&&!memcmp(e->object.view.alias_f0,child->position_xyz,12)&&
            d[0x140]==4&&d[0x622]==1&&d[0x17c1]==1&&word(d+0x548)==(hp<<16|hp)&&
            word(d+0x17d0)==counter&&word(init->enemies+0x55c)==counter+1&&
            word(d+0x110)==0x3f99999a&&word(d+0x114)==0x3f99999a&&word(d+0x118)==0x3f99999a);
        initialized=gh_enemy_devil_initialize_0028ebf0(&construct,&devil,&continuation);
        fprintf(stderr,"stamp8 devil first pose status%d frontier%08x motion-stage%u\n",
            initialized,construct.frontier,construct.motion.stage);
        CHECK(initialized==GH_ACTOR_MOTION_UNSUPPORTED&&construct.frontier==0x152a20&&
            construct.motion.stage==4&&cue.calls==2&&word(d+0x2f4)==0x00020400&&
            word(d+0x54c)==0x41700000&&!word(d+0x24c)&&word(d+0x1704)==0x3f800000&&
            (word(d+0x250)&0x10)&&construct.motion.motion_offset==0x11a600&&
            construct.motion.sequence_offset==0x11f8c0&&construct.motion.motion.sequence_valid&&
            word(init->enemies+0x55c)==counter+1);
        CHECK(gh_enemy_devil_initialize_0028ebf0(&construct,&devil,&continuation)==
            GH_ACTOR_MOTION_UNSUPPORTED&&construct.frontier==0x152a20&&cue.calls==2);
        gh_enemy_devil_pose devil_pose={0};
        gh_motion_solve_bindings solve={.model=&devil.entry.initialize.model.model,.work=b->entry.work,
            .actors=b->actors,.ray=b->ray,.context=b->ray_context,.ik_globals=b->ik,.atan_coeff=b->atan_coeff};
        const unsigned solids_before=b->solids->unit_count;
        const gh_game_mt before_pose=init->random;
        initialized=gh_enemy_devil_pose_00152a20(&devil_pose,&construct,&solve,b->default_heap);
        fprintf(stderr,"stamp8 devil solved status%d frontier%08x pose%u shadow%u solid%u\n",
            initialized,devil_pose.frontier,devil_pose.pose.stage,devil_pose.shadow.stage,devil_pose.solids.stage);
        CHECK(initialized==GH_ACTOR_MOTION_UNSUPPORTED&&devil_pose.frontier==0x306528&&
            devil_pose.pose.stage==3&&devil_pose.shadow.stage==1&&devil_pose.solids.stage==5&&
            devil_pose.solids.unit&&devil_pose.solids.sphere&&
            devil_pose.solids.unit->object==&devil.entry.object.view&&
            b->solids->unit_count==solids_before+1&&d[0x1868]==1&&d[0x614]==1&&d[0x531]==5&&
            word(d+0x16cc)==0x3ecccccd&&!word(d+0x16f0)&&
            !memcmp(&init->random,&before_pose,sizeof(before_pose)));
        CHECK(gh_enemy_devil_pose_00152a20(&devil_pose,&construct,&solve,b->default_heap)==
            GH_ACTOR_MOTION_UNSUPPORTED&&devil_pose.frontier==0x306528&&
            b->solids->unit_count==solids_before+1);
        size_t core_bytes;
        uint8_t *core=load(disc,"etc/core.dat",&core_bytes);
        gh_game_effects *devil_effects=calloc(1,sizeof(*devil_effects));
        uint8_t *devil_esp=calloc(1,0x100180),*devil_emitters=calloc(1,0x26060);
        CHECK(core&&devil_effects&&devil_esp&&devil_emitters&&
            !gh_game_effects_initialize_00305a68(devil_effects,devil_esp,0x100180,devil_emitters,
                0x26060,core,core_bytes,room_bundle));
        gh_effect_create_bindings spawn=*effect_bind;
        spawn.storage=(gh_effect_release_bindings){.effects=devil_effects,.esp=devil_esp,.esp_bytes=0x100180,
            .emitters=devil_emitters,.emitter_bytes=0x26060};
        gh_effect_view est;
        CHECK(!gh_effect_est_at_00306030(devil_effects,0x58,3,&est)&&word(est.bytes+4)==8);
        gh_actor_model *spawn_model=&devil.entry.initialize.model.model;
        const unsigned full_parts=spawn_model->parts_allocated;
        /* Deliberately suspend at the first row using part16, then retry
         * with the original 29-part model and the same emitter cursor. */
        spawn_model->parts_allocated=11;
        initialized=gh_enemy_devil_spawn_effect_00306528(&devil_pose,&spawn);
        spawn_model->parts_allocated=full_parts;
        fprintf(stderr,"stamp8 devil FX status%d frontier%08x row%u stage%u work5d8%08x\n",initialized,devil_pose.frontier,devil_pose.spawn_effect.row,devil_pose.spawn_effect.stage,word((const uint8_t *)spawn.work+0x5d8));
        CHECK(initialized==GH_ACTOR_MOTION_BOUNDS&&devil_pose.frontier==0x303a30&&
            devil_pose.spawn_effect.row==5&&devil_pose.spawn_effect.stage==3&&d[0x1868]==1);
        gh_effect_emitter_view first_emitter;
        CHECK(!gh_effect_create_emitter_at(devil_effects,0,&first_emitter)&&first_emitter.initialized);
        initialized=gh_enemy_devil_spawn_effect_00306528(&devil_pose,&spawn);
        CHECK(initialized==GH_ACTOR_MOTION_UNSUPPORTED&&devil_pose.frontier==0x14b730&&
            devil_pose.spawn_effect.complete&&devil_pose.spawn_effect.original_return&&
            devil_pose.solids.stage==4&&!d[0x1868]&&word(d+0x16f0)==0x3f800000);
        static const unsigned part_indices[]={4,4,10,10,8,16,16,14};
        for(unsigned i=0;i<8;i++){
            gh_effect_emitter_view emitter;
            const gh_actor_part *part=NULL;
            CHECK(!gh_actor_model_part_at(spawn_model,part_indices[i],&part)&&
                !gh_effect_create_emitter_at(devil_effects,i,&emitter)&&emitter.initialized&&
                emitter.actor==&devil.entry.object.view&&emitter.selector==emitter.actor&&
                emitter.model==spawn_model&&emitter.part==part&&
                emitter.record.bytes==est.bytes+16+i*0x2f0&&
                emitter.serial==first_emitter.serial+i&&word(emitter.payload+0x110)==1);
        }
        CHECK(gh_enemy_devil_spawn_effect_00306528(&devil_pose,&spawn)==GH_ACTOR_MOTION_UNSUPPORTED&&
            devil_pose.frontier==0x14b730&&devil_pose.spawn_effect.row==8);
        gh_enemy_devil_finish finish={0};
        gh_game_mt expected_final_random=init->random;
        uint32_t final_draw=0;
        for(unsigned i=0;i<4;i++)CHECK(!gh_game_mt_next_0030f348(&expected_final_random,&final_draw));
        int original_child=0;
        initialized=gh_enemy_devil_finish_002055b8(&finish,&devil_pose,b->node_names,&b->shapes,&original_child);
        fprintf(stderr,"stamp8 devil final status%d frontier%08x stage%u return%d\n",
            initialized,finish.frontier,finish.stage,original_child);
        CHECK(!initialized&&original_child==1&&finish.final.complete&&finish.hitareas.stage==4&&
            finish.nodes.stage==2&&finish.timers.stage==2&&finish.behavior.stage==2&&
            d[0x17b9]==3&&d[0x17b8]==1&&d[0x17ba]==0&&d[0x17bd]==1&&
            d[0x17bb]==1&&d[0x17bc]==0&&word(d+0x76c)==0x3f800000&&
            word(d+0x560)==0xffff&&d[0x17bf]==final_draw%3&&
            !memcmp(&init->random,&expected_final_random,sizeof(expected_final_random)));
        for(unsigned i=0;i<6;i++)CHECK(finish.hitareas.created[i]&&!finish.hitareas.units[i].fallback);
        for(unsigned i=0;i<9;i++)CHECK(finish.hitareas.indices[i]>=0);
        static const unsigned body_parts[]={1,3,19,23};
        unsigned seen_parts=0;
        for(unsigned i=0;i<4;i++){
            gh_collision_pair_shape shape;
            const uint8_t *record,*matrix;
            CHECK(!gh_hitarea_node_at(&finish.hitareas.units[0],i,&record,&shape)&&
                !gh_collision_pair_shape_source_matrix(&shape,&matrix));
            for(unsigned part_index=0;part_index<4;part_index++){
                const gh_actor_part *part=NULL;
                CHECK(!gh_actor_model_part_at(spawn_model,body_parts[part_index],&part));
                if(matrix==part->bytes+0x80){
                    CHECK(word(shape.record+0x1f0)==(part_index?0x3eb851ec:0x3ef5c290));
                    seen_parts|=1u<<part_index;
                }
            }
        }
        CHECK(seen_parts==15);
        puts("PASS stamp8 Devil actual full virtual Init and nine native HitArea shapes");
        CHECK(!gh_enemy_devil_finish_002055b8(&finish,&devil_pose,b->node_names,&b->shapes,&original_child)&&
            original_child==1&&!memcmp(&init->random,&expected_final_random,sizeof(expected_final_random)));
        gh_effect_create_forget_on_owner_destroy(devil_effects);

        puts("PASS stamp8 Devil actual bank58/03 eight attached emitters and retry");
        CHECK(!gh_enemy_hitareas_abort_prefix(&finish.hitareas));
        CHECK(!gh_enemy_solids_abort_prefix(&devil_pose.solids)&&b->solids->unit_count==solids_before);
        CHECK(!gh_enemy_entry_abort_prefix(&devil.entry)&&word(init->enemies+0x508)==manager_count);
        *devil_effects=(gh_game_effects){0};
        memset(devil_esp,0,0x100180);memset(devil_emitters,0,0x26060);
        CHECK(!gh_game_effects_initialize_00305a68(devil_effects,devil_esp,0x100180,devil_emitters,
            0x26060,core,core_bytes,room_bundle));
        gh_enemy_entry_bindings *live_entry=&((gh_enemy_actor_bindings *)b)->entry;
        const gh_enemy_entry_bindings saved_entry=*live_entry;
        *live_entry=devil_bind; /* Same fixture EMS owner now has the actual preloaded bank. */
        ems_devil_fixture ems_fixture={.ems=owner,.effect=&spawn};
        CHECK(!gh_enemy202_move_bind_devil_spawn(&death,ems_devil_spawn,&ems_fixture));
        CHECK(!gh_enemy202_move_bind_opacity(&death,&opacity));
        status=gh_enemy202_move_00208be0(&death,dying,&player.view,elf,elf_size);
        CHECK(status==GH_ACTOR_MOTION_CALLEE&&death.frontier==0x2cba48&&ems_fixture.calls==1&&
            !p[0x2f6]&&word(init->enemies+0x508)==manager_count+1);
        unsigned pending_slot=0;
        while(pending_slot<64&&init->enemy_last!=init->enemies+20*pending_slot)++pending_slot;
        CHECK(pending_slot<64);
        gh_game_title_player *pending_actor=init->enemy_actors[pending_slot];
        CHECK(pending_actor&&pending_actor->view.bytes==ems_fixture.pending->actor->bytes);
        uint32_t child_handle;
        CHECK(!gh_enemy_ems_handle_for_actor(owner,pending_actor,&child_handle)&&!child_handle);
        status=gh_enemy202_move_00208be0(&death,dying,&player.view,elf,elf_size);
        fprintf(stderr,"stamp8 Devil EMS Move status%d frontier%08x phase%u calls%u\n",
            status,death.frontier,death.death_phase,ems_fixture.calls);
        CHECK(!status&&death.original_returned&&ems_fixture.calls==2&&p[0x2f6]==1&&
            (word(p+0x568)&0xffff)==0xdc&&word(init->enemies+0x508)==manager_count+1);
        CHECK(!gh_enemy_ems_handle_for_actor(owner,pending_actor,&child_handle)&&child_handle&&
            gh_enemy_ems_lookup(owner,child_handle)==pending_actor);
        gh_enemy_ems_live transformed;
        CHECK(!gh_enemy_ems_live_at(owner,child_handle,&transformed)&&transformed.devil&&
            transformed.actor==pending_actor&&transformed.model&&transformed.shadow&&
            word(pending_actor->view.bytes+0x2f4)==0x00020400);
        CHECK(!check_devil_scene_jump_binding(disc,owner,child_handle,&dying->entry,elf,elf_size));
        CHECK(!check_devil_player_grab(owner,transformed.devil_entry,&player));
        CHECK(!check_devil_direct_pressure(b,&transformed,&player,&lb,&ledger));
        CHECK(!check_devil_heat_wave(b,&transformed,&player,&tail,&lb,&ledger));

        CHECK(!check_devil_player_selector_d(owner,transformed.devil_entry,&player,&setup.model,
            b->solids,&factory.resource,elf,elf_size));
        for(int lethal=0;lethal<2;lethal++)
            CHECK(!check_devil_hold_continuation(owner,transformed.devil_entry,&player,&setup.model,
                b->solids,&factory.resource,elf,elf_size,lethal));
        gh_enemy_actor_bindings *mutable_bindings=(gh_enemy_actor_bindings *)b;
        const gh_motion_effect_consumer saved_effect=mutable_bindings->effect;
        void *saved_effect_context=mutable_bindings->effect_context;
        mutable_bindings->effect=release_stamp19_effect;
        mutable_bindings->effect_context=&spawn;
        uint32_t rise_pc;
        uint8_t *rise=pending_actor->view.bytes;
        const gh_actor_part *part27,*part28;
        CHECK(!gh_actor_model_part_at(transformed.model,27,&part27)&&
            !gh_actor_model_part_at(transformed.model,28,&part28));
        gh_game_devil_camera camera={0};
        const gh_game_camera saved_mode=init->camera;
        gh_game_camera *saved_active=init->active_camera;
        init->camera.mode=1;
        init->active_camera=&init->camera;
        gh_game_pl_camera base_camera={0};
        CHECK(!gh_game_camera_construct_pl_00139bc8(&base_camera,&init->camera,
            GH_CAMERA_NATIVE_BINARY32_REFERENCE));
        gh_camera_follow restore={.camera=&base_camera,.player=&player.view,.bound=1};
        gh_object_opacity_environment opacity={init,&base_camera,&player.view,1};
        status=gh_enemy_ems_devil_step_00208be0(owner,child_handle,&camera,&restore,&opacity,
            navigation,&spawn,&player.view,elf,elf_size,&rise_pc);
        fprintf(stderr,"Devil full Move status%d pc%08x state%08x sample%08x mode%x\n",
            status,rise_pc,word(rise+0x2f4),word(rise+0x430),init->camera.mode);
        CHECK(!gh_effect_est_at_00306030(devil_effects,0x58,0x3f,&est)&&est.bytes&&word(est.bytes+4)==23);
        unsigned rise_emitters=0;
        for(unsigned i=0;i<256;i++){
            gh_effect_emitter_view emitter;
            if(!gh_effect_create_emitter_at(devil_effects,i,&emitter)&&emitter.initialized&&
                word(emitter.payload+0x18c)==0x003f0058){
                CHECK(emitter.actor==&pending_actor->view&&emitter.model==transformed.model);
                ++rise_emitters;
            }
        }
        CHECK(rise_emitters==23&&rise[0x616]==1&&rise[0x2f6]==3&&word(rise+0x430)==0x3f800000);
        CHECK(!status&&!rise_pc);
        CHECK(init->active_camera==&camera.identity&&init->camera.previous==&init->camera&&
            init->camera.previous_mode==1&&camera.eye==part27&&camera.look_at==part28);
        gh_acd_scene_binding camera_path={0};
        gh_game_camera_path_construct_00137a48(&camera_path);
        const int32_t sw=512;
        const uint32_t sh=0x43e00000,aspect=0x3f800000;
        const uint8_t display_ready=1;
        const gh_camera_projection_display display={&sw,&sh,&aspect,&display_ready,
            GH_CAMERA_NATIVE_BINARY32_REFERENCE};
        CHECK(!gh_effect_create_bind_trail_pools(devil_effects,b->entry.pools));
        gh_effects_frame_globals devil_globals={0};
        gh_game_scene_aux devil_profile={0};
        gh_game_effects_frame devil_update={0};
        uint32_t devil_clock=0;
        CHECK(!gh_effects_frame_globals_from_elf(&devil_globals,elf,elf_size));
        gh_display_state devil_display={0};
        CHECK(!gh_display_state_from_elf(&devil_display,elf,elf_size)&&
            !gh_display_static_initialize_002a48a8(&devil_display,1,0xffff));
        const gh_effects_frame_bindings devil_fx={
            .storage=spawn.storage,.work=b->entry.work,.init=init,.current_player=&player.view,
            .globals=&devil_globals,.profile=&devil_profile,.clock=stamp19_effect_clock,
            .clock_context=&devil_clock,.atan_coeff=spawn.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,
            .actors=b->actors,.camera=&camera.camera,.display=&devil_display};
        gh_stage_textures *devil_textures=NULL;
        CHECK(!gh_stage_textures_create(&devil_textures));
        uint32_t devil_packets[3]={0};
        const gh_effects_trans_bindings devil_draw={.storage=spawn.storage,.work=b->entry.work,
            .globals=&devil_globals,.display=&devil_display,.policy=GH_STATIC_BINARY32_REFERENCE,
            .cvt_policy=GH_FRAME_CHOP_REFERENCE,.emit=devil_draw_packet,.context=devil_packets,
            .camera=&camera.camera,.init=init,.textures=devil_textures};
        CHECK(!gh_game_effects_frame_update_0030f228(&devil_update,&devil_fx));
        gh_camera_status projected=gh_game_devil_camera_step_00138fc8(&camera,&base_camera,
            init,&camera_path,&player.view,b->entry.work,&display,&rise_pc);
        printf("Devil camera status%d frontier%08x fov%08x eye %08x %08x %08x target %08x %08x %08x\n",
            projected,rise_pc,word(camera.camera.fields+0x250),
            word(camera.camera.fields+0x210),word(camera.camera.fields+0x214),
            word(camera.camera.fields+0x218),word(camera.camera.fields+0x200),
            word(camera.camera.fields+0x204),word(camera.camera.fields+0x208));
        CHECK(!projected&&!rise_pc&&word(camera.camera.fields+0x250)==0x41fef951&&
            word(camera.camera.fields+0x210)==0xc16fea24&&word(camera.camera.fields+0x218)==0xc20e6875&&
            word(camera.camera.fields+0x200)==0xc15aaea2&&word(camera.camera.fields+0x208)==0xc20f9be2);
        gh_game_effects_trans first_draw={0};
        CHECK(!gh_game_effects_trans_002fb310(&first_draw,&devil_draw)&&first_draw.complete);
        unsigned rise_frames=1;
        unsigned cue_samples[2]={0};
        for(;rise_frames<230;rise_frames++){
            const unsigned cues_before=ems_fixture.rise_calls;
            if(rise_frames==220){
                /* Force a single refusal between restore and selection.
                 * Retrying must not step the ended clip or bind the camera again. */
                gh_actor_motion *m=transformed.devil_motion;
                m->original_call.candidate_offset++;
                status=gh_enemy_ems_devil_step_00208be0(owner,child_handle,&camera,&restore,&opacity,
                    navigation,&spawn,&player.view,elf,elf_size,&rise_pc);
                m->original_call.candidate_offset--;
                CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&rise_pc==0x2705d8&&
                    init->camera.mode==1&&init->active_camera==&init->camera&&
                    init->camera.previous==&camera.identity&&ems_fixture.rise_calls==cues_before);
                CHECK(!check_r100_rise_selector(&transformed,elf,elf_size));
            }
            status=gh_enemy_ems_devil_step_00208be0(owner,child_handle,&camera,&restore,&opacity,
                navigation,&spawn,&player.view,elf,elf_size,&rise_pc);
            if(status||!rise[0x2f5])break;
            if(ems_fixture.rise_calls!=cues_before){
                CHECK(ems_fixture.rise_calls==cues_before+1&&cues_before<2);
                cue_samples[cues_before]=rise_frames+1;
            }
            gh_effect_status fx_status=gh_game_effects_frame_update_0030f228(&devil_update,&devil_fx);
            if(fx_status){
                fprintf(stderr,"Devil scheduled frame%u update%d pc%08x emitter%u esp%u stage%u\n",
                    rise_frames+1,fx_status,devil_update.frontier,devil_update.emitter_index,
                    devil_update.esp_index,devil_update.stage);
                break;
            }
            projected=gh_game_devil_camera_step_00138fc8(&camera,&base_camera,init,&camera_path,
                &player.view,b->entry.work,&display,&rise_pc);
            if(projected)break;
            gh_game_effects_trans trans={0};
            fx_status=gh_game_effects_trans_002fb310(&trans,&devil_draw);
            if(fx_status){
                fprintf(stderr,"Devil scheduled frame%u draw%d pc%08x esp%u stage%u\n",
                    rise_frames+1,fx_status,trans.frontier,trans.esp_index,trans.call_stage);
                break;
            }
        }
        fprintf(stderr,"Devil shared frames %u pc%08x status%d projected%d\n",rise_frames,rise_pc,status,projected);
        gh_stage_textures_destroy(devil_textures);
        fprintf(stderr,"Devil packet counts %u %u %u\n",devil_packets[0],devil_packets[1],devil_packets[2]);
        CHECK(devil_packets[0]>0&&devil_packets[1]>0&&devil_packets[2]>0);
        CHECK(rise_frames==220&&!status&&!projected&&!rise_pc&&!word(rise+0x2f4)&&!rise[0x616]&&
            word(rise+0x430)==0x435c0000&&
            cue_samples[0]==86&&cue_samples[1]==159&&ems_fixture.rise_calls==2&&
            ems_fixture.rise_cue[0].model==transformed.model&&
            ems_fixture.rise_cue[1].model==transformed.model&&
            init->camera.mode==1&&init->active_camera==&init->camera&&
            init->camera.previous_mode==0x40&&init->camera.previous==&camera.identity&&
            word(base_camera.fields+0x250)==0x41f80000);
        unsigned live_rise_slots[1024],live_rise_count=0;
        for(unsigned slot=0;slot<1024;slot++){
            gh_effect_esp_view view;
            const size_t offset=(slot>>5)*4;
            const uint32_t bit=UINT32_C(0x80000000)>>(slot&31);
            if(!(word(devil_esp+0x100080+offset)&bit)&&
               !(word(devil_esp+0x100100+offset)&bit)&&
               !gh_effect_create_esp_at(devil_effects,slot,&view)&&view.initialized&&
               gh_effect_devil_esp_is_bound(devil_effects,&view)&&
               word(view.payload+0x23a)==0x003f0058)
                live_rise_slots[live_rise_count++]=slot;
        }
        status=gh_enemy_ems_devil_step_00208be0(owner,child_handle,&camera,&restore,&opacity,
            navigation,&spawn,&player.view,elf,elf_size,&rise_pc);
        unsigned paused_rise=0;
        for(unsigned i=0;i<live_rise_count;i++){
            const unsigned slot=live_rise_slots[i];
            paused_rise+=(word(devil_esp+0x100080+(slot>>5)*4)>>(31-(slot&31)))&1u;
        }
        fprintf(stderr,"Devil selector00 status%d pc%08x state%08x sample%08x paused%u/%u\n",
            status,rise_pc,word(rise+0x2f4),word(rise+0x430),paused_rise,live_rise_count);
        CHECK(!status&&!rise_pc&&ems_fixture.rise_calls==2&&
            word(rise+0x2f4)==0x00001200&&word(rise+0x430)==0x3f800000&&paused_rise>0);
        status=gh_enemy_ems_devil_step_00208be0(owner,child_handle,&camera,&restore,&opacity,
            navigation,&spawn,&player.view,elf,elf_size,&rise_pc);
        fprintf(stderr,"Devil selector12 status%d pc%08x state%08x sample%08x approach cues%u\n",
            status,rise_pc,word(rise+0x2f4),word(rise+0x430),ems_fixture.approach_calls);
        CHECK(!status&&!rise_pc&&rise[0x2f4]==0&&rise[0x2f5]==0x12&&rise[0x2f6]==1&&
            rise[0x2f7]<=3&&word(rise+0x430)==0x3f800000&&
            (word(rise+0x16d0)&0x08000400u)==0x08000400u&&ems_fixture.approach_calls==1&&
            ems_fixture.approach_cue.model==transformed.model&&
            ems_fixture.approach_cue.actor==&pending_actor->view);
        /* 2181B4 picks the authored EMA20 approach row for the turn quadrant. */
        const unsigned variant=rise[0x2f7];
        const size_t approach_row=variant==0?0x1be8:variant==1?0x1bf8:
            ((variant==2)==(rise[0x17c3]==0)?0x1c08:0x1c18);
        const gh_actor_motion *approach=transformed.devil_motion;
        CHECK(approach&&approach->motion.offset==word(approach->b.resource+approach_row)&&
            approach->sequence_offset==word(approach->b.resource+approach_row+4));
        puts("PASS actual Devil selector00 after rise, live effect pause, first EM20 idle sample and approach selector12");
        puts("PASS 220 actual Devil Move, Effects Update, camera and Draw frames through 124F60");
        CHECK(!check_devil_weak_rear(owner,&transformed,&spawn,b,&player.view,navigation,&camera,&opacity,elf,elf_size));
        gh_game_devil_camera_detach(&camera,init);
        CHECK(init->camera.mode==1&&init->active_camera==&init->camera&&!init->camera.previous&&
            !camera.target);
        init->camera=saved_mode;
        init->active_camera=saved_active;
        puts("PASS real EM20 selector4 phase2, first Devil rise sample and projected camera");
        mutable_bindings->effect=saved_effect;
        mutable_bindings->effect_context=saved_effect_context;
        uint32_t abort_pc;
        CHECK(gh_enemy_ems_abort_devil_native(owner,&abort_pc)==GH_ACTOR_MOTION_BUSY&&abort_pc==0x306200);
        gh_effect_create_forget_on_owner_destroy(devil_effects);
        CHECK(!gh_enemy_ems_abort_devil_native(owner,&abort_pc)&&word(init->enemies+0x508)==manager_count&&
            !gh_enemy_ems_lookup(owner,child_handle)&&b->solids->unit_count==solids_before);
        *devil_effects=(gh_game_effects){0};
        memset(devil_esp,0,0x100180);memset(devil_emitters,0,0x26060);
        CHECK(!gh_game_effects_initialize_00305a68(devil_effects,devil_esp,0x100180,devil_emitters,0x26060,core,core_bytes,room_bundle));
        CHECK(!check_devil_manager_retirement(disc, owner, dying, child, &spawn, b, voices, &control, elf,
                                              elf_size, heap, &player.view, navigation,
                                              selector1_other[0].enemy202));
        *live_entry=saved_entry;
        free(devil_emitters);free(devil_esp);free(devil_effects);free(core);
        puts("PASS stamp8 original 25FE30 spawn retry, genuine 0220 publication and parent Move");
        memcpy(work+0x5e4,&saved_sound_flags,4);
        CHECK(!gh_enemy_se_banks_destroy(banks));
        gh_se_voice_destroy(voices);
        gh_audio_registry_destroy(registry);
    }
release_player:
  if (!attack_effect) {
    const uint32_t count = word(init->enemies + 0x508);
    const int16_t saved_room = b->entry.work->room;
    b->entry.work->room = 0x104;
    const gh_enemy_request ordinary = {.object_kind = 0x203, .dependency_kind = 0x250, .flags = 0x80000};
    size_t core_size;
    uint8_t *core = load(disc, "etc/core.dat", &core_size);
    gh_game_effects *local = calloc(1, sizeof(*local));
    uint8_t *esp = calloc(1, 0x100180), *emit = calloc(1, 0x26060);
    CHECK(core && local && esp && emit &&
          !gh_game_effects_initialize_00305a68(local, esp, 0x100180, emit, 0x26060, core, core_size,
                                               room_bundle));
    gh_effect_create_bindings local_effects = *effect_bind;
    local_effects.storage = (gh_effect_release_bindings){
        .effects = local, .esp = esp, .esp_bytes = 0x100180, .emitters = emit, .emitter_bytes = 0x26060};
    gh_enemy_actor_bindings owned = *b;
    owned.entry.effects = local;
    owned.spawn_effect = &local_effects;
    gh_enemy_actor *registered = calloc(1, sizeof(*registered));
    CHECK(registered);
    gh_game_title_player *published = NULL;
    const gh_actor_motion_status entered =
        gh_enemy_actor_enter_002905d0(registered, &owned, &ordinary, 0, 0, &published);
    CHECK(!entered && published == &registered->entry.object && registered->entry.published);
    gh_hitarea_frame ledger = {0};
    const uint32_t pause[2] = {0};
    const gh_hitarea_frame_bindings lb = {.tables = b->actors,
                                          .boot_elf = elf,
                                          .boot_elf_size = elf_size,
                                          .current_player = &player.view,
                                          .player_pause_words = pause};
    CHECK(!check_heat_wave_receiver(b, &registered->entry, &registered->hitareas, registered, &player,
                                    &tail, &lb, &ledger));
    gh_effect_create_forget_on_owner_destroy(local);
    CHECK(!gh_enemy_actor_shutdown_native(registered) && word(init->enemies + 0x508) == count);
    free(registered);
    free(local);
    free(esp);
    free(emit);
    free(core);
    b->entry.work->room = saved_room;
  }
    for (unsigned i=0;i<5;i++) {
        CHECK(!gh_hitarea_shapes_abort_object(&tail.give_objects[i],&frontier));
        CHECK(!gh_hitarea_object_release_empty_001fe278(&tail.give_objects[i],&frontier));
    }
    CHECK(!gh_hitarea_shapes_abort_object(&tail.take_object,&frontier));
    CHECK(!gh_hitarea_object_release_empty_001fe278(&tail.take_object,&frontier));
    CHECK(!gh_collision_solid_release_unit_001347e8(b->solids,&player.view,&frontier));
    gh_game_player_child_attachment_clear(&attachment);
    CHECK(!gh_game_player_child_release_prefix(&child));
    CHECK(!gh_actor_model_release(&setup.model));
    CHECK(!gh_game_player_factory_release_prefix(&factory));
    free(hair);
    free(pl);
    if(attack_effect<2)printf("PASS actual R100 first 0202 contact through Give4 and production ledger, HP %u to %u\n",
        hp_before, hp_before-3);
    return 0;
}

typedef struct {
    const gh_title_player_view *actor;
    int32_t kinds[64];
    uint32_t modes[64];
    unsigned total, visited;
    int reject_once;
} death_effect_trace;

static gh_actor_motion_status record_death_effect(void *context,const gh_title_player_view *actor,
    int32_t kind,uint32_t mode,uint32_t *frontier)
{
    death_effect_trace *trace=context;
    *frontier=0;
    if(actor!=trace->actor||trace->visited>=trace->total||
       kind!=trace->kinds[trace->visited]||mode!=trace->modes[trace->visited])
        return GH_ACTOR_MOTION_ARGUMENT;
    if(trace->reject_once){
        trace->reject_once=0;
        *frontier=0x306200;
        return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    ++trace->visited;
    return GH_ACTOR_MOTION_OK;
}

static unsigned death_half(const uint8_t *p)
{
    return p[0]|(unsigned)p[1]<<8;
}

static int expected_death_effects(death_effect_trace *trace,const gh_actor_motion *motion)
{
    trace->actor=&motion->b.model->root;
    if(motion->sequence_valid){
        const uint8_t *sequence=motion->b.resource+motion->sequence_offset;
        unsigned offset=death_half(sequence+0x14),count=death_half(sequence+0x16);
        CHECK(count<64&&motion->sequence_offset+offset+count*12<=motion->b.resource_bytes);
        for(unsigned i=0;i<count;i++){
            const uint8_t *row=sequence+offset+12*i;
            uint32_t bits=word(row);
            if(bits==UINT32_MAX)continue;
            memcpy(trace->kinds+trace->total,&bits,4);
            trace->modes[trace->total++]=(row[10]&2)?2:0;
        }
    }
    const uint8_t *actor=trace->actor->bytes;
    int16_t kind;
    memcpy(&kind,actor+0x570,2);
    if(kind!=-1){
        trace->kinds[trace->total]=kind;
        trace->modes[trace->total++]=word(actor+0x574);
    }
    return 0;
}

typedef struct {
    gh_enemy_ems *enemies;
    gh_enemy_full_retirement retirement;
    gh_enemy_retire_bindings bindings;
    unsigned invokes,finalizes;
    int reject_finalize;
} enemy_trans_fixture;
static gh_object_step_status enemy_trans_resolve(void *p,uint32_t handle,
    gh_title_player_view *actor,uint32_t *frontier)
{
    enemy_trans_fixture *fixture=p;
    gh_game_title_player *enemy=gh_enemy_ems_lookup(fixture->enemies,handle);
    if(!enemy){*frontier=0x30f69c;return GH_OBJSTEP_POOLS;}
    *actor=enemy->view;
    return GH_OBJSTEP_OK;
}
static gh_object_step_status unused_enemy_move(void *context,const gh_object_move_request *r,
    const gh_boot_work *work,uint32_t *frontier)
{
    (void)context;(void)r;(void)work;(void)frontier;
    return GH_OBJSTEP_ARGUMENT;
}
static gh_object_step_status enemy_trans_invoke(void *p,const gh_object_trans_request *r,
    const gh_boot_work *work,uint32_t *frontier)
{
    enemy_trans_fixture *fixture=p;
    (void)work;
    ++fixture->invokes;
    if(r->kind!=GH_OBJECT_TRANS_DESTROY||r->argument!=3||r->this_delta||
       !((r->original_vtable==0x4479c8&&r->original_entry==0x202058)||
         (r->original_vtable==0x448ca0&&r->original_entry==0x284a90)))
        return GH_OBJSTEP_ARGUMENT;
    gh_actor_motion_status status=gh_enemy_ems_destroy_detached_mode3(fixture->enemies,
        &fixture->retirement,r->handle,&r->actor,&fixture->bindings,frontier);
    return !status?GH_OBJSTEP_OK:status==GH_ACTOR_MOTION_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE;
}
static gh_object_step_status enemy_trans_erase(void *p,const gh_object_trans_request *r,
    const void *owner,int *handled,uint32_t *frontier)
{
    enemy_trans_fixture *fixture=p;
    ++fixture->finalizes;
    gh_actor_motion_status status=gh_enemy_ems_finish_detached_mode3(fixture->enemies,
        &fixture->retirement,r->handle,fixture->reject_finalize?fixture:owner,frontier);
    fixture->reject_finalize=0;
    if(status)return GH_OBJSTEP_POOLS;
    *handled=1;
    return GH_OBJSTEP_OK;
}


static gh_object_step_status devil_retire_resolve(void *opaque,uint32_t handle,gh_title_player_view *out,uint32_t *frontier)
{
 enemy_trans_fixture *f=opaque;gh_enemy_ems_live live;
 if(gh_enemy_ems_live_at(f->enemies,handle,&live)||!live.actor){*frontier=0x30f69c;return GH_OBJSTEP_POOLS;}
 *out=live.actor->view;return GH_OBJSTEP_OK;
}
typedef struct {
 const gh_enemy_ems_live *live;
 unsigned attempts,completed;
} devil_opening_sound_fixture;
static gh_actor_motion_status devil_opening_sound(void *opaque,const gh_motion_sound_request *cue,uint32_t *handle,uint32_t *pc)
{
 devil_opening_sound_fixture *f=opaque;
 if(!cue->actor||cue->actor->bytes!=f->live->actor->view.bytes||cue->model!=f->live->model||cue->bank||cue->program!=0x82||
    cue->part||cue->other_actor||cue->argument7||cue->argument8){
  fprintf(stderr,"Devil4B cue actor%u model%u bank%d program%X part%u other%u args%u/%u\n",
    cue->actor==&f->live->actor->view,cue->model==f->live->model,cue->bank,(unsigned)(uint16_t)cue->program,
    cue->part!=NULL,cue->other_actor!=NULL,cue->argument7,cue->argument8);
  return GH_ACTOR_MOTION_ARGUMENT;
 }
 if(!f->attempts++){*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 ++f->completed;*handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
}
static int check_devil_grab_opening(gh_enemy_ems *owner,const gh_enemy_ems_live *live,
 const gh_effect_create_bindings *effects,const gh_enemy_actor_bindings *b,
 const gh_title_player_view *player,const gh_scene_nearcheck *navigation,const void *elf,size_t elf_size)
{
 CHECK(live->devil&&live->devil_entry&&live->devil_motion&&live->physical_row==64&&
   !live->enemy202&&live->model->root.bytes==live->actor->view.bytes);
 gh_actor_motion *motion=live->devil_motion;gh_game_init_state *init=b->entry.init;
 uint8_t *raw=live->actor->view.bytes,*p=player->bytes,*save=(uint8_t *)b->entry.save.bytes;
 const uint8_t *resource=live->devil_entry->resource.bytes;
 CHECK(resource&&live->devil_entry->resource.file_extent>0x127340&&
   word(resource+0x1d90)==0x124ec0&&word(resource+0x1d94)==0x127300&&word(resource+0x1d98)==0x127340);
 /* The real EM20 opening has precisely one frame15 CORE82 sound and no
  * effect records. Neither the rank5 alternate nor a replacement cue applies. */
 CHECK(resource[0x127318]==1&&resource[0x127319]==1&&death_half(resource+0x12730e)==1&&
   !death_half(resource+0x127316)&&death_half(resource+0x127314)==0x3c&&
   !memcmp(resource+0x127320,(uint8_t[]){15,0,0x82,0,0,0,0,0,0,0,0,0},12));
 const uint32_t cooldown=word(p+0x54c);uint16_t heat;memcpy(&heat,save+0x1c,2);
 memcpy(p+0x54c,&(float){30.0f},4);memset(save+0x1c,0,2);
 memcpy(raw+0x2f4,&(uint32_t){0x4b00},4);raw[0x17c3]=0;
 const gh_game_mt random=init->random;const int rounding=fegetround();
 const gh_motion_sound_consumer saved_sound=motion->b.sound;void *saved_context=motion->b.sound_context;
 const gh_motion_effect_consumer saved_release=motion->b.effect;void *saved_release_context=motion->b.context;
 original_motion_release_fixture release={effects,&live->devil_entry->object.view,2,0,0};
 motion->b.effect=original_motion_release;motion->b.context=&release;
 devil_opening_sound_fixture sound={.live=live};motion->b.sound=devil_opening_sound;motion->b.sound_context=&sound;
 gh_game_pl_camera camera={0};gh_game_devil_camera devil_camera={0};
 CHECK(init->active_camera&&!gh_game_camera_construct_pl_00139bc8(&camera,init->active_camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 gh_object_opacity_environment opacity={init,&camera,player,1};
 unsigned successes=0,pauses=0;uint32_t pc=0;
 unsigned release_pauses=0;
 for(unsigned attempt=0;attempt<32&&successes<18;++attempt){
  const gh_actor_motion_status status=gh_enemy_ems_devil_step_00208be0(owner,live->devil_entry->handle,
    &devil_camera,NULL,&opacity,navigation,effects,player,elf,elf_size,&pc);
  if(status){
   if(pc==0x306200){
    CHECK(status==GH_ACTOR_MOTION_CALLEE&&release_pauses<2&&!release.completed&&!successes&&
      !memcmp(&random,&init->random,sizeof(random)));
    ++release_pauses;continue;
   }
   fprintf(stderr,"Devil4B opening attempt%u status%d pc%08X state%08X sample%08X sound%u/%u\n",
     attempt,status,pc,word(raw+0x2f4),word(raw+0x430),sound.attempts,sound.completed);
   CHECK(status==GH_ACTOR_MOTION_CALLEE&&pc==0x2cba48&&sound.attempts==1&&!sound.completed&&!pauses);
   ++pauses;
  }else{
   ++successes;
   CHECK(!pc&&word(raw+0x2f4)==0x00014b00&&motion->motion.offset==0x124ec0&&
     motion->sequence_valid&&motion->sequence_offset==0x127300&&!death_half(raw+0x3ae));
   if(successes==1)CHECK(word(raw+0x5f0)==17&&!word(raw+0x5f4));
  }
  CHECK(fegetround()==rounding&&!memcmp(&random,&init->random,sizeof(random)));
 }
 CHECK(successes==18&&pauses==1&&sound.attempts==2&&sound.completed==1);
 CHECK(release_pauses==2&&release.completed&&release.attempts==release.completed+2&&death_half(raw+0x570)==0xffff);
 motion->b.sound=saved_sound;motion->b.sound_context=saved_context;
 motion->b.effect=saved_release;motion->b.context=saved_release_context;
 memcpy(p+0x54c,&cooldown,4);memcpy(save+0x1c,&heat,2);
 puts("PASS real EM20 234D30 opening, exact row/empty effect table, original CORE82 sound retry and unchanged MT");
 return 0;
}
typedef struct {const gh_enemy_ems_live *live;unsigned attempts[3],completed;} devil_hold_sound_fixture;
static gh_actor_motion_status devil_hold_sound(void *opaque,const gh_motion_sound_request *cue,uint32_t *handle,uint32_t *pc)
{
 devil_hold_sound_fixture *f=opaque;static const int16_t banks[]={0,1,0},programs[]={0xc,4,0x1d};
 const unsigned i=f->completed;
 if(i>=3||!cue->actor||cue->actor->bytes!=f->live->actor->view.bytes||cue->model!=f->live->model||
    cue->bank!=banks[i]||cue->program!=programs[i]||cue->part||cue->other_actor||cue->argument7||cue->argument8)
  return GH_ACTOR_MOTION_ARGUMENT;
 if(!f->attempts[i]++){*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 ++f->completed;*handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
}
static int check_devil_grab_hold(gh_enemy_ems *owner,const gh_enemy_ems_live *live,
 const gh_effect_create_bindings *effects,const gh_enemy_actor_bindings *b,
 const gh_title_player_view *player,const gh_scene_nearcheck *navigation,const void *elf,size_t elf_size)
{
 gh_actor_motion *motion=live->devil_motion;gh_game_init_state *init=b->entry.init;
 const uint8_t *resource=live->devil_entry->resource.bytes;uint8_t *raw=live->actor->view.bytes,*p=player->bytes;
 CHECK(word(resource+0x1d98)==0x127340&&word(resource+0x1d9c)==0x129d40&&
   !memcmp(resource+0x127340,"mtb3",4)&&death_half(resource+0x129d4e)==3&&
   !death_half(resource+0x129d56)&&death_half(resource+0x129d54)==0x44);
 const uint32_t cooldown=word(p+0x54c);uint8_t saved_delta[12];memcpy(saved_delta,p+0x550,12);
 memcpy(p+0x54c,&(float){30},4);memcpy(p+0x550,(float[]){.125f,0,-.0625f},12);
 memcpy(raw+0x2f4,&(uint32_t){0x5000},4);
 const gh_motion_sound_consumer saved_sound=motion->b.sound;void *saved_context=motion->b.sound_context;
 const gh_motion_effect_consumer saved_release=motion->b.effect;void *saved_release_context=motion->b.context;
 CHECK(!original_devil_previous_sequence(motion,effects));
 original_motion_release_fixture release={effects,&live->devil_entry->object.view,2,0,0};
 motion->b.effect=original_motion_release;motion->b.context=&release;
 devil_hold_sound_fixture sound={.live=live};motion->b.sound=devil_hold_sound;motion->b.sound_context=&sound;
 gh_game_pl_camera camera={0};gh_game_devil_camera devil_camera={0};
 CHECK(init->active_camera&&!gh_game_camera_construct_pl_00139bc8(&camera,init->active_camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 gh_object_opacity_environment opacity={init,&camera,player,1};
 const gh_game_mt random=init->random;const uint32_t hp=word(raw+0x548),player_hp=word(p+0x548);
 const int rounding=fegetround();unsigned ticks=0,pauses=0,release_pauses=0;int pending=0;uint16_t retained=0;uint32_t sample=0,pc=0;
 for(unsigned attempt=0;attempt<160&&death_half(raw+0x2f4)==0x5000;++attempt){
  const gh_actor_motion_status status=gh_enemy_ems_devil_step_00208be0(owner,live->devil_entry->handle,
    &devil_camera,NULL,&opacity,navigation,effects,player,elf,elf_size,&pc);
  if(status){
   if(pc==0x306200){
    CHECK(status==GH_ACTOR_MOTION_CALLEE&&release_pauses<2&&!release.completed&&!ticks&&
      !sound.completed&&word(raw+0x548)==hp&&!memcmp(&random,&init->random,sizeof(random)));
    ++release_pauses;continue;
   }
   fprintf(stderr,"Devil50 hold attempt%u status%d pc%08X state%08X sample%08X cues%u\n",
      attempt,status,pc,word(raw+0x2f4),word(raw+0x430),sound.completed);
   if(pc!=0x2cba48)fprintf(stderr,"Devil50 model pc%08X detail%u root scales %08X/%08X/%08X flags%08X\n",
     live->model->frontier,live->model->detail,word(raw+0x120),word(raw+0x124),word(raw+0x128),word(raw+0x250));
   if(pc!=0x2cba48){
    fprintf(stderr,"Devil50 motion pc%08X detail%u step%u\n",motion->frontier,motion->detail,motion->step_stage);
    for(unsigned i=0;i<live->model->part_count;++i){
     const gh_actor_part *part=live->model->parts+i;
     const uint8_t *parent=part->parent_is_model?raw:live->model->parts[part->parent].bytes;
     if(!word(parent+0x120)||!word(parent+0x124)||!word(parent+0x128))
      fprintf(stderr,"Devil50 part%u parent%d flags%08X parent scales%08X/%08X/%08X local%08X/%08X/%08X\n",
       i,part->parent,word(part->bytes+0x154),word(parent+0x120),word(parent+0x124),word(parent+0x128),
       word(part->bytes+0x110),word(part->bytes+0x114),word(part->bytes+0x118));
    }
   }
   CHECK(status==GH_ACTOR_MOTION_CALLEE&&pc==0x2cba48&&!pending&&pauses<3);
   pending=1;++pauses;retained=death_half(raw+0x56e);sample=word(raw+0x430);
  }else{
   if(pending){
    float paused_frame;memcpy(&paused_frame,&sample,4);const float next_frame=paused_frame+1;
    uint32_t next_sample;memcpy(&next_sample,&next_frame,4);
    if(death_half(raw+0x56e)!=retained||word(raw+0x430)!=next_sample)
     fprintf(stderr,"Devil50 retry remaining%u/%u sample%08X/%08X ticks%u\n",death_half(raw+0x56e),retained,word(raw+0x430),sample,ticks);
    CHECK(death_half(raw+0x56e)==retained&&word(raw+0x430)==next_sample);
   }
   pending=0;++ticks;
   CHECK(!pc&&motion->motion.offset==0x127340&&motion->sequence_offset==0x129d40&&
     !death_half(raw+0x3ae)&&(word(raw+0x250)&0x40000u));
   CHECK(death_half(raw+0x56e)==(ticks<15?15-ticks:0));
  }
  CHECK(word(raw+0x548)==hp&&word(p+0x548)==player_hp&&fegetround()==rounding&&
    !memcmp(&random,&init->random,sizeof(random)));
 }
 CHECK(!pending&&ticks>=33&&pauses==3&&sound.completed==3&&sound.attempts[0]==2&&sound.attempts[1]==2&&
   sound.attempts[2]==2&&word(raw+0x2f4)==0x6c00&&!death_half(raw+0x56e));
 CHECK(release_pauses==2&&release.completed==1&&release.attempts==3&&death_half(raw+0x570)==0xffff);
 motion->b.sound=saved_sound;motion->b.sound_context=saved_context;
 motion->b.effect=saved_release;motion->b.context=saved_release_context;
 memcpy(p+0x54c,&cooldown,4);memcpy(p+0x550,saved_delta,12);
 puts("PASS real EM20 236C60 hold, native motion through6C, three sound retries, 15 follow deltas and unchanged HP/MT");
 return 0;
}
static int check_devil_manager_retirement(gh_disc *disc,gh_enemy_ems *owner,const gh_enemy_actor *parent,const gh_enemy_request *request,
 const gh_effect_create_bindings *effects,const gh_enemy_actor_bindings *b,gh_se_voice_engine *voices,gh_sound_control *control,
 const void *elf,size_t elf_size,gh_heap *heap,const gh_title_player_view *player,const gh_scene_nearcheck *navigation,const gh_enemy_actor *other_parent)
{
 gh_game_init_state *init=b->entry.init;const uint32_t count=word(init->enemies+0x508),solids=b->solids->unit_count;
 ems_devil_fixture spawn={.ems=owner,.effect=effects};uint32_t pc;
 CHECK(ems_devil_spawn(&spawn,parent,request,&pc)==GH_ACTOR_MOTION_CALLEE&&pc==0x2cba48);
 CHECK(!ems_devil_spawn(&spawn,parent,request,&pc)&&spawn.calls==2);
 unsigned slot=0;while(slot<64&&init->enemy_last!=init->enemies+20*slot)++slot;CHECK(slot<64);
 gh_game_title_player *actor=init->enemy_actors[slot];uint32_t handle;gh_enemy_ems_live live;
 CHECK(actor&&!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&handle&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.devil);
 /* Two registered parents retain independent children and retry identities. */
 CHECK(other_parent && other_parent != parent);
 gh_enemy_request other_request = *request;
 memcpy(other_request.position_xyz, other_parent->entry.object.view.alias_f0, 12);
 other_request.yaw_bits = word(other_parent->entry.object.view.bytes + 0x104);
 ems_devil_fixture other_spawn = {.ems = owner, .effect = effects};
 const unsigned first_solids = b->solids->unit_count;
 CHECK(ems_devil_spawn(&other_spawn, other_parent, &other_request, &pc) == GH_ACTOR_MOTION_CALLEE &&
       pc == 0x2cba48);
 CHECK(!ems_devil_spawn(&other_spawn, other_parent, &other_request, &pc) && other_spawn.calls == 2);
 unsigned other_slot = 0;
 while (other_slot < 64 && init->enemy_last != init->enemies + 20 * other_slot)
   ++other_slot;
 CHECK(other_slot < 64);
 gh_game_title_player *other_actor = init->enemy_actors[other_slot];
 uint32_t other_handle = 0;
 gh_enemy_ems_live other_live;
 CHECK(other_actor && other_actor != actor &&
       !gh_enemy_ems_handle_for_actor(owner, other_actor, &other_handle) && other_handle &&
       other_handle != handle && gh_enemy_ems_lookup(owner, handle) == actor &&
       gh_enemy_ems_lookup(owner, other_handle) == other_actor &&
       !gh_enemy_ems_live_at(owner, other_handle, &other_live) && other_live.devil);
 CHECK(!ems_devil_spawn(&spawn, parent, request, &pc) && spawn.calls == 2 &&
       !ems_devil_spawn(&other_spawn, other_parent, &other_request, &pc) && other_spawn.calls == 2 &&
       gh_enemy_ems_lookup(owner, handle) == actor &&
       gh_enemy_ems_lookup(owner, other_handle) == other_actor);
 /* Same address with a different payload cannot resume either child. */
 other_request.yaw_bits ^= 1;
 CHECK(ems_devil_spawn(&other_spawn, other_parent, &other_request, &pc) == GH_ACTOR_MOTION_BUSY);
 other_request.yaw_bits ^= 1;
 CHECK(!ems_devil_spawn(&other_spawn, other_parent, &other_request, &pc) && other_spawn.calls == 2 &&
       gh_enemy_ems_lookup(owner, handle) == actor &&
       gh_enemy_ems_lookup(owner, other_handle) == other_actor);
 const unsigned other_solids = b->solids->unit_count - first_solids;
 gh_enemy_actor_bindings take_bindings=*b;take_bindings.spawn_effect=effects;
 CHECK(!check_registered_transform_player_take(disc,owner,&live,&take_bindings,elf,elf_size));
 const unsigned parts=live.model->parts_allocated,nodes=live.model->script.mesh_count;
 CHECK(!check_devil_grab_opening(owner,&live,effects,b,player,navigation,elf,elf_size));
 CHECK(!check_devil_grab_hold(owner,&live,effects,b,player,navigation,elf,elf_size));
 uint8_t *raw=actor->view.bytes;memcpy(raw+0x2f4,&(uint32_t){0x0202},4);memset(raw+0x54a,0,2);
 gh_effect_release_bindings release=effects->storage;
 release.actor_match=gh_effect_create_actor_match;release.context=release.effects;
 /* The other live child still emits a trail during the first child's fade. */
 CHECK(!gh_effect_create_bind_trail_pools(release.effects,b->entry.pools));
 CHECK(!release_held_effect(&release,&actor->view,1,2,&pc));
 gh_effects_frame_globals globals={0};gh_game_scene_aux profile={0};uint32_t clock=0;
 CHECK(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size));
 const gh_effects_frame_bindings update={.storage=effects->storage,.work=effects->work,.init=init,.current_player=player,
   .globals=&globals,.profile=&profile,.clock=stamp19_effect_clock,.clock_context=&clock,.atan_coeff=effects->atan_coeff,
   .policy=GH_STATIC_BINARY32_REFERENCE,.actors=b->actors};
 int borrowed=1;
 for(unsigned i=0;i<8&&borrowed;++i){
  gh_game_effects_frame frame={0};const gh_effect_status fx=gh_game_effects_frame_update_0030f228(&frame,&update);
  if(fx)fprintf(stderr,"Devil retire FX status%d pc%08X\n",fx,frame.frontier);
  CHECK(!fx&&!gh_effect_create_actor_has_live_refs(effects->storage.effects,&actor->view,&borrowed));
 }
 CHECK(!borrowed);
 gh_enemy_manager_remove remove={0};int removed;
 gh_actor_motion_status status=gh_enemy_ems_remove_00290770(owner,&remove,handle,voices,&removed,&pc);
 if(status)fprintf(stderr,"Devil remove status%d pc%08X stage%u\n",status,pc,remove.stage);
 CHECK(!status && removed && word(init->enemies + 0x508) == count + 1 &&
       (word(raw + 0x250) & 0x80000000u) && raw[0x614] == 1);
 CHECK(!gh_enemy_ems_remove_00290770(owner, &remove, handle, voices, &removed, &pc) && removed &&
       word(init->enemies + 0x508) == count + 1);
 CHECK(!gh_enemy_ems_live_at(owner, handle, &live) && live.actor == actor && live.devil &&
       live.model->root.bytes == raw && gh_enemy_ems_lookup(owner, other_handle) == other_actor);
 gh_scene_dynamic_owner dynamic={0};CHECK(!gh_scene_dynamic_bind(&dynamic,b->actors,heap));
 gh_object_sound_binding sound={.control=control,.voices=voices};
 enemy_trans_fixture fixture={.enemies=owner,.reject_finalize=1,.bindings={.effects=effects->storage.effects,.dynamic=&dynamic,
   .release_effect=release_held_effect,.effect_context=&release,.voices=voices,.release_sound_slot=gh_sound_object_slot_release_002cb340,.sound_context=&sound}};
 gh_game_object_step step={0};CHECK(!gh_game_object_step_construct_002c53a8(&step,init));
 const gh_object_move_bindings resolve={.resolve=devil_retire_resolve,.invoke=unused_enemy_move,.context=&fixture,.elf=elf,.elf_bytes=elf_size};
 const gh_object_trans_bindings trans={.invoke=enemy_trans_invoke,.erase=enemy_trans_erase,.context=&fixture};
 CHECK(!gh_game_object_step_bind_live(&step,&resolve)&&!gh_game_object_step_bind_trans(&step,&trans));
 const unsigned before_parts=b->entry.pools->blocks[0].used_count,before_nodes=b->entry.pools->blocks[1].used_count;int erased;
 for(unsigned i=0;i<2;++i)CHECK(!gh_object_live_trans_one_0030f650(&step,b->entry.pools,b->entry.work,handle,&erased,&pc)&&!erased&&!fixture.invokes);
 gh_object_step_status moved=gh_object_live_trans_one_0030f650(&step,b->entry.pools,b->entry.work,handle,&erased,&pc);
 if(moved!=GH_OBJSTEP_POOLS||pc!=0x30f7d0)fprintf(stderr,"Devil mode3 status%d pc%08X phase%u retire%u dtor%u\n",moved,pc,step.trans_live_phase,fixture.retirement.stage,fixture.retirement.destructor.stage);
 CHECK(moved==GH_OBJSTEP_POOLS&&pc==0x30f7d0&&!erased&&fixture.invokes==1&&fixture.retirement.stage==6);
 CHECK(!gh_object_live_trans_one_0030f650(&step, b->entry.pools, b->entry.work, handle, &erased, &pc) &&
       erased && fixture.invokes == 1 && fixture.finalizes == 2 && fixture.retirement.stage == 7 &&
       b->entry.pools->blocks[0].used_count == before_parts - parts &&
       b->entry.pools->blocks[1].used_count == before_nodes - nodes &&
       b->solids->unit_count == solids + other_solids && word(init->enemies + 0x508) == count + 1);
 CHECK(!gh_enemy_ems_live_at(owner, handle, &live) && !live.actor && !gh_scene_dynamic_release(&dynamic) &&
       gh_enemy_ems_lookup(owner, other_handle) == other_actor &&
       !gh_enemy_ems_live_at(owner, other_handle, &other_live) && other_live.actor == other_actor);
 gh_effect_create_forget_on_owner_destroy(effects->storage.effects);
 CHECK(!gh_enemy_ems_abort_devil_native(owner, &pc) && !gh_enemy_ems_lookup(owner, other_handle) &&
       word(init->enemies + 0x508) == count && b->solids->unit_count == solids);
 puts("PASS real EM20 manager-unlinked owner, native Trans mode3, wrong-owner finalize retry and single resource retirement");
 return 0;
}

static uint32_t stamp19_effect_clock(void *p)
{
    uint32_t *clock=p;
    return (*clock)++;
}

static int retire_stamp19_trans(gh_enemy_ems *owner,const gh_enemy_ems_live *live,uint32_t handle,
    const gh_effect_create_bindings *effects,const gh_title_player_view *player,gh_game_init_state *init,
    gh_game_scene_tables *actors,const void *elf,size_t elf_size,gh_room_pools *pools,gh_heap *heap)
{
    gh_effects_frame_globals globals={0};
    gh_game_scene_aux profile={0};
    gh_game_effects_frame frame={0};
    uint32_t clock=0,frontier=0;
    CHECK(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size));
    const gh_effects_frame_bindings update={.storage=effects->storage,.work=effects->work,.init=init,
        .current_player=player,.globals=&globals,.profile=&profile,.clock=stamp19_effect_clock,
        .clock_context=&clock,.atan_coeff=effects->atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.actors=actors};
    int borrowed=0;
    CHECK(!gh_effect_create_actor_has_live_refs(effects->storage.effects,&live->actor->view,&borrowed)&&borrowed);
    gh_scene_dynamic_owner dynamic={0};
    CHECK(!gh_scene_dynamic_bind(&dynamic,actors,heap));
    death_effect_trace trace={0};
    CHECK(!expected_death_effects(&trace,&live->enemy202->motion.motion));
    enemy_trans_fixture fixture={.enemies=owner,.bindings={.effects=effects->storage.effects,.dynamic=&dynamic,
        .release_effect=record_death_effect,.effect_context=&trace}};
    gh_game_object_step trans={0};
    const gh_object_move_bindings resolve={.resolve=enemy_trans_resolve,.invoke=unused_enemy_move,
        .context=&fixture,.elf=elf,.elf_bytes=elf_size};
    const gh_object_trans_bindings callbacks={.invoke=enemy_trans_invoke,.context=&fixture,.erase=enemy_trans_erase};
    CHECK(!gh_game_object_step_construct_002c53a8(&trans,init)&&
          !gh_game_object_step_bind_live(&trans,&resolve)&&!gh_game_object_step_bind_trans(&trans,&callbacks));
    const uint32_t primary=pools->vectors[0].count,secondary=pools->vectors[3].count;
    const uint32_t parts=pools->blocks[0].used_count-live->model->parts_allocated;
    const uint32_t nodes=pools->blocks[1].used_count-live->model->script.mesh_count;
    int erased=0;
    for(unsigned i=0;i<3;++i){
        gh_effect_status status=gh_game_effects_frame_update_0030f228(&frame,&update);
        if(status){
            fprintf(stderr,"stamp19 fx retire frame%u status%u pc%08x slot%u stage%u\n",i,status,frame.frontier,frame.emitter_index,frame.emitter_stage);
            if(frame.emitter.payload)fprintf(stderr,"blocked emitter bank%u index%u actor%d flags%08x\n",
                frame.emitter.payload[0x18c],frame.emitter.payload[0x18e],
                frame.emitter.actor!=NULL,word(frame.emitter.payload+0x114));
            const gh_effect_emitter_view *v=&frame.emitter;
            fprintf(stderr,"detail selector%u model%u part%u kind%04x dep%04x stamp%04x fields%u,%u,%u config%u sizes%zu,%zu\n",
                v->selector==v->actor,v->model&&v->model->root.bytes==v->actor->bytes,
                v->model&&v->part==v->model->parts,death_half(v->actor->bytes+0x2fe),
                word(v->actor->bytes+0x564),death_half(v->actor->bytes+0x640),v->record.bytes[0xbe],
                v->record.bytes[0x128],v->record.bytes[0x136],v->payload[0x1ec],v->record.size,v->payload_size);
        }
        CHECK(!status);
        gh_object_step_status destroy=gh_object_live_trans_one_0030f650(&trans,pools,effects->work,handle,&erased,&frontier);
        if(destroy)fprintf(stderr,"stamp19 Trans retire frame%u status%u pc%08x\n",i,destroy,frontier);
        CHECK(!destroy&&erased==(i==2));
    }
    CHECK(!gh_enemy_ems_lookup(owner,handle)&&trace.visited==trace.total&&
        pools->vectors[0].count==primary-1&&pools->vectors[3].count==secondary-1&&
        pools->blocks[0].used_count==parts&&pools->blocks[1].used_count==nodes);
    CHECK(!gh_scene_dynamic_release(&dynamic));
    puts("PASS stamp19 original 58:02 expiry, ordinary Trans mode3 and physical owner retirement");
    return 0;
}

static int check_enemy_destructors(gh_enemy_ems *owner,gh_game_init_state *init,
    gh_game_collision_solids *solids,gh_room_pools *pools,gh_game_effects *effects,
    gh_scene_dynamic_owner *dynamic,gh_room_state *room,gh_game_objects *room_objects,
    const uint8_t *elf,size_t elf_size,gh_boot_work *work,uint32_t standard,uint32_t heavy)
{
    gh_audio_registry *registry;
    gh_se_voice_engine *voices;
    gh_se_mix mix;
    unsigned output_identity=0;
    CHECK(!gh_audio_registry_create(&registry) &&
          !gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE) &&
          !gh_se_voice_create(registry,(gh_audio_output *)&output_identity,&mix,&voices));
    const uint32_t handles[]={standard,heavy};
    const uint32_t before=solids->unit_count;
    unsigned release_calls=0;
    for(unsigned i=0;i<2;i++){
        gh_enemy_ems_live live;
        CHECK(!gh_enemy_ems_live_at(owner,handles[i],&live)&&live.actor&&live.model);
        gh_actor_motion *motion=i?&live.enemy2a2->prefix.motion:&live.enemy202->motion.motion;
        if(!i){
            const uint8_t *row=motion->b.resource+0x144;
            CHECK(word(row)==0x198c00&&word(row+4)==0x19a380);
            gh_actor_motion_call change={0};
            CHECK(!gh_actor_motion_call_open_parameters_002a8578(&change,motion,&motion->b,
                word(row),word(row+4),0,0,0,0));
            CHECK(!gh_actor_motion_call_step_002a8578(&change)&&motion->sequence_valid&&
                  motion->sequence_offset==0x19a380);
        }
        gh_enemy_manager_remove remove={0};
        uint32_t frontier=0;
        const uint32_t count=word(init->enemies+0x508);
        const uint32_t kind_count=word(init->enemies+0x50c);
        const uint32_t resource_kind=i?0x2a2:0x202;
        gh_object_view resource_before,resource_after;
        CHECK(!gh_game_objects_find(room_objects,resource_kind,&resource_before)&&
              resource_before.use_count<0);
        const unsigned stamp=death_half(live.actor->view.bytes+0x640);
        uint8_t *record=NULL;
        for(unsigned j=0;j<room->active[8];j++)
            if(room->active[12+j*24+0x13]==stamp){record=room->active+12+j*24;break;}
        CHECK(record);
        if(i)memset(live.actor->view.bytes+0x54a,0,2); /* Controlled dead-HP branch. */
        int16_t original_hp;
        memcpy(&original_hp,live.actor->view.bytes+0x54a,2);
        const int16_t retained_hp=original_hp>0?original_hp:1;
        memset(record+0x16,0xa5,2);
        int found=0;
        CHECK(!gh_enemy_ems_remove_00290770(owner,&remove,handles[i],voices,&found,&frontier)&&
              found&&!frontier&&word(init->enemies+0x508)==count-1&&
              word(init->enemies+0x50c)==kind_count&&
              death_half(record+0x16)==(uint16_t)retained_hp&&
              solids->unit_count==before-i-1&&gh_enemy_ems_lookup(owner,handles[i])==live.actor);
        gh_game_title_player *manager_actor=NULL;
        CHECK(!gh_enemy_manager_get_00290868(init,(uint8_t)stamp,&manager_actor)&&!manager_actor);
        gh_enemy_manager_remove missing={0};
        CHECK(!gh_enemy_ems_remove_00290770(owner,&missing,handles[i],voices,&found,&frontier)&&
              !found&&word(init->enemies+0x508)==count-1);
        uint8_t *bytes=live.actor->view.bytes;
        death_effect_trace trace={0};
        CHECK(!expected_death_effects(&trace,motion));
        enemy_trans_fixture fixture={.enemies=owner,.bindings={.effects=effects,.dynamic=dynamic,
            .release_effect=record_death_effect,.effect_context=&trace}};
        gh_game_object_step trans={0};
        const gh_object_move_bindings resolve={.resolve=enemy_trans_resolve,.invoke=unused_enemy_move,.context=&fixture,
            .elf=elf,.elf_bytes=elf_size};
        const gh_object_trans_bindings callbacks={.invoke=enemy_trans_invoke,.context=&fixture,
            .erase=enemy_trans_erase};
        CHECK(!gh_game_object_step_construct_002c53a8(&trans,init)&&
              !gh_game_object_step_bind_live(&trans,&resolve)&&!gh_game_object_step_bind_trans(&trans,&callbacks));
        const uint32_t primary=pools->vectors[0].count,secondary=pools->vectors[3].count;
        const uint32_t parts=live.model->parts_allocated,nodes=live.model->script.mesh_count;
        const uint32_t before_parts=pools->blocks[0].used_count,before_nodes=pools->blocks[1].used_count;
        int erased=-1;
        CHECK((word(bytes+0x250)&0xe0000000u)==0x80000000u);
        CHECK(!gh_object_live_trans_one_0030f650(&trans,pools,work,handles[i],&erased,&frontier)&&!erased&&
              (word(bytes+0x250)&0xe0000000u)==0xc0000000u&&!fixture.invokes&&!fixture.finalizes);
        CHECK(!gh_object_live_trans_one_0030f650(&trans,pools,work,handles[i],&erased,&frontier)&&!erased&&
              (word(bytes+0x250)&0xe0000000u)==0xe0000000u&&!fixture.invokes&&!fixture.finalizes);
        if(trace.total){
            trace.reject_once=1;
            CHECK(gh_object_live_trans_one_0030f650(&trans,pools,work,handles[i],&erased,&frontier)==
                  GH_OBJSTEP_UNSUPPORTED&&frontier==0x306200&&fixture.retirement.stage==1&&!trace.visited&&
                  !fixture.finalizes&&!erased&&pools->vectors[0].count==primary&&pools->vectors[3].count==secondary-1);
        }
        fixture.reject_finalize=1;
        CHECK(gh_object_live_trans_one_0030f650(&trans,pools,work,handles[i],&erased,&frontier)==
              GH_OBJSTEP_POOLS&&frontier==0x30f7d0&&trans.trans_live_phase==5&&!erased&&
              fixture.retirement.stage==6&&fixture.finalizes==1&&pools->vectors[0].count==primary);
        const unsigned invoke_count=fixture.invokes;
        CHECK(!gh_object_live_trans_one_0030f650(&trans,pools,work,handles[i],&erased,&frontier)&&
              !frontier&&erased&&fixture.finalizes==2&&fixture.invokes==invoke_count&&
              fixture.retirement.stage==7&&trace.visited==trace.total&&
              pools->vectors[0].count==primary-1&&pools->vectors[3].count==secondary-1&&
              pools->blocks[0].used_count==before_parts-parts&&pools->blocks[1].used_count==before_nodes-nodes&&
              !gh_enemy_ems_lookup(owner,handles[i])&&word(init->enemies+0x508)==count-1);
        CHECK(!gh_game_objects_find(room_objects,resource_kind,&resource_after)&&
              resource_after.bytes==resource_before.bytes&&resource_after.state==3&&
              resource_after.use_count==resource_before.use_count);
        printf("PASS actual EMS descriptor %08x via ordinary Trans mode3, with resume\n",
            fixture.retirement.destructor.entry);
        release_calls+=trace.total;
    }
    CHECK(release_calls>0);
    gh_se_voice_destroy(voices);
    gh_audio_registry_destroy(registry);
    puts("PASS actual R100 0202/02A2 manager unlink and complete mode3 physical retirement");
    return 0;
}

#include "registered_unarmed_take_fixture.inc"
#include "registered_transform_take_fixture.inc"
#include "registered_md0_mirror_fixture.inc"
#include "registered_transform_motion_fixture.inc"

static int verify_registered_em00_recoil_resource(gh_enemy_ems_live *live)
{
    gh_actor_motion *motion=&live->enemy202->motion.motion;
    gh_enemy_entry *entry=&live->enemy202->entry;
    uint8_t *p=live->actor->view.bytes;
    const size_t size=live->actor->view.size;
    uint8_t *original=malloc(size);
    CHECK(original&&entry->request.dependency_kind==0x200&&motion->b.model==live->model);
    memcpy(original,p,size);
    memcpy(p+0x2f4,&(uint32_t){0x0301},4);
    memcpy(p+0x17b4,&(uint32_t){80},4);
    memset(p+0x54a,0,2);
    CHECK(gh_actor_motion_registered_em00_recoil(&motion->b));
    gh_actor_motion saved_motion=*motion;
    const uint8_t *data=motion->b.resource;
    CHECK(!gh_motion_open_mtb3(data,motion->b.resource_bytes,word(data+0x548),&motion->motion));
    motion->bound=motion->complete=motion->sequence_valid=1;
    motion->sequence_offset=word(data+0x54c);
    CHECK(gh_actor_motion_bound_em00_recoil(motion));
    motion->sequence_offset++;
    CHECK(!gh_actor_motion_bound_em00_recoil(motion));
    memcpy(p+0x2f4,&(uint32_t){0x0102},4);
    CHECK(!gh_actor_motion_bound_em00_death(motion));
    CHECK(!gh_motion_open_mtb3(data,motion->b.resource_bytes,word(data+0x560),&motion->motion));
    motion->sequence_offset=word(data+0x564);
    CHECK(gh_actor_motion_bound_em00_death(motion));
    p[0x2f6]=1;
    CHECK(!gh_actor_motion_bound_em00_death(motion));
    CHECK(!gh_motion_open_mtb3(data,motion->b.resource_bytes,word(data+0x370),&motion->motion));
    motion->sequence_offset=word(data+0x374);
    CHECK(gh_actor_motion_bound_em00_death(motion));
    memcpy(p+0x2f4,&(uint32_t){0x0301},4);
    *motion=saved_motion;
    for(unsigned id=4;id<=8;id+=4){
        gh_effect_create_call effect={0};
        gh_title_player_view alias=live->actor->view;
        CHECK(gh_effect_create_enemy_knockdown_model_002a8608(&effect,&alias,id,live->model)==
            GH_EFFECT_UNSUPPORTED);
        CHECK(!gh_effect_create_enemy_knockdown_model_002a8608(&effect,&live->actor->view,id,live->model));
    }
    gh_actor_motion_bindings other=motion->b;
    other.resource_bytes--;
    CHECK(!gh_actor_motion_registered_em00_recoil(&other));
    other=motion->b;
    other.resource++;
    CHECK(!gh_actor_motion_registered_em00_recoil(&other));
    p[0x54a]=1;
    CHECK(!gh_actor_motion_registered_em00_recoil(&motion->b));
    p[0x54a]=0;
    p[0x2f7]=1;
    CHECK(!gh_actor_motion_registered_em00_recoil(&motion->b));
    p[0x2f7]=0;
    const uint8_t *script=live->model->script.bytes;
    live->model->script.bytes=script+1;
    CHECK(!gh_actor_motion_registered_em00_recoil(&motion->b));
    live->model->script.bytes=script;
    CHECK(gh_actor_motion_registered_em00_recoil(&motion->b));
    /* The genuine R100 MD0 owner shares the same original20-power caller
     * contract; room/stamp do not select the platform operation. */
    CHECK(entry->b.work->room==0x100);
    const uint32_t saved_behavior=word(p+0x16d0);
    memcpy(p+0x54a,&(uint16_t){33},2);
    memcpy(p+0x17b4,&(uint32_t){20},4);
    memcpy(p+0x16d0,&(uint32_t){saved_behavior|0x1000u},4);
    CHECK(gh_actor_motion_registered_em00_recoil(&motion->b));
    memcpy(p+0x17b4,&(uint32_t){21},4);
    CHECK(!gh_actor_motion_registered_em00_recoil(&motion->b));
    memcpy(p+0x17b4,&(uint32_t){20},4);
    /* A genuine bound MD0 pair survives the original per-frame behavior
     * reset in phase1, without manufacturing a fresh phase0 invocation. */
    const gh_actor_motion before_live_bound=*motion;
    CHECK(!gh_motion_open_mtb3(data,motion->b.resource_bytes,word(data+0x548),&motion->motion));
    motion->bound=motion->complete=motion->sequence_valid=1;
    motion->sequence_offset=word(data+0x54c);
    p[0x2f6]=1;
    memcpy(p+0x16d0,&(uint32_t){saved_behavior&~0x1000u},4);
    CHECK(gh_actor_motion_bound_em00_recoil(motion));
    /* The same original MD0 pair enters the existing wall continuation. */
    memcpy(p+0x2f4,&(uint32_t){0x00020401},4);
    CHECK(gh_actor_motion_registered_em00_wall_resource(&motion->b));
    CHECK(gh_actor_motion_bound_em00_wall(motion));
    memcpy(p+0x2f4,&(uint32_t){0x00000301},4);
    p[0x2f6]=0;
    CHECK(!gh_actor_motion_registered_em00_recoil(&motion->b)&&
        !gh_actor_motion_bound_em00_recoil(motion));
    *motion=before_live_bound;
    /* Restore the original death80 case as well as the caller's full bytes. */
    memset(p+0x54a,0,2);
    memcpy(p+0x17b4,&(uint32_t){80},4);
    memcpy(p+0x16d0,&saved_behavior,4);
    CHECK(gh_actor_motion_registered_em00_recoil(&motion->b));
    memcpy(p,original,size);
    free(original);
    return 0;
}

/* Real entered EM0A owner: authored candidates and typed service boundaries. */
static int verify_registered_em0a_recoil(gh_enemy_ems *owner,const gh_enemy_actor_bindings *b)
{
 gh_game_title_player *actor=NULL;uint32_t handle;gh_enemy_ems_live live={0};
 CHECK(!gh_enemy_manager_get_00290868(b->entry.init,0,&actor)&&actor&&
   !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_actor_motion *motion=&live.enemy202->motion.motion;
 uint8_t *saved=malloc(actor->view.size);CHECK(saved);memcpy(saved,actor->view.bytes,actor->view.size);
 uint8_t *p=actor->view.bytes;const gh_game_mt initial=b->entry.init->random;
 const gh_object_view resource=live.enemy202->entry.resource;
 memcpy(p+0x2f4,&(uint32_t){0x0301},4);memcpy(p+0x17b4,&(uint32_t){80},4);
 for(unsigned at=0x6e4;at<=0x6ec;at+=4)memset(p+at,0,4);
 memset(p+0x70c,0,4);memset(p+0x730,0,4);memset(p+0x738,0,4);
 for(unsigned mirror=0;mirror<2;mirror++){
  p[0x17c3]=(uint8_t)mirror;
  CHECK(gh_actor_motion_registered_em0a_recoil(&motion->b)&&
    gh_actor_motion_begin_flags(&motion->b)==(mirror?0x42u:0x40u));
  for(size_t row=0x9f8;row<=0xa20;row+=8){
   gh_motion_view clip;const size_t mt=word(resource.bytes+row),seq=word(resource.bytes+row+4);
   CHECK(!gh_motion_open_mtb3(resource.bytes,resource.file_extent,mt,&clip)&&
     !memcmp(resource.bytes+seq,"SEQ\0",4)&&
     gh_actor_motion_parameters_supported(&motion->b,mt,seq,0,row<0xa10?2:5,mirror?2:0));
  }
  for(unsigned id=4;id<=8;id+=4){gh_effect_create_call create={0};
   CHECK(gh_effect_create_enemy_knockdown_002a8608(&create,&actor->view,id)==GH_EFFECT_UNSUPPORTED);
   CHECK(!gh_effect_create_enemy_knockdown_model_002a8608(&create,&actor->view,id,live.model));}
 }
 for(unsigned bad=0;bad<9;bad++){
  const gh_actor_motion_bindings good=motion->b;const uint8_t published=live.enemy202->entry.published;
  if(bad==0)live.enemy202->entry.published=0;
  if(bad==1)motion->b.resource++;
  if(bad==2)motion->b.resource_bytes--;
  if(bad==3)live.enemy202->entry.resource.file_extent_known=0;
  if(bad==4)memcpy(p+0x6ec,&(uint32_t){1},4);
  if(bad==5)p[0x2f6]=4;
  if(bad==6)p[0x2f7]=1;
  if(bad==7)memcpy(p+0x17b4,&(uint32_t){79},4);
  if(bad==8)p[0x17c3]=2;
  CHECK(!gh_actor_motion_registered_em0a_recoil(&motion->b));
  motion->b=good;live.enemy202->entry.published=published;live.enemy202->entry.resource=resource;
  memset(p+0x6ec,0,4);p[0x2f6]=p[0x2f7]=p[0x17c3]=0;memcpy(p+0x17b4,&(uint32_t){80},4);
 }
 CHECK(!memcmp(&initial,&b->entry.init->random,sizeof(initial)));
 memcpy(p+0x2f4,&(uint32_t){0x0a01},4);memcpy(p+0x17b4,&(uint32_t){10},4);
 memset(p+0x6f0,0,4);memset(p+0x700,0,8);
 for(unsigned mirror=0;mirror<2;++mirror)for(unsigned phase=0;phase<=2;phase+=2){
  p[0x17c3]=(uint8_t)mirror;p[0x2f6]=(uint8_t)phase;
  const size_t row=phase?0xb54:0xb4c,mt=word(resource.bytes+row),seq=word(resource.bytes+row+4);
  gh_motion_view clip;
  CHECK(gh_actor_motion_registered_em0a_fall(&motion->b)&&
    !gh_motion_open_mtb3(resource.bytes,resource.file_extent,mt,&clip)&&
    !memcmp(resource.bytes+seq,"SEQ\0",4)&&
    gh_actor_motion_begin_flags(&motion->b)==(mirror?0x42u:0x40u)&&
    gh_actor_motion_parameters_supported(&motion->b,mt,seq,0,phase?0:3,mirror?2:0));
 }
 for(unsigned bad=0;bad<9;++bad){
  const gh_actor_motion_bindings good=motion->b;const uint8_t published=live.enemy202->entry.published;
  if(bad==0)live.enemy202->entry.published=0;
  if(bad==1)motion->b.resource++;
  if(bad==2)motion->b.resource_bytes--;
  if(bad==3)live.enemy202->entry.resource.file_extent_known=0;
  if(bad==4)memcpy(p+0x700,&(uint32_t){1},4);
  if(bad==5)p[0x2f6]=4;
  if(bad==6)p[0x2f7]=1;
  if(bad==7)memcpy(p+0x17b4,&(uint32_t){11},4);
  if(bad==8)p[0x17c3]=2;
  CHECK(!gh_actor_motion_registered_em0a_fall(&motion->b));
  motion->b=good;live.enemy202->entry.published=published;live.enemy202->entry.resource=resource;
  memset(p+0x700,0,4);p[0x2f6]=p[0x2f7]=p[0x17c3]=0;memcpy(p+0x17b4,&(uint32_t){10},4);
 }
 CHECK(!memcmp(&initial,&b->entry.init->random,sizeof(initial)));
 puts("PASS registered EM0A original fall B4C/B54 MTB3/SEQ, mirror0/2 blends3/0,9 owner/resource/phase rejects and unchanged MT");
 const gh_actor_motion prior_motion=*motion;
 memcpy(p+0x2f4,&(uint32_t){0x00020801},4);
 motion->bound=motion->sequence_valid=1;motion->motion.bytes=resource.bytes;
 motion->motion.offset=word(resource.bytes+0xb54);motion->sequence_offset=word(resource.bytes+0xb58);
 CHECK(gh_actor_motion_registered_em0a_fall(&motion->b));
 motion->motion.offset=word(resource.bytes+0xb4c);CHECK(!gh_actor_motion_registered_em0a_fall(&motion->b));
 motion->motion.offset=word(resource.bytes+0xb54);p[0x2f6]=3;CHECK(!gh_actor_motion_registered_em0a_fall(&motion->b));
 *motion=prior_motion;
 puts("PASS original fall0801/phase2 suffix admits retained B54 only; wrong clip and next phase stay unsupported");
 memcpy(p+0x54a,&(uint16_t){138},2);memcpy(p+0x17b4,&(uint32_t){10},4);
 for(unsigned mirror=0;mirror<2;++mirror)for(unsigned which=0;which<4;++which){
  static const size_t rows[]={0xa70,0xb04,0xb0c,0xb14};const size_t row=rows[which];
  memcpy(p+0x2f4,&(uint32_t){which?0x0d01u:0x00020801u},4);p[0x17c3]=(uint8_t)mirror;
  gh_motion_view clip;
  CHECK(gh_actor_motion_registered_em0a_recover(&motion->b)&&
    !gh_motion_open_mtb3(resource.bytes,resource.file_extent,word(resource.bytes+row),&clip)&&
    !memcmp(resource.bytes+word(resource.bytes+row+4),"SEQ\0",4)&&
    gh_actor_motion_parameters_supported(&motion->b,word(resource.bytes+row),word(resource.bytes+row+4),0,which?10:3,mirror?2:0));
 }
 /* The same original257948 rows also follow2508D8 wall recovery, whose
  * retained Take.power is80. Landing0801 remains the power10 protocol. */
 memcpy(p+0x17b4,&(uint32_t){80},4);
 for(unsigned phase=0;phase<2;++phase)for(unsigned mirror=0;mirror<2;++mirror)
  for(size_t row=0xb04;row<=0xb14;row+=8){
   memcpy(p+0x2f4,&(uint32_t){0x0d01},4);p[0x2f6]=(uint8_t)phase;p[0x17c3]=(uint8_t)mirror;
   CHECK(gh_actor_motion_registered_em0a_recover(&motion->b)&&
     gh_actor_motion_parameters_supported(&motion->b,word(resource.bytes+row),word(resource.bytes+row+4),0,10,mirror?2:0));
  }
 memcpy(p+0x2f4,&(uint32_t){0x00020801},4);
 CHECK(!gh_actor_motion_registered_em0a_recover(&motion->b));
 memcpy(p+0x17b4,&(uint32_t){10},4);
 for(unsigned bad=0;bad<5;++bad){
  memcpy(p+0x2f4,&(uint32_t){0x0d01},4);p[0x17c3]=0;
  if(bad==0)memcpy(p+0x54a,&(uint16_t){0},2);
  if(bad==1)p[0x2f6]=2;
  if(bad==2)p[0x2f7]=1;
  if(bad==3)memcpy(p+0x6f0,&(uint32_t){1},4);
  if(bad==4)memcpy(p+0x17b4,&(uint32_t){79},4);
  CHECK(!gh_actor_motion_registered_em0a_recover(&motion->b));
  memcpy(p+0x54a,&(uint16_t){138},2);memset(p+0x6f0,0,4);memcpy(p+0x17b4,&(uint32_t){10},4);
 }
 /* The caller selects840/844. The common skeleton backend consumes the
  * supplied MTB/candidate/blend independently of that AI selection. */
 memcpy(p+0x2f4,&(uint32_t){0x1300},4);memcpy(p+0x16c4,&(uint32_t){6},4);
 p[0x17c3]=1;
 const size_t walk=word(resource.bytes+0x840),walk_seq=word(resource.bytes+0x844);
 gh_motion_view walk_clip;
 CHECK(!gh_motion_open_mtb3(resource.bytes,resource.file_extent,walk,&walk_clip)&&
   !memcmp(resource.bytes+walk_seq,"SEQ\0",4));
 CHECK(gh_actor_motion_parameters_supported(&motion->b,walk,walk_seq,0,10,0)&&
   gh_actor_motion_parameters_supported(&motion->b,walk,walk_seq,0,10,2));
 CHECK(!gh_actor_motion_parameters_supported(&motion->b,walk+4,walk_seq,0,10,2)&&
   gh_actor_motion_parameters_supported(&motion->b,walk,walk_seq+4,0,10,2)&&
   gh_actor_motion_parameters_supported(&motion->b,walk,walk_seq,0,3,2)&&
   !gh_actor_motion_parameters_supported(&motion->b,walk,walk_seq,0x3f800000,10,2));
 for(unsigned bad=0;bad<7;++bad){
  memcpy(p+0x2f4,&(uint32_t){0x1300},4);memcpy(p+0x16c4,&(uint32_t){6},4);
  memcpy(p+0x54a,&(uint16_t){138},2);p[0x17c3]=1;
  if(bad==0)p[0x2f6]=1;
  if(bad==1)p[0x2f7]=1;
  if(bad==2)memset(p+0x54a,0,2);
  if(bad==3)memset(p+0x16c4,0,4);
  if(bad==4)p[0x17c3]=0;
  if(bad==5)memcpy(p+0x6f0,&(uint32_t){1},4);
  if(bad==6)memcpy(p+0x564,&(uint32_t){0x214},4);
  CHECK(gh_actor_motion_parameters_supported(&motion->b,walk,walk_seq,0,10,2)==(bad!=6));
  if(bad==5)CHECK(!gh_actor_motion_registered_em0a_resource(&motion->b));
  memset(p+0x6f0,0,4);memcpy(p+0x564,&(uint32_t){0x20a},4);
 }
 memcpy(p+0x54a,&(uint16_t){138},2);p[0x17c3]=1;
 for(unsigned variant=0;variant<2;++variant)for(size_t row=0x85c;row<=0x864;row+=8){
  memcpy(p+0x2f4,&(uint32_t){0x0800},4);p[0x2f7]=(uint8_t)variant;
  const size_t turn=word(resource.bytes+row),seq=word(resource.bytes+row+4);
  CHECK(!gh_motion_open_mtb3(resource.bytes,resource.file_extent,turn,&walk_clip)&&
    !memcmp(resource.bytes+seq,"SEQ\0",4)&&
    !gh_actor_motion_parameters_supported(&motion->b,turn,seq,0,5,0)&&
    gh_actor_motion_parameters_supported(&motion->b,turn,seq,0,5,2));
  CHECK(!gh_actor_motion_parameters_supported(&motion->b,turn,seq+4,0,5,2)&&
    !gh_actor_motion_parameters_supported(&motion->b,turn,seq,0,10,2)&&
    !gh_actor_motion_parameters_supported(&motion->b,turn,seq,0x3f800000,5,2));
  p[0x2f6]=1;CHECK(gh_actor_motion_parameters_supported(&motion->b,turn,seq,0,5,2));p[0x2f6]=0;
  p[0x2f7] = 2;
  CHECK(!gh_actor_motion_parameters_supported(&motion->b, turn, seq, 0, 5, 2));
  p[0x2f7] = (uint8_t)variant;
  p[0x17c3] = 0;
  CHECK(gh_actor_motion_parameters_supported(&motion->b, turn, seq, 0, 5, 0) &&
        !gh_actor_motion_parameters_supported(&motion->b, turn, seq, 0, 5, 2));
  p[0x17c3] = 1;
 }
 puts("PASS registered EM0A 214298 turn85C/864 mirrors0/2, exact phase-zero SEQ, variant and blend, retained phase-one clip");
 for(unsigned phase=0;phase<=2;phase+=2){
  memcpy(p+0x2f4,&(uint32_t){0x0300},4);p[0x2f6]=(uint8_t)phase;
  memcpy(p+0x16c4,&(uint32_t){6},4);p[0x17c3]=1;
  const size_t row=phase?0x830:0x828,clip=word(resource.bytes+row),seq=word(resource.bytes+row+4);
  CHECK(!gh_motion_open_mtb3(resource.bytes,resource.file_extent,clip,&walk_clip)&&
    !memcmp(resource.bytes+seq,"SEQ\0",4)&&
    gh_actor_motion_parameters_supported(&motion->b,clip,seq,0,10,0)&&
    gh_actor_motion_parameters_supported(&motion->b,clip,seq,0,10,2));
  const size_t wrong=phase?0x828:0x830;
  CHECK(gh_actor_motion_parameters_supported(&motion->b,word(resource.bytes+wrong),word(resource.bytes+wrong+4),0,10,2)&&
    gh_actor_motion_parameters_supported(&motion->b,clip,seq,0,5,2));
  p[0x2f6]++;CHECK(gh_actor_motion_parameters_supported(&motion->b,clip,seq,0,10,2));p[0x2f6]--;
  p[0x2f7]=1;CHECK(gh_actor_motion_parameters_supported(&motion->b,clip,seq,0,10,2));p[0x2f7]=0;
 }
 puts("PASS registered EM0A original2112F0 idle/retarget828/830 mirrors0/2, phase-specific exact rows");
 puts("PASS registered EM0A mode6 walk840/844 original mirror0/2; native non-SEQ/blend inputs accepted, corrupt MTB/nonzero start/typed-owner rejected");
 CHECK(!memcmp(&initial,&b->entry.init->random,sizeof(initial)));
 puts("PASS registered EM0A A70 landing and B04/B0C/B14 getup candidates, mirrors0/2 blends3/10 and5 unsupported-domain rejects with unchanged MT");
 memcpy(p,saved,actor->view.size);free(saved);
 puts("PASS registered EM0A recoil:6 real MTB3/SEQ rows, mirror0/2 and blends2/5,typed dust/trail constructor,9 ownership/phase/resource rejects, unchanged MT");
 return 0;
}


#include "registered_em0a_deflect_fixture.inc"

/* Optional wall-time evidence only; default executes the same complete suite. */
static double first_damage_profile_clock(void)
{
 const char *enabled=getenv("GH_FIRST_DAMAGE_PROFILE");
 if(!enabled||strcmp(enabled,"1"))return 0;
 struct timespec now;if(timespec_get(&now,TIME_UTC)!=TIME_UTC)return 0;
 return (double)now.tv_sec+(double)now.tv_nsec*1e-9;
}
/* Use the already loaded original ELF; alter only selected dispatch words
 * in a private copy. No scene, DAT, actor or synthetic successful provider. */
static int check_prone_death_selector(const uint8_t *elf, size_t elf_size)
{
  /* Each authored branch once. Change the label on one dependency so
   * a model/placement-based implementation cannot satisfy this test. */
  static const struct {
    uint32_t pc, flat, turned, extent;
    unsigned draw, voice;
  } arms[] = {{0x25edf4, 0x370, 0x380, 0x390, 1, 0},    {0x25ee6c, 0xb3c, 0xb44, 0xb4c, 0, 0},
              {0x25ee9c, 0xb3c, 0xb44, 0xb4c, 0, 1},    {0x25ef0c, 0xb3c, 0xb44, 0xb4c, 0, 0},
              {0x25ef3c, 0x326c, 0x326c, 0x3274, 0, 0}, {0x25ef6c, 0x3818, 0x3818, 0x3820, 0, 0},
              {0x25ef9c, 0x17b0, 0x17b8, 0x17c0, 0, 0}, {0x25efcc, 0x17b0, 0x17b8, 0x17c0, 0, 0},
              {0x25effc, 0xf64, 0xf6c, 0xf74, 0, 0},    {0x25f02c, 0x1390, 0x1398, 0x13a0, 0, 0}};
  gh_enemy_prone_death plan;
  CHECK(gh_enemy_prone_death_plan(elf, elf_size, 0x205, 8, &plan) && plan.row == 0x17b0);
  CHECK(gh_enemy_prone_death_plan(elf, elf_size, 0x279, 0x208, &plan) && plan.row == 0xb44);
  CHECK(gh_enemy_prone_death_plan(NULL, 0, 0x204, 0x218, &plan) && plan.row == 0x380 && plan.draw);
  CHECK(gh_enemy_prone_death_plan(NULL, 0, 0x27a, 0x18, &plan) && plan.row == 0x370 && plan.draw);
  CHECK(!gh_enemy_prone_death_select(&plan, NULL) && plan.row == 0x370 && plan.draw);
  const uint8_t *slot = gh_elf_file_span(elf, elf_size, 0x443ca0, 4);
  uint8_t *copy = malloc(elf_size);
  CHECK(slot && copy);
  memcpy(copy, elf, elf_size);
  uint8_t *branch = copy + (slot - elf);
  for (unsigned a = 0; a < sizeof(arms) / sizeof(*arms); ++a) {
    memcpy(branch, &arms[a].pc, 4);
    for (unsigned side = 0; side < 2; ++side) {
      gh_game_mt rng;
      gh_game_mt_seed_0030f2b0(&rng, side);
      gh_game_mt after = rng;
      uint32_t expected = side ? arms[a].turned : arms[a].flat;
      CHECK(gh_enemy_prone_death_plan(copy, elf_size, 0x205, side ? 0x218 : 0x18, &plan) &&
            plan.row == expected && plan.required == arms[a].extent && plan.draw == arms[a].draw &&
            plan.extra_voice == arms[a].voice);
      if (arms[a].draw) {
        uint32_t value;
        CHECK(!gh_game_mt_next_0030f348(&after, &value));
        expected += value & 1u ? 0u : 8u;
      }
      CHECK(gh_enemy_prone_death_select(&plan, &rng) && !plan.draw && plan.row == expected &&
            !memcmp(&rng, &after, sizeof(rng)));
      CHECK(gh_enemy_prone_death_select(&plan, &rng) && plan.row == expected &&
            !memcmp(&rng, &after, sizeof(rng)));
    }
  }
  memset(branch, 0xff, 4);
  const gh_enemy_prone_death before = plan;
  CHECK(!gh_enemy_prone_death_plan(copy, elf_size, 0x205, 8, &plan) &&
        !memcmp(&before, &plan, sizeof(plan)));
  CHECK(!gh_enemy_prone_death_plan(NULL, 0, 0x205, 8, &plan) && !memcmp(&before, &plan, sizeof(plan)));
  free(copy);
  puts("PASS prone death branches, retained orientation, extra voice and one-shot random selection");
  return 0;
}

static int check_prop_fall_selector(const uint8_t *elf, size_t elf_size)
{
  uint8_t *copy = malloc(elf_size);
  CHECK(copy);
  static const uint32_t table[] = {0x441840, 0x441be0, 0x441a20, 0x441dc0};
  static const uint32_t targets[] = {0x256024, 0x25652c, 0x256428, 0x256708};
  static const uint32_t dependencies[] = {0x205, 0x209, 0x20a, 0x279};
  gh_enemy_prop_fall plan;
  CHECK(gh_enemy_prop_fall_plan(elf, elf_size, 0x220, &plan) && plan.first && plan.second &&
        plan.speed_pc && plan.landing_pc);
  for (unsigned edge = 0; edge < 4; ++edge) {
    const uint32_t dep = dependencies[edge];
    memcpy(copy, elf, elf_size);
    /* First/second use dep-205; speed/landing independently use dep-20A. */
    for (unsigned t = 0; t < 4; ++t) {
      if (t >= 2 && dep < 0x20a)
        continue;
      const uint32_t index = dep - (t < 2 ? 0x205u : 0x20au);
      const uint8_t *slot = gh_elf_file_span(copy, elf_size, table[t] + 4 * index, 4);
      CHECK(slot);
      memcpy(copy + (slot - copy), &targets[t], 4);
    }
    CHECK(gh_enemy_prop_fall_plan(copy, elf_size, dep, &plan) && plan.first == 0xf74 &&
          plan.second == 0x13a8 && plan.first_pc == targets[0] && plan.second_pc == targets[1] &&
          plan.speed_pc == (dep < 0x20a ? 0x256454u : targets[2]) &&
          plan.landing_pc == (dep < 0x20a ? 0x256838u : targets[3]));
  }
  /* Outside both unsigned domains, original dispatch never reads an ELF. */
  static const uint32_t defaults[] = {0x204, 0x27a, UINT32_MAX};
  for (unsigned i = 0; i < 3; ++i)
    CHECK(gh_enemy_prop_fall_plan(NULL, 0, defaults[i], &plan) && plan.first == 0x628 &&
          plan.second == 0x630 && plan.first_pc == 0x256010 && plan.second_pc == 0x25648c &&
          plan.speed_pc == 0x256454 && plan.landing_pc == 0x256838);
  memcpy(copy, elf, elf_size);
  size_t slots[4];
  for (unsigned t = 0; t < 4; ++t) {
    const uint8_t *slot = gh_elf_file_span(copy, elf_size, table[t] + (t < 2 ? 20 : 0), 4);
    CHECK(slot);
    slots[t] = (size_t)(slot - copy);
    memcpy(copy + slots[t], &targets[t], 4);
    /* Poison the other group's index. Sharing dep-205 across all four
   * tables or dep-20A across all four must fail this positive case. */
    const uint8_t *wrong = gh_elf_file_span(copy, elf_size, table[t] + (t < 2 ? 0 : 20), 4);
    CHECK(wrong);
    memcpy(copy + (wrong - copy), &(uint32_t){0xdeadbeef}, 4);
  }
  CHECK(gh_enemy_prop_fall_plan(copy, elf_size, 0x20a, &plan) && plan.first == 0xf74 &&
        plan.second == 0x13a8 && plan.speed_pc == 0x256428 && plan.landing_pc == 0x256708);
  /* Crossing valid row families and repeating one row are both legitimate;
  * first/second are independent calls, not a curated matching-pair list. */
  memcpy(copy + slots[0], &(uint32_t){0x2560bc}, 4);
  memcpy(copy + slots[1], &(uint32_t){0x2564cc}, 4);
  CHECK(gh_enemy_prop_fall_plan(copy, elf_size, 0x20a, &plan) && plan.first == 0x326c &&
        plan.second == 0x326c && plan.first_pc == 0x2560bc && plan.second_pc == 0x2564cc);
  for (unsigned missing = 0; missing < 4; ++missing) {
    uint32_t retained = word(copy + slots[missing]);
    memcpy(copy + slots[missing], &(uint32_t){0xdeadbeef}, 4);
    gh_enemy_prop_fall before;
    memset(&before, 0xa5, sizeof(before));
    plan = before;
    CHECK(!gh_enemy_prop_fall_plan(copy, elf_size, 0x20a, &plan) && !memcmp(&plan, &before, sizeof(plan)));
    memcpy(copy + slots[missing], &retained, 4);
  }
  gh_enemy_prop_fall before;
  memset(&before, 0x5a, sizeof(before));
  plan = before;
  CHECK(!gh_enemy_prop_fall_plan(NULL, 0, 0x20a, &plan) && !memcmp(&plan, &before, sizeof(plan)));
  CHECK(!gh_enemy_prop_fall_plan(elf, elf_size, 0x20a, NULL));
  /* Native landing phase selection: use real MT, not a supplied draw.
  * Find both modulo classes and compare the entire post-draw generator. */
  {
    gh_game_mt seeds[2], after[2];
    unsigned found = 0;
    uint32_t draw;
    for (unsigned seed = 0; seed < 256 && found != 3; ++seed) {
      gh_game_mt rng;
      gh_game_mt_seed_0030f2b0(&rng, seed);
      gh_game_mt next = rng;
      CHECK(!gh_game_mt_next_0030f348(&next, &draw));
      const unsigned cls = draw % 3u == 0;
      if (!(found & (1u << cls))) {
        seeds[cls] = rng;
        after[cls] = next;
        found |= 1u << cls;
      }
    }
    CHECK(found == 3);
    unsigned phase = 99;
    /* Default ignores even an unusable rank, timer and NULL RNG. */
    CHECK(gh_enemy_prop_landing_phase(0x256838, UINT32_MAX, 1, NAN, NULL, &phase) && phase == 2);
    for (unsigned rank = 0; rank <= 6; ++rank) {
      if (rank >= 2 && rank <= 4)
        continue;
      for (unsigned hp = 0; hp < 2; ++hp)
        for (unsigned t = 0; t < 3; ++t) {
          const float timer = t == 0 ? -1.0f : t == 1 ? 0.0f : 1.0f;
          phase = 99;
          CHECK(gh_enemy_prop_landing_phase(0x256708, rank, hp, timer, NULL, &phase) &&
                phase == (rank == 5 && hp && timer <= 0 ? 4u : 2u));
        }
    }
    const float timers[] = {-1.0f, 0.0f, 1.0f, NAN, INFINITY, -INFINITY};
    for (unsigned cls = 0; cls < 2; ++cls)
      for (unsigned rank = 2; rank <= 4; ++rank)
        for (int hp = -1; hp <= 1; ++hp)
          for (unsigned t = 0; t < 6; ++t) {
            gh_game_mt rng = seeds[cls];
            phase = 99;
            const unsigned expected = cls && hp > 0 && !(timers[t] > 0) ? 4u : 2u;
            CHECK(gh_enemy_prop_landing_phase(0x256708, rank, hp, timers[t], &rng, &phase) &&
                  phase == expected && !memcmp(&rng, &after[cls], sizeof(rng)));
          }
    /* Rank5 is unconditional with respect to MT, not unconditional recovery. */
    for (unsigned t = 0; t < 6; ++t) {
      gh_game_mt rng = seeds[0];
      phase = 99;
      CHECK(gh_enemy_prop_landing_phase(0x256708, 5, 1, timers[t], &rng, &phase) &&
            phase == (!(timers[t] > 0) ? 4u : 2u) && !memcmp(&rng, &seeds[0], sizeof(rng)));
    }
    gh_game_mt invalid = seeds[0];
    invalid.index = 626;
    const gh_game_mt invalid_before = invalid;
    phase = 99;
    CHECK(!gh_enemy_prop_landing_phase(0x256708, 2, 0, 0, &invalid, &phase) && phase == 99 &&
          !memcmp(&invalid, &invalid_before, sizeof(invalid)));
    phase = 99;
    CHECK(!gh_enemy_prop_landing_phase(0x256708, 4, 1, 0, NULL, &phase) && phase == 99);
    gh_game_mt rng = seeds[0];
    phase = 99;
    CHECK(!gh_enemy_prop_landing_phase(0xdeadbeef, 2, 1, 0, &rng, &phase) && phase == 99 &&
          !memcmp(&rng, &seeds[0], sizeof(rng)));
    CHECK(!gh_enemy_prop_landing_phase(0x256708, 2, 1, 0, &rng, NULL) &&
          !memcmp(&rng, &seeds[0], sizeof(rng)));
    CHECK(gh_enemy_prop_landing_phase(0x256838, 2, 1, 0, &invalid, &phase) && phase == 2 &&
          !memcmp(&invalid, &invalid_before, sizeof(invalid)));
  }
  free(copy);
  puts(
      "PASS original ELF prop fall four independent selectors, unsigned boundaries, crossed/repeated rows and atomic rejection");
  return 0;
}

static int run_fixture(int argc,char **argv,int attack_effect)
{
    double profile[8]={first_damage_profile_clock()};
    CHECK(argc==2);
    gh_disc *disc;
    CHECK(!gh_disc_open(argv[1],&disc));
    size_t room_size,model_size,language_size;
    uint8_t *room_data=load(disc,"st1/r100.dat",&room_size);
    uint8_t *model_data=load(disc,"em/em02.dat",&model_size);
    size_t heat_model_size;uint8_t *heat_model=load(disc,"em/em03.dat",&heat_model_size);
    uint8_t *language_data=load(disc,"etc/core_usa.bin",&language_size);
    CHECK(room_data&&model_data&&heat_model&&language_data);
    gh_bundle room_bundle,language;
    gh_bundle_entry ems,idd;
    CHECK(!gh_bundle_open(room_data,room_size,&room_bundle)&&!gh_bundle_find(&room_bundle,"EMS",0,&ems));
    CHECK(!gh_bundle_open(language_data,language_size,&language)&&!gh_id_find_language_data(&language,&idd));
    size_t elf_size=(size_t)gh_disc_boot_elf_size(disc);
    uint8_t *elf=malloc(elf_size);
    CHECK(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_size));
    CHECK(!check_enemy_counter_roll(elf,elf_size));
    CHECK(!check_enemy_hit_dispatch(elf,elf_size));
    if(!attack_effect)CHECK(!check_prop_fall_selector(elf,elf_size));
    if(!attack_effect)CHECK(!check_prone_death_selector(elf,elf_size));

    profile[1]=first_damage_profile_clock();
    gh_heap *heap;
    gh_room_pools pools={0};
    gh_game_init_state *init=calloc(1,sizeof(*init));
    gh_id_state *id=calloc(1,sizeof(*id));
    CHECK(init&&id&&!gh_heap_create(64*1024*1024,&heap));
    CHECK(!gh_game_room_pools_initialize_002a5d80(&pools,&room_bundle,heap));
    gh_game_init_state_initialize(init);
    uint32_t frontier;
    CHECK(!gh_hitarea_objects_construct_001fde00(init,&frontier));
    gh_boot_work work={.room=0x100,.phase569=2,.canonical_rate574=1};
    /* Original Work bit disables enemy SE in this CPU-only fixture. */
    memcpy((uint8_t *)&work+0x5e4,&(uint32_t){0x20000000},4);
    uint8_t save_bytes[GH_CORE_SAVE_BYTES],game_state=0;
    gh_core_save_view save={save_bytes,sizeof(save_bytes)};
    float rate=1;
    CHECK(!gh_core_save_system_init(save)&&!gh_game_init_002a5b18(init,&work,&game_state,&rate,save));
    gh_id_runtime *runtime;
    gh_game_cockpit *cockpit;
    CHECK(!gh_id_system_init_002acc70(id,&idd)&&!gh_id_runtime_create(id,1,&runtime));
    CHECK(!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST));
    CHECK(!gh_game_cockpit_create(runtime,id,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save));

    gh_game_math_globals math={0};
    gh_motion_ik_globals ik={0};
    gh_camera_envelope camera={0};
    gh_enemy_node_names names={0};
    CHECK(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
    CHECK(!gh_motion_ik_globals_from_elf(&ik,elf,elf_size)&&!gh_game_camera_envelope_from_elf(&camera,elf,elf_size,&frontier));
    CHECK(!gh_enemy_node_names_from_elf(&names,elf,elf_size));
    gh_game_world_light light={0};
    gh_game_scene_tables actors={0};
    gh_collision_scroll_mutation scroll={0};
    gh_collision_pairs pairs={0};
    gh_game_collision_solids solids={0};
    CHECK(!gh_game_world_light_construct_002d6d80(&light)&&!gh_game_world_light_initialize_with_heap_002d6f40(&light,&room_bundle,heap));
    CHECK(!gh_scene_actors_0012e670(&actors,&room_bundle));
    CHECK(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
    gh_game_collision_solids_reset_00134690(&solids);

    gh_stage_slots global_slots={0},room_slots={0};
    gh_game_objects *global,*room_objects;
    int pinned;
    CHECK(!gh_game_objects_create(&global_slots,0,&global)&&!gh_game_objects_create(&room_slots,1,&room_objects));
    CHECK(!gh_stage_slots_reset(&global_slots,heap)&&!gh_stage_slots_reset(&room_slots,heap));
    CHECK(!gh_game_objects_add_pinned_001fece0(room_objects,0x202,model_data,model_size,&pinned)&&pinned);
    CHECK(!gh_game_objects_set_file_extent(room_objects,0x202,model_data,model_size));
    CHECK(!gh_game_objects_add_pinned_001fece0(room_objects,0x203,heat_model,heat_model_size,&pinned)&&pinned&&
        !gh_game_objects_set_file_extent(room_objects,0x203,heat_model,heat_model_size));
    gh_game_prepare prepare={0};
    gh_room_state room;
    uint8_t stop=1,scenario=0,serial=255;
    gh_em_scene_placements em={.stop_flag=&stop};
    int loaded;
    CHECK(!gh_game_prepare_002a5d40(&prepare,save,0x100,&game_state)&&!gh_room_state_select_002bebc8(&prepare,0x100,0,&room));
    CHECK(!gh_em_scene_load_native_00294b98(&em,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);

    gh_em_resource_bindings resource_bindings={
        .em=&em,.room=&room,.room_objects=room_objects,.work=&work,.scenario14=&scenario
    };
    size_t knife_extent;
    uint8_t *knife_data=load(disc,"om/om61.dat",&knife_extent);
    CHECK(knife_data);
    CHECK(!gh_game_objects_add_pinned_001fece0(global,0x361,knife_data,knife_extent,&pinned)&&pinned);
    CHECK(!gh_game_objects_set_file_extent(global,0x361,knife_data,knife_extent));
    size_t weapon_extent;
    uint8_t *weapon_data=load(disc,"om/om63.dat",&weapon_extent);
    CHECK(weapon_data);
    CHECK(!gh_game_objects_add_pinned_001fece0(global,0x363,weapon_data,weapon_extent,&pinned)&&pinned);
    gh_enemy2a2_node_names heavy_names={0};
    gh_enemy_ems_bindings bindings={.actor={
        .entry={.init=init,.pools=&pools,.global_objects=global,
            .boot_elf=elf,.boot_elf_bytes=elf_size,
            .room_objects=room_objects,.work=&work,.room_heap=heap,.packet_heap=heap,
            .fog_rgb=light.scalar+4,.save=save,.scenario14=&scenario,.factory_serial=&serial,
            .policy=GH_STATIC_BINARY32_REFERENCE},
        .cockpit=cockpit,.ik=&ik,.actors=&actors,.atan_coeff=camera.atan_coeff,
        .canonical_rate=&work.canonical_rate574,.solids=&solids,.default_heap=heap,.node_names=&names,
        .shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE},
        .numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,.weapon_scroll=&scroll
    },.names_2a2=&heavy_names};
    profile[2]=first_damage_profile_clock();
    /* Independent component matrix: every mode reaches this point with the
     * same fresh setup, before attack_effect is consumed. Run the full matrix
     * once; retain every mode-specific fixture and its lifecycle unchanged. */
    if(attack_effect==0){
        const gh_game_mt before=init->random;const uint8_t before_serial=serial;
        const gh_room_pools before_pools=pools;const size_t before_heap=gh_heap_used(heap);
        check_registered_transform_motion(disc,&bindings.actor,elf,elf_size);
        CHECK(!memcmp(&before,&init->random,sizeof(before))&&serial==before_serial&&
            !memcmp(&before_pools,&pools,sizeof(pools))&&gh_heap_used(heap)==before_heap);
    }
    profile[3]=first_damage_profile_clock();
    gh_enemy_ems *owner=NULL;
    gh_em_resource_prefix prefix={0};
    int detail;
    CHECK(!gh_em_resources_00294ca0(&prefix,&resource_bindings)&&prefix.stage==9&&stop==0);
    CHECK(!gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&bindings,&frontier,&detail)&&!owner&&serial==255);

    size_t heavy_size,aux_size;
    uint8_t *heavy=load(disc,"em/ema2.dat",&heavy_size);
    uint8_t *aux=load(disc,"em/em20.dat",&aux_size);
    CHECK(heavy&&aux);
    CHECK(!gh_game_objects_add_pinned_001fece0(room_objects,0x2a2,heavy,heavy_size,&pinned)&&pinned);
    CHECK(!gh_game_objects_set_file_extent(room_objects,0x2a2,heavy,heavy_size));
    CHECK(!gh_game_objects_add_pinned_001fece0(room_objects,0x220,aux,aux_size,&pinned)&&pinned);
    CHECK(!gh_game_objects_set_file_extent(room_objects,0x220,aux,aux_size));

    prefix=(gh_em_resource_prefix){0};
    CHECK(gh_em_resources_00294ca0(&prefix,&resource_bindings)==GH_PLACE_UNSUPPORTED);
    CHECK(prefix.stage==5&&prefix.prefix_complete&&prefix.spawn_cursor==0&&prefix.frontier==0x2905d0);

    CHECK(!fesetround(FE_TOWARDZERO));
    CHECK(gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&bindings,&frontier,&detail)==GH_PLACE_UNSUPPORTED);
    CHECK(frontier==0x14b730&&prefix.spawn_cursor==5&&serial==4);
    CHECK(word(init->enemies+0x508)==5&&solids.unit_count==5);
    CHECK(!gh_enemy2a2_node_names_from_elf(&heavy_names,elf,elf_size));
    /* A saved-health write while the initializer is suspended must be read
     * by the original caller after its virtual call returns. */
    memcpy(room.active+12+5*24+22,&(int16_t){11},2);
    CHECK(gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&bindings,&frontier,&detail)==GH_PLACE_BOUNDS);
    CHECK(frontier==0x31ccf0&&prefix.spawn_cursor==13&&serial==9);
    const gh_room_vector *paused_registry;
    CHECK(!gh_room_registry_view(&pools,0x754c58,&paused_registry)&&paused_registry->count==10);
    uint32_t pending_weapon=word((uint8_t*)paused_registry->allocation.pointer+9*4);
    CHECK(!gh_enemy_ems_held_weapon(owner,0,pending_weapon));
    CHECK(!gh_game_objects_set_file_extent(global,0x363,weapon_data,weapon_extent));
    gh_scene_placement_status completion=gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&bindings,&frontier,&detail);
    if(completion)fprintf(stderr,"actual stop %08x detail %d row %u\n",frontier,detail,prefix.spawn_cursor);
    CHECK(!completion&&prefix.stage==9&&!frontier&&!detail&&prefix.spawn_cursor==room.active[8]&&owner&&serial==11);
    CHECK(word(init->enemies+0x508)==11&&word(init->enemies+0x50c)==1&&solids.unit_count==11);
    const unsigned numbers[]={0,3,4,5,6,8,10,11,18};
    const gh_room_vector *v;
    CHECK(!gh_room_registry_view(&pools,0x754c58,&v)&&v->count==12);
    for(unsigned i=0;i<9;i++){
        uint32_t handle=word((uint8_t*)v->allocation.pointer+i*4);
        gh_game_title_player *object=gh_enemy_ems_lookup(owner,handle);
        if(!object||object!=init->enemy_actors[i]||object->view.bytes[0x640]!=numbers[i]) fprintf(stderr,"slot %u handle %u actor %p expected %p stamp %u expected %u\n",i,handle,(void*)object,init->enemy_actors[i],object?object->view.bytes[0x640]:255,numbers[i]);
        CHECK(object&&object==init->enemy_actors[i]&&object->view.bytes[0x640]==numbers[i]);
    }
    gh_enemy_ems_live first_live,second_live,heavy_live,selector1_live,stamp10,stamp11,selector1_other[3],weapon_live;
    uint32_t first_handle=word((uint8_t*)v->allocation.pointer);
    uint32_t next_handle=word((uint8_t*)v->allocation.pointer+4);
    CHECK(!gh_enemy_ems_live_at(owner,first_handle,&first_live)&&first_live.actor==init->enemy_actors[0]&&
        first_live.enemy202&&first_live.model==&first_live.enemy202->entry.initialize.model.model&&
        first_live.move202&&first_live.physical_row==0&&first_live.shadow);
    /* Normal EMS authenticates Init through its canonical typed entry. The
     * optional live.init slot is currently populated only for other owners. */
    CHECK(first_live.enemy202->entry.b.init==init&&first_live.enemy202->entry.handle==first_handle&&
        first_live.actor==&first_live.enemy202->entry.object&&
        first_live.model->root.bytes==first_live.enemy202->entry.object.view.bytes);
    printf("PASS real normal EMS canonical entry Init; optional live.init present=%u\n",first_live.init!=NULL);
    CHECK(!gh_enemy_ems_live_at(owner,next_handle,&second_live)&&second_live.actor==init->enemy_actors[1]&&
        second_live.move202&&second_live.move202!=first_live.move202&&second_live.physical_row==2);
    CHECK(!gh_enemy_ems_live_at(owner,word((uint8_t*)v->allocation.pointer+4*4),&heavy_live)&&
        heavy_live.actor==init->enemy_actors[4]&&heavy_live.model&&heavy_live.shadow&&!heavy_live.move202);
    /* Canonical heavy model is owned by its separate virtual Init and the
     * same published factory. Its actual home-approach SEQ starts CORE AA. */
    {
        gh_actor_model *model=heavy_live.model;
        CHECK(gh_enemy_entry_model_is_registered_heavy(model)&&!gh_enemy_entry_model_is_registered(model));
        gh_enemy_entry *entry=(gh_enemy_entry *)model->enemy_entry;
        /* A live R100 heavy owns the offered item through both handles.
         * No unregistration, item collection or room credit on detach. */
        {
            gh_room_pools *pools=entry->b.pools;
            uint8_t data[0x690]={0},*p=model->root.bytes;
            gh_om_object item={.runtime_created=1,.runtime_kind=0x3c8,.registered=1};
            item.view.bytes=data;item.view.size=sizeof(data);
            gh_om_factory factory={.objects=&item,.count=1,.capacity=1,.bound=1,
                .bindings={.pools=pools,.work=entry->b.work}};
            gh_om_init_state attachment={.object=&item,.item_attachment_owner=model};
            attachment.model=(gh_actor_model){.root=item.view,.pools=pools,.native_identity=&attachment.model};
            item.initialization=&attachment;
            const uint32_t reward=word(p+0x560);
            CHECK(!word(p+0x15c4)&&!gh_room_object_register(pools,&item,&factory,GH_ROOM_OBJECT_OM,9,&item.handle));
            memcpy(p+0x560,&(uint32_t){0x3c8},4);
            memcpy(p+0x15c4,&item.handle,4);memcpy(data+0x630,&entry->handle,4);
            memcpy(data+0x634,&(uint32_t){10},4);
            uint32_t at=0;
            for(unsigned bad=1;bad<=6;bad++){
                if(bad==1)attachment.item_attachment_owner=NULL;
                if(bad==2)data[0x630]^=1;
                if(bad==3)item.runtime_kind++;
                if(bad==4)item.registered=0;
                if(bad==5)data[0x634]++;
                if(bad==6)factory.count=0;
                const uint32_t owner_before=word(data+0x630);
                CHECK(gh_enemy_detach_offer_001c2370(model,&at)==GH_ACTOR_MOTION_UNSUPPORTED&&at==0x1c2370&&
                    word(p+0x15c4)==item.handle&&word(data+0x630)==owner_before);
                attachment.item_attachment_owner=model;item.runtime_kind=0x3c8;item.registered=1;
                memcpy(data+0x630,&entry->handle,4);data[0x634]=10;factory.count=1;
            }
            CHECK(!gh_enemy_detach_offer_001c2370(model,&at)&&!at&&!word(p+0x15c4)&&!word(data+0x630)&&
                !attachment.item_attachment_owner&&word(data+0x634)==10&&!data[0x660]&&item.registered&&
                !gh_enemy_detach_offer_001c2370(model,&at)&&!gh_room_object_unregister(pools,item.handle,&factory));
            memcpy(p+0x560,&reward,4);
        }
        gh_actor_motion *motion=&heavy_live.enemy2a2->prefix.motion;
        const gh_actor_motion saved=*motion;const gh_actor_motion *saved_owner=model->motion_owner;
        const gh_game_mt random_before=init->random;const uint32_t hp=word(model->root.bytes+0x548);
        const uint8_t *resource=entry->resource.bytes;const size_t seq=0x731a0;
        CHECK(entry->resource.file_extent>seq+0x20&&!memcmp(resource+seq,"SEQ",4));
        const size_t record=seq+(resource[seq+12]|(unsigned)resource[seq+13]<<8);
        CHECK(record+12<=entry->resource.file_extent&&word(resource+record)==0x00aa0040);
        motion->b.model=model;motion->b.work=model->work;motion->b.resource=resource;
        motion->b.resource_bytes=entry->resource.file_extent;motion->bound=motion->complete=motion->sequence_valid=1;
        motion->sequence_stage=1;motion->sequence_pending=4;motion->sequence_offset=seq;motion->sequence_index=0;
        motion->sequence_source_flags=resource[record+6];model->motion_owner=motion;
        motion->pending_sound=(gh_motion_sound_request){.model=model,.actor=&model->root,
            .sequence_owner=motion,.bank=0,.program=0xaa};
        memcpy(motion->pending_sound.sequence_record,resource+record,12);
        gh_sequence_sound_proof proof;
        CHECK(gh_actor_motion_sequence_sound_proof(&motion->pending_sound,&proof)&&
            proof.resource==resource&&proof.resource_bytes==entry->resource.file_extent&&
            proof.source_program==0xaa&&!proof.source_bank&&!proof.source_flags&&!proof.variations&&
            gh_actor_sequence_core_footstep_base(&proof)==0xaa);
        for(unsigned invalid=0;invalid<7;++invalid){
            const uint8_t published=entry->published;const gh_actor_model *canonical=entry->heavy_model;
            const uint32_t dependency=word(model->root.bytes+0x564);const size_t extent=entry->resource.file_extent;
            if(invalid==0)entry->published=0;
            if(invalid==1)entry->heavy_model=NULL;
            if(invalid==2)memcpy(model->root.bytes+0x564,&(uint32_t){0x202},4);
            if(invalid==3)motion->b.resource=resource+1;
            if(invalid==4)entry->resource.file_extent--;
            if(invalid==5)motion->pending_sound.sequence_record[2]^=1;
            if(invalid==6)model->motion_owner=NULL;
            CHECK(!gh_actor_motion_sequence_sound_proof(&motion->pending_sound,&proof));
            entry->published=published;entry->heavy_model=canonical;entry->resource.file_extent=extent;
            memcpy(model->root.bytes+0x564,&dependency,4);motion->b.resource=resource;
            memcpy(motion->pending_sound.sequence_record,resource+record,12);model->motion_owner=motion;
        }
        CHECK(!memcmp(&random_before,&init->random,sizeof(random_before))&&word(model->root.bytes+0x548)==hp);
        *motion=saved;model->motion_owner=saved_owner;
        puts("PASS heavy factory separate model/own SEQ AA resource proof, noMT/HP; unpublished/wrong owner/dependency/resource/extent/record/motion rejected");
    }
    CHECK(!gh_enemy_ems_live_at(owner,word((uint8_t*)v->allocation.pointer+5*4),&selector1_live)&&
        selector1_live.actor==init->enemy_actors[5]&&selector1_live.enemy202&&
        selector1_live.physical_row==6);
    CHECK(!gh_enemy_ems_live_at(owner,word((uint8_t*)v->allocation.pointer+6*4),&stamp10)&&stamp10.enemy202);
    CHECK(!gh_enemy_ems_live_at(owner,word((uint8_t*)v->allocation.pointer+7*4),&stamp11)&&stamp11.enemy202);
    static const unsigned selector1_slots[3]={8,10,11};
    CHECK(!gh_enemy_ems_live_at(owner,pending_weapon,&weapon_live)&&weapon_live.weapon&&weapon_live.other_move);
    {
        const gh_title_player_view *view=&weapon_live.actor->view;
        CHECK(gh_enemy_ems_registered_weapon_view(owner,pending_weapon,view));
        CHECK(!gh_enemy_ems_registered_weapon_view(NULL,pending_weapon,view));
        CHECK(!gh_enemy_ems_registered_weapon_view(owner,pending_weapon+1,view));
        gh_title_player_view wrong=*view;--wrong.size;
        CHECK(!gh_enemy_ems_registered_weapon_view(owner,pending_weapon,&wrong));
        wrong=*view;++wrong.bytes;
        CHECK(!gh_enemy_ems_registered_weapon_view(owner,pending_weapon,&wrong));
        size_t slot=0;while(slot<pools.object_slots&&pools.objects[slot].handle!=pending_weapon)++slot;
        CHECK(slot<pools.object_slots);
        const void *registered_owner=pools.objects[slot].owner;
        pools.objects[slot].owner=&wrong;
        CHECK(!gh_enemy_ems_registered_weapon_view(owner,pending_weapon,view));
        pools.objects[slot].owner=registered_owner;
        CHECK(gh_enemy_ems_registered_weapon_view(owner,pending_weapon,view));
    }

    for(unsigned i=0;i<3;i++){
        CHECK(!gh_enemy_ems_live_at(owner,word((uint8_t*)v->allocation.pointer+selector1_slots[i]*4),
            &selector1_other[i]) && selector1_other[i].enemy202 &&
            selector1_other[i].actor->view.bytes[0x640]==18+i &&
            selector1_other[i].physical_row==13+i);
    }
    size_t core_size;
    uint8_t *core=load(disc,"etc/core.dat",&core_size);
    gh_game_effects *effects=calloc(1,sizeof(*effects));
    uint8_t *esp=calloc(1,0x100180), *emit=calloc(1,0x26060);
    CHECK(core && effects && esp && emit && !gh_game_effects_initialize_00305a68(
        effects,esp,0x100180,emit,0x26060,core,core_size,&room_bundle));
    gh_effect_view est;
    CHECK(!gh_effect_est_at_00306030(effects,0x58,0x10,&est) && est.size>=16);
    const unsigned effect_rows=word(est.bytes+4);
    CHECK(effect_rows == 2 && effect_rows <= (est.size-16)/0x2f0);
    for(unsigned row=0;row<effect_rows;row++) {
        const uint8_t *item=est.bytes+16+row*0x2f0;
        fprintf(stderr,"bank58/10 EST row %u class %u type %u group %u part %d\n",
            row,item[0x128],item[0x12a],item[0x136],(int)(int8_t)item[0xbe]);
    }
    const gh_effect_create_bindings effect_bind = {
        .storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060},
        .work=&work,.random=&init->random,.atan_coeff=camera.atan_coeff
    };
    gh_enemy202_impact_request impact;
    gh_bundle_entry pfd;
    gh_scene_nearcheck navigation={0};
    CHECK(!gh_bundle_find(&room_bundle,"PFD",0,&pfd) &&
        !gh_scene_nearcheck_bind_0031c1d0(&navigation,&pfd));
    if(!attack_effect){
        CHECK(!check_registered_md0_mirror_backend(second_live.enemy202));
        CHECK(!check_registered_md0_mirror_backend(stamp10.enemy202));
        CHECK(!verify_registered_em00_recoil_resource(&second_live));
        /* Exercise MD2 against its original live raw certificate BEFORE the
         * independent death fixture intentionally recycles the shared pack. */
        CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,0,0,0,0x49,UINT32_MAX,0,0x3f800000,0,100));
        CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,19,0,0,0x49,UINT32_MAX,0,0x3f800000,0,100));
        CHECK(!verify_registered_player_take(owner,&bindings.actor,elf,elf_size,19,0,0,0x49,UINT32_MAX,0,0x3f800000,0,100,1,disc));
        /* QA6630: actual OM361 combo source, Give20 -> scaled Take30,
         * HP51/rank2, unsplit. Cover both original rows, unit/1.5 rates,
         * and <=10HP lethal continuation with the same registered owner. */
        CHECK(!verify_registered_player_take(owner, &bindings.actor, elf, elf_size, 19, 0x13, 20, 0x3a, 0,
                                             0x111, 0x3f800000, 20, 39, 2, disc));
        CHECK(!verify_registered_player_take(owner, &bindings.actor, elf, elf_size, 19, 0x13, 20, 0x3a, 0,
                                             0x111, 0x3fc00000, 30, 33, 2, disc));
        CHECK(!verify_registered_player_take(owner, &bindings.actor, elf, elf_size, 19, 0x12, 40, 0x3b, 0,
                                             0x111, 0x3f800000, 40, 27, 2, disc));
        CHECK(!verify_registered_player_take(owner, &bindings.actor, elf, elf_size, 19, 0x12, 40, 0x3b, 0,
                                             0x111, 0x3fc00000, 60, 15, 2, disc));
        CHECK(!verify_registered_player_take(owner, &bindings.actor, elf, elf_size, 19, 0x13, 20, 0x3a, 0,
                                             0x111, 0x3fc00000, 30, 0, 3, disc));
        CHECK(!verify_registered_player_take(owner, &bindings.actor, elf, elf_size, 18, 0, 0, 0x49,
                                             UINT32_MAX, 0, 0x3f800000, 0, 100, 0, disc));
        /* Reuse the real MD4 hand for both scaled 221E10 contacts. */
        CHECK(!verify_registered_player_take(owner,&bindings.actor,elf,elf_size,18,0x13,20,0x3a,0,0x11d,0x3fc00000,30,33,0,disc));
        CHECK(!verify_registered_player_take(owner,&bindings.actor,elf,elf_size,18,0x12,40,0x3b,0,0x11d,0x3fc00000,60,15,0,disc));
    }
    profile[4]=first_damage_profile_clock();
    CHECK(!first_punch(disc,&room_bundle,elf,elf_size,&bindings,owner,&first_live,&second_live,&selector1_live,&stamp10,&stamp11,selector1_other,&weapon_live,
        &room,&navigation,&effect_bind,&light,&impact,attack_effect));
    profile[5]=first_damage_profile_clock();
    gh_scene_nearcheck_release(&navigation);
    uint32_t position[3];
    if(attack_effect<2)memcpy(position,impact.position,12);
    for(unsigned row=0;!attack_effect&&row<effect_rows;row++) {
        gh_effect_emitter_view emitter;
        CHECK(!gh_effect_create_emitter_at(effects,row,&emitter) && emitter.initialized &&
            !emitter.actor && !emitter.selector && emitter.record.bytes==est.bytes+16+row*0x2f0 &&
            !memcmp(emitter.payload+0x40,position,12) && !memcmp(emitter.payload+0x1c0,position,12));
    }
    if(attack_effect==0){
      CHECK(!verify_registered_em0a_deflect(owner,&bindings.actor,elf,elf_size,&effect_bind,core,core_size,&room_bundle));
      CHECK(!verify_registered_em0a_recoil(owner,&bindings.actor));
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,3,1,20,0x37,UINT32_MAX,0,0x3f800000,20,91));
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,0,2,20,0x37,UINT32_MAX,0,0x3f800000,20,91));
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,0,0x29,20,0x42,0,0xf6,0x3f800000,20,93));
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,0,10,40,0x42,0,0xf5,0x3f800000,40,86));
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,0,10,40,0x42,0,0xf5,0x3fc00000,60,80));
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,4,2,60,0x3e,UINT32_MAX,0,0x3f800000,60,80));
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,5,0,30,0x3e,UINT32_MAX,0,0x3f800000,30,90));
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,4,2,60,0x3e,UINT32_MAX,0,0x3fc00000,90,69));
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,0,2,15,0x3e,UINT32_MAX,0,0x3f800000,15,95));
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,0,0,20,0x3c,0,0xf6,0x3f800000,20,91));
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,0,0,20,0x37,0,0xf6,0x3f800000,20,91));
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,0,0,20,0x3e,0,0xf6,0x3f800000,20,93));
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,0,0,20,0x3c,0,0xf6,0x3fc00000,30,86));
    }
    profile[6]=first_damage_profile_clock();
    gh_scene_dynamic_owner retirement_dynamic={0};
    CHECK(!gh_scene_dynamic_bind(&retirement_dynamic,&actors,heap));
    if(attack_effect==2){
        gh_enemy_actor *em02=selector1_other[0].enemy202;
        gh_enemy_weapon_init *item=weapon_live.weapon;
        gh_enemy_ems_live dropped={0};
        const gh_game_mt before=init->random;
        CHECK(item&&item==gh_enemy_timers_held_weapon(&em02->timers));
        item->weapon->resource.source.generation++;
        CHECK(gh_enemy_timers_drop_equipped_0026b1e8(&em02->timers,&em02->entry,&actors,&frontier)==GH_ACTOR_MOTION_UNSUPPORTED&&
            frontier==0x1cf4a8&&item->model.external_owner==item&&!em02->timers.room_weapon_drop_stage);
        item->weapon->resource.source.generation--;
        gh_actor_motion_status dropped_status=gh_enemy_timers_drop_equipped_0026b1e8(&em02->timers,&em02->entry,&actors,&frontier);
        if(dropped_status)fprintf(stderr,"DROP_363 mode%d status%d pc%08X stage%u index%u room%X state%08X source%d f%u owner%d actor%d\n",
            attack_effect,dropped_status,frontier,em02->timers.room_weapon_drop_stage,item->model.external_parent_index,
            work.room,word(item->model.root.bytes+0x2f4),gh_game_objects_validate_source(item->weapon->resource_owner,
            &item->weapon->resource.source,item->weapon->resource.bytes,item->weapon->resource.file_extent),
            item->weapon->resource.file_extent_known,gh_enemy_entry_model_has_registered_resource(item->parent_model),item->actors==&actors);
        CHECK(!dropped_status);
        CHECK(!frontier&&!gh_enemy_timers_weapon_kind(&em02->timers)&&
            !gh_enemy_timers_held_weapon(&em02->timers)&&gh_enemy_timers_loose_weapon_runtime(&em02->timers)==item&&
            !gh_enemy_ems_live_at(owner,pending_weapon,&dropped)&&dropped.weapon==item&&
            !word(item->model.root.bytes+0x2f4)&&word(item->model.root.bytes+0x630)==0x3d851eb8&&
            item->model.parts[0].parent_is_model&&!item->model.external_owner&&!item->parent);
        gh_enemy_other_move loose={0};
        const gh_om_frame_runtime ground={.init=init,.scene_tables=&actors};
        CHECK(!gh_enemy363_ground_move_001c9860(&loose,item,&ground)&&loose.original_returned&&
            item->model.root.bytes[0x2f6]==1&&!memcmp(&before,&init->random,sizeof(before)));
        puts("PASS registered EMS 363 26B1E8 detached, live factory and 1C9AF0 first descent without MT");
        gh_audio_registry *registry=NULL;gh_se_voice_engine *voices=NULL;gh_se_mix mix;
        int transport;
        CHECK(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc)&&
            !gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
            !gh_se_voice_create(registry,(gh_audio_output *)&transport,&mix,&voices));
        uint8_t *raw=item->model.root.bytes;
        const uint32_t flags=word(raw+0x250);
        item->weapon->resource.source.generation++;
        CHECK(gh_enemy_ems_mark_loose_weapon_00312708(owner,pending_weapon,voices,&frontier)&&
            frontier==0x312708&&word(raw+0x250)==flags&&gh_enemy_timers_loose_weapon_runtime(&em02->timers)==item);
        item->weapon->resource.source.generation--;
        CHECK(!gh_enemy_ems_mark_loose_weapon_00312708(owner,pending_weapon,voices,&frontier)&&
            (word(raw+0x250)&0x80000002u)==0x80000002u&&!em02->timers.loose&&
            !gh_enemy_ems_live_at(owner,pending_weapon,&dropped)&&dropped.weapon==item);
        gh_effect_release_bindings release=effect_bind.storage;
        release.actor_match=gh_effect_create_actor_match;release.context=release.effects;
        gh_enemy_retire_bindings rt={.release_effect=release_held_effect,.effect_context=&release,.voices=voices};
        gh_enemy_full_retirement call={0};
        CHECK(gh_enemy_ems_retire_weapon_0030f8b0(owner,&call,pending_weapon,&rt,&frontier)&&
            !call.stage&&frontier==0x1c91b0);
        memcpy(raw+0x250,&(uint32_t){flags|0xe0000002u},4);
        int retired=gh_enemy_ems_retire_weapon_0030f8b0(owner,&call,pending_weapon,&rt,&frontier);
        if(retired)fprintf(stderr,"EMS ground retire status%d pc%X stage%u\n",retired,frontier,call.stage);
        CHECK(!retired&&call.stage==7&&!gh_enemy_ems_live_at(owner,pending_weapon,&dropped)&&!dropped.actor);
        gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);
        puts("PASS R100 312708 released EMS 363 retained the same handle through 1C91B0");
    }
    if(attack_effect<2)CHECK(!check_enemy_destructors(owner,init,&solids,&pools,effects,&retirement_dynamic,&room,room_objects,
        elf,elf_size,&work,first_handle,word((uint8_t*)v->allocation.pointer+4*4)));
    CHECK(!gh_scene_dynamic_release(&retirement_dynamic));
    gh_effect_create_forget_on_owner_destroy(effects);
    free(emit);free(esp);free(effects);free(core);
    CHECK(!gh_enemy_ems_release_native(&owner,&frontier)&&!owner&&!frontier);
    CHECK(!init->enemy_top&&!init->enemy_last&&gh_collision_solid_units_empty(&solids)&&(attack_effect>=2||gh_collision_pair_shapes_have_live(&pairs)));
    CHECK(!fesetround(FE_TONEAREST));
    CHECK(!gh_collision_scroll_mutation_release(&scroll));
    gh_scene_ray_triangle_state_release(&actors);
    CHECK(!gh_game_object_pool_release_001fdfa8(init,&frontier)&&!gh_collision_pairs_release(&pairs));
    CHECK(!gh_game_cockpit_destroy(cockpit));
    gh_id_runtime_destroy(runtime);
    gh_game_objects_destroy(room_objects);
    gh_game_objects_destroy(global);
    CHECK(!gh_game_world_light_release_presets(&light)&&!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
    gh_disc_close(disc);
    free(knife_data);
    free(weapon_data);
    free(aux);
    free(heavy);
    free(init);
    free(id);
    free(elf);
    free(language_data);
    free(model_data);
    free(heat_model);
    free(room_data);
    profile[7]=first_damage_profile_clock();
    if(profile[0])fprintf(stderr,"FIRST_DAMAGE_PROFILE {\"mode\":%d,\"total\":%.6f,\"assets\":%.6f,\"bindings\":%.6f,\"transform\":%.6f,\"spawn\":%.6f,\"first_punch\":%.6f,\"post\":%.6f,\"cleanup\":%.6f}\n",
      attack_effect,profile[7]-profile[0],profile[1]-profile[0],profile[2]-profile[1],profile[3]-profile[2],profile[4]-profile[3],profile[5]-profile[4],profile[6]-profile[5],profile[7]-profile[6]);

    return 0;
}

static void recovery_fixture_put(uint8_t *p, uint32_t value) { memcpy(p, &value, 4); }

/* Explicit synthetic caller-continuation fixture, not an actual room replay.
 * A supported prefix must retain the existing missing-rate frontier. */
static uint32_t recovery_fixture_frontier(unsigned room, unsigned stamp, unsigned phase,
                         unsigned dependency, unsigned armed, unsigned variant, size_t view_size)
{
    gh_enemy_actor *enemy = calloc(1, sizeof(*enemy));
    gh_game_init_state *init = calloc(1, sizeof(*init));
    gh_boot_work *work = calloc(1, sizeof(*work));
    uint8_t actor[0x1980] = {0}, player_bytes[0x640] = {0};
    CHECK(enemy && init && work);
    enemy->stage = 13;
    enemy->entry.published = 1;
    enemy->entry.b.init = init;
    enemy->entry.b.work = work;
    enemy->entry.request.dependency_kind = dependency;
    enemy->entry.object.view = (gh_title_player_view){.bytes=actor, .size=view_size,
        .alias_f0=actor+0xf0, .original_vtable214=0x4479c8};
    work->room = room;
    recovery_fixture_put(actor+0x564, dependency);
    recovery_fixture_put(actor+0x640, stamp);
    recovery_fixture_put(actor+0x2fc, 0x02020000);
    recovery_fixture_put(actor+0x2f4, 0x6b00 | (phase << 16) | (variant << 24));
    recovery_fixture_put(actor+0x6ec, armed);
    gh_title_player_view player = {.bytes=player_bytes, .size=sizeof(player_bytes),
                                  .alias_f0=player_bytes+0xf0};
    gh_enemy202_move move = {.stage=10, .pending_ai_pc=0x23b968, .substate67_stage=104};
    CHECK(gh_enemy202_move_00208be0(&move, enemy, &player, NULL, 0) == GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t result = move.frontier;
    free(work); free(init); free(enemy);
    return result;
}

static int test_recovery_prefix_scope(void)
{
    const unsigned rooms[] = {0x100, 0x102, 0x105};
    const unsigned stamps[] = {16, 42};
    const size_t full_view = 0x1980;
    for (unsigned r=0; r<3; ++r)
        for (unsigned s=0; s<2; ++s)
            for (unsigned phase=0; phase<2; ++phase)
                CHECK(recovery_fixture_frontier(rooms[r], stamps[s], phase, 0x200, 0, 0, full_view) == 0x157c18);
    CHECK(recovery_fixture_frontier(0x102, 16, 2, 0x200, 0, 0, full_view) == 0x23b968);
    CHECK(recovery_fixture_frontier(0x102, 16, 1, 0x202, 0, 0, full_view) == 0x23b968);
    CHECK(recovery_fixture_frontier(0x102, 16, 1, 0x200, 1, 0, full_view) == 0x23b968);
    CHECK(recovery_fixture_frontier(0x102, 16, 1, 0x200, 0, 1, full_view) == 0x23b968);
    CHECK(recovery_fixture_frontier(0x102, 16, 0, 0x200, 0, 0, 0x1868) == 0x23b968);
    puts("PASS unarmed EM00 6B prefix independent of room/stamp; downstream frontier retained; phase/dependency/weapon/variant rejected");
    return 0;
}

/* Synthetic directory, distinct offsets. Each real caller supplies
 * its own MD bytes, actor and motion receipt in the integration tests. */
static int check_md0_attack_sets(void)
{
  uint8_t directory[0x6c4] = {0};
  const uint16_t rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac, 0x21c, 0x22c, 0x1fc, 0x50c, 0x6b8, 0x1dc, 0x20c};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); ++i) {
    const uint32_t pair[] = {0x1000 + i, 0x2000 + i, 0x3000 + i};
    memcpy(directory + rows[i], pair, sizeof(pair));
  }
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); ++i) {
    for (unsigned col = 0; col < 2; col++) {
      const unsigned mot = 0x1000 + i, seq = 0x2000 + 0x1000 * col + i;
      const unsigned row = rows[i];
      CHECK(gh_md0_attack_row(directory, sizeof(directory), mot, seq, GH_MD0_SHORT) == (i < 7 ? row : 0));
      CHECK(gh_md0_attack_row(directory, sizeof(directory), mot, seq, GH_MD0_BASE) == (i < 6 ? row : 0));
      CHECK(gh_md0_attack_row(directory, sizeof(directory), mot, seq, GH_MD0_FIVE_WAY) ==
            (i < 9 || i >= 11 ? row : 0));
      CHECK(gh_md0_attack_row(directory, sizeof(directory), mot, seq, GH_MD0_MELEE) == (i < 9 ? row : 0));
      CHECK(gh_md0_attack_row(directory, sizeof(directory), mot, seq, GH_MD0_MELEE_OR_GRAB) ==
            (i < 10 ? row : 0));
      CHECK(gh_md0_attack_row(directory, sizeof(directory), mot, seq, GH_MD0_SHORT_OR_LONG) ==
            (i < 7 || (i == 10 && col) ? row : 0));
      CHECK(!gh_md0_attack_row(directory, sizeof(directory), mot, seq + 1, GH_MD0_MELEE_OR_GRAB));
      CHECK(!gh_md0_attack_row(directory, row + 11, mot, seq, GH_MD0_MELEE_OR_GRAB));
    }
  }
  CHECK(!gh_md0_attack_row(directory, sizeof(directory), 0x1000, 0x2000, (gh_md0_attack_set)99));
  CHECK(!gh_md0_attack_row(NULL, sizeof(directory), 0x1000, 0x2000, GH_MD0_SHORT));
  CHECK(!gh_md0_attack_row(directory, sizeof(directory) - 1, 0x100a, 0x300a, GH_MD0_SHORT_OR_LONG));
  return 0;
}

int main(int argc,char **argv){
  CHECK(!check_md0_attack_sets());
  /* R704: split still live, behavior cleared first, then float.
     * Reversed partial state, unrelated status and unnormalized Take
     * or death flags must not pass the shared 3818 test. */
  CHECK(gh_enemy_r704_fall_flags(0x24200002u, 0x28001000u));
  CHECK(gh_enemy_r704_fall_flags(0x24000002u, 0x28001000u));
  CHECK(gh_enemy_r704_fall_flags(0x24000002u, 0x20001000u));
  CHECK(!gh_enemy_r704_fall_flags(0x24200002u, 0x20001000u));
  CHECK(!gh_enemy_r704_fall_flags(0x24000002u, 0x28001040u));
  CHECK(!gh_enemy_r704_fall_flags(0x24001002u, 0x28001000u));
  CHECK(!gh_enemy_r704_fall_flags(0x24010002u, 0x28001002u));
  CHECK(!test_recovery_prefix_scope());
  CHECK(!check_devil_armored_take_post());
  for (int mode = 0; mode <= 9; ++mode)
    CHECK(!run_fixture(argc, argv, mode));
  CHECK(!run_fixture(argc, argv, 20));
  for (int mode = 11; mode <= 19; mode++)
    if (mode == 11 || mode == 13 || mode == 14 || mode == 15 || mode == 17 || mode == 19)
      CHECK(!run_fixture(argc, argv, mode));
  return 0;
}
