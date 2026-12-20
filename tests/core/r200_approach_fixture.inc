#include "scene_at_units.h"
#include "game_scene_at_jump.h"
#include "game_camera.h"
/* Same real EntryEm/MD1 owners as production; authored frame-boundary
 * inputs, not snapshot injection or a fabricated C1 completion. */
typedef struct {const gh_effect_release_bindings *storage;unsigned block,attempts,accepted;} r200_approach_release;
static gh_actor_motion_status r200_approach_end(void *ctx,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *pc)
{
 r200_approach_release *r=ctx;
 if(!kind&&r->block){--r->block;++r->attempts;*pc=0x306200;return GH_ACTOR_MOTION_UNSUPPORTED;}
 gh_actor_motion_status status=release_weapon_effect((void *)r->storage,actor,kind,mode,pc);
 if(!status)r->accepted++;
 return status;
}
typedef struct {gh_actor_model *model;unsigned count;} r200_approach_cues;
static gh_actor_motion_status r200_approach_sound(void *ctx,const gh_motion_sound_request *q,
 uint32_t *h,uint32_t *pc)
{
 r200_approach_cues *r=ctx;const gh_actor_motion *m=r->model->motion_owner;
 C(q->model==r->model&&q->actor==&r->model->root&&
   q->sequence_owner==m&&!q->bank&&q->program==(q->sequence_surface==2?0xac:q->sequence_surface==3?0xb9:
    q->sequence_surface==4?0xb6:q->sequence_surface==6?0xb0:0xaa)&&
   q->sequence_record[2]==0xaa&&!q->sequence_record[3]&&!q->sequence_record[8]&&
   m->motion.offset==word(m->b.resource+0xc0)&&m->sequence_offset==word(m->b.resource+0xc4));
 r->count++;*h=0;*pc=0;return GH_ACTOR_MOTION_OK;
}
static void verify_r200_approach(gh_enemy_actor *enemy,const gh_bundle *room,const uint8_t *elf,
 size_t en,const gh_effect_release_bindings *storage)
{
 gh_enemy_entry *e=&enemy->entry;gh_game_init_state *init=e->b.init;gh_boot_work *work=e->b.work;
 gh_actor_model *model=&e->initialize.model.model;gh_actor_motion *m=&enemy->motion.motion;
 uint8_t *p=e->object.view.bytes;const uint8_t *data=e->resource.bytes;uint32_t pc=0;
 C(enemy->final.complete&&gh_enemy_entry_model_has_registered_resource(model)&&
   gh_actor_motion_r200_em01_approach_owner(&m->b)&&e->initialize.model.occurrence==1&&
   word(data+0x98)==0x18abc0&&word(data+0xc0)==0x194b40&&word(data+0xc4)==0x196080);
 uint8_t *saved=malloc(e->object.view.size);C(saved);memcpy(saved,p,e->object.view.size);
 const gh_actor_motion initial=*m;const gh_game_mt random=init->random;
 const uint32_t work_flags=word((uint8_t *)work+0x5e4),clock=word((uint8_t *)work+0x210);
 gh_scene_at_manager at={0};C(!gh_scene_at_initialize_units_002c0f90(&at,room,e->b.room_heap,0x200,1));
 gh_game_pl_camera camera={0};const gh_game_camera identity=init->camera;gh_game_camera *old_camera=init->active_camera;
 C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;memcpy(camera.fields+0x210,(float[]){0,5,5,1},16);
 memcpy(camera.fields+0x200,(float[]){0,1,0,1},16);
 uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;
 C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));put(raw+0x548,0x00640064);
 gh_object_opacity_environment opacity={init,&camera,&player,1};
 const gh_effect_create_bindings fx={.storage=*storage,.work=work,.random=&init->random,.model=model};
 for(unsigned mirror=0;mirror<2;mirror++){
  memcpy(p,saved,e->object.view.size);*m=initial;model->motion_owner=m;
  put(p+0x2f4,0x600);p[0x17c3]=(uint8_t)mirror;
  put(p+0x16d0,0x24000002);put(p+0x16d4,0);put(p+0x16c0,0);put(p+0x1734,0);
  put(p+0x770,0);put(p+0x17cc,0);put(p+0x16dc,0);put(p+0x16ec,0);p[0x1864]=0;
  put(p+0x5a8,0x3f800000);put(p+0x444,0x3f800000);put(p+0x3a8,0x3f800000);p[0x420]&=~1u;
  float origin[3],target[3];memcpy(origin,e->object.view.alias_f0,12);memcpy(target,origin,12);target[2]+=16;
  memcpy(player.alias_f0,target,12);memcpy(p+0x16a0,target,12);memcpy(p+0x1690,target,12);
  memcpy(p+0x490,origin,12);put(p+0x618,0x43800000);put(p+0x104,0);
  put((uint8_t *)work+0x5e4,0);put((uint8_t *)work+0x55c,0x3f800000);
  const uint32_t hp=word(p+0x548),ledger=word(p+0x17ac);const unsigned stamp=e->request.entry_number;
  r200_approach_release release={.storage=storage,.block=2};r200_approach_cues cues={.model=model};
  m->b.effect=r200_approach_end;m->b.context=&release;m->b.sound=r200_approach_sound;m->b.sound_context=&cues;
  /* Both native call flags use exactly C0/C4, start0/mix10. */
  C(gh_actor_motion_parameters_supported(&m->b,word(data+0xc0),word(data+0xc4),0,10,2*mirror));
  C(!gh_actor_motion_parameters_supported(&m->b,word(data+0xc0),word(data+0xc8),0,10,2*mirror)&&
    !gh_actor_motion_parameters_supported(&m->b,word(data+0xb8),word(data+0xbc),0,10,2*mirror)&&
    !gh_actor_motion_parameters_supported(&m->b,word(data+0xc0),word(data+0xc4),0,9,2*mirror)&&
    !gh_actor_motion_parameters_supported(&m->b,word(data+0xc0),word(data+0xc4),1,10,2*mirror));
  gh_game_mt_seed_0030f2b0(&init->random,19);const gh_game_mt before=init->random;
  for(unsigned bad=0;bad<8;bad++){
   gh_enemy202_move denied={.stage=10,.pending_ai_pc=0x213710};
   const uint32_t d=word(p+0x564),placement=word(p+0x640),f=enemy->timers.room_weapon_handle;
   if(bad==0)++e->resource.source.generation;
   if(bad==1)enemy->timers.room_weapon_handle=0x1234;
   if(bad==2)put(p+0x6ec,1);
   if(bad==3)put(p+0x564,0x228);
   if(bad==4)put(p+0x640,placement^1u);
   if(bad==5)e->initialize.model.occurrence=0;
   if(bad==6)m->b.resource_bytes--;
   if(bad==7)put(p+0x2f4,0x1000600);
   for(unsigned retry=0;retry<2;retry++)C(gh_enemy202_move_00208be0(&denied,enemy,&player,elf,en)&&
     denied.frontier==0x213710&&word(p+0x548)==hp&&!memcmp(&before,&init->random,sizeof(before)));
   if(bad==0)--e->resource.source.generation;
   if(bad==1)enemy->timers.room_weapon_handle=f;
   if(bad==2)put(p+0x6ec,0);
   if(bad==3)put(p+0x564,d);
   if(bad==4)put(p+0x640,placement);
   if(bad==5)e->initialize.model.occurrence=1;
   if(bad==6)m->b.resource_bytes++;
   if(bad==7)put(p+0x2f4,0x600);
  }
  p[0x570]=p[0x571]=0;put(p+0x574,2);
  put((uint8_t *)work+0x210,word(p+0x17d0)); /* Exercise the real staggered AT/door suffix. */
  gh_enemy202_move first={.stage=10,.pending_ai_pc=0x213710,.impact_bindings=fx};
  C(!gh_enemy202_move_bind_opacity(&first,&opacity)&&!gh_enemy202_move_bind_scene_jump(&first,&at,room));
  for(unsigned retry=0;retry<2;retry++)C(gh_enemy202_move_00208be0(&first,enemy,&player,elf,en)&&
    first.frontier==0x306200&&first.substate67_motion.release_previous&&
    first.substate67_motion.motion_offset==word(data+0xc0)&&first.substate67_motion.candidate_offset==word(data+0xc4)&&
    !memcmp(&before,&init->random,sizeof(before)));
  first.substate67_motion.release_previous=0;
  C(gh_enemy202_move_00208be0(&first,enemy,&player,elf,en)&&first.frontier==0x213710&&
    !memcmp(&before,&init->random,sizeof(before)));
  first.substate67_motion.release_previous=1;
  gh_game_mt expected=before;uint32_t draw;C(!gh_game_mt_next_0030f348(&expected,&draw));
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&first,enemy,&player,elf,en);
  if(status)fprintf(stderr,"R200 approach stamp%u mirror%u pc%X sub%u state%X\n",stamp,mirror,first.frontier,first.substate67_stage,word(p+0x2f4));
  C(!status&&first.original_returned&&word(p+0x2f4)==0x10600&&word(p+0x5f0)==89&&
    word(p+0x5f4)==120+draw%60&&word(p+0x548)==hp&&word(p+0x17ac)==ledger&&
    !memcmp(&expected,&init->random,sizeof(expected))&&m->original_call.complete&&m->original_call.release_previous&&
    m->original_call.blend_frames==10&&m->original_call.flags==2*mirror&&
    m->motion.offset==word(data+0xc0)&&m->sequence_offset==word(data+0xc4));
  const uint64_t after=hash(p,e->object.view.size);
  C(!gh_enemy202_move_00208be0(&first,enemy,&player,elf,en)&&hash(p,e->object.view.size)==after&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  const gh_actor_motion bound=*m;
  for(unsigned bad=0;bad<4;bad++){
   *m=bound;model->motion_owner=m;gh_enemy202_move denied={.stage=10,.pending_ai_pc=0x213710};
   if(bad==0)m->original_call.release_previous=0;
   if(bad==1)m->original_call.blend_frames=9;
   if(bad==2)m->sequence_offset=word(data+0xc8);
   if(bad==3)m->original_call.model=NULL;
   C(gh_enemy202_move_00208be0(&denied,enemy,&player,elf,en)&&denied.frontier==0x213710&&
     !memcmp(&expected,&init->random,sizeof(expected))&&word(p+0x548)==hp);
  }
  *m=bound;model->motion_owner=m;
  memcpy(p+0x490,e->object.view.alias_f0,12);
  memcpy(target,e->object.view.alias_f0,12);target[2]+=8;
  memcpy(player.alias_f0,target,12);memcpy(p+0x16a0,target,12);memcpy(p+0x1690,target,12);
  put(p+0x618,0x42800000); /* Original common near bands, outside the walk exit threshold. */
  gh_enemy202_move second={.stage=10,.pending_ai_pc=0x213710,.impact_bindings=fx};
  C(!gh_enemy202_move_bind_opacity(&second,&opacity)&&!gh_enemy202_move_bind_scene_jump(&second,&at,room));
  C(!gh_enemy202_move_00208be0(&second,enemy,&player,elf,en)&&second.original_returned&&
    word(p+0x2f4)==0x10600&&word(p+0x5f0)==88&&!memcmp(&expected,&init->random,sizeof(expected)));
  /* Independently traverse one full authored looping C0 SEQ cycle on
   * this real issued C1. Four original COREAA requests, no Take/AI/RNG. */
  for(unsigned frame=0;frame<36;frame++){int ended;C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc));}
  C(cues.count==4&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 memcpy(p,saved,e->object.view.size);*m=initial;model->motion_owner=m;init->random=random;
 init->camera=identity;init->active_camera=old_camera;
 put((uint8_t *)work+0x5e4,work_flags);put((uint8_t *)work+0x210,clock);
 C(!gh_scene_at_units_release(&at));free(saved);
 printf("PASS R200 real EMS%u201 MD1 C0/C4 start0/mix10/C1 bothmirrors, 1MT once, phase1 continuation/AT/door tail,12negative/refusal pairs,4authoredCOREAA\n",e->request.entry_number);
}
