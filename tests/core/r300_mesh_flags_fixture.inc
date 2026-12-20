/* Genuine room descriptors pass unchanged into the original static constructor
 * and Move. No room/mesh exception is used by production admission. */
static void check_stage3_mesh_flags(gh_disc *disc,const void *elf,size_t elf_bytes)
{
 const unsigned room_ids[]={0x300,0x301,0x302,0x303,0x304,0x305};const unsigned expected[]={230,316,219,93,159,80};
 unsigned total=0,opaque_test=0,xyz=0,combined=0,sinusoidal=0,xyz_visible=0;
 for(unsigned c=0;c<sizeof(room_ids)/sizeof(*room_ids);c++){
  const unsigned room_number=room_ids[c];char path[20];CHECK(!gh_game_room_path((uint16_t)room_number,path));
  size_t ix;gh_disc_entry file;CHECK(!gh_disc_find(disc,path,&ix)&&!gh_disc_entry_at(disc,ix,&file));
  uint8_t *asset=malloc((size_t)file.size);CHECK(asset&&!gh_disc_read(disc,ix,0,asset,(size_t)file.size));
  const uint64_t immutable=stage2_source_hash(asset,(size_t)file.size);gh_bundle room;CHECK(!gh_bundle_open(asset,(size_t)file.size,&room));
  gh_heap *heap;CHECK(!gh_heap_create(32*1024*1024,&heap));gh_room_pools pools={0};CHECK(!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
  gh_game_world_light *light=calloc(1,sizeof(*light));gh_stage_textures *textures;
  CHECK(light&&!gh_game_world_light_construct_002d6d80(light)&&!gh_game_world_light_initialize_with_heap_002d6f40(light,&room,heap)&&!gh_stage_textures_create(&textures));
  gh_boot_work work={.room=(uint16_t)room_number};uint8_t serial=254;
  gh_game_scene_tables tables={0};gh_scene_meshes meshes={.factory_serial=&serial};
  const gh_scene_mesh_construction_bindings binding={textures,light,elf,elf_bytes};
  if(!c){
   CHECK(gh_scene_meshes_construct_0031d1b0(&meshes,&tables,&work,&room,&pools,heap)==GH_MESH_UNSUPPORTED&&meshes.frontier==0x155678&&serial==255);
   CHECK(!strcmp(meshes.first.descriptor.mesh.name,"ten")&&meshes.first.descriptor.mesh.flags==0x800000&&meshes.first.descriptor.node_flags==0x1001000&&tables.scroll_texture.bytes);
   CHECK(!gh_scene_meshes_bind_construction(&meshes,&binding));
   const size_t held=gh_heap_used(heap);const uint32_t flags=meshes.first.descriptor.mesh.flags,nodeflags=meshes.first.descriptor.node_flags;
   for(unsigned bad=0;bad<2;bad++){
    if(!bad)meshes.first.descriptor.mesh.flags|=0x80000;else meshes.first.descriptor.node_flags^=0x2000000;
    CHECK(gh_scene_meshes_construct_0031d1b0(&meshes,&tables,&work,&room,&pools,heap)==GH_MESH_UNSUPPORTED&&meshes.frontier==0x31d3d0&&
     !meshes.first.constructor_complete&&!meshes.first.object_packet_allocation.pointer&&gh_heap_used(heap)==held&&serial==255&&meshes.current_index==0);
    meshes.first.descriptor.mesh.flags=flags;meshes.first.descriptor.node_flags=nodeflags;
   }
  }else CHECK(!gh_scene_meshes_bind_construction(&meshes,&binding));
  const int rounding=fegetround();CHECK(!fesetround(FE_DOWNWARD));
  gh_scene_mesh_status built=gh_scene_meshes_construct_0031d1b0(&meshes,&tables,&work,&room,&pools,heap);
  if(built)fprintf(stderr,"stage3 Init room%X index%zu flags%X node%X status%d pc%X\n",room_number,meshes.current_index,meshes.current_index?meshes.remaining_objects[meshes.current_index-1].descriptor.mesh.flags:meshes.first.descriptor.mesh.flags,meshes.current_index?meshes.remaining_objects[meshes.current_index-1].descriptor.node_flags:meshes.first.descriptor.node_flags,built,meshes.frontier);
  CHECK(!built&&!meshes.frontier&&meshes.constructed_count==expected[c]&&meshes.count==expected[c]&&fegetround()==FE_DOWNWARD&&serial==(uint8_t)(254+meshes.count));CHECK(!fesetround(rounding));
  const size_t complete=gh_heap_used(heap);CHECK(!gh_scene_meshes_construct_0031d1b0(&meshes,&tables,&work,&room,&pools,heap)&&gh_heap_used(heap)==complete&&serial==(uint8_t)(254+meshes.count));
  gh_game_init_state *init=calloc(1,sizeof(*init));CHECK(init);gh_game_init_state_initialize(init);
  gh_game_pl_camera camera={0};CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
  const float identity[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};memcpy(camera.fields,identity,sizeof(identity));
  gh_game_title_player player={0};int present=0;CHECK(!gh_game_player_construct_00312f00(&player,&pools,&work,&present)&&present);
  gh_scene_at_manager at={0};CHECK(!gh_scene_at_initialize_units_002c0f90(&at,&room,heap,(uint16_t)room_number,1));
  gh_game_object_step step={0};CHECK(!gh_game_object_step_construct_002c53a8(&step,init));
  const gh_object_static_bindings static_binding={.meshes=&meshes,.scene_at=&at,.camera=&camera,.player=&player.view,.textures=textures,.world_light=light};
  CHECK(!gh_game_object_step_bind_static(&step,&static_binding,elf,elf_bytes));
  const float dt=.5f;memcpy((uint8_t *)&work+0x574,&dt,4);step.ratio10_bits=0x3f800000;
  const unsigned ticks[]={0,37,3601};
  float *before_position=calloc(meshes.count*3,sizeof(float));uint32_t *snapshot=calloc(meshes.count*4,sizeof(uint32_t));CHECK(before_position&&snapshot);
  for(unsigned sample=0;sample<3;sample++){
   const unsigned tick=ticks[sample];const float camera_angles[3]={sample==2?.5f:.25f,sample==2?.75f:.5f,sample==2?-.25f:-.125f};
   memcpy(camera.fields+0x220,camera_angles,sizeof(camera_angles));
   memcpy((uint8_t *)&work+0x210,&tick,4);
   for(size_t i=0;i<meshes.count;i++){
    const gh_scene_mesh_object *object;CHECK(!gh_scene_meshes_object_at(&meshes,i,&object)&&object->constructor_complete);
    void *identity_owner=NULL;CHECK(!gh_room_object_lookup(&pools,object->handle,GH_ROOM_OBJECT_SCROLL_MESH,&meshes,&identity_owner)&&identity_owner==object);
    if(!tick)CHECK(object->test==0x507fd);
    uint32_t pc=0;CHECK(!fesetround(FE_UPWARD));
    gh_object_step_status moved=gh_object_static_move_one(&step,(gh_scene_mesh_object *)object,&work,&pc);
    if(moved)fprintf(stderr,"stage3 Move room%X index%zu flags%X tick%u status%d pc%X\n",room_number,i,object->descriptor.mesh.flags,tick,moved,pc);
    CHECK(!moved&&!pc&&!step.move_object_stage&&fegetround()==FE_UPWARD);CHECK(!fesetround(rounding));
    if(object->descriptor.mesh.flags&0x800000u){CHECK(object->test==0x5000d);if(!tick)opaque_test++;}
    uint8_t *root=object->allocation.pointer;const unsigned flags=object->descriptor.mesh.flags;
    memcpy(before_position+3*i,root+0xb0,12);memcpy(snapshot+4*i,root+0x100,12);snapshot[4*i+3]=u32(root+0x250);
    if(flags&0x800u){
     float speed,value;memcpy(&speed,root+0x324,4);memcpy(&value,(uint8_t *)object->node+0x38c,4);
     const double phase=(double)(tick%3600u)*0.01745329238474369049072265625*(double)speed*.5;
     CHECK(fabs((double)value-cos(phase)*.5)<.00002);if(!tick){CHECK(value==.5f);sinusoidal++;}
    }
   }
   if(!sample&&room_number==0x301){
    const gh_scene_mesh_object *target=NULL;
    for(size_t i=0;i<meshes.count&&!target;i++){const gh_scene_mesh_object *o;CHECK(!gh_scene_meshes_object_at(&meshes,i,&o));if(o->descriptor.mesh.flags&0x800u)target=o;}
    CHECK(target);uint8_t *desc=(uint8_t *)target->descriptor.script.bytes+target->descriptor.mesh.descriptor_offset;
    const uint32_t original=u32(desc+0x34),wrong=original|0x10000u;uint32_t uv[2];memcpy(uv,(uint8_t *)target->node+0x38c,8);memcpy(desc+0x34,&wrong,4);
    uint32_t refused=0;CHECK(gh_object_static_move_one(&step,(gh_scene_mesh_object *)target,&work,&refused)==GH_OBJSTEP_UNSUPPORTED&&refused==0x319970&&!step.move_object_stage&&!memcmp(uv,(uint8_t *)target->node+0x38c,8));
    memcpy(desc+0x34,&original,4);
   }
   if(room_number==0x301){
    /* A finite canonical camera view centered on one real billboard makes
     * the genuine CLIP test visible; no mesh visibility flag is changed. */
    const gh_scene_mesh_object *target=NULL;
    for(size_t i=0;i<meshes.count&&!target;i++){const gh_scene_mesh_object *o;CHECK(!gh_scene_meshes_object_at(&meshes,i,&o));if(o->descriptor.mesh.flags&0x04000000u)target=o;}
    CHECK(target);const uint8_t *root=target->allocation.pointer;float center[3],local[3];memcpy(local,root+0x260,12);
    for(unsigned row=0;row<3;row++){float translation;memcpy(&translation,root+0xb0+row*4,4);double value=translation;for(unsigned col=0;col<3;col++){float m;memcpy(&m,root+0x80+col*16+row*4,4);value+=(double)m*local[col];}center[row]=(float)value;}
    const double ax=camera_angles[0],ay=camera_angles[1],az=camera_angles[2],sx=sin(ax),cx=cos(ax),sy=sin(ay),cy=cos(ay),sz=sin(az),cz=cos(az);
    const double rotation[3][3]={{cz*cy,cz*sy*sx-sz*cx,cz*sy*cx+sz*sx},{sz*cy,sz*sy*sx+cz*cx,sz*sy*cx-cz*sx},{-sy,cy*sx,cy*cx}};
    float view[16]={0};view[15]=1;
    for(unsigned row=0;row<3;row++){for(unsigned col=0;col<3;col++)view[col*4+row]=(float)rotation[col][row];view[12+row]=(float)(-rotation[0][row]*center[0]-rotation[1][row]*center[1]-rotation[2][row]*center[2]);}
    memcpy(camera.fields+0x80,view,64);memcpy(camera.fields+0x210,center,12);
   }
   if(!sample&&room_number==0x301){
    const gh_scene_mesh_object *victim=NULL;
    for(size_t i=0;i<meshes.count&&!victim;i++){const gh_scene_mesh_object *o;CHECK(!gh_scene_meshes_object_at(&meshes,i,&o));if(o->descriptor.mesh.flags&0x04000000u)victim=o;}
    CHECK(victim);uint8_t *root=victim->allocation.pointer;const uint8_t count=root[0x2b4];root[0x2b4]=1;uint32_t refused=0;
    CHECK(gh_game_object_step_forward_scroll_002c5470(&step,&pools,&work,&refused)==GH_OBJSTEP_UNSUPPORTED&&refused==0x3195bc);
    for(size_t i=0;i<meshes.count;i++){const gh_scene_mesh_object *o;CHECK(!gh_scene_meshes_object_at(&meshes,i,&o));CHECK(!memcmp((uint8_t *)o->allocation.pointer+0x100,snapshot+4*i,12)&&u32((uint8_t *)o->allocation.pointer+0x250)==snapshot[4*i+3]);}
    root[0x2b4]=count;
    step.static_objects.camera=NULL;CHECK(gh_game_object_step_forward_scroll_002c5470(&step,&pools,&work,&refused)==GH_OBJSTEP_UNSUPPORTED&&refused==0x319520);step.static_objects.camera=&camera;
   }
   uint32_t pc=0;gh_object_step_status late=gh_game_object_step_forward_scroll_002c5470(&step,&pools,&work,&pc);if(late)fprintf(stderr,"stage3 late room%X tick%u status%d pc%X\n",room_number,tick,late,pc);CHECK(!late);
   for(size_t i=0;i<meshes.count;i++){
    const gh_scene_mesh_object *o;CHECK(!gh_scene_meshes_object_at(&meshes,i,&o));const unsigned flags=o->descriptor.mesh.flags;
    const uint8_t *root=o->allocation.pointer,*desc=o->descriptor.script.bytes+o->descriptor.mesh.descriptor_offset;float angles[3],position[3];
    memcpy(angles,root+0x100,12);memcpy(position,root+0xb0,12);
    if(flags&0x04000000u){
     CHECK(!memcmp(angles,camera_angles,12)&&root[0x140]==4);if(!tick)xyz++;
     if(!(u32(root+0x250)&0x200800u)){
      const double sx=sin(angles[0]),cx=cos(angles[0]),sy=sin(angles[1]),cy=cos(angles[1]),sz=sin(angles[2]),cz=cos(angles[2]);
      const double rotation[3][3]={{cy*cz+sy*sx*sz,-cy*sz+sy*sx*cz,sy*cx},{cx*sz,cx*cz,-sx},{-sy*cz+cy*sx*sz,sy*sz+cy*sx*cz,cy*cx}};
      float scales[3];memcpy(scales,root+0x110,12);
      for(unsigned col=0;col<3;col++)for(unsigned row=0;row<3;row++){
       float value;memcpy(&value,root+0x80+col*16+row*4,4);const double expected=rotation[row][col]*scales[col];
       CHECK(fabs((double)value-expected)<.00001*(1+fabs(expected)));
      }
      if(!tick)xyz_visible++;
     }
    }
    if(flags&0x02000000u)CHECK(angles[1]==camera_angles[1]&&root[0x140]==4);
    if((flags&0x06000020u)==0x02000020u){
     if(!tick)combined++;
     const double sx=sin(angles[0]),cx=cos(angles[0]),sy=sin(angles[1]),cy=cos(angles[1]),sz=sin(angles[2]),cz=cos(angles[2]);
     const double forward[]={cz*sy*cx+sz*sx,sz*sy*cx-cz*sx,cy*cx};
     const double ax=camera_angles[0],ay=camera_angles[1],az=camera_angles[2];
     const double camera_forward[]={cos(az)*sin(ay)*cos(ax)+sin(az)*sin(ax),sin(az)*sin(ay)*cos(ax)-cos(az)*sin(ax),cos(ay)*cos(ax)};
     double dot=forward[0]*camera_forward[0]+forward[1]*camera_forward[1]+forward[2]*camera_forward[2];if(dot<0)dot=0;
     float camera_point[3],origin[3];memcpy(camera_point,camera.fields+0x210,12);memcpy(origin,desc+0x28,12);
     const double dx=(double)before_position[3*i]-camera_point[0],dz=(double)before_position[3*i+2]-camera_point[2],distance=sqrt(dx*dx+dz*dz);
     for(unsigned j=0;j<3;j++)CHECK(fabs((double)position[j]-(origin[j]+forward[j]*.01*dot*distance))<.0001);
    }
   }
  }
  free(before_position);free(snapshot);
  CHECK(stage2_source_hash(asset,(size_t)file.size)==immutable);total+=(unsigned)meshes.count;
  CHECK(!gh_game_title_player_release(&player)&&!gh_scene_at_units_release(&at)&&!gh_scene_meshes_release_prefix(&meshes));
  CHECK(!pools.vectors[0].count&&!pools.vectors[1].count&&!pools.blocks[1].used_count);
  gh_stage_textures_destroy(textures);CHECK(!gh_game_world_light_release_presets(light)&&!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
  free(init);free(light);free(asset);
 }
 CHECK(total==1097&&opaque_test==49&&xyz==120&&combined==4&&sinusoidal==1&&xyz_visible);
 printf("PASS actual stage3 %u meshes completeInit/threeMoves/lateUpdate/nativeowner-retirement,49 bit23 TEST5000D,120 XYZ,4 Y+parallax,1 sineUV,visible XYZ basis,immutable resources,two fail-closedprefix retries\n",total);
}
