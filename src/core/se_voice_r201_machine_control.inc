/* OM359 native1AA510 nonlethal8C and1AA6C0 CORE5B/room87.
 * Capture only synchronous control callbacks; later voices retain issued
 * descriptor/PCM and the existing factory source generation. */
static int r201_machine_control_profile(const struct voice *v, int16_t bank, int16_t program,
                                        const uint8_t *p, const uint8_t *sample)
{
  if (!v || v->registered_r201_machine != 3 || !v->direct_request || v->requested_bank != bank ||
      v->info.bank != bank || v->info.program != program || !v->object_factory || !v->object_handle ||
      !v->r201_machine_resource.bytes || !v->r201_machine_resource.file_extent_known)
    return 0;
  const gh_om_factory *factory = NULL;
  if (v->r201_machine_control_detached) {
    if (v->model || v->part_index != -1)
      return 0;
  } else if (v->part_index != 5 || !r201_machine_voice_owner(v, &factory))
    return 0;
  if (bank == 0) {
    if (v->requested_program != 0x5b || program != 0x5b || v->variants)
      return 0;
  } else if (bank == 2) {
    if ((v->requested_program != 0x87 && v->requested_program != 0x8c) || v->variants != 1 ||
        program < v->requested_program || program > v->requested_program + 1)
      return 0;
  } else
    return 0;
  static const struct {
    uint32_t words[16];
    unsigned bytes;
    uint64_t hash;
  } rows[] = {{{0x870002u, 0x217000bu, 0x254u, 0x220000u, 0x7f007fu, 0x5a0040u, 0x80fe00u, 0x0u, 0x30104u,
                0x300u, 0xffffu, 0x0u, 0x2b80u, 0x4650u, 0x5fc080ffu, 0x0u},
               27920u,
               UINT64_C(0x2a42a8d473504ce0)},
              {{0x880002u, 0x217000cu, 0x254u, 0x220000u, 0x7f007fu, 0x5a0040u, 0x80fe00u, 0x0u, 0x30004u,
                0x300u, 0xffffu, 0x0u, 0x2b80u, 0x4650u, 0x5fc080ffu, 0x0u},
               27920u,
               UINT64_C(0x2a42a8d473504ce0)},
              {{0x8c0002u, 0x406000du, 0x50u, 0x210000u, 0x640064u, 0x5a0040u, 0x100ff00u, 0xff0000u,
                0x104u, 0x0u, 0xffffu, 0x0u, 0xc720u, 0x4650u, 0x5fc080ffu, 0x0u},
               12608u,
               UINT64_C(0xe13ec1c8fc811892)},
              {{0x8d0002u, 0x406000eu, 0x50u, 0x210000u, 0x640064u, 0x5a0040u, 0x100ff00u, 0xff0000u, 0x4u,
                0x0u, 0xffffu, 0x0u, 0x98a0u, 0x4650u, 0x5fc080ffu, 0x0u},
               11888u,
               UINT64_C(0xe0fdd6e34364286f)},
              {{0x5b0000u, 0x4020040u, 0x278u, 0x200000u, 0x7f007fu, 0x5a0040u, 0x100ff00u, 0x50000u, 0x4u,
                0x0u, 0xffffu, 0x0u, 0x436f0u, 0x4650u, 0x5fc080ffu, 0x0u},
               24960u,
               UINT64_C(0x1cc4746392bb4d81)}};
  const unsigned i = bank == 0         ? 4u
                     : program == 0x87 ? 0u
                     : program == 0x88 ? 1u
                     : program == 0x8c ? 2u
                                       : 3u;
  for (unsigned j = 0; j < 12; j++)
    if (w(p + 4 * j) != rows[i].words[j])
      return 0;
  if (sample)
    for (unsigned j = 0; j < 4; j++)
      if (w(sample + 4 * j) != rows[i].words[12 + j])
        return 0;
  return 1;
}
static int r201_machine_control_pcm_bank(const gh_audio_registry *registry, const struct voice *v)
{
  gh_sound_span programs, sys, pcm, afd;
  uint8_t descriptor[48];
  const char *path = NULL;
  const int bank = v->info.bank, program = v->info.program;
  if (gh_audio_bank_views(registry, bank, &programs, &sys, &pcm, &afd) ||
      gh_audio_get_program(registry, bank, program, 0, descriptor) || memcmp(descriptor, v->descriptor, 48))
    return 0;
  if (bank == 2) {
    if (gh_audio_external_path(registry, 2, &path) || !path || strcmp(path, "se/r201.afs") ||
        programs.size != 0x1dc0 || sys.size != 0x100 || pcm.size != 0x29c20 || afd.size != 0x170 ||
        w(programs.data) != 0x98 || w(programs.data + 4) != 0x20)
      return 0;
  } else if (bank != 0 || !gh_audio_startup_ready(registry, 0, 0, 0) || programs.size != 0x4480 ||
             sys.size != 0xc00 || pcm.size != 0xd1410)
    return 0;
  const unsigned slot = h(descriptor + 4);
  if (slot >= sys.size / 16 ||
      !r201_machine_control_profile(v, bank, program, descriptor, sys.data + 16u * slot))
    return 0;
  const unsigned bytes = bank == 0                            ? 24960u
                         : program == 0x87 || program == 0x88 ? 27920u
                         : program == 0x8c                    ? 12608u
                                                              : 11888u;
  const uint64_t expected = bank == 0                            ? UINT64_C(0x1cc4746392bb4d81)
                            : program == 0x87 || program == 0x88 ? UINT64_C(0x2a42a8d473504ce0)
                            : program == 0x8c                    ? UINT64_C(0xe13ec1c8fc811892)
                                                                 : UINT64_C(0xe0fdd6e34364286f);
  const unsigned offset = w(sys.data + 16u * slot);
  if (offset > pcm.size || bytes > pcm.size - offset)
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned j = 0; j < bytes; j++)
    hash = (hash ^ pcm.data[offset + j]) * UINT64_C(1099511628211);
  return hash == expected;
}
