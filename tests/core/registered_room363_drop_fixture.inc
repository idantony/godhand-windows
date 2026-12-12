#include "game_om382.h"
#include "game_ray_query.h"
/* Instrument the two existing platform calls. The separate integration
 * replay checks the real voices and emitted EST with the room resources. */
typedef struct {
 gh_om382_state *state;
 unsigned sounds,effects;
} room363_feedback;
static gh_actor_motion_status room363_sound(void *context,const gh_motion_sound_request *request,
 uint32_t *handle,uint32_t *pc)
{
 room363_feedback *c=context;
 if(request!=&c->state->landing_sound||request->actor!=&c->state->common.object->view||
    request->model!=&c->state->common.model||request->bank||request->program!=0x11e||
    word(request->actor->bytes+0x2f4)!=0x10000||word(request->actor->bytes+0x630)||
    request->actor->bytes[0x531]!=2||c->effects)return GH_ACTOR_MOTION_ARGUMENT;
 if(++c->sounds==1){*pc=0x2cba48;return GH_ACTOR_MOTION_BUSY;}
 *pc=0;*handle=1;
 return GH_ACTOR_MOTION_OK;
}
static gh_object_step_status room363_effect(void *context,gh_effect_create_call *call,
 const gh_actor_model *model,uint32_t *pc)
{
 room363_feedback *c=context;
 if(call!=&c->state->landing_effect||call->identity!=call||!call->active||
    call->request.actor!=&c->state->common.object->view||model!=&c->state->common.model||
    call->request.bank||call->request.index!=0x2d||call->request.mode!=-1||call->request.selector!=-1||
    word(call->request.actor->bytes+0x2f4)!=0x10000||c->sounds!=2)return GH_OBJSTEP_ARGUMENT;
 if(++c->effects==1){*pc=0x306528;return GH_OBJSTEP_UNSUPPORTED;}
 *pc=0;call->complete=1;
 return GH_OBJSTEP_OK;
}
static int check_registered_room363_drop(const gh_enemy_actor_bindings *bindings,
 gh_game_title_player *player,const gh_hitarea_object give[5],gh_hitarea_frame *ledger,
 const gh_hitarea_frame_bindings *lb,const uint8_t *elf,size_t elf_size,gh_disc *disc)
{
 (void)ledger;(void)lb;
 gh_enemy_actor_bindings b=*bindings;gh_game_init_state *init=b.entry.init;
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
  if(spawn&&request.entry_number==3)break;
 }
 CHECK(row<64&&request.object_kind==0x202&&request.dependency_kind==0x200&&!request.dependency_flags);
 gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));CHECK(enemy);gh_game_title_player *original=NULL;
 gh_actor_motion_status status=gh_enemy_actor_enter_002905d0(enemy,&b,&request,0,0,&original);
 if(status)fprintf(stderr,"EM00 room363 Give12 factory status%u pc%08X stage%u row%u flags%08X depflags%X\n",status,enemy->frontier,enemy->stage,row,request.flags,request.dependency_flags);
 CHECK(!status&&original==&enemy->entry.object&&enemy->entry.published&&enemy->hitareas.created[0]&&
  enemy->entry.initialize.model.occurrence==0&&word(enemy->entry.object.view.bytes+0x564)==0x200&&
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
 CHECK(!gh_enemy_timers_pickup_room_weapon_0026ab20(&enemy->timers,&enemy->entry,&factory,weapon->handle,&room_actors,&scroll)&&
  gh_enemy_timers_room_weapon(&enemy->timers)==weapon&&!gh_enemy_timers_held_weapon(&enemy->timers));

 gh_actor_model *model=&weapon->initialization->model,*parent=&enemy->entry.initialize.model.model;
 uint8_t *p=weapon->view.bytes;const gh_game_mt before_mt=init->random;
 const uint32_t handle=enemy->timers.room_weapon_handle;const uint32_t generation=weapon->resource.source.generation;
 const uint32_t parent_borrows=parent->external_borrowers;CHECK(parent_borrows&&model->external_owner==weapon);
 for(unsigned test=0;test<8;test++){
  const uint8_t ready=room_actors.actors_ready;const void *owner=model->external_owner;
  if(test==0)enemy->timers.room_weapon_stage=4;
  if(test==1)enemy->timers.room_weapon_handle++;
  if(test==2)weapon->resource.source.generation++;
  if(test==3)model->external_owner=NULL;
  if(test==4)enemy->entry.published=0;
  if(test==5)memcpy(enemy->entry.object.view.bytes+0x564,&(uint32_t){0x201},4);
  if(test==6)model->external_child_handle++;
  uint8_t original_bytes[GH_ENEMY_WEAPON_363_BYTES];memcpy(original_bytes,p,sizeof(original_bytes));
  CHECK(gh_enemy_timers_drop_room_weapon_0026b1e8(&enemy->timers,&enemy->entry,test==7?NULL:&room_actors,&scroll,&pc)&&
   !enemy->timers.room_weapon_drop_stage&&!memcmp(original_bytes,p,sizeof(original_bytes))&&!memcmp(&before_mt,&init->random,sizeof(before_mt)));
  room_actors.actors_ready=ready;model->external_owner=owner;enemy->entry.published=1;
  enemy->timers.room_weapon_stage=5;enemy->timers.room_weapon_handle=handle;weapon->resource.source.generation=generation;
  memcpy(enemy->entry.object.view.bytes+0x564,&(uint32_t){0x200},4);
  if(test==6)model->external_child_handle--;
 }
 /* Obtain an actual floor hit, then place child0 just below it so the
  * original short vertical drop ray exercises its hitY+.1 correction. */
 float position[3],ground[4];memcpy(position,enemy->entry.object.view.alias_f0,12);
 gh_scene_ray_request floor={.mask=7,.flags=0x534,.hit_position=ground,.segmented=1};
 memcpy(floor.from,position,12);memcpy(floor.to,position,12);floor.from[1]+=10;floor.to[1]-=10;int hit=0;
 CHECK(!gh_scene_ray_query_00131e10(&room_actors,&floor,&hit,&pc)&&hit);
 const float below=ground[1]-.2f;memcpy(model->parts[0].alias_f0+4,&below,4);
 room_actors.actors_ready=0;const uint32_t queries=room_actors.ray.native_queries;
 CHECK(gh_enemy_timers_drop_room_weapon_0026b1e8(&enemy->timers,&enemy->entry,&room_actors,&scroll,&pc)&&
  pc==0x131e10&&enemy->timers.room_weapon_drop_stage==1&&model->external_owner==weapon&&parent->external_borrowers==parent_borrows);
 CHECK(gh_enemy_timers_drop_room_weapon_0026b1e8(&enemy->timers,&enemy->entry,&room_actors,&scroll,&pc)&&
  enemy->timers.room_weapon_drop_stage==1&&room_actors.ray.native_queries==queries);
 room_actors.actors_ready=1;
 const uint32_t old_blend=word(p+0x27c);memcpy(p+0x27c,&(uint32_t){0x7fc00000},4);
 CHECK(gh_enemy_timers_drop_room_weapon_0026b1e8(&enemy->timers,&enemy->entry,&room_actors,&scroll,&pc)&&
  pc==0x149eb8&&enemy->timers.room_weapon_drop_stage==3&&!model->external_owner&&parent->external_borrowers==parent_borrows-1);
 const uint32_t after_queries=room_actors.ray.native_queries;CHECK(after_queries>queries);
 const int saved_round=fegetround();CHECK(saved_round>=0&&!fesetround(FE_TOWARDZERO));
 float actual_ground;memcpy(&actual_ground,&room_actors.ray.hit_position120[1],4);
 volatile float ground_y=actual_ground,offset=.1f;volatile float expected_y=ground_y+offset;
 CHECK(!fesetround(saved_round));float expected[3]={position[0],expected_y,position[2]};
 fprintf(stderr,"ROOM363 DROP xyz%08X/%08X/%08X expected%08X/%08X/%08X floor%08X rotation%08X/%08X/%08X\n",word(p+0x490),word(p+0x494),word(p+0x498),word((uint8_t*)expected),word((uint8_t*)expected+4),word((uint8_t*)expected+8),room_actors.ray.hit_position120[1],word(model->parts[0].bytes+0x100),word(model->parts[0].bytes+0x104),word(model->parts[0].bytes+0x108));
 CHECK(!memcmp(p+0x490,expected,12)&&!memcmp(model->root.alias_f0,expected,12)&&word(p+0x24c)==0x3f800000&&
  !(word(p+0x250)&0x10)&&word(p+0x630)==0x3d851eb8&&!word(p+0x600)&&
  !word(model->parts[0].bytes+0x100)&&!word(model->parts[0].bytes+0x104)&&!word(model->parts[0].bytes+0x108));
 CHECK(gh_enemy_timers_drop_room_weapon_0026b1e8(&enemy->timers,&enemy->entry,&room_actors,&scroll,&pc)&&
  enemy->timers.room_weapon_drop_stage==3&&room_actors.ray.native_queries==after_queries);
 memcpy(p+0x27c,&old_blend,4);
 CHECK(!gh_enemy_timers_drop_room_weapon_0026b1e8(&enemy->timers,&enemy->entry,&room_actors,NULL,&pc)&&!pc&&
  !word(p+0x2f4)&&!enemy->timers.room_weapon_handle&&!enemy->timers.room_weapon_factory&&!enemy->timers.room_weapon_stage&&
  !model->external_owner&&model->parts[0].parent_is_model&&parent->external_borrowers==parent_borrows-1&&
  room_actors.ray.native_queries==after_queries&&!memcmp(&before_mt,&init->random,sizeof(before_mt)));
 CHECK(!gh_enemy_timers_drop_room_weapon_0026b1e8(&enemy->timers,&enemy->entry,&room_actors,&scroll,&pc)&&
  room_actors.ray.native_queries==after_queries&&!memcmp(&before_mt,&init->random,sizeof(before_mt)));
 /* 1C9AF0 starts at the actual drop origin. Retry the floor query,
  * sound, EST and attribute query without duplicating motion or output. */
 const int prior_mode=fegetround();CHECK(!fesetround(FE_TONEAREST));
 room363_feedback feedback={.state=weapon_state};
 runtime.context=&feedback;runtime.break_sound=room363_sound;runtime.create_effect=room363_effect;
 uint8_t *angle=model->parts[0].bytes+0x100;weapon_phase=1;rate=1;
 room_actors.actors_ready=0;
 CHECK(gh_om382_move_prefix_001c9860(weapon_state,&runtime,NULL,&weapon_phase,&rate,GH_STATIC_BINARY32_REFERENCE,&pc)&&
  pc==0x131e10&&weapon_phase==1&&!word(p+0x2f4)&&!word(angle)&&word(p+0x630)==0x3d851eb8);
 room_actors.actors_ready=1;
 for(unsigned tick=0;tick<18;tick++){
  weapon_phase=1;
  gh_object_step_status step=gh_om382_move_prefix_001c9860(weapon_state,&runtime,NULL,&weapon_phase,&rate,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(step)break;
  CHECK(weapon_phase==6&&p[0x531]==2&&word(p+0x674)==0x43e10000&&word(p+0x2f4)==0x10000&&!p[0x664]&&!p[0x665]);
  if(!tick)CHECK(word(angle)==0x3f060a92&&word(p+0x630)==0x3d54fdf3);
 }
 fprintf(stderr,"ROOM363 falling pc%08X state%08X phase%u sounds%u effects%u\n",pc,word(p+0x2f4),weapon_phase,feedback.sounds,feedback.effects);
 CHECK(pc==0x2cba48&&weapon_phase==3&&feedback.sounds==1&&!feedback.effects&&!word(p+0x630));
 const uint32_t touched=room_actors.ray.native_queries,spin=word(angle);
 CHECK(spin&&gh_om382_move_prefix_001c9860(weapon_state,&runtime,NULL,&weapon_phase,&rate,GH_STATIC_BINARY32_REFERENCE,&pc)&&
  pc==0x306528&&weapon_phase==4&&feedback.sounds==2&&feedback.effects==1&&spin==word(angle)&&touched==room_actors.ray.native_queries);
 room_actors.actors_ready=0;
 CHECK(gh_om382_move_prefix_001c9860(weapon_state,&runtime,NULL,&weapon_phase,&rate,GH_STATIC_BINARY32_REFERENCE,&pc)&&
  pc==0x131e10&&weapon_phase==5&&!word(angle)&&word(p+0x2f4)==0x20000&&feedback.sounds==2&&feedback.effects==2);
 room_actors.actors_ready=1;
 CHECK(!gh_om382_move_prefix_001c9860(weapon_state,&runtime,NULL,&weapon_phase,&rate,GH_STATIC_BINARY32_REFERENCE,&pc)&&
  !pc&&weapon_phase==6&&feedback.sounds==2&&feedback.effects==2&&touched+1==room_actors.ray.native_queries&&
  !memcmp(&before_mt,&init->random,sizeof(before_mt)));
 CHECK(!fesetround(prior_mode));
 CHECK(!gh_enemy_actor_shutdown_native(enemy)&&!gh_om_factory_release(&factory));gh_game_objects_destroy(objects);
 free(weapon_data);free(enemy);free(room_data);b.entry.work->room=old_room;
 memcpy(init->heat,heat,sizeof(heat));memcpy(init->enemies,manager,sizeof(manager));init->random=saved_rng;
 memcpy(player->view.bytes,saved_player,sizeof(saved_player));for(unsigned i=0;i<5;i++)memcpy(give[i].bytes,saved_give[i],0x50);
 puts("PASS real room363 pickup/drop original26B1E8/1CF4A8: actual floor clamp, hierarchy unlink/retry, exact coordinates/state, zeroMT and8 source/identity refusals");return 0;
}
