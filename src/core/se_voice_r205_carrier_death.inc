#include "game_actor_motion_r200_em28_death.h"
#include "game_actor_motion_r301_cannon_attack.h"
/* Own EM01 death SEQ and native TXE SES. Finite sounds retain their
 * published source epoch after C1 release, never re-birth from a corpse. */
static int r205_carrier_death_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                    const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  /* Pure retained identity: death may choose either17C3 mirror and
   * remove the real368 before this cue; do not reuse idle's mirror0 gate. */
  const int r301 =
      e && t && m->work && m->work->room == 0x301 && e->b.work == m->work &&
      m == &e->initialize.model.model && m->native_identity == m && m->root.bytes == e->object.view.bytes &&
      m->root.size >= 0x1978 && m->part_count == 30 && e->request.entry_number == 8 &&
      e->request.object_kind == 0x270 && e->request.dependency_kind == 0x202 &&
      e->request.dependency_flags == 1 && e->request.flags == 0x14000010u && !e->request.appearance &&
      e->initialize.model.occurrence == 3 && e->resource.kind == 0x270 && e->resource.file_extent_known &&
      e->resource.file_extent == 5085312u && e->resource.file_extent <= e->resource.size &&
      t->b.model == m && t->b.resource == e->resource.bytes && t->b.resource_bytes == 5085312u &&
      !t->b.borrowed_resource_owner && !t->b.borrowed_resource_entry && !t->b.borrowed_resource_pools &&
      !t->b.borrowed_resource_handle && !t->b.borrowed_resource_snapshot_known &&
      h(m->root.bytes + 0x2fe) == 0x270 && w(m->root.bytes + 0x564) == 0x229 &&
      h(m->root.bytes + 0x640) == 8 && m->root.bytes[0x1651] == 8 && !m->root.bytes[0x1650] &&
      w(m->root.bytes + 0x1648) == 0x202 && w(m->root.bytes + 0x164c) == 1 &&
      (w(m->root.bytes + 0x1644) == e->request.flags ||
       w(m->root.bytes + 0x1644) == gh_enemy_cleared_placement_flags(e->request.flags));
  if (!e || !t || !m->work || !v->source_owner || v->part_index != -1 ||
      (!r301 && (m->work->room != 0x205 || e->request.object_kind != 0x201 || e->resource.kind != 0x201 ||
                 e->resource.file_extent != 5101120u || e->request.entry_number > 1 ||
                 e->request.appearance || e->request.dependency_flags != 1 ||
                 e->request.dependency_kind != (e->request.entry_number ? 0x201u : 0x202u) ||
                 e->request.flags != (e->request.entry_number ? 0x40000000u : 0x40000010u) ||
                 e->initialize.model.occurrence != (e->request.entry_number ? 1u : 4u))))
    return 0;
  const int local = v->requested_bank > 0 && v->requested_program == 8 &&
                    (v->info.program == 8 || v->info.program == 9) && v->info.bank == v->requested_bank;
  const int core = !v->requested_bank && !v->info.bank && v->requested_program == 0xb4 &&
                   v->info.program == 0xb4 && !v->variants;
  if (!local && !core)
    return 0;
  if (!v->registered_finite_voice) {
    if ((!r301 && !gh_r205_carrier_resource(&t->b)) || !gh_r200_em28_death_bound(t))
      return 0;
    if (local) {
      if (o || !v->direct_request || !gh_enemy_r205_carrier_death_sound_request(m, v->request_key))
        return 0;
    } else {
      if (!o || v->direct_request || v->request_key != &t->pending_sound || o->model != m ||
          o->resource != t->b.resource || o->resource_bytes != t->b.resource_bytes ||
          o->sequence_offset != t->sequence_offset || o->source_bank || o->bank ||
          o->source_program != 0xb4 || o->program != 0xb4 || o->source_flags || o->variations ||
          o->record_index)
        return 0;
      const unsigned frame = (r301 ? t->motion.offset==w(t->b.resource+0x338)
                                  : gh_r200_em28_death_row(t)==0x338) ? 27u : 17u;
      const uint32_t literal[3] = {0xb40000u | frame, 0, frame == 27 ? 0x8000u : 0u};
      if (!literal_pending_sound_row(t, 1, 0, literal))
        return 0;
    }
  } else {
    gh_object_source_witness now;
    if (!v->finite_source_known || v->finite_resource != e->resource.bytes ||
        v->finite_resource_bytes != (r301?5085312u:5101120u) ||
        !finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) ||
        !same_finite_source(&v->finite_source, &now))
      return 0;
  }
  if (local) {
    int32_t actual = -1;
    if (gh_enemy_se_resolve_002cb418(e->b.banks, e->request.dependency_kind, &actual) ||
        actual != v->requested_bank)
      return 0;
  }
  static const uint32_t profiles[5][16] = {
      {0x80000u, 0x12e0007u, 0x25fu, 0x200000u, 0x6e006eu, 0x5a0040u, 0x64ff38u, 0x0u, 0x10145u, 0x400u,
       0xffffu, 0x0u, 0xdb00u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x90000u, 0x12e0008u, 0x25fu, 0x200000u, 0x7f007fu, 0x5a0040u, 0x64ff38u, 0x0u, 0x10045u, 0x400u,
       0xffffu, 0x0u, 0xf6b0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x80000u, 0x12e0006u, 0x25fu, 0x200000u, 0x7d007du, 0x5a0040u, 0x64ff38u, 0x0u, 0x10145u, 0x400u,
       0xffffu, 0x0u, 0x6cf0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x90000u, 0x12e0007u, 0x25fu, 0x200000u, 0x730073u, 0x5a0040u, 0x64ff38u, 0x0u, 0x10045u, 0x400u,
       0xffffu, 0x0u, 0x8ae0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0xb40000u, 0x420006cu, 0x25au, 0x200000u, 0x640064u, 0x5a0040u, 0x80ff80u, 0x10000u, 0x60005u,
       0x301u, 0xffffu, 0x0u, 0xe6d0u, 0x3e80u, 0x5fc080ffu, 0x0u}};
  const uint32_t *p =
      profiles[core ? 4u : (r301 ? 2u : (e->request.entry_number ? 0u : 2u)) + (unsigned)(v->info.program - 8)];
  return w(v->descriptor) == ((p[0] & 0xffff0000u) | (uint16_t)v->info.bank) &&
         !memcmp(v->descriptor + 4, p + 1, 44) && (!sample || !memcmp(sample, p + 12, 16));
}
