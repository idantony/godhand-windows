/* Original source semantics from actual patched ELF, upstream MIT pin
 * eaae18d0dfab1f9a0df276ae5ca1581ad326faf3. See private evidence JSON. */
#include "sound_scene_exit.h"
#include "enemy_se_banks.h"
#include <string.h>
#include <stdlib.h>
static gh_sound_exit_status bad(gh_sound_scene_exit*s,uint32_t f,int detail,gh_sound_exit_status e){s->frontier=f;s->detail=detail;return e;}
static int valid(const gh_sound_scene_exit*s){return s&&s->scene&&s->scene->control&&s->scene->control->initialized&&s->scene->registry&&s->bgm&&s->voices;}
gh_sound_exit_status gh_sound_scene_exit_bind(gh_sound_scene_exit*s,gh_sound_scene*scene,gh_bgm_requests*b,gh_se_voice_engine*v){
 if(!s||!scene||!scene->startup_bound||!scene->control||!scene->control->initialized||!b||!v||!gh_bgm_requests_uses_owners(b,scene->registry,scene->control)||!gh_se_voice_uses_registry(v,scene->registry))return GH_SOUND_EXIT_ARGUMENT;
 *s=(gh_sound_scene_exit){.scene=scene,.bgm=b,.voices=v};return GH_SOUND_EXIT_OK;
}
static gh_sound_exit_status clear_room_sound_views(gh_sound_scene_exit *s)
{
 /* 2CB070 clears +24, +20 and +28. The +2C linked list belongs to 2CB080. */
 s->scene->bmh=(gh_bundle_entry){0};
 s->scene->seh=(gh_bundle_entry){0};
 s->scene->ts=(gh_bundle_entry){0};
 gh_voice_status error=gh_se_voice_bind_origin_seh(s->voices,NULL,0);
 return error?bad(s,0x2cb070,error,GH_SOUND_EXIT_NATIVE):GH_SOUND_EXIT_OK;
}

gh_sound_exit_status gh_sound_shutdown_release_linked(gh_sound_scene_exit *s)
{
 if(!valid(s))return GH_SOUND_EXIT_ARGUMENT;
 gh_voice_status se=gh_se_voice_stop_linked_for_shutdown(s->voices);
 if(se)return bad(s,gh_se_voice_frontier(s->voices),se,GH_SOUND_EXIT_NATIVE);
 gh_bgm_status bgm=gh_bgm_requests_release_linked_for_shutdown(s->bgm);
 if(bgm)return bad(s,gh_bgm_requests_frontier(s->bgm),bgm,GH_SOUND_EXIT_NATIVE);
 gh_sound_control *control=s->scene->control;
 control->flags_ac=0;
 control->flags_b0=0;
 control->field30=0;
 control->field_a8=0;
 s->frontier=0;s->detail=0;
 return clear_room_sound_views(s);
}

gh_sound_exit_status gh_sound_scene_exit_begin_002caa00(gh_sound_scene_exit*s){
 if(!valid(s))return GH_SOUND_EXIT_ARGUMENT;if(s->begun)return GH_SOUND_EXIT_BUSY;s->frontier=0;
 gh_sound_control*c=s->scene->control;c->flags_b0=(c->flags_b0&0xffc7ffffu)|0x800000;c->flags_ac=(c->flags_ac&0xffc7ffffu)|0x800000;
 gh_voice_status ve=gh_se_voice_scene_exit_begin(s->voices);if(ve)return bad(s,gh_se_voice_frontier(s->voices),ve,ve==GH_VOICE_UNSUPPORTED?GH_SOUND_EXIT_UNSUPPORTED:GH_SOUND_EXIT_NATIVE);
 gh_bgm_status be=gh_bgm_requests_scene_exit_begin(s->bgm);if(be)return bad(s,gh_bgm_requests_frontier(s->bgm),be,be==GH_BGM_UNSUPPORTED?GH_SOUND_EXIT_UNSUPPORTED:GH_SOUND_EXIT_NATIVE);
 gh_sound_exit_status cleared=clear_room_sound_views(s);if(cleared)return cleared;
 s->begun=1;s->frontier=0;return GH_SOUND_EXIT_OK;
}
gh_sound_exit_status gh_sound_scene_exit_wait_002cab58(gh_sound_scene_exit*s,int*out){
 if(!valid(s)||!out||!s->begun)return GH_SOUND_EXIT_ARGUMENT;int ready;gh_bgm_status e=gh_bgm_requests_scene_exit_ready(s->bgm,&ready);
 if(e)return bad(s,0x2cab58,e,GH_SOUND_EXIT_NATIVE);*out=ready&&!gh_se_voice_active_nodes(s->voices);s->frontier=0;return GH_SOUND_EXIT_OK;
}
gh_sound_exit_status gh_sound_scene_exit_observe_wait(gh_sound_scene_exit*s,int*out,gh_sound_exit_observation*observation){
 if(!valid(s)||!out||!observation||!s->begun)return GH_SOUND_EXIT_ARGUMENT;
 int ready;gh_bgm_status e=gh_bgm_requests_scene_exit_ready(s->bgm,&ready);
 if(e)return bad(s,0x2cab58,e,GH_SOUND_EXIT_NATIVE);
 observation->bgm_ready=ready;observation->se_nodes=gh_se_voice_active_nodes(s->voices);
 *out=ready&&!observation->se_nodes;s->frontier=0;return GH_SOUND_EXIT_OK;
}
static gh_sound_exit_status release_bank(gh_sound_scene_exit*s,int16_t bank){
 if(s->scene->control->enemy_se_banks){gh_enemy_se_slot_view view;gh_enemy_se_banks*owner=s->scene->control->enemy_se_banks;if(gh_enemy_se_slot_at(owner,bank,&view)==GH_ENEMY_SE_OK){gh_enemy_se_status error=gh_enemy_se_release_002cf310(owner,bank);if(error)return bad(s,gh_enemy_se_frontier(owner),error,error==GH_ENEMY_SE_BUSY?GH_SOUND_EXIT_BUSY:GH_SOUND_EXIT_UNSUPPORTED);}}
 if(gh_se_voice_bank_in_use(s->voices,bank)){
  gh_sound_exit_status status=gh_se_voice_bank_nodes(s->voices,bank)?GH_SOUND_EXIT_UNSUPPORTED:GH_SOUND_EXIT_BUSY;
  return bad(s,0x2cbe68,bank,status);
 }
 gh_sound_span a,b,c,d;gh_audio_status e=gh_audio_bank_views(s->scene->registry,bank,&a,&b,&c,&d);
 if(e==GH_AUDIO_NOT_FOUND)return GH_SOUND_EXIT_OK;if(e)return bad(s,0x2cf310,e,GH_SOUND_EXIT_NATIVE);
 /* Current caller waited until the real EE voice list was empty. Active
  * bank unregister/IOP consequences remain precise2CBE68 unsupported above. */
 e=gh_audio_release_bank(s->scene->registry,bank);if(e)return bad(s,0x2cf310,e,GH_SOUND_EXIT_NATIVE);return GH_SOUND_EXIT_OK;
}
gh_sound_exit_status gh_sound_heap_close_002cd780(gh_sound_scene_exit *s,uint32_t original_heap)
{
 if(!valid(s))return GH_SOUND_EXIT_ARGUMENT;
 gh_sound_control *control=s->scene->control;
 gh_sound_heap_registry_owner *owner;
 switch(original_heap){
  case 0x6036a0:owner=&control->room_heaps[0];break;
  case 0x603310:owner=&control->room_heaps[1];break;
  case 0x602f80:owner=&control->startup_heap;break;
  default:return bad(s,0x2cd780,0,GH_SOUND_EXIT_ARGUMENT);
 }
 if(!owner->identity_verified||owner->registry!=s->scene->registry||owner->original_global!=original_heap)
  return bad(s,0x2cd780,0,GH_SOUND_EXIT_ARGUMENT);
 /* cSeData_SelectHeap maps CORE/PL00 to the persistent heap. Its other
  * two heaps have distinct bank sets and can close at normal room exit. */
 for(int16_t bank=0;bank<48;++bank){
  uint32_t belongs=0x603310;
  if(bank==0||bank==3)belongs=0x602f80;
  else if(bank==1||(bank>=7&&bank<=13)||(bank>=16&&bank<=19))belongs=0x6036a0;
  if(belongs!=original_heap)continue;
  gh_sound_span programs,system,samples,afd;
  gh_audio_status status=gh_audio_bank_views(owner->registry,bank,&programs,&system,&samples,&afd);
  if(status==GH_AUDIO_OK)return bad(s,0x2cd890,bank,GH_SOUND_EXIT_UNSUPPORTED);
  if(status!=GH_AUDIO_NOT_FOUND)return bad(s,0x2cd780,status,GH_SOUND_EXIT_NATIVE);
 }
 owner->closed=1;s->frontier=0;s->detail=0;
 return GH_SOUND_EXIT_OK;
}

gh_sound_exit_status gh_sound_scene_exit_finalize_002ca910(gh_sound_scene_exit*s){
 static const int16_t banks[12]={1,7,8,9,10,11,12,13,16,17,18,19};
 if(!valid(s)||!s->begun)return GH_SOUND_EXIT_ARGUMENT;s->frontier=0;
 if(s->scene->loading.pointer||s->scene->job)return bad(s,0x2cf310,0,GH_SOUND_EXIT_BUSY);
 if(s->final_stage==0){s->scene->control->flags_b0&=0xff7fffffu;s->scene->control->flags_ac&=0xff7fffffu;
  gh_sound_exit_status e=release_bank(s,2);if(e)return e;s->scene->bank2=(gh_audio_token){0};s->final_stage=1;}
 if(s->final_stage==1){for(unsigned i=0;i<12;i++){gh_sound_exit_status e=release_bank(s,banks[i]);if(e)return e;}s->final_stage=2;}
 while(s->final_stage<4){
  gh_sound_exit_status e=gh_sound_heap_close_002cd780(s,s->final_stage==2?0x6036a0:0x603310);
  if(e)return e;
  s->final_stage++;
 }
 if(s->final_stage==4){gh_bgm_status e=gh_bgm_requests_scene_exit_finalize(s->bgm);if(e)return bad(s,gh_bgm_requests_frontier(s->bgm),e,GH_SOUND_EXIT_NATIVE);s->final_stage=5;}
 s->scene->control->unload_a4=0;s->scene->ready=0;s->frontier=0;return GH_SOUND_EXIT_OK;
}

gh_sound_exit_status gh_sound_shutdown_reset_tables(gh_sound_scene_exit *s,gh_event_audio_channel1 *event)
{
 if(!valid(s)||!event||event->control!=s->scene->control||event->registry!=s->scene->registry||
    event->requests!=s->bgm||!event->dvd||!event->heap||
    !gh_bgm_requests_uses_owners(s->bgm,s->scene->registry,s->scene->control)||
    !gh_se_voice_uses_registry(s->voices,s->scene->registry))return GH_SOUND_EXIT_ARGUMENT;
 if(s->scene->job||s->scene->loading.pointer)return bad(s,0x2cf310,0,GH_SOUND_EXIT_BUSY);
 /* Validate archive1 before freeing archive0. Foreign registration is never stolen. */
 const void *owner=gh_audio_event_afs_owner(s->scene->registry);
 if((owner&&owner!=event)||((event->flags&4)!=0)!=(owner==event))
  return bad(s,0x322f58,0,GH_SOUND_EXIT_UNSUPPORTED);
 if(gh_bgm_requests_active(s->bgm))return bad(s,0x2cc578,0,GH_SOUND_EXIT_BUSY);
 gh_voice_status ve=gh_se_voice_reset_table_002cda48(s->voices);
 if(ve)return bad(s,gh_se_voice_frontier(s->voices),ve,GH_SOUND_EXIT_UNSUPPORTED);
 /* Original52 cSeData entries are NOT52 SDK banks. This host's only SE
  * publication API validates SDK ids0..47. Dynamic cSeData owners must use
  * their canonical release (DVD cancel, generation check, recorded heap).
  * Logical48..51 cannot contain a published native bank in this model. */
 if(s->scene->control->enemy_se_banks&&
    !gh_enemy_se_banks_uses_registry(s->scene->control->enemy_se_banks,s->scene->registry))
  return bad(s,0x2cf310,0,GH_SOUND_EXIT_ARGUMENT);
 for(int16_t bank=0;bank<52;bank++){
  if(bank<48){gh_sound_exit_status e=release_bank(s,bank);if(e)return e;}
  else if(gh_se_voice_bank_in_use(s->voices,bank))return bad(s,0x2cf310,bank,GH_SOUND_EXIT_UNSUPPORTED);
 }
 s->scene->bank2=(gh_audio_token){0};
 gh_bgm_status be=gh_bgm_requests_reset_nodes_002cc578(s->bgm);
 if(be)return bad(s,gh_bgm_requests_frontier(s->bgm),be,be==GH_BGM_BUSY?GH_SOUND_EXIT_BUSY:GH_SOUND_EXIT_NATIVE);
 gh_audio_status ae=gh_audio_bgm0_reset_data(s->scene->registry);
 if(ae)return bad(s,0x2cff90,ae,GH_SOUND_EXIT_NATIVE);
 gh_game_event_status ee=gh_event_audio_channel1_reset_data_002cff90(event);
 if(ee)return bad(s,event->frontier,ee,GH_SOUND_EXIT_NATIVE);
 /* Bulk shutdown bypasses 2CA910. No room can remain published after
  * its banks and event archive are gone. Keep the startup binding. */
 s->scene->ready=0;
 s->frontier=0;s->detail=0;return GH_SOUND_EXIT_OK;
}
static gh_sound_exit_status warm_fail(gh_sound_warm_start *w,uint32_t pc,int detail,gh_sound_exit_status status)
{w->frontier=pc;w->detail=detail;return status;}

gh_sound_exit_status gh_sound_warm_start_002c9f58(gh_sound_warm_start *w,gh_sound_scene_exit *s,gh_event_audio_channel1 *event,gh_disc *disc,int muted)
{
 if(!w||!valid(s)||!s->scene->startup_bound||!event||event->control!=s->scene->control||event->registry!=s->scene->registry||event->requests!=s->bgm||
    !event->dvd||event->dvd->disc!=disc||!event->heap||!disc||(muted!=0&&muted!=1)||
    !gh_bgm_requests_uses_owners(s->bgm,s->scene->registry,s->scene->control)||
    !gh_se_voice_uses_registry(s->voices,s->scene->registry))return GH_SOUND_EXIT_ARGUMENT;
 if(w->owner&&(w->owner!=s||w->event!=event||w->disc!=disc||w->muted!=muted))return GH_SOUND_EXIT_ARGUMENT;
 if(w->stage>5||(w->stage&&!w->owner))return GH_SOUND_EXIT_ARGUMENT;
 gh_sound_control *c=s->scene->control;
 if(w->stage==0){
  if(s->scene->job||s->scene->loading.pointer||event->flags||event->job||event->afd.pointer||event->work.pointer||event->register_pending||
     !gh_se_voice_warm_ready(s->voices)||
     !gh_bgm_requests_warm_ready(s->bgm,disc))return warm_fail(w,0x2c9f58,0,GH_SOUND_EXIT_BUSY);
  gh_sound_heap_registry_owner *heaps[3]={&c->startup_heap,&c->room_heaps[0],&c->room_heaps[1]};
  const uint32_t globals[3]={0x602f80,0x6036a0,0x603310};
  for(unsigned i=0;i<3;i++)if(!heaps[i]->closed||!heaps[i]->identity_verified||
     heaps[i]->registry!=s->scene->registry||heaps[i]->original_global!=globals[i])
   return warm_fail(w,0x2cd638,(int)i,GH_SOUND_EXIT_ARGUMENT);
  for(int16_t bank=0;bank<48;bank++){gh_sound_span a,b,d,e;
   gh_audio_status status=gh_audio_bank_views(s->scene->registry,bank,&a,&b,&d,&e);
   if(status!=GH_AUDIO_NOT_FOUND)return warm_fail(w,0x2cf310,bank,GH_SOUND_EXIT_BUSY);
  }
  if(c->enemy_se_banks){
   if(!gh_enemy_se_banks_uses_registry(c->enemy_se_banks,s->scene->registry))return warm_fail(w,0x2cf310,0,GH_SOUND_EXIT_ARGUMENT);
   for(int bank=0;bank<52;bank++){gh_enemy_se_slot_view view;
    if(gh_enemy_se_slot_at(c->enemy_se_banks,bank,&view)==GH_ENEMY_SE_OK&&
       (view.state||view.load_flags||view.capacity||view.job||view.token.generation))return warm_fail(w,0x2cf310,bank,GH_SOUND_EXIT_BUSY);
   }
  }
  gh_sound_span bgm;if(gh_audio_bgm0_table(s->scene->registry,&bgm)!=GH_AUDIO_NOT_FOUND||
     gh_audio_event_afs_owner(s->scene->registry))return warm_fail(w,0x2cff90,0,GH_SOUND_EXIT_BUSY);
  gh_voice_status ve=gh_sound_control_warm_prefix_002c9f58(c,disc);
  if(ve)return warm_fail(w,0x2c9f58,ve,GH_SOUND_EXIT_UNSUPPORTED);
  gh_bgm_status be=gh_bgm_requests_warm_controller_prefix(s->bgm);
  if(be)return warm_fail(w,0x2c9f58,be,GH_SOUND_EXIT_NATIVE);
  w->owner=s;w->event=event;w->disc=disc;w->muted=muted;w->stage=1;
 }
 if(w->stage==1){
  /* Actual2CA008->2CD638 opens ONLY602F80. Registry allocation replaces
   * SPU addresses5080..100000; no room heap or sample bank is opened here. */
  c->startup_heap.closed=0;w->stage=2;
 }
 if(w->stage==2||w->stage==3){
  uint64_t length=gh_disc_boot_elf_size(disc);
  if(length<52||length>32u*1024u*1024u)return warm_fail(w,0x2ca220,0,GH_SOUND_EXIT_UNSUPPORTED);
  uint8_t *elf=malloc((size_t)length);if(!elf)return warm_fail(w,0x2ca220,0,GH_SOUND_EXIT_NATIVE);
  if(gh_disc_read_boot_elf(disc,0,elf,(size_t)length)){free(elf);return warm_fail(w,0x2ca220,0,GH_SOUND_EXIT_NATIVE);}
  if(w->stage==2){
   gh_adx_key key;
   if(gh_adx_key_from_elf(elf,(size_t)length,&key)){free(elf);return warm_fail(w,0x2ca34c,0,GH_SOUND_EXIT_UNSUPPORTED);}
   gh_bgm_status be=gh_bgm_requests_enable_native(s->bgm,&key,muted,GH_BGM_GAIN_NATIVE_DB_REFERENCE);
   if(be){free(elf);return warm_fail(w,gh_bgm_requests_frontier(s->bgm),be,GH_SOUND_EXIT_NATIVE);}
   w->stage=3;
  }
  gh_voice_status ve=gh_se_voice_bind_external_adx(s->voices,disc,c,elf,(size_t)length);free(elf);
  if(ve)return warm_fail(w,gh_se_voice_frontier(s->voices),ve,GH_SOUND_EXIT_NATIVE);
  w->stage=4;c->effects.group=-1;
 }
 /* 2CA390 writes the pending rows. The next independent driver update
  * publishes them at 375414; this call does not submit or render audio. */
 if(w->stage==4){
  gh_voice_status e=gh_audio_effect_group0_002ca390(&c->effects);
  if(e)return warm_fail(w,0x3749d8,e,GH_SOUND_EXIT_UNSUPPORTED);
  w->stage=5;
 }
 w->frontier=0;w->detail=0;return GH_SOUND_EXIT_OK;
}

gh_sound_exit_status gh_sound_startup_reload_002ca798(const gh_sound_warm_start *w,
 gh_sound_scene_exit *s,gh_event_audio_channel1 *event,gh_disc *disc)
{
 if(!w||!valid(s)||!event||!disc||w->stage!=5||w->owner!=s||w->event!=event||w->disc!=disc||
 !s->scene->startup_bound||event->control!=s->scene->control||event->registry!=s->scene->registry||
 event->requests!=s->bgm||!event->dvd||event->dvd->disc!=disc||!event->heap||
 !gh_bgm_requests_uses_owners(s->bgm,s->scene->registry,s->scene->control)||
 !gh_se_voice_uses_registry(s->voices,s->scene->registry))return GH_SOUND_EXIT_ARGUMENT;
 gh_sound_heap_registry_owner *heap=&s->scene->control->startup_heap;
 if(!heap->identity_verified||heap->registry!=s->scene->registry||heap->original_global!=0x602f80||heap->closed)
  return bad(s,0x2cd638,0,GH_SOUND_EXIT_UNSUPPORTED);
 if(s->scene->job||s->scene->loading.pointer||event->flags||event->job||event->afd.pointer||event->work.pointer||event->register_pending)
  return bad(s,0x2ca798,0,GH_SOUND_EXIT_BUSY);
 for(int16_t bank=0;bank<=3;bank+=3)if(gh_se_voice_bank_in_use(s->voices,bank))
  return bad(s,0x2cf310,bank,GH_SOUND_EXIT_BUSY);
 if(gh_bgm_requests_pending(s->bgm)||gh_bgm_requests_active(s->bgm))
  return bad(s,0x2cff90,0,GH_SOUND_EXIT_BUSY);
 /* Exactly the existing CORE ->PL00 ->BGM0 release/load/wait adapter.
  * No device/engine create, codec re-enable, gain reset or owner replacement. */
 gh_audio_status e=gh_audio_startup_load(s->scene->registry,disc);
 if(e)return bad(s,0x2ca798,e,GH_SOUND_EXIT_NATIVE);
 s->frontier=0;s->detail=0;return GH_SOUND_EXIT_OK;
}
