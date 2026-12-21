#include "game_enemy_other_move.h"
#include "registered_em27_room363.h"
/* Real R206 SetEm owners and their actual OM66 factories. No borrowed
 * R203 actor or rewritten publication/registration is used. */
static void verify_r206_shield_idle(gh_enemy_ems_live live[24], const gh_enemy_actor_bindings *b)
{
  unsigned checked = 0, saw7 = 0;
  for (unsigned row = 5; row < 24; row++) {
    gh_enemy_actor *enemy = live[row].enemy202;
    C(enemy);
    if (!(enemy->entry.request.flags & 8u))
      continue;
    gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon_runtime(&enemy->timers);
    C(held && held->weapon);
    gh_enemy_weapon *weapon = held->weapon;
    uint8_t *p = weapon->object.view.bytes;
    gh_actor_model *parent = &enemy->entry.initialize.model.model;
    gh_object_view certified;
    C(b->entry.work->room == 0x206 && enemy->entry.request.object_kind == 0x20c &&
      gh_enemy_entry_model_requests_weapon(parent, 0x366) &&
      gh_registered_equipment_owner(&enemy->entry, held, 0x366) &&
      gh_registered_equipment_resource(weapon, &certified) && weapon->object.view.size == 0x790 &&
      word(p + 0x2f4) == 0x600 && word(p + 0x604) == 16);
    saw7 |= enemy->entry.request.entry_number == 7 && enemy->entry.request.dependency_kind == 0x21a;
    const gh_enemy_weapon_init original = *held;
    const gh_object_view resource = weapon->resource;
    const gh_enemy_request request = enemy->entry.request;
    const gh_game_mt mt = b->entry.init->random;
    uint8_t *raw = malloc(weapon->object.view.size);
    C(raw);
    memcpy(raw, p, weapon->object.view.size);
    const uint32_t parent_state = word(parent->root.bytes + 0x2f4), rate = word(parent->root.bytes + 0x5a8);
    put(parent->root.bytes + 0x2f4, 0x1300);
    put(parent->root.bytes + 0x5a8, 0x3f800000);
    /* Refuse corrupt factory/attachment witnesses before the PMF body. */
    for (unsigned bad = 0; bad < 6; bad++) {
      *held = original;
      memcpy(p, raw, weapon->object.view.size);
      weapon->resource = resource;
      enemy->entry.request = request;
      if (!bad)
        weapon->resource.source.generation++;
      if (bad == 1)
        held->model.external_owner = NULL;
      if (bad == 2)
        held->parent = &weapon->object.view;
      if (bad == 3)
        enemy->entry.request.flags ^= 8;
      if (bad == 4)
        p[0x2fe] ^= 1;
      if (bad == 5)
        held->parent_model = NULL;
      gh_enemy_other_move denied = {.stage = 4};
      const gh_actor_motion_status status = gh_enemy363_move_001c9860(&denied, held, NULL, NULL);
      if (bad == 5)
        C(status == GH_ACTOR_MOTION_ARGUMENT && !denied.original_returned);
      else
        C(status == GH_ACTOR_MOTION_UNSUPPORTED && denied.frontier == 0x1c9a50 &&
          !denied.original_returned);
      C(!memcmp(&mt, &b->entry.init->random, sizeof(mt)));
      if (bad != 4)
        C(!memcmp(raw, p, weapon->object.view.size));
    }
    *held = original;
    memcpy(p, raw, weapon->object.view.size);
    weapon->resource = resource;
    enemy->entry.request = request;
    for (unsigned frame = 0; frame < 40; frame++) {
      gh_enemy_other_move move = {0};
      const gh_actor_motion_status status = gh_enemy363_move_001c9860(&move, held, NULL, NULL);
      if (status)
        fprintf(stderr, "R206 shield row%u stamp%u frame%u e%u pc%X state%X\n", row,
                enemy->entry.request.entry_number, frame, status, move.frontier, word(p + 0x2f4));
      C(!status && move.original_returned && word(p + 0x2f4) == 0x10600 && held->shield_motion.bound &&
        held->shield_motion.complete && !held->shield_motion.sequence_valid &&
        held->shield_motion.b.model == &held->model && held->shield_motion.b.resource == resource.bytes &&
        held->shield_motion.motion.offset == word(resource.bytes + 0xc) &&
        held->shield_motion.sequence_offset == SIZE_MAX &&
        !memcmp(p + 0x100, parent->root.bytes + 0x100, 12) &&
        !memcmp(p + 0x490, weapon->object.view.alias_f0, 12) &&
        !memcmp(&mt, &b->entry.init->random, sizeof(mt)));
      C(gh_registered_equipment_owner(&enemy->entry, held, 0x366) &&
        gh_registered_equipment_resource(weapon, &certified));
    }
    *held = original;
    memcpy(p, raw, weapon->object.view.size);
    free(raw);
    put(parent->root.bytes + 0x2f4, parent_state);
    put(parent->root.bytes + 0x5a8, rate);
    checked++;
  }
  C(checked == 8 && saw7);
  puts(
      "PASS R206 real8 EMS shield factories/including21A stamp7/40 native1CB030+1CF3A8+149EB8 frames/emptySEQ/noMT/six source-link refusals/normal manager cleanup follows");
}
