#include "game_actor_motion_r301_devil222_attack.h"
/* 222's real EM20 MD2: near1C70 uses two authored local cues;
 * far1C44 selects1C4C, regardless of Heat, with four local cues. */
static int r301_devil222_attack_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                      const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !gh_r301_devil222_resource(&m->b) || !v->source_owner || v->direct_request ||
      v->part_index != -1 || v->requested_bank <= 0 || v->info.bank != v->requested_bank)
    return 0;
  unsigned variations;
  switch (v->requested_program) {
  case 4:
    variations = 2;
    break;
  case 0x11:
    variations = 1;
    break;
  case 0x20:
  case 0x1e:
    variations = 0;
    break;
  default:
    return 0;
  }
  if (v->variants != variations || v->info.program < v->requested_program ||
      v->info.program > v->requested_program + (int)variations)
    return 0;
  int32_t bank = -1;
  if (gh_enemy_se_resolve_002cb418(e->b.banks, 0x222, &bank) || bank != v->info.bank)
    return 0;
  static const struct {
    unsigned program;
    uint32_t words[16];
  } profiles[] = {
      {4u,
       {0x40000u, 0x2280003u, 0x250u, 0x100000u, 0x7f007fu, 0x5a0040u, 0x0u, 0x0u, 0x30205u, 0x400u,
        0xffffu, 0x0u, 0x7da0u, 0x2b11u, 0x5fc080ffu, 0x0u}},
      {5u,
       {0x50000u, 0x2280004u, 0x250u, 0x100000u, 0x7f007fu, 0x5a0040u, 0x0u, 0x0u, 0x30005u, 0x400u,
        0xffffu, 0x0u, 0x9c40u, 0x2b11u, 0x5fc080ffu, 0x0u}},
      {6u,
       {0x60000u, 0x2280005u, 0x250u, 0x100000u, 0x7f007fu, 0x5a0040u, 0x0u, 0x0u, 0x30005u, 0x400u,
        0xffffu, 0x0u, 0xbaa0u, 0x2b11u, 0x5fc080ffu, 0x0u}},
      {32u,
       {0x200000u, 0x20b0010u, 0x246u, 0x200000u, 0x500050u, 0x5a0040u, 0x2fa02fau, 0x10000u, 0x60005u,
        0x300u, 0xffffu, 0x0u, 0x0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {30u,
       {0x1e0000u, 0x206000eu, 0x250u, 0x210000u, 0x500050u, 0x5a0040u, 0x80ff80u, 0xff0000u, 0x5u, 0x300u,
        0xffffu, 0x0u, 0x40e0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {17u,
       {0x110000u, 0x21e000au, 0x23cu, 0x100000u, 0x5a005au, 0x5a0040u, 0x80ff80u, 0x70000u, 0x50105u,
        0x300u, 0xffffu, 0x0u, 0x16fc0u, 0x36b0u, 0x5fc080ffu, 0x0u}},
      {18u,
       {0x120000u, 0x21e000bu, 0x23cu, 0x100000u, 0x5a005au, 0x5a0040u, 0x80ff80u, 0x70000u, 0x50005u,
        0x300u, 0xffffu, 0x0u, 0x16fc0u, 0x36b0u, 0x5fc080ffu, 0x0u}},
  };
  int found = 0;
  for (unsigned i = 0; i < sizeof(profiles) / sizeof(profiles[0]); ++i) {
    const uint32_t *p = profiles[i].words;
    if (profiles[i].program != (unsigned)v->info.program)
      continue;
    if (w(v->descriptor) != (p[0] | (uint16_t)v->info.bank) || memcmp(v->descriptor + 4, p + 1, 44) ||
        (sample && memcmp(sample, p + 12, 16)))
      return 0;
    found = 1;
    break;
  }
  if (!found)
    return 0;
  if (v->registered_finite_voice) {
    gh_object_source_witness now;
    return v->finite_source_known && v->finite_resource == e->resource.bytes &&
           v->finite_resource_bytes == 1240192u &&
           finite_resource_source(model, v->finite_resource, v->finite_resource_bytes, &now) &&
           same_finite_source(&now, &v->finite_source);
  }
  const unsigned row = gh_r301_devil222_attack_row(m);
  if (!row || !o || o->model != model || o->resource != e->resource.bytes ||
      o->resource_bytes != 1240192u || o->sequence_offset != m->sequence_offset ||
      v->request_key != &m->pending_sound || o->source_bank != 1 || o->bank != 1 ||
      o->source_program != v->requested_program || o->program != v->requested_program || o->source_flags ||
      o->variations)
    return 0;
  unsigned count, index = o->record_index, offset;
  uint32_t literal[3] = {0, 0, 1};
  if (row == 0x1c70) {
    if (index >= 2)
      return 0;
    count = 2;
    if (m->sequence_offset == w(m->b.resource + 0x1c74))
      offset = 0x20;
    else if (m->sequence_offset == w(m->b.resource + 0x1c78))
      offset = 0x28;
    else
      return 0;
    literal[0] = index ? 0x0020000cu : 0x00040004u;
  } else if (row == 0x1c44) {
    if (index >= 4 || m->sequence_offset != w(m->b.resource + 0x1c4c))
      return 0;
    count = 4;
    offset = 0x20;
    static const uint32_t words[4] = {0x0004000a, 0x001e0012, 0x00110015, 0x00110032};
    literal[0] = words[index];
  } else
    return 0;
  if ((literal[0] >> 16) != (unsigned)o->source_program)
    return 0;
  return literal_pending_sound_row_at(m, offset, count, index, literal);
}
