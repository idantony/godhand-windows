#include "game_enemy_recovery_rows.h"
/* Resolve the pending event in the registered clip, including the shifted
 * format-one sound table in the second SEQ. Owners check C1, bank mapping,
 * descriptor and PCM. No event is reconstructed from a room or a frame. */
static int md1_strike_sound(const gh_actor_motion *m, const gh_sequence_sound_proof *o,
                            gh_md1_attack_set set, int program)
{
  gh_sequence_sound_proof actual;
  if (!m || !o || !gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) ||
      actual.model != o->model || actual.resource != o->resource ||
      actual.resource_bytes != o->resource_bytes || actual.record_index != o->record_index ||
      actual.sequence_offset != o->sequence_offset || actual.source_program != o->source_program ||
      actual.source_bank != o->source_bank || actual.source_flags || o->source_flags || actual.variations ||
      o->variations || actual.bank != o->bank || actual.program != program || o->program != program ||
      actual.surface != o->surface)
    return 0;
  size_t at;
  const gh_md1_attack_row *t = gh_md1_issued_attack(m->b.resource, m->b.resource_bytes, m->motion.offset,
                                                    m->sequence_offset, set, &at);
  if (!t || m->motion.frames != t->frames)
    return 0;
  const uint8_t *seq = m->b.resource + m->sequence_offset;
  const uint8_t *r = m->pending_sound.sequence_record;
  if (h(seq + 12) != (at == t->row + 4u ? 0x20u : 0x28u) || h(seq + 14) != t->sounds || h(r) >= t->frames ||
      w(r + 4) || h(r + 2) != o->source_program || w(r + 8) != o->source_bank)
    return 0;
  if (o->source_bank == 1)
    return (o->source_program == 4 || o->source_program == 6) && o->source_program == program;
  if (o->source_bank)
    return 0;
  if (o->source_program == 0xaa)
    return gh_actor_sequence_core_footstep_base(o) == program;
  return (o->source_program == 0x83 || o->source_program == 0x85 || o->source_program == 0x87 ||
          o->source_program == 0xa0) &&
         o->source_program == program;
}
