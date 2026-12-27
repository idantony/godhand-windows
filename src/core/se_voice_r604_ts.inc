/* R604 TS has one E1 and four22 rows. Preserve their separate physical
 * samples/channels/gain; both use ordinary positioned TS lifecycle. */
static int r604_ts_voice_program(const gh_audio_registry *registry, int16_t program, const uint8_t *p)
{
  if (program != 0x22 && program != 0xe1)
    return 0;
  const char *path = NULL;
  if (gh_audio_external_path(registry, 2, &path) || !path || strcmp(path, "se/r604.afs"))
    return 0;
  const int first = program == 0x22;
  const uint32_t exact[12] = {(uint32_t)program << 16 | 2u,
                              first ? 0x04100001u : 0x02120008u,
                              first ? 0x27au : 0x78u,
                              0x200000u,
                              first ? 0x640064u : 0x550055u,
                              0x5a0040u,
                              0,
                              0x40000u,
                              5,
                              0x300u,
                              0xffffu,
                              0};
  return !memcmp(p, exact, 48);
}
