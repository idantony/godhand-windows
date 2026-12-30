#include "enemy_se_banks.h"
#include "game_enemy_route_graph.h"
#include "game_enemy_request.h"
#include "game_enemy_ems.h"
#include "game_enemy_other_move.h"
#include "game_effect_release.h"
#include "game_enemy_row2.h"
#include "game_enemy_move.h"
#include "game_enemy_wait_choice.h"
#include "game_actor_motion_call.h"
#include "game_actor_motion_ik.h"
#include "approach_sample_fixture.h"
#include <math.h>
#include "game_camera_envelope.h"
#include "game_world_light.h"
#include "game_ray_static.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
#define GH_R200_CHECK C
#include "test_r200_entry_fixture.h"
#undef GH_R200_CHECK
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
static uint64_t hash(const uint8_t*p,size_t n){uint64_t h=UINT64_C(14695981039346656037);for(size_t i=0;i<n;i++)h=(h^p[i])*UINT64_C(1099511628211);return h;}
static uint32_t word(const uint8_t *p)
{
 uint32_t result;memcpy(&result,p,4);return result;
}
static void put(uint8_t *p,uint32_t n){memcpy(p,&n,4);}
static float field(const uint8_t *p){float f;memcpy(&f,p,4);return f;}

static void verify_origin_edge_selection(void)
{
 const float heights[]={0,4,1,2,3,5};
 uint8_t vertices[12][32]={0},pairs[6][12]={0};
 for(uint16_t i=0;i<6;i++){
  const float a[4]={-2,heights[i],2,1},b[4]={2,heights[i],2,1};
  const uint16_t index=(uint16_t)(i*2);
  memcpy(vertices[index],a,sizeof(a));
  memcpy(vertices[index+1],b,sizeof(b));
  put(pairs[i],(uint32_t)index|((uint32_t)(index+1)<<16));
 }
 put(pairs[0]+8,0x80000000u);
 put(pairs[2]+8,0xc0000000u);
 gh_scene_nearcheck nav={
  .vertices={.bytes=&vertices[0][0],.size=sizeof(vertices)},.vertex_count=12,
  .pairs={.bytes=&pairs[0][0],.size=sizeof(pairs)},.pair_count=6
 };
 gh_game_scene_tables actors={0};
 gh_enemy_route_edge_query query={0};
 gh_enemy_route_edge edge;
 uint32_t frontier;
 const float point[]={0,0,2,1},projection[]={0,1,2,1};
 fenv_t original;
 C(!fegetenv(&original));
 C(!fesetround(FE_UPWARD));
 C(!gh_enemy_route_edge_002a8038(&query,&nav,&actors,point,&edge,&frontier)&&!frontier);
 C(edge.pair==2&&edge.vertices[0]==4&&edge.vertices[1]==5&&
   !memcmp(edge.projection,projection,sizeof(projection))&&fegetround()==FE_UPWARD);
 C(query.ray_cursor==4);
 for(unsigned i=0;i<4;++i)
  C(query.candidates[i].edge.pair>0&&query.candidates[i].edge.pair<5);
 C(gh_enemy_route_edge_002a8038(&query,&nav,&actors,projection,&edge,&frontier)==GH_ACTOR_MOTION_BUSY);
 for(unsigned i=0;i<6;++i)put(pairs[i]+8,0x80000000u);
 query=(gh_enemy_route_edge_query){0};
 C(!gh_enemy_route_edge_002a8038(&query,&nav,&actors,point,&edge,&frontier)&&
   edge.pair==UINT32_MAX&&!frontier&&fegetround()==FE_UPWARD);
 C(!fesetenv(&original));
}

/* Device-free fixture: execute the canonical resolver's original no-bank
 * branch. A real ready match would require the production attached provider. */
static gh_actor_motion_status lookup_missing_turn_sound(void *context,
    const gh_motion_sound_request *request,uint32_t *handle,uint32_t *frontier)
{
    int32_t dependency,bank;
    C(request->bank==1&&request->program==0x11&&request->actor->size>=0x568);
    memcpy(&dependency,request->actor->bytes+0x564,4);
    C(dependency==0x20a&&!gh_enemy_se_resolve_002cb418(context,dependency,&bank));
    C(bank==-1);
    *handle=0;*frontier=0;
    return GH_ACTOR_MOTION_OK;
}
static void verify_move(gh_enemy_actor *enemy,const void *elf,size_t elf_bytes,const gh_scene_nearcheck *navigation,gh_disc *disc)
{
 verify_origin_edge_selection();
 gh_boot_work *work=enemy->b.entry.work;
 gh_game_init_state *init=enemy->b.entry.init;
 gh_game_title_player player={0};
 int present;
 C(!gh_game_player_construct_00312f00(&player,enemy->b.entry.pools,work,&present)&&present);
 uint8_t *p=enemy->entry.object.view.bytes;
 const uint8_t *origin=enemy->entry.object.view.alias_f0;
 float actor_xyz[3];memcpy(actor_xyz,origin,12);
 float player_xyz[]={actor_xyz[0]+2,actor_xyz[1]+3,actor_xyz[2]};
 float prior[]={player_xyz[0]-1,player_xyz[1],player_xyz[2]};
 memcpy(player.view.alias_f0,player_xyz,12);
 memcpy(player.view.bytes+0x630,prior,12);
 put(player.view.bytes+0x104,0);
 const float world[16]={1,0,0,0,0,1,0,0,0,0,1,0,player_xyz[0],player_xyz[1],player_xyz[2],1};
 memcpy(player.view.bytes+0x80,world,sizeof(world));
 uint64_t before=hash(p,enemy->entry.object.view.size);

 gh_enemy202_move state={0};
 put((uint8_t *)work+0x5d8,0x40000000);
 C(!gh_enemy202_move_00208be0(&state,enemy,NULL,elf,elf_bytes)&&state.original_returned);
 C(hash(p,enemy->entry.object.view.size)==before);
 put((uint8_t *)work+0x5d8,0);
 state=(gh_enemy202_move){0};
 put(init->object_pool+0xacd0,2);
 C(!gh_enemy202_move_00208be0(&state,enemy,NULL,elf,elf_bytes)&&state.original_returned);
 C(hash(p,enemy->entry.object.view.size)==before&&word(init->object_pool+0xacd0)==2);
 put(init->object_pool+0xacd0,0);

 gh_hitarea_object *body=&enemy->hitareas.units[0];
 uint32_t body_flags=word(body->bytes+0x60);
 uint32_t cooldown=word(p+0x54c);
 put(body->bytes+0x60,body_flags|1);
 put(p+0x54c,0);
 state=(gh_enemy202_move){0};
 C(gh_enemy202_move_00208be0(&state,enemy,&player.view,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED);
 C(state.frontier==0x20a178&&!state.original_returned);
 put(body->bytes+0x60,body_flags);
 put(p+0x54c,cooldown);

 /* Attack-unit writes must be observed on the same real canonical object. */
 gh_hitarea_object *attack=&enemy->hitareas.units[1];
 memcpy(attack->bytes+0x46,&(uint16_t){0x2f},2);
 put(attack->bytes+0x4c,50);
 put(p+0x16dc,2);
 put(p+0x17d0,1);
 put((uint8_t*)work+0x210,1);
 uint64_t queries=enemy->b.actors->ray.native_queries;
 put(p+0x5a8,0x3f800000);
 float before_timer=field(p+0x16e4);
 gh_actor_motion_status status=gh_enemy202_move_00208be0(&state,enemy,&player.view,elf,elf_bytes);
 if(state.frontier!=0x2a7cd0)fprintf(stderr,"actual Move status%d frontier%08x stage%u\n",status,state.frontier,state.stage);
 C(status==GH_ACTOR_MOTION_UNSUPPORTED&&state.frontier==0x2a7cd0&&!state.original_returned);
 C(state.dispatch_pc==0x20f3c0&&word(p+0x16d8)==0);
 C(init->navigation_height_initialized&&init->navigation_height_bits==0x3f000000);
 C(state.visibility_done&&state.path_target_ready&&!state.visibility_hit);
 C(word(p+0x16d0)&0x200000u);
 C(fabsf(state.path_target[0]-(player_xyz[0]+1))<1e-5f);
 C(state.path_target[1]==player_xyz[1]&&fabsf(state.path_target[2]-(player_xyz[2]+1))<1e-5f);
 C(field(p+0x524)==player_xyz[1]+0.5f&&p[0x530]==1);
 C(!(word(p+0x16d4)&0x08000000u));
 C(enemy->b.actors->ray.native_queries==queries+3&&enemy->b.actors->ray.mask174==7&&enemy->b.actors->ray.flags178==0x60);
 queries=enemy->b.actors->ray.native_queries;
 C(attack->bytes[0x46]==0&&word(attack->bytes+0x4c)==0);
 C(word(p+0x16dc)==1&&fabsf(field(p+0x16e4)-(before_timer-1))<1e-5f);
 C(fabsf(field(p+0x764)+1.570796327f)<1e-6f);
 float expected=1.570796327f-field(p+0x104);
 if(expected>3.141592654f)expected-=6.283185307f;
 C(fabsf(field(p+0x75c)-expected)<1e-6f);
 C(field(p+0x760)==fabsf(field(p+0x75c))&&field(p+0x768)==fabsf(field(p+0x764)));
 C(fabsf(field(p+0x1690)-(player_xyz[0]+3))<1e-5f&&fabsf(field(p+0x618)-25)<1e-4f);
 before=hash(p,enemy->entry.object.view.size);
 C(gh_enemy202_move_00208be0(&state,enemy,&player.view,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED);
 C(state.frontier==0x2a7cd0&&hash(p,enemy->entry.object.view.size)==before&&fegetround()==FE_TOWARDZERO
     &&enemy->b.actors->ray.native_queries==queries);
 put(p+0x5b4,20);put(p+0x5b8,0x3f000000);put(p+0x24c,0x3e800000);
 put(p+0x16f8,2);
 C(!gh_enemy202_move_bind_navigation(&state,navigation));
 status=gh_enemy202_move_00208be0(&state,enemy,&player.view,elf,elf_bytes);
 C(status==GH_ACTOR_MOTION_UNSUPPORTED&&state.frontier==0x26ef60&&!state.original_returned);
 C(state.substate67_stage==8&&state.substate67_motion.complete&&state.substate67_motion.blend_frames==10);
 C(p[0x2f6]==1&&field(p+0x430)==1&&field(p+0x438)==9&&field(p+0x43c)==10);
 C((word(p+0x16d0)&0x408002u)==0x408000u&&field(p+0x24c)==1);
 C(word(p+0x5b4)==0&&field(p+0x5b8)==90);
 C(state.post_body_index==2&&word(p+0x16f8)==1&&(word(p+0x16d0)&0x1000u));
 C(navigation->vertex_count==88&&state.route.target_query.owner==navigation&&state.route.origin_query.owner==navigation);
 C(state.route.target_query.complete&&state.route.origin_query.complete&&state.route.target_vertex==48&&state.route.origin_vertex==72);
 C(enemy->b.actors->ray.native_queries==queries+11&&fegetround()==FE_TOWARDZERO);
 queries=enemy->b.actors->ray.native_queries;
 before=hash(p,enemy->entry.object.view.size);
 C(gh_enemy202_move_00208be0(&state,enemy,&player.view,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED);
 C(state.frontier==0x26ef60&&hash(p,enemy->entry.object.view.size)==before&&enemy->b.actors->ray.native_queries==queries);
 C(p[0x530]==0&&!(word(p+0x16d4)&0x08000000u)&&word(p+0x510)==0x41b9ff90&&word(p+0x4d0)==72&&word(p+0x4d4)==45&&word(p+0x4d8)==46);
 C(!memcmp(p+0x520,navigation->vertices.bytes+45*32,12)&&!memcmp(p+0x16a0,p+0x520,12));
 gh_game_pl_camera camera={0};
 gh_game_camera *saved_camera=init->active_camera;
 C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=&init->camera;
 float eye[4]={actor_xyz[0],actor_xyz[1]+4,actor_xyz[2],1};
 float target[4]={eye[0],eye[1],eye[2]+3,1};
 memcpy(camera.fields+0x210,eye,16);memcpy(camera.fields+0x200,target,16);
 gh_object_opacity_environment opacity={init,&camera,&player.view,1};
 C(!gh_enemy202_move_bind_opacity(&state,&opacity));
 put(p+0x16fc,0x3f000000);put(p+0x1708,0x3f000000);
 put(p+0x1758,0x3e800000);put(p+0x16f4,0x3e800000);
 put(p+0x480,0);put(p+0x484,0x3f800000);put(p+0x488,0);
 C(!fesetround(FE_UPWARD));
 init->enemies[0x518]=1;
 C(gh_enemy202_move_00208be0(&state,enemy,&player.view,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED);
 C(state.frontier==0x306528&&state.substate67_stage==19&&!(word(p+0x16d0)&0x100u));
 init->enemies[0x518]=0;
 status=gh_enemy202_move_00208be0(&state,enemy,&player.view,elf,elf_bytes);
 if(status||!state.original_returned)fprintf(stderr,"camera tail frontier%08x stage%u\n",state.frontier,state.substate67_stage);
 C(status==GH_ACTOR_MOTION_OK&&state.original_returned&&state.frontier==0&&state.substate67_stage==32);
 C(state.wall_call.complete&&!state.wall_call.hit&&state.floor_call.complete&&state.floor_hit);
 C(state.floor_report.attributes&&word(p+0x474)==1&&enemy->b.actors->ray.native_queries>queries);
 C((word(p+0x16d0)&0x4000000u)&&field(p+0x1710)==0);
 C(fabsf(field(enemy->entry.object.view.alias_f0+4)-0.364175f)<1e-6f);
 C(field(p+0x550)==0&&fabsf(field(p+0x554)-0.014175f)<1e-6f&&field(p+0x558)==0);
 C(!memcmp(p+0x490,enemy->entry.object.view.alias_f0,12));
 C(fabsf(field(p+0x16f4)-(0.25f-0.19634955f))<1e-6f);
 C(!(word(p+0x3ac)&0xffffu)&&state.post_node_index==8);
 for(unsigned i=0;i<6;i++){
  C(enemy->nodes.nodes[i].bytes);
  C((word(enemy->nodes.nodes[i].bytes+0x380)&1u)==(i%3!=0));
 }
 for(unsigned i=9;i<11;i++){
  C(enemy->nodes.nodes[i].bytes&&!(word(enemy->nodes.nodes[i].bytes+0x380)&1u));
 }
 C(fegetround()==FE_UPWARD);
 C(fabsf(field(p+0x1758)-0.2125f)<1e-6f&&field(p+0x484)==1);
 C((word(p+0x258)&0x80000000u)&&p[0x1868]&&field(p+0x16fc)==0.5f&&field(p+0x1708)==0.5f);
 const gh_actor_part *part;
 C(!gh_actor_model_part_at(&enemy->entry.initialize.model.model,1,&part));
 C(!(word(part->bytes+0x154)&0x800u));
 for(unsigned i=3;i<=4;i++){
  C(!gh_actor_model_part_at(&enemy->entry.initialize.model.model,i,&part));
  C((word(part->bytes+0x154)&0x800u)&&fabsf(field(part->bytes+0x150)-field(p+0x16f4)*.5f)<1e-6f);
 }

 queries=enemy->b.actors->ray.native_queries;
 before=hash(p,enemy->entry.object.view.size);
 C(!gh_enemy202_move_00208be0(&state,enemy,&player.view,elf,elf_bytes));
 C(state.original_returned&&hash(p,enemy->entry.object.view.size)==before&&enemy->b.actors->ray.native_queries==queries);
 C(!fesetround(FE_TOWARDZERO));
 uint32_t route[16];
 memset(route,0xa5,sizeof(route));
 float cost=-1;
 C(!gh_enemy_route_graph_0031be88(navigation,state.route.origin_vertex,state.route.target_vertex,16,route,16,&cost));
 uint32_t expected_route[]={72,45,46,84,47,48,0xffff};
 C(!memcmp(route,expected_route,sizeof(expected_route))&&route[7]==0xa5a5a5a5u&&fabsf(cost-23.249788f)<1e-5f);
 C(fegetround()==FE_TOWARDZERO);
 C(!gh_enemy_route_graph_0031be88(navigation,72,72,16,route,2,&cost)&&cost==0&&route[0]==72&&route[1]==0xffff);
 route[0]=0xdead;
 C(!gh_enemy_route_graph_0031be88(navigation,72,48,3,route,16,&cost)&&cost==0x1.fffffep127f&&route[0]==0xdead);
 uint8_t *edge_flags=navigation->owned_pairs+68*12+8;
 C(word(edge_flags)==0);
 put(edge_flags,0x20000000u);
 memset(route,0xff,sizeof(route));
 C(!gh_enemy_route_graph_0031be88(navigation,72,48,16,route,16,&cost));
 C(route[1]!=45);
 put(edge_flags,0x80000000u);
 memset(route,0xff,sizeof(route));
 C(!gh_enemy_route_graph_0031be88(navigation,72,48,16,route,16,&cost));
 C(route[1]!=45);
 put(edge_flags,0xc0000000u);
 C(!gh_enemy_route_graph_0031be88(navigation,72,48,16,route,16,&cost));
 C(!memcmp(route,expected_route,sizeof(expected_route)));
 put(edge_flags,0);
 /* Ordinary post-event Work permits the actual clip root deltas. The
  * player moves closer in the fixture; neither enemy phase nor pose is reset. */
 put((uint8_t*)work+0x5e4,0);
 float prior_x=field(origin),prior_z=field(origin+8),horizontal=0;
 put((uint8_t*)work+0x55c,0x3f800000u); /* Original turn-rate input, independent of motion rate. */
 float turn_start=0;
 for(unsigned frame=2;frame<=382;frame++){
  if(frame==135){
   const float close[3]={actor_xyz[0]+1,actor_xyz[1],actor_xyz[2]};
   memcpy(player.view.alias_f0,close,12);
   memcpy(player.view.bytes+0x630,close,12);
  }
  gh_enemy202_move next={0};
  C(!gh_enemy202_move_bind_navigation(&next,navigation));
  C(!gh_enemy202_move_bind_opacity(&next,&opacity));
  put((uint8_t*)work+0x210,frame);
  status=gh_enemy202_move_00208be0(&next,enemy,&player.view,elf,elf_bytes);
  if(frame==382){
   C(status==GH_ACTOR_MOTION_UNSUPPORTED&&next.frontier==0x2cb418&&!next.original_returned);
   C(next.substate67_stage==49&&p[0x2f5]==0&&p[0x2f6]==3);
   C(enemy->motion.motion.sequence_pending==3&&enemy->motion.motion.pending_sound.bank==1);
   printf("turn sequence frontier bank=%d program=%04x\n",enemy->motion.motion.pending_sound.bank,
          (uint16_t)enemy->motion.motion.pending_sound.program);
   C(fabsf(field(p+0x104)-turn_start)>0.1f);
   queries=enemy->b.actors->ray.native_queries;
   before=hash(p,enemy->entry.object.view.size);
   C(gh_enemy202_move_00208be0(&next,enemy,&player.view,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED);
   C(next.frontier==0x2cb418&&hash(p,enemy->entry.object.view.size)==before&&enemy->b.actors->ray.native_queries==queries);
   gh_audio_registry *registry;
   gh_sound_control control={0};
   gh_dvd_jobs dvd;
   gh_dvd_jobs_init(&dvd,disc);
   C(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc));
   C(!gh_sound_control_from_startup(&control,disc,registry));
   gh_enemy_se_bindings banks={.control=&control,.registry=registry,.disc=disc,.dvd=&dvd,
       .default_heap=enemy->b.default_heap,.room_heap=enemy->b.entry.room_heap};
   gh_enemy_se_banks *owner;
   C(!gh_enemy_se_banks_from_startup(&banks,&owner));
   enemy->motion.motion.b.sound=lookup_missing_turn_sound;
   enemy->motion.motion.b.sound_context=owner;
   const uint32_t yaw=word(p+0x104);
   C(!gh_enemy202_move_00208be0(&next,enemy,&player.view,elf,elf_bytes));
   C(next.original_returned&&!next.frontier&&word(p+0x104)==yaw&&field(p+0x430)==13);
   enemy->motion.motion.b.sound=NULL;
   enemy->motion.motion.b.sound_context=NULL;
   /* The focused player constructor leaves HP zero. Set a living test
    * target and explicitly bind its known-empty auxiliary for this decision. */
   const uint16_t hp=1;
   memcpy(player.view.bytes+0x54a,&hp,2);
   gh_enemy202_move live={0};
   C(!gh_enemy202_move_bind_navigation(&live,navigation));
   C(!gh_enemy202_move_bind_opacity(&live,&opacity));
   C(!gh_enemy202_move_bind_player_aux_698(&live,NULL));
   gh_game_mt expected=init->random;
   uint32_t draw;
   C(!gh_game_mt_next_0030f348(&expected,&draw)&&(draw&1u));
   put((uint8_t*)work+0x210,383);
   C(!gh_enemy202_move_00208be0(&live,enemy,&player.view,elf,elf_bytes));
   C(live.original_returned&&!live.frontier&&!memcmp(&init->random,&expected,sizeof(expected)));
   C(p[0x2f4]==0&&p[0x2f5]==8&&p[0x2f6]==0&&p[0x2f7]==1);
   C((word(p+0x16d4)&0x08000001u)==0x08000001u);
   float starting_yaw=0;
   for(unsigned frame=384;frame<=388;frame++){
    gh_enemy202_move following={0};
    C(!gh_enemy202_move_bind_navigation(&following,navigation));
    C(!gh_enemy202_move_bind_opacity(&following,&opacity));
    C(!gh_enemy202_move_bind_player_aux_698(&following,NULL));
    put((uint8_t*)work+0x210,frame);
    gh_actor_motion_status step=gh_enemy202_move_00208be0(&following,enemy,&player.view,elf,elf_bytes);
    C(following.pending_ai_pc==0x214298&&p[0x2f5]==8&&p[0x2f6]==1&&p[0x2f7]==1);
    if(frame==388){
     C(step==GH_ACTOR_MOTION_UNSUPPORTED&&following.frontier==0x2cba48&&!following.original_returned);
     C(following.substate67_stage==55&&enemy->motion.motion.sequence_pending==4);
     const uint64_t unchanged=hash(p,enemy->entry.object.view.size);
     C(gh_enemy202_move_00208be0(&following,enemy,&player.view,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED);
     C(hash(p,enemy->entry.object.view.size)==unchanged);
     break;
    }
    C(!step&&following.original_returned&&!following.frontier);
    C(field(p+0x430)==2*(frame-383)&&field(p+0x600)>0.988f&&field(p+0x600)<0.990f);
    if(frame==384)starting_yaw=field(p+0x104);
    if(frame==387)C(starting_yaw-field(p+0x104)>0.16f);
   }
   C(!gh_enemy_se_banks_destroy(owner));
   gh_audio_registry_destroy(registry);
   break;
  }
  C(!status&&next.original_returned&&!next.frontier);
  if(frame==131)C(p[0x2f6]==2&&field(p+0x430)==1);
  if(frame==132)C(p[0x2f6]==3&&field(p+0x430)==1&&word(p+0x5f0)==1);
  if(frame==137)C(p[0x2f6]==3&&word(p+0x5f0)==0&&field(p+0x510)<8&&init->enemies[0x53a]==2);
  if(frame==280)C(p[0x2f6]==5&&field(p+0x430)==18);
  if(frame==368)C(p[0x2f4]==0&&p[0x2f5]==0&&p[0x2f6]==0&&p[0x2f7]==0);
  if(frame==369){C(p[0x2f5]==0&&p[0x2f6]==2&&field(p+0x430)==1);turn_start=field(p+0x104);}
  if(frame==370)C(p[0x2f5]==0&&p[0x2f6]==3&&field(p+0x430)==1);
  float x=field(origin),z=field(origin+8);
  horizontal+=fabsf(x-prior_x)+fabsf(z-prior_z);
  prior_x=x;prior_z=z;
 }
 C(horizontal>0.1f);
 init->active_camera=saved_camera;
 C(!gh_game_title_player_release(&player));
}

/* Real original R200 stamp1 publication/model, independently of the R100 AI
 * execution fixture. No synthetic model or reconstructed placement flags. */
static void verify_r200_sound_owner(gh_disc *disc)
{
 gh_test_r200_entry *fixture=gh_test_r200_entry_create(disc,1);
 gh_enemy_entry *entry=fixture->entry;
 gh_actor_model *model=&entry->initialize.model.model;
 gh_game_init_state *init=fixture->init;
 gh_room_pools *pools=&fixture->pools;
 int original;
 /* Original request flags stay immutable while live state, phase and flags
  * change. Auth must not depend on any state-by-state whitelist. */
 uint8_t *actor=model->root.bytes;
 const uint32_t state=word(actor+0x2f4),flags=word(actor+0x250),placement_flags=word(actor+0x1644);
 put(actor+0x2f4,0xfefdfcfbu);put(actor+0x250,flags^0x02000000u);put(actor+0x1644,0xdeadbeefu);
 C(gh_enemy_entry_model_is_r200(model));
 gh_actor_model *copy=malloc(sizeof(*copy));C(copy);*copy=*model;
 C(!gh_enemy_entry_model_is_r200(copy));copy->native_identity=copy;
 C(!gh_enemy_entry_model_is_r200(copy));free(copy);
 gh_enemy_entry *foreign=calloc(1,sizeof(*foreign));C(foreign);
 model->enemy_entry=foreign;C(!gh_enemy_entry_model_is_r200(model));model->enemy_entry=entry;free(foreign);
 const uint32_t handle=entry->handle;entry->handle=UINT32_MAX;
 C(!gh_enemy_entry_model_is_r200(model));entry->handle=handle;
 int foreign_object;uint32_t foreign_handle;
 C(!gh_room_object_register(pools,&foreign_object,&foreign_object,GH_ROOM_OBJECT_ENEMY,9,&foreign_handle));
 entry->handle=foreign_handle;C(!gh_enemy_entry_model_is_r200(model));entry->handle=handle;
 C(!gh_room_object_unregister(pools,foreign_handle,&foreign_object));
 init->enemy_actors[entry->slot]=NULL;C(!gh_enemy_entry_model_is_r200(model));
 init->enemy_actors[entry->slot]=&entry->object;
 const uint32_t placement=word(actor+0x640),dependency=word(actor+0x564);
 put(actor+0x640,placement^1u);C(!gh_enemy_entry_model_is_r200(model));put(actor+0x640,placement);
 put(actor+0x564,dependency^1u);C(!gh_enemy_entry_model_is_r200(model));put(actor+0x564,dependency);
 C(gh_enemy_entry_model_is_r200(model));
 C(!gh_actor_model_sound_borrow(model));
 C(gh_enemy_entry_abort_prefix(entry)==GH_ACTOR_MODEL_BUSY&&
    model->enemy_entry==entry&&gh_enemy_entry_model_is_r200(model));
 C(!gh_actor_model_sound_return(model));
 put(actor+0x2f4,state);put(actor+0x250,flags);put(actor+0x1644,placement_flags);
 C(!gh_enemy_entry_abort_prefix(entry)&&!model->enemy_entry&&!gh_enemy_entry_model_is_r200(model));
 /* Reentry establishes a fresh companion, then normal release clears it. */
 C(gh_enemy_entry_002905d0(entry,&fixture->bindings,&fixture->request,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&
    entry->frontier==0x28ebf0&&gh_enemy_entry_model_is_r200(model));
 C(!gh_enemy_entry_abort_prefix(entry)&&!model->enemy_entry);
 gh_test_r200_entry_destroy(fixture);
 /* Original initial stamp0B has dep0201/df1 and must authenticate only after
  * the actual model prefix publishes runtime alias0228, retaining request0201. */
 fixture=gh_test_r200_entry_create(disc,0x0b);entry=fixture->entry;
 model=&entry->initialize.model.model;actor=model->root.bytes;
 C(entry->request.dependency_kind==0x201&&(entry->request.dependency_flags&1u)&&
   word(actor+0x564)==0x228&&entry->initialize.model.occurrence==1&&
   gh_enemy_entry_model_is_r200(model));
 put(actor+0x564,0x201);C(!gh_enemy_entry_model_is_r200(model));put(actor+0x564,0x228);
 C(gh_enemy_entry_model_is_r200(model));gh_test_r200_entry_destroy(fixture);
 puts("PASS genuine R200 EntryEm sound-owner authentication, live state independence, copied/foreign/stale placement rejection, borrower-blocked release/retry and reentry");
}

static gh_actor_motion_status stage2_release_weapon_effect(void *context,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *frontier)
{
 unsigned slot;
 return gh_game_effect_release_00306200(context,actor,kind,mode,frontier,&slot)?
    GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_OK;
}

static gh_id_error enemy_hud_resolve(void *context,uint32_t handle,gh_title_player_view *view,uint32_t *frontier)
{
 gh_enemy_ems_live live={0};
 if(!gh_enemy_ems_live_at(context,handle,&live)&&live.enemy202){
  *view=live.enemy202->entry.object.view;return GH_ID_OK;
 }
 const gh_enemy_weapon_init *held=gh_enemy_ems_held_weapon(context,0,handle);
 if(held&&held->weapon){*view=held->weapon->object.view;return GH_ID_OK;}
 *frontier=0x143d20;return GH_ID_NOT_FOUND;
}
/* The EMS fixture suppresses HUD registration at spawn. Replay the real
 * register calls in placement order once all three owners are live. */
static void check_r203_bars(gh_disc *disc,const uint8_t *elf,size_t elf_bytes,gh_enemy_ems *owner,
 gh_game_init_state *init,gh_boot_work *work,gh_room_pools *pools,gh_room_state *room,
 gh_heap *heap,gh_core_save_view save,uint8_t *scenario)
{
 const uint32_t flags=word((uint8_t *)work+0x5e4);
 put((uint8_t *)work+0x5e4,flags&~0x20000000u);
 size_t ln;uint8_t *language_data=load(disc,"etc/core_usa.bin",&ln);
 gh_bundle language;gh_bundle_entry idd;gh_id_state *id=calloc(1,sizeof(*id));gh_id_runtime *runtime;gh_game_cockpit *cockpit;
 C(id&&!gh_bundle_open(language_data,ln,&language)&&!gh_id_find_language_data(&language,&idd)&&!gh_id_system_init_002acc70(id,&idd)&&
   !gh_id_runtime_create(id,1,&runtime)&&!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST)&&
   !gh_game_cockpit_create(runtime,id,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save)&&
   !gh_game_cockpit_room_reset_00140de0(cockpit,save,work,init->heat)&&!gh_game_cockpit_bind_frame_elf(cockpit,elf,elf_bytes));
 gh_game_title_player player={0};int present;
 C(!gh_game_player_construct_00312f00(&player,pools,work,&present)&&present);
 put(player.view.bytes+0x548,0x00330064);put(player.view.bytes+0x574,2);put(player.view.bytes+0x15f4,32);
 gh_game_pl_camera camera={0};gh_game_camera *prior=init->active_camera;
 C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);
 C(!gh_game_cockpit_load_middle_boss_0013f330(cockpit,id,&dvd,heap));
 const gh_cockpit_gameplay_bindings hud={.init=init,.player=&player.view,.pools=pools,.camera=&camera,
   .resolve_handle=enemy_hud_resolve,.context=owner,.player_known=1,.room=room};
 C(!gh_game_cockpit_bind_gameplay(cockpit,&hud));
 const gh_cockpit_frame_callbacks callbacks={.save=save,.scenario_mode14=scenario};
 size_t bytes;const uint8_t *fields=gh_game_cockpit_fields(cockpit,&bytes);C(fields&&bytes>0x21e8);
 gh_game_title_player *actors[3];
 for(unsigned i=0;i<3;i++){
  actors[i]=init->enemy_actors[i];
  C(actors[i]&&!gh_game_cockpit_register_middle_boss_0013f558(cockpit,work,&actors[i]->view));
 }
 C(fields[0x21e8]==3);
 const gh_id_error status=gh_game_cockpit_move_00140e58(cockpit,work,&callbacks);
 if(status)fprintf(stderr,"R203 HUD status%d pc%X\n",status,gh_game_cockpit_frontier(cockpit));
 C(!status);
 static const uint32_t top[]={0x3ecf5c29,0x3f028f5c,0x3f228f5c},bottom[]={0x3edc6a7f,0x3f0b645a,0x3f2be76d};
 for(unsigned i=0;i<3;i++)C(word(fields+0x1f38+4*i)==0x40000000u&&
   word(fields+0x219c+16*i)==top[i]&&word(fields+0x21a4+16*i)==bottom[i]);
 uint8_t *hp=actors[2]->view.bytes+0x548;const uint32_t old=word(hp);
 put(hp,old-0x10000u);
 C(!gh_game_cockpit_move_00140e58(cockpit,work,&callbacks)&&fields[0x2190]==29&&fields[0x21e8]==3);
 put(hp,old);put((uint8_t *)work+0x5e4,flags);
 C(!gh_game_cockpit_move_00140e58(cockpit,work,&callbacks)&&!fields[0x21e8]);
 C(!gh_game_cockpit_abort_middle_boss(cockpit)&&!gh_game_cockpit_destroy(cockpit)&&!gh_id_runtime_destroy(runtime));
 init->active_camera=prior;C(!gh_game_title_player_release(&player));free(id);free(language_data);
}

#include "r203_arrival_fixture.inc"
#include "r203_1f_fixture.inc"
#include "r203_1f_tail_fixture.inc"

#include "r203_hold_fx_fixture.inc"
#include "r203_shield_receiver_s178_fixture.inc"
#include "r203_evade_fx_fixture.inc"
#include "r203_em08_fx_fixture.inc"
#include "r203_em08_15_fixture.inc"
/* R201 EM08, R205 EM01 and R204 EM05, including an initially deferred-only EMS owner.
 * The ordinary cEm00 virtual Init remains the sole implementation. */
static void verify_stage2_entry(gh_disc *disc,const gh_enemy_actor_bindings *parent,uint16_t target,int common3)
{
 const int arms=target==0x201,street=target==0x205,bosses=target==0x203,heavy3=(target==0x300||target==0x304||target==0x305)&&!common3;
 char stage3_path[24];snprintf(stage3_path,sizeof(stage3_path),"st3/r%03x.dat",target);
 size_t rn,en,cn,hn,an,xn,bn,sn;uint8_t *rd=load(disc,(heavy3||common3)?stage3_path:arms?"st2/r201.dat":street?"st2/r205.dat":bosses?"st2/r203.dat":"st2/r204.dat",&rn),*em=load(disc,(heavy3||common3)?"em/em0b.dat":arms?"em/em08.dat":street?"em/em01.dat":bosses?"em/em06.dat":"em/em05.dat",&en),
  *core=load(disc,"etc/core.dat",&cn),*heavy=load(disc,"em/ema2.dat",&hn),*scenery=load(disc,"em/emad.dat",&an),*aux=load(disc,"em/em20.dat",&xn);
 uint8_t *weapon_b7=load(disc,"om/omb7.dat",&bn),*shield=load(disc,"om/om66.dat",&sn);
 const uint64_t room_hash=hash(rd,rn),em_hash=hash(em,en),shield_hash=hash(shield,sn);
 gh_bundle bundle;gh_bundle_entry ems;C(!gh_bundle_open(rd,rn,&bundle)&&!gh_bundle_find(&bundle,"EMS",0,&ems)&&
  ems.size==((heavy3||common3)?(target==0x300?1536:target==0x304?1600:128):arms?1216:street?832:bosses?256:960)&&ems.bytes[4]==((heavy3||common3)?(target==0x300?23:target==0x304?24:1):arms?18:street?12:bosses?3:14)&&
  en==((heavy3||common3)?5366464:arms?4093120:street?5101120:bosses?3746112:5064320));
 gh_heap *heap=NULL;gh_room_pools pools={0};gh_game_init_state *init=calloc(1,sizeof(*init));
 C(init&&!gh_heap_create(64*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,heap));
 gh_game_init_state_initialize(init);uint32_t pc=0;C(!gh_hitarea_objects_construct_001fde00(init,&pc)&&!gh_game_enemy_reset_00290230(init));
 gh_boot_work work={.room=target,.phase569=2,.canonical_rate574=1};put((uint8_t *)&work+0x5e4,0x20000000);
 uint8_t saved[GH_CORE_SAVE_BYTES],scenario=0,serial=0,stop=0;gh_core_save_view save={saved,sizeof(saved)};
 C(!gh_core_save_system_init(save));
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room={0};gh_em_scene_placements placements={.stop_flag=&stop};int loaded=0;
 float init_rate=1;C(!gh_game_init_002a5b18(init,&work,&state,&init_rate,save));work.canonical_rate574=1;
 C(!gh_game_prepare_002a5d40(&prepare,save,target,&state)&&!gh_room_state_select_002bebc8(&prepare,target,0,&room)&&
  !gh_em_scene_load_native_00294b98(&placements,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded&&room.active[8]==ems.bytes[4]);
 gh_stage_slots gs={0},rs={0};gh_game_objects *global=NULL,*objects=NULL;int added=0;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&
  !gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
 const unsigned kinds[]={(heavy3||common3)?0x20b:arms?0x208:street?0x201:bosses?0x206:0x205,0x2a2,0x2ad,0x220};const uint8_t *data[]={em,heavy,scenery,aux};const size_t sizes[]={en,hn,an,xn};
 for(unsigned i=0;i<4;i++)C(!gh_game_objects_add_pinned_001fece0(objects,kinds[i],data[i],sizes[i],&added)&&added&&
  !gh_game_objects_set_file_extent(objects,kinds[i],data[i],sizes[i]));
 C(!gh_game_objects_add_pinned_001fece0(global,0x3b7,weapon_b7,bn,&added)&&added&&
  !gh_game_objects_set_file_extent(global,0x3b7,weapon_b7,bn)&&
  !gh_game_objects_add_pinned_001fece0(global,0x366,shield,sn,&added)&&added&&
  !gh_game_objects_set_file_extent(global,0x366,shield,sn));
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&bundle));
 gh_game_scene_tables actors={0};C(!gh_scene_actors_0012e670(&actors,&bundle));
 gh_game_math_globals math=*parent->shapes.math;C(!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 gh_enemy_actor_bindings b=*parent;uint32_t fog=0;
 b.entry=(gh_enemy_entry_bindings){.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,
  .room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=&scenario,.factory_serial=&serial,
  .effects=effects,.policy=GH_STATIC_BINARY32_REFERENCE};
 b.actors=&actors;b.canonical_rate=&work.canonical_rate574;b.solids=&solids;b.default_heap=heap;
 b.shapes=(gh_hitarea_shape_bindings){&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 size_t elf_bytes=(size_t)gh_disc_boot_elf_size(disc);uint8_t *elf=malloc(elf_bytes);
 C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_bytes));
 b.entry.boot_elf=elf;b.entry.boot_elf_bytes=elf_bytes;
 gh_enemy2a2_node_names names={0};C(!gh_enemy2a2_node_names_from_elf(&names,elf,elf_bytes));
 C(word(elf+0x28fe48-0xff000)==0x03e00008u&&!word(elf+0x28fe4c-0xff000));
 gh_collision_scroll_mutation scroll={0};b.weapon_scroll=&scroll;
 gh_em_resource_bindings rb={.em=&placements,.room=&room,.room_objects=objects,.work=&work,.scenario14=&scenario};
 gh_em_resource_prefix prefix={0};gh_enemy_ems_bindings eb={.actor=b,.names_2a2=&names};gh_enemy_ems *owner=NULL;int detail=0;
 if(common3){
  unsigned entered=0,shield_count=0,exchanged=0;
  static const uint32_t spawn_scales[]={0x3f851eb8,0x3f88f5c3,0x3f87ae14,0x3f8ccccd,0x3f8a3d71,0x3f8ccccd,0x3f866666,0x3f8b851f};
  for(unsigned row=0;row<room.active[8];row++){
   const uint8_t *raw=room.active+12+24*row;if(raw[18]!=0x0b)continue;
   /* Materialize exactly the flags consumed by original2952D0 for a
    * deferred SetEm; this tests Init, without claiming full room spawning. */
   if(word(raw+8)&0x80000000u)C(!gh_enemy_set_data_flags_00295498(&room,raw[19],word(raw+8)&0x7fffffffu));
   gh_enemy_request request;int spawn;int16_t saved_hp;unsigned occurrence=~0u;
   C(!gh_enemy_request_from_room_00294ca0(&room,row,b.numeric_policy,&request,&spawn,&saved_hp,&pc)&&spawn&&!saved_hp&&
     gh_enemy_stage3_is_cem00_entry(&request,target)&&!gh_enemy_stage2_is_cem00_entry(&request,target)&&
     gh_enemy_is_cem00_placement(&request,target)&&
     !gh_enemy_model_occurrence_002ddea0(0x20b,request.dependency_kind,&occurrence));
   const gh_game_mt before=init->random;const uint8_t old_serial=serial;
   for(unsigned bad=0;bad<6;bad++){
    gh_enemy_request changed=request;uint16_t wrong_room=target;
    if(!bad)changed.flags^=1;if(bad==1)changed.appearance^=1;if(bad==2)changed.dependency_flags^=1;
    if(bad==3)changed.entry_number=63;if(bad==4)changed.dependency_kind=0x20a;if(bad==5)wrong_room=0x303;
    C(!gh_enemy_stage3_is_cem00_entry(&changed,wrong_room));
    work.room=wrong_room;gh_enemy_entry refused={0};int returned=1;
    C(gh_enemy_entry_002905d0(&refused,&b.entry,&changed,0,0,&returned)==GH_ACTOR_MODEL_UNSUPPORTED&&
      !returned&&!refused.published&&!refused.object.allocation.pointer&&serial==old_serial&&
      !memcmp(&before,&init->random,sizeof(before)));work.room=target;
   }
   unsigned txe=~0u;uint32_t runtime=0xdeadbeef;
   const int changed=gh_enemy_texture_exchange_selection_002082c0(request.dependency_kind,request.dependency_flags,&txe,&runtime);
   if(!changed){C(txe==~0u&&runtime==0xdeadbeef);runtime=request.dependency_kind;}
   else C((request.dependency_kind==0x204&&runtime==0x22b&&txe==4)||
      (request.dependency_kind==0x21e&&runtime==0x22f&&txe==9));
   gh_enemy_actor *actor=calloc(1,sizeof(*actor));gh_game_title_player *object=NULL;C(actor);
   gh_actor_motion_status status=gh_enemy_actor_enter_002905d0(actor,&b,&request,0,0,&object);
   if(status)fprintf(stderr,"R%03X EM0B stamp%u dep%X app%u flags%X df%X status%d pc%X stage%u\n",
      target,request.entry_number,request.dependency_kind,request.appearance,request.flags,request.dependency_flags,status,actor->frontier,actor->stage);
   C(!status&&object==&actor->entry.object&&actor->final.complete&&gh_enemy_entry_model_has_registered_resource(&actor->entry.initialize.model.model));
   const uint8_t *p=object->view.bytes;const unsigned i=runtime==0x200?0:runtime==0x205?1:runtime==0x21e?2:runtime==0x245?3:runtime==0x22b?4:5;
   static const uint8_t behavior[][6]={{1,1,1,1,1,1},{2,2,0,1,0,1},{1,1,0,1,0,1},{1,0,0,1,0,1},{2,2,2,1,2,2},{2,2,0,1,0,2}};
   static const unsigned hp[]={118,185,118,236,455,455};
   const unsigned expected_occ=request.dependency_kind==0x200?0:request.dependency_kind==0x205?1:
       request.dependency_kind==0x245?2:request.dependency_kind==0x21e?3:4;
   const uint32_t scale=runtime==0x205||runtime==0x245?0x3f800000:runtime==0x22b?0x3f99999a:
      runtime==0x22f?0x3f933333:spawn_scales[entered&7];
   C(word(p+0x564)==runtime&&occurrence==expected_occ&&actor->entry.initialize.model.occurrence==expected_occ&&
      word(p+0x548)==hp[i]*0x10001u&&p[0x17c1]==(unsigned)changed&&!p[0x622]&&
      word(p+0x110)==scale&&word(p+0x114)==scale&&word(p+0x118)==scale&&actor->tail.original_counter==entered&&
      !memcmp(p+0x17b8,behavior[i],6)&&word(p+0x76c)==(changed?0x40066666:0x3fb33333)&&
      !(word(p+0x16d4)&0x1000)&&!p[0x616]&&p[0x531]==3&&p[0x1868]==1);
   size_t pair=runtime==0x205?0x1560:runtime==0x21e||runtime==0x22f?0x10a8:runtime==0x245?0x828:0x98;
   unsigned substate=1,detail=0;
   if(request.appearance==1){pair=0xbd8;detail=2;}
   if(request.appearance==2){pair=0x41c;substate=0x71;}
   if(request.appearance==4){pair=0x1418;detail=1;}
   if(request.appearance==5){pair=runtime==0x205?0x1560:0x1438;detail=3;}
   if(request.appearance==6)substate=2;
   C(actor->motion.motion_offset==word(em+pair)&&actor->motion.sequence_offset==word(em+pair+4)&&
      word(p+0x2f4)==((detail<<24)|(substate<<8))&&!(word(p+0x16d0)&0x20000000u));
   C(((word(p+0x254)&0x10000000u)!=0)==changed);
   C(changed?(word(p+0x560)==0x3c3||word(p+0x560)==0x9c1):word(p+0x560)==0xffff);
   if(request.dependency_kind==0x21e){
    gh_bundle_entry member;C(!gh_enemy_resource_directory_entry(&actor->entry.resource,0x10a4,"EFF",&member)&&
      actor->entry.initialize.effect_bank.bytes==member.bytes&&actor->entry.initialize.effect_bank.size==member.size);
    const unsigned kind=runtime==0x22f?0x370:0x36c;gh_object_view item;
    C(!gh_enemy_resource_directory_entry(&actor->entry.resource,runtime==0x22f?0x1514:0x1510,"DAT",&member)&&
      !gh_game_objects_find(objects,kind,&item)&&item.bytes==member.bytes&&item.file_extent_known&&item.file_extent==member.size);
   }else C(!actor->entry.initialize.effect_bank.bytes);
   const gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon(&actor->timers);
   if(request.flags&8){C(held&&held->weapon->kind==0x366&&held->attach_stage==5&&held->weapon->object.view.bytes[0x2f5]==6&&
     held->model.external_parent==&actor->entry.initialize.model.model);shield_count++;}else C(!held);
   const gh_game_mt complete=init->random;const uint8_t after_serial=serial;gh_game_title_player *again=NULL;
   C(!gh_enemy_actor_enter_002905d0(actor,&b,&request,0,0,&again)&&again==object&&serial==after_serial&&
     !memcmp(&complete,&init->random,sizeof(complete)));
   if(substate==1&&!held){
    /* Exercise 20FBB8 with the actual post-exchange actor. In particular
     * R300 stamp 10 changes from Init's 1560 pair to 1810 on first Move. */
    gh_game_title_player player={0};int present=0;
    C(!gh_game_player_construct_00312f00(&player,&pools,&work,&present)&&present);
    put(player.view.bytes+0x548,0x00640064);put(player.view.bytes+0x574,2);
    float xyz[3];memcpy(xyz,object->view.alias_f0,12);xyz[2]+=16;
    memcpy(player.view.alias_f0,xyz,12);memcpy(player.view.bytes+0x630,xyz,12);
    gh_bundle_entry pfd;gh_scene_nearcheck navigation={0};gh_scene_at_manager at={0};
    C(!gh_bundle_find(&bundle,"PFD",0,&pfd)&&!gh_scene_nearcheck_bind_0031c1d0(&navigation,&pfd)&&
      !gh_scene_at_initialize_units_002c0f90(&at,&bundle,heap,target,1));
    gh_game_pl_camera camera={0};gh_game_camera *prior=init->active_camera;
    C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
    init->active_camera=camera.identity;
    memcpy(camera.fields+0x200,object->view.alias_f0,12);memcpy(camera.fields+0x210,xyz,12);
    gh_object_opacity_environment opacity={init,&camera,&player.view,1};
    gh_enemy202_move move={0};
    C(!gh_enemy202_move_bind_navigation(&move,&navigation)&&!gh_enemy202_move_bind_scene_jump(&move,&at,&bundle)&&
      !gh_enemy202_move_bind_opacity(&move,&opacity));
    gh_actor_motion_status result=gh_enemy202_move_00208be0(&move,actor,&player.view,elf,elf_bytes);
    if(result)fprintf(stderr,"R%03X EM0B stamp%u app%u Move pc%X stage%u\n",target,request.entry_number,request.appearance,move.frontier,move.stage);
    C(!result&&move.original_returned&&p[0x2f6]==1);
    if(request.appearance==5&&runtime==0x205)pair=0x1810;
    if(request.appearance==24)pair=runtime==0x21e?0x13f8:runtime==0x245?0xbcc:0x3f4;
    if(request.appearance==25)pair=0x43c;
    C(actor->motion.motion.motion.offset==word(em+pair));
    init->active_camera=prior;C(!gh_scene_at_units_release(&at));gh_scene_nearcheck_release(&navigation);
    C(!gh_game_title_player_release(&player));
   }
   C(!gh_enemy_actor_shutdown_native(actor)&&!init->enemy_top&&!init->enemy_last&&gh_collision_solid_units_empty(&solids)&&
     !gh_collision_pair_shapes_have_live(&pairs));free(actor);
   for(unsigned j=0;j<64;j++)C(effects->resources[j].kind!=0x72);
   entered++;exchanged+=(unsigned)changed;
  }
  C(entered==(target==0x300?21u:22u)&&shield_count==(target==0x300?2u:1u)&&exchanged==4u);
  /* These two authored initial21E deposits coexist in the real room. The
   * first R300 one is unexchanged, the second22F; both own the same bank72. */
  gh_enemy_actor *pair_actors=calloc(2,sizeof(*pair_actors));C(pair_actors);
  for(unsigned k=0;k<2;k++){
   const unsigned row=target==0x300?11+k:17+k;gh_enemy_request request;int spawn;int16_t saved_hp;
   C(!gh_enemy_request_from_room_00294ca0(&room,row,b.numeric_policy,&request,&spawn,&saved_hp,&pc)&&spawn&&request.dependency_kind==0x21e);
   gh_game_title_player *object=NULL;C(!gh_enemy_actor_enter_002905d0(pair_actors+k,&b,&request,0,0,&object)&&object&&pair_actors[k].final.complete);
  }
  unsigned refs=0;for(unsigned j=0;j<64;j++)if(effects->resources[j].kind==0x72)refs=effects->resources[j].references;C(refs==2);
  C(!gh_enemy_actor_shutdown_native(pair_actors));refs=0;
  for(unsigned j=0;j<64;j++)if(effects->resources[j].kind==0x72)refs=effects->resources[j].references;
  C(refs==1&&gh_enemy_entry_model_has_registered_resource(&pair_actors[1].entry.initialize.model.model));
  C(!gh_enemy_actor_shutdown_native(pair_actors+1));free(pair_actors);
  for(unsigned j=0;j<64;j++)C(effects->resources[j].kind!=0x72);
 }else if(heavy3){
  const unsigned row=target==0x300?14:target==0x304?15:0;
  gh_enemy_request request;int spawn;int16_t saved_hp;
  C(!gh_enemy_request_from_room_00294ca0(&room,row,b.numeric_policy,&request,&spawn,&saved_hp,&pc)&&spawn&&!saved_hp&&
    gh_enemy2a2_is_stage3_entry(&request,target));
  const gh_game_mt before=init->random;
  for(unsigned bad=0;bad<6;bad++){
   gh_enemy_request changed=request;uint16_t wrong_room=target;
   if(!bad)changed.flags^=1;if(bad==1)changed.appearance=10;if(bad==2)changed.dependency_flags=1;
   if(bad==3)changed.entry_number=63;if(bad==4)changed.dependency_kind=0x2a3;if(bad==5)wrong_room=0x303;
   C(!gh_enemy2a2_is_stage3_entry(&changed,wrong_room));
   work.room=wrong_room;gh_enemy_entry refused={0};int returned=1;
   C(gh_enemy_entry_prepare_2a2_002905d0(&refused,&b.entry,&changed,0,0,&returned)==GH_ACTOR_MODEL_UNSUPPORTED&&
      !returned&&!refused.published&&!refused.object.allocation.pointer&&!serial&&
      !memcmp(&before,&init->random,sizeof(before)));work.room=target;
  }
  gh_enemy2a2_virtual_init *heavy_init=NULL;gh_game_title_player *object=NULL;const gh_enemy_entry *entry=NULL;
  gh_enemy_entry *direct=NULL;gh_enemy2a2_virtual_init *call=NULL;
  if(target==0x305){
   C(gh_em_resources_00294ca0(&prefix,&rb)==GH_PLACE_UNSUPPORTED&&prefix.prefix_complete&&prefix.frontier==0x2905d0);
   gh_scene_placement_status status=gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail);
   if(status)fprintf(stderr,"R305 heavy status%d pc%X\n",status,pc);
   C(!status&&owner&&prefix.stage==9&&serial==1);
   object=init->enemy_actors[0];uint32_t handle=0;gh_enemy_ems_live live={0};
   C(object&&!gh_enemy_ems_handle_for_actor(owner,object,&handle)&&handle&&!gh_enemy_ems_live_at(owner,handle,&live)&&
     live.actor==object&&live.enemy2a2);
   heavy_init=live.enemy2a2;entry=live.model->enemy_entry;
  }else{
   direct=calloc(1,sizeof(*direct));call=calloc(1,sizeof(*call));C(direct&&call);int ready=0;
   C(!gh_enemy_entry_prepare_2a2_002905d0(direct,&b.entry,&request,0,0,&ready)&&ready&&direct->published);
   gh_enemy2a2_init_bindings ib={.work=&work,.pools=&pools,.packet_heap=heap,.fog=&fog,.cockpit=b.cockpit,
     .random=&init->random,.policy=b.entry.policy,.ik=b.ik};
   gh_enemy2a2_pose_bindings pb={.rate=b.canonical_rate,.actors=&actors,.atan_coeff=b.atan_coeff,
     .init=init,.shapes=b.shapes,.solids=&solids,.solid_heap=heap};int returned=0;
   C(!gh_enemy2a2_initialize_00284af8(call,&direct->object.view,&request,0,&direct->resource,&ib,&pb,&names,b.numeric_policy,&returned)&&returned==1);
   heavy_init=call;entry=direct;object=&direct->object;
  }
  C(entry&&heavy_init->final.complete&&heavy_init->prefix.model.model.ready&&
    heavy_init->prefix.motion_offset==word(heavy+0x28)&&heavy_init->prefix.sequence_offset==word(heavy+0x2c)&&
    word(object->view.bytes+0x2f4)==0x200&&word(object->view.bytes+0x548)==700u*0x10001u&&
    !object->view.bytes[0x531]&&word(object->view.bytes+0x1554)==request.flags&&serial==1);
  const gh_game_mt completed=init->random;
  if(owner){
   C(!gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail)&&serial==1&&
     !memcmp(&completed,&init->random,sizeof(completed))&&!gh_enemy_ems_release_native(&owner,&pc)&&!owner);
  }else{
   C(!gh_enemy2a2_release_native(call)&&!gh_enemy_entry_abort_prefix(direct));free(call);free(direct);
  }
  C(!init->enemy_top&&!init->enemy_last&&gh_collision_solid_units_empty(&solids)&&!gh_collision_pair_shapes_have_live(&pairs));
 }else if(bosses){
  static const unsigned deps[]={0x20b,0x208,0x21c},occ[]={2,1,0},initial[]={0x828,0x1560,0x10a8};
  gh_object_view source;gh_bundle_entry bank63,bank72,embedded;
  C(!gh_game_objects_find(objects,0x206,&source)&&
    !gh_enemy_resource_directory_entry(&source,0x1db0,"EFF",&bank63)&&bank63.size==91072&&
    !gh_enemy_resource_directory_entry(&source,0x10a4,"EFF",&bank72)&&bank72.size==5824&&
    !gh_enemy_resource_directory_entry(&source,0x1e64,"DAT",&embedded)&&embedded.size==7296);
  gh_object_view invalid_source=source;invalid_source.file_extent=0x1db0;
  gh_bundle_entry unchanged={0};C(gh_enemy_resource_directory_entry(&invalid_source,0x1db0,"EFF",&unchanged)==GH_ACTOR_MODEL_BOUNDS&&!unchanged.bytes);
  C(gh_enemy_resource_directory_entry(&source,0x1e64,"EFF",&unchanged)==GH_ACTOR_MODEL_BOUNDS&&!unchanged.bytes);
  for(unsigned i=0;i<3;i++){
   gh_enemy_request request;int spawn;int16_t hp;unsigned model=~0u;
   C(!gh_enemy_request_from_room_00294ca0(&room,i,b.numeric_policy,&request,&spawn,&hp,&pc)&&spawn&&!hp&&
     request.object_kind==0x206&&request.dependency_kind==deps[i]&&request.entry_number==i&&
     gh_enemy_is_cem00_placement(&request,target)&&
     !gh_enemy_model_occurrence_002ddea0(0x206,deps[i],&model)&&model==occ[i]);
   const gh_game_mt random=init->random;
   for(unsigned bad=0;bad<6;bad++){
    gh_enemy_request changed=request;uint16_t wrong_room=target;
    if(!bad)changed.flags^=0x10;if(bad==1)changed.appearance^=1;if(bad==2)changed.dependency_flags=1;
    if(bad==3)changed.dependency_kind=0x200;if(bad==4)changed.entry_number=3;if(bad==5)wrong_room=0x205;
    C(!gh_enemy_is_cem00_placement(&changed,wrong_room));
    work.room=wrong_room;gh_enemy_entry refused={0};int returned=1;
    C(gh_enemy_entry_002905d0(&refused,&b.entry,&changed,0,0,&returned)==GH_ACTOR_MODEL_UNSUPPORTED&&
      !returned&&!refused.published&&!refused.object.allocation.pointer&&!serial&&
      !memcmp(&random,&init->random,sizeof(random)));
    work.room=target;
   }
  }
  /* Competing real bundle bytes stop before the model. Retrying preserves the
   * completed resource acquisition, serial and all RNG words. */
  uint8_t *foreign63=malloc(bank63.size),*foreign72=malloc(bank72.size);C(foreign63&&foreign72);
  memcpy(foreign63,bank63.bytes,bank63.size);memcpy(foreign72,bank72.bytes,bank72.size);
  gh_effect_view other63={foreign63,bank63.size},other72={foreign72,bank72.size};
  C(!gh_game_effects_register_em06_00305758(effects,other63));
  C(gh_em_resources_00294ca0(&prefix,&rb)==GH_PLACE_UNSUPPORTED&&prefix.prefix_complete&&prefix.frontier==0x2905d0);
  C(gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail)==GH_PLACE_UNSUPPORTED&&
    owner&&pc==0x305908&&serial==1&&!prefix.spawn_cursor&&!word(init->enemies+0x55c));
  gh_game_mt paused=init->random;
  C(gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail)==GH_PLACE_UNSUPPORTED&&pc==0x305908&&
    serial==1&&!word(init->enemies+0x55c)&&!memcmp(&paused,&init->random,sizeof(paused)));
  C(!gh_game_effects_release_em06_00305778(effects,other63)&&!gh_game_effects_register_21a_00305758(effects,other72));
  gh_scene_placement_status status=gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail);
  if(status!=GH_PLACE_UNSUPPORTED||pc!=0x305908)fprintf(stderr,"R203 second bank status%d pc%X cursor%u serial%u\n",status,pc,prefix.spawn_cursor,serial);
  C(status==GH_PLACE_UNSUPPORTED&&pc==0x305908&&prefix.spawn_cursor==2&&serial==3&&word(init->enemies+0x55c)==2);
  unsigned refs63=0;for(unsigned i=0;i<64;i++)if(effects->resources[i].kind==0x63)refs63=effects->resources[i].references;
  C(refs63==3);paused=init->random;
  C(gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail)==GH_PLACE_UNSUPPORTED&&pc==0x305908&&
    prefix.spawn_cursor==2&&serial==3&&word(init->enemies+0x55c)==2&&!memcmp(&paused,&init->random,sizeof(paused)));
  refs63=0;for(unsigned i=0;i<64;i++)if(effects->resources[i].kind==0x63)refs63=effects->resources[i].references;C(refs63==3);
  C(!gh_game_effects_release_21a_00305778(effects,other72));
  status=gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail);
  if(status)fprintf(stderr,"R203 final status%d pc%X cursor%u serial%u\n",status,pc,prefix.spawn_cursor,serial);
  C(!status&&owner&&prefix.stage==9&&prefix.spawn_cursor==3&&serial==4&&word(init->enemies+0x55c)==3);
  gh_object_view registered;C(!gh_game_objects_find(objects,0x367,&registered)&&registered.bytes==embedded.bytes&&
    registered.file_extent_known&&registered.file_extent==embedded.size);
  for(unsigned i=0;i<3;i++){
   gh_game_title_player *object=init->enemy_actors[i];uint32_t handle=0;gh_enemy_ems_live live={0};
   C(object&&!gh_enemy_ems_handle_for_actor(owner,object,&handle)&&handle&&!gh_enemy_ems_live_at(owner,handle,&live)&&
     live.actor==object&&live.enemy202&&live.enemy202->final.complete&&live.model->ready&&
     gh_enemy_entry_model_has_registered_resource(live.model));
   gh_enemy_actor *actor=live.enemy202;const uint8_t *p=object->view.bytes;
   C(actor->request.dependency_kind==deps[i]&&actor->entry.initialize.model.occurrence==occ[i]&&
     actor->motion.motion_offset==word(em+initial[i])&&actor->motion.sequence_offset==word(em+initial[i]+4)&&
     word(p+0x548)==830u*0x10001u&&p[0x17c1]==1&&p[0x622]==1&&
     word(p+0x110)==(i==2?0x3f828f5c:0x3f800000)&&word(p+0x118)==word(p+0x110)&&
     p[0x17b8]==2&&p[0x17b9]==3&&!p[0x17ba]&&p[0x17bb]==1&&!p[0x17bc]&&p[0x17bd]==2&&
     word(p+0x76c)==0x4019999a&&(word(p+0x16d4)&0x1000)&&p[0x531]==6&&!p[0x1868]&&p[0x616]==1&&
     init->enemy_r203_boss[i==0?1:i==1?0:2]==object&&
     actor->entry.initialize.effect_bank.bytes==bank63.bytes&&actor->entry.initialize.effect_bank.size==bank63.size);
   C(actor->entry.initialize.second_effect_bank.bytes==(i==2?bank72.bytes:NULL));
   if(!i)C(word(p+0x2f4)==0x100&&(word(p+0x16d0)&0x20000000u));
   else C(word(p+0x2f4)==0x01007400&&word(p+0x6d0)==(i==1?0x4009db23:0xc01e147b)&&
     word(p+0x6d4)==0x40900000&&word(p+0x6d8)==0xc1200000&&!word(p+0x6e0));
   const gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon(&actor->timers);
   if(i==2)C(held&&held->weapon&&held->weapon->kind==0x366&&held->attach_stage==5&&
     held->model.external_parent==live.model&&gh_enemy_entry_model_requests_weapon(live.model,0x366)&&
     held->weapon->object.view.bytes[0x2f5]==6);
   else C(!held);
   if(i==2){
    gh_enemy_weapon_init *runtime_held=gh_enemy_timers_held_weapon_runtime(&actor->timers);
    const uint32_t flags=actor->entry.request.flags;
    gh_game_mt random=init->random;uint8_t weapon_copy[GH_ENEMY_WEAPON_363_BYTES];
    memcpy(weapon_copy,held->weapon->object.view.bytes,sizeof(weapon_copy));
    actor->entry.request.flags^=8;
    C(gh_enemy_weapon_attach_0026ab20(runtime_held,&object->view,live.model,&actors,&scroll)==GH_ACTOR_MODEL_UNSUPPORTED&&
      runtime_held->attach_stage==5&&!memcmp(&random,&init->random,sizeof(random))&&
      !memcmp(weapon_copy,held->weapon->object.view.bytes,sizeof(weapon_copy)));
    actor->entry.request.flags=flags;
   }
   /* 42D2F0 is indexed from208: these three take2035CC and add a third
    * of the equipped/Heat bonus after their exceptional fixed base values. */
   uint8_t *copy=malloc(object->view.size);C(copy);memcpy(copy,p,object->view.size);
   const uint8_t equipped_count=saved[0x156];uint8_t equipped_bytes[6];memcpy(equipped_bytes,saved+0xa8,6);
   const uint32_t heat=word(init->heat+4);saved[0x156]=6;memset(saved+0xa8,1,6);put(init->heat+4,0x42f00000);
   static const unsigned bonuses[]={102,130,148,175,198,221,254,288};
   for(unsigned rank=1;rank<=8;rank++){
    object->view.bytes[0x186b]=(uint8_t)rank;
    gh_enemy_hp hp_test={0};C(gh_enemy_hp_initialize_00202b88(&hp_test,&actor->tail,b.numeric_policy)==GH_ACTOR_MODEL_UNSUPPORTED&&
       hp_test.equipped_count==6&&hp_test.hp==(rank==4?(i==0?1220u:i==1?1050u:1000u):(i==2&&rank==8)?1000u:800u)+bonuses[rank-1]);
    memcpy(object->view.bytes,copy,object->view.size);
   }
   saved[0x156]=equipped_count;memcpy(saved+0xa8,equipped_bytes,6);put(init->heat+4,heat);
   free(copy);
  }
  check_r203_bars(disc,elf,elf_bytes,owner,init,&work,&pools,&room,heap,save,&scenario);
  verify_r203_far_attack(owner,&b,&bundle,elf,elf_bytes);
  verify_r203_far_tail(disc,owner,&b,&bundle,&room,elf,elf_bytes);
  paused=init->random;
  C(!gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail)&&serial==4&&
    !memcmp(&paused,&init->random,sizeof(paused)));
  verify_r203_evade_fx(disc,owner,&b,&bundle,elf,elf_bytes);
  verify_r203_hold_fx(disc,owner,&b,&bundle,elf,elf_bytes);
  verify_r203_shield_receiver(disc,owner,&b);
  verify_r203_arrivals(disc,owner,&b,&bundle,elf,elf_bytes);
  C(!gh_enemy_ems_release_native(&owner,&pc)&&!owner&&!init->enemy_top&&!init->enemy_last&&
    !init->enemy_r203_boss[0]&&!init->enemy_r203_boss[1]&&!init->enemy_r203_boss[2]&&
    gh_collision_solid_units_empty(&solids)&&!gh_collision_pair_shapes_have_live(&pairs));
  for(unsigned i=0;i<64;i++)C(effects->resources[i].kind!=0x63&&effects->resources[i].kind!=0x72);
  C(!gh_game_objects_find(objects,0x367,&registered)&&registered.bytes==embedded.bytes);
  free(foreign63);free(foreign72);
 }else if(street){
  size_t wn;uint8_t *weapon=load(disc,"om/om68.dat",&wn);
  C(!gh_game_objects_add_pinned_001fece0(objects,0x368,weapon,wn,&added)&&added&&
   !gh_game_objects_set_file_extent(objects,0x368,weapon,wn));
  static const unsigned dep[]={0x229,0x228,0x21a,0x21a,0x21a,0x201};
  static const unsigned initial[]={0x648,0x98,0x10a8,0x10a8,0x1418,0x40c};
  gh_enemy_actor *entries=calloc(6,sizeof(*entries));C(entries);
  for(unsigned i=0;i<6;i++){
   gh_enemy_request request;int spawn;int16_t saved_hp;
   C(!gh_enemy_request_from_room_00294ca0(&room,i,b.numeric_policy,&request,&spawn,&saved_hp,&pc)&&
     spawn&&request.object_kind==0x201&&request.entry_number==i&&
     gh_enemy_is_cem00_placement(&request,target)&&!gh_enemy201_is_r200_entry(&request,target));
   gh_enemy_request invalid=request;invalid.appearance^=1;C(!gh_enemy_is_cem00_placement(&invalid,target));
   invalid=request;invalid.flags^=0x10;C(!gh_enemy_is_cem00_placement(&invalid,target));
   invalid=request;invalid.dependency_flags^=1;C(!gh_enemy_is_cem00_placement(&invalid,target));
   gh_enemy_actor *actor=entries+i;gh_game_title_player *published=NULL;
   gh_actor_motion_status status=gh_enemy_actor_enter_002905d0(actor,&b,&request,0,0,&published);
   if(status)fprintf(stderr,"R205 stamp%u pc%X stage%u status%d\n",i,actor->frontier,actor->stage,status);
   C(!status&&published==&actor->entry.object&&actor->final.complete);
   C(word(published->view.bytes+0x564)==dep[i]&&actor->motion.motion_offset==word(em+initial[i]));
   const gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon(&actor->timers);
   if(!i||i==2||i==3)C(held&&held->weapon&&held->weapon->kind==(!i?0x368:0x366)&&held->attach_stage==5);
   else C(!held);
  }
  for(unsigned i=6;i;i--)C(!gh_enemy_actor_shutdown_native(entries+i-1));
  free(entries);free(weapon);
  C(gh_collision_solid_units_empty(&solids)&&!gh_collision_pair_shapes_have_live(&pairs));
 }else if(arms){
  /* Stage 2 uses real EMS data and one shared cEm00 implementation. */
  static const unsigned dep[]={0x205,0x205,0x202,0x200,0x206},occ[]={2,2,1,0,4},hp[]={148,148,96,96,500};
  gh_enemy_actor *entries=calloc(5,sizeof(*entries));C(entries);
  for(unsigned i=0;i<5;i++){
   gh_enemy_request request;int spawn;int16_t saved_hp;unsigned model=~0u;
   C(!gh_enemy_request_from_room_00294ca0(&room,i+2,b.numeric_policy,&request,&spawn,&saved_hp,&pc)&&
    spawn&&request.object_kind==0x208&&request.entry_number==i+2&&request.dependency_kind==dep[i]&&
    gh_enemy_is_cem00_placement(&request,target)&&!gh_enemy_is_cem00_placement(&request,0x204)&&
    !gh_enemy_model_occurrence_002ddea0(0x208,dep[i],&model)&&model==occ[i]);
   gh_enemy_request invalid=request;invalid.appearance^=1;C(!gh_enemy_is_cem00_placement(&invalid,target));
   invalid=request;invalid.flags^=0x20000;C(!gh_enemy_is_cem00_placement(&invalid,target));
   invalid=request;invalid.dependency_flags=1;C(!gh_enemy_is_cem00_placement(&invalid,target));
   gh_game_title_player *published=NULL;gh_enemy_actor *actor=entries+i;
   gh_actor_motion_status status=gh_enemy_actor_enter_002905d0(actor,&b,&request,0,0,&published);
   if(status)fprintf(stderr,"R201 stamp%u pc%X stage%u status%d\n",i+2,actor->frontier,actor->stage,status);
   C(!status&&published==&actor->entry.object&&actor->final.complete);
   const uint8_t *p=published->view.bytes;
   C(word(p+0x564)==dep[i]&&word(p+0x2f4)==(i<2?0x7c00:0x100)&&
     word(p+0x548)==hp[i]*0x10001u&&p[0x622]==(i==4));
   if(i<2||i==4)C(word(p+0x110)==0x3f800000&&p[0x17b8]==2&&p[0x17b9]==2&&
     !p[0x17ba]&&p[0x17bb]==1&&!p[0x17bc]&&p[0x17bd]==(i==4?2:1));
  }
  for(unsigned i=5;i;i--)C(!gh_enemy_actor_shutdown_native(entries+i-1));
  free(entries);
  C(gh_collision_solid_units_empty(&solids)&&!gh_collision_pair_shapes_have_live(&pairs));
 }else{
 const gh_game_mt before=init->random;
 C(!gh_em_resources_00294ca0(&prefix,&rb)&&prefix.prefix_complete&&prefix.stage==9&&!serial);
 C(!gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail)&&owner&&!serial&&
  !init->enemy_top&&!memcmp(&before,&init->random,sizeof(before)));
 gh_enemy_ems_set_call call={0};gh_game_title_player *object=NULL;
 const uint8_t batch_stamps[]={0x0d,0,3,4,5,6,7};gh_enemy_ems_live batch[7]={0};
 for(unsigned i=0;i<7;i++){
  gh_enemy_ems_set_call set={0};gh_game_title_player *actor=NULL;
  gh_scene_placement_status status=gh_enemy_ems_set_002952d0(owner,&set,batch_stamps[i],&actor,&pc);
  if(status)fprintf(stderr,"R204 batch stamp%u status%d pc%X stage%u serial%u\n",batch_stamps[i],status,pc,set.stage,serial);
  C(!status&&actor&&set.stage==2);uint32_t handle;
  C(!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,batch+i)&&batch[i].actor==actor);
  if(!i)C(batch[i].enemy2a2&&batch[i].enemy2a2->final.complete&&word(actor->view.bytes+0x2f4)==0x600&&
    batch[i].enemy2a2->prefix.motion_offset==word(heavy+0x120));
  else C(batch[i].enemy202&&batch[i].enemy202->final.complete);
  if(i>=1&&i<=3){
   const gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon(&batch[i].enemy202->timers);
   C(held&&held->weapon&&held->weapon->kind==0x3b7&&held->attach_stage==5&&
     word(held->weapon->object.view.bytes+0x668)==40&&held->model.external_parent==batch[i].model&&
     gh_enemy_entry_model_requests_weapon(batch[i].model,0x3b7));
   uint8_t weapon_before[GH_ENEMY_WEAPON_363_BYTES];memcpy(weapon_before,held->weapon->object.view.bytes,sizeof(weapon_before));
   gh_enemy_entry *e=&batch[i].enemy202->entry;const gh_enemy_request expected=e->request;
   const gh_object_view resource=e->resource;gh_title_player_view copied=actor->view;
   const gh_game_mt rng=init->random;
   for(unsigned bad=0;bad<4;bad++){
    if(!bad)e->request.flags^=0x20;if(bad==1)e->resource.source.generation++;
    if(bad==2)e->request.dependency_flags=1;
    const gh_event_weapon_attachment a={&held->weapon->object.view,(gh_actor_model *)&held->model,
      bad==3?&copied:&actor->view,batch[i].model,(int32_t)held->model.external_parent_index};
    uint8_t attach=5;
    C(gh_om_weapon_bind_0026ab20(&a,0x3b7,held,&actors,&scroll,GH_STATIC_BINARY32_REFERENCE,&attach,&pc)==GH_ACTOR_MODEL_ARGUMENT&&
      attach==5&&!memcmp(weapon_before,held->weapon->object.view.bytes,sizeof(weapon_before))&&
      !memcmp(&rng,&init->random,sizeof(rng)));
    e->request=expected;e->resource=resource;
   }
   gh_effect_release_bindings release={.effects=effects,.esp=esp,.esp_bytes=0x100180,
      .emitters=emit,.emitter_bytes=0x26060};
   gh_enemy_weapon_init *runtime=gh_enemy_timers_held_weapon_runtime(&batch[i].enemy202->timers);
   C(runtime==held);
   /* Check the same 3B7 attachment at idle and during approach.
    * Keep its registered EMS placement intact while changing only Work.room. */
   for (unsigned approach = 0; approach <= 1; approach++) {
     const unsigned row = approach ? 0x4f4 : 0x44c;
     gh_enemy_actor *armed = batch[i].enemy202;
     gh_actor_motion *motion = &armed->motion.motion;
     gh_actor_model *model = batch[i].model;
     uint8_t *p = actor->view.bytes;
     uint8_t *saved = malloc(actor->view.size), *parts = malloc(model->part_count * 0x220);
     C(saved && parts);
     memcpy(saved, p, actor->view.size);
     for (unsigned j = 0; j < model->part_count; j++)
       memcpy(parts + j * 0x220, model->parts[j].bytes, 0x220);
     const gh_actor_motion old_motion = *motion;
     const gh_actor_model old_model = *model;
     const gh_object_view weapon_resource = runtime->weapon->resource;
     const unsigned original_room = work.room;
     const gh_game_mt before_choice = init->random;
     C(motion->b.ik_globals && motion->b.ik_globals->initialized && motion->b.ik_globals == armed->b.ik);
     const unsigned mirror = p[0x17c3];
     C(mirror <= 1);
     /* Keep the same registered objects through the bind and the full sample.
     * A location change must not change the selected weapon animation. */
     work.room = 0x408;
     const uint8_t *r = e->resource.bytes;
     gh_actor_motion_call idle = {0};
     C(!gh_actor_motion_call_open_parameters_002a8578(
           &idle, motion, &motion->b, word(r + row), word(r + row + 4), 0, 10, (uint16_t)(2 * mirror), 1) &&
       !gh_actor_motion_call_step_002a8578(&idle) && idle.complete);
     put(p + 0x430, 0);
     put(p + 0x5a8, 0x3f800000);
     int ended = 0;
     const gh_actor_motion_status sampled =
         gh_actor_motion_step_00157c18(motion, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
     if (sampled)
       fprintf(stderr, "Armed idle sample status%d pc%X\n", sampled, pc);
     C(!sampled && !ended && gh_actor_motion_completed_sample(motion, &ended));
     put(p + 0x2f4, approach ? 0x10600u : 0x10000u);
     gh_enemy202_move choice = {
         .enemy = armed,
         .runtime = {e, &armed->b, &armed->nodes, &armed->hitareas, motion, &armed->timers},
         .pending_ai_pc = approach ? 0x213710 : 0x211c08,
         .substate67_stage = approach ? 79 : 46,.elf=elf,.elf_bytes=elf_bytes};
     C(gh_enemy_equipped_locomotion_choice(&choice, p));
     work.room = original_room;
     C(gh_enemy_equipped_locomotion_choice(&choice, p));
     gh_enemy_entry copied_entry = *e;
     choice.runtime.entry = &copied_entry;
     C(!gh_enemy_equipped_locomotion_choice(&choice, p));
     choice.runtime.entry = e;
     motion->sequence_pending = 1;
     C(!gh_enemy_equipped_locomotion_choice(&choice, p));
     motion->sequence_pending = 0;
     const uint32_t sample = word(p + 0x41c);
     put(p + 0x41c, sample ^ 1u);
     C(!gh_enemy_equipped_locomotion_choice(&choice, p));
     put(p + 0x41c, sample);
     choice.substate67_stage = 45;
     C(!gh_enemy_equipped_locomotion_choice(&choice, p));
     choice.substate67_stage = approach ? 79 : 46;
     const uint32_t next_sample = word(p + 0x430);
     put(p + 0x430, next_sample ^ 1u);
     C(!gh_enemy_equipped_locomotion_choice(&choice, p));
     put(p + 0x430, next_sample);
     const unsigned hand_part = runtime->model.external_parent_index;
     runtime->model.external_parent_index = mirror ? 16u : 10u;
     C(!gh_enemy_equipped_locomotion_choice(&choice, p));
     runtime->model.external_parent_index = hand_part;
     C(!runtime->weapon->loose_source_handle && !runtime->weapon->loose_model);
     runtime->weapon->loose_source_handle = e->handle;
     C(!gh_enemy_equipped_locomotion_choice(&choice, p));
     runtime->weapon->loose_source_handle = 0;
     runtime->weapon->loose_model = &runtime->model;
     C(!gh_enemy_equipped_locomotion_choice(&choice, p));
     runtime->weapon->loose_model = NULL;
     runtime->weapon->resource.source.generation++;
     C(!gh_enemy_equipped_locomotion_choice(&choice, p));
     runtime->weapon->resource = weapon_resource;
     motion->original_call.candidate_offset++;
     C(!gh_enemy_equipped_locomotion_choice(&choice, p));
     motion->original_call.candidate_offset--;
     C(gh_enemy_equipped_locomotion_choice(&choice, p) &&
       !memcmp(&before_choice, &init->random, sizeof(before_choice)));
     if (!approach && i == 1) {
       gh_game_title_player wait_player = {0};
       int present = 0;
       C(!gh_game_player_construct_00312f00(&wait_player, &pools, &work, &present) && present);
       put(wait_player.view.bytes + 0x548, 0x00640064);
       memcpy(wait_player.view.alias_f0, actor->view.alias_f0, 12);
       const float *saved_rate = armed->b.canonical_rate;
       for (unsigned six_c = 0; six_c < 2; six_c++) {
         const uint32_t wait_pc = six_c ? 0x23c620u : 0x23b968u;
         put(p + 0x2f4, six_c ? 0x6c00u : 0x6b00u);
         put(p + 0x16d4, 0);
         put(p + 0x5a8, 0x3f800000);
         gh_enemy_wait_plan plan = {0};
         C(gh_enemy_wait_plan_for(elf, elf_bytes, word(p + 0x564), six_c, 0, word(p + 0x16d4), &plan) &&
           !plan.frame_byte && !plan.child_slot);
         gh_game_mt expected_random = init->random;
         uint32_t first = 0, second = 0;
         if (plan.count > 1) {
           C(!gh_game_mt_next_0030f348(&expected_random, &first));
           if (plan.gate && (first & 1u))
             C(!gh_game_mt_next_0030f348(&expected_random, &second));
         }
         const gh_game_mt before_wait = init->random;
         uint8_t *before_raw = malloc(actor->view.size);
         C(before_raw);
         memcpy(before_raw, p, actor->view.size);
         const gh_actor_motion before_motion = *motion;
         /* Every invalid native hand must stop before the table's draw. */
         for (unsigned bad = 0; bad < 3; bad++) {
           const unsigned attach = runtime->attach_stage;
           gh_actor_model *parent = runtime->parent_model;
           if (bad == 0)
             runtime->weapon->resource.source.generation++;
           if (bad == 1)
             runtime->attach_stage = 4;
           if (bad == 2)
             runtime->parent_model = NULL;
           gh_enemy202_move denied = {.stage = 10, .pending_ai_pc = wait_pc};
           C(gh_enemy202_move_00208be0(&denied, armed, &wait_player.view, elf, elf_bytes) ==
                 GH_ACTOR_MOTION_UNSUPPORTED &&
             denied.frontier == wait_pc && !denied.substate67_motion.active &&
             !memcmp(before_raw, p, actor->view.size) &&
             !memcmp(&before_motion, motion, sizeof(before_motion)) &&
             !memcmp(&before_wait, &init->random, sizeof(before_wait)));
           runtime->weapon->resource = weapon_resource;
           runtime->attach_stage = attach;
           runtime->parent_model = parent;
         }
         armed->b.canonical_rate = NULL;
         gh_enemy202_move wait = {.stage = 10, .pending_ai_pc = wait_pc};
         C(gh_enemy202_move_00208be0(&wait, armed, &wait_player.view, elf, elf_bytes) ==
               GH_ACTOR_MOTION_UNSUPPORTED &&
           wait.frontier == 0x157c18 && wait.substate67_stage == 104 &&
           wait.substate67_phase == (six_c ? 0x6cu : 0x6bu) && wait.reaction_resource_offset == 0x3e4 &&
           wait.substate67_motion.complete && motion->original_call.complete &&
           motion->original_call.release_previous && motion->motion.offset == word(r + 0x3e4) &&
           motion->sequence_offset == word(r + 0x3e8) && !motion->start_frame_bits &&
           motion->blend_frames == 10 && motion->flags == 2u * mirror && p[0x2f6] == 1 &&
           !memcmp(&expected_random, &init->random, sizeof(expected_random)));
         memcpy(before_raw, p, actor->view.size);
         const gh_actor_motion paused = *motion;
         for (unsigned retry = 0; retry < 2; retry++)
           C(gh_enemy202_move_00208be0(&wait, armed, &wait_player.view, elf, elf_bytes) ==
                 GH_ACTOR_MOTION_UNSUPPORTED &&
             wait.frontier == 0x157c18 && wait.substate67_stage == 104 &&
             !memcmp(before_raw, p, actor->view.size) && !memcmp(&paused, motion, sizeof(paused)) &&
             !memcmp(&expected_random, &init->random, sizeof(expected_random)));
         /* Recheck ownership on a pending call too; no extra selection occurs. */
         runtime->weapon->resource.source.generation++;
         C(gh_enemy202_move_00208be0(&wait, armed, &wait_player.view, elf, elf_bytes) ==
               GH_ACTOR_MOTION_UNSUPPORTED &&
           wait.frontier == wait_pc && !memcmp(before_raw, p, actor->view.size) &&
           !memcmp(&paused, motion, sizeof(paused)) &&
           !memcmp(&expected_random, &init->random, sizeof(expected_random)));
         runtime->weapon->resource = weapon_resource;
         armed->b.canonical_rate = saved_rate;
         const uint32_t before_endpoint = word(p + 0x430);
         (void)gh_enemy202_move_00208be0(&wait, armed, &wait_player.view, elf, elf_bytes);
         int ended_wait = 0;
         C(wait.substate67_stage != 104 && word(p + 0x430) != before_endpoint &&
           gh_actor_motion_completed_sample(motion, &ended_wait) &&
           motion->motion.offset == word(r + 0x3e4) && motion->sequence_offset == word(r + 0x3e8) &&
           wait.substate67_phase == (six_c ? 0x6cu : 0x6bu));
         /* Restore the isolated wait experiment before the next selector test. */
         init->random = before_wait;
         free(before_raw);
       }
       /* The preceding waits really issued 3E4. Start two new destinations
        * from different original tables with the same attached lighter.
        * Pause after 2193B0 and resume through the retained activation. */
       for (unsigned pass = 0; pass < 2; ++pass) {
         put(p + 0x2f4, 0x1300);
         put(p + 0x16c4, pass ? 1 : 6);
         put(p + 0x16c0, 0x42000000);
         put(p + 0x5a8, 0x3f800000);
         memcpy(p + 0x16a0, actor->view.alias_f0, 12);
         memcpy(p + 0x16b0, actor->view.alias_f0, 12);
         put(p + 0x104, 0);
         armed->b.canonical_rate = NULL;
         gh_enemy202_move walk = {.stage = 10, .pending_ai_pc = 0x20fa64};
         const gh_actor_motion_status result =
             gh_enemy202_move_00208be0(&walk, armed, &wait_player.view, elf, elf_bytes);
         if (walk.frontier != 0x157c18)
           fprintf(stderr, "Held destination pass%u rc%u pc%X ai%X stage%u state%X dep%X\n", pass, result,
                   walk.frontier, walk.pending_ai_pc, walk.substate67_stage, word(p + 0x2f4),
                   word(p + 0x564));
         C(result == GH_ACTOR_MOTION_UNSUPPORTED && walk.frontier == 0x157c18 &&
           walk.pending_ai_pc == 0x218c48 && walk.substate67_stage == 96 &&
           walk.substate67_motion.complete && motion->original_call.complete &&
           motion->original_call.release_previous && motion->motion.offset == word(r + 0x4f4) &&
           motion->sequence_offset == word(r + 0x4f8) && motion->blend_frames == 10 &&
           motion->flags == 2u * mirror && word(p + 0x5f0) == 90);
         const gh_game_mt paused_random = init->random;
         const uint32_t t = word(p + 0x430);
         for (unsigned bad = 0; bad < 2; ++bad) {
           if (bad)
             motion->original_call.candidate_offset++;
           else
             runtime->weapon->resource.source.generation++;
           C(gh_enemy202_move_00208be0(&walk, armed, &wait_player.view, elf, elf_bytes) ==
                 GH_ACTOR_MOTION_UNSUPPORTED &&
             walk.frontier == (bad ? 0x218c48u : 0x219360u) && walk.substate67_stage == 96 &&
             word(p + 0x430) == t && !memcmp(&init->random, &paused_random, sizeof(paused_random)));
           if (bad)
             motion->original_call.candidate_offset--;
           else
             runtime->weapon->resource = weapon_resource;
         }
         armed->b.canonical_rate = saved_rate;
         (void)gh_enemy202_move_00208be0(&walk, armed, &wait_player.view, elf, elf_bytes);
         int ended_walk = 0;
         C(walk.substate67_stage != 96 && word(p + 0x430) != t &&
           gh_actor_motion_completed_sample(motion, &ended_walk) &&
           motion->motion.offset == word(r + 0x4f4) && motion->sequence_offset == word(r + 0x4f8));
       }
       armed->b.canonical_rate = saved_rate;
       C(!gh_game_title_player_release(&wait_player));
       init->random = before_choice;
     }
     memcpy(p, saved, actor->view.size);
     for (unsigned j = 0; j < model->part_count; j++)
       memcpy(model->parts[j].bytes, parts + j * 0x220, 0x220);
     *model = old_model;
     *motion = old_motion;
     work.room = original_room;
     C(!memcmp(p, saved, actor->view.size) &&
       !memcmp(weapon_before, runtime->weapon->object.view.bytes, sizeof(weapon_before)) &&
       !memcmp(&before_choice, &init->random, sizeof(before_choice)));
     printf("PASS equipped selector 3B7 row%X room-independent, stale samples and owners rejected\n", row);
     free(parts);
     free(saved);
   }
   for(unsigned step=0;step<2;step++){
    gh_enemy_other_move move={0};
    C(!gh_enemy363_move_001c9860(&move,runtime,stage2_release_weapon_effect,&release)&&
      move.original_returned&&word(runtime->weapon->object.view.bytes+0x2f4)==0x10100&&
      runtime->model.external_parent==batch[i].model);
   }
  }
  gh_game_mt retry=init->random;gh_game_title_player *same=NULL;const unsigned serial_before=serial;
  C(!gh_enemy_ems_set_002952d0(owner,&set,batch_stamps[i],&same,&pc)&&same==actor&&serial==serial_before&&
    !memcmp(&retry,&init->random,sizeof(retry)));
  if(i==6){call=set;object=actor;}
 }
 C(object&&call.stage==2&&serial==10);
 uint32_t handle=0;gh_enemy_ems_live live;
 C(!gh_enemy_ems_handle_for_actor(owner,object,&handle)&&handle&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202&&
  live.physical_row==6&&live.enemy202->final.complete&&live.enemy202->entry.initialize.model.occurrence==3&&
  gh_enemy_entry_model_has_registered_resource(live.model)&&word(object->view.bytes+0x2f4)==0x100);
 C(word(object->view.bytes+0x1644)==0x54000000u&&word(object->view.bytes+0x564)==0x20c&&
  word(object->view.bytes+0x110)==0x3f800000&&live.enemy202->hp.hp==192&&
  live.enemy202->motion.motion.motion.offset==word(em+0x1eac));
 /* Exercise the real R204 native Move, starting from original SetEm output. */
 gh_game_title_player target={0};int present=0;C(!gh_game_player_construct_00312f00(&target,&pools,&work,&present)&&present);
 put(target.view.bytes+0x548,0x00640064);put(target.view.bytes+0x574,2);
 float xyz[3];memcpy(xyz,object->view.alias_f0,12);xyz[2]+=3;
 memcpy(target.view.alias_f0,xyz,12);memcpy(target.view.bytes+0x630,xyz,12);
 gh_bundle_entry pfd;gh_scene_nearcheck navigation={0};
 C(!gh_bundle_find(&bundle,"PFD",0,&pfd)&&!gh_scene_nearcheck_bind_0031c1d0(&navigation,&pfd));
 gh_scene_at_manager at={0};C(!gh_scene_at_initialize_units_002c0f90(&at,&bundle,heap,0x204,1));
 gh_game_pl_camera camera={0};gh_game_camera *prior_camera=init->active_camera;
 C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=camera.identity;
 memcpy(camera.fields+0x200,object->view.alias_f0,12);memcpy(camera.fields+0x210,xyz,12);
 gh_object_opacity_environment opacity={init,&camera,&target.view,1};
 for(unsigned step=0;step<4;step++){
  gh_enemy202_move move={0};C(!gh_enemy202_move_bind_navigation(&move,&navigation)&&!gh_enemy202_move_bind_scene_jump(&move,&at,&bundle)&&
    !gh_enemy202_move_bind_opacity(&move,&opacity));
  gh_actor_motion_status result=gh_enemy202_move_00208be0(&move,live.enemy202,&target.view,elf,elf_bytes);
  if(result)fprintf(stderr,"R204 default Move step%u pc%X\n",step,move.frontier);
  C(!result&&move.original_returned&&word(object->view.bytes+0x2f4)==0x10100u&&
    !(word(object->view.bytes+0x16d0)&0x20000000u));
 }
 init->active_camera=prior_camera;C(!gh_scene_at_units_release(&at));gh_scene_nearcheck_release(&navigation);C(!gh_game_title_player_release(&target));
 const gh_game_mt after=init->random;gh_game_title_player *again=NULL;
 C(!gh_enemy_ems_set_002952d0(owner,&call,7,&again,&pc)&&again==object&&serial==10&&
  !memcmp(&after,&init->random,sizeof(after)));
 C(gh_enemy_ems_set_002952d0(owner,&call,8,&again,&pc)==GH_PLACE_BUSY&&!again&&serial==10);
 /* Original295EE0 writes531 on both native classes. 295CE8 resolves the
  * actual virtual: cEm00 starts, cEm2A2's28FE48 leaves bytes untouched. */
 const gh_game_mt control_random=init->random;
 for(unsigned i=0;i<7;i++){
  C(!gh_enemy_ems_set_stamp_radar_type_00295ee0(owner,init,batch_stamps[i],4,&pc)&&batch[i].actor->view.bytes[0x531]==4);
  uint8_t heavy_before[GH_EM2A2_BYTES];if(!i)memcpy(heavy_before,batch[i].actor->view.bytes,sizeof(heavy_before));
  C(!gh_enemy_ems_start_stamp_action_00295ce8(owner,init,batch_stamps[i],&pc));
  if(!i)C(!memcmp(heavy_before,batch[i].actor->view.bytes,sizeof(heavy_before)));
  else C(word(batch[i].actor->view.bytes+0x16d0)&0x20000000u);
 }
 C(!memcmp(&control_random,&init->random,sizeof(control_random))&&
   !gh_enemy_ems_set_stamp_radar_type_00295ee0(owner,init,0xff,4,&pc)&&!pc);
 C(gh_enemy_ems_set_stamp_radar_type_00295ee0(NULL,init,0x0d,3,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&
   batch[0].actor->view.bytes[0x531]==4&&
   gh_enemy_ems_start_stamp_action_00295ce8(NULL,init,0x0d,&pc)==GH_ACTOR_MOTION_UNSUPPORTED);
 C(!gh_enemy_ems_set_stamp_radar_type_00295ee0(owner,init,0x0d,-1,&pc)&&batch[0].actor->view.bytes[0x531]==255&&
   !gh_enemy_ems_set_stamp_radar_type_00295ee0(owner,init,0x0d,4,&pc));
 const gh_enemy_request heavy_request=batch[0].model->enemy_entry->request;
 for(unsigned bad=0;bad<5;bad++){
  gh_enemy_request changed=heavy_request;if(!bad)changed.appearance=6;if(bad==1)changed.flags=1;
  if(bad==2)changed.entry_number=14;if(bad==3)changed.dependency_kind=0x2a3;if(bad==4)work.room=0x200;
  gh_enemy_entry refused={0};int ready=1;
  C(gh_enemy_entry_prepare_2a2_002905d0(&refused,&b.entry,&changed,0,0,&ready)==GH_ACTOR_MODEL_UNSUPPORTED&&
    !ready&&!refused.published&&!refused.object.allocation.pointer&&serial==10&&
    !memcmp(&control_random,&init->random,sizeof(control_random)));
  work.room=0x204;
 }
 const gh_enemy_request original=live.enemy202->request;
 for(unsigned bad=0;bad<7;bad++){
  gh_enemy_request changed=original;uint16_t target=0x204;
  if(!bad)target=0x200;if(bad==1)changed.object_kind=0x201;if(bad==2)changed.flags|=0x80000000u;
  if(bad==3)changed.dependency_kind=0x200;if(bad==4)changed.appearance=1;
  if(bad==5)changed.entry_number=63;if(bad==6)changed.dependency_flags=1;
  C(!gh_enemy205_is_r204_entry(&changed,target));
  work.room=target;gh_enemy_entry refused={0};int returned=1;
  C(gh_enemy_entry_002905d0(&refused,&b.entry,&changed,0,0,&returned)==GH_ACTOR_MODEL_UNSUPPORTED&&
    refused.frontier==0x2905d0&&!refused.published&&!refused.object.allocation.pointer&&!returned&&
    serial==10&&!memcmp(&after,&init->random,sizeof(after)));
  work.room=0x204;
 }
 /* Batch the same authored class through the shared real factory/model.
  * Equipment20 and shield8 retain their own unrecovered attachment boundary. */
 for(unsigned row=0;row<room.active[8];row++){
  const uint8_t *raw=room.active+12+row*24;if(raw[18]!=5)continue;
  int entered=0;for(unsigned i=0;i<7;i++)entered|=raw[19]==batch_stamps[i];if(entered)continue;
  const unsigned stamp=raw[19];C(!gh_enemy_set_data_flags_00295498(&room,(uint16_t)stamp,word(raw+8)&0x7fffffffu));
  gh_enemy_request request;int spawn;int16_t hp;
  C(!gh_enemy_request_from_room_00294ca0(&room,row,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&request,&spawn,&hp,&pc)&&spawn&&
    gh_enemy205_is_r204_entry(&request,0x204));
  gh_enemy_actor *actor=calloc(1,sizeof(*actor));C(actor);gh_game_title_player *published=NULL;
  gh_actor_motion_status result=gh_enemy_actor_enter_002905d0(actor,&b,&request,0,0,&published);
  if(result)fprintf(stderr,"R204 stamp%u result%d pc%X stage%u\n",stamp,result,actor->frontier,actor->stage);
  C(actor->entry.published&&gh_enemy_entry_model_has_registered_resource(&actor->entry.initialize.model.model));
  C(!result&&published==&actor->entry.object&&actor->final.complete);
  C(!gh_enemy_actor_shutdown_native(actor));free(actor);
 }
 C(!gh_enemy_ems_release_native(&owner,&pc)&&!owner&&gh_collision_solid_units_empty(&solids)&&!gh_collision_pair_shapes_have_live(&pairs));
 }
 free(elf); /* The published entries borrow the ELF through destruction. */
 C(!gh_collision_scroll_mutation_release(&scroll));gh_scene_ray_triangle_state_release(&actors);C(!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));
 gh_game_objects_destroy(objects);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 C(room_hash==hash(rd,rn)&&em_hash==hash(em,en)&&shield_hash==hash(shield,sn));
 free(init);free(effects);free(esp);free(emit);free(rd);free(em);free(core);free(heavy);free(scenery);free(aux);free(weapon_b7);free(shield);
 if(common3)printf("PASS original R%03X authored EM0B Init batch, runtime variants, exact appearance pairs/HP/scale/AI/72/embedded resources/shields/MTretry/teardown\n",target);
 else if(heavy3)printf("PASS original R%03X app0 heavy factory/fullvirtualInit/model/700HP/same-motion/scopedcleanup%s\n",target,target==0x305?" realEMS owner":" realEMS request");
 else if(bosses)puts("PASS original R203 EMS three EM06 elite actors, actual models/app12 offsets, dual-bank retry, OM367, shield366 and scoped teardown");
 else if(street)puts("PASS R205 opening six actors, 229/228 exchange, 368, two shields, both appearance-4 motion rows");
 else if(arms)puts("PASS original R201 EM08 five cEm00 actors, placement guards, model, HP, initial states and teardown");
 else puts("PASS original R204 same-owner SetEm D/0/3/4/5/6/7 with true heavy app7 and 3B7 attachments, Radar4/StartAction, idempotent retry; all twelve205 placements and cleanup");
}

#include "r206_ems_fixture.inc"
#include "r202_boss_entry_fixture.inc"
#include "r404_ems_fixture.inc"
#include "r400_ems_fixture.inc"
#ifdef GH_TEST_R607_AUDIO
#include "r607_recovery_audio_fixture.inc"
#endif
#include "stage6_cem00_entry_fixture.inc"
#include "stage5_cem00_entry_fixture.inc"
#ifdef GH_TEST_R402_MELEE
#include "r402_melee_audio_fixture.inc"
#endif
#include "r802_cem00_entry_fixture.inc"
#ifdef GH_TEST_MIXED_AUDIO
#include "mixed_audio_fixture.inc"
#endif
#include "mixed_cem00_entry_fixture.inc"
#include "r703_em1f_entry_fixture.inc"
#include "r704_em65_entry_fixture.inc"
#include "r605_em11_3b8_fixture.inc"
#include "r500_ems_fixture.inc"
#include "r402_ems_fixture.inc"
#include "later_heavy_entry_fixture.inc"
#include "later_emad_entry_fixture.inc"
#include "r408_ems_fixture.inc"

#include "r303_em78_fixture.inc"
#include "r302_em52_attack_voice_fixture.inc"
#include "r302_em52_fixture.inc"
#include "stage78_r805_r701_fixture.inc"
/* Some focused tests include these helpers and supply their own main.
 * Keep the renamed entry local so its unrelated room tests do not have
 * to be generated and optimized in every translation unit. */
#ifdef main
static inline
#endif
    int main(int argc, char **argv)
{
  C(argc == 2);
  gh_disc *disc;
  C(!gh_disc_open(argv[1], &disc));
  size_t roomBytes, emBytes, coreBytes;
  uint8_t *roomData = load(disc, "st1/r100.dat", &roomBytes), *emData = load(disc, "em/em02.dat", &emBytes),
          *coreData = load(disc, "etc/core_usa.bin", &coreBytes);
  size_t elfBytes = (size_t)gh_disc_boot_elf_size(disc);
  uint8_t *elf = malloc(elfBytes);
  C(elf && !gh_disc_read_boot_elf(disc, 0, elf, elfBytes));
  verify_stage78_native_entry_fixture(disc, elf, elfBytes, 0x805, 0x24f);
  verify_stage78_native_entry_fixture(disc, elf, elfBytes, 0x701, 0x21d);
  uint64_t roomHash = hash(roomData, roomBytes), emHash = hash(emData, emBytes),
           coreHash = hash(coreData, coreBytes);
  gh_bundle roomBundle, coreBundle;
  C(!gh_bundle_open(roomData, roomBytes, &roomBundle) && !gh_bundle_open(coreData, coreBytes, &coreBundle));
  gh_bundle_entry idd, ems;
  C(!gh_id_find_language_data(&coreBundle, &idd) && !gh_bundle_find(&roomBundle, "EMS", 0, &ems));
  gh_heap *heap;
  C(!gh_heap_create(64 * 1024 * 1024, &heap));
  gh_room_pools pools = {0};
  C(!gh_game_room_pools_initialize_002a5d80(&pools, &roomBundle, heap));
  gh_game_init_state *init = calloc(1, sizeof(*init));
  C(init);
  gh_game_init_state_initialize(init);
  uint32_t frontier;
  C(!gh_hitarea_objects_construct_001fde00(init, &frontier));
  gh_boot_work work = {0};
  work.room = 0x100;
  work.phase569 = 2;
  uint32_t seDisabled = 0x20000000;
  memcpy((uint8_t *)&work + 0x5e4, &seDisabled, 4);
  uint8_t saveBytes[GH_CORE_SAVE_BYTES];
  gh_core_save_view save = {saveBytes, sizeof(saveBytes)};
  C(!gh_core_save_system_init(save));
  uint8_t state = 0;
  float rate = 1;
  C(!gh_game_init_002a5b18(init, &work, &state, &rate, save));
  rate = 1;
  gh_id_state *ids = calloc(1, sizeof(*ids));
  C(ids && !gh_id_system_init_002acc70(ids, &idd));
  gh_id_runtime *runtime;
  C(!gh_id_runtime_create(ids, 1, &runtime) &&
    !gh_id_runtime_set_path_policy(runtime, GH_ID_PATH_REFERENCE_NEAREST));
  gh_game_cockpit *cockpit;
  C(!gh_game_cockpit_create(runtime, ids, &init->random, &cockpit) &&
    !gh_game_cockpit_initialize_00140c88(cockpit, save));
  gh_game_math_globals math = {0};
  C(!gh_game_math_globals_from_elf(&math, elf, elfBytes) &&
    !gh_game_math_static_initialize_003079c8(&math, &work, 1, 0xffff));
  gh_motion_ik_globals ik = {0};
  C(!gh_motion_ik_globals_from_elf(&ik, elf, elfBytes));
  gh_camera_envelope camera = {0};
  C(!gh_game_camera_envelope_from_elf(&camera, elf, elfBytes, &frontier));
  gh_enemy_node_names names = {0};
  C(!gh_enemy_node_names_from_elf(&names, elf, elfBytes));
  gh_game_world_light light = {0};
  C(!gh_game_world_light_construct_002d6d80(&light) &&
    !gh_game_world_light_initialize_with_heap_002d6f40(&light, &roomBundle, heap));
  gh_game_scene_tables actors = {0};
  C(!gh_scene_actors_0012e670(&actors, &roomBundle));
  gh_collision_pairs pairs = {0};
  C(!gh_collision_pairs_construct_002b8ae0(&pairs, heap) &&
    !gh_collision_pairs_initialize_002b8b50(&pairs));
  gh_game_collision_solids solids = {0};
  gh_game_collision_solids_reset_00134690(&solids);
  gh_stage_slots globalSlots = {0}, roomSlots = {0};
  gh_game_objects *global, *objects;
  C(!gh_game_objects_create(&globalSlots, 0, &global) && !gh_game_objects_create(&roomSlots, 1, &objects) &&
    !gh_stage_slots_reset(&globalSlots, heap) && !gh_stage_slots_reset(&roomSlots, heap));
  int added;
  C(!gh_game_objects_add_pinned_001fece0(objects, 0x202, emData, emBytes, &added) && added &&
    !gh_game_objects_set_file_extent(objects, 0x202, emData, emBytes));
  gh_game_prepare prepare = {0};
  uint8_t gameState = 0;
  C(!gh_game_prepare_002a5d40(&prepare, save, 0x100, &gameState));
  gh_room_state room;
  C(!gh_room_state_select_002bebc8(&prepare, 0x100, 0, &room));
  gh_em_scene_placements em = {0};
  int loaded;
  C(!gh_em_scene_load_native_00294b98(&em, &room, &ems, &work, 0, GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
                                      &loaded) &&
    loaded);
  gh_enemy_request request;
  int spawn;
  int16_t savedHP;
  C(!gh_enemy_request_from_room_00294ca0(&room, 0, GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE, &request, &spawn,
                                         &savedHP, &frontier) &&
    spawn && request.object_kind == 0x202 && request.dependency_kind == 0x20a && request.appearance == 3 &&
    request.flags == 0x4000000 && !savedHP);
  printf("actualR100first requestXYZ=%08x/%08x/%08x yaw=%08x\n", request.position_xyz[0],
         request.position_xyz[1], request.position_xyz[2], request.yaw_bits);
  uint8_t scenario = 0, serial = 255;
  gh_enemy_actor_bindings b = {.entry = {.boot_elf = elf, .boot_elf_bytes = elfBytes, .init = init,
                                         .pools = &pools,
                                         .global_objects = global,
                                         .room_objects = objects,
                                         .work = &work,
                                         .room_heap = heap,
                                         .packet_heap = heap,
                                         .fog_rgb = light.scalar + 4,
                                         .save = save,
                                         .scenario14 = &scenario,
                                         .factory_serial = &serial,
                                         .policy = GH_STATIC_BINARY32_REFERENCE},
                               .cockpit = cockpit,
                               .ik = &ik,
                               .actors = &actors,
                               .atan_coeff = camera.atan_coeff,
                               .canonical_rate = &rate,
                               .solids = &solids,
                               .default_heap = heap,
                               .node_names = &names,
                               .shapes = {&pairs, &math, GH_STATIC_BINARY32_REFERENCE},
                               .numeric_policy = GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE};
  gh_enemy_actor *enemy = calloc(1, sizeof(*enemy));
  C(enemy);
  gh_game_title_player *object = NULL;
  C(!fesetround(FE_TOWARDZERO));
  gh_actor_motion_status result = gh_enemy_actor_enter_002905d0(enemy, &b, &request, 0, 0, &object);
  printf("nativeEntry status%d frontier%08x stage%u original=%d\n", result, enemy->frontier, enemy->stage,
         object != NULL);
  C(!result && object == &enemy->entry.object && enemy->stage == 13 && enemy->final.complete &&
    fegetround() == FE_TOWARDZERO && serial == 0 && init->enemy_actors[0] == object &&
    enemy->entry.initialize.model.model.part_count == 31 &&
    enemy->entry.initialize.model.model.script.mesh_count == 13);
  C(enemy->entry.initialize.model.model.enemy_entry == &enemy->entry &&
    !gh_enemy_entry_model_is_r200(&enemy->entry.initialize.model.model));
  C(!gh_enemy_apply_saved_vitality_00294f34(object, savedHP));
  gh_game_mt after = init->random;
  C(!gh_enemy_actor_enter_002905d0(enemy, &b, &request, 0, 0, &object) &&
    !memcmp(&after, &init->random, sizeof(after)) && serial == 0);
  gh_enemy_request other = request;
  other.entry_number++;
  C(gh_enemy_actor_enter_002905d0(enemy, &b, &other, 0, 0, &object) == GH_ACTOR_MOTION_BUSY && !object);
  gh_bundle_entry pfd;
  C(!gh_bundle_find(&roomBundle, "PFD", 0, &pfd));
  gh_scene_nearcheck navigation = {0};
  C(!gh_scene_nearcheck_bind_0031c1d0(&navigation, &pfd));
#ifdef GH_TEST_R500_EMA2_PCM
 if(0)
#endif
 verify_move(enemy,elf,elfBytes,&navigation,disc);
 gh_scene_nearcheck_release(&navigation);
 gh_actor_model *shutdown_model=&enemy->entry.initialize.model.model;
 C(!gh_actor_model_sound_borrow(shutdown_model));
 const uint32_t shutdown_handle=enemy->entry.handle;
 C(gh_enemy_actor_shutdown_native(enemy)==GH_ACTOR_MOTION_BUSY&&
   enemy->entry.handle==shutdown_handle&&enemy->entry.published&&shutdown_model->ready&&
   shutdown_model->sound_borrowers==1);
 C(!gh_actor_model_sound_return(shutdown_model));
 C(!gh_enemy_actor_shutdown_native(enemy)&&!init->enemy_top&&!init->enemy_last&&gh_collision_solid_units_empty(&solids)&&!gh_collision_pair_shapes_have_live(&pairs));free(enemy);C(!fesetround(FE_TONEAREST));
#ifdef GH_TEST_R500_EMA2_PCM
 verify_r500_ems_entry(disc,&b);
 goto r500_drinking_voice_cleanup;
#endif
 verify_r200_sound_owner(disc);
 verify_r202_boss_entry(disc,&b);
 for(r202_ai_case=0;r202_ai_case<3;++r202_ai_case)verify_r202_boss_entry(disc,&b);r202_ai_case=-1;
 verify_stage6_cem00_entries(disc,&b);
 verify_stage5_cem00_entries(disc,&b);
 verify_r802_cem00_entries(disc,&b);
 verify_mixed_cem00_entries(disc,&b);
  verify_r703_em1f_entry(disc, &b);
  verify_r704_em65_entry(disc, &b);
 verify_r605_em11_child(disc,&b);
 verify_r206_ems_entry(disc,&b);
 verify_r402_ems_entry(disc, &b);
 verify_later_heavy_entry(disc, &b, 0x402);
 verify_later_heavy_entry(disc, &b, 0x606);
 verify_later_heavy_entry(disc, &b, 0x701);
 verify_later_heavy_entry(disc,&b,0x501); verify_later_heavy_entry(disc,&b,0x503); verify_later_heavy_entry(disc,&b,0x508);
 verify_later_heavy_entry(disc,&b,0x600);verify_later_heavy_entry(disc,&b,0x601);
 later_special_kind=0x231;verify_later_heavy_entry(disc,&b,0x600);later_special_kind=0x230;verify_later_heavy_entry(disc,&b,0x608);later_special_kind=0;
 for (unsigned offer = 0; offer < 4; offer++) {
   static const unsigned kinds[] = {0x3c1, 0x3c8, 0x3d0, 0x3d1};
   later_heavy_offer_kind = kinds[offer];
   verify_later_heavy_entry(disc, &b, 0x503);
 }
 later_heavy_offer_kind = 0;
 verify_later_emad_entry(disc, &b, 0x607, 0);
 verify_later_emad_entry(disc, &b, 0x607, 1);
 verify_later_emad_entry(disc, &b, 0x701, 0);
 verify_later_emad_entry(disc, &b, 0x701, 1);
 verify_later_emad_entry(disc, &b, 0x503, 0);
 verify_later_emad_entry(disc, &b, 0x503, 1);
 verify_later_emad_entry(disc, &b, 0x802, 0);
 verify_later_emad_entry(disc, &b, 0x802, 1);
 verify_stage4_em0a(disc, &b, 0x405);
 verify_stage4_em0a(disc, &b, 0x408);
 verify_r500_ems_entry(disc, &b);
 verify_r400_ems_entry(disc, &b);
 verify_r404_ems_entry(disc, &b);
 check_r302_em52(disc, elf, elfBytes);
 check_r303_em78(disc, elf, elfBytes);
 verify_stage2_entry(disc,&b,0x201,0);
 verify_stage2_entry(disc,&b,0x204,0);
 verify_stage2_entry(disc,&b,0x205,0);
 verify_stage2_entry(disc,&b,0x203,0);
 verify_stage2_entry(disc,&b,0x300,0);
 verify_stage2_entry(disc,&b,0x304,0);
 verify_stage2_entry(disc,&b,0x305,0);
 verify_stage2_entry(disc,&b,0x300,1);
 verify_stage2_entry(disc,&b,0x304,1);
#ifdef GH_TEST_R500_EMA2_PCM
r500_drinking_voice_cleanup:
#endif
 gh_scene_ray_triangle_state_release(&actors);C(!gh_game_object_pool_release_001fdfa8(init,&frontier)&&!gh_collision_pairs_release(&pairs));C(!gh_game_cockpit_destroy(cockpit));gh_id_runtime_destroy(runtime);free(ids);gh_game_objects_destroy(objects);gh_game_objects_destroy(global);C(!gh_game_world_light_release_presets(&light)&&!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));C(roomHash==hash(roomData,roomBytes)&&emHash==hash(emData,emBytes)&&coreHash==hash(coreData,coreBytes));free(init);free(elf);free(coreData);free(emData);free(roomData);gh_disc_close(disc);
#ifdef GH_TEST_R500_EMA2_PCM
 puts("PASS R500 actual seven-row EMS and drinking voice component with native R100 math/IK/shape bootstrap; no R100 Move replay claim");
#else
puts("PASS actualR100 firstEMS->sameRoomSave/request->202/20A fulloriginal2022D0 Initreturn1/nativeEntryactor; 31parts/13nodes/realIKrays/6HitArea/9shapes/sourceimmutable/idempotent/scopedcleanup; original Move gates/heading/HitAreas/state0 rank; LOS and target ray blocked R100 PFD route 72->45->46->84->47->48, waypoint45, 387 original Move returns with horizontal motion, 2705D8 choice, 211C08 turn, canonical 2CB418 no-bank branch, and one real MT word for the living-target 268068 choice, scaled 214298 yaw, next attached sound 2CBA48");
#endif
return 0;
}
