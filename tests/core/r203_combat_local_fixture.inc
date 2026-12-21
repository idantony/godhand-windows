/* Local85 birth/duplicate component, reusing genuine R203 EMS and banks.
 * Other SEQ sounds are isolated after authenticating their literal proof. */
typedef struct {
  r203_tail_audio *audio;
  gh_actor_motion *motion;
  unsigned base, count, rejected;
  uint32_t handle;
} r203_combat_local_audio;
static gh_actor_motion_status r203_combat_local_sound(void *opaque, const gh_motion_sound_request *q,
                                                      uint32_t *h, uint32_t *pc)
{
  r203_combat_local_audio *a = opaque;
  gh_sequence_sound_proof proof;
  C(gh_actor_motion_sequence_sound_proof(q, &proof));
  *h = 0;
  *pc = 0;
  if (q->bank != 1 || q->program != (int16_t)a->base)
    return GH_ACTOR_MOTION_OK;
  gh_actor_motion *m = a->motion;
  C(m == q->model->motion_owner);
  gh_game_mt *random = &q->model->enemy_entry->b.init->random;
  const gh_game_mt before = *random;
  const size_t candidate = m->original_call.candidate_offset;
  m->original_call.candidate_offset++;
  C(gh_actor_attached_sound_motion(&a->audio->adapter, q, h, pc) == GH_ACTOR_MOTION_UNSUPPORTED && !*h);
  C(!gh_actor_attached_sound_cancel_request(&a->audio->adapter, q));
  m->original_call.candidate_offset = candidate;
  *random = before;
  a->rejected++;
  const gh_actor_motion_status status = gh_actor_attached_sound_motion(&a->audio->adapter, q, h, pc);
  if (status)
    fprintf(stderr, "R203 agedlocal base%u e%u pc%X\n", a->base, status, *pc);
  C(!status && *h);
  a->handle = *h;
  a->count++;
  return status;
}
static gh_actor_motion_status r203_combat_local_release(void *c, const gh_title_player_view *a,
                                                        int32_t kind, uint32_t mode, uint32_t *pc)
{
  unsigned slot = 0;
  gh_effect_status e = gh_game_effect_release_00306200(c, a, kind, mode, pc, &slot);
  return e ? GH_ACTOR_MOTION_UNSUPPORTED : GH_ACTOR_MOTION_OK;
}
static void verify_r203_combat_local_voice(gh_enemy_ems *owner, const gh_enemy_actor_bindings *b,
                                           gh_dvd_jobs *dvd, gh_enemy_se_banks *banks,
                                           r203_tail_audio *audio, gh_sound_scene *scene)
{
  const gh_effect_release_bindings storage = {b->entry.effects,
                                              b->entry.effects->esp_storage,
                                              b->entry.effects->emitter_storage,
                                              b->entry.effects->esp_storage_bytes,
                                              b->entry.effects->emitter_storage_bytes,
                                              gh_effect_create_actor_match,
                                              b->entry.effects};
  const gh_bundle_entry original_seh = scene->seh;
  scene->seh = (gh_bundle_entry){0}; /* explicit dry PCM component */
  const gh_game_mt original_mt = b->entry.init->random;
  const uint16_t original_heat = (uint16_t)word(b->entry.save.bytes + 0x1c);
  unsigned vectors = 0;
  for (unsigned who = 0; who < 2; who++) {
    gh_game_title_player *root = NULL;
    uint32_t handle;
    gh_enemy_ems_live live = {0};
    C(!gh_enemy_manager_get_00290868(b->entry.init, who ? 2 : 0, &root) && root &&
      !gh_enemy_ems_handle_for_actor(owner, root, &handle) && !gh_enemy_ems_live_at(owner, handle, &live) &&
      live.enemy202);
    gh_enemy_actor *e = live.enemy202;
    gh_actor_motion *m = &e->motion.motion;
    uint8_t *p = root->view.bytes;
    const size_t bytes = root->view.size;
    uint8_t *saved = malloc(bytes);
    C(saved);
    memcpy(saved, p, bytes);
    const gh_actor_motion old = *m;
    gh_enemy_se_banks *old_banks = e->entry.b.banks;
    e->entry.b.banks = banks;
    int32_t bank;
    int ready = 0;
    C(!gh_enemy_se_request_002cb278(banks, b->entry.work, who ? 0x21c : 0x20b, &bank));
    for (unsigned i = 0; i < 100 && !ready; i++)
      C(!gh_dvd_pump(dvd) && !gh_enemy_se_banks_update_002cf440(banks) &&
        !gh_enemy_se_ready_002cb778(banks, bank, &ready));
    C(ready);
    C(!gh_enemy_se_resolve_002cb418(banks, who ? 0x21c : 0x20b, &bank) && bank >= 1);
    for (unsigned row_index = 0; row_index < (who ? 1u : 3u); row_index++)
      for (unsigned hot = 0; hot < 2; hot++)
        for (unsigned alternate = 0; alternate < (who ? 1u : 2u); alternate++) {
          const unsigned heat = hot ? 4000 : 0;
          b->entry.save.bytes[0x1c] = (uint8_t)heat;
          b->entry.save.bytes[0x1d] = (uint8_t)(heat >> 8);
          memcpy(p, saved, bytes);
          *m = old;
          const uint16_t hp = 1;
          memcpy(p + 0x54a, &hp, 2);
          put(p + 0x2f4, who ? 0x4b00 : 0x1500);
          p[0x17c3] = (uint8_t)hot;
          m->b.effect = r203_combat_local_release;
          m->b.context = (void *)&storage;
          r203_combat_local_audio capture = {.audio = audio, .motion = m, .base = who ? 6u : 4u};
          m->b.sound = r203_combat_local_sound;
          m->b.sound_context = &capture;
          gh_frame_random frame = {.policy = GH_FRAME_CHOP_REFERENCE, .auxiliary_word = 99};
          m->b.sequence_random = &frame;
          static const uint16_t rows[] = {0x1db4, 0x1dfc, 0x1e08};
          const unsigned row = who ? 0x1544 : rows[row_index], delta = hot ? 8 : 4;
          gh_actor_motion_call call = {0};
          C(!gh_actor_motion_call_open_parameters_002a8578(&call, m, &m->b, word(m->b.resource + row),
                                                           word(m->b.resource + row + delta), 0, 10,
                                                           2 * hot, 1) &&
            !gh_actor_motion_call_step_002a8578(&call));
          p[0x2f6] = 1;
          gh_game_mt choice;
          uint32_t draw;
          unsigned seed = 0;
          do {
            gh_game_mt_seed_0030f2b0(&choice, ++seed);
            C(!gh_game_mt_next_0030f348(&choice, &draw));
          } while (!who && (draw & 1u) != alternate);
          gh_game_mt_seed_0030f2b0(&b->entry.init->random, seed);
          for (unsigned tick = 0; tick < 16 && !capture.count; tick++) {
            int ended = 0;
            uint32_t pc = 0;
            C(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && !ended);
            C(!gh_actor_motion_sequence_002c7fd0(m, 1, GH_STATIC_BINARY32_REFERENCE, &pc));
          }
          gh_se_voice_info info = {0};
          C(capture.count == 1 && capture.rejected == 1 && capture.handle &&
            !gh_se_voice_query(audio->voices, capture.handle, &info) && info.pending &&
            !info.native_voice && info.bank == bank &&
            info.program == (int16_t)(capture.base + (who ? 0 : alternate)));
          const gh_game_mt pending = b->entry.init->random;
          const uint64_t epoch = e->entry.resource.source.generation;
          e->entry.resource.source.generation++;
          C(gh_se_voice_update(audio->voices) == GH_VOICE_UNSUPPORTED &&
            gh_se_voice_frontier(audio->voices) == 0x2ce588 &&
            !gh_se_voice_query(audio->voices, capture.handle, &info) && info.pending &&
            !info.native_voice && !memcmp(&pending, &b->entry.init->random, sizeof(pending)));
          e->entry.resource.source.generation = epoch;
          /* Exercise the COMPLETE finite parameter/sample chain again on deferred
    * update, then actual PCM submission. Reservation alone missed the
    * unrelated offset0/16k generic85 fallback in the original regression. */
          const gh_voice_status submitted = gh_se_voice_update(audio->voices);
          if (submitted)
            fprintf(stderr, "R203 agedlocal PCM base%u row%X selected%u e%u pc%X\n", capture.base, row,
                    capture.base + (who ? 0 : alternate), submitted, gh_se_voice_frontier(audio->voices));
          C(!submitted && !gh_se_voice_query(audio->voices, capture.handle, &info) && !info.pending &&
            info.native_voice && info.rate == 11025 && info.frames &&
            info.sample_slot == capture.base + (who ? 0 : alternate) &&
            !memcmp(&pending, &b->entry.init->random, sizeof(pending)));
          C(!gh_se_voice_abort_attached_owner(audio->voices, &audio->adapter) &&
            !memcmp(&pending, &b->entry.init->random, sizeof(pending)));
          vectors++;
        }
    memcpy(p, saved, bytes);
    *m = old;
    e->entry.b.banks = old_banks;
    free(saved);
  }
  scene->seh = original_seh;
  b->entry.init->random = original_mt;
  b->entry.save.bytes[0x1c] = (uint8_t)original_heat;
  b->entry.save.bytes[0x1d] = (uint8_t)(original_heat >> 8);
  fprintf(
      stderr,
      "PASS R203 local85 actual3 melee rows+shield4B normal/Heat5 mirrors/4+5variations %u realSEQ births+damaged C1 refusal/original duplicate admission\n",
      vectors);
}
