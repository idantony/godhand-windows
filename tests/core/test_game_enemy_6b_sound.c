#include "game_actor_attached_sound.h"
#include "game_actor_sequence.h"
#include "game_om35d.h"
#include "game_om_frame.h"
#include "game_enemy_factory.h"
#include "game_enemy_model.h"
#include "enemy_se_banks.h"
#include "game_scene_placements.h"
#include "game_enemy_ems.h"
#include "game_scene_tables.h"
#include "game_ray_query.h"
#include "adx.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t *read_file(gh_disc*d,const char*p,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,p,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
typedef struct {gh_sound_scene*s;gh_bundle*b;gh_boot_work*w;gh_dvd_jobs*d;gh_heap*h;gh_task_threads*t;int done;} loader;
static void load(void*p,int32_t unused){loader*l=p;(void)unused;C(!gh_sound_scene_initialize_002cabe8(l->s,l->b,l->w,l->d,l->h,l->t));l->done=1;}
static void store(void*p,float f){memcpy(p,&f,4);}
static uint32_t word(const void *p){uint32_t value;memcpy(&value,p,4);return value;}
/* GNU link wrapping records calls from unchanged production se_voice.
 * No implementation here initializes a device or claims samples played. */
typedef struct {float left,right;size_t frames;int live;unsigned channels;uint64_t hash;uint32_t rate;} recorded_voice;
static recorded_voice submitted[1024];
static unsigned submissions,gain_updates,stops,pitch_updates,recorded_output_fail_once;
static char command_order[4096];
static unsigned command_count;
static uint16_t latest_target,latest_submitted;
static max_align_t transport;
static uint64_t pcm_hash(const int16_t *pcm,size_t count)
{
 uint64_t hash=UINT64_C(14695981039346656037);
 for(size_t i=0;i<count;++i){
  const uint16_t sample=(uint16_t)pcm[i];
  hash=(hash^(sample&255u))*UINT64_C(1099511628211);
  hash=(hash^(sample>>8))*UINT64_C(1099511628211);
 }
 return hash;
}
static gh_voice_status record_pcm(gh_audio_output *output,const gh_adpcm_pcm *pcm,
 uint32_t rate,float left,float right,uint32_t *handle,unsigned channels)
{
 C(output==(gh_audio_output *)&transport&&pcm&&pcm->samples&&pcm->frames&&
   (rate==48000||rate==24000));
 C(submissions<sizeof(submitted)/sizeof(submitted[0])&&left>=0&&right>=0);
 if(recorded_output_fail_once){--recorded_output_fail_once;return GH_VOICE_PLATFORM;}
 size_t nonzero=0;
 for(size_t i=0;i<pcm->frames*channels;++i)nonzero+=pcm->samples[i]!=0;
 C(nonzero>0);
 submitted[submissions]=(recorded_voice){left,right,pcm->frames,1,channels,pcm_hash(pcm->samples,pcm->frames*channels),rate};
 *handle=++submissions;
 return GH_VOICE_OK;
}
gh_voice_status __wrap_gh_audio_output_play(gh_audio_output *output,const gh_adpcm_pcm *pcm,
 uint32_t rate,float left,float right,uint32_t *handle)
{return record_pcm(output,pcm,rate,left,right,handle,1);}
gh_voice_status __wrap_gh_audio_output_play_stereo(gh_audio_output *output,const gh_adpcm_pcm *pcm,
 uint32_t rate,float left,float right,uint32_t *handle)
{return record_pcm(output,pcm,rate,left,right,handle,2);}
gh_voice_status __wrap_gh_audio_output_play_q12(gh_audio_output *output,const gh_adpcm_pcm *pcm,
 uint16_t pitch,float left,float right,uint32_t *handle)
{C(pitch&&!pcm->loop_frames);return record_pcm(output,pcm,48000,left,right,handle,1);}
gh_voice_status __wrap_gh_audio_output_active(gh_audio_output *output,uint32_t handle,
 int *active,uint64_t *played)
{
 C(output==(gh_audio_output *)&transport&&handle&&handle<=submissions);
 /* 2 means the fake backend reached EOS but still owns the stop handle. */
 *active=submitted[handle-1].live==1;*played=0;
 return GH_VOICE_OK;
}
gh_voice_status __wrap_gh_audio_output_stop(gh_audio_output *output,uint32_t handle)
{
 C(output==(gh_audio_output *)&transport&&handle&&handle<=submissions&&submitted[handle-1].live);
 submitted[handle-1].live=0;++stops;
 return GH_VOICE_OK;
}
gh_voice_status __wrap_gh_audio_output_voice_gain(gh_audio_output *output,uint32_t handle,
 float left,float right)
{
 C(output==(gh_audio_output *)&transport&&handle&&handle<=submissions&&submitted[handle-1].live);
 submitted[handle-1].left=left;submitted[handle-1].right=right;++gain_updates; C(command_count<sizeof(command_order)); command_order[command_count++]='G';
 return GH_VOICE_OK;
}

gh_voice_status __wrap_gh_audio_output_voice_pitch_ratio(gh_audio_output *output,uint32_t handle,
 uint16_t target,uint16_t submitted_pitch)
{
 C(output==(gh_audio_output *)&transport&&handle&&handle<=submissions&&submitted[handle-1].live);
 C(target&&submitted_pitch&&command_count<sizeof(command_order));
 command_order[command_count++]='P';
 ++pitch_updates;
 latest_target=target;
 latest_submitted=submitted_pitch;
 return GH_VOICE_OK;
}

static void check_program(gh_audio_registry *registry,int16_t bank,int16_t program,
 unsigned slot,unsigned rate,size_t frames)
{
 uint8_t row[48];
 gh_sound_span descriptor,tail;
 gh_adpcm_pcm pcm={0};
 C(!gh_audio_get_program(registry,bank,program,0,row)&&row[4]==slot&&!row[5]);
 C(!gh_audio_sample_at(registry,bank,slot,&descriptor,&tail)&&descriptor.size==16);
 uint32_t actual_rate;
 memcpy(&actual_rate,descriptor.data+4,4);
 C(actual_rate==rate&&descriptor.data[8]==0xff&&descriptor.data[9]==0x80&&
   descriptor.data[10]==0xcb&&descriptor.data[11]==0x5f);
 C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&pcm)&&pcm.frames==frames);
 for(size_t block=0;block<pcm.source_bytes;block+=16)
  C(tail.data[block+1]==(block+16==pcm.source_bytes?1:0));
 gh_audio_pcm_release(&pcm);
}

/* Select the original AFD row independently of the attached voice's clip
 * lookup, then compare the complete decoded stereo PCM at the transport. */
static uint64_t core_sequence_hash_at_rate(gh_audio_registry *registry,gh_disc *disc,
 const uint8_t *elf,size_t elf_size,unsigned row,unsigned member,uint32_t frames,uint32_t rate)
{
 gh_sound_span afd;uint64_t offset,bytes;
 C(!gh_audio_external_sample(registry,0,(int16_t)row,&afd,&offset,&bytes)&&afd.size==32&&
   afd.data[0]==row&&!afd.data[1]&&afd.data[2]==member&&!afd.data[3]);
 size_t index;C(!gh_disc_find(disc,"se/core.afs",&index));
 uint8_t *encoded=malloc((size_t)bytes);C(encoded&&!gh_disc_read(disc,index,offset,encoded,(size_t)bytes));
 gh_adx_key key;gh_adx_decoder *decoder;gh_adx_info info;
 C(!gh_adx_key_from_elf(elf,elf_size,&key)&&!gh_adx_open(encoded,(size_t)bytes,&key,&decoder)&&
   !gh_adx_inspect(decoder,&info)&&info.channels==2&&info.sample_rate==rate&&info.sample_count==frames);
 int16_t *pcm=malloc((size_t)frames*2*sizeof(*pcm));size_t decoded;
 C(pcm&&!gh_adx_decode(decoder,pcm,frames,&decoded)&&decoded==frames);
 const uint64_t hash=pcm_hash(pcm,(size_t)frames*2);
 free(pcm);gh_adx_close(decoder);free(encoded);return hash;
}
static uint64_t core_sequence_hash(gh_audio_registry *registry,gh_disc *disc,
 const uint8_t *elf,size_t elf_size,unsigned row,unsigned member,uint32_t frames)
{
 return core_sequence_hash_at_rate(registry,disc,elf,elf_size,row,member,frames,48000);
}

static void check_original_ses_row(gh_audio_registry *registry,const uint8_t *ses,
 size_t bytes,int16_t bank,int16_t program)
{
 C(bytes>=0x30&&!memcmp(ses,"SES\0",4));
 const uint32_t programs=word(ses+0x10),samples=word(ses+0x20);
 C(programs+8u<=bytes&&samples<=bytes&&(unsigned)program<word(ses+programs));
 const size_t row_offset=programs+word(ses+programs+4)+(size_t)program*48;
 C(row_offset+48<=bytes);
 uint8_t actual[48],expected[48];memcpy(expected,ses+row_offset,48);
 memcpy(expected,&(uint32_t){(uint32_t)(uint16_t)program<<16|(uint16_t)bank},4);
 C(!gh_audio_get_program(registry,bank,program,0,actual)&&!memcmp(actual,expected,48));
 const unsigned slot=expected[4]|(unsigned)expected[5]<<8;
 gh_sound_span sample,tail;
 C((size_t)samples+(slot+1u)*16<=bytes&&!gh_audio_sample_at(registry,bank,(int16_t)slot,&sample,&tail)&&
   sample.size==16&&!memcmp(sample.data,ses+samples+slot*16,16));
}

/* Supply the public attached-voice environment from the real loaded control.
 * The complete replay resolves EM00 to bank8; this isolated registry fixture
 * commits the original SES there without inventing the preceding load order. */
static gh_voice_status registry_probe(void *opaque,const float *position,int check_seh,
 gh_se_attached_environment *out,uint32_t *frontier)
{
 gh_actor_attached_sound *s=opaque;gh_sound_control *c=s->b.control;
 C(s->bound&&c->initialized&&s->b.scene->ready&&position);
 if(check_seh)C(!s->b.scene->seh.bytes&&!s->b.scene->seh.size);
 const uint8_t *work=(const uint8_t *)s->b.work;
 *out=(gh_se_attached_environment){.system_flags_5e4=word(work+0x5e4),.game_flags_5d8=word(work+0x5d8),
   .debug58c=(int32_t)word(work+0x58c),.gain64_bits=s->b.scene->ratios60[1],.se_level_q8=0x5a00,
   .output_mode=c->output_mode,.listener_mode110=c->listener_mode110,
   .sound_flags_ac=&c->flags_ac,.sound_flags_b0=&c->flags_b0,.scene_tables=s->scene_tables};
 memcpy(out->listener_position_c0,c->listener_position_c0,sizeof(out->listener_position_c0));
 memcpy(out->listener_matrix_d0,c->listener_matrix_d0,sizeof(out->listener_matrix_d0));
 *frontier=0;return GH_VOICE_OK;
}

static gh_voice_status registry_random(void *opaque,uint32_t *out,uint32_t *frontier)
{
 gh_actor_attached_sound *s=opaque;*frontier=0;
 return gh_game_mt_next_0030f348(s->b.random,out)?GH_VOICE_ARGUMENT:GH_VOICE_OK;
}

static gh_actor_motion_status registry_motion(gh_actor_attached_sound *s,
 const gh_motion_sound_request *request,uint32_t *handle,uint32_t *frontier)
{
 const gh_voice_status status=gh_se_voice_request_attached(s->b.voices,s,request,request->model,
   -1,request->bank,request->program,0,0,registry_probe,s,registry_random,s,handle);
 *frontier=gh_se_voice_frontier(s->b.voices);
 return status==GH_VOICE_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:
   status?GH_ACTOR_MOTION_CALLEE:GH_ACTOR_MOTION_OK;
}

typedef struct {
 gh_actor_attached_sound *source;
 gh_motion_sound_request request;
 uint32_t handle;
 unsigned calls;
 int require_registered_proof;
 int check_fixed_duplicate;
} square4_sequence_sound;
static gh_actor_motion_status square4_sequence_consumer(void *opaque,
 const gh_motion_sound_request *request,uint32_t *handle,uint32_t *frontier)
{
 square4_sequence_sound *p=opaque;
 p->request=*request;++p->calls;
 if(p->require_registered_proof){
  gh_sequence_sound_proof proof;C(gh_enemy_entry_model_is_registered(request->model)&&
    gh_actor_motion_sequence_sound_proof(request,&proof));
  gh_motion_sound_request copy=*request;uint32_t rejected=0,pc=0;
  C(gh_actor_attached_sound_motion(p->source,&copy,&rejected,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&
    !rejected&&pc==0x2cbf78);
 }
 const gh_actor_motion_status status=gh_actor_attached_sound_motion(p->source,request,handle,frontier);
 if(!status){
  p->handle=*handle;
  if(p->check_fixed_duplicate){
   uint32_t duplicate=99,pc=0;
   C(!gh_actor_attached_sound_motion(p->source,request,&duplicate,&pc)&&!duplicate&&!pc);
  }
 }
 return status;
}

#include "registered_md2_local_melee_voice_fixture.inc"
#include "registered_md0_combo_voice_fixture.inc"
#include "registered_finite_seq_voice_fixture.inc"
#include "registered_finite_age1_voice_fixture.inc"
#include "registered_md2_critical_retry_fixture.inc"
#include "registered_long_grab_death_voice_fixture.inc"
#include "registered_long_grab_b4_voice_fixture.inc"
#include "registered_finite_direct_voice_fixture.inc"
#include "default_counter_callee_fixture.inc"
#include "r103_em03_core7c_fixture.inc"
#include "registered_finite_centered_voice_fixture.inc"
#include "registered_linked_turn_voice_fixture.inc"
#include "registered_finite_fixed_spatial_voice_fixture.inc"
#include "registered_finite_mapped_voice_fixture.inc"
#include "registered_recoil_afd_voice_fixture.inc"
#include "registered_transform_spawn_voice_fixture.inc"
#include "registered_transform_frame2_fixture.inc"
static void verify_registered_default_grab134(gh_enemy_entry*,gh_disc*,gh_audio_registry*,const gh_actor_attached_sound_bindings*,int);
#include "registered_default_core7_voice_fixture.inc"
#include "registered_default_core134_voice_fixture.inc"

typedef struct {
 gh_disc *disc;gh_audio_registry *registry;gh_se_voice_engine *voices;
 gh_actor_attached_sound *source;gh_actor_attached_sound_bindings *bindings;
 gh_game_scene_tables *tables;gh_boot_work *work;gh_game_mt *random;
} wave_audio_fixture;

/* Same CORE121 descriptor, exercised with each real MD/TM3 resource owner. */
static void check_r100_wave_voice(wave_audio_fixture *f,gh_game_title_player *actor,
 gh_enemy_model *model,unsigned dependency,unsigned stamp)
{
 const gh_title_player_view saved_view=actor->view,saved_root=model->model.root;
 uint8_t *raw=actor->view.bytes,*saved=malloc(actor->view.size);C(saved);
 memcpy(saved,raw,actor->view.size);
 size_t bytes;uint8_t *ses=read_file(f->disc,"se/core.ses",&bytes);
 check_original_ses_row(f->registry,ses,bytes,0,0x121);
 gh_sound_span sample,tail;C(!gh_audio_sample_at(f->registry,0,147,&sample,&tail)&&sample.size==16&&
   word(sample.data)==0x176d0&&word(sample.data+4)==20000&&word(sample.data+8)==0x5fc080ff);
 gh_adpcm_pcm pcm={0};C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&pcm)&&pcm.frames);
 const size_t raw_frames=pcm.frames;gh_audio_pcm_release(&pcm);
 for(unsigned trial=0;trial<18;++trial){
  actor->view=saved_view;model->model.root=saved_root;memcpy(raw,saved,actor->view.size);f->work->room=0x100;
  memcpy(raw+0x2fe,&(uint16_t){dependency==0x220?0x220u:0x202u},2);
  memcpy(raw+0x564,&dependency,4);memcpy(raw+0x640,&(uint16_t){stamp},2);
  raw[0x1650]=0;memcpy(raw+0x16c4,&(uint32_t){0},4);
  memcpy(raw+0x2f4,&(uint32_t){0x0101},4);memcpy(raw+0x17b4,&(uint32_t){5},4);
  memcpy(raw+0x54a,&(uint16_t){1},2);store(raw+0x5a8,1);
  if(trial==3)f->work->room=0x105;
  if(trial==4)memcpy(raw+0x640,&(uint16_t){stamp-1},2);
  if(trial==5)memcpy(raw+0x564,&(uint32_t){0x201},4);
  if(trial==6)raw[0x1650]=1;
  if(trial==7)memcpy(raw+0x16c4,&(uint32_t){6},4);
  if(trial==8)memcpy(raw+0x2f4,&(uint32_t){0x1101},4);
  if(trial==9)raw[0x2f6]=1;
  if(trial==10)raw[0x2f7]=1;
  if(trial==11)memcpy(raw+0x17b4,&(uint32_t){3},4);
  if(trial==12)memcpy(raw+0x2fe,&(uint16_t){dependency==0x220?0x202u:0x220u},2);
  if(trial==13)model->model.root.original_vtable214=0x41d220;
  if(trial==14)actor->view.size=model->model.root.size=0x17b7;
  if(trial==15)memcpy(raw+0x214,&(uint32_t){0x4479c0},4);
  if(trial==16)raw[0x2f6]=2;
  C(!gh_actor_attached_sound_bind(f->source,f->bindings)&&
    !gh_actor_attached_sound_bind_scene_tables(f->source,f->tables));
  if(trial==2||trial==17)memcpy((uint8_t *)sample.data,&(uint32_t){0x176e0},4);
  gh_motion_sound_request cue={.model=&model->model,.actor=&actor->view,.bank=0,.program=0x121};
  uint32_t handle=0,frontier=0;const unsigned before=submissions;const gh_game_mt expected=*f->random;
  gh_actor_motion_status status=gh_actor_attached_sound_motion(f->source,&cue,&handle,&frontier);
  if(trial>=3&&trial<=16){
   C(status==GH_ACTOR_MOTION_UNSUPPORTED&&!handle&&frontier==0x2cbf78&&submissions==before);
  }else if(trial==17){
   C(status==GH_ACTOR_MOTION_UNSUPPORTED&&!handle&&frontier==0x35fc&&submissions==before);
  }else{
   if(trial==2){
    C(status==GH_ACTOR_MOTION_UNSUPPORTED&&!handle&&frontier==0x35fc&&submissions==before);
    memcpy((uint8_t *)sample.data,&(uint32_t){0x176d0},4);
    C(!gh_actor_attached_sound_motion(f->source,&cue,&handle,&frontier)&&handle&&!frontier);
   }else C(!status&&handle&&!frontier);
   uint32_t duplicate=99;C(!gh_actor_attached_sound_motion(f->source,&cue,&duplicate,&frontier)&&!duplicate&&!frontier);
   if(trial==1)raw[0x2f6]=1;
   C(!gh_se_voice_update(f->voices));gh_se_voice_info info;
   C(!gh_se_voice_query(f->voices,handle,&info)&&info.native_voice&&!info.pending&&
     info.bank==0&&info.program==0x121&&info.sample_slot==147&&info.rate==20000&&info.adsr2==0x5fc0&&
     submissions==before+1&&submitted[before].channels==1&&submitted[before].frames>raw_frames);
   printf("R100 wave dep%03X stamp%u CORE121 raw%zu PCM%zu hash%016llX\n",
      dependency,stamp,raw_frames,submitted[before].frames,(unsigned long long)submitted[before].hash);
  }
  memcpy((uint8_t *)sample.data,&(uint32_t){0x176d0},4);
  C(!memcmp(f->random,&expected,sizeof(expected)));
  C(!gh_actor_attached_sound_abort(f->source)&&stops==submissions&&!model->model.sound_borrowers);
 }
 actor->view=saved_view;model->model.root=saved_root;memcpy(raw,saved,actor->view.size);
 f->work->room=0x100;free(saved);free(ses);
}

#include "registered_om35d_voice_fixture.inc"
#include "registered_om363_ground_voice_fixture.inc"
#include "registered_e2_spawn_voice_fixture.inc"
static void transform_deflect_f6_hook(gh_enemy_devil_entry *call,gh_enemy_entry_tail *tail,void *opaque)
{
 transform_spawn_voice_fixture *f=opaque;gh_enemy_entry *e=&call->entry;gh_actor_model *m=&e->initialize.model.model;
 C(tail->frontier==0x2abbe8&&gh_enemy_entry_has_registered_transform_resource(e));
 memcpy((uint8_t*)e->b.work+0x5e4,&f->playback_flags,4);
 gh_se_mix mix;gh_se_voice_engine *voices;C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
  !gh_se_voice_create(f->registry,(gh_audio_output*)&transport,&mix,&voices));
 gh_actor_attached_sound_bindings binding=*f->bindings;binding.voices=voices;gh_game_scene_tables geometry={0};
 uint8_t *a=m->root.bytes,*saved=malloc(m->root.size);C(saved);memcpy(saved,a,m->root.size);
 const gh_object_view resource=e->resource;const gh_enemy_devil_entry *owner=e->transform_owner;
 const gh_model_view script=m->script;const int16_t room=e->b.work->room;
 gh_sound_span sample,data;C(!gh_audio_sample_at(f->registry,0,120,&sample,&data)&&word(sample.data)==485136);
 for(unsigned trial=0;trial<19;++trial){
  memcpy(a,saved,m->root.size);memcpy(a+0x2f4,&(uint32_t){0x6f00},4);e->resource=resource;e->transform_owner=owner;
  m->script=script;m->native_identity=m;e->b.work->room=trial==1?0x100:trial==2?0x104:0x102;
  if(trial>=3&&trial<=8)transform_bad_source(e,trial-3);
  if(trial==9)e->transform_owner=NULL;if(trial==10)a[0x2f6]=1;if(trial==11)a[0x2f7]=1;
  if(trial==12)m->native_identity=NULL;if(trial==13)m->script.bytes++;
  gh_actor_attached_sound source={0};C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&geometry));
  const gh_game_mt before_random=*binding.random;const unsigned before=submissions;uint32_t handle=0,pc=0;
  gh_motion_sound_request cue={.actor=&e->object.view,.model=m,.bank=0,.program=0xf6};
  if(trial==14)memcpy((uint8_t*)sample.data,&(uint32_t){485152},4);
  gh_actor_motion_status status=gh_actor_attached_sound_motion(&source,&cue,&handle,&pc);
  if(trial==14){C(status&&!handle&&pc==0x35fc&&submissions==before);memcpy((uint8_t*)sample.data,&(uint32_t){485136},4);
   status=gh_actor_attached_sound_motion(&source,&cue,&handle,&pc);}
  if(trial>=3&&trial<=13)C(status&&!handle&&submissions==before);
  else{
   C(!status&&handle&&!pc);
   if(trial==15){e->resource.source.generation++;C(gh_se_voice_update(voices)&&submissions==before);e->resource=resource;}
   if(trial==17)memcpy(a+0x2f4,&(uint32_t){0x1500},4);
   if(trial==18)memcpy(a+0x2f4,&(uint32_t){0x4b00},4);
   if(trial==16)a[0x2f6]=1; /* Original23DBBC advances after direct F6 submission. */
   C(!gh_se_voice_update(voices));gh_se_voice_info info;C(!gh_se_voice_query(voices,handle,&info)&&info.native_voice&&!info.pending&&
    info.bank==0&&info.program==0xf6&&info.sample_slot==120&&info.rate==18000&&info.adsr2==0x5fc0&&
    submissions==before+1&&submitted[before].channels==1&&submitted[before].frames==34870&&
    submitted[before].hash==UINT64_C(0x0735246600BB4A5B));
  }
  C(!memcmp(&before_random,binding.random,sizeof(before_random)));
  C(!gh_actor_attached_sound_abort(&source)&&!m->sound_borrowers);
 }
 e->resource=resource;e->transform_owner=owner;m->script=script;m->native_identity=m;memcpy(a,saved,m->root.size);free(saved);
 e->b.work->room=room;gh_se_voice_destroy(voices);memcpy((uint8_t*)e->b.work+0x5e4,&f->construction_flags,4);
 puts("PASS canonical own220 deflect F6 original PCM: two real factory flags, three rooms, six source witnesses, phase/variant/owner/script and queued-source refusal, sample retry, exact PCM/fullMT");
}
static void verify_transform_deflect_f6(gh_disc *disc,const gh_enemy_entry_bindings *entry,
 gh_audio_registry *registry,const gh_actor_attached_sound_bindings *bindings)
{
 transform_spawn_voice_fixture f={.disc=disc,.registry=registry,.bindings=bindings,
  .playback_flags=word((uint8_t*)entry->work+0x5e4)};f.construction_flags=f.playback_flags|0x20000000u;
 memcpy((uint8_t*)entry->work+0x5e4,&f.construction_flags,4);
 check_transform_factory_with_hook(disc,entry,transform_deflect_f6_hook,&f);
 memcpy((uint8_t*)entry->work+0x5e4,&f.playback_flags,4);
}

#include "registered_em27_room363_voice_fixture.inc"
#include "registered_em00_parry_voice_fixture.inc"
#include "registered_md1_lethal_core01_fixture.inc"
int main(int argc,char **argv)
{
 C(argc==2);
 gh_disc *disc;
 gh_audio_registry *registry;
 C(!gh_disc_open(argv[1],&disc)&&!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc));
 gh_sound_control control={0};
 gh_sound_scene scene={0};
 C(!gh_sound_control_from_startup(&control,disc,registry));
 C(!gh_sound_scene_from_startup(&scene,&control,registry));
 gh_heap *heap;
 C(!gh_heap_create(32*1024*1024,&heap));
 gh_dvd_jobs dvd;
 gh_dvd_jobs_init(&dvd,disc);
 gh_se_mix mix;
 gh_se_voice_engine *voices;
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE));
 C(!gh_se_voice_create(registry,(gh_audio_output *)&transport,&mix,&voices));
 C(!gh_se_voice_bind_pitch_reference(voices,disc));
 gh_boot_work work={.room=0x100};
 gh_enemy_se_banks *banks;
 gh_enemy_se_bindings bank_bind={.control=&control,.registry=registry,.disc=disc,.dvd=&dvd,
     .default_heap=heap,.room_heap=heap,.voices=voices};
 C(!gh_enemy_se_banks_from_startup(&bank_bind,&banks));
 size_t room_bytes,em_bytes;
 uint8_t *room=read_file(disc,"st1/r100.dat",&room_bytes);
 uint8_t *resource_bytes=read_file(disc,"em/em02.dat",&em_bytes);
 gh_bundle room_bundle;
 C(!gh_bundle_open(room,room_bytes,&room_bundle));
 gh_game_scene_tables tables={0};
 C(!gh_scene_actors_0012e670(&tables,&room_bundle));
 gh_room_pools pools={0};
 C(!gh_game_room_pools_initialize_002a5d80(&pools,&room_bundle,heap));
 gh_task_record32 records[4]={0};
 gh_task_manager manager={.records=records,.capacity=4,.count=4,.current_index=-1};
 gh_task_threads *threads;
 C(!gh_task_threads_create(&manager,&threads));
 loader scene_load={&scene,&room_bundle,&work,&dvd,heap,threads,0};
 int32_t slot;
 C(!gh_task_threads_start(threads,2,load,&scene_load,0,&slot));
 for(unsigned i=0;!scene_load.done&&i<16;++i)
  C(!gh_tasks_run_matching_002d52a0(&manager).status&&!gh_dvd_pump(&dvd));
 C(scene_load.done&&scene.ready&&!scene.seh.bytes&&!scene.seh.size);

 gh_bundle_entry ems;
 C(!gh_bundle_find(&room_bundle,"EMS",0,&ems));
 uint8_t save_bytes[GH_CORE_SAVE_BYTES]={0},game_state=0,stop=0;
 gh_core_save_view save={save_bytes,sizeof(save_bytes)};
 gh_game_prepare prepare={0};
 gh_room_state selected_room;
 gh_em_scene_placements placement={.stop_flag=&stop};
 int loaded;
 C(!gh_core_save_system_init(save)&&!gh_game_prepare_002a5d40(&prepare,save,0x100,&game_state)&&
   !gh_room_state_select_002bebc8(&prepare,0x100,0,&selected_room)&&
   !gh_em_scene_load_native_00294b98(&placement,&selected_room,&ems,&work,0,
       GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);

 gh_enemy_request req;
 unsigned physical=0;
 for(;physical<64;++physical){
  int spawn;
  int16_t saved;
  uint32_t frontier;
  C(!gh_enemy_request_from_room_00294ca0(&selected_room,physical,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
     &req,&spawn,&saved,&frontier));
  if(spawn&&req.entry_number==20)break;
 }
 C(physical<64&&req.object_kind==0x202&&req.dependency_kind==0x200);
 fprintf(stdout,"EMS physical row %u, stamp %u, appearance %u, dependency %03X\n",
     physical,req.entry_number,req.appearance,req.dependency_kind);
 int32_t bank,resolved;
 C(!gh_enemy_se_request_002cb278(banks,&work,req.dependency_kind,&bank)&&bank>=1);
 int ready=0;
 for(unsigned n=0;n<16&&!ready;++n){
  C(!gh_dvd_pump(&dvd)&&!gh_enemy_se_banks_update_002cf440(banks));
  C(!gh_enemy_se_ready_002cb778(banks,bank,&ready));
 }
 C(ready&&!gh_enemy_se_resolve_002cb418(banks,req.dependency_kind,&resolved)&&resolved==bank);
 check_program(registry,(int16_t)bank,0x0a,9,11025,12628);
 check_program(registry,(int16_t)bank,0x0b,10,11025,9772);
 check_program(registry,(int16_t)bank,0x10,12,11025,24780);

 gh_game_title_player enemy={0};
 int original;
 C(!gh_enemy202_allocate_003130e0(&enemy,heap,&work,&original)&&original);
 memcpy(enemy.view.bytes+0x2fe,&(uint16_t){0x202},2);
 uint32_t dep=req.dependency_kind;
 memcpy(enemy.view.bytes+0x564,&dep,4);
 memcpy(enemy.view.bytes+0x640,&(uint16_t){req.entry_number},2);
 gh_object_view resource={.bytes=resource_bytes,.kind=0x202,.size=em_bytes,
      .file_extent=em_bytes,.file_extent_known=1};
 gh_enemy_model model={0};
 uint32_t fog=0;
 C(!gh_enemy_model_initialize_00208268(&model,&enemy.view,&resource,&work,&pools,heap,&fog,
    GH_STATIC_BINARY32_REFERENCE,&original)&&original);
 store(enemy.view.bytes+0x5a8,1);
 gh_game_mt random;
 gh_game_mt_seed_0030f2b0(&random,1);
 gh_game_mt expected=random;
 gh_actor_attached_sound source={0};
 gh_actor_attached_sound_bindings binding={voices,&control,&scene,&work,&random};
 C(!gh_actor_attached_sound_bind(&source,&binding));
 C(!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
 float anchor[4];
 memcpy(anchor,enemy.view.alias_f0,sizeof(anchor));
 float listener[4]={anchor[0]-3,anchor[1]+1.3f,anchor[2],1};
 float matrix[16]={1,0,0,0,0,1,0,0,0,0,1,0,-listener[0],-listener[1],-listener[2],1};
 memcpy(control.listener_position_c0,listener,sizeof(listener));
 memcpy(control.listener_matrix_d0,matrix,sizeof(matrix));
 control.listener_mode110=1;
 const int16_t em00_programs[]={0x0a,0x0b,0x10};
 const unsigned em00_slots[]={9,10,12};
 const size_t em00_frames[]={12628,9772,24780};
 for(unsigned i=0;i<3;++i){
  gh_motion_sound_request request={.model=&model.model,.actor=&enemy.view,.bank=1,.program=em00_programs[i]};
  uint32_t handle=0,frontier=0,duplicate=99;
  C(!gh_actor_attached_sound_motion(&source,&request,&handle,&frontier)&&!frontier&&handle);
  C(!memcmp(&random,&expected,sizeof(random))); /* No MT variation in either row. */
  C(!gh_actor_attached_sound_motion(&source,&request,&duplicate,&frontier)&&!frontier&&!duplicate);
  C(!gh_se_voice_attached_reservations(voices)&&model.model.sound_borrowers==i+1);
  gh_voice_status status=gh_se_voice_update(voices);
  if(status)fprintf(stderr,"voice update %u frontier %08x\n",status,gh_se_voice_frontier(voices));
  C(!status);
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&
    info.position_mode==2&&info.distance==3&&info.pitch_q12&&info.sample_slot==em00_slots[i]&&
    info.channel>=45&&info.channel<=47&&info.adsr2==0x5fcb);
  C(submissions==i+1&&submitted[i].frames>em00_frames[i]);
  C(info.left_q14||info.right_q14);
  fprintf(stdout,"EM00 cue %02X slot %u pitch %u channel %u PCM %zu\n",request.program,
      info.sample_slot,info.pitch_q12,info.channel,submitted[i].frames);
 }
 C(!gh_actor_attached_sound_abort(&source)&&submissions==3&&stops==3);

 /* Actual tick8768 stamp31 resolves logical bank1/local10 to EM00 bank8.
  * This is audio frontier coverage, not acceptance of the HP0 player route. */
 size_t grab_ses_size;uint8_t *grab_ses=read_file(disc,"se/em00.ses",&grab_ses_size);
 gh_sound_span unused_view;
 C(gh_audio_bank_views(registry,8,&unused_view,&unused_view,&unused_view,&unused_view)==GH_AUDIO_NOT_FOUND);
 gh_audio_token grab_token;
 C(!gh_audio_commit_se(registry,8,grab_ses,grab_ses_size,&grab_token)&&gh_audio_token_complete(registry,grab_token));
 check_original_ses_row(registry,grab_ses,grab_ses_size,8,0x10);
 gh_sound_span grab_sample,grab_tail,grab_programs,grab_sys,grab_bytes,grab_afd;
 C(!gh_audio_sample_at(registry,8,12,&grab_sample,&grab_tail)&&grab_sample.size==16&&
   word(grab_sample.data)==0x131a0&&word(grab_sample.data+4)==11025&&
   word(grab_sample.data+8)==0x5fcb80ff&&!word(grab_sample.data+12));
 C(!gh_audio_bank_views(registry,8,&grab_programs,&grab_sys,&grab_bytes,&grab_afd));
 const size_t grab_row_offset=word(grab_programs.data+4)+0x10u*48;
 C(grab_row_offset+48<=grab_programs.size);
 uint8_t *grab_row=(uint8_t *)grab_programs.data+grab_row_offset,grab_original_row[48];
 memcpy(grab_original_row,grab_row,48);
 const gh_title_player_view grab_original_view=enemy.view,grab_original_root=model.model.root;
 uint8_t *grab_actor=enemy.view.bytes,*grab_saved_actor=malloc(enemy.view.size);
 C(grab_saved_actor);memcpy(grab_saved_actor,grab_actor,enemy.view.size);
 for(unsigned trial=0;trial<18;++trial){
  work.room=0x100;enemy.view=grab_original_view;model.model.root=grab_original_root;
  memcpy(grab_actor,grab_saved_actor,enemy.view.size);
  memcpy(grab_actor+0x2fe,&(uint16_t){0x202},2);memcpy(grab_actor+0x564,&(uint32_t){0x200},4);
  memcpy(grab_actor+0x640,&(uint16_t){31},2);grab_actor[0x1650]=0;
  memcpy(grab_actor+0x16c4,&(uint32_t){0},4);memcpy(grab_actor+0x2f4,&(uint32_t){0x00016c00},4);
  memcpy(grab_actor+0x16d4,&(uint32_t){0x08000000},4);
  if(trial==4)work.room=0x105;
  if(trial==5)memcpy(grab_actor+0x640,&(uint16_t){30},2);
  if(trial==6)memcpy(grab_actor+0x564,&(uint32_t){0x202},4);
  if(trial==7)grab_actor[0x1650]=1;
  if(trial==8)memcpy(grab_actor+0x16c4,&(uint32_t){6},4);
  if(trial==9)memcpy(grab_actor+0x2f4,&(uint32_t){0x00016b00},4);
  if(trial==10)grab_actor[0x2f6]=0;
  if(trial==11)grab_actor[0x2f7]=1;
  if(trial==12)memcpy(grab_actor+0x16d4,&(uint32_t){0x08000001},4);
  if(trial==13)memcpy(grab_actor+0x2fe,&(uint16_t){0x201},2);
  if(trial==14)model.model.root.original_vtable214=0x41d220;
  if(trial==15)model.model.root.size=enemy.view.size=0x16d7;
  if(trial==2)memcpy((uint8_t *)grab_sample.data,&(uint32_t){0x131b0},4);
  if(trial==3||trial==16)grab_row[10]=1;
  if(trial==17)grab_row[12]=1;
  C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
  gh_motion_sound_request cue={.model=&model.model,.actor=&enemy.view,.bank=8,.program=0x10};
  uint32_t handle=0,frontier=0;const unsigned before=submissions;expected=random;
  gh_actor_motion_status status=registry_motion(&source,&cue,&handle,&frontier);
  if(trial>=4){
   if(status!=GH_ACTOR_MOTION_UNSUPPORTED||handle||frontier!=0x2cbf78)
    fprintf(stderr,"stamp31 trial%u status%u handle%u frontier%08X\n",trial,(unsigned)status,handle,frontier);
   C(status==GH_ACTOR_MOTION_UNSUPPORTED&&!handle&&frontier==0x2cbf78&&submissions==before);
  }else{
   if(trial==2){
    C(status==GH_ACTOR_MOTION_UNSUPPORTED&&!handle&&frontier==0x35fc&&submissions==before);
    memcpy((uint8_t *)grab_sample.data,&(uint32_t){0x131a0},4);
    C(!registry_motion(&source,&cue,&handle,&frontier)&&handle&&!frontier);
   }else if(trial==3){
    C(status==GH_ACTOR_MOTION_UNSUPPORTED&&!handle&&frontier==0x2cbf78&&submissions==before);
    memcpy(grab_row,grab_original_row,48);
    C(!gh_actor_attached_sound_abort(&source)&&!model.model.sound_borrowers);
    C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
    C(!registry_motion(&source,&cue,&handle,&frontier)&&handle&&!frontier);
   }else C(!status&&handle&&!frontier);
   uint32_t duplicate=99;
   C(!registry_motion(&source,&cue,&duplicate,&frontier)&&!duplicate&&!frontier);
   if(trial==1){
    control.listener_mode110=2;
    C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x2cf058&&submissions==before);
    control.listener_mode110=1;
   }
   C(!gh_se_voice_update(voices));gh_se_voice_info info;
   C(!gh_se_voice_query(voices,handle,&info)&&info.bank==8&&info.program==0x10&&
     !info.pending&&info.native_voice&&info.position_mode==2&&info.sample_slot==12&&info.rate==11025&&
     info.adsr2==0x5fcb&&submissions==before+1&&submitted[before].frames>24780&&submitted[before].channels==1);
   printf("R100 stamp31 local10 bank8 sample12 raw24780 PCM%zu hash%016llX pitch%u\n",
     submitted[before].frames,(unsigned long long)submitted[before].hash,info.pitch_q12);
  }
  memcpy(grab_row,grab_original_row,48);
  C(!memcmp(&random,&expected,sizeof(random)));
  C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
 }
 enemy.view=grab_original_view;model.model.root=grab_original_root;
 memcpy(grab_actor,grab_saved_actor,enemy.view.size);work.room=0x100;
 check_original_ses_row(registry,grab_ses,grab_ses_size,8,0x10);
 C(!gh_audio_release_bank(registry,8));
 free(grab_saved_actor);free(grab_ses);
 puts("PASS actual stamp31 EM00 local10 original SES/PCM, no game MT, duplicate, listener/sample/descriptor retry and 14 identity/descriptor exclusions");

 /* Original Devil234D30 uses fixed EM20 row1D90/SEQ127300, even at rank5.
  * The sole frame15 CORE82 record has no SEQ or descriptor variation. */
 size_t devil_data_size,devil_core_size;
 uint8_t *devil_data=read_file(disc,"em/em20.dat",&devil_data_size),
   *devil_core=read_file(disc,"se/core.ses",&devil_core_size);
 C(devil_data_size==1240192&&word(devil_data+0x1d90)==0x124ec0&&word(devil_data+0x1d94)==0x127300&&
   !memcmp(devil_data+0x127300,"SEQ\0",4)&&word(devil_data+0x12730c)==0x00010020&&
   !memcmp(devil_data+0x127320,(uint8_t[]){15,0,0x82,0,0,0,0,0,0,0,0,0},12)&&
   !devil_data[0x127316]&&!devil_data[0x127317]&&devil_data[0x12731c]==1);
 gh_game_title_player devil_actor={0};gh_enemy_model devil_model={0};
 C(!gh_enemy202_allocate_003130e0(&devil_actor,heap,&work,&original)&&original);
 uint8_t *da=devil_actor.view.bytes;
 memcpy(da+0x2fe,&(uint16_t){0x220},2);memcpy(da+0x564,&(uint32_t){0x220},4);
 gh_object_view devil_resource={.bytes=devil_data,.kind=0x220,.size=devil_data_size,
   .file_extent=devil_data_size,.file_extent_known=1};
 C(!gh_enemy_model_initialize_00208268(&devil_model,&devil_actor.view,&devil_resource,&work,&pools,heap,&fog,
   GH_STATIC_BINARY32_REFERENCE,&original)&&original);
 memcpy(devil_actor.view.alias_f0,anchor,sizeof(anchor));store(da+0x5a8,1);
 check_original_ses_row(registry,devil_core,devil_core_size,0,0x82);
 gh_sound_span devil_sample,devil_tail,devil_programs,devil_sys,devil_samples,devil_afd;
 C(!gh_audio_sample_at(registry,0,85,&devil_sample,&devil_tail)&&devil_sample.size==16&&
   word(devil_sample.data)==0xa3bc0&&word(devil_sample.data+4)==16000&&
   word(devil_sample.data+8)==0x5fc080ff&&!word(devil_sample.data+12));
 gh_adpcm_pcm devil_pcm={0};
 C(!gh_audio_decode_ps_adpcm(devil_tail.data,devil_tail.size,&devil_pcm)&&devil_pcm.frames);
 const size_t devil_raw_frames=devil_pcm.frames;gh_audio_pcm_release(&devil_pcm);
 C(!gh_audio_bank_views(registry,0,&devil_programs,&devil_sys,&devil_samples,&devil_afd));
 const size_t devil_row_offset=word(devil_programs.data+4)+0x82u*48;
 C(devil_row_offset+48<=devil_programs.size);
 uint8_t *devil_row=(uint8_t *)devil_programs.data+devil_row_offset,devil_saved_row[48];
 memcpy(devil_saved_row,devil_row,48);
 const gh_title_player_view devil_view=devil_actor.view,devil_root=devil_model.model.root;
 for(unsigned trial=0;trial<20;++trial){
  work.room=0x100;devil_actor.view=devil_view;devil_model.model.root=devil_root;
  memcpy(da+0x2fe,&(uint16_t){0x220},2);memcpy(da+0x564,&(uint32_t){0x220},4);
  memcpy(da+0x640,&(uint16_t){0xff},2);memcpy(da+0x1644,&(uint32_t){0x400000},4);
  da[0x1650]=0;da[0x1651]=0xff;memcpy(da+0x16c4,&(uint32_t){0},4);
  memcpy(da+0x2f4,&(uint32_t){0x00014b00},4);
  if(trial==4)work.room=0x200;
  if(trial==5)memcpy(da+0x2fe,&(uint16_t){0x202},2);
  if(trial==6)memcpy(da+0x564,&(uint32_t){0x200},4);
  if(trial==7)memcpy(da+0x640,&(uint16_t){0xfe},2);
  if(trial==8)da[0x1650]=1;
  if(trial==9)memcpy(da+0x16c4,&(uint32_t){6},4);
  if(trial==10)memcpy(da+0x2f4,&(uint32_t){0x00011500},4);
  if(trial==11)da[0x2f6]=0;
  if(trial==12)da[0x2f6]=2;
  if(trial==13)da[0x2f7]=1;
  if(trial==14)memcpy(da+0x1644,&(uint32_t){0},4);
  if(trial==15)da[0x1651]=0;
  if(trial==16)devil_model.model.root.original_vtable214=0x41d220;
  if(trial==17)devil_actor.view.size=devil_model.model.root.size=0x16c7;
  if(trial==2)memcpy((uint8_t *)devil_sample.data,&(uint32_t){0xa3bd0},4);
  if(trial==3||trial==18)devil_row[10]=1;
  if(trial==19)devil_row[12]=1;
  C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
  gh_motion_sound_request cue={.model=&devil_model.model,.actor=&devil_actor.view,.bank=0,.program=0x82};
  uint32_t handle=0,frontier=0;const unsigned before=submissions;expected=random;
  gh_actor_motion_status status=gh_actor_attached_sound_motion(&source,&cue,&handle,&frontier);
  if(trial==2||trial==3)
   fprintf(stdout,"Devil CORE82 retry trial%u status%u handle%u frontier%08X submissions%u/%u\n",
     trial,(unsigned)status,handle,frontier,submissions,before);
  if(trial>=4){
   if(status||!handle||frontier)
    fprintf(stderr,"Devil CORE82 trial%u status%u handle%u frontier%08X\n",trial,(unsigned)status,handle,frontier);
   /* Generic PS-ADPCM may be queued, but an unapproved spatial owner must
    * fail attached update before any PCM is submitted to the transport. */
   C(!status&&handle&&!frontier&&submissions==before);
   C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x2cf058&&submissions==before);
  }else{
   if(trial==2){
    C(status==GH_ACTOR_MOTION_UNSUPPORTED&&!handle&&frontier==0x35fc&&submissions==before);
    memcpy((uint8_t *)devil_sample.data,&(uint32_t){0xa3bc0},4);
    C(!gh_actor_attached_sound_motion(&source,&cue,&handle,&frontier)&&handle&&!frontier);
   }else if(trial==3){
    C(!status&&handle&&!frontier&&submissions==before);
    C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x2cf058&&submissions==before);
    memcpy(devil_row,devil_saved_row,48);
    C(!gh_actor_attached_sound_abort(&source)&&!devil_model.model.sound_borrowers);
    C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
    C(!gh_actor_attached_sound_motion(&source,&cue,&handle,&frontier)&&handle&&!frontier);
   }else C(!status&&handle&&!frontier);
   /* CORE82 age byte22 is zero: original repeated requests are not suppressed. */
   uint32_t second=0;
   C(!gh_actor_attached_sound_motion(&source,&cue,&second,&frontier)&&second&&second!=handle&&!frontier);
   if(trial==1){
    control.listener_mode110=2;
    C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x2cf058&&submissions==before);
    control.listener_mode110=1;
   }
   C(!gh_se_voice_update(voices));gh_se_voice_info info;
   C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&info.bank==0&&
     info.program==0x82&&info.sample_slot==85&&info.rate==16000&&info.adsr2==0x5fc0&&
     submissions==before+2&&submitted[before].frames>devil_raw_frames&&submitted[before].channels==1);
   printf("R100 Devil4B CORE82 sample85 raw%zu PCM%zu hash%016llX pitch%u\n",devil_raw_frames,
      submitted[before].frames,(unsigned long long)submitted[before].hash,info.pitch_q12);
  }
  memcpy(devil_row,devil_saved_row,48);
  C(!memcmp(&random,&expected,sizeof(random)));
  C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!devil_model.model.sound_borrowers);
 }
 /* State50 has no direct sound call: the actual EM20 row1D98 SEQ129D40
  * uses generic mode-zero CORE0C/1D and the existing local4 variation. */
 devil_actor.view=devil_view;devil_model.model.root=devil_root;work.room=0x100;
 memcpy(da+0x2fe,&(uint16_t){0x220},2);memcpy(da+0x564,&(uint32_t){0x220},4);
 memcpy(da+0x640,&(uint16_t){0xff},2);memcpy(da+0x1644,&(uint32_t){0x400000},4);
 da[0x1650]=0;da[0x1651]=0xff;memcpy(da+0x16c4,&(uint32_t){0},4);
 memcpy(da+0x2f4,&(uint32_t){0x00015000},4);
 C(word(devil_data+0x1d98)==0x127340&&word(devil_data+0x1d9c)==0x129d40&&
   !memcmp(devil_data+0x127340,"mtb3",4)&&!memcmp(devil_data+0x129d40,"SEQ\0",4)&&
   word(devil_data+0x129d4c)==0x00030020&&
   !memcmp(devil_data+0x129d60,(uint8_t[]){2,0,12,0,0,0,0,0,0,0,0,0,
       22,0,4,0,0,0,0,0,1,0,0,0,33,0,29,0,0,0,0,0,0,0,0,0},36)&&
   !devil_data[0x129d56]&&!devil_data[0x129d57]);
 int32_t devil_bank;ready=0;
 C(!gh_enemy_se_request_002cb278(banks,&work,0x220,&devil_bank)&&devil_bank>=4);
 for(unsigned n=0;n<16&&!ready;++n){
  C(!gh_dvd_pump(&dvd)&&!gh_enemy_se_banks_update_002cf440(banks));
  C(!gh_enemy_se_ready_002cb778(banks,devil_bank,&ready));
 }
 C(ready);size_t devil_ses_size;uint8_t *devil_ses=read_file(disc,"se/em20.ses",&devil_ses_size);
 for(unsigned trial=0;trial<5;++trial){
  const int local=trial>=2;const int16_t requested=local?4:trial?0x1d:0x0c;
  int16_t selected=requested;expected=random;
  if(local){
   const unsigned variant=trial-2;uint32_t roll;
   for(unsigned seed=1;;++seed){gh_game_mt_seed_0030f2b0(&random,seed);expected=random;
    C(!gh_game_mt_next_0030f348(&expected,&roll));if(roll%3==variant)break;}
   selected=(int16_t)(4+variant);
  }
  check_original_ses_row(registry,local?devil_ses:devil_core,local?devil_ses_size:devil_core_size,
    local?(int16_t)devil_bank:0,selected);
  C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
  gh_motion_sound_request cue={.model=&devil_model.model,.actor=&devil_actor.view,
    .bank=(int16_t)(local?1:0),.program=requested};
  uint32_t handle=0,frontier=0;const unsigned before=submissions;
  C(!gh_actor_attached_sound_motion(&source,&cue,&handle,&frontier)&&handle&&!frontier);
  C(!gh_se_voice_update(voices));gh_se_voice_info info;
  C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&
    info.bank==(local?devil_bank:0)&&info.program==selected&&info.sample_slot==(unsigned)(local?selected-1:trial?22:6)&&
    info.rate==(local?11025u:trial?16000u:22050u)&&info.adsr2==0x5fc0&&
    info.position_mode==(unsigned)(local?2:0)&&submissions==before+1&&!memcmp(&random,&expected,sizeof(random)));
  printf("Devil50 request%02X selected%02X mode%u PCM%zu\n",requested,selected,info.position_mode,submitted[before].frames);
  C(!gh_actor_attached_sound_abort(&source)&&!devil_model.model.sound_borrowers&&stops==submissions);
 }
 free(devil_ses);
 puts("PASS existing Devil50 generic CORE0C/1D and original local4/5/6 SES/PCM, one original variation MT only");
 wave_audio_fixture wave_fixture={disc,registry,voices,&source,&binding,&tables,&work,&random};
 check_r100_wave_voice(&wave_fixture,&devil_actor,&devil_model,0x220,0xff);
 C(!gh_enemy_model_release_prefix(&devil_model)&&!gh_game_title_player_release(&devil_actor));
 free(devil_data);
 puts("PASS actual EM20 fixed4B opening CORE82 original SES/PCM, zero gameMT, no-age duplicate semantics, 16 identity/descriptor exclusions and three retry paths");
 /* Existing R200 EM1A CORE82 owner remains accepted with its actual MD/TM3. */
 size_t r200_core_asset_size;uint8_t *r200_core_asset=read_file(disc,"em/em01.dat",&r200_core_asset_size);
 gh_game_title_player r200_core_actor={0};gh_enemy_model r200_core_model={0};work.room=0x200;
 C(!gh_enemy202_allocate_003130e0(&r200_core_actor,heap,&work,&original)&&original);
 memcpy(r200_core_actor.view.bytes+0x2fe,&(uint16_t){0x201},2);
 memcpy(r200_core_actor.view.bytes+0x564,&(uint32_t){0x21a},4);
 gh_object_view r200_core_resource={.bytes=r200_core_asset,.kind=0x201,.size=r200_core_asset_size,
   .file_extent=r200_core_asset_size,.file_extent_known=1};
 C(!gh_enemy_model_initialize_00208268(&r200_core_model,&r200_core_actor.view,&r200_core_resource,
   &work,&pools,heap,&fog,GH_STATIC_BINARY32_REFERENCE,&original)&&original);
 memcpy(r200_core_actor.view.bytes+0x2f4,&(uint32_t){0x00011500},4);
 memcpy(r200_core_actor.view.alias_f0,anchor,sizeof(anchor));store(r200_core_actor.view.bytes+0x5a8,1);
 C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
 gh_motion_sound_request r200_core_cue={.model=&r200_core_model.model,.actor=&r200_core_actor.view,.bank=0,.program=0x82};
 uint32_t r200_core_handle=0,r200_core_frontier=0;const unsigned before_r200_core=submissions;expected=random;
 C(!gh_actor_attached_sound_motion(&source,&r200_core_cue,&r200_core_handle,&r200_core_frontier)&&r200_core_handle&&!r200_core_frontier);
 C(!gh_se_voice_update(voices)&&submissions==before_r200_core+1&&!memcmp(&random,&expected,sizeof(random)));
 C(!gh_actor_attached_sound_abort(&source)&&!r200_core_model.model.sound_borrowers&&stops==submissions);
 C(!gh_enemy_model_release_prefix(&r200_core_model)&&!gh_game_title_player_release(&r200_core_actor));
 free(r200_core_asset);free(devil_core);work.room=0x100;
 puts("PASS original R200 EM1A CORE82 typed owner and real EM01 model/CORE PCM preserved");

 const size_t attack_frames[]={4312,3388,5684,9044};
 for(int16_t program=4;program<=6;program+=2){
  for(unsigned variant=0;variant<2;++variant){
   const int16_t actual=(int16_t)(program+variant);
   check_program(registry,(int16_t)bank,actual,actual-1,11025,attack_frames[actual-4]);
   gh_game_mt_seed_0030f2b0(&random,variant?1:2);
   expected=random;
   uint32_t roll;
   C(!gh_game_mt_next_0030f348(&expected,&roll)&&(roll&1u)==variant);
   C(!gh_actor_attached_sound_bind(&source,&binding));
   C(!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
   gh_motion_sound_request attack={.model=&model.model,.actor=&enemy.view,.bank=1,.program=program};
   uint32_t handle=0,frontier=0;
   C(!gh_actor_attached_sound_motion(&source,&attack,&handle,&frontier)&&handle&&!frontier);
   C(!memcmp(&random,&expected,sizeof(random)));
   const unsigned before=submissions;
   if(actual==6){
    control.listener_mode110=2;
    C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x2cf058);
    gh_se_attached_failure failure;
    gh_se_voice_last_attached_failure(voices,&failure);
    C(failure.during_update&&failure.frontier==0x2cf058&&failure.actor_kind==0x202&&
      failure.actor_dependency==0x200&&failure.bank==bank&&failure.program==actual&&
      failure.position_mode==2&&failure.status==GH_VOICE_UNSUPPORTED&&submissions==before);
    C(failure.actor_state_known&&failure.actor_state==(uint16_t)(enemy.view.bytes[0x2f4]|
      (unsigned)enemy.view.bytes[0x2f5]<<8)&&failure.actor_phase==enemy.view.bytes[0x2f6]&&
      failure.actor_variant==enemy.view.bytes[0x2f7]);
    control.listener_mode110=1;
   }
   C(!gh_se_voice_update(voices));
   gh_se_voice_info info;
   C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&
     info.bank==bank&&info.program==actual&&info.sample_slot==(uint32_t)(actual-1)&&info.position_mode==2&&
     info.rate==11025&&info.adsr2==0x5fcb&&info.channel>=42&&info.channel<=44);
   C(submissions==before+1&&submitted[before].frames);
   C(!gh_actor_attached_sound_abort(&source)&&stops==submissions);
  }
 }

 /* Actual row138's rank5 SEQ uses explicit local5 without a variation draw. */
 C(em_bytes>0x198ae8&&word(resource_bytes+0x140)==0x198ac0&&
   !memcmp(resource_bytes+0x198ac0,"SEQ\0",4));
 const uint8_t *combo_sequence=resource_bytes+0x198ac0;
 uint16_t sound_offset,sound_count;
 memcpy(&sound_offset,combo_sequence+12,2);memcpy(&sound_count,combo_sequence+14,2);
 unsigned fixed_fives=0;
 for(unsigned i=0;i<sound_count;++i){
  C((size_t)0x198ac0+sound_offset+(i+1u)*12<=em_bytes);
  const uint8_t *record=combo_sequence+sound_offset+i*12;
  uint16_t program,variations;memcpy(&program,record+2,2);memcpy(&variations,record+4,2);
  if(program==5&&record[8]==1){C(!variations);++fixed_fives;}
 }
 C(fixed_fives==4);check_program(registry,(int16_t)bank,5,4,11025,3388);
 uint8_t *actor=enemy.view.bytes;
 const uint32_t previous_state=word(actor+0x2f4),previous_home=word(actor+0x16c4),
   previous_flags=word(actor+0x16d4);
 uint16_t previous_stamp;memcpy(&previous_stamp,actor+0x640,2);
 const uint8_t previous_appearance=actor[0x1650];
 const size_t previous_root_size=model.model.root.size;
 const struct {int16_t room;uint16_t stamp;uint8_t appearance;uint32_t home,state,flags;int short_view;} fixed5_cases[]={
  {0x100,10,5,6,0x00011600,0x08000400,0},
  {0x101,10,5,6,0x00011600,0x08000400,0},
  {0x100,9,5,6,0x00011600,0x08000400,0},
  {0x100,10,4,6,0x00011600,0x08000400,0},
  {0x100,10,5,5,0x00011600,0x08000400,0},
  {0x100,10,5,6,0x00001600,0x08000400,0},
  {0x100,10,5,6,0x01011600,0x08000400,0},
  {0x100,10,5,6,0x00011600,0x08000000,0},
  {0x100,10,5,6,0x00011600,0x08000400,1}
 };
 for(unsigned trial=0;trial<sizeof(fixed5_cases)/sizeof(fixed5_cases[0]);++trial){
  work.room=fixed5_cases[trial].room;
  memcpy(actor+0x640,&fixed5_cases[trial].stamp,2);actor[0x1650]=fixed5_cases[trial].appearance;
  memcpy(actor+0x16c4,&fixed5_cases[trial].home,4);
  memcpy(actor+0x2f4,&fixed5_cases[trial].state,4);
  memcpy(actor+0x16d4,&fixed5_cases[trial].flags,4);
  C(!gh_actor_attached_sound_bind(&source,&binding)&&
    !gh_actor_attached_sound_bind_scene_tables(&source,&tables));
  model.model.root.size=fixed5_cases[trial].short_view?0x16d7:previous_root_size;
  gh_motion_sound_request fixed5={.model=&model.model,.actor=&enemy.view,.bank=1,.program=5};
  uint32_t handle=0,frontier=0;
  const unsigned before=submissions;expected=random;
  gh_actor_motion_status status=gh_actor_attached_sound_motion(&source,&fixed5,&handle,&frontier);
  if(trial){
   const gh_actor_motion_status expected_status=fixed5_cases[trial].short_view?
     GH_ACTOR_MOTION_ARGUMENT:GH_ACTOR_MOTION_UNSUPPORTED;
   const uint32_t expected_frontier=fixed5_cases[trial].short_view?0:0x2cbf78;
   if(status!=expected_status||handle||frontier!=expected_frontier||submissions!=before)
    fprintf(stderr,"fixed5 trial=%u root_size=%zu status=%d handle=%u frontier=%08X submissions=%u/%u\n",
      trial,model.model.root.size,status,handle,frontier,submissions,before);
   C(status==expected_status&&!handle&&frontier==expected_frontier&&submissions==before);
  }else{
   C(!status&&handle&&!frontier);
   uint32_t duplicate=99;
   C(!gh_actor_attached_sound_motion(&source,&fixed5,&duplicate,&frontier)&&!duplicate&&!frontier);
   C(!gh_se_voice_attached_reservations(voices)&&model.model.sound_borrowers==1);
   C(!gh_se_voice_update(voices));
   gh_se_voice_info info;
   C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&
     info.bank==bank&&info.program==5&&info.sample_slot==4&&info.rate==11025&&
     info.adsr2==0x5fcb&&info.position_mode==2&&info.channel>=42&&info.channel<=44);
   C(submissions==before+1&&submitted[before].frames>3388);
  }
  C(!memcmp(&random,&expected,sizeof(random)));
  C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
 }
 /* Once admitted, the same saved direct5 request survives the original
  * state/active-bit transition before its pitch-dependent PCM preparation.
  * A new request in that later state must still fail its live-origin check. */
 const uint32_t deferred_states[]={0x00011600,0x00011500,0x00010000};
 for(unsigned trial=0;trial<sizeof(deferred_states)/sizeof(deferred_states[0]);++trial){
  model.model.root.size=previous_root_size;
  work.room=0x100;memcpy(actor+0x640,&(uint16_t){10},2);actor[0x1650]=5;
  memcpy(actor+0x16c4,&(uint32_t){6},4);
  memcpy(actor+0x2f4,&(uint32_t){0x00011600},4);
  memcpy(actor+0x16d4,&(uint32_t){0x08000400},4);
  C(!gh_actor_attached_sound_bind(&source,&binding)&&
    !gh_actor_attached_sound_bind_scene_tables(&source,&tables));
  gh_motion_sound_request admitted={.model=&model.model,.actor=&enemy.view,.bank=1,.program=5};
  uint32_t handle=0,frontier=0;
  const unsigned before=submissions;expected=random;
  C(!gh_actor_attached_sound_motion(&source,&admitted,&handle,&frontier)&&handle&&!frontier);
  gh_se_voice_info pending;
  C(!gh_se_voice_query(voices,handle,&pending)&&pending.pending&&!pending.native_voice&&
    pending.bank==bank&&pending.program==5&&pending.sample_slot==4&&!pending.pitch_q12);
  memcpy(actor+0x2f4,deferred_states+trial,4);
  memcpy(actor+0x16d4,&(uint32_t){0x08000000},4);
  gh_motion_sound_request fresh=admitted;
  uint32_t rejected=99;
  C(gh_actor_attached_sound_motion(&source,&fresh,&rejected,&frontier)==GH_ACTOR_MOTION_UNSUPPORTED&&
    !rejected&&frontier==0x2cbf78&&submissions==before);
  gh_sound_span sample,tail;
  C(!gh_audio_sample_at(registry,(int16_t)bank,4,&sample,&tail)&&sample.size==16);
  const uint32_t sample_offset=word(sample.data);
  if(trial==2){
   /* The cache authenticates an origin, never a replacement sample. */
   memcpy((uint8_t *)sample.data,&(uint32_t){sample_offset+16},4);
   C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x35fc&&
     submissions==before);
   memcpy((uint8_t *)sample.data,&sample_offset,4);
  }
  C(!gh_se_voice_update(voices));
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&
    info.bank==bank&&info.program==5&&info.sample_slot==4&&info.rate==11025&&
    info.adsr2==0x5fcb&&info.position_mode==2&&info.channel>=42&&info.channel<=44);
  C(submissions==before+1&&submitted[before].frames>3388&&!memcmp(&random,&expected,sizeof(random)));
  C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
 }
 model.model.root.size=previous_root_size;
 work.room=0x100;memcpy(actor+0x640,&previous_stamp,2);actor[0x1650]=previous_appearance;
 memcpy(actor+0x2f4,&previous_state,4);memcpy(actor+0x16c4,&previous_home,4);
 memcpy(actor+0x16d4,&previous_flags,4);
 puts("PASS actual R100 stamp10 SEQ198AC0 explicit local5: fixed SES/sample, unchanged MT, duplicate/PCM/abort, eight identity and bounds exclusions");
 puts("PASS admitted direct5 origin survives deferred state/active transitions; fresh requests and replacement samples remain rejected");

 /* The lethal stamp10 chain is authenticated against the actual EM00 SES
  * and EM02 sequences, including CORE's two external stereo cues. */
 const uint32_t lethal_hp=word(actor+0x548),lethal_damage=word(actor+0x17b4),
   lethal_flags=word(actor+0x16d0);
 const struct {int16_t bank,program;unsigned slot,rate,offset,adsr,frames;uint32_t words[11];} lethal_rows[]={
  {0,0x2b,32,22050,0xbddd0,0x5fc080ff,47908,
   {0x020e0020,0x266,0x00210000,0x00780078,0x005a0040,0x01000100,0x00ff0000,0x00060004,0,0xffff,0}},
  {1,0x0c,11,11025,0xd0e0,0x5fcb80ff,20860,
   {0x012e000b,0x255,0x00200000,0x00690069,0x005a0040,0x0064ff9c,0x00020000,0x00010045,0x400,0xffff,0}},
  {0,0x2e,0,18000,0x40b70,0x5fc080ff,0,
   {0x01300000,0x264,0x00220000,0x007f007f,0x005a0040,0,0,0x00060004,0,10,0}},
  {0,7,0,18000,0x40b70,0x5fc080ff,0,
   {0x01310000,0x270,0x00220000,0x007f007f,0x005a0040,0,0,0x00060004,0,20,0}},
  {0,0xb4,108,16000,0xe6d0,0x5fc080ff,14196,
   {0x0420006c,0x25a,0x00200000,0x00640064,0x005a0040,0x0080ff80,0x00010000,0x00060005,0x301,0xffff,0}},
  {1,8,7,11025,0x7b40,0x5fcb80ff,18564,
   {0x012e0007,0x25f,0x00200000,0x00780078,0x005a0040,0x0064ff38,0,0x00010145,0x400,0xffff,0}},
  {1,9,8,11025,0xa4c0,0x5fcb80ff,19740,
   {0x012e0008,0x25f,0x00200000,0x00780078,0x005a0040,0x0064ff38,0,0x00010045,0x400,0xffff,0}}
 };
 for(unsigned i=0;i<sizeof(lethal_rows)/sizeof(lethal_rows[0]);++i){
  const int16_t actual_bank=lethal_rows[i].bank?(int16_t)bank:0;
  uint8_t row[48];gh_sound_span sample,tail;
  C(!gh_audio_get_program(registry,actual_bank,lethal_rows[i].program,0,row)&&
    word(row)==((uint32_t)(uint16_t)lethal_rows[i].program<<16|(uint16_t)actual_bank));
  for(unsigned j=0;j<11;++j)C(word(row+4+j*4)==lethal_rows[i].words[j]);
  C(!gh_audio_sample_at(registry,actual_bank,(int16_t)lethal_rows[i].slot,&sample,&tail)&&sample.size==16&&
    word(sample.data)==lethal_rows[i].offset&&word(sample.data+4)==lethal_rows[i].rate&&
    word(sample.data+8)==lethal_rows[i].adsr&&!word(sample.data+12));
  if(lethal_rows[i].frames){
   gh_adpcm_pcm pcm={0};C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&pcm)&&pcm.frames==lethal_rows[i].frames);
   gh_audio_pcm_release(&pcm);
  }
 }
 const struct {uint32_t row,sequence;uint16_t program,frame,count;} lethal_sequences[]={
  {0x560,0x253b00,0xb4,1,2},{0x568,0x255240,0xb4,1,1},
  {0x578,0x257080,7,1,1},{0x584,0x257d40,0xb4,1,1},
  {0x59c,0x25c300,7,1,1},{0x5a8,0x25d300,0xb4,1,1},
  {0x370,0x1f5140,0xb4,39,1}
 };
 for(unsigned i=0;i<sizeof(lethal_sequences)/sizeof(lethal_sequences[0]);++i){
  const uint32_t seq=word(resource_bytes+lethal_sequences[i].row+4);
  C(seq==lethal_sequences[i].sequence&&(size_t)seq+32<=em_bytes&&!memcmp(resource_bytes+seq,"SEQ\0",4));
  uint16_t offset,count;memcpy(&offset,resource_bytes+seq+12,2);memcpy(&count,resource_bytes+seq+14,2);
  C(count==lethal_sequences[i].count&&(size_t)seq+offset+count*12<=em_bytes);
  const uint8_t *record=resource_bytes+seq+offset;
  uint16_t frame,program,variations;memcpy(&frame,record,2);memcpy(&program,record+2,2);memcpy(&variations,record+4,2);
  C(frame==lethal_sequences[i].frame&&program==lethal_sequences[i].program&&!variations&&!(record[8]&0x7f));
 }
 size_t elf_size=(size_t)gh_disc_boot_elf_size(disc);uint8_t *audio_elf=malloc(elf_size);
 C(audio_elf&&!gh_disc_read_boot_elf(disc,0,audio_elf,elf_size)&&
   !gh_se_voice_bind_external_adx(voices,disc,&control,audio_elf,elf_size));
 const uint64_t recoil_stereo_hash=core_sequence_hash(registry,disc,audio_elf,elf_size,10,1,125551),
   wall_stereo_hash=core_sequence_hash(registry,disc,audio_elf,elf_size,20,2,225044);
 const struct {uint32_t state;int16_t program,bank;unsigned row,variant;} lethal_cases[]={
  {0x00000301,0x2b,0,0,0},{0x00000301,0x0c,1,1,0},{0x00000301,0x2e,0,2,0},
  {0x00020401,0x2b,0,0,0},{0x00020401,0x0c,1,1,0},{0x00020401,0x2e,0,2,0},
  {0x00030401,7,0,3,0},{0x00030301,0xb4,0,4,0},{0x00050401,0xb4,0,4,0},
  {0x00000102,8,1,5,0},{0x00000102,8,1,6,1},{0x00010102,0xb4,0,4,0}
 };
 for(unsigned i=0;i<sizeof(lethal_cases)/sizeof(lethal_cases[0]);++i){
  model.model.root.size=previous_root_size;work.room=0x100;
  memcpy(actor+0x640,&(uint16_t){10},2);actor[0x1650]=5;memcpy(actor+0x16c4,&(uint32_t){6},4);
  memcpy(actor+0x54a,&(uint16_t){0},2);memcpy(actor+0x17b4,&(uint32_t){80},4);
  memcpy(actor+0x16d0,&(uint32_t){0x04201102},4);memcpy(actor+0x2f4,&lethal_cases[i].state,4);
  gh_game_mt_seed_0030f2b0(&random,lethal_cases[i].variant?1:2);expected=random;
  if(lethal_cases[i].program==8){uint32_t roll;C(!gh_game_mt_next_0030f348(&expected,&roll)&&(roll&1u)==lethal_cases[i].variant);}
  C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
  gh_motion_sound_request cue={.model=&model.model,.actor=&enemy.view,.bank=lethal_cases[i].bank,.program=lethal_cases[i].program};
  uint32_t handle=0,frontier=0;const unsigned before=submissions;
  gh_actor_motion_status status=gh_actor_attached_sound_motion(&source,&cue,&handle,&frontier);
  if(status)fprintf(stderr,"lethal cue=%u status=%d frontier=%08X\n",i,status,frontier);
  C(!status&&handle&&!frontier&&!memcmp(&random,&expected,sizeof(random)));
  if(lethal_cases[i].program==8)actor[0x2f6]=1; /* Original 25F0B8 advances after queuing. */
  C(!gh_se_voice_update(voices));
  gh_se_voice_info info;const unsigned row=lethal_cases[i].row;
  C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&
    info.program==lethal_rows[row].program&&info.bank==(lethal_rows[row].bank?bank:0)&&
    submissions==before+1&&submitted[before].frames&&!memcmp(&random,&expected,sizeof(random)));
  if(lethal_cases[i].program==7||lethal_cases[i].program==0x2e){
   const int recoil=lethal_cases[i].program==0x2e;
   C(info.rate==48000&&info.sample_slot==(recoil?10u:20u)&&info.channel>=48&&info.channel<=50&&
     submitted[before].channels==2&&submitted[before].frames==(recoil?125551u:225044u)&&
     submitted[before].hash==(recoil?recoil_stereo_hash:wall_stereo_hash));
  }else C(info.sample_slot==lethal_rows[row].slot&&info.rate==lethal_rows[row].rate&&
    info.adsr2==(lethal_rows[row].adsr>>16)&&submitted[before].channels==1&&
    submitted[before].frames>lethal_rows[row].frames);
  C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
 }
 /* Pin the bank actor so wrong dependency exercises source authentication,
  * rather than stopping earlier at an intentionally unloaded sound bank. */
 uint8_t bank_actor_bytes[0x568]={0};memcpy(bank_actor_bytes+0x2fe,&(uint16_t){0x202},2);
 memcpy(bank_actor_bytes+0x564,&(uint32_t){0x200},4);
 gh_title_player_view bank_actor={.bytes=bank_actor_bytes,.size=sizeof(bank_actor_bytes)};
 const unsigned negative_cues[]={0,1,2,6,11,9};
 for(unsigned i=0;i<sizeof(negative_cues)/sizeof(negative_cues[0]);++i){
  const unsigned which=negative_cues[i];
  for(unsigned bad=0;bad<11;++bad){
   if(bad==10&&i>=3)continue; /* Only the recoil calls require 16D0 bit1000. */
   work.room=0x100;memcpy(actor+0x2fe,&(uint16_t){0x202},2);
   memcpy(actor+0x564,&(uint32_t){0x200},4);memcpy(actor+0x640,&(uint16_t){10},2);
   actor[0x1650]=5;memcpy(actor+0x16c4,&(uint32_t){6},4);
   memcpy(actor+0x54a,&(uint16_t){0},2);memcpy(actor+0x17b4,&(uint32_t){80},4);
   memcpy(actor+0x2f4,&lethal_cases[which].state,4);memcpy(actor+0x16d0,&(uint32_t){0x04201102},4);
   if(bad==0)work.room=0x101;
   if(bad==1)memcpy(actor+0x2fe,&(uint16_t){0x201},2);
   if(bad==2)memcpy(actor+0x564,&(uint32_t){0x202},4);
   if(bad==3)memcpy(actor+0x640,&(uint16_t){9},2);
   if(bad==4)actor[0x1650]=4;
   if(bad==5)memcpy(actor+0x16c4,&(uint32_t){5},4);
   if(bad==6)memcpy(actor+0x54a,&(uint16_t){1},2);
   if(bad==7)memcpy(actor+0x17b4,&(uint32_t){79},4);
   if(bad==8)actor[0x2f6]=i<3?2:i==3?2:i==4?0:2;
   if(bad==9)actor[0x2f7]=1;
   if(bad==10)memcpy(actor+0x16d0,&(uint32_t){0x04200102},4);
   gh_game_mt_seed_0030f2b0(&random,2);expected=random;
   if(lethal_cases[which].program==8){uint32_t roll;C(!gh_game_mt_next_0030f348(&expected,&roll));}
   C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
   gh_motion_sound_request cue={.model=&model.model,.actor=&enemy.view,.other_actor=lethal_cases[which].bank?&bank_actor:NULL,
     .bank=lethal_cases[which].bank,.program=lethal_cases[which].program};
   uint32_t handle=0,frontier=0;const unsigned before=submissions;
   gh_actor_motion_status status=gh_actor_attached_sound_motion(&source,&cue,&handle,&frontier);
   if(status!=GH_ACTOR_MOTION_UNSUPPORTED||frontier!=0x2cbf78)
    fprintf(stderr,"lethal negative cue=%u bad=%u status=%d frontier=%08X\n",which,bad,status,frontier);
   C(status==GH_ACTOR_MOTION_UNSUPPORTED&&!handle&&frontier==0x2cbf78&&submissions==before&&
     !memcmp(&random,&expected,sizeof(random)));
   C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
  }
 }
 work.room=0x100;memcpy(actor+0x2fe,&(uint16_t){0x202},2);memcpy(actor+0x564,&(uint32_t){0x200},4);
 memcpy(actor+0x640,&previous_stamp,2);actor[0x1650]=previous_appearance;
 memcpy(actor+0x16c4,&previous_home,4);memcpy(actor+0x2f4,&previous_state,4);
 memcpy(actor+0x548,&lethal_hp,4);memcpy(actor+0x17b4,&lethal_damage,4);memcpy(actor+0x16d0,&lethal_flags,4);
 free(audio_elf);
 puts("PASS actual stamp10 lethal recoil/wall/floor/death SES/SEQ, CORE stereo AFS PCM, original MT variants and 63 narrow identity/state exclusions");

 C(!gh_actor_attached_sound_bind(&source,&binding));
 C(!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
 const gh_motion_sound_request hold_step={.model=&model.model,.actor=&enemy.view,.bank=0,.program=0xae};
 uint32_t held_step_voice=0,held_step_frontier=0,held_step_duplicate=1;
 const unsigned before_hold=submissions;
 C(!gh_actor_attached_sound_motion(&source,&hold_step,&held_step_voice,&held_step_frontier)&&
   held_step_voice&&!held_step_frontier);
 C(!gh_actor_attached_sound_motion(&source,&hold_step,&held_step_duplicate,&held_step_frontier)&&
   !held_step_duplicate&&!held_step_frontier);
 C(!gh_se_voice_update(voices));
 gh_se_voice_info step_info;
 C(!gh_se_voice_query(voices,held_step_voice,&step_info)&&!step_info.pending&&step_info.native_voice&&
   step_info.bank==0&&step_info.program==0xae&&step_info.sample_slot==103&&step_info.position_mode==2&&
   step_info.rate==14000&&step_info.adsr2==0x5fc0&&step_info.channel>=28&&step_info.channel<=30);
 C(submissions==before_hold+1&&submitted[before_hold].frames>3920);
 C(!gh_actor_attached_sound_abort(&source)&&stops==submissions);

 const int16_t core_attack[]={0x83,0x84,0x85,0x87};
 for(unsigned i=0;i<sizeof(core_attack)/sizeof(core_attack[0]);++i){
  const int16_t program=core_attack[i];
  const unsigned before=submissions;
  expected=random;
  C(!gh_actor_attached_sound_bind(&source,&binding));
  C(!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
  gh_motion_sound_request attack={.model=&model.model,.actor=&enemy.view,.bank=0,.program=program};
  uint32_t handle=0,frontier=0;
  C(!gh_actor_attached_sound_motion(&source,&attack,&handle,&frontier)&&handle&&!frontier);
  C(!memcmp(&random,&expected,sizeof(random))&&!gh_se_voice_update(voices));
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&
    info.bank==0&&info.program==program&&info.sample_slot==(uint32_t)(program-0x2d)&&info.position_mode==2&&
    info.rate==16000&&info.adsr2==0x5fc0&&info.channel>=11&&info.channel<=13);
  C(submissions==before+1&&submitted[before].frames);
  C(!gh_actor_attached_sound_abort(&source)&&stops==submissions);
 }

 int spawn;
 int16_t saved;
 uint32_t frontier=0;
 C(!gh_enemy_request_from_room_00294ca0(&selected_room,14,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
     &req,&spawn,&saved,&frontier)&&spawn&&req.entry_number==19&&req.dependency_kind==0x203);
 dep=req.dependency_kind;
 memcpy(enemy.view.bytes+0x564,&dep,4);
 int32_t em03_bank;
 C(!gh_enemy_se_request_002cb278(banks,&work,dep,&em03_bank)&&em03_bank>=1&&em03_bank!=bank);
 ready=0;
 for(unsigned n=0;n<16&&!ready;++n){
  C(!gh_dvd_pump(&dvd)&&!gh_enemy_se_banks_update_002cf440(banks));
  C(!gh_enemy_se_ready_002cb778(banks,em03_bank,&ready));
 }
 C(ready&&!gh_enemy_se_resolve_002cb418(banks,dep,&resolved)&&resolved==em03_bank);
 memcpy(enemy.view.bytes+0x640,&(uint16_t){req.entry_number},2);
 const int16_t em03_programs[]={0x0a,0x0b,0x10};
 const unsigned em03_slots[]={9,10,12};
 const size_t em03_frames[]={7028,9408,22064};
 for(unsigned i=0;i<3;++i){
  const int16_t program=em03_programs[i];
  check_program(registry,(int16_t)em03_bank,program,em03_slots[i],11025,em03_frames[i]);
  C(!gh_actor_attached_sound_bind(&source,&binding));
  C(!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
  gh_motion_sound_request cue={.model=&model.model,.actor=&enemy.view,.bank=1,.program=program};
  uint32_t original_handle=0,duplicate=99;
  expected=random;
  const unsigned before=submissions;
  C(!gh_actor_attached_sound_motion(&source,&cue,&original_handle,&frontier)&&original_handle&&!frontier);
  C(!gh_actor_attached_sound_motion(&source,&cue,&duplicate,&frontier)&&!duplicate&&!frontier);
  C(!memcmp(&random,&expected,sizeof(random))&&!gh_se_voice_attached_reservations(voices)&&
    model.model.sound_borrowers==1);
  C(!gh_se_voice_update(voices));
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices,original_handle,&info)&&info.bank==em03_bank&&info.program==program&&
    !info.pending&&info.native_voice&&info.position_mode==2&&info.distance==3&&
    info.sample_slot==em03_slots[i]&&info.rate==11025&&info.adsr2==0x5fcb&&info.channel>=45&&info.channel<=47);
  C(submissions==before+1&&submitted[before].frames>em03_frames[i]&&(info.left_q14||info.right_q14));
  printf("EM03 cue %02X slot %u pitch %u channel %u PCM %zu\n",program,
      info.sample_slot,info.pitch_q12,info.channel,submitted[before].frames);
  C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
 }
 C(!gh_enemy_request_from_room_00294ca0(&selected_room,3,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
     &req,&spawn,&saved,&frontier)&&spawn&&req.entry_number==4&&req.dependency_kind==0x202);
 dep=req.dependency_kind;
 memcpy(enemy.view.bytes+0x564,&dep,4);
 int32_t stamp4_bank;
 C(!gh_enemy_se_request_002cb278(banks,&work,dep,&stamp4_bank)&&stamp4_bank>=1&&stamp4_bank!=bank);
 ready=0;
 for(unsigned n=0;n<16&&!ready;++n){
  C(!gh_dvd_pump(&dvd)&&!gh_enemy_se_banks_update_002cf440(banks));
  C(!gh_enemy_se_ready_002cb778(banks,stamp4_bank,&ready));
 }
 C(ready&&!gh_enemy_se_resolve_002cb418(banks,dep,&resolved)&&resolved==stamp4_bank);
 const size_t stamp4_frames[]={11368,14224};
 for(unsigned i=0;i<2;++i){
  const int16_t program=(int16_t)(0x0a+i);
  check_program(registry,(int16_t)stamp4_bank,program,8+i,11025,stamp4_frames[i]);
  C(!gh_actor_attached_sound_bind(&source,&binding));
  C(!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
  gh_motion_sound_request cue={.model=&model.model,.actor=&enemy.view,.bank=1,.program=program};
  uint32_t original_handle=0,duplicate=99;
  expected=random;
  const unsigned before=submissions;
  C(!gh_actor_attached_sound_motion(&source,&cue,&original_handle,&frontier)&&original_handle&&!frontier);
  C(!gh_actor_attached_sound_motion(&source,&cue,&duplicate,&frontier)&&!duplicate&&!frontier);
  C(!memcmp(&random,&expected,sizeof(random))&&!gh_se_voice_attached_reservations(voices)&&
    model.model.sound_borrowers==1);
  C(!gh_se_voice_update(voices));
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices,original_handle,&info)&&info.bank==stamp4_bank&&info.program==program&&
    !info.pending&&info.native_voice&&info.position_mode==2&&info.distance==3&&
    info.sample_slot==8+i&&info.rate==11025&&info.adsr2==0x5fcb&&info.channel>=45&&info.channel<=47);
  C(submissions==before+1&&submitted[before].frames>stamp4_frames[i]&&(info.left_q14||info.right_q14));
  printf("stamp4 EM02 cue %02X slot %u pitch %u channel %u PCM %zu\n",program,
      info.sample_slot,info.pitch_q12,info.channel,submitted[before].frames);
  C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
 }
 C(!gh_actor_attached_sound_bind(&source,&binding));
 C(!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
 dep=0x203;memcpy(enemy.view.bytes+0x564,&dep,4);
 gh_motion_sound_request shared_attack={.model=&model.model,.actor=&enemy.view,.bank=0,.program=0x83};
 uint32_t shared_handle=0;
 C(!gh_actor_attached_sound_motion(&source,&shared_attack,&shared_handle,&frontier)&&shared_handle&&!frontier);
 const unsigned before_shared=submissions;
 C(!gh_se_voice_update(voices)&&submissions==before_shared+1&&submitted[before_shared].frames);
 gh_se_voice_info shared_info;
 C(!gh_se_voice_query(voices,shared_handle,&shared_info)&&shared_info.program==0x83&&
   shared_info.sample_slot==86&&shared_info.native_voice&&shared_info.position_mode==2);
 C(!gh_actor_attached_sound_abort(&source)&&stops==submissions);

 const uint32_t turn_dependencies[]={0x203,0x202};
 unsigned turn_full_gain=0;
 for(unsigned i=0;i<2;i++){
  memcpy(enemy.view.bytes+0x564,turn_dependencies+i,4);
 C(!gh_actor_attached_sound_bind(&source,&binding));
 C(!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
 gh_motion_sound_request turn={.model=&model.model,.actor=&enemy.view,.bank=0,.program=0x8d};
 uint32_t handle=0,duplicate=99;
 const unsigned before_turn=submissions;
 C(!gh_actor_attached_sound_motion(&source,&turn,&handle,&frontier)&&handle&&!frontier);
 C(!gh_actor_attached_sound_motion(&source,&turn,&duplicate,&frontier)&&!duplicate&&!frontier);
 const uint32_t system=word((uint8_t *)&work+0x5e4),g64=scene.ratios60[1],g68=scene.ratios60[2];
 if(i){
  const gh_game_mt prior=random;
  memcpy((uint8_t *)&work+0x5e4,&(uint32_t){system|0x08000000u},4);
  scene.ratios60[1]=0;scene.ratios60[2]=0x7fc00000u;
  gh_se_voice_info paused;
  C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x2ce588&&
    !gh_se_voice_query(voices,handle,&paused)&&paused.pending&&!paused.native_voice&&
    submissions==before_turn&&!memcmp(&random,&prior,sizeof(random)));
  scene.ratios60[2]=0x3f000000u;
 }
 C(!gh_se_voice_update(voices));
 gh_se_voice_info voice;
 C(!gh_se_voice_query(voices,handle,&voice)&&voice.bank==0&&voice.program==0x8d&&
    voice.sample_slot==92&&voice.rate==16000&&voice.native_voice&&voice.adsr2==0x5fc0);
 C(submissions==before_turn+1&&submitted[before_turn].frames);
 C(voice.stop_current==0x7f00&&voice.position_mode==2&&voice.level_q14);
 if(!i){
  while(turn_full_gain<=128&&0x5a00u*turn_full_gain/127/2!=voice.level_q14)turn_full_gain++;
  C(turn_full_gain>12&&turn_full_gain<=128);
 }else{
  const unsigned command=turn_full_gain/2;
  C(voice.level_q14==0x5a00u*command/127/2);
  /* 2CEBA4: 80000 survives the fade. Neither +64 nor +68 is applied
   * on the live update, so the command rises by six towards full gain. */
  scene.ratios60[2]=0;
  memcpy((uint8_t *)&work+0x5e4,&system,4);
  C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,handle,&voice)&&
    voice.level_q14==0x5a00u*(command+6)/127/2&&submissions==before_turn+1);
  scene.ratios60[1]=g64;scene.ratios60[2]=g68;
  puts("PASS pending spatial CORE8D: +68 retry, actual submitted level and live 80000 exclusion of +64");
 }
 C(!gh_actor_attached_sound_abort(&source)&&stops==submissions);
 }
 /* Actual tick7716 EM02 boosted Take12/12 queues CORE121 at 271E08.
  * Use the original CORE SES/sample and a real EM02 MD/TM3 model. */
 size_t boosted_ses_size;uint8_t *boosted_ses=read_file(disc,"se/core.ses",&boosted_ses_size);
 check_original_ses_row(registry,boosted_ses,boosted_ses_size,0,0x121);
 gh_sound_span boosted_sample,boosted_tail;
 C(!gh_audio_sample_at(registry,0,147,&boosted_sample,&boosted_tail)&&boosted_sample.size==16&&
   word(boosted_sample.data)==0x176d0&&word(boosted_sample.data+4)==20000&&
   word(boosted_sample.data+8)==0x5fc080ff&&!word(boosted_sample.data+12));
 gh_adpcm_pcm boosted_pcm={0};
 C(!gh_audio_decode_ps_adpcm(boosted_tail.data,boosted_tail.size,&boosted_pcm)&&boosted_pcm.frames);
 const size_t boosted_raw_frames=boosted_pcm.frames;gh_audio_pcm_release(&boosted_pcm);
 for(unsigned owner=0;owner<5;++owner){
 const int scenery=owner==1||owner==2,lethal=owner>=3,fresh_lethal_phase1=owner==4;
 const unsigned boosted_stamp=scenery?(owner==1?10u:11u):32u;
 for(unsigned trial=0;trial<(lethal?18u:17u);++trial){
  work.room=0x100;model.model.root.original_vtable214=0x4479c8;model.model.root.size=previous_root_size;
  enemy.view.size=previous_root_size;
  memcpy(actor+0x2fe,&(uint16_t){0x202},2);memcpy(actor+0x564,&(uint32_t){scenery?(owner==1?0x200u:0x203u):0x202u},4);
  memcpy(actor+0x640,&(uint16_t){boosted_stamp},2);actor[0x1650]=scenery?5:0;
  memcpy(actor+0x16c4,&(uint32_t){scenery?6u:0u},4);
  memcpy(actor+0x2f4,&(uint32_t){scenery?0x1101u:lethal?(fresh_lethal_phase1?0x00010701u:0x0701u):0x0101u},4);
  memcpy(actor+0x17b4,&(uint32_t){scenery?0u:12u},4);
  memcpy(actor+0x54a,&(uint16_t){scenery?74u:lethal?0u:56u},2);store(actor+0x5a8,1);
  if(trial==3)work.room=0x105;
  if(trial==4)memcpy(actor+0x640,&(uint16_t){31},2);
  if(trial==5)memcpy(actor+0x564,&(uint32_t){0x201},4);
  if(trial==6)actor[0x1650]=scenery?6:1;
  if(trial==7)memcpy(actor+0x16c4,&(uint32_t){scenery?0u:6u},4);
  if(trial==8)memcpy(actor+0x2f4,&(uint32_t){scenery?0x0101u:0x1101u},4);
  if(trial==9)actor[0x2f6]=lethal?2:1; /* standing fresh phase1 stays excluded */
  if(trial==10)actor[0x2f7]=1;
  if(trial==11)memcpy(actor+0x17b4,&(uint32_t){3},4);
  if(trial==12)memcpy(actor+0x2fe,&(uint16_t){0x220},2);
  if(trial==13)model.model.root.original_vtable214=0x41d220;
  C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
  /* Keep the actor/model views equal so the profile itself sees short bounds. */
  if(trial==14)model.model.root.size=enemy.view.size=0x17b7;
  if(trial==15||trial==16)memcpy((uint8_t *)boosted_sample.data,&(uint32_t){0x176e0},4);
  if(trial==17)memcpy(actor+0x54a,&(uint16_t){1},2); /* no fresh lethal profile while alive */
  gh_motion_sound_request cue={.model=&model.model,.actor=&enemy.view,.bank=0,.program=0x121};
  uint32_t handle=0;frontier=0;const unsigned before=submissions;expected=random;
  gh_actor_motion_status status=gh_actor_attached_sound_motion(&source,&cue,&handle,&frontier);
  if((trial>=3&&trial<=14)||trial==17){
   if(status!=GH_ACTOR_MOTION_UNSUPPORTED||handle||frontier!=0x2cbf78||submissions!=before)
    fprintf(stderr,"stamp%u negative trial%u status%u handle%u frontier%08X before%u after%u root%zu\n",
      boosted_stamp,trial,(unsigned)status,handle,frontier,before,submissions,model.model.root.size);
   C(status==GH_ACTOR_MOTION_UNSUPPORTED&&!handle&&frontier==0x2cbf78&&submissions==before);
  }else if(trial==15){
   C(status==GH_ACTOR_MOTION_UNSUPPORTED&&!handle&&frontier==0x35fc&&submissions==before);
  }else{
   if(trial==16){
    C(status==GH_ACTOR_MOTION_UNSUPPORTED&&!handle&&frontier==0x35fc);
    memcpy((uint8_t *)boosted_sample.data,&(uint32_t){0x176d0},4);
    C(!gh_actor_attached_sound_motion(&source,&cue,&handle,&frontier)&&handle&&!frontier);
   }else C(!status&&handle&&!frontier);
   uint32_t duplicate=99;
   C(!gh_actor_attached_sound_motion(&source,&cue,&duplicate,&frontier)&&!duplicate&&!frontier);
   if(trial==1)actor[0x2f6]=1; /* same authenticated voice survives normal queued phase advance */
   C(!gh_se_voice_update(voices));gh_se_voice_info info;
   C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&info.bank==0&&
     info.program==0x121&&info.sample_slot==147&&info.rate==20000&&info.adsr2==0x5fc0&&
     submissions==before+1&&submitted[before].channels==1&&submitted[before].frames>boosted_raw_frames);
   if(owner==3&&trial==0){
    /* Tick8228 creates the voice; a new tick8231 lethal phase1 hit must
     * authenticate before the original CORE121 six-tick duplicate search. */
    actor[0x2f6]=1;
    C(!gh_se_voice_update(voices)&&!gh_se_voice_update(voices));
    gh_motion_sound_request repeated_hit=cue;uint32_t repeated_handle=99;
    C(!gh_actor_attached_sound_motion(&source,&repeated_hit,&repeated_handle,&frontier)&&
      !repeated_handle&&!frontier&&submissions==before+1);
    C(!gh_se_voice_query(voices,handle,&info)&&info.native_voice&&!info.pending);
   }
   printf("R100 stamp%u state%04X CORE121 raw %zu PCM %zu hash %016llX pitch %u\n",
      boosted_stamp,(unsigned)(actor[0x2f4]|(unsigned)actor[0x2f5]<<8),boosted_raw_frames,
      submitted[before].frames,(unsigned long long)submitted[before].hash,info.pitch_q12);
  }
  if(trial==15)memcpy((uint8_t *)boosted_sample.data,&(uint32_t){0x176d0},4);
  C(!memcmp(&random,&expected,sizeof(random)));
  C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
 }
 }
 free(boosted_ses);model.model.root.size=previous_root_size;
 puts("PASS actual stamp32 standing/lethal phase0+1 and stamp10/stamp11 CORE121 original SES/PCM, three-tick duplicate, 62 fresh identity/HP exclusions, sample tamper/retry and no game MT draw");
 check_r100_wave_voice(&wave_fixture,&enemy,&model,0x200,31);
 /* The actual escape counter binds EM02 row530/SEQ24B380, not EM00 DAT.
  * Its logical local bank still resolves the original dependency200 SES. */
 C(word(resource_bytes+0x534)==0x24b380&&!memcmp(resource_bytes+0x24b380,"SEQ\0",4));
 const uint8_t *counter_seq=resource_bytes+0x24b380;
 const unsigned counter_offset=counter_seq[12]|(unsigned)counter_seq[13]<<8;
 C(counter_seq[14]==5&&!counter_seq[15]);
 const struct {uint16_t frame,program;uint8_t bank;} counter_records[]={
  {29,0,1},{79,0xb4,0},{37,7,0},{37,0x123,0},{37,0x134,0}};
 for(unsigned i=0;i<5;++i){
  const uint8_t *record=counter_seq+counter_offset+12*i;
  C((record[0]|(unsigned)record[1]<<8)==counter_records[i].frame&&
    (record[2]|(unsigned)record[3]<<8)==counter_records[i].program&&
    !word(record+4)&&record[8]==counter_records[i].bank&&!record[9]&&!record[10]&&!record[11]);
 }
 size_t counter_core_size;uint8_t *counter_core=read_file(disc,"se/core.ses",&counter_core_size);
 gh_sound_span counter_programs,counter_sys,counter_samples,counter_afd;
 C(!gh_audio_bank_views(registry,0,&counter_programs,&counter_sys,&counter_samples,&counter_afd));
 const gh_title_player_view counter_view=enemy.view,counter_root=model.model.root;
 uint8_t *counter_saved=malloc(enemy.view.size);C(counter_saved);memcpy(counter_saved,actor,enemy.view.size);
 static const uint16_t counter_core_cues[]={7,0x123,0x134,0xb4};
 for(unsigned which=0;which<4;++which){
  const unsigned program=counter_core_cues[which];
  check_original_ses_row(registry,counter_core,counter_core_size,0,(int16_t)program);
  uint8_t *row=(uint8_t *)counter_programs.data+word(counter_programs.data+4)+program*48;
  uint8_t saved_row[48];memcpy(saved_row,row,48);
  const unsigned sample_slot=row[4]|(unsigned)row[5]<<8;
  gh_sound_span sample,tail;C(!gh_audio_sample_at(registry,0,(int16_t)sample_slot,&sample,&tail)&&sample.size==16);
  size_t raw_frames=0;
  if(which){gh_adpcm_pcm pcm={0};C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&pcm)&&pcm.frames);
   raw_frames=pcm.frames;gh_audio_pcm_release(&pcm);}
  for(unsigned trial=0;trial<16;++trial){
   enemy.view=counter_view;model.model.root=counter_root;memcpy(actor,counter_saved,enemy.view.size);work.room=0x100;
   memcpy(actor+0x2fe,&(uint16_t){0x202},2);memcpy(actor+0x564,&(uint32_t){0x200},4);
   memcpy(actor+0x640,&(uint16_t){31},2);actor[0x1650]=0;memcpy(actor+0x16c4,&(uint32_t){0},4);
   memcpy(actor+0x2f4,&(uint32_t){0x01011d01},4);memcpy(actor+0x54a,&(uint16_t){0},2);store(actor+0x5a8,1);
   if(trial==3)work.room=0x105;
   if(trial==4)memcpy(actor+0x640,&(uint16_t){30},2);
   if(trial==5)memcpy(actor+0x564,&(uint32_t){0x203},4);
   if(trial==6)actor[0x1650]=1;
   if(trial==7)memcpy(actor+0x16c4,&(uint32_t){6},4);
   if(trial==8)memcpy(actor+0x2f4,&(uint32_t){0x01011d00},4);
   if(trial==9)actor[0x2f6]=0;
   if(trial==10)actor[0x2f6]=2;
   if(trial==11)actor[0x2f7]=0;
   if(trial==12)model.model.root.original_vtable214=0x41d220;
   if(trial==13)memcpy(actor+0x214,&(uint32_t){0x4479c0},4);
   if(trial==14)memcpy(actor+0x2fe,&(uint16_t){0x201},2);
   if(trial==15)enemy.view.size=model.model.root.size=0x16c7;
   if(trial==1)row[16]^=1;
   C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
   gh_motion_sound_request cue={.model=&model.model,.actor=&enemy.view,.bank=0,.program=(int16_t)program};
   uint32_t handle=0,pc=0;const unsigned before=submissions;expected=random;
   gh_actor_motion_status status=gh_actor_attached_sound_motion(&source,&cue,&handle,&pc);
   if(trial>=3){
    C(status==GH_ACTOR_MOTION_UNSUPPORTED&&!handle&&pc==0x2cbf78&&submissions==before);
   }else{
    if(trial==1){
     C(status==GH_ACTOR_MOTION_UNSUPPORTED&&!handle&&pc==0x2cbf78&&submissions==before);
     memcpy(row,saved_row,48);C(!gh_actor_attached_sound_abort(&source));
     C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
     C(!gh_actor_attached_sound_motion(&source,&cue,&handle,&pc)&&handle&&!pc);
    }else C(!status&&handle&&!pc);
    uint32_t duplicate=99;C(!gh_actor_attached_sound_motion(&source,&cue,&duplicate,&pc)&&!duplicate&&!pc);
    C(!gh_se_voice_update(voices));gh_se_voice_info info;
    C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&
      !info.bank&&info.program==(int)program&&submissions==before+1);
    if(!which)C(submitted[before].channels==2&&submitted[before].frames==225044&&submitted[before].hash==wall_stereo_hash);
    else C(info.sample_slot==sample_slot&&info.rate==word(sample.data+4)&&
      submitted[before].channels==1&&submitted[before].frames>raw_frames);
    printf("R100 stamp31 1D01 CORE%03X slot%u PCM%zu hash%016llX\n",program,sample_slot,
      submitted[before].frames,(unsigned long long)submitted[before].hash);
   }
   memcpy(row,saved_row,48);C(!memcmp(&random,&expected,sizeof(random)));
   C(!gh_actor_attached_sound_abort(&source)&&!model.model.sound_borrowers&&stops==submissions);
  }
 }
 size_t counter_local_size;uint8_t *counter_local=read_file(disc,"se/em00.ses",&counter_local_size);
 for(unsigned variant=0;variant<2;++variant){
  enemy.view=counter_view;model.model.root=counter_root;memcpy(actor,counter_saved,enemy.view.size);work.room=0x100;
  memcpy(actor+0x2fe,&(uint16_t){0x202},2);memcpy(actor+0x564,&(uint32_t){0x200},4);
  memcpy(actor+0x640,&(uint16_t){31},2);actor[0x1650]=0;memcpy(actor+0x16c4,&(uint32_t){0},4);
  memcpy(actor+0x2f4,&(uint32_t){0x01011d01},4);memcpy(actor+0x54a,&(uint16_t){0},2);store(actor+0x5a8,1);
  uint32_t roll;for(unsigned seed=1;;++seed){gh_game_mt_seed_0030f2b0(&random,seed);expected=random;
   C(!gh_game_mt_next_0030f348(&expected,&roll));if(roll%2==variant)break;}
  check_original_ses_row(registry,counter_local,counter_local_size,(int16_t)bank,(int16_t)variant);
  C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
  gh_motion_sound_request cue={.model=&model.model,.actor=&enemy.view,.bank=1,.program=0};
  uint32_t handle=0,pc=0;const unsigned before=submissions;
  C(!gh_actor_attached_sound_motion(&source,&cue,&handle,&pc)&&handle&&!pc&&!gh_se_voice_update(voices));
  gh_se_voice_info info;C(!gh_se_voice_query(voices,handle,&info)&&info.native_voice&&!info.pending&&
    info.bank==bank&&info.program==(int)variant&&info.sample_slot==variant&&info.rate==11025&&
    info.adsr2==0x5fcb&&submissions==before+1&&!memcmp(&random,&expected,sizeof(random)));
  C(!gh_actor_attached_sound_abort(&source)&&!model.model.sound_borrowers&&stops==submissions);
 }
 free(counter_local);
 enemy.view=counter_view;model.model.root=counter_root;memcpy(actor,counter_saved,enemy.view.size);
 work.room=0x100;free(counter_saved);free(counter_core);
 puts("PASS actual stamp31 EM02 row530 counter CORE7/123/134/B4 original SES/PCM, descriptor retry, duplicates,52 typed rejects and unchanged gameMT");
 C(!gh_enemy_model_release_prefix(&model)&&!gh_game_title_player_release(&enemy));

 /* Original 2236E8 is a predicted necessary successor of the actual stamp0
  * entry, not a claim that its SEQ sounds have played in native replay.
  * Read the real RoomSave request, EM02 MD2 and dependency-resolved EM0A SES. */
 {
  const int32_t saved_bank=bank,saved_resolved=resolved;
  unsigned physical=0;
  for(;physical<64;++physical){
   int spawn;int16_t saved;
   C(!gh_enemy_request_from_room_00294ca0(&selected_room,physical,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
     &req,&spawn,&saved,&frontier));
   if(spawn&&!req.entry_number)break;
  }
  C(physical<64&&req.object_kind==0x202&&req.dependency_kind==0x20a&&req.appearance==3);
  /* Enter the real EMS request through native publication and resource
   * ownership, rather than lending an unregistered stand-alone model. */
  gh_game_init_state *slide_init=calloc(1,sizeof(*slide_init));C(slide_init);
  gh_game_init_state_initialize(slide_init);C(!gh_game_enemy_reset_00290230(slide_init));
  gh_stage_slots slide_global_slots={0},slide_room_slots={0};gh_game_objects *slide_global,*slide_objects;
  C(!gh_game_objects_create(&slide_global_slots,0,&slide_global)&&!gh_game_objects_create(&slide_room_slots,1,&slide_objects));
  C(!gh_stage_slots_reset(&slide_global_slots,heap)&&!gh_stage_slots_reset(&slide_room_slots,heap));
  int slide_added;C(!gh_game_objects_add_pinned_001fece0(slide_objects,0x202,resource_bytes,em_bytes,&slide_added)&&slide_added);
  C(!gh_game_objects_set_file_extent(slide_objects,0x202,resource_bytes,em_bytes));
  uint8_t slide_scenario=0,slide_serial=255;
  gh_enemy_entry slide_entry={0};gh_enemy_entry_bindings slide_binding={.init=slide_init,.pools=&pools,
   .global_objects=slide_global,.room_objects=slide_objects,.work=&work,.room_heap=heap,.packet_heap=heap,
   .fog_rgb=&fog,.save=save,.scenario14=&slide_scenario,.factory_serial=&slide_serial,.policy=GH_STATIC_BINARY32_REFERENCE};
  const uint32_t slide_sound_flags=word((uint8_t *)&work+0x5e4);
  memcpy((uint8_t *)&work+0x5e4,&(uint32_t){slide_sound_flags|0x20000000u},4);
  C(gh_enemy_entry_002905d0(&slide_entry,&slide_binding,&req,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&
    slide_entry.frontier==0x28ebf0&&slide_entry.published&&!original);
  memcpy((uint8_t *)&work+0x5e4,&slide_sound_flags,4);
gh_game_title_player *slide_actor=&slide_entry.object;
  gh_enemy_model *slide_model=&slide_entry.initialize.model;
  C(gh_enemy_entry_model_is_registered(&slide_model->model));
  memcpy(slide_actor->view.bytes+0x16c4,&(uint32_t){9},4);
  gh_bundle_entry md2;C(!gh_enemy_bundle_find(resource_bytes,em_bytes,"MD",2,&md2)&&
    slide_model->model.script.bytes==md2.bytes&&slide_model->model.script.size==md2.size);
  memcpy(slide_actor->view.alias_f0,anchor,sizeof(anchor));store(slide_actor->view.bytes+0x5a8,1);
  C(!gh_enemy_se_request_002cb278(banks,&work,0x20a,&bank)&&bank>=1);
  int ready=0;for(unsigned i=0;i<16&&!ready;++i){
   C(!gh_dvd_pump(&dvd)&&!gh_enemy_se_banks_update_002cf440(banks)&&!gh_enemy_se_ready_002cb778(banks,bank,&ready));
  }
  C(ready&&!gh_enemy_se_resolve_002cb418(banks,0x20a,&resolved)&&resolved==bank);
  size_t local_bytes,core_bytes;uint8_t *local=read_file(disc,"se/em0a.ses",&local_bytes),
    *core=read_file(disc,"se/core.ses",&core_bytes);
  const uint32_t seq_offsets[]={0x320500,0x320580,0x321040,0x322300,0x323600};
  const unsigned seq_rows[]={0x990,0x994,0x99c,0x9a4,0x9ac},sound_counts[]={4,4,0,1,1};
  const uint8_t sounds0[48]={10,0,6,0,0,0,0,0,1,0,0,0,10,0,0x8d,0,0,0,0,0,0,0,0,0,
    36,0,0xaa,0,0,0,0,0,0,0,0,0,39,0,0x18,0,0,0,0,0,1,0,0,0};
  for(unsigned i=0;i<5;++i){
   const size_t seq=word(resource_bytes+seq_rows[i]);C(seq==seq_offsets[i]);
   const uint8_t *h=resource_bytes+seq;C(!memcmp(h,"SEQ\0",4)&&h[0x1a]==1);
   const unsigned offset=h[12]|(unsigned)h[13]<<8,count=h[14]|(unsigned)h[15]<<8;
   C(count==sound_counts[i]&&seq+offset+12*count<=em_bytes);
   if(i<2){uint8_t expected_sounds[48];memcpy(expected_sounds,sounds0,48);if(i)expected_sounds[12]=14;
    C(!memcmp(h+offset,expected_sounds,48));}
   if(i>2)C(!memcmp(h+offset,(uint8_t[]){(uint8_t)(i==3?12:13),0,0xb4,0,0,0,0,0,0,0,0,0},12));
  }
  const struct {size_t seq;float frame;uint8_t phase;int16_t request,selected;unsigned slot,rate,offset;} cues[]={
   {0x320580,10,1,6,6,5,11025,0xbbb0},{0x320580,14,1,0x8d,0x8d,92,16000,0x95340},
   {0x320580,36,1,0x11,0x11,12,16000,0x5be0},{0x320580,39,1,0x18,0x18,16,16000,0x1ea40},
   {0x322300,12,5,0xb4,0xb4,108,16000,0xe6d0},{0x323600,13,7,0xb4,0xb4,108,16000,0xe6d0}};
  const gh_title_player_view root=slide_model->model.root;uint8_t *actor=slide_actor->view.bytes;
  uint8_t *saved=malloc(slide_actor->view.size);C(saved);memcpy(saved,actor,slide_actor->view.size);
  const uint8_t saved_phase=work.phase569;work.phase569=2;
  for(unsigned trial=0;trial<23;++trial){
   const unsigned which=trial<6?trial:3;const int local_cue=which==0||which==2||which==3;
   const int16_t selected_bank=local_cue?(int16_t)bank:0;
   memcpy(actor,saved,slide_actor->view.size);slide_model->model.root=root;work.room=0x100;
   memcpy(actor+0x2f4,&(uint32_t){0x1900u|(uint32_t)cues[which].phase<<16},4);
   memcpy(actor+0x54a,&(uint16_t){148},2);store(actor+0x5a8,1);store(actor+0x430,cues[which].frame);
   store(actor+0x41c,-1);store(actor+0x444,1);store(actor+0x3a8,1);store(actor+0x440,1);
   memcpy(actor+0x418,&(uint32_t){0},4);memcpy(actor+0x424,&(uint32_t){0},4);
   check_original_ses_row(registry,local_cue?local:core,local_cue?local_bytes:core_bytes,selected_bank,cues[which].selected);
   gh_sound_span sample,tail;C(!gh_audio_sample_at(registry,selected_bank,(int16_t)cues[which].slot,&sample,&tail)&&
     sample.size==16&&word(sample.data)==cues[which].offset&&word(sample.data+4)==cues[which].rate);
   gh_adpcm_pcm pcm={0};C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&pcm)&&pcm.frames);
   const size_t raw_frames=pcm.frames;const uint64_t raw_hash=pcm_hash(pcm.samples,pcm.frames);gh_audio_pcm_release(&pcm);
   gh_sound_span programs,sys,samples,afd;C(!gh_audio_bank_views(registry,selected_bank,&programs,&sys,&samples,&afd));
   uint8_t *row=(uint8_t *)programs.data+word(programs.data+4)+(unsigned)cues[which].selected*48,saved_row[48];
   memcpy(saved_row,row,48);
   if(trial==8)work.room=0x101;
   if(trial==9)memcpy(actor+0x640,&(uint16_t){1},2);
   if(trial==10)actor[0x1650]=2;
   if(trial==11)memcpy(actor+0x16c4,&(uint32_t){8},4);
   if(trial==12)memcpy(actor+0x564,&(uint32_t){0x200},4);
   if(trial==13)memcpy(actor+0x2fe,&(uint16_t){0x203},2);
   if(trial==14)slide_model->model.root.original_vtable214=0x41d220;
   if(trial==15)memcpy(actor+0x214,&(uint32_t){0x4479c0},4);
   if(trial==16)actor[0x2f6]=0;
   if(trial==17)actor[0x2f6]=2;
   if(trial==18)actor[0x2f7]=1;
   if(trial==19)memcpy(actor+0x2f4,&(uint16_t){0x1500},2);
   if(trial==20)slide_model->model.root.size=0x16c7;
   if(trial==21)row[16]^=1;
   if(trial==6||trial==22)memcpy((uint8_t *)sample.data,&(uint32_t){cues[which].offset+16},4);
   C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
   gh_game_mt_seed_0030f2b0(&random,123);expected=random;
   gh_frame_random frame={.auxiliary_word=103,.policy=GH_FRAME_CHOP_REFERENCE},before_frame=frame;
   square4_sequence_sound sink={.source=&source,.require_registered_proof=1};uint32_t pc=0;const unsigned before=submissions;
   if(trial<8){
    gh_actor_motion sequence={.b={.model=&slide_model->model,.resource=resource_bytes,.resource_bytes=em_bytes,.work=&work,
      .sound=square4_sequence_consumer,.sound_context=&sink,.sequence_random=&frame},.sequence_offset=cues[which].seq,
      .bound=1,.complete=1,.sequence_valid=1};
    slide_model->model.motion_owner=&sequence;
    gh_actor_motion_status status=gh_actor_motion_sequence_002c7fd0(&sequence,1,GH_STATIC_BINARY32_REFERENCE,&pc);
    if(trial==6){
     C(status==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x35fc&&!sink.handle&&sequence.sequence_pending==4&&submissions==before);
     memcpy((uint8_t *)sample.data,&cues[which].offset,4);
     C(!gh_actor_motion_sequence_002c7fd0(&sequence,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&sink.calls==2);
    }else C(!status&&!pc&&sink.calls==1);
    C(sink.handle&&sink.request.program==cues[which].request&&sink.request.bank==(local_cue?1:0));
    /* CORE AA's raw SEQ cue became the original actor424+11, not a forced CORE sample. */
    if(which==2)C(sink.request.program==(int16_t)((word(actor+0x424)+0x11u)&0xffffu));
    if(trial==7){
     /* Origin authentication survives phase advance, but never authenticates
      * a replacement sample. Restoring the original resumes the same voice. */
     actor[0x2f6]=2;memcpy((uint8_t *)sample.data,&(uint32_t){cues[which].offset+16},4);
     C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x35fc&&submissions==before);
     memcpy((uint8_t *)sample.data,&cues[which].offset,4);
    }
    const gh_voice_status slide_update=gh_se_voice_update(voices);
    if(slide_update)fprintf(stderr,"slide update trial%u phase%u status%u pc%08X\n",trial,actor[0x2f6],
      (unsigned)slide_update,gh_se_voice_frontier(voices));
    C(!slide_update);gh_se_voice_info info;
    C(!gh_se_voice_query(voices,sink.handle,&info)&&info.native_voice&&!info.pending&&info.bank==selected_bank&&
      info.program==cues[which].selected&&info.sample_slot==cues[which].slot&&info.rate==cues[which].rate&&
      submissions==before+1&&submitted[before].channels==1&&submitted[before].frames>raw_frames);
    printf("DERIVED R1000 slide phase%u original cue%02X bank%d slot%u raw%zu hash%016llX PCM%zu hash%016llX pitch%u\n",
      cues[which].phase,cues[which].request,info.bank,info.sample_slot,raw_frames,(unsigned long long)raw_hash,
      submitted[before].frames,(unsigned long long)submitted[before].hash,info.pitch_q12);
   }else{
    /* Hold the genuinely resolved SES bank fixed while falsifying one owner
     * field; another dependency's legitimate disabled cue is not this test. */
    gh_motion_sound_request cue={.model=&slide_model->model,.actor=&slide_model->model.root,.bank=(int16_t)bank,.program=0x18};uint32_t handle=0;
    const gh_actor_motion_status status=registry_motion(&source,&cue,&handle,&pc);
    if(status!=GH_ACTOR_MOTION_UNSUPPORTED)fprintf(stderr,"slide local18 negative%u status%u pc%08X\n",trial,(unsigned)status,pc);
    C(status==GH_ACTOR_MOTION_UNSUPPORTED&&!handle&&pc&&submissions==before);
   }
   memcpy(row,saved_row,48);memcpy((uint8_t *)sample.data,&cues[which].offset,4);
   C(!memcmp(&random,&expected,sizeof(random))&&!memcmp(&frame,&before_frame,sizeof(frame)));
   C(!gh_actor_attached_sound_abort(&source)&&!slide_model->model.sound_borrowers&&stops==submissions);
  }
  slide_model->model.root=root;memcpy(actor,saved,slide_actor->view.size);free(saved);work.phase569=saved_phase;
  free(local);free(core);C(!gh_enemy_entry_abort_prefix(&slide_entry));
  gh_game_objects_destroy(slide_objects);gh_game_objects_destroy(slide_global);free(slide_init);

  bank=saved_bank;resolved=saved_resolved;
  puts("PASS registered original R1000 EM02 MD2 slide six SEQ cues/host/SES PCM, copied request rejection, dependency bank, no cue MT, local18 retry/transition and fifteen direct exclusions; entry prefix, not action replay");
 }

 /* Actual R105 stamp2 is authored as EM00 and exchanges to EM27 at Init. */
 work.room=0x105;
 size_t r105_bytes;
 uint8_t *r105_data=read_file(disc,"st1/r105.dat",&r105_bytes);
 gh_bundle r105_bundle;
 gh_bundle_entry r105_ems;
 gh_game_prepare r105_prepare={0};
 gh_room_state r105_room;
 gh_game_scene_tables r105_tables={0};
 gh_room_pools r105_pools={0};
 uint8_t r105_stop=1;
 gh_em_scene_placements r105_placement={.stop_flag=&r105_stop};
 C(!gh_bundle_open(r105_data,r105_bytes,&r105_bundle)&&
   !gh_bundle_find(&r105_bundle,"EMS",0,&r105_ems)&&
   !gh_game_prepare_002a5d40(&r105_prepare,(gh_core_save_view){0},work.room,&game_state)&&
   !gh_room_state_select_002bebc8(&r105_prepare,work.room,0,&r105_room)&&
   !gh_em_scene_bind_native_00294c68(&r105_placement,&r105_room,&r105_ems,&work,0,
      GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 for(physical=0;physical<64;physical++){
  C(!gh_enemy_request_from_room_00294ca0(&r105_room,physical,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
      &req,&spawn,&saved,&frontier));
  if(spawn&&req.entry_number==2)break;
 }
 C(physical==2&&req.object_kind==0x202&&req.dependency_kind==0x200&&req.dependency_flags==1&&!req.appearance);
 C(!gh_scene_actors_0012e670(&r105_tables,&r105_bundle)&&
   !gh_game_room_pools_initialize_002a5d80(&r105_pools,&r105_bundle,heap)&&
   !gh_enemy202_allocate_003130e0(&enemy,heap,&work,&original)&&original);
 memcpy(enemy.view.bytes+0x2fe,&req.object_kind,2);
 memcpy(enemy.view.bytes+0x564,&req.dependency_kind,4);
 memcpy(enemy.view.bytes+0x1648,&req.dependency_kind,4);
 memcpy(enemy.view.bytes+0x164c,&req.dependency_flags,4);
 enemy.view.bytes[0x1651]=2; /* Original R105 room appearance exchange theme. */
 C(!gh_enemy_model_initialize_00208268(&model,&enemy.view,&resource,&work,&r105_pools,heap,&fog,
    GH_STATIC_BINARY32_REFERENCE,&original)&&original);
 memcpy(&dep,enemy.view.bytes+0x564,4);
 C(dep==0x227);
 memcpy(enemy.view.alias_f0,anchor,sizeof(anchor));
 store(enemy.view.bytes+0x5a8,1);
 int32_t em27_bank;
 C(!gh_enemy_se_request_002cb278(banks,&work,dep,&em27_bank)&&em27_bank>=1&&em27_bank!=bank);
 ready=0;
 for(unsigned n=0;n<16&&!ready;++n){
  C(!gh_dvd_pump(&dvd)&&!gh_enemy_se_banks_update_002cf440(banks));
  C(!gh_enemy_se_ready_002cb778(banks,em27_bank,&ready));
 }
 C(ready&&!gh_enemy_se_resolve_002cb418(banks,dep,&resolved)&&resolved==em27_bank);

 /* A real EM27 descriptor with an unrelated stamp remains unsupported. */
 C(!gh_actor_attached_sound_bind(&source,&binding)&&
   !gh_actor_attached_sound_bind_scene_tables(&source,&r105_tables));
 gh_motion_sound_request em27_cue={.model=&model.model,.actor=&enemy.view,.bank=1,.program=0xa};
 uint32_t rejected=99;
 C(gh_actor_attached_sound_motion(&source,&em27_cue,&rejected,&frontier)==GH_ACTOR_MOTION_UNSUPPORTED&&
    !rejected&&frontier==0x2cbf78);
 C(!gh_actor_attached_sound_abort(&source)&&!model.model.sound_borrowers);
 memcpy(enemy.view.bytes+0x640,&(uint16_t){req.entry_number},2);

 const struct {int16_t program;unsigned slot;size_t frames;} em27_turns[]={
  {0x0a,9,16408},{0x0b,10,7336},{0x10,12,25060}};
 for(unsigned i=0;i<sizeof(em27_turns)/sizeof(em27_turns[0]);++i){
  em27_cue.program=em27_turns[i].program;
  check_program(registry,(int16_t)em27_bank,em27_cue.program,em27_turns[i].slot,11025,em27_turns[i].frames);
  C(!gh_actor_attached_sound_bind(&source,&binding)&&
    !gh_actor_attached_sound_bind_scene_tables(&source,&r105_tables));
  const unsigned before=submissions;
  expected=random;
  uint32_t handle=0,duplicate=99;
  C(!gh_actor_attached_sound_motion(&source,&em27_cue,&handle,&frontier)&&handle&&!frontier);
  C(!gh_actor_attached_sound_motion(&source,&em27_cue,&duplicate,&frontier)&&!duplicate&&!frontier);
  C(!memcmp(&random,&expected,sizeof(random))&&!gh_se_voice_update(voices));
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices,handle,&info)&&info.bank==em27_bank&&info.program==em27_cue.program&&
    !info.pending&&info.native_voice&&info.position_mode==2&&info.distance==3&&info.sample_slot==em27_turns[i].slot&&
    info.rate==11025&&info.adsr2==0x5fcb&&info.channel>=43&&info.channel<=45);
  C(submissions==before+1&&submitted[before].frames>em27_turns[i].frames&&(info.left_q14||info.right_q14));
  printf("R105 stamp2 EM27 cue %02X slot %u channel %u PCM %zu\n",
      info.program,info.sample_slot,info.channel,submitted[before].frames);
  C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
 }
 em27_cue.bank=0;
 em27_cue.program=0xaa;
 unsigned step_gain[2]={0};
 for(unsigned fade=0;fade<2;++fade)for(unsigned variant=0;variant<2;++variant){
  gh_game_mt_seed_0030f2b0(&random,variant?1:2);
  expected=random;
  uint32_t draw;
  C(!gh_game_mt_next_0030f348(&expected,&draw)&&(draw&1u)==variant);
  C(!gh_actor_attached_sound_bind(&source,&binding)&&
    !gh_actor_attached_sound_bind_scene_tables(&source,&r105_tables));
  const unsigned before=submissions;
  uint32_t handle=0;
  C(!gh_actor_attached_sound_motion(&source,&em27_cue,&handle,&frontier)&&handle&&!frontier);
  const uint32_t sys=word((uint8_t *)&work+0x5e4),saved68=scene.ratios60[2];
  if(fade){
   memcpy((uint8_t *)&work+0x5e4,&(uint32_t){sys|0x08000000u},4);
   scene.ratios60[2]=0x3f000000u;
  }
  C(!memcmp(&random,&expected,sizeof(random))&&!gh_se_voice_update(voices));
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&
    !info.bank&&info.program==(int16_t)(0xaa+variant)&&info.sample_slot==99+variant&&
    info.rate==14000&&info.adsr1==0x80ff&&info.adsr2==0x5fc0&&info.channel==28&&info.position_mode==2);
  C(submissions==before+1&&submitted[before].frames>(variant?1316u:2856u));
  if(!fade){
   while(step_gain[variant]<=128&&0x5a00u*step_gain[variant]/127/2!=info.level_q14)step_gain[variant]++;
   C(step_gain[variant]>1&&step_gain[variant]<=25);
  }else{
   C(info.level_q14==0x5a00u*(step_gain[variant]/2)/127/2);
   memcpy((uint8_t *)&work+0x5e4,&sys,4);
   scene.ratios60[2]=saved68;
  }
  printf("R105 stamp2 CORE footstep %02X slot %u PCM %zu\n",info.program,
      info.sample_slot,submitted[before].frames);
  C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
 }
 em27_cue.program=0xae;
 C(!gh_actor_attached_sound_bind(&source,&binding)&&
   !gh_actor_attached_sound_bind_scene_tables(&source,&r105_tables));
 expected=random;
 uint32_t em27_hold=0;
 const unsigned before_em27_hold=submissions;
 C(!gh_actor_attached_sound_motion(&source,&em27_cue,&em27_hold,&frontier)&&
   em27_hold&&!frontier&&!memcmp(&random,&expected,sizeof(random))&&!gh_se_voice_update(voices));
 gh_se_voice_info em27_hold_info;
 C(!gh_se_voice_query(voices,em27_hold,&em27_hold_info)&&em27_hold_info.bank==0&&
   em27_hold_info.program==0xae&&em27_hold_info.sample_slot==103&&em27_hold_info.native_voice&&
   em27_hold_info.rate==14000&&em27_hold_info.adsr2==0x5fc0&&em27_hold_info.position_mode==2&&
   submissions==before_em27_hold+1&&submitted[before_em27_hold].frames>3920);
 printf("R105 stamp2 EM27 hold footstep %02X slot %u PCM %zu\n",em27_hold_info.program,
     em27_hold_info.sample_slot,submitted[before_em27_hold].frames);
 C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
 em27_cue.bank=1;
 const size_t em27_attack_frames[]={3668,3360,8316,9044};
 for(unsigned row=0;row<4;++row){
  const unsigned variant=row&1u;
  em27_cue.program=(int16_t)(4+(row&2u));
  check_program(registry,(int16_t)em27_bank,(int16_t)(4+row),
      3+row,11025,em27_attack_frames[row]);
  gh_game_mt_seed_0030f2b0(&random,variant?1:2);
  expected=random;
  uint32_t draw;
  C(!gh_game_mt_next_0030f348(&expected,&draw)&&(draw&1u)==variant);
  C(!gh_actor_attached_sound_bind(&source,&binding)&&
    !gh_actor_attached_sound_bind_scene_tables(&source,&r105_tables));
  uint32_t handle=0;
  C(!gh_actor_attached_sound_motion(&source,&em27_cue,&handle,&frontier)&&handle&&!frontier);
  C(!memcmp(&random,&expected,sizeof(random)));
  if(variant)C(!gh_se_voice_detach_actor_002ce488(voices,&model.model)&&!model.model.sound_borrowers);
  const unsigned before=submissions;
  C(!gh_se_voice_update(voices));
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&
    info.bank==em27_bank&&info.program==(int16_t)(4+row)&&info.sample_slot==3+row&&
    info.rate==11025&&info.adsr1==0x80ff&&info.adsr2==0x5fcb&&info.channel==42&&info.position_mode==2);
  C(submissions==before+1&&submitted[before].frames>em27_attack_frames[row]);
  printf("R105 stamp2 EM27 attack cue %02X slot %u PCM %zu\n",info.program,
      info.sample_slot,submitted[before].frames);
  C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
 }
 em27_cue.program=5;
 C(!gh_actor_attached_sound_bind(&source,&binding)&&
    !gh_actor_attached_sound_bind_scene_tables(&source,&r105_tables));
 expected=random;
 uint32_t fixed_attack=0;
 const unsigned before_fixed_attack=submissions;
 C(!gh_actor_attached_sound_motion(&source,&em27_cue,&fixed_attack,&frontier)&&fixed_attack&&!frontier&&
   !memcmp(&random,&expected,sizeof(random))&&!gh_se_voice_update(voices));
 gh_se_voice_info fixed_attack_info;
 C(!gh_se_voice_query(voices,fixed_attack,&fixed_attack_info)&&!fixed_attack_info.pending&&
   fixed_attack_info.native_voice&&fixed_attack_info.bank==em27_bank&&fixed_attack_info.program==5&&
   fixed_attack_info.sample_slot==4&&fixed_attack_info.rate==11025&&fixed_attack_info.adsr2==0x5fcb&&
   submissions==before_fixed_attack+1&&submitted[before_fixed_attack].frames>em27_attack_frames[1]);
 C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
 em27_cue.bank=0;
 const int16_t em27_core_attack[]={0x83,0x84,0x85,0x87};
 for(unsigned cue=0;cue<sizeof(em27_core_attack)/sizeof(em27_core_attack[0]);cue++){
  em27_cue.program=em27_core_attack[cue];
  C(!gh_actor_attached_sound_bind(&source,&binding)&&
    !gh_actor_attached_sound_bind_scene_tables(&source,&r105_tables));
  expected=random;
  uint32_t handle=0;
  const unsigned before=submissions;
  C(!gh_actor_attached_sound_motion(&source,&em27_cue,&handle,&frontier)&&handle&&!frontier&&
    !memcmp(&random,&expected,sizeof(random))&&!gh_se_voice_update(voices));
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices,handle,&info)&&info.bank==0&&info.program==em27_cue.program&&
    info.sample_slot==(uint32_t)(info.program-0x2d)&&info.native_voice&&info.rate==16000&&
    info.adsr2==0x5fc0&&info.position_mode==2&&submissions==before+1&&submitted[before].frames);
  printf("R105 stamp2 CORE attack %02X slot %u PCM %zu\n",info.program,
      info.sample_slot,submitted[before].frames);
  C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
 }
 em27_cue.program=0x8d;
 C(!gh_actor_attached_sound_bind(&source,&binding)&&
   !gh_actor_attached_sound_bind_scene_tables(&source,&r105_tables));
 expected=random;
 uint32_t em27_turn=0;
 const unsigned em27_turn_before=submissions;
 C(!gh_actor_attached_sound_motion(&source,&em27_cue,&em27_turn,&frontier)&&em27_turn&&!frontier&&
   !memcmp(&random,&expected,sizeof(random))&&!gh_se_voice_update(voices));
 gh_se_voice_info em27_turn_voice;
 C(!gh_se_voice_query(voices,em27_turn,&em27_turn_voice)&&em27_turn_voice.bank==0&&
   em27_turn_voice.program==0x8d&&em27_turn_voice.sample_slot==92&&em27_turn_voice.native_voice&&
   em27_turn_voice.rate==16000&&em27_turn_voice.adsr2==0x5fc0&&
   submissions==em27_turn_before+1&&submitted[em27_turn_before].frames);
 C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
 C(!gh_enemy_model_release_prefix(&model)&&!gh_game_title_player_release(&enemy));

 /* The authored R105 EM00 uses its original finite recovery cue after Retry. */
 {
 C(!gh_enemy_request_from_room_00294ca0(&r105_room,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
    &req,&spawn,&saved,&frontier)&&spawn&&!req.entry_number&&!req.appearance&&
    req.object_kind==0x202&&req.dependency_kind==0x200);
 C(!gh_enemy_se_resolve_002cb418(banks,req.dependency_kind,&resolved)&&resolved==1&&resolved==bank);
 C(!gh_enemy202_allocate_003130e0(&enemy,heap,&work,&original)&&original);
 memcpy(enemy.view.bytes+0x2fe,&req.object_kind,2);
 memcpy(enemy.view.bytes+0x564,&req.dependency_kind,4);
 memcpy(enemy.view.bytes+0x640,&(uint16_t){req.entry_number},2);
 C(!gh_enemy_model_initialize_00208268(&model,&enemy.view,&resource,&work,&r105_pools,heap,&fog,
    GH_STATIC_BINARY32_REFERENCE,&original)&&original);
 memcpy(enemy.view.alias_f0,anchor,sizeof(anchor));
 store(enemy.view.bytes+0x5a8,1);
 memcpy(enemy.view.bytes+0x2f4,&(uint32_t){0x00016c00},4);
 C(!gh_actor_attached_sound_bind(&source,&binding)&&
    !gh_actor_attached_sound_bind_scene_tables(&source,&r105_tables));
 const gh_motion_sound_request cue={.model=&model.model,.actor=&enemy.view,.bank=1,.program=0x10};
 const unsigned before=submissions;
 uint32_t handle=0;
 expected=random;
 C(!gh_actor_attached_sound_motion(&source,&cue,&handle,&frontier)&&handle&&!frontier&&
    !memcmp(&random,&expected,sizeof(random))&&!gh_se_voice_update(voices));
 gh_se_voice_info info;
 C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&info.attached&&
    info.attached_model==&model.model&&info.attached_part==-1&&info.bank==1&&info.program==0x10&&
    info.sample_slot==em00_slots[2]&&info.rate==11025&&info.adsr2==0x5fcb);
 C(submissions==before+1&&submitted[before].frames>em00_frames[2]);
 C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
 C(!gh_enemy_model_release_prefix(&model)&&!gh_game_title_player_release(&enemy));
 puts("PASS R105 stamp0 EM00 phase1 recovery uses attached local program 10 and original slot 12");
 }

 /* Both original gate enemies select CORE AC/AD. */
 C(r105_room.active[8]==9);
 for(unsigned stamp=7;stamp<=8;++stamp){
  physical=0;
  while(physical<r105_room.active[8]&&r105_room.active[12+physical*24+0x13]!=stamp)++physical;
  C(physical<r105_room.active[8]);
  uint8_t *row=r105_room.active+12+physical*24;
  /* SetEm 2952D0 enables the dormant original placement before decoding it. */
  C((row[11]&0x80)&&!row[0x14]);
  row[11]&=0x7f;
  C(!gh_enemy_request_from_room_00294ca0(&r105_room,physical,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
      &req,&spawn,&saved,&frontier)&&spawn&&req.entry_number==stamp&&
     req.object_kind==0x202&&req.dependency_kind==(stamp==7?0x200u:0x202u)&&!req.appearance);
  C(!gh_enemy202_allocate_003130e0(&enemy,heap,&work,&original)&&original);
  memcpy(enemy.view.bytes+0x2fe,&req.object_kind,2);
  memcpy(enemy.view.bytes+0x564,&req.dependency_kind,4);
  memcpy(enemy.view.bytes+0x640,&(uint16_t){req.entry_number},2);
  C(!gh_enemy_model_initialize_00208268(&model,&enemy.view,&resource,&work,&r105_pools,heap,&fog,
     GH_STATIC_BINARY32_REFERENCE,&original)&&original);
  memcpy(enemy.view.alias_f0,anchor,sizeof(anchor));
  store(enemy.view.bytes+0x5a8,1);
  const gh_motion_sound_request battle_step={.model=&model.model,.actor=&enemy.view,.bank=0,.program=0xac};
  for(unsigned variant=0;variant<2;++variant){
   const int16_t program=(int16_t)(0xac+variant);
   const unsigned slot=101+variant;
   gh_sound_span descriptor,tail;
   gh_adpcm_pcm pcm={0};
   C(!gh_audio_sample_at(registry,0,slot,&descriptor,&tail)&&descriptor.size==16&&
     !gh_audio_decode_ps_adpcm(tail.data,tail.size,&pcm)&&pcm.frames==2044);
   gh_audio_pcm_release(&pcm);
   gh_game_mt_seed_0030f2b0(&random,variant?1:2);
   expected=random;
   uint32_t draw,handle=0;
   C(!gh_game_mt_next_0030f348(&expected,&draw)&&(draw&1u)==variant);
   C(!gh_actor_attached_sound_bind(&source,&binding)&&
      !gh_actor_attached_sound_bind_scene_tables(&source,&r105_tables));
   const unsigned before=submissions;
   C(!gh_actor_attached_sound_motion(&source,&battle_step,&handle,&frontier)&&handle&&!frontier&&
     !memcmp(&random,&expected,sizeof(random))&&!gh_se_voice_update(voices));
   gh_se_voice_info info;
   C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&
     info.bank==0&&info.program==program&&info.sample_slot==slot&&info.position_mode==2&&
     info.rate==14000&&info.adsr1==0x80ff&&info.adsr2==0x5fc0);
   C(submissions==before+1&&submitted[before].frames>2044&&(info.left_q14||info.right_q14));
   C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!model.model.sound_borrowers);
   printf("R105 stamp%u CORE footstep %02X slot %u PCM %zu\n",stamp,program,slot,submitted[before].frames);
  }
  C(!gh_enemy_model_release_prefix(&model)&&!gh_game_title_player_release(&enemy));
 }
 C(!gh_game_room_pools_release(&r105_pools)&&!gh_scene_actors_reset_0012e800(&r105_tables));
 free(r105_data);
 work.room=0x100;

 size_t player_bytes;
 uint8_t *player_data=read_file(disc,"pl/pl00.dat",&player_bytes);
 gh_bundle player_bundle;
 gh_bundle_entry player_md,player_tm3;
 C(!gh_bundle_open(player_data,player_bytes,&player_bundle)&&
    !gh_bundle_find(&player_bundle,"MD",0,&player_md)&&
    !gh_bundle_find(&player_bundle,"TM3",0,&player_tm3));
 uint8_t player_raw[GH_TITLE_PLAYER_BYTES]={0};
 gh_title_player_view player;
 gh_actor_model player_model={0};
 C(!gh_title_player_construct_00107e40(player_raw,sizeof(player_raw),&player));
 memcpy(player.bytes+0x2fe,&(uint16_t){0x100},2);
 memcpy(player.bytes+0x2f4,&(uint16_t){0x0601},2);
 memcpy(player.alias_f0,anchor,sizeof(anchor));
 store(player.bytes+0x5a8,1);
 C(!gh_actor_model_bind_packet_inputs(&player_model,heap,&fog)&&
    !gh_actor_model_initialize_00149738(&player_model,&player,&work,&pools,&player_md,&player_tm3,
        0,1,GH_STATIC_BINARY32_REFERENCE,&original)&&original);
 gh_motion_sound_request footing={.model=&player_model,.actor=&player,.bank=0,.program=0x8c};
 const unsigned footing_rooms[]={0x100,0x105,0x200};
 for(unsigned i=0;i<sizeof(footing_rooms)/sizeof(footing_rooms[0]);i++){
  work.room=footing_rooms[i];
  C(!gh_actor_attached_sound_bind(&source,&binding)&&
     !gh_actor_attached_sound_bind_scene_tables(&source,&tables));
  uint32_t footing_handle=0;
  const unsigned before_footing=submissions;
  C(!gh_actor_attached_sound_motion(&source,&footing,&footing_handle,&frontier)&&footing_handle&&!frontier);
  gh_voice_status footing_status=gh_se_voice_update(voices);
  if(footing_status)fprintf(stderr,"footing update %u frontier%08x\n",footing_status,gh_se_voice_frontier(voices));
  C(!footing_status);
  gh_se_voice_info footing_voice;
  C(!gh_se_voice_query(voices,footing_handle,&footing_voice)&&footing_voice.bank==0&&
     footing_voice.program==0x8c&&footing_voice.sample_slot==91&&footing_voice.rate==14000&&
     footing_voice.position_mode==2&&footing_voice.distance==3&&footing_voice.native_voice&&
     footing_voice.adsr2==0x5fc0&&submissions==before_footing+1&&submitted[before_footing].frames>14728);
  printf("R%03X Gene recovery cue 8C slot 91 PCM %zu\n",work.room,submitted[before_footing].frames);
  C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!player_model.sound_borrowers);
 }
 /* Read the complete original 114608 / 112A48 sound tables: sequence
  * variation zero still leaves CORE46's descriptor variation intact. */
 const struct {uint32_t row,sequence;uint16_t count,programs[9];} roulette_sequences[]={
  {0x218,0xc6760,2,{0xe2,0x1c}},
  {0x220,0xc8020,4,{0x46,0x46,0xcc,0x29}},
  {0x228,0xc98e0,4,{0x46,0x46,0xcc,0x29}},
  {0x450,0x1137a0,9,{0xe3,0x3f,8,0xe2,0x29,0x46,0x46,0x120,0xe4}}
 };
 for(unsigned i=0;i<sizeof(roulette_sequences)/sizeof(roulette_sequences[0]);++i){
  const uint32_t seq=word(player_data+roulette_sequences[i].row+4);
  C(seq==roulette_sequences[i].sequence&&(size_t)seq+32<=player_bytes&&!memcmp(player_data+seq,"SEQ\0",4));
  uint16_t offset,count;memcpy(&offset,player_data+seq+12,2);memcpy(&count,player_data+seq+14,2);
  C(count==roulette_sequences[i].count&&(size_t)seq+offset+count*12<=player_bytes);
  for(unsigned j=0;j<count;++j){
   const uint8_t *record=player_data+seq+offset+j*12;uint16_t program,variation;
   memcpy(&program,record+2,2);memcpy(&variation,record+4,2);
   C(program==roulette_sequences[i].programs[j]&&!variation&&!record[8]);
  }
 }
 size_t core_ses_size,pl00_ses_size;
 uint8_t *core_ses=read_file(disc,"se/core.ses",&core_ses_size),
   *pl00_ses=read_file(disc,"se/pl00.ses",&pl00_ses_size);
 /* 109AA0 receives direct CORE F6 for a published EM0A Take. The
  * same impact can arrive while the player is still in the prior move. */
 {
  const uint32_t prior=word(player_raw+0x2f4),vt=word(player_raw+0x214);
  const int16_t room=work.room;
  check_original_ses_row(registry,core_ses,core_ses_size,0,0xf6);
  for(unsigned i=0;i<4;++i){
   work.room=i==1?0x200:0x105;
   memcpy(player_raw+0x2f4,&(uint32_t){i==1?0:0x10b00},4);
   memcpy(player_raw+0x214,&(uint32_t){i==2?0x41d228:0x41d220},4);
   player_raw[0x2ff]=i==3?2:1;
   const gh_game_mt before_random=random;
   const unsigned before=submissions;
   C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
   gh_motion_sound_request cue={.model=&player_model,.actor=&player,.bank=0,.program=0xf6};
   uint32_t handle=0,pc=0;
   const gh_actor_motion_status status=gh_actor_attached_sound_motion(&source,&cue,&handle,&pc);
   if(i>=2)C(status&&!handle&&submissions==before);
   else{
    gh_se_voice_info info;
    C(!status&&handle&&!pc&&!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,handle,&info)&&
      info.native_voice&&!info.bank&&info.program==0xf6&&info.sample_slot==120&&info.rate==18000&&
      submissions==before+1&&submitted[before].frames==34870&&
      submitted[before].hash==UINT64_C(0x0735246600BB4A5B));
   }
   C(!memcmp(&random,&before_random,sizeof(random))&&!gh_actor_attached_sound_abort(&source)&&!player_model.sound_borrowers);
  }
  player_raw[0x2ff]=1;work.room=room;memcpy(player_raw+0x2f4,&prior,4);memcpy(player_raw+0x214,&vt,4);
 }
 /* The ordinary PL00 deflection reaches original878/87C's first D1 record.
  * Exercise its real SEQ callback and descriptor/PCM path without a device. */
 {
  const gh_title_player_view saved_root=player_model.root;
  const gh_model_view saved_script=player_model.script;
  const gh_actor_motion *saved_motion_owner=player_model.motion_owner;
  uint8_t saved_player[sizeof(player_raw)];memcpy(saved_player,player_raw,sizeof(saved_player));
  const size_t motion_offset=word(player_data+0x878),sequence_offset=word(player_data+0x87c);
  C(motion_offset==0x1b61e0&&sequence_offset==0x1b7f60);
  const unsigned sound_offset=player_data[sequence_offset+12]|(unsigned)player_data[sequence_offset+13]<<8;
  uint8_t *record=player_data+sequence_offset+sound_offset;
  uint8_t saved_record[12];memcpy(saved_record,record,12);
  C(!memcmp(record,(uint8_t[]){2,0,0xd1,0,0,0,0,0,0,0,0,0},12));
  check_original_ses_row(registry,pl00_ses,pl00_ses_size,3,9);
  gh_sound_span sample,tail;C(!gh_audio_sample_at(registry,3,9,&sample,&tail)&&sample.size==16&&
    word(sample.data)==0xeaf0&&word(sample.data+4)==11025&&word(sample.data+8)==0x5fcb80ff&&!word(sample.data+12));
  gh_adpcm_pcm raw_pcm;C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&raw_pcm)&&raw_pcm.frames);
  const size_t raw_frames=raw_pcm.frames;const uint64_t raw_hash=pcm_hash(raw_pcm.samples,raw_pcm.frames);
  gh_audio_pcm_release(&raw_pcm);
  for(unsigned trial=0;trial<20;++trial){
   memcpy(player_raw,saved_player,sizeof(player_raw));player_model.root=saved_root;player_model.script=saved_script;
   memcpy(record,saved_record,12);work.room=trial==2?0x101:trial==3?0x103:trial==4?0x200:0x100;work.phase569=2;
   memcpy(player_raw+0x2f4,&(uint32_t){0x00010201},4);memcpy(player_raw+0x214,&(uint32_t){0x41d220},4);
   memcpy(player_raw+0x418,&(uint32_t){0},4);memcpy(player_raw+0x434,&(uint16_t){0},2);
   store(player_raw+0x430,2);store(player_raw+0x41c,-1);store(player_raw+0x444,1);store(player_raw+0x3a8,1);store(player_raw+0x5a8,1);
   if(trial==5)memcpy(player_raw+0x2f4,&(uint32_t){0x00010b01},4);
   if(trial==6)player_raw[0x2f6]=0;if(trial==7)player_raw[0x2f6]=2;if(trial==8)player_raw[0x2f7]=1;
   if(trial==9)player_model.root.original_vtable214=0x4479c8;
   if(trial==10)memcpy(player_raw+0x214,&(uint32_t){0x41d228},4);
   if(trial==11)memcpy(player_raw+0x2fe,&(uint16_t){0x202},2);
   if(trial==12)player_model.root.size=GH_TITLE_PLAYER_BYTES-1;
   if(trial==16)player_model.script.bytes++;
   if(trial==19)record[6]=1;
   C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
   square4_sequence_sound sink={.source=&source};
   gh_frame_random frame_random={.auxiliary_word=103,.policy=GH_FRAME_CHOP_REFERENCE},frame_expected=frame_random;
   gh_actor_motion sequence={.b={.model=&player_model,.resource=player_data,.resource_bytes=player_bytes,
     .work=&work,.sound=square4_sequence_consumer,.sound_context=&sink,.sequence_random=&frame_random},
     .sequence_offset=sequence_offset,.bound=1,.complete=1,.sequence_valid=1};
   C(!gh_motion_open_mtb3(player_data,player_bytes,motion_offset,&sequence.motion));
   player_model.motion_owner=trial==13?NULL:&sequence;
   if(trial==14)sequence.motion.offset+=4;if(trial==15)sequence.sequence_offset+=4;
   if(trial==17)sequence.b.resource_bytes--;
   if(trial==1)memcpy((uint8_t*)sample.data,&(uint32_t){0xeb00},4);
   expected=random;const unsigned before=submissions;uint32_t pc=0;
   gh_actor_motion_status status;
   if(trial==18){gh_motion_sound_request direct={.model=&player_model,.actor=&player_model.root,.bank=0,.program=0xd1};uint32_t handle=0;
     status=gh_actor_attached_sound_motion(&source,&direct,&handle,&pc);C(!handle);
   }else status=gh_actor_motion_sequence_002c7fd0(&sequence,1,GH_STATIC_BINARY32_REFERENCE,&pc);
   if(trial>=5){C(status!=GH_ACTOR_MOTION_OK&&submissions==before);}
   else{
    if(trial==1){
     C(status==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x35fc&&!sink.handle&&sequence.sequence_pending==4&&submissions==before);
     memcpy((uint8_t*)sample.data,&(uint32_t){0xeaf0},4);
     C(!gh_actor_motion_sequence_002c7fd0(&sequence,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&sink.calls==2);
    }else {
     if(status)fprintf(stderr,"PL00 deflect trial%u status%u frontier%08X request%04X row878 motion%zx sequence%zx\n",trial,status,pc,(unsigned)(uint16_t)sink.request.program,motion_offset,sequence_offset);
     C(!status&&!pc&&sink.calls==1);
    }
    C(sink.handle&&sink.request.program==0xd1&&!sink.request.bank&&!sequence.sequence_stage&&!sequence.sequence_pending);
    const unsigned calls=sink.calls;C(!gh_actor_motion_sequence_002c7fd0(&sequence,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&sink.calls==calls);
    gh_se_voice_info info;C(!gh_se_voice_query(voices,sink.handle,&info)&&info.pending&&!info.native_voice&&submissions==before);
    C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,sink.handle,&info)&&!info.pending&&info.native_voice&&
      info.bank==3&&info.program==9&&info.sample_slot==9&&info.rate==11025&&info.adsr1==0x80ff&&info.adsr2==0x5fcb&&
      submissions==before+1&&submitted[before].channels==1&&submitted[before].frames>raw_frames);
    printf("PL00 deflect SEQ frame2 D1 ->3/9 sample9 raw%zu hash%016llX rendered%zu hash%016llX trial%u room%04X\n",
      raw_frames,(unsigned long long)raw_hash,submitted[before].frames,(unsigned long long)submitted[before].hash,trial,work.room);
   }
   C(!memcmp(&random,&expected,sizeof(random))&&!memcmp(&frame_random,&frame_expected,sizeof(frame_random)));
   C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!player_model.sound_borrowers);
  }
  memcpy(player_raw,saved_player,sizeof(player_raw));player_model.root=saved_root;player_model.script=saved_script;
  player_model.motion_owner=saved_motion_owner;memcpy(record,saved_record,12);work.room=0x100;
  puts("PASS original PL00878/87C deflect D1 real model/SEQ/PCM, sample retry once, no duplicate/MT,15 wrong model/record/state/direct-format rejections");
 }
 /* Actual corrected R100 skills4/10: original CA plus SEQ choice%4 selected CC.
  * Exercise the real SEQ interpreter separately from MTB sampling; a failed
  * sample request must retry the selected CC without another frame-Rnd byte. */
 {
  const gh_actor_motion *saved_motion_owner=player_model.motion_owner;
  const struct {unsigned skill,row,frame,other_frame,other_cue;uint32_t mtb,seq[3];} combos[]={
   {4,0x84,6,8,0x14,0x8ae60,{0x8be60,0x8bee0,0x8bf60}},
   {10,0xf0,4,7,0x17,0x96620,{0x97860,0x978e0,0x97960}},
   {29,0x110,8,12,0xf3,0x992e0,{0x9aca0,0x9ad20,0x9ada0}},
   {37,0x2f8,9,4,0x29,0xe7a60,{0xe9060,0xe90e0,0xe9160}}
  };
  const unsigned combo_count=sizeof(combos)/sizeof(combos[0]);
  for(unsigned combo=0;combo<combo_count;++combo)for(unsigned i=0;i<3;++i){
   C(word(player_data+combos[combo].row)==combos[combo].mtb);
   const size_t seq=word(player_data+combos[combo].row+4+i*4);
   C(seq==combos[combo].seq[i]&&seq+32<=player_bytes&&!memcmp(player_data+seq,"SEQ\0",4));
   const uint8_t *header=player_data+seq;
   const unsigned offset=header[12]|(unsigned)header[13]<<8;
   const unsigned count=combos[combo].skill==37?4:2;
   C(header[14]==count&&!header[15]&&header[0x1a]==1&&seq+offset+count*12<=player_bytes);
   uint8_t original[48]={0};
   if(count==4){original[24]=10;original[26]=29;original[36]=26;original[38]=70;}
   const unsigned voice=combo==1?0:12,other=12-voice;
   original[voice]=(uint8_t)combos[combo].frame;original[voice+2]=0xca;original[voice+4]=4;
   original[other]=(uint8_t)combos[combo].other_frame;original[other+2]=(uint8_t)combos[combo].other_cue;
   C(!memcmp(player_data+seq+offset,original,count*12));
  }
  check_original_ses_row(registry,pl00_ses,pl00_ses_size,3,4);
  gh_sound_span sample,tail,programs,sys,samples,afd;
  C(!gh_audio_sample_at(registry,3,4,&sample,&tail)&&sample.size==16&&
    word(sample.data)==0x2440&&word(sample.data+4)==11025&&
    word(sample.data+8)==0x5fcb80ff&&!word(sample.data+12));
  gh_adpcm_pcm original_pcm={0};C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&original_pcm));
  const size_t raw_frames=original_pcm.frames;const uint64_t raw_hash=pcm_hash(original_pcm.samples,raw_frames);
  gh_audio_pcm_release(&original_pcm);
  C(!gh_audio_bank_views(registry,3,&programs,&sys,&samples,&afd));
  const size_t row_offset=word(programs.data+4)+4u*48;C(row_offset+48<=programs.size);
  uint8_t *row=(uint8_t *)programs.data+row_offset,saved_row[48];memcpy(saved_row,row,48);
  const gh_title_player_view saved_root=player_model.root;uint8_t saved_player[GH_TITLE_PLAYER_BYTES];
  memcpy(saved_player,player.bytes,sizeof(saved_player));const uint8_t saved_phase=work.phase569;
  const uint32_t saved_work_flags=word((uint8_t *)&work+0x5e4),saved_ac=control.flags_ac,saved_b0=control.flags_b0;
  for(unsigned combo=0;combo<combo_count;++combo)for(unsigned trial=0;trial<18;++trial){
   memcpy(player.bytes,saved_player,sizeof(saved_player));player_model.root=saved_root;
   work.room=0x100;work.phase569=2;memcpy(player.bytes+0x2f4,&(uint32_t){0x00010b00},4);
   memcpy(player.bytes+0x5e8,&combos[combo].skill,4);memcpy(player.bytes+0x2fe,&(uint16_t){0x100},2);
   memcpy(player.bytes+0x418,&(uint32_t){0},4);store(player.bytes+0x430,(float)combos[combo].frame);store(player.bytes+0x41c,-1);
   store(player.bytes+0x444,1);store(player.bytes+0x3a8,1);store(player.bytes+0x5a8,1);
   memcpy((uint8_t *)&work+0x5e4,&saved_work_flags,4);control.flags_ac=saved_ac;control.flags_b0=saved_b0;
   if(trial==3)work.room=0x101;
   if(trial==4)memcpy(player.bytes+0x5e8,&(uint32_t){5},4);
   if(trial==5)player.bytes[0x2f6]=0;
   if(trial==6)player.bytes[0x2f6]=2;
   if(trial==7)player.bytes[0x2f7]=1;
   if(trial==8)player_model.root.original_vtable214=0x4479c8;
   if(trial==9)memcpy(player.bytes+0x2fe,&(uint16_t){0x202},2);
   if(trial==10)player_model.root.size=0x5eb;
   if(trial==11)row[12]^=1;
   /* R103's live skill4 uses the second authored SEQ pointer (8BEE0).
    * Keep the original R100 matrix, and exercise both supported skills with
    * real provenance rather than admitting an unattested direct CC call. */
   if(trial>=13)work.room=0x103;
   const unsigned wrong=combo==1?0:1;
   if(combo==2){
    work.room=0x102;
    if(trial==1||trial==2)memcpy(player.bytes+0x5e8,&(uint32_t){29+trial},4);
   }
   if(trial==15)store(player.bytes+0x430,(float)combos[wrong].frame);
   if(trial==1||trial==12||trial==17)memcpy((uint8_t *)sample.data,&(uint32_t){0x2450},4);
   C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
   gh_game_mt_seed_0030f2b0(&random,123);expected=random;
   gh_frame_random frame_random={.auxiliary_word=103,.policy=GH_FRAME_CHOP_REFERENCE},frame_expected=frame_random;
   uint8_t choice;C(!gh_frame_random_byte_0031cef8(&frame_expected,&choice)&&choice%4==2);
   square4_sequence_sound sink={.source=&source};
   gh_actor_motion sequence={.b={.model=&player_model,.resource=player_data,.resource_bytes=player_bytes,
    .work=&work,.sound=square4_sequence_consumer,.sound_context=&sink,.sequence_random=&frame_random},
    .sequence_offset=combos[trial==15?wrong:combo].seq[trial>=13?1:trial==2?2:0],.bound=1,.complete=1,.sequence_valid=1};
   C(!gh_motion_open_mtb3(player_data,player_bytes,combos[combo].mtb,&sequence.motion));
   player_model.motion_owner=&sequence;
   if(trial==16)player_model.motion_owner=NULL;
   const unsigned before=submissions;uint32_t pc=0;
   gh_actor_motion_status status;
   if(trial<3||trial==13||trial==17){
    status=gh_actor_motion_sequence_002c7fd0(&sequence,1,GH_STATIC_BINARY32_REFERENCE,&pc);
    C(sink.calls==1&&sink.request.bank==0&&sink.request.program==0xcc&&
      !memcmp(&frame_random,&frame_expected,sizeof(frame_random)));
    if(trial==1||trial==17){
     C(status==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x35fc&&!sink.handle&&submissions==before&&
       sequence.sequence_pending==4&&sequence.pending_sound.program==0xcc);
     memcpy((uint8_t *)sample.data,&(uint32_t){0x2440},4);
     C(!gh_actor_motion_sequence_002c7fd0(&sequence,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&sink.calls==2&&
       !memcmp(&frame_random,&frame_expected,sizeof(frame_random)));
    }else C(!status&&!pc);
    C(sink.handle&&!sequence.sequence_stage&&!sequence.sequence_pending);
    const unsigned completed_calls=sink.calls;
    C(!gh_actor_motion_sequence_002c7fd0(&sequence,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
      sink.calls==completed_calls&&submissions==before&&!memcmp(&frame_random,&frame_expected,sizeof(frame_random)));
    gh_se_voice_info queued;
    C(!gh_se_voice_query(voices,sink.handle,&queued)&&queued.pending&&!queued.native_voice&&submissions==before);
    C(!gh_se_voice_update(voices));gh_se_voice_info info;
    C(!gh_se_voice_query(voices,sink.handle,&info)&&!info.pending&&info.native_voice&&
      info.bank==3&&info.program==4&&info.sample_slot==4&&info.rate==11025&&info.adsr1==0x80ff&&
      info.adsr2==0x5fcb&&info.pitch_q12&&submissions==before+1&&submitted[before].channels==1&&
      submitted[before].frames>raw_frames);
    printf("R%03X skill%u original CA var4 -> CC PL00slot4 raw%zu hash%016llX PCM%zu hash%016llX pitch%u trial%u\n",
      work.room,combos[combo].skill,raw_frames,(unsigned long long)raw_hash,submitted[before].frames,
      (unsigned long long)submitted[before].hash,info.pitch_q12,trial);
   }else if(trial==15||trial==16){
    status=gh_actor_motion_sequence_002c7fd0(&sequence,1,GH_STATIC_BINARY32_REFERENCE,&pc);
    C(status==GH_ACTOR_MOTION_UNSUPPORTED&&pc&&!sink.handle&&submissions==before&&
      sink.calls==1&&sink.request.bank==0&&sink.request.program==0xcc&&sequence.sequence_pending==4&&
      !memcmp(&frame_random,&frame_expected,sizeof(frame_random)));
   }else{
    gh_motion_sound_request cue={.model=&player_model,.actor=&player_model.root,.bank=0,.program=0xcc};uint32_t handle=0;
    status=gh_actor_attached_sound_motion(&source,&cue,&handle,&pc);
    if(status!=GH_ACTOR_MOTION_UNSUPPORTED)fprintf(stderr,"skill4 CC negative trial%u status%u pc%08X\n",trial,(unsigned)status,pc);
    C(status==GH_ACTOR_MOTION_UNSUPPORTED&&!handle&&pc&&submissions==before);
   }
   C(!memcmp(&random,&expected,sizeof(random)));
   memcpy(row,saved_row,48);memcpy((uint8_t *)sample.data,&(uint32_t){0x2440},4);
   C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!player_model.sound_borrowers);
   player_model.motion_owner=saved_motion_owner;
  }
  /* Evade and throw both use literal CC, with distinct clip pairs and frames. */
  for(unsigned throwing=0;throwing<2;throwing++)for(unsigned trial=0;trial<5;trial++){
   memcpy(player.bytes,saved_player,sizeof(saved_player));player_model.root=saved_root;
   work.room=throwing?0x105:0x103;work.phase569=2;
   const uint32_t state=throwing?0x11600u:0x10d00u;
   memcpy(player.bytes+0x2f4,&(uint32_t){trial==2?state&0xffffu:state},4);
   memcpy(player.bytes+0x2fe,&(uint16_t){0x100},2);
   memcpy(player.bytes+0x418,&(uint32_t){0},4);store(player.bytes+0x430,throwing?10:3);store(player.bytes+0x41c,-1);
   store(player.bytes+0x444,1);store(player.bytes+0x3a8,1);store(player.bytes+0x5a8,1);
   C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
   gh_game_mt_seed_0030f2b0(&random,123);expected=random;
   gh_frame_random frame_random={.auxiliary_word=103,.policy=GH_FRAME_CHOP_REFERENCE},frame_expected=frame_random;
   square4_sequence_sound sink={.source=&source};
   gh_actor_motion sequence={.b={.model=&player_model,.resource=player_data,.resource_bytes=player_bytes,
    .work=&work,.sound=square4_sequence_consumer,.sound_context=&sink,.sequence_random=&frame_random},
    .sequence_offset=word(player_data+(throwing?0x368:0x1b4)),.blend_frames=trial==3?2:3,.bound=1,.complete=1,.sequence_valid=1};
   C(!gh_motion_open_mtb3(player_data,player_bytes,trial==4?combos[0].mtb:word(player_data+(throwing?0x364:0x1ac)),&sequence.motion));
   player_model.motion_owner=&sequence;
   if(trial==1)memcpy((uint8_t *)sample.data,&(uint32_t){0x2450},4);
   const unsigned before=submissions;uint32_t pc=0;
   gh_actor_motion_status status=gh_actor_motion_sequence_002c7fd0(&sequence,1,GH_STATIC_BINARY32_REFERENCE,&pc);
   C(sink.calls==1&&!sink.request.bank&&sink.request.program==0xcc&&!sink.request.sequence_record_index&&
     word(sink.request.sequence_record)==(throwing?0xcc000au:0xcc0003u)&&submissions==before);
   if(trial){
    C(status==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x35fc&&!sink.handle&&sequence.sequence_pending==4);
    if(trial==1){
     memcpy((uint8_t *)sample.data,&(uint32_t){0x2440},4);
     status=gh_actor_motion_sequence_002c7fd0(&sequence,1,GH_STATIC_BINARY32_REFERENCE,&pc);
     C(sink.calls==2);
    }
   }
   if(trial<2){
    C(!status&&sink.handle&&!sequence.sequence_pending&&!gh_se_voice_update(voices));
    gh_se_voice_info info;
    C(!gh_se_voice_query(voices,sink.handle,&info)&&info.native_voice&&info.bank==3&&info.program==4&&
      info.sample_slot==4&&info.rate==11025&&submissions==before+1&&submitted[before].frames>raw_frames);
   }
   C(!memcmp(&frame_random,&frame_expected,sizeof(frame_random))&&!memcmp(&random,&expected,sizeof(random)));
   C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!player_model.sound_borrowers);
   player_model.motion_owner=saved_motion_owner;
  }
  puts("PASS original PL00 1B4/368 literal CC to PL04 PCM, sample retry, state/blend/MOT rejection and unchanged random");
  player_model.root=saved_root;memcpy(player.bytes,saved_player,sizeof(saved_player));work.phase569=saved_phase;
  memcpy((uint8_t *)&work+0x5e4,&saved_work_flags,4);control.flags_ac=saved_ac;control.flags_b0=saved_b0;
  puts("PASS R100/R102/R103 skills4/10/29/37 original SEQs CA%4 -> CC, real PL00 descriptor/PCM, R103 second SEQ pointer, owner/row/direct exclusions, one frame-Rnd byte and sample retry/deferred update");
 }
 const struct {uint32_t state;int16_t request,bank,selected;unsigned slot,rate,variant;} roulette_cues[]={
  {0x00012b00,0xcc,3,4,4,11025,0},{0x00012b00,0xcd,3,5,5,11025,0},
  {0x00012b00,4,0,4,16,48000,0},{0x00012b00,0x46,0,0x46,47,14000,0},
  {0x00012b00,0x46,0,0x47,48,14000,1},{0x00012b00,0x29,0,0x29,30,16000,0},
  {0x00012300,0xe4,3,0x1c,25,11025,0},{0x00012300,0xe3,3,0x1b,24,11025,0},
  {0x00012300,0xe2,3,0x1a,23,11025,0},{0x00012300,0x3f,0,0x3f,43,22050,0},
  {0x00012300,0x120,0,0x120,146,16000,0},{0x00012300,8,0,8,3,16000,0},
  {0x00012300,0x29,0,0x29,30,16000,0},{0x00012300,0x46,0,0x46,47,14000,0},
  {0x00012300,0x46,0,0x47,48,14000,1},
  {0x00012000,0xe2,3,0x1a,23,11025,0},{0x00012000,0x1c,0,0x1c,21,16000,0}
 };
 const uint32_t old_work_flags=word((uint8_t *)&work+0x5e4),
   old_sound_ac=control.flags_ac,old_sound_b0=control.flags_b0;
 for(unsigned i=0;i<sizeof(roulette_cues)/sizeof(roulette_cues[0]);++i){
  work.room=roulette_cues[i].state==0x00012000?0x103:0x100;
  memcpy(player.bytes+0x2f4,&roulette_cues[i].state,4);
  memcpy(player.bytes+0x3ac,&(uint16_t){0x100},2);store(player.bytes+0x5a8,1);
  memcpy((uint8_t *)&work+0x5e4,&old_work_flags,4);control.flags_ac=old_sound_ac;control.flags_b0=old_sound_b0;
  check_original_ses_row(registry,roulette_cues[i].bank?pl00_ses:core_ses,
    roulette_cues[i].bank?pl00_ses_size:core_ses_size,roulette_cues[i].bank,roulette_cues[i].selected);
  gh_game_mt_seed_0030f2b0(&random,roulette_cues[i].variant?1:2);expected=random;
  if(roulette_cues[i].request==0x46){uint32_t roll;C(!gh_game_mt_next_0030f348(&expected,&roll)&&(roll&1u)==roulette_cues[i].variant);}
  C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
  gh_motion_sound_request cue={.model=&player_model,.actor=&player,.bank=0,.program=roulette_cues[i].request};
  uint32_t handle=0;frontier=0;const unsigned before=submissions;
  gh_actor_motion_status status=gh_actor_attached_sound_motion(&source,&cue,&handle,&frontier);
  if(status)fprintf(stderr,"R100 Roulette cue=%u request=%X status=%d pc=%08X\n",i,cue.program,status,frontier);
  C(!status&&handle&&!frontier&&!memcmp(&random,&expected,sizeof(random)));
  gh_voice_status update=gh_se_voice_update(voices);
  if(update)fprintf(stderr,"R100 Roulette update cue=%u status=%d pc=%08X\n",i,update,gh_se_voice_frontier(voices));
  C(!update);
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&
    info.bank==roulette_cues[i].bank&&info.program==roulette_cues[i].selected&&
    info.sample_slot==roulette_cues[i].slot&&info.rate==roulette_cues[i].rate&&
    submissions==before+1&&submitted[before].frames&&!memcmp(&random,&expected,sizeof(random)));
  if(cue.program==4)C(submitted[before].channels==2&&submitted[before].frames==225044&&
    submitted[before].hash==wall_stereo_hash&&info.channel>=48&&info.channel<=50);
  else C(submitted[before].channels==1);
  if(cue.program==0xcc||cue.program==0xcd||cue.program==0x29){
   /* A subsequent idle C1 must leave the active player voice attached. */
   const uint32_t original_gain=scene.ratios60[1];
   work.room=0x200;
   memcpy(player.bytes+0x2f4,&(uint32_t){0x10000},4);
   memcpy((uint8_t *)&work+0x5e4,&(uint32_t){old_work_flags|0x08000000u},4);
   scene.ratios60[1]=0x3f666666u;
   const unsigned prior_gain=gain_updates,prior_pitch=pitch_updates;
   C(!gh_se_voice_update(voices)&&gain_updates==prior_gain+1&&pitch_updates==prior_pitch&&
     submissions==before+1&&!memcmp(&random,&expected,sizeof(random)));
   gh_se_voice_info faded;
   C(!gh_se_voice_query(voices,handle,&faded)&&faded.native_voice==info.native_voice&&
     faded.level_q14<info.level_q14&&faded.pitch_q12==info.pitch_q12);
   scene.ratios60[1]=original_gain;
  }
  if(cue.program==0x29||cue.program==0x46){
   /* Only existing active voices follow the original global wheel mix bits. */
   control.flags_ac|=0x400000u;control.flags_b0|=0x400000u;
   memcpy((uint8_t *)&work+0x5e4,&(uint32_t){old_work_flags|0x08000000u},4);
   store(player.bytes+0x5a8,.1f);
   const unsigned gains_before=gain_updates;
   C(!gh_se_voice_update(voices)&&gain_updates>gains_before&&submissions==before+1);
  }
  C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!player_model.sound_borrowers);
 }
 /* These newly admitted requests retain fresh typed PLAYER and exact phase
  * guards. CD's pre-existing PLAYER descriptor policy remains unchanged. */
 const unsigned roulette_negative_cues[]={0,2,6,7,8,10,15};
 for(unsigned i=0;i<sizeof(roulette_negative_cues)/sizeof(roulette_negative_cues[0]);++i){
  const unsigned which=roulette_negative_cues[i];
  for(unsigned bad=0;bad<6;++bad){
   work.room=roulette_cues[which].state==0x00012000?0x103:0x100;
   memcpy(player.bytes+0x2f4,&roulette_cues[which].state,4);
   memcpy(player.bytes+0x2fe,&(uint16_t){0x100},2);store(player.bytes+0x5a8,1);
   player_model.root.original_vtable214=0x41d220;
   memcpy(player.bytes+0x3ac,&(uint16_t){0x100},2);
   memcpy((uint8_t *)&work+0x5e4,&old_work_flags,4);control.flags_ac=old_sound_ac;control.flags_b0=old_sound_b0;
   if(bad==0)work.room=0x101;
   if(bad==1)memcpy(player.bytes+0x2fe,&(uint16_t){0x202},2);
   if(bad==2)player_model.root.original_vtable214=0x4479c8;
   if(bad==3)player.bytes[0x2f6]=0;
   if(bad==4)player.bytes[0x2f7]=1;
   if(bad==5)memcpy(player.bytes+0x2f4,&(uint32_t){0x00010000},4);
   C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
   gh_motion_sound_request cue={.model=&player_model,.actor=&player,.bank=0,.program=roulette_cues[which].request};
   uint32_t handle=0;frontier=0;const unsigned before=submissions;expected=random;
   gh_actor_motion_status status=gh_actor_attached_sound_motion(&source,&cue,&handle,&frontier);
   if(status!=GH_ACTOR_MOTION_UNSUPPORTED||!frontier)
    fprintf(stderr,"R100 Roulette negative cue=%u bad=%u status=%d pc=%08X\n",which,bad,status,frontier);
   C(status==GH_ACTOR_MOTION_UNSUPPORTED&&!handle&&frontier&&submissions==before&&
     !memcmp(&random,&expected,sizeof(random)));
   C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!player_model.sound_borrowers);
  }
 }
 player_model.root.original_vtable214=0x41d220;memcpy(player.bytes+0x2fe,&(uint16_t){0x100},2);
 memcpy((uint8_t *)&work+0x5e4,&old_work_flags,4);control.flags_ac=old_sound_ac;control.flags_b0=old_sound_b0;
 /* Actual OMDF model plus the typed item root used by 2923E8/1C2408.
  * Only the sound transport is recorded; no item lifecycle is fabricated. */
 work.room=0x100;
 size_t omdf_size;uint8_t *omdf=read_file(disc,"om/omdf.dat",&omdf_size);
 gh_bundle omdf_bundle;gh_bundle_entry omdf_md,omdf_tm3;
 C(omdf_size==5472&&!gh_bundle_open(omdf,omdf_size,&omdf_bundle)&&
   !gh_bundle_find(&omdf_bundle,"MD",0,&omdf_md)&&!gh_bundle_find(&omdf_bundle,"TM3",0,&omdf_tm3));
 uint8_t item_raw[0x690]={0};gh_title_player_view item_view;
 C(!gh_game_object_construct_002a7338(item_raw,sizeof(item_raw),&item_view));
 item_view.original_vtable214=0x429b88;memcpy(item_raw+0x2fe,&(uint16_t){0x3df},2);
 gh_actor_model item_model={0};
 C(!gh_actor_model_bind_packet_inputs(&item_model,heap,&fog)&&
   !gh_actor_model_initialize_00149738(&item_model,&item_view,&work,&pools,&omdf_md,&omdf_tm3,
      0,1,GH_STATIC_BINARY32_REFERENCE,&original)&&original);
 memcpy(item_view.alias_f0,anchor,sizeof(anchor));store(item_raw+0x5a8,1);
 check_original_ses_row(registry,core_ses,core_ses_size,0,0xfa);
 check_original_ses_row(registry,core_ses,core_ses_size,0,0xfc);
 check_original_ses_row(registry,pl00_ses,pl00_ses_size,3,0x17);
 check_program(registry,3,0x17,21,11025,5208);
 const int16_t pickup_rooms[]={0x100,0x101,0x102,0x105};
 for(unsigned room=0;room<sizeof(pickup_rooms)/sizeof(pickup_rooms[0]);++room){
  work.room=pickup_rooms[room];
  for(unsigned collect=0;collect<2;++collect){
   item_raw[0x2f6]=collect?4:0;
   C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
   gh_motion_sound_request cue={.model=&item_model,.actor=&item_view,.bank=0,.program=(int16_t)(collect?0xfc:0xfa)};
   uint32_t handle=0;frontier=0;const unsigned before=submissions;expected=random;
   C(!gh_actor_attached_sound_motion(&source,&cue,&handle,&frontier)&&handle&&!frontier);
   uint32_t duplicate=99;
   C(!gh_actor_attached_sound_motion(&source,&cue,&duplicate,&frontier)&&!duplicate&&!frontier);
   C(!gh_se_voice_update(voices));gh_se_voice_info info;
   C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&info.bank==0&&
     info.program==cue.program&&info.sample_slot==(collect?124u:122u)&&info.rate==16000&&
     info.adsr2==0x5fc0&&submissions==before+1&&submitted[before].channels==1&&
     submitted[before].frames>(collect?21700u:21056u)&&!memcmp(&random,&expected,sizeof(random)));
   C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!item_model.sound_borrowers);
  }
 }
 for(unsigned collect=0;collect<2;++collect){
  for(unsigned bad=0;bad<(collect?5u:4u);++bad){
   work.room=0x100;item_view.size=sizeof(item_raw);item_model.root.size=sizeof(item_raw);
   item_model.root.original_vtable214=0x429b88;memcpy(item_raw+0x2fe,&(uint16_t){0x3df},2);
   item_raw[0x2f6]=collect?4:0;
   if(bad==0)work.room=0x104;
   if(bad==1)memcpy(item_raw+0x2fe,&(uint16_t){0x3dd},2);
   if(bad==2)item_model.root.original_vtable214=0x41d220;
   if(bad==3)item_view.size=item_model.root.size=sizeof(item_raw)-1;
   if(bad==4)item_raw[0x2f6]=3;
   C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
   gh_motion_sound_request cue={.model=&item_model,.actor=&item_view,.bank=0,.program=(int16_t)(collect?0xfc:0xfa)};
   uint32_t handle=0;frontier=0;const unsigned before=submissions;expected=random;
   C(gh_actor_attached_sound_motion(&source,&cue,&handle,&frontier)==GH_ACTOR_MOTION_UNSUPPORTED&&
     !handle&&frontier==0x2cbf78&&submissions==before&&!memcmp(&random,&expected,sizeof(random)));
   C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!item_model.sound_borrowers);
  }
 }
 item_view.size=item_model.root.size=sizeof(item_raw);item_model.root.original_vtable214=0x429b88;
 memcpy(item_raw+0x2fe,&(uint16_t){0x3df},2);work.room=0x100;
 /* 12C708 grants 600 before the player cue. Check both the item
  * and player submissions in R105, retaining a non-pickup room. */
 for(unsigned trial=0;trial<9;++trial){
  work.room=trial==4?0x104:trial>=7?0x105:0x100;player_model.root.original_vtable214=trial==5?0x4479c8:0x41d220;
  memcpy(player.bytes+0x2fe,&(uint16_t){trial==6?0x202:0x100},2);
  memcpy(player.bytes+0x5fc,&(uint32_t){trial==7?599:600},4);store(player.bytes+0x5a8,1);
  const int item_cue=trial<3;item_raw[0x2f6]=4;
  C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
  gh_motion_sound_request cue={.model=item_cue?&item_model:&player_model,.actor=item_cue?&item_view:&player,
    .bank=0,.program=(int16_t)(item_cue?0xfc:0xdf)};
  gh_sound_span sample,tail;const int16_t actual_bank=item_cue?0:3,slot=item_cue?124:21;
  C(!gh_audio_sample_at(registry,actual_bank,slot,&sample,&tail)&&sample.size==16);
  const uint32_t original_offset=word(sample.data);
  if(trial==1||trial==2)memcpy((uint8_t *)sample.data,&(uint32_t){original_offset+16},4);
  uint32_t handle=0;frontier=0;const unsigned before=submissions;expected=random;
  gh_actor_motion_status status=gh_actor_attached_sound_motion(&source,&cue,&handle,&frontier);
  if(trial==1||(trial>=4&&trial<8)){
   C(status==GH_ACTOR_MOTION_UNSUPPORTED&&!handle&&frontier==0x35fc&&submissions==before);
   if(trial==1)memcpy((uint8_t *)sample.data,&original_offset,4);
  }else{
   if(trial==2){
    C(status==GH_ACTOR_MOTION_UNSUPPORTED&&!handle&&frontier==0x35fc);
    memcpy((uint8_t *)sample.data,&original_offset,4);
    C(!gh_actor_attached_sound_motion(&source,&cue,&handle,&frontier)&&handle&&!frontier);
   }else C(!status&&handle&&!frontier);
   C(!gh_se_voice_update(voices));gh_se_voice_info info;
   C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&
     info.bank==actual_bank&&info.program==(item_cue?0xfc:0x17)&&info.sample_slot==(unsigned)slot&&
     info.rate==(item_cue?16000u:11025u)&&info.adsr2==(item_cue?0x5fc0:0x5fcb)&&
     submissions==before+1&&submitted[before].frames>(item_cue?21700u:5208u));
  }
  C(!memcmp(&random,&expected,sizeof(random)));
  C(!gh_actor_attached_sound_abort(&source)&&stops==submissions&&!item_model.sound_borrowers&&!player_model.sound_borrowers);
 }
 player_model.root.original_vtable214=0x41d220;memcpy(player.bytes+0x2fe,&(uint16_t){0x100},2);work.room=0x100;
 C(!gh_actor_model_release(&item_model));free(omdf);
 puts("PASS actual OMDF R100/R101/R102 FA/FC and PLAYER DF: original SES/PCM, no MT, typed/phase/bounds/timer exclusions and sample tamper/retry");
 /* OMC1 can be collected while releasing Heat in R102. Its D3 cue
  * is the same player row as R103 healing and key cards. */
 const uint32_t saved_d3_state=word(player.bytes+0x2f4);
 const uint32_t saved_boost=word(player.bytes+0x5fc);
 static const struct {int16_t room,request;unsigned slot,sample,offset;} pickups[]={
  {0x103,0xd3,11,11,0x1c890},{0x102,0xd3,11,11,0x1c890},{0x200,0xd3,11,11,0x1c890},
  {0x105,0xd4,12,12,0x1baf0},{0x100,0xdc,20,18,0x1ef30},{0x104,0xd2,10,10,0x1dc60},
  {0x101,0xdf,23,21,0x21d30},{0x103,0xdf,23,21,0x21d30}
 };
 for(unsigned trial=0;trial<sizeof(pickups)/sizeof(*pickups);trial++){
 const unsigned slot=pickups[trial].slot,sample_slot=pickups[trial].sample;
 work.room=pickups[trial].room;
 if(pickups[trial].request==0xdf)memset(player.bytes+0x5fc,0,4);
 if(trial>=4)memcpy(player.bytes+0x2f4,&(uint32_t){0x00010b00},4);
 if(trial==3)memcpy(player.bytes+0x2f4,&(uint32_t){0x00010101},4);
 if(trial==1)memcpy(player.bytes+0x2f4,&(uint32_t){0x00010800},4);
 check_original_ses_row(registry,pl00_ses,pl00_ses_size,3,slot);
 C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
 {
  gh_motion_sound_request cue={.model=&player_model,.actor=&player,.bank=0,.program=pickups[trial].request};
  gh_sound_span sample,tail;
  C(!gh_audio_sample_at(registry,3,sample_slot,&sample,&tail)&&sample.size==16&&
    word(sample.data)==pickups[trial].offset);
  const uint32_t sample_offset=word(sample.data),wrong_offset=sample_offset+16;
  const unsigned before=submissions;
  uint32_t handle=0;
  expected=random;
  memcpy((uint8_t *)sample.data,&wrong_offset,sizeof(wrong_offset));
  C(gh_actor_attached_sound_motion(&source,&cue,&handle,&frontier)==GH_ACTOR_MOTION_UNSUPPORTED&&
    !handle&&frontier==0x35fc&&submissions==before);
  memcpy((uint8_t *)sample.data,&sample_offset,sizeof(sample_offset));
  C(!gh_actor_attached_sound_motion(&source,&cue,&handle,&frontier)&&handle&&!frontier);
  C(!gh_se_voice_update(voices));
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&
    info.bank==3&&info.program==(int)slot&&info.sample_slot==sample_slot&&info.rate==11025&&
    submissions==before+1&&submitted[before].channels==1&&submitted[before].frames>0&&
    !memcmp(&random,&expected,sizeof(random)));
 }
 C(!gh_actor_attached_sound_abort(&source)&&!player_model.sound_borrowers);
 memcpy(player.bytes+0x2f4,&saved_d3_state,4);
 memcpy(player.bytes+0x5fc,&saved_boost,4);
 }
 work.room=0x100;
 /* Actual playerD01 binds original EM20 row1DA0 through 23A300(arg0F).
  * Authenticate that source SEQ, then exercise the real PL00 voice owner. */
 size_t held_data_size;uint8_t *held_data=read_file(disc,"em/em20.dat",&held_data_size);
 C(held_data_size==1240192&&word(held_data+0x1da0)==0x129dc0&&word(held_data+0x1da4)==0x12c6c0&&
   !memcmp(held_data+0x12c6c0,"SEQ\0",4)&&word(held_data+0x12c6cc)==0x00020020&&
   !memcmp(held_data+0x12c6e0,(uint8_t[]){3,0,0xd1,0,0,0,0,0,0,0,0,0,
        38,0,0x1c,1,0,0,0,0,0,0,0,0},24));
 const size_t held_root_size=player_model.root.size,held_view_size=player.size;
 const struct {int16_t request,bank,program;unsigned slot,rate,offset,adsr;} held_cues[]={
   {0xd1,3,9,9,11025,0xeaf0,0x5fcb},{0x11c,0,0x11c,142,16000,0xcde10,0x5fc0},
   {0xd6,3,14,13,11025,0x8d80,0x5fcb}};
 for(unsigned held_case=0;held_case<5;++held_case){
  const unsigned which=held_case>=3?2:held_case;
  const uint32_t held_state=held_case==4?0x00030801u:held_case==3?0x00010a01u:0x00010d01u;
  check_original_ses_row(registry,held_cues[which].bank?pl00_ses:core_ses,
    held_cues[which].bank?pl00_ses_size:core_ses_size,held_cues[which].bank,held_cues[which].program);
  for(unsigned trial=0;trial<(held_case>=3?13u:which==2?12u:11u);++trial){
   work.room=held_case==4?0x102:0x100;player_model.root.size=held_root_size;player.size=held_view_size;
   player_model.root.original_vtable214=0x41d220;memcpy(player.bytes+0x2fe,&(uint16_t){0x100},2);
   memcpy(player.bytes+0x214,&(uint32_t){0x41d220},4);
   memcpy(player.bytes+0x2f4,&held_state,4);store(player.bytes+0x5a8,1);
   memcpy(player.bytes+0x54a,&(uint16_t){which==2?0u:1u},2);
   if(trial==3)work.room=0x101;
   if(trial==4)memcpy(player.bytes+0x2f4,&(uint32_t){0x00010b01},4);
   if(trial==5)player.bytes[0x2f6]=0;
   if(trial==6)player.bytes[0x2f6]=2;
   if(trial==7)player.bytes[0x2f7]=1;
   if(trial==8)memcpy(player.bytes+0x2fe,&(uint16_t){0x202},2);
   if(trial==9)player_model.root.original_vtable214=0x4479c8;
   if(trial==10)player_model.root.size=player.size=0x165f;
   if(trial==11)memcpy(player.bytes+0x54a,&(uint16_t){1},2);
   if(trial==12)memcpy(player.bytes+0x214,&(uint32_t){0x41d228},4);
   C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
   gh_sound_span sample,tail;C(!gh_audio_sample_at(registry,held_cues[which].bank,held_cues[which].slot,&sample,&tail)&&sample.size==16);
   C(word(sample.data)==held_cues[which].offset&&word(sample.data+4)==held_cues[which].rate);
   if(trial==1)memcpy((uint8_t *)sample.data,&(uint32_t){held_cues[which].offset+16},4);
   gh_motion_sound_request cue={.model=&player_model,.actor=&player,.bank=0,.program=held_cues[which].request};
   uint32_t handle=0;frontier=0;expected=random;const unsigned before=submissions;
   gh_actor_motion_status status=gh_actor_attached_sound_motion(&source,&cue,&handle,&frontier);
   /* Original11C348/A01 and11BAF8/0801 phase3 use the same global D6
    * cue. Keep the actual R102 caller and an independent room. */
   const int other_room_lethal_catch=trial==3;
   if(trial>=3&&!other_room_lethal_catch){
    C(status==GH_ACTOR_MOTION_UNSUPPORTED&&!handle&&frontier==(which==1?0x2cbf78u:0x35fcu)&&submissions==before);
   }else{
    if(trial==1){
     C(status==GH_ACTOR_MOTION_UNSUPPORTED&&!handle&&frontier==0x35fc&&submissions==before);
     memcpy((uint8_t *)sample.data,&held_cues[which].offset,4);
     C(!gh_actor_attached_sound_motion(&source,&cue,&handle,&frontier)&&handle&&!frontier);
    }else C(!status&&handle&&!frontier);
    uint32_t duplicate=0;
    C(!gh_actor_attached_sound_motion(&source,&cue,&duplicate,&frontier)&&!frontier);
    C(which==1?!duplicate:(duplicate&&duplicate!=handle));
    C(!gh_se_voice_update(voices));gh_se_voice_info info;
    C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&info.bank==held_cues[which].bank&&
      info.program==held_cues[which].program&&info.sample_slot==held_cues[which].slot&&info.rate==held_cues[which].rate&&
      info.adsr2==held_cues[which].adsr&&submissions==before+(which==1?1u:2u));
    printf("PLAYER %s request%03X selected%d/%02X PCM%zu\n",held_case==4?"0801phase3":held_case==3?"A01":"D01",cue.program,info.bank,info.program,submitted[before].frames);
   }
   C(!memcmp(&random,&expected,sizeof(random)));
   C(!gh_actor_attached_sound_abort(&source)&&!player_model.sound_borrowers&&stops==submissions);
  }
 }
 player_model.root.size=held_root_size;player.size=held_view_size;player_model.root.original_vtable214=0x41d220;
 memcpy(player.bytes+0x214,&(uint32_t){0x41d220},4);
 memcpy(player.bytes+0x2fe,&(uint16_t){0x100},2);work.room=0x100;
 for(unsigned variant=0;variant<3;++variant){
  memcpy(player.bytes+0x2f4,&(uint32_t){0x00010d01},4);memcpy(player.bytes+0x54a,&(uint16_t){1},2);
  uint32_t roll;for(unsigned seed=1;;++seed){gh_game_mt_seed_0030f2b0(&random,seed);expected=random;
   C(!gh_game_mt_next_0030f348(&expected,&roll));if(roll%3==variant)break;}
  check_original_ses_row(registry,pl00_ses,pl00_ses_size,3,(int16_t)(15+variant));
  C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
  gh_motion_sound_request cue={.model=&player_model,.actor=&player,.bank=0,.program=0xd7};
  uint32_t handle=0;frontier=0;const unsigned before=submissions;
  C(!gh_actor_attached_sound_motion(&source,&cue,&handle,&frontier)&&handle&&!frontier&&!gh_se_voice_update(voices));
  gh_se_voice_info info;C(!gh_se_voice_query(voices,handle,&info)&&info.bank==3&&info.program==(int)(15+variant)&&
    info.native_voice&&submissions==before+1&&!memcmp(&random,&expected,sizeof(random)));
  C(!gh_actor_attached_sound_abort(&source)&&!player_model.sound_borrowers&&stops==submissions);
 }
 free(held_data);
 puts("PASS actual playerD01 D1/11C/HP0D6 and corrected R100 A01 HP0D6 original SES/PCM,35 identity/HP exclusions, sample retry,0MT and age semantics; existing aliveD7 three variants preserve one MT");
 free(pl00_ses);free(core_ses);
 puts("PASS R100 original Roulette 114608/112A48 complete SEQ cues, CC/CD, CORE04 loop PCM, CORE46 MT, active slow mix and 36 fresh-origin exclusions");
 C(!gh_actor_model_release(&player_model));
 free(player_data);

 check_r103_em03_core7c(disc,heap,registry,&mix,&binding);

 /* Actual R102 stamp16 and R100 stamp5 share ownEM02 row3E4/frame7.
  * Each registered factory keeps its own dependency-loaded SES/PCM. */
 for(unsigned em03=0;em03<2;++em03){
  C(stops==submissions);
  check_registered_om35d_voice(disc,registry,&control,&scene,&work,&room_bundle);
   if(!em03)check_registered_om363_ground_voice(disc,registry,&control,&scene,&work,&room_bundle,&selected_room);
 check_registered_e2_spawn_voice(disc,registry,&control,&scene,&room_bundle);
 check_registered_em27_room363_voice(disc,registry,&control,&scene,&room_bundle);
 C(!gh_enemy_se_banks_destroy(banks));
  C(!gh_enemy_se_banks_from_startup(&bank_bind,&banks));
  work.room=em03?0x100:0x102;
  int32_t occupied=-1,recovery_bank=-1;
  C(!gh_enemy_se_request_002cb278(banks,&work,em03?0x200:0x203,&occupied)&&occupied==1);
  int recovery_ready=0;
  for(unsigned i=0;i<16&&!recovery_ready;++i)
   C(!gh_dvd_pump(&dvd)&&!gh_enemy_se_banks_update_002cf440(banks)&&
     !gh_enemy_se_ready_002cb778(banks,occupied,&recovery_ready));
  C(recovery_ready&&!gh_enemy_se_request_002cb278(banks,&work,em03?0x203:0x200,&recovery_bank)&&recovery_bank==7);
  recovery_ready=0;
  for(unsigned i=0;i<16&&!recovery_ready;++i)
   C(!gh_dvd_pump(&dvd)&&!gh_enemy_se_banks_update_002cf440(banks)&&
     !gh_enemy_se_ready_002cb778(banks,recovery_bank,&recovery_ready));
  C(recovery_ready);
  size_t rbytes,sbytes;uint8_t *rdata=read_file(disc,em03?"st1/r100.dat":"st1/r102.dat",&rbytes),
   *sesdata=read_file(disc,em03?"se/em03.ses":"se/em00.ses",&sbytes);
  gh_bundle rb;gh_bundle_entry re;gh_game_prepare rp={0};gh_room_state rr;
  gh_game_scene_tables rt={0};gh_room_pools rpool={0};uint8_t rstop=1;
  gh_em_scene_placements place={.stop_flag=&rstop};
  C(!gh_bundle_open(rdata,rbytes,&rb)&&!gh_bundle_find(&rb,"EMS",0,&re)&&
    !gh_game_prepare_002a5d40(&rp,(gh_core_save_view){0},work.room,&game_state)&&
    !gh_room_state_select_002bebc8(&rp,work.room,0,&rr)&&
    !gh_em_scene_bind_native_00294c68(&place,&rr,&re,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded&&
    !gh_scene_actors_0012e670(&rt,&rb)&&!gh_game_room_pools_initialize_002a5d80(&rpool,&rb,heap));
  unsigned rslot=0;
  for(;rslot<64;++rslot){
   int rspawn;int16_t rsaved;uint32_t pc=0;
   C(!gh_enemy_request_from_room_00294ca0(&rr,rslot,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&req,&rspawn,&rsaved,&pc));
   if(rspawn&&req.entry_number==(em03?5u:16u))break;
  }
  C(rslot<64&&req.object_kind==0x202&&req.dependency_kind==(em03?0x203u:0x200u)&&req.appearance==(em03?2u:0u));
  gh_game_init_state *ri=calloc(1,sizeof(*ri));C(ri);
  gh_game_init_state_initialize(ri);C(!gh_game_enemy_reset_00290230(ri));
  gh_stage_slots gs={0},rs={0};gh_game_objects *go,*ro;
  C(!gh_game_objects_create(&gs,0,&go)&&!gh_game_objects_create(&rs,1,&ro)&&
    !gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
  int added;C(!gh_game_objects_add_pinned_001fece0(ro,0x202,resource_bytes,em_bytes,&added)&&added&&
    !gh_game_objects_set_file_extent(ro,0x202,resource_bytes,em_bytes));
  uint8_t scenario=0,serial=255;gh_enemy_actor counter_actor={0};
  gh_enemy_entry *entry=&counter_actor.entry;
  gh_enemy_entry_bindings eb={.init=ri,.pools=&rpool,.global_objects=go,.room_objects=ro,.work=&work,
   .room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=&scenario,.factory_serial=&serial,
   .banks=banks,.policy=GH_STATIC_BINARY32_REFERENCE};
  const uint32_t sound_flags=word((uint8_t *)&work+0x5e4);
  memcpy((uint8_t *)&work+0x5e4,&(uint32_t){sound_flags|0x20000000u},4);
  C(gh_enemy_entry_002905d0(entry,&eb,&req,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&entry->published);
  memcpy((uint8_t *)&work+0x5e4,&sound_flags,4);
  if(!em03)verify_transform_deflect_f6(disc,&eb,registry,&binding);
  if(!em03)verify_registered_transform_spawn_voice(disc,&eb,registry,&binding);
  if(!em03)verify_registered_transform_frame2(disc,&eb,registry,&binding,&dvd);
  gh_actor_model *m=&entry->initialize.model.model;uint8_t *a=entry->object.view.bytes;
  C(gh_enemy_entry_model_is_registered(m)&&word(resource_bytes+0x3e8)==0x2092c0);
  if(!em03)check_registered_em00_parry_voices(disc,&eb,&rr,registry,&binding,&rt);
  if(!em03)check_registered_md1_lethal_core01(disc,&eb,&rr,registry,&binding,&rt);
  if(!em03){
   verify_registered_default_core7(entry,disc,registry,&binding,0);
   verify_registered_exchanged_core7(entry,disc,registry,&binding,&dvd);
  }
  verify_registered_default_grab134(entry,disc,registry,&binding,0);
  {
   /* Original default274238 CORE7C: actual registered MD0/MD1 and PCM transport. */
   C(gh_enemy_entry_model_is_default_counter(m));
   uint8_t *saved=malloc(m->root.size);C(saved);memcpy(saved,a,m->root.size);
   gh_sound_span programs,sys,samples,afd,sample,tail;
   C(!gh_audio_bank_views(registry,0,&programs,&sys,&samples,&afd));
   uint8_t *row=(uint8_t *)programs.data+word(programs.data+4)+0x7cu*48,saved_row[48];
   memcpy(saved_row,row,48);
   C(!gh_audio_sample_at(registry,0,84,&sample,&tail)&&word(sample.data)==0x38280&&word(sample.data+4)==20000);
   const uint32_t offset=word(sample.data);const gh_game_mt before_random=random;
   check_default_counter_callee(entry,registry,disc,&mix,&binding,&rt,(uint8_t *)sample.data);
   check_default_counter_hit(&counter_actor,registry,disc,&mix,&binding,&rt,(uint8_t *)sample.data);
   for(unsigned trial=0;trial<5;++trial){
    memcpy(a,saved,m->root.size);memcpy(a+0x2f4,&(uint32_t){0x01006900},4);
    m->native_identity=m;m->bound=1;entry->published=1;memcpy(row,saved_row,48);
    if(trial==1)m->native_identity=NULL;
    if(trial==2){entry->published=0;m->bound=0;}
    if(trial==3)row[16]^=1;
    if(trial==4)memcpy((uint8_t *)sample.data,&(uint32_t){offset+16},4);
    C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&rt));
    gh_motion_sound_request cue={.actor=&entry->object.view,.model=m,.bank=0,.program=0x7c};
    uint32_t handle=0,pc=0;const unsigned before=submissions;
    gh_actor_motion_status status=gh_actor_attached_sound_motion(&source,&cue,&handle,&pc);
    if(trial&&trial<4){
     if(!status||handle||!pc)fprintf(stderr,"CORE7C trial%u status%u handle%u pc%X\n",trial,(unsigned)status,handle,pc);
     C(status&&!handle&&pc&&submissions==before);
    }
    else{
     if(trial==4){
      C(status&&!handle&&pc==0x35fc&&submissions==before&&m->sound_borrowers==1);
      memcpy((uint8_t *)sample.data,&offset,4);
      /* Resume the retained request after the caller advances its phase. */
      a[0x2f6]=1;
      C(!gh_actor_attached_sound_motion(&source,&cue,&handle,&pc)&&handle&&!pc);
     }else C(!status&&handle&&!pc);
     C(!gh_se_voice_update(voices));gh_se_voice_info info;
     C(!gh_se_voice_query(voices,handle,&info)&&info.native_voice&&!info.pending&&
       info.sample_slot==84&&info.rate==20000&&submissions==before+1&&
       submitted[before].channels==1&&submitted[before].frames&&submitted[before].hash);
     printf("registered default dep%X CORE7C PCM%zu hash%016llX pause%u\n",req.dependency_kind,
       submitted[before].frames,(unsigned long long)submitted[before].hash,trial==4);
    }
    C(!memcmp(&random,&before_random,sizeof(random)));
    C(!gh_actor_attached_sound_abort(&source)&&!m->sound_borrowers);
   }
   m->native_identity=m;m->bound=1;entry->published=1;memcpy(a,saved,m->root.size);memcpy(row,saved_row,48);free(saved);
  }
  if(!em03)check_md0_combo5(entry,registry,voices,&source,&binding,&rt,(int16_t)recovery_bank);
  check_registered_finite_direct_voice(entry,disc,registry,voices,&source,&binding,&rt);
  check_registered_finite_centered_voice(entry,disc,registry,&source,&binding,&rt);
  check_registered_linked_turn_voice(entry,disc,registry,&source,&binding,&rt);
  check_registered_finite_fixed_spatial_voice(entry,disc,registry,&source,&binding,&rt);
  check_registered_finite_mapped_voice(entry,disc,registry,&source,&binding);
  check_registered_recoil_afd_voice(entry,disc,registry,&source,&binding,&rt);
  check_registered_long_grab_death_voice(entry,disc,registry,&binding,&rt);
  check_registered_long_grab_b4_voice(entry,disc,registry,&binding,&rt,&rr,&dvd);
  check_r104_registered_pair_voice(entry,disc,registry,&binding,&rt,&dvd);
  {
   /* Actual registered MD0/MD1, original253DE8 rows5E0/5E8 and their
    * real13-frame CORE B4 records. Recording transport proves submission,
    * never a device or audible event. */
   uint8_t *saved=malloc(m->root.size);C(saved);memcpy(saved,a,m->root.size);
   const gh_actor_motion *saved_owner=m->motion_owner;const int16_t saved_room=work.room;
   gh_sound_span programs,sys,samples,afd,sample,tail;
   C(!gh_audio_bank_views(registry,0,&programs,&sys,&samples,&afd));
   uint8_t *descriptor=(uint8_t *)programs.data+word(programs.data+4)+0xb4u*48,saved_descriptor[48];
   memcpy(saved_descriptor,descriptor,48);
   C(!gh_audio_sample_at(registry,0,108,&sample,&tail)&&word(sample.data)==0xe6d0&&word(sample.data+4)==16000);
   const uint32_t sample_offset=word(sample.data);const size_t extent=entry->resource.file_extent;
   const gh_model_view script=m->script;const gh_game_mt before_random=random;
   gh_adpcm_pcm raw={0};C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&raw)&&raw.frames==14196);
   const uint64_t raw_hash=pcm_hash(raw.samples,raw.frames);gh_audio_pcm_release(&raw);
   for(unsigned trial=0;trial<12;++trial){
    memcpy(a,saved,m->root.size);m->native_identity=m;entry->published=1;entry->resource.file_extent=extent;m->script=script;
    memcpy(descriptor,saved_descriptor,48);memcpy((uint8_t *)sample.data,&sample_offset,4);
    work.room=em03?0x107:0x105;memcpy(a+0x16c4,&(uint32_t){1},4);
    memcpy(a+0x2f4,&(uint32_t){0x00010701},4);memcpy(a+0x548,&(uint32_t){74},4);
    store(a+0x430,13);store(a+0x41c,-1);store(a+0x444,1);store(a+0x3a8,1);store(a+0x440,1);
    const size_t row=trial==1?0x5e8:0x5e0,mtb=word(resource_bytes+row),seq=word(resource_bytes+row+4);
    gh_frame_random frame={.auxiliary_word=103,.policy=GH_FRAME_CHOP_REFERENCE},before_frame=frame;
    square4_sequence_sound sink={.source=&source,.require_registered_proof=trial<2||trial==8||trial==9||trial==11,
      .check_fixed_duplicate=trial<2};
    gh_actor_motion sequence={.b={.model=m,.resource=resource_bytes,.resource_bytes=em_bytes,.work=&work,
      .sound=square4_sequence_consumer,.sound_context=&sink,.sequence_random=&frame},
      .sequence_offset=seq,.bound=1,.complete=1,.sequence_valid=1,.blend_frames=5};
    C(!gh_motion_open_mtb3(resource_bytes,em_bytes,mtb,&sequence.motion));m->motion_owner=&sequence;
    if(trial==2)m->native_identity=NULL;if(trial==3)entry->published=0;
    if(trial==4)entry->resource.file_extent--;if(trial==5)m->script.bytes++;
    if(trial==6)sequence.motion.offset+=4;if(trial==7)descriptor[16]^=1;
    if(trial==8)memcpy((uint8_t *)sample.data,&(uint32_t){sample_offset+16},4);
    C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&rt));
    uint32_t pc=0;const unsigned before=submissions;
    gh_actor_motion_status status;
    if(trial==10){gh_motion_sound_request direct={.actor=&entry->object.view,.model=m,.bank=0,.program=0xb4,.argument7=1};uint32_t handle=0;
     status=gh_actor_attached_sound_motion(&source,&direct,&handle,&pc);C(status&&!handle&&submissions==before);
    }else status=gh_actor_motion_sequence_002c7fd0(&sequence,1,GH_STATIC_BINARY32_REFERENCE,&pc);
    if((trial>=2&&trial<=7)||trial==10){C(status&&!sink.handle&&submissions==before);}
    else{
     if(trial==8){C(status&&pc==0x35fc&&!sink.handle&&sequence.sequence_pending==4&&submissions==before);
      memcpy((uint8_t *)sample.data,&sample_offset,4);memcpy(a+0x2f4,&(uint32_t){0x0102},4);
      C(!gh_actor_motion_sequence_002c7fd0(&sequence,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&sink.calls==2);
     }else C(!status&&!pc);
     gh_se_voice_info info;C(sink.handle&&!gh_se_voice_query(voices,sink.handle,&info)&&info.pending&&!info.native_voice&&
      info.bank==0&&info.program==0xb4&&info.sample_slot==108&&submissions==before&&m->sound_borrowers==1);
     if(trial==9||trial==11){
      memcpy(a+0x2f4,&(uint32_t){0x0102},4);
      if(trial==9)memcpy((uint8_t *)sample.data,&(uint32_t){sample_offset+16},4);else entry->resource.file_extent--;
      C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==before);
      memcpy((uint8_t *)sample.data,&sample_offset,4);entry->resource.file_extent=extent;
     }
     C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,sink.handle,&info)&&info.native_voice&&!info.pending&&
       info.sample_slot==108&&info.rate==16000&&submissions==before+1&&submitted[before].channels==1&&
       submitted[before].frames&&submitted[before].hash);
     printf("registered default dep%X row%zX B4 raw14196/%016llX submitted%zu/%016llX trial%u\n",req.dependency_kind,row,
       (unsigned long long)raw_hash,submitted[before].frames,(unsigned long long)submitted[before].hash,trial);
    }
    C(!memcmp(&random,&before_random,sizeof(random))&&!memcmp(&frame,&before_frame,sizeof(frame))&&!(word(a+0x548)>>16));
    m->native_identity=m;entry->published=1;entry->resource.file_extent=extent;m->script=script;
    C(!gh_actor_attached_sound_abort(&source)&&!m->sound_borrowers&&stops==submissions);
   }
   memcpy(a,saved,m->root.size);m->motion_owner=saved_owner;work.room=saved_room;
   memcpy(descriptor,saved_descriptor,48);memcpy((uint8_t *)sample.data,&sample_offset,4);free(saved);
  }
  if(!em03)for(unsigned profile=0;profile<2;++profile){
   /* Real EMS MD2 owner; the R100 tuple is a component constructor input. */
   gh_enemy_request amplified_request={0};unsigned slot=0;
   for(;slot<64;++slot){int spawn;int16_t saved;uint32_t pc=0;
    C(!gh_enemy_request_from_room_00294ca0(&rr,slot,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
      &amplified_request,&spawn,&saved,&pc));if(spawn&&amplified_request.entry_number==2)break;}
   C(slot<64&&amplified_request.dependency_kind==0x20a&&amplified_request.appearance==5);
   if(profile){work.room=0x100;amplified_request.entry_number=0;
    amplified_request.appearance=3;amplified_request.flags=0x04000000;}
   gh_enemy_entry amplified_entry={0};
   memcpy((uint8_t *)&work+0x5e4,&(uint32_t){sound_flags|0x20000000u},4);
   C(gh_enemy_entry_002905d0(&amplified_entry,&eb,&amplified_request,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&amplified_entry.published);
   memcpy((uint8_t *)&work+0x5e4,&sound_flags,4);
   gh_actor_model *am=&amplified_entry.initialize.model.model;uint8_t *raw=amplified_entry.object.view.bytes;
   C(gh_enemy_entry_model_is_registered(am)&&amplified_entry.resource.bytes==resource_bytes);
   if(!profile)check_registered_finite_sequence_voice(&amplified_entry,disc,registry,voices,&source,&binding,&rt,&dvd);
   const gh_enemy_request saved_request=amplified_entry.request;
   const gh_object_view saved_amplified_resource=amplified_entry.resource;
   const uint32_t saved_amplified_vtable=am->root.original_vtable214;
   uint8_t *saved=malloc(am->root.size);C(saved);memcpy(saved,raw,am->root.size);
   const size_t critical_elf_size=(size_t)gh_disc_boot_elf_size(disc);
   uint8_t *critical_elf=malloc(critical_elf_size);C(critical_elf&&
      !gh_disc_read_boot_elf(disc,0,critical_elf,critical_elf_size));
   const uint64_t critical_hash=core_sequence_hash(registry,disc,critical_elf,critical_elf_size,26,3,130514);
   free(critical_elf);
   size_t core_size;uint8_t *core=read_file(disc,"se/core.ses",&core_size);
   check_original_ses_row(registry,core,core_size,0,1);check_original_ses_row(registry,core,core_size,0,0x121);
   gh_sound_span sample,tail;C(!gh_audio_sample_at(registry,0,147,&sample,&tail)&&sample.size==16&&
      word(sample.data)==0x176d0&&word(sample.data+4)==20000&&word(sample.data+8)==0x5fc080ff);
   const uint32_t original_offset=word(sample.data);unsigned positives=0,negatives=0;
   C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&rt));
   for(unsigned fall=0;fall<2;++fall)for(unsigned pcm=0;pcm<2;++pcm)for(unsigned bad=0;bad<11;++bad){
    /* CORE01/0101 was already accepted by its prior legacy profile. */
    if(!fall&&!pcm&&bad)continue;
    memcpy(raw,saved,am->root.size);amplified_entry.resource=saved_amplified_resource;amplified_entry.request=saved_request;am->native_identity=am;am->root.original_vtable214=saved_amplified_vtable;work.room=profile?0x100:0x102;
    memcpy(raw+0x2f4,&(uint32_t){fall?0x0701u:0x0101u},4);memcpy(raw+0x3ac,&(uint16_t){profile?0x8900:0x900},2);
    memcpy(raw+0x17b4,&(uint32_t){fall?24u:6u},4);memcpy(raw+0x54a,&(uint16_t){fall?100u:124u},2);
    store(raw+0x5a8,1);store(raw+0x430,7);store(raw+0x41c,-1);store(raw+0x444,1);store(raw+0x3a8,1);store(raw+0x440,1);
    if(bad==1)am->native_identity=NULL;
    if(bad==2)amplified_entry.request.entry_number=3;
    if(bad==3)memcpy(raw+0x3ac,&(uint16_t){0x800},2);
    if(bad==4)raw[0x2f6]=1;
    if(bad==5)raw[0x2f7]=1;
    if(bad==6)memcpy(raw+0x17b4,&(uint32_t){3},4);
    if(bad==7)am->root.original_vtable214^=1u;
    if(bad==8)amplified_entry.request.dependency_kind=0x200;
    gh_motion_sound_request cue={.actor=&amplified_entry.object.view,.model=am,.bank=0,.program=pcm?0x121:1};
    if(bad==10)work.room=0x105; /* Original271810 has no room branch. */
    if(bad==9)cue.sequence_record_index=1; /* Claimed but unauthenticated SEQ. */
    C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&rt));
    const gh_game_mt before_random=random;const unsigned before=submissions;uint32_t handle=0,pc=0;
    const gh_actor_motion_status status=gh_actor_attached_sound_motion(&source,&cue,&handle,&pc);
    /* Finite PCM capability is independent of AI phase/SEQ bits/power/room.
     * The distinct CORE01 AFS producer retains its original narrow contract. */
    if(!bad||bad==10||(pcm&&bad>=3&&bad<=6)){
     if(status||!handle||pc)fprintf(stderr,"R102 CORE fall%u pcm%u status%u pc%08X handle%u registered%d resourceKind%X phase%u flags%X power%u\n",
       fall,pcm,(unsigned)status,pc,handle,gh_enemy_entry_model_is_registered(am),amplified_entry.resource.kind,
       raw[0x2f6],word(raw+0x3ac),word(raw+0x17b4));
     C(!status&&handle&&!pc);uint32_t duplicate=99;
     if(pcm)C(!gh_actor_attached_sound_motion(&source,&cue,&duplicate,&pc)&&!duplicate&&!pc);
     C(!gh_se_voice_update(voices));gh_se_voice_info info;C(!gh_se_voice_query(voices,handle,&info)&&
       info.native_voice&&!info.pending&&submissions==before+1&&submitted[before].channels==(pcm?1u:2u));
     if(pcm)C(info.sample_slot==147&&info.rate==20000&&info.adsr2==0x5fc0);
     else C(info.sample_slot==26&&info.rate==48000&&submitted[before].frames==130514&&submitted[before].hash==critical_hash);
     positives++;
    }else{
     if(!status||handle||!pc||submissions!=before)
      fprintf(stderr,"MD2 critical refusal profile%u fall%u pcm%u bad%u status%u pc%08X handle%u submitted%u->%u\n",
       profile,fall,pcm,bad,status,pc,handle,before,submissions);
     C(status&&!handle&&pc&&submissions==before);negatives++;
    }
    C(!memcmp(&random,&before_random,sizeof(random)));
    C(!gh_actor_attached_sound_abort(&source)&&!am->sound_borrowers);
   }
   C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&rt));
   check_registered_md2_critical_retry(&amplified_entry,voices,&source,critical_hash,&random);
   C(!gh_actor_attached_sound_abort(&source));
   am->native_identity=am;am->root.original_vtable214=saved_amplified_vtable;amplified_entry.resource=saved_amplified_resource;amplified_entry.request=saved_request;memcpy(raw,saved,am->root.size);work.room=0x102;
   /* Actual23D7D0 direct F6 is PCM sample120, not an AFS/ADX selection. */
   check_original_ses_row(registry,core,core_size,0,0xf6);
   uint8_t f6row[48];C(!gh_audio_get_program(registry,0,0xf6,0,f6row));
   gh_sound_span f6sample,f6tail;C(!gh_audio_sample_at(registry,0,120,&f6sample,&f6tail)&&
    word(f6sample.data)==485136&&word(f6sample.data+4)==18000&&word(f6sample.data+8)==0x5fc080ff);
   gh_adpcm_pcm f6pcm={0};C(!gh_audio_decode_ps_adpcm(f6tail.data,f6tail.size,&f6pcm)&&f6pcm.frames);
   const size_t f6frames=f6pcm.frames;const uint64_t f6hash=pcm_hash(f6pcm.samples,f6pcm.frames);gh_audio_pcm_release(&f6pcm);
   C(f6frames==13076&&f6hash==UINT64_C(0xAC79DC9161B8C482));
   const gh_object_source_witness f6witness=amplified_entry.resource.source;const gh_model_view f6script=am->script;
   for(unsigned trial=0;trial<12;++trial){
    am->native_identity=am;amplified_entry.request=saved_request;amplified_entry.resource.source=f6witness;am->script=f6script;
    memcpy(raw,saved,am->root.size);memcpy(raw+0x2f4,&(uint32_t){0x6f00},4);work.room=trial==1?0x100:trial==2?0x104:0x102;
    if(trial==3)am->native_identity=NULL;if(trial==4)amplified_entry.request.dependency_kind=0x200;
    if(trial==5)raw[0x2f6]=1;if(trial==6)raw[0x2f7]=1;
    if(trial==7)am->script.bytes++;if(trial==8)amplified_entry.resource.source.generation++;
    gh_motion_sound_request cue={.actor=&amplified_entry.object.view,.model=am,.bank=0,.program=0xf6};
    if(trial==9)cue.sequence_record_index=1;
    C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&rt));
    const gh_game_mt before_random=random;const unsigned before=submissions;uint32_t handle=0,pc=0;
    if(trial==10)memcpy((uint8_t*)f6sample.data,&(uint32_t){485152},4);
    gh_actor_motion_status status=gh_actor_attached_sound_motion(&source,&cue,&handle,&pc);
    if(trial==10){C(status&&!handle&&pc==0x35fc&&submissions==before);memcpy((uint8_t*)f6sample.data,&(uint32_t){485136},4);
     status=gh_actor_attached_sound_motion(&source,&cue,&handle,&pc);}
    if(trial>=3&&trial<=9)C(status&&!handle&&submissions==before);
    else{
     C(!status&&handle&&!pc);gh_se_voice_info info;
     if(trial==11)recorded_output_fail_once=1;
     gh_voice_status rendered=gh_se_voice_update(voices);
     if(trial==11){C(rendered&&submissions==before);C(!gh_se_voice_update(voices));}else C(!rendered);
     C(!gh_se_voice_query(voices,handle,&info)&&info.native_voice&&!info.pending&&
      info.bank==0&&info.program==0xf6&&info.sample_slot==120&&info.rate==18000&&info.adsr2==0x5fc0&&
      submissions==before+1&&submitted[before].channels==1&&submitted[before].frames==34870&&
      submitted[before].hash==UINT64_C(0x0735246600BB4A5B));
     printf("MD2 deflect F6 raw%zu hash%016llX rendered%zu hash%016llX trial%u\n",f6frames,(unsigned long long)f6hash,
      submitted[before].frames,(unsigned long long)submitted[before].hash,trial);
    }
    C(!memcmp(&random,&before_random,sizeof(random)));C(!gh_actor_attached_sound_abort(&source)&&!am->sound_borrowers);
   }
   amplified_entry.resource.source=f6witness;am->script=f6script;am->native_identity=am;amplified_entry.request=saved_request;
   memcpy(raw,saved,am->root.size);work.room=0x102;
   memcpy((uint8_t *)sample.data,&original_offset,4);free(saved);free(core);
   C(!gh_enemy_entry_abort_prefix(&amplified_entry));
   printf("PASS registered MD2 amplified direct CORE01/0121: %u PCM/ADX submissions, %u owner/SEQ and legacy-AFS rejects, finite PCM AI independence, duplicate suppression and noMT\n",positives,negatives);
  }
  memcpy(anchor,entry->object.view.alias_f0,sizeof(anchor));
  float recovery_listener[4]={anchor[0]-3,anchor[1]+1.3f,anchor[2],1};
  float recovery_matrix[16]={1,0,0,0,0,1,0,0,0,0,1,0,-recovery_listener[0],-recovery_listener[1],-recovery_listener[2],1};
  memcpy(control.listener_position_c0,recovery_listener,sizeof(recovery_listener));
  memcpy(control.listener_matrix_d0,recovery_matrix,sizeof(recovery_matrix));
  const size_t so=word(resource_bytes+0x3e8);const uint8_t *sh=resource_bytes+so;
  const unsigned sound_offset=sh[12]|(unsigned)sh[13]<<8;
  C(!memcmp(sh,"SEQ\0",4)&&sh[14]==1&&!sh[15]&&
    !memcmp(sh+sound_offset,(uint8_t[]){7,0,0x10,0,0,0,0,0,1,0,0,0},12));
  check_original_ses_row(registry,sesdata,sbytes,(int16_t)recovery_bank,0x10);
  check_program(registry,(int16_t)recovery_bank,0x10,12,11025,em03?22064:24780);
  gh_sound_span sample,tail;C(!gh_audio_sample_at(registry,(int16_t)recovery_bank,12,&sample,&tail));
  const uint32_t sample_offset=word(sample.data);
  uint8_t *copy=malloc(em_bytes);C(copy);memcpy(copy,resource_bytes,em_bytes);
  const gh_object_view original_resource=entry->resource;
  const uint8_t phase=work.phase569;work.phase569=2;
  for(unsigned trial=0;trial<13;++trial){
   entry->resource=original_resource;m->native_identity=m;
   memcpy(a+0x2f4,&(uint32_t){0x00016c00},4);store(a+0x430,7);store(a+0x41c,-1);
   store(a+0x444,1);store(a+0x3a8,1);store(a+0x440,1);store(a+0x5a8,1);
   memcpy(a+0x418,&(uint32_t){0},4);memcpy(a+0x424,&(uint32_t){0},4);
   gh_frame_random fr={.auxiliary_word=103,.policy=GH_FRAME_CHOP_REFERENCE},fr_before=fr;
   const int valid_origin=trial<3||trial==12;
   square4_sequence_sound sink={.source=&source,.check_fixed_duplicate=valid_origin};
   gh_actor_motion seq={.b={.model=m,.resource=resource_bytes,.resource_bytes=em_bytes,.work=&work,
    .sound=square4_sequence_consumer,.sound_context=&sink,.sequence_random=&fr},
    .sequence_offset=so,.bound=1,.complete=1,.sequence_valid=1};
   C(!gh_motion_open_mtb3(resource_bytes,em_bytes,word(resource_bytes+0x3e4),&seq.motion));
   m->motion_owner=&seq;
   if(trial==3)m->native_identity=NULL;
   if(trial==4)seq.motion.bytes=copy;
   if(trial==5)--seq.motion.size;
   if(trial==6)++seq.motion.offset;
   if(trial==7){seq.b.resource=copy;seq.motion.bytes=copy;}
   if(trial==8)--seq.b.resource_bytes;
   if(trial==9)entry->resource.file_extent_known=0;
   if(trial==10)--entry->resource.file_extent;
   if(trial==11)((uint8_t *)sh)[sound_offset+6]=2;
   C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&rt));
   expected=random;const unsigned before=submissions;uint32_t pc=0;
   if(trial==1)memcpy((uint8_t *)sample.data,&(uint32_t){sample_offset+16},4);
   gh_actor_motion_status status=gh_actor_motion_sequence_002c7fd0(&seq,1,GH_STATIC_BINARY32_REFERENCE,&pc);
   if(!valid_origin){C(status!=GH_ACTOR_MOTION_OK&&pc&&!sink.handle&&submissions==before);}
   else{
    if(trial==1){
     C(status==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x35fc&&seq.sequence_pending==4&&!sink.handle&&m->sound_borrowers==1);
     C(gh_se_voice_attached_reservations(voices)==1&&!gh_se_voice_bank_nodes(voices,7));
     C(gh_enemy_se_release_002cf310(banks,7)==GH_ENEMY_SE_BUSY);
     memcpy((uint8_t *)sample.data,&sample_offset,4);
     uint32_t other_handle=0,other_frontier=0;
     ++seq.motion.offset;
     C(gh_actor_attached_sound_motion(&source,&seq.pending_sound,&other_handle,&other_frontier)==GH_ACTOR_MOTION_UNSUPPORTED&&
       other_frontier==0x2cbf78&&!other_handle&&gh_se_voice_attached_reservations(voices)==1&&
       m->sound_borrowers==1&&submissions==before);
     --seq.motion.offset;
     C(!gh_actor_motion_sequence_002c7fd0(&seq,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&sink.calls==2);
    }else C(!status&&!pc&&sink.calls==1);
    C(sink.handle&&sink.request.bank==1&&sink.request.program==0x10&&m->sound_borrowers==1);
    C(!gh_se_voice_attached_reservations(voices)&&gh_se_voice_bank_nodes(voices,7)==1);
    C(gh_enemy_se_release_002cf310(banks,7)==GH_ENEMY_SE_BUSY);
    C(!gh_actor_motion_sequence_002c7fd0(&seq,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&sink.calls==(trial==1?2u:1u));
    uint16_t pitch=0;
    if(trial==12){
     C(!gh_se_voice_detach_actor_002ce488(voices,m)&&!m->sound_borrowers);
     C(gh_se_voice_bank_nodes(voices,7)==1);
    }
    if(trial==2){
     memcpy(a+0x2f4,&(uint32_t){0x00011500},4);m->motion_owner=NULL;
     memcpy((uint8_t *)sample.data,&(uint32_t){sample_offset+16},4);
     C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x35fc&&submissions==before);
     C(!gh_se_voice_pitch_state(voices,&pitch));memcpy((uint8_t *)sample.data,&sample_offset,4);
    }
    C(!gh_se_voice_update(voices));gh_se_voice_info info;
    C(!gh_se_voice_query(voices,sink.handle,&info)&&!info.pending&&info.native_voice&&
      info.bank==7&&info.program==0x10&&info.sample_slot==12&&info.rate==11025&&submissions==before+1&&
      submitted[before].frames>(em03?22064u:24780u)&&submitted[before].hash);
    if(trial==2){uint16_t resumed;C(!gh_se_voice_pitch_state(voices,&resumed)&&resumed==pitch);}
   }
   ((uint8_t *)sh)[sound_offset+6]=0;memcpy((uint8_t *)sample.data,&sample_offset,4);
   C(!memcmp(&random,&expected,sizeof(random))&&!memcmp(&fr,&fr_before,sizeof(fr)));
   C(!gh_actor_attached_sound_abort(&source)&&!m->sound_borrowers&&stops==submissions);
  }
  C(!gh_se_voice_bank_nodes(voices,7)&&!gh_se_voice_attached_reservations(voices));
  C(!gh_enemy_se_release_002cf310(banks,7));
  m->native_identity=m;m->motion_owner=NULL;entry->resource=original_resource;work.phase569=phase;
  C(!gh_enemy_entry_abort_prefix(entry));gh_game_objects_destroy(ro);gh_game_objects_destroy(go);free(ri);free(copy);
  C(!gh_game_room_pools_release(&rpool)&&!gh_scene_actors_reset_0012e800(&rt));free(rdata);free(sesdata);
  printf("PASS registered %s originalEM02 3E4/2092C0 frame7 bank1->7/10 ownPCM; reservation retry, one consumption, duplicate suppression, detached deferred retry, noMT and nine owner/resource rejects\n",em03?"R100 stamp5 EM03":"R102 stamp16 EM00");
 }
 check_registered_finite_age1_voice(disc,heap,banks,registry,voices,&binding,&work);
 C(!gh_enemy_se_banks_destroy(banks));
 gh_se_voice_destroy(voices);
 C(!gh_game_room_pools_release(&pools)&&!gh_task_threads_destroy(threads)&&!gh_heap_destroy(heap));
 C(!gh_scene_actors_reset_0012e800(&tables));
 gh_audio_registry_destroy(registry);
 gh_disc_close(disc);
 free(resource_bytes);
 free(room);
 puts("PASS actual R100 EM00/EM02/EM03 and R105 EM27 selector6B, selector15 attached cues, MT, and PCM commands");
 return 0;
}
