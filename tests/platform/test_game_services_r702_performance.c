#include "../../src/platform/game_services.c"
#include "disc.h"
#define C(x) do{if(!(x)){fprintf(stderr,"R702 line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t *load(gh_disc *d, const char *p, size_t *n)
{
  size_t i;
  gh_disc_entry e;
  C(!gh_disc_find(d, p, &i) && !gh_disc_entry_at(d, i, &e));
  *n = (size_t)e.size;
  uint8_t *b = malloc(*n);
  C(b && !gh_disc_read(d, i, 0, b, *n));
  return b;
}
static unsigned running(gh_game_services *s)
{
  unsigned n = 0;
  for (unsigned i = 0; i < 16; i++)
    n += !!s->scenario_records[i].running;
  return n;
}
typedef struct {
  gh_game_services *s;
  int done;
  gh_room_module_status status;
} loader;
static void module_load(void *p, int32_t arg)
{
  loader *c = p;
  C(!arg);
  c->status = gh_room_module_load_002be708(&c->s->module, 0x702);
  c->done = 1;
}
int main(int argc, char **argv)
{
  C(argc == 3);
  gh_disc *d;
  C(!gh_disc_open(argv[1], &d));
  FILE *f = fopen(argv[2], "rb");
  C(f && !fseek(f, 0, SEEK_END));
  long en = ftell(f);
  C(en > 0 && !fseek(f, 0, SEEK_SET));
  uint8_t *elf = malloc((size_t)en);
  C(elf && fread(elf, 1, (size_t)en, f) == (size_t)en);
  fclose(f);
  gh_game_services *s = calloc(1, sizeof(*s));
  C(s);
  size_t rn;
  uint8_t *raw = load(d, "st7/r702.dat", &rn);
  gh_bundle room;
  gh_bundle_entry ems;
  C(!gh_bundle_open(raw, rn, &room) && !gh_bundle_find(&room, "EMS", 0, &ems));
  gh_heap *heap;
  C(!gh_heap_create(32 * 1024 * 1024, &heap));
  gh_boot_work work = {.room = 0x702};
  gh_dvd_jobs dvd;
  gh_dvd_jobs_init(&dvd, d);
  gh_game_assets assets = {.work = &work, .heap = heap, .dvd = &dvd};
  gh_game_init_state *init = calloc(1, sizeof(*init));
  C(init);
  gh_game_init_state_initialize(init);
  uint32_t pc = 0;
  C(!gh_game_enemy_reset_00290230(init));
  gh_game_prepare prepare = {0};
  uint8_t state = 0;
  C(!gh_game_prepare_002a5d40(&prepare, (gh_core_save_view){0}, 0x702, &state) &&
    !gh_room_state_select_002bebc8(&prepare, 0x702, 0, &s->room_state));
  s->prepare = prepare;
  gh_em_scene_placements placements = {0};
  int loaded = 0;
  C(!gh_em_scene_load_native_00294b98(&placements, &s->room_state, &ems, &work, 0,
                                      GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE, &loaded) &&
    loaded);
  C(!gh_game_room_pools_initialize_002a5d80(&s->pools, &room, heap));
  int present = 0;
  C(!gh_game_player_construct_00312f00(&s->title_player, &s->pools, &work, &present) && present);
  s->b.assets = &assets;
  s->b.work = &work;
  s->b.init = init;
  s->b.boot_elf = elf;
  s->b.boot_elf_bytes = (size_t)en;
  s->scenario =
      (gh_task_manager){.records = s->scenario_records, .capacity = 16, .count = 16, .current_index = -1};
  C(!gh_task_threads_create(&s->scenario, &s->scenario_threads));
  s->module.input.dvd = &dvd;
  s->module.input.heap = heap;
  s->module.input.threads = s->scenario_threads;
  loader lc = {.s = s};
  int32_t slot;
  C(!gh_task_threads_start(s->scenario_threads, 1, module_load, &lc, 0, &slot));
  for (unsigned i = 0; !lc.done && i < 16; i++)
    C(!gh_tasks_run_matching_002d52a0(&s->scenario).status && !gh_dvd_pump(&dvd));
  C(lc.done && !lc.status && s->module.room == 0x702 && s->module.init_offset == 0x1a0 &&
    s->module.move_offset == 0x248 && !running(s));
  C(!gh_scene_at_initialize_units_002c0f90(&s->scene_at, &room, heap, 0x702, 1));
  const gh_game_mt before = init->random;
  work.room = 0x701;
  C(room_r702_init(s, &pc) == GH_SCENE_ARGUMENT && !s->side_encounter_work.pointer);
  work.room = 0x702;
  C(!room_r702_init(s, &pc) && !pc && s->side_encounter_stage == 6 && running(s) == 1 &&
    u32(s->room_state.active + 0x1610) == 0);
  for (unsigned id = 1; id <= 3; id++) {
    gh_at_native_unit u;
    C(!gh_scene_at_find_id_002c3118(&s->scene_at, (uint8_t)id, &u) && u.bytes && !(u.bytes[0x34] & 1u));
    if (id == 3)
      C(u32(u.bytes + 0x3c) == 0xf58);
  }
  const size_t allocated = gh_heap_used(heap);
  w32(s->room_state.active + 0x1610, 2);
  C(!room_r702_init(s, &pc) && running(s) == 1 && gh_heap_used(heap) == allocated &&
    u32(s->room_state.active + 0x1610) == 2);
  const unsigned starts[] = {0, 3, 6, 6}, counts[] = {3, 3, 5, 0};
  for (unsigned wave = 0; wave < 4; wave++) {
    w32(s->room_state.active + 0x1610, wave);
    unsigned first = 99, count = 99;
    C(!room_r702_wave_span(s, &first, &count, &pc) && first == starts[wave] && count == counts[wave]);
    int dead = 0;
    C(!room_r702_wave_dead(s, &dead, &pc) && dead);
  }
  w32(s->room_state.active + 0x1610, 0);
  const float points[][3] = {{0, 0, 0}, {0, 100, 9}, {0, -100, 10}, {10, 0, 0}};
  const int expected[] = {0, 0, 1, 1};
  for (unsigned i = 0; i < 4; i++) {
    memcpy(s->title_player.view.alias_f0, points[i], 12);
    int outer = -1;
    C(!room_r702_outer(s, &outer, &pc) && outer == expected[i]);
  }
  memcpy(s->title_player.view.alias_f0, points[0], 12);
  /* Exercise the real task's original one-tick wait while inside radius.
  * No actors are published: this does not claim full performance playback. */
  for (unsigned tick = 0; tick < 64; tick++)
    C(!gh_tasks_run_matching_002d52a0(&s->scenario).status && !room_r702_move(s, &pc) && !pc &&
      running(s) == 1 && !s->side_encounter_frontier);
  C(!memcmp(&before, &init->random, sizeof(before)) && u32(s->room_state.active + 0x1610) == 0 &&
    gh_heap_used(heap) == allocated);
  C(!gh_scenario_quit_002c32c0(
        (gh_scene_scenario_view){s->scenario_scalar, sizeof(s->scenario_scalar), &s->scenario},
        s->scenario_threads, &pc) &&
    !gh_task_threads_destroy(s->scenario_threads));
  s->scenario_threads = NULL;
  C(!release_stage2_room_init(s) && !s->side_encounter_work.pointer && !s->side_encounter_stage &&
    !s->side_encounter_frontier && !release_stage2_room_init(s));
  C(!gh_scene_at_quit_002c1270(&s->scene_at, &pc) && !gh_room_module_release(&s->module) &&
    !gh_game_title_player_release(&s->title_player) && !gh_game_room_pools_release(&s->pools) &&
    !gh_heap_used(heap) && !gh_heap_destroy(heap));
  free(init);
  free(raw);
  free(s);
  free(elf);
  gh_disc_close(d);
  puts(
      "PASS R702 real REL/EMS/AT Init+idempotence/radius gate+64 scheduled native waits/wave spans+vacant native manager queries/zeroMT/heap0; performance tail covered separately by real replay+FX/audio fixtures");
  return 0;
}
