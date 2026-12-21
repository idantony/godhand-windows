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
static void check_r700_40e(gh_disc*disc,const uint8_t*elf,size_t elf_size,unsigned room_id,unsigned expected)
{
 char path[32];snprintf(path,sizeof(path),"st%x/r%03x.dat",room_id>>8,room_id);
 size_t rn;uint8_t *raw=load(disc,path,&rn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placement={0};int original=0;
 C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED);
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room_state;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},room_id,&state)&&!gh_room_state_select_002bebc8(&prepare,room_id,0,&room_state));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(32*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 size_t file_size;uint8_t *file=load(disc,"ol/ol0e.dat",&file_size);int added;
 C(!gh_game_objects_add_pinned_001fece0(global,0x40e,file,file_size,&added)&&added&&!gh_game_objects_set_file_extent(global,0x40e,file,file_size));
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
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,expected));const gh_game_mt before=hitstate->random;


 unsigned rows[8],count=0;C(placement.version==3&&placement.count==47);
 for(unsigned index=0;index<placement.count;index++){
  gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,index,&row));if(row.type!=0x40e)continue;C(count<expected&&index==27+count);rows[count]=index;
  if(!count){init.dynamic=NULL;
   C(gh_om_factory_create_record(&factory,&row,&original)==GH_PLACE_UNSUPPORTED&&!original&&!factory.count&&serial==1&&factory.frontier==0x12ead8);
   gh_ol0e_state *pending=(gh_ol0e_state*)factory.objects->initialization;C(pending&&pending->stage==2&&pending->common.hitarea_created&&!pending->box);
   const size_t used=gh_heap_used(heap);const uint32_t handle=factory.objects->handle;
   C(gh_om_factory_create_record(&factory,&row,&original)==GH_PLACE_UNSUPPORTED&&!original&&!factory.count&&serial==1&&factory.frontier==0x12ead8&&gh_heap_used(heap)==used&&factory.objects->handle==handle&&!tables.pending_actor_count);
   init.dynamic=&dynamic;
  }
  C(!gh_om_factory_create_record(&factory,&row,&original)&&original&&factory.count==count+1);count++;
 }
 C(count==expected&&serial==expected&&tables.pending_actor_count==expected&&!memcmp(&before,&hitstate->random,sizeof(before)));
 const float rate=1;gh_om_frame_runtime runtime={.init=hitstate,.canonical_rate=&rate,.solids=&solids,.scene_tables=&tables};
 for(unsigned i=0;i<count;i++){
  gh_om_object *o=factory.objects+i;gh_ol0e_state*s=(gh_ol0e_state*)o->initialization;gh_actor_model*m=&s->common.model;uint8_t*a=o->view.bytes;
  C(gh_ol0e_registered_owner(m,NULL)==o&&o->source.bytes==placement.entries.bytes+rows[i]*64&&o->view.size==0xdb0&&o->view.original_vtable214==0x420ef0&&w(a+0x214)==0x420ef0&&s->stage==5&&s->common.stage==3&&s->common.hitarea_created&&s->box&&(w(a+0xd98)&0xffff)==200&&!w(a+0x600)&&!w(a+0x604)&&!w(a+0xda8)&&!a[0xd9b]&&(w(a+0x5b8)&0x580)==0x580);
  /* Actual setFake toggles only this canonical tower's receiving area,
   * own dynamic box, state/alpha and breakability. Never borrow another box. */
  gh_scene_dynamic_box_view fake_box;C(!gh_scene_dynamic_box_view_at(&dynamic,s->box,&fake_box));
  const uint8_t *take_node;gh_collision_pair_shape take_shape;C(!gh_hitarea_node_at(&s->common.hitarea,0,&take_node,&take_shape));
  const uint32_t flags_before=w(a+0x5b8),box_before=w(fake_box.bytes+8);uint32_t fake_pc=0;
  C(!gh_ol0e_set_fake_00173820(o,1,&fake_pc)&&!fake_pc&&a[0xd9b]==1&&a[0x2f4]==1&&!(w(a+0x5b8)&0x100)&&!(w(fake_box.bytes+8)&1)&&!(w(take_shape.record)&2)&&w(a+0x24c)==0x3f800000);
  C(!gh_ol0e_set_fake_00173820(o,1,&fake_pc)&&a[0xd9b]==1);
  C(!gh_ol0e_set_fake_00173820(o,0,&fake_pc)&&!fake_pc&&!a[0xd9b]&&!w(a+0x2f4)&&(w(a+0x5b8)&0x100)&&(w(fake_box.bytes+8)&1)&&(w(take_shape.record)&2));
  C(w(a+0x5b8)==(flags_before|0x100)&&w(fake_box.bytes+8)==(box_before|1));
  const uint16_t actual_type=o->source.type;o->source.type=0x40d;
  C(gh_ol0e_set_fake_00173820(o,1,&fake_pc)==GH_PLACE_ARGUMENT&&!a[0xd9b]&&!w(a+0x2f4));o->source.type=actual_type;
  C(gh_ol0e_set_fake_00173820(o,2,&fake_pc)==GH_PLACE_ARGUMENT&&!a[0xd9b]);
  for(unsigned part=0;part<20;part++)C(!a[0x610+part*0x60+0x54]);
  for(unsigned part=2;part<20&&part<m->part_count;part++){const gh_actor_part*pt;C(!gh_actor_model_part_at(m,part,&pt)&&(w(pt->bytes+0x154)&0x18)==0x18);}
  for(unsigned mi=0;mi<m->script.mesh_count;mi++){const gh_actor_node_packets*n;C(!gh_actor_model_packet_at(m,mi,&n));if(n->node[0x40c]<=1)C(!(w(n->node+0x380)&1));if(n->node[0x40c]>=0x40&&n->node[0x40c]<=0x41)C(w(n->node+0x380)&1);}
  const uint8_t *node;gh_collision_pair_shape shape;C(!gh_hitarea_node_at(&s->common.hitarea,0,&node,&shape));C(w(shape.record+0x1f0)==0x40066666&&w(shape.record+0x1f4)==0x40200000&&w(shape.record+0x1f8)==0x40066666&&(w(s->common.hitarea.bytes)&1));
  gh_scene_dynamic_box_view box;C(!gh_scene_dynamic_box_view_at(&dynamic,s->box,&box)&&box.actor==&o->view&&box.matrix==a+0x80&&w(box.bytes+0xa0)==0x3e570a3d&&w(box.bytes+0xa4)==0x3f800000&&w(box.bytes+0xa8)==0x3e570a3d&&w(box.bytes+0x74)==0x40a00000);
  gh_object_move_request q={.handle=o->handle,.original_entry=0x1721d0,.actor=o->view};
  if(!i)for(unsigned neg=0;neg<6;neg++){gh_om_frame_state denied={0};gh_object_move_request bad=q;
   if(neg==0)o->resource.source.generation++;if(neg==1)a[0x214]^=1;if(neg==2)m->native_identity=NULL;if(neg==3)a[0x2fe]^=1;if(neg==4)bad.original_entry=0x1a13e8;if(neg==5)bad.handle++;
   C(gh_om_frame_move(&denied,&factory,&bad,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)!=GH_OBJSTEP_OK&&!denied.bound);
   if(neg==0)o->resource.source.generation--;if(neg==1)a[0x214]^=1;if(neg==2)m->native_identity=m;if(neg==3)a[0x2fe]^=1;
  }
  if(!i){
   uint8_t saved[12];memcpy(saved,player.alias_f0,sizeof(saved));
   C(!gh_ol0e_set_fake_00173820(o,1,&fake_pc));
   gh_om_frame_state fake={0};C(!gh_om_frame_bind_runtime(&fake,&runtime)&&!gh_om_frame_bind_environment(&fake,&env));
   for(unsigned tick=0;tick<67;tick++){
    if(tick)C(!gh_om_frame_next_call(&fake));
    memcpy(player.alias_f0,o->view.alias_f0,12);
    float x;memcpy(&x,player.alias_f0,4);x+=tick==0||tick==1?15.0f:tick==2?4.0f:tick==3?4.0f:tick==4?18.0f:20.0f;memcpy(player.alias_f0,&x,4);
    C(!gh_om_frame_move(&fake,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&fake.complete);
    C(a[0x2f4]==1&&a[0x2f5]==(tick<=1?1:tick==2?2:tick<=4?3:tick<65?4:1));
    if(tick==3||tick==4)C(!w(a+0x24c));
    if(tick>=65)C(w(a+0x24c)==0x3f800000);
   }
   C(!gh_ol0e_set_fake_00173820(o,0,&fake_pc)&&!memcmp(&before,&hitstate->random,sizeof(before)));
   memcpy(player.alias_f0,saved,sizeof(saved));
  }
  uint8_t pose[24];memcpy(pose,o->view.alias_f0,12);memcpy(pose+12,a+0x100,12);gh_om_frame_state frame={0};C(!gh_om_frame_bind_runtime(&frame,&runtime)&&!gh_om_frame_bind_environment(&frame,&env));
  for(unsigned tick=0;tick<100;tick++){if(tick)C(!gh_om_frame_next_call(&frame));gh_object_step_status moved=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);if(moved)fprintf(stderr,"OL0E row%u tick%u error%d pc%X phase%u special%u\n",rows[i],tick,moved,frontier,frame.phase,frame.special_phase);C(!moved&&frame.complete&&!w(a+0x2f4)&&!memcmp(pose,o->view.alias_f0,12)&&!memcmp(pose+12,a+0x100,12)&&!memcmp(&before,&hitstate->random,sizeof(before)));}
 }
 size_t core_size;uint8_t *core=load(disc,"etc/core.dat",&core_size),*esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);gh_game_effects*effects=calloc(1,sizeof(*effects));C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,core_size,&room));
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids,.effects={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26060}};
 for(unsigned i=0;i<count;i++){gh_om_object*o=factory.objects+i;const uint32_t flags=w(o->view.bytes+0x250)|0xa0000002u;memcpy(o->view.bytes+0x250,&flags,4);gh_om300_full_retirement retired={0};gh_room_pool_status retired_status=gh_om_retire_0030f8b0(&retired,&rb,o->handle);if(retired_status)fprintf(stderr,"OL0E row%u retire%d pc%X prefix%u full%u\n",rows[i],retired_status,retired.frontier,retired.prefix.stage,retired.stage);C(!retired_status&&retired.stage==5&&!o->view.bytes&&!o->registered&&!o->acquired&&tables.pending_actor_count==count-i-1);}
 C(!pools.vectors[0].count&&!pools.vectors[3].count&&!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));C(!gh_game_object_pool_release_001fdfa8(hitstate,&frontier)&&!gh_collision_pairs_release(&pairs));free(hitstate);gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emitters);free(core);free(file);free(raw);puts("PASS realR700 five OL0E: Init/B600/DA8/parts/layers,100coldMove each,dynamic2retry,6owner refusals,fullmode3/DA8unlink/MTunchanged/heap0");
}
int main(int argc,char**argv){C(argc==3);FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long n=ftell(f);C(n>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)n);C(elf&&fread(elf,1,(size_t)n,f)==(size_t)n&&!fclose(f));gh_disc*disc;C(!gh_disc_open(argv[1],&disc));check_r700_40e(disc,elf,(size_t)n,0x700,5);gh_disc_close(disc);free(elf);return 0;}
