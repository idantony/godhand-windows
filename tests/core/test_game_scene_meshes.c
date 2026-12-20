#include "game_scene_meshes.h"
#include "game_object_step.h"
#include "game_stage.h"
#include "game_room_pack.h"
#include "scene_at_units.h"
#include <fenv.h>
#include <math.h>
#include "../platform/disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t u32(const uint8_t*p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
gh_object_step_status gh_object_static_move_one(gh_game_object_step *,gh_scene_mesh_object *,
                                              const gh_boot_work *,uint32_t *);

static void r102_transform(gh_disc *disc,const void *elf,size_t elf_bytes,
                           gh_stage_textures *textures,const gh_game_world_light *light)
{
 size_t index;
 gh_disc_entry file;
 CHECK(gh_disc_find(disc,"st1/r102.dat",&index)==GH_DISC_OK&&gh_disc_entry_at(disc,index,&file)==GH_DISC_OK);
 uint8_t *asset=malloc((size_t)file.size);
 gh_bundle room;
 CHECK(asset&&gh_disc_read(disc,index,0,asset,(size_t)file.size)==GH_DISC_OK&&
       gh_bundle_open(asset,(size_t)file.size,&room)==GH_BUNDLE_OK);
 gh_heap *heap;
 gh_room_pools pools={0};
 CHECK(gh_heap_create(32*1024*1024,&heap)==GH_MEM_OK&&
       gh_game_room_pools_initialize_002a5d80(&pools,&room,heap)==GH_POOL_OK);
 gh_game_scene_tables tables={0};
 gh_boot_work work={.room=0x102};
 uint8_t serial=0;
 gh_scene_meshes meshes={.factory_serial=&serial};
 const gh_scene_mesh_construction_bindings bindings={textures,light,elf,elf_bytes};
 CHECK(gh_scene_meshes_bind_construction(&meshes,&bindings)==GH_MESH_OK);
 CHECK(gh_scene_meshes_construct_0031d1b0(&meshes,&tables,&work,&room,&pools,heap)==GH_MESH_OK);
 CHECK(meshes.count==meshes.constructed_count);
 static gh_game_init_state init;
 gh_game_init_state_initialize(&init);
 const gh_game_pl_camera camera={.constructed=1};
 uint8_t player_bytes[0xc0]={0};
 const gh_title_player_view player={.bytes=player_bytes,.size=sizeof(player_bytes),.alias_f0=player_bytes+0xb0};
 gh_game_object_step step={.init=&init,.ratio10_bits=0x3f000000,
                           .static_objects={.camera=&camera,.player=&player}};
 const float half=0.5f;
 memcpy((uint8_t *)&work+0x574,&half,sizeof(half));
 unsigned fans=0,scale_meshes=0;
 for(size_t i=0;i<meshes.count;++i){
  const gh_scene_mesh_object *object;
  CHECK(gh_scene_meshes_object_at(&meshes,i,&object)==GH_MESH_OK);
  const char *name=object->descriptor.mesh.name;
  uint8_t *root=object->allocation.pointer;
  if(!strncmp(name,"_5z_fa",6)){
   ++fans;
   CHECK((u32(root+0x350)&0x10000000u)&&u32(root+0x344)==0x3c8efa35&&!u32(root+0x104));
   const int rounding=fegetround();
   uint32_t frontier=0;
   CHECK(!fesetround(FE_DOWNWARD));
   CHECK(gh_object_static_move_one(&step,(gh_scene_mesh_object *)object,&work,&frontier)==GH_OBJSTEP_OK&&
         !frontier&&fegetround()==FE_DOWNWARD&&!step.move_object_stage);
   CHECK(!fesetround(rounding));
   CHECK(root[0x140]==4&&u32(root+0x104)==0x3b8efa35&&u32(root+0x88)>0x80000000u);
   CHECK(gh_object_static_move_one(&step,(gh_scene_mesh_object *)object,&work,&frontier)==GH_OBJSTEP_OK&&!frontier&&
         u32(root+0x104)==0x3c0efa35);
  }else if(!strcmp(name,"_22b")&&object->descriptor.script_index==14){
   ++scale_meshes;
   CHECK(!(u32(root+0x350)&0x10000000u)&&u32(root+0x80)==0x40000000&&
         u32(root+0x94)==0x3f800000&&u32(root+0xa8)==0x40000000&&u32(root+0x120)==0x40000000);
  }
 }
 CHECK(fans==2&&scale_meshes==1);
 CHECK(gh_scene_meshes_release_prefix(&meshes)==GH_MESH_OK&&
       gh_game_room_pools_release(&pools)==GH_POOL_OK&&!gh_heap_used(heap)&&gh_heap_destroy(heap)==GH_MEM_OK);
 free(asset);
}

static uint64_t stage2_source_hash(const uint8_t *p,size_t n)
{uint64_t v=UINT64_C(14695981039346656037);for(size_t i=0;i<n;i++)v=(v^p[i])*UINT64_C(1099511628211);return v;}
static void stage2_meshes(gh_disc *disc,const void *elf,size_t elf_bytes,
 gh_stage_textures *textures,const gh_game_world_light *light)
{
 const unsigned counts[]={303,332,101,72,228,149,111,301};unsigned fixed=0,fast=0,yaw=0,total=0;
 for(unsigned room_number=0x200;room_number<=0x207;room_number++){
  char path[20];CHECK(!gh_game_room_path((uint16_t)room_number,path));
  size_t index;gh_disc_entry file;CHECK(!gh_disc_find(disc,path,&index)&&!gh_disc_entry_at(disc,index,&file));
  uint8_t *asset=malloc((size_t)file.size);CHECK(asset&&!gh_disc_read(disc,index,0,asset,(size_t)file.size));
  const uint64_t immutable=stage2_source_hash(asset,(size_t)file.size);
  gh_bundle room;CHECK(!gh_bundle_open(asset,(size_t)file.size,&room));
  gh_heap *heap=NULL;gh_room_pools pools={0};CHECK(!gh_heap_create(32*1024*1024,&heap)&&
    !gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
  gh_game_scene_tables tables={0};gh_boot_work work={.room=(uint16_t)room_number};
  uint8_t serial=254;gh_scene_meshes meshes={.factory_serial=&serial};
  const gh_scene_mesh_construction_bindings bindings={textures,light,elf,elf_bytes};
  if(room_number==0x201){
   CHECK(gh_scene_meshes_construct_0031d1b0(&meshes,&tables,&work,&room,&pools,heap)==GH_MESH_UNSUPPORTED&&
     meshes.frontier==0x155678&&serial==255&&!meshes.first.constructor_complete);
   const uint32_t original=meshes.first.descriptor.mesh.flags;
   meshes.first.descriptor.mesh.flags|=0x80000u;CHECK(!gh_scene_meshes_bind_construction(&meshes,&bindings));
   CHECK(gh_scene_meshes_construct_0031d1b0(&meshes,&tables,&work,&room,&pools,heap)==GH_MESH_UNSUPPORTED&&
     meshes.frontier==0x31d3d0&&meshes.current_index==0&&!meshes.first.constructor_complete&&
     !meshes.first.object_packet_allocation.pointer&&serial==255);
   meshes.first.descriptor.mesh.flags=original;
  }else CHECK(!gh_scene_meshes_bind_construction(&meshes,&bindings));
  gh_scene_mesh_status built=gh_scene_meshes_construct_0031d1b0(&meshes,&tables,&work,&room,&pools,heap);
  if(built)fprintf(stderr,"stage2 mesh room%X status%d pc%X index%zu\n",room_number,built,meshes.frontier,meshes.current_index);
  CHECK(!built&&meshes.count==counts[room_number-0x200]&&meshes.constructed_count==meshes.count&&
    serial==(uint8_t)(254+meshes.count));total+=(unsigned)meshes.count;
  gh_game_init_state *init=calloc(1,sizeof(*init));CHECK(init);gh_game_init_state_initialize(init);
  gh_game_pl_camera camera={0};CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
  const float identity[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};memcpy(camera.fields,identity,sizeof(identity));
  const float camera_yaw=.5f;memcpy(camera.fields+0x224,&camera_yaw,4);
  gh_game_title_player player={0};int present=0;CHECK(!gh_game_player_construct_00312f00(&player,&pools,&work,&present)&&present);
  gh_scene_at_manager at={0};CHECK(!gh_scene_at_initialize_units_002c0f90(&at,&room,heap,(uint16_t)room_number,1));
  gh_game_object_step step={0};CHECK(!gh_game_object_step_construct_002c53a8(&step,init));
  gh_object_static_bindings static_bindings={.meshes=&meshes,.scene_at=&at,.camera=&camera,.player=&player.view,.textures=textures,.world_light=light};
  CHECK(!gh_game_object_step_bind_static(&step,&static_bindings,elf,elf_bytes));
  const float half=.5f;memcpy((uint8_t *)&work+0x574,&half,4);step.ratio10_bits=0x3f800000;
  const uint32_t tick=37;memcpy((uint8_t *)&work+0x210,&tick,4);
  for(size_t i=0;i<meshes.count;i++){
   const gh_scene_mesh_object *object;CHECK(!gh_scene_meshes_object_at(&meshes,i,&object)&&object->constructor_complete);
   uint8_t *root=object->allocation.pointer;const uint32_t flags=object->descriptor.mesh.flags;
   if(flags&0x8000u){fixed++;CHECK(u32(root+0x2c0)==3&&u32(root+0x2c4)==1&&root[0x2ac]==3&&!root[0x2ad]);}
   uint32_t pc=0;CHECK(!fesetround(FE_UPWARD));
   gh_object_step_status moved=gh_object_static_move_one(&step,(gh_scene_mesh_object *)object,&work,&pc);
   if(moved)fprintf(stderr,"stage2 Move room%X index%zu flags%X pc%X\n",room_number,i,flags,pc);
   CHECK(!moved&&!pc&&fegetround()==FE_UPWARD&&!step.move_object_stage);CHECK(!fesetround(FE_TONEAREST));
   if(room_number==0x206&&(flags&0x40u)){
    const uint8_t *raw=object->descriptor.script.bytes+object->descriptor.mesh.descriptor_offset;fast++;
    float actual;memcpy(&actual,root+0x310,4);
    const double amplitude=(double)raw[0x4b]/510.0;
    double expected=(cos(((double)raw[0x4a]/128.0-1.0)*3.1415927410125732421875*37.0)+1.0)*amplitude;
    if(raw[0x4a]&&raw[0x4b])CHECK(fabs((double)actual-expected)<.00001);
    else CHECK(actual==1.0f); /* Authored bl6/bl7 amplitude is zero. */
   }
  }
  CHECK(!fesetround(FE_DOWNWARD));
  CHECK(!gh_game_object_step_forward_scroll_002c5470(&step,&pools,&work,&(uint32_t){0})&&fegetround()==FE_DOWNWARD);
  CHECK(!fesetround(FE_TONEAREST));
  for(size_t i=0;i<meshes.count;i++){
   const gh_scene_mesh_object *object;CHECK(!gh_scene_meshes_object_at(&meshes,i,&object));
   if((object->descriptor.mesh.flags&0x06000020u)==0x02000000u){
    yaw++;CHECK(u32((uint8_t *)object->allocation.pointer+0x104)==0x3f000000u&&((uint8_t *)object->allocation.pointer)[0x140]==4);
   }
  }
  if(room_number==0x201){
   const gh_scene_mesh_object *bad=NULL;
   for(size_t i=0;i<meshes.count&&!bad;i++){
    const gh_scene_mesh_object *object;CHECK(!gh_scene_meshes_object_at(&meshes,i,&object));
    if((object->descriptor.mesh.flags&0x06000020u)==0x02000000u)bad=object;
   }
   CHECK(bad);uint8_t *root=bad->allocation.pointer;const uint8_t count=root[0x2b4];root[0x2b4]=1;
   const float changed_yaw=.75f;memcpy(camera.fields+0x224,&changed_yaw,4);uint32_t frontier=0;
   CHECK(gh_game_object_step_forward_scroll_002c5470(&step,&pools,&work,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x319608);
   for(size_t i=0;i<meshes.count;i++){
    const gh_scene_mesh_object *object;CHECK(!gh_scene_meshes_object_at(&meshes,i,&object));
    if((object->descriptor.mesh.flags&0x06000020u)==0x02000000u)CHECK(u32((uint8_t *)object->allocation.pointer+0x104)==0x3f000000u);
   }
   root[0x2b4]=count;CHECK(!gh_game_object_step_forward_scroll_002c5470(&step,&pools,&work,&frontier));
   CHECK(u32(root+0x104)==0x3f400000u);
  }
  CHECK(!gh_game_title_player_release(&player));
  if(room_number==0x201){
   const gh_scene_mesh_object *priority=NULL;
   for(size_t i=0;i<meshes.count;i++){
    const gh_scene_mesh_object *object;CHECK(!gh_scene_meshes_object_at(&meshes,i,&object));
    uint8_t *root=object->allocation.pointer;const uint32_t hidden=u32(root+0x250)|2u;memcpy(root+0x250,&hidden,4);
    if(!priority&&(object->descriptor.mesh.flags&0x8000u))priority=object;
   }
   CHECK(priority);uint8_t *root=priority->allocation.pointer;
   const uint32_t visible=u32(root+0x250)&~2u;memcpy(root+0x250,&visible,4);
   float view[16];memcpy(view,identity,sizeof(view));
   for(unsigned row=0;row<3;row++){
    float center=0;for(unsigned axis=0;axis<3;axis++){float m,c;memcpy(&m,root+0x80+axis*16+row*4,4);memcpy(&c,root+0x260+axis*4,4);center+=m*c;}
    float translation;memcpy(&translation,root+0xb0+row*4,4);view[12+row]=-center-translation;
   }
   memcpy(camera.fields+0x80,view,sizeof(view));uint32_t frontier=0;
   /* Real14A3E8 finishes using fixed depth3 before the genuine missing
    * projection dependency. This is a bounded native command proof. */
   gh_object_step_status trans=gh_game_objects_trans_static_0030f650(&step,&pools,&work,&frontier);
   if(trans!=GH_OBJSTEP_UNSUPPORTED||frontier!=0x14d0e8||step.pending.object!=priority)
    fprintf(stderr,"R201 fixed Trans status%d pc%X phase%u index%zu pending%p expected%p depth%u\n",trans,frontier,step.trans_phase,step.trans_index,(const void *)step.pending.object,(const void *)priority,(unsigned)root[0x2ac]);
   CHECK(trans==GH_OBJSTEP_UNSUPPORTED&&
     frontier==0x14d0e8&&step.trans_phase==1&&step.pending.object==priority&&root[0x2ac]==3&&!root[0x2ad]&&!priority->render_ready);
   CHECK(gh_game_objects_trans_static_0030f650(&step,&pools,&work,&frontier)==GH_OBJSTEP_UNSUPPORTED&&
     frontier==0x14d0e8&&root[0x2ac]==3&&!root[0x2ad]);
   gh_game_object_step refused=step;refused.trans_stage=refused.trans_phase=0;refused.trans_index=0;
   memset(&refused.pending,0,sizeof(refused.pending));const uint32_t invalid_mode=7,fixed_mode=3;
   memcpy(root+0x2c0,&invalid_mode,4);
   CHECK(gh_game_objects_trans_static_0030f650(&refused,&pools,&work,&frontier)==GH_OBJSTEP_UNSUPPORTED&&
     frontier==0x14a3e8&&root[0x2ac]==3&&!root[0x2ad]);memcpy(root+0x2c0,&fixed_mode,4);
  }
  CHECK(!gh_scene_at_units_release(&at));free(init);
  CHECK(!gh_scene_meshes_release_prefix(&meshes)&&!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
  CHECK(stage2_source_hash(asset,(size_t)file.size)==immutable);free(asset);
 }
 CHECK(total==1597&&fixed==2&&fast==2&&yaw);
 printf("PASS real stage2 SCP: %u meshes across eight rooms, two fixed priorities/two bit6 descriptors and %u original yaw-only forwards; mutation/retry, FEnv and scoped cleanup\n",total,yaw);
}

#include "r300_mesh_flags_fixture.inc"
#include "later_mesh_bit4_fixture.inc"

int main(int argc,char**argv){
 CHECK(argc==2||(argc==3&&!strcmp(argv[2],"--stage3flags")));gh_disc*d;CHECK(gh_disc_open(argv[1],&d)==GH_DISC_OK);size_t ix;gh_disc_entry file;
 CHECK(gh_disc_find(d,"st1/r100.dat",&ix)==GH_DISC_OK&&gh_disc_entry_at(d,ix,&file)==GH_DISC_OK&&file.size==1440352);
 size_t elf_bytes=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(elf_bytes);uint8_t cold=0x5a;CHECK(elf&&gh_disc_read_boot_elf(d,0,elf,elf_bytes)==GH_DISC_OK);
 if(argc==3){check_stage3_mesh_flags(d,elf,elf_bytes);check_later_mesh_bit4(d,elf,elf_bytes);free(elf);gh_disc_close(d);return 0;}
 CHECK(gh_scene_mesh_factory_serial_from_elf(elf,elf_bytes,&cold)==GH_MESH_OK);printf("actualELF factory3C3D18 coldbyte%u\n",cold);
 CHECK(gh_scene_mesh_factory_serial_from_elf(elf,51,&cold)==GH_MESH_BOUNDS);elf[5]=2;CHECK(gh_scene_mesh_factory_serial_from_elf(elf,elf_bytes,&cold)==GH_MESH_UNSUPPORTED);elf[5]=1;
 /* Synthetic ELF bounds only: explicit declared BSS and overlapping mappings. */
 uint8_t tiny[116]={0};memcpy(tiny,"\177ELF\1\1\1",7);tiny[18]=8;tiny[28]=52;tiny[42]=32;tiny[44]=1;
 tiny[52]=1;tiny[56]=116;tiny[60]=0x18;tiny[61]=0x3d;tiny[62]=0x3c;tiny[72]=1;
 cold=99;CHECK(gh_scene_mesh_factory_serial_from_elf(tiny,sizeof(tiny),&cold)==GH_MESH_OK&&cold==0);
 tiny[44]=2;memcpy(tiny+84,tiny+52,32);CHECK(gh_scene_mesh_factory_serial_from_elf(tiny,sizeof(tiny),&cold)==GH_MESH_BOUNDS);
 uint8_t*raw=malloc((size_t)file.size);CHECK(raw&&gh_disc_read(d,ix,0,raw,(size_t)file.size)==GH_DISC_OK);
 gh_bundle room;CHECK(gh_bundle_open(raw,(size_t)file.size,&room)==GH_BUNDLE_OK);gh_heap*heap;
 CHECK(gh_heap_create(32*1024*1024,&heap)==GH_MEM_OK);gh_room_pools pools={0};
 CHECK(gh_game_room_pools_initialize_002a5d80(&pools,&room,heap)==GH_POOL_OK);
 size_t initial=gh_heap_used(heap);int objects[3],owners[2];uint32_t h1,h2,h3;void*found;
 CHECK(gh_room_object_register(&pools,&objects[0],&owners[0],7,3,&h1)==GH_POOL_OK);
 CHECK(u32(pools.vectors[0].allocation.pointer)==h1&&u32(pools.vectors[1].allocation.pointer)==h1);
 CHECK(gh_room_object_register(&pools,&objects[1],&owners[1],8,9,&h2)==GH_POOL_OK&&h2!=h1);
 CHECK(gh_room_object_register(&pools,&objects[0],&owners[1],9,3,&h3)==GH_POOL_BUSY);
 CHECK(gh_room_object_lookup(&pools,h1,7,&owners[0],&found)==GH_POOL_OK&&found==&objects[0]);
 CHECK(gh_room_object_lookup(&pools,h1,8,&owners[0],&found)==GH_POOL_ARGUMENT&&!found);
 CHECK(gh_room_object_unregister(&pools,h1,&owners[1])==GH_POOL_ARGUMENT&&pools.vectors[0].count==2);
 CHECK(gh_game_room_pools_release(&pools)==GH_POOL_UNSUPPORTED&&pools.failed_entry==0x30f8b0&&gh_heap_used(heap)==initial);
 CHECK(gh_room_object_unregister(&pools,h1,&owners[0])==GH_POOL_OK&&u32(pools.vectors[0].allocation.pointer)==h2);
 CHECK(gh_room_object_register(&pools,&objects[2],&owners[0],7,3,&h3)==GH_POOL_OK&&h3>h2);
 CHECK(gh_room_object_unregister(&pools,h3,&owners[0])==GH_POOL_OK&&gh_room_object_unregister(&pools,h2,&owners[1])==GH_POOL_OK);
 gh_game_scene_tables tables={0};gh_boot_work work={0};gh_scene_meshes meshes={0};((uint8_t*)&work)[0x600]=0x55;((uint8_t*)&work)[0x601]=0xa1;((uint8_t*)&work)[0x602]=0xb2;((uint8_t*)&work)[0x603]=0xc3;
 CHECK(gh_scene_meshes_construct_0031d1b0(&meshes,&tables,&work,&room,&pools,heap)==GH_MESH_UNSUPPORTED&&meshes.frontier==0x30fe68);
 CHECK(((uint8_t*)&work)[0x600]==0&&((uint8_t*)&work)[0x601]==0xa1&&((uint8_t*)&work)[0x602]==0xb2&&((uint8_t*)&work)[0x603]==0xc3);
 CHECK(meshes.count==156&&meshes.first.allocation.pointer&&!meshes.first.handle&&!pools.vectors[0].count);
 CHECK(tables.scroll_texture.bytes&&tables.scroll_texture.size==465152&&u32((uint8_t*)&work+0x5fc)==1);
 CHECK(!memcmp(meshes.descriptors[0].mesh.name,"zzz_H04c",8));
 size_t streams=0,vertices=0;int16_t min[3]={32767,32767,32767},max[3]={-32768,-32768,-32768};
 for(size_t i=0;i<meshes.count;i++){
  const gh_scene_mesh_descriptor*m=&meshes.descriptors[i];CHECK(m->mesh.data_num==1&&m->submesh_count>0&&m->submesh_count<=16);
  for(unsigned j=0;j<m->submesh_count;j++){gh_scene_mesh_stream s;CHECK(gh_scene_mesh_stream_at(m,j,&s)==GH_MESH_OK);streams++;vertices+=s.vertices;
   for(size_t k=0;k<s.vertices;k++){int16_t xyz[3];uint16_t w;CHECK(gh_scene_mesh_position(&s,k,xyz,&w)==GH_MESH_OK);for(unsigned axis=0;axis<3;axis++){if(xyz[axis]<min[axis])min[axis]=xyz[axis];if(xyz[axis]>max[axis])max[axis]=xyz[axis];}}
  }
 }
 gh_scene_mesh_stream s;int16_t xyz[3];uint16_t w;
 CHECK(gh_scene_mesh_stream_at(&meshes.descriptors[0],0,&s)==GH_MESH_OK&&s.vertices==48&&s.material==37&&s.header_offset==128&&s.position_offset==160&&s.uv_offset==544&&s.color_offset==736);
 CHECK(gh_scene_mesh_position(&s,0,xyz,&w)==GH_MESH_OK&&xyz[0]==73&&xyz[1]==33&&xyz[2]==63&&w==0x8000);
 CHECK(gh_scene_mesh_position(&s,48,xyz,&w)==GH_MESH_BOUNDS);
 gh_scene_mesh_descriptor invalid=meshes.descriptors[0];invalid.mesh.data_offset=invalid.script.size-8;
 CHECK(gh_scene_mesh_stream_at(&invalid,0,&s)==GH_MESH_BOUNDS);
 CHECK(gh_scene_meshes_release_prefix(&meshes)==GH_MESH_OK&&gh_heap_used(heap)==initial);
 uint8_t serial=254;meshes.factory_serial=&serial;
 CHECK(gh_scene_meshes_construct_0031d1b0(&meshes,&tables,&work,&room,&pools,heap)==GH_MESH_UNSUPPORTED&&meshes.frontier==0x155678&&serial==255);
 CHECK(meshes.first.node_handle && meshes.first.packet_allocation.pointer && meshes.first.packet_bytes==608 && meshes.first.test==0x507fd && pools.blocks[1].used_count==1);
 CHECK(pools.vectors[0].count==1&&pools.vectors[1].count==1&&meshes.first.handle>h3);
 CHECK(gh_room_object_lookup(&pools,meshes.first.handle,GH_ROOM_OBJECT_SCROLL_MESH,&meshes,&found)==GH_POOL_OK&&found==&meshes.first);
 uint8_t*b=meshes.first.allocation.pointer;CHECK(b[0x2fc]==254&&u32(b+0x110)==0x3f800000&&u32(b+0x2c0)==10&&b[0x2b0]==200&&b[0x2be]==254);
 CHECK(meshes.first.local_matrix_offset==0x30&&meshes.first.rotation_matrix_offset==0xb0);
 CHECK(gh_scene_meshes_construct_0031d1b0(&meshes,&tables,&work,&room,&pools,heap)==GH_MESH_UNSUPPORTED&&serial==255&&pools.vectors[0].count==1);
 gh_stage_textures*textures;gh_game_world_light*light=calloc(1,sizeof(*light));CHECK(light&&gh_stage_textures_create(&textures)==GH_STAGE_OK&&gh_game_world_light_construct_002d6d80(light)==GH_LIGHT_OK);
 light->scalar[4]=0xaa;light->scalar[5]=0x55;light->scalar[6]=0x33;light->scalar[7]=0xff;gh_scene_mesh_construction_bindings bindings={textures,light,elf,elf_bytes};CHECK(gh_scene_meshes_bind_construction(&meshes,&bindings)==GH_MESH_OK);
 size_t before_finish=gh_heap_used(heap);uint8_t*rotation=(uint8_t*)meshes.first.descriptor.script.bytes+meshes.first.descriptor.mesh.descriptor_offset+0x1c;rotation[2]=0x80;rotation[3]=0x40;
 CHECK(gh_scene_meshes_construct_0031d1b0(&meshes,&tables,&work,&room,&pools,heap)==GH_MESH_UNSUPPORTED&&meshes.frontier==0x147728&&!meshes.first.constructor_complete&&gh_heap_used(heap)==before_finish);rotation[2]=rotation[3]=0;
 int rounding=fegetround();CHECK(fesetround(FE_DOWNWARD)==0);gh_scene_mesh_status status=gh_scene_meshes_construct_0031d1b0(&meshes,&tables,&work,&room,&pools,heap);printf("construction status%d frontier%08x current%zu completed%zu serial%u\n",status,meshes.frontier,meshes.current_index,meshes.constructed_count,serial);CHECK(status==GH_MESH_OK&&!meshes.frontier&&meshes.current_index==156&&meshes.constructed_count==156&&serial==154&&pools.vectors[0].count==156&&pools.vectors[1].count==156&&pools.blocks[1].used_count==156&&fegetround()==FE_DOWNWARD);CHECK(fesetround(rounding)==0);
 CHECK(meshes.first.constructor_complete&&!meshes.first.render_ready&&meshes.first.materials[0].owner==textures&&meshes.first.materials[0].slot==37&&meshes.first.materials[0].tm3_override_required&&!meshes.first.materials[0].initial_resolved);
 CHECK(meshes.first.fog_rgb==0x3355aa);float actual_bounds[6];memcpy(actual_bounds,b+0x260,24);CHECK(actual_bounds[0]==0.0f&&fabsf(actual_bounds[1]-.335f)<.000001f&&fabsf(actual_bounds[2]+.375f)<.000001f&&actual_bounds[3]==.75f&&fabsf(actual_bounds[4]-1.215f)<.000001f&&fabsf(actual_bounds[5]-1.325f)<.000001f);
 for(unsigned parity=0;parity<2;parity++)for(unsigned matrix=0;matrix<2;matrix++)for(unsigned i=0;i<16;i++)CHECK(u32((uint8_t*)meshes.first.node+0x170+parity*0xd0+matrix*0x80+i*4)==(i%5==0?0x3f800000u:0));
 CHECK(meshes.first.object_packet_allocation.pointer&&meshes.first.node_program[0]==0x8000000au&&meshes.first.node_program[1]==0x8000000au&&meshes.first.object_program[0]==10&&meshes.first.object_program[1]==10);
 CHECK(u32(b+0x250)==0x400480&&u32(b+0x254)==0xc0000000&&u32((uint8_t*)meshes.first.node+0x380)==0x1005000&&b[0x32c]==1&&b[0x2b0]==30&&u32(b+0x2b8)==0x40a00000);
 CHECK(!memcmp(b+0xb0,meshes.descriptors[0].script.bytes+meshes.descriptors[0].mesh.descriptor_offset+0x28,12));
 for(size_t index=0;index<156;index++){const gh_scene_mesh_object*obj;CHECK(gh_scene_meshes_object_at(&meshes,index,&obj)==GH_MESH_OK&&obj->constructor_complete&&!obj->render_ready);CHECK(gh_room_object_lookup(&pools,obj->handle,GH_ROOM_OBJECT_SCROLL_MESH,&meshes,&found)==GH_POOL_OK&&found==obj);}
 const gh_scene_mesh_object*rotated;CHECK(gh_scene_meshes_object_at(&meshes,153,&rotated)==GH_MESH_OK);float rotated_matrix[16];memcpy(rotated_matrix,(uint8_t*)rotated->allocation.pointer+0x80,64);double angle=.26179900765419006;
 CHECK(fabs((double)rotated_matrix[0]-cos(angle))<.000002&&fabs((double)rotated_matrix[2]+sin(angle))<.000002&&fabs((double)rotated_matrix[8]-sin(angle))<.000002&&fabs((double)rotated_matrix[10]-cos(angle))<.000002);
 CHECK(fabs((double)rotated_matrix[0]*rotated_matrix[0]+(double)rotated_matrix[2]*rotated_matrix[2]-1)<.000002&&rotated_matrix[5]==1&&rotated_matrix[15]==1);
 CHECK(gh_scene_meshes_object_at(&meshes,156,&rotated)==GH_MESH_BOUNDS&&!rotated);
 size_t complete_used=gh_heap_used(heap);CHECK(gh_scene_meshes_construct_0031d1b0(&meshes,&tables,&work,&room,&pools,heap)==GH_MESH_OK&&gh_heap_used(heap)==complete_used&&serial==154);
 size_t material_visits=0;for(size_t index=0;index<156;index++){const gh_scene_mesh_object*obj;CHECK(gh_scene_meshes_object_at(&meshes,index,&obj)==GH_MESH_OK);for(unsigned sub=0;sub<obj->descriptor.submesh_count;sub++){const gh_stage_material*view,*again;CHECK(gh_scene_meshes_material_00148d30(&meshes,index,sub,textures,&view)==GH_MESH_OK&&view->rgba_gs&&view->draw_tcc==1&&view->draw_tfx==0);CHECK(gh_scene_meshes_material_00148d30(&meshes,index,sub,textures,&again)==GH_MESH_OK&&again==view&&obj->materials[sub].consumer_visits==2&&!obj->render_ready);material_visits++;}}
 CHECK(material_visits==353);printf("actual148D30 material consumer records%zu, mandatoryTM3cache/nativepixels resolved, GPUstillpending\n",material_visits);
 CHECK(gh_scene_meshes_release_prefix(&meshes)==GH_MESH_OK&&!pools.vectors[0].count&&!pools.vectors[1].count&&gh_heap_used(heap)==initial);
 CHECK(gh_game_room_pools_release(&pools)==GH_POOL_OK&&gh_heap_used(heap)==0&&gh_heap_destroy(heap)==GH_MEM_OK);
 printf("PASS R100 28 SCR/156 mesh descriptors: %zu streams/%zu rawVIF vertices, XYZ[%d,%d,%d]..[%d,%d,%d]; realfactory prefix, sharedregistry identity, default155678 frontier; 156boundconstructors complete including actualSDK rotated objects, FEnv preserved, reverse host cleanup\n",streams,vertices,min[0],min[1],min[2],max[0],max[1],max[2]);
 gh_stage_textures_destroy(textures);
 CHECK(gh_stage_textures_create(&textures)==GH_STAGE_OK);
 r102_transform(d,elf,elf_bytes,textures,light);
 stage2_meshes(d,elf,elf_bytes,textures,light);
 check_later_mesh_bit4(d,elf,elf_bytes);
 gh_stage_textures_destroy(textures);free(light);free(elf);free(raw);gh_disc_close(d);return 0;
}
