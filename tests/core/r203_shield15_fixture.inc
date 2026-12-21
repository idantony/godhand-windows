#include "game_actor_motion_r203_shield15.h"
static gh_effects_frame_globals r20315_fx_globals;
static uint32_t r20315_fx_clock(void *opaque)
{
  return ++*(uint32_t *)opaque;
}
static void verify_r203_shield15(gh_disc *disc, gh_enemy_ems *owner, const gh_enemy_actor_bindings *b,
                                 const gh_bundle *room, gh_scene_nearcheck *nav, gh_scene_at_manager *areas,
                                 const gh_object_opacity_environment *opacity, gh_title_player_view *player,
                                 const void *elf, size_t elf_size, r203_tail_audio *audio,
                                 gh_sound_scene *scene, gh_enemy_se_banks *banks)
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
  for (unsigned hot = 0; hot < 2; hot++)
    for (unsigned mirror = 0; mirror < 2; mirror++)
      for (unsigned order = 0; order < 3; order++)
        for (unsigned first_zero = 0; first_zero < 2; first_zero++) {
          const unsigned wanted = order == 2 ? 0 : order + 1, row = 0x114c + 12 * wanted;
          memcpy(p, saved, root->view.size);
          *m = old;
          p[0x17c3] = (uint8_t)mirror;
          put(p + 0x2f4, 0x5700);
          const unsigned score = hot ? 4000 : 0;
          b->entry.save.bytes[0x1c] = (uint8_t)score;
          b->entry.save.bytes[0x1d] = (uint8_t)(score >> 8);
          m->b.sound = r20348_sequence_sound;
          m->b.sound_context = NULL;
          m->b.effect = r203_combat_local_release;
          m->b.context = (void *)&release;
          gh_actor_motion_call prior = {0};
          C(!gh_actor_motion_call_open_parameters_002a8578(&prior, m, &m->b, word(m->b.resource + 0x1550),
                                                           word(m->b.resource + 0x1554), 0, 0, 0, 1) &&
            !gh_actor_motion_call_step_002a8578(&prior));
          unsigned seed = 0, first = 0, choice = 0;
          gh_game_mt expected;
          uint32_t draw;
          do {
            gh_game_mt_seed_0030f2b0(&expected, ++seed);
            C(!gh_game_mt_next_0030f348(&expected, &draw));
            first = (draw & 3u) == 0;
            C(!gh_game_mt_next_0030f348(&expected, &draw));
            choice = draw % 3u;
          } while (choice != wanted || first != first_zero);
          gh_game_mt_seed_0030f2b0(&b->entry.init->random, seed);
          put(p + 0x2f4, 0x1500);
          put(p + 0x618, 0x40800000u);
          C(!word(p + 0x6f0) && gh_registered_equipment_owner(&e->entry, left, 0x366));
          r20348_release_probe pause = {.release = &release};
          m->b.effect = r20348_release;
          m->b.context = &pause;
          p[0x570] = p[0x571] = 0;
          put(p + 0x574, 2);
          gh_enemy202_move move = {.stage = 10,
                                   .pending_ai_pc = 0x21a538,
                                   .player_aux_698_known = 1,
                                   .targets = {.pools = b->entry.pools,
                                               .actors = b->actors,
                                               .player = player,
                                               .elf = elf,
                                               .elf_bytes = elf_size,
                                               .init = b->entry.init}};
          C(!gh_enemy202_move_bind_impact(&move, &impact) &&
            !gh_enemy202_move_bind_navigation(&move, nav) &&
            !gh_enemy202_move_bind_scene_jump(&move, areas, room) &&
            !gh_enemy202_move_bind_opacity(&move, opacity) &&
            !gh_enemy204_move_bind_springs(&move, &cloth, &pivot));
          const gh_actor_motion_status paused = gh_enemy202_move_00208be0(&move, e, player, elf, elf_size);
          C(paused == GH_ACTOR_MOTION_UNSUPPORTED && move.frontier == 0x306200 &&
            move.substate67_stage == 161 && move.reaction_resource_offset == row &&
            !memcmp(&expected, &b->entry.init->random, sizeof(expected)));
          pause.allow = 1;
          unsigned frames = 0, hits = 0;
          for (; frames < 110 && p[0x2f5] == 0x15; frames++) {
            const gh_actor_motion_status z = gh_enemy202_move_00208be0(&move, e, player, elf, elf_size);
            if (z)
              fprintf(stderr, "shield15 choice%u hot%u mirror%u frame%u e%d pc%X sub%u state%X\n", wanted,
                      hot, mirror, frames, z, move.frontier, move.substate67_stage, word(p + 0x2f4));
            C(!z && move.original_returned && gh_r203_shield15_pair(m) == row);
            if (!frames)
              C(m->sequence_offset == word(m->b.resource + row + (hot ? 8 : 4)) && m->blend_frames == 10 &&
                m->flags == 2u * mirror && m->original_call.release_previous && m->original_call.complete &&
                word(p + 0x5f4) == 1 && word(p + 0x5f0) == (hot ? 49u : 36u));
            const unsigned flags = word(p + 0x3ac) & 3u;
            hits |= flags;
            if (!m->original_call.complete)
              C(0);
            if (p[0x2f5] != 0x15 || !p[0x2f6])
              break;
            C(!word(p + 0x1870) && word(p + 0x1874) == (flags & 2 ? 20u : 15u) &&
              word(p + 0x1878) == (flags & 2 ? 0x37u : 0x3du) && word(p + 0x187c) == 0xffffffffu &&
              !(word(p + 0x1880) & 0xffffu));
            move = (gh_enemy202_move){.stage = 10,
                                      .pending_ai_pc = 0x21a538,
                                      .player_aux_698_known = 1,
                                      .targets = {.pools = b->entry.pools,
                                                  .actors = b->actors,
                                                  .player = player,
                                                  .elf = elf,
                                                  .elf_bytes = elf_size,
                                                  .init = b->entry.init}};
            C(!gh_enemy202_move_bind_impact(&move, &impact) &&
              !gh_enemy202_move_bind_navigation(&move, nav) &&
              !gh_enemy202_move_bind_scene_jump(&move, areas, room) &&
              !gh_enemy202_move_bind_opacity(&move, opacity) &&
              !gh_enemy204_move_bind_springs(&move, &cloth, &pivot));
          }
          C(frames < 110 && hits == 3 && (p[0x2f5] != 0x15 || !p[0x2f6]));
        }
  /* Drain the real actor66 batches before rolling its fixture state back. */
  unsigned released = 0;
  uint32_t fxpc = 0;
  gh_game_pl_camera camera = {0};
  gh_game_camera *prior_camera = b->entry.init->active_camera;
  C(!gh_game_camera_construct_pl_00139bc8(&camera, &b->entry.init->camera,
                                          GH_CAMERA_NATIVE_BINARY32_REFERENCE));
  b->entry.init->active_camera = camera.identity;
  float target[3], from[3];
  memcpy(target, e->entry.object.view.alias_f0, 12);
  memcpy(from, target, 12);
  from[1] += 2;
  from[2] += 5;
  memcpy(camera.fields + 0x200, from, 12);
  memcpy(camera.fields + 0x210, target, 12);
  gh_display_state display = {0};
  gh_game_scene_aux profile = {0};
  uint32_t clock = 0;
  if (!r20315_fx_globals.initialized)
    C(!gh_effects_frame_globals_from_elf(&r20315_fx_globals, elf, elf_size));
  const gh_effects_frame_globals saved_globals = r20315_fx_globals;
  C(!gh_display_state_from_elf(&display, elf, elf_size) &&
    !gh_display_static_initialize_002a48a8(&display, 1, 0xffff));
  const gh_camera_projection_display screen = {&display.screen_width, &display.screen_height_bits,
                                               &display.pixel_aspect_bits, &display.initialized,
                                               GH_CAMERA_NATIVE_BINARY32_REFERENCE};
  C(!gh_game_camera_project_00138740(&camera, &screen, &fxpc));
  C(!gh_effect_create_bind_trail_pools(isolated, b->entry.pools));
  unsigned made = 0, types = 0;
  for (unsigned i = 0; i < 256; i++) {
    gh_effect_emitter_view emitter = {0};
    if (gh_effect_create_emitter_at(isolated, i, &emitter) || !emitter.actor ||
        emitter.actor->bytes != e->entry.object.view.bytes || (word(emitter.payload + 0x114) & 0x40000000u))
      continue;
    const uint32_t tag = word(emitter.payload + 0x18c);
    if (tag != 0x00660058u)
      continue;
    gh_esp_create_call child = {0};
    C(!gh_esp_create_begin_00300e30(&child, i, emitter.serial));
    const gh_esp_create_bindings create = {.storage = release,
                                           .random = &b->entry.init->random,
                                           .work = b->entry.work,
                                           .policy = GH_STATIC_BINARY32_REFERENCE,
                                           .globals = &r20315_fx_globals,
                                           .camera = &camera,
                                           .active_camera = b->entry.init->active_camera,
                                           .actors = b->actors,
                                           .atan_coeff = b->atan_coeff};
    const gh_effect_status z = gh_game_esp_create_00300e30(&child, &create);
    if (z)
      fprintf(stderr, "shield48 ESP%u create e%d pc%X\n", emitter.record.bytes[0x133], z, child.frontier);
    C(!z && child.complete);
    gh_effect_esp_view view = {0};
    C(!gh_effect_create_esp_at(isolated, child.slot, &view) && view.initialized &&
      gh_effect_attack_esp_is_bound(isolated, &view));
    made++;
    types |= view.type == 0x12 ? 1u : view.type == 0x20 ? 2u : 0;
  }
  C(made == 4 && types == 3);
  C(!gh_game_effect_release_00306200(&release, &e->entry.object.view, 0, 2, &fxpc, &released));

  gh_effects_frame_bindings update = {.storage = release,
                                      .work = b->entry.work,
                                      .init = b->entry.init,
                                      .current_player = player,
                                      .globals = &r20315_fx_globals,
                                      .profile = &profile,
                                      .clock = r20315_fx_clock,
                                      .clock_context = &clock,
                                      .atan_coeff = b->atan_coeff,
                                      .policy = GH_STATIC_BINARY32_REFERENCE,
                                      .actors = b->actors,
                                      .camera = &camera,
                                      .display = &display};
  int refs = 1;
  for (unsigned age = 0; age < 180 && refs; age++) {
    gh_game_effects_frame frame = {0};
    const gh_effect_status z = gh_game_effects_frame_update_0030f228(&frame, &update);
    if (z)
      fprintf(stderr, "shield48 drain age%u e%d pc%X\n", age, z, frame.frontier);
    C(!z);
    C(!gh_effect_create_actor_has_live_refs(isolated, &e->entry.object.view, &refs));
  }
  C(!refs);
  b->entry.init->active_camera = prior_camera;
  r20315_fx_globals = saved_globals;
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
  puts(
      "PASS R20315 typed366 twoMT despiteNULLraw6F0,allthreeC1s/rank1/5/mirrors/releasepause,timedGive3D/37,real66 ESP12/20 Init+mode2 drain");
}
