#include "game_effect_r702.h"
static uint32_t r702_fx_clock(void *p)
{
  return (*(uint32_t *)p)++;
}
static gh_effect_status r702_fx_emit(void *p, const gh_effect_trans_packet *packet)
{
  unsigned *count = p;
  C(packet && packet->original_callee);
  (*count)++;
  return GH_EFFECT_OK;
}
/* Component verification of the real two room ESTs. It does not replace
 * the scenario's camera waits or claim whole-room gameplay coverage. */
static void verify_r702_room_fx(gh_enemy_actor *a, const gh_enemy_actor_bindings *b, const void *elf,
                                size_t elf_bytes)
{
  gh_enemy_entry *e = &a->entry;
  C(e->b.work->room == 0x702);
  const gh_game_mt original = e->b.init->random;
  const uint32_t tick = word((uint8_t *)e->b.work + 0x210);
  gh_game_title_player player = {0};
  int present = 0;
  C(!gh_game_player_construct_00312f00(&player, e->b.pools, e->b.work, &present) && present);
  put(player.view.bytes + 0x548, 0x00640064);
  memcpy(player.view.alias_f0, e->object.view.alias_f0, 12);
  memcpy(player.view.bytes + 0x630, e->object.view.alias_f0, 12);
  gh_game_pl_camera camera = {0};
  gh_game_camera *previous = e->b.init->active_camera;
  C(!gh_game_camera_construct_pl_00139bc8(&camera, &e->b.init->camera,
                                          GH_CAMERA_NATIVE_BINARY32_REFERENCE));
  e->b.init->active_camera = camera.identity;
  float eye[3], target[3];
  memcpy(target, e->object.view.alias_f0, 12);
  target[1] += 1;
  memcpy(eye, target, 12);
  eye[1] += 2;
  eye[2] += 5;
  memcpy(camera.fields + 0x200, eye, 12);
  memcpy(camera.fields + 0x210, target, 12);
  gh_display_state display = {0};
  uint32_t pc = 0;
  C(!gh_display_state_from_elf(&display, elf, elf_bytes) &&
    !gh_display_static_initialize_002a48a8(&display, 1, 0xffff));
  const gh_camera_projection_display projection = {&display.screen_width, &display.screen_height_bits,
                                                   &display.pixel_aspect_bits, &display.initialized,
                                                   GH_CAMERA_NATIVE_BINARY32_REFERENCE};
  C(!gh_game_camera_project_00138740(&camera, &projection, &pc));
  const gh_effect_release_bindings storage = {.effects = e->b.effects,
                                              .esp = e->b.effects->esp_storage,
                                              .emitters = e->b.effects->emitter_storage,
                                              .esp_bytes = e->b.effects->esp_storage_bytes,
                                              .emitter_bytes = e->b.effects->emitter_storage_bytes,
                                              .actor_match = gh_effect_create_actor_match,
                                              .context = e->b.effects};
  const gh_effect_create_bindings create = {
      .storage = storage, .work = e->b.work, .random = &e->b.init->random, .atan_coeff = b->atan_coeff};
  gh_effects_frame_globals globals = {0};
  C(!gh_effects_frame_globals_from_elf(&globals, elf, elf_bytes));
  gh_game_scene_aux profile = {0};
  uint32_t clock = 0;
  unsigned packets = 0;
  const gh_effects_frame_bindings fx = {.storage = storage,
                                        .work = e->b.work,
                                        .init = e->b.init,
                                        .current_player = &player.view,
                                        .globals = &globals,
                                        .profile = &profile,
                                        .clock = r702_fx_clock,
                                        .clock_context = &clock,
                                        .atan_coeff = b->atan_coeff,
                                        .actors = b->actors,
                                        .camera = &camera,
                                        .display = &display,
                                        .policy = GH_STATIC_BINARY32_REFERENCE};
  gh_stage_textures *textures = NULL;
  C(!gh_stage_textures_create(&textures));
  const gh_effects_trans_bindings draw = {.storage = storage,
                                          .work = e->b.work,
                                          .globals = &globals,
                                          .display = &display,
                                          .policy = GH_STATIC_BINARY32_REFERENCE,
                                          .cvt_policy = GH_FRAME_CHOP_REFERENCE,
                                          .emit = r702_fx_emit,
                                          .context = &packets,
                                          .camera = &camera,
                                          .init = e->b.init,
                                          .textures = textures,
                                          .scene_tables = b->actors};
  unsigned seen[2] = {0}, seen7 = 0, age = 0;
  for (unsigned pass = 0; pass < 4; pass++) {
    const unsigned index = pass < 2 ? 1 : pass == 2 ? 2 : 0xb;
    gh_effect_view est;
    C(!gh_effect_est_at_00306030(e->b.effects, pass == 3 ? 0 : 1, index, &est));
    if (pass < 3)
      C(word(est.bytes + 4) == (index == 1 ? 4u : 3u));
    for (unsigned k = 0; pass < 3 && k < (index == 1 ? 4u : 3u); k++) {
      gh_effect_view row = {est.bytes + 16 + k * 0x2f0, 0x2f0};
      C(gh_effect_r702_row_is_bound(e->b.effects, row, index, k) &&
        !gh_effect_r702_row_is_bound(e->b.effects, row, index, k + 1));
      uint8_t copied[0x2f0];
      memcpy(copied, row.bytes, sizeof(copied));
      C(!gh_effect_r702_row_is_bound(e->b.effects, (gh_effect_view){copied, sizeof(copied)}, index, k));
    }
    gh_effect_create_call call = {0};
    const gh_effect_create_request request = {.bank = 1, .index = index, .mode = -1, .selector = -1};
    if (pass == 3)
      C(!gh_effect_create_r702_wave_begin_00306838(&call, &e->initialize.model.model));
    else
      C(!gh_effect_create_begin(&call, &request));
    gh_effect_create_bindings issued = create;
    if (pass == 3)
      issued.model = &e->initialize.model.model;
    const gh_effect_status created = gh_game_effect_create_00306528(&call, &issued);
    if (created)
      fprintf(stderr, "R702 EST%u create e%d pc%X row%u\n", index, created, call.frontier, call.row);
    C(!created && call.complete && call.row == word(est.bytes + 4));
    if (pass == 3) {
      unsigned checked = 0;
      const gh_game_mt before = e->b.init->random;
      for (unsigned slot = 0; slot < 256; slot++) {
        gh_effect_emitter_view v;
        if (gh_effect_create_emitter_at(e->b.effects, slot, &v))
          continue;
        C(gh_effect_r702_wave_emitter_is_bound(e->b.effects, &v));
        checked++;
        gh_effect_emitter_view bad = v;
        bad.serial++;
        C(!gh_effect_r702_wave_emitter_is_bound(e->b.effects, &bad));
        bad = v;
        bad.selector = NULL;
        C(!gh_effect_r702_wave_emitter_is_bound(e->b.effects, &bad));
        uint8_t copy[0x2f0];
        memcpy(copy, v.record.bytes, sizeof(copy));
        bad = v;
        bad.record.bytes = copy;
        C(!gh_effect_r702_wave_emitter_is_bound(e->b.effects, &bad));
        const uint64_t generation = e->resource.source.generation;
        e->resource.source.generation++;
        C(!gh_effect_r702_wave_emitter_is_bound(e->b.effects, &v));
        e->resource.source.generation = generation;
        C(gh_effect_r702_wave_emitter_is_bound(e->b.effects, &v));
      }
      C(checked == 6 && !memcmp(&before, &e->b.init->random, sizeof(before)));
    }
    unsigned frame = 0;
    for (; frame < 240; frame++, age++) {
      put((uint8_t *)e->b.work + 0x210, tick + age);
      C(!gh_effect_create_bind_trail_pools(e->b.effects, e->b.pools));
      gh_game_effects_frame move = {0};
      const gh_effect_status updated = gh_game_effects_frame_update_0030f228(&move, &fx);
      if (updated)
        fprintf(stderr, "R702 EST%u pass%u frame%u Move e%d pc%X stage%u\n", index, pass, frame, updated,
                move.frontier, move.stage);
      C(!updated);
      for (unsigned i = 0; i < 1024; i++) {
        gh_effect_esp_view v;
        if (gh_effect_create_esp_at(e->b.effects, i, &v))
          continue;
        if (pass == 3) {
          C(gh_effect_r702_wave_esp_is_bound(e->b.effects, &v));
          gh_effect_esp_view bad = v;
          bad.serial++;
          C(!gh_effect_r702_wave_esp_is_bound(e->b.effects, &bad));
          bad = v;
          bad.selector = NULL;
          C(!gh_effect_r702_wave_esp_is_bound(e->b.effects, &bad));
          uint8_t copy[0x2f0];
          memcpy(copy, v.record.bytes, sizeof(copy));
          bad = v;
          bad.record.bytes = copy;
          C(!gh_effect_r702_wave_esp_is_bound(e->b.effects, &bad));
          const uint64_t generation = e->resource.source.generation;
          e->resource.source.generation++;
          C(!gh_effect_r702_wave_esp_is_bound(e->b.effects, &v));
          e->resource.source.generation = generation;
          C(gh_effect_r702_wave_esp_is_bound(e->b.effects, &v));
        }
        if ((word(v.payload + 0x23a) & 65535u) != 1)
          continue;
        for (unsigned k = 0; k < (index == 1 ? 4u : 3u); k++)
          if (v.record.bytes == est.bytes + 16 + k * 0x2f0)
            seen[index - 1] |= 1u << k;
        seen7 |= v.type == 7;
      }
      const gh_game_mt before = e->b.init->random;
      gh_game_effects_trans trans = {0};
      const gh_effect_status rendered = gh_game_effects_trans_002fb310(&trans, &draw);
      if (rendered)
        fprintf(stderr, "R702 EST%u frame%u Draw e%d pc%X stage%u\n", index, frame, rendered,
                trans.frontier, trans.call_stage);
      C(!rendered && trans.complete && !memcmp(&before, &e->b.init->random, sizeof(before)));
      if (pass == 1 && frame == 9) {
        unsigned cursor = 0;
        C(!gh_effect_r702_kill_00306168(&storage, &cursor, &pc) && !cursor);
      }
      if (pass >= 2 && frame == 80) {
        unsigned cursor = 0;
        C(!gh_game_effect_sweep_003062a8(&storage, &cursor, 0, pass == 3 ? 0 : 1, 0, &pc) && !cursor);
      }
      move = (gh_game_effects_frame){.b = fx, .stage = 4, .bound = 1};
      move.identity = &move;
      C(!gh_game_effects_frame_update_0030f228(&move, &fx));
      unsigned live = 0;
      for (unsigned i = 0; i < 8; i++)
        live |= word(storage.emitters + 0x26000 + 4 * i);
      for (unsigned i = 0; i < 32; i++)
        live |= word(storage.esp + 0x100000 + 4 * i);
      if (!live)
        break;
    }
    C(frame < 240);
  }
  C(seen[0] == 15 && seen[1] == 7 && seen7 && packets);
  gh_stage_textures_destroy(textures);
  e->b.init->active_camera = previous;
  C(!gh_game_title_player_release(&player));
  e->b.init->random = original;
  put((uint8_t *)e->b.work + 0x210, tick);
  puts(
      "PASS R702 CORE0:B six self rows/radial1.5/serial-selector-copiedrow-generation negatives/full Move+Draw+drain and original room1:1 four rows +1:2 three rows/native ring22+24/ESP00+07/full camera Draw/live Kill1:1/original bank1 exit sweep/drain/14 pointer+ordinal negatives/no Draw MT");
}
