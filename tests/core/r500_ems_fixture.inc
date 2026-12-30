#include "game_actor_motion_em16_attack.h"
#if defined(GH_TEST_R500_EMA2_PCM) && !defined(GH_TEST_R500_EMA2_FX)
#include "r500_ema2_voice_transport.inc"
#endif
#ifdef GH_TEST_R500_EMA2_FX
#include "r500_ema2_effect_fixture.inc"
#endif
typedef struct {gh_enemy_ems *enemies;gh_om_factory *objects;} r500_ema2_targets;
static gh_player_target_status r500_ema2_target(void *context,uint32_t handle,gh_title_player_view *view,uint32_t *pc)
{r500_ema2_targets *c=context;*pc=0;gh_enemy_ems_live live;if(!gh_enemy_ems_live_at(c->enemies,handle,&live)&&live.actor){*view=live.actor->view;return GH_PLAYER_TARGET_OK;}return gh_om_factory_object_view(c->objects,handle,view)?GH_PLAYER_TARGET_UNSUPPORTED:GH_PLAYER_TARGET_OK;}

static void verify_r500_ema2_drinking_entry(gh_disc *disc,const gh_enemy_actor_bindings *parent,unsigned component_mode)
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
 put(player.view.bytes+0x548,0x00640064);put(player.view.bytes+0x574,2);memcpy(player.view.alias_f0,ha->view.alias_f0,12);
 r500_ema2_targets target_context={owner,&factory};
 gh_player_target_bindings targets={.pools=&pools,.player=&player.view,.resolve=r500_ema2_target,.context=&target_context,.elf=elf,.elf_bytes=elf_bytes};
 const gh_game_mt cold_mt=init->random;uint8_t *hraw=ha->view.bytes;
 if(component_mode){
  /* Explicit component invocation inputs on the original fully entered actor;
   * not a claim that the R500 room script has issued this transition yet. */
  hraw[0x2f6]=2;
  if(component_mode==2){put(hraw+0x548,0x00280384);put(ha->view.alias_f0+4,0xc09fae14);}
  gh_enemy_other_move phase2={0};C(!gh_enemy_other_move_bind_targets(&phase2,&targets));
  gh_actor_motion_status moved=gh_enemy2a2_move_002856c0(&phase2,hv.enemy2a2,&player.view);
  if(moved)fprintf(stderr,"R500 EMA2 phase2 mode%u status%d PC%X stage%u\n",component_mode,moved,phase2.frontier,phase2.stage);
  C(!moved&&phase2.original_returned&&hv.enemy2a2->prefix.motion.motion.offset==word(heavy+0x170)&&hv.enemy2a2->prefix.motion.sequence_offset==word(heavy+0x174)&&hv.enemy2a2->prefix.motion.blend_frames==3&&word(hraw+0x600)==0x41e80000&&word(hraw+0x604)==0x41e80000&&!memcmp(&cold_mt,&init->random,sizeof(cold_mt)));
  C((word(hraw+0x548)>>16)==(component_mode==2?0xfff6u:850u));
  const uint32_t sample=word(hraw+0x430),hp=word(hraw+0x548);C(!gh_enemy2a2_move_002856c0(&phase2,hv.enemy2a2,&player.view)&&word(hraw+0x548)==hp&&word(hraw+0x430)==sample);
  if(component_mode==2){C(word(hraw+0x2f4)==0x202);float y;memcpy(&y,ha->view.alias_f0+4,4);C(y < -5.0f);}
  else{
   C(word(hraw+0x2f4)==0x030800);
   gh_enemy_other_move phase3={0};C(!gh_enemy_other_move_bind_targets(&phase3,&targets));C(!gh_enemy2a2_move_002856c0(&phase3,hv.enemy2a2,&player.view)&&phase3.original_returned&&word(hraw+0x548)==hp&&word(hraw+0x600)==0x41e00000&&!memcmp(&cold_mt,&init->random,sizeof(cold_mt)));
  }
  puts("PASS R500 EMA2 explicit component287F28:own170/174 bind3/one signedHP50 debit/stable retry/phase3 follow or lethal sink0202, zeroMT");
 }else{
 for(unsigned tick=0;tick<29;tick++){
  gh_enemy_other_move move={0};C(!gh_enemy_other_move_bind_targets(&move,&targets));
  gh_actor_motion_status moved=gh_enemy2a2_move_002856c0(&move,hv.enemy2a2,&player.view);
  if(moved)fprintf(stderr,"R500 EMA2 cold tick%u status%d PC%X stage%u SEQ%X sample%X timers%X/%X\n",tick,moved,move.frontier,move.stage,word(hraw+0x3ac)&65535u,word(hraw+0x430),word(hraw+0x600),word(hraw+0x604));
  C(!moved&&move.original_returned&&hraw[0x2f6]==1&&!memcmp(&cold_mt,&init->random,sizeof(cold_mt)));
  float timer=29.0f-(float)tick;uint32_t bits;memcpy(&bits,&timer,4);
  C(word(hraw+0x600)==bits&&word(hraw+0x604)==bits&&(word(hraw+0x15b0)&0x10000u)&&word(hraw+0x54c)==0x40400000u&&
    hv.enemy2a2->prefix.motion.motion.offset==word(heavy+0x168)&&hv.enemy2a2->prefix.motion.sequence_offset==word(heavy+0x16c)&&hv.enemy2a2->prefix.motion.blend_frames==3);
  const gh_game_mt returned_mt=init->random;const uint32_t sample=word(hraw+0x430);C(!gh_enemy2a2_move_002856c0(&move,hv.enemy2a2,&player.view)&&word(hraw+0x430)==sample&&!memcmp(&returned_mt,&init->random,sizeof(returned_mt)));
 }
 gh_enemy_other_move voice={0};C(!gh_enemy_other_move_bind_targets(&voice,&targets));
 C(gh_enemy2a2_move_002856c0(&voice,hv.enemy2a2,&player.view)==GH_ACTOR_MOTION_UNSUPPORTED&&voice.frontier==0x2cba48&&!voice.original_returned&&voice.sound_request.bank==2&&voice.sound_request.program==0x60&&voice.sound_request.model==hm&&voice.sound_request.actor==&ha->view&&word(hraw+0x600)==0&&word(hraw+0x604)==0x3f800000u&&!memcmp(&cold_mt,&init->random,sizeof(cold_mt)));
 const uint32_t due_sample=word(hraw+0x430);C(gh_enemy2a2_move_002856c0(&voice,hv.enemy2a2,&player.view)==GH_ACTOR_MOTION_UNSUPPORTED&&voice.frontier==0x2cba48&&word(hraw+0x430)==due_sample&&word(hraw+0x604)==0x3f800000u&&!memcmp(&cold_mt,&init->random,sizeof(cold_mt)));
#if defined(GH_TEST_R500_EMA2_PCM) && !defined(GH_TEST_R500_EMA2_FX)
 r500_drink_actual_voice(disc,&work,&init->random,&bundle,&actors,heap,hv.enemy2a2,&player.view,&voice,&targets);
#endif
 } C(!gh_game_title_player_release(&player));
 puts("PASS actual R500 EMA2 cold287E50:29 wholeMoves/zeroMT/original3blend/dual30countdown, authenticpending2:60 voice atMove30 with stable retry");
 gh_audio_registry *registry;gh_se_mix mix;gh_se_voice_engine *voices;max_align_t unused_output;
 C(!gh_audio_registry_create(&registry)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(registry,(gh_audio_output*)&unused_output,&mix,&voices));
 const gh_game_mt mark_mt=init->random;gh_enemy_manager_remove remove={.release_placements=1};int removed=0;
 C(!gh_enemy_ems_remove_00290770(owner,&remove,hh,voices,&removed,&pc)&&removed&&!word(hm->root.bytes+0x15ec)&&!cm->external_owner&&!cm->external_parent&&(word(o->view.bytes+0x250)&0x80000002u)==0x80000002u&&!memcmp(&mark_mt,&init->random,sizeof(mark_mt)));
 C(!gh_enemy2a2_drinking_mark_00285678(hv.enemy2a2,voices,&pc));gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);
 /* Explicit host-shutdown cleanup, not a native FX/Trans lifecycle claim. */
 C(!gh_effect_create_begin_native_shutdown(effects));
 C(!gh_enemy_ems_release_native(&owner,&pc)&&!owner);C(!cm->external_owner&&!cm->external_parent);
 C(!gh_om_factory_release(&factory));C(!gh_scene_dynamic_release(&dynamic));free(cup);
 free(elf);C(!gh_collision_scroll_mutation_release(&scroll));gh_scene_ray_triangle_state_release(&actors);C(!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));
 gh_game_objects_destroy(objects);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 C(room_hash==hash(rd,rn)&&em_hash==hash(em,en)&&shield_hash==hash(shield,sn));
 free(aux23);free(init);free(effects);free(esp);free(emit);free(rd);free(em);free(core);free(heavy);free(scenery);free(aux);free(weapon_b7);free(shield);
 puts("PASS real R500 EMA2 app9 pending3B1 Init/part2/nativeownership and same-call retry; realEST1:2 7row completion; hostcleanup only");
}
static void verify_r500_ems_entry(gh_disc *disc,const gh_enemy_actor_bindings *parent)
{
#ifdef GH_TEST_R500_EMA2_FX
 verify_r500_ema2_effects(disc,parent,0);
 verify_r500_ema2_effects(disc,parent,1);
#endif
 for(unsigned mode=0;mode<3;mode++)verify_r500_ema2_drinking_entry(disc,parent,mode);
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

 gh_scene_placement_status preload=gh_em_resources_00294ca0(&prefix,&rb);
 fprintf(stderr,"R500 preload status%d PC%X detail%d stage%u cursor%u live%u\n",preload,prefix.frontier,prefix.detail,prefix.stage,prefix.cursor,prefix.live_count);
 C(preload==GH_PLACE_UNSUPPORTED&&prefix.prefix_complete&&prefix.frontier==0x2905d0);
 const gh_game_mt before=init->random;
 gh_scene_placement_status status=gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail);
 fprintf(stderr,"R500 prefix status%d PC%X detail%d cursor%u serial%u\n",status,pc,detail,prefix.spawn_cursor,serial);
 C(status==GH_PLACE_UNSUPPORTED&&owner&&pc==0x30fa98&&detail==4&&prefix.spawn_cursor==6&&serial==7);
 gh_game_mt expected=before;unsigned draws=0;uint32_t value;while(memcmp(&expected,&init->random,sizeof(expected))&&draws<128){C(!gh_game_mt_next_0030f348(&expected,&value));draws++;}
 fprintf(stderr,"R500 six Init MT%u\n",draws);C(draws==38);
 const gh_game_mt stable=init->random;const size_t stable_used=gh_heap_used(heap);const uint8_t stable_serial=serial;
 C(gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail)==GH_PLACE_UNSUPPORTED&&pc==0x30fa98&&detail==4&&stable_serial==serial&&stable_used==gh_heap_used(heap)&&!memcmp(&stable,&init->random,sizeof(stable)));
 gh_enemy_ems_live live[6]={0};uint32_t handles[6]={0};
 static const unsigned runtimes[]={0x22a,0x216,0x245,0x203,0x24b,0x20a},models[]={4,1,0,4,1,2};
 static const uint32_t scales[]={0x3f99999a,0x3f88f5c3,0x3f800000,0x3f8ccccd,0x3f99999a,0x3f800000};
 for(unsigned row=0;row<6;row++){
  const uint8_t *record=room.active+12+24*row;gh_game_title_player *object=NULL;C(!gh_enemy_manager_get_00290868(init,record[19],&object)&&object&&!gh_enemy_ems_handle_for_actor(owner,object,handles+row)&&!gh_enemy_ems_live_at(owner,handles[row],live+row));
  gh_enemy_actor *a=live[row].enemy202;C(a&&a->final.complete);const uint8_t *bytes=object->view.bytes;const gh_enemy_request req=a->entry.request;const unsigned runtime=runtimes[row],elite=row==0||row==4;const size_t pair=row==2||row==5?0x828:0x648;
  fprintf(stderr,"R500 row%u runtime%X MD%u hp%u scale%X speed%X AI%u/%u/%u/%u/%u/%u state%X\n",row,word(bytes+0x564),a->entry.initialize.model.occurrence,word(bytes+0x548)&65535,word(bytes+0x114),word(bytes+0x76c),bytes[0x17b8],bytes[0x17b9],bytes[0x17ba],bytes[0x17bb],bytes[0x17bc],bytes[0x17bd],word(bytes+0x2f4));
  C(gh_enemy_stage5_is_cem00_entry(&req,target)&&gh_enemy_entry_model_has_registered_resource(live[row].model)&&word(bytes+0x564)==runtime&&a->entry.initialize.model.occurrence==models[row]);
  C(a->motion.motion_offset==word(em+pair)&&a->motion.sequence_offset==word(em+pair+4)&&word(bytes+0x2f4)==(row<3?0x100u:0x9000u));
  C(word(bytes+0x114)==scales[row]&&word(bytes+0x548)==(elite?610u:row==2||row==5?340u:170u)*0x10001u&&word(bytes+0x76c)==(elite?0x40366666u:0x3ff33333u));
  C(bytes[0x17b8]==(elite?2:1)&&bytes[0x17b9]==(elite?2:row==1?1:0)&&bytes[0x17ba]==(elite?2:row==1||row==3)&&bytes[0x17bb]==1&&bytes[0x17bc]==(elite?2:row==1||row==3)&&bytes[0x17bd]==(elite?2:1));
  C(!!(word(bytes+0x254)&0x10000000u)==!!req.dependency_flags&&!a->entry.initialize.effect_bank.bytes&&!a->entry.initialize.second_effect_bank.bytes&&!gh_enemy_timers_weapon_kind(&a->timers));
  C(!a->tail.spring_records.pointer&&!word(bytes+0x1860));
  if(elite)C(a->entry.exchange_item==0x3c3||a->entry.exchange_item==0x9c1);else C(word(bytes+0x560)==0xffffu);
  const gh_game_mt mt=init->random;const size_t used=gh_heap_used(heap);const uint8_t old_serial=serial;
  for(unsigned bad=0;bad<6;bad++){
   gh_enemy_request wrong=req;const uint16_t wrong_room=bad==5?0x501:target;
   if(!bad)wrong.appearance^=1;if(bad==1)wrong.flags|=0x80000000u;if(bad==2)wrong.dependency_flags^=1;if(bad==3)wrong.object_kind=0x20d;if(bad==4)wrong.entry_number=62;
   C(!gh_enemy_is_cem00_placement(&wrong,wrong_room));work.room=wrong_room;gh_enemy_entry refused={0};int returned=1;
   C(gh_enemy_entry_002905d0(&refused,&b.entry,&wrong,0,0,&returned)==GH_ACTOR_MODEL_UNSUPPORTED&&refused.frontier==0x2905d0&&!returned&&!refused.object.allocation.pointer&&serial==old_serial&&gh_heap_used(heap)==used&&!memcmp(&mt,&init->random,sizeof(mt)));work.room=target;
  }
  if(row<6){gh_game_title_player player={0};int present=0;C(!gh_game_player_construct_00312f00(&player,&pools,&work,&present)&&present);put(player.view.bytes+0x548,0x00640064);put(player.view.bytes+0x574,2);float xyz[3];memcpy(xyz,live[row].actor->view.alias_f0,12);xyz[2]+=16;memcpy(player.view.alias_f0,xyz,12);memcpy(player.view.bytes+0x630,xyz,12);
   gh_bundle_entry pfd;gh_scene_nearcheck nav={0};gh_scene_at_manager at={0};C(!gh_bundle_find(&bundle,"PFD",0,&pfd)&&!gh_scene_nearcheck_bind_0031c1d0(&nav,&pfd)&&!gh_scene_at_initialize_units_002c0f90(&at,&bundle,heap,target,1));gh_game_pl_camera camera={0};gh_game_camera*prior=init->active_camera;C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=camera.identity;memcpy(camera.fields+0x200,live[row].actor->view.alias_f0,12);memcpy(camera.fields+0x210,xyz,12);gh_object_opacity_environment opacity={init,&camera,&player.view,1};gh_enemy202_move move={0};C(!gh_enemy202_move_bind_navigation(&move,&nav)&&!gh_enemy202_move_bind_scene_jump(&move,&at,&bundle)&&!gh_enemy202_move_bind_opacity(&move,&opacity));
   if(!row){put(live[row].actor->view.bytes+0x1860,1);gh_actor_motion_status denied=gh_enemy202_move_00208be0(&move,a,&player.view,elf,elf_bytes);if(denied!=GH_ACTOR_MOTION_UNSUPPORTED||move.frontier!=0x2714e8)fprintf(stderr,"R500 spring negative status%d pc%X stage%u\n",denied,move.frontier,move.stage);C(denied==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2714e8&&!move.original_returned);put(live[row].actor->view.bytes+0x1860,0);}
   gh_game_mt expected_first=init->random;uint32_t expected_first_timer=0;
   if(row>=3){
    static const uint32_t samples[]={0x42340000,0x41200000,0x42200000};const size_t r90=row==5?0xbf8:0x43c;
    const gh_actor_motion_bindings *mb=&a->motion.motion.b;const size_t mot=word(em+r90),seq=word(em+r90+4);
    C(gh_actor_motion_seek_start_for_motion(mb,mot,seq,samples[row-3],10,0));
    C(!gh_actor_motion_seek_start_for_motion(mb,mot+4,seq,samples[row-3],10,0)&&
      !gh_actor_motion_seek_start_for_motion(mb,mot,seq+4,samples[row-3],10,0)&&
      !gh_actor_motion_seek_start_for_motion(mb,mot,seq,samples[row-3]+1,10,0)&&
      !gh_actor_motion_seek_start_for_motion(mb,mot,seq,samples[row-3],9,0)&&
      !gh_actor_motion_seek_start_for_motion(mb,mot,seq,samples[row-3],10,2));
    uint32_t raw;C(!gh_game_mt_next_0030f348(&expected_first,&raw));
    const uint32_t jitter_bits=gh_frame_jitter_bits_0031d020_word(raw);float jitter;memcpy(&jitter,&jitter_bits,4);
    const int rounding=fegetround();C(rounding>=0&&!fesetround(FE_TOWARDZERO));
    volatile float product=jitter*300.0f,timer=product+150.0f;memcpy(&expected_first_timer,(const void*)&timer,4);C(!fesetround(rounding));
   }
   gh_actor_motion_status moved=gh_enemy202_move_00208be0(&move,a,&player.view,elf,elf_bytes);if(moved)fprintf(stderr,"R500 firstMove row%u runtime%X pc%X status%d stage%u\n",row,runtime,move.frontier,moved,move.stage);C(!moved&&move.original_returned&&bytes[0x2f6]==1&&
    a->motion.motion.motion.offset==word(em+(row<3?(row==2?0x828:0x648):row==5?0xbf8:0x43c))&&
    a->motion.motion.sequence_offset==word(em+(row<3?(row==2?0x82c:0x9c):row==5?0xbfc:0x440)));
   if(row>=3){
    static const uint32_t starts[]={0x42340000,0x41200000,0x42200000};
    C(!memcmp(&expected_first,&init->random,sizeof(expected_first))&&a->motion.motion.start_frame_bits==starts[row-3]&&a->motion.motion.blend_frames==10&&!a->motion.motion.flags&&
      word(bytes+0x5f0)==1&&word(bytes+0x600)==expected_first_timer&&!(word(bytes+0x16d0)&0x20000000u));
    const gh_game_mt held_mt=init->random;const uint32_t held_timer=word(bytes+0x600);
    for(unsigned tick=0;tick<8;tick++){
     gh_enemy202_move continued={0};C(!gh_enemy202_move_bind_navigation(&continued,&nav)&&!gh_enemy202_move_bind_scene_jump(&continued,&at,&bundle)&&!gh_enemy202_move_bind_opacity(&continued,&opacity));
     gh_actor_motion_status result=gh_enemy202_move_00208be0(&continued,a,&player.view,elf,elf_bytes);
     if(result)fprintf(stderr,"R500 app90 row%u tick%u PC%X stage%u phase%u flags%X\n",row,tick,continued.frontier,continued.stage,bytes[0x2f6],word(bytes+0x3ac));
     C(!result&&continued.original_returned&&bytes[0x2f6]==1&&word(bytes+0x600)==held_timer&&!memcmp(&held_mt,&init->random,sizeof(held_mt)));
    }
    const uint32_t original_lock=word(bytes+0x16d4),original_action=word(bytes+0x16d0);
    C(!gh_enemy_ems_set_stamp_lock_off_00295c10(init,(uint8_t)row,1,&pc)&&word(bytes+0x16d4)==(original_lock|0x200000u));
    C(!gh_enemy_ems_set_stamp_lock_off_00295c10(init,(uint8_t)row,0,&pc)&&word(bytes+0x16d4)==(original_lock&~0x200000u));
    C(!gh_enemy_ems_start_stamp_action_00295ce8(owner,init,(uint8_t)row,&pc)&&word(bytes+0x16d0)==(original_action|0x20000000u));
    C(!gh_enemy_ems_start_stamp_action_00295ce8(owner,init,(uint8_t)row,&pc)&&word(bytes+0x16d0)==(original_action|0x20000000u)&&!memcmp(&held_mt,&init->random,sizeof(held_mt)));
    gh_enemy202_move started={0};C(!gh_enemy202_move_bind_navigation(&started,&nav)&&!gh_enemy202_move_bind_scene_jump(&started,&at,&bundle)&&!gh_enemy202_move_bind_opacity(&started,&opacity));
    const gh_game_mt pre_started=init->random;gh_actor_motion_status active=gh_enemy202_move_00208be0(&started,a,&player.view,elf,elf_bytes);
    fprintf(stderr,"R500 app90 StartAction row%u status%u PC%X flags%X latch%u phase%u\n",row,active,started.frontier,word(bytes+0x3ac),word(bytes+0x5f0),bytes[0x2f6]);
    if(word(bytes+0x3ac)&3u){
     C(active==GH_ACTOR_MOTION_UNSUPPORTED&&started.frontier==0x2744e0&&!word(bytes+0x5f0)&&!memcmp(&pre_started,&init->random,sizeof(pre_started)));
     C(gh_enemy202_move_00208be0(&started,a,&player.view,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&started.frontier==0x2744e0&&!word(bytes+0x5f0)&&!memcmp(&pre_started,&init->random,sizeof(pre_started)));
    }else C(!active&&started.original_returned);
   }init->active_camera=prior;C(!gh_scene_at_units_release(&at));gh_scene_nearcheck_release(&nav);C(!gh_game_title_player_release(&player));
  }
 }
 /* 4352E0/435500 choose the registered MD1 and MD2 stride pairs
  * after texture exchange. Test the own resource, both mirrors and
  * the other skeleton's well-formed but incorrect sequence. */
 for (unsigned slot = 1; slot < 6; ++slot) {
   gh_enemy_actor *a = live[slot].enemy202;
   gh_actor_motion *m = &a->motion.motion;
   uint8_t *p = a->entry.object.view.bytes;
   const unsigned dep = word(p + 0x564), old = word(p + 0x2f4);
   const uint8_t prior_side = p[0x17c3];
   const uint8_t *r = a->entry.resource.bytes;
   for (unsigned side = 0; side < 2; ++side) {
     const unsigned row = (dep == 0x20a || dep == 0x245 ? 0x85c : 0x67c) + side * 8;
     const unsigned mot = word(r + row), seq = word(r + row + 4);
     put(p + 0x2f4, 0x800);
     p[0x17c3] = (uint8_t)side;
     C(gh_r500_em0e_turn_parameters(&m->b, mot, seq, 0, 5, 2 * side) == row);
     C(!gh_r500_em0e_turn_parameters(&m->b, mot, seq, 0, 5, 2 * !side));
     C(!gh_r500_em0e_turn_parameters(&m->b, mot, seq, 0, 10, 2 * side));
     size_t bytes = a->entry.b.boot_elf_bytes;
     a->entry.b.boot_elf_bytes = 0;
     C(!gh_r500_em0e_turn_parameters(&m->b, mot, seq, 0, 5, 2 * side));
     a->entry.b.boot_elf_bytes = bytes;
   }
   const int wide = dep == 0x20a || dep == 0x245;
   for (unsigned step = 0; step < 2; ++step)
     for (unsigned side = 0; side < 2; ++side) {
       const unsigned state = step ? 0x600 : 0x500;
       const size_t row = (wide ? 0x830 : 0x650) + 16 * step, other = (wide ? 0x650 : 0x830) + 16 * step;
       C(gh_enemy_stride_row(dep, state) == row);
       put(p + 0x2f4, state);
       p[0x17c3] = (uint8_t)side;
       const unsigned mot = word(r + row), seq = word(r + row + 4);
       C(gh_r701_walk_parameters(&m->b, mot, seq, 0, 10, 2 * side));
       C(!gh_r701_walk_parameters(&m->b, mot, word(r + other + 4), 0, 10, 2 * side));
       C(!gh_r701_walk_parameters(&m->b, mot, seq, 0, 10, 2 * !side));
       C(!gh_r701_walk_parameters(&m->b, mot, seq, 0, 5, 2 * side));
       ++a->entry.resource.source.generation;
       C(!gh_r701_walk_parameters(&m->b, mot, seq, 0, 10, 2 * side));
       --a->entry.resource.source.generation;
     }
   put(p + 0x2f4, old);
   p[0x17c3] = prior_side;
 }
 /* A real EM0E slot running 216 uses its own EM16 attack, even though
  * the same dispatcher also appears on the deck and in the tower. */
 {
   gh_enemy_actor *a = live[1].enemy202;
   uint8_t *p = a->entry.object.view.bytes;
   gh_actor_motion *m = &a->motion.motion;
   const uint8_t *r = a->entry.resource.bytes;
   const uint32_t old = word(p + 0x2f4);
   const uint8_t face = p[0x17c3];
   const gh_game_mt original = init->random;
   const gh_actor_motion_bindings previous = m->b;
   gh_effect_release_bindings release = eb.effects_2ad.storage;
   gh_actor_motion_bindings mb = m->b;
   mb.effect = stage2_release_weapon_effect;
   mb.context = &release;
   for (unsigned hot = 0; hot < 2; ++hot) {
     put(p + 0x2f4, 0x1500);
     p[0x17c3] = (uint8_t)hot;
     const unsigned mot = word(r + 0x6d0), seq = word(r + 0x6d4 + hot * 4);
     C(gh_em16_long_parameters(&m->b, mot, seq, 0, 10, 2u * hot));
     C(!gh_em16_long_parameters(&m->b, mot, word(r + 0x6e0), 0, 10, 2u * hot));
     C(!gh_em16_long_parameters(&m->b, mot, seq, 0, 10, 2u * !hot));
     gh_actor_motion_call issue = {0};
     C(!gh_actor_motion_call_open_parameters_002a8578(&issue, m, &mb, mot, seq, 0, 10, 2u * hot, 1));
     gh_actor_motion_status result = gh_actor_motion_call_step_002a8578(&issue);
     if (result)
       fprintf(stderr, "EM16 strike hot%u status%d frontier%X stage%u\n", hot, result, issue.frontier,
               issue.stage);
     C(!result);
     put(p + 0x2f4, 0x11500);
     const uint8_t *record = gh_em16_long_trail(m);
     C(gh_r500_em0e_attack_row(m) == 0x6d0 && m->motion.frames == 181 && record &&
       record[8] == 0xba + hot && record[4] == hot && r[seq + 14] == 34);
     ++a->entry.resource.source.generation;
     C(!gh_em16_long_trail(m));
     --a->entry.resource.source.generation;
     C(gh_em16_long_trail(m) == record);
   }
   m->b.context = previous.context;
   m->b.effect = previous.effect;
   put(p + 0x2f4, old);
   p[0x17c3] = face;
   C(!memcmp(&original, &init->random, sizeof(original)));
 }
 /* All seven real resources/instance selectors: the seventh EMA2 is read and
  * its original MD0/rest168 pair verified without granting its entry. */
 gh_object_view heavy_view;C(!gh_game_objects_find(objects,0x2a2,&heavy_view)&&heavy_view.bytes==heavy&&heavy_view.file_extent==hn);
 gh_bundle_entry md,tex;unsigned selected=99;C(!gh_enemy_model_occurrence_002ddea0(0x2a2,0x2a2,&selected)&&selected==0&&
  !gh_enemy_bundle_find(heavy,hn,"MD",selected,&md)&&!gh_enemy_bundle_find(heavy,hn,"TM3",selected,&tex)&&md.size&&tex.size);
 C(word(heavy+0x168)<hn&&word(heavy+0x16c)<hn);
 gh_game_title_player *seventh=(void*)1;C(!gh_enemy_manager_get_00290868(init,10,&seventh)&&seventh);fprintf(stderr,"R500 pending vtable%X state%X timers%X/%X handle%X\n",seventh->view.original_vtable214,word(seventh->view.bytes+0x2f4),word(seventh->view.bytes+0x600),word(seventh->view.bytes+0x604),word(seventh->view.bytes+0x15ec));C(seventh->view.original_vtable214==0x448ca0&&
  word(seventh->view.bytes+0x2f4)==0x800&&word(seventh->view.bytes+0x600)==0x41f00000&&word(seventh->view.bytes+0x604)==0x41f00000&&!word(seventh->view.bytes+0x15ec));
 gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&actors,heap));gh_audio_registry *registry;gh_se_mix mix;gh_se_voice_engine *voices;max_align_t unused_output;
 C(!gh_audio_registry_create(&registry)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(registry,(gh_audio_output*)&unused_output,&mix,&voices));const gh_game_mt retirement_mt=init->random;
 for(unsigned row=0;row<6;row++){
   gh_enemy_manager_remove remove = {.release_placements = 1};
   int removed = 0;
   C(!gh_enemy_ems_remove_00290770(owner, &remove, handles[row], voices, &removed, &pc) && removed);
   r206_ems_retire_context context = {.owner = owner,
                                      .bindings = {.effects = effects,
                                                   .dynamic = &dynamic,
                                                   .release_effect = stage2_release_weapon_effect,
                                                   .effect_context = &eb.effects_2ad.storage}};
   gh_game_object_step trans = {0};
   C(!gh_game_object_step_construct_002c53a8(&trans, init));
   const gh_object_move_bindings resolver = {r206_ems_resolve, r206_ems_unused_move, &context, elf,
                                             elf_bytes};
   const gh_object_trans_bindings destroy = {
       .invoke = r206_ems_destroy, .context = &context, .erase = r206_ems_erase};
   C(!gh_game_object_step_bind_live(&trans, &resolver) &&
     !gh_game_object_step_bind_trans(&trans, &destroy));
   int erased = 0;
   C(!gh_object_live_trans_one_0030f650(&trans, &pools, &work, handles[row], &erased, &pc) && !erased &&
     !context.invokes);
   C(!gh_object_live_trans_one_0030f650(&trans, &pools, &work, handles[row], &erased, &pc) && !erased &&
     !context.invokes);
   gh_object_step_status result =
       gh_object_live_trans_one_0030f650(&trans, &pools, &work, handles[row], &erased, &pc);
   if (result)
     fprintf(stderr, "R500 mode3 row%u PC%X status%d stage%u\n", row, pc, result, context.call.stage);
   C(!result && erased && context.call.stage == 7 && context.erases == 1);
 }
 C(!gh_collision_pairs_step_002b9d58(&pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&!gh_collision_pairs_step_002b9d58(&pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&!gh_collision_pair_shapes_have_live(&pairs)&&!memcmp(&retirement_mt,&init->random,sizeof(retirement_mt)));
 gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);C(!gh_enemy_ems_release_native(&owner,&pc)&&!owner&&!init->enemy_top&&!init->enemy_last&&gh_collision_solid_units_empty(&solids));C(!gh_scene_dynamic_release(&dynamic));
 free(elf);
 C(!gh_collision_scroll_mutation_release(&scroll));gh_scene_ray_triangle_state_release(&actors);C(!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));
 gh_game_objects_destroy(objects);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 C(room_hash==hash(rd,rn)&&em_hash==hash(em,en)&&shield_hash==hash(shield,sn));
 free(aux23);free(init);free(effects);free(esp);free(emit);free(rd);free(em);free(core);free(heavy);free(scenery);free(aux);free(weapon_b7);free(shield);
 puts("PASS R500 unchanged7-row EMS: six EM0E nativeEntry/MD0+1+2+4/TXE3+10/22A+24B/38MT/app90/36refusals/native mode3; EMA2 app9 true30FA98 missingfactory frontier/0baseMT/model+zero-rate168/16C retained");
}
