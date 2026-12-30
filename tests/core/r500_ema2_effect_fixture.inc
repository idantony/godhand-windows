#include "game_effects_frame.h"
#include "game_scene_exit.h"
#include "game_esp14.h"
static gh_object_step_status r500_ema2_fx_destroy(void *opaque,const gh_object_trans_request *request,const gh_boot_work *work,uint32_t *pc)
{r206_ems_retire_context *c=opaque;(void)work;c->invokes++;C(request->kind==GH_OBJECT_TRANS_DESTROY&&request->argument==3&&!request->this_delta&&request->original_vtable==0x448ca0&&request->original_entry==0x284a90);return gh_enemy_ems_destroy_detached_mode3(c->owner,&c->call,request->handle,&request->actor,&c->bindings,pc)?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_OK;}
static uint32_t r500_ema2_fx_clock(void *opaque){uint32_t *clock=opaque;return ++*clock;}
static void verify_r500_ema2_effects(gh_disc *disc,const gh_enemy_actor_bindings *parent,int room_exit)
{
 const uint16_t target=0x500;const int common3=0;
 const int arms=target==0x201,street=target==0x205,bosses=target==0x203,heavy3=(target==0x300||target==0x304||target==0x305)&&!common3;
 char stage3_path[24];snprintf(stage3_path,sizeof(stage3_path),"st3/r%03x.dat",target);
 size_t rn,en,cn,hn,an,xn,bn,sn;uint8_t *rd=load(disc,(heavy3||common3)?stage3_path:arms?"st2/r201.dat":street?"st2/r205.dat":bosses?"st2/r203.dat":"st5/r500.dat",&rn),*em=load(disc,(heavy3||common3)?"em/em0b.dat":arms?"em/em08.dat":street?"em/em01.dat":bosses?"em/em06.dat":"em/em0e.dat",&en),
  *core=load(disc,"etc/core.dat",&cn),*heavy=load(disc,"em/ema2.dat",&hn),*scenery=load(disc,"em/emad.dat",&an),*aux=load(disc,"em/em20.dat",&xn);
 uint8_t *weapon_b7=load(disc,"om/omb7.dat",&bn),*shield=load(disc,"om/om66.dat",&sn);
 const uint64_t room_hash=hash(rd,rn),em_hash=hash(em,en),shield_hash=hash(shield,sn);
 gh_bundle bundle;gh_bundle_entry ems;C(!gh_bundle_open(rd,rn,&bundle)&&!gh_bundle_find(&bundle,"EMS",0,&ems)&&
  ems.size==((heavy3||common3)?(target==0x300?1536:target==0x304?1600:128):arms?1216:street?832:bosses?256:512)&&ems.bytes[4]==((heavy3||common3)?(target==0x300?23:target==0x304?24:1):arms?18:street?12:bosses?3:7)&&
  en==((heavy3||common3)?5366464:arms?4093120:street?5101120:bosses?3746112:4921664));
 gh_heap *heap=NULL;gh_room_pools pools={0};gh_game_init_state *init=calloc(1,sizeof(*init));
 C(init&&!gh_heap_create(64*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,heap));
 gh_game_init_state_initialize(init);uint32_t pc=0;C(!gh_hitarea_objects_construct_001fde00(init,&pc)&&!gh_game_enemy_reset_00290230(init));
 gh_boot_work work={.room=target,.phase569=2,.canonical_rate574=1};put((uint8_t *)&work+0x5e4,0x20000000);
 uint8_t saved[GH_CORE_SAVE_BYTES],scenario=0,serial=0,stop=0;gh_core_save_view save={saved,sizeof(saved)};
 C(!gh_core_save_system_init(save));
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room={0};gh_em_scene_placements placements={.stop_flag=&stop};int loaded=0;
 float init_rate=1;C(!gh_game_init_002a5b18(init,&work,&state,&init_rate,save));work.canonical_rate574=1;
 C(!gh_game_prepare_002a5d40(&prepare,save,target,&state)&&!gh_room_state_select_002bebc8(&prepare,target,0,&room)&&
  !gh_em_scene_load_native_00294b98(&placements,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded&&room.active[8]==ems.bytes[4]);
 gh_stage_slots gs={0},rs={0};gh_game_objects *global=NULL,*objects=NULL;int added=0;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&
  !gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
 const unsigned kinds[]={(heavy3||common3)?0x20b:arms?0x208:street?0x201:bosses?0x206:0x20e,0x2a2,0x2ad,0x220};const uint8_t *data[]={em,heavy,scenery,aux};const size_t sizes[]={en,hn,an,xn};
 for(unsigned i=0;i<4;i++)C(!gh_game_objects_add_pinned_001fece0(objects,kinds[i],data[i],sizes[i],&added)&&added&&
  !gh_game_objects_set_file_extent(objects,kinds[i],data[i],sizes[i]));
 C(!gh_game_objects_add_pinned_001fece0(global,0x3b7,weapon_b7,bn,&added)&&added&&
  !gh_game_objects_set_file_extent(global,0x3b7,weapon_b7,bn)&&
  !gh_game_objects_add_pinned_001fece0(global,0x366,shield,sn,&added)&&added&&
  !gh_game_objects_set_file_extent(global,0x366,shield,sn));
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&bundle));
 gh_game_scene_tables actors={0};C(!gh_scene_actors_0012e670(&actors,&bundle));
 gh_game_math_globals math=*parent->shapes.math;C(!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 gh_enemy_actor_bindings b=*parent;uint32_t fog=0;
 b.entry=(gh_enemy_entry_bindings){.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,
  .room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=&scenario,.factory_serial=&serial,
  .effects=effects,.policy=GH_STATIC_BINARY32_REFERENCE};
 b.actors=&actors;b.canonical_rate=&work.canonical_rate574;b.solids=&solids;b.default_heap=heap;
 b.shapes=(gh_hitarea_shape_bindings){&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 size_t elf_bytes=(size_t)gh_disc_boot_elf_size(disc);uint8_t *elf=malloc(elf_bytes);
 C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_bytes));
 gh_enemy2a2_node_names names={0};C(!gh_enemy2a2_node_names_from_elf(&names,elf,elf_bytes));
 C(word(elf+0x28fe48-0xff000)==0x03e00008u&&!word(elf+0x28fe4c-0xff000));
 gh_collision_scroll_mutation scroll={0};b.weapon_scroll=&scroll;
 size_t aux23_size;uint8_t *aux23=load(disc,"em/em23.dat",&aux23_size);
 C(!gh_game_objects_add_pinned_001fece0(objects,0x223,aux23,aux23_size,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x223,aux23,aux23_size));
 gh_frame_random frame_random={0};C(!gh_frame_seed_0031ceb8(&frame_random,&init->random,GH_FRAME_CHOP_REFERENCE));
 gh_em_resource_bindings rb={.em=&placements,.room=&room,.room_objects=objects,.work=&work,.scenario14=&scenario,.frame_random=&frame_random,.save=save,.elf=elf,.elf_bytes=elf_bytes};
 b.entry.boot_elf=elf;b.entry.boot_elf_bytes=elf_bytes;
 gh_em_resource_prefix prefix={0};gh_enemy_ems_bindings eb={.actor=b,.names_2a2=&names};gh_enemy_ems *owner=NULL;int detail=0;
 eb.effects_2ad=(gh_effect_create_bindings){.storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060},.work=&work,.random=&init->random,.atan_coeff=b.atan_coeff};


 gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&actors,heap));
 size_t cup_size;uint8_t *cup=load(disc,"om/omb1.dat",&cup_size);
 C(cup_size==17248&&!gh_game_objects_add_pinned_001fece0(objects,0x3b1,cup,cup_size,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x3b1,cup,cup_size));
 gh_om_initializer_bindings oi={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=init,.shapes=&b.shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_bytes,.save=save,.room_state=&room};
 gh_object_resource_bindings ores={0};gh_om_factory factory={0};gh_om_factory_bindings ob={.pools=&pools,.work=&work,.room_state=&room,.objects=global,.room_objects=objects,.factory_serial=&serial,.resources=&ores,.initializer=&oi};
 C(!gh_om_factory_bind(&factory,&ob,8));eb.projectile_factory=&factory;
 C(gh_em_resources_00294ca0(&prefix,&rb)==GH_PLACE_UNSUPPORTED&&prefix.prefix_complete&&prefix.frontier==0x2905d0);
 const gh_game_mt entry_before=init->random;
 const gh_boot_work *real_fx_work=eb.effects_2ad.work;eb.effects_2ad.work=NULL;
 gh_scene_placement_status paused=gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail);
 C(paused==GH_PLACE_UNSUPPORTED&&pc==0x306528&&prefix.spawn_cursor==6&&serial==8&&factory.count==1);
 const gh_game_mt paused_mt=init->random;const size_t paused_heap=gh_heap_used(heap);
 C(gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail)==paused&&pc==0x306528&&serial==8&&factory.count==1&&gh_heap_used(heap)==paused_heap&&!memcmp(&paused_mt,&init->random,sizeof(paused_mt)));
 eb.effects_2ad.work=real_fx_work;
 gh_scene_placement_status status=gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail);
 fprintf(stderr,"R500 EMA2 full status%d PC%X detail%d cursor%u serial%u cupcount%zu\n",status,pc,detail,prefix.spawn_cursor,serial,factory.count);
 C(status==GH_PLACE_OK&&prefix.spawn_cursor==7&&serial==8&&factory.count==1);gh_om_object *o=&factory.objects[0];gh_actor_model *cm=&o->initialization->model,*hm=cm->external_parent;
 C(o->runtime_kind==0x3b1&&o->stage==4&&o->initialization->stage==6&&o->registered&&o->resource.bytes==cup&&hm&&hm->root.original_vtable214==0x448ca0&&
  cm->external_owner==o&&cm->external_parent_index==2&&word(hm->root.bytes+0x15ec)==o->handle&&word(o->view.bytes+0x604)==2&&word(o->view.bytes+0x2f4)==0x100);
 const gh_actor_part *child;C(!gh_actor_model_part_at(cm,0,&child));const uint32_t position[]={0xbdcccccd,0x3d4ccccd,0},angles[]={0,0,0x3f19999a};
 C(!memcmp(child->alias_d0,position,12)&&!memcmp(child->bytes+0x100,angles,12)&&!memcmp(o->view.bytes+0x610,position,12)&&!memcmp(o->view.bytes+0x620,angles,12));
 const gh_game_mt held=init->random;const uint8_t held_serial=serial;const size_t used=gh_heap_used(heap);const uint32_t stop_pc=pc;
 gh_scene_placement_status again=gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail);
 fprintf(stderr,"R500 EMA2 retry status%d PC%X cursor%u serial%u MTdiff%d heapdiff%lld\n",again,pc,prefix.spawn_cursor,serial,memcmp(&held,&init->random,sizeof(held)),(long long)gh_heap_used(heap)-(long long)used);
 C(again==status&&pc==stop_pc&&serial==held_serial&&!memcmp(&held,&init->random,sizeof(held))&&gh_heap_used(heap)==used&&factory.count==1);
 gh_enemy_ems_live hv={0};uint32_t hh=0;gh_game_title_player *ha=NULL;C(!gh_enemy_manager_get_00290868(init,10,&ha)&&ha&&!gh_enemy_ems_handle_for_actor(owner,ha,&hh));
 C(!gh_enemy_ems_live_at(owner,hh,&hv)&&hv.enemy2a2&&hv.enemy2a2->final.complete);
 fprintf(stderr,"R500 EMA2 HP%u effectcount%u active%u complete%u cursor%u\n",word(hm->root.bytes+0x548),hv.enemy2a2->drinking_effect.count,hv.enemy2a2->drinking_effect.active,hv.enemy2a2->drinking_effect.complete,hv.enemy2a2->drinking_effect.row);
 fprintf(stderr,"EMA2 motion off%X/%X seq%X/%X start%X rate%X\n",(unsigned)hv.enemy2a2->prefix.motion.motion.offset,word(heavy+0x168),(unsigned)hv.enemy2a2->prefix.motion.sequence_offset,word(heavy+0x16c),hv.enemy2a2->prefix.motion.start_frame_bits,word(hm->root.bytes+0x3a8));
 C(hv.enemy2a2->prefix.motion.motion.offset==word(heavy+0x168)&&hv.enemy2a2->prefix.motion.sequence_offset==word(heavy+0x16c)&&!hv.enemy2a2->prefix.motion.start_frame_bits&&hv.enemy2a2->prefix.motion.initial_zero_rate);
 C(hv.enemy2a2->drinking_effect.complete&&hv.enemy2a2->drinking_effect.count==7&&hv.enemy2a2->drinking_stage==5&&word(hm->root.bytes+0x2f4)==0x800&&word(hm->root.bytes+0x548)==0x03840384);
 gh_game_mt counted=entry_before;uint32_t out;unsigned total_draws=0;while(memcmp(&counted,&init->random,sizeof(counted))&&total_draws<512){C(!gh_game_mt_next_0030f348(&counted,&out));total_draws++;}
 fprintf(stderr,"R500 EMA2 totalInit MT%u\n",total_draws);C(total_draws==41);
 for(unsigned bad=0;bad<6;bad++){gh_enemy_request q=hv.enemy2a2->prefix.request;if(!bad)q.appearance++;if(bad==1)q.entry_number++;if(bad==2)q.object_kind++;if(bad==3)q.dependency_kind++;if(bad==4)q.flags=1;if(bad==5)q.dependency_flags=1;C(!gh_enemy2a2_is_r500_entry(&q,0x500));}
 C(!gh_enemy2a2_is_r500_entry(&hv.enemy2a2->prefix.request,0x501));
 gh_game_title_player player={0};int present=0;C(!gh_game_player_construct_00312f00(&player,&pools,&work,&present)&&present);
 memcpy(player.view.alias_f0,ha->view.alias_f0,16);
 gh_effects_frame_globals globals={0};uint32_t ratio=0;C(!gh_effects_frame_globals_from_elf(&globals,elf,elf_bytes)&&!gh_effects_frame_set_speed_00292f38(&globals,init,&ratio,0x3f800000));
 gh_game_scene_aux profile={0};uint32_t fxclock=0;gh_game_effects_frame frame={0};
 gh_effects_frame_bindings fx={.storage=eb.effects_2ad.storage,.work=&work,.init=init,.current_player=&player.view,.globals=&globals,.profile=&profile,.clock=r500_ema2_fx_clock,.clock_context=&fxclock,.atan_coeff=b.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.actors=&actors};
 for(unsigned row=0;row<7;row++){
  gh_effect_emitter_view v;C(!gh_effect_create_emitter_at(effects,row,&v)&&gh_effect_r500_drinking_emitter_is_bound(effects,&v)&&v.actor==&ha->view&&v.selector==v.actor&&v.model==hm&&v.part==hm->parts+v.record.bytes[0xbe]);
  gh_effect_emitter_view wrong=v;wrong.serial++;C(!gh_effect_r500_drinking_emitter_is_bound(effects,&wrong));wrong=v;wrong.part=hm->parts;C(!gh_effect_r500_drinking_emitter_is_bound(effects,&wrong));wrong=v;wrong.record.size--;C(!gh_effect_r500_drinking_emitter_is_bound(effects,&wrong));
 }
 const uint64_t original_generation=((gh_enemy_entry*)hm->enemy_entry)->resource.source.generation;
 ((gh_enemy_entry*)hm->enemy_entry)->resource.source.generation++;
 C(gh_game_effects_frame_update_0030f228(&frame,&fx)==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x2b61b0&&frame.emitter_stage==2);
 const gh_game_mt held_fx=init->random;uint8_t held_emitter[0x260];memcpy(held_emitter,emit,sizeof(held_emitter));
 for(unsigned retry=0;retry<3;retry++)C(gh_game_effects_frame_update_0030f228(&frame,&fx)==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x2b61b0&&!memcmp(&held_fx,&init->random,sizeof(held_fx))&&!memcmp(held_emitter,emit,sizeof(held_emitter)));
 ((gh_enemy_entry*)hm->enemy_entry)->resource.source.generation=original_generation;
 const gh_game_mt cold_fx_mt=init->random;unsigned maximum=0,spawned=0;uint32_t last_serial=0;
 for(unsigned tick=0;tick<500;tick++){
  gh_effect_status updated=gh_game_effects_frame_update_0030f228(&frame,&fx);
  if(updated)fprintf(stderr,"R500 FX tick%u status%d PC%X stage%u emitter%u/%u particle%u childStage%u\n",tick,updated,frame.frontier,frame.stage,frame.emitter_index,frame.emitter_stage,frame.esp_index,frame.esp_call.stage);
  C(!updated&&!frame.stage);
  if(!tick)for(unsigned row=0;row<7;row++)fprintf(stderr,"R500_FX_POSE %u %08X/%08X/%08X %08X/%08X/%08X\n",row,word(emit+row*0x260+0x30),word(emit+row*0x260+0x34),word(emit+row*0x260+0x38),word(emit+row*0x260+0x40),word(emit+row*0x260+0x44),word(emit+row*0x260+0x48));
  if(!tick){
   static const uint32_t angles[]={0x40490fdb,0xbfb96c80,0x40490fdb};
   static const uint32_t positions[][3]={{0x3d8fb657,0xbe62731a,0xc210e83b},{0xbd930d6e,0xbe8d82a6,0xc20ccf2c},{0x3d26d2cf,0xbe84571a,0xc20e803a}};
   for(unsigned row=0;row<7;row++)if(row==4||row==5){C(!word(emit+row*0x260+0x30)&&!word(emit+row*0x260+0x40));}
   else C(!memcmp(emit+row*0x260+0x30,angles,12)&&!memcmp(emit+row*0x260+0x40,positions[row<2?row:2],12));
  }
  unsigned active=0;
  for(unsigned slot=0;slot<1024;slot++)if(word(esp+0x100000+(slot>>5)*4)&(0x80000000u>>(slot&31))){
   gh_effect_esp_view v;C(!gh_effect_create_esp_at(effects,slot,&v)&&v.initialized&&v.type==0x1a&&gh_effect_r500_drinking_esp_is_bound(effects,&v));
   gh_effect_esp_view wrong=v;wrong.serial++;C(!gh_effect_r500_drinking_esp_is_bound(effects,&wrong));
   if(!tick&&slot==0){
    float alpha=0;uint32_t alpha_pc=0;C(!gh_effect_actor_sprite_alpha_002fec38(effects,&v,128,.25f,&alpha,&alpha_pc)&&!alpha_pc&&isfinite(alpha));
    gh_effect_esp_view invalid=v;invalid.serial++;alpha=-1;C(gh_effect_actor_sprite_alpha_002fec38(effects,&invalid,128,.25f,&alpha,&alpha_pc)==GH_EFFECT_UNSUPPORTED&&alpha_pc==0x2ff1f0&&alpha==-1);
    const uint32_t flags=word(ha->view.bytes+0x250),tint=word(ha->view.bytes+0x24c),particle_flags=word(v.payload+0x11c);
    const uint8_t opacity[]={ha->view.bytes[0x2b6],ha->view.bytes[0x2b7],ha->view.bytes[0x2bc]};
    put(ha->view.bytes+0x250,flags&~2u);put(ha->view.bytes+0x24c,0x3f000000);ha->view.bytes[0x2b6]=128;ha->view.bytes[0x2b7]=64;ha->view.bytes[0x2bc]=255;
    put(v.payload+0x11c,particle_flags&~0x80u);C(!gh_effect_actor_sprite_alpha_002fec38(effects,&v,128,.25f,&alpha,&alpha_pc)&&word((const uint8_t*)&alpha)==0x41010183u);
    /* Original attached branch uses actor tint and all three opacities,
     * independently of distance fade; bit80 changes to alpha*fade. */
    C(!gh_effect_actor_sprite_alpha_002fec38(effects,&v,128,.75f,&alpha,&alpha_pc)&&word((const uint8_t*)&alpha)==0x41010183u);
    put(ha->view.bytes+0x250,flags|2u);C(!gh_effect_actor_sprite_alpha_002fec38(effects,&v,128,.25f,&alpha,&alpha_pc)&&alpha==0);
    put(v.payload+0x11c,particle_flags|0x80u);C(!gh_effect_actor_sprite_alpha_002fec38(effects,&v,128,.25f,&alpha,&alpha_pc)&&alpha==32);
    put(ha->view.bytes+0x250,flags);put(ha->view.bytes+0x24c,tint);put(v.payload+0x11c,particle_flags);ha->view.bytes[0x2b6]=opacity[0];ha->view.bytes[0x2b7]=opacity[1];ha->view.bytes[0x2bc]=opacity[2];
   }

   if(v.serial>last_serial){spawned++;last_serial=v.serial;}active++;
  }
  if(active>maximum)maximum=active;
 }
 fprintf(stderr,"R500_FX_COLD activeMax%u serialHigh%u observedSpawn%u clock%u\n",maximum,last_serial,spawned,fxclock);C(maximum==91&&last_serial==2194&&spawned==2187&&!memcmp(&cold_fx_mt,&init->random,sizeof(cold_fx_mt)));
 C(!gh_game_title_player_release(&player));
 gh_audio_registry *registry;gh_se_mix mix;gh_se_voice_engine *voices;max_align_t unused_output;
 C(!gh_audio_registry_create(&registry)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(registry,(gh_audio_output*)&unused_output,&mix,&voices));
 const gh_game_mt mark_mt=init->random;gh_enemy_manager_remove remove={.release_placements=1};int removed=0;
 C(!gh_enemy_ems_remove_00290770(owner,&remove,hh,voices,&removed,&pc)&&removed&&!word(hm->root.bytes+0x15ec)&&!cm->external_owner&&!cm->external_parent&&(word(o->view.bytes+0x250)&0x80000002u)==0x80000002u&&!memcmp(&mark_mt,&init->random,sizeof(mark_mt)));
 C(!gh_enemy2a2_drinking_mark_00285678(hv.enemy2a2,voices,&pc));gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);
 if(room_exit){
  /* A door stops EST1:2 before the actor can finish its usual FX drain. */
  gh_game_loop loop={.work=&work,.game_state={5,1}};
  gh_game_scene_exit exit_call={.phase=1,.operation=4};
  gh_game_scene_exit_bindings exit_bind={.loop=&loop,.save=save,.effects=effects,
   .scene_buffer_a=esp,.scene_buffer_a_size=0x100180,.scene_buffer_b=emit,.scene_buffer_b_size=0x26060};
  int live=0;
  C(!gh_effect_create_actor_has_live_refs(effects,&ha->view,&live)&&live);
  C(gh_game_scene_exit_002a67d0(&exit_call,&exit_bind)==GH_SCENE_EXIT_ARGUMENT&&
    exit_call.operation==5&&exit_call.frontier==0x2c3858);
  C(gh_effect_create_quiesce_actor_room_exit(effects,&ha->view)==GH_EFFECT_ARGUMENT);
  put(ha->view.bytes+0x250,word(ha->view.bytes+0x250)|0xe0000000u);
  gh_effect_emitter_view first;
  C(!gh_effect_create_emitter_at(effects,0,&first)&&first.actor==&ha->view);
  const uint32_t tag=word(first.payload+0x18c);
  put(first.payload+0x18c,tag^1u);
  C(gh_effect_create_quiesce_actor_room_exit(effects,&ha->view)==GH_EFFECT_UNSUPPORTED);
  put(first.payload+0x18c,tag);
  C(!gh_effect_create_actor_has_live_refs(effects,&ha->view,&live)&&live);
  C(!gh_effect_create_quiesce_actor_room_exit(effects,&ha->view)&&
    !gh_effect_create_actor_has_live_refs(effects,&ha->view,&live)&&!live&&
    !memcmp(&cold_fx_mt,&init->random,sizeof(cold_fx_mt)));
 }else{
  unsigned drained=0;int live_fx=1;
  for(;drained<64&&live_fx;drained++){
   C(!gh_game_effects_frame_update_0030f228(&frame,&fx));C(!gh_effect_create_actor_has_live_refs(effects,&ha->view,&live_fx));
  }
  fprintf(stderr,"R500_FX_NATIVE_DRAIN frames%u live%d\n",drained,live_fx);C(!live_fx&&drained<64&&!memcmp(&cold_fx_mt,&init->random,sizeof(cold_fx_mt)));
 }
 r206_ems_retire_context retirement={.owner=owner,.bindings={.effects=effects,.dynamic=&dynamic}};gh_game_object_step trans={0};
 C(!gh_game_object_step_construct_002c53a8(&trans,init));const gh_object_move_bindings resolve={r206_ems_resolve,r206_ems_unused_move,&retirement,elf,elf_bytes};
 const gh_object_trans_bindings destroy={.invoke=r500_ema2_fx_destroy,.context=&retirement,.erase=r206_ems_erase};
 C(!gh_game_object_step_bind_live(&trans,&resolve)&&!gh_game_object_step_bind_trans(&trans,&destroy));int erased=0;
 for(unsigned tick=0;tick<3&&!erased;tick++){gh_object_step_status status=gh_object_live_trans_one_0030f650(&trans,&pools,&work,hh,&erased,&pc);if(status)fprintf(stderr,"R500 EMA2 native mode3 status%d PC%X stage%u\n",status,pc,retirement.call.stage);C(!status);}
 C(erased&&retirement.call.stage==7&&retirement.invokes==1&&retirement.erases==1);
 C(!gh_effect_create_begin_native_shutdown(effects));
 C(!gh_enemy_ems_release_native(&owner,&pc)&&!owner);C(!cm->external_owner&&!cm->external_parent);
 C(!gh_om_factory_release(&factory));C(!gh_scene_dynamic_release(&dynamic));free(cup);
 free(elf);C(!gh_collision_scroll_mutation_release(&scroll));gh_scene_ray_triangle_state_release(&actors);C(!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));
 gh_game_objects_destroy(objects);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 C(room_hash==hash(rd,rn)&&em_hash==hash(em,en)&&shield_hash==hash(shield,sn));
 free(aux23);free(init);free(effects);free(esp);free(emit);free(rd);free(em);free(core);free(heavy);free(scenery);free(aux);free(weapon_b7);free(shield);
 puts(room_exit?"PASS R500 stopped drink emitters and particles, rejected bad tag, mode3 release":"PASS real R500 seven-row attached emitter/ESP1A native cold frames/source retry, actor mark->nativeFX drain->EMA2 original mode3; hostcleanup only remaining CEM/cup");
}
