#include "game_actor_motion_r203_shield_combo.h"
static gh_actor_motion_status r203_combo_sound(void *opaque, const gh_motion_sound_request *r, uint32_t *h,
                                               uint32_t *pc)
{
  unsigned *count = opaque;
  gh_sequence_sound_proof proof = {0};
  *h = *pc = 0;
  C(count && gh_actor_motion_sequence_sound_proof(r, &proof));
  ++*count;
  return GH_ACTOR_MOTION_OK;
}
static void verify_r203_shield_combo(gh_enemy_ems *owner, const gh_enemy_actor_bindings *b,
                                     const gh_bundle *room, gh_scene_nearcheck *nav,
                                     gh_scene_at_manager *areas,
                                     const gh_object_opacity_environment *opacity,
                                     gh_title_player_view *player, const void *elf, size_t elf_size,
                                     r203_tail_audio *audio, gh_sound_scene *scene,
                                     gh_enemy_se_banks *banks)
{
  (void)audio;
  gh_game_title_player *root = NULL;
  uint32_t handle = 0;
  gh_enemy_ems_live live = {0};
  C(!gh_enemy_manager_get_00290868(b->entry.init, 2, &root) && root &&
    !gh_enemy_ems_handle_for_actor(owner, root, &handle) && !gh_enemy_ems_live_at(owner, handle, &live) &&
    live.enemy202);
  gh_enemy_actor *e = live.enemy202;
  gh_actor_motion *m = &e->motion.motion;
  uint8_t *p = root->view.bytes;
  uint8_t *saved = malloc(root->view.size);
  C(saved);
  memcpy(saved, p, root->view.size);
  const gh_actor_motion old = *m;
  const gh_game_mt saved_mt = b->entry.init->random;
  const gh_bundle_entry old_seh = scene->seh;
  scene->seh = (gh_bundle_entry){0};
  gh_enemy_se_banks *old_banks = e->entry.b.banks;
  e->entry.b.banks = banks;
  const gh_enemy_weapon_init *left = gh_enemy_timers_held_weapon(&e->timers);
  C(left && left->weapon);
  const uint32_t shield_state = word(left->weapon->object.view.bytes + 0x2f4);
  float player_xyz[3];
  memcpy(player_xyz, player->alias_f0, 12);
  memcpy(player->alias_f0, (const float[3]){400, 0, 400}, 12);
  const gh_effect_release_bindings release = {b->entry.effects,
                                              b->entry.effects->esp_storage,
                                              b->entry.effects->emitter_storage,
                                              b->entry.effects->esp_storage_bytes,
                                              b->entry.effects->emitter_storage_bytes,
                                              gh_effect_create_actor_match,
                                              b->entry.effects};
  gh_cloth_templates templates = {0};
  gh_cloth_runtime_globals globals = {0};
  gh_player_shared_vector pivot = {0};
  C(!gh_cloth_templates_from_elf(&templates, elf, elf_size) &&
    !gh_cloth_templates_initialize_00100fb8(&templates, 1, 0xffff) &&
    !gh_cloth_runtime_from_elf(&globals, elf, elf_size) &&
    !gh_cloth_runtime_initialize_00107de0(&globals, 1, 0xffff) &&
    !gh_player_shared_vector_from_elf(&pivot, elf, elf_size));
  const gh_cloth_step_bindings cloth = {.templates = &templates,
                                        .globals = &globals,
                                        .random = &b->entry.init->random,
                                        .actors = b->actors,
                                        .matrix_policy = GH_STATIC_BINARY32_REFERENCE,
                                        .random_policy = GH_FRAME_CHOP_REFERENCE};
  const uint16_t old_heat = (uint16_t)word(b->entry.save.bytes + 0x1c);
  static const struct {
    unsigned heat, far, row, delta;
  } cases[] = {{0, 0, 0x11c4, 4},    {1000, 0, 0x11c4, 4}, {3000, 0, 0x117c, 4},
               {4000, 0, 0x117c, 8}, {0, 1, 0x117c, 4},    {4000, 1, 0x117c, 8}};
  for (unsigned test = 0; test < sizeof(cases) / sizeof(*cases); test++)
    for (unsigned mirror = 0; mirror < 2; mirror++) {
      const uint16_t heat = (uint16_t)cases[test].heat;
      memcpy(b->entry.save.bytes + 0x1c, &heat, 2);
      put(left->weapon->object.view.bytes + 0x2f4, shield_state);
      b->entry.init->random = saved_mt;
      unsigned sounds = 0;
      memcpy(p, saved, root->view.size);
      *m = old;
      p[0x17c3] = (uint8_t)mirror;
      put(p + 0x2f4, 0x5700);
      m->b.sound = r203_combo_sound;
      m->b.sound_context = &sounds;
      m->b.effect = r203_combat_local_release;
      m->b.context = (void *)&release;
      gh_actor_motion_call prior = {0};
      C(!gh_actor_motion_call_open_parameters_002a8578(&prior, m, &m->b, word(m->b.resource + 0x1550),
                                                       word(m->b.resource + 0x1554), 0, 0, 0, 1) &&
        !gh_actor_motion_call_step_002a8578(&prior));
      put(p + 0x2f4, 0x1600);
      put(p + 0x618, cases[test].far ? 0x447a0000u : 0x3f800000u);
      unsigned seen = 0, frames = 0;
      for (; frames < 180 && p[0x2f5] == 0x16; frames++) {
        gh_enemy202_move move = {.stage = 10,
                                 .pending_ai_pc = 0x21fd50,
                                 .player_aux_698_known = 1,
                                 .targets = {.pools = b->entry.pools,
                                             .actors = b->actors,
                                             .player = player,
                                             .elf = elf,
                                             .elf_bytes = elf_size,
                                             .init = b->entry.init}};
        C(!gh_enemy202_move_bind_navigation(&move, nav) &&
          !gh_enemy202_move_bind_scene_jump(&move, areas, room) &&
          !gh_enemy202_move_bind_opacity(&move, opacity) &&
          !gh_enemy204_move_bind_springs(&move, &cloth, &pivot));
        const gh_actor_motion_status status = gh_enemy202_move_00208be0(&move, e, player, elf, elf_size);
        if (status)
          fprintf(stderr, "R203 guard heat%u far%u mirror%u frame%u e%d pc%X sub%u state%X\n", heat,
                  cases[test].far, mirror, frames, status, move.frontier, move.substate67_stage,
                  word(p + 0x2f4));
        C(!status && move.original_returned);
        const unsigned row = cases[test].row;
        seen++;
        if (gh_r203_shield_combo_pair(m) != (int)row ||
            m->sequence_offset != word(m->b.resource + row + cases[test].delta))
          fprintf(stderr, "shield heat%u far%u expected %X got %X frame%u offset%X/%X\n", heat,
                  cases[test].far, row, gh_r203_shield_combo_pair(m), frames, (unsigned)m->motion.offset,
                  (unsigned)m->sequence_offset);
        C(gh_r203_shield_combo_pair(m) == (int)row && m->motion.offset == word(m->b.resource + row) &&
          m->sequence_offset == word(m->b.resource + row + cases[test].delta));
        if (!frames) {
          if (row == 0x117c) {
            C(word(left->weapon->object.view.bytes + 0x2f4) ==
                  (0x00040600u | (heat == 4000 ? 0x01000000u : 0u)) &&
              word(p + 0x1870) == 0x14 && word(p + 0x1874) == 10 && word(p + 0x1888) == 20);
          } else {
            C(word(left->weapon->object.view.bytes + 0x2f4) == shield_state && m->motion.frames == 107 &&
              word(p + 0x1870) == 9 && word(p + 0x1884) == 8 && word(p + 0x1874) == 10 &&
              word(p + 0x1888) == 10 && word(p + 0x1878) == 0x37 && word(p + 0x188c) == 0x37);
          }
          put(p + 0x2f4, 0x1600);
          C(gh_r203_shield_combo_parameters(&m->b, word(m->b.resource + row), word(m->b.resource + row + 4),
                                            0, 10, 2u * mirror));
          C(!gh_r203_shield_combo_parameters(&m->b, word(m->b.resource + row),
                                             word(m->b.resource + row + 4), 0, 3, 2u * mirror));
          if (row == 0x11c4) {
            C(gh_r203_shield_combo_parameters(&m->b, word(m->b.resource + row),
                                              word(m->b.resource + row + 8), 0, 10, 2u * mirror));
            C(!gh_r203_shield_combo_parameters(&m->b, word(m->b.resource + row),
                                               word(m->b.resource + 0x1180), 0, 10, 2u * mirror));
          }
          p[0x2f6] = 1;
          e->entry.resource.source.generation++;
          const gh_game_mt same = b->entry.init->random;
          const uint64_t raw = hash(p, root->view.size);
          gh_enemy202_move denied = {.stage = 10, .pending_ai_pc = 0x21fd50};
          C(gh_enemy202_move_00208be0(&denied, e, player, elf, elf_size) == GH_ACTOR_MOTION_UNSUPPORTED &&
            raw == hash(p, root->view.size) && !memcmp(&same, &b->entry.init->random, sizeof(same)));
          e->entry.resource.source.generation--;
        }
      }
      C(frames < 180 && p[0x2f5] != 0x16 && seen > 10 && sounds);
    }
  memcpy(p, saved, root->view.size);
  *m = old;
  free(saved);
  put(left->weapon->object.view.bytes + 0x2f4, shield_state);
  memcpy(player->alias_f0, player_xyz, 12);
  memcpy(b->entry.save.bytes + 0x1c, &old_heat, 2);
  scene->seh = old_seh;
  e->entry.b.banks = old_banks;
  b->entry.init->random = saved_mt;
  puts("PASS R203 shield16 live near11C4/11C8/11CC 107frames and far117C,heat/distance/mirrors,SEQ proof and source rejection");
}
