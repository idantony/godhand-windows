#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "sound_scene_exit.h"
#include "enemy_se_banks.h"
#include "game_actor_model.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t w(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}
static gh_voice_status probe(void *context,const float position[4],int check,
 gh_se_attached_environment *environment,uint32_t *frontier){
 (void)position;(void)check;
 if(context){*frontier=0x1000;return GH_VOICE_UNSUPPORTED;}
 *environment=(gh_se_attached_environment){.output_mode=1,.gain64_bits=0x3f800000,.se_level_q8=0x5a00,
 .listener_matrix_d0={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1}};*frontier=0;return GH_VOICE_OK;
}
static gh_game_event_status prefetch(void *context,const gh_event_audio_prefetch_request *request,uint32_t *frontier){
 gh_bgm_requests *manager=context;gh_bgm_status status=gh_bgm_event_prefetch_002d1c78(manager,request);
 *frontier=gh_bgm_requests_frontier(manager);
 return status==GH_BGM_UNSUPPORTED?GH_EVENT_UNSUPPORTED:status?GH_EVENT_CALLEE:GH_EVENT_OK;
}
int main(int argc,char**argv){
 gh_disc*d;gh_audio_registry*r;gh_heap*h;gh_sound_control control={0};gh_sound_scene scene={0};gh_audio_output*out;int32_t native_error;
 C(argc==2&&!gh_disc_open(argv[1],&d)&&!gh_audio_registry_create(&r)&&!gh_heap_create(64*1024*1024,&h));
 C(!gh_audio_startup_load(r,d)&&!gh_sound_control_from_startup(&control,d,r)&&!gh_sound_scene_from_startup(&scene,&control,r));
 C(!gh_audio_output_create(&out,&native_error)&&!gh_audio_output_set_gain(out,0));
 gh_se_mix mix;gh_se_voice_engine*voices;C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(r,out,&mix,&voices)&&!gh_se_voice_bind_origin_seh(voices,NULL,0));
 C(!gh_se_voice_bind_effect_config(voices,&control.effects));
 gh_bgm_requests*bgm;C(!gh_bgm_requests_create(r,&control,d,h,&bgm));size_t en=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(en);gh_adx_key key;
 C(elf&&!gh_disc_read_boot_elf(d,0,elf,en)&&!gh_adx_key_from_elf(elf,en,&key)&&!gh_bgm_requests_enable_native(bgm,&key,1,GH_BGM_GAIN_NATIVE_DB_REFERENCE));free(elf);
 gh_boot_work work={0};C(!gh_bgm_event_set_002d15a8(bgm,0,0,0)&&!gh_bgm_event_start_002d1610(bgm,0,0,0));
 gh_bgm_request_view v;C(!gh_bgm_requests_inspect(bgm,0,&v)&&v.transport.started&&v.transport.submitted_frames&&v.transport.muted);const uint8_t*encoded=v.encoded.data;
 for(unsigned i=0;i<10;i++)C(!gh_bgm_requests_update_002d0938(bgm,&work));
 /* Real pending PCM requests: cancel original EE nodes before SDE update;
  * no voice is falsely said to have played or completed. */
 uint32_t active_handle;gh_se_voice_info active_info;int native_active;uint64_t played=0;
 C(!gh_se_voice_request_origin(voices,0,0x2d,-1,-1,0,0,&active_handle)&&active_handle&&!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,active_handle,&active_info));
 for(unsigned i=0;i<100&&!played;i++){Sleep(5);C(!gh_audio_output_active(out,active_info.native_voice,&native_active,&played));}C(native_active&&played);
 uint32_t a,b;C(!gh_se_voice_request_origin(voices,0,0x15e,-1,-1,0,0,&a)&&a&&!gh_se_voice_request_origin(voices,0,0x160,-1,-1,0,0,&b)&&b&&gh_se_voice_active_nodes(voices)==3);
 /* Test setup commits actual r020 SES through the same native registry. */
 size_t fi;gh_disc_entry de;C(!gh_disc_find(d,"se/r020.ses",&fi)&&!gh_disc_entry_at(d,fi,&de));uint8_t*ses=malloc((size_t)de.size);C(ses&&!gh_disc_read(d,fi,0,ses,(size_t)de.size)&&!gh_audio_commit_se(r,2,ses,(size_t)de.size,&scene.bank2));free(ses);gh_audio_token token=scene.bank2;
 gh_sound_scene_exit state;C(!gh_sound_scene_exit_bind(&state,&scene,bgm,voices));control.flags_ac=control.flags_b0=0xffffffff;
 C(!gh_sound_scene_exit_begin_002caa00(&state)&&gh_se_voice_active_nodes(voices)==1);C(control.flags_ac==0xffc7ffffu&&control.flags_b0==0xffc7ffffu);
 C(!gh_bgm_requests_inspect(bgm,0,&v)&&(v.request_flags&0x100000)&&w(v.original_scalars+0xc8)==0x41a00000&&w(v.original_scalars+0x18)==0x3c23d70a);
 int ready=-1;C(!gh_sound_scene_exit_wait_002cab58(&state,&ready)&&!ready);
 gh_sound_exit_observation observed;int original_ready=ready;
 C(!gh_sound_scene_exit_observe_wait(&state,&ready,&observed)&&ready==original_ready&&observed.se_nodes==gh_se_voice_active_nodes(voices)&&ready==(observed.bgm_ready&&!observed.se_nodes));
 C(gh_sound_scene_exit_observe_wait(&state,&ready,NULL)==GH_SOUND_EXIT_ARGUMENT);C(!(v.stream_flags&2));
 /* Pump this real SE backend independently to inspect the exact wait
  * boundary; production caller also pumps its BGM every timed frame. */
 for(unsigned i=0;i<12;i++){C(!gh_se_voice_update(voices)&&!gh_sound_scene_exit_wait_002cab58(&state,&ready)&&!ready);}
 C(!gh_se_voice_update(voices)&&!gh_sound_scene_exit_wait_002cab58(&state,&ready)&&ready);
 C(!gh_sound_scene_exit_observe_wait(&state,&ready,&observed)&&ready&&observed.bgm_ready&&!observed.se_nodes);
 /* Keep only real startup masks; unrelated forced flags would request an
  * unported BGM branch. Countdown pause occurs on21st, not20th update. */
 control.flags_ac=control.flags_b0=0x800000;
 for(unsigned i=0;i<20;i++)C(!gh_bgm_requests_update_002d0938(bgm,&work));C(!gh_bgm_requests_inspect(bgm,0,&v)&&!(v.stream_flags&2)&&w(v.original_scalars+0xc8)==0);
 C(!gh_bgm_requests_update_002d0938(bgm,&work)&&!gh_bgm_requests_inspect(bgm,0,&v)&&(v.stream_flags&2)&&v.encoded.data==encoded&&v.prepared);
 /* Positive native ownership cannot be hidden behind a false emptyheap. */
 ses=malloc((size_t)de.size);gh_audio_token extra;C(ses&&!gh_disc_read(d,fi,0,ses,(size_t)de.size)&&!gh_audio_commit_se(r,4,ses,(size_t)de.size,&extra));free(ses);control.unload_a4=0x12345678;
 C(gh_sound_scene_exit_finalize_002ca910(&state)==GH_SOUND_EXIT_UNSUPPORTED&&state.frontier==0x2cd890&&state.detail==4&&state.final_stage==3&&control.unload_a4==0x12345678&&gh_audio_token_complete(r,extra));
 C(!gh_audio_release_bank(r,4));
 C(gh_sound_scene_exit_finalize_002ca910(&state)==GH_SOUND_EXIT_OK&&state.final_stage==5&&control.room_heaps[0].closed&&control.room_heaps[1].closed&&!control.unload_a4);
 C(!gh_audio_token_complete(r,token)&&gh_audio_startup_ready(r,NULL,NULL,NULL)&&!(control.flags_ac&0x800000));
 C(!gh_bgm_requests_inspect(bgm,0,&v)&&v.encoded.data==encoded&&v.prepared); /* bank2 unload preserves BGM0 owner */
 /* Shutdown releases the paused stream retained by normal room exit and a
  * playing stream. Verify the shared heap while the pool is alive. */
 C(!gh_bgm_event_set_002d15a8(bgm,0,0,0)&&gh_bgm_requests_active(bgm)==2&&gh_heap_used(h));
 C(!gh_bgm_event_start_002d1610(bgm,0,0,0)&&!gh_bgm_requests_inspect(bgm,1,&v));
 C(v.transport.started&&v.transport.submitted_frames&&v.transport.muted);
 C(!gh_se_voice_request_origin(voices,0,0x160,-1,-1,0,0,&a)&&a&&!gh_se_voice_update(voices));
 C(!gh_se_voice_query(voices,a,&active_info)&&active_info.native_voice);
 C(!gh_se_voice_request_origin(voices,0,0x15e,-1,-1,0,0,&b)&&b);
 control.field30=11;control.field_a8=12;control.flags_ac=13;control.flags_b0=14;
 control.ts_head2c=&scene.ts_rows[0];
 uint8_t borrowed=1;scene.seh.bytes=scene.bmh.bytes=scene.ts.bytes=&borrowed;
 C(!gh_sound_shutdown_release_linked(&state));
 C(!gh_bgm_requests_active(bgm)&&!gh_bgm_requests_pending(bgm)&&!gh_heap_used(h));
 C(!gh_se_voice_query(voices,a,&active_info)&&active_info.native_voice&&gh_se_voice_query(voices,b,&active_info)==GH_VOICE_BOUNDS);
 C(!gh_se_voice_update(voices)&&!gh_se_voice_update(voices)&&!gh_se_voice_active_nodes(voices));
 C(!control.flags_ac&&!control.flags_b0&&!control.field30&&!control.field_a8);
 C(!scene.seh.bytes&&!scene.bmh.bytes&&!scene.ts.bytes&&control.ts_head2c==&scene.ts_rows[0]);
 C(!gh_bgm_event_set_002d15a8(bgm,0,0,0)&&gh_bgm_requests_active(bgm)==1);
 C(!gh_sound_shutdown_release_linked(&state)&&!gh_bgm_requests_active(bgm)&&!gh_heap_used(h));
 /* Full reset uses the same owners, actual registered/pending dynamic SE,
  * pending BGM0 and registered BGM1. No provider identity is destroyed. */
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,d);gh_event_audio_channel1 event={0};
 C(!gh_event_audio_channel1_bind(&event,&control,&dvd,h)&&!gh_event_audio_channel1_bind_registry(&event,r)&&!gh_event_audio_channel1_bind_lifecycle(&event,bgm));
 C(!gh_bgm_event_set_002d15a8(bgm,0,0,0));
 C(gh_sound_shutdown_reset_tables(&state,&event)==GH_SOUND_EXIT_BUSY&&gh_audio_startup_ready(r,0,0,0));
 C(!gh_sound_shutdown_release_linked(&state));
 C(!gh_se_voice_request_origin(voices,0,0x160,-1,-1,0,0,&a)&&!gh_se_voice_update(voices));
 C(gh_sound_shutdown_reset_tables(&state,&event)==GH_SOUND_EXIT_UNSUPPORTED&&state.frontier==0x375180&&gh_audio_startup_ready(r,0,0,0));
 C(!gh_sound_shutdown_release_linked(&state)&&!gh_se_voice_update(voices)&&!gh_se_voice_update(voices));
 C(!gh_se_voice_driver_busy_00375180(voices));
 /* Same real PL00 death descriptor and existing attached service; the actor
  * is borrowed, never destroyed by a sound-table reset. */
 C(!gh_se_voice_bind_pitch_reference(voices,d));
 work.room=0x101;uint8_t raw[0x1980]={0};memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){2},4);memcpy(raw+0xb0,(float[]){0,0,1,1},16);
 gh_actor_model model={.bound=1,.parts_ready=1,.work=&work,.root={.bytes=raw,.size=sizeof(raw),.alias_f0=raw+0xb0,.original_vtable214=0x41d220}};model.native_identity=&model;
 uint32_t borrowed_handle=0;
 C(!gh_se_voice_request_attached(voices,&model,&borrowed_handle,&model,-1,0,0xd6,0,0,probe,NULL,NULL,NULL,&borrowed_handle)&&borrowed_handle&&model.sound_borrowers==1);
 model.native_identity=NULL;C(gh_se_voice_reset_table_002cda48(voices)==GH_VOICE_UNSUPPORTED&&model.sound_borrowers==1);
 model.native_identity=&model;C(!gh_se_voice_reset_table_002cda48(voices)&&!model.sound_borrowers&&model.bound&&gh_se_voice_query(voices,borrowed_handle,&active_info)==GH_VOICE_BOUNDS);
 uint32_t newer=0;C(!gh_se_voice_request_attached(voices,&model,&newer,&model,-1,0,0xd6,0,0,probe,NULL,NULL,NULL,&newer)&&newer&&newer!=borrowed_handle);
 C(!gh_se_voice_reset_table_002cda48(voices)&&!model.sound_borrowers);
 uint32_t reservation=0;C(gh_se_voice_request_attached(voices,&model,&reservation,&model,-1,0,0xd6,0,0,probe,&model,NULL,NULL,&reservation)==GH_VOICE_UNSUPPORTED&&model.sound_borrowers==1);
 C(gh_se_voice_attached_reservations(voices)==1&&!gh_se_voice_reset_table_002cda48(voices)&&!gh_se_voice_attached_reservations(voices)&&!model.sound_borrowers);
 C(!gh_event_audio_channel1_service(&event,GH_EVENT_AUDIO_PREPARE_002D1900,1,0,&ready,&state.frontier));
 for(unsigned i=0;i<16&&gh_dvd_check(&dvd,event.job);i++)C(!gh_dvd_pump(&dvd));
 C(!gh_event_audio_channel1_tick_002d0068(&event)&&event.flags==7&&gh_audio_event_afs_owner(r)==&event);
 gh_heap *room_heap;C(!gh_heap_create(8*1024*1024,&room_heap));
 gh_enemy_se_bindings bindings={.control=&control,.registry=r,.disc=d,.dvd=&dvd,.default_heap=h,.room_heap=room_heap,.voices=voices};gh_enemy_se_banks *banks;
 C(!gh_enemy_se_banks_from_startup(&bindings,&banks));work.room=0x100;int32_t slot;int loaded=0;
 C(!gh_enemy_se_request_002cb278(banks,&work,0x20a,&slot)&&slot==1);
 for(unsigned i=0;i<50&&!loaded;i++){C(!gh_dvd_pump(&dvd)&&!gh_enemy_se_banks_update_002cf440(banks)&&!gh_enemy_se_ready_002cb778(banks,1,&loaded));}C(loaded);
 gh_enemy_se_slot_view bank_view;C(!gh_enemy_se_slot_at(banks,1,&bank_view));gh_audio_token dynamic=bank_view.token;
 C(!gh_enemy_se_request_002cb278(banks,&work,0x200,&slot)&&slot==7&&!gh_enemy_se_slot_at(banks,slot,&bank_view)&&gh_dvd_check(&dvd,bank_view.job));uint32_t cancelled=bank_view.job;
 C(gh_bgm_event_set_prefix_002d15a8(bgm,0,0,0)==GH_BGM_UNSUPPORTED&&gh_bgm_requests_pending(bgm)==1&&!gh_bgm_requests_active(bgm));
 scene.ready=1;gh_event_audio_channel1 foreign=event;
 C(gh_sound_shutdown_reset_tables(&state,&foreign)==GH_SOUND_EXIT_UNSUPPORTED&&state.frontier==0x322f58&&gh_audio_token_complete(r,dynamic)&&scene.ready);
 C(!gh_sound_shutdown_reset_tables(&state,&event)&&!scene.ready&&scene.startup_bound);
 C(!gh_heap_used(h)&&!gh_heap_used(room_heap)&&!gh_dvd_check(&dvd,cancelled)&&!gh_audio_token_complete(r,dynamic)&&!gh_audio_startup_ready(r,0,0,0));
 for(int16_t bank=0;bank<48;bank++){gh_sound_span views[4];C(gh_audio_bank_views(r,bank,views,views+1,views+2,views+3)==GH_AUDIO_NOT_FOUND);}
 gh_sound_span bgm_table;C(gh_audio_bgm0_table(r,&bgm_table)==GH_AUDIO_NOT_FOUND&&!gh_audio_event_afs_owner(r));
 C(event.control==&control&&event.requests==bgm&&event.registry==r&&event.mode==-1&&event.event_no==-1);
 C(control.enemy_se_banks==banks&&!gh_bgm_requests_active(bgm)&&!gh_bgm_requests_pending(bgm)&&!gh_se_voice_active_nodes(voices));
 C(!gh_sound_shutdown_reset_tables(&state,&event)); /* idempotent empty tables */
 ses=malloc((size_t)de.size);C(ses&&!gh_disc_read(d,fi,0,ses,(size_t)de.size));gh_audio_token later;
 C(gh_audio_commit_se(r,48,ses,(size_t)de.size,&later)==GH_AUDIO_ARGUMENT&&gh_audio_commit_se(r,51,ses,(size_t)de.size,&later)==GH_AUDIO_ARGUMENT);
 C(!gh_audio_commit_se(r,4,ses,(size_t)de.size,&later)&&later.generation>extra.generation&&!gh_audio_token_complete(r,extra));free(ses);
 C(!gh_audio_release_bank(r,4)&&!gh_audio_startup_load(r,d)); /* SAME registry can reload */
 C(!gh_bgm_event_set_002d15a8(bgm,0,0,0)&&!gh_sound_shutdown_release_linked(&state));
 C(!gh_event_audio_channel1_service(&event,GH_EVENT_AUDIO_PREPARE_002D1900,1,0,&ready,&state.frontier)&&gh_dvd_check(&dvd,event.job));cancelled=event.job;
 C(!gh_sound_shutdown_reset_tables(&state,&event)&&!gh_dvd_check(&dvd,cancelled)&&!gh_heap_used(h));
 C(!gh_enemy_se_banks_destroy(banks)&&!gh_heap_destroy(room_heap));
 /* Reload both persistent banks to exercise rejection at each owner. */
 C(!gh_audio_startup_load(r,d));
 C(gh_sound_heap_close_002cd780(&state,0x602f80)==GH_SOUND_EXIT_UNSUPPORTED&&state.detail==0&&!control.startup_heap.closed);
 C(!gh_audio_release_bank(r,0));
 C(gh_sound_heap_close_002cd780(&state,0x602f80)==GH_SOUND_EXIT_UNSUPPORTED&&state.detail==3&&!control.startup_heap.closed);
 C(!gh_audio_release_bank(r,3)&&!gh_sound_heap_close_002cd780(&state,0x602f80)&&control.startup_heap.closed);
 C(!gh_sound_heap_close_002cd780(&state,0x602f80));
 /* Warm-start must not use cold startup or open either room heap. */
 C(!gh_sound_heap_close_002cd780(&state,0x6036a0)&&!gh_sound_heap_close_002cd780(&state,0x603310)&&!gh_sound_heap_close_002cd780(&state,0x602f80));
 gh_sound_warm_start warm={0},unbound={.stage=1};
 C(gh_sound_warm_start_002c9f58(&unbound,&state,&event,d,1)==GH_SOUND_EXIT_ARGUMENT&&control.startup_heap.closed);
 C(gh_sound_warm_start_002c9f58(&warm,&state,&event,d,1)==GH_SOUND_EXIT_BUSY&&!warm.stage&&control.startup_heap.closed);
 C(!gh_bgm_requests_finish_native(bgm)&&!gh_se_voice_finish_external_adx(voices));
 control.startup_heap.identity_verified=0;
 C(gh_sound_warm_start_002c9f58(&warm,&state,&event,d,1)==GH_SOUND_EXIT_ARGUMENT&&!warm.stage&&control.startup_heap.closed);
 control.startup_heap.identity_verified=1;
 C(gh_sound_warm_start_002c9f58(&warm,&state,&event,d,1)==GH_SOUND_EXIT_BUSY&&!warm.stage&&warm.frontier==0x2cff90&&control.startup_heap.closed);
 C(!gh_sound_shutdown_reset_tables(&state,&event));
 for(unsigned i=0;i<6;i++){float custom=(float)(11*(i+1));memcpy(control.gain_bits+i,&custom,4);}control.output_mode=2;
 uint32_t gains[6];memcpy(gains,control.gain_bits,sizeof(gains));uint8_t output_mode=control.output_mode;
 control.event_mask50=3;control.listener_mode110=9;control.listener_position_c0[0]=0x3f800000;control.recent[0]=(gh_sound_recent){3,4,5};control.recent_pos=5;
 float actual_gain=-1;C(!gh_audio_output_get_gain(out,&actual_gain)&&actual_gain==0);
 gh_audio_effect_record published[2];memcpy(published,control.effects.published,sizeof(published));
 uint16_t second_left=control.effects.group0[1].left;control.effects.group0[1].left=129;
 gh_sound_exit_status warm_status=gh_sound_warm_start_002c9f58(&warm,&state,&event,d,1);fprintf(stderr,"WARM status%d stage%u frontier%08x detail%d\n",warm_status,warm.stage,warm.frontier,warm.detail);
 C(warm_status==GH_SOUND_EXIT_UNSUPPORTED&&warm.stage==4&&warm.frontier==0x3749d8);
 C(!control.startup_heap.closed&&control.room_heaps[0].closed&&control.room_heaps[1].closed&&control.effects.group==-1);
 control.effects.group0[1].left=second_left;
 C(!gh_sound_warm_start_002c9f58(&warm,&state,&event,d,1)&&warm.stage==5&&!warm.frontier&&control.effects.group==0);
 C(!memcmp(published,control.effects.published,sizeof(published))&&control.effects.pending[0].type==3);
 C(!memcmp(gains,control.gain_bits,sizeof(gains))&&control.output_mode==output_mode&&!gh_audio_output_get_gain(out,&actual_gain)&&actual_gain==0);
 C(control.event_mask50==0x80000000u&&!control.listener_mode110&&!control.listener_position_c0[0]&&control.listener_position_c0[3]==0x3f800000&&!control.recent_pos&&control.recent[0].bank==-1&&control.recent[0].program==-1&&!control.recent[0].key);
 gh_bgm_automatic_state automatic;C(gh_bgm_requests_automatic_state(bgm,&automatic)&&automatic.current128==-2);
 C(!gh_se_voice_warm_ready(voices)&&!gh_bgm_requests_warm_ready(bgm,d)&&gh_bgm_requests_enable_native(bgm,&key,1,GH_BGM_GAIN_NATIVE_DB_REFERENCE)==GH_BGM_BUSY);
 for(int16_t bank=0;bank<48;bank++){gh_sound_span views[4];C(gh_audio_bank_views(r,bank,views,views+1,views+2,views+3)==GH_AUDIO_NOT_FOUND);}
 C(gh_audio_bgm0_table(r,&bgm_table)==GH_AUDIO_NOT_FOUND&&!gh_audio_event_afs_owner(r)&&!gh_heap_used(h));
 control.event_mask50=123;C(!gh_sound_warm_start_002c9f58(&warm,&state,&event,d,1)&&warm.stage==5&&control.event_mask50==123);
 C(gh_sound_warm_start_002c9f58(&warm,&state,&event,d,0)==GH_SOUND_EXIT_ARGUMENT&&control.event_mask50==123);
 /* EXPLICIT TEST PRECONDITION after the empty-registry warm assertions.
  * This is not inside warm init, does not complete group0, and executes no
  * gameplay. Use the SAME native BGM manager, not a replacement owner. */
 fprintf(stderr,"WARM_TEST_RELOAD {\"explicit_test_only\":true,\"warm_stage\":%u,\"frontier\":%u}\n",(unsigned)warm.stage,warm.frontier);
 gh_sound_warm_start incomplete=warm;incomplete.stage=4;
 C(gh_sound_startup_reload_002ca798(&incomplete,&state,&event,d)==GH_SOUND_EXIT_ARGUMENT&&!gh_audio_startup_ready(r,0,0,0));
 gh_event_audio_channel1 foreign_event=event;foreign_event.control=NULL;
 C(gh_sound_startup_reload_002ca798(&warm,&state,&foreign_event,d)==GH_SOUND_EXIT_ARGUMENT&&!gh_audio_startup_ready(r,0,0,0));
 control.startup_heap.closed=1;
 C(gh_sound_startup_reload_002ca798(&warm,&state,&event,d)==GH_SOUND_EXIT_UNSUPPORTED&&state.frontier==0x2cd638&&!gh_audio_startup_ready(r,0,0,0));
 control.startup_heap.closed=0;event.register_pending=1;
 C(gh_sound_startup_reload_002ca798(&warm,&state,&event,d)==GH_SOUND_EXIT_BUSY&&state.frontier==0x2ca798&&!gh_audio_startup_ready(r,0,0,0));event.register_pending=0;
 C(!gh_sound_startup_reload_002ca798(&warm,&state,&event,d)&&gh_audio_startup_ready(r,0,0,0)&&warm.stage==5&&!warm.frontier&&control.effects.group==0);
 C(!memcmp(gains,control.gain_bits,sizeof(gains))&&control.output_mode==output_mode&&!gh_audio_output_get_gain(out,&actual_gain)&&actual_gain==0);
 /* Pending CORE borrows block replacement before a bank is invalidated. */
 uint32_t retained_handle;C(!gh_se_voice_request_origin(voices,0,0x15e,-1,-1,0,0,&retained_handle)&&retained_handle);
 gh_sound_span old_views[4],after_views[4];C(!gh_audio_bank_views(r,0,old_views,old_views+1,old_views+2,old_views+3));
 C(gh_sound_startup_reload_002ca798(&warm,&state,&event,d)==GH_SOUND_EXIT_BUSY&&state.frontier==0x2cf310&&state.detail==0);
 C(!gh_audio_bank_views(r,0,after_views,after_views+1,after_views+2,after_views+3)&&!memcmp(old_views,after_views,sizeof(old_views)));
 gh_se_voice_discard_unsubmitted_bank_002cbe68(voices,0);C(!gh_se_voice_active_nodes(voices));
 C(!gh_sound_startup_reload_002ca798(&warm,&state,&event,d));
 uint32_t next_handle;C(!gh_se_voice_request_origin(voices,0,0x15e,-1,-1,0,0,&next_handle)&&next_handle&&next_handle!=retained_handle);
 gh_se_voice_discard_unsubmitted_bank_002cbe68(voices,0);C(!gh_se_voice_active_nodes(voices));
 C(!gh_bgm_event_set_002d15a8(bgm,0,0,0));
 C(gh_bgm_requests_active(bgm)==1&&gh_sound_startup_reload_002ca798(&warm,&state,&event,d)==GH_SOUND_EXIT_BUSY&&state.frontier==0x2cff90);
 C(!gh_bgm_event_start_002d1610(bgm,0,0,0));
 gh_sound_span before_bgm,after_bgm;C(!gh_audio_bgm0_table(r,&before_bgm));
 C(gh_sound_startup_reload_002ca798(&warm,&state,&event,d)==GH_SOUND_EXIT_BUSY&&state.frontier==0x2cff90);
 C(!gh_audio_bgm0_table(r,&after_bgm)&&before_bgm.data==after_bgm.data&&before_bgm.size==after_bgm.size);
 C(!gh_bgm_requests_inspect(bgm,0,&v)&&v.prepared&&v.transport.prepared&&v.transport.started&&v.transport.muted&&v.transport.submitted_frames);
 for(unsigned i=0;i<100&&!v.transport.completed_frames;i++){
  Sleep(5);C(!gh_bgm_requests_update_002d0938(bgm,&work)&&!gh_bgm_requests_inspect(bgm,0,&v));
 }
 C(v.transport.completed_frames&&v.transport.completed_frames<=v.transport.submitted_frames);
 fprintf(stderr,"WARM_TEST_ADX {\"same_manager\":true,\"prepared\":%d,\"started\":%d,\"muted\":%d,\"submitted_frames\":%llu,\"completed_frames\":%llu}\n",v.prepared,v.transport.started,v.transport.muted,(unsigned long long)v.transport.submitted_frames,(unsigned long long)v.transport.completed_frames);
 C(!gh_sound_shutdown_release_linked(&state)&&!gh_bgm_requests_active(bgm)&&!gh_bgm_requests_pending(bgm)&&!gh_heap_used(h));
 /* Event output remains OFF after warm prefix. Actual EV01 software
  * prefetch must still reject device start until the production host has
  * completed warm initialization and explicitly enabled Event output. */
 C(!gh_event_audio_channel1_bind_prefetch(&event,prefetch,bgm));
 C(!gh_event_audio_channel1_service(&event,GH_EVENT_AUDIO_PREPARE_002D1900,1,0,&ready,&state.frontier));
 for(unsigned i=0;i<16&&gh_dvd_check(&dvd,event.job);i++)C(!gh_dvd_pump(&dvd));
 C(!gh_event_audio_channel1_tick_002d0068(&event)&&!gh_event_audio_channel1_tick_002d0068(&event)&&event.flags==15);
 C(!gh_event_audio_channel1_service(&event,GH_EVENT_AUDIO_START_002D1A30,1,-1,&ready,&state.frontier)&&!gh_bgm_requests_inspect(bgm,0,&v));
 C(v.linked&&!v.prepared&&!v.transport.started&&!v.transport.submitted_frames);
 int original=123;
 C(gh_bgm_event_start_002d1d00(bgm,1,0,0,&original)==GH_BGM_UNSUPPORTED&&!original&&gh_bgm_requests_frontier(bgm)==0x3734f0);
 C(!gh_bgm_requests_inspect(bgm,0,&v)&&!v.prepared&&!v.transport.started&&!v.transport.submitted_frames);
 fprintf(stderr,"WARM_TEST_EVENT_OUTPUT {\"enabled_by_warm\":false,\"software_prefetch\":true,\"device_submitted_frames\":0,\"start_frontier\":3618032}\n");
 C(!gh_bgm_event_enable_output(bgm)&&!gh_bgm_event_start_002d1d00(bgm,1,0,0,&original)&&original==1);
 C(!gh_bgm_requests_inspect(bgm,0,&v)&&v.prepared&&v.transport.started&&v.transport.muted&&v.transport.submitted_frames);
 C(!gh_sound_shutdown_release_linked(&state)&&!gh_sound_shutdown_reset_tables(&state,&event)&&!gh_heap_used(h));
 /* The retained real XAudio device still consumes a muted platform PCM
  * buffer. This is not game playback, group0 restoration or title execution. */
 int16_t samples[4800]={0};gh_adpcm_pcm platform_pcm={.samples=samples,.frames=4800};uint32_t platform_voice;played=0;
 C(!gh_audio_output_play(out,&platform_pcm,48000,1,1,&platform_voice));
 for(unsigned i=0;i<100&&!played;i++){Sleep(5);C(!gh_audio_output_active(out,platform_voice,&native_active,&played));}C(played);
 C(!gh_audio_output_stop(out,platform_voice)&&!gh_bgm_requests_finish_native(bgm)&&!gh_se_voice_finish_external_adx(voices));
 C(!gh_event_audio_channel1_shutdown(&event));
 gh_bgm_requests_destroy(bgm);gh_se_voice_destroy(voices);gh_audio_output_destroy(out);C(!gh_heap_used(h)&&!gh_heap_destroy(h));gh_audio_registry_destroy(r);gh_disc_close(d);
 puts("PASS real muted scene exit plus64 voice/52 logical SE/16 BGM/2 data reset, pending and borrowed owners, actual cancellations, strict identity and monotonic reload");return 0;
}
