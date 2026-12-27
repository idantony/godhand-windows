#include "game_enemy_r204_recovery_sound.h"
#include "game_enemy_row2.h"
#include "game_enemy_r204_3b7_movement.h"
/* EM05 MD0 recovery uses dependency200 -> EM00.SES, not EM05.SES.
 * Finite reservations retain the native resource epoch across C1 replacement. */
static int r204_md0_recovery_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                   const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  /* R300's physical EM0B uses the same six MD0 recovery records and
   * EM00.SES. Keep its own registration and sample lifetime. */
  const int street = e && model->work && model->work->room == 0x300 &&
                     gh_enemy_stage3_is_cem00_entry(&e->request, 0x300) &&
                     e->request.object_kind == 0x20b && !e->request.dependency_flags &&
                     !e->request.appearance;
  if (!e || !m || model != &e->initialize.model.model || !model->work ||
      (!street && !gh_enemy205_is_r204_entry(&e->request, model->work->room)) ||
      e->request.dependency_kind != 0x200 ||
      (e->request.dependency_flags && e->request.entry_number != 12) || e->initialize.model.occurrence ||
      e->resource.kind != (street ? 0x20b : 0x205) || !e->resource.file_extent_known ||
      e->resource.file_extent != (street ? 5366464u : 5064320u) ||
      e->resource.file_extent > e->resource.size || !gh_enemy_entry_model_has_registered_resource(model) ||
      model->root.bytes != e->object.view.bytes || model->root.size < 0x1869 || !v->source_owner ||
      v->part_index != -1 || v->requested_bank < 1 || v->requested_bank != v->info.bank || v->variants ||
      v->info.program != v->requested_program)
    return 0;
  const uint8_t *p = model->root.bytes;
  int32_t normalized = 0, bank = -1;
  /* The far post's flag-one MD0 resolves EM27.SES at runtime. */
  const int exchange = !street && e->request.entry_number == 12;
  const int32_t dependency = exchange ? 0x227 : 0x200;
  if ((exchange &&
       (!gh_enemy_entry_has_exchange_item(e) || w(p + 0x1648) != 0x200 || w(p + 0x164c) != 1)) ||
      w(p + 0x564) != (uint32_t)dependency || h(p + 0x2fe) != (street ? 0x20b : 0x205) ||
      h(p + 0x640) != e->request.entry_number || !e->b.banks ||
      gh_enemy_se_normalize_002cb3a8(e->b.banks, dependency, &normalized) || normalized != dependency ||
      gh_enemy_se_resolve_002cb418(e->b.banks, dependency, &bank) || bank != v->requested_bank)
    return 0;
  const unsigned cue = (unsigned)v->requested_program;
  if (cue != 10 && cue != 11 && cue != 16)
    return 0;
  const uint32_t descriptor[] = {(cue << 16) | (uint16_t)v->info.bank,
                                 (exchange ? 0x022b0000u : 0x022d0000u) | (cue == 10   ? 9u
                                                : cue == 11 ? 10u
                                                            : 12u),
                                 0x255,
                                 0x200000,
                                 exchange && cue != 16 ? 0x780078 : 0x7d007d,
                                 0x5a0040,
                                 !exchange && cue == 10 ? 0x00640000u : 0x0064ff38u,
                                 0x30000,
                                 0x10085,
                                 0x400,
                                 0xffff,
                                 0};
  const uint32_t pcm[] = {exchange    ? (cue == 10   ? 0x11e80u
                                         : cue == 11 ? 0x14330u
                                                     : 0x153a0u)
                          : cue == 10 ? 0xff80u
                          : cue == 11 ? 0x11bc0u
                                      : 0x131a0u,
                          11025, 0x5fcb80ff, 0};
  if (memcmp(v->descriptor, descriptor, 48) || (sample && memcmp(sample, pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  if (v->direct_request)
    return !o && cue != 16 &&
           gh_enemy_r204_md0_recovery_sound_request(model, (const gh_motion_sound_request *)v->request_key);
  if (o && cue == 10 && !v->direct_request && gh_enemy_r204_3b7_movement_model(model) &&
      h(p + 0x2f4) == 0x600 && p[0x2f6] == 1 && !p[0x2f7] && m->bound && m->complete && m->sequence_valid &&
      gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) && m->blend_frames == 10 && !m->flags &&
      m->motion.offset == w(e->resource.bytes + 0x4f4) &&
      m->sequence_offset == w(e->resource.bytes + 0x4f8) && o->model == model &&
      o->resource == e->resource.bytes && o->resource_bytes == e->resource.file_extent &&
      o->sequence_offset == m->sequence_offset && !o->source_bank && o->bank == 1 &&
      o->source_program == 0xaa && o->program == 10 && !o->source_flags && !o->variations &&
      o->record_index < 4 && v->request_key == &m->pending_sound) {
    static const uint32_t records[4][3] = {
        {0x00aa000b, 0, 0}, {0x00aa0014, 0, 0}, {0x00aa001c, 0, 0}, {0x00aa0001, 0, 0}};
    const uint8_t *seq = e->resource.bytes + m->sequence_offset;
    return h(seq + 0xc) == 0x20 && h(seq + 0xe) == 4 &&
           !memcmp(m->pending_sound.sequence_record, seq + 0x20 + 12 * o->record_index, 12) &&
           !memcmp(m->pending_sound.sequence_record, records[o->record_index], 12);
  }
  if (!o || !m->bound || !m->complete || !m->sequence_valid || m->b.model != model ||
      !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || m->blend_frames != 10 || m->flags ||
      p[0x17c3] || o->model != model || o->resource != e->resource.bytes ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_bank != 1 || o->bank != 1 || o->source_program != (int)cue || o->program != (int)cue ||
      o->source_flags || o->variations || v->request_key != &m->pending_sound)
    return 0;
  const unsigned state = h(p + 0x2f4);
  if ((state != 0x6b00 && state != 0x6c00) || p[0x2f6] != 1 || p[0x2f7])
    return 0;
  static const unsigned rows[] = {0x3c4, 0x3cc, 0x3d4, 0x3dc, 0x3e4, 0x3ec};
  static const uint8_t cues[] = {10, 11, 10, 11, 16, 10}, frames[] = {2, 9, 17, 6, 7, 4},
                       indices[] = {0, 0, 1, 0, 0, 0};
  for (unsigned i = 0; i < 6; i++) {
    /* Native23C308 overrides the already-drawn MD0 row for an attached
   * authored3B7. Its3E4/3E8 C1 publishes the same original local16 in6B. */
    if (state == 0x6b00 && rows[i] == 0x3e4 && !gh_enemy_entry_model_requests_weapon(model, 0x3b7))
      continue;
    const uint8_t *r = e->resource.bytes + rows[i], *record = m->pending_sound.sequence_record;
    if (m->motion.offset == w(r) && m->sequence_offset == w(r + 4) && cue == cues[i] &&
        o->record_index == indices[i] && h(record) == frames[i] && h(record + 2) == cue && !w(record + 4) &&
        w(record + 8) == 1)
      return 1;
  }
  return 0;
}
