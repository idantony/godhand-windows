/* Registered R400 actor and real startup CORE29 PCM. This is the
 * public audio request consumer, not a claim to replay its SEQ producer. */
static void check_r400_core29_door_fade(r400_wake_rig *r)
{
  gh_actor_model *model = &r->actor->entry.initialize.model.model;
  gh_motion_sound_request request = {
      .model = model, .actor = &r->actor->entry.object.view, .bank = 0, .program = 0x29};
  const gh_game_mt old_random = r->actor->entry.b.init->random;
  const unsigned old_draws = r->draws;
  uint32_t handle = 0;
  gh_se_voice_info info = {0};
  gh_voice_status status = gh_se_voice_request_attached(r->voices, &request, &request, model, -1, 0, 0x29,
                                                        0, 0, r400_wake_env, r, r400_wake_draw, r, &handle);
  if (status)
    fprintf(stderr, "R400 CORE29 request stamp%u pc%X\n", r->actor->entry.request.entry_number,
            gh_se_voice_frontier(r->voices));
  C(!status && handle && !gh_se_voice_update(r->voices) && !gh_se_voice_query(r->voices, handle, &info) &&
    !info.pending && info.native_voice && info.frames == 30060 && info.rate == 16000);
  const uint16_t pitch = info.pitch_q12;
  const uint64_t generation = r->actor->entry.resource.source.generation;
  const uint32_t dependency = word(model->root.bytes + 0x564);
  gh_actor_model *identity = model->native_identity;
  r->fade_probe = 1;
  for (unsigned bad = 0; bad < 3; bad++) {
    if (!bad)
      r->actor->entry.resource.source.generation++;
    if (bad == 1)
      put(model->root.bytes + 0x564, dependency ^ 1u);
    if (bad == 2)
      model->native_identity = NULL;
    C(gh_se_voice_update(r->voices) != GH_VOICE_OK);
    r->actor->entry.resource.source.generation = generation;
    put(model->root.bytes + 0x564, dependency);
    model->native_identity = identity;
  }
  C(!gh_se_voice_update(r->voices) && !gh_se_voice_query(r->voices, handle, &info) && info.native_voice &&
    !info.pending && info.pitch_q12 == pitch);
  C(!gh_se_voice_detach_actor_002ce488(r->voices, model) && !gh_se_voice_query(r->voices, handle, &info) &&
    !info.attached_model && info.native_voice);
  C(!gh_se_voice_update(r->voices) && !gh_se_voice_query(r->voices, handle, &info) && info.native_voice &&
    info.pitch_q12 == pitch);
  C(!gh_se_voice_abort_attached_owner(r->voices, &request));
  r->fade_probe = 0;
  r->draws = old_draws;
  r->actor->entry.b.init->random = old_random;
  fprintf(
      stderr,
      "PASS real R400 stamp%u CORE29 PCM30060/16000 fade, generation/TXE/identity refusals and detach keeps PCM/pitch\n",
      r->actor->entry.request.entry_number);
}
