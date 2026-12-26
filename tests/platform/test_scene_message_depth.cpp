#include "../../src/platform/mc_renderer.h"
#include "../../src/platform/disc.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "FAIL %d %s\n", __LINE__, #x); std::exit(1); } } while (0)

struct DrawRecord {
    std::vector<size_t> ids;
    bool saw_glyph_depth = false;
};

static gh_id_error scene_draw(void *opaque, size_t marker, uint8_t *rgba, size_t bytes,
    uint32_t *depth, size_t count)
{
    auto &record = *static_cast<DrawRecord *>(opaque);
    CHECK(count == 512u * 448u && bytes == count * 4);
    if (marker == 12) {
        CHECK(rgba[3] == 73 && depth[0] == 4112);
        rgba[3] = 201;
        depth[0] = 9000;
    } else {
        CHECK(rgba[3] == 201 && depth[0] == 9000);
        for (size_t i = 1; i < count; ++i)
            if (depth[i] == 65535) record.saw_glyph_depth = true;
        rgba[0] = 93;
    }
    record.ids.push_back(marker);
    return GH_ID_OK;
}

static void check_depth_clear(gh_mc_renderer *renderer)
{
    gh_mc_renderer_begin(renderer);
    gh_child_cover_quad quad={{{0,0,0,1},{512,0,0,1},{0,448,0,1},{512,448,0,1}},
        0x80808080u,1,6,5,0x20,UINT64_C(0x8000000044),0x32001};
    gh_ui_ot_tag tag={};
    quad.vertices[3][1]=447;
    CHECK(gh_mc_renderer_queue_cover(renderer,&quad,&tag)==GH_ID_UNSUPPORTED);
    quad.vertices[3][1]=448;
    CHECK(!gh_mc_renderer_queue_cover(renderer,&quad,&tag)&&tag.bank==6&&tag.depth==5&&tag.index==0);
    std::vector<uint32_t> depth(512*448,4112);
    std::vector<uint8_t> rgba(depth.size()*4,73);
    const gh_mc_scene_draw draws[]={{0,0},{1,1}};
    const size_t order[]={0};
    unsigned visits=0;
    auto inspect=[](void *ctx,size_t marker,uint8_t *color,size_t bytes,uint32_t *z,size_t count){
        CHECK(marker==(*static_cast<unsigned *>(ctx))++);
        for(size_t i=0;i<bytes;++i)CHECK(color[i]==73);
        for(size_t i=0;i<count;++i)CHECK(z[i]==(marker?0u:4112u));
        return GH_ID_OK;
    };
    CHECK(!gh_mc_renderer_flush_queued_with_scene_draws(renderer,order,1,rgba.data(),rgba.size(),
        depth.data(),depth.size(),draws,2,inspect,&visits)&&visits==2);
    CHECK(depth[0]==4112);
    puts("PASS 2C7850 depth-only clear in UI order with unchanged color");
}

int main(int argc, char **argv)
{
    CHECK(argc == 2);
    gh_disc *disc = nullptr;
    CHECK(!gh_disc_open(argv[1], &disc));
    std::vector<uint8_t> elf((size_t)gh_disc_boot_elf_size(disc));
    CHECK(!elf.empty() && !gh_disc_read_boot_elf(disc, 0, elf.data(), elf.size()));
    size_t file_index;
    gh_disc_entry entry;
    CHECK(!gh_disc_find(disc, "etc/core_usa.bin", &file_index) && !gh_disc_entry_at(disc, file_index, &entry));
    std::vector<uint8_t> language_bytes((size_t)entry.size);
    CHECK(!gh_disc_read(disc, file_index, 0, language_bytes.data(), language_bytes.size()));
    CHECK(!gh_disc_find(disc,"id/idmiddlebossstage1.idd",&file_index)&&!gh_disc_entry_at(disc,file_index,&entry));
    std::vector<uint8_t> boss_bytes((size_t)entry.size);
    CHECK(!gh_disc_read(disc,file_index,0,boss_bytes.data(),boss_bytes.size()));
    gh_disc_close(disc);
    gh_bundle language={};
    gh_font_state fonts={};
    CHECK(!gh_bundle_open(language_bytes.data(), language_bytes.size(), &language));
    CHECK(!gh_font_initialize(&fonts, &language, 1));

    gh_scene_message_glyph_pair pair={};
    pair.font=fonts.slots;
    pair.bank=6;
    pair.depth=2;
    pair.font_mode=0x21;
    gh_font_draw_state state={};
    state.scale_x=.81f;
    state.scale_y=1.1f;
    state.alignment_flags=9;
    state.screen_width=512;
    state.screen_height=448;
    state.gs_y_origin=1824;
    state.rgba=0x80808080;
    pair.normal.code=pair.shadow.code=14;
    CHECK(!gh_font_draw_quad(&fonts,&state,14,211.25f,187.125f,65535,&pair.normal.quad));
    state.rgba=0xff000000u;
    CHECK(!gh_font_draw_quad(&fonts,&state,14,213.25f,189.125f,65535,&pair.shadow.quad));
    gh_mc_renderer *renderer=nullptr;
    CHECK(!gh_mc_renderer_create(elf.data(),elf.size(),1,&renderer));
    check_depth_clear(renderer);
    gh_mc_renderer_begin(renderer);
    gh_ui_ot_tag tags[2];
    CHECK(!gh_mc_renderer_queue_message(renderer,&pair,tags));
    CHECK(tags[0].index==0&&tags[1].index==1);
    const size_t order[]={1,0}; // Original same-bucket LIFO.
    int required=-1;
    CHECK(!gh_mc_renderer_queued_message_depth(renderer,order,2,&required)&&required==1);
    const size_t count=512u*448u;
    std::vector<uint8_t> back(count*4,73);
    std::vector<uint32_t> depth(count,4112);
    CHECK(gh_mc_renderer_flush_queued_on_background(renderer,order,2,back.data(),back.size())==GH_ID_UNSUPPORTED);
    gh_mc_render_status status={};
    gh_mc_renderer_inspect(renderer,&status);
    CHECK(status.frontier==0x2a53a8&&!status.jobs);
    CHECK(!gh_mc_renderer_flush_queued_on_background_with_depth(renderer,order,2,back.data(),back.size(),depth.data(),depth.size()));
    size_t bytes;
    CHECK(std::memcmp(back.data(),gh_mc_renderer_pixels(renderer,&bytes),back.size())!=0&&bytes==back.size());

    gh_mc_renderer_begin(renderer);
    CHECK(!gh_mc_renderer_queue_message(renderer,&pair,tags));
    DrawRecord mixed;
    const gh_mc_scene_draw invalid[]={{2,90},{1,91}};
    CHECK(gh_mc_renderer_flush_queued_with_scene_draws(renderer,order,2,back.data(),back.size(),
        depth.data(),depth.size(),invalid,2,scene_draw,&mixed)==GH_ID_ARGUMENT);
    CHECK(mixed.ids.empty());
    const gh_mc_scene_draw draws[]={{0,12},{1,13},{2,14},{2,15}};
    CHECK(!gh_mc_renderer_flush_queued_with_scene_draws(renderer,order,2,back.data(),back.size(),
        depth.data(),depth.size(),draws,4,scene_draw,&mixed));
    CHECK(mixed.ids == (std::vector<size_t>{12,13,14,15}) && mixed.saw_glyph_depth);
    const auto *mixed_pixels=gh_mc_renderer_pixels(renderer,&bytes);
    CHECK(mixed_pixels[0]==93 && mixed_pixels[3]==201 && depth[0]==4112);
    puts("PASS interleaved scene draws preserve global order, RGBA alpha and glyph depth");

    gh_mc_renderer_begin(renderer);
    auto discarded=pair;
    discarded.normal.quad.rgba&=0x00ffffffu;
    discarded.shadow.quad.rgba&=0x00ffffffu;
    CHECK(!gh_mc_renderer_queue_message(renderer,&discarded,tags));
    CHECK(!gh_mc_renderer_queued_message_depth(renderer,order,2,&required)&&required==0);
    CHECK(!gh_mc_renderer_flush_queued_on_background(renderer,order,2,back.data(),back.size()));
    CHECK(!std::memcmp(back.data(),gh_mc_renderer_pixels(renderer,&bytes),back.size()));

    gh_mc_renderer_begin(renderer);
    gh_screen_fade fade={};
    const gh_screen_fade_context source_display={512,1824,0,0};
    const gh_ui_fade_context draw_display={512,448,1824,448.f/480.f,1,1,0,0,0};
    gh_fade_draw draw={};
    CHECK(!gh_screen_fade_start_00307208(&fade,&source_display,0,10,0,0x40204060,0x40204060,1));
    CHECK(!gh_screen_fade_step_00307388(&fade,&source_display,&draw)&&draw.visible);
    gh_ui_ot_tag unknown;
    CHECK(!gh_mc_renderer_queue_fade(renderer,&draw,&draw_display,&unknown));
    CHECK(!gh_mc_renderer_queue_message(renderer,&pair,tags));
    const size_t unsupported_order[]={unknown.index,tags[1].index,tags[0].index};
    CHECK(gh_mc_renderer_queued_message_depth(renderer,unsupported_order,3,&required)==GH_ID_UNSUPPORTED);
    CHECK(gh_mc_renderer_flush_queued_on_background_with_depth(renderer,unsupported_order,3,back.data(),back.size(),depth.data(),depth.size())==GH_ID_UNSUPPORTED);
    gh_mc_renderer_inspect(renderer,&status);
    CHECK(status.frontier==0x2a53a8&&!status.jobs);
    const gh_mc_scene_draw after_fade[]={{1,12}};
    DrawRecord blocked;
    CHECK(gh_mc_renderer_flush_queued_with_scene_draws(renderer,unsupported_order,3,
        back.data(),back.size(),depth.data(),depth.size(),after_fade,1,scene_draw,&blocked)==GH_ID_UNSUPPORTED);
    CHECK(blocked.ids.empty());
    // 1406C4 submits ID 1 before 1406F4's ID 0. Both must retain the
    // 2AAC28 depth plane through the final GREATER packet of a fade.
    gh_id_state manager = {};
    gh_bundle_entry resource = {};
    resource.bytes = boss_bytes.data();
    resource.size = boss_bytes.size();
    CHECK(!gh_id_set_data_002accf8(&manager, 0x0d, &resource));
    gh_id_base base = {};
    base.resource_number = 0x0d;
    base.mode = 6;
    gh_id_entry bar = {};
    bar.f80 = bar.draw_scale_x = bar.draw_scale_y = 1;
    bar.f68 = bar.f6c = 16;
    bar.f70[2] = bar.f70[3] = 1;
    bar.b89 = 1;
    bar.b8a = 0x0d;
    bar.b8b = 1;
    bar.b8d = 6;
    bar.h8e = 5;
    bar.color = 0x80808080;
    gh_id_draw_job job = {0, &bar, 0x2aaef0};
    gh_id_render_view view = {};
    view.manager = &manager;
    view.base = &base;
    gh_mc_renderer_begin(renderer);
    size_t boss_order[3];
    for (int i = 0; i < 2; ++i) {
      base.id = 1 - i;
      gh_ui_ot_tag tag;
      CHECK(!gh_mc_renderer_queue_view(renderer, &view, &job, &tag) && tag.index == (size_t)i);
      boss_order[i] = tag.index;
    }
    CHECK(!gh_screen_fade_start_00307208(&fade, &source_display, 0, 8, 0, 0, 0, 0));
    CHECK(!gh_screen_fade_step_00307388(&fade, &source_display, &draw) && draw.visible &&
          draw.test == 0x70000);
    CHECK(!gh_mc_renderer_queue_fade(renderer, &draw, &draw_display, &unknown));
    boss_order[2] = unknown.index;
    CHECK(!gh_mc_renderer_flush_queued_on_background_with_depth(renderer, boss_order, 3, back.data(),
                                                                back.size(), depth.data(), depth.size()));
    gh_mc_renderer_inspect(renderer, &status);
    CHECK(status.jobs == 3 && !status.gpu_error && !status.id_error);
    puts("PASS middle-boss bars and backdrop preserve depth for the terminal fade");
    // Resource 1 ID 4 publishes the two 2AB0B8 text jobs seen in R700.
    // Keep the original menu, palette, script and font atlas in this check.
    gh_menu_state menu = {};
    gh_bundle_entry idd = {};
    CHECK(!gh_menu_load_tables_002ae990(&menu, &language));
    CHECK(!gh_id_find_language_data(&language, &idd) && !gh_id_system_init_002acc70(&manager, &idd));
    gh_id_runtime *runtime = nullptr;
    gh_id_base hud = {};
    int loaded = 0, reclaimed = 0;
    CHECK(!gh_id_runtime_create(&manager, 1, &runtime));
    CHECK(!gh_id_base_initialize_002a9ea0(runtime, &hud, 1, 4, nullptr, nullptr, &loaded) && loaded == 1);
    CHECK(hud.entry_count > 10);
    view.base = &hud;
    view.font = &fonts;
    view.menu = &menu;
    gh_mc_renderer_begin(renderer);
    size_t prompt_order[21], total = 0;
    for (unsigned i = 10; i >= 9; i--) {
      gh_id_entry text = hud.entries[i];
      CHECK(text.kind == 2);
      text.color = 0x80808080;
      text.draw_scale_x = text.draw_scale_y = 1;
      text.draw_x = 150;
      text.draw_y = 170;
      text.b8d = 6;
      text.h8e = 5;
      gh_id_draw_job prompt = {i, &text, 0x2ab0b8};
      gh_ui_ot_tag groups[10];
      size_t n = 0;
      CHECK(!gh_mc_renderer_queue_view_groups(renderer, &view, &prompt, groups, 10, &n) && n);
      for (size_t j = 0; j < n; ++j) {
        CHECK(groups[j].bank == 6 && groups[j].depth == 5);
        prompt_order[total++] = groups[j].index;
      }
    }
    CHECK(!gh_mc_renderer_queue_fade(renderer, &draw, &draw_display, &unknown));
    prompt_order[total++] = unknown.index;
    CHECK(!gh_mc_renderer_queued_message_depth(renderer, prompt_order, total, &required) && required);
    CHECK(!gh_mc_renderer_flush_queued_on_background_with_depth(renderer, prompt_order, total, back.data(),
                                                                back.size(), depth.data(), depth.size()));
    CHECK(!gh_id_base_release_002aa078(runtime, &hud, &loaded, &reclaimed) &&
          !gh_id_runtime_destroy(runtime));
    puts("PASS cockpit text keeps the depth plane through the last fade packet");
    gh_mc_renderer_destroy(renderer);
    puts("PASS actual ISO font Message depth request without Fade, discard-only no-depth, untracked predecessor rejected before drawing");
    return 0;
}
