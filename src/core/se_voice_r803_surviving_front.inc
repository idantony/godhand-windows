#include "game_actor_motion_r803_surviving19_front.h"
/*24E064 plays exchanged EM2C local0 from the newly issued1248/1250.
 * The local random variant1 owns a distinct finite source recording. */
static int r803_surviving_front_voice(const struct voice *v, const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!m || !gh_r803_em2c_take19_binding(&m->b) || !v->source_owner || !v->direct_request ||
      v->part_index != -1 || v->requested_bank <= 0 || v->requested_bank != v->info.bank ||
      v->requested_program || v->variants != 1 || v->info.program < 0 || v->info.program > 1)
    return 0;
  const unsigned selected = (unsigned)v->info.program;
  static const uint32_t descriptors[2][11] = {{0x2280000u, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u,
                                               0xc8ff38u, 0x10000u, 0x10145u, 0x400u, 0xffffu, 0x0u},
                                              {0x2280001u, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u,
                                               0xc8ff38u, 0x10000u, 0x10045u, 0x400u, 0xffffu, 0x0u}};
  static const uint32_t samples[2][4] = {{0x3e90u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                         {0x4cd0u, 0x2b11u, 0x5fcb80ffu, 0x0u}};
  if (w(v->descriptor) != (selected << 16 | (uint16_t)v->info.bank) ||
      memcmp(v->descriptor + 4, descriptors[selected], 44) ||
      (sample && memcmp(sample, samples[selected], 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  return gh_r803_surviving19_front_parameters(&m->b, m->motion.offset, m->sequence_offset,
                                              m->start_frame_bits, m->blend_frames, m->flags) &&
         gh_actor_motion_matches_enemy_call(model->enemy_entry, m, 2, 1, 0);
}
