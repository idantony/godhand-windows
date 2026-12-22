#include "game_enemy_r703_recovery_sound.h"
/* Actual EM1F.SES direct recovery programs10/11. Keep authored age60. */
static int r703_em1f_recovery_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                    const uint8_t *sample)
{
  const gh_actor_model *m = v->model;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (o || !e || !m->work || m->work->room != 0x703 || e->request.object_kind != 0x21f ||
      e->request.dependency_kind != 0x21f || !gh_enemy_entry_is_em1f_combatant(e) || m != &e->initialize.model.model ||
      !gh_enemy_entry_model_has_registered_resource(m) || e->resource.file_extent != 1312256u ||
      m->root.bytes != e->object.view.bytes || m->part_count != 29 || !v->direct_request ||
      !v->source_owner || v->part_index != -1 || v->requested_bank < 1 ||
      v->requested_bank != v->info.bank || v->variants || v->info.program != v->requested_program ||
      (v->requested_program != 10 && v->requested_program != 11) ||
      (!v->registered_finite_voice &&
       !gh_enemy_r703_em1f_recovery_sound_request(m, (const gh_motion_sound_request *)v->request_key)))
    return 0;
  const uint8_t *p = v->descriptor;
  const unsigned n = (unsigned)v->info.program;
  if (w(p) != (n << 16 | (uint16_t)v->info.bank) || w(p + 4) != (0x022b0000u + n) || w(p + 8) != 0x255u ||
      w(p + 12) != 0x00200000u || w(p + 16) != 0x007d007du || w(p + 20) != 0x005a0040u ||
      w(p + 24) != 0x0064ff38u || w(p + 28) != 0x00080000u || w(p + 32) != 0x003c0085u ||
      w(p + 36) != 0x400u || w(p + 40) != 0xffffu || w(p + 44))
    return 0;
  return !sample || (w(sample) == (n == 10 ? 0x17900u : 0x19f40u) && w(sample + 4) == 11025u &&
                     w(sample + 8) == 0x5fcb80ffu && !w(sample + 12));
}
