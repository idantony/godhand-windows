#include "game_om309.h"
#include "game_scene_at_geometry.h"
#include "game_om30a.h"
#include "game_om_frame.h"
#include "game_om300_retire.h"
#include "game_object_live_trans.h"
#include "game_om041c.h"
#include "r003_flags.h"
#include "id_layout_rotation.h"
#include "game_om35d.h"
#include "game_om35a.h"
#include "game_om35ef.h"
#include "game_om359.h"
#include "game_player_targets.h"
#include "game_esp_create.h"
#include "game_effects_frame.h"
#include "game_camera_envelope.h"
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
#include "game_om382.h"
/* Actual R303 two-row placement page; no synthetic authored records. */
static void check_r606_3a8(gh_disc *disc,const uint8_t *elf,size_t elf_size)
{
 const unsigned room_id=0x606,expected=2;
 char path[32];snprintf(path,sizeof(path),"st6/r%03x.dat",room_id);
 size_t rn;uint8_t *raw=load(disc,path,&rn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placement={0};int original=0;
 C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED);
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room_state;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},room_id,&state)&&!gh_room_state_select_002bebc8(&prepare,room_id,0,&room_state));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(32*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 size_t file_size;uint8_t *file=load(disc,"om/oma8.dat",&file_size);int added;
 C(!gh_game_objects_add_pinned_001fece0(global,0x3a8,file,file_size,&added)&&added&&!gh_game_objects_set_file_extent(global,0x3a8,file,file_size));
 gh_boot_work work={0};work.room=(int16_t)room_id;gh_game_math_globals math={0};
 C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_init_state *hitstate=malloc(sizeof(*hitstate));C(hitstate);gh_game_init_state_initialize(hitstate);uint32_t frontier=0;
 C(!gh_hitarea_objects_construct_001fde00(hitstate,&frontier)&&!gh_game_object_pool_reset_001fdea8(hitstate)&&!gh_game_enemy_reset_00290230(hitstate));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&hitstate->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));hitstate->active_camera=&hitstate->camera;
 gh_object_opacity_environment env={hitstate,&camera,&player,1};
 gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);gh_om_door_shared shared={0};C(!gh_om_door_shared_from_elf(&shared,elf,elf_size));
 uint32_t fog=0x123456;uint8_t serial=0;
 gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=hitstate,.shapes=&shapes,.dynamic=&dynamic,.door_shared=&shared,.solids=&solids,.elf=elf,.elf_bytes=elf_size};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&init,.resources=&resources};
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,2));const gh_game_mt before=hitstate->random;
 C(placement.count==15&&placement.version==3);
 for(unsigned index=0;index<2;index++){
  gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,index,&row)&&row.type==0x3a8);
  if(!index){
   init.shapes=NULL;
   C(gh_om_factory_create_record(&factory,&row,&original)==GH_PLACE_UNSUPPORTED&&!original&&!factory.count&&serial==1&&factory.frontier==0x1fe0e8);
   gh_om_object *pending=factory.objects;C(pending->initialization&&pending->initialization->stage==4&&w(pending->view.bytes+0x668)==90);
   const size_t used=gh_heap_used(heap);const uint32_t handle=pending->handle;const int32_t acquired=pending->resource.use_count;
   C(gh_om_factory_create_record(&factory,&row,&original)==GH_PLACE_UNSUPPORTED&&!original&&!factory.count&&serial==1&&factory.frontier==0x1fe0e8&&gh_heap_used(heap)==used&&pending->handle==handle&&pending->resource.use_count==acquired);
   init.shapes=&shapes;
  }
  C(!gh_om_factory_create_record(&factory,&row,&original)&&original&&factory.count==index+1);
 }
 const size_t stable_heap=gh_heap_used(heap);C(serial==2&&factory.objects[0].source.type==0x3a8&&factory.objects[1].source.type==0x3a8);
 C(stable_heap>0);
 unsigned rows[32],count=0;
 for(unsigned index=0;index<2;index++){
  gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,index,&row));if(row.type!=0x3a8)continue;
  C(count<expected);rows[count]=index;
  gh_om_object *o=factory.objects+index;gh_om382_state *s=(gh_om382_state*)o->initialization;uint8_t *a=o->view.bytes;

  C(gh_om_registered_model_owner(&s->common.model,NULL)==o&&o->stage==7&&o->view.size==0x790&&o->view.original_vtable214==0x42aa98&&w(a+0x214)==0x42aa98&&s->common.stage==6&&s->hit_phase==6&&s->hit_owned==3&&w(a+0x2f4)==0x30000&&w(a+0x668)==90&&!w(a+0x600)&&!w(a+0x604)&&!w(a+0x630)&&!a[0x688]&&!w(a+0x68c));
  const gh_actor_part *part;C(!gh_actor_model_part_at(&s->common.model,0,&part));
  for(unsigned h=0;h<2;h++){
   const uint8_t *node,*matrix;gh_collision_pair_shape sphere;
   C(s->hit[h].group==1&&s->hit[h].bytes[0x48]==1-h&&!gh_hitarea_node_at(s->hit+h,0,&node,&sphere)&&!gh_collision_pair_shape_source_matrix(&sphere,&matrix)&&matrix==part->bytes+0x80&&w(sphere.record+0xe0)==0&&!(w(sphere.record)&2)&&w(sphere.record+0x1f0)==(h?0x3ecccccd:0x3e99999a));
  }
  C(s->hit[1].bytes[0x46]==0x2f&&w(s->hit[1].bytes+0x4c)==50&&w(s->hit[1].bytes+0x40)==UINT32_MAX);
  count++;
 }
 C(count==expected&&serial==2&&!memcmp(&before,&hitstate->random,sizeof(before)));
 const float rate=1;gh_om_frame_runtime runtime={.init=hitstate,.canonical_rate=&rate,.solids=&solids,.scene_tables=&tables};
 for(unsigned i=0;i<count;i++){
  gh_om_object *o=factory.objects+i;gh_actor_model *m=&((gh_om382_state*)o->initialization)->common.model;
  gh_object_move_request q={.handle=o->handle,.original_entry=0x1c9860,.actor=o->view};
  for(unsigned neg=0;neg<6;neg++){gh_om_frame_state denied={0};gh_object_move_request bad=q;
   if(neg==0)o->resource.source.generation++;if(neg==1)o->view.bytes[0x214]^=1;if(neg==2)m->native_identity=NULL;if(neg==3)o->view.bytes[0x2fe]^=1;if(neg==4)bad.original_entry=0x18c370;if(neg==5)bad.handle++;
   C(gh_om_frame_move(&denied,&factory,&bad,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)!=GH_OBJSTEP_OK&&!denied.bound);
   if(neg==0)o->resource.source.generation--;if(neg==1)o->view.bytes[0x214]^=1;if(neg==2)m->native_identity=m;if(neg==3)o->view.bytes[0x2fe]^=1;
  }
  const gh_title_player_view *view=&o->view;uint8_t pose[24];memcpy(pose,view->alias_f0,12);memcpy(pose+12,view->bytes+0x100,12);
  if(!i){
   o->view.bytes[0x2f6]=4;gh_om_frame_state denied={0};C(!gh_om_frame_bind_runtime(&denied,&runtime)&&!gh_om_frame_bind_environment(&denied,&env));
   C(gh_om_frame_move(&denied,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x1c9af0&&!denied.complete);
   o->view.bytes[0x2f6]=3;
  }
  gh_om_frame_state frame={0};C(!gh_om_frame_bind_runtime(&frame,&runtime));
  C(!gh_om_frame_bind_environment(&frame,&env));
  for(unsigned tick=0;tick<100;tick++){if(tick)C(!gh_om_frame_next_call(&frame));gh_object_step_status moved=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);
   if(moved)fprintf(stderr,"R300 row%u tick%u Move%d pc%X phase%u special%u\n",rows[i],tick,moved,frontier,frame.phase,frame.special_phase);
   C(!moved&&frame.complete&&frame.phase==8&&!memcmp(&before,&hitstate->random,sizeof(before))&&w(view->bytes+0x2f4)==0x30000&&view->bytes[0x664]==1&&view->bytes[0x665]==1&&!memcmp(pose,view->alias_f0,12)&&!memcmp(pose+12,view->bytes+0x100,12));
   gh_om382_state *s=(gh_om382_state*)o->initialization;C(!s->hit[0].bytes[0x46]&&!s->hit[1].bytes[0x46]&&!w(s->hit[0].bytes+0x4c)&&!w(s->hit[1].bytes+0x4c));
  }
 }
 size_t core_size;uint8_t *core=load(disc,"etc/core.dat",&core_size),*esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);
 gh_game_effects *effects=calloc(1,sizeof(*effects));C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,core_size,&room));
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids,
  .effects={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26060}};
 for(unsigned i=0;i<2;i++){gh_om_object *o=factory.objects+i;const uint32_t flags=w(o->view.bytes+0x250)|0xa0000002u;memcpy(o->view.bytes+0x250,&flags,4);gh_om300_full_retirement retired={0};
  gh_room_pool_status status=gh_om_retire_0030f8b0(&retired,&rb,o->handle);if(status)fprintf(stderr,"R300 row%u retire%d pc%X prefix%u full%u\n",rows[i],status,retired.frontier,retired.prefix.stage,retired.stage);
  C(!status&&retired.stage==5&&!o->view.bytes&&!o->registered&&!o->acquired);
 }
 C(!pools.vectors[0].count&&!pools.vectors[3].count&&!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 C(!gh_game_object_pool_release_001fdfa8(hitstate,&frontier)&&!gh_collision_pairs_release(&pairs));free(hitstate);gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emitters);free(core);free(file);free(raw);
 puts("PASS R606 actual first2 OMS3A8:90durability/substate3/twoGives,100coldMove each,6owner refusals,unrestoredsubstate rejection/fullmode3/zeroheap");
}

int main(int argc,char **argv){C(argc==3);FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long n=ftell(f);C(n>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)n);C(elf&&fread(elf,1,(size_t)n,f)==(size_t)n&&!fclose(f));gh_disc*disc;C(!gh_disc_open(argv[1],&disc));check_r606_3a8(disc,elf,(size_t)n);gh_disc_close(disc);free(elf);return 0;}
