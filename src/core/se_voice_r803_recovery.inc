/* R803 original13E8/13F0 shared recovery: EM2C and shield EM1C use
 * distinct SES rows but the same literal16/direct10/11 producer contract. */
static int r803_recovery_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                               const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !model->work || model->work->room != 0x803 ||
      !gh_enemy_entry_model_has_registered_resource(model) || model != &e->initialize.model.model ||
      model->root.bytes != e->object.view.bytes || !e->resource.file_extent_known ||
      e->resource.file_extent != 5387008u || e->resource.file_extent > e->resource.size ||
      !v->source_owner || v->part_index != -1 || v->requested_bank < 1 ||
      v->requested_bank != v->info.bank || v->info.program != v->requested_program || v->variants)
    return 0;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes, *d = v->descriptor;
  const unsigned dep = w(p + 0x564), which = dep == 0x21c, program = (unsigned)v->requested_program;
  if (which) {
    if (!r803_shield_voice_owner(model))
      return 0;
  } else if (dep != 0x22c || model->part_count != 30 || e->request.object_kind != 0x244 ||
             e->request.dependency_kind != 0x21a || e->request.entry_number != 1 ||
             e->request.appearance != 35 || e->request.flags != 0x64080000u ||
             e->request.dependency_flags != 1 || h(p + 0x2fe) != 0x244 || h(p + 0x640) != 1 ||
             p[0x1650] != 35 || p[0x1651] != 1 || w(p + 0x1648) != 0x21a || w(p + 0x164c) != 1 ||
             w(p + 0x1644) != e->request.flags)
    return 0;
  if (program != 10 && program != 11 && program != 16)
    return 0;
  const unsigned index = program == 16 ? 2 : program - 10;
  static const uint64_t fingerprints[2][3] = {
      {UINT64_C(0x42CBDF5914B6F3D5), UINT64_C(0x7D737F6483322B9C), UINT64_C(0x884A61642439E8C1)},
      {UINT64_C(0xE08643E55737B510), UINT64_C(0x7666AB24B4B1FAD1), UINT64_C(0x446ECCD977917855)}};
  static const uint32_t samples[2][3][4] = {{{0xc3a0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0xd900u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x10c30u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                                            {{0x15e60u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x18d60u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x1ad80u, 0x2b11u, 0x5fcb80ffu, 0x0u}}};
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned j = 4; j < 48; j++)
    hash = (hash ^ d[j]) * UINT64_C(0x100000001b3);
  if (w(d) != ((program << 16) | (uint16_t)v->info.bank) || hash != fingerprints[which][index] ||
      (sample && memcmp(sample, samples[which][index], 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_motion *m = model->motion_owner;
  const unsigned state = h(p + 0x2f4);
  if (!m || (state != 0x6b00 && state != 0x6c00) || p[0x2f6] != 1 || p[0x2f7] || p[0x17c3] > 1 ||
      h(p + 0x424) || m->blend_frames != 10 || m->flags != 2u * p[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, which ? 1 : 0, 0))
    return 0;
  if (o)
    return !v->direct_request && program == 16 && o->model == model && o->resource == r &&
           o->resource_bytes == e->resource.file_extent && o->sequence_offset == m->sequence_offset &&
           o->source_bank == 1 && o->bank == 1 && o->source_program == 16 && o->program == 16 &&
           !o->source_flags && !o->variations && !o->record_index && v->request_key == &m->pending_sound &&
           h(m->pending_sound.sequence_record) == 9 && m->motion.offset == w(r + 0x13f0) &&
           m->sequence_offset == w(r + 0x13f4);
  const gh_enemy202_move *s = e->reaction_move;
  if (!v->direct_request || program == 16 || !s || !s->enemy || &s->enemy->entry != e ||
      s->runtime.entry != e || s->runtime.motion != m || v->request_key != &s->reaction_sound ||
      s->reaction_sound.model != model || s->reaction_sound.bank != 1 ||
      s->reaction_sound.program != (int16_t)program || s->substate67_stage != 109 || !(h(p + 0x3ac) & 3u) ||
      w(p + 0x5f0) ||
      !((state == 0x6b00 && s->pending_ai_pc == 0x23b968 && s->substate67_phase == 0x6b) ||
        (state == 0x6c00 && s->pending_ai_pc == 0x23c620 && s->substate67_phase == 0x6c)))
    return 0;
  for (unsigned row = 0x13e8; row <= 0x13f0; row += 8)
    if (m->motion.offset == w(r + row) && m->sequence_offset == w(r + row + 4))
      return 1;
  return 0;
}
