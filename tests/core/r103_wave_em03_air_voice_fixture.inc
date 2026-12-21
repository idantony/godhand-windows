/* Native stamp6 MD1/C1 and actual EM03.SES PCM. The direct2559F0
 * invocation state is an explicit component input, not a room replay. */
static int check_r103_wave_em03_air_pcm(gh_enemy_ems *owner, gh_game_init_state *init, gh_disc *disc)
{
  gh_game_title_player *actor = NULL;
  gh_enemy_ems_live live = {0};
  uint32_t h;
  CHECK(!gh_enemy_manager_get_00290868(init, 6, &actor) && actor &&
        !gh_enemy_ems_handle_for_actor(owner, actor, &h) && !gh_enemy_ems_live_at(owner, h, &live) &&
        live.enemy202);
  gh_enemy_actor *enemy = live.enemy202;
  gh_enemy_entry *entry = &enemy->entry;
  gh_actor_motion *m = &enemy->motion.motion;
  const gh_actor_motion old = *m;
  const gh_actor_model model = *live.model;
  const gh_object_view resource = entry->resource;
  const gh_game_mt random = init->random;
  uint8_t *p = actor->view.bytes, *saved = malloc(actor->view.size),
          *parts = malloc(model.parts_allocated * 0x220u);
  CHECK(saved && parts && gh_actor_motion_registered_arena_deflect(&m->b));
  memcpy(saved, p, actor->view.size);
  for (unsigned i = 0; i < model.parts_allocated; i++)
    memcpy(parts + i * 0x220u, model.parts[i].bytes, 0x220);
  r103_md2_voice_rig rig = {0};
  CHECK(!r103_md2_voice_open(&rig, disc, live.model));
  gh_enemy_se_banks *banks = entry->b.banks;
  entry->b.banks = rig.banks;
  int32_t bank = -1;
  CHECK(!gh_enemy_se_resolve_002cb418(rig.banks, 0x203, &bank) && bank > 0);
  memcpy(p + 0x2f4, &(uint32_t){0x901}, 4);
  memcpy(p + 0x548, &(uint32_t){0x003e004a}, 4);
  memset(p + 0x424, 0, 4);
  memcpy(p + 0x17ac, &(uint32_t){62}, 4);
  memcpy(p + 0x17b4, &(uint32_t){12}, 4);
  memcpy(p + 0x16d0, &(uint32_t){0x00201002}, 4);
  memcpy(p + 0x16d4, &(uint32_t){0x08000000}, 4);
  p[0x17c3] = 1;
  m->b.effect = r103_md2_release;
  m->b.context = entry->b.effects;
  gh_actor_motion_call bind = {0};
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind, m, &m->b, word(resource.bytes + 0x5d0),
                                                       word(resource.bytes + 0x5d4), 0, 3, 2, 1) &&
        !gh_actor_motion_call_step_002a8578(&bind) && bind.complete);
  for (unsigned cue = 0; cue < 6; cue++) {
    memcpy(p + 0x2f4, &(uint32_t){0x901}, 4);
    memcpy(p + 0x16e8, &(uint32_t){999}, 4);
    memcpy(p + 0x54c, &(uint32_t){0x41200000}, 4);
    const int local = cue < 2 || cue >= 4, program = cue < 2 ? 4 : cue == 2 ? 0xf6 : cue == 3 ? 0xf7 : 0x14;
    linked_voice_random draw = {.selection = cue & 1u};
    linked_voice_environment env = {0};
    uint32_t voice = 0;
    /* The generic direct-voice API has legacy callers and does not promise
   * GH_VOICE_UNSUPPORTED for every malformed actor registration. Test the
   * native recovered C1 admission separately from actual PCM decoding. */
    CHECK(gh_enemy_entry_model_has_registered_resource(live.model) &&
          gh_actor_motion_parameters_supported(&m->b, word(resource.bytes + 0x5d0),
                                               word(resource.bytes + 0x5d4), 0, 3, 2));
    entry->resource.source.generation++;
    CHECK(!gh_enemy_entry_model_has_registered_resource(live.model) &&
          !gh_actor_motion_parameters_supported(&m->b, word(resource.bytes + 0x5d0),
                                                word(resource.bytes + 0x5d4), 0, 3, 2));
    entry->resource = resource;
    m->b.resource++;
    CHECK(!gh_actor_motion_parameters_supported(&m->b, word(resource.bytes + 0x5d0),
                                                word(resource.bytes + 0x5d4), 0, 3, 2));
    m->b.resource = resource.bytes;
    CHECK(!voice && !draw.calls && !memcmp(&random, &init->random, sizeof(random)));
    gh_voice_status status =
        gh_se_voice_request_attached(rig.voices, entry, &voice, live.model, -1, local ? bank : 0, program,
                                     0, 0, linked_voice_probe, &env, linked_voice_draw, &draw, &voice);
    if (status)
      fprintf(stderr, "R103 MD1 air PCM cue%u pc%08X status%u\n", cue, gh_se_voice_frontier(rig.voices),
              status);
    CHECK(!status && voice && draw.calls == (unsigned)local);
    gh_se_voice_info info;
    CHECK(!gh_se_voice_query(rig.voices, voice, &info) && info.pending && !info.native_voice &&
          info.frames);
    CHECK(info.bank == (local ? bank : 0) && (unsigned)info.program == program + (local ? (cue & 1u) : 0) &&
          info.rate == (local      ? 11025u
                        : cue == 2 ? 18000u
                                   : 16000u));
    entry->resource.source.generation++;
    CHECK(gh_se_voice_update(rig.voices) == GH_VOICE_UNSUPPORTED);
    entry->resource = resource;
    /* Pending finite PCM follows the captured epoch after AI changes. */
    memcpy(p + 0x2f4, &(uint32_t){0x1500}, 4);
    CHECK(!gh_se_voice_update(rig.voices) && !gh_se_voice_query(rig.voices, voice, &info) &&
          info.native_voice && !info.pending && !memcmp(&random, &init->random, sizeof(random)) &&
          draw.calls == (unsigned)local);
    CHECK(!gh_se_voice_abort_attached_owner(rig.voices, entry) && !live.model->sound_borrowers);
  }
  entry->b.banks = banks;
  CHECK(!r103_md2_voice_close(&rig));
  entry->resource = resource;
  *m = old;
  *live.model = model;
  memcpy(p, saved, actor->view.size);
  init->random = random;
  for (unsigned i = 0; i < model.parts_allocated; i++)
    memcpy(model.parts[i].bytes, parts + i * 0x220u, 0x220);
  free(saved);
  free(parts);
  puts(
      "PASS R103 MD1 native5D0 air PCM: EM03 4/5/14/15 and CORE F6/F7, single variant draw, separate native generation/resource admission refusals, queued voice epoch retry and AI detach");
  return 0;
}
