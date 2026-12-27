#include "game_actor_motion_r602_em64_hurt.h"
#include "game_enemy_r602_em64_hurt.h"
/* Original 24CB70 direct local424=0, with its authored one alternate.
 * The queued voice keeps the shared finite source/epoch receipt after
 * the issuing short-hurt C1 and synchronous callback have gone away. */
static int r602_hurt_profile(const struct voice *v, int16_t bank, int16_t program, const uint8_t *d,
                             const uint8_t *sample)
{
  const gh_actor_motion *m = v && v->model ? v->model->motion_owner : NULL;
  if (!m || !gh_r602_em64_attack_resource(&m->b) || !v->source_owner || !v->direct_request ||
      v->part_index != -1 || v->requested_bank != 1 || bank != 1 || v->requested_program ||
      v->variants != 1 || program < 0 || program > 1 || w(d) != ((unsigned)program << 16 | 1u))
    return 0;
  if (!v->registered_r602_hurt &&
      !gh_enemy_r602_em64_hurt_sound_request(v->model, (const gh_motion_sound_request *)v->request_key))
    return 0;
  static const uint64_t descriptor_hash[2] = {UINT64_C(0x56663298070c55d5), UINT64_C(0xc90554f687c489b3)};
  static const uint32_t pcm[2][4] = {{0x14b50u, 0x5622u, 0x5fcb80ffu, 0x0u},
                                     {0x18cc0u, 0x5622u, 0x5fcb80ffu, 0x0u}};
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 4; i < 48; ++i)
    hash = (hash ^ d[i]) * UINT64_C(1099511628211);
  return hash == descriptor_hash[program] && (!sample || !memcmp(sample, pcm[program], 16));
}
