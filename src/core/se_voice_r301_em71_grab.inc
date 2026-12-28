#include "game_actor_motion_r301_em71_pair.h"
/* EM70 FF0 record6 is frame41 local4, resolved from runtime271.
 * Original SES4..6 is one two-variation finite family, not a direct call. */
static int r301_em71_grab_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  /* 1010 explicitly asks for local 6. FF0 instead resolves local 4
   * through the two variations. Both read the same SES and sample row. */
  const int escape = v && v->requested_program == 12 && v->variants == 1 &&
                     (v->info.program == 12 || v->info.program == 13);
  const int paired = v && v->requested_program == 6 && !v->variants && v->info.program == 6;
  if (!e || !m || !model->work || model->work->room != 0x301 || e->b.work != model->work ||
      model != &e->initialize.model.model || model->root.bytes != e->object.view.bytes ||
      e->request.object_kind != 0x270 || e->request.entry_number != 2 ||
      e->request.dependency_kind != 0x270 || e->request.dependency_flags != 1 || e->request.flags ||
      e->request.appearance || e->initialize.model.occurrence || model->part_count != 37 ||
      e->resource.file_extent != 5085312u || !v->source_owner || v->direct_request || v->part_index != -1 ||
      v->requested_bank <= 0 || v->info.bank != v->requested_bank ||
      (!escape && !paired && (v->requested_program != 4 || v->variants != 2 ||
        v->info.program < 4 || v->info.program > 6)))
    return 0;
  int32_t bank = -1;
  if (gh_enemy_se_resolve_002cb418(e->b.banks, 0x271, &bank) || bank != v->info.bank)
    return 0;
  const unsigned variant = (unsigned)v->info.program - (escape ? 12u : 4u);
  if (escape) {
    const unsigned level = variant ? 125 : 123;
    const uint32_t words[12] = {((uint32_t)v->info.program << 16) | (uint16_t)bank,
                                0x012e000cu + variant,
                                0x255u,
                                0x00200000u,
                                level * 0x10001u,
                                0x005a0040u,
                                0x0064ff9cu,
                                0x00020000u,
                                variant ? 0x00030045u : 0x00030145u,
                                0x400u,
                                0xffffu,
                                0};
    if (memcmp(v->descriptor, words, sizeof words))
      return 0;
  } else {
    static const uint32_t descriptor[12] = {0,           0x022a0004u, 0x250u,      0x00200000u,
                                            0x00780078u, 0x005a0040u, 0x00c8ff38u, 0x00060000u,
                                            0x00030285u, 0x400u,      0xffffu,     0};
    for (unsigned i = 0; i < 12; i++) {
      const uint32_t want = i == 0              ? ((uint32_t)v->info.program << 16) | (uint16_t)bank
                            : i == 1            ? descriptor[i] + variant
                            : i == 8 && variant ? 0x00030085u
                                                : descriptor[i];
      if (w(v->descriptor + 4 * i) != want)
        return 0;
    }
  }
  static const uint32_t offsets[] = {0xb770, 0xbb70, 0xc6d0, 0x15d20, 0x17760};
  const uint32_t sample_words[4] = {offsets[variant + (escape ? 3u : 0u)], 11025u, 0x5fcb80ffu, 0};
  if (sample && memcmp(sample, sample_words, 16))
    return 0;
  if (v->registered_finite_voice) {
    gh_object_source_witness now;
    return v->finite_source_known && v->finite_resource == e->resource.bytes &&
           v->finite_resource_bytes == 5085312u &&
           finite_resource_source(model, v->finite_resource, v->finite_resource_bytes, &now) &&
           same_finite_source(&now, &v->finite_source);
  }
  /* The final 1008 row returns to the two-variation request on frame 2. */
  if (escape || paired ||
      (model->root.bytes && model->root.size > 0x2f6 && model->root.bytes[0x2f6] == 5)) {
    const uint32_t cue[] = {escape ? 0x000c0017u : paired ? 0x00060008u : 0x00040002u, 0, 1};
    const int program = escape ? 12 : paired ? 6 : 4;
    return gh_r301_em71_pair_lender(e, model->work) &&
           model->root.bytes[0x2f6] == (escape   ? 7
                                        : paired ? 1
                                                 : 5) &&
           o && o->model == model && o->resource == e->resource.bytes &&
           o->resource_bytes == e->resource.file_extent && o->sequence_offset == m->sequence_offset &&
           v->request_key == &m->pending_sound && !o->source_flags && !o->variations &&
           o->source_bank == 1 && o->bank == 1 && o->source_program == program && o->program == program &&
           !o->record_index && literal_pending_sound_row(m, paired ? 1 : 3, 0, cue);
  }
  if (!gh_r301_em71_turn_resource(&m->b) ||
      !gh_r301_em71_grab_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                    m->blend_frames, m->flags) ||
      !m->bound || !m->complete || !m->sequence_valid ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || !o || o->model != model ||
      o->resource != e->resource.bytes || o->resource_bytes != 5085312u ||
      o->sequence_offset != m->sequence_offset || v->request_key != &m->pending_sound || o->source_flags ||
      o->variations || o->source_bank != 1 || o->bank != 1 || o->source_program != 4 || o->program != 4 ||
      o->record_index != 6)
    return 0;
  static const uint32_t literal[3] = {0x00040029u, 0, 1};
  return literal_pending_sound_row(m, 7, 6, literal);
}
