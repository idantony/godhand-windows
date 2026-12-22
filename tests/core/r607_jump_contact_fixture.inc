#include "game_actor_motion_r206_body.h"

/* A falling EM42 hits a different EMS actor after its landing. The TXE
 * of the source and receiver selects both the takeoff and recoil rows. */
static void verify_r607_jump_contact(gh_enemy_ems *owner, gh_game_init_state *init, gh_room_pools *pools,
                                     gh_boot_work *work)
{
  gh_game_title_player player = {0};
  int present = 0;
  uint32_t pc = 0;
  C(!gh_game_player_construct_00312f00(&player, pools, work, &present) && present);
  put(player.view.bytes + 0x548, 0x00640064);
  gh_enemy_actor *actors[2] = {0};
  for (unsigned i = 0; i < 2; ++i) {
    gh_game_title_player *body = NULL;
    uint32_t handle = 0;
    gh_enemy_ems_live live = {0};
    C(!gh_enemy_manager_get_00290868(init, (uint8_t)(7 + i), &body) && body &&
      !gh_enemy_ems_handle_for_actor(owner, body, &handle) && !gh_enemy_ems_live_at(owner, handle, &live) &&
      live.enemy202);
    actors[i] = live.enemy202;
  }
  const gh_game_mt initial = init->random;
  for (unsigned i = 0; i < 2; ++i) {
    gh_enemy_actor *a = actors[i], *b = actors[1 - i];
    gh_actor_motion *sender = &a->motion.motion, *receiver = &b->motion.motion;
    const gh_actor_motion old_a = *sender, old_b = *receiver;
    gh_hitarea_object *body = &b->hitareas.units[0];
    const size_t ns = a->entry.object.view.size, nr = b->entry.object.view.size;
    uint8_t *src = a->entry.object.view.bytes, *dst = b->entry.object.view.bytes;
    uint8_t *save = malloc(ns + nr + body->size);
    C(save);
    memcpy(save, src, ns);
    memcpy(save + ns, dst, nr);
    memcpy(save + ns + nr, body->bytes, body->size);
    gh_title_player_view *last = init->hitarea_native->last_hit_actors[body->index];
    put(src + 0x2f4, 0x7500);
    src[0x17c3] = 0;
    put(dst + 0x2f4, 0x37500);
    dst[0x17c3] = 0;
    const unsigned row = i ? 0x104 : 0x110c, land = i ? 0x1114 : 0x10c, recoil = i ? 0x1350 : 0x5f8;
    gh_actor_motion_call drop = {0}, arrive = {0};
    C(!gh_actor_motion_call_open_parameters_002a8578(&drop, sender, &sender->b,
                                                     word(sender->b.resource + row),
                                                     word(sender->b.resource + row + 4), 0, 3, 0, 1) &&
      !gh_actor_motion_call_step_002a8578(&drop));
    put(src + 0x2f4, 0x17500);
    put(src + 0x16d0, word(src + 0x16d0) | 0x1000u);
    C(!gh_actor_motion_call_open_parameters_002a8578(&arrive, receiver, &receiver->b,
                                                     word(receiver->b.resource + land),
                                                     word(receiver->b.resource + land + 4), 0, 3, 0, 1) &&
      !gh_actor_motion_call_step_002a8578(&arrive));
    put(dst + 0x54c, 0);
    put(dst + 0x16d0, 0x24200002u);
    put(dst + 0x16d4, 0x08000000u);
    put(dst + 0x770, 0);
    put(dst + 0x1740, 0);
    put(dst + 0x1734, 0);
    put(dst + 0x17cc, 0);
    dst[0x17bc] = 0;
    dst[0x17bd] = 1;
    const unsigned hp = (uint16_t)word(dst + 0x54a);
    C(hp > 1);
    put(body->bytes + 0x40, UINT32_MAX);
    put(body->bytes + 0x44, 0x002e0000);
    put(body->bytes + 0x4c, 1);
    put(body->bytes + 0x60, 3);
    init->hitarea_native->last_hit_actors[body->index] = &a->entry.object.view;
    for (unsigned bad = 0; bad < 3; bad++) {
      gh_enemy202_hit_call refused = {0};
      const uint32_t dep = word(src + 0x564);
      if (!bad)
        put(src + 0x564, dep ^ 1);
      else if (bad == 1)
        sender->original_call.candidate_offset++;
      else
        put(body->bytes + 0x4c, 2);
      C(gh_enemy202_hit_0020a178(&refused, b, &player.view, 1, &pc) && pc == 0x20a178 &&
        (uint16_t)word(dst + 0x54a) == hp && !memcmp(&initial, &init->random, sizeof(initial)));
      put(src + 0x564, dep);
      if (bad == 1)
        sender->original_call.candidate_offset--;
      put(body->bytes + 0x4c, 1);
    }
    gh_enemy202_hit_call hit = {0};
    C(!gh_enemy202_hit_0020a178(&hit, b, &player.view, 1, &pc) && word(dst + 0x17ac) == hp &&
      word(dst + 0x17b4) == 1 && word(dst + 0x2f4) == 0x1101);
    C(!gh_enemy202_hit_0020a178(&hit, b, &player.view, 1, &pc) && (uint16_t)word(dst + 0x54a) == hp - 1 &&
      gh_enemy_registered_body_collateral_take(b));
    C(gh_jump_body_row(&receiver->b) == recoil && gh_r206_body_binding(&receiver->b));
    for (unsigned j = 0; j < 2; j++) {
      const uint32_t offset = recoil + j * 8;
      gh_actor_motion_call take = {0};
      C(!gh_actor_motion_call_open_parameters_002a8578(
            &take, receiver, &receiver->b, word(receiver->b.resource + offset),
            word(receiver->b.resource + offset + 4), 0, 3, 0, 1) &&
        !gh_actor_motion_call_step_002a8578(&take));
      C(gh_r206_body_pair(receiver) == offset);
      receiver->original_call.candidate_offset++;
      C(!gh_r206_body_pair(receiver));
      receiver->original_call.candidate_offset--;
    }
    C(!memcmp(&initial, &init->random, sizeof(initial)));
    memcpy(src, save, ns);
    memcpy(dst, save + ns, nr);
    memcpy(body->bytes, save + ns + nr, body->size);
    *sender = old_a;
    *receiver = old_b;
    init->hitarea_native->last_hit_actors[body->index] = last;
    free(save);
  }
  C(!gh_game_title_player_release(&player));
  puts("PASS R607 two reciprocal Take contacts, four recoil pairs and wrong TXE, C1 and power refusals");
}
