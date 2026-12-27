#include "game_actor_motion_r200_em29_368.h"
#include "game_actor_motion_r200_em1a_square.h"
#include "game_actor_motion_r303_em78_wait.h"
#include "game_actor_motion_r101_md3_square_death.h"
#include "game_enemy_r101_md3_square_death.h"
#include "game_enemy_placement_flags.h"
/* Recovered MC origin SE slice; upstream eaae18d0dfab1f9a0df276ae5ca1581ad326faf3
 * MIT LICENSE.upstream. Actual ELF and user's snddrv.irx evidence:
 * analysis/se-voice-semantics.json. Native DSP adaptation is explicit. */
#include "se_voice.h"
#include "game_actor_attached_sound.h"
#include "game_enemy_r402_short_grab.h"
#include "game_player_heat.h"
#include "sound_control.h"
#include "../assets/adx.h"
#include "game_actor_model.h"
#include "game_actor_motion.h"
#include "game_actor_motion_r403_em06.h"
#include "game_enemy_r203_em08_wait.h"
#include "game_enemy_r204_3b7_movement.h"
#include "game_player_r204_3b7_take.h"
#include "game_actor_motion_em60_heavy22.h"
#include "game_actor_motion_r203_shield_hold.h"
#include "game_actor_motion_md1_recoil.h"
#include "game_actor_motion_r104_wall.h"
#include "game_actor_motion_r200_grab.h"
#include "game_actor_motion_r200_at07_goto.h"
#include "game_actor_motion_r200_creep05.h"
#include "game_actor_motion_r200_em00_grab.h"
#include "game_actor_motion_r200_square.h"
#include "game_actor_motion_r200_counter.h"
#include "game_actor_motion_r102_take19_wall.h"
#include "game_actor_motion_r501_combat.h"
#include "game_actor_motion_r406_ranged.h"
#include "game_actor_motion_r806_phase8d.h"
#include "game_actor_motion_r806_combo16.h"
#include "game_actor_motion_r806_melee.h"
#include "game_actor_motion_r806_counter70.h"
#include "game_actor_motion_late_take.h"
#include "game_actor_motion_r202_escort.h"
#include "game_actor_motion_r202_escort29.h"
#include "game_actor_motion_r202_escort11.h"
#include "game_actor_motion_r202_melee.h"
#include "game_actor_motion_r202_charge.h"
#include "game_actor_motion_r202_grab_receiver.h"
#include "game_actor_motion_arena_md2.h"
#include "game_actor_motion_arena_boss.h"
#include "game_actor_motion_card_air.h"
#include "game_actor_sequence.h"
#include "game_actor_motion_r700_em0d25.h"
#include "game_player_square_attack.h"
#include "game_actor_motion_step.h"
#include "game_actor_motion_r803_surviving19_front.h"
#include "game_actor_motion_r701_walk.h"
#include "game_actor_motion_r701_em26.h"
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
#include "game_enemy_r704.h"
#include "game_actor_motion_r703_sidestep.h"
#include "game_enemy_2a2.h"
#include "game_enemy_damage.h"
#include "game_enemy_md2_take.h"
#include "game_effect_create.h"
#include "game_effect_attack.h"
#include "enemy_se_banks.h"
#include "game_actor_motion_r801_wait.h"
#include "game_actor_motion_r801_a29.h"
#include "game_actor_motion_r801_ac.h"
#include "game_actor_motion_r801_a6.h"
#include "game_actor_motion_r801_a3.h"
#include "game_actor_motion_r801_aaab.h"
#include "game_enemy_late_boss.h"
#include "game_enemy_late_death.h"
#include "game_enemy_late_choice.h"
#include "game_enemy_move.h"
#include "native_frontier_summary.h"
#include "game_om_frame.h"
#include "game_om_r202_dagger.h"
#include "game_om3bb.h"
#include "game_om31f.h"
#include "game_om35ef.h"
#include "game_ol0e_break_witness.h"
#include "game_om354.h"
#include "game_om371.h"
#include "game_om350.h"
#include "game_om_plank.h"
#include "registered_em27_room363.h"
#include "game_camera.h"
#include "game_actor_scroll_links.h"
#include "game_scene_meshes.h"
#include "game_ray_query.h"
#include "../assets/se_pitch.h"
#include <math.h>
#include <fenv.h>
#include <stdlib.h>
#include <string.h>
#ifdef GH_NATIVE_STARTUP_QA
#include <stdio.h>
#include <errno.h>
#endif
#include "se_voice_transport.h"
/* Local call aliases keep all game logic in one shared voice object.
 * Recorder macro redirection is confined to se_voice_transport.c. */
#define gh_audio_output_play gh_se_voice_transport_output_play
#define gh_audio_output_active gh_se_voice_transport_output_active
#define gh_audio_output_stop gh_se_voice_transport_output_stop
#define gh_audio_output_voice_gain gh_se_voice_transport_output_voice_gain
#define gh_audio_output_voice_pitch_ratio gh_se_voice_transport_output_voice_pitch_ratio
#define gh_audio_output_play_stereo gh_se_voice_transport_output_play_stereo
#define gh_audio_output_play_q12 gh_se_voice_transport_output_play_q12
#define gh_audio_output_play_reverb gh_se_voice_transport_output_play_reverb
#define gh_audio_get_program gh_se_voice_transport_get_program
#define gh_audio_sample_at gh_se_voice_transport_sample_at
#define gh_audio_decode_ps_adpcm gh_se_voice_transport_decode_ps_adpcm
#define gh_audio_decode_ps_adpcm_loop gh_se_voice_transport_decode_ps_adpcm_loop
#define NONE 255
struct voice {
#ifdef GH_NATIVE_STARTUP_QA
 uint8_t qa_finite_stage,qa_origin_present,qa_origin_resolved,qa_origin_bank,qa_origin_flags;
 uint16_t qa_origin_program,qa_origin_variations;
 const char *qa_pending_stage;
 uint32_t qa_pending_system,qa_pending_game,qa_pending_gain;
 uint16_t qa_pending_output,qa_pending_level;
 uint8_t qa_pending_env,qa_pending_reverb;
#endif
 const uint8_t *sequence_resource;
 const uint8_t *counter_resource;
 size_t counter_resource_bytes;
 uint8_t registered_r504_melee15;
 uint8_t registered_em60_charge1a;
 uint8_t registered_r504_ranged23;
 uint8_t registered_r303_attack;
 uint8_t registered_core_counter,registered_transform_spawn,sequence_default_knockdown;
 uint8_t registered_em60_heavy22;
 uint8_t registered_r302_signal8f_adx;
 uint8_t registered_r204_3b7_room_cue,registered_r600_outer;
 uint8_t registered_r204_3b7_armed;
 uint8_t registered_r204_md0_attack;
 uint8_t registered_r204_far_attack;
 uint8_t registered_r204_rest_sound;
 uint8_t registered_r204_unarmed_death;
 uint8_t registered_r201_pair_death;
 uint8_t registered_r201_em00_15;uint32_t r300_md0_attack_handle;
 uint8_t registered_r201_machine,r201_machine_control_detached;gh_object_view r201_machine_resource;
 uint8_t registered_r300_ticket,r300_ticket_detached;gh_object_view r300_ticket_resource;
 uint8_t registered_r505_3b0,r505_3b0_detached;gh_object_view r505_3b0_resource;
 uint8_t registered_r204_3b7_player_hit;
 uint8_t registered_r301_player_cannon;
 uint8_t registered_r700_native_front;
 uint8_t registered_r103_twin_death;uint32_t r103_twin_death_handle;gh_object_view r103_twin_death_resource;
 uint8_t registered_r103_md2_jump_air;uint32_t r103_md2_jump_handle;gh_object_view r103_md2_jump_resource;
 uint8_t registered_em0b_projectile,em0b_projectile_detached;gh_object_view em0b_projectile_resource;
 uint8_t registered_r801_projectile_hit,r801_projectile_hit_detached;gh_object_view r801_projectile_hit_resource;
 uint8_t registered_r700_36a_hit,r700_36a_hit_detached;uint8_t registered_r700_player_111;gh_object_view r700_36a_hit_resource;
 uint8_t registered_r301_368_player111;gh_object_view r301_368_player111_resource;
 uint8_t registered_r204_fire;gh_object_view r204_fire_resource;
 uint8_t registered_r202_dagger;gh_object_view r202_dagger_resource;
 uint8_t registered_r404_press;gh_object_view r404_press_resource;
 uint8_t registered_r202_reaction;gh_object_view r202_reaction_resource;
 uint8_t registered_late_death;gh_object_view late_death_resource;
 uint8_t registered_r206_rock;gh_object_view r206_rock_resource;
 uint8_t registered_ol29;gh_object_view ol29_resource;
 uint8_t registered_ol0e_break;gh_object_view ol0e_break_resource;
 uint8_t registered_r500_drinking,r500_drinking_detached;gh_object_view r500_drinking_resource;
 uint8_t registered_r407_scroll;const gh_scene_meshes *scroll_meshes;uint32_t scroll_handle;const uint8_t *scroll_root,*scroll_scp,*scroll_script;
 uint8_t registered_r303_partner;gh_object_view r303_partner_resource;
 uint8_t registered_transform_fade;
 /* 1C9D6C is shared by room OM363 and detached EMS OM361/OM363.
  * Retain the resource kind through deferred PCM submission. */
 uint8_t registered_om363_ground;gh_object_view om363_resource;
 const gh_enemy_weapon *ems363_factory;
 uint8_t registered_item_spawn,registered_transform_critical,registered_transform_deflect,registered_transform_air,registered_transform_step;
 uint8_t registered_r101_em0f_local, registered_r101_em0f_death;
 uint8_t registered_r101_em0f64;
 uint8_t registered_r200_em1a_wait;
 uint8_t registered_r200_em1a_combat;
 uint8_t registered_r103_md2_pressure,registered_r103_em27_pressure,registered_reinforcement_rear,registered_em00_parry,registered_md1_air,registered_r103_default_deflect,registered_r103_md2_deflect,registered_r103_md2_air,registered_gate_md2_air,registered_r103_boss_air,registered_card_air;gh_object_view parry_resource;
 uint8_t registered_critical;gh_object_view critical_resource;
 uint8_t registered_r103_md1_critical;uint32_t r103_md1_critical_handle;
 uint8_t registered_r200_critical;uint32_t r200_critical_handle;
 gh_object_view item_spawn_resource;
 uint32_t roulette_item_handle;
 size_t default_knockdown_resource_bytes;
 uint8_t registered_finite_voice,registered_recoil_sequence,finite_sample_descriptor[16];
 uint8_t registered_r300_md3_attack;uint32_t r300_md3_attack_handle;
 uint8_t registered_r300_245_melee;uint32_t r300_245_melee_handle;
 uint8_t registered_r300_md1_wait;uint32_t r300_md1_wait_handle;
 uint8_t registered_em56_deflect;uint32_t em56_deflect_handle;
 uint8_t registered_r700_em0f_44;uint32_t r700_em0f_44_handle;
 uint8_t registered_r700_em0f_grenade;uint32_t r700_em0f_grenade_handle;
 uint8_t registered_em24_0d;uint32_t r700_em24_0d_handle;
 const gh_enemy_entry *em0f_player0c_entry;gh_room_pools *em0f_player0c_pools;
 uint32_t em0f_player0c_handle;const uint8_t *em0f_player0c_root;
 const gh_enemy_entry *r501_pl_long_entry;gh_room_pools *r501_pl_long_pools;
 uint32_t r501_pl_long_handle;const uint8_t *r501_pl_long_root;
 const gh_enemy_entry *r704_player_hold_entry;gh_room_pools *r704_player_hold_pools;
 uint32_t r704_player_hold_handle;const uint8_t *r704_player_hold_root;
 const gh_enemy_entry *r804_player17_entry;gh_room_pools *r804_player17_pools;
 uint32_t r804_player17_handle;const uint8_t *r804_player17_root;
 uint8_t registered_r801_wait, registered_boss_step, registered_r801_a9, registered_r801_positioned,
     registered_r301_positioned, registered_r301_ball, registered_r801_ac_core, registered_r801_aaab_core;
 uint8_t registered_r801_a8;uint32_t r801_a8_handle;
 uint8_t registered_r701_entry_room;
 uint8_t r202_take;
 uint8_t registered_em56_adx, registered_r203_guard_adx, registered_r704_adx, registered_r704_periodic,
     registered_r704_throw31, registered_r704_fall, registered_r704_recovery;
 size_t finite_resource_bytes,finite_sample_tail_bytes;
 const uint8_t *finite_resource,*finite_sample,*finite_sample_tail;
 gh_object_source_witness finite_source;
 uint8_t finite_source_known;
 uint8_t r301_step_detached;
 uint8_t sequence_core_ae,sequence_core_aa,sequence_core_a0;
 uint8_t sequence_local_attack,sequence_core_attack,sequence_core_turn,sequence_em0a_charge,sequence_em0a_strike,sequence_em0a_recovery,sequence_local_slide;
 uint8_t sequence_heavy_turn,sequence_player_deflect,sequence_landing_impact,sequence_default_recovery,sequence_borrowed_grab_impact;
 uint8_t registered_r408_ema3_death;uint32_t r408_ema3_death_handle;
 uint8_t sequence_player_cc,sequence_paired_thrust,sequence_linked_turn,sequence_wall_impact;
 uint8_t sequence_r102_wall;
 uint32_t r102_wall_handle;
 uint8_t sequence_em15_combo,sequence_md0_combo5,sequence_boss_local4;
 uint8_t sequence_arena_wall,sequence_r104_wall,sequence_late_wall;
 uint8_t sequence_transform_wall,sequence_transform_ranged;
 uint8_t borrowed_escape_voice;
 uint8_t registered_r700_player37;
 uint8_t sequence_em56_pair_core0,sequence_em56_release;
 uint8_t sequence_default_grab; /* 1=certified original call, 2=rejected native claim */
 uint8_t r200_short_core;const gh_enemy_entry *r200_short_lender;uint32_t r200_short_handle;
 uint16_t default_grab_program;
 gh_object_source_witness default_grab_source;
 gh_object_source_witness transform_spawn_source;
 gh_object_source_witness transform_critical_source,transform_deflect_source;
 uint8_t sequence_r104_pair;gh_object_view r104_pair_resource;
 uint8_t sequence_long_grab_death,sequence_long_grab_b4;
 gh_object_view long_grab_death_resource;gh_sequence_sound_proof long_grab_death_origin;
 gh_motion_sound_request long_grab_death_request;const uint8_t *long_grab_death_player;
 uint32_t sequence_recovery_dependency;
 gh_se_voice_info info;gh_adpcm_pcm pcm;uint32_t age,ee_age;uint16_t base_gain,origin_right_gain;int next;uint8_t used,priority,group_first,group_count,replace_equal;
 const gh_om_factory *object_factory;uint32_t object_handle;
 gh_actor_model *model;int32_t part_index;const void *source_owner,*request_key;
 gh_se_attached_probe probe;void *probe_context;gh_se_attached_random random;void *random_context;
 uint8_t direct_request,registered_amplified_direct;
 uint8_t descriptor[48],setup_stage,variants,r104_footstep_queued,r100_direct5_origin,r100_slide18_origin;int16_t requested_bank,requested_program,attached_room;
 const gh_se_attached_environment *ts_environment;uint16_t ts_distance;
 uint32_t flags18,flags1c;uint16_t selected_pitch,submitted_pitch;int16_t selected_offset;uint8_t pitch_setup,spatial_slow,combat_profile,external_channels,door_spatial,emad_loop,emad_occluded,verified_live_gain;
 uint8_t mono_start_level;uint16_t spatial_gain;
 gh_audio_reverb_selection wet_selection;uint8_t wet_selection_known;};
static int long_grab_death_source_live(const struct voice *);
static int registered_transform_step_live(const struct voice *);
typedef struct {
 gh_disc *disc;
 const gh_sound_control *control;
 gh_adx_key key;
 int16_t decibels[128];
} sequence_audio;
typedef struct {uint32_t handle;int16_t ticks;uint8_t consumed;} voice_stop;
struct gh_se_voice_engine {const gh_audio_registry *registry;gh_audio_output *output;gh_se_mix mix;struct voice voices[64];int channels[51],head;uint32_t serial,frontier;const void *origin_seh;size_t origin_seh_size;uint8_t origin_scene_bound;voice_stop stops[48];unsigned stop_count;uint8_t last_kind1_count;uint32_t actor_stop_retry[8];gh_se_pitch_reference pitch;sequence_audio sequence;gh_se_attached_failure attached_failure;gh_audio_effect_config *effect_config;
 gh_audio_spu2_reverb_preset wet_presets[10];uint8_t wet_active;
#ifdef GH_NATIVE_STARTUP_QA
 int qa_update_voice;
#endif
};
static unsigned h(const uint8_t *p){return (unsigned)p[0]|(unsigned)p[1]<<8;}
static uint32_t w(const uint8_t *p){return (uint32_t)h(p)|(uint32_t)h(p+2)<<16;}
static float sound_float(uint32_t bits){float value;memcpy(&value,&bits,4);return value;}
static int32_t floor_shift(int64_t n,unsigned shift){int64_t d=INT64_C(1)<<shift;return (int32_t)(n>=0?n/d:-((-n+d-1)/d));}
static gh_voice_status unsupported(gh_se_voice_engine *s,uint32_t a){s->frontier=a;return GH_VOICE_UNSUPPORTED;}
gh_voice_status gh_se_mix_boot_defaults_002c9e78(gh_se_mix *mix,uint32_t flags,gh_se_dsp_policy policy)
{
 if(!mix)return GH_VOICE_ARGUMENT;if(policy!=GH_SE_DSP_NATIVE_LINEAR_REFERENCE)return GH_VOICE_UNSUPPORTED;
 *mix=(gh_se_mix){0x5a00,1,flags,policy};return GH_VOICE_OK;
}
static void drop(gh_se_voice_engine *s,int i,int stop)
{
 struct voice *v=s->voices+i;
 if(v->info.native_voice && stop)(void)gh_audio_output_stop(s->output,v->info.native_voice);
 if(v->info.channel<51 && s->channels[v->info.channel]==i)s->channels[v->info.channel]=-1;
 int *link=&s->head;while(*link!=-1){if(*link==i){*link=v->next;break;}link=&s->voices[*link].next;}
 if(v->model){(void)gh_actor_model_sound_return(v->model);v->model=NULL;}
 gh_audio_pcm_release(&v->pcm);v->used=0;v->request_key=NULL;
}
/* Actual 80FF with 5FC0 or 5FCB shares the key-on envelope. The renderer
 * ends at the one-shot sample end. The release rate only applies at key-off.
 * Native linear resampling uses the existing pinned envelope reference. */
typedef struct {uint32_t level,counter,phase;} keyon_envelope;

static uint32_t keyon_envelope_step(keyon_envelope *e)
{
 if(e->phase==1){
  e->counter+=e->level>0x6000?8192:32768;
  if(e->counter>=32768){
   e->counter=0;
   e->level+=14336;
   if(e->level>=32767){e->level=32767;e->phase=2;}
  }
 }else if(e->phase==2){
  e->counter+=2048;
  if(e->counter>=32768){e->counter=0;e->level-=(e->level*8+32767)/32768;}
  e->phase=3;
 }else if(++e->counter>=32768){
  e->counter=0;
  e->level=e->level>=5?e->level-5:0;
 }
 return e->level;
}

static gh_voice_status render(gh_adpcm_pcm *pcm,uint16_t pitch)
{
 uint64_t count;int16_t *out;
 keyon_envelope env={.phase=1};
 if(pcm->frames>(UINT64_MAX-pitch+1)/4096)return GH_VOICE_BOUNDS;
 count=((uint64_t)pcm->frames*4096+pitch-1)/pitch;
 if(count>SIZE_MAX/sizeof(*out))return GH_VOICE_BOUNDS;
 out=malloc((size_t)count*sizeof(*out));if(!out)return GH_VOICE_MEMORY;
 for(uint64_t i=0;i<count;++i){
  uint64_t pos=i*pitch;size_t index=(size_t)(pos>>12);unsigned fraction=(unsigned)(pos&4095);int32_t a=pcm->samples[index],b=index+1<pcm->frames?pcm->samples[index+1]:0,value;
  const uint32_t level=keyon_envelope_step(&env);
  value=floor_shift((int64_t)a*(4096-fraction)+(int64_t)b*fraction,12);
  out[i]=(int16_t)floor_shift((int64_t)value*level,15);
 }
 free(pcm->samples);pcm->samples=out;pcm->frames=(size_t)count;return GH_VOICE_OK;
}
/* These two physical programs are the two original MT-selected
 * recordings of EM0A impact program 2A. The model supplies dependency 20A;
 * the attached adapter has already resolved that dependency in the live bank. */
/* The attached adapter resolves this model's original dependency through
 * the live enemy-bank registry. Check exact EM0A program and sample profiles. */
#ifdef GH_NATIVE_STARTUP_QA
/* Read-only attribution for real registered-object queue decisions. A prepared
 * EE handle is not itself proof that the native channel accepted PCM. */
static void qa_object_voice_decision(const struct voice *v,const char *decision,unsigned channel,int minimum)
{
 /* Attribute the existing queue decision to a real returned native handle.
  * Preparation alone is not submission. Integer-only opt-in metadata owns no
  * gameplay state and restores the caller's errno/floating environment. */
 const int saved_errno=errno;fenv_t saved_environment;
 const int environment_known=fegetenv(&saved_environment)==0;
 const char *shared=getenv("GODHAND_TRACE_ATTACHED_SOUND");
 if(environment_known&&shared&&!strcmp(shared,"1")&&v->source_owner){
  gh_frontier_json out={0};
  gh_frontier_append(&out,"NATIVE_ATTACHED_SOUND_LIFECYCLE {\"original_handle\":%u,\"native_voice\":%u,\"bank\":%d,\"program\":%d,\"sample_slot\":%u,\"decision\":\"%s\",\"channel\":%u,\"pcm_frames\":%zu,\"actor\":",
      v->info.original_handle,v->info.native_voice,v->info.bank,v->info.program,
      (unsigned)v->info.sample_slot,decision,channel,v->pcm.frames);
  gh_frontier_actor(&out,v->model?&v->model->root:NULL,0,0,1);
  gh_frontier_append(&out,"}\n");if(!out.failed)fputs(out.bytes,stderr);
 }
 if(environment_known)(void)fesetenv(&saved_environment);errno=saved_errno;
 const char *trace=getenv("GODHAND_TRACE_NATIVE_INPUT");
 if(!v->object_handle||!trace||strcmp(trace,"1"))return;
 fprintf(stderr,"NATIVE_OBJECT_VOICE_DECISION {\"object_handle\":%u,\"original_handle\":%u,\"native_voice\":%u,\"bank\":%d,\"program\":%d,\"decision\":\"%s\",\"channel\":%u,\"priority\":%u,\"minimum_priority\":",
     v->object_handle,v->info.original_handle,v->info.native_voice,v->info.bank,v->info.program,decision,channel,(unsigned)v->priority);
 if(minimum<0)fputs("null",stderr);else fprintf(stderr,"%u",(unsigned)minimum);
 fprintf(stderr,",\"pcm_frames\":%zu,\"source_position\":[%.9g,%.9g,%.9g]}\n",v->pcm.frames,
     (double)v->info.source_position[0],(double)v->info.source_position[1],(double)v->info.source_position[2]);
}
#else
#define qa_object_voice_decision(v,decision,channel,minimum) ((void)0)
#endif

static const uint8_t *r103_voice_actor(const struct voice *v, uint8_t appearance)
{
 const gh_actor_model *model=v->model;
 if(v->part_index!=-1||!model||!model->work||model->work->room!=0x103||
    !model->root.bytes||model->root.size<=0x1650||model->root.original_vtable214!=0x4479c8)
  return NULL;
 const uint8_t *actor=model->root.bytes;
 return h(actor+0x2fe)==0x204&&actor[0x1650]==appearance?actor:NULL;
}

static const uint8_t *r103_boss_voice_actor(const struct voice *v)
{
 const uint8_t *actor=r103_voice_actor(v,15);
 if(!actor)return NULL;
 const unsigned stamp=h(actor+0x640);
 return stamp<2&&w(actor+0x564)==0x214u+stamp?actor:NULL;
}

static int r103_boss_grab_attempt(const uint8_t *actor)
{
 return actor&&h(actor+0x2f4)==0x4b00&&actor[0x2f6]==1&&!actor[0x2f7];
}

/* Matched 2311A8 issues the existing local reaction cue immediately after
 * binding the registered EM14/15 response row. Keep the original descriptor,
 * variation draw and PCM checks in enemy_reaction_profile. */
static int registered_boss_linked_response(const struct voice *v)
{
 const gh_actor_model *model=v->model;
 if(!v->direct_request||!gh_enemy_entry_model_is_registered(model))return 0;
 const uint8_t *p=model->root.bytes;
 const uint32_t dependency=w(p+0x564);
 const gh_enemy_entry *entry=model->enemy_entry;
 const gh_actor_motion *motion=model->motion_owner;
 return (dependency==0x214||dependency==0x215)&&w(p+0x2f4)==0x6500&&
    motion&&motion->bound&&motion->complete&&motion->b.model==model&&
    motion->b.work==entry->b.work&&motion->b.resource==entry->resource.bytes&&
    entry->resource.file_extent_known&&entry->resource.file_extent>=0x1c8&&
    entry->resource.file_extent<=entry->resource.size&&
    motion->b.resource_bytes==entry->resource.file_extent&&
    motion->motion.offset==w(entry->resource.bytes+0x1c0)&&motion->sequence_valid&&
    motion->sequence_offset==w(entry->resource.bytes+0x1c4);
}

/* 24F358, 253F04/254080 and 258D80 bind a response before the
 * local cue. Only the 5E0/5E8 fall has a later CORE B4 record. */
static int registered_em14_reaction_voice(const struct voice *v,unsigned phase,unsigned reaction)
{
 const gh_actor_model *model=v->model;
 const uint8_t *p=r103_boss_voice_actor(v);
 if(!p||model->root.size<=0x17c3||p[0x17c3]>1||
    !gh_enemy_entry_model_has_registered_resource(model))return 0;
 const int strike=reaction==0x201,body=reaction==0x1101;
 if(body){
  if(w(p+0x2f4)!=(0x1101u|(phase<<16))||w(p+0x564)!=0x215||
     !gh_twin_body_damage(p))return 0;
 }else if(strike){
  if(phase||h(p+0x2f4)!=0x201||p[0x2f6]||p[0x2f7]!=1-p[0x17c3]||
     !h(p+0x54a)||w(p+0x17ac)!=h(p+0x54a)+8u||w(p+0x17b4)!=8)return 0;
 }else if(reaction!=0x701||w(p+0x2f4)!=(0x0701u|(phase<<16))||
           !(gh_twin_live_fall_damage(p)||gh_twin_lethal_fall_damage(p)))return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 const gh_actor_motion *m=model->motion_owner;
 const gh_object_view *r=&entry->resource;
 const unsigned row=body?(m&&r->bytes&&r->file_extent>=0x600&&m->motion.offset==w(r->bytes+0x5f8)?0x5f8:0x600):
    strike?(p[0x17c3]?0x1258:0x1260):(p[0x17c3]?0x5e8:0x5e0);
 if(!m||m->b.model!=model||m->b.work!=entry->b.work||
    entry->request.entry_number!=h(p+0x640)||entry->request.dependency_kind!=w(p+0x564)||
    entry->initialize.model.occurrence!=3u+entry->request.entry_number||
    m->b.borrowed_resource_owner||m->b.borrowed_resource_entry||m->b.borrowed_resource_pools||
    m->b.borrowed_resource_handle||m->b.borrowed_resource_snapshot_known||
    !m->bound||!m->complete||!m->sequence_valid||m->b.resource!=r->bytes||
    m->b.resource_bytes!=r->file_extent||r->file_extent<row+8u||m->motion.bytes!=r->bytes||
    m->motion.size!=r->file_extent||m->motion.offset!=w(r->bytes+row)||
    m->sequence_offset!=w(r->bytes+row+4))return 0;
 const gh_actor_motion_invocation *c=&m->original_call;
 return c->complete&&c->release_previous&&c->model==model&&c->work==entry->b.work&&
    c->resource==r->bytes&&c->resource_bytes==r->file_extent&&c->motion_offset==m->motion.offset&&
    c->candidate_offset==m->sequence_offset&&!c->start_frame_bits&&!m->start_frame_bits&&
    c->blend_frames==(body?3u:strike?2u:5u)&&m->blend_frames==c->blend_frames&&c->flags==m->flags&&m->flags==2u*p[0x17c3];
}

static int r103_em14_hold_voice(const struct voice *v,const uint8_t *actor,unsigned phase)
{
 return actor&&w(actor+0x564)==0x214&&h(actor+0x2f4)==0x4e00&&
    actor[0x2f6]==phase&&!actor[0x2f7]&&v->part_index==-1;
}

static int r103_hold_death_player_voice(const struct voice *v)
{
 const gh_actor_model *model=v->model;
 if(!model||!model->work||model->work->room!=0x103||v->part_index!=-1||
    !model->root.bytes||model->root.size<0x54c||model->root.original_vtable214!=0x41d220)return 0;
 const uint8_t *actor=model->root.bytes;
 return h(actor+0x2fe)==0x100&&h(actor+0x2f4)==0x0b01&&actor[0x2f6]==5&&
    !actor[0x2f7]&&!h(actor+0x54a);
}

static int r103_boss_paired_attack(const uint8_t *boss)
{
 return boss&&h(boss+0x2f4)==0x1700&&boss[0x2f6]==1&&boss[0x2f7]==1;
}

static int r103_em15_throw_in_motion(const uint8_t *actor)
{
 return actor&&w(actor+0x564)==0x215&&h(actor+0x2f4)==0x5200&&actor[0x2f6]==1&&!actor[0x2f7];
}

static const uint8_t *r103_em00_voice_actor(const struct voice *v)
{
 const uint8_t *actor=r103_voice_actor(v,24);
 if(!actor||w(actor+0x564)!=0x200)return NULL;
 const unsigned stamp=h(actor+0x640);
 return stamp==2||stamp==3?actor:NULL;
}

static const uint8_t *r103_em03_voice_actor(const struct voice *v)
{
 const uint8_t *actor=r103_voice_actor(v,24);
 if(!actor||w(actor+0x564)!=0x203)return NULL;
 const unsigned stamp=h(actor+0x640);
 return stamp==6||stamp==7?actor:NULL;
}

/* 7F0 uses local programs 6 and 11 on the same registered MD1. */
static int r103_throw_voice(const struct voice *v,int16_t bank,unsigned request)
{
 const uint8_t *p=r103_em03_voice_actor(v);
 return p&&bank==9&&v->requested_bank==bank&&v->requested_program==(int)request&&
    v->part_index==-1&&w(p+0x2f4)==0x00054e00&&
    gh_actor_motion_bound_arena_throw(v->model->motion_owner);
}

static const uint8_t *r103_em0a_voice_actor(const struct voice *v)
{
 const uint8_t *actor=r103_voice_actor(v,24);
 if(!actor||w(actor+0x564)!=0x20a)return NULL;
 const unsigned stamp=h(actor+0x640);
 return stamp==4||stamp==5?actor:NULL;
}

static int em0a_actor_bank(const struct voice *v,int16_t bank)
{
 if(!v->source_owner||bank<1||bank==2||bank==3)return 0;
 if(v->combat_profile)return 1;
 const gh_actor_model *model=v->model;
 if(!model||!model->root.bytes||model->root.size<0x568||w(model->root.bytes+0x564)!=0x20a)
  return 0;
 const uint8_t *actor=model->root.bytes;
 if(h(actor+0x2fe)==0x202)return 1;
 return r103_em0a_voice_actor(v)!=NULL;
}

static int em0a_impact_profile(const struct voice *v,int16_t bank,int16_t program,const uint8_t *p)
{
 if(!em0a_actor_bank(v,bank)||v->requested_program!=0x2a||(program!=0x2a&&program!=0x2b))return 0;
 int alternate=program==0x2b;
 return h(p+4)==(unsigned)(0x11+alternate)&&w(p+6)==0x00500406&&
        h(p+0xe)==0x21&&w(p+0x10)==0x006e006e&&w(p+0x14)==0x005a0040&&
        h(p+0x18)==(alternate?0xfe00:0xff80)&&h(p+0x1a)==0x80&&
        w(p+0x1c)==0x00ff0000&&w(p+0x20)==(alternate?5u:0x105u)&&w(p+0x24)==0x300;
}

static int r102_east_em27_voice(const struct voice *v,uint16_t state,unsigned phase);

/* 4474C0 -> 274750, EM52 uses its own five samples and age 60. */
/* 27455C adds 10, 11, 14 or 15 to the EM06 local base. Validate the
 * live bank mapping as well as the descriptor before borrowing the PCM. */
static int r203_em0b_recovery_voice(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *row,const uint8_t *sample)
{
 const gh_actor_model *m=v->model;
 if(!v->source_owner||!v->direct_request||bank<1||v->requested_bank!=bank||
    v->requested_program!=program||v->part_index!=-1||!m||!m->work||(m->work->room!=0x203&&m->work->room!=0x403)||
    !gh_enemy_entry_model_has_registered_resource(m)||m->root.size<0x1652)return 0;
 const uint8_t *p=m->root.bytes;
 const int r403=m->motion_owner&&gh_r403_em06_resource(&m->motion_owner->b,0x20b);
 if((m->work->room==0x403&&!r403)||
    (r403&&!v->registered_finite_voice&&!gh_enemy_r403_em0b_recovery_sound_request(m,v->request_key)))return 0;
 int32_t active=-1;
 if(h(p+0x2fe)!=0x206||w(p+0x564)!=0x20b||h(p+0x640)||w(p+0x424)||
    (!r403&&(p[0x1650]||p[0x1651]||w(p+0x1644)!=0x80000))||
    !m->enemy_entry->b.banks||gh_enemy_se_resolve_002cb418(m->enemy_entry->b.banks,0x20b,&active)||
    active!=bank||h(row)!=(uint16_t)bank||h(row+2)!=(uint16_t)program)return 0;
 static const uint8_t cues[]={10,11,14,15};
 static const uint32_t offsets[]={0x14150,0x16250,0x183f0,0x19e60};
 for(unsigned i=0;i<4;++i)if(program==cues[i]){
  return w(row+4)==0x022b0000u+(unsigned)program-(i>=2)&&w(row+8)==0x255&&
   w(row+12)==0x00200000u&&w(row+16)==(i?0x00780078u:0x007d007du)&&w(row+20)==0x005a0040u&&
   !w(row+24)&&w(row+28)==0x00080000u&&w(row+32)==(i<2?0x85u:0x00300085u)&&
   w(row+36)==0x400u&&w(row+40)==0xffffu&&!w(row+44)&&
   (!sample||(w(sample)==offsets[i]&&w(sample+4)==11025&&w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
 }
 return 0;
}

static int em52_recovery_voice(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *row,const uint8_t *sample)
{
 const gh_actor_model *m=v->model;
 if(!v->source_owner||bank!=1||v->requested_bank!=bank||v->requested_program!=program||
    v->part_index!=-1||!m||!m->work||m->work->room!=0x302||!m->root.bytes||
    m->root.size<0x1652||m->root.original_vtable214!=0x4479c8)return 0;
 const uint8_t *p=m->root.bytes;
 if(h(p+0x2fe)!=0x252||w(p+0x564)!=0x252||h(p+0x640)||w(p+0x1644)!=0x40080000u||
    p[0x1650]||p[0x1651]||h(row)!=1||h(row+2)!=(uint16_t)program)return 0;
 static const uint8_t cues[]={10,11,14,15,16};
 static const uint32_t offsets[]={0x24110,0x26ef0,0x2a820,0x2e2a0,0x314d0};
 for(unsigned i=0;i<5;++i)if(program==cues[i]){
  return w(row+4)==0x022b0000u+(unsigned)program-(i>=2)&&w(row+8)==0x255&&
   w(row+12)==0x00200000u&&w(row+16)==0x00780078u&&w(row+20)==0x005a0040u&&
   w(row+24)==0x0064ff38u&&w(row+28)==0x00080000u&&w(row+32)==0x003c0085u&&
   w(row+36)==0x400u&&w(row+40)==0xffffu&&!w(row+44)&&
   (!sample||(w(sample)==offsets[i]&&w(sample+4)==11025&&w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
 }
 return 0;
}

/* Original 274750 attached recovery cues use the EM50 sound bank. */
/* EM50 local 4 chooses program 4, 5 or 6. The runtime bank is resolved
 * from the caller's dependency, including 251 -> 250 in R202. */
static int em50_four_pcm(int16_t bank,int16_t program,const uint8_t *p,const uint8_t *sample)
{
  if(bank<1||program<4||program>6)return 0;
  static const uint32_t offsets[]={0x13b40,0x143e0,0x14e40};
  return w(p)==(((uint32_t)program<<16)|(uint16_t)bank)&&w(p+4)==0x022a0000u+(unsigned)program&&
    w(p+8)==0x250&&w(p+12)==0x00200000u&&w(p+16)==(program==6?0x007a007au:0x007f007fu)&&
    w(p+20)==0x005a0040u&&w(p+24)==0x00c8ff38u&&w(p+28)==0x00060000u&&
    w(p+32)==(program==4?0x00010285u:0x00010085u)&&w(p+36)==0x400u&&w(p+40)==0xffffu&&!w(p+44)&&
    (!sample||(w(sample)==offsets[program-4]&&w(sample+4)==11025u&&w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
}

static int em50_recovery_voice(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *row,const uint8_t *sample)
{
 const gh_actor_model *model=v->model;
 if(!v->source_owner||bank<1||bank==2||bank==3||v->requested_bank!=bank||
    v->part_index!=-1||!model||!model->work||
    !model->root.bytes||model->root.size<0x1652||
    model->root.original_vtable214!=0x4479c8)return 0;
 const uint8_t *actor=model->root.bytes;
 if(model->work->room==0x202){
  const gh_actor_motion *m=model->motion_owner;
  if(!gh_actor_motion_bound_r202_recovery(m)||m->b.model!=model||program==0x32||program==0x35)return 0;
 }else if(model->work->room!=0x104||h(actor+0x2fe)!=0x203||w(actor+0x564)!=0x250||h(actor+0x640)||
    w(actor+0x1644)!=0x80000||actor[0x1650]||actor[0x1651])return 0;
 if(h(row)!=(uint16_t)bank||h(row+2)!=(uint16_t)program||w(row+12)!=0x00200000u||
    w(row+20)!=0x005a0040u||w(row+40)!=0xffffu||w(row+44))return 0;
 /* EM03 entries 1A30/1A38/1A40 also contain ordinary bank-1 SEQ sounds.
  * Program 23 selects its original next-row variant inside the SES player. */
 const int direct_cue=program>=0x1e&&program<=0x20&&v->requested_program==program;
 const int variant_cue=v->requested_program==0x23&&(program==0x23||program==0x24);
 if(direct_cue||variant_cue){
  static const uint32_t offsets[]={0x51790,0x52a90,0x546a0,0x46270,0x47730};
  const unsigned i=direct_cue?(unsigned)(program-0x1e):3u+(program==0x24);
  const uint32_t header=(direct_cue?0x021f0000u:0x02200000u)+(0x17u+i);
  return w(row+4)==header&&w(row+8)==0x246&&
   w(row+16)==(direct_cue?0x005f005fu:0x00550055u)&&w(row+24)==0x0080ff00u&&!w(row+28)&&
   w(row+32)==(program==0x23?0x00010105u:0x00010005u)&&w(row+36)==0x300u&&
   (!sample||(w(sample)==offsets[i]&&w(sample+4)==16000&&
    w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
 }
 if(v->requested_program!=program)return 0;
 /* These two original 00/23 clips play separate em50 launch sounds. */
 if(program==0x32||program==0x35){
  const int alternate=program==0x32;
  return bank==1&&w(row+4)==(alternate?0x02230021u:0x03240024u)&&
   w(row+8)==(alternate?0x246:0x250)&&w(row+16)==0x007d007du&&
   w(row+24)==(alternate?0x01000100u:0x0100ff00u)&&!w(row+28)&&
   w(row+32)==0x00010005u&&w(row+36)==0x300u&&
   (!sample||(w(sample)==(alternate?0x3f2c0u:0x48ef0u)&&w(sample+4)==16000&&
    w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
 }
 static const struct {int16_t program,slot;uint32_t offset;} cues[]={
  {0x0a,0x0a,0x21c60},{0x0b,0x0b,0x23f50},{0x0e,0x0d,0x27290},
  {0x0f,0x0e,0x2a6f0},{0x10,0x0f,0x2e220},
 };
 for(unsigned i=0;i<sizeof(cues)/sizeof(cues[0]);++i){
  if(program!=cues[i].program)continue;
  return w(row+4)==(0x022b0000u|(unsigned)cues[i].slot)&&w(row+8)==0x255&&
   w(row+16)==0x007d007du&&
   w(row+24)==0x0064ff38u&&w(row+28)==0x00080000u&&w(row+32)==0x00010085u&&
   w(row+36)==0x400u&&
   (!sample||(w(sample)==cues[i].offset&&w(sample+4)==11025&&
    w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
 }
 return 0;
}

/* 24E9B4 emits local SoundNo after 540/544 has completely bound. */
static int reinforcement_rear_voice_producer(const gh_actor_model *model)
{
 if(!gh_enemy_entry_model_is_r103_balcony(model)||model->root.size<0x17d0)return 0;
 const gh_enemy_entry *e=model->enemy_entry;const gh_actor_motion *m=model->motion_owner;
 const uint8_t *p=model->root.bytes;const gh_object_view *r=&e->resource;
 const unsigned power=w(p+0x17b4);
 /* 24E980 binds before24E9B4 reads SoundNo. The interrupted144 may
  * retain critical940/24 as well as ordinary12 after the HP commit. */
 const int critical=power==24&&h(p+0x3ac)==0x940&&h(p+0x54a)<0x8000u&&
    p[0x17b8]==2&&!p[0x622]&&w(p+0x16d0)==0x04200002u&&w(p+0x16d4)==0x08000000u;
 if(!gh_actor_motion_matches_enemy_call(e,m,0x42,1,0)||r->file_extent<0x548||
    w(p+0x2f4)!=0x20101u||w(p+0x424)||!h(p+0x54a)||(power!=12&&!critical)||
    w(p+0x17ac)!=h(p+0x54a)+power||w(p+0x17ac)>h(p+0x548)||w(p+0x6ec)||p[0x17c3]>1)return 0;
 return m->motion.offset==w(r->bytes+0x540)&&m->sequence_offset==w(r->bytes+0x544)&&
    m->blend_frames==2&&m->flags==(0x40u|2u*p[0x17c3]);
}

/* Direct26F120 CORE8C follows24E9B4 on the same completed540 C1.
 * Keep the530 counter's sequence transport outside this direct caller. */
static int reinforcement_rear_stun_voice_producer(const gh_actor_model *model)
{
 if(!reinforcement_rear_voice_producer(model))return 0;
 const uint8_t *p=model->root.bytes;
 return w(p+0x17b4)==24&&!w(p+0x5b4)&&w(p+0x17cc)==0x43160000u;
}

/* 24E064 requests local0 from the newly bound front pair. Capture the
 * same resource certificate as the rear producer; no expired Take needed. */
static int reinforcement_front_voice_producer(const gh_actor_model *model)
{
 if(!gh_enemy_entry_model_is_r103_balcony(model)||model->root.size<0x17d0)return 0;
 const gh_enemy_entry *e=model->enemy_entry;const gh_actor_motion *m=model->motion_owner;
 const uint8_t *p=model->root.bytes;const gh_object_view *r=&e->resource;
 if(!gh_actor_motion_matches_enemy_call(e,m,2,1,0)||r->file_extent<0x2f0||
    w(p+0x2f4)!=0x101u||w(p+0x424)||!h(p+0x54a)||w(p+0x17b4)!=6||
    w(p+0x17ac)!=h(p+0x54a)+6u||w(p+0x17ac)>h(p+0x548)||w(p+0x6ec)||p[0x17c3]>1||
    w(p+0x16d0)!=0x04200002u||(w(p+0x16d4)&~0x400u)!=0x08000000u||
    m->blend_frames!=2||m->flags!=2u*p[0x17c3])return 0;
 return (m->motion.offset==w(r->bytes+0x2e0)&&m->sequence_offset==w(r->bytes+0x2e4))||
    (m->motion.offset==w(r->bytes+0x2e8)&&m->sequence_offset==w(r->bytes+0x2ec));
}

/* 2541C8 reads SoundNo from the new own5E0 after the critical leap.
 * Pending PCM keeps the captured resource after the Take expires. */
static int reinforcement_leap_fall_voice_producer(const gh_actor_model *model)
{
 if(!gh_enemy_entry_model_is_r103_balcony(model)||model->root.size<0x17d0)return 0;
 const gh_enemy_entry *e=model->enemy_entry;const gh_actor_motion *m=model->motion_owner;
 const uint8_t *p=model->root.bytes;const gh_object_view *r=&e->resource;
 const unsigned mirror=p[0x17c3],power=w(p+0x17b4);
 float stun;memcpy(&stun,p+0x17cc,4);
 const int leap=!mirror&&power==24&&(w(p+0x16d0)&~0x1000u)==0x04200002u;
 /* 2541C8 has the same SoundNo0 after a live-stun rear retake.
  * The new5E8 is selected by the old mirror; the released540 is past. */
 const int retaken=power==12&&isfinite(stun)&&stun>0&&
    (w(p+0x16d0)&~0x1000u)==0x04200082u&&h(p+0x17ca)&&h(p+0x17ca)<=10;
 const unsigned row=mirror?0x5e8u:0x5e0u;
 return mirror<=1&&gh_actor_motion_matches_enemy_call(e,m,2,1,0)&&r->file_extent>=row+8&&
    w(p+0x2f4)==0x701u&&!w(p+0x424)&&h(p+0x54a)&&
    (leap||retaken)&&w(p+0x17ac)==h(p+0x54a)+power&&w(p+0x17ac)<=h(p+0x548)&&
    p[0x17b8]==2&&!p[0x622]&&!w(p+0x6ec)&&w(p+0x16d4)==0x08000000u&&
    m->blend_frames==5&&m->flags==2u*mirror&&
    m->motion.offset==w(r->bytes+row)&&m->sequence_offset==w(r->bytes+row+4);
}

static int em50_take_profile(const struct voice *,int16_t,int16_t,const uint8_t *,const uint8_t *);
/* All original R200 object201/native202 placements share the same EM01
 * animation and bank7 SES. Source ownership replaces the old stamp1 shortcut;
 * action/Take/cue/descriptor/sample guards below remain unchanged. */
static int r200_plain_em02_voice_owner(const struct voice *v)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e)
    return 0;
  const gh_actor_motion_bindings b = {.model = (gh_actor_model *)m,
                                      .work = m->work,
                                      .resource = e->resource.bytes,
                                      .resource_bytes = e->resource.file_extent};
  return gh_r200_square_resource(&b);
}
static int enemy_reaction_profile(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 if(r203_em0b_recovery_voice(v,bank,program,p,sample)||
    em52_recovery_voice(v,bank,program,p,sample)||em50_recovery_voice(v,bank,program,p,sample)||em50_take_profile(v,bank,program,p,sample))return 1;
 /* Original program 0 and its MT-selected variations in R100 enemy banks.
  * A detached pending voice still has the verified descriptor and sample. */
 static const struct {
  uint32_t dependency,pitch_range;
  uint32_t offsets[3];
  uint8_t gains[3],variations;
 } profiles[]={
  {0x200,0x00c8ff38,{0x5530,0x5b00,0x6350},{127,120,127},1},
  {0x202,0x00c8ff38,{0x5220,0x5970,0x6050},{125,125,125},1},
  {0x203,0x00c8ff38,{0x8bf0,0x9230,0x98f0},{110,125,125},1},
  {0x20a,0,{0xdca0,0xe580,0xf040},{125,120,120},2},
  {0x20f,0x00c8ff38,{0x87c0,0x93c0,0x9fd0},{125,120,125},1},
  {0x214,0x00c8ff38,{0x12f90,0x13750,0x14070},{127,127,127},2},
  {0x21a,0x00c8ff38,{0x43a0,0x4aa0,0x5250},{127,127,127},1},
  {0x227,0x00c8ff38,{0xbe80,0xc560,0xccc0},{127,125,125},1},
 };
 if(!v->source_owner||bank<1||bank==2||bank==3||v->requested_program!=0||program<0||program>2||
    h(p+4)!=(unsigned)program||w(p+6)!=0x02550228||h(p+0xe)!=0x20||
    w(p+0x14)!=0x005a0040||w(p+0x1c)!=0x00010000||w(p+0x24)!=0x400)return 0;
 uint32_t dependency=0;
 if(v->model){
  const gh_title_player_view *root=&v->model->root;
  if(!root->bytes||root->size<0x568)return 0;
  const uint16_t state=h(root->bytes+0x2f4);
  const uint8_t phase=root->bytes[0x2f6];
  const int arena_em03=r103_em03_voice_actor(v)&&
      (v->combat_profile||(state==0x4e00&&phase==7)||
       ((state==0x0001||state==0x0101||state==0x0701)&&phase==0));
  const int arena_em0a=r103_em0a_voice_actor(v)&&
      (v->combat_profile||(state==0x7500&&phase==3)||(state==0x4c00&&phase==5)||
       ((state==0x0101||state==0x0701)&&!phase));
  const int arena_boss=r103_boss_voice_actor(v)&&v->part_index==-1&&
      (v->combat_profile||((state==0x0001||state==0x0101)&&!phase&&!root->bytes[0x2f7])||
       registered_boss_linked_response(v)||
       (state==0x0101&&phase==2&&!root->bytes[0x2f7])||
       (state==0x0701&&!phase&&!h(root->bytes+0x54a))||
       (v->direct_request&&bank==1&&v->requested_bank==1&&!h(root->bytes+0x424)&&
        registered_em14_reaction_voice(v,0,state))||
       (state==0x1101&&phase<=1&&!root->bytes[0x2f7]&&root->size>=0x17b8&&
        w(root->bytes+0x564)==0x214&&w(root->bytes+0x17b4)==10)||
       r103_em14_hold_voice(v,root->bytes,7));
  const uint8_t *actor=root->bytes;
  const int catapult=bank==1&&v->part_index==-1&&v->model->work&&v->model->work->room==0x200&&
     root->original_vtable214==0x4479c8&&root->size>=0x17b8&&h(actor+0x2fe)==0x201&&
     w(actor+0x564)==0x21a&&!h(actor+0x640)&&phase<=1&&
     ((state==0x0801&&actor[0x2f7]==2&&w(actor+0x17b4)==20)||
      (state==0x0101&&!actor[0x2f7]&&w(actor+0x17b4)==12)||
      (v->model->motion_owner&&gh_r200_em1a_square_front_bound(v->model->motion_owner)));
  const int r200_triangle=bank==7&&v->part_index==-1&&v->model->work&&v->model->work->room==0x200&&
     root->original_vtable214==0x4479c8&&root->size>=0x17b8&&h(actor+0x2fe)==0x201&&
     r200_plain_em02_voice_owner(v)&&!actor[0x1650]&&state==0x0101&&phase<=1&&
     !actor[0x2f7]&&(w(actor+0x17b4)==24||w(actor+0x17b4)==12);
  /* 258D80 queues SoundNo before row600 for the genuine Give2E victim.
   * Keep the existing EM00 descriptor/sample and MT-variant contract. */
  const int r200_recoil=bank==8&&v->requested_bank==8&&v->part_index==-1&&
     gh_enemy_entry_model_is_r200(v->model)&&root->size>=0x17b8&&
     h(actor+0x640)==2&&w(actor+0x564)==0x200&&!actor[0x1650]&&
     state==0x1101&&phase<=1&&!actor[0x2f7]&&w(actor+0x17b4)==10&&
     h(actor+0x54a)>0&&h(actor+0x54a)<0x8000u;
  /*24CB70 issues SoundNo after C1 binds but before the first Step.
   * Authenticate that completed11-frame own invocation, not a sample
   * which the original caller has not taken yet. */
  const gh_actor_motion *r200_motion = v->model->motion_owner;
  const int r200_square_c1 =
      r200_motion && r200_motion->motion.frames == 11 &&
      gh_r200_square_parameters(&r200_motion->b, r200_motion->motion.offset, r200_motion->sequence_offset,
                                r200_motion->start_frame_bits, r200_motion->blend_frames,
                                r200_motion->flags) &&
      gh_actor_motion_matches_enemy_call(v->model->enemy_entry, r200_motion, 2, 1, 0);
  const int r200_square = bank == 7 && v->requested_bank == 7 && v->part_index == -1 && v->direct_request &&
                          r200_motion &&
                          (v->combat_profile ? gh_r200_square_resource(&r200_motion->b) : r200_square_c1);
  const gh_actor_motion *r200_long_reaction = v->model->motion_owner;
  const int r200_grab_reaction =
      bank == 7 && v->requested_bank == 7 && v->part_index == -1 && r200_long_reaction &&
      (v->combat_profile
           ? gh_r200_grab_resource(&r200_long_reaction->b)
           : (gh_r200_grab_bound(r200_long_reaction) &&
              r200_long_reaction->motion.offset == w(r200_long_reaction->b.resource + 0x7e0) &&
              r200_long_reaction->sequence_offset == w(r200_long_reaction->b.resource + 0x7e4)));
  if (!catapult && !r200_triangle && !r200_recoil && !r200_square && !r200_grab_reaction &&
      h(actor + 0x2fe) != 0x202 && !r103_em00_voice_actor(v) && !arena_em03 && !arena_em0a && !arena_boss &&
      !v->registered_reinforcement_rear)
    return 0;
  dependency=arena_boss?0x214:w(root->bytes+0x564);
  if(!dependency)return 0;
  const int east_reaction=r102_east_em27_voice(v,1,0)||r102_east_em27_voice(v,0x1101,0)||
      (v->combat_profile&&(r102_east_em27_voice(v,1,1)||r102_east_em27_voice(v,0x1101,1)));
  if(dependency==0x20f&&
     (!v->model->work||v->model->work->room!=0x101||v->part_index!=-1||
      root->original_vtable214!=0x4479c8||root->size<=0x1650||root->bytes[0x1650]!=6||
      !((state==0x0001&&phase<=1&&!root->bytes[0x2f7])||
        (state==0x0801&&phase<=1&&root->bytes[0x2f7]==2&&root->size>0x17b7&&
         w(root->bytes+0x17b4)==50&&!h(root->bytes+0x54a)))||
      !gh_enemy202_is_r101_em0f_stamp(h(root->bytes+0x640))))return 0;
  const unsigned stamp=root->size>0x1650?h(root->bytes+0x640):0;
  const int r101_wave4_reaction=v->model->work&&v->model->work->room==0x101&&
      v->part_index==-1&&root->original_vtable214==0x4479c8&&
      gh_enemy202_is_r101_wave4_stamp(stamp)&&root->bytes[0x1650]==6&&
      ((state==0x0001&&phase<=1&&!root->bytes[0x2f7])||
       (state==0x0101&&phase<=1&&!root->bytes[0x2f7]&&
        root->size>=0x17d0&&(w(root->bytes+0x17b4)==5||
         (w(root->bytes+0x17b4)==3&&w(root->bytes+0x17cc))))||
       (state==0x1d01&&phase==1&&root->bytes[0x2f7]==1));
  if(dependency==0x227&&!v->registered_reinforcement_rear&&!east_reaction&&!r101_wave4_reaction&&
     (!v->model->work||v->model->work->room!=0x101||v->part_index!=-1||
      v->model->root.size<0x642||h(v->model->root.bytes+0x640)!=9))return 0;
 }else if(!v->combat_profile)return 0;
 for(unsigned i=0;i<sizeof(profiles)/sizeof(*profiles);++i){
  if(dependency&&dependency!=profiles[i].dependency)continue;
  const unsigned gain=profiles[i].gains[program];
  const unsigned base_flags=profiles[i].dependency==0x20f?0x45u:0x10045u;
  const unsigned flags=program?base_flags:base_flags|((unsigned)profiles[i].variations<<8);
  if(w(p+0x10)!=gain*0x10001u||w(p+0x18)!=profiles[i].pitch_range||w(p+0x20)!=flags)continue;
  if(!sample||(w(sample)==profiles[i].offsets[program]&&w(sample+4)==11025))return 1;
 }
 return 0;
}
/* Original state71 timed program 11 exists for EM0A. The other R100
 * 0202 dependencies retain their original disabled-program path. */
static int em0a_timed_profile(const struct voice *v,int16_t bank,int16_t program,const uint8_t *p)
{
 return em0a_actor_bank(v,bank)&&v->requested_program==0x11&&program==0x11&&
        h(p+4)==12&&w(p+6)==0x023c0223&&h(p+0xe)==0x20&&
        w(p+0x10)==0x00500050&&w(p+0x14)==0x005a0040&&
        w(p+0x18)==0x0080ff80&&w(p+0x1c)==0x00070000&&
        w(p+0x20)==0x00050005&&w(p+0x24)==0x300;
}

/* EM02 selector71 SEQ frame50 selects logical bank1 program28.
 * Each admitted actor dependency supplies its own authenticated SES sample. */
static int enemy_state71_sequence_profile(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 if(!v->source_owner||bank<1||bank==2||bank==3||v->requested_program!=0x28||program!=0x28||
    !v->model||v->model->root.size<0x568||v->model->root.original_vtable214!=0x4479c8||
    h(v->model->root.bytes+0x2fe)!=0x202||h(p)!=(unsigned)bank||h(p+2)!=0x28||
    w(p+6)!=0x02500028||h(p+0xe)!=0x20||w(p+0x14)!=0x005a0040||
    w(p+0x18)!=0x00c8ff38||w(p+0x24)!=0x401||
    w(p+0x28)!=0xffff||w(p+0x2c))return 0;
 unsigned slot, gain, age, curve_preset=3;
 uint32_t offset;
 switch(w(v->model->root.bytes+0x564)){
 case 0x200:slot=15;gain=127;age=1;offset=13360;break;
 case 0x202:slot=16;gain=125;age=3;offset=15232;break;
 case 0x203:slot=17;gain=125;age=3;offset=23392;break;
 case 0x227:slot=16;gain=127;age=1;offset=0x97a0;curve_preset=1;break;
 default:return 0;
 }
 if(h(p+4)!=slot||w(p+0x10)!=gain*0x10001u||
    w(p+0x1c)!=(curve_preset<<16)||w(p+0x20)!=(age<<16|0x85u))return 0;
 return !sample||(w(sample)==offset&&w(sample+4)==11025&&w(sample+8)==0x5fcb80ff&&!w(sample+12));
}

static int r102_east_em27_voice(const struct voice *v,uint16_t state,unsigned phase)
{
 const gh_actor_model *model=v->model;
 if(!model||!model->work||model->work->room!=0x102||v->part_index!=-1)return 0;
 const gh_title_player_view *root=&model->root;
 const uint8_t *actor=root->bytes;
 return actor&&root->size>0x1650&&root->original_vtable214==0x4479c8&&
    h(actor+0x2fe)==0x202&&w(actor+0x564)==0x227&&h(actor+0x640)==4&&!actor[0x1650]&&
    h(actor+0x2f4)==state&&actor[0x2f6]==phase&&!actor[0x2f7];
}

static int r101_key_carrier_attack_voice(const struct voice *v,uint16_t state)
{
 const gh_actor_model *model=v->model;
 if(!model||!model->work||model->work->room!=0x101||v->part_index!=-1)return 0;
 const gh_title_player_view *root=&model->root;
 const uint8_t *actor=root->bytes;
 return actor&&root->size>0x1650&&root->original_vtable214==0x4479c8&&
    h(actor+0x2fe)==0x202&&w(actor+0x564)==0x227&&h(actor+0x640)==9&&actor[0x1650]==4&&
    h(actor+0x2f4)==state&&actor[0x2f6]==1&&!actor[0x2f7];
}

static int r105_em27_voice_source(const struct voice *v)
{
 if(!v->model||!v->model->work||v->model->work->room!=0x105||v->part_index!=-1)return 0;
 const gh_title_player_view *root=&v->model->root;
 return root->bytes&&root->size>=0x642&&root->original_vtable214==0x4479c8&&
    h(root->bytes+0x2fe)==0x202&&w(root->bytes+0x564)==0x227&&h(root->bytes+0x640)==2;
}

static int registered_em27_escape_counter_clip(const struct voice *v)
{
 const gh_actor_model *model=v->model;
 const int old_owner=r105_em27_voice_source(v)&&gh_enemy_entry_model_is_r105_em27(model);
 const int balcony=v->source_owner&&v->part_index==-1&&gh_enemy_entry_model_is_r103_balcony(model);
 if((!old_owner&&!balcony)||w(model->root.bytes+0x2f4)!=0x01011d01u||!model->motion_owner)return 0;
 const gh_actor_motion *m=model->motion_owner;
 const gh_actor_motion_invocation *c=&m->original_call;
 const gh_object_view *r=&model->enemy_entry->resource;
 if(!m->bound||!m->complete||!m->sequence_valid||m->b.model!=model||m->b.work!=model->work||
    m->b.resource!=r->bytes||m->b.resource_bytes!=r->file_extent||m->motion.bytes!=r->bytes||
    m->motion.size!=r->file_extent||m->b.borrowed_resource_owner||m->b.borrowed_resource_entry||
    m->b.borrowed_resource_handle||m->b.borrowed_resource_pools||m->b.borrowed_resource_snapshot_known||
    !c->complete||!c->release_previous||c->model!=model||c->work!=model->work||
    c->resource!=r->bytes||c->resource_bytes!=r->file_extent||c->motion_offset!=m->motion.offset||
    c->candidate_offset!=m->sequence_offset||c->start_frame_bits||c->blend_frames||c->flags||
    m->start_frame_bits||m->blend_frames||m->flags||r->file_extent<0x538)return 0;
 for(unsigned row=0x528;row<=0x530;row+=8)
    if(m->motion.offset==w(r->bytes+row)&&m->sequence_offset==w(r->bytes+row+4))return 1;
 return 0;
}

/* Keep legacy direct-profile callers on their original R105 domain. */
static int r105_escape_counter_clip(const struct voice *v)
{
 return r105_em27_voice_source(v)&&gh_enemy_entry_model_is_r105_em27(v->model)&&
    registered_em27_escape_counter_clip(v);
}

static const uint8_t *r104_em03_voice_actor(const struct voice *v)
{
 const gh_actor_model *m=v->model;
 if(!v->source_owner||!m||!m->work||m->work->room!=0x104||
    !m->root.bytes||m->root.size<=0x1651||m->root.original_vtable214!=0x4479c8)return NULL;
 const uint8_t *p=m->root.bytes;
 return h(p+0x2fe)==0x203&&w(p+0x564)==0x250&&w(p+0x1644)==0x80000&&
    !h(p+0x640)&&!p[0x1650]&&!p[0x1651]?p:NULL;
}
/* R202's 251 maps to the same EM50 bank as 250. Capture the actual
 * Take at 208F84 before Move replaces C1 and starts hit/death motion. */
static int r202_take_start(const gh_actor_model *model)
{
 if(!model||!model->work||model->work->room!=0x202||!model->root.bytes||
    model->root.size<0x186c||w(model->root.bytes+0x564)!=0x251||
    !gh_enemy_entry_model_has_registered_resource(model))return 0;
 return model->motion_owner&&model->motion_owner->b.model==model&&
    gh_r202_square_result(model->motion_owner,model->root.bytes);
}
/* 208F84 queues the original EM50 impact2A; SES selects2A/2B before
 * 2CE1D8 mode2 duplicate-age processing. Keep the live owner/bank contract. */
static int em50_take_profile(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *row,const uint8_t *sample)
{
 if(bank!=1||v->requested_bank!=1||v->requested_program!=0x2a||
    v->part_index!=-1||(!r104_em03_voice_actor(v)&&!(v->r202_take&&v->model&&v->direct_request&&
    v->source_owner&&gh_enemy_entry_model_has_registered_resource(v->model)))||(program!=0x2a&&program!=0x2b))return 0;
 const int alternate=program==0x2b;
 return h(row)==1&&h(row+2)==(unsigned)program&&
    w(row+4)==(0x0321001eu+(unsigned)alternate)&&w(row+8)==0x50&&
    w(row+12)==0x00210000&&w(row+16)==0x007d007d&&w(row+20)==0x005a0040&&
    w(row+24)==(alternate?0x0080fe00u:0x0080ff80u)&&w(row+28)==0x00ff0000&&
    w(row+32)==(alternate?0x00010005u:0x00010105u)&&w(row+36)==0x300&&
    w(row+40)==0xffff&&!w(row+44)&&
    (!sample||(w(sample)==(alternate?0x6270u:0u)&&w(sample+4)==16000&&
              w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
}

#include "game_actor_motion_r200_em1a_group.h"
static int heavy_recoil_voice_source(const struct voice *v);
#include "game_actor_motion_r200_em1a_combat.h"
#include "game_actor_motion_r200_em1a_pair.h"
static int r200_em1a_hold58_f6_birth(const struct voice *);
static int r200_em1a_hold58_f6_profile(const struct voice *,const uint8_t *);
static int r200_em1a_combat_birth(const struct voice *);
static int r204_md0_attack_voice_live(const struct voice *);
static int r204_far_attack_voice_live(const struct voice *);
static int r204_far_attack_voice(const struct voice *,const gh_sequence_sound_proof *,const uint8_t *);
static int r204_md0_attack_voice(const struct voice *,const gh_sequence_sound_proof *,const uint8_t *);
static int r204_unarmed_death_voice_live(const struct voice *);
static int r201_pair_death_live(const struct voice *);
static int r204_3b7_armed_live(const struct voice *);
static int r204_3b7_armed_voice(const struct voice *,const gh_sequence_sound_proof *,const uint8_t *);
static int r200_em1a_combat_live(const struct voice *);
static int r200_em1a_combat_pcm(const struct voice *, int, int, const uint8_t *, const uint8_t *);
static int r200_em00_wait_birth(const struct voice *);
static int r200_em1a_group_wait_birth(const struct voice *);
static int r200_em1a_group_wait_live(const struct voice *);

/* Authored R100 north EM00, after the original Give27 power80 lethal hit. */
static const uint8_t *r100_stamp10_heavy_recoil_voice_actor(const struct voice *v)
{
 const gh_actor_model *model=v->model;
 if(!v->source_owner||v->part_index!=-1||!model||!model->work||model->work->room!=0x100||
    !model->root.bytes||model->root.size<0x17b8||model->root.original_vtable214!=0x4479c8)
  return NULL;
 const uint8_t *actor=model->root.bytes;
 return h(actor+0x2fe)==0x202&&w(actor+0x564)==0x200&&h(actor+0x640)==10&&
    actor[0x1650]==5&&w(actor+0x16c4)==6&&!h(actor+0x54a)&&w(actor+0x17b4)==80?actor:NULL;
}

/* EM02 row530 is the original west31 counter after the real arg1D escape. */
static int r100_stamp31_counter_voice_actor(const struct voice *v)
{
 const gh_actor_model *model=v->model;
 const gh_title_player_view *root=model?&model->root:NULL;
 const uint8_t *actor=root?root->bytes:NULL;
 return v->source_owner&&v->part_index==-1&&model&&model->work&&model->work->room==0x100&&
    actor&&root->size>=0x16c8&&root->original_vtable214==0x4479c8&&
    w(actor+0x214)==0x4479c8&&h(actor+0x2fe)==0x202&&w(actor+0x564)==0x200&&
    h(actor+0x640)==31&&!actor[0x1650]&&!w(actor+0x16c4)&&w(actor+0x2f4)==0x01011d01u;
}

/* The original R200 EM0C sound operation authenticates the same acquired
 * occurrence2 model and immutable request, rather than the actor's later AI. */
static int r200_em0c_cue_owner(const struct voice *v)
{
 return v->source_owner&&v->part_index==-1&&v->model&&
    gh_enemy_entry_model_is_r200(v->model)&&
    v->model->enemy_entry->request.dependency_kind==0x20c;
}

/* 437980[0] -> 21FF40. Both SEQs publish literal local 5 at frames
 * 15, 23, 29 and 36. The first Give clears +16D4:400 at frame 18.
 * Qualify the registered C1 and record instead of relying on that bit.
 * The caller has already resolved logical bank 1 through the live registry. */
static int md0_combo5_origin(const struct voice *v,const gh_sequence_sound_proof *o)
{
 const gh_actor_model *model=v->model;
 if(!o||!model||o->model!=model||v->part_index!=-1||v->requested_program!=5||
    o->bank!=1||o->source_bank!=1||o->source_program!=5||o->program!=5||
    o->source_flags||o->variations||o->resource_bytes<0x144||
    !gh_enemy_entry_model_is_default_counter(model)||!gh_enemy_entry_model_has_registered_resource(model))return 0;
 const gh_actor_motion *m=model->motion_owner;
 const gh_enemy_entry *entry=model->enemy_entry;
 const uint8_t *p=model->root.bytes,*r=o->resource;
 if(!m||!entry||!r||r!=entry->resource.bytes||o->resource_bytes!=entry->resource.file_extent||
    entry->request.dependency_kind!=0x200||entry->initialize.model.occurrence||
    w(p+0x2f4)!=0x11600u||w(p+0x564)!=0x200||w(p+0x6ec)||p[0x17c3]>1||
    m->motion.offset!=w(r+0x138)||o->sequence_offset!=m->sequence_offset||
    (o->sequence_offset!=w(r+0x13c)&&o->sequence_offset!=w(r+0x140)))return 0;
 const gh_actor_motion_invocation *call=&m->original_call;
 return call->complete&&call->release_previous&&call->model==model&&call->work==model->work&&
    call->resource==r&&call->resource_bytes==o->resource_bytes&&call->motion_offset==m->motion.offset&&
    call->candidate_offset==o->sequence_offset&&!call->start_frame_bits&&!m->start_frame_bits&&
    call->blend_frames==10&&m->blend_frames==10&&call->flags==m->flags&&m->flags==2u*p[0x17c3];
}

static int r100_stamp10_direct5_actor(const struct voice *v)
{
 const gh_actor_model *model=v->model;
 const gh_title_player_view *root=model?&model->root:NULL;
 const uint8_t *actor=root?root->bytes:NULL;
 return actor&&root->size>=0x16d8&&model->work&&model->work->room==0x100&&
    v->part_index==-1&&root->original_vtable214==0x4479c8&&
    h(actor+0x2fe)==0x202&&w(actor+0x564)==0x200&&h(actor+0x640)==10&&
    actor[0x1650]==5&&w(actor+0x16c4)==6&&w(actor+0x2f4)==0x00011600u&&
    (w(actor+0x16d4)&0x400u);
}

/* 241F58's D60 record at frame4 resolves original20F SES4/5.
 * Pending PCM keeps the admitted resource witness after the C1 changes. */
static int r303_partner_voice_owner(const gh_actor_model *m)
{
 if(!m||!gh_enemy_entry_model_is_registered(m)||!gh_enemy_entry_model_has_registered_resource(m)||
    !m->work||!m->enemy_entry||m->root.size<0x186c)return 0;
 const gh_enemy_entry *e=m->enemy_entry;const uint8_t *p=m->root.bytes;
 return gh_enemy278_is_r303_partner(&e->request,m->work->room)&&m==&e->initialize.model.model&&
    e->initialize.model.occurrence==1&&m->part_count==29&&w(p+0x1644)==e->request.flags&&
    w(p+0x1648)==0x20f&&!w(p+0x164c)&&p[0x1650]==13&&p[0x1651]==1&&
    w(p+0x564)==0x20f&&p[0x17c3]<=1;
}
static int r303_partner_voice_live(const struct voice *v)
{
 if(!v->registered_r303_partner||!r303_partner_voice_owner(v->model)||v->part_index!=-1||v->requested_program!=4)return 0;
 const gh_enemy_entry *e=v->model->enemy_entry;const gh_object_view *r=&v->r303_partner_resource;
 const gh_game_objects *holder=e->resource_from_room?e->b.room_objects:e->b.global_objects;
 return holder&&r->bytes==e->resource.bytes&&r->file_extent_known&&r->file_extent==e->resource.file_extent&&
   r->file_extent<=r->size&&r->bytes==v->sequence_resource&&
   !gh_game_objects_validate_source(holder,&r->source,r->bytes,r->file_extent);
}
static int r303_partner_voice_origin(const gh_actor_model *m,int32_t part,int16_t program,
 const gh_sequence_sound_proof *o,const void *key)
{
 if(!o||!r303_partner_voice_owner(m)||o->model!=m||part!=-1||program!=4||
    o->source_bank!=1||o->bank!=1||o->source_program!=4||o->program!=4||o->source_flags||o->variations||o->record_index)return 0;
 const gh_actor_motion *motion=m->motion_owner;const gh_enemy_entry *e=m->enemy_entry;
 const uint8_t *p=m->root.bytes,*r=o->resource;
 if(!motion||key!=&motion->pending_sound||w(p+0x2f4)!=0x17b00||motion->b.model!=m||
    motion->b.work!=m->work||r!=e->resource.bytes||motion->b.resource!=r||o->resource_bytes!=e->resource.file_extent||
    motion->b.resource_bytes!=o->resource_bytes||o->resource_bytes<0xd68||
    !motion->bound||!motion->complete||!motion->sequence_valid||motion->motion.offset!=w(r+0xd60)||
    o->sequence_offset!=w(r+0xd64)||motion->sequence_offset!=o->sequence_offset||
    h(motion->pending_sound.sequence_record)!=4)return 0;
 const gh_actor_motion_invocation *call=&motion->original_call;
 return call->complete&&!call->release_previous&&call->model==m&&call->work==m->work&&call->resource==r&&
    call->resource_bytes==o->resource_bytes&&call->motion_offset==motion->motion.offset&&call->candidate_offset==o->sequence_offset&&
    !call->start_frame_bits&&!motion->start_frame_bits&&!call->blend_frames&&!motion->blend_frames&&
    call->flags==motion->flags&&motion->flags==2u*p[0x17c3];
}

static int r101_em0f_local_live(const struct voice *);
static int r101_em0f64_sequence_voice(const struct voice *);
/* R200's real EM00 placement uses EM01.DAT's original MD0 table.
 *21A654 selects12C/150/1AC/21C/144/18C/19C, then21F660 selects
 *the normal(+4) or Heat(+8) SEQ. Their local4/6 records share the
 *already verified EM00 descriptor/PCM family below. */
/* AT07 exchanges EM01's MD0 actor to EM27's local bank. Only the
 * original seven default attack pairs may issue these cues; a captured
 * finite voice subsequently follows its resource epoch, not its old C1. */
static int r200_at07_em27_attack_local(const struct voice *v, int16_t bank, unsigned request)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !model->work || model->work->room != 0x200 || !gh_enemy_entry_model_is_r200(model) ||
      !gh_enemy_entry_model_has_registered_resource(model) || model != &e->initialize.model.model ||
      model->root.bytes != e->object.view.bytes || model->root.size < 0x17c4 ||
      !gh_enemy201_is_r200_entry(&e->request, 0x200) || e->request.entry_number != 0x15 ||
      e->request.dependency_kind != 0x200 || e->request.dependency_flags != 1 ||
      e->request.flags != 0x40000000u || e->request.appearance || h(model->root.bytes + 0x2fe) != 0x201 ||
      h(model->root.bytes + 0x640) != 0x15 || w(model->root.bytes + 0x564) != 0x227 ||
      v->part_index != -1 || bank != v->requested_bank || bank < 1 || bank == 2 || bank == 3 ||
      (request != 4 && request != 6) || !v->sequence_local_attack ||
      v->sequence_resource != e->resource.bytes || !e->resource.file_extent_known ||
      e->resource.file_extent != 5101120u)
    return 0;
  if (v->combat_profile)
    return 1;
  gh_sequence_sound_proof origin;
  if (!gh_r200_at07_goto_binding(&m->b) || m->b.model != model || v->request_key != &m->pending_sound ||
      !gh_actor_motion_sequence_sound_proof(&m->pending_sound, &origin) || origin.model != model ||
      origin.resource != e->resource.bytes || origin.resource_bytes != e->resource.file_extent ||
      origin.source_bank != 1 || origin.source_program != request || origin.source_flags ||
      origin.variations || origin.sequence_offset != m->sequence_offset ||
      w(model->root.bytes + 0x2f4) != 0x00011500u || m->start_frame_bits || m->blend_frames != 10 ||
      m->flags != 2u * model->root.bytes[0x17c3] || !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0))
    return 0;
  static const unsigned rows[][2] = {{0x12c, 31}, {0x150, 45}, {0x1ac, 51}, {0x21c, 70},
                                     {0x144, 43}, {0x18c, 31}, {0x19c, 34}};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); ++i) {
    const unsigned row = rows[i][0];
    if (m->motion.frames == rows[i][1] && m->motion.offset == w(e->resource.bytes + row) &&
        (m->sequence_offset == w(e->resource.bytes + row + 4) ||
         m->sequence_offset == w(e->resource.bytes + row + 8)))
      return 1;
  }
  return 0;
}

static int r200_em00_short_grab_local_source(const struct voice *v, int16_t bank, unsigned request)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  if (!v || bank != 8 || v->requested_bank != 8 || (request != 4 && request != 6) || v->part_index != -1 ||
      v->direct_request || !t || !gh_r200_em00_short_grab_resource(&t->b) || !t->bound || !t->complete ||
      !t->sequence_valid || v->request_key != &t->pending_sound)
    return 0;
  const uint8_t *p = m->root.bytes;
  unsigned index = 0, frame = 6;
  if (w(p + 0x2f4) == 0x14b00u) {
    if (request != 6 || !gh_r200_em00_short_catch_bound(t))
      return 0;
  } else if (w(p + 0x2f4) == 0x14d00u) {
    if (t->motion.frames != 96 ||
        !gh_r200_em00_short_grab_parameters(&t->b, t->motion.offset, t->sequence_offset,
                                            t->start_frame_bits, t->blend_frames, t->flags) ||
        !gh_actor_motion_matches_enemy_call(m->enemy_entry, t, 0, 1, 0))
      return 0;
    index = request == 4 ? 1 : 2;
    frame = request == 4 ? 2 : 25;
  } else
    return 0;
  gh_sequence_sound_proof o = {0};
  uint8_t literal[12] = {0};
  literal[0] = (uint8_t)frame;
  literal[2] = (uint8_t)request;
  literal[8] = 1;
  return gh_actor_motion_sequence_sound_proof(&t->pending_sound, &o) && o.model == m &&
         o.resource == t->b.resource && o.resource_bytes == t->b.resource_bytes &&
         o.sequence_offset == t->sequence_offset && o.record_index == index && o.source_bank == 1 &&
         o.source_program == request && !o.source_flags && !o.variations && o.bank == 1 &&
         o.program == (int)request && !memcmp(t->pending_sound.sequence_record, literal, 12);
}
static int r200_em00_attack_local_source(const struct voice *v, int16_t bank, unsigned request)
{
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (bank != 8 || v->requested_bank != 8 || v->part_index != -1 || (request != 4 && request != 6) || !m ||
      !e || !model->work || model->work->room != 0x200 || m->b.model != model ||
      !gh_enemy_entry_model_is_r200(model) || !gh_enemy_entry_model_has_registered_resource(model) ||
      !gh_enemy201_is_r200_entry(&e->request, 0x200) ||
      e->request.dependency_kind != 0x200 || e->request.appearance || e->request.flags ||
      e->request.dependency_flags || model != &e->initialize.model.model ||
      model->root.bytes != e->object.view.bytes || model->root.size <= 0x17c3 ||
      h(model->root.bytes + 0x2fe) != 0x201 || h(model->root.bytes + 0x640) != e->request.entry_number ||
      model->root.bytes[0x1651] != e->request.entry_number ||
      model->root.bytes[0x1650] || w(model->root.bytes + 0x564) != 0x200 ||
      m->b.resource != e->resource.bytes || m->b.resource_bytes != e->resource.file_extent ||
      e->resource.file_extent != 5101120u || m->b.borrowed_resource_owner || m->b.borrowed_resource_entry ||
      m->b.borrowed_resource_pools || m->b.borrowed_resource_handle ||
      m->b.borrowed_resource_snapshot_known)
    return 0;
  /* The existing finite/combat receipt owns subsequent PCM/age/stop work;
  * it must not depend on the actor still running this attack C1. */
  if (v->combat_profile)
    return 1;
  gh_sequence_sound_proof origin;
  if (v->request_key != &m->pending_sound ||
      !gh_actor_motion_sequence_sound_proof(&m->pending_sound, &origin) || origin.model != model ||
      origin.resource != e->resource.bytes || origin.resource_bytes != e->resource.file_extent ||
      origin.source_bank != 1 || origin.source_program != request || origin.variations ||
      (origin.source_flags & ~0x80u) || origin.borrowed_grab_impact || origin.borrowed_r104_pair ||
      origin.sequence_offset != m->sequence_offset || w(model->root.bytes + 0x2f4) != 0x00011500u ||
      model->root.bytes[0x17c3] > 1 || m->start_frame_bits || m->blend_frames != 10 ||
      m->flags != 2u * model->root.bytes[0x17c3] || !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0))
    return 0;
  static const unsigned rows[][2] = {{0x12c, 31}, {0x150, 45}, {0x1ac, 51}, {0x21c, 70},
                                     {0x144, 43}, {0x18c, 31}, {0x19c, 34}};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); i++) {
    const unsigned row = rows[i][0];
    if (m->motion.frames == rows[i][1] && m->motion.offset == w(e->resource.bytes + row) &&
        (m->sequence_offset == w(e->resource.bytes + row + 4) ||
         m->sequence_offset == w(e->resource.bytes + row + 8)))
      return 1;
  }
  return 0;
}

static int enemy_attack_sequence_profile(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 /* Original EM0C attack rows1EF0/1F00 request local bank1/program4.
  * 2CB418 resolves dependency20C to loaded bank10; the descriptor selects
  * 4 or5 before shared2CBF78 duplicate suppression. No mutable AI gate. */
 if(bank==10&&(program==4||program==5)&&v->source_owner&&v->requested_bank==10&&
    v->requested_program==4&&r200_em0c_cue_owner(v)){
  const unsigned alternate=program==5;
  return w(p)==((uint32_t)program<<16|10u)&&w(p+4)==0x022a0003u+alternate&&
     w(p+8)==0x250u&&w(p+12)==0x00200000u&&
     w(p+16)==(alternate?0x00730073u:0x007d007du)&&w(p+20)==0x005a0040u&&
     !w(p+24)&&w(p+28)==0x00060000u&&
     w(p+32)==(alternate?0x00010085u:0x00010185u)&&w(p+36)==0x400u&&
     w(p+40)==0xffffu&&!w(p+44)&&
     (!sample||(w(sample)==(alternate?0xc660u:0xbbd0u)&&w(sample+4)==11025u&&
                 w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
 }
 const int16_t request=v->requested_program;
 const gh_actor_model *model=v->model;
 if(bank==1&&(program==8||program==9)&&v->requested_bank==1&&request==8&&v->source_owner&&
    v->part_index==-1&&model&&model->work&&model->work->room==0x200&&
    model->root.bytes&&model->root.size>=0x17b8&&model->root.original_vtable214==0x4479c8){
  /* 25F08C plays the local EM1A death cue after the original pose bind. */
  const uint8_t *actor=model->root.bytes;
  if(h(actor+0x2fe)==0x201&&w(actor+0x564)==0x21a&&!h(actor+0x640)&&!actor[0x1650]&&
     !h(actor+0x54a)&&w(actor+0x17b4)==80&&h(actor+0x2f4)==0x0102&&
     actor[0x2f6]<=1&&!actor[0x2f7]){
   const unsigned alternate=program==9;
   return w(p)==((uint32_t)program<<16|1u)&&w(p+4)==0x012e0006u+alternate&&w(p+8)==0x25fu&&
      w(p+12)==0x00200000u&&w(p+16)==(alternate?0x00730073u:0x00780078u)&&w(p+20)==0x005a0040u&&
      w(p+24)==0x0064ff38u&&!w(p+28)&&w(p+32)==(alternate?0x00010045u:0x00010145u)&&
      w(p+36)==0x400u&&w(p+40)==0xffffu&&!w(p+44)&&
      (!sample||(w(sample)==(alternate?0x88c0u:0x5b00u)&&w(sample+4)==11025&&
        w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
  }
 }
 if(bank==1&&v->requested_bank==1&&request==0x0c&&(program==0x0c||program==0x0d)&&
    v->part_index==-1&&heavy_recoil_voice_source(v)&&v->model->work->room==0x200){
  const uint8_t *actor=v->model->root.bytes;
  if(w(actor+0x564)!=0x21a||h(actor+0x640))return 0;
  const unsigned alternate=program==0x0d;
  return w(p)==((uint32_t)program<<16|1u)&&w(p+4)==0x012e000au+alternate&&w(p+8)==0x255u&&
      w(p+12)==0x00200000u&&w(p+16)==(alternate?0x007d007du:0x00780078u)&&w(p+20)==0x005a0040u&&
      w(p+24)==0x0064ff9cu&&w(p+28)==0x00020000u&&w(p+32)==(alternate?0x00010045u:0x00010145u)&&
      w(p+36)==0x400u&&w(p+40)==0xffffu&&!w(p+44)&&
      (!sample||(w(sample)==(alternate?0xd9b0u:0xb590u)&&w(sample+4)==11025&&
        w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
 }
 if(bank==1&&v->requested_bank==1&&request==0x28&&(program==0x28||program==0x29)&&
    v->source_owner&&v->part_index==-1&&v->model&&v->model->work&&
    (v->model->work->room==0x104||v->model->work->room==0x202)&&
    v->model->root.bytes&&v->model->root.size>=0x300&&
    v->model->root.original_vtable214==0x41d220&&h(v->model->root.bytes+0x2fe)==0x100){
  /* 109928 plays the resolved EM50 cue at the struck player's position. */
  const uint32_t alternate=(uint32_t)(program-0x28);
  return w(p)==(((uint32_t)program<<16)|1u)&&w(p+4)==0x0321001cu+alternate&&
    w(p+8)==0x50&&w(p+12)==0x00210000u&&w(p+16)==0x007d007du&&w(p+20)==0x005a0040u&&
    w(p+24)==0x0080ff00u&&w(p+28)==0x00ff0000u&&w(p+32)==(alternate?0x00010005u:0x00010105u)&&
    w(p+36)==0x300u&&w(p+40)==0xffffu&&!w(p+44)&&
    (!sample||(w(sample)==(alternate?0x3c820u:0x39f80u)&&w(sample+4)==18000u&&
               w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
 }
 const uint8_t *boss=r103_boss_voice_actor(v);
 const unsigned boss_state=boss?h(boss+0x2f4):0;
 /* Original 24FFB4/24FFE0 uses EM0A's own fixed local0C descriptor,
  * not EM00's pitched sample11. Same existing mono ADPCM transport. */
 const gh_actor_motion *recoil=model?model->motion_owner:NULL;
 if(request==0x0c&&program==0x0c&&v->source_owner&&v->part_index==-1&&
    recoil&&recoil->b.model==model&&
    (gh_actor_motion_registered_em0a_recoil(&recoil->b)||gh_actor_motion_registered_em0a_fall(&recoil->b)||
     gh_actor_motion_registered_em0a_recover(&recoil->b))&&
    em0a_actor_bank(v,bank)&&v->requested_bank==bank)
  return w(p)==(0x000c0000u|(uint16_t)bank)&&w(p+4)==0x012e000au&&w(p+8)==0x25au&&
    w(p+12)==0x00200000u&&w(p+16)==0x00730073u&&w(p+20)==0x005a0040u&&
    !w(p+24)&&w(p+28)==0x00020000u&&w(p+32)==0x00010045u&&
    w(p+36)==0x400u&&w(p+40)==0xffffu&&!w(p+44)&&
    (!sample||(w(sample)==0x14ea0u&&w(sample+4)==11025&&w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
 if(!r104_em03_voice_actor(v)&&request==0x0c&&program==0x0c&&bank>=1&&bank!=2&&bank!=3&&v->requested_bank==bank){
  const int west=r100_stamp10_heavy_recoil_voice_actor(v)!=NULL||
      (v->source_owner&&v->part_index==-1&&recoil&&recoil->b.model==model&&
       (gh_actor_motion_registered_em00_recoil(&recoil->b)||
        (gh_actor_motion_registered_arena_recoil(&recoil->b)&&w(model->root.bytes+0x564)==0x200)));
  return v->source_owner&&(heavy_recoil_voice_source(v)||(!v->model&&v->combat_profile))&&
    w(p)==(0x000c0000u|(uint16_t)bank)&&w(p+4)==0x012e000bu&&w(p+8)==0x255u&&
     w(p+12)==0x00200000u&&w(p+16)==(west?0x00690069u:0x007d007du)&&w(p+20)==0x005a0040u&&
    w(p+24)==0x0064ff9cu&&w(p+28)==0x00020000u&&w(p+32)==0x00010045u&&
    w(p+36)==0x400u&&w(p+40)==0xffffu&&!w(p+44)&&
     (!sample||(w(sample)==(west?0xd0e0u:0x194b0u)&&w(sample+4)==11025&&w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
 }
 if(boss&&v->source_owner&&!boss[0x2f7]&&
    ((boss_state==0x6c00&&boss[0x2f6]==1)||
     (boss_state==0x3b00&&(boss[0x2f6]==3||boss[0x2f6]==5)))&&
    v->part_index==-1&&bank>=1&&bank!=2&&bank!=3&&v->requested_bank==bank&&request==0x21&&program==0x21){
  return w(p)==(0x00210000u|(uint16_t)bank)&&w(p+4)==0x04230018u&&w(p+8)==0x264u&&
    w(p+12)==0x00210000u&&w(p+16)==0x00320032u&&w(p+20)==0x005a0040u&&!w(p+24)&&
    w(p+28)==0x00ff0000u&&w(p+32)==0x00010005u&&!w(p+36)&&w(p+40)==0xffffu&&!w(p+44)&&
    (!sample||(w(sample)==0xb0b0u&&w(sample+4)==14000&&w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
 }
 const uint8_t *charge=r104_em03_voice_actor(v);
 if(!charge&&request==55&&program==55&&v->source_owner&&!v->direct_request&&v->model&&
    gh_actor_motion_bound_r202_brace(v->model->motion_owner)&&w(v->model->root.bytes+0x2f4)==0x12100)
  charge=v->model->root.bytes;
 if(!charge&&v->source_owner&&!v->direct_request&&v->model&&v->model->root.bytes&&v->model->root.size>=0x2f8&&
    h(v->model->root.bytes+0x2f4)==0x4c00&&
    gh_actor_motion_bound_r202_hold(v->model->motion_owner,v->model->root.bytes[0x2f6]))
  charge=v->model->root.bytes;
 /* Deferred PCM setup can observe the newly opened reaction at phase 3. */
 const uint16_t em03_state=charge?h(charge+0x2f4):0;
 const unsigned em03_phase=charge?charge[0x2f6]:0;
 const int em03_hit=(em03_state==0x0101||em03_state==0x0001)&&em03_phase<=3;
 const int em03_grab=em03_state==0x4b00&&em03_phase==1;
 const int em03_guard=em03_state==0x6900&&em03_phase<=1&&charge[0x2f7]<=1;
 const int em03_turn=em03_state==0x0800&&em03_phase==1&&charge[0x2f7]<=1;
 const int em03_selector21=em03_state==0x2100&&em03_phase==1;
 const int em03_recoil=em03_state==0x0301&&em03_phase<=1&&v->model->root.size>=0x17b8&&
    w(charge+0x17b4)==80&&(w(charge+0x16d0)&0x1000u);
 const int em03_getup=em03_state==0x0d01&&em03_phase<=1&&v->model->root.size>=0x17b8&&
    (w(charge+0x17b4)==80||w(charge+0x17b4)==24||w(charge+0x17b4)==12);
 const int em03_melee=(em03_state==0x1500||em03_state==0x4500)&&em03_phase==1;
 const int em03_wide=em03_state==0x4500&&em03_phase==1;
 const int em03_hold=em03_state==0x4c00&&
     (em03_phase==1||em03_phase==3||em03_phase==5);
 /* 253DE8 emits the local take cue after creating the mirrored impact. */
 const int em03_knockdown=em03_state==0x0701&&em03_phase<=1&&v->model->root.size>=0x17b8&&
     w(charge+0x17b4)==24;
 /* Rear evade SEQ 2C9900 frame 23 uses AE, normalized to local 11. */
 const int em03_rear=em03_state==0x0a00&&em03_phase==1&&charge[0x2f7]<=1;
 const int em03_approach=em03_state==0x0500&&em03_phase==1;
 /* Chase row 1900 emits AA, remapped to local program 17. */
 const int em03_chase=em03_state==0x0700&&em03_phase==1&&charge[0x2f7]==1;
 const int r202_stun=v->registered_r202_reaction&&v->direct_request&&!request&&(!v->model||!v->model->enemy_entry||!v->model->enemy_entry->request.entry_number);
 if((r202_stun||(charge&&(em03_turn||em03_guard||((em03_hit||em03_grab||em03_hold||em03_selector21||em03_melee||em03_recoil||em03_getup||em03_knockdown)&&!charge[0x2f7]))&&
    !h(charge+0x424)))&&v->part_index==-1&&v->requested_bank==1&&bank==1){
  if(request==35&&(program==35||program==36)){
   const unsigned variation=(unsigned)(program-35);
   return w(p)==(((uint32_t)program<<16)|1u)&&w(p+4)==0x0220001au+variation&&w(p+8)==0x246u&&
      w(p+12)==0x00200000u&&w(p+16)==0x00550055u&&w(p+20)==0x005a0040u&&
      w(p+24)==0x0080ff00u&&!w(p+28)&&w(p+32)==(variation?0x00010005u:0x00010105u)&&
      w(p+36)==0x300u&&w(p+40)==0xffffu&&!w(p+44)&&
      (!sample||(w(sample)==(variation?0x47730u:0x46270u)&&w(sample+4)==16000u&&
                 w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
  }
  if(em03_wide&&request==program&&(program==45||program==51)){
   const int impact=program==45;
   return w(p)==(((uint32_t)program<<16)|1u)&&w(p+4)==(impact?0x03220020u:0x02230022u)&&
      w(p+8)==(impact?0x250u:0x246u)&&w(p+12)==0x00200000u&&
      w(p+16)==0x007d007du&&w(p+20)==0x005a0040u&&w(p+24)==(impact?0x0080ff80u:0x01000100u)&&
      !w(p+28)&&w(p+32)==0x00010005u&&w(p+36)==0x300u&&w(p+40)==0xffffu&&!w(p+44)&&
      (!sample||(w(sample)==(impact?0x32280u:0x43530u)&&w(sample+4)==16000u&&
                 w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
  }
  if(em03_state==0x1500&&em03_melee&&(program==30||program==31)&&request==program){
   const unsigned alternate=(unsigned)(program-30);
   return w(p)==(((uint32_t)program<<16)|1u)&&w(p+4)==0x021f0017u+alternate&&w(p+8)==0x246u&&
      w(p+12)==0x00200000u&&w(p+16)==0x005f005fu&&w(p+20)==0x005a0040u&&
      w(p+24)==0x0080ff00u&&!w(p+28)&&w(p+32)==0x00010005u&&w(p+36)==0x300u&&
      w(p+40)==0xffffu&&!w(p+44)&&
      (!sample||(w(sample)==(alternate?0x52a90u:0x51790u)&&w(sample+4)==16000u&&
                 w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
  }
  if(em03_recoil&&request==12&&program==12){
   return w(p)==0x000c0001u&&w(p+4)==0x012e000cu&&w(p+8)==0x255u&&
      w(p+12)==0x00200000u&&w(p+16)==0x00780078u&&w(p+20)==0x005a0040u&&
      w(p+24)==0x0064ff9cu&&w(p+28)==0x00020000u&&w(p+32)==0x00010045u&&
      w(p+36)==0x400u&&w(p+40)==0xffffu&&!w(p+44)&&
      (!sample||(w(sample)==0x1f1b0u&&w(sample+4)==11025u&&
                w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
  }
  if(em03_selector21&&request==55&&program==55){
   /* em50.ses row 55 is called by SEQ 2DBBC0 at frame 13. */
   return w(p)==0x00370001u&&w(p+4)==0x03250025u&&w(p+8)==0x250u&&
      w(p+12)==0x00200000u&&w(p+16)==0x00410041u&&w(p+20)==0x005a0040u&&
      w(p+24)==0x0100ff00u&&!w(p+28)&&w(p+32)==0x00010005u&&w(p+36)==0x300u&&
      w(p+40)==0xffffu&&!w(p+44)&&
      (!sample||(w(sample)==0x4bfc0u&&w(sample+4)==16000u&&
                w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
  }
  if((r202_stun||em03_hit||em03_knockdown||(em03_hold&&em03_phase==5))&&request==0&&program>=0&&program<=2){
   const unsigned variation=(unsigned)program;
   static const uint32_t samples[]={0x17350u,0x17cb0u,0x18430u};
   return w(p)==((variation<<16)|1u)&&w(p+4)==0x02280000u+variation&&
      w(p+8)==0x255u&&w(p+12)==0x00200000u&&
      w(p+16)==(variation?0x007f007fu:0x00780078u)&&w(p+20)==0x005a0040u&&
      w(p+24)==0x00c8ff38u&&w(p+28)==0x00010000u&&
      w(p+32)==(variation?0x00010045u:0x00010245u)&&w(p+36)==0x400u&&
      w(p+40)==0xffffu&&!w(p+44)&&
      (!sample||(w(sample)==samples[variation]&&w(sample+4)==11025u&&
                 w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
  }
 }
 const int approach_voice=charge&&em03_state==0x0b00&&charge[0x2f7]<=1;
 const int em03_combo=em03_state==0x1600&&em03_phase==1;
 if(charge&&(em03_combo||(em03_melee&&!h(charge+0x424))||(em03_hold&&em03_phase==3))&&
    !charge[0x2f7]&&v->part_index==-1&&
    v->requested_bank==1&&bank==1&&request==4&&program>=4&&program<=6){
  return em50_four_pcm(bank,program,p,sample);
 }
 if(charge&&(!charge[0x2f7]||approach_voice||em03_turn||em03_rear||em03_chase||
    (program==17&&v->r104_footstep_queued))&&v->part_index==-1&&v->requested_bank==1&&
    bank==1&&request==program){
  const uint16_t state=h(charge+0x2f4);
  const unsigned phase=charge[0x2f6];
  /* Program17 is explicit in the charge and is also dep0250's normalized AA footstep. */
  /* Original 212310 binds row 18F8. SEQ 2B8800 uses AA while facing the player. */
  if(program==17&&((!state&&phase==3&&!h(charge+0x3ac))||
                   (state==0x1a00&&phase>=3&&phase<=5)||
                   ((state==0x0600||state==0x2300)&&phase==1)||
                   (approach_voice&&phase==5)||
                   (em03_hit&&(phase==1||phase==3))||(em03_hold&&phase==5)||
                   em03_grab||em03_turn||em03_melee||em03_rear||em03_approach||
                   em03_chase||em03_getup||v->r104_footstep_queued)){
   /* Original em50.ses row requested by the active charge SEQ. */
   return w(p)==0x00110001u&&w(p+4)==0x021e0010u&&w(p+8)==0x23c&&
     w(p+12)==0x00200000u&&w(p+16)==0x005a005au&&w(p+20)==0x005a0040u&&
     w(p+24)==0x0080ff80u&&w(p+28)==0x00070000u&&w(p+32)==0x00050005u&&
     w(p+36)==0x300u&&w(p+40)==0xffffu&&!w(p+44)&&
     (!sample||(w(sample)==0x50b40u&&w(sample+4)==14000u&&
               w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
  }
  if(program==6&&(((state==0x1a00||state==0x2300||approach_voice)&&phase==1)||em03_grab)){
   /* Original charge, ranged windup and approach each request local program 6. */
   return w(p)==0x00060001u&&w(p+4)==0x022a0006u&&w(p+8)==0x250&&
     w(p+12)==0x00200000u&&w(p+16)==0x007a007au&&w(p+20)==0x005a0040u&&
     w(p+24)==0x00c8ff38u&&w(p+28)==0x00060000u&&w(p+32)==0x00010085u&&
     w(p+36)==0x400u&&w(p+40)==0xffffu&&!w(p+44)&&
     (!sample||(w(sample)==0x14e40u&&w(sample+4)==11025u&&
               w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
  }
 }
 const int direct_five=request==5&&program==5;
 if(!v->source_owner||bank<1||bank==2||bank==3||(request!=4&&request!=6&&!direct_five)||
    program<request||program>request+1||h(p)!=(unsigned)bank||h(p+2)!=(unsigned)program)
  return 0;
 const unsigned gain=h(p+0x10);
 const unsigned index=(unsigned)(program-4);
 const gh_title_player_view *root=v->model?&v->model->root:NULL;
 /* A previously validated EM00 request can outlive the attack pose. */
 const int north_saved=sample&&v->r100_direct5_origin&&v->combat_profile&&direct_five&&
    v->requested_bank==bank&&v->info.bank==bank&&v->info.program==program;
 const int detached=v->combat_profile&&!root&&sample;
 static const uint32_t em02_offsets[]={0x2c00,0x32a0,0x3b80};
 static const uint32_t em27_offsets[]={0x87d0,0x9010,0x97a0,0xaa40};
 const int em02=!north_saved&&program<=6&&gain==(program==4?120u:125u)&&
    ((root&&root->bytes&&root->size>=0x568&&w(root->bytes+0x564)==0x202)||
     (detached&&w(sample)==em02_offsets[index]));
 const int r101_gate=root&&root->bytes&&root->size>0x1650&&v->model->work&&
    v->model->work->room==0x101&&v->part_index==-1&&w(root->bytes+0x564)==0x227&&
    (h(root->bytes+0x640)==10||h(root->bytes+0x640)==11)&&root->bytes[0x1650]==4&&
    h(root->bytes+0x2f4)==0x1600&&root->bytes[0x2f6]==1&&!root->bytes[0x2f7];
 const int r101_stamp9=(request==4&&(v->registered_card_air||r101_key_carrier_attack_voice(v,0x1500)))||
    (request==6&&r101_key_carrier_attack_voice(v,0x4b00));
 const int r101_wave4_local=root&&root->bytes&&root->size>0x1650&&v->model->work&&
    v->model->work->room==0x101&&v->part_index==-1&&w(root->bytes+0x564)==0x227&&
    root->bytes[0x1650]==6&&gh_enemy202_is_r101_wave4_stamp(h(root->bytes+0x640))&&
    root->bytes[0x2f6]==1&&!root->bytes[0x2f7]&&
    ((request==6&&(h(root->bytes+0x2f4)==0x7500||h(root->bytes+0x2f4)==0x4b00))||
     ((request==5||request==6)&&h(root->bytes+0x2f4)==0x1600)||
     ((request==4||request==6)&&h(root->bytes+0x2f4)==0x1500)||
     ((request==4||request==6)&&h(root->bytes+0x2f4)==0x4d00));
 /* A registered authored logical-bank sequence authenticates this existing
  * descriptor family independently of room, stamp or later AI state. */
 const int registered_local=v->sequence_local_attack&&v->part_index==-1&&
    v->requested_bank==bank&&v->model&&gh_enemy_entry_model_is_registered(v->model)&&
    v->model->enemy_entry->resource.bytes==v->sequence_resource;
 const int em27=!north_saved&&gain==127&&(registered_local||r101_stamp9||r101_gate||r101_wave4_local||r105_em27_voice_source(v)||r102_east_em27_voice(v,0x1600,1)||
    (request==4&&r102_east_em27_voice(v,0x1500,1))||
    (detached&&w(sample)==em27_offsets[index]));
 const uint8_t *actor=root?root->bytes:NULL;
 /* Direct legacy requests and registered sequence callbacks share the
  * descriptor. A claimed sequence must have its own valid origin. */
 const int em00_direct5=direct_five&&gain==127&&v->requested_bank==bank&&
    (north_saved||v->sequence_md0_combo5||(v->direct_request&&r100_stamp10_direct5_actor(v)));
 const int side_em0f=actor&&root->size>0x1650&&v->model->work&&v->model->work->room==0x101&&
    root->original_vtable214==0x4479c8&&h(actor+0x2fe)==0x202&&w(actor+0x564)==0x20f&&
    actor[0x1650]==6&&
    gh_enemy202_is_r101_em0f_stamp(h(actor+0x640));
 const int landing_cue=request==4&&program<=5;
 const int run_cue=request==6&&program==6;
 const uint32_t em0f_offset=program==4?0x6850:program==5?0x6d10:0x76b0;
 const int em0f_state=side_em0f&&
    ((landing_cue&&actor[0x2f6]==1&&
      (((h(actor+0x2f4)==0x7500||h(actor+0x2f4)==0x6300||h(actor+0x2f4)==0x4b00||
         h(actor+0x2f4)==0x3600)&&!actor[0x2f7])||
       (h(actor+0x2f4)==0x3400&&actor[0x2f7]<=1)))||
     (run_cue&&!actor[0x2f7]&&((h(actor+0x2f4)==0x0600&&actor[0x2f6]<=1)||
      (h(actor+0x2f4)==0x1500&&actor[0x2f6]==1)||
      (h(actor+0x2f4)==0x6300&&actor[0x2f6]==7))));
 const int em0f=!north_saved&&(landing_cue||run_cue)&&gain==125&&
    (em0f_state||r101_em0f_local_live(v)||r101_em0f64_sequence_voice(v)||
     (landing_cue&&r303_partner_voice_live(v))||(detached&&w(sample)==em0f_offset));
 const uint32_t dependency=em0f?0x20f:em02?0x202:em27?0x227:gain==127?0x200:gain==125?0x203:0;
 if(!dependency||(direct_five&&!em27&&!em00_direct5))return 0;
 if(root&&!north_saved){
  if(!root->bytes||root->size<0x568||root->original_vtable214!=0x4479c8||
     w(root->bytes+0x564)!=dependency)return 0;
  const uint16_t state=h(root->bytes+0x2f4);
  /* The arena MD1 6C4 sequence issues bank 9 attack cues 4 and 6. */
  const int arena_em03=r103_em03_voice_actor(v)&&
      ((request==4&&(state==0x4e00||state==0x1500))||
       ((request==4||request==6)&&state==0x1600&&bank==9&&v->part_index==-1&&
        root->bytes[0x2f6]==1&&!root->bytes[0x2f7]&&gh_enemy_entry_model_is_long_grab_lender(v->model)));
  const uint8_t *actor=root->bytes;
  const int r200_em00_stamp2=(bank==8&&v->requested_bank==8&&request==6&&v->part_index==-1&&
      v->model->work&&v->model->work->room==0x200&&root->size>0x1650&&
      h(actor+0x2fe)==0x201&&dependency==0x200&&h(actor+0x640)==2&&!actor[0x1650]&&
      w(actor+0x2f4)==0x00011500u) ||
      ((request==4||request==6) && (r200_em00_attack_local_source(v,bank,request)||
       r200_em00_short_grab_local_source(v,bank,request)));
  /* TXE0 changes the local bank to EM27 but keeps the EM04 root.
   * The local SEQ and 2559F0 air cue have separate origin checks. */
  const int balcony=em27&&(registered_local||v->registered_card_air)&&
      gh_enemy_entry_model_is_r103_balcony(v->model);
  const gh_actor_motion *r200_long_motion = v->model->motion_owner;
  const int r200_long = bank == 7 && v->requested_bank == 7 && v->part_index == -1 && r200_long_motion &&
                        (v->combat_profile ? gh_r200_grab_resource(&r200_long_motion->b)
                                           : gh_r200_grab_bound(r200_long_motion));
  if (h(actor + 0x2fe) != 0x202 && !r103_em00_voice_actor(v) && !arena_em03 && !r200_em00_stamp2 &&
      !r200_long && !balcony && !r303_partner_voice_live(v) &&
      !r200_at07_em27_attack_local(v, bank, request))
    return 0;
 }else if(!root&&!v->combat_profile)return 0;
 const int random_variant=program==request&&!direct_five&&(!(em02||em0f)||program==4);
 const unsigned variants=random_variant?0x10185u:0x10085u;
 if(h(p+4)!=(unsigned)(program-1)||w(p+6)!=0x0250022au||h(p+0xe)!=0x20||
    h(p+0x12)!=gain||w(p+0x14)!=0x005a0040||w(p+0x18)!=0x00c8ff38u||
    w(p+0x1c)!=(em0f?0x00010000u:0x00060000u)||w(p+0x20)!=variants||w(p+0x24)!=0x400||
    w(p+0x28)!=0xffff||w(p+0x2c))return 0;
 static const uint32_t offsets[][4]={{8928,11408,13360,16624},{0x4a20,0x5280,0x5b60,0x7700}};
 const uint32_t offset=em0f?em0f_offset:em02?em02_offsets[index]:em27?em27_offsets[index]:
    offsets[dependency==0x203][index];
 return !sample||(w(sample)==offset&&w(sample+4)==11025&&
    w(sample+8)==0x5fcb80ffu&&!w(sample+12));
}

/* The original paired attack's EM04 SEQ uses the authored EM14.SES bank. */
static int r103_paired_attack_voice_profile(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 if(!v->source_owner||bank<1||bank==2||bank==3||v->requested_bank!=bank||v->requested_program!=program||
    (!r103_boss_paired_attack(r103_boss_voice_actor(v))&&!v->sequence_paired_thrust))return 0;
 if(w(p)!=(((uint32_t)program<<16)|(uint16_t)bank)||w(p+20)!=0x005a0040u||
    w(p+40)!=0xffffu||w(p+44))return 0;
 if(program==0x1a){
  return w(p+4)==0x022b0014u&&w(p+8)==0x255u&&w(p+12)==0x00200000u&&
    w(p+16)==0x00780078u&&w(p+24)==0x0064ff38u&&w(p+28)==0x00080000u&&
    w(p+32)==0x00010085u&&w(p+36)==0x400u&&(!sample||
     (w(sample)==0x1b2c0u&&w(sample+4)==11025&&w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
 }
 static const struct {uint32_t row,gain,pitch,sample,rate;} original[]={
  {0x041e0015u,0x007d007du,0x0080ff80u,0,16000},
  {0x041e0016u,0x007d007du,0x02bc02bcu,0x4100u,16000},
  {0x04200017u,0x007d007du,0x0100ff00u,0x8370u,16000},
  {0x04230018u,0x00320032u,0,0xb0b0u,14000}
 };
 if(program<0x1e||program>0x21)return 0;
 const unsigned i=program-0x1e;
 return w(p+4)==original[i].row&&w(p+8)==0x264&&w(p+12)==0x00210000u&&
   w(p+16)==original[i].gain&&w(p+24)==original[i].pitch&&w(p+28)==0x00ff0000u&&
   w(p+32)==0x00010005u&&!w(p+36)&&(!sample||
     (w(sample)==original[i].sample&&w(sample+4)==original[i].rate&&
      w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
}

/* Resolve the live dependency bank for recovery cues and SEQ program 10. */
/* The default recovery family carries the same fixed local cue in its own row3E4. */
/* The EM04 MD0 uses the five unarmed 6C rows. Check local 0A/0B
 * against the originating row, including the second record on 3D4. */
static int balcony_recovery_record(const gh_sequence_sound_proof *proof)
{
 if(!proof||proof->source_bank!=1||proof->bank!=1||proof->source_program!=proof->program||
    proof->variations||proof->source_flags||proof->resource_bytes<0x3e4||
    !gh_enemy_entry_model_is_r103_balcony(proof->model))return 0;
 const gh_actor_motion *m=proof->model->motion_owner;
 if(!m||m->motion.bytes!=proof->resource||m->motion.size!=proof->resource_bytes)return 0;
 static const uint16_t rows[][4]={
  {0x3c4,10,0,2},{0x3cc,11,0,9},{0x3d4,10,1,17},{0x3dc,11,0,6},{0x3ec,10,0,4}};
 for(size_t i=0;i<sizeof(rows)/sizeof(rows[0]);i++){
  const uint16_t *r=rows[i];
  if(proof->resource_bytes>=(size_t)r[0]+8&&proof->program==r[1]&&
     proof->record_index==r[2]&&h(m->pending_sound.sequence_record)==r[3]&&
     m->motion.offset==w(proof->resource+r[0])&&proof->sequence_offset==w(proof->resource+r[0]+4))return 1;
 }
 return 0;
}

static int default_recovery_record(const gh_sequence_sound_proof *proof)
{
 if(balcony_recovery_record(proof))return 1;
 if(!proof||proof->source_bank!=1||proof->bank!=1||proof->source_program!=0x10||
    proof->program!=0x10||proof->variations||proof->source_flags||proof->record_index||
    proof->resource_bytes<0x3ec)return 0;
 const gh_actor_motion *motion=proof->model->motion_owner;
 return motion&&motion->motion.bytes==proof->resource&&motion->motion.size==proof->resource_bytes&&
    motion->motion.offset==w(proof->resource+0x3e4)&&
    proof->sequence_offset==w(proof->resource+0x3e8)&&h(motion->pending_sound.sequence_record)==7;
}

/* 10E410 opens PL00 1AC/1B4, 110E98 opens 364/368 for throws.
 * Both issue a literal CC with no variation draw. */
static int player_literal_cc_record(const gh_sequence_sound_proof *proof)
{
 const gh_actor_model *model=proof->model;
 const gh_actor_motion *m=model->motion_owner;
 if(model->enemy_entry||!m||m->b.borrowed_sequence_resource||m->b.borrowed_resource_owner||
    proof->bank||proof->source_bank||proof->source_flags||proof->source_program!=0xcc||
    proof->variations||proof->record_index||proof->program!=0xcc||model->root.size<0x300||
    model->root.original_vtable214!=0x41d220||h(model->root.bytes+0x2fe)!=0x100)return 0;
 const uint32_t state=w(model->root.bytes+0x2f4);
 const int throwing=state==0x00011600u;
 if(!throwing&&state!=0x00010d00u)return 0;
 const size_t motion=throwing?0x364:0x1ac,sequence=throwing?0x368:0x1b4;
 return proof->resource_bytes>=sequence+4&&m->motion.offset==w(proof->resource+motion)&&
    proof->sequence_offset==w(proof->resource+sequence)&&!m->start_frame_bits&&m->blend_frames==3&&!m->flags&&
    w(m->pending_sound.sequence_record)==(throwing?0x00cc000au:0x00cc0003u)&&!w(m->pending_sound.sequence_record+4)&&
    !w(m->pending_sound.sequence_record+8);
}

/* Pin the original combo variation while the SEQ callback still owns it. */
static int player_square_cc_record(const gh_sequence_sound_proof *proof)
{
 const gh_actor_model *model=proof->model;
 const gh_actor_motion *motion=model->motion_owner;
 if(proof->source_bank||proof->source_flags||proof->source_program!=0xca||
    proof->variations!=4||proof->program!=0xcc||model->enemy_entry||
    model->root.size<GH_TITLE_PLAYER_BYTES||model->root.original_vtable214!=0x41d220||
    w(model->root.bytes+0x2f4)!=0x00010b00u||!motion||
    motion->b.borrowed_sequence_resource||motion->b.borrowed_resource_owner)return 0;
 const uint32_t skill=w(model->root.bytes+0x5e8);
 return !proof->bank&&motion->motion.bytes==proof->resource&&
    motion->motion.size==proof->resource_bytes&&
    gh_player_combo_motion_ca_cue(skill,
       proof->resource,proof->resource_bytes,motion->motion.offset,
       proof->sequence_offset,proof->record_index,motion->pending_sound.sequence_record);
}

/* The synchronous2559F0 producer captures this MD1 source epoch before
 * the four finite cues outlive0901. Authenticate that epoch independently
 * from the later live AI state. */
static int r103_md1_air_voice_owner(const struct voice *v)
{
  const gh_actor_model *m = v->model;
  if (!v->registered_md1_air || !v->direct_request || v->part_index != -1 || !v->source_owner || !m ||
      !m->work || m->work->room != 0x103 || !m->motion_owner ||
      !gh_actor_motion_registered_arena_deflect(&m->motion_owner->b) ||
      !gh_enemy_entry_model_has_registered_resource(m))
    return 0;
  const gh_object_view *now = &m->enemy_entry->resource, *birth = &v->parry_resource;
  return now->kind == 0x204 && now->bytes == birth->bytes && now->file_extent == birth->file_extent &&
         now->source.owner == birth->source.owner &&
         now->source.owner_identity == birth->source.owner_identity &&
         now->source.generation == birth->source.generation && now->source.bytes == birth->source.bytes &&
         now->source.size == birth->source.size && now->source.kind == birth->source.kind;
}
#include "se_voice_enemy_local_cue.inc"

/* Original288F00 queues CORE96 before changing reaction state/C1.
 * Its finite PCM retains the existing detached-voice lifetime after admission. */
static int registered_heavy_core_impact_source(const struct voice *v)
{
  const gh_actor_model *model = v->model;
  if (!v->direct_request || v->part_index != -1 || !model || !model->enemy_entry || !model->work ||
      !model->root.bytes || model->root.size < 0x1610 || !gh_enemy_entry_model_is_registered_heavy(model))
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  const gh_object_view *r = &e->resource;
  const gh_actor_motion *m = model->motion_owner;
  const uint8_t *a = model->root.bytes;
  const int ema8 = e->request.object_kind == 0x2a8 && r->kind == 0x2a8 && h(a + 0x2fe) == 0x2a8 &&
                   gh_enemy2a2_is_later_entry(&e->request, model->work->room);
  const int ema3 = r->kind == 0x2a3 && h(a + 0x2fe) == 0x2a3 && a[0x1560] == e->request.appearance &&
                   ((a[0x1560]==5 && gh_enemy2a2_is_r205_entry(&e->request, model->work->room)) ||
                    (a[0x1560]==8 && gh_enemy2a2_is_r408_entry(&e->request, model->work->room)));
  return (ema8 || ema3) && w(a + 0x564) == e->request.dependency_kind &&
         h(a + 0x640) == e->request.entry_number && a[0x1561] == e->request.entry_number &&
         w(a + 0x1554) == e->request.flags && w(a + 0x1558) == e->request.dependency_kind &&
         w(a + 0x155c) == e->request.dependency_flags && r->file_extent_known &&
         r->file_extent <= r->size &&
         !gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent) && m &&
         m->bound && m->complete && m->b.model == model && m->b.resource == r->bytes &&
         m->b.resource_bytes == r->file_extent && !m->b.borrowed_resource_owner &&
         !m->b.borrowed_resource_entry && !m->b.borrowed_resource_handle && !m->b.borrowed_resource_pools &&
         !m->b.borrowed_resource_snapshot_known;
}

/* Actual 288F00 cEma2 impact selects one of three CORE.SES recordings. */
static int core_ema2_impact_profile(const struct voice *v,int16_t bank,int16_t program,const uint8_t *p)
{
 if(!v->source_owner||bank||v->requested_program!=0x96||program<0x96||program>0x98)return 0;
 if(!v->combat_profile&&!registered_heavy_core_impact_source(v)&&(!v->model||v->model->root.size<0x568||
    v->model->root.original_vtable214!=0x448ca0||h(v->model->root.bytes+0x2fe)!=0x2a2||
    w(v->model->root.bytes+0x564)<0x2a2||w(v->model->root.bytes+0x564)>0x2a4))return 0;
 return h(p+4)==(unsigned)(program-0x37)&&w(p+6)==0x02500406&&
        h(p+0xe)==0x20&&w(p+0x10)==0x006e006e&&w(p+0x14)==0x005a0040&&
        h(p+0x18)==(program==0x96?0xff80:0x80)&&h(p+0x1a)==0x80&&
        w(p+0x1c)==0x00070000&&w(p+0x20)==(program==0x96?0x205u:5u)&&w(p+0x24)==1;
}
/* The authored CORE cues on 178/17C and 30/34 share a release call.
 * Identify the issuing model and exact record before a later AI decision. */
static int heavy_turn_record(const gh_actor_model *model,const gh_sequence_sound_proof *origin,int program)
{
 if(!origin||origin->source_bank||origin->source_program!=program||origin->source_flags||
    origin->variations)return 0;
 const int ema3=gh_enemy_entry_model_is_r101_ema3(model);
 /*The original178/17C B4 and8D records also belong to registered
  * later EMA2 placements. Preserve their existing retained turn witness. */
 const int later = !ema3 && gh_enemy_entry_model_is_registered_heavy(model) && model->work &&
                   model->enemy_entry->request.object_kind == 0x2a2 &&
                   gh_enemy2a2_is_later_entry(&model->enemy_entry->request, model->work->room);
 if (!ema3 && (!gh_enemy_entry_model_is_registered_heavy(model) || !model->work ||
               (model->work->room != 0x100 && !later)))
   return 0;
 const uint8_t *a=model->root.bytes;const gh_actor_motion *m=model->motion_owner;
 const gh_object_view *r=&model->enemy_entry->resource;
 /* Idle phase 4 at 2861D0 and departure phase 2 at 28697C both
  * bind 30/34 and advance their phase before the frame-15 CORE 8D. */
 const unsigned row=ema3?0x30:0x178;
 if(ema3?(w(a+0x2f4)!=0x30200&&w(a+0x2f4)!=0x50000):
    (h(a+0x2fe)!=0x2a2||
     (w(a+0x564)!=0x2a3&&!(later&&w(a+0x564)==0x2a2))||
     w(a+0x2f4)!=0x30400||r->kind!=0x2a2))return 0;
 if(r->file_extent<row+8||!m||m->b.model!=model||m->b.work!=model->work||
    m->b.resource!=r->bytes||m->b.resource_bytes!=r->file_extent||
    !m->bound||!m->complete||!m->sequence_valid||m->motion.bytes!=r->bytes||
    m->motion.size!=r->file_extent||m->motion.offset!=w(r->bytes+row)||
    m->sequence_offset!=w(r->bytes+row+4)||m->flags||m->start_frame_bits||m->blend_frames!=10||
    origin->resource!=r->bytes||origin->resource_bytes!=r->file_extent||origin->sequence_offset!=m->sequence_offset)return 0;
 const gh_actor_motion_invocation *c=&m->original_call;
 const unsigned frame=h(m->pending_sound.sequence_record);
 return c->complete&&c->model==model&&c->work==model->work&&c->resource==r->bytes&&
    c->resource_bytes==r->file_extent&&c->motion_offset==m->motion.offset&&
    c->candidate_offset==m->sequence_offset&&!c->start_frame_bits&&c->blend_frames==10&&
    !c->flags&&c->release_previous&&
    (ema3?(program==0x8d&&!origin->record_index&&frame==15):
     ((program==0xb4&&origin->record_index==1&&frame==13)||
      (program==0x8d&&origin->record_index==2&&frame==46)));
}

static int heavy_turn_sound_live(const struct voice *v)
{
 return v->sequence_heavy_turn&&v->part_index==-1&&
    (gh_enemy_entry_model_is_registered_heavy(v->model)||gh_enemy_entry_model_is_r101_ema3(v->model))&&
    v->model->enemy_entry->resource.bytes==v->sequence_resource;
}

/* Original286DD8/28696C shares the dependency2A2 SES for the authored A4
 * resource. Authenticate the real native home/timer C1 before its PCM profile. */
static int later_heavy_home_timer_source(const struct voice *v, int16_t bank)
{
  const gh_actor_model *model = v->model;
  if (!model || !model->root.bytes || model->root.size < 0x1610 ||
      (h(model->root.bytes + 0x2fe) != 0x2a4 && h(model->root.bytes + 0x2fe) != 0x2a8) ||
      v->requested_bank != bank || !model->work ||
      !model->enemy_entry || !gh_enemy2a2_is_later_entry(&model->enemy_entry->request, model->work->room) ||
      !gh_enemy_entry_model_is_registered_heavy(model))
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  const gh_object_view *r = &e->resource;
  const gh_actor_motion *m = model->motion_owner;
  const uint8_t *actor = model->root.bytes;
  const unsigned kind=h(actor+0x2fe);
  if (e->request.object_kind != kind || r->kind != kind || w(actor+0x564)!=e->request.dependency_kind ||
      (kind==0x2a4&&e->request.dependency_kind!=0x2a2) || r->file_extent < 0xc0 ||
      !r->file_extent_known || r->file_extent > r->size ||
      gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent) || !m ||
      m->b.model != model || m->b.resource != r->bytes || m->b.resource_bytes != r->file_extent ||
      !m->bound || !m->complete || !m->sequence_valid || m->b.borrowed_resource_owner ||
      m->b.borrowed_resource_entry || m->b.borrowed_resource_pools || m->b.borrowed_resource_handle ||
      m->b.borrowed_resource_snapshot_known || h(actor + 0x640) != e->request.entry_number ||
      actor[0x1561] != e->request.entry_number || w(actor + 0x1554) != e->request.flags ||
      w(actor + 0x1558) != e->request.dependency_kind || w(actor + 0x155c) != e->request.dependency_flags)
    return 0;
  const gh_actor_motion_invocation *c = &m->original_call;
  if (!c->complete || !c->release_previous || c->model != model || c->resource != r->bytes ||
      c->resource_bytes != r->file_extent || c->start_frame_bits || c->blend_frames != 10 || c->flags ||
      m->motion.offset != c->motion_offset || m->sequence_offset != c->candidate_offset)
    return 0;
  const uint32_t state = w(actor + 0x2f4);
  if (state == 0x400u) {
    const size_t rows[] = {0x38, 0x40, 0xb8};
    for (unsigned i = 0; i < 3; i++)
      if (c->motion_offset == w(r->bytes + rows[i]) && c->candidate_offset == w(r->bytes + rows[i] + 4))
        return 1;
    return 0;
  }
  /* Timer's query may advance phase1 to2 before the already issued28 pair. */
  return h(actor + 0x2f4) == 0x200 && actor[0x2f6] >= 1 && actor[0x2f6] <= 2 && actor[0x2f7] <= 1 &&
         c->motion_offset == w(r->bytes + 0x28) && c->candidate_offset == w(r->bytes + 0x2c);
}

/* Actual 28696C requests EMA2 program 90 and one MT-selected alternate. */
static int ema2_timer_cue_profile(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 if(!v->source_owner||bank<1||bank==2||bank==3||v->requested_program!=0x5a||
    (program!=0x5a&&program!=0x5b)||h(p)!=(unsigned)bank||h(p+2)!=(unsigned)program||
    v->part_index!=-1||!v->model)return 0;
 const gh_title_player_view *root=&v->model->root;
 if(root->size<0x568||root->original_vtable214!=0x448ca0)return 0;
 const unsigned kind=h(root->bytes+0x2fe);
 const uint32_t dependency=w(root->bytes+0x564);
 /* REL A18's resident resolves the same EMA7 SES as the R101 pair. */
 const int ema7 =
     root->size > 0x1561 && v->model->work && kind == 0x2a3 && dependency == 0x2a7 &&
     ((v->model->work->room == 0x101 && (root->bytes[0x1561] == 16 || root->bytes[0x1561] == 17)) ||
      (v->model->work->room == 0x205 && v->requested_bank == bank &&
       registered_heavy_core_impact_source(v)) ||
      /* 2873B8's switch runner uses the same EMA7 pair when the dash begins. */
      (v->model->work->room == 0x408 && v->requested_bank == bank && v->direct_request &&
       gh_enemy_entry_model_is_registered_heavy(v->model) &&
       gh_enemy2a2_is_r408_entry(&v->model->enemy_entry->request, v->model->work->room) &&
       root->bytes[0x1561] == 0 && root->bytes[0x2f5] == 7));
 /* 28696C requests logical bank 1. 2CB418 follows group 3C3080,
  * so the registered EMA2 model with dependency 2A3 uses the same
  * descriptor and samples as 2A2, not the separate 2A7 bank. */
 const int shared=kind==0x2a2&&dependency==0x2a3&&v->requested_bank==bank&&
    gh_enemy_entry_model_is_registered_heavy(v->model)&&
    v->model->enemy_entry->resource.kind==kind;
 /* Original28696C also serves registered A8 MD0/1/2. All three
  * dependencies resolve the same authored EMA2 SES through3C3080. */
 const int later = (kind == 0x2a4 || kind == 0x2a8) && later_heavy_home_timer_source(v, bank);
 if (!ema7 && !shared && !later && (kind != 0x2a2 || dependency != 0x2a2))
   return 0;
 const int alternate=program==0x5b;
 if(h(p+4)!=(unsigned)alternate||w(p+6)!=0x0250022d||h(p+0xe)!=0x20||
    w(p+0x10)!=0x00780078||w(p+0x14)!=0x005a0040||w(p+0x18)||
    w(p+0x1c)!=0x00030000||w(p+0x20)!=((ema7?0x30000u:0)|(alternate?5u:0x105u))||
    w(p+0x24)!=0x401||w(p+0x28)!=0xffff||w(p+0x2c))return 0;
 return !sample||(w(sample)==(ema7?(alternate?0x3940u:0x2120u):(alternate?6368u:2864u))&&
    w(sample+4)==11025&&w(sample+8)==0x5fcb80ff&&!w(sample+12));
}

/* 28626C requests bank 1 / 5D for the resident after the offer is
 * taken. The 2A7 bank has its own gain, duplicate limit and sample. */
static int ema3_recovery_cue(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 if(!v->source_owner||bank<1||bank==2||bank==3||v->requested_bank!=bank||
    v->requested_program!=0x5d||(program!=0x5d&&program!=0x5e)||v->part_index!=-1||
    !gh_enemy_entry_model_is_r101_ema3(v->model)||w(v->model->root.bytes+0x2f4)!=0x60000)return 0;
 const int alternate=program==0x5e;
 return h(p)==(unsigned)bank&&h(p+2)==(unsigned)program&&h(p+4)==(alternate?4:3)&&
    w(p+6)==0x0250022du&&!w(p+0xa)&&h(p+0xe)==0x20&&w(p+0x10)==0x00780078u&&
    w(p+0x14)==0x005a0040u&&!w(p+0x18)&&w(p+0x1c)==0x00030000u&&
    w(p+0x20)==(alternate?0x30085u:0x30185u)&&w(p+0x24)==0x401u&&w(p+0x28)==0xffffu&&!w(p+0x2c)&&
    (!sample||(w(sample)==(alternate?0x5e60u:0x4ae0u)&&w(sample+4)==11025&&w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
}

/*287018 is a shared EMA2 home-reaction call, not a room-local cue.
 * Later placements retain their published heavy owner and real178/17C C1.
 * Keep the resident5D producer separate: its phase6 belongs to R100. */
static int later_ema2_home_source(const struct voice *v)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !model->work || e->request.object_kind != 0x2a2 ||
      !gh_enemy2a2_is_later_entry(&e->request, model->work->room) ||
      !gh_enemy_entry_model_is_registered_heavy(model) || e->resource.kind != 0x2a2 ||
      !e->resource.file_extent_known || e->resource.file_extent < 0x180 ||
      e->resource.file_extent > e->resource.size ||
      gh_game_objects_validate_source(e->resource.source.owner, &e->resource.source, e->resource.bytes,
                                      e->resource.file_extent) ||
      m->b.model != model || m->b.work != model->work || m->b.resource != e->resource.bytes ||
      m->b.resource_bytes != e->resource.file_extent || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.borrowed_resource_owner || m->b.borrowed_resource_entry || m->b.borrowed_resource_pools ||
      m->b.borrowed_resource_handle || m->b.borrowed_resource_snapshot_known)
    return 0;
  const gh_actor_motion_invocation *c = &m->original_call;
  return w(model->root.bytes + 0x2f4) == 0x20400u &&
         w(model->root.bytes + 0x564) == e->request.dependency_kind && c->complete &&
         c->release_previous == 1 && c->model == model && c->work == model->work &&
         c->resource == e->resource.bytes && c->resource_bytes == e->resource.file_extent &&
         !c->start_frame_bits && c->blend_frames == 10 && !c->flags && !m->start_frame_bits &&
         m->blend_frames == 10 && !m->flags && c->motion_offset == m->motion.offset &&
         c->candidate_offset == m->sequence_offset && m->motion.offset == w(e->resource.bytes + 0x178) &&
         m->sequence_offset == w(e->resource.bytes + 0x17c);
}

/* The original EMA2 walk-home and recovery cues share their bank envelope. */
static int ema2_home_cue_profile(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 const gh_actor_model *model=v->model;
 if(!v->source_owner||bank<1||bank==2||bank==3||v->requested_bank!=bank||
    v->requested_program!=program||(program!=0x5c&&program!=0x5d)||v->part_index!=-1||!model||
    !model->work||!model->root.bytes||model->root.size<0x568||
    model->root.original_vtable214!=0x448ca0)return 0;
 if(model->work->room!=0x100&&
    (program!=0x5c||!later_ema2_home_source(v)))return 0;
 const uint8_t *actor=model->root.bytes;
 const int recovery=program==0x5d;
 /* 287018 issues 1/5C for both EMA2 models. 3C3080 maps dependency
  * 2A3 back to the same SES. Keep recovery 5D on its own source. */
 const int shared=!recovery&&w(actor+0x564)==0x2a3&&w(actor+0x2f4)==0x20400&&
    gh_enemy_entry_model_is_registered_heavy(model)&&model->enemy_entry->resource.kind==0x2a2;
 if(h(actor+0x2fe)!=0x2a2||(!shared&&w(actor+0x564)!=0x2a2))return 0;
 if(recovery){
  if(model->root.size<0x642||h(actor+0x640)!=6||h(actor+0x2f4)||
     actor[0x2f6]!=6||actor[0x2f7])return 0;
 }else if(h(actor+0x2f4)!=0x0400||actor[0x2f6]!=2)return 0;
 return h(p)==(unsigned)bank&&h(p+2)==(unsigned)program&&h(p+4)==(recovery?3u:2u)&&
    w(p+6)==0x0250022du&&!w(p+0xa)&&h(p+0xe)==0x20&&w(p+0x10)==(recovery?0x00640064u:0x00780078u)&&
    w(p+0x14)==0x005a0040u&&!w(p+0x18)&&w(p+0x1c)==0x00030000u&&
    w(p+0x20)==(recovery?0x85u:0x45u)&&w(p+0x24)==0x401u&&w(p+0x28)==0xffffu&&!w(p+0x2c)&&
    w(sample)==(recovery?0x27a0u:0)&&w(sample+4)==11025&&w(sample+8)==0x5fcb80ffu&&!w(sample+12);
}

/* 288C10 and the 28722C poison death both request EMA2 program 5F.
 * The object bank is allocated at load. Match the authored row and sample
 * after resolution, keeping the distinct actor states at the two call sites. */
static int ema2_death_cue_profile(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 const gh_actor_model *model=v->model;
 if(!v->source_owner||bank<1||program!=0x5f||v->requested_bank!=bank||
    v->requested_program!=program||v->part_index!=-1||!model||!model->work||
    !model->root.bytes||model->root.size<0x642||
    model->root.original_vtable214!=0x448ca0)return 0;
 const uint8_t *actor=model->root.bytes;
 /* 408 switch runner has a different SES sample for the same death cue. */
 if (model->work->room == 0x408 && model->root.size > 0x1561 && model->enemy_entry &&
     gh_enemy_entry_model_is_registered_heavy(model) &&
     gh_enemy2a2_is_r408_entry(&model->enemy_entry->request, 0x408) && h(actor + 0x2fe) == 0x2a3 &&
     w(actor + 0x564) == 0x2a7 && !h(actor + 0x640) && !actor[0x1561] && !h(actor + 0x54a) &&
     w(actor + 0x2f4) == 0x0102) {
   const uint32_t row[] = {0x005f0000u | (uint16_t)bank,
                           0x022d0005,
                           0x250,
                           0x00200000,
                           0x00780078,
                           0x005a0040,
                           0,
                           0x00030000,
                           5,
                           0x401,
                           0xffff,
                           0};
   for (unsigned i = 0; i < 12; i++)
     if (w(p + 4 * i) != row[i])
       return 0;
   return !sample ||
          (w(sample) == 0xc90 && w(sample + 4) == 11025 && w(sample + 8) == 0x5fcb80ff && !w(sample + 12));
 }
 const int ordinary=model->work->room==0x100&&w(actor+0x2f4)==0x0102;
 const int poisoned=model->work->room==0x102&&h(actor+0x640)==17&&w(actor+0x2f4)==0x00020500;
 if(h(actor+0x2fe)!=0x2a2||w(actor+0x564)!=0x2a2||h(actor+0x54a)||
    (!ordinary&&!poisoned))return 0;
 const uint32_t row[]={0x005f0000u|(uint16_t)bank,0x022d0004,0x250,0x00200000,
    0x00780078,0x005a0040,0,0x00030000,5,0x401,0xffff,0};
 for(unsigned i=0;i<12;i++)if(w(p+4*i)!=row[i])return 0;
 return !sample||(w(sample)==0x3570&&w(sample+4)==11025&&
    w(sample+8)==0x5fcb80ff&&!w(sample+12));
}

/* Original A8 reaction288660/2887D0 and scripted288178 use the
 * dependency2A2/2A3/2A6 SES alias. Keep real owned C1 and native source generation. */
static int ema8_reaction_cue_profile(const struct voice *v, int16_t bank, int16_t program, const uint8_t *p,
                                     const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  if (!v->source_owner || (bank < 1 || bank == 2 || bank == 3) || v->requested_bank != bank ||
      v->requested_program != program || (program != 0x5c && program != 0x5f) || v->part_index != -1 ||
      !model || !model->work || !model->root.bytes || model->root.size < 0x1610 || !model->enemy_entry ||
      !gh_enemy_entry_model_is_registered_heavy(model))
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  const gh_object_view *r = &e->resource;
  const gh_actor_motion *m = model->motion_owner;
  const uint8_t *a = model->root.bytes;
  if (e->request.object_kind != 0x2a8 || r->kind != 0x2a8 || h(a + 0x2fe) != 0x2a8 ||
      !gh_enemy2a2_is_later_entry(&e->request, model->work->room) ||
      w(a + 0x564) != e->request.dependency_kind || h(a + 0x640) != e->request.entry_number ||
      a[0x1561] != e->request.entry_number || w(a + 0x1554) != e->request.flags ||
      w(a + 0x1558) != e->request.dependency_kind || w(a + 0x155c) != e->request.dependency_flags ||
      !r->file_extent_known || r->file_extent < 0xc0 || r->file_extent > r->size ||
      gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent) || !m ||
      !m->bound || !m->complete || !m->sequence_valid || m->b.model != model || m->b.resource != r->bytes ||
      m->b.resource_bytes != r->file_extent || m->b.borrowed_resource_owner ||
      m->b.borrowed_resource_entry || m->b.borrowed_resource_handle || m->b.borrowed_resource_pools ||
      m->b.borrowed_resource_snapshot_known)
    return 0;
  const gh_actor_motion_invocation *c = &m->original_call;
  if (!c->complete || !c->release_previous || c->model != model || c->resource != r->bytes ||
      c->resource_bytes != r->file_extent || c->start_frame_bits || c->flags ||
      m->motion.offset != c->motion_offset || m->sequence_offset != c->candidate_offset)
    return 0;
  if (program == 0x5c) {
    /* Substate0 calls before replacing its previous C1; substate1 after A8/B0. */
    if (h(a + 0x2f4) != 1 && h(a + 0x2f4) != 0x101)
      return 0;
    if (a[0x2f6] || a[0x2f7])
      return 0;
    if (a[0x2f5] &&
        (c->blend_frames != 10 ||
         !((c->motion_offset == w(r->bytes + 0xa8) && c->candidate_offset == w(r->bytes + 0xac)) ||
           (c->motion_offset == w(r->bytes + 0xb0) && c->candidate_offset == w(r->bytes + 0xb4)))))
      return 0;
    return h(p) == (unsigned)bank && h(p + 2) == 0x5c && h(p + 4) == 2 && w(p + 6) == 0x0250022d &&
           !w(p + 0xa) && h(p + 0xe) == 0x20 && w(p + 0x10) == 0x00780078 && w(p + 0x14) == 0x005a0040 &&
           !w(p + 0x18) && w(p + 0x1c) == 0x00030000 && w(p + 0x20) == 0x45 && w(p + 0x24) == 0x401 &&
           w(p + 0x28) == 0xffff && !w(p + 0x2c) && !w(sample) && w(sample + 4) == 11025 &&
           w(sample + 8) == 0x5fcb80ff && !w(sample + 12);
  }
  if (h(a + 0x2f4) != 0x0a00 || a[0x2f6] != 2 || a[0x2f7] || h(a + 0x54a) || c->blend_frames != 5 ||
      c->motion_offset != w(r->bytes + 0x90) || c->candidate_offset != w(r->bytes + 0x94))
    return 0;
  const uint32_t row[] = {0x005f0000u | (uint16_t)bank,
                          0x022d0004,
                          0x250,
                          0x00200000,
                          0x00780078,
                          0x005a0040,
                          0,
                          0x00030000,
                          5,
                          0x401,
                          0xffff,
                          0};
  for (unsigned i = 0; i < 12; i++)
    if (w(p + 4 * i) != row[i])
      return 0;
  return w(sample) == 0x3570 && w(sample + 4) == 11025 && w(sample + 8) == 0x5fcb80ff && !w(sample + 12);
}

/* The R204 EMA2 cry is a four-way local 60 request. Keep the descriptor
 * and the resolved sample bound to this room's internal sound bank. */
static int r204_ema2_voice(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 if(!v->source_owner||bank!=2||v->requested_bank!=bank||v->requested_program!=0x60||
    program<0x60||program>0x63||v->part_index!=-1||!gh_enemy_entry_model_is_registered_heavy(v->model)||
    !gh_enemy2a2_is_r204_entry(&v->model->enemy_entry->request,v->model->work->room))return 0;
 static const uint32_t offsets[]={0x12550,0x141a0,0x16010,0x17e80};
 const unsigned i=(unsigned)program-0x60;
 return h(p)==2&&h(p+2)==(unsigned)program&&w(p+4)==0x011a0009u+i&&
    w(p+8)==0x250&&w(p+12)==0x00200000&&w(p+16)==(i<2?0x006e006eu:0x007f007fu)&&
    w(p+20)==0x005a0040&&!w(p+24)&&!w(p+28)&&w(p+32)==(i?4u:0x304u)&&
    w(p+36)==0x401&&w(p+40)==0xffff&&!w(p+44)&&w(sample)==offsets[i]&&
    w(sample+4)==11025&&w(sample+8)==0x5fc080ff&&!w(sample+12);
}

/* 287090 uses the R102 room bank for EMA2's two poisoned cries.
 * The descriptor and sample slots are from the original se/r102.ses. */
static int r102_ema2_poison_profile(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 const gh_actor_model *model=v->model;
 if(!v->source_owner||bank!=2||v->requested_bank!=2||v->requested_program!=0x60||
    (program!=0x60&&program!=0x61)||v->part_index!=-1||!model||!model->work||
    model->work->room!=0x102||!model->root.bytes||model->root.size<0x642||
    model->root.original_vtable214!=0x448ca0||h(model->root.bytes+0x2fe)!=0x2a2||
    w(model->root.bytes+0x564)!=0x2a2||h(model->root.bytes+0x640)!=0x11)return 0;
 const unsigned alternate=program==0x61;
 if(h(p)!=2||h(p+2)!=(unsigned)program||w(p+4)!=(alternate?0x02190008u:0x02190007u)||
    w(p+8)!=0x250||w(p+12)!=0x00200000||w(p+16)!=0x006e006e||w(p+20)!=0x005a0040||
    w(p+24)||w(p+28)!=0x00030000||w(p+32)!=(alternate?0x84u:0x184u)||
    w(p+36)!=0x401||w(p+40)!=0xffff||w(p+44))return 0;
 return w(sample)==(alternate?0xac90u:0x80f0u)&&w(sample+4)==11025&&
    w(sample+8)==0x5fc080ff&&!w(sample+12);
}

static const uint8_t *r102_voice_actor(const struct voice *v)
{
 const gh_actor_model *model=v->model;
 if(v->part_index!=-1||!model||!model->work||model->work->room!=0x102||
    !model->root.bytes||model->root.size<=0x1650||model->root.original_vtable214!=0x4479c8)return NULL;
 const uint8_t *actor=model->root.bytes;
 return h(actor+0x2fe)==0x202?actor:NULL;
}

static int r102_east_em27_route_voice(const struct voice *v,uint16_t state,unsigned variant)
{
 const uint8_t *actor=r102_voice_actor(v);
 if(!actor||v->model->root.size<0x16c8||w(actor+0x564)!=0x227||h(actor+0x640)!=4||
    actor[0x1650]||h(actor+0x2f4)!=state||actor[0x2f6]!=1||actor[0x2f7]!=variant)return 0;
 const uint32_t mode=w(actor+0x16c4);
 return mode==6||mode==8;
}

static const uint8_t *r102_em0a_voice_actor(const struct voice *v)
{
 const uint8_t *actor=r102_voice_actor(v);
 return actor&&v->model->root.size>=0x16c8&&w(actor+0x564)==0x20a&&h(actor+0x640)==2&&
    actor[0x1650]==5&&!w(actor+0x16c4)?actor:NULL;
}

static int r102_em0f_voice_source(const struct voice *v)
{
 const uint8_t *actor=r102_voice_actor(v);
 return actor&&w(actor+0x564)==0x20f&&h(actor+0x640)==0x12&&!actor[0x1650];
}

/* The ordinary25E790 standing-death SEQ is still owned by this same
 * registered AT0B EM00 when its CORE B4 record is consumed. */
static int r102_seven_standing_death_voice(const struct voice *v)
{
 const uint8_t *p=r102_voice_actor(v);const gh_actor_model *m=v->model;
 if(!p||!m||!gh_enemy_entry_model_is_registered(m)||m->root.size<0x17c4||
    h(p+0x2f4)!=2||p[0x2f6]!=1||p[0x2f7]||h(p+0x54a)||
    h(p+0x640)!=7||w(p+0x564)!=0x200||p[0x1650]||w(p+0x16c4)!=2||
    (w(p+0x17b4)!=3&&w(p+0x17b4)!=6))return 0;
 const gh_enemy_entry *e=m->enemy_entry;const gh_object_view *r=&e->resource;
 const gh_actor_motion *motion=m->motion_owner;
 if(e->request.object_kind!=0x202||e->request.dependency_kind!=0x200||e->request.entry_number!=7||
    e->request.appearance||e->request.flags||e->request.dependency_flags||r->kind!=0x202||
    !r->bytes||!r->file_extent_known||r->file_extent<0x348||r->file_extent>r->size||
    !motion||motion->b.model!=m||motion->b.resource!=r->bytes||motion->b.resource_bytes!=r->file_extent||
    !motion->bound||!motion->complete||!motion->sequence_valid||motion->flags||motion->start_frame_bits||
    motion->blend_frames!=5||motion->motion.bytes!=r->bytes||motion->motion.size!=r->file_extent)return 0;
 for(size_t row=0x338;row<=0x340;row+=8)
  if(motion->motion.offset==w(r->bytes+row)&&motion->sequence_offset==w(r->bytes+row+4))return 1;
 return 0;
}

static int r102_obstacle_voice_actor(const struct voice *v)
{
 const uint8_t *actor=r102_voice_actor(v);
 return actor&&h(actor+0x2f4)==0x7500&&!actor[0x1650]&&h(actor+0x640)==7&&w(actor+0x564)==0x200;
}

static int r102_em02_route_voice(const struct voice *v,uint16_t state)
{
 const uint8_t *actor=r102_voice_actor(v);
 return actor&&v->model->root.size>=0x16c8&&
    h(actor+0x2f4)==state&&
    !actor[0x1650]&&
    (h(actor+0x640)==0x17||((state==0x1500||state==0x4b00)&&h(actor+0x640)==0x19))&&
    w(actor+0x564)==0x202&&w(actor+0x16c4)==2;
}

static int r100_wave_em02_action_voice(const struct voice *v,uint16_t state)
{
 const gh_actor_model *model=v->model;
 const uint8_t *actor=model?model->root.bytes:NULL;
 return actor&&model->work&&model->work->room==0x100&&model->root.size>=0x16c8&&
    model->root.original_vtable214==0x4479c8&&h(actor+0x2fe)==0x202&&w(actor+0x564)==0x202&&
    !actor[0x1650]&&h(actor+0x2f4)==state&&!actor[0x2f7]&&
    ((h(actor+0x640)==29&&w(actor+0x16c4)==2)||(h(actor+0x640)==32&&!w(actor+0x16c4)));
}

static int r100_at3_em02_combo_voice(const struct voice *v)
{
 return r100_wave_em02_action_voice(v,0x1600)&&
    h(v->model->root.bytes+0x640)==32&&v->model->root.bytes[0x2f6]==1;
}

static int r102_mount_voice_actor(const struct voice *v)
{
 const uint8_t *actor=r102_voice_actor(v);
 if(!actor||h(actor+0x2f4)!=0x7500||actor[0x1650]!=6)return -1;
 const unsigned stamp=h(actor+0x640);
 if(stamp<0x20||stamp>0x22)return -1;
 static const uint16_t dependency[]={0x202,0x200,0x203};
 const int index=(int)(stamp-0x20);
 return w(actor+0x564)==dependency[index]?index:-1;
}

/* The original AA, AC and hold AE footsteps keep the CORE bank through 2C7FD0.
 * SDE 3751B8 attenuates the first level and sets both levels to that
 * result in this mode, before the 37D558 pan split. */
static int r103_pincer_flank_audio(const uint8_t *actor)
{
 return actor&&h(actor+0x2f4)==0x3c00&&actor[0x2f6]==7&&!actor[0x2f7];
}

static int r103_pincer_flank_withdrawal(const uint8_t *actor)
{
 return actor&&h(actor+0x2f4)==0x3c00&&actor[0x2f6]==17&&!actor[0x2f7];
}

/* The existing verified CORE AE descriptor and sample family, shared unchanged. */
static int core_ae_sample_family(const uint8_t *p,const uint8_t *sample)
{return h(p+4)==103&&w(p+6)==0x023c021c&&h(p+0xe)==0x10&&w(p+0x10)==0x00500050&&
    w(p+0x14)==0x005a0040&&w(p+0x18)==0x0100ff00&&w(p+0x1c)==0x00030000&&
    w(p+0x20)==0x00030005&&w(p+0x24)==0x401&&w(p+0x28)==0xffff&&!w(p+0x2c)&&
    (!sample||(w(sample)==0x9a790&&w(sample+4)==14000&&w(sample+8)==0x5fc080ff&&!w(sample+12)));}

/* Existing CORE footstep descriptor/sample checks, shared by legacy and
 * verified SEQ paths. This performs no mapping and consumes no random. */
static int core_walk_sample_family(int16_t requested,int16_t program,const uint8_t *p,const uint8_t *sample)
{
 if(program!=requested&&program!=requested+1)return 0;
 /* Original AA on surface 3 maps CORE B9, whose SYS112/113 share
  * the same real sample. Preserve its authored smaller pitch range and
  * 400 spatial flags, unlike AA/AC's401 family. */
 if(requested==0xb9){
  const unsigned alt=program!=requested;
  return !h(p)&&h(p+2)==(unsigned)program&&h(p+4)==112u+alt&&w(p+6)==0x0241021cu&&
   !w(p+10)&&h(p+14)==0x10&&w(p+16)==0x00500032u&&w(p+20)==0x005a0040u&&
   w(p+24)==0x001effe2u&&w(p+28)==0x00010000u&&w(p+32)==(alt?0x30005u:0x30105u)&&
   w(p+36)==0x400u&&w(p+40)==0xffffu&&!w(p+44)&&
   (!sample||(w(sample)==0x9b9b0u&&w(sample+4)==14000u&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
 }
 if(requested==0xb0||requested==0xb6){
  const int other_surface=requested==0xb6;
  const unsigned alt=program!=requested;
  return !h(p)&&h(p+2)==(unsigned)program&&h(p+4)==(other_surface?109u:105u)+alt&&
    w(p+6)==0x023c021c&&!w(p+0xa)&&h(p+0xe)==0x10&&w(p+0x10)==(other_surface?0x00500032u:0x00500028u)&&
    w(p+0x14)==0x005a0040&&w(p+0x18)==0x0100ff00&&w(p+0x1c)==0x00010000&&
    w(p+0x20)==(alt?0x30005u:0x30105u)&&w(p+0x24)==0x401&&w(p+0x28)==0xffff&&!w(p+0x2c)&&
    (!sample||(w(sample)==(other_surface?(alt?0x9d9a0u:0x9d3f0u):0x9cf00u)&&w(sample+4)==14000&&w(sample+8)==0x5fc080ff&&!w(sample+12)));
 }
 if(requested!=0xaa&&requested!=0xac)return 0;
 const int hard_step=requested==0xac;
 unsigned alternate=program!=requested;
 unsigned first_slot=hard_step?101u:99u;
 uint32_t level_pair=hard_step?0x004b002du:0x00370019u;
 if(h(p+4)!=first_slot+alternate||w(p+6)!=0x023c021c||h(p+0xe)!=0x10||
    w(p+0x10)!=level_pair||w(p+0x14)!=0x005a0040||w(p+0x18)!=0x0100ff00||
    w(p+0x1c)!=0x00010000||w(p+0x20)!=(alternate?0x30005u:0x30105u)||
    w(p+0x24)!=0x401||w(p+0x28)!=0xffff||w(p+0x2c))return 0;
 const uint32_t ground_offset=alternate?0x89af0u:0x89480u;
 const uint32_t sample_offset=hard_step?0x89df0u:ground_offset;
 return !sample||(w(sample)==sample_offset&&w(sample+4)==14000&&
    w(sample+8)==0x5fc080ff&&!w(sample+12));
}

static int core_enemy_footstep_profile(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 const int hold_step=v->requested_program==0xae&&program==0xae;
 const int ground_step=v->requested_program==0xaa&&(program==0xaa||program==0xab);
 const int hard_step=v->requested_program==0xac&&(program==0xac||program==0xad);
 const int other_surface=v->requested_program==0xb6&&(program==0xb6||program==0xb7);
 const int r101_step=other_surface||(v->requested_program==0xb0&&(program==0xb0||program==0xb1));
 const int material_step=v->requested_program==0xb9&&(program==0xb9||program==0xba);
 const int evade_step=v->requested_program==0xb2&&program==0xb2;
 const int gate_death_step=v->requested_program==0xb4&&program==0xb4;
 if(!v->source_owner||bank||
    (!hold_step&&!ground_step&&!hard_step&&!r101_step&&!material_step&&!evade_step&&!gate_death_step))
  return 0;
 if(!v->model||!v->model->root.bytes||v->model->root.size<0x568)return 0;
 const uint8_t *actor=v->model->root.bytes;
 /* A committed source event survives later AI state selection. The model and
  * resource are borrowed and authenticated when the event is admitted. */
 if(hold_step&&v->sequence_core_ae&&v->part_index==-1&&
    gh_enemy_entry_model_is_registered(v->model)&&
    v->model->enemy_entry->resource.bytes==v->sequence_resource)
  return core_ae_sample_family(p,sample);
 if(v->sequence_core_aa&&v->part_index==-1&&
    (gh_enemy_entry_model_is_registered(v->model)||gh_enemy_entry_model_is_registered_heavy(v->model)||
     gh_enemy_entry_model_is_r101_ema3(v->model))&&
    v->model->enemy_entry->resource.bytes==v->sequence_resource)
  return core_walk_sample_family(v->requested_program,program,p,sample);
 uint32_t dependency=w(actor+0x564);
 /* The third home-walk phase also uses CORE B4 for its heavy ground step. */
 const uint16_t state=h(actor+0x2f4);
 const unsigned phase=actor[0x2f6];
 const int ema2_step=(gate_death_step&&heavy_turn_sound_live(v))||
     (dependency==0x2a2&&v->part_index==-1&&
     v->model->root.original_vtable214==0x448ca0&&h(actor+0x2fe)==0x2a2&&
     v->model->work&&v->model->work->room==0x100&&
     ((ground_step&&((state==0x0200&&phase==3)||(state==0x0400&&(phase==1||phase==3))||
                     (!state&&phase==5&&v->model->root.size>=0x642&&h(actor+0x640)==6)))||
      (gate_death_step&&state==0x0400&&phase==3)));
 const int paired_death=gate_death_step&&((v->sequence_long_grab_b4&&long_grab_death_source_live(v))||
    r103_hold_death_player_voice(v)||
    (v->model->work&&v->model->work->room==0x100&&
     v->model->root.original_vtable214==0x41d220&&h(actor+0x2fe)==0x100&&
     state==0x0b01&&phase==5&&!h(actor+0x54a)&&v->part_index==-1));
 if(v->model->root.original_vtable214!=0x4479c8&&!ema2_step&&!paired_death)return 0;
 const int arena_foot=r103_em00_voice_actor(v)!=NULL;
 const int arena_em03=r103_em03_voice_actor(v)!=NULL;
 const uint8_t *boss=r103_boss_voice_actor(v);
 /* Original EM15 rows 560 and 568 contain CORE B4 during heavy recoil. */
 /* EM03 AC4/ABC landing also calls the original heavy CORE B4. */
 const int em03_recoil=r104_em03_voice_actor(v)&&v->model->root.size>=0x17b8&&
    ((w(actor+0x17b4)==80&&((state==0x0301&&phase==3)||
      (state==0x0102&&phase==1&&!h(actor+0x54a))))||
     ((w(actor+0x17b4)==24||w(actor+0x17b4)==12)&&state==0x0701&&phase==1));
 const int recoil_step=gate_death_step&&!actor[0x2f7]&&v->part_index==-1&&
    (em03_recoil||(boss&&((state==0x0301&&phase==3)||(state==0x0401&&phase==5))));
 const int arena_boss_step=ground_step&&boss&&v->part_index==-1&&
    v->model->root.size>=0x16c8&&
    ((boss[0x2f6]==1&&(state==0x0500||state==0x0600||state==0x0700||state==0x0800||
      (state==0x1600&&w(boss+0x564)==0x214)||(state==0x1500&&w(boss+0x564)==0x215)||
      (state==0x1300&&w(boss+0x16c4)==3)||
      state==0x0900||(state==0x1600&&dependency==0x214)||state==0x1500||
      r103_boss_grab_attempt(boss)||r103_em15_throw_in_motion(boss)||
      ((state==0x6c00||state==0x6f00||state==0x0101||state==0x0d01)&&!boss[0x2f7])||
      (state==0x1101&&!boss[0x2f7]&&v->model->root.size>=0x17b8&&
       ((dependency==0x214&&w(boss+0x17b4)==10)||
        (dependency==0x215&&v->requested_program==0xaa&&registered_em14_reaction_voice(v,1,0x1101))))||
      (state==0x0a00&&boss[0x2f7]==1)||r103_boss_paired_attack(boss)||
      state==0x3b00||state==0x3c00))||
     /* Original EM15 turning row 10B0 plays CORE AA in phase 3. */
     (!state&&(phase==2||(phase==3&&dependency==0x215&&!boss[0x2f7])))||
     (state==0x0101&&boss[0x2f6]==3&&!boss[0x2f7])||
     (state==0x3b00&&(boss[0x2f6]==3||boss[0x2f6]==5))||r103_pincer_flank_withdrawal(boss)||
     r103_em14_hold_voice(v,boss,5));
 const int arena_hold=(arena_foot&&(state==0x7500||state==0x4d00))||
     (arena_em03&&state==0x7500)||(boss&&state==0x7500&&boss[0x2f6]==3)||r103_boss_paired_attack(boss)||
     (v->part_index==-1&&(r103_pincer_flank_audio(boss)||r103_pincer_flank_withdrawal(boss)))||
     (boss&&dependency==0x214&&state==0x5200&&boss[0x2f6]==3&&!boss[0x2f7]&&v->part_index==-1);
 const gh_title_player_view *root=&v->model->root;
 /* Original 2C846C..2C8764 routes the authored surface cue without AI-state
  * gating. The committed normalized request survives floor/state changes. */
 const int r200_step=v->part_index==-1&&v->requested_bank==0&&other_surface&&
    gh_enemy_entry_model_is_r200(v->model);
 const int r200_landing=gate_death_step&&root->size>0x1650&&v->model->work&&
    v->model->work->room==0x200&&h(actor+0x2fe)==0x201&&dependency==0x21a&&
    !h(actor+0x640)&&!actor[0x1650]&&w(actor+0x2f4)==0x02030801u;
 if(h(actor+0x2fe)!=0x202&&!r200_step&&!r200_landing&&!ema2_step&&!paired_death&&!recoil_step&&
    !(((arena_foot||arena_em03)&&(ground_step||hard_step))||
      (arena_hold&&hold_step)||arena_boss_step))return 0;
 if(gate_death_step){
  const unsigned side_stamp=h(actor+0x640);
  const int em0f_grab_end=v->model->work&&v->model->work->room==0x101&&v->model->root.size>0x1650&&
      actor[0x1650]==6&&dependency==0x20f&&
      gh_enemy202_is_r101_em0f_stamp(side_stamp)&&
      state==0x4b00&&actor[0x2f6]==1&&!actor[0x2f7];
  const int blast_floor=v->model->work&&v->model->work->room==0x101&&v->model->root.size>0x17b7&&
      actor[0x1650]==6&&dependency==0x20f&&
      gh_enemy202_is_r101_em0f_stamp(side_stamp)&&
      state==0x0801&&actor[0x2f6]==3&&actor[0x2f7]==2&&!h(actor+0x54a)&&w(actor+0x17b4)==50;
  const int side=v->model->work&&v->model->work->room==0x101&&v->model->root.size>0x1650&&
      actor[0x1650]==6&&((dependency==0x200&&(h(actor+0x640)==0x16||h(actor+0x640)==0x18))||
      (dependency==0x202&&h(actor+0x640)==0x27)||(dependency==0x203&&(h(actor+0x640)==0x20||h(actor+0x640)==0x28)))&&state==2&&actor[0x2f6]==1&&!actor[0x2f7]&&!h(actor+0x54a);
  const int wave4_death=v->model->work&&v->model->work->room==0x101&&
      v->model->root.size>0x1650&&dependency==0x227&&actor[0x1650]==6&&
      gh_enemy202_is_r101_wave4_stamp(side_stamp)&&state==2&&actor[0x2f6]==1&&
      !actor[0x2f7]&&!h(actor+0x54a);
  const int wave4_counter=v->model->work&&v->model->work->room==0x101&&
      v->model->root.size>0x1650&&dependency==0x227&&actor[0x1650]==6&&
      gh_enemy202_is_r101_wave4_stamp(side_stamp)&&state==0x1d01&&actor[0x2f6]==1&&actor[0x2f7]==1;
  const int card_counter=state==0x1d01&&actor[0x2f6]==1&&actor[0x2f7]==1&&
      v->model->enemy_entry&&gh_effect_registered_r101_em27_short_owner(
          v->model,&v->model->enemy_entry->object.view);
  const int west_counter=r100_stamp31_counter_voice_actor(v)||r105_escape_counter_clip(v);
  const uint8_t *gate_actor=r102_voice_actor(v);
  const unsigned west_stamp=h(actor+0x640);
  const int west_formation=v->model->root.size>=0x16c8&&w(actor+0x16c4)==6&&actor[0x1650]==2&&
     ((dependency==0x200&&west_stamp==3)||(dependency==0x202&&west_stamp==4)||(dependency==0x203&&west_stamp==5));
  const int west_wave=v->model->root.size>=0x16c8&&w(actor+0x16c4)==2&&!actor[0x1650]&&
     ((dependency==0x202&&west_stamp==29)||(dependency==0x203&&west_stamp==30));
  const int west_death=v->model->work&&v->model->work->room==0x100&&
     (west_formation||west_wave)&&
     (state==0x0701||state==0x0102)&&phase==1&&!h(actor+0x54a)&&v->part_index==-1;
  /* The original 25E790 and 25BCC0 motion SEQs play CORE B4. */
  if(!ema2_step&&!west_death&&!paired_death&&!recoil_step&&!r200_landing&&!side&&!blast_floor&&!em0f_grab_end&&!wave4_death&&!wave4_counter&&!card_counter&&!west_counter&&(!gate_actor||dependency!=0x200||gate_actor[0x2f6]!=1))return 0;
  const unsigned stamp=gate_actor?h(gate_actor+0x640):0,state=gate_actor?h(gate_actor+0x2f4):0;
  const int fallen=gate_actor&&state==2&&!h(gate_actor+0x54a)&&
      ((stamp==0x10&&!gate_actor[0x1650])||(stamp==11&&gate_actor[0x1650]==5));
  const int west=gate_actor&&stamp==7&&v->model->root.size>=0x16c8&&!gate_actor[0x1650]&&w(gate_actor+0x16c4)==2;
  const int counter=gate_actor&&((stamp==11&&gate_actor[0x1650]==5)||west)&&state==0x1d01&&gate_actor[0x2f7]==1;
  return (fallen||counter||paired_death||west_death||ema2_step||recoil_step||r200_landing||side||blast_floor||em0f_grab_end||wave4_death||wave4_counter||card_counter||west_counter)&&v->part_index==-1&&
    w(p)==0x00b40000u&&w(p+4)==0x0420006cu&&w(p+8)==0x25au&&w(p+12)==0x00200000u&&
    w(p+16)==0x00640064u&&w(p+20)==0x005a0040u&&w(p+24)==0x0080ff80u&&
    w(p+28)==0x00010000u&&w(p+32)==0x00060005u&&w(p+36)==0x301u&&
    w(p+40)==0xffffu&&!w(p+44)&&(!sample||(w(sample)==0xe6d0u&&w(sample+4)==16000&&
       w(sample+8)==0x5fc080ffu&&!w(sample+12)));
 }
 if(evade_step){
  const unsigned stamp=v->model->root.size>0x1650?h(actor+0x640):0;
  return dependency==0x20f&&v->model->root.size>0x1650&&v->model->work&&
    v->model->work->room==0x101&&v->part_index==-1&&actor[0x1650]==6&&
    gh_enemy202_is_r101_em0f_stamp(stamp)&&
    state==0x0a00&&actor[0x2f6]==1&&actor[0x2f7]==1&&
    w(p)==0x00b20000u&&w(p+4)==0x021c006bu&&w(p+8)==0x23c&&
    w(p+12)==0x00100000u&&w(p+16)==0x005a005au&&w(p+20)==0x005a0040u&&
    w(p+24)==0x0100ff00u&&w(p+28)==0x00030000u&&w(p+32)==0x00030005u&&
    w(p+36)==0x401u&&w(p+40)==0xffffu&&!w(p+44)&&
    (!sample||(w(sample)==0x99ee0u&&w(sample+4)==14000u&&
       w(sample+8)==0x5fc080ffu&&!w(sample+12)));
 }
 if(r101_step){
  const gh_title_player_view *root=&v->model->root;
  if(root->size<=0x1650||!v->model->work||v->part_index!=-1)return 0;
  const unsigned stamp=h(root->bytes+0x640);
  const unsigned appearance=root->bytes[0x1650];
  if(v->model->work->room!=0x101&&!r200_step)return 0;
  const int armed=dependency==0x203&&stamp==13&&appearance==0;
  const int scenery=dependency==0x227&&stamp==9&&appearance==4&&other_surface;
  const int r101_gate_step=dependency==0x227&&(stamp==10||stamp==11)&&appearance==4&&
    actor[0x2f6]==1&&(((state==0x0600||state==0x1600)&&!actor[0x2f7])||
     (state==0x0900&&actor[0x2f7]==1));
  const int r101_em00=dependency==0x200&&stamp==12&&appearance==4&&
    (state==0x0500||state==0x0600||state==0x0700||state==0x0800||state==0x0900||
     state==0x1500||state==0x4b00||
     (state==0x1300&&v->model->root.size>=0x16c8&&w(actor+0x16c4)==6))&&actor[0x2f6]==1&&
    (!actor[0x2f7]||((state==0x0800||state==0x0900)&&actor[0x2f7]==1));
  const int r101_home=v->model->root.size>=0x16c8&&w(actor+0x16c4)==6;
  const int r101_walk=dependency==0x200&&stamp==15&&!appearance&&other_surface&&
    ((actor[0x2f6]==1&&
      (((state==0x0500||state==0x0600||state==0x0900||state==0x1500)&&!actor[0x2f7])||
       ((state==0x0800||state==0x0900)&&actor[0x2f7]==1)||
       (state==0x1300&&r101_home&&!actor[0x2f7])))||
     (state==0x0800&&r101_home&&!actor[0x2f6]&&actor[0x2f7]==1));
  const int r101_em02=dependency==0x202&&stamp==5&&appearance==4&&
    other_surface&&actor[0x2f6]==1&&
    ((!actor[0x2f7]&&(state==0x0500||state==0x0600||state==0x0900||state==0x1500||
     (state==0x1300&&r101_home)))||
     (((state==0x0800&&r101_home)||state==0x0900)&&actor[0x2f7]==1));
  const int r101_em03=dependency==0x203&&!stamp&&appearance==1&&!other_surface&&
    actor[0x2f6]==1&&(((state==0x0500||state==0x1500)&&!actor[0x2f7])||(state==0x0900&&actor[0x2f7]==1));
  const int side_run=appearance==6&&actor[0x2f6]==1&&
    (((state==0x0600||state==0x0700)&&!actor[0x2f7])||
     (state==0x0900&&actor[0x2f7]==1)||
     (state==0x0700&&actor[0x2f7]==1&&
      ((dependency==0x203&&stamp==0x28&&other_surface)||(dependency==0x200&&stamp==0x18)||
       (dependency==0x202&&stamp==0x27))))&&
    ((dependency==0x200&&(stamp==0x16||stamp==0x18))||
     (dependency==0x202&&stamp==0x27)||(dependency==0x203&&(stamp==0x20||stamp==0x28))||
     (dependency==0x20f&&(state==0x0600||state==0x0900)&&
      gh_enemy202_is_r101_em0f_stamp(stamp)));
  const int em0f_escape=dependency==0x20f&&appearance==6&&
    v->model->root.size>=0x16c8&&w(actor+0x16c4)==7&&
    ((state==0x1300&&actor[0x2f6]==1)||(state==0x0800&&actor[0x2f6]<=1))&&
    actor[0x2f7]<=1&&gh_enemy202_is_r101_em0f_stamp(stamp);
  const int em0f_step=dependency==0x20f&&appearance==6&&
    (((state==0x0800||state==0x0900||state==0x0000||state==0x6c00||state==0x4b00)&&actor[0x2f6]==1)||
     (state==0x6300&&actor[0x2f6]==3))&&
    !actor[0x2f7]&&gh_enemy202_is_r101_em0f_stamp(stamp);
  const int side_step=appearance==6&&actor[0x2f6]==1&&!actor[0x2f7]&&
    ((stamp==0x20&&dependency==0x203&&((state==0x0800&&!other_surface)||state==0x1500))||
     (stamp==0x16&&dependency==0x200&&!other_surface&&
      (state==0x1500||state==0x0f01||state==0x0101))||
     (stamp==0x18&&dependency==0x200&&
      (state==0x0500||state==0x1500||((state==0x0900||state==0x4b00||state==0x0101)&&other_surface)))||
     (stamp==0x28&&dependency==0x203&&
      (state==0x0900||((state==0x0500||state==0x1500||state==0x0101)&&other_surface)))||
     (stamp==0x27&&dependency==0x202&&(state==0x1500||state==0x4b00||
      state==0x0101)));
  const int side_em27=dependency==0x227&&appearance==6&&gh_enemy202_is_r101_wave4_stamp(stamp)&&
     (state==0x0500||state==0x0600||state==0x0700||state==0x0900||state==0x1600||state==0x4b00||
      state==0x0800||state==0x0d01||state==0x0f01||state==0x1500||
      (state==0x0101&&root->size>=0x17d0&&(w(actor+0x17b4)==5||
       (w(actor+0x17b4)==3&&w(actor+0x17cc)))))&&actor[0x2f6]==1&&
     (!actor[0x2f7]||((state==0x0700||state==0x0800||state==0x0900)&&actor[0x2f7]==1));
  /* Original default turn row B0 plays material-routed CORE AA in phase 3. */
  const int side_em27_turn=dependency==0x227&&appearance==6&&gh_enemy202_is_r101_wave4_stamp(stamp)&&
     !state&&actor[0x2f6]==3&&!actor[0x2f7];
  const int side_em27_evade=dependency==0x227&&appearance==6&&gh_enemy202_is_r101_wave4_stamp(stamp)&&
     state==0x0a00&&actor[0x2f6]==1&&actor[0x2f7]==1;
  if(!r200_step&&!armed&&!scenery&&!r101_gate_step&&!r101_em00&&!r101_walk&&!r101_em02&&!r101_em03&&
     !side_run&&!em0f_step&&!em0f_escape&&!side_step&&!side_em27&&!side_em27_turn&&!side_em27_evade)return 0;
  return core_walk_sample_family(v->requested_program,program,p,sample);
 }
 if(hold_step){
  const gh_title_player_view *root=&v->model->root;
  const int r100=dependency==0x200&&root->size>=0x642&&h(root->bytes+0x640)==20&&
     v->model->work&&v->model->work->room==0x100&&v->part_index==-1;
  const uint8_t *r102=r102_voice_actor(v);
  const int r102_em00=r102&&dependency==0x200&&h(r102+0x640)==11&&r102[0x1650]==5&&
    h(r102+0x2f4)==0x4d00&&r102[0x2f6]==1;
  const unsigned stamp=root->size>0x1650?h(actor+0x640):0;
  const int em0f_walk=dependency==0x20f&&root->size>0x1650&&v->model->work&&
     v->model->work->room==0x101&&v->part_index==-1&&actor[0x1650]==6&&
     gh_enemy202_is_r101_em0f_stamp(stamp)&&
     state==0x0500&&actor[0x2f6]==1&&!actor[0x2f7];
  if(!r100&&!r102_em00&&!arena_hold&&!em0f_walk&&!r105_em27_voice_source(v)&&!r102_obstacle_voice_actor(v)&&
     r102_mount_voice_actor(v)<0)return 0;
  return core_ae_sample_family(p,sample);
 }
 /* CORE AC/AD is the same authored floor-surface pair on these cEm00
  * dependencies. Keep the same attached root and descriptor checks. */
 if(hard_step){
  if(v->part_index!=-1||(dependency!=0x200&&dependency!=0x202&&dependency!=0x203&&
     dependency!=0x227&&!r102_em0f_voice_source(v)))return 0;
 }else if(dependency==0x227){
  const uint8_t *east=r102_voice_actor(v);
  const int east_step=east&&v->part_index==-1&&h(east+0x640)==4&&!east[0x1650]&&
     !east[0x2f4]&&east[0x2f6]==1&&
     ((east[0x2f5]>=5&&east[0x2f5]<=8&&!east[0x2f7])||
      ((east[0x2f5]==7||east[0x2f5]==9)&&east[0x2f7]<=1));
  const int east_route=ground_step&&(r102_east_em27_route_voice(v,0x1300,0)||
      r102_east_em27_route_voice(v,0x0800,1));
  const gh_title_player_view *root=&v->model->root;
  const unsigned stamp=root->size>0x1650?h(actor+0x640):0;
  const int r101_step=ground_step&&v->part_index==-1&&v->model->work&&v->model->work->room==0x101&&
     gh_enemy202_is_r101_wave4_stamp(stamp)&&actor[0x1650]==6&&(state==0x0500||state==0x0600||state==0x0700||state==0x0800||state==0x0900||state==0x1600||state==0x4b00)&&
     actor[0x2f6]==1&&(!actor[0x2f7]||((state==0x0700||state==0x0800||state==0x0900)&&actor[0x2f7]==1));
  if(!r105_em27_voice_source(v)&&!east_step&&!east_route&&!r101_step&&
     !r102_east_em27_voice(v,0x1600,1))return 0;
 }else{
  const int r104_recovery=ground_step&&v->part_index==-1&&r104_em03_voice_actor(v)&&
      !actor[0x2f7]&&((state==0x1a00&&actor[0x2f6]==5)||(state==0x4b00&&actor[0x2f6]==1)||
                      (state==0x0101&&(actor[0x2f6]==1||actor[0x2f6]==3)));
  if(dependency!=0x200&&dependency!=0x202&&dependency!=0x203&&
     !r102_em0f_voice_source(v)&&!ema2_step&&!arena_boss_step&&!r104_recovery)return 0;
 }
 return core_walk_sample_family(v->requested_program,program,p,sample);
}
static int r100_em0a_formation_source(const struct voice *v)
{
 const gh_actor_model *model=v->model;
 if(!model||!model->work||model->work->room!=0x100)return 0;
 const gh_title_player_view *root=&model->root;
 return root->bytes&&root->size>0x1650&&root->original_vtable214==0x4479c8&&
    h(root->bytes+0x2fe)==0x202&&w(root->bytes+0x564)==0x20a&&
    !h(root->bytes+0x640)&&root->bytes[0x1650]==3;
}

static const uint8_t *r100_em0a_slide_actor(const struct voice *v)
{
 if(!r100_em0a_formation_source(v)||v->model->root.size<0x16c8)return NULL;
 const uint8_t *actor=v->model->root.bytes;
 return w(actor+0x214)==0x4479c8&&w(actor+0x16c4)==9?actor:NULL;
}

/* The upstairs guard can issue either rank sequence for the same slide. */
static int north_slide_sequence(const gh_actor_model *model,const gh_sequence_sound_proof *o,unsigned program)
{
 const gh_actor_motion *m=model->motion_owner;
 if(!gh_enemy_entry_model_is_r101_slide_owner(model)||model->root.bytes[0x17c3]||
    !m||!m->bound||!m->complete||m->b.model!=model||m->b.resource!=o->resource||
    m->start_frame_bits||m->flags||m->blend_frames!=10||
    m->motion.offset!=w(o->resource+0x98c)||m->sequence_offset!=o->sequence_offset||
    (o->sequence_offset!=w(o->resource+0x990)&&o->sequence_offset!=w(o->resource+0x994))||
    h(m->pending_sound.sequence_record)!=(program==6?10:39))return 0;
 const gh_actor_motion_invocation *c=&m->original_call;
 return c->complete&&c->release_previous&&c->model==model&&c->work==model->work&&
    c->resource==o->resource&&c->resource_bytes==o->resource_bytes&&
    c->motion_offset==m->motion.offset&&c->candidate_offset==o->sequence_offset&&
    !c->start_frame_bits&&!c->flags&&c->blend_frames==10;
}

/* Preserve the authenticated cue through a retry or a detached voice. */
static int em0a_slide_local_origin(const struct voice *v,int16_t bank,int16_t program)
{
 return v->sequence_local_slide&&v->requested_bank==bank&&
    v->requested_program==program&&(program==6||program==0x18)&&
    (v->model?(gh_enemy_entry_model_is_registered(v->model)&&
       v->model->enemy_entry->resource.bytes==v->sequence_resource):v->combat_profile);
}

/* 21F658 C1. Both rank SEQs on each row contain the same local 6.
 * Authenticate the live record before retaining the cue for deferred PCM. */
/* MD2 attacks and recoveries share local sounds. Authenticate the original
 * C1 and the current record before reserving the voice or retrying it. */
static int md2_clip_origin(const struct voice *v,const gh_sequence_sound_proof *o,int recovery)
{
 if(!gh_enemy_entry_model_has_registered_resource(v->model))return 0;
 const uint8_t *p=v->model->root.bytes;
 const uint32_t state=w(p+0x2f4);
 /* 232FA0 also issues 8F0. Its own local 6 is the first record
  * at frame five. The adjacent timed 8E4 cue belongs to 21F658. */
 const int wide=state==0x00014500u;
 const int windup=state==0x00011a00u&&h(p+0x2fe)==0x202;
 /* 240548 binds 884/888 without releasing a predecessor. The
  * side-arena arrival issues local 6 on the sixth frame of this fall. */
 const int arrival=state==0x00017500u&&h(p+0x2fe)==0x202&&
    v->model->work&&v->model->work->room==0x101&&h(p+0x640)==33&&p[0x1650]==6&&
    v->model->enemy_entry->request.entry_number==33&&v->model->enemy_entry->request.appearance==6;
 const unsigned blend=arrival?3:10;
 if((recovery?(state!=0x00016b00u&&state!=0x00016c00u):(!wide&&!windup&&!arrival&&state!=0x00011500u))||
    v->part_index!=-1||!o||o->source_bank!=1||o->source_flags||o->variations||
    !v->model->enemy_entry||
    !gh_effect_registered_em0a_charge_owner(v->model,&v->model->enemy_entry->object.view))return 0;
 const gh_actor_motion *m=v->model->motion_owner;
 const uint8_t *r=o->resource;
 if(!m||r!=v->model->enemy_entry->resource.bytes||o->resource_bytes!=v->model->enemy_entry->resource.file_extent||
    m->motion.bytes!=r||m->motion.size!=o->resource_bytes||m->start_frame_bits||m->blend_frames!=blend||
    p[0x17c3]>1||m->flags!=2u*p[0x17c3]||w(p+0x6ec)||m->b.borrowed_resource_owner||
    m->b.borrowed_resource_entry||m->b.borrowed_resource_pools||m->b.borrowed_resource_handle||
    m->b.borrowed_resource_snapshot_known)return 0;
 const gh_actor_motion_invocation *call=&m->original_call;
 unsigned frame=0;
 if(recovery){
  /* 23C620 draws B84..BAC with random % 6. Both 6B and 6C
   * can emit local 6 from BAC's frame-38 record. */
  static const struct {uint16_t row;uint8_t index,frame,program;} cues[]={
   {0xb84,0,20,11},{0xb8c,0,20,10},{0xb94,2,17,10},
   {0xb9c,0,41,4},{0xb9c,1,69,4},{0xba4,0,30,11},{0xbac,0,38,6}};
  if(o->resource_bytes<0xbb4||h(p+0x2fe)!=0x202)return 0;
  for(unsigned i=0;i<sizeof(cues)/sizeof(*cues);i++){
   const size_t row=cues[i].row;
   if(o->record_index==cues[i].index&&
      o->source_program==cues[i].program&&m->motion.offset==w(r+row)&&
      o->sequence_offset==w(r+row+4)){frame=cues[i].frame;break;}
  }
  if(!frame)return 0;
 }else if(arrival){
  if(o->source_program!=6||o->record_index||m->flags||m->motion.offset!=w(r+0x884)||
     o->sequence_offset!=w(r+0x888))return 0;
  frame=6;
 }else if(windup){
  /* 224090 opens 950/954 without releasing the previous clip. */
  if(o->source_program!=6||o->record_index||m->flags||m->motion.offset!=w(r+0x950)||
     o->sequence_offset!=w(r+0x954))return 0;
  frame=2;
 }else{
  const size_t row=o->record_index==1?0x8e4:0x8f0;
  if(o->source_program!=6||o->record_index>1||(wide&&row!=0x8f0)||m->motion.offset!=w(r+row)||
     (o->sequence_offset!=w(r+row+4)&&o->sequence_offset!=w(r+row+8)))return 0;
  frame=row==0x8e4?9:5;
 }
 return m->sequence_time>=frame&&m->sequence_time<frame+m->sequence_window&&
    w(m->pending_sound.sequence_record)==((uint32_t)o->source_program<<16|frame)&&
    !w(m->pending_sound.sequence_record+4)&&w(m->pending_sound.sequence_record+8)==1&&
    call->complete&&!!call->release_previous==!(windup||arrival)&&call->model==v->model&&call->work==v->model->work&&
    call->resource==r&&call->resource_bytes==o->resource_bytes&&call->motion_offset==m->motion.offset&&
    call->candidate_offset==o->sequence_offset&&!call->start_frame_bits&&call->blend_frames==blend&&
    call->flags==m->flags;
}

static int em0a_local_voice_pcm(int16_t program,const uint8_t *p,const uint8_t *sample)
{
 if(program<4||program>6)return 0;
 static const uint32_t offsets[]={0x9c80u,0xae40u,0xbbb0u};
 const uint32_t gain=program==5?0x00780078u:0x007d007du;
 return w(p+4)==(0x022a0000u|(unsigned)(program-1))&&w(p+8)==0x250&&
    w(p+16)==gain&&!w(p+24)&&w(p+28)==0x00060000u&&
    w(p+32)==(program==4?0x00010185u:0x00010085u)&&w(p+36)==0x400&&
    (!sample||(w(sample)==offsets[program-4]&&w(sample+4)==11025&&
              w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
}

static int em0a_attack_voice_profile(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 /* Authenticated EM02 row95C/960, frame5/13: logical-bank1 program18.
  * Keep the admitted SEQ origin while queued, independently of later AI state. */
 if(v->sequence_em0a_charge&&v->part_index==-1&&v->requested_bank==bank&&
    v->requested_program==18&&program==18&&v->model&&
    gh_enemy_entry_model_is_registered(v->model)&&
    v->model->enemy_entry->resource.bytes==v->sequence_resource)
  return h(p)==(unsigned)bank&&h(p+2)==18&&w(p+4)==0x0223000du&&
    w(p+8)==0x23c&&w(p+12)==0x00200000u&&w(p+16)==0x00500050u&&
    w(p+20)==0x005a0040u&&w(p+24)==0x0080ff80u&&w(p+28)==0x00040000u&&
    w(p+32)==0x00050005u&&w(p+36)==0x300&&w(p+40)==0xffff&&!w(p+44)&&
    (!sample||(w(sample)==0x5be0&&w(sample+4)==16000&&
      w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
 const uint8_t *arena=r103_em0a_voice_actor(v);
 const unsigned arena_state=arena?h(arena+0x2f4):0;
 const uint8_t *west=r100_em0a_slide_actor(v);
 /* A fresh cue requires phase1. Only that same fully decoded voice may
  * prepare its unchanged descriptor/sample after the opening advances. */
 const int west_slide=west&&(w(west+0x2f4)==0x00011900u||
     (sample&&v->r100_slide18_origin&&v->combat_profile&&
      v->requested_bank==bank&&v->info.bank==bank&&v->info.program==program));
 const int strike=v->sequence_em0a_strike&&v->requested_program==6&&program==6&&
    v->requested_bank==bank&&gh_enemy_entry_model_has_registered_resource(v->model)&&
    v->model->enemy_entry->resource.bytes==v->sequence_resource&&
    gh_effect_registered_em0a_charge_owner(v->model,&v->model->enemy_entry->object.view);
 const int recovery=v->sequence_em0a_recovery&&v->requested_program==program&&v->requested_bank==bank&&
    gh_enemy_entry_model_has_registered_resource(v->model)&&
    v->model->enemy_entry->resource.bytes==v->sequence_resource&&
    gh_effect_registered_em0a_charge_owner(v->model,&v->model->enemy_entry->object.view);
 const int arena_local=arena&&v->sequence_em0a_charge&&v->model->enemy_entry&&
    v->model->enemy_entry->resource.bytes==v->sequence_resource&&
    gh_enemy_entry_model_has_registered_resource(v->model);
 const int arena_cue=arena&&(arena_local||arena_state==0x7500||
    ((arena_state==0x1900||arena_state==0x4500||arena_state==0x4b00||arena_state==0x6c00)&&
     arena[0x2f6]==1&&!arena[0x2f7]))&&
    v->requested_program==6&&program==6;
 const int arena_close=arena&&!arena[0x2f7]&&v->requested_program==4&&(program==4||program==5)&&
    (v->registered_r103_md2_air||(arena_state==0x4c00&&(arena[0x2f6]==1||arena[0x2f6]==3))||
     ((arena_state==0x1500||arena_state==0x4400||arena_state==0x6c00)&&arena[0x2f6]==1));
 const int arena_strike_tail=arena&&(arena_state==0x1500||arena_state==0x4400||arena_state==0x4500)&&
    arena[0x2f6]==1&&!arena[0x2f7]&&
    v->requested_program==0x2c&&program==0x2c;
 if((recovery||(arena&&arena_state==0x6c00&&arena[0x2f6]==1&&!arena[0x2f7]))&&
    em0a_actor_bank(v,bank)&&v->part_index==-1&&v->requested_program==program&&
    (program==0xa||program==0xb))
  return h(p)==(unsigned)bank&&h(p+2)==(unsigned)program&&
    w(p+4)==(0x022b0000u|(unsigned)(program-2))&&
    w(p+8)==0x255&&w(p+12)==0x00200000u&&w(p+16)==(program==0xa?0x007d007du:0x00780078u)&&
    w(p+20)==0x005a0040u&&!w(p+24)&&w(p+28)==0x00030000u&&
    w(p+32)==0x00010085u&&w(p+36)==0x400&&w(p+40)==0xffff&&!w(p+44)&&
    (!sample||(w(sample)==(program==0xa?0x19130u:0x1bfd0u)&&w(sample+4)==11025&&
      w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
 if(((arena&&arena_state==0x1900&&arena[0x2f6]==1&&!arena[0x2f7])||west_slide||
     em0a_slide_local_origin(v,bank,program))&&
    em0a_actor_bank(v,bank)&&v->part_index==-1&&v->requested_program==0x18&&program==0x18)
  return h(p)==(unsigned)bank&&h(p+2)==0x18&&w(p+4)==0x02230010u&&
    w(p+8)==0x23c&&w(p+12)==0x00200000u&&
    w(p+16)==0x007f007fu&&w(p+20)==0x005a0040u&&w(p+24)==0x0080ff80u&&
    !w(p+28)&&w(p+32)==5&&w(p+36)==0x300&&w(p+40)==0xffff&&!w(p+44)&&
    (!sample||(w(sample)==0x1ea40u&&w(sample+4)==16000u&&
      w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
 const uint8_t *actor=r102_em0a_voice_actor(v);
 const int gate_slide6=program==6&&em0a_slide_local_origin(v,bank,program);
 /* Original EM02 row950/954 (SEQ318A00 frame2) retains the live EM0A bank.
  * Only the published charge owner may use its unchanged program6 sample. */
 const int gate_charge=actor&&v->requested_bank==bank&&v->requested_program==6&&program==6&&
    w(actor+0x2f4)==0x00011a00u&&gh_enemy_entry_model_is_registered(v->model);
 const int gate_attack=gate_slide6||gate_charge||
    (actor&&v->registered_gate_md2_air&&v->requested_program==4&&(program==4||program==5))||(actor&&
    (((h(actor+0x2f4)==0x1500||h(actor+0x2f4)==0x4400)&&actor[0x2f6]==1&&
      ((v->requested_program==0x2c&&program==0x2c)||
       (v->requested_program==4&&(program==4||program==5))))||
     ((h(actor+0x2f4)==0x4500||h(actor+0x2f4)==0x4b00||
       (h(actor+0x2f4)==0x6b00&&!actor[0x2f7])||h(actor+0x2f4)==0x6c00)&&
      actor[0x2f6]==1&&v->requested_program==6&&program==6)||
     (h(actor+0x2f4)==0x4500&&actor[0x2f6]==1&&v->requested_program==0x2c&&program==0x2c)||
     (h(actor+0x2f4)==0x6c00&&actor[0x2f6]==1&&v->requested_program==4&&(program==4||program==5))||
     (h(actor+0x2f4)==0x4c00&&(actor[0x2f6]==1||actor[0x2f6]==3)&&
      v->requested_program==4&&(program==4||program==5))));
 if(!em0a_actor_bank(v,bank)||v->part_index!=-1||
    (!r100_em0a_formation_source(v)&&!gate_attack&&!strike&&!recovery&&!arena_cue&&!arena_close&&!arena_strike_tail)||
    h(p+2)!=(unsigned)program||w(p+12)!=0x00200000u||w(p+20)!=0x005a0040u||
    w(p+40)!=0xffff||w(p+44))return 0;
 if(v->requested_program==0x2c&&program==0x2c)
    return w(p+4)==0x020b0013u&&w(p+8)==0x246&&w(p+16)==0x005a005au&&
      w(p+24)==0x0080ff00u&&!w(p+28)&&w(p+32)==5&&w(p+36)==0x300&&
      (!sample||(w(sample)==0x237f0u&&w(sample+4)==16000&&
                w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
 if(!((v->requested_program==4&&(program==4||program==5))||
      (v->requested_program==6&&program==6)))return 0;
 return em0a_local_voice_pcm(program,p,sample);
}

static unsigned r101_side_arena_landing_dependency(const struct voice *v)
{
 const gh_actor_model *model=v->model;
 if(!model||!model->work||model->work->room!=0x101||v->part_index!=-1)return 0;
 const uint8_t *actor=model->root.bytes;
 if(!actor||model->root.size<=0x1650||model->root.original_vtable214!=0x4479c8||
    h(actor+0x2fe)!=0x202||actor[0x1650]!=6||h(actor+0x2f4)!=0x7500||
    actor[0x2f7]||!actor[0x2f6]||actor[0x2f6]>3)return 0;
 const unsigned stamp=h(actor+0x640);
 return stamp>=0x16&&stamp<=0x28?w(actor+0x564):0;
}

/* Original R102 and R103 SEQs share enemy-bank program 6 across landings and the
 * area 0B EM02 attack. EM00 and EM03 have a second sample. CORE 8E is common. */
static uint32_t enemy_scene_motion_sample(const struct voice *v,int16_t bank,int16_t program,const uint8_t *p)
{
 static const struct {
  uint16_t gain;
  uint32_t sample[2];
 } actors[]={
  {125,{0x3b80,0}},
  {127,{0x3430,0x40f0}},
  {125,{0x5b60,0x7700}}
 };
 if(!v->source_owner||v->requested_bank!=bank)return 0;
 const uint8_t *boss=r103_boss_voice_actor(v);
 const int boss_landing=boss&&h(boss+0x2f4)==0x7500;
 const int boss_throw_partner=boss&&w(boss+0x564)==0x214&&
    h(boss+0x2f4)==0x5200&&boss[0x2f6]==3&&!boss[0x2f7];
 /* EM14 shares its original program 19 between melee and joining the throw. */
 if((boss_throw_partner||(boss&&w(boss+0x564)==0x214&&h(boss+0x2f4)==0x1600&&boss[0x2f6]==1))&&
    v->part_index==-1&&bank>=1&&bank!=2&&bank!=3&&v->requested_program==0x19&&program==0x19){
  return w(p)==(0x00190000u|(uint16_t)bank)&&w(p+4)==0x022b0013u&&w(p+8)==0x255u&&
    w(p+12)==0x00200000u&&w(p+16)==0x00780078u&&w(p+20)==0x005a0040u&&w(p+24)==0x0064ff38u&&
    w(p+28)==0x00080000u&&w(p+32)==0x00010085u&&w(p+36)==0x400u&&
    w(p+40)==0xffffu&&!w(p+44)?0x1c9b0u:0;
 }
 const int boss_grab_attempt=r103_boss_grab_attempt(boss);
 const int boss_hold_death=r103_em14_hold_voice(v,boss,5);
 const int boss_attack=boss&&h(boss+0x2f4)==0x1500&&v->part_index==-1&&boss[0x2f6]==1;
 if(boss_attack&&w(boss+0x564)==0x214&&bank>=1&&bank!=2&&bank!=3&&
    v->requested_program==0x1a&&program==0x1a){
  return w(p)==(0x001a0000u|(uint16_t)bank)&&w(p+4)==0x022b0014u&&w(p+8)==0x255u&&
    w(p+12)==0x00200000u&&w(p+16)==0x00780078u&&w(p+20)==0x005a0040u&&w(p+24)==0x0064ff38u&&
    w(p+28)==0x00080000u&&w(p+32)==0x00010085u&&w(p+36)==0x400u&&
    w(p+40)==0xffffu&&!w(p+44)?0x1b2c0u:0;
 }
 /* Row 138 requests EM14.SES 5 directly. It uses the same descriptor
  * as variant 1 of program 4 without drawing that variation. */
 const int em15_combo=v->sequence_em15_combo&&boss&&v->part_index==-1&&
    v->sequence_resource==v->model->enemy_entry->resource.bytes;
 const int local4=v->sequence_boss_local4&&boss&&gh_enemy_entry_model_is_registered(v->model)&&
    v->sequence_resource==v->model->enemy_entry->resource.bytes;
 /* EM04 row 7D8 plays the boss's program 4 and CORE 85 in the hold. */
 if(bank>=1&&bank!=2&&bank!=3&&
    (((local4||v->registered_r103_boss_air||r103_em15_throw_in_motion(boss)||boss_attack||
       r103_em14_hold_voice(v,boss,3)||boss_hold_death)&&v->requested_program==4&&(program==4||program==5))||
     (em15_combo&&v->requested_program==5&&program==5))){
  const unsigned alternate=program==5;
  return w(p)==(((uint32_t)program<<16)|(uint16_t)bank)&&w(p+4)==0x022a0003u+alternate&&
    w(p+8)==0x250u&&w(p+12)==0x00200000u&&w(p+16)==0x00800080u&&w(p+20)==0x005a0040u&&
    w(p+24)==0x00c8ff38u&&w(p+28)==0x00060000u&&w(p+32)==(alternate?0x00010085u:0x00010185u)&&
    w(p+36)==0x400u&&w(p+40)==0xffffu&&!w(p+44)?(alternate?0x10da0u:0x104d0u):0;
 }
 /* The 214/215 bank group resolves these authored program-6 cues to EM14.SES. */
 const int linked_attack=v->sequence_linked_turn&&v->model&&
    gh_enemy_entry_model_is_registered(v->model)&&v->sequence_resource==v->model->enemy_entry->resource.bytes;
 if(((((boss_landing||boss_grab_attempt||boss_attack)&&boss[0x2f6]==1)||boss_hold_death)||linked_attack||em15_combo)&&
    bank>=1&&bank!=2&&bank!=3&&v->requested_program==6&&program==6){
  return w(p)==(0x00060000u|(uint16_t)bank)&&w(p+4)==0x002a0005u&&w(p+8)==0x250u&&
    w(p+12)==0x00200000u&&w(p+16)==0x00800080u&&w(p+20)==0x005a0040u&&w(p+24)==0x00c8ff38u&&
    w(p+28)==0x00060000u&&w(p+32)==0x00010085u&&w(p+36)==0x400u&&
    w(p+40)==0xffffu&&!w(p+44)?0x11420u:0;
 }
 const int mount=r102_mount_voice_actor(v);
 const unsigned side_arena=r101_side_arena_landing_dependency(v);
 const gh_actor_model *side_model=v->model;
 const uint8_t *side_root=side_model&&side_model->work&&side_model->work->room==0x101&&
    side_model->root.size>0x1650&&side_model->root.original_vtable214==0x4479c8&&v->part_index==-1?
    side_model->root.bytes:NULL;
 const unsigned side_stamp=side_root?h(side_root+0x640):0;
 const gh_actor_motion *hold=side_model?side_model->motion_owner:NULL;
 const gh_enemy_entry *hold_entry=side_model?side_model->enemy_entry:NULL;
 /* Original 236190 binds 518/51C; its CORE AE cue maps to B8 on surface 4. */
 const int card_hold=side_root&&hold_entry&&w(side_root+0x2f4)==0x00014d00u&&
    gh_effect_registered_r101_em27_short_owner(side_model,&hold_entry->object.view)&&
    hold&&hold->bound&&hold->complete&&hold->sequence_valid&&
    hold_entry->resource.file_extent>=0x520&&hold->b.model==side_model&&
    hold->b.resource==hold_entry->resource.bytes&&
    hold->motion.offset==w(hold_entry->resource.bytes+0x518)&&
    hold->sequence_offset==w(hold_entry->resource.bytes+0x51c);
 const int side_em0f_floor_cue=side_root&&h(side_root+0x2fe)==0x202&&side_root[0x1650]==6&&w(side_root+0x564)==0x20f&&
    gh_enemy202_is_r101_em0f_stamp(side_stamp)&&
    side_root[0x2f6]==1&&
    (((h(side_root+0x2f4)==0x1500||h(side_root+0x2f4)==0x0500)&&!side_root[0x2f7])||
     (h(side_root+0x2f4)==0x0a00&&side_root[0x2f7]==1));
 if(side_root&&!bank&&v->requested_program==0xb8&&program==0xb8&&
    ((side_arena&&side_root[0x2f6]==3)||side_em0f_floor_cue||card_hold)){
  return w(p)==0x00b80000u&&w(p+4)==0x021c006fu&&w(p+8)==0x23cu&&
    w(p+12)==0x00100000u&&w(p+16)==0x003c003cu&&w(p+20)==0x005a0040u&&
    w(p+24)==0x0100ff00u&&w(p+28)==0x00030000u&&w(p+32)==0x00030005u&&
    w(p+36)==0x401u&&w(p+40)==0xffffu&&!w(p+44)?0x9e000u:0;
 }
 const uint8_t *arena=r103_em00_voice_actor(v);
 const uint8_t *em03=r103_em03_voice_actor(v);
 const uint8_t *em0a=r102_em0a_voice_actor(v);
 const int arena_landing=arena&&h(arena+0x2f4)==0x7500;
 const int arena_em03_landing=em03&&h(em03+0x2f4)==0x7500;
 const uint8_t *arena_em0a=r103_em0a_voice_actor(v);
 const unsigned arena_em0a_state=arena_em0a?h(arena_em0a+0x2f4):0;
 const int arena_em0a_landing=arena_em0a&&(arena_em0a_state==0x7500||
    (arena_em0a_state==0x6c00&&arena_em0a[0x2f6]==1&&!arena_em0a[0x2f7]));
 const int arena_attack=arena&&h(arena+0x2f4)==0x1500;
 const int arena_em03_attack=em03&&(((h(em03+0x2f4)==0x1500||h(em03+0x2f4)==0x4b00)&&
    em03[0x2f6]==1)||(r103_throw_voice(v,bank,6)));
 const int retreat=em0a&&h(em0a+0x2f4)==0x6c00&&em0a[0x2f6]==1;
 const gh_title_player_view *root=v->model?&v->model->root:NULL;
 const uint8_t *actor=root&&root->size>0x1650?root->bytes:NULL;
 const unsigned stamp=actor?h(actor+0x640):0;
 const int side_em0f=actor&&root->original_vtable214==0x4479c8&&v->model->work&&
    v->model->work->room==0x101&&v->part_index==-1&&h(actor+0x2fe)==0x202&&
    w(actor+0x564)==0x20f&&actor[0x1650]==6&&
    gh_enemy202_is_r101_em0f_stamp(stamp)&&
    actor[0x2f6]==1&&((h(actor+0x2f4)==0x0a00&&actor[0x2f7]==1)||
      ((h(actor+0x2f4)==0x4b00||h(actor+0x2f4)==0x0500)&&!actor[0x2f7]));
 if(!bank&&(mount>=0||r102_obstacle_voice_actor(v)||side_arena||side_em0f||retreat||arena_landing||arena_em03_landing||
    arena_em0a_landing||boss_landing||boss_throw_partner||r103_boss_paired_attack(boss)||
    (v->part_index==-1&&r103_pincer_flank_audio(boss)))&&
    v->requested_program==0x8e&&program==0x8e)
  return w(p)==0x008e0000u&&w(p+4)==0x020b005du&&w(p+8)==0x246&&
    w(p+12)==0x00200000&&w(p+16)==0x005a005au&&w(p+20)==0x005a0040&&
    w(p+24)==0x00800080u&&w(p+28)==0x00060000&&w(p+32)==0x00030005u&&
    w(p+36)==0x300&&w(p+40)==0xffff&&!w(p+44)?0x57420u:0;
 /* The AT0B EM02 uses the same authored voice for the 4E motion and
  * the late selector 15 attack. */
 if(bank>=4&&v->requested_program==4&&(program==4||program==5)&&
    (r100_wave_em02_action_voice(v,0x4e00)||r100_at3_em02_combo_voice(v)||r102_em02_route_voice(v,0x4e00)||
     (r102_em02_route_voice(v,0x1500)&&v->model->root.bytes[0x2f6]==1))){
  const unsigned alternate=(unsigned)(program-4);
  return w(p)==((uint32_t)program<<16|(uint16_t)bank)&&
    w(p+4)==0x022a0003u+alternate&&w(p+8)==0x250&&w(p+12)==0x00200000&&
    w(p+16)==(alternate?0x007d007d:0x00780078)&&w(p+20)==0x005a0040&&
    w(p+24)==0x00c8ff38&&w(p+28)==0x00060000&&
    w(p+32)==(alternate?0x00010085:0x00010185)&&w(p+36)==0x400&&
    w(p+40)==0xffff&&!w(p+44)?(alternate?0x32a0u:0x2c00u):0;
 }
 const int wave_throw=r100_wave_em02_action_voice(v,0x4e00)&&v->model->root.bytes[0x2f6]==5;
 if(wave_throw&&bank>=4&&v->requested_program==0xb&&program==0xb)
  return h(p)==(unsigned)bank&&h(p+2)==0xb&&w(p+4)==0x022d0009u&&
    w(p+8)==0x255u&&w(p+12)==0x00200000u&&w(p+16)==0x00730073u&&
    w(p+20)==0x005a0040u&&w(p+24)==0x0064ff38u&&w(p+28)==0x00030000u&&
    w(p+32)==0x00010085u&&w(p+36)==0x400u&&w(p+40)==0xffffu&&!w(p+44)?58208u:0;
 const int wave_em02=wave_throw||r100_at3_em02_combo_voice(v)||
    (r100_wave_em02_action_voice(v,0x4b00)&&v->model->root.bytes[0x2f6]==1);
 const int index=wave_em02||r102_em02_route_voice(v,0x1500)||r102_em02_route_voice(v,0x4b00)||side_arena==0x202?0:
     (arena_landing||arena_attack||side_arena==0x200)?1:
     (arena_em03_landing||arena_em03_attack||side_arena==0x203)?2:mount;
 if(index<0||bank<1||bank==2||bank==3||v->requested_program!=6||(program!=6&&program!=7))return 0;
 const unsigned alternate=(unsigned)(program-6);
 const uint32_t variants=program==6&&actors[index].sample[1]?0x10185u:0x10085u;
 if(!actors[index].sample[alternate]||
    w(p)!=((uint32_t)program<<16|(uint16_t)bank)||w(p+4)!=(0x022a0005u+alternate)||
    w(p+8)!=0x250||w(p+12)!=0x00200000||w(p+16)!=actors[index].gain*0x10001u||
    w(p+20)!=0x005a0040||w(p+24)!=0x00c8ff38||w(p+28)!=0x00060000||
    w(p+32)!=variants||w(p+36)!=0x400||w(p+40)!=0xffff||w(p+44))return 0;
 return actors[index].sample[alternate];
}

/* Both R101 and R203 use the same CORE 111 impact sample on PL00.
 * The R101 weapon sequence and CORE 140 remain separate sources. */
#include "game_player_r700_projectile_sound.h"
#include "game_player_r301_368_combo_sound.h"
#include "game_player_r301_cannon.h"
/* A queued PL06 cue may outlive the synchronous frame and its C1.
 * Keep only the authenticated birth bit and the actual registered PL00 binding. */
static int r301_player_cannon_voice_live(const struct voice *v)
{
  return v->registered_r301_player_cannon && v->source_owner && v->direct_request && v->part_index == -1 &&
         v->model && v->model->motion_owner && gh_r301_cannon_binding(&v->model->motion_owner->b) &&
         !v->requested_bank && (v->requested_program == 0xce || v->requested_program == 0x111);
}
static int r301_368_player111_live(const struct voice *v)
{
  const gh_object_view *r = &v->r301_368_player111_resource;
  return v->registered_r301_368_player111 && r->source.owner && r->file_extent_known && r->kind == 0x270 &&
         r->file_extent == 5085312u && r->size >= r->file_extent &&
         !gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent);
}
static int core_r101_weapon_player_impact_profile(const struct voice *v,int16_t bank,
 int16_t program,const uint8_t *p,const uint8_t *sample)
{
 if(!v->source_owner||v->requested_bank||bank||v->requested_program!=program||
    (program!=0x140&&program!=0x111)||v->part_index!=-1)return 0;
 if(v->model){
  const gh_title_player_view *actor=&v->model->root;
  if(!v->model->work||!actor->bytes||actor->size<0x300)return 0;
  const int gene=actor->original_vtable214==0x41d220&&h(actor->bytes+0x2fe)==0x100;
  /*129928 forwards the authenticated OM361 Take's CORE111/140 cue.
   * The direct PL00 response keeps the same descriptor/sample as R101. */
  const int r702_player = gene && v->model->work->room == 0x702 && v->direct_request &&
                          v->model->native_identity == v->model && v->model->bound &&
                          v->model->parts_ready && w(actor->bytes + 0x214) == 0x41d220 &&
                          /*109A80 forwards the same committed CORE cue for01 and ordinary
       *00 reactions, including original129928 variant2. */
                          (((h(actor->bytes + 0x2f4) == 0x101 || h(actor->bytes + 0x2f4) == 0) &&
                            actor->bytes[0x2f6] == 1 && actor->bytes[0x2f7] <= 2) ||
                           /*109A80 forwards the committed Take cue before the reaction
                            *changes the player's action. OM361's original111 and140
                            *can both arrive during0601 phases1..3 or0B00 phase1. */
                           ((h(actor->bytes + 0x2f4) == 0x0601 && actor->bytes[0x2f6] >= 1 &&
                             actor->bytes[0x2f6] <= 3 && !actor->bytes[0x2f7]) ||
                            w(actor->bytes + 0x2f4) == 0x00010b00u));
  const int r700_projectile = gene && program==0x111 && v->registered_r700_player_111 && v->direct_request &&
      (v->model->work->room==0x700||v->model->work->room==0x401) &&
      v->model->native_identity==v->model && v->model->bound &&
      v->model->ready && v->model->parts_ready && w(actor->bytes+0x214)==0x41d220;
  if (v->model->work->room != 0x101 && !(gene && v->model->work->room == 0x203 && program == 0x111) &&
      !r702_player && !r700_projectile &&
      !(gene && program == 0x111 && v->direct_request && v->model->work->room == 0x301 &&
        v->model->native_identity == v->model && v->model->bound && v->model->ready &&
        v->model->parts_ready && r301_368_player111_live(v)))
    return 0;
  const int armed_sequence=program==0x111&&actor->original_vtable214==0x4479c8&&
     actor->size>0x1650&&h(actor->bytes+0x2fe)==0x202&&w(actor->bytes+0x564)==0x203&&
     h(actor->bytes+0x640)==13&&!actor->bytes[0x1650];
  if(!gene&&!armed_sequence)return 0;
 }else if(!v->combat_profile)return 0;
 const int follow_up=program==0x111;
 return w(p)==((uint32_t)program<<16)&&w(p+4)==(follow_up?0x04060084u:0x040600a5u)&&
        w(p+8)==0x50&&w(p+12)==0x00200000&&
        w(p+16)==(follow_up?0x006e006eu:0x007f007fu)&&w(p+20)==0x005a0040&&
        !w(p+24)&&w(p+28)==0x00060000&&w(p+32)==0x00030005&&
        w(p+36)==1&&w(p+40)==0xffff&&!w(p+44)&&
        (!sample||(w(sample)==0x4e6a0&&w(sample+4)==16000&&
                  w(sample+8)==0x5fc080ff&&!w(sample+12)));
}

/* Original10BC7C CORECE remaps through the existing CORE200..232
 * rule to PL00 bank3/program6. Never render the disabled CORECE row. */
/* PL06's 94C return swing has a three-way CA variation followed
 * by CORE17. The variation has already consumed its original MT draw. */
static int r301_return_swing_pcm(const struct voice *v, int16_t bank, int16_t program, const uint8_t *p,
                                 const uint8_t *sample)
{
  if (!v->source_owner || v->direct_request || v->part_index != -1 || v->requested_bank || !v->model ||
      !v->model->motion_owner || !gh_r301_cannon_binding(&v->model->motion_owner->b))
    return 0;
  if (v->requested_program == 0x17) {
    static const uint32_t d[] = {0x170000, 0x20b0010, 0x46, 0x210000, 0x460046, 0x5a0040,
                                 0x80ff80, 0xff0000,  4,    0x300,    0xffff,   0};
    static const uint32_t a[] = {0xa2f60, 16000, 0x5fc080ff, 0};
    return !bank && program == 0x17 && !memcmp(p, d, sizeof d) && (!sample || !memcmp(sample, a, sizeof a));
  }
  if (bank != 3 || program < 2 || program > 4 || v->requested_program != 0xc8 + program)
    return 0;
  const uint32_t d[] = {((uint32_t)program << 16) | 3u,
                        0xf0000u + (unsigned)program,
                        0x50,
                        0x210000,
                        0x7f007f,
                        0x5a0040,
                        program == 4 ? 0xff80ff80u : 0u,
                        0xff0000,
                        5,
                        0,
                        0xffff,
                        0};
  const uint32_t a[] = {program == 2 ? 0x2ec0u : program == 3 ? 0x44d0u : 0x2440u, 11025, 0x5fcb80ff, 0};
  return !memcmp(p, d, sizeof d) && (!sample || !memcmp(sample, a, sizeof a));
}
static int r301_player_cannon_pcm(const struct voice *v, int16_t bank, int16_t program, const uint8_t *p,
                                  const uint8_t *sample)
{
  if (v->registered_r301_player_cannon == 2)
    return r301_return_swing_pcm(v, bank, program, p, sample);
  if (!r301_player_cannon_voice_live(v))
    return 0;
  if (v->requested_program == 0x111) {
    /* CORE111 has zero variants at +21. The 3 at +22 is the duplicate limit. */
    if (bank || program != 0x111 || v->variants || w(p) != 0x01110000u)
      return 0;
    uint64_t hash = UINT64_C(14695981039346656037);
    for (unsigned k = 4; k < 48; k++)
      hash = (hash ^ p[k]) * UINT64_C(1099511628211);
    return hash == UINT64_C(0xad24bc1f0b0587de) &&
           (!sample || (w(sample) == 0x4e6a0u && w(sample + 4) == 16000u && w(sample + 8) == 0x5fc080ffu &&
                        !w(sample + 12)));
  }
  if (bank != 3 || program != 6 || v->variants || w(p) != 0x00060003u)
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ p[i]) * UINT64_C(1099511628211);
  return hash == UINT64_C(0x33ff34beb8c41bce) &&
         (!sample || (w(sample) == 0xccf0u && w(sample + 4) == 11025u && w(sample + 8) == 0x5fcb80ffu &&
                      !w(sample + 12)));
}
/* Original 26ECD0 plays CORE F7, then the attached enemy 14/15 variant. */
static int enemy_pressure_cue_profile(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 if(!v->source_owner||v->part_index!=-1||!v->model||!v->model->work||
    v->requested_bank!=bank)return 0;
 const gh_title_player_view *actor=&v->model->root;
 const int md2=v->registered_r103_md2_pressure||v->registered_r103_md2_air||v->registered_gate_md2_air,boss=v->registered_r103_boss_air;
 const int wave_md1=r103_md1_air_voice_owner(v);
 if (!actor->bytes || actor->size <= 0x1650 || actor->original_vtable214 != 0x4479c8 ||
     h(actor->bytes + 0x2fe) != ((v->registered_r103_em27_pressure || v->registered_r103_md2_pressure ||
                                  v->registered_r103_md2_air || boss || wave_md1)
                                     ? 0x204
                                     : 0x202))
   return 0;
 const uint32_t dependency=w(actor->bytes+0x564);
 const unsigned stamp=h(actor->bytes+0x640);
 const unsigned appearance=actor->bytes[0x1650];
 const int16_t room=v->model->work->room;
 const int em00=room==0x100&&dependency==0x200&&stamp==10&&appearance==5;
 const int em03=dependency==0x203&&
    (wave_md1||(room==0x101&&stamp==13&&!appearance)||(room==0x100&&stamp==11&&appearance==5));
 const int em27=v->registered_r103_em27_pressure||(room==0x101&&dependency==0x227&&stamp==9&&appearance==4);
 if(!em00&&!em03&&!em27&&!md2&&!boss)return 0;
 if(h(p)!=(unsigned)bank||h(p+2)!=(unsigned)program||w(p+12)!=0x00200000||
    w(p+20)!=0x005a0040||w(p+40)!=0xffff||w(p+44))return 0;
 if(!bank&&v->requested_program==0xf7&&program==0xf7)
  return w(p+4)==0x04060079&&w(p+8)==0x250&&w(p+16)==0x005a005a&&
         !w(p+24)&&!w(p+28)&&w(p+32)==0x00030005&&!w(p+36)&&
         (!sample||(w(sample)==0x49c0&&w(sample+4)==16000&&
                    w(sample+8)==0x5fc080ff&&!w(sample+12)));
 /* EM14.SES program 14 has three recordings, all at 11025 Hz. */
 if(boss){
  if(bank!=1||v->requested_program!=0x14||program<0x14||program>0x16)return 0;
  static const uint32_t offsets[]={0xbb40,0xcf70,0xeb50};
  const unsigned index=(unsigned)program-0x14;
  return w(p+4)==0x022d0010u+index&&w(p+8)==0x264&&w(p+16)==0x007d007d&&
     w(p+24)==0x0064ff9c&&w(p+28)==0x00050000&&w(p+32)==(index?0x00010045:0x00010245)&&
     w(p+36)==0x400&&(!sample||(w(sample)==offsets[index]&&w(sample+4)==11025&&
        w(sample+8)==0x5fcb80ff&&!w(sample+12)));
 }
 if(bank<1||bank==2||bank==3||v->requested_program!=0x14||(program!=0x14&&program!=0x15))return 0;
 const int variant=program==0x15;
 static const uint32_t em03_offsets[]={0x23e0,0x38d0};
 static const uint32_t em27_offsets[]={0x5680,0x6300};
 static const uint32_t em00_offsets[]={0,0xc80};
 static const uint32_t md2_offsets[]={0x7e70,0x9090};
 const uint32_t *offsets=md2?md2_offsets:em00?em00_offsets:em03?em03_offsets:em27_offsets;
 const uint32_t base_gain=em00||em03?0x007d007d:0x00780078;
 const uint32_t alternate_gain=em00?0x00780078:0x00730073;
 const uint32_t tone=em00?0x02280000u:0x022d0000u;
 return w(p+4)==(tone|((md2?0xeu:0xdu)+(unsigned)variant))&&w(p+8)==0x264&&
        w(p+16)==(variant?alternate_gain:base_gain)&&w(p+24)==0x0064ff9c&&
        w(p+28)==0x00050000&&w(p+32)==(variant?0x00010045:0x00010145)&&
        w(p+36)==0x400&&
        (!sample||(w(sample)==offsets[variant]&&w(sample+4)==11025&&
                   w(sample+8)==0x5fcb80ff&&!w(sample+12)));
}

static int r804_362_break_voice(const struct voice *v, int16_t bank, int16_t program, const uint8_t *d,
                                const uint8_t *sample)
{
  const gh_enemy_weapon *f = v->model ? gh_r804_broken362_factory(v->model) : NULL;
  return f && v->source_owner && v->direct_request && v->part_index == -1 && !v->requested_bank && !bank &&
         v->requested_program == 0x116 && program == 0x116 && v->request_key == &f->r804_break_sound &&
         w(d) == 0x01160000u && w(d + 4) == 0x020b0089u && w(d + 8) == 0x248 && w(d + 12) == 0x200000 &&
         w(d + 16) == 0x780078 && w(d + 20) == 0x5a0040 && w(d + 24) == 0xff00fe70u &&
         w(d + 28) == 0x60000 && w(d + 32) == 5 && w(d + 36) == 0x300 && w(d + 40) == 0xffff &&
         !w(d + 44) &&
         (!sample || (w(sample) == 0x7eca0 && w(sample + 4) == 16000 && w(sample + 8) == 0x5fc080ff &&
                      !w(sample + 12)));
}
static int weapon_swing_profile(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 if(r804_362_break_voice(v,bank,program,p,sample))return 1;
 if(!v->source_owner||v->requested_bank||bank||v->requested_program!=program||
    (program!=0x113&&program!=0x114&&program!=0x11d)||v->part_index!=-1)return 0;
 if(program==0x114){
  const gh_actor_motion *motion=v->model?v->model->motion_owner:NULL;
  if(v->direct_request||!motion||!gh_registered_em02_swing362(v->model,motion->sequence_held_weapon,NULL))return 0;
  const uint8_t phase=v->model->root.bytes[0x2f5];
  const int em79 = phase == 0x4a && gh_r804_side4a_pair(motion);
  if (phase != 0x16 && phase != 0x47 && !em79)
    return 0;
  if (em79 &&
      (v->request_key != &motion->pending_sound || motion->pending_sound.sequence_record_index ||
       w(motion->pending_sound.sequence_record) != 0x01130018u ||
       w(motion->pending_sound.sequence_record + 4) || w(motion->pending_sound.sequence_record + 8)))
    return 0;
  return w(p)==0x01140000&&w(p+4)==0x020b0087&&w(p+8)==0x246&&w(p+12)==0x00200000&&
         w(p+16)==0x005a005a&&w(p+20)==0x005a0040&&w(p+24)==0x00800080&&
         w(p+28)==0x00060000&&w(p+32)==5&&w(p+36)==0x300&&w(p+40)==0xffff&&!w(p+44)&&
         (!sample||(w(sample)==0xa49a0&&w(sample+4)==16000&&w(sample+8)==0x5fc080ff&&!w(sample+12)));
 }
 if(v->model){
  const gh_title_player_view *actor=&v->model->root;
  const int exchanged=program==0x11d&&gh_registered_em27_room363(v->model,NULL);
  if(!v->model->work||!actor->bytes||actor->size<=0x1650||
     (!exchanged&&(actor->original_vtable214!=0x4479c8||h(actor->bytes+0x2fe)!=0x202)))return 0;
  const uint32_t dependency=w(actor->bytes+0x564);
  const unsigned stamp=h(actor->bytes+0x640);
  const int r101=v->model->work->room==0x101&&dependency==0x203&&stamp==13&&
     !actor->bytes[0x1650]&&program==0x113;
  const int r102=v->model->work->room==0x102&&dependency==0x200&&stamp==3&&actor->bytes[0x1650]==1;
  const int r100=v->model->work->room==0x100&&dependency==0x202&&stamp==18&&actor->bytes[0x1650]==9;
  if(!r100&&!r101&&!r102&&!exchanged)return 0;
 }else if(!v->combat_profile)return 0;
 if(w(p)!=((uint32_t)program<<16)||w(p+12)!=0x00200000u||w(p+20)!=0x005a0040u||
    w(p+28)!=0x00060000u||w(p+40)!=0xffff||w(p+44))return 0;
 if(program==0x11d)
  return w(p+4)==0x0406008f&&w(p+8)==0x50&&w(p+16)==0x006e006e&&
         w(p+24)==0x0100ff00&&w(p+32)==0x00030005&&w(p+36)==1&&
         (!sample||(w(sample)==0xcbcc0&&w(sample+4)==20000&&
                   w(sample+8)==0x5fc080ff&&!w(sample+12)));
 return w(p+4)==0x020b0086&&w(p+8)==0x246&&w(p+16)==0x007f007f&&
        w(p+24)==0x0080ff80&&w(p+32)==5&&w(p+36)==0x300&&
        (!sample||(w(sample)==0x51310&&w(sample+4)==16000&&
                  w(sample+8)==0x5fc080ff&&!w(sample+12)));
}

/* Both original26-frame21A sidesteps author CORE29 at frame3.
 *The existing finite receipt, not a later movement phase, owns its tail. */
static int r200_em1a_sidestep29_source(const struct voice *v)
{
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!model || !m || v->part_index != -1 || v->requested_bank || v->requested_program != 0x29 ||
      !gh_enemy_entry_model_is_r200(model) || !gh_enemy_entry_model_has_registered_resource(model) ||
      model->enemy_entry->request.dependency_kind != 0x21a)
    return 0;
  if (v->combat_profile && v->finite_resource)
    return model->enemy_entry->resource.bytes == v->finite_resource &&
           model->enemy_entry->resource.file_extent == v->finite_resource_bytes;
  gh_sequence_sound_proof origin;
  if (!gh_r200_em1a_group_resource(&m->b) || v->request_key != &m->pending_sound ||
      !gh_actor_motion_sequence_sound_proof(&m->pending_sound, &origin) || origin.model != model ||
      origin.resource != m->b.resource || origin.resource_bytes != m->b.resource_bytes ||
      origin.record_index || origin.source_bank || origin.source_program != 0x29 || origin.source_flags ||
      origin.variations || origin.borrowed_grab_impact || origin.borrowed_r104_pair ||
      memcmp(m->pending_sound.sequence_record, (const uint8_t[12]){3, 0, 0x29}, 12) ||
      (w(model->root.bytes + 0x2f4) & 65535u) != 0x900 || model->root.bytes[0x2f6] != 1 ||
      m->motion.frames != 26 || !gh_actor_motion_matches_enemy_call(model->enemy_entry, m, 2, 1, 0))
    return 0;
  return gh_r200_em1a_group_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                       m->blend_frames, m->flags);
}

static int core_enemy_turn_profile(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 if(!v->source_owner||bank||v->requested_program!=program||h(p)||h(p+2)!=(unsigned)program)
  return 0;
 const uint8_t *r104=r104_em03_voice_actor(v);
 const int r104_rear=r104&&h(r104+0x2f4)==0x0a00&&r104[0x2f6]==1&&r104[0x2f7]<=1&&v->part_index==-1;
 const int r104_getup=r104&&v->model->root.size>=0x17b8&&h(r104+0x2f4)==0x0d01&&
    r104[0x2f6]==1&&!r104[0x2f7]&&
    (w(r104+0x17b4)==80||w(r104+0x17b4)==24||w(r104+0x17b4)==12)&&v->part_index==-1;
 if(program==0x29){
  if(!r104_rear&&!r104_getup&&!r200_em1a_sidestep29_source(v))return 0;
  /* Original rear SEQ 2C9900 frame7 plays CORE29 alongside CORE8E. */
  return w(p+4)==0x020b001eu&&w(p+8)==0x46u&&w(p+12)==0x00100000u&&
    w(p+16)==0x00500050u&&w(p+20)==0x005a0040u&&w(p+24)==0x00800080u&&
    w(p+28)==0x00010000u&&w(p+32)==5u&&w(p+36)==0x300u&&w(p+40)==0xffffu&&!w(p+44)&&
    (!sample||(w(sample)==0x95340u&&w(sample+4)==16000&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
 }
 if(program!=0x8d&&program!=0x8e)return 0;
 const unsigned alternate=program==0x8e;
 const int sequence_turn=v->sequence_core_turn&&v->part_index==-1&&
    (heavy_turn_sound_live(v)||(gh_enemy_entry_model_is_registered(v->model)&&
    v->model->enemy_entry->resource.bytes==v->sequence_resource));
 if(alternate&&v->model){
  if(!sequence_turn&&!r104_rear&&(!r104||(h(r104+0x2f4)!=0x1500&&h(r104+0x2f4)!=0x4500)||
      r104[0x2f6]!=1||r104[0x2f7]||v->part_index!=-1))return 0;
 }else if(v->model){
  const gh_title_player_view *root=&v->model->root;
  if(!root->bytes||root->size<0x568)return 0;
  const uint8_t *actor=root->bytes;
  const int ema2_home=v->part_index==-1&&v->model->work&&v->model->work->room==0x100&&
     root->original_vtable214==0x448ca0&&h(actor+0x2fe)==0x2a2&&w(actor+0x564)==0x2a2&&
     h(actor+0x2f4)==0x0400&&(actor[0x2f6]==1||actor[0x2f6]==3);
  const uint8_t *arena=r103_em0a_voice_actor(v);
  const int arena_landing=arena&&h(arena+0x2f4)==0x7500&&arena[0x2f6]==3;
  const unsigned arena_state=arena?h(arena+0x2f4):0;
  const uint8_t *boss=r103_boss_voice_actor(v);
  const int boss_rear=boss&&h(boss+0x2f4)==0x0a00&&boss[0x2f6]==1&&boss[0x2f7]==1;
  /* EM04 row 1B88 plays CORE 8D during the shared recovery exit. */
  const int boss_recover=boss&&h(boss+0x2f4)==0x6900&&boss[0x2f6]==3&&boss[0x2f7]<=1;
  const int boss_getup=boss&&h(boss+0x2f4)==0x0d01&&
    boss[0x2f6]==1&&!boss[0x2f7]&&v->part_index==-1;
  const int boss_turn=boss_rear||boss_recover||boss_getup||r103_boss_grab_attempt(boss)||r103_em15_throw_in_motion(boss)||
    r103_boss_paired_attack(boss);
  const int arena_turn=arena&&arena[0x2f6]==1&&v->part_index==-1&&
    ((arena_state==0x0800&&arena[0x2f7]==1)||(arena_state==0x1900&&!arena[0x2f7]));
  const int flank_turn=v->part_index==-1&&r103_pincer_flank_withdrawal(r103_boss_voice_actor(v));
  const int r104_turn=r104&&v->part_index==-1&&
      r104[0x2f6]==1&&
      (((h(r104+0x2f4)==0x0800||h(r104+0x2f4)==0x0b00)&&r104[0x2f7]<=1)||
       ((h(r104+0x2f4)==0x2100||h(r104+0x2f4)==0x4500)&&!r104[0x2f7])||r104_getup);
  /* Authored recovery and turn clips submit CORE8D on the registered root. */
  const uint32_t motion_state=w(actor+0x2f4);
  const uint32_t actor_dependency=w(actor+0x564);
  const int registered_turn_source=
     ((motion_state==0x00016c00u&&(actor_dependency==0x20c||actor_dependency==0x202))||
      (motion_state==0x01010800u&&actor_dependency==0x20c))&&
     gh_enemy_entry_model_is_registered(v->model);
  const int r200_step=v->part_index==-1&&v->model->work&&v->model->work->room==0x200&&
      root->original_vtable214==0x4479c8&&h(actor+0x2fe)==0x201&&root->size>=0x642&&
      (registered_turn_source||
       (((w(actor+0x564)==0x20c&&h(actor+0x640)==0x0c)||
         (w(actor+0x564)==0x201&&(h(actor+0x640)==0x0d||
          h(actor+0x640)==6||h(actor+0x640)==7)))&&w(actor+0x2f4)==0x00016b00u)||
       (w(actor+0x564)==0x201&&(h(actor+0x640)==6||h(actor+0x640)==7)&&
        (w(actor+0x2f4)==0x00014b00u||
         /* EM01.DAT rows 3D4, 3DC and 3EC submit CORE8D during 6C. */
         (h(actor+0x640)==7&&w(actor+0x2f4)==0x00016c00u)||
         (h(actor+0x2f4)==0x0800&&actor[0x2f6]==1&&actor[0x2f7]<=1)))||
       (w(actor+0x564)==0x200&&h(actor+0x640)==2&&
        (w(actor+0x2f4)==0x00016b00u||w(actor+0x2f4)==0x01010800u))||
       (w(actor+0x564)==0x21a&&!h(actor+0x640)&&
        (w(actor+0x2f4)==0x00010d01u||
         (h(actor+0x2f4)==0x0800&&actor[0x2f6]==1&&actor[0x2f7]<=1)))||
       (r200_plain_em02_voice_owner(v)&&
        (w(actor+0x2f4)==0x00016b00u||
         (h(actor+0x2f4)==0x0800&&actor[0x2f6]==1&&actor[0x2f7]<=1))));
  /* A registered sequence supplies its own resource identity for CORE 8D,
   * just as it does for 8E. Direct requests still need their actor profile. */
  if(!sequence_turn&&!r200_step&&!ema2_home&&(root->original_vtable214!=0x4479c8||
     (h(root->bytes+0x2fe)!=0x202&&!r103_em00_voice_actor(v)&&!r103_em03_voice_actor(v)&&
      !arena_landing&&!arena_turn&&!boss_turn&&!flank_turn&&!r104_turn)))return 0;
  const uint32_t dependency=w(root->bytes+0x564);
  const uint8_t *em0a=r102_em0a_voice_actor(v);
  const int gate_em0a=em0a&&em0a[0x2f6]==1&&
      (h(em0a+0x2f4)==0x4b00||(h(em0a+0x2f4)==0x0800&&em0a[0x2f7]==1));
  const int east_em27=r102_east_em27_voice(v,0x6b00,1)||r102_east_em27_voice(v,0x6c00,1)||
      r102_east_em27_voice(v,0x0800,1)||r102_east_em27_route_voice(v,0x0800,1);
  const int r101_gate=dependency==0x227&&v->model->work&&v->model->work->room==0x101&&
      root->size>0x1650&&v->part_index==-1&&(h(root->bytes+0x640)==10||h(root->bytes+0x640)==11)&&
      root->bytes[0x1650]==4&&h(root->bytes+0x2f4)==0x6b00&&root->bytes[0x2f6]==1;
  const int r101_key_carrier=r101_key_carrier_attack_voice(v,0x4b00);
  const unsigned stamp=root->size>0x1650?h(actor+0x640):0;
  const int side_turn=dependency==0x20f&&root->size>0x1650&&v->part_index==-1&&
      v->model->work&&v->model->work->room==0x101&&actor[0x1650]==6&&
      gh_enemy202_is_r101_em0f_stamp(stamp)&&
      ((h(actor+0x2f4)==0x6300&&(actor[0x2f6]==1||actor[0x2f6]==5||actor[0x2f6]==7)&&!actor[0x2f7])||
       (h(actor+0x2f4)==0x1500&&actor[0x2f6]==1&&!actor[0x2f7])||
       (h(actor+0x2f4)==0x0800&&actor[0x2f6]==1&&(!actor[0x2f7]||
        (actor[0x2f7]==1&&root->size>=0x16c8&&w(actor+0x16c4)==7))));
  const int side_launch=dependency==0x20f&&root->size>0x1650&&v->part_index==-1&&
      v->model->work&&v->model->work->room==0x101&&actor[0x1650]==6&&
      gh_enemy202_is_r101_em0f_stamp(stamp)&&
      h(actor+0x2f4)==0x3400&&actor[0x2f6]==1&&actor[0x2f7]<=1;
  const int r101_wave4_turn=dependency==0x227&&v->part_index==-1&&
      v->model->work&&v->model->work->room==0x101&&gh_enemy202_is_r101_wave4_stamp(stamp)&&
      actor[0x1650]==6&&(h(actor+0x2f4)==0x0800||h(actor+0x2f4)==0x4b00||h(actor+0x2f4)==0x4d00||
       h(actor+0x2f4)==0x6c00||h(actor+0x2f4)==0x0d01||h(actor+0x2f4)==0x1401)&&
      actor[0x2f6]==1&&(!actor[0x2f7]||(h(actor+0x2f4)==0x0800&&actor[0x2f7]==1));
  /* The shared registered 214298 caller uses the same CORE8D producer;
   * original2CBF78 has no room/stamp selector. Keep descriptor/PCM checks. */
  const int registered_em27_turn=v->part_index==-1&&dependency==0x227&&
      ((h(actor+0x2f4)==0x0800&&actor[0x2f7]<=1)||
       (h(actor+0x2f4)==0x6c00&&!actor[0x2f7]))&&actor[0x2f6]==1&&
      gh_enemy_entry_model_is_registered(v->model);
  const int r101_wave4_evade=dependency==0x227&&root->size>0x1650&&v->part_index==-1&&
      v->model->work&&v->model->work->room==0x101&&gh_enemy202_is_r101_wave4_stamp(stamp)&&actor[0x1650]==6&&
      h(actor+0x2f4)==0x0a00&&actor[0x2f6]==1&&actor[0x2f7]==1;
  if(!sequence_turn&&!r200_step&&!ema2_home&&dependency!=0x200&&dependency!=0x202&&dependency!=0x203&&!gate_em0a&&!east_em27&&!r101_gate&&
     !r101_wave4_turn&&!r101_wave4_evade&&!registered_em27_turn&&
     !r101_key_carrier&&!side_turn&&!side_launch&&
     !r102_em0f_voice_source(v)&&!r105_em27_voice_source(v)&&!r100_em0a_formation_source(v)&&!arena_landing&&!arena_turn&&!boss_turn&&!flank_turn&&!r104_turn)return 0;
 }else if(!v->combat_profile)return 0;
 if(h(p+4)!=92u+alternate||w(p+6)!=0x0246020bu||w(p+0xa)||h(p+0xe)!=0x20||
    w(p+0x10)!=(alternate?0x005a005au:0x00500050u)||w(p+0x14)!=0x005a0040||w(p+0x18)!=0x00800080||
    w(p+0x1c)!=0x00060000||w(p+0x20)!=0x00030005||w(p+0x24)!=0x300||
    w(p+0x28)!=0xffff||w(p+0x2c))return 0;
 return !sample||(w(sample)==(alternate?0x57420u:0x95340u)&&w(sample+4)==16000&&
     w(sample+8)==0x5fc080ff&&!w(sample+12));
}

/* 20B1B0 ->274238(arg1): registered R103 EM03 uses the same literal CORE7C.
 * Keep this resource capability after the action advances during PCM setup. */
static int registered_core_counter_owner(const struct voice *v)
{
 const gh_actor_model *model=v->model;
 if (model && model->work && model->work->room == 0x103 && model->root.bytes &&
     model->root.size >= 0x568 && gh_enemy_entry_model_has_registered_resource(model) &&
     h(model->root.bytes + 0x2fe) == 0x204 && w(model->root.bytes + 0x564) == 0x20a &&
     (v->registered_core_counter || model->counter_sound_request))
   return v->registered_core_counter ||
          gh_enemy_r103_md2_guard_sound_request(model, (const gh_motion_sound_request *)v->request_key) ||
          gh_enemy_r103_md2_melee_counter_sound_request(model,
                                                        (const gh_motion_sound_request *)v->request_key);
 if(gh_enemy_entry_model_is_default_counter(model))return 1;
 const gh_actor_motion *front = model ? model->motion_owner : NULL;
 if (front && front->b.model == model &&
     (gh_r200_square_resource(&front->b)||gh_r200_em1a_square_resource(&front->b)))
   return v->registered_core_counter ||
          gh_r200_counter_sound_request(model, (const gh_motion_sound_request *)v->request_key);
 if (front && front->b.model == model &&
     (gh_r700_em0d25_owner(&front->b) || gh_r700_em24_recovery_binding(&front->b)))
   return v->registered_core_counter ||
          gh_enemy_r700_md1_counter_sound_request(model, (const gh_motion_sound_request *)v->request_key);
 if (front && gh_r803_em2c_take19_binding(&front->b) && front->b.model == model &&
     !front->start_frame_bits && front->blend_frames == 2 && front->flags == 2 &&
     gh_actor_motion_matches_enemy_call(model->enemy_entry, front, 2, 1, 0) &&
     (gh_r702_pair(&front->b, front->motion.offset, front->sequence_offset, 0x1248) ||
      gh_r702_pair(&front->b, front->motion.offset, front->sequence_offset, 0x1250)))
   return 1;
 if(!r103_em03_voice_actor(v)||!gh_enemy_entry_model_has_registered_resource(model))return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 return gh_enemy204_is_r103_entry(&entry->request,model->work->room)&&
    entry->request.dependency_kind==0x203&&entry->initialize.model.occurrence==1;
}

/* Authored centered cues can use 2CE588's pending occlusion check. */
/* PL00's two original EM56 release C1s (6AC/810) share one
 * provenance domain. All records are read from the authored SEQ; the two
 * mapped player-voice PCM rows below are C8->0 and E2->26. */
static int em56_player_release_birth(const gh_actor_model *m, const gh_sequence_sound_proof *origin,
                                     const void *key)
{
  const gh_actor_motion *c = m ? m->motion_owner : NULL;
  if (!m || !origin || !c || key != &c->pending_sound || origin->model != m || m->native_identity != m ||
      !m->bound || !m->parts_ready || !m->root.bytes || m->root.original_vtable214 != 0x41d220 ||
      h(m->root.bytes + 0x2fe) != 0x100 || h(m->root.bytes + 0x2f4) != 0x1801 ||
      m->root.bytes[0x2f6] != 5 || m->root.bytes[0x2f7] > 1 || !c->bound || !c->complete ||
      !c->sequence_valid || c->b.model != m || c->b.work != m->work || c->b.borrowed_resource_owner ||
      c->b.borrowed_sequence_resource || c->start_frame_bits || c->blend_frames != 3 || c->flags ||
      origin->source_bank || origin->source_flags || origin->variations ||
      origin->resource != c->b.resource || origin->resource_bytes != c->b.resource_bytes ||
      origin->sequence_offset != c->sequence_offset)
    return 0;
  const size_t row = m->root.bytes[0x2f7] ? 0x6acu : 0x810u;
  const uint8_t *r = c->b.resource;
  const size_t n = c->b.resource_bytes, o = c->sequence_offset;
  if (row + 8 > n || c->motion.offset != w(r + row) || o != w(r + row + 4) || o > n || n - o < 16)
    return 0;
  const gh_actor_motion_invocation *call = &c->original_call;
  if (!call->complete || !call->release_previous || call->model != m || call->work != c->b.work ||
      call->resource != r || call->resource_bytes != n || call->motion_offset != c->motion.offset ||
      call->candidate_offset != o || call->start_frame_bits || call->blend_frames != 3 || call->flags)
    return 0;
  const size_t off = h(r + o + 12), index = origin->record_index;
  if (index >= h(r + o + 14) || off > n - o || index >= (n - o - off) / 12)
    return 0;
  const uint8_t *record = r + o + off + index * 12;
  const unsigned program = h(record + 2);
  return (program == 0x16 || program == 0x29 || program == 0x46 || program == 0xc8 || program == 0xe2) &&
         program == origin->source_program && !memcmp(record, c->pending_sound.sequence_record, 12) &&
         !h(record + 4) && !record[6] && !w(record + 8);
}
static int em56_player_release_pcm(const struct voice *v, int16_t bank, int16_t program, const uint8_t *p,
                                   const uint8_t *sample)
{
  const gh_actor_model *m = v->model;
  if (!v->sequence_em56_release || !v->source_owner || v->direct_request || v->part_index != -1 ||
      v->requested_bank || bank != 3 || !m || m->native_identity != m || !m->bound || !m->root.bytes ||
      m->root.original_vtable214 != 0x41d220 || h(m->root.bytes + 0x2fe) != 0x100)
    return 0;
  const int c8 = v->requested_program == 0xc8 && program == 0;
  const int e2 = v->requested_program == 0xe2 && program == 26;
  if (!c8 && !e2)
    return 0;
  return w(p) == (((uint32_t)(uint16_t)program << 16) | 3u) &&
         w(p + 4) == (c8 ? 0x000f0000u : 0x000f0017u) && w(p + 8) == 0x50u && w(p + 12) == 0x00210000u &&
         w(p + 16) == 0x007f007fu && w(p + 20) == 0x005a0040u && !w(p + 24) && w(p + 28) == 0x00ff0000u &&
         w(p + 32) == 5u && !w(p + 36) && w(p + 40) == 0xffffu && !w(p + 44) &&
         w(sample) == (c8 ? 0x4a30u : 0x12c80u) && w(sample + 4) == 11025u &&
         w(sample + 8) == 0x5fcb80ffu && !w(sample + 12);
}
static int centered_enemy_motion_profile(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 const gh_actor_model *model=v->model;
 if(!bank&&!program&&!v->requested_bank&&!v->requested_program&&v->part_index==-1){
  const uint8_t *actor=r104_em03_voice_actor(v);
  if(!actor&&v->source_owner&&!v->direct_request&&model&&
     gh_actor_motion_bound_r202_hold(model->motion_owner,3))actor=model->root.bytes;
  const int em56 = v->sequence_em56_pair_core0 && model && model->enemy_entry &&
                   v->sequence_resource == model->enemy_entry->resource.bytes &&
                   gh_enemy_entry_model_has_registered_resource(model) && v->finite_source_known &&
                   v->finite_source.owner &&
                   !gh_game_objects_validate_source(v->finite_source.owner, &v->finite_source,
                                                    model->enemy_entry->resource.bytes,
                                                    model->enemy_entry->resource.file_extent);
  if (em56)
    actor = model->root.bytes;
  /* EM03 row 1A6C, SEQ 2FD900 frame 5. */
  return actor&&(em56||(h(actor+0x2f4)==0x4c00&&actor[0x2f6]==3&&!actor[0x2f7]))&&
     !w(p)&&w(p+4)==0x01000000u&&w(p+8)==0x264u&&w(p+12)==0x00230000u&&
     w(p+16)==0x006e006eu&&w(p+20)==0x005a0040u&&!w(p+24)&&w(p+28)==0x00ff0000u&&
     w(p+32)==0x00060005u&&!w(p+36)&&w(p+40)==0xffffu&&!w(p+44)&&
     (!sample||(w(sample)==0x40b70u&&w(sample+4)==18000u&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
 }
 if(!bank&&program==0x6f&&v->requested_program==0x6f&&v->part_index==-1){
  const uint8_t *actor=r104_em03_voice_actor(v);
  /* EM03 row 1A40, SEQ 2F5AC0 frame 24. */
  return actor&&h(actor+0x2f4)==0x6c00&&actor[0x2f6]==1&&!actor[0x2f7]&&
     w(p)==0x006f0000u&&w(p+4)==0x04060049u&&w(p+8)==0x50u&&w(p+12)==0x00210000u&&
     w(p+16)==0x007f007fu&&w(p+20)==0x005a0040u&&w(p+24)==0x00800000u&&w(p+28)==0x00ff0000u&&
     w(p+32)==4u&&w(p+36)==1u&&w(p+40)==0xffffu&&!w(p+44)&&
     (!sample||(w(sample)==0x56490u&&w(sample+4)==22050u&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
 }
 if(!v->source_owner||bank||(program!=0x70&&program!=0x7c&&program!=0xae)||
    v->requested_bank||v->requested_program!=program||v->part_index!=-1||
    !model||!model->work||!model->root.bytes||model->root.size<0x300)return 0;
 const uint8_t *actor=model->root.bytes;
 /* The R104 escape sequence shares CORE 70 with the R100 turn. */
 const int grab_escape=program==0x70&&
    (model->work->room==0x104||gh_actor_motion_bound_r202_pair(model->motion_owner))&&
    model->root.original_vtable214==0x41d220&&h(actor+0x2fe)==0x100&&
    w(actor+0x2f4)==0x00050901u;
 const int linked_turn=program==0x70&&v->sequence_linked_turn&&
    gh_enemy_entry_model_is_registered(model)&&v->sequence_resource==model->enemy_entry->resource.bytes;
 /* Preserve the authenticated274238 request through deferred PCM setup.
  * The borrowed model and its registered resource remain the same owner. */
 const int canonical_counter=program==0x7c&&v->registered_core_counter&&
    registered_core_counter_owner(v)&&
    v->counter_resource==model->enemy_entry->resource.bytes&&
    v->counter_resource_bytes==model->enemy_entry->resource.file_extent;
 if(!grab_escape&&!linked_turn&&!canonical_counter&&(model->work->room!=0x100||model->root.size<0x16c8||
    model->root.original_vtable214!=0x4479c8))return 0;
 if(program==0x7c){
  const uint32_t dep=w(actor+0x564);
  const unsigned stamp=h(actor+0x640);
  return (canonical_counter||(h(actor+0x2fe)==0x202&&((dep==0x202&&stamp==4)||(dep==0x203&&stamp==5))&&
     actor[0x1650]==2&&w(actor+0x16c4)==6&&w(actor+0x2f4)==0x01006900u))&&
     w(p)==0x007c0000u&&w(p+4)==0x04060054u&&w(p+8)==0x50u&&w(p+12)==0x00210000u&&
     w(p+0x10)==0x007f007fu&&w(p+0x14)==0x005a0040u&&w(p+0x18)==0x0100ff00u&&
     w(p+0x1c)==0x00ff0000u&&w(p+0x20)==4&&!w(p+0x24)&&w(p+0x28)==0xffffu&&!w(p+0x2c)&&
     (!sample||(w(sample)==0x38280u&&w(sample+4)==20000&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
 }
 const int opening_pair=program==0x70&&h(actor+0x2fe)==0x202&&w(actor+0x564)==0x200&&
    h(actor+0x640)==20&&!actor[0x1650]&&!w(actor+0x16c4)&&w(actor+0x2f4)==0x00014200u;
 if(!grab_escape&&!linked_turn&&!opening_pair&&(h(actor+0x2fe)!=0x202||w(actor+0x564)!=0x200||h(actor+0x640)!=3||
    actor[0x1650]!=2||w(actor+0x16c4)!=6||h(actor+0x2f4)!=0x4200||actor[0x2f6]!=1))return 0;
 if(program==0xae){
  if(w(p)!=0x00ae0000u||w(p+4)!=0x021c0067u||w(p+8)!=0x23cu||w(p+12)!=0x00100000u||
     w(p+0x10)!=0x00500050u||w(p+0x14)!=0x005a0040u||w(p+0x18)!=0x0100ff00u||
     w(p+0x1c)!=0x00030000u||w(p+0x20)!=0x00030005u||w(p+0x24)!=0x401u||w(p+0x28)!=0xffffu||w(p+0x2c))
   return 0;
  return !sample||(w(sample)==0x9a790u&&w(sample+4)==14000&&
     w(sample+8)==0x5fc080ffu&&!w(sample+12));
 }
 if(w(p)!=0x00700000u||w(p+4)!=0x0406004au||w(p+8)!=0x50u||w(p+12)!=0x00210000u||
    w(p+0x10)!=0x007f007fu||w(p+0x14)!=0x005a0040u||w(p+0x18)!=0x00800000u||
    w(p+0x1c)!=0x00ff0000u||w(p+0x20)!=4||w(p+0x24)!=1||w(p+0x28)!=0xffffu||w(p+0x2c))
  return 0;
 return !sample||(w(sample)==0x78450u&&w(sample+4)==22050&&
    w(sample+8)==0x5fc080ffu&&!w(sample+12));
}

/* The selector15 CORE cues use the same spatial owner as the local bank. */
/* Original attached EM0A attacks use the same CORE positional cues as EM00. */
static int em0a_core_attack_source(const struct voice *v,int16_t program)
{
 if((program!=0x84&&program!=0x85&&program!=0x87)||v->part_index!=-1)return 0;
 if(r100_em0a_formation_source(v))return program==0x87;
 if(r103_em0a_voice_actor(v))return 1;
 const uint8_t *actor=r102_em0a_voice_actor(v);
 if(!actor)return 0;
 const unsigned state=h(actor+0x2f4);
 if(program==0x84)return state==0x1500&&actor[0x2f6]==1&&!actor[0x2f7];
 return (program==0x87&&state==0x4c00&&actor[0x2f6]==3)||
    ((state==0x1500||state==0x6c00)&&actor[0x2f6]==1&&!actor[0x2f7]);
}

/* Both CORE requests precede the new motion. The local voice follows the
 * 24FFAC C1 bind, so it must also witness that particular flight row. */
static int transform_recoil_voice_owner(const struct voice *v)
{
 const gh_actor_model *model=v->model;
 if(!v->direct_request||!v->source_owner||v->part_index!=-1||!model||!model->enemy_entry||
    model!=&model->enemy_entry->initialize.model.model||!model->root.bytes||
    model->root.size<0x17b8||!gh_enemy_entry_has_registered_transform_resource(model->enemy_entry))return 0;
 const uint8_t *p=model->root.bytes;
 return h(p+0x2f4)==0x0301&&p[0x2f6]<=1&&!p[0x2f7]&&
    (int16_t)h(p+0x54a)>0&&w(p+0x17b4)==80&&(w(p+0x16d0)&0x1000u);
}

static int heavy_recoil_voice_source(const struct voice *v)
{
 if(!v->requested_bank&&(v->requested_program==0x2b||v->requested_program==0x2e)&&
    transform_recoil_voice_owner(v))return 1;
 const uint8_t *boss=r103_boss_voice_actor(v);
 const uint8_t *em03=r104_em03_voice_actor(v);
 if(em03&&v->model->root.size>=0x17b8&&w(em03+0x17b4)==80)boss=em03;
 const uint8_t *north=r100_stamp10_heavy_recoil_voice_actor(v);
 if(north){
  /* 24F878/24F8A0 and 24FFE0 queue the recoil cues. Wall recovery repeats
   * them at 250EA4/250F28/250F4C while its original phase is still 2. */
  if(h(north+0x2f4)==0x0401&&north[0x2f6]==2&&!north[0x2f7])
   return (w(north+0x16d0)&0x1000u)!=0;
  if(!boss)boss=north;
 }
 const gh_actor_model *model=v->model;
 const gh_actor_motion *motion=model?model->motion_owner:NULL;
 if(v->source_owner&&motion&&motion->b.model==model&&
    (gh_actor_motion_registered_em0a_recoil(&motion->b)||
     gh_actor_motion_registered_em00_recoil(&motion->b)||
     gh_actor_motion_registered_arena_recoil(&motion->b)))boss=model->root.bytes;
 if(v->source_owner&&model&&model->work&&model->work->room==0x200&&model->root.bytes&&
    model->root.size>=0x17b8&&model->root.original_vtable214==0x4479c8){
  const uint8_t *p=model->root.bytes;
  const unsigned hp=h(p+0x54a);
  /* 24F638 phase0 queues this existing group for the same living owner. */
  const int live_recoil=hp&&hp<0x8000u&&
      ((!v->requested_bank&&(v->requested_program==0x2b||v->requested_program==0x2e))||
       (v->requested_bank==1&&v->requested_program==0x0c));
  if(h(p+0x2fe)==0x201&&!h(p+0x640)&&w(p+0x564)==0x21a&&
     !p[0x1650]&&(!hp||live_recoil)&&w(p+0x17b4)==80){
   /* Same-frame wall contact can advance the already queued EM1A recoil PCM. */
   if(v->requested_bank==1&&v->requested_program==0x0c&&
      h(p+0x2f4)==0x0401&&p[0x2f6]==2&&p[0x2f7]<=1)
    return v->part_index==-1&&(w(p+0x16d0)&0x1000u);
   boss=p;
  }
 }
 /* The original voice allocation is queued at phase 0. Deferred PCM setup
  * can see phase 1 after this same frame advances the recoil motion. */
 return boss&&h(boss+0x2f4)==0x0301&&boss[0x2f6]<=1&&!boss[0x2f7]&&
    (w(boss+0x16d0)&0x1000u)&&v->part_index==-1;
}

/* Exact CORE programs authored by native EM01's50C/518 and borrowed520.
 *Program D0 is disabled in the original SES and stays a normal silent miss. */
static int r200_short_core_live(const struct voice *v)
{
  const gh_enemy_entry *e = v ? v->r200_short_lender : NULL;
  const gh_actor_model *m = e ? &e->initialize.model.model : NULL;
  if (!v || !v->r200_short_core || !m || !m->motion_owner || e->handle != v->r200_short_handle ||
      m->native_identity != m || !gh_enemy_entry_model_is_r200(m) ||
      !gh_enemy_entry_model_has_registered_resource(m) || e->request.object_kind != 0x201 ||
      e->request.dependency_kind != 0x200 || e->request.flags || e->request.dependency_flags ||
      m->motion_owner != &((const gh_enemy_actor *)(const void *)e)->motion.motion ||
      m->motion_owner->b.resource != e->resource.bytes || v->sequence_resource != e->resource.bytes)
    return 0;
  const gh_object_source_witness *a = &v->default_grab_source, *b = &e->resource.source;
  return a->owner == b->owner && a->owner_identity == b->owner_identity && a->generation == b->generation &&
         a->kind == b->kind && a->bytes == b->bytes && a->size == b->size &&
         !gh_game_objects_validate_source(a->owner, a, e->resource.bytes, e->resource.file_extent);
}
static int r200_short_core_origin(struct voice *v, const gh_sequence_sound_proof *o)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *t = model ? model->motion_owner : NULL;
  if (!t || !o || v->part_index != -1 || v->direct_request || v->requested_bank || o->bank ||
      o->source_bank || o->source_flags || o->variations || v->requested_program != o->program ||
      v->request_key != &t->pending_sound || !t->bound || !t->complete || !t->sequence_valid)
    return 0;
  const unsigned base = o->source_program;
  if (base != 0x8d && base != 0x1d && base != 0xae && base != 0xaa && base != 0x123 && base != 7 &&
      base != 0x50 && base != 0x134)
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  if (e) {
    if (!gh_r200_em00_short_grab_resource(&t->b))
      return 0;
    if (!gh_r200_em00_short_catch_bound(t) &&
        !(w(model->root.bytes + 0x2f4) == 0x14d00u && t->motion.frames == 96 &&
          gh_r200_em00_short_grab_parameters(&t->b, t->motion.offset, t->sequence_offset,
                                             t->start_frame_bits, t->blend_frames, t->flags) &&
          gh_actor_motion_matches_enemy_call(e, t, 0, 1, 0)))
      return 0;
  } else {
    e = t->b.borrowed_resource_entry;
    const gh_actor_model *from = e ? &e->initialize.model.model : NULL;
    const gh_actor_motion *source = from ? from->motion_owner : NULL;
    const gh_actor_motion_invocation *c = &t->original_call;
    if (!source || !gh_r200_em00_short_grab_resource(&source->b) ||
        model->root.original_vtable214 != 0x41d220 || h(model->root.bytes + 0x2fe) != 0x100 ||
        w(model->root.bytes + 0x2f4) != 0x10a01u || !t->b.borrowed_resource_owner ||
        t->b.borrowed_resource_handle != e->handle || t->b.resource != e->resource.bytes ||
        t->b.resource_bytes != e->resource.file_extent || t->motion.frames != 96 ||
        t->motion.offset != w(e->resource.bytes + 0x520) ||
        t->sequence_offset != w(e->resource.bytes + 0x524) || !c->complete || !c->release_previous ||
        c->model != model || c->work != model->work || c->resource != e->resource.bytes ||
        c->resource_bytes != e->resource.file_extent || c->motion_offset != t->motion.offset ||
        c->candidate_offset != t->sequence_offset || c->start_frame_bits || c->blend_frames || c->flags)
      return 0;
  }
  if (o->model != model || o->resource != e->resource.bytes ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != t->sequence_offset)
    return 0;
  v->r200_short_core = 1;
  v->r200_short_lender = e;
  v->r200_short_handle = e->handle;
  v->default_grab_source = e->resource.source;
  v->sequence_resource = e->resource.bytes;
  return 1;
}
static int r200_short_core_profile(const struct voice *v, int16_t bank, int16_t program, const uint8_t *p,
                                   const uint8_t *sample)
{
  if (bank || !r200_short_core_live(v) || !p)
    return 0;
  static const struct {
    unsigned program;
    uint32_t descriptor[12], pcm[4];
  } rows[] = {
      {0x8d,
       {0x8d0000, 0x20b005c, 0x246, 0x200000, 0x500050, 0x5a0040, 0x800080, 0x60000, 0x30005, 0x300, 0xffff,
        0x0},
       {0x95340, 0x3e80, 0x5fc080ff, 0x0}},
      {0x1d,
       {0x1d0000, 0x20b0016, 0x46, 0x210000, 0x5a005a, 0x5a0040, 0x800080, 0xff0000, 0x4, 0x300, 0xffff,
        0x0},
       {0xa49a0, 0x3e80, 0x5fc080ff, 0x0}},
      {0xae,
       {0xae0000, 0x21c0067, 0x23c, 0x100000, 0x500050, 0x5a0040, 0x100ff00, 0x30000, 0x30005, 0x401,
        0xffff, 0x0},
       {0x9a790, 0x36b0, 0x5fc080ff, 0x0}},
      {0xaa,
       {0xaa0000, 0x21c0063, 0x23c, 0x100000, 0x370019, 0x5a0040, 0x100ff00, 0x10000, 0x30105, 0x401,
        0xffff, 0x0},
       {0x89480, 0x36b0, 0x5fc080ff, 0x0}},
      {0xab,
       {0xab0000, 0x21c0064, 0x23c, 0x100000, 0x370019, 0x5a0040, 0x100ff00, 0x10000, 0x30005, 0x401,
        0xffff, 0x0},
       {0x89af0, 0x36b0, 0x5fc080ff, 0x0}},
      {0xac,
       {0xac0000, 0x21c0065, 0x23c, 0x100000, 0x4b002d, 0x5a0040, 0x100ff00, 0x10000, 0x30105, 0x401,
        0xffff, 0x0},
       {0x89df0, 0x36b0, 0x5fc080ff, 0x0}},
      {0xad,
       {0xad0000, 0x21c0066, 0x23c, 0x100000, 0x4b002d, 0x5a0040, 0x100ff00, 0x10000, 0x30005, 0x401,
        0xffff, 0x0},
       {0x89df0, 0x36b0, 0x5fc080ff, 0x0}},
      {0xb0,
       {0xb00000, 0x21c0069, 0x23c, 0x100000, 0x500028, 0x5a0040, 0x100ff00, 0x10000, 0x30105, 0x401,
        0xffff, 0x0},
       {0x9cf00, 0x36b0, 0x5fc080ff, 0x0}},
      {0xb1,
       {0xb10000, 0x21c006a, 0x23c, 0x100000, 0x500028, 0x5a0040, 0x100ff00, 0x10000, 0x30005, 0x401,
        0xffff, 0x0},
       {0x9cf00, 0x36b0, 0x5fc080ff, 0x0}},
      {0xb6,
       {0xb60000, 0x21c006d, 0x23c, 0x100000, 0x500032, 0x5a0040, 0x100ff00, 0x10000, 0x30105, 0x401,
        0xffff, 0x0},
       {0x9d3f0, 0x36b0, 0x5fc080ff, 0x0}},
      {0xb7,
       {0xb70000, 0x21c006e, 0x23c, 0x100000, 0x500032, 0x5a0040, 0x100ff00, 0x10000, 0x30005, 0x401,
        0xffff, 0x0},
       {0x9d9a0, 0x36b0, 0x5fc080ff, 0x0}},
      {0xb9,
       {0xb90000, 0x21c0070, 0x241, 0x100000, 0x500032, 0x5a0040, 0x1effe2, 0x10000, 0x30105, 0x400, 0xffff,
        0x0},
       {0x9b9b0, 0x36b0, 0x5fc080ff, 0x0}},
      {0xba,
       {0xba0000, 0x21c0071, 0x241, 0x100000, 0x500032, 0x5a0040, 0x1effe2, 0x10000, 0x30005, 0x400, 0xffff,
        0x0},
       {0x9b9b0, 0x36b0, 0x5fc080ff, 0x0}},
      {0xb8,
       {0xb80000, 0x21c006f, 0x23c, 0x100000, 0x3c003c, 0x5a0040, 0x100ff00, 0x30000, 0x30005, 0x401,
        0xffff, 0x0},
       {0x9e000, 0x36b0, 0x5fc080ff, 0x0}},
      {0x123,
       {0x1230000, 0x1000095, 0x64, 0x230000, 0x780078, 0x5a0040, 0x80ff80, 0xff0000, 0x60005, 0x0, 0xffff,
        0x0},
       {0x35460, 0x4650, 0x5fc080ff, 0x0}},
      {0x7,
       {0x70000, 0x1310000, 0x270, 0x220000, 0x7f007f, 0x5a0040, 0x0, 0x0, 0x60004, 0x0, 0x14, 0x0},
       {0x40b70, 0x4650, 0x5fc080ff, 0x0}},
      {0x50,
       {0x500000, 0x4200038, 0x50, 0x200000, 0x640064, 0x5a0040, 0x80ff80, 0x0, 0x5, 0x300, 0xffff, 0x0},
       {0xe6d0, 0x3e80, 0x5fc080ff, 0x0}},
      {0x134,
       {0x1340000, 0x10000a3, 0x164, 0x230000, 0x780078, 0x10e0040, 0x1000100, 0xff0000, 0x60005, 0x0,
        0xffff, 0x0},
       {0x35460, 0x4650, 0x5fc080ff, 0x0}}};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); i++)
    if (rows[i].program == (unsigned)program && !memcmp(p, rows[i].descriptor, 48) &&
        (!sample || !memcmp(sample, rows[i].pcm, 16)))
      return 1;
  return 0;
}

static int core_enemy_attack_profile(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 if(r200_short_core_profile(v,bank,program,p,sample))return 1;
 if(!v->source_owner||bank||v->requested_program!=program||
    h(p)||h(p+2)!=(unsigned)program)
  return 0;
 if(program==0x2b)
  return ((heavy_recoil_voice_source(v)&&!v->requested_bank)||(!v->model&&v->combat_profile))&&
     w(p+4)==0x020e0020u&&w(p+8)==0x266u&&w(p+12)==0x00210000u&&
     w(p+16)==0x00780078u&&w(p+20)==0x005a0040u&&w(p+24)==0x01000100u&&
     w(p+28)==0x00ff0000u&&w(p+32)==0x00060004u&&!w(p+36)&&w(p+40)==0xffff&&!w(p+44)&&
     (!sample||(w(sample)==0xbddd0u&&w(sample+4)==22050&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
 if(program==0x7c){
  const uint8_t *actor=r102_voice_actor(v);
  const int em03=actor&&w(actor+0x564)==0x203&&h(actor+0x640)==8&&!actor[0x1650];
  const int east_em00=actor&&w(actor+0x564)==0x200&&h(actor+0x640)==3&&actor[0x1650]==1;
  const int at0b_em02=actor&&v->model->root.size>=0x16c8&&w(actor+0x564)==0x202&&
      h(actor+0x640)==0x17&&!actor[0x1650]&&w(actor+0x16c4)==2;
  const int source=(em03||east_em00||r102_em0a_voice_actor(v)||at0b_em02)&&
      h(actor+0x2f4)==0x6900&&actor[0x2f7]==1;
  const uint8_t *boss=r103_boss_voice_actor(v);
  const int em15=boss&&w(boss+0x564)==0x215&&h(boss+0x2f4)==0x6900&&
    !boss[0x2f6]&&boss[0x2f7]==1&&v->part_index==-1;
  const uint8_t *em03_boss=r104_em03_voice_actor(v);
  const int r104_counter=em03_boss&&h(em03_boss+0x2f4)==0x6900&&
    em03_boss[0x2f6]<=1&&em03_boss[0x2f7]==1&&v->part_index==-1;
  return (source||em15||r104_counter||(!v->model&&v->combat_profile))&&
     w(p+4)==0x04060054u&&w(p+8)==0x50u&&w(p+12)==0x00210000u&&
     w(p+16)==0x007f007fu&&w(p+20)==0x005a0040u&&w(p+24)==0x0100ff00u&&
     w(p+28)==0x00ff0000u&&w(p+32)==4u&&!w(p+36)&&w(p+40)==0xffff&&!w(p+44)&&
     (!sample||(w(sample)==0x38280u&&w(sample+4)==20000&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
 }
 const int program82=program==0x82;
 const int program84=program==0x84;
 const int aged=program==0xa0;
 /* These fixed CORE attack descriptors share the existing native PCM and
  * listener service. Retain the authenticated SEQ producer at request birth:
  * the actor may already have selected another action when the voice starts. */
 const int sequence_attack=v->sequence_core_attack&&v->part_index==-1&&
    gh_enemy_entry_model_is_registered(v->model)&&
    v->model->enemy_entry->resource.bytes==v->sequence_resource;
 const int sequence_a0=aged&&v->sequence_core_a0&&v->part_index==-1&&
    gh_enemy_entry_model_is_registered(v->model)&&
    v->model->enemy_entry->resource.bytes==v->sequence_resource;
 if(!program82&&program!=0x83&&!program84&&program!=0x85&&program!=0x87&&!aged)return 0;
 if(v->model){
  const gh_title_player_view *root=&v->model->root;
  if(!root->bytes||root->size<0x568||root->original_vtable214!=0x4479c8)return 0;
  const uint32_t dependency=w(root->bytes+0x564);
  const uint8_t *boss=r103_boss_voice_actor(v);
  const int boss_attack=boss&&v->part_index==-1&&
      ((boss[0x2f6]==1&&
        ((dependency==0x214&&h(boss+0x2f4)==0x1600&&(program==0x83||program84))||
         (h(boss+0x2f4)==0x1500&&(program==0x83||program==0x85||program==0x87))||
         (r103_boss_paired_attack(boss)&&program==0x83)))||
       (program==0x85&&r103_em14_hold_voice(v,boss,3))||
       ((program==0x85||program==0x87)&&r103_em14_hold_voice(v,boss,5))||
       (program84&&h(boss+0x2f4)==0x3b00&&(boss[0x2f6]==9||boss[0x2f6]==11)&&!boss[0x2f7]));
  const uint8_t *r104=r104_em03_voice_actor(v);
  const int r104_grab=program84&&r104&&v->part_index==-1&&
      h(r104+0x2f4)==0x4b00&&r104[0x2f6]==1&&!r104[0x2f7];
  const int r104_melee=program==0x85&&r104&&v->part_index==-1&&
      h(r104+0x2f4)==0x1500&&r104[0x2f6]==1&&!r104[0x2f7];
  const uint8_t *r200_actor=root->bytes;
  const int r200_melee=((program84||program==0x85)&&!v->requested_bank&&r200_em0c_cue_owner(v))||
     (v->part_index==-1&&v->model->work&&v->model->work->room==0x200&&
     root->size>0x1650&&h(r200_actor+0x2fe)==0x201&&
     ((r200_plain_em02_voice_owner(v)&&!program82)||
      (dependency==0x21a&&!h(r200_actor+0x640)&&(program82||program==0x83||program==0x87))||
      (dependency==0x200&&h(r200_actor+0x640)==2&&program==0x87)||
      (dependency==0x201&&(h(r200_actor+0x640)==6||h(r200_actor+0x640)==7)&&
       (program==0x83||program==0x87)))&&
     !r200_actor[0x1650]&&w(r200_actor+0x2f4)==0x00011500u);
  /* Actual Devil 234D30 opens fixed EM20 row1D90/SEQ127300;
   * its sole sound record is frame15 CORE82, with no SEQ variation. */
  const int west_devil_grab=program82&&!v->requested_bank&&v->part_index==-1&&
      v->model->work&&v->model->work->room==0x100&&root->size>=0x16c8&&
      root->original_vtable214==0x4479c8&&h(r200_actor+0x2fe)==0x220&&dependency==0x220&&
      h(r200_actor+0x640)==0xff&&!r200_actor[0x1650]&&r200_actor[0x1651]==0xff&&
      w(r200_actor+0x1644)==0x400000u&&!w(r200_actor+0x16c4)&&
      w(r200_actor+0x2f4)==0x00014b00u&&w(p+8)==0x246u&&w(p+12)==0x00200000u;
  if(program82&&!r200_melee&&!west_devil_grab)return 0;
  if(!sequence_attack&&h(root->bytes+0x2fe)!=0x202&&!boss_attack&&!r104_grab&&!r104_melee&&!r200_melee&&!west_devil_grab){
   const uint8_t *em00=r103_em00_voice_actor(v);
   const int arena_em00=em00&&(program==0x83||program==0x87||
       (program==0x85&&h(em00+0x2f4)==0x1500&&em00[0x2f6]==1));
   const int arena_em03=r103_em03_voice_actor(v)&&(program==0x83||program==0x85||program==0x87||
       (aged&&h(root->bytes+0x2f4)==0x1500&&root->bytes[0x2f6]==1));
   if(!arena_em00&&!arena_em03&&!boss_attack&&!em0a_core_attack_source(v,program))return 0;
  }
  const int r101_gate=program==0x85&&dependency==0x227&&v->model->work&&
      v->model->work->room==0x101&&v->part_index==-1&&root->size>0x1650&&
      (h(root->bytes+0x640)==10||h(root->bytes+0x640)==11)&&root->bytes[0x1650]==4&&
      h(root->bytes+0x2f4)==0x1600&&root->bytes[0x2f6]==1&&!root->bytes[0x2f7];
  const int r101_wave4=dependency==0x227&&root->size>0x1650&&
      v->model->work&&v->model->work->room==0x101&&v->part_index==-1&&
      gh_enemy202_is_r101_wave4_stamp(h(root->bytes+0x640))&&root->bytes[0x1650]==6&&
      root->bytes[0x2f6]==1&&!root->bytes[0x2f7]&&
      (((program84||program==0x85)&&h(root->bytes+0x2f4)==0x1600)||
       ((program==0x83||program==0x87)&&h(root->bytes+0x2f4)==0x1500));
 const int em27=r101_gate||r101_wave4||(program==0x87&&r101_key_carrier_attack_voice(v,0x1500))||((program==0x83||program84||program==0x85||program==0x87)&&r105_em27_voice_source(v))||
      ((program84||program==0x85)&&r102_east_em27_voice(v,0x1600,1))||
      (program==0x87&&(r102_east_em27_voice(v,0x1500,1)||r102_east_em27_voice(v,0x1600,1)));
  const int area11=((aged||program==0x83||program==0x85||program==0x87)&&r102_em02_route_voice(v,0x1500))||
      (program==0x85&&r102_em02_route_voice(v,0x4e00))||
      ((program==0x85||program==0x87)&&r100_wave_em02_action_voice(v,0x4e00))||
      ((program84||program==0x85)&&r100_at3_em02_combo_voice(v));
  const uint8_t *actor=root->bytes;
  const int west_em02=program==0x83&&dependency==0x202&&root->size>=0x16c8&&
      v->model->work&&v->model->work->room==0x100&&h(actor+0x640)==4&&
      actor[0x1650]==2&&w(actor+0x16c4)==6&&h(actor+0x2f4)==0x1500;
  /* EM02's selector-15 sequence rows carry CORE 83, 85, 87 and A0. */
  const uint32_t home_mode=root->size>=0x16c8?w(actor+0x16c4):UINT32_MAX;
  const unsigned stamp=root->size>=0x16c8?h(actor+0x640):UINT16_MAX;
  const int wave_stamp=(stamp==29&&home_mode==2)||(stamp==32&&!home_mode);
  const int wave_em02=wave_stamp&&(program==0x83||program==0x85||program==0x87||aged)&&
      dependency==0x202&&
      v->model->work&&v->model->work->room==0x100&&
      !actor[0x1650]&&h(actor+0x2f4)==0x1500&&actor[0x2f6]==1;
  const unsigned state=h(actor+0x2f4);
  const int r101_side_em02=root->size>0x1650&&h(actor+0x640)==0x27&&actor[0x1650]==6;
  const int r101_em02=v->part_index==-1&&v->model->work&&
      v->model->work->room==0x101&&root->size>0x1650&&dependency==0x202&&!actor[0x2f7]&&
      ((state==0x1500&&actor[0x2f6]==1&&
        (((program==0x83||program==0x87)&&h(actor+0x640)==5&&actor[0x1650]==4)||
         (r101_side_em02&&(aged||program==0x85||program==0x87))))||
       (r101_side_em02&&state==0x4e00&&(actor[0x2f6]==2||actor[0x2f6]==3)&&program==0x85));
  const int r101_em0f=r101_em0f64_sequence_voice(v)||(dependency==0x20f&&root->size>0x1650&&
      v->model->work&&v->model->work->room==0x101&&v->part_index==-1&&actor[0x1650]==6&&
      gh_enemy202_is_r101_em0f_stamp(stamp)&&
      ((program==0x83&&state==0x1500)||(program84&&state==0x3400))&&
      actor[0x2f6]==1&&!actor[0x2f7]);
  if(!sequence_attack&&!sequence_a0&&!r101_em02&&!r101_em0f&&!boss_attack&&!r104_grab&&!r104_melee&&!r200_melee&&!west_devil_grab&&!area11&&!em27&&!west_em02&&!wave_em02&&
     !em0a_core_attack_source(v,program)&&
     (dependency!=0x200||aged)&&(dependency!=0x203||program84))return 0;
 }else if(!v->combat_profile)return 0;
 const unsigned slot=aged?98u:(unsigned)(program-0x2d);
 const unsigned gain=aged?120u:program82?65u:program==0x83?60u:program==0x85?70u:90u;
 const uint32_t pitch=program82||program==0x85||aged?0x0080ff80u:0x00800080u;
 if(h(p+4)!=slot||w(p+6)!=(aged?0x025a020bu:0x0246020bu)||
    h(p+0xe)!=0x20||w(p+0x10)!=gain*0x10001u||w(p+0x14)!=0x005a0040u||
    w(p+0x18)!=pitch||w(p+0x1c)!=(aged?0x60000u:0)||
    w(p+0x20)!=(aged?0x30005u:4u)||w(p+0x24)!=(aged?0x300u:0x301u)||
    w(p+0x28)!=0xffffu||w(p+0x2c))return 0;
 const uint32_t offset=aged?0x6f7d0u:program82?0xa3bc0u:program==0x83?657040u:program==0x84?674208u:
     program==0x85?0xa2f60u:0xa1ed0u;
 return !sample||(w(sample)==offset&&w(sample+4)==16000&&
    w(sample+8)==0x5fc080ffu&&!w(sample+12));
}

/* CreateItem 2923E8 requests the real CORE FA cue on the new ticket. */
static int r102_ticket_spawn_profile(const struct voice *v,const uint8_t *p)
{
 const gh_actor_model *model=v->model;
 if(!v->source_owner||v->requested_bank||v->requested_program!=0xfa||v->part_index!=-1||
    !model||!model->work||model->work->room!=0x102||!model->root.bytes||model->root.size<0x690||
    model->root.original_vtable214!=0x429b88||h(model->root.bytes+0x2fe)!=0x3da||
    w(model->root.bytes+0x560)!=0x905)return 0;
 return w(p)==0x00fa0000u&&w(p+4)==0x0104007au&&w(p+8)==0x00000278u&&
    w(p+12)==0x00230000u&&w(p+16)==0x00780078u&&w(p+20)==0x005a0040u&&
    !w(p+24)&&w(p+28)==0x00ff0000u&&w(p+32)==0x00030004u&&!w(p+36)&&
    w(p+40)==0xffff&&!w(p+44);
}

/* A queued default253DE8 cue retains the same registered MD/resource owner.
 * Actor AI/HP can change while PCM is deferred; neither selects this sample. */
static int default_knockdown_resource(const gh_actor_model *model,const uint8_t *data,size_t bytes)
{
 if(!gh_enemy_entry_model_is_default_counter(model))return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 const unsigned dep=entry->request.dependency_kind;
 if((dep!=0x200&&dep!=0x203)||entry->request.dependency_flags||
    data!=entry->resource.bytes||bytes!=entry->resource.file_extent||
    !entry->resource.file_extent_known||bytes>entry->resource.size)return 0;
 gh_bundle_entry md;
 return !gh_enemy_bundle_find(data,bytes,"MD",dep==0x203?1:0,&md)&&
    md.bytes==model->script.bytes&&md.size==model->script.size;
}

/* Common finite literal-SEQ service capability. The original producer and
 * bank loader choose the cue; this only certifies an already implemented
 * native descriptor/sample domain, independent of room/stamp/AI/row. */
static int r600_outer_voice(const struct voice *,const gh_sequence_sound_proof *,const uint8_t *);
static int finite_resource_source(const gh_actor_model *model,const uint8_t *data,size_t bytes,
 gh_object_source_witness *out)
{
 if(!gh_enemy_entry_model_is_registered(model))return 0;
 const gh_enemy_entry *entry=model->enemy_entry;const gh_object_view *r=&entry->resource;
 if(!data||data!=r->bytes||bytes!=r->file_extent||!r->file_extent_known||bytes>r->size||
    r->kind!=entry->request.object_kind||r->source.kind!=r->kind||
    gh_game_objects_validate_source(r->source.owner,&r->source,data,bytes))return 0;
 *out=r->source;return 1;
}
static int same_finite_source(const gh_object_source_witness *a,const gh_object_source_witness *b)
{
 return a->owner==b->owner&&a->owner_identity==b->owner_identity&&a->generation==b->generation&&
    a->bytes==b->bytes&&a->size==b->size&&a->kind==b->kind;
}

/* The direct local4/6 request may still be pending when2705D8 replaces
 * the original attack. Capture native MD3/registered bank at submission;
 * pitch/PCM reuse that epoch, never manufacture a new current-C1 proof. */
static int r101_em0f_local_birth(const struct voice *v)
{
  const gh_actor_model *m = v->model;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_actor_motion *motion = m ? m->motion_owner : NULL;
  int32_t bank = -1;
  if (!v->direct_request || !v->source_owner || v->part_index != -1 ||
      (v->requested_program != 4 && v->requested_program != 6) || !e || !m->work ||
      m->work->room != 0x101 || !gh_enemy_entry_model_has_registered_resource(m) ||
      m != &e->initialize.model.model || e->request.object_kind != 0x202 ||
      e->request.dependency_kind != 0x20f || e->request.appearance != 6 || e->request.flags ||
      e->request.dependency_flags || e->initialize.model.occurrence != 3 ||
      !gh_enemy202_is_r101_em0f_stamp(e->request.entry_number) ||
      gh_enemy_se_resolve_002cb418(e->b.banks, 0x20f, &bank) || bank != v->requested_bank || !motion ||
      motion->b.model != m || motion->b.work != m->work || motion->b.resource != e->resource.bytes ||
      motion->b.resource_bytes != e->resource.file_extent || !motion->bound || !motion->complete ||
      !motion->sequence_valid || !gh_actor_motion_matches_enemy_call(e, motion, 2, 1, 0))
    return 0;
  const uint8_t *p = m->root.bytes;
  const unsigned action = h(p + 0x2f4), phase = p[0x2f6];
  if (h(p + 0x640) != e->request.entry_number || p[0x1650] != 6 || w(p + 0x564) != 0x20f)
    return 0;
  if (v->requested_program == 4)
    return phase == 1 &&
           ((!p[0x2f7] && (action == 0x7500 || action == 0x6300 || action == 0x4b00 || action == 0x3600)) ||
            (action == 0x3400 && p[0x2f7] <= 1));
  return !p[0x2f7] && ((action == 0x0600 && phase <= 1) || (action == 0x1500 && phase == 1) ||
                       (action == 0x6300 && phase == 7));
}
static int r200_em29_368_wait_voice_birth(const struct voice *v)
{
  const gh_actor_model *m = v->model;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  gh_sequence_sound_proof o = {0};
  if (!t || v->direct_request || !v->source_owner || v->part_index != -1 || v->requested_bank != 1 ||
      v->requested_program != 0x10 || !gh_r200_em29_368_wait_bound(t) ||
      t->motion.offset != w(t->b.resource + 0x3e4) || t->sequence_offset != w(t->b.resource + 0x3e8) ||
      v->request_key != &t->pending_sound ||
      !gh_actor_motion_sequence_sound_proof((const gh_motion_sound_request *)v->request_key, &o) ||
      o.model != m || o.resource != t->b.resource || o.resource_bytes != t->b.resource_bytes ||
      o.sequence_offset != t->sequence_offset || o.record_index || o.source_bank != 1 ||
      o.source_program != 0x10 || o.source_flags || o.variations || o.bank != 1 || o.program != 0x10)
    return 0;
  static const uint8_t literal[12] = {7, 0, 0x10, 0, 0, 0, 0, 0, 1, 0, 0, 0};
  const size_t at = o.sequence_offset, n = o.resource_bytes;
  return at <= n && n - at >= 0x2c && h(o.resource + at + 12) == 0x20 && h(o.resource + at + 14) == 1 &&
         !memcmp(o.resource + at + 0x20, literal, 12) &&
         !memcmp(t->pending_sound.sequence_record, literal, 12);
}
/* EM01 owns the native200 recovery C1; EM00.SES supplies bank8.
 * Each local record retains its real source epoch after C1 is replaced. */
static int r200_em00_wait_birth(const struct voice *v)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  if (!t || !v->source_owner || v->direct_request || v->part_index != -1 || v->requested_bank != 8 ||
      (v->requested_program != 0xa && v->requested_program != 0xb && v->requested_program != 0x10) ||
      !gh_r200_creep05_resource(&t->b) || w(m->root.bytes + 0x564) != 0x200 || !t->bound || !t->complete ||
      !t->sequence_valid || !gh_actor_motion_matches_enemy_call(m->enemy_entry, t, 2, 1, 0) ||
      t->blend_frames != 10 || t->flags != 2u * m->root.bytes[0x17c3])
    return 0;
  const gh_enemy_actor *a = (const gh_enemy_actor *)(const void *)m->enemy_entry;
  const uint8_t *p = m->root.bytes;
  int32_t resolved = -1;
  if (!m->enemy_entry->b.banks || gh_enemy_se_resolve_002cb418(m->enemy_entry->b.banks, 0x200, &resolved) ||
      resolved != 8)
    return 0;
  if (a->stage != 13 || t != &a->motion.motion || a->timers.held || a->timers.loose ||
      a->timers.room_weapon_handle || (h(p + 0x2f4) != 0x6b00 && h(p + 0x2f4) != 0x6c00) || p[0x2f6] != 1 ||
      p[0x2f7])
    return 0;
  /*43B0E0 has six rows;23B9EC's6B draw skips only3E4. */
  static const unsigned rows[][6] = {{0x3c4, 26, 1, 0, 2, 0xa},  {0x3cc, 41, 1, 0, 9, 0xb},
                                     {0x3d4, 51, 2, 1, 17, 0xa}, {0x3dc, 36, 3, 0, 6, 0xb},
                                     {0x3e4, 91, 1, 0, 7, 0x10}, {0x3ec, 73, 3, 0, 4, 0xa}};
  const unsigned *selected = NULL;
  for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); ++i) {
    const unsigned row = rows[i][0];
    if (h(p + 0x2f4) == 0x6b00 && row == 0x3e4)
      continue;
    if (t->motion.frames == rows[i][1] && t->motion.offset == w(t->b.resource + row) &&
        t->sequence_offset == w(t->b.resource + row + 4))
      selected = rows[i];
  }
  if (!selected)
    return 0;
  gh_sequence_sound_proof o = {0};
  const gh_motion_sound_request *r = v->request_key;
  if (r != &t->pending_sound || !gh_actor_motion_sequence_sound_proof(r, &o) || o.model != m ||
      o.resource != t->b.resource || o.resource_bytes != t->b.resource_bytes ||
      o.sequence_offset != t->sequence_offset || o.source_bank != 1 ||
      o.source_program != v->requested_program || o.source_flags || o.variations || o.bank != 1 ||
      o.program != v->requested_program)
    return 0;
  const unsigned count = selected[2], index = selected[3], frame = selected[4], program = selected[5];
  uint8_t literal[12] = {(uint8_t)frame, 0, (uint8_t)program, 0, 0, 0, 0, 0, 1, 0, 0, 0};
  const size_t at = o.sequence_offset, n = o.resource_bytes;
  return o.record_index == index && v->requested_program == (int)program && at <= n && n - at >= 0x20 &&
         h(o.resource + at + 12) == 0x20 && h(o.resource + at + 14) == count &&
         n - at >= 0x20 + 12u * count && !memcmp(o.resource + at + 0x20 + 12u * index, literal, 12) &&
         !memcmp(r->sequence_record, literal, 12);
}
static int r200_em1a_group_wait_birth(const struct voice *v)
{
  if(r200_em00_wait_birth(v))return 1;
  if(r200_em29_368_wait_voice_birth(v))return 1;
  const gh_actor_model *m = v->model;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !t || !v->source_owner || v->part_index != -1 || v->requested_bank != 1 ||
      !gh_r200_em1a_group_wait_row(t))
    return 0;
  const gh_motion_sound_request *q = (const gh_motion_sound_request *)v->request_key;
  if (!q || q->model != m || !q->actor || q->actor->bytes != e->object.view.bytes || q->part ||
      q->other_actor || q->argument7 || q->argument8 || q->sequence_surface)
    return 0;
  if (v->direct_request) {
    const gh_enemy202_move *move = e->reaction_move;
    return move && move->runtime.entry == e && move->runtime.motion == t && q == &move->reaction_sound &&
           (move->pending_ai_pc == 0x23b968 || move->pending_ai_pc == 0x23c620) &&
           move->substate67_stage == 109 && !q->sequence_owner && !q->sequence_record_index &&
           q->bank == 1 && (v->requested_program == 0xa || v->requested_program == 0xb) &&
           q->program == v->requested_program;
  }
  gh_sequence_sound_proof o = {0};
  if (v->requested_program != 0x10 || q != &t->pending_sound || gh_r200_em1a_group_wait_row(t) != 0x13f0 ||
      !gh_actor_motion_sequence_sound_proof(q, &o) || o.model != m || o.resource != e->resource.bytes ||
      o.resource_bytes != e->resource.file_extent || o.sequence_offset != t->sequence_offset ||
      o.record_index || o.source_bank != 1 || o.source_program != 0x10 || o.source_flags || o.variations ||
      o.bank != 1 || o.program != 0x10)
    return 0;
  static const uint8_t literal[12] = {9, 0, 0x10, 0, 0, 0, 0, 0, 1, 0, 0, 0};
  const size_t at = o.sequence_offset, n = o.resource_bytes;
  if (at > n || n - at < 0x20)
    return 0;
  const uint8_t *seq = o.resource + at;
  const unsigned off = h(seq + 12);
  return h(seq + 14) == 1 && off >= 0x20 && off <= n - at && n - at - off >= 12 &&
         !memcmp(seq + off, literal, 12) && !memcmp(q->sequence_record, literal, 12);
}
static int r200_em1a_group_wait_live(const struct voice *v)
{
  const gh_actor_model *m = v->model;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  gh_object_source_witness now;
  return v->registered_r200_em1a_wait && e && v->finite_source_known && e->request.object_kind == 0x201 &&
         ((e->request.dependency_kind==0x200&&!e->request.dependency_flags&&!e->request.flags&&!e->request.appearance) ||
          (e->request.dependency_kind == 0x21a && !e->request.dependency_flags) ||
          (e->request.entry_number==17 && e->request.dependency_kind==0x202 &&
           e->request.dependency_flags==1 && e->request.flags==0x10 && !e->request.appearance)) &&
         gh_enemy201_is_r200_entry(&e->request, 0x200) &&
         finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) &&
         same_finite_source(&v->finite_source, &now);
}
/* Native EM1A local cues are literal SEQ requests: normal/Heat share
 * the same records, including both occurrences in1164 and the near/far grabs. */
static int r200_em1a_hold58_f6_birth(const struct voice*v)
{
  const gh_actor_model *m = v->model;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!t || !e || !v->source_owner || v->part_index != -1 || v->requested_bank ||
      v->requested_program != 0xf6 || v->direct_request || !t->bound || !t->complete ||
      !t->sequence_valid ||
      !gh_r200_em1a_hold58_parameters(&t->b, t->motion.offset, t->sequence_offset, t->start_frame_bits,
                                      t->blend_frames, t->flags) ||
      !gh_actor_motion_matches_enemy_call(e, t, 0, 1, 0))
    return 0;
  const gh_motion_sound_request *q = (const gh_motion_sound_request *)v->request_key;
  if (q != &t->pending_sound || q->model != m || !q->actor || q->actor->bytes != e->object.view.bytes ||
      q->part || q->other_actor || q->argument7 || q->argument8 || q->sequence_surface)
    return 0;
  gh_sequence_sound_proof o = {0};
  if (!gh_actor_motion_sequence_sound_proof(q, &o) || o.model != m || o.resource != e->resource.bytes ||
      o.resource_bytes != e->resource.file_extent || o.sequence_offset != t->sequence_offset ||
      o.source_bank || o.source_program != 0xf6 || o.source_flags || o.variations || o.record_index < 1 ||
      o.record_index > 9)
    return 0;
  static const uint8_t frames[] = {14, 17, 20, 22, 25, 28, 31, 33, 41};
  const uint8_t literal[12] = {frames[o.record_index - 1],
                               0,
                               0xf6,
                               0,
                               0,
                               0,
                               0,
                               0,
                               0,
                               (uint8_t)(o.record_index == 1 ? 0x80 : 0),
                               0,
                               0};
  return !memcmp(q->sequence_record, literal, 12);
}
static int r200_em1a_hold58_f6_profile(const struct voice *v, const uint8_t *p)
{
  if (!v->source_owner || v->part_index != -1 || v->requested_bank || v->requested_program != 0xf6 ||
      v->info.bank || v->info.program != 0xf6 || v->variants ||
      (!r200_em1a_hold58_f6_birth(v) && !r200_em1a_combat_live(v)))
    return 0;
  static const uint32_t descriptor[12] = {0x00f60000u, 0x04060078u, 0x50u,   0x00210000u,
                                          0x007f0078u, 0x005a0040u, 0,       0x00ff0000u,
                                          0x45u,       0x300u,      0xffffu, 0};
  return !memcmp(p, descriptor, 48);
}
static int r200_em1a_combat_birth(const struct voice *v)
{
  if (r200_em1a_hold58_f6_birth(v))
    return 1;
  const gh_actor_model *m = v->model;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!t || !e || !v->source_owner || v->part_index != -1 || v->requested_bank != 1 ||
      (v->requested_program != 4 && v->requested_program != 6) || v->direct_request)
    return 0;
  unsigned row = gh_r200_em1a_combat_row(t, 0);
  if (!row)
    row = gh_r200_em1a_combat_row(t, 1);
  if (!row &&
      gh_r200_em1a_hold58_parameters(&t->b, t->motion.offset, t->sequence_offset, t->start_frame_bits,
                                     t->blend_frames, t->flags) &&
      t->bound && t->complete && t->sequence_valid && gh_actor_motion_matches_enemy_call(e, t, 0, 1, 0))
    row = 0x146c;
  const gh_motion_sound_request *q = (const gh_motion_sound_request *)v->request_key;
  if (!row || q != &t->pending_sound || q->model != m || !q->actor ||
      q->actor->bytes != e->object.view.bytes || q->part || q->other_actor || q->argument7 ||
      q->argument8 || q->sequence_surface)
    return 0;
  gh_sequence_sound_proof o = {0};
  if (!gh_actor_motion_sequence_sound_proof(q, &o) || o.model != m || o.resource != e->resource.bytes ||
      o.resource_bytes != e->resource.file_extent || o.sequence_offset != t->sequence_offset ||
      o.source_bank != 1 || o.source_program != v->requested_program || o.source_flags || o.variations)
    return 0;
  static const uint16_t records[][4] = {
      {0x1134, 0, 10, 4}, {0x114c, 0, 12, 4}, {0x1158, 0, 6, 4},  {0x1164, 0, 14, 4}, {0x1164, 1, 30, 4},
      {0x1460, 0, 1, 6},  {0x1460, 2, 25, 4}, {0x1494, 0, 21, 6}, {0x1494, 1, 2, 4},  {0x146c, 0, 7, 4}};
  for (unsigned i = 0; i < sizeof(records) / sizeof(records[0]); ++i) {
    const uint16_t *r = records[i];
    if (r[0] != row || r[1] != o.record_index || r[3] != o.source_program)
      continue;
    const uint8_t literal[12] = {
        (uint8_t)r[2], (uint8_t)(r[2] >> 8), (uint8_t)r[3], 0, 0, 0, 0, 0, 1, 0, 0, 0};
    return !memcmp(q->sequence_record, literal, 12);
  }
  return 0;
}
static int r200_em1a_combat_live(const struct voice *v)
{
  const gh_actor_model *m = v->model;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  gh_object_source_witness now;
  return v->registered_r200_em1a_combat && e && v->finite_source_known && e->request.object_kind == 0x201 &&
         e->request.dependency_kind == 0x21a && !e->request.dependency_flags &&
         gh_enemy201_is_r200_entry(&e->request, 0x200) &&
         finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) &&
         same_finite_source(&v->finite_source, &now);
}
static int r200_em1a_combat_pcm(const struct voice *v, int bank, int program, const uint8_t *p,
                                const uint8_t *sample)
{
  if (bank != 1 || v->requested_bank != 1 || v->part_index != -1 || !v->source_owner ||
      !((v->requested_program == 4 && (program == 4 || program == 5)) ||
        (v->requested_program == 6 && program == 6)) ||
      (!r200_em1a_combat_live(v) && !r200_em1a_combat_birth(v)))
    return 0;
  const unsigned k = (unsigned)program - 4;
  static const uint32_t offsets[] = {0x2240, 0x2a10, 0x35c0};
  return w(p) == ((uint32_t)program << 16 | 1u) && w(p + 4) == 0x022a0003u + k && w(p + 8) == 0x250u &&
         w(p + 12) == 0x00200000u && w(p + 16) == 0x007f007fu && w(p + 20) == 0x005a0040u &&
         w(p + 24) == 0x00c8ff38u && w(p + 28) == 0x00060000u &&
         w(p + 32) == (k ? 0x00010085u : 0x00010185u) && w(p + 36) == 0x400u && w(p + 40) == 0xffffu &&
         !w(p + 44) &&
         (!sample || (w(sample) == offsets[k] && w(sample + 4) == 11025u && w(sample + 8) == 0x5fcb80ffu &&
                      !w(sample + 12)));
}
static int r101_em0f_local_live(const struct voice *v)
{
  const gh_actor_model *m = v->model;
  gh_object_source_witness current;
  int32_t bank = -1;
  return (v->registered_r101_em0f_local || v->registered_r101_em0f_death) && m && m->enemy_entry && v->finite_source_known &&
         finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &current) &&
         same_finite_source(&v->finite_source, &current) &&
         m->enemy_entry->request.dependency_kind == 0x20f && m->enemy_entry->request.appearance == 6 &&
         gh_enemy202_is_r101_em0f_stamp(m->enemy_entry->request.entry_number) &&
         !gh_enemy_se_resolve_002cb418(m->enemy_entry->b.banks, 0x20f, &bank) && bank == v->requested_bank;
}

/* Deferred25E908/25EBA8 cues retain the resource captured during the exact
 * synchronous producer callback. A later C1 cannot renew this source epoch. */
static int r202_reaction_voice_live(const struct voice*v)
{
 if(!v->registered_r202_reaction||!v->model||!v->model->enemy_entry||!v->direct_request||
    v->part_index!=-1||!v->source_owner)return 0;
 const gh_enemy_entry*e=v->model->enemy_entry;gh_object_source_witness now;
 if (v->requested_program == 0x1e && v->model->motion_owner &&
     gh_r700_em24_recovery_binding(&v->model->motion_owner->b))
   return finite_resource_source(v->model, v->r202_reaction_resource.bytes,
                                 v->r202_reaction_resource.file_extent, &now) &&
          same_finite_source(&now, &v->r202_reaction_resource.source);
 return e->b.work &&
        (gh_enemy203_is_r202_entry(&e->request, e->b.work->room) ||
         (e->b.work->room == 0x206 && v->requested_program == 0x1e &&
          gh_r202_escort_model(v->model, &e->object.view))) &&
        v->model == &e->initialize.model.model &&
        e->initialize.model.occurrence == (e->b.work->room == 0x206  ? 1u
                                           : e->request.entry_number ? 2u
                                                                     : 1u) &&
        finite_resource_source(v->model, v->r202_reaction_resource.bytes,
                               v->r202_reaction_resource.file_extent, &now) &&
        same_finite_source(&now, &v->r202_reaction_resource.source);
}

/* A queued direct death cue keeps the captured registry/resource epoch.
 * Preparation never rereads the producer cursor, HP, C1 or later AI state. */
static int late_death_voice_live(const struct voice*v)
{
 if(!v->registered_late_death||!v->model||!v->model->enemy_entry||!v->direct_request||
  v->part_index!=-1||!v->source_owner)return 0;
 const gh_enemy_entry*e=v->model->enemy_entry;gh_object_source_witness now;
 const gh_late_boss*b=e->b.work?gh_late_boss_placement(&e->request,e->b.work->room):NULL;
 return b&&(b->dependency==0x250||b->dependency==0x260||b->dependency==0x264||
  (b->dependency==0x256&&e->b.work->room==0x806))&&
  v->model==&e->initialize.model.model&&e->initialize.model.occurrence==(b->dependency==0x250)&&
  finite_resource_source(v->model,v->late_death_resource.bytes,v->late_death_resource.file_extent,&now)&&
  same_finite_source(&now,&v->late_death_resource.source);
}
static int late_death_voice_profile(const struct voice*v,int16_t bank,int16_t program,
 const uint8_t*p,const uint8_t*sample)
{
 if(!late_death_voice_live(v)||v->requested_bank!=bank||bank<=0||h(p)!=(unsigned)bank||h(p+2)!=(unsigned)program)return 0;
 const unsigned dep=v->model->enemy_entry->request.dependency_kind;
 uint64_t hash=UINT64_C(14695981039346656037),expected=0;
 uint32_t offset=0,rate=0;
 if(v->requested_program==8){
  if(program!=8&&program!=9)return 0;
  if(dep==0x250){expected=program==8?UINT64_C(0x28b9564d3d4e5a4b):UINT64_C(0x18385f4c1471713d);offset=program==8?0x19e70:0x1b750;rate=11025;}
  if(dep==0x256){expected=program==8?UINT64_C(0xf551cc30f7f8319f):UINT64_C(0x0c6e7384e38dbe21);offset=program==8?0x9080:0xb340;rate=11025;}
  if(dep==0x260){expected=program==8?UINT64_C(0x8120717b2b7fb88d):UINT64_C(0xa783f649e84d3b53);offset=0x5a760;rate=16000;}
  if(dep==0x264&&program==8){expected=UINT64_C(0xb1d55ed433c349ed);offset=0x1cd00;rate=22050;}
 }else if(v->requested_program==0x23&&dep==0x250&&(program==0x23||program==0x24)){
  expected=program==0x23?UINT64_C(0x1077c7aa9bee3292):UINT64_C(0x84ee08963f44cf98);offset=program==0x23?0x46270:0x47730;rate=16000;
 }
 if(!expected)return 0;
 for(unsigned i=4;i<48;i++)hash=(hash^p[i])*UINT64_C(1099511628211);
 return hash==expected&&(!sample||(w(sample)==offset&&w(sample+4)==rate&&w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
}

/* Original2C7FD0 selects cOm50 part1 for its own room-bank SEQ. Its voice retains
 * this registry/resource epoch after the animation/countdown advances. */
static const gh_om_object*om350_voice_live(const struct voice*v)
{
 if(!v||!v->model||!v->source_owner||v->part_index!=1||v->direct_request||!v->finite_source_known||
    v->finite_source.kind!=0x350||!v->object_factory||!v->object_handle||v->requested_bank!=2||v->info.bank!=2)return NULL;
 void*same=NULL;if(gh_room_object_lookup(v->object_factory->bindings.pools,v->object_handle,GH_ROOM_OBJECT_OM,v->object_factory,&same)||!same)return NULL;
 const gh_om_object*o=same;const gh_om_factory*f=NULL;
 if(!o->initialization||&o->initialization->model!=v->model||gh_om350_registered_owner(v->model,&f)!=o||f!=v->object_factory||
    !same_finite_source(&v->finite_source,&o->resource.source))return NULL;
 return o;
}
static int om350_sequence_origin(const struct voice*v,const gh_sequence_sound_proof*p)
{
 if(!v||!p||v->direct_request||v->part_index!=1||v->requested_bank!=2||v->info.bank!=2||
    v->requested_program!=v->info.program||v->variants||p->source_bank!=2||p->bank!=2||p->source_flags||p->variations||
    p->source_program!=v->requested_program||p->program!=v->requested_program||p->model!=v->model)return 0;
 const gh_actor_motion*m=v->model?v->model->motion_owner:NULL;const gh_om_object*o=gh_om350_sequence_owner(m);
 return o&&v->request_key==&m->pending_sound&&p->resource==o->resource.bytes&&p->resource_bytes==o->resource.file_extent&&p->sequence_offset==m->sequence_offset;
}

/* R305 REL998 calls 2CBA48 on the registered OM371 before SetMotionRun.
 * C8 randomly selects slot 5 or 6. This is a direct room-bank cue, so its
 * lifetime follows the object and SES sample, even after it changes motion. */
static const gh_om_object *r305_bark_source(const struct voice *v,const gh_om_factory **factory)
{
 if(!v->direct_request||!v->source_owner||v->part_index!=-1||v->requested_bank!=2||
    v->info.bank!=2||v->requested_program!=0xc8||v->variants!=1||
    (v->info.program!=0xc8&&v->info.program!=0xc9)||
    !v->model||!v->model->work||v->model->work->room!=0x305)return NULL;
 const uint8_t *p=v->descriptor;
 const unsigned second=v->info.program==0xc9;
 if(w(p+4)!=0x021a0005u+second||w(p+8)!=0x250||w(p+12)!=0x100000||
    w(p+16)!=0x780078||w(p+20)!=0x5a0040||w(p+24)||w(p+28)!=0x30000||
    w(p+32)!=(second?0x60000u:0x60100u)||w(p+36)!=0x400)return NULL;
 return gh_om371_registered_owner(v->model,factory);
}
static int r305_bark_live(const struct voice *v,const uint8_t *data,size_t bytes)
{
  const gh_om_factory *factory=NULL;
  const gh_om_object *o=r305_bark_source(v,&factory);
  return o&&factory==v->object_factory&&o->handle==v->object_handle&&
    data==o->resource.bytes&&bytes==o->resource.file_extent&&v->finite_source_known&&
    same_finite_source(&v->finite_source,&o->resource.source);
}
/* EM6A owns its bank (2CB3A8 keeps26A). 23C244's 3D54 authors
 * local7/frame35/part16; 274960 issues SoundNo+A/B/E without a part.
 * Authenticate the live producer only at birth. Deferred PCM keeps the
 * ordinary captured source generation after the caller advances. */
#include "se_voice_r801_a8.inc"
static unsigned r801_aaab_sound_birth(const gh_actor_model*model,int32_t part,int16_t program,
 const void*key,const gh_sequence_sound_proof*o)
{
 if(!o||!model||o->model!=model||part!=16||!model->enemy_entry)return 0;
 const gh_actor_motion*m=model->motion_owner;const unsigned row=gh_r801_aaab_row(m);
 if(!row||w(model->root.bytes+0x2f4)!=(row==0x3da4?0x1aa00u:0x1ab00u)||key!=&m->pending_sound||
   o->source_program!=program||o->program!=program||o->source_flags||o->variations||
   o->resource!=m->b.resource||o->resource_bytes!=m->b.resource_bytes||o->sequence_offset!=m->sequence_offset)return 0;
 const unsigned i=o->record_index,frame=h(m->pending_sound.sequence_record);
 if(o->source_bank==1&&o->bank==1){
  if(row==0x3da4){if(program==20&&!i&&frame==2)return 13;if(program==40&&i==1&&frame==7)return 4;}
  else{
   if(program==7&&i==2&&frame==1)return 1;
   static const unsigned times[]={30,36,45,52,58,66,72,80,85};
   if(program==40&&i>=3&&i<=11&&frame==times[i-3])return 4;
  }
 }
 if(!o->source_bank&&!o->bank){
  if(row==0x3da4&&program==245&&i==2&&frame==44)return 14;
  if(row==0x3db0&&program==180&&i==1&&frame==19)return 15;
 }
 if(row==0x3db0&&o->source_bank==2&&o->bank==2&&program==0x11c&&!i&&frame==19)return 16;
 return 0;
}
static unsigned r801_a3_sound_birth(const gh_actor_model*model,int32_t part,int16_t program,
 const void*key,const gh_sequence_sound_proof*o)
{
 const gh_actor_motion*m=model?model->motion_owner:NULL;
 if(!gh_r801_a3_row(m)||!o||w(model->root.bytes+0x2f4)!=0x1a300u||part!=16||key!=&m->pending_sound||
   o->model!=model||o->source_bank!=1||o->bank!=1||o->source_program!=program||o->program!=program||o->source_flags||o->variations||
   o->resource!=m->b.resource||o->resource_bytes!=m->b.resource_bytes||o->sequence_offset!=m->sequence_offset)return 0;
 const unsigned i=o->record_index,frame=h(m->pending_sound.sequence_record);
 if(program==4&&!i&&frame==1)return 5;
 if(program==7&&i==1&&frame==46)return 1;
 if(program==40&&i==2&&frame==50)return 4;
 return 0;
}
static unsigned r801_a6_sound_birth(const gh_actor_model*model,int32_t part,int16_t program,
 const void*key,const gh_sequence_sound_proof*o)
{
 if(!o)return program==30&&part==-1&&gh_enemy_r801_a6_sound_request(model,(const gh_motion_sound_request*)key)?11u:0u;
 const gh_actor_motion*m=model?model->motion_owner:NULL;
 if(gh_r801_a6_row(m)!=0x3d8c||w(model->root.bytes+0x2f4)!=0x1a600u||part!=16||key!=&m->pending_sound||
    o->model!=model||o->source_bank!=1||o->bank!=1||o->source_program!=program||o->program!=program||o->source_flags||o->variations||
    o->resource!=m->b.resource||o->resource_bytes!=m->b.resource_bytes||o->sequence_offset!=m->sequence_offset)return 0;
 const unsigned i=o->record_index,frame=h(m->pending_sound.sequence_record);
 if(program==14&&!i&&frame==2)return 9;
 if(program==34&&((i==1&&frame==4)||(i==2&&frame==50)))return 10;
 if(program==5&&i==3&&frame==108)return 3;
 return 0;
}
static unsigned r801_ac_sound_birth(const gh_actor_model*model,int32_t part,int16_t program,
 const void*key,const gh_sequence_sound_proof*o)
{
 const unsigned aaab=r801_aaab_sound_birth(model,part,program,key,o);if(aaab)return aaab;
 const unsigned a3=r801_a3_sound_birth(model,part,program,key,o);if(a3)return a3;
 const unsigned a6=r801_a6_sound_birth(model,part,program,key,o);if(a6)return a6;
 const gh_actor_motion*m=model?model->motion_owner:NULL;const unsigned row=gh_r801_ac_row(m);
 if(!row||!o||part!=16||key!=&m->pending_sound||o->model!=model||o->source_flags||o->variations||
    o->source_program!=program||o->program!=program||o->resource!=m->b.resource||o->resource_bytes!=m->b.resource_bytes||
    o->sequence_offset!=m->sequence_offset)return 0;
 const unsigned state=w(model->root.bytes+0x2f4),i=o->record_index,frame=h(m->pending_sound.sequence_record);
 if(o->source_bank==1&&o->bank==1){
  if(row==0x3e14&&state==0x1ac00u){
   if(program==5&&i==0&&frame==3)return 3;
   if(program==7&&i==1&&frame==33)return 1;
   if(program==43&&i==2&&frame==45)return 6;
  }
  if(row==0x3e24&&state==0x5ac00u&&program==7&&!i&&frame==2)return 1;
  if(row==0x3e2c&&state==0x7ac00u){
   if(program==11&&!i&&frame==3)return 7;
   static const unsigned times[]={15,33,55,79};
   if(program==40&&i>=9&&i<=12&&frame==times[i-9])return 4;
  }
 }
 if(!o->source_bank&&!o->bank&&row==0x3e2c&&state==0x7ac00u&&i>=1&&i<=8){
  static const unsigned times[]={20,40,64,84};
  if(program==((i&1u)?0x11c:0x123)&&frame==times[(i-1)/2])return 8;
 }
 return 0;
}
static unsigned r801_wait_birth(const gh_actor_model *model,int32_t part,int16_t program,
 const void *key,const gh_sequence_sound_proof *origin)
{
 const gh_actor_motion *m=model?model->motion_owner:NULL;
 if(r801_a8_sound_birth(model,part,program,key,origin))return 17;
 const unsigned ac=r801_ac_sound_birth(model,part,program,key,origin);if(ac&&ac!=8)return ac;
 if(m&&origin&&part==16&&program==40&&gh_r801_a29_row(m)==0x3d3c&&
    w(model->root.bytes+0x2f4)==0x1a900u&&key==&m->pending_sound&&origin->model==model&&
    origin->source_bank==1&&origin->bank==1&&origin->source_program==40&&origin->program==40&&
    !origin->source_flags&&!origin->variations&&origin->record_index==3&&
    origin->resource==m->b.resource&&origin->resource_bytes==m->b.resource_bytes&&
    origin->sequence_offset==m->sequence_offset&&h(m->pending_sound.sequence_record)==25)return 4;
 if(m&&origin&&part==16&&program==5&&gh_r801_a29_row(m)==0x3d3c&&
    w(model->root.bytes+0x2f4)==0x1a900u&&key==&m->pending_sound&&origin->model==model&&
    origin->source_bank==1&&origin->bank==1&&origin->source_program==5&&origin->program==5&&
    !origin->source_flags&&!origin->variations&&origin->record_index==2&&
    origin->resource==m->b.resource&&origin->resource_bytes==m->b.resource_bytes&&
    origin->sequence_offset==m->sequence_offset&&h(m->pending_sound.sequence_record)==21)return 3;
 if(m&&origin&&part==16&&key==&m->pending_sound&&origin->model==model&&
    origin->source_bank==1&&origin->bank==1&&origin->source_program==program&&origin->program==program&&
    !origin->source_flags&&!origin->variations&&origin->resource==m->b.resource&&
    origin->resource_bytes==m->b.resource_bytes&&origin->sequence_offset==m->sequence_offset&&
    w(model->root.bytes+0x2f4)==0x3a900u){
  const unsigned row=gh_r801_a29_row(m);
  if((row==0x3d44&&program==7&&origin->record_index==0&&h(m->pending_sound.sequence_record)==2))return 1;
  if((row==0x3d44||row==0x3d4c)&&program==40&&origin->record_index==1&&
     h(m->pending_sound.sequence_record)==(row==0x3d44?31:10))return 4;
  if(row==0x3d4c&&program==4&&origin->record_index==0&&h(m->pending_sound.sequence_record)==2)return 5;
 }
 if(!m||!gh_actor_motion_bound_r801_wait(m))return 0;
 if(!origin)return part==-1&&gh_enemy_r801_wait_sound_request(model,key)&&
    ((const gh_motion_sound_request *)key)->program==program?2u:0u;
 const gh_enemy_entry *e=model->enemy_entry;
 if(part!=16||program!=7||key!=&m->pending_sound||origin->model!=model||
    origin->source_bank!=1||origin->bank!=1||origin->source_program!=7||origin->program!=7||
    origin->source_flags||origin->variations||origin->record_index||
    origin->resource!=e->resource.bytes||origin->resource_bytes!=e->resource.file_extent||
    origin->sequence_offset!=m->sequence_offset||m->motion.offset!=w(origin->resource+0x3d54)||
    m->sequence_offset!=w(origin->resource+0x3d58)||(w(model->root.bytes+0x2f4)!=0x16b00u&&w(model->root.bytes+0x2f4)!=0x16c00u)||
    memcmp(m->pending_sound.sequence_record,(const uint8_t[]){35,0,7,0,0,0,0,0,1,0,0,0},12))return 0;
 return 1;
}
/* EM60's 23BFB0/23CE38 use authored sequence requests and 274750
 * one-shot cues. Bind either to its live owner before submitting PCM. */
/* EM56's23CDF0 recovery family:2BE4 SEQ frame16 local10 and the
 * original274xxx direct recovery cues11/14/15/16/17. The SES uses
 * age1, gain125 and11025Hz, unlike EM60's age60/gain127/16000Hz. */
static int em56_wait_voice(const struct voice *v, const gh_sequence_sound_proof *origin,
                           const uint8_t *sample)
{
  const uint8_t *d = v->descriptor;
  const unsigned program = (unsigned)(uint16_t)v->info.program;
  if (v->requested_bank < 1 || v->requested_bank != v->info.bank || v->part_index != -1 || v->variants ||
      v->requested_program != v->info.program || program < 10 || program > 17 || program == 12 ||
      program == 13 || w(d) != ((program << 16) | (uint16_t)v->info.bank) ||
      w(d + 4) != 0x022b0000u + (program > 11 ? program - 1 : program) || w(d + 8) != 0x250u ||
      w(d + 12) != 0x200000u || w(d + 16) != 0x7d007du || w(d + 20) != 0x5a0040u ||
      w(d + 24) != 0x64ff38u || w(d + 28) != 0x80000u || w(d + 32) != 0x10085u || w(d + 36) != 0x400u ||
      w(d + 40) != 0xffffu || w(d + 44))
    return 0;
  static const uint32_t offsets[] = {0x15350, 0x18310, 0, 0, 0x1ae80, 0x1c3b0, 0x1d8a0, 0x1f830};
  if (sample && (w(sample) != offsets[program - 10] || w(sample + 4) != 11025 ||
                 w(sample + 8) != 0x5fcb80ffu || w(sample + 12)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!m || !gh_r406_ranged_binding(&m->b))
    return 0;
  if (v->direct_request)
    return !origin && program != 10 &&
           gh_enemy_late_boss_recovery_sound_request(model,
                                                     (const gh_motion_sound_request *)v->request_key);
  if (!origin || program != 10 || origin->model != model || origin->source_bank != 1 || origin->bank != 1 ||
      origin->source_program != 10 || origin->program != 10 || origin->source_flags || origin->variations ||
      origin->record_index || v->request_key != &m->pending_sound || origin->resource != m->b.resource ||
      origin->resource_bytes != m->b.resource_bytes || origin->sequence_offset != m->sequence_offset ||
      m->b.resource_bytes < 0x2bec || w(model->root.bytes + 0x2f4) != 0x16c00u ||
      !gh_actor_motion_matches_enemy_call(model->enemy_entry, m, 2, 1, 0) || m->start_frame_bits ||
      m->blend_frames != 10 || model->root.bytes[0x17c3]>1 ||
      m->flags != 2u*model->root.bytes[0x17c3] || m->motion.offset != w(m->b.resource + 0x2be4) ||
      m->sequence_offset != w(m->b.resource + 0x2be8) ||
      memcmp(m->pending_sound.sequence_record, (const uint8_t[]){16, 0, 10, 0, 0, 0, 0, 0, 1, 0, 0, 0}, 12))
    return 0;
  return 1;
}
static int em60_wait_voice(const struct voice *v,const gh_sequence_sound_proof *origin,const uint8_t *sample)
{
 const uint8_t *d=v->descriptor;
 const int program=v->info.program;
 if(v->requested_bank<1||v->requested_bank!=v->info.bank||v->part_index!=-1||v->variants||
    v->requested_program!=program||program<10||program>16||program==12||program==13||
    w(d+4)!=0x022b0000u+(unsigned)(program>11?program-1:program)||
    w(d+8)!=0x255u||w(d+12)!=0x200000u||w(d+16)!=0x7f007fu||w(d+20)!=0x5a0040u||
    w(d+24)!=0x64ff38u||w(d+28)!=0x80000u||w(d+32)!=0x3c0085u||w(d+36)!=0x400u)return 0;
 static const uint32_t offsets[]={0x69f10,0x6d550,0,0,0x72480,0x77430,0x7cdf0};
 if(sample&&(w(sample)!=offsets[program-10]||w(sample+4)!=16000||w(sample+8)!=0x5fcb80ffu))return 0;
 if(v->registered_finite_voice)return 1;
 const gh_actor_model *model=v->model;
 const gh_late_boss *b=gh_late_take_profile(model);
 if(!b||b->dependency!=0x260)return 0;
 if(v->direct_request)return !origin&&gh_enemy_late_boss_recovery_sound_request(model,(const gh_motion_sound_request*)v->request_key);
 const gh_actor_motion *m=model->motion_owner;
 if(!m||!origin||origin->source_bank!=1||origin->source_program!=program||origin->variations||origin->source_flags||
    v->request_key!=&m->pending_sound||origin->resource!=m->b.resource||origin->resource_bytes!=m->b.resource_bytes||
    origin->sequence_offset!=m->sequence_offset||m->blend_frames!=10||!gh_actor_motion_matches_enemy_call(model->enemy_entry,m,0,1,0))return 0;
 const unsigned state=w(model->root.bytes+0x2f4);
 if(state!=0x16b00&&state!=0x16c00)return 0;
 const size_t row=program==15?0x31cc:0x31d4;
 return (program==15||program==10)&&origin->record_index==(program==15?0u:3u)&&
   h(m->pending_sound.sequence_record)==(program==15?10:12)&&origin->resource_bytes>=row+8&&
   m->motion.offset==w(origin->resource+row)&&m->sequence_offset==w(origin->resource+row+4);
}
static int r801_wait_finite(const struct voice *v,const uint8_t *sample)
{
 const unsigned program=(unsigned)(uint16_t)v->info.program;const uint8_t *d=v->descriptor;
 const int a9=v->registered_r801_wait==3&&program==5;
 const int three=v->registered_r801_wait==5&&v->requested_program==4&&program>=4&&program<=6;
 const int seq=((v->registered_r801_wait==1&&program==7)||three||a9)&&v->part_index==16&&!v->direct_request;
 const int cue=(v->registered_r801_wait==2&&(program==0xa||program==0xb||program==0xe)&&v->part_index==-1&&v->direct_request)||
    (v->registered_r801_wait==7&&program==11&&v->part_index==16&&!v->direct_request)||
    (v->registered_r801_wait==9&&program==14&&v->part_index==16&&!v->direct_request);
 if((!seq&&!cue)||(!three&&v->requested_program!=v->info.program)||v->requested_bank<1||
    v->requested_bank!=v->info.bank||(three?v->variants!=2:v->variants!=0)||w(d)!=((program<<16)|(uint16_t)v->info.bank)||
    w(d+4)!=(seq?(a9?0x022a0005u:three?0x022a0000u+program:0x022a0007u):0x022b000au+(program==0xb?1u:program==0xe?2u:0u))||
    w(d+8)!=(seq?0x250u:0x255u)||w(d+12)!=0x210000u||w(d+16)!=(seq?0x730073u:0x5f005fu)||
    w(d+20)!=0x5a0040u||w(d+24)!=(seq?0xc8ff38u:0x64ff38u)||w(d+28)!=0xff0000u||
    w(d+32)!=(program==4?0x285u:0x85u)||w(d+36)!=0x400u||w(d+40)!=0xffffu||w(d+44))return 0;
 const uint32_t offset=seq?(a9?0x8ea0u:three?(program==4?0x7590u:program==5?0x8ea0u:0xa790u):0xc450u):program==0xa?0x1da00u:program==0xb?0x22520u:0x27ef0u;
 return !sample||(w(sample)==offset&&w(sample+4)==16000&&w(sample+8)==0x5fcb80ffu&&!w(sample+12));
}
#include "se_voice_r700_player10.inc"
#include "se_voice_r804_hold54_player17.inc"
#include "se_voice_r200_player15.inc"
#include "se_voice_r704_player_hold.inc"
static int literal_pending_sound_row_at(const gh_actor_motion *,size_t,unsigned,unsigned,const uint32_t[3]);
#include "se_voice_r501_pl_long.inc"
static int em0f_player0c_sound_live(const struct voice *,const uint8_t *,size_t);
static int r501_pl_long_live(const struct voice *,const uint8_t *,size_t);
#include "se_voice_r700_player37.inc"
static int r102_wall_sequence_live(const struct voice *v);
static int r700_em0f_44_voice_live(const struct voice *v);
static int r700_em0f_grenade_voice_live(const struct voice *v);
static int r700_em24_0d_voice_live(const struct voice *v);
#include "se_voice_r103_md2_jump_air.inc"
#include "se_voice_r103_twin_death.inc"
static int literal_pending_sound_row(const gh_actor_motion *m, unsigned count, unsigned index, const uint32_t expected[3]);
#include "se_voice_r201_machine.inc"
#include "se_voice_r201_em00_15.inc"
static int r300_md1_wait_voice_live(const struct voice *);
static int r300_md3_attack_voice_live(const struct voice *);
static int r300_245_melee_voice_live(const struct voice *);
static int finite_voice_owner(const gh_se_voice_engine *s,const struct voice *v,
 const uint8_t *data,size_t bytes)
{
  if (v->r301_step_detached)
    return !v->model && v->source_owner && v->part_index == -1 && v->registered_finite_voice &&
           v->finite_source_known && v->finite_source.kind == 0x270 && v->finite_source.owner &&
           v->finite_resource == data && bytes == 5085312u && bytes == v->finite_resource_bytes &&
           !gh_game_objects_validate_source(v->finite_source.owner, &v->finite_source, data, bytes);
  if(v->registered_r300_md3_attack)return r300_md3_attack_voice_live(v)&&data==v->finite_resource&&bytes==v->finite_resource_bytes;
  if(v->registered_r300_245_melee)return r300_245_melee_voice_live(v)&&data==v->finite_resource&&bytes==v->finite_resource_bytes;
  if(v->registered_r300_md1_wait)return r300_md1_wait_voice_live(v)&&data==v->finite_resource&&bytes==v->finite_resource_bytes;
  if (v->registered_r103_twin_death)
    return r103_twin_death_voice_live(v) && data == v->r103_twin_death_resource.bytes &&
           bytes == v->r103_twin_death_resource.file_extent;
  if (r103_twin_death_voice_birth(v))
    return data == v->model->enemy_entry->resource.bytes &&
           bytes == v->model->enemy_entry->resource.file_extent;
  if (v->registered_r103_md2_jump_air)
    return r103_md2_jump_voice_live(v) && data == v->r103_md2_jump_resource.bytes &&
           bytes == v->r103_md2_jump_resource.file_extent;
  if (r103_md2_jump_voice_birth(v))
    return data == v->model->enemy_entry->resource.bytes &&
           bytes == v->model->enemy_entry->resource.file_extent;
  if (v->registered_r801_a8)
    return r801_a8_voice_live(v, data, bytes);
  if (v->registered_r700_em0f_44)
    return r700_em0f_44_voice_live(v) && data == v->sequence_resource && bytes == 5777856u;
  if (v->registered_r700_em0f_grenade)
    return r700_em0f_grenade_voice_live(v) && data == v->sequence_resource &&
      bytes == (v->model->work->room==0x101?4681920u:5777856u);
  if (v->registered_em24_0d)
    return r700_em24_0d_voice_live(v) && data == v->sequence_resource && bytes == 5777856u &&
           gh_audio_startup_ready(s->registry, 0, 0, 0);
  if (v->sequence_r102_wall)
    return r102_wall_sequence_live(v) && data == v->sequence_resource && bytes == 4681920u;
  if (v->registered_r700_player37)
    return r700_player37_voice_live(s, v, data, bytes);
  if(v->registered_r204_3b7_armed)return r204_3b7_armed_live(v)&&data==v->finite_resource&&bytes==v->finite_resource_bytes;
  if(v->registered_r204_unarmed_death)return r204_unarmed_death_voice_live(v)&&data==v->finite_resource&&bytes==v->finite_resource_bytes;
  if(v->registered_r201_pair_death)return r201_pair_death_live(v)&&data==v->finite_resource&&bytes==v->finite_resource_bytes;
  if(v->registered_r204_far_attack)return r204_far_attack_voice_live(v)&&data==v->finite_resource&&bytes==v->finite_resource_bytes;
  if(v->registered_r204_md0_attack)return r204_md0_attack_voice_live(v)&&data==v->finite_resource&&bytes==v->finite_resource_bytes;
  if (v->registered_r600_outer) {
    const gh_enemy_entry *e = v->model ? v->model->enemy_entry : NULL;
    const char *path = NULL;
    return e && r600_outer_voice(v, NULL, NULL) && data == e->resource.bytes &&
           bytes == e->resource.file_extent && !gh_audio_external_path(s->registry, 2, &path) && path &&
           !strcmp(path, "se/r600.afs");
  }
  if (v->registered_r204_3b7_room_cue) {
    const gh_enemy_entry *e = v->model ? v->model->enemy_entry : NULL;
    return e && e->b.work && e->b.work->room == 0x204 && e->request.object_kind == 0x205 &&
           (e->request.dependency_kind==0x200||e->request.dependency_kind==0x202)&&
           e->initialize.model.occurrence==(e->request.dependency_kind==0x202?4u:0u)&&
           e->resource.kind==0x205&&gh_enemy205_is_r204_entry(&e->request, 0x204) &&
           gh_enemy_entry_model_has_registered_resource(v->model) && data == e->resource.bytes &&
           bytes == e->resource.file_extent && bytes == 5064320u && v->finite_source_known &&
           same_finite_source(&v->finite_source,&e->resource.source)&&v->finite_source.owner &&
           !gh_game_objects_validate_source(v->finite_source.owner, &v->finite_source, data, bytes);
  }
 if(v->em0f_player0c_entry)return em0f_player0c_sound_live(v,data,bytes)&&gh_audio_startup_ready(s->registry,0,0,0);
 if(v->r501_pl_long_entry)return r501_pl_long_live(v,data,bytes)&&gh_audio_startup_ready(s->registry,0,0,0);
 if(v->r704_player_hold_entry)return r704_player_hold_sound_live(v,data,bytes)&&gh_audio_startup_ready(s->registry,0,0,0);
 if(v->r804_player17_entry)return r804_player17_sound_live(v,data,bytes)&&gh_audio_startup_ready(s->registry,0,0,0);
 if(v->finite_source_known&&v->finite_source.kind==0x350){const gh_om_object*o=om350_voice_live(v);return o&&data==o->resource.bytes&&bytes==o->resource.file_extent;}
 if(v->requested_bank==2&&v->requested_program==0xc8&&v->object_factory)
  return r305_bark_live(v,data,bytes);
 if(!v->source_owner||(v->part_index!=-1&&
    !(((v->registered_r801_wait==1||v->registered_r801_wait==3||v->registered_r801_wait==4||v->registered_r801_wait==5||v->registered_r801_wait==6||v->registered_r801_wait==7||v->registered_r801_wait==9||v->registered_r801_wait==10||v->registered_r801_wait==12||v->registered_r801_wait==13)||v->registered_r801_a9||v->registered_r801_ac_core||v->registered_r801_aaab_core)&&v->part_index==16))||!gh_enemy_entry_model_is_registered(v->model))return 0;
 gh_object_source_witness current;
 if(!finite_resource_source(v->model,data,bytes,&current)||
    (v->finite_source_known&&!same_finite_source(&v->finite_source,&current)))return 0;
 const gh_enemy_entry *entry=v->model->enemy_entry;
 if(!data||data!=entry->resource.bytes||bytes!=entry->resource.file_extent||
    !entry->resource.file_extent_known||bytes>entry->resource.size||
    entry->resource.kind!=entry->request.object_kind)return 0;
 gh_bundle_entry md;int32_t bank=-1;
 if(gh_enemy_bundle_find(data,bytes,"MD",entry->initialize.model.occurrence,&md)||
    md.bytes!=v->model->script.bytes||md.size!=v->model->script.size)return 0;
 /*Literal source-bank2 from a certified actor SEQ keeps the room archive,
  *rather than being resolved as that actor's local SES bank. Native model,
  *MD span and captured resource epoch were verified above. */
 if (v->registered_r701_entry_room && v->requested_bank == 2 && v->info.bank == 2 &&
     v->requested_program == 0x32 && v->model->work && v->model->work->room == 0x506) {
   const char *archive = NULL;
   return !gh_audio_external_path(s->registry, 2, &archive) && archive && !strcmp(archive, "se/r506.afs");
 }
 if (v->registered_r701_entry_room && v->requested_bank == 2 && v->info.bank == 2 &&
     v->requested_program == 0xfa && v->model->work && (v->model->work->room == 0x700 || v->model->work->room == 0x701)) {
   const char *archive = NULL;
   return !gh_audio_external_path(s->registry, 2, &archive) && archive && !strcmp(archive, v->model->work->room==0x700 ? "se/r700.afs" : "se/r701.afs");
 }
 if(!v->info.bank||v->registered_r801_a9)return gh_audio_startup_ready(s->registry,0,0,0);
 return gh_enemy_se_banks_uses_registry(entry->b.banks,s->registry)&&
    !gh_enemy_se_resolve_002cb418(entry->b.banks,w(v->model->root.bytes+0x564),&bank)&&bank==v->info.bank;
}
/* 25F9D8/25F9FC, in that order, after the shared +608 timer reaches
 * exactly zero. Capture a single direct caller, never a claimed SEQ.
 * The packed phase can advance before the mixer submits either cue. */
static int transform_fade_caller(const gh_actor_model *model)
{
 if(!model||!gh_enemy_entry_has_registered_transform_resource(model->enemy_entry)||
    model!=&model->enemy_entry->initialize.model.model)return 0;
 const uint8_t *actor=model->root.bytes;
 return w(actor+0x2f4)==0x00010202u&&!h(actor+0x54a)&&h(actor+0x2fe)==0x220&&
    w(actor+0x564)==0x220&&(w(actor+0x16d4)&0x101000u)==0x100000u&&
    !(w(actor+0x608)&0x7fffffffu);
}
static int transform_fade_voice(const gh_se_voice_engine *s,const struct voice *v)
{
 if(!v->registered_transform_fade||!v->direct_request||v->requested_bank||v->info.bank||
    v->requested_program!=v->info.program||!v->finite_source_known||!v->model||
    !gh_enemy_entry_has_registered_transform_resource(v->model->enemy_entry)||
    !finite_voice_owner(s,v,v->finite_resource,v->finite_resource_bytes))return 0;
 const uint8_t *p=v->descriptor;
 uint8_t current[48];
 if(gh_audio_get_program(s->registry,0,v->info.program,0,current)||memcmp(current,p,48)||
    w(p+16)!=0x007f007fu||w(p+20)!=0x005a0040u||w(p+24)||w(p+36)||w(p+44))return 0;
 if(v->info.program==6)return w(p)==0x60000&&w(p+4)==0x01310000&&w(p+8)==0x270&&
    w(p+12)==0x00220000&&!w(p+28)&&w(p+32)==4&&w(p+40)==2;
 return v->info.program==3&&w(p)==0x30000&&w(p+4)==0x01020002&&w(p+8)==0x26e&&
    w(p+12)==0x00230000&&w(p+28)==0x00ff0000&&w(p+32)==0x00060005&&w(p+40)==0xffff;
}
/* 21ADA8 chooses 6C0. Its ninth record requests EM27:23 on frame 66.
 * 2CBF78 mode 2 uses the authored age 60. Authenticate C1 at reservation,
 * then retain the certified descriptor/sample across subsequent AI changes. */
static int card_swing_aged_voice(const struct voice *v,const gh_sequence_sound_proof *origin)
{
 const uint8_t *p=v->descriptor;
 if(v->direct_request||v->requested_program!=0x23||v->info.program!=0x23||v->info.bank<1||
    w(p+4)!=0x0226000fu||w(p+8)!=0x255||w(p+12)!=0x00200000||w(p+16)!=0x00780078||
    w(p+24)!=0x0064ff38||w(p+28)||w(p+32)!=0x003c0085||w(p+36)!=0x400)return 0;
 if(v->registered_finite_voice)return 1;
 if(!origin||origin->source_bank!=1||origin->source_program!=0x23||origin->record_index!=8||
    !v->model->enemy_entry||!gh_effect_registered_em27_long_source(
      v->model,&v->model->enemy_entry->object.view))return 0;
 const gh_actor_motion *m=v->model->motion_owner;
 return v->request_key==&m->pending_sound&&h(m->pending_sound.sequence_record)==66;
}
/* 23FA88 uses two distinct local 4 families. Check the SEQ while
 * reserving the voice. The entry can advance before PCM submission. */
/* Local6 on the EM06 leader's original1F pairs uses age3/flags85.
 * Check the C1 while reserving; the established finite source certificate
 * then owns a pending PCM even after the actor replaces the motion. */
static int r203_far_sequence_voice(const struct voice*v,const gh_sequence_sound_proof*origin)
{
 const uint8_t*d=v->descriptor;
 if(v->direct_request||!v->model||v->part_index!=-1||v->info.bank<1||v->requested_program!=6||
    v->info.program!=6||v->variants||w(d+4)!=0x032a0006u||w(d+8)!=0x250||
    w(d+12)!=0x200000||w(d+16)!=0x7d007d||w(d+20)!=0x5a0040||w(d+24)||
    w(d+28)!=0x60000||w(d+32)!=0x30085||w(d+36)!=0x400||w(d+40)!=0xffff||w(d+44))return 0;
 if(v->registered_finite_voice)return 1;
 const gh_actor_motion*m=v->model->motion_owner;
 if(!origin||!m||!gh_actor_motion_r203_em0b_owner(&m->b)||origin->source_bank!=1||
    origin->source_program!=6||origin->source_flags||origin->variations||origin->record_index||
    origin->resource!=m->b.resource||origin->resource_bytes!=m->b.resource_bytes||
    origin->sequence_offset!=m->sequence_offset||v->request_key!=&m->pending_sound||
    !gh_actor_motion_matches_enemy_call(v->model->enemy_entry,m,2,1,0)||m->blend_frames!=10)return 0;
 const uint8_t*p=v->model->root.bytes,*r=origin->resource;
 if(w(p+0x2f4)!=0x11f00u||w(p+0x424)||m->flags!=(p[0x17c3]?2u:0u))return 0;
 for(unsigned i=0;i<2;i++){
  const size_t row=i?0x1df0:0x1de4;
  if(m->motion.offset==w(r+row)&&(m->sequence_offset==w(r+row+4)||m->sequence_offset==w(r+row+8)))
   return h(m->pending_sound.sequence_record)==(i?13u:16u);
 }
 return 0;
}

/* The same four authored1F SEQs issue CORE11C before each projectile.
 * Its existing flags22 spatial lane uses an age6 finite PCM. */
/* CORE 11C has a shared descriptor. Authenticate its emitting motion at
 * reservation time. Deferred playback retains the registered sample. */
static int r801_a9_ground(const struct voice *v,const gh_sequence_sound_proof *origin)
{
 const uint8_t*d=v->descriptor;const int impact=v->requested_program==0x123;
 if(v->direct_request||v->part_index!=16||v->requested_bank!=2||v->info.bank!=2||
    (v->requested_program!=0x11c&&!impact)||v->info.program!=v->requested_program||v->variants||
    w(d)!=(impact?0x01230002u:0x011c0002u)||w(d+4)!=(impact?0x01000004u:0x01000003u)||w(d+8)!=0x264u||
    w(d+12)!=0x220000u||w(d+16)!=(impact?0x780078u:0x6e006eu)||w(d+20)!=0x5a0040u||
    w(d+24)!=(impact?0x80ff80u:0u)||w(d+28)!=0x60000u||w(d+32)!=0x60005u||w(d+36)||w(d+40)!=0xffffu||w(d+44))return 0;
 if(v->registered_finite_voice)return v->registered_r801_a9;
 if(r801_aaab_sound_birth(v->model,v->part_index,v->requested_program,v->request_key,origin)==16)return 1;
 const gh_actor_motion*m=v->model?v->model->motion_owner:NULL;
 return m&&origin&&gh_r801_a29_row(m)==0x3d3c&&w(v->model->root.bytes+0x2f4)==0x1a900u&&
    origin->model==v->model&&origin->source_bank==2&&origin->bank==2&&
    origin->source_program==v->requested_program&&origin->program==v->requested_program&&!origin->source_flags&&!origin->variations&&
    origin->resource==m->b.resource&&origin->resource_bytes==m->b.resource_bytes&&
    origin->sequence_offset==m->sequence_offset&&v->request_key==&m->pending_sound&&
    origin->record_index==(impact?1u:0u)&&h(m->pending_sound.sequence_record)==18;
}
static int r801_ac_core_parameters(const struct voice*v)
{
 const uint8_t*d=v->descriptor;const int impact=v->requested_program==0x123;
 return v->registered_r801_ac_core&&!v->direct_request&&v->part_index==16&&!v->requested_bank&&!v->info.bank&&
  v->info.program==v->requested_program&&(impact||v->requested_program==0x11c)&&!v->variants&&
  w(d)==((uint32_t)(uint16_t)v->info.program<<16)&&w(d+4)==(impact?0x01000095u:0x0100008eu)&&
  w(d+8)==0x264u&&w(d+12)==(impact?0x230000u:0x220000u)&&
  w(d+16)==(impact?0x780078u:0x6e006eu)&&w(d+20)==0x5a0040u&&
  w(d+24)==(impact?0x80ff80u:0u)&&w(d+28)==(impact?0xff0000u:0u)&&
  w(d+32)==0x60005u&&!w(d+36)&&w(d+40)==0xffffu&&!w(d+44);
}
static int finite_ground_voice(const struct voice*v,const gh_sequence_sound_proof*origin)
{
 if(r801_a9_ground(v,origin))return 1;
 if(v->requested_program==0x11c&&r801_ac_core_parameters(v))return 1;
 const uint8_t*d=v->descriptor;
 if(v->direct_request||v->part_index!=-1||v->requested_bank||v->info.bank||v->requested_program!=0x11c||
    v->info.program!=0x11c||v->variants||w(d)!=0x011c0000||w(d+4)!=0x0100008e||w(d+8)!=0x264||
    w(d+12)!=0x220000||w(d+16)!=0x6e006e||w(d+20)!=0x5a0040||w(d+24)||w(d+28)||
    w(d+32)!=0x60005||w(d+36)||w(d+40)!=0xffff||w(d+44))return 0;
 if(v->registered_finite_voice)return 1;
 const gh_actor_motion*m=v->model?v->model->motion_owner:NULL;
 if(!origin||!m||origin->source_bank||origin->source_program!=0x11c||
    origin->source_flags||origin->variations||origin->resource!=m->b.resource||origin->resource_bytes!=m->b.resource_bytes||
    origin->sequence_offset!=m->sequence_offset||v->request_key!=&m->pending_sound)return 0;
 if(gh_late_bound_death(m)){
  const unsigned dep=w(v->model->root.bytes+0x564),frame=h(m->pending_sound.sequence_record);
  return (dep==0x260&&origin->record_index==0&&frame==42)||
         (dep==0x264&&origin->record_index==3&&frame==81);
 }
 if(!gh_actor_motion_r203_em0b_owner(&m->b)||
    !gh_actor_motion_matches_enemy_call(v->model->enemy_entry,m,2,1,0)||m->blend_frames!=10)return 0;
 const uint8_t*p=v->model->root.bytes,*r=origin->resource;
 if(w(p+0x2f4)!=0x11f00||m->flags!=(p[0x17c3]?2u:0u))return 0;
 if(m->motion.offset==w(r+0x1de4)&&(m->sequence_offset==w(r+0x1de8)||m->sequence_offset==w(r+0x1dec)))
  return origin->record_index==2&&h(m->pending_sound.sequence_record)==42;
 if(m->motion.offset==w(r+0x1df0)&&(m->sequence_offset==w(r+0x1df4)||m->sequence_offset==w(r+0x1df8))){
  static const unsigned index[]={2,5,8},sample[]={36,73,102};
  for(unsigned i=0;i<3;i++)if(origin->record_index==index[i]&&h(m->pending_sound.sequence_record)==sample[i])return 1;
 }
 return 0;
}

static int r202_jump_cue(const gh_actor_motion *m,int landed)
{
 if(!m||!gh_actor_motion_r202_entry_owner(&m->b))return 0;
 const uint8_t *p=m->b.model->root.bytes;
 const size_t row=landed?0x196c:0x1964;
 return w(p+0x2f4)==(landed?0x37500u:0x17500u)&&m->blend_frames==3&&
    m->flags==(p[0x17c3]?2:0)&&gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry,m,2,1,0)&&
    m->motion.offset==w(m->b.resource+row)&&m->sequence_offset==w(m->b.resource+row+4);
}

/* 2412A8 plays 1A50 at frame 7, 240548 uses 1964 at frame 6.
 * Capture the original pending SEQ at
 * reservation. The mixer can run after the actor moves to the next phase. */
static int r202_entry_voice(const struct voice *v,const gh_sequence_sound_proof *origin)
{
 if(v->direct_request||!v->model||!v->model->work||v->model->work->room!=0x202||
    v->part_index!=-1||v->requested_program!=4||v->variants!=2||
    !em50_four_pcm(v->info.bank,v->info.program,v->descriptor,NULL))return 0;
 if(v->registered_finite_voice)return 1;
 const gh_actor_motion *m=v->model->motion_owner;
 if(!origin||origin->source_bank!=1||origin->source_program!=4||!m||
    v->request_key!=&m->pending_sound)return 0;
 /* The same EM50 variation set accompanies 21A538 and 21FD50.
  * bind_finite_voice has already matched the queued SEQ and resource. */
 const uint8_t *a=v->model->root.bytes;
 if(a&&v->model->root.size>=0x2f8&&a[0x2f6]==1&&!a[0x2f7]&&!a[0x2f4]&&
    (a[0x2f5]==0x15||a[0x2f5]==0x16)&&gh_actor_motion_bound_r202_melee(m,a[0x2f5]))return 1;
 if(!origin->record_index&&r202_jump_cue(m,0))return h(m->pending_sound.sequence_record)==6;
 return origin->record_index==1&&gh_actor_motion_bound_r202_entry(m)&&
    v->model->root.bytes[0x2f6]!=3&&h(m->pending_sound.sequence_record)==7;
}

/* Original215D40 first1934 SEQ, frame4 local6. The normalized251
 * bank is EM50. Capture its exact original C1 once; deferred PCM keeps
 * the registered finite resource after the actor replaces this clip. */
static int r202_motion_six_voice(const struct voice *v,const gh_sequence_sound_proof *origin)
{
 if(v->direct_request||v->part_index!=-1||v->requested_program!=6||v->info.program!=6||v->variants||
    !em50_four_pcm(v->info.bank,6,v->descriptor,NULL))return 0;
 if(v->registered_finite_voice)return 1;
 const gh_actor_motion *m=v->model?v->model->motion_owner:NULL;
 if(!origin||!m||!gh_actor_motion_r202_entry_owner(&m->b)||v->request_key!=&m->pending_sound||
    origin->source_bank!=1||origin->source_program!=6||origin->source_flags||origin->variations||origin->record_index||
    origin->resource!=m->b.resource||origin->resource_bytes!=m->b.resource_bytes||origin->sequence_offset!=m->sequence_offset||
    m->blend_frames!=10)return 0;
 const uint8_t *p=v->model->root.bytes,*r=origin->resource;
 /* 224090 uses the unmirrored 950/958 wind-up before its charge loop. */
 if(w(p+0x2f4)==0x11a00u&&gh_r202_charge_row(m,0x950,0x958,10))
    return !p[0x17c3]&&!m->start_frame_bits&&h(m->pending_sound.sequence_record+2)==6;
 if(!gh_actor_motion_matches_enemy_call(v->model->enemy_entry,m,2,1,0))return 0;
 if(h(p+0x2f4)==0x2300&&p[0x2f6]==1&&gh_actor_motion_bound_r202_ranged(m,p[0x2f7]))
    return h(m->pending_sound.sequence_record+2)==6;
 if(w(p+0x2f4)==0x14b00u&&gh_actor_motion_bound_r202_grab(m))
    return h(m->pending_sound.sequence_record+2)==6;
 return w(p+0x2f4)==0x10b00u&&p[0x17c3]<=1&&m->flags==2u*p[0x17c3]&&
    m->motion.offset==w(r+0x1934)&&m->sequence_offset==w(r+0x1938)&&
    !memcmp(m->pending_sound.sequence_record,(const uint8_t[]){4,0,6,0,0,0,0,0,1,0,0,0},12);
}
/* 2C85BC replaces CORE AA with local program 11 for EM60 and EM64.
 * Bind at the SEQ request. The sound can outlive the approach animation. */
#include "game_actor_motion_r700_warning.h"
static int boss_step_origin(const struct voice *v,const gh_sequence_sound_proof *origin)
{
 const gh_actor_model *model=v->model;
 const gh_actor_motion *m=model?model->motion_owner:NULL;
 if(!m||!model->work||!origin||origin->source_program!=0xaa||v->part_index!=-1||
    v->request_key!=&m->pending_sound||!gh_enemy_entry_model_has_registered_resource(model))return 0;
 const gh_enemy_entry *e=model->enemy_entry;
 const gh_late_boss *native = gh_late_boss_placement(&e->request, model->work->room);
 if (native && (native->dependency == 0x276 || (native->dependency == 0x275 && !native->stamp))) {
   const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
   const int em75=native->dependency==0x275;
   if (model->work->room != (em75?0x401:0x700) || e->resource.file_extent != (em75?2764480u:5777856u) || e->initialize.model.occurrence ||
       !p || h(p + 0x640) || !h(p + 0x54a) || p[0x17c3] > 1 || h(p + 0x424) || origin->model != model ||
       origin->source_bank || origin->bank != 1 || origin->program != 17 || origin->source_flags ||
       origin->variations || origin->resource != r || origin->resource_bytes != e->resource.file_extent ||
       origin->sequence_offset != m->sequence_offset ||
       !gh_actor_motion_matches_enemy_call(
           e, m, (m->motion.offset == w(r + 0x236c) ? 0x40u : 0u) | 2u * p[0x17c3],
           1, 0))
     return 0;
   const unsigned state = h(p + 0x2f4);
   unsigned row = state == 0x101 ? 0x2364 : 0;
   /* 218C48 reuses the third navigation pair for both escape sides.
    * Validate the same four CORE AA records and EM75 sample below. */
   if (state == 0x1300 && p[0x2f6] == 1 &&
       gh_r700_warning_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                  m->blend_frames, m->flags))
     row = 0x228c;
   if (p[0x2f6] == 1 && (((state == 0x500 || state == 0x600) && !p[0x2f7]) ||
                            (em75 && state == 0x900 && p[0x2f7] <= 2))) {
     for (unsigned walk = 0x227c; walk <= 0x229c; walk += 8)
       if (m->motion.offset == w(r + walk) && m->sequence_offset == w(r + walk + 4))
         row = walk;
   }
   if (state == 0x800 && p[0x2f6] == 1 && p[0x2f7] <= 1) {
     if (m->motion.offset == w(r + 0x22a4) && m->sequence_offset == w(r + 0x22a8))
       row = 0x22a4;
     if (m->motion.offset == w(r + 0x22ac) && m->sequence_offset == w(r + 0x22b0))
       row = 0x22ac;
   }
   if (state == 0x101 && p[0x2f6] == 3 && m->motion.offset == w(r + 0x236c) &&
       m->sequence_offset == w(r + 0x2370))
     row = 0x236c;
   const int walking = row >= 0x227c && row <= 0x229c;
   const unsigned blend = walking ? 10 : (row == 0x2364 || row == 0x236c) ? 2 : 5;
   if (!row || m->blend_frames != blend || m->motion.offset != w(r + row) ||
       m->sequence_offset != w(r + row + 4))
     return 0;
   const size_t seq = m->sequence_offset, n = e->resource.file_extent;
   if (seq > n || n - seq < 32 || memcmp(r + seq, "SEQ", 4))
     return 0;
   const size_t off = h(r + seq + 12), count = h(r + seq + 14);
   if (count != (walking         ? 4u
                 : row == 0x236c ? 3u
                                 : 2u) ||
       off < 32 || off > n - seq || count > (n - seq - off) / 12 || origin->record_index >= count)
     return 0;
   /* EM76 MD0 navigation uses five separate SEQ schedules for CORE AA.
    * All five resolve through the same floor mapping and EM75 bank. */
   static const uint8_t walk[5][4] = {{19, 36, 56, 73},
                                      {24, 50, 79, 104},
                                      {12, 24, 36, 46},
                                      {17, 39, 61, 84},
                                      {22, 43, 67, 89}},
                        hurt[2] = {13, 24}, rear[3] = {12, 25, 33};
   const unsigned i = origin->record_index;
   uint8_t literal[12] = {walking         ? walk[(row - 0x227c) / 8][i]
                          : row == 0x2364 ? hurt[i]
                          : row == 0x236c ? rear[i]
                                          : (i == 1          ? 30
                                             : row == 0x22a4 ? 23
                                                             : 24),
                          0,
                          0xaa,
                          0,
                          0,
                          0,
                          0,
                          0,
                          0,
                          0,
                          0,
                          0};
   if (row == 0x22ac && i == 1)
     literal[9] = 0x80;
   const uint8_t *record = r + seq + off + 12 * i;
   return !memcmp(record, literal, 12) && !memcmp(m->pending_sound.sequence_record, record, 12);
 }
 /*435D60[256-202] ->2148A4: both native EM56 sidesteps.
  * Authenticate birth against the live own C1; the existing finite
  * source receipt, not this mutable action, owns subsequent playback. */
 if (native && native->dependency == 0x256 && model->work->room == 0x806) {
   const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
   const size_t n = e->resource.file_extent, seq = m->sequence_offset;
   if (!gh_r406_ranged_binding(&m->b) || v->direct_request || !v->source_owner || h(p + 0x2f4) != 0x900 ||
       p[0x2f6] != 1 || p[0x2f7] > 2 || p[0x17c3] > 1 || h(p + 0x424) || m->blend_frames != 10 ||
       m->flags != 2u * p[0x17c3] || !gh_actor_motion_matches_enemy_call(e, m, 2u * p[0x17c3], 1, 0) ||
       origin->model != model || origin->source_bank || origin->source_flags || origin->variations ||
       origin->bank != 1 || origin->program != 0x11 || origin->resource != r ||
       origin->resource_bytes != n || origin->sequence_offset != seq || origin->record_index >= 4)
     return 0;
   const unsigned row = m->motion.offset == w(r + 0x66c)   ? 0x66c
                        : m->motion.offset == w(r + 0x674) ? 0x674
                                                           : 0;
   if (!row || seq != w(r + row + 4) || m->motion.frames != (row == 0x66c ? 118u : 115u) || seq > n ||
       n - seq < 80 || memcmp(r + seq, "SEQ", 4) || h(r + seq + 12) != 32 || h(r + seq + 14) != 4)
     return 0;
   static const uint8_t frames[4] = {22, 47, 74, 104};
   const unsigned i = origin->record_index;
   uint8_t literal[12] = {frames[i], 0, 0xaa};
   /* Only the third left clip record carries the authored 0x80 bit. */
   if (row == 0x66c && i == 2)
     literal[9] = 0x80;
   const uint8_t *rec = r + seq + 32 + 12 * i;
   return !memcmp(rec, literal, 12) && !memcmp(m->pending_sound.sequence_record, rec, 12);
 }
 if (gh_r703_sidestep_resource(&m->b)) {
   const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
   if ((w(p + 0x2f4) & 65535u) != 0x900 || p[0x2f6] != 1 || p[0x2f7] > 2 || p[0x17c3] ||
       m->blend_frames != 10 || m->flags || !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) ||
       origin->source_bank || origin->bank != 1 || origin->program != 0x11 || origin->source_flags ||
       origin->variations || origin->resource != r || origin->resource_bytes != e->resource.file_extent ||
       origin->sequence_offset != m->sequence_offset || origin->record_index >= 4)
     return 0;
   const unsigned row = m->motion.offset == w(r + 0x343c)   ? 0x343c
                        : m->motion.offset == w(r + 0x3444) ? 0x3444
                                                            : 0;
   if (!row || m->sequence_offset != w(r + row + 4))
     return 0;
   const size_t seq = m->sequence_offset, n = e->resource.file_extent;
   if (seq > n || n - seq < 32 || memcmp(r + seq, "SEQ", 4))
     return 0;
   const size_t off = h(r + seq + 12), count = h(r + seq + 14);
   if (count != 4 || off < 32 || off > n - seq || count > (n - seq - off) / 12)
     return 0;
   static const uint8_t frames[2][4] = {{9, 29, 50, 71}, {10, 33, 52, 72}};
   const uint8_t *rec = r + seq + off + 12 * origin->record_index;
   const uint8_t literal[12] = {
       frames[row == 0x3444][origin->record_index], 0, 0xaa, 0, 0, 0, 0, 0, 0, 0, 0, 0};
   return !memcmp(rec, literal, 12) && !memcmp(m->pending_sound.sequence_record, rec, 12);
 }
 if (gh_enemy_r704_model(model)) {
   const uint8_t *r = e->resource.bytes;
   const uint8_t *p = model->root.bytes;
   if (h(p + 0x2f4) == 0x9f00 && p[0x2f6] == 3 && p[0x2f7] <= 1 && !p[0x17c3] && !origin->source_bank &&
       origin->bank == 1 && origin->program == 0x11 && !origin->source_flags && !origin->variations &&
       origin->resource == r && origin->resource_bytes == e->resource.file_extent &&
       origin->sequence_offset == m->sequence_offset && m->blend_frames == 3 && !m->flags &&
       gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0)) {
     const unsigned row = p[0x2f7] ? 0x3980 : 0x3998, ix = origin->record_index;
     if (m->motion.offset != w(r + row) || m->sequence_offset != w(r + row + 4) ||
         ix > (p[0x2f7] ? 1u : 0u))
       return 0;
     const size_t seq = m->sequence_offset, n = e->resource.file_extent;
     if (seq > n || n - seq < 32 || memcmp(r + seq, "SEQ", 4))
       return 0;
     const size_t off = h(r + seq + 12), count = h(r + seq + 14);
     if (ix >= count || off < 32 || off > n - seq || count > (n - seq - off) / 12)
       return 0;
     const uint8_t *rec = r + seq + off + 12 * ix;
     const uint8_t literal[12] = {(uint8_t)(ix ? 16 : 1), 0, 0xaa, 0, 0, 0, 0, 0, 0, 0, 0, 0};
     return !memcmp(rec, literal, 12) && !memcmp(m->pending_sound.sequence_record, rec, 12);
   }
   const int ground_turn =
       h(p + 0x2f4) == 0x800 && p[0x2f6] == 1 && p[0x2f7] <= 1 && !(w(p + 0x16d4) & 0x20000000u);
   if ((ground_turn || (h(p + 0x2f4) == 0x3000 && (p[0x2f6] == 9 || p[0x2f6] == 11) && !p[0x2f7])) &&
       !p[0x17c3] && !origin->source_bank && origin->bank == 1 && origin->program == 0x11 &&
       !origin->source_flags && !origin->variations && origin->resource == r &&
       origin->resource_bytes == e->resource.file_extent && origin->sequence_offset == m->sequence_offset &&
       m->blend_frames == (ground_turn ? 5u : 3u) && !m->flags &&
       gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0)) {
     static const struct {
       uint16_t motion, seq, index, frame;
     } rows[] = {{0x3748,0x374c,0,14},{0x3748,0x374c,1,21},
                  {0x3750,0x3754,0,14},{0x3750,0x3754,1,21},
                  {0x37c8, 0x37cc, 1, 8},
                 {0x37c8, 0x37cc, 2, 26},
                 {0x37c8, 0x37cc, 3, 34},
                 {0x3760, 0x3764, 0, 14},
                 {0x3760, 0x3764, 1, 29}};
     for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++) {
       if ((rows[i].motion == 0x3748 || rows[i].motion==0x3750)!=ground_turn ||
           m->motion.offset != w(r + rows[i].motion) || m->sequence_offset != w(r + rows[i].seq) ||
           origin->record_index != rows[i].index)
         continue;
       const size_t seq = m->sequence_offset, n = e->resource.file_extent;
       if (seq > n || n - seq < 32 || memcmp(r + seq, "SEQ", 4))
         return 0;
       const size_t off = h(r + seq + 12), count = h(r + seq + 14);
       if (origin->record_index >= count || off < 32 || off > n - seq || count > (n - seq - off) / 12)
         return 0;
       const uint8_t *record = r + seq + off + 12 * origin->record_index;
       const uint8_t literal[12] = {(uint8_t)rows[i].frame, 0, 0xaa, 0, 0, 0, 0, 0, 0, 0, 0, 0};
       return !memcmp(record, literal, 12) && !memcmp(m->pending_sound.sequence_record, record, 12);
     }
     return 0;
   }
   /* Original213298 publishes3734 for creep0500 as well as walk0600.
    * Both authored3738/373C SEQs issue CORE-AA at14/38/59/79; 2C85BC
    * resolves each to this owner's local11. Retain the existing finite
    * boss-step descriptor/PCM, pitch, playback and retirement consumers. */
   const uint32_t state = w(p + 0x2f4);
   const size_t n = e->resource.file_extent, seq = m->sequence_offset;
   if ((state != 0x10500u && state != 0x10600u) || p[0x17c3] || m->blend_frames != 10 || m->flags ||
       !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || origin->source_bank || origin->bank != 1 ||
       origin->program != 0x11 || origin->source_flags || origin->variations || origin->resource != r ||
       origin->resource_bytes != n || n < 0x3740 || origin->sequence_offset != seq ||
       m->motion.offset != w(r + 0x3734) || (seq != w(r + 0x3738) && seq != w(r + 0x373c)) || seq > n ||
       n - seq < 80 || memcmp(r + seq, "SEQ", 4) || h(r + seq + 12) != 32 || h(r + seq + 14) != 4 ||
       origin->record_index >= 4)
     return 0;
   static const uint8_t frames[4] = {14, 38, 59, 79};
   const uint8_t literal[12] = {frames[origin->record_index], 0, 0xaa};
   const uint8_t *record = r + seq + 32 + 12 * origin->record_index;
   return !memcmp(record, literal, 12) && !memcmp(m->pending_sound.sequence_record, record, 12);
 }
 const gh_late_boss *b=gh_late_boss_placement(&e->request,model->work->room);
 /* 211C08 uses the same EM64 walk pair while turning to face Gene.
  * The two sequence records request AA at frames 4 and 32. */
 if (b && b->dependency == 0x264 && model->work->room == 0x602 && model->root.size >= 0x568 &&
     w(model->root.bytes + 0x564) == 0x264 && w(model->root.bytes + 0x2f4) == 0x30000u) {
   const uint8_t *r = e->resource.bytes;
   const size_t n = e->resource.file_extent;
   if (origin->resource != r || origin->resource_bytes != n || n < 0x327c || origin->source_bank ||
       origin->source_flags || origin->variations || origin->bank != 1 || origin->program != 0x11 ||
       origin->record_index >= 2 || origin->sequence_offset != m->sequence_offset ||
       m->motion.offset != w(r + 0x3274) || m->sequence_offset != w(r + 0x3278) || m->sequence_offset > n ||
       n - m->sequence_offset < 56 || m->blend_frames != 10 || m->flags ||
       !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0))
     return 0;
   const uint8_t *seq = r + m->sequence_offset;
   const uint8_t key[12] = {(uint8_t)(origin->record_index ? 32 : 4), 0, 0xaa};
   return !memcmp(seq, "SEQ", 4) && h(seq + 12) == 32 && h(seq + 14) == 2 &&
          !memcmp(seq + 32 + origin->record_index * 12, key, 12) &&
          !memcmp(m->pending_sound.sequence_record, key, 12);
 }
 if(b&&b->dependency==0x264&&gh_late_bound_death(m)){
  const unsigned frame=h(m->pending_sound.sequence_record);
  return origin->resource==e->resource.bytes&&origin->resource_bytes==e->resource.file_extent&&
    origin->sequence_offset==m->sequence_offset&&
    ((origin->record_index==0&&frame==16)||(origin->record_index==1&&frame==29));
 }
 if(!b||model->root.size<0x568||w(model->root.bytes+0x564)!=b->dependency||
    (w(model->root.bytes+0x2f4)!=0x10600&&w(model->root.bytes+0x2f4)!=0x10700)||m->blend_frames!=10||
    !gh_actor_motion_matches_enemy_call(e,m,0,1,0))return 0;
 if(b->dependency!=0x260&&b->dependency!=0x264)return 0;
 const size_t row=h(model->root.bytes+0x2f4)==0x700?gh_enemy_chase_motion_row_00213ea8(b->dependency):
    b->dependency==0x260?0x3050:0x3274;
 return row&&origin->resource==e->resource.bytes&&origin->resource_bytes==e->resource.file_extent&&
    origin->resource_bytes>=row+8&&m->motion.offset==w(origin->resource+row)&&
    origin->sequence_offset==w(origin->resource+row+4);
}

/* EM64's mode-zero program retains a curve index. The original
 * centered mix bypasses both the distance curve and positional pan. */
static int boss_step_parameters(const struct voice *v,const uint8_t *sample)
{
 if(!v->registered_boss_step||!v->model||!v->model->work||!v->model->enemy_entry||
    v->requested_program!=0x11||v->info.program!=0x11||v->variants||v->direct_request)return 0;
 const gh_late_boss *native = gh_late_boss_placement(&v->model->enemy_entry->request, v->model->work->room);
 if (native && (native->dependency == 0x276 || (native->dependency == 0x275 && !native->stamp))) {
   /* EM75 SES program17 at390, sample14 atB60. The literal CORE AA
   * is normalized before resolving the actor's real local bank. */
   static const uint32_t d[11] = {0x021c000e, 0x20a,   0x200000, 0x780078, 0x5a0040, 0x64ff9c,
                                  0,          0x10084, 0x400,    0xffff,   0};
   static const uint32_t pcm[4] = {0x380d0, 0x4650, 0x5fcb80ff, 0};
   return v->model->work->room == (native->dependency==0x275 ? 0x401 : 0x700) && w(v->descriptor) == ((17u << 16) | (uint16_t)v->info.bank) &&
          !memcmp(v->descriptor + 4, d, 44) && (!sample || !memcmp(sample, pcm, 16));
 }
 if (native && native->dependency == 0x256 && v->model->work->room == 0x806) {
   /* EM56.SES literal program17 at390, SYS sample16 at9C0.
    * The dynamic local bank is patched into only the first halfword. */
   static const uint32_t descriptor[11] = {0x022b0010u, 0x250u,    0x200000u, 0x7d007du,
                                           0x5a0040u,   0x64ff38u, 0x80000u,  0x10085u,
                                           0x400u,      0xffffu,   0};
   static const uint32_t pcm[4] = {0x1f830u, 11025u, 0x5fcb80ffu, 0};
   return v->requested_bank > 0 && v->requested_bank == v->info.bank &&
          w(v->descriptor) == ((17u << 16) | (uint16_t)v->info.bank) &&
          !memcmp(v->descriptor + 4, descriptor, 44) && (!sample || !memcmp(sample, pcm, 16));
 }
 if (v->model->motion_owner && gh_r703_sidestep_resource(&v->model->motion_owner->b)) {
   static const uint32_t descriptor[12] = {0x110001u, 0x22b0010u, 0x255u,    0x200000u,
                                           0x7d007du, 0x5a0040u,  0x64ff38u, 0x80000u,
                                           0x3c0085u, 0x400u,     0xffffu,   0};
   static const uint32_t pcm[4] = {0x22820u, 0x2b11u, 0x5fcb80ffu, 0};
   return !memcmp(v->descriptor, descriptor, 48) && !memcmp(sample, pcm, 16);
 }
 if (gh_enemy_r704_model(v->model)) {
   const uint8_t *p = v->descriptor;
   /* Actual EM65.SES program11, descriptor/sample and finite ADPCM. */
   return w(p) == 0x00110001u && w(p + 4) == 0x0224000fu && w(p + 8) == 0x246u && w(p + 12) == 0x200000u &&
          w(p + 16) == 0x00500050u && w(p + 20) == 0x005a0040u && w(p + 24) == 0x01000100u && !w(p + 28) &&
          w(p + 32) == 5 && w(p + 36) == 0x300 && w(p + 40) == 0xffff && !w(p + 44) &&
          (!sample || (w(sample) == 0x2ccb0u && w(sample + 4) == 22050 && w(sample + 8) == 0x5fcb80ffu &&
                       !w(sample + 12)));
 }
 const gh_late_boss *b=gh_late_boss_placement(&v->model->enemy_entry->request,v->model->work->room);
 if(!b||(b->dependency!=0x260&&b->dependency!=0x264))return 0;
 const int centered=b->dependency==0x264;
 const uint8_t *p=v->descriptor;
 if(w(p+4)!=(centered?0x03200007u:0x02240010u)||w(p+8)!=(centered?0x50u:0x246u)||
    w(p+12)!=0x200000u||w(p+16)!=(centered?0x5a005au:0x640064u)||
    w(p+24)!=(centered?0x0080ff00u:0x01000100u)||w(p+28)||w(p+32)!=5||w(p+36)!=0x300)return 0;
 return !sample||(w(sample)==(centered?0x2adb0u:0x1c290u)&&w(sample+4)==20000&&w(sample+8)==0x5fcb80ffu);
}
/* Original2C85BC dep245 converts authored CORE AA to local(424+11).
 * R508 EMS2 app24 enters with a start5/BCC C1, not a literal local SEQ. */
static int r508_arrival_local_step(const struct voice *v, const gh_sequence_sound_proof *o)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!o || !m || !e || !model->work || model->work->room != 0x508 || model != &e->initialize.model.model ||
      !gh_enemy_entry_model_has_registered_resource(model) || model->root.bytes != e->object.view.bytes ||
      model->root.size < 0x186c || e->request.object_kind != 0x21b || e->request.dependency_kind != 0x245 ||
      e->request.entry_number != 2 || e->request.appearance != 24 || e->request.flags ||
      e->request.dependency_flags || !e->resource.file_extent_known ||
      e->resource.file_extent != 4633792u || e->resource.file_extent > e->resource.size ||
      v->direct_request || v->part_index != -1 || !v->source_owner || v->requested_program != 17 ||
      v->info.program != 17 || v->variants || v->requested_bank < 1 || v->requested_bank != v->info.bank ||
      v->request_key != &m->pending_sound)
    return 0;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes, *record = m->pending_sound.sequence_record,
                *d = v->descriptor;
  if (w(p + 0x564) != 0x245 || h(p + 0x640) != 2 || p[0x1650] != 24 || p[0x1651] != 2 || w(p + 0x1644) ||
      w(p + 0x1648) != 0x245 || w(p + 0x164c) || w(p + 0x2f4) != 0x10100 || h(p + 0x424) || p[0x17c3] ||
      m->blend_frames || m->flags || !m->sequence_valid ||
      !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0x40a00000) || m->motion.offset != w(r + 0xbcc) ||
      m->sequence_offset != w(r + 0xbd0) || o->resource != r ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_bank || o->source_program != 0xaa || o->source_flags || o->variations || o->bank != 1 ||
      o->program != 17 || o->record_index > 1 || h(record) != (o->record_index ? 38 : 13) ||
      h(record + 2) != 0xaa || w(record + 4) || w(record + 8))
    return 0;
  return w(d) == ((17u << 16) | (uint16_t)v->info.bank) && w(d + 4) == 0x021e000c && w(d + 8) == 0x23c &&
         w(d + 12) == 0x200000 && w(d + 16) == 0x005a005a && w(d + 20) == 0x005a0040 &&
         w(d + 24) == 0x0080ff80 && w(d + 28) == 0x70000 && w(d + 32) == 0x50005 && w(d + 36) == 0x300 &&
         w(d + 40) == 0xffff && !w(d + 44);
}

static int r202_locomotion_step(const struct voice *v,const gh_sequence_sound_proof *origin)
{
 const gh_actor_motion *m=v->model?v->model->motion_owner:NULL;
 if(!origin||!m||!gh_actor_motion_r202_entry_owner(&m->b)||v->request_key!=&m->pending_sound||
    origin->source_bank||origin->source_program!=0xaa||origin->source_flags||origin->variations||
    origin->resource!=m->b.resource||origin->resource_bytes!=m->b.resource_bytes||origin->sequence_offset!=m->sequence_offset||
    m->start_frame_bits)return 0;
 const uint8_t *p=v->model->root.bytes,*r=origin->resource;const unsigned mode=h(p+0x2f4),index=(unsigned)origin->record_index;
 if(w(p+0x2f4)==0x51a00u)return !p[0x17c3]&&gh_r202_charge_row(m,0x96c,0x970,3);
 if(!gh_actor_motion_matches_enemy_call(v->model->enemy_entry,m,2,1,0)||p[0x17c3]>1||m->flags!=2u*p[0x17c3])return 0;
 size_t row=0;unsigned sample=0;
 if(mode==0x500&&p[0x2f6]==1&&!p[0x2f7]&&m->blend_frames==10)
  return m->motion.offset==w(r+0x18f8)&&m->sequence_offset==w(r+0x18fc);
 if(mode==0x700&&p[0x2f6]==1&&p[0x2f7]<=1&&m->blend_frames==10)
  return m->motion.offset==w(r+0x1900)&&m->sequence_offset==w(r+0x1904);
 if(mode==0x600&&p[0x2f6]==1&&m->blend_frames==10&&index<4){static const unsigned samples[]={8,17,26,36};row=0x1908;sample=samples[index];}
 if(mode==0xb00&&p[0x2f6]==5&&m->blend_frames==10&&!index){row=0x1944;sample=7;}
 if(mode==0x2300&&p[0x2f6]==1)return gh_actor_motion_bound_r202_ranged(m,p[0x2f7]);
 if(mode==0x4b00&&p[0x2f6]==1&&!p[0x2f7])return gh_actor_motion_bound_r202_grab(m);
 if((mode==0x1500||mode==0x1600)&&p[0x2f6]==1&&!p[0x2f7])
  return gh_actor_motion_bound_r202_melee(m,mode>>8);
 if(mode==0x800&&p[0x2f6]==1&&m->blend_frames==5&&index<2){
  row=m->motion.offset==w(r+0x1924)?0x1924:0x192c;
  sample=row==0x1924?(index?23:16):(index?16:11);
 }
 return row&&m->motion.offset==w(r+row)&&m->sequence_offset==w(r+row+4)&&h(m->pending_sound.sequence_record)==sample;
}

/* Actual EM06 MD2 melee15 and MD0 left-shield4B share original
 * 2CBF78's aged local-voice operation. Certify the literal SEQ birth;
 * retain the common duplicate algorithm, including selected variations. */
static int r203_combat_local_voice(const struct voice *v, const gh_sequence_sound_proof *origin)
{
  if (v->direct_request || v->part_index != -1 || !v->model || v->info.bank < 1 ||
      v->requested_bank != v->info.bank)
    return 0;
  const gh_actor_motion *m = v->model->motion_owner;
  if (!m)
    return 0;
  const int melee = gh_actor_motion_r203_em0b_binding(&m->b);
  const int shield = gh_actor_motion_r203_em1c_binding(&m->b);
  const uint8_t *d = v->descriptor;
  const unsigned program = (uint16_t)v->info.program;
  if (!melee && !shield)
    return 0;
  if (melee) {
    if (v->requested_program != 4 || v->variants != 1 || (program != 4 && program != 5) ||
        w(d + 4) != 0x032a0000u + program || w(d + 16) != 0x007d007du || w(d + 24) ||
        w(d + 32) != (program == 4 ? 0x00030185u : 0x00030085u))
      return 0;
  } else if (v->requested_program != 6 || v->variants || program != 6 || w(d + 4) != 0x022a0006u ||
             w(d + 16) != 0x007f007fu || w(d + 24) != 0x00c8ff38u || w(d + 32) != 0x00010085u)
    return 0;
  if (w(d) != ((program << 16) | (uint16_t)v->info.bank) || w(d + 8) != 0x250u || w(d + 12) != 0x200000u ||
      w(d + 20) != 0x5a0040u || w(d + 28) != 0x60000u || w(d + 36) != 0x400u || w(d + 40) != 0xffffu ||
      w(d + 44))
    return 0;
  /* finite_voice_owner separately revalidates the original publication,
  * selected SES sample and captured resource generation on deferred update. */
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *p = v->model->root.bytes, *r = m->b.resource;
  if (!origin || origin->model != v->model || origin->source_bank != 1 || origin->bank != 1 ||
      origin->source_program != (melee ? 4 : 6) || origin->program != (melee ? 4 : 6) ||
      origin->source_flags || origin->variations || v->request_key != &m->pending_sound ||
      origin->resource != r || origin->resource_bytes != m->b.resource_bytes ||
      origin->sequence_offset != m->sequence_offset || p[0x17c3] > 1 || p[0x2f6] != 1 || p[0x2f7] ||
      w(p + 0x2f4) != (melee ? 0x11500u : 0x14b00u) || m->start_frame_bits || m->blend_frames != 10 ||
      m->flags != 2u * p[0x17c3] || !gh_actor_motion_matches_enemy_call(v->model->enemy_entry, m, 2, 1, 0))
    return 0;
  static const uint16_t melee_rows[] = {0x1db4, 0x1dfc, 0x1e08};
  static const uint8_t record[] = {0, 2, 5}, frame[] = {5, 6, 13};
  for (unsigned i = 0; i < (melee ? 3u : 1u); i++) {
    const size_t row = melee ? melee_rows[i] : 0x1544;
    if (row + 12 <= m->b.resource_bytes && m->motion.offset == w(r + row) &&
        (m->sequence_offset == w(r + row + 4) || m->sequence_offset == w(r + row + 8)) &&
        origin->record_index == (melee ? record[i] : 0u) &&
        h(m->pending_sound.sequence_record) == (melee ? frame[i] : 9u))
      return 1;
  }
  return 0;
}

static int r203_arrival_voice(const struct voice *v,const gh_sequence_sound_proof *origin)
{
 const uint8_t *p=v->descriptor;
 if(v->direct_request||!v->model||!v->model->work||v->model->work->room!=0x203||
    v->part_index!=-1||v->info.bank<1||v->requested_program!=4||
    !v->model->root.bytes||v->model->root.size<0x642)return 0;
 const uint8_t *actor=v->model->root.bytes;
 const unsigned dep=w(actor+0x564),stamp=h(actor+0x640);
 const int shield=dep==0x21c&&stamp==2;
 if(h(actor+0x2fe)!=0x206||(!shield&&(dep!=0x208||stamp!=1)))return 0;
 const unsigned program=(unsigned)v->info.program;
 const unsigned family=shield?2u:3u;
 const unsigned age=shield?1u:program==7?0u:3u;
 if(v->variants!=family||program<4||program>4+family||
    w(p+4)!=0x022a0000u+program||w(p+8)!=(program==7?0x255u:0x250u)||
    w(p+12)!=0x00200000||w(p+16)!=0x007f007f||w(p+24)!=0x00c8ff38||
    w(p+28)!=0x00060000||w(p+36)!=0x400||
    w(p+32)!=((age<<16)|(program==4?family<<8:0)|0x85u))return 0;
 if(v->registered_finite_voice)return 1;
 const gh_actor_motion *motion=v->model->motion_owner;
 /* 240548 uses local 4 again when the next fighter jumps from the
  * balcony. Keep the issued pair distinct from the 23FA88 intro. */
 const int jump=w(actor+0x2f4)==0x00017500u;
 const size_t row=(shield?0x10fc:0x15ac)+(jump?16u:0u);
 if(jump&&(!motion||!v->model->enemy_entry||
    !gh_actor_motion_matches_enemy_call(v->model->enemy_entry,motion,2,1,0)||
    motion->blend_frames!=3))return 0;
 return origin&&origin->source_bank==1&&origin->source_program==4&&
    motion&&v->request_key==&motion->pending_sound&&(jump||w(actor+0x2f4)==0x01017400)&&
    origin->resource_bytes>=row+8&&motion->motion.offset==w(origin->resource+row)&&
    motion->sequence_offset==w(origin->resource+row+4);
}

/* Local 4 selects 4 or 5 before 2CBF78's age-one duplicate check.
 * The two C5C grab sequences use fixed local 6. Certify the SEQ at
 * reservation, since the actor can change motion before submission. */
static int md2_melee_voice(const struct voice *v,const gh_sequence_sound_proof *origin)
{
 const int attack=v->requested_program==4&&(v->info.program==4||v->info.program==5)&&v->variants==1;
 const int grab=v->requested_program==6&&v->info.program==6&&!v->variants;
 if(v->direct_request||v->info.bank<1||(!attack&&!grab)||w(v->descriptor+12)!=0x00200000u)return 0;
 if(v->registered_finite_voice)return v->model&&v->model->motion_owner&&
  gh_actor_motion_registered_em0a_resource(&v->model->motion_owner->b);
 const gh_actor_motion *m=v->model->motion_owner;
 if(!origin||origin->source_bank!=1||origin->source_program!=v->requested_program||!m||
    v->request_key!=&m->pending_sound||!gh_actor_motion_registered_em0a_resource(&m->b))return 0;
 if(attack)return 1;
 const uint8_t *r=origin->resource;
 return origin->resource_bytes>=0xc68&&m->motion.offset==w(r+0xc5c)&&
    (origin->sequence_offset==w(r+0xc60)||origin->sequence_offset==w(r+0xc64))&&
    !origin->record_index&&h(m->pending_sound.sequence_record)==20;
}

/* 21BE0C's own EM52 attack SEQs use local4 (SES4..6) and local6.
 * Their authored duplicate age is three. Birth proves the actual issued
 * C1; the common finite owner retains its resource epoch for deferred PCM. */
static int em52_attack_voice_pcm(const struct voice *v,const uint8_t *sample)
{
 const unsigned program=(unsigned)v->info.program;const uint8_t *p=v->descriptor;
 if(program<4||program>6||w(p+4)!=(0x022a0000u+program)||w(p+8)!=0x250u||
    w(p+12)!=0x00200000u||w(p+16)!=0x007f007fu||w(p+20)!=0x005a0040u||
    w(p+24)!=0x00c8ff38u||w(p+28)!=0x00060000u||
    w(p+32)!=(program==4?0x00030285u:0x00030085u)||w(p+36)!=0x400u||
    w(p+40)!=0xffffu||w(p+44))return 0;
 static const uint32_t offsets[]={0x7850,0x7f20,0x8780};
 return !sample||(w(sample)==offsets[program-4]&&w(sample+4)==11025&&
    w(sample+8)==0x5fcb80ffu&&!w(sample+12));
}
static int em52_attack_voice(const struct voice *v,const gh_sequence_sound_proof *origin)
{
 if(v->direct_request||v->part_index!=-1||v->info.bank<1||
    !((v->requested_program==4&&v->info.program>=4&&v->info.program<=6&&v->variants==2)||
      (v->requested_program==6&&v->info.program==6&&!v->variants))||
    !em52_attack_voice_pcm(v,NULL))return 0;
 if(v->registered_finite_voice)return 1;
 const gh_actor_model *model=v->model;const gh_enemy_entry *e=model?model->enemy_entry:NULL;
 const gh_actor_motion *m=model?model->motion_owner:NULL;
 if(!origin||origin->source_bank!=1||origin->source_program!=v->requested_program||
    origin->variations||origin->source_flags||!e||!m||!model->work||
    !gh_enemy252_is_r302_entry(&e->request,model->work->room)||
    !gh_actor_motion_matches_enemy_call(e,m,0,1,0)||m->blend_frames!=10||
    v->request_key!=&m->pending_sound||origin->resource!=e->resource.bytes||
    origin->resource_bytes!=e->resource.file_extent||origin->resource_bytes<0x258c||
    origin->sequence_offset!=m->sequence_offset)return 0;
 const uint8_t *p=model->root.bytes,*r=origin->resource;
 if(w(p+0x2f4)!=0x11500u||w(p+0x564)!=0x252||w(p+0x1644)!=e->request.flags||
    w(p+0x1648)!=0x252||w(p+0x164c)||p[0x1650]||p[0x1651]||p[0x17c3]||
    h(p+0x640)||w(p+0x6ec)||m->flags)return 0;
 static const uint16_t rows[]={0x2534,0x2540,0x2570,0x2564,0x257c,0x2584};
 for(unsigned i=0;i<6;i++)if(m->motion.offset==w(r+rows[i])&&
    (m->sequence_offset==w(r+rows[i]+4)||(i<4&&m->sequence_offset==w(r+rows[i]+8))))return 1;
 return 0;
}

/* The original post-Take SoundNo asks for EM0B local42; SES varies it
 * once to42/43. These fixed-gain mode-zero flags21 descriptors use the
 * same finite PCM operation as SEQ callers, including42's pending ray.
 * Capture birth once so a replacement C1 cannot renew the source witness. */
static int r203_em0b_impact_finite(const struct voice *v,const uint8_t *sample)
{
 const uint8_t*d=v->descriptor;const int alternate=v->info.program==43;
 if(!v->source_owner||!v->direct_request||v->part_index!=-1||v->requested_bank<1||
    v->requested_bank!=v->info.bank||v->requested_program!=42||v->variants!=1||
    (v->info.program!=42&&!alternate)||w(d)!=((uint32_t)v->info.program<<16|(uint16_t)v->info.bank)||
    w(d+4)!=(alternate?0x04060016u:0x04060015u)||w(d+8)!=0x50||
    w(d+12)!=0x00210000u||w(d+16)!=0x00780078u||w(d+20)!=0x005a0040u||
    w(d+24)!=(alternate?0x0080fe00u:0x0080ff80u)||w(d+28)!=0x00ff0000u||
    w(d+32)!=(alternate?5u:0x105u)||w(d+36)!=0x300||w(d+40)!=0xffff||w(d+44)||
    (sample&&(w(sample)!=(alternate?0x4260u:0x16e0u)||w(sample+4)!=16000||
      w(sample+8)!=0x5fcb80ffu||w(sample+12))))return 0;
 if(v->registered_finite_voice)return 1;
 const gh_actor_model*m=v->model;const gh_actor_motion*motion=m?m->motion_owner:NULL;
 if(!motion||!gh_actor_motion_r203_em0b_binding(&motion->b)||motion->b.model!=m)return 0;
 const uint8_t*p=m->root.bytes;const unsigned saved=w(p+0x17ac),hp=h(p+0x54a);
 return !w(p+0x424)&&saved&&saved<0x8000&&
    w(p+0x17b4)==3&&w(p+0x17c4)==1&&h(p+0x17c8)==42&&
    hp==(saved>3?saved-3:0)&&w(p+0x2f4)==(hp?1u:2u);
}

/* Original240704 binds104/108 before the frame18 local6 record. The
 * live204 bank is EM04, whose6 chooses6/7 with ageone. Retain the certified
 * finite resource for deferred PCM after the actor advances its jump. */
/* R206's two jump actions use the same pair of voice programs in
 * four different SES banks. Check both the animation event at birth
 * and the retained bank and sample on subsequent requests. */
/* The two EM08 throwers use the same local EM05 bank. 1678
 * interleaves two CORE82 records with local 4/5 and then local 6. */
static int r201_throw_voice(const struct voice *v, const gh_sequence_sound_proof *o)
{
  const gh_actor_model *m = v->model;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const unsigned program = (unsigned)v->info.program;
  const unsigned request = program == 6 ? 6u : 4u;
  const uint8_t *d = v->descriptor;
  if (!e || !m->work || m->work->room != 0x201 || e->request.appearance != 14 ||
      e->request.dependency_kind != 0x205 || !gh_enemy_stage2_is_cem00_entry(&e->request, 0x201) ||
      e->resource.kind != 0x208 || !e->resource.file_extent_known || e->resource.file_extent != 4093120u ||
      e->resource.file_extent > e->resource.size || !gh_enemy_entry_model_has_registered_resource(m) ||
      !v->source_owner || v->direct_request || v->part_index != -1 || v->requested_bank < 1 ||
      v->requested_bank != v->info.bank || (unsigned)v->requested_program != request || program < 4 ||
      program > 6 || v->variants != (request == 4) || w(d) != ((program << 16) | (uint16_t)v->info.bank) ||
      w(d + 4) != 0x022a0003u + program - 4 || w(d + 8) != 0x250 || w(d + 12) != 0x200000 ||
      w(d + 16) != 0x7f007f || w(d + 20) != 0x5a0040 || w(d + 24) != 0xc8ff38 || w(d + 28) != 0x60000 ||
      w(d + 32) != (program == 4 ? 0x10185u : 0x10085u) || w(d + 36) != 0x400 || w(d + 40) != 0xffff ||
      w(d + 44))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_motion *motion = m->motion_owner;
  const uint8_t *p = m->root.bytes;
  const unsigned index = request == 4 ? 2 : 3;
  if (!o || !motion || !p || m->root.size < 0x17c4 || e->object.view.bytes != p ||
      w(p + 0x2f4) != 0x37c00 || w(p + 0x564) != 0x205 || h(p + 0x640) != e->request.entry_number ||
      p[0x1650] != 14 || p[0x17c3] || !gh_actor_motion_matches_enemy_call(e, motion, 0, 1, 0) ||
      motion->blend_frames || motion->flags || motion->motion.offset != w(e->resource.bytes + 0x1678) ||
      motion->sequence_offset != w(e->resource.bytes + 0x167c) || o->model != m ||
      o->resource != e->resource.bytes || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != motion->sequence_offset || o->sequence_offset > o->resource_bytes - 0x50 ||
      o->source_bank != 1 || o->bank != 1 || (unsigned)o->source_program != request ||
      o->program != o->source_program || o->source_flags || o->variations || o->record_index != index ||
      v->request_key != &motion->pending_sound)
    return 0;
  const uint8_t *seq = e->resource.bytes + motion->sequence_offset;
  const uint8_t *r = seq + 0x20 + index * 12;
  return h(seq + 12) == 0x20 && h(seq + 14) == 4 && !memcmp(motion->pending_sound.sequence_record, r, 12) &&
         h(r) == (request == 4 ? 11 : 22) && h(r + 2) == request && !w(r + 4) && w(r + 8) == 1;
}

static int r206_jump_voice(const struct voice *v, const gh_sequence_sound_proof *origin)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const unsigned program = (unsigned)v->info.program;
  const uint8_t *d = v->descriptor;
  const unsigned dep = e ? e->request.dependency_kind : 0;
  const int shield = dep == 0x21a;
  const int drop = dep == 0x205;
  /* EM01 jump 75 uses local 6 on frame 18, not jump 74's local 4. */
  const int wall = dep == 0x201 && v->requested_program == 6;
  const unsigned request = wall ? 6 : 4;
  const unsigned level = (shield || drop)                                           ? 0x7f007f
                         : (dep == 0x20c && program == 5) || (wall && program == 7) ? 0x730073
                                                                                    : 0x7d007d;
  if (!model || !e || !model->work || model->work->room != 0x206 ||
      !gh_enemy_stage2_is_cem00_entry(&e->request, model->work->room) || e->request.object_kind != 0x20c ||
      (shield ? !gh_enemy_entry_model_requests_weapon(model, 0x366)
       : drop ? (e->request.appearance != 6 || (e->request.flags & 8u))
              : ((dep != 0x201 && dep != 0x20c) || e->request.appearance || e->request.entry_number > 5 ||
                 e->request.entry_number == 3 || (e->request.flags & 8u))) ||
      v->direct_request || v->part_index != -1 || v->requested_bank < 1 ||
      v->requested_bank != v->info.bank || (unsigned)v->requested_program != request || v->variants != 1 ||
      (program != request && program != request + 1) || w(d) != ((program << 16) | (uint16_t)v->info.bank) ||
      w(d + 4) != 0x022a0003u + program - 4 || w(d + 8) != 0x250 || w(d + 12) != 0x200000 ||
      w(d + 16) != level || w(d + 20) != 0x5a0040 || w(d + 24) != (dep == 0x20c ? 0u : 0xc8ff38u) ||
      w(d + 28) != 0x60000 || w(d + 32) != (program == request ? 0x10185u : 0x10085u) || w(d + 36) != 0x400 ||
      w(d + 40) != 0xffff || w(d + 44))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_motion *m = model->motion_owner;
  const uint8_t *a = model->root.bytes;
  if (!origin || !m || !a || model->root.size < 0x17c4 ||
      e->resource.file_extent < (drop ? 0x15c4u : 0x1114u) || origin->source_bank != 1 ||
      (unsigned)origin->source_program != request || origin->source_flags || origin->variations || origin->record_index ||
      origin->resource != e->resource.bytes || origin->resource_bytes != e->resource.file_extent ||
      origin->sequence_offset != m->sequence_offset || v->request_key != &m->pending_sound ||
      !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || m->blend_frames != 3 || m->flags ||
      (w(a + 0x2f4) != ((drop || shield || wall) ? 0x17500u : 0x17400u) &&
       !((drop || shield) && w(a+0x2f4)==0x17400 && (shield || w(a+0x16c4)==2))) || a[0x1650] != e->request.appearance ||
      a[0x17c3] || h(a + 0x424) || w(a + 0x564) != dep || w(a + 0x6ec) || w(a + 0x6f0))
    return 0;
  const int return_jump=drop && w(a+0x2f4)==0x17400;
  const int shield_jump = shield && w(a+0x2f4)==0x17400;
  const unsigned row = wall ? 0x104 : shield_jump ? 0x10fc : return_jump ? 0x15ac : drop ? 0x15bc : shield ? 0x110c : dep == 0x201 ? 0xf4 : 0x874;
  const uint8_t frame = wall ? 18 : shield_jump ? 3 : return_jump ? 6 : (drop || shield) ? 18 : dep == 0x201 ? 6 : 12;
  return m->motion.offset == w(origin->resource + row) &&
         m->sequence_offset == w(origin->resource + row + 4) &&
         !memcmp(m->pending_sound.sequence_record,
                 (const uint8_t[]){frame, 0, (uint8_t)request, 0, 0, 0, 0, 0, 1, 0, 0, 0}, 12);
}

/* Original247050 sweep11B4, frame13 local45. EM1A owns a finite
 * 11025Hz age-one cue, independent of the earlier local4 jump family. */
static int r601_shield_wait_voice(const struct voice *v, const gh_sequence_sound_proof *origin)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const uint8_t *d = v->descriptor;
  if (v->direct_request || v->part_index != -1 || v->requested_bank < 1 ||
      v->requested_bank != v->info.bank || v->requested_program != 45 || v->info.program != 45 ||
      v->variants || !e || !model->work || model->work->room != 0x601 || e->request.object_kind != 0x20d ||
      e->request.dependency_kind != 0x21a || e->request.entry_number != 1 || e->request.appearance != 29 ||
      !gh_enemy_stage6_is_cem00_entry(&e->request, model->work->room) ||
      w(d) != ((45u << 16) | (uint16_t)v->info.bank) || w(d + 4) != 0x00280012u || w(d + 8) != 0x250 ||
      w(d + 12) != 0x200000 || w(d + 16) != 0x7f007f || w(d + 20) != 0x5a0040 || w(d + 24) != 0xc8ff38 ||
      w(d + 28) != 0x10000 || w(d + 32) != 0x10085 || w(d + 36) != 0x401 || w(d + 40) != 0xffff ||
      w(d + 44))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_motion *m = model->motion_owner;
  const uint8_t *p = model->root.bytes;
  return origin && m && p && model->root.size >= 0x17c4 && e->resource.file_extent >= 0x11b8 &&
         gh_enemy_entry_model_has_registered_resource(model) && w(p + 0x2f4) == 0x39300 && !p[0x17c3] &&
         w(p + 0x564) == 0x21a && origin->source_bank == 1 && origin->source_program == 45 &&
         !origin->source_flags && !origin->variations && origin->record_index == 2 &&
         origin->resource == e->resource.bytes && origin->resource_bytes == e->resource.file_extent &&
         origin->sequence_offset == m->sequence_offset && v->request_key == &m->pending_sound &&
         gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) && m->blend_frames == 10 && !m->flags &&
         m->motion.offset == w(e->resource.bytes + 0x11a8) &&
         m->sequence_offset == w(e->resource.bytes + 0x11b4) &&
         !memcmp(m->pending_sound.sequence_record, (const uint8_t[]){13, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0},
                 12);
}

static int r604_jump_voice(const struct voice*v,const gh_sequence_sound_proof*origin)
{
 const uint8_t*d=v->descriptor;const unsigned program=(unsigned)v->info.program;
 if(v->direct_request||v->part_index!=-1||v->info.bank<1||v->requested_program!=6||
    (program!=6&&program!=7)||v->variants!=1||w(d+4)!=0x022a0005u+(program-6)||
    w(d+8)!=0x250||w(d+12)!=0x200000||w(d+16)!=0x7f007f||w(d+20)!=0x5a0040||
    w(d+24)!=0xc8ff38||w(d+28)!=0x60000||w(d+32)!=(program==6?0x10185u:0x10085u)||
    w(d+36)!=0x400||w(d+40)!=0xffff||w(d+44))return 0;
 if(v->registered_finite_voice)return 1;
 const gh_actor_model*model=v->model;const gh_enemy_entry*e=model?model->enemy_entry:NULL;
 const gh_actor_motion*m=model?model->motion_owner:NULL;
 if(!origin||!e||!m||!model->work||!gh_enemy225_is_r604_entry(&e->request,model->work->room)||
    origin->source_bank!=1||origin->source_program!=6||origin->source_flags||origin->variations||
    origin->record_index||origin->resource!=e->resource.bytes||origin->resource_bytes!=e->resource.file_extent||
    origin->resource_bytes<0x114||v->request_key!=&m->pending_sound||origin->sequence_offset!=m->sequence_offset||
    !gh_actor_motion_matches_enemy_call(e,m,0,1,0)||m->blend_frames!=3||m->flags)return 0;
 const uint8_t*p=model->root.bytes,*r=origin->resource;
 return w(p+0x2f4)==0x17500u&&w(p+0x564)==0x204&&w(p+0x16c4)==2&&
    (w(p+0x16d4)&0x1000u)&&!p[0x1650]&&!p[0x17c3]&&!w(p+0x6ec)&&
    m->motion.offset==w(r+0x104)&&m->sequence_offset==w(r+0x108)&&
    h(m->pending_sound.sequence_record)==18&&
    !memcmp(m->pending_sound.sequence_record,(const uint8_t[]){18,0,6,0,0,0,0,0,1,0,0,0},12);
}

/* Escort MD2 uses its own samples for the short attack and two leaps.
 * Check the issuing sequence only at birth, before its clip changes. */
static int r202_escort_cue(const struct voice *v,const gh_sequence_sound_proof *origin)
{
 const uint8_t *d=v->descriptor;
 const unsigned program=(unsigned)v->info.program;
 const int attack=v->requested_program==4&&v->variants==1&&(program==4||program==5);
 const int leap=v->requested_program==6&&!v->variants&&program==6;
 if(v->direct_request||v->part_index!=-1||v->info.bank<1||(!attack&&!leap)||
    w(d)!=((program<<16)|(uint16_t)v->info.bank)||w(d+4)!=0x022a0000u+program-1||
    w(d+8)!=0x250||w(d+12)!=0x200000||w(d+16)!=0x7f007f||
    w(d+20)!=0x5a0040||w(d+24)!=0xc8ff38||w(d+28)!=0x60000||w(d+32)!=(program==4?0x10185u:0x10085u)||
    w(d+36)!=0x400||w(d+40)!=0xffff||w(d+44))return 0;
 const gh_actor_model *model=v->model;
 const gh_actor_motion *m=model?model->motion_owner:NULL;
 const gh_enemy_entry *e=model?model->enemy_entry:NULL;
 if (!e || !model->work || model->root.size < 0x1898 ||
     !gh_enemy_entry_model_has_registered_resource(model))
   return 0;
 const int wall = model->work->room == 0x206 && gh_enemy_stage2_is_cem00_entry(&e->request, 0x206) &&
                  e->request.object_kind == 0x20c && e->request.dependency_kind == 0x205 &&
                  e->request.appearance == 6 && v->requested_bank == v->info.bank;
 if (!wall && (!gh_enemy203_is_r202_entry(&e->request, model->work->room) || !e->request.entry_number ||
               e->initialize.model.occurrence != 2))
   return 0;
 if(v->registered_finite_voice)return 1;
 if(!origin||!m||origin->source_bank!=1||
    origin->source_program!=v->requested_program||origin->source_flags||origin->variations||origin->resource!=e->resource.bytes||
    origin->resource_bytes!=e->resource.file_extent||origin->resource_bytes<0x1658||
    origin->sequence_offset!=m->sequence_offset||v->request_key!=&m->pending_sound||
    !gh_actor_motion_matches_enemy_call(e,m,0,1,0)||m->start_frame_bits)return 0;
 const uint8_t *p=model->root.bytes,*r=origin->resource;
 if(p[0x17c3] || !origin || origin->model!=model ||
    !(wall && h(p+0x2f4)==0xd00 ? gh_r206_wall_jump_model(model,&e->object.view) :
      gh_r202_escort_model(model,&e->object.view)))return 0;
 const uint32_t state=w(p+0x2f4);
 if(leap&&state==0x31100)return gh_r202_escort11_clip(model,&e->object.view,3);
 if(leap&&state==0x12900)return gh_r202_escort29_clip(model,&e->object.view);
 if(attack&&(state==0x12b00||state==0x32b00))
  return gh_r202_escort_combo(model,&e->object.view,state==0x32b00);
 if(state==0x50d00||(attack&&state==0x11500))return gh_r202_escort_strike(model,&e->object.view);
 if(m->blend_frames!=3)return 0;
 if(!attack&&state==0x70c00)return m->motion.offset==w(r+0x1634)&&m->sequence_offset==w(r+0x1638);
 if(attack)return state==0x30c00&&m->motion.offset==w(r+0x1624)&&m->sequence_offset==w(r+0x1628);
 return state==0x30d00&&
    m->motion.offset==w(r+0x164c)&&(m->sequence_offset==w(r+0x1650)||m->sequence_offset==w(r+0x1654));
}

/* EM56's ranged SEQ voices use the original one-tick duplicate lane
 * and 85 envelope flags. Retain the registered finite source after birth. */
static int em56_ranged_finite(const struct voice*v,const gh_sequence_sound_proof*origin,const uint8_t*sample)
{
 const gh_actor_model*m=v->model;const uint8_t*p=v->descriptor;
 if(v->direct_request||v->part_index!=-1||!m||!m->work||!m->enemy_entry||
  !gh_late_boss_placement(&m->enemy_entry->request,m->work->room)||
  m->enemy_entry->request.dependency_kind!=0x256||v->requested_bank!=v->info.bank||
  v->info.bank<=0||v->requested_program!=v->info.program||v->variants||
  v->info.program<5||v->info.program>7)return 0;
 const unsigned program=(unsigned)v->info.program;
 if(origin){
  const gh_actor_motion*c=m->motion_owner;
  if(!c||!gh_actor_motion_bound_r406_ranged(c)||v->request_key!=&c->pending_sound||
   origin->model!=m||origin->resource!=c->b.resource||origin->resource_bytes!=c->b.resource_bytes||
   origin->sequence_offset!=c->sequence_offset||origin->source_bank!=1||
   origin->source_program!=program||origin->source_flags||origin->variations)return 0;
 }else if(!v->registered_finite_voice)return 0;
 static const uint32_t offsets[]={0x1dd0,0x2490,0x34d0};
 return w(p)==((program<<16)|(uint16_t)v->info.bank)&&w(p+4)==0x022a0000u+program&&
  w(p+8)==0x250u&&w(p+12)==0x200000u&&w(p+16)==0x7d007du&&w(p+20)==0x5a0040u&&
  w(p+24)==0xc8ff38u&&w(p+28)==0x60000u&&w(p+32)==0x10085u&&w(p+36)==0x400u&&
  w(p+40)==0xffffu&&!w(p+44)&&(!sample||(w(sample)==offsets[program-5]&&
   w(sample+4)==11025&&w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
}
/* EM56 2461F0: literal local0A on frame3 of row2B7C. */
static int em56_phase8d_finite(const struct voice*v,const gh_sequence_sound_proof*origin,const uint8_t*sample)
{
 const gh_actor_model*m=v->model;const uint8_t*p=v->descriptor;
 if(v->direct_request||v->part_index!=-1||!m||!m->work||m->work->room!=0x806||!m->enemy_entry||
  m->enemy_entry->request.dependency_kind!=0x256||v->requested_bank!=v->info.bank||
  v->info.bank<=0||v->requested_program!=10||v->info.program!=10||v->variants)return 0;
 if(origin){
  const gh_actor_motion*c=m->motion_owner;
  if(!c||!gh_actor_motion_bound_r806_phase8d(c)||v->request_key!=&c->pending_sound||
   origin->model!=m||origin->resource!=c->b.resource||origin->resource_bytes!=c->b.resource_bytes||
   origin->sequence_offset!=c->sequence_offset||origin->record_index||origin->source_bank!=1||
   origin->source_program!=10||origin->source_flags||origin->variations||
   memcmp(c->pending_sound.sequence_record,(const uint8_t[]){3,0,10,0,0,0,0,0,1,0,0,0},12))return 0;
 }else if(!v->registered_finite_voice)return 0;
 return w(p)==(0xa0000u|(uint16_t)v->info.bank)&&w(p+4)==0x022b000au&&w(p+8)==0x250u&&
  w(p+12)==0x200000u&&w(p+16)==0x7d007du&&w(p+20)==0x5a0040u&&w(p+24)==0x64ff38u&&
  w(p+28)==0x80000u&&w(p+32)==0x10085u&&w(p+36)==0x400u&&w(p+40)==0xffffu&&!w(p+44)&&
  (!sample||(w(sample)==0x15350u&&w(sample+4)==11025&&w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
}
/* EM56 variant9's frame80 CORE02 is spatial mode2 with curveFF;
 * that complete tuple is distinct from the mode-zero CORE02 impacts. */
/* 2269F0's two other attack rows issue CORE120 at different
 * indices. The same sample is used by PL00 elsewhere. Bind the voice
 * here to the actual EM56 sequence, then retain its issued source. */
/* 22FAE0's final2670 clip issues CORE11B at1 and CORE3D at23.
 * Pin its complete authored invocation/literal at birth, then keep the
 * normal finite resource/PCM epoch through2CF058 and retirement. */
static int em56_pair17_sound_parameters(const gh_actor_motion *c);
static int em56_pair17_core(const struct voice *v, const gh_sequence_sound_proof *origin,
                            const uint8_t *sample)
{
  const gh_actor_model *m = v->model;
  const unsigned program = (unsigned)v->info.program;
  if (v->direct_request || v->part_index != -1 || !m || !m->work ||
      (m->work->room != 0x406 && m->work->room != 0x806) ||
      !m->enemy_entry || m->enemy_entry->request.dependency_kind != 0x256 || v->requested_bank ||
      v->info.bank || v->requested_program != v->info.program || v->variants ||
      (program != 0x3d && program != 0x11b))
    return 0;
  if (origin) {
    const gh_actor_motion *c = m->motion_owner;
    if (!c || !c->bound || !c->complete || !c->sequence_valid || !c->original_call.complete ||
        !c->original_call.release_previous || !em56_pair17_sound_parameters(c) ||
        c->original_call.model != m || c->original_call.work != c->b.work ||
        c->original_call.resource != c->b.resource ||
        c->original_call.resource_bytes != c->b.resource_bytes ||
        c->original_call.motion_offset != c->motion.offset ||
        c->original_call.candidate_offset != c->sequence_offset ||
        c->original_call.start_frame_bits != c->start_frame_bits ||
        c->original_call.blend_frames != c->blend_frames || c->original_call.flags != c->flags ||
        c->motion.offset != w(c->b.resource + 0x2670) || c->sequence_offset != w(c->b.resource + 0x2674) ||
        origin->model != m || v->request_key != &c->pending_sound || origin->resource != c->b.resource ||
        origin->resource_bytes != c->b.resource_bytes || origin->sequence_offset != c->sequence_offset ||
        origin->source_bank || origin->source_program != program || origin->source_flags ||
        origin->variations || origin->record_index != (program == 0x3d ? 0u : 1u))
      return 0;
    const uint8_t record[12] = {(uint8_t)(program == 0x3d ? 23 : 1), 0, (uint8_t)program,
                                (uint8_t)(program >> 8)};
    const uint8_t *seq = c->b.resource + c->sequence_offset;
    const size_t off = h(seq + 12) + 12u * origin->record_index;
    if (origin->record_index >= h(seq + 14) || c->sequence_offset + off + 12 > c->b.resource_bytes ||
        memcmp(seq + off, record, 12) || memcmp(c->pending_sound.sequence_record, record, 12))
      return 0;
  } else if (!v->registered_finite_voice)
    return 0;
  const uint32_t d3d[12] = {0x003d0000u, 0x01140029u, 0x25au, 0x230000u, 0x780078u, 0x5a0040u,
                            0x800080u,   0xff0000u,   4,      0,         0xffffu,   0};
  const uint32_t d11b[12] = {0x011b0000u, 0x020e008du, 0x48u, 0x230000u, 0x640064u, 0x5a0040u,
                             0,           0xff0000u,   5,     0,         0xffffu,   0};
  const uint32_t *d = program == 0x3d ? d3d : d11b;
  for (unsigned i = 0; i < 12; i++)
    if (w(v->descriptor + 4 * i) != d[i])
      return 0;
  return !sample || (w(sample) == (program == 0x3d ? 0u : 0xc5d90u) &&
                     w(sample + 4) == (program == 0x3d ? 22050u : 16000u) && w(sample + 8) == 0x5fc080ffu &&
                     !w(sample + 12));
}
static int em56_ranged_core(const struct voice *v, const gh_sequence_sound_proof *origin,
                            const uint8_t *sample)
{
 if(em56_pair17_core(v,origin,sample))return 1;
 const gh_actor_model*m=v->model;
 const uint8_t*p=v->descriptor;
 const unsigned program=(unsigned)v->info.program;
 if (v->direct_request || v->part_index != -1 || !m || !m->work || !m->enemy_entry ||
     !gh_late_boss_placement(&m->enemy_entry->request, m->work->room) ||
     m->enemy_entry->request.dependency_kind != 0x256 || v->requested_bank || v->info.bank ||
     v->requested_program != v->info.program || (program != 2 && program != 0x3f && program != 0x120) ||
     v->variants)
   return 0;
 const int heavy = program == 0x120;
 if (origin) {
   const gh_actor_motion *c = m->motion_owner;
   if (!c || !gh_actor_motion_bound_r406_ranged(c) || origin->model != m ||
       v->request_key != &c->pending_sound || origin->source_bank || origin->source_program != program ||
       origin->resource != c->b.resource || origin->resource_bytes != c->b.resource_bytes ||
       origin->sequence_offset != c->sequence_offset || origin->source_flags || origin->variations)
     return 0;
   const unsigned variant = m->root.bytes[0x2f7];
   if (heavy ? (variant != 6 && variant != 7) : variant != (program == 2 ? 9 : 6))
     return 0;
   const uint8_t frame = variant == 6 ? 22 : variant == 7 ? 24 : 80;
   const uint8_t index = heavy ? (variant == 6 ? 6 : 3) : 1;
   const uint8_t record[12] = {frame, 0, (uint8_t)program, (uint8_t)(program >> 8)};
   if (origin->record_index != index || memcmp(c->pending_sound.sequence_record, record, 12))
     return 0;
 } else if (!v->registered_finite_voice)
   return 0;
 /* Variant 6 layers CORE3F and CORE120 on the same frame, in
  * distinct SEQ records. Authenticate their mix and samples separately. */
 if (program == 0x3f)
   return w(p) == 0x3f0000u && w(p + 4) == 0x0114002bu && w(p + 8) == 0x25au && w(p + 12) == 0x230000u &&
          w(p + 16) == 0x640064u && w(p + 20) == 0x5a0040u && !w(p + 24) && w(p + 28) == 0xff0000u &&
          w(p + 32) == 4 && !w(p + 36) && w(p + 40) == 0xffffu && !w(p + 44) &&
          (!sample || (w(sample) == 0x1aab0u && w(sample + 4) == 22050 && w(sample + 8) == 0x5fc080ffu &&
                       !w(sample + 12)));
 return w(p) == (program << 16) && w(p + 4) == (heavy ? 0x01000092u : 0x01020001u) &&
        w(p + 8) == (heavy ? 0x264u : 0x26eu) && w(p + 12) == 0x230000u &&
        w(p + 16) == (heavy ? 0x780078u : 0x7f007fu) && w(p + 20) == 0x5a0040u && !w(p + 24) &&
        w(p + 28) == 0xff0000u && w(p + 32) == 0x60005u && !w(p + 36) && w(p + 40) == 0xffffu &&
        !w(p + 44) &&
        (!sample ||
         (w(sample) == (heavy ? 0x8d840u : 0x436f0u) && w(sample + 4) == (heavy ? 16000u : 18000u) &&
          w(sample + 8) == 0x5fc080ffu && !w(sample + 12)));
}
/* EM56 ordinary21A538 melee and234D30's row2BD8 issue the same
 * local4 (SES4/5/6) and fixed local6 descriptors as21FD50. Authenticate
 * their real C1 pairs at birth; deferred PCM keeps the captured source. */
static int em56_melee_voice_parameters(const gh_actor_motion *c)
{
  if (!c || !c->b.model || c->b.model->motion_owner != c)
    return 0;
  const gh_actor_motion_invocation *call = &c->original_call;
  if (call->work != c->b.work || call->resource_bytes != c->b.resource_bytes ||
      call->start_frame_bits != c->start_frame_bits || call->blend_frames != c->blend_frames ||
      call->flags != c->flags)
    return 0;
  if (gh_r806_melee_parameters(&c->b, c->motion.offset, c->sequence_offset, c->start_frame_bits,
                               c->blend_frames, c->flags))
    return 1;
  /* 2383D0 phase1/3/5 retains its phase0/2/4 start0/blend0
  * own C1. Both authored variants use local7; release adds local5/6. */
  if (gh_r406_ranged_binding(&c->b) && !c->start_frame_bits && !c->blend_frames) {
    const uint8_t *p = c->b.model->root.bytes, *r = c->b.resource;
    if ((w(p + 0x2f4) & 0xffffu) == 0x5a00u && p[0x2f7] <= 1 &&
        (p[0x2f6] == 1 || p[0x2f6] == 3 || p[0x2f6] == 5) && c->flags == 2u * p[0x17c3]) {
      const size_t row = (p[0x2f7] ? 0x2b24u : 0x2b40u) + 8u * ((p[0x2f6] - 1u) / 2u);
      if (row + 8 <= c->b.resource_bytes && c->motion.offset == w(r + row) &&
          c->sequence_offset == w(r + row + 4))
        return 1;
    }
  }
  if (!gh_r406_ranged_binding(&c->b) || c->b.resource_bytes < 0x2be4 || c->start_frame_bits ||
      c->blend_frames != 10)
    return 0;
  const uint8_t *p = c->b.model->root.bytes, *r = c->b.resource;
  return (w(p + 0x2f4) & 0xffffu) == 0x4b00u && p[0x2f6] <= 1 && !p[0x2f7] && c->flags == 2u * p[0x17c3] &&
         c->motion.offset == w(r + 0x2bd8) &&
         (c->sequence_offset == w(r + 0x2bdc) || c->sequence_offset == w(r + 0x2be0));
}
/* Shared local PCM records from the authentic EM56 melee/combo pairs. */
/* Original 22FAE0's EM56 clips retain the same finite PCM channel
 *lifetime as21FD50. Authenticate the actual row/candidate before SE data. */
static int em56_pair17_sound_parameters(const gh_actor_motion *c)
{
  if (!c || !gh_r406_ranged_binding(&c->b) || c->start_frame_bits || c->blend_frames != 3)
    return 0;
  const uint8_t *p = c->b.model->root.bytes;
  const size_t rows[] = {0x2a30, 0x2a3c, 0x2670};
  if ((w(p + 0x2f4) & 0xffffu) != 0x1700 || p[0x2f6] != 1 || p[0x2f7] > 1 || c->flags != 2u * p[0x17c3])
    return 0;
  for (unsigned i = 0; i < 3; i++) {
    const size_t row = rows[i], alt = i == 2 ? 4 : (w(p + 0x16d4) & 0x04000000u) ? 8 : 4;
    if (c->b.resource_bytes >= row + alt + 4 && c->motion.offset == w(c->b.resource + row) &&
        c->sequence_offset == w(c->b.resource + row + alt))
      return 1;
  }
  return 0;
}
static int em56_combo16_finite(const struct voice*v,const gh_sequence_sound_proof*origin,const uint8_t*sample)
{
 const gh_actor_model*m=v->model;const uint8_t*p=v->descriptor;
 /* R406 and R806 mount the same original EM56 resource. The existing
  * complete C1/literal, SES/sample and finite-generation checks below
  * authenticate each birth; issued PCM must survive the next action. */
 if (v->direct_request || v->part_index != -1 || !m || !m->work ||
     (m->work->room != 0x406 && m->work->room != 0x806) || !m->enemy_entry ||
     m->enemy_entry->request.dependency_kind != 0x256 || v->requested_bank != v->info.bank ||
     v->info.bank <= 0 ||
     ((v->requested_program == 4) ? (v->variants != 2 || v->info.program < 4 || v->info.program > 6)
                                  : (v->requested_program != v->info.program || v->variants)) ||
     w(p) != (((uint32_t)(uint16_t)v->info.program << 16) | (uint16_t)v->info.bank))
   return 0;
 if(origin){
  const gh_actor_motion*c=m->motion_owner;
  if (!c || !c->bound || !c->complete || !c->sequence_valid || !c->original_call.complete ||
      !c->original_call.release_previous || c->original_call.model != m ||
      c->original_call.resource != c->b.resource || c->original_call.motion_offset != c->motion.offset ||
      c->original_call.candidate_offset != c->sequence_offset ||
      (!gh_r806_combo16_parameters(&c->b, c->motion.offset, c->sequence_offset, c->start_frame_bits,
                                   c->blend_frames, c->flags) &&
       !em56_melee_voice_parameters(c) && !em56_pair17_sound_parameters(c) &&
       !(gh_em56_rear_parameters(&c->b, c->motion.offset, c->sequence_offset, c->start_frame_bits,
                                 c->blend_frames, c->flags) &&
         c->motion.offset == w(c->b.resource + 0x2b8c) &&
         ((origin->record_index == 4 && v->requested_program == 6) ||
          (origin->record_index == 5 && v->requested_program == 4)))) ||
      v->request_key != &c->pending_sound || origin->model != m || origin->resource != c->b.resource ||
      origin->resource_bytes != c->b.resource_bytes || origin->sequence_offset != c->sequence_offset ||
      origin->source_bank != 1 || origin->source_program != v->requested_program || origin->source_flags ||
      origin->variations)
    return 0;
  const uint8_t*q=c->b.resource+c->sequence_offset;const size_t off=h(q+12)+12u*origin->record_index;
  if(origin->record_index>=h(q+14)||c->sequence_offset+off+12>c->b.resource_bytes||memcmp(q+off,c->pending_sound.sequence_record,12))return 0;
 }else if(!v->registered_finite_voice)return 0;
 switch(v->info.program){
 case 4:return w(p+4)==0x22a0004u&&w(p+8)==0x250u&&w(p+12)==0x200000u&&w(p+16)==0x7f007fu&&w(p+20)==0x5a0040u&&w(p+24)==0xc8ff38u&&w(p+28)==0x60000u&&w(p+32)==0x10285u&&w(p+36)==0x400u&&w(p+40)==0xffffu&&w(p+44)==0x0u&&(!sample||(w(sample+0)==0x1950u&&w(sample+4)==0x2b11u&&w(sample+8)==0x5fcb80ffu&&w(sample+12)==0x0u));
 case 5:return w(p+4)==0x22a0005u&&w(p+8)==0x250u&&w(p+12)==0x200000u&&w(p+16)==0x7d007du&&w(p+20)==0x5a0040u&&w(p+24)==0xc8ff38u&&w(p+28)==0x60000u&&w(p+32)==0x10085u&&w(p+36)==0x400u&&w(p+40)==0xffffu&&w(p+44)==0x0u&&(!sample||(w(sample+0)==0x1dd0u&&w(sample+4)==0x2b11u&&w(sample+8)==0x5fcb80ffu&&w(sample+12)==0x0u));
 case 6:return w(p+4)==0x22a0006u&&w(p+8)==0x250u&&w(p+12)==0x200000u&&w(p+16)==0x7d007du&&w(p+20)==0x5a0040u&&w(p+24)==0xc8ff38u&&w(p+28)==0x60000u&&w(p+32)==0x10085u&&w(p+36)==0x400u&&w(p+40)==0xffffu&&w(p+44)==0x0u&&(!sample||(w(sample+0)==0x2490u&&w(sample+4)==0x2b11u&&w(sample+8)==0x5fcb80ffu&&w(sample+12)==0x0u));
 case 7:return w(p+4)==0x22a0007u&&w(p+8)==0x250u&&w(p+12)==0x200000u&&w(p+16)==0x7d007du&&w(p+20)==0x5a0040u&&w(p+24)==0xc8ff38u&&w(p+28)==0x60000u&&w(p+32)==0x10085u&&w(p+36)==0x400u&&w(p+40)==0xffffu&&w(p+44)==0x0u&&(!sample||(w(sample+0)==0x34d0u&&w(sample+4)==0x2b11u&&w(sample+8)==0x5fcb80ffu&&w(sample+12)==0x0u));
 case 30:return w(p+4)==0x21e0014u&&w(p+8)==0x250u&&w(p+12)==0x200000u&&w(p+16)==0x780078u&&w(p+20)==0x5a0040u&&w(p+24)==0x64ff38u&&w(p+28)==0x0u&&w(p+32)==0x10005u&&w(p+36)==0x400u&&w(p+40)==0xffffu&&w(p+44)==0x0u&&(!sample||(w(sample+0)==0x4590u&&w(sample+4)==0x5622u&&w(sample+8)==0x5fcb80ffu&&w(sample+12)==0x0u));
 case 32:return w(p+4)==0x21e0015u&&w(p+8)==0x250u&&w(p+12)==0x200000u&&w(p+16)==0x780078u&&w(p+20)==0x5a0040u&&w(p+24)==0x64ff38u&&w(p+28)==0x0u&&w(p+32)==0x10005u&&w(p+36)==0x400u&&w(p+40)==0xffffu&&w(p+44)==0x0u&&(!sample||(w(sample+0)==0x12510u&&w(sample+4)==0x5622u&&w(sample+8)==0x5fcb80ffu&&w(sample+12)==0x0u));
 case 33:return w(p+4)==0x21e0016u&&w(p+8)==0x250u&&w(p+12)==0x200000u&&w(p+16)==0x780078u&&w(p+20)==0x5a0040u&&w(p+24)==0x64ff38u&&w(p+28)==0x0u&&w(p+32)==0x10005u&&w(p+36)==0x400u&&w(p+40)==0xffffu&&w(p+44)==0x0u&&(!sample||(w(sample+0)==0x2ad20u&&w(sample+4)==0x5622u&&w(sample+8)==0x5fcb80ffu&&w(sample+12)==0x0u));
 case 37:
   return w(p + 4) == 0x21e0018u && w(p + 8) == 0x250u && w(p + 12) == 0x200000u &&
          w(p + 16) == 0x780078u && w(p + 20) == 0x5a0040u && w(p + 24) == 0x64ff38u && w(p + 28) == 0x0u &&
          w(p + 32) == 0x10005u && w(p + 36) == 0x400u && w(p + 40) == 0xffffu && w(p + 44) == 0x0u &&
          (!sample || (w(sample + 0) == 0x2f320u && w(sample + 4) == 0x5622u &&
                       w(sample + 8) == 0x5fcb80ffu && w(sample + 12) == 0x0u));
 default:return 0;
 }
}
static int r801_aaab_core_parameters(const struct voice*v,const uint8_t*sample)
{
 const unsigned tag=v->registered_r801_aaab_core;const uint8_t*p=v->descriptor;
 if((tag!=1&&tag!=2)||v->direct_request||v->part_index!=16||v->requested_bank||v->info.bank||v->variants||
   v->requested_program!=(tag==1?245:180)||v->info.program!=v->requested_program)return 0;
 static const uint32_t rows[2][12]={
  {0x00f50000,0x04060077,0x50,0x210000,0x6e006e,0x5a0040,0xff00,0xff0000,5,0x300,0xffff,0},
  {0x00b40000,0x0420006c,0x25a,0x200000,0x640064,0x5a0040,0x80ff80,0x10000,0x60005,0x301,0xffff,0}};
 for(unsigned i=0;i<12;i++)if(w(p+4*i)!=rows[tag-1][i])return 0;
 return !sample||(w(sample)==(tag==1?0x20540u:0xe6d0u)&&w(sample+4)==(tag==1?20000u:16000u)&&w(sample+8)==0x5fc080ffu&&!w(sample+12));
}
static int r801_aaab_local20_parameters(const struct voice*v,const uint8_t*sample)
{
 const uint8_t*p=v->descriptor;const int second=v->info.program==21;
 if(v->registered_r801_wait!=13||v->direct_request||v->part_index!=16||v->requested_bank<1||
   v->info.bank!=v->requested_bank||v->requested_program!=20||v->variants!=1||(!second&&v->info.program!=20)||
   w(p)!=(((uint32_t)(uint16_t)v->info.program<<16)|(uint16_t)v->info.bank)||w(p+4)!=(second?0x022d000eu:0x022d000du)||
   w(p+8)!=0x264||w(p+12)!=0x210000||w(p+16)!=0x730073||w(p+20)!=0x5a0040||w(p+24)!=0x64ff9c||
   w(p+28)!=0xff0000||w(p+32)!=(second?0x45u:0x145u)||w(p+36)!=0x400||w(p+40)!=0xffff||w(p+44))return 0;
 return !sample||(w(sample)==(second?0x3bf0u:0u)&&w(sample+4)==16000&&w(sample+8)==0x5fcb80ffu&&!w(sample+12));
}
#include "se_voice_r400_recovery.inc"
/* 237E90's actual1550/1554 local cues. Keep raw age-one duplicate
 * semantics and selected SES4..6 variants, with the real SYS PCM entry. */
#include "game_actor_motion_r203_shield48.h"
#include "se_voice_r803_shield_owner.inc"
static int r203_shield_action_voice(const struct voice*v,const gh_sequence_sound_proof*o,const uint8_t*sample)
{
 if(v->direct_request||v->part_index!=-1||!v->model||v->info.bank<1||v->requested_bank!=v->info.bank||
    !v->model->motion_owner||(!gh_actor_motion_r203_em1c_binding(&v->model->motion_owner->b)&&!r803_shield_voice_owner(v->model)))return 0;
 const unsigned selected=(uint16_t)v->info.program,base=(uint16_t)v->requested_program;
 const int variation=base==4&&selected>=4&&selected<=6&&v->variants==2;
 const int fixed=base==6&&selected==6&&!v->variants,shake=base==0x25&&selected==0x25&&!v->variants;
 if(!variation&&!fixed&&!shake)return 0;
 const uint8_t*d=v->descriptor;
 if(w(d)!=((selected<<16)|(uint16_t)v->info.bank)||w(d+4)!=(shake?0x04210013u:0x022a0000u+selected)||
    w(d+8)!=(shake?0x246u:0x250u)||w(d+12)!=0x200000u||w(d+16)!=(shake?0x005a005au:0x007f007fu)||
    w(d+20)!=0x005a0040u||w(d+24)!=(shake?0x0100ff00u:0x00c8ff38u)||w(d+28)!=(shake?0x00010000u:0x00060000u)||
    w(d+32)!=(shake?0x00010005u:selected==4?0x00010285u:0x00010085u)||
    w(d+36)!=(shake?0x300u:0x400u)||w(d+40)!=0xffffu||w(d+44))return 0;
 if(sample){static const uint32_t offsets[]={0x67a0,0x7760,0x8280};
  if(w(sample)!=(shake?0x1e610u:offsets[selected-4])||w(sample+4)!=(shake?16000u:11025u)||
     w(sample+8)!=0x5fcb80ffu||w(sample+12))return 0;}
 if(v->registered_finite_voice)return 1;
 const gh_actor_motion*m=v->model->motion_owner;const uint8_t*p=v->model->root.bytes,*r=m->b.resource;
 if (!o || o->model != v->model || o->source_bank != 1 || o->bank != 1 || o->source_program != base ||
     o->program != (int16_t)base || o->source_flags || o->variations ||
     v->request_key != &m->pending_sound || o->resource != r || o->resource_bytes != m->b.resource_bytes ||
     o->sequence_offset != m->sequence_offset)
   return 0;
 const unsigned frame = h(m->pending_sound.sequence_record);
 /*4398E0 ->232010: R803 shield reverse1200, both heat SEQs
  *begin with the actual frame5 local6. This is blend3, not15/48's10. */
 if (w(p + 0x2f4) == 0x14400u && r803_shield_voice_owner(v->model)) {
   const uint8_t *record = m->pending_sound.sequence_record;
   return fixed && m->blend_frames == 3 && p[0x17c3] <= 1 && m->flags == 2u * p[0x17c3] &&
          gh_actor_motion_matches_enemy_call(v->model->enemy_entry, m, 2, 1, 0) &&
          m->b.resource_bytes >= 0x120c && m->motion.offset == w(r + 0x1200) &&
          (m->sequence_offset == w(r + 0x1204) || m->sequence_offset == w(r + 0x1208)) &&
          o->record_index == 0 && frame == 5 && h(record + 2) == 6 && !w(record + 4) && w(record + 8) == 1;
 }
 /*232648 selects1134 or1158. Both original/heat SEQs request
  *local4 with its authored4..6 MT variants; reuse the same SES/PCM. */
 if (w(p + 0x2f4) == 0x14500u && r803_shield_voice_owner(v->model)) {
   const unsigned row = r803_shield_voice_pair(m, 0x14500);
   return variation && o->record_index == 0 &&
          ((row == 0x1134 && frame == 10) || (row == 0x1158 && frame == 6));
 }
 if (w(p + 0x2f4) == 0x11500u) {
   const unsigned row = r803_shield_voice_owner(v->model)?r803_shield_voice_pair(m,0x11500):gh_r203_shield15_pair(m), i = o->record_index;
   return variation &&
          ((row == 0x114c && i == 0 && frame == 12) || (row == 0x1158 && i == 0 && frame == 6) ||
           (row == 0x1164 && ((i == 0 && frame == 14) || (i == 1 && frame == 30))));
 }
 if (w(p + 0x2f4) == 0x14800u) {
   const unsigned row = r803_shield_voice_owner(v->model)?r803_shield_voice_pair(m,0x14800):gh_r203_shield48_pair(m), i = o->record_index;
   if (row == 0x1188)
     return variation ? (i == 0 && frame == 9) : fixed ? (i == 3 && frame == 24) : (i == 1 && frame == 25);
   if (row == 0x11a8)
     return variation ? (i == 2 && frame == (m->sequence_offset == w(r + 0x11b0) ? 12u : 13u))
            : shake   ? (i == 0 && frame == 16)
                      : 0;
   if (row == 0x1194)
     return variation ? (i == 5 && frame == 22)
            : fixed   ? (i == 3 && frame == 4)
                      : ((i == 0 && frame == 20) || (i == 1 && frame == 24) || (i == 2 && frame == 28));
   return 0;
 }
 if (w(p + 0x2f4) == 0x11600u) {
   const int row = r803_shield_voice_owner(v->model)?(int)r803_shield_voice_pair(m,0x11600):gh_r203_shield_combo_pair(m);
   if (!row)
     return 0;
   const unsigned i = o->record_index;
   if (row == 0x117c)
     return variation ? ((i == 4 && frame == 6) || (i == 13 && frame == 19) || (i == 14 && frame == 33))
            : fixed   ? (i == 15 && frame == 49)
                      : ((i == 5 && frame == 11) || (i == 6 && frame == 22) || (i == 7 && frame == 36) ||
                         (i == 8 && frame == 51));
   return row == 0x1140 &&
          (variation ? ((i == 8 && frame == 12) || (i == 9 && frame == 25) || (i == 10 && frame == 38))
           : fixed   ? (i == 11 && frame == 50)
                     : 0);
 }
 if (w(p + 0x2f4) != 0x15700u || !gh_actor_motion_matches_enemy_call(v->model->enemy_entry, m, 0, 1, 0) ||
     m->blend_frames || m->motion.offset != w(r + 0x1550) || m->sequence_offset != w(r + 0x1554))
   return 0;
 return variation?(o->record_index==0&&frame==3):fixed?(o->record_index==5&&frame==24):
    ((o->record_index==1&&frame==12)||(o->record_index==2&&frame==34));
}

#include "se_voice_r203_em08_wait.inc"
#include "se_voice_r203_partner_air.inc"
#include "game_enemy_r203_shield_wait.h"
static int r203_shield_wait_voice(const struct voice*v,const gh_sequence_sound_proof*o,const uint8_t*sample)
{
 const gh_actor_model*m=v->model;const gh_actor_motion*c=m?m->motion_owner:NULL;
 if(!c||!v->source_owner||v->part_index!=-1||v->requested_bank<1||v->requested_bank!=v->info.bank||
    v->info.program!=v->requested_program||v->variants||!gh_actor_motion_r203_em1c_binding(&c->b))return 0;
 const unsigned program=(uint16_t)v->info.program;const int direct=v->direct_request;
 if(direct?(program!=10&&program!=11):program!=16)return 0;
 const uint8_t*d=v->descriptor;const unsigned slot=program==16?14:program;
 if(w(d)!=((program<<16)|(uint16_t)v->info.bank)||w(d+4)!=0x022b0000u+slot||w(d+8)!=0x255u||
    w(d+12)!=0x00200000u||w(d+16)!=(program==10?0x00730073u:0x00780078u)||w(d+20)!=0x005a0040u||
    w(d+24)!=0x0064ff38u||w(d+28)!=0x00080000u||w(d+32)!=0x00010085u||
    w(d+36)!=(program==16?0x401u:0x400u)||w(d+40)!=0xffffu||w(d+44))return 0;
 if(sample&&(w(sample)!=(program==10?0x15e60u:program==11?0x18d60u:0x1ad80u)||
    w(sample+4)!=11025u||w(sample+8)!=0x5fcb80ffu||w(sample+12)))return 0;
 if(v->registered_finite_voice)return 1;
 if(direct)return !o&&gh_enemy_r203_shield_recovery_sound_request(m,(const gh_motion_sound_request*)v->request_key);
 const uint8_t*p=m->root.bytes,*r=c->b.resource;
 return o&&o->model==m&&o->source_bank==1&&o->bank==1&&o->source_program==16&&o->program==16&&
    !o->source_flags&&!o->variations&&v->request_key==&c->pending_sound&&o->resource==r&&o->resource_bytes==c->b.resource_bytes&&
    o->sequence_offset==c->sequence_offset&&!o->record_index&&h(c->pending_sound.sequence_record)==9&&
    (h(p+0x2f4)==0x6b00||h(p+0x2f4)==0x6c00)&&p[0x2f6]==1&&!p[0x2f7]&&
    gh_actor_motion_matches_enemy_call(m->enemy_entry,c,2,1,0)&&c->blend_frames==10&&c->flags==2u*p[0x17c3]&&
    c->motion.offset==w(r+0x13f0)&&c->sequence_offset==w(r+0x13f4);
}

/* EM48 program zero and its single alternate share a pitch range. */
static int r400_square_voice(const struct voice *v, const gh_sequence_sound_proof *origin,
                             const uint8_t *sample)
{
  const gh_actor_model *m = v->model;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (origin || !e || !m->work || m->work->room != 0x400 || e->request.object_kind != 0x210 ||
      e->request.entry_number || e->request.dependency_kind != 0x248 ||
      e->initialize.model.occurrence != 1 || m != &e->initialize.model.model ||
      !gh_enemy_entry_model_has_registered_resource(m) || !v->direct_request || !v->source_owner ||
      v->part_index != -1 || v->variants != 1 || v->requested_program || v->requested_bank <= 0 ||
      v->requested_bank != v->info.bank ||
      (!v->registered_finite_voice &&
       !gh_enemy_r400_square_sound_request(m, (const gh_motion_sound_request *)v->request_key)))
    return 0;
  const unsigned selected = (uint16_t)v->info.program;
  const uint8_t *p = v->descriptor;
  static const uint32_t offsets[] = {0x4590, 0x4f40};
  if (selected >= 2 || w(p) != ((selected << 16) | (uint16_t)v->info.bank) ||
      w(p + 4) != 0x02280000u + selected || w(p + 8) != 0x255 || w(p + 12) != 0x00200000u ||
      w(p + 16) != 0x007f007fu || w(p + 20) != 0x005a0040u || w(p + 24) != 0x00c8ff38u ||
      w(p + 28) != 0x10000 || w(p + 32) != (selected ? 0x10045u : 0x10145u) || w(p + 36) != 0x400u ||
      w(p + 40) != 0xffffu || w(p + 44))
    return 0;
  return !sample || (w(sample) == offsets[selected] && w(sample + 4) == 11025u &&
                     w(sample + 8) == 0x5fcb80ffu && !w(sample + 12));
}

/* EM48 strikes and both grab distances share local 4. The near grab
 * places another cue between local 6 and local 4, the far grab does not. */
static int r400_strike_voice(const struct voice *v, const gh_sequence_sound_proof *origin,
                             const uint8_t *sample)
{
  const gh_actor_model *m = v->model;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !m->work || m->work->room != 0x400 || m != &e->initialize.model.model ||
      !gh_enemy_stage4_is_cem00_entry(&e->request, 0x400) || e->request.object_kind != 0x210 ||
      e->initialize.model.occurrence != 1 || !gh_enemy_entry_model_has_registered_resource(m) ||
      m->root.bytes != e->object.view.bytes || m->root.size < 0x186c || v->direct_request ||
      !v->source_owner || v->part_index != -1 || v->requested_bank <= 0 ||
      v->requested_bank != v->info.bank)
    return 0;
  const int grab = v->requested_program == 6;
  if (grab ? (v->variants || v->info.program != 6)
           : (v->requested_program != 4 || v->variants != 1 || v->info.program < 4 || v->info.program > 5))
    return 0;
  const uint8_t *p = m->root.bytes;
  int32_t key = 0;
  unsigned model;
  if (!gh_enemy_r400_em10_model(&e->request, w(p + 0x564), &model) ||
      model != e->initialize.model.occurrence || !e->b.banks ||
      gh_enemy_se_normalize_002cb3a8(e->b.banks, (int32_t)w(p + 0x564), &key) || key != 0x248 ||
      h(p + 0x640) != e->request.entry_number || p[0x1650] || p[0x1651] != e->request.entry_number ||
      w(p + 0x1644) != e->request.flags || w(p + 0x1648) != e->request.dependency_kind ||
      w(p + 0x164c) != e->request.dependency_flags)
    return 0;
  if (origin) {
    const gh_actor_motion *c = m->motion_owner;
    const gh_object_view *r = &e->resource;
    if (!c || !c->bound || !c->complete || !c->sequence_valid || c->b.model != m ||
        c->b.resource != r->bytes || c->b.resource_bytes != r->file_extent || r->file_extent < 0x1170 ||
        c->motion.bytes != r->bytes || p[0x17c3] > 1 ||
        c->flags != 2u * p[0x17c3] || !gh_actor_motion_matches_enemy_call(e, c, 2, 1, 0) ||
        v->request_key != &c->pending_sound || origin->model != m || origin->resource != r->bytes ||
        origin->sequence_offset != c->sequence_offset || origin->source_bank != 1 ||
        origin->source_program != v->requested_program || origin->source_flags || origin->variations ||
        origin->record_index > 2)
      return 0;
    const unsigned rows[] = {0x1134, 0x114c, 0x1158, 0x1164, 0x1460, 0x1494};
    const uint8_t frames[] = {10, 12, 6, 14, 25, 2};
    unsigned frame = 0;
    for (unsigned i = 0; i < 6; i++) {
      size_t row = rows[i];
      /* 2326A0 reuses just 1134 and 1158 from the normal melee set. */
      const int wide = w(p + 0x2f4) == 0x14500u && (row == 0x1134 || row == 0x1158);
      if (r->file_extent < row + 12 || (!wide && w(p + 0x2f4) != (i < 4    ? 0x11500u
                                                                  : i == 4 ? 0x14b00u
                                                                           : 0x1014b00u)))
        continue;
      if (c->motion.offset != w(r->bytes + row) ||
          (c->sequence_offset != w(r->bytes + row + 4) && c->sequence_offset != w(r->bytes + row + 8)))
        continue;
      if (grab)
        frame = i >= 4 && !origin->record_index ? (i == 4 ? 1 : 21) : 0;
      else if (i >= 4)
        frame = origin->record_index == (i == 4 ? 2u : 1u) ? frames[i] : 0;
      else
        frame = !origin->record_index ? frames[i] : i == 3 && origin->record_index == 1 ? 30 : 0;
    }
    if (!frame || memcmp(c->pending_sound.sequence_record,
                         (const uint8_t[]){(uint8_t)frame, 0, (uint8_t)v->requested_program, 0, 0, 0, 0, 0,
                                           1, 0, 0, 0},
                         12))
      return 0;
  } else if (!v->registered_finite_voice)
    return 0;
  const uint8_t *desc = v->descriptor;
  const unsigned id = v->info.program - 4;
  static const uint32_t offsets[] = {0x2560, 0x3070, 0x38c0};
  if (w(desc) != (((4u + id) << 16) | (uint16_t)v->info.bank) || w(desc + 4) != 0x022a0003u + id ||
      w(desc + 8) != 0x250 || w(desc + 12) != 0x00200000u || w(desc + 16) != 0x007f007fu ||
      w(desc + 20) != 0x005a0040u || w(desc + 24) != 0x00c8ff38u || w(desc + 28) != 0x60000u ||
      w(desc + 32) != (id ? 0x10085u : 0x10185u) || w(desc + 36) != 0x400u || w(desc + 40) != 0xffffu ||
      w(desc + 44))
    return 0;
  return !sample || (w(sample) == offsets[id] && w(sample + 4) == 11025u && w(sample + 8) == 0x5fcb80ffu &&
                     !w(sample + 12));
}
#include "se_voice_r701_arrival.inc"
#include "se_voice_r402_md0.inc"
#include "se_voice_r402_recovery.inc"
#include "se_voice_r204_recovery.inc"
#include "se_voice_r603_recovery.inc"
#include "se_voice_partner_attack.inc"
#include "se_voice_r506_turn.inc"
#include "se_voice_r702_md2_turn17.inc"
#include "se_voice_mixed_melee.inc"
#include "se_voice_r704_30.inc"
#include "se_voice_r803_em1c_grab.inc"
#include "se_voice_r506_family.inc"
#include "se_voice_r803_em44_melee.inc"
#include "game_actor_motion_late19_recoil.h"
#include "game_actor_motion_r702_take19_wall.h"
/* A captured wall sound owns its immutable actor/resource receipt, not
 *the later0401 phase, HP, weapon or C1. Marked actors retain the same
 *registered object until their normal voice/effect quiescence. */
static int r102_wall_sequence_live(const struct voice *v)
{
  const gh_actor_model *m = v->model;
  if (!v->sequence_r102_wall || !v->source_owner || v->part_index != -1 || !v->finite_source_known ||
      !v->r102_wall_handle || !m || !m->enemy_entry || !m->work || m->work->room != 0x102)
    return 0;
  const gh_enemy_entry *e = m->enemy_entry;
  return m == &e->initialize.model.model && e->handle == v->r102_wall_handle && e->b.work == m->work &&
         e->request.object_kind == 0x202 && e->request.dependency_kind == 0x200 &&
         !e->request.dependency_flags && !e->initialize.model.occurrence &&
         (gh_enemy_entry_model_has_registered_resource(m) || gh_enemy_entry_model_has_marked_resource(m)) &&
         e->resource.bytes == v->sequence_resource && e->resource.file_extent == 4681920u &&
         same_finite_source(&e->resource.source, &v->finite_source);
}
static int late_wall_sequence_live(const struct voice *v)
{
  const gh_actor_model *m = v->model;
  return m && m->enemy_entry && m == &m->enemy_entry->initialize.model.model &&
         gh_enemy_entry_model_has_registered_resource(m) &&
         v->sequence_resource == m->enemy_entry->resource.bytes &&
         (gh_em1f_recoil_effect_resource(m) ||
          (m->motion_owner && gh_r804_entry_binding(&m->motion_owner->b)) ||
          (m->motion_owner && gh_r702_19_wall_scope(&m->motion_owner->b) &&
           (!v->registered_finite_voice ||
            (v->finite_source_known &&
             same_finite_source(&m->enemy_entry->resource.source, &v->finite_source)))));
}
#include "se_voice_r804_entry.inc"
#include "se_voice_r805_attack.inc"
#include "se_voice_r501_em17_attack.inc"
#include "se_voice_r501_em17_wait.inc"
#include "game_actor_motion_r701_em26_pair.h"
#include "game_actor_motion_r700_em0f64.h"
/* The original1054/1058 hold issues local4@4, then CORE83@7.
 * Only the captured pending callback with the complete release0 C1
 * can authorize these existing PCM profiles and finite sample receipt. */
static int r101_em0f64_sequence_voice(const struct voice *v)
{
  /* A completed first literal publishes this voice's immutable epoch.
  * Pitch preparation cannot require the next live pending SEQ record. */
  if (v->registered_r101_em0f64) {
    const gh_actor_model *owner = v->model;
    gh_object_source_witness current;
    int32_t bank = -1;
    if (!owner || !owner->enemy_entry || !owner->work || owner->work->room != 0x101 ||
        !v->finite_source_known || v->direct_request || !v->source_owner || v->part_index != -1 ||
        !finite_resource_source(owner, v->finite_resource, v->finite_resource_bytes, &current) ||
        !same_finite_source(&v->finite_source, &current) ||
        owner->enemy_entry->request.dependency_kind != 0x20f ||
        owner->enemy_entry->request.appearance != 6 ||
        !gh_enemy202_is_r101_em0f_stamp(owner->enemy_entry->request.entry_number))
      return 0;
    return v->requested_program == 4
               ? (!gh_enemy_se_resolve_002cb418(owner->enemy_entry->b.banks, 0x20f, &bank) &&
                  v->requested_bank == bank)
               : (!v->requested_bank && v->requested_program == 0x83);
  }
  const gh_actor_model *m = v->model;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  gh_sequence_sound_proof o = {0};
  if (!e || !t || !m->work || m->work->room != 0x101 || v->direct_request || !v->source_owner ||
      v->part_index != -1 || v->request_key != &t->pending_sound || !gh_r700_em0f64_lender(e, m->work) ||
      gh_r702_word(m->root.bytes + 0x2f4) != 0x16400u || !t->bound || !t->complete || !t->sequence_valid ||
      t->blend_frames || t->start_frame_bits || t->flags ||
      !gh_actor_motion_matches_enemy_call(e, t, 0, 0, 0) ||
      !gh_r702_pair(&t->b, t->motion.offset, t->sequence_offset, 0x1054) ||
      !gh_actor_motion_sequence_sound_proof((const gh_motion_sound_request *)v->request_key, &o) ||
      o.model != m || o.resource != e->resource.bytes || o.resource_bytes != e->resource.file_extent ||
      o.sequence_offset != t->sequence_offset || o.source_flags || o.variations)
    return 0;
  static const uint8_t literal[2][12] = {{4, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0},
                                         {7, 0, 0x83, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
  if (o.record_index > 1 || o.sequence_offset > o.resource_bytes ||
      o.resource_bytes - o.sequence_offset < 0x38)
    return 0;
  const uint8_t *seq = o.resource + o.sequence_offset;
  if (h(seq + 12) != 0x20 || h(seq + 14) != 2 || memcmp(seq + 0x20, literal, sizeof(literal)) ||
      memcmp(t->pending_sound.sequence_record, literal[o.record_index], 12))
    return 0;
  int32_t bank = -1;
  return !o.record_index
             ? (o.source_bank == 1 && o.source_program == 4 && o.bank == 1 && o.program == 4 &&
                v->requested_program == 4 && !gh_enemy_se_resolve_002cb418(e->b.banks, 0x20f, &bank) &&
                v->requested_bank == bank)
             : (!o.source_bank && o.source_program == 0x83 && !o.bank && o.program == 0x83 &&
                !v->requested_bank && v->requested_program == 0x83);
}

#include "se_voice_r701_em26_attack.inc"
#include "se_voice_r605_attack.inc"
#include "se_voice_r600_em01_full_attack.inc"
#include "se_voice_r805_entry.inc"
#include "se_voice_r804_melee.inc"
#include "se_voice_r804_attack17_core11c.inc"
#include "se_voice_r804_hold56.inc"
#include "se_voice_r804_locomotion.inc"
#include "se_voice_r702_arrival.inc"
#include "se_voice_r702_ordinary.inc"
#include "se_voice_r702_md2_melee.inc"
#include "se_voice_r700_em24_0d.inc"
#include "se_voice_r702_em24_melee.inc"
#include "se_voice_r702_em09_wait.inc"
#include "se_voice_r702_em24_wait.inc"
#include "se_voice_r702_em25_melee.inc"
#include "se_voice_r702_em01_family.inc"
#include "se_voice_r803_em2c_grab.inc"
#include "se_voice_r803_em2c_melee.inc"
#include "se_voice_r803_recovery.inc"
#include "se_voice_r803_surviving_front.inc"
#include "game_enemy_recovery_rows.h"
#include "se_voice_r802_recovery.inc"
#include "se_voice_r607_recovery.inc"
#include "se_voice_r607_jump75.inc"
#include "se_voice_r703_em1f_melee.inc"
#include "se_voice_r703_recovery.inc"
#include "game_actor_motion_r205_carrier_amplified.h"
#include "se_voice_r205_carrier_small.inc"
#include "se_voice_r205_carrier_death.inc"
#include "se_voice_r205_carrier_recovery.inc"
#include "se_voice_r205_em1a_grab.inc"
#include "se_voice_r203_em08_reverse44.inc"
#include "se_voice_r205_carrier_attack.inc"
#include "se_voice_r205_em01_wait.inc"
#include "se_voice_r205_em1a_shield_square.inc"
#include "se_voice_r205_em1a_melee.inc"
#include "se_voice_r201_guard_recovery.inc"
#include "se_voice_r201_guard_md1_attack.inc"
#include "se_voice_r201_small_hurt.inc"
#include "se_voice_r201_wave_grab.inc"
#include "se_voice_r201_operator_recovery.inc"
/* The pending command is a copy. Verify it against both the live SEQ row
 * and the expected literal, including across retries. */
static int literal_pending_sound_row_at(const gh_actor_motion *m, size_t offset, unsigned count, unsigned index,
                                     const uint32_t expected[3])
{
  if (!m || !m->b.resource || index >= count || m->pending_sound.sequence_owner != m ||
      m->pending_sound.sequence_record_index != index || m->sequence_offset > m->b.resource_bytes)
    return 0;
  const size_t available = m->b.resource_bytes - m->sequence_offset;
  if (offset < 0x20 || available < offset || count > (available - offset) / 12)
    return 0;
  const uint8_t *seq = m->b.resource + m->sequence_offset;
  const uint8_t *row = seq + offset + 12 * index;
  return !memcmp(seq, "SEQ", 4) && seq[0x1a] == 1 && h(seq + 0xc) == offset && h(seq + 0xe) == count &&
         !memcmp(m->pending_sound.sequence_record, row, 12) && !memcmp(row, expected, 12);
}
static int literal_pending_sound_row(const gh_actor_motion *m, unsigned count, unsigned index,
                                     const uint32_t expected[3])
{
  return literal_pending_sound_row_at(m, 0x20, count, index, expected);
}
#include "se_voice_r303_em78_wait.inc"
#include "se_voice_r303_em78_death.inc"
#include "se_voice_r300_md23_wait.inc"
#include "se_voice_r304_guard20_entry.inc"
#include "se_voice_r300_md23_death.inc"
#include "se_voice_r300_carrier_jump_death.inc"
#include "se_voice_r300_carrier_attack.inc"
#include "se_voice_r300_md1_wait.inc"
#include "se_voice_r301_cannon_wait.inc"
#include "se_voice_r301_cannon_attack.inc"
#include "se_voice_r301_cannon_turn.inc"
#include "se_voice_r301_cannon_step.inc"
#include "se_voice_r301_cannon_grab.inc"
#include "se_voice_r301_armed_move.inc"
#include "se_voice_r301_em0c_step.inc"
#include "se_voice_r301_em0c_attack.inc"
#include "se_voice_r301_em0c_grab.inc"
#include "se_voice_r301_em0c_wait.inc"
#include "se_voice_r301_em0c_reverse44.inc"
#include "se_voice_r300_md3_attack.inc"
#include "se_voice_r300_245_melee.inc"
/* EM60 original30BC/30C0: five literal records; positive bank is the
 * owner's resolved local SES, including CORE-AA ->local10. */
#include "se_voice_em60_charge1a.inc"
static int em60_heavy22_voice_birth(const struct voice *v, const gh_sequence_sound_proof *o)
{
  if(em60_charge1a_voice_birth(v,o,1))return 1;
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!o || !m || !gh_em60_heavy22_bound(m) || !v->source_owner || v->direct_request ||
      v->part_index != -1 || v->requested_bank < 1 || v->requested_bank != v->info.bank || v->variants ||
      v->info.program != v->requested_program || model->root.bytes[0x2f6] != 1 ||
      w(model->root.bytes + 0x2f4) != 0x12200u || o->model != model || o->resource != m->b.resource ||
      o->resource_bytes != m->b.resource_bytes || o->sequence_offset != m->sequence_offset ||
      o->record_index >= 5 || o->variations || o->source_flags || v->request_key != &m->pending_sound)
    return 0;
  static const uint32_t records[5][3] = {
      {0x0006000a, 0, 1}, {0x00aa0017, 0, 0}, {0x00aa0072, 0, 0}, {0x0034001c, 0, 1}, {0x0040001c, 0, 1}};
  const unsigned i = o->record_index;
  return literal_pending_sound_row(m,5,i,records[i]) &&
         o->program == (i == 0   ? 6
                        : i <= 2 ? 10
                        : i == 3 ? 0x34
                                 : 0x40) &&
         o->source_bank == (i == 1 || i == 2 ? 0u : 1u) &&
         o->source_program == (i == 1 || i == 2 ? 0xaau : o->program);
}
static int em60_heavy22_pcm(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  if ((!v->registered_em60_heavy22 && !em60_heavy22_voice_birth(v, o)) || v->requested_bank < 1 ||
      v->requested_bank != v->info.bank || v->direct_request || v->part_index != -1 || v->variants ||
      v->requested_program != v->info.program)
    return 0;
  static const struct {
    unsigned program, slot, offset, rate, adsr;
    uint64_t hash;
  } rows[] = {
      {6, 6, 0x50340, 16000, 0x5fcb80ff, UINT64_C(0x6c1d90108bec94ec)},
      {10, 10, 0x69f10, 16000, 0x5fcb80ff, UINT64_C(0xaff3a72b1243b1cd)},
      {52, 35, 0x21b30, 16000, 0x5fcb80ff, UINT64_C(0xacfb26809021476a)},
  };
  const uint8_t *d = v->descriptor;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ d[i]) * UINT64_C(1099511628211);
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
    if ((unsigned)v->info.program == rows[i].program)
      return w(d) == ((uint32_t)v->info.program << 16 | (uint16_t)v->info.bank) && hash == rows[i].hash &&
             (!sample || (w(sample) == rows[i].offset && w(sample + 4) == rows[i].rate &&
                          w(sample + 8) == rows[i].adsr && !w(sample + 12)));
  return 0;
}
#include "se_voice_r504_em60_melee15.inc"
#include "se_voice_r504_em60_ranged23.inc"
#include "game_actor_motion_r303_em78_attack.h"
#include "se_voice_r303_em78_attack.inc"
/*213A94 invokes2:64 on the registered3B7 carrier before4F4 C1.
 * Capture the actual direct request, then retain its immutable PCM proof.*/
#include "se_voice_r204_3b7_death.inc"
#include "se_voice_r204_3b7_armed.inc"
#include "se_voice_r301_em0c_jump.inc"
#include "se_voice_r500_em0e_turn.inc"
#include "se_voice_r500_1a_throw.inc"
#include "se_voice_r301_devil222_attack.inc"
#include "se_voice_r302_signal8f.inc"
#include "se_voice_r302_reinforcement_jump.inc"
#include "se_voice_r302_reinforcement_move.inc"
#include "se_voice_r403_em06_jump.inc"
#include "se_voice_r403_em06_follow.inc"
#include "se_voice_r204_unarmed_md0_attack.inc"
#include "se_voice_r204_far_exchange_attack.inc"
#include "se_voice_r600_outer.inc"
static int r204_3b7_room_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                               const uint8_t *sample)
{
  if (!v->registered_r204_3b7_room_cue || o || !v->source_owner || !v->direct_request ||
      v->part_index != -1 || v->requested_bank != 2 || v->info.bank != 2 || v->requested_program != 0x64 ||
      v->info.program != 0x64 || v->variants)
    return 0;
  static const uint32_t descriptor[12] = {0x00640002, 0x0217000d, 0x255,   0x100000, 0x780078, 0x5a0040,
                                          0,          0x50000,    0x60004, 0x401,    0xffff,   0};
  static const uint32_t pcm[4] = {0x193c0, 11025, 0x5fc080ff, 0};
  return !memcmp(v->descriptor, descriptor, 48) && (!sample || !memcmp(sample, pcm, 16));
}
/* R2043B7's real104 fall has local6 at18 and CORE8E at22.
 * The10C landing authors CORE-AE->disabled local14: preserve that
 * original disabled return rather than substituting another foot cue. */
static int r204_3b7_jump75_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                 const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !model->work || model->work->room != 0x204 ||
      !gh_enemy205_is_r204_entry(&e->request, 0x204) || e->request.dependency_kind != 0x200 ||
      e->initialize.model.occurrence || e->resource.kind != 0x205 || !e->resource.file_extent_known ||
      e->resource.file_extent != 5064320u || !gh_enemy_entry_model_has_registered_resource(model) ||
      model->root.bytes != e->object.view.bytes || !v->source_owner || v->direct_request ||
      v->part_index != -1)
    return 0;
  const int core = !v->requested_bank && v->requested_program == 0x8e && v->info.bank == 0 &&
                   v->info.program == 0x8e && !v->variants;
  const int local = v->requested_bank > 0 && v->requested_bank == v->info.bank &&
                    v->requested_program == 6 && v->variants == 1 &&
                    (v->info.program == 6 || v->info.program == 7);
  if (!core && !local)
    return 0;
  if (!v->registered_finite_voice) {
    if (!o || !gh_enemy_r204_3b7_movement_model(model) || w(model->root.bytes + 0x2f4) != 0x17500u ||
        !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || m->blend_frames != 3 || m->flags ||
        m->start_frame_bits || m->motion.offset != w(e->resource.bytes + 0x104) ||
        m->sequence_offset != w(e->resource.bytes + 0x108) || v->request_key != &m->pending_sound ||
        o->model != model || o->resource != e->resource.bytes ||
        o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
        o->source_flags || o->variations || o->record_index != (core ? 1u : 0u) ||
        o->source_bank != (core ? 0u : 1u) || o->bank != (core ? 0u : 1u) ||
        o->source_program != (core ? 0x8e : 6) || o->program != (core ? 0x8e : 6))
      return 0;
    const uint32_t expected[3] = {core ? 0x008e0016u : 0x00060012u, 0, core ? 0u : 1u};
    if (!literal_pending_sound_row(m, 2, o->record_index, expected))
      return 0;
  }
  const uint8_t *d = v->descriptor;
  const unsigned alternate = v->info.program == 7;
  const uint32_t local_desc[12] = {((uint32_t)v->info.program << 16) | (uint16_t)v->info.bank,
                                   0x022a0005u + alternate,
                                   0x250,
                                   0x200000,
                                   0x7f007f,
                                   0x5a0040,
                                   0xc8ff38,
                                   0x60000,
                                   alternate ? 0x10085u : 0x10185u,
                                   0x400,
                                   0xffff,
                                   0};
  const uint32_t core_desc[12] = {0x008e0000, 0x020b005d, 0x246,   0x200000, 0x5a005a, 0x5a0040,
                                  0x00800080, 0x60000,    0x30005, 0x300,    0xffff,   0};
  const uint32_t pcm[4] = {core        ? 0x57420u
                           : alternate ? 0x40f0u
                                       : 0x3430u,
                           core ? 16000u : 11025u, core ? 0x5fc080ffu : 0x5fcb80ffu, 0};
  return !memcmp(d, core ? core_desc : local_desc, 48) && (!sample || !memcmp(sample, pcm, 16));
}
#include "se_voice_r206_rear_evade.inc"

/* Original24E030/24E058:1595F0 selects local+424 after the real2364
 * front-hurt C1. EM75 SES0x60 and sample0xA80, not a literal SEQ cue. */
static int r700_native_front_voice(const struct voice *v, const gh_sequence_sound_proof *origin,
                                   const uint8_t *sample)
{
  if (origin || !v->model || !v->model->enemy_entry || !v->model->work || v->model->work->room != 0x700 ||
      v->requested_bank != 1 || v->requested_program || (unsigned)v->info.program > 1u ||
      v->info.bank <= 0 || v->part_index != -1 || !v->direct_request || v->variants != 1 ||
      !gh_enemy_entry_model_is_registered(v->model))
    return 0;
  const gh_enemy_entry *e = v->model->enemy_entry;
  const gh_actor_motion *m = v->model->motion_owner;
  const uint8_t *p = v->model->root.bytes;
  const gh_late_boss *b = gh_late_boss_placement(&e->request, 0x700);
  if (!p || !b || b->dependency != 0x276 || e->resource.file_extent != 5777856 ||
      e->initialize.model.occurrence || !gh_enemy_entry_model_has_registered_resource(v->model))
    return 0;
  if (!v->registered_r700_native_front) {
    /* Both original24E058 and24E994 request local0. Its SES+21
     *contains1, so2CBxxx makes exactly one0/1 selection before replacing
     *the descriptor. The request's variation count stays1 even when
     *selected program1 has its own descriptor+21=0. The C1 identifies
     *the rear caller independently of this original sound selection. */
    const int rear = p[0x2f6] == 2;
    if (!m || h(p + 0x2f4) != 0x101 || p[0x2f6] != (rear ? 2u : 0u) || p[0x2f7] || p[0x17c3] > 1 ||
        !gh_r700_native19_paid(p) || h(p + 0x424) ||
        m->b.model != v->model || m->b.resource != e->resource.bytes ||
        m->b.resource_bytes != e->resource.file_extent || !m->bound || !m->complete || !m->sequence_valid ||
        m->motion.offset != w(e->resource.bytes + (rear ? 0x236c : 0x2364)) ||
        m->sequence_offset != w(e->resource.bytes + (rear ? 0x2370 : 0x2368)) ||
        !gh_actor_motion_matches_enemy_call(e, m, (rear ? 0x40u : 0u) | 2u * p[0x17c3], 1, 0) ||
        m->blend_frames != 2)
      return 0;
  }
  /* The caller requests0 with one variation: original2CBxxx chooses
  * SES program0 or1 once. Preserve each selected descriptor's own age
  * byte (program0=1, program1=0); duplicate suppression stays unchanged. */
  const unsigned pick = v->info.program;
  static const uint32_t descriptor[2][11] = {
      {0x02280000, 0x20a, 0x200000, 0x780078, 0x5a0040, 0xc8ff38, 0, 0x10184, 0x400, 0xffff, 0},
      {0x02280001, 0x20a, 0x200000, 0x780078, 0x5a0040, 0xc8ff38, 0, 0x10084, 0x400, 0xffff, 0}};
  static const uint32_t pcm[2][4] = {{0x6f00, 0x3e80, 0x5fcb80ff, 0}, {0x7e50, 0x3e80, 0x5fcb80ff, 0}};
  return w(v->descriptor) == ((pick << 16) | (uint16_t)v->info.bank) &&
         !memcmp(v->descriptor + 4, descriptor[pick], 44) && (!sample || !memcmp(sample, pcm[pick], 16));
}
/* Original2352A0 native EM76 grab: own2400/2414 C1, both Heat SEQs.
 * Keep the source epoch in the existing finite-voice receipt after birth. */
static int r700_native_grab_voice(const struct voice *v,const gh_sequence_sound_proof *o,const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !model->work || model->work->room != 0x700 || !v->source_owner || v->direct_request ||
      v->part_index != -1 || !gh_enemy_entry_model_has_registered_resource(model) ||
      e->resource.file_extent != 5777856u || e->initialize.model.occurrence || model->part_count != 33 ||
      m->b.model != model || m->b.resource != e->resource.bytes ||
      m->b.resource_bytes != e->resource.file_extent || m->b.borrowed_resource_owner ||
      m->b.borrowed_resource_entry || m->b.borrowed_resource_pools || m->b.borrowed_resource_handle ||
      m->b.borrowed_resource_snapshot_known)
    return 0;
  const gh_late_boss *profile = gh_late_boss_placement(&e->request, 0x700);
  if (!profile || profile->dependency != 0x276)
    return 0;
  const unsigned program = (unsigned)v->requested_program;
  const int core = program == 0x82;
  if ((program != 6 && program != 0x25 && !core) || v->variants || v->info.program != (int)program ||
      (core ? (v->requested_bank || v->info.bank) : (v->requested_bank != 1 || v->info.bank <= 0)))
    return 0;
  static const uint32_t local6[11] = {0x022a0005, 0x20a,   0x200000, 0x780078, 0x5a0040, 0xc8ff38,
                                      0,          0x10084, 0x400,    0xffff,   0};
  static const uint32_t local25[11] = {0x03250017, 0x264,   0x200000, 0x780078, 0x5a0040, 0x64ff9c,
                                       0,          0x10044, 0x400,    0xffff,   0};
  static const uint32_t pcm6[4] = {0x2be0, 0x3e80, 0x5fcb80ff, 0};
  static const uint32_t pcm25[4] = {0x347f0, 0x4650, 0x5fcb80ff, 0};
  static const uint32_t pcm82[4] = {0xa3bc0, 0x3e80, 0x5fc080ff, 0};
  if (w(v->descriptor) != (program << 16 | (uint16_t)v->info.bank))
    return 0;
  if (core) {
    uint64_t hash = UINT64_C(0xcbf29ce484222325);
    for (unsigned i = 4; i < 48; i++)
      hash = (hash ^ v->descriptor[i]) * UINT64_C(0x100000001b3);
    if (hash != UINT64_C(0xb170add9e500380c))
      return 0;
  } else if (memcmp(v->descriptor + 4, program == 6 ? local6 : local25, 44))
    return 0;
  if (sample && memcmp(sample, core ? pcm82 : program == 6 ? pcm6 : pcm25, 16))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  if (!o || !p || h(p + 0x2f4) != 0x4b00 || p[0x2f6] != 1 || p[0x2f7] || p[0x17c3] > 1 || h(p + 0x424) ||
      !h(p + 0x54a) || v->request_key != &m->pending_sound || !m->bound || !m->complete ||
      !m->sequence_valid || m->blend_frames != 10 || m->flags != 2u * p[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(e, m, 2u * p[0x17c3], 1, 0) || o->model != model ||
      o->resource != r || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_bank != (core ? 0 : 1) ||
      o->bank != (core ? 0 : 1) || o->source_program != program || o->program != (int)program ||
      o->source_flags || o->variations)
    return 0;
  const unsigned row = program == 0x25 ? 0x2414 : 0x2400;
  /* 2352A0 chooses the second SEQ at rank 5, independently of mirror.
   * Rank can change during the grab. Authenticate the issued pair and
   * the literal sound below instead of sampling current rank again. */
  if (p[0x17c3] || m->motion.offset != w(r + row) ||
      (m->sequence_offset != w(r + row + 4) && m->sequence_offset != w(r + row + 8)))
    return 0;
  const size_t seq = m->sequence_offset, n = e->resource.file_extent;
  if (seq > n || n - seq < 32 || memcmp(r + seq, "SEQ", 4))
    return 0;
  const unsigned off = h(r + seq + 12), count = h(r + seq + 14), index = core ? 1 : 0;
  if (count != (program == 0x25 ? 1u : 2u) || off < 32 || off > n - seq || count > (n - seq - off) / 12 ||
      o->record_index != index)
    return 0;
  const uint8_t literal[12] = {program == 6 ? 11 : program == 0x25 ? 18 : 16,
                               0,
                               (uint8_t)program,
                               0,
                               0,
                               0,
                               0,
                               0,
                               core ? 0 : 1,
                               0,
                               0,
                               0};
  const uint8_t *record = r + seq + off + 12 * index;
  return !memcmp(record, literal, 12) && !memcmp(m->pending_sound.sequence_record, record, 12);
}
/*21EBFC native15 original EM75 local cues. Immutable descriptor/sample
 *and exact own SEQ row form the birth receipt; existing finite source
 *generation validation governs playback after the C1 changes. */
#include "se_voice_r700_native39.inc"
#include "se_voice_r700_native_footsteps.inc"
static int r700_native15_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                               const uint8_t *sample)
{
  if(r700_native39_direct_voice(v,o,sample))return 1;
  if(r700_native_footstep_voice(v,o,sample))return 1;
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const int em75 = model && model->work && model->work->room==0x401;
  if (!e || !m || !model->work || (!em75 && model->work->room != 0x700) || !v->source_owner || v->direct_request ||
      v->part_index != -1 || !gh_enemy_entry_model_has_registered_resource(model) ||
      e->resource.file_extent != (em75?2764480u:5777856u) || e->initialize.model.occurrence || model->part_count != (em75?38u:33u) ||
      m->b.model != model || m->b.resource != e->resource.bytes ||
      m->b.resource_bytes != e->resource.file_extent || m->b.borrowed_resource_owner ||
      m->b.borrowed_resource_entry || m->b.borrowed_resource_pools || m->b.borrowed_resource_handle ||
      m->b.borrowed_resource_snapshot_known || v->requested_bank != 1 || v->info.bank <= 0 || v->variants ||
      v->info.program != v->requested_program)
    return 0;
  const gh_late_boss *profile = gh_late_boss_placement(&e->request, model->work->room);
  if (!profile || profile->stamp || profile->dependency != (em75?0x275:0x276))
    return 0;
  static const struct {
    unsigned program;
    uint64_t hash;
    uint32_t pcm[4];
  } data[] = {{0x6, UINT64_C(0x9227180ad7424950), {0x2be0, 0x3e80, 0x5fcb80ff, 0x0}},
              {0x1f, UINT64_C(0x965fc4278a6ae9bd), {0xd810, 0x4650, 0x5fcb80ff, 0x0}},
              {0x21, UINT64_C(0xbd9b2006998faea8), {0x15880, 0x4650, 0x5fcb80ff, 0x0}},
              {0x25, UINT64_C(0xe282173ea6d244c8), {0x347f0, 0x4650, 0x5fcb80ff, 0x0}},
              {0x27, UINT64_C(0xc4cc9eab7921f071), {0x38fc0, 0x4650, 0x5fcb80ff, 0x0}},
              {0x29, UINT64_C(0x86ea04c0d7b4b994), {0x10040, 0x4650, 0x5fcb80ff, 0x0}},
              {0x2c, UINT64_C(0x9fa44a68c30679df), {0x261a0, 0x4650, 0x5fcb80ff, 0x0}}};
  unsigned selected = 0;
  for (; selected < sizeof(data) / sizeof(*data); selected++)
    if (data[selected].program == (unsigned)v->info.program)
      break;
  if (selected == sizeof(data) / sizeof(*data) ||
      w(v->descriptor) != ((unsigned)v->info.program << 16 | (uint16_t)v->info.bank))
    return 0;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(0x100000001b3);
  if (hash != data[selected].hash || (sample && memcmp(sample, data[selected].pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  if (!o || !p || (h(p + 0x2f4) != 0x1500 && h(p + 0x2f4) != 0x1600 && h(p + 0x2f4) != 0x1700) || p[0x2f6] != 1 || p[0x2f7] ||
      p[0x17c3] || h(p + 0x424) || !h(p + 0x54a) || v->request_key != &m->pending_sound || !m->bound ||
      !m->complete || !m->sequence_valid || m->blend_frames != (h(p + 0x2f4) == 0x1700 ? 3u : 10u) ||
      m->flags || !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || o->model != model ||
      o->resource != r || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_bank != 1 || o->bank != 1 ||
      o->source_program != v->requested_program || o->program != v->requested_program || o->source_flags ||
      o->variations)
    return 0;
  static const struct {
    uint16_t row;
    uint8_t hot, index, frame, program;
  } records[] = {{0x22bc, 0, 0, 25, 0x29},
                 {0x22bc, 1, 0, 25, 0x29},
                 {0x22c8, 0, 0, 25, 0x29},
                 {0x22c8, 1, 0, 25, 0x29},
                 {0x22d4, 0, 0, 25, 0x21},
                 {0x22d4, 0, 1, 25, 0x29},
                 {0x22d4, 1, 0, 25, 0x21},
                 {0x22d4, 1, 1, 25, 0x29},
                 {0x2310, 0, 0, 31, 0x27},
                 {0x2310, 0, 1, 31, 0x21},
                 {0x2310, 0, 2, 31, 0x29},
                 {0x2310, 0, 3, 10, 0x21},
                 {0x2318, 0, 0, 6, 0x1f},
                 {0x2318, 1, 0, 6, 0x1f},
                 {0x22ec, 0, 0, 5, 0x6},
                 {0x22ec, 0, 1, 21, 0x1f},
                 {0x22ec, 0, 2, 18, 0x25},
                 {0x22ec, 0, 3, 21, 0x2c},
                 {0x22ec, 1, 0, 5, 0x6},
                 {0x22ec, 1, 1, 21, 0x1f},
                 {0x22ec, 1, 2, 18, 0x25},
                 {0x22ec, 1, 3, 18, 0x2c},
                 {0x2324, 0, 0, 18, 0x25},
                 {0x2324, 0, 1, 5, 0x29},
                 {0x2324, 0, 2, 5, 0x21},
                 {0x2324, 1, 0, 18, 0x25},
                 {0x2324, 1, 1, 5, 0x29},
                 {0x2324, 1, 2, 5, 0x21},
                 /*2212DC/221304 both use2308, including rank5. Preserve
                  *the authored storage order, not chronological sorting. */
                 {0x2304, 0, 0, 30, 0x29},
                 {0x2304, 0, 1, 50, 0x29},
                 {0x2304, 0, 2, 70, 0x21},
                 {0x2304, 0, 3, 70, 0x29},
                 {0x2304, 0, 4, 11, 0x21}};
  for (unsigned i = 0; i < sizeof(records) / sizeof(*records); i++) {
    if ((h(p + 0x2f4) == 0x1700 && records[i].row != 0x22ec && records[i].row != 0x2324) ||
        (h(p + 0x2f4) == 0x1600 && records[i].row != 0x22ec && records[i].row != 0x2304) ||
        (records[i].row == 0x2304 && h(p + 0x2f4) != 0x1600) ||
        records[i].program != (unsigned)v->requested_program || o->record_index != records[i].index ||
        m->motion.offset != w(r + records[i].row) ||
        m->sequence_offset != w(r + records[i].row + 4 + 4 * records[i].hot))
      continue;
    const size_t seq = m->sequence_offset, n = e->resource.file_extent;
    if (seq > n || n - seq < 32 || memcmp(r + seq, "SEQ", 4))
      return 0;
    const unsigned off = h(r + seq + 12), count = h(r + seq + 14);
    if (off < 32 || off > n - seq || count > (n - seq - off) / 12 || records[i].index >= count)
      return 0;
    const uint8_t literal[12] = {records[i].frame, 0, records[i].program, 0, 0, 0, 0, 0, 1, 0, 0, 0};
    const uint8_t *record = r + seq + off + 12 * records[i].index;
    return !memcmp(record, literal, 12) && !memcmp(m->pending_sound.sequence_record, record, 12);
  }
  return 0;
}
#include "se_voice_r700_em0d25.inc"
#include "se_voice_r806_death.inc"

static int finite_voice_parameters(const gh_se_voice_engine *s,const struct voice *v,
 gh_sound_span *sample,gh_sound_span *tail,const gh_sequence_sound_proof *origin)
{
  if (v->r301_step_detached)
    return !origin && !v->requested_bank && !v->info.bank && v->variants == 1 &&
           !gh_audio_sample_at(s->registry, 0, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 &&
           core_walk_sample_family(v->requested_program, v->info.program, v->descriptor, sample->data);
  if (r300_md3_attack_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r300_md3_attack_voice(v, origin, sample->data);
  if (r300_245_melee_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r300_245_melee_voice(v, origin, sample->data);
  if (r301_em0c_reverse44_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r301_em0c_reverse44_voice(v, origin, sample->data);
  if (r301_em0c_wait_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r301_em0c_wait_voice(v, origin, sample->data);
  if(r403_em06_follow_voice(v,origin,NULL))
    return !gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(v->descriptor+4),sample,tail)&&
      sample->size==16&&tail->size>=16&&r403_em06_follow_voice(v,origin,sample->data);
  if(r403_em06_jump_voice(v,origin,NULL))
    return !gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(v->descriptor+4),sample,tail)&&
      sample->size==16&&tail->size>=16&&r403_em06_jump_voice(v,origin,sample->data);
  if(r302_reinforcement_move_voice(v,origin,NULL))
    return !gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(v->descriptor+4),sample,tail)&&
      sample->size==16&&tail->size>=16&&r302_reinforcement_move_voice(v,origin,sample->data);
  if(r302_reinforcement_jump_voice(v,origin,NULL))
    return !gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(v->descriptor+4),sample,tail)&&
      sample->size==16&&tail->size>=16&&r302_reinforcement_jump_voice(v,origin,sample->data);
  if (r302_signal8f_pcm(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r302_signal8f_pcm(v, origin, sample->data);
  if (r301_devil222_attack_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r301_devil222_attack_voice(v, origin, sample->data);
  if (r301_em0c_grab_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r301_em0c_grab_voice(v, origin, sample->data);
  if (r301_em0c_attack_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r301_em0c_attack_voice(v, origin, sample->data);
  if (r301_em0c_step_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r301_em0c_step_voice(v, origin, sample->data);
  if (r301_armed_move_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r301_armed_move_voice(v, origin, sample->data);
  if (r301_cannon_grab_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r301_cannon_grab_voice(v, origin, sample->data);
  if (r301_cannon_step_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r301_cannon_step_voice(v, origin, sample->data);
  if (r301_cannon_turn_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r301_cannon_turn_voice(v, origin, sample->data);
  if (r301_cannon_attack_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r301_cannon_attack_voice(v, origin, sample->data);
  if (r301_cannon_wait_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r301_cannon_wait_voice(v, origin, sample->data);
  if (r300_md1_wait_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r300_md1_wait_voice(v, origin, sample->data);
  if (v->registered_r201_em00_15)
    return r201_em00_15_voice(v, NULL) &&
           !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r201_em00_15_voice(v, sample->data);
  if (!origin && r103_twin_death_voice(v, NULL)) {
    int32_t bank = -1;
    return gh_enemy_se_banks_uses_registry(v->model->enemy_entry->b.banks, s->registry) &&
           !gh_enemy_se_resolve_002cb418(v->model->enemy_entry->b.banks,
                                         v->model->enemy_entry->request.dependency_kind, &bank) &&
           bank == v->info.bank &&
           !gh_audio_sample_at(s->registry, bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r103_twin_death_voice(v, sample->data);
  }
  if (!origin && r103_md2_jump_voice(v, NULL)) {
    int32_t active = -1;
    return gh_enemy_se_banks_uses_registry(v->model->enemy_entry->b.banks, s->registry) &&
           !gh_enemy_se_resolve_002cb418(v->model->enemy_entry->b.banks, 0x20a, &active) &&
           active == v->info.bank &&
           !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r103_md2_jump_voice(v, sample->data);
  }
  if(em56_death_b4_finite(v,origin,NULL))
    return !gh_audio_sample_at(s->registry,0,(int16_t)h(v->descriptor+4),sample,tail)&&
      sample->size==16&&tail->size>=16&&em56_death_b4_finite(v,origin,sample->data);
  if(r700_em0d25_finite_voice(v,origin,NULL))
    return !gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(v->descriptor+4),sample,tail)&&
      sample->size==16&&tail->size>=16&&r700_em0d25_finite_voice(v,origin,sample->data);
  if (r700_player37_voice(v, NULL))
    return !gh_audio_sample_at(s->registry, 2, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r700_player37_voice(v, sample->data);
  if (r700_player37_sequence_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r700_player37_sequence_voice(v, origin, sample->data);

  if (r700_native_grab_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r700_native_grab_voice(v, origin, sample->data);
  if (r700_native15_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r700_native15_voice(v, origin, sample->data);
  if (r700_native_front_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r700_native_front_voice(v, origin, sample->data);
  if (v->registered_boss_step && v->model && v->model->enemy_entry && v->model->work) {
    const gh_late_boss *b = gh_late_boss_placement(&v->model->enemy_entry->request, v->model->work->room);
    if (b && (b->dependency == 0x276 || (b->dependency==0x275 && !b->stamp) ||
              (b->dependency == 0x256 && v->model->work->room == 0x806)))
      return boss_step_parameters(v, NULL) &&
             !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
             sample->size == 16 && tail->size >= 16 && boss_step_parameters(v, sample->data);
  }
  if (r204_far_attack_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r204_far_attack_voice(v, origin, sample->data);
  if (r204_md0_attack_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r204_md0_attack_voice(v, origin, sample->data);
  if (r204_3b7_armed_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r204_3b7_armed_voice(v, origin, sample->data);
  if (r500_1a_throw_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(v->descriptor+4),sample,tail) &&
      sample->size==16 && tail->size>=16 && r500_1a_throw_voice(v,origin,sample->data);
  if(r500_em0e_turn_voice(v,origin,NULL))
    return !gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(v->descriptor+4),sample,tail)&&
      sample->size==16&&tail->size>=16&&r500_em0e_turn_voice(v,origin,sample->data);
  if (r301_em0c_jump_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor+4), sample, tail) &&
           sample->size==16 && tail->size>=16 && r301_em0c_jump_voice(v,origin,sample->data);
  if (r204_3b7_jump75_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r204_3b7_jump75_voice(v, origin, sample->data);
  if(r600_outer_voice(v,origin,NULL))
    return !gh_audio_sample_at(s->registry,2,(int16_t)h(v->descriptor+4),sample,tail)&&
           sample->size==16&&tail->size>=16&&r600_outer_voice(v,origin,sample->data);
  if (r204_3b7_room_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, 2, 13, sample, tail) && sample->size == 16 &&
           tail->size >= 16 && r204_3b7_room_voice(v, origin, sample->data);
  if (em60_heavy22_pcm(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && em60_heavy22_pcm(v, origin, sample->data);
  if (r303_em78_attack_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r303_em78_attack_voice(v, origin, sample->data);
  if (r504_em60_ranged23_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r504_em60_ranged23_voice(v, origin, sample->data);
  if (em60_charge1a_pcm(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && em60_charge1a_pcm(v, origin, sample->data);
  if (r504_em60_melee15_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r504_em60_melee15_voice(v, origin, sample->data);
  if (!origin && r803_surviving_front_voice(v, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r803_surviving_front_voice(v, sample->data);
  if(r204_md0_recovery_voice(v,origin,NULL))
    return !gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(v->descriptor+4),sample,tail)&&
      sample->size==16&&tail->size>=16&&r204_md0_recovery_voice(v,origin,sample->data);
  if(r303_em78_wait_voice(v,origin,NULL))
    return !gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(v->descriptor+4),sample,tail)&&
      sample->size==16&&tail->size>=16&&r303_em78_wait_voice(v,origin,sample->data);
  if(r206_rear_evade_voice(v,origin,NULL))
    return !gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(v->descriptor+4),sample,tail)&&
      sample->size==16&&tail->size>=16&&r206_rear_evade_voice(v,origin,sample->data);
  if (r501_em17_wait_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r501_em17_wait_voice(v, origin, sample->data);
  if(r501_em17_attack_voice(v,origin,NULL))
    return !gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(v->descriptor+4),sample,tail)&&
      sample->size==16&&tail->size>=16&&r501_em17_attack_voice(v,origin,sample->data);
  if (r804_hold54_voice(v, origin, NULL) || r804_player17_pcm_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 &&
           (r804_hold54_voice(v, origin, sample->data) || r804_player17_pcm_voice(v, origin, sample->data));
  }
  if (r804_attack17_core11c_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r804_attack17_core11c_voice(v, origin, sample->data);
  }
  if(r201_operator_recovery_voice(v,origin,NULL))
    return !gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(v->descriptor+4),sample,tail)&&
      sample->size==16&&tail->size>=16&&r201_operator_recovery_voice(v,origin,sample->data);
  if (r201_wave_grab_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r201_wave_grab_voice(v, origin, sample->data);
  if (r201_small_hurt_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r201_small_hurt_voice(v, origin, sample->data);
  if (r201_guard_md1_attack_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r201_guard_md1_attack_voice(v, origin, sample->data);
  if (r205_carrier_death_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r205_carrier_death_voice(v, origin, sample->data);
  if (r205_carrier_small_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r205_carrier_small_voice(v, origin, sample->data);
  if (r205_em1a_melee_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r205_em1a_melee_voice(v, origin, sample->data);
  if (r205_em1a_shield_death_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r205_em1a_shield_death_voice(v, origin, sample->data);
  if (r300_carrier_jump_death_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r300_carrier_jump_death_voice(v, origin, sample->data);
  if (r300_carrier_attack_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r300_carrier_attack_voice(v, origin, sample->data);
  if (r300_md23_death_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r300_md23_death_voice(v, origin, sample->data);
  if(r303_em78_death_voice(v,origin,NULL))
    return !gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(v->descriptor+4),sample,tail)&&
      sample->size==16&&tail->size>=16&&r303_em78_death_voice(v,origin,sample->data);
  if(r304_guard20_entry_voice(v,origin,NULL))
    return !gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(v->descriptor+4),sample,tail)&&
      sample->size==16&&tail->size>=16&&r304_guard20_entry_voice(v,origin,sample->data);
  if(r300_md23_wait_voice(v,origin,NULL))
    return !gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(v->descriptor+4),sample,tail)&&
      sample->size==16&&tail->size>=16&&r300_md23_wait_voice(v,origin,sample->data);
  if (r205_em01_wait_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r205_em01_wait_voice(v, origin, sample->data);
  if(r205_carrier_attack_voice(v,origin,NULL))
    return !gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(v->descriptor+4),sample,tail)&&
      sample->size==16&&tail->size>=16&&r205_carrier_attack_voice(v,origin,sample->data);
  if (r203_em08_reverse44_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r203_em08_reverse44_voice(v, origin, sample->data);
  if (r205_em1a_grab_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r205_em1a_grab_voice(v, origin, sample->data);
  if (r205_carrier_recovery_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r205_carrier_recovery_voice(v, origin, sample->data);
  if (r201_guard_recovery_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r201_guard_recovery_voice(v, origin, sample->data);
  if (r703_em1f_recovery_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r703_em1f_recovery_voice(v, origin, sample->data);
  }
  if (r703_em1f_voice_claimed(v) || r703_em1f_melee_voice(v, origin, NULL)) {
    return r703_em1f_melee_voice(v, origin, NULL) &&
           !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r703_em1f_melee_voice(v, origin, sample->data);
  }
  if (r701_em26_entry_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r701_em26_entry_voice(v, origin, sample->data);
  }
  if (r701_em03_recovery_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r701_em03_recovery_voice(v, origin, sample->data);
  }
  if (r701_family_grab_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r701_family_grab_voice(v, origin, sample->data);
  }
  if (r701_arrival_local40(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, 17, sample, tail) && sample->size == 16 &&
           tail->size >= 16 && r701_arrival_local40(v, origin, sample->data);
  }
  if (r402_md0_recovery_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r402_md0_recovery_voice(v, origin, sample->data);
  }
  if (r402_md0_strike_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r402_md0_strike_voice(v, origin, sample->data);
  }
  if(r501_deck_combo_local_voice(v,origin,NULL))
    return !gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(v->descriptor+4),sample,tail)&&
      sample->size==16&&tail->size>=16&&r501_deck_combo_local_voice(v,origin,sample->data);
  if(r501_deck_jump75_voice(v,origin,NULL))
    return !gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(v->descriptor+4),sample,tail)&&
      sample->size==16&&tail->size>=16&&r501_deck_jump75_voice(v,origin,sample->data);
  if (r607_jump75_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r607_jump75_voice(v, origin, sample->data);
  }
  if (partner_rush_core_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && partner_rush_core_voice(v, origin, sample->data);
  }
  if (partner_attack_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && partner_attack_voice(v, origin, sample->data);
  }
  if (r603_recovery_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r603_recovery_voice(v, origin, sample->data);
  }
  if (r702_md2_turn_local17(v,origin,NULL))
    return !gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(v->descriptor+4),sample,tail)&&
      sample->size==16&&tail->size>=16&&r702_md2_turn_local17(v,origin,sample->data);
  if (r506_turn_local17(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r506_turn_local17(v, origin, sample->data);
  }
  if (mixed_melee_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && mixed_melee_voice(v, origin, sample->data);
  }
  if (r803_em1c_grab_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r803_em1c_grab_voice(v, origin, sample->data);
  }
  if(r506_death_voice(v,origin,NULL))
    return !gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(v->descriptor+4),sample,tail)&&
      sample->size==16&&tail->size>=16&&r506_death_voice(v,origin,sample->data);
  if(r506_entry_room_voice(v,origin,NULL))
    return !gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(v->descriptor+4),sample,tail)&&
      sample->size==16&&tail->size>=16&&r506_entry_room_voice(v,origin,sample->data);
  if (r506_family_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r506_family_voice(v, origin, sample->data);
  }
  if (r803_em44_melee_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r803_em44_melee_voice(v, origin, sample->data);
  }
  if (r804_locomotion_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r804_locomotion_voice(v, origin, sample->data);
  }
  if (r804_hold56_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r804_hold56_voice(v, origin, sample->data);
  }
  if (r804_melee_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r804_melee_voice(v, origin, sample->data);
  }
  if (r805_attack_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r805_attack_voice(v, origin, sample->data);
  }
  if (r805_entry_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r805_entry_voice(v, origin, sample->data);
  }
  if(r600_em01_full_attack_voice(v,origin,NULL))
    return !gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(v->descriptor+4),sample,tail)&&
      sample->size==16&&tail->size>=16&&r600_em01_full_attack_voice(v,origin,sample->data);
  if (r600_reinforcement_jump_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r600_reinforcement_jump_voice(v, origin, sample->data);
  }
  if (r605_em11_attack_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r605_em11_attack_voice(v, origin, sample->data);
  }
  if (r701_em26_attack_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r701_em26_attack_voice(v, origin, sample->data);
  }
  if (r804_entry_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r804_entry_voice(v, origin, sample->data);
  }
  if (r702_arrival_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r702_arrival_voice(v, origin, sample->data);
  }
  if (r702_ordinary_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r702_ordinary_voice(v, origin, sample->data);
  }
  if (r702_md2_melee_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r702_md2_melee_voice(v, origin, sample->data);
  }
  if (r702_em24_melee_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r702_em24_melee_voice(v, origin, sample->data);
  }
  if (r702_em09_wait_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r702_em09_wait_voice(v, origin, sample->data);
  }
  if (r702_em24_wait_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r702_em24_wait_voice(v, origin, sample->data);
  }
  if (r702_em25_melee_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r702_em25_melee_voice(v, origin, sample->data);
  }
  if (r702_em01_family_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r702_em01_family_voice(v, origin, sample->data);
  }
  if (r803_em2c_grab_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r803_em2c_grab_voice(v, origin, sample->data);
  }
  if (r704_hold5e_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r704_hold5e_voice(v, origin, sample->data);
  if(r501_pl_long_voice(v,origin,NULL))
   return gh_audio_sample_at(s->registry,v->info.bank,h(v->descriptor+4),sample,tail)==GH_AUDIO_OK&&
    sample->size==16&&tail->size>=16&&r501_pl_long_voice(v,origin,sample->data);
  if (r704_player_hold_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r704_player_hold_voice(v, origin, sample->data);
  if (r704_core30_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r704_core30_voice(v, origin, sample->data);
  }
  if (r704_literal_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r704_literal_voice(v, origin, sample->data);
  }
  if (r803_em2c_melee_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r803_em2c_melee_voice(v, origin, sample->data);
  }
  if (r802_md0_attack5_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r802_md0_attack5_voice(v, origin, sample->data);
  }
  if (r802_grab_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r802_grab_voice(v, origin, sample->data);
  }
  if (r802_recovery_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r802_recovery_voice(v, origin, sample->data);
  }
  if (r803_recovery_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r803_recovery_voice(v, origin, sample->data);
  }
  if (r607_recovery_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r607_recovery_voice(v, origin, sample->data);
  }
  if (r400_strike_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r400_strike_voice(v, origin, sample->data);
  }
  if (r400_square_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r400_square_voice(v, origin, sample->data);
  }
  if (r203_partner_air_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r203_partner_air_voice(v, origin, sample->data);
  if (r203_em08_wait_voice(v, origin, NULL))
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r203_em08_wait_voice(v, origin, sample->data);
  if (r203_shield_wait_voice(v, origin, NULL)) {
    return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
           sample->size == 16 && tail->size >= 16 && r203_shield_wait_voice(v, origin, sample->data);
  }
 if (r400_death_voice(v, origin, NULL)) {
   return !gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(v->descriptor + 4), sample, tail) &&
          sample->size == 16 && tail->size >= 16 && r400_death_voice(v, origin, sample->data);
 }
 if(r400_recovery_voice(v,origin,NULL)){
  return !gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(v->descriptor+4),sample,tail)&&
   sample->size==16&&tail->size>=16&&r400_recovery_voice(v,origin,sample->data);
 }
 const uint8_t *p=v->descriptor;
 if(r203_shield_action_voice(v,origin,NULL)){
  return !gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(p+4),sample,tail)&&sample->size==16&&tail->size>=16&&
    r203_shield_action_voice(v,origin,sample->data);
 }
 if (v->registered_r801_a8) {
   if (!r801_a8_voice_parameters(s, v, NULL) ||
       gh_audio_sample_at(s->registry, v->info.bank, (int16_t)h(p + 4), sample, tail) ||
       sample->size != 16 || tail->size < 16 || !r801_a8_voice_parameters(s, v, sample->data))
     return 0;
   return 1;
 }
 if(v->registered_r801_aaab_core||v->registered_r801_wait==13){
  const int core=v->registered_r801_aaab_core!=0;
  if(!(core?r801_aaab_core_parameters(v,NULL):r801_aaab_local20_parameters(v,NULL))||
    gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(p+4),sample,tail)||sample->size!=16||tail->size<16||
    !(core?r801_aaab_core_parameters(v,sample->data):r801_aaab_local20_parameters(v,sample->data)))return 0;
  return 1;
 }
 if((v->registered_r801_wait==4||v->registered_r801_wait==12)&&(v->direct_request||v->part_index!=16||v->requested_bank!=v->info.bank||
    v->requested_program!=40||(v->info.program!=40&&v->info.program!=41)||
    (v->registered_r801_wait==12?(v->variants||v->info.program!=40):v->variants!=1)||
    w(p)!=(((uint32_t)(uint16_t)v->info.program<<16)|(uint16_t)v->info.bank)||
    w(p+4)!=(v->info.program==41?0x02230015u:0x02230014u)||w(p+8)!=0x250u||
    w(p+12)!=0x200000u||w(p+16)!=0x690069u||w(p+20)!=0x5a0040u||w(p+24)!=0xc8ff38u||
    w(p+28)||w(p+32)!=(v->info.program==41?5u:0x105u)||w(p+36)!=0x400u||w(p+40)!=0xffffu||w(p+44)))return 0;
 if(v->registered_r801_wait==6&&(v->direct_request||v->part_index!=16||v->variants||
    v->requested_bank<1||v->requested_bank!=v->info.bank||v->requested_program!=43||v->info.program!=43||
    w(p)!=((43u<<16)|(uint16_t)v->info.bank)||w(p+4)!=0x02250016u||w(p+8)!=0x250u||
    w(p+12)!=0x200000u||w(p+16)!=0x7d007du||w(p+20)!=0x5a0040u||w(p+24)!=0xc8ff38u||
    w(p+28)||w(p+32)!=5u||w(p+36)!=0x400u||w(p+40)!=0xffffu||w(p+44)))return 0;
 if(v->registered_r801_ac_core&&!r801_ac_core_parameters(v))return 0;
 const int a6=v->registered_r801_wait==10||v->registered_r801_wait==11;
 if(a6){
  const int cue=v->registered_r801_wait==11;const unsigned prog=cue?30u:34u;
  if(v->direct_request!=cue||v->part_index!=(cue?-1:16)||v->requested_bank<1||v->requested_bank!=v->info.bank||
    v->variants||v->requested_program!=(int)prog||v->info.program!=(int)prog||
    w(p)!=((prog<<16)|(uint16_t)v->info.bank)||w(p+4)!=(cue?0x021e000fu:0x02200012u)||w(p+8)!=0x250u||
    w(p+12)!=0x200000u||w(p+16)!=(cue?0x780078u:0x730073u)||w(p+20)!=0x5a0040u||
    w(p+24)!=0xc8ff38u||w(p+28)||w(p+32)!=5u||w(p+36)!=0x400u||w(p+40)!=0xffffu||w(p+44))return 0;
 }
 const unsigned flags=p[0x20],gain_flags=p[0x25];
 const int melee=flags==0x85&&(md2_melee_voice(v,origin)||em52_attack_voice(v,origin));
 /* Local 16 and 40 in EM00 use a one-tick duplicate window. Keep other
  * 85 callers (including MD0 combo 5) on their own birth checks. */
 const int local40=v->requested_program==40;
 const int r202_entry=flags==0x85&&r202_entry_voice(v,origin);
 const int r202_run=flags==0x85&&r202_motion_six_voice(v,origin);
 const int escort_cue=flags==0x85&&r202_escort_cue(v,origin);
 const int r203_combat=flags==0x85&&r203_combat_local_voice(v,origin);
 const int r203_arrival=flags==0x85&&r203_arrival_voice(v,origin);
 const int r604_jump=flags==0x85&&r604_jump_voice(v,origin);
 const int r201_throw=flags==0x85&&r201_throw_voice(v,origin);
 const int r206_jump=flags==0x85&&r206_jump_voice(v,origin);
 const int r601_shield=flags==0x85&&r601_shield_wait_voice(v,origin);
 const int r801_wait=flags==0x85&&r801_wait_finite(v,NULL);
 const int em60_wait=flags==0x85&&em60_wait_voice(v,origin,NULL);
 const int em56_wait=flags==0x85&&em56_wait_voice(v,origin,NULL);
 const int em56_ranged=flags==0x85&&em56_ranged_finite(v,origin,NULL);
 const int em56_combo=em56_combo16_finite(v,origin,NULL);
 const int em56_phase=flags==0x85&&em56_phase8d_finite(v,origin,NULL);
 const int r203_far=flags==0x85&&r203_far_sequence_voice(v,origin);
 /* Local program 16 uses the normalized bank key, just like 2CB418.
  * In R500 the 24B dependency shares EM16's PCM, not EM4B's slot 11.
  * Both callers have verified the live entry and bank in finite_voice_owner. */
 const uint8_t *actor=v->model&&v->model->root.size>=0x568?v->model->root.bytes:NULL;
 int32_t key=0;
 if(actor&&h(actor+0x2fe)==0x20e&&v->info.bank&&v->requested_program==16&&
    gh_enemy_se_normalize_002cb3a8(v->model->enemy_entry->b.banks,w(actor+0x564),&key))return 0;
 const int em03=key==0x203,em4b=key==0x24b,em16=key==0x216;
 const unsigned slot16=em4b?11u:12u;
 const uint32_t offset16=em03?0x12d20u:em4b?0x160d0u:em16?0x11200u:0x131a0u;
 const int sequence_age_one=!v->direct_request&&(v->requested_program==16||local40)&&
    v->info.program==v->requested_program&&!v->variants&&h(p+4)==(local40?15u:slot16)&&
    w(p+32)==0x00010085&&w(p+36)==(local40?0x401u:0x400u)&&
    (v->registered_finite_voice||(origin&&origin->source_bank==1&&
     origin->source_program==origin->program&&!origin->source_flags&&!origin->variations));
 const int dog=!flags&&v->requested_bank==2&&v->requested_program==0xc8&&v->object_factory;
 int low=(int16_t)h(p+0x18),high=(int16_t)h(p+0x1a);
 /* Existing mode-zero impact mixing skips distance curves. Its authored
  * 23 flags and FF curve sentinel are already consumed by spatial_update;
  * certify that parameter tuple independently of caller/AI/program. */
 /* Actual3751B8 tests only bit0 for the curve lane. 10 and20 both
  * use it; original37CF00 separately preserves20's equal-priority rule. */
 const int ground=finite_ground_voice(v,origin);
 const int em56_core=em56_ranged_core(v,origin,NULL);
 const int finite_spatial=p[9]==2&&(((h(p+14)==0x10||h(p+14)==0x20||ground)&&p[30]<128)||em56_core);
 /* 3751B8 flags bit0 keeps authored gain/pitch while position still pans.
  * FF is not dereferenced as a curve in this already implemented lane. */
 const int finite_fixed_spatial=p[9]==2&&p[30]==0xff&&(h(p+14)==0x21||
    (h(p+14)==0x23&&((v->info.program==3&&transform_fade_voice(s,v))||r801_ac_core_parameters(v))));
 /* 2CE588 checks 100 (occlusion) before 3751B8's mode-zero bypass of
  * distance and pan. A registered SEQ with fixed gain still needs that
  * pending ray query. Keep direct requests on their existing contracts. */
 const int centered_ray=!v->direct_request&&h(p+14)==0x21&&p[0x24]==1;
 const int r203_impact=r203_em0b_impact_finite(v,NULL);
 const int boss_step=boss_step_parameters(v,NULL);
 if(v->registered_boss_step&&!boss_step)return 0;
 const int finite_centered=p[9]==0&&(boss_step||(p[30]==0xff&&(h(p+14)==0x23||centered_ray||r203_impact)));
 if (h(p) != (uint16_t)v->info.bank || h(p + 2) != (uint16_t)v->info.program || p[6] >= 48 || p[7] >= 48 ||
     p[6] + (unsigned)p[7] + 1 > 48 || p[8] >= 128 ||
     (!finite_spatial && !finite_fixed_spatial && !finite_centered) || h(p + 10) || h(p + 12) ||
     h(p + 16) != h(p + 18) || h(p + 16) > 128 || h(p + 20) != 64 || h(p + 22) != 90 || high - low < 0 ||
     high - low > 32767 || h(p + 28) || p[31] ||
     ((flags & ~0x45u) && !melee && !sequence_age_one && !r202_entry && !r202_run && !escort_cue &&
      !r203_combat && !r203_arrival && !r203_far && !r604_jump && !r201_throw && !r206_jump &&
      !r601_shield && !r801_wait && !em60_wait && !em56_wait && !em56_ranged && !em56_phase &&
      !em56_combo && !boss_step && !card_swing_aged_voice(v, origin)) ||
     (!(flags & 4u) && !dog) || p[0x23] || p[0x24] > 1 || gain_flags > 7 || p[0x26] || p[0x27] ||
     h(p + 40) != 0xffff || h(p + 42) || w(p + 44))
   return 0;
 if(gh_audio_sample_at(s->registry,v->info.bank,(int16_t)h(p+4),sample,tail)||
    sample->size!=16||tail->size<16||(w(sample->data)&15u)||w(sample->data+4)<1000||
    w(sample->data+4)>48000||h(sample->data+8)!=0x80ff||
    (h(sample->data+10)!=0x5fc0&&h(sample->data+10)!=0x5fcb)||w(sample->data+12))return 0;
 if((v->registered_r801_wait==4||v->registered_r801_wait==12)&&(w(sample->data)!=(v->info.program==41?0x55e10u:0x527b0u)||w(sample->data+4)!=20000u||
    w(sample->data+8)!=0x5fcb80ffu||w(sample->data+12)))return 0;
 if(v->registered_r801_wait==6&&(w(sample->data)!=0x43e20u||w(sample->data+4)!=20000u||
    w(sample->data+8)!=0x5fcb80ffu||w(sample->data+12)))return 0;
 if(v->registered_r801_ac_core&&(w(sample->data)!=(v->requested_program==0x123?0x35460u:0xcde10u)||
    w(sample->data+4)!=(v->requested_program==0x123?18000u:16000u)||w(sample->data+8)!=0x5fc080ffu||w(sample->data+12)))return 0;
 if(a6&&(w(sample->data)!=(v->registered_r801_wait==11?0x2d020u:0x3d5a0u)||
    w(sample->data+4)!=20000u||w(sample->data+8)!=0x5fcb80ffu||w(sample->data+12)))return 0;
 if(boss_step&&!boss_step_parameters(v,sample->data))return 0;
 if(em56_core&&!em56_ranged_core(v,origin,sample->data))return 0;
 if(ground&&(w(sample->data)!=(v->registered_r801_a9?(v->requested_program==0x123?0u:0xf750u):0xcde10u)||w(sample->data+4)!=(v->registered_r801_a9&&v->requested_program==0x123?18000u:16000u)||w(sample->data+8)!=0x5fc080ffu))return 0;
 if(sequence_age_one&&(w(sample->data)!=(local40?0x3430u:offset16)||w(sample->data+4)!=11025||
    w(sample->data+8)!=0x5fcb80ffu))return 0;
 if(sequence_age_one&&!local40&&(em03||em4b||em16)&&
    (w(p+4)!=(em4b?0x022b000bu:em16?0x022b000cu:0x022d000cu)||w(p+8)!=0x255||w(p+12)!=0x00200000||
     w(p+16)!=(em4b?0x00780078u:0x007d007du)||w(p+24)!=0x0064ff38||w(p+28)!=0x00030000))return 0;
 if(r601_shield){
    if(w(sample->data)!=0x35c0||w(sample->data+4)!=11025||w(sample->data+8)!=0x5fcb80ff||w(sample->data+12))return 0;
 } else if (r201_throw) {
   static const uint32_t offsets[] = {0x2980, 0x3190, 0x39f0};
   if (w(sample->data) != offsets[v->info.program - 4] || w(sample->data + 4) != 11025 ||
       w(sample->data + 8) != 0x5fcb80ff || w(sample->data + 12))
     return 0;
 } else if (r206_jump) {
   const unsigned dep = v->model->enemy_entry->request.dependency_kind;
   const int alternate = v->info.program == 5;
   const unsigned offset = dep == 0x201 && v->requested_program == 6
                               ? (v->info.program == 7 ? 0xaba0 : 0x9db0)
                           : dep == 0x201   ? (alternate ? 0x9570 : 0x8e00)
                           : dep == 0x20c ? (alternate ? 0xc660 : 0xbbd0)
                           : dep == 0x205 ? (alternate ? 0x3190 : 0x2980)
                                          : (alternate ? 0x2a10 : 0x2240);
   if (w(sample->data) != offset || w(sample->data + 4) != 11025 || w(sample->data + 8) != 0x5fcb80ffu ||
       w(sample->data + 12))
     return 0;
 } else if (escort_cue) {
   static const uint32_t offsets[] = {0x2980, 0x3190, 0x39f0};
   if (w(sample->data) != offsets[v->info.program - 4] || w(sample->data + 4) != 11025 ||
       w(sample->data + 8) != 0x5fcb80ff || w(sample->data + 12))
     return 0;
 } else if (r202_entry || r202_run) {
   if (!em50_four_pcm(v->info.bank, v->info.program, p, sample->data))
     return 0;
 } else if (r203_combat) {
   /* The final generic85 fallback below is the unrelated offset0/16k
     * family. These actual R203 SYS entries are finite11025Hz samples. */
   const uint32_t offset = v->requested_program == 6 ? 0x8280u : v->info.program == 4 ? 0xb640u : 0xc210u;
   if (w(sample->data) != offset || w(sample->data + 4) != 11025u || w(sample->data + 8) != 0x5fcb80ffu ||
       w(sample->data + 12))
     return 0;
 } else if (r203_arrival) {
   static const uint32_t offsets[][4] = {{0x42b0, 0x4b60, 0x5140, 0x5fd0}, {0x67a0, 0x7760, 0x8280, 0}};
   if (w(sample->data) != offsets[v->variants == 2][v->info.program - 4] || w(sample->data + 4) != 11025 ||
       w(sample->data + 8) != 0x5fcb80ffu)
     return 0;
 } else if (r203_far) {
   if (w(sample->data) != 0xcdb0 || w(sample->data + 4) != 11025 || w(sample->data + 8) != 0x5fcb80ffu)
     return 0;
 } else if (melee) {
   if (!em0a_local_voice_pcm(v->info.program, p, sample->data) &&
       !(em52_attack_voice(v, origin) && em52_attack_voice_pcm(v, sample->data)))
     return 0;
 } else if (em56_combo) {
   if (!em56_combo16_finite(v, origin, sample->data))
     return 0;
 } else if (em56_phase) {
   if (!em56_phase8d_finite(v, origin, sample->data))
     return 0;
 } else if (em56_ranged) {
   if (!em56_ranged_finite(v, origin, sample->data))
     return 0;
 } else if (em56_wait) {
   if (!em56_wait_voice(v, origin, sample->data))
     return 0;
 } else if (em60_wait) {
   if (!em60_wait_voice(v, origin, sample->data))
     return 0;
 } else if (r801_wait) {
   if (!r801_wait_finite(v, sample->data))
     return 0;
 } else if (flags == 0x85 && !sequence_age_one && !r604_jump &&
            (w(sample->data) || w(sample->data + 4) != 16000 || h(sample->data + 10) != 0x5fcb))
   return 0;
 if(r203_impact&&!r203_em0b_impact_finite(v,sample->data))return 0;
  if(r604_jump&&(w(sample->data)!=(v->info.program==6?0x9850u:0xaaf0u)||w(sample->data+4)!=11025||
    w(sample->data+8)!=0x5fcb80ffu))return 0;
 if(dog&&
    (w(sample->data)!=(v->info.program==0xc9?0x620u:0u)||
     w(sample->data+4)!=14000||w(sample->data+8)!=0x5fc080ffu))return 0;
 if(v->registered_transform_fade&&
    (w(sample->data)!=0x25fd0||w(sample->data+4)!=20000||w(sample->data+8)!=0x5fc080ffu))return 0;
 return 1;
}
/* R301.SES B0/B1 countdown and B2 cannon cue: exact authored finite
 * PCM descriptors. Birth source is authenticated separately; an issued voice
 * retains owned decoded PCM and follows the existing pending/age/stop mixer. */
/* REL35B4 is a fixed CORE5B PCM packet. Only the synchronous services
 * issuer authenticates birth; the queued voice keeps its own PCM lifetime. */
static int r301_mast_impact_pcm(const gh_se_voice_engine *s, const struct voice *v,
                                const uint8_t *sample_bytes)
{
  if (!v->registered_r301_positioned || v->model || v->source_owner || v->part_index != -1 ||
      v->requested_bank || v->info.bank || v->requested_program != 0x5b || v->info.program != 0x5b ||
      w(v->descriptor) != 0x005b0000u)
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(1099511628211);
  uint8_t current[48];
  gh_sound_span sample, tail;
  if (hash != UINT64_C(0x4ba4ba8fd03a6eea) || gh_audio_get_program(s->registry, 0, 0x5b, 0, current) ||
      memcmp(current, v->descriptor, 48) || gh_audio_sample_at(s->registry, 0, 64, &sample, &tail) ||
      sample.size != 16 || tail.size < 16 || w(sample.data) != 0x436f0u || w(sample.data + 4) != 18000u ||
      w(sample.data + 8) != 0x5fc080ffu || w(sample.data + 12))
    return 0;
  return !sample_bytes || !memcmp(sample_bytes, sample.data, 16);
}
static int r301_positioned_finite(const gh_se_voice_engine *s, const struct voice *v,
                                  const uint8_t *sample_bytes)
{
  const unsigned program = (unsigned)(uint16_t)v->requested_program;
  if (program == 0x5b)
    return r301_mast_impact_pcm(s, v, sample_bytes);
  if (!v->registered_r301_positioned || v->model || v->source_owner || v->part_index != -1 ||
      v->requested_bank != 2 || v->info.bank != 2 || program < 0xb0 || program > 0xb2 ||
      v->info.program != v->requested_program || w(v->descriptor) != (program << 16 | 2u))
    return 0;
  const char *archive = NULL;
  if (gh_audio_external_path(s->registry, 2, &archive) || strcmp(archive, "se/r301.afs"))
    return 0;
  static const uint64_t hashes[] = {UINT64_C(0xe0bebb3c3ebdad90), UINT64_C(0x13829b397bf704c7),
                                    UINT64_C(0x72b9c67738a13c36)};
  static const uint32_t offsets[] = {0x7b70, 0x95e0, 0x6850};
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(1099511628211);
  if (hash != hashes[program - 0xb0])
    return 0;
  uint8_t current[48];
  gh_sound_span sample, tail;
  if (gh_audio_get_program(s->registry, 2, (int16_t)program, 0, current) ||
      memcmp(current, v->descriptor, 48) ||
      gh_audio_sample_at(s->registry, 2, h(current + 4), &sample, &tail) || sample.size != 16 ||
      tail.size < 16 || w(sample.data) != offsets[program - 0xb0] || w(sample.data + 4) != 16000 ||
      w(sample.data + 8) != 0x5fc080ffu || w(sample.data + 12))
    return 0;
  return !sample_bytes || !memcmp(sample_bytes, sample.data, 16);
}
static int r801_positioned_finite(const gh_se_voice_engine*s,const struct voice*v,const uint8_t*sample_bytes)
{
 const int impact=v->requested_program==0x123;const uint8_t*d=v->descriptor;
 if(!v->registered_r801_positioned||v->model||v->source_owner||v->part_index!=-1||
    v->requested_bank!=2||v->info.bank!=2||(!impact&&v->requested_program!=0x11c)||
    v->info.program!=v->requested_program||w(d)!=((uint32_t)(uint16_t)v->info.program<<16|2u)||
    w(d+4)!=(impact?0x01000004u:0x01000003u)||w(d+8)!=0x264u||w(d+12)!=0x220000u||
    w(d+16)!=(impact?0x780078u:0x6e006eu)||w(d+20)!=0x5a0040u||w(d+24)!=(impact?0x80ff80u:0u)||
    w(d+28)!=0x60000u||w(d+32)!=0x60005u||w(d+36)||w(d+40)!=0xffffu||w(d+44))return 0;
 uint8_t current[48];gh_sound_span sample,tail;
 if(gh_audio_get_program(s->registry,2,v->info.program,0,current)||memcmp(current,d,48)||
    gh_audio_sample_at(s->registry,2,h(d+4),&sample,&tail)||sample.size!=16||tail.size<16||
    w(sample.data)!=(impact?0u:0xf750u)||w(sample.data+4)!=(impact?18000u:16000u)||
    w(sample.data+8)!=0x5fc080ffu||w(sample.data+12))return 0;
 return !sample_bytes||!memcmp(sample_bytes,sample.data,16);
}
/* CORE104 is the original finite start cue on a newly issued R301 ball.
 * Keep its captured DAT generation after the caller advances or detaches. */
static int r301_ball_core104_voice(const gh_se_voice_engine *s, const struct voice *v,
                                   const uint8_t *sample_bytes)
{
  const gh_object_view *r = &v->item_spawn_resource;
  if (!v->registered_r301_ball || v->requested_bank || v->requested_program != 0x104 || v->info.bank ||
      v->info.program != 0x104 || !v->object_factory || !v->object_handle || !v->finite_source_known ||
      r->kind != 0x3b2 || !r->file_extent_known || r->file_extent != 9440u ||
      r->bytes != v->finite_resource || v->finite_resource_bytes != 9440u ||
      !same_finite_source(&r->source, &v->finite_source) ||
      gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, 9440u))
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(1099511628211);
  if (w(v->descriptor) != 0x01040000u || hash != UINT64_C(0xe19f9cec3f99fc8b))
    return 0;
  uint8_t current[48];
  gh_sound_span sample, tail;
  if (gh_audio_get_program(s->registry, 0, 0x104, 0, current) || memcmp(current, v->descriptor, 48) ||
      gh_audio_sample_at(s->registry, 0, 129, &sample, &tail) || sample.size != 16 || tail.size < 16 ||
      w(sample.data) != 0x32030u || w(sample.data + 4) != 20000u || w(sample.data + 8) != 0x5fc080ffu ||
      w(sample.data + 12))
    return 0;
  return !sample_bytes || !memcmp(sample_bytes, sample.data, 16);
}
static int registered_finite_voice_profile(const gh_se_voice_engine *s,const struct voice *v,
 const uint8_t *sample_bytes)
{
 if(v->registered_r301_ball)return r301_ball_core104_voice(s,v,sample_bytes);
 if(v->registered_r301_positioned)return r301_positioned_finite(s,v,sample_bytes);
 if(v->registered_r801_positioned)return r801_positioned_finite(s,v,sample_bytes);
 if(!v->registered_finite_voice||!finite_voice_owner(s,v,v->finite_resource,v->finite_resource_bytes))return 0;
 uint8_t descriptor[48];gh_sound_span sample,tail;
 return !gh_audio_get_program(s->registry,v->info.bank,v->info.program,0,descriptor)&&
    !memcmp(descriptor,v->descriptor,48)&&finite_voice_parameters(s,v,&sample,&tail,NULL)&&
    sample.data==v->finite_sample&&tail.data==v->finite_sample_tail&&tail.size==v->finite_sample_tail_bytes&&
    !memcmp(sample.data,v->finite_sample_descriptor,16)&&
    (!sample_bytes||!memcmp(sample_bytes,v->finite_sample_descriptor,16));
}
/* Original218258 announces selector12 after its genuine take-off C1.
 * This direct flags10 caller has no literal SEQ record to borrow. */
static int registered_retreat_announcement(const struct voice *v)
{
 if(!v->direct_request||v->part_index!=-1||v->requested_program!=10||
    !v->model||!gh_enemy_entry_has_registered_transform_resource(v->model->enemy_entry))return 0;
 const gh_enemy_entry *e=v->model->enemy_entry;const gh_object_view *r=&e->resource;
 const gh_actor_motion *m=v->model->motion_owner;const uint8_t *a=v->model->root.bytes;
 if(!m||!a||h(a+0x2f4)!=0x1200||a[0x2f6]||a[0x2f7]>3||h(a+0x424)||
    !m->bound||!m->complete||!m->sequence_valid||m->b.model!=v->model||
    m->b.work!=e->b.work||m->b.resource!=r->bytes||m->b.resource_bytes!=r->file_extent||
    m->motion.bytes!=r->bytes||m->motion.size!=r->file_extent||
    m->b.borrowed_resource_owner||m->b.borrowed_resource_entry||m->b.borrowed_resource_pools||
    m->b.borrowed_resource_handle||m->b.borrowed_resource_snapshot_known)return 0;
 const gh_actor_motion_invocation *c=&m->original_call;
 return c->complete&&c->release_previous&&c->model==v->model&&
    c->work==e->b.work&&c->resource==r->bytes&&c->resource_bytes==r->file_extent&&
    c->motion_offset==m->motion.offset&&c->candidate_offset==m->sequence_offset&&
    c->start_frame_bits==m->start_frame_bits&&c->blend_frames==2&&m->blend_frames==2&&
    c->flags==m->flags&&gh_actor_motion_registered_transform_retreat(&m->b,
      c->motion_offset,c->candidate_offset,c->start_frame_bits,c->blend_frames,c->flags);
}
/* Original23C5F4 ->2744E0 is a direct cue after root/chooser. The chooser
 * can already have changed selector6B; its completed C1 still owns the cue. */
static int registered_sixb_cue(const struct voice *v)
{
 if(!v->direct_request||v->part_index!=-1||
    (v->requested_program!=10&&v->requested_program!=11)||!v->model||
    !gh_enemy_entry_has_registered_transform_resource(v->model->enemy_entry))return 0;
 const gh_actor_motion *m=v->model->motion_owner;const uint8_t *a=v->model->root.bytes;
 return m&&a&&!h(a+0x424)&&m->b.model==v->model&&
    gh_actor_motion_bound_transform_recovery(m);
}
static void bind_finite_voice(gh_se_voice_engine *s,struct voice *v,const gh_sequence_sound_proof *origin)
{
 /* A8 local26 is AFD0, not internal PCM sample0. */
 if(v->registered_r301_ball)return; /* Already captured by the exact2098 producer. */
 if(v->registered_r801_a8&&v->requested_program==38)return;
#ifdef GH_NATIVE_STARTUP_QA
#define FINITE_STAGE(n) (v->qa_finite_stage=(n))
#else
#define FINITE_STAGE(n) ((void)0)
#endif
 FINITE_STAGE(1);
 const gh_enemy_entry *em0f_borrow=origin&&em0f_player0c_sequence_voice(v,origin,NULL)&&v->model->motion_owner?
     v->model->motion_owner->b.borrowed_resource_entry:NULL;
 const gh_enemy_entry *r704_borrow=origin?r704_player_hold_sound_birth(v,origin):NULL;
 const gh_enemy_entry *r804_borrow = origin ? r804_player17_sound_birth(v, origin) : NULL;
 const gh_enemy_entry *r501_borrow = origin ? r501_pl_long_birth(v, origin) : NULL;
 const int r700_sink_sequence=origin&&r700_player37_sequence_voice(v,origin,NULL);
 const int selected=(int)v->info.program-v->requested_program;
 if (v->registered_finite_voice ||
     (!r501_borrow && !r704_borrow && !r804_borrow && !em0f_borrow && !r700_sink_sequence &&
      !r700_em0d25_finite_voice(v, origin, NULL) && !em26_32_voice(v, origin, NULL) &&
      (v->requested_bank != v->info.bank || selected < 0 || selected > (int)v->variants)))
   return;
 const uint8_t *resource=NULL;size_t bytes=0;
 FINITE_STAGE(2);
 if((!origin&&r700_player37_voice(v,NULL))||r700_sink_sequence){
   resource=v->model->motion_owner->b.resource;bytes=1990496u;v->registered_r700_player37=r700_sink_sequence?2:1;
 }else if(v->registered_r200_em1a_combat&&r200_em1a_combat_live(v)){
   resource=v->finite_resource;bytes=v->finite_resource_bytes;
 }else if(v->registered_r200_em1a_wait&&r200_em1a_group_wait_live(v)){
   resource=v->finite_resource;bytes=v->finite_resource_bytes;
 }else if(v->registered_r101_em0f_local&&r101_em0f_local_live(v)){
   resource=v->finite_resource;bytes=v->finite_resource_bytes;
 }else if (em0f_borrow) {
   if ((v->em0f_player0c_entry &&
        (v->em0f_player0c_entry != em0f_borrow || v->em0f_player0c_handle != em0f_borrow->handle)) ||
       (v->finite_source_known && !same_finite_source(&v->finite_source, &em0f_borrow->resource.source)))
     return;
   v->em0f_player0c_entry = em0f_borrow;
   v->em0f_player0c_pools = em0f_borrow->b.pools;
   v->em0f_player0c_handle = em0f_borrow->handle;
   v->em0f_player0c_root = v->model->root.bytes;
   v->finite_source = em0f_borrow->resource.source;
   v->finite_source_known = 1;
   resource = em0f_borrow->resource.bytes;
   bytes = em0f_borrow->resource.file_extent;
 } else if (r501_borrow) {
   if ((v->r501_pl_long_entry &&
        (v->r501_pl_long_entry != r501_borrow || v->r501_pl_long_handle != r501_borrow->handle)) ||
       (v->finite_source_known && !same_finite_source(&v->finite_source, &r501_borrow->resource.source)))
     return;
   v->r501_pl_long_entry = r501_borrow;
   v->r501_pl_long_pools = r501_borrow->b.pools;
   v->r501_pl_long_handle = r501_borrow->handle;
   v->r501_pl_long_root = v->model->root.bytes;
   v->finite_source = r501_borrow->resource.source;
   v->finite_source_known = 1;
   resource = r501_borrow->resource.bytes;
   bytes = r501_borrow->resource.file_extent;
 } else if (r704_borrow) {
   if ((v->r704_player_hold_entry &&
        (v->r704_player_hold_entry != r704_borrow || v->r704_player_hold_handle != r704_borrow->handle)) ||
       (v->finite_source_known && !same_finite_source(&v->finite_source, &r704_borrow->resource.source)))
     return;
   v->r704_player_hold_entry = r704_borrow;
   v->r704_player_hold_pools = r704_borrow->b.pools;
   v->r704_player_hold_handle = r704_borrow->handle;
   v->r704_player_hold_root = v->model->root.bytes;
   v->finite_source = r704_borrow->resource.source;
   v->finite_source_known = 1;
   resource = r704_borrow->resource.bytes;
   bytes = r704_borrow->resource.file_extent;
 } else if (r804_borrow) {
   if (v->r804_player17_entry &&
       (v->r804_player17_entry != r804_borrow || v->r804_player17_handle != r804_borrow->handle))
     return;
   if (v->finite_source_known && !same_finite_source(&v->finite_source, &r804_borrow->resource.source))
     return;
   v->r804_player17_entry = r804_borrow;
   v->r804_player17_pools = r804_borrow->b.pools;
   v->r804_player17_handle = r804_borrow->handle;
   v->r804_player17_root = v->model->root.bytes;
   v->finite_source = r804_borrow->resource.source;
   v->finite_source_known = 1;
   resource = r804_borrow->resource.bytes;
   bytes = r804_borrow->resource.file_extent;
 } else if (origin && om350_sequence_origin(v, origin)) {
   const gh_om_object *o = om350_voice_live(v);
   if (!o)
     return;
   resource = o->resource.bytes;
   bytes = o->resource.file_extent;
 } else if (origin) {
   /* Original2C85BC maps authored CORE AA/AE through the captured floor.
   * Keep the authenticated SEQ producer and its original program distinct
   * from the normalized request; never reinterpret it as a direct cue. */
   const int literal = origin->source_program == origin->program;
   const int normalized = gh_actor_sequence_core_footstep_base(origin);
   const int mapped_core = normalized >= 0 && normalized == origin->program;
   const gh_actor_motion *step_owner = v->model ? v->model->motion_owner : NULL;
   const int r202_run_step = r202_locomotion_step(v, origin);
   /* An AA/AE cue can still be issued by the preceding navigation
    * C1 after 218C48 selects a new move. Use that same authenticated
    * source for the local-program gate and finite sample lifetime. */
   const int boss_step = boss_step_origin(v, origin) || r700_native_footstep_voice(v, origin, NULL);
   const int a9_ground = r801_a9_ground(v, origin);
   const int r701_room_entry=origin->source_bank==2&&
       (r701_em26_entry_voice(v,origin,NULL)||r506_entry_room_voice(v,origin,NULL));
   const int r204_weapon=r204_3b7_armed_voice(v,origin,NULL);
   v->registered_r701_entry_room=(uint8_t)r701_room_entry;
   v->registered_r801_a9 = (uint8_t)a9_ground;
   const int r202_step =
       origin->source_program == 0xae && step_owner && v->request_key == &step_owner->pending_sound &&
       ((origin->record_index == 3 && gh_actor_motion_bound_r202_entry(step_owner) &&
         v->model->root.bytes[0x2f6] != 3 && h(step_owner->pending_sound.sequence_record) == 24) ||
        (!origin->record_index && r202_jump_cue(step_owner, 1) &&
         h(step_owner->pending_sound.sequence_record) == 1));
   const int local_step =
       origin->model == v->model && !origin->source_bank && origin->bank == 1 &&
       (origin->source_program == 0xaa || origin->source_program == 0xae) && v->model && v->model->work &&
       v->model->root.bytes && v->model->root.size >= 0x568 &&
       (r500_em0e_turn_voice(v, origin, NULL) ||
        r301_em0c_wait_voice(v, origin, NULL) || r301_em0c_grab_voice(v, origin, NULL) ||
        r301_em0c_reverse44_voice(v, origin, NULL) || r301_em0c_step_voice(v, origin, NULL) ||
        r301_em0c_attack_voice(v, origin, NULL) || r403_em06_jump_voice(v, origin, NULL) || r403_em06_follow_voice(v, origin, NULL) ||
        r301_em0c_jump_voice(v, origin, NULL) || r303_em78_attack_voice(v, origin, NULL) ||
        em60_charge1a_pcm(v,origin,NULL) ||
        r504_em60_melee15_voice(v, origin, NULL) || r202_step || r202_run_step || boss_step ||
        r204_far_attack_voice(v, origin, NULL) || r204_md0_attack_voice(v, origin, NULL) ||
        r204_3b7_armed_voice(v, origin, NULL) ||
        (v->registered_transform_step && registered_transform_step_live(v)) ||
        r508_arrival_local_step(v, origin) || em26_32_voice(v, origin, NULL) ||
        r700_em0d25_finite_voice(v, origin, NULL) || r303_em78_wait_voice(v, origin, NULL) ||
        r304_guard20_entry_voice(v, origin, NULL) || r701_family_grab_voice(v, origin, NULL) ||
        r702_em01_family_voice(v, origin, NULL) || r702_em25_melee_voice(v, origin, NULL) ||
        r702_em24_melee_voice(v, origin, NULL) || r702_md2_melee_voice(v, origin, NULL) ||
        r702_ordinary_voice(v, origin, NULL) || r702_arrival_voice(v, origin, NULL) ||
        r702_md2_turn_local17(v, origin, NULL) || r506_family_voice(v, origin, NULL) ||
        r506_turn_local17(v, origin, NULL) || r805_entry_voice(v, origin, NULL) ||
        r805_attack_voice(v, origin, NULL) || r704_hold5e_voice(v, origin, NULL) ||
        r804_entry_voice(v, origin, NULL) || r804_melee_voice(v, origin, NULL) ||
        r804_locomotion_voice(v, origin, NULL) ||
        (v->model->work->room == 0x203 && h(v->model->root.bytes + 0x2fe) == 0x206 &&
         w(v->model->root.bytes + 0x564) == 0x20b)) &&
       !h(v->model->root.bytes + 0x424) && origin->program == 0x11 && v->info.bank != 0;
   if ((origin->source_bank != 0 && origin->source_bank != 1 && !a9_ground && !r701_room_entry &&
        !v->registered_r801_a8) ||
       origin->source_flags || origin->variations ||
       (!literal && !mapped_core && !local_step && !r204_weapon &&
         !(origin->source_program==0x114 && origin->program==0x113 &&
           r301_armed47_voice(v,origin,NULL))) ||
       origin->program != v->requested_program ||
       (origin->source_bank == 1 ? origin->bank != 1
                                 : (!local_step && !a9_ground && !r701_room_entry && !r204_weapon &&
                                    !v->registered_r801_a8 && (origin->bank != 0 || v->info.bank != 0))))
     return;
   v->registered_boss_step = (uint8_t)(boss_step && local_step);
   FINITE_STAGE(3);
   const gh_actor_motion *motion = v->model->motion_owner;
   gh_motion_view view;
   resource = origin->resource;
   bytes = origin->resource_bytes;
   if (!motion || !motion->bound || !motion->complete || !motion->sequence_valid ||
       motion->b.model != v->model || motion->b.work != v->model->work || motion->b.resource != resource ||
       motion->b.resource_bytes != bytes || motion->motion.bytes != resource ||
       motion->motion.size != bytes || motion->sequence_offset != origin->sequence_offset ||
       motion->b.borrowed_resource_owner || motion->b.borrowed_resource_entry ||
       motion->b.borrowed_resource_pools || motion->b.borrowed_resource_handle ||
       gh_motion_open_mtb3(resource, bytes, motion->motion.offset, &view))
     return;
 } else if (v->requested_bank == 2 && v->requested_program == 0xc8 && v->model && v->model->work &&
            v->model->work->room == 0x305) {
   const gh_om_factory *factory = NULL;
   const gh_om_object *o = r305_bark_source(v, &factory);
   if (!o)
     return;
   if (v->finite_source_known && (!same_finite_source(&v->finite_source, &o->resource.source) ||
                                  v->object_factory != factory || v->object_handle != o->handle))
     return;
   v->object_factory = factory;
   v->object_handle = o->handle;
   resource = o->resource.bytes;
   bytes = o->resource.file_extent;
   v->finite_source = o->resource.source;
   v->finite_source_known = 1;
 } else {
   /* Genuine direct calls have no claimed SEQ. Their existing typed model
   * and bank owner certify the same platform operation, without an AI gate. */
   /* Curve flags10 otherwise requires the original SEQ producer. The
   * authenticated218258 launch announcement is the bounded direct caller. */
   if (h(v->descriptor + 14) == 0x10 && !registered_retreat_announcement(v) && !registered_sixb_cue(v) && !v->registered_r204_3b7_room_cue)
     return;
   if (!gh_enemy_entry_model_is_registered(v->model))
     return;
   resource = v->model->enemy_entry->resource.bytes;
   bytes = v->model->enemy_entry->resource.file_extent;
 }
 gh_sound_span sample,tail;
 FINITE_STAGE(4);
 if(!finite_voice_owner(s,v,resource,bytes))return;
 FINITE_STAGE(5);
 if(!finite_voice_parameters(s,v,&sample,&tail,origin))return;
 FINITE_STAGE(6);
 /* Direct finite calls arrive here without a SEQ birth witness. Capture
  * once; a later valid registration at the same address cannot renew it. */
 if(!v->finite_source_known&&!v->registered_r700_player37){v->finite_source=v->model->enemy_entry->resource.source;v->finite_source_known=1;}
 if (!origin && r103_md2_jump_voice_birth(v)) {
   v->registered_r103_md2_jump_air = 1;
   v->r103_md2_jump_handle = v->model->enemy_entry->handle;
   v->r103_md2_jump_resource = v->model->enemy_entry->resource;
 }
 if (!origin && r103_twin_death_voice_birth(v)) {
   v->registered_r103_twin_death = 1;
   v->r103_twin_death_handle = v->model->enemy_entry->handle;
   v->r103_twin_death_resource = v->model->enemy_entry->resource;
 }
 if(r300_md3_attack_voice(v,origin,NULL)){v->registered_r300_md3_attack=1;v->r300_md3_attack_handle=v->model->enemy_entry->handle;}
 if(r300_245_melee_voice(v,origin,NULL)){v->registered_r300_245_melee=1;v->r300_245_melee_handle=v->model->enemy_entry->handle;}
 if(r300_md1_wait_voice(v,origin,NULL)){v->registered_r300_md1_wait=1;v->r300_md1_wait_handle=v->model->enemy_entry->handle;}
 v->registered_r700_native_front=(uint8_t)r700_native_front_voice(v,origin,NULL);
 v->registered_r303_attack=(uint8_t)r303_em78_attack_voice(v,origin,NULL);
 v->registered_r504_ranged23=(uint8_t)r504_em60_ranged23_voice(v,origin,NULL);
 v->registered_em60_charge1a=(uint8_t)em60_charge1a_pcm(v,origin,NULL);
 v->registered_r504_melee15=(uint8_t)r504_em60_melee15_voice(v,origin,NULL);
 v->registered_finite_voice=1;v->finite_resource=resource;v->finite_resource_bytes=bytes;
 v->finite_sample=sample.data;v->finite_sample_tail=tail.data;v->finite_sample_tail_bytes=tail.size;
 memcpy(v->finite_sample_descriptor,sample.data,16);
#undef FINITE_STAGE
}

/* 2871F0 binds EMA2's poison-death row118/11C with t1=0,
 * start0/blend0/flags0. Admit its authored landing only with that completed
 * invocation on the same published owner/resource/work. */
static int ema2_poison_landing_motion(const gh_actor_model *model)
{
 if(!gh_enemy_entry_model_is_registered_heavy(model))return 0;
 const uint8_t *a=model->root.bytes;const gh_actor_motion *m=model->motion_owner;
 const gh_object_view *r=&model->enemy_entry->resource;
 if(w(a+0x564)!=0x2a2||h(a+0x54a)||w(a+0x2f4)!=0x00030500u||
    !m||m->b.model!=model||m->b.work!=model->work||m->b.resource!=r->bytes||
    m->b.resource_bytes!=r->file_extent||r->file_extent<0x120||
    !m->bound||!m->complete||!m->sequence_valid||m->motion.bytes!=r->bytes||
    m->motion.size!=m->b.resource_bytes||m->motion.offset!=w(r->bytes+0x118)||
    m->sequence_offset!=w(r->bytes+0x11c)||m->flags||m->start_frame_bits||m->blend_frames)return 0;
 const gh_actor_motion_invocation *c=&m->original_call;
 return c->complete&&c->model==model&&c->work==model->work&&c->resource==r->bytes&&
    c->resource_bytes==r->file_extent&&c->motion_offset==m->motion.offset&&
    c->candidate_offset==m->sequence_offset&&!c->start_frame_bits&&!c->blend_frames&&
    !c->flags&&c->release_previous==1;
}

/* 251620 and 2519F8 consume the first SEQ record of the two wall clips.
 * Keep the published model/resource generation through deferred playback
 * even when the issuing C1 has already been replaced by recovery. */
static int r104_wall_sequence_live(const struct voice *v)
{
 const gh_actor_model *m=v->model;
 return v->source_owner&&v->part_index==-1&&m&&m->work&&v->finite_source_known&&
    gh_enemy_entry_model_has_registered_resource(m)&&
    gh_enemy203_is_r104_entry(&m->enemy_entry->request,m->work->room)&&
    v->sequence_resource==m->enemy_entry->resource.bytes&&
    same_finite_source(&m->enemy_entry->resource.source,&v->finite_source);
}
static int transform_sequence_live(const struct voice *v)
{
 const gh_actor_model *model=v->model;
 if(!v->source_owner||v->part_index!=-1||
    !model||!v->finite_source_known||!gh_enemy_entry_model_is_registered(model))return 0;
 const gh_enemy_entry *e=model->enemy_entry;
 return gh_enemy_entry_has_registered_transform_resource(e)&&
    e->resource.bytes==v->sequence_resource&&same_finite_source(&e->resource.source,&v->finite_source);
}

/* CORE B4 is the attached impact of the original knockdown motions. */
/* Original25EABC chooses F0C/F14, one literal COREB4 at28/22.
 * Birth uses the synchronous own-MD3 C1; the ordinary finite resource
 * receipt below keeps the submitted PCM alive after C1/reaction changes. */
#include "se_voice_r204_unarmed_death.inc"
#include "se_voice_r201_pair_death.inc"
static int r200_em1a_square_death_b4_birth(const struct voice *v)
{
  const gh_actor_model *m = v->model;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  gh_sequence_sound_proof o = {0};
  if (!t || v->direct_request || !v->source_owner || v->part_index != -1 || v->requested_bank ||
      v->requested_program != 0xb4 || v->request_key != &t->pending_sound ||
      !gh_r200_em1a_square_death_bound(t) ||
      !gh_actor_motion_sequence_sound_proof((const gh_motion_sound_request *)v->request_key, &o) ||
      o.model != m || o.resource != t->b.resource || o.resource_bytes != t->b.resource_bytes ||
      o.sequence_offset != t->sequence_offset || o.source_bank || o.source_program != 0xb4 ||
      o.source_flags || o.variations || o.bank || o.program != 0xb4)
    return 0;
  const int first = t->motion.offset == w(t->b.resource + 0x1338);
  const unsigned count = first ? 2u : 1u;
  static const uint8_t a[24] = {29, 0, 0xb4, 0, 0, 0, 0, 0, 0, 0,   0, 0,
                                44, 0, 0xb4, 0, 0, 0, 0, 0, 0, 128, 0, 0};
  static const uint8_t b[12] = {19, 0, 0xb4, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  const uint8_t *literal = first ? a : b;
  const size_t at = t->sequence_offset, n = t->b.resource_bytes;
  if (o.record_index >= count || at > n || n - at < 0x20)
    return 0;
  const uint8_t *seq = t->b.resource + at;
  const unsigned off = h(seq + 12);
  return !memcmp(seq, "SEQ\0", 4) && seq[0x1a] == 1 && h(seq + 14) == count && off >= 0x20 &&
         off <= n - at && n - at - off >= 12u * count && !memcmp(seq + off, literal, 12u * count) &&
         !memcmp(t->pending_sound.sequence_record, literal + 12u * o.record_index, 12);
}
static int r101_md3_square_death_b4_birth(const struct voice *v)
{
  const gh_actor_model *m = v->model;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  gh_sequence_sound_proof o = {0};
  if (!e || !t || v->direct_request || !v->source_owner || v->part_index != -1 || v->requested_bank ||
      v->requested_program != 0xb4 || v->request_key != &t->pending_sound ||
      !gh_r101_md3_square_death_resource(&t->b) ||
      !gh_actor_motion_sequence_sound_proof((const gh_motion_sound_request *)v->request_key, &o) ||
      o.model != m || o.resource != e->resource.bytes || o.resource_bytes != e->resource.file_extent ||
      o.sequence_offset != t->sequence_offset || o.record_index || o.source_bank ||
      o.source_program != 0xb4 || o.source_flags || o.variations || o.bank || o.program != 0xb4)
    return 0;
  const unsigned row = gh_r101_md3_square_death_row(t);
  if (row != 0xf0c && row != 0xf14)
    return 0;
  const uint8_t literal[12] = {(uint8_t)(row == 0xf0c ? 28 : 22), 0, 0xb4, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  if (o.sequence_offset > o.resource_bytes || o.resource_bytes - o.sequence_offset < 0x2c)
    return 0;
  const uint8_t *seq = o.resource + o.sequence_offset;
  return h(seq + 12) == 0x20 && h(seq + 14) == 1 && !memcmp(seq + 0x20, literal, 12) &&
         !memcmp(t->pending_sound.sequence_record, literal, 12);
}
#include "se_voice_r408_ema3_death.inc"
static int core_knockdown_profile(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 if(!v->source_owner||bank||program!=180||v->requested_bank||v->requested_program!=180||
    v->part_index!=-1||w(p)!=0x00b40000u)return 0;
 if (r408_ema3_death_b4_finite(v) || r201_pair_death_b4_birth(v) ||
     (v->registered_r201_pair_death && r201_pair_death_live(v)) ||
     r204_unarmed_death_b4_birth(v) ||
     (v->registered_r204_unarmed_death && r204_unarmed_death_voice_live(v)) || r204_3b7_death_b4_birth(v) ||
     r200_em1a_square_death_b4_birth(v) || r101_md3_square_death_b4_birth(v)) {
   /* The exact registered F0C/F14 literal above owns this same COREB4. */
 } else if (v->sequence_r102_wall) {
   if (!v->sequence_landing_impact || !r102_wall_sequence_live(v))
     return 0;
 } else if (v->sequence_late_wall) {
   if (!v->sequence_landing_impact || !late_wall_sequence_live(v))
     return 0;
 } else if (v->sequence_r104_wall) {
   if (!v->sequence_landing_impact || !r104_wall_sequence_live(v))
     return 0;
 } else if (v->sequence_transform_wall) {
   if (!v->sequence_landing_impact || !transform_sequence_live(v))
     return 0;
 } else if (v->model && v->sequence_landing_impact && gh_enemy_entry_model_is_registered_heavy(v->model)) {
   const gh_title_player_view *root = &v->model->root;
   const gh_actor_motion *motion = v->model->motion_owner;
   if (!ema2_poison_landing_motion(v->model) &&
       (w(root->bytes + 0x564) != 0x2a2 || h(root->bytes + 0x54a) ||
        w(root->bytes + 0x2f4) != 0x00010102u || !motion || motion->b.model != v->model ||
        motion->b.resource != v->sequence_resource || motion->b.resource_bytes < 0x138 ||
        motion->motion.offset != w(motion->b.resource + 0x130) ||
        motion->sequence_offset != w(motion->b.resource + 0x134)))
     return 0;
 } else if (v->model) {
   const gh_title_player_view *root = &v->model->root;
   if (!root->bytes || root->size < 0x642 || root->original_vtable214 != 0x4479c8)
     return 0;
   const int arena_counter = r103_em00_voice_actor(v) && h(root->bytes + 0x2f4) == 0x1d01;
   const int arena_knockdown =
       ((r103_em00_voice_actor(v) || r103_em03_voice_actor(v) || r103_em0a_voice_actor(v)) &&
        h(root->bytes + 0x2f4) == 0x0701) ||
       (r103_em0a_voice_actor(v) &&
        ((h(root->bytes + 0x2f4) == 0x7500 && root->bytes[0x2f6] == 3) ||
         (h(root->bytes + 0x2f4) == 0x1900 && root->bytes[0x2f6] == 7 && !root->bytes[0x2f7]) ||
         (h(root->bytes + 0x2f4) == 0x0102 && root->bytes[0x2f6] == 1 && !h(root->bytes + 0x54a))));
   const unsigned state = h(root->bytes + 0x2f4);
   const int boss_knockdown =
       r103_boss_voice_actor(v) &&
       ((!h(root->bytes + 0x54a) && (state == 0x0701 || (state == 0x0102 && root->bytes[0x2f6] == 1))) ||
        (v->sequence_landing_impact && registered_em14_reaction_voice(v, 1, 0x701) &&
         v->sequence_resource == v->model->enemy_entry->resource.bytes));
   /* EM1A uses CORE B4 in wall-fall rows 12A8/12C8 and death rows 1390/1398. */
   const uint8_t *actor = root->bytes;
   const int r200_wall_death = v->model->work && v->model->work->room == 0x200 && root->size >= 0x17b8 &&
                               h(actor + 0x2fe) == 0x201 && w(actor + 0x564) == 0x21a &&
                               !h(actor + 0x640) && !actor[0x1650] && !h(actor + 0x54a) &&
                               w(actor + 0x17b4) == 80 &&
                               ((state == 0x0401 && actor[0x2f6] == 5 && actor[0x2f7] <= 1) ||
                                (state == 0x0102 && actor[0x2f6] == 1 && !actor[0x2f7]));
   if (!arena_counter && !arena_knockdown && !boss_knockdown && !r200_wall_death &&
       !v->sequence_arena_wall && h(actor + 0x2fe) != 0x202)
     return 0;
   const uint32_t dep = w(root->bytes + 0x564);
   const unsigned stamp = h(root->bytes + 0x640);
   const int stamp8_death = dep == 0x200 && stamp == 8 && v->model->work && v->model->work->room == 0x100 &&
                            h(root->bytes + 0x2f4) == 0x0701 && !h(root->bytes + 0x54a);
   const uint8_t *em0a = r102_em0a_voice_actor(v);
   const int default_fall =
       v->sequence_default_knockdown &&
       default_knockdown_resource(v->model, v->sequence_resource, v->default_knockdown_resource_bytes);
   if (v->sequence_default_knockdown && !default_fall)
     return 0;
   const int sequence_landing = (v->sequence_landing_impact || default_fall) &&
                                gh_enemy_entry_model_is_registered(v->model) &&
                                v->model->enemy_entry->resource.bytes == v->sequence_resource;
   const int gate_blowaway =
       em0a && ((h(em0a + 0x2f4) == 0x0801 && em0a[0x2f6] == 3 && em0a[0x2f7] == 2) ||
                (h(em0a + 0x2f4) == 0x0102 && em0a[0x2f6] == 1 && !em0a[0x2f7] && !h(em0a + 0x54a)));
   const uint8_t *em03 = r102_voice_actor(v);
   const int east_counter = em03 && dep == 0x200 && stamp == 3 && em03[0x1650] == 1 &&
                            h(em03 + 0x2f4) == 0x1d01 && em03[0x2f6] == 1 && em03[0x2f7] == 1;
   const int gate_em03 = em03 && dep == 0x203 && stamp == 8 && !em03[0x1650] && h(em03 + 0x2f4) == 2 &&
                         em03[0x2f6] == 1 && !em03[0x2f7] && !h(em03 + 0x54a);
   /* EM02.DAT 338/340 authored CORE B4 at frame27/17, original 25E790. */
   const gh_actor_motion *area11_motion = v->model->motion_owner;
   const int area11_em02_death = em03 && dep == 0x202 && stamp == 0x17 && root->size >= 0x17b8 &&
                                 !em03[0x1650] && w(em03 + 0x16c4) == 2 && h(em03 + 0x2f4) == 2 &&
                                 em03[0x2f6] == 1 && !em03[0x2f7] && !h(em03 + 0x54a) &&
                                 w(em03 + 0x17b4) == 3 && gh_enemy_entry_model_is_registered(v->model) &&
                                 area11_motion && area11_motion->b.model == v->model &&
                                 area11_motion->b.resource == v->model->enemy_entry->resource.bytes &&
                                 area11_motion->b.resource_bytes >= 0x348 &&
                                 (area11_motion->sequence_offset == w(area11_motion->b.resource + 0x33c) ||
                                  area11_motion->sequence_offset == w(area11_motion->b.resource + 0x344));
   const int at3_death = ((dep == 0x202 && stamp == 32) || (dep == 0x200 && stamp == 31)) &&
                         v->model->work && v->model->work->room == 0x100 && root->size >= 0x16c8 &&
                         !root->bytes[0x1650] && !w(root->bytes + 0x16c4) &&
                         h(root->bytes + 0x2f4) == 0x0701 && root->bytes[0x2f6] == 1 &&
                         !h(root->bytes + 0x54a);
   const int north_death = dep == 0x203 && stamp == 11 && v->model->work && v->model->work->room == 0x100 &&
                           root->size >= 0x16c8 && root->bytes[0x1650] == 5 &&
                           w(root->bytes + 0x16c4) == 6 && state == 0x0701 && root->bytes[0x2f6] == 1 &&
                           !root->bytes[0x2f7] && !h(root->bytes + 0x54a);
   const uint8_t *north = r100_stamp10_heavy_recoil_voice_actor(v);
   const int north_floor =
       north && !north[0x2f7] &&
       ((state == 0x0301 && north[0x2f6] == 3) || (state == 0x0401 && north[0x2f6] == 5) ||
        (state == 0x0102 && north[0x2f6] == 1));
   if (!arena_counter && !arena_knockdown && !boss_knockdown && !r200_wall_death && !north_floor &&
       !r100_stamp31_counter_voice_actor(v) && !r105_escape_counter_clip(v) &&
       !((dep == 0x203 && stamp == 19) || (dep == 0x200 && stamp == 20) || r100_em0a_formation_source(v) ||
         stamp8_death || at3_death || north_death || sequence_landing || gate_blowaway || gate_em03 ||
         area11_em02_death || east_counter || r102_seven_standing_death_voice(v)))
     return 0;
 } else if (!v->combat_profile)
   return 0;
 if(w(p+4)!=0x0420006cu||w(p+8)!=0x25a||w(p+12)!=0x00200000u||
    w(p+16)!=0x00640064u||w(p+20)!=0x005a0040u||w(p+24)!=0x0080ff80u||
    w(p+28)!=0x00010000u||w(p+32)!=0x00060005u||w(p+36)!=0x301||
    w(p+40)!=0xffff||w(p+44))return 0;
 return !sample||(w(sample)==0xe6d0&&w(sample+4)==16000&&
    w(sample+8)==0x5fc080ffu&&!w(sample+12));
}

static int player_fall_voice_model(const struct voice *v)
{
 return v->source_owner&&v->model&&v->model->root.bytes&&v->model->root.size>=0x300&&
    v->model->root.original_vtable214==0x41d220&&h(v->model->root.bytes+0x2fe)==0x100;
}

/* Actual 129718 arg5 enters PL00 D01; 11CEE8 binds EM20 row1DA0. */
static int devil_held_player_voice(const struct voice *v)
{
 return player_fall_voice_model(v)&&v->part_index==-1&&v->model->work&&
    v->model->root.size>=0x1660&&
    (v->model->work->room==0x100||(v->model->native_identity==v->model&&
     v->model->bound&&v->model->parts_ready&&w(v->model->root.bytes+0x214)==0x41d220))&&
    w(v->model->root.bytes+0x2f4)==0x00010d01u;
}

/* R100 Devil Init calls CORE 05 with the canonical EM20 root. The original
 * descriptor starts in positional mode 2, without a SEH/reverb request. */
static int r100_devil_spawn_cue(const struct voice *v,const uint8_t *p)
{
 const gh_actor_model *model=v->model;
 if(!v->source_owner||v->part_index!=-1||v->requested_bank||v->requested_program!=5||
    v->info.bank||v->info.program!=5||v->info.position_mode!=2||!model||!model->work||
     !model->root.bytes||model->root.size<=0x1651||
    model->root.original_vtable214!=0x4479c8)return 0;
 const uint8_t *actor=model->root.bytes;
 if(model->enemy_entry||v->registered_transform_spawn){
  /* Original2042E0 requests this direct cue from the registered own220
   * constructor. A failed native claim keeps its original source identity. */
  if(!v->direct_request||!gh_enemy_entry_has_registered_transform_resource(model->enemy_entry)||
     (v->registered_transform_spawn&&
      (v->counter_resource!=model->enemy_entry->resource.bytes||
       v->counter_resource_bytes!=model->enemy_entry->resource.file_extent)))return 0;
  if(v->registered_transform_spawn){
   const gh_object_source_witness *captured=&v->transform_spawn_source;
   const gh_object_source_witness *current=&model->enemy_entry->resource.source;
   if(current->owner!=captured->owner||current->bytes!=captured->bytes||
      current->size!=captured->size||current->owner_identity!=captured->owner_identity||
      current->generation!=captured->generation||current->kind!=captured->kind)return 0;
  }
 }else if(model->work->room!=0x100||w(actor+0x1644)!=0x400000||actor[0x1651]!=0xff)return 0;
 /* 2042E0 uses CORE05 for both 220 and 221. The registered entry
  * above verifies its own MD/TM3 pair before selecting this descriptor. */
 const uint32_t dependency=model->enemy_entry?model->enemy_entry->request.dependency_kind:0x220;
 return h(actor+0x2fe)==0x220&&w(actor+0x564)==dependency&&
    w(p)==0x00050000&&w(p+4)==0x00310000&&w(p+8)==0x272&&
    w(p+0xc)==0x00220000&&w(p+0x10)==0x007f007f&&w(p+0x14)==0x005a0040&&
    !w(p+0x18)&&!w(p+0x1c)&&w(p+0x20)==4&&!w(p+0x24)&&!w(p+0x28)&&!w(p+0x2c);
}

/* Full HP emits CORE 3D once. The lower-HP sequences have four
 * separately timed records. Verify the actual callback at enqueue. */
static int transform_ranged_origin(const gh_actor_model *model,const void *key,
 const gh_sequence_sound_proof *origin)
{
 const gh_actor_motion *motion=model->motion_owner;
 if(!motion||!origin||origin->model!=model||key!=&motion->pending_sound||
    origin->source_bank||origin->source_program!=0x3d||origin->source_flags||origin->variations||
    origin->bank||origin->program!=0x3d||origin->sequence_offset!=motion->sequence_offset||
    origin->resource!=motion->b.resource||origin->resource_bytes!=motion->b.resource_bytes||
    !model->root.bytes||model->root.size<0x2f8||w(model->root.bytes+0x2f4)!=0x02012300)return 0;
 const unsigned effect=gh_actor_motion_transform_ranged_effect(motion);
 const size_t i=origin->record_index;
 const unsigned frame=h(motion->pending_sound.sequence_record);
 if(effect==0x42||effect==0x43)return i==3&&frame==22;
 static const uint8_t frames[2][4]={{26,43,61,77},{25,43,61,76}};
 return (effect==0x44||effect==0x45)&&i>=1&&i<=4&&frame==frames[effect-0x44][i-1];
}

static int devil_ranged_cue(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p)
{
 const gh_actor_model *model=v->model;
 if(!v->source_owner||v->part_index!=-1||bank||program!=0x3d||v->requested_bank||
    v->requested_program!=0x3d||v->info.position_mode!=2||!model||!model->work||
    !model->root.bytes||model->root.size<=0x1651||
    model->root.original_vtable214!=0x4479c8)return 0;
 const uint8_t *actor=model->root.bytes;
 const gh_actor_motion*motion=model->motion_owner;
 const int em56=!v->direct_request&&motion&&model->enemy_entry&&
  gh_actor_motion_bound_r406_ranged(motion)&&actor[0x2f6]==1&&actor[0x2f7]==9&&
  v->request_key==&motion->pending_sound&&
  !memcmp(motion->pending_sound.sequence_record,(const uint8_t[]){8,0,0x3d,0,0,0,0,0,0,0,0,0},12);
 if(em56){
  if(h(actor+0x2fe)!=0x256||w(actor+0x564)!=0x256)return 0;
 }else if(v->sequence_transform_ranged){
  if(!transform_sequence_live(v))return 0;
 }else if(model->work->room!=0x100||w(actor+0x1644)!=0x400000||actor[0x1651]!=0xff||
          actor[0x2f4]||actor[0x2f5]!=0x23||actor[0x2f7]!=2)return 0;
 const uint32_t dependency=em56?0x256:v->sequence_transform_ranged?model->enemy_entry->request.dependency_kind:0x220;
 return h(actor+0x2fe)==(em56?0x256:0x220)&&w(actor+0x564)==dependency&&
    w(p)==0x003d0000u&&w(p+4)==0x01140029u&&w(p+8)==0x25a&&w(p+0xc)==0x00230000u&&
    w(p+0x10)==0x00780078u&&w(p+0x14)==0x005a0040u&&w(p+0x18)==0x00800080u&&
    w(p+0x1c)==0x00ff0000u&&w(p+0x20)==4&&!w(p+0x24)&&w(p+0x28)==0xffff&&!w(p+0x2c);
}

/* EM20's rise and reaction use its authored dynamic SES bank. */
/* 2559F0 and 255A14 use the newly issued EM20 lift. The two voices
 * may play after the next sample, so retain the registered source. */
static int transform_air_request(const gh_actor_model *m,int16_t bank,int16_t program,
 const gh_audio_registry *registry)
{
 if(!m->enemy_entry||m!=&m->enemy_entry->initialize.model.model||m->root.size<=0x17c3||
    !gh_enemy_entry_has_registered_transform_resource(m->enemy_entry)||
    !gh_actor_motion_bound_transform_air(m->motion_owner,0))return 0;
 const uint8_t *p=m->root.bytes;
 if(w(p+0x2f4)!=0x0901||w(p+0x424)||!(w(p+0x16d0)&0x1000u)||
    !h(p+0x54a)||w(p+0x17ac)!=h(p+0x54a)||w(p+0x17b4)!=12)return 0;
 if(!bank)return program==0xf6;
 int32_t local=-1;
 const gh_enemy_se_banks *banks=m->enemy_entry->b.banks;
 return program==4&&bank>=4&&gh_enemy_se_banks_uses_registry(banks,registry)&&
    !gh_enemy_se_resolve_002cb418(banks,0x220,&local)&&bank==local;
}

static int transform_air_voice(const struct voice *v)
{
 const gh_actor_model *m=v->model;
 if(!v->registered_transform_air||!v->direct_request||v->part_index!=-1||!m||!m->enemy_entry||
    m!=&m->enemy_entry->initialize.model.model||!gh_enemy_entry_has_registered_transform_resource(m->enemy_entry))return 0;
 const gh_object_view *r=&m->enemy_entry->resource;
 return r->bytes==v->parry_resource.bytes&&r->file_extent==v->parry_resource.file_extent&&
    same_finite_source(&r->source,&v->parry_resource.source);
}

static int r100_devil_rise_cue(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 const gh_actor_model *model=v->model;
 const int request=v->requested_program;
 const int air=transform_air_voice(v)&&request==4&&program>=4&&program<=6;
 if(!v->source_owner||v->part_index!=-1||bank<4||bank!=v->requested_bank||
    !model||!model->work||(!air&&model->work->room!=0x100)||
    !model->root.bytes||model->root.size<=0x1651||
    model->root.original_vtable214!=0x4479c8)return 0;
 const uint8_t *actor=model->root.bytes;
 const unsigned state=h(actor+0x2f4);
 if(program>=0&&program<=2&&((state==0x0101&&!request)||
    (state==0x1101&&(!request||(request==1&&program==1))))){
  static const uint32_t samples[]={54848,64032,69984};
  return h(actor+0x2fe)==0x220&&w(actor+0x564)==0x220&&w(actor+0x1644)==0x400000u&&
     actor[0x1651]==0xff&&actor[0x2f6]<=1&&
     h(p)==(unsigned)bank&&h(p+2)==(unsigned)program&&h(p+4)==(unsigned)program&&
     w(p+6)==0x02550228u&&h(p+0xe)==0x20&&w(p+0x10)==0x00780078u&&
     w(p+0x14)==0x005a0040u&&!w(p+0x18)&&!w(p+0x1c)&&
     w(p+0x20)==(program?5u:0x205u)&&w(p+0x24)==0x400u&&
     w(p+0x28)==0xffffu&&!w(p+0x2c)&&(!sample||
        (w(sample)==samples[program]&&w(sample+4)==11025&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
 }
 unsigned slot,offset,variants;
 if((request==4&&program>=4&&program<=6)||(request==6&&program==6&&
    h(model->root.bytes+0x2f4)==0x1600&&model->root.bytes[0x2f6]==3)){
  static const unsigned offsets[]={32160,40000,47776};
  slot=(unsigned)program-1;
  offset=offsets[program-4];
  variants=program==4?2:0;
 }else if((request==0x0a&&(program==0x0a||program==0x0b))||
    (request==0x0b&&program==0x0b&&h(model->root.bytes+0x2f4)==0x6b00&&
     model->root.bytes[0x2f6]==1)){
  slot=(unsigned)program-3;
  offset=program==0x0a?76576:85808;
  variants=program==0x0a?1:0;
 }else return 0;
 if(h(actor+0x2fe)!=0x220||w(actor+0x564)!=0x220||(!air&&w(actor+0x1644)!=0x400000)||
    actor[0x1651]!=0xff||h(p)!=(unsigned)bank||h(p+2)!=(unsigned)program||
    h(p+4)!=slot||w(p+6)!=0x02500228||h(p+0xe)!=0x10||w(p+0x10)!=0x007f007f||
    w(p+0x14)!=0x005a0040||w(p+0x18)||w(p+0x1c)||w(p+0x20)!=(0x00030005|(variants<<8))||
    w(p+0x24)!=0x400||w(p+0x28)!=0xffff||w(p+0x2c))return 0;
 return !sample||(w(sample)==offset&&w(sample+4)==11025&&
    w(sample+8)==0x5fc080ff&&!w(sample+12));
}

/* Captured23D7D0 own220 SEQ COREAA becomes local11 at2C85BC. A queued
 * one-shot retains its issued resource even after the caller chooses again. */
static int registered_transform_step_live(const struct voice *v)
{
 const gh_actor_model *m=v->model;gh_object_source_witness current;int32_t bank=-1;
 return v->registered_transform_step&&m&&m->enemy_entry&&v->finite_source_known&&
    gh_enemy_entry_has_registered_transform_resource(m->enemy_entry)&&
    finite_resource_source(m,v->counter_resource,v->counter_resource_bytes,&current)&&
    same_finite_source(&v->finite_source,&current)&&
    !gh_enemy_se_resolve_002cb418(m->enemy_entry->b.banks,0x220,&bank)&&bank==v->requested_bank;
}
static int registered_transform_step_origin(const struct voice *v,const gh_sequence_sound_proof *o)
{
 const gh_actor_model *m=v->model;const gh_actor_motion *motion=m?m->motion_owner:NULL;
 const int landed=o&&o->source_program==0xae;
 if(!o||!motion||!m->enemy_entry||v->direct_request||v->part_index!=-1||v->requested_program!=0x11||
    !gh_enemy_entry_has_registered_transform_resource(m->enemy_entry)||
    o->source_bank||(!landed&&o->source_program!=0xaa)||
    o->source_flags||o->variations||o->bank!=1||o->program!=0x11||h(m->root.bytes+0x424)||
    v->request_key!=&motion->pending_sound||
    o->resource!=m->enemy_entry->resource.bytes||o->resource_bytes!=m->enemy_entry->resource.file_extent||
    motion->sequence_offset!=o->sequence_offset)return 0;
 /*43DE00/04 ->24D374 retains EM20's own540/544. The rear
  * Square has four literal COREAA records, distinct from the scenery
  * and one-record callers below. Capture once, retain its source epoch. */
 if (!landed && w(m->root.bytes + 0x2f4) == 0x30001u &&
     (w(m->root.bytes + 0x564) == 0x220 || w(m->root.bytes + 0x564) == 0x221)) {
   static const uint8_t records[4][12] = {{10, 0, 0xaa, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                                          {17, 0, 0xaa, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                                          {33, 0, 0xaa, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                                          {37, 0, 0xaa, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
   const uint8_t *p = m->root.bytes;
   const gh_actor_motion_invocation *c = &motion->original_call;
   if (o->record_index >= 4 || o->resource_bytes < 0x548 || o->sequence_offset > o->resource_bytes - 0x58 ||
       h(p + 0x2fe) != 0x220 || h(p + 0x640) != 0xff || p[0x17c3] > 1 || p[0x2f7] || !h(p + 0x54a) ||
       (w(p + 0x17b4) != 3 && w(p + 0x17b4) != 4) || w(p + 0x17ac) != h(p + 0x54a) + w(p + 0x17b4) ||
       w(p + 0x17ac) > h(p + 0x548) || w(p + 0x6ec) || motion->motion.offset != w(o->resource + 0x540) ||
       o->sequence_offset != w(o->resource + 0x544) || !motion->bound || !motion->complete ||
       !motion->sequence_valid || motion->b.model != m || motion->b.work != m->work ||
       motion->b.resource != o->resource || motion->b.resource_bytes != o->resource_bytes ||
       motion->motion.bytes != o->resource || motion->motion.size != o->resource_bytes ||
       motion->b.borrowed_resource_owner || motion->b.borrowed_resource_entry ||
       motion->b.borrowed_resource_pools || motion->b.borrowed_resource_handle ||
       motion->b.borrowed_resource_snapshot_known ||
       (motion->start_frame_bits && motion->start_frame_bits != 0x41200000u) || motion->blend_frames != 2 ||
       motion->flags != (0x40u | 2u * p[0x17c3]) || !c->complete || !c->release_previous || c->model != m ||
       c->work != m->work || c->resource != o->resource || c->resource_bytes != o->resource_bytes ||
       c->motion_offset != motion->motion.offset || c->candidate_offset != o->sequence_offset ||
       c->start_frame_bits != motion->start_frame_bits || c->blend_frames != 2 || c->flags != motion->flags)
     return 0;
   const uint8_t *seq = o->resource + o->sequence_offset;
   return !memcmp(seq + 0x28, records, sizeof(records)) &&
          !memcmp(motion->pending_sound.sequence_record, records[o->record_index], 12);
 }
 /* The proved original record selects one of three step markers on
  * the 5F8 or 600 sequence. Keep the one-record callers independent. */
 if(!landed&&w(m->root.bytes+0x2f4)==0x11101)
  return o->record_index<3&&gh_actor_motion_bound_transform_scenery(motion);
 if(o->record_index||w(m->root.bytes+0x2f4)!=(landed?0x030901u:0x00016f00u))return 0;
 /* 255D70 issues the landing SEQ's single CORE AE at frame one.
  * The same surface remap as CORE AA resolves it to EM20 local 11. */
 if(landed)return gh_actor_motion_bound_transform_air(motion,1)&&
    h(motion->pending_sound.sequence_record)==1;
 if(o->resource_bytes<0x1d68||o->sequence_offset!=w(o->resource+0x1d64)||
    motion->motion.offset!=w(o->resource+0x1d60)||
    !motion->bound||!motion->complete||!motion->sequence_valid||motion->b.model!=m||
    motion->b.work!=m->work||motion->b.resource!=o->resource||motion->b.resource_bytes!=o->resource_bytes||
    motion->b.borrowed_resource_owner||motion->b.borrowed_resource_entry||motion->b.borrowed_resource_pools||
    motion->b.borrowed_resource_handle||motion->b.borrowed_resource_snapshot_known)return 0;
 const gh_actor_motion_invocation *c=&motion->original_call;
 return c->complete&&c->release_previous&&c->model==m&&c->work==m->work&&c->resource==o->resource&&
    c->resource_bytes==o->resource_bytes&&c->motion_offset==motion->motion.offset&&c->candidate_offset==o->sequence_offset&&
    !c->start_frame_bits&&!motion->start_frame_bits&&c->blend_frames==1&&motion->blend_frames==1&&
    c->flags==motion->flags&&c->flags==(m->root.bytes[0x17c3]?2u:0u);
}
/* Authored EM20 idle-motion cue 0x11 uses two slots with one sample. */
/* 24FFB4/24FFE0 read the actor's local 0C. EM20.SES selects sample 9,
 * not the EM00 or EM0A descriptor. Keep the resolved bank and full tuple. */
static int transform_recoil_cue(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 int32_t slot=-1;
 if(program!=12||v->requested_program!=12||v->requested_bank!=bank||bank<4||
    !transform_recoil_voice_owner(v)||w(v->model->root.bytes+0x424)||
    !gh_actor_motion_bound_transform_recoil(v->model->motion_owner,0)||
    gh_enemy_se_resolve_002cb418(v->model->enemy_entry->b.banks,0x220,&slot)||slot!=bank)return 0;
 return w(p)==(0x000c0000u|(uint16_t)bank)&&w(p+4)==0x02280009u&&w(p+8)==0x255u&&
    w(p+12)==0x00100000u&&w(p+16)==0x00780078u&&w(p+20)==0x005a0040u&&
    !w(p+24)&&!w(p+28)&&w(p+32)==0x00030005u&&w(p+36)==0x400u&&w(p+40)==0xffffu&&!w(p+44)&&
    (!sample||(w(sample)==0xd640u&&w(sample+4)==11025u&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
}

static int r100_devil_idle_cue(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 const gh_actor_model *model=v->model;
 if(!v->source_owner||v->part_index!=-1||bank<4||bank!=v->requested_bank||
    v->requested_program!=0x11||(program!=0x11&&program!=0x12)||
    !model||!model->work||!model->root.bytes||
    model->root.size<=0x1651||model->root.original_vtable214!=0x4479c8)return 0;
 const int issued=registered_transform_step_live(v);
 const uint8_t *actor=model->root.bytes;
 const uint32_t cue_flags=program==0x11?0x00050105:0x00050005;
 if(h(actor+0x2fe)!=0x220||
    (w(actor+0x564)!=0x220&&!(issued&&w(actor+0x564)==0x221))||
    (!issued&&(model->work->room!=0x100||w(actor+0x1644)!=0x400000||actor[0x1651]!=0xff))||
    h(p)!=(unsigned)bank||h(p+2)!=(unsigned)program||
    h(p+4)!=(unsigned)program-7||w(p+6)!=0x023c021e||w(p+0xa)||h(p+0xe)!=0x10||
    w(p+0x10)!=0x005a005a||w(p+0x14)!=0x005a0040||w(p+0x18)!=0x0080ff80||
    w(p+0x1c)!=0x00070000||w(p+0x20)!=cue_flags||
    w(p+0x24)!=0x300||w(p+0x28)!=0xffff||w(p+0x2c))return 0;
 return !sample||(w(sample)==94144&&w(sample+4)==14000&&
    w(sample+8)==0x5fc080ff&&!w(sample+12));
}

/* EM20 retreat and its long strike use distinct authored motion cues. */
static int r100_devil_retreat_cue(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 const gh_actor_model *model=v->model;
 if(!v->source_owner||v->part_index!=-1||bank<4||bank!=v->requested_bank||
    v->requested_program!=program||(program!=0x21&&program!=0x20&&program!=0x1e)||
    !model||!model->work||model->work->room!=0x100||!model->root.bytes||
    model->root.size<=0x1651||model->root.original_vtable214!=0x4479c8)return 0;
 const uint8_t *actor=model->root.bytes;
 if(h(actor+0x2fe)!=0x220||w(actor+0x564)!=0x220||w(actor+0x1644)!=0x400000||
    actor[0x1651]!=0xff||h(p)!=(unsigned)bank||h(p+2)!=(unsigned)program)return 0;
 if(program==0x1e)
  return h(actor+0x2f4)==0x1500&&actor[0x2f6]==1&&!actor[0x2f7]&&
     w(p+4)==0x0206000eu&&w(p+8)==0x250u&&w(p+0xc)==0x00210000u&&
     w(p+0x10)==0x00500050u&&w(p+0x14)==0x005a0040u&&w(p+0x18)==0x0080ff80u&&
     w(p+0x1c)==0x00ff0000u&&w(p+0x20)==5&&w(p+0x24)==0x300u&&w(p+0x28)==0xffffu&&!w(p+0x2c)&&
     (!sample||(w(sample)==0x40e0u&&w(sample+4)==16000&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
 if(program==0x20)
  return ((h(actor+0x2f4)==0x1500&&actor[0x2f6]==1&&!actor[0x2f7])||
     (h(actor+0x2f4)==0x1600&&(actor[0x2f6]==3||actor[0x2f6]==5||actor[0x2f6]==7)))&&
     w(p+4)==0x020b0010u&&w(p+8)==0x246u&&w(p+0xc)==0x00200000u&&
     w(p+0x10)==0x00500050u&&w(p+0x14)==0x005a0040u&&w(p+0x18)==0x02fa02fau&&
     w(p+0x1c)==0x00010000u&&w(p+0x20)==0x00060005u&&w(p+0x24)==0x300u&&
     w(p+0x28)==0xffffu&&!w(p+0x2c)&&
     (!sample||(!w(sample)&&w(sample+4)==16000&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
 if(w(p+4)!=0x020b0011u||w(p+8)!=0x246u||w(p+0xc)!=0x00200000u||
    w(p+0x10)!=0x006e006eu||w(p+0x14)!=0x005a0040u||w(p+0x18)!=0x0080ff80u||
    w(p+0x1c)!=0x00010000u||w(p+0x20)!=0x00060005u||w(p+0x24)!=0x300u||
    w(p+0x28)!=0xffffu||w(p+0x2c))return 0;
 return !sample||(w(sample)==0x6380u&&w(sample+4)==16000&&w(sample+8)==0x5fc080ffu&&!w(sample+12));
}

/* PL00 recovery and the R102 gate guard's 26F120 use spatial CORE 8C. */
static int recovery_footing_profile(const struct voice *voice,const uint8_t *row,
 const uint8_t *sample)
{
 const gh_actor_model *model=voice->model;
 if(!voice->source_owner||voice->part_index!=-1||voice->requested_bank||
    voice->requested_program!=0x8c||voice->info.bank||voice->info.program!=0x8c||
    voice->info.position_mode!=2||!model||!model->work||!model->root.bytes||
    model->root.size<0x300)return 0;
 const uint8_t *actor=model->root.bytes;
 const int room=model->work->room;
 const uint16_t state=h(actor+0x2f4);
 /* 11B5F8 requests the same CORE cue from the PL00 stagger state in each room. */
 const int player=state==0x0601&&player_fall_voice_model(voice);
 const int gate_guard=room==0x102&&model->root.size>=0x17d0&&
    model->root.original_vtable214==0x4479c8&&h(actor+0x2fe)==0x202&&w(actor+0x564)==0x200&&
    h(actor+0x640)==0x10&&!actor[0x1650]&&state==1&&!actor[0x2f6]&&
    w(actor+0x17cc)==0x43160000u;
 const int arena_stun=model->root.size>=0x17d0&&r103_em0a_voice_actor(voice)&&
    state==0x0101&&!actor[0x2f6]&&!actor[0x2f7]&&!w(actor+0x5b4)&&
    w(actor+0x17cc)==0x43160000u;
 const int east_rear=room==0x102&&model->root.size>=0x17d0&&
    model->root.original_vtable214==0x4479c8&&h(actor+0x2fe)==0x202&&w(actor+0x564)==0x200&&
    h(actor+0x640)==3&&actor[0x1650]==1&&state==1&&actor[0x2f6]==2&&!actor[0x2f7]&&
    w(actor+0x17cc)==0x43160000u;
 const int side_em00=room==0x101&&model->root.size>=0x17d0&&
    model->root.original_vtable214==0x4479c8&&h(actor+0x2fe)==0x202&&w(actor+0x564)==0x200&&
    h(actor+0x640)==0x16&&actor[0x1650]==6&&state==1&&!actor[0x2f6]&&!actor[0x2f7]&&
    !w(actor+0x5b4)&&w(actor+0x17cc)==0x43160000u;
 const unsigned stamp=model->root.size>=0x17d0?h(actor+0x640):0;
 const int side_em27=room==0x101&&model->root.size>=0x17d0&&
    model->root.original_vtable214==0x4479c8&&h(actor+0x2fe)==0x202&&w(actor+0x564)==0x227&&
    gh_enemy202_is_r101_wave4_stamp(stamp)&&actor[0x1650]==6&&state==1&&!actor[0x2f6]&&!actor[0x2f7]&&
    (w(actor+0x17b4)==3||w(actor+0x17b4)==6)&&!w(actor+0x5b4)&&w(actor+0x17cc)==0x43160000u;
 /* Same 26F120 owner and exact CORE8C row on the registered R102 EM03. */
 const unsigned power=model->root.size>=0x17d0?w(actor+0x17b4):0;
 const int r102_em03=room==0x102&&model->root.size>=0x17d0&&
    gh_enemy_entry_model_is_default_counter(model)&&h(actor+0x640)==8&&
    w(actor+0x564)==0x203&&!actor[0x1650]&&!w(actor+0x16c4)&&
    state==1&&!actor[0x2f6]&&!actor[0x2f7]&&!w(actor+0x5b4)&&
    w(actor+0x17cc)==0x43160000u&&(power==3||power==4||power==6);
 const int r102_em02=room==0x102&&model->root.size>=0x17d0&&
    gh_enemy_entry_model_is_default_counter(model)&&h(actor+0x640)==0x17&&
    w(actor+0x564)==0x202&&!actor[0x1650]&&w(actor+0x16c4)==2&&
    state==1&&!actor[0x2f6]&&!actor[0x2f7]&&!w(actor+0x5b4)&&
    w(actor+0x17cc)==0x43160000u&&power==3;
 const int rear_stun=reinforcement_rear_stun_voice_producer(model);
 if(!player&&!gate_guard&&!arena_stun&&!east_rear&&!side_em00&&!side_em27&&!r102_em03&&!r102_em02&&!rear_stun)return 0;
 return w(row)==0x008c0000u&&h(row+4)==91&&w(row+6)==0x024b020eu&&
    h(row+0xa)==0&&h(row+0xc)==0&&h(row+0xe)==0x20&&w(row+0x10)==0x00460046u&&
    w(row+0x14)==0x005a0040u&&!w(row+0x18)&&w(row+0x1c)==0x00010000u&&w(row+0x20)==5&&
    w(row+0x24)==1&&w(row+0x28)==0xffffu&&!w(row+0x2c)&&
    w(sample)==0x80ad0u&&w(sample+4)==14000&&w(sample+8)==0x5fc080ffu&&!w(sample+12);
}

static int player_fall_grunt_profile(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 if(!player_fall_voice_model(v)||v->requested_bank||v->requested_program!=0xd7||
    bank!=3||program<15||program>17||h(p+4)!=(unsigned)(program-1)||w(p+6)!=0x0055000fu||
    h(p+0xe)!=0x21||w(p+0x10)!=0x007f007fu||w(p+0x14)!=0x005a0040u||
    w(p+0x18)||w(p+0x1c)!=0x00ff0000u||w(p+0x20)!=(program==15?0x205u:5u)||
    w(p+0x24)||w(p+0x28)!=0xffffu||w(p+0x2c))return 0;
 static const uint32_t offsets[]={0xf4f0,0x103b0,0x11900};
 return w(sample)==offsets[program-15]&&w(sample+4)==11025&&
    w(sample+8)==0x5fcb80ffu&&!w(sample+12);
}

static int em00_counter_voice_model(const struct voice *v)
{
 const gh_actor_model *model=v->model;
 if(!v->source_owner||v->part_index!=-1||!model||!model->work||
    !model->root.bytes||model->root.size<0x642||model->root.original_vtable214!=0x4479c8)
  return 0;
 const uint8_t *actor=model->root.bytes;
 const unsigned stamp=h(actor+0x640);
 const int opening=model->work->room==0x100&&stamp==20;
 const int story=model->work->room==0x102&&model->root.size>0x1650&&
    ((stamp==11&&actor[0x1650]==5)||(stamp==3&&actor[0x1650]==1)||
     (stamp==7&&model->root.size>=0x16c8&&!actor[0x1650]&&w(actor+0x16c4)==2))&&
    actor[0x2f6]==1&&actor[0x2f7]==1;
 const int ordinary=(opening||story||r100_stamp31_counter_voice_actor(v))&&h(actor+0x2fe)==0x202&&w(actor+0x564)==0x200;
 const int wave4=model->work->room==0x101&&model->root.size>0x1650&&
    h(actor+0x2fe)==0x202&&w(actor+0x564)==0x227&&actor[0x1650]==6&&
    gh_enemy202_is_r101_wave4_stamp(stamp)&&actor[0x2f6]==1&&actor[0x2f7]==1;
 const int card=actor[0x2f6]==1&&actor[0x2f7]==1&&
    model->enemy_entry&&gh_effect_registered_r101_em27_short_owner(
        model,&model->enemy_entry->object.view);
 return (ordinary||wave4||card||r103_em00_voice_actor(v)||
    (v->requested_program==0x123&&r105_escape_counter_clip(v)))&&h(actor+0x2f4)==0x1d01;
}

static int paired_grab_player_voice_model(const struct voice *v)
{
 if(!player_fall_voice_model(v)||v->part_index!=-1||!v->model->work||
    h(v->model->root.bytes+0x2f4)!=0x0a01)return 0;
 return 1; /* Original paired PL00 CORE7/134 requests have no room selector. */
}

static int r102_player_weapon_impact_source(const struct voice *v)
{
 if(!v->source_owner||v->part_index!=-1)return 0;
 if(!v->model)return v->combat_profile;
 const gh_title_player_view *root=&v->model->root;
 if (v->registered_r204_3b7_player_hit)
   return v->direct_request && v->model->work && v->model->work->room == 0x204 &&
          v->model->native_identity == v->model && v->model->bound && v->model->ready &&
          v->model->parts_ready && root->bytes && root->size >= 0x300 &&
          root->original_vtable214 == 0x41d220 && w(root->bytes + 0x214) == 0x41d220 &&
          h(root->bytes + 0x2fe) == 0x100 &&
          (v->requested_program == 0x11d || v->requested_program == 0x142 || v->requested_program == 0x137);
 /*109A80 forwards the authenticated EM79 OM362 Take on native PL00.
  *Keep it a direct CORE112 cue and reuse the existing descriptor/PCM. */
 if (v->requested_program == 0x112 && v->direct_request && v->model->work &&
     v->model->work->room == 0x804 && v->model->native_identity == v->model && v->model->bound &&
     v->model->ready && v->model->parts_ready && root->bytes && root->size >= 0x300 &&
     root->original_vtable214 == 0x41d220 && w(root->bytes + 0x214) == 0x41d220 &&
     h(root->bytes + 0x2fe) == 0x100 && (h(root->bytes + 0x2f4) == 0x101 || h(root->bytes + 0x2f4) == 0) &&
     root->bytes[0x2f6] == 1 && root->bytes[0x2f7] <= 2)
   return 1;
 return v->model->work&&
    /* 221DD0 and 221E10 retain the weapon override on PL00. */
    (((v->model->work->room==0x603||v->model->work->room==0x301)&&v->direct_request&&v->requested_program==0x112&&
       v->model->native_identity==v->model&&v->model->bound&&v->model->ready&&v->model->parts_ready&&
       root->bytes&&root->size>=0x300&&w(root->bytes+0x214)==0x41d220)||v->model->work->room==0x102||(v->model->work->room==0x100&&
       (v->requested_program==0x112||v->requested_program==0x11d||
        v->requested_program==0x142||v->requested_program==0x137)))&&
    root->bytes&&root->size>=0x300&&root->original_vtable214==0x41d220&&
    h(root->bytes+0x2fe)==0x100;
}

/* OM362 selects CORE 112. OM363 selects 11D or 142 for the same ADPCM. */
#include "se_voice_r603_player_take.inc"
static int core_r102_weapon_contact(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 if(r603_player_take_local(v,bank,program,p,sample))return 1;
 if(bank||v->requested_bank||v->requested_program!=program||
    (program!=0x112&&program!=0x11d&&program!=0x142)||!r102_player_weapon_impact_source(v))return 0;
 if(program==0x112)
  return w(p)==0x01120000u&&w(p+4)==0x04060085u&&w(p+8)==0x50u&&w(p+12)==0x00210000u&&
         w(p+16)==0x00780078u&&w(p+20)==0x005a0040u&&!w(p+24)&&w(p+28)==0x00ff0000u&&
         w(p+32)==0x00030005u&&w(p+36)==1&&w(p+40)==0xffffu&&!w(p+44)&&
         (!sample||(w(sample)==0x7eca0u&&w(sample+4)==16000&&
                    w(sample+8)==0x5fc080ffu&&!w(sample+12)));
 const uint32_t row=program==0x11d?0x0406008fu:0x040600a7u;
 const uint32_t gain=program==0x11d?0x006e006eu:0x007f007fu;
 return w(p)==((uint32_t)program<<16)&&w(p+4)==row&&
        w(p+8)==0x50u&&w(p+12)==0x00200000u&&w(p+16)==gain&&
        w(p+20)==0x005a0040u&&w(p+24)==0x0100ff00u&&w(p+28)==0x00060000u&&
        w(p+32)==0x00030005u&&w(p+36)==1&&w(p+40)==0xffffu&&!w(p+44)&&
        (!sample||(w(sample)==0xcbcc0u&&w(sample+4)==20000&&
                   w(sample+8)==0x5fc080ffu&&!w(sample+12)));
}

/* 2557F8 ->255A14 emits F6 before phase0 advances. Preserve this
 * registered MD0 source while its already admitted PCM is queued. */
static int em00_parry_resource(const gh_actor_model *model)
{
 if(!gh_enemy_entry_model_is_default_counter(model))return 0;
 const gh_enemy_entry *e=model->enemy_entry;gh_object_source_witness source;
 return e->request.dependency_kind==0x200&&!e->request.dependency_flags&&
    e->resource.file_extent==e->resource.source.size&&
    e->initialize.model.occurrence==0&&w(model->root.bytes+0x564)==0x200&&
    h(model->root.bytes+0x2fe)==0x202&&
    default_knockdown_resource(model,e->resource.bytes,e->resource.file_extent)&&
    finite_resource_source(model,e->resource.bytes,e->resource.file_extent,&source);
}
static int registered_em00_parry_voice(const struct voice *v)
{
 if(!v->direct_request||v->part_index!=-1)return 0;
 if(v->registered_md1_air){
   if (!v->model || !v->model->enemy_entry ||
       !(gh_registered_em03_owner361(v->model->enemy_entry) ||
         (v->model->work && v->model->work->room == 0x103 && v->model->motion_owner &&
          gh_actor_motion_registered_arena_deflect(&v->model->motion_owner->b))) ||
       v->model != &v->model->enemy_entry->initialize.model.model)
     return 0;
 }else if(v->registered_card_air){
  if(!v->model||!v->model->enemy_entry||
     !(gh_effect_registered_r101_em27_short_owner(v->model,&v->model->enemy_entry->object.view)||
       gh_enemy_entry_model_is_r105_em27(v->model)||
       gh_enemy_entry_model_is_r103_balcony(v->model)||
       gh_enemy_entry_model_is_r101_gate_guard(v->model)||
       gh_enemy_entry_model_is_r101_wave4(v->model)||
       gh_registered_em27_room_air(v->model)))return 0;
 }else if(!v->registered_em00_parry||!em00_parry_resource(v->model))return 0;
 const gh_object_view *now=&v->model->enemy_entry->resource,*birth=&v->parry_resource;
 return now->bytes==birth->bytes&&now->file_extent==birth->file_extent&&
    same_finite_source(&now->source,&birth->source);
}

/* 2559F0 and 255A14 issue local4 and CORE F6 before phase 1.
 * 255A38 adds 999 pressure, then 26ED8C/26EDC0 issue F7 and local14.
 * Require the issued A84 (MD2) or 5D0 (MD1, boss or card carrier). */
static int air_recovery_cue(const gh_actor_model *model,int16_t bank,int16_t program,int boss,
 int card,int attached,const gh_audio_registry *registry)
{
 const gh_actor_motion *m=model->motion_owner;const uint8_t *p=model->root.bytes;
 if(!m||model->root.size<0x17c4||!gh_enemy_entry_model_has_registered_resource(model)||
    w(p+0x2f4)!=0x0901||w(p+0x424)||p[0x17c3]>1||!(w(p+0x16d0)&0x1000u)||
    !h(p+0x54a)||w(p+0x17ac)!=h(p+0x54a)||w(p+0x17b4)!=12)return 0;
 const int wave_md1=attached&&model->work&&model->work->room==0x103&&
    gh_actor_motion_registered_arena_deflect(&m->b);
 int32_t local_bank=boss?1:8;
 if(attached&&!wave_md1&&(!model->external_borrowers||!gh_registered_em03_owner361(model->enemy_entry)||
    h(p+0x2fe)!=0x202||w(p+0x6f0)||w(p+0x700)||w(p+0x704)))return 0;
 if(!card&&!boss&&(h(p+0x2fe)==0x202||wave_md1)&&bank){
  const gh_enemy_se_banks *banks=model->enemy_entry->b.banks;
  if(!gh_enemy_se_banks_uses_registry(banks,registry)||
     gh_enemy_se_resolve_002cb418(banks,attached?0x203:0x20a,&local_bank)||local_bank<=0)return 0;
 }
 if(card){
  const gh_enemy_se_banks *banks=model->enemy_entry->b.banks;
  if(!gh_actor_motion_bound_card_air(m)||m->b.model!=model)return 0;
  if(bank&&(!gh_enemy_se_banks_uses_registry(banks,registry)||
     gh_enemy_se_resolve_002cb418(banks,0x227,&local_bank)||local_bank<=0))return 0;
 }
 const int local=bank==local_bank;
 if(!((local&&program==4)||(!bank&&program==0xf6))){
  if(!((local&&program==0x14)||(!bank&&program==0xf7))||
     (int32_t)w(p+0x16e8)<=200||w(p+0x54c)!=0x41200000u)return 0;
 }
 if(card)return 1;
 if(boss)return m->b.model==model&&gh_actor_motion_bound_boss_air(m);
 const gh_object_view *r=&model->enemy_entry->resource;
 const gh_actor_motion_invocation *c=&m->original_call;
 const size_t row=attached?0x5d0:0xa84;
 if(r->file_extent<row+8||m->b.model!=model||m->b.work!=model->work||
    !m->bound||!m->complete||!m->sequence_valid||m->b.resource!=r->bytes||
    m->b.resource_bytes!=r->file_extent||m->motion.bytes!=r->bytes||m->motion.size!=r->file_extent||
    m->b.borrowed_resource_owner||m->b.borrowed_resource_entry||m->b.borrowed_resource_pools||
    m->b.borrowed_resource_handle||m->b.borrowed_resource_snapshot_known||
    m->motion.offset!=w(r->bytes+row)||m->sequence_offset!=w(r->bytes+row+4)||
    m->start_frame_bits||m->blend_frames!=3||m->flags!=2u*p[0x17c3]||
    !c->complete||!c->release_previous||c->model!=model||c->work!=model->work||
    c->resource!=r->bytes||c->resource_bytes!=r->file_extent||c->motion_offset!=m->motion.offset||
    c->candidate_offset!=m->sequence_offset||c->start_frame_bits||c->blend_frames!=3||c->flags!=m->flags)return 0;
 return 1;
}

/* Fresh C1 admission and queued PCM ownership are separate checks.
 * MD1 deflect and the direct MD2 recovery cues both outlive phase 0. */
static int registered_r103_parry_voice(const struct voice *v)
{
 const gh_actor_model *m=v->model;
 if(!v->direct_request||v->part_index!=-1)return 0;
 if(v->registered_gate_md2_air){
  if(!r102_em0a_voice_actor(v)||!gh_enemy_entry_model_has_registered_resource(m))return 0;
 }else if(v->registered_reinforcement_rear||v->registered_r103_em27_pressure||v->registered_r103_md2_pressure||v->registered_r103_md2_air||v->registered_r103_boss_air||v->registered_r103_md2_deflect){
  if(!gh_enemy_entry_model_has_registered_resource(m))return 0;
 }else if(!v->registered_r103_default_deflect||(!gh_enemy_entry_model_is_long_grab_lender(m)&&
    !gh_enemy_entry_model_is_r103_balcony(m)&&
    !(m->motion_owner&&gh_actor_motion_registered_arena_md0_counter(&m->motion_owner->b))))return 0;
 const gh_object_view *now=&m->enemy_entry->resource,*birth=&v->parry_resource;
 return now->kind==(v->registered_gate_md2_air?0x202:0x204)&&now->bytes==birth->bytes&&now->file_extent==birth->file_extent&&
    same_finite_source(&now->source,&birth->source);
}

/* Original23D7D0 direct CORE F6, on the canonical registered EM02 MD2. */
static int registered_md2_deflect_voice(const struct voice *v)
{
 const gh_actor_model *m=v->model;
 if(!v->direct_request||v->part_index!=-1||!m||!m->root.bytes||m->root.size<0x17c4||
    !gh_enemy_entry_model_is_registered(m))return 0;
 const gh_enemy_entry *e=m->enemy_entry;const uint8_t *a=m->root.bytes;
 gh_object_source_witness witness;gh_bundle_entry md;
 return e->request.object_kind==0x202&&e->request.dependency_kind==0x20a&&
    !e->request.dependency_flags&&e->initialize.model.occurrence==2&&
    h(a+0x2fe)==0x202&&w(a+0x564)==0x20a&&h(a+0x2f4)==0x6f00&&!a[0x2f6]&&!a[0x2f7]&&
    finite_resource_source(m,e->resource.bytes,e->resource.file_extent,&witness)&&
    !gh_enemy_bundle_find(e->resource.bytes,e->resource.file_extent,"MD",2,&md)&&
    md.bytes==m->script.bytes&&md.size==m->script.size;
}

static int registered_transform_deflect_voice(const struct voice *v)
{
 const gh_actor_model *m=v->model;
 if(!v->registered_transform_deflect||!v->direct_request||v->part_index!=-1||!m||!m->enemy_entry||
    m!=&m->enemy_entry->initialize.model.model||!gh_enemy_entry_has_registered_transform_resource(m->enemy_entry))return 0;
 const gh_object_view *r=&m->enemy_entry->resource;
 /* Fresh F6 is captured only at6F/phase0/variant0. Its retained one-shot
  * may submit after the original Move has advanced or selected again. */
 return m->root.size>=0x17c4&&r->bytes==v->counter_resource&&
    r->file_extent==v->counter_resource_bytes&&same_finite_source(&r->source,&v->transform_deflect_source);
}

/* A fresh23D7D0 F6 owns2BB0. Submitted/duplicate PCM retains
 *the registered actor/resource generation after Move advances. */
static int registered_em56_deflect_voice(const struct voice *v)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!v || !v->registered_em56_deflect || !v->direct_request || v->part_index != -1 || !e ||
      m != &e->initialize.model.model || m->native_identity != m || !m->work || m->work->room != 0x806 ||
      e->request.object_kind != 0x256 || e->request.dependency_kind != 0x256 ||
      e->handle != v->em56_deflect_handle || !gh_enemy_entry_model_has_registered_resource(m))
    return 0;
  const gh_object_view *r = &e->resource, *birth = &v->parry_resource;
  return r->kind == 0x256 && r->bytes == birth->bytes && r->file_extent_known &&
         r->file_extent == birth->file_extent && r->file_extent == 4474496u &&
         same_finite_source(&r->source, &birth->source) && r->source.owner &&
         !gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent);
}
static int core_close_impact_profile(const struct voice *v,const uint8_t *p)
{
 if(r200_em1a_hold58_f6_profile(v,p))return 1;
 /* PL00 receives the original Take sound override at 109AA0. Both
  * 21DA9C (F0) and 21C124 (FF) select one of two CORE variants once. */
 const int punch=v->requested_program==0xff;
 if(v->direct_request&&player_fall_voice_model(v)&&v->model->work&&
    v->model->native_identity==v->model&&v->model->bound&&v->model->ready&&v->model->parts_ready&&
    w(v->model->root.bytes+0x214)==0x41d220&&v->part_index==-1&&
    !v->requested_bank&&!v->info.bank&&(punch||v->requested_program==0xf0)&&v->variants==1&&
    (v->info.program==v->requested_program||v->info.program==v->requested_program+1)){
  const unsigned alternate=v->info.program!=v->requested_program;
  const unsigned age=punch?0x40000u:0;
  return w(p)==((uint32_t)v->info.program<<16)&&w(p+4)==(punch?0x0406007du:0x04060075u)+alternate&&
    w(p+8)==0x50u&&w(p+12)==0x00210000u&&w(p+16)==0x007f007fu&&
    w(p+20)==0x005a0040u&&w(p+24)==(punch?0x0080ff00u:0x0080ff80u)&&w(p+28)==0x00ff0000u&&
    w(p+32)==(age|(alternate?4u:0x104u))&&w(p+36)==0x300u&&w(p+40)==0xffffu&&!w(p+44);
 }
 if(v->part_index!=-1||v->requested_bank||v->info.bank||
    v->requested_program!=v->info.program)return 0;
 const int player=player_fall_voice_model(v)&&v->model->work;
 const uint8_t *boss=r103_boss_voice_actor(v);
 /* Original 23D7D0 plays CORE F6 from the actor that deflected the hit. */
 const int boss_deflect=boss&&h(boss+0x2f4)==0x6f00&&!boss[0x2f6]&&!boss[0x2f7];
 const gh_actor_model *model=v->model;
 const uint8_t *actor=model?model->root.bytes:NULL;
 const int normal_deflect=model&&v->part_index==-1&&gh_enemy_entry_model_is_registered(model)&&
    model->enemy_entry->resource.kind==0x202&&model->enemy_entry->request.object_kind==0x202&&
    model->enemy_entry->request.dependency_kind>=0x200&&model->enemy_entry->request.dependency_kind<=0x204&&
    h(actor+0x2f4)==0x6f00&&!actor[0x2f6]&&!actor[0x2f7];
 const int registered_deflect=registered_em56_deflect_voice(v)||registered_md2_deflect_voice(v)||registered_transform_deflect_voice(v)||
    transform_air_voice(v)||
    registered_em00_parry_voice(v)||registered_r103_parry_voice(v);
 if(!player&&!boss_deflect&&!normal_deflect&&!registered_deflect)return 0;
 /*109AA0's published CORE F5 is carried by canonical PL00, as F0/F6.
  *A different room does not select another descriptor or PCM sample. */
 if (player && v->info.program == 0xf5 &&
     ((v->direct_request && model->native_identity == model && model->bound && model->ready &&
       model->parts_ready && w(actor + 0x214) == 0x41d220) ||
      v->model->work->room == 0x103 ||
      (v->model->work->room == 0x104 && v->model->root.size >= 0x1610 &&
       w(v->model->root.bytes + 0x160c) == 10)))
   return w(p) == 0x00f50000u && w(p + 4) == 0x04060077u && w(p + 8) == 0x50 && w(p + 12) == 0x00210000u &&
          w(p + 16) == 0x006e006eu && w(p + 20) == 0x005a0040u && w(p + 24) == 0x0000ff00u &&
          w(p + 28) == 0x00ff0000u && w(p + 32) == 5 && w(p + 36) == 0x300 && w(p + 40) == 0xffff &&
          !w(p + 44);
 /* 109A80 reads Take+44 and 109AA0 sends the impact to PL00. The
  * original direct CORE F6 row is independent of the room SES. */
 const int player_take=player&&v->direct_request&&model->native_identity==model&&
    model->bound&&model->ready&&model->parts_ready&&w(actor+0x214)==0x41d220&&
    w(p)==0x00f60000u;
 return v->info.program==0xf6&&
    (boss_deflect||normal_deflect||registered_deflect||player_take||(player&&(v->model->work->room==0x100||v->model->work->room==0x102||
                            v->model->work->room==0x103)))&&
    h(p+4)==120&&w(p+6)==0x00500406u&&
    h(p+0xe)==0x21&&w(p+0x10)==0x007f0078u&&w(p+0x14)==0x005a0040u&&
    !w(p+0x18)&&!h(p+0x1c)&&w(p+0x20)==0x45u&&
    (w(p+0x24)&0x00ffffffu)==0x00000300u&&w(p+0x28)==0xffffu&&!w(p+0x2c);
}

static int r103_boss_throw_player_voice_model(const struct voice *v)
{
 if(!player_fall_voice_model(v)||v->part_index!=-1||!v->model->work||
    v->model->work->room!=0x103)return 0;
 const uint8_t *actor=v->model->root.bytes;
 /* Both EM04 sequences land with CORE 11C/123/134 (frames 50
  * and 70). Only the paired sequence requests 121 at frame 60. */
 return h(actor+0x2f4)==0x0f01&&actor[0x2f6]==1&&
    (actor[0x2f7]==1||(!actor[0x2f7]&&(v->requested_program==0x11c||v->requested_program==0x134||v->requested_program==0xd6)));
}

/* Original271810 direct CORE01/0121 for the registered MD2 or MD4 amplified
 * recipient. Reuse the established CORE transport and descriptor checks;
 * an authored/claimed SEQ must not inherit this direct-call admission. */
static int registered_amplified_recipient_voice(const struct voice *v)
{
 const gh_actor_model *model=v->model;
 if(!v->direct_request||!v->source_owner||v->part_index!=-1||!model||!model->work||
    !gh_enemy_entry_model_has_registered_resource(model))return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 const uint8_t *actor=model->root.bytes;
 if(entry->request.dependency_kind==0x202)
    return gh_enemy_em02_combo_critical_post(model);
 if(model->root.size<0x17b8||entry->resource.kind!=0x202||
    entry->request.object_kind!=0x202||entry->request.dependency_kind!=0x20a||
    entry->request.dependency_flags||entry->initialize.model.occurrence!=2||
    h(actor+0x2fe)!=0x202||w(actor+0x564)!=0x20a||
    h(actor+0x640)!=entry->request.entry_number||actor[0x1650]!=entry->request.appearance||
    !(h(actor+0x3ac)&0x100u)||actor[0x2f6]||actor[0x2f7])return 0;
 return (h(actor+0x2f4)==0x0701&&w(actor+0x17b4)==24)||
        (h(actor+0x2f4)==0x0101&&w(actor+0x17b4)==6);
}

/* PL00 borrows the R804 paired throw, including CORE121 at frame 28. */
static int em79_throw_player_impact(const struct voice *v)
{
  if (!player_fall_voice_model(v) || v->part_index != -1 || !v->model->work ||
      v->model->work->room != 0x804 || w(v->model->root.bytes + 0x2f4) != 0x11301u)
    return 0;
  const gh_actor_motion *m = v->model->motion_owner;
  const gh_enemy_entry *e = m ? m->b.borrowed_resource_entry : NULL;
  if (!m || !m->complete || !m->bound || !m->sequence_valid || m->b.model != v->model ||
      !gh_em79_lender(e, v->model->work) || m->b.borrowed_resource_owner != &e->initialize.model.model ||
      m->b.borrowed_resource_handle != e->handle || m->b.resource != e->resource.bytes ||
      m->motion.offset != w(e->resource.bytes + 0x2138) ||
      m->sequence_offset != w(e->resource.bytes + 0x213c) || m->sequence_offset > e->resource.file_extent ||
      e->resource.file_extent - m->sequence_offset < 56)
    return 0;
  const uint8_t *s = e->resource.bytes + m->sequence_offset;
  return w(s) == 0x00514553u && h(s + 12) == 32 && h(s + 14) == 7 && h(s + 44) == 28 &&
         h(s + 46) == 0x121 && !w(s + 48) && !w(s + 52);
}
static int em79_hold_impact(const struct voice *v)
{
  const gh_actor_model *model = v->model;
  const gh_actor_motion *c = model ? model->motion_owner : NULL;
  if (!c || !c->bound || !c->complete || !c->sequence_valid || c->b.model != model ||
      !gh_r804_entry_binding(&c->b) || !v->source_owner || v->part_index != -1 ||
      !gh_actor_motion_matches_enemy_call(model->enemy_entry, c, 0, 1, 0) || c->blend_frames || c->flags ||
      c->start_frame_bits)
    return 0;
  const unsigned state = w(model->root.bytes + 0x2f4);
  const unsigned row = state == 0x15600u ? 0x2118 : state == 0x35600u ? 0x2120 : 0;
  return row && c->motion.offset == w(c->b.resource + row) &&
         c->sequence_offset == w(c->b.resource + row + 4) &&
         ((v->info.program == 0x121) || (v->info.program == 0x123 && row == 0x2120));
}
static int core_fall_impact_profile(const struct voice *v,const uint8_t *p)
{
 const int16_t program=v->info.program;
 const int throw_impact=program==0x121&&(r103_boss_throw_player_voice_model(v)||em79_throw_player_impact(v)||
    registered_amplified_recipient_voice(v)||v->registered_critical);
 return (throw_impact||em79_hold_impact(v)||(program==0x123&&(player_fall_voice_model(v)||em00_counter_voice_model(v))))&&
    !v->requested_bank&&v->requested_program==program&&!v->info.bank&&
    h(p+4)==(program==0x121?147u:149u)&&w(p+6)==0x00640100u&&
    h(p+0xe)==0x23&&w(p+0x10)==0x00780078u&&w(p+0x14)==0x005a0040u&&
    w(p+0x18)==0x0080ff80u&&w(p+0x1c)==0x00ff0000u&&w(p+0x20)==0x00060005u&&
    !w(p+0x24)&&w(p+0x28)==0xffffu&&!w(p+0x2c);
}

static int r103_hurt5_impact_profile(const struct voice *v,const uint8_t *p,const uint8_t *sample)
{
 const int16_t program=v->info.program;
 if(!player_fall_voice_model(v)||v->part_index!=-1||!v->model->work||
    v->model->work->room!=0x103||h(v->model->root.bytes+0x2f4)!=0x0501||
    v->model->root.bytes[0x2f6]||v->model->root.bytes[0x2f7]||
    v->requested_bank||v->info.bank)return 0;
 const int second=v->requested_program==0x32;
 if(second?(program!=0x32&&program!=0x33):(v->requested_program!=0x2d||program!=0x2d))
  return 0;
 const unsigned alternate=program==0x33;
 return w(p)==((uint32_t)program<<16)&&w(p+4)==(second?0x01260023u+alternate:0x010f0022u)&&
    w(p+8)==(second?0x68u:0x268u)&&w(p+12)==0x00210000u&&
    w(p+16)==(second?0x006e006eu:0x005a005au)&&w(p+20)==0x005a0040u&&
    w(p+24)==(second?0x0080ff80u:0)&&w(p+28)==0x00ff0000u&&
    w(p+32)==(program==0x32?0x00030105u:0x00030005u)&&!w(p+36)&&w(p+40)==0xffffu&&!w(p+44)&&
    (!sample||(w(sample)==(second?0x6a360u:0x62fc0u)&&w(sample+4)==18000&&
     w(sample+8)==0x5fc080ffu&&!w(sample+12)));
}

static int r103_radial_source(const struct voice *v)
{
 const gh_actor_model *model=v->model;
 if(!model||!model->work||model->work->room!=0x103||model->root.size<=0x1684||
    model->root.original_vtable214!=0x41d220||!model->root.bytes)return 0;
 const uint8_t *p=model->root.bytes;
 return h(p+0x2fe)==0x100&&w(p+0x2f4)==0x00011900u&&p[0x1684]==1&&
    w(p+0x1660)==0xe&&w(p+0x1668)==90&&w(p+0x1670)==0x1c&&h(p+0x1680)==0x123;
}
static int core_ground_impact_profile(const struct voice *v,const uint8_t *p)
{
 if(v->part_index!=-1||v->requested_bank||v->info.bank||v->info.program!=v->requested_program)return 0;
 /* PL00 C8/CC layers both of these ground contacts on frame 28. */
 if(v->requested_program==0x135)
  return r103_radial_source(v)&&w(p)==0x01350000u&&w(p+4)==0x010000a4u&&w(p+8)==0x164&&
    w(p+12)==0x00230000u&&w(p+16)==0x006e006eu&&w(p+20)==0x010e0040u&&
    w(p+24)==0x02000200u&&w(p+28)==0x00ff0000u&&w(p+32)==0x00060005u&&
    !w(p+36)&&w(p+40)==0xffff&&!w(p+44);
 if(v->requested_program!=0x11c)return 0;
 const uint8_t *em03=r104_em03_voice_actor(v);
 const int kick=em03&&h(em03+0x2f4)==0x4500&&em03[0x2f6]==1&&!em03[0x2f7];
 int throw_impact=v->sequence_borrowed_grab_impact||devil_held_player_voice(v)||
    (!v->direct_request&&player_fall_voice_model(v)&&v->part_index==-1&&
     gh_r203_shield_hold_bound(v->model->motion_owner));
 if(player_fall_voice_model(v)&&v->model->work&&v->model->work->room==0x103){
  const uint8_t *actor=v->model->root.bytes;
  const int em0a=h(actor+0x2f4)==0x0801&&actor[0x2f6]==3&&!actor[0x2f7];
  throw_impact=throw_impact||em0a||r103_boss_throw_player_voice_model(v);
 }
 return (kick||throw_impact||r103_radial_source(v))&&
    w(p)==0x011c0000u&&w(p+4)==0x0100008eu&&w(p+8)==0x264&&
    w(p+12)==0x00220000u&&w(p+16)==0x006e006eu&&w(p+20)==0x005a0040u&&
    !w(p+24)&&!w(p+28)&&w(p+32)==0x00060005u&&!w(p+36)&&
    w(p+40)==0xffff&&!w(p+44);
}

static int certified_default_grab_program(const struct voice *,unsigned);
static int core_grab_impact_profile(const struct voice *v,const uint8_t *p)
{
 const int registered=certified_default_grab_program(v,0x134);
 if(v->sequence_default_grab&&!registered)return 0;
 return (registered||em00_counter_voice_model(v)||paired_grab_player_voice_model(v)||
    r103_boss_throw_player_voice_model(v))&&
    !v->requested_bank&&v->requested_program==0x134&&
    !v->info.bank&&v->info.program==0x134&&h(p+4)==163&&w(p+6)==0x01640100u&&
    p[0x9]==1&&h(p+0xe)==0x23&&w(p+0x10)==0x00780078u&&w(p+0x14)==0x010e0040u&&
    w(p+0x18)==0x01000100u&&w(p+0x1c)==0x00ff0000u&&w(p+0x20)==0x00060005u&&
    !w(p+0x24)&&w(p+0x28)==0xffffu&&!w(p+0x2c);
}
/* The player's original request is CORE 6E. The original RNG selects one of nine
 * program rows before the pending 308DA8 line test, even in mode zero. */
static int player_hurt_profile(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 if(!player_fall_voice_model(v)||v->part_index!=-1||v->requested_bank||
    v->requested_program!=0x6e||v->variants!=8||bank||program<0x6e||program>0x76)return 0;
 static const uint16_t pitch_min[]={0xff80,0,0,0,0xff80,0xff80,0,0xff80,0};
 static const uint32_t sample_offset[]={0x54300,0x56490,0x78450,0x82bc0,0x841f0,0x854b0,0x86830,0x878b0,0x88600};
 const unsigned variant=(unsigned)(program-0x6e);
 return !h(p)&&h(p+2)==(unsigned)program&&h(p+4)==0x48+variant&&
    w(p+6)==0x00500406u&&h(p+0xe)==0x21&&w(p+0x10)==0x007f007fu&&
    w(p+0x14)==0x005a0040u&&w(p+0x18)==(0x00800000u|pitch_min[variant])&&
    w(p+0x1c)==0x00ff0000u&&w(p+0x20)==(variant?4u:0x804u)&&w(p+0x24)==1&&
    w(p+0x28)==0xffffu&&!w(p+0x2c)&&w(sample)==sample_offset[variant]&&
    w(sample+4)==22050&&w(sample+8)==0x5fc080ffu&&!w(sample+12);
}

/* Original 25E790 voice for the two R100 opening enemies. Actor bank1
 * resolves to EM03.SES (stamp19) or EM00.SES (stamp20). */
#include "se_voice_r204_rest_death.inc"
static int enemy_death_cue_profile(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 if(v->registered_r201_pair_death)return r201_pair_death_profile(v,bank,program,p,sample);
 if(v->registered_r204_unarmed_death)return r204_unarmed_death_local_profile(v,bank,program,p,sample);
 if(v->registered_r204_rest_sound)return r204_rest_death_impact_profile(v,bank,program,p,sample);
 if(v->registered_late_death)return late_death_voice_profile(v,bank,program,p,sample);
 if(!v->source_owner||v->requested_program!=8||bank<1||bank==2||bank==3||
    (program!=8&&program!=9)||v->part_index!=-1)return 0;
 const uint8_t *r104=r104_em03_voice_actor(v);
 if(r104&&bank==1&&v->requested_bank==1&&h(r104+0x2f4)==0x0102&&
    r104[0x2f6]<=1&&!r104[0x2f7]&&!h(r104+0x54a)){
  /* 25ED00 uses the separate EM50.SES death recordings. */
  const int alternate=program==9;
  return h(p)==(uint16_t)bank&&h(p+2)==(uint16_t)program&&
    w(p+4)==(0x012e0008u+(unsigned)alternate)&&w(p+8)==0x25fu&&
    w(p+12)==0x00200000u&&w(p+16)==(alternate?0x00780078u:0x007d007du)&&
    w(p+20)==0x005a0040u&&w(p+24)==0x00c8ff38u&&!w(p+28)&&
    w(p+32)==(alternate?0x00010045u:0x00010145u)&&w(p+36)==0x400u&&
    w(p+40)==0xffffu&&!w(p+44)&&(!sample||
      (w(sample)==(alternate?0x1b750u:0x19e70u)&&w(sample+4)==11025&&
       w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
 }
 uint32_t dependency=0;
 int gate_em0a=0;
 if(v->model){
  const gh_title_player_view *root=&v->model->root;
  if(!root->bytes||root->size<0x642||root->original_vtable214!=0x4479c8||!v->model->work)return 0;
  const unsigned stamp=h(root->bytes+0x640);
  dependency=w(root->bytes+0x564);
  const int room=v->model->work->room;
  const int em202=h(root->bytes+0x2fe)==0x202;
  const int opening=room==0x100&&em202&&
      ((stamp==19&&dependency==0x203)||(stamp==20&&dependency==0x200));
  const int r102=room==0x102&&em202&&dependency==0x200&&root->size>0x1650&&
      h(root->bytes+0x2f4)==2&&!h(root->bytes+0x54a)&&
      ((stamp==0x10&&!root->bytes[0x1650])||(stamp==11&&root->bytes[0x1650]==5)||
       (stamp==7&&root->size>=0x17b8&&!root->bytes[0x1650]&&w(root->bytes+0x16c4)==2&&
        (!root->bytes[0x2f6]||(v->combat_profile&&root->bytes[0x2f6]==1))&&!root->bytes[0x2f7]&&
        (w(root->bytes+0x17b4)==3||w(root->bytes+0x17b4)==6)&&
        gh_enemy_entry_model_is_registered(v->model)&&v->model->enemy_entry->resource.kind==0x202&&
        v->model->enemy_entry->request.object_kind==0x202&&
        v->model->enemy_entry->request.dependency_kind==0x200&&
        v->model->enemy_entry->request.entry_number==7&&!v->model->enemy_entry->request.appearance&&
        !v->model->enemy_entry->request.flags&&!v->model->enemy_entry->request.dependency_flags));
  const int arena=(r103_em00_voice_actor(v)||r103_em03_voice_actor(v)||r103_em0a_voice_actor(v))&&
      !h(root->bytes+0x54a)&&
      (v->combat_profile||(h(root->bytes+0x2f4)==0x0102&&root->bytes[0x2f6]==0));
  const uint8_t *em0a=r102_em0a_voice_actor(v);
  gate_em0a=em0a&&((h(em0a+0x2f4)==0x0102&&em0a[0x2f6]<=1&&!em0a[0x2f7]&&!h(em0a+0x54a))||
      (v->requested_bank==bank&&v->model->motion_owner&&v->model->motion_owner->b.model==v->model&&
       gh_actor_motion_bound_em0a_standing_death(v->model->motion_owner)));
  const uint8_t *em03=r102_voice_actor(v);
  const int r102_em03=em03&&dependency==0x203&&stamp==8&&!em03[0x1650]&&h(em03+0x2f4)==2&&!h(em03+0x54a);
  const int boss=r103_boss_voice_actor(v)&&!h(root->bytes+0x54a)&&
      (v->combat_profile||(h(root->bytes+0x2f4)==0x0102&&!root->bytes[0x2f6]));
  const uint8_t *actor=root->bytes;
  const int west_formation=root->size>=0x16c8&&w(actor+0x16c4)==6&&actor[0x1650]==2&&
      ((stamp==3&&dependency==0x200)||(stamp==4&&dependency==0x202)||(stamp==5&&dependency==0x203));
  const int west_wave=root->size>=0x16c8&&w(actor+0x16c4)==2&&!actor[0x1650]&&
      ((stamp==29&&dependency==0x202)||(stamp==30&&dependency==0x203));
  const int at3=root->size>=0x16c8&&!w(actor+0x16c4)&&!actor[0x1650]&&
      ((stamp==32&&dependency==0x202)||(stamp==31&&dependency==0x200));
  const int north=root->size>=0x16c8&&w(actor+0x16c4)==6&&actor[0x1650]==5&&
      stamp==11&&dependency==0x203;
  const uint8_t *north_heavy=r100_stamp10_heavy_recoil_voice_actor(v);
  const gh_actor_motion *motion=v->model->motion_owner;
  const int registered_knockdown=h(actor+0x2f4)==0x0102&&motion&&motion->b.model==v->model&&
      gh_actor_motion_bound_em00_death(motion)&&v->requested_bank==bank;
  const int north_knockdown=north_heavy&&h(actor+0x2f4)==0x0102&&
      actor[0x2f6]<=1&&!actor[0x2f7]&&v->requested_bank==bank;
  const int west=room==0x100&&em202&&(west_formation||west_wave||at3||north||north_knockdown)&&
      h(actor+0x2f4)==0x0102&&!h(actor+0x54a);
  const int side=room==0x101&&em202&&
      ((dependency==0x200&&(stamp==0x16||stamp==0x18))||(dependency==0x202&&stamp==0x27)||
       (dependency==0x203&&(stamp==0x20||stamp==0x28)))&&root->size>0x1650&&root->bytes[0x1650]==6&&h(root->bytes+0x2f4)==2&&
      !h(root->bytes+0x54a)&&!root->bytes[0x2f7];
  if ((room == 0x101 && em202 && dependency == 0x20f && v->requested_bank == bank &&
       gh_enemy202_is_r101_em0f_defeat(root) && h(actor + 0x2f4) == 0x0102 && actor[0x2f6] <= 1 &&
       !actor[0x2f7]) ||
      (v->registered_r101_em0f_death && v->direct_request && v->requested_bank == bank &&
       r101_em0f_local_live(v)))
    return w(p) == ((uint32_t)program << 16 | (uint16_t)bank) &&
           w(p + 4) == (program == 8 ? 0x012e0006u : 0x012e0007u) && w(p + 8) == 0x25f &&
           w(p + 12) == 0x00200000u && w(p + 16) == 0x00780078u && w(p + 20) == 0x005a0040u &&
           w(p + 24) == 0x0064ff38u && !w(p + 28) &&
           w(p + 32) == (program == 8 ? 0x00010145u : 0x00010045u) && w(p + 36) == 0x400 &&
           w(p + 40) == 0xffff && !w(p + 44) &&
           (!sample || (w(sample) == (program == 8 ? 0xb3c0u : 0xda80u) && w(sample + 4) == 11025 &&
                        w(sample + 8) == 0x5fcb80ffu && !w(sample + 12)));
  if(room==0x101&&em202&&dependency==0x227&&bank==9&&v->requested_bank==bank&&
     root->size>0x1650&&actor[0x1650]==6&&gh_enemy202_is_r101_wave4_stamp(stamp)&&
     h(actor+0x2f4)==2&&actor[0x2f6]<=1&&!actor[0x2f7]&&!h(actor+0x54a))
   return w(p)==((uint32_t)program<<16|9u)&&
     w(p+4)==(program==8?0x012e0007u:0x012e0008u)&&
     w(p+8)==0x25f&&w(p+12)==0x00200000u&&
     w(p+16)==(program==8?0x007d007du:0x00780078u)&&
     w(p+20)==0x005a0040u&&w(p+24)==0x0064ff38u&&!w(p+28)&&
     w(p+32)==(program==8?0x00010145u:0x00010045u)&&
     w(p+36)==0x400&&w(p+40)==0xffff&&!w(p+44)&&
     (!sample||(w(sample)==(program==8?0xd2e0u:0xe360u)&&w(sample+4)==11025&&
                w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
  const int r102_area11_em02=room==0x102&&em202&&dependency==0x202&&stamp==0x17&&
      root->size>=0x17b8&&!actor[0x1650]&&w(actor+0x16c4)==2&&
      h(actor+0x2f4)==2&&!h(actor+0x54a)&&!actor[0x2f7]&&
      (!actor[0x2f6]||(v->combat_profile&&actor[0x2f6]==1))&&w(actor+0x17b4)==3&&
      gh_enemy_entry_model_is_registered(v->model)&&v->model->enemy_entry->resource.kind==0x202&&
      v->model->enemy_entry->request.object_kind==0x202&&v->model->enemy_entry->request.dependency_kind==0x202&&
      v->model->enemy_entry->request.entry_number==0x17&&!v->model->enemy_entry->request.appearance&&
      !v->model->enemy_entry->request.flags&&!v->model->enemy_entry->request.dependency_flags;
  if(!opening&&!r102&&!arena&&!gate_em0a&&!r102_em03&&!boss&&!west&&!side&&!registered_knockdown&&!r102_area11_em02)return 0;
 }else if(!v->combat_profile)return 0;
 if((dependency==0x202||!v->model)&&w(p+24)==0x0064ff38&&h(p+4)==(unsigned)(program-2))
  return w(p+4)==(0x012e0000u|(unsigned)(program-2))&&w(p+8)==0x25f&&
     w(p+12)==0x00200000u&&w(p+16)==(program==8?0x007d007du:0x00730073u)&&
     w(p+20)==0x005a0040u&&w(p+24)==0x0064ff38u&&!w(p+28)&&
     w(p+32)==(program==8?0x00010145u:0x00010045u)&&w(p+36)==0x400&&w(p+40)==0xffff&&!w(p+44)&&
     (!sample||(w(sample)==(program==8?0x6cf0u:0x8ae0u)&&w(sample+4)==11025&&
               w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
 if(gate_em0a||dependency==0x20a||(!v->model&&!w(p+24)))
  return w(p+4)==(program==8?0x012e0006u:0x012e0007u)&&w(p+8)==0x25f&&
     w(p+12)==0x00200000u&&w(p+16)==0x007d007du&&w(p+20)==0x005a0040u&&
     !w(p+24)&&!w(p+28)&&w(p+32)==(program==8?0x00010145u:0x00010045u)&&
     w(p+36)==0x400&&w(p+40)==0xffff&&!w(p+44)&&
     (!sample||(w(sample)==(program==8?0x10160u:0x122f0u)&&
               w(sample+4)==11025&&w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
 if(dependency==0x202)
  return w(p+4)==(program==8?0x012e0006u:0x012e0007u)&&w(p+8)==0x25f&&
    w(p+12)==0x00200000u&&w(p+16)==(program==8?0x007d007du:0x00730073u)&&
    w(p+20)==0x005a0040u&&w(p+24)==0x0064ff38u&&!w(p+28)&&
    w(p+32)==(program==8?0x00010145u:0x00010045u)&&w(p+36)==0x400u&&w(p+40)==0xffffu&&!w(p+44)&&
    (!sample||(w(sample)==(program==8?0x6cf0u:0x8ae0u)&&w(sample+4)==11025&&
     w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
 if(w(p+4)!=(program==8?0x012e0007u:0x012e0008u)||w(p+8)!=0x25f||
    h(p+12)||h(p+14)!=0x20||w(p+20)!=0x005a0040||w(p+24)!=0x0064ff38||w(p+28)||
    w(p+32)!=(program==8?0x00010145u:0x00010045u)||w(p+36)!=0x400||
    w(p+40)!=0xffff||w(p+44))return 0;
 if(dependency==0x20a||(!dependency&&!w(p+24)))
  return w(p+4)==(program==8?0x012e0006u:0x012e0007u)&&w(p+16)==0x007d007du&&!w(p+24)&&
    (!sample||(w(sample)==(program==8?0x10160u:0x122f0u)&&w(sample+4)==11025&&
      w(sample+8)==0x5fcb80ffu&&!w(sample+12)));
 if(w(p+4)!=(program==8?0x012e0007u:0x012e0008u)||w(p+24)!=0x0064ff38)return 0;
 const uint32_t gain=w(p+16);
 const uint32_t em03=program==8?0xa550u:0xbd40u;
 const uint32_t em00=program==8?0x7b40u:0xa4c0u;
 const int profile03=dependency!=0x200&&gain==(program==8?0x005f005fu:0x007d007du)&&
    (!sample||w(sample)==em03);
 const int profile00=dependency!=0x203&&gain==0x00780078u&&(!sample||w(sample)==em00);
 /* EM14.SES supplies both arena bosses, with its own death recordings. */
 const int profile14=(!dependency||dependency==0x214||dependency==0x215)&&
     gain==(program==8?0x00780078u:0x007d007du)&&
     (!sample||w(sample)==(program==8?0x147b0u:0x17120u));
 return (profile03||profile00||profile14)&&(!sample||
    (w(sample+4)==11025&&w(sample+8)==0x5fcb80ff&&!w(sample+12)));
}

/* EMAD.SES program 12h uses stamp 63, except R300 (19) and R607 (23). */
static int emad_room_loop(const struct voice *v,int16_t bank,int16_t program,const uint8_t *p)
{
 const gh_actor_model *model=v->model;
 if(!v->source_owner||bank<1||bank==2||bank==3||(program!=0x12&&program!=0)||v->requested_program!=program||
    v->part_index!=-1||!model||!model->work||
    (model->work->room!=0x105&&((model->work->room!=0x102&&model->work->room!=0x204&&model->work->room!=0x300&&model->work->room!=0x404&&
     model->work->room!=0x607&&model->work->room!=0x701&&model->work->room!=0x503&&model->work->room!=0x802)||program!=0x12))||
    model->root.original_vtable214!=0x44a528||!model->root.bytes||model->root.size<0x1554)
  return 0;
 const uint8_t *actor=model->root.bytes;
 if(h(actor+0x2fe)!=0x2ad||w(actor+0x564)!=0x2ad||h(actor+0x640)!=(model->work->room==0x300?19:model->work->room==0x607?23:63)||
    h(p)!=(unsigned)bank||h(p+2)!=(unsigned)program)return 0;
 if(program==0)
  return w(p+4)==0x02300000&&w(p+8)==0x264&&w(p+0xc)==0x00220000&&
    w(p+0x10)==0x007f007f&&w(p+0x14)==0x005a0040&&!w(p+0x18)&&!w(p+0x1c)&&
    w(p+0x20)==4&&!w(p+0x24)&&!w(p+0x28)&&!w(p+0x2c);
 return w(p+4)==0x04140000&&w(p+8)==0x278&&
    w(p+0xc)==0x00200000&&w(p+0x10)==0x00370037&&w(p+0x14)==0x005a0040&&
    !w(p+0x18)&&w(p+0x1c)==0x00050000&&w(p+0x20)==0x00030004&&w(p+0x24)==0x302&&
    w(p+0x28)==0xffff&&!w(p+0x2c);
}

/* The recovered 2923E8 birth request belongs to the newly initialized item,
 * after 316540/1C0068, position and hierarchy update. It is not an award cue. */
/* A D1 pickup issues CORE DF on PL00, the same cue used by the timed
 * boost. Check the live item while 1C0F18 still owns the collection.
 * Item availability for a room alone does not identify the producer. */
static int collecting_half_heal(const gh_actor_model *player)
{
 if(!player||!player->work||!player->pools||!player->pools->initialized||
    !player->pools->objects||player->pools->object_slots>player->pools->object_capacity)return 0;
 for(size_t i=0;i<player->pools->object_slots;i++){
  const gh_room_object_binding *binding=player->pools->objects+i;
  if(binding->kind!=GH_ROOM_OBJECT_OM||!binding->owner||!binding->object)continue;
  const gh_om_factory *factory=binding->owner;
  const gh_om_object *item=binding->object;
  if(factory->bindings.work!=player->work||factory->bindings.pools!=player->pools||
     item->handle!=binding->handle||item->runtime_kind!=0x3d1)continue;
  if(gh_om_item_health_001c0678(factory,&item->view,0x3d1))return 1;
 }
 return 0;
}

static const gh_om_object *registered_item_spawn_owner(const gh_actor_model *model,
 const gh_om_factory **factory)
{
 if(factory)*factory=NULL;
 if(!model||model->native_identity!=model||!model->ready||!model->pools||
    !model->pools->initialized||!model->pools->objects||!model->root.bytes||model->root.size<0x300||
    model->pools->object_slots>model->pools->object_capacity)return NULL;
 const uint16_t kind=h(model->root.bytes+0x2fe);
 if(kind!=0x3e2&&kind!=0x3dc&&kind!=0x3da&&!gh_om_roulette_orbs(kind))return NULL;
 for(size_t i=0;i<model->pools->object_slots;++i){
  const gh_room_object_binding *binding=model->pools->objects+i;
  if(binding->kind!=GH_ROOM_OBJECT_OM||!binding->owner||!binding->object)continue;
  const gh_om_factory *f=binding->owner;const gh_om_object *o=NULL;
  if (kind == 0x3da) {
    o = binding->object;
    if ((!gh_om_red_book_ticket(o)&&!gh_om_r301_key_casket(o)) ||
        (!gh_om_r301_key_casket(o)&&o->item_factory != f) || o->handle != binding->handle ||
        &o->initialization->model != model)
      continue;
    if (factory)
      *factory = f;
    return o;
  }
  if(f->bindings.pools!=model->pools||f->bindings.work!=model->work||
     !gh_om_factory_runtime_item_owner(f,&model->root,kind,&o)||
     o!=binding->object||o->handle!=binding->handle||&o->initialization->model!=model)continue;
  if(kind==0x3dc&&!gh_om_r700_reward_casket(o))continue;
  if(factory)*factory=f;
  return o;
 }
 return NULL;
}

static int registered_item_spawn_live(const struct voice *v)
{
 const gh_om_factory *factory=NULL;
 const gh_om_object *o=registered_item_spawn_owner(v->model,&factory);
 const gh_object_view *captured=&v->item_spawn_resource;
 return v->registered_item_spawn&&v->direct_request&&o&&factory==v->object_factory&&
    o->handle==v->object_handle&&o->resource.bytes==captured->bytes&&
    o->resource.file_extent==captured->file_extent&&
    same_finite_source(&o->resource.source,&captured->source)&&
    !gh_game_objects_validate_source(captured->source.owner,&captured->source,
                                     captured->bytes,captured->file_extent);
}

/* Original 2923E8 attaches CORE FA to the item created by 316540. */
static int item_drop_profile(const struct voice *v)
{
 const gh_actor_model *model=v->model;
 const uint8_t *p=v->descriptor;
 if(!v->source_owner||!model||!model->work||!model->root.bytes||model->root.size<0x690||
    model->root.original_vtable214!=0x429b88||v->part_index!=-1||
    v->requested_bank||v->info.bank||v->info.program!=v->requested_program)return 0;
 const unsigned kind=h(model->root.bytes+0x2fe);
 const int16_t room=model->work->room;
 const unsigned program=(unsigned)v->requested_program;
 if (v->registered_item_spawn &&
     (!registered_item_spawn_live(v) ||
      (program != 0xfa &&
       !(program == 0xfb && ((kind == 0x3dc && room == 0x700) || (kind == 0x3da && (room == 0x204 || room == 0x301 || room == 0x500)))))))
   return 0;
 const int open = program == 0xfb &&
                  ((kind == 0x3dc && room == 0x700) || (kind == 0x3da && (room == 0x204 || room == 0x301 || room == 0x500))) &&
                  v->registered_item_spawn;
 const int drop =
     program == 0xfa && ((kind == 0x3e2 || (kind == 0x3da && (room == 0x204 || room == 0x301 || room == 0x500)) || gh_om_roulette_orbs(kind))
                             ? v->registered_item_spawn
                             : gh_om_runtime_pickup_supported(room, (uint16_t)kind));
 const int collect=program==0xfc&&kind==0x3df&&gh_om_runtime_pickup_supported(room,0x3df)&&model->root.bytes[0x2f6]==4;
 if(!drop&&!collect&&!open)return 0;
 return !h(p)&&h(p+2)==program&&h(p+4)==(collect?0x7cu:open?0x7bu:0x7au)&&
    w(p+6)==(collect?0x00780104u:open?0x006e0105u:0x02780104u)&&!w(p+0xa)&&
    h(p+0xe)==0x23&&w(p+0x10)==0x00780078&&w(p+0x14)==0x005a0040&&
    !w(p+0x18)&&w(p+0x1c)==0x00ff0000&&w(p+0x20)==0x00030004&&
    !w(p+0x24)&&w(p+0x28)==0xffff&&!w(p+0x2c);
}

static int r300_door_voice_owner(const gh_actor_model *);
static int r507_door_voice_owner(const gh_actor_model *);
static int scene_door_open_profile(const struct voice *v);
static int r103_roulette_windup_cue(const struct voice *voice);
static unsigned room_prop_break_profile(const struct voice *v);
static int om_rocker_profile(const struct voice *,int16_t,int16_t,const uint8_t *,const uint8_t *);

static int r105_gate_loop_descriptor(const uint8_t *p)
{
 return w(p)==0x00100002u&&w(p+4)==0x00270005u&&w(p+8)==0x0000027cu&&
    w(p+12)==0x00200000u&&w(p+16)==0x00410041u&&w(p+20)==0x005a0040u&&
    !w(p+24)&&!w(p+28)&&w(p+32)==0x00030084u&&w(p+36)==0x300u&&
    w(p+40)==0xffffu&&!w(p+44);
}

static int r105_gate_close_descriptor(const uint8_t *p)
{
 return w(p)==0x00110002u&&w(p+4)==0x00170006u&&w(p+8)==0x0000025au&&
    w(p+12)==0x00200000u&&w(p+16)==0x00640078u&&w(p+20)==0x005a0040u&&
    !w(p+24)&&!w(p+28)&&w(p+32)==0x00030044u&&w(p+36)==0x300u&&
    w(p+40)==0xffffu&&!w(p+44);
}

static int r100_devil_scenery_voice_actor(const struct voice *v)
{
 const gh_actor_model *model=v->model;
 if(!model||!model->work||model->work->room!=0x100||
    model->root.size<0x17b8||model->root.original_vtable214!=0x4479c8)return 0;
 const uint8_t *actor=model->root.bytes;
 return actor&&h(actor+0x2fe)==0x220&&w(actor+0x564)==0x220&&h(actor+0x640)==0xff&&
    h(actor+0x2f4)==0x1101&&!actor[0x2f6]&&!actor[0x2f7]&&(h(actor+0x3ac)&0x100u);
}

static int boost_impact_voice(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 if(!v->source_owner||v->requested_bank||v->requested_program!=0x121||bank||program!=0x121||v->part_index!=-1)
  return 0;
 if(v->model){
  const uint8_t *at0b=r102_voice_actor(v);
  const int local=at0b&&v->model->root.size>=0x16c8&&
      ((w(at0b+0x564)==0x200&&h(at0b+0x640)==7)||(w(at0b+0x564)==0x202&&h(at0b+0x640)==0x17))&&
      !at0b[0x1650]&&w(at0b+0x16c4)==2&&h(at0b+0x2f4)==1&&!at0b[0x2f7]&&
      (!at0b[0x2f6]||(v->combat_profile&&at0b[0x2f6]==1));

  const uint8_t *arena_boss=r103_boss_voice_actor(v);
  const uint8_t *actor=v->model->root.bytes;
  /* Actual OM338 Give32 reaches 271DF4 with the registered gate EM0A.
   * Reuse unchanged CORE121; only an already admitted voice may prepare
   * again after the standing response advances to phase1. */
  const uint8_t *gate=r102_em0a_voice_actor(v);
  const int gate_ceramic=gate&&gh_enemy_entry_model_is_registered(v->model)&&
      v->model->root.size>=0x17d0&&w(gate+0x214)==0x4479c8&&
      h(gate+0x2f4)==0x0101&&!gate[0x2f7]&&
      (!gate[0x2f6]||(v->combat_profile&&gate[0x2f6]==1))&&
      h(gate+0x3ac)==0x09c1&&h(gate+0x54a)>0&&h(gate+0x54a)<0x8000&&
      !w(gate+0x17b4)&&w(gate+0x17c4)==1&&h(gate+0x17c8)==0x2a;
  const uint32_t dependency=arena_boss?w(arena_boss+0x564):0;
  const int side_actor=actor&&v->model->root.size>=0x17b8&&v->model->work&&
      v->model->work->room==0x101&&v->model->root.original_vtable214==0x4479c8&&
      h(actor+0x2fe)==0x202&&actor[0x1650]==6;
  const int side_em02=side_actor&&w(actor+0x564)==0x202&&h(actor+0x640)==0x27;
  const int side_em03=side_actor&&w(actor+0x564)==0x203&&h(actor+0x640)==0x28;
  const unsigned stamp=side_actor?h(actor+0x640):0;
  const int side_em27=side_actor&&w(actor+0x564)==0x227&&gh_enemy202_is_r101_wave4_stamp(stamp);
  const int heat_receiver=r103_em00_voice_actor(v)||arena_boss||side_em02||side_em03||side_em27;
  const uint32_t power=heat_receiver&&v->model->root.size>=0x17b8?w(actor+0x17b4):0;
  const int heat_contact=(power==12&&arena_boss)||power==5;
  const int standing_hit=heat_contact&&h(actor+0x2f4)==0x0101;
  const int em15_square=dependency==0x215&&power==3&&h(actor+0x2f4)==0x0001;
  const int side_square=(side_em02||side_em03||side_em27)&&power==3&&
      (h(actor+0x2f4)==0x0001||(h(actor+0x2f4)==0x0002&&!h(actor+0x54a)));
  const int active_impact=(standing_hit||em15_square||side_square)&&
      (!actor[0x2f6]||(v->combat_profile&&actor[0x2f6]==1))&&!actor[0x2f7];
  const int west_scenery=v->model->work&&v->model->work->room==0x100&&actor&&
      v->model->root.original_vtable214==0x4479c8&&v->model->root.size>=0x17b8&&
      h(actor+0x2fe)==0x202&&actor[0x1650]==5&&
      ((w(actor+0x564)==0x203&&h(actor+0x640)==11)||(w(actor+0x564)==0x200&&h(actor+0x640)==10))&&
      w(actor+0x16c4)==6&&h(actor+0x2f4)==0x1101&&!actor[0x2f7]&&!w(actor+0x17b4)&&
      (!actor[0x2f6]||(v->combat_profile&&actor[0x2f6]==1));
  /* Actual R100 ticks7716/8228/8231: unmanaged boosted Take12/12 reaches
   * 271DF4..271E08 and queues CORE121, including a fresh lethal phase1 hit. */
  const int west_boosted_hit=v->model->work&&v->model->work->room==0x100&&actor&&
      v->model->root.original_vtable214==0x4479c8&&v->model->root.size>=0x17b8&&
      h(actor+0x2fe)==0x202&&w(actor+0x564)==0x202&&h(actor+0x640)==32&&!actor[0x1650]&&
      !w(actor+0x16c4)&&(h(actor+0x2f4)==0x0101||
       (h(actor+0x2f4)==0x0701&&!h(actor+0x54a)))&&!actor[0x2f7]&&w(actor+0x17b4)==12&&
      (!actor[0x2f6]||(actor[0x2f6]==1&&(v->combat_profile||h(actor+0x2f4)==0x0701)));
  /* The authenticated R100 activation wave reaches271DF4 after Give2A/5.
   * A fresh phase1 voice remains rejected; an admitted voice may finish there. */
  const int west_heat_wave=v->model->work&&v->model->work->room==0x100&&actor&&
      v->model->root.size>=0x17b8&&v->model->root.original_vtable214==0x4479c8&&
      w(actor+0x214)==0x4479c8&&!actor[0x1650]&&!w(actor+0x16c4)&&
      ((h(actor+0x2fe)==0x220&&w(actor+0x564)==0x220&&h(actor+0x640)==0xff)||
       (h(actor+0x2fe)==0x202&&w(actor+0x564)==0x200&&h(actor+0x640)==31))&&
      h(actor+0x2f4)==0x0101&&!actor[0x2f7]&&w(actor+0x17b4)==5&&
      (!actor[0x2f6]||(v->combat_profile&&actor[0x2f6]==1));
  const int street_boosted=at0b&&v->model->root.size>=0x17b8&&
      w(actor+0x564)==0x203&&h(actor+0x640)==8&&!actor[0x1650]&&
      h(actor+0x2f4)==0x0101&&!actor[0x2f7]&&w(actor+0x17b4)==12&&
      h(actor+0x54a)&&w(actor+0x17ac)==h(actor+0x54a)+18u&&w(actor+0x17ac)<=h(actor+0x548)&&
      (!actor[0x2f6]||(v->combat_profile&&actor[0x2f6]==1))&&
      gh_enemy_entry_model_has_registered_resource(v->model);
  if(!gate_ceramic&&!west_scenery&&!street_boosted&&!west_boosted_hit&&!west_heat_wave&&!r100_devil_scenery_voice_actor(v)&&!active_impact&&!local&&
     !r102_east_em27_voice(v,0x1101,0)&&
     !(v->combat_profile&&r102_east_em27_voice(v,0x1101,1)))return 0;
 }else if(!v->combat_profile)return 0;
 return w(p)==0x01210000u&&w(p+4)==0x01000093u&&w(p+8)==0x64u&&
    w(p+12)==0x00230000u&&w(p+16)==0x00780078u&&w(p+20)==0x005a0040u&&
    w(p+24)==0x0080ff80u&&w(p+28)==0x00ff0000u&&w(p+32)==0x00060005u&&
    !w(p+36)&&w(p+40)==0xffffu&&!w(p+44)&&
    (!sample||(w(sample)==0x176d0u&&w(sample+4)==20000&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
}

/* The active PL00 aura emits CORE 3D and the six-tick CORE 11F cue. */
static int player_active_heat_voice(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 const gh_actor_model *model=v->model;
 if(!v->source_owner||!model||!model->work||!model->root.bytes||model->root.size<0x15f8||
    !gh_player_heat_room(model->work->room)||model->root.original_vtable214!=0x41d220||
    h(model->root.bytes+0x2fe)!=0x100||h(model->root.bytes+0x5f2)!=3||
    (w(model->root.bytes+0x15f4)&0x20u)||bank||
    v->requested_bank||v->requested_program!=program||v->part_index!=-1)return 0;
 if(program==0x3d)
  return w(p)==0x003d0000u&&w(p+4)==0x01140029u&&w(p+8)==0x25au&&w(p+12)==0x00230000u&&
    w(p+16)==0x00780078u&&w(p+20)==0x005a0040u&&w(p+24)==0x00800080u&&
    w(p+28)==0x00ff0000u&&w(p+32)==4&&!w(p+36)&&w(p+40)==0xffffu&&!w(p+44)&&
    (!sample||(!w(sample)&&w(sample+4)==22050&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
 if(program!=0x11f)return 0;
 return w(p)==0x011f0000u&&w(p+4)==0x02040091u&&w(p+8)==0x6eu&&w(p+12)==0x00230000u&&
    w(p+16)==0x00780078u&&w(p+20)==0x005a0040u&&w(p+24)==0x0080ff80u&&
    w(p+28)==0x00ff0000u&&w(p+32)==0x00060005u&&!w(p+36)&&w(p+40)==0xffffu&&!w(p+44)&&
    (!sample||(w(sample)==0x3beb0u&&w(sample+4)==16000&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
}

/* Frame22 CORE29 belongs to a captured borrowed1A7C invocation. Its
 * finite resource survives the next1A84 C1; current PL00 state is not a
 * substitute for the original SEQ/registry proof. */
static int r104_pair_core29_source(const struct voice *v)
{
 const gh_actor_model *m=v->model;const gh_object_view *r=&v->r104_pair_resource;
 return v->sequence_r104_pair==1&&v->source_owner&&v->part_index==-1&&
    !v->requested_bank&&v->requested_program==0x29&&
    (!v->setup_stage||(!v->info.bank&&v->info.program==0x29))&&
    m&&m->native_identity==m&&m->bound&&m->parts_ready&&m->work&&(m->work->room==0x104||m->work->room==0x202)&&
    m->root.bytes&&m->root.size>=GH_TITLE_PLAYER_BYTES&&m->root.original_vtable214==0x41d220&&
    w(m->root.bytes+0x214)==0x41d220&&h(m->root.bytes+0x2fe)==0x100&&
    r->kind==0x203&&r->bytes&&r->file_extent_known&&r->file_extent<=r->size&&r->file_extent>=0x1a84&&
    r->source.owner&&!gh_game_objects_validate_source(r->source.owner,&r->source,r->bytes,r->file_extent);
}

/* PL00 finish clip 78460 submits its original attached CORE29 and 12D. */
static int player_heat_finish_voice(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 const gh_actor_model *m=v->model;
 if(!v->source_owner||!m||!m->work||!m->root.bytes||m->root.size<=0x1684||
    m->root.original_vtable214!=0x41d220||
    h(m->root.bytes+0x2fe)!=0x100||
    !((gh_player_heat_room(m->work->room)&&w(m->root.bytes+0x2f4)==0x00010900u&&m->root.bytes[0x1684]==1)||
      (program==0x29&&r104_pair_core29_source(v)))||
    bank||v->requested_bank||v->requested_program!=program||
    v->part_index!=-1)return 0;
 if(w(p+20)!=0x005a0040u||w(p+32)!=5||w(p+40)!=0xffffu||w(p+44))return 0;
 if(program==0x29)
  return w(p)==0x00290000u&&w(p+4)==0x020b001eu&&w(p+8)==0x46u&&
    w(p+12)==0x00100000u&&w(p+16)==0x00500050u&&w(p+24)==0x00800080u&&
    w(p+28)==0x00010000u&&w(p+36)==0x300u&&
    (!sample||(w(sample)==0x95340u&&w(sample+4)==16000&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
 if(program==0x12d)
  return w(p)==0x012d0000u&&w(p+4)==0x020b009cu&&w(p+8)==0x78u&&
    w(p+12)==0x00130000u&&w(p+16)==0x007f007fu&&w(p+24)==0x00c800c8u&&
    w(p+28)==0x00ff0000u&&!w(p+36)&&
    (!sample||(w(sample)==0x49880u&&w(sample+4)==22050&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
 return 0;
}

static int r100_player_roulette_source(const struct voice *voice,unsigned state)
{
 const gh_actor_model *model=voice->model;
 return voice->source_owner&&voice->part_index==-1&&model&&model->work&&
    model->work->room==0x100&&model->root.bytes&&model->root.size>=0x5ec&&
    model->root.original_vtable214==0x41d220&&h(model->root.bytes+0x2fe)==0x100&&
    h(model->root.bytes+0x2f4)==state&&model->root.bytes[0x2f6]==1&&!model->root.bytes[0x2f7];
}

static int r103_roulette_motion_voice_profile(const struct voice *voice,
    int16_t bank,int16_t program,const uint8_t *row,const uint8_t *sample)
{
 const gh_actor_model *model=voice->model;
 if(!voice->source_owner||bank!=3||program<0x1a||program>0x1c||
    voice->requested_bank||voice->requested_program!=program+200||voice->part_index!=-1||
    !model||!model->work||((model->work->room!=0x103&&model->work->room!=0x104&&model->work->room!=0x200)&&
      !r100_player_roulette_source(voice,0x2300))||
    !model->root.bytes||
    model->root.size<0x300||model->root.original_vtable214!=0x41d220||
    h(model->root.bytes+0x2fe)!=0x100)
  return 0;
 /* 112318 binds PL00 218. The first C6760 record at frame 8 is E2
  * only, using the same remap and actual sample as 0450's fourth cue. */
 const int command7=model->work->room==0x103&&w(model->root.bytes+0x2f4)==0x00012000&&program==0x1a;
 if(!command7&&h(model->root.bytes+0x2f4)!=0x2300)return 0;
 /* PL00 motion 0450 asks for CORE E2/E3/E4. Original audio remapping
  * resolves these to the WAVE table in PL00 rows 1A/1B/1C. */
 static const uint32_t offsets[]={0x12c80,0x13da0,0x18730};
 const unsigned i=(unsigned)(program-0x1a);
 return w(row)==((uint32_t)program<<16|3u)&&w(row+4)==0x000f0017u+i&&
    w(row+8)==(i==2?0x28u:0x50u)&&w(row+12)==0x00210000u&&
    w(row+16)==(i==2?0x007d007du:0x007f007fu)&&w(row+20)==0x005a0040u&&
    !w(row+24)&&w(row+28)==0x00ff0000u&&w(row+32)==5&&!w(row+36)&&
    w(row+40)==0xffffu&&!w(row+44)&&w(sample)==offsets[i]&&w(sample+4)==11025&&
    w(sample+8)==0x5fcb80ffu&&!w(sample+12);
}

static int player_evade_award_voice(const struct voice *voice,int16_t bank,int16_t program,
 const uint8_t *row,const uint8_t *sample)
{
 const gh_actor_model *model=voice->model;
 if(!voice->source_owner||voice->requested_bank||voice->part_index!=-1||
    !model||!model->root.bytes||model->root.size<0x300||model->root.original_vtable214!=0x41d220||
    h(model->root.bytes+0x2fe)!=0x100||w(row+20)!=0x005a0040u||w(row+28)!=0x00ff0000u||
    w(row+36)||w(row+40)!=0xffffu||w(row+44)||w(sample+12))return 0;
 /* 129430 requests CORE EE. The original bank remap and one MT draw select
  * PL00 row 0x26 or 0x27, separate samples with the same voice policy. */
 if(bank==3&&voice->requested_program==0xee&&(program==0x26||program==0x27)){
  const int alternate=program==0x27;
  return w(row+4)==(alternate?0x000f001fu:0x000f001eu)&&w(row+8)==0x41&&
      w(row+12)==0x00210000u&&w(row+16)==0x00730073u&&!w(row+24)&&
      w(row+32)==(alternate?5u:0x105u)&&w(sample)==(alternate?0x1c890u:0x1baf0u)&&
      w(sample+4)==11025&&w(sample+8)==0x5fcb80ffu;
 }
 /* The fifth consecutive evade also requests the original CORE 36 cue. */
 return bank==0&&program==0x36&&voice->requested_program==0x36&&
     w(row+4)==0x01260026u&&w(row+8)==0x68&&w(row+12)==0x00210000u&&
     w(row+16)==0x006e006eu&&w(row+24)==0x0080ff80u&&w(row+32)==0x00030005u&&
     w(sample)==0x58c80u&&w(sample+4)==16000&&w(sample+8)==0x5fc080ffu;
}

/* The landing instant mints the cue; its tail follows stable registration,
 * not the already advanced OM phase, velocity or detached child rotation. */
static const gh_object_view *om363_ground_voice_live(const struct voice *v)
{
 if(v->registered_om363_ground&&v->model&&v->ems363_factory&&!v->object_factory){
  const gh_enemy_weapon *item=v->ems363_factory;
  if(!gh_ems_weapon_live(v->model->pools,item,v->object_handle,v->model,v->om363_resource.kind,1))return NULL;
  const gh_object_view *r=&item->resource,*old=&v->om363_resource;
  return r->bytes==old->bytes&&r->file_extent==old->file_extent&&
     same_finite_source(&r->source,&old->source)?r:NULL;
 }
 if(!v->registered_om363_ground||!v->model||!v->object_factory||!v->object_handle)return NULL;
 const gh_om_factory *f=v->object_factory;void *live=NULL;gh_actor_model *model=NULL;
 if(!f->bound||!f->bindings.pools||
    gh_room_object_lookup(f->bindings.pools,v->object_handle,GH_ROOM_OBJECT_OM,f,&live)||!live||
    gh_om_factory_model_at(f,v->object_handle,&model)||model!=v->model||
    f->bindings.pools!=model->pools||f->bindings.work!=model->work)return NULL;
 const gh_om_object *o=live;const gh_object_view *r=&o->resource,*old=&v->om363_resource;
 if(!o->runtime_created||o->runtime_kind!=0x363||o->source.bytes||!o->registered||o->handle!=v->object_handle||
    r->bytes!=old->bytes||r->file_extent!=old->file_extent||r->file_extent_known!=old->file_extent_known||r->kind!=old->kind||
    !same_finite_source(&r->source,&old->source)||!o->resource_manager||
    gh_game_objects_validate_source(o->resource_manager,&r->source,r->bytes,r->file_extent))return NULL;
 return r;
}
static int om363_ground_voice_profile(const struct voice *v,int16_t bank,int16_t program,const uint8_t *p,const uint8_t *sample)
{
  /* 42A120[3B7-361]=1C9D4C authors room2:27. The original
  * landing receiver minted the factory receipt; its tail follows registration. */
  if (v->om363_resource.kind == 0x3b7) {
    if (!v->direct_request || !v->source_owner || v->part_index != -1 || bank != 2 || program != 0x27 ||
        v->requested_bank != 2 || v->requested_program != 0x27 || !v->ems363_factory ||
        !gh_r204_dropped3b7_factory(v->ems363_factory, v->model) || !om363_ground_voice_live(v))
      return 0;
    static const uint32_t descriptor[12] = {0x270002u, 0x20d0008u, 0x248u,  0x200000u,
                                            0x6e006eu, 0x5a0040u,  0xfe70u, 0x60000u,
                                            0x30004u,  0x300u,     0xffffu, 0x0u};
    static const uint32_t pcm[4] = {0x1b620u, 0x36b0u, 0x5fc080ffu, 0x0u};
    return !memcmp(p, descriptor, 48) && (!sample || !memcmp(sample, pcm, 16));
  }
 const int om361=v->om363_resource.kind==0x361 || (v->om363_resource.kind==0x368&&v->ems363_factory&&gh_r200_dropped368_factory(v->ems363_factory,v->model));
 if(!v->direct_request||!v->source_owner||v->part_index!=-1||bank||v->requested_bank||
    program!=(om361?0x115:0x11e)||v->requested_program!=program||!om363_ground_voice_live(v))return 0;
 return w(p)==((uint32_t)program<<16)&&w(p+4)==(om361?0x020b0088u:0x020b0090u)&&w(p+8)==0x248&&
    w(p+12)==0x00200000u&&w(p+16)==(om361?0x00780078u:0x006e006eu)&&w(p+20)==0x005a0040u&&
    w(p+24)==0xfe70fe00u&&w(p+28)==0x00060000u&&w(p+32)==5&&w(p+36)==0x300&&w(p+40)==0xffffu&&!w(p+44)&&
    (!sample||(w(sample)==(om361?0x7eca0u:0xcbcc0u)&&w(sample+4)==(om361?16000u:20000u)&&
       w(sample+8)==0x5fc080ffu&&!w(sample+12)));
}

/* Original 1AF500/1AF7A4 use CORE106/107 on the same registered cOm35D.
 * Shared CORE PCM0 already supplies decoding/pitch/spatial output. */
static int registered_object_core_cue(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *row,const uint8_t *sample)
{
 if(!v->source_owner||!v->model||v->part_index!=-1||bank||(program!=0x106&&program!=0x107)||
    v->requested_bank||v->requested_program!=program||!v->object_handle)return 0;
 const gh_om_factory *factory=NULL;const gh_om_object *object=gh_om_registered_model_owner(v->model,&factory);
 if(!object||factory!=v->object_factory||object->handle!=v->object_handle||
    object->source.type!=0x35d||object->view.original_vtable214!=0x428090||
    object->view.size<0xaf8||object->view.bytes[0xaf0]!=1)return 0;
 const int down=program==0x107;
 if(w(object->view.bytes+0x2f4)!=(down?0x00010200u:0x00020000u))return 0;
 return w(row)==((uint32_t)program<<16)&&w(row+4)==0x01300000u&&w(row+8)==0x26eu&&
    w(row+12)==0x00220000u&&w(row+16)==0x007f007fu&&w(row+20)==0x005a0040u&&
    !w(row+24)&&!w(row+28)&&w(row+32)==4&&!w(row+36)&&w(row+40)==(down?0x24u:0x22u)&&!w(row+44)&&
    /* +04 selects PCM slot zero for both. +28 is the reverb index. */
    (!sample||(w(sample)==0x40b70&&w(sample+4)==18000&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
}

/* R601 REL1810 starts the cart's room-bank loop on its root. Keep
 * the object identity through each spatial update and the final stop. */
static int r601_handcart_loop(const struct voice *v, int16_t bank, int16_t program, const uint8_t *p)
{
  const gh_actor_model *m = v->model;
  if (bank != 2 || program != 0x94 || v->requested_bank != 2 || v->requested_program != 0x94 ||
      !v->source_owner || v->part_index != -1 || !m || !m->work || m->work->room != 0x601 ||
      !m->root.bytes || m->root.size != 0x600 || h(m->root.bytes + 0x2fe) != 0x41e)
    return 0;
  const gh_om_object *o = gh_om_registered_model_owner(m, NULL);
  if (!o || o->source.type != 0x41e || o->view.bytes != m->root.bytes)
    return 0;
  return w(p) == 0x940002u && w(p + 4) == 0x2190004u && w(p + 8) == 0x254u && w(p + 12) == 0x200000u &&
         w(p + 16) == 0x6e006eu && w(p + 20) == 0x5a0040u && w(p + 24) == 0xfe00fe00u &&
         w(p + 28) == 0x40000u && w(p + 32) == 0x30005u && w(p + 36) == 0x300u && w(p + 40) == 0xffffu &&
         !w(p + 44);
}
/* R700 uses the same original1B0CE8 runtime OM364. Authenticate the
 * published native model and actual resource before sharing its CORE PCM. */
static int r700_om364_voice_owner(const gh_actor_model *model)
{
  if (!model || model->native_identity != model || !model->work || model->work->room != 0x700 ||
      !model->pools || !model->ready || !model->parts_ready)
    return 0;
  const gh_room_pools *pools = model->pools;
  if (!pools->initialized || !pools->objects || pools->object_slots > pools->object_capacity)
    return 0;
  for (size_t i = 0; i < pools->object_slots; i++) {
    const gh_room_object_binding *binding = pools->objects + i;
    if (binding->kind != GH_ROOM_OBJECT_OM || !binding->owner || !binding->object)
      continue;
    const gh_om_object *o = binding->object;
    const gh_om_factory *f = binding->owner;
    if (o->view.bytes != model->root.bytes)
      continue;
    if (!o->registered || !o->runtime_created || o->runtime_kind != 0x364 ||
        o->runtime_resource_id != 0xffff || o->handle != binding->handle || o->source.bytes ||
        !o->initialization || f->bindings.pools != pools || f->bindings.work != model->work ||
        !o->resource_manager || !o->resource.file_extent_known || o->resource.kind != 0x364 ||
        !o->resource.file_extent || o->resource.file_extent > o->resource.size ||
        gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes,
                                        o->resource.file_extent))
      return 0;
    gh_actor_model *canonical = NULL;
    return !gh_om_factory_model_at(f, o->handle, &canonical) && canonical == model &&
           model->root.bytes == o->view.bytes && model->root.alias_f0 == o->view.alias_f0;
  }
  return 0;
}
static int r101_om364_fuse_loop(const struct voice *v,int16_t bank,int16_t program,const uint8_t *p)
{
 const gh_actor_model *model=v->model;
 if(!v->source_owner||!model||!model->work||(model->work->room!=0x101&&!r700_om364_voice_owner(model))||v->part_index!=-1||
    v->requested_program!=0x117||bank||program!=0x117||!model->root.bytes||
    model->root.size!=0x680||model->root.original_vtable214!=0x4282f0||
    h(model->root.bytes+0x2fe)!=0x364)return 0;
 return w(p)==0x01170000u&&w(p+4)==0x021e008au&&w(p+8)==0x25a&&
    w(p+12)==0x00200000u&&w(p+16)==0x00500050u&&w(p+20)==0x005a0040u&&
    w(p+24)==0x00c8ff80u&&w(p+28)==0x00030000u&&w(p+32)==0x00060005u&&
    w(p+36)==0x402u&&w(p+40)==0xffffu&&!w(p+44);
}

static int r202_dagger_voice_live(const struct voice *v)
{
 if(!v->registered_r202_dagger||!v->model||!v->source_owner||v->part_index!=-1)return 0;
 const gh_om_factory *factory=NULL;const gh_om_object *o=gh_om_r202_dagger_owner(v->model,&factory);
 const gh_object_view *r=&v->r202_dagger_resource;
 return o&&factory==v->object_factory&&o->handle==v->object_handle&&o->resource.bytes==r->bytes&&o->resource.file_extent==r->file_extent&&
  o->resource.source.owner==r->source.owner&&o->resource.source.owner_identity==r->source.owner_identity&&o->resource.source.generation==r->source.generation&&
  !gh_game_objects_validate_source(o->resource_manager,&r->source,r->bytes,r->file_extent);
}
static int r202_dagger_voice_profile(const struct voice *v,int16_t bank,int16_t program,const uint8_t *p,const uint8_t *sample)
{
 if(!r202_dagger_voice_live(v)||bank||(program!=0x101&&program!=0x102)||v->requested_bank||v->requested_program!=0x101)return 0;
 return w(p)==((uint32_t)(uint16_t)program<<16)&&w(p+4)==0x0406007fu+(unsigned)(program-0x101)&&w(p+8)==0x250&&w(p+12)==0x00200000u&&w(p+16)==0x006e006eu&&
  w(p+20)==0x005a0040u&&w(p+24)==0x0080ff00u&&w(p+28)==0x00060000u&&w(p+32)==(program==0x101?0x00040104u:0x00040004u)&&w(p+36)==0x300&&w(p+40)==0xffff&&!w(p+44)&&
  (!sample||(w(sample)==0x794e0u&&w(sample+4)==14000u&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
}
static int r801_projectile_hit_live(const struct voice*v)
{
 if(!v->registered_r801_projectile_hit||!v->direct_request||!v->source_owner||v->part_index!=-1||
  v->requested_bank||v->requested_program!=2||v->info.bank||v->info.program!=2||v->variants)return 0;
 if(v->r801_projectile_hit_detached)return !v->model;
 const gh_om_factory*f=NULL;const gh_om_object*o=gh_om3be_r801_registered_owner(v->model,&f);
 const gh_object_view*r=&v->r801_projectile_hit_resource;
 return o&&f==v->object_factory&&o->handle==v->object_handle&&o->resource.bytes==r->bytes&&
  o->resource.file_extent==r->file_extent&&same_finite_source(&o->resource.source,&r->source)&&
  !gh_game_objects_validate_source(o->resource_manager,&r->source,r->bytes,r->file_extent);
}
#include "se_voice_r700_36a_hit.inc"
#include "se_voice_r300_ticket.inc"
#include "se_voice_r505_3b0.inc"
static int radial_or_om364_one_shot(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *row,const uint8_t *sample)
{
 if(bank==2&&program==v->info.program&&r600_outer_voice(v,NULL,sample))return !memcmp(row,v->descriptor,48);
 if(v->registered_r505_3b0)return r505_3b0_voice_profile(v,bank,program,row,sample);
 if(v->registered_r300_ticket)return r300_ticket_voice_profile(v,bank,program,row,sample);
 if(v->registered_r201_machine)return r201_machine_voice_profile(v,bank,program,row,sample);
 if(v->registered_r700_36a_hit)return r700_36a_hit_profile(v,bank,program,row,sample);
 if(v->registered_r202_dagger)return r202_dagger_voice_profile(v,bank,program,row,sample);
 if(v->registered_r801_projectile_hit){
  if(!r801_projectile_hit_live(v))return 0;
  /* The detached CORE PCM retains its latched position without the OM. */
  return !bank&&program==2&&w(row)==0x00020000u&&w(row+4)==0x01020001u&&w(row+8)==0x26eu&&
   w(row+12)==0x00230000u&&w(row+16)==0x007f007fu&&w(row+20)==0x005a0040u&&!w(row+24)&&
   w(row+28)==0x00ff0000u&&w(row+32)==0x00060005u&&!w(row+36)&&w(row+40)==0xffffu&&!w(row+44)&&
   (!sample||(w(sample)==0x436f0u&&w(sample+4)==18000u&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
 }
 const gh_actor_model *model=v->model;
 if(!v->source_owner||!model||!model->work||v->part_index!=-1||bank||
    v->requested_program!=program||!model->root.bytes)return 0;
 const int grenade=(model->work->room==0x101||r700_om364_voice_owner(model))&&model->root.size==0x680&&
    model->root.original_vtable214==0x4282f0&&h(model->root.bytes+0x2fe)==0x364;
 if(!grenade&&(v->requested_bank||program!=2||(!r103_radial_source(v)&&!r801_projectile_hit_live(v))))return 0;
 if(program==0x118)
  return w(row)==0x01180000u&&w(row+4)==0x021e008bu&&w(row+8)==0x25a&&
    w(row+12)==0x00200000u&&w(row+16)==0x007f007fu&&w(row+20)==0x005a0040u&&
    w(row+24)==0x0080ff80u&&!w(row+28)&&w(row+32)==0x00060005u&&
    w(row+36)==0x302u&&w(row+40)==0xffffu&&!w(row+44)&&
    (!sample||(w(sample)==0xbe90u&&w(sample+4)==14000u&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
 return program==2&&w(row)==0x00020000u&&w(row+4)==0x01020001u&&w(row+8)==0x26e&&
    w(row+12)==0x00230000u&&w(row+16)==0x007f007fu&&w(row+20)==0x005a0040u&&
    !w(row+24)&&w(row+28)==0x00ff0000u&&w(row+32)==0x00060005u&&
    !w(row+36)&&w(row+40)==0xffffu&&!w(row+44)&&
    (!sample||(w(sample)==0x436f0u&&w(sample+4)==18000u&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
}

#ifdef GH_NATIVE_STARTUP_QA
/* Failure-only typed facts: no native/guest addresses, resource bytes or
 * path names. Preserve the failed caller's environment and errno. */
static void qa_update_failure(gh_se_voice_engine *s,const struct voice *v,gh_voice_status status,const char *stage)
{
 const int saved_errno=errno;fenv_t env;const int saved_env=fegetenv(&env)==0;
 if(!v){fprintf(stderr,"QA_SE_UPDATE_FAILURE {\"stage\":\"unbound\",\"status\":%u,\"voice_known\":0}\n",status);if(saved_env)(void)fesetenv(&env);errno=saved_errno;return;}
 const gh_actor_model *m=v->model;const uint8_t *a=m?m->root.bytes:NULL;const size_t n=m?m->root.size:0;
 fprintf(stderr,"QA_SE_UPDATE_FAILURE {\"voice_known\":1,\"pending\":%u,\"native_voice\":%u,\"stage\":\"%s\",\"status\":%u,\"request_bank\":%d,\"request_program\":%d,\"bank\":%d,\"program\":%d,\"flags\":%u,\"gain_flags\":%u,\"descriptor_flags\":%u,\"descriptor_gain_flags\":%u,\"descriptor_sample\":%u,\"part\":%d,\"mode\":%u,\"kind\":%u,\"state\":%u,\"speed_bits\":%u,\"model_bound\":%u,\"model_identity\":%u,\"probe_bound\":%u,\"owner_bound\":%u,\"adx_bound\":%u,\"external_channels\":%u,\"pcm_ready\":%u,\"pcm_frames\":%llu,\"voice_frames\":%u,\"sample_rate\":%u,\"pitch\":%u,\"env_known\":%u,\"system_flags\":%u,\"game_flags\":%u,\"gain_bits\":%u,\"output_mode\":%u,\"se_level\":%u,\"reverb\":%u}\n",
  v->info.pending,v->info.native_voice!=0,stage?stage:v->qa_pending_stage?v->qa_pending_stage:"unknown",status,v->requested_bank,v->requested_program,v->info.bank,v->info.program,
  v->flags18,v->flags1c,v->descriptor[0x20],v->descriptor[0x25]|(unsigned)v->descriptor[0x26]<<8,h(v->descriptor+4),v->part_index,v->info.position_mode,
  a&&n>=0x300?h(a+0x2fe):0,a&&n>=0x2f8?w(a+0x2f4):0,a&&n>=0x5ac?w(a+0x5a8):0,
  m&&m->bound,m&&m->native_identity==m,v->probe!=NULL,v->source_owner!=NULL,s->sequence.disc!=NULL,v->external_channels,
  v->pcm.samples!=NULL,(unsigned long long)v->pcm.frames,v->info.frames,v->info.rate,v->info.pitch_q12,v->qa_pending_env,v->qa_pending_system,v->qa_pending_game,v->qa_pending_gain,
  v->qa_pending_output,v->qa_pending_level,v->qa_pending_reverb);
 if(saved_env)(void)fesetenv(&env);errno=saved_errno;
}
#define QA_UPDATE_SELECT(s,index,name) do{(s)->qa_update_voice=(index);(s)->voices[index].qa_pending_stage=(name);(s)->voices[index].qa_pending_env=0;}while(0)
#define QA_PENDING_STAGE(v,name) ((v)->qa_pending_stage=(name))
#define QA_PENDING_ENV(v,e) do{(v)->qa_pending_env=1;(v)->qa_pending_system=(e)->system_flags_5e4;(v)->qa_pending_game=(e)->game_flags_5d8;(v)->qa_pending_gain=(e)->gain64_bits;(v)->qa_pending_output=(e)->output_mode;(v)->qa_pending_level=(e)->se_level_q8;(v)->qa_pending_reverb=(e)->reverb;}while(0)
#else
#define QA_UPDATE_SELECT(s,index,name) ((void)0)
#define QA_PENDING_STAGE(v,name) ((void)0)
#define QA_PENDING_ENV(v,e) ((void)0)
#endif

#ifdef GH_NATIVE_STARTUP_QA
static void qa_pcm_prepare(gh_se_voice_engine *s,const struct voice *v,int16_t bank,
 int16_t program,const uint8_t *p,const char *where,unsigned line)
{
 const gh_actor_model *model=v->model;
 const uint8_t *actor=model?model->root.bytes:NULL;
 const size_t size=model?model->root.size:0;
 gh_sound_span sample={0},tail={0};
 const int found=gh_audio_sample_at(s->registry,bank,h(p+4),&sample,&tail)==GH_AUDIO_OK&&sample.size==16;
 fprintf(stderr,"QA_SE_PCM where=%s line=%u request=%d/%d selected=%d/%d root=%zu room=%04X "
    "kind=%04X dep=%04X stamp=%u app=%u home=%u state=%08X flags16D0=%08X flags16D4=%08X "
    "combat=%u direct5_origin=%u pitch_setup=%u selected_pitch=%u age=%u ee_age=%u pending=%u "
    "part=%d finite=%u finite_stage=%u origin=%u resolved=%u origin_tuple=%u/%u/%u/%u descriptor=",where,line,v->requested_bank,v->requested_program,bank,program,size,
    model&&model->work?(unsigned)model->work->room:0,
    actor&&size>=0x300?h(actor+0x2fe):0,actor&&size>=0x568?w(actor+0x564):0,
    actor&&size>=0x642?h(actor+0x640):0,actor&&size>0x1650?actor[0x1650]:0,
    actor&&size>=0x16c8?w(actor+0x16c4):0,actor&&size>=0x2f8?w(actor+0x2f4):0,
    actor&&size>=0x16d4?w(actor+0x16d0):0,actor&&size>=0x16d8?w(actor+0x16d4):0,
    v->combat_profile,v->r100_direct5_origin,v->pitch_setup,v->selected_pitch,v->age,v->ee_age,v->info.pending,
    v->part_index,(unsigned)v->registered_finite_voice,(unsigned)v->qa_finite_stage,
    (unsigned)v->qa_origin_present,(unsigned)v->qa_origin_resolved,(unsigned)v->qa_origin_bank,
    (unsigned)v->qa_origin_program,(unsigned)v->qa_origin_flags,(unsigned)v->qa_origin_variations);
 for(unsigned i=0;i<12;++i)fprintf(stderr,"%s%08X",i?",":"",w(p+i*4));
 fprintf(stderr," sample=%08X,%08X,%08X,%08X\n",found?w(sample.data):0,
    found?w(sample.data+4):0,found?w(sample.data+8):0,found?w(sample.data+12):0);
}
#define PCM_UNSUPPORTED() (qa_pcm_prepare(s,candidate,bank,program,p,"FAIL",__LINE__),unsupported(s,0x35fc))
#else
#define PCM_UNSUPPORTED() unsupported(s,0x35fc)
#endif
/* R204 has no external AFD section. Identify its internal bank from the
 * registered sections and the key sound's sample, before checking each
 * requested program descriptor. */
static int r204_internal_bank(const gh_audio_registry *registry)
{
 gh_sound_span programs,sys,samples,afd;
 return !gh_audio_bank_views(registry,2,&programs,&sys,&samples,&afd)&&
    programs.size==5184&&sys.size==256&&samples.size==137488&&!afd.size&&
    w(programs.data)==101&&w(programs.data+4)==32&&
    w(sys.data+32)==0x11330&&w(sys.data+36)==16000&&
    w(sys.data+40)==0x5fc080ffu&&!w(sys.data+44);
}

/* Original287FFC and288064 use R500's internal bank. The timer
 * and own C1 authenticate birth only. Once queued, the same registered
 * model/resource and exact SES survive later timer reload and Move. */
static int r500_drinking_resource(const gh_actor_model *model,const gh_object_view *captured)
{
 if(!gh_enemy_entry_model_is_registered_heavy(model)||
    !gh_enemy2a2_is_r500_entry(&model->enemy_entry->request,model->work->room))return 0;
 const gh_object_view *r=&model->enemy_entry->resource;gh_bundle_entry md;
 return r->kind==0x2a2&&r->source.owner&&r->file_extent_known&&r->file_extent<=r->size&&
   (!captured||(r->bytes==captured->bytes&&r->file_extent==captured->file_extent&&
     same_finite_source(&r->source,&captured->source)))&&
   !gh_game_objects_validate_source(r->source.owner,&r->source,r->bytes,r->file_extent)&&
   !gh_enemy_bundle_find(r->bytes,r->file_extent,"MD",0,&md)&&
   md.bytes==model->script.bytes&&md.size==model->script.size;
}
static int r500_drinking_birth(const gh_actor_model *m,int32_t part,int16_t program,
 const gh_motion_sound_request *q)
{
 if(part!=-1||!q||!r500_drinking_resource(m,NULL)||q->model!=m||
    q->actor!=&m->enemy_entry->object.view||q->other_actor||q->part||q->bank!=2||q->program!=program||
    q->argument7||q->argument8||q->sequence_owner||q->sequence_record_index||q->sequence_surface||
    w(q->sequence_record)||w(q->sequence_record+4)||w(q->sequence_record+8))return 0;
 const uint8_t *p=m->root.bytes;const gh_object_view *r=&m->enemy_entry->resource;
 const gh_actor_motion *motion=m->motion_owner;const uint32_t state=w(p+0x2f4);
 if((state!=0x202u&&((state&0xffffu)!=0x800u||p[0x2f6]>3||p[0x2f7]))||
    (program!=0x60&&program!=0x51)||r->file_extent<0x178||
    !motion||!motion->bound||motion->b.model!=m||motion->b.resource!=r->bytes||
    motion->b.resource_bytes!=r->file_extent||motion->b.work!=m->work||
    !motion->original_call.complete||!motion->original_call.release_previous||
    motion->original_call.start_frame_bits||motion->original_call.blend_frames!=3||motion->flags||
    !((motion->motion.offset==w(r->bytes+0x168)&&motion->sequence_offset==w(r->bytes+0x16c))||
      (motion->motion.offset==w(r->bytes+0x170)&&motion->sequence_offset==w(r->bytes+0x174))))return 0;
 float timer;memcpy(&timer,p+(program==0x60?0x600:0x604),4);
 return isfinite(timer)&&timer<=0&&(w(p+0x15b0)&0x10000u)&&w(p+0x54c)==0x40400000u;
}
static int r500_drinking_bank(const gh_audio_registry *registry)
{
 gh_sound_span programs,sys,samples,afd;
 return !gh_audio_bank_views(registry,2,&programs,&sys,&samples,&afd)&&
   programs.size==5120&&sys.size==256&&samples.size==82816&&!afd.size&&
   w(programs.data)==99&&w(programs.data+4)==32&&
   w(sys.data+64)==0&&w(sys.data+68)==11000&&w(sys.data+72)==0x5fc080ffu&&!w(sys.data+76)&&
   w(sys.data+80)==0x2880&&w(sys.data+96)==0x5410;
}
static int r500_drinking_profile(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 if(!v->registered_r500_drinking||!v->source_owner||!v->direct_request||bank!=2||
    v->requested_bank!=2||v->part_index!=-1||(!v->model?!v->r500_drinking_detached:!r500_drinking_resource(v->model,&v->r500_drinking_resource)))return 0;
 const int cry=v->requested_program==0x60&&program>=0x60&&program<=0x62;
 const int secondary=v->requested_program==0x51&&(program==0x51||program==0x52);
 if(!cry&&!secondary)return 0;
 const unsigned i=cry?(unsigned)program-0x60u:(unsigned)program-0x51u;
 if(w(p)!=((uint32_t)(uint16_t)program<<16|2u)||w(p+4)!=(cry?0x041e0004u:0x01170002u)+i||
    w(p+8)!=(cry?0x250u:0x246u)||w(p+12)!=0x00200000u||
    w(p+16)!=(cry?(i<2?0x007d007du:0x00730073u):0x003c003cu)||
    w(p+20)!=0x005a0040u||w(p+24)!=(cry?0u:0x0080ff00u)||
    w(p+28)!=0x00030000u||w(p+32)!=(cry?(i?4u:0x204u):(i?0x80004u:0x80104u))||
    w(p+36)!=(cry?0x400u:0x300u)||w(p+40)!=0xffffu||w(p+44))return 0;
 static const uint32_t offsets[]={0,0x2880,0x5410,0x6f10,0x9d30};
 return !sample||(w(sample)==offsets[cry?i:3+i]&&w(sample+4)==(cry?11000u:16000u)&&
   w(sample+8)==0x5fc080ffu&&!w(sample+12));
}

static int r204_3bb_voice_live(const struct voice *v)
{
 if(!v->registered_r204_fire||!v->model||!v->source_owner||v->part_index!=-1)return 0;
 const gh_om_factory *factory=NULL;const gh_om_object *object=gh_om3bb_registered_owner(v->model,&factory);
 const gh_object_view *r=&v->r204_fire_resource;
 return object&&factory==v->object_factory&&object->handle==v->object_handle&&
   object->resource.bytes==r->bytes&&object->resource.file_extent==r->file_extent&&
   object->resource.source.owner==r->source.owner&&object->resource.source.owner_identity==r->source.owner_identity&&
   object->resource.source.generation==r->source.generation&&
   !gh_game_objects_validate_source(object->resource_manager,&r->source,r->bytes,r->file_extent);
}

static int r204_3bb_voice_profile(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 if(bank!=2||v->requested_bank!=2||v->requested_program!=program||
    (program!=0x15&&program!=0x16)||!r204_3bb_voice_live(v))return 0;
 const int fire=program==0x15;
 return w(p)==((uint32_t)program<<16|2u)&&w(p+4)==(fire?0x02170003u:0x02170004u)&&
   w(p+8)==(fire?0x264u:0x269u)&&w(p+12)==0x00200000u&&
   w(p+16)==(fire?0x005f0069u:0x00780078u)&&w(p+20)==0x005a0040u&&
   w(p+24)==(fire?0x00c8ff80u:0x0000ff00u)&&!w(p+28)&&w(p+32)==(fire?4u:0x00030004u)&&
   w(p+36)==0x300u&&w(p+40)==0xffffu&&!w(p+44)&&
   (!sample||(w(sample)==(fire?0u:0x3bd0u)&&w(sample+4)==(fire?18000u:16000u)&&
      w(sample+8)==0x5fc080ffu&&w(sample+12)==(unsigned)fire));
}

static int r407_scroll_live(const struct voice*v){
 if(v->registered_r407_scroll!=1||!v->scroll_meshes||v->scroll_meshes->scp.bytes!=v->scroll_scp)return 0;
 const gh_scene_mesh_object*o=NULL;gh_title_player_view root;
 return !gh_scene_meshes_registered_root(v->scroll_meshes,v->scroll_handle,&o,&root)&&root.bytes==v->scroll_root&&o->descriptor.script.bytes==v->scroll_script;
}
static int r407_shutter_profile(const struct voice*v,int16_t bank,int16_t program,const uint8_t*p,const uint8_t*sample){
 if(!v->registered_r407_scroll||!v->source_owner||bank!=2||program!=0xba||v->requested_bank!=2||v->requested_program!=0xba||v->part_index!=-1)return 0;
 if(v->registered_r407_scroll==1&&!r407_scroll_live(v))return 0;
 return w(p)==0x00ba0002u&&w(p+4)==0x01300000u&&w(p+8)==0x264u&&w(p+12)==0x00220000u&&w(p+16)==0x007f007fu&&w(p+20)==0x005a0040u&&!w(p+24)&&!w(p+28)&&w(p+32)==0x00030004u&&!w(p+36)&&!w(p+40)&&!w(p+44)&&
  (!sample||(w(sample)==0x2b80u&&w(sample+4)==16000u&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
}

/* R404's real31F uses direct2CBA48 at194994.
 * Authenticate the issued request once; queued voices retain the registered
 * resource and exact SES/sample across later machine states. */
/* Original17F7CC/17F934 queue bank2:6B on the registered OL29 root.
 * Admit birth from the exact pending request; keep its captured resource
 * across subsequent Sub Move and the764 completion pulse. */
static int ol29_voice_live(const struct voice*v)
{
 if(!v->registered_ol29||!v->direct_request||!v->source_owner||v->part_index!=-1||!v->model)return 0;
 const gh_om_factory*f=NULL;const gh_om_object*o=gh_ol29_registered_owner(v->model,&f);const gh_object_view*r=&v->ol29_resource;
 return o&&f==v->object_factory&&o->handle==v->object_handle&&o->resource.bytes==r->bytes&&
  o->resource.file_extent==r->file_extent&&same_finite_source(&o->resource.source,&r->source)&&
  !gh_game_objects_validate_source(o->resource_manager,&r->source,r->bytes,r->file_extent);
}
static int ol29_voice_profile(const struct voice*v,int16_t bank,int16_t program,const uint8_t*p,const uint8_t*sample)
{
 return bank==2&&program==0x6b&&v->requested_bank==2&&v->requested_program==0x6b&&ol29_voice_live(v)&&
  w(p)==0x006b0002u&&w(p+4)==0x02170005u&&w(p+8)==0x54u&&w(p+12)==0x00210000u&&
  w(p+16)==0x006e006eu&&w(p+20)==0x005a0040u&&w(p+24)==0x0080ff80u&&w(p+28)==0x00ff0000u&&
  w(p+32)==0x00030005u&&w(p+36)==0x300u&&w(p+40)==0xffffu&&!w(p+44)&&
  (!sample||(w(sample)==0x14450u&&w(sample+4)==16000u&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
}

static int r404_press_voice_live(const struct voice *v)
{
 if(!v->registered_r404_press||!v->direct_request||!v->source_owner||v->part_index!=1||!v->model)return 0;
 const gh_om_factory *factory=NULL;const gh_om_object *o=gh_om31f_registered_owner(v->model,&factory);
 const gh_object_view *r=&v->r404_press_resource;
 return o&&factory==v->object_factory&&o->handle==v->object_handle&&o->resource.bytes==r->bytes&&
   o->resource.file_extent==r->file_extent&&same_finite_source(&o->resource.source,&r->source)&&
   !gh_game_objects_validate_source(o->resource_manager,&r->source,r->bytes,r->file_extent);
}
static int r404_press_bank(const gh_audio_registry *registry)
{
 gh_sound_span programs,sys,samples,afd;
 return !gh_audio_bank_views(registry,2,&programs,&sys,&samples,&afd)&&programs.size==9344&&sys.size==256&&
   samples.size==113152&&afd.size==176&&w(programs.data)==188&&w(programs.data+4)==32&&
   w(sys.data+80)==0x11b70&&w(sys.data+84)==16000&&w(sys.data+88)==0x5fc080ffu&&w(sys.data+92)==1;
}
static int r404_press_voice_profile(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 if(bank!=2||v->requested_bank!=2||program!=v->requested_program||program<0xb5||program>0xb7||!r404_press_voice_live(v))return 0;
 if(program!=0xb5){const int impact=program==0xb6;
  return w(p)==((uint32_t)(uint16_t)program<<16|2u)&&w(p+4)==(impact?0x04140006u:0x04140007u)&&
   w(p+8)==0x26eu&&w(p+12)==0x00200000u&&w(p+16)==(impact?0x007f007fu:0x006e006eu)&&
   w(p+20)==0x005a0040u&&w(p+24)==0x0100ff00u&&w(p+28)==0x00010000u&&w(p+32)==0x00030004u&&
   w(p+36)==0x301u&&w(p+40)==0xffffu&&!w(p+44)&&
   (!sample||(w(sample)==(impact?0xccf0u:0x12d90u)&&w(sample+4)==16000&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
 }
 return w(p)==0x00b50002u&&w(p+4)==0x04140005u&&w(p+8)==0x27cu&&w(p+12)==0x00200000u&&
   w(p+16)==0x005a005au&&w(p+20)==0x005a0040u&&!w(p+24)&&w(p+28)==0x00040000u&&
   w(p+32)==0x00030004u&&w(p+36)==0x302u&&w(p+40)==0xffffu&&!w(p+44)&&
   (!sample||(w(sample)==0x11b70u&&w(sample+4)==16000&&w(sample+8)==0x5fc080ffu&&w(sample+12)==1));
}

/* R206's four rock cues are internal PCM inside a SES that ALSO has
 * AFD432 for other modes. Do not confuse this with R204's missingAFD. */
static int r206_rock_bank(const gh_audio_registry*registry)
{
 gh_sound_span pr,sys,samples,afd;const char*path=NULL;
 return !gh_audio_bank_views(registry,2,&pr,&sys,&samples,&afd)&&pr.size==9344&&sys.size==256&&
  samples.size==142944&&afd.size==432&&w(pr.data)==187&&w(pr.data+4)==32&&
  !gh_audio_external_path(registry,2,&path)&&!strcmp(path,"se/r206.afs")&&
  w(sys.data)==0x17340&&w(sys.data+4)==16000&&w(sys.data+8)==0x5fc080ff&&!w(sys.data+12);
}
static int r206_rock_live(const struct voice*v)
{
 if(v->registered_r206_rock==2)return !v->source_owner&&!v->model; /* Originalcentered origin survives issuerretirement. */
 if(v->registered_r206_rock!=1||!v->source_owner||v->part_index!=-1||!v->model)return 0;
 const gh_om_factory*f=NULL;const gh_om_object*o=gh_om35ef_registered_owner(v->model,&f);const gh_object_view*r=&v->r206_rock_resource;
 return o&&o->source.type==0x35e&&v->model->work->room==0x206&&f==v->object_factory&&o->handle==v->object_handle&&
  o->resource.bytes==r->bytes&&o->resource.file_extent==r->file_extent&&same_finite_source(&o->resource.source,&r->source)&&
  !gh_game_objects_validate_source(o->resource_manager,&r->source,r->bytes,r->file_extent);
}
static int r206_rock_profile(const struct voice*v,int16_t bank,int16_t program,const uint8_t*p,const uint8_t*sample)
{
 if(bank!=2||v->requested_bank!=2||program!=v->requested_program||!r206_rock_live(v))return 0;
 unsigned slot,group,priority,gain,rate,offset;
 switch(program){
 case 0x2d:if(v->registered_r206_rock!=1)return 0;slot=7;group=0x02230007;priority=0x54;gain=60;offset=0x13080;rate=16000;break;
 case 0x30:if(v->registered_r206_rock!=1)return 0;slot=8;group=0x02260008;priority=0x5a;gain=127;offset=0x157a0;rate=16000;break;
 case 0x91:if(v->registered_r206_rock!=2)return 0;slot=11;group=0x0218000b;priority=0x254;gain=110;offset=0xd990;rate=16000;break;
 case 0x92:if(v->registered_r206_rock!=2)return 0;slot=12;group=0x021a000c;priority=0x254;gain=127;offset=0xfc00;rate=18000;break;
 default:return 0;
 }
 return w(p)==((uint32_t)(uint16_t)program<<16|2u)&&h(p+4)==slot&&w(p+4)==group&&w(p+8)==priority&&
  w(p+12)==0x00200000&&w(p+16)==gain*0x10001u&&w(p+20)==0x005a0040&&
  w(p+24)==(v->registered_r206_rock==1?0x0080ff80u:0x0080ff00u)&&!w(p+28)&&
  w(p+32)==0x00030004&&w(p+36)==0x300&&w(p+40)==0xffff&&!w(p+44)&&
  (!sample||(w(sample)==offset&&w(sample+4)==rate&&w(sample+8)==0x5fc080ff&&!w(sample+12)));
}

/* R806_SE is internal SES bank2: no AFD and no external AFS path.
 * Authenticate the registered sections and sample2 before accepting 109. */
static int r806_internal_bank(const gh_audio_registry*r)
{
 gh_sound_span programs,sys,samples,afd;
 return !gh_audio_bank_views(r,2,&programs,&sys,&samples,&afd)&&
  programs.size==13824&&sys.size==256&&samples.size==67248&&!afd.size&&
  w(programs.data)==281&&w(programs.data+4)==32&&
  !w(sys.data+32)&&w(sys.data+36)==16000&&w(sys.data+40)==0x5fc080ffu&&w(sys.data+44)==1&&
  w(sys.data+48)==15744&&w(sys.data+52)==22050&&w(sys.data+56)==0x5fc080ffu&&!w(sys.data+60);
}
static int r806_origin_loop(const gh_audio_registry*r,int bank,int program,const uint8_t*p)
{
 return bank==2&&program==0x109&&r806_internal_bank(r)&&
  w(p)==0x01090002u&&w(p+4)==0x04100002u&&w(p+8)==0x7eu&&w(p+12)==0x200000u&&
  w(p+16)==0x320032u&&w(p+20)==0x5a0040u&&!w(p+24)&&!w(p+28)&&
  w(p+32)==5&&w(p+36)==0x300&&w(p+40)==0xffff&&!w(p+44);
}
static int em56_phase8d_core3f(const struct voice*v,int16_t bank,int16_t program,const uint8_t*p,const uint8_t*sample)
{
 const gh_actor_model*m=v->model;const gh_actor_motion*c=m?m->motion_owner:NULL;
 return v->source_owner&&!v->direct_request&&v->part_index==-1&&!bank&&program==0x3f&&
  !v->requested_bank&&v->requested_program==0x3f&&c&&gh_actor_motion_bound_r806_phase8d(c)&&
  v->request_key==&c->pending_sound&&
  !memcmp(c->pending_sound.sequence_record,(const uint8_t[]){12,0,0x3f,0,0,0,0,0,0,0,0,0},12)&&
  w(p)==0x3f0000u&&w(p+4)==0x0114002bu&&w(p+8)==0x25au&&w(p+12)==0x230000u&&
  w(p+16)==0x640064u&&w(p+20)==0x5a0040u&&!w(p+24)&&w(p+28)==0xff0000u&&
  w(p+32)==4&&!w(p+36)&&w(p+40)==0xffffu&&!w(p+44)&&
  w(sample)==0x1aab0u&&w(sample+4)==22050&&w(sample+8)==0x5fc080ffu&&!w(sample+12);
}
static gh_voice_status prepare_pcm_with_pitch(gh_se_voice_engine*s,int16_t bank,int16_t program,const uint8_t*p,struct voice*candidate,uint16_t selected_pitch){
#ifdef GH_NATIVE_STARTUP_QA
 if(candidate->r100_direct5_origin||r100_stamp10_direct5_actor(candidate))
  qa_pcm_prepare(s,candidate,bank,program,p,"BEGIN",__LINE__);
#endif
 gh_audio_pcm_release(&candidate->pcm);
 unsigned slot=h(p+4),rate,level;gh_sound_span descriptor,tail;gh_voice_status result;
 slot=h(p+4);if(gh_audio_sample_at(s->registry,bank,slot,&descriptor,&tail)!=GH_AUDIO_OK)return PCM_UNSUPPORTED();
 if(descriptor.size!=16)return PCM_UNSUPPORTED();
 uint16_t adsr1=(uint16_t)h(descriptor.data+8),adsr2=(uint16_t)h(descriptor.data+10);
 const int finite_sequence=registered_finite_voice_profile(s,candidate,descriptor.data);
 if(candidate->registered_finite_voice&&!finite_sequence)return PCM_UNSUPPORTED();
 int square_voice=candidate->source_owner&&bank==3&&program>=1&&program<=3&&adsr2==0x5fcb;
 const gh_actor_model *heat_model=candidate->model;
 const uint8_t *heat_player=heat_model&&heat_model->root.size>0x1684?heat_model->root.bytes:NULL;
 const int heat_activation=heat_player&&heat_model->work&&
    gh_player_heat_room(heat_model->work->room)&&
    (h(heat_player+0x2f4)==0x0800||h(heat_player+0x2f4)==0x0900)&&heat_player[0x2f6]==1&&!heat_player[0x2f7]&&heat_player[0x1684]==1;
 const int boss_throw=candidate->model&&candidate->model->work&&
    candidate->model->work->room==0x103&&candidate->model->root.bytes&&candidate->model->root.size>=0x300&&
    h(candidate->model->root.bytes+0x2f4)==0x0f01&&candidate->model->root.bytes[0x2f6]==1&&
    candidate->part_index==-1;
 const int boss_deflect_reaction=candidate->part_index==-1&&player_fall_voice_model(candidate)&&
    candidate->model->work&&(candidate->model->work->room==0x103||candidate->sequence_player_deflect)&&
    h(candidate->model->root.bytes+0x2f4)==0x0201&&candidate->model->root.bytes[0x2f6]==1&&
    !candidate->model->root.bytes[0x2f7];
 const int devil_hold_voice=devil_held_player_voice(candidate)&&
    !candidate->requested_bank&&candidate->requested_program==0xd1&&bank==3&&program==9;
 if(devil_hold_voice&&(w(p)!=0x00090003u||w(p+4)!=0x000f0009u||
    w(p+8)!=0x55u||w(p+12)!=0x00210000u))return PCM_UNSUPPORTED();
 const int r804_hold17_language=candidate->r804_player17_entry&&candidate->requested_program==0xd1&&
    r804_player17_sound_live(candidate,candidate->finite_resource,candidate->finite_resource_bytes);
 const int r700_em0f1a_language =
     candidate->em0f_player0c_entry && candidate->requested_program == 0xd1 &&
     gh_r700_em0f64_lender(candidate->em0f_player0c_entry, candidate->model->work) &&
     em0f_player0c_sound_live(candidate, candidate->finite_resource, candidate->finite_resource_bytes);
 const int hurt_program_nine = program == 9 && (boss_throw || boss_deflect_reaction || devil_hold_voice ||
                                                r804_hold17_language || r700_em0f1a_language);
 const int r301_cannon_pcm=r301_player_cannon_pcm(candidate,bank,program,p,descriptor.data);
 if(candidate->registered_r301_player_cannon&&!r301_cannon_pcm)return PCM_UNSUPPORTED();
 const int hurt_program_six=program==6&&candidate->part_index==-1&&candidate->model&&
    candidate->model->root.bytes&&candidate->model->root.size>=0x300&&
    (r301_player_cannon_voice_live(candidate)||heat_activation||boss_throw||h(candidate->model->root.bytes+0x2f4)==0x0b01||
     (h(candidate->model->root.bytes+0x2f4)==0x0001&&!candidate->model->root.bytes[0x2f6]))&&
    w(descriptor.data+8)==0x5fcb80ffu&&
    !w(descriptor.data+12);
 int hurt_voice=adsr2==0x5fcb&&candidate->source_owner&&bank==3&&(hurt_program_six||program==7||program==8||hurt_program_nine)&&
    candidate->requested_bank==0&&candidate->requested_program==program+200&&
    candidate->model&&candidate->model->root.size>=0x300&&
    candidate->model->root.original_vtable214==0x41d220&&
    h(candidate->model->root.bytes+0x2fe)==0x100&&h(p+4)==(unsigned)program&&
    w(p+6)==0x0055000f&&h(p+0xe)==0x21&&w(p+0x10)==0x007f007f&&
    w(p+0x14)==0x005a0040&&!w(p+0x18)&&w(p+0x1c)==0x00ff0000&&
    w(p+0x20)==5&&!w(p+0x24)&&
    w(descriptor.data)==(hurt_program_six?52464u:hurt_program_nine?0xeaf0u:program==7?54128u:57568u)&&w(descriptor.data+4)==11025;
 /* PL00 C8/CC and the borrowed EM02 escape use the same sample as Heat. */
 const int radial_voice=r103_radial_source(candidate);
 const int escape_voice=adsr2==0x5fcb&&candidate->source_owner&&bank==3&&!program&&
    !candidate->requested_bank&&candidate->requested_program==0xc8&&candidate->part_index==-1&&
    candidate->model&&candidate->model->work&&
    candidate->model->root.size>=0x300&&candidate->model->root.original_vtable214==0x41d220&&
    h(candidate->model->root.bytes+0x2fe)==0x100&&
    (radial_voice||heat_activation||candidate->borrowed_escape_voice||((candidate->model->work->room>=0x100&&candidate->model->work->room<=0x103)&&
      h(candidate->model->root.bytes+0x2f4)==0x3900))&&
    w(p+4)==0x000f0000u&&w(p+8)==0x50u&&w(p+12)==0x00210000u&&
    w(p+16)==0x007f007fu&&w(p+20)==0x005a0040u&&!w(p+24)&&
    w(p+28)==0x00ff0000u&&w(p+32)==5&&!w(p+36)&&w(p+40)==0xffffu&&!w(p+44)&&
    w(descriptor.data)==18992u&&w(descriptor.data+4)==11025u;
 /* 122D18 and 122E90 share the attached CORE D6 to original PL00 row14. */
 const int player_death=adsr2==0x5fcb&&candidate->source_owner&&bank==3&&program==14&&
    candidate->requested_bank==0&&candidate->requested_program==0xd6&&candidate->part_index==-1&&
    candidate->model&&candidate->model->work&&
    candidate->model->root.bytes&&candidate->model->root.size>=0x54c&&
    candidate->model->root.original_vtable214==0x41d220&&
    h(candidate->model->root.bytes+0x2fe)==0x100&&
    (long_grab_death_source_live(candidate)||((h(candidate->model->root.bytes+0x2f4)==0x0102||
     h(candidate->model->root.bytes+0x2f4)==0x0002||
     devil_held_player_voice(candidate)||
     /* 120D04 issues the same lethal call just after the 23A300 loan. */
     (w(candidate->model->root.bytes+0x2f4)==0x1b01&&
      gh_actor_motion_bound_r203_hold(candidate->model->motion_owner))||
     /* Original11C348/A01 and11BAF8/0801 phase3 request the same global
      * D6 descriptor after lethal damage; neither call tests the room. */
     (candidate->model->root.size>=0x1660&&
      w(candidate->model->root.bytes+0x214)==0x41d220&&
      (w(candidate->model->root.bytes+0x2f4)==0x00010a01u||
       w(candidate->model->root.bytes+0x2f4)==0x00030801u))||
     r103_boss_throw_player_voice_model(candidate)||r103_hold_death_player_voice(candidate)||
     /* 11BF20 calls CORE D6 while the lethal R104 hold still owns PL00. */
     ((candidate->model->work->room==0x104||gh_actor_motion_bound_r202_pair(candidate->model->motion_owner))&&
      h(candidate->model->root.bytes+0x2f4)==0x0901&&
      candidate->model->root.bytes[0x2f6]==3&&!candidate->model->root.bytes[0x2f7])||
     (candidate->model->work->room==0x100&&h(candidate->model->root.bytes+0x2f4)==0x0b01&&
      candidate->model->root.bytes[0x2f6]==5))&&
    !h(candidate->model->root.bytes+0x54a)))&&
    w(p+4)==0x000f000d&&w(p+8)==0x55&&w(p+0xc)==0x00210000&&
    w(p+0x10)==0x00780078&&w(p+0x14)==0x005a0040&&!w(p+0x18)&&
    w(p+0x1c)==0x00ff0000&&w(p+0x20)==5&&!w(p+0x24)&&
    w(p+0x28)==0xffff&&!w(p+0x2c)&&
    w(descriptor.data)==36224&&w(descriptor.data+4)==11025;
 const uint8_t *player=candidate->model&&candidate->model->root.size>=0x5ec?
    candidate->model->root.bytes:NULL;
 const uint32_t skill=player?w(player+0x5e8):UINT32_MAX;
 /* PL00 230 requests CORE E6. The alternate taunt 8A0 requests DA,
  * which resolves to PL00 12 with sample 11 at offset zero. */
 static const uint32_t taunt_sample_offsets[]={0x14f40u,0x16ef0u,0x1390u};
 const int taunt_da=candidate->requested_program==0xda&&program==0x12;
 const int taunt_e6=candidate->requested_program==0xe6&&program>=0x1e&&program<=0x20;
 const int taunt_voice=adsr2==0x5fcb&&bank==3&&(taunt_da||taunt_e6)&&
    candidate->source_owner&&candidate->requested_bank==0&&candidate->part_index==-1&&
    player&&candidate->model->work&&(candidate->model->work->room==0x103||candidate->model->work->room==0x104)&&
    candidate->model->root.original_vtable214==0x41d220&&h(player+0x2fe)==0x100&&
    w(player+0x2f4)==0x00010a00u&&w(p)==(((uint32_t)program<<16)|3u)&&
    w(p+4)==(taunt_da?0x000f0011u:0x000f001au+(uint32_t)(program-0x1e))&&
    w(p+8)==(taunt_da?0x55u:0x50u)&&w(p+12)==0x00210000u&&
    w(p+16)==(taunt_da||program==0x20?0x007f007fu:0x00780078u)&&w(p+20)==0x005a0040u&&!w(p+24)&&
    w(p+28)==0x00ff0000u&&w(p+32)==(program==0x1e?0x205u:5u)&&!w(p+36)&&
    w(p+40)==0xffffu&&!w(p+44)&&w(descriptor.data)==(taunt_da?0u:taunt_sample_offsets[program-0x1e])&&
    w(descriptor.data+4)==11025;
 /* The original Square combo and R104 grab escape share PL00 row 4. */
 const int player_cc=adsr2==0x5fcb&&candidate->source_owner&&bank==3&&program==4&&
    candidate->requested_bank==0&&candidate->requested_program==0xcc&&candidate->part_index==-1&&
    ((candidate->sequence_player_cc&&w(p)==0x00040003u)||
    (candidate->model&&candidate->model->work&&candidate->model->root.bytes&&
    candidate->model->root.size>=0x5ec&&candidate->model->root.original_vtable214==0x41d220&&
    h(candidate->model->root.bytes+0x2fe)==0x100&&h(candidate->model->root.bytes+0x2f4)==0x0b00&&
     ((candidate->model->work->room==0x100&&(skill==29||((skill==0||skill==4||skill==10)&&h(player+0x2f6)==1)))||
     (candidate->model->work->room==0x101&&skill==0&&h(player+0x2f6)==1)||
     (candidate->model->work->room==0x102&&(skill==0||skill==4||skill==10||skill==13)&&
      h(candidate->model->root.bytes+0x2f6)==1)||
     (candidate->model->work->room==0x103&&(skill==0||skill==29))||
     (candidate->model->work->room==0x104&&skill==29&&h(player+0x2f6)==1)))||
    (player&&candidate->model->work&&
     (r100_player_roulette_source(candidate,0x2b00)||candidate->model->work->room==0x103||candidate->model->work->room==0x104||
      candidate->model->work->room==0x200)&&
     candidate->model->root.original_vtable214==0x41d220&&h(player+0x2fe)==0x100&&
     h(player+0x2f4)==0x2b00&&player[0x2f6]==1&&!player[0x2f7])||
    (player&&candidate->model->work&&w(player+0x2f4)==0x00050901u&&
     (candidate->model->work->room==0x104||gh_actor_motion_bound_r202_pair(candidate->model->motion_owner))&&
     candidate->model->root.original_vtable214==0x41d220&&h(player+0x2fe)==0x100)||
    (candidate->model&&candidate->model->work&&candidate->model->work->room==0x101&&
    candidate->model->root.bytes&&candidate->model->root.size>=0x300&&
    candidate->model->root.original_vtable214==0x41d220&&
    h(candidate->model->root.bytes+0x2fe)==0x100&&h(candidate->model->root.bytes+0x2f4)==0x1600))&&
    w(p+4)==0x000f0004&&w(p+8)==0x50&&w(p+12)==0x00210000&&
    w(p+16)==0x007f007f&&w(p+20)==0x005a0040&&w(p+24)==0xff80ff80u&&
    w(p+28)==0x00ff0000&&w(p+32)==5&&!w(p+36)&&w(p+40)==0xffff&&!w(p+44)&&
    w(descriptor.data)==0x2440&&w(descriptor.data+4)==11025;
 /* Logical CORE CD maps to the original PL00 voice bank row 5. */
 int player_cd=adsr2==0x5fcb&&candidate->source_owner&&bank==3&&program==5&&
    candidate->requested_bank==0&&candidate->requested_program==0xcd&&
    candidate->part_index==-1&&candidate->model&&candidate->model->root.size>=0x300&&
    candidate->model->root.original_vtable214==0x41d220&&
    h(candidate->model->root.bytes+0x2fe)==0x100&&
    w(p+4)==0x000f0005&&w(p+8)==0x50&&w(p+12)==0x00210000&&
    w(p+16)==0x007f007f&&w(p+20)==0x005a0040&&w(p+24)==0xff00ff00u&&
    w(p+28)==0x00ff0000&&w(p+32)==5&&!w(p+36)&&w(p+40)==0xffff&&!w(p+44)&&
    w(descriptor.data)==0x3540&&w(descriptor.data+4)==11025;
 /* Skill29 SEQ9AD20 logical CORE F3 maps to PL00 row43. */
 /* Skill 52 SEQ140920 requests CORE E2, which maps to PL00 row 26. */
 const int em56_release_voice=em56_player_release_pcm(candidate,bank,program,p,descriptor.data);
 const int back_circle_voice=adsr2==0x5fcb&&candidate->source_owner&&bank==3&&program==26&&
    candidate->requested_bank==0&&candidate->requested_program==0xe2&&candidate->part_index==-1&&
    candidate->model&&candidate->model->work&&player&&
    (candidate->model->work->room==0x103||candidate->model->work->room==0x104)&&
    h(player+0x2f4)==0x0b00&&skill==52&&
    candidate->model->root.original_vtable214==0x41d220&&h(player+0x2fe)==0x100&&
    w(p+4)==0x000f0017&&w(p+8)==0x50&&w(p+12)==0x00210000&&
    w(p+16)==0x007f007f&&w(p+20)==0x005a0040&&!w(p+24)&&
    w(p+28)==0x00ff0000&&w(p+32)==5&&!w(p+36)&&w(p+40)==0xffff&&!w(p+44)&&
    w(descriptor.data)==0x12c80&&w(descriptor.data+4)==11025;
 const int triangle_voice=adsr2==0x5fcb&&candidate->source_owner&&bank==3&&program==43&&
    candidate->requested_bank==0&&candidate->requested_program==243&&candidate->part_index==-1&&
    candidate->model&&candidate->model->root.size>=0x300&&
    candidate->model->root.original_vtable214==0x41d220&&
    h(candidate->model->root.bytes+0x2fe)==0x100&&
    w(p+4)==0x020b0021&&w(p+8)==0x64&&w(p+12)==0x00210000&&
    w(p+16)==0x00550055&&w(p+20)==0x005a0040&&w(p+24)==0x00800080&&
    w(p+28)==0x00ff0000&&w(p+32)==5&&!w(p+36)&&w(p+40)==0xffff&&!w(p+44)&&
    w(descriptor.data)==0x23fa0&&w(descriptor.data+4)==16000;
 const gh_actor_model *pickup_model=candidate->model;
 /* 1C0F18 sends the same CORE DF -> PL00 cue for an OMD1 half heal
  * as for a boost. The original bank, player, SES row and sample are
  * independent of the room where the item dropped. */
 const int16_t pickup_room=pickup_model&&pickup_model->work?pickup_model->work->room:-1;
 const int boost_or_heal_cue=program==0x17&&candidate->requested_program==0xdf&&player&&
    (candidate->roulette_item_handle||(gh_om_runtime_pickup_supported(pickup_room,0x3df)&&
      pickup_model->root.size>=0x600&&w(player+0x5fc)==600)||pickup_room==0x101||pickup_room==0x103||
      collecting_half_heal(pickup_model));
 /* Original1C1370 also requests the same global CORE DE ->PL00 row16.
  * Its complete player/descriptor/sample certificate below is room independent. */
 const int large_currency_cue=program==0x16&&candidate->requested_program==0xde;
 /* 1C0678 uses CORE D3 for registered OMC1 healing and key cards.
  * The PL00 bank, SES row and sample below belong to the player. */
 const int pickup_d3_cue=program==11&&candidate->requested_program==0xd3&&
    pickup_model&&pickup_model->work;
 /* The D6 payout uses the player's CORE D4 -> PL00 slot 12 even
  * during a damage animation. Authenticate its SES and sample below. */
 const int currency_cue=program==12&&candidate->requested_program==0xd4&&
    pickup_model&&pickup_model->work;
 /* 1C0678 requests OMD0/OMC8 via the global CORE -> PL00 map.
  * Room and attack state may change before PCM preparation. Authenticate
  * the selected SES row and the exact sample below, including DC's alias. */
 const int full_heal_cue=program==20&&candidate->requested_program==0xdc&&pickup_model&&pickup_model->work;
 const int partial_heal_cue=program==10&&candidate->requested_program==0xd2&&pickup_model&&pickup_model->work;
 const int pickup_voice=adsr2==0x5fcb&&candidate->source_owner&&bank==3&&
    (boost_or_heal_cue||large_currency_cue||currency_cue||full_heal_cue||partial_heal_cue||pickup_d3_cue)&&candidate->requested_bank==0&&candidate->part_index==-1&&
    pickup_model&&pickup_model->root.bytes&&
    pickup_model->root.size>=0x300&&pickup_model->root.original_vtable214==0x41d220&&
    h(pickup_model->root.bytes+0x2fe)==0x100&&w(p)==(((uint32_t)program<<16)|3u)&&
    h(p+4)==(boost_or_heal_cue?21u:large_currency_cue?20u:full_heal_cue?18u:(unsigned)program)&&
    w(p+6)==0x0055000fu&&!w(p+0xa)&&h(p+0xe)==0x21&&w(p+0x10)==0x00730073u&&
    w(p+0x14)==0x005a0040u&&!w(p+0x18)&&w(p+0x1c)==0x00ff0000u&&w(p+0x20)==5&&
    !w(p+0x24)&&w(p+0x28)==0xffff&&!w(p+0x2c)&&
    w(descriptor.data)==(boost_or_heal_cue?0x21d30u:large_currency_cue?0x20b50u:full_heal_cue?0x1ef30u:
        partial_heal_cue?0x1dc60u:pickup_d3_cue?0x1c890u:0x1baf0u)&&
    w(descriptor.data+4)==11025;
 int fall_grunt=adsr2==0x5fcb&&player_fall_grunt_profile(candidate,bank,program,p,descriptor.data);
 if((core_fall_impact_profile(candidate,p)||core_grab_impact_profile(candidate,p))&&
    (w(descriptor.data)!=(program==0x121?0x176d0u:0x35460u)||
    w(descriptor.data+4)!=(program==0x121?20000u:18000u)||
    w(descriptor.data+8)!=0x5fc080ffu||w(descriptor.data+12)))
  return PCM_UNSUPPORTED();
 const int hurt5_impact=r103_hurt5_impact_profile(candidate,p,NULL);
 if(hurt5_impact&&!r103_hurt5_impact_profile(candidate,p,descriptor.data))
  return PCM_UNSUPPORTED();
 const int ground_impact=core_ground_impact_profile(candidate,p);
 if(ground_impact&&(w(descriptor.data)!=0xcde10u||w(descriptor.data+4)!=16000||
    w(descriptor.data+8)!=0x5fc080ffu||w(descriptor.data+12)))return PCM_UNSUPPORTED();
 const uint32_t mount_fall_sample=enemy_scene_motion_sample(candidate,bank,program,p);
 if(mount_fall_sample&&(w(descriptor.data)!=mount_fall_sample||
    w(descriptor.data+4)!=(bank?11025u:program==0xb8?14000u:16000u)||
    w(descriptor.data+8)!=(bank?0x5fcb80ffu:0x5fc080ffu)||w(descriptor.data+12)))return PCM_UNSUPPORTED();
 const int close_impact=core_close_impact_profile(candidate,p);
 if(close_impact&&(w(descriptor.data)!=(program==0xf0?0x5e830u:program==0xf1?0x60810u:
    program==0xf5?0x20540u:candidate->requested_program==0xff?0x79ed0u:485136u)||
    w(descriptor.data+4)!=(program==0xf5?20000u:candidate->requested_program==0xff?16000u:18000u)||
    w(descriptor.data+8)!=0x5fc080ffu||w(descriptor.data+12)))
  return PCM_UNSUPPORTED();
 const int player_hurt=player_hurt_profile(candidate,bank,program,p,descriptor.data);
 const int r603_take=r603_player_take_local(candidate,bank,program,p,descriptor.data);
 const int recovery=recovery_footing_profile(candidate,p,descriptor.data);
 const int door=scene_door_open_profile(candidate);
 const unsigned prop_break_room=room_prop_break_profile(candidate);
 const int om_rocker=om_rocker_profile(candidate,bank,program,p,NULL);
 const int om410_cue=om_rocker&&bank==2&&
    ((program==15&&gh_om410_r801_break_factory(candidate->model))||
     (program==6&&gh_om42e_r703_break_factory(candidate->model)));
 if(om_rocker&&!om_rocker_profile(candidate,bank,program,p,descriptor.data))return PCM_UNSUPPORTED();
 const int item_drop=item_drop_profile(candidate);
 if(item_drop&&(w(descriptor.data)!=(program==0xfc?0x8a7c0u:program==0xfb?0xc48d0u:0x7ad70u)||w(descriptor.data+4)!=16000||
    w(descriptor.data+8)!=0x5fc080ffu||w(descriptor.data+12)))return PCM_UNSUPPORTED();
 const int cylinder_break=prop_break_room==0x101&&candidate->requested_program==0xf&&gh_om_r101_cylinder_break_factory(candidate->model,NULL);
 const uint32_t prop_sample =
     cylinder_break             ? 0xb8f0u
     : prop_break_room == 0x100 ? (candidate->requested_program == 4 ? 0x12bc0u : 0xf630u)
     : prop_break_room == 0x102 ? 0x113c0u
     : prop_break_room == 0x103 ? 0x5570u
     : prop_break_room == 0x203 ? 0x57e0u
     : prop_break_room == 0x403 ? 0x5fd0u
     : prop_break_room == 0x301 ? 0x102c0u
     : prop_break_room == 0x104 ? (candidate->requested_program == 0x10   ? 0x2d80u
                                   : candidate->requested_program == 0x13 ? 0u
                                                                          : 0x5ba0u)
     : prop_break_room == 0x105 ? 0xcab0u
     : prop_break_room == 0x700 ? (gh_om_r700_pillar_factory(candidate->model) ?
                                   (candidate->requested_program==2 ? 0u : 0x1ddd0u) : 0x1afb0u)
     : prop_break_room == 0x701 ? (candidate->requested_program ? 0xd460u : 0x10280u)
     : prop_break_room == 0x702 ? 0x8890u
     : prop_break_room == 0x202 ? 0u
     : prop_break_room == 0x703 ? 0x2e20u
     : prop_break_room == 0x803 ? 0x86d0u
                                : 0xe710u;
 if(prop_break_room&&(w(descriptor.data)!=(prop_break_room==0x200?0u:prop_sample)||
    w(descriptor.data+4)!=(prop_break_room==0x200?20000u:16000u)||
    w(descriptor.data+8)!=0x5fc080ffu||w(descriptor.data+12)))return PCM_UNSUPPORTED();
 if(door){
  const unsigned kind=h(candidate->model->root.bytes+0x2fe);
  uint32_t sample_offset=(kind==0x300 && candidate->model->work && candidate->model->work->room==0x701)?0x13810u:0x19750u;
  if(r300_door_voice_owner(candidate->model))sample_offset=0;
  if(kind==0x313)sample_offset=0x1e00u;
  if(kind==0x331||kind==0x333)sample_offset=0x1b4e0u;
  if(r507_door_voice_owner(candidate->model))sample_offset=0;
  if(kind==0x40a)sample_offset=program==0x83?0:0x102c0;
  if(w(descriptor.data)!=sample_offset||w(descriptor.data+4)!=(kind==0x40a?16000u:14000u)||
     w(descriptor.data+8)!=0x5fc080ffu||w(descriptor.data+12))return PCM_UNSUPPORTED();
 }
 const int devil_rise=r100_devil_rise_cue(candidate,bank,program,p,NULL);
 if(devil_rise&&!r100_devil_rise_cue(candidate,bank,program,p,descriptor.data))
  return PCM_UNSUPPORTED();
 const int transform_recoil=transform_recoil_cue(candidate,bank,program,p,NULL);
 if(transform_recoil&&!transform_recoil_cue(candidate,bank,program,p,descriptor.data))
  return PCM_UNSUPPORTED();
 const int devil_idle=r100_devil_idle_cue(candidate,bank,program,p,NULL);
 if(devil_idle&&!r100_devil_idle_cue(candidate,bank,program,p,descriptor.data))
  return PCM_UNSUPPORTED();
 const int devil_retreat=r100_devil_retreat_cue(candidate,bank,program,p,NULL);
 if(devil_retreat&&!r100_devil_retreat_cue(candidate,bank,program,p,descriptor.data))
  return PCM_UNSUPPORTED();
 const int devil_ranged=devil_ranged_cue(candidate,bank,program,p);
 const int phase8d_core3f=em56_phase8d_core3f(candidate,bank,program,p,descriptor.data);
 if(devil_ranged&&(w(descriptor.data)||w(descriptor.data+4)!=22050||
    w(descriptor.data+8)!=0x5fc080ffu||w(descriptor.data+12)))return PCM_UNSUPPORTED();
 const int devil_spawn=r100_devil_spawn_cue(candidate,p);
 if(devil_spawn&&(w(descriptor.data)!=0x40b70||w(descriptor.data+4)!=18000||
    w(descriptor.data+8)!=0x5fc080ffu||w(descriptor.data+12)))return PCM_UNSUPPORTED();
 int impact_voice=adsr2==0x5fcb&&em0a_impact_profile(candidate,bank,program,p)&&
                  w(descriptor.data)==(program==0x2a?0u:0x2b80u)&&w(descriptor.data+4)==16000;
 int reaction_voice=adsr2==0x5fcb&&enemy_reaction_profile(candidate,bank,program,p,descriptor.data);
 const int em0a_attack_voice=em0a_attack_voice_profile(candidate,bank,program,p,descriptor.data);
 int sequence_voice=adsr2==0x5fcb&&enemy_state71_sequence_profile(candidate,bank,program,p,descriptor.data);
 int local_cue_voice=adsr2==0x5fcb&&(enemy_local_cue_profile(candidate,bank,program,p,descriptor.data)||
    r103_paired_attack_voice_profile(candidate,bank,program,p,descriptor.data));
 int attack_voice=adsr2==0x5fcb&&enemy_attack_sequence_profile(candidate,bank,program,p,descriptor.data);
 int death_voice=adsr2==0x5fcb&&enemy_death_cue_profile(candidate,bank,program,p,descriptor.data);
 int timed_voice=adsr2==0x5fcb&&em0a_timed_profile(candidate,bank,program,p)&&
                w(descriptor.data)==0x5be0&&w(descriptor.data+4)==16000;
 const int drinking_cue=r500_drinking_profile(candidate,bank,program,p,descriptor.data);
 if(candidate->registered_r500_drinking&&(!drinking_cue||!r500_drinking_bank(s->registry)))return PCM_UNSUPPORTED();
 const int ema2_timer_voice=(adsr2==0x5fcb&&
    (ema2_timer_cue_profile(candidate,bank,program,p,descriptor.data)||
     ema3_recovery_cue(candidate,bank,program,p,descriptor.data)||
     ema2_home_cue_profile(candidate,bank,program,p,descriptor.data)||
     ema2_death_cue_profile(candidate,bank,program,p,descriptor.data)||
     ema8_reaction_cue_profile(candidate,bank,program,p,descriptor.data)))||
    (adsr2==0x5fc0&&(r102_ema2_poison_profile(candidate,bank,program,p,descriptor.data)||
     (r204_ema2_voice(candidate,bank,program,p,descriptor.data)&&r204_internal_bank(s->registry))));
 /* The loop bit also requires the physical ADPCM repeat markers and stable
  * predictor history validated by the decoder. */
 const int emad_loop=emad_room_loop(candidate,bank,program,p);
 const int gate_loop=!candidate->source_owner&&bank==2&&program==0x10&&r105_gate_loop_descriptor(p);
 const int r806_loop=!candidate->source_owner&&r806_origin_loop(s->registry,bank,program,p);
 const int ts_loop=candidate->ts_environment&&(candidate->flags18&0x20000u);
 const int cart_loop=r601_handcart_loop(candidate,bank,program,p);
 const int fuse_loop=r101_om364_fuse_loop(candidate,bank,program,p);
 const int fire_cue=r204_3bb_voice_profile(candidate,bank,program,p,descriptor.data);
 if(candidate->registered_r204_fire&&(!fire_cue||!r204_internal_bank(s->registry)))return PCM_UNSUPPORTED();
 const int fire_loop=fire_cue&&program==0x15;
 const int shutter_cue=r407_shutter_profile(candidate,bank,program,p,descriptor.data);
 if(candidate->registered_r407_scroll&&!shutter_cue)return PCM_UNSUPPORTED();
 const int slide_cue=ol29_voice_profile(candidate,bank,program,p,descriptor.data);
 if(candidate->registered_ol29&&!slide_cue)return PCM_UNSUPPORTED();
 const int press_cue=r404_press_voice_profile(candidate,bank,program,p,descriptor.data);
 if(candidate->registered_r404_press&&(!press_cue||!r404_press_bank(s->registry)))return PCM_UNSUPPORTED();
 const int rock_cue=r206_rock_profile(candidate,bank,program,p,descriptor.data);
 if(candidate->registered_r206_rock&&(!rock_cue||!r206_rock_bank(s->registry)))return PCM_UNSUPPORTED();
 const int r201_machine_cue=r201_machine_voice_profile(candidate,bank,program,p,descriptor.data);
 if (candidate->registered_r201_machine && candidate->requested_program != 0x7e &&
     (!r201_machine_cue || !r201_machine_pcm_bank(s->registry, candidate)))
   return PCM_UNSUPPORTED();
 const int r300_ticket_cue=r300_ticket_voice_profile(candidate,bank,program,p,descriptor.data);
 if(candidate->registered_r300_ticket&&(!r300_ticket_cue||!r300_ticket_pcm_bank(s->registry,candidate)))return PCM_UNSUPPORTED();
 const int r300_ticket_loop=r300_ticket_cue&&bank==2&&program==0xab;
 const int r505_3b0_loop=r505_3b0_voice_profile(candidate,bank,program,p,descriptor.data);
 if(candidate->registered_r505_3b0&&(!r505_3b0_loop||!r505_3b0_pcm_bank(s->registry,candidate)))return PCM_UNSUPPORTED();
 const int r201_machine_loop=r201_machine_cue&&program==0x7d;
 const int press_loop=press_cue&&program==0xb5;
 if(emad_loop||gate_loop||r806_loop||ts_loop||fuse_loop||fire_loop||press_loop||cart_loop||r201_machine_loop||r300_ticket_loop||r505_3b0_loop){
  const int r506=ts_loop&&bank==2&&program==0x73;
  const int pyramid=ts_loop&&bank==2&&program==0x100;
  const int r206=ts_loop&&bank==2&&program==0x22&&w(p+4)==0x08100006u;
  /* R804's slot 4 and R206's slot 6 carry the same 723 ADPCM blocks. */
  const int r804=ts_loop&&bank==2&&program==0x22&&w(p+4)==0x04100004u;
  const int lava=ts_loop&&bank==2&&(program==0x18||program==0x19);
  const unsigned rate=r201_machine_loop?14000u:fire_loop?18000u:fuse_loop?20000u:lava&&program==0x18?18000u:16000u;
  const size_t extent = r505_3b0_loop ? 23424u : r300_ticket_loop ? 6080u : r201_machine_loop ? 9392u : r806_loop    ? 15744u
                        : (r206||r804) ? 723u * 16u
                        : r506       ? 0x23a0u
                        : pyramid    ? 369u * 16u
                        : cart_loop  ? 967u * 16u
                        : press_loop ? 4640u
                        : fire_loop  ? 15312u
                        : lava       ? (program == 0x18 ? 14080u : 17872u)
                        : ts_loop    ? 13440u
                        : emad_loop  ? 12736u
                        : fuse_loop  ? 8544u
                                     : 13040u;
  /* Both Stage 2 loops use identical ADPCM blocks, shifted by the
   * R204 internal sample table. The loop endpoints remain unchanged. */
  const uint32_t shift=lava&&r204_internal_bank(s->registry)?0x970u:0;
  const uint32_t offset = r505_3b0_loop ? 0x124e0u : r300_ticket_loop ? 0xb530u : r201_machine_loop ? 0x1cca0u : r806_loop        ? 0u
                          : r206           ? 0xac60u
                          : r804           ? 0x2b80u
                          : pyramid         ? (h(p+4)==10?0x1b70u:0u)
                          : r506            ? 0u
                          : cart_loop      ? 0xd950u
                          : press_loop     ? 0x11b70u
                          : fire_loop      ? 0u
                          : lava           ? (program == 0x18 ? 0x8cf0u : 0xc3f0u) + shift
                          : ts_loop        ? 0xdf40u
                          : emad_loop      ? 0
                          : fuse_loop      ? 0x2f0c0u
                                           : 0x2b80u;
  if(w(descriptor.data)!=offset||w(descriptor.data+4)!=rate||
     adsr1!=0x80ff||adsr2!=(emad_loop?0x5fcb:0x5fc0)||w(descriptor.data+12)!=1||
     (emad_loop?tail.size!=extent:tail.size<extent))return PCM_UNSUPPORTED();
  result=gh_audio_decode_ps_adpcm_loop(tail.data,extent,&candidate->pcm);
  if(result){s->frontier=0x35fc;return result;}
  if (r300_ticket_loop &&
      (candidate->pcm.source_bytes != 6080u || candidate->pcm.loop_first != 380u * 28u ||
       candidate->pcm.loop_frames != 339u * 28u)) {
    gh_audio_pcm_release(&candidate->pcm);
    return PCM_UNSUPPORTED();
  }
  if (r505_3b0_loop && (candidate->pcm.source_bytes != 23424u || candidate->pcm.loop_first != 1464u * 28u ||
                        candidate->pcm.loop_frames != 930u * 28u)) {
    gh_audio_pcm_release(&candidate->pcm);
    return PCM_UNSUPPORTED();
  }
  if(r201_machine_loop&&(candidate->pcm.source_bytes!=9392u||candidate->pcm.loop_first!=587u*28u||candidate->pcm.loop_frames!=294u*28u)){
   gh_audio_pcm_release(&candidate->pcm);return PCM_UNSUPPORTED();
  }
  if((r806_loop&&(candidate->pcm.source_bytes!=15744u||candidate->pcm.loop_first!=984u*28u||
       candidate->pcm.loop_frames!=793u*28u))||
     /* Source block 279 begins the repeating span. Block 966 ends it. */
     (cart_loop&&(candidate->pcm.source_bytes!=extent||candidate->pcm.loop_first!=967u*28u||
       candidate->pcm.loop_frames!=688u*28u))||
     (press_loop&&(candidate->pcm.source_bytes!=extent||candidate->pcm.loop_first!=290u*28u||
       candidate->pcm.loop_frames!=213u*28u))||
     (fire_loop&&(candidate->pcm.source_bytes!=extent||candidate->pcm.loop_first!=957u*28u||
       candidate->pcm.loop_frames!=634u*28u))||
(gate_loop&&(candidate->pcm.source_bytes!=extent||candidate->pcm.loop_frames!=814u*28u))||
     (fuse_loop&&(candidate->pcm.source_bytes!=extent||candidate->pcm.loop_first!=534u*28u||
         candidate->pcm.loop_frames!=531u*28u))){
   gh_audio_pcm_release(&candidate->pcm);return PCM_UNSUPPORTED();
  }
  /* The stable PCM repeat is appended after the full first pass.
   * Authored ADPCM block 197 marks its source, not its host PCM position. */
  const size_t repeat_block=(r206||r804)?160u:r506?122u:pyramid?64u:lava?(program==0x18?223u:58u):197u;
  const size_t blocks=extent/16;
  if(ts_loop&&(candidate->pcm.source_bytes!=extent||candidate->pcm.loop_first!=blocks*28u||
               candidate->pcm.loop_frames!=(blocks-repeat_block)*28u)){
   gh_audio_pcm_release(&candidate->pcm);return PCM_UNSUPPORTED();
  }
  /* Bake key-on in source sample time. The repeating tail uses the
   * sustain level at loop entry in this native DSP reference. */
  const uint16_t pitch=selected_pitch?selected_pitch:(uint16_t)(rate*4096u/48000u);
  keyon_envelope env={.phase=1};
  uint64_t next_sample=0;
  for(uint64_t i=0;next_sample<candidate->pcm.loop_first;i++){
   const uint32_t level=keyon_envelope_step(&env);
   if(((i*pitch)>>12)>=next_sample){
    int16_t *value=&candidate->pcm.samples[next_sample++];
    *value=(int16_t)floor_shift((int64_t)*value*level,15);
   }
  }
  for(size_t i=candidate->pcm.loop_first;i<candidate->pcm.frames;i++)
   candidate->pcm.samples[i]=(int16_t)floor_shift((int64_t)candidate->pcm.samples[i]*env.level,15);
  candidate->emad_loop=(uint8_t)emad_loop;
  if(fuse_loop||fire_loop||press_loop||cart_loop||r201_machine_loop||r300_ticket_loop||r505_3b0_loop)candidate->combat_profile=1;
  candidate->info.pitch_q12=pitch;
  candidate->info.stop_current=0x7f00;
  candidate->base_gain=(gate_loop||r806_loop)?(uint16_t)((uint64_t)s->mix.se_level_q8*(h(p+0x10)<<8)/0x7f00u):0;
  candidate->info.level_q14=candidate->base_gain/2;
  candidate->info.rate=rate;candidate->info.sample_slot=slot;
  candidate->info.frames=(uint32_t)candidate->pcm.frames;
  candidate->info.adsr1=adsr1;candidate->info.adsr2=adsr2;
  candidate->info.program=program;candidate->info.bank=bank;
  candidate->info.pending=1;candidate->info.channel=NONE;
  return GH_VOICE_OK;
 }
 const int r104_take=em50_take_profile(candidate,bank,program,p,NULL);
 if(r104_take&&!em50_take_profile(candidate,bank,program,p,descriptor.data))
  return unsupported(s,0x35fc);
 const int om363_ground=om363_ground_voice_profile(candidate,bank,program,p,NULL);
 if(candidate->registered_om363_ground&&!om363_ground)return PCM_UNSUPPORTED();
 if(om363_ground&&!om363_ground_voice_profile(candidate,bank,program,p,descriptor.data))return PCM_UNSUPPORTED();
 const int object_cue=registered_object_core_cue(candidate,bank,program,p,NULL);
 if(object_cue&&!registered_object_core_cue(candidate,bank,program,p,descriptor.data))return PCM_UNSUPPORTED();
 const int area_cue=radial_or_om364_one_shot(candidate,bank,program,p,NULL);
 if(area_cue&&!radial_or_om364_one_shot(candidate,bank,program,p,descriptor.data))
  return PCM_UNSUPPORTED();
 const int pressure_cue=enemy_pressure_cue_profile(candidate,bank,program,p,NULL);
 if(pressure_cue&&!enemy_pressure_cue_profile(candidate,bank,program,p,descriptor.data))
  return PCM_UNSUPPORTED();
 const int roulette_motion_voice=r103_roulette_motion_voice_profile(candidate,bank,program,p,descriptor.data);
 const int evade_voice=player_evade_award_voice(candidate,bank,program,p,descriptor.data);
 if (adsr1 != 0x80ff ||
     (adsr2 != 0x5fc0 && !r301_cannon_pcm && !finite_sequence && !evade_voice && !roulette_motion_voice && !pressure_cue &&
      !ema2_timer_voice && !square_voice && !back_circle_voice && !em56_release_voice && !triangle_voice &&
      !r603_take && !escape_voice && !taunt_voice && !player_cc && !player_cd && !hurt_voice && !player_death &&
      !fall_grunt && !pickup_voice && !impact_voice && !em0a_attack_voice && !reaction_voice &&
      !timed_voice && !sequence_voice && !local_cue_voice && !attack_voice && !death_voice &&
      !mount_fall_sample) ||
     w(descriptor.data + 12))
   return PCM_UNSUPPORTED();
 static const uint32_t ema2_impact_offsets[]={0x553c0,0x56490,0x54300};
 int ema2_voice=adsr2==0x5fc0&&core_ema2_impact_profile(candidate,bank,program,p)&&
                w(descriptor.data)==ema2_impact_offsets[program-0x96]&&w(descriptor.data+4)==22050;
 const int footstep=core_enemy_footstep_profile(candidate,bank,program,p,NULL);
 if(footstep&&!core_enemy_footstep_profile(candidate,bank,program,p,descriptor.data))
  return PCM_UNSUPPORTED();
 const int player_weapon_impact=core_r101_weapon_player_impact_profile(candidate,bank,program,p,NULL);
 if(player_weapon_impact&&!core_r101_weapon_player_impact_profile(candidate,bank,program,p,descriptor.data))
  return PCM_UNSUPPORTED();
 const int weapon_swing=weapon_swing_profile(candidate,bank,program,p,NULL);
 if(weapon_swing&&!weapon_swing_profile(candidate,bank,program,p,descriptor.data))
  return PCM_UNSUPPORTED();
 const int weapon_contact=core_r102_weapon_contact(candidate,bank,program,p,NULL);
 if(weapon_contact&&!core_r102_weapon_contact(candidate,bank,program,p,descriptor.data))
  return PCM_UNSUPPORTED();
 const int turn_core=core_enemy_turn_profile(candidate,bank,program,p,NULL);
 if(turn_core&&!core_enemy_turn_profile(candidate,bank,program,p,descriptor.data))
  return PCM_UNSUPPORTED();
 const int knockdown_core=core_knockdown_profile(candidate,bank,program,p,NULL);
 if(knockdown_core&&!core_knockdown_profile(candidate,bank,program,p,descriptor.data))
  return PCM_UNSUPPORTED();
 const int ticket=r102_ticket_spawn_profile(candidate,p);
 if(ticket&&(w(descriptor.data)!=0x7ad70u||w(descriptor.data+4)!=16000||
    w(descriptor.data+8)!=0x5fc080ffu||w(descriptor.data+12)))return PCM_UNSUPPORTED();
 const int attack_core=core_enemy_attack_profile(candidate,bank,program,p,NULL);
 if(attack_core&&!core_enemy_attack_profile(candidate,bank,program,p,descriptor.data))
  return PCM_UNSUPPORTED();
 const int boosted_impact=boost_impact_voice(candidate,bank,program,p,NULL);
 if(boosted_impact&&!boost_impact_voice(candidate,bank,program,p,descriptor.data))
  return PCM_UNSUPPORTED();
 const int finish_voice=player_heat_finish_voice(candidate,bank,program,p,NULL);
 if(finish_voice&&!player_heat_finish_voice(candidate,bank,program,p,descriptor.data))
  return PCM_UNSUPPORTED();
 const int heat_aura=player_active_heat_voice(candidate,bank,program,p,NULL);
 if(heat_aura&&!player_active_heat_voice(candidate,bank,program,p,descriptor.data))
  return PCM_UNSUPPORTED();
 const int roulette_windup=r103_roulette_windup_cue(candidate);
 if(roulette_windup&&(w(descriptor.data)!=(program==0x120?0x8d840u:0x1aab0u)||
    w(descriptor.data+4)!=(program==0x120?16000u:22050u)||
    w(descriptor.data+8)!=0x5fc080ffu||w(descriptor.data+12)))return PCM_UNSUPPORTED();
 const int centered_motion=centered_enemy_motion_profile(candidate,bank,program,p,NULL);
 if(candidate->registered_core_counter&&candidate->model&&candidate->model->enemy_entry&&
    candidate->model->enemy_entry->request.object_kind==0x204&&!centered_motion)
  return PCM_UNSUPPORTED();
 if(centered_motion&&!centered_enemy_motion_profile(candidate,bank,program,p,descriptor.data))
  return PCM_UNSUPPORTED();
 /* OL0E's 2:2E is a positioned flags05 cue like the other break sounds.
  * om_rocker has already proved the owned request and sample. */
 /* Unlike the earlier door sounds, R301.SES local84 has flags1C zero. */
 if ((door && program>=0x82 && program<=0x84) || (om_rocker && candidate->registered_ol0e_break) || rock_cue || slide_cue || shutter_cue || press_cue ||
     finite_sequence || roulette_windup || centered_motion || finish_voice || heat_aura || boosted_impact ||
     impact_voice || reaction_voice || ema2_voice || ema2_timer_voice || timed_voice || footstep ||
     sequence_voice || attack_core || evade_voice || local_cue_voice || weapon_swing || weapon_contact ||
     turn_core || attack_voice || death_voice || knockdown_core || player_hurt || r301_cannon_pcm || recovery || devil_spawn ||
     devil_rise || devil_idle || devil_ranged || phase8d_core3f || devil_retreat || transform_recoil ||
     em0a_attack_voice || om410_cue || prop_break_room == 0x203 || prop_break_room == 0x703 ||
     prop_break_room == 0x301 ||
     prop_break_room == 0x803 || prop_break_room == 0x700 || prop_break_room == 0x701 || prop_break_room == 0x702 || drinking_cue ||
     fire_cue || close_impact || hurt5_impact || ground_impact || item_drop || player_weapon_impact ||
     pressure_cue || area_cue || object_cue || om363_ground || ticket || mount_fall_sample)
   candidate->combat_profile = 1;
 /* The admitted cue keeps its spatial mix when 2CE488 detaches the actor. */
 candidate->door_spatial=(uint8_t)(door||prop_break_room||om_rocker);
 rate=w(descriptor.data+4);if(rate<1000 || rate>48000)return unsupported(s,0x38e4);
 candidate->info.pitch_q12=selected_pitch?selected_pitch:(uint16_t)((uint64_t)rate*4096/48000);
 result=gh_audio_decode_ps_adpcm(tail.data,tail.size,&candidate->pcm);if(result){s->frontier=0x35fc;return result;}
 result=render(&candidate->pcm,candidate->info.pitch_q12);if(result){gh_audio_pcm_release(&candidate->pcm);return result;}
 if(attack_voice&&program==5&&candidate->requested_program==5&&
    candidate->requested_bank==bank&&(candidate->sequence_md0_combo5||r100_stamp10_direct5_actor(candidate)))
  candidate->r100_direct5_origin=1;
 const uint8_t *slide_actor=r100_em0a_slide_actor(candidate);
 if(em0a_attack_voice&&program==0x18&&candidate->requested_program==0x18&&
    candidate->requested_bank==bank&&slide_actor&&w(slide_actor+0x2f4)==0x00011900u)
   candidate->r100_slide18_origin=1;
 /* The pending pitch update can prepare the same sound after EM03 switches
  * moves. Keep the admitted source and continue validating its sample. */
 if(attack_voice&&bank==1&&program==17&&candidate->requested_bank==bank&&
    candidate->requested_program==program&&r104_em03_voice_actor(candidate))
  candidate->r104_footstep_queued=1;
 level=(unsigned)((uint64_t)s->mix.se_level_q8*(h(p+0x10)<<8)/0x7f00);
 candidate->base_gain=(uint16_t)level;level/=2;
 candidate->info.stop_current=0x7f00;
 candidate->info.level_q14=(uint16_t)level;candidate->info.rate=rate;candidate->info.sample_slot=slot;candidate->info.frames=(uint32_t)candidate->pcm.frames;
 candidate->info.adsr1=adsr1;candidate->info.adsr2=adsr2;candidate->info.program=program;candidate->info.bank=bank;candidate->info.pending=1;candidate->info.channel=NONE;
 return GH_VOICE_OK;
}
#undef PCM_UNSUPPORTED
static gh_voice_status prepare_pcm(gh_se_voice_engine*s,int16_t bank,int16_t program,const uint8_t*p,struct voice*candidate){return prepare_pcm_with_pitch(s,bank,program,p,candidate,0);}
gh_voice_status gh_se_voice_create(const gh_audio_registry *r,gh_audio_output *output,const gh_se_mix *mix,gh_se_voice_engine **out)
{
 gh_se_voice_engine *s;if(!r || !output || !mix || !out || mix->se_level_q8>0x7f00 || mix->output_mode>1)return GH_VOICE_ARGUMENT;
 if(mix->dsp_policy!=GH_SE_DSP_NATIVE_LINEAR_REFERENCE)return GH_VOICE_UNSUPPORTED;
 s=calloc(1,sizeof(*s));if(!s)return GH_VOICE_MEMORY;s->registry=r;s->output=output;s->mix=*mix;s->head=-1;for(unsigned i=0;i<51;++i)s->channels[i]=-1;*out=s;return GH_VOICE_OK;
}
gh_voice_status gh_se_voice_bind_effect_config(gh_se_voice_engine *s,gh_audio_effect_config *config)
{
 if(!s||!config||!config->initialized)return GH_VOICE_ARGUMENT;
 if(s->effect_config&&s->effect_config!=config)return GH_VOICE_UNSUPPORTED;
 s->effect_config=config;return GH_VOICE_OK;
}

gh_voice_status gh_se_voice_bind_origin_seh(gh_se_voice_engine *s,const void *bytes,size_t size)
{
 if(!s || (!bytes && size))return GH_VOICE_ARGUMENT;
 s->origin_seh=bytes;s->origin_seh_size=size;s->origin_scene_bound=1;return GH_VOICE_OK;
}
gh_voice_status gh_se_voice_bind_external_adx(gh_se_voice_engine *s,gh_disc *disc,
 const gh_sound_control *control,const void *elf,size_t elf_bytes)
{
 if(!s||!disc||!control||!elf||!control->initialized||
    control->room_heaps[1].registry!=s->registry||!control->room_heaps[1].identity_verified)
  return GH_VOICE_ARGUMENT;
 s->frontier=0;
 if(s->sequence.disc)
  return s->sequence.disc==disc&&s->sequence.control==control?GH_VOICE_OK:GH_VOICE_ARGUMENT;
 sequence_audio config={.disc=disc,.control=control};
 if(gh_adx_key_from_elf(elf,elf_bytes,&config.key))return unsupported(s,0x2ca34c);
 if(gh_adx_volume_table_from_elf(elf,elf_bytes,config.decibels))return unsupported(s,0x373ff0);
 s->sequence=config;
 return GH_VOICE_OK;
}

gh_voice_status gh_se_voice_finish_external_adx(gh_se_voice_engine *s)
{
 if(!s)return GH_VOICE_ARGUMENT;
 if(gh_se_voice_external_adx_nodes(s)||gh_se_voice_attached_reservations(s))
  return unsupported(s,0x324ac8);
 s->sequence=(sequence_audio){0};
 s->frontier=0;
 return GH_VOICE_OK;
}

typedef struct {
 int16_t program;
 uint8_t row,member,channels,first_channel,priority;
 uint8_t group_size_minus_one;
 uint32_t bytes,frames,format,level;
} sequence_clip;

/* Original EM00 counter and the paired PL00 grab select the same CORE stereo clip. */
static int default_grab_sequence_resource(const struct voice *v)
{
 const gh_actor_model *model=v->model;
 if(!model||(!gh_enemy_entry_model_is_default_counter(model)&&
    !gh_r802_short_lender(model)&&
    !gh_enemy_entry_model_is_r103_balcony(model)&&
    !(r105_em27_voice_source(v)&&gh_enemy_entry_model_is_r105_em27(model))))return 0;
 const gh_enemy_entry *entry=model->enemy_entry;const gh_object_view *r=&entry->resource;
 const gh_object_source_witness *captured=&v->default_grab_source,*current=&r->source;
 gh_bundle_entry md;
 return r->bytes==v->counter_resource&&r->file_extent==v->counter_resource_bytes&&
    current->owner==captured->owner&&current->bytes==captured->bytes&&
    current->size==captured->size&&current->owner_identity==captured->owner_identity&&
    current->generation==captured->generation&&current->kind==captured->kind&&
    !gh_game_objects_validate_source(captured->owner,captured,r->bytes,r->file_extent)&&
    !gh_enemy_bundle_find(r->bytes,r->file_extent,"MD",entry->initialize.model.occurrence,&md)&&
    md.bytes==model->script.bytes&&md.size==model->script.size;
}
static int default_grab_sequence_origin(const struct voice *v,
 const gh_sequence_sound_proof *origin)
{
 const unsigned program=v->default_grab_program;
 if((program!=7&&program!=0x134)||v->requested_program!=(int)program||
    !origin||origin->source_bank||origin->bank||origin->source_program!=program||
    origin->program!=(int)program||origin->source_flags||origin->variations||
    !default_grab_sequence_resource(v))return 0;
 if((r105_em27_voice_source(v)||gh_enemy_entry_model_is_r103_balcony(v->model))&&
    !registered_em27_escape_counter_clip(v))return 0;
 const gh_actor_motion *motion=v->model->motion_owner;
 if(!motion)return 0;
 const gh_actor_motion_invocation *call=&motion->original_call;
 return call->complete&&call->release_previous&&call->model==v->model&&
    call->work==v->model->work&&call->resource==origin->resource&&
    call->resource_bytes==origin->resource_bytes&&call->motion_offset==motion->motion.offset&&
    call->candidate_offset==origin->sequence_offset&&call->start_frame_bits==motion->start_frame_bits&&
    call->blend_frames==motion->blend_frames&&call->flags==motion->flags;
}
static int certified_default_grab_program(const struct voice *v,unsigned program)
{
 return v->sequence_default_grab==1&&v->default_grab_program==program&&
    !v->requested_bank&&v->requested_program==(int)program&&
    !v->info.bank&&v->info.program==(int)program&&default_grab_sequence_resource(v);
}
static int core_grab_sequence(const struct voice *v)
{
 const int registered=certified_default_grab_program(v,7);
 if(v->sequence_default_grab&&!registered)return 0;
 const uint8_t *p=v->descriptor;
 const uint8_t *boss=r103_boss_voice_actor(v);
 const uint8_t *wall_actor=boss?boss:r100_stamp10_heavy_recoil_voice_actor(v);
 const int wall_recoil=v->source_owner&&v->part_index==-1&&wall_actor&&
    h(wall_actor+0x2f4)==0x0401&&wall_actor[0x2f6]==3&&!wall_actor[0x2f7];
 const gh_actor_model *model=v->model;
 const uint8_t *p_actor=model?model->root.bytes:NULL;
 const int r200_wall=v->source_owner&&v->part_index==-1&&model&&model->work&&model->work->room==0x200&&
    p_actor&&model->root.size>=0x17b8&&model->root.original_vtable214==0x4479c8&&
    h(p_actor+0x2fe)==0x201&&w(p_actor+0x564)==0x21a&&!h(p_actor+0x640)&&!p_actor[0x1650]&&
    w(p_actor+0x17b4)==80&&h(p_actor+0x2f4)==0x0401&&p_actor[0x2f6]==3&&p_actor[0x2f7]<=1;
 const gh_actor_motion *motion=model?model->motion_owner:NULL;
 /* 2508D8 samples the registered wall row at phase3. Authenticate the
  * retained MD2 resource and its exact MTB3/SEQ pair, not an actor stamp. */
 const int em0a_wall=v->source_owner&&v->part_index==-1&&motion&&motion->b.model==model&&
    motion->bound&&motion->sequence_valid&&
    motion->motion.bytes==motion->b.resource&&motion->motion.size==motion->b.resource_bytes&&
    gh_actor_motion_registered_em0a_wall_clip(&motion->b,motion->motion.offset,motion->sequence_offset)&&
    p_actor[0x2f6]==3;
 if(v->sequence_r102_wall&&!r102_wall_sequence_live(v))return 0;
 if(v->sequence_late_wall&&!late_wall_sequence_live(v))return 0;
 if(v->sequence_r104_wall&&!r104_wall_sequence_live(v))return 0;
 if(v->sequence_transform_wall&&!transform_sequence_live(v))return 0;
 return (registered||em00_counter_voice_model(v)||paired_grab_player_voice_model(v)||wall_recoil||r200_wall||em0a_wall||
         v->sequence_wall_impact)&&
    !v->requested_bank&&v->requested_program==7&&
    !v->info.bank&&v->info.program==7&& w(p)==0x00070000u&&
    w(p+4)==0x01310000u&&w(p+8)==0x270u&&w(p+12)==0x00220000u&&
    w(p+16)==0x007f007fu&&w(p+20)==0x005a0040u&&!w(p+24)&&!w(p+28)&&
    w(p+32)==0x00060004u&&!w(p+36)&&w(p+40)==20&&!w(p+44);
}
/* A direct271D5C recipient keeps its issued own-resource identity while the
 * pending ADX voice outlives the Take/Move's packed-state transition. */
static int registered_transform_critical_source(const struct voice *v)
{
 const gh_actor_model *m=v->model;
 if(!v->registered_transform_critical||!m||!m->enemy_entry||
    m!=&m->enemy_entry->initialize.model.model||!gh_enemy_entry_has_registered_transform_resource(m->enemy_entry))return 0;
 const gh_object_view *r=&m->enemy_entry->resource;
 return r->bytes==v->counter_resource&&r->file_extent==v->counter_resource_bytes&&
    same_finite_source(&r->source,&v->transform_critical_source);
}
/* Original 271D5C queues CORE 01 on the recipient of the amplified Take. */
/* 271D5C between the amplified hit and 253DE8. Only a direct request
 * from the registered 4CC owner reaches the original CORE01 sequence. */
static int registered_room363_critical(const struct voice *v)
{
 const gh_actor_model *m=v->model;
 if(!v->direct_request||!v->source_owner||v->part_index!=-1||!m||m->root.size<0x17b8||
    !m->root.bytes||w(m->root.bytes+0x2f4)!=0x701||!gh_enemy_room363_take_clip(m))return 0;
 const uint8_t *a=m->root.bytes;
 return h(a+0x2fe)==0x202&&w(a+0x564)==0x200&&w(a+0x17b4)==24&&
    (int16_t)h(a+0x54a)>0&&w(a+0x17ac)==h(a+0x54a)+24u&&
    (h(a+0x3ac)&0x100u);
}

/* Direct CORE01. Verify the damage ledger at issue and the same live
 * resource on retry. The recipient can advance before PCM submission. */
/* 271CF8 tests the interrupted SEQ. A lethal Take clamps HP to zero
 * and retains the full amplified power. Both requests share this owner. */
static int registered_opening_lethal_critical(const gh_actor_model *m)
{
 if(!m||!m->work||m->work->room!=0x100||m->root.size<0x17b8||
    !gh_enemy_entry_model_is_default_counter(m)||!gh_enemy_entry_model_has_registered_resource(m))return 0;
 const gh_enemy_entry *e=m->enemy_entry;const uint8_t *a=m->root.bytes;
 const unsigned dep=e->request.dependency_kind,old=w(a+0x17ac);
 /* 271D5C and 271DF4 issue the same CORE 01 / 121 pair after a
  * lethal Give12 on a pursuing EM00. Match the registered placement at
  * issue only. Pending audio uses the retained resource generation. */
 const int opening=!e->request.appearance&&!w(a+0x16c4)&&(dep==0x200||dep==0x203);
 const int pursuing=dep==0x200&&e->request.appearance==5&&
    e->request.flags==0x04000000u&&w(a+0x16c4)==1;
 return !e->request.dependency_flags&&(opening||pursuing)&&
    w(a+0x564)==dep&&h(a+0x640)==e->request.entry_number&&!w(a+0x6ec)&&
    e->initialize.model.occurrence==(dep==0x203?1u:0u)&&w(a+0x2f4)==0x0701&&
    (h(a+0x3ac)&0x100u)&&w(a+0x17b4)==24&&!h(a+0x54a)&&old&&old<=24u&&old<=h(a+0x548);
}
/* Direct271D5C after20BB9C: the zeroHP R104 recipient still owns
 * the actual19BC/19C4 attack sample, before25E908 replaces C1. */
static int registered_r104_lethal_critical(const struct voice *v)
{
 const gh_actor_model *model=v->model;
 const gh_actor_motion *m=model?model->motion_owner:NULL;
 if(!m||m->b.model!=model||!gh_actor_motion_r104_wall_call(m,10))return 0;
 const uint8_t *p=model->root.bytes;const gh_object_view *r=&model->enemy_entry->resource;
 uint16_t count,flags;float next;
 return w(p+0x2f4)==2&&!h(p+0x54a)&&w(p+0x17ac)>0&&w(p+0x17ac)<=6&&
  w(p+0x17b4)==6&&p[0x17c3]<=1&&r->file_extent>=0x19c8&&
  m->motion.offset==w(r->bytes+0x19bc)&&m->sequence_offset==w(r->bytes+0x19c4)&&
  gh_twin_sample_intervals(m,p,1,&count,&flags)&&count==8&&flags==0x900&&
  gh_twin_next_cursor(m,&next)&&!memcmp(p+0x430,&next,4);
}

/* 271D5C's CORE01 follows the original amplified R702 Take19 debit.
 * Capture at the synchronous producer; pending preparation checks its epoch. */
static int r702_take19_critical_birth(const struct voice *v)
{
  const gh_actor_model *m = v->model;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  const gh_actor_motion *motion = m ? m->motion_owner : NULL;
  const int r702 = motion && gh_r702_native_binding(&motion->b);
  const int em09 = motion && gh_r702_em09_binding(&motion->b);
  /*Give2A retains SEQ100 with original power10. Same271D5C phase17
   *producer and retained source/resource ledger own the CORE01 sequence. */
  const int wake2a = s && r702 && gh_r702_plain_binding(&motion->b) && s->damage.effect == 0x2a &&
                     s->player && s->player->bytes && s->player->size >= 0x1685 &&
                     w(s->player->bytes + 0x2f4) == 0x01010401u && w(s->player->bytes + 0x15f4) == 0x20u;

  const int em1f =
      e && m->work && m->work->room == 0x703 && gh_enemy_entry_is_em1f_combatant(e) &&
      m == &e->initialize.model.model && !e->initialize.model.occurrence && m->part_count == 29 &&
      e->resource.file_extent_known && e->resource.file_extent == 1312256u && motion &&
      motion->b.resource == e->resource.bytes && motion->b.resource_bytes == e->resource.file_extent;
  if (!e || !s || !motion || !m->work || (!r702 && !em09 && !em1f) || v->requested_bank ||
      v->requested_program != 1 || !v->direct_request || !v->source_owner || v->part_index != -1 ||
      s->runtime.entry != e || s->runtime.motion != motion || !s->enemy || &s->enemy->entry != e ||
      motion->b.model != m || !gh_enemy_entry_model_has_registered_resource(m) || s->stage != 2 ||
      s->damage.phase != 17 || !s->damage.reacted || (s->damage.effect != 0x19 && !wake2a) ||
      !gh_enemy_late_boss_19_retained(s->enemy, s->player) ||
      !gh_actor_motion_matches_enemy_call(e, motion, 2, 1, 0))
    return 0;
  const uint8_t *p = m->root.bytes;
  return w(p + 0x2f4) == 0x301u && !h(p + 0x54a) && !h(p + 0x2f6) && (h(p + 0x3ac) & 0x100u) &&
         w(p + 0x17b4) == (wake2a?10u:20u) && h(p + 0x17ca) == 10 && w(p + 0x54c) == 0x40400000u;
}

#include "game_actor_motion_r803_em2c_take19.h"
/*20BCE8 retains the registered1134 attack while the amplified Take19
 * survives.271D5C issues the same CORE01/121 pair as the lethal path;
 * the subsequent 24C0F0 reaction will replace this C1. */
static int r803_surviving_amplified_critical(const struct voice *v)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !m || !v->direct_request || !v->source_owner || v->part_index != -1 || v->requested_bank ||
      (v->requested_program != 1 && v->requested_program != 0x121) || !gh_r803_em2c_take19_binding(&m->b) ||
      m->b.model != model)
    return 0;
  const uint8_t *a = model->root.bytes;
  return w(a + 0x2f4) == 0x0101u && (h(a + 0x3ac) & 0x100u) && h(a + 0x54a) > 0 && h(a + 0x54a) < 0x8000u &&
         w(a + 0x17b4) == 20 && w(a + 0x17ac) == h(a + 0x54a) + 20u && w(a + 0x17ac) <= h(a + 0x548) &&
         a[0x17c3] == 1 && !m->start_frame_bits && m->blend_frames == 10 && m->flags == 2 &&
         gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) && gh_r803_em2c_take19_pair(m, NULL);
}
/*271D5C follows the actual amplified Take19 impact before recoil C1.
 * Physical EM76 can lend MD1/MD2/MD3; its registered emNo and the same
 * published Take, committed debit and synchronous caller prove this cue. */
static int r700_native_take19_critical_birth(const struct voice *v)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  const gh_motion_sound_request *q = v ? (const gh_motion_sound_request *)v->request_key : NULL;
  const gh_late_boss *profile = gh_late_take_profile(model);
  const int native = profile && profile->dependency == 0x276;
  if (!model || !m || !e || !s || !q ||
      (v->requested_program != 1 && !(native && v->requested_program == 0x121)) || !v->direct_request ||
      !model->root.bytes || model->root.size < 0x17cc || m->b.model != model ||
      model != &e->initialize.model.model ||
      !(native || gh_r700_em0d25_owner(&m->b) || gh_r700_em26_take19_resource(&m->b) ||
        gh_r700_em24_recovery_binding(&m->b)) ||
      s->enemy != (const gh_enemy_actor *)e || s->runtime.entry != e || s->runtime.motion != m ||
      s->damage.phase != (v->requested_program == 1 ? 17u : 62u) || !s->damage.reacted ||
      s->damage.effect != 0x19 || !s->player || !s->player->bytes || s->player->size < 0x600 ||
      q->model != model || q->actor != &e->object.view || q->bank || q->program != v->requested_program ||
      q->part || q->other_actor || q->argument7 || q->argument8 || q->sequence_owner ||
      q->sequence_record_index || q->sequence_surface)
    return 0;
  for (unsigned i = 0; i < sizeof(q->sequence_record); i++)
    if (q->sequence_record[i])
      return 0;
  const uint8_t *p = model->root.bytes;
  const unsigned hp = h(p + 0x54a), before = w(p + 0x17ac);
  const gh_hitarea_object *body = &s->enemy->hitareas.units[0];
  gh_title_player_view *owner = NULL;
  const gh_title_player_view *source = NULL;
  return s->runtime.hitareas == &s->enemy->hitareas && s->enemy->hitareas.created[0] && body->bytes &&
         body->size >= 0x64 && !body->fallback && body->group == 2 && body->state == e->b.init &&
         !gh_hitarea_object_actor(body, &owner) && owner == &e->object.view &&
         !gh_hitarea_object_last_hit_actor(body, &source) && source == s->player &&
         source->original_vtable214 == 0x41d220 && w(source->bytes + 0x214) == 0x41d220 &&
         h(source->bytes + 0x2fe) == 0x100 && !w(body->bytes + 0x40) &&
         w(body->bytes + 0x44) == 0x19000au && w(body->bytes + 0x4c) == 10 && w(body->bytes + 0x60) == 3 &&
         (native ? gh_late_square_post(m) : w(p + 0x2f4) == 0x301u) && (h(p + 0x3ac) & 0x100u) &&
         w(p + 0x17b4) == 20 && before > 0 && before <= h(p + 0x548) &&
         hp == (before > 20 ? before - 20 : 0) && (native && hp ? !w(p + 0x17a4) : w(p + 0x17a4) >= 20) &&
         w(p + 0x17a8) >= 20 && h(p + 0x17ca) == 10 && w(p + 0x54c) == 0x40400000u && m->bound &&
         m->complete && m->sequence_valid && gh_actor_motion_matches_enemy_call(e, m, 0x42u, 1, 0);
}
/* 271D5C/271DF4 are direct calls from the already paid default-MD0
 * Give19. Capture once at issue; the common critical_resource receipt keeps
 * CORE01 AFD26/27 and CORE121 valid across pending setup and C1 replacement. */
static int r102_combo19_critical_birth(const struct voice *v)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  const gh_motion_sound_request *q = v ? (const gh_motion_sound_request *)v->request_key : NULL;
  if (!e || !m || !s || !q || !v->direct_request || !v->source_owner || v->part_index != -1 ||
      v->requested_bank || (v->requested_program != 1 && v->requested_program != 0x121) || !s->enemy ||
      &s->enemy->entry != e || s->runtime.entry != e || s->runtime.motion != m ||
      s->runtime.hitareas != &s->enemy->hitareas || m->b.model != model || s->stage != 2 ||
      s->damage.phase != (v->requested_program == 1 ? 17u : 62u) || !s->damage.reacted ||
      !s->player || !((s->damage.effect == 0x19 && gh_enemy_r102_em00_combo19_recoil(s->enemy, s->player)) ||
                      (!s->damage.effect &&
                       (gh_enemy_r102_md4_square_critical(s->enemy, s->player) ||
                        gh_enemy_r103_md2_forward45_square_critical(s->enemy, s->player)))) ||
      q->model != model || q->actor != &e->object.view || q->bank || q->program != v->requested_program ||
      q->part || q->other_actor || q->argument7 || q->argument8 || q->sequence_owner ||
      q->sequence_record_index || q->sequence_surface)
    return 0;
  for (unsigned i = 0; i < sizeof(q->sequence_record); ++i)
    if (q->sequence_record[i])
      return 0;
  const uint8_t *p = model->root.bytes;
  if (!s->damage.effect)
    return h(p + 0x2f4) == 2 && (h(p + 0x3ac) & 0x100u) && !p[0x2f6] && !p[0x2f7] && h(p + 0x17ca) == 10 &&
           w(p + 0x54c) == 0x40400000u && w(p + 0x17a4) >= w(p + 0x17b4) && w(p + 0x17a8) >= w(p + 0x17b4);
  return h(p + 0x2f4) == 0x301u && (h(p + 0x3ac) & 0x100u) && !p[0x2f6] && !p[0x2f7] &&
         w(p + 0x17b4) == 20 && h(p + 0x17ca) == 10 && w(p + 0x54c) == 0x40400000u && w(p + 0x17a4) >= 20 &&
         w(p + 0x17a8) >= 20;
}

/*271D5C/271DF4: the native EM04 MD1 retains its own short-attack
 * C1 after the amplified Give07 has selected0101. These are the same
 * eight normal/Heat pairs already recovered for21A538's MD1 caller. */
static int r103_md1_paid_square_critical_birth(const struct voice *v)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!v || !v->direct_request || !v->source_owner || v->part_index != -1 || v->requested_bank ||
      (v->requested_program != 1 && v->requested_program != 0x121) || !e || !m || m->b.model != model ||
      !gh_actor_motion_registered_arena_deflect(&m->b) ||
      !gh_enemy_entry_model_has_registered_resource(model) || model != &e->initialize.model.model ||
      model->native_identity != model || model->root.size < 0x17d0 || e->request.object_kind != 0x204 ||
      e->request.dependency_kind != 0x203 || e->initialize.model.occurrence != 1 ||
      !gh_enemy204_is_r103_entry(&e->request, 0x103) || m->b.resource_bytes < 0x700 || !m->bound ||
      !m->complete || !m->sequence_valid || m->step_stage || m->sequence_stage || m->sequence_pending ||
      m->blend_frames != 10 || !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0))
    return 0;
  const uint8_t *p = model->root.bytes, *r = m->b.resource;
  const unsigned before = w(p + 0x17ac), hp = h(p + 0x54a);
  if (w(p + 0x2f4) != 0x101u || !hp || before != hp + 6u || before > h(p + 0x548) || w(p + 0x17b4) != 6 ||
      !(h(p + 0x3ac) & 0x100u) || w(p + 0x16d0) != 0x04200002u || w(p + 0x16d4) != 0x08000400u ||
      h(p + 0x17ca) != 10 || w(p + 0x54c) != 0x40400000u || p[0x17c3] > 1 || m->flags != 2u * p[0x17c3] ||
      !isfinite(m->sequence_time) || m->sequence_time < 0 || m->sequence_time >= m->motion.frames ||
      !isfinite(m->sequence_window) || m->sequence_window < 0 || memcmp(p + 0x41c, &m->sequence_time, 4))
    return 0;
  const unsigned expected = gh_arena_md1_attack_intervals(&m->b, m->motion.offset, m->sequence_offset);
  const size_t se = m->sequence_offset, n = m->b.resource_bytes;
  if (!expected || se > n || n - se < 32 || memcmp(r + se, "SEQ\0", 4) || r[se + 28] != 1)
    return 0;
  const unsigned off = h(r + se + 16), count = h(r + se + 18);
  return count == expected && off >= 32 && off <= n - se && count <= (n - se - off) / 8 &&
         gh_actor_sequence_interval_mask(r + se + off, count, m->sequence_time, m->sequence_window) ==
             h(p + 0x3ac);
}
/* The synchronous271D5C/271DF4 request borrows the paid real Give07,
 * then pins its own handle/resource for PCM and critical AFD26 retirement. */
static int r200_real_square_critical_birth(const struct voice *v)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  const gh_motion_sound_request *r = v ? v->request_key : NULL;
  if (!e || !t || !s || !r || !v->direct_request || !v->source_owner || v->part_index != -1 ||
      v->requested_bank || (v->requested_program != 1 && v->requested_program != 0x121) || !s->enemy ||
      s->runtime.entry != e || e != &s->enemy->entry || s->runtime.motion != t ||
      t != &s->enemy->motion.motion || t->b.model != m || s->runtime.hitareas != &s->enemy->hitareas ||
      s->stage != 2 || !s->damage.reacted || s->damage.effect ||
      s->damage.phase != (v->requested_program == 1 ? 17u : 62u) || !s->player ||
      s->enemy->r200_square.source != s->player ||
      !((gh_r200_em1a_amplified_square_receipt(&t->b)&&(gh_r200_em1a_square_live(&t->b)||gh_r200_em1a_square_dead(&t->b)))||
        gh_r205_carrier_amplified_receipt(&t->b)) || r->model != m || r->actor != &e->object.view || r->bank ||
      r->program != v->requested_program || r->part || r->other_actor || r->argument7 || r->argument8 ||
      r->sequence_owner || r->sequence_record_index || r->sequence_surface ||
      memcmp(r->sequence_record, (const uint8_t[12]){0}, 12))
    return 0;
  const gh_hitarea_object *body = &s->enemy->hitareas.units[0];
  const gh_title_player_view *from = NULL;
  gh_title_player_view *to = NULL;
  return s->enemy->hitareas.created[0] && !body->fallback && body->bytes && body->size >= 0x64 &&
         body->group == 2 && body->state == e->b.init && !gh_hitarea_object_actor(body, &to) &&
         to == &e->object.view && !gh_hitarea_object_last_hit_actor(body, &from) && from == s->player &&
         h(body->bytes + 0x46) == 7 && w(body->bytes + 0x4c) == 3 && !w(body->bytes + 0x40) &&
         h(body->bytes + 0x44) == 100 && w(body->bytes + 0x60) == 3;
}
static int r204_3b7_square_critical_birth(const struct voice *v)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  const gh_motion_sound_request *r = v ? v->request_key : NULL;
  return e && t && s && r && v->direct_request && v->source_owner && v->part_index == -1 &&
         !v->requested_bank && (v->requested_program == 1 || v->requested_program == 0x121) && s->enemy &&
         s->runtime.entry == e && e == &s->enemy->entry && s->runtime.motion == t &&
         t == &s->enemy->motion.motion && t->b.model == m && s->runtime.hitareas == &s->enemy->hitareas &&
         s->stage == 2 && s->damage.reacted && !s->damage.effect &&
         s->damage.phase == (v->requested_program == 1 ? 17u : 62u) &&
         gh_enemy_r204_3b7_square_critical(s->enemy, s->player) && r->model == m &&
         r->actor == &e->object.view && !r->bank && r->program == v->requested_program && !r->part &&
         !r->other_actor && !r->argument7 && !r->argument8 && !r->sequence_owner &&
         !r->sequence_record_index && !r->sequence_surface &&
         !memcmp(r->sequence_record, (const uint8_t[12]){0}, 12);
}
static int registered_critical_birth(const struct voice *v)
{
 const gh_actor_model *m=v->model;
 if(!v->direct_request||!v->source_owner||v->part_index!=-1||v->requested_bank||
    (v->requested_program!=1&&v->requested_program!=0x121)||
    !gh_enemy_entry_model_has_registered_resource(m))return 0;
 if (r204_3b7_square_critical_birth(v) || r200_real_square_critical_birth(v) ||
     r103_md1_paid_square_critical_birth(v) || r102_combo19_critical_birth(v) ||
     r700_native_take19_critical_birth(v) || registered_r104_lethal_critical(v) ||
     r702_take19_critical_birth(v) || r803_surviving_amplified_critical(v))
   return 1;
 const gh_enemy_entry *e=m->enemy_entry;const uint8_t *a=m->root.bytes;
 /* Retain the critical Give07 or wake kick origin across the subsequent
  * airborne or heavy front motion change. */
 if (v->requested_program == 1 && m->motion_owner && m->motion_owner->b.model == m && m->work &&
     m->work->room == 0x806 && w(a + 0x564) == 0x256 &&
     (w(a + 0x2f4) == 0x01000801u || w(a + 0x2f4) == 0x101u ||
      (w(a+0x2f4)==2u && gh_em56_lethal_debit(a))) && (h(a + 0x3ac) & 0x100u) &&
     ((w(a + 0x17b4) == 6 && gh_late_square_post(m->motion_owner)) ||
      (w(a + 0x17b4) == 10 && gh_em56_wake2a_paid(m->motion_owner))))
   return 1;
 if(r103_em0a_voice_actor(v)&&gh_enemy_md2_jump_critical_post(m))return 1;
 if(registered_opening_lethal_critical(m)||gh_enemy_md2_activation_critical(m)||gh_enemy_r302_critical_post(m)||
    (r103_em0a_voice_actor(v)&&(gh_enemy_md2_charge_critical_post(m)||gh_enemy_md2_heat_critical_post(m))))return 1;
 /* CORE121 has other direct PCM callers. Pin the same verified reverse
  * C1 at birth as CORE01 so both survive ABC replacement and still reject
  * a changed resource generation during pending preparation. */
 if(r103_em0a_voice_actor(v)&&m->motion_owner&&m->motion_owner->b.model==m&&
    m->motion_owner->blend_frames==3&&gh_actor_motion_arena_critical(m->motion_owner))return 1;
 if(gh_enemy_entry_model_is_r103_balcony(m)&&w(a+0x17b4)==6&&
    gh_enemy_em27_critical_post(m))return 1;
 if(gh_enemy_r103_leap_critical_post(m))return 1;
 if(gh_enemy_r103_twin_activation_critical(m))return 1;
 /* Both original271D5C CORE01 and271DF4 CORE121 belong to the
  * same registered R101 dead-HP Square receipt. Capture its resource
  * before the death controller replaces the attack C1. */
 if (gh_enemy_entry_model_is_r101_wave4(m) && gh_enemy_em27_critical_post(m))
   return 1;
 if(v->requested_program!=1)return 0;
 /* 20B960 sees the airborne bit during EM0F's grab. CORE01
  * belongs to the retained FEC/FF0 sample, before the fall binds. */
 if(m->work&&m->work->room==0x101&&m->root.size>=0x17c4&&
    e->request.dependency_kind==0x20f&&e->request.appearance==6&&
    e->initialize.model.occurrence==3&&gh_enemy202_is_r101_em0f_stamp(e->request.entry_number)&&
    w(a+0x2f4)==0x701&&h(a+0x3ac)==0x920&&w(a+0x17b4)==24&&
    h(a+0x54a)&&w(a+0x17ac)==h(a+0x54a)+24u&&w(a+0x17ac)<=h(a+0x548)){
    const gh_actor_motion *motion=m->motion_owner;
    const gh_object_view *r=&e->resource;
    return motion&&motion->b.model==m&&motion->bound&&motion->complete&&motion->sequence_valid&&
       r->file_extent>=0xff4&&motion->b.resource==r->bytes&&motion->b.resource_bytes==r->file_extent&&
       motion->motion.offset==w(r->bytes+0xfec)&&motion->sequence_offset==w(r->bytes+0xff0)&&
       motion->original_call.complete&&motion->original_call.model==m&&motion->original_call.release_previous&&
       motion->original_call.resource==r->bytes&&motion->original_call.motion_offset==motion->motion.offset&&
       motion->original_call.candidate_offset==motion->sequence_offset&&motion->original_call.blend_frames==10&&
       !motion->original_call.start_frame_bits&&motion->original_call.flags==2u*a[0x17c3];
 }
 /* 271D5C also issues CORE01 after a surviving R100 EM00 recipient
  * enters 0701. Check the amplified damage at issue, before Move can
  * advance the phase. The resource generation remains pinned on retry. */
 if(m->work&&m->work->room==0x100&&m->root.size>=0x17b8&&
    e->request.dependency_kind==0x200&&!e->request.dependency_flags&&
    gh_enemy_entry_model_is_default_counter(m)&&w(a+0x2f4)==0x0701&&
    (h(a+0x3ac)&0x100u)&&w(a+0x17b4)==24&&
    (int16_t)h(a+0x54a)>0&&w(a+0x17ac)==h(a+0x54a)+24u&&
    w(a+0x17ac)<=h(a+0x548))return 1;
 if(gh_enemy_entry_model_is_r103_balcony(m))return gh_enemy_em27_critical_post(m);
 if(e->request.object_kind==0x202&&e->request.dependency_kind==0x200&&
    (gh_enemy_em27_critical_post(m)||gh_enemy_em00_critical_post(m)))return 1;
 if(e->request.object_kind==0x202&&e->request.dependency_kind==0x203&&
    gh_enemy_em03_swing_critical_post(m))return 1;
 if(e->request.object_kind==0x204&&(r103_em0a_voice_actor(v)||r103_em03_voice_actor(v)))
  return m->motion_owner&&m->motion_owner->b.model==m&&
     gh_actor_motion_arena_critical(m->motion_owner);
 /* 271D5C after 20BFFC selected the amplified Give12 fall. */
 if(e->request.object_kind==0x204)
  return m->root.size>=0x17b8&&r103_boss_voice_actor(v)&&
     gh_enemy204_is_r103_entry(&e->request,m->work->room)&&
     e->request.dependency_kind==w(a+0x564)&&e->request.entry_number==h(a+0x640)&&
     w(a+0x2f4)==0x0701&&(h(a+0x3ac)&0x100u)&&w(a+0x17b4)==24&&
     ((h(a+0x54a)&&w(a+0x17ac)==h(a+0x54a)+24u&&w(a+0x17ac)<=h(a+0x548))||
      (e->b.init&&e->b.init->heat[0x10]==1&&m->motion_owner&&m->motion_owner->b.model==m&&
       gh_twin_heat_impact(m->motion_owner,a)));
 /* 208F88/209008 also forwards the retained cue after MD1 death. */
 return m->root.size>=0x17cc&&e->request.object_kind==0x202&&e->resource.kind==0x202&&
    e->request.dependency_kind==0x203&&!e->request.dependency_flags&&
    e->initialize.model.occurrence==1&&!e->request.appearance&&!a[0x1650]&&
    w(a+0x2f4)==2&&(h(a+0x3ac)&0x100u)&&!h(a+0x54a)&&
    w(a+0x17b4)==6&&w(a+0x17ac)>0&&w(a+0x17ac)<=6&&w(a+0x17ac)<=h(a+0x548)&&
    w(a+0x17c4)==UINT32_MAX;
}
static int registered_critical_live(const struct voice *v)
{
 const gh_actor_model *m=v->model;
 if(!v->registered_critical||!gh_enemy_entry_model_has_registered_resource(m))return 0;
 if(v->registered_r103_md1_critical&&m->enemy_entry->handle!=v->r103_md1_critical_handle)return 0;
 if(v->registered_r200_critical&&m->enemy_entry->handle!=v->r200_critical_handle)return 0;
 const gh_object_view *r=&m->enemy_entry->resource,*saved=&v->critical_resource;
 return r->bytes==saved->bytes&&r->file_extent==saved->file_extent&&
    same_finite_source(&r->source,&saved->source);
}
#include "game_actor_motion_r803_em2c_take19.h"
static int core_critical_sequence(const struct voice *v)
{
 const uint8_t *p=v->descriptor;
 const gh_actor_model *model=v->model;
 if(!v->source_owner||!model||!model->work||!model->root.bytes||
    model->root.size<0x642||model->root.original_vtable214!=0x4479c8)return 0;
 const uint8_t *actor=model->root.bytes;
 const uint16_t state=h(actor+0x2f4),stamp=h(actor+0x640);
 const int r100=model->work->room==0x100&&stamp==8&&state==0x0701;
 /* The AT0B receiver reaches the same direct271D5C request after its
  * retained Give07/power3 amplified Take. Preserve the registered owner. */
 const int r102_seven=model->root.size>=0x17b8&&stamp==7&&!actor[0x1650]&&
    w(actor+0x16c4)==2&&w(actor+0x17b4)==6&&gh_enemy_entry_model_is_registered(model)&&
    model->enemy_entry->request.object_kind==0x202&&
    model->enemy_entry->request.dependency_kind==0x200&&
    model->enemy_entry->request.entry_number==7&&!model->enemy_entry->request.appearance&&
    !model->enemy_entry->request.flags&&!model->enemy_entry->request.dependency_flags&&
    model->enemy_entry->resource.kind==0x202;
 const int r102_three=model->work->room==0x102&&stamp==3&&actor[0x1650]==1&&
    model->root.size>=0x17b8&&w(actor+0x16c4)==8&&
    gh_enemy_entry_model_is_default_counter(model)&&model->enemy_entry->request.entry_number==3&&
    model->enemy_entry->request.dependency_kind==0x200&&!model->enemy_entry->request.dependency_flags&&
    model->enemy_entry->request.appearance==1&&!actor[0x2f6]&&!actor[0x2f7]&&w(actor+0x17b4)==6;
 const int r102=model->work->room==0x102&&model->root.size>0x1650&&
    ((stamp==0x10&&!actor[0x1650])||(stamp==0x0b&&actor[0x1650]==5)||r102_seven||r102_three)&&
    (state==0x0001||(state==0x0002&&!h(actor+0x54a)));
 const int r102_em0a=model->work->room==0x102&&stamp==2&&state==0x0101&&
    model->root.size>0x1650&&actor[0x1650]==5&&w(actor+0x564)==0x20a;
 const int arena_em00=r103_em00_voice_actor(v)!=NULL;
 const int arena_boss=r103_boss_voice_actor(v)&&!actor[0x2f7];
 /* The authenticated 930 kick must not fall back to the generic
  * front reaction if its owner or damage fields change on retry. */
 const int md2_front=r103_em0a_voice_actor(v)&&
    (!model->motion_owner||model->root.size<0x17b8||
     (w(actor+0x17b4)!=6&&h(actor+0x3ac)!=0x900));
 const int arena=actor[0x2f6]==0&&
    ((state==0x0101&&(arena_em00||md2_front||arena_boss))||(state==0x0701&&arena_em00));
 const unsigned dependency=w(actor+0x564);
 const int r101_actor=model->work->room==0x101&&model->root.size>0x1650&&
    !actor[0x2f6]&&!actor[0x2f7];
 const int r101_carrier=r101_actor&&state==0x0001&&stamp==9&&actor[0x1650]==4&&
    dependency==0x227&&w(actor+0x560)==0x3e3;
 const int r101_side=r101_actor&&actor[0x1650]==6&&
    ((state==0x0001&&((dependency==0x200&&(stamp==0x16||stamp==0x18))||
      (stamp==0x27&&dependency==0x202)||(dependency==0x203&&(stamp==0x20||stamp==0x28))))||
     (state==0x0002&&(stamp==0x16||stamp==0x18)&&dependency==0x200&&!h(actor+0x54a)));
 const int r101_wave4=r101_actor&&state==0x0001&&dependency==0x227&&
    actor[0x1650]==6&&gh_enemy202_is_r101_wave4_stamp(stamp);
 const int r101=r101_carrier||r101_side||r101_wave4;
 const int room_actor=(((r100||r102)&&w(actor+0x564)==0x200)||r102_em0a||r101)&&
    h(actor+0x2fe)==0x202;
 const int west_em02=model->work->room==0x100&&model->root.size>=0x16c8&&
    dependency==0x202&&stamp==4&&actor[0x1650]==2&&w(actor+0x16c4)==6&&
    (state==0x0101||(state==0x0701&&!h(actor+0x54a)));
 const int west_em03=model->work->room==0x100&&model->root.size>=0x16c8&&
    dependency==0x203&&stamp==19&&!actor[0x1650]&&w(actor+0x16c4)==6&&
    state==0x0101&&!actor[0x2f6]&&!actor[0x2f7];
 const int r104=r104_em03_voice_actor(v)&&!actor[0x2f6]&&!actor[0x2f7]&&
    (state==0x0101||(state==0x0701&&model->root.size>=0x17b8&&w(actor+0x17b4)==24));
 const int r200=model->work->room==0x200&&model->root.size>=0x17b8&&h(actor+0x2fe)==0x201&&
    r200_plain_em02_voice_owner(v)&&!actor[0x1650]&&w(actor+0x2f4)==0x0101u&&w(actor+0x17b4)==24;
 /* 271D5C is shared by registered cEm202 amplified Take recipients.
  * The native damage path has already selected 0101 or scenery1101. */
 /* A linked 114120 impact uses the registered birth above. Do not let
  * the generic 0101 profile bypass a stale C1 or a mismatched HP delta. */
 const int card_activation=model->work->room==0x101&&stamp==9&&dependency==0x227&&
    state==0x0101&&model->root.size>=0x17b8&&
    (w(actor+0x17b4)==5||w(actor+0x17ac)==h(actor+0x54a)+5u);
 const int registered_amplified=gh_enemy_entry_model_is_registered(model)&&
    model->enemy_entry->resource.kind==0x202&&model->enemy_entry->request.object_kind==0x202&&
    (state==0x1101||state==0x0101)&&!actor[0x2f6]&&!actor[0x2f7]&&!card_activation;
 /* 271D5C still queues the direct CORE01 after 20B938 selected 0202.
  * Qualify the lethal Give7 at birth. Submission keeps the same issued
  * resource witness even after 25F1F0 advances the actor's step. */
 const int transform_amplified=registered_transform_critical_source(v)&&
    h(actor+0x2fe)==0x220&&stamp==0xff&&dependency==model->enemy_entry->request.dependency_kind&&
    ((dependency==0x220&&(w(actor+0x2f4)==0x0101u||gh_enemy_transform_lethal_critical_post(model)))||
     (dependency==0x221&&model->root.size>=0x17b8&&gh_enemy_entry_r101_devil_matches(model->enemy_entry,actor)&&
      (w(actor+0x2f4)==0x0101u||gh_enemy_transform_takeoff_hit(model))&&
      w(actor+0x17b4)==24&&h(actor+0x54a)&&
      w(actor+0x17ac)==h(actor+0x54a)+24u));
 /* 20BC2C selects 0301 for the lethal Give19 launch before 271D5C
  * queues CORE01. The retained debit and current C1 identify this hit. */
 const int late_launch = state == 0x0301 && !stamp && model->root.size >= 0x17d0 &&
                         ((model->work->room == 0x703 && dependency == 0x21f) ||
                          (model->work->room == 0x804 && dependency == 0x279)) &&
                         gh_enemy_entry_model_has_registered_resource(model) && model->enemy_entry &&
                         gh_late_boss_placement(&model->enemy_entry->request, model->work->room) &&
                         model->enemy_entry->request.object_kind == dependency &&
                         h(actor + 0x2fe) == dependency && !h(actor + 0x54a) && !h(actor + 0x2f6) &&
                         w(actor + 0x17ac) > 0 && w(actor + 0x17ac) <= 20 && w(actor + 0x17b4) == 20 &&
                         h(actor + 0x17ca) == 10 && w(actor + 0x54c) == 0x40400000u &&
                         w(actor + 0x17a4) >= 20 && w(actor + 0x17a8) >= 20;
 /* 271D5C queues the same authored CORE01 AFD26 after the shield's
  * lethal Give19 Take. Authenticate the original recipient and C1;
  * preserve the shared descriptor and critical-bit checks below. */
 const int r803_shield_launch =
     model->work->room == 0x803 && stamp == 2 && state == 0x0301 && model->root.size >= 0x17d0 &&
     gh_enemy_entry_model_has_registered_resource(model) && model->enemy_entry &&
     model->enemy_entry->request.object_kind == 0x244 &&
     model->enemy_entry->request.dependency_kind == 0x21c && h(actor + 0x2fe) == 0x244 &&
     w(actor + 0x564) == 0x21c && !h(actor + 0x54a) && !h(actor + 0x2f6) && w(actor + 0x17ac) > 0 &&
     w(actor + 0x17ac) <= 20 && w(actor + 0x17b4) == 20 && model->motion_owner &&
     gh_actor_motion_matches_enemy_call(model->enemy_entry, model->motion_owner, 2, 1, 0) &&
     model->motion_owner->blend_frames == 10 && !model->motion_owner->flags;
 /* Same original271D5C CORE01/AFD26 after the genuine R802 Take19.
  * Keep the 50C/navigation incoming C1 and exact lethal debit witness. */
 const gh_actor_motion *r802_motion = model->motion_owner;
 const int r802_launch =
     state == 0x0301 && model->root.size >= 0x1978 && r802_motion &&
     gh_r802_take19_binding(&r802_motion->b) && gh_r802_take19_pair(r802_motion, NULL) &&
     r802_motion->b.model == model && model->enemy_entry && !h(actor + 0x54a) && !h(actor + 0x2f6) &&
     actor[0x17c3] <= 1 && w(actor + 0x17ac) > 0 && w(actor + 0x17ac) <= 20 && w(actor + 0x17b4) == 20 &&
     gh_actor_motion_matches_enemy_call(model->enemy_entry, r802_motion, 2, 1, 0) &&
     r802_motion->flags == 2u * actor[0x17c3];
 /* Same271D5C producer on EM44's exchanged22C receiver. Its
  * mirrored114C C1 remains bound across the authenticated lethal debit. */
 const gh_actor_motion *em2c_motion = model->motion_owner;
 const int r803_em2c_launch =
     state == 0x0301 && model->root.size >= 0x1978 && em2c_motion &&
     gh_r803_em2c_take19_binding(&em2c_motion->b) && gh_r803_em2c_take19_pair(em2c_motion, NULL) &&
     em2c_motion->b.model == model && model->enemy_entry && !h(actor + 0x54a) && !h(actor + 0x2f6) &&
     actor[0x17c3] == 1 && w(actor + 0x17ac) > 0 && w(actor + 0x17ac) <= 20 && w(actor + 0x17b4) == 20 &&
     gh_actor_motion_matches_enemy_call(model->enemy_entry, em2c_motion, 2, 1, 0) &&
     em2c_motion->flags == 2;
 /* 271D5C: the original amplified Take19 CORE01 cue. The native
  * quartet keeps its authenticated incoming C1 until the lethal sound. */
 const gh_actor_motion *r501_motion = model->motion_owner;
 const int r501_launch = state == 0x0301 && model->root.size >= 0x1978 && r501_motion &&
                         gh_r501_combat_pair(r501_motion, NULL) && r501_motion->b.model == model &&
                         model->enemy_entry && !h(actor + 0x54a) && !h(actor + 0x2f6) &&
                         w(actor + 0x17ac) > 0 && w(actor + 0x17ac) <= 20 && w(actor + 0x17b4) == 20 &&
                         w(actor + 0x17a4) >= 20 && w(actor + 0x17a8) >= 20;
 /* 271D5C uses the same CORE critical cue for a lethal EM25 Take2E.
  * Retain the original power-ten ledger and its registered DAT. */
 const int r702_fall = model->work->room == 0x702 && state == 2 && !h(actor + 0x2f6) &&
                       model->motion_owner && model->motion_owner->b.model == model &&
                       gh_r702_em25_binding(&model->motion_owner->b) && model->enemy_entry &&
                       gh_enemy_r702_body_retained((const gh_enemy_actor *)model->enemy_entry);
 return (r702_fall || r501_launch || r803_em2c_launch || r802_launch || r803_shield_launch || late_launch ||
         registered_critical_live(v) || registered_room363_critical(v) ||
         registered_amplified_recipient_voice(v) || registered_amplified || transform_amplified ||
         room_actor || arena || r104 || r200 || r100_devil_scenery_voice_actor(v) ||
         ((west_em02 || west_em03) && h(actor + 0x2fe) == 0x202)) &&
        (registered_critical_live(v) || (h(actor + 0x3ac) & 0x100u)) && v->part_index == -1 &&
        !v->requested_bank && v->requested_program == 1 && !v->info.bank && v->info.program == 1 &&
        w(p) == 0x00010000u && w(p + 4) == 0x01310000u && w(p + 8) == 0x272u && w(p + 12) == 0x00220000u &&
        w(p + 16) == 0x007f007fu && w(p + 20) == 0x005a0040u && !w(p + 24) && !w(p + 28) &&
        w(p + 32) == 4 && !w(p + 36) && w(p + 40) == 26 && !w(p + 44);
}
/* The cEm00 blade impact in 109928 queues the original mono CORE AFD row 40. */
static int core_r102_sword_sequence(const struct voice *v)
{
 const uint8_t *p=v->descriptor;
 return r102_player_weapon_impact_source(v)&&!v->requested_bank&&v->requested_program==0x137&&
    !v->info.bank&&v->info.program==0x137&&w(p)==0x01370000u&&w(p+4)==0x01300000u&&
    w(p+8)==0x64u&&w(p+12)==0x00220000u&&w(p+16)==0x007f007fu&&
    w(p+20)==0x005a0040u&&!w(p+24)&&!w(p+28)&&w(p+32)==4u&&
    !w(p+36)&&w(p+40)==40u&&!w(p+44);
}
/* PL00 114608 uses original CORE04 AFD row16 while Roulette is open. */
static int core_roulette_sequence(const struct voice *v)
{
 const gh_actor_model *model=v->model;
 if(!v->source_owner||v->requested_bank||v->requested_program!=4||
    v->info.bank||v->info.program!=4||v->part_index!=-1||
    !model||!model->work||((model->work->room!=0x103&&model->work->room!=0x104&&model->work->room!=0x200)&&
      !r100_player_roulette_source(v,0x2b00))||
    !model->root.bytes||model->root.size<0x300||model->root.original_vtable214!=0x41d220)
  return 0;
 const uint8_t *actor=model->root.bytes,*p=v->descriptor;
 return h(actor+0x2f4)==0x2b00&&actor[0x2f6]==1&&!actor[0x2f7]&&
    h(actor+0x2fe)==0x100&&(h(actor+0x3ac)&0x100u)&&
    w(p)==0x00040000u&&w(p+4)==0x00300000u&&w(p+8)==0x273u&&w(p+12)==0x00220000u&&
    w(p+16)==0x007f007fu&&w(p+20)==0x005a0040u&&!w(p+24)&&!w(p+28)&&
    w(p+32)==4&&!w(p+36)&&w(p+40)==16&&!w(p+44);
}

/* 24F8F0 starts the stereo CORE recoil cue on the standing receiver. */
static int core_heavy_recoil_descriptor(const struct voice *v)
{
 const uint8_t *p=v->descriptor;
 return !v->requested_bank&&v->requested_program==0x2e&&
    !v->info.bank&&v->info.program==0x2e&&w(p)==0x002e0000u&&
    w(p+4)==0x01300000u&&w(p+8)==0x264u&&w(p+12)==0x00220000u&&w(p+16)==0x007f007fu&&
    w(p+20)==0x005a0040u&&!w(p+24)&&!w(p+28)&&w(p+32)==0x00060004u&&
    !w(p+36)&&w(p+40)==10&&!w(p+44);
}
/* The already decoded AFD10 stereo operation is independent of the caller's
 * AI state. Keep its exact original descriptor and registered own-resource
 * grant across pending setup; this does not admit other AFD rows/codecs. */
static int registered_recoil_sequence(const gh_se_voice_engine *s,const struct voice *v)
{
 if(!v->registered_recoil_sequence||!core_heavy_recoil_descriptor(v)||
    !finite_voice_owner(s,v,v->finite_resource,v->finite_resource_bytes))return 0;
 uint8_t descriptor[48];
 return !gh_audio_get_program(s->registry,v->info.bank,v->info.program,0,descriptor)&&
    !memcmp(descriptor,v->descriptor,48);
}
static int core_heavy_recoil_sequence(const gh_se_voice_engine *s,const struct voice *v)
{
 return core_heavy_recoil_descriptor(v)&&
    (heavy_recoil_voice_source(v)||registered_recoil_sequence(s,v));
}

/* Literal EM56 variant9 frame75 CORE10F: retain its owned source. */
static int em56_adx_sequence(const gh_se_voice_engine*s,const struct voice*v)
{
 const uint8_t*p=v->descriptor;
 return v->registered_em56_adx&&!v->direct_request&&v->part_index==-1&&!v->requested_bank&&
  v->requested_program==0x10f&&!v->info.bank&&v->info.program==0x10f&&
  finite_voice_owner(s,v,v->finite_resource,v->finite_resource_bytes)&&
  w(p)==0x010f0000u&&w(p+4)==0x01300000u&&w(p+8)==0x26eu&&w(p+12)==0x220000u&&
  w(p+16)==0x7f007fu&&w(p+20)==0x5a0040u&&!w(p+24)&&!w(p+28)&&
  w(p+32)==4&&!w(p+36)&&w(p+40)==18&&!w(p+44);
}
static const sequence_clip *find_sequence_clip(const char *archive,int16_t bank,int16_t program)
{
 static const sequence_clip clips[]={
  {0x0d,2,1,2,49,100,1,108166,96079,0x0901bb80,0x0200717f},
  {0x32,4,2,1,48,100,1,45454,80692,0x0501bb80,0x02005a71},
  {0x33,6,3,1,48,100,1,30082,53375,0x0501bb80,0x02005a71},
  {0x34,8,4,1,48,100,1,48802,86637,0x0501bb80,0x02005a71},
  {0x35,10,5,1,48,100,1,56218,99818,0x0501bb80,0x02005a71},
  {0x36,12,6,1,49,102,1,44248,78542,0x0501bb80,0x02005a71}
 };
 /* R600 REL145C and OM53 1A7F58 use the actual room AFD/AFS voices.
  * 34 is stereo AFD10 -> AFS5; mount33 is mono AFD14 -> AFS7. */
 static const sequence_clip r600_calls[6] = {
     {0x33, 14, 7, 1, 48, 100, 1, 21136, 37443, 0x0501bb80, 0x02005065},
     {0x34, 10, 5, 2, 48, 100, 1, 160546, 142636, 0x0901bb80, 0x02007f7f},
     /* REL09xx entry and 11CC announcement/alternate. Actual AFD and
      * ADX metadata, including their mono/stereo channel allocation. */
     {0x32, 12, 6, 2, 48, 100, 1, 160474, 142572, 0x0901bb80, 0x02006565},
     {0xbe, 4, 2, 1, 48, 100, 1, 41620, 73870, 0x0501bb80, 0x02006571},
     {0xbf, 6, 3, 1, 48, 100, 1, 41332, 73371, 0x0501bb80, 0x02006571},
     {0xb9, 2, 1, 1, 48, 100, 1, 54490, 96768, 0x0501bb80, 0x02007f7f}};
 static const sequence_clip roulette={4,16,2,2,48,115,0,253952,225044,0x0901bb80,0x02007171};
 static const sequence_clip counter={7,20,2,2,49,112,1,253952,225044,0x05015dc0,0x02007171};
 static const sequence_clip devil_spawn={5,0,0,2,49,114,0,80734,71689,0x09015dc0,0x02007f7f};
 /* CORE06 selects a different AFD row and control word for the same ADX. */
 static const sequence_clip devil_fade={6,2,0,2,49,112,1,80734,71689,0x09015dc0,0x02007f7f};
 static const sequence_clip em56_adx={0x10f,18,1,2,48,110,1,141322,125551,0x09015dc0,0x02007f7f};
 static const sequence_clip em65_adx={0x2b,2,1,2,48,100,0,80338,71345,0x0901bb80,0x02004865};
 /* R702 original REL938/730: AFD6/8 select stereo AFS3/4. */
 static const sequence_clip r702_calls[] = {
     {0xbe, 0, 0, 1, 48, 100, 1, 41620, 73870, 0x0501bb80, 0x0200717f},
     {0xbf, 2, 1, 1, 48, 100, 1, 41332, 73371, 0x0501bb80, 0x0200717f},
     {0x104, 6, 3, 2, 48, 100, 1, 105178, 93409, 0x0901bb80, 0x0200657f},
     {0x106, 8, 4, 2, 48, 100, 1, 136138, 120930, 0x0901bb80, 0x0200657f}};
 /* R802 uses two stereo announcements and a mono gate cue. */
 static const sequence_clip r802_gates[]={
  {0x32,0,0,2,48,100,1,164290,145984,0x0901bb80,0x02007f7f},
  {0x34,2,1,2,48,100,1,199930,177664,0x0901bb80,0x02007f7f},
  {0x36,4,2,1,48,100,1,36814,65341,0x0501bb80,0x02007f7f}
 };
 /* R803/804/805 each start their own stereo ADX member0 at SeCall2:3C.
  * R803 is mode1/flags12 (no equal-priority replacement); the other two
  * are mode0/flags22. Keep their three authored clip lengths distinct. */
 static const sequence_clip r8_boss_intro[]={
  {0x3c,0,0,2,48,100,1,296698,263680,0x0901bb80,0x0200717f},
  {0x3c,0,0,2,48,100,1,486202,432128,0x0901bb80,0x02007f7f},
  {0x3c,0,0,2,48,100,1,467770,415744,0x0901bb80,0x02007f7f}
 };
 /* R201 REL179C calls room program 96 after releasing both guards. */
 static const sequence_clip r201_intro={0x96,8,4,2,48,100,1,288058,256000,0x0901bb80,0x02007f7f};
 /* Original R201 REL1940 machine entrance uses AFD10/AFS5.
  * REL22A0 completion uses AFD2/AFS1 on channel49. */
 static const sequence_clip r201_machine = {0x97, 10,     5,      2,          48,        100,
                                            1,    468562, 416417, 0x0901bb80, 0x02007f7f};
 static const sequence_clip r201_sweep={0x7e,0,0,2,48,100,1,92362,82046,0x0901bb80,0x02007f7f};
 static const sequence_clip r201_complete = {0x0d, 2,     1,     2,          49,        100,
                                             1,    55930, 49664, 0x0901bb80, 0x02007f7f};
 static const sequence_clip r200_catapult={0x32,0,0,2,49,100,1,218578,194212,0x0901bb80,0x02007f7f};
 static const sequence_clip r105_gate={0x32,2,1,1,48,100,1,38992,69209,0x0501bb80,0x02005a71};
 static const sequence_clip critical={1,26,3,2,49,114,1,146902,130514,0x09015dc0,0x0200717f};
 static const sequence_clip r101_gate[]={
  {0x28,2,1,1,48,100,1,42034,74615,0x0501bb80,0x02007f7f},
  {0x29,4,2,2,49,100,1,104530,92838,0x0901bb80,0x0200657f}
 };
 static const sequence_clip r102_gate[]={
  {0x0e,2,1,2,48,100,2,131386,116736,0x0901bb80,0x02007f7f},
  {0x32,6,3,1,49,100,1,42178,74861,0x0501bb80,0x02007f7f},
  {0x33,4,2,1,49,100,1,21136,37443,0x0501bb80,0x02005065}
 };
 /* Scenario REL0670 uses the original R103 room bank's arena calls. */
 static const sequence_clip r103_arena[]={
  {0x0c,0,0,2,48,100,1,156406,138968,0x0901bb80,0x02004865},
  {0x32,2,1,1,49,100,1,32152,57029,0x0501bb80,0x0200657f},
  {0x33,4,2,1,49,100,1,25618,45413,0x0501bb80,0x02007f7f},
  {0x34,6,3,1,49,100,1,19768,35017,0x0501bb80,0x0200657f},
  {0x35,8,4,1,49,100,1,18850,33402,0x0501bb80,0x02007f7f},
  {0x36,10,5,1,50,100,0,46516,82591,0x0501bb80,0x02007f7f},
  {0x37,12,6,2,48,100,1,147982,131484,0x0901bb80,0x02007f7f},
  {0x38,14,7,2,48,100,1,41350,36698,0x0901bb80,0x0200717f},
  {0x39,16,8,1,48,100,1,62266,110561,0x0501bb80,0x02007f7f},
  {0x3a,18,9,1,49,100,1,52474,93153,0x0501bb80,0x02007f7f}
 };
 /* R206's two plates, wave callouts and lever each use a distinct
  * origin program. The plate cue starts on 49, the others on 48. */
 static const sequence_clip r206_events[]={
  {0x0e, 0,0,2,49,100,1,131386,116736,0x0901bb80,0x02007f7f},
  {0x32, 6,3,2,48,100,1,102298, 90880,0x0901bb80,0x02007171},
  {0x33, 8,4,2,48,100,1, 66298, 58880,0x0901bb80,0x02007171},
  {0xba,10,5,1,48,100,1, 35068, 62221,0x0501bb80,0x02007f7f}
 };
 /* Original R508 bridge global1F/20, AFD rows0/2 and real mono ADX0/1. */
 static const sequence_clip r508_bridge[]={
  {0x1f,0,0,1,48,100,1,78484,139403,0x0501bb80,0x02007f7f},
  {0x20,2,1,1,49,100,1,39622,70333,0x0501bb80,0x02007f7f}
 };
 static const sequence_clip em08_guard={31,0,0,1,48,100,0,44374,78780,0x0501bb80,0x02005065};
 static const sequence_clip em0b_projectile={0x23,0,0,1,48,100,0,65326,116013,0x0501bb80,0x02005065};
 static const sequence_clip om350_burst={0x92,4,4,2,48,100,1,70438,62531,0x0901bb80,0x02004865};
 static const sequence_clip sword={0x137,40,10,1,48,100,1,24484,43408,0x0501bb80,0x0200657f};
 static const sequence_clip recoil={0x2e,10,1,2,48,100,1,141322,125551,0x0901bb80,0x02007f7f};
 if(!bank&&program==0x2e&&!strcmp(archive,"se/core.afs"))return &recoil;
 if(!bank&&program==0x137&&!strcmp(archive,"se/core.afs"))return &sword;
 if(!bank&&program==1&&!strcmp(archive,"se/core.afs"))return &critical;
 if(!bank&&program==4&&!strcmp(archive,"se/core.afs"))return &roulette;
 if(!bank&&program==7&&!strcmp(archive,"se/core.afs"))return &counter;
 if(!bank&&program==5&&!strcmp(archive,"se/core.afs"))return &devil_spawn;
 if(!bank&&program==6&&!strcmp(archive,"se/core.afs"))return &devil_fade;
 if(!bank&&program==0x10f&&!strcmp(archive,"se/core.afs"))return &em56_adx;
 if (bank > 0 && program == 38 && !strcmp(archive, "se/em6a.afs")) {
   static const sequence_clip a8 = {38, 0, 0, 2, 48, 100, 0, 153778, 136624, 0x0901bb80, 0x02005a71};
   return &a8;
 }
 if(bank>0&&program==31&&!strcmp(archive,"se/em08.afs"))return &em08_guard;
 if(bank>0&&program==0x23&&!strcmp(archive,"se/em0b.afs"))return &em0b_projectile;
 if (bank > 0 && program == 0x40 && !strcmp(archive, "se/em60.afs")) {
   static const sequence_clip heavy22 = {0x40, 0, 0, 2, 48, 100, 0, 142294, 126404, 0x0901bb80, 0x02005a71};
   return &heavy22;
 }
 if (bank > 0 && program == 0x26 && !strcmp(archive, "se/em52.afs")) {
   static const sequence_clip signal = {0x26, 0, 0, 2, 48, 100, 0, 91498, 81256, 0x0901bb80, 0x0200485a};
   return &signal;
 }
 if(bank==1&&program==0x2b&&!strcmp(archive,"se/em65.afs"))return &em65_adx;
 if(bank!=2)return NULL;
 if (!strcmp(archive, "se/r301.afs")) {
   static const sequence_clip mast = {0x32, 2, 2, 2, 48, 100, 1, 318550, 283098, 0x0901bb80, 0x02007f7f};
   return program == 0x32 ? &mast : NULL;
 }
 /* R501 REL1D9C failure cut calls SeCall(2,32,-1,-1,0,0).
  * SES32 is an SDK sequence, not the unrelated internal sample0.
  * Original AFD0 -> stereo AFS0: 459922 bytes,408765 frames at48k. */
 if (!strcmp(archive, "se/r501.afs")) {
   static const sequence_clip failure = {0x32, 0, 0, 2, 48, 100, 1, 459922, 408765, 0x0901bb80, 0x0200717f};
   return program == 0x32 ? &failure : NULL;
 }
 /* R507 REL0428/06C8: the original room-origin ambush sequence.
  * Own SES AFD0 -> stereo AFS0, 192512 frames at48k. */
 if (!strcmp(archive, "se/r507.afs")) {
   static const sequence_clip ambush = {0x32, 0, 0, 2, 48, 100, 1, 216634, 192512, 0x0901bb80, 0x02007f7f};
   return program == 0x32 ? &ambush : NULL;
 }
 if(!strcmp(archive,"se/r601.afs"))return program==0x92?&om350_burst:NULL;
 /*R701 REL7C0..A98 SeCall2:104 owns its own AFS3. Its SES104,AFD6,
  *stereo ADX105178 bytes/93409 samples match R702's literal104 profile. */
 if (!strcmp(archive, "se/r700.afs")) {
   /* REL1378 starts the second tower scroll with 2:FF. Area13 uses
    * 2:101 after player control returns. Both use paired AFD rows. */
   static const sequence_clip tower[] = {
       {0xff, 2, 1, 2, 48, 100, 1, 659002, 585728, 0x0901bb80, 0x02007f7f},
       {0x101, 4, 2, 2, 49, 100, 1, 180922, 160763, 0x0901bb80, 0x0200657f}};
   return program == 0xff ? tower : program == 0x101 ? tower + 1 : NULL;
 }
 if (!strcmp(archive, "se/r701.afs")) {
   /*Original R701 REL gate message tail calls2:28 for each incomplete
    *seal and2:29 for the last. Own AFD0/2 and AFS0/1, not PCM slots. */
   static const sequence_clip seals[] = {
       {0x28, 0, 0, 1, 48, 100, 1, 42034, 74615, 0x0501bb80, 0x02007f7f},
       {0x29, 2, 1, 2, 49, 100, 1, 104530, 92838, 0x0901bb80, 0x0200657f}};
   return program == 0x104 ? r702_calls + 2 : program == 0x28 ? seals : program == 0x29 ? seals + 1 : NULL;
 }
 if (!strcmp(archive, "se/r702.afs")) {
   for (unsigned i = 0; i < sizeof(r702_calls) / sizeof(*r702_calls); i++)
     if (r702_calls[i].program == program)
       return r702_calls + i;
   return NULL;
 }
 /* R800 REL 328 starts the gondola with a centered mono ADX call. */
 if (!strcmp(archive, "se/r800.afs")) {
   static const sequence_clip gondola = {0x10e, 0, 0, 1, 48, 100, 1, 48442, 86016, 0x0501bb80, 0x02007f7f};
   return program == 0x10e ? &gondola : NULL;
 }
 if(!strcmp(archive,"se/r802.afs")){
  for(unsigned i=0;i<sizeof(r802_gates)/sizeof(r802_gates[0]);++i)
   if(r802_gates[i].program==program)return r802_gates+i;
  return NULL;
 }
 if(!strcmp(archive,"se/r803.afs"))return program==0x3c?r8_boss_intro:NULL;
 if(!strcmp(archive,"se/r804.afs"))return program==0x3c?r8_boss_intro+1:NULL;
 if(!strcmp(archive,"se/r805.afs"))return program==0x3c?r8_boss_intro+2:NULL;
 /* 1BD85C Door2 opening and R408 REL77C bridge. Both clips are
  * stereo at 48 kHz, but only the door descriptor has position mode 2. */
 if (!strcmp(archive, "se/r408.afs")) {
   static const sequence_clip door = {0xba, 2, 1, 2, 48, 100, 1, 162994, 144832, 0x0901bb80, 0x02007f7f};
   static const sequence_clip bridge = {0x32, 0, 0, 2, 48, 100, 1, 186106, 165376, 0x0901bb80, 0x0200717f};
   return program == 0xba ? &door : program == 0x32 ? &bridge : NULL;
 }
 if(!strcmp(archive,"se/r206.afs")){
  for(unsigned i=0;i<sizeof r206_events/sizeof *r206_events;i++)
   if(program==r206_events[i].program)return &r206_events[i];
  return NULL;
 }
 if(!strcmp(archive,"se/r508.afs"))return program>=0x1f&&program<=0x20?r508_bridge+(program-0x1f):NULL;
 if(!strcmp(archive,"se/r103.afs")){
  for(unsigned i=0;i<sizeof(r103_arena)/sizeof(r103_arena[0]);++i)
   if(r103_arena[i].program==program)return r103_arena+i;
  return NULL;
 }
 if(!strcmp(archive,"se/r101.afs"))
  return program>=0x28&&program<=0x29?r101_gate+(program-0x28):NULL;
 if(!strcmp(archive,"se/r200.afs"))return program==0x32?&r200_catapult:NULL;
 if(!strcmp(archive,"se/r201.afs"))return program==0x96?&r201_intro:program==0x97?&r201_machine:program==0x0d?&r201_complete:program==0x7e?&r201_sweep:NULL;
 if(!strcmp(archive,"se/r105.afs"))return program==0x32?&r105_gate:NULL;
 if(!strcmp(archive,"se/r600.afs"))return program==0x33?r600_calls:program==0x34?r600_calls+1:
   program==0x32?r600_calls+2:program==0xbe?r600_calls+3:program==0xbf?r600_calls+4:
   program==0xb9?r600_calls+5:NULL;
 if(!strcmp(archive,"se/r102.afs")){
  if(program==0x0e)return r102_gate;
  if(program==0x32)return r102_gate+1;
  if(program==0x33)return r102_gate+2;
  return NULL;
 }

 if(strcmp(archive,"se/r100.afs"))return NULL;
 for(unsigned i=0;i<sizeof(clips)/sizeof(clips[0]);i++)if(clips[i].program==program)return clips+i;
 return NULL;
}

static uint32_t sequence_clip_rate(const struct voice *v)
{
 return !v->info.bank&&(v->info.program==5||v->info.program==6)?24000u:48000u;
}

static int sequence_profile_mode(const sequence_clip *clip,const uint8_t p[48],unsigned position_mode,unsigned duplicate_age)
{
 return w(p+4)==(((uint32_t)clip->group_size_minus_one<<24)|((uint32_t)clip->first_channel<<16))&&
  w(p+8)==(position_mode|clip->priority)&&w(p+0xc)==0x00220000&&
  w(p+0x10)==0x007f007f&&w(p+0x14)==0x005a0040&&!w(p+0x18)&&!w(p+0x1c)&&
  w(p+0x20)==((duplicate_age<<16)|4u)&&!w(p+0x24)&&w(p+0x28)==clip->row&&!w(p+0x2c);
}

/* Exact room-origin descriptors; this does not admit an attached producer
 * or broaden the established mode/duplicate profile for other ADX clips. */
static int r8_boss_origin_profile(const char*archive,const uint8_t p[48])
{
 const int first=!strcmp(archive,"se/r803.afs");
 return (first||!strcmp(archive,"se/r804.afs")||!strcmp(archive,"se/r805.afs"))&&
  w(p)==0x003c0002u&&w(p+4)==0x01300000u&&w(p+8)==(first?0x164u:0x64u)&&
  w(p+12)==(first?0x00120000u:0x00220000u)&&w(p+16)==0x007f007fu&&
  w(p+20)==0x005a0040u&&!w(p+24)&&!w(p+28)&&w(p+32)==4u&&
  !w(p+36)&&!w(p+40)&&!w(p+44);
}

static int sequence_profile(const sequence_clip *clip,const uint8_t p[48])
{return sequence_profile_mode(clip,p,0x200u,3);}

/* R601's authored SEQ92 is AFD4/AFS4, a stereo SDK sequence. The
 * same registered350 resource/part1 witness survives deferred submission. */
/* Subtype4's direct1BB7C8 call, captured at reservation. Later PCM/ADX
 * submission follows the projectile's own registry/resource, not old AI. */
static int r203_em0b_projectile_live(const struct voice*v)
{
 const gh_om_factory*f=NULL;const gh_om_object*o=gh_om3be_em0b_registered_owner(v->model,&f);
 return o&&f==v->object_factory&&o->handle==v->object_handle&&
  o->resource.bytes==v->em0b_projectile_resource.bytes&&o->resource.file_extent==v->em0b_projectile_resource.file_extent&&
  same_finite_source(&o->resource.source,&v->em0b_projectile_resource.source);
}
#include "se_voice_r302_signal8f_adx.inc"
static const sequence_clip *em60_heavy22_adx(const gh_se_voice_engine *s, const struct voice *v)
{
  if (!v->registered_em60_heavy22 || v->requested_bank < 1 || v->info.bank != v->requested_bank ||
      v->requested_program != 0x40 || v->info.program != 0x40 || v->variants || v->direct_request ||
      v->part_index != -1 || !v->finite_source_known || !v->finite_source.owner || !v->finite_resource ||
      gh_game_objects_validate_source(v->finite_source.owner, &v->finite_source, v->finite_resource,
                                      v->finite_resource_bytes))
    return NULL;
  const uint8_t *d = v->descriptor;
  const char *path = NULL;
  if (gh_audio_external_path(s->registry, v->info.bank, &path) || !path || strcmp(path, "se/em60.afs") ||
      w(d) != ((uint32_t)0x40 << 16 | (uint16_t)v->info.bank) || w(d + 4) != 0x00300000u ||
      w(d + 8) != 0x264 || w(d + 12) != 0x220000 || w(d + 16) != 0x7f007f || w(d + 20) != 0x5a0040 ||
      w(d + 24) || w(d + 28) || w(d + 32) != 5 || w(d + 36) || w(d + 40) || w(d + 44))
    return NULL;
  return find_sequence_clip(path, v->info.bank, 0x40);
}
static const sequence_clip*r203_em0b_shot_clip(const gh_se_voice_engine*s,const struct voice*v)
{
 if(!v->registered_em0b_projectile||!v->direct_request||v->part_index!=-1||v->info.bank<1||
    v->requested_bank!=v->info.bank||v->requested_program!=0x23||v->info.program!=0x23||v->variants)return NULL;
 if(v->em0b_projectile_detached){if(v->model)return NULL;}
 else if(!r203_em0b_projectile_live(v))return NULL;
 const char*path=NULL;const uint8_t*d=v->descriptor;
 if(gh_audio_external_path(s->registry,v->info.bank,&path)||strcmp(path,"se/em0b.afs")||
    w(d)!=((uint32_t)0x23<<16|(uint16_t)v->info.bank)||w(d+4)!=0x00300000||w(d+8)!=0x264||
    w(d+12)!=0x220000||w(d+16)!=0x7f007f||w(d+20)!=0x5a0040||w(d+24)||w(d+28)||
    w(d+32)!=5||w(d+36)||w(d+40)||w(d+44))return NULL;
 return find_sequence_clip(path,v->info.bank,0x23);
}

#include "se_voice_r704_adx.inc"

/* Original A8 local26: EM6A AFD0/1 share its real stereo member0.
 * Playback retains the captured source epoch after the own C1 advances. */
static const sequence_clip *r801_a8_adx_clip(const gh_se_voice_engine *s, const struct voice *v)
{
  if (!v->registered_r801_a8 || v->requested_program != 38 || v->info.program != 38 ||
      !r801_a8_voice_parameters(s, v, NULL) || !r801_a8_voice_live(v, v->sequence_resource, 1492672u))
    return NULL;
  const char *path = NULL;
  if (gh_audio_external_path(s->registry, v->info.bank, &path) || strcmp(path, "se/em6a.afs"))
    return NULL;
  for (unsigned i = 0; i < 2; i++) {
    gh_sound_span afd;
    uint64_t offset, bytes;
    if (gh_audio_external_sample(s->registry, v->info.bank, i, &afd, &offset, &bytes) || afd.size != 32 ||
        bytes != 153778 || w(afd.data) != i || w(afd.data + 4) || w(afd.data + 8) != 0x0901bb80u ||
        w(afd.data + 12) != 0x02005a71u || w(afd.data + 16) || w(afd.data + 20) || w(afd.data + 24) ||
        w(afd.data + 28))
      return NULL;
  }
  return find_sequence_clip(path, v->info.bank, 38);
}
static const sequence_clip *r203_guard_adx_clip(const gh_se_voice_engine *s, const struct voice *v)
{
  const char *path = NULL;
  if (!v->registered_r203_guard_adx || !partner_guard_adx(v, NULL) ||
      !finite_voice_owner(s, v, v->finite_resource, v->finite_resource_bytes) ||
      gh_audio_external_path(s->registry, v->info.bank, &path) || strcmp(path, "se/em08.afs"))
    return NULL;
  return find_sequence_clip(path, v->info.bank, v->info.program);
}

static const sequence_clip*om350_adx_clip(const gh_se_voice_engine*s,const struct voice*v)
{
 if(!om350_voice_live(v)||v->requested_program!=0x92||v->info.program!=0x92||v->variants)return NULL;
 const char*path=NULL;if(gh_audio_external_path(s->registry,2,&path)||strcmp(path,"se/r601.afs"))return NULL;
 const sequence_clip*clip=find_sequence_clip(path,2,0x92);
 return clip&&w(v->descriptor)==0x00920002u&&sequence_profile_mode(clip,v->descriptor,0,3)?clip:NULL;
}
static const sequence_clip *r201_machine_adx_clip(const gh_se_voice_engine *s, const struct voice *v)
{
  const gh_om_factory *factory = NULL;
  const char *path = NULL;
  if (!v || v->registered_r201_machine != 1 || v->direct_request || v->part_index != 5 ||
      v->requested_bank != 2 || v->info.bank != 2 || v->requested_program != 0x7e ||
      v->info.program != 0x7e || v->variants || !r201_machine_voice_owner(v, &factory) ||
      gh_audio_external_path(s->registry, 2, &path) || strcmp(path, "se/r201.afs"))
    return NULL;
  const sequence_clip *clip = find_sequence_clip(path, 2, 0x7e);
  return clip && w(v->descriptor) == 0x007e0002u && sequence_profile(clip, v->descriptor) ? clip : NULL;
}

/* R103 REL0448 attaches each original line to its authored arena stamp. */
/* REL3358 uses positioned SeCall on the real OL416 mast. The issued
 * packet is independent of that model once the ADX has entered the queue. */
static const sequence_clip *r301_positioned_adx_clip(const gh_se_voice_engine *s, const struct voice *v)
{
  if (!v->registered_r301_positioned || v->model || v->source_owner || v->part_index != -1 ||
      v->requested_bank != 2 || v->info.bank != 2 || v->requested_program != 0x32 ||
      v->info.program != 0x32 || w(v->descriptor) != 0x00320002u)
    return NULL;
  const char *path = NULL;
  if (gh_audio_external_path(s->registry, 2, &path) || strcmp(path, "se/r301.afs"))
    return NULL;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(1099511628211);
  uint8_t current[48];
  if (hash != UINT64_C(0x747101a5fc6fc9fd) || gh_audio_get_program(s->registry, 2, 0x32, 0, current) ||
      memcmp(current, v->descriptor, 48))
    return NULL;
  return find_sequence_clip(path, 2, 0x32);
}
static const sequence_clip *r103_dialogue_clip(const gh_se_voice_engine *s,const struct voice *v)
{
 const int program=v->info.program;
 const uint8_t *actor=r103_voice_actor(v,15);
 if(!actor||v->requested_bank!=2||
    v->info.bank!=2||(program!=0x39&&program!=0x3a)||v->requested_program!=program)
  return NULL;
 const unsigned index=(unsigned)program-0x39;
 if(h(actor+0x640)!=index||w(actor+0x564)!=0x214u+index)
  return NULL;
 const char *path=NULL;
 if(gh_audio_external_path(s->registry,2,&path)||strcmp(path,"se/r103.afs"))return NULL;
 const sequence_clip *clip=find_sequence_clip(path,2,(int16_t)program);
 const uint32_t descriptor_key=((uint32_t)program<<16)|2u;
 return clip&&w(v->descriptor)==descriptor_key&&sequence_profile(clip,v->descriptor)?clip:NULL;
}

static gh_voice_status sequence_prepare(gh_se_voice_engine *s,struct voice *v)
{
 const sequence_audio *config=&s->sequence;
 gh_sound_span afd;
 uint64_t offset,bytes;
 const char *path=NULL;
 if(gh_audio_external_path(s->registry,v->info.bank,&path))return unsupported(s,0x373d90);
 const sequence_clip *clip=find_sequence_clip(path,v->info.bank,v->info.program);
 const unsigned selected_row = v->wet_selection_known && v->wet_selection.external
                                   ? v->wet_selection.external_index28
                               : clip ? clip->row
                                      : 0;
 if (!clip || v->info.sample_slot != selected_row || v->external_channels != clip->channels ||
     gh_audio_external_sample(s->registry, v->info.bank, selected_row, &afd, &offset, &bytes))
   return unsupported(s, 0x373d90);
 const uint8_t *source=afd.data;
 /* CORE04 row 16 and CORE07 row 20 use the same original ADX
  * member but distinct AFD control words. */
 const int roulette=v->info.bank==0&&v->info.program==4;
 if(afd.size!=32||h(source)!=selected_row||h(source+2)!=clip->member||
    w(source+4)!=(roulette?0x00020000u:0u)||
    w(source+8)!=clip->format||w(source+12)!=clip->level||
    w(source+16)!=(!v->info.bank&&clip->channels==2&&v->info.program!=4&&v->info.program!=5&&clip->program!=0x2e?1u:0u)||w(source+20)||w(source+24)||w(source+28)||
    bytes!=clip->bytes)
  return unsupported(s,0x373298);

 size_t index;
 if(gh_disc_find(config->disc,path,&index))return unsupported(s,0x32bb48);
 uint8_t *encoded=malloc((size_t)bytes);
 if(!encoded)return GH_VOICE_MEMORY;
 if(gh_disc_read(config->disc,index,offset,encoded,(size_t)bytes)){
  free(encoded);
  return unsupported(s,0x32bb48);
 }
 gh_adx_decoder *decoder=NULL;
 gh_adx_info info;
 gh_adx_error error=gh_adx_open(encoded,(size_t)bytes,&config->key,&decoder);
 if(!error)error=gh_adx_inspect(decoder,&info);
 const int looped_core=v->info.bank==0&&(v->info.program==4||v->info.program==7);
 const uint32_t source_rate=sequence_clip_rate(v);
 if(error||info.channels!=clip->channels||info.sample_rate!=source_rate||info.sample_count!=clip->frames||
    (looped_core?(!info.loop_enabled||info.loop_start!=8448||info.loop_end!=222256||
              info.data_offset!=736):info.loop_enabled)){
  gh_adx_close(decoder);
  free(encoded);
  return unsupported(s,0x32bb48);
 }
 int16_t *samples=malloc((size_t)clip->frames*clip->channels*sizeof(*samples));
 if(!samples){
  gh_adx_close(decoder);
  free(encoded);
  return GH_VOICE_MEMORY;
 }
 size_t decoded;
 error=clip->channels==2?gh_adx_decode(decoder,samples,clip->frames,&decoded):
       gh_adx_decode_mono(decoder,samples,clip->frames,&decoded);
 gh_adx_close(decoder);
 free(encoded);
 if(error||decoded!=clip->frames){
  free(samples);
  return unsupported(s,0x32bb48);
 }
 /* 373D90 enables the verified ADX repeat with 32B188 before memory start. */
 v->pcm=(gh_adpcm_pcm){.samples=samples,.frames=clip->frames,.source_bytes=(size_t)bytes,
    .loop_first=looped_core?info.loop_start:0,.loop_frames=looped_core?info.loop_end-info.loop_start:0};
 v->info.frames=clip->frames;
 /* 37C6A0 scales descriptor level 127 by the authored AFD weight.
  * 37D3C8 uses the existing SE mixer before the separate 373FF0 gain. */
 const unsigned level=h(v->descriptor+0x10)*source[12]/127u;
 v->base_gain=(uint16_t)((uint32_t)s->mix.se_level_q8*(level<<8)/0x7f00u);
 v->info.level_q14=v->base_gain/2u;
 return GH_VOICE_OK;
}

static gh_voice_status sequence_gain(gh_se_voice_engine *s,const struct voice *v,float *gain)
{
 const gh_sound_control *control=s->sequence.control;
 if(!control||!control->initialized||control->output_mode!=1)return unsupported(s,0x3756f0);
 const float master=sound_float(control->gain_bits[1]), category=sound_float(control->gain_bits[4]);
 if(!isfinite(master)||!isfinite(category)||master<0||master>127||category<0||category>127)
  return unsupported(s,0x373ff0);
 unsigned base=v->base_gain;
 if((v->source_owner || v->registered_r301_positioned) && v->external_channels && v->info.position_mode==2){
  const char *path=NULL;
  if(gh_audio_external_path(s->registry,v->info.bank,&path))return unsupported(s,0x373d90);
  const sequence_clip *clip=find_sequence_clip(path,v->info.bank,v->info.program);
  if(!clip)return unsupported(s,0x373d90);
  /* 37C6A0 scales the position-adjusted 7-bit command by the authored AFD level. */
  const unsigned level=v->spatial_gain*(clip->level&0xffu)/127u;
  base=(unsigned)s->mix.se_level_q8*(level<<8)/0x7f00u;
 }
 const unsigned weight=(base*(unsigned)v->info.stop_current/0x7f00u)>>8;
 volatile float a=(float)weight*master,b=a/127.0f,c=b*category,d=c/127.0f;
 const unsigned index=(unsigned)(d<127.0f?d:127.0f);
 volatile float exponent=(float)s->sequence.decibels[index]/200.0f;
 *gain=powf(10.0f,exponent);
 return GH_VOICE_OK;
}

void gh_se_voice_destroy(gh_se_voice_engine *s){if(s){for(int i=0;i<64;++i)if(s->voices[i].used)drop(s,i,1);free(s);}}
static void origin_publish(gh_se_voice_engine *s,unsigned slot,const uint8_t *p,
 struct voice *candidate,uint32_t *handle)
{
 if(!++s->serial)++s->serial;
 candidate->info.original_handle=s->serial;
 candidate->next=s->head;
 candidate->used=1;
 candidate->priority=p[8];
 candidate->group_first=p[6];
 candidate->group_count=p[7]+1;
 candidate->replace_equal=(p[0xe]&0x20u)!=0;
 s->voices[slot]=*candidate;
 s->head=(int)slot;
 *handle=s->serial;
}

static int origin_duplicate(const gh_se_voice_engine *s,int16_t bank,int16_t program,unsigned age)
{
 if(!age)return 0;
 for(int j=s->head;j!=-1;j=s->voices[j].next){
  const struct voice *v=&s->voices[j];
  if(v->info.bank==bank&&v->info.program==program&&
     (v->ee_age<=age||v->ee_age>=UINT32_C(0x80000000)))return 1;
 }
 return 0;
}

static int rank_origin_descriptor(unsigned program,const uint8_t *p)
{
 const unsigned sample=program==0x38?39u:program==0x36?38u:37u;
 const uint32_t behavior=program==0x35?0x00030105:0x00030005;
 return h(p+4)==sample&&w(p+6)==0x00680126u&&h(p+0xe)==0x21&&
   w(p+0x10)==0x006e006eu&&w(p+0x14)==0x005a0040u&&w(p+0x18)==0x0080ff80u&&
   !h(p+0x1c)&&w(p+0x20)==behavior&&!w(p+0x24)&&h(p+0x28)==0xffffu&&
   !h(p+0x2a)&&!w(p+0x2c);
}

gh_voice_status gh_se_voice_request_rank_origin(gh_se_voice_engine *s,unsigned program,
 gh_game_mt *random,uint32_t *handle)
{
 if(!s||!random||!handle)return GH_VOICE_ARGUMENT;
 *handle=0;
 s->frontier=0;
 if(program!=0x35&&program!=0x38)return unsupported(s,0x2cb8a0);
 if(!s->origin_scene_bound)return unsupported(s,0x2cae10);
 if(s->mix.system_flags&0x08000040)return unsupported(s,0x2ce588);
 unsigned slot=0;
 for(;slot<64&&s->voices[slot].used;++slot){}
 if(slot==64)return GH_VOICE_OK;

 uint8_t p[48];
 if(gh_audio_get_program(s->registry,0,(int16_t)program,0,p)!=GH_AUDIO_OK)
  return unsupported(s,0x374cb8);
 if(!rank_origin_descriptor(program,p))return unsupported(s,0x2cdff0);
 gh_game_mt next=*random;
 if(program==0x35){
  uint32_t draw;
  if(gh_game_mt_next_0030f348(&next,&draw))return unsupported(s,0x31cfe0);
  program+=draw&1u;
  if(gh_audio_get_program(s->registry,0,(int16_t)program,0,p)!=GH_AUDIO_OK)
   return unsupported(s,0x374cb8);
  if(!rank_origin_descriptor(program,p))return unsupported(s,0x2cdff0);
 }
 if(origin_duplicate(s,0,(int16_t)program,p[0x22])){
  *random=next;
  return GH_VOICE_OK;
 }
 gh_sound_span descriptor,tail;
 if(gh_audio_sample_at(s->registry,0,h(p+4),&descriptor,&tail)!=GH_AUDIO_OK||
    descriptor.size!=16||w(descriptor.data+4)!=(program==0x38?18000u:16000u)||
    w(descriptor.data+8)!=0x5fc080ffu||w(descriptor.data+12))
  return unsupported(s,0x35fc);
 struct voice candidate={0};
 gh_voice_status status=prepare_pcm(s,0,(int16_t)program,p,&candidate);
 if(status)return status;
 memcpy(candidate.descriptor,p,sizeof candidate.descriptor);
 candidate.info.pitch_q12=0;
 *random=next;
 origin_publish(s,slot,p,&candidate,handle);
 return GH_VOICE_OK;
}

static gh_voice_status request_origin_body(gh_se_voice_engine *s,int16_t bank,int16_t program,int16_t arg3,int16_t arg4,uint32_t flags,int32_t delay,uint32_t *handle,const gh_actor_model*rock_model)
{
 uint8_t p[48];gh_voice_status result;unsigned i;struct voice candidate={0};
 if(!s || !handle)return GH_VOICE_ARGUMENT;*handle=0;s->frontier=0;
 int title=bank==2&&(program==0||(program>=10&&program<=12)||program==15);
 const int gate_loop=bank==2&&program==0x10;
 const int gate_close=bank==2&&program==0x11;
 const char *archive=NULL;
 const sequence_clip *sequence=NULL;
 if(s->sequence.disc&&bank==2&&!gh_audio_external_path(s->registry,bank,&archive))
  sequence=find_sequence_clip(archive,bank,program);
 const int rock_origin=rock_model&&bank==2&&(program==0x91||program==0x92)&&rock_model->work&&
  rock_model->work->room==0x206&&gh_om35e_origin_request(rock_model,program)&&r206_rock_bank(s->registry);
 if(rock_model&&!rock_origin)return unsupported(s,0x2cb8a0);
 if(rock_origin){candidate.registered_r206_rock=2;candidate.requested_bank=2;candidate.requested_program=program;}
 const int r806=bank==2&&program==0x109&&!archive&&r806_internal_bank(s->registry);
 const int empty_load=bank==0&&program==0x122;
 const char *ship_path = NULL;
 const int ship_cue = ((bank == 0 && (program == 0x104 || program == 0x5b)) ||
                       (bank == 2 && (program == 0x50 || program == 0xf0 || program == 0xf1))) &&
                      !gh_audio_external_path(s->registry, 2, &ship_path) && ship_path &&
                      !strcmp(ship_path, "se/r501.afs");
 const int results_count=bank==0&&program==0x165;
 const int r101_side_door=bank==2&&program==3&&archive&&!strcmp(archive,"se/r101.afs");
 const int r201_unlock=bank==2&&program==0x14&&archive&&!strcmp(archive,"se/r201.afs");
 const int r204_unlock=bank==2&&program==0x14&&!archive&&r204_internal_bank(s->registry);
 const int r205_unlock=bank==2&&program==0x14&&archive&&!strcmp(archive,"se/r205.afs");
 const int r205_lever=bank==2&&program==0x0e&&archive&&!strcmp(archive,"se/r205.afs");
 const int r300_unlock=bank==2&&program==0x14&&archive&&!strcmp(archive,"se/r300.afs");
 const int r303_unlock=bank==2&&program==0x14&&archive&&!strcmp(archive,"se/r303.afs");
 const int r304_unlock=bank==2&&program==0x14&&archive&&!strcmp(archive,"se/r304.afs");
 const int r304_motor = bank == 2 && program == 0x85 && archive && !strcmp(archive, "se/r304.afs");
 const int r301_room = bank == 2 && archive && !strcmp(archive, "se/r301.afs");
 /* Door2 1BD85C still submits BA. R301.SES ends at B2. The
  * original missing-program return creates no voice or MT draw. */
 if (r301_room && program == 0xba && arg3 == -1 && arg4 == -1 && !flags && !delay &&
     gh_audio_get_program(s->registry, bank, program, 0, p) == GH_AUDIO_BOUNDS)
   return GH_VOICE_OK;
 /* R302 REL9B0 opens the realOL0A through1BD85C. Its original
  * room BA exists but is disabled; 374CB8 returns before creating a
  * voice, duplicate selection, random pitch or PCM request. */
 if (bank == 2 && program == 0xba && archive && !strcmp(archive, "se/r302.afs") && arg3 == -1 &&
     arg4 == -1 && !flags && !delay) {
   gh_sound_span r302_programs = {0}, r302_sys = {0}, r302_samples = {0}, r302_afd = {0};
   static const uint8_t r302_disabled_ba[48] = {[15] = 0x80, [40] = 0xff, [41] = 0xff};
   if (!gh_audio_bank_views(s->registry, 2, &r302_programs, &r302_sys, &r302_samples, &r302_afd) &&
       r302_programs.data && r302_programs.size >= 0x20u + 0xbbu * 48u && w(r302_programs.data) == 0xd2u &&
       w(r302_programs.data + 4) == 0x20u &&
       !memcmp(r302_programs.data + 0x20u + 0xbau * 48u, r302_disabled_ba, 48) &&
       gh_audio_get_program(s->registry, 2, 0xba, 0, p) == GH_AUDIO_DISABLED)
     return GH_VOICE_OK;
 }
 /* R600 REL0Axx requests BA, but its actual SES record is disabled.
  * 374CB8 returns before any voice, random draw or native completion wait. */
 if (bank == 2 && program == 0xba && archive && !strcmp(archive, "se/r600.afs") && arg3 == -1 &&
     arg4 == -1 && !flags && !delay) {
   gh_sound_span programs = {0}, sys = {0}, samples = {0}, afd = {0};
   static const uint8_t disabled[48] = {[15] = 0x80, [40] = 0xff, [41] = 0xff};
   if (!gh_audio_bank_views(s->registry, 2, &programs, &sys, &samples, &afd) && programs.data &&
       programs.size == 9728u && w(programs.data) == 0xc4u && w(programs.data + 4) == 0x20u &&
       !memcmp(programs.data + 0x20u + 0xbau * 48u, disabled, 48) &&
       gh_audio_get_program(s->registry, 2, 0xba, 0, p) == GH_AUDIO_DISABLED)
     return GH_VOICE_OK;
   return unsupported(s, 0x374cb8);
 }
 const int r301_motor = r301_room && program == 0x85;
 const int bridge_wobble=bank==2&&program==0x1e&&archive&&!strcmp(archive,"se/r508.afs");
 const int r206_lever=bank==2&&program==0x85&&r206_rock_bank(s->registry);
 const int r205_motor=bank==2&&program==0x85&&archive&&!strcmp(archive,"se/r205.afs");
 const int r600_wave_pcm=bank==2&&(program==0xc0||program==0xc1)&&archive&&!strcmp(archive,"se/r600.afs");
 const int wave_arrival=r600_wave_pcm||(bank==2&&(program==0xc0||program==0xc1)&&archive&&!strcmp(archive,"se/r702.afs"));
 const int r600_unlock=bank==2&&program==0x14&&archive&&!strcmp(archive,"se/r600.afs");
 /* R506 REL0690 requests2:14(-1,-1,0,0), the native unlock SE.
  * Its own SES sample0 is internal ADPCM even though the bank has AFS. */
 const int r506_unlock = bank == 2 && program == 0x14 && archive && !strcmp(archive, "se/r506.afs");
 const int r501_motor = bank == 2 && program == 0x85 && archive && !strcmp(archive, "se/r501.afs");
 const int lever_motor = r301_motor || r304_motor || r205_motor || r206_lever || r501_motor;
 const int stage2_unlock = lever_motor || r506_unlock || r201_unlock || r204_unlock || r205_unlock || r300_unlock ||
                           r303_unlock || r304_unlock || r600_unlock ||
                           (bank == 2 && program == 0x14 && archive && !strcmp(archive, "se/r200.afs"));
 if ((!r806 && !rock_origin && !title && !sequence && !empty_load && !results_count && !gate_loop &&
      !gate_close && !r101_side_door && !r205_lever && !stage2_unlock && !wave_arrival && !bridge_wobble && !ship_cue &&
      (bank || (program != 0x2d && program != 0x15e && program != 0x15f && program != 0x160 &&
                program != 0x161))) ||
     arg3 != -1 || arg4 != -1 || flags || delay)
   return unsupported(s, 0x2cb8a0);
 if(s->mix.system_flags&0x08000040)return unsupported(s,0x2ce588);
 if(gh_audio_get_program(s->registry,bank,program,0,p)!=GH_AUDIO_OK)return unsupported(s,0x374cb8);
 /* Exact audited subsets; +21 controls random variants, +22 duplicate age
  * window. +09 is origin/output selection, not variant count. */
 if(rock_origin){
  if(!s->origin_scene_bound||!r206_rock_profile(&candidate,bank,program,p,NULL))return unsupported(s,0x2cdff0);
 }else if(sequence){
  const int bridge_sequence=archive&&!strcmp(archive,"se/r508.afs")&&(program==0x1f||program==0x20);
  const int r408_bridge=bank==2&&program==0x32&&archive&&!strcmp(archive,"se/r408.afs");
  const int r501_failure=bank==2&&program==0x32&&archive&&!strcmp(archive,"se/r501.afs");
  const int r507_ambush=bank==2&&program==0x32&&archive&&!strcmp(archive,"se/r507.afs");
  /* The three R802 AFD programs have centered mode and zero duplicate
   * age. Leave the three-tick window on earlier sequences intact. */
  const int tower=bank==2&&archive&&!strcmp(archive,"se/r802.afs");
  const int gondola=bank==2&&program==0x10e&&archive&&!strcmp(archive,"se/r800.afs");
  const int r702=bank==2&&archive&&!strcmp(archive,"se/r702.afs")&&(program==0xbe||program==0xbf||program==0x104||program==0x106);
  const int r600 = bank == 2 &&
                   (program == 0x32 || program == 0x33 || program == 0x34 || program == 0xbe ||
                    program == 0xbf || program == 0xb9) &&
                   archive && !strcmp(archive, "se/r600.afs");
  const int r700=bank==2&&(program==0xff||program==0x101)&&archive&&!strcmp(archive,"se/r700.afs");
  const int r701=bank==2&&(program==0x104||program==0x28||program==0x29)&&
      archive&&!strcmp(archive,"se/r701.afs");
  const int boss=archive&&(!strcmp(archive,"se/r803.afs")||!strcmp(archive,"se/r804.afs")||!strcmp(archive,"se/r805.afs"));
  /* 2CE324 combines request flags with SES[20] and SES[24]<<8.
   * For the verified boss and gondola entries this yields 4. 2CE618
   * skips 2CAE10 when bit 0 is clear even with a room SEH table. */
  if(!s->origin_scene_bound||(!r408_bridge&&!r507_ambush&&!boss&&!gondola&&!r702&&!r701&&!r700&&!r600&&(s->origin_seh||s->origin_seh_size)))
   return unsupported(s,0x2cae10);
  uint8_t selected[48];
  const uint8_t *profile = p;
  if ((r702||r600) && program == 0xbe) {
    /* The first member still carries the variant count in SES[21]. */
    if (p[0x21] != 1)
      return unsupported(s, 0x2cdff0);
    memcpy(selected, p, sizeof(selected));
    selected[0x21] = 0;
    profile = selected;
  }
  if (boss ? !r8_boss_origin_profile(archive, p)
           : !sequence_profile_mode(sequence, profile,
                                    (r408_bridge || r507_ambush || bridge_sequence || r501_failure || tower || gondola ||
                                     r702 || r701 || r700 || r600)
                                        ? 0u
                                        : 0x200u,
                                    tower ? 0 : 3))
    return unsupported(s, 0x2cdff0);
 }else if(r806){
  if(!s->origin_scene_bound||!r806_origin_loop(s->registry,bank,program,p))return unsupported(s,0x2cdff0);
 } else if (ship_cue) {
   /* REL 6218 fires CORE:104. 5154/52B8 choose a splash or a solid impact.
   * These are program descriptors. Sample data remains in the loaded banks. */
   static const uint32_t cue[][12] = {
       {0x01040000, 0x02000081, 0x264, 0x00230000, 0x007f007f, 0x005a0040, 0, 0x00ff0000, 0x00060005, 0,
        0xffff, 0},
       {0x005b0000, 0x04020040, 0x278, 0x00200000, 0x007f007f, 0x005a0040, 0x0100ff00, 0x00050000, 4, 0,
        0xffff, 0},
       {0x00500002, 0x02170001, 0x254, 0x00200000, 0x00780078, 0x005a0040, 0x0080ff00, 0, 0x00030004, 0x300,
        0xffff, 0},
       /* Actual get_program(bank2,F0/F1); first word is stamped bank/program.
    * F0 sample3 has SDK pitch offset range[0,512], F1 sample4 has none. */
       {0x00f00002, 0x021e0003, 0x5a, 0x00230000, 0x00780078, 0x005a0040, 0x02000000, 0x00ff0000,
        0x00030004, 0, 0xffff, 0},
       {0x00f10002, 0x02200004, 0x64, 0x00230000, 0x00640064, 0x005a0040, 0, 0x00ff0000, 4, 0, 0xffff, 0}};
   static const unsigned address[] = {0x32030, 0x436f0, 0x5140, 0x3480, 0x11e0},
                         rate[] = {20000, 18000, 16000, 16000, 16000};
   unsigned row = bank == 2 ? (program == 0x50 ? 2 : program == 0xf0 ? 3 : 4) : program == 0x104 ? 0 : 1;
   if (!s->origin_scene_bound || s->origin_seh || s->origin_seh_size)
     return unsupported(s, 0x2cae10);
   for (unsigned j = 0; j < 12; j++)
     if (w(p + 4 * j) != cue[row][j])
       return unsupported(s, 0x2cdff0);
   gh_sound_span sample, tail;
   if (gh_audio_sample_at(s->registry, bank, h(p + 4), &sample, &tail) || sample.size != 16 ||
       w(sample.data) != address[row] || w(sample.data + 4) != rate[row] ||
       w(sample.data + 8) != 0x5fc080ffu || w(sample.data + 12))
     return unsupported(s, 0x35fc);
 } else if (bridge_wobble) {
   if (!s->origin_scene_bound || s->origin_seh || s->origin_seh_size)
     return unsupported(s, 0x2cae10);
   if (w(p) != 0x001e0002u || w(p + 4) != 0x02260002u || w(p + 8) != 0x5au || w(p + 12) != 0x00200000u ||
       w(p + 16) != 0x00780078u || w(p + 20) != 0x005a0040u || w(p + 24) != 0x0080ff80u || w(p + 28) ||
       w(p + 32) != 0x00030004u || w(p + 36) != 0x300u || w(p + 40) != 0xffffu || w(p + 44))
     return unsupported(s, 0x2cdff0);
   gh_sound_span sample, tail;
   if (gh_audio_sample_at(s->registry, 2, 2, &sample, &tail) || sample.size != 16 ||
       w(sample.data) != 0x2b80u || w(sample.data + 4) != 16000u || w(sample.data + 8) != 0x5fc080ffu ||
       w(sample.data + 12))
     return unsupported(s, 0x35fc);
 } else if (r101_side_door) {
   if (!s->origin_scene_bound || s->origin_seh || s->origin_seh_size)
     return unsupported(s, 0x2cae10);
   if (w(p) != 0x00030002u || w(p + 4) != 0x02170001u || w(p + 8) != 0x250u || w(p + 12) != 0x00200000u ||
       w(p + 16) != 0x007f007fu || w(p + 20) != 0x005a0040u || w(p + 24) != 0x0080ff00u ||
       w(p + 28) != 0x00070000u || w(p + 32) != 0x000a0004u || w(p + 36) != 0x300u ||
       w(p + 40) != 0xffffu || w(p + 44))
     return unsupported(s, 0x2cdff0);
   gh_sound_span descriptor, tail;
   if (gh_audio_sample_at(s->registry, bank, 1, &descriptor, &tail) != GH_AUDIO_OK ||
       descriptor.size != 16 || w(descriptor.data) != 0x1e00 || w(descriptor.data + 4) != 14000 ||
       w(descriptor.data + 8) != 0x5fc080ffu || w(descriptor.data + 12))
     return unsupported(s, 0x35fc);
 } else if (wave_arrival) {
   const int second = program == 0xc1;
   if (!s->origin_scene_bound || w(p) != ((uint32_t)program << 16 | 2u) ||
       w(p + 4) != (r600_wave_pcm?(second?0x02190007u:0x02170006u):(second ? 0x02190003u : 0x02170002u)) || w(p + 8) != (second ? 120u : 110u) ||
       w(p + 12) != 0x00210000u || w(p + 16) != 0x00780078u || w(p + 20) != 0x005a0040u || w(p + 24) ||
       w(p + 28) != 0x00ff0000u || w(p + 32) != 5u || w(p + 36) != 0x300u || w(p + 40) != 0xffffu ||
       w(p + 44))
     return unsupported(s, 0x2cdff0);
   gh_sound_span descriptor, tail;
   if (gh_audio_sample_at(s->registry, bank, r600_wave_pcm?(second?7:6):(second ? 3 : 2), &descriptor, &tail) != GH_AUDIO_OK ||
       descriptor.size != 16 || w(descriptor.data) != (r600_wave_pcm?(second?0xb800u:0x8b20u):(second ? 0x31d0u : 0x1710u)) ||
       w(descriptor.data + 4) != 16000 || w(descriptor.data + 8) != 0x5fc080ffu || w(descriptor.data + 12))
     return unsupported(s, 0x35fc);
 } else if (r205_lever) {
   /* REL0EA8: SeCall(2,0E,-1,-1,0,0), before the real dr_01 move.
    * Own R205 slot0 is finite internal ADPCM, not an AFD/AFS sample. */
   static const uint32_t exact[] = {0x000e0002u, 0x01310000u, 0x264u,   0x220000u, 0x7f007fu, 0x5a0040u,
                                    0,           0,           0x30004u, 0,         0,         0};
   if (!s->origin_scene_bound || s->origin_seh || s->origin_seh_size)
     return unsupported(s, 0x2cae10);
   for (unsigned j = 0; j < 12; j++)
     if (w(p + 4 * j) != exact[j])
       return unsupported(s, 0x2cdff0);
   gh_sound_span descriptor, tail;
   if (gh_audio_sample_at(s->registry, 2, 0, &descriptor, &tail) || descriptor.size != 16 ||
       w(descriptor.data) != 0x10c30u || w(descriptor.data + 4) != 16000u ||
       w(descriptor.data + 8) != 0x5fc080ffu || w(descriptor.data + 12) || tail.size < 13696u)
     return unsupported(s, 0x35fc);
   uint64_t hash = UINT64_C(14695981039346656037);
   for (size_t j = 0; j < 13696u; j++)
     hash = (hash ^ tail.data[j]) * UINT64_C(1099511628211);
   if (hash != UINT64_C(0x50d7a4ac558e84ba))
     return unsupported(s, 0x35fc);
 } else if (stage2_unlock) {
   if (!s->origin_scene_bound || ((r600_unlock||r301_motor) ? (!s->origin_seh || !s->origin_seh_size)
                                              : (s->origin_seh || s->origin_seh_size)))
     return unsupported(s, 0x2cae10);
   /* Gate program 14 and lever program 85 share an envelope and group. */
   const unsigned slot = r501_motor ? 2 : r301_motor ? 3 : r304_motor ? 5 : r205_motor ? 3 : r506_unlock   ? 0
                         : r206_lever    ? 10
                         : r303_unlock ? 1
                         : r304_unlock ? 4
                         : r300_unlock ? 5
                         : r205_unlock ? 1
                                       : 2;
   const uint32_t offset = r501_motor ? 0u : r301_motor ? 0x5670u : r304_motor ? 0x3da0u : r205_motor ? 0xfa50u : r506_unlock   ? 0x23a0u
                           : r206_lever    ? 0x9a80u
                           : r303_unlock ? 0x17c0u
                           : r304_unlock ? 0x2b80u
                           : r300_unlock ? 0xa310u
                           : r205_unlock ? 0xe830u
                           : r600_unlock ? 0xa5e0u
                           : r201_unlock ? 0xf870u
                           : r204_unlock ? 0x11330u
                                         : 0x109c0u;
   if (w(p) != (lever_motor ? 0x00850002u : 0x00140002u) || w(p + 4) != (0x02280000u | slot) ||
       w(p + 8) != 0x5au || w(p + 12) != 0x00210000u || w(p + 16) != 0x00780078u ||
       w(p + 20) != 0x005a0040u || w(p + 24) != ((lever_motor || r304_unlock) ? 0u : 0x0000ff00u) ||
       w(p + 28) != 0x00ff0000u || w(p + 32) != ((r301_motor||r600_unlock) ? 0x00030005u : 0x00030004u) || w(p + 36) != 0x300u ||
       w(p + 40) != 0xffffu || w(p + 44))
     return unsupported(s, 0x2cdff0);
   gh_sound_span descriptor, tail;
   if (gh_audio_sample_at(s->registry, bank, slot, &descriptor, &tail) != GH_AUDIO_OK ||
       descriptor.size != 16 || w(descriptor.data) != offset ||
       w(descriptor.data + 4) != (lever_motor ? 14000u : 16000u) || w(descriptor.data + 8) != 0x5fc080ffu ||
       w(descriptor.data + 12))
     return unsupported(s, 0x35fc);
   if (r205_motor || r501_motor) {
     /* OM34F uses the same 285 ADPCM blocks before the R205 gate
      * or R501 cannon task, in distinct slots of the current room bank. */
     if (tail.size < 4560u)
       return unsupported(s, 0x35fc);
     uint64_t hash = UINT64_C(14695981039346656037);
     for (size_t j = 0; j < 4560u; j++)
       hash = (hash ^ tail.data[j]) * UINT64_C(1099511628211);
     if (hash != UINT64_C(0x66c33569bf2071fb))
       return unsupported(s, 0x35fc);
   }
   if (r506_unlock) {
     /* Original mono16k sample ends at block289 (8092 source frames).
     * Reject foreign PCM before the existing native decode/provider path. */
     if (tail.size < 4624)
       return unsupported(s, 0x35fc);
     uint64_t hash = UINT64_C(14695981039346656037);
     for (unsigned j = 0; j < 4624; j++)
       hash = (hash ^ tail.data[j]) * UINT64_C(1099511628211);
     if (hash != UINT64_C(0x2d0ad3c4cbb1a5bd))
       return unsupported(s, 0x35fc);
   }
 } else if (gate_loop) {
   if (!s->origin_scene_bound || s->origin_seh || s->origin_seh_size)
     return unsupported(s, 0x2cae10);
   if (!r105_gate_loop_descriptor(p))
     return unsupported(s, 0x2cdff0);
 } else if (gate_close) {
   if (!s->origin_scene_bound || s->origin_seh || s->origin_seh_size)
     return unsupported(s, 0x2cae10);
   if (!r105_gate_close_descriptor(p))
     return unsupported(s, 0x2cdff0);
   gh_sound_span descriptor, tail;
   if (gh_audio_sample_at(s->registry, bank, 6, &descriptor, &tail) != GH_AUDIO_OK ||
       descriptor.size != 16 || w(descriptor.data) != 0x5e70 || w(descriptor.data + 4) != 14000 ||
       w(descriptor.data + 8) != 0x5fc080ff || w(descriptor.data + 12))
     return unsupported(s, 0x35fc);
 } else if (title) {
   if (!s->origin_scene_bound || s->origin_seh || s->origin_seh_size)
     return unsupported(s, 0x2cae10);
   if (program == 0) {
     if (p[6] != 10 || p[7] != 4 || p[8] != 120 || p[9] || h(p + 0xe) != 0x20 || h(p + 0x10) != 90 ||
         w(p + 0x20) != 0x30000 || w(p + 0x24) != 0x300 || h(p + 0x1e))
       return unsupported(s, 0x2cdff0);
   } else if (p[6] != 20 || p[7] != 4 || p[8] != 122 || p[9] || h(p + 0xe) != 0x23 || h(p + 0x10) != 120 ||
              w(p + 0x20) || w(p + 0x24) || h(p + 0x1e) != 255)
     return unsupported(s, 0x2cdff0);
   if (program == 15 && h(p + 4) != 4)
     return unsupported(s, 0x2cdff0);
 } else if (empty_load) {
   if (!s->origin_scene_bound || s->origin_seh || s->origin_seh_size)
     return unsupported(s, 0x2cae10);
   if (h(p + 4) != 148 || w(p + 6) != 0x00640100 || w(p + 0xa) || h(p + 0xe) != 0x23 ||
       w(p + 0x10) != 0x00780078 || w(p + 0x18) != 0x0080ff80 || w(p + 0x20) != 0x00060005)
     return unsupported(s, 0x2cdff0);
   gh_sound_span descriptor, tail;
   if (gh_audio_sample_at(s->registry, bank, 148, &descriptor, &tail) != GH_AUDIO_OK ||
       descriptor.size != 16 || w(descriptor.data) != 0x176d0 || w(descriptor.data + 4) != 20000 ||
       w(descriptor.data + 8) != 0x5fc080ff || w(descriptor.data + 12))
     return unsupported(s, 0x35fc);
 } else if (results_count) {
   /* Original R021 REL2228 uses CORE0:165 with a fixed authored pitch range. */
   gh_sound_span descriptor, tail;
   if (w(p + 4) != 0x040000b0u || w(p + 8) != 0x64u || w(p + 0xc) != 0x00230000u ||
       w(p + 0x10) != 0x004b004bu || w(p + 0x14) != 0x005a0040u || w(p + 0x18) != 0x0a000a00u ||
       w(p + 0x1c) != 0x00ff0000u || w(p + 0x20))
     return unsupported(s, 0x2cdff0);
   if (gh_audio_sample_at(s->registry, bank, 176, &descriptor, &tail) != GH_AUDIO_OK ||
       descriptor.size != 16 || w(descriptor.data) != 0x1a4b0u || w(descriptor.data + 4) != 16000u ||
       w(descriptor.data + 8) != 0x5fc080ffu || w(descriptor.data + 12))
     return unsupported(s, 0x35fc);
 } else if (program == 0x2d) {
   if (p[6] != 15 || p[7] != 1 || p[8] != 104 || p[9] != 2 || h(p + 0xe) != 0x21 ||
       w(p + 0x20) != 0x00030005 || h(p + 0x10) != 90)
     return unsupported(s, 0x2cdff0);
   if (!s->origin_scene_bound || s->origin_seh || s->origin_seh_size)
     return unsupported(s, 0x2cae10);
 } else if (p[6] || p[7] != 4 || p[8] != 120 || p[9] || h(p + 0xe) != 0x23 || w(p + 0x20))
   return unsupported(s, 0x2cdff0);
 if (!rock_origin && !sequence && !gate_close && !r101_side_door && !r205_lever && !stage2_unlock && !bridge_wobble &&
     !ship_cue &&
     (h(p + 0x10) != h(p + 0x12) || h(p + 0x14) != 64 || h(p + 0x16) != 90 ||
      (!empty_load && !results_count && w(p + 0x18)) || h(p + 0x1c) || h(p + 0x28) != 65535 ||
      h(p + 0x2a) || w(p + 0x2c)))
   return unsupported(s, 0x2cdff0);
 if (!r806 && !rock_origin && !title && !sequence && !gate_loop && !gate_close && !r101_side_door &&
     !r205_lever && !stage2_unlock && !wave_arrival && !bridge_wobble && !ship_cue && (h(p + 0x1e) != 255 || w(p + 0x24)))
   return unsupported(s, 0x2cdff0);
 if(bank==0&&program==0x15f&&(h(p+4)!=171||h(p+0x10)!=75))
  return unsupported(s,0x2cdff0);
 /* Actual2CBF78 compares bank AND program; duplicate-age suppression for
  * equal-origin zero-delay is shared by logo and room confirmation0. */
 if(origin_duplicate(s,bank,program,p[0x22]))return GH_VOICE_OK;
 for(i=0;i<64 && s->voices[i].used;++i){}if(i==64)return GH_VOICE_OK;
 if(sequence){
  memcpy(candidate.descriptor,p,sizeof(candidate.descriptor));
  candidate.external_channels=sequence->channels;
  candidate.info=(gh_se_voice_info){.bank=bank,.program=program,
   .sample_slot=h(p+0x28),.rate=48000,.pitch_q12=4096,.pending=1,.channel=NONE,.stop_current=0x7f00};
 }else{
  result=prepare_pcm(s,bank,program,p,&candidate);if(result)return result;
  if (r600_unlock || r301_motor || ship_cue) {
    memcpy(candidate.descriptor, p, sizeof(candidate.descriptor));
    candidate.flags18 = p[0x20];
    if (ship_cue) {
      /* Same2CBF78/2CE588 field construction as attached voices.
       * CORE104 retains flags5; others4. Only room50 carries flags1C=3.
       * Authenticated R501 has no SEH, so flag1 has no wet-area send.
       * Preserve the descriptor:37D760/38E4 performs the REAL pending
       * random pitch for5B[-256,256],50[-256,128],F0[0,512], once. */
      candidate.flags1c = (unsigned)p[0x25] | (unsigned)p[0x26] << 8;
      if (candidate.flags1c & 6u)
        candidate.flags1c |= 1u;
    }
  }
  if(gate_close||r101_side_door){
   memcpy(candidate.descriptor,p,sizeof(candidate.descriptor));
   candidate.origin_right_gain=(uint16_t)((uint64_t)s->mix.se_level_q8*(h(p+0x12)<<8)/0x7f00u);
  }
  if(r205_lever||r806||results_count||bridge_wobble||rock_origin||wave_arrival)memcpy(candidate.descriptor,p,sizeof(candidate.descriptor));
  if(empty_load){
   memcpy(candidate.descriptor,p,sizeof(candidate.descriptor));
   candidate.info.pitch_q12=0;
  }
 }
 origin_publish(s,i,p,&candidate,handle);return GH_VOICE_OK;
}
gh_voice_status gh_se_voice_request_origin(gh_se_voice_engine*s,int16_t bank,int16_t program,int16_t a,int16_t b,uint32_t flags,int32_t delay,uint32_t*handle)
{return request_origin_body(s,bank,program,a,b,flags,delay,handle,NULL);}
gh_voice_status gh_se_voice_request_om35e_origin(gh_se_voice_engine*s,const gh_actor_model*model,int16_t program,uint32_t*handle)
{if(!model)return GH_VOICE_ARGUMENT;return request_origin_body(s,2,program,-1,-1,0,0,handle,model);}
/* Actor-attached EE construction; existingPCM/DSP/channel/output owner above. */
/* R102's authored bank 2 program 34 uses the original mode-3 world loop. */
static int ts_voice_program(const uint8_t *p)
{
 return w(p+4)==0x02100006u&&w(p+8)==0x0000027au&&w(p+12)==0x00200000u&&
  w(p+16)==0x007f007fu&&w(p+20)==0x005a0040u&&!w(p+24)&&w(p+28)==0x00040000u&&
  w(p+32)==4&&w(p+36)==0x300u&&w(p+40)==0xffffu&&!w(p+44);
}

static int room_ts_voice_program(const gh_audio_registry *registry,int16_t program,const uint8_t *p)
{
 const char *archive=NULL;
 if(program==0x22){
   /*R803/R804 original SES22 share this exact descriptor, including
    *sample4 and the5-channel authored loop. Native PCM validation remains
    *in prepare_pcm; matching a program number alone is insufficient. */
   if (!gh_audio_external_path(registry, 2, &archive) &&
       (!strcmp(archive, "se/r803.afs") || !strcmp(archive, "se/r804.afs")))
     return w(p) == 0x00220002u && w(p + 4) == 0x04100004u && w(p + 8) == 0x27au &&
            w(p + 12) == 0x00200000u && w(p + 16) == 0x00780078u && w(p + 20) == 0x005a0040u &&
            !w(p + 24) && w(p + 28) == 0x00040000u && w(p + 32) == 5 && w(p + 36) == 0x300u &&
            w(p + 40) == 0xffffu && !w(p + 44);
   /* R206 uses the same program number as R102. Its nine-channel span,
   * stereo levels and loop source belong to a different bank. */
   return !gh_audio_external_path(registry, 2, &archive) && !strcmp(archive, "se/r206.afs") &&
          w(p) == 0x00220002u && w(p + 4) == 0x08100006u && w(p + 8) == 0x27au &&
          w(p + 12) == 0x00200000u && w(p + 16) == 0x00780078u && w(p + 20) == 0x005a0040u && !w(p + 24) &&
          w(p + 28) == 0x00040000u && w(p + 32) == 4 && w(p + 36) == 0x300u && w(p + 40) == 0xffffu &&
          !w(p + 44);
 }
 if (program == 0x100) {
   /* R700 slot10 and R702 slot4 share the 64..368 loop, at different offsets. */
   if (gh_audio_external_path(registry, 2, &archive) || !archive)
     return 0;
   const int r700 = !strcmp(archive, "se/r700.afs");
   return (r700 || !strcmp(archive, "se/r702.afs")) && w(p) == 0x01000002u &&
          w(p + 4) == (r700 ? 0x0214000au : 0x02140004u) && w(p + 8) == 0x27cu && w(p + 12) == 0x200000u &&
          w(p + 16) == 0x006e006eu && w(p + 20) == 0x005a0040u && !w(p + 24) && w(p + 28) == 0x40000u &&
          w(p + 32) == 5u && w(p + 36) == 0x300u && w(p + 40) == 0xffffu && !w(p + 44);
 }
 if(program==0x73){
  /* R506 SES slot 3 occupies the first 570 blocks, immediately before
   * slot 0. Its loop-start and end flags are on blocks 122 and 569. */
  return !gh_audio_external_path(registry,2,&archive)&&!strcmp(archive,"se/r506.afs")&&
   w(p)==0x00730002u&&w(p+4)==0x06160003u&&w(p+8)==0x278u&&
   w(p+12)==0x00200000u&&w(p+16)==0x00500050u&&w(p+20)==0x005a0040u&&
   !w(p+24)&&w(p+28)==0x00040000u&&w(p+32)==0x00060004u&&
   w(p+36)==0x300u&&w(p+40)==0xffffu&&!w(p+44);
 }
 if(program!=0x18&&program!=0x19)return 0;
 const int r204=r204_internal_bank(registry);
 if(!r204&&(gh_audio_external_path(registry,2,&archive)||strcmp(archive,"se/r200.afs")))return 0;
 const int large=program==0x19;
 return w(p+4)==((large?0x04140004u:0x08160003u)+(r204?2u:0u))&&
  w(p+8)==(large?(r204?0x78u:0x7au):0x27cu)&&
  w(p+12)==0x00200000u&&w(p+16)==(large?0x00280028u:0x005a005au)&&
  w(p+20)==0x005a0040u&&!w(p+24)&&w(p+28)==(large?0:0x00040000u)&&
  w(p+32)==0x00060004u&&w(p+36)==0x300u&&w(p+40)==0xffffu&&!w(p+44);
}

static int r200_impact_voice_program(const gh_audio_registry *registry,int16_t bank,int16_t program,
 const uint8_t *p)
{
 const char *archive=NULL;
 if(gh_audio_external_path(registry,2,&archive)||strcmp(archive,"se/r200.afs"))
  return 0;
 if(bank==0&&program==0x5b)
  return w(p)==0x005b0000u&&w(p+4)==0x04020040u&&w(p+8)==0x278u&&
    w(p+12)==0x00200000u&&w(p+16)==0x007f007fu&&w(p+20)==0x005a0040u&&
    w(p+24)==0x0100ff00u&&w(p+28)==0x00050000u&&w(p+32)==4&&!w(p+36)&&
    w(p+40)==0xffffu&&!w(p+44);
 if(bank!=2||program!=0x17)return 0;
 return w(p)==0x00170002u&&w(p+4)==0x01300000u&&w(p+8)==0x5fu&&
   w(p+12)==0x00220000u&&w(p+16)==0x007f007fu&&w(p+20)==0x005a0040u&&
   !w(p+24)&&!w(p+28)&&w(p+32)==0x00030004u&&!w(p+36)&&w(p+40)==2&&!w(p+44);
}

static gh_voice_status request_positioned_002cb968(gh_se_voice_engine *s,int16_t bank,int16_t program,
 const float position[4],const gh_se_attached_environment *environment,int catapult,uint32_t *handle)
{
 if(!s||!position||!environment||!handle)return GH_VOICE_ARGUMENT;
 *handle=0;s->frontier=0;
 unsigned slot=0;
 while(slot<64&&s->voices[slot].used)++slot;
 if(slot==64)return GH_VOICE_OK;
 struct voice candidate={.part_index=-1,.ts_environment=environment,
   .flags18=catapult?4u:program==0x100?0x20005u:0x20004u,.flags1c=catapult?0u:3u};
 gh_audio_status result=gh_audio_get_program(s->registry,bank,program,0,candidate.descriptor);
 if(result==GH_AUDIO_NOT_FOUND||result==GH_AUDIO_DISABLED||result==GH_AUDIO_BOUNDS)return GH_VOICE_OK;
 if(result)return unsupported(s,0x374cb8);
 if (catapult == 2) {
   const char *archive = NULL;
   static const uint32_t descriptor[12] = {
       0x00320002u, 0x01300000u, 0x264u, 0x00220000u, 0x007f007fu, 0x005a0040u, 0, 0, 0x00030004u, 0, 0, 0};
   static const uint32_t point[4] = {0x42146666u, 0x3f800000u, 0x42c3999au, 0x3f800000u};
   gh_sound_span sample, tail;
   if (bank != 2 || program != 0x32 || gh_audio_external_path(s->registry, 2, &archive) ||
       strcmp(archive, "se/r300.afs") || memcmp(candidate.descriptor, descriptor, sizeof(descriptor)) ||
       memcmp(position, point, sizeof(point)))
     return unsupported(s, 0x2cdff0);
   if (gh_audio_sample_at(s->registry, 2, 0, &sample, &tail) || sample.size != 16 ||
       w(sample.data) != 0xccf0u || w(sample.data + 4) != 16000u || w(sample.data + 8) != 0x5fc080ffu ||
       w(sample.data + 12))
     return unsupported(s, 0x35fc);
 } else if (catapult) {
   if (!r200_impact_voice_program(s->registry, bank, program, candidate.descriptor))
     return unsupported(s, 0x2cdff0);
   gh_sound_span descriptor, tail;
   if (gh_audio_sample_at(s->registry, bank, h(candidate.descriptor + 4), &descriptor, &tail) ||
       descriptor.size != 16 || w(descriptor.data) != (bank ? 0x11be0u : 0x436f0u) ||
       w(descriptor.data + 4) != (bank ? 16000u : 18000u) || w(descriptor.data + 8) != 0x5fc080ffu ||
       w(descriptor.data + 12))
     return unsupported(s, 0x35fc);
 } else if (bank != 2 || (!(program == 0x22 && ts_voice_program(candidate.descriptor)) &&
                          !room_ts_voice_program(s->registry, program, candidate.descriptor)))
   return unsupported(s, 0x2cdff0);
 for(unsigned axis=0;axis<4;++axis)if(!isfinite(position[axis]))return unsupported(s,0x2cde28);
 memcpy(candidate.info.source_position,position,16);
 candidate.info.source_position[1]+=1.3f;
 candidate.info.position_mode=3;
 gh_voice_status status=prepare_pcm(s,bank,program,candidate.descriptor,&candidate);
 if(status)return status;
 candidate.used=1;
 candidate.priority=candidate.descriptor[8];
 candidate.group_first=candidate.descriptor[6];
 candidate.group_count=(uint8_t)(candidate.descriptor[7]+1);
 candidate.replace_equal=1;
 if(!++s->serial)++s->serial;
 candidate.info.original_handle=s->serial;
 candidate.next=s->head;
 s->voices[slot]=candidate;
 s->head=(int)slot;
 *handle=s->serial;
 return GH_VOICE_OK;
}

gh_voice_status gh_se_voice_request_r801_002cb968(gh_se_voice_engine*s,const gh_actor_model*model,
 int16_t program,const float position[4],gh_se_attached_probe probe,void*context,uint32_t*handle)
{
 if(!s||!handle||!probe||!gh_enemy_r801_projectile_sound_source(model,position,program))return GH_VOICE_ARGUMENT;
 *handle=0;s->frontier=0;unsigned slot=0;while(slot<64&&s->voices[slot].used)++slot;
 if(slot==64)return GH_VOICE_OK; /* Originalgenuinepoolfull precedes descriptor work. */
 for(unsigned i=0;i<4;i++)if(!isfinite(position[i]))return unsupported(s,0x2cde28);
 struct voice v={.part_index=-1,.requested_bank=2,.requested_program=program,.registered_r801_positioned=1,
   .probe=probe,.probe_context=context,.info={.bank=2,.program=program,.channel=NONE,.position_mode=2}};
 gh_audio_status got=gh_audio_get_program(s->registry,2,program,0,v.descriptor);
 if(got==GH_AUDIO_NOT_FOUND||got==GH_AUDIO_DISABLED||got==GH_AUDIO_BOUNDS)return GH_VOICE_OK;
 if(got)return unsupported(s,0x374cb8);
 if(!r801_positioned_finite(s,&v,NULL))return unsupported(s,0x2cdff0);
 memcpy(v.info.source_position,position,16);v.info.source_position[1]+=1.3f;
 v.flags18=v.descriptor[0x20]|(uint32_t)v.descriptor[0x24]<<8;
 v.flags1c=v.descriptor[0x25]|(uint32_t)v.descriptor[0x26]<<8;if(v.flags1c&6)v.flags1c|=1;
 gh_voice_status status=prepare_pcm(s,2,program,v.descriptor,&v);if(status)return status;
 v.used=1;v.priority=v.descriptor[8];v.group_first=v.descriptor[6];v.group_count=(uint8_t)(v.descriptor[7]+1);v.replace_equal=1;
 if(!++s->serial)++s->serial;v.info.original_handle=s->serial;v.next=s->head;s->voices[slot]=v;s->head=(int)slot;*handle=s->serial;
 return GH_VOICE_OK;
}
static gh_voice_status r301_mast_impact_positioned(gh_se_voice_engine *s, const void *owner,
                                                   gh_se_positioned_authorize authorize, int16_t program,
                                                   const float position[4], gh_se_attached_probe probe,
                                                   void *context, uint32_t *handle)
{
  if (!s || !handle || !position || !probe || !owner || !authorize)
    return GH_VOICE_ARGUMENT;
  *handle = 0;
  s->frontier = 0;
  if (program != 0x5b)
    return unsupported(s, 0x2cb968);
  if (!authorize(owner, program, position))
    return unsupported(s, 0x2cb968);
  unsigned slot = 0;
  while (slot < 64 && s->voices[slot].used)
    ++slot;
  if (slot == 64)
    return GH_VOICE_OK;
  for (unsigned i = 0; i < 4; i++)
    if (!isfinite(position[i]))
      return unsupported(s, 0x2cde28);
  struct voice v = {.part_index = -1,
                    .requested_bank = 0,
                    .requested_program = program,
                    .registered_r301_positioned = 1,
                    .probe = probe,
                    .probe_context = context,
                    .info = {.bank = 0, .program = program, .channel = NONE, .position_mode = 2}};
  gh_audio_status result = gh_audio_get_program(s->registry, 0, program, 0, v.descriptor);
  if (result == GH_AUDIO_NOT_FOUND || result == GH_AUDIO_DISABLED || result == GH_AUDIO_BOUNDS)
    return GH_VOICE_OK;
  if (result)
    return unsupported(s, 0x374cb8);
  if (!r301_mast_impact_pcm(s, &v, NULL))
    return unsupported(s, 0x2cdff0);
  memcpy(v.info.source_position, position, 16);
  v.info.source_position[1] += 1.3f;
  v.flags18 = v.descriptor[0x20] | (uint32_t)v.descriptor[0x24] << 8;
  v.flags1c = v.descriptor[0x25] | (uint32_t)v.descriptor[0x26] << 8;
  if (v.flags1c & 6u)
    v.flags1c |= 1u;
  gh_voice_status status = prepare_pcm(s, 0, program, v.descriptor, &v);
  if (status)
    return status;
  v.used = 1;
  v.priority = v.descriptor[8];
  v.group_first = v.descriptor[6];
  v.group_count = (uint8_t)(v.descriptor[7] + 1);
  v.replace_equal = 1;
  if (!++s->serial)
    ++s->serial;
  v.info.original_handle = s->serial;
  v.next = s->head;
  s->voices[slot] = v;
  s->head = (int)slot;
  *handle = s->serial;
  return GH_VOICE_OK;
}

gh_voice_status gh_se_voice_request_r301_cannon_002cb968(gh_se_voice_engine *s, const void *owner,
                                                         gh_se_positioned_authorize authorize,
                                                         int16_t program, const float position[4],
                                                         gh_se_attached_probe probe, void *context,
                                                         uint32_t *handle)
{
  if (!s || !handle || !position || !probe || !owner || !authorize)
    return GH_VOICE_ARGUMENT;
  if (program == 0x5b)
    return r301_mast_impact_positioned(s, owner, authorize, program, position, probe, context, handle);
  *handle = 0;
  s->frontier = 0;
  if (!authorize(owner, program, position))
    return unsupported(s, 0x2cb968);
  unsigned slot = 0;
  while (slot < 64 && s->voices[slot].used)
    ++slot;
  if (slot == 64)
    return GH_VOICE_OK;
  for (unsigned i = 0; i < 4; i++)
    if (!isfinite(position[i]))
      return unsupported(s, 0x2cde28);
  struct voice v = {.part_index = -1,
                    .requested_bank = 2,
                    .requested_program = program,
                    .registered_r301_positioned = 1,
                    .probe = probe,
                    .probe_context = context,
                    .info = {.bank = 2, .program = program, .channel = NONE, .position_mode = 2}};
  gh_audio_status result = gh_audio_get_program(s->registry, 2, program, 0, v.descriptor);
  if (result == GH_AUDIO_NOT_FOUND || result == GH_AUDIO_DISABLED || result == GH_AUDIO_BOUNDS)
    return GH_VOICE_OK;
  if (result)
    return unsupported(s, 0x374cb8);
  const sequence_clip *clip = program == 0x32 ? r301_positioned_adx_clip(s, &v) : NULL;
  if (program == 0x32 ? !clip : !r301_positioned_finite(s, &v, NULL))
    return unsupported(s, 0x2cdff0);
  if (clip) {
    if (!s->sequence.disc)
      return unsupported(s, 0x2ca34c);
    v.external_channels = clip->channels;
    v.combat_profile = 1;
    v.info.sample_slot = clip->row;
    v.info.rate = 48000;
    v.info.pitch_q12 = 4096;
    /* 37C160 starts the link at unity, including a positioned ADX with
     * no actor. The stop ramp must remain independent of spatial gain. */
    v.info.stop_current = 0x7f00;
    v.info.pending = 1;
  }
  memcpy(v.info.source_position, position, 16);
  v.info.source_position[1] += 1.3f;
  v.flags18 = v.descriptor[0x20] | (uint32_t)v.descriptor[0x24] << 8;
  v.flags1c = v.descriptor[0x25] | (uint32_t)v.descriptor[0x26] << 8;
  if (v.flags1c & 6u)
    v.flags1c |= 1u;
  if (!clip) {
    gh_voice_status status = prepare_pcm(s, 2, program, v.descriptor, &v);
    if (status)
      return status;
  }
  v.used = 1;
  v.priority = v.descriptor[8];
  v.group_first = v.descriptor[6];
  v.group_count = (uint8_t)(v.descriptor[7] + 1);
  v.replace_equal = 1;
  if (!++s->serial)
    ++s->serial;
  v.info.original_handle = s->serial;
  v.next = s->head;
  s->voices[slot] = v;
  s->head = (int)slot;
  *handle = s->serial;
  return GH_VOICE_OK;
}

gh_voice_status gh_se_voice_request_r300_door_002cb968(gh_se_voice_engine *s, const float position[4],
                                                       const gh_se_attached_environment *environment,
                                                       uint32_t *handle)
{
  return request_positioned_002cb968(s, 2, 0x32, position, environment, 2, handle);
}

gh_voice_status gh_se_voice_request_ts_002cb968(gh_se_voice_engine *s,int16_t bank,int16_t program,
 const float position[4],const gh_se_attached_environment *environment,uint32_t *handle)
{
 return request_positioned_002cb968(s,bank,program,position,environment,0,handle);
}

gh_voice_status gh_se_voice_request_r200_impact_002cb968(gh_se_voice_engine *s,int16_t bank,
 int16_t program,const float position[4],const gh_se_attached_environment *environment,uint32_t *handle)
{
 return request_positioned_002cb968(s,bank,program,position,environment,1,handle);
}

gh_voice_status gh_se_voice_update_ts_002cbf48(gh_se_voice_engine *s,uint32_t handle,
 const float position[4],uint16_t distance,int *found)
{
 if(!s||!position||!found)return GH_VOICE_ARGUMENT;
 s->frontier=0;*found=0;
 if(!handle)return GH_VOICE_OK;
 for(int index=s->head;index!=-1;index=s->voices[index].next){
  struct voice *voice=&s->voices[index];
  if(voice->info.original_handle!=handle)continue;
  if(!voice->ts_environment)return GH_VOICE_ARGUMENT;
  for(unsigned axis=0;axis<4;++axis)if(!isfinite(position[axis]))return unsupported(s,0x2c8b68);
  memcpy(voice->info.source_position,position,16);
  voice->ts_distance=distance;
  *found=1;
  break;
 }
 return GH_VOICE_OK;
}

static int source_inside(const uint8_t*base,size_t bytes,const uint8_t*ptr,size_t n){return base&&ptr&&(uintptr_t)ptr>=(uintptr_t)base&&(uintptr_t)ptr-(uintptr_t)base<=bytes&&n<=bytes-((uintptr_t)ptr-(uintptr_t)base);}
static gh_voice_status source_position(struct voice *v, int offset)
{
  if(v->r501_pl_long_entry&&!r501_pl_long_live(v,v->finite_resource,v->finite_resource_bytes))
    return GH_VOICE_ARGUMENT;
  if (v->r704_player_hold_entry &&
      !r704_player_hold_sound_live(v, v->finite_resource, v->finite_resource_bytes))
    return GH_VOICE_ARGUMENT;
  const uint8_t *p;
  if (v->registered_late_death && !late_death_voice_live(v))
    return GH_VOICE_ARGUMENT;
  if (v->registered_r202_reaction && !r202_reaction_voice_live(v))
    return GH_VOICE_ARGUMENT;
  if (v->registered_r407_scroll == 1) {
    const gh_scene_mesh_object *o = NULL;
    gh_title_player_view root;
    if (!r407_scroll_live(v) ||
        gh_scene_meshes_registered_root(v->scroll_meshes, v->scroll_handle, &o, &root))
      return GH_VOICE_ARGUMENT;
    float position[4];
    memcpy(position, root.alias_f0, 16);
    for (unsigned i = 0; i < 4; i++)
      if (!isfinite(position[i]))
        return GH_VOICE_UNSUPPORTED;
    if (offset) {
      volatile float y = position[1] + 1.3f;
      position[1] = y;
    }
    memcpy(v->info.source_position, position, 16);
    return GH_VOICE_OK;
  }
  if (!v->model)
    return GH_VOICE_ARGUMENT;
  if (v->model->native_identity != v->model || !v->model->bound)
    return GH_VOICE_ARGUMENT;
  if (v->object_handle) {
    if (v->registered_r301_ball) {
      const gh_om_factory *factory = NULL;
      const gh_om_object *ball = gh_om_r301_ball_sound_owner(v->model, &factory);
      if (!ball || factory != v->object_factory || ball->handle != v->object_handle ||
          !v->finite_source_known || v->finite_resource != ball->resource.bytes ||
          !same_finite_source(&ball->resource.source, &v->finite_source))
        return GH_VOICE_ARGUMENT;
    } else if (v->finite_source_known && v->finite_source.kind == 0x350) {
      if (!om350_voice_live(v))
        return GH_VOICE_ARGUMENT;
    } else if (v->registered_finite_voice && v->requested_bank == 2 && v->requested_program == 0xc8) {
      if (!r305_bark_live(v, v->finite_resource, v->finite_resource_bytes))
        return GH_VOICE_ARGUMENT;
    } else if (v->registered_r700_36a_hit) {
      if (!r700_36a_hit_live(v))
        return GH_VOICE_ARGUMENT;
    } else if (v->registered_r801_projectile_hit) {
      if (!r801_projectile_hit_live(v))
        return GH_VOICE_ARGUMENT;
    } else if (v->registered_em0b_projectile) {
      if (!r203_em0b_projectile_live(v))
        return GH_VOICE_ARGUMENT;
    } else if (v->registered_r204_fire) {
      if (!r204_3bb_voice_live(v))
        return GH_VOICE_ARGUMENT;
    } else if (v->registered_r202_dagger) {
      if (!r202_dagger_voice_live(v))
        return GH_VOICE_ARGUMENT;
    } else if(v->registered_r505_3b0){
      if(!r505_3b0_voice_live(v))return GH_VOICE_ARGUMENT;
    } else if (v->registered_r300_ticket) {
      if(!r300_ticket_voice_live(v))return GH_VOICE_ARGUMENT;
    } else if (v->registered_r201_machine) {
      const gh_om_factory *factory=NULL;
      if (!r201_machine_voice_owner(v,&factory))return GH_VOICE_ARGUMENT;
    } else if (v->registered_r404_press) {
      if (!r404_press_voice_live(v))
        return GH_VOICE_ARGUMENT;
    } else if (v->registered_r206_rock == 1) {
      if (!r206_rock_live(v))
        return GH_VOICE_ARGUMENT;
    } else if (v->registered_ol29) {
      if (!ol29_voice_live(v))
        return GH_VOICE_ARGUMENT;
    } else if (v->registered_om363_ground) {
      if (!om363_ground_voice_live(v))
        return GH_VOICE_ARGUMENT;
    } else if (v->registered_item_spawn) {
      if (!registered_item_spawn_live(v))
        return GH_VOICE_ARGUMENT;
    } else {
      const gh_om_factory *factory = NULL;
      const gh_om_object *object = gh_om_registered_model_owner(v->model, &factory);
      if (!object || object->handle != v->object_handle || factory != v->object_factory)
        return GH_VOICE_ARGUMENT;
    }
  }
  if (v->part_index < 0) {
    p = v->model->root.alias_f0;
    if (!source_inside(v->model->root.bytes, v->model->root.size, p, 16))
      return GH_VOICE_BOUNDS;
  } else {
    if ((unsigned)v->part_index >= v->model->part_count)
      return GH_VOICE_BOUNDS;
    gh_actor_part *part = v->model->parts + v->part_index;
    p = part->alias_f0;
    if (!source_inside(part->bytes, 0x220, p, 16))
      return GH_VOICE_BOUNDS;
  }
  float position[4];
  memcpy(position, p, 16);
  for (unsigned i = 0; i < 4; i++)
    if (!isfinite(position[i]))
      return GH_VOICE_UNSUPPORTED;
  if (offset) {
    volatile float y = position[1] + 1.3f;
    position[1] = y;
    if (!isfinite(position[1]))
      return GH_VOICE_UNSUPPORTED;
  }
  memcpy(v->info.source_position, position, 16);
  return GH_VOICE_OK;
}
static int remap_bank_program(int16_t program){int p=program;return (p>=200&&p<=232)||(p>=0xee&&p<=0xef)||(p>=0xf2&&p<=0xf3)||(p>=0xf8&&p<=0xf9)||p==0xea||p==0x109||p==0x10b;}
#include "se_voice_r507_door.inc"
static int r300_door_voice_owner(const gh_actor_model *m)
{
  if (!m || !m->work || m->work->room != 0x300 || m->native_identity != m || !m->ready || !m->parts_ready ||
      !m->root.bytes || m->root.size != 0x8f0)
    return 0;
  const unsigned kind = h(m->root.bytes + 0x2fe);
  if (kind != 0x300 && kind != 0x30f)
    return 0;
  const gh_om_factory *f = NULL;
  const gh_om_object *o = gh_om_registered_model_owner(m, &f);
  const uint32_t vt = kind == 0x30f ? 0x423d40u : 0x422f90u;
  return o && f && !o->runtime_created && o->stage == 7 && o->source.type == kind &&
         o->view.bytes == m->root.bytes && o->view.original_vtable214 == vt &&
         w(o->view.bytes + 0x214) == vt && o->initialization &&
         o->initialization->geometry_state.complete && o->initialization->geometry_state.object == o &&
         o->resource.file_extent_known && o->resource.file_extent <= o->resource.size &&
         o->resource_manager &&
         !gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes,
                                          o->resource.file_extent);
}
/* R301 OL0A uses room2:82/84 and the delayed 83 latch cue. 84 has a room
 * priority, zero pitch spread and a different sample than OM300. */
static int r301_hatch_voice(const struct voice *v)
{
  const gh_actor_model *m = v->model;
  const uint8_t *d = v->descriptor;
  if (!m || !m->work || m->work->room != 0x301 || m->native_identity != m || !m->ready || !m->parts_ready ||
      !m->root.bytes || m->root.size != 0x780 || m->root.original_vtable214 != 0x420920 ||
      w(m->root.bytes + 0x214) != 0x420920 || h(m->root.bytes + 0x2fe) != 0x40a || !v->direct_request ||
      !v->source_owner || v->part_index != -1 || v->variants || v->requested_bank != 2 ||
      v->info.bank != 2 || v->requested_program < 0x82 || v->requested_program > 0x84 ||
      v->info.program != v->requested_program)
    return 0;
  const gh_om_factory *f = NULL;
  const gh_om_object *o = gh_om_door2_registered_owner(m, &f);
  const int latch = v->info.program == 0x83;
  return o && f && o->view.bytes == m->root.bytes && o->registered && o->acquired && !o->runtime_created &&
         o->resource.file_extent_known && o->resource.file_extent == 34528u && o->resource.size >= 34528u &&
         o->resource_manager &&
         !gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes,
                                          34528u) &&
         w(d) == (((uint32_t)v->info.program << 16) | 2u) && w(d + 4) == (latch ? 0x2170002 : 0x1310000) &&
         w(d + 8) == (latch ? 0x252 : 0x264) && w(d + 12) == (latch ? 0x200000 : 0x220000) &&
         w(d + 16) == (latch ? 0x780078 : 0x7f007f) && w(d + 20) == 0x5a0040 && !w(d + 24) && !w(d + 28) &&
         w(d + 32) == (latch ? 0x30005 : 0x30004) && w(d + 36) == (latch ? 0x300 : 0) &&
         w(d + 40) == (latch                     ? 0xffff
                       : v->info.program == 0x82 ? 4
                                                 : 0) &&
         !w(d + 44);
}
static int scene_door_open_profile(const struct voice *v)
{
 if(v->requested_bank==2&&v->requested_program>=0x82&&v->requested_program<=0x84)return r301_hatch_voice(v);
 const uint8_t *p=v->descriptor;
 if(!v->source_owner||!v->model||!v->model->root.bytes||v->model->root.size<0x300)
  return 0;
 const uint16_t kind=h(v->model->root.bytes+0x2fe);
 const int r101=kind==0x313&&v->model->work&&v->model->work->room==0x101;
 /* 19D538 uses the common door cue with the exact R102.SES gain. */
 /* OM331 forwards19C518 to the same1BC0A0 body as OM333. Its
  * 1BC598/1BC670 direct root cue is the identical R102.SES2:3 row.
  * Require its real registered placement/model instead of admitting a
  * copied331 root or inferring the class from the shared descriptor. */
 const int r102_331 =
     kind == 0x331 && v->direct_request && v->model->work && v->model->work->room == 0x102 &&
     v->model->root.size == 0x8f0 && v->model->root.original_vtable214 == 0x425b90 &&
     w(v->model->root.bytes + 0x214) == 0x425b90 && v->model->native_identity == v->model &&
     v->model->ready && v->model->parts_ready && gh_om_registered_model_owner(v->model, NULL);
 const int r102 =
     r102_331 || (kind == 0x333 && v->model->work && v->model->work->room == 0x102 &&
                  v->model->root.size >= 0x8f0 && v->model->root.original_vtable214 == 0x425d48);
 /*R701 OM300 uses the real positioned mode1 (SES+8=150), unlike
  *R100 mode2. Keep the registered placement/model owner and its PCM. */
 const int r701 = kind == 0x300 && v->direct_request && v->model->work && v->model->work->room == 0x701 &&
                  v->model->root.size == 0x8f0 && v->model->root.original_vtable214 == 0x422f90 &&
                  gh_om_registered_model_owner(v->model, NULL);
 if (v->model->work && v->model->work->room == 0x701 && !r701)
   return 0;
 const int r300=v->direct_request&&r300_door_voice_owner(v->model);
 const int r507=v->direct_request&&r507_door_voice_owner(v->model);
 const uint32_t gain=r102?0x00640064u:(r101||r300||r507)?0x007f007fu:0x005a005au;
 return (kind==0x300||r101||r102||r300||r507)&&v->part_index==-1&&
    v->requested_bank==2&&v->requested_program==3&&v->info.bank==2&&v->info.program==3&&
    w(p)==0x00030002u&&w(p+4)==0x02170001u&&w(p+8)==(r701?0x150u:0x250u)&&
    w(p+12)==0x00200000u&&w(p+16)==gain&&w(p+20)==0x005a0040u&&
    w(p+24)==0x0080ff00u&&w(p+28)==0x00070000u&&w(p+32)==0x000a0004u&&
    w(p+36)==0x00000300u&&w(p+40)==0xffffu&&!w(p+44);
}

/* Room props submit their authored positional SES cue. */
/* 18F618 passes self, owner NULL and cParts NULL: native root part -1.
 * Canonical OM310 registration/resource ownership comes from its factory,
 * not from a room-wide actor-kind or an arbitrary copied model. */
#include "se_voice_ol0e_break.inc"
static int om_rocker_profile(const struct voice *v,int16_t bank,int16_t program,
 const uint8_t *p,const uint8_t *sample)
{
 if(ol0e_break_voice_profile(v,bank,program,p,sample))return 1;
 if(!v||!v->source_owner||!v->model||!v->model->work||!v->model->root.bytes||v->part_index!=-1)return 0;
 /*181DE8 requests direct2:6. OriginalR703.SES row6 is one PCM,
  * not OL2F's2:0 descriptor/sample. Retained voices keep their own owner. */
 if (bank == 2 && program == 6 && v->requested_bank == 2 && v->requested_program == 6 &&
     v->info.bank == 2 && v->info.program == 6 && !v->variants && gh_om42e_r703_break_factory(v->model)) {
   static const uint32_t authored[12] = {0x00060002u, 0x02170001u, 0x254u,      0x200000u,
                                         0x780078u,   0x5a0040u,   0x03000200u, 0,
                                         0x30005u,    0x300u,      0xffffu,     0};
   return !memcmp(p, authored, sizeof(authored)) &&
          (!sample || (w(sample) == 0x2e20u && w(sample + 4) == 16000u && w(sample + 8) == 0x5fc080ffu &&
                       !w(sample + 12)));
 }
 /*18F64C..18F674 is the placed OM310's original root2:7.
  *R204/R600 retain their own SES sample1, not R100's sample3 atzero. */
 if ((v->model->work->room == 0x204 || v->model->work->room == 0x600) && bank == 2 && program == 7 && v->requested_bank == 2 &&
     v->requested_program == 7 && v->info.bank == 2 && v->info.program == 7 && v->direct_request &&
     !v->variants && gh_om310_rocker_factory(v->model)) {
   const gh_om_factory *factory = NULL;
   const gh_om_object *object = gh_om_registered_model_owner(v->model, &factory);
   if (!object || factory != gh_om310_rocker_factory(v->model) || object->runtime_created ||
       object->source.type != 0x310 || object->view.bytes != v->model->root.bytes ||
       object->view.size != 0x920 || object->view.original_vtable214 != 0x423e48 ||
       w(object->view.bytes + 0x214) != 0x423e48 || h(object->view.bytes + 0x2fe) != 0x310)
     return 0;
   const uint32_t authored[12] = {0x70002u,  0x2170001u, 0x254u,   0x200000u, 0x780078u, 0x5a0040u,
                                         0x80ff00u, 0x0u,       v->model->work->room==0x600?0x30005u:0x30004u, 0x300u,    0xffffu,   0x0u};
   const uint32_t pcm[4] = {v->model->work->room==0x600?0x5fa0u:0x6ae0u, 0x3e80u, 0x5fc080ffu, 0x0u};
   return !memcmp(p, authored, 48) && (!sample || !memcmp(sample, pcm, 16));
 }
 if(bank==2&&program==0xf&&v->requested_bank==2&&v->requested_program==0xf&&v->info.bank==2&&v->info.program==0xf&&
    !v->variants&&gh_om410_r801_break_factory(v->model))
  return w(p)==0x000f0002u&&w(p+4)==0x02170000u&&w(p+8)==0x254u&&w(p+12)==0x200000u&&
   w(p+16)==0x780078u&&w(p+20)==0x5a0040u&&w(p+24)==0x80ff00u&&!w(p+28)&&w(p+32)==0x30005u&&w(p+36)==0x300u&&w(p+40)==0xffffu&&!w(p+44)&&
   (!sample||(w(sample)==(v->model->work->room==0x806?0xd890u:0xc930u)&&w(sample+4)==16000u&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
 if(v->model->work->room==0x101&&bank==2&&program==0x96){
  const gh_om_object *o=gh_om_registered_model_owner(v->model,NULL);
  if(!o||o->source.type!=0x351||v->model->root.size!=0x690||v->requested_bank!=2||v->info.bank!=2||
     v->requested_program!=0x96||v->info.program!=0x96||v->model->root.original_vtable214!=0x427400u||
     w(v->model->root.bytes+0x214)!=0x427400u||h(v->model->root.bytes+0x2fe)!=0x351)return 0;
  return w(p)==0x00960002u&&w(p+4)==0x02260005u&&w(p+8)==0x5au&&
    w(p+12)==0x00200000u&&w(p+16)==0x00780078u&&w(p+20)==0x005a0040u&&
    w(p+24)==0x0080ff80u&&!w(p+28)&&w(p+32)==0x00030004u&&
    w(p+36)==0x300u&&w(p+40)==0xffffu&&!w(p+44)&&
    (!sample||(w(sample)==0x9d50u&&w(sample+4)==16000u&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
 }
 if((v->model->work->room!=0x100&&v->model->work->room!=0x102&&v->model->work->room!=0x105)||
    v->model->root.size<0x920||
    v->requested_bank!=2||bank!=2||v->info.bank!=2||v->requested_program!=7||program!=7||
    v->info.program!=7||v->model->root.original_vtable214!=0x423e48u||
    w(v->model->root.bytes+0x214)!=0x423e48u||h(v->model->root.bytes+0x2fe)!=0x310||
    !gh_om310_rocker_factory(v->model))return 0;
 /* R102 and R105 use 127 on both channels. R100 uses 120 for the same slot. */
 const uint32_t levels=v->model->work->room==0x100?0x00780078u:0x007f007fu;
 return w(p)==0x00070002u&&w(p+4)==0x02170003u&&w(p+8)==0x254u&&
    w(p+12)==0x00200000u&&w(p+16)==levels&&w(p+20)==0x005a0040u&&
    w(p+24)==0x0080ff00u&&!w(p+28)&&w(p+32)==0x00030004u&&
    w(p+36)==0x300u&&w(p+40)==0xffffu&&!w(p+44)&&
    (!sample||(!w(sample)&&w(sample+4)==16000u&&w(sample+8)==0x5fc080ffu&&!w(sample+12)));
}

static unsigned room_prop_break_profile(const struct voice *v)
{
 const uint8_t *p=v->descriptor;
 if(!v->source_owner||!v->model||!v->model->work||!v->model->root.bytes||
    v->model->root.size<0x300||v->part_index!=-1||v->requested_bank!=2||v->info.bank!=2)return 0;
 const gh_title_player_view *root=&v->model->root;
 const unsigned room=v->model->work->room,kind=h(root->bytes+0x2fe);
 const uint32_t vtable=root->original_vtable214;
 if(room==0x200&&kind==0x3bd&&vtable==0x428c20&&root->size==0x640&&
    (w(root->bytes+0x2f4)==0x00000100u||w(root->bytes+0x2f4)==0x00000200u)&&
    v->requested_program==0x1a&&v->info.program==0x1a){
  /* 1B8B68 selects the catapult's attached launch PCM in R200.SES. */
  return w(p)==0x001a0002u&&w(p+4)==0x02170005u&&w(p+8)==0x250u&&w(p+12)==0x00210000u&&
    w(p+16)==0x00780078u&&w(p+20)==0x005a0040u&&w(p+24)==0x0080ff00u&&
    w(p+28)==0x00ff0000u&&w(p+32)==0x000a0004u&&w(p+36)==0x300u&&w(p+40)==0xffffu&&!w(p+44)?room:0;
 }
 /* 1BC748 requests room2:0 on the registered reused OM300 door.
  * R701.SES0 is the original120/120 PCM slot0, not its OM301 slot2. */
 if (room == 0x701 && kind == 0x300 && v->direct_request && !v->variants && !v->requested_program &&
     !v->info.program && gh_om_door_break_model_room(v->model, root) == 0x701) {
   static const uint32_t authored[12] = {2,         0x02170000u, 0x254u,   0x200000u, 0x780078u, 0x5a0040u,
                                         0x80ff00u, 0,           0x30004u, 0x300u,    0xffffu,   0};
   return !memcmp(p, authored, sizeof(authored)) ? room : 0;
 }
 /* 16FEA0/170188/170470 virtual C4 each issue root-attached R700.SES
  * 2:0 followed by 2:2. Preserve both independent original PCM slots. */
 if (room == 0x700 && kind >= 0x403 && kind <= 0x405 && gh_om_r700_pillar_factory(v->model) &&
     v->direct_request && !v->variants && v->requested_program == v->info.program &&
     (v->info.program == 0 || v->info.program == 2)) {
   static const uint32_t authored[2][12] = {{2, 0x02170000u, 0x254u, 0x00200000u, 0x006e006eu, 0x005a0040u,
                                             0x0258012cu, 0, 0x00030005u, 0x300u, 0xffffu, 0},
                                            {0x00020002u, 0x02190001u, 0x256u, 0x00200000u, 0x007f007fu,
                                             0x005a0040u, 0x00c80000u, 0, 0x00030005u, 0x300u, 0xffffu, 0}};
   return !memcmp(p, authored[v->info.program == 2], sizeof(authored[0])) ? room : 0;
 }
 const int om307=kind==0x307&&vtable==0x423608;
 const int om346=kind==0x346&&vtable==0x426e78&&root->size>=0xda0&&root->bytes[0x2f4]==2;
 const int plank=gh_om_plank_identity(kind,vtable,root->size)&&w(root->bytes+0x214)==vtable&&
   root->bytes[0x2f4]==2;
 if(room==0x100&&(om307||plank||om346)&&v->requested_program==4&&v->info.program==4){
  /* 189818, 1969D8, 198000 and 1A17C8 select the same original R100.SES program. */
  return w(p)==0x00040002u&&w(p+4)==0x02170002u&&w(p+8)==0x254u&&w(p+12)==0x00200000u&&
    w(p+16)==0x007f007fu&&w(p+20)==0x005a0040u&&w(p+24)==0x0080fe80u&&
    !w(p+28)&&w(p+32)==0x00030004u&&w(p+36)==0x300u&&w(p+40)==0xffffu&&!w(p+44)?room:0;
 }
 if (room == 0x700 && kind == 0x301 && gh_om301_r702_break_factory(v->model) && v->direct_request &&
     !v->variants && v->requested_program == 0xf && v->info.program == 0xf) {
   /*186F50's original R700.SES2:F, sample2 at1AFB0. */
   static const uint32_t authored[12] = {0x000f0002u, 0x02170002u, 0x254u,      0x00200000u,
                                         0x00780078u, 0x005a0040u, 0x0080ff00u, 0,
                                         0x00030005u, 0x300u,      0xffffu,     0};
   return !memcmp(p, authored, sizeof(authored)) ? room : 0;
 }
 if (room == 0x701 && kind == 0x301 && gh_om301_r702_break_factory(v->model) && v->direct_request &&
     !v->variants && v->requested_program == 0xf && v->info.program == 0xf) {
   /* R701.SES uses the same 186E68 cue with sample 2. */
   return w(p) == 0x000f0002u && w(p + 4) == 0x02170002u && w(p + 8) == 0x254u &&
                  w(p + 12) == 0x00200000u && w(p + 16) == 0x00780078u && w(p + 20) == 0x005a0040u &&
                  w(p + 24) == 0x0080ff00u && !w(p + 28) && w(p + 32) == 0x00030004u &&
                  w(p + 36) == 0x300u && w(p + 40) == 0xffffu && !w(p + 44)
              ? room
              : 0;
 }
 if (room == 0x702 && kind == 0x301 && gh_om301_r702_break_factory(v->model) && v->direct_request &&
     !v->variants && v->requested_program == 0xf && v->info.program == 0xf) {
   /* R702.SES section0+20+15*30, sample1 at section2+10. */
   return w(p) == 0x000f0002u && w(p + 4) == 0x02170001u && w(p + 8) == 0x254u &&
                  w(p + 12) == 0x00200000u && w(p + 16) == 0x00780078u && w(p + 20) == 0x005a0040u &&
                  w(p + 24) == 0x0080ff00u && !w(p + 28) && w(p + 32) == 0x00030005u &&
                  w(p + 36) == 0x300u && w(p + 40) == 0xffffu && !w(p + 44)
              ? room
              : 0;
 }
 if(room==0x101&&(kind==0x30b||kind==0x30c)&&gh_om_r101_cylinder_break_factory(v->model,NULL)&&
    v->requested_program==0xf&&v->info.program==0xf){
  /* Original18E128 uses R101.SES2:F, not another room's same table index. */
  return w(p)==0x000f0002u&&w(p+4)==0x02170003u&&w(p+8)==0x254u&&w(p+12)==0x00200000u&&
    w(p+16)==0x007f007fu&&w(p+20)==0x005a0040u&&w(p+24)==0x0080ff00u&&
    !w(p+28)&&w(p+32)==0x00030004u&&w(p+36)==0x300u&&w(p+40)==0xffffu&&!w(p+44)?room:0;
 }
 /* R104's registered OM32F plays the inherited break followed by
  * 19C090's fixed bank 2 program 13. Both use the original root. */
 if(room==0x104&&kind==0x32f&&vtable==0x4259d8u&&root->size==0x920&&
    v->requested_program==0x13&&v->info.program==0x13&&gh_om_fragment_break_factory(v->model)){
  return w(p)==0x00130002u&&w(p+4)==0x02170002u&&w(p+8)==0x254u&&w(p+12)==0x00200000u&&
    w(p+16)==0x006e006eu&&w(p+20)==0x005a0040u&&w(p+24)==0x0080ff00u&&
    !w(p+28)&&w(p+32)==0x00030004u&&w(p+36)==0x300u&&w(p+40)==0xffffu&&!w(p+44)?room:0;
 }
 if(room==0x104&&kind==0x332&&vtable==0x425c78u&&root->size>=0x8a0&&
    v->requested_program==0x10&&v->info.program==0x10){
  /* 19CB48 uses R104.SES program 10 when the gong breaks. */
  return w(p)==0x00100002u&&w(p+4)==0x02170001u&&w(p+8)==0x254u&&w(p+12)==0x00200000u&&
    w(p+16)==0x007f007fu&&w(p+20)==0x005a0040u&&w(p+24)==0x0080ff00u&&
    !w(p+28)&&w(p+32)==0x00030004u&&w(p+36)==0x300u&&w(p+40)==0xffffu&&!w(p+44)?room:0;
 }
 /* Original1C2DA0 virtual C0: all six placed R202 graves use SES2:2E. */
 if(room==0x202&&gh_om_is_grave_fragment(kind)&&gh_om_fragment_break_factory(v->model)&&
    v->requested_program==0x2e&&v->info.program==0x2e&&root->size>=0x5f8&&h(root->bytes+0x5f6)==0x2e){
  return w(p)==0x002e0002u&&w(p+4)==0x02250000u&&w(p+8)==0x256u&&w(p+12)==0x00200000u&&
    w(p+16)==0x00780078u&&w(p+20)==0x005a0040u&&w(p+24)==0x0080fe00u&&
    !w(p+28)&&w(p+32)==0x00030004u&&w(p+36)==0x300u&&w(p+40)==0xffffu&&!w(p+44)?room:0;
 }
 /* 19F588 requests R203's own SES2:0. Its bit0 and sample57E0
  * differ from R103's otherwise similar prop cue; authenticate all48 bytes. */
 if (room == 0x203 && kind == 0x33f && v->requested_program == 0 && v->info.program == 0 &&
     gh_om33f_break_factory(v->model)) {
   return w(p) == 2 && w(p + 4) == 0x02170000u && w(p + 8) == 0x254u && w(p + 12) == 0x00200000u &&
                  w(p + 16) == 0x007f007fu && w(p + 20) == 0x005a0040u && w(p + 24) == 0x0080ff00u &&
                  !w(p + 28) && w(p + 32) == 0x00030005u && w(p + 36) == 0x300u && w(p + 40) == 0xffffu &&
                  !w(p + 44)
              ? room
              : 0;
 }
 /* Original1B22A8 delegates to1C2820. R803.SES2:0 is its own
  * authored positional cue; retain the registered OM381 factory owner. */
 if (room == 0x803 && kind == 0x381 && vtable == 0x4284a0u && root->size == 0x980 &&
     w(root->bytes + 0x214) == vtable && v->direct_request && !v->requested_program && !v->info.program &&
     !v->variants && gh_om_fragment_break_factory(v->model)) {
   static const uint32_t authored[12] = {2,         0x02170000u, 0x254u,   0x200000u, 0x780078u, 0x5a0040u,
                                         0x80ff00u, 0,           0x30005u, 0x300u,    0xffffu,   0};
   return !memcmp(p, authored, sizeof(authored)) ? room : 0;
 }
 /* R301 placedOM309: original1C2D60's room2:0 uses its own SES
  * flags32=00030005 and PCM102C0. Keep the real break factory and
  * existing positional duplicate/age/detach lifecycle. */
 if (room == 0x301 && kind == 0x309 && vtable == 0x4237e8u && root->size == 0x9c0 &&
     w(root->bytes + 0x214) == vtable && v->direct_request && !v->variants && !v->requested_program &&
     !v->info.program && gh_om309_break_factory(v->model)) {
   static const uint32_t authored[12] = {2,           0x02170000u, 0x254u,      0x00200000u,
                                         0x007f007fu, 0x005a0040u, 0x0080ff00u, 0,
                                         0x00030005u, 0x300u,      0xffffu,     0};
   return !memcmp(p, authored, sizeof(authored)) ? room : 0;
 }
 if (room == 0x703 && kind == 0x42f && vtable == 0x422928u && root->size == 0x920 && v->direct_request &&
     !v->requested_program && !v->info.program && !v->variants && gh_om_fragment_break_factory(v->model)) {
   static const uint32_t authored[12] = {2,         0x02170000u, 0x254u,   0x200000u, 0x780078u, 0x5a0040u,
                                         0x80ff00u, 0,           0x30005u, 0x300u,    0xffffu,   0};
   return !memcmp(p, authored, sizeof(authored)) ? room : 0;
 }
 if(v->requested_program||v->info.program)return 0;
 const int box=kind==0x30a&&vtable==0x4238d8;
 const int registered_fragment=(gh_om_is_ceramic_fragment(kind)&&gh_om_fragment_break_factory(v->model))||
    (kind==0x309&&gh_om309_break_factory(v->model))||
    (kind==0x304&&gh_om304_break_factory(v->model));
 if(registered_fragment){}
 else if(room==0x100){
  const int door=kind==0x300&&vtable==0x422f90;
  const int barrel=kind==0x305&&vtable==0x423400&&root->size>=0x5f8&&!h(root->bytes+0x5f6);
  if(!door&&!barrel&&!box)return 0;
 }else if(room==0x101){
  const int door=(kind==0x313&&vtable==0x424128)||(kind==0x330&&vtable==0x425b90);
  if(!door&&!box&&!(kind==0x304&&vtable==0x423338))return 0;
 }else if(room==0x102){
  const int ceramic=((kind==0x338&&vtable==0x426180)||(kind==0x303&&vtable==0x423230))&&gh_om_fragment_break_factory(v->model);
  const int door=gh_om_door_break_room(root)==0x102&&gh_om_registered_model_owner(v->model,NULL);
  if(!ceramic&&!door&&(kind!=0x309||vtable!=0x4237e8))return 0;
 }else if(room==0x105){
  /* 188C88 -> 1C29D0 -> 1C2D60 reads the placed object's +5F6.
   * Only R105's program zero uses the verified CAB0 sample here. */
  /* 37D760 can rebuild the same voice with its selected pitch after
   * 1C3540 advanced the barrel to phase 1. No fresh cue starts there. */
  if(box){
   if(!gh_om30a_break_factory(v->model))return 0;
  }else if(kind!=0x305||!v->direct_request||!gh_om305_break_factory(v->model,v->door_spatial&&v->pitch_setup))return 0;
 }else if(room==0x103){
  const int fixture=kind==0x33f&&vtable==0x4267f8;
  if(!box&&!fixture)return 0;
 }else return 0;
 const unsigned gain=registered_fragment?h(p+16):room==0x100?120:127;
 if(w(p)!=2||w(p+4)!=0x02170000u||w(p+8)!=0x254u||w(p+12)!=0x00200000u||
    w(p+16)!=gain*0x10001u||w(p+20)!=0x005a0040u||w(p+24)!=0x0080ff00u||
    w(p+28)||w(p+32)!=0x00030004u||w(p+36)!=0x300u||w(p+40)!=0xffffu||w(p+44))
  return 0;
 return room;
}

static gh_voice_status attached_profile(gh_se_voice_engine*s,const uint8_t*p,int spatial_levels,
 int reverb_index,int alternate_pan)
{
 if(p[6]>=128||p[7]>=128||p[8]>=128||p[6]+(unsigned)p[7]+1>51)return unsupported(s,0x37cf00);
 if((!spatial_levels&&h(p+0x10)!=h(p+0x12))||h(p+0x10)>128||h(p+0x12)>128||
    h(p+0x14)!=64||h(p+0x16)!=(unsigned)alternate_pan||h(p+0x1c)||h(p+0x28)!=(unsigned)reverb_index||
    h(p+0x2a)||w(p+0x2c))return unsupported(s,0x2ce588);
 return GH_VOICE_OK;
}
/* 2CBF78 mode 2 compares signed EE ages and keeps the first equal-age node. */
static int youngest_attached_duplicate(const gh_se_voice_engine *s,
 const struct voice *candidate)
{
 int youngest=-1;
 uint32_t youngest_order=0;
 const uint32_t age_limit=UINT32_C(0x80000000)+candidate->descriptor[0x22];
 for(int i=s->head;i!=-1;i=s->voices[i].next){
  const struct voice *old=s->voices+i;
  uint32_t order=old->ee_age^UINT32_C(0x80000000);
  if(old->info.bank!=candidate->info.bank||old->info.program!=candidate->info.program||
     order>age_limit||(youngest>=0&&order>=youngest_order))continue;
  youngest=i;
  youngest_order=order;
 }
 return youngest;
}

/* 1F7E48 evaluates X²+Y², then adds Z² and takes the VU square root.
 * Keep each step binary32 under the surrounding request's numeric policy. */
static float duplicate_distance(const float listener[4],const float source[4])
{
 volatile float x=listener[0]-source[0];
 volatile float y=listener[1]-source[1];
 volatile float z=listener[2]-source[2];
 volatile float xx=x*x,yy=y*y,zz=z*z;
 volatile float xy=xx+yy;
 volatile float xyz=xy+zz;
 return sqrtf(xyz);
}

static int r103_roulette_windup_cue(const struct voice *voice)
{
 const gh_actor_model *model=voice->model;
 const uint8_t *row=voice->descriptor;
 const unsigned program=(unsigned)voice->info.program;
 const int heavy=program==0x120;
 return voice->source_owner&&!voice->requested_bank&&(heavy||program==0x3f)&&
    voice->requested_program==voice->info.program&&!voice->info.bank&&voice->part_index==-1&&
     model&&model->work&&(r100_player_roulette_source(voice,0x2300)||
       model->work->room==0x103||model->work->room==0x104||model->work->room==0x200)&&
    model->root.bytes&&
    model->root.size>=0x300&&model->root.original_vtable214==0x41d220&&
    h(model->root.bytes+0x2fe)==0x100&&h(model->root.bytes+0x2f4)==0x2300&&
    w(row)==program<<16&&w(row+4)==(heavy?0x01000092u:0x0114002bu)&&
    w(row+8)==(heavy?0x264u:0x25au)&&w(row+12)==0x00230000u&&
    w(row+16)==(heavy?0x00780078u:0x00640064u)&&w(row+20)==0x005a0040u&&
    !w(row+24)&&w(row+28)==0x00ff0000u&&w(row+32)==(heavy?0x00060005u:4u)&&
    !w(row+36)&&w(row+40)==0xffffu&&!w(row+44);
}

/* Keep already verified cue contracts primary, including their original
 * sample-descriptor retry rules; the common capability fills new domains. */
static int legacy_attached_descriptor(const gh_se_voice_engine *s,const struct voice *candidate)
{
  if (candidate->registered_r301_player_cannon)
    return r301_player_cannon_pcm(candidate, candidate->info.bank, candidate->info.program,
                                  candidate->descriptor, NULL);
  if (r704_core30_voice(candidate, NULL, NULL))
    return 1;
  if (r206_rock_profile(candidate, candidate->info.bank, candidate->info.program, candidate->descriptor,
                        NULL) &&
      r206_rock_bank(s->registry))
    return 1;
  if (r801_a8_adx_clip(s, candidate) || r203_em0b_shot_clip(s, candidate) ||
      r203_guard_adx_clip(s, candidate) || r704_adx_clip(s, candidate))
    return 1;
  if(r302_signal8f_adx_clip(s,candidate))return 1;
  if (em60_heavy22_adx(s, candidate))
    return 1;
  if (om350_adx_clip(s, candidate))
    return 1;
  if (candidate->registered_r201_machine == 3)
    return r201_machine_control_profile(candidate, candidate->info.bank, candidate->info.program,
                                        candidate->descriptor, NULL) &&
           r201_machine_control_pcm_bank(s->registry, candidate);
  if (r201_machine_adx_clip(s, candidate))
    return 1;
  if (r407_shutter_profile(candidate, candidate->info.bank, candidate->info.program, candidate->descriptor,
                           NULL))
    return 1;
  if (r500_drinking_profile(candidate, candidate->info.bank, candidate->info.program, candidate->descriptor,
                            NULL) &&
      r500_drinking_bank(s->registry))
    return 1;
  if ((candidate->info.bank != 2 || candidate->info.program != 10 || candidate->descriptor[0x22] != 3) &&
      !r204_3bb_voice_profile(candidate, candidate->info.bank, candidate->info.program,
                              candidate->descriptor, NULL) &&
      !r404_press_voice_profile(candidate, candidate->info.bank, candidate->info.program,
                                candidate->descriptor, NULL) &&
      !ol29_voice_profile(candidate, candidate->info.bank, candidate->info.program, candidate->descriptor,
                          NULL) &&
      !scene_door_open_profile(candidate) && !room_prop_break_profile(candidate) &&
      !om_rocker_profile(candidate, candidate->info.bank, candidate->info.program, candidate->descriptor,
                         NULL) &&
      !item_drop_profile(candidate) && !core_grab_sequence(candidate) &&
      !core_heavy_recoil_sequence(s, candidate) && !r103_dialogue_clip(s, candidate) &&
      !r103_roulette_windup_cue(candidate) &&
      !emad_room_loop(candidate, candidate->info.bank, candidate->info.program, candidate->descriptor)) {
    if (!om363_ground_voice_profile(candidate, candidate->info.bank, candidate->info.program,
                                    candidate->descriptor, NULL) &&
        !registered_object_core_cue(candidate, candidate->info.bank, candidate->info.program,
                                    candidate->descriptor, NULL) &&
        !radial_or_om364_one_shot(candidate, candidate->info.bank, candidate->info.program,
                                  candidate->descriptor, NULL) &&
        !r601_handcart_loop(candidate, candidate->info.bank, candidate->info.program,
                            candidate->descriptor) &&
        !r101_om364_fuse_loop(candidate, candidate->info.bank, candidate->info.program,
                              candidate->descriptor) &&
        !enemy_reaction_profile(candidate, candidate->info.bank, candidate->info.program,
                                candidate->descriptor, NULL) &&
        !enemy_state71_sequence_profile(candidate, candidate->info.bank, candidate->info.program,
                                        candidate->descriptor, NULL) &&
        !enemy_local_cue_profile(candidate, candidate->info.bank, candidate->info.program,
                                 candidate->descriptor, NULL) &&
        !r103_paired_attack_voice_profile(candidate, candidate->info.bank, candidate->info.program,
                                          candidate->descriptor, NULL) &&
        !r100_devil_rise_cue(candidate, candidate->info.bank, candidate->info.program,
                             candidate->descriptor, NULL) &&
        !r100_devil_idle_cue(candidate, candidate->info.bank, candidate->info.program,
                             candidate->descriptor, NULL) &&
        !transform_recoil_cue(candidate, candidate->info.bank, candidate->info.program,
                              candidate->descriptor, NULL) &&
        !r100_devil_retreat_cue(candidate, candidate->info.bank, candidate->info.program,
                                candidate->descriptor, NULL) &&
        !enemy_attack_sequence_profile(candidate, candidate->info.bank, candidate->info.program,
                                       candidate->descriptor, NULL) &&
        !em0a_attack_voice_profile(candidate, candidate->info.bank, candidate->info.program,
                                   candidate->descriptor, NULL) &&
        !enemy_death_cue_profile(candidate, candidate->info.bank, candidate->info.program,
                                 candidate->descriptor, NULL) &&
        !core_knockdown_profile(candidate, candidate->info.bank, candidate->info.program,
                                candidate->descriptor, NULL) &&
        !core_enemy_attack_profile(candidate, candidate->info.bank, candidate->info.program,
                                   candidate->descriptor, NULL) &&
        !core_enemy_turn_profile(candidate, candidate->info.bank, candidate->info.program,
                                 candidate->descriptor, NULL) &&
        !centered_enemy_motion_profile(candidate, candidate->info.bank, candidate->info.program,
                                       candidate->descriptor, NULL) &&
        !em0a_timed_profile(candidate, candidate->info.bank, candidate->info.program,
                            candidate->descriptor) &&
        !ema2_timer_cue_profile(candidate, candidate->info.bank, candidate->info.program,
                                candidate->descriptor, NULL) &&
        !ema3_recovery_cue(candidate, candidate->info.bank, candidate->info.program, candidate->descriptor,
                           NULL) &&
        !core_r101_weapon_player_impact_profile(candidate, candidate->info.bank, candidate->info.program,
                                                candidate->descriptor, NULL) &&
        !enemy_pressure_cue_profile(candidate, candidate->info.bank, candidate->info.program,
                                    candidate->descriptor, NULL) &&
        !core_fall_impact_profile(candidate, candidate->descriptor) &&
        !core_grab_impact_profile(candidate, candidate->descriptor) &&
        !core_ground_impact_profile(candidate, candidate->descriptor) &&
        !(candidate->requested_program == 0xff &&
          core_close_impact_profile(candidate, candidate->descriptor)) &&
        !r103_hurt5_impact_profile(candidate, candidate->descriptor, NULL) &&
        !r102_ticket_spawn_profile(candidate, candidate->descriptor) &&
        !enemy_scene_motion_sample(candidate, candidate->info.bank, candidate->info.program,
                                   candidate->descriptor) &&
        !boost_impact_voice(candidate, candidate->info.bank, candidate->info.program, candidate->descriptor,
                            NULL) &&
        !player_active_heat_voice(candidate, candidate->info.bank, candidate->info.program,
                                  candidate->descriptor, NULL) &&
        !core_enemy_footstep_profile(candidate, candidate->info.bank, candidate->info.program,
                                     candidate->descriptor, NULL) &&
        !core_r102_weapon_contact(candidate, candidate->info.bank, candidate->info.program,
                                  candidate->descriptor, NULL) &&
        !weapon_swing_profile(candidate, candidate->info.bank, candidate->info.program,
                              candidate->descriptor, NULL))
      return 0;
  }
 return 1;
}
static gh_voice_status attached_duplicate(gh_se_voice_engine *s,struct voice *candidate,
 int *suppressed)
{
 *suppressed=0;
 if(!candidate->descriptor[0x22])return GH_VOICE_OK;
 if(!registered_finite_voice_profile(s,candidate,NULL)&&!legacy_attached_descriptor(s,candidate))
  return unsupported(s,0x2cbf78);
 int index=youngest_attached_duplicate(s,candidate);
 if(index<0)return GH_VOICE_OK;
 const struct voice *old=s->voices+index;
 /* Original 2CDA80 sets bit0 after successful 2CE588. All currently
  * admitted producers use delay zero, including origin requests. */
 /* Original2CE1EC tests node+0C bit0 before the distance comparison.
  * Native voices have already completed2CE588 even when the host update
  * marks their next pitch/gain work pending again. */
 /*2CE1EC sees the original ready bit set after2CE588. A host
  * spatial/pitch update pending flag does not undo that guest bit.
  * Keep the same youngest/age/program selection above. */
 if (old->info.native_voice && candidate->registered_finite_voice &&
     r700_em0d25_finite_voice(candidate, NULL, NULL) &&
     registered_finite_voice_profile(s, candidate, NULL)) {
   *suppressed = 1;
   return GH_VOICE_OK;
 }
 if (old->info.native_voice && candidate->registered_finite_voice &&
     (r700_native_front_voice(candidate, NULL, NULL) || r700_native_grab_voice(candidate, NULL, NULL) || r700_native15_voice(candidate, NULL, NULL)) &&
     registered_finite_voice_profile(s, candidate, NULL)) {
   *suppressed = 1;
   return GH_VOICE_OK;
 }
 /* Original2CE1EC checks the completed native node's ready bit,
  * not a later host spatial-update pending flag. Retain the already
  * selected youngest/age/program node for this exact R700 EM24 lane. */
 if (old->info.native_voice && candidate->registered_finite_voice && candidate->model &&
     candidate->model->motion_owner && gh_r700_em24_recovery_binding(&candidate->model->motion_owner->b) &&
     r702_em24_melee_voice(candidate, NULL, NULL) && registered_finite_voice_profile(s, candidate, NULL)) {
   *suppressed = 1;
   return GH_VOICE_OK;
 }
 if(old->info.native_voice&&candidate->registered_finite_voice&&
    em56_combo16_finite(candidate,NULL,NULL)&&registered_finite_voice_profile(s,candidate,NULL)){
  *suppressed=1;return GH_VOICE_OK;
 }
 if(!old->info.pending||
    (old->info.source_position[0]==candidate->info.source_position[0]&&
     old->info.source_position[1]==candidate->info.source_position[1]&&
     old->info.source_position[2]==candidate->info.source_position[2])){
  *suppressed=1;
  return GH_VOICE_OK;
 }
 gh_se_attached_environment env={0};
 gh_voice_status status=candidate->probe(candidate->probe_context,
     candidate->info.source_position,0,&env,&s->frontier);
 if(status)return status;
 float listener[4];
 memcpy(listener,env.listener_position_c0,sizeof(listener));
 float old_distance=duplicate_distance(listener,old->info.source_position);
 float candidate_distance=duplicate_distance(listener,candidate->info.source_position);
 if(!isfinite(old_distance)||!isfinite(candidate_distance)||old->info.native_voice)
  return unsupported(s,0x2cbf78);
 if(old_distance<=candidate_distance)*suppressed=1;
 else drop(s,index,0); /* 2CE3E8 unlinks the older pending voice. */
 return GH_VOICE_OK;
}

static gh_voice_status r407_shutter_request_body(gh_se_voice_engine*s,const void*owner,const void*key,const gh_scene_meshes*meshes,uint32_t mesh_handle,gh_se_attached_probe probe,void*probe_context,gh_se_attached_random random,void*random_context,uint32_t*handle){
 if(!s||!owner||!key||!meshes||!probe||!handle)return GH_VOICE_ARGUMENT;*handle=0;s->frontier=0;
 const gh_scene_mesh_object*mesh=NULL;gh_title_player_view root;
 if(!meshes->work||meshes->work->room!=0x407||gh_scene_meshes_registered_root(meshes,mesh_handle,&mesh,&root)||memcmp(mesh->descriptor.mesh.name,"shutter0",8))return unsupported(s,0x2cbf78);
 unsigned index=64;for(unsigned i=0;i<64;i++)if(s->voices[i].used==2&&s->voices[i].source_owner==owner&&s->voices[i].request_key==key){index=i;break;}
 if(index==64){for(index=0;index<64&&s->voices[index].used;index++){}if(index==64)return GH_VOICE_OK;
  struct voice candidate={.used=2,.part_index=-1,.source_owner=owner,.request_key=key,.probe=probe,.probe_context=probe_context,.random=random,.random_context=random_context,.requested_bank=2,.requested_program=0xba,.registered_r407_scroll=1,.scroll_meshes=meshes,.scroll_handle=mesh_handle,.scroll_root=root.bytes,.scroll_scp=meshes->scp.bytes,.scroll_script=mesh->descriptor.script.bytes};
  gh_voice_status e=source_position(&candidate,1);if(e)return e;s->voices[index]=candidate;
 }
 struct voice*v=s->voices+index;if(v->scroll_meshes!=meshes||v->scroll_handle!=mesh_handle||v->probe!=probe||v->probe_context!=probe_context||!r407_scroll_live(v))return unsupported(s,0x2cbf78);
 if(!v->setup_stage){gh_audio_status got=gh_audio_get_program(s->registry,2,0xba,0,v->descriptor);if(got==GH_AUDIO_DISABLED||got==GH_AUDIO_BOUNDS||got==GH_AUDIO_NOT_FOUND){drop(s,(int)index,0);return GH_VOICE_OK;}if(got)return unsupported(s,0x374cb8);
  if(!r407_shutter_profile(v,2,0xba,v->descriptor,NULL))return unsupported(s,0x2cdff0);v->info.bank=2;v->info.program=0xba;
  int suppressed=0;gh_voice_status e=attached_duplicate(s,v,&suppressed);if(e)return e;if(suppressed){drop(s,(int)index,0);return GH_VOICE_OK;}v->setup_stage=1;
 }
 if(v->setup_stage==1){gh_se_attached_environment env={0};gh_voice_status e=probe(probe_context,v->info.source_position,0,&env,&s->frontier);if(e)return e;v->info.position_mode=2;v->flags18=4;v->flags1c=0;
  e=attached_profile(s,v->descriptor,0,0,90);if(e)return e;e=prepare_pcm(s,2,0xba,v->descriptor,v);if(e)return e;v->priority=v->descriptor[8];v->group_first=v->descriptor[6];v->group_count=v->descriptor[7]+1;v->replace_equal=(v->descriptor[0xe]&0x20)!=0;v->setup_stage=2;
 }
 if(!++s->serial)++s->serial;v->info.original_handle=s->serial;v->used=1;v->request_key=NULL;v->random=NULL;v->random_context=NULL;v->setup_stage=0;v->next=s->head;s->head=(int)index;*handle=s->serial;return GH_VOICE_OK;
}

gh_voice_status gh_se_voice_request_r407_shutter_002cba48(gh_se_voice_engine*s,const void*owner,const void*key,const gh_scene_meshes*meshes,uint32_t mesh_handle,gh_se_attached_probe probe,void*probe_context,gh_se_attached_random random,void*random_context,uint32_t*handle){
 fenv_t env;if(feholdexcept(&env))return GH_VOICE_PLATFORM;if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_VOICE_PLATFORM;}
 const gh_voice_status e=r407_shutter_request_body(s,owner,key,meshes,mesh_handle,probe,probe_context,random,random_context,handle);if(fesetenv(&env))return GH_VOICE_PLATFORM;return e;
}

/* Original11C608's pending literalD6/B4 has already consumed the borrowed810
 * sampler. Its source registration outlives the lender and later actor modes. */
static int long_grab_death_record(const gh_actor_model *model,const gh_motion_sound_request *request,
 const gh_sequence_sound_proof *origin,int program)
{
 const gh_actor_motion *motion=model?model->motion_owner:NULL;
 return request&&origin&&motion&&request==&motion->pending_sound&&
    (program==0xd6||program==0xb4)&&origin->model==model&&!origin->source_bank&&!origin->bank&&
    origin->source_program==program&&origin->program==program&&!origin->source_flags&&!origin->variations&&!request->part&&
    !request->argument7&&!request->argument8&&gh_actor_motion_bound_long_grab_death(motion)&&
    origin->resource==motion->b.borrowed_resource_snapshot.bytes&&
    origin->resource_bytes==motion->b.borrowed_resource_snapshot.file_extent&&
    origin->sequence_offset==motion->sequence_offset;
}
static int long_grab_death_source_live(const struct voice *v)
{
 const gh_object_view *r=&v->long_grab_death_resource;const gh_actor_model *m=v->model;
 const int program=v->sequence_long_grab_b4?0xb4:0xd6;
 return (v->sequence_long_grab_death!=v->sequence_long_grab_b4)&&
    v->long_grab_death_origin.source_program==program&&v->long_grab_death_origin.program==program&&
    m&&m->native_identity==m&&m->bound&&m->parts_ready&&
    m->root.bytes==v->long_grab_death_player&&m->root.original_vtable214==0x41d220&&
    m->root.size>=GH_TITLE_PLAYER_BYTES&&r->source.owner&&r->file_extent_known&&
    r->file_extent<=r->size&&r->bytes==v->long_grab_death_origin.resource&&
    r->file_extent==v->long_grab_death_origin.resource_bytes&&
    !gh_game_objects_validate_source(r->source.owner,&r->source,r->bytes,r->file_extent);
}
static int retained_long_grab_death_proof(const gh_se_voice_engine *s,const void *owner,const void *key,
 const gh_actor_model *model,const gh_motion_sound_request *request,gh_sequence_sound_proof *out)
{
 if(!s)return 0;
 for(unsigned i=0;i<64;++i){const struct voice *v=s->voices+i;
  if(v->used!=2||(!v->sequence_long_grab_death&&!v->sequence_long_grab_b4)||
     v->source_owner!=owner||v->request_key!=key)continue;
  const gh_motion_sound_request *r=&v->long_grab_death_request;
  if(!request||model!=v->model||request!=key||!long_grab_death_source_live(v)||
     request->model!=r->model||request->actor!=r->actor||request->other_actor!=r->other_actor||
     request->part!=r->part||request->bank!=r->bank||request->program!=r->program||
     request->argument7!=r->argument7||request->argument8!=r->argument8||
     request->sequence_owner!=r->sequence_owner||request->sequence_record_index!=r->sequence_record_index||
     request->sequence_surface!=r->sequence_surface||memcmp(request->sequence_record,r->sequence_record,12))return -1;
  *out=v->long_grab_death_origin;return 1;
 }
 return 0;
}
static gh_voice_status attached_request_body(gh_se_voice_engine*s,const void*owner,const void*key,gh_actor_model*model,int32_t part,int16_t bank,int16_t program,uint32_t flags,int32_t delay,gh_se_attached_probe probe,void*probe_context,gh_se_attached_random random,void*random_context,uint32_t*handle,const gh_sequence_sound_proof *origin,int resolved_origin,const gh_om_item_heat_benefit *roulette,const char **disposition){
 if(!owner||!key||!model||!probe||model->native_identity!=model||!model->bound||!model->parts_ready||!model->root.bytes||model->root.size<0x5ac||part < -1||(part>=0&&(uint32_t)part>=model->part_count))return GH_VOICE_ARGUMENT;
 if(flags||delay)return unsupported(s,0x2cdff0);
 /* This recovered direct prop call cannot borrow another owner, part,
  * SEQ source or stale resource to enter the shared duplicate/PCM path. */
 if (bank == 2 && program == 0 && model->work && model->work->room == 0x203 && model->root.size >= 0x300 &&
     h(model->root.bytes + 0x2fe) == 0x33f && (part != -1 || origin || !gh_om33f_break_factory(model)))
   return unsupported(s, 0x2cbf78);

 /* Only the direct root producer in181DE8 can request this row. */
 if (bank == 2 && program == 6 && model->work && model->work->room == 0x703 && model->root.size >= 0x300 &&
     h(model->root.bytes + 0x2fe) == 0x42e &&
     (part != -1 || origin || model->root.bytes[0x2f5] || !gh_om42e_r703_break_factory(model)))
   return unsupported(s, 0x2cbf78);

 /* Original199580/199594 requests R200.SES2:2 on OM325's root.
  * That authored row is disabled: the normal374CB8 lookup below must
  * return handle0 without a variant draw, PCM decode or finite voice.
  * Authenticate the real producer without substituting another break row. */
 if (model->work && model->work->room == 0x200 && h(model->root.bytes + 0x2fe) == 0x325 && bank == 2 &&
     program == 2 && (origin || part != -1 || !gh_om325_break_factory(model)))
   return unsupported(s, 0x2cbf78);
 /* Authenticate this newly recovered caller before the shared variant draw. */
 if(program==4&&bank!=0&&bank!=2&&bank!=3&&model->enemy_entry&&model->work&&
    gh_enemy278_is_r303_partner(&model->enemy_entry->request,model->work->room)){
  if(!resolved_origin||!r303_partner_voice_origin(model,part,program,origin,key))return unsupported(s,0x2cbf78);
 }
 const gh_om_factory *r301_ball_factory = NULL;
 const gh_om_object *r301_ball = NULL;
 if (!origin && !bank && program == 0x104 && model->work && model->work->room == 0x301 &&
     h(model->root.bytes + 0x2fe) == 0x3b2) {
   if (part != -1 || !gh_om_r301_ball_sound_request(model, key) ||
       !(r301_ball = gh_om_r301_ball_sound_owner(model, &r301_ball_factory)))
     return unsupported(s, 0x2cbf78);
 }
 gh_object_source_witness birth_source={0};int birth_source_known=0;
 const gh_om_factory *item_factory=NULL;const gh_om_object *item_spawn=NULL;
 if (!bank &&
     (((program == 0xfa || program == 0xfb) && model->work &&
       (model->work->room == 0x204 || model->work->room == 0x301 || model->work->room == 0x500) &&
       h(model->root.bytes + 0x2fe) == 0x3da) ||
      (program == 0xfa && (h(model->root.bytes + 0x2fe) == 0x3e2 || h(model->root.bytes + 0x2fe) == 0x3dc ||
                           gh_om_roulette_orbs(h(model->root.bytes + 0x2fe)))) ||
      (program == 0xfb && h(model->root.bytes + 0x2fe) == 0x3dc))) {
   item_spawn = registered_item_spawn_owner(model, &item_factory);
   if (origin || part != -1 || !item_spawn ||
       ((program == 0xfb || h(model->root.bytes + 0x2fe) == 0x3da) &&
        !gh_om_r700_casket_sound_request(model, key)))
     return unsupported(s, 0x2cbf78);
 }

 /* The sequence proof authenticates registered enemies against their own
  * resource. Check that source before variant MT; PL00 borrowing and legacy
  * direct calls retain their independent contracts. */
 if(origin&&gh_enemy_entry_model_is_registered(model)){
  if(!finite_resource_source(model,origin->resource,origin->resource_bytes,&birth_source))
   return unsupported(s,0x2cbf78);
  birth_source_known=1;
 }
 unsigned index=64;for(unsigned i=0;i<64;i++)if(s->voices[i].used==2&&s->voices[i].source_owner==owner&&s->voices[i].request_key==key){index=i;break;}
 if(index!=64){
  const struct voice *v=s->voices+index;
  if(!!v->roulette_item_handle!=!!roulette||(roulette&&
      (v->roulette_item_handle!=roulette->handle||v->object_factory!=roulette->bindings.factory||
       !same_finite_source(&v->item_spawn_resource.source,&roulette->source))))
   return unsupported(s,0x2cbf78);
 }
 int r301_player_cannon_birth = 0;
 if (index == 64 && !bank && origin && origin->model == model && model->motion_owner &&
     gh_r301_cannon_binding(&model->motion_owner->b) && h(model->root.bytes + 0x2f4) == 6 &&
     model->root.bytes[0x2f6] == 3 && part == -1 && key == &model->motion_owner->pending_sound) {
   const gh_actor_motion *t = model->motion_owner;
   static const uint32_t records[2][3] = {{0xca0001, 3, 0}, {0x170002, 0, 0}};
   const unsigned i = (unsigned)origin->record_index;
   if (origin->record_index < 2 && origin->resource == t->b.resource &&
       origin->resource_bytes == t->b.resource_bytes && !origin->source_bank && !origin->source_flags &&
       t->bound && t->complete && t->sequence_valid && t->motion.offset == w(t->b.resource + 0x94c) &&
       t->sequence_offset == w(t->b.resource + 0x950) && origin->sequence_offset == t->sequence_offset &&
       !t->flags && !t->start_frame_bits && t->blend_frames == 3 &&
       ((!i && origin->source_program == 0xca && origin->variations == 3 && program >= 0xca &&
         program <= 0xcc) ||
        (i == 1 && origin->source_program == 0x17 && !origin->variations && program == 0x17)) &&
       literal_pending_sound_row(t, 2, i, records[i]))
     r301_player_cannon_birth = 2;
 }
 if (index == 64 && !bank && (program == 0xce || program == 0x111) && model->work &&
     model->work->room == 0x301 && model->root.bytes && model->root.size >= 0x300 &&
     h(model->root.bytes + 0x2fe) == 0x100 && h(model->root.bytes + 0x2f4) == 6) {
   if (origin || part != -1 ||
       !gh_player_r301_cannon_sound_request(model, (const gh_motion_sound_request *)key))
     return unsupported(s, 0x2cbf78);
   r301_player_cannon_birth = 1;
 }
 /* Only R801 sequence records on part 16 can claim the three core
  * variants. A direct cue has no sequence owner to inspect here. */
 const int a8_birth=index==64&&r801_a8_sound_birth(model,part,program,key,origin);
 const unsigned ac_core_birth=index==64&&origin&&part==16&&model->work&&model->work->room==0x801&&
  model->enemy_entry?r801_ac_sound_birth(model,part,program,key,origin):0;
 unsigned r801_birth=0;
 if (model->work && model->work->room == 0x801 && w(model->root.bytes + 0x564) == 0x26a && bank &&
     (program == 20 || program == 34 || program == 30 || program == 43 || program == 40 || program == 4 ||
      program == 5 || program == 7 || program == 0xa || program == 0xb || program == 0xe ||
      ((program == 33 || program == 36 || program == 38) && a8_birth)) &&
     index == 64) {
   int32_t actual = -1;
   r801_birth = r801_wait_birth(model, part, program, key, origin);
   if (!r801_birth || !model->enemy_entry ||
       !gh_enemy_se_banks_uses_registry(model->enemy_entry->b.banks, s->registry) ||
       gh_enemy_se_resolve_002cb418(model->enemy_entry->b.banks, 0x26a, &actual) || actual != bank)
     return unsupported(s, 0x2cbf78);
 }
 if(index==64&&!origin&&!bank&&(program==1||program==0x121)&&
    gh_enemy_entry_model_is_r103_balcony(model)&&model->root.size>0x17b7&&
    w(model->root.bytes+0x17b4)==6){
  const struct voice gate={.model=model,.part_index=part,.direct_request=1,.source_owner=owner,
    .requested_bank=bank,.requested_program=program};
  if(!registered_critical_birth(&gate))return unsupported(s,0x2cbf78);
 }
 if(index==64&&!origin&&!bank&&(program==1||program==0x121)&&
    gh_enemy_entry_model_is_r103_balcony(model)&&model->root.size>0x17b7&&
    w(model->root.bytes+0x17b4)==24&&(h(model->root.bytes+0x3ac)&0x20u)){
  const struct voice gate={.model=model,.part_index=part,.direct_request=1,.source_owner=owner,
    .requested_bank=bank,.requested_program=program};
  if(!registered_critical_birth(&gate))return unsupported(s,0x2cbf78);
 }
 /* The dead R101 fourth-wave receiver cannot borrow CORE121's
  * generic PCM fallback when the paid Square or old C1 is stale. */
 if (index == 64 && !origin && !bank && (program == 1 || program == 0x121) && model->work &&
     model->work->room == 0x101 && model->root.bytes && model->root.size >= 0x17b8 &&
     gh_enemy_entry_model_is_r101_wave4(model) && w(model->root.bytes + 0x2f4) == 2u &&
     !h(model->root.bytes + 0x54a) && w(model->root.bytes + 0x17b4) == 6) {
   const struct voice gate = {.model = model,
                              .part_index = part,
                              .direct_request = 1,
                              .source_owner = owner,
                              .request_key = key,
                              .requested_bank = bank,
                              .requested_program = program};
   if (!registered_critical_birth(&gate))
     return unsupported(s, 0x2cbf78);
 }
 /* A clamped EM04 MD2 critical cannot use CORE121's generic PCM
  * fallback when its actual producer receipt is stale or contradictory. */
 if(index==64&&!origin&&!bank&&(program==1||program==0x121)&&model->work&&model->work->room==0x103&&
    model->root.size>=0x568&&h(model->root.bytes+0x2fe)==0x204&&w(model->root.bytes+0x564)==0x20a&&
    !h(model->root.bytes+0x54a)){
  const struct voice gate={.model=model,.part_index=part,.direct_request=1,.source_owner=owner,.request_key=key,
    .requested_bank=bank,.requested_program=program};
  if(!registered_critical_birth(&gate))return unsupported(s,0x2cbf78);
 }
 /* The retained twin Give2A emits both271D5C and271DF4. CORE121's
  * generic PCM fallback must not bypass this producer's birth proof. */
 if(index==64&&!origin&&!bank&&(program==1||program==0x121)&&model->work&&model->work->room==0x103&&
    model->root.size>=0x17b8&&h(model->root.bytes+0x2fe)==0x204&&
    (w(model->root.bytes+0x564)==0x214||w(model->root.bytes+0x564)==0x215)&&
    h(model->root.bytes+0x2f4)==0x101u&&
    (w(model->root.bytes+0x17b4)==5||w(model->root.bytes+0x17ac)==h(model->root.bytes+0x54a)+5u)){
  /* The ordinary 271DA8 arm also requests CORE121 during SEQ800.
   * A forged cleared bit cannot turn an authored critical into that arm. */
  const uint8_t *actor=model->root.bytes;
  const gh_actor_motion *motion=model->motion_owner;
  uint16_t count,flags;
  const uint8_t *rows=gh_twin_sample_intervals(motion,actor,1,&count,&flags);
  int amplified=!!(h(actor+0x3ac)&0x100u);
  if(rows)for(unsigned i=0;!amplified&&i<count;i++){
   const uint8_t *span=rows+8*i;
   amplified=(h(span+4)&0x100u)&&motion->sequence_time>=h(span)&&motion->sequence_time<=h(span+2);
  }
  if((amplified||program==1)&&(part!=-1||!gh_enemy_r103_twin_activation_critical(model)))
   return unsupported(s,0x2cbf78);
 }
 /* A native R200 CORE7C may not fall through to generic PCM when its
  * synchronous274238 request or restored Take source is invalid. */
 if (index == 64 && !origin && !bank && program == 0x7c && model->motion_owner &&
     gh_r200_square_resource(&model->motion_owner->b) &&
     (part != -1 || !gh_r200_counter_sound_request(model, (const gh_motion_sound_request *)key)))
   return unsupported(s, 0x2cbf78);
 /* This literal R103 producer is274238(arg1), after its01006900 store.
  * Do not let the generic CORE fallback admit a fresh wrong-phase/owner cue. */
 if(index==64&&!origin&&!bank&&program==0x7c&&model->work&&model->work->room==0x103&&
    model->root.size>=0x568&&h(model->root.bytes+0x2fe)==0x204&&w(model->root.bytes+0x564)==0x203){
  const struct voice gate={.model=model,.part_index=part};
  if(!registered_core_counter_owner(&gate)||w(model->root.bytes+0x2f4)!=0x01006900u)
   return unsupported(s,0x2cbf78);
 }
 const gh_om_object *landing_363=NULL;const gh_om_factory *landing_factory=NULL;
 const uint32_t air_kind=model->root.size>=0x568?w(model->root.bytes+0x564):0;
 /* The pressure caller keeps ordinary recoil/guard/stun, including
  * clamped HP. Authenticate it before the local14 variation draw. */
 const int em27_pressure_site=!origin&&model->work&&model->work->room==0x103&&air_kind==0x227&&
    h(model->root.bytes+0x2fe)==0x204&&
    /* The same 1B8 reaches an ordinary 12-point hit later at SEQ10.
     * Leave that separate request on its registered local voice path. */
    ((w(model->root.bytes+0x2f4)==0x14200u&&(h(model->root.bytes+0x3ac)&0x100u))||
     w(model->root.bytes+0x2f4)==0x11600u)&&
    ((!bank&&program==0xf7)||(bank&&program==0x14));
 const int em27_pressure=em27_pressure_site&&part==-1&&
    (gh_enemy_r103_leap_pressure_voice(model)||gh_enemy_r103_counter_body_pressure_voice(model));
 if(index==64&&em27_pressure_site){
  int32_t local_bank=-1;
  if(!em27_pressure||!gh_enemy_se_banks_uses_registry(model->enemy_entry->b.banks,s->registry)||
     gh_enemy_se_resolve_002cb418(model->enemy_entry->b.banks,0x227,&local_bank)||
     (bank&&bank!=local_bank))return unsupported(s,0x2cbf78);
 }
 const uint16_t pressure_action=air_kind==0x20a?h(model->root.bytes+0x2f4):0;
 const int ordinary_pressure_site=!origin&&model->work&&model->work->room==0x103&&air_kind==0x20a&&
    ((!bank&&program==0xf7)||(bank&&program==0x14))&&
    (pressure_action==0x0101||pressure_action==0x6900||pressure_action==0x0f01||
     (pressure_action==0x1500&&!(h(model->root.bytes+0x3ac)&0x100u)));
 const int ordinary_pressure=ordinary_pressure_site&&part==-1&&gh_enemy_r103_md2_pressure_voice(model);
 if(index==64&&ordinary_pressure_site){
  int32_t local_bank=-1;
  if(!ordinary_pressure||!gh_enemy_se_banks_uses_registry(model->enemy_entry->b.banks,s->registry)||
     gh_enemy_se_resolve_002cb418(model->enemy_entry->b.banks,0x20a,&local_bank)||
     (bank&&bank!=local_bank))return unsupported(s,0x2cbf78);
 }
 const int reinforcement_rear_site=!origin&&!program&&model->work&&model->work->room==0x103&&
    air_kind==0x227&&h(model->root.bytes+0x2fe)==0x204&&
    (w(model->root.bytes+0x2f4)==0x20101u||
     (w(model->root.bytes+0x2f4)==0x101u&&w(model->root.bytes+0x17b4)==6)||
     (w(model->root.bytes+0x2f4)==0x701u&&
      (w(model->root.bytes+0x17b4)==24||
       /* The rear retake has a live stun and no 26ECD0 hold bit.
        * A timed front fall can independently issue the same cue. */
       (h(model->root.bytes+0x54a)&&(w(model->root.bytes+0x16d0)&0x880u)==0x80u&&
        (w(model->root.bytes+0x17b4)==12||
         w(model->root.bytes+0x17ac)==h(model->root.bytes+0x54a)+12u)))));
 const int reinforcement_rear=reinforcement_rear_site&&part==-1&&
    (reinforcement_rear_voice_producer(model)||reinforcement_front_voice_producer(model)||reinforcement_leap_fall_voice_producer(model));
 if(index==64&&reinforcement_rear_site){
  int32_t actual_bank=-1;
  if(!reinforcement_rear||!gh_enemy_se_banks_uses_registry(model->enemy_entry->b.banks,s->registry)||
     gh_enemy_se_resolve_002cb418(model->enemy_entry->b.banks,0x227,&actual_bank)||bank!=actual_bank)
   return unsupported(s,0x2cbf78);
 }
 /* CORE8C is a direct26F120 call, not a530 SEQ or local0 cue. */
 const int reinforcement_stun_site=!origin&&!bank&&program==0x8c&&model->work&&
    model->work->room==0x103&&air_kind==0x227&&h(model->root.bytes+0x2fe)==0x204&&
    /* Front recoil (0101) has its own existing direct stun producer. */
    (w(model->root.bytes+0x2f4)==0x20101u||h(model->root.bytes+0x2f4)==0x1d01u);
 const int reinforcement_stun=reinforcement_stun_site&&part==-1&&
    reinforcement_rear_stun_voice_producer(model);
 if(index==64&&reinforcement_stun_site&&!reinforcement_stun)return unsupported(s,0x2cbf78);
 const int boss_air=air_kind==0x214||air_kind==0x215;
 const int air_cue=h(model->root.bytes+0x2f4)==0x0901&&
    (program==0xf6||program==0xf7||program==4||program==0x14);
 const int transform_air=air_cue&&air_kind==0x220;
 if(transform_air&&(origin||part!=-1||!transform_air_request(model,bank,program,s->registry)))
    return unsupported(s,0x2cbf78);
 /* The own-A68 0801v1 callback is254958 local0, not a generic
  * airborne bank fallback. Classify by the actual recipient state even
  * when the producer witness is corrupt, then require the full witness. */
 /* 271810 can issue impact 2A before 254958 while state 0801
  * is already installed. Only 0 and its two voice variants belong here. */
 if (index == 64 && !origin && bank >= 1 && program >= 0 && program <= 2 && model->work &&
     model->work->room == 0x103 && model->root.size >= 0x17d0 && h(model->root.bytes + 0x2fe) == 0x204 &&
     w(model->root.bytes + 0x564) == 0x20a && w(model->root.bytes + 0x2f4) == 0x01000801u) {
   const struct voice gate = {.model = model,
                              .part_index = part,
                              .direct_request = 1,
                              .source_owner = owner,
                              .request_key = key,
                              .requested_bank = bank,
                              .requested_program = program};
   int32_t actual = -1;
   if (!r103_md2_jump_voice_birth(&gate) || !model->enemy_entry->b.banks ||
       !gh_enemy_se_banks_uses_registry(model->enemy_entry->b.banks, s->registry) ||
       gh_enemy_se_resolve_002cb418(model->enemy_entry->b.banks, 0x20a, &actual) || actual != bank)
     return unsupported(s, 0x2cbf78);
 }
 const int arena_air=air_cue&&model->work&&model->work->room==0x103&&
    h(model->root.bytes+0x2fe)==0x204&&(air_kind==0x20a||boss_air);
 const int card_air=air_cue&&model->work&&model->root.size>=0x642&&air_kind==0x227&&
    (gh_registered_em27_room_air(model)||gh_enemy_entry_model_is_r101_gate_guard(model)||
     gh_enemy_entry_model_is_r101_wave4(model)||
     (h(model->root.bytes+0x2fe)==0x202&&
      ((model->work->room==0x101&&h(model->root.bytes+0x640)==9)||
       (model->work->room==0x105&&h(model->root.bytes+0x640)==2)))||
     gh_enemy_entry_model_is_r103_balcony(model));
 const int gate_air=air_cue&&air_kind==0x20a&&model->work&&model->work->room==0x102&&
    h(model->root.bytes+0x2fe)==0x202;
 const int attached_air=air_cue&&air_kind==0x203&&model->work&&
    (model->work->room==0x101||(model->work->room==0x103&&model->motion_owner&&
      gh_actor_motion_registered_arena_deflect(&model->motion_owner->b)));
 if((arena_air||gate_air||card_air||attached_air)&&(origin||part!=-1||
    !air_recovery_cue(model,bank,program,boss_air,card_air,attached_air,s->registry)))return unsupported(s,0x2cbf78);
 const int arena_deflect=index==64&&!bank&&program==0xf6&&model->work&&model->work->room==0x103&&
    h(model->root.bytes+0x2fe)==0x204&&((air_kind==0x203&&!attached_air)||(air_kind==0x227&&!card_air)||
    /* Classify the MD0 request before validating its C1. A corrupt
     * borrow must reach the strict guard below, never escape its scope. */
    air_kind==0x200||(air_kind==0x20a&&!arena_air));
 const int md2_deflect=arena_deflect&&air_kind==0x20a;
 const int em56_deflect = index == 64 && !bank && program == 0xf6 && model->work &&
                          model->work->room == 0x806 && model->enemy_entry &&
                          model->enemy_entry->request.dependency_kind == 0x256;
 if (em56_deflect &&
     (origin || part != -1 || w(model->root.bytes + 0x2f4) != 0x6f00u || !model->motion_owner ||
      model->motion_owner->b.model != model || !gh_em56_deflect_clip(model->motion_owner)))
   return unsupported(s, 0x2cbf78);

 if(arena_deflect&&(origin||part!=-1||w(model->root.bytes+0x2f4)!=0x6f00||
    !model->motion_owner||model->motion_owner->b.model!=model||
    !(md2_deflect?gh_actor_motion_arena_md2_deflect(&model->motion_owner->b):
      gh_actor_motion_arena_default_deflect(&model->motion_owner->b))||
    !gh_actor_motion_bound_deflect(model->motion_owner,md2_deflect?0xb64:0x3bc)))return unsupported(s,0x2cbf78);
 if(index==64&&bank==2&&(program==0x15||program==0x16)&&model->root.size>=0x300&&
    h(model->root.bytes+0x2fe)==0x3bb&&(origin||part!=-1||
     !gh_om3bb_fire_voice_issued(model,program,key)))return unsupported(s,0x2cbf78);
 /* CORE121 also has a generic PCM path. A new direct 271DF4 request
  * after the lethal 271D5C must retain the same validated damage. */
 if(index==64&&!origin&&!bank&&program==0x121&&model->work&&model->work->room==0x100&&
    model->root.size>=0x17b8&&model->enemy_entry&&model->enemy_entry->request.object_kind==0x202&&
    (model->enemy_entry->request.dependency_kind==0x200||model->enemy_entry->request.dependency_kind==0x203)&&
    w(model->root.bytes+0x2f4)==0x0701&&!h(model->root.bytes+0x54a)&&(h(model->root.bytes+0x3ac)&0x100u)&&
    w(model->root.bytes+0x17b4)==24&&(part!=-1||!registered_opening_lethal_critical(model)))
    return unsupported(s,0x2cbf78);
 const gh_om_object *dagger_impact=NULL;const gh_om_factory *dagger_factory=NULL;
 if(index==64&&!bank&&program==0x101&&(h(model->root.bytes+0x2fe)==0x365||h(model->root.bytes+0x2fe)==0x37e)){
  if(origin||part!=-1||!gh_om_r202_dagger_sound_request(model,(const gh_motion_sound_request*)key)||
    !(dagger_impact=gh_om_r202_dagger_owner(model,&dagger_factory)))return unsupported(s,0x2cbf78);
 }
 /*109A80's373 CORE111 must come from the real committed120 Take,
  *not merely another PL00 callback in this room. Capture once for PCM. */
 const int r301_player111_site = !origin && !bank && program == 0x111 && model->work &&
                                 model->work->room == 0x301 && model->root.original_vtable214 == 0x41d220 &&
                                 h(model->root.bytes + 0x2fe) == 0x100;
 gh_object_view r301_player111_resource = {0};
 const int r301_player111 = r301_player111_site && part == -1 &&
                            gh_player_r301_368_combo_sound_request(
                                model, (const gh_motion_sound_request *)key, &r301_player111_resource);
 /* PL00's cannon controller also issues CORE111. Only the live
  * combo receipt grants this additional source. The other producers
  * retain their own validation in the ordinary request path. */
 const int r700_player111_site = !origin && !bank && program == 0x111 && model->work &&
                                 (model->work->room == 0x700 || model->work->room == 0x401) &&
                                 model->root.original_vtable214 == 0x41d220 &&
                                 h(model->root.bytes + 0x2fe) == 0x100;
 const int r700_player111 =
     r700_player111_site && part == -1 &&
     gh_player_r700_projectile_sound_request(model, (const gh_motion_sound_request *)key);
 if (r700_player111_site && !r700_player111)
   return unsupported(s, 0x2cbf78);
 const gh_om_object *r700_36a_hit = NULL;
 const gh_om_factory *r700_36a_factory = NULL;
 /*1CDFFC: EM75's realR40136A issues the same original CORE2 after
  *CD13 completes. Keep its synchronous landing_sound/stage2 request,
  *registry/DAT epoch capture and detached finite tail identical toR700. */
 if (index == 64 && model->work && (model->work->room == 0x700 || model->work->room == 0x401) &&
     (h(model->root.bytes + 0x2fe) == 0x36a || h(model->root.bytes + 0x2fe) == 0x373)) {
   const int native373=h(model->root.bytes+0x2fe)==0x373;
   if (origin || part != -1 || bank || program != 2 ||
       !(native373 ? gh_om_r700_373_sound_request(model, (const gh_motion_sound_request *)key)
                   : gh_om_r700_36a_sound_request(model, (const gh_motion_sound_request *)key)) ||
       !(r700_36a_hit = native373 ? gh_om_r700_373_registered_owner(model, &r700_36a_factory)
                                  : gh_om_r700_36a_registered_owner(model, &r700_36a_factory)))
     return unsupported(s, 0x2cbf78);
 }
 const gh_om_object*r801_projectile_hit=NULL;const gh_om_factory*r801_projectile_factory=NULL;
 const gh_om_object*em0b_projectile=NULL;const gh_om_factory*em0b_factory=NULL;
 if(index==64&&model->root.original_vtable214==0x4290c8){
  if(!bank&&program==2&&model->work&&model->work->room==0x801){
   if(origin||part!=-1||!gh_om3be_r801_hit_sound_request(model,(const gh_motion_sound_request*)key)||
    !(r801_projectile_hit=gh_om3be_r801_registered_owner(model,&r801_projectile_factory)))return unsupported(s,0x2cbf78);
  }else{
  if(origin||part!=-1||!gh_om3be_em0b_sound_request(model,(const gh_motion_sound_request*)key)||
     !(em0b_projectile=gh_om3be_em0b_registered_owner(model,&em0b_factory)))return unsupported(s,0x2cbf78);
  const gh_om3be_state*shot=(const gh_om3be_state*)em0b_projectile->initialization;int32_t actual=-1;
  if(!gh_enemy_se_banks_uses_registry(shot->em0b_shooter->b.banks,s->registry)||
     gh_enemy_se_resolve_002cb418(shot->em0b_shooter->b.banks,0x20b,&actual)||actual!=bank||program!=0x23)return unsupported(s,0x2cbf78);
  }
 }
 /* Keep R302 on the common finite PCM path. Only its two direct
  * Move callbacks require a live key before consuming variant MT. */
 const int em52_hit=model->enemy_entry&&model->work&&
  gh_enemy252_is_r302_entry(&model->enemy_entry->request,model->work->room)&&bank!=0&&!origin&&(program==8||!program);
 if(index==64&&em52_hit){int32_t actual=-1;
  const gh_motion_sound_request *cue=(const gh_motion_sound_request*)key;
  if(part!=-1||!(program?gh_enemy_r302_death_sound_request(model,cue):gh_enemy_r302_square_sound_request(model,cue))||
     !gh_enemy_se_banks_uses_registry(model->enemy_entry->b.banks,s->registry)||
     gh_enemy_se_resolve_002cb418(model->enemy_entry->b.banks,0x252,&actual)||actual!=bank)
    return unsupported(s,0x2cbf78);
 }
 const gh_late_boss*late_death_profile=model->enemy_entry&&model->work?
  gh_late_boss_placement(&model->enemy_entry->request,model->work->room):NULL;
 const int late_death_site =
     late_death_profile &&
     (late_death_profile->dependency == 0x250 || late_death_profile->dependency == 0x260 ||
      late_death_profile->dependency == 0x264 ||
      (late_death_profile->dependency == 0x256 && model->work->room == 0x806)) &&
     !origin && bank != 0 && (program == 8 || program == 0x23);
 const int late_death_birth=late_death_site&&part==-1&&gh_enemy_late_death_sound_request(model,(const gh_motion_sound_request*)key);
 if(index==64&&late_death_site){int32_t actual=-1;
  if(!late_death_birth||!gh_enemy_se_banks_uses_registry(model->enemy_entry->b.banks,s->registry)||
   gh_enemy_se_resolve_002cb418(model->enemy_entry->b.banks,late_death_profile->dependency,&actual)||actual!=bank)
   return unsupported(s,0x2cbf78);
 }
 const int r202_reaction_site=model->enemy_entry&&model->work&&
  (gh_enemy203_is_r202_entry(&model->enemy_entry->request,model->work->room)||
   (program==0x1e&&model->motion_owner&&gh_r700_em24_recovery_binding(&model->motion_owner->b))||
   (model->work->room==0x206&&program==0x1e&&
    gh_r202_escort_model(model,&model->enemy_entry->object.view)))&&
  !origin&&bank!=0&&(model->enemy_entry->request.entry_number?
    (program==10||program==11||program==0x1e||!program):(program==8||program==0x23||program==0));
 const int r202_reaction_birth=r202_reaction_site&&!origin&&part==-1&&
  gh_enemy_r202_reaction_sound_request(model,(const gh_motion_sound_request*)key);
 if(index==64&&r202_reaction_site){int32_t actual=-1;
   if (!r202_reaction_birth || !gh_enemy_se_banks_uses_registry(model->enemy_entry->b.banks, s->registry) ||
       gh_enemy_se_resolve_002cb418(model->enemy_entry->b.banks,
                                    model->work->room == 0x700                 ? 0x224
                                    : model->enemy_entry->request.entry_number ? 0x205
                                                                               : 0x251,
                                    &actual) ||
       actual != bank)
     return unsupported(s, 0x2cbf78);
 }
 const int ol0e_site = ((bank == 2 && (program == 0x2d || program == 0x2e || program == 4)) || (!bank && program == 0xa)) && model->work &&
                       model->work->room == 0x700 && model->root.size >= 0x300 &&
                       h(model->root.bytes + 0x2fe) == 0x40e;
 const int ol0e_birth = ol0e_site && !origin && part == -1 && gh_ol0e_break_sound_request(model, key);
 if (index == 64 && ol0e_site && (!ol0e_birth || !(bank ? ol0e_break_bank(s->registry) : ol0e_core_bank(s->registry))))
   return unsupported(s, 0x2cbf78);
 const int rock_site=bank==2&&(program==0x2d||program==0x30)&&model->work&&model->work->room==0x206&&
  model->root.size>=0x300&&h(model->root.bytes+0x2fe)==0x35e;
 const int rock_birth=rock_site&&!origin&&part==-1&&gh_om35e_sound_request(model,(const gh_motion_sound_request*)key);
 if(index==64&&rock_site&&(!rock_birth||!r206_rock_bank(s->registry)))return unsupported(s,0x2cbf78);
 const int slide_site=bank==2&&program==0x6b&&model->root.size>=0x300&&h(model->root.bytes+0x2fe)==0x429;
 const int slide_birth=slide_site&&!origin&&part==-1&&gh_ol29_direct_sound_request(model,(const gh_motion_sound_request*)key);
 if(index==64&&slide_site&&!slide_birth)return unsupported(s,0x2cbf78);
 /* 1BC598/1BC670: only the real R300 door turn can issue this root cue.
  * Birth is phase0; already prepared voices retain their canonical owner. */
 if (index == 64 && model->work && model->work->room == 0x300 && model->root.size >= 0x300 &&
     (h(model->root.bytes + 0x2fe) == 0x300 || h(model->root.bytes + 0x2fe) == 0x30f) && bank == 2 &&
     program == 3) {
   const uint8_t *root = model->root.bytes;
   const gh_motion_sound_request *q = key;
   const char *archive = NULL;
   if (origin || part != -1 || !r300_door_voice_owner(model) || root[0x2f4] ||
       (root[0x2f5] != 1 && root[0x2f5] != 2) || root[0x2f6] || !q || q->model != model ||
       q->actor != &gh_om_registered_model_owner(model, NULL)->view || q->bank != 2 || q->program != 3 ||
       q->part || q->other_actor || q->argument7 || q->argument8 || q->sequence_owner ||
       gh_audio_external_path(s->registry, 2, &archive) || strcmp(archive, "se/r300.afs"))
     return unsupported(s, 0x2cbf78);
 }
 /* Original1BC598/1BC670: native OM333 opening and closing root cue.
  * The loaded R507 descriptor/PCM and canonical placed owner persist
  * through duplicate suppression and the ordinary finite PCM tail. */
 if (index == 64 && model->work && model->work->room == 0x507 && bank == 2 && program == 3) {
   const gh_om_object *door = gh_om_registered_model_owner(model, NULL);
   const gh_motion_sound_request *q = key;
   const char *archive = NULL;
   const uint8_t *root = model->root.bytes;
   if (origin || part != -1 || !r507_door_voice_owner(model) || !door || !root || root[0x2f4] ||
       (root[0x2f5] != 1 && root[0x2f5] != 2) || root[0x2f6] || !q || q->model != model ||
       q->actor != &door->view || q->bank != 2 || q->program != 3 || q->part || q->other_actor ||
       q->argument7 || q->argument8 || q->sequence_owner ||
       gh_audio_external_path(s->registry, 2, &archive) || strcmp(archive, "se/r507.afs"))
     return unsupported(s, 0x2cbf78);
 }
 const int r505_3b0_site = model->work && model->work->room == 0x505 && model->root.bytes &&
                           model->root.size == 0x640 && h(model->root.bytes + 0x2fe) == 0x3b0 &&
                           bank == 2 && program == 0x71;
 const gh_om_factory *r505_3b0_factory = NULL;
 const gh_om_object *r505_3b0_object =
     r505_3b0_site && !origin && part == -1 &&
             gh_om3b0_sound_request(model, (const gh_motion_sound_request *)key)
         ? gh_om3b0_registered_owner(model, &r505_3b0_factory)
         : NULL;
 if (r505_3b0_site && !r505_3b0_object)
   return unsupported(s, 0x2cbf78);
 const int r300_ticket_site = model->work && model->work->room == 0x300 && model->root.size >= 0x614 &&
                              h(model->root.bytes + 0x2fe) == 0x3b3 &&
                              ((bank == 2 && (program == 0x89 || program == 0x8a || program == 0x8e ||
                                              program == 0x8f || program == 0xab)) ||
                               (!bank && program == 0xa));
 const int r300_ticket_birth = r300_ticket_site && !origin && part == -1 &&
                               gh_om3b3_sound_request(model, (const gh_motion_sound_request *)key);
 const gh_om_factory *r300_ticket_factory = NULL;
 const gh_om_object *r300_ticket_object =
     r300_ticket_birth ? gh_om3b3_registered_owner(model, &r300_ticket_factory) : NULL;
 if (index == 64 && r300_ticket_site && !r300_ticket_object)
   return unsupported(s, 0x2cbf78);
 const gh_om_object *r201_machine_object = NULL;
 const gh_om_factory *r201_machine_factory = NULL;
 const unsigned r201_machine_kind = r201_machine_voice_birth(model, part, bank, program, key, origin,
                                                             &r201_machine_object, &r201_machine_factory);
 const int r201_machine_site = model->work && model->work->room == 0x201 && model->root.size >= 0x300 &&
                               ((h(model->root.bytes + 0x2fe) == 0x359 &&
                                 ((bank == 2 && (program == 0x78 || program == 0x79 || program == 0x7a ||
                                                 program == 0x7b || program == 0x7e || program == 0x87 ||
                                                 program == 0x88 || program == 0x8c || program == 0x8d)) ||
                                  (!bank && (program == 0x11c || program == 0x5b)))) ||
                                (h(model->root.bytes + 0x2fe) == 0x35c && bank == 2 && program == 0x7d));
 if (index == 64 && r201_machine_site && !r201_machine_kind)
   return unsupported(s, 0x2cbf78);
 const int press_site=bank==2&&program>=0xb5&&program<=0xb7&&
    model->root.size>=0x300&&h(model->root.bytes+0x2fe)==0x31f;
 const int press_birth=!origin&&part==1&&press_site&&
    gh_om31f_direct_sound_request(model,(const gh_motion_sound_request*)key);
 if(index==64&&press_site&&!press_birth)return unsupported(s,0x2cbf78);
 const gh_om_object*falling350=NULL;const gh_om_factory*falling350_factory=NULL;
 if(index==64&&model->root.original_vtable214==0x4272f8){
  const struct voice gate={.model=model,.part_index=part,.source_owner=owner,.request_key=key,.requested_bank=bank,.requested_program=program,.info={.bank=bank,.program=program}};
  if(!origin||!om350_sequence_origin(&gate,origin)||!(falling350=gh_om350_registered_owner(model,&falling350_factory)))return unsupported(s,0x2cbf78);
 }
 const int drinking_site=bank==2&&((program>=0x60&&program<=0x62)||program==0x51||program==0x52)&&model->work&&model->work->room==0x500&&
    h(model->root.bytes+0x2fe)==0x2a2;
 const int drinking_birth=drinking_site&&!origin&&r500_drinking_birth(model,part,program,(const gh_motion_sound_request*)key);
 if(index==64&&drinking_site&&!drinking_birth)return unsupported(s,0x2cbf78);
 const gh_enemy_weapon *ems363=NULL;
 if (index == 64 &&
     ((!bank && (program == 0x115 || program == 0x11e) &&
       (h(model->root.bytes + 0x2fe) == 0x363 || h(model->root.bytes + 0x2fe) == 0x361 ||
        (h(model->root.bytes + 0x2fe) == 0x368 && gh_ems_dropped_owner(model, &model->root, 0x368)))) ||
      (bank == 2 && program == 0x27 && h(model->root.bytes + 0x2fe) == 0x3b7 &&
       gh_ems_dropped_owner(model, &model->root, 0x3b7)))) {
   const unsigned kind = bank == 2          ? 0x3b7
                         : program == 0x115 ? (h(model->root.bytes + 0x2fe) == 0x368 ? 0x368 : 0x361)
                                            : 0x363;
   if (origin || part != -1 || h(model->root.bytes + 0x2fe) != kind)
     return unsupported(s, 0x2cbf78);
   landing_363 = gh_om_landing_363_owner(model, &model->root);
   if (landing_363) {
     for (size_t i = 0; i < model->pools->object_slots; i++)
       if (model->pools->objects[i].object == landing_363 &&
           model->pools->objects[i].kind == GH_ROOM_OBJECT_OM)
         landing_factory = model->pools->objects[i].owner;
     if (!landing_factory)
       return unsupported(s, 0x2cbf78);
   } else if (!(ems363 = gh_ems_landing_owner(model, &model->root, kind)))
     return unsupported(s, 0x2cbf78);
 }
 if(index==64){gh_sound_span a,b,c,d;gh_audio_status ready=gh_audio_bank_views(s->registry,bank,&a,&b,&c,&d);if(ready==GH_AUDIO_NOT_FOUND){*disposition="bank_missing";return GH_VOICE_OK;}if(ready)return unsupported(s,0x2cfc68);for(index=0;index<64&&s->voices[index].used;index++){}if(index==64){*disposition="pool_full";return GH_VOICE_OK;}/* GenuineEEpoolfull BEFOREMT. */
   if (gh_actor_model_sound_borrow(model))
     return GH_VOICE_ARGUMENT;
   struct voice *v = s->voices + index;
   memset(v, 0, sizeof(*v));
   v->used = 2;
   v->info.channel = NONE;
   v->model = model;
   v->attached_room = model->work ? model->work->room : 0;
   if ((!bank && (program == 0x106 || program == 0x107) && h(model->root.bytes + 0x2fe) == 0x35d) ||
       (bank == 2 && (program == 0 || program == 2) && gh_om_r700_pillar_factory(model)) ||
       (bank == 2 && program == 0xf &&
        (gh_om_r101_cylinder_break_factory(model, NULL) || gh_om301_r702_break_factory(model)))) {
     const gh_om_object *object = gh_om_registered_model_owner(model, &v->object_factory);
     if (object)
       v->object_handle = object->handle;
   }
   v->part_index = part;
   v->source_owner = owner;
   v->request_key = key;
   v->requested_bank = bank;
   v->requested_program = program;
   v->direct_request = (uint8_t)(origin == NULL);
   if (origin && r201_em00_15_birth(v, origin)){
     v->registered_r201_em00_15 = 1;
     if (model->work && (model->work->room == 0x300 || model->work->room == 0x304))
       v->r300_md0_attack_handle = model->enemy_entry->handle;
   }
   if (r505_3b0_object) {
     v->registered_r505_3b0 = 1;
     v->object_factory = r505_3b0_factory;
     v->object_handle = r505_3b0_object->handle;
     v->r505_3b0_resource = r505_3b0_object->resource;
   }
   if (r300_ticket_object) {
     v->registered_r300_ticket = 1;
     v->object_factory = r300_ticket_factory;
     v->object_handle = r300_ticket_object->handle;
     v->r300_ticket_resource = r300_ticket_object->resource;
   }
   if (r201_machine_kind) {
     v->registered_r201_machine = (uint8_t)r201_machine_kind;
     v->object_factory = r201_machine_factory;
     v->object_handle = r201_machine_object->handle;
     v->r201_machine_resource = r201_machine_object->resource;
   }
   if ((!origin && r201_pair_death_local_birth(v)) || (origin && r201_pair_death_b4_birth(v))) {
     v->registered_r201_pair_death = 1;
     v->finite_resource = model->enemy_entry->resource.bytes;
     v->finite_resource_bytes = model->enemy_entry->resource.file_extent;
     v->finite_source = model->enemy_entry->resource.source;
     v->finite_source_known = 1;
   }
   if ((!origin && r204_unarmed_death_local_birth(v)) || (origin && r204_unarmed_death_b4_birth(v))) {
     v->registered_r204_unarmed_death = 1;
     v->finite_resource = model->enemy_entry->resource.bytes;
     v->finite_resource_bytes = model->enemy_entry->resource.file_extent;
     v->finite_source = model->enemy_entry->resource.source;
     v->finite_source_known = 1;
   }
   if (!origin && r204_rest_death_impact_birth(v)) {
     v->registered_r204_rest_sound = 1;
     v->finite_resource = model->enemy_entry->resource.bytes;
     v->finite_resource_bytes = model->enemy_entry->resource.file_extent;
     v->finite_source = model->enemy_entry->resource.source;
     v->finite_source_known = 1;
   }
   if(!origin&&owner&&part==-1&&gh_player_r204_3b7_take_sound_request(model,(const gh_motion_sound_request*)key))
     v->registered_r204_3b7_player_hit=1;
   if (r200_em1a_combat_birth(v)) {
     v->registered_r200_em1a_combat = 1;
     v->finite_resource = model->enemy_entry->resource.bytes;
     v->finite_resource_bytes = model->enemy_entry->resource.file_extent;
     v->finite_source = model->enemy_entry->resource.source;
     v->finite_source_known = 1;
   }
   if (r200_em1a_group_wait_birth(v)) {
     v->registered_r200_em1a_wait = 1;
     v->finite_resource = model->enemy_entry->resource.bytes;
     v->finite_resource_bytes = model->enemy_entry->resource.file_extent;
     v->finite_source = model->enemy_entry->resource.source;
     v->finite_source_known = 1;
   }
   /* The reaction callback ends before the mixer applies pitch. Capture
 * the registered MD3 voice here while the issuing move still owns it. */
   if (!origin && owner && part == -1 && program == 8 && bank > 3 &&
       gh_enemy_r101_md3_square_death_sound_request(model, (const gh_motion_sound_request *)key))
     v->registered_r101_em0f_death = 1;
   if (v->registered_r101_em0f_death || r101_em0f_local_birth(v)) {
     v->registered_r101_em0f_local = !v->registered_r101_em0f_death;
     v->finite_resource = model->enemy_entry->resource.bytes;
     v->finite_resource_bytes = model->enemy_entry->resource.file_extent;
     v->finite_source = model->enemy_entry->resource.source;
     v->finite_source_known = 1;
   }
   if (origin && r101_em0f64_sequence_voice(v)) {
     v->registered_r101_em0f64 = 1;
     v->finite_resource = model->enemy_entry->resource.bytes;
     v->finite_resource_bytes = model->enemy_entry->resource.file_extent;
     v->finite_source = model->enemy_entry->resource.source;
     v->finite_source_known = 1;
   }
   v->registered_r301_player_cannon=(uint8_t)r301_player_cannon_birth;
   v->probe = probe;
   v->probe_context = probe_context;
   v->random = random;
   v->random_context = random_context;
   if (r301_ball) {
     v->registered_r301_ball = 1;
     v->object_factory = r301_ball_factory;
     v->object_handle = r301_ball->handle;
     v->item_spawn_resource = r301_ball->resource;
     v->finite_resource = r301_ball->resource.bytes;
     v->finite_resource_bytes = r301_ball->resource.file_extent;
     v->finite_source = r301_ball->resource.source;
     v->finite_source_known = 1;
   }
   v->registered_r801_wait = (uint8_t)r801_birth;
   if(a8_birth){v->registered_r801_a8=1;v->r801_a8_handle=model->enemy_entry->handle;
    v->sequence_resource=model->enemy_entry->resource.bytes;v->finite_source=model->enemy_entry->resource.source;v->finite_source_known=1;}
   v->registered_r801_ac_core = (uint8_t)(ac_core_birth == 8);
   v->registered_r801_aaab_core = (uint8_t)(ac_core_birth == 14 ? 1 : ac_core_birth == 15 ? 2 : 0);
   if (!origin && owner && part == -1 && bank == 1 && program == 0x2a)
     v->r202_take = (uint8_t)r202_take_start(model);
   if (r202_reaction_birth) {
     v->registered_r202_reaction = 1;
     v->r202_reaction_resource = model->enemy_entry->resource;
   }
  if(late_death_birth){v->registered_late_death=1;v->late_death_resource=model->enemy_entry->resource;}
  if(dagger_impact){v->registered_r202_dagger=1;v->object_factory=dagger_factory;v->object_handle=dagger_impact->handle;v->r202_dagger_resource=dagger_impact->resource;}
  if(r700_player111)v->registered_r700_player_111=1;
  if(r301_player111){v->registered_r301_368_player111=1;v->r301_368_player111_resource=r301_player111_resource;}
  if(r700_36a_hit){v->info.bank=bank;v->info.program=program;v->registered_r700_36a_hit=1;
   v->object_factory=r700_36a_factory;v->object_handle=r700_36a_hit->handle;
   v->r700_36a_hit_resource=r700_36a_hit->resource;}
  if(r801_projectile_hit){v->info.bank=bank;v->info.program=program;v->registered_r801_projectile_hit=1;v->object_factory=r801_projectile_factory;v->object_handle=r801_projectile_hit->handle;v->r801_projectile_hit_resource=r801_projectile_hit->resource;}
  if(em0b_projectile){v->registered_em0b_projectile=1;v->object_factory=em0b_factory;v->object_handle=em0b_projectile->handle;
   v->em0b_projectile_resource=em0b_projectile->resource;}
  if(falling350){v->info.bank=bank;v->info.program=program;v->object_factory=falling350_factory;v->object_handle=falling350->handle;v->finite_source=falling350->resource.source;v->finite_source_known=1;}
  if (ol0e_birth) {
    const gh_om_object *object = gh_ol0e_registered_owner(model, &v->object_factory);
    if (!object)
      return unsupported(s, 0x2cbf78);
    v->registered_ol0e_break = 1;
    v->object_handle = object->handle;
    v->ol0e_break_resource = object->resource;
  }
  if(rock_birth){
   const gh_om_object*object=gh_om35ef_registered_owner(model,&v->object_factory);if(!object)return unsupported(s,0x2cbf78);
   v->registered_r206_rock=1;v->object_handle=object->handle;v->r206_rock_resource=object->resource;
  }
  if(slide_birth){
   const gh_om_object*object=gh_ol29_registered_owner(model,&v->object_factory);if(!object)return unsupported(s,0x2cbf78);
   v->registered_ol29=1;v->object_handle=object->handle;v->ol29_resource=object->resource;
  }
  if(press_birth){
   const gh_om_object *object=gh_om31f_registered_owner(model,&v->object_factory);
   if(!object)return unsupported(s,0x2cbf78);
   v->registered_r404_press=1;v->object_handle=object->handle;v->r404_press_resource=object->resource;
  }
  if(drinking_birth){v->registered_r500_drinking=1;v->r500_drinking_resource=model->enemy_entry->resource;}
  if(landing_363){v->registered_om363_ground=1;v->object_factory=landing_factory;v->object_handle=landing_363->handle;v->om363_resource=landing_363->resource;}
  if(ems363){v->registered_om363_ground=1;v->ems363_factory=ems363;v->object_handle=ems363->handle;v->om363_resource=ems363->resource;}
  if(item_spawn){
   v->registered_item_spawn=1;v->object_factory=item_factory;
   v->object_handle=item_spawn->handle;v->item_spawn_resource=item_spawn->resource;
  }
  if(roulette){
   /* The sound belongs to PL00. Retain the issuer for pending retries
    * without attaching playback to the lifetime of the collected item. */
   v->roulette_item_handle=roulette->handle;v->object_factory=roulette->bindings.factory;
   v->item_spawn_resource=roulette->object->resource;
  }

  if(!origin&&!bank&&(program==1||program==0x121)&&
     registered_amplified_recipient_voice(v))v->registered_amplified_direct=1;
  if(!origin&&bank==2&&(program==0x15||program==0x16)&&part==-1&&
     gh_om3bb_fire_voice_issued(model,program,key)){
   const gh_om_object *object=gh_om3bb_registered_owner(model,&v->object_factory);
   if(!object)return unsupported(s,0x2cbf78);
   v->registered_r204_fire=1;v->object_handle=object->handle;v->r204_fire_resource=object->resource;
  }
  if(!origin&&registered_critical_birth(v)){
   v->registered_critical=1;v->critical_resource=model->enemy_entry->resource;
   if(r200_real_square_critical_birth(v)){v->registered_r200_critical=1;v->r200_critical_handle=model->enemy_entry->handle;}
   if(r103_md1_paid_square_critical_birth(v)){v->registered_r103_md1_critical=1;v->r103_md1_critical_handle=model->enemy_entry->handle;}

   if(program==0x121)v->registered_amplified_direct=1;
  }
  if(!origin&&!bank&&program==0x7c&&part==-1&&
     registered_core_counter_owner(v)&&w(model->root.bytes+0x2f4)==0x01006900u){
    v->registered_core_counter=1;
    v->counter_resource=model->enemy_entry->resource.bytes;
    v->counter_resource_bytes=model->enemy_entry->resource.file_extent;
  }
  if(!origin&&!bank&&program==5&&part==-1&&model->enemy_entry&&
     model->enemy_entry->request.object_kind==0x220){
   v->registered_transform_spawn=1;
   v->counter_resource=model->enemy_entry->resource.bytes;
   v->counter_resource_bytes=model->enemy_entry->resource.file_extent;
   v->transform_spawn_source=model->enemy_entry->resource.source;
  }
  if(!origin&&!bank&&(program==6||program==3)&&part==-1&&transform_fade_caller(model)){
   const gh_object_view *r=&model->enemy_entry->resource;
   v->registered_transform_fade=1;
   v->finite_resource=r->bytes;v->finite_resource_bytes=r->file_extent;
   v->finite_source=r->source;v->finite_source_known=1;
  }
  if(!origin&&!bank&&program==0xf6&&part==-1&&model->enemy_entry&&
     model->enemy_entry->request.object_kind==0x220){
   v->registered_transform_deflect=w(model->root.bytes+0x2f4)==0x6f00;
   v->counter_resource=model->enemy_entry->resource.bytes;
   v->counter_resource_bytes=model->enemy_entry->resource.file_extent;
   v->transform_deflect_source=model->enemy_entry->resource.source;
  }
  if(transform_air){
   v->registered_transform_air=1;v->parry_resource=model->enemy_entry->resource;
  }
  if(attached_air){
   v->registered_md1_air=1;v->parry_resource=model->enemy_entry->resource;
  }
  if(card_air){
   v->registered_card_air=1;v->parry_resource=model->enemy_entry->resource;
  }
  if(em27_pressure){v->registered_r103_em27_pressure=1;v->parry_resource=model->enemy_entry->resource;}
  if(ordinary_pressure){v->registered_r103_md2_pressure=1;v->parry_resource=model->enemy_entry->resource;}
  if(reinforcement_rear||reinforcement_stun){v->registered_reinforcement_rear=1;v->parry_resource=model->enemy_entry->resource;}
  if(arena_air||gate_air){
   v->registered_gate_md2_air=(uint8_t)gate_air;
   v->registered_r103_md2_air=(uint8_t)(arena_air&&!boss_air);
   v->registered_r103_boss_air=(uint8_t)boss_air;
   v->parry_resource=model->enemy_entry->resource;
  }
  if(em56_deflect){v->registered_em56_deflect=1;v->em56_deflect_handle=model->enemy_entry->handle;
   v->parry_resource=model->enemy_entry->resource;}
  if(arena_deflect){
   v->registered_r103_default_deflect=(uint8_t)!md2_deflect;
   v->registered_r103_md2_deflect=(uint8_t)md2_deflect;v->parry_resource=model->enemy_entry->resource;
  }
  if(!origin&&!bank&&program==0xf6&&part==-1&&em00_parry_resource(model)&&
     w(model->root.bytes+0x2f4)==0x0901&&
     (w(model->root.bytes+0x16d0)&0x1000u)){
   v->registered_em00_parry=1;v->parry_resource=model->enemy_entry->resource;
  }
  if(!origin&&!bank&&program==1&&part==-1&&model->enemy_entry&&
     model->enemy_entry->request.object_kind==0x220){
   v->registered_transform_critical=1;
   v->counter_resource=model->enemy_entry->resource.bytes;
   v->counter_resource_bytes=model->enemy_entry->resource.file_extent;
   v->transform_critical_source=model->enemy_entry->resource.source;
  }
  if(origin&&part==-1){
   /* The actor sequence proof has already checked the 117600 borrow,
    * live registry owner and literal record. Keep only this cue for PCM. */
   if(!bank&&program==0xc8&&origin->model==model&&model->work&&model->work->room==0x105&&
      model->root.size>=0x300&&model->root.original_vtable214==0x41d220&&
      w(model->root.bytes+0x2f4)==0x00013900u&&model->motion_owner&&
      model->motion_owner->b.borrowed_resource_handle&&origin->resource&&origin->resource_bytes>=0x540&&
      model->motion_owner->motion.offset==w(origin->resource+0x538)&&
      origin->sequence_offset==w(origin->resource+0x53c)&&origin->record_index==1&&
      !origin->source_bank&&origin->source_program==0xc8&&!origin->source_flags&&!origin->variations)
    v->borrowed_escape_voice=1;
   if(!bank&&program==0x10f&&birth_source_known&&part==-1&&model->enemy_entry&&
      model->motion_owner&&gh_actor_motion_bound_r406_ranged(model->motion_owner)&&
      model->root.bytes[0x2f6]==1&&model->root.bytes[0x2f7]==9&&
      key==&model->motion_owner->pending_sound&&origin->record_index==5&&!origin->source_bank&&
      origin->source_program==0x10f&&!origin->source_flags&&!origin->variations&&
      !memcmp(model->motion_owner->pending_sound.sequence_record,(const uint8_t[]){75,0,15,1,0,0,0,0,0,0,0,0},12)){
    v->registered_em56_adx=1;v->finite_resource=origin->resource;v->finite_resource_bytes=origin->resource_bytes;
   }
   if(!bank&&program==0x3d&&birth_source_known&&part==-1&&model->enemy_entry&&
      model->enemy_entry->request.object_kind==0x220&&model->enemy_entry->transform_owner){
    if(!transform_ranged_origin(model,key,origin)){drop(s,(int)index,0);return unsupported(s,0x2cbf78);}
    v->sequence_transform_ranged=1;v->sequence_resource=origin->resource;
   }
   if(registered_transform_step_origin(v,origin)){
    v->registered_transform_step=1;v->counter_resource=origin->resource;v->counter_resource_bytes=origin->resource_bytes;
   }
   if(!bank&&(program==7||program==0x134)&&model->enemy_entry&&
      ((model->enemy_entry->request.object_kind==0x202&&
        model->enemy_entry->request.dependency_kind>=0x200&&
        model->enemy_entry->request.dependency_kind<=0x203&&
        ((w(model->root.bytes+0x564)>=0x200&&w(model->root.bytes+0x564)<=0x203)||
         (r105_em27_voice_source(v)&&h(model->root.bytes+0x2f4)==0x1d01)))||
       gh_r802_short_lender(model)||gh_enemy_entry_model_is_r103_balcony(model))){
    /* The same completed caller authors CORE7 and134. Retain its exact
     * requested program as well as C1/source; it is not a model allowlist. */
    v->sequence_default_grab=2;v->counter_resource=origin->resource;
    v->default_grab_program=(uint16_t)program;
    v->counter_resource_bytes=origin->resource_bytes;
    v->default_grab_source=model->enemy_entry->resource.source;
    if(default_grab_sequence_origin(v,origin))v->sequence_default_grab=1;
   }
   if(resolved_origin&&bank!=0&&bank!=2&&bank!=3&&program==4&&r303_partner_voice_origin(v->model,v->part_index,v->requested_program,origin,key)){
    v->registered_r303_partner=1;v->r303_partner_resource=model->enemy_entry->resource;v->sequence_resource=origin->resource;
   }
   /* The 242814 introduction and the 7000 counter both issue local
    * program 4 before the variant draw. Keep the sampled source when
    * the actor advances to another phase before submission. */
   if(resolved_origin&&bank==1&&program==4&&origin->source_bank==1&&origin->source_program==4&&
      !origin->source_flags&&!origin->variations&&gh_enemy_entry_model_is_registered(model)&&
      r103_boss_voice_actor(v)){
    const gh_actor_motion *m=model->motion_owner;
    const uint8_t *r=origin->resource;
    const uint32_t state=w(model->root.bytes+0x2f4);
    const int counter=state==0x17000&&origin->record_index==0;
    const size_t row=counter?0x3b4:0x1b58;
    if((counter||(state==0x37d00&&origin->record_index==1))&&m&&key==&m->pending_sound&&
       m->b.model==model&&m->b.resource==r&&r==model->enemy_entry->resource.bytes&&
       origin->resource_bytes==model->enemy_entry->resource.file_extent&&
       origin->resource_bytes>=row+8&&m->motion.offset==w(r+row)&&
       m->sequence_offset==origin->sequence_offset&&origin->sequence_offset==w(r+row+4)&&
       h(m->pending_sound.sequence_record)==(counter?11:26)){
     v->sequence_boss_local4=1;v->sequence_resource=r;
    }
   }
   if(resolved_origin&&bank==1&&(program==5||program==6)&&origin->source_bank==1&&
      origin->source_program==program&&!origin->source_flags&&!origin->variations&&
      gh_enemy_entry_model_is_registered(model)&&r103_boss_voice_actor(v)&&
      w(model->root.bytes+0x564)==0x215&&w(model->root.bytes+0x2f4)==0x11600){
    const gh_actor_motion *motion=model->motion_owner;
    const uint8_t *r=origin->resource;
    if(motion&&motion->b.model==model&&r==model->enemy_entry->resource.bytes&&motion->b.resource==r&&
       origin->resource_bytes==model->enemy_entry->resource.file_extent&&origin->resource_bytes>=0x144&&
       motion->motion.offset==w(r+0x138)&&motion->sequence_offset==origin->sequence_offset&&
       (origin->sequence_offset==w(r+0x13c)||origin->sequence_offset==w(r+0x140))){
     v->sequence_em15_combo=1;v->sequence_resource=r;
    }
   }
   /* The matched 230F20 caller bound this ordinary resource row before
    * the actual SEQ queued CORE70. Preserve that origin through pitch setup. */
   if(((program==0x70&&!bank&&!origin->source_bank)||
       (program==6&&bank==1&&origin->source_bank==1))&&origin->source_program==program&&
      !origin->source_flags&&!origin->variations&&gh_enemy_entry_model_is_registered(model)){
    const gh_enemy_entry *entry=model->enemy_entry;
    const gh_actor_motion *motion=model->motion_owner;
    const uint32_t dependency=w(model->root.bytes+0x564);
    /* EM00 shares 230F20's 1B8/1BC call. Only the first literal CORE70
     * record uses this centered occlusion path. Do not treat its later
     * local 1:6 as an EM14/15 bank request. */
    const gh_actor_motion_invocation *call=motion?&motion->original_call:NULL;
    const int md0_core=dependency==0x200&&!bank&&program==0x70&&!origin->record_index&&
       gh_enemy_entry_model_is_default_counter(model)&&gh_enemy_entry_model_has_registered_resource(model)&&
       !entry->request.dependency_flags&&entry->initialize.model.occurrence==0&&
       call&&call->complete&&call->release_previous&&call->model==model&&call->work==entry->b.work&&
       call->resource==origin->resource&&call->resource_bytes==origin->resource_bytes&&
       call->motion_offset==motion->motion.offset&&call->candidate_offset==origin->sequence_offset&&
       !call->start_frame_bits&&call->blend_frames==5&&!(call->flags&~2u);
    if((md0_core||dependency==0x214||dependency==0x215)&&w(model->root.bytes+0x2f4)==0x00014200u&&
       motion&&motion->b.model==model&&motion->b.resource==entry->resource.bytes&&
       origin->resource==entry->resource.bytes&&origin->resource_bytes==entry->resource.file_extent&&
       origin->resource_bytes>=0x1c0&&motion->motion.offset==w(origin->resource+0x1b8)&&
       origin->sequence_offset==w(origin->resource+0x1bc)){
     v->sequence_linked_turn=1;v->sequence_resource=origin->resource;
    }
   }
  }
  if (origin && part == -1 && r408_ema3_death_b4_birth(model, origin, key)) {
    v->registered_r408_ema3_death = 1;
    v->r408_ema3_death_handle = model->enemy_entry->handle;
    v->sequence_resource = model->enemy_entry->resource.bytes;
    v->finite_source = model->enemy_entry->resource.source;
    v->finite_source_known = 1;
  }
  if (origin && part == -1 && r700_em0f_44_sound_birth(model, origin, key)) {
    v->registered_r700_em0f_44 = 1;
    v->r700_em0f_44_handle = model->enemy_entry->handle;
    v->sequence_resource = model->enemy_entry->resource.bytes;
    v->finite_source = model->enemy_entry->resource.source;
    v->finite_source_known = 1;
  }
  if (part == -1 && r700_em0f_grenade_sound_birth(model, origin, key)) {
    v->registered_r700_em0f_grenade = 1;
    v->r700_em0f_grenade_handle = model->enemy_entry->handle;
    v->sequence_resource = model->enemy_entry->resource.bytes;
    /* FINITE_STAGE4 validates the epoch before stage6 may retain it.
     *Mint it with this exact synchronous birth, including direct local0. */
    v->finite_source = model->enemy_entry->resource.source;
    v->finite_source_known = 1;
  }
  if (origin && part == -1 && r700_em24_0d_sound_birth(model, origin, key)) {
    v->registered_em24_0d = 1;
    v->r700_em24_0d_handle = model->enemy_entry->handle;
    v->sequence_resource = origin->resource;
  }
  if(origin&&part==-1&&!bank){
   const gh_actor_motion *death=model->motion_owner;
   if((program==0xb4||program==0x8d)&&death&&key==&death->pending_sound&&heavy_turn_record(model,origin,program)){
    v->sequence_heavy_turn=1;v->sequence_resource=origin->resource;
   }
   if((program==0xd6||program==0xb4)&&death&&key==&death->pending_sound&&
      long_grab_death_record(model,key,origin,program)){
    v->sequence_long_grab_death=(uint8_t)(program==0xd6);
    v->sequence_long_grab_b4=(uint8_t)(program==0xb4);
    v->long_grab_death_resource=death->b.borrowed_resource_snapshot;
    v->long_grab_death_origin=*origin;v->long_grab_death_request=death->pending_sound;
    v->long_grab_death_player=model->root.bytes;
   }
   /* Both wall clips author a CORE sound in their first SEQ record.
    * Keep the origin with the reservation while the actor advances. */
   const gh_actor_motion *wall=model->motion_owner;
   const unsigned wall_phase=model->root.bytes[0x2f6];
   if(((program==7&&wall_phase==3)||(program==0xb4&&wall_phase==5))&&
      origin->source_program==program&&!origin->source_bank&&!origin->source_flags&&
      !origin->variations&&!origin->record_index&&wall&&wall->b.model==model&&
      origin->resource==wall->b.resource&&origin->resource_bytes==wall->b.resource_bytes&&
      origin->sequence_offset==wall->sequence_offset){
    const uint8_t *actor=model->root.bytes;
    const int transform=!bank&&origin->model==model&&birth_source_known&&
        model->root.size>=0x17b8&&h(actor+0x2f4)==0x0401&&actor[0x2f7]<=1&&
        w(actor+0x17b4)==80&&gh_actor_motion_bound_transform_wall(wall,wall_phase==5);
    /* Capture the verified arena source before its next move changes the row. */
    const int arena=gh_actor_motion_bound_arena_wall(wall);
    if(arena&&(h(wall->pending_sound.sequence_record)!=1||!birth_source_known)){
     drop(s,(int)index,0);return unsupported(s,0x2cbf78);
    }
    const int north=!bank&&origin->model==model&&birth_source_known&&
        h(wall->pending_sound.sequence_record)==1&&
        (gh_actor_motion_bound_md1_wall(wall)||gh_actor_motion_bound_em27_wall(wall));
    const int r104=!bank&&origin->model==model&&birth_source_known&&
        h(wall->pending_sound.sequence_record)==1&&gh_actor_motion_bound_r104_wall(wall);
    const int late = !bank && origin->model == model && birth_source_known &&
                     h(wall->pending_sound.sequence_record) == 1 &&
                     (gh_late19_bound_wall(wall)||gh_r702_19_bound_wall(wall));
    const int r102 =
        !bank && origin->model == model && birth_source_known && key == &wall->pending_sound &&
        origin->program == program && gh_r102_wall_bound(wall) &&
        !memcmp(wall->pending_sound.sequence_record, (const uint8_t[12]){1, 0, (uint8_t)program}, 12);
    if (transform || arena || north || r104 || late || r102 || gh_actor_motion_bound_em00_wall(wall)) {
      v->sequence_r102_wall = (uint8_t)r102;
      if (r102)
        v->r102_wall_handle = model->enemy_entry->handle;
      v->sequence_late_wall = (uint8_t)late;
      v->sequence_r104_wall = (uint8_t)r104;
      v->sequence_arena_wall = (uint8_t)arena;
      v->sequence_transform_wall = (uint8_t)transform;
      if (program == 7)
        v->sequence_wall_impact = 1;
      else
        v->sequence_landing_impact = 1;
      v->sequence_resource = origin->resource;
    }
   }
   /* Capture these authentic issued SEQs before the next action can
    * replace the model's current C1. Both feed established native PCM. */
   if (!bank && program == 0 && origin->model == model && !origin->source_bank && !origin->source_flags &&
       !origin->variations && origin->source_program == 0 && origin->program == 0 &&
       origin->record_index == 10 && birth_source_known && model->motion_owner) {
     const gh_actor_motion *c = model->motion_owner;
     const gh_actor_motion_invocation *call = &c->original_call;
     if (key == &c->pending_sound && c->bound && c->complete && c->sequence_valid &&
         gh_r806_combo16_parameters(&c->b, c->motion.offset, c->sequence_offset, c->start_frame_bits,
                                    c->blend_frames, c->flags) &&
         origin->resource == c->b.resource && origin->resource_bytes == c->b.resource_bytes &&
         origin->sequence_offset == c->sequence_offset && call->complete && call->release_previous &&
         call->model == model && call->work == c->b.work && call->resource == c->b.resource &&
         call->resource_bytes == c->b.resource_bytes && call->motion_offset == c->motion.offset &&
         call->candidate_offset == c->sequence_offset && !call->start_frame_bits &&
         call->blend_frames == 3 && call->flags == c->flags &&
         !memcmp(c->pending_sound.sequence_record, (const uint8_t[]){60, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                 12)) {
       v->sequence_em56_pair_core0 = 1;
       v->sequence_resource = origin->resource;
     }
   }
   if (em56_player_release_birth(model, origin, key))
     v->sequence_em56_release = 1;
   if(program==0xcc)
     v->sequence_player_cc =
         (uint8_t)(player_square_cc_record(origin) || player_literal_cc_record(origin) ||
                   (!bank && origin->model == model && !origin->bank && !origin->source_bank &&
                    model->motion_owner && key == &model->motion_owner->pending_sound &&
                    origin->source_program == 0xcc && origin->program == 0xcc && !origin->source_flags &&
                    !origin->variations && origin->record_index == 3 && em79_throw_player_impact(v) &&
                    origin->resource == model->motion_owner->b.resource &&
                    origin->resource_bytes ==
                        model->motion_owner->b.borrowed_resource_entry->resource.file_extent &&
                    origin->sequence_offset == model->motion_owner->sequence_offset &&
                    !memcmp(model->motion_owner->pending_sound.sequence_record,
                            (const uint8_t[12]){108, 0, 0xcc}, 12)));
   if(origin->borrowed_r104_pair==1&&!origin->source_bank&&!origin->source_flags&&
      !origin->variations&&origin->source_program==0x29&&program==0x29&&origin->record_index==1){
    const gh_actor_motion *pair=model->motion_owner;
    const gh_enemy_entry *lender=pair?pair->b.borrowed_resource_entry:NULL;
    if(!lender||origin->resource!=lender->resource.bytes||origin->resource_bytes<0x1a84||
       origin->sequence_offset!=w(origin->resource+0x1a80)||
       w(pair->pending_sound.sequence_record)!=0x00290016u)return unsupported(s,0x2cbf78);
    v->sequence_r104_pair=1;v->r104_pair_resource=lender->resource;
   }
   if(origin->borrowed_grab_impact){
    v->sequence_borrowed_grab_impact=1;
    v->sequence_resource=origin->resource;
   }
   if(h(model->root.bytes+0x2fe)==0x100&&!origin->source_bank&&!origin->source_flags&&
      !origin->variations&&!origin->record_index&&origin->source_program==0xd1&&program==0xd1)
    v->sequence_player_deflect=1;
   (void)r200_short_core_origin(v,origin);
   const int normalized=gh_actor_sequence_core_footstep_base(origin);
   if(normalized==0xae&&program==0xae)v->sequence_core_ae=1;
   if(origin->source_program==0xaa&&(normalized==0xaa||normalized==0xac||
      normalized==0xb0||normalized==0xb6||normalized==0xb9)&&program==normalized)v->sequence_core_aa=1;
   if(origin->source_program==0xa0&&!origin->source_bank&&!origin->source_flags&&
      !origin->variations&&program==0xa0&&h(model->root.bytes+0x2fe)==0x202)
    v->sequence_core_a0=1;
   if(!origin->source_bank&&!origin->source_flags&&!origin->variations&&
      origin->source_program==program&&
      (program==0x83||program==0x84||program==0x85||program==0x87))
    v->sequence_core_attack=1;
   /* Fixed authored CORE8D/8E share the existing turn/recovery descriptor
    * service. Preserve its canonical registered SEQ origin while queued. */
   if(!origin->source_bank&&!origin->source_flags&&!origin->variations&&
      origin->source_program==program&&(program==0x8d||program==0x8e))
    v->sequence_core_turn=1;
   /* Original EM02 default5E0/5E8 authors one fixed CORE B4 at frame13.
    * Preserve the actual SEQ request, not a copied/direct caller claim. */
   if(program==0xb4&&origin->source_program==program&&!origin->source_bank&&
      !origin->source_flags&&!origin->variations&&!origin->record_index&&
      default_knockdown_resource(model,origin->resource,origin->resource_bytes)){
    const gh_actor_motion *fall=model->motion_owner;
    if(fall&&fall->b.model==model&&fall->b.work==model->work&&fall->bound&&fall->complete&&
       fall->sequence_valid&&fall->motion.bytes==origin->resource&&
       fall->motion.size==origin->resource_bytes&&fall->b.resource==origin->resource&&
       fall->b.resource_bytes==origin->resource_bytes&&fall->sequence_offset==origin->sequence_offset&&
       !fall->flags&&!fall->start_frame_bits&&fall->blend_frames==5&&
       origin->resource_bytes>=0x5f0&&h(fall->pending_sound.sequence_record)==13){
     for(size_t row=0x5e0;row<=0x5e8;row+=8)
      if(fall->motion.offset==w(origin->resource+row)&&origin->sequence_offset==w(origin->resource+row+4)){
       v->sequence_default_knockdown=1;v->sequence_resource=origin->resource;
       v->default_knockdown_resource_bytes=origin->resource_bytes;
      }
    }
   }
   /* Retain the bound landing sequence across duplicate checks and deferred PCM. */
   if(program==0xb4&&origin->source_program==program&&!origin->source_bank&&
      !origin->source_flags&&!origin->variations&&
      (gh_enemy_entry_model_is_registered(model)||gh_enemy_entry_model_is_registered_heavy(model))&&
      origin->resource==model->enemy_entry->resource.bytes){
    const gh_actor_motion *motion=model->motion_owner;
    if(!origin->record_index&&registered_em14_reaction_voice(v,1,0x701)&&
       origin->resource_bytes==motion->b.resource_bytes&&origin->sequence_offset==motion->sequence_offset&&
       h(motion->pending_sound.sequence_record)==13)
     v->sequence_landing_impact=1;
    if(ema2_poison_landing_motion(model)&&!origin->record_index&&
       origin->resource_bytes==motion->b.resource_bytes&&
       origin->sequence_offset==motion->sequence_offset&&
       h(motion->pending_sound.sequence_record)==53)
     v->sequence_landing_impact=1;
    if(gh_enemy_entry_model_is_registered_heavy(model)&&!origin->record_index&&
       motion&&motion->b.model==model&&origin->resource_bytes==motion->b.resource_bytes&&
       origin->resource_bytes>=0x138&&origin->sequence_offset==motion->sequence_offset&&
       motion->motion.offset==w(origin->resource+0x130)&&
       origin->sequence_offset==w(origin->resource+0x134)&&
       h(motion->pending_sound.sequence_record)==9)
     v->sequence_landing_impact=1;
    if(motion&&motion->b.model==model&&r102_em0a_voice_actor(v)&&
       gh_actor_motion_bound_em0a_standing_death(motion)&&
       origin->resource_bytes==motion->b.resource_bytes&&origin->sequence_offset==motion->sequence_offset)
     v->sequence_landing_impact=1;
    if(!origin->record_index&&r102_em0a_voice_actor(v)&&w(model->root.bytes+0x2f4)==0x00071900u&&
       origin->resource_bytes>=0x9b0&&origin->sequence_offset==w(origin->resource+0x9ac))
     v->sequence_landing_impact=1;
    if(motion&&motion->b.model==model&&model->root.bytes[0x2f6]==3&&
       gh_actor_motion_bound_em00_recoil(motion)&&origin->resource_bytes==motion->b.resource_bytes&&
       origin->sequence_offset==motion->sequence_offset&&
       (origin->sequence_offset==w(origin->resource+0x564)||
        origin->sequence_offset==w(origin->resource+0x56c)))
     v->sequence_landing_impact=1;
   }
   if(v->sequence_core_ae||v->sequence_core_aa||v->sequence_core_a0||v->sequence_core_attack||v->sequence_core_turn||v->sequence_landing_impact)
    v->sequence_resource=origin->resource;
  }
  if(resolved_origin&&part==-1&&origin&&program==origin->source_program&&default_recovery_record(origin)&&
     gh_enemy_entry_model_is_registered(model)&&
     ((h(model->root.bytes+0x2fe)==0x202&&(w(model->root.bytes+0x564)==0x200||
       w(model->root.bytes+0x564)==0x202||w(model->root.bytes+0x564)==0x203))||
       gh_enemy_entry_model_is_r103_balcony(model)||
       (w(model->root.bytes+0x564)==0x202&&gh_enemy_entry_model_requests_weapon(model,0x3b7)))&&
     (w(model->root.bytes+0x2f4)==0x00016c00u||
      /* The MD4 6B override opens the same original 3E4 and frame-7 cue. */
      (w(model->root.bytes+0x2f4)==0x00016b00u&&w(model->root.bytes+0x564)==0x202&&
       model->enemy_entry->initialize.model.occurrence==4&&
       gh_enemy_entry_model_has_registered_resource(model)&&
       origin->resource==model->enemy_entry->resource.bytes&&
       origin->resource_bytes==model->enemy_entry->resource.file_extent))){
   int32_t slot=-1;
   const gh_enemy_se_banks *banks=model->enemy_entry->b.banks;
   if(gh_enemy_se_banks_uses_registry(banks,s->registry)&&
      !gh_enemy_se_resolve_002cb418(banks,w(model->root.bytes+0x564),&slot)&&slot==bank){
    v->sequence_default_recovery=1;
    v->sequence_recovery_dependency=w(model->root.bytes+0x564);
    v->sequence_resource=origin->resource;
   }
  }
  if(resolved_origin&&origin&&part==-1&&origin->source_bank==1&&!origin->source_flags&&
     origin->source_program>=4&&origin->source_program<=7&&origin->variations<=2&&
     program>=origin->source_program&&
     (origin->variations?program-origin->source_program<origin->variations:program==origin->source_program)&&
     w(model->root.bytes+0x564)==0x227){
   v->sequence_local_attack=1;v->sequence_resource=origin->resource;
  }
  if(resolved_origin&&program==5&&md0_combo5_origin(v,origin)){
   v->sequence_md0_combo5=1;v->sequence_resource=origin->resource;
  }
  if(resolved_origin&&origin&&program==origin->source_program&&
     (program==4||program==6||program==10||program==11)&&md2_clip_origin(v,origin,1)){
   v->sequence_em0a_recovery=1;v->sequence_resource=origin->resource;
  }
  if(resolved_origin&&program==6&&md2_clip_origin(v,origin,0)){
   v->sequence_em0a_strike=1;v->sequence_resource=origin->resource;
  }
  /* The EM04 MD2 windup is a single local 6 at frame 2. Both
   * ordinary charge speeds author local 18 at frames 5 and 13. */
  if(resolved_origin&&origin&&part==-1&&origin->source_bank==1&&!origin->source_flags&&
     !origin->variations&&origin->source_program==program&&(program==6||program==18)&&
     r103_em0a_voice_actor(v)&&model->enemy_entry&&
     gh_effect_registered_em0a_charge_owner(model,&model->enemy_entry->object.view)){
   const gh_actor_motion *m=model->motion_owner;
   const uint8_t *p=model->root.bytes,*r=origin->resource;
   if(m&&m->b.model==model&&m->b.resource==r&&m->motion.bytes==r&&
      m->b.resource_bytes==origin->resource_bytes&&origin->resource_bytes>=0x974&&
      m->motion.size==origin->resource_bytes&&m->sequence_offset==origin->sequence_offset&&
      !p[0x17c3]&&!w(p+0x6ec)&&!m->flags&&!m->start_frame_bits){
    const unsigned frame=h(m->pending_sound.sequence_record);
    const int start=program==6&&w(p+0x2f4)==0x00011a00u&&!origin->record_index&&frame==2&&
        m->blend_frames==10&&m->motion.offset==w(r+0x950)&&m->sequence_offset==w(r+0x954);
    const int charge=program==18&&w(p+0x2f4)==0x00031a00u&&origin->record_index<2&&
        frame==5+8*origin->record_index&&m->blend_frames==3&&m->motion.offset==w(r+0x95c)&&
        (m->sequence_offset==w(r+0x960)||m->sequence_offset==w(r+0x964));
    if(start||charge){v->sequence_em0a_charge=1;v->sequence_resource=r;}
   }
  }
  if(resolved_origin&&origin&&part==-1&&origin->source_bank==1&&!origin->source_flags&&
     !origin->variations&&origin->source_program==18&&program==18&&
     gh_enemy_entry_model_is_registered(model)&&model->root.size>0x17c3&&
     h(model->root.bytes+0x2fe)==0x202&&w(model->root.bytes+0x564)==0x20a&&
     w(model->root.bytes+0x2f4)==0x00031a00u&&!model->root.bytes[0x17c3]&&
     !w(model->root.bytes+0x6ec)&&origin->resource_bytes>=0x964&&
     origin->sequence_offset==w(origin->resource+0x960)){
   v->sequence_em0a_charge=1;v->sequence_resource=origin->resource;
  }
  if(resolved_origin&&origin&&part==-1&&origin->source_bank==1&&
     origin->source_program==program&&(program==6||program==0x18)&&
     !origin->source_flags&&!origin->variations&&
     origin->record_index==(program==6?0u:3u)&&
     gh_enemy_entry_model_is_registered(model)&&
     w(model->root.bytes+0x2f4)==0x00011900u&&
     origin->resource==model->enemy_entry->resource.bytes&&
     origin->resource_bytes==model->enemy_entry->resource.file_extent&&
     origin->resource_bytes>=0x998&&
     ((r102_em0a_voice_actor(v)&&origin->sequence_offset==w(origin->resource+0x990))||
      north_slide_sequence(model,origin,program))){
   v->sequence_local_slide=1;v->sequence_resource=origin->resource;
  }
  /* Both registered partners use the same EM04 motion row and local SE bank. */
  if(resolved_origin&&origin&&part==-1&&
     origin->source_bank==1&&origin->source_program==program&&!origin->source_flags&&
     !origin->variations&&
     gh_enemy_entry_model_is_registered(model)&&r103_boss_voice_actor(v)&&
     w(model->root.bytes+0x2f4)==0x00011700u&&
     origin->resource==model->enemy_entry->resource.bytes&&
     origin->resource_bytes==model->enemy_entry->resource.file_extent&&origin->resource_bytes>=0x1b48&&
     (origin->sequence_offset==w(origin->resource+0x1b44)||
      (origin->resource_bytes>=0x1b4c&&origin->sequence_offset==w(origin->resource+0x1b48)&&
       program==0x1a&&origin->record_index==2)))
   v->sequence_paired_thrust=1;
  /* 2CE588 can prime a last-frame cue after the actor has selected its next motion. */
  if(bank==1&&program==17&&part==-1){
   const uint8_t *actor=r104_em03_voice_actor(v);
   if(actor&&!actor[0x2f7])
    v->r104_footstep_queued=(uint8_t)((h(actor+0x2f4)==0x0101&&actor[0x2f6]==3)||
       (h(actor+0x2f4)==0x0600&&actor[0x2f6]==1));
  }
  gh_voice_status positioned=source_position(v,1);if(positioned){drop(s,(int)index,0);s->frontier=0x2cdd18;return positioned;}
 }else if((s->voices[index].sequence_long_grab_death||s->voices[index].sequence_long_grab_b4)&&
          (!origin||!long_grab_death_source_live(s->voices+index)||
           origin->resource!=s->voices[index].long_grab_death_origin.resource||
           origin->resource_bytes!=s->voices[index].long_grab_death_origin.resource_bytes)){
  return unsupported(s,0x2cbf78);
 }else if(s->voices[index].registered_finite_voice&&
          ((s->voices[index].direct_request!=(origin==NULL))||
           (origin&&(origin->resource!=s->voices[index].finite_resource||
             origin->resource_bytes!=s->voices[index].finite_resource_bytes)))){
  /* A paused platform request cannot silently change producer/lender. */
  return unsupported(s,0x2cbf78);
 }else if(s->voices[index].sequence_default_grab&&
          (!origin||origin->resource!=s->voices[index].counter_resource||
           origin->resource_bytes!=s->voices[index].counter_resource_bytes||
           origin->source_bank||origin->bank||origin->source_program!=s->voices[index].default_grab_program||
           origin->program!=(int)s->voices[index].default_grab_program||origin->source_flags||origin->variations)){
  return unsupported(s,0x2cbf78);
 }else if(origin&&s->voices[index].registered_amplified_direct){
  /* A retained direct271810 reservation cannot turn into a SEQ request. */
  return unsupported(s,0x2cbf78);
 }else if(s->voices[index].sequence_borrowed_grab_impact&&
          (!origin||!origin->borrowed_grab_impact||origin->resource!=s->voices[index].sequence_resource)){
  return unsupported(s,0x2cbf78);
 }else if(s->voices[index].sequence_md0_combo5&&
          (!resolved_origin||!md0_combo5_origin(s->voices+index,origin)||
           origin->resource!=s->voices[index].sequence_resource)){
  return unsupported(s,0x2cbf78);
 }else if((s->voices[index].sequence_em0a_strike||s->voices[index].sequence_em0a_recovery)&&
          (!resolved_origin||!md2_clip_origin(s->voices+index,origin,s->voices[index].sequence_em0a_recovery)||
           origin->resource!=s->voices[index].sequence_resource)){
  return unsupported(s,0x2cbf78);
 }else if(s->voices[index].sequence_default_recovery&&
          (!resolved_origin||!default_recovery_record(origin)||origin->resource!=s->voices[index].sequence_resource)){
  /* The pending SEQ callback owns this reservation until it completes or aborts. */
  return unsupported(s,0x2cbf78);
 }
 struct voice*v=s->voices+index;if(v->model!=model||v->part_index!=part||v->requested_bank!=bank||v->requested_program!=program||v->probe!=probe||v->probe_context!=probe_context||v->random!=random||v->random_context!=random_context)return GH_VOICE_ARGUMENT;
 if(birth_source_known){
  if(v->finite_source_known&&!same_finite_source(&v->finite_source,&birth_source))return unsupported(s,0x2cbf78);
  if(!v->finite_source_known){v->finite_source=birth_source;v->finite_source_known=1;}
 }
 if((v->registered_r103_em27_pressure||v->registered_r103_md2_pressure)&&!registered_r103_parry_voice(v))return unsupported(s,0x2cbf78);
 if(v->registered_reinforcement_rear&&!registered_r103_parry_voice(v))return unsupported(s,0x2cbf78);
 if((v->registered_gate_md2_air||v->registered_r103_md2_air||v->registered_r103_boss_air)&&
    (!(arena_air||gate_air)||!registered_r103_parry_voice(v)))return unsupported(s,0x2cbf78);
 if(v->registered_item_spawn&&(origin||!registered_item_spawn_live(v)))
  return unsupported(s,0x2cbf78);
 if(v->registered_transform_fade&&(origin||!transform_fade_caller(model)||
    !finite_voice_owner(s,v,v->finite_resource,v->finite_resource_bytes)))
  return unsupported(s,0x2cbf78);
 if(v->sequence_r104_pair&&(!r104_pair_core29_source(v)||!origin||
    origin->borrowed_r104_pair!=1||origin->source_program!=0x29||origin->record_index!=1||
    origin->resource!=v->r104_pair_resource.bytes))return unsupported(s,0x2cbf78);
 if(v->sequence_default_grab&&
    (v->sequence_default_grab!=1||!default_grab_sequence_resource(v)))
  return unsupported(s,0x2cbf78);
#ifdef GH_NATIVE_STARTUP_QA
 v->qa_origin_present=origin!=NULL;v->qa_origin_resolved=resolved_origin!=0;
 if(origin){v->qa_origin_bank=origin->source_bank;v->qa_origin_program=origin->source_program;
  v->qa_origin_flags=origin->source_flags;v->qa_origin_variations=origin->variations;}
#endif
 if(!origin&&v->direct_request&&gh_enemy_r704_recovery_sound_request(v->model,(const gh_motion_sound_request*)v->request_key))
  v->registered_r704_recovery=1;
 if(!origin&&v->direct_request&&gh_enemy_r704_throw31_sound_request(v->model,(const gh_motion_sound_request*)v->request_key))
  v->registered_r704_throw31=1;
 if(!origin&&v->direct_request&&gh_enemy_r704_periodic_sound_request(v->model,(const gh_motion_sound_request*)v->request_key))
  v->registered_r704_periodic=1;
 if (!origin && v->direct_request &&
     gh_enemy_r704_knockdown_sound_request(v->model, (const gh_motion_sound_request *)v->request_key))
   v->registered_r704_fall = 1;
 if (!origin && v->direct_request &&
     gh_enemy_r704_death_sound_request(v->model, (const gh_motion_sound_request *)v->request_key))
   v->registered_r704_fall = 2;
 const int r704_adx_origin=origin&&(resolved_origin||!origin->source_bank)?r704_adx_birth(v,origin):0;
 if(r704_adx_origin){
  v->registered_r704_adx=(uint8_t)r704_adx_origin;v->finite_resource=origin->resource;v->finite_resource_bytes=origin->resource_bytes;
 }
 if(!v->setup_stage){v->info.bank=bank;v->info.program=program;if(bank==0&&remap_bank_program(program)){v->info.bank=3;v->info.program=(int16_t)(program-200);}gh_audio_status got=gh_audio_get_program(s->registry,v->info.bank,v->info.program,0,v->descriptor);if(got==GH_AUDIO_BOUNDS||got==GH_AUDIO_DISABLED||got==GH_AUDIO_NOT_FOUND){*disposition=got==GH_AUDIO_BOUNDS?"descriptor_bounds":got==GH_AUDIO_DISABLED?"descriptor_disabled":"descriptor_missing";drop(s,(int)index,0);return GH_VOICE_OK;}if(got)return unsupported(s,0x374cb8);v->variants=v->descriptor[0x21];v->setup_stage=1;}
 if(v->setup_stage==1){if(v->variants){if(!v->random)return unsupported(s,0x31cfe0);uint32_t word;gh_voice_status e=v->random(v->random_context,&word,&s->frontier);if(e){if(!s->frontier)s->frontier=0x31cfe0;return e;}v->info.program=(int16_t)(v->info.program+(int32_t)(word%((uint32_t)v->variants+1)));v->setup_stage=2;/* DRAWcommitted BEFORElookup/retry. */}else v->setup_stage=3;}
 if(v->setup_stage==2){gh_audio_status got=gh_audio_get_program(s->registry,v->info.bank,v->info.program,0,v->descriptor);if(got==GH_AUDIO_BOUNDS||got==GH_AUDIO_DISABLED||got==GH_AUDIO_NOT_FOUND){*disposition=got==GH_AUDIO_BOUNDS?"descriptor_bounds":got==GH_AUDIO_DISABLED?"descriptor_disabled":"descriptor_missing";drop(s,(int)index,0);return GH_VOICE_OK;}if(got)return unsupported(s,0x374cb8);v->setup_stage=3;}
 if(v->setup_stage==3){
   if (origin && v->model && v->model->work && v->model->work->room == 0x804 && v->model->root.bytes &&
       v->model->root.size >= GH_TITLE_PLAYER_BYTES) {
     const uint8_t *rp = v->model->root.bytes;
     const int pl = h(rp + 0x2f4) == 0x1101 && v->model->root.original_vtable214 == 0x41d220;
     const unsigned request = (unsigned)v->requested_program;
     const int borrowed_pcm = pl && !v->requested_bank &&
                              (request == 0x10 || request == 0x121 || request == 0x123 || request == 0x50 ||
                               request == 0x17 || request == 0x4a || request == 0xd1);
     if (borrowed_pcm) {
       const gh_enemy_entry *lender = r804_player17_sound_birth(v, origin);
       if (!lender)
         return unsupported(s, 0x2cbf78);
       if (request == 0xd1) {
         if (v->finite_source_known && !same_finite_source(&v->finite_source, &lender->resource.source))
           return unsupported(s, 0x2cbf78);
         v->r804_player17_entry = lender;
         v->r804_player17_pools = lender->b.pools;
         v->r804_player17_handle = lender->handle;
         v->r804_player17_root = rp;
         v->finite_source = lender->resource.source;
         v->finite_source_known = 1;
         v->finite_resource = lender->resource.bytes;
         v->finite_resource_bytes = lender->resource.file_extent;
       }
     }
     const int own54 = h(rp + 0x2f4) == 0x5400 && w(rp + 0x564) == 0x279 && v->model->enemy_entry;
     if (own54 &&
         ((v->requested_bank && (request == 4 || request == 10)) ||
          (!v->requested_bank && (request == 0x83 || request == 0x84))) &&
         !r804_hold54_voice(v, origin, NULL))
       return unsupported(s, 0x2cbf78);
   }
  /* The live237E90 producer uses this exact C1. Do not let an older
   * generic local-descriptor admission bypass its original call proof. */
  if (origin && origin->source_bank == 1 && v->model && v->model->motion_owner &&
      gh_actor_motion_r203_em1c_binding(&v->model->motion_owner->b) &&
      (w(v->model->root.bytes + 0x2f4) == 0x15700u || w(v->model->root.bytes + 0x2f4) == 0x11600u ||
       w(v->model->root.bytes + 0x2f4) == 0x14800u || w(v->model->root.bytes + 0x2f4) == 0x11500u) &&
      (v->requested_program == 4 || v->requested_program == 6 || v->requested_program == 0x25) &&
      !r203_shield_action_voice(v, origin, NULL))
    return unsupported(s, 0x2cbf78);
  if (origin && resolved_origin && partner_guard_adx(v, origin)) {
    v->registered_r203_guard_adx = 1;
    v->finite_resource = origin->resource;
    v->finite_resource_bytes = origin->resource_bytes;
    if (!r203_guard_adx_clip(s, v))
      return unsupported(s, 0x2cbf78);
  }
  if(v->registered_transform_air&&!transform_air_voice(v))return unsupported(s,0x2cbf78);
  if(v->registered_transform_fade&&!transform_fade_voice(s,v))return unsupported(s,0x2cbf78);
  if(v->variants&&v->descriptor[0x23])return unsupported(s,0x2cbd10);
  if(!origin&&!v->registered_recoil_sequence&&core_heavy_recoil_descriptor(v)&&
     gh_enemy_entry_model_is_registered(v->model)){
   const gh_enemy_entry *entry=v->model->enemy_entry;
   if(finite_voice_owner(s,v,entry->resource.bytes,entry->resource.file_extent)){
    v->registered_recoil_sequence=1;v->finite_resource=entry->resource.bytes;
    v->finite_resource_bytes=entry->resource.file_extent;
   }
  }
  const int r400_death_request =
      v->model && v->model->work && v->model->work->room == 0x400 && v->model->enemy_entry &&
      v->model->enemy_entry->request.object_kind == 0x210 && v->direct_request && v->requested_program == 8;
  const int r400_front_request =
      v->model && v->model->work && v->model->work->room == 0x400 && v->model->enemy_entry &&
      v->model->enemy_entry->request.object_kind == 0x210 &&
      v->model->enemy_entry->request.dependency_kind == 0x248 &&
      !v->model->enemy_entry->request.entry_number && v->direct_request && v->requested_program == 0;
  if (v->info.program == 0x26 && r302_signal8f_birth(v, origin)) {
    v->registered_r302_signal8f_adx = 1;
    v->finite_resource = origin->resource;
    v->finite_resource_bytes = origin->resource_bytes;
    v->finite_source = v->model->enemy_entry->resource.source;
    v->finite_source_known = 1;
  }
  if (em60_heavy22_voice_birth(v, origin)) {
    v->registered_em60_heavy22 = 1;
    v->finite_resource = v->model->enemy_entry->resource.bytes;
    v->finite_resource_bytes = v->model->enemy_entry->resource.file_extent;
    v->finite_source = v->model->enemy_entry->resource.source;
    v->finite_source_known = 1;
  }
  if(!origin&&gh_r600_outer_sound_request(v->model,(const gh_motion_sound_request*)v->request_key)){
    v->registered_r600_outer=1;v->finite_source=v->model->enemy_entry->resource.source;v->finite_source_known=1;
  }
  if (!origin &&
      gh_enemy_r204_3b7_approach_sound_request(v->model, (const gh_motion_sound_request *)v->request_key)) {
    v->registered_r204_3b7_room_cue = 1;
    v->finite_source = v->model->enemy_entry->resource.source;
    v->finite_source_known = 1;
  }
  if (origin && r204_far_attack_voice(v, origin, NULL)) {
    v->registered_r204_far_attack = 1;
    v->finite_resource = v->model->enemy_entry->resource.bytes;
    v->finite_resource_bytes = v->model->enemy_entry->resource.file_extent;
    v->finite_source = v->model->enemy_entry->resource.source;
    v->finite_source_known = 1;
  }
  if (origin && r204_md0_attack_voice(v, origin, NULL)) {
    v->registered_r204_md0_attack = 1;
    v->finite_resource = v->model->enemy_entry->resource.bytes;
    v->finite_resource_bytes = v->model->enemy_entry->resource.file_extent;
    v->finite_source = v->model->enemy_entry->resource.source;
    v->finite_source_known = 1;
  }
  if (origin && (r204_3b7_armed_voice(v, origin, NULL) || r204_3b7_death_b4_birth(v))) {
    v->registered_r204_3b7_armed = 1;
    v->finite_resource = v->model->enemy_entry->resource.bytes;
    v->finite_resource_bytes = v->model->enemy_entry->resource.file_extent;
    v->finite_source = v->model->enemy_entry->resource.source;
    v->finite_source_known = 1;
  }
  if (r400_front_request && !v->registered_finite_voice && !r400_square_voice(v, origin, NULL))
    return unsupported(s, 0x2cbf78);
  if (r400_death_request && !v->registered_finite_voice && !r400_death_voice(v, origin, NULL))
    return unsupported(s, 0x2cbf78);
  /*A literal room-bank record is already independently authenticated;
   *capture its epoch even when the generic PCM descriptor is familiar.
   *It must not fall through as an unregistered mode2 legacy voice. */
  if (r504_em60_ranged23_voice(v, origin, NULL) || r501_em17_attack_voice(v, origin, NULL) ||
      em60_charge1a_pcm(v, origin, NULL) || v->registered_r801_a8 ||
      r506_entry_room_voice(v, origin, NULL) || r501_pl_long_voice(v, origin, NULL) ||
      r701_em26_entry_voice(v, origin, NULL) || r704_player_hold_voice(v, origin, NULL) ||
      r704_hold5e_voice(v, origin, NULL) || r805_entry_voice(v, origin, NULL) ||
      r600_em01_full_attack_voice(v, origin, NULL) || r600_reinforcement_jump_voice(v, origin, NULL) ||
      r605_em11_attack_voice(v, origin, NULL) || r701_em26_attack_voice(v, origin, NULL) ||
      r805_attack_voice(v, origin, NULL) || r804_hold54_voice(v, origin, NULL) ||
      r501_pl_long_voice(v, origin, NULL) || r804_player17_pcm_voice(v, origin, NULL) ||
      r300_md3_attack_voice(v, origin, NULL) || r300_245_melee_voice(v, origin, NULL) ||
      r300_md1_wait_voice(v, origin, NULL) || r301_cannon_wait_voice(v, origin, NULL) ||
      r301_cannon_attack_voice(v, origin, NULL) || r301_cannon_turn_voice(v, origin, NULL) ||
      r301_cannon_step_voice(v, origin, NULL) || r301_cannon_grab_voice(v, origin, NULL) ||
      r301_armed_move_voice(v, origin, NULL) || r302_signal8f_pcm(v, origin, NULL) ||
      r302_reinforcement_jump_voice(v, origin, NULL) || r302_reinforcement_move_voice(v, origin, NULL) ||
      r403_em06_jump_voice(v, origin, NULL) || r403_em06_follow_voice(v, origin, NULL) ||
      r301_devil222_attack_voice(v, origin, NULL) || r301_em0c_reverse44_voice(v, origin, NULL) ||
      r301_em0c_grab_voice(v, origin, NULL) || r301_em0c_attack_voice(v, origin, NULL) ||
      r301_em0c_step_voice(v, origin, NULL) || r303_em78_wait_voice(v, origin, NULL) ||
      r303_em78_death_voice(v, origin, NULL) || r300_md23_wait_voice(v, origin, NULL) ||
      r304_guard20_entry_voice(v, origin, NULL) || r300_md23_death_voice(v, origin, NULL) ||
      r300_carrier_attack_voice(v, origin, NULL) || r300_carrier_jump_death_voice(v, origin, NULL) ||
      r206_rear_evade_voice(v, origin, NULL) ||       r600_outer_voice(v,origin,NULL) ||
      v->registered_em60_heavy22 || v->registered_r302_signal8f_adx || v->registered_r204_3b7_room_cue || v->registered_r201_pair_death ||
      v->registered_r204_unarmed_death || v->registered_r204_far_attack || v->registered_r204_md0_attack ||
      v->registered_r204_3b7_armed || r500_1a_throw_voice(v, origin, NULL) ||
      r500_em0e_turn_voice(v, origin, NULL) || r301_em0c_jump_voice(v, origin, NULL) ||
      r204_3b7_jump75_voice(v, origin, NULL) || r400_front_request || r400_death_request ||
      ((!origin || resolved_origin || !origin->source_bank || r801_a9_ground(v, origin) ||
        om350_sequence_origin(v, origin)) &&
       !legacy_attached_descriptor(s, v)))
    bind_finite_voice(s, v, origin);
  if(((v->registered_r801_a8&&v->requested_program!=38)||r400_front_request||r400_death_request)&&!v->registered_finite_voice)return unsupported(s,0x2cbf78);
  int suppressed;
  gh_voice_status duplicate=attached_duplicate(s,v,&suppressed);
  if(duplicate){
#ifdef GH_NATIVE_STARTUP_QA
   qa_pcm_prepare(s,v,v->info.bank,v->info.program,v->descriptor,"DUPLICATE_FAILURE",__LINE__);
#endif
   return duplicate;
  }
  if(suppressed){*disposition="duplicate_suppressed";drop(s,(int)index,0);return GH_VOICE_OK;}
  v->setup_stage=4;
 }
 if(v->setup_stage==4){uint8_t*p=v->descriptor;gh_se_attached_environment env={0};gh_voice_status e=v->probe(v->probe_context,v->info.source_position,0,&env,&s->frontier);if(e)return e;v->info.position_mode=2;if(env.output_mode&&p[9]!=2){if(p[9]==3)v->info.position_mode=1;else if(p[9]<2)v->info.position_mode=0;}v->flags18=flags|p[0x20]|((uint32_t)p[0x24]<<8);v->flags1c=(unsigned)p[0x25]|(unsigned)p[0x26]<<8;if(v->flags1c&6)v->flags1c|=1;v->setup_stage=5;}
 const sequence_clip *clip=NULL;
 if(v->setup_stage==5){
  clip=r103_dialogue_clip(s,v);
  if(!clip)clip=om350_adx_clip(s,v);
  if(!clip)clip=r201_machine_adx_clip(s,v);
  if(!clip)clip=r203_em0b_shot_clip(s,v);
  if(!clip)clip=r302_signal8f_adx_clip(s,v);
  if(!clip)clip=em60_heavy22_adx(s,v);
  if(!clip)clip=r801_a8_adx_clip(s,v);
  if(!clip)clip=r203_guard_adx_clip(s,v);
  if(!clip)clip=r704_adx_clip(s,v);
  if(v->registered_transform_fade&&v->info.program==6){
   if(!transform_fade_voice(s,v))return unsupported(s,0x2ce588);
   clip=find_sequence_clip("se/core.afs",0,6);
  }
  if(!clip&&(em56_adx_sequence(s,v)||r100_devil_spawn_cue(v,v->descriptor)||core_grab_sequence(v)||core_critical_sequence(v)||core_r102_sword_sequence(v)||core_roulette_sequence(v)||core_heavy_recoil_sequence(s,v)))
   clip=find_sequence_clip("se/core.afs",v->info.bank,v->info.program);
 }
 if(clip){
  if(!s->sequence.disc)return unsupported(s,0x2ca34c);
  if ((v->flags18 != 4 && !(v->flags18 == 5 && (r302_signal8f_adx_clip(s,v) || em60_heavy22_adx(s, v) || r801_a8_adx_clip(s, v) ||
                                                r203_em0b_shot_clip(s, v) || r203_guard_adx_clip(s, v) ||
                                                r704_adx_clip(s, v)))) ||
      v->flags1c || v->info.position_mode != ((v->info.program == 0x137 || om350_adx_clip(s, v)) ? 0u : 2u))
    return unsupported(s, 0x2ce588);
  v->external_channels=clip->channels;
  v->combat_profile=1;
  v->info.sample_slot=clip->row;
  /* The AFD +8 field configures reload timing. ADX playback uses its header rate. */
  v->info.rate=sequence_clip_rate(v);
  v->info.pitch_q12=4096;
  v->info.pending=1;
  v->info.stop_current=0x7f00;
  v->priority=v->descriptor[8];
  v->group_first=v->descriptor[6];
  v->group_count=v->descriptor[7]+1;
  v->replace_equal=1;
  v->setup_stage=6;
 }
 if(v->setup_stage==5){
   gh_voice_status e = attached_profile(
       s, v->descriptor,
       core_enemy_footstep_profile(v, v->info.bank, v->info.program, v->descriptor, NULL) ||
           r204_3bb_voice_profile(v, v->info.bank, v->info.program, v->descriptor, NULL) ||
           core_close_impact_profile(v, v->descriptor) ||
           (v->registered_finite_voice && r605_em11_attack_voice(v, NULL, NULL)),
       (r301_hatch_voice(v) || (v->registered_r801_a8 && registered_finite_voice_profile(s,v,NULL)) ||
        registered_object_core_cue(v, v->info.bank, v->info.program, v->descriptor, NULL) ||
        (v->registered_r700_player37 && registered_finite_voice_profile(s,v,NULL) &&
         r700_player37_voice(v,NULL)))
           ? h(v->descriptor + 0x28)
       : ((v->registered_finite_voice && r506_entry_room_voice(v, NULL, NULL)) ||
          r100_devil_spawn_cue(v, v->descriptor) ||
          (!v->info.program && emad_room_loop(v, v->info.bank, 0, v->descriptor)))
           ? 0
           : 65535,
       (core_grab_impact_profile(v, v->descriptor) ||
        (v->requested_program == 0x135 && core_ground_impact_profile(v, v->descriptor)))
           ? 270
           : 90);
   if (e)
     return e;
   e = prepare_pcm(s, v->info.bank, v->info.program, v->descriptor, v);
   if (e)
     return e;
   v->priority = v->descriptor[8];
   v->group_first = v->descriptor[6];
   v->group_count = v->descriptor[7] + 1;
   v->replace_equal =
       (v->descriptor[0xe] & 0x20) !=
       0; /* Range is sampled later by actual37C2E0, never expose this intermediate PCM as finalpitch. */
   if (h(v->descriptor + 0x18) || h(v->descriptor + 0x1a))
     v->info.pitch_q12 = 0;
   v->setup_stage = 6;}
 if(v->setup_stage==6){if(!++s->serial)++s->serial;v->info.original_handle=s->serial;v->request_key=NULL;v->setup_stage=0;v->random=NULL;v->random_context=NULL;v->used=1;v->next=s->head;s->head=(int)index;*handle=v->info.original_handle;}
 *disposition="voice_prepared";
 return GH_VOICE_OK;
}
static void note_attached_failure(gh_se_voice_engine *s,gh_se_attached_failure failure,
 const gh_actor_model *model)
{
 if(!s->frontier)return;
 failure.frontier=s->frontier;
 failure.actor_stamp=-1;
 if(model&&model->root.bytes&&model->root.size>=0x300){
  failure.actor_state=(uint16_t)h(model->root.bytes+0x2f4);
  failure.actor_phase=model->root.bytes[0x2f6];
  failure.actor_variant=model->root.bytes[0x2f7];
  failure.actor_state_known=1;
  failure.actor_kind=(uint16_t)h(model->root.bytes+0x2fe);
  if(failure.actor_kind>=0x200&&failure.actor_kind<0x300){
   if(model->root.size>=0x568)failure.actor_dependency=w(model->root.bytes+0x564);
   if(model->root.size>=0x642)failure.actor_stamp=h(model->root.bytes+0x640);
  }
 }
 s->attached_failure=failure;
}

static void trace_sequence_sound_failure(const gh_motion_sound_request *request,
 const gh_actor_model *model,int32_t part,int16_t bank,int16_t program,uint32_t flags,int32_t delay,
 unsigned claims,unsigned valid,unsigned resolved)
{
 const int saved_errno=errno;
  const char *trace=getenv("GODHAND_TRACE_NATIVE_INPUT");
  if(trace&&!strcmp(trace,"1")){
   const gh_actor_motion *motion=request?request->sequence_owner:NULL;
   if(!model||model->motion_owner!=motion)motion=NULL;
   gh_frontier_json out={0};
   gh_frontier_append(&out,"NATIVE_SEQUENCE_SOUND_STOP {\"bank\":%d,\"program\":%d,\"part\":%d,\"flags\":%u,\"delay\":%d,\"actor\":",bank,program,part,flags,delay);
   gh_frontier_actor(&out,model?&model->root:NULL,0,0,1);
   gh_frontier_append(&out,",\"claims_sequence\":%u,\"valid_sequence\":%u,\"resolved_origin\":%u",claims,valid,resolved);
   gh_frontier_append(&out,",\"registered_entry\":%u,\"native_identity\":%u,\"surface\":%u,\"record_index\":%zu,\"record_words\":[%u,%u,%u],\"motion\":",
       (unsigned)gh_enemy_entry_model_is_registered(model),(unsigned)(model&&model->native_identity==model),
       request?request->sequence_surface:0,request?request->sequence_record_index:0,request?w(request->sequence_record):0,request?w(request->sequence_record+4):0,request?w(request->sequence_record+8):0);
   if(motion)gh_frontier_append(&out,"{\"bound\":%u,\"complete\":%u,\"sequence_valid\":%u,\"stage\":%u,\"pending\":%u,\"owner_matches\":%u,\"request_matches\":%u,\"model_matches\":%u,\"work_matches\":%u,\"resource_bytes\":%zu,\"motion_offset\":%zu,\"sequence_offset\":%zu}",
       motion->bound,motion->complete,motion->sequence_valid,motion->sequence_stage,motion->sequence_pending,
       (unsigned)(model&&model->motion_owner==motion),(unsigned)(request==&motion->pending_sound),(unsigned)(motion->b.model==model),
       (unsigned)(model&&motion->b.work==model->work),motion->b.resource_bytes,motion->motion.offset,motion->sequence_offset);
   else gh_frontier_append(&out,"null");
   gh_frontier_append(&out,"}\n");if(!out.failed)fputs(out.bytes,stderr);
  }
 errno=saved_errno;
}

static gh_voice_status request_attached_origin(gh_se_voice_engine *s,const void *owner,
 const void *key,gh_actor_model *model,int32_t part,int16_t bank,int16_t program,
 uint32_t flags,int32_t delay,gh_se_attached_probe probe,void *probe_context,
 gh_se_attached_random random,void *random_context,uint32_t *handle,const gh_sequence_sound_proof *origin,int resolved_origin,
 const gh_om_item_heat_benefit *roulette)
{
 if(!s||!handle)return GH_VOICE_ARGUMENT;
 *handle=0;
 s->frontier=0;
 fenv_t env;
 if(feholdexcept(&env))return GH_VOICE_PLATFORM;
 if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_VOICE_PLATFORM;}
 const char *disposition="request_failed";
 gh_voice_status status=attached_request_body(s,owner,key,model,part,bank,program,
     flags,delay,probe,probe_context,random,random_context,handle,origin,resolved_origin,roulette,&disposition);
 if(fesetenv(&env))return GH_VOICE_PLATFORM;
 /* This opt-in request receipt reports preparation, separately from playback. */
 {
  const int saved_errno=errno;
  const char *trace=getenv("GODHAND_TRACE_ATTACHED_SOUND");
  const int shared_trace=trace&&!strcmp(trace,"1");
  if(!shared_trace&&!bank&&program==0x7c)trace=getenv("GODHAND_TRACE_CORE7C");
  if(shared_trace||(!bank&&program==0x7c&&trace&&!strcmp(trace,"1"))){
   const struct voice *v=NULL;
   for(unsigned i=0;*handle&&i<64;++i)
    if(s->voices[i].used&&s->voices[i].info.original_handle==*handle){v=s->voices+i;break;}
   gh_frontier_json out={0};
   gh_frontier_append(&out,"%s {\"requested_bank\":%d,\"requested_program\":%d,\"returned_handle\":%u,\"status\":%u,\"frontier\":%u,\"disposition\":\"%s\",\"part\":%d,\"sequence_origin\":%u,\"resolved_origin\":%u,\"pcm_frames\":%zu,\"native_voice\":%u,\"pending\":%u,",
       shared_trace?"NATIVE_ATTACHED_SOUND_REQUEST":"NATIVE_CORE7C_REQUEST",bank,program,
       *handle,(unsigned)status,s->frontier,disposition,part,(unsigned)(origin!=NULL),
       (unsigned)resolved_origin,v?v->pcm.frames:0,v?v->info.native_voice:0,v?v->info.pending:0);
   /* Selection belongs to the returned live voice, never to the request. */
   if(v)gh_frontier_append(&out,"\"selected_known\":1,\"selected_bank\":%d,\"selected_program\":%d,\"actor\":",v->info.bank,v->info.program);
   else gh_frontier_append(&out,"\"selected_known\":0,\"selected_bank\":null,\"selected_program\":null,\"actor\":");
   gh_frontier_actor(&out,model?&model->root:NULL,0,0,1);
   gh_frontier_append(&out,"}\n");
   if(!out.failed)fputs(out.bytes,stderr);
  }
  errno=saved_errno;
 }
 if(status)
  note_attached_failure(s,(gh_se_attached_failure){
      .flags=flags,.part_index=part,.delay=delay,
      .bank=bank,.program=program,.status=status
  },model);
 return status;
}


gh_voice_status gh_se_voice_request_roulette(const gh_om_item_heat_benefit *c,
 gh_se_attached_probe probe,gh_se_attached_random random,uint32_t *handle)
{
 if(!gh_om_item_roulette_sound_owner(c))return GH_VOICE_ARGUMENT;
 gh_actor_attached_sound *owner=c->sound_owner;
 return request_attached_origin(owner->b.voices,owner,&c->sound,c->sound.model,-1,0,c->sound.program,
     0,0,probe,owner,random,owner,handle,NULL,0,c);
}

gh_voice_status gh_se_voice_request_attached(gh_se_voice_engine *s,const void *owner,
 const void *key,gh_actor_model *model,int32_t part,int16_t bank,int16_t program,
 uint32_t flags,int32_t delay,gh_se_attached_probe probe,void *probe_context,
 gh_se_attached_random random,void *random_context,uint32_t *handle)
{return request_attached_origin(s,owner,key,model,part,bank,program,flags,delay,probe,probe_context,random,random_context,handle,NULL,0,NULL);}

gh_voice_status gh_se_voice_request_attached_sequence(gh_se_voice_engine *s,const void *owner,
 const void *key,gh_actor_model *model,int32_t part,int16_t bank,int16_t program,
 uint32_t flags,int32_t delay,gh_se_attached_probe probe,void *probe_context,
 gh_se_attached_random random,void *random_context,uint32_t *handle,const gh_motion_sound_request *request)
{
 return gh_se_voice_request_attached_sequence_resolved(s,owner,key,model,part,bank,program,
     flags,delay,probe,probe_context,random,random_context,handle,request,NULL);
}

gh_voice_status gh_se_voice_request_attached_sequence_resolved(gh_se_voice_engine *s,const void *owner,
 const void *key,gh_actor_model *model,int32_t part,int16_t bank,int16_t program,
 uint32_t flags,int32_t delay,gh_se_attached_probe probe,void *probe_context,
 gh_se_attached_random random,void *random_context,uint32_t *handle,const gh_motion_sound_request *request,const gh_enemy_se_banks *banks)
{
 gh_sequence_sound_proof proof;
 int resolved_origin=0;
 /* The host's common motion callback also carries original direct cues.
  * Those producers leave every SEQ field zero. A failed claimed SEQ must
  * never inherit the independent direct actor/state allowlist. */
 static const uint8_t empty_record[12]={0};
 const int claims_sequence=request&&(request->sequence_owner||request->sequence_record_index||
     request->sequence_surface||memcmp(request->sequence_record,empty_record,sizeof(empty_record)));
 const int retained=retained_long_grab_death_proof(s,owner,key,model,request,&proof);
 int valid=(retained>0||(!retained&&gh_actor_motion_sequence_sound_proof(request,&proof)))&&proof.model==model&&
    proof.program==program&&request&&
    ((part==-1&&!request->part)||(part>=0&&(uint32_t)part<model->part_count&&request->part==model->parts+part));
 /* The actual R702 MD4/MD3 SEQ request must own its issued C1 before
  * any independent duplicate/legacy PCM admission can accept the descriptor. */
 if (valid && !retained && model && model->enemy_entry && model->enemy_entry->b.work &&
     model->enemy_entry->b.work->room == 0x702 && model->enemy_entry->request.object_kind == 0x21e &&
     (model->enemy_entry->request.dependency_kind == 0x20d ||
      model->enemy_entry->request.dependency_kind == 0x224||model->enemy_entry->request.dependency_kind==0x225) &&
     gh_enemy_stage7_is_cem00_entry(&model->enemy_entry->request, 0x702) &&
     (!gh_r702_native_binding(&request->sequence_owner->b) ||
      !gh_actor_motion_matches_enemy_call(model->enemy_entry, request->sequence_owner, 0x42, 1,
                                          request->sequence_owner->start_frame_bits)))
   valid = 0;
 /*R702 original201 includes both plain aliases and typed361. */
 if (valid && !retained && model && model->enemy_entry && model->enemy_entry->b.work &&
     model->enemy_entry->b.work->room == 0x702 && model->enemy_entry->request.object_kind == 0x21e &&
     model->enemy_entry->request.dependency_kind == 0x201 &&
     gh_enemy_stage7_is_cem00_entry(&model->enemy_entry->request, 0x702) &&
     (!gh_r702_native_binding(&request->sequence_owner->b) ||
      !gh_actor_motion_matches_enemy_call(model->enemy_entry, request->sequence_owner, 0x42, 1,
                                          request->sequence_owner->start_frame_bits)))
   valid = 0;
 if(valid&&!retained&&request->sequence_owner->b.borrowed_resource_snapshot_known&&
    !proof.source_bank&&(proof.source_program==0xd6||proof.source_program==0xb4)&&
    (key!=request||(!long_grab_death_record(model,request,&proof,proof.source_program) &&
                     !(proof.source_program==0xd6 && gh_r700_em0f64_player_bound(request->sequence_owner)))))valid=0;
 if(valid&&!proof.source_bank&&!proof.bank&&
    (proof.source_program==0xaa||proof.source_program==0xae)&&
    gh_actor_sequence_core_footstep_base(&proof)<0)valid=0;
 /* Canonical AA/AE steps may normalize CORE bank0 into logical bank1.
  * Resolve that bank through the same registered actor mapping as native
  * source-bank1 records; source_bank remains intact for descriptor guards. */
 if(valid&&proof.bank==1&&banks){
  int32_t actual=-1;
  if(!s||!gh_enemy_se_banks_uses_registry(banks,s->registry)||
     gh_enemy_se_resolve_002cb418(banks,w(model->root.bytes+0x564),&actual)||actual!=bank){
   if(handle)*handle=0;
   return s?unsupported(s,0x2cb418):GH_VOICE_ARGUMENT;
  }
  resolved_origin=1;
 }else if(valid&&proof.bank!=bank)valid=0;
 if(claims_sequence&&!valid){
  if(handle)*handle=0;
  if(!s)return GH_VOICE_ARGUMENT;
  unsupported(s,0x2cbf78);
  note_attached_failure(s,(gh_se_attached_failure){.flags=flags,.part_index=part,
      .delay=delay,.bank=bank,.program=program,.status=GH_VOICE_UNSUPPORTED},model);
  trace_sequence_sound_failure(request,model,part,bank,program,flags,delay,claims_sequence,valid,resolved_origin);
  return GH_VOICE_UNSUPPORTED;
 }
 gh_voice_status status=request_attached_origin(s,owner,key,model,part,bank,program,flags,delay,probe,probe_context,random,random_context,handle,valid?&proof:NULL,resolved_origin,NULL);
 if(status)trace_sequence_sound_failure(request,model,part,bank,program,flags,delay,claims_sequence,valid,resolved_origin);
 return status;
}

void gh_se_voice_last_attached_failure(const gh_se_voice_engine *s,gh_se_attached_failure *out)
{
 if(out)*out=s?s->attached_failure:(gh_se_attached_failure){0};
}
static int r100_spatial_profile(const struct voice *v)
{
 return v->source_owner&&v->info.position_mode==2&&
        ((v->info.bank==2&&v->info.program==10&&v->descriptor[0x22]==3)||v->door_spatial);
}
static int combat_voice_profile(const struct voice *v)
{
 return v->combat_profile;
}
static int voice_uses_ee_mix(const struct voice *v)
{
  /*A certified literal room-bank SEQ remains an attached positioned
  *voice during update.2CF058 uses the same recovered EE spatial mix;
  *the finite source epoch and own R701 PCM/descriptor remain checked. */
  return (v->registered_finite_voice && em56_pair17_core(v,NULL,NULL)) ||
         r100_spatial_profile(v) || combat_voice_profile(v) || v->emad_loop || v->ts_environment ||
         (v->registered_r701_entry_room && v->registered_finite_voice &&
          (r701_em26_entry_voice(v, NULL, NULL)||r506_entry_room_voice(v,NULL,NULL)));
}
static int signed_half(const uint8_t *p){unsigned u=h(p);return u<0x8000?(int)u:(int)u-0x10000;}

/* Actual 2CF058 finite binary32 reference, with the existing 1F8180 leaf.
 * The listener producer supplies the same cSnd+C0/D0/110 fields. */
static gh_voice_status spatial_position(gh_se_voice_engine *s,const struct voice *v,
 const gh_se_attached_environment *env,unsigned *distance,unsigned *azimuth)
{
 float position[4],matrix[16];
 memcpy(position,env->listener_position_c0,sizeof(position));
 memcpy(matrix,env->listener_matrix_d0,sizeof(matrix));
 if(env->listener_mode110!=0&&env->listener_mode110!=1)return unsupported(s,0x2cf058);
 for(unsigned i=0;i<4;i++)if(!isfinite(position[i]))return unsupported(s,0x2cf058);
 for(unsigned i=0;i<16;i++)if(!isfinite(matrix[i]))return unsupported(s,0x2cf058);
 float local[2];
 const unsigned rows[]={0,2};
 for(unsigned i=0;i<2;i++){
  unsigned row=rows[i];
  local[i]=((matrix[row]*v->info.source_position[0]+matrix[row+4]*v->info.source_position[1])+
           matrix[row+8]*v->info.source_position[2])+matrix[row+12]*v->info.source_position[3];
 }
 float angle;
 uint32_t frontier;
 if(gh_game_angle_001f8180(local[1],local[0],&angle,GH_CAMERA_NATIVE_BINARY32_REFERENCE,&frontier))
  return unsupported(s,frontier?frontier:0x1f8180);
 if(angle<0)angle+=6.2831855f;
 unsigned degrees=(unsigned)(angle*57.295776f+.5f)%360;
 float scale=1;
 if(!env->listener_mode110){
  unsigned side=(degrees+270)%360;
  if(side>=51&&side<=309)scale=1+.008f*(float)(side<=180?side-50:310-side);
 }
 float x=position[0]-v->info.source_position[0],y=position[1]-v->info.source_position[1],
       z=position[2]-v->info.source_position[2];
 float length=sqrtf((x*x+y*y)+z*z)*scale;
 if(!isfinite(length))return unsupported(s,0x2cf058);
 *distance=length>=32000?32000:(unsigned)length;
 *azimuth=degrees;
 return GH_VOICE_OK;
}

static int span_fits(size_t size,size_t offset,size_t count)
{return offset<=size&&count<=size-offset;}

/* 3781F8/378398 follow the real 374B70 table pointer and preset selectors.
 * The current stereo path only reads the first two bytes of each preset. */
static gh_voice_status spatial_curve(gh_se_voice_engine *s,const struct voice *v,
 unsigned distance,unsigned pitch,int *out)
{
 uint32_t entry=pitch?0x378398:0x3781f8;
 gh_sound_span programs,sys,samples,afd;
 if(gh_audio_bank_views(s->registry,v->info.bank,&programs,&sys,&samples,&afd)||programs.size<32)
  return unsupported(s,entry);
 size_t offset=w(programs.data+0x10);
 if(!offset){*out=pitch?0:127;return GH_VOICE_OK;}
 if(!span_fits(programs.size,offset,16))return unsupported(s,entry);
 const uint8_t *curve=programs.data+offset;
 size_t size=programs.size-offset;
 unsigned preset=v->descriptor[0x1e];
 if(preset>=128||preset>=curve[0])return unsupported(s,entry);
 size_t preset_offset=(size_t)w(curve+4)+preset*4+pitch;
 if(!span_fits(size,preset_offset,1))return unsupported(s,entry);
 unsigned index=curve[preset_offset];
 if(index>=128){*out=pitch?0:127;return GH_VOICE_OK;}
 if(index>=curve[2+pitch])return unsupported(s,entry);
 size_t table=(size_t)w(curve+8+pitch*4)+index*8;
 if(!span_fits(size,table,8))return unsupported(s,entry);
 size_t points=w(curve+table);
 unsigned count=h(curve+table+6);
 if(!count||!span_fits(size,points,(size_t)count*4))return unsupported(s,entry);
 int previous_x=-1,previous_y=0;
 int found=0,value=0;
 for(unsigned i=0;i<count;i++){
  const uint8_t *point=curve+points+i*4;
  int x=signed_half(point),y=signed_half(point+2);
  if(x<=previous_x||(!i&&x)||(!pitch&&(y<0||y>127)))return unsupported(s,entry);
  if(!found&&(int)distance==x){found=1;value=y;}
  if(!found&&(int)distance<x){
   float slope=(float)(previous_y-y)/(float)(x-previous_x);
   value=previous_y-(int)(slope*(float)((int)distance-previous_x));
   found=1;
  }
  previous_x=x;
  previous_y=y;
 }
 *out=found?value:previous_y;
 return GH_VOICE_OK;
}
static unsigned approach(unsigned current,unsigned target,unsigned step)
{
 if(current<target)return target-current>step?current+step:target;
 return current-target>step?current-step:target;
}

/* Same integer master scaling and stereo split as 37D558. The output
 * still uses the documented native DSP envelope/resampler. */
static void apply_spatial_mix(const gh_se_voice_engine *s,struct voice *v)
{
 unsigned base=(unsigned)s->mix.se_level_q8*v->spatial_gain/127;
 v->base_gain=(uint16_t)base;
 unsigned level=base*(unsigned)v->info.stop_current/0x7f00/2;
 v->info.level_q14=(uint16_t)level;
 unsigned pan=v->info.pan;
 v->info.left_q14=(uint16_t)(pan>64?level*(127-pan)/64:level);
 v->info.right_q14=(uint16_t)(pan<64?level*pan/64:level);
 /* Original flag0200 applies the 0.3 factor after left/right calculation. */
 if(v->emad_occluded){
  v->info.left_q14=(uint16_t)(v->info.left_q14*3u/10u);
  v->info.right_q14=(uint16_t)(v->info.right_q14*3u/10u);
 }
}

/* 37C2E0 preserves the SDK random offset. 37D728 adds the current
 * command offset. A slow actor contributes -0xF00, not another draw. */
static gh_voice_status resolve_ee_pitch(gh_se_voice_engine *s,const struct voice *v,
 int slow,uint16_t *out)
{
 uint16_t bits=(uint16_t)((uint16_t)v->selected_offset+h(v->descriptor+0x1c)-(slow?0xf00u:0u));
 int16_t offset;
 memcpy(&offset,&bits,2);
 gh_voice_status status=gh_se_pitch_q12_000038e4(&s->pitch,offset,v->info.rate,out);
 if(status)s->frontier=0x38e4;
 return status;
}

/* 308D68 compares the pointer word with the same 747B20 list built
 * by scene visibility. Typed scroll handles preserve that identity. */
static int contains_scroll(const gh_game_scene_tables *tables,uint32_t handle)
{
 for(unsigned i=0;i<32&&tables->scroll_link_words[i];i++)
  if(tables->scroll_link_words[i]==handle)return 1;
 return 0;
}

/* Original 308DA8 static segment, with its own mask, flags and 8 reports. */
static gh_voice_status sound_occluded(gh_se_voice_engine *s,const struct voice *v,
 const gh_se_attached_environment *env,int *blocked)
{
 gh_game_scene_tables *tables=env->scene_tables;
 /* 12ED60 tests manager+0 before accessing geometry. The original
  * 12E800 room reset leaves detached voices with a valid empty owner. */
 if(!tables||(tables->akg.bytes&&!tables->actors_ready))return unsupported(s,0x308da8);
 gh_scene_ray_report reports[8]={0};
 gh_scene_ray_request request={.mask=7,.flags=0x12c,.report_limit=8,.native_reports=reports};
 memcpy(request.from,v->info.source_position,sizeof(request.from));
 memcpy(request.to,env->listener_position_c0,sizeof(request.to));
 int hit;
 uint32_t frontier;
 gh_scene_ray_status status=gh_scene_ray_query_direct_0012ed60(tables,&request,0,&hit,&frontier);
 if(tables->ray.reports18c==reports)tables->ray.reports18c=NULL;
 if(status)return unsupported(s,frontier?frontier:0x12ed60);
 *blocked=0;
 if(!hit)return GH_VOICE_OK;
 unsigned count=tables->ray.triangle17c;
 if(count>8)return unsupported(s,0x308da8);
 for(unsigned i=0;i<count;i++){
  if(!reports[i].attributes||reports[i].attribute_bytes<12)return unsupported(s,0x308da8);
  const uint8_t *attributes=reports[i].attributes;
  unsigned first=h(attributes+8),links=attributes[10];
  if(!links){*blocked=1;return GH_VOICE_OK;}
  for(unsigned j=0;j<links;j++){
   gh_actor_scroll_entry entry;
   if(first+j>UINT16_MAX||gh_scene_actor_scroll_entry_001333b8(tables,(uint16_t)(first+j),&entry))
    return unsupported(s,0x1333b8);
   if((uint32_t)entry.current_key)continue;
   if(!entry.resolved){
    if(entry.current_key)return unsupported(s,0x308d68);
    continue;
   }
   if(entry.scroll_handle&&!contains_scroll(tables,entry.scroll_handle)){
    *blocked=1;
    return GH_VOICE_OK;
   }
  }
 }
 return GH_VOICE_OK;
}

/* Original2CE618 modifies only the invocation-local descriptor. Keep the
 * immutable source receipt intact and retain the chosen send for this voice;
 * 2CEA00 does not rerun the SEH test for an already playing source. */
static gh_voice_status select_attached_reverb(gh_se_voice_engine *s,struct voice *v,const gh_se_attached_environment *env)
{
 if(!v->info.pending||!env->reverb||v->wet_selection_known)return GH_VOICE_OK;
 gh_audio_reverb_selection selected;
 gh_voice_status error=gh_audio_reverb_select_002ce618(v->descriptor,v->flags18,env->system_flags_5e4,env->reverb,&selected);
 if (error)
   return unsupported(s, 0x2ce588);
 if (selected.external) {
   /* Original2CE618 selects AFD(index+1), not another random variant.
   * EM0B23's actual two AFD rows reference the SAME mono ADX member0.
   * Authenticate both rows and the issuing projectile before retaining
   * this invocation-local selection; do not rewrite its source descriptor. */
   const sequence_clip *clip = r203_em0b_shot_clip(s, v);
   /* EM08.SES31 also uses AFD 0/1, both pointing to ADX member 0. */
   if(!clip)clip=r302_signal8f_adx_clip(s,v);
   if(!clip)clip=r801_a8_adx_clip(s,v);
   /* EM60 local40 uses original AFD0/1, both the same stereo member0.
    * The existing issuer/descriptor/resource-epoch proof stays mandatory. */
   if(!clip)clip=em60_heavy22_adx(s,v);
   if(!clip)clip=r203_guard_adx_clip(s,v);
   const int r704=!clip&&r704_adx_clip(s,v)!=NULL;
   if(r704)clip=r704_adx_clip(s,v);
   /* CORE01 AFD26/27 both reference member3, with identical controls.
    * The established critical producer proof remains required. */
   const int critical = !clip && core_critical_sequence(v);
   if (critical)
     clip = find_sequence_clip("se/core.afs", 0, 1);
   const int r301=!clip&&r301_positioned_adx_clip(s,v)!=NULL;
   if(r301)clip=r301_positioned_adx_clip(s,v);
   const unsigned base = critical ? 26u : (r704||r301) ? 2u : 0u;
   gh_sound_span dry, alternate;
   uint64_t dry_offset, dry_bytes, wet_offset, wet_bytes;
   if (!clip || !selected.seh_selected || selected.external_index28 != base + 1 || clip->row != base ||
       gh_audio_external_sample(s->registry, v->info.bank, base, &dry, &dry_offset, &dry_bytes) ||
       gh_audio_external_sample(s->registry, v->info.bank, base + 1, &alternate, &wet_offset, &wet_bytes) ||
       dry.size != 32 || alternate.size != 32 || h(dry.data) != base || h(alternate.data) != base + 1 ||
       memcmp(dry.data + 2, alternate.data + 2, 30) || dry_offset != wet_offset || dry_bytes != wet_bytes ||
       dry_bytes != clip->bytes)
     return unsupported(s, 0x2ce588);
   v->wet_selection = selected;
   v->wet_selection_known = 1;
   v->info.sample_slot = (uint16_t)(base+1);
   return GH_VOICE_OK;
 }
 if(!selected.pcm_wet)return GH_VOICE_OK;
 if(!s->effect_config)return unsupported(s,0x2ce588);
 v->wet_selection=selected;v->wet_selection_known=1;return GH_VOICE_OK;
}
/* Fail unsupported future controller modes before aging links, consuming
 * stops or starting another source. Publication itself stays at374B00. */
static gh_voice_status preflight_native_reverb(gh_se_voice_engine *s)
{
 if(!s->effect_config||!s->sequence.disc)return unsupported(s,0x374b00);
 gh_audio_effect_config next=*s->effect_config;memcpy(next.published,next.pending,sizeof(next.published));
 const gh_audio_reverb_selection selected={.descriptor_flags0c=1,.external_index28=0xffff,.pcm_wet=1};
 for(unsigned core=0;core<2;core++){
  gh_audio_reverb_route route;gh_voice_status error=gh_audio_reverb_route_000033a4(&next,&selected,core*24,&route);
  if(error){s->frontier=0x374b00;return error;}
  const unsigned type=route.effect.type;
  if(!s->wet_presets[type].loaded){error=gh_audio_reverb_preset_from_disc(s->sequence.disc,type,s->wet_presets+type);if(error){s->frontier=0x374b00;return error;}}
 }
 return GH_VOICE_OK;
}
static gh_voice_status publish_native_reverb(gh_se_voice_engine *s)
{
 if(!s->effect_config||!s->sequence.disc)return unsupported(s,0x2ce588);
 gh_audio_spu2_reverb_preset pair[2];
 for(unsigned core=0;core<2;core++){
  const unsigned type=s->effect_config->published[core].type;if(type>=10||type==7||type==8)return unsupported(s,0x374b00);
  if(!s->wet_presets[type].loaded){
   gh_voice_status error=gh_audio_reverb_preset_from_disc(s->sequence.disc,type,s->wet_presets+type);
   if(error){s->frontier=0x374b00;return error;}
  }
  pair[core]=s->wet_presets[type];
 }
 gh_voice_status error=gh_audio_output_reverb_publish(s->output,s->effect_config,pair);
 if(error)s->frontier=0x374b00;return error;
}

static gh_voice_status spatial_update(gh_se_voice_engine *s,struct voice *v,
 const gh_se_attached_environment *env)
{
 uint32_t entry=v->info.pending?0x2ce588:0x2cea00;
 if(env->output_mode!=1||env->se_level_q8!=s->mix.se_level_q8)return unsupported(s,0x375630);
 int combat=combat_voice_profile(v);
 /* 2CE5D0 tests occlusion before the fade. For positioned cues with
  * distance enabled, 375248/4C write the same attenuated +10 to both
  * levels before 2CE6D0 applies +68. Bypassed curves retain both levels. */
 const int fade_start=v->info.pending&&(env->system_flags_5e4&0x08000000u);
 /* The original EM10 local attack/recovery SES uses85, not04. Its
  * captured native SEQ/resource and bank still own a newly queued cue
  * when a door starts fading. Preserve the authored flags and +68 mix. */
 const int r400_local_fade =
     v->registered_finite_voice && v->finite_source_known && v->model && v->model->work &&
     v->model->work->room == 0x400 && v->attached_room == 0x400 && v->requested_bank > 0 &&
     v->requested_bank == v->info.bank &&
     ((v->requested_program == 4 || v->requested_program == 6) ||
      (v->requested_program == 16 || v->requested_program == 10 || v->requested_program == 11)) &&
     gh_enemy_entry_model_has_registered_resource(v->model) &&
     gh_enemy_r400_em10_model(&v->model->enemy_entry->request, w(v->model->root.bytes + 0x564), NULL) &&
     finite_voice_owner(s, v, v->finite_resource, v->finite_resource_bytes) &&
     /* 2CBF78 consumed the first descriptor's variation bit100. */
     (w(v->descriptor + 32) & 0xfeffu) == (v->flags18 & ~0x80100u);

 if(fade_start&&(!combat||!v->source_owner||!v->model||v->model->native_identity!=v->model||
    !v->model->bound||!env->gain68_known||v->external_channels||v->info.position_mode!=2||
    ((v->flags18&~0x80101u)!=4u&&
     !(r400_local_fade&&(v->flags18&~0x80101u)==0x84u))||
    ((h(v->descriptor+0xe)&1u)&&h(v->descriptor+0x10)!=h(v->descriptor+0x12))))
  return unsupported(s,entry);
 /* The R600 OM310 rocker carries bit 0 from its authored 2:7 record.
  * Keep the descriptor, origin and position binding for the full tail. */
 const int room_rocker = v->door_spatial && v->attached_room == 0x600 && v->info.bank == 2 &&
                         v->info.program == 7 && v->flags18 == 5 && v->flags1c == 3 &&
                         h(v->descriptor + 32) == 5 && v->requested_bank == 2 && v->requested_program == 7;
 if ((!combat && !room_rocker && !v->emad_loop && !v->ts_environment &&
      (v->flags18 != 4 || v->flags1c != 3)) ||
     (env->game_flags_5d8 & 0x40u))
   return unsupported(s, entry);
 if(v->flags18&0x40u){
  if(!env->sound_flags_ac||!env->sound_flags_b0)return unsupported(s,0x2cda80);
  *env->sound_flags_ac|=0x04000000u;
  *env->sound_flags_b0|=0x04000000u;
 }
 if(v->info.pending&&(v->flags18&0x100u)){
  int blocked;
  gh_voice_status occlusion=sound_occluded(s,v,env,&blocked);
  if(occlusion)return occlusion;
  if(blocked){v->info.pending=0;return GH_VOICE_OK;}
 }
 gh_voice_status wet=select_attached_reverb(s,v,env);if(wet)return wet;
 int occluded=0;
 if ((v->registered_r201_machine || v->registered_r204_fire || v->registered_r404_press || v->emad_loop ||
      r601_handcart_loop(v, v->info.bank, v->info.program, v->descriptor) ||
      r101_om364_fuse_loop(v, v->info.bank, v->info.program, v->descriptor)) &&
     (v->flags18 & 0x200u)) {
   gh_voice_status status = sound_occluded(s, v, env, &occluded);
   if (status)
     return status;
 }
 unsigned distance=0,angle=0;
 int gain=(int)h(v->descriptor+0x10),pitch=0;
 gh_voice_status e;
 if(v->info.position_mode){
  e=spatial_position(s,v,env,&distance,&angle);
  if(e)return e;
  if(v->ts_environment&&(v->flags18&0x20000u)&&!v->info.pending)distance=v->ts_distance;
  /* Original 3751B8 leaves the authored volume and pitch intact when
   * descriptor flags bit 0 is set. Position still controls stereo pan. */
  if(!(h(v->descriptor+0xe)&1u)){
   int attenuation;
   e=spatial_curve(s,v,distance,0,&attenuation);
   if(e)return e;
   gain=gain*attenuation/127;
   e=spatial_curve(s,v,distance,1,&pitch);
   if(e)return e;
  }
 }
 /* Both audited distance-pitch curves are identically zero. */
 if(pitch)return unsupported(s,0x378398);
 int slow=0;
 if(v->model&&(v->flags1c&1)){
  float speed;
  memcpy(&speed,v->model->root.bytes+0x5a8,4);
  if(!isfinite(speed))return unsupported(s,entry);
  /* 2CDA80 refreshes the bit at .5 every visit; pending 2CE588 can
   * additionally set it below 1 when Work58C is nonnegative. */
  slow=speed<.5f||(v->info.pending&&env->debug58c>=0&&speed<1);
 }
 if(fade_start){
  const float ratio=sound_float(env->gain68_bits);
  if(!(ratio>=0&&ratio<=1))return unsupported(s,entry);
  gain=(int)((float)gain*ratio);
  if(gain>128)gain=128;
 }else if(!v->info.pending&&!(v->flags18&0x80000u)){
  /* 2CEBA4 tests (flags18 & 0x80004) == 4 before applying +64. */
  float ratio=sound_float(env->gain64_bits);
  if(!(ratio>=0&&ratio<=1))return unsupported(s,entry);
  gain=(int)((float)gain*ratio);
 }
 if(slow&&(v->flags1c&2)){gain=(int)((float)gain*1.4f);if(gain>128)gain=128;}
 if(slow&&(v->flags1c&4))gain=0;
 unsigned folded=angle>=180?360-angle:angle;
 unsigned pan=v->info.position_mode?(unsigned)((float)folded*127.0f/180.0f+.5f):h(v->descriptor+0x14);
 if(!v->info.pending){
  gain=(int)approach(v->spatial_gain,(unsigned)gain,6);
  pan=approach(v->info.pan,pan,3);
 }
 /* Keep all visible parameters transactional if the native endpoint fails. */
 struct voice mixed={.info=v->info,.spatial_gain=(uint16_t)gain,.emad_occluded=(uint8_t)occluded,
   .source_owner=v->source_owner,.external_channels=v->external_channels,
   .registered_r301_positioned=v->registered_r301_positioned};
 mixed.info.pan=(uint16_t)pan;
 apply_spatial_mix(s,&mixed);
 if(!v->info.pending&&v->info.native_voice){
  /* Mode 2 sets command mask 0xF and can update pitch. Mode 0's
   * gain/pan-only mask 0xB leaves the initial pitch intact. */
  if(v->info.position_mode==2&&slow!=v->spatial_slow){
   uint16_t next_pitch;
   e=resolve_ee_pitch(s,v,slow,&next_pitch);
   if(e)return e;
   if(next_pitch!=v->info.pitch_q12){
    e=gh_audio_output_voice_pitch_ratio(s->output,v->info.native_voice,next_pitch,v->submitted_pitch);
    if(e){s->frontier=0x374f30;return e;}
    mixed.info.pitch_q12=next_pitch;
   }
  }
  float left=(float)mixed.info.left_q14/16384.0f,right=(float)mixed.info.right_q14/16384.0f;
  if(v->external_channels){
   e=sequence_gain(s,&mixed,&left);
   if(e)return e;
   right=left;
  }
  e=gh_audio_output_voice_gain(s->output,v->info.native_voice,left,right);
  if(e){s->frontier=0x374f30;return e;}
 }
 mixed.info.distance=(uint16_t)distance;
 mixed.info.azimuth=(uint16_t)angle;
 if(fade_start)v->flags18|=0x80000u;
 v->spatial_slow=(uint8_t)slow;
 v->spatial_gain=(uint16_t)gain;
 v->emad_occluded=(uint8_t)occluded;
 v->base_gain=mixed.base_gain;
 v->info=mixed.info;
 return GH_VOICE_OK;
}

/* The original 2CEA00 mode-zero command keeps active mono voices live
 * while the save-map fade changes +64. Both the live update and model
 * detach must recognize the same voice before carrying its gain forward. */
static int save_map_live_mono_gain_cue(const struct voice *v)
{
 if(v->part_index!=-1||!v->model||!v->model->work||
    v->model->root.size<0x5ac||h(v->descriptor+0x14)!=64)return 0;
 const uint8_t *actor=v->model->root.bytes;
 const unsigned kind=h(actor+0x2fe);
 const unsigned room=v->model->work->room;
 /* The lender's CORE1D tail can cross the same room fade. */
 if (room == 0x402 && v->attached_room == 0x402 && kind == 0x20a && !v->info.pending &&
     v->info.native_voice && v->source_owner && !v->external_channels && !v->info.position_mode &&
     v->flags18 == 4 && v->flags1c == 3 && v->model->native_identity == v->model && v->model->bound &&
     v->model->parts_ready && v->info.sample_slot == 22 && v->info.frames == 19432 &&
     v->info.rate == 16000 && v->requested_program == 0x1d && v->info.program == 0x1d && !v->info.bank &&
     !v->requested_bank && v->model->root.size >= 0x186c && h(v->descriptor + 6) == 0x020b &&
     w(actor + 0x564) == 0x240 && !h(actor + 0x640) && v->model->enemy_entry &&
     gh_enemy_entry_model_has_registered_resource(v->model) &&
     gh_enemy_stage4_is_cem00_entry(&v->model->enemy_entry->request, 0x402))
   return 1;
 /* R402 can start the room fade while the paired PL00 slam is audible. */
 if (room == 0x402 && v->attached_room == 0x402 && kind == 0x100 && !v->info.pending &&
     v->info.native_voice && v->source_owner && !v->external_channels && !v->info.position_mode &&
     v->flags18 == 5 && !v->flags1c && v->model->native_identity == v->model && v->model->bound &&
     v->model->parts_ready && v->info.sample_slot == 163 && v->info.frames == 49029 &&
     v->info.rate == 18000 && paired_grab_player_voice_model(v))
   return core_grab_impact_profile(v, v->descriptor);
 /* The submitted native PL00 body/landing cues share this room fade.
  * These are the complete original17..1C descriptors; their gain flags
  * remain authored. Only an already-decoded voice is retained here. */
 if (v->attached_room >= 0 && room == (unsigned)v->attached_room && kind == 0x100 && !v->info.pending &&
     v->info.native_voice && v->source_owner && !v->requested_bank && !v->info.bank &&
     v->requested_program >= 0x17 && v->requested_program <= 0x1c &&
     v->requested_program == v->info.program && !v->variants && !v->external_channels &&
     !v->info.position_mode && v->flags18 == 4 && v->flags1c == h(v->descriptor + 0x25) &&
     v->model->native_identity == v->model && v->model->bound && v->model->parts_ready &&
     v->model->root.original_vtable214 == 0x41d220 && w(actor + 0x214) == 0x41d220 &&
     w(actor + 0x5a8) == 0x3f800000u && v->info.sample_slot == (unsigned)v->info.program - 7u &&
     v->info.rate == ((v->info.program == 0x19 || v->info.program == 0x1a) ? 18000u : 16000u) &&
     v->info.adsr1 == 0x80ff && v->info.adsr2 == 0x5fc0) {
   static const uint64_t authored[6] = {UINT64_C(0xd786564401012aa3), UINT64_C(0x33c232f80ee6adb1),
                                        UINT64_C(0xb265bef9f9175b11), UINT64_C(0x51b72f9a5e61cef1),
                                        UINT64_C(0x48f3b9256715b743), UINT64_C(0x71f0666550703c34)};
   uint64_t hash = UINT64_C(14695981039346656037);
   for (unsigned i = 0; i < 48; ++i)
     hash = (hash ^ v->descriptor[i]) * UINT64_C(1099511628211);
   return hash == authored[v->info.program - 0x17];
 }
 /* CORE1D and CORE29 are fixed PL00 commands, independent of the
  * room script. Authenticate their original CORE.SES rows and PCM once
  * for queued, playing and detached fade consumers. */
 if (v->attached_room >= 0 && room == (unsigned)v->attached_room && kind == 0x100 && v->info.native_voice &&
     v->source_owner && !v->requested_bank && !v->info.bank &&
     (v->requested_program == 0x1d || v->requested_program == 0x29) &&
     v->requested_program == v->info.program && v->part_index == -1 && !v->external_channels &&
     !v->info.position_mode && v->flags1c == 3 && v->model->native_identity == v->model &&
     v->model->bound && v->model->parts_ready && v->model->root.original_vtable214 == 0x41d220 &&
     w(actor + 0x214) == 0x41d220 && w(actor + 0x5a8) == 0x3f800000u) {
   const uint8_t *p = v->descriptor;
   const int cue29 = v->requested_program == 0x29;
   const unsigned slot = cue29 ? 30u : 22u, flags = cue29 ? 5u : 4u;
   return v->info.sample_slot == slot && v->info.frames == (cue29 ? 30060u : 19432u) &&
          v->info.rate == 16000 && v->info.adsr1 == 0x80ff && v->info.adsr2 == 0x5fc0 &&
          v->flags18 == flags && w(p) == (uint32_t)v->requested_program << 16 &&
          w(p + 4) == 0x020b0000u + slot && w(p + 8) == 0x46u &&
          w(p + 12) == (cue29 ? 0x00100000u : 0x00210000u) &&
          w(p + 16) == (cue29 ? 0x00500050u : 0x005a005au) && w(p + 20) == 0x005a0040u &&
          w(p + 24) == 0x00800080u && w(p + 28) == (cue29 ? 0x00010000u : 0x00ff0000u) &&
          w(p + 32) == flags && w(p + 36) == 0x300u && w(p + 40) == 0xffffu && !w(p + 44);
 }
 /* Already-submitted CORE29 from EM10 or the factory gate EM1D pair
  * remains a mono command while door fade changes64. No new SEQ/C1 is
  * issued here; validate the original CORE descriptor and decoded PCM. */
 if (((room == 0x400 && kind == 0x210) || (room == 0x408 && kind == 0x20a)) &&
     v->attached_room == (int)room && !v->info.pending && v->info.native_voice && v->source_owner &&
     !v->requested_bank && !v->info.bank && v->requested_program == 0x29 && v->info.program == 0x29 &&
     v->part_index == -1 && !v->external_channels && !v->info.position_mode && v->flags18 == 5 &&
     v->flags1c == 3 && v->model->native_identity == v->model && v->model->bound && v->model->parts_ready &&
     gh_enemy_entry_model_has_registered_resource(v->model) && v->model->enemy_entry &&
     v->model->root.size >= 0x186c &&
     (room == 0x400
          ? gh_enemy_r400_em10_model(&v->model->enemy_entry->request, w(actor + 0x564), NULL)
          : (w(actor + 0x564) == 0x21d && v->model->enemy_entry->request.dependency_kind == 0x21d &&
             v->model->enemy_entry->initialize.model.occurrence == 3 &&
             (h(actor + 0x640) == 5 || h(actor + 0x640) == 6) &&
             h(actor + 0x640) == v->model->enemy_entry->request.entry_number &&
             gh_enemy_stage4_is_cem00_entry(&v->model->enemy_entry->request, 0x408)))) {
   const uint8_t *p = v->descriptor;
   return v->info.sample_slot == 30 && v->info.frames == 30060 && v->info.rate == 16000 &&
          v->info.adsr1 == 0x80ff && v->info.adsr2 == 0x5fc0 && w(p) == 0x00290000u &&
          w(p + 4) == 0x020b001eu && w(p + 8) == 0x46u && w(p + 12) == 0x00100000u &&
          w(p + 16) == 0x00500050u && w(p + 20) == 0x005a0040u && w(p + 24) == 0x00800080u &&
          w(p + 28) == 0x00010000u && w(p + 32) == 5u && w(p + 36) == 0x300u && w(p + 40) == 0xffffu &&
          !w(p + 44);
 }
 /* 2CE588 may run on the door fade's first queued walk. Keep this
  * separate from the active 2CEA00 and detach cases. */
 /* CORE1E/1F uses the same floor samples as CORE46/47. An exit can
  * overlap the tail after PL00 has returned to idle. */
 const int street_walk = kind == 0x100 && v->requested_program == 0x1e && v->source_owner &&
                         !v->requested_bank && !v->info.bank && v->attached_room >= 0 &&
                         room == (unsigned)v->attached_room;
 /* CORE46/47 is the same original PL00 floor-material pair in every
  * room. Its issued mono voice remains valid after locomotion reaches idle
  * and while2CE588 starts the global fade; never require a new C1 here. */
 const int same_floor_owner = kind == 0x100 && v->source_owner && !v->requested_bank && !v->info.bank &&
                              v->attached_room >= 0 && room == (unsigned)v->attached_room;
 const int lower_walk = same_floor_owner && v->requested_program == 0x46;
 const int upper_walk = same_floor_owner && v->requested_program == 0x48;
 const int floor_pair = lower_walk || upper_walk;
 /* CORE52/53 can still be queued when the exit begins fading. The
  * selected PL00 descriptor and rendered slot are checked below. */
 const int queued_ramp = kind == 0x100 && v->requested_program == 0x52 && v->source_owner &&
                         v->attached_room >= 0 && room == (unsigned)v->attached_room && !v->info.bank;
 if(v->info.pending||(v->flags18&0x80000u)){
  if((room!=0x100&&!street_walk&&!floor_pair&&!queued_ramp)||kind!=0x100||
     (v->requested_program!=0x1e&&!floor_pair&&!queued_ramp)||!v->source_owner||
     (v->info.pending&&v->info.native_voice)||(!v->info.pending&&!v->info.native_voice))return 0;
 }else if(!v->info.native_voice)return 0;
 /* CORE CB/CC/CD resolve to the native PL00 bank. The C1 that issued
  * the voice can end before a door fade. 2CEA00 updates the submitted
  * mono command, independent of the player's new motion. */
 if(v->info.bank){
  const uint8_t *p=v->descriptor;
  const int row=v->info.program;
  /* CORE C8..CB map to PL00 rows 0..3 with identical centered
   * descriptors except for the sample index. A room fade may start
   * before these finite 11025 Hz samples have drained. */
  const int centered = row >= 0 && row <= 3 && room == (unsigned)v->attached_room &&
                       v->info.rate == 11025 && v->info.adsr1 == 0x80ff && v->info.adsr2 == 0x5fcb;
  /* CORE CE..DA resolve to bank 3. The disabled PL00 row 13 has no
   * sample, so each later program selects the previous slot. The first
   * row of the three-way D7 variation retains its variation bits. */
  const int hurt = ((row >= 6 && row <= 12) || (row >= 14 && row <= 18)) &&
                   room == (unsigned)v->attached_room && v->info.rate == 11025 && v->info.adsr1 == 0x80ff &&
                   v->info.adsr2 == 0x5fcb;
  const unsigned slot = row >= 14 ? (unsigned)row - 1 : (unsigned)row;
  const unsigned level = row >= 10 && row <= 12 ? 115u : row == 14 ? 120u : 127u;
  const int selected =
      v->requested_program == 0xd7 ? (row >= 15 && row <= 17) : v->requested_program == 0xc8 + row;
  /* 1C1370's finite CORE DE pickup can still be playing when R102
   * opens the pause/map fade. PCM preparation already authenticated the
   * PL00 sample; retain that submitted voice through the original +64
   * gain ramp. Neither a pending request nor another pickup is admitted. */
  if (room == 0x102 && v->attached_room == 0x102 && row == 0x16 && !v->info.pending &&
      v->info.native_voice && v->source_owner && kind == 0x100 &&
      v->model->root.original_vtable214 == 0x41d220 && v->model->native_identity == v->model &&
      v->model->bound && v->model->parts_ready && w(actor + 0x5a8) == 0x3f800000u && !v->requested_bank &&
      v->requested_program == 0xde && v->info.bank == 3 && v->info.sample_slot == 20 &&
      v->info.rate == 11025 && v->info.adsr1 == 0x80ff && v->info.adsr2 == 0x5fcb &&
      !v->external_channels && !v->info.position_mode && v->flags18 == 5 && !v->flags1c &&
      w(p) == 0x00160003u && w(p + 4) == 0x000f0014u && w(p + 8) == 0x55 && w(p + 12) == 0x00210000u &&
      w(p + 16) == 0x00730073u && w(p + 20) == 0x005a0040u && !w(p + 24) && w(p + 28) == 0x00ff0000u &&
      w(p + 32) == 5 && !w(p + 36) && w(p + 40) == 0xffff && !w(p + 44))
    return 1;
  return !v->info.pending && v->info.native_voice && v->source_owner && kind == 0x100 &&
         v->model->root.original_vtable214 == 0x41d220 && v->model->native_identity == v->model &&
         v->model->bound && v->model->parts_ready && w(actor + 0x5a8) == 0x3f800000u &&
         !v->requested_bank && v->info.bank == 3 &&
         (hurt || row == 4 || row == 5 || centered) &&
         selected && v->info.sample_slot == slot && !v->external_channels && !v->info.position_mode &&
         v->flags18 == 5 && !v->flags1c && w(p) == ((uint32_t)row << 16 | 3u) &&
         w(p + 4) == 0x000f0000u + slot && w(p + 8) == (hurt ? 0x55u : 0x50u) && w(p + 12) == 0x00210000 &&
         w(p + 16) == level * 0x10001u && w(p + 20) == 0x005a0040 &&
         w(p + 24) == (centered || hurt ? 0u
                       : row == 4       ? 0xff80ff80u
                                        : 0xff00ff00u) &&
         w(p + 28) == 0x00ff0000 && w(p + 32) == (row == 15 ? 0x205u : 5u) && !w(p + 36) &&
         w(p + 40) == 0xffff && !w(p + 44);
 }
 if(room==0x101&&!street_walk){
  /* The R101 door can enter the map while this finite, centered player
   * cue is still queued in XAudio2. Keep its source and submitted pitch. */
  return kind == 0x100 && !v->external_channels && !v->info.position_mode && !v->requested_bank &&
         v->requested_program == 0x4c &&
         (v->info.program == 0x4d ||
          (v->info.program == 0x4c && v->attached_room == 0x101 && v->source_owner && !v->info.pending &&
           v->model->native_identity == v->model && v->model->root.original_vtable214 == 0x41d220 &&
           v->info.sample_slot == 53 && v->info.frames && v->info.rate == 14000 &&
           w(v->descriptor) == 0x004c0000u && w(v->descriptor + 4) == 0x021c0035u &&
           w(v->descriptor + 8) == 0x41u && w(v->descriptor + 12) == 0x00200000u &&
           w(v->descriptor + 20) == 0x005a0040u && w(v->descriptor + 24) == 0x0100ff00u &&
           !w(v->descriptor + 28) && w(v->descriptor + 32) == 0x105 && w(v->descriptor + 36) == 0x400 &&
           w(v->descriptor + 40) == 0xffffu && !w(v->descriptor + 44))) &&
         v->flags18 == 5 && v->flags1c == 5 && w(actor + 0x5a8) == 0x3f800000u &&
         w(v->descriptor + 0x10) == 0x00280028u;
 }
 /* An impact can still be mixed when PL00 opens a door. The seven
  * CORE 64 variants are submitted by the target. CORE 50 instead
  * belongs to PL00. Both families retain their own +1C flags. */
 if (!v->info.pending && room == (unsigned)v->attached_room && v->source_owner && !v->requested_bank &&
     !v->external_channels && !v->info.position_mode && v->model->native_identity == v->model &&
     v->model->bound && v->model->parts_ready && w(actor + 0x5a8) == 0x3f800000u) {
   const uint8_t *p = v->descriptor;
   const int row = v->info.program;
   /* CORE 121..124 use the same centered impact mix in demon fights.
   * The retained descriptor preserves the original mode flags. */
   if (row >= 0x121 && row <= 0x124 && row == v->requested_program && kind == 0x100 &&
       v->model->root.original_vtable214 == 0x41d220) {
     const unsigned slot = 147u + (unsigned)row - 0x121u;
     return v->flags18 == 5 && !v->flags1c && v->info.sample_slot == slot &&
            w(p) == ((unsigned)row << 16) && w(p + 4) == 0x01000000 + slot && w(p + 8) == 0x64 &&
            w(p + 12) == 0x00230000 && w(p + 16) == 0x00780078 && w(p + 20) == 0x005a0040 &&
            w(p + 24) == 0x0080ff80 && w(p + 28) == 0x00ff0000 && w(p + 32) == 0x60005 && !w(p + 36) &&
            w(p + 40) == 0xffff && !w(p + 44);
   }
   if (v->requested_program == 0x50 && row == 0x50 && kind == 0x100 &&
       v->model->root.original_vtable214 == 0x41d220) {
     return v->flags18 == 5 && v->flags1c == 3 && v->info.rate == 16000 && v->info.sample_slot == 56 &&
            w(p) == 0x00500000 && w(p + 4) == 0x04200038 && w(p + 8) == 0x50 && w(p + 12) == 0x00200000 &&
            w(p + 16) == 0x00640064 && w(p + 20) == 0x005a0040 && w(p + 24) == 0x0080ff80 && !w(p + 28) &&
            w(p + 32) == 5 && w(p + 36) == 0x300 && w(p + 40) == 0xffff && !w(p + 44);
   }
   /* The same actual target-submitted impact can select CORE0A..12.
    * A submitted finite mono tail survives the SaveMap fade and C1
    * replacement; never authorize a new request or draw a variant here. */
   if (room == 0x102 && v->attached_room == 0x102 && kind == 0x202 && v->direct_request &&
       v->requested_program == 0x0a && row >= 0x0a && row <= 0x12 && v->variants == 8 &&
       v->model->root.original_vtable214 == 0x4479c8 && w(actor + 0x214) == 0x4479c8 &&
       gh_enemy_entry_model_has_registered_resource(v->model) && v->flags18 == 4 && !v->flags1c &&
       v->info.rate == 22050 && v->info.sample_slot == (unsigned)row - 6u && v->info.adsr1 == 0x80ff &&
       v->info.adsr2 == 0x5fc0) {
     static const uint64_t authored[9] = {
         UINT64_C(0xf758f832920d7f4e), UINT64_C(0x8849185fbc59704f), UINT64_C(0x5062f878e7e8753b),
         UINT64_C(0xc49eba00e70cc133), UINT64_C(0x948bff1f317df67e), UINT64_C(0x9f364498712ae826),
         UINT64_C(0x5e0ff2b5b2f2a0bb), UINT64_C(0x974f2de3b3a9105a), UINT64_C(0x36cd60f844ea49bf)};
     uint64_t hash = UINT64_C(14695981039346656037);
     for (unsigned i = 0; i < 48; ++i)
       hash = (hash ^ p[i]) * UINT64_C(1099511628211);
     return hash == authored[row - 0x0a];
   }
   if (v->requested_program == 0x64 && row >= 0x64 && row <= 0x6a && kind >= 0x200 && kind < 0x300 &&
       v->model->root.original_vtable214 == 0x4479c8 &&
       gh_enemy_entry_model_has_registered_resource(v->model)) {
     const unsigned slot = (unsigned)row - 0x64 + 65;
     const unsigned level = row == 0x65 ? 115 : row == 0x69 ? 120 : 110;
     return v->flags18 == 4 && !v->flags1c && v->info.rate == 22050 && v->info.sample_slot == slot &&
            w(p) == ((unsigned)row << 16) && w(p + 4) == 0x04060000 + slot && w(p + 8) == 0x50 &&
            w(p + 12) == 0x00210000 && w(p + 16) == level * 0x10001u && w(p + 20) == 0x005a0040 &&
            w(p + 24) == 0x0080ff80 && w(p + 28) == 0x00ff0000 &&
            w(p + 32) == (row == 0x64 ? 0x604u : 4u) && !w(p + 36) && w(p + 40) == 0xffff && !w(p + 44);
   }
 }
 /* PL00 chooses CORE52/53 or 55/56 from the floor material. The
  * model's mutable work record can move to another room before detach.
  * Only these footsteps require a matching room at the original borrow.
  * Already playing roulette cues can legitimately span the transition. */
 const int ramp=v->requested_program==0x52;
 const int factory=v->requested_program==0x55&&v->source_owner;
 if((ramp||factory)&&v->attached_room!=v->model->work->room)return 0;
 /* CORE channel 0B includes the directly submitted 1D and 29 cues.
  * It uses one fixed PCM row, no alternate selection or attached part. */
 const int platform=room==0x206&&v->attached_room==0x206&&v->source_owner;
 const int landing=(platform||(room==0x400&&v->attached_room==0x400&&v->source_owner))&&
     v->requested_program==0x18;
 const int direct=(landing||(platform&&v->requested_program==0x29)||room==0x200||(room>=0x400&&room<=0x409&&
     (v->requested_program==0x1d||v->requested_program==0x29)))&&
    !v->info.pending&&v->source_owner&&
    v->requested_program==v->info.program&&h(v->descriptor+6)==0x020b;
 /* lower_walk was authenticated before the queued-voice fade gate. */
 if(room!=0x102&&room!=0x100&&!ramp&&!factory&&!direct&&!street_walk&&!upper_walk&&!lower_walk)return 0;
 if(kind==0x100){
  /* The R100 exit and R102 map fade both enter 2CEA00 with an
   * already submitted finite walk. Validate the actual selected row,
   * without drawing another variation or starting a new voice. */
  const uint8_t *p=v->descriptor;
  const int live_player=!v->requested_bank&&!v->external_channels&&!v->info.position_mode&&
      (direct?(v->flags18==4||v->flags18==5):(v->flags18&~0x80000u)==5)&&
      v->model->native_identity==v->model&&v->model->bound&&
      v->model->parts_ready&&v->model->root.original_vtable214==0x41d220&&
      w(actor+0x214)==0x41d220&&w(actor+0x5a8)==0x3f800000;
  if(live_player&&direct&&landing)
   return v->flags18==4&&v->flags1c==3&&v->info.sample_slot==17&&
      w(p)==0x00180000u&&w(p+4)==0x020b0011u&&w(p+8)==0x46u&&w(p+12)==0x00210000u&&
      w(p+16)==0x00460046u&&w(p+20)==0x005a0040u&&w(p+24)==0x0080ff80u&&
      w(p+28)==0x00ff0000u&&w(p+32)==4&&w(p+36)==0x300&&w(p+40)==0xffff&&!w(p+44);
  if(live_player&&direct)
   return v->flags1c==3&&w(p)==(uint32_t)v->info.program<<16&&h(p+4)==v->info.sample_slot&&
      w(p+8)==0x46&&!h(p+12)&&h(p+16)<=127&&h(p+16)==h(p+18)&&w(p+20)==0x005a0040&&
      w(p+24)==0x00800080&&w(p+32)==v->flags18&&w(p+36)==0x300&&w(p+40)==0xffff&&!w(p+44);
  if(live_player&&street_walk&&(v->info.program==0x1e||v->info.program==0x1f)){
   const unsigned variant=v->info.program-0x1e;
   const uint16_t pitch = v->submitted_pitch ? v->submitted_pitch : v->info.pitch_q12;
   if(!pitch || v->info.rate!=14000 || v->info.adsr1!=0x80ff || v->info.adsr2!=0x5fc0 ||
      v->info.frames!=((variant ? 1316u : 2856u)*4096u+pitch-1u)/pitch)return 0;
   return v->info.sample_slot==23u+variant&&v->flags1c==3&&w(p)==(0x1eu+variant)<<16&&
      w(p+4)==0x021e0017u+variant&&w(p+8)==0x41&&w(p+12)==0x00100000&&
      w(p+16)==0x00190019&&w(p+20)==0x005a0040&&w(p+24)==0x0080ff80&&
      !w(p+28)&&w(p+32)==(variant?5u:0x105u)&&w(p+36)==0x300&&w(p+40)==0xffff&&!w(p+44);
  }
  /* The floor pairs use the same envelope and gain flags. */
  if(!live_player||(!ramp&&!factory&&!upper_walk&&v->requested_program!=0x46))return 0;
  const unsigned variant=(unsigned)v->info.program-(unsigned)v->requested_program;
  const unsigned slot=(factory?60u:ramp?57u:upper_walk?49u:47u)+variant;
  /* CORE slots47/48 decode to102/47 original ADPCM blocks at14kHz.
   * info.frames is the rendered48kHz command length, not that source
   * sample count. Match render() using its actual immutable key-on pitch;
   * later EE pitch-ratio updates do not rebuild the submitted PCM. */
  if (floor_pair) {
    if (variant > 1 || v->info.rate != 14000 || v->info.adsr1 != 0x80ff || v->info.adsr2 != 0x5fc0)
      return 0;
    const uint16_t rendered_pitch = v->submitted_pitch ? v->submitted_pitch : v->info.pitch_q12;
    if (!rendered_pitch)
      return 0;
    /* CORE49 and 50 share the same 73-block sound in the SES sample directory. */
    const uint64_t source_frames = upper_walk ? 73u * 28u : (variant ? 1316u : 2856u);
    const uint64_t rendered_frames = (source_frames * 4096u + rendered_pitch - 1u) / rendered_pitch;
    if (v->info.frames != rendered_frames)
      return 0;
  }
  return variant<=1&&v->info.sample_slot==slot&&v->flags1c==5&&
     w(p)==(uint32_t)v->info.program<<16&&w(p+4)==0x021c0000u+slot&&
     w(p+8)==0x41&&w(p+12)==0x00200000&&w(p+16)==((ramp||factory)?0x00320032u:upper_walk?0x002d002du:0x00190019u)&&
     w(p+20)==0x005a0040&&w(p+24)==(factory?0x001effe2u:0x0100ff00u)&&!w(p+28)&&
     w(p+32)==(variant?5u:0x105u)&&w(p+36)==0x400&&w(p+40)==0xffff&&!w(p+44);
 }

 if(room!=0x102)return 0;
 const int program=v->info.program;
 if(kind!=0x202||v->model->root.size<=0x1650||w(actor+0x564)!=0x200||
    h(actor+0x640)!=11||actor[0x1650]!=5||v->requested_bank||
    v->requested_program!=0x0a||program<0x0a||program>0x12||
    v->flags18!=4||v->flags1c)return 0;
 const unsigned authored=program==0x0f?120u:program==0x12?115u:110u;
 return h(v->descriptor+4)==(unsigned)(program-6)&&h(v->descriptor+0xe)==0x21&&
        w(v->descriptor+0x10)==authored*0x10001u;
}

/* 2CEBA8 scales the authored level by +64. 2CEEAC limits the change
 * to six command units while the native endpoint keeps its pitch. */
static gh_voice_status update_live_mono_gain(gh_se_voice_engine *s,struct voice *v,
 const gh_se_attached_environment *env,unsigned roulette_slow_flags)
{
 const float ratio=sound_float(env->gain64_bits);
 if(!(ratio>=0&&ratio<=1))return unsupported(s,0x2ceba8);
 const unsigned master=s->mix.se_level_q8;
 if(!master)return GH_VOICE_OK;
 /* The verified master can represent each 7-bit level distinctly. Recover
  * the last command from the existing pre-envelope master-scaled gain. */
 const unsigned previous=((unsigned)v->base_gain*127u+master/2u)/master;
 const unsigned authored=h(v->descriptor+0x10);
 /* 2CEA00's flag4 clears its retained gains before the six-unit
  * approach, so mode-zero mute begins immediately. Mode zero keeps pitch. */
 const int muted=(roulette_slow_flags&4u)!=0;
 unsigned target=(unsigned)nearbyintf((float)authored*ratio);
 if(roulette_slow_flags&2u){
  target=(unsigned)((float)(unsigned)((float)authored*ratio)*1.4f);
  if(target>128)target=128;
 }
 const unsigned command=muted?0:approach(previous,target,6);
 const uint16_t base=(uint16_t)(master*command/127u);
 if(base==v->base_gain)return GH_VOICE_OK;
 const uint16_t level=(uint16_t)((unsigned)base*(unsigned)v->info.stop_current/0x7f00u/2u);
 const float gain=(float)level/16384.0f;
 const gh_voice_status status=gh_audio_output_voice_gain(s->output,v->info.native_voice,gain,gain);
 if(status){s->frontier=0x374f30;return status;}
 v->base_gain=base;
 v->info.left_q14=v->info.right_q14=v->info.level_q14=level;
 return GH_VOICE_OK;
}

static gh_voice_status attached_update(gh_se_voice_engine *s,struct voice *v)
{
 QA_PENDING_STAGE(v,"binding");
#ifdef GH_NATIVE_STARTUP_QA
 v->qa_pending_env=0;v->qa_pending_system=v->qa_pending_game=v->qa_pending_gain=0;
 v->qa_pending_output=v->qa_pending_level=v->qa_pending_reverb=0;
#endif
 if(v->registered_late_death&&v->info.pending&&!late_death_voice_live(v))return unsupported(s,0x2ce588);
 if(v->registered_critical&&v->info.pending&&v->model&&!registered_critical_live(v))
  return unsupported(s,0x2ce588);
 if(v->registered_om363_ground&&v->info.pending){
  uint8_t descriptor[48];gh_sound_span sample,tail;
  const int om361 =
      v->om363_resource.kind == 0x361 || (v->om363_resource.kind == 0x368 && v->ems363_factory &&
                                          gh_r200_dropped368_factory(v->ems363_factory, v->model));
  const int bank = v->om363_resource.kind == 0x3b7 ? 2 : 0;
  if (gh_audio_get_program(s->registry, bank, v->requested_program, 0, descriptor) ||
      memcmp(descriptor, v->descriptor, 48) ||
      gh_audio_sample_at(s->registry, bank, bank ? 8 : (om361 ? 136 : 144), &sample, &tail) ||
      sample.size != 16 ||
      !om363_ground_voice_profile(v, bank, v->requested_program, descriptor, sample.data))
    return unsupported(s, 0x2ce588);
 }
 if(v->registered_r700_36a_hit&&v->info.pending&&!r700_36a_hit_live(v))return unsupported(s,0x2ce588);
 if(v->registered_r801_a8&&v->requested_program==38&&!r801_a8_adx_clip(s,v))return unsupported(s,0x2ce588);
 if(v->registered_r801_projectile_hit&&v->info.pending&&!r801_projectile_hit_live(v))return unsupported(s,0x2ce588);
 if(v->registered_em0b_projectile&&v->info.pending&&!r203_em0b_shot_clip(s,v))return unsupported(s,0x2ce588);
 if(v->registered_r303_partner&&v->info.pending&&!r303_partner_voice_live(v))
  return unsupported(s,0x2ce588);
 if(v->registered_r500_drinking&&v->info.pending){
  uint8_t descriptor[48];gh_sound_span sample,tail;
  if(!r500_drinking_bank(s->registry)||gh_audio_get_program(s->registry,2,v->info.program,0,descriptor)||
     memcmp(descriptor,v->descriptor,48)||gh_audio_sample_at(s->registry,2,h(descriptor+4),&sample,&tail)||sample.size!=16||
     !r500_drinking_profile(v,2,v->info.program,descriptor,sample.data))return unsupported(s,0x2ce588);
 }
 if (v->registered_ol0e_break && v->info.pending) {
   uint8_t descriptor[48];
   gh_sound_span sample, tail;
   if (!ol0e_break_voice_live(v) ||
       !(v->requested_bank ? ol0e_break_bank(s->registry) : ol0e_core_bank(s->registry)) ||
       gh_audio_get_program(s->registry, v->info.bank, v->info.program, 0, descriptor) ||
       memcmp(descriptor, v->descriptor, 48) ||
       gh_audio_sample_at(s->registry, v->info.bank, h(descriptor + 4), &sample, &tail) ||
       sample.size != 16 ||
       !ol0e_break_voice_profile(v, v->info.bank, v->info.program, descriptor, sample.data))
     return unsupported(s, 0x2ce588);
 }
 if(v->registered_ol29&&v->info.pending){uint8_t descriptor[48];gh_sound_span sample,tail;
  if(gh_audio_get_program(s->registry,2,0x6b,0,descriptor)||memcmp(descriptor,v->descriptor,48)||
     gh_audio_sample_at(s->registry,2,h(descriptor+4),&sample,&tail)||!ol29_voice_profile(v,2,0x6b,descriptor,sample.data))return unsupported(s,0x2ce588);
 }
 if(v->registered_r206_rock&&v->info.pending){
  uint8_t descriptor[48];gh_sound_span sample,tail;
  if(!r206_rock_bank(s->registry)||gh_audio_get_program(s->registry,2,v->requested_program,0,descriptor)||
   memcmp(descriptor,v->descriptor,48)||gh_audio_sample_at(s->registry,2,h(descriptor+4),&sample,&tail)||sample.size!=16||
   !r206_rock_profile(v,2,v->info.program,descriptor,sample.data))return unsupported(s,0x2ce588);
 }
 if(v->registered_r300_ticket&&v->info.pending&&!r300_ticket_pcm_bank(s->registry,v))
   return unsupported(s,0x2ce588);
 if (v->registered_r201_machine && v->info.pending &&
     (v->requested_program == 0x7e ? !r201_machine_adx_clip(s, v) : !r201_machine_pcm_bank(s->registry, v)))
   return unsupported(s, 0x2ce588);
 if(v->registered_r404_press&&v->info.pending){
  uint8_t descriptor[48];gh_sound_span sample,tail;
  if(!r404_press_bank(s->registry)||gh_audio_get_program(s->registry,2,v->requested_program,0,descriptor)||
     memcmp(descriptor,v->descriptor,48)||gh_audio_sample_at(s->registry,2,h(descriptor+4),&sample,&tail)||sample.size!=16||
     !r404_press_voice_profile(v,2,v->info.program,descriptor,sample.data))return unsupported(s,0x2ce588);
 }
 if(v->registered_item_spawn&&v->info.pending&&v->model&&!registered_item_spawn_live(v))
  return unsupported(s,0x2ce588);
 if(v->sequence_transform_ranged&&v->info.pending&&!transform_sequence_live(v))
  return unsupported(s,0x2cbf78);
 if(v->registered_transform_air&&v->info.pending&&!transform_air_voice(v))
  return unsupported(s,0x2cbf78);
 if(v->registered_transform_step&&v->info.pending&&!registered_transform_step_live(v))
  return unsupported(s,0x2cbf78);
 if(v->registered_em56_deflect&&v->info.pending&&!registered_em56_deflect_voice(v))return unsupported(s,0x2cbf78);
 if(v->registered_transform_deflect&&v->info.pending&&!registered_transform_deflect_voice(v))
  return unsupported(s,0x2cbf78);
 if((v->registered_reinforcement_rear||v->registered_r103_em27_pressure||v->registered_r103_md2_pressure||v->registered_r103_default_deflect||v->registered_r103_md2_deflect||v->registered_gate_md2_air||v->registered_r103_md2_air||v->registered_r103_boss_air)&&v->info.pending&&!registered_r103_parry_voice(v))
  return unsupported(s,0x2cbf78);
 if((v->registered_em00_parry||v->registered_md1_air||v->registered_card_air)&&v->info.pending&&v->model&&!registered_em00_parry_voice(v))
  return unsupported(s,0x2cbf78);
 if(v->registered_transform_critical&&v->info.pending&&v->model&&!registered_transform_critical_source(v))
  return unsupported(s,0x2ce588);

 if((v->sequence_long_grab_death||v->sequence_long_grab_b4)&&v->info.pending&&v->model&&
    !long_grab_death_source_live(v))return unsupported(s,0x2ce588);
 /* CORE B9's newly recovered material lane retains the same birth
  * source epoch while queued, even after AI/C1 replacement. */
 if(v->sequence_core_aa&&v->requested_program==0xb9&&v->info.pending&&
    (!v->finite_source_known||!v->model||!v->model->enemy_entry||
     !finite_voice_owner(s,v,v->sequence_resource,v->model->enemy_entry->resource.file_extent)))
  return unsupported(s,0x2ce588);
 if(v->sequence_r104_wall&&v->info.pending&&!r104_wall_sequence_live(v))return unsupported(s,0x2cbf78);
 if(v->sequence_arena_wall&&v->info.pending&&v->model&&
    (!v->finite_source_known||!v->model->enemy_entry||
     !finite_voice_owner(s,v,v->sequence_resource,v->model->enemy_entry->resource.file_extent)))
  return unsupported(s,0x2ce588);
 if(v->registered_recoil_sequence&&v->info.pending&&!registered_recoil_sequence(s,v))
  return unsupported(s,0x2ce588);
 if(v->registered_finite_voice&&v->info.pending&&!registered_finite_voice_profile(s,v,NULL))
  return unsupported(s,0x2ce588);
 /* Actual detach captures the position and releases the model after PCM is
  * prepared. Its independent pending voice remains valid with modelNULL. */
 if(v->registered_transform_spawn&&v->info.pending&&v->model&&
    !r100_devil_spawn_cue(v,v->descriptor))return unsupported(s,0x2ce588);
 if(v->registered_transform_fade&&v->info.pending&&v->model&&!transform_fade_voice(s,v))
  return unsupported(s,0x2ce588);
 if(v->sequence_r104_pair&&v->info.pending&&!r104_pair_core29_source(v))
  return unsupported(s,0x2ce588);
 if(v->sequence_default_grab&&v->info.pending&&v->model&&
    (v->sequence_default_grab!=1||!default_grab_sequence_resource(v)))
  return unsupported(s,0x2ce588);
 if(v->sequence_default_knockdown&&v->info.pending&&
    !default_knockdown_resource(v->model,v->sequence_resource,v->default_knockdown_resource_bytes))
  return unsupported(s,0x2ce588);
 if(v->registered_r505_3b0&&v->info.pending&&!r505_3b0_pcm_bank(s->registry,v))
   return unsupported(s,0x2ce588);
 if (v->registered_r301_ball && v->info.pending && !r301_ball_core104_voice(s, v, NULL))
   return unsupported(s, 0x2ce588);
 if (v->registered_r301_positioned) {
   if (v->info.pending && !r301_positioned_finite(s, v, NULL) && !r301_positioned_adx_clip(s, v))
     return unsupported(s, 0x2cdff0);
   gh_se_attached_environment current = {0};
   gh_voice_status status = v->probe(v->probe_context, v->info.source_position, 1, &current, &s->frontier);
   return status ? status : spatial_update(s, v, &current);
 }
 if(v->registered_r801_positioned){
  if(v->info.pending&&!r801_positioned_finite(s,v,NULL))return unsupported(s,0x2cdff0);
  gh_se_attached_environment current={0};
  gh_voice_status status=v->probe(v->probe_context,v->info.source_position,1,&current,&s->frontier);
  return status?status:spatial_update(s,v,&current);
 }
 if(v->ts_environment){QA_PENDING_STAGE(v,"spatial");QA_PENDING_ENV(v,v->ts_environment);return spatial_update(s,v,v->ts_environment);}
 /* 2CE640 passes the voice's own +40 vector, including the zero
  * position for a centered gate sound. Select the room send once at start. */
 if (!v->source_owner && v->info.pending && v->info.bank == 2 && v->info.program == 0x14 &&
     (v->flags18 & 1u) && !v->wet_selection_known) {
   gh_bundle_entry entry = {.bytes = s->origin_seh, .size = s->origin_seh_size};
   gh_se_attached_environment env = {.system_flags_5e4 = s->mix.system_flags};
   if (!(env.system_flags_5e4 & 0x08000000u)) {
     if (!entry.bytes || gh_actor_sound_reverb_002cae10(&entry, v->info.source_position, &env.reverb))
       return unsupported(s, 0x2cae10);
     return select_attached_reverb(s, v, &env);
   }
 }
 if(!v->source_owner)return GH_VOICE_OK;
 gh_voice_status status;
 if(v->registered_r407_scroll==1&&!r407_scroll_live(v))return unsupported(s,0x2ce588);
 if(!v->info.pending&&(v->model||v->registered_r407_scroll==1)){
  QA_PENDING_STAGE(v,"position");
  status=source_position(v,1);
  if(status){s->frontier=0x2cea00;return status;}
 }
 gh_se_attached_environment env={0};
 QA_PENDING_STAGE(v,"probe");
 status=v->probe(v->probe_context,v->info.source_position,v->info.pending&&(v->flags18&1)!=0,&env,&s->frontier);
 if(status)return status;
 QA_PENDING_ENV(v,&env);QA_PENDING_STAGE(v,"mono-policy");
 if(voice_uses_ee_mix(v)){QA_PENDING_STAGE(v,"spatial");return spatial_update(s,v,&env);}
 if(v->info.position_mode)return unsupported(s,0x2cf058);
 if(env.se_level_q8!=s->mix.se_level_q8)return unsupported(s,0x375630);
 if(env.output_mode!=1)return unsupported(s,0x37d680);
 /* Original Roulette sets the two global sound bits before attached
  * update. Existing active mode-zero mono voices keep their authored
  * pan and follow their own +1C gain flags, including boss footsteps. */
 const int roulette_cue=!v->info.pending&&v->info.native_voice&&
    !v->external_channels&&(v->flags18==4||v->flags18==5)&&(v->flags1c==3||v->flags1c==5)&&
    v->part_index==-1&&v->model&&v->model->work&&
    (v->model->work->room==0x100||v->model->work->room==0x103||v->model->work->room==0x104||v->model->work->room==0x200)&&
    h(v->descriptor+0x14)==64&&h(v->descriptor+0x10)==h(v->descriptor+0x12)&&
    ((env.sound_flags_ac&&env.sound_flags_b0&&
      (*env.sound_flags_ac&*env.sound_flags_b0&0x400000u))||v->spatial_slow);
 unsigned roulette_slow=0;
 const int start_fade=v->info.pending&&(env.system_flags_5e4&0x08000000u);
 const int live_gain=roulette_cue||((!v->info.pending||start_fade)&&
    (v->model?save_map_live_mono_gain_cue(v):!v->info.pending&&v->verified_live_gain));
 if((env.system_flags_5e4&0x08000000u)&&!live_gain)return unsupported(s,0x2ce588);
 if(env.game_flags_5d8&0x40u)return unsupported(s,0x2cda80);
 if(v->flags18&~(live_gain?0x80005u:5u))return unsupported(s,v->info.pending?0x2ce588:0x2cea00);
 gh_voice_status wet=select_attached_reverb(s,v,&env);if(wet)return wet;
 if(!v->info.pending&&(v->flags18&4)&&env.gain64_bits!=0x3f800000u&&!live_gain)
  return unsupported(s,0x2cea00);
 if(v->model){
  QA_PENDING_STAGE(v,"speed");
  float speed;
  memcpy(&speed,v->model->root.bytes+0x5a8,4);
  if(!isfinite(speed)||(!roulette_cue&&(v->flags1c&1)&&
                       (speed<.5f||(v->info.pending&&env.debug58c>=0&&speed<1))))
   return unsupported(s,v->info.pending?0x2ce588:0x2cea00);
  roulette_slow=roulette_cue&&speed<.5f?v->flags1c:0;
 }
 if(!live_gain)return GH_VOICE_OK;
 /* 2CE6D0 scales the two centered levels by +68 once. The bit set at
  * 2CE778 excludes this voice from the +64 ramp at 2CEBB4. */
 if(v->flags18&0x80000u)return GH_VOICE_OK;
 if(start_fade){
  const float ratio=sound_float(env.gain68_bits);
  if(!env.gain68_known||!(ratio>=0&&ratio<=1))return unsupported(s,0x2ce588);
  v->mono_start_level=(uint8_t)((float)h(v->descriptor+0x10)*ratio);
  v->flags18|=0x80000u;
  return GH_VOICE_OK;
 }
 QA_PENDING_STAGE(v,"gain");status=update_live_mono_gain(s,v,&env,roulette_slow);
 if(!status){
  if(roulette_cue)v->spatial_slow=(uint8_t)(roulette_slow!=0);
  else v->verified_live_gain=1;
 }
 return status;
}
gh_voice_status gh_se_voice_detach_actor_002ce488(gh_se_voice_engine *s, gh_actor_model *model)
{
  if (!s || !model)
    return GH_VOICE_ARGUMENT;
  s->frontier = 0;
  for (unsigned i = 0; i < 64; i++) {
    struct voice *v = s->voices + i;
    if (v->used != 1 || v->model != model)
      continue;
    if (v->info.pending) {
      gh_voice_status e = source_position(v, 0);
      if (e) {
        s->frontier = 0x2ce488;
        return e;
      }
    }
    if (v->registered_r505_3b0) {
      if (!r505_3b0_pcm_bank(s->registry, v))
        return unsupported(s, 0x2ce488);
      v->r505_3b0_detached = 1;
    }
    if (v->registered_r300_ticket) {
      if (!r300_ticket_pcm_bank(s->registry, v))
        return unsupported(s, 0x2ce488);
      v->r300_ticket_detached = 1;
    }
    if (v->registered_r201_machine == 3) {
      if (!r201_machine_control_pcm_bank(s->registry, v))
        return unsupported(s, 0x2ce488);
      v->r201_machine_control_detached = 1;
    }
    if (v->registered_r500_drinking) {
      if (!r500_drinking_resource(model, &v->r500_drinking_resource))
        return unsupported(s, 0x2ce488);
      v->r500_drinking_detached = 1;
    }
    if (v->registered_r700_36a_hit) {
      if (!r700_36a_hit_live(v))
        return unsupported(s, 0x2ce488);
      v->r700_36a_hit_detached = 1;
    }
    if (v->registered_r801_projectile_hit) {
      if (!r801_projectile_hit_live(v))
        return unsupported(s, 0x2ce488);
      v->r801_projectile_hit_detached = 1;
    }
    if (v->registered_em0b_projectile) {
      if (!r203_em0b_shot_clip(s, v))
        return unsupported(s, 0x2ce488);
      v->em0b_projectile_detached = 1;
    }
    /* R301 can retire the gunner in the frame that queues a footstep.
     * 2CE488 has captured its position. Keep only the admitted CORE sample
     * and object generation through the pending mix, never a retired actor. */
    const int r301_step =
        v->info.pending && v->registered_finite_voice && model->work && model->work->room == 0x301 &&
        model->enemy_entry && model->enemy_entry->request.entry_number == 9 && !v->requested_bank &&
        v->variants == 1 &&
        core_walk_sample_family(v->requested_program, v->info.program, v->descriptor, NULL) &&
        r301_cannon_grab_voice(v, NULL, NULL);
    if (r301_step && !registered_finite_voice_profile(s, v, NULL))
      return unsupported(s, 0x2ce488);
    const int verified = v->verified_live_gain || save_map_live_mono_gain_cue(v);
    if (gh_actor_model_sound_return(model))
      return GH_VOICE_ARGUMENT;
    /* 2CE488 clears the model reference. Active 2CEA00 mode zero keeps
   * using the same owner, descriptor and +64 gain until the voice ends. */
    v->r301_step_detached = (uint8_t)r301_step;
    v->verified_live_gain = (uint8_t)verified;
    v->model = NULL;
    v->part_index = -1;
  }
  return GH_VOICE_OK;
}
gh_voice_status gh_se_voice_detach_scroll_002ce488(gh_se_voice_engine*s,const gh_scene_meshes*meshes,uint32_t handle){
 if(!s||!meshes||!handle)return GH_VOICE_ARGUMENT;s->frontier=0;
 for(unsigned i=0;i<64;i++){struct voice*v=s->voices+i;if(!v->used||v->registered_r407_scroll!=1||v->scroll_meshes!=meshes||v->scroll_handle!=handle)continue;
  if(v->info.pending){gh_voice_status e=source_position(v,0);if(e){s->frontier=0x2ce488;return e;}}
  v->registered_r407_scroll=2;v->scroll_meshes=NULL;v->scroll_root=v->scroll_scp=v->scroll_script=NULL;
 }return GH_VOICE_OK;
}
gh_voice_status gh_se_voice_abort_attached_owner(gh_se_voice_engine *s,const void *owner)
{
 if(!s||!owner)return GH_VOICE_ARGUMENT;
 for(unsigned i=0;i<64;++i){
  struct voice *v=s->voices+i;
  if(!v->used||v->source_owner!=owner)continue;
  if(v->info.native_voice){
   gh_voice_status error=gh_audio_output_stop(s->output,v->info.native_voice);
   if(error&&error!=GH_VOICE_BOUNDS){s->frontier=0x2ce488;return error;}
  }
  drop(s,(int)i,0);
 }
 return GH_VOICE_OK;
}
unsigned gh_se_voice_attached_reservations(const gh_se_voice_engine*s){unsigned n=0;if(s)for(unsigned i=0;i<64;i++)n+=s->voices[i].used==2;return n;}
gh_voice_status gh_se_voice_abort_attached_request(gh_se_voice_engine *s,const void *owner,const void *key)
{
 if(!s||!owner||!key)return GH_VOICE_ARGUMENT;
 for(unsigned i=0;i<64;++i){
  struct voice *v=s->voices+i;
  if(v->used!=2||v->source_owner!=owner||v->request_key!=key)continue;
  if(v->info.native_voice){
   const gh_voice_status status=gh_audio_output_stop(s->output,v->info.native_voice);
   if(status&&status!=GH_VOICE_BOUNDS){s->frontier=0x2ce488;return status;}
  }
  drop(s,(int)i,0);
 }
 return GH_VOICE_OK;
}
static gh_voice_status stop_command(gh_se_voice_engine *s,int index,int ticks)
{
 struct voice *v=s->voices+index;QA_UPDATE_SELECT(s,index,"stop");
 int active=0;
 uint64_t played=0;
 gh_voice_status error=gh_audio_output_active(s->output,v->info.native_voice,&active,&played);
 if(error&&error!=GH_VOICE_BOUNDS)return error;
 if(error==GH_VOICE_BOUNDS||!active){drop(s,index,error==GH_VOICE_OK);return GH_VOICE_OK;}
 if(ticks<=0||!played){
  error=gh_audio_output_stop(s->output,v->info.native_voice);
  if(error&&error!=GH_VOICE_BOUNDS)return error;
  if(v->info.channel<51&&s->channels[v->info.channel]==index)s->channels[v->info.channel]=-1;
  v->info.channel=NONE;
  v->info.native_voice=0;
  v->info.retiring=1;
  v->info.stopping=0;
 }else if(v->info.stop_current){
  const int step=-(int)v->info.stop_current/ticks;
  v->info.stop_step=(int16_t)(step?step:-1);
  v->info.stop_count=0;
  v->info.stopping=1;
 }
 return GH_VOICE_OK;
}

static gh_voice_status sequence_queued_stops(gh_se_voice_engine *s,uint64_t *retain_retiring)
{
 /* Original 375050 reserves its shared command before this frame's EE
  * start commands. 37BE98 observes that order for the ADX link allocator. */
 int has_global=0;
 for(unsigned q=0;q<s->stop_count;q++)
  if(!s->stops[q].consumed&&!s->stops[q].handle)has_global=1;
 for(unsigned q=0;q<s->stop_count;q++){
  voice_stop *cmd=&s->stops[q];
  if(cmd->consumed)continue;
  if(has_global){
   /* 37C388 visits occupied links in slot order. A zero owner matches
    * every link. Stop these before any new starts acquire their slots. */
   for(unsigned ch=0;ch<51;ch++){
    int index=s->channels[ch];
    if(index<0)continue;
    struct voice *v=&s->voices[index];
    if(cmd->handle&&cmd->handle!=v->info.original_handle)continue;
    gh_voice_status error=stop_command(s,index,cmd->ticks);
    if(error)return error;
    if(v->used&&v->info.retiring)*retain_retiring|=UINT64_C(1)<<index;
    if(cmd->handle)break;
   }
   cmd->consumed=1;
   continue;
  }
  for(int j=s->head;j!=-1;j=s->voices[j].next){
   struct voice *v=s->voices+j;
   if(!v->external_channels||v->info.original_handle!=s->stops[q].handle)continue;
   if(v->info.native_voice){
    gh_voice_status error=stop_command(s,j,s->stops[q].ticks);
    if(error){s->frontier=0x37d820;return error;}
   }
   cmd->consumed=1;
   break;
  }
 }
 return GH_VOICE_OK;
}

static int gate_close_voice(const struct voice *v)
{
 return !v->source_owner&&v->info.bank==2&&v->info.program==0x11&&
        r105_gate_close_descriptor(v->descriptor);
}

static gh_voice_status voice_update_body(gh_se_voice_engine *s,uint32_t *flags_ac,uint32_t *flags_b0)
{
 int i;unsigned issued=s?s->stop_count:0;if(!s)return GH_VOICE_ARGUMENT;s->frontier=0;i=s->head;
 if(s->wet_active){gh_voice_status prepared=preflight_native_reverb(s);if(prepared)return prepared;}
 /* 375380 ages existing links before37BE98 consumes this frame's queue.
  * Newly constructed37C160 links start at0 and must stay0 this visit. */
 for(unsigned c=0;c<51;++c)if(s->channels[c]!=-1){struct voice *old=s->voices+s->channels[c];if(old->age!=UINT32_MAX)++old->age;}
 uint64_t retain_retiring=0;
 gh_voice_status queued=sequence_queued_stops(s,&retain_retiring);
 if(queued)return queued;
 while(i!=-1){struct voice *v=s->voices+i;int next=v->next;QA_UPDATE_SELECT(s,i,"lifetime");
  if(!v->used){i=next;continue;}
  if(retain_retiring&(UINT64_C(1)<<i)){++v->ee_age;i=next;continue;}
  /* 2CDA80 publishes the descriptor's bit before checking the IOP reply. */
  if(!v->info.retiring&&gate_close_voice(v)){
   if(!flags_ac||!flags_b0)return unsupported(s,0x2cda80);
   *flags_b0|=UINT32_C(0x04000000);
   *flags_ac|=UINT32_C(0x04000000);
  }
  /* Submitting a newer voice reaps finished XAudio2 sources. Resolve the
   * endpoint lifetime before updating the older voice's attached gains. */
  if(!v->info.pending&&v->info.native_voice){
   int active;uint64_t played;
   gh_voice_status error=gh_audio_output_active(s->output,v->info.native_voice,&active,&played);
   if(error&&error!=GH_VOICE_BOUNDS)return error;
   if(error==GH_VOICE_BOUNDS||!active){drop(s,i,error==GH_VOICE_OK);i=next;continue;}
  }
  /* 2CDC68 asks 3750E0 for the link before calling 2CEA00. A
   * priority-suppressed or unqueued start has no native channel.
   * Status zero at 2CDC98 ages the EE request without a gain update. */
  if(!v->info.pending&&!v->info.native_voice&&!v->info.retiring&&
     v->source_owner&&!(v->flags18&0x10u)){
   if(v->ee_age<0x80000000u&&v->ee_age>v->descriptor[0x22])drop(s,i,0);
   else ++v->ee_age;
   i=next;continue;
  }
  if(!v->info.retiring){
   gh_voice_status attached=attached_update(s,v);
   if(attached){
    note_attached_failure(s,(gh_se_attached_failure){.flags=v->flags18,
        .part_index=v->part_index,.bank=v->info.bank,.program=v->info.program,
        .during_update=1,.position_mode=v->info.position_mode,.status=attached,
        .combat_profile=v->combat_profile},v->model);
    return attached;
   }
  }
  if(v->info.pending){
   /* Original shared SDE queue has48 entries. Overflowed EE voices observe
    * no SDE handle on the next update; don't invent extra queue capacity. */
   if(issued>=48){qa_object_voice_decision(v,"queue-capacity",NONE,-1);v->info.pending=0;++v->ee_age;i=next;continue;}++issued;
   unsigned first=v->group_first,end=first+v->group_count,channel;
   int replaced=-1;
   for(channel=first;channel<end && s->channels[channel]!=-1;++channel){}
   if(channel==end){
    unsigned minimum=255,picked=first;uint32_t age=0;
    for(unsigned c=first;c<end;++c){struct voice *old=s->voices+s->channels[c];if(old->priority<minimum)minimum=old->priority;}
    if(v->priority<minimum || (v->priority==minimum && !v->replace_equal)){qa_object_voice_decision(v,"priority-suppressed",NONE,(int)minimum);v->info.pending=0;++v->ee_age;i=next;continue;}
    for(unsigned c=first;c<end;++c){struct voice *old=s->voices+s->channels[c];if(old->priority==minimum && age<=old->age){age=old->age;picked=c;}}
    channel=picked;
    replaced=s->channels[channel];
    if(!v->external_channels){drop(s,replaced,1);replaced=-1;}
   }
   QA_PENDING_STAGE(v,"pitch");
   if((h(v->descriptor+0x18)||h(v->descriptor+0x1a)||v->spatial_slow)&&v->pitch_setup<2){
    if(!s->pitch.loaded)return unsupported(s,0x37d760);
    if(!v->pitch_setup){
     int16_t low,high;
     uint16_t a=(uint16_t)h(v->descriptor+0x18),b=(uint16_t)h(v->descriptor+0x1a);
     memcpy(&low,&a,2);memcpy(&high,&b,2);
     gh_voice_status e=gh_se_pitch_choose_0037d760(&s->pitch,low,high,&v->selected_offset);
     if(e){s->frontier=0x37d760;return e;}
     v->pitch_setup=1;
    }
    gh_voice_status pitch=resolve_ee_pitch(s,v,v->spatial_slow,&v->selected_pitch);
    if(pitch)return pitch;
    if(!v->selected_pitch)return unsupported(s,0x38e4);gh_voice_status e=prepare_pcm_with_pitch(s,v->info.bank,v->info.program,v->descriptor,v,v->selected_pitch);if(e)return e;v->pitch_setup=2;
   }
   /* PCM preparation above restores the authored gain after pitch selection. */
   if((v->flags18&0x80000u)&&!voice_uses_ee_mix(v)){
    v->base_gain=(uint16_t)((unsigned)s->mix.se_level_q8*v->mono_start_level/127u);
    v->info.level_q14=v->info.left_q14=v->info.right_q14=(uint16_t)(v->base_gain/2);
   }
   uint16_t left=v->info.level_q14,right=left;
   if(gate_close_voice(v))right=(uint16_t)(((uint32_t)v->origin_right_gain*(unsigned)v->info.stop_current/0x7f00u)/2u);
   if(voice_uses_ee_mix(v)){apply_spatial_mix(s,v);left=v->info.left_q14;right=v->info.right_q14;}
   float left_gain=(float)left/16384.0f,right_gain=(float)right/16384.0f;
   if(v->external_channels){
    QA_PENDING_STAGE(v,"adx");
    /* 37CF00 uses the existing link table. 37BF10 interprets its final
     * three links as ADX sequence owners, separate from SPU voice DSP. */
    if(channel<48||channel>=51)return unsupported(s,0x37bf10);
    gh_voice_status error=GH_VOICE_OK;
    if(!v->pcm.samples)error=sequence_prepare(s,v);
    if(!error)error=sequence_gain(s,v,&left_gain);
    if(error)return error;
    right_gain=left_gain;
    if(replaced>=0){
     error=gh_audio_output_stop(s->output,s->voices[replaced].info.native_voice);
     if(error&&error!=GH_VOICE_BOUNDS){s->frontier=0x37d820;return error;}
     drop(s,replaced,0);
    }
   }
   QA_PENDING_STAGE(v,"submit");
   gh_audio_reverb_route wet_route={0};
   if(v->wet_selection_known&&!v->wet_selection.external){
    gh_voice_status route=gh_audio_reverb_route_000033a4(s->effect_config,&v->wet_selection,channel,&wet_route);
    if(route){s->frontier=0x374ef8;return route;}
    if(wet_route.wet_send){route=publish_native_reverb(s);if(route)return route;s->wet_active=1;}
   }
   gh_voice_status error=wet_route.wet_send?
      gh_audio_output_play_reverb(s->output,&v->pcm,wet_route.core,48000,v->pcm.loop_frames?v->info.pitch_q12:0,left_gain,right_gain,&v->info.native_voice):
      v->pcm.loop_frames&&!v->external_channels?
      gh_audio_output_play_q12(s->output,&v->pcm,v->info.pitch_q12,left_gain,right_gain,&v->info.native_voice):
      v->external_channels==2?
      gh_audio_output_play_stereo(s->output,&v->pcm,v->info.rate,left_gain,right_gain,&v->info.native_voice):
      gh_audio_output_play(s->output,&v->pcm,v->external_channels?v->info.rate:48000,left_gain,right_gain,&v->info.native_voice);
   if(error){s->frontier=0x374df8;return error;}
   qa_object_voice_decision(v,"queued",channel,-1);
   gh_audio_pcm_release(&v->pcm);v->submitted_pitch=v->info.pitch_q12;v->info.pending=0;v->info.channel=(uint8_t)channel;s->channels[channel]=i;
  }else if(!v->info.native_voice)drop(s,i,0);
  if(v->used)++v->ee_age; /* actual EE+24 ADDIU/SW, modulo2^32 */
  i=next;
 }
 /* QueueStop is consumed before the per-node ramp scan, matching
  *375F68/37BE98 before37CAE0. SamplesPlayed is the explicit native busy
  * acknowledgement replacing asynchronous IOP feedback, not an EE oracle. */
 for(unsigned q=0;q<s->stop_count;q++)for(int j=s->head;j!=-1;j=s->voices[j].next){struct voice*v=s->voices+j;
  if(s->stops[q].consumed||v->info.original_handle!=s->stops[q].handle||!v->info.native_voice)continue;
  gh_voice_status e=stop_command(s,j,s->stops[q].ticks);if(e)return e;
  break;
 }
 s->stop_count=0;
 /* 37CAE0 counts occupied links in its scan, including a PCM link whose
  * ramp retires it at this visit. Supported native SE uses kind 1. */
 uint8_t kind1=0;
 for(int j=s->head;j!=-1;j=s->voices[j].next){struct voice*v=s->voices+j;QA_UPDATE_SELECT(s,j,"stop-ramp");
  if(!v->info.native_voice)continue;
  ++kind1;
  if(!v->info.stopping)continue;
  if(!v->info.stop_current){gh_voice_status e=gh_audio_output_stop(s->output,v->info.native_voice);if(e&&e!=GH_VOICE_BOUNDS)return e;
   if(v->info.channel<51&&s->channels[v->info.channel]==j)s->channels[v->info.channel]=-1;
   v->info.channel=NONE;v->info.native_voice=0;v->info.retiring=1;v->info.stopping=0;
  }else{int next=v->info.stop_current+v->info.stop_step;if(next<0)next=0;v->info.stop_current=(int16_t)next;v->info.stop_count++;
   v->info.level_q14=(uint16_t)(((uint32_t)v->base_gain*(unsigned)next/0x7f00)/2);
   uint16_t left=v->info.level_q14,right=left;
   if(gate_close_voice(v))right=(uint16_t)(((uint32_t)v->origin_right_gain*(unsigned)v->info.stop_current/0x7f00u)/2u);
   if(voice_uses_ee_mix(v)){apply_spatial_mix(s,v);left=v->info.left_q14;right=v->info.right_q14;}
   float left_gain=(float)left/16384.0f,right_gain=(float)right/16384.0f;
   if(v->external_channels){
    gh_voice_status e=sequence_gain(s,v,&left_gain);if(e)return e;
    right_gain=left_gain;
   }
   gh_voice_status e=gh_audio_output_voice_gain(s->output,v->info.native_voice,left_gain,right_gain);
   if(e==GH_VOICE_BOUNDS)drop(s,j,0);else if(e)return e;
  }
 }
 s->last_kind1_count=kind1;
 /* Actual375414 calls374B00 after37CAE0 and before the outgoing
  * channel/voice tables. No publication occurs at2CA390/3749D8.
  * Existing dry-only engines still publish without creating any wet buses. */
 if(s->effect_config){
#ifdef GH_NATIVE_STARTUP_QA
  s->qa_update_voice=-1;
#endif
  gh_voice_status e=gh_audio_effect_publish_00374b00(s->effect_config);
  if(e){s->frontier=0x374b00;return e;}
  if(s->wet_active){e=publish_native_reverb(s);if(e)return e;}
 }
 return GH_VOICE_OK;
}
#ifdef GH_NATIVE_STARTUP_QA
static gh_voice_status update_with_sound_flags_body(gh_se_voice_engine*s,uint32_t *flags_ac,uint32_t *flags_b0)
#else
gh_voice_status gh_se_voice_update_with_sound_flags(gh_se_voice_engine*s,uint32_t *flags_ac,uint32_t *flags_b0)
#endif
{
 if(!s)return GH_VOICE_ARGUMENT;
 fenv_t env;
 if(feholdexcept(&env))return GH_VOICE_PLATFORM;
 if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_VOICE_PLATFORM;}
 gh_voice_status status=voice_update_body(s,flags_ac,flags_b0);
 if(fesetenv(&env))return GH_VOICE_PLATFORM;
 if(status)return status;
 /* 2CA4D0 sends another stop after 375380/375500 consume the
  * current commands. The new command is therefore for the next update. */
 for(unsigned i=0;i<8;i++){
  uint32_t handle=s->actor_stop_retry[i];
  if(!handle)continue;
#ifdef GH_NATIVE_STARTUP_QA
  s->qa_update_voice=-1;
  for(unsigned n=0;n<64;n++)if(s->voices[n].used&&s->voices[n].info.original_handle==handle){s->qa_update_voice=(int)n;break;}
  if(s->qa_update_voice>=0)QA_PENDING_STAGE(s->voices+s->qa_update_voice,"actor-stop-retry");
#endif
  int accepted;
  status=gh_se_voice_request_stop_00375050(s,handle,5,&accepted);
  if(status)return status;
  s->actor_stop_retry[i]=0;
 }
 return GH_VOICE_OK;
}
#ifdef GH_NATIVE_STARTUP_QA
gh_voice_status gh_se_voice_update_with_sound_flags(gh_se_voice_engine*s,uint32_t *flags_ac,uint32_t *flags_b0)
{
 if(s)s->qa_update_voice=-1;
 const gh_voice_status result=update_with_sound_flags_body(s,flags_ac,flags_b0);
 if(result)qa_update_failure(s,s&&s->qa_update_voice>=0&&s->qa_update_voice<64?s->voices+s->qa_update_voice:NULL,result,NULL);
 return result;
}
#endif

gh_voice_status gh_se_voice_update(gh_se_voice_engine*s)
{
 return gh_se_voice_update_with_sound_flags(s,NULL,NULL);
}
gh_voice_status gh_se_voice_query(const gh_se_voice_engine *s,uint32_t handle,gh_se_voice_info *out)
{if(!s || !handle || !out)return GH_VOICE_ARGUMENT;for(unsigned i=0;i<64;++i)if(s->voices[i].used && s->voices[i].info.original_handle==handle){*out=s->voices[i].info;out->attached_model=s->voices[i].model;out->attached=s->voices[i].model!=NULL||s->voices[i].registered_r407_scroll==1;out->attached_part=s->voices[i].model?s->voices[i].part_index:-1;return GH_VOICE_OK;}return GH_VOICE_BOUNDS;}
uint32_t gh_se_voice_frontier(const gh_se_voice_engine *s){return s?s->frontier:0;}
gh_voice_status gh_se_voice_pcm_view(const gh_se_voice_engine *s,uint32_t handle,const int16_t **samples,size_t *frames)
{
 if(!s || !handle || !samples || !frames)return GH_VOICE_ARGUMENT;
 for(unsigned i=0;i<64;++i)if(s->voices[i].used && s->voices[i].info.original_handle==handle){
  if(!s->voices[i].info.pending)return GH_VOICE_BOUNDS;
  if(!s->voices[i].info.pitch_q12||s->voices[i].external_channels==2)return GH_VOICE_UNSUPPORTED;
  if(s->voices[i].external_channels&&!s->voices[i].pcm.samples)return GH_VOICE_BOUNDS;
  *samples=s->voices[i].pcm.samples;*frames=s->voices[i].pcm.frames;return GH_VOICE_OK;
 }
 return GH_VOICE_BOUNDS;
}

unsigned gh_se_voice_external_adx_nodes(const gh_se_voice_engine *s)
{
 unsigned count=0;
 if(s)for(unsigned i=0;i<64;i++)
  count+=s->voices[i].used&&s->voices[i].external_channels;
 return count;
}
unsigned gh_se_voice_active_nodes(const gh_se_voice_engine*s){unsigned n=0;if(s)for(unsigned i=0;i<64;i++)n+=s->voices[i].used==1;return n;}
gh_voice_status gh_se_voice_request_stop_00375050(gh_se_voice_engine*s,uint32_t handle,int16_t ticks,int*accepted){
 if(!s||!accepted||(!handle&&ticks!=0))return GH_VOICE_ARGUMENT;*accepted=0;s->frontier=0;
 if(ticks < -1)return unsupported(s,0x378020);
 /* Zero/finished ramp sets the IOP 3998 fast-release override. A -1
  * key-off keeps the sample's release rate and needs a native tail. */
 if(ticks==-1)for(int i=s->head;i!=-1;i=s->voices[i].next){
  const struct voice *voice=s->voices+i;
  if(voice->info.original_handle==handle&&voice->info.adsr2==0x5fcb&&!voice->info.retiring)
   return unsupported(s,0x37d820);
 }
 if(s->stop_count==48)return GH_VOICE_OK;
 s->stops[s->stop_count++]=(voice_stop){handle,ticks,0};*accepted=1;return GH_VOICE_OK;
}

int gh_se_voice_driver_busy_00375180(const gh_se_voice_engine *s)
{
 /* 37D1A8(1,0) skips STOP records. Native START records are allocated
  * and dispatched within one owner-thread update. Between updates the
  * remaining term is the last completed kind-1 activity count. */
 return s&&s->last_kind1_count!=0;
}
gh_voice_status gh_se_voice_stop_actor_002cbba0(gh_se_voice_engine *s,uint32_t handle)
{
 if(!s)return GH_VOICE_ARGUMENT;
 if(!handle)return GH_VOICE_OK;
 int accepted;
 gh_voice_status status=gh_se_voice_request_stop_00375050(s,handle,5,&accepted);
 if(status)return status;
 /* Original retries even if the SDK command slot was exhausted. */
 for(unsigned i=0;i<8;i++){
  if(s->actor_stop_retry[i])continue;
  s->actor_stop_retry[i]=handle;
  break;
 }
 return GH_VOICE_OK;
}

static gh_voice_status stop_linked_node(gh_se_voice_engine *s,int index,int16_t ticks)
{
 const struct voice *voice=&s->voices[index];
 if(voice->info.native_voice||voice->info.retiring){
  int accepted;
  /* The original void call ignores a full command queue. */
  return gh_se_voice_request_stop_00375050(s,voice->info.original_handle,ticks,&accepted);
 }
 drop(s,index,0);
 return GH_VOICE_OK;
}

gh_voice_status gh_se_voice_stop_linked_for_shutdown(gh_se_voice_engine *s)
{
 if(!s)return GH_VOICE_ARGUMENT;
 s->frontier=0;
 /* 2CA060 walks the live list once. Unlink preserves the removed node's
  * own next link. Unpublished attached reservations are outside this list. */
 for(int i=s->head;i!=-1;i=s->voices[i].next){
  gh_voice_status error=stop_linked_node(s,i,0);
  if(error)return error;
 }
 return GH_VOICE_OK;
}

gh_voice_status gh_se_voice_stop_bank_002cbc58(gh_se_voice_engine*s,int16_t bank,int16_t ticks){
 if(!s||bank<0||bank>=52)return GH_VOICE_ARGUMENT;if(ticks < -1)return unsupported(s,0x378020);s->frontier=0;
 /* Check before dropping pending nodes or publishing any stop commands. */
 if(ticks==-1)for(int i=s->head;i!=-1;i=s->voices[i].next){
  const struct voice *voice=s->voices+i;
  if(voice->info.bank==bank&&voice->info.native_voice&&voice->info.adsr2==0x5fcb)
   return unsupported(s,0x37d820);
 }
 for(int i=s->head;i!=-1;){struct voice*v=s->voices+i;int next=v->next;
  if(v->info.bank==bank){gh_voice_status e=stop_linked_node(s,i,ticks);if(e)return e;}i=next;
 }return GH_VOICE_OK;
}
gh_voice_status gh_se_voice_scene_exit_begin(gh_se_voice_engine*s){
 if(!s)return GH_VOICE_ARGUMENT;s->frontier=0;
 for(int bank=0;bank<52;bank++){gh_voice_status e=gh_se_voice_stop_bank_002cbc58(s,(int16_t)bank,10);if(e)return e;}
 for(int i=s->head;i!=-1;){struct voice*v=s->voices+i;int next=v->next;if(!v->info.native_voice&&!v->info.retiring)drop(s,i,0);i=next;}
 return GH_VOICE_OK;
}

int gh_se_voice_uses_registry(const gh_se_voice_engine*s,const gh_audio_registry*r){return s&&r&&s->registry==r;}

/* 2CBE68(bank,1) leaves voices whose original IOP submit bit is set. */
void gh_se_voice_discard_unsubmitted_bank_002cbe68(gh_se_voice_engine *s,int16_t bank)
{
 if(!s)return;
 for(int i=s->head;i!=-1;){
  struct voice *v=s->voices+i;
  const int next=v->next;
  if(v->info.bank==bank&&!v->info.native_voice&&!v->info.retiring)drop(s,i,0);
  i=next;
 }
}
unsigned gh_se_voice_bank_nodes(const gh_se_voice_engine*s,int16_t bank){unsigned n=0;if(s)for(unsigned i=0;i<64;i++)n+=s->voices[i].used==1&&s->voices[i].info.bank==bank;return n;}
int gh_se_voice_bank_in_use(const gh_se_voice_engine *s,int16_t bank)
{
 if(s)for(unsigned i=0;i<64;++i)
  if(s->voices[i].used&&s->voices[i].info.bank==bank)return 1;
 return 0;
}

/* Native sound SDK setup, once before voices: own tables and original RNG,
 * loaded through the SAME disc; no module execution or DSP emulation. */
gh_voice_status gh_se_voice_bind_pitch_reference(gh_se_voice_engine*s,gh_disc*d){if(!s||!d)return GH_VOICE_ARGUMENT;if(s->pitch.loaded||s->head!=-1||gh_se_voice_attached_reservations(s))return GH_VOICE_UNSUPPORTED;return gh_se_pitch_load_reference(&s->pitch,d);}
gh_voice_status gh_se_voice_pitch_state(const gh_se_voice_engine*s,uint16_t*out){if(!s||!out)return GH_VOICE_ARGUMENT;if(!s->pitch.loaded)return GH_VOICE_UNSUPPORTED;*out=s->pitch.random_state;return GH_VOICE_OK;}

gh_voice_status gh_se_voice_reset_table_002cda48(gh_se_voice_engine *s)
{
 if(!s)return GH_VOICE_ARGUMENT;
 /* No stop, decoder poll or forced EOS here: 2CA040 drains SDE first. */
 if(s->last_kind1_count)return unsupported(s,0x375180);
 for(unsigned i=0;i<64;i++)if(s->voices[i].used){
  const struct voice *v=&s->voices[i];
  /* STOP retains an EE descriptor for the rest of this update. Once
   * the source and channel have both gone, reset may reclaim it just
   * like the next ordinary update, without polling a dead endpoint. */
  if(v->info.native_voice||(v->info.retiring&&v->info.channel!=NONE))
   return unsupported(s,0x375180);
  if(v->model){unsigned held=0;
   for(unsigned j=0;j<64;j++)held+=s->voices[j].used&&s->voices[j].model==v->model;
   if(!v->model->bound||v->model->native_identity!=v->model||v->model->sound_borrowers<held)
    return unsupported(s,0x2cda48);
  }
 }
 for(unsigned i=0;i<64;i++)if(s->voices[i].used)drop(s,(int)i,0);
 memset(s->voices,0,sizeof(s->voices));
 for(unsigned i=0;i<51;i++)s->channels[i]=-1;
 s->head=-1;memset(s->stops,0,sizeof(s->stops));s->stop_count=0;
 memset(s->actor_stop_retry,0,sizeof(s->actor_stop_retry));
 memset(&s->attached_failure,0,sizeof(s->attached_failure));
 /* Keep serial monotonic: stale native handles must not name new voices. */
 s->frontier=0;return GH_VOICE_OK;
}
int gh_se_voice_warm_ready(const gh_se_voice_engine *s)
{
 if(!s||s->sequence.disc||s->last_kind1_count||s->head!=-1||s->stop_count)return 0;
 for(unsigned i=0;i<64;i++)if(s->voices[i].used)return 0;
 return 1;
}
