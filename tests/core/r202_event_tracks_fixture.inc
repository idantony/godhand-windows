#include "game_event_additional_light.h"
#include "game_event_side_play.h"
#include "game_event_env_frame.h"
#include "game_event_play_env.h"
#include "game_stage.h"
#include "game_event_effect_play.h"

static uint32_t authored_track_word(const uint8_t *p){uint32_t v;memcpy(&v,p,4);return v;}
static unsigned authored_track_half(const uint8_t *p){return p[0]|(unsigned)p[1]<<8;}
static void check_03_09_10_event_tracks(gh_disc *disc,const uint8_t *elf,size_t elf_bytes)
{
 for(unsigned variant=0;variant<3;variant++){
  static const unsigned events[]={3,9,0x10},rooms[]={0x110,0x202,0x202},sizes[]={2973984,1872608,675040};
  static const char *room_paths[]={"st1/r110.dat","st2/r202.dat","st2/r202.dat"};
  static const uint16_t ev03[]={174,35,40,111,140,140,120,51,31,143,109,237,133,80,146,57,97,46,85,109,121,112,146};
  static const uint16_t ev09[]={80,50,70,160,55,160,105,125,120,80,90,115,310,110,30,35,70,110};
  static const uint16_t ev10[]={160,155,293,69,180};
  const uint16_t *lengths=variant==0?ev03:variant==1?ev09:ev10;
  const unsigned ev=events[variant],cuts=variant==0?23:variant==1?18:5;
  gh_heap *heap;CHECK(!gh_heap_create(16*1024*1024,&heap));
  gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);gh_boot_work work={0};work.room=rooms[variant];
  gh_game_event event={0};gh_game_event_config config={0};
  CHECK(!gh_game_event_from_elf(&event,elf,elf_bytes)&&!gh_game_event_config_from_elf(&config,elf,elf_bytes));
  CHECK(!gh_game_event_init_environment_002975f8(&event,&config,ev,elf,elf_bytes));
  gh_event_module module={0};CHECK(!gh_game_event_module_begin_00297378(&module,&event,&work,&dvd,heap));
  int ready=0;for(unsigned i=0;i<64&&!ready;i++)CHECK(!gh_dvd_pump(&dvd)&&!gh_game_event_module_poll_00297428(&module,&ready));CHECK(ready);
  gh_event_link link={0};CHECK(!gh_game_event_link_002be890(&link,&module,elf,elf_bytes)&&!gh_event_components_construct_00297680(&link.components,ev));
  gh_event_resource resource={0};CHECK(!gh_game_event_resource_begin_00297540(&resource,&event,&dvd,heap));ready=0;
  for(unsigned i=0;i<256&&!ready;i++)CHECK(!gh_dvd_pump(&dvd)&&!gh_game_event_resource_poll_002975d0(&resource,&ready));
  CHECK(ready&&resource.file_bytes==sizes[variant]);
  gh_event_data_prefix data={0};uint32_t pc=0;int relative=0;
  CHECK(!gh_event_data_bind_prefix_002977e8(&data,&link.components,&resource,&pc)&&!gh_event_actor_cuts_bind_00297864(&data,&pc));
  size_t rn,cn;uint8_t *room_data=load(disc,room_paths[variant],&rn),*core=load(disc,"etc/core.dat",&cn);
  gh_bundle room;CHECK(!gh_bundle_open(room_data,rn,&room));
  gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);
  CHECK(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,cn,&room));
  CHECK(!gh_event_data_bind_tail_00297880(&data,&link.components,register_effects,effects,&pc));
  gh_game_world_light *world=calloc(1,sizeof(*world));gh_scene_filters *filters=calloc(1,sizeof(*filters));
  CHECK(world&&filters&&!gh_game_world_light_construct_002d6d80(world)&&!gh_game_world_light_initialize_with_heap_002d6f40(world,&room,heap));
  CHECK(!gh_scene_filters_initialize_002993a0(filters,&room));
  gh_room_pools pools={0};CHECK(!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
  gh_stage_textures *textures;CHECK(!gh_stage_textures_create(&textures));
  uint8_t serial;CHECK(!gh_scene_mesh_factory_serial_from_elf(elf,elf_bytes,&serial));
  gh_game_scene_tables tables={0};gh_scene_meshes meshes={.factory_serial=&serial};
  const gh_scene_mesh_construction_bindings mb={textures,world,elf,elf_bytes};
  CHECK(!gh_scene_meshes_bind_construction(&meshes,&mb)&&!gh_scene_meshes_construct_0031d1b0(&meshes,&tables,&work,&room,&pools,heap));
  CHECK(meshes.constructed_count);
  gh_event_sequence_view obj,filter,add,scroll,layer;
  CHECK(!gh_event_sequence_at(&data,6,&obj)&&obj.count==1);
  CHECK(!gh_event_sequence_at(&data,7,&filter)&&filter.count==(variant==0?32:variant==1?16:5));
  CHECK(!gh_event_sequence_at(&data,14,&add)&&add.count==(variant==0?51:variant==1?53:15));
  CHECK(!gh_event_sequence_at(&data,5,&scroll)&&scroll.count==(variant==0?0:variant==1?16:1));
  CHECK(!gh_event_sequence_at(&data,10,&layer)&&layer.count==(variant==0?0:variant==1?1:2));
  /* Refuse a valid-sized key with an unproved time/ID/mode before world writes. */
  for(unsigned neg=0;neg<5;neg++){
   uint8_t *key=(uint8_t *)add.records;uint8_t saved[0x44];memcpy(saved,key,sizeof(saved));
   if(!neg)key[3]=(uint8_t)cuts;if(neg==1)key[6]=1;if(neg==2)key[0xd]^=0x80;if(neg==3)key[0x10]=5;if(neg==4)key[0xe]=1;
   const uint32_t before=authored_track_word(world->scalar+0x78);gh_event_additional_light denied={0};
   CHECK(gh_event_additional_light_init_000040d8(&denied,&link,&data,world,&pc)==GH_EVENT_UNSUPPORTED&&!denied.data&&authored_track_word(world->scalar+0x78)==before);
   memcpy(key,saved,sizeof(saved));
  }
  gh_event_light_filter light_filter={0};gh_event_additional_light additional={0};
  CHECK(!gh_event_object_light_init_00008648(&light_filter,&link.components,&data,world,&pc));
  CHECK(!gh_event_filter_init_00007040(&light_filter,&link.components,&data,filters,&pc));
  gh_game_init_state *init=calloc(1,sizeof(*init));uint8_t save_bytes[GH_CORE_SAVE_BYTES]={0};
  const gh_light_player_parts parts={.owner=&meshes};gh_event_scr_light cinematic={0};
  gh_game_event_status status=gh_event_scr_light_init_00008b20(&cinematic,&data,world,init,(gh_core_save_view){save_bytes,sizeof(save_bytes)},&parts,&pc,&relative);
  if(status)fprintf(stderr,"EV%X ScrLightInit status%d pc%X rel%d\n",ev,status,pc,relative);CHECK(!status);
  CHECK(!gh_event_additional_light_init_000040d8(&additional,&link,&data,world,&pc));
  CHECK(!gh_event_scr_layer_init_00008948(&data,&pools,&meshes,&pc,&relative));
  gh_event_timing timing={0};CHECK(!gh_event_timing_prepare_000054c0(&timing,&link.components,heap,&ready)&&ready&&timing.count==cuts);
  gh_display_state display={.initialized=1,.screen_width=512,.gs_y_origin=1824};gh_screen_fade fade={0};
  CHECK(!gh_event_env_init_play_00005930(&link.components,&config,&work,&fade,&display,&pc));
  gh_event_component_view env,camera;CHECK(!gh_event_component_at(&link.components,0,&env)&&!gh_event_component_at(&link.components,1,&camera));
  gh_event_env_frame_bindings clock={.timing=&timing,.components=&link.components,.data=&data,.config=&config,.work=&work,.fade=&fade,.display=&display};
  unsigned frames=0,installs=0,kindzero=0;int end=0;
  for(unsigned cut=0;cut<cuts;cut++){
   uint16_t length;CHECK(!gh_event_camera_cut_length_00004e60(&data,cut,&length)&&length==lengths[cut]);
   const unsigned visits=cut+1==cuts?length-((config.flags&0x10)?0:30):length;
   for(unsigned frame=0;frame<visits;frame++){
    CHECK(!gh_event_env_update_frame_000059e0(&timing,&link.components,&pc));
    CHECK(authored_track_word(env.bytes+0x10)==cut&&read_float(env.bytes+0x14)==(float)frame);
    /* Native CameraMove publishes these values; the track fixture consumes
     * that boundary without claiming camera matrices or graphics output. */
    put_word(camera.bytes+4,cut<<16);float value=(float)frame;memcpy(camera.bytes+0xc,&value,4);
    CHECK(!gh_event_object_light_move_000086b0(&light_filter,&pc)&&!gh_event_filter_move_000070d0(&light_filter,&pc));
    CHECK(!gh_event_scr_light_move_00008ef8(&cinematic,&pc)&&!gh_event_scr_layer_move_00008a40(&data,&pools,&meshes,&pc,&relative));
    if(!frame||(ev==0x10&&cut==3&&(frame==48||frame==49))){
     const uint8_t *object_key=obj.records;
     for(unsigned i=0;i<obj.count;i++)if(obj.records[i*obj.stride+3]<=cut)object_key=obj.records+i*obj.stride;
     CHECK(!memcmp(world->scalar+0x40,object_key+0x0c,12));
     if(scroll.count){const uint8_t *key=scroll.records;for(unsigned i=0;i<scroll.count;i++)if(scroll.records[i*scroll.stride+3]<=cut)key=scroll.records+i*scroll.stride;CHECK(!memcmp(world->scalar+0x30,key+0x0c,12));}
     const uint8_t *filter_key=NULL;
     for(unsigned i=0;i<filter.count;i++)if(filter.records[i*filter.stride+3]<cut||(filter.records[i*filter.stride+3]==cut&&authored_track_half(filter.records+i*filter.stride+6)<=frame))filter_key=filter.records+i*filter.stride;
     if(filter_key)CHECK(!memcmp(filters->work.active140c8,filter_key+0x10,0x208));
     if(layer.count){
      const uint8_t *mask=NULL;for(unsigned i=0;i<layer.count;i++){const uint8_t *k=layer.records+i*layer.stride;if(k[3]<cut||(k[3]==cut&&authored_track_half(k+6)<=frame))mask=k+8;}
      uint8_t origin[32]={0};if(!mask)mask=origin;
      for(size_t i=0;i<meshes.constructed_count;i++){
       const gh_scene_mesh_object *object;CHECK(!gh_scene_meshes_object_at(&meshes,i,&object));
       const uint8_t *raw=object->allocation.pointer;const unsigned id=raw[0x2fd];
       CHECK(!!(authored_track_word(raw+0x250)&0x8000u)==!!(authored_track_word(mask+(id>>5)*4)&(0x80000000u>>(id&31))));
      }
     }
    }
    status=gh_event_additional_light_move_00004140(&additional,&work,&pc);
    if(status)fprintf(stderr,"EV%X addlight cut%u frame%u status%d pc%X\n",ev,cut,frame,status,pc);CHECK(!status);
    for(unsigned i=0;i<add.count;i++){
     const uint8_t *key=add.records+i*add.stride;if(key[3]!=cut||authored_track_half(key+6)!=frame)continue;
     unsigned found=0;for(unsigned j=0;j<authored_track_word(world->scalar+0x78);j++){
      const uint8_t *live=world->scalar+0x80+j*0x70;
      if(authored_track_half(live+2)!=authored_track_half(key+0x10))continue;
      CHECK(authored_track_half(live)==key[0xe]&&authored_track_word(live+0x58)==(0xf0800000u|((key[0xd]&1)?0x80000u:0)|((key[0xd]&2)?0x400000u:0)|((key[0xd]&8)?0x200000u:0)));
      for(unsigned v=0;v<3;v++)CHECK(!memcmp(live+0x10+v*0x10,key+0x14+v*12,12));
      found++;kindzero+=!key[0xe];
     }
     CHECK(found==1);installs++;
    }
    CHECK(!gh_event_env_calc_next_00005b78(&clock,&end,&pc,&relative)&&!end);frames++;
   }
  }
  CHECK(installs==add.count&&!kindzero&&(authored_track_word(env.bytes+0x28)&6)==6);
  gh_screen_fade_context fc={512,1824,0,0};gh_fade_draw draw;
  for(unsigned i=0;i<16;i++)CHECK(!gh_screen_fade_step_00307388(&fade,&fc,&draw));
  CHECK(gh_event_env_calc_next_00005b78(&clock,&end,&pc,&relative)==GH_EVENT_UNSUPPORTED&&!end&&pc==0x2db6b0&&!relative);
  /* Canonical player ownership is deliberately absent in this track-only
   * fixture: end cleanup must stay closed, independently of the event ID. */
  CHECK(!gh_event_scr_layer_quit_00008af0(&data,&pools,&meshes,&pc,&relative));
  CHECK(!gh_event_scr_light_quit_00009728(&cinematic,&config,&parts,&pc,&relative));
  CHECK(!gh_event_sequence_absent(&data,8)&&!gh_event_sequence_absent(&data,13));
  CHECK(!gh_event_fade_init_00006c70(&link.components,&data,&pc));
  data.sequences[13].resource_offset=0x100;
  CHECK(gh_event_sequence_absent(&data,13)==GH_EVENT_UNSUPPORTED);
  data.sequences[13].resource_offset=0;
  CHECK(!gh_event_fade_move_00006ca0(&link.components,&data,&fade,&display,&work,&pc,&relative));
  if(variant){
   gh_event_effect_play play={0};
   CHECK(data.sequences[4].count==2);
   uint8_t *second=(uint8_t*)data.sequences[4].records+0x2c;
   second[0x20]^=1;
   CHECK(gh_event_effect_init_00005000(&play,&data,&config,&work,effects,&pc)==GH_EVENT_UNSUPPORTED);
   second[0x20]^=1;
   CHECK(!gh_event_effect_init_00005000(&play,&data,&config,&work,effects,&pc));
   /* Isolate the sequence clock from the independent cut-start sweep.
    * Stop at the missing parent, then retry without recreating row zero. */
   gh_event_component_view camera;
   CHECK(!gh_event_component_at(&link.components,1,&camera));
   CHECK(data.actor_count>1&&data.actor_count<=32);
   uint8_t work_rows[0x48*32]={0};
   uint8_t *clock=work_rows+0x48;
   put_word(clock+4,authored_track_half(second));
   gh_effect_view clocks={work_rows,data.actor_count*0x48u};
   clock[0xa]=second[3];
   put_word(camera.bytes+4,(unsigned)second[3]<<16);
   put_word(camera.bytes+8,0);put_word(camera.bytes+0x0c,0);
   put_word(env.bytes+0x10,second[3]);put_word(env.bytes+0x14,0x3f800000);
   put_word(env.bytes+0x28,1);
   gh_game_mt rng;gh_game_mt_seed_0030f2b0(&rng,123);
   gh_effect_create_bindings producer={.work=&work,.random=&rng,
     .storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26060}};
   clocks.size--;
   CHECK(gh_event_effect_move_00005050(&play,&producer,&clocks,&pc,&relative)==GH_EVENT_ARGUMENT);
   clocks.size++;
   put_word(camera.bytes+0xc,0x3f800000);
   clock[9]=0xff;
   CHECK(!gh_event_effect_move_00005050(&play,&producer,&clocks,&pc,&relative)&&!play.stage);
   clock[9]=0;
   if(variant==2)put_word(camera.bytes+0xc,0);
   CHECK(gh_event_effect_move_00005050(&play,&producer,&clocks,&pc,&relative)==GH_EVENT_UNSUPPORTED);
   CHECK(play.stage==4&&play.sequence_index==1&&play.due_mask==(variant==2?3:2)&&pc==0x306528);
   CHECK(variant!=2||play.create.complete);
   const gh_game_mt before=rng;
   const unsigned serial=play.create.row;
   CHECK(gh_event_effect_move_00005050(&play,&producer,&clocks,&pc,&relative)==GH_EVENT_UNSUPPORTED);
   CHECK(play.stage==4&&play.sequence_index==1&&play.create.row==serial&&!memcmp(&before,&rng,sizeof(rng)));
   gh_effect_create_forget_on_owner_destroy(effects);
  }
  CHECK(!gh_event_timing_abort(&timing)&&!gh_scene_meshes_release_prefix(&meshes));gh_stage_textures_destroy(textures);
  CHECK(!gh_game_room_pools_release(&pools)&&!gh_game_world_light_release_presets(world));
  CHECK(!gh_game_event_resource_abort(&resource)&&!gh_game_event_module_abort(&module)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
  free(init);free(world);free(filters);free(effects);free(esp);free(emitters);free(room_data);free(core);
  printf("PASS actual EV%X %u-cut clock/%u frames,light/filter/layer tracks,%u exact additional-light installs,5 fail-closed key mutations and missing-end-owner refusal\n",ev,cuts,frames,installs);
 }
}
