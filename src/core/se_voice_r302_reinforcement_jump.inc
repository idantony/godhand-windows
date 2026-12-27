#include "game_actor_motion_r302_reinforcement.h"
/* The DF1 runtime22B owns EM2B.SES, not physical EM52 or EM0B.
 * Original3C30C0 normalizes22F to21E (EM1E.SES). */
static int r302_reinforcement_jump_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                         const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !v->source_owner || v->direct_request || v->part_index != -1 ||
      !gh_r302_reinforcement_resource(&m->b) || v->info.bank != v->requested_bank)
    return 0;
  const unsigned stamp = e->request.entry_number, program = (uint16_t)v->info.program;
  const int local = v->requested_bank > 0;
  if (local) {
    const unsigned base = stamp == 1 ? 6u : 4u;
    int32_t bank = -1;
    if (v->requested_program != (int16_t)base || v->variants != 1 || program < base || program > base + 1 ||
        gh_enemy_se_resolve_002cb418(e->b.banks, stamp == 1 ? 0x22b : 0x22f, &bank) || bank != v->info.bank)
      return 0;
  } else if (v->requested_bank || v->variants || v->requested_program != v->info.program)
    return 0;
  static const struct {
    unsigned stamp, program;
    uint64_t hash;
    uint32_t pcm[4];
  } profiles[] = {
      {1u, 0x6u, UINT64_C(0xddd0df905c1362b2), {0xa8a0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1u, 0x7u, UINT64_C(0x5051a652b45dde92), {0xb770u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {2u, 0x4u, UINT64_C(0xed401101fc7fd458), {0x39f0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {2u, 0x5u, UINT64_C(0x6e80306633116438), {0x4960u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {0u, 0x8eu, UINT64_C(0x7cec6230372c7280), {0x57420u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0u, 0xaeu, UINT64_C(0xf3ace97749d8b408), {0x9a790u, 0x36b0u, 0x5fc080ffu, 0x0u}},
      {0u, 0xafu, UINT64_C(0x9a2c52240882a51f), {0x9ff70u, 0x36b0u, 0x5fc080ffu, 0x0u}},
      {0u, 0xb2u, UINT64_C(0x9df7c12dd1c7545c), {0x99ee0u, 0x36b0u, 0x5fc080ffu, 0x0u}},
      {0u, 0xb8u, UINT64_C(0x0462b72c997cce10), {0x9e000u, 0x36b0u, 0x5fc080ffu, 0x0u}},
      {0u, 0xbbu, UINT64_C(0x3143a01ed35574b5), {0x9c240u, 0x36b0u, 0x5fc080ffu, 0x0u}},
  };
  unsigned index = 0;
  while (index < sizeof(profiles) / sizeof(*profiles) &&
         (profiles[index].stamp != (local ? stamp : 0) || profiles[index].program != program))
    ++index;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(0x100000001b3);
  if (index == sizeof(profiles) / sizeof(*profiles) || hash != profiles[index].hash ||
      w(v->descriptor) != (program << 16 | (uint16_t)v->info.bank) ||
      (sample && memcmp(sample, profiles[index].pcm, 16)))
    return 0;
  /* Once issued, retain only the actual resource epoch, not the old
  * jump C1 or mutable75 phase. Generic finite PCM owns age/stop. */
  if (v->registered_finite_voice) {
    gh_object_source_witness now;
    return v->finite_source_known && v->finite_resource == e->resource.bytes &&
           v->finite_resource_bytes == 3859904u &&
           finite_resource_source(model, v->finite_resource, v->finite_resource_bytes, &now) &&
           same_finite_source(&now, &v->finite_source);
  }
  const unsigned row = gh_r302_reinforcement_jump_row(m);
  const unsigned base = stamp == 1 ? 0x104 : 0x110c;
  const int landing = row == base + 8;
  if (!o || o->model != model || o->resource != e->resource.bytes || o->resource_bytes != 3859904u ||
      o->sequence_offset != m->sequence_offset || v->request_key != &m->pending_sound || o->source_flags ||
      o->variations || o->program != (uint16_t)v->requested_program || o->bank != (local ? 1 : 0) ||
      o->source_bank != (local ? 1 : 0))
    return 0;
  if (local) {
    const unsigned source = stamp == 1 ? 6u : 4u;
    const uint32_t literal[3] = {source << 16 | 18u, 0, 1};
    return row == base && !o->record_index && o->source_program == source &&
           literal_pending_sound_row_at(m, 0x20, 2, 0, literal);
  }
  if (landing) {
    const uint32_t literal[3] = {0x00ae0001u, 0, 0};
    return !o->record_index && o->source_program == 0xae &&
           literal_pending_sound_row_at(m, 0x20, 1, 0, literal);
  }
  const uint32_t literal[3] = {0x008e0016u, 0, 0};
  return row == base && o->record_index == 1 && o->source_program == 0x8e &&
         literal_pending_sound_row_at(m, 0x20, 2, 1, literal);
}
