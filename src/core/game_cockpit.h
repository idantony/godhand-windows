#ifndef GH_GAME_COCKPIT_H
#define GH_GAME_COCKPIT_H
#include "id_jobs.h"
#include "game_init.h"
#include "cockpit_fan.h"
#include "game_title_player.h"
#include "game_camera.h"
#include "game_room_state.h"
#include "dvd_jobs.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct gh_game_cockpit gh_game_cockpit;
typedef struct {uint32_t offset,kind,vtable,method;int initialized;} gh_cockpit_widget;
/* Cold native141678 constructor. ID runtime, immutable language bundle and RNG
 * outlive this owner. Raw fields expose scalar bytes and diagnostic vtable IDs;
 * pointer fields use typed accessors and are never guest host-pointer casts. */
gh_id_error gh_game_cockpit_create(gh_id_runtime *,const gh_id_state *,gh_game_mt *,gh_game_cockpit **);
/* Actual140C88 initialization, no draw/output success implied. On a callee
 * frontier earlier mutations and owned ID runs remain inspectable. */
/* Native ownership adaptation immediately before original2ACC70 on Main
 * reentry. Requires only this Cockpit's completed static ID runs, no dynamic
 * resource loads or foreign owners. Preserves object/ELF function statics;
 * retires ID views, then permits the real140C88 initialization again. */
gh_id_error gh_game_cockpit_stage_reset_ready(const gh_game_cockpit *,const gh_id_runtime *,const gh_id_state *);
gh_id_error gh_game_cockpit_prepare_stage_reset(gh_game_cockpit *,gh_id_runtime *,const gh_id_state *);
gh_id_error gh_game_cockpit_initialize_00140c88(gh_game_cockpit *,gh_core_save_view);
/* Actual140DE0 once-per-room reset, same registered11widgets in17slots.
 * Borrows canonicalHeat; firstboot Work5F4 playergetter mustbeNULL (typed
 * nonNULLplayer binding remainsunsupported), never creates newbases.
 * Currentlyfirstboot gauge-limit profile is actualELF3BD70C=95. */
gh_id_error gh_game_cockpit_room_reset_00140de0(gh_game_cockpit *,gh_core_save_view,const gh_boot_work *,const uint8_t heat[0x18]);
/* Actual141628 roomQuit only, preservingglobal405 IDruns/SystemMenu. Six
 * concrete widget methods; dynamic2220 release still needs its real owner. */
/* Original standalone Heat bar Init invoked by the loaded-game map. */
gh_id_error gh_game_cockpit_load_map_heat_001434a8(gh_game_cockpit *,gh_core_save_view,const uint8_t heat[0x18]);
gh_id_error gh_game_cockpit_room_quit_00141628(gh_game_cockpit *,gh_core_save_view,const uint8_t heat[0x18]);
gh_id_error gh_game_cockpit_destroy(gh_game_cockpit *);
/* Original cCockItem::LoadTicket, binding the room-owned IDD to resource 19. */
gh_id_error gh_game_cockpit_load_ticket_0013e418(gh_game_cockpit *,gh_id_state *,
 gh_dvd_jobs *,gh_heap *room_heap,int32_t language);
/* REL1D48 uses the original ticket-presentation byte at Cockpit+1A14. */
gh_id_error gh_game_cockpit_set_ticket_visible(gh_game_cockpit *,int visible);
/* R000 REL1A88..1AA0 writes its signed-half casino balance to CockItem+100. */
gh_id_error gh_game_cockpit_set_casino_ticket_count(gh_game_cockpit *,int32_t count);
/* Host shutdown after cancelling the Scenario fibers, before the ID-pool watermark check. */
gh_id_error gh_game_cockpit_abort_ticket(gh_game_cockpit *);
/* Original R103 stage-1 arena HUD data. The room initially keeps it disabled. */
gh_id_error gh_game_cockpit_register_r104_boss(gh_game_cockpit *,const gh_boot_work *,const gh_title_player_view *);
gh_id_error gh_game_cockpit_register_boss_00206fc0(gh_game_cockpit *,const gh_boot_work *,const gh_title_player_view *);
void gh_game_cockpit_hide_single_boss(gh_game_cockpit *);
void gh_game_cockpit_forget_r104_boss(gh_game_cockpit *,const gh_title_player_view *);
gh_id_error gh_game_cockpit_load_boss_0013c818(gh_game_cockpit *,gh_id_state *,gh_dvd_jobs *,gh_heap *);
gh_id_error gh_game_cockpit_load_last_boss_0013e7e8(gh_game_cockpit *,gh_id_state *,gh_dvd_jobs *,gh_heap *);
gh_id_error gh_game_cockpit_on_scroll_00146978(gh_game_cockpit *,uint16_t message,uint16_t kind);
gh_id_error gh_game_cockpit_abort_boss(gh_game_cockpit *);
gh_id_error gh_game_cockpit_load_middle_boss_0013f330(gh_game_cockpit *,gh_id_state *,gh_dvd_jobs *,gh_heap *);
gh_id_error gh_game_cockpit_show_middle_boss(gh_game_cockpit *);
gh_id_error gh_game_cockpit_hide_middle_boss(gh_game_cockpit *);
gh_id_error gh_game_cockpit_register_middle_boss_0013f558(gh_game_cockpit *,const gh_boot_work *,const gh_title_player_view *);
void gh_game_cockpit_forget_middle_boss(gh_game_cockpit *,const gh_title_player_view *);
gh_id_error gh_game_cockpit_abort_middle_boss(gh_game_cockpit *);

gh_id_error gh_game_cockpit_base(gh_game_cockpit *,uint32_t original_offset,gh_id_base **);
gh_id_error gh_game_cockpit_widget_at(const gh_game_cockpit *,unsigned,gh_cockpit_widget *);
gh_id_error gh_game_cockpit_entry_at(const gh_game_cockpit *,uint32_t original_pointer_field,gh_id_entry **);
/* Original money widget143A90: only a present canonical +94 entry clears the queued gains. */
gh_id_error gh_game_cockpit_refresh_money_00143a90(gh_game_cockpit *,gh_core_save_view,const gh_boot_work *);
const uint8_t *gh_game_cockpit_fields(const gh_game_cockpit *,size_t *);
uint32_t gh_game_cockpit_frontier(const gh_game_cockpit *);
int gh_game_cockpit_ready(const gh_game_cockpit *);
/* Canonicalscalarborrow for actual1F75B0, not a mutablewholeclasscast. */
uint8_t *gh_game_cockpit_action_flags_1414(gh_game_cockpit *);
/* Same global3BD6E8 widget1AE0+1C0; actual108AB0 tail writes this byte. */
uint8_t *gh_game_cockpit_auxiliary_flags_1ca0(gh_game_cockpit *);
/* Same SystemMenu widget atCockpit+3A0: typed Base and original+90..BF
 * scalar-only span. No guest/native pointer fields are exposed as bytes. */
typedef struct {gh_id_base *base;uint8_t *scalars90;size_t size;} gh_cockpit_system_menu_view;
gh_id_error gh_game_cockpit_get_system_menu(gh_game_cockpit *,gh_cockpit_system_menu_view *);
/* Original tutorial at SAME Cockpit+1A20. Native presence replaces its B0
 * guest pointer; actual resource storage stays owned by tutorial consumer.
 * begin registers its run in this Cockpit's existing owned[] list, finish
 * writes the original seven typed refs and scalar/entry fields. */
typedef struct {gh_id_base *base;const gh_id_state *manager;uint32_t read_id;uint16_t current_message;
 uint8_t data_present,state_b8;} gh_cockpit_tutorial_view;
gh_id_error gh_game_cockpit_get_tutorial(gh_game_cockpit *,gh_cockpit_tutorial_view *);
gh_id_error gh_game_cockpit_tutorial_select_001471a8(gh_game_cockpit *,uint16_t message);
gh_id_error gh_game_cockpit_tutorial_request_close(gh_game_cockpit *);
gh_id_error gh_game_cockpit_tutorial_move_001471f0(gh_game_cockpit *);
gh_id_error gh_game_cockpit_tutorial_mark_resource(gh_game_cockpit *,uint32_t read_id);
gh_id_error gh_game_cockpit_tutorial_begin_base(gh_game_cockpit *);
gh_id_error gh_game_cockpit_tutorial_finish_00147028(gh_game_cockpit *);
/* Native borrowed-view teardown before freeing the resource/ID compaction.
 * Not a claim that original147188 freed its ID run (it only clears B0/AC/B8).
 * Requires Main/consumers cancelled, exactly as other source-view releases. */
gh_id_error gh_game_cockpit_tutorial_detach(gh_game_cockpit *);
typedef gh_id_error (*gh_cockpit_resolve_actor)(void *,uint32_t handle,gh_title_player_view *,uint32_t *frontier);
typedef struct {gh_game_init_state *init;const gh_title_player_view *player;
 const gh_room_pools *pools;const gh_game_pl_camera *camera;
 gh_cockpit_resolve_actor resolve_handle;void *context;uint8_t player_known;
 const gh_room_state *room;} gh_cockpit_gameplay_bindings;
/* SAME original GetPlayer/actor registry sources, no copied HP/profile.
 * Explicit knownNULL is distinct from unresolved publisher. */
gh_id_error gh_game_cockpit_bind_gameplay(gh_game_cockpit *,const gh_cockpit_gameplay_bindings *);
/* Actual frame consumers, same explicit nativebinary32/seed0 reference policy
 * as room reset, not EE/VU bit identity. Successful IDTrans callback must queue/execute real
 * entries, never acknowledge unknown consumers. Pointer stays owned here. */
typedef struct {
 gh_id_view texture;
 float xy[4],uv[4];
 uint32_t rgba;
} gh_cockpit_radar_quad;
typedef struct {
 void *context;
 gh_id_error (*trans)(void *,gh_id_base *,uint32_t *frontier);
 gh_id_error (*set_draw_order)(void *,uint32_t bank,uint32_t depth,uint32_t *frontier);
 gh_id_post_message post;void *post_context;
 gh_core_save_view save;
 gh_id_error (*fan)(void *,const gh_cockpit_fan *,uint32_t *frontier);
 gh_id_error (*radar)(void *,const gh_cockpit_radar_quad *,uint32_t *frontier);
 const uint8_t *scenario_mode14;
 gh_id_error (*game_over_sound)(void *,unsigned,uint32_t *frontier);
 gh_id_error (*game_over_fade)(void *,uint32_t *frontier);
 gh_id_error (*game_over_timeout)(void *,uint32_t *frontier);
 gh_id_error (*game_over_retry)(void *,uint32_t *frontier);
  gh_id_error (*game_over_return_title)(void *,uint32_t *frontier);
 gh_id_error (*rank_sound)(void *,unsigned program,uint32_t *frontier);
 gh_menu_state *menu; /* canonical cMessage owner used by scroll146C38 */
} gh_cockpit_frame_callbacks;
/* Loads original radar curves and mutable globals3BD6EC..F4/466440..447
 * from file-backed or zero-filled PT_LOAD. These persist across room reset. */
gh_id_error gh_game_cockpit_bind_frame_elf(gh_game_cockpit *,const void *,size_t);
/* Actual142060 finite binary32 reference for live Heat ratios, smoothing,
 * release alpha and the canonical readiness store. Stable level0..2.
 * Depleted upgrades, level changes and nonempty HUD SFX remain strict. */
gh_id_error gh_game_cockpit_heat_move_00142060(gh_game_cockpit *,const gh_boot_work *,const gh_cockpit_frame_callbacks *);
gh_id_error gh_game_cockpit_scroll_move_00146a18(gh_game_cockpit *,const gh_cockpit_frame_callbacks *);

gh_id_error gh_game_cockpit_move_00140e58(gh_game_cockpit *,const gh_boot_work *,const gh_cockpit_frame_callbacks *);
gh_id_error gh_game_cockpit_trans_001410a8(gh_game_cockpit *,const gh_boot_work *,const gh_cockpit_frame_callbacks *);
/* Borrowed SAME original1414..1467 fields for actual1F75B0/1F7680.
 * Byte pointers avoid inventing pointer-bearing guest layout/alignment. */
typedef struct {uint8_t *flags,*icon,*screen_x,*screen_y,*message;const void *identity;} gh_cockpit_action_view;
gh_id_error gh_game_cockpit_roulette_start_00144fd8(gh_game_cockpit *,const gh_bundle *,
 const int32_t *,const uint16_t *,const uint8_t *,unsigned,uint16_t);
int gh_game_cockpit_roulette_result_001451e0(const gh_game_cockpit *);
void gh_game_cockpit_roulette_flag(gh_game_cockpit *,uint32_t);
uint16_t gh_game_cockpit_roulette_counter(const gh_game_cockpit *);
gh_id_error gh_game_cockpit_action_view_001f7680(gh_game_cockpit *,gh_cockpit_action_view *);
#ifdef __cplusplus
}
#endif
#endif
