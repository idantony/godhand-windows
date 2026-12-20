#include "game_camera_projection.h"
#include "display_state.h"
#include "static_world_queue.h"
/* Queue capture of native commands only; it makes no GPU/pixel claim. */
typedef struct {const gh_scene_mesh_object *target;unsigned accepted,paused,geometry,setups,other;gh_object_static_command pending;gh_static_world_queue*queue;} later_bit4_queue;
static gh_object_step_status later_bit4_emit(void*context,const gh_object_static_command*command,uint32_t*pc){
 later_bit4_queue*q=context;CHECK(command->object&&command->object->constructor_complete&&command->handle==command->object->handle);
 if(command->object!=q->target){q->other++;return GH_OBJSTEP_OK;}
 if(command->kind==GH_OBJECT_NODE_GEOMETRY){q->geometry++;CHECK(0);}
 CHECK(command->kind==GH_OBJECT_SETUP&&!command->material_count&&!command->display_base0_streams);
 for(unsigned i=0;i<16;++i)CHECK(!command->materials[i]);
 if(!q->accepted){if(!q->paused)q->pending=*command;else CHECK(!memcmp(&q->pending,command,sizeof(*command)));q->paused++;*pc=0x14c6b8;return GH_OBJSTEP_CALLEE;}
 size_t index=99;gh_static_transform_frontier frontier={0};CHECK(q->queue&&!gh_static_world_queue_append(q->queue,command,&index,&frontier)&&index==0&&gh_static_world_queue_count(q->queue)==1);gh_static_world_group group;CHECK(!gh_static_world_queue_group_at(q->queue,0,&group)&&group.command.kind==GH_OBJECT_SETUP&&group.command.object==q->target&&!group.packets);q->setups++;return GH_OBJSTEP_OK;
}
static void check_later_mesh_bit4(gh_disc*disc,const void*elf,size_t elf_bytes){
 const uint16_t rooms[]={0x404,0x500,0x605};const unsigned expected[]={81,244,37},flagged[]={3,2,1};unsigned total=0,skip=0,streams=0,trans=0;
 for(unsigned c=0;c<3;++c){char path[20];CHECK(!gh_game_room_path(rooms[c],path));size_t ix;gh_disc_entry file;CHECK(!gh_disc_find(disc,path,&ix)&&!gh_disc_entry_at(disc,ix,&file));uint8_t*asset=malloc((size_t)file.size);CHECK(asset&&!gh_disc_read(disc,ix,0,asset,(size_t)file.size));const uint64_t immutable=stage2_source_hash(asset,(size_t)file.size);
  gh_bundle room;gh_heap*heap;gh_room_pools pools={0};CHECK(!gh_bundle_open(asset,(size_t)file.size,&room)&&!gh_heap_create(32*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
  gh_game_world_light*light=calloc(1,sizeof(*light));gh_stage_textures*textures;CHECK(light&&!gh_game_world_light_construct_002d6d80(light)&&!gh_game_world_light_initialize_with_heap_002d6f40(light,&room,heap)&&!gh_stage_textures_create(&textures));
  gh_boot_work work={.room=rooms[c]};uint8_t serial=254;gh_game_scene_tables tables={0};gh_scene_meshes meshes={.factory_serial=&serial};const gh_scene_mesh_construction_bindings build={textures,light,elf,elf_bytes};CHECK(!gh_scene_meshes_bind_construction(&meshes,&build));
  const int rounding=fegetround();CHECK(!fesetround(FE_DOWNWARD));gh_scene_mesh_status result=gh_scene_meshes_construct_0031d1b0(&meshes,&tables,&work,&room,&pools,heap);
  if(result)fprintf(stderr,"later Init room%X index%zu pc%X status%d\n",rooms[c],meshes.current_index,meshes.frontier,result);
  CHECK(!result&&!meshes.frontier&&meshes.count==expected[c]&&meshes.constructed_count==expected[c]&&serial==(uint8_t)(254+expected[c])&&fegetround()==FE_DOWNWARD);CHECK(!fesetround(rounding));
  unsigned found=0;
  for(size_t i=0;i<meshes.count;++i){const gh_scene_mesh_object*o;CHECK(!gh_scene_meshes_object_at(&meshes,i,&o)&&o->constructor_complete&&!o->render_ready);void*registered=NULL;CHECK(!gh_room_object_lookup(&pools,o->handle,GH_ROOM_OBJECT_SCROLL_MESH,&meshes,&registered)&&registered==o);
   const uint32_t flags=o->descriptor.mesh.flags,node=u32((uint8_t*)o->node+0x380);CHECK(!!(node&1u)==!!(flags&0x10u));
   if(flags&0x10u){found++;CHECK(flags==(rooms[c]==0x500?0x40000010u:0x30u));}
  }CHECK(found==flagged[c]);skip+=found;
  const size_t held=gh_heap_used(heap);CHECK(!gh_scene_meshes_construct_0031d1b0(&meshes,&tables,&work,&room,&pools,heap)&&gh_heap_used(heap)==held&&serial==(uint8_t)(254+expected[c]));
  gh_game_init_state*init=calloc(1,sizeof(*init));CHECK(init);gh_game_init_state_initialize(init);const gh_game_mt mt=init->random;
  gh_game_pl_camera camera={0};CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));const float identity[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};memcpy(camera.fields,identity,64);
  gh_game_title_player player={0};int present;CHECK(!gh_game_player_construct_00312f00(&player,&pools,&work,&present)&&present);gh_scene_at_manager at={0};CHECK(!gh_scene_at_initialize_units_002c0f90(&at,&room,heap,rooms[c],1));
  gh_game_object_step step={0};CHECK(!gh_game_object_step_construct_002c53a8(&step,init));const gh_object_static_bindings binding={.meshes=&meshes,.scene_at=&at,.camera=&camera,.player=&player.view,.textures=textures,.world_light=light};CHECK(!gh_game_object_step_bind_static(&step,&binding,elf,elf_bytes));const float dt=.5f;memcpy((uint8_t*)&work+0x574,&dt,4);step.ratio10_bits=0x3f800000;
  const unsigned ticks[]={0,37,3601};
  for(unsigned sample=0;sample<3;++sample){memcpy((uint8_t*)&work+0x210,&ticks[sample],4);for(size_t i=0;i<meshes.count;++i){const gh_scene_mesh_object*o;CHECK(!gh_scene_meshes_object_at(&meshes,i,&o));uint32_t pc=0;CHECK(!fesetround(FE_UPWARD));gh_object_step_status e=gh_object_static_move_one(&step,(gh_scene_mesh_object*)o,&work,&pc);if(e)fprintf(stderr,"later Move room%X index%zu pc%X status%d\n",rooms[c],i,pc,e);CHECK(!e&&!pc&&!step.move_object_stage&&fegetround()==FE_UPWARD);CHECK(!fesetround(rounding));}
   uint32_t pc=0;CHECK(!gh_game_object_step_forward_scroll_002c5470(&step,&pools,&work,&pc)&&!pc);
  }
  /* Real material decoding stays callable even for authored no-geometry
   * nodes; Trans itself must not touch that consumer for these six nodes. */
  for(size_t i=0;i<meshes.count;++i){const gh_scene_mesh_object*o;CHECK(!gh_scene_meshes_object_at(&meshes,i,&o));for(unsigned sub=0;sub<o->descriptor.submesh_count;++sub){const gh_stage_material*m;gh_scene_mesh_status e=gh_scene_meshes_material_00148d30(&meshes,i,sub,textures,&m);if(e)fprintf(stderr,"later material room%X index%zu sub%u pc%X status%d\n",rooms[c],i,sub,meshes.frontier,e);CHECK(!e);if(m)CHECK(m->rgba_gs&&m->draw_tcc==1);streams++;}}
  gh_display_state display;CHECK(!gh_display_state_from_elf(&display,elf,elf_bytes)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));const gh_camera_projection_display config={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
  /* Aim the actual projected camera at each unchanged authored world box.
   * No mesh visibility flags, matrices or registry memberships are forged. */
  for(size_t i=0;i<meshes.count;++i){const gh_scene_mesh_object*o;CHECK(!gh_scene_meshes_object_at(&meshes,i,&o));if(!(o->descriptor.mesh.flags&0x10u))continue;const uint8_t*p=o->allocation.pointer;float center[3],local[3];memcpy(local,p+0x260,12);
   for(unsigned row=0;row<3;++row){float translation;memcpy(&translation,p+0xb0+4*row,4);double v=translation;for(unsigned col=0;col<3;++col){float m;memcpy(&m,p+0x80+col*16+row*4,4);v+=(double)m*local[col];}center[row]=(float)v;}
   float eye[3]={center[0],center[1],center[2]-20.0f};memcpy(camera.fields+0x210,eye,12);memcpy(camera.fields+0x200,center,12);uint32_t pc=0;CHECK(!gh_game_camera_project_00138740(&camera,&config,&pc));gh_game_render_projection projection;CHECK(!gh_game_render_projection_001538f0(&projection,&camera,&config,&pc));
   for(unsigned parity=0;parity<2;++parity){memcpy((uint8_t*)&work+0x210,&parity,4);later_bit4_queue q={.target=o};gh_game_object_step tr={0};CHECK(!gh_game_object_step_construct_002c53a8(&tr,init));gh_object_static_bindings tb=binding;tb.projection=&projection;tb.emit=later_bit4_emit;tb.context=&q;CHECK(!gh_game_object_step_bind_static(&tr,&tb,elf,elf_bytes));unsigned visits[16];for(unsigned j=0;j<o->descriptor.submesh_count;++j)visits[j]=o->materials[j].consumer_visits;
    /* Component entry at the preceding-object-complete iterator boundary.
     * Membership/handle/object remain canonical and unchanged. Earlier room
     * Trans is explicitly outside this proof (R404 first node stops2D81A0). */
    const gh_room_vector*all;CHECK(!gh_room_registry_view(&pools,0x754c30,&all));size_t position=all->count;for(size_t n=0;n<all->count;++n)if(u32((uint8_t*)all->allocation.pointer+4*n)==o->handle){CHECK(position==all->count);position=n;}CHECK(position<all->count);
    tr.trans_stage=1;tr.trans_index=position;tr.trans_pools=&pools;tr.trans_work=&work;CHECK(!gh_static_world_queue_create(&q.queue));
    gh_object_step_status e=gh_game_objects_trans_static_0030f650(&tr,&pools,&work,&pc);if(e!=GH_OBJSTEP_CALLEE||pc!=0x14c6b8||tr.pending.object!=o)fprintf(stderr,"later Trans room%X target%zu index%zu pc%X status%d phase%u paused%u\n",rooms[c],i,tr.trans_index,pc,e,tr.trans_phase,q.paused);
    CHECK(e==GH_OBJSTEP_CALLEE&&pc==0x14c6b8&&tr.pending.object==o&&tr.trans_phase==4&&q.paused==1&&!q.geometry&&!q.setups&&o->object_program[parity]==0x80000000u);
    CHECK(gh_game_objects_trans_static_0030f650(&tr,&pools,&work,&pc)==GH_OBJSTEP_CALLEE&&pc==0x14c6b8&&q.paused==2&&!q.geometry&&!q.setups);
    for(unsigned j=0;j<o->descriptor.submesh_count;++j)CHECK(o->materials[j].consumer_visits==visits[j]);
    q.accepted=1;e=gh_game_objects_trans_static_0030f650(&tr,&pools,&work,&pc);CHECK((!e||e==GH_OBJSTEP_UNSUPPORTED)&&tr.trans_index>position&&q.setups==1&&!q.geometry&&!o->render_ready);gh_static_world_queue_destroy(q.queue);trans++;
   }
  }
  CHECK(!memcmp(&mt,&init->random,sizeof(mt))&&stage2_source_hash(asset,(size_t)file.size)==immutable);total+=(unsigned)meshes.count;
  CHECK(!gh_game_title_player_release(&player)&&!gh_scene_at_units_release(&at)&&!gh_scene_meshes_release_prefix(&meshes)&&!pools.vectors[0].count&&!pools.vectors[1].count&&!pools.blocks[1].used_count);gh_stage_textures_destroy(textures);CHECK(!gh_game_world_light_release_presets(light)&&!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(init);free(light);free(asset);
 }
 CHECK(total==362&&skip==6&&trans==12&&streams);printf("PASS R404/R500/R605: %u real meshes Init/threeMoves/late/materials%u/retirement,6 authored bit4->node no-geometry,12 Trans components at canonical iterator boundary setup-only + paused retries,noMT/immutable resources;earlier full-room Trans excluded\n",total,streams);
}
