#include "enemy_se_banks.h"
#include "dvd_jobs.h"
typedef struct {
  gh_se_voice_engine *voices;
  gh_enemy_se_banks *banks;
  gh_enemy_actor *enemy;
  linked_voice_environment environment;
  linked_voice_random random;
  unsigned checked, calls;
  uint32_t handle;
} md2_jump_audio_probe;
static gh_actor_motion_status md2_jump_audio_call(void *opaque, const gh_motion_sound_request *cue,
                                                  uint32_t *out, uint32_t *pc)
{
  md2_jump_audio_probe *a = opaque;
  gh_enemy_actor *enemy = a->enemy;
  gh_enemy_entry *e = &enemy->entry;
  gh_enemy202_move *move = (gh_enemy202_move *)e->reaction_move;
  gh_actor_motion *m = &enemy->motion.motion;
  CHECK(move && move->pending_ai_pc == 0x254450 && move->state1_phase == 10 &&
        cue == &move->reaction_sound && cue->model == &e->initialize.model.model &&
        cue->actor == &e->object.view && cue->bank == 1 && !cue->program && !cue->sequence_owner &&
        !cue->part && !cue->other_actor);
  int32_t bank = -1;
  CHECK(!gh_enemy_se_resolve_002cb418(a->banks, 0x20a, &bank) && bank >= 1);
  if (!a->checked++) {
    const gh_actor_motion original = *m;
    const gh_object_view resource = e->resource;
    const uint32_t pending = move->pending_ai_pc, phase = move->state1_phase;
    const uint8_t mirror = e->object.view.bytes[0x17c3];
    const unsigned paid = word(e->object.view.bytes + 0x17b4);
    for (unsigned bad = 0; bad < 8; ++bad) {
      const void *key = cue;
      int16_t program = 0;
      gh_motion_sound_request copy = *cue;
      uint32_t h = 0;
      if (!bad)
        move->pending_ai_pc = 0x2580b8;
      if (bad == 1)
        move->state1_phase = 9;
      if (bad == 2)
        key = &copy;
      if (bad == 3)
        program = 1;
      if (bad == 4)
        m->original_call.release_previous = 0;
      if (bad == 5)
        e->resource.source.generation++;
      if (bad == 6)
        e->object.view.bytes[0x17c3] ^= 1;
      if (bad == 7)
        memcpy(e->object.view.bytes + 0x17b4, &(uint32_t){3}, 4);
      const gh_voice_status status = gh_se_voice_request_attached(
          a->voices, a, key, cue->model, -1, (int16_t)bank, program, 0, 0, linked_voice_probe,
          &a->environment, linked_voice_draw, &a->random, &h);
      CHECK(status && !h && !gh_se_voice_abort_attached_owner(a->voices, a) &&
            !cue->model->sound_borrowers);
      *m = original;
      e->resource = resource;
      move->pending_ai_pc = pending;
      move->state1_phase = phase;
      e->object.view.bytes[0x17c3] = mirror;
      memcpy(e->object.view.bytes + 0x17b4, &paid, 4);
    }
  }
  a->random.calls = 0;
  CHECK(!gh_se_voice_request_attached(a->voices, a, cue, cue->model, -1, (int16_t)bank, 0, 0, 0,
                                      linked_voice_probe, &a->environment, linked_voice_draw, &a->random,
                                      &a->handle) &&
        a->handle);
  ++a->calls;
  *out = 0;
  *pc = 0x2cba48;
  return GH_ACTOR_MOTION_CALLEE;
}
/* Use the actual paused254958 Move callback and original DVD bank manager.
 * No invented voice flags or synthetic descriptor/PCM publication. */
static int check_r103_md2_jump_voice(gh_enemy202_move *move, gh_enemy_actor *enemy,
                                     gh_game_title_player *player, gh_disc *disc, const void *elf,
                                     size_t elf_size)
{
  gh_enemy_entry *e = &enemy->entry;
  gh_actor_model *model = &e->initialize.model.model;
  gh_actor_motion *m = &enemy->motion.motion;
  const gh_actor_motion old = *m;
  const gh_enemy_se_banks *old_banks = e->b.banks;
  gh_audio_registry *registry = NULL;
  gh_audio_output *output = NULL;
  int32_t native;
  gh_sound_control control = {0};
  gh_se_mix mix;
  gh_se_voice_engine *voices = NULL;
  CHECK(!gh_audio_registry_create(&registry) && !gh_audio_startup_load(registry, disc) &&
        !gh_audio_output_create(&output, &native) && !gh_audio_output_set_gain(output, 0) &&
        !gh_sound_control_from_startup(&control, disc, registry) &&
        !gh_se_mix_boot_defaults_002c9e78(&mix, 0, GH_SE_DSP_NATIVE_LINEAR_REFERENCE) &&
        !gh_se_voice_create(registry, output, &mix, &voices) &&
        !gh_se_voice_bind_pitch_reference(voices, disc));
  gh_dvd_jobs dvd;
  gh_dvd_jobs_init(&dvd, disc);
  gh_enemy_se_banks *banks = NULL;
  gh_enemy_se_bindings bindings = {.control = &control,
                                   .registry = registry,
                                   .disc = disc,
                                   .dvd = &dvd,
                                   .default_heap = enemy->b.default_heap,
                                   .room_heap = e->b.room_heap,
                                   .voices = voices};
  CHECK(!gh_enemy_se_banks_from_startup(&bindings, &banks));
  /* The outer arena intentionally disables automatic room bank loading.
  * Load this isolated voice rig without changing the live room flags. */
  gh_boot_work loading = *e->b.work;
  uint32_t flags = word((const uint8_t *)&loading + 0x5e4) & ~0x20000000u;
  memcpy((uint8_t *)&loading + 0x5e4, &flags, sizeof(flags));
  int32_t slot = -1;
  CHECK(!gh_enemy_se_request_002cb278(banks, &loading, 0x20a, &slot) && slot > 0);
  int ready = 0;
  for (unsigned pump = 0; pump < 1024 && !ready; ++pump) {
    CHECK(!gh_dvd_pump(&dvd) && !gh_enemy_se_banks_update_002cf440(banks) &&
          !gh_enemy_se_ready_002cb778(banks, slot, &ready));
  }
  CHECK(ready && gh_enemy_se_banks_uses_registry(banks, registry));
  e->b.banks = banks;
  md2_jump_audio_probe probe = {.voices = voices, .banks = banks, .enemy = enemy};
  m->b.sound = md2_jump_audio_call;
  m->b.sound_context = &probe;
  const gh_actor_motion active = *m;
  const gh_game_mt game_rng = e->b.init->random;
  for (unsigned pick = 0; pick < 3; ++pick) {
    probe.random.selection = pick;
    probe.handle = 0;
    CHECK(gh_enemy202_move_00208be0(move, enemy, &player->view, elf, elf_size) == GH_ACTOR_MOTION_CALLEE &&
          move->frontier == 0x2cba48 && move->state1_phase == 10 && move->pending_ai_pc == 0x254450 &&
          !e->reaction_move && probe.handle && probe.random.calls == 1 &&
          !memcmp(&game_rng, &e->b.init->random, sizeof(game_rng)));
    gh_se_voice_info info;
    CHECK(!gh_se_voice_query(voices, probe.handle, &info) && info.pending && !info.native_voice &&
          info.program == (int16_t)pick && info.sample_slot == pick && info.rate == 11025 &&
          model->sound_borrowers == 1);
    const gh_object_source_witness witness = e->resource.source;
    e->resource.source.generation++;
    CHECK(gh_se_voice_update(voices) && !gh_se_voice_query(voices, probe.handle, &info) && info.pending &&
          !info.native_voice);
    e->resource.source = witness;
    CHECK(!gh_se_voice_update(voices) && !gh_se_voice_query(voices, probe.handle, &info) && !info.pending &&
          info.native_voice && probe.random.calls == 1 &&
          !memcmp(&game_rng, &e->b.init->random, sizeof(game_rng)));
    CHECK(!gh_se_voice_update(voices) && probe.random.calls == 1 &&
          !gh_se_voice_abort_attached_owner(voices, &probe) && !model->sound_borrowers);
    *m = active;
  }
  CHECK(probe.calls == 3 && probe.checked == 3);
  *m = old;
  e->b.banks = (gh_enemy_se_banks *)old_banks;
  CHECK(!gh_enemy_se_release_002cf310(banks, slot) && !gh_enemy_se_banks_destroy(banks));
  gh_se_voice_destroy(voices);
  gh_audio_output_destroy(output);
  gh_audio_registry_destroy(registry);
  puts(
      "PASS actual254958 MD2 jump callback: pc/phase/key/program/C1/epoch/mirror/paid negatives, real DVD EM0A bank0/1/2 PCM pending->epoch reject->live, one voice draw and unchanged gameMT");
  return 0;
}
