#include "game_actor_motion_r203_shield48.h"
static gh_effects_frame_globals r20348_fx_globals;
static uint32_t r20348_fx_clock(void *opaque)
{
  return ++*(uint32_t *)opaque;
}
typedef struct {
  int allow;
  const gh_effect_release_bindings *release;
} r20348_release_probe;
static gh_actor_motion_status r20348_release(void *opaque, const gh_title_player_view *a, int32_t kind,
                                             uint32_t mode, uint32_t *pc)
{
  r20348_release_probe *p = opaque;
  if (!p->allow) {
    *pc = 0x306200;
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  return r203_combat_local_release((void *)p->release, a, kind, mode, pc);
}
static gh_actor_motion_status r20348_sequence_sound(void *unused, const gh_motion_sound_request *r,
                                                    uint32_t *h, uint32_t *pc)
{
  (void)unused;
  gh_sequence_sound_proof proof = {0};
  *h = *pc = 0;
  C(gh_actor_motion_sequence_sound_proof(r, &proof));
  return GH_ACTOR_MOTION_OK;
}
static void verify_r203_shield48(gh_disc *disc, gh_enemy_ems *owner, const gh_enemy_actor_bindings *b,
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
      for (unsigned scenario = 0; scenario < 5; scenario++) {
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
        const unsigned wanted = scenario < 2 ? scenario + 1 : scenario - 1, far = scenario >= 2,
                       row = wanted == 1   ? 0x1188
                             : wanted == 2 ? 0x11a8
                                           : 0x1194;
        unsigned seed = 0, choice = 0;
        gh_game_mt expected;
        uint32_t draw;
        do {
          gh_game_mt_seed_0030f2b0(&expected, ++seed);
          C(!gh_game_mt_next_0030f348(&expected, &draw));
          choice = (draw & 1u) ? 1u : 2u;
          if (far) {
            C(!gh_game_mt_next_0030f348(&expected, &draw));
            if (draw & 1u)
              choice = 3;
          }
        } while (choice != wanted);
        gh_game_mt_seed_0030f2b0(&b->entry.init->random, seed);
        put(p + 0x2f4, 0x4800);
        put(p + 0x618, far ? 0x41800000u : 0x40800000u);
        r20348_release_probe pause = {.release = &release};
        m->b.effect = r20348_release;
        m->b.context = &pause;
        p[0x570] = p[0x571] = 0;
        put(p + 0x574, 2);
        gh_enemy202_move move = {.stage = 10,
                                 .pending_ai_pc = 0x233dd8,
                                 .player_aux_698_known = 1,
                                 .targets = {.pools = b->entry.pools,
                                             .actors = b->actors,
                                             .player = player,
                                             .elf = elf,
                                             .elf_bytes = elf_size,
                                             .init = b->entry.init}};
        C(!gh_enemy202_move_bind_impact(&move, &impact) && !gh_enemy202_move_bind_navigation(&move, nav) &&
          !gh_enemy202_move_bind_scene_jump(&move, areas, room) &&
          !gh_enemy202_move_bind_opacity(&move, opacity) &&
          !gh_enemy204_move_bind_springs(&move, &cloth, &pivot));
        const gh_actor_motion_status paused = gh_enemy202_move_00208be0(&move, e, player, elf, elf_size);
        C(paused == GH_ACTOR_MOTION_UNSUPPORTED && move.frontier == 0x306200 &&
          move.substate67_stage == 211 && move.substate67_phase == wanted &&
          move.reaction_resource_offset == row &&
          !memcmp(&expected, &b->entry.init->random, sizeof(expected)));
        pause.allow = 1;
        unsigned frames = 0, box_samples = 0;
        for (; frames < 100 && p[0x2f5] == 0x48; frames++) {
          const gh_actor_motion_status z = gh_enemy202_move_00208be0(&move, e, player, elf, elf_size);
          if (z)
            fprintf(stderr, "shield48 choice%u hot%u mirror%u frame%u e%d pc%X sub%u state%X\n", wanted,
                    hot, mirror, frames, z, move.frontier, move.substate67_stage, word(p + 0x2f4));
          C(!z && move.original_returned && gh_r203_shield48_pair(m) == row);
          /* Inspect the real Give box after native Move consumed an authored hit interval.
           * 443FF0[14] -> 2618A0/2618C8; [15] -> 261920. No synthetic Area call. */
          if (p[0x2f5] == 0x48 && (word(p + 0x3ac) & 3u)) {
            const unsigned params = (word(p + 0x3ac) & 2u) ? 0x1884 : 0x1870;
            const unsigned profile = word(p + params);
            C(profile == (wanted == 2 ? 0x14u : 0x15u));
            gh_hitarea_object *give = &e->hitareas.units[4];
            const uint8_t *node = NULL;
            gh_collision_pair_shape box = {0};
            C(e->hitareas.created[4] && !give->fallback && !gh_hitarea_node_at(give, 0, &node, &box) &&
              word(box.record + 0xe0) == 4);
            const float size14[3] = {.5f, 2.0f, 2.0f}, size15[3] = {2.5f, .5f, 2.5f};
            float scale;
            memcpy(&scale, p + 0x114, sizeof(scale));
            C(isfinite(scale) && scale != 0);
            volatile float reciprocal = 1.0f / scale;
            volatile float high = reciprocal * .5f;
            const float offset[3] = {0, profile == 0x14 ? 0 : high, profile == 0x14 ? 1.5f : 2.0f};
            C(!memcmp(box.record + 0x130, offset, sizeof(offset)) &&
              !memcmp(box.record + 0x1f0, profile == 0x14 ? size14 : size15, sizeof(size14)));
            box_samples++;
          }
          if (!frames) {
            C(m->sequence_offset == word(m->b.resource + row + (hot ? 8 : 4)) && m->blend_frames == 10 &&
              m->flags == 2u * mirror && m->original_call.release_previous && m->original_call.complete &&
              word(p + 0x1870) == (wanted == 2 ? 0x14u : 0x15u) &&
              word(p + 0x1874) == (wanted == 2 ? 20u : 30u) &&
              word(p + 0x1878) == (wanted == 2 ? 0x3eu : 0x45u));
            C(word(left->weapon->object.view.bytes + 0x2f4) == (0x600u |
                                                                ((wanted == 1   ? 6u
                                                                  : wanted == 2 ? 14u
                                                                                : 12u)
                                                                 << 16) |
                                                                (hot ? 0x01000000u : 0)));
            const unsigned timer = hot ? (wanted == 2 ? 40u : 25u) : (wanted == 2 ? 30u : 18u);
            C(word(p + 0x5f0) == timer - 1);
          }
          move = (gh_enemy202_move){.stage = 10,
                                    .pending_ai_pc = 0x233dd8,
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
        C(frames < 100 && p[0x2f5] != 0x48 && box_samples > 0);
      }
  /* Drain the real actor91/92 batches before rolling its fixture state back. */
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
  if (!r20348_fx_globals.initialized)
    C(!gh_effects_frame_globals_from_elf(&r20348_fx_globals, elf, elf_size));
  const gh_effects_frame_globals saved_globals = r20348_fx_globals;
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
    if (tag != 0x00910058u && tag != 0x00920058u)
      continue;
    gh_esp_create_call child = {0};
    C(!gh_esp_create_begin_00300e30(&child, i, emitter.serial));
    const gh_esp_create_bindings create = {.storage = release,
                                           .random = &b->entry.init->random,
                                           .work = b->entry.work,
                                           .policy = GH_STATIC_BINARY32_REFERENCE,
                                           .globals = &r20348_fx_globals,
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
    types |= 1u << view.type;
  }
  C(made == 8 && (types & ((1u << 0) | (1u << 9) | (1u << 0x12) | (1u << 0x1a))) ==
                     ((1u << 0) | (1u << 9) | (1u << 0x12) | (1u << 0x1a)));
  C(!gh_game_effect_release_00306200(&release, &e->entry.object.view, 0, 2, &fxpc, &released));

  gh_effects_frame_bindings update = {.storage = release,
                                      .work = b->entry.work,
                                      .init = b->entry.init,
                                      .current_player = player,
                                      .globals = &r20348_fx_globals,
                                      .profile = &profile,
                                      .clock = r20348_fx_clock,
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
  r20348_fx_globals = saved_globals;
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
      "PASS R20348 threeoriginalbranches,near/far1/2MT+releasepause,sameC1resume,rank1/5+mirrors,profile14/15,fullMove+goto");
}
