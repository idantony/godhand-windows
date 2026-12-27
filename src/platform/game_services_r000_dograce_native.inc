/* Original R000 DogRace SetAct callback and pre-wager preparation.
 * Display/IDD allocation remains the true next dependency, not a mock race. */
#include "../core/game_actor_model_material.h"
#include "game_services_r000_dograce_idd.inc"
#include "game_services_r000_dograce_close.inc"
#include "game_services_r000_dograce_bet_first.inc"
#include "game_services_r000_dograce_race.inc"
#include "game_services_r000_dograce_result.inc"
static int room_r000_dog_texture(gh_om_object *o, unsigned lane, uint32_t *pc)
{
  if (lane >= 5 || !o || !o->initialization ||
      gh_om371_registered_owner(&o->initialization->model, NULL) != o) {
    *pc = 0x1b7de8;
    return 1;
  }
  if (lane == 4)
    return 0; /* Original jump-table case4 makes no exchange call. */
  static const unsigned exchange[4] = {1, 2, 3, 0};
  gh_bundle bundle;
  gh_bundle_entry txe = {0};
  if (gh_bundle_open(o->resource.bytes, o->resource.file_extent, &bundle) ||
      gh_bundle_find(&bundle, "TXE", 0, &txe)) {
    *pc = 0x31ccf0;
    return 1;
  }
  uint8_t mapped[16];
  int applied = 0;
  if (gh_actor_texture_exchange_00149ad8(&o->initialization->texture, &txe, exchange[lane], mapped,
                                         &applied)) {
    *pc = 0x149ad8;
    return 1;
  }
  if (applied)
    memcpy(o->view.bytes + 0x2d4, mapped, 16);
  w32(o->view.bytes + 0x254, u32(o->view.bytes + 0x254) | 0x10000000u);
  return 0;
}
static int room_r000_dog_scroll_refresh(gh_game_services *s, uint8_t *bytes, uint32_t *pc)
{
  const gh_room_vector *v;
  if (gh_room_registry_view(&s->pools, 0x754c38, &v)) {
    *pc = 0x2c5420;
    return 1;
  }
  for (uint32_t i = 0; i < v->count; i++) {
    uint32_t handle = u32((uint8_t *)v->allocation.pointer + i * 4);
    void *found = NULL;
    if (gh_room_object_lookup(&s->pools, handle, GH_ROOM_OBJECT_SCROLL_MESH, &s->meshes, &found)) {
      *pc = 0x2c5420;
      return 1;
    }
    gh_scene_mesh_object *mesh = found;
    if (!mesh || !mesh->constructor_complete) {
      *pc = 0x2c5420;
      return 1;
    }
    if (mesh->allocation.pointer != bytes)
      continue;
    if (gh_scene_meshes_root_refresh_00149eb8(&s->meshes, handle, pc)) {
      if (!*pc)
        *pc = 0x149eb8;
      return 1;
    }
    return 0;
  }
  *pc = 0x149eb8;
  return 1;
}
static int room_r000_race_prepare(gh_game_services *s, uint32_t *pc)
{
  gh_r000_dograce_native *r = &s->r000_race;
  uint8_t *p = s->r000_work.pointer;
  if (!r->prepare_stage) {
    if (gh_dograce_rules_from_elf(&r->rules, s->b.boot_elf, s->b.boot_elf_bytes)) {
      *pc = 0x1e97b0;
      return 1;
    }
    if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 1, 1, pc))
      return 1;
    w32(p + 0x54, 0);
    w32(p + 4, 0);
    w32(p + 8, 0);
    w32(p + 0xc, 0);
    w32(p + 0x1b4, 0);
    w32(p + 0x1b8, 0);
    w32(p + 0x1bc, room_r000_clear_count(s) || room_r000_clear_stage(s, 5) ? 2000 : 1000);
    memset(p + 0x19c, 0, 20);
    r->prepare_stage = 1;
  }
  while (r->cursor < 5) {
    unsigned i = r->cursor;
    uint8_t *d = p + 0x5c + i * 64;
    if (!r->dog_stage[i]) {
      if (gh_dograce_choose_001e9880(&r->rules, &s->b.init->random, i, r->row[i])) {
        *pc = 0x31cfe0;
        return 1;
      }
      r->dog_stage[i] = 1;
    }
    if (r->dog_stage[i] == 1) {
      if (gh_om_factory_create_0030fa98(&s->om_factory, &r->create[i], 0x371, 0xffff, &r->dogs[i])) {
        *pc = s->om_factory.frontier ? s->om_factory.frontier : 0x30fa98;
        return 1;
      }
      w32(d, r->dogs[i] ? r->dogs[i]->handle : 0);
      r->dog_stage[i] = 2;
    }
    if (r->dogs[i] && r->dog_stage[i] == 2) {
      if (gh_om_factory_initialize_runtime_371(&s->om_factory, r->dogs[i])) {
        *pc = s->om_factory.frontier ? s->om_factory.frontier : 0x1b1bd0;
        return 1;
      }
      r->dog_stage[i] = 3;
    }
    if (r->dogs[i] && r->dog_stage[i] == 3) {
      if (room_r000_dog_texture(r->dogs[i], i, pc))
        return 1;
      r->dog_stage[i] = 4;
    }
    /* Original failed allocation exits1EE780 before consuming its own draws.
   * Keep lane bytes unmodified in that nullable branch. */
    if (r->dogs[i] && r->dog_stage[i] == 4) {
      d[4] = (uint8_t)i;
      if (gh_dograce_finish_001ee868(&s->b.init->random, r->row[i], d)) {
        *pc = 0x31d050;
        return 1;
      }
      r->dog_stage[i] = 5;
    }
    ++r->cursor;
  }
  if (r->prepare_stage == 1) {
    if (gh_dograce_odds_001e9954(&r->rules, &s->b.init->random, p + 0x5c)) {
      *pc = 0x31cfe0;
      return 1;
    }
    r->prepare_stage = 2;
  }
  /* 1EBF50(0..4,false) only resets two matching named scrolls if BOTH exist. */
  if (r->prepare_stage == 2) {
    for (unsigned i = 0; i < 5; i++) {
      uint8_t *a = s->r000_scroll[5 + i * 2], *b = s->r000_scroll[6 + i * 2];
      if (!a || !b)
        continue;
      w32(a + 0x104, 0);
      w32(b + 0x104, 0);
      if (room_r000_dog_scroll_refresh(s, a, pc) || room_r000_dog_scroll_refresh(s, b, pc))
        return 1;
      w32(p + 0x54, u32(p + 0x54) & ~((1u << (i + 1)) | (1u << (i + 6))));
    }
    r->prepare_stage = 3;
  }
  if (r->prepare_stage == 3) {
    if (room_r000_dograce_id_initialize(s, pc))
      return 1;
    r->prepare_stage = 4;
  }
 if(r->prepare_stage==4){if(room_r000_dograce_camera_ui(s,pc))return 1;r->prepare_stage=5;}
 *pc=0;return 0;
}
static void room_r000_dograce_task(void *context, int32_t argument)
{
  gh_game_services *s = context;
  if (!s || argument != -1)
    return;
  gh_r000_dograce_native *r = &s->r000_race;
  uint32_t pc = 0;
  if (!s->b.work || s->b.work->room || !s->b.init || !s->b.fade || !s->b.display) {
    r->frontier = 0x1e9f68;
    return;
  }
  if (!r->task_stage) {
    if (room_r100_start_soft(s, &r->soft, 0, &pc)) {
      r->frontier = pc ? pc : 0x2c39b0;
      return;
    }
    r->task_stage = 1;
  }
  if (r->task_stage == 1) {
    uint8_t *w = (uint8_t *)s->b.work;
    w32(w + 0x5d8, u32(w + 0x5d8) & ~UINT32_C(0x02000000));
    gh_screen_fade_context fade = {s->b.display->screen_width, s->b.display->gs_y_origin, u32(w + 0x564),
                                   u32(w + 0x5e0)};
    if (gh_screen_fade_start_00307208(s->b.fade, &fade, 0, 10, 0, 0, 0xff000000, 15)) {
      r->frontier = 0x307208;
      return;
    }
    r->task_stage = 2;
  }
  while (r->task_stage == 2) {
    if (gh_screen_fade_status_00307718(s->b.fade) & 4u) {
      r->task_stage = 3;
      break;
    }
    if (gh_task_threads_sleep(s->scenario_threads, 1)) {
      r->frontier = 0x2d5aa0;
      return;
    }
  }
  if (r->task_stage == 3) {
    if (room_r000_race_prepare(s, &pc)) {
      r->frontier = pc;
      return;
    }
    uint8_t *w = (uint8_t *)s->b.work;
    w32(w + 0x5e0, u32(w + 0x5e0) | 0xde200000u);
    r->task_stage = 4;
  }
  while (r->task_stage == 4) {
    if (u32((uint8_t *)s->r000_work.pointer + 0x54) & 1u) {
      r->task_stage=4;
      break;
    }
    if (room_r000_dograce_bet_first(s, &pc)) {
      r->frontier = pc;
      return;
    }
    if (gh_task_threads_sleep(s->scenario_threads, 1)) {
      r->frontier = 0x2d5aa0;
      return;
    }
  }
  if(room_r000_dograce_close_task(s,&pc))r->frontier=pc?pc:0x1e9e40;
}
gh_action_step_status gh_game_services_r000_dograce_action(void *context, uint32_t entry, void *argument,
                                                           uint32_t *pc)
{
  gh_game_services *s = context;
  if (!s || !pc)
    return GH_ACTION_STEP_ARGUMENT;
  *pc = entry;
  if (entry != 0x1e9f18 || !s->b.work || s->b.work->room || !s->module.bound || s->module.room ||
      s->module.move_offset != 0x21d8 || s->r000_init_stage != 15 || !s->r000_hall.constructed ||
      !argument || argument != s->r000_work.pointer || s->r000_hall.bytes != argument ||
      s->r000_hall.size != 0x6280 || s->r000_race.scheduled)
    return GH_ACTION_STEP_UNSUPPORTED;
  uint16_t id;
  memcpy(&id, (uint8_t *)argument + 0x1b0, 2);
  gh_at_native_unit unit;
  if (id || gh_scene_at_find_id_002c3118(&s->scene_at, id, &unit) || !unit.bytes || unit.size < 0x54 ||
      !casino_action_published(&s->action_buttons, entry, argument, 0x18))
    return GH_ACTION_STEP_UNSUPPORTED;
  if (!s->r000_race.area_disabled) {
    if (room_set_area_enabled(s, (uint8_t)id, 0, pc))
      return GH_ACTION_STEP_CALLEE;
    s->r000_race.area_disabled = 1;
  }
  /* 2C3920 is the argument-bearing variant: this typed adapter retains
  * its real DogRace identity in context and inherits Scenario attributes. */
  const gh_scene_scenario_view scene = {s->scenario_scalar, sizeof(s->scenario_scalar), &s->scenario};
  int32_t slot = -1;
  if (gh_scenario_exec_002c3890(scene, s->scenario_threads, -1, room_r000_dograce_task, s, -1, &slot, pc))
    return GH_ACTION_STEP_CALLEE;
  s->r000_race.scheduled = (uint8_t)(slot >= 0);
  *pc = 0;
  return GH_ACTION_STEP_OK;
}
