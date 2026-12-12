/* Original TXE0 factory, mode8 C0/C8, then23F970's same-resource488/48C.
 * Effect consumer is a release contract probe, not a rendered-effect claim. */
#include "game_om382.h"
#include "game_scene_exit_leaves.h"
#include "registered_em27_home_idle_fixture.inc"
static void exchanged_pickup_attach(gh_disc *disc,gh_enemy_actor *enemy,const uint8_t *elf,size_t elf_bytes)
{
 gh_enemy_entry *e=&enemy->entry;gh_boot_work *work=e->b.work;uint8_t *raw=e->object.view.bytes;
 size_t rn,wn;uint8_t *room_data=load(disc,"st1/r102.dat",&rn),*weapon_data=load(disc,"om/om63.dat",&wn);
 gh_bundle room;C(!gh_bundle_open(room_data,rn,&room));gh_game_scene_tables actors={0};C(!gh_scene_actors_0012e670(&actors,&room));
 gh_game_prepare prepare={0};gh_room_state room_state;uint8_t game_state=0;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x102,&game_state)&&
   !gh_room_state_select_002bebc8(&prepare,0x102,0,&room_state));
 gh_game_math_globals math={0};gh_collision_pairs pairs={0};
 C(!gh_game_math_globals_from_elf(&math,elf,elf_bytes)&&!gh_game_math_static_initialize_003079c8(&math,work,1,0xffff)&&
   !gh_collision_pairs_construct_002b8ae0(&pairs,e->b.packet_heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 C(!gh_hitarea_objects_construct_001fde00(e->b.init,NULL)&&!gh_game_object_pool_reset_001fdea8(e->b.init));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 gh_stage_slots slots={0};gh_game_objects *objects;int added;
 C(!gh_game_objects_create(&slots,0,&objects)&&!gh_stage_slots_reset(&slots,NULL)&&
   !gh_game_objects_add_pinned_001fece0(objects,0x363,weapon_data,wn,&added)&&added&&
   !gh_game_objects_set_file_extent(objects,0x363,weapon_data,wn));
 gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&actors,e->b.packet_heap));
 gh_om_initializer_bindings initializer={.work=work,.packet_heap=e->b.packet_heap,.fog_rgb=e->b.fog_rgb,
  .init=e->b.init,.shapes=&shapes,.dynamic=&dynamic,.elf=elf,.elf_bytes=elf_bytes,.save=e->b.save};
 uint8_t serial=0;gh_object_resource_bindings resources={0};
 gh_om_factory_bindings fb={.pools=e->b.pools,.work=work,.room_state=&room_state,.objects=objects,
  .room_objects=e->b.room_objects,.factory_serial=&serial,.resources=&resources,.initializer=&initializer};
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&fb,1));
 gh_om_runtime_create create={0};gh_om_object *weapon=NULL;
 C(!gh_om_factory_create_0030fa98(&factory,&create,0x363,UINT16_MAX,&weapon)&&weapon&&
   !gh_om_factory_initialize_runtime_weapon_001c9268(&factory,weapon));
 gh_om382_state *state=(gh_om382_state *)weapon->initialization;
 memcpy(weapon->view.bytes+0x56a,&(uint16_t){2},2);float rate=1;uint8_t phase=1;uint32_t pc=0;
 gh_om_frame_runtime runtime={.init=e->b.init,.canonical_rate=&rate,.scene_tables=&actors};
 C(!gh_om382_move_prefix_001c9860(state,&runtime,NULL,&phase,&rate,GH_STATIC_BINARY32_REFERENCE,&pc));
 C(weapon->view.bytes[0x664]&&!weapon->view.bytes[0x2f4]&&!weapon->view.bytes[0x2f5]);
 const gh_game_mt random=e->b.init->random;const gh_actor_motion good=enemy->motion.motion;
 const gh_object_view resource=e->resource;const uint32_t identity=read_word(raw+0x564);
 gh_collision_scroll_mutation scroll={0};
 for(unsigned bad=0;bad<9;bad++){
  enemy->motion.motion=good;e->resource=resource;word_at(raw+0x564,identity);raw[0x17c3]=0;
  if(bad==0)enemy->motion.motion.original_call.complete=0;
  if(bad==1)enemy->motion.motion.original_call.blend_frames=2;
  if(bad==2)enemy->motion.motion.sequence_offset+=4;
  if(bad==3)e->resource.source.generation++;
  if(bad==4)word_at(raw+0x564,0x200);
  if(bad==5)raw[0x17c3]=1;
  if(bad==6)enemy->motion.motion.b.resource_bytes--;
  if(bad==7)enemy->motion.motion.original_call.release_previous=0;
  if(bad==8)enemy->motion.motion.b.model=NULL;
  C(gh_enemy_timers_pickup_room_weapon_0026ab20(&enemy->timers,e,&factory,weapon->handle,&actors,&scroll)&&
    !enemy->timers.room_weapon_handle&&!enemy->timers.room_weapon_stage&&!state->common.model.external_owner&&
    !e->initialize.model.model.external_borrowers&&!memcmp(&random,&e->b.init->random,sizeof(random)));
 }
 enemy->motion.motion=good;e->resource=resource;word_at(raw+0x564,identity);raw[0x17c3]=0;
 actors.actors_ready=0;
 C(gh_enemy_timers_pickup_room_weapon_0026ab20(&enemy->timers,e,&factory,weapon->handle,&actors,&scroll)&&
   enemy->timers.frontier==0x1331b8&&enemy->timers.room_weapon_stage==4&&
   state->common.model.external_owner==weapon&&e->initialize.model.model.external_borrowers==1);
 e->resource.source.generation++;
 C(gh_enemy_timers_pickup_room_weapon_0026ab20(&enemy->timers,e,&factory,weapon->handle,&actors,&scroll)&&
   enemy->timers.frontier==0x26ab20&&enemy->timers.room_weapon_stage==4&&
   state->common.model.external_owner==weapon&&e->initialize.model.model.external_borrowers==1);
 e->resource=resource;
 uint8_t xyz[12];memcpy(xyz,weapon->view.bytes+0x610,12);actors.actors_ready=1;
 C(!gh_enemy_timers_pickup_room_weapon_0026ab20(&enemy->timers,e,&factory,weapon->handle,&actors,&scroll)&&
   gh_enemy_timers_room_weapon(&enemy->timers)==weapon&&enemy->timers.room_weapon_stage==5&&
   state->common.model.external_parent==&e->initialize.model.model&&state->common.model.external_parent_index==16&&
   !memcmp(xyz,weapon->view.bytes+0x610,12)&&!memcmp(&random,&e->b.init->random,sizeof(random)));
 C(!gh_enemy_timers_pickup_room_weapon_0026ab20(&enemy->timers,e,&factory,weapon->handle,&actors,&scroll)&&
   e->initialize.model.model.external_borrowers==1&&!memcmp(&random,&e->b.init->random,sizeof(random)));
 /* Actual pickup has completed: exercise the original shared Move tail,
  * preserving both registered objects and the same live parent C1. */
 const gh_object_move_request follow_request={.handle=weapon->handle,.original_entry=0x1c9860,.actor=weapon->view};
 const gh_actor_motion follow_motion=enemy->motion.motion;
 const gh_enemy_request follow_owner=e->request;const uint32_t follow_mode=read_word(raw+0x16c4);
 uint8_t before_follow[12];memcpy(before_follow,weapon->view.alias_f0,12);
 for(unsigned bad=0;bad<13;bad++){
  enemy->motion.motion=follow_motion;e->resource=resource;e->request=follow_owner;e->published=1;
  word_at(raw+0x16c4,follow_mode);word_at(raw+0x564,identity);
  if(bad==0)e->resource.source.generation++;
  if(bad==1)e->published=0;
  if(bad==2)enemy->motion.motion.b.resource_bytes--;
  if(bad==3)enemy->motion.motion.bound=0;
  if(bad==4)enemy->motion.motion.complete=0;
  if(bad==5)enemy->motion.motion.sequence_valid=0;
  if(bad==6)enemy->motion.motion.original_call.complete=0;
  if(bad==7)word_at(raw+0x16c4,7);
  if(bad==8)word_at(raw+0x564,0x228);
  if(bad==9)enemy->motion.motion.original_call.resource=NULL;
  if(bad==10)enemy->motion.motion.original_call.candidate_offset+=4;
  if(bad==11)enemy->motion.motion.original_call.start_frame_bits=0x3f800000;
  if(bad==12)enemy->motion.motion.original_call.model=NULL;
  gh_om_frame_state follow={.phase=6};
  C(gh_om_frame_move(&follow,&factory,&follow_request,work,GH_STATIC_BINARY32_REFERENCE,&pc)&&pc==0x1cf3a8&&
    follow.phase==6&&!memcmp(before_follow,weapon->view.alias_f0,12)&&!memcmp(&random,&e->b.init->random,sizeof(random)));
 }
 enemy->motion.motion=follow_motion;e->resource=resource;e->request=follow_owner;e->published=1;
 word_at(raw+0x16c4,follow_mode);word_at(raw+0x564,identity);
 gh_actor_part *hand=&e->initialize.model.model.parts[16];uint8_t hand_matrix[64];memcpy(hand_matrix,hand->bytes+0x80,64);
 memset(hand->bytes+0x80,0,64);for(unsigned i=0;i<4;i++)memcpy(hand->bytes+0x80+i*20,&(float){1},4);
 const float hand_position[]={10,20,30};memcpy(hand->bytes+0xb0,hand_position,12);
 gh_om_frame_state follow={.phase=6};
 C(!gh_om_frame_move(&follow,&factory,&follow_request,work,GH_STATIC_BINARY32_REFERENCE,&pc)&&!pc&&follow.complete&&
   !memcmp(weapon->view.bytes+0x490,weapon->view.alias_f0,12)&&
   state->common.model.external_owner==weapon&&state->common.model.external_parent==&e->initialize.model.model&&
   e->initialize.model.model.external_borrowers==1&&!memcmp(&random,&e->b.init->random,sizeof(random)));
 float followed[3];memcpy(followed,weapon->view.alias_f0,12);
 C(fabsf(followed[0]-10.3f)<.00001f&&fabsf(followed[1]-19.93f)<.00001f&&fabsf(followed[2]-30.6f)<.00001f);
 uint8_t completed_position[12];memcpy(completed_position,weapon->view.alias_f0,12);
 C(!gh_om_frame_move(&follow,&factory,&follow_request,work,GH_STATIC_BINARY32_REFERENCE,&pc)&&
   !memcmp(completed_position,weapon->view.alias_f0,12)&&!memcmp(&random,&e->b.init->random,sizeof(random)));
 /* 26E588 has just selected return-home. Keep the current C1 for the
  * attachment on this frame, then check 219360's override on the next. */
 word_at(raw+0x16c4,6);word_at(raw+0x2f4,0x1300);
 for(unsigned bad=0;bad<4;bad++){
  weapon->resource.source.generation+=bad==0;
  raw[0x17c3]=(bad==1);word_at(raw+0x6ec,bad==2);
  enemy->motion.motion.original_call.candidate_offset+=bad==3;
  gh_om_frame_state rejected={.phase=6};
  C(gh_om_frame_move(&rejected,&factory,&follow_request,work,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    pc==0x1cf3a8&&rejected.phase==6&&!memcmp(completed_position,weapon->view.alias_f0,12));
  enemy->motion.motion=follow_motion;weapon->resource.source.generation-=bad==0;
  raw[0x17c3]=0;word_at(raw+0x6ec,0);
 }
 gh_om_frame_state returning={.phase=6};
 C(!gh_om_frame_move(&returning,&factory,&follow_request,work,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    !pc&&returning.complete&&!memcmp(completed_position,weapon->view.alias_f0,12));
 uint8_t target_bytes[0x640]={0};
 const gh_title_player_view target={.bytes=target_bytes,.size=sizeof(target_bytes),.alias_f0=target_bytes+0xf0};
 gh_enemy202_move home={.stage=8,.pending_ai_pc=0x218c48};
 enemy->b.canonical_rate=NULL;
 C(gh_enemy202_move_00208be0(&home,enemy,&target,elf,elf_bytes)&&home.frontier==0x157c18&&
   home.substate67_motion.complete&&home.substate67_motion.motion_offset==read_word(resource.bytes+0x4b8)&&
   home.substate67_motion.candidate_offset==read_word(resource.bytes+0x4bc)&&
   home.substate67_motion.blend_frames==10&&home.substate67_motion.release_previous&&
   gh_enemy_timers_room_weapon(&enemy->timers)==weapon&&!memcmp(&random,&e->b.init->random,sizeof(random)));
 gh_om_frame_state moved={.phase=6};
 C(!gh_om_frame_move(&moved,&factory,&follow_request,work,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    !pc&&moved.complete&&e->initialize.model.model.external_borrowers==1);
 puts("PASS registered EM27 home turn retains its OM363 across 219360 4B8/4BC and rejects stale source, hand, slot and sequence");
 exchanged_home_idle(enemy,weapon,elf,elf_bytes);
 memcpy(hand->bytes+0x80,hand_matrix,64);
 puts("PASS exchanged227 immediately-after-real-pickup original1CF3A8 Move tail and149EB8: real borrowed parent/position, completed retry, thirteen live-binding rejects, zeroMT");
 C(!gh_enemy_timers_release_room_weapon(&enemy->timers)&&!e->initialize.model.model.external_borrowers&&
   !state->common.model.external_owner&&!gh_om_factory_release(&factory));
 C(!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic));
 C(!gh_hitarea_shapes_abort(e->b.init,&pc)&&!gh_game_object_pool_release_001fdfa8(e->b.init,&pc));
 int freed;C(!gh_collision_pairs_free_002a7280(&pairs,&freed)&&freed&&!gh_collision_pairs_release(&pairs));
 gh_game_objects_destroy(objects);free(weapon_data);free(room_data);
 puts("PASS exchanged227 original488 C1 ->real OM363 runtime Init/grounded ->26AB20 part16, late-scroll retry/once/retirement, nine source/C1 rejects without MT");
}
static void registered_exchanged_pickup_rows(const uint8_t *elf,size_t elf_bytes,
 const uint8_t *resource,size_t resource_bytes,const gh_bundle *room,gh_disc *disc)
{
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(32*1024*1024,&heap));
 C(!gh_game_room_pools_initialize_002a5d80(&pools,room,heap));
 gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));gh_game_init_state *init=calloc(1,sizeof(*init));C(enemy&&init);
 gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));
 gh_stage_slots global_slots={0},room_slots={0};gh_game_objects *global,*objects;
 C(!gh_game_objects_create(&global_slots,0,&global)&&!gh_game_objects_create(&room_slots,1,&objects)&&
   !gh_stage_slots_reset(&global_slots,heap)&&!gh_stage_slots_reset(&room_slots,heap));
 int added;C(!gh_game_objects_add_pinned_001fece0(objects,0x202,resource,resource_bytes,&added)&&added&&
   !gh_game_objects_set_file_extent(objects,0x202,resource,resource_bytes));
 gh_boot_work work={.room=0x102};uint32_t fog=0;uint8_t save[GH_CORE_SAVE_BYTES]={0},scenario=0,serial=0;
 const gh_enemy_request request={.object_kind=0x202,.dependency_kind=0x200,.dependency_flags=1,.entry_number=4};
 const gh_enemy_entry_bindings factory={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,
   .work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save={save,sizeof(save)},
   .scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE};
 word_at((uint8_t *)&work+0x5e4,0x20000000);int original=0;
 C(gh_enemy_entry_002905d0(&enemy->entry,&factory,&request,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&
   enemy->entry.frontier==0x28ebf0&&enemy->entry.published);
 word_at((uint8_t *)&work+0x5e4,0);enemy->stage=13;enemy->b.entry=enemy->entry.b;
 gh_actor_model *model=&enemy->entry.initialize.model.model;uint8_t *raw=model->root.bytes;
 C(read_word(raw+0x564)==0x227&&enemy->entry.initialize.model.occurrence==0&&
   gh_enemy_entry_model_has_registered_resource(model));
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 uint8_t player_raw[0x640]={0};
 const gh_title_player_view player={.bytes=player_raw,.size=sizeof(player_raw),.alias_f0=player_raw+0xf0};
 uint8_t baseline[GH_EM202_BYTES];memcpy(baseline,raw,sizeof(baseline));
 const gh_object_view original_resource=enemy->entry.resource;const gh_model_view md=model->script;
 for(unsigned trial=0;trial<19;trial++){
  memcpy(raw,baseline,sizeof(baseline));enemy->entry.request=request;enemy->entry.resource=original_resource;
  model->native_identity=model;model->script=md;init->enemy_actors[enemy->entry.slot]=&enemy->entry.object;
  work.room=trial==1?0x100:0x102;
  word_at(raw+0x2f4,0x1300);word_at(raw+0x548,0x01420142);word_at(raw+0x16c4,8);
  word_at(raw+0x570,7);word_at(raw+0x574,2);word_at(raw+0x6ec,0);
  landing_release_probe release={.actor=&model->root,.reject=1};
  gh_actor_motion_bindings binding={.model=model,.work=&work,.resource=resource,
    .resource_bytes=resource_bytes,.ik_globals=&ik,.effect=landing_release,.context=&release};
  enemy->motion.motion=(gh_actor_motion){.b=binding,.bound=1,.complete=1};enemy->b.canonical_rate=NULL;
  switch(trial){
   case 2:enemy->entry.request.dependency_flags=3;break;
   case 3:model->native_identity=NULL;break;
   case 4:enemy->entry.resource.source.generation++;break;
   case 5:enemy->entry.request.entry_number++;break;
   case 6:enemy->entry.resource.file_extent_known=0;break;
   case 7:enemy->motion.motion.b.resource_bytes--;break;
   case 8:word_at(raw+0x6ec,1);break;
   case 9:raw[0x2f7]=1;break;
   case 10:raw[0x2f6]=2;break;
   case 11:enemy->entry.request.object_kind=0x203;break;
   case 12:word_at(raw+0x16c4,3);break;
   case 13:enemy->entry.resource.kind=0x203;break;
   case 14:init->enemy_actors[enemy->entry.slot]=NULL;break;
   case 15:model->script.bytes++;break;
   case 16:word_at(raw+0x1644,1);break;
   case 17:raw[0x2f6]=1;break;
   case 18:word_at(raw+0x564,0x200);break;
  }
  gh_game_mt_seed_0030f2b0(&init->random,91);const gh_game_mt random=init->random;
  gh_enemy202_move move={.stage=8,.pending_ai_pc=0x218c48};
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes));
  gh_actor_motion_call *call=&move.substate67_motion;
  if(trial>=2){
   C(move.frontier==0x218c48&&!call->active&&!release.attempts);
  }else{
   C(move.frontier==0x306200&&call->active&&call->pending&&call->release_previous&&
     call->motion_offset==read_word(resource+0xc0)&&call->candidate_offset==read_word(resource+0xc8)&&
     call->blend_frames==10&&!call->start_frame_bits&&!call->flags&&release.attempts==1);
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&
     move.frontier==0x306200&&release.attempts==2&&!release.accepted);
   release.reject=0;
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&
     move.frontier==0x157c18&&call->complete&&release.accepted==1);
   const unsigned attempts=release.attempts;
   word_at(raw+0x2f4,0x01000800);
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&
     move.frontier==0x157c18&&release.attempts==attempts);
   /* A new component frame must retain the authenticated C0/C8 C1 too. */
   word_at(raw+0x2f4,0x00011300);
   gh_enemy202_move fresh={.stage=8,.pending_ai_pc=0x218c48};
   C(gh_enemy202_move_00208be0(&fresh,enemy,&player,elf,elf_bytes)&&
     fresh.frontier==0x157c18&&!fresh.substate67_motion.active&&release.attempts==attempts);
   /* Expired timer wins even when already at the destination: call the
    * original chooser, rather than manufacture a pickup animation. */
   uint8_t before_expiry[GH_EM202_BYTES];memcpy(before_expiry,raw,sizeof(before_expiry));
   word_at(raw+0x2f4,0x00011300);word_at(raw+0x16c0,0);raw[0x1864]=0;
   memcpy(raw+0x16b0,model->root.alias_f0,12);
   gh_enemy202_move expired=move;expired.substate67_stage=99;
   (void)gh_enemy202_move_00208be0(&expired,enemy,&player,elf,elf_bytes);
   C(expired.frontier!=0x2705d8&&read_word(raw+0x2f4)!=0x7300&&
     !read_word(raw+0x16c0)&&release.attempts==attempts&&!memcmp(&random,&init->random,sizeof(random)));
   memcpy(raw,before_expiry,sizeof(before_expiry));
   /* Resume the committed original call; only the branch inputs change.
    * This isolates arrival from the absent enclosing body/terrain services. */
   word_at(raw+0x2f4,0x00011300);memcpy(raw+0x16b0,model->root.alias_f0,12);
   word_at(raw+0x16c0,0x43960000);const float rate=1;enemy->b.canonical_rate=&rate;
   (void)gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
   C(read_word(raw+0x2f4)==0x7300&&release.attempts==attempts&&
     enemy->motion.motion.original_call.complete&&!enemy->motion.motion.step_stage);
   /* Same authenticated MD0 reaches the original pickup clip. */
   enemy->b.canonical_rate=NULL;move=(gh_enemy202_move){.stage=8,.pending_ai_pc=0x23f970};
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.frontier==0x157c18&&
     move.substate67_motion.complete&&move.substate67_motion.motion_offset==read_word(resource+0x488)&&
     move.substate67_motion.candidate_offset==read_word(resource+0x48c)&&
     move.substate67_motion.blend_frames==3&&move.substate67_motion.release_previous&&raw[0x2f6]==1);
   const gh_actor_motion issued=enemy->motion.motion;
   enemy->motion.motion.original_call.complete=0;
   gh_enemy202_move bad_pickup={.stage=8,.pending_ai_pc=0x23f970};
   C(gh_enemy202_move_00208be0(&bad_pickup,enemy,&player,elf,elf_bytes)&&
     bad_pickup.frontier==0x23f970&&!bad_pickup.substate67_motion.active);
   enemy->motion.motion=issued;
   gh_enemy202_move resume_pickup={.stage=8,.pending_ai_pc=0x23f970};
   C(gh_enemy202_move_00208be0(&resume_pickup,enemy,&player,elf,elf_bytes)&&
     resume_pickup.frontier==0x157c18&&!resume_pickup.substate67_motion.active);
   if(!trial)exchanged_pickup_attach(disc,enemy,elf,elf_bytes);
  }
  C(!memcmp(&random,&init->random,sizeof(random))&&read_word(raw+0x548)==0x01420142);
 }
 init->enemy_actors[enemy->entry.slot]=&enemy->entry.object;model->native_identity=model;model->script=md;
 enemy->entry.request=request;enemy->entry.resource=original_resource;
 C(!gh_enemy_entry_abort_prefix(&enemy->entry));
 gh_game_objects_destroy(objects);gh_game_objects_destroy(global);free(enemy);free(init);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 puts("PASS real TXE0 exchanged227 mode8 C0/C8 ->arrival7300 ->488/48C, two rooms, release/sample/turn/new-frame retries, seventeen source/owner rejects and zeroHP/MT changes");
}
