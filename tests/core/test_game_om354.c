#include "game_om_door_geometry.h"
#include "game_om354.h"
#include "r100_live_tasks.h"
#include "game_om324.h"
#include "game_om310.h"
#include "game_actor_model_nodes.h"
#include <math.h>
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint32_t w(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}
typedef struct {
 gh_om_factory *factory;
 const gh_om_door_shared *shared;
 unsigned doors,sounds,collision,soft;
 int permit_audio;
} battle_fixture;
static gh_r100_init_status battle_object(void *ctx,uint32_t handle,gh_r100_om_view *out,uint32_t *pc)
{
 battle_fixture *f=ctx;gh_title_player_view v;
 if(gh_om_factory_object_view(f->factory,handle,&v)){*pc=0x14fd98;return GH_R100_INIT_CALLEE;}
 *out=(gh_r100_om_view){v.bytes,v.size,v.bytes};
 return GH_R100_INIT_OK;
}
static gh_r100_script_status battle_door(void *ctx,const void *identity,unsigned op,int a,int b,uint32_t *pc)
{
 battle_fixture *f=ctx;
 const unsigned expected_ops[]={0,2,0,3};
 unsigned gate=f->doors<8?f->doors/4:f->doors-8,stage=f->doors%4;
 C(gate<2&&!b&&(f->doors<8?(op==expected_ops[stage]&&a==(stage==1?(int)gate:stage==2?1:0)):(op==1&&!a)));
 gh_om_object *o=&f->factory->objects[64+gate];
 C(o->view.bytes==identity);
 gh_om_door_geometry *d=&o->initialization->geometry_state;
 gh_scene_placement_status status=op==2?gh_om_door_set_open_001bcfb0(d,a,b):
   op==1?gh_om_door_release_collision_001bd3f0(d):op==3?gh_om_door_rebuild_collision_001bd228(d,f->shared,GH_STATIC_BINARY32_REFERENCE):gh_om_door_set_lock_001bd178(d,a);
 ++f->doors;*pc=0;
 return status?GH_R100_SCRIPT_CALLEE:GH_R100_SCRIPT_OK;
}
static gh_r100_script_status battle_audio(void *ctx,int16_t program,uint32_t *pc)
{
 battle_fixture *f=ctx;C(f->doors==8&&program==0xd&&!f->collision);
 ++f->sounds;*pc=f->permit_audio?0:0x2cb968;
 return f->permit_audio?GH_R100_SCRIPT_OK:GH_R100_SCRIPT_UNSUPPORTED;
}
static gh_r100_init_status battle_collision(void *ctx,const char *name,int enabled,uint32_t *pc)
{
 battle_fixture *f=ctx;C(f->sounds==2&&!strcmp(name,"H03_gt")&&!enabled&&!f->soft);
 ++f->collision;*pc=0;return GH_R100_INIT_OK;
}
static gh_r100_script_status battle_soft(void *ctx,gh_soft_event_start *start,unsigned kind,uint32_t *pc)
{
 battle_fixture *f=ctx;C(f->collision==1&&start&&kind==0);
 ++f->soft;*pc=0;return GH_R100_SCRIPT_OK;
}
#include "r404_om314_fixture.inc"
int main(int argc,char**argv){C(argc==3);FILE*ef=fopen(argv[2],"rb");C(ef&&!fseek(ef,0,SEEK_END));long en=ftell(ef);C(en>0&&!fseek(ef,0,SEEK_SET));uint8_t*elf=malloc((size_t)en);C(elf&&fread(elf,1,(size_t)en,ef)==(size_t)en);fclose(ef);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t rn,fn,f3n,f4n,f5n,f7n,fan,fen,f10n,f20n,f22n,f23n,f24n,f3fn,f46n,f54n;uint8_t*raw=load(d,"st1/r100.dat",&rn),*file=load(d,"om/om00.dat",&fn);uint8_t*file3=load(d,"om/om03.dat",&f3n);uint8_t*file4=load(d,"om/om04.dat",&f4n);uint8_t*file5=load(d,"om/om05.dat",&f5n);uint8_t*file7=load(d,"om/om07.dat",&f7n);uint8_t*filea=load(d,"om/om0a.dat",&fan);uint8_t*filee=load(d,"om/om0e.dat",&fen);uint8_t*file10=load(d,"om/om10.dat",&f10n);uint8_t*file20=load(d,"om/om20.dat",&f20n);uint8_t*file22=load(d,"om/om22.dat",&f22n);uint8_t*file23=load(d,"om/om23.dat",&f23n);uint8_t*file24=load(d,"om/om24.dat",&f24n);uint8_t*file3f=load(d,"om/om3f.dat",&f3fn);uint8_t*file46=load(d,"om/om46.dat",&f46n);uint8_t*file54=load(d,"om/om54.dat",&f54n);gh_bundle room;gh_bundle_entry oms;C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));gh_om_scene_placements placement={0};int original;C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED);gh_om_placement_record first;C(!gh_om_scene_record_at(&placement,0,&first)&&first.type==0x300&&first.bytes[0x2d]==0);gh_game_prepare prepare={0};uint8_t state=0;C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x100,&state));gh_room_state room_state;C(!gh_room_state_select_002bebc8(&prepare,0x100,0,&room_state));gh_heap*heap;gh_room_pools pools={0};C(!gh_heap_create(16*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));size_t baseline=gh_heap_used(heap);gh_stage_slots gs={0},rs={0};gh_game_objects*global,*local;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));int added;C(!gh_game_objects_add_pinned_001fece0(global,0x300,file,fn,&added)&&!gh_game_objects_set_file_extent(global,0x300,file,fn));C(!gh_game_objects_add_pinned_001fece0(global,0x303,file3,f3n,&added)&&!gh_game_objects_set_file_extent(global,0x303,file3,f3n));C(!gh_game_objects_add_pinned_001fece0(global,0x304,file4,f4n,&added)&&!gh_game_objects_set_file_extent(global,0x304,file4,f4n));C(!gh_game_objects_add_pinned_001fece0(global,0x305,file5,f5n,&added)&&!gh_game_objects_set_file_extent(global,0x305,file5,f5n));C(!gh_game_objects_add_pinned_001fece0(global,0x307,file7,f7n,&added)&&!gh_game_objects_set_file_extent(global,0x307,file7,f7n));C(!gh_game_objects_add_pinned_001fece0(global,0x30a,filea,fan,&added)&&!gh_game_objects_set_file_extent(global,0x30a,filea,fan));C(!gh_game_objects_add_pinned_001fece0(global,0x30e,filee,fen,&added)&&!gh_game_objects_set_file_extent(global,0x30e,filee,fen));C(!gh_game_objects_add_pinned_001fece0(global,0x310,file10,f10n,&added)&&!gh_game_objects_set_file_extent(global,0x310,file10,f10n));C(!gh_game_objects_add_pinned_001fece0(global,0x320,file20,f20n,&added)&&!gh_game_objects_set_file_extent(global,0x320,file20,f20n));C(!gh_game_objects_add_pinned_001fece0(global,0x322,file22,f22n,&added)&&!gh_game_objects_set_file_extent(global,0x322,file22,f22n));C(!gh_game_objects_add_pinned_001fece0(global,0x323,file23,f23n,&added)&&!gh_game_objects_set_file_extent(global,0x323,file23,f23n));C(!gh_game_objects_add_pinned_001fece0(global,0x324,file24,f24n,&added)&&!gh_game_objects_set_file_extent(global,0x324,file24,f24n));C(!gh_game_objects_add_pinned_001fece0(global,0x33f,file3f,f3fn,&added)&&!gh_game_objects_set_file_extent(global,0x33f,file3f,f3fn));C(!gh_game_objects_add_pinned_001fece0(global,0x346,file46,f46n,&added)&&!gh_game_objects_set_file_extent(global,0x346,file46,f46n));C(!gh_game_objects_add_pinned_001fece0(global,0x354,file54,f54n,&added)&&!gh_game_objects_set_file_extent(global,0x354,file54,f54n));gh_boot_work work={0};uint8_t serial=0;uint32_t fog=0x123456;gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&init};const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};gh_game_math_globals math={0};C(!gh_game_math_globals_from_elf(&math,elf,(size_t)en)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));baseline=gh_heap_used(heap);gh_game_init_state*hitstate=malloc(sizeof(*hitstate));C(hitstate);gh_game_init_state_initialize(hitstate);uint32_t frontier;C(!gh_hitarea_objects_construct_001fde00(hitstate,&frontier)&&!gh_game_object_pool_reset_001fdea8(hitstate));gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};uint8_t foreign_raw[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view foreign_actor;C(!gh_title_player_construct_00107e40(foreign_raw,sizeof(foreign_raw),&foreign_actor));gh_hitarea_object foreign_unit;int nonnull;C(!gh_hitarea_object_create_001fe218(hitstate,&foreign_actor,0,&foreign_unit,&nonnull,&frontier)&&nonnull);uint32_t zero[3]={0};int index;C(!gh_hitarea_add_sphere_001fdaf0(&foreign_unit,&shapes,foreign_raw+0x80,zero,0x3e800000,&index,&frontier)&&index==0);const uint8_t*foreign_node;gh_collision_pair_shape foreign_shape;C(!gh_hitarea_node_at(&foreign_unit,0,&foreign_node,&foreign_shape));gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));gh_om_door_shared shared={0};C(!gh_om_door_shared_from_elf(&shared,elf,(size_t)en));

 _Alignas(16)uint8_t constructor[0x6b0];memset(constructor,0xa5,sizeof(constructor));gh_title_player_view constructed;C(gh_om354_construct_001a8150(constructor,sizeof(constructor)-1,&constructed)==GH_PLACE_BOUNDS&&constructor[0]==0xa5);C(!gh_om354_construct_001a8150(constructor,sizeof(constructor),&constructed)&&w(constructor+0x214)==0x427690&&w(constructor+0x624)==0xa5a5a5a5&&!w(constructor+0x644));for(unsigned j=0;j<5;j++)C(!w(constructor+0x650+j*16)&&w(constructor+0x65c+j*16)==0x3f800000);C(!constructor[0x6a4]&&constructor[0x6a5]==0xa5);
 unsigned end324=64;for(;end324<69;end324++){gh_om_placement_record rr;C(!gh_om_scene_record_at(&placement,end324,&rr));if(rr.type!=0x354)break;}C(end324==66);
 for(unsigned mode=0;mode<4;mode++){init.player=NULL;init.init=hitstate;init.shapes=&shapes;init.dynamic=&dynamic;init.door_shared=&shared;gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,69));gh_object_resource_bindings resources={0};factory.bindings.resources=&resources;C(!fesetround(modes[mode])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
 for(unsigned ri=0;ri<end324;ri++){gh_om_placement_record record;C(!gh_om_scene_record_at(&placement,ri,&record));gh_scene_placement_status status=gh_om_factory_create_record(&factory,&record,&original);if(ri==44){C(status==GH_PLACE_UNSUPPORTED&&factory.frontier==0x2db6b0&&factory.count==44&&!original);/* ExplicitQA scalar fixture in SAMEcanonicalforeignplayer object, notproductiondefault. */uint32_t factor=(mode&1)?0x3fb33333:0x3fa00000;memcpy(foreign_raw+0x600,&factor,4);init.player=&foreign_actor;status=gh_om_factory_create_record(&factory,&record,&original);}if(status)fprintf(stderr,"record%u class%X status%d frontier%X detail%u\n",ri,record.type,status,factory.frontier,factory.detail);C(!status&&original&&factory.count==ri+1);}
 C(tables.pending_actor_count==3+end324-64);C(pools.blocks[0].used_count==442&&pools.blocks[1].used_count==128);C(fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);for(unsigned oi=64;oi<end324;oi++){gh_om_object*o=factory.objects+oi;gh_om354_state*st=o->initialization;uint8_t*p=o->view.bytes;C(st->model.part_count==2&&st->model.script.mesh_count==1);C(o->source.type==0x354&&o->allocation.bytes==0x6b0&&st->stage==6&&st->model.ready&&w(p+0x548)==0x10001&&!st->hitarea_created&&st->geometry_state.complete&&p[0x624]==1&&st->door_segments==p+0x650&&(w(p+0x5b8)&2));C(w(p+0x610)==0x40200000&&w(p+0x614)==0x406ccccd&&w(p+0x618)==0x3e4ccccd);gh_scene_dynamic_box_view dv;C(!gh_scene_dynamic_box_view_at(&dynamic,st->geometry_state.box,&dv)&&dv.actor==&o->view&&dv.matrix==p+0x80&&w(dv.bytes+0x70)==0xbfa00000&&w(dv.bytes+0x74)==0x3feccccd&&w(dv.bytes+0xa0)==0x40266666&&w(dv.bytes+0xa4)==0x40733333&&w(dv.bytes+0xa8)==0x3e99999a);const gh_actor_node_packets*packet;for(unsigned ni=0;ni<st->model.script.mesh_count;ni++){C(!gh_actor_model_packet_at(&st->model,ni,&packet));if(packet->node[0x40c]==0)C(!(w(packet->node+0x380)&1));else if(packet->node[0x40c]==0x40)C(w(packet->node+0x380)&1);}for(unsigned i=0;i<st->model.part_count;i++)C(!(w(st->model.parts[i].bytes+0x154)&0x18));C(!memcmp(p+0x490,o->source.bytes,12)&&!memcmp(p+0x100,o->source.bytes+0x10,12));}
 uint32_t original_yaw[2];
 for(unsigned gate=0;gate<2;gate++){
  gh_om_object *door=&factory.objects[64+gate];
  uint8_t *bytes=door->view.bytes;
  C(!memcmp(bytes+0x538,gate?"gate01":"gate00",7));
  original_yaw[gate]=w(bytes+0x104);
  gh_om_door_geometry *geometry=&door->initialization->geometry_state;
  C(!gh_om_door_set_lock_001bd178(geometry,1));
  C(!gh_om_door_set_open_001bcfb0(geometry,(int)gate,0)&&(w(bytes+0x620)&3)==2);
  C(!gh_om_door_release_collision_001bd3f0(geometry));
 }
 battle_fixture flow={.factory=&factory,.shared=&shared};
 gh_r100_live_task battle={.entry=0x1bd0,.battle_stage=2,.battle_spawn_index=8,
  .b={.pools=&pools,.object_view=battle_object,.battle_door=battle_door,.program_se=battle_audio,
    .battle_collision=battle_collision,.start_soft_event=battle_soft,.context=&flow}};
 C(gh_r100_battle_tail_00001e80(&battle)==GH_R100_SCRIPT_UNSUPPORTED&&
   battle.battle_tail_stage==10&&battle.frontier==0x2cb968&&!battle.frontier_relative&&
   flow.doors==8&&flow.sounds==1&&!flow.collision&&tables.pending_actor_count==5);
 for(unsigned gate=0;gate<2;gate++){
  gh_om_object *door=&factory.objects[64+gate];const uint8_t *bytes=door->view.bytes;
  C(w(bytes+0x638)==original_yaw[gate]&&w(bytes+0x104)==original_yaw[gate]&&
    (w(bytes+0x620)&3)==3&&bytes[0x2f5]==1&&door->initialization->geometry_state.box);
  gh_om_door_geometry *geo=&door->initialization->geometry_state;
  C(!gh_om_door_set_close_001bd120(geo)&&(w(bytes+0x620)&3)==3&&bytes[0x2f5]==1);
  uint8_t *raw_door=door->view.bytes;
  uint8_t before[4];memcpy(before,raw_door+0x2f4,4);
  C(!gh_om_door_set_lock_001bd178(geo,0));
  raw_door[0x2f4]=2;
  C(!gh_om_door_set_close_001bd120(geo)&&(w(bytes+0x620)&3)==1&&bytes[0x2f5]==1);
  raw_door[0x2f4]=1;
  C(!gh_om_door_set_close_001bd120(geo)&&!(w(bytes+0x620)&3)&&w(bytes+0x2f4)==0x200u);
  C(!gh_om_door_set_open_001bcfb0(geo,(int)gate,0)&&!gh_om_door_set_lock_001bd178(geo,1));
  C(!memcmp(before,bytes+0x2f4,4)&&(w(bytes+0x620)&3)==3);
 }
 flow.permit_audio=1;
 C(gh_r100_battle_tail_00001e80(&battle)==GH_R100_SCRIPT_UNSUPPORTED&&
   battle.battle_tail_stage==13&&!battle.frontier_relative&&battle.frontier==0x2c2a48&&
   flow.doors==8&&flow.sounds==2&&flow.collision==1&&flow.soft==1);
 C(gh_r100_battle_tail_00001e80(&battle)==GH_R100_SCRIPT_UNSUPPORTED&&
   flow.doors==8&&flow.sounds==2&&flow.collision==1&&flow.soft==1);
 /* Resume from post-camera state in this door-only fixture. */
 battle.battle_tail_stage=20;
 C(gh_r100_battle_tail_00001e80(&battle)==GH_R100_SCRIPT_UNSUPPORTED&&
   battle.battle_tail_stage==24&&battle.frontier_relative&&battle.frontier==0x1780&&
   flow.doors==10&&tables.pending_actor_count==3&&!battle.finished);
 C(fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);
 gh_om_placement_record next;C(!gh_om_scene_record_at(&placement,end324,&next));C(next.type==0x35d&&gh_om_factory_create_record(&factory,&next,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1fe8a0&&factory.count==66);C(!gh_om_factory_release(&factory)&&!pools.blocks[0].used_count&&!pools.blocks[1].used_count&&!pools.vectors[0].count&&!pools.arenas[2].live_allocations&&gh_heap_used(heap)==baseline&&!tables.pending_actor_head&&!tables.pending_actor_count&&foreign_unit.bytes[0x4a]&&w(foreign_shape.record)==3);}
 /* Numeric leaf is deliberately boundedPCSX2-defaultChopZeroREFERENCE,
 nothardwareproof. Fourcallerroundingmodes mustnotchange111 vsnearest112. */
 for(unsigned m=0;m<4;m++){C(!fesetround(modes[m])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));int32_t value=777;uint32_t pc=0;C(!gh_om310_damage_rz_reference(0x3fb33333,&value,&pc)&&value==111&&!pc);C(!gh_om310_damage_rz_reference(0xbfb33333,&value,&pc)&&value==-111);C(!gh_om310_damage_rz_reference(0x3fa00000,&value,&pc)&&value==100);C(!gh_om310_damage_rz_reference(0x3f800000,&value,&pc)&&value==80);value=777;C(gh_om310_damage_rz_reference(0x49800000,&value,&pc)==GH_PLACE_UNSUPPORTED&&pc==0x18f218&&value==777);C(gh_om310_damage_rz_reference(0x7fc00000,&value,&pc)==GH_PLACE_UNSUPPORTED&&value==777);C(fegetround()==modes[m]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);}
 for(unsigned m=0;m<4;m++){C(!fesetround(modes[m])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));for(unsigned selector=0;selector<256;selector++){uint32_t result[3],pc=0;C(!gh_om324_scale_reference((uint8_t)selector,result,&pc)&&!pc);const uint32_t raw[3]={0x40000000,0x3f99999a,0x3e4ccccd};float den[3],num[3],actual[3];memcpy(den,raw,12);memcpy(num,raw,12);memcpy(actual,result,12);if(selector==1){num[0]=1;uint32_t n=0x3fb33333;memcpy(num+1,&n,4);}else if(selector==2){uint32_t n=0x3f666666;memcpy(num,&n,4);memcpy(num+1,&n,4);}fenv_t oracle;C(!feholdexcept(&oracle));for(unsigned k=0;k<3;k++)C(fabsl((long double)actual[k]-(long double)num[k]/den[k])<0.00000006L);C(!fesetenv(&oracle));C(fegetround()==modes[m]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);}}
 C(!fesetround(FE_TONEAREST));float factor;uint32_t bits=0x3fb33333;memcpy(&factor,&bits,4);volatile float nearest=factor*80.0f;C((int)nearest==112);
 check_r404_om314(d,elf,(size_t)en);
 C(!gh_hitarea_shapes_abort_object(&foreign_unit,&frontier)&&!gh_hitarea_object_release_empty_001fe278(&foreign_unit,&frontier)&&!gh_game_object_pool_release_001fdfa8(hitstate,&frontier));free(hitstate);C(!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables)&&!gh_collision_pairs_release(&pairs));C(!fesetround(FE_TONEAREST));gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(file54);free(file46);free(file3f);free(file24);free(file23);free(file22);free(file20);free(file10);free(filee);free(filea);free(file7);free(file5);free(file4);free(file3);free(elf);free(file);free(raw);gh_disc_close(d);puts("PASS actualR100 first66OMS incltwo354 realOM54/singledoorsegment/shared1BBEB8/dynamic-only-noinventedHitArea/layergates/4FEnv/foreigncleanup; original REL1E80 both gate directions/lock/rebuild and post-camera release, strict 0D then H03_gt and kind0 dispatch with fixture callbacks and no replay; next35Dmissingresource1FE8A0");return 0;}
