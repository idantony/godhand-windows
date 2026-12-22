#include "game_actor_motion_r804_entry.h"
/* EM79 own2118 hold has literal local6@5 and10@81, normalized EM78.SES. */
static int r804_hold56_voice(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  const gh_actor_model *m = v->model;
  const gh_actor_motion *c = m ? m->motion_owner : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const unsigned program = (unsigned)v->requested_program;
  if (!c || !e || !gh_r804_entry_binding(&c->b) || m != c->b.model || !v->source_owner ||
      v->direct_request || v->part_index != -1 || v->requested_bank < 1 ||
      v->requested_bank != v->info.bank || v->variants || v->info.program != v->requested_program ||
      (program != 6 && program != 10))
    return 0;
  const unsigned i = program == 10;
  static const uint64_t hashes[] = {UINT64_C(0x29A9FDDD4F13B681), UINT64_C(0x39B4BD6D9A14490E)};
  static const uint32_t samples[2][4] = {{0xb380u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                         {0x19ee0u, 0x2b11u, 0x5fcb80ffu, 0x0u}};
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned j = 4; j < 48; j++)
    hash = (hash ^ v->descriptor[j]) * UINT64_C(0x100000001b3);
  if (w(v->descriptor) != (program << 16 | (uint16_t)v->info.bank) || hash != hashes[i] ||
      (sample && memcmp(sample, samples[i], 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *p = m->root.bytes, *r = e->resource.bytes, *record = c->pending_sound.sequence_record;
  return o && w(p + 0x2f4) == 0x15600u && !p[0x17c3] && !h(p + 0x424) &&
         gh_actor_motion_matches_enemy_call(e, c, 0, 1, 0) && !c->blend_frames && !c->flags &&
         !c->start_frame_bits && c->motion.offset == w(r + 0x2118) && c->sequence_offset == w(r + 0x211c) &&
         v->request_key == &c->pending_sound && o->model == m && o->resource == r &&
         o->resource_bytes == e->resource.file_extent && o->sequence_offset == c->sequence_offset &&
         o->source_bank == 1 && o->source_program == program && !o->source_flags && !o->variations &&
         o->bank == 1 && o->program == v->requested_program && o->record_index == (i ? 4u : 0u) && record &&
         h(record) == (i ? 81u : 5u) && h(record + 2) == program && !w(record + 4) && w(record + 8) == 1;
}
