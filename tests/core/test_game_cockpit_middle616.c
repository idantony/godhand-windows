#include "../../src/core/game_cockpit.c"
#include "../../src/platform/disc.h"
#include <stdio.h>
#include <stdlib.h>
#define T(x)                                                                                               \
  do {                                                                                                     \
    if (!(x)) {                                                                                            \
      fprintf(stderr, "middle616 line%d %s\n", __LINE__, #x);                                              \
      exit(1);                                                                                             \
    }                                                                                                      \
  } while (0)
static uint8_t *hload(gh_disc *d, const char *path, size_t *n)
{
  size_t i;
  gh_disc_entry e;
  T(!gh_disc_find(d, path, &i) && !gh_disc_entry_at(d, i, &e));
  *n = (size_t)e.size;
  uint8_t *b = malloc(*n);
  T(b && !gh_disc_read(d, i, 0, b, *n));
  return b;
}
static void hp16(uint8_t *p, unsigned v)
{
  p[0] = (uint8_t)v;
  p[1] = (uint8_t)(v >> 8);
}
static void hw32(uint8_t *p, uint32_t v)
{
  memcpy(p, &v, 4);
}
static void middle_case(gh_game_cockpit *c, gh_id_state *manager, gh_boot_work *w, gh_dvd_jobs *dvd,
                        gh_heap *heap, gh_room_state *room, unsigned kind, unsigned texture, uint32_t top,
                        uint32_t bottom)
{
  w->room = kind == 0x21f ? 0x703 : 0x804;
  T(!gh_game_cockpit_load_middle_boss_0013f330(c, manager, dvd, heap));
  uint8_t *raw = calloc(1, 0x1980);
  T(raw);
  gh_title_player_view actor = {.bytes = raw, .size = 0x1980, .original_vtable214 = 0x4479c8};
  hw32(raw + 0x214, 0x4479c8);
  hp16(raw + 0x2fe, kind);
  hw32(raw + 0x564, kind);
  hp16(raw + 0x548, 4000);
  hp16(raw + 0x54a, 3000);
  hp16(raw + 0x640, 0);
  c->gameplay.room = room;
  room->active[12 + 0x14] = 0;
  /* Original13F558 work and actor gates do not occupy a native slot. */
  hw32((uint8_t *)w + 0x5e4, 0x20000000u);
  T(!gh_game_cockpit_register_middle_boss_0013f558(c, w, &actor) && !c->fields[0x21e8]);
  hw32((uint8_t *)w + 0x5e4, 0);
  hw32(raw + 0x2f0, 0x1000);
  T(!gh_game_cockpit_register_middle_boss_0013f558(c, w, &actor) && !c->fields[0x21e8]);
  hw32(raw + 0x2f0, 0);
  T(!gh_game_cockpit_register_middle_boss_0013f558(c, w, &actor) && c->fields[0x21e8] == 1 &&
    c->middle_boss_actors[0] == &actor);
  const gh_cockpit_frame_callbacks cb = {0};
  T(!middle_boss_move(c, w, &cb));
  gh_id_texture expected = {0};
  T(!gh_id_texture_open(c->manager, 0xd, texture, &expected) &&
    c->middle_boss_names[0].source.bytes == expected.source.bytes &&
    c->middle_boss_names[0].source.offset == expected.source.offset &&
    c->middle_boss_names[0].source.size == expected.source.size);
  T(u32(c->fields + 0x2198) == 0x3f200000u && u32(c->fields + 0x219c) == top &&
    u32(c->fields + 0x21a0) == 0x3f300000u && u32(c->fields + 0x21a4) == bottom);
  /* Unknown labels retain their existing exact rejection. */
  hw32(raw + 0x564, 0x777);
  T(middle_boss_move(c, w, &cb) == GH_ID_UNSUPPORTED && c->frontier == 0x13ffd0);
  hw32(raw + 0x564, kind);
  c->frontier = 0;
  /* The original placement-dead path still compacts its own bar. */
  room->active[12 + 0x14] = 1;
  T(!middle_boss_cleanup_00140860(c, 0) && !c->fields[0x21e8]);
  room->active[12 + 0x14] = 0;
  T(!gh_game_cockpit_register_middle_boss_0013f558(c, w, &actor) && c->fields[0x21e8] == 1);
  c->middle_boss_actors[0] = NULL;
  T(!c->middle_boss_forgotten && middle_boss_cleanup_00140860(c, 0) == GH_ID_UNSUPPORTED &&
    c->frontier == 0x28fb38);
  c->middle_boss_actors[0] = &actor;
  c->frontier = 0;
  gh_title_player_view foreign = {0};
  gh_game_cockpit_forget_middle_boss(c, &foreign);
  T(c->middle_boss_actors[0] == &actor && !c->middle_boss_forgotten);
  const gh_game_mt before = *c->random;
  gh_game_cockpit_forget_middle_boss(c, &actor);
  T(!c->middle_boss_actors[0] && c->middle_boss_forgotten == 1 &&
    !memcmp(&before, c->random, sizeof(before)));
  free(raw);
  actor.bytes = NULL;
  T(!middle_boss_cleanup_00140860(c, 0) && !c->fields[0x21e8] && !c->middle_boss_forgotten);
  T(!gh_game_cockpit_abort_middle_boss(c) && !gh_heap_used(heap));
}
int main(int argc, char **argv)
{
  T(argc == 2);
  gh_disc *d;
  T(!gh_disc_open(argv[1], &d));
  size_t ln;
  uint8_t *language = hload(d, "etc/core_usa.bin", &ln);
  gh_bundle bundle;
  gh_bundle_entry lang;
  gh_id_state *manager = calloc(1, sizeof(*manager));
  gh_id_runtime *runtime = NULL;
  T(manager && !gh_bundle_open(language, ln, &bundle) && !gh_id_find_language_data(&bundle, &lang) &&
    !gh_id_system_init_002acc70(manager, &lang));
  T(!gh_id_runtime_create(manager, 1, &runtime) &&
    !gh_id_runtime_set_path_policy(runtime, GH_ID_PATH_REFERENCE_NEAREST));
  uint8_t save_raw[GH_CORE_SAVE_BYTES] = {0}, heat[0x18] = {0};
  gh_core_save_view save = {save_raw, sizeof(save_raw)};
  gh_boot_work work = {0};
  T(!gh_core_save_system_init(save) && !gh_core_save_game_init(save, &work));
  gh_game_mt random;
  gh_game_mt_seed_0030f2b0(&random, 123);
  gh_game_cockpit *c = NULL;
  T(!gh_game_cockpit_create(runtime, manager, &random, &c) &&
    !gh_game_cockpit_initialize_00140c88(c, save) &&
    !gh_game_cockpit_room_reset_00140de0(c, save, &work, heat));
  gh_heap *heap;
  T(!gh_heap_create(1024 * 1024, &heap));
  gh_dvd_jobs dvd;
  gh_dvd_jobs_init(&dvd, d);
  uint8_t active[12 + 48] = {0};
  active[8] = 2;
  active[12 + 0x13] = 0;
  active[36 + 0x13] = 1;
  gh_room_state room = {.active = active, .size = sizeof(active)};
  middle_case(c, manager, &work, &dvd, heap, &room, 0x21f, 0x13, 0x3e8f5c29, 0x3e99db23);
  middle_case(c, manager, &work, &dvd, heap, &room, 0x279, 0x18, 0x3f65a1cb, 0x3f6ef9db);
  /* Two forgotten native owners compact in order without retaining a
  * freed actor or transferring a tombstone to an unrelated slot. */
  T(!gh_game_cockpit_load_middle_boss_0013f330(c, manager, &dvd, heap));
  work.room = 0x703;
  uint8_t a0[0x642] = {0}, a1[0x642] = {0};
  gh_title_player_view actors[2] = {{.bytes = a0, .size = sizeof(a0)}, {.bytes = a1, .size = sizeof(a1)}};
  hp16(a1 + 0x640, 1);
  T(!gh_game_cockpit_register_middle_boss_0013f558(c, &work, &actors[0]) &&
    !gh_game_cockpit_register_middle_boss_0013f558(c, &work, &actors[1]));
  gh_game_cockpit_forget_middle_boss(c, &actors[0]);
  gh_game_cockpit_forget_middle_boss(c, &actors[1]);
  T(c->middle_boss_forgotten == 3 && c->fields[0x21e8] == 2);
  T(!middle_boss_cleanup_00140860(c, 0) && !c->middle_boss_forgotten && !c->fields[0x21e8]);
  for (unsigned i = 0; i < 6; i++)
    T(!gh_game_cockpit_register_middle_boss_0013f558(c, &work, &actors[0]));
  T(c->fields[0x21e8] == 5);
  const gh_cockpit_frame_callbacks cb = {0};
  T(middle_boss_move(c, &work, &cb) == GH_ID_UNSUPPORTED && c->frontier == 0x140860 &&
    c->fields[0x21e8] == 5);
  T(!gh_game_cockpit_abort_middle_boss(c) && !c->middle_boss_forgotten && !gh_heap_used(heap));
  T(!gh_game_cockpit_destroy(c) && !gh_id_runtime_destroy(runtime));
  gh_heap_destroy(heap);
  free(manager);
  free(language);
  gh_disc_close(d);
  puts(
      "PASS real middle-boss IDD21F/279 labels, original registration gates, RoomSave cleanup, matched native forget and strict NULL/label/capacity rejection");
  return 0;
}
