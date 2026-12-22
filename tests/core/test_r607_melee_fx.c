#define main gh_r203_unused_existing_fixture_main
#include "test_game_enemy_actor.c"
#undef main
#include "r607_melee_fixture.inc"
#define GH_TEST_R607_MELEE 1
#include "r607_landing_fixture.inc"
int main(int argc, char **argv)
{
  C(argc == 2);
  gh_disc *disc;
  C(!gh_disc_open(argv[1], &disc));
  size_t en = (size_t)gh_disc_boot_elf_size(disc), cn;
  uint8_t *elf = malloc(en), *core = load(disc, "etc/core_usa.bin", &cn);
  C(elf && !gh_disc_read_boot_elf(disc, 0, elf, en));
  gh_bundle bundle;
  gh_bundle_entry idd;
  C(!gh_bundle_open(core, cn, &bundle) && !gh_id_find_language_data(&bundle, &idd));
  gh_game_init_state *init = calloc(1, sizeof(*init));
  C(init);
  gh_game_init_state_initialize(init);
  uint8_t bytes[GH_CORE_SAVE_BYTES];
  gh_core_save_view save = {bytes, sizeof(bytes)};
  C(!gh_core_save_system_init(save));
  gh_boot_work work = {.room = 0x100, .phase569 = 2, .canonical_rate574 = 1};
  uint8_t initial_state = 0;
  float initial_rate = 1;
  C(!gh_game_init_002a5b18(init, &work, &initial_state, &initial_rate, save));
  gh_id_state *ids = calloc(1, sizeof(*ids));
  gh_id_runtime *id_runtime;
  gh_game_cockpit *cockpit;
  C(ids && !gh_id_system_init_002acc70(ids, &idd) && !gh_id_runtime_create(ids, 1, &id_runtime) &&
    !gh_id_runtime_set_path_policy(id_runtime, GH_ID_PATH_REFERENCE_NEAREST) &&
    !gh_game_cockpit_create(id_runtime, ids, &init->random, &cockpit) &&
    !gh_game_cockpit_initialize_00140c88(cockpit, save));
  gh_game_math_globals math = {0};
  gh_motion_ik_globals ik = {0};
  gh_enemy_node_names nodes = {0};
  gh_camera_envelope camera = {0};
  uint32_t pc = 0;
  C(!gh_game_math_globals_from_elf(&math, elf, en) &&
    !gh_game_math_static_initialize_003079c8(&math, &work, 1, 0xffff) &&
    !gh_motion_ik_globals_from_elf(&ik, elf, en) && !gh_enemy_node_names_from_elf(&nodes, elf, en) &&
    !gh_game_camera_envelope_from_elf(&camera, elf, en, &pc));
  gh_enemy_actor_bindings parent = {.cockpit = cockpit,
                                    .ik = &ik,
                                    .atan_coeff = camera.atan_coeff,
                                    .node_names = &nodes,
                                    .shapes = {.math = &math, .policy = GH_STATIC_BINARY32_REFERENCE},
                                    .numeric_policy = GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE};
  verify_r607_landing(disc, &parent);
  C(!gh_game_cockpit_destroy(cockpit));
  gh_id_runtime_destroy(id_runtime);
  free(ids);
  free(init);
  free(core);
  free(elf);
  gh_disc_close(disc);
  return 0;
}
