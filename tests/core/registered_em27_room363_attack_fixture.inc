#include "registered_em27_grab_fixture.inc"
#include "registered_em27_room363.h"
#include "game_effects_frame.h"
#include "game_om382.h"
#include "game_effect_release.h"
typedef struct {unsigned calls,swing113,swing11d,failures;int pause_next;} em27_armed_sound;
static uint32_t em27_armed_clock(void *p){uint32_t *clock=p;return ++*clock;}
static gh_actor_motion_status em27_armed_record_sound(void *opaque,const gh_motion_sound_request *r,uint32_t *handle,uint32_t *pc)
{
 em27_armed_sound *s=opaque;++s->calls;
 if(!r->bank&&r->program==0x113&&s->pause_next){--s->pause_next;++s->failures;*pc=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;}
 if(!r->bank&&r->program==0x113)++s->swing113;if(!r->bank&&r->program==0x11d)++s->swing11d;
 fprintf(stderr,"EM27 ARMED sound bank%u program%X\n",(unsigned)r->bank,(unsigned)r->program);*handle=s->calls;*pc=0;return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status em27_armed_release(void *opaque,const gh_title_player_view *actor,int32_t kind,uint32_t mode,uint32_t *pc)
{
 unsigned slot;return gh_game_effect_release_00306200(opaque,actor,kind,mode,pc,&slot)?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_OK;
}
#include "registered_em27_room363_chase_fixture.inc"
static int check_registered_em27_room363_attack(const gh_enemy_actor_bindings *bindings,
 gh_game_title_player *player,const gh_hitarea_object give[5],gh_hitarea_frame *ledger,
 const gh_hitarea_frame_bindings *lb,const uint8_t *elf,size_t elf_size,gh_disc *disc,unsigned rank_raw,unsigned mirror)
{
 (void)ledger;(void)lb;
 const uint16_t old_rank=death_half(bindings->entry.save.bytes+0x1c);memcpy(bindings->entry.save.bytes+0x1c,&(uint16_t){(uint16_t)rank_raw},2);
 gh_enemy_actor_bindings b=*bindings;const float actor_rate=1;b.canonical_rate=&actor_rate;gh_game_init_state *init=b.entry.init;
 const uint16_t old_room=b.entry.work->room;const gh_game_mt saved_rng=init->random;
 uint8_t heat[sizeof(init->heat)],manager[sizeof(init->enemies)],saved_player[GH_TITLE_PLAYER_BYTES],saved_give[5][0x50];
 memcpy(heat,init->heat,sizeof(heat));memcpy(manager,init->enemies,sizeof(manager));
 memcpy(saved_player,player->view.bytes,sizeof(saved_player));for(unsigned i=0;i<5;i++)memcpy(saved_give[i],give[i].bytes,0x50);
 b.entry.work->room=0x102;b.entry.boot_elf=elf;b.entry.boot_elf_bytes=elf_size;
 size_t room_bytes;uint8_t *room_data=load(disc,"st1/r102.dat",&room_bytes);CHECK(room_data);
 gh_bundle room_bundle;gh_bundle_entry ems;gh_game_prepare prepare={0};gh_room_state room;
 uint8_t game_state=0,stop_flag=1;int loaded=0;gh_em_scene_placements placements={.stop_flag=&stop_flag};
 CHECK(!gh_bundle_open(room_data,room_bytes,&room_bundle)&&!gh_bundle_find(&room_bundle,"EMS",0,&ems)&&
  !gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x102,&game_state)&&
  !gh_room_state_select_002bebc8(&prepare,0x102,0,&room)&&
  !gh_em_scene_load_native_00294b98(&placements,&room,&ems,b.entry.work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 gh_enemy_request request={0};uint32_t pc=0;unsigned row;
 for(row=0;row<64;row++){int spawn=0;int16_t hp=0;
  CHECK(!gh_enemy_request_from_room_00294ca0(&room,row,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&request,&spawn,&hp,&pc));
  if(spawn&&request.entry_number==4)break;
 }
 CHECK(row<64&&request.object_kind==0x202&&request.dependency_kind==0x200&&request.dependency_flags==1);
 gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));CHECK(enemy);gh_game_title_player *original=NULL;
 gh_actor_motion_status status=gh_enemy_actor_enter_002905d0(enemy,&b,&request,0,0,&original);
 if(status)fprintf(stderr,"EM00 room363 Give12 factory status%u pc%08X stage%u row%u flags%08X depflags%X\n",status,enemy->frontier,enemy->stage,row,request.flags,request.dependency_flags);
 CHECK(!status&&original==&enemy->entry.object&&enemy->entry.published&&enemy->hitareas.created[0]&&
  enemy->entry.initialize.model.occurrence==0&&word(enemy->entry.object.view.bytes+0x564)==0x227&&
  gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model));
 gh_game_scene_tables room_actors={0};CHECK(!gh_scene_actors_0012e670(&room_actors,&room_bundle));
 enemy->b.actors=&room_actors;
 size_t weapon_bytes;uint8_t *weapon_data=load(disc,"om/om63.dat",&weapon_bytes);CHECK(weapon_data);
 gh_stage_slots slots={0};gh_game_objects *objects=NULL;int added=0;
 CHECK(!gh_game_objects_create(&slots,0,&objects)&&!gh_stage_slots_reset(&slots,NULL)&&
  !gh_game_objects_add_pinned_001fece0(objects,0x363,weapon_data,weapon_bytes,&added)&&added&&
  !gh_game_objects_set_file_extent(objects,0x363,weapon_data,weapon_bytes));
 gh_scene_dynamic_owner dynamic={0};CHECK(!gh_scene_dynamic_bind(&dynamic,&room_actors,b.entry.packet_heap));
 gh_om_initializer_bindings initializer={.work=b.entry.work,.packet_heap=b.entry.packet_heap,.fog_rgb=b.entry.fog_rgb,
  .init=init,.shapes=&b.shapes,.dynamic=&dynamic,.elf=elf,.elf_bytes=elf_size,.save=b.entry.save};
 uint8_t serial=0;gh_object_resource_bindings resources={0};
 gh_om_factory_bindings fb={.pools=b.entry.pools,.work=b.entry.work,.room_state=&room,.objects=objects,
  .room_objects=b.entry.room_objects,.factory_serial=&serial,.resources=&resources,.initializer=&initializer};
 gh_om_factory factory={0};CHECK(!gh_om_factory_bind(&factory,&fb,1));
 gh_om_runtime_create create={0};gh_om_object *weapon=NULL;
 CHECK(!gh_om_factory_create_0030fa98(&factory,&create,0x363,UINT16_MAX,&weapon)&&weapon&&
  !gh_om_factory_initialize_runtime_weapon_001c9268(&factory,weapon));
 gh_om382_state *weapon_state=(gh_om382_state*)weapon->initialization;
 memcpy(weapon->view.bytes+0x56a,&(uint16_t){2},2);
 float rate=1;uint8_t weapon_phase=1;gh_om_frame_runtime runtime={.init=init,.canonical_rate=&rate,.scene_tables=&room_actors};
 CHECK(!gh_om382_move_prefix_001c9860(weapon_state,&runtime,NULL,&weapon_phase,&rate,GH_STATIC_BINARY32_REFERENCE,&pc));
 gh_collision_scroll_mutation scroll={0};
 uint8_t *e=enemy->entry.object.view.bytes;e[0x17c3]=(uint8_t)mirror;memcpy(e+0x16c4,&(uint32_t){8},4);memcpy(e+0x2f4,&(uint32_t){0x00017300},4);
 gh_actor_motion_call pickup={0};gh_actor_motion *motion=&enemy->motion.motion;
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&pickup,motion,&motion->b,
  word(enemy->entry.resource.bytes+0x488),word(enemy->entry.resource.bytes+0x48c),0,3,mirror?2:0,1)&&
  !gh_actor_motion_call_step_002a8578(&pickup));

 CHECK(!gh_enemy_timers_pickup_room_weapon_0026ab20(&enemy->timers,&enemy->entry,&factory,weapon->handle,&room_actors,&scroll)&&
  gh_enemy_timers_room_weapon(&enemy->timers)==weapon&&!gh_enemy_timers_held_weapon(&enemy->timers));


 const gh_boot_work old_work=*b.entry.work;
 const gh_game_camera old_camera=init->camera;gh_game_camera *old_active=init->active_camera;
 gh_game_pl_camera camera={0};CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 float eye[4]={0,5,5,1},target[4]={0,0,0,1};memcpy(eye,enemy->entry.object.view.alias_f0,12);eye[1]+=5;eye[2]+=5;
 memcpy(target,enemy->entry.object.view.alias_f0,12);memcpy(camera.fields+0x210,eye,16);memcpy(camera.fields+0x200,target,16);
 gh_object_opacity_environment opacity={init,&camera,&player->view,1};
 gh_bundle_entry pfd;gh_scene_nearcheck navigation={0};CHECK(!gh_bundle_find(&room_bundle,"PFD",0,&pfd)&&!gh_scene_nearcheck_bind_0031c1d0(&navigation,&pfd));
 size_t core_bytes;uint8_t *core=load(disc,"etc/core.dat",&core_bytes);
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);gh_game_effects *effects=calloc(1,sizeof(*effects));CHECK(core&&esp&&emit&&effects);
 CHECK(!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_bytes,&room_bundle));
 gh_effect_release_bindings release={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060};
 gh_effect_create_bindings fx={.storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects},
  .work=b.entry.work,.random=&init->random,.model=&enemy->entry.initialize.model.model,.atan_coeff=enemy->b.atan_coeff};
 em27_armed_sound sounds={0};motion->b.sound=em27_armed_record_sound;motion->b.sound_context=&sounds;
 motion->b.effect=em27_armed_release;motion->b.context=&release;
 memcpy((uint8_t*)b.entry.work+0x55c,&(float){1},4);((uint8_t*)b.entry.work)[0x569]=1;
 CHECK(!check_registered_em27_room363_chase(enemy,weapon,player,&navigation,&opacity,&fx,elf,elf_size));
 memcpy(e+0x2f4,&(uint32_t){0},4);gh_actor_motion_call idle={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&idle,motion,&motion->b,
  word(enemy->entry.resource.bytes+0x44c),word(enemy->entry.resource.bytes+0x450),0,10,mirror?2:0,1)&&!gh_actor_motion_call_step_002a8578(&idle));
 memcpy(e+0x2f4,&(uint32_t){0x1600},4);memcpy(e+0x16d0,&(uint32_t){0x04200002},4);memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
 memcpy(e+0x5a8,&actor_rate,4);memset(e+0x16c0,0,4);memset(e+0x1734,0,4);memset(e+0x17cc,0,4);memset(e+0x1864,0,8);
 float destination[3];memcpy(destination,enemy->entry.object.view.alias_f0,12);destination[2]+=2;
 memcpy(player->view.alias_f0,destination,12);memcpy(e+0x16a0,destination,12);memcpy(e+0x618,&(float){4},4);
 memcpy(e+0x104,&(float){0},4);memset(e+0x100,0,4);memset(e+0x108,0,4);
 gh_effects_frame_globals globals={0};CHECK(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size));
 gh_game_scene_aux profile={0};uint32_t clock=0;
 gh_effects_frame_bindings fxb={.storage=release,.work=b.entry.work,.init=init,.current_player=&player->view,
  .globals=&globals,.profile=&profile,.clock=em27_armed_clock,.clock_context=&clock,.atan_coeff=enemy->b.atan_coeff,
  .policy=GH_STATIC_BINARY32_REFERENCE,.camera=&camera,.actors=&room_actors};
 gh_game_effects_frame frame={0};
 runtime.context=&release;runtime.release_effect=em27_armed_release;runtime.solids=b.solids;memcpy(init->enemies+0x548,&actor_rate,4);
 gh_om_frame_state weapon_move={0};CHECK(!gh_om_frame_bind_runtime(&weapon_move,&runtime));
 const gh_object_move_request weapon_request={.handle=weapon->handle,.original_entry=0x1c9860,.actor=weapon->view};
 const size_t actor_bytes=enemy->entry.object.view.size;uint8_t *pre_attack=malloc(actor_bytes),*rejected=malloc(actor_bytes);CHECK(pre_attack&&rejected);
 memcpy(pre_attack,e,actor_bytes);const gh_actor_motion pre_motion=*motion;const gh_object_view pre_resource=enemy->entry.resource;
 const gh_enemy_timers pre_timers=enemy->timers;const gh_enemy_request pre_request=enemy->entry.request;
 const gh_object_source_witness weapon_source=weapon->resource.source;const uint32_t child_handle=weapon_state->common.model.external_child_handle;
 const uint32_t real_weapon_handle=weapon->handle;const gh_boot_work *factory_work=factory.bindings.work;
 const gh_game_mt pre_random=init->random;gh_boot_work foreign=*b.entry.work;
 for(unsigned bad=0;bad<12;bad++){
  memcpy(e,pre_attack,actor_bytes);*motion=pre_motion;enemy->entry.resource=pre_resource;enemy->entry.request=pre_request;enemy->entry.published=1;
  enemy->timers=pre_timers;weapon->resource.source=weapon_source;weapon_state->common.model.external_child_handle=child_handle;weapon->handle=real_weapon_handle;factory.bindings.work=factory_work;
  if(bad==0)enemy->entry.published=0;
  if(bad==1)enemy->entry.resource.source.generation++;
  if(bad==2)enemy->timers.room_weapon_stage=4;
  if(bad==3)weapon->resource.source.generation++;
  if(bad==4)weapon_state->common.model.external_child_handle++;
  if(bad==5)motion->b.resource_bytes--;
  if(bad==6)enemy->entry.request.dependency_flags=0;
  if(bad==7)memcpy(e+0x16c4,&(uint32_t){7},4);
  if(bad==8)factory.bindings.work=&foreign;
  if(bad==9)memcpy(e+0x6ec,&(uint32_t){1},4);
  if(bad==10)weapon->handle++;
  if(bad==11)enemy->timers.room_weapon_handle++;
  memcpy(e+0x2f4,&(uint32_t){0x4700},4);memcpy(rejected,e,actor_bytes);
  gh_enemy202_move swing={.stage=10,.pending_ai_pc=0x233738};
  const int stopped=gh_enemy202_move_00208be0(&swing,enemy,&player->view,elf,elf_size);
  /* An unpublished entry is rejected before dispatch. */
  const int denied_at_owner=bad?(stopped==GH_ACTOR_MOTION_UNSUPPORTED&&swing.frontier==0x233738):
     (stopped==GH_ACTOR_MOTION_ARGUMENT&&!swing.frontier);
  if(!denied_at_owner||memcmp(rejected,e,actor_bytes)||memcmp(&pre_random,&init->random,sizeof(pre_random)))
   fprintf(stderr,"EM27 swing bad%u status%d pc%X stage%u actor%d mt%d\n",bad,stopped,swing.frontier,swing.substate67_stage,
    memcmp(rejected,e,actor_bytes),memcmp(&pre_random,&init->random,sizeof(pre_random)));
  CHECK(denied_at_owner&&
    !memcmp(rejected,e,actor_bytes)&&!memcmp(&pre_random,&init->random,sizeof(pre_random)));
  memcpy(e+0x2f4,&(uint32_t){0x1600},4);
  memcpy(rejected,e,actor_bytes);gh_enemy202_move denied={.stage=10,.pending_ai_pc=0x21fd50};
  CHECK(gh_enemy202_move_00208be0(&denied,enemy,&player->view,elf,elf_size)&&
    !memcmp(rejected,e,actor_bytes)&&!memcmp(&pre_random,&init->random,sizeof(pre_random))&&!word(emit+0x26000));
 }
 memcpy(e,pre_attack,actor_bytes);*motion=pre_motion;enemy->entry.resource=pre_resource;enemy->entry.request=pre_request;enemy->entry.published=1;
 enemy->timers=pre_timers;weapon->resource.source=weapon_source;weapon_state->common.model.external_child_handle=child_handle;weapon->handle=real_weapon_handle;factory.bindings.work=factory_work;
 /* Pause before the effect bridge to check both 23387C draws. A
  * repeated call must not consume another draw or rebind the clip. */
 for(unsigned side=0;side<=1;side++){
  memcpy(e,pre_attack,actor_bytes);*motion=pre_motion;init->random=pre_random;
  memcpy(e+0x2f4,&(uint32_t){0x4700},4);
  gh_game_mt expected;uint32_t draw;
  for(unsigned skip=0;;skip++){
   expected=init->random;
   CHECK(skip<128&&!gh_game_mt_next_0030f348(&expected,&draw));
   if((draw&1u)==side)break;
   init->random=expected;
  }
  const size_t row=side?0x4a4:0x474;
  gh_enemy202_move swing={.stage=10,.pending_ai_pc=0x233738};
  for(unsigned attempt=0;attempt<2;attempt++){
   gh_actor_motion_status rc=gh_enemy202_move_00208be0(&swing,enemy,&player->view,elf,elf_size);
   if(swing.frontier!=0x2a8608)fprintf(stderr,"EM27 swing status%u pc%X stage%u\n",rc,swing.frontier,swing.substate67_stage);
   CHECK(rc&&swing.frontier==0x2a8608&&swing.substate67_stage==181&&
     swing.reaction_resource_offset==row&&motion->original_call.release_previous&&
     motion->original_call.motion_offset==word(enemy->entry.resource.bytes+row)&&
     motion->original_call.candidate_offset==word(enemy->entry.resource.bytes+row+4)&&
     motion->original_call.blend_frames==3&&motion->original_call.flags==(e[0x17c3]?2:0)&&
     word(e+0x1874)==(side?40:60)&&(word(e+0x1880)&0xffff)==0x142&&
     !memcmp(&expected,&init->random,sizeof(expected))&&!word(emit+0x26000));
  }
  /* The 47 sweep uses the same registered child as 16, including
   * the sound reached on 474 after the first thirty samples. */
  memcpy(e+0x2f4,&(uint32_t){0x14700},4);
  const unsigned kind=side?0x3a:0x3b;
  const gh_actor_model *swing_model=&enemy->entry.initialize.model.model;
  CHECK(gh_om363_sweep_give_matches(swing_model,kind)&&
    !gh_om363_sweep_give_matches(swing_model,side?0x3b:0x3a));
  for(unsigned index=0;index<2;index++){
   uint8_t *fields=e+0x1870+index*0x14;
   for(unsigned field=0;field<18;field++){
    fields[field]^=1;
    CHECK(!gh_om363_sweep_give_matches(swing_model,kind));
    fields[field]^=1;
   }
  }
  motion->original_call.candidate_offset^=4;
  CHECK(!gh_om363_sweep_give_matches(swing_model,kind));
  motion->original_call.candidate_offset^=4;
  if(!side){
   em27_armed_sound sweep={0};
   motion->b.sound_context=&sweep;motion->sequence_held_weapon=&weapon->view;
   memcpy(e+0x444,&(float){1},4);memcpy(e+0x3a8,&(float){1},4);
   for(unsigned n=0;n<96&&motion->sequence_time<36;n++){
    int ended=0;
    CHECK(!gh_actor_motion_step_00157c18(motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
   }
   CHECK(sweep.swing113+sweep.swing11d>0);
   motion->sequence_held_weapon=NULL;
  }
 }
 memcpy(e,pre_attack,actor_bytes);*motion=pre_motion;init->random=pre_random;
 sounds.pause_next=1;unsigned sound_retries=0,effect_retries=0;
 unsigned observed=0,ticks=0;const gh_game_mt attack_rng=init->random;
 for(;ticks<600;ticks++){
  gh_enemy202_move move={0};
  CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity)&&!gh_enemy202_move_bind_navigation(&move,&navigation)&&
    !gh_enemy202_move_bind_player_aux_698(&move,NULL)&&!gh_enemy202_move_bind_impact(&move,&fx));
  const unsigned before_phase=e[0x2f6];const gh_game_mt before_move=init->random;
  move.stage=10;move.pending_ai_pc=0x21fd50;
  if(before_phase==4&&!effect_retries){
   move.impact_bindings.storage.effects=NULL;
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&move.frontier==0x2a8608&&move.substate67_stage==207&&
     e[0x2f6]==4&&move.substate67_motion.complete&&!memcmp(&before_move,&init->random,sizeof(before_move)));
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&move.frontier==0x2a8608&&
     !memcmp(&before_move,&init->random,sizeof(before_move)));
   move.impact_bindings=fx;++effect_retries;
  }
  status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  if(status&&move.frontier==0x2cba48){
   const gh_game_mt paused_random=init->random;const uint32_t frame_bits=word(e+0x430);sounds.pause_next=1;
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&move.frontier==0x2cba48&&
     word(e+0x430)==frame_bits&&!memcmp(&paused_random,&init->random,sizeof(paused_random)));
   sounds.pause_next=0;status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);++sound_retries;
  }
  if(status)fprintf(stderr,"EM27 ARMED tick%u status%u pc%08X stage%u handler%u phase%u SEQ%X sounds%u/%u MT%u\n",ticks,status,move.frontier,move.stage,move.substate67_stage,e[0x2f6],death_half(e+0x3ac),sounds.swing113,sounds.swing11d,init->random.index);
  CHECK(!status&&move.original_returned);observed|=1u<<e[0x2f6];
  if(death_half(e+0x2f4)==0x1600&&(e[0x2f6]==5||e[0x2f6]==7)){
   const unsigned kind=e[0x2f6]==5?0x3a:0x3b;
   const gh_actor_model *model=&enemy->entry.initialize.model.model;
   CHECK(gh_registered_em27_room363_give(model,kind));
   CHECK(!gh_registered_em27_room363_give(model,kind==0x3a?0x3b:0x3a));
   uint8_t *row=e+(kind==0x3a?0x1870:0x1884);
   for(unsigned j=0;j<=16;j+=4){
    row[j]^=1;CHECK(!gh_registered_em27_room363_give(model,kind));row[j]^=1;
   }
   motion->original_call.candidate_offset++;
   CHECK(!gh_registered_em27_room363_give(model,kind));
   motion->original_call.candidate_offset--;
   weapon->resource.source.generation++;
   CHECK(!gh_registered_em27_room363_give(model,kind));
   weapon->resource.source.generation--;
   CHECK(gh_registered_em27_room363_give(model,kind));
  }
  if(before_phase==4){
   gh_game_mt expected=before_move;uint32_t draw;unsigned swings=1;
   if(rank_raw>=3000){CHECK(!gh_game_mt_next_0030f348(&expected,&draw));swings+=draw&1u;}
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));swings+=draw&1u;
   CHECK(death_half(e+0x568)==swings&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
  CHECK(!gh_om_frame_move(&weapon_move,&factory,&weapon_request,b.entry.work,GH_STATIC_BINARY32_REFERENCE,&pc)&&weapon_move.complete);
  CHECK(!gh_om_frame_next_call(&weapon_move));
  CHECK(!gh_effect_create_bind_trail_pools(effects,b.entry.pools));
  const gh_effect_status fx_status=gh_game_effects_frame_update_0030f228(&frame,&fxb);
  if(fx_status)fprintf(stderr,"EM27 ARMED FX tick%u status%u pc%08X stage%u emitter%u esp%u\n",ticks,fx_status,frame.frontier,frame.stage,frame.emitter_index,frame.esp_index);
  CHECK(!fx_status);
  if(death_half(e+0x2f4)!=0x1600)break;
 }
 fprintf(stderr,"EM27 ARMED result rank%u mirror%u ticks%u observed%X next%08X retries%u/%u soundfails%u\n",rank_raw,mirror,ticks,observed,word(e+0x2f4),sound_retries,effect_retries,sounds.failures);
 CHECK(ticks<600&&(observed&(1u<<3))&&(observed&(1u<<5))&&(observed&(1u<<7))&&(rank_raw?death_half(e+0x2f4)==0x4700:!word(e+0x2f4))&&
  gh_enemy_timers_room_weapon(&enemy->timers)==weapon&&sounds.swing113&&sounds.swing11d&&sound_retries==1&&effect_retries==1&&sounds.failures==2);
 fprintf(stderr,"EM27 ARMED complete rank%u mirror%u ticks%u phases%X sound%u/%u MT%u->%u swings%u next%08X\n",rank_raw,mirror,ticks,observed,sounds.swing113,sounds.swing11d,attack_rng.index,init->random.index,death_half(e+0x568),word(e+0x2f4));
 /* On the R102 recovery exit 23D0F4 chooses 3E4 after the
  * default draw. Keep the live room object and the completed swing. */
 if(!rank_raw){
  const gh_actor_motion ended=*motion;
  const gh_game_mt saved=init->random;
  memcpy(rejected,e,actor_bytes);
  for(unsigned trial=0;trial<3;trial++){
   *motion=ended;memcpy(e,rejected,actor_bytes);
   memcpy(e+0x2f4,&(uint32_t){0x6c00},4);memcpy(e+0x16c4,&(uint32_t){8},4);
   if(!trial)motion->original_call.candidate_offset+=4;
   if(trial==1)e[0x436]=0;
   gh_enemy202_move recover={0};
   CHECK(!gh_enemy202_move_bind_opacity(&recover,&opacity)&&!gh_enemy202_move_bind_navigation(&recover,&navigation)&&
     !gh_enemy202_move_bind_player_aux_698(&recover,NULL)&&!gh_enemy202_move_bind_impact(&recover,&fx));
   recover.stage=10;recover.pending_ai_pc=0x23c620;
   status=gh_enemy202_move_00208be0(&recover,enemy,&player->view,elf,elf_size);
   if(trial<2){
    CHECK(status&&recover.frontier==0x23d0f4&&!memcmp(&saved,&init->random,sizeof(saved)));
    continue;
   }
   if(status)fprintf(stderr,"armed recovery pc%X stage%u cursor%X sample%g flags%X\n",
     recover.frontier,recover.substate67_stage,word(e+0x430),motion->sequence_time,death_half(e+0x3ac));
   gh_game_mt expected=saved;uint32_t draw;
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!status&&recover.original_returned&&word(e+0x2f4)==0x16c00&&
     motion->motion.offset==word(enemy->entry.resource.bytes+0x3e4)&&
     motion->sequence_offset==word(enemy->entry.resource.bytes+0x3e8)&&motion->original_call.release_previous&&
     motion->original_call.blend_frames==10&&motion->original_call.flags==2u*e[0x17c3]&&
     !memcmp(&expected,&init->random,sizeof(expected)));
  }
  memcpy(e,rejected,actor_bytes);*motion=ended;init->random=saved;
 }
 for(unsigned drain=0;drain<600;drain++)CHECK(!gh_game_effects_frame_update_0030f228(&frame,&fxb));
 for(unsigned i=0;i<8;i++)CHECK(!word(emit+0x26000+i*4));
 for(unsigned i=0;i<32;i++)CHECK(!word(esp+0x100000+i*4));
 /* 253DE8 can detach the weapon before the next 2A8578 releases
  * its selector's trail. Retain the original 7C row and factory. */
 gh_effect_create_bindings swing_fx=fx;
 swing_fx.model=&weapon_state->common.model;
 gh_effect_create_call trail={0};
 const gh_title_player_view *selector=&enemy->entry.object.view;
 CHECK(!gh_effect_create_r101_weapon_002a8608(&trail,&weapon->view,selector,0x7c,word(e+0x114))&&
       !gh_game_effect_create_00306528(&trail,&swing_fx)&&trail.complete);
 unsigned sample_slot=1024;
 gh_effect_esp_view child;
 for(unsigned n=0;n<5&&sample_slot==1024;n++){
  CHECK(!gh_game_effects_frame_update_0030f228(&frame,&fxb));
  for(unsigned i=0;i<1024;i++)
   if(!gh_effect_create_esp_at(effects,i,&child)&&child.type==9&&child.initialized){
    sample_slot=i;break;
   }
 }
 CHECK(sample_slot<1024&&gh_effect_weapon_esp_is_bound(effects,&child));
 CHECK(!gh_enemy_timers_drop_room_weapon_0026b1e8(&enemy->timers,&enemy->entry,&room_actors,&scroll,&pc));
 gh_effect_emitter_view emitter;
 CHECK(!gh_effect_create_emitter_at(effects,child.emitter_slot,&emitter)&&
   !emitter.model->external_parent&&!emitter.model->external_owner&&
   gh_effect_r101_weapon_emitter_is_bound(&emitter)&&gh_effect_weapon_esp_is_bound(effects,&child));
 gh_effect_emitter_view stale=emitter;
 stale.serial++;CHECK(!gh_effect_r101_weapon_emitter_is_bound(&stale));
 stale=emitter;stale.creator_identity++;CHECK(!gh_effect_r101_weapon_emitter_is_bound(&stale));
 weapon->resource.source.generation++;
 CHECK(!gh_effect_r101_weapon_emitter_is_bound(&emitter)&&!gh_effect_weapon_esp_is_bound(effects,&child));
 weapon->resource.source.generation--;
 gh_effect_create_call rejected_trail={0};
 CHECK(!gh_effect_create_r101_weapon_002a8608(&rejected_trail,&weapon->view,selector,0x7c,word(e+0x114))&&
    gh_game_effect_create_00306528(&rejected_trail,&swing_fx)==GH_EFFECT_UNSUPPORTED&&
    rejected_trail.frontier==0x303a30);
 const gh_game_mt before_release=init->random;
 unsigned released=0;
 CHECK(!gh_game_effect_release_00306200(&fx.storage,selector,0,1,&pc,&released)&&
   (word(esp+0x100080+4*(sample_slot>>5))&(0x80000000u>>(sample_slot&31)))&&
   !gh_game_effect_release_00306200(&fx.storage,selector,0,1,&pc,&released)&&
   !memcmp(&before_release,&init->random,sizeof(before_release)));
 for(unsigned n=0;n<120;n++)CHECK(!gh_game_effects_frame_update_0030f228(&frame,&fxb));
 for(unsigned i=0;i<8;i++)CHECK(!word(emit+0x26000+i*4));
 for(unsigned i=0;i<32;i++)CHECK(!word(esp+0x100000+i*4));
 /* Genuine EMS stamp3 and the already acquired/released stamp4 share
  * this fixture's active camera, real PFD, effects and collision ledger. */
 if(!rank_raw&&!mirror){
  CHECK(!check_east98_plain_approach(enemy,player,&room,elf,elf_size,&opacity,&navigation,&fx));
  CHECK(!check_east98_released_take(enemy,player,give,ledger,lb,0));
  CHECK(!check_east98_released_take(enemy,player,give,ledger,lb,1));
  CHECK(!check_released_short_followup(enemy,player,&navigation,&opacity,&fx,elf,elf_size));
 }
 CHECK(!check_registered_em27_grab(enemy,player,elf,elf_size,rank_raw,mirror,&opacity,&navigation,&fx));
 CHECK(!check_registered_em27_exhaustion(enemy,player,give,ledger,lb,pre_attack,actor_bytes,&opacity,&navigation,&fx));
 CHECK(!gh_effect_create_begin_native_shutdown(effects));gh_effect_create_forget_on_owner_destroy(effects);
 CHECK(!gh_enemy_actor_shutdown_native(enemy)&&!gh_om_factory_release(&factory));gh_game_objects_destroy(objects);
 gh_scene_nearcheck_release(&navigation);CHECK(!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic));
 free(pre_attack);free(rejected);free(effects);free(esp);free(emit);free(core);free(weapon_data);free(enemy);free(room_data);
 memcpy(bindings->entry.save.bytes+0x1c,&old_rank,2);
 *b.entry.work=old_work;b.entry.work->room=old_room;init->camera=old_camera;init->active_camera=old_active;
 memcpy(init->heat,heat,sizeof(heat));memcpy(init->enemies,manager,sizeof(manager));init->random=saved_rng;
 memcpy(player->view.bytes,saved_player,sizeof(saved_player));for(unsigned i=0;i<5;i++)memcpy(give[i].bytes,saved_give[i],0x50);
 puts("PASS real exchanged227 room363 pickup/44C ->armed16 opening, swing/recovery EST and Give, original sound normalization, complete return to idle");return 0;
}
