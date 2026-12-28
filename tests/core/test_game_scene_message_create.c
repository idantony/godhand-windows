#include "game_event_data_prefix.h"
#include "game_event_link.h"
#include "game_event_side_play.h"
#include "game_scene_message_create.h"
#include "game_message_step.h"
#include "game_scene_message_draw.h"
#include "game_scene_message_r001_talk.h"
#include "font_texture.h"

#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(condition) do { \
    if (!(condition)) { fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #condition); exit(1); } \
} while (0)

static void put_word(uint8_t *p, uint32_t value) {
    for (unsigned i = 0; i < 4; ++i) p[i] = (uint8_t)(value >> (i * 8));
}

static uint8_t *load(gh_disc *disc, const char *path, size_t *bytes) {
    size_t index;
    gh_disc_entry entry;
    CHECK(gh_disc_find(disc, path, &index) == GH_DISC_OK);
    CHECK(gh_disc_entry_at(disc, index, &entry) == GH_DISC_OK && entry.size <= SIZE_MAX);
    *bytes = (size_t)entry.size;
    uint8_t *data = malloc(*bytes);
    CHECK(data && gh_disc_read(disc, index, 0, data, *bytes) == GH_DISC_OK);
    return data;
}

typedef struct {
    gh_scene_message_glyph_pair pair;
    unsigned calls;
    size_t last_batch;
} glyph_capture;

static gh_scene_ui_status capture_glyph(void *context, const gh_scene_message_glyph_pair *pair,
    uint32_t *frontier)
{
    glyph_capture *capture = context;
    capture->pair = *pair;
    capture->last_batch = pair->count;
    ++capture->calls;
    *frontier = 0;
    return GH_SCENE_UI_OK;
}

static unsigned oracle(const gh_font_quad *q, const uint8_t *atlas, uint8_t *rgba, uint32_t *depth)
{
    unsigned hits = 0;
    for (unsigned y = 0; y < 448; ++y) {
        const unsigned fy = 29184 + y * 16;
        if (fy < q->y0 || fy >= q->y1) continue;
        unsigned v = (q->v0 * (q->y1 - fy) + q->v1 * (fy - q->y0)) / (q->y1 - q->y0);
        v = (v + 4096 - 8) % 4096;
        for (unsigned x = 0; x < 512; ++x) {
            const unsigned fx = 28672 + x * 16;
            if (fx < q->x0 || fx >= q->x1) continue;
            unsigned u = (q->u0 * (q->x1 - fx) + q->u1 * (fx - q->x0)) / (q->x1 - q->x0);
            u = (u + 8192 - 8) % 8192;
            const double uf = (u % 16) / 16.0, vf = (v % 16) / 16.0;
            unsigned color[4];
            for (unsigned k = 0; k < 4; ++k) {
                double row[2];
                for (unsigned j = 0; j < 2; ++j) {
                    const uint8_t *line = atlas + 4 * (((v / 16 + j) % 256) * 512);
                    double left = line[4 * (u / 16) + k], right = line[4 * ((u / 16 + 1) % 512) + k];
                    if (k == 3) {
                        left = left == 255 ? 128 : left / 2;
                        right = right == 255 ? 128 : right / 2;
                    }
                    row[j] = floor(left * (1 - uf) + right * uf);
                }
                double value = floor(row[0] * (1 - vf) + row[1] * vf);
                value = floor(value * ((q->rgba >> (k * 8)) & 255) / 128);
                color[k] = (unsigned)fmin(255, value);
            }
            if (color[3] <= 1) continue;
            ++hits;
            if (!rgba) continue;
            size_t i = (size_t)y * 512 + x;
            for (unsigned k = 0; k < 3; ++k) {
                double ratio = color[3] / 128.0;
                rgba[4 * i + k] = (uint8_t)fmax(0, fmin(255,
                    floor(color[k] * ratio + rgba[4 * i + k] * (1 - ratio))));
            }
            rgba[4 * i + 3] = (uint8_t)color[3];
            depth[i] = q->z;
        }
    }
    return hits;
}

int main(int argc, char **argv) {
    CHECK(argc == 2);
    gh_disc *disc = NULL;
    CHECK(gh_disc_open(argv[1], &disc) == GH_DISC_OK);
    const size_t elf_bytes = (size_t)gh_disc_boot_elf_size(disc);
    uint8_t *elf = malloc(elf_bytes);
    CHECK(elf && gh_disc_read_boot_elf(disc, 0, elf, elf_bytes) == GH_DISC_OK);
    gh_game_event event = {0};
    CHECK(gh_game_event_from_elf(&event, elf, elf_bytes) == GH_EVENT_OK);
    gh_game_event_config config = {0};
    CHECK(!gh_game_event_config_from_elf(&config, elf, elf_bytes));
    CHECK(!gh_game_event_init_environment_002975f8(&event, &config, 1, elf, elf_bytes));
    CHECK(config.flags == 8);
    event.fields.data_number = 1;

    gh_heap *heap = NULL;
    gh_boot_work work = {.language = 1};
    gh_event_module module = {0};
    gh_event_resource resource = {0};
    gh_dvd_jobs dvd;
    CHECK(gh_heap_create(2 * 1024 * 1024, &heap) == GH_MEM_OK);
    gh_dvd_jobs_init(&dvd, disc);
    CHECK(gh_game_event_module_begin_00297378(&module, &event, &work, &dvd, heap) == GH_EVENT_OK);
    int ready = 0;
    for (unsigned i = 0; i < 8 && !ready; ++i) {
        CHECK(gh_dvd_pump(&dvd) == GH_DVD_OK);
        CHECK(gh_game_event_module_poll_00297428(&module, &ready) == GH_EVENT_OK);
    }
    CHECK(ready && module.loaded);

    gh_event_link link = {0};
    CHECK(!gh_game_event_link_002be890(&link, &module, elf, elf_bytes));
    gh_event_components *components = &link.components;
    CHECK(gh_event_components_construct_00297680(components, 1) == GH_EVENT_OK);
    CHECK(gh_game_event_resource_begin_00297540(&resource, &event, &dvd, heap) == GH_EVENT_OK);
    ready = 0;
    for (unsigned i = 0; i < 1024 && !ready; ++i) {
        CHECK(gh_dvd_pump(&dvd) == GH_DVD_OK);
        CHECK(gh_game_event_resource_poll_002975d0(&resource, &ready) == GH_EVENT_OK);
    }
    CHECK(ready && resource.loaded && resource.file_bytes == 873872);

    gh_event_data_prefix prefix = {0};
    uint32_t frontier;
    CHECK(!gh_event_data_bind_prefix_002977e8(&prefix, components, &resource, &frontier));
    size_t lang_size, room_size;
    uint8_t *lang_data = load(disc, "etc/core_usa.bin", &lang_size);
    uint8_t *room_data = load(disc, "st1/r100.dat", &room_size);
    gh_bundle room, language;
    CHECK(!gh_bundle_open(room_data, room_size, &room));
    CHECK(!gh_bundle_open(lang_data, lang_size, &language));
    gh_menu_state menu = {0};
    gh_font_state fonts = {0};
    gh_game_scene_ui ui = {0};
    CHECK(!gh_menu_load_tables_002ae990(&menu, &language));
    CHECK(!gh_font_initialize(&fonts, &language, work.language));
    CHECK(!gh_scene_font_bind_002a4c38(&fonts, &room, work.language));
    CHECK(!gh_scene_message_initialize_002aea18(&ui, &menu, &room, work.language));
    CHECK(ui.room_data.size == 0x40 && ui.active_head == -1 && ui.free_head == 0);

    gh_event_message_play message = {0};
    int relative;
    CHECK(!gh_event_message_init_00008100(&message, &prefix, &config, &ui, 0, UINT16_MAX,
        gh_scene_event_message_create_002aeb68, &work, &frontier, &relative));
    CHECK(!frontier && message.message_id == 0x1000 && message.work_id == 2);
    CHECK(ui.active_head == 0 && ui.free_head == 1 && ui.generation_bd8 == 2);
    const gh_scene_message_block *block = ui.blocks;
    CHECK(block->flags == message.work_id && !block->mode && block->previous == -1 && block->next == -1);
    uint8_t expected[0xb0] = {0};
    put_word(expected + 0x14 - 0x0c, 0x1002);
    put_word(expected + 0x20 - 0x0c, UINT32_MAX);
    memset(expected + 0x24 - 0x0c, 0xff, 6);
    expected[0x30 - 0x0c] = 0xff;
    expected[0x64 - 0x0c + 1] = 0x10;
    put_word(expected + 0x6c - 0x0c, 0x3f800000);
    memset(expected + 0x88 - 0x0c, 0xff, 2);
    CHECK(!memcmp(block->payload, expected, sizeof(expected)));
    CHECK(ui.sources[0].bound && ui.sources[0].primary.bytes == ui.room_data.bytes + 0x0c);
    CHECK(ui.sources[0].primary.size == ui.room_data.size - 0x0c);
    CHECK(!ui.sources[0].ruby.bytes && !ui.sources[0].ruby.size);
    CHECK(!ui.sources[0].cursor_7c && !ui.sources[0].cursor_8c);
    const uint8_t *script = ui.sources[0].primary.bytes;
    const uint16_t first = (uint16_t)(script[0] | (unsigned)script[1] << 8);
    gh_font_glyph glyph;
    CHECK(!gh_font_glyph_at(&fonts, first, &glyph));
    gh_display_state display;
    CHECK(!gh_display_state_from_elf(&display, elf, elf_bytes));
    CHECK(!gh_display_static_initialize_002a48a8(&display, 1, 0xffff));
    gh_id_view palette;
    CHECK(!gh_id_text_palette_from_elf(elf, elf_bytes, &palette));
    glyph_capture draw = {0};

    put_word((uint8_t *)&work + 0x5d8, 0x80000);
    CHECK(!gh_scene_message_update_002aefa8(&ui, &work, &frontier) && !frontier);
    CHECK(!memcmp(block->payload, expected, sizeof(expected)));
    put_word((uint8_t *)&work + 0x5d8, 0);
    put_word((uint8_t *)&work + 0x590, 2);
    CHECK(!gh_scene_message_prepare_draw_002af028(&ui, &work, &frontier) && !frontier);
    CHECK(!memcmp(block->payload, expected, sizeof(expected)));
    put_word((uint8_t *)&work + 0x590, 0);
    CHECK(!gh_scene_message_prepare_draw_002af028(&ui, &work, &frontier) && !frontier);
    CHECK(block->payload[0xa6 - 0xc + 1] == 1 && block->payload[0xa8 - 0xc] == 0x82);
    CHECK(block->payload[0xaa - 0xc] == 0xe0 && block->payload[0xac - 0xc] == 0x88);
    CHECK(!gh_scene_message_update_002aefa8(&ui, &work, &frontier) && !frontier);
    CHECK(block->payload[0] == 1 && block->payload[1] == 2 && !block->payload[0x30 - 0xc]);
    CHECK(block->payload[0x10 - 0xc] == 1 && block->payload[0x14 - 0xc] == 0x0a);
    CHECK(!gh_scene_message_prepare_draw_002af028(&ui, &work, &frontier) && !frontier);
    CHECK(!gh_scene_message_update_002aefa8(&ui, &work, &frontier) && !frontier);
    CHECK(block->payload[0] == 2 && !block->payload[1] && block->payload[0x14 - 0xc] == 0x1a);
    CHECK(gh_scene_message_prepare_draw_002af028(&ui, &work, &frontier) == GH_SCENE_UI_UNSUPPORTED);
    CHECK(frontier == 0x2b1c80);
    CHECK(gh_scene_message_render_002af028(&ui, &work, &fonts, &display, palette,
        NULL, NULL, &frontier) == GH_SCENE_UI_UNSUPPORTED && frontier == 0x2a5930);
    CHECK(!gh_scene_message_render_002af028(&ui, &work, &fonts, &display, palette,
        capture_glyph, &draw, &frontier) && !frontier && draw.calls == 1);
    CHECK(draw.pair.font == fonts.slots && draw.pair.bank == 6 && draw.pair.depth == 2 &&
        draw.pair.font_mode == 0x21 && draw.pair.normal.code == first && draw.pair.shadow.code == first);
    const gh_font_quad normal = draw.pair.normal.quad, shadow = draw.pair.shadow.quad;
    uint32_t color;
    memcpy(&color, palette.bytes + 80, sizeof(color));
    CHECK(normal.x0 == 32729 && normal.x1 == 32806 && normal.y0 == 35184 && normal.y1 == 35747);
    CHECK(normal.z == 65535 && normal.rgba == color && shadow.rgba == 0xff000000u);
    CHECK(shadow.x0 == normal.x0 + 32 && shadow.x1 == normal.x1 + 32 &&
        shadow.y0 == normal.y0 + 32 && shadow.y1 == normal.y1 + 32);
    CHECK(normal.u0 == shadow.u0 && normal.u1 == shadow.u1 &&
        normal.v0 == shadow.v0 && normal.v1 == shadow.v1);
    uint8_t *atlas = malloc(512 * 256 * 4);
    CHECK(atlas && !gh_font_atlas_bank_rgba(draw.pair.font, normal.palette_parity, atlas, 512 * 256 * 4));
    const unsigned normal_hits = oracle(&normal, atlas, NULL, NULL), shadow_hits = oracle(&shadow, atlas, NULL, NULL);
    int discarded = 0;
    CHECK(!gh_scene_message_glyph_discarded(&draw.pair.normal, atlas, 512 * 256 * 4, &discarded) && discarded);
    CHECK(!gh_scene_message_glyph_discarded(&draw.pair.shadow, atlas, 512 * 256 * 4, &discarded) && discarded);
    memset(atlas, 255, 512 * 256 * 4);
    CHECK(!gh_scene_message_glyph_discarded(&draw.pair.normal, atlas, 512 * 256 * 4, &discarded) && !discarded);
    CHECK(gh_scene_message_glyph_discarded(&draw.pair.normal, atlas, 512 * 256 * 4 - 1, &discarded) == GH_SCENE_UI_BOUNDS);
    CHECK(!normal_hits && !shadow_hits);
    /* A positive glyph comes from the same original font, with explicit QA
       position. EV01's actual 1000 stream is checked separately above. */
    gh_font_draw_state positive_state = {.scale_x = .81f, .scale_y = 1.1f, .alignment_flags = 9,
        .screen_width = 512, .screen_height = 448, .gs_y_origin = 1824, .rgba = color};
    gh_id_text_glyph positive = {0}, positive_shadow = {0};
    unsigned positive_hits = 0;
    for (uint16_t code = 14; code < 120 && !positive_hits; ++code) {
        if (gh_font_draw_quad(&fonts, &positive_state, code, 211.25f, 187.125f, 65535, &positive.quad)) continue;
        positive.code = code;
        CHECK(!gh_font_atlas_bank_rgba(draw.pair.font, positive.quad.palette_parity, atlas, 512 * 256 * 4));
        positive_hits = oracle(&positive.quad, atlas, NULL, NULL);
    }
    CHECK(positive_hits && positive.code != first);
    positive_state.rgba = 0xff000000u;
    positive_shadow.code = positive.code;
    CHECK(!gh_font_draw_quad(&fonts, &positive_state, positive.code, 213.25f, 189.125f, 65535, &positive_shadow.quad));
    const size_t pixels = 512u * 448u;
    uint8_t *actual_rgba = malloc(pixels * 4), *expected_rgba = malloc(pixels * 4);
    uint32_t *actual_depth = malloc(pixels * sizeof(*actual_depth)), *expected_depth = malloc(pixels * sizeof(*expected_depth));
    CHECK(actual_rgba && expected_rgba && actual_depth && expected_depth);
    memset(actual_rgba, 73, pixels * 4);
    memcpy(expected_rgba, actual_rgba, pixels * 4);
    for (size_t i = 0; i < pixels; ++i) actual_depth[i] = expected_depth[i] = 2000 + (uint32_t)(i % 100);
    /* Both original OT nodes share a bucket, so LIFO runs shadow first. */
    CHECK(oracle(&positive_shadow.quad, atlas, expected_rgba, expected_depth));
    CHECK(oracle(&positive.quad, atlas, expected_rgba, expected_depth) == positive_hits);
    CHECK(!gh_scene_message_glyph_blit(&positive_shadow, atlas, 512 * 256 * 4, actual_rgba, pixels * 4, actual_depth, pixels));
    CHECK(!gh_scene_message_glyph_blit(&positive, atlas, 512 * 256 * 4, actual_rgba, pixels * 4, actual_depth, pixels));
    CHECK(!memcmp(actual_rgba, expected_rgba, pixels * 4));
    CHECK(!memcmp(actual_depth, expected_depth, pixels * sizeof(*actual_depth)));
    CHECK(gh_scene_message_glyph_blit(&positive, atlas, 512 * 256 * 4, actual_rgba, pixels * 4,
        actual_depth, pixels - 1) == GH_SCENE_UI_BOUNDS);
    CHECK(!memcmp(actual_rgba, expected_rgba, pixels * 4));
    printf("PASS font positive original glyph code %u, %u samples, full RGBA/Z oracle\n", positive.code, positive_hits);
    free(actual_rgba);
    free(expected_rgba);
    free(actual_depth);
    free(expected_depth);
    free(atlas);

    CHECK(!gh_scene_message_update_002aefa8(&ui, &work, &frontier) && !frontier);
    CHECK(block->payload[0] == 3 && !block->payload[1] && ui.sources[0].cursor_8c == 2);
    CHECK(block->payload[0x68 - 0xc] == 30 && block->payload[0x90 - 0xc] == 30);
    CHECK(!ui.wait_frames_3c2550);
    for (unsigned frame = 0; frame < 5; ++frame) {
        CHECK(!gh_scene_message_update_002aefa8(&ui, &work, &frontier) && !frontier);
        CHECK(block->payload[0] == 3 && block->payload[1] == 1 && ui.sources[0].cursor_8c == 2);
        CHECK(ui.wait_frames_3c2550 == frame + 1 && block->payload[0xb2 - 0xc] == frame + 1);
    }
    put_word((uint8_t *)&work + 0x5e4, 0x20000010);
    put_word((uint8_t *)&work + 0x178, 0x10); /* English confirm input. */
    CHECK(!gh_scene_message_update_002aefa8(&ui, &work, &frontier) && !frontier);
    CHECK(ui.wait_frames_3c2550 == 6 && block->payload[0] == 3);
    put_word((uint8_t *)&work + 0x5e4, 0x20000000);
    CHECK(gh_scene_message_update_002aefa8(&ui, &work, &frontier) == GH_SCENE_UI_UNSUPPORTED);
    CHECK(frontier == 0x297bf8 && block->payload[0] == 2 && ui.sources[0].confirm_pending);
    CHECK(!ui.wait_frames_3c2550 && ui.sources[0].cursor_8c == 4);

    gh_event_timing timing = {0};
    int original = 0;
    CHECK(!gh_event_timing_prepare_000054c0(&timing, components, heap, &original) && original);
    gh_event_component_view env;
    CHECK(!gh_event_component_at(components, 0, &env));
    put_word(env.bytes + 0x10, 3);
    gh_event_cut_timing *rows = timing.allocation.pointer;
    rows[2].kind = 4;
    rows[3].kind = 2;
    CHECK(!gh_scene_message_update_with_timing_002aefa8(&ui, &work, &timing, &frontier) && !frontier);
    CHECK(rows[2].kind == 4 && rows[3].kind == 0 && rows[3].next_cut == 4);
    CHECK(!ui.sources[0].confirm_pending && ui.sources[0].cursor_8c == 4);
    CHECK(!gh_event_timing_abort(&timing));
    CHECK(!gh_scene_message_update_002aefa8(&ui, &work, &frontier) && !frontier);
    CHECK(ui.active_head == 0 && block->payload[0] == 6 && ui.sources[0].cursor_8c == 4);
    CHECK(!gh_scene_message_render_002af028(&ui, &work, &fonts, &display, palette,
        capture_glyph, &draw, &frontier) && !frontier && draw.calls == 2);
    for (unsigned tick = 1; tick <= 6; ++tick) {
        CHECK(!gh_scene_message_update_002aefa8(&ui, &work, &frontier) && !frontier);
        CHECK(block->payload[0x10 - 0xc] == tick && !(block->payload[0x14 - 0xc] & 0x10));
        CHECK(ui.active_head == (tick < 6 ? 0 : -1));
        CHECK(!gh_scene_message_render_002af028(&ui, &work, &fonts, &display, palette,
            capture_glyph, &draw, &frontier) && !frontier && draw.calls == 2);
    }
    CHECK(ui.free_head == 0 && !ui.sources[0].bound && !block->flags && ui.blocks[1].previous == 0);
    CHECK(!gh_event_message_quit_000081b0(&message, &frontier, &relative));
    CHECK(!frontier && !relative && ui.active_head == -1 && ui.free_head == 0);
    CHECK(!gh_event_message_init_00008100(&message, &prefix, &config, &ui, 0, UINT16_MAX,
        gh_scene_event_message_create_002aeb68, &work, &frontier, &relative));
    CHECK(!frontier && ui.active_head == -1 && ui.generation_bd8 == 2);

    uint16_t id = 0x1234;
    CHECK(!gh_scene_message_create_002aeb68(&ui, &work, 0x1000, &id, &frontier) && id == 3);
    memcpy(expected, block->payload, sizeof(expected));
    id = 0x1234;
    CHECK(gh_scene_message_create_002aeb68(&ui, &work, 0x1001, &id, &frontier) == GH_SCENE_UI_BOUNDS);
    CHECK(frontier == 0x2aead0 && id == 0x1234 && ui.active_head == 0 && ui.free_head == 1);
    CHECK(!memcmp(block->payload, expected, sizeof(expected)));

    ui.generation_bd8 = 0xfffe;
    CHECK(!gh_scene_message_create_002aeb68(&ui, &work, 0x1000, &id, &frontier));
    CHECK(!frontier && id == 0 && ui.active_head == 1 && ui.free_head == 2);
    CHECK(ui.blocks[1].next == 0 && ui.blocks[0].previous == 1 && ui.blocks[0].payload[0] == 6);
    CHECK((ui.blocks[0].payload[0x14 - 0x0c] & 0x40) && ui.sources[0].bound && ui.sources[1].bound);
    for (unsigned i = 2; i < 16; ++i) {
        CHECK(!gh_scene_message_create_002aeb68(&ui, &work, 0x1000, &id, &frontier));
        CHECK(id == i - 1 && ui.active_head == (int32_t)i);
    }
    CHECK(ui.free_head == -1);
    CHECK(!gh_scene_message_create_002aeb68(&ui, &work, 0x1000, &id, &frontier));
    CHECK(!frontier && id == UINT16_MAX && ui.active_head == 15 && ui.blocks[15].payload[0] == 6);
    int found;
    CHECK(!gh_scene_message_delete_002aebf8(&ui, UINT16_MAX, &found, &frontier) && !found);
    gh_event_message_play early_quit = message;
    early_quit.work_id = ui.blocks[7].flags;
    CHECK(!gh_event_message_quit_000081b0(&early_quit, &frontier, &relative));
    CHECK(!frontier && !relative && ui.active_head == 15 && ui.free_head == 7);
    CHECK(ui.blocks[8].next == 6 && ui.blocks[6].previous == 8 &&
        !ui.sources[7].bound && ui.sources[6].bound && ui.sources[8].bound);
    CHECK(!gh_event_message_quit_000081b0(&early_quit, &frontier, &relative) && !frontier);
    CHECK(ui.free_head == 7 && ui.blocks[7].next == -1);
    CHECK(!gh_scene_message_initialize_002aea18(&ui, &menu, &room, work.language));
    for (unsigned i = 0; i < 16; ++i) CHECK(!ui.sources[i].bound && !ui.sources[i].primary.bytes);

    /* Read every English line used by a native R001 talk volume. Walk the
     * original page breaks and check that the final confirmation closes it. */
    {
      size_t length;
      uint8_t *data = load(disc, "st0/r001.dat", &length);
      gh_bundle lobby;
      CHECK(!gh_bundle_open(data, length, &lobby));
      gh_boot_work lobby_work = {.room = 1, .language = 1};
      gh_game_scene_ui messages = {0};
      gh_menu_state lobby_menu = menu;
      lobby_menu.timer = 30;
      CHECK(!gh_scene_font_bind_002a4c38(&fonts, &lobby, 1));
      CHECK(!gh_scene_message_initialize_002aea18(&messages, &lobby_menu, &lobby, 1));
      unsigned tested = 0;
      for (uint16_t line = 0x1002; line <= 0x101a; line++) {
        if (line == 0x1003 || line == 0x1004)
          continue;
        uint16_t window;
        CHECK(!gh_scene_message_create_002aeb68(&messages, &lobby_work, line, &window, &frontier));
        CHECK(!frontier && window != UINT16_MAX && messages.active_head >= 0);
        const unsigned slot = (unsigned)messages.active_head;
        const gh_scene_message_sources *src = messages.sources + slot;
        CHECK(gh_r001_talk_message_row(&messages, src, &lobby_work, line));
        gh_scene_message_sources shifted = *src;
        ++shifted.primary.bytes;
        --shifted.primary.size;
        CHECK(!gh_r001_talk_message_row(&messages, &shifted, &lobby_work, line));
        CHECK(!gh_r001_talk_message_row(&messages, src, &lobby_work, 0x1003));
        size_t pages = 0, confirms = 0, origin = 0, visible = 0;
        for (size_t off = 0; off + 1 < src->primary.size; off += 2) {
          const unsigned code = src->primary.bytes[off] | (unsigned)src->primary.bytes[off + 1] << 8;
          if (code == 0xa301)
            ++pages;
          if (code == 0x8001)
            break;
        }
        CHECK(pages > 0);
        for (unsigned tick = 0; tick < 960 && messages.active_head >= 0; ++tick) {
          CHECK((unsigned)messages.active_head == slot);
          int wait = messages.blocks[slot].payload[0] == 3;
          if (wait)
            ++confirms;
          put_word((uint8_t *)&lobby_work + 0x178, wait ? 0x10 : 0);
          CHECK(!gh_scene_message_update_002aefa8(&messages, &lobby_work, &frontier) && !frontier);
          if (messages.active_head < 0)
            break;
          if (origin != src->cursor_7c) {
            CHECK(visible && src->cursor_7c > origin);
            origin = src->cursor_7c;
            visible = 0;
          }
          draw.last_batch = 0;
          CHECK(!gh_scene_message_render_002af028(&messages, &lobby_work, &fonts, &display, palette,
                                                  capture_glyph, &draw, &frontier) &&
                !frontier);
          if (draw.last_batch > visible)
            visible = draw.last_batch;
        }
        CHECK(visible && messages.active_head < 0 && confirms == pages);
        put_word((uint8_t *)&lobby_work + 0x178, 0);
        ++tested;
      }
      CHECK(tested == 23);
      free(data);
    }
    size_t arena_size;
    uint8_t *arena_data = load(disc, "st1/r103.dat", &arena_size);
    gh_bundle arena;
    CHECK(!gh_bundle_open(arena_data, arena_size, &arena));
    gh_boot_work arena_work = {.room = 0x103, .language = 1};
    gh_game_scene_ui arena_ui = {0};
    gh_menu_state arena_menu = menu;
    arena_menu.timer = 30;
    CHECK(!gh_scene_font_bind_002a4c38(&fonts, &arena, arena_work.language));
    CHECK(!gh_scene_message_initialize_002aea18(&arena_ui, &arena_menu, &arena, arena_work.language));
    for (uint16_t index = 0; index < 2; ++index) {
        const uint16_t message_id = (uint16_t)(0x1000 + index);
        uint16_t work_id;
        CHECK(!gh_scene_message_create_002aeb68(&arena_ui, &arena_work, message_id, &work_id, &frontier));
        CHECK(work_id != UINT16_MAX && !frontier);
        size_t maximum[2] = {0};
        unsigned confirms = 0;
        for (unsigned tick = 0; tick < 240 && arena_ui.active_head >= 0; ++tick) {
            const unsigned slot = (unsigned)arena_ui.active_head;
            const int waiting = arena_ui.blocks[slot].payload[0] == 3;
            put_word((uint8_t *)&arena_work + 0x178, waiting ? 0x10 : 0);
            confirms += (unsigned)waiting;
            CHECK(!gh_scene_message_update_002aefa8(&arena_ui, &arena_work, &frontier));
            CHECK(!frontier);
            if (arena_ui.active_head < 0) break;
            const size_t origin = arena_ui.sources[slot].cursor_7c;
            CHECK(origin == 0 || (index == 1 && origin == 94));
            draw.last_batch = 0;
            CHECK(!gh_scene_message_render_002af028(&arena_ui, &arena_work, &fonts, &display,
                palette, capture_glyph, &draw, &frontier) && !frontier);
            if (draw.last_batch > maximum[origin != 0]) maximum[origin != 0] = draw.last_batch;
        }
        CHECK(arena_ui.active_head == -1 && confirms == (unsigned)index + 1 &&
            maximum[0] == 45 && maximum[1] == (index ? 36 : 0));
    }
    static const struct { const char *path; uint16_t room; unsigned maximum; } gates[]={
        {"st2/r200.dat",0x200,52},{"st2/r204.dat",0x204,40},{"st2/r205.dat",0x205,52},
        {"st3/r300.dat",0x300,12},{"st3/r303.dat",0x303,12},{"st3/r304.dat",0x304,12}
    };
    for(unsigned site=0;site<sizeof(gates)/sizeof(gates[0]);site++){
        size_t road_size;
        uint8_t *road_data = load(disc, gates[site].path, &road_size);
        gh_bundle road;
        CHECK(!gh_bundle_open(road_data, road_size, &road));
        gh_boot_work road_work = {.room = gates[site].room, .language = 1};
        gh_game_scene_ui road_ui = {0};
        CHECK(!gh_scene_font_bind_002a4c38(&fonts, &road, road_work.language));
        CHECK(!gh_scene_message_initialize_002aea18(&road_ui, &arena_menu, &road, road_work.language));
        for (uint16_t message_id = 0x1000; message_id <= (site?0x1001:0x1003); ++message_id) {
            uint16_t work_id;
            CHECK(!gh_scene_message_create_002aeb68(&road_ui, &road_work, message_id, &work_id, &frontier));
            CHECK(work_id != UINT16_MAX && !frontier);
            size_t maximum = 0;
            unsigned waiting_ticks = 0;
            for (unsigned tick = 0; tick < 240 && road_ui.active_head >= 0; ++tick) {
                const unsigned slot = (unsigned)road_ui.active_head;
                const int waiting = road_ui.blocks[slot].payload[0] == 3;
                if (waiting) ++waiting_ticks;
                put_word((uint8_t *)&road_work + 0x178, waiting && waiting_ticks == 4 ? 0x10 : 0);
                CHECK(!gh_scene_message_update_002aefa8(&road_ui, &road_work, &frontier) && !frontier);
                if (road_ui.active_head < 0) break;
                CHECK(road_ui.sources[slot].cursor_7c == 0);
                draw.last_batch = 0;
                CHECK(!gh_scene_message_render_002af028(&road_ui, &road_work, &fonts, &display,
                    palette, capture_glyph, &draw, &frontier) && !frontier);
                if (draw.last_batch > maximum) maximum = draw.last_batch;
            }
            CHECK(road_ui.active_head == -1 && waiting_ticks == 4);
            CHECK(maximum == (size_t)((message_id & 1) ? 25 : message_id == 0x1002 ? 54 : gates[site].maximum));
        }
        free(road_data);
    }
    puts("PASS R200, R204, R205, R300, R303 and R304 locked and unlocked gates, room text and confirmation");
    free(arena_data);
    free(lang_data);
    free(room_data);
    CHECK(!gh_game_event_resource_abort(&resource));
    CHECK(!gh_game_event_module_abort(&module));
    CHECK(!gh_heap_used(heap) && !gh_heap_destroy(heap));
    gh_disc_close(disc);
    free(elf);
    printf("PASS actual EV01 Message 1000 glyph %u and shadow packets (%u/%u alpha-covered CPU samples), A301 timing, 8001 six-tick recycle\n",
        first, normal_hits, shadow_hits);
    return 0;
}
