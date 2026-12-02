#include "game_om303.h"
#include <math.h>
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint32_t w(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}
/* Initialization disables the collider without changing its pair category.
 * Later original activation must affect only that same Give, leaving Take live. */
static void check_inactive_give(const gh_hitarea_object *give,const gh_hitarea_object *take,unsigned category)
{
 const uint8_t *node;gh_collision_pair_shape a,b;uint32_t frontier;
 C(!gh_hitarea_node_at(give,0,&node,&a)&&!gh_hitarea_node_at(take,0,&node,&b));
 C(w(a.record)==1&&w(a.record+0x10)==category&&w(b.record)==3);
 uint32_t take_category=w(b.record+0x10),effect=w(give->bytes+0x44),power=w(give->bytes+0x4c);
 C(!gh_hitarea_object_set_active_001fd668(give,1,&frontier));
 C(w(a.record)==3&&w(a.record+0x10)==category&&w(b.record)==3&&w(b.record+0x10)==take_category);
 C(!gh_hitarea_object_set_active_001fd668(give,0,&frontier));
 C(w(a.record)==1&&w(a.record+0x10)==category&&w(b.record)==3&&w(b.record+0x10)==take_category);
 C(w(give->bytes+0x44)==effect&&w(give->bytes+0x4c)==power);
}
/* The original intact OM303 keeps its Give sphere allocated but inactive.
 * A positive control proves reactivation still uses the same original pair class. */
static void check_intact_give(gh_om303_state *state,const gh_om_object *object,
    gh_collision_pairs *pairs,gh_hitarea_object *witness,uint8_t witness_matrix[64])
{
 const uint8_t *node;gh_collision_pair_shape give,take;uint32_t frontier;
 C(!gh_hitarea_node_at(&state->sphere_unit,0,&node,&give));
 C(!gh_hitarea_node_at(&state->common.hitarea,0,&node,&take));
 C(w(give.record)==1&&w(take.record)==3&&w(give.record+0x10)==1);
 C(!w(state->sphere_unit.bytes+0x4c)&&(w(state->sphere_unit.bytes+0x46)&0xffff)==0x2e);
 uint8_t saved[64];memcpy(saved,witness_matrix,64);
 memcpy(witness_matrix,object->view.bytes+0x80,64);
 C(!gh_hitarea_object_set_mode_001fd988(witness,1,&frontier));
 C(!gh_collision_pairs_step_002b9d58(pairs,GH_STATIC_BINARY32_REFERENCE,&frontier));
 C(!w(give.record+0xd8));
 C(!gh_hitarea_object_set_active_001fd668(&state->sphere_unit,1,&frontier));
 C(!gh_collision_pairs_step_002b9d58(pairs,GH_STATIC_BINARY32_REFERENCE,&frontier));
 int witness_hit=0;
 for(unsigned i=0;i<w(give.record+0xd8);i++){
  gh_collision_pair_shape target;gh_hitarea_object owner;uint32_t distance;
  C(!gh_collision_pair_shape_hit_at(&give,i,&target,&distance));
  C(!gh_collision_pair_shape_hitarea_owner(&target,&owner));
  if(owner.state==witness->state&&owner.index==witness->index&&owner.serial==witness->serial)witness_hit=1;
 }
 C(witness_hit&&w(give.record+0x10)==1&&w(take.record)==3);
 C(!gh_hitarea_object_set_active_001fd668(&state->sphere_unit,0,&frontier));
 C(!gh_collision_pairs_step_002b9d58(pairs,GH_STATIC_BINARY32_REFERENCE,&frontier));
 C(!w(give.record+0xd8)&&w(give.record)==1&&w(take.record)==3);
 C(!gh_hitarea_object_set_mode_001fd988(witness,0,&frontier));
 memcpy(witness_matrix,saved,64);
}
int main(int argc,char**argv){C(argc==3);FILE*ef=fopen(argv[2],"rb");C(ef&&!fseek(ef,0,SEEK_END));long en=ftell(ef);C(en>0&&!fseek(ef,0,SEEK_SET));uint8_t*elf=malloc((size_t)en);C(elf&&fread(elf,1,(size_t)en,ef)==(size_t)en);fclose(ef);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t rn,fn,f3n;uint8_t*raw=load(d,"st1/r100.dat",&rn),*file=load(d,"om/om00.dat",&fn);uint8_t*file3=load(d,"om/om03.dat",&f3n);gh_bundle room;gh_bundle_entry oms;C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));gh_om_scene_placements placement={0};int original;C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED);gh_om_placement_record first;C(!gh_om_scene_record_at(&placement,0,&first)&&first.type==0x300&&first.bytes[0x2d]==0);gh_game_prepare prepare={0};uint8_t state=0;C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x100,&state));gh_room_state room_state;C(!gh_room_state_select_002bebc8(&prepare,0x100,0,&room_state));gh_heap*heap;gh_room_pools pools={0};C(!gh_heap_create(16*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));size_t baseline=gh_heap_used(heap);gh_stage_slots gs={0},rs={0};gh_game_objects*global,*local;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));int added;C(!gh_game_objects_add_pinned_001fece0(global,0x300,file,fn,&added)&&!gh_game_objects_set_file_extent(global,0x300,file,fn));C(!gh_game_objects_add_pinned_001fece0(global,0x303,file3,f3n,&added)&&!gh_game_objects_set_file_extent(global,0x303,file3,f3n));gh_boot_work work={0};uint8_t serial=0;uint32_t fog=0x123456;gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&init};const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};gh_game_math_globals math={0};C(!gh_game_math_globals_from_elf(&math,elf,(size_t)en)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));baseline=gh_heap_used(heap);gh_game_init_state*hitstate=malloc(sizeof(*hitstate));C(hitstate);gh_game_init_state_initialize(hitstate);uint32_t frontier;C(!gh_hitarea_objects_construct_001fde00(hitstate,&frontier)&&!gh_game_object_pool_reset_001fdea8(hitstate));gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};uint8_t foreign_raw[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view foreign_actor;C(!gh_title_player_construct_00107e40(foreign_raw,sizeof(foreign_raw),&foreign_actor));gh_hitarea_object foreign_unit;int nonnull;C(!gh_hitarea_object_create_001fe218(hitstate,&foreign_actor,0,&foreign_unit,&nonnull,&frontier)&&nonnull);uint32_t zero[3]={0};int index;C(!gh_hitarea_add_sphere_001fdaf0(&foreign_unit,&shapes,foreign_raw+0x80,zero,0x3e800000,&index,&frontier)&&index==0);const uint8_t*foreign_node;gh_collision_pair_shape foreign_shape;C(!gh_hitarea_node_at(&foreign_unit,0,&foreign_node,&foreign_shape));gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));gh_om_door_shared shared={0};C(!gh_om_door_shared_from_elf(&shared,elf,(size_t)en));

 _Alignas(16)uint8_t constructor[0x9e0];memset(constructor,0xa5,sizeof(constructor));gh_title_player_view constructed;C(gh_om303_construct_001879c8(constructor,sizeof(constructor)-1,&constructed)==GH_PLACE_BOUNDS&&constructor[0]==0xa5);C(!gh_om303_construct_001879c8(constructor,sizeof(constructor),&constructed)&&w(constructor+0x214)==0x423230&&constructed.alias_f0==constructor+0xb0&&w(constructor+0x610)==0xa5a5a5a5);for(unsigned i=0;i<10;i++){uint8_t*r=constructor+0x620+i*0x60;for(unsigned j=0;j<5;j++)C(!w(r+j*16)&&w(r+j*16+12)==0x3f800000);C(!r[0x54]&&r[0x55]==0xa5&&w(r+0x50)==0xa5a5a5a5);}
 for(unsigned mode=0;mode<4;mode++){init.init=hitstate;init.shapes=&shapes;init.dynamic=&dynamic;init.door_shared=&shared;gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,69));gh_object_resource_bindings resources={0};factory.bindings.resources=&resources;C(!fesetround(modes[mode])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
 for(unsigned ri=0;ri<8;ri++){gh_om_placement_record record;C(!gh_om_scene_record_at(&placement,ri,&record));gh_scene_placement_status status=gh_om_factory_create_record(&factory,&record,&original);if(status)fprintf(stderr,"record%u class%X status%d frontier%X detail%u\n",ri,record.type,status,factory.frontier,factory.detail);C(!status&&original&&factory.count==ri+1);}
 C(tables.pending_actor_count==3&&pools.blocks[0].used_count==71&&pools.blocks[1].used_count==16);
 C(fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);for(unsigned ri=3;ri<8;ri++){gh_om_object*o=factory.objects+ri;gh_om303_state*s=(gh_om303_state*)o->initialization;check_inactive_give(&s->sphere_unit,&s->common.hitarea,1);uint8_t*p=o->view.bytes;C(o->source.type==0x303&&o->allocation.bytes==0x9e0&&s->stage==5&&s->common.model.ready&&s->common.model.part_count==10&&s->common.model.script.mesh_count==2&&s->segments==p+0x620&&p[0x60c]==10&&!w(p+0x608)&&w(p+0x5ec)==7&&(w(p+0x610)&0xffff)==30&&w(p+0x5b8)==0x50&&!memcmp(p+0x490,o->source.bytes,12)&&!memcmp(o->view.alias_f0,o->source.bytes,12)&&!memcmp(p+0x100,o->source.bytes+0x10,12));C(s->sphere_created&&s->common.hitarea_created&&s->sphere_unit.group==1&&s->sphere_unit.bytes[0x48]==0&&s->common.hitarea.group==2&&s->common.hitarea.bytes[0x48]==2&&(w(s->sphere_unit.bytes+0x46)&0xffff)==0x2e&&!w(s->sphere_unit.bytes+0x4c));const uint8_t*node;gh_collision_pair_shape box,sphere;C(!gh_hitarea_node_at(&s->common.hitarea,0,&node,&box)&&w(box.record+0xe0)==4&&w(box.record+0x1f0)==0x4027ae14&&w(box.record+0x1f4)==0x3f8ccccd&&w(box.record+0x1f8)==0x3fb33333);C(!gh_hitarea_node_at(&s->sphere_unit,0,&node,&sphere)&&w(sphere.record+0x1f0)==0x40400000);uint32_t*mask;C(!gh_collision_pair_shape_mode_pointer(&sphere,&mask)&&!(*mask&2));if(ri==3)check_intact_give(s,o,&pairs,&foreign_unit,foreign_raw+0x80);
 // Independent double ancestor-sum then analytic yaw transform. Original
 // skeletoninitialEuler0/unitScale, sharedpostsetter mustrebuild allparts.
 float rootpos[3],yaw;memcpy(rootpos,o->view.alias_f0,12);memcpy(&yaw,p+0x104,4);for(unsigned pi=0;pi<s->common.model.part_count;pi++){long double local[3]={0};int current=(int)pi;unsigned steps=0;while(current>=0){C(steps++<10);float v[3];memcpy(v,s->common.model.parts[current].alias_d0,12);for(unsigned k=0;k<3;k++)local[k]+=v[k];current=s->common.model.parts[current].parent;}long double expected[3]={rootpos[0]+cosl(yaw)*local[0]+sinl(yaw)*local[2],rootpos[1]+local[1],rootpos[2]-sinl(yaw)*local[0]+cosl(yaw)*local[2]};float actual[3];memcpy(actual,s->common.model.parts[pi].alias_f0,12);for(unsigned k=0;k<3;k++)C(fabsl((long double)actual[k]-expected[k])<.0001L);if(pi)C((w(s->common.model.parts[pi].bytes+0x154)&0x18)==0x18);}
 }
 gh_om_placement_record next;C(!gh_om_scene_record_at(&placement,8,&next)&&next.type==0x304&&gh_om_factory_create_record(&factory,&next,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1fe8a0&&factory.count==8);C(!gh_om_factory_release(&factory)&&!pools.blocks[0].used_count&&!pools.blocks[1].used_count&&!pools.vectors[0].count&&!pools.arenas[2].live_allocations&&gh_heap_used(heap)==baseline&&!tables.pending_actor_head&&!tables.pending_actor_count&&foreign_unit.bytes[0x4a]&&w(foreign_shape.record)==3);}
 C(!gh_hitarea_shapes_abort_object(&foreign_unit,&frontier)&&!gh_hitarea_object_release_empty_001fe278(&foreign_unit,&frontier)&&!gh_game_object_pool_release_001fdfa8(hitstate,&frontier));free(hitstate);C(!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables)&&!gh_collision_pairs_release(&pairs));C(!fesetround(FE_TONEAREST));gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(file3);free(elf);free(file);free(raw);gh_disc_close(d);puts("PASS actualR100 threeDoor300+fiveclass303,realOM03 10parts/2nodes,pairedBbox/Asphere,positionEuler actualnonzeroYaw/shared149EB8/doubleoracle/scopedforeignshape4FEnv/cleanup; nextclass304 realmissingresource1FE8A0");return 0;}
