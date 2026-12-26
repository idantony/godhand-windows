#include "game_enemy_damage.h"
/* EM24's registered OM364 Take30/50 uses the original 1710/1718/1720
 * release-previous tracks. A selected local1 still belongs to the local0 request. */
static int r700_em24_grenade_air_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                       const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !m || m->b.model != model || !gh_r700_em24_recovery_binding(&m->b) || !v->source_owner ||
      v->part_index != -1 || v->requested_bank != v->info.bank)
    return 0;
  const unsigned bank = v->info.bank > 0, base = (uint16_t)v->requested_program,
                 program = (uint16_t)v->info.program;
  if (bank ? (base || v->variants != 1 || program > 1) : (v->variants || program != base))
    return 0;
  static const struct {
    unsigned bank, program;
    uint64_t hash;
    uint32_t pcm[4];
  } rows[] = {{1, 0, UINT64_C(0x0bd908adf639f13b), {0x4f40, 0x2b11, 0x5fcb80ff, 0}},
              {1, 1, UINT64_C(0x60a3d01892475785), {0x55f0, 0x2b11, 0x5fcb80ff, 0}},
              {0, 0xb4, UINT64_C(0x660157c4c8f01ac2), {0xe6d0, 0x3e80, 0x5fc080ff, 0}},
              {0, 0x8d, UINT64_C(0x9145ef4a3542c459), {0x95340, 0x3e80, 0x5fc080ff, 0}},
              {0, 0xae, UINT64_C(0xf3ace97749d8b408), {0x9a790, 0x36b0, 0x5fc080ff, 0}},
              {0, 0xaf, UINT64_C(0x9a2c52240882a51f), {0x9ff70, 0x36b0, 0x5fc080ff, 0}},
              {0, 0xbb, UINT64_C(0x3143a01ed35574b5), {0x9c240, 0x36b0, 0x5fc080ff, 0}},
              {0, 0xb8, UINT64_C(0x0462b72c997cce10), {0x9e000, 0x36b0, 0x5fc080ff, 0}},
              {0, 0xb2, UINT64_C(0x9df7c12dd1c7545c), {0x99ee0, 0x36b0, 0x5fc080ff, 0}}};
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(1099511628211);
  unsigned i;
  for (i = 0; i < sizeof(rows) / sizeof(*rows); i++)
    if (rows[i].bank == bank && rows[i].program == program && rows[i].hash == hash)
      break;
  if (i == sizeof(rows) / sizeof(*rows) || w(v->descriptor) != (program << 16 | (uint16_t)v->info.bank) ||
      (sample && memcmp(sample, rows[i].pcm, 16)))
    return 0;
  /* This bit is minted by the existing finite service only after the exact
  * synchronous request/SEQ proof below. Deferred PCM keeps its source epoch. */
  if (v->registered_finite_voice)
    return 1;
  if (v->direct_request)
    return bank && !o &&
           gh_r700_wave_body_air_sound(model, (const gh_motion_sound_request *)v->request_key);
  if (bank || !o)
    return 0;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  const unsigned row = program == 0xb4 ? 0x1718 : 0x1720;
  const int run = program != 0xb4 && program != 0x8d;
  /* gh_enemy_actor begins with gh_enemy_entry; the registered model above
  * proves the canonical actual entry, as in wave_body_reaction_voice. */
  const gh_enemy_actor *actor = (const gh_enemy_actor *)e;
  if (!gh_enemy_r700_grenade_retained(actor) || (w(p + 0x2f4) & 0xff00ffffu) != 0x02000801u ||
      p[0x2f6] != (row == 0x1718 ? 3u : 5u) || p[0x17c3] > 1 || !m->bound || !m->complete ||
      !m->sequence_valid || m->start_frame_bits || m->blend_frames != 3 || m->flags != 2u * p[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || m->motion.offset != w(r + row) ||
      m->sequence_offset != w(r + row + 4) || v->request_key != &m->pending_sound || o->model != model ||
      o->resource != r || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_flags || o->variations || o->source_bank ||
      o->bank || o->source_program != (run ? 0xae : (int)program) || o->program != (int)program ||
      (run && gh_actor_sequence_core_footstep_base(o) != (int)program))
    return 0;
  gh_sequence_sound_proof actual;
  if (!gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) || actual.resource != o->resource ||
      actual.resource_bytes != o->resource_bytes || actual.sequence_offset != o->sequence_offset ||
      actual.record_index != o->record_index)
    return 0;
  const size_t se = m->sequence_offset, n = e->resource.file_extent;
  if (se > n || n - se < 32)
    return 0;
  const unsigned off = h(r + se + 12), count = h(r + se + 14);
  static const uint8_t landing[12] = {1, 0, 0xb4, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  static const uint8_t getup[24] = {2,  0, 0x8d, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                    12, 0, 0xae, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  const uint8_t *literal = row == 0x1718 ? landing : getup;
  const unsigned total = row == 0x1718 ? 1u : 2u, index = run ? 1u : 0u;
  return count == total && o->record_index == index && off >= 32 && off <= n - se &&
         total <= (n - se - off) / 12 && !memcmp(r + se + off, literal, 12u * total) &&
         !memcmp(m->pending_sound.sequence_record, literal + 12u * index, 12);
}
