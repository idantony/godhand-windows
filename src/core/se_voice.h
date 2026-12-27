#ifndef GODHAND_CORE_SE_VOICE_H
#define GODHAND_CORE_SE_VOICE_H
#include "../platform/audio_startup.h"
#include "../platform/audio_events.h"
#include "../platform/audio_effect_config.h"
#include "game_init.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct gh_se_voice_engine gh_se_voice_engine;
/* Borrow one live initialized effect owner until engine destruction. Same
 * pointer rebinding is idempotent; replacing/unbinding the owner is rejected.
 * Publication at the driver's 375414 boundary does not implement wet DSP. */
gh_voice_status gh_se_voice_bind_effect_config(gh_se_voice_engine *,gh_audio_effect_config *);
/* Optional once-only native sound SDK table/RNG setup, before any live voices.
 * Reads user's libsd through SAME disc, no executable module loading. */
gh_voice_status gh_se_voice_bind_pitch_reference(gh_se_voice_engine *,gh_disc *);
gh_voice_status gh_se_voice_pitch_state(const gh_se_voice_engine *,uint16_t *state);
/* Origin rank change sounds 0:35/38 use the canonical EE random stream. */
gh_voice_status gh_se_voice_request_rank_origin(gh_se_voice_engine *,unsigned program,gh_game_mt *,uint32_t *handle);

struct gh_actor_model;
struct gh_game_scene_tables;
struct gh_sound_control;
/* Binds the same boot key, disc and live mixer as the sequence SDK.
 * The actual R100 AFD sequence path remains strict until bound. */
gh_voice_status gh_se_voice_bind_external_adx(gh_se_voice_engine *,gh_disc *,
 const struct gh_sound_control *,const void *boot_elf,size_t boot_elf_bytes);
gh_voice_status gh_se_voice_finish_external_adx(gh_se_voice_engine *);
typedef struct {uint32_t system_flags_5e4,game_flags_5d8,gain64_bits;int32_t debug58c;uint16_t se_level_q8;uint8_t output_mode,reverb;
 uint32_t listener_position_c0[4],listener_matrix_d0[16];int32_t listener_mode110;
 uint32_t *sound_flags_ac,*sound_flags_b0;
 struct gh_game_scene_tables *scene_tables;
 uint32_t gain68_bits;uint8_t gain68_known;} gh_se_attached_environment;
typedef gh_voice_status (*gh_se_attached_probe)(void *,const float position[4],int check_seh,gh_se_attached_environment *,uint32_t *frontier);
typedef int (*gh_se_positioned_authorize)(const void *,int16_t,const float [4]);
gh_voice_status gh_se_voice_request_slot2_002cb968(gh_se_voice_engine *,const void *,gh_se_positioned_authorize,
 int16_t,const float [4],gh_se_attached_probe,void *,uint32_t *);
gh_voice_status gh_se_voice_request_dograce_002cb968(gh_se_voice_engine *, const void *,
                                                     gh_se_positioned_authorize, int16_t, const float[4],
                                                     gh_se_attached_probe, void *, uint32_t *);
gh_voice_status gh_se_voice_request_dograce_result_002cb968(gh_se_voice_engine *, const void *,
                                                            gh_se_positioned_authorize, int16_t,
                                                            const float[4], gh_se_attached_probe, void *,
                                                            gh_game_mt *, uint32_t *);
gh_voice_status gh_se_voice_request_r301_cannon_002cb968(gh_se_voice_engine *,const void *,gh_se_positioned_authorize,
 int16_t,const float [4],gh_se_attached_probe,void *,uint32_t *);
typedef gh_voice_status (*gh_se_attached_random)(void *,uint32_t *word,uint32_t *frontier);
struct gh_scene_meshes;
/* Registered R407 REL364 scroll-root direct SeCall; no skeletal model cast. */
gh_voice_status gh_se_voice_request_r407_shutter_002cba48(gh_se_voice_engine *,const void *owner,const void *key,const struct gh_scene_meshes *,uint32_t,gh_se_attached_probe,void *,gh_se_attached_random,void *,uint32_t *);
gh_voice_status gh_se_voice_detach_scroll_002ce488(gh_se_voice_engine *,const struct gh_scene_meshes *,uint32_t);
typedef enum gh_se_dsp_policy {GH_SE_DSP_NATIVE_LINEAR_REFERENCE=1} gh_se_dsp_policy;
typedef struct gh_se_mix {uint16_t se_level_q8;uint8_t output_mode;uint32_t system_flags;gh_se_dsp_policy dsp_policy;} gh_se_mix;
/* Scalar mixer portion of actual boot settings2C9E78→375630: stereo and
 * SFX90/127 of master127. Does not claim the original global frame/RPC calls. */
gh_voice_status gh_se_mix_boot_defaults_002c9e78(gh_se_mix *,uint32_t system_flags,gh_se_dsp_policy);
typedef struct gh_se_voice_info {uint32_t original_handle,native_voice,sample_slot,frames,rate;uint16_t pitch_q12,adsr1,adsr2,level_q14;int16_t program,bank;uint8_t pending,channel;int16_t stop_current,stop_step;uint16_t stop_count;uint8_t stopping,retiring;
 const struct gh_actor_model *attached_model;int32_t attached_part;float source_position[4];uint8_t attached,position_mode;
 uint16_t distance,azimuth,pan,left_q14,right_q14;} gh_se_voice_info;
/* Narrow real origin MC event path: core bank0 programs2D/15E/15F/160/161 and R020 bank2 programs0/10/11/12, original
 * default args(-1,-1,0,0), stereo/mono and explicit original SFX master level.
 * Caller supplies real registry/device; no emulated device or empty command
 * acknowledgment. Hardware DSP becomes a documented native linear resampler
 * plus fixed-envelope reference model, not SPU2 bit-identical output. */
gh_voice_status gh_se_voice_create(const gh_audio_registry *,gh_audio_output *,
 const gh_se_mix *,gh_se_voice_engine **);
/* Explicit borrowed original cSnd+20 SEH context. NULL/0 means verified absent.
 * Dry R803-5 intros skip the room lookup even with a table. Rebind
 * when canonical scene changes, before issuing its origin event. */
gh_voice_status gh_se_voice_bind_origin_seh(gh_se_voice_engine *,const void *,size_t);
void gh_se_voice_destroy(gh_se_voice_engine *);
/* Allocate first free of original64 EE voices, copy/resolve real descriptor,
 * decode and own PCM, prepend to active list. Original handle0 on pool full.
 * Unsupported data returns exact first_unported; no command is queued. */
gh_voice_status gh_se_voice_request_origin(gh_se_voice_engine *,int16_t bank,int16_t program,
 int16_t arg3,int16_t arg4,uint32_t flags,int32_t delay,uint32_t *original_handle);
/* Original35E landing emits a centered origin cue; require its real pending
 * physics producer at birth, then preserve the independent voice lifetime. */
gh_voice_status gh_se_voice_request_om35e_origin(gh_se_voice_engine *,const struct gh_actor_model *,int16_t program,uint32_t *handle);
/* TS mode 3 starts at the authored source, then updates position and
 * uses the trigger's distance. The borrowed environment stays live until
 * these scene voices have stopped. */
gh_voice_status gh_se_voice_request_r801_002cb968(gh_se_voice_engine *,const struct gh_actor_model *,int16_t,const float [4],gh_se_attached_probe,void *,uint32_t *);
/* R300 REL1668's original fixed-position double-door cue. */
gh_voice_status gh_se_voice_request_r300_door_002cb968(gh_se_voice_engine *,
 const float position[4],const gh_se_attached_environment *,uint32_t *handle);
gh_voice_status gh_se_voice_request_ts_002cb968(gh_se_voice_engine *,int16_t bank,int16_t program,
 const float position[4],const gh_se_attached_environment *,uint32_t *original_handle);
gh_voice_status gh_se_voice_request_r200_impact_002cb968(gh_se_voice_engine *,int16_t bank,
 int16_t program,const float position[4],const gh_se_attached_environment *,uint32_t *handle);
gh_voice_status gh_se_voice_update_ts_002cbf48(gh_se_voice_engine *,uint32_t original_handle,
 const float position[4],uint16_t distance,int *found);
/* Actual2CBA48/2CDD18 actor binding into SAME64EEpool. request_key identifies
 * ONLY an unfinished invocation; completion releaseskey, sameaddressreuse is
 * a NEWoriginalcall. owner/probecontext must live untilabort orallvoicesEOS.
 * Current finite mode0/bootmix/one-shot DSP profile; unknownspatial/flags retain
 * their exactfrontier. MT runs onlyAFTER firstfreeslot andonlyonce percall. */
struct gh_motion_sound_request;
gh_voice_status gh_se_voice_request_attached_sequence(gh_se_voice_engine *,const void *owner,const void *request_key,struct gh_actor_model *,int32_t part_index,int16_t bank,int16_t program,uint32_t flags,int32_t delay,gh_se_attached_probe,void *probe_context,gh_se_attached_random,void *random_context,uint32_t *original_handle,const struct gh_motion_sound_request *);
/* Logical enemy bank1 keeps its registered SEQ origin after the original
 * bank provider resolves it to a loaded dynamic slot. */
struct gh_enemy_se_banks;
gh_voice_status gh_se_voice_request_attached_sequence_resolved(gh_se_voice_engine *,const void *owner,const void *request_key,struct gh_actor_model *,int32_t part_index,int16_t bank,int16_t program,uint32_t flags,int32_t delay,gh_se_attached_probe,void *probe_context,gh_se_attached_random,void *random_context,uint32_t *original_handle,const struct gh_motion_sound_request *,const struct gh_enemy_se_banks *);
gh_voice_status gh_se_voice_request_attached(gh_se_voice_engine *,const void *owner,const void *request_key,struct gh_actor_model *,int32_t part_index,int16_t bank,int16_t program,uint32_t flags,int32_t delay,gh_se_attached_probe,void *probe_context,gh_se_attached_random,void *random_context,uint32_t *original_handle);
/* Actual2CE488 clearsactor/part refs, keepsvoice/PCM; no modeldtor claim. */
gh_voice_status gh_se_voice_detach_actor_002ce488(gh_se_voice_engine *,struct gh_actor_model *);
/* Explicit native shutdown abort (NOT originalDetach/Stop). Dropsonlyowner's
 * reservations/voices, balancesborrow, stopsrealdevice sourceifissued. */
gh_voice_status gh_se_voice_abort_attached_owner(gh_se_voice_engine *,const void *owner);
/* Cancel only the unfinished original request; completed voices remain live. */
gh_voice_status gh_se_voice_abort_attached_request(gh_se_voice_engine *,const void *owner,const void *request_key);
unsigned gh_se_voice_attached_reservations(const gh_se_voice_engine *);
typedef struct {
 uint32_t frontier,flags,actor_dependency;
 int32_t part_index,delay;
 int16_t bank,program;
 uint16_t actor_kind;
 uint8_t during_update,position_mode;
 gh_voice_status status;
 int32_t actor_stamp; /* -1 when the attached owner has no known placement stamp */
 uint8_t combat_profile;
 uint16_t actor_state;
 uint8_t actor_phase,actor_variant,actor_state_known;
} gh_se_attached_failure;
/* Most recent attached request or update with a known original boundary. */
void gh_se_voice_last_attached_failure(const gh_se_voice_engine *,gh_se_attached_failure *);
/* Original active-list (newest first), descriptor-selected channel groups0..4 and15..16, priority/oldest
 * replacement semantics for audited MC/logo records. Starts real
 * XAudio2 voices. Call from original sound update boundary once per frame. */
gh_voice_status gh_se_voice_update(gh_se_voice_engine *);
gh_voice_status gh_se_voice_update_with_sound_flags(gh_se_voice_engine *,uint32_t *flags_ac,uint32_t *flags_b0);
gh_voice_status gh_se_voice_query(const gh_se_voice_engine *,uint32_t handle,gh_se_voice_info *);
/* Borrowed pending mono PCM; invalid after update/destroy. Read-only QA/view. */
gh_voice_status gh_se_voice_pcm_view(const gh_se_voice_engine *,uint32_t handle,const int16_t **,size_t *frames);
/* Actual375050 queues a stop against the same native-bound SDE owner.
 * Shared48-command bound; accepted=0 is original queue-full failure. Commands
 * consume at ordinary update, never at request time. Native busy detection
 * uses real SamplesPlayed; integer ramp matches37D8B8/378020/378070/37CC78.
 * Native source gain replaces SPU volume/keyoff timing, not hardware DSP. */
/* Snd's five-tick immediate stop and its eight-handle next-pass retry. */
gh_voice_status gh_se_voice_stop_actor_002cbba0(gh_se_voice_engine *,uint32_t);
gh_voice_status gh_se_voice_request_stop_00375050(gh_se_voice_engine *,uint32_t original_handle,int16_t ticks,int *accepted);
/* Original2CBC58 matches EE node+08 BANK, not node+0A program. Active
 * voices queue real375050 stops; unissued pending nodes are removed now.
 * Original void ignores queue-full; accepted48-command bound is preserved. */
gh_voice_status gh_se_voice_stop_bank_002cbc58(gh_se_voice_engine *,int16_t bank,int16_t ticks);
gh_voice_status gh_se_voice_stop_linked_for_shutdown(gh_se_voice_engine *);
int gh_se_voice_driver_busy_00375180(const gh_se_voice_engine *);
/* Original ascending bank0..51 stops10 plus pending EE-node removal. */
void gh_se_voice_discard_unsubmitted_bank_002cbe68(gh_se_voice_engine *,int16_t bank);
unsigned gh_se_voice_bank_nodes(const gh_se_voice_engine *,int16_t bank);
/* Bank storage also belongs to attached requests paused before EE list publication. */
int gh_se_voice_bank_in_use(const gh_se_voice_engine *,int16_t bank);
gh_voice_status gh_se_voice_scene_exit_begin(gh_se_voice_engine *);
int gh_se_voice_uses_registry(const gh_se_voice_engine *,const gh_audio_registry *);
unsigned gh_se_voice_active_nodes(const gh_se_voice_engine *);
unsigned gh_se_voice_external_adx_nodes(const gh_se_voice_engine *);
uint32_t gh_se_voice_frontier(const gh_se_voice_engine *);
/* Frontier addresses below100000 refer to user snddrv.irx; larger addresses
 * refer to boot ELF. No guest address is invoked as a host function pointer. */
/* 2CDA48 over all64 EE slots, only after real driver drain.
 * Cancels unpublished reservations and balances borrowed actor references. */
gh_voice_status gh_se_voice_reset_table_002cda48(gh_se_voice_engine *);
/* Read-only precondition for reusing this finished native owner at warm init. */
int gh_se_voice_warm_ready(const gh_se_voice_engine *);
#ifdef __cplusplus
}
#endif
#endif
