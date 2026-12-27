#include "game_actor_motion_r201_wave456.h"
static int r201_operator_recovery_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                        const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (o || !e || !m->work || m->work->room != 0x201 || e->request.object_kind != 0x208 ||
      e->request.entry_number != 6 || e->request.dependency_kind != 0x206 || e->request.appearance ||
      e->request.flags || e->request.dependency_flags || e->initialize.model.occurrence != 4 ||
      e->resource.kind != 0x208 || e->resource.file_extent != 4093120u ||
      m->root.bytes != e->object.view.bytes || m->part_count != 32 || !v->direct_request ||
      !v->source_owner || v->part_index != -1 || v->requested_bank <= 0 ||
      v->requested_bank != v->info.bank || v->variants || v->info.program != v->requested_program ||
      (v->requested_program != 10 && v->requested_program != 11))
    return 0;
  if (!v->registered_finite_voice) {
    if (!gh_enemy_r201_operator_recovery_sound_request(m, v->request_key))
      return 0;
  } else {
    gh_object_source_witness now;
    if (!v->finite_source_known || v->finite_resource != e->resource.bytes ||
        v->finite_resource_bytes != 4093120u ||
        !finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) ||
        !same_finite_source(&v->finite_source, &now))
      return 0;
  }
  int32_t actual = -1;
  if (gh_enemy_se_resolve_002cb418(e->b.banks, 0x206, &actual) || actual != v->info.bank)
    return 0;
  static const uint32_t rows[2][16] = {
      {0x0u, 0x22b0008u, 0x255u, 0x200000u, 0x7f007fu, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u, 0x400u,
       0xffffu, 0x0u, 0xd200u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x0u, 0x22b0009u, 0x255u, 0x200000u, 0x7f007fu, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u, 0x400u,
       0xffffu, 0x0u, 0xf220u, 0x2b11u, 0x5fcb80ffu, 0x0u}};
  const uint32_t *r = rows[v->info.program - 10];
  return w(v->descriptor) == ((uint32_t)(uint16_t)v->info.program << 16 | (uint16_t)v->info.bank) &&
         !memcmp(v->descriptor + 4, r + 1, 44) && (!sample || !memcmp(sample, r + 12, 16));
}
