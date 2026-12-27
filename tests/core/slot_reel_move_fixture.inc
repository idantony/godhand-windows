#include "../../src/core/game_slot_reel_move.h"
typedef struct {
  float rotation, speed;
  unsigned reads, writes, fail_read, fail_write;
} slot_scroll_fixture;
static int slot_scroll_read(void *context, const void *owner, float *value)
{
  slot_scroll_fixture *s = context;
  C(owner == s);
  s->reads++;
  if (s->fail_read) {
    s->fail_read--;
    return 0;
  }
  *value = s->rotation;
  return 1;
}
static int slot_scroll_write(void *context, const void *owner, float value, uint32_t *pc)
{
  slot_scroll_fixture *s = context;
  C(owner == s);
  s->writes++;
  if (s->fail_write) {
    s->fail_write--;
    *pc = 0x31a0b8;
    return 0;
  }
  s->speed = value;
  return 1;
}
static void slot_reel_move_fixture(const uint8_t row[84])
{
  for (unsigned family = 1; family <= 2; family++) {
    slot_scroll_fixture scroll = {0};
    gh_slot_reel_move w = {0};
    uint32_t pc = 0;
    gh_slot_reel_move_bindings b = {&scroll, slot_scroll_read, slot_scroll_write, NULL};
    C(gh_slot_reel_initialize_001e8df0(&w.reel, &scroll, row, 84, 21));
    w.speed_limit = gh_slot_reel_float(0x3e097a6e);
    w.flags = 0xffffffff;
    scroll.fail_write = 1;
    C(!gh_slot_reel_move_native(&w, &b, 10, family, &pc) && pc == 0x31a0b8);
    C(!w.phase && w.flags == 0xffffffff && scroll.speed == 0 && !w.stage);
    scroll.fail_read = 1;
    C(!gh_slot_reel_move_native(&w, &b, 10, family, &pc) && pc == 0x1e9078);
    C(w.phase == 1 && w.timer == 30 && w.flags == 1 && w.stage == 1 && scroll.writes == 2);
    C(gh_slot_reel_move_native(&w, &b, 10, family, &pc) && !pc && scroll.writes == 2);
    C(w.reel.visible[1] == w.reel.pattern[0] && w.reel.visible[0] == w.reel.pattern[1] &&
      w.reel.visible[2] == w.reel.pattern[20]);
    unsigned reads = scroll.reads;
    C(gh_slot_reel_move_native(&w, &b, 10, family, &pc) && scroll.reads == reads);
    if (family == 1) {
      for (unsigned i = 0; i < 5; i++)
        for (unsigned j = 0; j < 3; j++)
          C(w.requests[i][j] == 9);
    } else
      C(w.requests[0][0] == 9 && w.requests[0][2] == 9 && w.requests[1][0] == 9 && w.requests[1][1] == 9 &&
        w.requests[1][2] == 9 && w.requests[2][0] == 9 && w.extra_e0 == 9 && !w.extra_c8);
    /* Phase1 is a genuine hold. Only the outer slot controller may select2. */
    C(gh_slot_reel_move_native(&w, &b, 11, family, &pc) && w.phase == 1 && w.timer == 30);
    w.phase = 2;
    scroll.fail_read = 1;
    C(!gh_slot_reel_move_native(&w, &b, 12, family, &pc) && w.timer == 29);
    unsigned writes = scroll.writes;
    C(gh_slot_reel_move_native(&w, &b, 12, family, &pc) && w.timer == 29 && scroll.writes == writes);
    for (uint64_t frame = 13; frame <= 41; frame++)
      C(gh_slot_reel_move_native(&w, &b, frame, family, &pc));
    C(w.phase == 2 && w.timer == 0 && w.reel.speed == w.speed_limit && scroll.speed == w.speed_limit);
    C(gh_slot_reel_move_native(&w, &b, 42, family, &pc) && w.phase == 3 && w.flags == 3);
    C(gh_slot_reel_move_native(&w, &b, 43, family, &pc) && w.phase == 3);
    w.phase = 6;
    C(gh_slot_reel_move_native(&w, &b, 44, family, &pc));
    C(!gh_slot_reel_move_native(&w, &b, 43, family, &pc));
  }
  gh_slot_reel_move empty = {0};
  uint32_t pc = 1;
  C(gh_slot1_reel_move_001e7ea0(&empty, NULL, 0, &pc) && !pc && !empty.active);
  puts(
      "PASS actual Slot1/Slot2 reel Move startup/hold/30tick acceleration, synchronous scroll callbacks, same-frame retry/idempotence, precise stop boundaries");
}
