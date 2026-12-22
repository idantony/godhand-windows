#include "game_actor_motion_r203_shield_step.h"
static void verify_r203_shield_step(gh_disc *disc, gh_enemy_ems *owner, const gh_enemy_actor_bindings *b,
                                    const gh_bundle *room, gh_scene_nearcheck *nav,
                                    gh_scene_at_manager *areas,
                                    const gh_object_opacity_environment *opacity,
                                    gh_title_player_view *player, const void *elf, size_t elf_size,
                                    r203_tail_audio *audio, gh_sound_scene *scene, gh_enemy_se_banks *banks)
{
  (void)audio;
  gh_game_title_player *root = NULL;
  uint32_t handle = 0;
  gh_enemy_ems_live live = {0};
  C(!gh_enemy_manager_get_00290868(b->entry.init, 2, &root) && root &&
    !gh_enemy_ems_handle_for_actor(owner, root, &handle) && !gh_enemy_ems_live_at(owner, handle, &live) &&
    live.enemy202);
  gh_enemy_actor *e = live.enemy202;
  gh_actor_motion *m = &e->motion.motion;
  uint8_t *p = root->view.bytes;
  uint8_t *saved = malloc(root->view.size);
  C(saved);
  memcpy(saved, p, root->view.size);
  const gh_actor_motion old = *m;
  const gh_game_mt saved_mt = b->entry.init->random;
  const gh_bundle_entry old_seh = scene->seh;
  scene->seh = (gh_bundle_entry){0};
  gh_enemy_se_banks *old_banks = e->entry.b.banks;
  e->entry.b.banks = banks;
  const gh_enemy_weapon_init *left = gh_enemy_timers_held_weapon(&e->timers);
  C(left && left->weapon);
  const uint32_t shield_state = word(left->weapon->object.view.bytes + 0x2f4);
  float player_xyz[3];
  memcpy(player_xyz, player->alias_f0, 12);
  memcpy(player->alias_f0, (const float[3]){400, 0, 400}, 12);
  size_t core_size = 0;
  uint8_t *core = load(disc, "etc/core.dat", &core_size), *esp = calloc(1, 0x100180),
          *emitters = calloc(1, 0x26060);
  gh_game_effects *isolated = calloc(1, sizeof(*isolated));
  C(core && esp && emitters && isolated &&
    !gh_game_effects_initialize_00305a68(isolated, esp, 0x100180, emitters, 0x26060, core, core_size,
                                         room) &&
    !gh_effect_create_bind_trail_pools(isolated, b->entry.pools));
  const gh_effect_release_bindings release = {
      isolated, esp, emitters, 0x100180, 0x26060, gh_effect_create_actor_match, isolated};
  const gh_effect_create_bindings impact = {.storage = release,
                                            .work = b->entry.work,
                                            .random = &b->entry.init->random,
                                            .model = m->b.model,
                                            .atan_coeff = b->atan_coeff};
  gh_cloth_templates templates = {0};
  gh_cloth_runtime_globals globals = {0};
  gh_player_shared_vector pivot = {0};
  C(!gh_cloth_templates_from_elf(&templates, elf, elf_size) &&
    !gh_cloth_templates_initialize_00100fb8(&templates, 1, 0xffff) &&
    !gh_cloth_runtime_from_elf(&globals, elf, elf_size) &&
    !gh_cloth_runtime_initialize_00107de0(&globals, 1, 0xffff) &&
    !gh_player_shared_vector_from_elf(&pivot, elf, elf_size));
  const gh_cloth_step_bindings cloth = {.templates = &templates,
                                        .globals = &globals,
                                        .random = &b->entry.init->random,
                                        .actors = b->actors,
                                        .matrix_policy = GH_STATIC_BINARY32_REFERENCE,
                                        .random_policy = GH_FRAME_CHOP_REFERENCE};
  const uint16_t old_heat = (uint16_t)word(b->entry.save.bytes + 0x1c);
  for (unsigned mirror = 0; mirror < 2; mirror++)
    for (unsigned variant = 0; variant < 3; variant++) {
      memcpy(p, saved, root->view.size);
      *m = old;
      p[0x17c3] = (uint8_t)mirror;
      put(p + 0x2f4, 0x5700);
      m->b.sound = r20348_sequence_sound;
      m->b.sound_context = NULL;
      m->b.effect = r203_combat_local_release;
      m->b.context = (void *)&release;
      gh_actor_motion_call prior = {0};
      C(!gh_actor_motion_call_open_parameters_002a8578(&prior, m, &m->b, word(m->b.resource + 0x1550),
                                                       word(m->b.resource + 0x1554), 0, 0, 0, 1) &&
        !gh_actor_motion_call_step_002a8578(&prior));
      gh_game_mt_seed_0030f2b0(&b->entry.init->random, 18);
      gh_game_mt expected = b->entry.init->random;
      uint32_t draw = 0;
      if (variant == 2)
        C(!gh_game_mt_next_0030f348(&expected, &draw));
      const unsigned row = 0x10e4 + 8 * ((variant == 2 ? (draw & 1u) : variant) ^ mirror);
      put(p + 0x2f4, 0x900u | (variant << 24));
      put(p + 0x618, 0x40800000u);
      C(!word(p + 0x6ec) && gh_registered_equipment_owner(&e->entry, left, 0x366));
      r20348_release_probe pause = {.release = &release};
      m->b.effect = r20348_release;
      m->b.context = &pause;
      p[0x570] = p[0x571] = 0;
      put(p + 0x574, 2);
      gh_enemy202_move held = {.stage = 10, .pending_ai_pc = 0x2147d0};
      const gh_actor_motion_status stopped = gh_enemy202_move_00208be0(&held, e, player, elf, elf_size);
      C(stopped == GH_ACTOR_MOTION_UNSUPPORTED && held.frontier == 0x306200 &&
        held.substate67_stage == 103 && held.reaction_resource_offset == row &&
        !memcmp(&expected, &b->entry.init->random, sizeof(expected)));
      pause.allow = 1;
      unsigned frames = 0;
      for (; frames < 120 && p[0x2f5] == 9; frames++) {
        gh_enemy202_move move = {.stage = 10,
                                 .pending_ai_pc = 0x2147d0,
                                 .player_aux_698_known = 1,
                                 .targets = {.pools = b->entry.pools,
                                             .actors = b->actors,
                                             .player = player,
                                             .elf = elf,
                                             .elf_bytes = elf_size,
                                             .init = b->entry.init}};
        if (!frames) {
          move.substate67_stage = held.substate67_stage;
          move.substate67_motion = held.substate67_motion;
          move.reaction_resource_offset = held.reaction_resource_offset;
        }
        C(!gh_enemy202_move_bind_impact(&move, &impact) && !gh_enemy202_move_bind_navigation(&move, nav) &&
          !gh_enemy202_move_bind_scene_jump(&move, areas, room) &&
          !gh_enemy202_move_bind_opacity(&move, opacity) &&
          !gh_enemy204_move_bind_springs(&move, &cloth, &pivot));
        const gh_actor_motion_status z = gh_enemy202_move_00208be0(&move, e, player, elf, elf_size);
        if (z)
          fprintf(stderr, "shieldstep variant%u mirror%u frame%u e%d pc%X sub%u state%X\n", variant, mirror,
                  frames, z, move.frontier, move.substate67_stage, word(p + 0x2f4));
        C(!z && move.original_returned && gh_r203_shield_step_pair(m) == row);
        if (!frames) {
          C(m->flags == 2 * mirror && m->blend_frames == 10 && m->original_call.release_previous);
          C(!gh_r203_shield_step_parameters(&m->b, m->motion.offset, m->sequence_offset, 0, 10,
                                            (uint16_t)(m->flags ^ 2u)) &&
            !gh_r203_shield_step_parameters(&m->b, m->motion.offset, m->sequence_offset, 0, 5, m->flags));
        }
        if (p[0x2f5] != 9 || !p[0x2f6] || (variant == 2 && p[0x436] == 1))
          break;
      }
      C(frames < 120 && (p[0x2f5] != 9 || !p[0x2f6] || (variant == 2 && p[0x436] == 1)));
    }
  C(!gh_effect_create_begin_native_shutdown(isolated));
  gh_effect_create_forget_on_owner_destroy(isolated);
  free(isolated);
  free(esp);
  free(emitters);
  free(core);
  memcpy(p, saved, root->view.size);
  *m = old;
  free(saved);
  put(left->weapon->object.view.bytes + 0x2f4, shield_state);
  memcpy(player->alias_f0, player_xyz, 12);
  scene->seh = old_seh;
  e->entry.b.banks = old_banks;
  b->entry.init->random = saved_mt;
  b->entry.save.bytes[0x1c] = (uint8_t)old_heat;
  b->entry.save.bytes[0x1d] = (uint8_t)(old_heat >> 8);
  puts("PASS R203shieldstep emptyright6EC+typedleft366,10E4/10EC,direction/mirror/random,fullC1andchooser");
}
