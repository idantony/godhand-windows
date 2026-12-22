#include "../../src/platform/game_services.c"
#define C(x)                                                                                               \
  do {                                                                                                     \
    if (!(x)) {                                                                                            \
      fprintf(stderr, "R501slot line%d %s\n", __LINE__, #x);                                               \
      exit(1);                                                                                             \
    }                                                                                                      \
  } while (0)
static uint8_t *slot_load(gh_disc *disc, size_t *bytes)
{
  size_t i;
  gh_disc_entry entry;
  C(!gh_disc_find(disc, "dll/debugoptimize/r501.rel", &i) && !gh_disc_entry_at(disc, i, &entry));
  *bytes = (size_t)entry.size;
  uint8_t *raw = malloc(*bytes);
  C(raw && !gh_disc_read(disc, i, 0, raw, *bytes));
  return raw;
}
typedef struct {
  gh_game_services *s;
  gh_game_door_bindings door;
  unsigned calls, aux_calls, pose_calls, entry_calls;
} slot_jump_probe;
static gh_door_status slot_aux(void *context, uint32_t address, uint32_t *pc)
{
  slot_jump_probe *p = context;
  C(address == 0x12ac60 || address == 0x12b9f0);
  ++p->aux_calls;
  /* Same genuine null-owner leaves as startup_host's scene_door_player_aux. */
  const size_t offset = address == 0x12ac60 ? 0x690 : 0x6a0;
  C(p->s->title_player.ready && p->s->title_player.view.size >= offset + 4 &&
    !u32(p->s->title_player.view.bytes + offset));
  *pc = 0;
  return GH_DOOR_OK;
}
static gh_door_status slot_same(void *context, const gh_game_door *door, uint32_t address, uint32_t *pc)
{
  slot_jump_probe *p = context;
  if (address == 0x2c4440)
    ++p->pose_calls;
  else if (address == 0x2c4de0)
    ++p->entry_calls;
  else
    C(0);
  return gh_game_services_same_room_door_step(p->s, door, address, pc);
}
static gh_door_status slot_jump(void *context, uint16_t room, const float position[3], float yaw,
                                uint8_t kind, uint32_t flags, uint8_t force, uint32_t *pc)
{
  slot_jump_probe *p = context;
  ++p->calls;
  const gh_door_status status =
      gh_game_door_request_001ffeb8(&p->s->door, &p->door, room, position, yaw, kind, flags, force);
  *pc = status ? p->s->door.frontier : 0;
  return status;
}
static uint8_t *slot_path(gh_disc *disc, const char *name, size_t *bytes)
{
  size_t i;
  gh_disc_entry entry;
  C(!gh_disc_find(disc, name, &i) && !gh_disc_entry_at(disc, i, &entry));
  *bytes = (size_t)entry.size;
  uint8_t *raw = malloc(*bytes);
  C(raw && !gh_disc_read(disc, i, 0, raw, *bytes));
  return raw;
}
static void slot_settlement(gh_disc *disc, const uint8_t *rel, size_t rel_bytes)
{
  C(rel_bytes > 0x2d70);
  /* Pin authored 1818/182C/1830/183C and static retry pose from the real REL. */
  C((u32(rel + 0x1818) & 0xffffu) == 0x7914u && (u32(rel + 0x182c) & 0xffffu) == 0x7900u &&
    (u32(rel + 0x1830) & 0xffffu) == 0x501u && (u32(rel + 0x183c) & 0xffffu) == 1u);
  /* 7900/7910 are zero BSS in the file. Decode their actual2C50 static
  * constructor's LUI/ORI pairs, rather than treating file zeros as pose. */
  const unsigned loads[4] = {0x2c64, 0x2c84, 0x2c94, 0x2cc4};
  uint32_t pose[4];
  for (unsigned i = 0; i < 4; ++i) {
    C((u32(rel + loads[i]) >> 16) == 0x3c01u && (u32(rel + loads[i] + 4) >> 16) == 0x3421u);
    pose[i] = ((u32(rel + loads[i]) & 0xffffu) << 16) | (u32(rel + loads[i] + 4) & 0xffffu);
  }
  const uint32_t position[3] = {pose[0], pose[1], pose[2]};
  const uint32_t yaw = pose[3];
  C(position[0] == 0xc005c28fu && position[1] == 0x3fbeb852u && position[2] == 0x401ae148u &&
    yaw == 0x3e20d97cu);
  gh_game_services *s = calloc(1, sizeof(*s));
  gh_game_init_state *init = malloc(sizeof(*init));
  gh_stage_case1 *stage = calloc(1, sizeof(*stage));
  uint8_t *save = calloc(1, GH_CORE_SAVE_BYTES);
  C(s && init && stage && save);
  gh_game_init_state_initialize(init);
  gh_boot_work work = {.room = 0x501, .canonical_rate574 = 1};
  gh_sound_control sound = {0};
  s->b.work = &work;
  s->b.init = init;
  s->b.stage = stage;
  s->b.sound_control = &sound;
  s->b.save = (gh_core_save_view){save, GH_CORE_SAVE_BYTES};
  C(!gh_core_save_system_init(s->b.save));
  uint8_t selected = 0;
  C(!gh_game_prepare_002a5d40(&s->prepare, s->b.save, 0x501, &selected) &&
    !gh_room_state_select_002bebc8(&s->prepare, 0x501, 0, &s->room_state));
  gh_heap *heap;
  C(!gh_heap_create(32 * 1024 * 1024, &heap));
  size_t room_bytes;
  uint8_t *raw = slot_path(disc, "st5/r501.dat", &room_bytes);
  gh_bundle room;
  C(!gh_bundle_open(raw, room_bytes, &room) &&
    !gh_game_room_pools_initialize_002a5d80(&s->pools, &room, heap));
  int made;
  C(!gh_game_player_construct_00312f00(&s->title_player, &s->pools, &work, &made) && made);
  int16_t hp = 100;
  memcpy(s->title_player.view.bytes + 0x54a, &hp, 2);
  uint8_t control[0x3a0] = {0};
  s->r501_work.pointer = control;
  s->r501_stage = 5;
  C(!gh_game_door_from_disc(&s->door, disc));
  s->r501_ship_task_slot68 = 5;
  /* Success2378 must checkpoint the authored retry pose without teleporting
  * the current player; it must not turn the retained stack word back to0. */
  uint8_t live[12];
  memcpy(live, s->title_player.view.alias_f0, 12);
  uint32_t pc = 0;
  C(!room_r501_first_success_2378(s, &pc) && s->checkpoint.captured && u32(control + 0x340) == 1 &&
    (u32(save + 0x14) & 0x20000000u) && (u32(s->room_state.active + 4) & 0x40000000u));
  C(!memcmp(s->checkpoint.tail.position, position, 12) && s->checkpoint.tail.rotation[1] == yaw &&
    !memcmp(live, s->title_player.view.alias_f0, 12) && s->r501_ship_task_slot68 == 5);
  /* Component starts at the completed reset seam (native reset stage4,
  * move stage5). It tests1818 onward, not enemy-release or soft-end internals. */
  control[0x399] = 1;
  s->r501_move_stage = 5;
  s->r501_revisit_stage = 4;
  w32(control + 0x390, 19);
  gh_game_loop loop = {0};
  gh_screen_fade fade = {0};
  slot_jump_probe probe = {.s = s};
  probe.door =
      (gh_game_door_bindings){.work = &work,
                              .loop = &loop,
                              .scenario = {s->scenario_scalar, sizeof(s->scenario_scalar), &s->scenario},
                              .prepare = &s->prepare,
                              .player = &s->title_player,
                              .fade = &fade,
                              .external = slot_aux,
                              .context = &probe,
                              .same_room = slot_same};
  s->b.begin_event_room_jump = slot_jump;
  s->b.event_room_context = &probe;
  /* Missing real message owner pauses the native Door begin, not the room's
  * commit. Repeating1818 must retain the pose and complete only once. */
  C(room_r501_move(s, &pc) == GH_SCENE_UNSUPPORTED && pc == 0x2aecd0 && u32(control + 0x340) == 1 &&
    u32(control + 0x390) == 19 && s->r501_move_stage == 5 && probe.calls == 1);
  C(s->door.target_room == -1 && s->door.point == 0xff && !s->door.kind && !s->door.flags &&
    s->door.force3a && !memcmp(s->door.position_bits, position, 12) && s->door.yaw_bits == yaw);
  gh_menu_state menu = {0};
  gh_game_scene_ui messages = {.root = &menu, .ready = 1, .active_head = -1};
  probe.door.messages = &messages;
  C(!room_r501_move(s, &pc) && !pc && u32(control + 0x340) == 2 && !u32(control + 0x390) &&
    !s->r501_move_stage && probe.calls == 2 && probe.aux_calls == 2 && !probe.pose_calls &&
    !probe.entry_calls);
  C(loop.game_state[0] != 5 && work.room == 0x501 && s->r501_ship_task_slot68 == 5);
  /* The real same-room gate: exact success request is accepted; copied
  * door, stale controller, and every mismatched request field are denied. */
  C(!gh_game_services_same_room_door_step(s, &s->door, 0x2c4de0, &pc) && !pc);
  gh_game_door copy = s->door;
  C(gh_game_services_same_room_door_step(s, &copy, 0x2c4de0, &pc) == GH_DOOR_UNSUPPORTED);
  s->r501_stage = 4;
  C(gh_game_services_same_room_door_step(s, &s->door, 0x2c4de0, &pc) == GH_DOOR_UNSUPPORTED);
  s->r501_stage = 5;
  w32(control + 0x340, 1);
  C(gh_game_services_same_room_door_step(s, &s->door, 0x2c4de0, &pc) == GH_DOOR_UNSUPPORTED);
  w32(control + 0x340, 2);
  s->door.point = 0;
  C(gh_game_services_same_room_door_step(s, &s->door, 0x2c4de0, &pc) == GH_DOOR_UNSUPPORTED);
  s->door.point = 0xff;
  s->door.kind = 1;
  C(gh_game_services_same_room_door_step(s, &s->door, 0x2c4de0, &pc) == GH_DOOR_UNSUPPORTED);
  s->door.kind = 0;
  s->door.force3a = 0;
  C(gh_game_services_same_room_door_step(s, &s->door, 0x2c4de0, &pc) == GH_DOOR_UNSUPPORTED);
  s->door.force3a = 1;
  s->door.flags = 2;
  C(gh_game_services_same_room_door_step(s, &s->door, 0x2c4de0, &pc) == GH_DOOR_UNSUPPORTED);
  s->door.flags = 0;
  w32(s->scenario_scalar + 0xf4, 0x1234);
  C(gh_game_services_same_room_door_step(s, &s->door, 0x2c4de0, &pc) == GH_DOOR_UNSUPPORTED);
  w32(s->scenario_scalar + 0xf4, 0);
  C(gh_game_services_same_room_door_step(s, &s->door, 0x1234, &pc) == GH_DOOR_UNSUPPORTED);
  /* Pose uses the actual player owner. Missing player motion backing must
  * pause genuine12C418; never call room entry or claim transition complete. */
  C(gh_game_door_step_001ffe10(&s->door, &probe.door) == GH_DOOR_UNSUPPORTED && probe.pose_calls == 1 &&
    !probe.entry_calls && s->same_room_door_pose_stage == 1 && s->door.step_stage == 2);
  C(!memcmp(s->title_player.view.alias_f0, position, 12) &&
    !memcmp(s->title_player.view.bytes + 0x30, position, 12) &&
    u32(s->title_player.view.bytes + 0x104) == yaw && s->door.phase38 == 0 && loop.game_state[0] != 5);
  C(gh_game_door_step_001ffe10(&s->door, &probe.door) == GH_DOOR_UNSUPPORTED && !probe.entry_calls &&
    s->same_room_door_pose_stage == 1 && u32(control + 0x340) == 2);
  C(!gh_game_title_player_release(&s->title_player) && !gh_game_room_pools_release(&s->pools) &&
    !gh_heap_used(heap) && !gh_heap_destroy(heap));
  free(raw);
  free(save);
  free(stage);
  free(init);
  free(s);
}
int main(int argc, char **argv)
{
  C(argc == 2);
  gh_disc *disc;
  C(!gh_disc_open(argv[1], &disc));
  size_t bytes;
  uint8_t *rel = slot_load(disc, &bytes);
  C(bytes > 0x6898);
  /* Pin both the read-before-write and the later full-word increment to
  * the user's original asset, not a fabricated initial-value assertion. */
  C(u32(rel + 0xa84) == 0x8e020068u && u32(rel + 0xa90) == 0x30420001u);
  C(u32(rel + 0x6868) == 0x8e020068u && u32(rel + 0x686c) == 0x24420001u &&
    u32(rel + 0x6878) == 0xae020068u && u32(rel + 0x6894) == 0x8e020068u);
  gh_game_services *s = calloc(1, sizeof(*s));
  C(s);
  /* Same first allocation policy as gh_game_services_create; no QA write. */
  C(!s->r501_ship_task_slot68);
  s->r501_first_ship.offset[2] = 12.5f;
  room_r501_first_ship_target_a84(s);
  C(!s->r501_first_ship.initial_bit && s->r501_first_ship.target_offset[0] == 17 &&
    s->r501_first_ship.target_offset[2] == 12.5f);
  /* Exercise both real stored values directly as controller memory. This
  * fixture uses no private function, environment variable or QA overlay. */
  for (unsigned bit = 0; bit < 2; ++bit) {
    s->r501_ship_task_slot68 = bit;
    room_r501_first_ship_target_a84(s);
    uint32_t bits = (u32(rel + (bit ? 0xaa4 : 0xa94)) & 0xffffu) << 16;
    float target;
    memcpy(&target, &bits, 4);
    C(s->r501_first_ship.target_offset[0] == target);
    C(s->r501_ship_task_slot68 == bit);
  }
  /* Preserve real later writes, including upper bits, across task-state
  * reset and repeated A84 reads. REL686C uses wrapping 32-bit ADDIU. */
  const uint32_t words[] = {2, 3, 5, 6, 0x80000000u, UINT32_MAX};
  for (unsigned i = 0; i < sizeof(words) / sizeof(*words); ++i) {
    s->r501_ship_task_slot68 = words[i];
    memset(&s->r501_first_ship, 0, sizeof(s->r501_first_ship));
    room_r501_first_ship_target_a84(s);
    room_r501_first_ship_target_a84(s);
    C(s->r501_ship_task_slot68 == words[i] && s->r501_first_ship.initial_bit == (words[i] & 1u));
    s->r501_ship_task_slot68 += 1u; /* Original REL6878 store. */
    room_r501_first_ship_target_a84(s);
    C(s->r501_ship_task_slot68 == words[i] + 1u &&
      s->r501_first_ship.initial_bit == ((words[i] + 1u) & 1u));
  }
  slot_settlement(disc, rel, bytes);
  free(s);
  free(rel);
  gh_disc_close(disc);
  puts(
      "PASS R501 original A84 retained native slot, explicit initial0, stored parity0/1 and full-word later writes");
  return 0;
}
