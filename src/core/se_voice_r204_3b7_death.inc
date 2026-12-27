#include "game_actor_motion_r204_3b7_death.h"
static int r204_3b7_death_b4_birth(const struct voice *v)
{
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  gh_sequence_sound_proof o = {0};
  if (!m || !v->source_owner || v->direct_request || v->part_index != -1 || v->requested_bank ||
      v->requested_program != 0xb4 || v->request_key != &m->pending_sound || !gh_r204_3b7_death_bound(m) ||
      !gh_actor_motion_sequence_sound_proof(&m->pending_sound, &o) || o.model != model ||
      o.resource != m->b.resource || o.resource_bytes != m->b.resource_bytes ||
      o.sequence_offset != m->sequence_offset || o.record_index || o.source_bank || o.bank ||
      o.source_program != 0xb4 || o.program != 0xb4 || o.source_flags || o.variations)
    return 0;
  const int first = m->motion.offset == w(m->b.resource + 0x338);
  if (!first && m->motion.offset != w(m->b.resource + 0x340))
    return 0;
  const uint8_t literal[12] = {(uint8_t)(first ? 27 : 17), 0, 0xb4, 0, 0, 0, 0, 0, 0,
                               (uint8_t)(first ? 128 : 0), 0, 0};
  uint32_t expected[3];
  memcpy(expected, literal, 12);
  return literal_pending_sound_row(m, 1, 0, expected) &&
         !memcmp(m->pending_sound.sequence_record, literal, 12);
}
