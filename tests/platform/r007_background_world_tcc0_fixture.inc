/* Real ISO material and the exact original 15BCF0 quad. The independent
 * alpha/depth check explicitly ignores texture alpha for original TCC0. */
#include "../../src/core/game_r007_background.h"
static constexpr unsigned R007_WORLD_W = 512, R007_WORLD_H = 448;
static constexpr size_t R007_WORLD_N = (size_t)R007_WORLD_W * R007_WORLD_H;
static std::vector<unsigned char> r007_world_load(gh_disc *disc, const char *path)
{
  size_t index = 0;
  gh_disc_entry entry = {};
  C(!gh_disc_find(disc, path, &index) && !gh_disc_entry_at(disc, index, &entry));
  std::vector<unsigned char> bytes((size_t)entry.size);
  C(!gh_disc_read(disc, index, 0, bytes.data(), bytes.size()));
  return bytes;
}
static void r007_world_clear(gh_model_renderer *renderer, uint32_t rgb, uint32_t z)
{
  std::vector<uint8_t> rgba(R007_WORLD_N * 4);
  std::vector<uint32_t> depth(R007_WORLD_N);
  C(!gh_model_renderer_readback(renderer, rgba.data(), rgba.size(), depth.data(), depth.size()));
  for (size_t i = 0; i < R007_WORLD_N; i++) {
    for (unsigned c = 0; c < 3; c++)
      C(rgba[i * 4 + c] == ((rgb >> (8 * c)) & 255));
    C(!rgba[i * 4 + 3] && depth[i] == z);
  }
}
static void r007_background_world_gpu(const char *iso)
{
  static const char *const paths[] = {"id/idblackjack.idd", "id/local/us/idblackjack_us.idd",
                                      "id/idpoker.idd", "id/local/us/idpoker_us.idd"};
  for (unsigned language = 0; language < 4; language++) {
    gh_disc *disc = nullptr;
    C(!gh_disc_open(iso, &disc));
    auto idd = r007_world_load(disc, paths[language]);
    gh_disc_close(disc);
    gh_bundle bundle;
    gh_bundle_entry table;
    C(!gh_bundle_open(idd.data(), idd.size(), &bundle) && !gh_bundle_find(&bundle, "TBL", 1, &table));
    uint32_t count = 0, offset = 0;
    C(table.size >= 8);
    std::memcpy(&count, table.bytes, 4);
    std::memcpy(&offset, table.bytes + 4, 4);
    C(count == (language < 2 ? 3u : 4u) && offset >= 4 + count * 4 && offset < table.size);
    size_t end = table.size;
    for (unsigned i = 1; i <= count; i++) {
      uint32_t next = 0;
      std::memcpy(&next, table.bytes + 4 * i, 4);
      if (next > offset && next < end)
        end = next;
    }
    gh_stage_textures *owner = nullptr;
    const gh_stage_material *material = nullptr;
    C(!gh_stage_textures_create(&owner));
    C(!gh_stage_r007_background_resolve(owner, table.bytes + offset, end - offset, &material) &&
      gh_r007_background_material(material));
    gh_model_renderer *renderer = nullptr;
    C(!gh_model_renderer_create(R007_WORLD_W, R007_WORLD_H, &renderer));
    uint32_t texture = 0, again = 0;
    C(gh_model_renderer_upload(renderer, material, &texture) == GH_MODEL_GPU_UNSUPPORTED);
    C(!gh_model_renderer_upload_r007_background(renderer, material, &texture) && texture);
    C(!gh_model_renderer_upload_r007_background(renderer, material, &again) && texture == again);
    auto wrong = *material;
    wrong.draw_tcc = 1;
    C(gh_model_renderer_upload_r007_background(renderer, &wrong, &again) == GH_MODEL_GPU_UNSUPPORTED);
    C(gh_model_renderer_upload(renderer, &wrong, &again) == GH_MODEL_GPU_UNSUPPORTED);
    wrong = *material;
    wrong.source_tex0 ^= UINT64_C(1) << 34;
    C(gh_model_renderer_upload_r007_background(renderer, &wrong, &again) == GH_MODEL_GPU_UNSUPPORTED);
    wrong = *material;
    wrong.cache_pool = 2;
    C(gh_model_renderer_upload_r007_background(renderer, &wrong, &again) == GH_MODEL_GPU_UNSUPPORTED);
    gh_model_draw_state state = {};
    state.test = 0x3001d;
    state.alpha = UINT64_C(0x8000000044);
    state.tex1 = 0x60;
    state.primitive = 0x54;
    state.xy_offset_x16 = 1792 * 16;
    state.xy_offset_y16 = 1824 * 16;
    state.zbuf_psm = 58;
    state.z_write = state.colclamp = state.native_float_reference = 1;
    gh_static_gs_vertex vertices[4] = {};
    for (unsigned i = 0; i < 4; i++) {
      vertices[i].stq[0] = (i & 1) ? 1.f : 0.f;
      vertices[i].stq[1] = (i & 2) ? .875f : 0.f;
      vertices[i].stq[2] = 1;
      vertices[i].xyz_fixed4[0] = (int32_t)state.xy_offset_x16 + ((i & 1) ? 513 : -1) * 16;
      vertices[i].xyz_fixed4[1] = (int32_t)state.xy_offset_y16 + ((i & 2) ? 448 : -1) * 16;
      for (unsigned c = 0; c < 4; c++)
        vertices[i].rgba[c] = 128;
    }
    C(!gh_model_renderer_begin(renderer, 0x123456, 77));
    static const uint32_t indices[] = {0, 1, 2, 2, 1, 3};
    C(gh_model_renderer_draw(renderer, &state, texture, vertices, 4, indices, 6) ==
      GH_MODEL_GPU_UNSUPPORTED);
    auto invalid = state;
    invalid.tex1 = 0;
    C(gh_model_renderer_draw_r007_background(renderer, &invalid, texture, vertices) ==
      GH_MODEL_GPU_UNSUPPORTED);
    r007_world_clear(renderer, 0x123456, 77);
    C(!gh_model_renderer_draw_r007_background(renderer, &state, texture, vertices));
    // This regression targets the newly supported TCC0 alpha/depth contract.
    // Existing renderer fixtures independently verify RGB sampling/rounding.
    std::vector<uint8_t> rgba(R007_WORLD_N * 4);
    std::vector<uint32_t> depth(R007_WORLD_N);
    C(!gh_model_renderer_readback(renderer, rgba.data(), rgba.size(), depth.data(), depth.size()));
    unsigned textured = 0;
    for (size_t i = 0; i < R007_WORLD_N; i++) {
      C(rgba[i * 4 + 3] == 128 && depth[i] == 0);
      if (rgba[i * 4] != 0x56 || rgba[i * 4 + 1] != 0x34 || rgba[i * 4 + 2] != 0x12)
        ++textured;
    }
    C(textured);
    gh_model_renderer_destroy(renderer);
    gh_stage_textures_destroy(owner);
  }
}
