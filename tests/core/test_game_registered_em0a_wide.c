#include "game_player_frame.h"
#include "game_hitarea_frame.h"
#include "enemy_se_banks.h"
#include "game_enemy_ems.h"
#include "game_enemy_retire.h"
#include "game_enemy_other_move.h"
#include "game_effect_release.h"
#include "game_effects_frame.h"
#include "game_esp_create.h"
#include "game_room_death_dispatch.h"
#include "game_enemy_route_graph.h"
#include "game_enemy_request.h"
#include "game_enemy_move.h"
#include "game_actor_sequence.h"
#include <time.h>
#include <math.h>
#include "game_camera_envelope.h"
#include "game_world_light.h"
#include "game_ray_static.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
static uint64_t hash(const uint8_t*p,size_t n){uint64_t h=UINT64_C(14695981039346656037);for(size_t i=0;i<n;i++)h=(h^p[i])*UINT64_C(1099511628211);return h;}
static uint32_t word(const uint8_t *p)
{
 uint32_t result;memcpy(&result,p,4);return result;
}
static void put(uint8_t *p,uint32_t n){memcpy(p,&n,4);}

static gh_actor_motion_status record_cue(void *context,const gh_motion_sound_request *request,uint32_t *handle,uint32_t *pc)
{C(request&&request->model&&request->actor);unsigned *count=context;*handle=++*count;*pc=0;return GH_ACTOR_MOTION_OK;}
#include "registered_em0a_charge_fixture.inc"
static int verify_case(const char *iso, unsigned dependency, unsigned mirror)
{
  gh_disc *disc;
  C(!gh_disc_open(iso, &disc));
  size_t roomBytes, emBytes, coreBytes;
  uint8_t *roomData = load(disc, "st1/r100.dat", &roomBytes), *emData = load(disc, "em/em02.dat", &emBytes),
          *coreData = load(disc, "etc/core_usa.bin", &coreBytes);
  size_t elfBytes = (size_t)gh_disc_boot_elf_size(disc);
  uint8_t *elf = malloc(elfBytes);
  C(elf && !gh_disc_read_boot_elf(disc, 0, elf, elfBytes));
  uint64_t roomHash = hash(roomData, roomBytes), emHash = hash(emData, emBytes),
           coreHash = hash(coreData, coreBytes);
  gh_bundle roomBundle, coreBundle;
  C(!gh_bundle_open(roomData, roomBytes, &roomBundle) && !gh_bundle_open(coreData, coreBytes, &coreBundle));
  gh_bundle_entry idd, ems;
  C(!gh_id_find_language_data(&coreBundle, &idd) && !gh_bundle_find(&roomBundle, "EMS", 0, &ems));
  gh_heap *heap;
  C(!gh_heap_create(64 * 1024 * 1024, &heap));
  gh_room_pools pools = {0};
  C(!gh_game_room_pools_initialize_002a5d80(&pools, &roomBundle, heap));
  gh_game_init_state *init = calloc(1, sizeof(*init));
  C(init);
  gh_game_init_state_initialize(init);
  uint32_t frontier;
  C(!gh_hitarea_objects_construct_001fde00(init, &frontier));
  gh_boot_work work = {0};
  work.room = 0x100;
  work.phase569 = 2;
  uint32_t seDisabled = 0x20000000;
  memcpy((uint8_t *)&work + 0x5e4, &seDisabled, 4);
  uint8_t saveBytes[GH_CORE_SAVE_BYTES];
  gh_core_save_view save = {saveBytes, sizeof(saveBytes)};
  C(!gh_core_save_system_init(save));
  uint8_t state = 0;
  float rate = 1;
  C(!gh_game_init_002a5b18(init, &work, &state, &rate, save));
  rate = 1;
  gh_id_state *ids = calloc(1, sizeof(*ids));
  C(ids && !gh_id_system_init_002acc70(ids, &idd));
  gh_id_runtime *runtime;
  C(!gh_id_runtime_create(ids, 1, &runtime) &&
    !gh_id_runtime_set_path_policy(runtime, GH_ID_PATH_REFERENCE_NEAREST));
  gh_game_cockpit *cockpit;
  C(!gh_game_cockpit_create(runtime, ids, &init->random, &cockpit) &&
    !gh_game_cockpit_initialize_00140c88(cockpit, save));
  gh_game_math_globals math = {0};
  C(!gh_game_math_globals_from_elf(&math, elf, elfBytes) &&
    !gh_game_math_static_initialize_003079c8(&math, &work, 1, 0xffff));
  gh_motion_ik_globals ik = {0};
  C(!gh_motion_ik_globals_from_elf(&ik, elf, elfBytes));
  gh_camera_envelope camera = {0};
  C(!gh_game_camera_envelope_from_elf(&camera, elf, elfBytes, &frontier));
  gh_enemy_node_names names = {0};
  C(!gh_enemy_node_names_from_elf(&names, elf, elfBytes));
  gh_game_world_light light = {0};
  C(!gh_game_world_light_construct_002d6d80(&light) &&
    !gh_game_world_light_initialize_with_heap_002d6f40(&light, &roomBundle, heap));
  gh_collision_scroll_mutation scroll = {0};
  gh_game_scene_tables actors = {0};
  C(!gh_scene_actors_0012e670(&actors, &roomBundle));
  gh_collision_pairs pairs = {0};
  C(!gh_collision_pairs_construct_002b8ae0(&pairs, heap) &&
    !gh_collision_pairs_initialize_002b8b50(&pairs));
  gh_game_collision_solids solids = {0};
  gh_game_collision_solids_reset_00134690(&solids);
  gh_stage_slots globalSlots = {0}, roomSlots = {0};
  gh_game_objects *global, *objects;
  C(!gh_game_objects_create(&globalSlots, 0, &global) && !gh_game_objects_create(&roomSlots, 1, &objects) &&
    !gh_stage_slots_reset(&globalSlots, heap) && !gh_stage_slots_reset(&roomSlots, heap));
  int added;
  C(!gh_game_objects_add_pinned_001fece0(objects, 0x202, emData, emBytes, &added) && added &&
    !gh_game_objects_set_file_extent(objects, 0x202, emData, emBytes));
  gh_game_prepare prepare = {0};
  uint8_t gameState = 0;
  C(!gh_game_prepare_002a5d40(&prepare, save, work.room, &gameState));
  gh_room_state room;
  C(!gh_room_state_select_002bebc8(&prepare, work.room, 0, &room));
  gh_em_scene_placements em = {0};
  int loaded;
  C(!gh_em_scene_load_native_00294b98(&em, &room, &ems, &work, 0, GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
                                      &loaded) &&
    loaded);
  uint8_t scenario = 0, serial = 255;
  gh_enemy_actor_bindings b = {.entry = {.init = init,
                                         .pools = &pools,
                                         .global_objects = global,
                                         .room_objects = objects,
                                         .work = &work,
                                         .room_heap = heap,
                                         .packet_heap = heap,
                                         .fog_rgb = light.scalar + 4,
                                         .save = save,
                                         .scenario14 = &scenario,
                                         .factory_serial = &serial,
                                         .policy = GH_STATIC_BINARY32_REFERENCE},
                               .cockpit = cockpit,
                               .ik = &ik,
                               .actors = &actors,
                               .atan_coeff = camera.atan_coeff,
                               .canonical_rate = &rate,
                               .solids = &solids,
                               .default_heap = heap,
                               .node_names = &names,
                               .shapes = {&pairs, &math, GH_STATIC_BINARY32_REFERENCE},
                               .numeric_policy = GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
                               .weapon_scroll = &scroll};
  b.entry.boot_elf = elf;
  b.entry.boot_elf_bytes = elfBytes;

  C(!fesetround(FE_TOWARDZERO));
  unsigned physical = 0;
  while (physical < room.active[8] &&
         room.active[12 + physical * 24 + 0x13] != (dependency == 0x203 ? 19 : 0))
    physical++;
  C(physical < room.active[8]);
  uint8_t *row = room.active + 12 + physical * 24;
  put(row + 8, word(row + 8) & 0x7fffffffu);
  fprintf(stderr, "R100_ROW physical%u kind%u dep%u appearance%u dead%u\n", physical, row[0x12] + 0x200,
          row[0x11] + 0x200, row[0x10], row[0x14]);
  gh_enemy_request request;
  int spawn;
  int16_t savedHP;
  C(!gh_enemy_request_from_room_00294ca0(&room, physical, GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE, &request,
                                         &spawn, &savedHP, &frontier));
  C(spawn && request.object_kind == 0x202 && request.dependency_kind == dependency &&
    request.entry_number == (dependency == 0x203 ? 19 : 0) &&
    request.appearance == (dependency == 0x203 ? 0 : 3));
  gh_enemy_actor *enemy = calloc(1, sizeof(*enemy));
  gh_game_title_player *actor = NULL;
  C(enemy);
  gh_actor_motion_status entered = gh_enemy_actor_enter_002905d0(enemy, &b, &request, 0, 0, &actor);
  fprintf(stderr, "R100_WIDE_ENTRY status%d frontier%08X stage%u\n", entered, enemy->frontier,
          enemy->stage);
  C(!entered && actor && enemy->stage == 13);
  gh_actor_model *model = &enemy->entry.initialize.model.model;
  uint8_t *raw = actor->view.bytes;
  C(gh_enemy_entry_model_is_registered(model) && word(raw + 0x564) == dependency);

  gh_game_title_player player = {0};
  uint8_t player_bytes[0x1980] = {0};
  player.view = (gh_title_player_view){
      .bytes = player_bytes, .size = sizeof(player_bytes), .alias_f0 = player_bytes + 0xf0};
  memcpy(player.view.alias_f0, (float[4]){0, 0, 20, 1}, 16);
  put(player_bytes + 0x5a8, 0x3f800000);
  gh_game_pl_camera plcam = {0};
  C(!gh_game_camera_construct_pl_00139bc8(&plcam, &init->camera, GH_CAMERA_NATIVE_BINARY32_REFERENCE));
  init->active_camera = plcam.identity;
  memcpy(plcam.fields + 0x200, (float[3]){0, 0, 20}, 12);
  memcpy(plcam.fields + 0x210, (float[3]){0, 1, 0}, 12);
  gh_object_opacity_environment opacity = {
      .init = init, .camera = &plcam, .current_player = &player.view, .player_binding_known = 1};
  const gh_actor_motion_bindings original = enemy->motion.motion.b;
  unsigned cues = 0;
  enemy->motion.motion.b.sound = record_cue;
  enemy->motion.motion.b.sound_context = &cues;
  put(raw + 0x2f4, 0x4500);
  raw[0x17c3] = 0;
  put(raw + 0x6ec, 0);
  put(raw + 0x738, 0);
  put(raw + 0x16c0, 0);
  put(raw + 0x1734, 0);
  put(raw + 0x17cc, 0);
  put(raw + 0x618, 0x3fa00000);
  for (unsigned bad = 0; bad < (dependency == 0x203 ? 14u : 13u); bad++) {
    gh_actor_motion_bindings good = enemy->motion.motion.b;
    gh_actor_model clone = *model;
    gh_object_view resource = enemy->entry.resource;
    gh_boot_work other = work;
    gh_game_title_player *published = init->enemy_actors[enemy->entry.slot];
    if (bad == 0)
      enemy->motion.motion.b.model = &clone;
    if (bad == 1)
      enemy->motion.motion.b.resource++;
    if (bad == 2)
      enemy->motion.motion.b.work = &other;
    if (bad == 3)
      enemy->entry.resource.file_extent_known = 0;
    if (bad == 4)
      enemy->entry.resource.size = 0x8f8;
    if (bad == 5)
      init->enemy_actors[enemy->entry.slot] = NULL;
    if (bad == 6)
      raw[0x2f7] = 1;
    if (bad == 7)
      raw[0x17c3] = 1;
    if (bad == 8)
      raw[0x2f6] = 2;
    if (bad == 9)
      put(raw + 0x6ec, 1);
    if (bad == 10)
      enemy->motion.motion.b.resource_bytes--;
    gh_enemy_request good_request = enemy->entry.request;
    if (bad == 11)
      enemy->entry.request.dependency_kind = 0x201;
    if (bad == 12)
      put(raw + 0x564, 0x201);
    const uint16_t saved_heat = (uint16_t)word(saveBytes + 0x1c);
    if (bad == 13)
      memcpy(saveBytes + 0x1c, &(uint16_t){32767}, 2);
    gh_game_mt before = init->random;
    uint32_t state = word(raw + 0x2f4), flags = word(raw + 0x16d4);
    gh_enemy202_move rejected = {.stage = 10, .pending_ai_pc = 0x232500};
    gh_actor_motion_status status =
        gh_enemy202_move_00208be0(&rejected, enemy, &player.view, elf, elfBytes);
    C(status && rejected.frontier == 0x232500 && !rejected.substate67_motion.active &&
      word(raw + 0x2f4) == state && word(raw + 0x16d4) == flags &&
      !memcmp(&before, &init->random, sizeof(before)));
    C(gh_enemy202_move_00208be0(&rejected, enemy, &player.view, elf, elfBytes) == status &&
      rejected.frontier == 0x232500 && !rejected.substate67_motion.active && word(raw + 0x2f4) == state &&
      word(raw + 0x16d4) == flags && !memcmp(&before, &init->random, sizeof(before)));
    printf("REJECT registered wide fault%u pc%08X unchanged-state-MT\n", bad, rejected.frontier);
    enemy->entry.request = good_request;
    put(raw + 0x564, dependency);
    memcpy(saveBytes + 0x1c, &saved_heat, 2);
    enemy->motion.motion.b = good;
    enemy->entry.resource = resource;
    init->enemy_actors[enemy->entry.slot] = published;
    put(raw + 0x2f4, 0x4500);
    raw[0x17c3] = 0;
    put(raw + 0x6ec, 0);
  }
  gh_game_mt before = init->random;
  gh_enemy202_move move = {.stage = 10, .pending_ai_pc = 0x232500, .player_aux_698_known = 1};
  C(!gh_enemy202_move_bind_opacity(&move, &opacity));
  gh_actor_motion_status status = gh_enemy202_move_00208be0(&move, enemy, &player.view, elf, elfBytes);
  fprintf(stderr, "WIDE_OPEN status%d pc%08X state%08X stage%u row%X motion%zX seq%zX\n", status,
          move.frontier, word(raw + 0x2f4), move.substate67_stage, move.reaction_resource_offset,
          move.substate67_motion.motion_offset, move.substate67_motion.candidate_offset);
  C(!status && move.original_returned && raw[0x2f6] == 1 && move.substate67_motion.complete);
  const unsigned authored_row = dependency == 0x203 ? 0x6f4 : 0x8f0;
  C(move.reaction_resource_offset == authored_row &&
    move.substate67_motion.motion_offset == word(emData + authored_row) &&
    move.substate67_motion.candidate_offset == word(emData + authored_row + 4) &&
    move.substate67_motion.blend_frames == 10);
  C(word(raw + 0x1870) == (dependency == 0x203 ? 2 : 0x29) && word(raw + 0x1874) == 20 &&
    word(raw + 0x1878) == (dependency == 0x203 ? 0x37 : 0x42) &&
    word(raw + 0x187c) == (dependency == 0x203 ? UINT32_MAX : 0) &&
    (word(raw + 0x1880) & 0xffffu) == (dependency == 0x203 ? 0 : 0xf6) &&
    !memcmp(&before, &init->random, sizeof(before)));
  unsigned frames = 0, attack_frames = 0;
  while (frames++ < 150 && (word(raw + 0x2f4) & 0xffffu) == 0x4500) {
    C(!gh_frame_counter_advance(&work));
    move = (gh_enemy202_move){.stage = 10, .pending_ai_pc = 0x232500, .player_aux_698_known = 1};
    C(!gh_enemy202_move_bind_opacity(&move, &opacity));
    status = gh_enemy202_move_00208be0(&move, enemy, &player.view, elf, elfBytes);
    if (status)
      break;
    if (raw[0x3ac] & 3u) {
      const gh_hitarea_object *give = &enemy->hitareas.units[4];
      const uint8_t *record;
      gh_collision_pair_shape shape;
      C(!gh_hitarea_node_at(give, 0, &record, &shape) && (word(shape.record) & 2u));
      C(word(give->bytes + 0x4c) == 20 &&
        (word(give->bytes + 0x44) >> 16) == (dependency == 0x203 ? 0x37 : 0x42) &&
        word(give->bytes + 0x40) == (dependency == 0x203 ? UINT32_MAX : 0) &&
        (word(give->bytes + 0x44) & 0xffffu) == (dependency == 0x203 ? 0 : 0xf6));
      ++attack_frames;
    }
  }
  fprintf(stderr, "WIDE_END frames%u status%d pc%08X state%08X cues%u\n", frames, status, move.frontier,
          word(raw + 0x2f4), cues);
  C(!status && !word(raw + 0x2f4) && attack_frames && !memcmp(&before, &init->random, sizeof(before)));
  if (dependency == 0x20a)
    C(frames == 51 && cues == 2);
  else
    C(frames == 64 && cues == 4);
  printf("WIDE_PUBLICATION dependency%X frames%u authored_attack_frames%u MT%u\n", dependency, frames,
         attack_frames, init->random.index);
  if (dependency == 0x20a) {
    size_t effect_core_bytes;
    uint8_t *effect_core = load(disc, "etc/core.dat", &effect_core_bytes);
    check_registered_em0a_charge(enemy, &player.view, &opacity, &plcam, heap, &roomBundle, effect_core,
                                 effect_core_bytes, elf, elfBytes, mirror);
    free(effect_core);
  }
  enemy->motion.motion.b = original;
  C(!gh_enemy_actor_shutdown_native(enemy));
  free(enemy);
  C(!gh_collision_pairs_sweep_002ba250(&pairs, &frontier) &&
    !gh_collision_pairs_sweep_002ba250(&pairs, &frontier));
  C(!fesetround(FE_TONEAREST));
  C(!gh_collision_scroll_mutation_release(&scroll));
  gh_scene_ray_triangle_state_release(&actors);
  C(!gh_game_object_pool_release_001fdfa8(init, &frontier) && !gh_collision_pairs_release(&pairs));
  C(!gh_game_cockpit_destroy(cockpit));
  gh_id_runtime_destroy(runtime);
  free(ids);
  gh_game_objects_destroy(objects);
  gh_game_objects_destroy(global);
  C(!gh_game_world_light_release_presets(&light) && !gh_game_room_pools_release(&pools) &&
    !gh_heap_used(heap) && !gh_heap_destroy(heap));
  C(roomHash == hash(roomData, roomBytes) && emHash == hash(emData, emBytes) &&
    coreHash == hash(coreData, coreBytes));
  free(init);
  free(elf);
  free(coreData);
  free(emData);
  free(roomData);
  gh_disc_close(disc);
  printf(
      "PASS actual registered dependency%X state45: complete authored motion, published Give, natural idle, owner boundaries\n",
      dependency);
  return 0;
}
int main(int argc, char **argv)
{
  C(argc == 2);
  for (unsigned side = 0; side < 2; ++side)
    C(!verify_case(argv[1], 0x20a, side));
  return verify_case(argv[1], 0x203, 0);
}
