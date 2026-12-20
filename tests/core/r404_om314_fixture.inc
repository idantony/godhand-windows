#include "game_om_frame.h"
#include "game_om300_retire.h"
#include "game_camera_envelope.h"
#include "game_collision_pair_shapes.h"
static uint64_t r404_hash(const void *data,size_t n)
{const uint8_t*p=data;uint64_t h=1469598103934665603ull;while(n--)h=(h^*p++)*1099511628211ull;return h;}
static void check_r404_om314(gh_disc *disc,const uint8_t *elf,size_t elf_bytes)
{
 size_t rn,fn;uint8_t *raw=load(disc,"st4/r404.dat",&rn),*file=load(disc,"om/om14.dat",&fn);
 const uint64_t rh=r404_hash(raw,rn),fh=r404_hash(file,fn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placements={0};int original;C(gh_om_scene_bind_001c3cb8(&placements,&oms,&original)==GH_PLACE_UNSUPPORTED&&placements.count==23);
 _Alignas(16) uint8_t ctor[0x6b0];gh_title_player_view constructed;memset(ctor,0xa5,sizeof(ctor));
 C(gh_om_single_door_construct(0x315,ctor,sizeof(ctor),&constructed)==GH_PLACE_ARGUMENT&&ctor[0]==0xa5);
 C(gh_om_single_door_construct(0x314,ctor,sizeof(ctor)-1,&constructed)==GH_PLACE_BOUNDS&&ctor[0]==0xa5);
 C(!gh_om_single_door_construct(0x314,ctor,sizeof(ctor),&constructed)&&constructed.original_vtable214==0x4241f0&&w(ctor+0x624)==0xa5a5a5a5&&!w(ctor+0x644));
 for(unsigned j=0;j<5;j++)C(!w(ctor+0x650+j*16)&&w(ctor+0x65c+j*16)==0x3f800000);
 C(!ctor[0x6a4]&&ctor[0x6a5]==0xa5);
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 for(unsigned mode=0;mode<4;mode++){
  gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(16*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
  gh_game_prepare prep={0};gh_room_state room_state={0};uint8_t scene_state=0;
  C(!gh_game_prepare_002a5d40(&prep,(gh_core_save_view){0},0x404,&scene_state)&&!gh_room_state_select_002bebc8(&prep,0x404,0,&room_state));
  gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;int added;
  C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL)&&
    !gh_game_objects_add_pinned_001fece0(local,0x314,file,fn,&added)&&added&&!gh_game_objects_set_file_extent(local,0x314,file,fn));
  gh_boot_work work={.room=0x404,.canonical_rate574=1};gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);uint32_t pc=0;
  C(!gh_hitarea_objects_construct_001fde00(init,&pc));
  gh_game_math_globals math={0};C(!gh_game_math_globals_from_elf(&math,elf,elf_bytes)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
  gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
  gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};gh_game_scene_tables tables={0};gh_scene_dynamic_owner dynamic={0};gh_om_door_shared shared={0};
  C(!gh_scene_actors_0012e670(&tables,&room)&&!gh_scene_dynamic_bind(&dynamic,&tables,heap)&&!gh_om_door_shared_from_elf(&shared,elf,elf_bytes));
  gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);uint8_t serial=0;uint32_t fog=0;
  gh_om_initializer_bindings ib={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=init,.shapes=&shapes,.dynamic=&dynamic,.door_shared=&shared,.solids=&solids};
  gh_object_resource_bindings resources={0};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&ib,.resources=&resources};
  gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,2));const size_t baseline=gh_heap_used(heap);const gh_game_mt mt=init->random;
  C(!fesetround(modes[mode])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
  for(unsigned row=21;row<23;row++){
   gh_om_placement_record r;C(!gh_om_scene_record_at(&placements,row,&r)&&r.type==0x314&&!memcmp(r.bytes+0x30,row==21?"fndor0":"fndor1",7));
   if(row==21){
    ib.shapes=NULL;C(gh_om_factory_create_record(&factory,&r,&original)==GH_PLACE_UNSUPPORTED&&!original&&factory.frontier==0x1fd9d8&&!factory.count&&serial==1);
    gh_om_object *o=factory.objects;C(o->initialization->stage==4&&o->initialization->hitarea_created);
    const uint64_t paused=r404_hash(o->view.bytes,o->view.size);const size_t used=gh_heap_used(heap);const uint8_t *hit=o->initialization->hitarea.bytes;
    C(gh_om_factory_create_record(&factory,&r,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1fd9d8&&serial==1&&
      paused==r404_hash(o->view.bytes,o->view.size)&&used==gh_heap_used(heap)&&hit==o->initialization->hitarea.bytes);
    ib.shapes=&shapes;ib.dynamic=NULL;
    C(gh_om_factory_create_record(&factory,&r,&original)==GH_PLACE_UNSUPPORTED&&!original&&factory.frontier==0x1bd228&&o->initialization->stage==6);
    const uint64_t paused_geometry=r404_hash(o->view.bytes,o->view.size);const size_t used_geometry=gh_heap_used(heap);
    C(gh_om_factory_create_record(&factory,&r,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1bd228&&serial==1&&
      paused_geometry==r404_hash(o->view.bytes,o->view.size)&&used_geometry==gh_heap_used(heap));ib.dynamic=&dynamic;
   }
   gh_scene_placement_status result=gh_om_factory_create_record(&factory,&r,&original);
   if(result)fprintf(stderr,"R404 OM314 row%u status%d pc%X\n",row,result,factory.frontier);
   C(!result&&original&&factory.count==row-20&&serial==row-20);
   gh_om_object *o=factory.objects+(row-21);gh_om_init_state *s=o->initialization;uint8_t *p=o->view.bytes;
   C(o->allocation.bytes==0x6b0&&o->stage==7&&s->stage==8&&s->model.ready&&s->model.part_count==2&&
     s->geometry_state.complete&&s->hitarea_created&&p[0x624]==1&&s->door_segments==p+0x650&&(w(p+0x5b8)&2)&&
     w(p+0x548)==0x10001&&w(p+0x610)==0x3fb9999a&&w(p+0x614)==0x40400000&&w(p+0x618)==0x3e4ccccd);
   const uint8_t *node;gh_collision_pair_shape shape;C(!gh_hitarea_node_at(&s->hitarea,0,&node,&shape)&&w(shape.record+0x1f0)==0x3fb9999a&&w(shape.record+0x1f4)==0x40400000&&w(shape.record+0x1f8)==0x3e4ccccd);
   gh_scene_dynamic_box_view box;C(!gh_scene_dynamic_box_view_at(&dynamic,s->geometry_state.box,&box)&&box.actor==&o->view&&box.matrix==p+0x80&&w(box.bytes+0x70)==0xbf39999a&&w(box.bytes+0x74)==0x3fc00000);
   gh_actor_model *model=NULL;C(!gh_om_factory_model_at(&factory,o->handle,&model)&&model==&s->model&&gh_om_registered_model_owner(model,NULL)==o);
   C(!memcmp(p+0x490,r.bytes,12)&&!memcmp(p+0x100,r.bytes+0x10,12));
  }
  C(!memcmp(&mt,&init->random,sizeof(mt))&&fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);
  for(unsigned i=0;i<2;i++){
   gh_om_object *o=factory.objects+i;gh_object_move_request req={.actor=o->view,.handle=o->handle,.original_entry=0x192198};gh_om_frame_state frame={0};
   for(unsigned bad=0;bad<4;bad++){
    uint8_t *p=o->view.bytes;gh_actor_model *m=&o->initialization->model,*identity=m->native_identity;const uint32_t vt=w(p+0x214);uint16_t kind;memcpy(&kind,p+0x2fe,2);
    if(!bad)m->native_identity=NULL;if(bad==1)o->resource.source.generation++;if(bad==2){const uint32_t v=vt^8u;memcpy(p+0x214,&v,4);}if(bad==3){uint16_t v=0x354;memcpy(p+0x2fe,&v,2);}
    const uint64_t unchanged=r404_hash(p,o->view.size);gh_om_frame_state denied={0};
    C(gh_om_frame_move(&denied,&factory,&req,&work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_ARGUMENT&&pc==0x30f15c&&unchanged==r404_hash(p,o->view.size));
    m->native_identity=identity;if(bad==1)o->resource.source.generation--;memcpy(p+0x214,&vt,4);memcpy(p+0x2fe,&kind,2);
   }
   for(unsigned tick=0;tick<3;tick++){
    gh_object_step_status result=gh_om_frame_move(&frame,&factory,&req,&work,GH_STATIC_BINARY32_REFERENCE,&pc);
    if(result)fprintf(stderr,"R404 OM314 Move%u status%d pc%X phase%u\n",tick,result,pc,frame.phase);
    C(!result&&frame.complete);C(!gh_om_frame_next_call(&frame));
   }
  }
  C(!memcmp(&mt,&init->random,sizeof(mt))&&fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);
  gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids};
  for(unsigned i=0;i<2;i++){
   gh_om_object *o=factory.objects+i;const uint32_t flags=w(o->view.bytes+0x250)|0xa0000002u;memcpy(o->view.bytes+0x250,&flags,4);
   gh_om300_full_retirement retired={0};gh_room_pool_status result=gh_om_retire_0030f8b0(&retired,&rb,o->handle);
   if(result)fprintf(stderr,"R404 OM314 retire%u status%d pc%X prefix%u full%u\n",i,result,retired.frontier,retired.prefix.stage,retired.stage);
   C(!result&&retired.stage==5&&!o->view.bytes&&!o->registered&&!o->acquired);
  }
  C(!gh_om_factory_release_retired(&factory)&&!tables.pending_actor_count&&gh_heap_used(heap)==baseline&&!gh_collision_scroll_mutation_release(&scroll));
  C(!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables)&&!gh_collision_pairs_release(&pairs));free(init);
  gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 }
 C(!fesetround(FE_TONEAREST)&&rh==r404_hash(raw,rn)&&fh==r404_hash(file,fn));free(raw);free(file);
 puts("PASS actualR404 OMS21/22 OM314/realOM14, common single-door ctor/Init with original type2box/geometry, dependency retry,3defaultMoves/4owner refusals/noMT/4FEnv/fullmode3cleanup; existing354 remains noHitArea");
}
