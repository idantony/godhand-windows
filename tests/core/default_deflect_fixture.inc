#include "se_voice.h"
static unsigned sound_attempts;
static gh_actor_motion_status f6_pending(void *context,const gh_motion_sound_request *cue,uint32_t *handle,uint32_t *pc)
{
 const gh_actor_model *model=context;
 C(cue->model==model&&cue->actor==&model->enemy_entry->object.view&&cue->bank==0&&cue->program==0xf6);
 ++sound_attempts;*handle=0;*pc=0x2cbf78;return GH_ACTOR_MOTION_UNSUPPORTED;
}
static gh_voice_status f6_environment(void *context,const float position[4],int update,
 gh_se_attached_environment *env,uint32_t *pc)
{
 (void)context;(void)position;(void)update;
 *env=(gh_se_attached_environment){.output_mode=1,.gain64_bits=0x3f800000,.se_level_q8=0x5a00,
  .listener_matrix_d0={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000}};
 *pc=0;return GH_VOICE_OK;
}
#include "default_deflect_forced45_fixture.inc"
#include "default_death_owner_fixture.inc"
static void check_default_deflect(const char *iso,const char *mt_path)
{
 gh_disc *disc;C(!gh_disc_open(iso,&disc));size_t rn,en;
 uint8_t *room=load(disc,"st1/r100.dat",&rn),*resource=load(disc,"em/em02.dat",&en);
 gh_bundle bundle;C(!gh_bundle_open(room,rn,&bundle));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(32*1024*1024,&heap));
 C(!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,heap));
 gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));gh_game_init_state *init=calloc(1,sizeof(*init));C(enemy&&init);
 gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));gh_boot_work work={.room=0x100};
 int present;C(!gh_enemy202_allocate_003130e0(&enemy->entry.object,heap,&work,&present)&&present);
 uint8_t *raw=enemy->entry.object.view.bytes;const float rate=1;uint32_t fog=0;
 enemy->entry.b=(gh_enemy_entry_bindings){.init=init,.pools=&pools,.work=&work};
 enemy->entry.request=(gh_enemy_request){.object_kind=0x202,.dependency_kind=0x203,.entry_number=19};
 enemy->entry.resource=(gh_object_view){.bytes=resource,.size=en,.file_extent=en,.file_extent_known=1,.kind=0x202};
 word_at(raw+0x564,0x203);memcpy(raw+0x2fe,&(uint16_t){0x202},2);raw[0x640]=19;
 C(!gh_enemy_model_initialize_00208268(&enemy->entry.initialize.model,&enemy->entry.object.view,&enemy->entry.resource,&work,&pools,heap,&fog,GH_STATIC_BINARY32_REFERENCE,&present)&&present);
 gh_actor_model *model=&enemy->entry.initialize.model.model;model->enemy_entry=&enemy->entry;
 C(!gh_room_object_register(&pools,&enemy->entry.object,&enemy->entry,GH_ROOM_OBJECT_ENEMY,9,&enemy->entry.handle));
 uint32_t pc;enemy->entry.slot=0;C(!gh_enemy_manager_insert_00290048(init,0,&enemy->entry.object,0,&pc));enemy->entry.published=1;
 enemy->stage=13;enemy->b.entry=enemy->entry.b;enemy->b.canonical_rate=&rate;
 uint8_t player_bytes[0x640]={0};gh_title_player_view player={.bytes=player_bytes,.size=sizeof(player_bytes),.alias_f0=player_bytes+0xf0};
 enemy->motion.motion.b=(gh_actor_motion_bindings){.model=model,.resource=resource,.resource_bytes=en,.work=&work,.sound=f6_pending,.sound_context=model};
 word_at(raw+0x2f4,0x6f00);gh_enemy202_move call={.enemy=enemy};
 C(gh_enemy_entry_model_is_registered(model));
 check_default_death_owner_component(enemy,disc,&player);
 C(read_word(resource+0x3bc)==0x200480&&read_word(resource+0x3c0)==0x201440);
 const uint32_t original_state=read_word(raw+0x2f4);const gh_game_mt random=init->random;
 /* Reject wrong pack/request/stamp/phase/variant/unpublished/foreign model/pack before writes. */
 for(unsigned bad=0;bad<8;++bad){
  enemy->entry.resource.kind=bad==0?0x203:0x202;enemy->entry.request.dependency_kind=bad==1?0x205:0x203;
  enemy->entry.request.entry_number=bad==2?18:19;raw[0x2f6]=bad==3?2:0;raw[0x2f7]=bad==4;
  enemy->entry.published=bad!=5;model->native_identity=bad==6?NULL:model;
  enemy->motion.motion.b.resource=bad==7?resource+4:resource;
  call=(gh_enemy202_move){.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x23d7d0};
  C(gh_enemy202_move_00208be0(&call,enemy,&player,NULL,0)!=GH_ACTOR_MOTION_OK&&(bad==5||call.frontier==0x23d7d0)&&!call.substate67_stage);
  C(!(read_word(raw+0x16d0)&0x400)&&!memcmp(&random,&init->random,sizeof(random)));
 }
 work.room=0x100;enemy->entry.resource.kind=0x202;enemy->entry.request.dependency_kind=0x203;enemy->entry.request.entry_number=19;
 word_at(raw+0x2f4,original_state);enemy->entry.published=1;model->native_identity=model;enemy->motion.motion.b.resource=resource;
 /* Bounded continuation starts at original SOUND, no fake animation/effect completion claim. */
 call=(gh_enemy202_move){.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x23d7d0,.substate67_stage=103};
 gh_actor_motion_status sound_status=gh_enemy202_move_00208be0(&call,enemy,&player,NULL,0);
 fprintf(stderr,"SOUND bounded status%d frontier%08X attempts%u\n",sound_status,call.frontier,sound_attempts);
 C(sound_status==GH_ACTOR_MOTION_UNSUPPORTED&&call.frontier==0x2cbf78&&sound_attempts==1);
 C(gh_enemy202_move_00208be0(&call,enemy,&player,NULL,0)==GH_ACTOR_MOTION_UNSUPPORTED&&call.frontier==0x2cbf78&&sound_attempts==2&&call.substate67_stage==103);
 C(!memcmp(&random,&init->random,sizeof(random))&&read_word(raw+0x2f4)==original_state);
 /* A caller at the unadapted decision remains stopped before any RNG draw or phase edit. */
 raw[0x2f6]=1;call=(gh_enemy202_move){.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x23d7d0,.substate67_stage=107};
 C(gh_enemy202_move_00208be0(&call,enemy,&player,NULL,0)==GH_ACTOR_MOTION_UNSUPPORTED&&call.frontier==0x26ee40&&!memcmp(&random,&init->random,sizeof(random))&&raw[0x2f6]==1);
 check_default_deflect_forced45(disc,enemy,&player,mt_path);
 /* Real CORE descriptor/decoder through the pending API. A non-device token
  * is never updated/submitted; abort releases only the pending PCM borrow. */
 size_t ses_bytes;uint8_t *ses=load(disc,"se/core.ses",&ses_bytes);
 gh_audio_registry *registry;gh_audio_token token;C(!gh_audio_registry_create(&registry)&&
  !gh_audio_commit_se(registry,0,ses,ses_bytes,&token));free(ses);
 gh_se_mix mix;gh_se_voice_engine *voices;static max_align_t output_token;
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
  !gh_se_voice_create(registry,(gh_audio_output *)&output_token,&mix,&voices)&&
  !gh_se_voice_bind_pitch_reference(voices,disc));
 word_at(raw+0x2f4,0x6f00);word_at(raw+0x5a8,0x3f800000);uint32_t handle=0;
 C(!gh_se_voice_request_attached(voices,model,&handle,model,-1,0,0xf6,0,0,f6_environment,NULL,NULL,NULL,&handle)&&handle);
 gh_se_voice_info info;C(!gh_se_voice_query(voices,handle,&info)&&info.pending&&!info.native_voice&&
  info.program==0xf6&&!info.bank&&info.sample_slot==120&&info.rate==18000&&info.adsr1==0x80ff&&info.adsr2==0x5fc0);
 const int16_t *pcm;size_t frames;C(!gh_se_voice_pcm_view(voices,handle,&pcm,&frames)&&frames);
 size_t nonzero=0;uint64_t hash=UINT64_C(14695981039346656037);
 for(size_t i=0;i<frames;++i){uint16_t v=(uint16_t)pcm[i];nonzero+=v!=0;hash=(hash^(v&255))*UINT64_C(1099511628211);hash=(hash^(v>>8))*UINT64_C(1099511628211);}
 C(nonzero);printf("CORE F6 pending realPCM frames%zu nonzero%zu hash%016llx\n",frames,nonzero,(unsigned long long)hash);
 C(!gh_se_voice_abort_attached_owner(voices,model)&&!model->sound_borrowers);
 for(unsigned bad=0;bad<4;++bad){
  enemy->entry.published=bad!=0;raw[0x2f6]=bad==1?2:0;model->native_identity=bad==2?NULL:model;handle=0;
  C(gh_se_voice_request_attached(voices,model,&handle,model,bad==3?0:-1,0,0xf6,0,0,f6_environment,NULL,NULL,NULL,&handle)!=GH_VOICE_OK&&!handle);
  C(!gh_se_voice_abort_attached_owner(voices,model)&&!model->sound_borrowers);
 }
 gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);
 puts("PASS real EM02 MD1 registered EM03 default3BC/3C0 admission,8 owner exclusions,F6 pending retry and bounded next-choice stop without MT");
 C(!gh_room_object_unregister(&pools,enemy->entry.handle,&enemy->entry));
 C(!gh_enemy_model_release_prefix(&enemy->entry.initialize.model)&&!gh_game_title_player_release(&enemy->entry.object));
 free(init);free(enemy);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 free(resource);free(room);gh_disc_close(disc);return;
}
