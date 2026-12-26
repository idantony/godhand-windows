/* The EM08 partner and EM70 group issue local 4 from their attack SEQs.
 * SES chooses the final program before the duplicate-age test. Retain
 * the issued clip at reservation, then recheck its bank and sample while
 * the finite voice is pending, even if the action has already changed. */
#include "game_actor_motion_r603_attack.h"
/* All original EM08 rush2A sound records: start CORE8D frame6,
 * normal/hot attack CORE8F frame6, finish CORE8D frame2. */
static int partner_rush_core_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                   const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const unsigned program = (unsigned)v->info.program;
  if (!m || !e || !v->source_owner || v->direct_request || v->part_index != -1 || v->info.bank ||
      v->requested_bank || v->requested_program != v->info.program || v->variants ||
      (program != 0x8d && program != 0x8f) || !gh_actor_motion_r203_em08_binding(&m->b))
    return 0;
  const uint8_t *d = v->descriptor;
  const int attack = program == 0x8f;
  if (w(d) != (program << 16) || w(d + 4) != (attack ? 0x020b005eu : 0x020b005cu) || w(d + 8) != 0x246u ||
      w(d + 12) != 0x200000u || w(d + 16) != (attack ? 0x00640064u : 0x00500050u) ||
      w(d + 20) != 0x5a0040u || w(d + 24) != (attack ? 0x01000100u : 0x00800080u) ||
      w(d + 28) != (attack ? 0u : 0x60000u) || w(d + 32) != (attack ? 5u : 0x30005u) ||
      w(d + 36) != 0x300u || w(d + 40) != 0xffffu || w(d + 44))
    return 0;
  if (sample &&
      (w(sample) != (attack ? 0x92400u : 0x95340u) || w(sample + 4) != (attack ? 18000u : 16000u) ||
       w(sample + 8) != 0x5fc080ffu || w(sample + 12)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  if (!o || o->source_bank || o->bank || o->source_flags || o->variations || o->source_program != program ||
      o->program != (int)program || o->model != model || o->resource != e->resource.bytes ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      v->request_key != &m->pending_sound || !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) ||
      m->flags || m->start_frame_bits || m->blend_frames != 3)
    return 0;
  const uint8_t *p = model->root.bytes, *record = m->pending_sound.sequence_record;
  if (h(p + 0x2f4) != 0x2a00 || p[0x2f7] || h(record + 2) != program || w(record + 4) || w(record + 8))
    return 0;
  if (attack)
    return p[0x2f6] == 3 && !o->record_index && h(record) == 6 &&
           m->motion.offset == w(o->resource + 0x1e8c) &&
           (m->sequence_offset == w(o->resource + 0x1e90) || m->sequence_offset == w(o->resource + 0x1e94));
  return (p[0x2f6] == 1 && o->record_index == 1 && h(record) == 6 &&
          m->motion.offset == w(o->resource + 0x1e84) && m->sequence_offset == w(o->resource + 0x1e88)) ||
         (p[0x2f6] == 5 && !o->record_index && h(record) == 2 &&
          m->motion.offset == w(o->resource + 0x1e98) && m->sequence_offset == w(o->resource + 0x1e9c));
}

/* SEQ38E880 record 1 is external EM08.SES31. The zero at +28
 * selects AFD row 0, not PCM sample 0. Pin its original issuer. */
static int partner_guard_adx(const struct voice *v, const gh_sequence_sound_proof *o)
{
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const uint8_t *d = v->descriptor;
  if (!m || !e || m->b.model != model || !gh_actor_motion_r203_em08_binding(&m->b) || !v->source_owner ||
      v->direct_request || v->part_index != -1 || v->info.bank < 1 || v->requested_bank != v->info.bank ||
      v->requested_program != 31 || v->info.program != 31 || v->variants ||
      w(d) != (0x1f0000u | (uint16_t)v->info.bank) || w(d + 4) != 0x300000u || w(d + 8) != 0x264u ||
      w(d + 12) != 0x220000u || w(d + 16) != 0x7f007fu || w(d + 20) != 0x5a0040u || w(d + 24) ||
      w(d + 28) || w(d + 32) != 5 || w(d + 36) || w(d + 40) || w(d + 44))
    return 0;
  if (!o)
    return v->registered_r203_guard_adx;
  if (o->source_bank != 1 || o->bank != 1 || o->source_program != 31 || o->program != 31 ||
      o->source_flags || o->variations || o->record_index != 1 || o->model != model ||
      o->resource != e->resource.bytes || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || v->request_key != &m->pending_sound ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || m->start_frame_bits || m->flags ||
      m->blend_frames != 10)
    return 0;
  const uint8_t *p = model->root.bytes, *r = m->pending_sound.sequence_record;
  return h(p + 0x2f4) == 0x2d00 && p[0x2f6] == 1 && !p[0x2f7] && h(r) == 10 && h(r + 2) == 31 &&
         !w(r + 4) && w(r + 8) == 1 && m->motion.offset == w(o->resource + 0x1e7c) &&
         m->sequence_offset == w(o->resource + 0x1e80);
}

static int partner_attack_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                const uint8_t *sample)
{

  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || m->b.model != model || !v->source_owner || v->direct_request || v->part_index != -1 ||
      v->info.bank < 1 || v->requested_bank != v->info.bank)
    return 0;
  const int partner = gh_actor_motion_r203_em08_binding(&m->b);
  if (!partner && !gh_r603_attack_owner(&m->b))
    return 0;
  const unsigned id = (unsigned)v->info.program;
  const int fixed = partner && v->requested_program == 6;
  const unsigned variants = partner ? 3 : 2;
  if (fixed ? (id != 6 || v->variants)
            : (v->requested_program != 4 || v->variants != variants || id < 4 || id > 4 + variants))
    return 0;

  const uint8_t *p = model->root.bytes, *d = v->descriptor;
  const int leader = !partner && w(p + 0x564) == 0x274;
  const unsigned volume = partner ? 127 : leader && id == 6 ? 115 : 120;
  const uint32_t age = partner && id == 7 ? 0 : 3;
  const uint32_t flags = (age << 16) | (id == 4 ? variants << 8 : 0) | 0x85u;
  if (w(d) != ((id << 16) | (uint16_t)v->info.bank) || w(d + 4) != 0x022a0000u + id ||
      w(d + 8) != (partner && id == 7 ? 0x255u : 0x250u) || w(d + 12) != 0x200000u ||
      w(d + 16) != volume * 0x10001u || w(d + 20) != 0x5a0040u || w(d + 24) != 0xc8ff38u ||
      w(d + 28) != 0x60000u || w(d + 32) != flags || w(d + 36) != 0x400u || w(d + 40) != 0xffffu ||
      w(d + 44))
    return 0;
  static const uint32_t offsets[][4] = {
      {0x42b0, 0x4b60, 0x5140, 0x5fd0}, {0xb770, 0xbb70, 0xc6d0, 0}, {0x98d0, 0x9cc0, 0xa130, 0}};
  if (sample && (w(sample) != offsets[partner  ? 0
                                      : leader ? 2
                                               : 1][id - 4] ||
                 w(sample + 4) != 11025 || w(sample + 8) != 0x5fcb80ffu || w(sample + 12)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  if (!o || o->source_bank != 1 || o->bank != 1 || o->model != model || o->source_flags ||
      o->source_program != v->requested_program || o->program != v->requested_program || o->variations ||
      v->request_key != &m->pending_sound || o->resource != e->resource.bytes ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset)
    return 0;
  const uint8_t *record = m->pending_sound.sequence_record;
  if (h(record + 2) != o->source_program || w(record + 4) || w(record + 8) != 1)
    return 0;
  if (partner && h(p + 0x2f4) == 0x2d00) {
    return !fixed && !o->record_index && p[0x2f6] == 1 && !p[0x2f7] && h(record) == 7 &&
           gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) && !m->flags && !m->start_frame_bits &&
           m->blend_frames == 10 && m->motion.offset == w(o->resource + 0x1e7c) &&
           m->sequence_offset == w(o->resource + 0x1e80);
  }
  if (partner && h(p + 0x2f4) == 0x2a00) {
    /* Original EM06 1E84 SEQ38F480: local4 at frame5. SES
     * performs its original4..7 variation before reservation. */
    return !fixed && !o->record_index && p[0x2f6] == 1 && !p[0x2f7] && h(record) == 5 &&
           gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) && !m->flags && !m->start_frame_bits &&
           m->blend_frames == 3 && m->motion.offset == w(o->resource + 0x1e84) &&
           m->sequence_offset == w(o->resource + 0x1e88);
  }
  if (partner) {
    const int second = p[0x2f6] == 3;
    if (o->record_index || (p[0x2f6] != 1 && !second) || h(p + 0x2f4) != 0x2b00 || p[0x2f7] ||
        !gh_r202_escort_combo(model, &e->object.view, second))
      return 0;
    const int hot = m->sequence_offset == w(o->resource + (second ? 0x160c : 0x1600));
    return fixed == (second && !hot) && h(record) == (second ? (hot ? 11 : 13) : 9);
  }
  if (!gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) ||
      !gh_r603_attack_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                 m->blend_frames, m->flags))
    return 0;
  return p[0x2f6] == 1 && (h(p + 0x2f4) == 0x3700 ? (o->record_index == 3 && h(record) == 5)
                                                  : (!o->record_index && h(record) == 2));
}
