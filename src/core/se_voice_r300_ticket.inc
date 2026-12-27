#include "game_om3b3.h"
/* The synchronous producer proves the original 1B4068 / 5430 / 1B45E8
 * request. Updates retain the factory handle and DAT epoch, not its phase. */
static int r300_ticket_voice_live(const struct voice *v)
{
  if (!v || !v->registered_r300_ticket || !v->direct_request || !v->source_owner || v->part_index != -1)
    return 0;
  const gh_object_view *r = &v->r300_ticket_resource;
  if (!r->source.owner || !r->file_extent_known || r->file_extent > r->size ||
      gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent))
    return 0;
  if (v->r300_ticket_detached)
    return !v->model;
  const gh_om_factory *f = NULL;
  const gh_om_object *o = gh_om3b3_registered_owner(v->model, &f);
  return o && f == v->object_factory && o->handle == v->object_handle && o->resource.bytes == r->bytes &&
         o->resource.file_extent == r->file_extent && same_finite_source(&o->resource.source, &r->source);
}
static int r300_ticket_voice_profile(const struct voice *v, int16_t bank, int16_t program,
                                     const uint8_t *row, const uint8_t *sample)
{
  if (!r300_ticket_voice_live(v) || bank != v->requested_bank || bank != v->info.bank ||
      program != v->info.program)
    return 0;
  if (bank == 2) {
    if (v->requested_program == 0xab) {
      if (program != 0xab || v->variants)
        return 0;
    } else if (v->requested_program == 0x89 || v->requested_program == 0x8e) {
      if (v->variants != 1 || program < v->requested_program || program > v->requested_program + 1)
        return 0;
    } else
      return 0;
  } else if (bank || v->requested_program != 0xa || v->variants != 8 || program < 0xa || program > 0x12)
    return 0;
  static const struct {
    int16_t bank, program;
    uint64_t hash;
    uint32_t offset, rate, adsr, loop;
  } rows[] = {
      {2, 0x89, UINT64_C(0x42a2c8ec7d183a50), 0x4340, 18000, 0x5fc080ff, 0},
      {2, 0x8a, UINT64_C(0xa9d886b40b16a1b2), 0x71c0, 18000, 0x5fc080ff, 0},
      {2, 0x8e, UINT64_C(0x62c04695a19bb8b8), 0x4340, 18000, 0x5fc080ff, 0},
      {2, 0x8f, UINT64_C(0x7ffce2675902d0de), 0x71c0, 18000, 0x5fc080ff, 0},
      {2, 0xab, UINT64_C(0x9fe8f977c90d1082), 0xb530, 16000, 0x5fc080ff, 1},
      {0, 0xa, UINT64_C(0xe2847937c552ebdc), 0x31220, 22050, 0x5fc080ff, 0},
      {0, 0xb, UINT64_C(0x88a845044fbbbc98), 0x82bc0, 22050, 0x5fc080ff, 0},
      {0, 0xc, UINT64_C(0xa3ec603296a9887f), 0x841f0, 22050, 0x5fc080ff, 0},
      {0, 0xd, UINT64_C(0xc4d68cacf3f9333e), 0x56490, 22050, 0x5fc080ff, 0},
      {0, 0xe, UINT64_C(0xca4a5c1294cd0a98), 0x54300, 22050, 0x5fc080ff, 0},
      {0, 0xf, UINT64_C(0xe6bbe794c0a9a101), 0x878b0, 22050, 0x5fc080ff, 0},
      {0, 0x10, UINT64_C(0x4af3847f232d91db), 0x88600, 22050, 0x5fc080ff, 0},
      {0, 0x11, UINT64_C(0x3a0c218e80fceaa3), 0x854b0, 22050, 0x5fc080ff, 0},
      {0, 0x12, UINT64_C(0xd6cdfd9492602f71), 0x86830, 22050, 0x5fc080ff, 0},
  };
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ row[i]) * UINT64_C(1099511628211);
  if (w(row) != ((uint32_t)(uint16_t)program << 16 | (uint16_t)bank))
    return 0;
  for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); i++)
    if (bank == rows[i].bank && program == rows[i].program)
      return hash == rows[i].hash &&
             (!sample || (w(sample) == rows[i].offset && w(sample + 4) == rows[i].rate &&
                          w(sample + 8) == rows[i].adsr && w(sample + 12) == rows[i].loop));
  return 0;
}
static int r300_ticket_pcm_bank(const gh_audio_registry *registry, const struct voice *v)
{
  if (!v)
    return 0;
  const char *path = NULL;
  uint8_t row[48];
  gh_sound_span sample, tail;
  return !gh_audio_external_path(registry, v->info.bank, &path) &&
         !strcmp(path, v->info.bank ? "se/r300.afs" : "se/core.afs") &&
         !gh_audio_get_program(registry, v->info.bank, v->info.program, 0, row) &&
         !memcmp(row, v->descriptor, 48) &&
         !gh_audio_sample_at(registry, v->info.bank, h(row + 4), &sample, &tail) && sample.size == 16 &&
         r300_ticket_voice_profile(v, v->info.bank, v->info.program, row, sample.data);
}
