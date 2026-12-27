#include "../core/game_slot2_gold_award.h"
static int room_slot2_result_lights(gh_game_services *s, gh_slot2_native *slot, unsigned on, unsigned sub,
                                    uint32_t *pc)
{
  gh_slot2_play_state *p = &s->slot2_play;
  static const uint8_t indices[] = {5, 6, 8, 7, 9, 10, 11};
  if (!p->result_cursor) {
    gh_slot_machine_half(slot->bytes + 0x3e8,
                         (uint16_t)(((unsigned)slot->bytes[0x3d8] << 11) | (on ? 0xc000 : 0)));
    gh_slot_machine_half(slot->bytes + 0x3e0 +
                             (sub == 1   ? 0
                              : sub == 3 ? 2
                              : sub == 2 ? 4
                                         : 6),
                         on ? 0xc000 : 0);
  }
  unsigned count = sub == 1 ? 7 : 6;
  while (p->result_cursor < count) {
    unsigned i = p->result_cursor;
    unsigned show = on && (i >= 5 || i == slot->bytes[0x3d8]);
    if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, slot->layer[indices[i]], show, pc))
      return 0;
    p->result_cursor++;
  }
  return 1;
}
static int room_slot2_prize_effect(gh_game_services *, unsigned, uint32_t *);
static int room_slot2_small_award(gh_game_services *s, gh_slot2_native *slot, uint32_t *pc)
{
  gh_slot2_play_state *p = &s->slot2_play;
  uint8_t *raw = slot->bytes;
  p->control_stage = 13;
  unsigned sub = u32(raw + 8), counter = u32(raw + 0xc);
  if (!counter) {
    if (sub != 4 && !p->result_stage) {
      if (room_slot2_prize_effect(s, sub == 1 ? 1 : 2, pc))
        return 0;
      p->result_stage = 1;
    }
    if (!room_slot2_result_lights(s, slot, 1, sub, pc))
      return 0;
    w32(raw + 0x10, 60);
    w32(raw + 0xc, 1);
    *pc = 0;
    return 1;
  }
  if (counter == 1) {
    uint32_t timer = u32(raw + 0x10);
    if (timer) {
      w32(raw + 0x10, timer - 1);
      *pc = 0;
      return 1;
    }
    if (!p->result_stage) {
      if (sub != 4 && gh_bgm_event_start_002d1610(s->b.bgm_requests, sub == 3 ? 0x33 : 0x32, 0, 0)) {
        *pc = 0x2d1610;
        return 0;
      }
      if (sub == 1 || sub == 3) {
        int32_t payout = (int32_t)u32(raw + (sub == 1 ? 0x36c : 0x370));
        w32(raw + 0x28, 100);
        w32(raw + 0x2c, (uint32_t)(payout / 100));
      } else {
        uint32_t symbol = u32(raw + 0x3d4);
        if (symbol >= 2 && symbol <= 5) {
          int32_t payout = (int32_t)u32(raw + 0x374 + (symbol - 2) * 4);
          w32(raw + 0x28, 10);
          w32(raw + 0x2c, (uint32_t)(payout / 10));
        }
      }
      p->result_stage = 1;
    }
    room_slot2_scroll_context context = {s, slot};
    uint32_t handle = 0;
    uint32_t callpc = sub == 1 ? 0x1e5e38 : sub == 3 ? 0x1e63a0 : 0x1e65cc;
    if (!room_slot2_positioned_cue(&context, slot->reels[0].reel.scroll, 2, callpc, &handle, pc))
      return 0;
    w32(raw + 0x3f0, handle);
    w32(raw + 0xc, 2);
    *pc = 0;
    return 1;
  }
  if (counter == 2) {
    if (!p->result_stage) {
      int flush = 0;
      if (!gh_slot2_gold_award_001e65e8(slot, s->b.save, s->b.work, p->press, &flush, pc))
        return 0;
      if (!flush) {
        *pc = 0;
        return 1;
      }
      p->result_stage = 1;
    }
    if (p->result_stage == 1) {
      *pc = 0x2cbba0;
      if (!s->b.voices || gh_se_voice_stop_actor_002cbba0(s->b.voices, u32(raw + 0x3f0)))
        return 0;
      p->result_stage = 2;
    }
    if (p->result_stage == 2) {
      uint32_t total = u32(raw + 0x28) * u32(raw + 0x2c);
      *pc = 0x1fa750;
      if (!gh_core_save_add_gold_001fa750(s->b.save, s->b.work, total, 0))
        return 0;
      p->result_stage = 3;
    }
    if (!room_slot2_result_lights(s, slot, 0, sub, pc))
      return 0;
    w32(raw + 0xc, 3);
    *pc = 0;
    return 1;
  }
  if (counter == 3) {
    w32(raw + 4, 0);
    w32(raw + 8, 0);
    w32(raw + 0xc, 0);
    *pc = 0;
    return 1;
  }
  *pc = 0x1e6498;
  return 0;
}
static void room_slot2_ticket_message(gh_game_services *s, gh_slot2_native *slot, uint32_t message,
                                      unsigned show)
{
  /*1E7908: help1 is the MSD work; both original help CustomIDs are toggled. */
  s->r005_ui.help[1]->message = message;
  gh_custom_id_display_002d6490(&slot->help_work[0], show);
  gh_custom_id_display_002d6490(&slot->help_work[1], show);
}
static int room_slot2_ticket_award(gh_game_services *s, gh_slot2_native *slot, uint32_t *pc)
{
  gh_slot2_play_state *p = &s->slot2_play;
  uint8_t *raw = slot->bytes;
  p->control_stage = 13;
  unsigned counter = u32(raw + 0xc);
  uint32_t message = s->b.work->room == 6 ? 0x1003 : 0x1002;
  if (!s->b.save.bytes || s->b.save.size < 0xb98 || !s->r005_ui.help[1]) {
    *pc = 0x1fc3e8;
    return 0;
  }
  switch (counter) {
  case 0:
    w32(raw + 0x10, 120);
    w32(raw + 0xc, 1);
    break;
  case 1:
    if (!p->result_stage) {
      if (room_slot2_prize_effect(s, 2, pc))
        return 0;
      p->result_stage = 1;
    }
    if (p->result_stage == 1) {
      if (!room_slot2_result_lights(s, slot, 1, 2, pc))
        return 0;
      p->result_stage = 2;
    }
    if (gh_bgm_event_start_002d1610(s->b.bgm_requests, 0x32, 0, 0)) {
      *pc = 0x2d1610;
      return 0;
    }
    w32(raw + 0xc, 2);
    break;
  case 2: {
    uint32_t timer = u32(raw + 0x10);
    if (timer) {
      w32(raw + 0x10, timer - 1);
      break;
    }
    if (!p->result_stage) {
      uint32_t flags = u32(s->b.save.bytes + 0x14);
      p->result_next = (flags & 0x08000000u) ? 4 : 3;
      if (!(flags & 0x08000000u)) {
        w32(s->b.save.bytes + 0x14, flags | 0x08000000u);
        room_slot2_ticket_message(s, slot, 0x1001, 1);
      }
      p->result_stage = 1;
    }
    if (p->result_stage == 1) {
      gh_core_save_add_casino_tickets_001fc3e8(s->b.save, 1);
      p->result_stage = 2;
    }
    if (p->result_stage == 2) {
      uint16_t n = (uint16_t)gh_core_save_get_casino_tickets_001fc3d0(s->b.save);
      if (gh_game_cockpit_set_casino_ticket_count(s->cockpit,
                                                  n < 0x8000 ? (int32_t)n : (int32_t)n - 0x10000)) {
        *pc = 0x13e6b0;
        return 0;
      }
      p->result_stage = 3;
    }
    if (!room_slot2_result_lights(s, slot, 0, 2, pc))
      return 0;
    w32(raw + 0xc, p->result_next);
    break;
  }
  case 3:
    if (!(p->press & (UINT64_C(0xf000) << 20)))
      break;
    w32(raw + 0x10, 30);
    room_slot2_ticket_message(s, slot, 0x1001, 0);
    w32(raw + 0xc, 4);
    break;
  case 4: {
    if (gh_core_save_get_casino_tickets_001fc3d0(s->b.save) < 9) {
      w32(raw + 0xc, 6);
      break;
    }
    uint32_t timer = u32(raw + 0x10);
    if (timer) {
      w32(raw + 0x10, timer - 1);
      break;
    }
    room_slot2_ticket_message(s, slot, message, 1);
    w32(raw + 0xc, 5);
    break;
  }
  case 5:
    if (p->press & (UINT64_C(0xf000) << 20)) {
      room_slot2_ticket_message(s, slot, message, 0);
      w32(raw + 0xc, 6);
    }
    break;
  case 6:
    w32(raw + 0xc, 0);
    w32(raw + 4, 0);
    w32(raw + 8, 0);
    break;
  default:
    *pc = 0x1e5f30;
    return 0;
  }
  *pc = 0;
  return 1;
}
/* Five original per-frame light clocks execute before stick/reel Move.
 * Retry cursors preserve one increment and one eight-frame toggle. */
static int room_slot2_blink_frame(gh_game_services *s, gh_slot2_native *slot, uint32_t *pc)
{
  gh_slot2_play_state *p = &s->slot2_play;
  static const uint8_t indices[] = {5, 6, 8, 7, 9};
  while (p->blink_clock < 5) {
    unsigned i = p->blink_clock;
    uint8_t *raw = slot->bytes + 0x3e0 + i * 2;
    uint16_t value = gh_slot_machine_u16(raw);
    if (!p->blink_stage) {
      if (!(value & 0x8000)) {
        p->blink_clock++;
        continue;
      }
      value++;
      gh_slot_machine_half(raw, value);
      if ((value & (i == 4 ? 0x3ff : 0x3fff)) < 8) {
        p->blink_clock++;
        continue;
      }
      value = (uint16_t)(0x8000 | ((~value) & 0x4000) | (i == 4 ? (value & 0x3800) : 0));
      gh_slot_machine_half(raw, value);
      p->blink_stage = 1;
      p->blink_cursor = 0;
    }
    unsigned count = i == 4 ? 5 : i == 0 ? 2 : 1;
    while (p->blink_cursor < count) {
      unsigned layer = i == 4 ? indices[p->blink_cursor] : 10 + p->blink_cursor;
      unsigned show = (value & 0x4000) != 0;
      if (i == 4)
        show = show && p->blink_cursor == ((value >> 11) & 7);
      if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, slot->layer[layer], show, pc))
        return 0;
      p->blink_cursor++;
    }
    p->blink_stage = 0;
    p->blink_clock++;
  }
  return 1;
}
