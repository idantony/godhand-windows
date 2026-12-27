#include "game_actor_motion_r203_partner_air.h"
/*254958's local cue and the original floor/recovery SEQ sounds. */
static int r203_partner_air_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                  const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !t || !v->source_owner || v->part_index != -1 || v->requested_bank != v->info.bank ||
      (!gh_actor_motion_r203_em08_binding(&t->b) && !gh_actor_motion_r203_em1c_binding(&t->b)) ||
      !e->resource.file_extent_known || e->resource.file_extent != 3746112u ||
      e->resource.file_extent > e->resource.size)
    return 0;
  const unsigned dep = e->request.dependency_kind, program = (uint16_t)v->info.program;
  const int local = v->info.bank > 0;
  if (!v->registered_finite_voice) {
    if (local) {
      if (o || !v->direct_request || !gh_enemy_r203_partner_air_sound_request(m, v->request_key))
        return 0;
    } else {
      const unsigned row = gh_r203_partner_air_row(t), base = dep == 0x208 ? 0x1710 : 0x12d8;
      if (!o || v->direct_request || !row || v->request_key != &t->pending_sound || o->model != m ||
          o->resource != e->resource.bytes || o->resource_bytes != e->resource.file_extent ||
          o->sequence_offset != t->sequence_offset || o->source_bank || o->bank || o->source_flags ||
          o->variations)
        return 0;
      static const uint8_t floor[12] = {1, 0, 0xb4};
      static const uint8_t recovery[2][24] = {
          {2, 0, 0x8d, 0, 0, 0, 0, 0, 0, 0, 0, 0, 12, 0, 0xae, 0, 0, 0, 0, 0, 0, 0, 0, 0},
          {1, 0, 0x8d, 0, 0, 0, 0, 0, 0, 0, 0, 0, 13, 0, 0xae, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
      const uint8_t *literal = NULL;
      unsigned count = 0;
      if (row == base + 8) {
        literal = floor;
        count = 1;
      } else if (row == base + 16) {
        literal = recovery[dep == 0x21c];
        count = 2;
      }
      if (!literal || o->record_index >= count)
        return 0;
      uint32_t words[3];
      memcpy(words, literal + 12 * o->record_index, 12);
      if (!literal_pending_sound_row(t, count, o->record_index, words) ||
          o->source_program != h(literal + 12 * o->record_index + 2))
        return 0;
      if (o->source_program == 0xae) {
        if (gh_actor_sequence_core_footstep_base(o) != o->program)
          return 0;
      } else if (o->program != o->source_program)
        return 0;
    }
  }
  if (local) {
    int32_t bank = -1;
    if (!v->direct_request || v->requested_program || v->variants != (dep == 0x208 ? 3u : 2u) ||
        program > (dep == 0x208 ? 3u : 2u) || gh_enemy_se_resolve_002cb418(e->b.banks, dep, &bank) ||
        bank != v->info.bank)
      return 0;
    static const uint64_t hashes[2][4] = {
        {UINT64_C(0x3b9d6906f5356808), UINT64_C(0xa76208c1adbcb544), UINT64_C(0x0bca0c8c4cef0d27),
         UINT64_C(0x3701201d60e7c6e6)},
        {UINT64_C(0x9f647a57c6585f3a), UINT64_C(0xb454ae0f767fe8f5), UINT64_C(0x3b493f613d56f53e), 0}};
    static const uint32_t offsets[2][4] = {{0x72c0, 0x7d70, 0x8500, 0x9260}, {0x9ab0, 0xa140, 0xaa90, 0}};
    uint64_t hash = UINT64_C(14695981039346656037);
    for (unsigned i = 4; i < 48; i++)
      hash = (hash ^ v->descriptor[i]) * UINT64_C(1099511628211);
    return w(v->descriptor) == ((program << 16) | (uint16_t)bank) &&
           hash == hashes[dep == 0x21c][program] &&
           (!sample || (w(sample) == offsets[dep == 0x21c][program] && w(sample + 4) == 0x2b11u &&
                        w(sample + 8) == 0x5fcb80ffu && !w(sample + 12)));
  }
  if (v->direct_request)
    return 0;
  if (v->requested_program == 0xb4 || v->requested_program == 0x8d) {
    const int b4 = v->requested_program == 0xb4;
    if (v->variants || program != (uint16_t)v->requested_program || w(v->descriptor) != (program << 16))
      return 0;
    uint64_t hash = UINT64_C(14695981039346656037);
    for (unsigned i = 4; i < 48; i++)
      hash = (hash ^ v->descriptor[i]) * UINT64_C(1099511628211);
    return hash == (b4 ? UINT64_C(0x660157c4c8f01ac2) : UINT64_C(0x9145ef4a3542c459)) &&
           (!sample || (w(sample) == (b4 ? 0xe6d0u : 0x95340u) && w(sample + 4) == 0x3e80u &&
                        w(sample + 8) == 0x5fc080ffu && !w(sample + 12)));
  }
  return v->variants <= 1 &&
         core_walk_sample_family(v->requested_program, v->info.program, v->descriptor, sample);
}
