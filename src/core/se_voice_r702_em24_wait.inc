#include "game_actor_motion_r702_native.h"
/*23BE80/23CCE0 retain their real no-sound SEQ through274750's direct10/11. */
static int r702_em24_wait_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !m || !gh_r702_em24_binding(&m->b) || model != m->b.model || !v->source_owner ||
      v->part_index != -1 || !v->direct_request || v->requested_bank < 1 ||
      v->requested_bank != v->info.bank || v->variants || v->requested_program != v->info.program || o)
    return 0;
  static const struct {
    uint8_t program;
    uint64_t hash;
    uint32_t pcm[4];
  } desc[] = {{10, UINT64_C(0x42cbdf5914b6f3d5), {0xca40u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
              {11, UINT64_C(0x7d737f6483322b9c), {0xfa50u, 0x2b11u, 0x5fcb80ffu, 0x0u}}};
  unsigned i = 0;
  for (; i < 2; i++)
    if (desc[i].program == v->info.program)
      break;
  if (i == 2)
    return 0;
  const uint8_t *d = v->descriptor;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned k = 4; k < 48; k++)
    hash = (hash ^ d[k]) * UINT64_C(1099511628211);
  if (w(d) != ((uint32_t)(uint16_t)v->info.program << 16 | (uint16_t)v->info.bank) ||
      hash != desc[i].hash || (sample && memcmp(sample, desc[i].pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *p = model->root.bytes;
  const gh_enemy202_move *c = e->reaction_move;
  if (!c || !c->enemy || &c->enemy->entry != e || c->runtime.entry != e || c->runtime.motion != m ||
      c->substate67_stage != 109 || c->substate67_phase != (c->pending_ai_pc == 0x23c620 ? 0x6c : 0x6b) ||
      (c->pending_ai_pc != 0x23b968 && c->pending_ai_pc != 0x23c620) ||
      h(p + 0x2f4) != (c->pending_ai_pc == 0x23c620 ? 0x6c00 : 0x6b00) || p[0x2f6] != 1 || p[0x2f7] ||
      p[0x17c3] || h(p + 0x424) || !(h(p + 0x3ac) & 3u) || w(p + 0x5f0) ||
      v->request_key != &c->reaction_sound || c->reaction_sound.model != model ||
      c->reaction_sound.bank != 1 || c->reaction_sound.program != v->requested_program ||
      !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || m->blend_frames != 10)
    return 0;
  const uint8_t *r = e->resource.bytes;
  return (m->motion.offset == w(r + 0x18dc) && m->sequence_offset == w(r + 0x18e0)) ||
         (m->motion.offset == w(r + 0x18e4) && m->sequence_offset == w(r + 0x18e8));
}
