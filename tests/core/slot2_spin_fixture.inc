#include "../../src/core/game_slot2_spin_start.h"
typedef struct {
  gh_slot2_native *slot;
  unsigned loops, cues, speeds, snaps;
  int fail_cue, fail_snap, fail_loop;
  float speed;
  uint32_t angle;
} slot2_spin_probe;
static int slot2_spin_loop(void *ctx, uint32_t *handle, uint32_t *pc)
{
  slot2_spin_probe *p = ctx;
  p->loops++;
  C(gh_slot2_word(p->slot->bytes + 8) == 1);
  *pc = 0x1e5300;
  if (p->fail_loop)
    return 0;
  *handle = 0x123;
  *pc = 0;
  return 1;
}
static int slot2_spin_speed(void *ctx, const void *source, float speed, uint32_t *pc)
{
  slot2_spin_probe *p = ctx;
  C(source == p->slot->stick);
  p->speeds++;
  p->speed = speed;
  *pc = 0;
  return 1;
}
static int slot2_spin_snap(void *ctx, const void *source, uint32_t angle, uint32_t *pc)
{
  slot2_spin_probe *p = ctx;
  C(source == p->slot->stick);
  p->snaps++;
  *pc = 0x1e7c64;
  if (p->fail_snap)
    return 0;
  p->angle = angle;
  *pc = 0;
  return 1;
}
static int slot2_spin_cue(void *ctx, const void *source, uint32_t *pc)
{
  slot2_spin_probe *p = ctx;
  C(source == p->slot->stick && gh_slot2_word(p->slot->bytes + 0x314) == 3 &&
    gh_slot2_word(p->slot->bytes + 0x320) == 20);
  p->cues++;
  *pc = 0x1e7b98;
  if (p->fail_cue)
    return 0;
  *pc = 0;
  return 1;
}
static void slot2_spin_fixture(void)
{
  uint8_t raw[0xa90] = {0}, row[84] = {0}, money[0xb98] = {0};
  unsigned roots[4] = {0};
  gh_slot2_native slot = {0};
  const void *scroll[] = {roots, roots + 1, roots + 2};
  const uint8_t *rows[] = {row, row, row};
  const size_t sizes[] = {84, 84, 84};
  gh_boot_work work = {0};
  gh_core_save_view save = {money, sizeof money};
  uint32_t pc, gold = 1000;
  gh_slot2_input_result result;
  uint16_t cue;
  uint8_t stage = 0;
  C(gh_slot2_construct_001e4730(&slot, raw, sizeof raw) &&
    gh_slot2_bind_001e47c0(&slot, 0, scroll, rows, sizes, 21, roots + 3));
  slot2_spin_probe p = {.slot = &slot};
  gh_slot2_stick_bindings b = {&p, slot2_spin_speed, slot2_spin_snap, slot2_spin_cue};
  gh_casino_hall_word(raw + 0x368, 100);
  gh_casino_hall_word(raw + 8, 1);
  memcpy(money + 0x20, &gold, 4);
  for (unsigned i = 0; i < 3; i++)
    slot.reels[i].flags = 1;
  C(gh_slot2_wager_001e4fb4(&slot, save, &work, UINT64_C(0x400000000), &result, &cue, &pc) &&
    result == GH_SLOT2_BET);
  C(gh_slot2_wager_001e4fb4(&slot, save, &work, UINT64_C(0x2000000), &result, &cue, &pc) &&
    result == GH_SLOT2_SPIN);
  C(gh_slot2_spin_start_001e5268(&slot, slot2_spin_loop, &p, &pc) && !p.loops &&
    gh_slot2_word(raw + 0x314) == 2);
  p.fail_cue = 1;
  C(!gh_slot2_stick_move_001e79e8(&slot, &stage, &b, &pc) && pc == 0x1e7b98 && p.speeds == 1 && stage == 1);
  C(gh_slot2_word(raw + 0x320) == 20 && p.speed == gh_slot_reel_float(0x3db2b8c1));
  p.fail_cue = 0;
  C(gh_slot2_stick_move_001e79e8(&slot, &stage, &b, &pc) && p.speeds == 1 && p.cues == 2 &&
    gh_slot2_word(raw + 0x320) == 19);
  for (unsigned i = 0; i < 19; i++) {
    stage = 0;
    C(gh_slot2_stick_move_001e79e8(&slot, &stage, &b, &pc));
  }
  C(!gh_slot2_word(raw + 0x320) && !(gh_slot2_word(raw + 0x364) & 1));
  stage = 0;
  p.fail_snap = 1;
  C(!gh_slot2_stick_move_001e79e8(&slot, &stage, &b, &pc) && stage == 3 && p.speeds == 2);
  p.fail_snap = 0;
  C(gh_slot2_stick_move_001e79e8(&slot, &stage, &b, &pc) && p.speeds == 2 && p.angle == 0x3fdf66f3 &&
    (gh_slot2_word(raw + 0x364) & 1));
  p.fail_loop = 1;
  C(!gh_slot2_spin_start_001e5268(&slot, slot2_spin_loop, &p, &pc) && !gh_slot2_word(raw + 0x3ec) &&
    slot.reels[0].phase == 0);
  p.fail_loop = 0;
  C(gh_slot2_spin_start_001e5268(&slot, slot2_spin_loop, &p, &pc) && gh_slot2_word(raw + 0x3ec) == 0x123 &&
    slot.reels[0].phase == 2);
  for (unsigned reel = 1; reel < 3; reel++) {
    for (unsigned i = 0; i < 5; i++)
      C(gh_slot2_spin_start_001e5268(&slot, slot2_spin_loop, &p, &pc) && slot.reels[reel].phase == 0);
    C(gh_slot2_spin_start_001e5268(&slot, slot2_spin_loop, &p, &pc) && slot.reels[reel].phase == 2);
  }
  C(p.loops == 2 && gh_slot2_word(raw + 4) == 1);
  for (unsigned i = 0; i < 3; i++)
    slot.reels[i].flags = 2;
  C(gh_slot2_spin_start_001e5268(&slot, slot2_spin_loop, &p, &pc) && gh_slot2_word(raw + 4) == 2 &&
    !gh_slot2_word(raw + 8));
  C(gh_core_save_get_gold_001fa710(save, &work) == 900);
  stage = 0;
  C(gh_slot2_stick_move_001e79e8(&slot, &stage, &b, &pc) && p.speed == gh_slot_reel_float(0xbdb2b8c1) &&
    gh_slot2_word(raw + 0x320) == 19);
  for (unsigned i = 0; i < 19; i++) {
    stage = 0;
    C(gh_slot2_stick_move_001e79e8(&slot, &stage, &b, &pc));
  }
  stage = 0;
  C(gh_slot2_stick_move_001e79e8(&slot, &stage, &b, &pc) && !p.angle && gh_slot2_word(raw + 0x314) == 0 &&
    (gh_slot2_word(raw + 0x364) & 1));
  stage = 0;
  C(gh_slot2_stick_move_001e79e8(&slot, &stage, &b, &pc) && gh_slot2_word(raw + 0x314) == 1 &&
    !gh_slot2_word(raw + 0x364));
  gh_casino_hall_word(raw + 4, 1);
  gh_slot_machine_half(raw + 0x3d2, 0);
  C(!gh_slot2_spin_start_001e5268(&slot, slot2_spin_loop, &p, &pc) && p.loops == 2);
  puts(
      "PASS original Slot2 paid launch, cue/loop retry, 20-tick lever return and staggered reels; no extra debit/RNG");
}
