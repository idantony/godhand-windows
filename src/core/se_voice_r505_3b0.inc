#include "game_om35ef.h"
#include "game_om_frame.h"
/*1B34E4's root-attached room2:71. Only the real callback can birth
 *the loop; subsequent position/fade updates retain factory and DAT epoch. */
static int r505_3b0_voice_live(const struct voice *v)
{
  if (!v || !v->registered_r505_3b0 || !v->direct_request || !v->source_owner || v->part_index != -1)
    return 0;
  const gh_object_view *r = &v->r505_3b0_resource;
  if (!r->source.owner || !r->file_extent_known || !r->file_extent || r->file_extent > r->size ||
      gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent))
    return 0;
  if (v->r505_3b0_detached)
    return !v->model;
  const gh_om_factory *f = NULL;
  const gh_om_object *o = gh_om3b0_registered_owner(v->model, &f);
  return o && v->model->work && v->model->work->room == 0x505 && f == v->object_factory &&
         o->handle == v->object_handle && o->resource.bytes == r->bytes &&
         o->resource.file_extent == r->file_extent && same_finite_source(&o->resource.source, &r->source);
}
static int r505_3b0_voice_profile(const struct voice *v, int16_t bank, int16_t program, const uint8_t *row,
                                  const uint8_t *sample)
{
  if (!r505_3b0_voice_live(v) || bank != 2 || program != 0x71 || v->requested_bank != 2 ||
      v->requested_program != 0x71 || v->info.bank != 2 || v->info.program != 0x71 || v->variants ||
      w(row) != 0x00710002u)
    return 0;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ row[i]) * UINT64_C(0x100000001b3);
  return hash == UINT64_C(0x0bc7387ed8cbddfd) &&
         (!sample || (w(sample) == 0x124e0u && w(sample + 4) == 16000u && w(sample + 8) == 0x5fc080ffu &&
                      w(sample + 12) == 1u));
}
static int r505_3b0_pcm_bank(const gh_audio_registry *registry, const struct voice *v)
{
  const char *path = NULL;
  uint8_t row[48];
  gh_sound_span sample, tail;
  return !gh_audio_external_path(registry, 2, &path) && !strcmp(path, "se/r505.afs") &&
         !gh_audio_get_program(registry, 2, 0x71, 0, row) && !memcmp(row, v->descriptor, 48) &&
         !gh_audio_sample_at(registry, 2, h(row + 4), &sample, &tail) && sample.size == 16 &&
         tail.size >= 23424u && r505_3b0_voice_profile(v, 2, 0x71, row, sample.data);
}
