#include "game_actor_motion_em26_32.h"
#include "game_actor_motion_em26_stun.h"
#include "game_enemy_em26_32.h"
static int em26_32_recovery_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                  const uint8_t *sample)
{
  if (!v || o || !v->direct_request || v->part_index != -1 || v->requested_bank || v->info.bank ||
      v->requested_program != 0x8c || v->info.program != 0x8c || v->variants ||
      w(v->descriptor) != 0x008c0000u)
    return 0;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(0x100000001b3);
  static const uint32_t pcm[] = {0x80ad0, 0x36b0, 0x5fc080ff, 0};
  if (hash != UINT64_C(0x483de254e9955886) || (sample && memcmp(sample, pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  return gh_enemy_em26_32_recovery_sound_request(v->model, (const gh_motion_sound_request *)v->request_key);
}

/* Original22A3F8 literal SEQ records. Normalized AA retains its source
 * record while resolving logical bank1 through the registered actor bank. */
static int em26_32_voice(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!v || !m || !gh_em26_32_resource(&m->b) || !v->source_owner || v->direct_request ||
      v->part_index != -1)
    return 0;
  const unsigned bank = v->info.bank > 0, prog = (uint16_t)v->info.program;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(0x100000001b3);
  static const struct {
    unsigned bank, prog;
    uint64_t hash;
    uint32_t pcm[4];
  } profiles[] = {{1, 4, UINT64_C(0xbec7c2fe8bd4071b), {0x6d50, 0x2b11, 0x5fcb80ff, 0}},
                  {1, 5, UINT64_C(0x99c46d78cea3c39b), {0x7c50, 0x2b11, 0x5fcb80ff, 0}},
                  {1, 4, UINT64_C(0x3a9d3a0d06fee535), {0x3c0, 0x3e80, 0x5fcb80ff, 0}},
                  {1, 5, UINT64_C(0xc6f2746d6c231b71), {0x1630, 0x3e80, 0x5fcb80ff, 0}},
                  {1, 17, UINT64_C(0x235ab4ea801d3d35), {0x380d0, 0x4650, 0x5fcb80ff, 0}},
                  {0, 0x83, UINT64_C(0xd8fd14e204d133ee), {0xa0690, 0x3e80, 0x5fc080ff, 0}}};
  unsigned i;
  for (i = 0; i < sizeof(profiles) / sizeof(profiles[0]); i++)
    if (bank == profiles[i].bank && prog == profiles[i].prog && hash == profiles[i].hash)
      break;
  if (i == sizeof(profiles) / sizeof(profiles[0]) ||
      w(v->descriptor) != (prog << 16 | (uint16_t)v->info.bank) ||
      (sample && memcmp(sample, profiles[i].pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  if (!o || v->request_key != &m->pending_sound || o->model != model || o->resource != m->b.resource ||
      o->resource_bytes != model->enemy_entry->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_flags || o->variations)
    return 0;
  gh_sequence_sound_proof actual;
  if (!gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) || actual.resource != o->resource ||
      actual.resource_bytes != o->resource_bytes || actual.sequence_offset != o->sequence_offset ||
      actual.record_index != o->record_index)
    return 0;
  const uint8_t *r = m->pending_sound.sequence_record;
  const unsigned frame = h(r), source = h(r + 2),
                 row = gh_em26_32_bound(m) ? gh_em26_32_row(m) : gh_em26_stun_row(m);
  if (w(r + 4) || w(r + 8) != (unsigned)o->source_bank || source != (uint16_t)o->source_program ||
      o->program != v->requested_program || v->requested_bank != v->info.bank)
    return 0;
  if (o->source_bank == 1)
    return row == 0xe0c && frame == 14 && source == 4 && o->bank == 1 && o->program == 4 &&
           v->variants == 1 && (prog == 4 || prog == 5);
  if (o->source_bank)
    return 0;
  if (source == 0xaa)
    return o->bank == 1 && o->program == 17 && prog == 17 && !v->variants &&
           ((row == 0xf1c &&
             (frame == 18 || frame == 24 || frame == 48 || frame == 59 || frame == 70 || frame == 78)) ||
            (row == 0xe0c && frame == 18) ||
            (row == 0xe1c &&
             (frame == 40 || frame == 52 || frame == 60 || frame == 71 || frame == 81 || frame == 99)));
  return source == 0x83 && !o->bank && o->program == 0x83 && prog == 0x83 && !v->variants &&
         ((row == 0xe0c && (frame == 32 || frame == 39)) || (row == 0xe14 && (frame == 4 || frame == 12)) ||
          (row == 0xe1c && (frame == 5 || frame == 16 || frame == 30)));
}
