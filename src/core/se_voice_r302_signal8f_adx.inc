/* EM52.SES26 -> AFD0/1 -> AFS0, actual91498-byte stereo ADX.
 * Capture the issued source once; the101-frame wait may replace2504. */
static const sequence_clip *r302_signal8f_adx_clip(const gh_se_voice_engine *s, const struct voice *v)
{
  if (!v->registered_r302_signal8f_adx || v->info.program != 0x26 || !r302_signal8f_profile(v, NULL) ||
      !v->finite_source_known || !v->finite_source.owner || !v->finite_resource ||
      v->finite_resource_bytes != 3859904u ||
      gh_game_objects_validate_source(v->finite_source.owner, &v->finite_source, v->finite_resource,
                                      v->finite_resource_bytes))
    return NULL;
  const char *path = NULL;
  if (gh_audio_external_path(s->registry, v->info.bank, &path) || !path || strcmp(path, "se/em52.afs"))
    return NULL;
  return find_sequence_clip(path, v->info.bank, 0x26);
}
