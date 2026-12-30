#include "game_enemy_turn.h"
#include "game_enemy_idle_plan.h"
#include "game_enemy_stride_plan.h"
#include "game_enemy_evade_plan.h"
#include "game_enemy_destination.h"
#include "game_enemy_motion.h"
#include "elf_file_span.h"
#include "game_actor_motion_ik.h"
#include <math.h>
#include <fenv.h>
#include "game_enemy_factory.h"
#include "game_enemy_model.h"
#include "game_enemy_move.h"
#include "game_enemy_front_reaction.h"
#include "game_enemy_guard_motion.h"
#include "game_enemy_fall.h"
#include "game_enemy_attack_choice.h"
#include "game_enemy_stun_choice.h"
#include "game_enemy_wait_choice.h"
#include "game_enemy_damage.h"
#include "game_enemy_dodge.h"
#include "frame_state.h"
#include "disc.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
static void word_at(void *p,uint32_t word){memcpy(p,&word,sizeof(word));}
static uint32_t read_word(const void *p){uint32_t value;memcpy(&value,p,sizeof(value));return value;}

/* Oracle for the exercised original20D398 branches, independent of the new helper. */
static uint32_t dodge_draw(gh_game_mt *mt)
{
  uint32_t value;
  C(!gh_game_mt_next_0030f348(mt, &value));
  return value;
}
static void dodge_refund(uint8_t *p, unsigned mode, unsigned variant, int cooldown)
{
  unsigned hp = read_word(p + 0x17ac), maximum = (uint16_t)read_word(p + 0x548);
  const uint16_t kept = (uint16_t)(hp < maximum ? hp : maximum);
  memcpy(p + 0x54a, &kept, 2);
  word_at(p + 0x17c4, UINT32_MAX);
  memset(p + 0x17c8, 0, 2);
  word_at(p + 0x2f4, (variant << 24) | (mode << 8));
  if (cooldown)
    word_at(p + 0x54c, 0x40000000);
}
static void check_stride_tail(void)
{
  static const struct {
    unsigned dep, mask;
  } marks[] = {{0x200, 0x400}, {0x20e, 0x400}, {0x20f, 0},     {0x210, 0},     {0x211, 0},
               {0x212, 0x400}, {0x225, 0x400}, {0x226, 0},     {0x227, 0x400}, {0x26f, 0x400},
               {0x270, 0},     {0x274, 0},     {0x275, 0x400}, {0, 0x400},     {~0u, 0x400}};
  for (unsigned i = 0; i < sizeof(marks) / sizeof(*marks); i++)
    C(gh_enemy_stride_marks(marks[i].dep) == marks[i].mask);
  /* Independent original rank groups: heat1,2,3,4,5; rank0..6. */
  static const float limits[5][7] = {{2.25f, 16, 16, 49, 49, 49, 121},
                                     {2.25f, 2.25f, 16, 49, 49, 49, 121},
                                     {2.25f, 2.25f, 2.25f, 49, 49, 49, 121},
                                     {2.25f, 2.25f, 2.25f, 49, 49, 49, 121},
                                     {2.25f, 2.25f, 2.25f, 49, 49, 49, 121}};
  for (unsigned heat = 1; heat <= 5; heat++)
    for (unsigned rank = 0; rank <= 6; rank++) {
      const float ordinary = limits[heat - 1][rank];
      C(gh_enemy_stride_limit(0x202, rank, heat) == ordinary);
      C(gh_enemy_stride_limit(0x265, rank, heat) == (ordinary == 16 ? 1.0f : ordinary));
      C(gh_enemy_stride_limit(0x264, rank, heat) == 64.0f);
    }
  C(gh_enemy_stride_limit(0x202, 1, 0) == 16 && gh_enemy_stride_limit(0x202, 1, 6) == 16);
  C(gh_enemy_stride_limit(0x265, 1, 0) == 1 && gh_enemy_stride_limit(0x265, 1, 6) == 1);
  C(gh_enemy_stride_limit(0x202, ~0u, 1) == 121 && gh_enemy_stride_limit(0x264, ~0u, 5) == 64);
  C(gh_enemy_stride_escape(0x250, 64) == 6 && gh_enemy_stride_escape(0x251, 64) == 6);
  C(gh_enemy_stride_escape(0x250, nextafterf(64, INFINITY)) == 0xb &&
    gh_enemy_stride_escape(0x251, nextafterf(64, INFINITY)) == 0xb);
  C(gh_enemy_stride_escape(0x24f, 100) == 6 && gh_enemy_stride_escape(0x252, 100) == 6);
}

/* 4352E0 has pure double-load leaves plus linked/voice services. Compare
 * against original instructions rather than duplicating the production map. */
static void check_stride_plan(const uint8_t *elf, size_t bytes)
{
  check_stride_tail();
  gh_enemy_stride_plan plan, before, chosen;
  const uint8_t *table = gh_elf_file_span(elf, bytes, 0x4352e0, 125 * 4);
  C(table);
  unsigned pure = 0, services = 0;
  for (unsigned i = 0; i < 125; i++) {
    const unsigned pc = read_word(table + 4 * i);
    C(!gh_enemy_stride_plan_002130c8(elf, bytes, 0x202 + i, 64, &plan));
    if (pc == 0x213288) {
      C(plan.service == GH_ENEMY_STRIDE_SERVICE_LINKED_265 && plan.motion == 0x3734 &&
        plan.sequence == 0x3738 && !plan.choose_variant && plan.linked_selector == 4);
      services++;
      continue;
    }
    if (pc == 0x213320) {
      C(plan.service == GH_ENEMY_STRIDE_SERVICE_VOICE && plan.motion == 0x1bc8 && plan.sequence == 0x1bcc &&
        plan.cue_offset == 10 && !plan.choose_variant);
      services++;
      continue;
    }
    const uint8_t *leaf = gh_elf_file_span(elf, bytes, pc, 16);
    C(leaf);
    const uint32_t mot = read_word(leaf + 4),
                   seq = read_word(leaf + (read_word(leaf + 8) >> 26 == 35 ? 8 : 12));
    C(read_word(leaf) == 0x8e220304 && (mot & 0xffff0000) == 0x8c430000 &&
      (seq & 0xffff0000) == 0x8c440000 && plan.motion == (mot & 0xffff) &&
      plan.sequence == (seq & 0xffff) && plan.service == GH_ENEMY_STRIDE_SERVICE_NONE &&
      !plan.choose_variant);
    pure++;
  }
  C(pure == 121 && services == 4);
  static const unsigned deps[] = {0x200, 0x211, 0x26a, 0x270, 0x223, 0x275, UINT32_MAX};
  static const unsigned rows[] = {0xb0, 0xd00, 0x3d34, 0xd00, 0x2d48, 0x227c, 0xb0};
  for (unsigned i = 0; i < sizeof(deps) / sizeof(deps[0]); i++)
    C(!gh_enemy_stride_plan_002130c8(elf, bytes, deps[i], 0, &plan) && plan.motion == rows[i] &&
      plan.sequence == rows[i] + 4 && plan.service == GH_ENEMY_STRIDE_SERVICE_NONE);
  C(!gh_enemy_stride_plan_002130c8(elf, bytes, 0x265, 64, &plan) && !plan.choose_variant);
  before = plan;
  chosen = plan;
  C(gh_enemy_stride_plan_select_002130c8(&plan, 1, &chosen) != GH_ACTOR_MOTION_OK &&
    !memcmp(&before, &chosen, sizeof(chosen)));
  C(!gh_enemy_stride_plan_002130c8(elf, bytes, 0x265, nextafterf(64, INFINITY), &plan) &&
    plan.choose_variant);
  C(!gh_enemy_stride_plan_select_002130c8(&plan, 0, &chosen) && chosen.sequence == 0x3738 &&
    chosen.linked_selector == 4);
  C(!gh_enemy_stride_plan_select_002130c8(&plan, 1, &chosen) && chosen.sequence == 0x373c &&
    chosen.linked_selector == 5);
  before = chosen;
  C(gh_enemy_stride_plan_select_002130c8(&plan, 2, &chosen) != GH_ACTOR_MOTION_OK &&
    !memcmp(&before, &chosen, sizeof(chosen)));
  C(gh_enemy_stride_plan_002130c8(elf, bytes, 0x202, 0, NULL) == GH_ACTOR_MOTION_ARGUMENT);
  C(gh_enemy_stride_plan_002130c8(elf, 0, 0x202, 0, &chosen) == GH_ACTOR_MOTION_BOUNDS &&
    !memcmp(&before, &chosen, sizeof(chosen)));
  uint8_t *copy = malloc(bytes);
  C(copy);
  memcpy(copy, elf, bytes);
  const size_t offset = (size_t)(table - elf);
  const uint32_t saved = read_word(copy + offset);
  word_at(copy + offset, 0x2131ac);
  C(gh_enemy_stride_plan_002130c8(copy, bytes, 0x202, 0, &chosen) == GH_ACTOR_MOTION_UNSUPPORTED &&
    !memcmp(&before, &chosen, sizeof(chosen)));
  word_at(copy + offset, saved);
  C(gh_enemy_stride_plan_002130c8(copy, offset + 125 * 4 - 1, 0x202, 0, &chosen) ==
        GH_ACTOR_MOTION_BOUNDS &&
    !memcmp(&before, &chosen, sizeof(chosen)));
  free(copy);
}

/* Decode the original load/float leaves independently of the native plan map.
 * The bounded walk ends before 2151E4's variant/call publication. */
static void check_evade_leaf(const uint8_t *elf, size_t bytes, unsigned pc, const gh_enemy_evade_plan *plan)
{
  unsigned immediate = 0, motion = 0, sequence = 0, target = 0;
  float duration = 0, scalar = 1, f0 = 1;
  for (unsigned steps = 0; pc != 0x2151e4; steps++) {
    C(steps < 64);
    const uint8_t *code = gh_elf_file_span(elf, bytes, pc, 4);
    C(code);
    const uint32_t op = read_word(code);
    const unsigned delayed = target;
    target = 0;
    if ((op & 0xffff0000u) == 0x3c010000u)
      immediate = (op & 0xffffu) << 16;
    else if ((op & 0xffff0000u) == 0x34210000u)
      immediate |= op & 0xffffu;
    else if (op == 0x44810000u)
      memcpy(&f0, &immediate, 4);
    else if (op == 0x4481a000u)
      memcpy(&duration, &immediate, 4);
    else if (op == 0xe6000604u)
      scalar = f0;
    else if ((op & 0xffff0000u) == 0x8c430000u)
      motion = op & 0xffffu;
    else if ((op & 0xffff0000u) == 0x8c440000u)
      sequence = op & 0xffffu;
    else if ((op & 0xffff0000u) == 0x10000000u)
      target = pc + 4 + 4 * (int16_t)op;
    else
      C(op == 0x8e020304u || op == 0x00629021u || op == 0x00828821u);
    pc = delayed ? delayed : pc + 4;
  }
  C(motion && sequence && plan->motion == motion && plan->sequence == sequence &&
    plan->duration == duration && plan->scale == scalar && plan->service == 0);
}

static void check_evade_plan(const uint8_t *elf, size_t bytes)
{
  gh_enemy_evade_plan plan, before;
  const uint8_t *table = gh_elf_file_span(elf, bytes, 0x436120, 122 * 4);
  C(table);
  unsigned pure = 0, special = 0;
  for (unsigned i = 0; i < 122; i++) {
    const unsigned dep = 0x205 + i, pc = read_word(table + 4 * i);
    C(!gh_enemy_evade_plan_00214de0(elf, bytes, dep, 0, 0, &plan));
    if (dep == 0x252 || dep == 0x256 || dep == 0x27e || dep == 0x278 || dep == 0x279) {
      C(pc == (dep == 0x252 ? 0x214f30u : dep == 0x256 ? 0x214f88u : dep == 0x27e ? 0x214ff0u : 0x2150c0u));
      special++;
    } else {
      check_evade_leaf(elf, bytes, pc, &plan);
      pure++;
    }
  }
  C(pure == 117 && special == 5);
  for (unsigned odd = 0; odd < 2; odd++)
    for (unsigned hot = 0; hot < 2; hot++) {
      C(!gh_enemy_evade_plan_00214de0(elf, bytes, 0x252, odd, hot, &plan) &&
        plan.motion == (odd ? 0x10dcu : 0x10f4u) && plan.sequence == plan.motion + 4 &&
        plan.duration == 3 && plan.scale == 1.2f && plan.service == GH_ENEMY_EVADE_VARIANT);
      for (unsigned dep = 0x256; dep <= 0x27e; dep += 0x28) {
        C(!gh_enemy_evade_plan_00214de0(elf, bytes, dep, odd, hot, &plan) &&
          plan.motion == (odd ? 0x2b8cu : 0x25d4u) &&
          plan.sequence == plan.motion + (odd && (dep == 0x27e || hot) ? 8u : 4u) &&
          plan.duration == (odd ? 1.0f : 2.0f) && plan.scale == 1.3f &&
          plan.service == GH_ENEMY_EVADE_GUARD);
      }
      C(!gh_enemy_evade_plan_00214de0(elf, bytes, 0x279, odd, hot, &plan) && plan.motion == 0x2004 &&
        plan.sequence == 0x2008 && plan.duration == 5 && plan.scale == 1 &&
        plan.service == GH_ENEMY_EVADE_LINKED);
      C(!gh_enemy_evade_plan_00214de0(elf, bytes, 0x278, odd, hot, &plan) && plan.motion == 0x2004 &&
        plan.sequence == 0x2008 && plan.duration == 5 && plan.scale == 1 && plan.service == 0);
    }
  static const unsigned defaults[] = {0, 0x200, 0x204, 0x27f, UINT32_MAX};
  for (unsigned i = 0; i < sizeof(defaults) / sizeof(*defaults); i++) {
    C(!gh_enemy_evade_plan_00214de0(elf, bytes, defaults[i], 0, 0, &plan));
    check_evade_leaf(elf, bytes, 0x214eac, &plan);
  }
  gh_enemy_evade_exit tail;
  C(!gh_enemy_evade_exit_00215300(elf, bytes, 0x200, 13, &tail) && tail == GH_EVADE_PARITY);
  C(!gh_enemy_evade_exit_00215300(elf, bytes, 0x228, 13, &tail) && tail == GH_EVADE_DISTANCE);
  C(!gh_enemy_evade_exit_00215300(elf, bytes, 0x205, 0, &tail) && tail == GH_EVADE_ESCORT);
  C(!gh_enemy_evade_exit_00215300(elf, bytes, 0x208, 0, &tail) && tail == GH_EVADE_OBJECT);
  C(!gh_enemy_evade_exit_00215300(elf, bytes, 0x211, 0, &tail) && tail == GH_EVADE_RESET);
  C(!gh_enemy_evade_exit_00215300(elf, bytes, 0x214, 0, &tail) && tail == GH_EVADE_PAIRED);
  C(!gh_enemy_evade_exit_00215300(elf, bytes, 0x21c, 0, &tail) && tail == GH_EVADE_SHIELD);
  C(!gh_enemy_evade_exit_00215300(elf, bytes, 0x276, 0, &tail) && tail == GH_EVADE_ROUTE);
  C(!gh_enemy_evade_exit_00215300(elf, bytes, 0x256, 0, &tail) && tail == GH_EVADE_GUARD);
  C(!gh_enemy_evade_exit_00215300(elf, bytes, 0x250, 9, &tail) && tail == GH_EVADE_RESET);
  C(!gh_enemy_evade_exit_00215300(elf, bytes, 0x250, 9.01f, &tail) && tail == GH_EVADE_DIRECT_DRAW);
  C(gh_enemy_evade_exit_00215300(elf, bytes, 0x250, NAN, &tail) == GH_ACTOR_MOTION_BOUNDS &&
    tail == GH_EVADE_DIRECT_DRAW);
  C(gh_enemy_evade_exit_00215300(elf, bytes, 0x251, 10, &tail) == GH_ACTOR_MOTION_UNSUPPORTED &&
    tail == GH_EVADE_DIRECT_DRAW);
  C(gh_enemy_evade_exit_00215300(elf, 0, 0x200, 0, &tail) == GH_ACTOR_MOTION_BOUNDS);
  C(!gh_enemy_evade_exit_00215300(NULL, 0, 0x27f, 0, &tail) && tail == GH_EVADE_RESET);
  before = plan;
  C(gh_enemy_evade_plan_00214de0(elf, bytes, 0x205, 0, 0, NULL) == GH_ACTOR_MOTION_ARGUMENT);
  C(gh_enemy_evade_plan_00214de0(elf, bytes, 0x205, 2, 0, &plan) == GH_ACTOR_MOTION_ARGUMENT &&
    !memcmp(&before, &plan, sizeof(plan)));
  C(gh_enemy_evade_plan_00214de0(elf, bytes, 0x205, 0, 2, &plan) == GH_ACTOR_MOTION_ARGUMENT &&
    !memcmp(&before, &plan, sizeof(plan)));
  C(gh_enemy_evade_plan_00214de0(elf, 0, 0x205, 0, 0, &plan) == GH_ACTOR_MOTION_BOUNDS &&
    !memcmp(&before, &plan, sizeof(plan)));
  uint8_t *copy = malloc(bytes);
  C(copy);
  memcpy(copy, elf, bytes);
  const size_t offset = (size_t)(table - elf);
  const unsigned saved = read_word(copy + offset);
  word_at(copy + offset, 0x214eadu);
  C(gh_enemy_evade_plan_00214de0(copy, bytes, 0x205, 0, 0, &plan) == GH_ACTOR_MOTION_UNSUPPORTED &&
    !memcmp(&before, &plan, sizeof(plan)));
  word_at(copy + offset, saved);
  C(gh_enemy_evade_plan_00214de0(copy, offset + 122 * 4 - 1, 0x205, 0, 0, &plan) ==
        GH_ACTOR_MOTION_BOUNDS &&
    !memcmp(&before, &plan, sizeof(plan)));
  free(copy);
}

/* Exercise original tables, including signed underflow/default and effect leaves. */
static void check_idle_plan(const uint8_t *elf, size_t bytes)
{
  gh_enemy_idle_plan plan, before;
  for (unsigned turn = 0; turn < 2; ++turn)
    for (unsigned negative = 0; negative < 2; ++negative)
      for (unsigned dep = 0x200; dep <= 0x27f; ++dep)
        C(!gh_enemy_idle_plan_00211c08(elf, bytes, dep, turn, negative, 0, &plan) && plan.motion &&
          plan.sequence == plan.motion + 4);
  C(!gh_enemy_idle_plan_00211c08(elf, bytes, 0x20f, 1, 1, 0, &plan) && plan.motion == 0xd18);
  C(!gh_enemy_idle_plan_00211c08(elf, bytes, 0x20f, 1, 0, 0, &plan) && plan.motion == 0xd20);
  C(!gh_enemy_idle_plan_00211c08(elf, bytes, 0x211, 0, 0, 0, &plan) && plan.motion == 0x244c);
  C(!gh_enemy_idle_plan_00211c08(elf, bytes, 0x278, 0, 0, 0, &plan) && plan.motion == 0x1fb0 &&
    plan.service == GH_ENEMY_IDLE_SERVICE_279);
  C(!gh_enemy_idle_plan_00211c08(elf, bytes, 0x265, 0, 0, 0, &plan) && plan.motion == 0x3724 &&
    plan.service == GH_ENEMY_IDLE_SERVICE_265_IDLE);
  C(!gh_enemy_idle_plan_00211c08(elf, bytes, 0x265, 1, 1, 0, &plan) && plan.motion == 0x3734 &&
    plan.service == GH_ENEMY_IDLE_SERVICE_265_TURN);
  C(!gh_enemy_idle_plan_00211c08(elf, bytes, 0x21f, 0, 0, 0, &plan) && plan.motion == 0x3418);
  C(!gh_enemy_idle_plan_00211c08(elf, bytes, 0x21f, 0, 0, 0x100000, &plan) && plan.motion == 0x350c &&
    plan.sequence == 0x3510);
  C(!gh_enemy_idle_plan_00211c08(elf, bytes, UINT32_MAX, 1, 0, 0, &plan) && plan.motion == 0xb0);
  before = plan;
  C(gh_enemy_idle_plan_00211c08(elf, bytes, 0x202, 0, 0, 0, NULL) == GH_ACTOR_MOTION_ARGUMENT);
  C(gh_enemy_idle_plan_00211c08(elf, bytes, 0x202, 2, 0, 0, &plan) == GH_ACTOR_MOTION_ARGUMENT &&
    !memcmp(&before, &plan, sizeof(plan)));
  C(gh_enemy_idle_plan_00211c08(elf, 0, 0x202, 0, 0, 0, &plan) == GH_ACTOR_MOTION_BOUNDS &&
    !memcmp(&before, &plan, sizeof(plan)));
  uint8_t *copy = malloc(bytes);
  C(copy);
  memcpy(copy, elf, bytes);
  for (unsigned table = 0; table < 3; ++table) {
    const unsigned address = table == 0 ? 0x434c70 : table == 1 ? 0x434e70 : 0x435070;
    const uint8_t *span = gh_elf_file_span(copy, bytes, address, 125 * 4);
    C(span);
    const size_t offset = (size_t)(span - copy);
    const uint32_t saved = read_word(copy + offset);
    word_at(copy + offset, 0x211cbd);
    C(gh_enemy_idle_plan_00211c08(copy, bytes, 0x202, table != 0, table == 1, 0, &plan) ==
          GH_ACTOR_MOTION_UNSUPPORTED &&
      !memcmp(&before, &plan, sizeof(plan)));
    word_at(copy + offset, saved);
    C(gh_enemy_idle_plan_00211c08(copy, offset + 125 * 4 - 1, 0x202, table != 0, table == 1, 0, &plan) ==
          GH_ACTOR_MOTION_BOUNDS &&
      !memcmp(&before, &plan, sizeof(plan)));
  }
  C(!memcmp(copy, elf, bytes));
  free(copy);
}

static void check_dodge(const uint8_t *elf, size_t bytes)
{
  const uint8_t *table = gh_elf_file_span(elf, bytes, 0x4322c0, 0x55 * 4);
  C(table);
  C(read_word(table) == 0x20d51c && read_word(table + 4 * 6) == 0x20d50c &&
    read_word(table + 4 * 8) == 0x20d4f4 && read_word(table + 4 * 10) == 0x20d3ec &&
    read_word(table + 4 * (0x2d - 1)) == 0x20d51c);
  static const struct {
    unsigned effect, selector, rank, heat, route;
  } cases[] = {{1, 0, 1, 0, 0}, {1, 0, 2, 0, 0},          {1, 1, 1, 0, 0},    {1, 1, 2, 0, 0},
               {1, 2, 2, 0, 0}, {7, 0, 2, 0, 0},          {7, 1, 2, 0, 0},    {7, 2, 2, 0, 0},
               {9, 0, 2, 0, 0}, {9, 1, 2, 0, 0},          {9, 2, 2, 0, 0},    {0xb, 3, 2, 0, 0},
               {7, 3, 1, 0, 0}, {7, 3, 2, 0, 0x04000000}, {0x2d, 3, 2, 0, 0}, {0x2d, 3, 2, 0, 0x04000000},
               {7, 3, 2, 1, 0}, {7, 3, 2, 1, 0x04000000}};
  unsigned direct = 0, retained = 0;
  for (unsigned c = 0; c < sizeof(cases) / sizeof(cases[0]); c++)
    for (unsigned seed = 1; seed <= 32; seed++) {
      uint8_t p[0x1980] = {0}, expected[sizeof(p)], player[0x600] = {0};
      word_at(p + 0x548, 0x00280064);
      word_at(p + 0x17ac, 80);
      word_at(p + 0x564, 0x250);
      word_at(p + 0x2f4, 0x03011500);
      word_at(p + 0x17c4, 77);
      p[0x17c8] = 9;
      p[0x17ba] = (uint8_t)cases[c].selector;
      p[0x17b9] = 2;
      word_at(p + 0x16d4, cases[c].route);
      memcpy(expected, p, sizeof(p));
      gh_game_mt actual;
      gh_game_mt_seed_0030f2b0(&actual, seed);
      gh_game_mt wanted = actual;
      int selected = 0, chosen = 0;
      const unsigned effect = cases[c].effect, selector = cases[c].selector, rank = cases[c].rank;
      const uint32_t leaf = read_word(table + 4 * (effect - 1));
      if (leaf != 0x20d3ec && !(leaf == 0x20d50c && selector != 3) && !(leaf == 0x20d4f4 && selector < 2) &&
          (!cases[c].heat || (cases[c].route & 0x04000000))) {
        if (selector < 3) {
          if (rank >= 2) {
            if (!selector) {
              chosen = gh_frame_unit_bits_0030f518_word(dodge_draw(&wanted)) < 0x3e4ccccdu;
              if (chosen)
                dodge_refund(expected, 0xa, 0, 0);
            } else {
              chosen = (dodge_draw(&wanted) & 3u) == 0;
              if (chosen)
                dodge_refund(expected, 0x70, 0, 1);
            }
          }
        } else {
          int s1 = 0, early = 0;
          if (cases[c].route & 0x04000000) {
            s1 = 1;
            if (gh_frame_unit_bits_0030f518_word(dodge_draw(&wanted)) < 0x3e19999au)
              early = 1;
          }
          if (!early) {
            if (!(dodge_draw(&wanted) & 3u))
              s1 = 1;
            if (effect == 0x2d) {
              s1 = 1;
              if (gh_frame_unit_bits_0030f518_word(dodge_draw(&wanted)) < 0x3e800000u)
                early = 1;
            }
          }
          if (early) {
            word_at(expected + 0x2f4, 0xa00);
            chosen = 1;
            direct++;
          } else if (s1) {
            dodge_refund(expected, 0x70, leaf == 0x20d50c, 1);
            chosen = 1;
            retained++;
          }
        }
      }
      C(!gh_enemy_dodge_0020d398(elf, bytes, p, player, cases[c].heat, effect, rank, &actual, &selected) &&
        selected == chosen && !memcmp(p, expected, sizeof(p)) && !memcmp(&actual, &wanted, sizeof(actual)));
    }
  C(direct && retained); /* selector3 float hit keeps HP/cooldown/17C4/17C8 unchanged */
  /* Fixed MT examples on the same Take. The first three unit values
  * of seed 1 are about .417, .997 and .720. Seed 7 starts below .2. */
  static const struct {
    unsigned seed, selector, dependency, action, draws;
  } special[] = {{1, 0, 0x227, 0x11500, 2},   /* D5A8 and D5D0 both decline */
                 {7, 0, 0x220, 0x1001200, 1}, /* D64C refunds a transformed actor */
                 {1, 1, 0x227, 0x7000, 3},    /* second integer draw at D790 */
                 {1, 2, 0x227, 0x7000, 2},    /* D808 sets s1 on the float miss */
                 {3, 2, 0x227, 0xa00, 2}};
  for (unsigned i = 0; i < sizeof(special) / sizeof(special[0]); i++) {
    uint8_t p[0x1980] = {0}, player[0x600] = {0};
    word_at(p + 0x548, 0x00280064);
    word_at(p + 0x17ac, 120);
    word_at(p + 0x564, special[i].dependency);
    word_at(p + 0x2f4, 0x11500);
    p[0x17ba] = (uint8_t)special[i].selector;
    p[0x17b9] = 2;
    gh_game_mt actual;
    gh_game_mt_seed_0030f2b0(&actual, special[i].seed);
    int selected = -1;
    C(!gh_enemy_dodge_0020d398(elf, bytes, p, player, 0, 0x2d, 2, &actual, &selected));
    C(actual.index == special[i].draws && read_word(p + 0x2f4) == special[i].action &&
      selected == (special[i].action != 0x11500) && read_word(p + 0x548) >> 16 == (selected ? 100u : 40u));
  }
  /* D3FC bypasses facing/SEQ100 when status40000 is set. At D964 the
   * second draw tests .1: seed3 hits; seed1 misses and D99C still sets s1. */
  for (unsigned hit = 0; hit < 2; hit++) {
    uint8_t p[0x1980] = {0}, expected[sizeof(p)], player[0x600] = {0};
    word_at(p + 0x548, 0x00280064);
    word_at(p + 0x17ac, 80);
    word_at(p + 0x564, 0x250);
    word_at(p + 0x2f4, 0x03011500);
    word_at(p + 0x16d4, 0x40000);
    word_at(p + 0x760, 0x40000000);
    word_at(p + 0x3ac, 0x100);
    word_at(p + 0x54c, 0x3f400000);
    word_at(p + 0x17c4, 77);
    p[0x17c8] = 9;
    p[0x17c9] = 6;
    p[0x17ba] = 3;
    memcpy(expected, p, sizeof(p));
    gh_game_mt actual;
    gh_game_mt_seed_0030f2b0(&actual, hit ? 3 : 1);
    gh_game_mt wanted = actual;
    const uint32_t integer = dodge_draw(&wanted), floating = dodge_draw(&wanted);
    C(integer == (hit ? 0x8d01176au : 0x6ac1f425u) && (integer & 3u) != 0 &&
      floating == (hit ? 0x121b0698u : 0xff4780ebu) &&
      (gh_frame_unit_bits_0030f518_word(floating) < 0x3dcccccdu) == (int)hit);
    if (hit)
      word_at(expected + 0x2f4, 0xa00); /* no HP/cooldown/C4/C8 writes */
    else
      dodge_refund(expected, 0x70, 1, 1);
    int selected = -1;
    C(!gh_enemy_dodge_0020d398(elf, bytes, p, player, 0, 7, 2, &actual, &selected) && selected == 1 &&
      !memcmp(p, expected, sizeof(p)) && !memcmp(&actual, &wanted, sizeof(actual)));
  }
  /* D64C/D758/D87C refund transformed HP, select12/variant1 and retain
   * the existing cooldown. Cover both below-maximum and clamped snapshots. */
  for (unsigned selector = 0; selector < 3; selector++)
    for (unsigned clamped = 0; clamped < 2; clamped++) {
      uint8_t p[0x1980] = {0}, expected[sizeof(p)], player[0x600] = {0};
      word_at(p + 0x548, 0x00280064);
      word_at(p + 0x17ac, clamped ? 120 : 80);
      word_at(p + 0x564, selector == 1 ? 0x221 : selector == 2 ? 0x222 : 0x220);
      word_at(p + 0x2f4, 0x03011500);
      word_at(p + 0x54c, 0x3f400000);
      word_at(p + 0x17c4, 77);
      p[0x17c8] = 9;
      p[0x17c9] = 6;
      p[0x17ba] = (uint8_t)selector;
      p[0x17b9] = 2;
      memcpy(expected, p, sizeof(p));
      dodge_refund(expected, 0x12, 1, 0);
      gh_game_mt actual;
      gh_game_mt_seed_0030f2b0(&actual, selector ? 3 : 7);
      gh_game_mt wanted = actual;
      if (selector)
        C(dodge_draw(&wanted) == 0x8d01176au); /* initial integer miss */
      const uint32_t floating = dodge_draw(&wanted);
      C(floating == (selector ? 0x121b0698u : 0x1388f0afu) &&
        gh_frame_unit_bits_0030f518_word(floating) < 0x3e4ccccdu);
      int selected = -1;
      C(!gh_enemy_dodge_0020d398(elf, bytes, p, player, 0, 0x2d, 2, &actual, &selected) && selected == 1 &&
        !memcmp(p, expected, sizeof(p)) && !memcmp(&actual, &wanted, sizeof(actual)) &&
        read_word(p + 0x54c) == 0x3f400000 && read_word(p + 0x17c4) == UINT32_MAX &&
        !(read_word(p + 0x17c8) & 0xffffu));
    }
  for (unsigned bad = 0; bad < 8; bad++) {
    uint8_t p[0x1980] = {0}, before[sizeof(p)], player[0x600] = {0};
    word_at(p + 0x548, 0x00280064);
    word_at(p + 0x17ac, 80);
    word_at(p + 0x564, 0x250);
    p[0x17ba] = 3;
    if (bad == 0)
      word_at(p + 0x1740, 0x3f800000);
    if (bad == 1)
      word_at(p + 0x17cc, 0x3f800000);
    if (bad == 2)
      word_at(p + 0x17ac, 0);
    if (bad == 3)
      word_at(p + 0x760, 0x40000000);
    if (bad == 4)
      word_at(p + 0x3ac, 0x100);
    if (bad == 5)
      word_at(p + 0x3ac, 8);
    if (bad == 6)
      word_at(p + 0x16d0, 0x800000);
    memcpy(before, p, sizeof(p));
    gh_game_mt mt;
    gh_game_mt_seed_0030f2b0(&mt, 3);
    const gh_game_mt old = mt;
    int selected = 0;
    if (bad == 7)
      C(gh_enemy_dodge_0020d398(elf, (size_t)(table - elf) + 3, p, player, 0, 1, 2, &mt, &selected) != 0);
    else
      C(!gh_enemy_dodge_0020d398(elf, bytes, p, player, 0, 1, 2, &mt, &selected) && !selected);
    C(!memcmp(before, p, sizeof(p)) && !memcmp(&old, &mt, sizeof(mt)));
  }
  puts(
      "PASS original20D398 table classes,selectors0..3,Give2D,float/no-refund and retained s1,precise MT and atomic bounds");
}

/* 21FEF8 dispatches through the original 437980 table. Resource offsets
 * select the motion and sequence; 2609E0/9F8 bind the two hit records. */
static void check_combo_opening(const uint8_t *elf, size_t bytes)
{
  /* 221278, 2213B4 and 221078/22116C have distinct writes and draw order. */
  {
    gh_combo_conditions actor = {
        .held_shield = 0, .distance = 4.0f, .count_186b = 0, .flags_16d4 = 0, .attached_708 = 0};
    gh_game_mt mt;
    gh_game_mt_seed_0030f2b0(&mt, 2);
    const gh_game_mt before = mt;
    gh_combo_opening o = {0};
    for (unsigned kind = 0x275; kind <= 0x276; kind++)
      for (unsigned hot = 0; hot < 2; hot++)
        for (unsigned flag = 0; flag < 2; flag++) {
          actor.flags_16d4 = flag ? 0x80u : 0u;
          C(gh_enemy_combo_opening_0021fef8(elf, bytes, kind, hot ? 5 : 1, &actor, &mt, &o));
          C(o.blend == 10 && o.turn_delay_bits == 0x42200000u && !memcmp(&mt, &before, sizeof(mt)) &&
            o.write_flags == (flag ? 6u : 5u) && o.followup == !flag);
          if (flag) {
            C(o.motion == 0x22ec && o.sequence == (hot ? 0x22f4u : 0x22f0u));
            for (unsigned j = 0; j < 2; j++)
              C(o.hit[j].power == 50 && o.hit[j].shape == 10 && o.hit[j].kind == 0x3e &&
                o.hit[j].bank == -1 && !o.hit[j].cue);
          } else
            C(o.motion == 0x2304 && o.sequence == 0x2308 && o.ticks == 55);
        }
    unsigned seen[2] = {0};
    for (unsigned seed = 1; seed <= 8; seed++) {
      gh_game_mt_seed_0030f2b0(&mt, seed);
      gh_game_mt expected = mt;
      uint32_t draw;
      C(!gh_game_mt_next_0030f348(&expected, &draw));
      const unsigned bit = draw & 1u;
      seen[bit]++;
      C(gh_enemy_combo_opening_0021fef8(elf, bytes, 0x27e, 5, &actor, &mt, &o));
      C(o.motion == (bit ? 0x2c60u : 0x29d8u) && o.sequence == (bit ? 0x2c68u : 0x29dcu) &&
        o.ticks == (bit ? 80u : 40u) && o.blend == 3 && o.turn_delay_bits == 0x41f00000u &&
        o.write_flags == 3 && o.hit[0].power == 30 && o.hit[0].shape == 0 && o.hit[0].kind == 0x37 &&
        o.hit[0].bank == -1 && o.hit[1].power == 50 && o.hit[1].shape == 2 && o.hit[1].kind == 0x3e &&
        o.hit[1].bank == -1 && !memcmp(&mt, &expected, sizeof(mt)));
      for (unsigned kind = 0; kind < 2; kind++)
        for (unsigned hot = 0; hot < 2; hot++) {
          gh_game_mt_seed_0030f2b0(&mt, seed);
          expected = mt;
          C(!gh_game_mt_next_0030f348(&expected, &draw));
          C(gh_enemy_combo_opening_0021fef8(elf, bytes, kind ? 0x21f : 0x209, hot ? 5 : 1, &actor, &mt,
                                            &o));
          C(o.effect_bank == (kind ? 0x77u : 0x61u) &&
            o.effect_index == (kind ? ((draw & 1u) ? (hot ? 0xdu : 0xcu) : (hot ? 0x12u : 0x11u))
                                    : ((draw & 1u) ? (hot ? 0x10u : 0xfu) : (hot ? 0xeu : 0xdu))) &&
            !memcmp(&mt, &expected, sizeof(mt)));
        }
    }
    C(seen[0] && seen[1]);
    gh_game_mt_seed_0030f2b0(&mt, 2);
    const gh_game_mt fixed = mt;
    C(gh_enemy_combo_opening_0021fef8(elf, bytes, 0x256, 1, &actor, &mt, &o) && o.motion == 0x2c60 &&
      o.sequence == 0x2c68 && o.ticks == 80 && o.blend == 3 && o.turn_delay_bits == 0x41f00000u &&
      o.write_flags == 3 && !memcmp(&mt, &fixed, sizeof(mt)));
  }

  /* 437980 -> 2206D8 then 437B80, except when the held shield takes priority. */
  gh_game_mt state;
  gh_game_mt_seed_0030f2b0(&state, 2);
  const gh_game_mt initial = state;
  gh_combo_conditions c = {.held_shield=1,.distance=4.0f};
  gh_combo_opening result;
  C(gh_enemy_combo_opening_0021fef8(elf, bytes, 0x21c, 2, &c, &state, &result) && result.motion == 0x11c4 &&
    result.sequence == 0x11c8 && result.ticks == 80 && !result.shield_state && result.hit[0].shape == 9 &&
    result.hit[1].shape == 8);
  C(gh_enemy_combo_opening_0021fef8(elf, bytes, 0x21c, 3, &c, &state, &result) && result.motion == 0x117c &&
    result.shield_state == 0x40600 && result.hit[1].cue == 0xf5);
  C(gh_enemy_combo_opening_0021fef8(elf, bytes, 0x21e, 5, &c, &state, &result) && result.motion == 0x11d0 &&
    result.sequence == 0x11d8 && !result.shield_state);
  c.distance = 4.01f;
  C(gh_enemy_combo_opening_0021fef8(elf, bytes, 0x21e, 5, &c, &state, &result) &&
    result.shield_state == 0x1040600 && result.sequence == 0x1184 && result.ticks == 50);
  c.held_shield = 0;
  c.count_186b = 5;
  C(gh_enemy_combo_opening_0021fef8(elf, bytes, 0x21a, 5, &c, &state, &result) && result.motion == 0x1140 &&
    result.ticks == 50 && result.hit[1].shape == 0);
  c.count_186b = 6;
  C(gh_enemy_combo_opening_0021fef8(elf, bytes, 0x21a, 5, &c, &state, &result) && result.motion == 0x11b8 &&
    result.ticks == 70 && result.hit[1].shape == 8);
  C(!memcmp(&state, &initial, sizeof(state)));
  gh_game_mt control = initial;
  uint32_t sample;
  C(!gh_game_mt_next_0030f348(&control, &sample));
  C(gh_enemy_combo_opening_0021fef8(elf, bytes, 0x249, 1, &c, &state, &result) &&
    result.motion == ((sample & 1u) ? 0x11d0 : 0x11b8) && !memcmp(&state, &control, sizeof(state)));
  C(!gh_game_mt_next_0030f348(&control, &sample));
  C(gh_enemy_combo_opening_0021fef8(elf, bytes, 0x21f, 5, &c, &state, &result) &&
    result.motion == ((sample & 1u) ? 0x3550 : 0x3570) && result.hit[1].power == 30 &&
    result.hit[0].cue == 0xf0 && !memcmp(&state, &control, sizeof(state)));

  const uint8_t *table = gh_elf_file_span(elf, bytes, 0x437980, 127 * 4);
  C(table && read_word(table) == 0x21ff40);
  /* Check the table domain against the shared decoder. These are
   * structural invariants, independent of the number of spawn points. */
  for (unsigned i = 0; i < 127; i++) {
    gh_game_mt probe = initial;
    const gh_combo_conditions none = {0};
    gh_combo_opening op;
    C(gh_enemy_combo_opening_0021fef8(elf, bytes, 0x200 + i, 1, &none, &probe, &op));
    C(op.motion &&
      (op.sequence == op.motion + 4 || op.sequence == op.motion + 8 ||
       (op.motion == 0x700 && op.sequence == 0x6cc)) &&
      (op.blend == 10 || op.blend == 3) && op.write_flags && !(op.write_flags & ~7u));
    if (read_word(table + 4 * i) == 0x21ff40)
      C(op.motion == 0x138 && op.sequence == 0x13c && op.ticks == 50 &&
        !memcmp(&probe, &initial, sizeof(probe)));
  }
  gh_combo_conditions linked = {.attached_708 = 1};
  C(gh_enemy_combo_opening_0021fef8(elf, bytes, 0x213, 5, &linked, &state, &result) &&
    result.motion == 0x2f34 && result.object_state == 0x011a0700 && result.hit[1].kind == 0x3e);
  C(gh_enemy_combo_opening_0021fef8(elf, bytes, 0x217, 1, &linked, &state, &result) &&
    result.sequence == 0x2f38 && result.object_state == 0x001a0700);
  C(gh_enemy_combo_opening_0021fef8(elf, bytes, 0x223, 5, NULL, &state, &result) &&
    result.sequence == 0x2dd8 && result.ticks == 58 && result.turn_delay_bits == 0x41f00000 &&
    result.hit[0].shape == 0x2e && result.hit[1].shape == 0x2d);
  for (unsigned i = 0, seen = 0; seen != 15; i++) {
    C(i < 64);
    C(!gh_game_mt_next_0030f348(&control, &sample));
    C(gh_enemy_combo_opening_0021fef8(elf, bytes, 0x252, 5, NULL, &state, &result));
    unsigned pick = sample & 3u;
    seen |= 1u << pick;
    C(!memcmp(&state, &control, sizeof(state)) &&
      result.ticks == (pick == 0   ? 50u
                       : pick == 1 ? 80u
                                   : 70u) &&
      result.hit[0].shape == (pick ? 9u : 0u) && result.hit[1].shape == (pick ? 8u : 0u));
  }
  static const struct {
    unsigned kind, leaf;
  } cases[] = {{0x200, 0x21ff40}, {0x204, 0x220130}, {0x22a, 0x2204e8},
               {0x250, 0x220e0c}, {0x260, 0x220e88}, {0x23b, 0x21ffb0},
               {0x20c, 0x220dcc}, {0x218, 0x221480}, {0x23a, 0x2201a0}};
  for (unsigned i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
    unsigned kind = cases[i].kind;
    C(read_word(table + 4 * (kind - 0x200)) == cases[i].leaf);
    for (unsigned heat = 1; heat <= 5; heat += 4)
      for (unsigned seed = 1; seed <= 8; seed++) {
        gh_game_mt actual;
        gh_game_mt_seed_0030f2b0(&actual, seed);
        if (seed & 1)
          for (unsigned j = 0; j < 623; j++) {
            uint32_t d;
            C(!gh_game_mt_next_0030f348(&actual, &d));
          }
        gh_game_mt expected = actual;
        uint32_t draw = 0;
        unsigned motion = 0, seq = 0, ticks = 0;
        gh_combo_hit a = {5, 0, 61, -1, 0}, b = {10, 0, 55, -1, 0};
        if (kind == 0x200) {
          motion = 0x138;
          seq = heat == 5 ? 0x140 : 0x13c;
          ticks = 50;
        } else if (kind == 0x204) {
          motion = 0x1ec;
          seq = 0x1f4;
          ticks = 100;
          a = (gh_combo_hit){10, 9, 55, -1, 0};
          b = (gh_combo_hit){10, 8, 55, -1, 0};
        } else if (kind == 0x23b || kind == 0x20c) {
          motion = kind == 0x23b ? 0x138 : 0x1f00;
          seq = motion + 4;
          ticks = 50;
          if (kind == 0x20c)
            a = b = (gh_combo_hit){5, 0, 61, 0, 0xf0};
        } else if (kind == 0x218 || kind == 0x23a) {
          C(!gh_game_mt_next_0030f348(&expected, &draw));
          const unsigned n = draw & 3u;
          static const unsigned rows[][4] = {{0x138, 0x6c4, 0x168, 0x700},
                                             {0x3b60, 0x3b6c, 0x3b78, 0x3b84}};
          static const unsigned durations[][4] = {{50, 50, 60, 75}, {75, 80, 110, 95}};
          motion = rows[kind == 0x218][n];
          ticks = durations[kind == 0x218][n];
          seq = heat == 5 ? (motion == 0x700 ? 0x6cc : motion + 8) : motion + 4;
          if (kind == 0x218)
            a = b = (gh_combo_hit){30, 0, 55, -1, 0};
          else {
            if (n == 1 || n == 3)
              b.kind = 62;
            if (n == 2)
              b.shape = 9;
            if (n == 3)
              a = (gh_combo_hit){10, 0, 55, -1, 0};
          }
        } else if (kind == 0x22a) {
          C(!gh_game_mt_next_0030f348(&expected, &draw));
          if (draw & 1) {
            motion = 0x6c4;
            seq = heat == 5 ? 0x6cc : 0x6c8;
            ticks = 50;
          } else {
            motion = 0x700;
            seq = heat == 5 ? 0x6cc : 0x704;
            ticks = 75;
            a = (gh_combo_hit){10, 0, 55, -1, 0};
          }
          b = (gh_combo_hit){10, 0, 62, -1, 0};
        } else {
          motion = 0x19bc;
          seq = kind == 0x250 ? 0x19c4 : 0x19c0;
          ticks = 70;
          if (heat >= 2) {
            C(!gh_game_mt_next_0030f348(&expected, &draw));
            if (draw & 1)
              seq = kind == 0x250 ? 0x19c0 : 0x19c4;
          }
          a = (gh_combo_hit){kind == 0x250 ? 30u : 60u, 0, 61, 1, 40};
          b = (gh_combo_hit){kind == 0x250 ? 40u : 80u, 0, 62, 1, 40};
        }
        gh_combo_opening out = {0};
        C(gh_enemy_combo_opening_0021fef8(elf, bytes, kind, heat, NULL, &actual, &out) == 1);
        C(out.motion == motion && out.sequence == seq && out.ticks == ticks);
        const gh_combo_hit hits[] = {a, b};
        for (unsigned h = 0; h < 2; h++)
          C(out.hit[h].power == hits[h].power && out.hit[h].shape == hits[h].shape &&
            out.hit[h].kind == hits[h].kind && out.hit[h].bank == hits[h].bank &&
            out.hit[h].cue == hits[h].cue);
        C(!memcmp(&actual, &expected, sizeof(actual)));
      }
  }
  gh_game_mt mt;
  gh_game_mt_seed_0030f2b0(&mt, 17);
  const gh_game_mt before = mt;
  gh_combo_opening out, untouched;
  memset(&out, 0xa5, sizeof(out));
  memcpy(&untouched, &out, sizeof(out));
  const size_t cut = (size_t)(table - elf) + 127 * 4 - 1;
  C(!gh_enemy_combo_opening_0021fef8(elf, cut, 0x22a, 5, NULL, &mt, &out) && !memcmp(&mt, &before, sizeof(mt)) &&
    !memcmp(&out, &untouched, sizeof(out)));
  C(!gh_enemy_combo_opening_0021fef8(elf, bytes, 0x21c, 5, NULL, &mt, &out) &&
    !memcmp(&mt, &before, sizeof(mt)) && !memcmp(&out, &untouched, sizeof(out)));
  C(!gh_enemy_combo_opening_0021fef8(NULL, bytes, 0x22a, 5, NULL, &mt, &out) &&
    !memcmp(&mt, &before, sizeof(mt)) && !memcmp(&out, &untouched, sizeof(out)));
  C(!gh_enemy_combo_opening_0021fef8(elf, bytes, 0x22a, 5, NULL, NULL, &out) &&
    !memcmp(&out, &untouched, sizeof(out)));
  C(!gh_enemy_combo_opening_0021fef8(elf, bytes, 0x22a, 5, NULL, &mt, NULL) && !memcmp(&mt, &before, sizeof(mt)));
  /* The unsigned bounds check selects 21FF40 outside the switch. */
  C(gh_enemy_combo_opening_0021fef8(elf, bytes, 0x27f, 5, NULL, &mt, &out) && out.motion == 0x138 &&
    out.sequence == 0x140 && !memcmp(&mt, &before, sizeof(mt)));
  C(gh_enemy_combo_opening_0021fef8(elf, bytes, 0x201, 1, NULL, &mt, &out) && out.motion == 0x174 &&
    out.sequence == 0x178 && out.ticks == 60 && out.hit[0].power == 5 && out.hit[1].power == 5 &&
    out.hit[1].kind == 0x3d);
}

/* Original 222448: common heat draw precedes all five 437F90 leaves.
 * Check the real table and complete MT state, including a twist boundary. */
/* Restricted oracle for the actual20C8D8 leaf: its integer operations,
 * branches and delay slots only. Unknown instructions fail the test. */
static void wave_leaf_op(uint32_t ins, uint32_t r[32], unsigned dep, uint8_t state[4])
{
  unsigned op = ins >> 26, rs = (ins >> 21) & 31, rt = (ins >> 16) & 31;
  int16_t imm = (int16_t)ins;
  if (!ins)
    return;
  if (op == 9)
    r[rt] = r[rs] + (uint32_t)(int32_t)imm;
  else if (op == 10)
    r[rt] = (int32_t)r[rs] < imm;
  else if (op == 35) {
    C(rs == 17 && imm == 0x564);
    r[rt] = dep;
  } else {
    C(op == 40 && rs == 17 && imm >= 0x2f4 && imm <= 0x2f7);
    state[imm - 0x2f4] = (uint8_t)r[rt];
  }
  r[0] = 0;
}
static uint32_t wave_leaf_elf(const uint8_t *elf, size_t bytes, unsigned dep)
{
  uint32_t r[32] = {0}, pc = 0x20c8d8;
  uint8_t state[4] = {0xa5, 0xa5, 0xa5, 0xa5};
  for (unsigned steps = 0; pc != 0x20caa0; ++steps) {
    C(steps < 32 && pc >= 0x20c8d8 && pc < 0x20caa0);
    const uint8_t *p = gh_elf_file_span(elf, bytes, pc, 8);
    C(p);
    uint32_t ins = read_word(p), op = ins >> 26, next = pc + 4;
    if (op == 4 || op == 5) {
      unsigned rs = (ins >> 21) & 31, rt = (ins >> 16) & 31;
      int taken = (r[rs] == r[rt]) == (op == 4);
      wave_leaf_op(read_word(p + 4), r, dep, state);
      next = taken ? pc + 4 + 4 * (int32_t)(int16_t)ins : pc + 8;
    } else
      wave_leaf_op(ins, r, dep, state);
    pc = next;
  }
  return read_word(state);
}
static void check_pressure_and_wave_tables(const uint8_t *elf, size_t bytes)
{
  const uint8_t *table = gh_elf_file_span(elf, bytes, 0x445b50, 47 * 4);
  C(table);
  const uint8_t *special = gh_elf_file_span(elf, bytes, 0x26ed20, 0x14);
  C(special);
  unsigned exception_dep = read_word(special) & 0xffff, exception_room = read_word(special + 0x10) & 0xffff;
  C(exception_dep == 0x256 && exception_room == 0x406);
  const unsigned rooms[] = {0x104, 0x406, 0xffff};
  unsigned reduced = 0;
  for (unsigned row = 0; row < 130; ++row) {
    unsigned dep = row < 128 ? 0x200 + row : row == 128 ? 0 : UINT32_MAX;
    unsigned threshold = 200;
    if (dep >= 0x250 && dep <= 0x27e) {
      uint32_t leaf = read_word(table + 4 * (dep - 0x250));
      C(leaf == 0x26ed10 || leaf == 0x26ed18);
      const uint8_t *p = gh_elf_file_span(elf, bytes, leaf + (leaf == 0x26ed10 ? 4 : 0), 4);
      C(p);
      uint32_t ins = read_word(p);
      C((ins >> 26) == 9 && ((ins >> 21) & 31) == 0 && ((ins >> 16) & 31) == 7);
      threshold = ins & 0xffff;
      C(threshold == 150 || threshold == 200);
      reduced += threshold == 150;
    }
    const int32_t points[] = {
        INT32_MIN, -1, 0, (int32_t)threshold - 1, (int32_t)threshold, (int32_t)threshold + 1, INT32_MAX};
    for (unsigned room = 0; room < sizeof(rooms) / sizeof(*rooms); ++room)
      for (unsigned point = 0; point < sizeof(points) / sizeof(*points); ++point)
        C(gh_enemy_pressure_crossed_0026ecd0(dep, rooms[room], points[point]) ==
          (!(dep == exception_dep && rooms[room] == exception_room) && points[point] > (int32_t)threshold));
    C(gh_enemy_wave_reaction_0020c8d8(dep) == wave_leaf_elf(elf, bytes, dep));
  }
  C(reduced == 9);
  puts(
      "PASS original445B50 thresholds/signed boundaries/256-R406 exception and20C8D8 branches with delay slots");
}

static void check_combo_repetitions(const uint8_t *elf, size_t bytes)
{
  const uint8_t *table = gh_elf_file_span(elf, bytes, 0x437f90, 0x47 * 4);
  C(table);
  const uint32_t leaves[] = {0x222574, 0x2224a8, 0x2224f8, 0x2224c8, 0x222530};
  unsigned counts[5] = {0};
  for (unsigned i = 0; i < 0x47; i++) {
    unsigned leaf = 0;
    while (leaf < 5 && read_word(table + 4 * i) != leaves[leaf])
      ++leaf;
    C(leaf < 5);
    counts[leaf]++;
  }
  C(counts[0] == 44 && counts[1] == 21 && counts[2] == 2 && counts[3] == 3 && counts[4] == 1);
  static const struct {
    unsigned kind, leaf;
  } cases[] = {{0x220, 0}, {0x25f, 0}, {0x21a, 1}, {0x227, 1}, {0x223, 2}, {0x260, 2},     {0x242, 3},
               {0x243, 3}, {0x244, 3}, {0x21f, 4}, {0x219, 0}, {0x261, 0}, {UINT32_MAX, 0}};
  const unsigned heats[] = {1, 2, 3, 5};
  for (unsigned i = 0; i < sizeof(cases) / sizeof(cases[0]); i++)
    for (unsigned h = 0; h < sizeof(heats) / sizeof(heats[0]); h++)
      for (unsigned seed = 1; seed <= 8; seed++) {
        const unsigned kind = cases[i].kind, leaf = cases[i].leaf, heat = heats[h];
        if (kind >= 0x21a && kind <= 0x260)
          C(read_word(table + 4 * (kind - 0x21a)) == leaves[leaf]);
        gh_game_mt actual;
        gh_game_mt_seed_0030f2b0(&actual, seed);
        uint32_t draw;
        /* Alternate runs start with one word left in the MT block. */
        if (seed & 1u)
          for (unsigned j = 0; j < 623; j++)
            C(!gh_game_mt_next_0030f348(&actual, &draw));
        gh_game_mt expected = actual;
        uint16_t wanted = 1, count = 0xa55a;
        if (heat >= 3) {
          C(!gh_game_mt_next_0030f348(&expected, &draw));
          wanted += (uint16_t)(draw & 1u);
        }
        if (leaf == 1) {
          C(!gh_game_mt_next_0030f348(&expected, &draw));
          wanted += (uint16_t)(draw & 1u);
        } else if (leaf == 2) {
          wanted = 2;
          if (heat >= 3) {
            C(!gh_game_mt_next_0030f348(&expected, &draw));
            wanted += (uint16_t)(draw & 1u);
          }
        } else if (leaf == 3 || leaf == 4) {
          C(!gh_game_mt_next_0030f348(&expected, &draw));
          wanted = (uint16_t)(3 + draw % 3u);
        }
        C(gh_enemy_combo_repetitions_00222448(elf, bytes, kind, heat, &actual, &count) == 1 &&
          count == wanted && !memcmp(&actual, &expected, sizeof(actual)));
      }
  /* Both reset and modulo leaves would consume two words at high heat.
  * Invalid ELF/table spans must commit neither those draws nor the count. */
  const size_t cut = (size_t)(table - elf) + 0x47 * 4 - 1;
  const size_t limits[] = {0, 51, cut};
  for (unsigned k = 0; k < sizeof(limits) / sizeof(limits[0]); k++) {
    gh_game_mt actual;
    gh_game_mt_seed_0030f2b0(&actual, 7);
    const gh_game_mt before = actual;
    uint16_t count = 0xa55a;
    C(!gh_enemy_combo_repetitions_00222448(elf, limits[k], 0x260, 5, &actual, &count) && count == 0xa55a &&
      !memcmp(&actual, &before, sizeof(actual)));
  }
  gh_game_mt actual;
  gh_game_mt_seed_0030f2b0(&actual, 9);
  const gh_game_mt before = actual;
  uint16_t count = 0xa55a;
  C(!gh_enemy_combo_repetitions_00222448(NULL, bytes, 0x227, 5, &actual, &count) && count == 0xa55a &&
    !memcmp(&actual, &before, sizeof(actual)));
  C(!gh_enemy_combo_repetitions_00222448(elf, bytes, 0x227, 5, NULL, &count) && count == 0xa55a);
  C(!gh_enemy_combo_repetitions_00222448(elf, bytes, 0x227, 5, &actual, NULL) &&
    !memcmp(&actual, &before, sizeof(actual)));
  puts(
      "PASS 222448 real437F90 five leaves, heat-first/reset/modulo MT ordering, range edges and atomic truncation");
}

#include "default_deflect_fixture.inc"


typedef struct {const gh_title_player_view *actor;const gh_enemy_entry *entry;unsigned drops,releases;int reject;} devil_reward_probe;
static gh_actor_motion_status reward_drop(void *opaque,gh_om_box_item_drop *drop,
 const gh_title_player_view *actor,uint16_t kind,uint32_t *frontier)
{
 devil_reward_probe *p=opaque;C(actor==p->actor);++p->drops;
 if(p->reject||kind!=0x3d8){*frontier=0x2923e8;return GH_ACTOR_MOTION_UNSUPPORTED;}
 drop->stage=6;return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status reward_release(void *opaque,const gh_enemy_entry *entry,uint32_t *frontier)
{
 devil_reward_probe *p=opaque;C(entry==p->entry);++p->releases;
 if(p->reject){*frontier=0x290770;return GH_ACTOR_MOTION_UNSUPPORTED;}
 return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status unused_devil_selector(void *opaque,uint32_t *frontier)
{(void)opaque;(void)frontier;C(0);return GH_ACTOR_MOTION_UNSUPPORTED;}
static void west_devil_reward(const uint8_t *elf,size_t elf_bytes)
{
 gh_enemy_entry entry={0};gh_enemy_actor_bindings bindings={0};gh_enemy_node_cache nodes={0};
 gh_enemy_hitareas hitareas={0};gh_actor_motion motion={0};gh_enemy_timers timers={0};
 gh_game_init_state *init=calloc(1,sizeof(*init));uint8_t *raw=calloc(1,0x1980),*save=calloc(1,GH_CORE_SAVE_BYTES);
 C(init&&raw&&save);uint8_t player_bytes[0x640]={0};gh_boot_work work={.room=0x100};float rate=1;
 ((uint8_t *)&work)[0x5b1]=1;
 entry.published=1;entry.b.init=init;entry.b.work=&work;entry.b.save=(gh_core_save_view){save,GH_CORE_SAVE_BYTES};
 entry.request=(gh_enemy_request){.object_kind=0x220,.dependency_kind=0x220,.entry_number=0xff};
 entry.object.view=(gh_title_player_view){.bytes=raw,.size=0x1980,.alias_f0=raw+0xf0,.original_vtable214=0x4479c8};
 bindings.entry=entry.b;bindings.canonical_rate=&rate;
 const gh_enemy_move_actor runtime={&entry,&bindings,&nodes,&hitareas,&motion,&timers};
 const gh_title_player_view player={.bytes=player_bytes,.size=sizeof(player_bytes),.alias_f0=player_bytes+0xf0};
 word_at(raw+0x2f4,0x0202);raw[0x2fe]=0x20;raw[0x2ff]=2;raw[0x640]=0xff;
 word_at(raw+0x564,0x220);word_at(raw+0x24c,0x3f800000);word_at(raw+0x5a8,0x3f800000);
 gh_game_mt_seed_0030f2b0(&init->random,37);gh_game_mt expected=init->random;uint32_t draw;
 C(!gh_game_mt_next_0030f348(&expected,&draw));
 devil_reward_probe probe={.actor=&entry.object.view,.entry=&entry,.reject=1};
 gh_enemy202_move move={.stage=8,.death_phase=1,.pending_ai_pc=0x25f1f0,.death_fade_phase=4,
     .devil_selector=unused_devil_selector,.devil_item_spawn=reward_drop,.devil_item_context=&probe,
     .devil_release=reward_release,.devil_release_context=&probe};
 C(gh_enemy_devil_move_00208be0(&move,&runtime,&player,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2923e8);
 C(move.dispatch_pc==0x25e600&&move.death_item==0x3d8&&move.death_fade_phase==16&&probe.drops==1&&
     read_word(raw+0x560)==0x3d8&&(read_word(raw+0x16d4)&2u)&&!memcmp(&expected,&init->random,sizeof(expected)));
 probe.reject=0;word_at(raw+0x6f4,1);
 C(gh_enemy_devil_move_00208be0(&move,&runtime,&player,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x1cf4a8&&
     move.death_fade_phase==17&&save[0x8c]==1&&save[0xbac]==1&&probe.drops==2);
 C(gh_enemy_devil_move_00208be0(&move,&runtime,&player,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x1cf4a8&&
     move.death_fade_phase==17&&save[0x8c]==1&&save[0xbac]==1&&probe.drops==2&&!memcmp(&expected,&init->random,sizeof(expected)));
 word_at(raw+0x6f4,0);
 C(gh_enemy_devil_move_00208be0(&move,&runtime,&player,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x1fd610);
 C(probe.drops==2&&move.death_drop.stage==6&&save[0x8c]==1&&save[0xbac]==1&&
     move.death_fade_phase==11&&!memcmp(&expected,&init->random,sizeof(expected)));
 C(gh_enemy_devil_move_00208be0(&move,&runtime,&player,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&
     probe.drops==2&&save[0x8c]==1&&save[0xbac]==1&&!memcmp(&expected,&init->random,sizeof(expected)));
 move.death_fade_phase=10;probe.reject=1;raw[0x2f6]=3;
 C(gh_enemy_devil_move_00208be0(&move,&runtime,&player,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x290770&&probe.releases==1&&raw[0x2f6]==3);
 probe.reject=0;
 (void)gh_enemy_devil_move_00208be0(&move,&runtime,&player,elf,elf_bytes);
 C(probe.releases==2&&raw[0x2f6]==4&&move.death_fade_phase==11&&probe.drops==2);
 /* A missing original Save stops before choosing or publishing any reward. */
 entry.b.save=(gh_core_save_view){0};word_at(raw+0x16d4,0);raw[0x2f6]=0;
 move=(gh_enemy202_move){.stage=8,.death_phase=1,.pending_ai_pc=0x25f1f0,.death_fade_phase=4,.devil_selector=unused_devil_selector,
     .devil_item_spawn=reward_drop,.devil_item_context=&probe};
 C(gh_enemy_devil_move_00208be0(&move,&runtime,&player,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2920b0&&probe.drops==2&&
     !memcmp(&expected,&init->random,sizeof(expected)));
 /* An original unowned technique remains selected when this finite native
  * drop callback rejects it. Retrying never substitutes currency or redraws. */
 entry.b.save=(gh_core_save_view){save,GH_CORE_SAVE_BYTES};memset(save+0xb0,0xff,0x72);
 unsigned seed=0;uint32_t selection,currency;
 do{
  gh_game_mt_seed_0030f2b0(&expected,seed++);
  C(!gh_game_mt_next_0030f348(&expected,&selection)&&!gh_game_mt_next_0030f348(&expected,&currency));
 }while(currency%100>=70&&seed<100);
 C(currency%100<70);gh_game_mt_seed_0030f2b0(&init->random,seed-1);
 move=(gh_enemy202_move){.stage=8,.death_phase=1,.pending_ai_pc=0x25f1f0,.death_fade_phase=4,.devil_selector=unused_devil_selector,
     .devil_item_spawn=reward_drop,.devil_item_context=&probe};
 C(gh_enemy_devil_move_00208be0(&move,&runtime,&player,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2923e8&&
     move.death_item>=0xa00&&move.death_item<0xa72&&probe.drops==3&&!memcmp(&expected,&init->random,sizeof(expected)));
 const uint16_t unsupported_item=move.death_item;
 C(gh_enemy_devil_move_00208be0(&move,&runtime,&player,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2923e8&&
     move.death_item==unsupported_item&&probe.drops==4&&!memcmp(&expected,&init->random,sizeof(expected)));
 free(save);free(raw);free(init);
 puts("PASS R100 Devil reward draw, typed item/release retry, counted-stage strict-guard retry, single counters, missing-Save and unsupported-technique frontiers");
}

static void west_recoil_entry(const uint8_t *elf,size_t elf_bytes,const uint8_t *resource,size_t resource_bytes)
{
 gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));
 gh_game_init_state *init=calloc(1,sizeof(*init));
 uint8_t *raw=calloc(1,0x1980),player_bytes[0x640]={0};
 C(enemy&&init&&raw);
 gh_boot_work work={.room=0x100};float rate=1;
 enemy->stage=13;enemy->entry.published=1;
 enemy->entry.b.init=init;enemy->entry.b.work=&work;
 enemy->b.entry=enemy->entry.b;enemy->b.canonical_rate=&rate;
 enemy->entry.request=(gh_enemy_request){.object_kind=0x202,.dependency_kind=0x200,
     .appearance=5,.entry_number=10};
 enemy->entry.object.view=(gh_title_player_view){.bytes=raw,.size=0x1980,
     .alias_f0=raw+0xf0,.original_vtable214=0x4479c8};
 enemy->entry.resource=(gh_object_view){.bytes=resource,.size=resource_bytes,
     .file_extent=resource_bytes,.file_extent_known=1,.kind=0x202};
 gh_title_player_view player={.bytes=player_bytes,.size=sizeof(player_bytes),.alias_f0=player_bytes+0xf0};
 const uint32_t identity[]={0x100,0x200,10,5,6,80};
 for(unsigned trial=0;trial<7;++trial){
  uint32_t fields[6];memcpy(fields,identity,sizeof(fields));
  if(trial)++fields[trial-1];
  memset(raw,0,0x1980);work.room=(int16_t)fields[0];
  word_at(raw+0x2f4,0x0301);word_at(raw+0x564,fields[1]);
  raw[0x2fe]=2;raw[0x2ff]=2;raw[0x640]=(uint8_t)fields[2];raw[0x1650]=(uint8_t)fields[3];
  word_at(raw+0x16c4,fields[4]);word_at(raw+0x17b4,fields[5]);
  gh_enemy202_move move={.stage=8};
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED);
  C(move.frontier==(trial?0x24c0f0u:0x24f788u));
  if(!trial)C(move.dispatch_pc==0x24c0f0&&move.pending_ai_pc==0x24f638&&move.state1_phase==6);
 }
 work.room=0x100;
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 gh_actor_model model={.root=enemy->entry.object.view,.work=&work};model.native_identity=&model;
 const gh_actor_motion_bindings bindings={.model=&model,.work=&work,.resource=resource,
     .resource_bytes=resource_bytes,.ik_globals=&ik};
 for(unsigned path=0;path<3;++path)for(unsigned mirrored=0;mirrored<2;++mirrored){
  memset(raw,0,0x1980);
  word_at(raw+0x2f4,path==0?0x0301:path==1?(0x020401u|(mirrored<<24)):0x0102);
  raw[0x2fe]=2;raw[0x2ff]=2;raw[0x640]=10;raw[0x1650]=5;
  word_at(raw+0x564,0x200);word_at(raw+0x16c4,6);word_at(raw+0x17b4,80);
  word_at(raw+0x16d0,0x4000000);word_at(raw+0x3ac,mirrored?0x200:0);
  raw[0x17c3]=(uint8_t)mirrored;
  enemy->motion.motion=(gh_actor_motion){.b=bindings,.bound=1,.complete=1};
  gh_game_mt_seed_0030f2b0(&init->random,37);gh_game_mt expected=init->random;
  uint32_t draw=0;size_t row;
  gh_enemy202_move move={.stage=8};
  if(!path){
   C(!gh_game_mt_next_0030f348(&expected,&draw));
   const unsigned mirror=draw&1u;
   C(!gh_game_mt_next_0030f348(&expected,&draw));
   row=0x548+8u*(draw%3u);
   move.dispatch_pc=0x24c0f0;move.pending_ai_pc=0x24f638;move.state1_phase=11;
   const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
   C(status!=GH_ACTOR_MOTION_OK&&raw[0x17c3]==mirror);
  }else{
   if(path==1)row=mirrored?0x59c:0x578;
   else{
    C(!gh_game_mt_next_0030f348(&expected,&draw));
    row=(mirrored?0x380:0x370)+((draw&1u)?0:8);
   }
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK);
  }
  if(move.substate67_motion.motion_offset!=read_word(resource+row))
   fprintf(stderr,"West recoil path%u mirror%u row%zx status PC%08X phase%u death%u active%u\n",
       path,mirrored,row,move.frontier,move.state1_phase,move.death_phase,move.substate67_motion.active);
  C(move.substate67_motion.active&&move.substate67_motion.motion_offset==read_word(resource+row)&&
    move.substate67_motion.candidate_offset==read_word(resource+row+4)&&
    move.substate67_motion.release_previous&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 free(raw);free(init);free(enemy);
 puts("PASS stamp10 Give27 power80 normal 0301 entry, six identity exclusions, real EM00 heavy/wall/death rows and RNG");
}

/* Exercise the ordinary Move dispatcher with the actual ELF member table.
 * The empty motion deliberately stops at the next unreached operation. */
/* Check the original selector by branch, including no-draw rows and
 * late hand override. A missing table is not the unsigned default. */
static void check_front_reaction_rows(const void *elf, size_t bytes)
{
  const gh_enemy_front_clips md0 = gh_enemy_front_rows(elf, bytes, 0x200, 0);
  const gh_enemy_front_clips md1 = gh_enemy_front_rows(elf, bytes, 0x203, 0);
  const gh_enemy_front_clips md4 = gh_enemy_front_rows(elf, bytes, 0x202, 0);
  C(md0.count == 2 && gh_enemy_front_row(md0, 0, 0) == 0x2e0 && gh_enemy_front_row(md0, 1, 0) == 0x2e8);
  C(md1.count == 2 && md4.count == 2 && gh_enemy_front_row(md1, 0, 0) == 0x784 &&
    gh_enemy_front_row(md1, 1, 0) == 0x78c && gh_enemy_front_row(md4, 3, 0) == 0x78c &&
    gh_enemy_front_row(md4, 3, 1) == 0x784);
  const gh_enemy_front_clips md2 = gh_enemy_front_rows(elf, bytes, 0x20a, 0);
  const gh_enemy_front_clips voiced = gh_enemy_front_rows(elf, bytes, 0x250, 0);
  C(!md2.callback && voiced.callback == 0x2cba48 && gh_enemy_front_row(md2, 0, 0) == 0x9d8 &&
    gh_enemy_front_row(voiced, 1, 0) == 0x9d0);
  const gh_enemy_front_clips fixed = gh_enemy_front_rows(elf, bytes, 0x224, 0);
  C(fixed.count == 1 && gh_enemy_front_row(fixed, 0, 0) == 0x1690);
  C(gh_enemy_front_row(gh_enemy_front_rows(elf, bytes, 0x256, 0), 2, 0) == 0x2bc8);
  const gh_enemy_front_clips child = gh_enemy_front_rows(elf, bytes, 0x265, 0);
  C(child.count == 3 && child.callback == 0x27ea50 && gh_enemy_front_row(child, 5, 0) == 0x3828);
  C(gh_enemy_front_row(gh_enemy_front_rows(elf, bytes, 0x265, 0x20000000u), 3, 0) == 0x3950);
  C(!gh_enemy_front_rows(elf, 0, 0x202, 0).count &&
    gh_enemy_front_row(gh_enemy_front_rows(elf, bytes, 0x1ff, 0), 1, 0) == 0x78c &&
    gh_enemy_front_row(gh_enemy_front_rows(elf, bytes, 0x27f, 0), 0, 0) == 0x784);
  C(!gh_enemy_front_row((gh_enemy_front_clips){0}, 1, 1));
}

static void west_triangle_entry(const uint8_t *elf,size_t elf_bytes)
{
 gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));
 gh_game_init_state *init=calloc(1,sizeof(*init));
 uint8_t *raw=calloc(1,0x1980),player_bytes[0x640]={0},save_bytes[0x20]={0};
 C(enemy&&init&&raw);
 gh_boot_work work={.room=0x100};float rate=1;
 enemy->stage=13;enemy->entry.published=1;
 enemy->entry.b.init=init;enemy->entry.b.work=&work;
 enemy->entry.b.save=(gh_core_save_view){save_bytes,sizeof(save_bytes)};
 word_at(save_bytes+0x1c,0x7fff);
 enemy->b.entry=enemy->entry.b;enemy->b.canonical_rate=&rate;
 enemy->entry.request=(gh_enemy_request){.object_kind=0x202,.dependency_kind=0x200,
     .appearance=5,.entry_number=10};
 enemy->entry.object.view=(gh_title_player_view){.bytes=raw,.size=0x1980,
     .alias_f0=raw+0xf0,.original_vtable214=0x4479c8};
 gh_title_player_view player={.bytes=player_bytes,.size=sizeof(player_bytes),
     .alias_f0=player_bytes+0xf0};
 const uint32_t identity[]={0x100,0x200,10,5,6};
 for(unsigned trial=0;trial<6;++trial){
  uint32_t fields[5];memcpy(fields,identity,sizeof(fields));
  if(trial)++fields[trial-1];
  memset(raw,0,0x1980);work.room=(int16_t)fields[0];
  word_at(raw+0x2f4,0x00010101);word_at(raw+0x564,fields[1]);
  raw[0x640]=(uint8_t)fields[2];raw[0x1650]=(uint8_t)fields[3];
  word_at(raw+0x16c4,fields[4]);
  gh_enemy202_move move={.stage=8,.dispatch_pc=0x24c0f0};
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK);
  C(move.frontier==(trial?0x24c0f0u:0x157c18u));
  if(!trial)C(move.pending_ai_pc==0x24da80&&move.state1_phase==12);
  /* At the end of the same short reaction, only the observed identity
   * reaches the common wait-timer validation. A foreign owner stops first. */
  word_at(raw+0x604,0x7fc00000);word_at(raw+0x5a8,0x3f800000);
  move=(gh_enemy202_move){.stage=8,.dispatch_pc=0x24c0f0,
      .pending_ai_pc=0x24da80,.state1_phase=16};
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED);
  C(move.frontier==(trial?0x24e334u:0x24cfa4u));
  /* The observed next branch is the original unarmed EM00 counter.
   * Stop at its unavailable resource after validating row and RNG choice. */
  word_at(raw+0x2f4,0x00007000);raw[0x2fe]=2;raw[0x2ff]=2;
  gh_actor_model model={.root=enemy->entry.object.view};
  const gh_actor_motion_bindings motion_bindings={.model=&model,.work=&work};
  C(gh_actor_motion_seek_start(&motion_bindings,0x40000000,2,0)==!trial);
  gh_game_mt_seed_0030f2b0(&init->random,77);gh_game_mt expected=init->random;
  uint32_t draw=0;
  if(!trial)C(!gh_game_mt_next_0030f348(&expected,&draw));
  move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x23e6b0};
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK);
  C(move.frontier==(trial?0x23e6b0u:0x23eca4u));
  C(!memcmp(&expected,&init->random,sizeof(expected)));
  if(!trial){
   C(move.reaction_resource_offset==((draw&1u)?0x3ac:0x3b4));
   C(!memcmp(raw+0x54c,(draw&1u)?"\0\0\xa0\x40":"\0\0\x20\x41",4));
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)==GH_ACTOR_MOTION_BOUNDS&&
       move.frontier==0x23eca4&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
  /* Counter rank5 selects 00/16 through the ordinary 21FD50 dispatcher.
   * Validate its native setup before the unavailable resource boundary. */
  word_at(raw+0x2f4,0x00001600);
  for(unsigned i=1;i<5;++i){
   enemy->hitareas.created[i]=1;enemy->hitareas.units[i].fallback=1;
  }
  move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x21fd50};
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK);
  C(move.frontier==(trial?0x21fd50u:0x21ff40u));
  C(!memcmp(&expected,&init->random,sizeof(expected)));
  if(!trial){
   C(!memcmp(raw+0x1870,"\0\0\0\0\x05\0\0\0\x3d\0\0\0",12));
   C(!memcmp(raw+0x1888,"\x0a\0\0\0\x37\0\0\0",8));
  }
  /* A non-finite distance identifies entry into the original follow-up
   * query, before that independent query can select another attack. */
  word_at(raw+0x2f4,0x00011600);word_at(raw+0x3ac,0x10);
  word_at(raw+0x618,0x7fc00000);raw[0x1864]=0;
  move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x21fd50,.substate67_stage=206};
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED);
  C(move.frontier==(trial?0x21fd50u:0x262aa8u));
  C(!memcmp(&expected,&init->random,sizeof(expected)));
 }
 free(raw);free(init);free(enemy);
 puts("PASS R100 stamp10 Move: 24DA80 table/wait, 23E6B0 row/RNG/seek/retry, 21FD50 setup/follow-up; five foreign-identity exclusions");
}
static void west_opening_counter_entry(const uint8_t *elf,size_t elf_bytes,
 const uint8_t *resource,size_t resource_bytes)
{
 gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));
 gh_game_init_state *init=calloc(1,sizeof(*init));
 uint8_t *raw=calloc(1,0x1980),player_bytes[0x640]={0};
 C(enemy&&init&&raw);gh_boot_work work={.room=0x100};float rate=1;
 enemy->stage=13;enemy->entry.published=1;
 enemy->entry.b.init=init;enemy->entry.b.work=&work;
 enemy->b.entry=enemy->entry.b;enemy->b.canonical_rate=&rate;
 enemy->entry.request=(gh_enemy_request){.object_kind=0x202,.dependency_kind=0x203,
     .entry_number=19};
 enemy->entry.object.view=(gh_title_player_view){.bytes=raw,.size=0x1980,
     .alias_f0=raw+0xf0,.original_vtable214=0x4479c8};
 enemy->entry.resource=(gh_object_view){.bytes=resource,.size=resource_bytes,
     .file_extent=resource_bytes,.file_extent_known=1,.kind=0x202};
 gh_title_player_view player={.bytes=player_bytes,.size=sizeof(player_bytes),
     .alias_f0=player_bytes+0xf0};
 gh_actor_model model={.root=enemy->entry.object.view,.work=&work};model.native_identity=&model;
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 const gh_actor_motion_bindings bindings={.model=&model,.work=&work,
     .resource=resource,.resource_bytes=resource_bytes,.ik_globals=&ik};
 const uint32_t identity[]={0x100,0x203,19,0,0,0x202,0x4479c8,0x4479c8,1};
 for(unsigned phase=0;phase<=2;phase+=2)for(unsigned trial=0;trial<=9;++trial){
  uint32_t fields[9];memcpy(fields,identity,sizeof(fields));if(trial)++fields[trial-1];
  memset(raw,0,0x1980);work.room=(int16_t)fields[0];
  word_at(raw+0x2f4,0x6900u|(phase<<16)|(fields[8]<<24));
  word_at(raw+0x564,fields[1]);raw[0x640]=(uint8_t)fields[2];raw[0x1650]=(uint8_t)fields[3];
  word_at(raw+0x16c4,fields[4]);raw[0x2fe]=(uint8_t)fields[5];raw[0x2ff]=(uint8_t)(fields[5]>>8);
  word_at(raw+0x214,fields[6]);enemy->entry.object.view.original_vtable214=fields[7];
  /* A real old attached-effect request must stop before the new bind/MT.
   * This distinguishes C1 from the inverse guest raw-t1=0 parameter. */
  raw[0x570]=7;word_at(raw+0x574,2);
  enemy->motion.motion=(gh_actor_motion){.b=bindings,.bound=1,.complete=1};
  gh_game_mt_seed_0030f2b0(&init->random,77);const gh_game_mt expected=init->random;
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x23afd8};
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK);
  if(trial){
   const uint32_t expected_frontier=trial==8?0:0x23afd8;
   if(move.frontier!=expected_frontier||move.substate67_motion.active)
    fprintf(stderr,"opening19 negative phase%u trial%u pc%08X active%u\n",phase,trial,move.frontier,move.substate67_motion.active);
   C(move.frontier==expected_frontier&&!move.substate67_motion.active);
  }
  else{
   const size_t row=phase?0x3a4:0x7c4;
   const gh_actor_motion_call *call=&move.substate67_motion;
   if(move.frontier!=0x306200||!call->pending)
    fprintf(stderr,"opening19 phase%u pc%08X active%u stage%u pending%u kind%d mode%u row%zx/%zx start%08X blend%u C%u\n",
      phase,move.frontier,call->active,call->stage,call->pending,call->pending_kind,
      call->pending_mode,call->motion_offset,call->candidate_offset,
      call->start_frame_bits,call->blend_frames,call->release_previous);
   C(move.frontier==0x306200&&call->active&&call->release_previous&&call->pending&&
     call->pending_kind==7&&call->pending_mode==2&&call->start_frame_bits==0&&
     call->blend_frames==(phase?10u:3u)&&call->motion_offset==read_word(resource+row)&&
     call->candidate_offset==read_word(resource+row+4));
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
      move.frontier==0x306200&&call->pending_kind==7&&call->pending_mode==2);
  }
  C(!memcmp(&expected,&init->random,sizeof(expected)));
 }
 /* Resume at the original return from the already verified opening call.
  * The absent pose sampler stops at158328 inside157C18 after both MT draws and
  * the original initial turn, so retry must not consume them again. */
 memset(raw,0,0x1980);work.room=0x100;
 enemy->entry.object.view.original_vtable214=0x4479c8;
 word_at(raw+0x214,0x4479c8);word_at(raw+0x2f4,0x01006900);
 word_at(raw+0x564,0x203);raw[0x640]=19;raw[0x2fe]=2;raw[0x2ff]=2;
 word_at(raw+0x5a8,0x3f800000);word_at((uint8_t *)&work+0x55c,0x3f800000);
 word_at(raw+0x54a,33);word_at(player_bytes+0xf8,0x3f800000);
 enemy->motion.motion=(gh_actor_motion){.b=bindings,.bound=1,.complete=1};
 gh_game_mt_seed_0030f2b0(&init->random,77);gh_game_mt expected=init->random;uint32_t draw;
 C(!gh_game_mt_next_0030f348(&expected,&draw));
 C(!gh_game_mt_next_0030f348(&expected,&draw));
 gh_enemy202_move move={.stage=10,.pending_ai_pc=0x23afd8,.substate67_stage=102};
 C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK);
 if(move.frontier!=0x158328)
  fprintf(stderr,"opening19 resumed pc%08X cursor%u turns%u timer%08X speed%08X mt%u/%u\n",
    move.frontier,move.substate67_stage,read_word(raw+0x5f0),read_word(raw+0x600),
    read_word(raw+0x604),init->random.index,expected.index);
 C(move.frontier==0x158328);
 C(move.substate67_stage==104&&read_word(raw+0x604)==0xbe99999a&&
   read_word(raw+0x5f0)==4&&read_word(raw+0x600)==0x41700000&&
   !memcmp(&expected,&init->random,sizeof(expected)));
 C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
   move.frontier==0x158328&&!memcmp(&expected,&init->random,sizeof(expected))&&
   read_word(raw+0x5f0)==4&&read_word(raw+0x604)==0xbe99999a);
 free(raw);free(init);free(enemy);
 puts("PASS R100 opening19 counter variant1: actual EM02 7C4/3A4, raw-t1-zero C1 effect-release retry before MT, exact two-draw resume/impulse setup/timers, nine identity/variant exclusions");
}
/* The fall now consumes the published MD1 actor. Run both the positive
 * and corrupted cases against the same live factory entry. */
static void registered_om307_fall_entry(const uint8_t *elf, size_t elf_bytes, gh_enemy_actor *enemy,
                                        gh_boot_work *work, const gh_motion_ik_globals *ik,
                                        const uint8_t *baseline)
{
  gh_game_init_state *init = enemy->entry.b.init;
  gh_actor_model *model = &enemy->entry.initialize.model.model;
  uint8_t *raw = enemy->entry.object.view.bytes, player_bytes[0x640] = {0};
  const uint8_t *resource = enemy->entry.resource.bytes;
  C(gh_enemy_entry_model_is_default_counter(model) && gh_enemy_entry_model_has_registered_resource(model));
  uint8_t *position = enemy->entry.object.view.alias_f0;
  C(position >= raw && (size_t)(position - raw) <= enemy->entry.object.view.size - 16);
  float rate = 1;
  enemy->b.canonical_rate = &rate;
  gh_title_player_view player = {
      .bytes = player_bytes, .size = sizeof(player_bytes), .alias_f0 = player_bytes + 0xf0};
  const gh_actor_motion_bindings bindings = {.model = model,
                                             .work = work,
                                             .resource = resource,
                                             .resource_bytes = enemy->entry.resource.file_extent,
                                             .ik_globals = ik};
  const uint32_t handle = enemy->entry.handle;
  const uint32_t identity[] = {0, 0x203, 19, 0, 0, 0x202, 0x4479c8, 0x4479c8, 10};
  for(unsigned lethal=0;lethal<2;++lethal)for(unsigned phase=0;phase<=2;phase+=2)for(unsigned trial=0;trial<=13;++trial){
  uint32_t fields[9];memcpy(fields,identity,sizeof(fields));if(trial&&trial<=9)++fields[trial-1];
  memcpy(raw,baseline,GH_EM202_BYTES);enemy->entry.handle=handle+fields[0];enemy->entry.request.entry_number=trial==13?18:19;
  word_at(raw+0x2f4,0x0a01u|((trial==11?4:phase)<<16)|(trial==10?0x01000000u:0));
  word_at(raw+0x564,fields[1]);raw[0x640]=(uint8_t)fields[2];raw[0x1650]=(uint8_t)fields[3];
  word_at(raw+0x16c4,fields[4]);raw[0x2fe]=(uint8_t)fields[5];raw[0x2ff]=(uint8_t)(fields[5]>>8);
  word_at(raw+0x214,fields[6]);enemy->entry.object.view.original_vtable214=fields[7];
   word_at(raw+0x17b4,fields[8]);word_at(raw+0x548,((trial==12?0x8000u:lethal?0u:6u)<<16)|74u);
  raw[0x17c3]=(uint8_t)(phase!=0);
  word_at(position+12,0x3e800000);raw[0x570]=7;word_at(raw+0x574,2);
  enemy->motion.motion=(gh_actor_motion){.b=bindings,.bound=1,.complete=1};
  gh_game_mt_seed_0030f2b0(&init->random,77);gh_game_mt expected=init->random;uint32_t draw=0;
  if(!trial&&!phase)C(!gh_game_mt_next_0030f348(&expected,&draw));
  gh_enemy202_move move={.stage=8,.dispatch_pc=0x24c0f0};
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK);
  if(trial){
   const uint32_t pc=trial==8?0:0x24c0f0;
   if(move.frontier!=pc)fprintf(stderr,"A01 negative phase%u trial%u pc%08X\n",phase,trial,move.frontier);
   C(move.frontier==pc&&!move.substate67_motion.active);
  }else{
   const unsigned row=phase?0x630:0x628;const gh_actor_motion_call *call=&move.substate67_motion;
   C(move.frontier==0x306200&&move.pending_ai_pc==0x255eb0&&call->active&&call->release_previous&&
     call->pending&&call->pending_kind==7&&call->pending_mode==2&&call->start_frame_bits==0&&
     call->blend_frames==(phase?0u:3u)&&call->flags==(phase||(draw&1u)?2u:0u)&&
     call->motion_offset==read_word(resource+row)&&call->candidate_offset==read_word(resource+row+4));
   C(move.reaction_ray_from[3]==.25f&&move.reaction_ray_to[3]==.25f&&
     read_word(raw+0x5c4)==(phase?0x3e1fbe77u:0xbec7ae15u)&&(read_word(raw+0x16d0)&0x10000u));
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
     move.frontier==0x306200&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
  C(!memcmp(&expected,&init->random,sizeof(expected)));
 }
 /* The original phase1 commits its first turn and fall before the floor
  * callback. A missing table pauses that exact invocation, including W. */
 memcpy(raw,baseline,GH_EM202_BYTES);enemy->entry.handle=handle;enemy->entry.request.entry_number=19;
 enemy->entry.object.view.original_vtable214=0x4479c8;word_at(raw+0x214,0x4479c8);
 word_at(raw+0x2f4,0x00010a01);word_at(raw+0x548,(6u<<16)|74u);word_at(raw+0x17b4,10);
 word_at(raw+0x564,0x203);raw[0x640]=19;raw[0x2fe]=2;raw[0x2ff]=2;
 word_at(raw+0x5a8,0x3f800000);word_at((uint8_t *)work+0x55c,0x3f800000);
 const float start[4]={1,2,3,.25f},target[3]={2,2,3};memcpy(position,start,16);memcpy(raw+0x5d0,target,12);
 word_at(raw+0x5f0,10);word_at(raw+0x5c4,0xbec7ae15);
 gh_game_mt_seed_0030f2b0(&init->random,77);const gh_game_mt expected=init->random;
 enemy->motion.motion=(gh_actor_motion){.b=bindings,.bound=1,.complete=1};
 gh_enemy202_move move={.stage=8,.dispatch_pc=0x24c0f0};
 /* A failed 2A7498 numeric callee still follows the original countdown
  * store. Retrying that invocation must not decrement the timer again. */
 word_at(raw+0x104,0x7fc00000);
 C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
   move.state1_phase==19&&read_word(raw+0x5f0)==9&&read_word(position+4)==0x40000000&&
   read_word(raw+0x5c4)==0xbec7ae15&&!memcmp(&expected,&init->random,sizeof(expected)));
 C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
   move.state1_phase==19&&read_word(raw+0x5f0)==9&&read_word(position+4)==0x40000000&&
   !memcmp(move.reaction_ray_from,start,16)&&!memcmp(move.reaction_ray_to,start,16));
 word_at(raw+0x104,0);
 C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&move.frontier==0x131e10);
 const uint32_t fallen=read_word(position+4),speed=read_word(raw+0x5c4),yaw=read_word(raw+0x104);
 C(read_word(raw+0x5f0)==9&&fallen<0x40000000u&&speed!=0xbec7ae15&&
   !memcmp(move.reaction_ray_from,start,16)&&!memcmp(move.reaction_ray_to,start,16)&&
   !memcmp(&expected,&init->random,sizeof(expected)));
 C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&move.frontier==0x131e10&&
   read_word(position+4)==fallen&&read_word(raw+0x5c4)==speed&&read_word(raw+0x104)==yaw&&read_word(raw+0x5f0)==9&&
   !memcmp(move.reaction_ray_from,start,16)&&!memcmp(move.reaction_ray_to,start,16)&&!memcmp(&expected,&init->random,sizeof(expected)));
 /* Phase3's pre-sample SEQbit4 gate skips gravity AND rays, even if the
  * unused velocity is non-finite. Sampling still reaches its real boundary. */
 word_at(raw+0x2f4,0x00030a01);word_at(raw+0x5f0,0);word_at(raw+0x5c4,0x7fc00000);
 word_at(raw+0x3ac,0);enemy->motion.motion=(gh_actor_motion){.b=bindings,.bound=1,.complete=1};
 move=(gh_enemy202_move){.stage=8,.dispatch_pc=0x24c0f0};
 const gh_actor_motion_status skipped=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
 C(skipped!=GH_ACTOR_MOTION_OK&&move.state1_phase>=15&&move.frontier&&move.frontier!=0x131e10);
 printf("A01 finite-pose SEQ4-clear boundary %08X cursor%u\n",move.frontier,move.state1_phase);
 C(read_word(raw+0x5c4)==0x7fc00000&&read_word(position+4)==fallen&&(read_word(raw+0x434)&8u)&&
   !memcmp(&expected,&init->random,sizeof(expected)));
 enemy->b.canonical_rate = NULL;
 puts(
     "PASS registered MD1 alive/HP0 A01: ELF dispatch255EB0, actual EM02 628/630 C1+parameters, one mirrorMT/retry,13 identity exclusions per HP profile, same-invocation turn/fall XYZW cursor, pre-sample SEQ4 gate");
}
typedef struct {const gh_title_player_view *actor;unsigned attempts,accepted;int reject;} landing_release_probe;
static gh_actor_motion_status landing_release(void *opaque,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *frontier)
{
 landing_release_probe *p=opaque;C(actor==p->actor&&kind==7&&mode==2);++p->attempts;
 if(p->reject){*frontier=0x306200;return GH_ACTOR_MOTION_UNSUPPORTED;}
 ++p->accepted;return GH_ACTOR_MOTION_OK;
}
typedef struct {const gh_actor_model *model;const gh_title_player_view *actor;unsigned attempts,accepted;int reject;int16_t program;} death_voice_probe;
static gh_actor_motion_status death_voice(void *opaque,const gh_motion_sound_request *request,
 uint32_t *handle,uint32_t *frontier)
{
 death_voice_probe *p=opaque;C(request->model==p->model&&request->actor==p->actor&&
   request->bank==1&&request->program==p->program&&!request->part&&!request->other_actor&&
   !request->argument7&&!request->argument8);++p->attempts;
 if(p->reject){*frontier=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;}
 ++p->accepted;*handle=1;return GH_ACTOR_MOTION_OK;
}
static void west_om307_death_rows(gh_enemy_actor *enemy,gh_game_init_state *init,
 const gh_title_player_view *player,const gh_actor_motion_bindings *original_bindings,
 const uint8_t *baseline,const uint8_t *elf,size_t elf_bytes)
{
 uint8_t *raw=enemy->entry.object.view.bytes;gh_actor_model *model=&enemy->entry.initialize.model.model;
 const gh_model_view script=model->script;const gh_object_view resource=enemy->entry.resource;
 const gh_enemy_request request=enemy->entry.request;gh_boot_work *work=enemy->entry.b.work;
 gh_bundle_entry md0;C(!gh_enemy_bundle_find(resource.bytes,resource.file_extent,"MD",0,&md0));
 const uint32_t mtb[]={0x1f3840,0x1f5180,0x1f6cc0,0x1f8840};
 const uint32_t seq[]={0x1f5140,0x1f6c80,0x1f8800,0x1fa680};
 const unsigned rows[]={0x370,0x378,0x380,0x388};
 for(unsigned i=0;i<4;++i)C(read_word(resource.bytes+rows[i])==mtb[i]&&
   read_word(resource.bytes+rows[i]+4)==seq[i]&&!(read_word(resource.bytes+seq[i]+0x14)>>16));
 for(unsigned mirror=0;mirror<2;++mirror)for(unsigned back=0;back<2;++back)for(unsigned choice=0;choice<2;++choice){
  unsigned seed=0;uint32_t draw;gh_game_mt expected;
  do{gh_game_mt_seed_0030f2b0(&expected,seed++);C(!gh_game_mt_next_0030f348(&expected,&draw));}
   while((draw&1u)!=choice);
  const unsigned selected=back*2u+(choice?0u:1u);
  for(unsigned trial=0;trial<=(mirror&&back&&choice?13u:1u);++trial){
   memcpy(raw,baseline,GH_EM202_BYTES);work->room=0x100;model->script=script;model->native_identity=model;
   enemy->entry.request=request;enemy->entry.resource=resource;enemy->entry.published=1;
   enemy->entry.object.view.original_vtable214=0x4479c8;
   word_at(raw+0x2f4,0x0102);word_at(raw+0x548,74);word_at(raw+0x17b4,10);
   word_at(raw+0x16d0,0x04200002);word_at(raw+0x16d4,0x08000000);
   word_at(raw+0x3ac,back?0x200:0);raw[0x17c3]=(uint8_t)mirror;
   word_at(raw+0x570,7);word_at(raw+0x574,2);word_at(raw+0x424,0);
   word_at(raw+0x5a8,0x3f800000);
   landing_release_probe release={.actor=&model->root,.reject=1};
   death_voice_probe voice={.model=model,.actor=&enemy->entry.object.view,.reject=1,.program=8};
   gh_actor_motion_bindings bindings=*original_bindings;bindings.effect=landing_release;bindings.context=&release;
   bindings.sound=death_voice;bindings.sound_context=&voice;
   enemy->motion.motion=(gh_actor_motion){.b=bindings,.bound=1,.complete=1,.sequence_valid=1,
     .sequence_offset=0x262340};
   C(!gh_motion_open_mtb3(resource.bytes,resource.file_extent,0x2612c0,&enemy->motion.motion.motion));
   float invalid_rate=NAN;enemy->b.canonical_rate=&invalid_rate;
   gh_game_mt_seed_0030f2b0(&init->random,seed-1);const gh_game_mt before=init->random;
   switch(trial){
    case 1:work->room=0x101;break;
    case 2:raw[0x640]=18;break;
    case 3:word_at(raw+0x564,0x200);break;
    case 4:raw[0x1650]=1;break;
    case 5:word_at(raw+0x16c4,1);break;
    case 6:word_at(raw+0x548,(1u<<16)|74u);break;
    case 7:word_at(raw+0x17b4,11);break;
    case 8:raw[0x2f7]=1;break;
    case 9:C(!gh_model_open_scr(md0.bytes,md0.size,&model->script));break;
    case 10:model->native_identity=NULL;break;
    case 11:enemy->entry.resource.file_extent_known=0;break;
    case 12:enemy->entry.request.entry_number=18;break;
    case 13:enemy->motion.motion.b.resource++;break;
   }
   gh_enemy202_move move={.stage=8,.dispatch_pc=0x25e600};
   C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK);
   /* 25EDC8 reads +564, then 25EDF4 tests SEQ200. Changing just
    * the room number leaves the same registered actor and issued pair.
    * Require the full release, cue and retry sequence in both rooms. */
   if (trial > 1) {
     C(!move.substate67_motion.active && !release.attempts && !voice.attempts &&
       !memcmp(&before, &init->random, sizeof(before)));
     continue;
   }
   gh_actor_motion_call *call=&move.substate67_motion;
   if(move.frontier!=0x306200)fprintf(stderr,"death row%03X mirror%u pc%08X phase%u\n",rows[selected],mirror,move.frontier,move.death_phase);
   C(move.frontier==0x306200&&move.pending_ai_pc==0x25ed00&&move.death_phase==2&&
     move.reaction_resource_offset==rows[selected]&&call->motion_offset==mtb[selected]&&
     call->candidate_offset==seq[selected]&&call->start_frame_bits==0&&call->blend_frames==5&&
     call->flags==2u*mirror&&call->release_previous&&call->stage==1&&call->index==1&&
     call->pending_kind==7&&call->pending_mode==2&&release.attempts==1&&!release.accepted&&
     !voice.attempts&&!memcmp(&expected,&init->random,sizeof(expected)));
   C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
     move.frontier==0x306200&&release.attempts==2&&!release.accepted&&!voice.attempts&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   release.reject=0;
   C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK);
   if(move.frontier!=0x2cba48)fprintf(stderr,"death bind row%03X mirror%u pc%08X stage%u detail%u\n",rows[selected],mirror,move.frontier,enemy->motion.motion.stage,enemy->motion.motion.detail);
   C(move.frontier==0x2cba48&&call->complete&&move.death_phase==4&&raw[0x2f6]==0&&
     release.attempts==3&&release.accepted==1&&voice.attempts==1&&!voice.accepted&&
     enemy->motion.motion.complete&&enemy->motion.motion.sequence_valid&&
     enemy->motion.motion.motion.offset==mtb[selected]&&enemy->motion.motion.sequence_offset==seq[selected]&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
     move.frontier==0x2cba48&&voice.attempts==2&&!voice.accepted&&release.attempts==3&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   voice.reject=0;
   C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
     move.frontier==0x157c18&&move.death_phase==5&&raw[0x2f6]==1&&
     voice.attempts==3&&voice.accepted==1&&release.attempts==3&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
     move.frontier==0x157c18&&voice.attempts==3&&voice.accepted==1&&release.attempts==3&&
     read_word(raw+0x548)==74&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
 }
 model->script=script;model->native_identity=model;enemy->entry.resource=resource;enemy->entry.request=request;
 enemy->entry.published=1;work->room=0x100;
 puts(
     "PASS stamp19 original25ED00: real MD1/four EM02 default rows, one selectionMT, flags0/2 start0 blend5 C1, oldSEQ skip/570 release retry, local1+8 voice retry, same-call sample across two room values and 12 exclusions without reward/credit");
}
static void registered_om307_hp0_landing(const uint8_t *elf, size_t elf_bytes, gh_enemy_actor *enemy,
                                         gh_boot_work *work, const uint8_t *baseline)
{
  gh_game_init_state *init = enemy->entry.b.init;
  const gh_object_view original_resource = enemy->entry.resource;
  const gh_enemy_request request = enemy->entry.request;
  const uint8_t *resource = original_resource.bytes;
  const size_t resource_bytes = original_resource.file_extent;
  uint8_t *raw = enemy->entry.object.view.bytes, player_bytes[0x640] = {0};
  const gh_title_player_view player = {
      .bytes = player_bytes, .size = sizeof(player_bytes), .alias_f0 = player_bytes + 0xf0};
  memcpy(raw, baseline, GH_EM202_BYTES);
  gh_actor_model *model = &enemy->entry.initialize.model.model;
  gh_bundle_entry md, md0;
  C(!gh_enemy_bundle_find(resource, resource_bytes, "MD", 1, &md));
  C(!gh_enemy_bundle_find(resource, resource_bytes, "MD", 0, &md0));
  C(model->ready && model->parts_ready && model->part_count && model->native_identity == model &&
    model->script.bytes == md.bytes && model->script.size == md.size);
  gh_motion_ik_globals ik = {0};
  C(!gh_motion_ik_globals_from_elf(&ik, elf, elf_bytes));
  landing_release_probe probe = {.actor = &model->root, .reject = 1};
  const gh_actor_motion_bindings bindings = {.model = model,
                                             .work = work,
                                             .resource = resource,
                                             .resource_bytes = resource_bytes,
                                             .ik_globals = &ik,
                                             .effect = landing_release,
                                             .context = &probe};
  C(gh_enemy_entry_model_is_default_counter(model));
  const gh_model_view script = model->script;
  const uint8_t effect_record[12] = {0xff, 0xff, 0xff, 0xff, 1, 0, 0, 0x58, 2, 0, 1, 0};
  C(read_word(resource + 0x5c0) == 0x2612c0 && read_word(resource + 0x5c4) == 0x262340 &&
    !memcmp(resource + 0x26237c, effect_record, 12));
  /* These authored rows use the same default outcome for both second-draw
  * arms. Test both first-draw mirror bits on the actual canonical MD1 model. */
  for (unsigned mirror = 0; mirror < 2; ++mirror) {
    unsigned seed = 0;
    gh_game_mt expected;
    uint32_t first, unused;
    do {
      gh_game_mt_seed_0030f2b0(&expected, seed++);
      C(!gh_game_mt_next_0030f348(&expected, &first));
    } while ((first & 1u) != mirror);
    C(!gh_game_mt_next_0030f348(&expected, &unused));
    /* Exclusions run before the positive bind mutates the real part poses. */
    for (unsigned iteration = 0; iteration <= 21; ++iteration) {
      const unsigned trial = iteration == 21 ? 0 : iteration + 1;
      memcpy(raw, baseline, GH_EM202_BYTES);
      work->room = 0x100;
      model->script = script;
      model->native_identity = model;
      enemy->entry.published = 1;
      enemy->entry.resource = original_resource;
      enemy->entry.request = request;
      enemy->entry.object.view.original_vtable214 = 0x4479c8;
      enemy->motion.motion = (gh_actor_motion){.b = bindings, .bound = 1, .complete = 1};
      enemy->b.canonical_rate = NULL;
      probe = (landing_release_probe){.actor = &model->root, .reject = 1};
      word_at(raw + 0x2f4, 0x00020801);
      word_at(raw + 0x548, 74);
      word_at(raw + 0x17b4, 10);
      word_at(raw + 0x16d0, 0x04200002);
      word_at(raw + 0x16d4, 0x08000000);
      word_at(raw + 0x5a8, 0x3f800000);
      word_at(raw + 0x570, 7);
      word_at(raw + 0x574, 2);
      word_at(raw + 0x6ec, 0);
      word_at(raw + 0x6f0, 0);
      word_at(raw + 0x700, 0);
      word_at(raw + 0x704, 0);
      gh_game_mt_seed_0030f2b0(&init->random, seed - 1);
      const gh_game_mt before = init->random;
      switch (trial) {
      case 1:
        work->room = 0x101;
        break;
      case 2:
        raw[0x2fe] = 3;
        break;
      case 3:
        word_at(raw + 0x564, 0x200);
        break;
      case 4:
        raw[0x640] = 18;
        break;
      case 5:
        raw[0x1650] = 1;
        break;
      case 6:
        word_at(raw + 0x16c4, 1);
        break;
      case 7:
        word_at(raw + 0x548, (1u << 16) | 74u);
        break;
      case 8:
        word_at(raw + 0x17b4, 11);
        break;
      case 9:
        raw[0x2f6] = 1;
        break;
      case 10:
        raw[0x2f7] = 1;
        break;
      case 11:
        C(!gh_model_open_scr(md0.bytes, md0.size, &model->script));
        break;
      case 12:
        enemy->motion.motion.b.model = NULL;
        break;
      case 13:
        model->native_identity = NULL;
        break;
      case 14:
        enemy->entry.resource.file_extent_known = 0;
        break;
      case 15:
        enemy->entry.resource.kind = 0x203;
        break;
      case 16:
        --enemy->motion.motion.b.resource_bytes;
        break;
      case 17:
        enemy->entry.published = 0;
        break;
      case 18:
        word_at(raw + 0x214, 0x4479c9);
        break;
      case 19:
        enemy->entry.object.view.original_vtable214 = 0x4479c9;
        break;
      case 20:
        enemy->entry.request.entry_number = 18;
        break;
      case 21:
        enemy->entry.resource.file_extent = 0x638;
        break;
      }
      gh_enemy202_move move = {.stage = 8, .dispatch_pc = 0x24c0f0};
      const gh_actor_motion_status result =
          gh_enemy202_move_00208be0(&move, enemy, &player, elf, elf_bytes);
      C(result != GH_ACTOR_MOTION_OK);
      if (trial) {
        if (probe.attempts || memcmp(&before, &init->random, sizeof(before)))
          fprintf(stderr, "landing negative%u mirror%u pc%08X attempts%u mt%u/%u\n", trial, mirror,
                  move.frontier, probe.attempts, init->random.index, before.index);
        C(!probe.attempts && !move.substate67_motion.active &&
          !memcmp(&before, &init->random, sizeof(before)));
        continue;
      }
      gh_actor_motion_call *call = &move.substate67_motion;
      if (move.frontier != 0x306200)
        fprintf(stderr, "landing mirror%u pc%08X phase%u\n", mirror, move.frontier, move.state1_phase);
      C(move.frontier == 0x306200 && move.pending_ai_pc == 0x254450 && move.state1_phase == 18 &&
        call->active && call->release_previous && call->pending_kind == 7 && call->pending_mode == 2 &&
        call->start_frame_bits == 0 && call->blend_frames == 3 && call->flags == 2u * mirror &&
        call->motion_offset == 0x2612c0 && call->candidate_offset == 0x262340 && raw[0x17c3] == mirror &&
        read_word(raw + 0x600) == 0x3f800000 && probe.attempts == 1 && !probe.accepted &&
        !memcmp(&expected, &init->random, sizeof(expected)));
      C(gh_enemy202_move_00208be0(&move, enemy, &player, elf, elf_bytes) != GH_ACTOR_MOTION_OK &&
        move.frontier == 0x306200 && probe.attempts == 2 && !probe.accepted &&
        !memcmp(&expected, &init->random, sizeof(expected)) && raw[0x2f6] == 2);
      probe.reject = 0;
      /* A deliberately absent canonical rate pauses AFTER the real 157568
    * constructor, before its first sample. No fake pose completion occurs. */
      C(gh_enemy202_move_00208be0(&move, enemy, &player, elf, elf_bytes) != GH_ACTOR_MOTION_OK);
      if (move.frontier != 0x157c18 || !call->complete)
        fprintf(stderr, "landing bind mirror%u pc%08X stage%u motionstage%u detail%u\n", mirror,
                move.frontier, call->stage, enemy->motion.motion.stage, enemy->motion.motion.detail);
      C(move.frontier == 0x157c18 && call->complete && probe.attempts == 3 && probe.accepted == 1 &&
        enemy->motion.motion.complete && enemy->motion.motion.sequence_valid &&
        enemy->motion.motion.motion.offset == 0x2612c0 &&
        enemy->motion.motion.sequence_offset == 0x262340 && raw[0x2f6] == 3 && move.state1_phase == 19 &&
        !memcmp(&expected, &init->random, sizeof(expected)));
      C(gh_enemy202_move_00208be0(&move, enemy, &player, elf, elf_bytes) != GH_ACTOR_MOTION_OK &&
        move.frontier == 0x157c18 && probe.attempts == 3 && probe.accepted == 1 && raw[0x2f6] == 3 &&
        !memcmp(&expected, &init->random, sizeof(expected)));
      gh_enemy202_move next = {.stage = 8, .dispatch_pc = 0x24c0f0};
      C(gh_enemy202_move_00208be0(&next, enemy, &player, elf, elf_bytes) != GH_ACTOR_MOTION_OK &&
        next.frontier == 0x157c18 && next.state1_phase == 19 && !next.substate67_motion.active &&
        probe.attempts == 3 && probe.accepted == 1 && !memcmp(&expected, &init->random, sizeof(expected)));
      /* Original frame1 flags1/part0 is sent through the floor-tail root
    * constructor. A deliberately unbound factory pauses before allocation. */
      gh_game_effects *effects = calloc(1, sizeof(*effects));
      C(effects);
      word_at(raw + 0x3ac, 1u << 16);
      raw[0x3b0] = 0x58;
      raw[0x3b1] = 2;
      word_at(raw + 0x3b4, UINT32_MAX);
      raw[0x3b8] = 0;
      raw[0x3b9] = 1;
      next = (gh_enemy202_move){.stage = 8,
                                .dispatch_pc = 0x24c0f0,
                                .pending_ai_pc = 0x254450,
                                .state1_phase = 24,
                                .substate67_stage = 9};
      next.impact_bindings.storage.effects = effects;
      C(gh_enemy202_move_00208be0(&next, enemy, &player, elf, elf_bytes) != GH_ACTOR_MOTION_OK &&
        next.frontier == 0x306528 && next.death_effect_create.active &&
        next.death_effect_create.configuration_death_part_zero == 1 && !next.death_effect_cursor);
      const gh_effect_create_call pending = next.death_effect_create;
      C(gh_enemy202_move_00208be0(&next, enemy, &player, elf, elf_bytes) != GH_ACTOR_MOTION_OK &&
        next.frontier == 0x306528 && !memcmp(&pending, &next.death_effect_create, sizeof(pending)) &&
        !next.death_effect_cursor && !memcmp(&expected, &init->random, sizeof(expected)));
      free(effects);
      /* SEQbit8 enters original terrain rays; absent tables remain131E10.
    * The same owner with a different bound row must remain26EB20. */
      word_at(raw + 0x3ac, 8);
      next = (gh_enemy202_move){.stage = 8,
                                .dispatch_pc = 0x24c0f0,
                                .pending_ai_pc = 0x254450,
                                .state1_phase = 24,
                                .substate67_stage = 11};
      C(gh_enemy202_move_00208be0(&next, enemy, &player, elf, elf_bytes) != GH_ACTOR_MOTION_OK &&
        next.frontier == 0x131e10 && !next.death_ground_cursor &&
        !memcmp(&expected, &init->random, sizeof(expected)));
      C(gh_enemy202_move_00208be0(&next, enemy, &player, elf, elf_bytes) != GH_ACTOR_MOTION_OK &&
        next.frontier == 0x131e10 && !next.death_ground_cursor &&
        !memcmp(&expected, &init->random, sizeof(expected)));
      enemy->motion.motion.motion.offset = read_word(resource + 0x630);
      next = (gh_enemy202_move){.stage = 8,
                                .dispatch_pc = 0x24c0f0,
                                .pending_ai_pc = 0x254450,
                                .state1_phase = 24,
                                .substate67_stage = 11};
      C(gh_enemy202_move_00208be0(&next, enemy, &player, elf, elf_bytes) != GH_ACTOR_MOTION_OK &&
        next.frontier == 0x26eb20 && !next.death_ground_cursor &&
        !memcmp(&expected, &init->random, sizeof(expected)));
      enemy->motion.motion.motion.offset = read_word(resource + 0x5c0);
      /* Unrecovered transform/quota/behavior cases remain honest25FE30
    * frontiers. This landing patch does not force a death subtype. */
      for (unsigned blocked = 0; blocked < 3; ++blocked) {
        init->enemies[0x53e] = (uint8_t)(blocked == 0);
        word_at(raw + 0x16d4, blocked == 1 ? 0x01000000 : 0x08000000);
        word_at(raw + 0x16d0, blocked == 2 ? 0x04200202 : 0x04200002);
        next = (gh_enemy202_move){
            .stage = 8, .dispatch_pc = 0x24c0f0, .pending_ai_pc = 0x254450, .state1_phase = 23};
        C(gh_enemy202_move_00208be0(&next, enemy, &player, elf, elf_bytes) != GH_ACTOR_MOTION_OK &&
          next.frontier == 0x25fe30 && raw[0x2f6] == 3 && read_word(raw + 0x548) == 74 &&
          init->enemies[0x53e] == (blocked == 0) && !memcmp(&expected, &init->random, sizeof(expected)));
      }
      init->enemies[0x53e] = 0;
    }
 }
 model->script=script;model->native_identity=model;
 west_om307_death_rows(enemy,init,&player,&bindings,baseline,elf,elf_bytes);
 puts("PASS HP0 stamp19 landing: actual EM02 MD1/5C0+5C4, mirror+mandatory dummy MT, flags0/2 start0 blend3 C1, real model bind, release/sample retry, phase3 no-reselection, root queue/SEQ8 rays, strict25FE30,21 identity/resource exclusions");
}
static void registered_om307_fall_root_queue(const uint8_t *elf, size_t elf_bytes, gh_enemy_actor *enemy,
                                             gh_boot_work *work, const uint8_t *baseline)
{
  gh_game_init_state *init = enemy->entry.b.init;
  gh_game_effects *effects = calloc(1, sizeof(*effects));
  C(effects);
  const gh_enemy_request request = enemy->entry.request;
  const gh_object_view original_resource = enemy->entry.resource;
  const uint8_t *resource = original_resource.bytes;
  const size_t resource_bytes = original_resource.file_extent;
  const uint32_t handle = enemy->entry.handle;
  uint8_t *raw = enemy->entry.object.view.bytes;
  gh_actor_model *model = &enemy->entry.initialize.model.model;
  const gh_title_player_view view = enemy->entry.object.view;
  const uint8_t original[12] = {0xff, 0xff, 0xff, 0xff, 0, 0, 0, 0x58, 2, 0, 1, 0};
  C(resource_bytes > 0x273d80 && read_word(resource + 0x630) == 0x272a00 &&
    read_word(resource + 0x634) == 0x273d40 && !memcmp(resource + 0x273d74, original, 12));
  for (unsigned lethal = 0; lethal < 2; ++lethal)
    for (unsigned trial = 0; trial <= 28; ++trial) {
      memcpy(raw, baseline, GH_EM202_BYTES);
      enemy->entry.handle = handle;
      enemy->entry.request = request;
      enemy->entry.resource = original_resource;
      enemy->entry.object.view = view;
      model->root = view;
      model->native_identity = model;
      gh_actor_motion *motion = &enemy->motion.motion;
      *motion = (gh_actor_motion){0};
      motion->b = (gh_actor_motion_bindings){
          .model = model, .work = work, .resource = resource, .resource_bytes = resource_bytes};
      motion->bound = motion->complete = motion->sequence_valid = 1;
      C(!gh_motion_open_mtb3(resource, resource_bytes, read_word(resource + 0x630), &motion->motion));
      motion->sequence_offset = read_word(resource + 0x634);
      word_at(raw + 0x214, 0x4479c8);
      word_at(raw + 0x2f4, 0x00030a01);
      raw[0x2fe] = 2;
      raw[0x2ff] = 2;
      word_at(raw + 0x564, 0x203);
      raw[0x640] = 19;
      word_at(raw + 0x548, ((lethal ? 0u : 6u) << 16) | 74u);
      word_at(raw + 0x17b4, 10);
      word_at(raw + 0x16d0, 0x04210002);
      word_at(raw + 0x16d4, 0x08000000);
      word_at(raw + 0x3ac, 1u << 16);
      raw[0x3b0] = 0x58;
      raw[0x3b1] = 2;
      word_at(raw + 0x3b4, UINT32_MAX);
      raw[0x3b9] = 1;
      gh_enemy202_move move = {
          .enemy = enemy, .stage = 8, .pending_ai_pc = 0x255eb0, .state1_phase = 18, .substate67_stage = 9};
      move.runtime = (gh_enemy_move_actor){.entry = &enemy->entry, .motion = motion};
      /* Leave the original factory's work unbound: pause after the real root
   * constructor, so caller mapping and retry can be checked independently. */
      move.impact_bindings.storage.effects = effects;
      switch (trial) {
      case 1:
        enemy->entry.handle++;
        break;
      case 2:
        raw[0x640] = 18;
        break;
      case 3:
        word_at(raw + 0x564, 0x200);
        break;
      case 4:
        raw[0x1650] = 1;
        break;
      case 5:
        word_at(raw + 0x16c4, 1);
        break;
      case 6:
        word_at(raw + 0x214, 0x4479c9);
        break;
      case 7:
        enemy->entry.object.view.original_vtable214 = 0x4479c9;
        break;
      case 8:
        raw[0x2fe] = 3;
        break;
      case 9:
        word_at(raw + 0x17b4, 12);
        break;
      case 10:
        word_at(raw + 0x548, (0x8000u << 16) | 74u);
        break;
      case 11:
        raw[0x2f6] = 1;
        break;
      case 12:
        raw[0x2f7] = 1;
        break;
      case 13:
        motion->motion.offset = read_word(resource + 0x628);
        break;
      case 14:
        motion->sequence_offset = read_word(resource + 0x62c);
        break;
      case 15:
        motion->sequence_valid = 0;
        break;
      case 16:
        enemy->entry.resource.kind = 0x203;
        break;
      case 17:
        enemy->entry.resource.file_extent_known = 0;
        break;
      case 18:
        model->native_identity = NULL;
        break;
      case 19:
        model->root.bytes = raw + 4;
        break;
      case 20:
        move.pending_ai_pc = 0x255eb1;
        break;
      case 21:
        move.state1_phase = 15;
        break;
      case 22:
        raw[0x3b1] = 3;
        break;
      case 23:
        raw[0x3b8] = 0xff;
        break;
      case 24:
        raw[0x3b9] = 3;
        break;
      case 25:
        word_at(raw + 0x3ac, 2u << 16);
        break;
      case 26:
        enemy->entry.request.entry_number = 18;
        break;
      case 27:
        enemy->entry.resource.file_extent = 0x638;
        break;
      case 28:
        move.substate67_stage = 8;
        break;
      }
      gh_game_mt_seed_0030f2b0(&init->random, 77);
      const gh_game_mt expected = init->random;
      C(gh_enemy_sequence_effects_0014fb48(&move) != GH_ACTOR_MOTION_OK);
      if (trial) {
        if (move.frontier != 0x14fb48)
          fprintf(stderr, "A01 root queue negative%u pc%08X\n", trial, move.frontier);
        C(move.frontier == 0x14fb48 && !move.death_effect_create.active && !move.death_effect_cursor);
      } else {
        const gh_effect_create_call pending = move.death_effect_create;
        C(move.frontier == 0x306528 && pending.active && !pending.complete &&
          pending.configuration_death_part_zero == 1 && pending.request.bank == 0x58 &&
          pending.request.index == 2 && pending.request.mode == -1 && pending.request.selector == -1 &&
          pending.request.actor == &enemy->entry.object.view && !move.reaction_resource_offset);
        for (unsigned retry = 0; retry < 2; ++retry)
          C(gh_enemy_sequence_effects_0014fb48(&move) != GH_ACTOR_MOTION_OK && move.frontier == 0x306528 &&
            !memcmp(&pending, &move.death_effect_create, sizeof(pending)) && !move.death_effect_cursor);
        /* Enter the actual public Move continuation at the original root Trans,
    * rather than constructing an imaginary SAMPLE-time effect callback. */
        uint8_t player_bytes[0x640] = {0};
        float rate = 1;
        const gh_title_player_view player = {
            .bytes = player_bytes, .size = sizeof(player_bytes), .alias_f0 = player_bytes + 0xf0};
        enemy->stage = 13;
        enemy->b.canonical_rate = &rate;
        gh_enemy202_move chained = {.stage = 8,
                                    .dispatch_pc = 0x24c0f0,
                                    .pending_ai_pc = 0x255eb0,
                                    .state1_phase = 17,
                                    .substate67_stage = 9};
        chained.impact_bindings.storage.effects = effects;
        C(gh_enemy202_move_00208be0(&chained, enemy, &player, elf, elf_bytes) != GH_ACTOR_MOTION_OK &&
          chained.frontier == 0x306528 && chained.state1_phase == 18 && chained.substate67_stage == 9 &&
          chained.death_effect_create.configuration_death_part_zero == 1 &&
          chained.death_effect_create.active &&
          chained.death_effect_create.request.actor == &enemy->entry.object.view);
        const gh_effect_create_call chained_pending = chained.death_effect_create;
        C(gh_enemy202_move_00208be0(&chained, enemy, &player, elf, elf_bytes) != GH_ACTOR_MOTION_OK &&
          chained.frontier == 0x306528 &&
          !memcmp(&chained_pending, &chained.death_effect_create, sizeof(chained_pending)) &&
          !chained.death_effect_cursor && chained.state1_phase == 18 && chained.substate67_stage == 9);
      }
      C(!memcmp(&expected, &init->random, sizeof(expected)) &&
        (read_word(raw + 0x548) >> 16) == (trial == 10 ? 0x8000u
                                           : lethal    ? 0u
                                                       : 6u));
    }
  enemy->entry.handle = handle;
  enemy->entry.request = request;
  enemy->entry.resource = original_resource;
  enemy->entry.object.view = view;
  enemy->b.canonical_rate = NULL;
  model->native_identity = model;
  model->root = view;
  free(effects);
  puts(
      "PASS alive/HP0 A01 original EM02 row630/634 frame0 queue at DONE18/body9 -> 306900 explicit root part0, unbound-factory retry without MT, debug-row-zero and28 identity/resource/queue exclusions per HP profile including SAMPLE15");
}

static void west_stamp8_square_front(const uint8_t *elf,size_t elf_bytes,
 const uint8_t *resource,size_t resource_bytes,const gh_bundle *room)
{
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(32*1024*1024,&heap));
 C(!gh_game_room_pools_initialize_002a5d80(&pools,room,heap));
 gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));gh_game_init_state *init=calloc(1,sizeof(*init));C(enemy&&init);
 gh_game_init_state_initialize(init);C(!gh_hitarea_objects_construct_001fde00(init,NULL)&&
   !gh_game_object_pool_reset_001fdea8(init));
 gh_boot_work work={.room=0x100};uint32_t fog=0,pc=0;int present;
 C(!gh_enemy202_allocate_003130e0(&enemy->entry.object,heap,&work,&present)&&present);
 uint8_t *raw=enemy->entry.object.view.bytes,player_bytes[0x640]={0},save_bytes[0x20]={0};
 const gh_title_player_view player={.bytes=player_bytes,.size=sizeof(player_bytes),.alias_f0=player_bytes+0xf0};
 word_at(player_bytes+0xf8,0x3f800000);
 const gh_object_view original_resource={.bytes=resource,.size=resource_bytes,.file_extent=resource_bytes,
   .file_extent_known=1,.kind=0x202};
 const gh_enemy_request request={.object_kind=0x202,.dependency_kind=0x200,.entry_number=8,.appearance=5};
 enemy->stage=13;enemy->entry.published=1;enemy->entry.b.init=init;enemy->entry.b.work=&work;
 enemy->entry.b.pools=&pools;enemy->entry.b.save=(gh_core_save_view){save_bytes,sizeof(save_bytes)};
 enemy->entry.resource=original_resource;enemy->entry.request=request;enemy->b.entry=enemy->entry.b;
 word_at(raw+0x564,0x200);word_at(raw+0x2fe,0x202);raw[0x640]=8;raw[0x1650]=5;
 int original=0;C(!gh_enemy_model_initialize_00208268(&enemy->entry.initialize.model,&enemy->entry.object.view,
   &enemy->entry.resource,&work,&pools,heap,&fog,GH_STATIC_BINARY32_REFERENCE,&original)&&original);
 gh_actor_model *model=&enemy->entry.initialize.model.model;gh_bundle_entry md,md1;
 C(!gh_enemy_bundle_find(resource,resource_bytes,"MD",0,&md)&&
   !gh_enemy_bundle_find(resource,resource_bytes,"MD",1,&md1));
 C(model->ready&&model->parts_ready&&model->part_count&&model->native_identity==model&&
   model->script.bytes==md.bytes&&model->script.size==md.size);
 const gh_model_view script=model->script;
 gh_hitarea_object *body=&enemy->hitareas.units[0];
 C(!gh_hitarea_object_create_001fe218(init,&enemy->entry.object.view,1,body,&present,&pc)&&present);
 enemy->hitareas.created[0]=1;
 const gh_title_player_view *last_source=NULL;
 C(!gh_hitarea_object_last_hit_actor(body,&last_source)&&!last_source);
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 const gh_actor_motion_bindings bindings={.model=model,.work=&work,.resource=resource,.resource_bytes=resource_bytes,
   .ik_globals=&ik};
 uint8_t baseline[GH_EM202_BYTES];memcpy(baseline,raw,sizeof(baseline));
 C(read_word(resource+0x2d0)==0x1daec0&&read_word(resource+0x2d4)==0x1dbc40&&
   read_word(resource+0x2d8)==0x1dbc80&&read_word(resource+0x2dc)==0x1dc940);
 const unsigned powers[]={3,4,6};
 for(unsigned power_index=0;power_index<3;++power_index)for(unsigned choice=0;choice<2;++choice){
  unsigned seed=0;uint32_t draw;gh_game_mt expected;
  do{gh_game_mt_seed_0030f2b0(&expected,seed++);C(!gh_game_mt_next_0030f348(&expected,&draw));}
   while((draw&1u)!=choice);
  for(unsigned iteration=0;iteration<=23;++iteration){
   const unsigned trial=iteration==23?0:iteration+1;
   memcpy(raw,baseline,sizeof(baseline));work.room=0x100;model->script=script;model->native_identity=model;
   enemy->entry.request=request;enemy->entry.resource=original_resource;enemy->entry.published=1;
   enemy->entry.object.view.original_vtable214=0x4479c8;
   word_at(raw+0x2f4,1);word_at(raw+0x548,(71u<<16)|74u);word_at(raw+0x17b4,powers[power_index]);
   word_at(raw+0x16d0,0x04200202);word_at(raw+0x16d4,0x08000000);word_at(raw+0x5b4,10);
   word_at(raw+0x570,7);word_at(raw+0x574,2);word_at(raw+0x5a8,0x3f800000);
   word_at((uint8_t *)&work+0x55c,0x3f800000);word_at(raw+0x424,0);
   landing_release_probe release={.actor=&model->root,.reject=1};
   death_voice_probe voice={.model=model,.actor=&enemy->entry.object.view,.reject=1,.program=0};
   gh_actor_motion_bindings bound=bindings;bound.effect=landing_release;bound.context=&release;
   bound.sound=death_voice;bound.sound_context=&voice;
   enemy->motion.motion=(gh_actor_motion){.b=bound,.bound=1,.complete=1};
   float invalid_rate=NAN;enemy->b.canonical_rate=&invalid_rate;
   gh_game_mt_seed_0030f2b0(&init->random,seed-1);const gh_game_mt before=init->random;
   switch(trial){
    case 1:work.room=0x300;break;
    case 2:enemy->entry.request.object_kind=0x203;break;
    case 3:word_at(raw+0x564,0x201);break;
    case 4:raw[0x640]=9;break;
    case 5:raw[0x1650]=4;break;
    case 6:word_at(raw+0x16c4,1);break;
    case 7:word_at(raw+0x548,74);break;
    case 8:word_at(raw+0x17b4,2);break;
    case 9:raw[0x2f6]=2;break;
    case 10:raw[0x2f7]=1;break;
    case 11:C(!gh_model_open_scr(md1.bytes,md1.size,&model->script));break;
    case 12:model->native_identity=NULL;break;
    case 13:enemy->entry.resource.file_extent_known=0;break;
    case 14:enemy->entry.resource.kind=0x203;break;
    case 15:--enemy->motion.motion.b.resource_bytes;break;
    case 16:enemy->entry.published=0;break;
    case 17:word_at(raw+0x214,0x4479c9);break;
    case 18:enemy->entry.object.view.original_vtable214=0x4479c9;break;
    case 19:enemy->entry.request.entry_number=9;break;
    case 20:enemy->entry.request.appearance=4;break;
    case 21:word_at(raw+0x17b4,5);break;
    case 22:word_at(raw+0x17b4,12);break;
    case 23:word_at(raw+0x17b4,80);break;
   }
   gh_enemy202_move move={.stage=8,.dispatch_pc=0x24c0f0};
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK);
   if(trial){
    if(move.substate67_motion.active||release.attempts||memcmp(&before,&init->random,sizeof(before)))
     fprintf(stderr,"stamp8 negative%u pc%08X cursor%u\n",trial,move.frontier,move.state1_phase);
    C(!move.substate67_motion.active&&!release.attempts&&!voice.attempts&&
      !memcmp(&before,&init->random,sizeof(before)));continue;
   }
   gh_actor_motion_call *call=&move.substate67_motion;const size_t row=choice?0x2d0:0x2d8;
   C(move.frontier==0x306200&&move.pending_ai_pc==0x24c3c8&&move.state1_phase==7&&
     move.reaction_resource_offset==row&&call->motion_offset==read_word(resource+row)&&
     call->candidate_offset==read_word(resource+row+4)&&call->start_frame_bits==0&&
     call->blend_frames==2&&!call->flags&&call->release_previous&&call->pending_kind==7&&
     call->pending_mode==2&&release.attempts==1&&!voice.attempts&&!memcmp(&expected,&init->random,sizeof(expected)));
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
     move.frontier==0x306200&&release.attempts==2&&!release.accepted&&!voice.attempts&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   release.reject=0;
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
     move.frontier==0x2cba48&&call->complete&&move.state1_phase==8&&raw[0x2f6]==0&&
     release.attempts==3&&release.accepted==1&&voice.attempts==1&&!voice.accepted&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
     move.frontier==0x2cba48&&voice.attempts==2&&!voice.accepted&&release.attempts==3&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   voice.reject=0;
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
     move.frontier==0x157c18&&move.state1_phase==12&&raw[0x2f6]==1&&voice.attempts==3&&voice.accepted==1&&
     read_word(raw+0x5f0)==0&&read_word(raw+0x5f4)==15&&read_word(raw+0x600)==0x40a00000&&
     read_word(raw+0x604)==0x40000000&&read_word(raw+0x608)==0x41a00000&&
     !memcmp(raw+0x5d0,player_bytes+0xf0,12)&&read_word(raw+0x5b4)==10&&
     read_word(raw+0x548)==((71u<<16)|74u)&&read_word(raw+0x16d0)==0x04200202&&
     read_word(raw+0x16d4)==0x08000000&&!memcmp(&expected,&init->random,sizeof(expected)));
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
     move.frontier==0x157c18&&voice.attempts==3&&release.attempts==3&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   move=(gh_enemy202_move){.stage=8,.dispatch_pc=0x24c0f0};
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
     move.frontier==0x157c18&&!move.substate67_motion.active&&voice.attempts==3&&
     release.attempts==3&&!memcmp(&expected,&init->random,sizeof(expected)));
   /* Resume the SAME caller with its real rate. The original sample must
    * finish before the deliberately incomplete scene-tail fixture pauses.
    * A retry at that later boundary must not sample/apply root motion again. */
   invalid_rate=1;
   const gh_actor_motion_status sampled=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
   if(read_word(raw+0x430)!=0x3f800000||enemy->motion.motion.step_stage)
    fprintf(stderr,"stamp8 valid sample row%03zX status%u pc%08X caller%u step%u frame%08X\n",
      row,(unsigned)sampled,move.frontier,move.state1_phase,enemy->motion.motion.step_stage,read_word(raw+0x430));
   C(read_word(raw+0x430)==0x3f800000&&!enemy->motion.motion.step_stage&&
     move.frontier!=0x157c18&&voice.attempts==3&&release.attempts==3&&
     read_word(raw+0x548)==((71u<<16)|74u)&&!memcmp(&expected,&init->random,sizeof(expected)));
   const uint32_t paused_pc=move.frontier,wait=read_word(raw+0x5f4),yaw=read_word(raw+0x104);
   uint8_t paused_position[12];memcpy(paused_position,raw+0xf0,12);
   C(sampled!=GH_ACTOR_MOTION_OK);
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)==sampled&&
     move.frontier==paused_pc&&read_word(raw+0x430)==0x3f800000&&read_word(raw+0x5f4)==wait&&
     read_word(raw+0x104)==yaw&&!memcmp(raw+0xf0,paused_position,12)&&
     voice.attempts==3&&release.attempts==3&&!memcmp(&expected,&init->random,sizeof(expected)));
   printf("stamp8 row%03zX valid firstsample reached original tail%08X/cursor%u without sample/root-delta retry\n",
     row,paused_pc,move.substate67_stage);
  }
 }
 model->script=script;model->native_identity=model;
 C(!gh_hitarea_object_release_empty_001fe278(body,&pc)&&!gh_game_object_pool_release_001fdfa8(init,&pc));
 C(!gh_enemy_model_release_prefix(&enemy->entry.initialize.model)&&!gh_game_title_player_release(&enemy->entry.object));
 free(enemy);free(init);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 puts("PASS stamp8 Square powers3/4/6 front: actual allocated MD0/EM02 2D0+2D8, native empty Take sourceNULL fallback, one selectionMT, start0 blend2 C1+voice retries, unchanged HP/flags/stun, phase1 no-reselect/valid firstsample/tail retry and23 owner/resource/power exclusions");
}

static void placed_md2_slide(const uint8_t *elf,size_t elf_bytes,
 const uint8_t *resource,size_t resource_bytes,const gh_bundle *room,int north)
{
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(32*1024*1024,&heap));
 C(!gh_game_room_pools_initialize_002a5d80(&pools,room,heap));
 gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));gh_game_init_state *init=calloc(1,sizeof(*init));C(enemy&&init);
 const unsigned room_id=north?0x101:0x100;
 gh_boot_work work={.room=room_id};uint32_t fog=0;
 uint8_t player_bytes[0x640]={0},save_bytes[GH_CORE_SAVE_BYTES]={0},scenario=0,serial=0;
 gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));
 gh_stage_slots global_slots={0},room_slots={0};gh_game_objects *global,*objects;
 C(!gh_game_objects_create(&global_slots,0,&global)&&!gh_game_objects_create(&room_slots,1,&objects)&&
   !gh_stage_slots_reset(&global_slots,heap)&&!gh_stage_slots_reset(&room_slots,heap));
 int added;C(!gh_game_objects_add_pinned_001fece0(objects,0x202,resource,resource_bytes,&added)&&added&&
   !gh_game_objects_set_file_extent(objects,0x202,resource,resource_bytes));
 const gh_title_player_view player={.bytes=player_bytes,.size=sizeof(player_bytes),.alias_f0=player_bytes+0xf0};
 word_at(player_bytes+0xf8,0x3f800000);
 const gh_enemy_request request={.object_kind=0x202,.dependency_kind=0x20a,.appearance=north?0:3,
   .entry_number=north?20:0};
 const gh_enemy_entry_bindings factory={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,
   .work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save={save_bytes,sizeof(save_bytes)},
   .scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE};
 word_at((uint8_t *)&work+0x5e4,0x20000000); /* Original no-SE factory prefix, as in main. */
 int original=0;const gh_actor_model_status prefix=gh_enemy_entry_002905d0(&enemy->entry,&factory,&request,0,0,&original);
 if(prefix!=GH_ACTOR_MODEL_UNSUPPORTED||enemy->entry.frontier!=0x28ebf0)
  fprintf(stderr,"actor0 factory prefix status%u pc%08X stage%u published%u handle%u model%u\n",
    (unsigned)prefix,enemy->entry.frontier,enemy->entry.stage,enemy->entry.published,enemy->entry.handle,
    enemy->entry.initialize.model.model.ready);
 C(prefix==
   GH_ACTOR_MODEL_UNSUPPORTED&&enemy->entry.frontier==0x28ebf0&&enemy->entry.published&&enemy->entry.handle);
 word_at((uint8_t *)&work+0x5e4,0);
 const gh_object_view original_resource=enemy->entry.resource;
 enemy->stage=13;enemy->b.entry=enemy->entry.b;
 gh_game_math_globals math={0};gh_collision_pairs pairs={0};
 C(!gh_game_math_globals_from_elf(&math,elf,elf_bytes)&&
   !gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff)&&
   !gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 enemy->hitareas.b=(gh_hitarea_shape_bindings){.pairs=&pairs,.math=&math,.policy=GH_STATIC_BINARY32_REFERENCE};
 uint8_t *raw=enemy->entry.object.view.bytes;word_at(raw+0x16c4,north?0:9);
 gh_actor_model *model=&enemy->entry.initialize.model.model;gh_bundle_entry md,md0;
 C(!gh_enemy_bundle_find(resource,resource_bytes,"MD",2,&md)&&
   !gh_enemy_bundle_find(resource,resource_bytes,"MD",0,&md0));
 C(model->ready&&model->parts_ready&&model->part_count&&model->native_identity==model&&
   model->script.bytes==md.bytes&&model->script.size==md.size);
 const gh_model_view script=model->script;
 C(gh_enemy_entry_model_is_r101_slide_owner(model)==north);
 if(north){
  init->enemy_actors[enemy->entry.slot]=NULL;
  C(!gh_enemy_entry_model_is_r101_slide_owner(model));
  init->enemy_actors[enemy->entry.slot]=&enemy->entry.object;
  enemy->entry.resource.source.owner=NULL;
  C(!gh_enemy_entry_model_is_r101_slide_owner(model));
  enemy->entry.resource=original_resource;
  C(gh_enemy_entry_model_is_r101_slide_owner(model));
 }
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 const gh_actor_motion_bindings bindings={.model=model,.work=&work,.resource=resource,
   .resource_bytes=resource_bytes,.ik_globals=&ik};
 uint8_t baseline[GH_EM202_BYTES];memcpy(baseline,raw,sizeof(baseline));
 const unsigned rows[]={0x98c,0x998,0x9a0,0x9a8};
 const uint32_t mtb[]={0x31ef00,0x320600,0x321080,0x322380};
 const uint32_t seq[]={0x320500,0x321040,0x322300,0x323600};
 for(unsigned i=0;i<4;++i)C(read_word(resource+rows[i])==mtb[i]&&read_word(resource+rows[i]+4)==seq[i]);
 C(read_word(resource+0x994)==0x320580);
 /* The original3BF160 table has duplicate4000 thresholds, so its reachable
  * game levels here are1/2/3/5. Level4 shares the original level3 numbers. */
 const unsigned heats[]={0,1000,3000,4000},levels[]={1,2,3,5},turns[]={30,35,40,999};
 for(unsigned rank=0;rank<4;++rank)for(unsigned phase=0;phase<8;phase+=2){
  for(unsigned iteration=0;iteration<=20;++iteration){
   const unsigned trial=iteration==20?0:iteration+1;
   memcpy(raw,baseline,sizeof(baseline));work.room=room_id;model->script=script;model->native_identity=model;
   enemy->entry.request=request;enemy->entry.resource=original_resource;enemy->entry.published=1;
   enemy->entry.object.view.original_vtable214=0x4479c8;enemy->b.canonical_rate=NULL;
   word_at(save_bytes+0x1c,heats[rank]);word_at(raw+0x2f4,0x1900u|(phase<<16));
   word_at(raw+0x548,(148u<<16)|148u);word_at(raw+0x16d0,0x04200002);word_at(raw+0x16d4,0x08000000);
   word_at(raw+0x570,7);word_at(raw+0x574,2);word_at(raw+0x5a8,0x3f800000);
   word_at(raw+0x5fc,99);word_at(raw+0x5f4,99);
   landing_release_probe release={.actor=&model->root,.reject=1};
   gh_actor_motion_bindings bound=bindings;bound.effect=landing_release;bound.context=&release;
   enemy->motion.motion=(gh_actor_motion){.b=bound,.bound=1,.complete=1};
   for(unsigned i=1;i<5;++i){enemy->hitareas.created[i]=1;enemy->hitareas.units[i].fallback=1;}
   gh_game_mt_seed_0030f2b0(&init->random,77);const gh_game_mt before=init->random;
   switch(trial){
    case 1:work.room=north?0x100:0x101;break;
    case 2:enemy->entry.request.object_kind=0x203;break;
    case 3:word_at(raw+0x564,0x200);break;
    case 4:raw[0x640]=1;break;
    case 5:raw[0x1650]=4;break;
    case 6:if(north)enemy->entry.request.flags=1;else word_at(raw+0x16c4,8);break;
    case 7:word_at(raw+0x548,148);break;
    case 8:raw[0x2f5]=0x18;break;
    case 9:raw[0x2f6]=8;break;
    case 10:raw[0x2f7]=1;break;
    case 11:C(!gh_model_open_scr(md0.bytes,md0.size,&model->script));break;
    case 12:model->native_identity=NULL;break;
    case 13:enemy->entry.resource.file_extent_known=0;break;
    case 14:enemy->entry.resource.kind=0x203;break;
    case 15:--enemy->motion.motion.b.resource_bytes;break;
    case 16:enemy->entry.published=0;break;
    case 17:word_at(raw+0x214,0x4479c9);break;
    case 18:enemy->entry.object.view.original_vtable214=0x4479c9;break;
    case 19:enemy->entry.request.entry_number=1;break;
    case 20:raw[0x17c3]=1;break;
   }
   gh_enemy202_move move={.stage=10,.pending_ai_pc=0x2236e8};
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK);
   if(trial){
    C(!move.substate67_motion.active&&!release.attempts&&!memcmp(&before,&init->random,sizeof(before)));
    continue;
   }
   const unsigned pair=phase/2,sequence=phase?rows[pair]+4:0x98c+(levels[rank]>1?8:4);
   gh_actor_motion_call *call=&move.substate67_motion;
   if(move.frontier!=0x306200)fprintf(stderr,"actor0 slide level%u phase%u pc%08X\n",levels[rank],phase,move.frontier);
   C(move.frontier==0x306200&&call->active&&call->release_previous&&call->start_frame_bits==0&&
     call->blend_frames==(phase?2u:10u)&&!call->flags&&call->motion_offset==mtb[pair]&&
     call->candidate_offset==read_word(resource+sequence)&&call->pending_kind==7&&call->pending_mode==2&&
     raw[0x186a]==2&&(read_word(raw+0x16d4)&0x400u)&&release.attempts==1&&!release.accepted&&
     !memcmp(&before,&init->random,sizeof(before)));
   if(!phase){
    for(unsigned at=0x1870;at<=0x1884;at+=0x14)C(read_word(raw+at)==10&&read_word(raw+at+4)==40&&
      read_word(raw+at+8)==0x41&&!read_word(raw+at+12)&&(read_word(raw+at+16)&0xffffu)==0xf5);
    C(read_word(raw+0x5f0)==turns[rank]&&read_word(raw+0x5c8)==(levels[rank]==5?0x3f800000u:
      levels[rank]==1?0x3f000000u:0x3f400000u));
   }
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
     move.frontier==0x306200&&release.attempts==2&&!release.accepted&&!memcmp(&before,&init->random,sizeof(before)));
   release.reject=0;
   /* Original opening stores--5F0 before SetTgtTurn. Force a numeric pause
    * there and verify that retry retains the committed countdown. */
   if(!phase)word_at(raw+0x104,0x7fc00000);
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK);
   C(call->complete&&enemy->motion.motion.complete&&raw[0x2f6]==phase+1&&
     release.attempts==3&&release.accepted==1&&!memcmp(&before,&init->random,sizeof(before)));
   if(!phase){
    C(move.substate67_stage==210&&read_word(raw+0x5f0)==turns[rank]-1);
    C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
      move.substate67_stage==210&&read_word(raw+0x5f0)==turns[rank]-1&&release.attempts==3&&
      !memcmp(&before,&init->random,sizeof(before)));
    word_at(raw+0x104,0);
    C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK);
   }
   C(move.frontier==0x157c18&&move.substate67_stage==203&&
     read_word(raw+0x548)==((148u<<16)|148u)&&read_word(raw+0x16d0)==0x04200002&&
     read_word(raw+0x16d4)==0x08000400&&!memcmp(&before,&init->random,sizeof(before)));
   if(!phase)C(read_word(raw+0x5f0)==turns[rank]-1&&!read_word(raw+0x5fc));
   else C(read_word(raw+0x5f0)==(phase==2?4u:5u));
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
     move.frontier==0x157c18&&release.attempts==3&&!memcmp(&before,&init->random,sizeof(before)));
  }
 }
 model->script=script;model->native_identity=model;
 /* Resume only this invocation's original274FE8 return. Recovery writes
  * the next state before the original scene tail can pause; that retry
  * still owns the old bound row, not a newly selected getup action. */
 for(unsigned phase=5;phase<=7;phase+=2)for(unsigned flip=0;flip<2;++flip){
  memcpy(raw,baseline,sizeof(baseline));work.room=room_id;model->script=script;model->native_identity=model;
  enemy->entry.request=request;enemy->entry.resource=original_resource;enemy->entry.published=1;
  enemy->entry.object.view.original_vtable214=0x4479c8;
  word_at(raw+0x2f4,0x1900u|(phase<<16));word_at(raw+0x548,(148u<<16)|148u);
  word_at(raw+0x16d0,0x04200002);word_at(raw+0x16d4,0x08000400);word_at(raw+0x1734,flip?0x3f800000:0);
  gh_actor_motion *motion=&enemy->motion.motion;
  const unsigned row=phase==5?0x9a0:0x9a8;
  *motion=(gh_actor_motion){.b=bindings,.bound=1,.complete=1,.sequence_valid=1,
    .sequence_offset=read_word(resource+row+4)};
  C(!gh_motion_open_mtb3(resource,resource_bytes,read_word(resource+row),&motion->motion));
  gh_game_mt_seed_0030f2b0(&init->random,77);const gh_game_mt before=init->random;
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x2236e8,.substate67_stage=204,
    .substate67_phase=(uint8_t)phase};
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK);
  const uint32_t state=flip?0x1401:0x0d01,paused_pc=move.frontier;
  if(paused_pc!=0x2db6b0||read_word(raw+0x2f4)!=state||move.substate67_stage!=37)
   fprintf(stderr,"actor0 recovery phase%u flip%u pc%08X cursor%u state%08X MT%u/%u\n",
     phase,flip,paused_pc,move.substate67_stage,read_word(raw+0x2f4),init->random.index,before.index);
  C(paused_pc==0x2db6b0&&read_word(raw+0x2f4)==state&&move.substate67_stage==37&&
    !memcmp(&before,&init->random,sizeof(before)));
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
    move.frontier==paused_pc&&read_word(raw+0x2f4)==state&&move.substate67_stage==37&&
    !memcmp(&before,&init->random,sizeof(before)));
  motion->motion.offset=read_word(resource+0x98c);
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
    move.frontier==0x2236e8&&!memcmp(&before,&init->random,sizeof(before)));
  move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x2236e8};
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
    move.frontier==0x2236e8&&!move.substate67_motion.active&&!memcmp(&before,&init->random,sizeof(before)));
 }
 /* Feed only records authored by each bound original SEQ to14FB48.
  * An unbound factory pauses after the typed constructor, before any EST
  * allocation, so request provenance and cursor retry remain observable. */
 gh_game_effects *effects=calloc(1,sizeof(*effects));C(effects);
 const unsigned queue_rows[]={0x98c,0x98c,0x998,0x9a0,0x9a8};
 const unsigned queue_seq[]={0x320500,0x320580,0x321040,0x322300,0x323600};
 const unsigned queue_groups[]={0x15,0x1f,0x16,0x17,0x18},queue_phases[]={1,1,3,5,7};
 for(unsigned q=0;q<5;++q)for(unsigned trial=0;trial<=23;++trial){
  /* Keep the original 0..20 order; append R102 identity negatives only to group17. */
  if(trial>=21&&(q!=3||north))continue;
  memcpy(raw,baseline,sizeof(baseline));work.room=room_id;model->script=script;model->native_identity=model;
  enemy->entry.request=request;enemy->entry.resource=original_resource;enemy->entry.published=1;
  enemy->entry.object.view.original_vtable214=0x4479c8;
  word_at(raw+0x2f4,0x1900u|(queue_phases[q]<<16));word_at(raw+0x548,(148u<<16)|148u);
  word_at(raw+0x16d0,0x04200002);word_at(raw+0x16d4,0x08000400);
  word_at(raw+0x3ac,1u<<16);raw[0x3b0]=0x58;raw[0x3b1]=(uint8_t)queue_groups[q];
  word_at(raw+0x3b4,0);raw[0x3b8]=0xff;raw[0x3b9]=5;
  gh_actor_motion *motion=&enemy->motion.motion;
  *motion=(gh_actor_motion){.b=bindings,.bound=1,.complete=1,.sequence_valid=1,.sequence_offset=queue_seq[q]};
  C(!gh_motion_open_mtb3(resource,resource_bytes,read_word(resource+queue_rows[q]),&motion->motion));
  switch(trial){
   case 1:work.room=north?0x100:0x101;break;
   case 2:if(north)enemy->entry.request.flags=1;else word_at(raw+0x16c4,8);break;
   case 3:raw[0x640]=1;break;
   case 4:word_at(raw+0x564,0x200);break;
   case 5:C(!gh_model_open_scr(md0.bytes,md0.size,&model->script));break;
   case 6:enemy->entry.published=0;break;
   case 7:motion->motion.offset+=4;break;
   case 8:motion->sequence_offset+=4;break;
   case 9:model->native_identity=NULL;break;
   case 10:raw[0x3b0]=0x59;break;
   case 11:++raw[0x3b1];break;
   case 12:word_at(raw+0x3b4,1);break;
   case 13:raw[0x3b8]=0;break;
   case 14:raw[0x3b9]=7;break;
   case 15:word_at(raw+0x3ac,2u<<16);break;
   case 16:--model->script.size;break;
   case 17:motion->bound=0;break;
   case 18:motion->complete=0;break;
   case 19:motion->sequence_valid=0;break;
   case 20:word_at(raw+0x548,148);break;
   case 21:work.room=0x102;enemy->entry.request.entry_number=2;
      enemy->entry.request.appearance=5;enemy->entry.request.flags=0x10000000u;
      raw[0x640]=2;raw[0x1650]=5;word_at(raw+0x16c4,0);
      init->enemy_actors[enemy->entry.slot]=NULL;break;
   case 22:work.room=0x103;enemy->entry.request.entry_number=2;
      enemy->entry.request.appearance=5;enemy->entry.request.flags=0x10000000u;
      raw[0x640]=2;raw[0x1650]=5;word_at(raw+0x16c4,0);break;
   case 23:work.room=0x102;enemy->entry.request.entry_number=2;
      enemy->entry.request.appearance=5;enemy->entry.request.flags=0x10000000u;
      raw[0x640]=2;raw[0x1650]=5;word_at(raw+0x16c4,0);
      C(!gh_model_open_scr(md0.bytes,md0.size,&model->script));break;
  }
  gh_game_mt_seed_0030f2b0(&init->random,77);const gh_game_mt before=init->random;
  gh_enemy202_move move={.enemy=enemy,.stage=10,.pending_ai_pc=0x2236e8};
  move.runtime=(gh_enemy_move_actor){.entry=&enemy->entry,.motion=motion};
  move.impact_bindings.storage.effects=effects;
  C(gh_enemy_sequence_effects_0014fb48(&move)!=GH_ACTOR_MOTION_OK);
  if(trial){
   if(trial==21)init->enemy_actors[enemy->entry.slot]=&enemy->entry.object;
   C(move.frontier==0x14fb48&&!move.death_effect_create.active&&!move.death_effect_cursor);
  }else{
   if(move.frontier!=0x306528)fprintf(stderr,"actor0 queue%02X pc%08X active%u\n",queue_groups[q],move.frontier,move.death_effect_create.active);
   C(move.frontier==0x306528&&move.death_effect_create.active&&!move.death_effect_cursor&&
     move.death_effect_create.request.actor==&enemy->entry.object.view&&
     move.death_effect_create.request.bank==0x58&&move.death_effect_create.request.index==queue_groups[q]&&
     !move.death_effect_create.request.mode&&move.death_effect_create.request.selector==-1&&
     move.death_effect_create.configuration_model==model&&
     move.death_effect_create.configuration_nested_scale==read_word(raw+0x114));
   const gh_effect_create_call paused=move.death_effect_create;
   C(gh_enemy_sequence_effects_0014fb48(&move)!=GH_ACTOR_MOTION_OK&&move.frontier==0x306528&&
     !move.death_effect_cursor&&!memcmp(&paused,&move.death_effect_create,sizeof(paused)));
  }
  C(!memcmp(&before,&init->random,sizeof(before)));
 }
 free(effects);model->script=script;model->native_identity=model;
 enemy->entry.published=1;enemy->entry.request=request;enemy->entry.resource=original_resource;
 C(!gh_enemy_entry_abort_prefix(&enemy->entry));
 C(!gh_collision_pairs_release(&pairs));
 gh_game_objects_destroy(objects);gh_game_objects_destroy(global);
 free(enemy);free(init);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 if(north)puts("PASS R101 stamp20 original2236E8 four levels, C1 retry, five slide effect queues and owner exclusions");
 else puts("PASS R100 actor0 original2236E8: allocatedEM02 MD2/five rank-selected SEQpairs/phase0,2,4,6 parameters+C1, reachablelevels1/2/3/5, no selectionMT, realctor/release retry, committed turn countdown/numeric retry, five typed-model SEQqueues+retry and20 owner/phase/MD/request exclusions");
}

#include "registered_em02_grab_fixture.inc"
#include "r101_linked_partner_fixture.inc"
#include "registered_rear_evade_fixture.inc"
#include "registered_deflect_combo_fixture.inc"
#include "registered_destination_fixture.inc"
#include "registered_exchanged_pickup_fixture.inc"
#include "registered_em00_short_fixture.inc"
#include "registered_em00_escape_counter_fixture.inc"
#include "registered_em00_getup_fixture.inc"
#include "registered_em00_choice_fixture.inc"
/* Branch boundaries come from 2709A4..270BF8. The reference consumes
 * only the expected RNG draws, including the different busy checks. */
static void check_death_choice(uint8_t *elf, size_t bytes)
{
  /* One representative per original target, both sides of the flag
   * branch and out-of-range defaults. Verify the stream as well as the row. */
  static const struct {
    uint16_t dependency, even, odd;
    uint8_t voice, effect, companion, route;
  } cases[] = {{0x204, 0x338, 0x340, 0, 0, 0, 0},   {0x27a, 0x338, 0x340, 0, 0, 0, 0},
               {0x256, 0x338, 0x340, 0, 0, 0, 0},   {0x279, 0xad4, 0xacc, 0, 0, 0, 0},
               {0x251, 0xad4, 0xacc, 1, 0, 0, 0},   {0x260, 0x31a4, 0x31a4, 0, 0, 0, 0},
               {0x264, 0x33b0, 0x33b0, 0, 0, 1, 0}, {0x264, 0x33a8, 0x33a8, 0, 0, 1, 1},
               {0x265, 0x3988, 0x3988, 0, 1, 0, 0}, {0x205, 0x1760, 0x1768, 0, 0, 0, 0},
               {0x21f, 0x1760, 0x1768, 0, 0, 0, 0}, {0x20f, 0xf14, 0xf0c, 0, 0, 0, 0},
               {0x21e, 0x1338, 0x1340, 0, 0, 0, 0}};
  uint32_t pc = 0, draw;
  gh_game_mt stream = {0}, expected;
  gh_enemy_death_choice result = {0};
  unsigned seen = 0;
  for (unsigned seed = 1; seed < 32 && seen != 3; ++seed) {
    gh_game_mt_seed_0030f2b0(&stream, seed);
    expected = stream;
    C(!gh_game_mt_next_0030f348(&expected, &draw));
    const unsigned bit = draw & 1u;
    if (seen & (1u << bit))
      continue;
    seen |= 1u << bit;
    for (size_t i = 0; i < sizeof cases / sizeof *cases; ++i) {
      const uint32_t route = cases[i].route ? 0x10000000u : 0;
      size_t extent = 8u + (cases[i].even > cases[i].odd ? cases[i].even : cases[i].odd);
      gh_game_mt mt = stream;
      result.row = 0xffff;
      C(gh_enemy_death_choice_0025e874(elf, bytes, cases[i].dependency, route, extent - 1, &mt, &result,
                                       &pc) == GH_ACTOR_MOTION_BOUNDS);
      C(result.row == 0xffff && pc == 0x25e790 && !memcmp(&mt, &stream, sizeof mt));
      C(!gh_enemy_death_choice_0025e874(elf, bytes, cases[i].dependency, route, extent, &mt, &result, &pc));
      C(!pc && result.row == (bit ? cases[i].odd : cases[i].even));
      C(result.opening_voice == cases[i].voice && result.release_effect == cases[i].effect &&
        result.companion == cases[i].companion);
      C(!memcmp(&mt, cases[i].effect || cases[i].companion ? &stream : &expected, sizeof mt));
    }
  }
  C(seen == 3);
  const uint8_t *rows = gh_elf_file_span(elf, bytes, 0x443ac0, 0x75 * 4);
  C(rows);
  uint8_t *entry = elf + (rows - elf);
  const uint32_t saved = read_word(entry);
  expected = stream;
  word_at(entry, 0x25ea24);
  C(!gh_enemy_death_choice_0025e874(elf, bytes, 0x205, 0, 0x3990, &stream, &result, &pc));
  C(result.row == 0x3988 && result.release_effect && !memcmp(&stream, &expected, sizeof stream));
  word_at(entry, 0);
  C(gh_enemy_death_choice_0025e874(elf, bytes, 0x205, 0, 0x3990, &stream, &result, &pc) ==
    GH_ACTOR_MOTION_UNSUPPORTED);
  C(pc == 0x25e898 && !memcmp(&stream, &expected, sizeof stream));
  word_at(entry, saved);
  C(gh_enemy_death_choice_0025e874(elf, 0, 0x205, 0, 0x3990, &stream, &result, &pc) ==
    GH_ACTOR_MOTION_BOUNDS);
  C(pc == 0x25e894 && !memcmp(&stream, &expected, sizeof stream));
}

/* Compare the shared selector to the paired loads in each original
 * branch. The test reads instruction fields only from the user's ELF. */
static void check_stun_choice(uint8_t *elf, size_t bytes)
{
  gh_enemy_stun_choice out;
  for (unsigned phase = 0; phase <= 8; phase += 8) {
    const unsigned count = phase ? 125 : 122, first = phase ? 0x202 : 0x205;
    const uint8_t *table = gh_elf_file_span(elf, bytes, phase ? 0x442860 : 0x442670, 4 * count);
    C(table);
    for (unsigned i = 0; i < count; ++i) {
      const uint32_t pc = read_word(table + 4 * i);
      const uint8_t *block = gh_elf_file_span(elf, bytes, pc, 16);
      C(block && read_word(block) == 0x8e020304);
      const int companion = read_word(block + 4) == 0x8e070744;
      const uint32_t a = read_word(block + (companion ? 8 : 4));
      const uint32_t b = read_word(block + (!companion && read_word(block + 8) >> 16 == 0x8c44 ? 8 : 12));
      C(a >> 16 == 0x8c43 && b >> 16 == 0x8c44 && (b & 0xffff) == (a & 0xffff) + 4);
      C(gh_enemy_stun_choice_002581d0(elf, bytes, first + i, phase, &out));
      C(out.row == (a & 0xffff) && out.companion == (unsigned)companion);
    }
    C(gh_enemy_stun_choice_002581d0(NULL, 0, first - 1, phase, &out) && out.row == (phase ? 0x98 : 0x5f0));
    C(gh_enemy_stun_choice_002581d0(NULL, 0, first + count, phase, &out) &&
      out.row == (phase ? 0x98 : 0x5f0));
    uint8_t *slot = elf + (table - elf);
    const uint32_t saved = read_word(slot);
    word_at(slot, phase ? 0x25896c : 0x25821c);
    C(gh_enemy_stun_choice_002581d0(elf, bytes, first, phase, &out) && out.row == (phase ? 0x3724 : 0xadc));
    word_at(slot, phase ? 0x25897c : 0x258200);
    C(!gh_enemy_stun_choice_002581d0(elf, bytes, first, phase, &out) &&
      out.row == (phase ? 0x3724 : 0xadc));
    word_at(slot, saved);
    C(!gh_enemy_stun_choice_002581d0(elf, 0, first, phase, &out));
  }
  C(!gh_enemy_stun_choice_002581d0(elf, bytes, 0x200, 1, &out));
}

/* Exercise both original 125-entry dispatch tables against the real ELF. */
static void check_wait_choice(uint8_t *elf, size_t bytes)
{
  gh_game_mt mt;
  gh_game_mt_seed_0030f2b0(&mt, 37);
  gh_game_mt expected = mt;
  unsigned cue = 0;
  C(!gh_enemy_wait_cue_002744e0(elf, bytes, 0x256, 2, &mt, &cue) && cue == 11 &&
    !memcmp(&mt, &expected, sizeof(mt)));
  uint32_t first, second;
  unsigned branches = 0;
  for (unsigned i = 0; i < 16; ++i) {
    C(!gh_game_mt_next_0030f348(&expected, &first));
    unsigned value = 15;
    if (!(first & 1u)) {
      C(!gh_game_mt_next_0030f348(&expected, &second));
      value = (second & 1u) ? 14 : 11;
    }
    branches |= 1u << (first & 1u);
    C(!gh_enemy_wait_cue_002744e0(elf, bytes, 0x209, 0, &mt, &cue) && cue == value &&
      !memcmp(&mt, &expected, sizeof(mt)));
  }
  C(branches == 3);
  /* With flag 2 the even branch returns 10 directly. */
  branches = 0;
  for (unsigned i = 0; i < 16; ++i) {
    C(!gh_game_mt_next_0030f348(&expected, &first));
    C(!gh_enemy_wait_cue_002744e0(elf, bytes, 0x209, 2, &mt, &cue));
    C(cue == ((first & 1u) ? 15u : 10u) && !memcmp(&mt, &expected, sizeof(mt)));
    branches |= 1u << (first & 1u);
  }
  C(branches == 3);
  for (unsigned i = 0; i < 125; ++i)
    C(!gh_enemy_wait_cue_002744e0(elf, bytes, 0x202 + i, 0, &mt, &cue) && cue >= 10 && cue <= 17 &&
      cue != 12 && cue != 13);
  C(gh_enemy_wait_cue_002744e0(NULL, 0, 0x202, 0, &mt, &cue) == 0x2744e0);

  gh_enemy_wait_plan plan;
  for (unsigned six_c = 0; six_c < 2; ++six_c) {
    unsigned shared = 0;
    uint8_t pairs[0x4000] = {0};
    const uint8_t *table = gh_elf_file_span(elf, bytes, six_c ? 0x43aee0 : 0x43ac50, 125 * 4);
    C(table);
    for (unsigned i = 0; i < 125; ++i) {
      C(read_word(table + 4 * i));
      const unsigned dep = 0x202 + i;
      C(gh_enemy_wait_plan_for(elf, bytes, dep, six_c, 0, 0, &plan));
      gh_enemy_wait_plan issued;
      if (gh_enemy_unarmed_wait_plan(elf, bytes, dep, six_c, 0, &issued)) {
        shared++;
        C(!plan.child_slot && !plan.frame_byte && !issued.child_slot && !issued.frame_byte);
        /* One representative per row, independent of room or placement.
         * Use distinguishable words in each column to catch a +4/+8 swap. */
        const unsigned extent = gh_enemy_wait_extent(&plan);
        C(extent <= sizeof(pairs));
        for (unsigned j = 0; j < plan.count + plan.gate; j++) {
          const int low = j == plan.count;
          const unsigned row = low ? 0x2b4 : gh_enemy_wait_row_at(&plan, j);
          C(gh_enemy_wait_pick(&issued, plan.gate ? !low : j, j) == row);
          C(gh_enemy_wait_accepts(&issued, row, 0) && !gh_enemy_wait_accepts(&issued, row + 1, 0));
          const unsigned delta = plan.seq_delta;
          C((delta == 4 || delta == 8) && row + delta + 4 <= extent);
          const uint32_t motion = 0x10000u + row, sequence = 0x20000u + row + delta;
          memcpy(pairs + row, &motion, 4);
          memcpy(pairs + row + delta, &sequence, 4);
          C(gh_enemy_wait_bound(&issued, pairs, extent, motion, sequence) == row);
          C(!gh_enemy_wait_bound(&issued, pairs, extent, motion, sequence ^ 1));
          C(!gh_enemy_wait_bound(&issued, pairs, row + delta + 3, motion, sequence));
        }
      }
      if (dep != 0x214 && dep != 0x215)
        C(gh_enemy_wait_plan_for(elf, bytes, dep, six_c, 1, 0, &plan));
    }
    /* Patched SLUS table slots with no child call or mutable column. */
    C(shared == (six_c ? 122u : 116u));
  }
  /* Check the two actual secondary switches independently of native
   * selection. 6B skips the equipment row. 6C can also force it. */
  uint8_t directory[0x36c4] = {0};
  for (unsigned six_c = 0; six_c < 2; ++six_c) {
    const unsigned count = six_c ? 6 : 5;
    const uint8_t *targets = gh_elf_file_span(elf, bytes, six_c ? 0x43b0e0 : 0x43ae50, count * 4);
    C(targets && gh_enemy_wait_plan_for(elf, bytes, 0x202, six_c, 0, 0, &plan));
    for (unsigned i = 0; i < count; ++i) {
      const unsigned pc = read_word(targets + i * 4);
      const uint8_t *arm = gh_elf_file_span(elf, bytes, pc, six_c ? 20 : 16);
      C(arm);
      const unsigned row = read_word(arm + 4) & 0xffffu;
      /* The final 6C case falls through to 23C758. The other 6C
       * arms load the sequence in the branch delay slot. */
      const unsigned load = read_word(arm + (six_c && i + 1 < count ? 16 : 12));
      C((load >> 26) == 0x23u);
      const unsigned seq = load & 0xffffu;
      C(seq == row + 4 && gh_enemy_wait_pick(&plan, i, 0) == row);
      C(gh_enemy_wait_accepts(&plan, row, 0) && !gh_enemy_wait_accepts(&plan, row + 4, 0));
      C(gh_enemy_wait_accepts(&plan, row, 1) == (row == 0x3e4));
      const uint32_t pair[2] = {row * 2u, seq * 3u};
      memcpy(directory + row, pair, sizeof(pair));
      C(gh_default_wait_row(directory, sizeof(directory), pair[0], pair[1], six_c) == row);
      C(!gh_default_wait_row(directory, row + 7, pair[0], pair[1], six_c));
      C(!gh_default_wait_row(directory, sizeof(directory), pair[0], pair[1] + 1, six_c));
    }
    C(gh_enemy_wait_accepts(&plan, 0x3e4, 0) == (int)six_c);
    C(gh_enemy_wait_accepts(&plan, 0x3e4, 1) && !gh_enemy_wait_accepts(&plan, 0x3ec, 1));
  }
  C(gh_enemy_wait_plan_for(elf, bytes, 0x202, 1, 1, 0, &plan));
  C(gh_enemy_wait_accepts(&plan, 0x3e4, 0) && !gh_enemy_wait_accepts(&plan, 0x3ec, 0));
  C(gh_enemy_wait_plan_for(elf, bytes, 0x22f, 0, 0, 0, &plan));
  C(gh_enemy_wait_accepts(&plan, 0x13f0, 0) && gh_enemy_wait_accepts(&plan, 0x13e8, 0));
  C(!gh_enemy_wait_accepts(&plan, 0x13f8, 0));
  /* BA7C and C778 first draw uses the low bit, with a second draw only for odd. */
  for (unsigned six_c = 0; six_c < 2; ++six_c) {
    C(gh_enemy_wait_plan_for(elf, bytes, 0x204, six_c, 0, 0, &plan));
    C(gh_enemy_wait_pick(&plan, 0, 4) == 0x2b4);
    C(gh_enemy_wait_accepts(&plan, 0x2b4, 0) && !gh_enemy_wait_accepts(&plan, 0x2b4, 1));
    C(gh_enemy_wait_pick(&plan, 1, 0) == 0x3c4);
    C(gh_enemy_wait_pick(&plan, 1, 1) == 0x3cc);
  }
  C(gh_enemy_wait_plan_for(elf, bytes, 0x202, 1, 0, 0, &plan));
  C(gh_enemy_wait_pick(&plan, 4, 0) == 0x3e4);
  C(gh_enemy_wait_pick(&plan, 5, 0) == 0x3ec);
  C(gh_enemy_wait_plan_for(elf, bytes, 0x244, 1, 0, 0, &plan));
  C(gh_enemy_wait_pick(&plan, 0, 0) == 0x36b8 && plan.seq_delta == 8);
  const uint32_t alternate[] = {0x100, 0x200, 0x300};
  memcpy(directory + 0x36b8, alternate, sizeof(alternate));
  C(gh_enemy_wait_bound(&plan, directory, sizeof(directory), 0x100, 0x300) == 0x36b8);
  C(!gh_enemy_wait_bound(&plan, directory, sizeof(directory), 0x100, 0x200));
  C(!gh_enemy_wait_bound(&plan, directory, sizeof(directory) - 1, 0x100, 0x300));
  C(gh_enemy_wait_plan_for(elf, bytes, 0x256, 1, 0, 0, &plan));
  C(gh_enemy_wait_pick(&plan, 0, 0) == 0x2afc);
  C(gh_enemy_wait_pick(&plan, 1, 0) == 0x2b04);
  C(gh_enemy_wait_pick(&plan, 2, 0) == 0x2be4);
  C(gh_enemy_wait_plan_for(elf, bytes, 0x265, 1, 0, 0, &plan));
  C(gh_enemy_wait_pick(&plan, 0, 0) == 0x3768);
  C(gh_enemy_wait_pick(&plan, 1, 0) == 0x372c);
  C(gh_enemy_wait_plan_for(elf, bytes, 0x265, 1, 0, 0x20000000, &plan));
  C(gh_enemy_wait_pick(&plan, 0, 0) == 0x3770);
}

static void check_rear_choice(uint8_t *elf, size_t bytes)
{
  gh_enemy_actor *actor = calloc(1, sizeof *actor);
  gh_game_init_state *init = calloc(1, sizeof *init);
  C(actor && init);
  uint8_t raw[0x1980] = {0}, save[0x20] = {0};
  actor->entry.object.view = (gh_title_player_view){.bytes = raw, .size = sizeof raw};
  actor->entry.b.save = (gh_core_save_view){save, sizeof save};
  actor->b.entry.init = actor->entry.b.init = init;
  gh_enemy202_move move = {.enemy = actor, .elf = elf, .elf_bytes = bytes};
  move.runtime.entry = &actor->entry;
  const uint32_t enabled = 0x200000u;
  int chosen;
  gh_game_mt seed = {0};
  gh_game_mt_seed_0030f2b0(&seed, 9);
  /* Both sides of each strict comparison. 21F additionally consults +16D4.
   * 20E's close counter owns the shared 586A31 timer. */
  static const struct {
    unsigned dep, flags, action;
    float distance, angle;
  } cases[] = {{0x209, 0, 0x44, 6.249f, -3},
               {0x209, 0, 0, 6.25f, 3},
               {0x279, 0, 0, 1, 2.3561945f},
               {0x21f, 0x100000, 0, 1, 3},
               {0x21f, 0, 0x44, 1, 3},
               {0x265, 0x20000000, 0x9e, 12.249f, 1},
               {0x265, 0x20000000, 0, 12.25f, 1},
               {0x265, 0, 0, 25, 1},
               {0x264, 0x08000000, 8, 49.001f, 0},
               {0x264, 0x08000000, 0, 49, 0},
               {0x20e, 0x08000000, 0x27, 4, 0},
               {0x20e, 0x08000000, 0, 4.001f, 0},
               {0x20c, 0x08000000, 0x45, 4, 0},
               {0x20c, 0x08000100, 0, 4, 0},
               {0x21c, 0x08000000, 0, 4, 0},
               {0x208, 0x08000000, 0, 1, 3},
               {0x27f, 0x08000000, 0, 1, 3},
               {0x26a, 0x08000000, 0, 1, 3}};
  for (size_t i = 0; i < sizeof cases / sizeof *cases; ++i) {
    init->random = seed;
    init->enemies[0x541] = 17;
    memset(raw, 0, sizeof raw);
    word_at(raw + 0x2f4, 0x02170300);
    word_at(raw + 0x564, cases[i].dep);
    word_at(raw + 0x16d0, enabled);
    word_at(raw + 0x16d4, cases[i].flags);
    word_at(raw + 0x760, cases[i].dep == 0x264 ? 0x40000000 : 0x3fa78d36);
    memcpy(raw + 0x618, &cases[i].distance, 4);
    C(!gh_enemy_rear_choice_002631e8(&move, cases[i].angle, &chosen));
    unsigned action = cases[i].action;
    C(chosen == !!action);
    C(read_word(raw + 0x2f4) == (action ? (action << 8) | (action == 8 ? 1u << 24 : 0) : 0x02170300));
    C(read_word(raw + 0x16d0) == (enabled | (action == 0x9e ? 0x800000u : 0)));
    C(read_word(raw + 0x16d4) == (cases[i].flags | (action == 8)));
    C(init->enemies[0x541] == (action == 0x27 ? 150 : 17));
    C(!memcmp(&init->random, &seed, sizeof seed));
  }

  /* A suspended 273C38 retains both rolls, including a successful first
   * draw. Re-enter without a collision scene and verify no third draw. */
  word_at(raw + 0x564, 0x252);
  raw[0x17b9] = 2;
  gh_game_mt expected = seed;
  uint32_t draw;
  C(!gh_game_mt_next_0030f348(&expected, &draw));
  for (unsigned i = 0; i < 64 && (draw & 3u) != 1; ++i) {
    seed = expected;
    C(!gh_game_mt_next_0030f348(&expected, &draw));
  }
  C((draw & 3u) == 1);
  C(!gh_game_mt_next_0030f348(&expected, &draw));
  init->random = seed;
  for (int retry = 0; retry < 2; ++retry) {
    C(gh_enemy_rear_choice_002631e8(&move, 0, &chosen) == GH_ACTOR_MOTION_UNSUPPORTED);
    C(!chosen && move.frontier == 0x131e10 && move.selector_rear_pending);
    C(!memcmp(&init->random, &expected, sizeof expected));
  }
  move.selector_rear_pending = raw[0x17b9] = 0;
  word_at(raw + 0x16d4, 0);
  word_at(raw + 0x564, 0x265);
  init->random = seed;
  expected = seed;
  C(!gh_game_mt_next_0030f348(&expected, &draw));
  C(!gh_enemy_rear_choice_002631e8(&move, 1, &chosen) && chosen && raw[0x2f5] == 0x44);
  C(!memcmp(&init->random, &expected, sizeof expected));

  /* Repoint one local ELF row to a different real leaf, then reject an
   * unknown target. Only the dispatch data changes, never the actor. */
  const uint8_t *rows = gh_elf_file_span(elf, bytes, 0x444140, 0x71 * 4);
  C(rows);
  uint8_t *entry = elf + (rows - elf);
  const uint32_t saved = read_word(entry);
  C(saved == 0x263214);
  word_at(raw + 0x564, 0x209);
  word_at(entry, 0x263450);
  C(!gh_enemy_rear_choice_002631e8(&move, 3, &chosen) && !chosen);
  word_at(entry, 0);
  C(gh_enemy_rear_choice_002631e8(&move, 3, &chosen) == GH_ACTOR_MOTION_UNSUPPORTED);
  C(!chosen && move.frontier == 0x26320c);
  word_at(entry, saved);
  C(!gh_enemy_rear_choice_002631e8(&move, 3, &chosen) && chosen && raw[0x2f5] == 0x44);
  rows = gh_elf_file_span(elf, bytes, 0x444e20, 0x76 * 4);
  C(rows);
  entry = elf + (rows - elf);
  const uint32_t close = read_word(entry);
  C(close == 0x2683b0);
  word_at(raw + 0x16d4, 0x08000000);
  word_at(entry, 0x2683ec);
  C(!gh_enemy_rear_choice_002631e8(&move, 0, &chosen) && !chosen);
  word_at(entry, 0);
  C(gh_enemy_rear_choice_002631e8(&move, 0, &chosen) == GH_ACTOR_MOTION_UNSUPPORTED);
  C(!chosen && move.frontier == 0x2683a8);
  word_at(entry, close);
  C(!gh_enemy_rear_choice_002631e8(&move, 0, &chosen) && chosen && raw[0x2f5] == 0x45);
  move.elf_bytes = 0;
  C(gh_enemy_rear_choice_002631e8(&move, 3, &chosen) == GH_ACTOR_MOTION_BOUNDS);
  C(!chosen && move.frontier == 0x263208 && !memcmp(&init->random, &expected, sizeof expected));
  free(init);
  free(actor);
}

static void check_pending_choice(uint8_t *elf, size_t n)
{
  static const struct {
    uint32_t dep;
    uint16_t player;
    float distance;
    uint8_t consumes, even, odd, variant, probe_even, probe_odd;
  } cases[] = {
      {0x204, 0, 0, 0, 0x6c, 0x6c, 0, 0, 0},     {0x27f, 0x501, 0, 0, 0, 0, 0, 0, 0},
      {0x227, 0x601, 0, 0, 0, 0, 0, 0, 0},       {0x276, 0, 0, 0, 0x6c, 0x6c, 0, 0, 0},
      {0x205, 0, 8, 1, 0x6c, 0xa, 1, 0, 0},      {0x205, 0, 9, 0, 0x6c, 0x6c, 0, 0, 0},
      {0x205, 0x501, 8, 0, 0, 0, 0, 0, 0},       {0x208, 0x601, 8, 1, 0x6c, 0x6c, 0, 1, 1},
      {0x208, 0, 8, 1, 0x6c, 0x6c, 0, 0, 1},     {0x208, 0x601, 9, 0, 0x6c, 0x6c, 0, 0, 0},
      {0x220, 0, 0, 0, 0x12, 0x12, 1, 0, 0},     {0x223, 0, 8, 1, 0, 0xa, 1, 0, 0},
      {0x223, 0, 9, 0, 0, 0, 0, 0, 0},           {0x256, 0x501, 0, 0, 0x4b, 0x4b, 0, 0, 0},
      {0x279, 0x601, 24, 1, 0x6c, 9, 2, 0, 0},   {0x279, 0, 25, 0, 0x6c, 0x6c, 0, 0, 0},
      {0x27e, 0x601, 0, 0, 0x4b, 0x4b, 0, 0, 0},
  };
  uint32_t pc = 0;
  gh_enemy_pending_choice selected;
  gh_game_mt stream = {0}, expected;
  unsigned seen = 0;
  for (unsigned seed = 1; seed < 32 && seen != 3; seed++) {
    gh_game_mt_seed_0030f2b0(&stream, seed);
    expected = stream;
    uint32_t bit;
    C(!gh_game_mt_next_0030f348(&expected, &bit));
    bit &= 1;
    if (seen & (1u << bit))
      continue;
    seen |= 1u << bit;
    for (size_t i = 0; i < sizeof cases / sizeof *cases; i++) {
      gh_game_mt mt = stream;
      C(!gh_enemy_pending_choice_002709a4(elf, n, cases[i].dep, cases[i].player, cases[i].distance, &mt,
                                          &selected, &pc));
      C(!pc && selected.action == (bit ? cases[i].odd : cases[i].even));
      C(selected.variant == ((bit || cases[i].dep == 0x220) ? cases[i].variant : 0));
      C(selected.try_evade == (bit ? cases[i].probe_odd : cases[i].probe_even));
      C(!memcmp(&mt, cases[i].consumes ? &expected : &stream, sizeof mt));
    }
  }
  C(seen == 3);
  const uint8_t *table = gh_elf_file_span(elf, n, 0x445e20, 0x7a * 4);
  C(table);
  uint8_t *entry = elf + (table - elf);
  const uint32_t first = read_word(entry);
  expected = stream;
  selected = (gh_enemy_pending_choice){0xff, 0xff, 0xff};
  word_at(entry, 0);
  C(gh_enemy_pending_choice_002709a4(elf, n, 0x205, 0, 0, &stream, &selected, &pc) ==
    GH_ACTOR_MOTION_UNSUPPORTED);
  C(pc == 0x2709d8 && selected.action == 0xff && !memcmp(&stream, &expected, sizeof stream));
  word_at(entry, read_word(table + 4 * 0x79));
  C(!gh_enemy_pending_choice_002709a4(elf, n, 0x205, 0x501, 0, &stream, &selected, &pc));
  C(!pc && selected.action == 0x4b && !memcmp(&stream, &expected, sizeof stream));
  word_at(entry, first);
  C(gh_enemy_pending_choice_002709a4(elf, 0, 0x205, 0, 0, &stream, &selected, &pc) ==
    GH_ACTOR_MOTION_BOUNDS);
  C(pc == 0x2709d4 && !memcmp(&stream, &expected, sizeof stream));
}

/* Check one copy of each original load pair. The MIPS words are an
 * independent test oracle, never part of the native dispatcher. */
typedef struct {
  uint32_t *timer;
  unsigned cue, calls;
} approach_audio;

static gh_actor_motion_status pause_approach_cue(void *context, unsigned cue)
{
  approach_audio *audio = context;
  C(*audio->timer >= 120 && *audio->timer < 180 && cue == audio->cue);
  return ++audio->calls == 1 ? GH_ACTOR_MOTION_BUSY : GH_ACTOR_MOTION_OK;
}

static void check_approach_clock(void)
{
  static const struct {
    unsigned dep, initial, cue, left;
  } cases[] = {{0x20f, 0, 6, 1},  {0x226, 1, 10, 0}, {0x211, 2, 0, 0}, {0x210, 3, 0, 1},
               {0x270, 1, 10, 0}, {0x274, 0, 6, 1},  {0x220, 1, 0, 0}, {0x222, 0, 10, 0},
               {0x20e, 3, 0, 3},  {0x212, 1, 0, 1},  {0x223, 3, 0, 3}, {0x275, 0, 0, 0}};
  for (unsigned i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
    gh_game_mt stream;
    gh_game_mt_seed_0030f2b0(&stream, 123 + i);
    gh_game_mt expected = stream;
    uint8_t stage = gh_enemy_approach_first_tick(cases[i].dep);
    uint32_t timer = cases[i].initial, after = cases[i].left;
    approach_audio audio = {&timer, cases[i].cue, 0};
    if (audio.cue) {
      uint32_t draw;
      C(!gh_game_mt_next_0030f348(&expected, &draw));
      C(gh_enemy_approach_voices_00213d34(&stream, (uint8_t *)&timer, &stage, pause_approach_cue, &audio) ==
        GH_ACTOR_MOTION_BUSY);
      C(stage == (audio.cue == 6 ? GH_APPROACH_PLAY6 : GH_APPROACH_PLAY10) && timer == 120 + draw % 60 &&
        !memcmp(&stream, &expected, sizeof(stream)));
      after = timer - cases[i].left;
    }
    C(!gh_enemy_approach_voices_00213d34(&stream, (uint8_t *)&timer, &stage, pause_approach_cue, &audio));
    C(timer == after && stage == GH_APPROACH_SELECT && audio.calls == (audio.cue ? 2u : 0u) &&
      !memcmp(&stream, &expected, sizeof(stream)));
  }
  gh_game_mt invalid = {.index = 626};
  uint8_t stage = GH_APPROACH_TICK6;
  uint32_t timer = 1;
  C(gh_enemy_approach_voices_00213d34(&invalid, (uint8_t *)&timer, &stage, pause_approach_cue, NULL) ==
        GH_ACTOR_MOTION_UNSUPPORTED &&
    !timer && stage == GH_APPROACH_TICK10);
  const uint32_t cut = 0x3eb2b8c2;
  float limit;
  memcpy(&limit, &cut, sizeof(limit));
  C(gh_enemy_approach_limit(0x264, limit, 49) == 1 &&
    gh_enemy_approach_limit(0x264, nextafterf(limit, 0), 49) == 9 &&
    gh_enemy_approach_limit(0x265, 0, 49) == 1 && gh_enemy_approach_limit(0x266, 0, 49) == 49);
}

static void check_approach_switch(uint8_t *elf, size_t size)
{
  check_approach_clock();
  const uint8_t *table = gh_elf_file_span(elf, size, 0x435500, 125 * 4);
  C(table);
  unsigned seen[125], count = 0, pure = 0;
  gh_enemy_approach_plan plan;
  for (unsigned i = 0; i < 125; ++i) {
    const unsigned pc = read_word(table + 4 * i);
    unsigned j = 0;
    while (j < count && seen[j] != pc)
      ++j;
    if (j < count)
      continue;
    seen[count++] = pc;
    C(!gh_enemy_approach_00213768(elf, size, i + 0x202, 0, &plan));
    const unsigned voice = pc == 0x2139e0 ? 10 : pc == 0x213928 || pc == 0x213974 ? 6 : 0;
    C(plan.cue == voice && plan.choose_sequence == (pc == 0x2138a0));
    if (voice) {
      C(plan.row == (pc == 0x213928 ? 0xd10u : pc == 0x213974 ? 0xd38u : 0x1bd0u));
    } else if (plan.choose_sequence) {
      C(plan.row == 0x3734);
    } else if (pc == 0x2137c4) {
      C(plan.row == 0x25ec && !gh_enemy_approach_00213768(elf, size, i + 0x202, 0x04000000, &plan) &&
        plan.row == 0x25f4);
    } else {
      const uint8_t *leaf = gh_elf_file_span(elf, size, pc, 16);
      C(leaf && read_word(leaf + 4) == 0x8c430000u + plan.row &&
        read_word(leaf + (pc == 0x213a44 ? 8 : 12)) == 0x8c440004u + plan.row);
      ++pure;
    }
  }
  C(count == 24 && pure == 19);
  C(!gh_enemy_approach_00213768(elf, size, 0x201, 0, &plan) && plan.row == 0xc0 && !plan.cue);
  C(gh_enemy_approach_00213768(elf, (size_t)(table - elf) + 499, 0x202, 0, &plan) ==
    GH_ACTOR_MOTION_BOUNDS);
  uint8_t *cell = elf + (table - elf);
  const unsigned original = read_word(cell);
  word_at(cell, original + 4);
  C(gh_enemy_approach_00213768(elf, size, 0x202, 0, &plan) == GH_ACTOR_MOTION_UNSUPPORTED &&
    plan.row == 0xc0);
  word_at(cell, original);
  C(gh_enemy_approach_timeout_00213c90(0x20a) && gh_enemy_approach_timeout_00213c90(0x245) &&
    gh_enemy_approach_timeout_00213c90(0x250) && gh_enemy_approach_timeout_00213c90(0x278) &&
    gh_enemy_approach_timeout_00213c90(0x279) && !gh_enemy_approach_timeout_00213c90(0x251) &&
    !gh_enemy_approach_timeout_00213c90(0x277) && !gh_enemy_approach_timeout_00213c90(0x27a));
}

static void check_destination_switch(uint8_t *elf, size_t size)
{
  check_approach_switch(elf, size);
  const uint8_t *table = gh_elf_file_span(elf, size, 0x4366e0, 125 * 4);
  const uint8_t *modes = gh_elf_file_span(elf, size, 0x436690, 9 * 4);
  C(table && modes);
  gh_enemy_walk_pair pair = {0};
  unsigned special = 0;
  for (unsigned i = 0; i < 125; i++) {
    const unsigned target = read_word(table + 4 * i);
    /* The sound and linked-object handlers must not be collapsed into
     * simple directory reads. Reject them before publishing a pair. */
    if (target == 0x2192e8 || target == 0x219248) {
      pair = (gh_enemy_walk_pair){0xfeed, 0xbeef};
      C(gh_enemy_walk_00218d04(elf, size, i + 0x202, 0, 8, &pair) == GH_ACTOR_MOTION_UNSUPPORTED);
      C(pair.motion == 0xfeed && pair.sequence == 0xbeef);
      special++;
      continue;
    }
    const uint8_t *leaf = gh_elf_file_span(elf, size, target, 40);
    C(leaf);
    /* Cross-check both loads, including delay slots and variant 1. */
    for (unsigned v = 0; v < 2; v++) {
      unsigned mot = 1, seq = 3;
      if (target == 0x218da4) {
        mot = v ? 3 : 7;
        seq = v ? 6 : 9;
      } else if (target == 0x21934c)
        seq = 2;
      else if ((read_word(leaf + 4) >> 26) != 35) {
        mot = 3;
        seq = 4;
      }
      const unsigned a = read_word(leaf + 4 * mot), b = read_word(leaf + 4 * seq);
      C((a >> 26) == 35 && (b >> 26) == 35);
      for (unsigned mode = 0; mode <= 8; mode += 2) {
        C(!gh_enemy_walk_00218d04(elf, size, i + 0x202, v, mode, &pair));
        C(pair.motion == (a & 0xffff) && pair.sequence == (b & 0xffff));
      }
    }
  }
  C(special == 4);
  /* Compare the loads once per distinct target in each of the other
   * directories. An alias needs no separate gameplay scenario. */
  for (unsigned mode = 1; mode <= 7; mode += 2) {
    const unsigned base = mode == 7 ? 0x436ae0 : 0x4368e0;
    const uint8_t *entries = gh_elf_file_span(elf, size, base, 125 * 4);
    C(entries);
    unsigned seen[125], count = 0;
    for (unsigned i = 0; i < 125; ++i) {
      const unsigned pc = read_word(entries + 4 * i);
      unsigned slot = 0;
      while (slot < count && seen[slot] != pc)
        ++slot;
      if (slot < count)
        continue;
      seen[count++] = pc;
      pair = (gh_enemy_walk_pair){0xfeed, 0xbeef};
      if (pc == 0x2190f0 || pc == 0x219248 || pc == 0x2192e8) {
        C(gh_enemy_destination_pair(elf, size, i + 0x202, mode, &pair) == GH_ACTOR_MOTION_UNSUPPORTED);
        C(pair.motion == 0xfeed && pair.sequence == 0xbeef);
        continue;
      }
      const uint8_t *leaf = gh_elf_file_span(elf, size, pc, 16);
      C(leaf && !gh_enemy_destination_pair(elf, size, i + 0x202, mode, &pair));
      const unsigned mot = read_word(leaf + 4), seq = read_word(leaf + (pc == 0x21934c ? 8 : 12));
      C((mot >> 16) == 0x8c43 && (seq >> 16) == 0x8c44);
      C(pair.motion == (mot & 0xffffu) && pair.sequence == (seq & 0xffffu));
    }
    C(count == (mode == 7 ? 23u : 20u));
    C(gh_enemy_destination_pair(elf, (size_t)(entries - elf) + 499, 0x202, mode, &pair) ==
      GH_ACTOR_MOTION_BOUNDS);
    uint8_t *cell = elf + (entries - elf);
    const unsigned original = read_word(cell);
    word_at(cell, original + 4);
    C(gh_enemy_destination_pair(elf, size, 0x202, mode, &pair) == GH_ACTOR_MOTION_UNSUPPORTED);
    word_at(cell, original);
  }
  C(!gh_enemy_walk_00218d04(elf, size, 0x200, 0, 8, &pair) && pair.motion == 0xc0 && pair.sequence == 0xc4);
  C(gh_enemy_walk_00218d04(elf, size, 0x202, 0, 7, &pair) == GH_ACTOR_MOTION_UNSUPPORTED);
  C(gh_enemy_walk_00218d04(elf, (size_t)(table - elf) + 125 * 4 - 1, 0x202, 0, 8, &pair) ==
    GH_ACTOR_MOTION_BOUNDS);
  uint8_t *p = elf + (table - elf), *m = elf + (modes - elf) + 8 * 4;
  const unsigned old = read_word(p), dispatch = read_word(m);
  word_at(p, read_word(table + (0x227 - 0x202) * 4));
  C(!gh_enemy_walk_00218d04(elf, size, 0x202, 0, 8, &pair) && pair.motion == 0xc0 && pair.sequence == 0xc8);
  word_at(p, 0);
  C(gh_enemy_walk_00218d04(elf, size, 0x202, 0, 8, &pair) == GH_ACTOR_MOTION_UNSUPPORTED);
  word_at(p, old);
  word_at(m, 0);
  C(gh_enemy_walk_00218d04(elf, size, 0x202, 0, 8, &pair) == GH_ACTOR_MOTION_UNSUPPORTED);
  C(pair.motion == 0xc0 && pair.sequence == 0xc8);
  word_at(m, dispatch);
}

static void check_turn_switches(uint8_t *elf, size_t size)
{
  const uint8_t *pos = gh_elf_file_span(elf, size, 0x435940, 127 * 4);
  const uint8_t *neg = gh_elf_file_span(elf, size, 0x435b40, 127 * 4);
  C(pos && neg);
  gh_enemy_turn_rows rows;
  /* Independently read the resource offsets in the signed fixed leaves.
   * The two dynamic leaves have separate loads for each outcome. */
  for (unsigned i = 0; i < 127; ++i) {
    const unsigned a = read_word(pos + 4 * i), b = read_word(neg + 4 * i);
    for (unsigned v = 0; v <= 1; ++v) {
      C(!gh_enemy_turn_rows_00214298(elf, size, 0x200 + i, v, v << 29, &rows));
      const unsigned at = i == 0x0f ? (v ? 12 : 24) : i == 0x65 ? (v ? 20 : 36) : 4;
      const uint8_t *front = gh_elf_file_span(elf, size, a + at, 4);
      const uint8_t *back = gh_elf_file_span(elf, size, b + at, 4);
      C(front && back);
      C(read_word(front) == (0x8c430000u | rows.positive));
      C(read_word(back) == (0x8c430000u | rows.negative));
    }
  }
  C(!gh_enemy_turn_rows_00214298(elf, size, 0x20f, 1, 0, &rows) && rows.negative == 0xd40);
  C(!gh_enemy_turn_rows_00214298(elf, size, 0x265, 0, 1u << 29, &rows) && rows.positive == 0x38d8);
  C(!gh_enemy_turn_rows_00214298(elf, size, 0x27f, 1, 0, &rows) && rows.positive == 0xe4);
  C(!gh_enemy_turn_rows_00214298(elf, size, 0x1ff, 0, 0, &rows) && rows.negative == 0xdc);
  C(gh_enemy_turn_rows_00214298(elf, (size_t)(neg - elf) + 127 * 4 - 1, 0x200, 0, 0, &rows) ==
    GH_ACTOR_MOTION_BOUNDS);
  /* Retarget a pair in the private ELF buffer. No room or stamp may
   * override it. Mismatched and unknown targets must leave output intact. */
  uint8_t *p = elf + (pos - elf), *n = elf + (neg - elf);
  const unsigned old_pos = read_word(p), old_neg = read_word(n);
  word_at(p, read_word(p + 9 * 4));
  C(gh_enemy_turn_rows_00214298(elf, size, 0x200, 0, 0, &rows) == GH_ACTOR_MOTION_UNSUPPORTED);
  C(rows.negative == 0xdc && rows.positive == 0xe4);
  word_at(n, read_word(n + 9 * 4));
  C(!gh_enemy_turn_rows_00214298(elf, size, 0x200, 0, 0, &rows));
  C(rows.positive == 0x344c && rows.negative == 0x3454);
  word_at(p, 0);
  word_at(n, 0);
  C(gh_enemy_turn_rows_00214298(elf, size, 0x200, 0, 0, &rows) == GH_ACTOR_MOTION_UNSUPPORTED);
  C(rows.positive == 0x344c && rows.negative == 0x3454);
  word_at(p, old_pos);
  word_at(n, old_neg);
}

static void check_attack_tracking(uint8_t *elf, size_t size)
{
  const uint8_t *table = gh_elf_file_span(elf, size, 0x437520, 5 * 4);
  static const unsigned scaled[] = {24, 25, 28, 28, 32};
  static const int modes[] = {FE_TONEAREST, FE_TOWARDZERO, FE_UPWARD, FE_DOWNWARD};
  fenv_t saved;
  C(table && !fegetenv(&saved));
  for (unsigned mode = 0; mode < 4; ++mode) {
    C(!fesetround(modes[mode]));
    for (unsigned heat = 1; heat <= 5; ++heat) {
      for (unsigned dependency = 0x241; dependency <= 0x245; ++dependency) {
        uint32_t frames = UINT32_MAX;
        C(!gh_enemy_attack_tracking_0021f5a0(elf, size, dependency, heat, 32, &frames));
        C(frames == ((dependency == 0x241 || dependency == 0x245) ? scaled[heat - 1] : 32));
        C(fegetround() == modes[mode]);
      }
    }
  }
  C(!fesetenv(&saved));
  uint32_t frames = UINT32_MAX;
  C(gh_enemy_attack_tracking_0021f5a0(NULL, 0, 0x242, 1, 80, &frames));
  C(gh_enemy_attack_tracking_0021f5a0(elf, size, 0x203, 0, 15, &frames));
  C(gh_enemy_attack_tracking_0021f5a0(elf, size, 0x203, 6, 15, &frames));
  C(gh_enemy_attack_tracking_0021f5a0(elf, size, 0x203, 1, UINT32_MAX, &frames));
  /* Swap only the dispatch word in the test's private ELF buffer. */
  uint8_t *first = elf + (table - elf);
  const uint32_t target = read_word(first);
  word_at(first, 0);
  C(gh_enemy_attack_tracking_0021f5a0(elf, size, 0x203, 1, 32, &frames) && frames == UINT32_MAX);
  word_at(first, read_word(table + 16));
  C(!gh_enemy_attack_tracking_0021f5a0(elf, size, 0x203, 1, 32, &frames) && frames == 32);
  word_at(first, target);
}

static void check_counter_duration(const uint8_t *elf,size_t size)
{
 const uint8_t *ground=gh_elf_file_span(elf,size,0x430fb0,123*4);
 const uint8_t *table=gh_elf_file_span(elf,size,0x447130,123*4);
 C(table&&ground);
 C(gh_enemy_ground_counter_mask_0020b60c(elf,size,0x203)==7&&
   gh_enemy_ground_counter_mask_0020b60c(elf,size,0x27f)==7&&gh_enemy_ground_counter_mask_0020b60c(elf,size,UINT32_MAX)==7);
 const uint32_t branches[]={0x27428c,0x274310,0x27438c,0x274384};
 for(unsigned i=0;i<123;i++){
  const unsigned mask=gh_enemy_ground_counter_mask_0020b60c(elf,size,0x204+i);
  C((mask==1||mask==7)&&read_word(ground+4*i)==(mask==1?0x20b644:0x20b630));
  const unsigned arm=gh_enemy_counter_profile_00274238(elf,size,0x204+i);
  C(arm<4&&read_word(table+4*i)==branches[arm]);
 }
 C(gh_enemy_counter_profile_00274238(elf, size, 0x203) == GH_COUNTER_TIMER_ORDINARY &&
   gh_enemy_counter_profile_00274238(elf, size, 0x27f) == GH_COUNTER_TIMER_ORDINARY &&
   gh_enemy_counter_profile_00274238(elf, size, UINT32_MAX) == GH_COUNTER_TIMER_ORDINARY);
 C(!gh_enemy_ground_counter_mask_0020b60c(elf, 0, 0x204));
 C(gh_enemy_counter_profile_00274238(elf, 0, 0x27e) == GH_COUNTER_TIMER_INVALID);
 C(gh_enemy_ground_counter_mask_0020b60c(NULL, 0, 0x203) == 7);
 C(gh_enemy_counter_profile_00274238(NULL, 0, 0x27f) == GH_COUNTER_TIMER_ORDINARY);
 const uint32_t dependencies[]={0x200,0x220,0x227,0x278};
 uint8_t actor[0x1740],expected_actor[0x1740];gh_game_init_state *init=calloc(1,sizeof(*init));C(init);
 gh_enemy_entry entry={0};entry.b.init=init;entry.object.view.bytes=actor;entry.object.view.size=sizeof(actor);
 entry.b.boot_elf = elf;
 entry.b.boot_elf_bytes = size;
 {
   memset(actor, 0, sizeof(actor));
   word_at(actor + 0x564, 0x20a);
   memcpy(expected_actor, actor, sizeof(actor));
   gh_game_mt_seed_0030f2b0(&init->random, 123);
   const gh_game_mt prior = init->random;
   entry.b.boot_elf_bytes = 0;
   uint32_t pc = 0;
   C(gh_enemy_counter_duration_00274238(&entry, 1, &pc) && pc == 0x274238 &&
     !memcmp(&prior, &init->random, sizeof(prior)) && !memcmp(expected_actor, actor, sizeof(actor)));
   entry.b.boot_elf_bytes = size;
 }
 const float base[4][5]={{40,30,20,20,15},{10,8,6,6,5},{15,13,12,12,10},{0}};
 for(unsigned arm=0;arm<4;++arm)for(unsigned rank=1;rank<=5;++rank)for(unsigned held=0;held<2;++held){
  memset(actor,0xa5,sizeof(actor));word_at(actor+0x564,dependencies[arm]);word_at(actor+0x16d0,held?0x2000:0);memcpy(expected_actor,actor,sizeof(actor));
  gh_game_mt_seed_0030f2b0(&init->random,0x12345678);gh_game_mt expected=init->random;
  if(!held){
   fenv_t env;C(!feholdexcept(&env)&&!fesetround(FE_TOWARDZERO));volatile float timer=base[arm][rank-1];
   if(rank<5&&arm!=GH_COUNTER_TIMER_ZERO){uint32_t draw;C(!gh_game_mt_next_0030f348(&expected,&draw));
    const uint32_t unit_bits=gh_frame_unit_bits_0030f518_word(draw);float unit;memcpy(&unit,&unit_bits,4);
    volatile float delta=unit*4.0f;timer=timer+delta;
   }
   float value=timer;C(!fesetenv(&env));memcpy(expected_actor+0x173c,&value,4);
  }
  uint32_t pc=0;C(!gh_enemy_counter_duration_00274238(&entry,rank,&pc)&&!pc&&
    !memcmp(actor,expected_actor,sizeof(actor))&&!memcmp(&init->random,&expected,sizeof(expected)));
 }
 for(unsigned bad=0;bad<4;++bad){
  memcpy(expected_actor,actor,sizeof(actor));gh_game_mt expected=init->random;uint32_t pc=0;
  if(bad==3)entry.object.view.size=0x173f;
  C(gh_enemy_counter_duration_00274238(bad==2?NULL:&entry,bad==0?0:bad==1?6:1,&pc)&&pc==0x274238&&
   !memcmp(actor,expected_actor,sizeof(actor))&&!memcmp(&init->random,&expected,sizeof(expected)));
 }
 free(init);puts("PASS original274238 all 123 ELF branches and four timer profiles ranks1..5, held2000 no-op, exact full actor/MT and invalid parameter refusal");
}

/* D140 oracle stops at D31C: no refund, mode change or final reset draw. */
static void check_counter_pressure(const uint8_t *elf, size_t bytes)
{
  const uint8_t *effects = gh_elf_file_span(elf, bytes, 0x432140, 85 * 4);
  const uint8_t *ranks = gh_elf_file_span(elf, bytes, 0x4322a0, 5 * 4);
  C(effects && ranks && read_word(effects + 6 * 4) == 0x20d1dc && read_word(effects + 4 * 4) == 0x20d380);
  const uint32_t targets[] = {0x20d25c, 0x20d270, 0x20d284, 0x20d284, 0x20d298};
  for (unsigned i = 0; i < 5; i++)
    C(read_word(ranks + 4 * i) == targets[i]);
  /* count101/254 saturate after increment;255 wraps before saturation.
  * -2/-1 are immediately below/at the threshold, using the first real draw. */
  static const struct {
    unsigned rank, effect, selector, count, lower, seed, gate;
    int rear, boundary;
  } cases[] = {
      {1, 7, 1, 100, 0, 1, 0, 0, 0},    {2, 7, 1, 100, 0, 2, 0, 0, 0},  {3, 7, 1, 100, 0, 3, 0, 0, 0},
      {4, 7, 1, 100, 0, 7, 0, 0, 0},    {5, 7, 1, 100, 0, 11, 0, 0, 0}, {0, 7, 1, 100, 0, 3, 0, 0, 0},
      {6, 7, 1, 100, 0, 3, 0, 0, 0},    {5, 7, 1, 100, 1, 3, 0, 1, 0},  {3, 7, 1, 0, 0, 3, 0, 0, -2},
      {3, 7, 1, 0, 0, 3, 0, 0, -1},     {3, 7, 1, 99, 0, 3, 0, 0, 0},   {3, 7, 1, 100, 0, 3, 0, 0, 0},
      {3, 7, 1, 254, 0, 3, 0, 0, 0},    {3, 7, 1, 255, 0, 3, 0, 0, 0},  {1, 7, 0, 100, 0, 3, 0, 0, 0},
      {1, 7, 2, 100, 0, 3, 0, 0, 0},    {1, 5, 1, 100, 0, 3, 0, 0, 0},  {1, 0, 1, 100, 0, 3, 0, 0, 0},
      {1, 0x56, 1, 100, 0, 3, 0, 0, 0}, {1, 7, 1, 100, 0, 3, 1, 0, 0},  {1, 7, 1, 100, 0, 3, 2, 0, 0},
      {1, 7, 1, 100, 0, 3, 3, 0, 0},    {1, 7, 1, 100, 0, 3, 4, 0, 0},  {1, 7, 1, 100, 0, 3, 5, 0, 0},
      {1, 7, 1, 100, 0, 3, 6, 0, 0},    {1, 7, 1, 100, 0, 3, 7, 0, 0}};
  for (unsigned i = 0; i < sizeof(cases) / sizeof(*cases); i++) {
    uint8_t p[0x1980] = {0}, expected[sizeof(p)], player[0x600] = {0};
    word_at(p + 0x17ac, 80);
    word_at(p + 0x760, cases[i].rear ? 0x40400000 : 0);
    word_at(p + 0x2f4, 0x03011500);
    word_at(p + 0x548, 0x00280064);
    word_at(p + 0x17c4, 77);
    p[0x17c8] = 9;
    p[0x17bb] = (uint8_t)cases[i].selector;
    p[0x17bf] = (uint8_t)cases[i].count;
    p[0x17c1] = (uint8_t)cases[i].lower;
    unsigned heat = 0;
    switch (cases[i].gate) {
    case 1:
      word_at(player + 0x5fc, 1);
      break;
    case 2:
      word_at(p + 0x1740, 0x3f800000);
      break;
    case 3:
      p[0x3ac] = 8;
      break;
    case 4:
      heat = 1;
      break;
    case 5:
      word_at(p + 0x17cc, 0x3f800000);
      break;
    case 6:
      p[0x3ad] = 1;
      break;
    case 7:
      word_at(p + 0x17ac, 0);
      break;
    }
    gh_game_mt actual, wanted;
    gh_game_mt_seed_0030f2b0(&actual, cases[i].seed);
    wanted = actual;
    const unsigned rank = cases[i].rank, effect = cases[i].effect;
    const unsigned base = rank == 2 ? 4 : rank == 3 || rank == 4 ? 3 : rank == 5 ? 2 : 5;
    if (cases[i].boundary) {
      gh_game_mt preview = actual;
      uint32_t draw;
      C(!gh_game_mt_next_0030f348(&preview, &draw));
      p[0x17bf] = (uint8_t)(base + (draw & 3) + cases[i].boundary);
    }
    memcpy(expected, p, sizeof(p));
    unsigned threshold = 99, want_threshold = 0;
    int selected = 99, want_selected = 0;
    if (!cases[i].gate && effect && effect <= 85 && read_word(effects + 4 * (effect - 1)) == 0x20d1dc &&
        cases[i].selector == 1) {
      uint32_t draw;
      C(!gh_game_mt_next_0030f348(&wanted, &draw));
      want_threshold = base + (draw & 3) - (cases[i].lower ? 2 : 0);
      unsigned count = (uint8_t)(expected[0x17bf] + 1);
      expected[0x17bf] = (uint8_t)(count > 100 ? 100 : count);
      if (expected[0x17bf] >= want_threshold) {
        C(!gh_game_mt_next_0030f348(&wanted, &draw));
        want_selected = !cases[i].rear && !(draw & 3);
      }
    }
    C(!gh_enemy_pressure_0020d140(elf, bytes, p, player, heat, effect, rank, &actual, &threshold,
                                  &selected));
    C(threshold == want_threshold && selected == want_selected && !memcmp(p, expected, sizeof(p)) &&
      !memcmp(&actual, &wanted, sizeof(actual)));
  }
  /* Read tables only when the original execution reaches them. */
  uint8_t p[0x1980] = {0}, old[sizeof(p)], player[0x600] = {0};
  p[0x17bb] = 1;
  word_at(p + 0x17ac, 80);
  memcpy(old, p, sizeof(p));
  gh_game_mt actual;
  gh_game_mt_seed_0030f2b0(&actual, 3);
  const gh_game_mt before = actual;
  unsigned threshold = 99;
  int selected = 99;
  C(gh_enemy_pressure_0020d140(elf, 0, p, player, 0, 7, 1, &actual, &threshold, &selected) == 0x20d1ac &&
    !threshold && !selected && !memcmp(p, old, sizeof(p)) && !memcmp(&actual, &before, sizeof(actual)));
  threshold = selected = 99;
  C(!gh_enemy_pressure_0020d140(elf, 0, p, player, 0, 0, 1, &actual, &threshold, &selected) && !threshold &&
    !selected);
  uint8_t *corrupt = malloc(bytes);
  C(corrupt);
  memcpy(corrupt, elf, bytes);
  word_at(corrupt + (effects - elf) + 6 * 4, 0xdeadbeef);
  threshold = selected = 99;
  C(gh_enemy_pressure_0020d140(corrupt, bytes, p, player, 0, 7, 1, &actual, &threshold, &selected) ==
        0x20d1ac &&
    !threshold && !selected && !memcmp(&actual, &before, sizeof(actual)));
  memcpy(corrupt, elf, bytes);
  word_at(corrupt + (ranks - elf), 0xdeadbeef);
  threshold = selected = 99;
  C(gh_enemy_pressure_0020d140(corrupt, bytes, p, player, 0, 7, 1, &actual, &threshold, &selected) ==
        0x20d250 &&
    !threshold && !selected && !memcmp(p, old, sizeof(p)) && !memcmp(&actual, &before, sizeof(actual)));
  free(corrupt);
  puts(
      "PASS original D140 real effect/rank tables, byte counter wrap/saturation, threshold edges, rear second draw and full MT/actor parity");
}

/* Representative 253DE8 paths from the supplied ELF's two dispatch
 * tables; no room, placement, HP or live sound device is involved. */
static void check_fall_dispatch(const uint8_t *elf, size_t bytes)
{
  static const struct {
    uint32_t dependency, target[2];
    unsigned row[2], voice;
  } cases[] = {
      {0x214, {0x253f04, 0x254080}, {0x5e0, 0x5e8}, 0}, {0x205, {0x253fbc, 0x254138}, {0x1750, 0x1758}, 0},
      {0x20f, {0x253fac, 0x254128}, {0xefc, 0xf04}, 0}, {0x20a, {0x253f14, 0x254090}, {0xabc, 0xac4}, 0},
      {0x260, {0x253f7c, 0x2540f8}, {0xabc, 0xac4}, 0}, {0x250, {0x253f24, 0x2540a0}, {0xabc, 0xac4}, 1},
      {0x251, {0x253f24, 0x2540a0}, {0xabc, 0xac4}, 1}, {0x265, {0x253f9c, 0x254118}, {0x3818, 0x3818}, 0}};
  for (unsigned i = 0; i < sizeof(cases) / sizeof(*cases); ++i) {
    for (unsigned variant = 0; variant < 2; ++variant)
      for (unsigned mirror = 0; mirror < 2; ++mirror) {
        const unsigned side = variant ^ mirror;
        const uint32_t table = side ? 0x4404e0u : 0x440300u;
        const uint8_t *target = gh_elf_file_span(elf, bytes, table + 4 * (cases[i].dependency - 0x205u), 4);
        C(target && gh_elf_le32(target) == cases[i].target[side]);
        int voice = -1;
        C(gh_enemy_fall_row_00253de8(elf, bytes, cases[i].dependency, variant, mirror, &voice) ==
              cases[i].row[side] &&
          voice == (int)cases[i].voice);
      }
  }
  /* Unsigned index underflow and index117 both use the original default.
   * They must still obey the mirror XOR and explicitly clear the voice. */
  const uint32_t defaults[] = {0x200, 0x203, 0x27a};
  for (unsigned i = 0; i < sizeof(defaults) / sizeof(*defaults); ++i)
    for (unsigned mirror = 0; mirror < 2; ++mirror) {
      int voice = -1;
      C(gh_enemy_fall_row_00253de8(elf, bytes, defaults[i], 0, mirror, &voice) ==
            (mirror ? 0x5e8u : 0x5e0u) &&
        voice == 0);
    }
  int voice = -1;
  C(!gh_enemy_fall_row_00253de8(elf, bytes, 0x214, 2, 0, &voice));
  C(!gh_enemy_fall_row_00253de8(elf, bytes, 0x214, 0, 2, &voice));
  C(!gh_enemy_fall_row_00253de8(elf, 0, 0x20a, 0, 0, &voice));
  const uint8_t *whole = gh_elf_file_span(elf, bytes, 0x440300, 0x75u * 4);
  C(whole);
  C(!gh_enemy_fall_row_00253de8(elf, (size_t)(whole - elf) + 0x75u * 4 - 1, 0x20a, 0, 0, &voice));
  uint8_t *copy = malloc(bytes);
  C(copy);
  for (unsigned side = 0; side < 2; ++side) {
    memcpy(copy, elf, bytes);
    uint8_t *target =
        (uint8_t *)gh_elf_file_span(copy, bytes, (side ? 0x4404e0u : 0x440300u) + 4 * (0x20au - 0x205u), 4);
    C(target);
    word_at(target, 0xdeadbeecu);
    C(!gh_enemy_fall_row_00253de8(copy, bytes, 0x20a, side, 0, &voice));
  }
  free(copy);
}

int main(int argc,char**argv){C(argc==2||argc==3);check_default_deflect(argv[1],argc==3?argv[2]:NULL);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t n,m;uint8_t*room=load(d,"st1/r100.dat",&n),*em=load(d,"em/em02.dat",&m);gh_bundle bundle;C(!gh_bundle_open(room,n,&bundle));
 gh_heap*heap;C(!gh_heap_create(32*1024*1024,&heap));gh_room_pools pools={0};C(!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,heap));
 size_t core_n;uint8_t*core=load(d,"etc/core_usa.bin",&core_n);gh_bundle cb;gh_bundle_entry idd;C(!gh_bundle_open(core,core_n,&cb)&&!gh_id_find_language_data(&cb,&idd));gh_id_state*ids=calloc(1,sizeof(*ids));C(ids&&!gh_id_system_init_002acc70(ids,&idd));gh_id_runtime*runtime;C(!gh_id_runtime_create(ids,1,&runtime)&&!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST));
 gh_stage_slots global_slots={0},room_slots={0};gh_game_objects*global,*objects;C(!gh_game_objects_create(&global_slots,0,&global)&&!gh_game_objects_create(&room_slots,1,&objects));C(!gh_stage_slots_reset(&global_slots,heap)&&!gh_stage_slots_reset(&room_slots,heap));int added;C(!gh_game_objects_add_pinned_001fece0(objects,0x202,em,m,&added)&&added==1);C(!gh_game_objects_set_file_extent(objects,0x202,em,m));
 gh_game_init_state*init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);gh_game_mt_seed_0030f2b0(&init->random,7);C(!gh_game_enemy_reset_00290230(init));int foreign;uint32_t frontier;C(!gh_enemy_manager_insert_00290048(init,9,&foreign,-1,&frontier));
 gh_boot_work work={0};work.room=0x100;uint32_t disabledSE=0x20000000;memcpy((uint8_t*)&work+0x5e4,&disabledSE,4);uint8_t saved[GH_CORE_SAVE_BYTES]={0},scenario=0,serial=255;uint32_t fog=0;
 gh_enemy_entry_bindings b={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save={saved,sizeof(saved)},.scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE};
 gh_enemy_request request={.object_kind=0x202,.position_xyz={0x3f800000,0x40000000,0x40400000},.dependency_kind=0x20a,.appearance=3,.entry_number=3};gh_enemy_entry entry={0};int original=9;
 uint32_t inhibit=0x100000;memcpy((uint8_t*)&work+0x594,&inhibit,4);
 C(!gh_enemy_entry_002905d0(&entry,&b,&request,0,0,&original)&&!original&&!entry.object.allocation.pointer&&serial==255&&!pools.blocks[0].used_count);
 C(!gh_enemy_entry_abort_prefix(&entry));inhibit=0;memcpy((uint8_t*)&work+0x594,&inhibit,4);

 C(gh_enemy_entry_002905d0(&entry,&b,&request,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&entry.frontier==0x28ebf0&&!original&&entry.published&&entry.stage==8);
 C(serial==0&&entry.object.view.bytes[0x2fc]==255&&entry.object.view.bytes[0x640]==3&&entry.initialize.model.model.ready&&entry.initialize.model.model.part_count==31);
 C(entry.slot==0&&init->enemy_actors[0]==&entry.object&&init->enemy_top==init->enemies+180&&init->enemy_last==init->enemies&&init->enemy_next[9]==0&&init->enemy_prev[0]==9);
 const gh_room_vector*vector;C(!gh_room_registry_view(&pools,0x754c58,&vector)&&vector->count==1);
 gh_game_cockpit*c;C(!gh_game_cockpit_create(runtime,ids,&init->random,&c));C(!gh_core_save_system_init(b.save)&&!gh_game_cockpit_initialize_00140c88(c,b.save));gh_id_base*ui;C(!gh_game_cockpit_base(c,0xe00,&ui));
 uint32_t counter=UINT32_MAX;memcpy(init->enemies+0x55c,&counter,4);gh_enemy_entry_tail tail={0};C(gh_enemy_entry_continue_002022d0(&tail,&entry,NULL)==GH_ACTOR_MODEL_UNSUPPORTED&&tail.frontier==0x2abbe8);
 C(gh_enemy_entry_continue_002022d0(&tail,&entry,c)==GH_ACTOR_MODEL_UNSUPPORTED&&tail.frontier==0x202b88&&tail.stage==3&&tail.original_counter==UINT32_MAX&&ui->playing&&tail.base.cockpit_base==ui);
 memcpy(&counter,init->enemies+0x55c,4);C(counter==0&&entry.object.view.bytes[0x140]==4);uint32_t flags27;memcpy(&flags27,entry.initialize.model.model.parts[27].bytes+0x154,4);C(!(flags27&0x1100000));
 uint32_t mt_index=init->random.index;C(gh_enemy_entry_continue_002022d0(&tail,&entry,c)==GH_ACTOR_MODEL_UNSUPPORTED&&tail.frontier==0x202b88&&init->random.index==mt_index);memcpy(&counter,init->enemies+0x55c,4);C(!counter);
 gh_enemy_hp hp={0};uint8_t*raw=entry.object.view.bytes;uint16_t hpword;
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};for(unsigned mode=0;mode<4;mode++){C(!fesetround(modes[mode]));
 for(unsigned level=1;level<=8;level++)for(unsigned difficulty=0;difficulty<3;difficulty++){
  static const unsigned expected[]={148,192,236,296,340,399,444,488};raw[0x186b]=(uint8_t)level;saved[0x1f]=(uint8_t)difficulty;hp=(gh_enemy_hp){0};unsigned expect=expected[level-1];
  if(difficulty==0){C(gh_enemy_hp_initialize_00202b88(&hp,&tail,GH_EM_NUMERIC_EXACT)==GH_ACTOR_MODEL_UNSUPPORTED&&hp.frontier==0x20367c&&!hp.stage);float factor;uint32_t factorbits=0x3f4ccccd;memcpy(&factor,&factorbits,4);expect=(unsigned)((double)expect*(double)factor);}else if(difficulty==2)expect+=20;
  C(gh_enemy_hp_initialize_00202b88(&hp,&tail,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE)==GH_ACTOR_MODEL_UNSUPPORTED&&hp.frontier==0x2036b0&&hp.hp==expect);memcpy(&hpword,raw+0x548,2);C(hpword==expect);memcpy(&hpword,raw+0x54a,2);C(hpword==expect);
 }
 C(fegetround()==modes[mode]);}C(!fesetround(FE_TONEAREST));
 raw[0x186b]=1;saved[0x1f]=0;uint32_t newgame=0x4000000;memcpy(saved+0x14,&newgame,4);hp=(gh_enemy_hp){0};C(gh_enemy_hp_initialize_00202b88(&hp,&tail,GH_EM_NUMERIC_EXACT)==GH_ACTOR_MODEL_UNSUPPORTED&&hp.hp==148);newgame=0;memcpy(saved+0x14,&newgame,4);
 size_t en = (size_t)gh_disc_boot_elf_size(d);
 C(en);
 uint8_t *elf = malloc(en);
 C(elf && !gh_disc_read_boot_elf(d, 0, elf, en));
 check_fall_dispatch(elf, en);
 check_combo_opening(elf, en);
 check_combo_repetitions(elf, en);
 check_pressure_and_wave_tables(elf, en);
 check_dodge(elf, en);
 check_destination_switch(elf, en);
 check_turn_switches(elf, en);
 check_attack_tracking(elf, en);
 check_death_choice(elf,en);
 check_stun_choice(elf,en);
 check_wait_choice(elf,en);
 check_rear_choice(elf,en);
 check_pending_choice(elf,en);
 check_idle_plan(elf, (size_t)en);
 check_stride_plan(elf, (size_t)en);
 check_evade_plan(elf, (size_t)en);
 check_counter_duration(elf, en);
 gh_motion_ik_globals ik = {0};
 C(!gh_motion_ik_globals_from_elf(&ik, elf, en));
 check_front_reaction_rows(elf, (size_t)en);
 C(gh_enemy_pickup_target(elf, (size_t)en, 0x202) == 0x2725e0);
 C(gh_enemy_pickup_target(elf, (size_t)en, 0x227) == 0x2725e0);
 C(gh_enemy_pickup_target(elf, (size_t)en, 0x20a) == 0x272670);
 C(gh_enemy_pickup_target(elf, (size_t)en, 0x1ff) == 0x272670);
 C(gh_enemy_pickup_target(elf, (size_t)en, 0x24c) == 0x272670);
 C(!gh_enemy_pickup_target(elf, 0, 0x202));
 const gh_enemy_guard_motion guard = gh_enemy_guard_row(elf, (size_t)en, 0x202, 0);
 C(guard.row == 0x7c4 && !guard.callback && gh_enemy_guard_row(elf, (size_t)en, 0x203, 0).row == guard.row);
 C(gh_enemy_guard_row(elf, (size_t)en, 0x202, 1).row == 0x3a4);
 C(gh_enemy_guard_row(elf, (size_t)en, 0x200, 0).row == 0x39c);
 C(gh_enemy_guard_row(elf, (size_t)en, 0x224, 0).row == 0x17d8 &&
   gh_enemy_guard_row(elf, (size_t)en, 0x224, 1).row == 0x17e8);
 C(gh_enemy_guard_row(elf, (size_t)en, 0x250, 0).callback == 0x2cba48 &&
   !gh_enemy_guard_row(elf, (size_t)en, 0x250, 1).callback);
 C(gh_enemy_guard_row(elf, (size_t)en, 0x218, 0).callback == 0x26b1e8);
 C(!gh_enemy_guard_row(elf, 0, 0x202, 0).row && !gh_enemy_guard_row(elf, 0, 0x205, 1).row);
 check_counter_pressure(elf,(size_t)en);
 west_triangle_entry(elf,(size_t)en);
  west_opening_counter_entry(elf,(size_t)en,em,m);
  west_stamp8_square_front(elf,(size_t)en,em,m,&bundle);
  placed_md2_slide(elf,(size_t)en,em,m,&bundle,0);
  placed_md2_slide(elf,(size_t)en,em,m,&bundle,1);
  registered_destination_rows(elf,(size_t)en,em,m,&bundle);
  registered_exchanged_pickup_rows(elf,(size_t)en,em,m,&bundle,d);
  registered_em00_choice(elf,(size_t)en,em,m,&bundle);
 size_t em00_bytes;uint8_t *em00=load(d,"em/em00.dat",&em00_bytes);
 west_recoil_entry(elf,(size_t)en,em00,em00_bytes);free(em00);
 west_devil_reward(elf,(size_t)en);
 gh_enemy_motion motion={0};gh_actor_motion_status motionstatus=gh_enemy_motion_initialize_002036b0(&motion,&hp,&ik,NULL,NULL);printf("enemy motion status%d frontier%x stage%u beginstage%u\n",motionstatus,motion.frontier,motion.stage,motion.motion.stage);
 C(motionstatus==GH_ACTOR_MOTION_UNSUPPORTED&&motion.frontier==0x157c18&&motion.stage==2&&motion.motion.complete&&motion.motion.sequence_valid&&motion.motion_offset==3803136&&motion.sequence_offset==3816512&&raw[0x2f5]==0x67);
 C(gh_enemy_motion_initialize_002036b0(&motion,&hp,&ik,NULL,NULL)==GH_ACTOR_MOTION_UNSUPPORTED&&motion.frontier==0x157c18);
 int ended=9;gh_actor_motion_status sampled=gh_enemy_motion_initial_step_00204abc(&motion,1.0f,GH_STATIC_BINARY32_REFERENCE,&ended);printf("enemy sampled%d frontier%x stage%u\n",sampled,motion.frontier,motion.stage); C(sampled==GH_ACTOR_MOTION_UNSUPPORTED&&motion.frontier==0x152a20&&motion.stage==4);
 uint32_t parts=pools.blocks[0].used_count;C(gh_enemy_entry_002905d0(&entry,&b,&request,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&entry.frontier==0x28ebf0&&serial==0&&pools.blocks[0].used_count==parts);
 gh_enemy_request changed=request;changed.entry_number++;
 C(gh_enemy_entry_002905d0(&entry,&b,&changed,0,0,&original)==GH_ACTOR_MODEL_BUSY&&serial==0);
 init->enemy_actors[0]=&foreign;C(gh_enemy_entry_abort_prefix(&entry)==GH_ACTOR_MODEL_BUSY&&entry.initialize.model.model.ready&&pools.blocks[0].used_count==parts);init->enemy_actors[0]=&entry.object;
 C(!gh_enemy_entry_abort_prefix(&entry)&&!pools.blocks[0].used_count&&!pools.blocks[1].used_count&&vector->count==0&&init->enemy_actors[9]==&foreign&&init->enemy_top==init->enemies+180&&init->enemy_last==init->enemy_top&&init->enemy_next[9]==255);
 free(elf);C(!gh_game_cockpit_destroy(c));gh_id_runtime_destroy(runtime);free(ids);free(core);
 gh_game_objects_destroy(objects);gh_game_objects_destroy(global);free(init);
 C(!fesetround(FE_TONEAREST));C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(em);free(room);gh_disc_close(d);puts("PASS actualEntryEm202 realresource/serialwrap/registry/manager/model31/scopedforeign-preservingabort actualEMSappearance3/realMTB3+SEQ/IK+sample/hierarchy-complete31/SQRT-reference/frontier152A20");return 0;
}
