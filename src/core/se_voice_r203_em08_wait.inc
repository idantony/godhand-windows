#include "game_enemy_r203_em08_wait.h"
/*274520's actual EM08 wait cue uses the mounted EM08.SES PCM. */
static int r203_em08_wait_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !t || o || !v->direct_request || !v->source_owner || v->part_index != -1 || v->variants ||
      !gh_actor_motion_r203_em08_binding(&t->b) || !e->resource.file_extent_known ||
      e->resource.file_extent != 3746112u || e->resource.file_extent > e->resource.size ||
      v->requested_bank != v->info.bank || v->requested_program != v->info.program)
    return 0;
  const unsigned program = (uint16_t)v->info.program;
  if (program != 10 && program != 11)
    return 0;
  int32_t bank = -1;
  if (gh_enemy_se_resolve_002cb418(e->b.banks, 0x208, &bank) || bank != v->info.bank)
    return 0;
  const uint8_t *d = v->descriptor;
  if (w(d) != ((program << 16) | (uint16_t)bank) || w(d + 4) != 0x022b0000u + program ||
      w(d + 8) != 0x255u || w(d + 12) != 0x200000u || w(d + 16) != 0x7d007du || w(d + 20) != 0x5a0040u ||
      w(d + 24) != 0x64ff38u || w(d + 28) != 0x80000u || w(d + 32) != 0x85u || w(d + 36) != 0x400u ||
      w(d + 40) != 0xffffu || w(d + 44))
    return 0;
  if (sample && (w(sample) != (program == 10 ? 0x11630u : 0x143a0u) || w(sample + 4) != 0x2b11u ||
                 w(sample + 8) != 0x5fcb80ffu || w(sample + 12)))
    return 0;
  /* Birth is synchronous; an issued finite cue may outlive6C and C1. */
  return v->registered_finite_voice || gh_enemy_r203_em08_recovery_sound_request(m, v->request_key);
}
