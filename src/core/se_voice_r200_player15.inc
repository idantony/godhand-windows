#include "game_actor_motion_r200_em1a_pair.h"
/* Actual PL15 borrowed1474/147C CORE cues; retain the lender epoch
 * in the existing paired-player voice fields after C1 has moved on. */
static int r200_player15_voice_parameters(const struct voice *v, const uint8_t *sample)
{
  if (!v || !v->source_owner || v->direct_request || v->part_index != -1 || v->requested_bank)
    return 0;
  const unsigned request = (unsigned)v->requested_program, bank = (unsigned)v->info.bank,
                 program = (unsigned)v->info.program;
  if (!((request == 0x46 && bank == 0 && (program == 70 || program == 71) && v->variants == 1) ||
        (request == 0x50 && bank == 0 && program == 80 && !v->variants) ||
        (request == 0xcd && bank == 3 && program == 5 && !v->variants) ||
        (request == 0xd6 && bank == 3 && program == 14 && !v->variants)))
    return 0;
  static const struct {
    unsigned bank, program;
    uint32_t descriptor[12], sample[4];
  } rows[] = {{0u,
               70u,
               {0x460000u, 0x21c002fu, 0x41u, 0x200000u, 0x190019u, 0x5a0040u, 0x100ff00u, 0x0u, 0x105u,
                0x400u, 0xffffu, 0x0u},
               {0x89480u, 0x36b0u, 0x5fc080ffu, 0x0u}},
              {0u,
               71u,
               {0x470000u, 0x21c0030u, 0x41u, 0x200000u, 0x190019u, 0x5a0040u, 0x100ff00u, 0x0u, 0x5u,
                0x400u, 0xffffu, 0x0u},
               {0x89af0u, 0x36b0u, 0x5fc080ffu, 0x0u}},
              {0u,
               80u,
               {0x500000u, 0x4200038u, 0x50u, 0x200000u, 0x640064u, 0x5a0040u, 0x80ff80u, 0x0u, 0x5u,
                0x300u, 0xffffu, 0x0u},
               {0xe6d0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
              {3u,
               5u,
               {0x50003u, 0xf0005u, 0x50u, 0x210000u, 0x7f007fu, 0x5a0040u, 0xff00ff00u, 0xff0000u, 0x5u,
                0x0u, 0xffffu, 0x0u},
               {0x3540u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
              {3u,
               14u,
               {0xe0003u, 0xf000du, 0x55u, 0x210000u, 0x780078u, 0x5a0040u, 0x0u, 0xff0000u, 0x5u, 0x0u,
                0xffffu, 0x0u},
               {0x8d80u, 0x2b11u, 0x5fcb80ffu, 0x0u}}};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); ++i)
    if (bank == rows[i].bank && program == rows[i].program &&
        !memcmp(v->descriptor, rows[i].descriptor, 48) && (!sample || !memcmp(sample, rows[i].sample, 16)))
      return 1;
  return 0;
}
static int r704_player_hold_parameters(const struct voice *, const uint8_t *);
static const gh_enemy_entry *r200_player15_voice_birth(const struct voice *v,
                                                       const gh_sequence_sound_proof *o)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = m ? m->b.borrowed_resource_entry : NULL;
  if (!o || !e || !r704_player_hold_parameters(v, NULL) || !gh_r200_em1a_player15_bound(m) ||
      v->request_key != &m->pending_sound || o->model != model || o->resource != e->resource.bytes ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_bank || o->source_flags || o->variations || o->program != v->requested_program)
    return NULL;
  const gh_motion_sound_request *q = (const gh_motion_sound_request *)v->request_key;
  if (q->model != model || !q->actor || q->actor->bytes != model->root.bytes || q->part || q->other_actor ||
      q->argument7 || q->argument8 || (q->sequence_surface && o->source_program != 0x46))
    return NULL;
  const unsigned row = model->root.bytes[0x2f6] == 1 ? 0x1474 : 0x147c;
  static const uint16_t records[][4] = {{0x1474, 0, 44, 0xcd}, {0x1474, 1, 49, 0x46}, {0x1474, 2, 55, 0x46},
                                        {0x1474, 3, 64, 0x46}, {0x147c, 0, 4, 0xd6},  {0x147c, 1, 23, 0x50},
                                        {0x147c, 2, 53, 0x50}};
  for (unsigned i = 0; i < sizeof(records) / sizeof(records[0]); ++i) {
    const uint16_t *r = records[i];
    if (row != r[0] || o->record_index != r[1] || o->source_program != r[3])
      continue;
    const uint8_t literal[12] = {
        (uint8_t)r[2], (uint8_t)(r[2] >> 8), (uint8_t)r[3], (uint8_t)(r[3] >> 8), 0, 0, 0, 0, 0, 0, 0, 0};
    return !memcmp(q->sequence_record, literal, 12) ? e : NULL;
  }
  return NULL;
}
