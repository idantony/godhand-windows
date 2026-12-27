#include "game_actor_motion_r500_em0e.h"
#include "se_voice_r500_em0e_wait.inc"
#include "se_voice_r500_em0e_attack.inc"
/* The six original EM0E placements share the turn controller. AA stays
 * CORE/surface for203/216/24B;20A/245 normalize to their own local424+17. */
static int r500_em0e_turn_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                const uint8_t *sample)
{
  if(r500_em0e_attack_voice(v,o,sample))return 1;
  if(r500_em0e_wait_voice(v,o,sample))return 1;
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || !v->source_owner || v->direct_request || v->part_index != -1 ||
      !gh_r500_em0e_resource(&m->b))
    return 0;
  const unsigned dep = w(model->root.bytes + 0x564), req = (unsigned)v->requested_program,
                 selected = (unsigned)v->info.program;
  const int local = dep == 0x20a || dep == 0x245;
  if (v->requested_bank != v->info.bank)
    return 0;
  if (v->requested_bank > 0) {
    int32_t bank = -1;
    if (!local || (req != 17 && req != 18) || selected != req || v->variants ||
        gh_enemy_se_resolve_002cb418(e->b.banks, dep, &bank) || bank != v->info.bank)
      return 0;
  } else if (v->requested_bank)
    return 0;
  else if (req == 0x8d) {
    if (selected != req || v->variants)
      return 0;
  } else if (local || v->variants != 1 || (selected != req && selected != req + 1) ||
             (req != 0xaa && req != 0xac && req != 0xb9 && req != 0xb6 && req != 0xb0))
    return 0;
  if (v->registered_finite_voice) {
    gh_object_source_witness now;
    if (!v->finite_source_known || v->finite_resource != e->resource.bytes ||
        v->finite_resource_bytes != 4921664u ||
        !finite_resource_source(model, v->finite_resource, v->finite_resource_bytes, &now) ||
        !same_finite_source(&now, &v->finite_source))
      return 0;
  } else {
    const unsigned approach=gh_r500_em0e_approach_row(m);
  const unsigned row=approach?approach:gh_r500_em0e_turn_row(m);
    if (!row || !o || o->model != model || o->resource != e->resource.bytes ||
        o->resource_bytes != 4921664u || o->sequence_offset != m->sequence_offset ||
        v->request_key != &m->pending_sound || o->source_bank || o->source_flags || o->variations ||
        o->record_index>=(approach?4u:3u)||o->program!=v->requested_program ||
        o->bank != (v->requested_bank ? 1 : 0))
      return 0;
    if (req == 0x8d) {
      if (approach || o->source_program != 0x8d || o->record_index != 2)
        return 0;
    } else if (o->source_program != 0xaa || o->record_index >= (approach ? 4u : 2u))
      return 0;
    else if (local) {
      if (req != (unsigned)((h(model->root.bytes + 0x424) + 17) & 65535u))
        return 0;
    } else if (gh_actor_sequence_core_footstep_base(o) != (int)req)
      return 0;
    static const uint32_t records[][11] = {
        {0x67cu, 0x20u, 0xaa0005u, 0x0u, 0x0u, 0xaa000au, 0x0u, 0x8000u, 0x8d0007u, 0x0u, 0x0u},
        {0x684u, 0x20u, 0xaa0006u, 0x0u, 0x8000u, 0xaa000au, 0x0u, 0x0u, 0x8d0003u, 0x0u, 0x0u},
        {0x85cu, 0x28u, 0xaa0010u, 0x0u, 0x0u, 0xaa001au, 0x0u, 0x0u, 0x8d0008u, 0x0u, 0x0u},
        {0x864u, 0x28u, 0xaa000fu, 0x0u, 0x0u, 0xaa0018u, 0x0u, 0x0u, 0x8d0006u, 0x0u, 0x0u},
    };
    if (approach) {
      /* Original660 AA@7/15/24/33;840 AA@8/20/31/43, +20 table. */
      static const uint32_t frames[2][4] = {{7, 15, 24, 33}, {8, 20, 31, 43}};
      const uint32_t literal[3] = {0x00aa0000u | frames[approach == 0x840][o->record_index], 0, 0};
      if (!literal_pending_sound_row_at(m, 0x20, 4, o->record_index, literal))
        return 0;
    } else {
      unsigned index = 0;
      while (index < 4 && records[index][0] != row)
        index++;
      if (index == 4 || !literal_pending_sound_row_at(m, records[index][1], 3, o->record_index,
                                                      records[index] + 2 + 3 * o->record_index))
        return 0;
    }
  }
  static const uint32_t profiles[][18] = {
      {0x20au, 0x11u, 0x110000u, 0x223000cu, 0x23cu, 0x200000u, 0x500050u, 0x5a0040u, 0x80ff80u, 0x70000u,
       0x50005u, 0x300u, 0xffffu, 0x0u, 0x5be0u, 0x3e80u, 0x5fcb80ffu, 0x0u},
      {0x20au, 0x12u, 0x120000u, 0x223000du, 0x23cu, 0x200000u, 0x500050u, 0x5a0040u, 0x80ff80u, 0x40000u,
       0x50005u, 0x300u, 0xffffu, 0x0u, 0x5be0u, 0x3e80u, 0x5fcb80ffu, 0x0u},
      {0x245u, 0x11u, 0x110000u, 0x21e000cu, 0x23cu, 0x200000u, 0x5a005au, 0x5a0040u, 0x80ff80u, 0x70000u,
       0x50005u, 0x300u, 0xffffu, 0x0u, 0x5be0u, 0x3e80u, 0x5fcb80ffu, 0x0u},
      {0x245u, 0x12u, 0x120000u, 0x21f000du, 0x23cu, 0x200000u, 0x5a005au, 0x5a0040u, 0x80ff80u, 0x40000u,
       0x50005u, 0x300u, 0xffffu, 0x0u, 0x5be0u, 0x3e80u, 0x5fcb80ffu, 0x0u},
      {0x0u, 0xaau, 0xaa0000u, 0x21c0063u, 0x23cu, 0x100000u, 0x370019u, 0x5a0040u, 0x100ff00u, 0x10000u,
       0x30105u, 0x401u, 0xffffu, 0x0u, 0x89480u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0x0u, 0xabu, 0xab0000u, 0x21c0064u, 0x23cu, 0x100000u, 0x370019u, 0x5a0040u, 0x100ff00u, 0x10000u,
       0x30005u, 0x401u, 0xffffu, 0x0u, 0x89af0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0x0u, 0xacu, 0xac0000u, 0x21c0065u, 0x23cu, 0x100000u, 0x4b002du, 0x5a0040u, 0x100ff00u, 0x10000u,
       0x30105u, 0x401u, 0xffffu, 0x0u, 0x89df0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0x0u, 0xadu, 0xad0000u, 0x21c0066u, 0x23cu, 0x100000u, 0x4b002du, 0x5a0040u, 0x100ff00u, 0x10000u,
       0x30005u, 0x401u, 0xffffu, 0x0u, 0x89df0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0x0u, 0xb9u, 0xb90000u, 0x21c0070u, 0x241u, 0x100000u, 0x500032u, 0x5a0040u, 0x1effe2u, 0x10000u,
       0x30105u, 0x400u, 0xffffu, 0x0u, 0x9b9b0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0x0u, 0xbau, 0xba0000u, 0x21c0071u, 0x241u, 0x100000u, 0x500032u, 0x5a0040u, 0x1effe2u, 0x10000u,
       0x30005u, 0x400u, 0xffffu, 0x0u, 0x9b9b0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0x0u, 0xb6u, 0xb60000u, 0x21c006du, 0x23cu, 0x100000u, 0x500032u, 0x5a0040u, 0x100ff00u, 0x10000u,
       0x30105u, 0x401u, 0xffffu, 0x0u, 0x9d3f0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0x0u, 0xb7u, 0xb70000u, 0x21c006eu, 0x23cu, 0x100000u, 0x500032u, 0x5a0040u, 0x100ff00u, 0x10000u,
       0x30005u, 0x401u, 0xffffu, 0x0u, 0x9d9a0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0x0u, 0xb0u, 0xb00000u, 0x21c0069u, 0x23cu, 0x100000u, 0x500028u, 0x5a0040u, 0x100ff00u, 0x10000u,
       0x30105u, 0x401u, 0xffffu, 0x0u, 0x9cf00u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0x0u, 0xb1u, 0xb10000u, 0x21c006au, 0x23cu, 0x100000u, 0x500028u, 0x5a0040u, 0x100ff00u, 0x10000u,
       0x30005u, 0x401u, 0xffffu, 0x0u, 0x9cf00u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0x0u, 0x8du, 0x8d0000u, 0x20b005cu, 0x246u, 0x200000u, 0x500050u, 0x5a0040u, 0x800080u, 0x60000u,
       0x30005u, 0x300u, 0xffffu, 0x0u, 0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u},
  };
  for (unsigned i = 0; i < sizeof(profiles) / sizeof(profiles[0]); i++) {
    const uint32_t *r = profiles[i];
    if (r[0] != (v->info.bank ? dep : 0) || r[1] != selected)
      continue;
    uint32_t d[12];
    memcpy(d, r + 2, 48);
    d[0] = (d[0] & 0xffff0000u) | (uint16_t)v->info.bank;
    return !memcmp(v->descriptor, d, 48) && (!sample || !memcmp(sample, r + 14, 16));
  }
  return 0;
}
