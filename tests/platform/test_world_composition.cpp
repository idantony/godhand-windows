#include "../../src/platform/static_world_queue.h"
#include "../../src/platform/model_renderer.h"
#include "../../src/platform/mc_renderer.h"
#include "../../src/platform/disc.h"
#include "../../src/core/ui_order.h"
#include <vector>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#define C(x)do{if(!(x)){std::fprintf(stderr,"FAIL%d %s\n",__LINE__,#x);std::exit(1);}}while(0)
static int floor128(int n){return n>=0?n/128:-((-n+127)/128);}
#include "r007_background_world_tcc0_fixture.inc"
int main(int argc, char **argv)
{
  C(argc == 2);
  r007_background_world_gpu(argv[1]);
  gh_disc *d = nullptr;
  size_t file;
  gh_disc_entry entry;
  C(!gh_disc_open(argv[1], &d) && !gh_disc_find(d, "st1/r100.dat", &file) &&
    !gh_disc_entry_at(d, file, &entry));
  std::vector<unsigned char> raw((size_t)entry.size), elf((size_t)gh_disc_boot_elf_size(d));
  C(!gh_disc_read(d, file, 0, raw.data(), raw.size()) &&
    !gh_disc_read_boot_elf(d, 0, elf.data(), elf.size()));
  gh_disc_close(d);
  gh_bundle room{}, scp{};
  gh_bundle_entry e{}, scr{}, tm3{};
  C(!gh_bundle_open(raw.data(), raw.size(), &room) && !gh_bundle_find(&room, "SCP", 0, &e) &&
    !gh_bundle_open(e.bytes, e.size, &scp) && !gh_bundle_find(&scp, "SCR", 0, &scr) &&
    !gh_bundle_find(&scp, "TM3", 0, &tm3));
  gh_scene_mesh_object object{};
  object.handle = 17;
  object.constructor_complete = 1;
  object.fog_rgb = 0x204060;
  auto &desc = object.descriptor;
  C(!gh_model_open_scr(scr.bytes, scr.size, &desc.script) &&
    !gh_model_mesh_at(&desc.script, 0, &desc.mesh));
  desc.node_flags = 0x1001000;
  desc.submesh_count = desc.script.bytes[desc.mesh.data_offset + 10];
  C(desc.submesh_count == 1);
  gh_scene_mesh_stream stream{};
  C(!gh_scene_mesh_stream_at(&desc, 0, &stream) && stream.material == 37);
  gh_stage_textures *textures = nullptr;
  const gh_stage_material *material = nullptr;
  C(!gh_stage_textures_create(&textures) &&
    !gh_stage_tm3_resolve(textures, tm3.bytes, tm3.size, 37, 1, &material));
  gh_static_world_queue *q = nullptr;
  C(!gh_static_world_queue_create(&q));
  gh_object_static_command cmd{};
  cmd.object = &object;
  cmd.handle = 17;
  cmd.bank = 1;
  cmd.depth = 13;
  cmd.selected_program = 10;
  cmd.material_count = 1;
  cmd.materials[0] = material;
  cmd.test = 0x50003;
  cmd.alpha = 0x8000000044;
  cmd.tex1 = 0;
  /* Explicit numeric pose, NOT original R100 camera/TEST state. Test ALWAYS
  * exposes actual member37 (alpha max47) without replacing its pixels. */
  const float screen[16] = {100, 0, 0, 0, 0, -100, 0, 0, 0, 0, 1, 0, 2048, 2048, 1000, 1};
  const float clip[16] = {.25f, 0, 0, 0, 0, .25f, 0, 0, 0, 0, .25f, 0, 0, 0, 0, 1};
  std::memcpy(cmd.packet.inputs.screen_matrix, screen, sizeof(screen));
  std::memcpy(cmd.packet.inputs.clip_matrix, clip, sizeof(clip));
  std::memcpy(cmd.packet.projection, screen, sizeof(screen));
  for (float &v : cmd.packet.inputs.color_scale)
    v = 1;
  cmd.packet.inputs.fog[0] = 128;
  size_t index;
  gh_static_transform_frontier f{};
  cmd.kind = GH_OBJECT_NODE_GEOMETRY;
  C(!gh_static_world_queue_append(q, &cmd, &index, &f) && index == 0);
  cmd.kind = GH_OBJECT_SETUP;
  C(!gh_static_world_queue_append(q, &cmd, &index, &f) && index == 1);
  object.fog_rgb = 0xffffff;
  gh_mc_renderer *ui = nullptr;
  C(!gh_mc_renderer_create(elf.data(), elf.size(), 1, &ui));
  gh_mc_renderer_begin(ui);
  gh_screen_fade fade{};
  gh_screen_fade_context fc{512, 1824, 0, 0};
  gh_fade_draw fd{};
  C(!gh_screen_fade_start_00307208(&fade, &fc, 0, 10, 0, 0x40204060, 0x40204060, 1) &&
    !gh_screen_fade_step_00307388(&fade, &fc, &fd) && fd.visible);
  gh_ui_fade_context gpu{512, 448, 1824, 448.f / 480.f, 1, 1, 0, 0, 0};
  gh_ui_ot_tag tag{};
  C(!gh_mc_renderer_queue_fade(ui, &fd, &gpu, &tag));
  constexpr uint64_t WORLD = UINT64_C(1) << 63;
  gh_ui_order_group groups[3] = {
      {1, 13, WORLD}, {1, 13, WORLD | 1}, {tag.bank, (uint32_t)tag.depth, tag.index}};
  size_t order[3], written, omitted;
  C(!gh_ui_order_indices(groups, 3, 0, 0, order, 3, &written, &omitted) && written == 3 && !omitted &&
    order[0] == 1 && order[1] == 0 && order[2] == 2);
  gh_model_renderer *r = nullptr;
  C(!gh_model_renderer_create(512, 448, &r) && !gh_model_renderer_begin(r, 0x102030, 0));
  gh_static_world_group setup{};
  bool have_setup = false;
  size_t draws = 0;
  gh_model_draw_state last{};
  uint32_t texture = 0;
  gh_static_world_packet first{};
  for (size_t k = 0; k < 2; k++) {
    size_t gi = (size_t)(groups[order[k]].identity & ~WORLD);
    gh_static_world_group g{};
    C(!gh_static_world_queue_group_at(q, gi, &g));
    if (g.command.kind == GH_OBJECT_SETUP) {
      setup = g;
      have_setup = true;
      continue;
    }
    C(have_setup && setup.command.handle == g.command.handle && setup.captured_fog_rgb == 0x204060);
    for (size_t j = 0; j < g.packets; j++) {
      gh_static_world_packet p{};
      C(!gh_static_world_queue_packet_at(q, gi, j, &p) &&
        !gh_model_renderer_upload(r, p.material, &texture));
      gh_model_draw_state s{};
      s.test = setup.command.test;
      s.alpha = setup.command.alpha;
      s.tex1 = setup.command.tex1;
      s.clamp = setup.command.clamp;
      s.primitive = p.primitive;
      s.xy_offset_x16 = 1792 * 16;
      s.xy_offset_y16 = 1824 * 16;
      s.fog_rgb = setup.captured_fog_rgb;
      s.zbuf_psm = 58;
      s.z_write = s.colclamp = s.native_float_reference = 1;
      C(!gh_model_renderer_draw(r, &s, texture, p.vertices, p.vertex_count, p.indices, p.triangles * 3));
      last = s;
      if (!draws)
        first = p;
      draws++;
    }
  }
  C(draws == 2);
  std::vector<unsigned char> world(512 * 448 * 4), again(world.size());
  std::vector<uint32_t> z(512 * 448);
  C(!gh_model_renderer_readback(r, world.data(), world.size(), z.data(), z.size()));
  size_t touched = 0;
  for (auto v : z)
    if (v)
      touched++;
  C(touched > 100);
  // Even a zero-triangle packet must validate unknown material/state first.
  auto invalid = last;
  invalid.clamp = 1;
  C(gh_model_renderer_draw(r, &invalid, texture, first.vertices, first.vertex_count, first.indices, 0) ==
    GH_MODEL_GPU_UNSUPPORTED);
  C(!gh_model_renderer_readback(r, again.data(), again.size(), nullptr, 0) && world == again);
  size_t ui_order = tag.index;
  C(gh_mc_renderer_flush_queued_on_background(ui, &ui_order, 1, world.data(), world.size() - 1) ==
    GH_ID_ARGUMENT);
  C(!gh_mc_renderer_flush_queued_on_background(ui, &ui_order, 1, world.data(), world.size()));
  size_t bytes = 0;
  const unsigned char *out = gh_mc_renderer_pixels(ui, &bytes);
  C(bytes == world.size());
  for (size_t p = 0; p < bytes; p += 4) {
    for (unsigned c = 0; c < 3; c++) {
      int src = (fd.rgba >> (8 * c)) & 255, alpha = fd.rgba >> 24;
      int expected = std::clamp((int)world[p + c] + floor128((src - world[p + c]) * alpha), 0, 255);
      C(out[p + c] == expected);
    }
    C(out[p + 3] == 64);
  }
  gh_mc_renderer_begin(ui);
  C(!gh_mc_renderer_flush_queued_on_background(ui, nullptr, 0, world.data(), world.size()));
  out = gh_mc_renderer_pixels(ui, &bytes);
  C(!std::memcmp(out, world.data(), bytes));
  gh_mc_renderer_destroy(ui);
  gh_model_renderer_destroy(r);
  gh_static_world_queue_destroy(q);
  gh_stage_textures_destroy(textures);
  std::printf(
      "PASS actualR100 SCR48/TM3member37: sameOT setup->geometry->Fade, %zu worldpixels; all229376 composed pixels exact independent GSfade equation; zero-index validation/fog snapshot/background identity. Explicit numeric pose/ATESTalways +CT32/Z16S/FBA0 native reference, NOT runtimeR100/bootGS/hardwaretrace\n",
      touched);
  return 0;
}
