#include "game_actor_motion_em42_hold.h"
#include "game_effects_frame.h"
#include "game_actor_motion_step.h"
static uint32_t r607_melee_clock(void *opaque)
{
  return (*(uint32_t *)opaque)++;
}
static void verify_r607_melee_fx(gh_enemy_ems *owner, const gh_enemy_actor_bindings *b,
                                 const gh_effect_release_bindings *storage, const void *elf,
                                 size_t elf_bytes, gh_disc *disc, gh_effects_frame_globals *globals)
{
  gh_game_effects *effects = storage->effects;
  C(!gh_effect_create_bind_trail_pools(effects, b->entry.pools));
  gh_game_title_player *body = NULL;
  uint32_t handle = 0;
  gh_enemy_ems_live live = {0};
  C(!gh_enemy_manager_get_00290868(b->entry.init, 0, &body) && body &&
    !gh_enemy_ems_handle_for_actor(owner, body, &handle) && !gh_enemy_ems_live_at(owner, handle, &live) &&
    live.enemy202);
  gh_enemy_actor *a = live.enemy202;
  uint8_t *p = body->view.bytes;
  gh_actor_motion *m = &a->motion.motion;
  const uint8_t *r = a->entry.resource.bytes;
  gh_game_title_player player = {0};
  int present = 0;
  C(!gh_game_player_construct_00312f00(&player, b->entry.pools, b->entry.work, &present) && present);
  gh_game_scene_aux profile = {0};
  uint32_t clock = 0, pc = 0;
  C(!gh_effects_frame_globals_from_elf(globals, elf, elf_bytes));
  gh_game_pl_camera camera = {0};
  gh_game_camera *previous = b->entry.init->active_camera;
  C(!gh_game_camera_construct_pl_00139bc8(&camera, &b->entry.init->camera,
                                          GH_CAMERA_NATIVE_BINARY32_REFERENCE));
  b->entry.init->active_camera = camera.identity;
  gh_display_state display = {0};
  C(!gh_display_state_from_elf(&display, elf, elf_bytes) &&
    !gh_display_static_initialize_002a48a8(&display, 1, 0xffff));
  const gh_camera_projection_display screen = {&display.screen_width, &display.screen_height_bits,
                                               &display.pixel_aspect_bits, &display.initialized,
                                               GH_CAMERA_NATIVE_BINARY32_REFERENCE};
  C(!gh_game_camera_project_00138740(&camera, &screen, &pc));
  gh_effects_frame_bindings fb = {.storage = *storage,
                                  .work = b->entry.work,
                                  .init = b->entry.init,
                                  .current_player = &player.view,
                                  .globals = globals,
                                  .profile = &profile,
                                  .clock = r607_melee_clock,
                                  .clock_context = &clock,
                                  .atan_coeff = b->atan_coeff,
                                  .policy = GH_STATIC_BINARY32_REFERENCE,
                                  .actors = b->actors,
                                  .camera = &camera,
                                  .display = &display};
  gh_actor_motion_bindings motion = m->b;
  motion.effect = stage2_release_weapon_effect;
  motion.context = (void *)storage;
  size_t pl_bytes = 0;
  uint8_t *pl = load(disc, "pl/pl00.dat", &pl_bytes);
  gh_bundle pl_bundle;
  gh_bundle_entry md, tm;
  C(!gh_bundle_open(pl, pl_bytes, &pl_bundle) && !gh_bundle_find(&pl_bundle, "MD", 0, &md) &&
    !gh_bundle_find(&pl_bundle, "TM3", 0, &tm));
  gh_actor_model pl_model = {0};
  int original = 0;
  C(!gh_actor_model_bind_packet_inputs(&pl_model, b->entry.packet_heap, b->entry.fog_rgb) &&
    !gh_actor_model_initialize_00149738(&pl_model, &player.view, b->entry.work, b->entry.pools, &md, &tm, 0,
                                        0, GH_STATIC_BINARY32_REFERENCE, &original) &&
    original);
  /* Standalone C1 fixture supplies the same PL00 class/rates normally written by its factory/init. */
  put(player.view.bytes + 0x2fc, 0x01000000u);
  gh_actor_motion lent = {0};
  gh_actor_motion_bindings mb = motion;
  mb.model = &pl_model;
  mb.resource = a->entry.resource.bytes;
  mb.resource_bytes = a->entry.resource.size;
  mb.borrowed_resource_owner = live.model;
  mb.borrowed_resource_entry = &a->entry;
  mb.borrowed_resource_pools = b->entry.pools;
  mb.borrowed_resource_handle = a->entry.handle;
  for (unsigned phase = 0; phase < 2; phase++) {
    uint8_t *pp = player.view.bytes;
    const unsigned row = phase ? 0x36e8 : 0x36d8, member = phase ? 0x5a : 0x59, count = phase ? 6 : 8;
    put(pp + 0x3a8, 0x3f800000u);
    put(pp + 0x34c, 0x3f800000u);
    put(pp + 0x5a8, 0x3f800000u);
    put(pp + 0x2f4, 0x1901u | ((phase ? 2u : 0u) << 16));
    gh_actor_motion_call call = {0};
    if (!phase)
      C(!gh_actor_motion_begin_initial_00157568(&lent, &mb, word(r + row), word(r + row + 4)));
    gh_actor_motion_status opened = gh_actor_motion_call_open_parameters_002a8578(
                               &call, &lent, &mb, word(r + row), word(r + row + 4), 0, 0, 0, 1),
                           stepped = opened ? opened : gh_actor_motion_call_step_002a8578(&call);
    if (opened || stepped)
      fprintf(stderr, "hold C1 phase%u open%d step%d pc%X stage%u detail%u\n", phase, opened, stepped,
              call.frontier, call.stage, lent.detail);
    C(!opened && !stepped && call.complete);
    pp[0x2f6] = phase ? 3 : 1;
    int ended = 0;
    C(!gh_actor_motion_step_00157c18(&lent, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc));
    if (!gh_effect_r607_player_hold_record(&pl_model, &player.view))
      fprintf(
          stderr,
          "hold proof phase%u state%X queue%X/%X/%X count%u gate%u stage%u time%g win%g call%u/%u flags%u candidate%zX seq%zX mo%p/%p resource%zu/%zu\n",
          phase, word(pp + 0x2f4), word(pp + 0x3b0), word(pp + 0x3b4), word(pp + 0x3b8), pp[0x3ae],
          lent.sequence_effect_gate, lent.sequence_stage, lent.sequence_time, lent.sequence_window,
          lent.original_call.complete, lent.original_call.release_previous, lent.original_call.flags,
          lent.original_call.candidate_offset, lent.sequence_offset, (void *)pl_model.motion_owner,
          (void *)&lent, lent.original_call.resource_bytes, a->entry.resource.size);
    if (!gh_effect_r607_player_hold_record(&pl_model, &player.view))
      fprintf(stderr, "owner kind%X vt%X/%X ready%u native%u parts%u lender%u mwork%u resource%u\n",
              word(pp + 0x2fc), word(pp + 0x214), player.view.original_vtable214, pl_model.ready,
              pl_model.native_identity == &pl_model, pl_model.parts_ready,
              gh_em42_lender(&a->entry, b->entry.work), lent.b.work == b->entry.work, lent.b.resource == r);
    C(gh_effect_r607_player_hold_record(&pl_model, &player.view));
    gh_effect_create_request req = {.index = member, .actor = &player.view, .mode = 0, .selector = -1};
    gh_effect_create_call create = {0};
    const size_t candidate = lent.original_call.candidate_offset;
    lent.original_call.candidate_offset++;
    C(gh_effect_create_r607_player_hold_0014fb48(&create, &req, word(pp + 0x114), &pl_model) ==
          GH_EFFECT_UNSUPPORTED &&
      !create.active);
    lent.original_call.candidate_offset = candidate;
    C(!gh_effect_create_r607_player_hold_0014fb48(&create, &req, word(pp + 0x114), &pl_model));
    const gh_effect_create_bindings fx = {.storage = *storage,
                                          .work = b->entry.work,
                                          .random = &b->entry.init->random,
                                          .model = &pl_model,
                                          .atan_coeff = b->atan_coeff};
    C(!gh_game_effect_create_00306528(&create, &fx) && create.complete && create.count == count);
    C(!gh_effect_create_bind_trail_pools(effects, b->entry.pools));
    unsigned age = 0;
    for (; age < 240; age++) {
      gh_game_effects_frame frame = {0};
      gh_effect_status status = gh_game_effects_frame_update_0030f228(&frame, &fb);
      if (status)
        fprintf(stderr, "R607 hold%X age%u status%d pc%X stage%u esp%u\n", member, age, status,
                frame.frontier, frame.stage, frame.esp_index);
      C(!status);
      int refs = 1;
      C(!gh_effect_create_actor_has_live_refs(effects, &player.view, &refs));
      if (!refs && age > 180)
        break;
    }
    C(age < 240);
  }
  C(!gh_actor_model_release(&pl_model));
  free(pl);
  unsigned emitters = 0, particles = 0, groups = 0;
  for (unsigned row_index = 0; row_index < 2; row_index++)
    for (unsigned hot = 0; hot < 2; hot++) {
      const unsigned row = row_index ? 0x365c : 0x3604, member = 0xa4 + 2 * row_index + hot,
                     count = row_index ? 10u : 2u;
      put(p + 0x2f4, 0x1500);
      p[0x17c3] = 0;
      gh_actor_motion_call call = {0};
      C(!gh_actor_motion_call_open_parameters_002a8578(&call, m, &motion, word(r + row),
                                                       word(r + row + 4 + 4 * hot), 0, 10, 0, 1) &&
        !gh_actor_motion_call_step_002a8578(&call) && call.complete);
      p[0x2f6] = 1;
      int ended = 0;
      C(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc));
      const uint8_t *record = gh_effect_r607_attack_record(live.model, &body->view);
      C(record && record[8] == member);
      gh_effect_create_request request = {
          .bank = 0x58, .index = member, .mode = 0, .selector = -1, .actor = &body->view};
      const gh_game_mt random = b->entry.init->random;
      const size_t candidate = m->original_call.candidate_offset;
      for (unsigned bad = 0; bad < 3; bad++) {
        if (!bad)
          m->original_call.candidate_offset++;
        if (bad == 1)
          a->entry.resource.source.generation++;
        if (bad == 2)
          put(p + 0x3b8, 0x3ff);
        gh_effect_create_call denied = {0};
        C(!gh_effect_r607_attack_record(live.model, &body->view) &&
          gh_effect_create_actor_sequence_model_0014fb48(&denied, &request, word(p + 0x114), live.model) ==
              GH_EFFECT_UNSUPPORTED &&
          !denied.active && !memcmp(&random, &b->entry.init->random, sizeof(random)));
        m->original_call.candidate_offset = candidate;
        if (bad == 1)
          a->entry.resource.source.generation--;
        if (bad == 2)
          put(p + 0x3b8, 0x7ff);
      }
      gh_effect_create_call create = {0};
      gh_effect_create_bindings fx = {.storage = *storage,
                                      .work = b->entry.work,
                                      .random = &b->entry.init->random,
                                      .model = live.model,
                                      .atan_coeff = b->atan_coeff};
      C(!gh_effect_create_actor_sequence_model_0014fb48(&create, &request, word(p + 0x114), live.model) &&
        !gh_game_effect_create_00306528(&create, &fx) && create.complete && create.count == count);
      C(!gh_effect_create_bind_trail_pools(effects, b->entry.pools));
      unsigned birth = 0;
      for (unsigned slot = 0; slot < 256; slot++) {
        gh_effect_emitter_view v;
        if (gh_effect_create_emitter_at(effects, slot, &v) || v.actor != &body->view ||
            word(v.payload + 0x18c) != (member << 16 | 0x58u))
          continue;
        C(gh_effect_r200_attack_emitter_is_bound(effects, &v) && v.model == live.model &&
          v.part == live.model->parts + v.record.bytes[0xbe]);
        gh_effect_emitter_view copy = v;
        uint8_t data[0x2f0];
        memcpy(data, v.record.bytes, sizeof(data));
        copy.record.bytes = data;
        C(!gh_effect_r200_attack_emitter_is_bound(effects, &copy));
        a->entry.resource.source.generation++;
        C(!gh_effect_r200_attack_emitter_is_bound(effects, &v));
        a->entry.resource.source.generation--;
        birth++;
      }
      C(birth == count);
      emitters += birth;
      unsigned observed_types = 0, age = 0, seen_serials[1024] = {0};
      for (; age < 240; age++) {
        gh_game_effects_frame frame = {0};
        const gh_effect_status status = gh_game_effects_frame_update_0030f228(&frame, &fb);
        if (status)
          fprintf(stderr, "R607 melee%X frame%u pc%X stage%u emitter%u esp%u status%d\n", member, age,
                  frame.frontier, frame.stage, frame.emitter_index, frame.esp_index, status);
        C(!status);
        for (unsigned slot = 0; slot < 1024; slot++) {
          gh_effect_esp_view v;
          if (gh_effect_create_esp_at(effects, slot, &v) || v.actor != &body->view)
            continue;
          C(gh_effect_r200_attack_esp_is_bound(effects, &v) && v.type == v.record.bytes[0x133]);
          if (v.type == 0x20) {
            const float *first = NULL, *second = NULL;
            unsigned history = 0;
            C(v.initialized && v.payload[0x249] == v.record.bytes[0x18d] && word(v.payload + 0x2e0) == 4 &&
              !gh_effect_create_esp_trail_view_edges(effects, slot, v.serial, &first, &second, &history) &&
              history == (v.record.bytes[0xbe] == 10 ? 9u : 15u) && first && second);
          }
          if (seen_serials[slot] != v.serial) {
            seen_serials[slot] = v.serial;
            particles++;
          }
          observed_types |= v.type == 0x12 ? 1u : v.type == 0x20 ? 2u : v.type == 0x1a ? 4u : 8u;
        }
        int refs = 1;
        C(!gh_effect_create_actor_has_live_refs(effects, &body->view, &refs));
        if (!refs)
          break;
      }
      C(age < 240 && observed_types == (row_index ? 7u : 1u));
      groups++;
    }
  C(groups == 4 && emitters == 24 && particles >= 24);
  for (unsigned j = 0; j < 256; j++) {
    gh_effect_emitter_view v;
    if (!gh_effect_create_emitter_at(effects, j, &v))
      fprintf(stderr, "remaining emitter%u tag%X actor%p init%u\n", j, word(v.payload + 0x18c),
              (void *)v.actor, v.initialized);
  }
  for (unsigned j = 0; j < 1024; j++) {
    gh_effect_esp_view v;
    if (!gh_effect_create_esp_at(effects, j, &v))
      fprintf(stderr, "remaining ESP%u tag%X type%u actor%p init%u\n", j, word(v.payload + 0x23a), v.type,
              (void *)v.actor, v.initialized);
  }

  b->entry.init->active_camera = previous;
  C(!gh_game_title_player_release(&player));
  printf(
      "PASS R607 real3604/365C normal/Heat5 A4..A7, %u emitters/%u native ESP12/20/1A, genuine trail pools, stale C1/queue/generation rejection and complete expiry\n",
      emitters, particles);
}
