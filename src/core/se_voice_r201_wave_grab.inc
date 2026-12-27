#include "game_actor_motion_r201_grab.h"
static int r201_wave_grab_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !m->work || m->work->room != 0x201 || !v->source_owner || v->direct_request ||
      v->part_index != -1 || e->request.object_kind != 0x208 || e->request.entry_number < 4 ||
      e->request.entry_number > 6 || e->resource.kind != 0x208 || e->resource.file_extent != 4093120u ||
      m->root.bytes != e->object.view.bytes)
    return 0;
  const int local = v->requested_program == 6 && v->info.program >= 6 &&
                    v->info.program <= 6 + (e->request.dependency_kind == 0x200) && v->requested_bank > 0 &&
                    v->requested_bank == v->info.bank &&
                    v->variants == (e->request.dependency_kind == 0x200);
  const int core = !v->requested_bank && !v->info.bank && v->requested_program == 0x8d &&
                   v->info.program == 0x8d && !v->variants;
  if (!local && !core)
    return 0;
  if (!v->registered_finite_voice) {
    const gh_actor_motion *t = m->motion_owner;
    if (!t || !gh_r201_wave_grab_row(t) || v->request_key != &t->pending_sound || !o || o->model != m ||
        o->resource != t->b.resource || o->resource_bytes != t->b.resource_bytes ||
        o->sequence_offset != t->sequence_offset || o->source_flags || o->variations ||
        o->source_bank != (local ? 1 : 0) || o->source_program != (local ? 6 : 0x8d) ||
        o->record_index != (local ? 0u : 1u))
      return 0;
    const uint32_t literal[3] = {local ? 0x60006u : 0x8d0014u, 0, local ? 1u : 0u};
    if (!literal_pending_sound_row(t, 4, o->record_index, literal))
      return 0;
  } else {
    gh_object_source_witness now;
    if (!v->finite_source_known || v->finite_resource != e->resource.bytes ||
        v->finite_resource_bytes != 4093120u ||
        !finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) ||
        !same_finite_source(&v->finite_source, &now))
      return 0;
  }
  const unsigned dep = e->request.dependency_kind;
  if (!((e->request.entry_number == 4 && dep == 0x202 && e->initialize.model.occurrence == 1) ||
        (e->request.entry_number == 5 && dep == 0x200 && !e->initialize.model.occurrence) ||
        (e->request.entry_number == 6 && dep == 0x206 && e->initialize.model.occurrence == 4)))
    return 0;
  if (local) {
    int32_t actual = -1;
    if (gh_enemy_se_resolve_002cb418(e->b.banks, dep, &actual) || actual != v->info.bank)
      return 0;
  }
  static const uint32_t r[7][16] = {
      {0x0u, 0x22a0005u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10185u, 0x400u,
       0xffffu, 0x0u, 0x3430u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x0u, 0x22a0006u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u,
       0xffffu, 0x0u, 0x40f0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x0u, 0x22a0005u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u,
       0xffffu, 0x0u, 0x3b80u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x0u, 0x0u, 0x0u, 0x80000000u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xffffu, 0x0u, 0x5220u, 0x2b11u,
       0x5fcb80ffu, 0x0u},
      {0x0u, 0x22a0005u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u,
       0xffffu, 0x0u, 0x5160u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x0u, 0x0u, 0x0u, 0x80000000u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xffffu, 0x0u, 0x5a50u, 0x2b11u,
       0x5fcb80ffu, 0x0u},
      {0x0u, 0x20b005cu, 0x246u, 0x200000u, 0x500050u, 0x5a0040u, 0x800080u, 0x60000u, 0x30005u, 0x300u,
       0xffffu, 0x0u, 0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u}};
  const uint32_t *p = r[core ? 6u
                             : (dep == 0x200   ? 0u
                                : dep == 0x202 ? 2u
                                               : 4u) +
                                   (unsigned)(v->info.program - 6)];
  return w(v->descriptor) == ((uint32_t)(uint16_t)v->info.program << 16 | (uint16_t)v->info.bank) &&
         !memcmp(v->descriptor + 4, p + 1, 44) && (!sample || !memcmp(sample, p + 12, 16));
}
