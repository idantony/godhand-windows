/* Actual R407 ENV and PL00 packet owner. ENV node flags/alpha/FF are
 * explicit numeric component cases, not a claim of R407 EMS registration. */
#include "../../src/platform/actor_world_queue.h"
#include "game_actor_model_program2.h"
static void check_r407_environment_material(gh_disc *disc)
{
  size_t room_size, player_size;
  uint8_t *room = load(disc, "st4/r407.dat", &room_size), *player = load(disc, "pl/pl00.dat", &player_size);
  gh_bundle rb, pb;
  gh_bundle_entry md, texture, env;
  C(!gh_bundle_open(room, room_size, &rb) && !gh_bundle_open(player, player_size, &pb) &&
    !gh_bundle_find(&pb, "MD", 0, &md) && !gh_bundle_find(&pb, "TM3", 0, &texture) &&
    !gh_bundle_find(&rb, "ENV", 0, &env) && env.size == 0x1440);
  gh_boot_work work = {.room = 0x407};
  gh_game_scene_tables scene = {0};
  C(!gh_scene_environment_002a71b0(&scene, &work, &rb) && scene.environment.bytes == env.bytes &&
    scene.environment.size == env.size &&
    w((uint8_t *)&work + 0x608) == GH_SCENE_ENVIRONMENT_NATIVE_HANDLE);
  gh_heap *heap = NULL;
  gh_room_pools pools = {0};
  C(!gh_heap_create(32 * 1024 * 1024, &heap) && !gh_game_room_pools_initialize_002a5d80(&pools, &rb, heap));
  _Alignas(16) uint8_t bytes[GH_TITLE_PLAYER_BYTES] = {0};
  gh_title_player_view view;
  C(!gh_title_player_construct_00107e40(bytes, sizeof(bytes), &view));
  gh_actor_model model = {0};
  uint32_t fog = 0, pc = 0;
  int original = 0;
  C(!gh_actor_model_bind_packet_inputs(&model, heap, &fog) &&
    !gh_actor_model_initialize_00149738(&model, &view, &work, &pools, &md, &texture, 0, 0,
                                        GH_STATIC_BINARY32_REFERENCE, &original) &&
    original);
  gh_stage_textures *textures = NULL;
  C(!gh_stage_textures_create(&textures));
  const uint8_t *raw;
  size_t mesh;
  const gh_actor_node_packets *packet;
  C(!gh_actor_model_node_at(&model, 0, &raw, &mesh) && !gh_actor_model_packet_at(&model, 0, &packet) &&
    packet->stream_count);
  uint8_t *node = (uint8_t *)raw;
  const uint32_t old_flags = w(node + 0x380);
  put(node + 0x380, old_flags | 0x60000000u);
  putf(bytes + 0x24c, 1);
  bytes[0x2b6] = bytes[0x2b7] = bytes[0x2bc] = 255;
  /* ENV overrides ordinary TXE remapping; raw nonFF slots all use ENV. */
  put(bytes + 0x254, w(bytes + 0x254) | 0x10000000u);
  memset(bytes + 0x2d4, 255, 256);
  bytes[0x2d4] = 1;
  gh_actor_materials result = {0};
  /* 14B9A0 cannot create the first pass's TIM2 cache entry. */
  const gh_stage_material *missing = NULL;
  C(gh_actor_materials_existing_0014b9a0(&model, 0, textures, &scene.environment, &result, &pc) ==
        GH_ACTOR_MODEL_UNSUPPORTED &&
    !result.ready);
  C(gh_stage_tim2_sprite_cached(textures, env.bytes, env.size, 1, &missing) == GH_STAGE_UNAVAILABLE &&
    !missing);
  C(gh_actor_materials_0014b4d0(&model, 0, textures, &result, &pc) == GH_ACTOR_MODEL_UNSUPPORTED &&
    pc == 0x148bd8 && !result.ready);
  C(!gh_actor_materials_environment_00148bd8(&model, 0, textures, &scene.environment, &result, &pc) &&
    result.ready && result.environment.bytes == env.bytes && result.environment.size == env.size &&
    result.count == packet->stream_count);
  gh_actor_materials opacity = {0};
  C(!gh_actor_materials_existing_0014b9a0(&model, 0, textures, &scene.environment, &opacity, &pc) &&
    opacity.ready && !opacity.environment.bytes && !opacity.environment.size &&
    opacity.streams[0].material == result.streams[0].material &&
    opacity.streams[0].tex0 == result.streams[0].tex0);
  /* The cached source alone cannot authorize a stale parity packet. */
  uint8_t *reg = (uint8_t *)packet->allocation.pointer + packet->streams[0].frame_offset[0] + 0x20;
  reg[0] ^= 1;
  opacity = (gh_actor_materials){0};
  C(gh_actor_materials_existing_0014b9a0(&model, 0, textures, &scene.environment, &opacity, &pc) ==
        GH_ACTOR_MODEL_UNSUPPORTED &&
    pc == 0x14b9a0 && !opacity.ready && reg[0] == ((uint8_t)result.streams[0].tex0 ^ 1u));
  reg[0] ^= 1;
  /* Exercise a complete R407 ENV draw packet on the PL00 numeric fixture. */
  gh_actor_world_queue *queue = NULL;
  C(!gh_actor_world_queue_create(&queue));
  gh_actor_draw_command env_command = {.kind = GH_ACTOR_DRAW_GEOMETRY,
                                       .model = &model,
                                       .packet = packet,
                                       .packet_group = 1,
                                       .bank = 1,
                                       .depth = 10,
                                       .selected_program = 32,
                                       .materials = result,
                                       .environment_origin = {3, -4, 2}};
  /* The packet constructor reserves these spans; 14C7E8 produces them.
   * Use the real palette producer, and explicit complete numeric lighting.
   * program2_inputs is a reader, not an implicit draw preparation pass. */
  gh_game_pl_camera environment_camera = {.constructed = 1};
  for (unsigned k = 0; k < 4; k++) {
    putf(environment_camera.fields + k * 20, 1);
    putf(environment_camera.fields + 0xc0 + k * 20, 1);
  }
  C(!gh_actor_palette_0014c7e8(&model, &environment_camera, GH_STATIC_BINARY32_REFERENCE, &pc));
  memset(node + 0x170, 0, 64);
  memset(node + 0x1b0, 0, 64);
  for (unsigned k = 0; k < 4; k++) {
    putf(node + 0x170 + k * 20, 1);
    putf(node + 0x1b0 + k * 20, 1);
  }
  putf(node + 0x18c, 100);
  putf(node + 0x220, 0);
  putf(node + 0x224, 0);
  C(!gh_actor_model_program2_inputs(&model, 0, &env_command.inputs, &pc));
  float initial[3];
  memcpy(initial, node + 0x1f0, 12);
  memcpy(node + 0x1f0, env_command.environment_origin, 12);
  for (unsigned k = 0; k < 4; k++) {
    env_command.inputs.screen[k * 5] = 1;
    env_command.inputs.clip[k * 5] = 1;
  }
  env_command.inputs.fog = 100;
  size_t group = SIZE_MAX;
  gh_static_transform_frontier deep = {0};
  /* Deterministically expose the old missing-palette precondition. A NaN
   * in every matrix must reject atomically, rather than depend on heap bytes. */
  uint8_t palette_saved[42 * 64];
  C(env_command.inputs.palette_bytes <= sizeof(palette_saved));
  memcpy(palette_saved, env_command.inputs.palette, env_command.inputs.palette_bytes);
  uint8_t *numeric_palette = (uint8_t *)env_command.inputs.palette;
  for (size_t i = 0; i < env_command.inputs.palette_bytes; i += 4) {
    float value;
    memcpy(&value, numeric_palette + i, 4);
    C(isfinite(value));
    put(numeric_palette + i, UINT32_C(0x7fc00000));
  }
  C(gh_actor_world_queue_append(queue, &env_command, &group, &deep) == GH_ACTOR_WORLD_UNSUPPORTED &&
    deep.ee_entry == 0x154e98 && deep.vu_byte_pc == 0x148 && !gh_actor_world_queue_count(queue));
  memcpy(numeric_palette, palette_saved, env_command.inputs.palette_bytes);
  gh_actor_world_status queued = gh_actor_world_queue_append(queue, &env_command, &group, &deep);
  if (queued || group != 0)
    fprintf(stderr, "R407 ENV queue status=%u group=%zu ee=%08x vu=%08x parts=%zu palette_bytes=%zu\n",
            (unsigned)queued, group, deep.ee_entry, deep.vu_byte_pc, env_command.inputs.part_count,
            env_command.inputs.palette_bytes);
  C(!queued && group == 0);
  gh_actor_world_packet rendered;
  C(!gh_actor_world_queue_packet_at(queue, 0, 0, &rendered) && rendered.vertex_count &&
    rendered.material == result.streams[0].material && rendered.tex0 == result.streams[0].tex0);
  for (size_t i = 0; i < rendered.vertex_count; i++) {
    const float *stq = rendered.vertices[i].stq;
    C(stq[0] >= -1e-6f && stq[0] <= 1.000001f && stq[1] >= -1.000001f && stq[1] <= 1e-6f && stq[2] == 1);
  }
  env_command.environment_origin[0] += 1;
  C(gh_actor_world_queue_append(queue, &env_command, &group, &deep) == GH_ACTOR_WORLD_UNSUPPORTED &&
    deep.ee_entry == 0x155ae8 && gh_actor_world_queue_count(queue) == 1);
  env_command.environment_origin[0] -= 1;
  env_command.materials.environment.bytes++;
  C(gh_actor_world_queue_append(queue, &env_command, &group, &deep) == GH_ACTOR_WORLD_UNSUPPORTED &&
    deep.ee_entry == 0x148bd8 && gh_actor_world_queue_count(queue) == 1);
  memcpy(node + 0x1f0, initial, 12);
  gh_actor_world_queue_destroy(queue);
  const gh_stage_material *selected = NULL;
  for (size_t i = 0; i < result.count; i++) {
    const gh_actor_stream_material *s = result.streams + i;
    C(s->written && s->material && s->source_member == packet->streams[i].input.material &&
      s->selected_member == s->source_member && s->material->source == env.bytes &&
      s->material->source_bytes == env.size && s->material->width == 64 && s->material->height == 64 &&
      s->material->rgba_bytes == 64 * 64 * 4 &&
      s->tex0 == ((s->material->source_tex0 & ~(UINT64_C(3) << 35)) | (UINT64_C(3) << 35)));
    if (selected)
      C(selected == s->material);
    selected = s->material;
    uint64_t stored;
    memcpy(&stored, (const uint8_t *)packet->allocation.pointer + packet->streams[i].frame_offset[0] + 0x20,
           8);
    C(stored == s->tex0);
  }
  C(selected && ((selected->source_tex0 >> 20) & 63) == 19 && ((selected->source_tex0 >> 34) & 1) == 1 &&
    ((selected->source_tex0 >> 61) & 7) == 1);
  /* Independent physical CSM1 palette oracle, including raw GS alpha128. */
  for (unsigned i = 0; i < 4096; i++) {
    unsigned index = env.bytes[0x40 + i];
    index = (index & ~24u) | ((index & 8u) << 1) | ((index & 16u) >> 1);
    C(!memcmp(selected->rgba_gs + i * 4, env.bytes + 0x1040 + index * 4, 4));
  }
  gh_actor_materials again = {0};
  C(!gh_actor_materials_environment_00148bd8(&model, 0, textures, &scene.environment, &again, &pc) &&
    again.streams[0].material == selected);
  put(bytes + 0x2c4, 2);
  again = (gh_actor_materials){0};
  C(!gh_actor_materials_environment_00148bd8(&model, 0, textures, &scene.environment, &again, &pc) &&
    again.streams[0].material->source == env.bytes && again.streams[0].material->cache_pool == 2 &&
    again.streams[0].material->record_mode == 2 && again.streams[0].material != selected);
  put(bytes + 0x2c4, 1);
  bytes[0x2b6] = 128;
  again = (gh_actor_materials){0};
  C(!gh_actor_materials_environment_00148bd8(&model, 0, textures, &scene.environment, &again, &pc) &&
    ((again.streams[0].tex0 >> 35) & 3) == 0);
  bytes[0x2b6] = 255;
  /* Both packet parities bind their own registers to the same source image. */
  put((uint8_t *)&work + 0x210, 1);
  again = (gh_actor_materials){0};
  C(!gh_actor_materials_environment_00148bd8(&model, 0, textures, &scene.environment, &again, &pc) &&
    again.parity == 1);
  for (size_t i = 0; i < again.count; i++) {
    uint64_t stored;
    memcpy(&stored, (const uint8_t *)packet->allocation.pointer + packet->streams[i].frame_offset[1] + 0x20,
           8);
    C(stored == again.streams[i].tex0);
  }
  put((uint8_t *)&work + 0x210, 0);
  const gh_scene_table_view good = scene.environment;
  for (unsigned bad = 0; bad < 4; bad++) {
    scene.environment = good;
    if (bad == 0)
      scene.environment.bytes++;
    if (bad == 1)
      scene.environment.size--;
    if (bad == 2)
      node[0x387] = 1;
    if (bad == 3)
      node[0x387] = 255;
    again = (gh_actor_materials){0};
    C(gh_actor_materials_environment_00148bd8(&model, 0, textures, &scene.environment, &again, &pc) ==
          GH_ACTOR_MODEL_UNSUPPORTED &&
      pc == 0x148bd8 && !again.ready);
    node[0x387] = 0;
  }
  scene.environment = good;
  /* Original FF branch preserves the packet, including refusal to overwrite
  * an unsupported nonzero constructor channel. All native edits are restored. */
  gh_actor_node_packets *mutable_packet = (gh_actor_node_packets *)packet;
  const gh_actor_packet_stream original_stream = mutable_packet->streams[0];
  uint8_t *register0 = (uint8_t *)packet->allocation.pointer + packet->streams[0].frame_offset[0] + 0x20;
  uint64_t original_tex0;
  memcpy(&original_tex0, register0, 8);
  mutable_packet->streams[0].input.material = 255;
  mutable_packet->streams[0].material_slot = 255;
  uint64_t zero = 0;
  memcpy(register0, &zero, 8);
  again = (gh_actor_materials){0};
  C(!gh_actor_materials_environment_00148bd8(&model, 0, textures, &scene.environment, &again, &pc) &&
    !again.streams[0].written && again.streams[0].samples_display_base0);
  uint64_t preserved;
  memcpy(&preserved, register0, 8);
  C(!preserved);
  memcpy(register0, &original_tex0, 8);
  again = (gh_actor_materials){0};
  C(gh_actor_materials_environment_00148bd8(&model, 0, textures, &scene.environment, &again, &pc) ==
        GH_ACTOR_MODEL_UNSUPPORTED &&
    pc == 0x154da0 && !again.ready);
  mutable_packet->streams[0] = original_stream;
  /* A cache hit never substitutes the ENV for an unrelated image identity. */
  uint8_t *copy = malloc(good.size);
  C(copy);
  memcpy(copy, good.bytes, good.size);
  scene.environment = (gh_scene_table_view){copy, good.size};
  again = (gh_actor_materials){0};
  C(!gh_actor_materials_environment_00148bd8(&model, 0, textures, &scene.environment, &again, &pc) &&
    again.streams[0].material != selected && again.streams[0].material->source == copy);
  scene.environment = good;
  /* Retry identity is captured before an intentionally missing draw dependency. */
  gh_game_pl_camera camera = {.constructed = 1};
  for (unsigned i = 0; i < 4; i++)
    putf(camera.fields + i * 20, 1);
  gh_actor_draw_bindings bindings = {.camera = &camera,
                                     .policy = GH_STATIC_BINARY32_REFERENCE,
                                     .textures = textures,
                                     .environment = &scene.environment};
  gh_actor_draw_call call = {0};
  C(gh_actor_model_draw_0014ac90(&call, &model, 10, 0, &bindings, &pc) != GH_ACTOR_MODEL_OK && call.active);
  scene.environment.bytes = copy;
  C(gh_actor_model_draw_0014ac90(&call, &model, 10, 0, &bindings, &pc) == GH_ACTOR_MODEL_BUSY);
  scene.environment = good;
  put(node + 0x380, old_flags);
  gh_stage_textures_destroy(textures);
  C(!gh_actor_model_release(&model) && !gh_game_room_pools_release(&pools) && !gh_heap_destroy(heap));
  free(copy);
  free(player);
  free(room);
  puts(
      "PASS actual R407 ENV64 TIM2 source/CSM1 pixels/parity/TFX, nonFF binding/FF preservation, invalid span/palette/retry identity; numeric PL00 node component, no program32 or GPU claim");
}
