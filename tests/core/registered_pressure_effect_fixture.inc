/* Gong101: real R102 EMS stamp7, MD0, original268788 CORE58:07/0F. */
#include "game_enemy_request.h"
static void test_registered_pressure_effect(gh_disc *disc,gh_heap *heap,const void *core,
 size_t core_size,const void *elf,size_t elf_size)
{
 size_t rn,en;uint8_t *rd=load(disc,"st1/r102.dat",&rn),*em=load(disc,"em/em02.dat",&en);
 gh_bundle room;gh_bundle_entry ems;gh_room_pools pools={0};
 gh_boot_work work={.room=0x102,.canonical_rate574=1};put((uint8_t*)&work+0x5e4,0x20000000);
 C(!gh_bundle_open(rd,rn,&room)&&!gh_bundle_find(&room,"EMS",0,&ems)&&
   !gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_game_prepare prepare={0};gh_room_state saved;uint8_t stage=0,stop=1;int loaded;
 gh_em_scene_placements placements={.stop_flag=&stop};
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x102,&stage)&&
   !gh_room_state_select_002bebc8(&prepare,0x102,0,&saved)&&
   !gh_em_scene_bind_native_00294c68(&placements,&saved,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 gh_enemy_request request={0};unsigned slot;
 for(slot=0;slot<64;slot++){int spawn;int16_t retained;uint32_t pc;
  C(!gh_enemy_request_from_room_00294ca0(&saved,slot,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&request,&spawn,&retained,&pc));
  if(spawn&&request.entry_number==7)break;
 }
 C(slot<64&&request.object_kind==0x202&&request.dependency_kind==0x200&&!request.appearance);
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*objects;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&
   !gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
 int added,original;C(!gh_game_objects_add_pinned_001fece0(objects,0x202,em,en,&added)&&added&&
   !gh_game_objects_set_file_extent(objects,0x202,em,en));
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);
 C(!gh_game_enemy_reset_00290230(init));uint8_t save[GH_CORE_SAVE_BYTES]={0},scenario=0,serial=0;uint32_t fog=0;
 const gh_enemy_entry_bindings eb={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,
  .work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save={save,sizeof(save)},
  .scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE};
 gh_enemy_entry entry={0};C(gh_enemy_entry_002905d0(&entry,&eb,&request,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&entry.published);
 gh_actor_model *model=&entry.initialize.model.model;gh_title_player_view *actor=&entry.object.view;
 C(gh_enemy_entry_model_is_default_counter(model)&&entry.initialize.model.occurrence==0&&model->part_count>4);
 put(actor->bytes+0x2f4,0x00010901);put(actor->bytes+0x16ec,150);
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);gh_game_effects *effects=calloc(1,sizeof(*effects));
 C(esp&&emit&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,&room));
 gh_game_mt random;gh_game_mt_seed_0030f2b0(&random,268788);gh_game_mt oracle=random;
 gh_effect_create_bindings b={.storage={.effects=effects,.esp=esp,.emitters=emit,
  .esp_bytes=0x100180,.emitter_bytes=0x26060},.work=&work,.model=model,.random=&random};
 for(unsigned trial=0;trial<10;trial++){
  gh_title_player_view copy=*actor;gh_boot_work foreign=work;
  gh_effect_create_request r={.bank=0x58,.index=trial&1?0xf:7,.actor=actor,.mode=trial&1?-1:5,.selector=-1};
  gh_effect_create_call call={0};gh_effect_create_bindings bad=b;const gh_object_view resource=entry.resource;
  if(trial==0)r.mode=4;if(trial==1)r.selector=0;if(trial==2)r.actor=&copy;
  if(trial==3)bad.model=NULL;if(trial==4)bad.work=&foreign;
  if(trial==5)entry.published=0;if(trial==6)entry.resource.source.generation++;
  if(trial==7)model->native_identity=NULL;
  C(!gh_effect_create_begin(&call,&r));call.configuration_scale_explicit=trial!=8;
  call.configuration_nested_scale=w(actor->bytes+0x114)^(trial==9?1u:0u);
  C(gh_game_effect_create_00306528(&call,&bad)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x303a30&&
    !w(emit+0x26000)&&!w(esp+0x100000)&&!memcmp(&random,&oracle,sizeof(random)));
  entry.resource=resource;entry.published=1;model->native_identity=model;
 }
 for(unsigned group=0;group<2;group++){
  const gh_effect_create_request r={.bank=0x58,.index=group?0xf:7,.actor=actor,.mode=group?-1:5,.selector=-1};
  gh_effect_create_call call={0};C(!gh_effect_create_begin(&call,&r));
  call.configuration_scale_explicit=1;call.configuration_nested_scale=w(actor->bytes+0x114);
  if(!group){
   b.random=NULL;C(gh_game_effect_create_00306528(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x31cfe0&&call.stage==2);
   b.model=NULL;C(gh_game_effect_create_00306528(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x303a30&&
     call.stage==2&&!memcmp(&random,&oracle,sizeof(random)));
   b.model=model;b.random=&random;
  }
  uint32_t roll;if(!group)for(unsigned j=0;j<2;j++)C(!gh_game_mt_next_0030f348(&oracle,&roll));
  C(!gh_game_effect_create_00306528(&call,&b)&&call.complete&&call.count==(group?3u:2u));
 }
 C(!memcmp(&random,&oracle,sizeof(random)));
 const uint8_t *rows[5]={0};
 for(unsigned i=0;i<5;i++){
  gh_effect_emitter_view v;C(!gh_effect_create_emitter_at(effects,i,&v)&&v.part==model->parts+4&&
    gh_effect_enemy_light_emitter_is_bound(effects,&v));
  rows[i]=v.record.bytes;
  gh_effect_emitter_view bad=v;bad.serial++;C(!gh_effect_enemy_light_emitter_is_bound(effects,&bad));
  bad=v;bad.part++;C(!gh_effect_enemy_light_emitter_is_bound(effects,&bad));
  bad=v;bad.selector=NULL;C(!gh_effect_enemy_light_emitter_is_bound(effects,&bad));
  const gh_model_view md=model->script;model->script.bytes++;
  C(!gh_effect_enemy_light_emitter_is_bound(effects,&v));model->script=md;
  model->native_identity=NULL;C(!gh_effect_enemy_light_emitter_is_bound(effects,&v));model->native_identity=model;
  bad=v;bad.actor=&model->root;C(!gh_effect_enemy_light_emitter_is_bound(effects,&bad));
 }
 gh_effects_frame_globals globals={0};gh_camera_envelope envelope={0};uint32_t pc=0;
 C(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size)&&
   !gh_game_camera_envelope_from_elf(&envelope,elf,elf_size,&pc)&&
   !gh_effect_create_bind_frame_globals(effects,&globals)&&!gh_effect_create_bind_trail_pools(effects,&pools));
 globals.factor_741dc0=0x3f800000;uint32_t clock=0;gh_game_scene_aux profile={.effect_stage=1};
 init->random=random;
 gh_effects_frame_bindings fb={.storage=b.storage,.work=&work,.init=init,.globals=&globals,.profile=&profile,
  .clock=roulette_light_clock,.clock_context=&clock,.atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE};
 unsigned trails=0,particles=0,retired_at=0,seen_rows=0;uint32_t seen[1024]={0};
 const uint32_t baseline_trails=pools.arenas[2].live_allocations;
 for(unsigned tick=0;tick<256;tick++){
  if(tick==3){
   put(actor->bytes+0x2f4,0x00011500);put(actor->bytes+0x16ec,0);
   gh_effect_release_bindings release=b.storage;release.actor_match=gh_effect_create_actor_match;release.context=effects;
   unsigned stopped=0;gh_effect_status released=gh_game_effect_release_00306200(&release,actor,5,2,&pc,&stopped);
   if(released)fprintf(stderr,"PRESSURE release status%u pc%08X slot%u\n",released,pc,stopped);
   C(!released);
  }
  gh_game_effects_frame frame={0};profile.effect_stage=0;
  gh_effect_status status=gh_game_effects_frame_update_0030f228(&frame,&fb);
  if(status)fprintf(stderr,"PRESSURE frame%u status%u pc%08X stage%u emitter%u esp%u childstage%u\n",
    tick,status,frame.frontier,frame.stage,frame.emitter_index,frame.esp_index,frame.esp_call.stage);
  C(!status&&!frame.stage);
  unsigned emitters_live=0,esp_live=0;
  for(unsigned off=0;off<32;off+=4)emitters_live|=w(emit+0x26000+off);
  for(unsigned off=0;off<128;off+=4)esp_live|=w(esp+0x100000+off);
  for(unsigned i=0;i<1024;i++)if(w(esp+0x100000+(i>>5)*4)&(0x80000000u>>(i&31))){
   gh_effect_esp_view v;C(!gh_effect_create_esp_at(effects,i,&v)&&v.initialized&&
     gh_effect_enemy_light_esp_is_bound(effects,&v));
   if(seen[i]!=v.serial){seen[i]=v.serial;particles++;
    unsigned row=0;for(;row<5;row++)if(v.record.bytes==rows[row])break;C(row<5);seen_rows|=1u<<row;
    if(!v.record.bytes[0x28e]){uint32_t roll;C(!gh_game_mt_next_0030f348(&oracle,&roll));}
   }
   if(v.type==0x1f){
    trails++;C(gh_effect_esp_trail_is_bound(effects,&v));
    const float *points;unsigned count;C(!gh_effect_create_esp_trail_view(effects,i,v.serial,&points,&count)&&
      points&&count==v.record.bytes[0x18d]);
    for(unsigned parity=0;parity<2;parity++){const uint8_t *packet;size_t bytes;unsigned stride;
     C(!gh_effect_create_esp_trail_packet_view(effects,i,v.serial,parity,&packet,&bytes,&stride)&&
       packet&&stride==0x40&&bytes>=count*stride);
    }
   }
   gh_effect_esp_view bad=v;bad.serial++;C(!gh_effect_enemy_light_esp_is_bound(effects,&bad));
  }
  C(!memcmp(&init->random,&oracle,sizeof(oracle)));
  if(tick>=3&&!emitters_live&&!esp_live){retired_at=tick;break;}
 }
 printf("PRESSURE lifecycle particles%u rows%02X trailFrames%u retiredAt%u arena%u->%u MTindex%u\n",particles,seen_rows,trails,retired_at,baseline_trails,pools.arenas[2].live_allocations,init->random.index);
 C(particles>=5&&seen_rows==0x1f&&trails&&retired_at&&pools.arenas[2].live_allocations==baseline_trails);
 gh_effect_create_forget_on_owner_destroy(effects);
 C(!gh_enemy_entry_abort_prefix(&entry));gh_game_objects_destroy(objects);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&pools));free(effects);free(emit);free(esp);free(init);free(em);free(rd);
 puts("PASS real R102 stamp7 pressure 58:07/0F part4 issued binding and phase1 native emitter/ESP frames");
}
