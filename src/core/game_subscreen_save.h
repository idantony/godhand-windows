#ifndef GH_GAME_SUBSCREEN_SAVE_H
#define GH_GAME_SUBSCREEN_SAVE_H
#include "game_children.h"
#include "game_cockpit.h"
#include "dvd_jobs.h"
#include "game_init.h"
#include "game_title_player.h"
#include "packed_message.h"
#include "screen_fade.h"
#include "game_scene_aux.h"
#ifdef __cplusplus
extern "C" {
#endif
struct gh_game_cockpit;
typedef gh_child_status (*gh_save_map_sound)(void *,uint16_t program,uint32_t *frontier);
typedef struct {
    gh_boot_work *work;
    gh_game_title_player *player;
    gh_game_scene_aux *cursor;
    gh_core_save_view save;
    gh_dvd_jobs *dvd;
    gh_heap *subscreen_heap;
    gh_id_state *manager;
    gh_id_runtime *id_runtime;
    gh_font_state *font;
    gh_packed_message_state *packed;
    const gh_bundle *language;
    gh_screen_fade *fade;
    gh_screen_fade_context fade_context;
    uint16_t map_room,target_room;
    gh_save_map_sound sound;
    void *sound_context;
    struct gh_game_cockpit *cockpit;
    const uint8_t *heat;
    const void *boot_elf;
    size_t boot_elf_bytes;
    struct gh_stage_case1 *stage;
    /* 61A990 and 61A994. The scene retains both clocks. */
    const uint32_t *world_ticks, *stage_ticks;
    /* 3C2F84 -> 5FEB00 + 14 selects the room used by the pause map. */
    const uint8_t *scenario_room_override;
} gh_save_map_bindings;
gh_child_status gh_game_children_bound_move_001601d8(gh_game_children *,const gh_save_map_bindings *,
    gh_child_cover_submit,void *context,uint32_t *frontier);
gh_child_status gh_game_children_pause_dispose(gh_game_children *);
/* ID renderer caches borrowed images by address. A replacement can reuse it. */
uint32_t gh_game_children_picture_generation(const gh_game_children *);
typedef struct {
    gh_id_base *base;
    uint16_t chapter_message,selected,target,exit_kind;
    uint8_t variant,active,visible,resource_pending_or_owned;
} gh_save_map_view;
/* Child3's original 002AAC28 IDBase Trans. The chapter is cMenu+BEE. */
typedef gh_child_status (*gh_save_map_trans_submit)(void *,gh_id_base *,
    uint16_t chapter_message,uint32_t *frontier);
gh_child_status gh_game_children_draw_with_menus_00160b90(gh_game_children *,
    const gh_boot_work *, gh_render_draw_env *, gh_child_cover_submit, gh_save_map_trans_submit,
    const gh_cockpit_frame_callbacks *pause, void *context, uint32_t *frontier);
gh_child_status gh_game_children_draw_with_save_map_00160b90(const gh_game_children *,
    const gh_boot_work *,gh_render_draw_env *,gh_child_cover_submit,
    gh_save_map_trans_submit,void *context,uint32_t *frontier);
/* Original163C58's texture quads use the same 15BCF0 packet as the radar. */
gh_child_status gh_game_children_save_map_route_quads(const gh_game_children *,
    const gh_id_state *,gh_cockpit_radar_quad quads[2],size_t *count,uint32_t *frontier);
/* Child3 selected by Results (variant 1) and the ordinary Door (variant 2). */
/* Shared original open prefix for the current kind0 pause/kind3 SaveMap
 * callers. Success publishes the original manager state, not a ready menu. */
gh_child_status gh_game_children_open_00160020(gh_game_children *,gh_boot_work *,
 gh_game_title_player *,unsigned kind,uint8_t selection,uint8_t argument,
 int *started,uint32_t *frontier);

/* Pause164F30's DVD resource/bank4 phase only. On ready, the caller must
 * continue the original child wrappers/packed text at164FBC; no Move or
 * manager state is acknowledged here. Uses the existing shared bindings. */
gh_child_status gh_game_children_pause_resource_00161500(gh_game_children *, const gh_save_map_bindings *,
                                                         int *ready, uint32_t *frontier);
/* A pending DVD read returns OK. Keep state 2 until the first Move returns. */
gh_child_status gh_game_children_pause_init_00164f30(gh_game_children *, const gh_save_map_bindings *,
                                                     uint32_t *frontier);

gh_child_status gh_game_children_save_map_open_variant_00160020(gh_game_children *,
    const gh_save_map_bindings *,unsigned variant,int *started,uint32_t *frontier);
/* Actual Door SubScrOn(3,2,0x11), sharing the nine-child owner. */
gh_child_status gh_game_children_save_map_open_00160020(gh_game_children *,const gh_save_map_bindings *,int *started,uint32_t *frontier);
/* Actual 1601D8 states for the ordinary Door map and mode0 save handoff.
 * Call on ordinary scene visits. The outer scene pumps DVD and Fade. */
gh_child_status gh_game_children_save_map_move_001601d8(gh_game_children *,const gh_save_map_bindings *,uint32_t *frontier);
/* Original manager Quit and borrowed map release for an active Door screen. */
gh_child_status gh_game_children_save_map_quit_0015ff10(gh_game_children *,const gh_save_map_bindings *,uint32_t *frontier);
gh_child_status gh_game_children_save_map_room(const gh_game_children *,uint16_t *room);
gh_child_status gh_game_children_save_map_view(const gh_game_children *,gh_save_map_view *);
#ifdef __cplusplus
}
#endif
#endif
