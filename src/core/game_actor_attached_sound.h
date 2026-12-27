#ifndef GH_GAME_ACTOR_ATTACHED_SOUND_H
#define GH_GAME_ACTOR_ATTACHED_SOUND_H
#include "game_actor_motion.h"
#include "sound_scene.h"
#ifdef __cplusplus
extern "C" {
#endif
/* One adapter, borrows SAME cSnd/controller/scene/voicepool/work/MT. No second
 * voicepool, sample registry or RNG. Keep thisowner untilvoicesEOS/abort. */
typedef struct {gh_se_voice_engine *voices;gh_sound_control *control;gh_sound_scene *scene;const gh_boot_work *work;gh_game_mt *random;} gh_actor_attached_sound_bindings;
typedef struct {gh_actor_attached_sound_bindings b;uint32_t frontier;int detail;uint8_t bound;struct gh_game_scene_tables *scene_tables;} gh_actor_attached_sound;
/* Resolve the original scene's reverb switch at a single sound source. */
gh_voice_status gh_actor_sound_reverb_002cae10(gh_bundle_entry *,const float position[3],uint8_t *reverb);
/* Borrow the same room actor/scroll table owner until abort. */
gh_voice_status gh_actor_attached_sound_bind_scene_tables(gh_actor_attached_sound *,struct gh_game_scene_tables *);
gh_voice_status gh_actor_attached_sound_bind(gh_actor_attached_sound *,const gh_actor_attached_sound_bindings *);
/* Directrealprovider for motion.bindings.sound. Completes EEvoice construction
 * andownedPCM pendingqueue, actualoutput startsat ordinarySEupdate. */
gh_actor_motion_status gh_actor_attached_sound_r801_positioned(void *,const gh_actor_model *,int16_t,const float [4],uint32_t *,uint32_t *);
gh_actor_motion_status gh_actor_attached_sound_slot2_positioned(void *,const void *,gh_se_positioned_authorize,
 int16_t,const float [4],uint32_t *,uint32_t *);
gh_actor_motion_status gh_actor_attached_sound_dograce_positioned(void *, const void *,
                                                                  gh_se_positioned_authorize, int16_t,
                                                                  const float[4], uint32_t *, uint32_t *);
gh_actor_motion_status gh_actor_attached_sound_dograce_result_positioned(void *, const void *,
                                                                         gh_se_positioned_authorize,
                                                                         int16_t, const float[4],
                                                                         uint32_t *, uint32_t *);
gh_actor_motion_status gh_actor_attached_sound_r301_cannon_positioned(void *,const void *,gh_se_positioned_authorize,
 int16_t,const float [4],uint32_t *,uint32_t *);
gh_actor_motion_status gh_actor_attached_sound_motion(void *,const gh_motion_sound_request *,uint32_t *original_handle,uint32_t *frontier);
struct gh_scene_meshes;
gh_actor_motion_status gh_actor_attached_sound_r407_shutter(void *,const struct gh_scene_meshes *,uint32_t,const void *,uint32_t *,uint32_t *);
/* Hostshutdown/cancel only; call BEFORE anymodel/resource/pools release.
 * Stopsownednativevoices/cancelsreservations, notanoriginalroomcleanupack. */
gh_voice_status gh_actor_attached_sound_abort(gh_actor_attached_sound *);
/* A suspended consumer may cancel its own request without stopping other
 * requests/playing voices on this shared sound provider. */
gh_voice_status gh_actor_attached_sound_cancel_request(gh_actor_attached_sound *,const gh_motion_sound_request *);
#ifdef __cplusplus
}
#endif
#endif
