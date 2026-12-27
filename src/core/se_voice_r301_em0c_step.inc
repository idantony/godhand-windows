#include "game_actor_motion_r301_em0c_jump.h"
/*20C is in original local_footstep: literal COREAA becomes local17,
 *independent of the runtime bank number assigned to this EM0C SES.*/
static int r301_em0c_step_voice(const struct voice *v,const gh_sequence_sound_proof *o,const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !m->work || m->work->room != 0x301 || !v->source_owner || v->direct_request ||
      v->part_index != -1 || v->requested_bank <= 0 || v->info.bank != v->requested_bank ||
      v->requested_program != 17 || v->info.program != 17 || v->variants)
    return 0;
  int32_t bank = -1;
  if (gh_enemy_se_resolve_002cb418(e->b.banks, 0x20c, &bank) || bank != v->info.bank)
    return 0;
  const uint32_t desc[12] = {0x00110000u | (uint16_t)v->info.bank,
                             0x0223000au,
                             0x23cu,
                             0x200000u,
                             0x005a005au,
                             0x005a0040u,
                             0x0080ff80u,
                             0x70000u,
                             0x50005u,
                             0x300u,
                             0xffffu,
                             0};
  const uint32_t pcm[4] = {0x5be0u, 16000u, 0x5fcb80ffu, 0};
  if (memcmp(v->descriptor, desc, 48) || (sample && memcmp(sample, pcm, 16)))
    return 0;
  if (v->registered_finite_voice) {
    gh_object_source_witness now;
    return e->request.object_kind == 0x270 && e->request.dependency_kind == 0x20c &&
           !e->request.dependency_flags && (e->request.entry_number == 5 || e->request.entry_number == 6) &&
           e->initialize.model.occurrence == 2 && m->native_identity == m &&
           m == &e->initialize.model.model && v->finite_source_known &&
           v->finite_resource == e->resource.bytes && v->finite_resource_bytes == 5085312u &&
           finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) &&
           same_finite_source(&now, &v->finite_source);
  }
  const gh_actor_motion *t = m->motion_owner;
  const unsigned row = gh_r301_em0c_step_row(t);
  if (!row || !o || o->model != m || o->resource != e->resource.bytes || o->resource_bytes != 5085312u ||
      o->sequence_offset != t->sequence_offset || v->request_key != &t->pending_sound ||
      o->record_index >= 4 || o->source_flags || o->variations || o->source_bank ||
      o->source_program != 0xaa || o->bank != 1 || o->program != 17)
    return 0;
  static const uint32_t frames[2][4] = {{11, 17, 24, 28}, {11, 17, 23, 26}};
  const uint32_t literal[3] = {0x00aa0000u | frames[row == 0x1ed8][o->record_index], 0, 0};
  return literal_pending_sound_row(t, 4, o->record_index, literal);
}
