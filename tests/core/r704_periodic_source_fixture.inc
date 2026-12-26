#include "game_enemy_move.h"
#include "game_om_r202_dagger.h"
#include "game_om382.h"
#include "game_om_initialize.h"
/* R70431 launcher regression: real registered EM65, its exact3914/3918
 * receipt and authored interval table, and its already-pinned DAT@371C.
 * This probes the native transaction, not animated Move or audio playback. */
static gh_actor_motion_status r704_launcher_test_sound(void *context, const gh_motion_sound_request *q,
                                                       uint32_t *handle, uint32_t *pc)
{
  unsigned *calls = context;
  C(gh_enemy_r704_throw31_sound_request(q->model, q));
  gh_motion_sound_request copied = *q;
  C(!gh_enemy_r704_throw31_sound_request(q->model, &copied));
  gh_motion_sound_request *live = (gh_motion_sound_request *)q;
  live->argument8 = 1;
  C(!gh_enemy_r704_throw31_sound_request(q->model, q));
  live->argument8 = 0;
  live->bank = 0;
  C(!gh_enemy_r704_throw31_sound_request(q->model, q));
  live->bank = 1;
  ++*calls;
  *handle = 1;
  *pc = 0;
  return GH_ACTOR_MOTION_OK;
}
static void verify_r704_31_launcher(gh_enemy_actor *a, const gh_enemy_actor_bindings *b,
                                    const gh_room_state *room, const uint8_t *elf, size_t elf_bytes)
{
  gh_enemy_entry *e = &a->entry;
  gh_actor_model *model = &e->initialize.model.model;
  gh_actor_motion *m = &a->motion.motion;
  const gh_actor_motion saved_motion = *m;
  uint8_t *p = e->object.view.bytes, *saved_actor = malloc(e->object.view.size);
  C(saved_actor);
  memcpy(saved_actor, p, e->object.view.size);
  const gh_object_source_witness source = e->resource.source;
  const gh_game_mt original_random = e->b.init->random;
  const gh_enemy202_move *previous = e->reaction_move;
  gh_object_view companion;
  C(!gh_game_objects_find(e->b.room_objects, 0x37e, &companion));
  C(companion.file_extent_known && companion.file_extent == 7680 &&
    hash(companion.bytes, 7680) == UINT64_C(0x82ddb6f377326235));
  const uint64_t companion_hash = hash(companion.bytes, 7680);
  const int32_t refs = companion.use_count;
  C(refs == -100);
  const uint8_t *r = e->resource.bytes;
  const size_t n = e->resource.file_extent;
  uint32_t pc = 0;
  /* Read the genuine animation and all five interval records rather than
  * replacing the source asset. Only the caller receipt is controlled. */
  C(word(r + 0x3914) == 0x1d93c0u && word(r + 0x3918) == 0x1db440u);
  C(!gh_motion_open_mtb3(r, n, word(r + 0x3914), &m->motion) && m->motion.frames == 86);
  m->sequence_offset = word(r + 0x3918);
  m->bound = m->complete = m->sequence_valid = 1;
  m->flags = m->start_frame_bits = 0;
  m->blend_frames = 3;
  m->sequence_stage = m->sequence_pending = 0;
  m->sequence_time = 39;
  m->sequence_window = 1;
  m->original_call = (gh_actor_motion_invocation){.model = model,
                                                  .work = e->b.work,
                                                  .resource = r,
                                                  .resource_bytes = n,
                                                  .motion_offset = m->motion.offset,
                                                  .candidate_offset = m->sequence_offset,
                                                  .blend_frames = 3,
                                                  .complete = 1,
                                                  .release_previous = 1};
  put(p + 0x2f4, 0x13100u);
  p[0x17c3] = 0;
  p[0x3ac] = 1;
  p[0x3ad] = 0;
  gh_game_title_player player = {0};
  int present = 0;
  C(!gh_game_player_construct_00312f00(&player, b->entry.pools, b->entry.work, &present) && present);
  float target[4];
  memcpy(target, e->object.view.alias_f0, 16);
  target[2] += 9;
  memcpy(player.view.alias_f0, target, 16);
  gh_scene_dynamic_owner dynamic = {0};
  C(!gh_scene_dynamic_bind(&dynamic, b->actors, b->entry.room_heap));
  gh_om_initializer_bindings ib = {.work = b->entry.work,
                                   .packet_heap = b->entry.packet_heap,
                                   .fog_rgb = b->entry.fog_rgb,
                                   .init = b->entry.init,
                                   .shapes = &b->shapes,
                                   .dynamic = &dynamic,
                                   .solids = b->solids,
                                   .player = &player.view,
                                   .elf = elf,
                                   .elf_bytes = elf_bytes,
                                   .save = b->entry.save,
                                   .room_state = room};
  const gh_object_resource_bindings resources = {0};
  const gh_om_factory_bindings fb = {.pools = b->entry.pools,
                                     .work = b->entry.work,
                                     .room_state = room,
                                     .objects = b->entry.global_objects,
                                     .room_objects = b->entry.room_objects,
                                     .factory_serial = b->entry.factory_serial,
                                     .initializer = &ib,
                                     .resources = &resources};
  gh_om_factory factory = {0};
  C(!gh_om_factory_bind(&factory, &fb, 2));
  gh_enemy202_move *s = calloc(1, sizeof(*s));
  C(s);
  s->enemy = a;
  s->runtime.entry = e;
  s->runtime.motion = m;
  s->runtime.timers = &a->timers;
  s->pending_ai_pc = 0x22a258;
  e->reaction_move = s;
  unsigned sounds = 0;
  for (unsigned hand = 0; hand < 2; hand++) {
    const unsigned part = hand ? 18 : 14;
    s->substate67_stage = hand ? 217 : 216;
    gh_om_r202_dagger_call *call = &s->dagger[hand];
    const gh_actor_motion valid = *m;
    const gh_game_mt before = e->b.init->random;
    const size_t count = factory.count, used = gh_heap_used(b->entry.room_heap);
    const uint8_t serial = *b->entry.factory_serial;
    for (unsigned bad = 0; bad < 9; bad++) {
      gh_om_r202_dagger_call denied = {0};
      unsigned candidate = part;
      if (bad == 0)
        e->resource.source.generation++;
      if (bad == 1)
        candidate = 10; /* The old R202 hand is not an EM65 hand. */
      if (bad == 2)
        m->sequence_time = 34; /* Authored bit2 is not this launch. */
      if (bad == 3)
        m->original_call.release_previous = 0;
      if (bad == 4)
        p[0x2f7] = 1;
      if (bad == 5)
        m->b.borrowed_resource_snapshot_known = 1;
      if (bad == 6)
        m->sequence_offset = word(r + 0x38e4);
      if (bad == 7)
        p[0x3ac] = 0;
      if (bad == 8)
        m->blend_frames = 10;
      C(gh_om_r202_escort_dagger_0026aa30(&denied, &factory, e, &player.view, candidate, NULL, NULL, &pc) ==
        GH_ACTOR_MOTION_UNSUPPORTED);
      C(!denied.stage && !denied.object && factory.count == count &&
        gh_heap_used(b->entry.room_heap) == used && *b->entry.factory_serial == serial &&
        !memcmp(&before, &e->b.init->random, sizeof(before)));
      e->resource.source = source;
      *m = valid;
      put(p + 0x2f4, 0x13100u);
      p[0x3ac] = 1;
      p[0x3ad] = 0;
    }
    /* Positive path reaches the original direct SES1:1E suspension after
   * exactly three jitter words and one real registered37E constructor. */
    C(gh_om_r202_escort_dagger_0026aa30(call, &factory, e, &player.view, part, NULL, NULL, &pc) ==
          GH_ACTOR_MOTION_UNSUPPORTED &&
      pc == 0x2cba48);
    C(call->stage == 3 && !call->complete && call->object && factory.count == count + 1);
    gh_game_mt expected = before;
    uint32_t draw;
    for (unsigned i = 0; i < 3; i++)
      C(!gh_game_mt_next_0030f348(&expected, &draw));
    C(!memcmp(&expected, &e->b.init->random, sizeof(expected)) && gh_om_r704_37e_resource(call->object));
    C(call->object->resource_manager == e->b.room_objects &&
      call->object->resource.bytes == companion.bytes && call->object->view.size == 0x790 &&
      call->object->view.original_vtable214 == 0x42aa98 &&
      ((gh_om382_state *)call->object->initialization)->common.stage == 6);
    uint8_t actor_bytes[0x790];
    memcpy(actor_bytes, call->object->view.bytes, sizeof(actor_bytes));
    const uint8_t issued_serial = *b->entry.factory_serial;
    const size_t issued_heap = gh_heap_used(b->entry.room_heap);
    for (unsigned retry = 0; retry < 2; retry++) {
      C(gh_om_r202_escort_dagger_0026aa30(call, &factory, e, &player.view, part, NULL, NULL, &pc) ==
            GH_ACTOR_MOTION_UNSUPPORTED &&
        pc == 0x2cba48);
      C(factory.count == count + 1 && *b->entry.factory_serial == issued_serial &&
        gh_heap_used(b->entry.room_heap) == issued_heap &&
        !memcmp(actor_bytes, call->object->view.bytes, sizeof(actor_bytes)) &&
        !memcmp(&expected, &e->b.init->random, sizeof(expected)));
    }
    C(gh_om_r202_escort_dagger_0026aa30(call, &factory, e, &player.view, hand ? 14 : 18, NULL, NULL, &pc) ==
      GH_ACTOR_MOTION_BUSY);
    const gh_object_source_witness dart_source = call->object->resource.source;
    call->object->resource.source.generation++;
    C(gh_om_r202_escort_dagger_0026aa30(call, &factory, e, &player.view, part, NULL, NULL, &pc) ==
          GH_ACTOR_MOTION_UNSUPPORTED &&
      pc == 0x26b240);
    C(!memcmp(&expected, &e->b.init->random, sizeof(expected)));
    call->object->resource.source = dart_source;
    C(!gh_om_r202_escort_dagger_0026aa30(call, &factory, e, &player.view, part, r704_launcher_test_sound,
                                         &sounds, &pc) &&
      call->complete && call->stage == 5);
    C(!memcmp(&expected, &e->b.init->random, sizeof(expected)));
    const gh_om382_state *dart = (const gh_om382_state *)call->object->initialization;
    C(word(call->object->view.bytes + 0x2f4) == 0x300 &&
      word(call->object->view.bytes + 0x670) == e->handle && dart->dagger_launched &&
      dart->dagger_owner == e->handle && !memcmp(call->object->view.alias_f0, call->origin, 12) &&
      !memcmp(call->object->view.bytes + 0x640, call->velocity, 12));
    const gh_actor_part *node = NULL;
    C(!gh_actor_model_part_at(model, part, &node) && !memcmp(call->origin, node->alias_f0, 12));
    unsigned rank = 0;
    C(!gh_core_save_game_level_001fa010(e->b.save, e->b.boot_elf, e->b.boot_elf_bytes, &rank) && rank);
    const float speed =
        sqrtf(call->velocity[0] * call->velocity[0] + call->velocity[1] * call->velocity[1] +
              call->velocity[2] * call->velocity[2]);
    C(fabsf(speed - (rank == 5 ? .9f : .6f)) < .000001f);
    C(!gh_enemy_r704_throw31_sound_request(model, &call->sound));
    C(!gh_om_r202_escort_dagger_0026aa30(call, &factory, e, &player.view, part, r704_launcher_test_sound,
                                         &sounds, &pc) &&
      sounds == hand + 1 && factory.count == count + 1);
  }
  C(sounds == 2 && !gh_game_objects_find(e->b.room_objects, 0x37e, &companion) &&
    companion.use_count == refs);
  e->reaction_move = previous;
  C(!gh_om_factory_release(&factory) && !gh_scene_dynamic_release(&dynamic));
  C(!gh_collision_pairs_sweep_002ba250(b->shapes.pairs, &pc) &&
    !gh_collision_pairs_sweep_002ba250(b->shapes.pairs, &pc));
  C(!gh_game_title_player_release(&player));
  C(!gh_game_objects_find(e->b.room_objects, 0x37e, &companion) && companion.use_count == refs &&
    hash(companion.bytes, 7680) == companion_hash);
  memcpy(p, saved_actor, e->object.view.size);
  *m = saved_motion;
  e->resource.source = source;
  e->b.init->random = original_random;
  free(saved_actor);
  free(s);
}

/* Pure caller-certificate probe using the actual registered R704 entry. */
static void verify_r704_periodic_source(gh_enemy_actor *actor, gh_game_init_state *init)
{
  C(actor && init);
  gh_enemy_entry *e = &actor->entry;
  gh_actor_model *m = &e->initialize.model.model;
  uint8_t *p = e->object.view.bytes;
  gh_enemy202_move *s = calloc(1, sizeof(*s));
  C(s);
  const gh_enemy202_move *previous = e->reaction_move;
  const uint32_t flags = word(p + 0x16d4);
  const uint8_t delay = p[0x186c];
  const uint16_t hp = (uint16_t)(word(p + 0x54a) & 65535u);
  const gh_game_mt random = init->random;
  s->runtime.entry = e;
  s->runtime.motion = &actor->motion.motion;
  s->substate67_stage = 32;
  s->r704_periodic_stage = 1;
  put(p + 0x16d4, flags | 0x20000000u);
  p[0x186c] = 0;
  e->reaction_move = s;
  for (unsigned odd = 0; odd < 2; odd++) {
    s->r704_periodic_delay = odd ? 40 : 20;
    s->r704_periodic_sound = (gh_motion_sound_request){
        .model = m, .actor = &e->object.view, .bank = 1, .program = odd ? 0x1e : 0x1f};
    gh_motion_sound_request *q = &s->r704_periodic_sound;
    C(gh_enemy_r704_periodic_sound_request(m, q));
    gh_motion_sound_request copy = *q;
    C(!gh_enemy_r704_periodic_sound_request(m, &copy));
    q->bank = 0;
    C(!gh_enemy_r704_periodic_sound_request(m, q));
    q->bank = 1;
    q->argument8 = 1;
    C(!gh_enemy_r704_periodic_sound_request(m, q));
    q->argument8 = 0;
    s->r704_periodic_delay++;
    C(!gh_enemy_r704_periodic_sound_request(m, q));
    s->r704_periodic_delay--;
    p[0x186c] = 1;
    C(!gh_enemy_r704_periodic_sound_request(m, q));
    p[0x186c] = 0;
    s->r704_periodic_stage = 2;
    C(!gh_enemy_r704_periodic_sound_request(m, q));
    s->r704_periodic_stage = 1;
    put(p + 0x16d4, flags & ~0x20000000u);
    C(!gh_enemy_r704_periodic_sound_request(m, q));
    put(p + 0x16d4, flags | 0x20000000u);
    const gh_object_source_witness source = e->resource.source;
    e->resource.source.generation++;
    C(!gh_enemy_r704_periodic_sound_request(m, q));
    e->resource.source = source;
    const uint8_t *bytes = e->resource.bytes;
    e->resource.bytes++;
    C(!gh_enemy_r704_periodic_sound_request(m, q));
    e->resource.bytes = bytes;
    C(gh_enemy_r704_periodic_sound_request(m, q));
  }
  C(!memcmp(&random, &init->random, sizeof(random)) && hp == (word(p + 0x54a) & 65535u));
  e->reaction_move = previous;
  put(p + 0x16d4, flags);
  p[0x186c] = delay;
  free(s);
}
