#include "game_actor_motion_r703_square_death.h"
/*Reuse the live real-ISO R703 primary and resource/MD registration. No fake
 *DAT, model, source epoch or native call is introduced for positive cases. */
static void verify_r703_square_death_contract(gh_enemy_actor *a, const gh_enemy_actor_bindings *bindings)
{
  gh_actor_motion *m = &a->motion.motion;
  gh_actor_motion_bindings b = m->b;
  uint8_t *p = a->entry.object.view.bytes;
  const size_t bytes = a->entry.object.view.size;
  uint8_t *saved = malloc(bytes);
  C(saved);
  memcpy(saved, p, bytes);
  const gh_game_mt random = bindings->entry.init->random;
  C(bindings->entry.work->room == 0x703 && b.model == &a->entry.initialize.model.model &&
    b.resource == a->entry.resource.bytes && b.resource_bytes == 1312256u);
  for (unsigned before = 1; before <= 3; ++before) {
    put(p + 0x548, 4000u);
    put(p + 0x2f4, 2u);
    put(p + 0x17ac, before);
    put(p + 0x17b4, 3u);
    put(p + 0x17a4, 3u);
    put(p + 0x17a8, 3u);
    p[0x17c3] = 0;
    C(gh_r703_square_death_resource(&b));
    for (unsigned row = 0x1760; row <= 0x1768; row += 8) {
      const size_t mot = word(b.resource + row), seq = word(b.resource + row + 4);
      C(gh_r703_square_death_parameters(&b, mot, seq, 0, 5, 0));
      C(!gh_r703_square_death_parameters(&b, mot, seq, 1, 5, 0));
      C(!gh_r703_square_death_parameters(&b, mot, seq, 0, 2, 0));
      C(!gh_r703_square_death_parameters(&b, mot, seq, 0, 5, 2));
      C(!gh_r703_square_death_parameters(&b, mot, word(b.resource + (row == 0x1760 ? 0x176c : 0x1764)), 0,
                                         5, 0));
    }
    put(p + 0x2f4, 0x50202u);
    C(gh_r703_square_death_resource(&b));
    gh_actor_motion_bindings foreign = b;
    foreign.resource_bytes--;
    C(!gh_r703_square_death_resource(&foreign));
    foreign = b;
    foreign.resource++;
    C(!gh_r703_square_death_resource(&foreign));
    foreign = b;
    foreign.borrowed_resource_owner = b.model;
    C(!gh_r703_square_death_resource(&foreign));
    foreign = b;
    foreign.borrowed_resource_snapshot_known = 1;
    C(!gh_r703_square_death_resource(&foreign));
    p[0x17c3] = 1;
    C(!gh_r703_square_death_resource(&b));
    p[0x17c3] = 0;
    put(p + 0x17b4, 4u);
    C(!gh_r703_square_death_resource(&b));
    put(p + 0x17b4, 3u);
    put(p + 0x17a8, 2u);
    C(!gh_r703_square_death_resource(&b));
    put(p + 0x17a8, 3u);
    put(p + 0x548, 4000u | (1u << 16));
    C(!gh_r703_square_death_resource(&b));
  }
  put(p + 0x548, 4000u);
  put(p + 0x17ac, 0);
  C(!gh_r703_square_death_resource(&b));
  put(p + 0x17ac, 4);
  C(!gh_r703_square_death_resource(&b));
  /*A missing parent must reject, even for a superficially completed clip.
  *Requires the reviewed null-model guard before row()->motion_owner. */
  gh_actor_motion orphan = {0};
  orphan.bound = orphan.complete = orphan.sequence_valid = 1;
  C(!gh_r703_square_death_row(&orphan));
  C(!memcmp(&random, &bindings->entry.init->random, sizeof(random)));
  memcpy(p, saved, bytes);
  free(saved);
}
