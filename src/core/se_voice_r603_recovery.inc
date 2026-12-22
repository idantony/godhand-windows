/* R603's original EM70 placement0 is EM74. 23C164/23CFEC select
 * row223C without MT; 27436C emits its native local10/11 after the cue. */
static int r603_recovery_voice(const struct voice *v, const gh_sequence_sound_proof *origin,
                               const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const uint8_t *d = v->descriptor;
  const unsigned program = (unsigned)v->requested_program;
  if (!e || !model->work || model->work->room != 0x603 || e->b.work != model->work ||
      !gh_enemy_entry_model_has_registered_resource(model) || model != &e->initialize.model.model ||
      model->root.bytes != e->object.view.bytes || model->part_count != 37 ||
      !e->resource.file_extent_known || e->resource.file_extent != 5085312u ||
      e->resource.file_extent > e->resource.size || e->request.object_kind != 0x270 ||
      e->request.entry_number > 4 || e->request.appearance || e->request.flags || !v->source_owner ||
      v->part_index != -1 || v->requested_bank < 1 || v->requested_bank != v->info.bank ||
      (program != 10 && program != 11) || v->info.program != (int16_t)program || v->variants)
    return 0;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  const unsigned stamp = e->request.entry_number;
  static const unsigned exchange[] = {0, 0, 1, 2, 4};
  if (e->request.dependency_kind != (stamp ? 0x270u : 0x274u) ||
      e->request.dependency_flags != exchange[stamp])
    return 0;
  unsigned occurrence = 0;
  uint32_t dep = e->request.dependency_kind;
  gh_enemy_texture_exchange_selection_002082c0(dep, e->request.dependency_flags, &occurrence, &dep);
  if (dep < 0x270 || dep > 0x274 || h(p + 0x2fe) != 0x270 || w(p + 0x564) != dep || h(p + 0x640) != stamp ||
      p[0x1650] || p[0x1651] != stamp || w(p + 0x1648) != e->request.dependency_kind ||
      w(p + 0x164c) != e->request.dependency_flags || w(p + 0x1644))
    return 0;
  const unsigned volume = program == 10 ? 125u : dep == 0x274 ? 115u : 110u;
  const uint32_t source_flags = program == 11 && dep != 0x274 ? 5u : 0x85u;
  const uint32_t sample_offset =
      dep == 0x274 ? (program == 10 ? 0x103e0u : 0x12870u) : (program == 10 ? 0x19280u : 0x1adc0u);
  static const unsigned rows[] = {0x2224, 0x2248, 0x2230, 0x2254, 0x223c};
  const unsigned row = rows[dep - 0x270];
  if (w(d) != ((program << 16) | (uint16_t)v->info.bank) ||
      w(d + 4) != ((dep == 0x274 ? 0x022b0000u : 0x022a0000u) | program) || w(d + 8) != 0x255 ||
      w(d + 12) != 0x200000 || w(d + 16) != (volume | (volume << 16)) || w(d + 20) != 0x5a0040 ||
      w(d + 24) != 0x64ff38 || w(d + 28) != 0x30000 || w(d + 32) != source_flags || w(d + 36) != 0x400 ||
      w(d + 40) != 0xffff || w(d + 44) ||
      (sample && (w(sample) != sample_offset || w(sample + 4) != 11025 || w(sample + 8) != 0x5fcb80ff ||
                  w(sample + 12))))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_motion *m = model->motion_owner;
  const gh_enemy202_move *s = e->reaction_move;
  if (origin || !v->direct_request || !m || !s || s->runtime.entry != e || s->runtime.motion != m ||
      !s->enemy || &s->enemy->entry != e || v->request_key != &s->reaction_sound ||
      s->reaction_sound.model != model || s->reaction_sound.bank != 1 ||
      s->reaction_sound.program != (int16_t)program || s->substate67_stage != 109 ||
      (((s->pending_ai_pc != 0x23b968 || s->substate67_phase != 0x6b) || h(p + 0x2f4) != 0x6b00) &&
       ((s->pending_ai_pc != 0x23c620 || s->substate67_phase != 0x6c) || h(p + 0x2f4) != 0x6c00)))
    return 0;
  return p[0x2f6] == 1 && !p[0x2f7] && !p[0x17c3] && !h(p + 0x424) && (h(p + 0x3ac) & 3u) &&
         !w(p + 0x5f0) && gh_actor_motion_matches_enemy_call(e, m, 0, 0, 0) && m->blend_frames == 10 &&
         !m->flags && m->motion.offset == w(r + row) && m->sequence_offset == w(r + row + 4);
}
