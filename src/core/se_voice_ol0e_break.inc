static int ol0e_break_bank(const gh_audio_registry *registry)
{
  gh_sound_span pr, sys, pcm, afd;
  const char *path = NULL;
  if (gh_audio_bank_views(registry, 2, &pr, &sys, &pcm, &afd) || pr.size != 12736 || sys.size != 256 ||
      pcm.size != 136032 || afd.size != 176 || gh_audio_external_path(registry, 2, &path) || !path ||
      strcmp(path, "se/r700.afs"))
    return 0;
  const gh_sound_span spans[] = {pr, sys, pcm};
  const uint64_t hashes[] = {UINT64_C(0x900426bf2f3129ff), UINT64_C(0xd9302932d0073d1a),
                             UINT64_C(0x104184c1851fe3a6)};
  for (unsigned i = 0; i < 3; i++) {
    uint64_t h = UINT64_C(14695981039346656037);
    for (size_t j = 0; j < spans[i].size; j++)
      h = (h ^ spans[i].data[j]) * UINT64_C(1099511628211);
    if (h != hashes[i])
      return 0;
  }
  return 1;
}
static int ol0e_core_bank(const gh_audio_registry *registry)
{
  gh_sound_span pr, sys, pcm, afd;
  const char *path = NULL;
  if (gh_audio_bank_views(registry, 0, &pr, &sys, &pcm, &afd) || pr.size != 17536 || sys.size != 3072 ||
      pcm.size != 857104 || afd.size != 197120 || gh_audio_external_path(registry, 0, &path) || !path ||
      strcmp(path, "se/core.afs"))
    return 0;
  const gh_sound_span spans[] = {pr, sys, pcm};
  const uint64_t hashes[] = {UINT64_C(0xfb2cd80f9aec6fb6), UINT64_C(0x82c73b0b7c778322),
                             UINT64_C(0xecac3f6baf125494)};
  for (unsigned i = 0; i < 3; i++) {
    uint64_t hash = UINT64_C(14695981039346656037);
    for (size_t j = 0; j < spans[i].size; j++)
      hash = (hash ^ spans[i].data[j]) * UINT64_C(1099511628211);
    if (hash != hashes[i])
      return 0;
  }
  return 1;
}
static int ol0e_break_voice_live(const struct voice *v)
{
  if (!v->registered_ol0e_break || !v->direct_request || !v->source_owner || v->part_index != -1 ||
      !v->model)
    return 0;
  const gh_om_factory *factory = NULL;
  const gh_om_object *o = gh_ol0e_registered_owner(v->model, &factory);
  const gh_object_view *r = &v->ol0e_break_resource;
  return o && factory == v->object_factory && o->handle == v->object_handle &&
         v->model->work->room == 0x700 && o->resource.bytes == r->bytes &&
         o->resource.file_extent == r->file_extent && same_finite_source(&o->resource.source, &r->source) &&
         !gh_game_objects_validate_source(o->resource_manager, &r->source, r->bytes, r->file_extent);
}
static int ol0e_break_voice_profile(const struct voice *v,int16_t bank,int16_t program,
    const uint8_t *p,const uint8_t *sample)
{
  if (!v || !p || !ol0e_break_voice_live(v) || v->requested_bank != bank || v->info.bank != bank ||
      v->info.program != program)
    return 0;
  if (bank == 2 && (program == 0x2d || program == 0x2e) && v->requested_program == program &&
      !v->variants) {
    const uint32_t descriptor[] = {((uint32_t)program << 16) | 2u,
                                   program == 0x2d ? 0x02170004u : 0x02170005u,
                                   program == 0x2d ? 0x54u : 0x25au,
                                   0x200000u,
                                   program == 0x2d ? 0x640064u : 0x7f007fu,
                                   0x5a0040u,
                                   0x80ff00u,
                                   0,
                                   0x30005u,
                                   0x300u,
                                   0xffffu,
                                   0};
    const uint32_t pcm[] = {program == 0x2d ? 0x19410u : 0xd360u, 16000u, 0x5fc080ffu, 0};
    return !memcmp(p, descriptor, 48) && (!sample || !memcmp(sample, pcm, 16));
  }
  /* CORE0A draws once from the original nine SES rows before lookup/retry. */
  if (bank || v->requested_program != 0xa || v->variants != 8 || program < 0xa || program > 0x12)
    return 0;
  static const uint32_t descriptors[9][12] = {{0xa0000u, 0x4060004u, 0x50u, 0x210000u, 0x6e006eu, 0x5a0040u,
                                               0x80ff80u, 0xff0000u, 0x804u, 0x0u, 0xffffu, 0x0u},
                                              {0xb0000u, 0x4060005u, 0x50u, 0x210000u, 0x6e006eu, 0x5a0040u,
                                               0x800080u, 0xff0000u, 0x4u, 0x0u, 0xffffu, 0x0u},
                                              {0xc0000u, 0x4060006u, 0x50u, 0x210000u, 0x6e006eu, 0x5a0040u,
                                               0x800080u, 0xff0000u, 0x4u, 0x0u, 0xffffu, 0x0u},
                                              {0xd0000u, 0x4060007u, 0x50u, 0x210000u, 0x6e006eu, 0x5a0040u,
                                               0x800080u, 0xff0000u, 0x4u, 0x0u, 0xffffu, 0x0u},
                                              {0xe0000u, 0x4060008u, 0x50u, 0x210000u, 0x6e006eu, 0x5a0040u,
                                               0x80ff80u, 0xff0000u, 0x4u, 0x0u, 0xffffu, 0x0u},
                                              {0xf0000u, 0x4060009u, 0x50u, 0x210000u, 0x780078u, 0x5a0040u,
                                               0x80ff80u, 0xff0000u, 0x4u, 0x0u, 0xffffu, 0x0u},
                                              {0x100000u, 0x406000au, 0x50u, 0x210000u, 0x6e006eu,
                                               0x5a0040u, 0x800080u, 0xff0000u, 0x4u, 0x0u, 0xffffu, 0x0u},
                                              {0x110000u, 0x406000bu, 0x50u, 0x210000u, 0x6e006eu,
                                               0x5a0040u, 0x80ff80u, 0xff0000u, 0x4u, 0x0u, 0xffffu, 0x0u},
                                              {0x120000u, 0x406000cu, 0x50u, 0x210000u, 0x730073u,
                                               0x5a0040u, 0x800080u, 0xff0000u, 0x4u, 0x0u, 0xffffu, 0x0u}};
  static const uint32_t samples[9][4] = {
      {0x31220u, 0x5622u, 0x5fc080ffu, 0x0u}, {0x82bc0u, 0x5622u, 0x5fc080ffu, 0x0u},
      {0x841f0u, 0x5622u, 0x5fc080ffu, 0x0u}, {0x56490u, 0x5622u, 0x5fc080ffu, 0x0u},
      {0x54300u, 0x5622u, 0x5fc080ffu, 0x0u}, {0x878b0u, 0x5622u, 0x5fc080ffu, 0x0u},
      {0x88600u, 0x5622u, 0x5fc080ffu, 0x0u}, {0x854b0u, 0x5622u, 0x5fc080ffu, 0x0u},
      {0x86830u, 0x5622u, 0x5fc080ffu, 0x0u}};
  const unsigned index = (unsigned)program - 0xa;
  return !memcmp(p, descriptors[index], 48) && (!sample || !memcmp(sample, samples[index], 16));
}
