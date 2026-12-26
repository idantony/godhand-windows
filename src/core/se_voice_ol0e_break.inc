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
static int ol0e_break_voice_profile(const struct voice *v, int16_t bank, int16_t program, const uint8_t *p,
                                    const uint8_t *sample)
{
  if (!v || !p || bank != 2 || program != 0x2e || v->requested_bank != 2 || v->requested_program != 0x2e ||
      v->info.bank != 2 || v->info.program != 0x2e || v->variants || !ol0e_break_voice_live(v))
    return 0;
  static const uint32_t descriptor[] = {0x002e0002u, 0x02170005u, 0x25au,   0x200000u, 0x7f007fu, 0x5a0040u,
                                        0x80ff00u,   0,           0x30005u, 0x300u,    0xffffu,   0};
  static const uint32_t pcm[] = {0xd360u, 16000u, 0x5fc080ffu, 0};
  return !memcmp(p, descriptor, 48) && (!sample || !memcmp(sample, pcm, 16));
}
