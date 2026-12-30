#include "game_camera_envelope.h"
#include "frame_state.h"
#include "om325_r200_cue_fixture.inc"
static void om325_test_put(uint8_t *p, uint32_t value)
{
  memcpy(p, &value, 4);
}
static void om325_test_sh(uint8_t *p, uint16_t value)
{
  memcpy(p, &value, 2);
}
static unsigned om325_test_h(const uint8_t *p)
{
  return p[0] | (unsigned)p[1] << 8;
}
typedef struct {
  gh_actor_model *model;
  uint64_t collision;
  unsigned effects, sounds, collisions;
} om325_probe;
static gh_object_step_status om325_effect(void *raw, const gh_actor_model *model,
                                          const uint32_t position[3], uint32_t yaw, uint32_t *pc)
{
  om325_probe *probe = raw;
  gh_effect_create_call call = {0};
  C(model == probe->model && model->root.alias_f0 && !memcmp(position, model->root.alias_f0, 12) && !yaw);
  C(!gh_effect_create_om30a_break_begin_0018c580(&call, position) && call.active && !call.request.bank &&
    call.request.index == 7 && call.request.mode == -1 && call.request.selector == -1 &&
    call.configuration_positioned);
  if (++probe->effects == 1) {
    *pc = 0x306838;
    return GH_OBJSTEP_CALLEE;
  }
  *pc = 0;
  return GH_OBJSTEP_OK;
}
static gh_actor_motion_status om325_sound(void *raw, const gh_motion_sound_request *request,
                                          uint32_t *handle, uint32_t *pc)
{
  om325_probe *probe = raw;
  C(request->model == probe->model && request->actor->bytes == probe->model->root.bytes &&
    request->bank == 2 && request->program == 0 && !request->part && !request->other_actor &&
    !request->sequence_owner);
  *handle = 0;
  if (++probe->sounds == 1) {
    *pc = 0x2cba48;
    return GH_ACTOR_MOTION_CALLEE;
  }
  *pc = 0;
  return GH_ACTOR_MOTION_OK;
}
static gh_object_step_status om325_collision(void *raw, uint64_t key, uint32_t *pc)
{
  om325_probe *probe = raw;
  C(key == probe->collision);
  if (++probe->collisions == 1) {
    *pc = 0x1331b8;
    return GH_OBJSTEP_CALLEE;
  }
  *pc = 0;
  return GH_OBJSTEP_OK;
}
static gh_object_step_status om325_remove_sound(void *raw, gh_actor_model *model, uint32_t *pc)
{
  C(model == ((om325_probe *)raw)->model);
  *pc = 0;
  return GH_OBJSTEP_OK;
}
static void check_r200_om325_break(gh_disc *disc, const uint8_t *elf, size_t elf_size, int device)
{
  /* Verify the producer's actual ABI arguments, not a guessed SEQ/program. */
  C(om325_cue_elf_word(elf, elf_size, 0x199580) == 0x24050002u &&
    om325_cue_elf_word(elf, elf_size, 0x199584) == 0x0000302du &&
    om325_cue_elf_word(elf, elf_size, 0x199590) == (0x0c000000u | (0x2cba48u >> 2)));
  const unsigned room_id = 0x200, kind = 0x325;
  char path[32];
  snprintf(path, sizeof(path), "st%u/r%03x.dat", room_id >> 8, room_id);
  size_t rn;
  uint8_t *raw = load(disc, path, &rn);
  gh_bundle room;
  gh_bundle_entry oms;
  C(!gh_bundle_open(raw, rn, &room) && !gh_bundle_find(&room, "OMS", 0, &oms));
  gh_om_scene_placements placement = {0};
  int original = 0;
  C(gh_om_scene_bind_001c3cb8(&placement, &oms, &original) == GH_PLACE_UNSUPPORTED);
  gh_game_prepare prepare = {0};
  uint8_t state = 0;
  gh_room_state room_state;
  C(!gh_game_prepare_002a5d40(&prepare, (gh_core_save_view){0}, room_id, &state) &&
    !gh_room_state_select_002bebc8(&prepare, room_id, 0, &room_state));
  gh_heap *heap;
  gh_room_pools pools = {0};
  C(!gh_heap_create(32 * 1024 * 1024, &heap) &&
    !gh_game_room_pools_initialize_002a5d80(&pools, &room, heap));
  gh_stage_slots gs = {0}, rs = {0};
  gh_game_objects *global, *local;
  C(!gh_game_objects_create(&gs, 0, &global) && !gh_game_objects_create(&rs, 1, &local) &&
    !gh_stage_slots_reset(&gs, NULL) && !gh_stage_slots_reset(&rs, NULL));
  char object_path[32];
  snprintf(object_path, sizeof(object_path), "om/om%02x.dat", kind & 255);
  size_t file_size;
  uint8_t *file = load(disc, object_path, &file_size);
  int added;
  C(!gh_game_objects_add_pinned_001fece0(global, kind, file, file_size, &added) && added &&
    !gh_game_objects_set_file_extent(global, kind, file, file_size));
  gh_boot_work work = {0};
  work.room = (int16_t)room_id;
  work.canonical_rate574 = 1;
  gh_game_math_globals math = {0};
  C(!gh_game_math_globals_from_elf(&math, elf, elf_size) &&
    !gh_game_math_static_initialize_003079c8(&math, &work, 1, 0xffff));
  gh_collision_pairs pairs = {0};
  C(!gh_collision_pairs_construct_002b8ae0(&pairs, heap) &&
    !gh_collision_pairs_initialize_002b8b50(&pairs));
  gh_game_init_state *hitstate = malloc(sizeof(*hitstate));
  C(hitstate);
  gh_game_init_state_initialize(hitstate);
  uint32_t frontier = 0;
  C(!gh_hitarea_objects_construct_001fde00(hitstate, &frontier) &&
    !gh_game_object_pool_reset_001fdea8(hitstate) && !gh_game_enemy_reset_00290230(hitstate));
  gh_hitarea_shape_bindings shapes = {&pairs, &math, GH_STATIC_BINARY32_REFERENCE};
  uint8_t player_bytes[GH_TITLE_PLAYER_BYTES] = {0};
  gh_title_player_view player;
  C(!gh_title_player_construct_00107e40(player_bytes, sizeof(player_bytes), &player));
  gh_game_pl_camera camera = {0};
  C(!gh_game_camera_construct_pl_00139bc8(&camera, &hitstate->camera, GH_CAMERA_NATIVE_BINARY32_REFERENCE));
  hitstate->active_camera = &hitstate->camera;
  gh_object_opacity_environment env = {hitstate, &camera, &player, 1};
  gh_game_scene_tables tables = {0};
  C(!gh_scene_actors_0012e670(&tables, &room));
  gh_scene_dynamic_owner dynamic = {0};
  C(!gh_scene_dynamic_bind(&dynamic, &tables, heap));
  gh_game_collision_solids solids = {0};
  gh_game_collision_solids_reset_00134690(&solids);
  gh_om_door_shared shared = {0};
  C(!gh_om_door_shared_from_elf(&shared, elf, elf_size));
  uint32_t fog = 0x123456;
  uint8_t serial = 0;
  gh_om_initializer_bindings init = {.work = &work,
                                     .packet_heap = heap,
                                     .fog_rgb = &fog,
                                     .init = hitstate,
                                     .shapes = &shapes,
                                     .dynamic = &dynamic,
                                     .door_shared = &shared,
                                     .solids = &solids,
                                     .elf = elf,
                                     .elf_bytes = elf_size};
  gh_object_resource_bindings resources = {0};
  gh_om_factory_bindings b = {.pools = &pools,
                              .work = &work,
                              .room_state = &room_state,
                              .objects = global,
                              .room_objects = local,
                              .factory_serial = &serial,
                              .initializer = &init,
                              .resources = &resources};
  gh_om_factory factory = {0};
  C(!gh_om_factory_bind(&factory, &b, 1));

  gh_om_placement_record row;
  C(!gh_om_scene_record_at(&placement, 2, &row) && row.type == kind);
  C(!gh_om_factory_create_record(&factory, &row, &original) && original && factory.count == 1);
  gh_om_object *object = factory.objects;
  gh_om309_state *owner = (gh_om309_state *)object->initialization;
  gh_actor_model *model = &owner->common.model;
  uint8_t *p = object->view.bytes;
  C(owner->stage == 5 && object->view.size == 0x9c0 && model->part_count == 9 &&
    owner->segments == p + 0x660 && om325_test_h(p + 0x54a) == 1);
  /* Bounded seam after the original one-HP prop Take chooses state2. */
  om325_test_sh(p + 0x54a, 0);
  om325_test_put(p + 0x2f4, 2);
  om325_test_put(p + 0x5b0, w(p + 0x5b0) | 1u);
  C(w(p + 0x560) == 0xffff && gh_om325_break_factory(model) == &factory);
  if (device)
    check_om325_r200_cue(disc, model);
  const gh_object_view resource = object->resource;
  const unsigned parts = model->part_count;
  for (unsigned bad = 0; bad < 5; bad++) {
    if (!bad)
      object->resource.source.generation++;
    if (bad == 1)
      model->part_count = 10;
    if (bad == 2)
      model->native_identity = NULL;
    if (bad == 3)
      p[0x2b4] = 8;
    if (bad == 4)
      om325_test_put(p + 0x214, 0x4237e8);
    C(!gh_om325_break_factory(model));
    object->resource = resource;
    model->part_count = parts;
    model->native_identity = model;
    p[0x2b4] = (uint8_t)parts;
    om325_test_put(p + 0x214, 0x4250f0);
  }
  gh_camera_envelope envelope = {0};
  C(!gh_game_camera_envelope_from_elf(&envelope, elf, elf_size, &frontier));
  om325_test_put(hitstate->enemies + 0x548, 0x3f800000);
  gh_game_mt_seed_0030f2b0(&hitstate->random, 123);
  gh_game_mt expected = hitstate->random;
  uint32_t ignored;
  for (unsigned i = 0; i < 6 * (parts - 1); i++)
    C(!gh_game_mt_next_0030f348(&expected, &ignored));
  om325_probe probe = {.model = model, .collision = (uint64_t)w(p + 0x544) << 32 | w(p + 0x540)};
  gh_om_frame_runtime runtime = {.init = hitstate,
                                 .canonical_rate = &work.canonical_rate574,
                                 .fragment_atan_coeff = envelope.atan_coeff,
                                 .solids = &solids,
                                 .break_effect = om325_effect,
                                 .break_sound = om325_sound,
                                 .break_collision = om325_collision,
                                 .remove_sound = om325_remove_sound,
                                 .context = &probe};
  gh_om_frame_state frame = {0};
  C(!gh_om_frame_bind_runtime(&frame, &runtime) && !gh_om_frame_bind_environment(&frame, &env));
  gh_object_move_request request = {
      .handle = object->handle, .original_entry = 0x199290, .actor = object->view};
  C(gh_om_frame_move(&frame, &factory, &request, &work, GH_STATIC_BINARY32_REFERENCE, &frontier) ==
        GH_OBJSTEP_CALLEE &&
    frontier == 0x306838 && probe.effects == 1 && !frame.special_phase);
  C(gh_om_frame_move(&frame, &factory, &request, &work, GH_STATIC_BINARY32_REFERENCE, &frontier) ==
        GH_OBJSTEP_CALLEE &&
    frontier == 0x2cba48 && probe.effects == 2 && probe.sounds == 1 && frame.special_phase == 1);
  C(gh_om_frame_move(&frame, &factory, &request, &work, GH_STATIC_BINARY32_REFERENCE, &frontier) ==
        GH_OBJSTEP_CALLEE &&
    frontier == 0x1331b8 && probe.effects == 2 && probe.sounds == 2 && probe.collisions == 1 &&
    frame.special_phase == 4 && !memcmp(&expected, &hitstate->random, sizeof(expected)));
  C(!gh_om_frame_move(&frame, &factory, &request, &work, GH_STATIC_BINARY32_REFERENCE, &frontier) &&
    frame.complete && p[0x2f5] == 1 && om325_test_h(p + 0x654) == 29 && probe.collisions == 2);
  for (unsigned i = 1; i < parts; i++)
    C(p[0x660 + i * 0x60 + 0x54] == 1 && w(p + 0x660 + i * 0x60 + 0x58) == 0xbca3d70a &&
      (w(model->parts[i].bytes + 0x154) & 0x18) == 0x18);
  unsigned frames = 0;
  while (p[0x2f4] == 2 && frames++ < 50) {
    C(!gh_om_frame_next_call(&frame) &&
      !gh_om_frame_move(&frame, &factory, &request, &work, GH_STATIC_BINARY32_REFERENCE, &frontier) &&
      frame.complete && !memcmp(&expected, &hitstate->random, sizeof(expected)) && probe.effects == 2 &&
      probe.sounds == 2 && probe.collisions == 2);
  }
  C(frames == 45 && p[0x2f4] == 3 && !p[0x2f5] && !p[0x2f6] && !p[0x2f7]);
  C(!gh_om_frame_next_call(&frame) &&
    !gh_om_frame_move(&frame, &factory, &request, &work, GH_STATIC_BINARY32_REFERENCE, &frontier) &&
    frame.complete);
  om325_test_put(p + 0x250, w(p + 0x250) | 0xa0000002u);
  gh_collision_scroll_mutation scroll = {0};
  gh_om300_retire_bindings retire = {
      .factory = &factory, .tables = &tables, .scroll = &scroll, .solids = &solids};
  gh_om300_full_retirement retired = {0};
  C(!gh_om_retire_0030f8b0(&retired, &retire, object->handle) && retired.stage == 5 &&
    !object->registered && !object->view.bytes);
  C(!gh_om_factory_release_retired(&factory) && !gh_collision_scroll_mutation_release(&scroll) &&
    !gh_scene_dynamic_release(&dynamic) && !gh_scene_actors_reset_0012e800(&tables));
  C(!gh_game_object_pool_release_001fdfa8(hitstate, &frontier) && !gh_collision_pairs_release(&pairs));
  free(hitstate);
  gh_game_objects_destroy(local);
  gh_game_objects_destroy(global);
  C(!gh_game_room_pools_release(&pools) && !gh_heap_used(heap) && !gh_heap_destroy(heap));
  free(file);
  free(raw);
  puts(
      "PASS actualR200 OM325: typed owner/source negatives, paused effect/sound/collision, 48MT split,30+15fade, native manager retirement");
}
