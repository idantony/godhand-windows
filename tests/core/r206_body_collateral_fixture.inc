#include "game_hitarea_internal.h"
#include "game_actor_motion_r206_body.h"
/* Isolate the exact original2590CC direct cue, authenticated by its C1.
 * The existing callback still certifies every authored SEQ sound. */
static gh_actor_motion_status r206_body_test_sound(void *opaque, const gh_motion_sound_request *q,
                                                   uint32_t *h, uint32_t *pc)
{
  if (q && !q->sequence_owner && q->model && q->actor && q->model->motion_owner &&
      gh_r206_body_pair(q->model->motion_owner)) {
    C(q->bank == 1 && q->actor == &q->model->enemy_entry->object.view &&
      q->program == (int16_t)(uint16_t)word(q->actor->bytes + 0x424));
    (*(unsigned *)opaque)++;
    *h = 0;
    *pc = 0;
    return GH_ACTOR_MOTION_OK;
  }
  return r206_evade_sound(opaque, q, h, pc);
}
/* Real R206 EMS actors, C1 resources and retained native HitArea ledger.
 * This fixture starts after the body contact has been registered. */
static void verify_r206_body_collateral(gh_enemy_ems *owner, gh_enemy_ems_live live[24],
                                        const gh_enemy_actor_bindings *b, const gh_bundle *room,
                                        const void *elf, size_t elf_bytes)
{
  gh_game_init_state *init = b->entry.init;
  gh_boot_work *work = b->entry.work;
  uint32_t pc = 0;
  gh_game_title_player *renewed = NULL;
  (void)owner;
  (void)renewed;
  gh_enemy_actor *source = NULL, *receivers[2] = {0};
  for (unsigned i = 0; i < 24; i++) {
    gh_enemy_actor *a = live[i].enemy202;
    C(a);
    if (a->entry.request.entry_number == 6)
      source = a;
    if (a->entry.request.entry_number == 7)
      receivers[1] = a;
    if (a->entry.request.entry_number == 4)
      receivers[0] = a;
  }
  C(source && receivers[0] && receivers[1]);
  const size_t sb = source->entry.object.view.size;
  uint8_t *saved_source = malloc(sb);
  C(saved_source);
  memcpy(saved_source, source->entry.object.view.bytes, sb);
  const gh_actor_motion source_motion = source->motion.motion;
  gh_game_title_player player = {0};
  int present = 0;
  C(!gh_game_player_construct_00312f00(&player, b->entry.pools, work, &present) && present);
  put(player.view.bytes + 0x548, 0x00640064);
  const gh_effect_release_bindings storage = {b->entry.effects,
                                              b->entry.effects->esp_storage,
                                              b->entry.effects->emitter_storage,
                                              b->entry.effects->esp_storage_bytes,
                                              b->entry.effects->emitter_storage_bytes,
                                              gh_effect_create_actor_match,
                                              b->entry.effects};
  gh_scene_nearcheck nav = {0};
  gh_scene_at_manager areas = {0};
  gh_bundle_entry pfd;
  C(!gh_bundle_find(room, "PFD", 0, &pfd) && !gh_scene_nearcheck_bind_0031c1d0(&nav, &pfd) &&
    !gh_scene_at_initialize_units_002c0f90(&areas, room, b->entry.room_heap, 0x206, 1));
  gh_game_pl_camera camera = {0};
  gh_game_camera *old_camera = init->active_camera;
  C(!gh_game_camera_construct_pl_00139bc8(&camera, &init->camera, GH_CAMERA_NATIVE_BINARY32_REFERENCE));
  init->active_camera = camera.identity;
  gh_object_opacity_environment opacity = {init, &camera, &player.view, 1};
  const gh_game_mt initial = init->random;
  for (unsigned which = 0; which < 2; which++)
    for (unsigned mirror = 0; mirror < 2; mirror++)
      for (unsigned bit = 0; bit < 2; bit++) {
        gh_enemy_actor *e = receivers[which];
        uint8_t *p = e->entry.object.view.bytes, *from = source->entry.object.view.bytes;
        gh_actor_motion *m = &e->motion.motion, *sm = &source->motion.motion;
        const size_t bytes = e->entry.object.view.size;
        uint8_t *saved = malloc(bytes);
        C(saved);
        memcpy(saved, p, bytes);
        const gh_actor_motion original = *m;
        gh_hitarea_object *body = &e->hitareas.units[0];
        uint8_t *take = malloc(body->size);
        C(take);
        memcpy(take, body->bytes, body->size);
        gh_title_player_view *last = init->hitarea_native->last_hit_actors[body->index];
        memcpy(from, saved_source, sb);
        *sm = source_motion;
        unsigned sounds = 0;
        sm->b.effect = r206_evade_effect;
        sm->b.context = (void *)&storage;
        sm->b.sound = r206_body_test_sound;
        sm->b.sound_context = &sounds;
        put(from + 0x2f4, 0x7500);
        gh_actor_motion_call drop = {0};
        C(!gh_actor_motion_call_open_parameters_002a8578(&drop, sm, &sm->b, word(sm->b.resource + 0x15bc),
                                                         word(sm->b.resource + 0x15c0), 0, 3, 0, 1) &&
          !gh_actor_motion_call_step_002a8578(&drop));
        put(from + 0x2f4, 0x17500);
        put(from + 0x16d0, word(from + 0x16d0) | 0x1000u);
        m->b.effect = r206_evade_effect;
        m->b.context = (void *)&storage;
        m->b.sound = r206_body_test_sound;
        m->b.sound_context = &sounds;
        p[0x17c3] = 0;
        const unsigned prior_row = which ? 0x10c0 : 0xfc;
        put(p + 0x2f4, which ? 0x600 : 0x27400);
        gh_actor_motion_call walk = {0};
        gh_actor_motion_status z = gh_actor_motion_call_open_parameters_002a8578(
            &walk, m, &m->b, word(m->b.resource + prior_row), word(m->b.resource + prior_row + 4), 0,
            which ? 10 : 3, 0, 1);
        if (!z)
          z = gh_actor_motion_call_step_002a8578(&walk);
        if (z)
          fprintf(stderr, "R206 friendly prior which%u mirror%u bit%u row%X e%d pc%X\n", which, mirror, bit,
                  prior_row, z, walk.frontier);
        C(!z);
        put(p + 0x2f4, which ? 0x10600 : 0x37400);
        int ended = 0;
        C(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc));
        C((uint16_t)word(p + 0x3ac) == (which ? 0u : 0x24u));
        put(p + 0x548, 0x00600060);
        put(p + 0x54c, 0);
        put(p + 0x770, 0);
        put(p + 0x1740, 0);
        put(p + 0x1734, 0);
        put(p + 0x17cc, 0);
        put(p + 0x16d4, 0);
        put(p + 0x16d0, which ? 0x04000402u : 0x04030002u);
        p[0x17bc] = (uint8_t)!which;
        p[0x17bd] = 1;
        put(body->bytes + 0x40, UINT32_MAX);
        put(body->bytes + 0x44, 0x002e0000);
        put(body->bytes + 0x4c, 1);
        put(body->bytes + 0x60, 3);
        init->hitarea_native->last_hit_actors[body->index] = &source->entry.object.view;
        unsigned seed = 0;
        gh_game_mt expected;
        uint32_t draw;
        do {
          gh_game_mt_seed_0030f2b0(&expected, ++seed);
          C(!gh_game_mt_next_0030f348(&expected, &draw));
        } while ((draw & 1u) != bit);
        gh_game_mt_seed_0030f2b0(&init->random, seed);
        const gh_game_mt before = init->random;
        for (unsigned bad = 0; bad < 3; bad++) {
          gh_enemy202_hit_call rejected = {0};
          const uint32_t old_candidate = sm->original_call.candidate_offset;
          if (!bad)
            put(body->bytes + 0x4c, 2);
          else if (bad == 1)
            sm->original_call.candidate_offset++;
          else
            init->hitarea_native->last_hit_actors[body->index] = &e->entry.object.view;
          C(gh_enemy202_hit_0020a178(&rejected, e, &player.view, 1, &pc) && pc == 0x20a178 &&
            (uint16_t)word(p + 0x54a) == 96 && !memcmp(&before, &init->random, sizeof(before)));
          put(body->bytes + 0x4c, 1);
          sm->original_call.candidate_offset = old_candidate;
          init->hitarea_native->last_hit_actors[body->index] = &source->entry.object.view;
        }
        gh_enemy202_hit_call hit = {0};
        z = gh_enemy202_hit_0020a178(&hit, e, &player.view, 1, &pc);
        if (z)
          fprintf(stderr, "R206 friendly hit which%u e%d pc%X phase%u\n", which, z, pc, hit.phase);
        C(!z && hit.phase == 5 && hit.reacted && (uint16_t)word(p + 0x54a) == 95 &&
          word(p + 0x17ac) == 96 && word(p + 0x17b4) == 1 && word(p + 0x54c) == 0x41700000 &&
          word(p + 0x2f4) == (which ? 0x1101u : 0x01000801u) &&
          !memcmp(&before, &init->random, sizeof(before)));
        C(!gh_enemy202_hit_0020a178(&hit, e, &player.view, 1, &pc) && (uint16_t)word(p + 0x54a) == 95 &&
          !memcmp(&before, &init->random, sizeof(before)));
        C(gh_enemy_registered_body_collateral_take(e));
        const uint32_t stun = word(p + 0x5b4);
        C(!gh_enemy202_hit_stun_0028ed28(e, &pc) && word(p + 0x5b4) == stun + (15u << (draw & 1u)) &&
          !memcmp(&expected, &init->random, sizeof(expected)));
        hit.phase = 9;
        C(!gh_enemy202_impact_00271810(&hit, e, &player.view, &pc) && hit.phase == 10 &&
          hit.impact.index == 0x10);
        if (which) {
          p[0x17c3] = (uint8_t)mirror;
          gh_game_mt_seed_0030f2b0(&init->random, seed);
          memcpy(player.view.alias_f0, e->entry.object.view.alias_f0, 12);
          float distance = 8;
          memcpy(player.view.alias_f0 + 8, &distance, 4);
          for (unsigned frame = 0; frame < 100; frame++) {
            gh_enemy202_move move = {0};
            C(!gh_enemy202_move_bind_navigation(&move, &nav) &&
              !gh_enemy202_move_bind_scene_jump(&move, &areas, room) &&
              !gh_enemy202_move_bind_opacity(&move, &opacity));
            z = gh_enemy202_move_00208be0(&move, e, &player.view, elf, elf_bytes);
            if (z)
              fprintf(stderr, "R206 friendly react frame%u e%d pc%X phase%u state%X row%X\n", frame, z,
                      move.frontier, move.state1_phase, word(p + 0x2f4), move.reaction_resource_offset);
            C(!z && move.original_returned && gh_r206_body_pair(m) == (bit ? 0x1350u : 0x1358u));
            if (!frame) {
              C(!memcmp(&expected, &init->random, sizeof(expected)) && m->blend_frames == 3 &&
                m->flags == 2 * mirror && m->original_call.release_previous);
              put(body->bytes + 0x60, 0);
            }
            if ((uint16_t)word(p + 0x2f4) != 0x1101)
              break;
            C(frame < 99);
          }
        }
        memcpy(p, saved, bytes);
        *m = original;
        memcpy(body->bytes, take, body->size);
        init->hitarea_native->last_hit_actors[body->index] = last;
        free(take);
        free(saved);
      }
  memcpy(source->entry.object.view.bytes, saved_source, sb);
  source->motion.motion = source_motion;
  free(saved_source);
  init->random = initial;
  init->active_camera = old_camera;
  C(!gh_scene_at_quit_002c1270(&areas, &pc));
  gh_scene_nearcheck_release(&nav);
  C(!gh_game_title_player_release(&player));
  puts(
      "PASS R206 actualEM05jump Give2E/1 ->shieldwalk1101 orjump74SEQ24/0801v1,oneHP/cooldown/retry/stun/impact,sourceC1/power/ledger denials,full1350/1358mirrors");
}
