#include "game_actor_motion_r103_twin_death.h"
#include "elf_file_span.h"
/* Transition coverage, not an audio-transport substitute: the callback below
 * checks the real synchronous Move witness and pauses once before sampling. */
typedef struct {
  gh_enemy_entry *entry;
  unsigned direct, sequence;
} twin_standing_death_probe;
static gh_actor_motion_status twin_standing_death_cue(void *opaque, const gh_motion_sound_request *q,
                                                      uint32_t *voice, uint32_t *pc)
{
  twin_standing_death_probe *a = opaque;
  const gh_enemy202_move *move = a->entry->reaction_move;
  if (q->sequence_owner) {
    ++a->sequence;
    *voice = 0;
    *pc = 0;
    return GH_ACTOR_MOTION_OK;
  }
  CHECK(move && move->enemy && &move->enemy->entry == a->entry && move->dispatch_pc == 0x25e600 &&
        move->pending_ai_pc == 0x25e790 && move->death_phase == 4 && q == &move->reaction_sound &&
        q->model == &a->entry->initialize.model.model && q->actor == &a->entry->object.view &&
        q->bank == 1 && q->program == 8 && !q->part && !q->other_actor && !q->argument7 && !q->argument8 &&
        (gh_r103_twin_dead_bound(q->model->motion_owner) == 0x338 ||
         gh_r103_twin_dead_bound(q->model->motion_owner) == 0x340));
  if (!a->direct++) {
    *voice = 0;
    *pc = 0x2cba48;
    return GH_ACTOR_MOTION_CALLEE;
  }
  *voice = 1;
  *pc = 0;
  return GH_ACTOR_MOTION_OK;
}
static int check_r103_twin_standing_death(gh_enemy_ems *owner, gh_game_init_state *init, const uint8_t *elf,
                                          size_t elf_size, const uint8_t *core, size_t core_size,
                                          const gh_bundle *room, unsigned stamp)
{
  gh_game_title_player *actor = NULL, player = {0};
  gh_enemy_ems_live live = {0};
  uint32_t handle, pc = 0;
  CHECK(stamp < 2 && !gh_enemy_manager_get_00290868(init, stamp, &actor) && actor &&
        !gh_enemy_ems_handle_for_actor(owner, actor, &handle) &&
        !gh_enemy_ems_live_at(owner, handle, &live) && live.enemy202);
  gh_enemy_actor *enemy = live.enemy202;
  gh_enemy_entry *e = &enemy->entry;
  gh_actor_motion *m = &enemy->motion.motion;
  gh_actor_model *model = &e->initialize.model.model;
  gh_hitarea_object *area = &enemy->hitareas.units[0];
  const gh_object_view resource = e->resource;
  const gh_actor_motion old = *m;
  const gh_actor_model saved_model = *model;
  const gh_game_mt random = init->random;
  const uint8_t quota = init->enemies[0x53e], published = e->published;
  const gh_enemy202_move *previous_move = e->reaction_move;
  uint8_t *p = actor->view.bytes, *saved = malloc(actor->view.size), *paid = malloc(actor->view.size);
  uint8_t *parts = malloc(model->part_count * 0x220u), raw[GH_TITLE_PLAYER_BYTES] = {0}, packet[0x64],
          heat[sizeof(init->heat)];
  gh_title_player_view **source = &init->hitarea_native->last_hit_actors[area->index],
                       *prior_source = *source;
  CHECK(saved && paid && parts && !gh_title_player_construct_00107e40(raw, sizeof(raw), &player.view) &&
        enemy->stage == 13 && e->request.dependency_kind == 0x214u + stamp &&
        e->initialize.model.occurrence == 3u + stamp && resource.file_extent == 5274560u &&
        gh_enemy_entry_model_has_registered_resource(model));
  const uint8_t *leaf =
      gh_elf_file_span(elf, elf_size, 0x443ac0u + 4u * (e->request.dependency_kind - 0x205u), 4);
  CHECK(leaf && word(leaf) == 0x25e8a0 && word(resource.bytes + 0x10a8) == 0x413a80 &&
        word(resource.bytes + 0x10ac) == 0x4167c0);
  memcpy(saved, p, actor->view.size);
  memcpy(packet, area->bytes, sizeof(packet));
  memcpy(heat, init->heat, sizeof(heat));
  for (unsigned i = 0; i < model->part_count; i++)
    memcpy(parts + 0x220u * i, model->parts[i].bytes, 0x220);
  memcpy(raw + 0x2fe, &(uint16_t){0x100}, 2);
  memcpy(raw + 0x2f4, &(uint32_t){0x10b00}, 4);
  memcpy(player.view.alias_f0, (float[]){0, 0, 2}, 12);
  const gh_game_camera identity = init->camera;
  gh_game_camera *active = init->active_camera;
  gh_game_pl_camera camera = {0};
  CHECK(!gh_game_camera_construct_pl_00139bc8(&camera, &init->camera, GH_CAMERA_NATIVE_BINARY32_REFERENCE));
  init->active_camera = camera.identity;
  memcpy(camera.fields + 0x210, (float[]){0, 4, -3, 1}, 16);
  memcpy(camera.fields + 0x200, (float[]){0, 0, 0, 1}, 16);
  gh_object_opacity_environment opacity = {init, &camera, &player.view, 1};
  uint8_t *esp = calloc(1, 0x100180), *emit = calloc(1, 0x26060);
  gh_game_effects *provider = calloc(1, sizeof(*provider));
  CHECK(
      esp && emit && provider &&
      !gh_game_effects_initialize_00305a68(provider, esp, 0x100180, emit, 0x26060, core, core_size, room));
  const gh_effect_create_bindings effects = {
      .storage = {provider, esp, emit, 0x100180, 0x26060, gh_effect_create_actor_match, provider},
      .work = e->b.work,
      .random = &init->random,
      .model = model,
      .atan_coeff = enemy->b.atan_coeff};
  init->enemies[0x53e] = 0; /* Isolate the original non-transform boss death. */
  for (unsigned mirror = 0; mirror < 2; mirror++)
    for (unsigned choice = 0; choice < 2; choice++)
      for (unsigned edge = 0; edge < 2; edge++) {
        memcpy(p, saved, actor->view.size);
        *m = old;
        *model = saved_model;
        e->resource = resource;
        e->published = published;
        e->initialize.model.occurrence = 3u + stamp;
        init->random = random;
        memset(init->heat, 0, sizeof(heat));
        memcpy(init->heat, &(float){100}, 4);
        memcpy(area->bytes, packet, sizeof(packet));
        memset(area->bytes + 0x40, 0, 4);
        memcpy(area->bytes + 0x44, &(uint16_t){100}, 2);
        memcpy(area->bytes + 0x46, &(uint16_t){7}, 2);
        memcpy(area->bytes + 0x4c, &(uint32_t){3}, 4);
        memcpy(area->bytes + 0x60, &(uint32_t){3}, 4);
        *source = &player.view;
        memset(actor->view.alias_f0, 0, 12);
        memset(p + 0x104, 0, 4);
        memcpy(p + 0x5a8, &(float){1}, 4);
        memcpy(p + 0x2f4, &(uint32_t){0}, 4);
        p[0x17c3] = (uint8_t)mirror;
        memcpy(p + 0x16d0, &(uint32_t){0x04200402}, 4);
        memcpy(p + 0x16d4, &(uint32_t){0x08001000}, 4);
        twin_standing_death_probe audio = {.entry = e};
        m->b.effect = r103_md2_release;
        m->b.context = provider;
        m->b.sound = twin_standing_death_cue;
        m->b.sound_context = &audio;
        gh_actor_motion_call bind = {0};
        CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind, m, &m->b, word(resource.bytes + 0x10a8),
                                                             word(resource.bytes + 0x10ac), 0, 10,
                                                             (uint16_t)(2u * mirror), 1) &&
              !gh_actor_motion_call_step_002a8578(&bind) && bind.complete);
        p[0x2f6] = 1;
        memcpy(p + 0x444, &(float){1}, 4);
        memcpy(p + 0x3a8, &(float){1}, 4);
        int ended = 0;
        CHECK(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && !ended &&
              m->motion.frames == 121 && !m->sequence_time && !(word(p + 0x3ac) & 0xffffu));
        const unsigned before = edge ? 3 : 1;
        memcpy(p + 0x548, &(uint32_t){(before << 16) | 621}, 4);
        memset(p + 0x54c, 0, 4);
        memset(p + 0x17cc, 0, 4);
        memset(p + 0x1734, 0, 4);
        memset(p + 0x1740, 0, 4);
        memset(p + 0x17ca, 0, 2);
        memset(p + 0x16ec, 0, 4);
        memset(p + 0x16e8, 0, 4);
        memset(p + 0x17ac, 0, 4);
        memset(p + 0x17b4, 0, 4);
        p[0x17b9] = p[0x17ba] = p[0x17bc] = 0;
        p[0x17bb] = p[0x17bd] = 1;
        const gh_game_mt before_take = init->random;
        gh_enemy202_hit_call take = {0};
        CHECK(!gh_enemy202_hit_0020a178(&take, enemy, &player.view, 2, &pc) && take.phase == 5 &&
              take.reacted && word(p + 0x2f4) == 2 && !(word(p + 0x548) >> 16) &&
              word(p + 0x17ac) == before && word(p + 0x17b4) == 3 &&
              !memcmp(&before_take, &init->random, sizeof(before_take)) &&
              gh_r103_twin_dead_binding(&m->b));
        memcpy(paid, p, actor->view.size);
        const gh_actor_motion incoming = *m;
        for (unsigned bad = 0; bad < 13; bad++) {
          memcpy(p, paid, actor->view.size);
          *m = incoming;
          e->resource = resource;
          e->initialize.model.occurrence = 3u + stamp;
          *source = &player.view;
          if (bad == 0)
            m->original_call.release_previous = 0;
          if (bad == 1)
            m->original_call.blend_frames++;
          if (bad == 2)
            m->sequence_offset = m->original_call.candidate_offset = word(resource.bytes + 0x10b4);
          if (bad == 3)
            e->resource.source.generation++;
          if (bad == 4)
            e->initialize.model.occurrence = 4u - stamp;
          if (bad == 5)
            p[0x17c3] ^= 1;
          if (bad == 6)
            m->b.borrowed_resource_handle = 1;
          if (bad == 7)
            *source = NULL;
          if (bad == 8)
            memcpy(p + 0x17b4, &(uint32_t){4}, 4);
          if (bad == 9)
            memset(p + 0x17ac, 0, 4);
          if (bad == 10)
            area->bytes[0x4c] = 4;
          if (bad == 11)
            p[0x41c] ^= 1;
          if (bad == 12)
            m->sequence_pending = 1;
          gh_enemy202_move denied = {.stage = 8, .player_aux_698_known = 1};
          CHECK(gh_enemy202_move_00208be0(&denied, enemy, &player.view, elf, elf_size) &&
                !denied.death_phase && !audio.direct && word(p + 0x2f4) == 2 &&
                !memcmp(&before_take, &init->random, sizeof(before_take)));
          area->bytes[0x4c] = 3;
        }
        memcpy(p, paid, actor->view.size);
        *m = incoming;
        e->resource = resource;
        e->initialize.model.occurrence = 3u + stamp;
        *source = &player.view;
        unsigned seed;
        uint32_t draw;
        gh_game_mt expected;
        for (seed = 1; seed < 128; seed++) {
          gh_game_mt_seed_0030f2b0(&init->random, seed);
          expected = init->random;
          CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
          if ((draw & 1u) == choice)
            break;
        }
        CHECK(seed < 128);
        const unsigned row = choice ? 0x340 : 0x338;
        gh_enemy202_move move = {.stage = 8, .player_aux_698_known = 1};
        CHECK(!gh_enemy202_move_bind_opacity(&move, &opacity) &&
              !gh_enemy202_move_bind_impact(&move, &effects));
        gh_actor_motion_status status =
            gh_enemy202_move_00208be0(&move, enemy, &player.view, elf, elf_size);
        CHECK(status == GH_ACTOR_MOTION_CALLEE && move.frontier == 0x2cba48 && move.death_phase == 4 &&
              move.pending_ai_pc == 0x25e790 && move.reaction_resource_offset == row && audio.direct == 1 &&
              e->reaction_move == previous_move && gh_r103_twin_dead_bound(m) == row &&
              m->motion.frames == (choice ? 39u : 41u) && m->flags == 2u * mirror && m->blend_frames == 5 &&
              !m->start_frame_bits && m->original_call.release_previous &&
              !memcmp(&expected, &init->random, sizeof(expected)));
        const gh_actor_motion death = *m;
        for (unsigned bad = 0; bad < 7; bad++) {
          *m = death;
          e->resource = resource;
          e->initialize.model.occurrence = 3u + stamp;
          if (!bad)
            e->resource.source.generation++;
          if (bad == 1)
            m->original_call.release_previous = 0;
          if (bad == 2)
            m->flags ^= 2;
          if (bad == 3)
            m->sequence_offset = word(resource.bytes + (choice ? 0x33c : 0x344));
          if (bad == 4)
            m->b.borrowed_resource_handle = 1;
          if (bad == 5)
            e->initialize.model.occurrence = 4u - stamp;
          if (bad == 6)
            p[0x54a] = 1;
          CHECK(!gh_r103_twin_dead_bound(m) && !memcmp(&expected, &init->random, sizeof(expected)));
          p[0x54a] = 0;
        }
        *m = death;
        e->resource = resource;
        e->initialize.model.occurrence = 3u + stamp;
        status = gh_enemy202_move_00208be0(&move, enemy, &player.view, elf, elf_size);
        CHECK(((!status && move.original_returned) ||
               (status == GH_ACTOR_MOTION_UNSUPPORTED && move.frontier == 0x2714e8)) &&
              word(p + 0x2f4) == 0x10002 && m->sequence_time == 0 && audio.direct == 2 && !audio.sequence &&
              gh_r103_twin_dead_bound(m) == row && e->reaction_move == previous_move &&
              !memcmp(&expected, &init->random, sizeof(expected)));
        /* Once death C1 owns phase1 the consumed Take packet is no longer a
   * fresh source requirement; the native registered C1 is the witness. */
        *source = NULL;
        gh_enemy202_move next = {.stage = 8, .player_aux_698_known = 1};
        CHECK(!gh_enemy202_move_bind_opacity(&next, &opacity) &&
              !gh_enemy202_move_bind_impact(&next, &effects));
        status = gh_enemy202_move_00208be0(&next, enemy, &player.view, elf, elf_size);
        CHECK(((!status && next.original_returned) ||
               (status == GH_ACTOR_MOTION_UNSUPPORTED && next.frontier == 0x2714e8)) &&
              word(p + 0x2f4) == 0x10002 && m->sequence_time == 1 && audio.direct == 2 &&
              gh_r103_twin_dead_bound(m) == row && !memcmp(&expected, &init->random, sizeof(expected)));
      }
  memcpy(p, saved, actor->view.size);
  *m = old;
  *model = saved_model;
  e->resource = resource;
  e->published = published;
  e->initialize.model.occurrence = 3u + stamp;
  e->reaction_move = previous_move;
  *source = prior_source;
  memcpy(area->bytes, packet, sizeof(packet));
  memcpy(init->heat, heat, sizeof(heat));
  init->random = random;
  init->enemies[0x53e] = quota;
  init->active_camera = active;
  init->camera = identity;
  for (unsigned i = 0; i < saved_model.part_count; i++)
    memcpy(saved_model.parts[i].bytes, parts + i * 0x220u, 0x220);
  gh_effect_create_forget_on_owner_destroy(provider);
  free(provider);
  free(esp);
  free(emit);
  free(parts);
  free(paid);
  free(saved);
  printf(
      "PASS R103 twin%u10A8 Square3 HP1/3->0, mirror0/1 both338/340 one MT, native death voice pause+retry, two samples, 13 source and 7 new-C1 refusals\n",
      stamp);
  return 0;
}
