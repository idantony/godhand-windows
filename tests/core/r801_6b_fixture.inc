#include "game_enemy_move.h"
#include "game_actor_motion_r801_wait.h"
#include "game_player_root_delta.h"
#include "game_actor_sequence.h"
static unsigned r801_test_half(const uint8_t *p){return p[0]|(unsigned)p[1]<<8;}
static gh_actor_motion_status r801_test_stop(gh_enemy202_move *s,uint32_t pc,gh_actor_motion_status status){s->frontier=pc;return status;}
/* Honest boundaries for the unexecuted enclosing Move tail/next AI chooser. */
static gh_actor_motion_status r801_test_tail(gh_enemy202_move *s,uint8_t *p){(void)p;C(s->substate67_stage==5);return r801_test_stop(s,0x2097e0,GH_ACTOR_MOTION_UNSUPPORTED);}
static gh_actor_motion_status r801_test_choose(gh_enemy202_move *s,uint8_t *p){(void)p;return r801_test_stop(s,0x2705d8,GH_ACTOR_MOTION_UNSUPPORTED);}
#define word late_word
#define half r801_test_half
#define put late_put
#define stop r801_test_stop
#define advance_state0_tail r801_test_tail
#define choose_after_substate_002705d8 r801_test_choose
#define gh_enemy_r801_wait_sound_request r801_private_sound_request
#include "game_enemy_move_r801_wait.inc"
#undef gh_enemy_r801_wait_sound_request
#undef choose_after_substate_002705d8
#undef advance_state0_tail
#undef stop
#undef put
#undef half
#undef word

typedef struct {unsigned calls;gh_enemy202_move *move;gh_motion_sound_request packet;} r801_test_probe;
#ifdef GH_TEST_R801_WAIT_AUDIO
#include "r801_wait_audio_fixture.inc"
#endif
static gh_actor_motion_status r801_test_sound(void *opaque,const gh_motion_sound_request *q,uint32_t *handle,uint32_t *pc)
{
 r801_test_probe *probe=opaque;gh_enemy202_move *s=probe->move;C(q&&q->model==s->runtime.motion->b.model&&q->actor&&q->actor->bytes==s->runtime.entry->object.view.bytes&&q->bank==1&&!q->other_actor);
 if(q->sequence_owner){gh_sequence_sound_proof source={0};C(q->part==&q->model->parts[16]&&q->actor==&q->model->root&&q->program==7&&q->sequence_owner==s->runtime.motion&&gh_actor_motion_sequence_sound_proof(q,&source)&&source.source_program==7&&!gh_enemy_r801_wait_sound_request(q->model,q));}
 else{C(!q->part&&q->actor==&s->runtime.entry->object.view&&gh_enemy_r801_wait_sound_request(q->model,q));gh_motion_sound_request copy=*q;C(!gh_enemy_r801_wait_sound_request(q->model,&copy));}
 if(probe->calls)C(probe->packet.program==q->program&&probe->packet.actor==q->actor&&probe->packet.model==q->model&&probe->packet.sequence_owner==q->sequence_owner);
 probe->packet=*q;++probe->calls;
#ifdef GH_TEST_R801_WAIT_AUDIO
 return r801_audio_sound(s,q,handle,pc);
#else
 *handle=0;*pc=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;
#endif
}
static void r801_wait_case(gh_disc *disc,const uint8_t *elf,size_t elf_bytes,unsigned room_id,unsigned row,unsigned kind,unsigned needed,unsigned seed,unsigned mirror)
{
 char path[40];snprintf(path,sizeof(path),"st%u/r%03x.dat",room_id>>8,room_id);size_t rn,en,ln;uint8_t *rd=load(disc,path,&rn);
 snprintf(path,sizeof(path),"em/em%02x.dat",kind-0x200);uint8_t *em=load(disc,path,&en),*language=load(disc,"etc/core_usa.bin",&ln);
 gh_bundle bundle,lang;gh_bundle_entry ems,idd;C(!gh_bundle_open(rd,rn,&bundle)&&!gh_bundle_find(&bundle,"EMS",0,&ems));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(64*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,heap));
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);uint8_t save_data[GH_CORE_SAVE_BYTES]={0},scenario=0,serial=0,stop=0,state=0;float rate=1;
 gh_core_save_view save={save_data,sizeof(save_data)};gh_boot_work work={.room=(uint16_t)room_id,.phase569=2,.canonical_rate574=1};
 C(!gh_core_save_system_init(save)&&!gh_game_init_002a5b18(init,&work,&state,&rate,save));late_put((uint8_t*)&work+0x5e4,0x20000000);work.canonical_rate574=1;
 gh_game_prepare prepare={0};gh_room_state room={0};gh_em_scene_placements placements={.stop_flag=&stop};int loaded=0;
 C(!gh_game_prepare_002a5d40(&prepare,save,(uint16_t)room_id,&state)&&!gh_room_state_select_002bebc8(&prepare,(uint16_t)room_id,0,&room)&&
  !gh_em_scene_load_native_00294b98(&placements,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 gh_enemy_request request={0};int spawn=0;int16_t hp=0;uint32_t pc=0;
 C(!gh_enemy_request_from_room_00294ca0(&room,row,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&request,&spawn,&hp,&pc)&&spawn&&request.object_kind==kind&&gh_enemy_is_cem00_placement(&request,(uint16_t)room_id));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*objects;int added=0;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&!gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
 C(!gh_game_objects_add_pinned_001fece0(objects,kind,em,en,&added)&&added&&!gh_game_objects_set_file_extent(objects,kind,em,en));
 gh_id_state *ids=calloc(1,sizeof(*ids));gh_id_runtime *id_runtime=NULL;gh_game_cockpit *cockpit=NULL;
 C(ids&&!gh_bundle_open(language,ln,&lang)&&!gh_id_find_language_data(&lang,&idd)&&!gh_id_system_init_002acc70(ids,&idd)&&!gh_id_runtime_create(ids,1,&id_runtime)&&!gh_id_runtime_set_path_policy(id_runtime,GH_ID_PATH_REFERENCE_NEAREST)&&!gh_game_cockpit_create(id_runtime,ids,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save));
 /* Original202708 registers EM6A's embedded C2 before constructing MD. */
 size_t core_bytes=0;uint8_t *core=NULL,*esp=NULL,*emit=NULL;gh_game_effects *effects=NULL;
 {core=load(disc,"etc/core.dat",&core_bytes);effects=calloc(1,sizeof(*effects));esp=calloc(1,0x100180);emit=calloc(1,0x26060);
  C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_bytes,&bundle));}
 uint32_t fog=0;gh_enemy_entry_bindings b={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE,.boot_elf=elf,.boot_elf_bytes=elf_bytes,.effects=effects};
 gh_enemy_actor native_enemy={0};gh_enemy_entry *entry=&native_enemy.entry;int ready=0;gh_actor_model_status status=gh_enemy_entry_002905d0(entry,&b,&request,0,0,&ready);
 fprintf(stderr,"LATE R%X kind%X dep%X Entry %u pc%X stage%u modelstage%u parts%u\n",room_id,kind,request.dependency_kind,status,entry->frontier,entry->stage,entry->initialize.stage,entry->initialize.model.model.part_count);
 C(status==GH_ACTOR_MODEL_UNSUPPORTED&&entry->frontier==0x28ebf0&&entry->stage==8&&entry->initialize.stage==3&&entry->initialize.model.model.ready);
 gh_enemy_entry_tail *tail=&native_enemy.tail;status=gh_enemy_entry_continue_002022d0(tail,entry,cockpit);
 fprintf(stderr,"LATE R%X Tail %u pc%X count%u scratch%X ready%u\n",room_id,status,tail->frontier,tail->spring_profile.count,tail->spring_profile.original_scratch,tail->springs_ready);
 C(status==GH_ACTOR_MODEL_UNSUPPORTED&&tail->frontier==0x202b88&&tail->stage==3&&!!tail->spring_records.pointer==needed&&tail->springs_ready==needed);
 C(!late_word(entry->object.view.bytes+0x1860));const size_t allocated=gh_heap_used(heap);const gh_game_mt before=init->random;
 C(gh_enemy_entry_continue_002022d0(tail,entry,cockpit)==status&&gh_heap_used(heap)==allocated&&!memcmp(&before,&init->random,sizeof(before)));
 gh_actor_model *model=&entry->initialize.model.model;C(gh_enemy_entry_model_has_registered_resource(model));
 const gh_late_boss *profile=gh_late_boss_placement(&request,(uint16_t)room_id);
 C(profile&&profile->first+8u<=entry->resource.file_extent&&model->native_identity==model);
 C(late_word(model->root.bytes+0x118)==profile->scale);
 const int id=kind==0x275?0xcd:kind==0x256?0xae:kind==0x260?0xa8:kind==0x264?0xaa:0xc2;
 C(entry->initialize.effect_bank.bytes&&effects->emd_tables[id].bytes);
 C(!!entry->initialize.second_effect_bank.bytes==(kind==0x264));
 if(kind==0x264)C(effects->emd_tables[0xbc].bytes);
 C(gh_game_effects_register_boss_00305758(effects,profile->dependency,2,entry->initialize.effect_bank)==GH_EFFECT_ARGUMENT);

 unsigned occurrence=99;
 C(!gh_enemy_model_occurrence_002ddea0(kind,request.dependency_kind,&occurrence)&&
    occurrence==(unsigned)(room_id==0x504)&&entry->initialize.model.occurrence==occurrence);
 for(unsigned bad=0;bad<6;bad++){
  gh_enemy_request reject=request;
  if(!bad)reject.entry_number++;if(bad==1)reject.appearance++;if(bad==2)reject.flags^=1;
  if(bad==3)reject.dependency_flags=1;if(bad==4)reject.object_kind++;if(bad==5)reject.dependency_kind++;
  C(!gh_late_boss_placement(&reject,(uint16_t)room_id));
 }
 C(!gh_late_boss_placement(&request,(uint16_t)(room_id+1)));
 gh_enemy_hp *health=&native_enemy.hp;
 C(gh_enemy_hp_initialize_00202b88(health,tail,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE)==GH_ACTOR_MODEL_UNSUPPORTED&&
    health->stage==1&&health->frontier==0x2036b0&&health->hp&&model->root.bytes[0x17c1]&&model->root.bytes[0x622]);
 C(late_word(model->root.bytes+0x548)==health->hp*0x10001u);
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 gh_enemy_motion *first=&native_enemy.motion;
 C(gh_enemy_motion_initialize_002036b0(first,health,&ik,NULL,NULL)==GH_ACTOR_MOTION_UNSUPPORTED&&
    first->stage==2&&first->frontier==(room_id==0x801?0x306528u:0x157c18u));
 C(model->root.bytes[0x2f5]==profile->state&&first->motion_offset==late_word(entry->resource.bytes+profile->first)&&
    first->sequence_offset==late_word(entry->resource.bytes+profile->first+4));
 /* The Entry fixture is still at its loading phase; QA12562 actualMove dt is1. */
 work.phase569=2;rate=1;native_enemy.b.entry=b;native_enemy.b.canonical_rate=&rate;native_enemy.b.ik=&ik;
 uint8_t *p=model->root.bytes;gh_actor_motion *m=&first->motion;p[0x17c3]=(uint8_t)mirror;
 C(gh_r801_wait_binding(&m->b)&&r801_test_half(p+0x54a)==12000&&!late_word(p+0x748)&&!late_word(p+0x74c)&&!late_word(p+0x750));
 #ifdef GH_TEST_R801_WAIT_AUDIO
 r801_audio_open(disc,heap,init,&work,entry,elf,elf_bytes,&bundle);
#endif
 gh_enemy202_move action={.enemy=&native_enemy,.runtime={.entry=entry,.motion=m},.pending_ai_pc=0x23b968};r801_test_probe probe={.move=&action};m->b.sound=r801_test_sound;m->b.sound_context=&probe;
 for(unsigned bad=0;bad<7;bad++){
  const uint64_t gen=entry->resource.source.generation;gh_actor_motion_bindings wrong=m->b;if(bad==6)entry->resource.source.generation++;
  C(!gh_r801_wait_parameters(&wrong,late_word(entry->resource.bytes+0x3d54)+(bad==0?4u:0u),late_word(entry->resource.bytes+0x3d58)+(bad==1?4u:0u),bad==2?0x3f800000u:0,bad==3?0u:10u,(uint16_t)(2u*mirror+(bad==4?1u:bad==5?0x40u:0u))));entry->resource.source.generation=gen;
 }
 gh_game_mt_seed_0030f2b0(&init->random,seed);gh_game_mt expected=init->random;uint32_t draw;C(!gh_game_mt_next_0030f348(&expected,&draw));const unsigned selected_row=0x3d54+8u*(draw&1u);
 /* Real optional-child call boundaries preserve the original one draw. */
 late_put(p+0x748,1);C(advance_r801_wait_0023b968(&action,p)==GH_ACTOR_MOTION_UNSUPPORTED&&action.frontier==0x281278&&!memcmp(&expected,&init->random,sizeof(expected)));
 C(advance_r801_wait_0023b968(&action,p)==GH_ACTOR_MOTION_UNSUPPORTED&&action.frontier==0x281278&&!memcmp(&expected,&init->random,sizeof(expected)));late_put(p+0x748,0);
 late_put(p+0x74c,1);C(advance_r801_wait_0023b968(&action,p)==GH_ACTOR_MOTION_UNSUPPORTED&&action.frontier==0x283188&&!memcmp(&expected,&init->random,sizeof(expected)));late_put(p+0x74c,0);
 unsigned frames=0;
#ifdef GH_TEST_R801_WAIT_AUDIO
 unsigned cue_draws=0;
#endif
 for(;frames<100;frames++){
  const gh_actor_motion_status moved=advance_r801_wait_0023b968(&action,p);
  #ifdef GH_TEST_R801_WAIT_AUDIO
  if(selected_row==0x3d5c&&probe.calls&&!cue_draws){C(!gh_game_mt_next_0030f348(&expected,&draw));cue_draws=1;}
  if(action.frontier==0x2705d8){C(moved==GH_ACTOR_MOTION_UNSUPPORTED&&probe.calls==1);++frames;break;}
#endif
  if(action.frontier==0x2cba48){C(moved==GH_ACTOR_MOTION_UNSUPPORTED&&probe.calls==1);++frames;break;}
  if(moved!=GH_ACTOR_MOTION_UNSUPPORTED||action.frontier!=0x2097e0)fprintf(stderr,"R801 row%X frame%u status%u pc%X step%u stage%u detail%X\n",selected_row,frames,moved,action.frontier,m->step_stage,action.substate67_stage,m->detail);
  C(moved==GH_ACTOR_MOTION_UNSUPPORTED&&action.frontier==0x2097e0&&p[0x2f6]==1&&r801_wait_selected_clip(&action,m)&&!memcmp(&expected,&init->random,sizeof(expected)));
  action.substate67_stage=0;
 }
 fprintf(stderr,"R801 frontier row%X frames%u program%X seqsample%g samplebits%X\n",selected_row,frames,(unsigned)(uint16_t)probe.packet.program,m->sequence_time,late_word(p+0x430));
 C(frames<100&&action.reaction_resource_offset==selected_row&&!entry->reaction_move);
 #ifdef GH_TEST_R801_WAIT_AUDIO
 C(frames==(selected_row==0x3d54?81u:61u)&&probe.calls==1);
 C(!memcmp(&expected,&init->random,sizeof(expected)));
 r801_audio_finish(m,entry,&init->random);
 r801_audio_close();entry->b.banks=NULL;
#else
 if(selected_row==0x3d5c){C(frames==3&&!gh_game_mt_next_0030f348(&expected,&draw));static const unsigned cues[]={0xa,0xb,0xe};C(probe.packet.program==(int16_t)(late_word(p+0x424)+cues[draw%3u]));}
 else C(frames==36&&probe.packet.program==7&&probe.packet.sequence_owner==m);
 C(!memcmp(&expected,&init->random,sizeof(expected)));const uint32_t sample=late_word(p+0x430);const gh_motion_sound_request pending=probe.packet;
 for(unsigned retry=0;retry<3;retry++)C(advance_r801_wait_0023b968(&action,p)==GH_ACTOR_MOTION_UNSUPPORTED&&action.frontier==0x2cba48&&!memcmp(&expected,&init->random,sizeof(expected))&&sample==late_word(p+0x430)&&pending.program==probe.packet.program&&!entry->reaction_move);
 C(!gh_enemy_r801_wait_sound_request(model,&action.reaction_sound));
#endif
 gh_game_scene_tables actors={0};C(!gh_scene_actors_0012e670(&actors,&bundle));
 C(!gh_enemy_entry_tail_abort(tail)&&!tail->spring_records.pointer&&!tail->springs_ready);
 C(!gh_enemy_entry_abort_prefix(entry)&&!gh_scene_actors_reset_0012e800(&actors));
 C(!gh_game_cockpit_destroy(cockpit));gh_id_runtime_destroy(id_runtime);free(ids);gh_game_objects_destroy(objects);gh_game_objects_destroy(global);free(init);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(language);free(em);free(rd);free(core);free(esp);free(emit);free(effects);
 fprintf(stderr,"PASS R801 actual EM6A seed%u mirror%u row%X firstVoice%u frames%u stableMT/nativecleanup heap0\n",seed,mirror,selected_row,probe.calls,frames);
}
static void check_r801_6b(gh_disc *disc,const uint8_t *elf,size_t bytes){
#ifdef GH_TEST_R801_WAIT_AUDIO
 for(unsigned test=0;test<4;test++){
  unsigned seed=0;if(test){for(;;seed++){gh_game_mt local={0};gh_game_mt_seed_0030f2b0(&local,seed);uint32_t first,second;C(!gh_game_mt_next_0030f348(&local,&first)&&!gh_game_mt_next_0030f348(&local,&second));if((first&1u)&&second%3u==test-1u)break;}}
  for(unsigned mirror=0;mirror<2;mirror++)r801_wait_case(disc,elf,bytes,0x801,0,0x26a,0,seed,mirror);
 }
#else
 for(unsigned seed=0;seed<2;seed++)for(unsigned mirror=0;mirror<2;mirror++)r801_wait_case(disc,elf,bytes,0x801,0,0x26a,0,seed,mirror);
#endif
}
