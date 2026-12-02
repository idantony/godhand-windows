#ifndef GH_SOUND_SCENE_EXIT_H
#define GH_SOUND_SCENE_EXIT_H
#include "sound_scene.h"
#include "bgm_requests.h"
#include "game_event_audio.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Borrows the SAME live owners, never copies sound lists or controllers. */
typedef struct {gh_sound_scene *scene;gh_bgm_requests *bgm;gh_se_voice_engine *voices;
 uint32_t frontier;int detail;uint8_t begun,final_stage;} gh_sound_scene_exit;
typedef enum {GH_SOUND_EXIT_OK,GH_SOUND_EXIT_ARGUMENT,GH_SOUND_EXIT_BUSY,
 GH_SOUND_EXIT_NATIVE,GH_SOUND_EXIT_UNSUPPORTED} gh_sound_exit_status;
/* Registry-backed native heap close is supported only once all mapped bank
 * allocations are genuinely released. Any residual owned bank is explicit
 * 2CD890 unsupported, never a made-up PS2 parent-block free. */
gh_sound_exit_status gh_sound_scene_exit_bind(gh_sound_scene_exit *,gh_sound_scene *,gh_bgm_requests *,gh_se_voice_engine *);
gh_sound_exit_status gh_sound_scene_exit_begin_002caa00(gh_sound_scene_exit *);
/* 2CA040 through 2CB070. Later driver drain and bank reset have separate owners. */
gh_sound_exit_status gh_sound_shutdown_release_linked(gh_sound_scene_exit *);
gh_sound_exit_status gh_sound_heap_close_002cd780(gh_sound_scene_exit *,uint32_t original_heap);
/* Exact original boolean; no elapsed frames, SE/BGM pumping or forced EOS. */
typedef struct {int bgm_ready;uint32_t se_nodes;} gh_sound_exit_observation;
/* Read-only observation of the same live conditions; does not pump audio. */
gh_sound_exit_status gh_sound_scene_exit_observe_wait(gh_sound_scene_exit *,int *,gh_sound_exit_observation *);
gh_sound_exit_status gh_sound_scene_exit_wait_002cab58(gh_sound_scene_exit *,int *original_return);
gh_sound_exit_status gh_sound_scene_exit_finalize_002ca910(gh_sound_scene_exit *);
/* 2CA148:64 EE voices,52 logical SE data slots,16 BGM nodes,2 BGM data.
 * Requires completed real driver drain and same canonical event channel.
 * Safe to retry after a partial native cancellation; does not close heaps. */
gh_sound_exit_status gh_sound_shutdown_reset_tables(gh_sound_scene_exit *,gh_event_audio_channel1 *);
/* One original warm invocation. Keep this continuation until its frontier is
 * resolved; completed stages are not replayed on a repeated call. No assets
 * are loaded. The group-0 records are pending until a driver update. */
typedef struct {
 gh_sound_scene_exit *owner;gh_event_audio_channel1 *event;gh_disc *disc;int muted;
 uint8_t stage;uint32_t frontier;int detail;
} gh_sound_warm_start;
gh_sound_exit_status gh_sound_warm_start_002c9f58(gh_sound_warm_start *,gh_sound_scene_exit *,gh_event_audio_channel1 *,gh_disc *,int muted);
/* Original2CA798 resource sequence after a completed warm invocation. Reuses
 * the canonical native engines, preserves gain/mode/serials and never replays
 * cold static initialization. Live bank0/3 borrows, BGM nodes or loaders block
 * before any registry replacement. Partial load errors remain retryable while
 * these owners stay idle; no game completion or provider startup is implied. */
gh_sound_exit_status gh_sound_startup_reload_002ca798(const gh_sound_warm_start *,
 gh_sound_scene_exit *,gh_event_audio_channel1 *,gh_disc *);

#ifdef __cplusplus
}
#endif
#endif
