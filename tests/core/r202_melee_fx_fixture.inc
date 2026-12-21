#include "game_actor_motion_r202_melee.h"
#include "game_actor_sequence.h"
#include "enemy_se_banks.h"
static unsigned r202_melee_case;static uint32_t r202_melee_fx_members;
static gh_audio_registry *r202_melee_registry;static gh_sound_control r202_melee_control;
static gh_enemy_se_banks *r202_melee_banks;static gh_dvd_jobs r202_melee_dvd;
#include "r202_melee_next_fixture.inc"
#ifdef GH_TEST_R202_ATTACK_CONTACT
#include "r202_attack_contact_fixture.inc"
#endif
#include "r202_continuous_fixture.inc"
#include "r202_grab_receiver_fixture.inc"
static void r202_melee_open(gh_disc *disc,gh_enemy_actor_bindings *b)
{
 r202_melee_control=(gh_sound_control){0};gh_dvd_jobs_init(&r202_melee_dvd,disc);
 C(!gh_audio_registry_create(&r202_melee_registry)&&!gh_audio_startup_load(r202_melee_registry,disc)&&!gh_sound_control_from_startup(&r202_melee_control,disc,r202_melee_registry));
 const gh_enemy_se_bindings sb={.control=&r202_melee_control,.registry=r202_melee_registry,.disc=disc,.dvd=&r202_melee_dvd,.default_heap=b->entry.room_heap,.room_heap=b->entry.room_heap};
 C(!gh_enemy_se_banks_from_startup(&sb,&r202_melee_banks));b->entry.banks=r202_melee_banks;
 /* Genuine NoSE Init branch: no EM bank was requested or published. */
 int32_t bank=-2;C(!gh_enemy_se_resolve_002cb418(r202_melee_banks,0x251,&bank)&&bank==-1);
}
static void r202_melee_close(void)
{if(r202_next_voices)C(!gh_actor_attached_sound_abort(&r202_next_adapter));C(!gh_enemy_se_banks_destroy(r202_melee_banks));r202_melee_banks=NULL;r202_melee_next_audio_close();gh_audio_registry_destroy(r202_melee_registry);r202_melee_registry=NULL;}
static gh_actor_motion_status r202_melee_no_bank(void *opaque,const gh_motion_sound_request *q,uint32_t *handle,uint32_t *pc)
{
 (void)opaque;gh_sequence_sound_proof proof={0};C(gh_actor_motion_sequence_sound_proof(q,&proof)&&
  (r202_melee_case==10?gh_actor_motion_bound_r202_ranged(q->sequence_owner,0):r202_melee_case==9?gh_r202_em50_row(q->sequence_owner,0x19ac):r202_melee_case==8?gh_actor_motion_bound_r202_brace(q->sequence_owner):gh_actor_motion_bound_r202_melee(q->sequence_owner,r202_melee_case==4||r202_melee_case==5?0x16:0x15)));
 if(q->bank==1){int32_t bank=-2;C(!gh_enemy_se_resolve_002cb418(r202_melee_banks,0x251,&bank)&&bank==-1);*handle=0;*pc=0;return GH_ACTOR_MOTION_OK;}
 if(r202_melee_pcm_enabled)return r202_next_core(q,handle,pc);
 fprintf(stderr,"R202 melee genuine CORE boundary %X record%zu\n",(unsigned)(uint16_t)q->program,q->sequence_record_index);
 *handle=0;*pc=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;
}
static gh_effects_frame_globals r202_melee_fx_globals;
static uint32_t r202_melee_fx_clock(void *context){return ++*(uint32_t*)context;}
/* Continue the same real Move cursor after restoring actual emitter storage. */
static void r202_melee_fx_after_pause(gh_enemy202_move *move,gh_enemy_actor *enemy,const gh_title_player_view *player,
 const gh_object_opacity_environment *opacity,const gh_enemy_actor_bindings *b,const gh_effect_create_bindings *impact,const void *elf,size_t elf_size)
{
 gh_actor_motion *motion=&enemy->motion.motion;uint8_t *raw=enemy->entry.object.view.bytes;
 const uint8_t *record=gh_effect_registered_r202_melee_record(motion->b.model,&enemy->entry.object.view);C(record);
 const unsigned member=record[8],count=member==0x14?13:member==0x16?9:member==0x13?4:member==2||member==8?10:member==0x1a||member==0x1c?2:1;
 gh_effect_create_request q={.bank=0xa8,.index=member,.actor=&enemy->entry.object.view,.mode=0,.selector=-1};
 for(unsigned bad=0;bad<(r202_melee_case>=8?12u:9u);++bad){gh_effect_create_call denied={0};
  const float sequence_time=motion->sequence_time;const uint8_t effect_gate=motion->sequence_effect_gate,release_previous=motion->original_call.release_previous;const gh_effect_create_request correct=q;
  const size_t pair=motion->original_call.candidate_offset;const uint64_t generation=enemy->entry.resource.source.generation;
  const uint16_t health=(uint16_t)r202_opening_half(raw+0x54a);const uint8_t queued=raw[0x3b9];const uint32_t state=word(raw+0x2f4);uint32_t scale=word(raw+0x114);
  if(!bad)q.actor=player;if(bad==1)q.index=0x7;if(bad==2)q.mode=-1;if(bad==3)q.selector=0;
  if(bad==4)motion->original_call.candidate_offset+=4;if(bad==5)--enemy->entry.resource.source.generation;
  if(bad==6)raw[0x3b9]=(uint8_t)(queued^2u);if(bad==7)put(raw+0x2f4,state^0x10000u);if(bad==8){raw[0x54a]=raw[0x54b]=0xff;}
  if(bad==9)motion->sequence_time=0;if(bad==10)motion->sequence_effect_gate=0;if(bad==11)motion->original_call.release_previous=0;
  C(gh_effect_create_r202_melee_0014fb48(&denied,&q,scale,motion->b.model)==GH_EFFECT_UNSUPPORTED&&!denied.active);
  motion->sequence_time=sequence_time;motion->sequence_effect_gate=effect_gate;motion->original_call.release_previous=release_previous;
  q=correct;motion->original_call.candidate_offset=pair;enemy->entry.resource.source.generation=generation;raw[0x3b9]=queued;put(raw+0x2f4,state);memcpy(raw+0x54a,&health,2);
 }
 C(!gh_enemy202_move_bind_impact(move,impact));gh_actor_motion_status status=gh_enemy202_move_00208be0(move,enemy,player,elf,elf_size);
 if(status)fprintf(stderr,"R202 MELEE FX resume case%u status%u pc%X\n",r202_melee_case,status,move->frontier);
 C(!status&&move->original_returned&&word(raw+0x2f4)==(r202_melee_case==10?0x12300u:r202_melee_case==9?0x12200u:r202_melee_case==8?0x12100u:r202_melee_case==4||r202_melee_case==5?0x11600u:0x11500u));
 unsigned found=0;for(unsigned slot=0;slot<256;++slot){gh_effect_emitter_view v={0};if(gh_effect_create_emitter_at(impact->storage.effects,slot,&v)||word(v.payload+0x18c)!=(member<<16|0xa8u))continue;
  C(gh_effect_em03_emitter_is_bound(impact->storage.effects,&v)&&v.model==motion->b.model&&v.actor==v.selector&&v.part==v.model->parts+v.record.bytes[0xbe]);++found;
  gh_effect_emitter_view changed=v;changed.serial^=1;C(!gh_effect_em03_emitter_is_bound(impact->storage.effects,&changed));changed=v;changed.part=NULL;C(!gh_effect_em03_emitter_is_bound(impact->storage.effects,&changed));
  const uint64_t generation=enemy->entry.resource.source.generation;--enemy->entry.resource.source.generation;C(!gh_effect_em03_emitter_is_bound(impact->storage.effects,&v));enemy->entry.resource.source.generation=generation;
 }C(found==count);r202_melee_fx_members|=1u<<member;
 r202_melee_fx_globals=(gh_effects_frame_globals){0};gh_game_scene_aux profile={0};gh_display_state display={0};uint32_t clock=0,pc=0;
 C(!gh_effects_frame_globals_from_elf(&r202_melee_fx_globals,elf,elf_size)&&!gh_display_state_from_elf(&display,elf,elf_size)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));
 const gh_camera_projection_display screen={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
 C(!gh_game_camera_project_00138740((gh_game_pl_camera*)opacity->camera,&screen,&pc)&&!gh_effect_create_bind_trail_pools(impact->storage.effects,b->entry.pools));
 const gh_effects_frame_bindings update={.storage=impact->storage,.work=b->entry.work,.init=b->entry.init,.globals=&r202_melee_fx_globals,.profile=&profile,
  .clock=r202_melee_fx_clock,.clock_context=&clock,.atan_coeff=b->atan_coeff,.actors=b->actors,.current_player=player,.camera=(gh_game_pl_camera*)opacity->camera,.display=&display,.policy=GH_STATIC_BINARY32_REFERENCE};
 unsigned births=0,types=0,negatives=0;for(unsigned age=0;age<(r202_melee_case>=9?180u:r202_melee_case==4?20u:80u);++age){gh_game_effects_frame frame={0};gh_effect_status fx=gh_game_effects_frame_update_0030f228(&frame,&update);
  if(fx)fprintf(stderr,"R202 MELEE FX case%u age%u status%u pc%X emitter%u esp%u\n",r202_melee_case,age,fx,frame.frontier,frame.emitter_index,frame.esp_index);C(!fx);
  for(unsigned slot=0;slot<1024;++slot){gh_effect_esp_view v={0};if(gh_effect_create_esp_at(impact->storage.effects,slot,&v)||word(v.payload+0x23a)!=(member<<16|0xa8u))continue;
   C(gh_effect_em03_esp_is_bound(impact->storage.effects,&v)&&(member==0x14?(v.type==0||v.type==7||v.type==0x1a):member==0x16?(v.type==0||v.type==7):member==0x13?!v.type:v.type==9||v.type==0x12));++births;types|=1u<<v.type;
   if(!(negatives&(1u<<v.type))){gh_effect_esp_view changed=v;changed.actor=player;C(!gh_effect_em03_esp_is_bound(impact->storage.effects,&changed));changed=v;changed.creator_identity^=1;C(!gh_effect_em03_esp_is_bound(impact->storage.effects,&changed));
    const uint64_t generation=enemy->entry.resource.source.generation;--enemy->entry.resource.source.generation;C(!gh_effect_em03_esp_is_bound(impact->storage.effects,&v));enemy->entry.resource.source.generation=generation;C(gh_effect_em03_esp_is_bound(impact->storage.effects,&v));negatives|=1u<<v.type;}
  }
 }
 C(births&&types==(member==0x14?(1u|1u<<7|1u<<0x1a):member==0x16?(1u|1u<<7):member==0x13?1u:member==2||member==8?(1u<<9|1u<<0x12):1u<<0x12));
 unsigned slot=0;C(!gh_game_effect_release_00306200(&impact->storage,&enemy->entry.object.view,0,2,&pc,&slot));
 unsigned drain=0;for(;drain<200;++drain){unsigned refs=0;
  for(unsigned at=0;at<256;++at){gh_effect_emitter_view v={0};if(!gh_effect_create_emitter_at(impact->storage.effects,at,&v)&&word(v.payload+0x18c)==(member<<16|0xa8u))++refs;}
  for(unsigned at=0;at<1024;++at){gh_effect_esp_view v={0};if(!gh_effect_create_esp_at(impact->storage.effects,at,&v)&&word(v.payload+0x23a)==(member<<16|0xa8u))++refs;}
  if(!refs)break;gh_game_effects_frame frame={0};gh_effect_status fx=gh_game_effects_frame_update_0030f228(&frame,&update);if(fx)fprintf(stderr,"MELEE FX drain pc%X\n",frame.frontier);C(!fx);
 }C(drain<200);
 fprintf(stderr,"PASS R202 real melee A8:%X case%u emitters%u ESPtypes%X observations%u native-drain%u\n",member,r202_melee_case,found,types,births,drain);
}

#ifdef GH_TEST_R202_ESCORT_DEATH
#include "r202_escort_death_fixture.inc"
#endif
#ifdef GH_TEST_R202_PROJECTILE
#include "r202_projectile_fixture.inc"
#endif
static void verify_r202_melee(gh_enemy_actor *enemy,const gh_title_player_view *player,
 const gh_object_opacity_environment *opacity,const gh_cloth_step_bindings *cloth,
 gh_player_shared_vector *pivot,const gh_player_target_bindings *targets,
 const gh_enemy_actor_bindings *b,const void *elf,size_t elf_size)
{
 if(r202_grab_receiver_enabled){verify_r202_grab_receiver(enemy,player,opacity,cloth,pivot,targets,b,elf,elf_size);return;}
 if(r202_continuous_mode){verify_r202_continuous(enemy,player,opacity,cloth,pivot,targets,b,elf,elf_size);return;}
 if(r202_melee_pcm_enabled){verify_r202_melee_core85(enemy,player,opacity,cloth,pivot,targets,b,elf,elf_size);return;}
 static const unsigned seeds[]={0,1,3,5,0,1,25,16,0,0,0};const unsigned action=r202_melee_case==10?0x23:r202_melee_case==9?0x22:r202_melee_case==8?0x21:r202_melee_case==4||r202_melee_case==5?0x16:0x15;
 static const size_t expected_rows[]={0x1974,0x19d0,0x19e0,0x924,0x19bc,0x19bc,0x1974,0x19d0,0x19b4,0x19ac,0x19c8};
 gh_actor_motion *motion=&enemy->motion.motion;uint8_t *raw=enemy->entry.object.view.bytes;put(raw+0x2f4,action<<8);raw[0x17c3]=0;
#ifdef GH_TEST_R202_BRACE_FX
 raw[0x17c3]=(uint8_t)r202_brace_mirror;
#endif
#ifdef GH_TEST_R202_ATTACK_CONTACT
 raw[0x17c3]=(uint8_t)r202_attack_mirror;
#endif
 float xyz[3];memcpy(xyz,enemy->entry.object.view.alias_f0,12);xyz[2]+=3;memcpy(player->alias_f0,xyz,12);memcpy(player->bytes+0x630,xyz,12);memcpy(raw+0x16a0,xyz,12);put(raw+0x104,0);
 const uint16_t saved_heat=(uint16_t)r202_opening_half(b->entry.save.bytes+0x1c);
 if(r202_melee_case==5){const uint16_t rank2=1000;memcpy((uint8_t*)b->entry.save.bytes+0x1c,&rank2,2);} /* ELF3BF160: rank2 starts at1000. */
 gh_game_mt_seed_0030f2b0(&b->entry.init->random,seeds[r202_melee_case]);motion->b.sound=r202_melee_no_bank;motion->b.sound_context=NULL;
 gh_effect_create_bindings impact=*b->spawn_effect;impact.model=motion->b.model;
 gh_effect_create_bindings missing=impact;missing.storage.emitters=NULL;
 unsigned frames=0,active_at=0;gh_actor_motion_status status=0;gh_enemy202_move move={0};
 for(;frames<100;++frames){
  if(frames)move=(gh_enemy202_move){0};
  C(!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy204_move_bind_springs(&move,cloth,pivot)&&!gh_enemy202_move_bind_targets(&move,targets)&&!gh_enemy202_move_bind_player_aux_698(&move,NULL)&&!gh_enemy202_move_bind_impact(&move,&missing));
  status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
  if(r202_melee_case==10)fprintf(stderr,"23 prefix e%u pc%X raw%X flags%X cflags%X release%u stages%u/%u complete%u pair%zX/%zX\n",status,move.frontier,word(raw+0x2f4),motion->flags,motion->original_call.flags,motion->original_call.release_previous,motion->stage,motion->step_stage,motion->complete,motion->motion.offset,motion->sequence_offset);
  C((action==0x23?gh_actor_motion_bound_r202_ranged(motion,0):action==0x22?gh_r202_em50_row(motion,0x19ac):action==0x21?gh_actor_motion_bound_r202_brace(motion):gh_actor_motion_bound_r202_melee(motion,action))&&motion->motion.offset==word(enemy->entry.resource.bytes+expected_rows[r202_melee_case])&&
    motion->original_call.release_previous==1&&motion->original_call.blend_frames==10&&motion->original_call.flags==2u*raw[0x17c3]&&!motion->original_call.start_frame_bits);
  if(action==0x15)C(word(raw+0x1874)==60&&word(raw+0x1878)==(r202_melee_case==3?0x3c:0x3e)&&word(raw+0x187c)==1&&r202_opening_half(raw+0x1880)==0x28);
  else if(action==0x23)C(raw[0x186a]==2&&word(raw+0x5f0)<=50&&word(raw+0x5f4)<=60);
  else if(action==0x22)C(word(raw+0x1874)==80&&word(raw+0x1878)==0x3e&&word(raw+0x187c)==UINT32_MAX&&!r202_opening_half(raw+0x1880));
  else if(action==0x21)C(!word(raw+0x1874)&&word(raw+0x1878)==0x4b&&word(raw+0x187c)==UINT32_MAX&&!r202_opening_half(raw+0x1880));
  else C(word(raw+0x1874)==30&&word(raw+0x1878)==0x3d&&word(raw+0x1888)==40&&word(raw+0x188c)==0x3e&&word(raw+0x5f0)<=70);
  if(status)break;C(move.original_returned);
  if(r202_opening_half(raw+0x3ac)&3u){const gh_hitarea_object *give=&enemy->hitareas.units[4];
   C(word(give->bytes+0x4c)==60&&r202_opening_half(give->bytes+0x46)==0x3c&&word(give->bytes+0x40)==1&&r202_opening_half(give->bytes+0x44)==0x28);++active_at;}
 }
 C(frames<100&&status!=GH_ACTOR_MOTION_OK&&move.frontier==(r202_melee_case==3?0x2cba48u:0x306528u));
 if(r202_melee_case!=3)C(r202_opening_half(raw+0x3ae)==1&&raw[0x3b0]==0xa8&&
  gh_effect_registered_r202_melee_record(motion->b.model,&enemy->entry.object.view));
 const gh_game_mt paused_mt=b->entry.init->random;uint8_t *snapshot=malloc(enemy->entry.object.view.size);C(snapshot);memcpy(snapshot,raw,enemy->entry.object.view.size);
 for(unsigned retry=0;retry<2;++retry)C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)==status&&
  move.frontier==(r202_melee_case==3?0x2cba48u:0x306528u)&&!memcmp(snapshot,raw,enemy->entry.object.view.size)&&!memcmp(&paused_mt,&b->entry.init->random,sizeof(paused_mt)));
 free(snapshot);
 if(r202_melee_case!=3){r202_melee_fx_after_pause(&move,enemy,player,opacity,b,&impact,elf,elf_size);
#ifdef GH_TEST_R202_PROJECTILE
 r202_projectile_after_fx(enemy,player,opacity,cloth,pivot,targets,b,elf,elf_size);
#endif
#ifdef GH_TEST_R202_ATTACK_CONTACT
 if(r202_attack_hp)r202_attack_contact(enemy,player,opacity,cloth,pivot,targets,b,elf,elf_size);
 else r202_melee_tail_probe(enemy,player,opacity,cloth,pivot,targets,b,elf,elf_size,action,expected_rows[r202_melee_case]);
#else
 if(r202_melee_case<8)r202_melee_tail_probe(enemy,player,opacity,cloth,pivot,targets,b,elf,elf_size,action,expected_rows[r202_melee_case]);
#endif
}
 memcpy((uint8_t*)b->entry.save.bytes+0x1c,&saved_heat,2);
 C(!gh_r202_melee_pair_words(&motion->b,0x15,word(enemy->entry.resource.bytes+0x1974),word(enemy->entry.resource.bytes+0x1978))&&
  !gh_r202_melee_pair_words(&motion->b,0x15,word(enemy->entry.resource.bytes+0x19d0),word(enemy->entry.resource.bytes+0x19d8)));
 fprintf(stderr,"PASS R202 action%X case%u native row%zX/SEQ%zX %uMoves AT%u current-frontier%X power%u/%u\n",action,r202_melee_case,expected_rows[r202_melee_case],motion->sequence_offset,frames+1,active_at,move.frontier,word(raw+0x1874),word(raw+0x1888));
}
