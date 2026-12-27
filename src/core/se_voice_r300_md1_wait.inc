/* Original274520 consumes one MT low bit and calls local10/11.
 * EM0B's registered MD1/native205 owns EM05.SES, not EM03.SES.
 * The same17F8 SEQ has exactly three CORE82 records at9/20/29. */
#include "game_actor_motion_r304_em05.h"
static int r300_md1_wait_voice_live(const struct voice *v)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  return v && v->registered_r300_md1_wait && e && e->handle == v->r300_md1_wait_handle && m->work &&
         (m->work->room == 0x300 || (m->motion_owner && gh_r304_em05_resource(&m->motion_owner->b))) &&
         gh_enemy_stage3_is_cem00_entry(&e->request, m->work->room) &&
         e->request.object_kind == 0x20b && e->request.dependency_kind == 0x205 &&
         !e->request.dependency_flags && e->initialize.model.occurrence == 1 && m->part_count == 30 &&
         gh_enemy_entry_model_has_registered_resource(m) && v->finite_source_known &&
         v->finite_resource == e->resource.bytes && v->finite_resource_bytes == 5366464u &&
         same_finite_source(&v->finite_source, &e->resource.source);
}
static int r300_md1_wait_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                               const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  if (!e || !t || !m->work || (m->work->room != 0x300 && !gh_r304_em05_resource(&t->b)) ||
      !v->source_owner || v->part_index != -1 ||
      v->variants || v->info.bank != v->requested_bank || v->info.program != v->requested_program)
    return 0;
  const int core = !v->requested_bank && v->requested_program == 0x82;
  const int local = v->requested_bank > 0 && (v->requested_program == 10 || v->requested_program == 11);
  if (!core && !local)
    return 0;
  if (local) {
    int32_t actual = -1;
    if (gh_enemy_se_resolve_002cb418(e->b.banks, 0x205, &actual) || actual != v->info.bank)
      return 0;
  }
  static const uint32_t profiles[3][16] = {
      {0xa0009u, 0x22b0008u, 0x255u, 0x200000u, 0x780078u, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u, 0x400u,
       0xffffu, 0x0u, 0xca40u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0xb0009u, 0x22b0009u, 0x255u, 0x200000u, 0x780078u, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u, 0x400u,
       0xffffu, 0x0u, 0xfa50u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x820000u, 0x20b0055u, 0x246u, 0x200000u, 0x410041u, 0x5a0040u, 0x80ff80u, 0x0u, 0x4u, 0x301u,
       0xffffu, 0x0u, 0xa3bc0u, 0x3e80u, 0x5fc080ffu, 0x0u}};
  const uint32_t *profile = profiles[core ? 2u : (v->info.program == 10 ? 0u : 1u)];
  if (w(v->descriptor) != ((uint32_t)(uint16_t)v->info.program << 16 | (uint16_t)v->info.bank) ||
      memcmp(v->descriptor + 4, profile + 1, 44) || (sample && memcmp(sample, profile + 12, 16)))
    return 0;
  if (v->registered_finite_voice)
    return r300_md1_wait_voice_live(v);
  if (!gh_enemy_stage3_is_cem00_entry(&e->request, m->work->room) || e->request.object_kind != 0x20b ||
      e->request.dependency_kind != 0x205 || e->request.dependency_flags ||
      e->initialize.model.occurrence != 1 || m->part_count != 30 ||
      !gh_enemy_entry_model_has_registered_resource(m) || e->resource.kind != 0x20b ||
      e->resource.file_extent != 5366464u || t->b.model != m || t->b.work != m->work ||
      t->b.resource != e->resource.bytes || t->b.resource_bytes != e->resource.file_extent || !t->bound ||
      !t->complete || !t->sequence_valid || t->motion.frames != 41 ||
      t->motion.offset != w(t->b.resource + 0x17f8) || t->sequence_offset != w(t->b.resource + 0x17fc) ||
      t->start_frame_bits || t->blend_frames != 10 || t->flags != 2u * m->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(e, t, 2, 1, 0))
    return 0;
  const uint8_t *p = m->root.bytes;
  if ((h(p + 0x2f4) != 0x6b00 && h(p + 0x2f4) != 0x6c00) || p[0x2f6] != 1 || p[0x2f7] ||
      w(p + 0x564) != 0x205 || w(p + 0x1648) != 0x205 || w(p + 0x164c) || h(p + 0x424))
    return 0;
  if (core) {
    if (!o || v->direct_request || v->request_key != &t->pending_sound || o->model != m ||
        o->resource != e->resource.bytes || o->resource_bytes != e->resource.file_extent ||
        o->sequence_offset != t->sequence_offset || o->source_bank || o->bank ||
        o->source_program != 0x82 || o->program != 0x82 || o->source_flags || o->variations ||
        o->record_index >= 3)
      return 0;
    static const uint32_t frames[3] = {9, 20, 29};
    const uint32_t literal[3] = {0x00820000u | frames[o->record_index], 0, 0};
    return literal_pending_sound_row(t, 3, o->record_index, literal);
  }
  const gh_enemy202_move *c = e->reaction_move;
  uint16_t count = 0, flags = 0;
  const uint8_t *track = gh_twin_sample_intervals(t, p, 1, &count, &flags);
  return !o && v->direct_request && c && c->enemy && &c->enemy->entry == e && c->runtime.entry == e &&
         c->runtime.motion == t && c->runtime.timers == &c->enemy->timers && c->substate67_stage == 109 &&
         c->substate67_phase == (h(p + 0x2f4) == 0x6c00 ? 0x6c : 0x6b) &&
         c->pending_ai_pc == (h(p + 0x2f4) == 0x6c00 ? 0x23c620u : 0x23b968u) &&
         v->request_key == &c->reaction_sound && c->reaction_sound.model == m &&
         c->reaction_sound.actor == &e->object.view && c->reaction_sound.bank == 1 &&
         c->reaction_sound.program == v->requested_program && !c->reaction_sound.other_actor &&
         !c->reaction_sound.argument7 && !c->reaction_sound.argument8 && track && count == 1 &&
         gh_actor_sequence_interval_mask(track, count, t->sequence_time, t->sequence_window) == flags &&
         (flags & 3u) && !w(p + 0x5f0);
}
