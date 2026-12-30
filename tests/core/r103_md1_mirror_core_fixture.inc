#include "game_actor_motion_call.h"
#include "game_actor_motion_ik.h"
#include "game_enemy_recovery_rows.h"
#include "game_enemy_home_rows.h"
/* Authored157568 boundary on the fixture's already registered EM04/MD1.
 * No second factory, captured RAM, audio or effect-execution claim. */
static gh_actor_motion_status r103_md1_empty_release(void *opaque, const gh_title_player_view *actor,
                                                     int32_t kind, uint32_t mode, uint32_t *pc)
{
  unsigned *calls = opaque;
  (void)actor;
  (void)kind;
  (void)mode;
  ++*calls;
  *pc = 0;
  /* This fixture binds clips but never creates their ESTs. */
  return GH_ACTOR_MOTION_OK;
}
static void check_r103_md1_mirror_core(gh_disc *disc, gh_enemy_entry *entry)
{
  gh_actor_model *model = &entry->initialize.model.model;
  uint8_t *p = model->root.bytes;
  const size_t n = model->root.size;
  uint8_t *saved = malloc(n);
  C(saved);
  memcpy(saved, p, n);
  const struct gh_actor_motion *old_owner = model->motion_owner;
  const struct gh_motion_ik_globals *old_blend = model->blend_globals;
  const gh_object_view resource = entry->resource;
  const gh_game_mt random = entry->b.init->random;
  const size_t en = (size_t)gh_disc_boot_elf_size(disc);
  uint8_t *elf = malloc(en);
  C(elf && !gh_disc_read_boot_elf(disc, 0, elf, en));
  const void *prior_elf = entry->b.boot_elf;
  const size_t prior_bytes = entry->b.boot_elf_bytes;
  entry->b.boot_elf = elf;
  entry->b.boot_elf_bytes = en;
  gh_motion_ik_globals ik = {0};
  C(!gh_motion_ik_globals_from_elf(&ik, elf, en));
  struct md1_case {
    unsigned state, row, seq, phase, variant, mode, blend;
  } cases[48] = {{0, 0x648, 0x64c, 0, 0, 2, 10},      {0, 0x650, 0x654, 2, 0, 2, 10},
                 {0x500, 0x650, 0x654, 0, 0, 2, 10},  {0x600, 0x660, 0x664, 0, 0, 2, 10},
                 {0x700, 0x658, 0x65c, 0, 0, 2, 10},  {0x800, 0x67c, 0x680, 0, 1, 2, 5},
                 {0x800, 0x684, 0x688, 0, 1, 2, 5},  {0x1300, 0x660, 0x664, 0, 0, 2, 10},
                 {0x1300, 0x650, 0x654, 0, 0, 1, 10}, {0x1500, 0x69c, 0x6a0, 0, 0, 2, 10},
                 {0x1500, 0x6a4, 0x6a8, 0, 0, 2, 10}, {0x1500, 0x6a4, 0x6ac, 0, 0, 2, 10},
                 {0x1500, 0x6b0, 0x6b4, 0, 0, 2, 10}, {0x1500, 0x6dc, 0x6e0, 0, 0, 2, 10},
                 {0x1500, 0x6dc, 0x6e4, 0, 0, 2, 10}, {0x1500, 0x6f4, 0x6f8, 0, 0, 2, 10},
                 {0x1500, 0x6f4, 0x6fc, 0, 0, 2, 10}, {0x1600, 0x6c4, 0x6c8, 0, 0, 2, 10},
                 {0x1600, 0x6c4, 0x6cc, 0, 0, 2, 10}, {0x6f00, 0x3bc, 0x3c0, 0, 0, 2, 3},
                 {0x900, 0x66c, 0x670, 0, 0, 2, 10},  {0x900, 0x674, 0x678, 0, 1, 2, 10},
                 {0x900, 0x66c, 0x670, 0, 2, 2, 10},  {0x900, 0x674, 0x678, 0, 2, 2, 10},
                 {0x800, 0x67c, 0x680, 0, 0, 2, 5}, {0x800, 0x684, 0x688, 0, 0, 2, 5}};
  unsigned count = 26;
  for (unsigned wait = 0; wait < 2; wait++)
    for (unsigned i = 0; i < DEFAULT_6C_COUNT - wait; i++) {
      const unsigned row = wait && i == 4 ? 0x3ec : 0x3c4 + 8 * i;
      cases[count++] = (struct md1_case){wait ? 0x6b00 : 0x6c00, row, row + 4, 0, 0, 2, 10};
    }
  unsigned releases = 0;
  gh_actor_motion_bindings b = {.model = model,
                                .resource = resource.bytes,
                                .resource_bytes = resource.file_extent,
                                .work = entry->b.work,
                                .ik_globals = &ik,
                                .effect = r103_md1_empty_release,
                                .context = &releases};
  for (unsigned c = 0; c < count; c++)
    for (unsigned mirror = 0; mirror < 2; mirror++) {
      memcpy(p, saved, n);
      model->motion_owner = old_owner;
      model->blend_globals = NULL;
      const struct md1_case *v = &cases[c];
      uint32_t state = v->state | (v->phase << 16) | (v->variant << 24);
      memcpy(p + 0x2f4, &state, 4);
      memcpy(p + 0x16c4, &v->mode, 4);
      p[0x17c3] = (uint8_t)mirror;
      memcpy(p + 0x54a, &(uint16_t){62}, 2);
      memcpy(p + 0x5a8, &(uint32_t){0x3f800000}, 4);
      memcpy(p + 0x3a8, &(uint32_t){0x3f800000}, 4);
      memcpy(p + 0x444, &(uint32_t){0x3f800000}, 4);
      for (unsigned o = 0x6ec; o <= 0x6f0; o += 4)
        memset(p + o, 0, 4);
      memset(p + 0x700, 0, 12);
      memset(p + 0x70c, 0, 4);
      memset(p + 0x730, 0, 4);
      memset(p + 0x738, 0, 4);
      const unsigned selected_row = v->state == 0x900 && v->variant < 2
                                        ? gh_enemy_sidestep_row(0x203, (int)(v->variant ^ mirror), 0)
                                        : v->row;
      const unsigned selected_seq = v->state == 0x900 ? selected_row + 4 : v->seq;
      const size_t mot = word(resource.bytes + selected_row), seq = word(resource.bytes + selected_seq);
      C(gh_actor_motion_parameters_supported(&b, mot, seq, 0, v->blend, (uint16_t)(2 * mirror)));
      if (v->state == 0x900 && mirror) {
        if (v->variant < 2) {
          const unsigned opposite = gh_enemy_sidestep_row(0x203, (int)((v->variant ^ mirror) ^ 1u), 0);
          C(!gh_actor_motion_parameters_supported(&b, word(resource.bytes + opposite),
                                                  word(resource.bytes + opposite + 4), 0, 10,
                                                  (uint16_t)(2 * mirror)));
        }
        p[0x2f7] = 3;
        C(!gh_actor_motion_parameters_supported(&b, mot, seq, 0, 10, (uint16_t)(2 * mirror)));
        p[0x2f7] = (uint8_t)v->variant;
      }
      if (v->state == 0x800 && mirror) {
        /* Original2146BC passes5; idle-turn21225C's blend10 belongs
         * to state0/phase2, not this0800 directional-turn caller. */
        C(!gh_actor_motion_parameters_supported(&b, mot, seq, 0, 10, 2));
        C(!gh_actor_motion_parameters_supported(&b, mot, seq, 0, 3, 2));
      }
      if (mirror) {
        /* Foreign generation, unexpected flags/start/blend and weapon ownership
    * must fail capability admission, before any native pose mutation. */
        C(!gh_actor_motion_parameters_supported(&b, mot, seq, 0, v->blend, 0x42));
        C(!gh_actor_motion_parameters_supported(&b, mot, seq, 0x3f800000, v->blend, 2));
        C(!gh_actor_motion_parameters_supported(&b, mot, seq, 0, 7, 2));
        ++entry->resource.source.generation;
        C(!gh_actor_motion_parameters_supported(&b, mot, seq, 0, v->blend, 2));
        entry->resource = resource;
        memcpy(p + 0x6ec, &(uint32_t){1}, 4);
        C(!gh_actor_motion_parameters_supported(&b, mot, seq, 0, v->blend, 2));
        memset(p + 0x6ec, 0, 4);
      }
      /* stage1 is the documented post-release157568 seam. Run the actual
   * model bind/IK blend, then an ordinary full C1 release+rebind. */
      gh_actor_motion current = {.stage = 1};
      C(!gh_actor_motion_begin_parameters_002a8578(&current, &b, mot, seq, 0, v->blend,
                                                   (uint16_t)(2 * mirror)) &&
        current.bound && current.complete && current.sequence_valid && current.flags == 2 * mirror &&
        (word(p + 0x434) & 0xffffu) == 2 * mirror && p[0x17c3] == mirror);
      if (v->state == 0x800) {
        const uint32_t duration = entry->b.work->phase569 == 1 ? 0x41200000u : 0x40a00000u;
        C(current.blend_frames == 5 && word(p + 0x438) == duration && word(p + 0x43c) == duration);
      }
      gh_actor_motion_call call = {0};
      C(!gh_actor_motion_call_open_parameters_002a8578(&call, &current, &b, mot, seq, 0, v->blend,
                                                       (uint16_t)(2 * mirror), 1) &&
        !gh_actor_motion_call_step_002a8578(&call) && call.complete &&
        current.original_call.release_previous && current.original_call.flags == 2 * mirror &&
        current.motion.offset == mot && current.sequence_offset == seq && p[0x17c3] == mirror);
      if (v->state == 0x800)
        C(current.original_call.blend_frames == 5 && current.blend_frames == 5);
      C(!memcmp(&random, &entry->b.init->random, sizeof(random)) &&
        ((unsigned)p[0x54a] | (unsigned)p[0x54b] << 8) == 62);
    }
  /* Same genuine MD1, now cover representative native reaction C1s.
   * The fixture tests the core bind, not a fabricated Take/death ledger. */
  const struct {
    unsigned action, row, blend, start, extra;
  } reactions[] = {{1, 0x774, 2, 0, 0},
                   {0x101, 0x78c, 2, 0, 0},
                   {1, 0x540, 2, 0x41200000, 0x40},
                   {0xd01, 0x360, 10, 0, 0},
                   {0xd01, 0x358, 10, 0, 0},
                   {0xd01, 0x368, 10, 0, 0}};
  for (unsigned r = 0; r < sizeof(reactions) / sizeof(*reactions); r++)
    for (unsigned mirror = 0; mirror < 2; mirror++) {
      memcpy(p, saved, n);
      model->motion_owner = old_owner;
      model->blend_globals = NULL;
      memcpy(p + 0x2f4, &reactions[r].action, 4);
      p[0x17c3] = (uint8_t)mirror;
      memcpy(p + 0x54a, &(uint16_t){50}, 2);
      memcpy(p + 0x17ac, &(uint32_t){62}, 4);
      memcpy(p + 0x17b4, &(uint32_t){12}, 4);
      memcpy(p + 0x5a8, &(uint32_t){0x3f800000}, 4);
      memcpy(p + 0x3a8, &(uint32_t){0x3f800000}, 4);
      memcpy(p + 0x444, &(uint32_t){0x3f800000}, 4);
      memset(p + 0x6ec, 0, 8);
      memset(p + 0x700, 0, 16);
      memset(p + 0x730, 0, 4);
      memset(p + 0x738, 0, 4);
      const size_t mot = word(resource.bytes + reactions[r].row),
                   seq = word(resource.bytes + reactions[r].row + 4);
      const uint16_t flags = (uint16_t)(reactions[r].extra | 2 * mirror);
      const unsigned row = reactions[r].row;
      if (reactions[r].action == 0xd01) {
        /* 257D34 decides before opening C1. Even with zero flags, the
         * other valid row in this resource is not an equivalent bind. */
        const unsigned other = row == 0x358 ? 0x368 : 0x358;
        memcpy(p + 0x3ac, &(uint16_t){row == 0x360 ? 0x18 : 0x218}, 2);
        memcpy(p + 0x17cc, &(uint32_t){0x7fc00000u}, 4);
        C(!gh_actor_motion_parameters_supported(&b, mot, seq, 0, 10, flags));
        memcpy(p + 0x17cc, &(float){row == 0x368 ? 0.0f : 1.0f}, 4);
        C(!gh_actor_motion_parameters_supported(&b, word(resource.bytes + other),
                                                word(resource.bytes + other + 4), 0, 10, flags));
        C(!gh_actor_motion_parameters_supported(&b, mot, seq, 0, 5, flags));
        C(!gh_actor_motion_parameters_supported(&b, mot, seq, 0, 10, flags ^ 2u));
      }
      C(gh_actor_motion_parameters_supported(&b, mot, seq, reactions[r].start, reactions[r].blend, flags));
      C(!gh_actor_motion_parameters_supported(&b, mot, seq, reactions[r].start, reactions[r].blend,
                                              (uint16_t)(flags | 0x80)));
      if (mirror) {
        ++entry->resource.source.generation;
        C(!gh_actor_motion_parameters_supported(&b, mot, seq, reactions[r].start, reactions[r].blend,
                                                flags));
        entry->resource = resource;
      }
      gh_actor_motion current = {.stage = 1};
      C(!gh_actor_motion_begin_parameters_002a8578(&current, &b, mot, seq, reactions[r].start,
                                                   reactions[r].blend, flags) &&
        current.bound && current.complete && current.sequence_valid && current.flags == flags &&
        current.start_frame_bits == reactions[r].start);
      gh_actor_motion_call call = {0};
      C(!gh_actor_motion_call_open_parameters_002a8578(&call, &current, &b, mot, seq, reactions[r].start,
                                                       reactions[r].blend, flags, 1) &&
        !gh_actor_motion_call_step_002a8578(&call) && call.complete &&
        current.original_call.release_previous &&
        current.original_call.start_frame_bits == reactions[r].start &&
        current.original_call.flags == flags && current.original_call.blend_frames == reactions[r].blend &&
        p[0x17c3] == mirror && ((unsigned)p[0x54a] | (unsigned)p[0x54b] << 8) == 50 &&
        !memcmp(&random, &entry->b.init->random, sizeof(random)));
      if (reactions[r].action == 0xd01) {
        /* The SEQ flags and timer now select a different row. Resuming
         * must match the actual issued pair, including its release mode. */
        p[0x2f6] = 1;
        memcpy(p + 0x3ac, &(uint16_t){row == 0x360 ? 0x218 : 0x10}, 2);
        memset(p + 0x17cc, 0, 4);
        C(model->motion_owner == &current &&
          gh_actor_motion_parameters_supported(&b, mot, seq, 0, 10, flags));
        current.original_call.candidate_offset++;
        C(!gh_actor_motion_parameters_supported(&b, mot, seq, 0, 10, flags));
        current.original_call.candidate_offset--;
        current.original_call.release_previous = 0;
        C(!gh_actor_motion_parameters_supported(&b, mot, seq, 0, 10, flags));
        current.original_call.release_previous = 1;
        C(gh_actor_motion_parameters_supported(&b, mot, seq, 0, 10, flags));
      }
    }
  puts(
      "PASS real registered R103 MD1 front774/78C, rear540 start10+40, recovery358/360/368 C1 mirror0/1; foreign generation/unknownflags reject, unchangedHP/MT/17C3");
  memcpy(p, saved, n);
  model->motion_owner = old_owner;
  model->blend_globals = old_blend;
  entry->resource = resource;
  C(!memcmp(&random, &entry->b.init->random, sizeof(random)));
  entry->b.boot_elf=prior_elf;
  entry->b.boot_elf_bytes=prior_bytes;
  free(elf);
  free(saved);
  printf(
      "PASS registered R103 MD1 %u native row pairs mirror0/1:157568 IK blend + C1 release/rebind, unchanged17C3/HP/MT, foreign owner/weapon/parameter rejection\n",
      count);
}
