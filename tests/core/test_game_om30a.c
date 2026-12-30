#include "game_om30a.h"
#include "game_om_frame.h"
#include "game_enemy_manager.h"
#include "game_enemy_factory.h"
#include "game_enemy_entry.h"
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

#include "../../src/core/game_om_box_lottery.h"

typedef struct {gh_om_factory *factory;unsigned calls;const gh_game_title_player *enemy;uint32_t enemy_handle;uint16_t expected_kind;int reject_once;} lottery_probe;
static gh_object_step_status lottery_resolve(void *opaque,uint32_t handle,gh_title_player_view *out,uint32_t *frontier)
{lottery_probe *p=opaque;if(p->reject_once){p->reject_once=0;*frontier=0x291510;return GH_OBJSTEP_UNSUPPORTED;}*frontier=0;if(p->enemy&&handle==p->enemy_handle){*out=p->enemy->view;return GH_OBJSTEP_OK;}return gh_om_factory_object_view(p->factory,handle,out)?GH_OBJSTEP_CALLEE:GH_OBJSTEP_OK;}
static gh_object_step_status reject_selected_drop(void *opaque,gh_om_box_item_drop *drop,const gh_title_player_view *source,uint32_t *frontier)
{
 lottery_probe *probe=opaque;C(source->original_vtable214==0x4238d8&&drop->selected_kind==probe->expected_kind);++probe->calls;
 *frontier=0x30fa98;return GH_OBJSTEP_UNSUPPORTED;
}
static void write_word(void *p,uint32_t v){memcpy(p,&v,4);}
static void box_lottery(gh_om_factory *factory,gh_om_initializer_bindings *initializer,gh_game_init_state *init,const void *elf,size_t elf_bytes)
{
 gh_om_object *object=factory->objects+26;C(object->source.type==0x30a&&object->view.original_vtable214==0x4238d8);
 uint8_t original[0x9c0];memcpy(original,object->view.bytes,sizeof(original));
 const void *old_elf=initializer->elf;const size_t old_elf_bytes=initializer->elf_bytes;
 initializer->elf=elf;initializer->elf_bytes=elf_bytes;
 const gh_core_save_view old_save=initializer->save;const int16_t old_room=initializer->work->room;
 gh_game_init_state *old_init=malloc(sizeof(*old_init));C(old_init);*old_init=*init;
 const gh_game_mt old_random=init->random;const uint32_t old_pity=w(init->enemies+0x534);
 fenv_t old_env;C(!fegetenv(&old_env));uint8_t *save=calloc(1,GH_CORE_SAVE_BYTES);C(save);
 initializer->save=(gh_core_save_view){save,GH_CORE_SAVE_BYTES};
 gh_game_collision_solids solids={0};float rate=1;
 gh_game_title_player enemy={0};uint8_t enemy_raw[GH_EM202_BYTES]={0};uint32_t enemy_handle=0;
 static const unsigned rooms[]={0x101,0x100,0x103,0x105};
 static const unsigned seeds[]={2,1,2,1,15,23,42,3};
 static const uint16_t drops[]={0x3d7,0x3d7,0,0x3df,0x3e0,0x3e1,0x3de,0};
 for(unsigned index=0;index<sizeof(rooms)/sizeof(*rooms);++index)for(unsigned trial=0;trial<sizeof(seeds)/sizeof(*seeds);++trial){
  const unsigned room=rooms[index];
  memcpy(object->view.bytes,original,sizeof(original));initializer->work->room=(int16_t)room;
  /* Seed 3 with pity zero takes the ordinary 3D6 drop without a lottery selection. */
  const int ordinary=trial==7;
  write_word(init->enemies+0x534,ordinary?0:100);write_word(object->view.bytes+0x560,0xffff);object->view.bytes[0x2f4]=2;
  if(room==0x105){
   gh_actor_model *model=&object->initialization->model;
   C(gh_om30a_break_factory(model)==factory);
   gh_actor_model copy=*model;C(!gh_om30a_break_factory(&copy));
   object->view.bytes[0x2fe]^=1;C(!gh_om30a_break_factory(model));object->view.bytes[0x2fe]^=1;
  }
  if(trial==2)object->view.bytes[0x2fe]^=1; /* A mismatched live kind cannot use the lottery. */
  gh_game_mt_seed_0030f2b0(&init->random,seeds[trial]);gh_game_mt expected=init->random;uint32_t draw;
  lottery_probe probe={.factory=factory,.expected_kind=drops[trial],.reject_once=trial==3};
  if(trial==3){
   C(!gh_enemy202_construct_00201fa0(enemy_raw,sizeof(enemy_raw),&enemy.view));
   uint16_t kind=0x202,hp=10;memcpy(enemy_raw+0x2fe,&kind,2);memcpy(enemy_raw+0x54a,&hp,2);write_word(enemy_raw+0x564,0x202);
   memcpy(enemy.view.alias_f0,object->view.alias_f0,12);float z;memcpy(&z,enemy.view.alias_f0+8,4);z+=1;memcpy(enemy.view.alias_f0+8,&z,4);
   write_word(init->enemies+12,UINT32_MAX);
   uint32_t pc;C(!gh_room_object_register(factory->bindings.pools,&enemy,init,GH_ROOM_OBJECT_ENEMY,9,&enemy_handle)&&
      !gh_enemy_manager_insert_00290048(init,0,&enemy,0x202,&pc));
   probe.enemy=&enemy;probe.enemy_handle=enemy_handle;
  }
  gh_om_frame_runtime runtime={.init=init,.canonical_rate=&rate,.solids=&solids,
      .context=&probe,.drop_item=reject_selected_drop,.resolve_actor=lottery_resolve,.scene_tables=initializer->dynamic->tables};
  gh_om_frame_state frame={.phase=1,.special_phase=6};C(!gh_om_frame_bind_runtime(&frame,&runtime));
  const gh_object_move_request request={.handle=object->handle,.original_entry=0x18c370,.actor=object->view};uint32_t frontier;
  C(gh_om_frame_move(&frame,factory,&request,initializer->work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED);
  /* A stale live kind is now rejected at the same pre-effect boundary in
   * every room. It must not advance the pity counter or the random stream. */
  if(trial==2){
   gh_game_mt untouched;gh_game_mt_seed_0030f2b0(&untouched,seeds[trial]);
   C(frontier==0x18c580&&!probe.calls&&w(init->enemies+0x534)==100&&
      !memcmp(&untouched,&init->random,sizeof(untouched)));
   continue;
  }
  C(!gh_game_mt_next_0030f348(&expected,&draw)); /* Original 2925C0 pity draw. */
  for(unsigned i=0;i<(ordinary?1u:trial==3?2u:3u);++i)C(!gh_game_mt_next_0030f348(&expected,&draw));
  if(trial==3){
   gh_game_mt prefix;gh_game_mt_seed_0030f2b0(&prefix,1);
   C(!gh_game_mt_next_0030f348(&prefix,&draw)&&!gh_game_mt_next_0030f348(&prefix,&draw));
   C(frontier==0x291510&&frame.special_phase==12&&frame.box_lottery_phase==1&&
      !probe.calls&&!w(init->enemies+0x534)&&!memcmp(&prefix,&init->random,sizeof(prefix)));
   C(gh_om_frame_move(&frame,factory,&request,initializer->work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED);
  }
  if (frontier != 0x30fa98u)
    fprintf(
        stderr,
        "lottery room%X trial%u frontier%X special%u selected%X calls%u rng%u expected%u pity%u state%X\n",
        room, trial, frontier, frame.special_phase, frame.box_item_drop.selected_kind, probe.calls,
        init->random.index, expected.index, w(init->enemies + 0x534), w(object->view.bytes + 0x2f4));
  C(frontier == 0x30fa98u && !memcmp(&expected, &init->random, sizeof(expected)) &&
    w(init->enemies + 0x534) == (unsigned)ordinary);
  {
   /* MT seed2 yields 6F9D5CA8 (pity), 2F618A0F, 06A319ED,
    * EE797648: original parameter0 final >=.8 selects3D7, not3C4. */
   C(frame.box_item_drop.selected_kind==probe.expected_kind&&probe.calls==1&&frame.special_phase==7);
   C(frame.box_lottery_phase==(ordinary?0:2)&&gh_om_box_lottery_owner(&frame));
   gh_om_object copy=*object;frame.object=&copy;
   C(!gh_om_box_lottery_owner(&frame));
   frame.object=object;
   object->view.bytes[0x2fe]^=1;C(!gh_om_box_lottery_owner(&frame));object->view.bytes[0x2fe]^=1;
   initializer->work->room=0x102;C(!gh_om_box_lottery_owner(&frame));initializer->work->room=(int16_t)room;
   frame.handle++;C(!gh_om_box_lottery_owner(&frame));frame.handle--;
   write_word(object->view.bytes+0x560,0x3d7);C(!gh_om_box_lottery_owner(&frame));
   write_word(object->view.bytes+0x560,0xffff);
   C(gh_om_frame_move(&frame,factory,&request,initializer->work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&
      frontier==0x30fa98&&probe.calls==2&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
  if(trial==3){
   C(!gh_room_object_unregister(factory->bindings.pools,enemy_handle,init));enemy_handle=0;
   *init=*old_init;
  }
 }
 if(enemy_handle)C(!gh_room_object_unregister(factory->bindings.pools,enemy_handle,init));
 *init=*old_init;free(old_init);
 memcpy(object->view.bytes,original,sizeof(original));initializer->save=old_save;initializer->work->room=old_room;
 init->random=old_random;initializer->elf=old_elf;initializer->elf_bytes=old_elf_bytes;write_word(init->enemies+0x534,old_pity);free(save);C(!fesetenv(&old_env));
 puts("PASS registered OM30A in R100/R101/R103/R105: parameter0 lottery, exact MT, typed query/spawn retry, foreign owner, kind and room rejection");
}

int main(int argc,char**argv){C(argc==3);FILE*ef=fopen(argv[2],"rb");C(ef&&!fseek(ef,0,SEEK_END));long en=ftell(ef);C(en>0&&!fseek(ef,0,SEEK_SET));uint8_t*elf=malloc((size_t)en);C(elf&&fread(elf,1,(size_t)en,ef)==(size_t)en);fclose(ef);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t rn,fn,f3n,f4n,f5n,f7n,fan;uint8_t*raw=load(d,"st1/r100.dat",&rn),*file=load(d,"om/om00.dat",&fn);uint8_t*file3=load(d,"om/om03.dat",&f3n);uint8_t*file4=load(d,"om/om04.dat",&f4n);uint8_t*file5=load(d,"om/om05.dat",&f5n);uint8_t*file7=load(d,"om/om07.dat",&f7n);uint8_t*filea=load(d,"om/om0a.dat",&fan);gh_bundle room;gh_bundle_entry oms;C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));gh_om_scene_placements placement={0};int original;C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED);gh_om_placement_record first;C(!gh_om_scene_record_at(&placement,0,&first)&&first.type==0x300&&first.bytes[0x2d]==0);gh_game_prepare prepare={0};uint8_t state=0;C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x100,&state));gh_room_state room_state;C(!gh_room_state_select_002bebc8(&prepare,0x100,0,&room_state));gh_heap*heap;gh_room_pools pools={0};C(!gh_heap_create(16*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));size_t baseline=gh_heap_used(heap);gh_stage_slots gs={0},rs={0};gh_game_objects*global,*local;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));int added;C(!gh_game_objects_add_pinned_001fece0(global,0x300,file,fn,&added)&&!gh_game_objects_set_file_extent(global,0x300,file,fn));C(!gh_game_objects_add_pinned_001fece0(global,0x303,file3,f3n,&added)&&!gh_game_objects_set_file_extent(global,0x303,file3,f3n));C(!gh_game_objects_add_pinned_001fece0(global,0x304,file4,f4n,&added)&&!gh_game_objects_set_file_extent(global,0x304,file4,f4n));C(!gh_game_objects_add_pinned_001fece0(global,0x305,file5,f5n,&added)&&!gh_game_objects_set_file_extent(global,0x305,file5,f5n));C(!gh_game_objects_add_pinned_001fece0(global,0x307,file7,f7n,&added)&&!gh_game_objects_set_file_extent(global,0x307,file7,f7n));C(!gh_game_objects_add_pinned_001fece0(global,0x30a,filea,fan,&added)&&!gh_game_objects_set_file_extent(global,0x30a,filea,fan));gh_boot_work work={0};uint8_t serial=0;uint32_t fog=0x123456;gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&init};const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};gh_game_math_globals math={0};C(!gh_game_math_globals_from_elf(&math,elf,(size_t)en)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));baseline=gh_heap_used(heap);gh_game_init_state*hitstate=malloc(sizeof(*hitstate));C(hitstate);gh_game_init_state_initialize(hitstate);uint32_t frontier;C(!gh_hitarea_objects_construct_001fde00(hitstate,&frontier)&&!gh_game_object_pool_reset_001fdea8(hitstate));gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};uint8_t foreign_raw[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view foreign_actor;C(!gh_title_player_construct_00107e40(foreign_raw,sizeof(foreign_raw),&foreign_actor));gh_hitarea_object foreign_unit;int nonnull;C(!gh_hitarea_object_create_001fe218(hitstate,&foreign_actor,0,&foreign_unit,&nonnull,&frontier)&&nonnull);uint32_t zero[3]={0};int index;C(!gh_hitarea_add_sphere_001fdaf0(&foreign_unit,&shapes,foreign_raw+0x80,zero,0x3e800000,&index,&frontier)&&index==0);const uint8_t*foreign_node;gh_collision_pair_shape foreign_shape;C(!gh_hitarea_node_at(&foreign_unit,0,&foreign_node,&foreign_shape));gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));gh_om_door_shared shared={0};C(!gh_om_door_shared_from_elf(&shared,elf,(size_t)en));

 _Alignas(16)uint8_t constructor[0x9c0];memset(constructor,0xa5,sizeof(constructor));gh_title_player_view constructed;C(gh_om30a_construct_0018c098(constructor,sizeof(constructor)-1,&constructed)==GH_PLACE_BOUNDS&&constructor[0]==0xa5);C(!gh_om30a_construct_0018c098(constructor,sizeof(constructor),&constructed)&&w(constructor+0x214)==0x4238d8&&w(constructor+0x5b0)==8&&!w(constructor+0x610)&&w(constructor+0x61c)==0x3f800000&&!w(constructor+0x630)&&w(constructor+0x63c)==0x3f800000&&w(constructor+0x620)==0xa5a5a5a5);for(unsigned i=0;i<9;i++){uint8_t*r=constructor+0x660+i*0x60;for(unsigned j=0;j<5;j++)C(!w(r+j*16)&&w(r+j*16+12)==0x3f800000);C(!r[0x54]&&r[0x55]==0xa5&&w(r+0x50)==0xa5a5a5a5);}
 for(unsigned mode=0;mode<4;mode++){init.init=hitstate;init.shapes=&shapes;init.dynamic=&dynamic;init.door_shared=&shared;gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,69));gh_object_resource_bindings resources={0};factory.bindings.resources=&resources;C(!fesetround(modes[mode])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
 for(unsigned ri=0;ri<36;ri++){gh_om_placement_record record;C(!gh_om_scene_record_at(&placement,ri,&record));gh_scene_placement_status status=gh_om_factory_create_record(&factory,&record,&original);if(status)fprintf(stderr,"record%u class%X status%d frontier%X detail%u\n",ri,record.type,status,factory.frontier,factory.detail);C(!status&&original&&factory.count==ri+1);}
 C(tables.pending_actor_count==3&&pools.blocks[0].used_count==293&&pools.blocks[1].used_count==80);
 C(fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);for(unsigned ri=26;ri<36;ri++){gh_om_object*o=factory.objects+ri;gh_om30a_state*statea=(gh_om30a_state*)o->initialization;uint8_t*p=o->view.bytes;C(o->source.type==0x30a&&o->allocation.bytes==0x9c0&&statea->stage==5&&statea->common.model.ready&&statea->common.model.part_count==9&&statea->common.model.script.mesh_count==2&&statea->segments==p+0x660&&w(p+0x5b0)==8&&!memcmp(p+0x490,o->source.bytes,12)&&!memcmp(o->view.alias_f0,o->source.bytes,12)&&!memcmp(p+0x100,o->source.bytes+0x10,12));C(!statea->sphere_created&&statea->common.hitarea_created&&statea->common.hitarea.group==2&&statea->common.hitarea.bytes[0x48]==2&&!w(p+0x650));const uint8_t*node;gh_collision_pair_shape box;C(!gh_hitarea_node_at(&statea->common.hitarea,0,&node,&box)&&w(box.record+0xe0)==4&&w(box.record+0x1f0)==0x3f874539&&w(box.record+0x1f4)==0x3fa11d15&&w(box.record+0x1f8)==0x3f874539);const gh_actor_node_packets*first,*second;C(!gh_actor_model_packet_at(&statea->common.model,0,&first)&&!gh_actor_model_packet_at(&statea->common.model,1,&second)&&(w(first->node+0x380)&1)&&!(w(second->node+0x380)&1));for(unsigned part=1;part<9;part++)C((w(statea->common.model.parts[part].bytes+0x154)&0x18)==0x18);}
 if(!mode)box_lottery(&factory,&init,hitstate,elf,(size_t)en);
 gh_om_placement_record next;C(!gh_om_scene_record_at(&placement,36,&next)&&next.type==0x30e&&gh_om_factory_create_record(&factory,&next,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1fe8a0&&factory.count==36);C(!gh_om_factory_release(&factory)&&!pools.blocks[0].used_count&&!pools.blocks[1].used_count&&!pools.vectors[0].count&&!pools.arenas[2].live_allocations&&gh_heap_used(heap)==baseline&&!tables.pending_actor_head&&!tables.pending_actor_count&&foreign_unit.bytes[0x4a]&&w(foreign_shape.record)==3);}
 C(!gh_hitarea_shapes_abort_object(&foreign_unit,&frontier)&&!gh_hitarea_object_release_empty_001fe278(&foreign_unit,&frontier)&&!gh_game_object_pool_release_001fdfa8(hitstate,&frontier));free(hitstate);C(!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables)&&!gh_collision_pairs_release(&pairs));C(!fesetround(FE_TONEAREST));gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(filea);free(file7);free(file5);free(file4);free(file3);free(elf);free(file);free(raw);gh_disc_close(d);puts("PASS actualR100 first36OMS inclten30A,realOM0A nineparts/2nodes/sharedbox/1C7D98 baseflag+VF0/nodevisibility/partgates/4FEnv/foreignpreservingcleanup; nextclass30Erealmissingresource1FE8A0");return 0;}
