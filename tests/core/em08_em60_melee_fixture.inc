#include "game_actor_motion_em08_em60_melee.h"
static uint32_t em0860_word(const void *p)
{
  uint32_t x;
  memcpy(&x, p, 4);
  return x;
}
static void em0860_put(void *p, uint32_t x)
{
  memcpy(p, &x, 4);
}
static gh_actor_motion_status em08_em60_test_release_pause(void *c, const gh_title_player_view *a,
                                                           int32_t kind, uint32_t mode, uint32_t *pc)
{
  (void)c;
  (void)a;
  (void)kind;
  (void)mode;
  *pc = 0x306200;
  return GH_ACTOR_MOTION_UNSUPPORTED;
}
/* Reuse genuine native EMS actor. Pause the real old-SEQ release before
 * any pose or packet write; this exercises selection, pending C1 and retry. */
static void check_em08_em60_melee(gh_enemy_actor *a, const gh_title_player_view *player, const void *elf,
                                  size_t elf_size)
{
  gh_actor_motion *m = &a->motion.motion;
  uint8_t *p = a->entry.object.view.bytes;
  float old_player_f0[4];
  uint8_t old_player_target[12];
  memcpy(old_player_f0, player->alias_f0, 16);
  memcpy(old_player_target, player->bytes + 0x630, 12);
  const unsigned family = gh_em08_em60_melee_family(&m->b);
  C(family == 0x208 || family == 0x260);
  const gh_actor_motion saved = *m;
  const gh_game_mt random = a->entry.b.init->random;
  const size_t bytes = a->entry.object.view.size;
  uint8_t *raw = malloc(bytes);
  C(raw);
  memcpy(raw, p, bytes);
  const uint16_t heat0 =
      (uint16_t)(a->entry.b.save.bytes[0x1c] | (unsigned)a->entry.b.save.bytes[0x1d] << 8);
  unsigned choices = 0, near = 0;
  for (unsigned hot = 0; hot < 2; hot++)
    for (unsigned seed = 0; seed < (family == 0x260 ? 40u : 1u); seed++) {
      memcpy(p, raw, bytes);
      *m = saved;
      em0860_put(p + 0x2f4, 0x1500);
      p[0x17c3] = 0;
      em0860_put(p + 0x700, 0);
      const unsigned heat = hot ? 4000 : 0;
      a->entry.b.save.bytes[0x1c] = (uint8_t)heat;
      a->entry.b.save.bytes[0x1d] = (uint8_t)(heat >> 8);
      float close[4];
      memcpy(close, a->entry.object.view.alias_f0, 16);
      close[0] += .5f;
      memcpy(player->alias_f0, close, 16);
      memcpy(player->bytes + 0x630, close, 12);
      p[0x570] = 1;
      p[0x571] = 0;
      m->b.effect = em08_em60_test_release_pause;
      m->b.context = NULL;
      gh_game_mt_seed_0030f2b0(&a->entry.b.init->random, seed);
      gh_game_mt expect = a->entry.b.init->random;
      unsigned row = 0x15dc, delta = 4, power = 20, shape = 0, ticks = hot ? 15 : 11, kind0 = 0x37,
               kind1 = 0x37;
      uint32_t turn = 0;
      if (family == 0x260) {
        uint32_t draw;
        C(!gh_game_mt_next_0030f348(&expect, &draw));
        const unsigned which = draw % 5u;
        choices |= 1u << which;
        static const uint16_t rows[] = {0x3080, 0x30cc, 0x308c, 0x30a4, 0x30b0};
        static const uint8_t duration[] = {40, 15, 30, 30, 50};
        row = rows[which];
        ticks = hot ? duration[which] : (unsigned)((float)duration[which] * .75f);
        delta = hot ? 8 : 4;
        shape = (which == 1 || which == 3) ? 0x31 : 0x30;
        power = 70;
        kind0 = which == 0 || which == 4 ? 0x37 : 0x3e;
        kind1 = 0x3e;
        turn = 0x41f00000;
        if (hot) {
          C(!gh_game_mt_next_0030f348(&expect, &draw));
          if (!(draw & 3u)) {
            row = 0x30d8;
            shape = 0x1b;
            kind0 = kind1 = 0x45;
            turn = 0x41c80000;
            near++;
          }
        }
      }
      C(gh_em08_em60_melee_parameters(&m->b, em0860_word(m->b.resource + row),
                                      em0860_word(m->b.resource + row + delta), 0, 10, 0));
      C(!gh_em08_em60_melee_parameters(&m->b, em0860_word(m->b.resource + row),
                                       em0860_word(m->b.resource + row + delta), 0, 5, 0));
      C(!gh_em08_em60_melee_parameters(&m->b, em0860_word(m->b.resource + row),
                                       em0860_word(m->b.resource + row + delta), 0x3f800000, 10, 0));
      const uint64_t epoch = a->entry.resource.source.generation;
      a->entry.resource.source.generation++;
      C(!gh_em08_em60_melee_family(&m->b));
      a->entry.resource.source.generation = epoch;
      if (!seed) {
        const gh_actor_motion source = *m;
        uint8_t *prepared = malloc(bytes);
        C(prepared);
        memcpy(prepared, p, bytes);
        const gh_game_mt before = a->entry.b.init->random;
        m->original_call.candidate_offset++;
        gh_enemy202_move denied = {0};
        C(gh_enemy202_move_00208be0(&denied, a, player, elf, elf_size) == GH_ACTOR_MOTION_UNSUPPORTED &&
          denied.frontier == 0x21a538 && !denied.substate67_motion.active &&
          !memcmp(&before, &a->entry.b.init->random, sizeof(before)));
        memcpy(p, prepared, bytes);
        *m = source;
        free(prepared);
      }
      gh_enemy202_move move = {0};
      gh_actor_motion_status status = gh_enemy202_move_00208be0(&move, a, player, elf, elf_size);
      if (status != GH_ACTOR_MOTION_UNSUPPORTED || move.frontier != 0x306200)
        fprintf(stderr, "melee family%X seed%u e%u pc%X stage%u row%X\n", family, seed, status,
                move.frontier, move.substate67_stage, move.reaction_resource_offset);
      C(status == GH_ACTOR_MOTION_UNSUPPORTED && move.frontier == 0x306200 &&
        move.reaction_resource_offset == row && move.substate67_motion.active &&
        !move.substate67_motion.complete && move.substate67_motion.release_previous &&
        move.substate67_motion.motion_offset == em0860_word(m->b.resource + row) &&
        move.substate67_motion.candidate_offset == em0860_word(m->b.resource + row + delta) &&
        !memcmp(&expect, &a->entry.b.init->random, sizeof(expect)) && em0860_word(p + 0x5f0) == ticks &&
        em0860_word(p + 0x604) == turn && em0860_word(p + 0x1870) == shape &&
        em0860_word(p + 0x1874) == power && em0860_word(p + 0x1878) == kind0 &&
        em0860_word(p + 0x188c) == kind1);
      C(em0860_word(p + 0x187c) == (family == 0x260 ? 1u : UINT32_MAX) &&
        (uint16_t)em0860_word(p + 0x1880) == (family == 0x260 ? 40u : 0u));
      C(gh_enemy202_move_00208be0(&move, a, player, elf, elf_size) == status && move.frontier == 0x306200 &&
        move.reaction_resource_offset == row && !memcmp(&expect, &a->entry.b.init->random, sizeof(expect)));
    }
  C(family != 0x260 || (choices == 31 && near));
  memcpy(player->alias_f0, old_player_f0, 16);
  memcpy(player->bytes + 0x630, old_player_target, 12);
  memcpy(p, raw, bytes);
  *m = saved;
  a->entry.b.init->random = random;
  a->entry.b.save.bytes[0x1c] = (uint8_t)heat0;
  a->entry.b.save.bytes[0x1d] = (uint8_t)(heat0 >> 8);
  free(raw);
  fprintf(
      stderr,
      "PASS actualEM%02X 21A538 real selector/pending C1/retry no redraw/all original choices+Heat5 near/strict parameters+generation\n",
      family - 0x200);
}
