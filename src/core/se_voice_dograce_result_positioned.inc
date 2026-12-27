/* Original1EB438/478: independent positioned CORE result voice. */
gh_voice_status gh_se_voice_request_dograce_result_002cb968(gh_se_voice_engine *s, const void *owner,
                                                            gh_se_positioned_authorize authorize,
                                                            int16_t program, const float position[4],
                                                            gh_se_attached_probe probe, void *context,
                                                            gh_game_mt *random, uint32_t *handle)
{
  if (!s || !owner || !authorize || !position || !probe || !random || !handle)
    return GH_VOICE_ARGUMENT;
  *handle = 0;
  s->frontier = 0;
  if ((program != 0x35 && program != 0x38) || !authorize(owner, program, position))
    return unsupported(s, 0x2cb968);
  unsigned slot = 0;
  while (slot < 64 && s->voices[slot].used)
    ++slot;
  if (slot == 64)
    return GH_VOICE_OK;
  for (unsigned i = 0; i < 4; i++)
    if (!isfinite(position[i]))
      return unsupported(s, 0x2cde28);
  gh_game_mt next = *random;
  int16_t selected = program;
  uint8_t initial[48];
  if (gh_audio_get_program(s->registry, 0, program, 0, initial))
    return unsupported(s, 0x374cb8);
  if (!rank_origin_descriptor((unsigned)program, initial))
    return unsupported(s, 0x2cdff0);
  if (program == 0x35) {
    uint32_t word;
    if (gh_game_mt_next_0030f348(&next, &word))
      return unsupported(s, 0x31cfe0);
    selected += (int16_t)(word & 1u);
  }
  struct voice v = {.part_index = -1,
                    .requested_bank = 0,
                    .requested_program = program,
                    .registered_dograce_result = 1,
                    .probe = probe,
                    .probe_context = context,
                    .info = {.bank = 0, .program = selected, .channel = NONE, .position_mode = 2}};
  if (gh_audio_get_program(s->registry, 0, selected, 0, v.descriptor))
    return unsupported(s, 0x374cb8);
  if (!dograce_result_positioned_pcm(s, &v, NULL))
    return unsupported(s, 0x2cdff0);
  memcpy(v.info.source_position, position, 16);
  v.info.source_position[1] += 1.3f;
  v.flags18 = v.descriptor[0x20] | (uint32_t)v.descriptor[0x24] << 8;
  v.flags1c = v.descriptor[0x25] | (uint32_t)v.descriptor[0x26] << 8;
  if (v.flags1c & 6u)
    v.flags1c |= 1u;
  gh_voice_status status = prepare_pcm(s, 0, selected, v.descriptor, &v);
  if (status)
    return status;
  v.used = 1;
  v.priority = v.descriptor[8];
  v.group_first = v.descriptor[6];
  v.group_count = (uint8_t)(v.descriptor[7] + 1);
  v.replace_equal = 1;
  if (!++s->serial)
    ++s->serial;
  v.info.original_handle = s->serial;
  v.next = s->head;
  s->voices[slot] = v;
  s->head = (int)slot;
  *random = next;
  *handle = s->serial;
  return GH_VOICE_OK;
}
