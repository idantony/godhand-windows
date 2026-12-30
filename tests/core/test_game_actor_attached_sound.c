#include "game_actor_attached_sound.h"
#include "game_enemy_factory.h"
#include "game_enemy_initialize.h"
#include "game_enemy_model.h"
#include "adx.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#include <math.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t *read_file(gh_disc*d,const char*p,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,p,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
typedef struct {gh_sound_scene*s;gh_bundle*b;gh_boot_work*w;gh_dvd_jobs*d;gh_heap*h;gh_task_threads*t;int done;} loader;
static void load(void*p,int32_t unused){loader*l=p;(void)unused;C(!gh_sound_scene_initialize_002cabe8(l->s,l->b,l->w,l->d,l->h,l->t));l->done=1;}
static void store(void*p,float f){memcpy(p,&f,4);}
static uint32_t word(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
/* CORE's alternate impact programs use different gains and sample slots
 * for the same encoded audio. Read the committed SES and decode both slots. */
static void paired_core_samples(gh_audio_registry *registry)
{
  static const struct {
    int16_t normal, alternate;
    unsigned slot, other, offset, rate, gain, pitch;
  } pairs[] = {{0x111, 0x140, 0x84, 0xa5, 0x4e6a0, 16000, 0x6e, 0x00200000},
               {0x112, 0x141, 0x85, 0xa6, 0x7eca0, 16000, 0x78, 0x00210000},
               {0x11d, 0x142, 0x8f, 0xa7, 0xcbcc0, 20000, 0x6e, 0x00200000}};
  for (unsigned i = 0; i < sizeof(pairs) / sizeof(pairs[0]); i++) {
    uint8_t a[48], b[48];
    gh_sound_span da, db, ta, tb;
    gh_adpcm_pcm pa = {0}, pb = {0};
    C(!gh_audio_get_program(registry, 0, pairs[i].normal, 0, a) &&
      !gh_audio_get_program(registry, 0, pairs[i].alternate, 0, b));
    C(word(a) == (unsigned)pairs[i].normal << 16 && word(b) == (unsigned)pairs[i].alternate << 16);
    C(word(a + 4) == (0x04060000u | pairs[i].slot) && word(b + 4) == (0x04060000u | pairs[i].other));
    C(word(a + 12) == pairs[i].pitch && word(b + 12) == pairs[i].pitch &&
      word(a + 16) == pairs[i].gain * 0x10001u && word(b + 16) == 0x007f007fu);
    C(!memcmp(a + 8, b + 8, 8) && !memcmp(a + 20, b + 20, 28));
    C(!gh_audio_sample_at(registry, 0, pairs[i].slot, &da, &ta) &&
      !gh_audio_sample_at(registry, 0, pairs[i].other, &db, &tb) && da.size == 16 && db.size == 16);
    C(!memcmp(da.data, db.data, 16) && word(da.data) == pairs[i].offset &&
      word(da.data + 4) == pairs[i].rate && word(da.data + 8) == 0x5fc080ff && !word(da.data + 12));
    C(ta.data == tb.data && ta.size == tb.size && !gh_audio_decode_ps_adpcm(ta.data, ta.size, &pa) &&
      !gh_audio_decode_ps_adpcm(tb.data, tb.size, &pb));
    C(pa.frames && pa.frames == pb.frames && pa.source_bytes == pb.source_bytes &&
      !memcmp(pa.samples, pb.samples, pa.frames * sizeof(*pa.samples)));
    gh_audio_pcm_release(&pa);
    gh_audio_pcm_release(&pb);
  }
}

static uint64_t pcm_hash(const int16_t*p,size_t samples){uint64_t h=UINT64_C(14695981039346656037);for(size_t i=0;i<samples;i++){uint16_t v=(uint16_t)p[i];h=(h^(v&255u))*UINT64_C(1099511628211);h=(h^(v>>8))*UINT64_C(1099511628211);}return h;}

static void devil_spawn_sound(gh_disc *disc,gh_heap *heap,gh_room_pools *pools,gh_boot_work *work,
 gh_audio_output *output,const gh_actor_attached_sound_bindings *bindings)
{
 size_t size;
 uint8_t *data=read_file(disc,"em/em20.dat",&size);
 gh_game_title_player enemy={0};
 int original;
 C(!gh_enemy202_allocate_003130e0(&enemy,heap,work,&original)&&original);
 memcpy(enemy.view.bytes+0x2fe,&(uint16_t){0x220},2);
 gh_enemy_request placement={.object_kind=0x220,.dependency_kind=0x220,.flags=0x400000,.entry_number=0xff};
 gh_object_view resource={.bytes=data,.kind=0x220,.size=size,.file_extent=size,.file_extent_known=1};
 uint8_t save[GH_CORE_SAVE_BYTES]={0},scenario=0;
 uint32_t fog=0;
 gh_enemy_initialize init={0};
 C(gh_enemy202_initialize_prefix_002022d0(&init,&enemy.view,&placement,&resource,work,
    (gh_core_save_view){save,sizeof(save)},&scenario,NULL,pools,heap,&fog,
    GH_STATIC_BINARY32_REFERENCE)==GH_ACTOR_MODEL_UNSUPPORTED&&init.frontier==0x28ebf0);
 gh_actor_model *model=&init.model.model;
 C(!model->enemy_entry); /* Existing nonregistered R100 direct caller, not the finite own-resource SEQ domain. */
 store(enemy.view.alias_f0,10);
 store(enemy.view.alias_f0+4,0);
 store(enemy.view.alias_f0+8,0);
 store(enemy.view.alias_f0+12,1);
 store(enemy.view.bytes+0x5a8,1);
 gh_sound_control *control=bindings->control;
 uint32_t matrix[16],position[4];
 memcpy(matrix,control->listener_matrix_d0,sizeof(matrix));
 memcpy(position,control->listener_position_c0,sizeof(position));
 const int32_t listener_mode=control->listener_mode110;
 memset(control->listener_matrix_d0,0,sizeof(matrix));
 for(unsigned i=0;i<4;i++)store(&control->listener_matrix_d0[i*5],1);
 memset(control->listener_position_c0,0,sizeof(position));
 store(control->listener_position_c0+1,1.3f);
 store(control->listener_position_c0+3,1);
 control->listener_mode110=1;

 gh_actor_attached_sound source={0};
 C(!gh_actor_attached_sound_bind(&source,bindings));
 gh_motion_sound_request request={.model=model,.actor=&enemy.view,.bank=0,.program=5};
 uint32_t handle=0,frontier=0;
 gh_game_mt before=*bindings->random;
 gh_se_voice_engine *voices=bindings->voices;
 /* Original flag8 uses AFD0/member0. Missing CRI key/config pauses the SAME
  * call; neither the old SPU slot0 nor a fake registered entry can replace it. */
 C(gh_actor_attached_sound_motion(&source,&request,&handle,&frontier)==GH_ACTOR_MOTION_UNSUPPORTED&&
   !handle&&frontier==0x2ca34c&&model->sound_borrowers==1&&gh_se_voice_attached_reservations(voices)==1);
 C(gh_actor_attached_sound_motion(&source,&request,&handle,&frontier)==GH_ACTOR_MOTION_UNSUPPORTED&&
   !handle&&frontier==0x2ca34c&&!memcmp(&before,bindings->random,sizeof(before)));
 const size_t elf_size=(size_t)gh_disc_boot_elf_size(disc);uint8_t*elf=malloc(elf_size);
 C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_size));
 C(gh_se_voice_bind_external_adx(voices,disc,control,elf,52)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x2ca34c);
 C(!gh_se_voice_bind_external_adx(voices,disc,control,elf,elf_size));
 int16_t decibels[128];C(!gh_adx_volume_table_from_elf(elf,elf_size,decibels)&&decibels[70]==-52&&decibels[66]==-57);
 gh_audio_registry*registry=bindings->scene->registry;gh_sound_span afd,shadow,tail;uint64_t offset,bytes;
 C(!gh_audio_external_sample(registry,0,0,&afd,&offset,&bytes)&&afd.size==32&&
   !word(afd.data)&&word(afd.data+8)==0x09015dc0&&offset==2048&&bytes==80734);
 size_t afs;C(!gh_disc_find(disc,"se/core.afs",&afs));uint8_t*encoded=malloc((size_t)bytes);C(encoded&&!gh_disc_read(disc,afs,offset,encoded,(size_t)bytes));
 gh_adx_key key;gh_adx_decoder*decoder;gh_adx_info format;C(!gh_adx_key_from_elf(elf,elf_size,&key)&&!gh_adx_open(encoded,(size_t)bytes,&key,&decoder)&&!gh_adx_inspect(decoder,&format));
 C(format.channels==2&&format.sample_rate==24000&&format.sample_count==71689);
 int16_t*reference=malloc((size_t)format.sample_count*4);size_t decoded;C(reference&&!gh_adx_decode(decoder,reference,format.sample_count,&decoded)&&decoded==format.sample_count&&pcm_hash(reference,decoded*2)==UINT64_C(0xc2099acb3874ece7));
 free(reference);gh_adx_close(decoder);free(encoded);free(elf);
 C(!gh_audio_sample_at(registry,0,0,&shadow,&tail));uint8_t original_shadow[16];memcpy(original_shadow,shadow.data,16);
 memcpy((uint8_t*)shadow.data,&(uint32_t){word(shadow.data)+16},4); /* Irrelevant old SPU placeholder is not the source. */
 C(!gh_actor_attached_sound_motion(&source,&request,&handle,&frontier)&&handle&&!frontier);
 memcpy((uint8_t*)shadow.data,original_shadow,16);
 gh_se_voice_info info;
 C(!gh_se_voice_query(voices,handle,&info)&&info.pending&&info.position_mode==2&&info.rate==24000&&
    info.sample_slot==0&&info.pitch_q12==4096&&model->sound_borrowers==1&&gh_se_voice_external_adx_nodes(voices)==1);
 const int16_t *pcm;
 size_t frames;
 C(gh_se_voice_pcm_view(voices,handle,&pcm,&frames)==GH_VOICE_UNSUPPORTED); /* This inspection API is mono-only. */
 ((uint8_t*)afd.data)[12]^=1;
 C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x373298&&
   !gh_se_voice_query(voices,handle,&info)&&info.pending&&!info.native_voice&&!memcmp(&before,bindings->random,sizeof(before)));
 ((uint8_t*)afd.data)[12]^=1;
 C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,handle,&info));
 fprintf(stderr,"CORE5 native%u pending%u legacy_info_frames%u channel%u distance%g azimuth%d pan%d level%u rate%u\n",info.native_voice,info.pending,info.frames,info.channel,(double)info.distance,info.azimuth,info.pan,info.level_q14,info.rate);
 /* 37C6A0/37D3C8 report the authored AFD base level here (90*256/2).
  * Unlike the obsolete SPU path, actual position-adjusted output gain uses
  * the original373FF0 decibel table, not this field divided by16384. */
 C(info.native_voice&&!info.pending&&info.frames==71689&&info.channel==49&&info.distance==10&&!info.azimuth&&!info.pan&&info.level_q14==11520);
 float left,right;C(!gh_audio_output_voice_gain_query(output,info.native_voice,&left,&right)&&fabsf(left-powf(10.0f,(float)decibels[70]/200.0f))<0.000001f&&left==right);
 store(enemy.view.alias_f0,20);
 C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,handle,&info)&&info.distance==20&&
    info.level_q14==8526&&!memcmp(&before,bindings->random,sizeof(before)));
 C(!gh_audio_output_voice_gain_query(output,info.native_voice,&left,&right)&&fabsf(left-powf(10.0f,(float)decibels[66]/200.0f))<0.000001f&&left==right);
 uint64_t played=0;
 for(unsigned i=0;i<30&&!played;i++){
  int active;
  Sleep(5);
  C(!gh_audio_output_active(output,info.native_voice,&active,&played)&&active);
 }
 C(played>0&&!gh_actor_attached_sound_abort(&source)&&!model->sound_borrowers);
 memcpy(control->listener_matrix_d0,matrix,sizeof(matrix));
 memcpy(control->listener_position_c0,position,sizeof(position));
 control->listener_mode110=listener_mode;
 C(!gh_enemy202_initialize_abort_prefix(&init)&&!gh_game_title_player_release(&enemy));
 free(data);
 puts("PASS original R100 direct CORE5 AFD0/member0 stereo24000/71689frames exactPCM C2099ACB3874ECE7; missing/truncated-key and changedAFD pause/retry, oldSPUplaceholder irrelevant, actual muted native progress, fullMT unchanged");
}
static void square_voice_samples(gh_audio_registry *registry,gh_se_voice_engine *voices,
 gh_actor_attached_sound *source,const gh_actor_attached_sound_bindings *bindings,
 gh_actor_model *model,gh_title_player_view *player)
{
 paired_core_samples(registry);
 static const size_t adpcm_frames[]={11816,2884,2380};
 gh_motion_sound_request request={.model=model,.actor=player,.bank=0};
 C(!gh_actor_attached_sound_bind(source,bindings));
 for(unsigned i=0;i<3;++i){
  uint8_t program[48];
  gh_sound_span descriptor,tail;
  gh_adpcm_pcm decoded={0};
  unsigned physical=1+i;
  C(!gh_audio_get_program(registry,3,(int16_t)physical,0,program));
  C(program[4]==physical&&!program[5]);
  C(!gh_audio_sample_at(registry,3,physical,&descriptor,&tail)&&descriptor.size==16);
  C(descriptor.data[8]==0xff&&descriptor.data[9]==0x80&&descriptor.data[10]==0xcb&&descriptor.data[11]==0x5f);
  C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&decoded)&&decoded.frames==adpcm_frames[i]);
  for(size_t block=0;block<decoded.source_bytes;block+=16)
   C(tail.data[block+1]==(block+16==decoded.source_bytes?1:0));
  gh_audio_pcm_release(&decoded);

  request.program=(int16_t)(201+i);
  uint32_t handle,frontier;
  C(!gh_actor_attached_sound_motion(source,&request,&handle,&frontier)&&handle&&!frontier);
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices,handle,&info)&&info.pending&&!info.native_voice);
  C(info.bank==3&&info.program==(int16_t)physical&&info.sample_slot==physical&&info.rate==11025);
  C(info.adsr1==0x80ff&&info.adsr2==0x5fcb&&info.pitch_q12==940);
  const int16_t *pcm;
  size_t frames;
  C(!gh_se_voice_pcm_view(voices,handle,&pcm,&frames)&&frames==(adpcm_frames[i]*4096+939)/940);
  size_t nonzero=0;
  for(size_t n=0;n<frames;++n)nonzero+=pcm[n]!=0;
  C(nonzero>0);
  int accepted=1;
  C(gh_se_voice_request_stop_00375050(voices,handle,-1,&accepted)==GH_VOICE_UNSUPPORTED&&
    !accepted&&gh_se_voice_frontier(voices)==0x37d820);
 }
 C(model->sound_borrowers==3&&!gh_se_voice_attached_reservations(voices));
 C(!gh_actor_attached_sound_abort(source)&&!model->sound_borrowers);
 C(!gh_actor_attached_sound_bind(source,bindings));

 /* The fixture owns these loaded bytes. Change just the release shift. */
 gh_sound_span descriptor,tail;
 C(!gh_audio_sample_at(registry,3,3,&descriptor,&tail)&&descriptor.size==16);
 uint8_t *adsr2=(uint8_t *)descriptor.data+10;
 uint8_t saved=*adsr2;
 *adsr2=0xca;
 uint32_t handle=99,frontier=0;
 gh_actor_motion_status error=gh_actor_attached_sound_motion(source,&request,&handle,&frontier);
 *adsr2=saved;
 C(error==GH_ACTOR_MOTION_UNSUPPORTED&&!handle&&frontier==0x35fc);
 C(model->sound_borrowers==1&&gh_se_voice_attached_reservations(voices)==1);
 C(!gh_actor_attached_sound_abort(source)&&!model->sound_borrowers);
}
static void shared_voice_owners(gh_disc *disc,gh_heap *heap,gh_room_pools *pools,gh_boot_work *work,
 gh_se_voice_engine *voices,gh_actor_attached_sound *source,const gh_actor_attached_sound_bindings *bindings,
 gh_actor_model *model,gh_title_player_view *player)
{
 size_t size;
 uint8_t *data=read_file(disc,"em/em02.dat",&size);
 gh_game_title_player enemy={0};
 int original;
 C(!gh_enemy202_allocate_003130e0(&enemy,heap,work,&original)&&original);
 memcpy(enemy.view.bytes+0x2fe,&(uint16_t){0x202},2);
 memcpy(enemy.view.bytes+0x564,&(uint32_t){0x202},4);
 gh_object_view resource={.bytes=data,.kind=0x202,.size=size,.file_extent=size,.file_extent_known=1};
 gh_enemy_model enemy_model={0};
 uint32_t fog=0;
 C(!gh_enemy_model_initialize_00208268(&enemy_model,&enemy.view,&resource,work,pools,heap,&fog,
   GH_STATIC_BINARY32_REFERENCE,&original)&&original);
 store(enemy.view.alias_f0,13);
 store(enemy.view.alias_f0+4,14);
 store(enemy.view.alias_f0+8,15);
 store(enemy.view.alias_f0+12,1);
 store(enemy.view.bytes+0x5a8,1);
 gh_actor_attached_sound foe={0};
 C(!gh_actor_attached_sound_bind(source,bindings)&&!gh_actor_attached_sound_bind(&foe,bindings));
 uint32_t origin,player_foot,enemy_foot,player_voice,enemy_voice,frontier;
 C(!gh_se_voice_request_origin(voices,0,0x160,-1,-1,0,0,&origin)&&origin);

 /* The exact same request address may belong to either owner on retry.
  * The valid original footstep variant draws each commit before probe. */
 gh_game_mt expected=*bindings->random;
 uint32_t player_roll,enemy_roll;
 C(!gh_game_mt_next_0030f348(&expected,&player_roll)&&!gh_game_mt_next_0030f348(&expected,&enemy_roll));
 uint32_t gain=bindings->control->gain_bits[0];
 bindings->control->gain_bits[0]=0;
 gh_motion_sound_request request={.model=model,.actor=player,.bank=0,.program=0x1e};
 C(gh_actor_attached_sound_motion(source,&request,&player_foot,&frontier)==GH_ACTOR_MOTION_UNSUPPORTED&&
   frontier==0x375630&&!player_foot);
 request.model=&enemy_model.model;
 request.actor=&enemy.view;
 C(gh_actor_attached_sound_motion(&foe,&request,&enemy_foot,&frontier)==GH_ACTOR_MOTION_UNSUPPORTED&&
   frontier==0x375630&&!enemy_foot);
 C(gh_se_voice_attached_reservations(voices)==2&&model->sound_borrowers==1&&enemy_model.model.sound_borrowers==1);
 C(!memcmp(bindings->random,&expected,sizeof(expected)));
 bindings->control->gain_bits[0]=gain;
 C(!gh_actor_attached_sound_motion(&foe,&request,&enemy_foot,&frontier)&&enemy_foot);
 request.model=model;
 request.actor=player;
 C(!gh_actor_attached_sound_motion(source,&request,&player_foot,&frontier)&&player_foot&&player_foot!=enemy_foot);
 C(!gh_se_voice_attached_reservations(voices)&&!memcmp(bindings->random,&expected,sizeof(expected)));

 gh_se_voice_info info;
 C(!gh_se_voice_query(voices,player_foot,&info)&&info.attached_model==model&&info.program==0x1e + (int)(player_roll%2));
 C(!gh_se_voice_query(voices,enemy_foot,&info)&&info.attached_model==&enemy_model.model&&info.program==0x1e + (int)(enemy_roll%2));
 C(info.source_position[0]==13&&info.source_position[1]>15.29f&&info.source_position[1]<15.31f);
 request.program=203;
 C(!gh_actor_attached_sound_motion(source,&request,&player_voice,&frontier)&&player_voice);
 request.model=&enemy_model.model;
 request.actor=&enemy.view;
 request.program=0x161;
 C(!gh_actor_attached_sound_motion(&foe,&request,&enemy_voice,&frontier)&&enemy_voice&&enemy_voice!=player_voice);
 C(gh_se_voice_active_nodes(voices)==5&&model->sound_borrowers==2&&enemy_model.model.sound_borrowers==2);

 C(!gh_actor_attached_sound_abort(source)&&!model->sound_borrowers&&enemy_model.model.sound_borrowers==2);
 C(!gh_actor_attached_sound_abort(source));
 C(gh_se_voice_query(voices,player_foot,&info)==GH_VOICE_BOUNDS&&gh_se_voice_query(voices,player_voice,&info)==GH_VOICE_BOUNDS);
 C(!gh_se_voice_query(voices,enemy_foot,&info)&&!gh_se_voice_query(voices,enemy_voice,&info)&&info.attached_model==&enemy_model.model);
 C(!gh_se_voice_query(voices,origin,&info)&&!info.attached&&gh_se_voice_active_nodes(voices)==3);
 C(!gh_actor_attached_sound_abort(&foe)&&!enemy_model.model.sound_borrowers);
 C(gh_se_voice_query(voices,enemy_foot,&info)==GH_VOICE_BOUNDS&&gh_se_voice_query(voices,enemy_voice,&info)==GH_VOICE_BOUNDS);
 C(!gh_se_voice_query(voices,origin,&info)&&gh_se_voice_active_nodes(voices)==1);
 C(!gh_se_voice_stop_bank_002cbc58(voices,0,0)&&!gh_se_voice_active_nodes(voices));
 C(!gh_enemy_model_release_prefix(&enemy_model)&&!gh_game_title_player_release(&enemy));
 free(data);
}

static gh_voice_status pending_footstep_probe(void *context,const float position[4],int check_seh,
 gh_se_attached_environment *environment,uint32_t *frontier)
{
 const gh_actor_attached_sound_bindings *bindings=context;
 const gh_sound_control *control=bindings->control;
 (void)position;
 (void)check_seh;
 *frontier=0;
 *environment=(gh_se_attached_environment){.gain64_bits=bindings->scene->ratios60[1],
   .se_level_q8=0x5a00,.output_mode=control->output_mode,.listener_mode110=control->listener_mode110};
 memcpy(environment->listener_position_c0,control->listener_position_c0,sizeof(environment->listener_position_c0));
 memcpy(environment->listener_matrix_d0,control->listener_matrix_d0,sizeof(environment->listener_matrix_d0));
 return GH_VOICE_OK;
}

static void em03_pending_footstep(gh_disc *disc,gh_audio_registry *registry,gh_heap *heap,
 gh_room_pools *pools,gh_audio_output *output,const gh_se_mix *mix,
 gh_actor_attached_sound_bindings *bindings)
{
 size_t ses_size,model_size;
 uint8_t *ses=read_file(disc,"se/em50.ses",&ses_size);
 gh_audio_token bank;
 C(!gh_audio_commit_se(registry,1,ses,ses_size,&bank)&&gh_audio_token_complete(registry,bank));
 free(ses);
 gh_se_voice_engine *voices;
 C(!gh_se_voice_create(registry,output,mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc));

 gh_boot_work work={.room=0x104};
 gh_game_title_player enemy={0};
 int original;
 C(!gh_enemy202_allocate_003130e0(&enemy,heap,&work,&original)&&original);
 uint8_t *root=enemy.view.bytes;
 memcpy(root+0x2fe,&(uint16_t){0x203},2);
 memcpy(root+0x564,&(uint32_t){0x250},4);
 memcpy(root+0x1644,&(uint32_t){0x80000},4);
 root[0x1651]=0;
 uint8_t *data=read_file(disc,"em/em03.dat",&model_size);
 gh_object_view resource={.bytes=data,.kind=0x203,.size=model_size,.file_extent=model_size,.file_extent_known=1};
 gh_enemy_model model={0};
 uint32_t fog=0;
 C(!gh_enemy_model_initialize_00208268(&model,&enemy.view,&resource,&work,pools,heap,&fog,
   GH_STATIC_BINARY32_REFERENCE,&original)&&original);
 store(root+0x5a8,1);
 store(enemy.view.alias_f0,3);
 store(enemy.view.alias_f0+12,1);

 uint32_t handle=0;
 gh_se_voice_info info;
 memcpy(root+0x2f4,&(uint32_t){0x00010500},4);
 const gh_voice_status requested=gh_se_voice_request_attached(voices,&model,&handle,&model.model,-1,1,17,0,0,
   pending_footstep_probe,bindings,NULL,NULL,&handle);
 if(requested||!handle)fprintf(stderr,"EM03 footstep admission status=%d PC=%08x handle=%u\n",
    requested,gh_se_voice_frontier(voices),handle);
 C(!requested&&handle);
 C(!gh_se_voice_query(voices,handle,&info)&&info.pending&&!info.native_voice&&info.sample_slot==16);
 memcpy(root+0x2f4,&(uint32_t){0x00001500},4);
 const gh_voice_status submitted=gh_se_voice_update(voices);
 if(submitted)fprintf(stderr,"EM03 footstep submission status=%d PC=%08x\n",
    submitted,gh_se_voice_frontier(voices));
 C(!submitted);
 C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&info.program==17&&info.rate==14000);

 C(!gh_se_voice_abort_attached_owner(voices,&model)&&!model.model.sound_borrowers);
 gh_se_voice_destroy(voices);
 C(!gh_enemy_model_release_prefix(&model)&&!gh_game_title_player_release(&enemy));
 free(data);
 C(!gh_audio_release_bank(registry,1));
 puts("PASS R104 EM03 pending footstep after approach changes to attack");
}

static void check_seh_volumes(gh_disc *disc)
{
 const float zero[3]={0},outside[3]={1000,0,1000};
 uint8_t reverb=2;
 size_t size;
 uint8_t *room=read_file(disc,"st6/r602.dat",&size);
 gh_bundle bundle;gh_bundle_entry entry;
 C(!gh_bundle_open(room,size,&bundle)&&!gh_bundle_find(&bundle,"SEH",0,&entry));
 C(!gh_actor_sound_reverb_002cae10(&entry,zero,&reverb)&&reverb==1);
 C(!gh_actor_sound_reverb_002cae10(&entry,outside,&reverb)&&!reverb);
 const float edge[]={0,-14,0},below[]={0,-14.001f,0};
 C(!gh_actor_sound_reverb_002cae10(&entry,edge,&reverb)&&reverb==1);
 C(!gh_actor_sound_reverb_002cae10(&entry,below,&reverb)&&!reverb);
 uint8_t data[0x90];
 memcpy(data,entry.bytes,0x58);memcpy(data+0x58,data+0x20,0x38);
 free(room);
 data[8]=2;entry.bytes=data;entry.size=sizeof(data);
 data[0x58+0x2c]=0;
 C(!gh_actor_sound_reverb_002cae10(&entry,zero,&reverb)&&!reverb);
 data[0x58+0x34]=1;
 C(!gh_actor_sound_reverb_002cae10(&entry,zero,&reverb)&&reverb==1);
 data[0x20+0x29]=0;
 C(!gh_actor_sound_reverb_002cae10(&entry,zero,&reverb)&&!reverb);
 memset(data+0x20,0,0x38);data[0x49]=3;data[0x4c]=1;
 store(data+0x28,5);store(data+0x44,2);
 const float radius[]={3,2,4};
 const int modes[]={FE_UPWARD,FE_DOWNWARD,FE_TOWARDZERO,FE_TONEAREST};
 for(unsigned i=0;i<4;i++){
  C(!fesetround(modes[i])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
  C(!gh_actor_sound_reverb_002cae10(&entry,radius,&reverb)&&reverb==1);
  C(fegetround()==modes[i]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);
 }
 C(!feclearexcept(FE_ALL_EXCEPT));data[0x49]=5;
 C(!gh_actor_sound_reverb_002cae10(&entry,radius,&reverb)&&!reverb);
 C(!gh_actor_sound_reverb_002cae10(&entry,zero,&reverb)&&reverb==1);
 data[0x49]=7;
 C(!gh_actor_sound_reverb_002cae10(&entry,zero,&reverb)&&!reverb);
 entry.size--;reverb=3;
 C(gh_actor_sound_reverb_002cae10(&entry,zero,&reverb)==GH_VOICE_BOUNDS&&reverb==3);
 data[4]=0;
 C(!gh_actor_sound_reverb_002cae10(&entry,zero,&reverb)&&!reverb&&!entry.bytes&&!entry.size);
}

int main(int argc,char**argv){
 C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));check_seh_volumes(d);gh_audio_registry*r;C(!gh_audio_registry_create(&r)&&!gh_audio_startup_load(r,d));gh_sound_control control={0};C(!gh_sound_control_from_startup(&control,d,r));gh_sound_scene scene={0};C(!gh_sound_scene_from_startup(&scene,&control,r));
 size_t room_size,n;uint8_t*room=read_file(d,"st1/r100.dat",&room_size);gh_bundle bundle;C(!gh_bundle_open(room,room_size,&bundle));gh_heap*heap;C(!gh_heap_create(16*1024*1024,&heap));gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,d);gh_task_record32 records[4]={0};gh_task_manager manager={.records=records,.capacity=4,.count=4,.current_index=-1};gh_task_threads*threads;C(!gh_task_threads_create(&manager,&threads));gh_boot_work work={0};work.room=0x100;loader l={&scene,&bundle,&work,&dvd,heap,threads,0};int32_t slot;C(!gh_task_threads_start(threads,2,load,&l,0,&slot));for(unsigned i=0;!l.done&&i<16;i++){C(!gh_tasks_run_matching_002d52a0(&manager).status&&!gh_dvd_pump(&dvd));}C(l.done&&scene.ready&&!scene.seh.bytes&&!scene.seh.size);
 gh_room_pools pools={0};C(!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,heap));uint8_t*resource=read_file(d,"pl/pl00.dat",&n);gh_bundle data;gh_bundle_entry md,texture;C(!gh_bundle_open(resource,n,&data)&&!gh_bundle_find(&data,"MD",0,&md)&&!gh_bundle_find(&data,"TM3",0,&texture));_Alignas(16) uint8_t object[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;C(!gh_title_player_construct_00107e40(object,sizeof(object),&player));gh_actor_model model={0};int original;C(gh_actor_model_initialize_00149738(&model,&player,&work,&pools,&md,&texture,0,0,GH_STATIC_BINARY32_REFERENCE,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&model.parts_ready);store(object+0x5a8,1);store(player.alias_f0,3);store(player.alias_f0+4,4);store(player.alias_f0+8,5);store(player.alias_f0+12,1);
 gh_audio_output*output;int32_t native;C(!gh_audio_output_create(&output,&native)&&!gh_audio_output_set_gain(output,0));gh_se_mix mix;C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE));gh_se_voice_engine*voices;C(!gh_se_voice_create(r,output,&mix,&voices));gh_game_mt mt;gh_game_mt_seed_0030f2b0(&mt,1);gh_actor_attached_sound source={0};gh_actor_attached_sound_bindings bindings={voices,&control,&scene,&work,&mt};C(!gh_actor_attached_sound_bind(&source,&bindings));gh_motion_sound_request request={.model=&model,.actor=&player,.bank=0,.program=0x1e};uint32_t handle,f;gh_se_voice_info info;
 gh_game_mt expected=mt;uint32_t random;C(!gh_game_mt_next_0030f348(&expected,&random));int round=fegetround();C(!fesetround(FE_UPWARD)&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));gh_actor_motion_status first_status=gh_actor_attached_sound_motion(&source,&request,&handle,&f);if(first_status)fprintf(stderr,"attached status%d frontier%08x detail%d\n",first_status,f,source.detail);C(!first_status&&handle);C(fegetround()==FE_UPWARD&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);C(!fesetround(round));C(!memcmp(&mt,&expected,sizeof(mt))&&model.sound_borrowers==1&&!gh_se_voice_attached_reservations(voices));C(gh_actor_model_release(&model)==GH_ACTOR_MODEL_BUSY);C(!gh_se_voice_query(voices,handle,&info)&&info.pending&&info.attached&&info.attached_model==&model&&info.program==0x1e + (int)(random%2)&&info.rate==14000&&info.source_position[0]==3&&info.source_position[1]>5.29f&&info.source_position[1]<5.31f&&info.position_mode==0&&info.pitch_q12==0);const int16_t*unresolved_pcm;size_t unresolved_frames;C(gh_se_voice_pcm_view(voices,handle,&unresolved_pcm,&unresolved_frames)==GH_VOICE_UNSUPPORTED);uint32_t first=handle; C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x37d760);C(!gh_se_voice_query(voices,first,&info)&&info.pending&&!info.native_voice);C(!gh_actor_attached_sound_abort(&source)&&!model.sound_borrowers); C(!gh_actor_attached_sound_bind(&source,&bindings));request.program=0x161;C(!gh_actor_attached_sound_motion(&source,&request,&first,&f)&&first);
 /* Same address is a new original call after completion, never a cached token. */
 C(!gh_actor_attached_sound_motion(&source,&request,&handle,&f)&&handle!=first&&model.sound_borrowers==2);C(!gh_se_voice_update(voices));gh_voice_status qs=gh_se_voice_query(voices,first,&info);C(!qs&&info.native_voice&&!info.pending&&info.channel<=4);store(player.alias_f0+4,8);C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,first,&info)&&info.source_position[1]>9.29f&&info.source_position[1]<9.31f);
 /* Started detach retains cached coordinates and real playback, releases borrow. */
 C(!gh_se_voice_detach_actor_002ce488(voices,&model)&&!model.sound_borrowers);C(!gh_se_voice_query(voices,first,&info)&&!info.attached&&info.native_voice&&info.source_position[1]>9.29f);ULONGLONG until=GetTickCount64()+3000;uint64_t progress=0;while(GetTickCount64()<until){C(!gh_se_voice_update(voices));if(gh_se_voice_query(voices,first,&info)==GH_VOICE_BOUNDS)break;int active;uint64_t played;C(!gh_audio_output_active(output,info.native_voice,&active,&played));if(played>progress)progress=played;Sleep(5);}C(progress>0&&gh_se_voice_query(voices,first,&info)==GH_VOICE_BOUNDS);
 /* Pending detach takes raw actorF0, without the construction +1.3. */
 C(!gh_actor_attached_sound_motion(&source,&request,&handle,&f)&&model.sound_borrowers==1);C(!gh_se_voice_detach_actor_002ce488(voices,&model)&&!model.sound_borrowers&&!gh_se_voice_query(voices,handle,&info)&&info.source_position[1]==8);C(!gh_actor_attached_sound_abort(&source));
 /* Failure after a committed variant draw keeps one reservation and no redraw. */ request.program=0x1e;
 C(!gh_actor_attached_sound_bind(&source,&bindings));control.gain_bits[0]=0;C(gh_actor_attached_sound_motion(&source,&request,&handle,&f)==GH_ACTOR_MOTION_UNSUPPORTED&&f==0x375630&&!handle&&model.sound_borrowers==1&&gh_se_voice_attached_reservations(voices)==1);expected=mt;C(gh_actor_attached_sound_motion(&source,&request,&handle,&f)==GH_ACTOR_MOTION_UNSUPPORTED&&!memcmp(&mt,&expected,sizeof(mt)));control.gain_bits[0]=0x42fe0000;C(!gh_actor_attached_sound_motion(&source,&request,&handle,&f)&&handle&&!memcmp(&mt,&expected,sizeof(mt))&&!gh_se_voice_attached_reservations(voices));C(!gh_actor_attached_sound_abort(&source)&&!model.sound_borrowers);
 /* Part source is the SAME canonical payload; a copied part descriptor is rejected. */ C(!gh_actor_attached_sound_bind(&source,&bindings));request.program=0x161;request.part=model.parts+2;store(model.parts[2].alias_f0,17);store(model.parts[2].alias_f0+4,19);C(!gh_actor_attached_sound_motion(&source,&request,&handle,&f)&&!gh_se_voice_query(voices,handle,&info)&&info.attached_part==2&&info.source_position[0]==17&&info.source_position[1]>20.29f);gh_actor_part foreign=*request.part;request.part=&foreign;C(gh_actor_attached_sound_motion(&source,&request,&first,&f)==GH_ACTOR_MOTION_ARGUMENT&&!first&&model.sound_borrowers==1);C(!gh_actor_attached_sound_abort(&source)&&!model.sound_borrowers);square_voice_samples(r,voices,&source,&bindings,&model,&player);
 shared_voice_owners(d,heap,&pools,&work,voices,&source,&bindings,&model,&player);
 {
  /* 109A10 consumes the equipped combo's retained CORE override on PL00.
   * Use the actual startup SES, sample table and the player's own model. */
  uint16_t kind;memcpy(&kind,object+0x2fe,2);
  /* A PL00 model alone cannot claim the registered OM362 sweep. */
  const gh_motion_sound_request sweep = {.model = &model, .actor = &player, .bank = 0, .program = 0x141};
  memcpy(object + 0x2fe, &(uint16_t){0x100}, 2);
  C(!gh_actor_attached_sound_bind(&source, &bindings));
  C(gh_actor_attached_sound_motion(&source, &sweep, &handle, &f) == GH_ACTOR_MOTION_UNSUPPORTED &&
    f == 0x2cbf78);
  C(!gh_actor_attached_sound_abort(&source) && !model.sound_borrowers);
  memcpy(object + 0x2fe, &kind, 2);
  for(unsigned om362=0;om362<2;om362++){
   const int16_t cue=om362?0x112:0x11d;
   gh_motion_sound_request hit={.model=&model,.actor=&player,.bank=0,.program=cue};
   C(work.room==0x100&&model.root.bytes==object&&player.original_vtable214==0x41d220);
   C(!gh_actor_attached_sound_bind(&source,&bindings));
   memcpy(object+0x2fe,&(uint16_t){0x101},2);
   C(gh_actor_attached_sound_motion(&source,&hit,&handle,&f)==GH_ACTOR_MOTION_UNSUPPORTED&&f==0x2cbf78);
   C(!gh_actor_attached_sound_abort(&source)&&!model.sound_borrowers);
   memcpy(object+0x2fe,&(uint16_t){0x100},2);
   C(!gh_actor_attached_sound_bind(&source,&bindings));
   C(!gh_actor_attached_sound_motion(&source,&hit,&handle,&f)&&handle&&!f);
   C(!gh_se_voice_query(voices,handle,&info)&&info.attached_model==&model&&info.pending&&
     !info.bank&&info.program==cue&&info.sample_slot==(om362?0x85:0x8f)&&info.rate==(om362?16000:20000));
   /* 112 has no pitch range. Only 11D defers its pitch to update. */
   const int16_t *pcm=NULL;size_t frames=0;
   if(om362){
    C(info.pitch_q12==(16000u*4096u/48000u)&&
      !gh_se_voice_pcm_view(voices,handle,&pcm,&frames)&&pcm&&frames);
   }else C(!info.pitch_q12&&gh_se_voice_pcm_view(voices,handle,&pcm,&frames)==GH_VOICE_UNSUPPORTED);
   gh_sound_span descriptor,tail;gh_adpcm_pcm decoded={0};
   C(!gh_audio_sample_at(r,0,info.sample_slot,&descriptor,&tail)&&descriptor.size==16);
   C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&decoded)&&decoded.frames);
   size_t nonzero=0;for(size_t i=0;i<decoded.frames;i++)nonzero+=decoded.samples[i]!=0;
   frames=decoded.frames;gh_audio_pcm_release(&decoded);
   C(nonzero&&!gh_actor_attached_sound_abort(&source)&&!model.sound_borrowers&&!gh_se_voice_active_nodes(voices));
   memcpy(object+0x2fe,&kind,2);
   printf("PASS R100 PL00 CORE%X sample%X rate%u decoded frames=%zu nonzero=%zu pitch and wrong owner checked\n",(unsigned)cue,(unsigned)info.sample_slot,(unsigned)info.rate,frames,nonzero);
  }
 }
 devil_spawn_sound(d,heap,&pools,&work,output,&bindings);
 request.part=NULL;request.program=0x1e; /* Same 64 EE slots as origin requests; exhaustion precedes MT and borrowing. */
 for(unsigned i=0;i<64;i++)C(!gh_se_voice_request_origin(voices,0,0x160,-1,-1,0,0,&handle)&&handle);C(!gh_actor_attached_sound_bind(&source,&bindings));expected=mt;C(!gh_actor_attached_sound_motion(&source,&request,&handle,&f)&&!handle&&!model.sound_borrowers&&!memcmp(&expected,&mt,sizeof(mt)));C(!gh_actor_attached_sound_abort(&source));gh_se_voice_destroy(voices);
 em03_pending_footstep(d,r,heap,&pools,output,&mix,&bindings);
 gh_audio_output_destroy(output);
 C(!gh_actor_model_release(&model)&&!gh_game_room_pools_release(&pools)&&!gh_task_threads_destroy(threads)&&!gh_heap_destroy(heap));free(resource);free(room);gh_audio_registry_destroy(r);gh_disc_close(d);puts("PASS actualR100/PL00 attachedFoot sameMT variant, shared64EEpool, pitchrange exact37D760, fixedpitch real mutedXAudio2 progress/EOS, same-key reuse, modelborrow/detach/abort, lateerror retry/FEnv");return 0;
}
