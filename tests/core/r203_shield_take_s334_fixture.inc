#include "game_hitarea_internal.h"
#include "game_player_frame.h"
/* Retained Take receiver component, using the observed s334 publication.
 * Native object/EMS identity is real; staging the contact ledger isolates
 * 109928/12C0F8 from collision geometry, which the replay already exercised. */
typedef struct {
  unsigned count;
} r203_shield_take_probe;
static gh_actor_motion_status r203_shield_take_sound(void *opaque, const gh_motion_sound_request *r,
                                                     uint32_t *h, uint32_t *pc)
{
  r203_shield_take_probe *p = opaque;
  C(!r->bank && r->program == 0xf5);
  p->count++;
  *h = 0;
  *pc = 0x2cba48;
  return GH_ACTOR_MOTION_UNSUPPORTED;
}
static void verify_r203_shield_take(gh_enemy_ems *owner, const gh_enemy_actor_bindings *b,
                                    gh_game_title_player *player, const void *elf, size_t elf_size)
{
  gh_game_title_player *root = NULL;
  uint32_t handle = 0, pc = 0;
  gh_enemy_ems_live live = {0};
  C(!gh_enemy_manager_get_00290868(b->entry.init, 2, &root) && root &&
    !gh_enemy_ems_handle_for_actor(owner, root, &handle) && !gh_enemy_ems_live_at(owner, handle, &live) &&
    live.enemy202);
  gh_game_init_state *init = b->entry.init;
  uint8_t *p = player->view.bytes, *source = root->view.bytes;
  uint8_t *saved = malloc(player->view.size), *save = malloc(b->entry.save.size);
  C(saved && save);
  memcpy(saved, p, player->view.size);
  memcpy(save, b->entry.save.bytes, b->entry.save.size);
  const uint32_t state = word(source + 0x2f4);
  uint8_t heat[sizeof(init->heat)];
  memcpy(heat, init->heat, sizeof(heat));
  const int old_continue = init->continue_count;
  init->continue_count = 0;
  const gh_game_mt mt = init->random;
  gh_hitarea_object take = {0};
  int present = 0;
  C(!gh_hitarea_object_create_001fe218(init, &player->view, 0, &take, &present, &pc) && present &&
    init->hitarea_native);
  for (unsigned heavy = 0; heavy < 2; heavy++) {
    memcpy(p, saved, player->view.size);
    put(p + 0x548, 0x00640064);
    put(p + 0x54c, 0);
    put(p + 0x1620, 1);
    put(p + 0x2f4, 0x10000);
    memset(init->heat, 0, sizeof(init->heat));
    memcpy(init->heat, &(float){100}, 4);
    memcpy(b->entry.save.bytes, save, b->entry.save.size);
    memcpy(b->entry.save.bytes + 0x1c, &(uint16_t){0}, 2);
    b->entry.save.bytes[0x1e] = 0;
    b->entry.save.bytes[0x1f] = 1;
    put(source + 0x2f4, 0); /* The committed hit outlives its attacker's AI. */
    put(take.bytes + 0x40, 0);
    put(take.bytes + 0x44, ((heavy ? 0x3eu : 0x3du) << 16) | 0xf5u);
    put(take.bytes + 0x4c, 24);
    put(take.bytes + 0x60, 3);
    init->hitarea_native->last_hit_actors[take.index] = &root->view;
    r203_shield_take_probe probe = {0};
    const gh_player_frame_bindings pb = {.player = player,
                                         .work = b->entry.work,
                                         .init = init,
                                         .save = b->entry.save,
                                         .elf = elf,
                                         .elf_bytes = elf_size,
                                         .take_binding_known = 1,
                                         .take_object = &take,
                                         .enemies = owner,
                                         .model = live.model,
                                         .damage_sound = r203_shield_take_sound,
                                         .damage_sound_context = &probe};
    gh_game_player_frame denied = {.bound = 1, .stage = 10, .damage_stage = 3, .b = pb};
    put(take.bytes + 0x44, ((heavy ? 0x3eu : 0x3du) << 16) | 0x111u);
    C(gh_game_player_frame_00108ab0(&denied, &pb) == GH_PLAYER_FRAME_UNSUPPORTED &&
      denied.frontier == 0x12c0f8 && (word(p + 0x548) >> 16) == 100 && !probe.count &&
      !memcmp(&mt, &init->random, sizeof(mt)));
    put(take.bytes + 0x44, ((heavy ? 0x3eu : 0x3du) << 16) | 0xf5u);
    gh_game_player_frame frame = {.bound = 1, .stage = 10, .damage_stage = 3, .b = pb};
    const gh_player_frame_status status = gh_game_player_frame_00108ab0(&frame, &pb);
    fprintf(stderr, "SHIELD_TAKE heavy%u status%d pc%X hp%u residual%u sounds%u damageStage%u pending%d\n",
            heavy, status, frame.frontier, word(p + 0x548) >> 16, word(p + 0x160c), probe.count,
            frame.damage_stage, frame.pending_damage);
    C(status == GH_PLAYER_FRAME_UNSUPPORTED && frame.frontier == 0x2cba48 &&
      (word(p + 0x548) >> 16) == (heavy ? 92u : 89u) && word(p + 0x160c) == (heavy ? 6u : 0u) &&
      probe.count == 1);
    const uint32_t scored = word(init->heat + 4), score = word(b->entry.save.bytes + 0x1c);
    for (unsigned retry = 0; retry < 2; retry++)
      C(gh_game_player_frame_00108ab0(&frame, &pb) == GH_PLAYER_FRAME_UNSUPPORTED &&
        frame.frontier == 0x2cba48 && (word(p + 0x548) >> 16) == (heavy ? 92u : 89u) &&
        word(p + 0x160c) == (heavy ? 6u : 0u) && word(init->heat + 4) == scored &&
        word(b->entry.save.bytes + 0x1c) == score && !memcmp(&mt, &init->random, sizeof(mt)));
  }
  C(!gh_hitarea_object_release_empty_001fe278(&take, &pc));
  memcpy(p, saved, player->view.size);
  memcpy(b->entry.save.bytes, save, b->entry.save.size);
  memcpy(init->heat, heat, sizeof(heat));
  put(source + 0x2f4, state);
  init->random = mt;
  init->continue_count = old_continue;
  free(saved);
  free(save);
  puts(
      "PASS R203 retained shield Take3D24/3E24 CORE F5,originalHP/residual split,wrongcue refusal,sound retry no repeat HP/score/MT");
}
