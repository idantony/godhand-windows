/*2590A8 issues the receiver's own hurt0 after binding F24/F2C.
 *The two EM0F.SES variants retain their captured finite source and age.*/
#include "game_enemy_damage.h"
static int r700_wave_body_reaction_voice(const struct voice *v, const gh_sequence_sound_proof *origin,
                                         const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const int em0d = e && m && gh_r700_em0d25_owner(&m->b);
  if (origin || !e || !m ||
      (!em0d && (!gh_r700_wave_walk_binding(&m->b) || e->request.dependency_kind != 0x20f)) ||
      !v->source_owner || !v->direct_request || v->part_index != -1 ||
      (em0d ? v->requested_bank != v->info.bank : v->requested_bank != 1) || v->info.bank <= 0 ||
      v->requested_program || v->info.program < 0 || v->info.program > 1 || v->variants != 1)
    return 0;
  const unsigned pick = (unsigned)v->info.program;
  static const uint64_t hash[2] = {UINT64_C(0x505030201238db92), UINT64_C(0x8cd0908f6154f5dc)};
  static const uint32_t pcm[2][4] = {{0x87c0, 11025, 0x5fcb80ff, 0}, {0x93c0, 11025, 0x5fcb80ff, 0}};
  uint64_t hsh = UINT64_C(14695981039346656037);
  for (unsigned i = 4; i < 48; i++)
    hsh = (hsh ^ v->descriptor[i]) * UINT64_C(1099511628211);
  const uint64_t em0d_hash[2] = {UINT64_C(0x39c988dbef36207e), UINT64_C(0xdf47e1af55a0fe4c)};
  const uint32_t em0d_pcm[2][4] = {{0xc440, 11025, 0x5fcb80ff, 0}, {0xca90, 11025, 0x5fcb80ff, 0}};
  if (w(v->descriptor) != ((pick << 16) | (uint16_t)v->info.bank) ||
      hsh != (em0d ? em0d_hash[pick] : hash[pick]) ||
      (sample && memcmp(sample, em0d ? em0d_pcm[pick] : pcm[pick], 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_enemy_actor *a = (const gh_enemy_actor *)e;
  const gh_enemy202_move *move = e->reaction_move;
  if (!gh_enemy_r700_wave_body_retained(a) || !move || move->enemy != a || move->runtime.entry != e ||
      move->runtime.motion != m || move->dispatch_pc != 0x24c0f0 || move->pending_ai_pc != 0x258d80 ||
      move->state1_phase != 8 || v->request_key != &move->reaction_sound ||
      move->reaction_sound.model != model || move->reaction_sound.actor != &e->object.view ||
      move->reaction_sound.bank != 1 || move->reaction_sound.program || move->reaction_sound.other_actor ||
      move->reaction_sound.part || move->reaction_sound.argument7 || move->reaction_sound.argument8 ||
      w(model->root.bytes + 0x2f4) != 0x1101u || h(model->root.bytes + 0x424) || m->start_frame_bits ||
      m->blend_frames != 3 || m->flags != 2u * model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0))
    return 0;
 return gh_r702_pair(&m->b,m->motion.offset,m->sequence_offset,em0d?0xaf4:0xf24)||
  gh_r702_pair(&m->b,m->motion.offset,m->sequence_offset,em0d?0xafc:0xf2c);
}
