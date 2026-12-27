#include "../../src/core/game_slot_machine.h"
static void slot2_machine_fixture(const char *iso)
{
  gh_disc *disc;
  size_t resource;
  uint8_t rows[3][84], layers[48];
  C(!gh_disc_open(iso, &disc) && !gh_disc_find(disc, "dll/debugoptimize/r005.rel", &resource));
  for (unsigned i = 0; i < 3; i++)
    C(!gh_disc_read(disc, resource, 0xba0 + i * 0x58, rows[i], 84));
  C(!gh_disc_read(disc, resource, 0xca8, layers, 48));
  gh_disc_close(disc);
  uint8_t raw[0xa90];
  memset(raw, 0xa5, sizeof(raw));
  gh_slot2_native work = {0};
  C(!gh_slot2_construct_001e4730(&work, raw, sizeof(raw) - 1) && !work.constructed && raw[0] == 0xa5);
  C(gh_slot2_construct_001e4730(&work, raw, sizeof(raw)) && work.constructed && !work.bound &&
    work.area == 0xffff);
  C(!work.hud.entries && !work.help.entries && work.hud.h44 == 0x80 && work.help.mode == 6);
  C(gh_slot_machine_u16(raw + 0x3d0) == 0xffff && !gh_slot_machine_u16(raw + 0xa80));
  for (unsigned i = 0; i < 3; i++) {
    const uint8_t *p = raw + 0x58 + i * 0xe8;
    for (unsigned k = 0; k < 21; k++) {
      uint32_t value;
      memcpy(&value, p + 0x54 + k * 4, 4);
      C(value == 9 && work.reels[i].reel.pattern[k] == 9);
    }
    C(!work.reels[i].reel.scroll && !work.reels[i].reel.count &&
      work.reels[i].speed_limit == gh_slot_reel_float(0x3e097a6e));
    C(p[0xb4] == 0xa5 && p[0xb5] == 0xa5 &&
      p[0xb0] == 0xa5); /* untouched ctor scratch is not a valid view */
  }
  C(raw[0x414] == 0xa5 && raw[0x91f] == 0xa5); /* padding preserved, not whole-block zero */
  C(gh_slot2_construct_001e4730(&work, raw,
                                sizeof(raw))); /* retry does not re-run custom/ID construction */
  C(gh_slot2_set_layers_001e6780(&work, layers, 48) && work.layer[0] == 1 && work.layer[1] == 2 &&
    work.layer[11] == 18);
  unsigned scroll_storage[4] = {0};
  const void *scroll[] = {scroll_storage, scroll_storage + 1, scroll_storage + 2};
  const uint8_t *source[] = {rows[0], rows[1], rows[2]};
  const size_t bytes[] = {84, 84, 84};
  gh_slot2_native before = work;
  uint8_t saved[sizeof(raw)];
  memcpy(saved, raw, sizeof(raw));
  const void *wrong[] = {scroll[0], NULL, scroll[2]};
  C(!gh_slot2_bind_001e47c0(&work, 0, wrong, source, bytes, 21, scroll_storage + 3));
  C(!memcmp(&before, &work, sizeof(work)) && !memcmp(saved, raw, sizeof(raw)));
  C(!gh_slot2_bind_001e47c0(&work, 0, scroll, source, bytes, 22, scroll_storage + 3));
  C(gh_slot2_bind_001e47c0(&work, 0, scroll, source, bytes, 21, scroll_storage + 3) && work.bound &&
    !work.area);
  for (unsigned i = 0; i < 3; i++) {
    C(work.reels[i].reel.scroll == scroll[i] && work.reels[i].reel.count == 21 && !work.reels[i].phase);
    C(!memcmp(raw + 0x58 + i * 0xe8 + 0x54, rows[i], 84));
    C(gh_slot_machine_u16(raw + 0x58 + i * 0xe8 + 0xb4) == 21);
    C(!raw[0x58 + i * 0xe8]); /* no guest field receives a truncated host pointer */
  }
  work.hud.initialized = 1;
  C(gh_slot2_abort_constructed(&work) && work.constructed);
  work.hud.initialized = 0;
  C(!gh_slot2_abort_constructed(&work) && !work.constructed && !work.bytes);
  puts(
      "PASS R005 real Slot2A90 sparse constructor, native HUD companions, actual REL layer/pattern bind, pointer separation and safe lifetime refusal");
}
