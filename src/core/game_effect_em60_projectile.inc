#include "game_actor_motion_em60_ranged23.h"
/* Original EM60 secondEFF TBL1, B8:03 body flare and B8:04 type2
 *projectile tail. Hash every authored row, including all child consumers. */
static int em60_ranged_projectile_row(const gh_game_effects *owner, unsigned index, gh_effect_view row)
{
  if ((index != 3 && index != 4) || !row.bytes || row.size != 0x2f0)
    return 0;
  const unsigned count = index == 3 ? 11u : 4u;
  gh_effect_view est = {0};
  if (lookup_est(owner, 0xb8, index, &est) || !est.bytes || est.size != 16 + count * 0x2f0 ||
      w(est.bytes + 4) != count)
    return 0;
  unsigned n = 0;
  while (n < count && row.bytes != est.bytes + 16 + n * 0x2f0)
    ++n;
  if (n == count)
    return 0;
  static const uint64_t body[] = {
      UINT64_C(0xf0f2391bf704cb1c), UINT64_C(0x97f0f41e1db4fe50), UINT64_C(0xf014bd976bdb9a80),
      UINT64_C(0x92ce8779898be787), UINT64_C(0x7a7c674dd57256e2), UINT64_C(0xc633ca28889f8210),
      UINT64_C(0x2bbf060583df5919), UINT64_C(0xdb425cd4d82c6952), UINT64_C(0xddc186f21415a8f0),
      UINT64_C(0x3f575b0a381fff82), UINT64_C(0x6f8bb1f6ae5ddd26)};
  static const uint64_t tail[] = {UINT64_C(0x6cae4e7cf921ecac), UINT64_C(0xb0e6da4e6cdd1cd4),
                                  UINT64_C(0xe5274d8756294a72), UINT64_C(0xdb9f8e09887ad786)};
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 0; i < 0x2f0; i++)
    hash = (hash ^ row.bytes[i]) * UINT64_C(0x100000001b3);
  return hash == (index == 3 ? body[n] : tail[n]);
}
static const uint8_t *em60_ranged23_effect_record(const gh_actor_model *model,
                                                  const gh_title_player_view *actor)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!m || !actor || actor->bytes != model->root.bytes || !model->enemy_entry ||
      actor != &model->enemy_entry->object.view || gh_em60_ranged23_row(m) != 0x30c4 ||
      !m->sequence_valid || m->sequence_stage || !m->sequence_effect_gate)
    return NULL;
  const uint8_t *fx = gh_em60_queued_attachment(model, actor);
  return fx && fx[8] == 3 && fx[10] == 7 && !h(actor->bytes + 0x3b2) && !h(actor->bytes + 0x3ba) ? fx
                                                                                                 : NULL;
}
