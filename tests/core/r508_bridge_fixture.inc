#include "game_ol1b.h"
#ifdef GH_TEST_R508_PCM_TRANSPORT
#include "r508_bridge_voice_fixture.inc"
#endif
static void check_r508_bridge(gh_disc *disc,const uint8_t *elf,size_t elf_size)
{
 const unsigned room_id=0x508,kind=0x41b,expected=2;
 char path[32];snprintf(path,sizeof(path),"st%u/r%03x.dat",room_id>>8,room_id);
 size_t rn;uint8_t *raw=load(disc,path,&rn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placement={0};int original=0;
 C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED);
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room_state;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},room_id,&state)&&!gh_room_state_select_002bebc8(&prepare,room_id,0,&room_state));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(32*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 char object_path[32];snprintf(object_path,sizeof(object_path),"ol/ol%02x.dat",kind&255);
 size_t file_size;uint8_t *file=load(disc,object_path,&file_size);int added;
 C(!gh_game_objects_add_pinned_001fece0(global,kind,file,file_size,&added)&&added&&!gh_game_objects_set_file_extent(global,kind,file,file_size));
 gh_boot_work work={0};work.room=(int16_t)room_id;work.canonical_rate574=1;gh_game_math_globals math={0};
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

 unsigned count=0;
 for(unsigned i=0;i<placement.count;i++){
  gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,i,&row));if(row.type!=kind)continue;
  if(!count){init.shapes=NULL;C(gh_om_factory_create_record(&factory,&row,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1fdaf0);
   gh_om303_state*pending=(gh_om303_state*)factory.objects[0].initialization;C(pending&&pending->stage==1&&pending->common.stage==3&&pending->common.hitarea_created);
   const size_t used=gh_heap_used(heap);const uint8_t saved_serial=serial;
   for(unsigned n=0;n<2;n++)C(gh_om_factory_create_record(&factory,&row,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1fdaf0&&pending->stage==1&&gh_heap_used(heap)==used&&serial==saved_serial&&!memcmp(&before,&hitstate->random,sizeof(before)));init.shapes=&shapes;
  }
  gh_scene_placement_status e=gh_om_factory_create_record(&factory,&row,&original);if(e)fprintf(stderr,"OL1B row%u Init%d PC%X detail%X\n",i,e,factory.frontier,factory.detail);C(!e&&original&&factory.count==++count);
  gh_om_object*o=factory.objects+count-1;gh_om303_state*state=(gh_om303_state*)o->initialization;uint8_t*p=o->view.bytes;
  C(i<2&&o->view.size==0x8e0&&o->view.original_vtable214==0x421a08&&w(p+0x214)==0x421a08&&gh_om_registered_model_owner(&state->common.model,NULL)==o&&state->stage==5&&state->common.stage==3&&w(p+0x548)==0x780078&&p[0x601]==1&&!p[0x600]&&!p[0x602]&&!w(p+0x2f4)&&!w(p+0x60c)&&(w(p+0x250)&0x10000));
  C(state->common.model.part_count==4);for(unsigned part=0;part<=2;part+=2){const gh_actor_part*leaf;C(!gh_actor_model_part_at(&state->common.model,part,&leaf)&&w(leaf->bytes+0x100)==0xbfb2b8c2&&!w(leaf->bytes+0x104)&&!w(leaf->bytes+0x108));}C(w(p+0x608)==0xbfb2b8c2);
  const uint8_t*node,*matrix;gh_collision_pair_shape shape;const gh_actor_part*part0;C(!gh_actor_model_part_at(&state->common.model,0,&part0));
  C(state->common.hitarea_created&&(w(state->common.hitarea.bytes)&1)&&!gh_hitarea_node_at(&state->common.hitarea,0,&node,&shape)&&!gh_collision_pair_shape_source_matrix(&shape,&matrix)&&matrix==part0->bytes+0x80&&w(shape.record+0xe0)==0&&w(shape.record+0x1f0)==0x3f800000);
  for(unsigned n=0;n<2;n++){uint8_t*sub=p+(n?0x770:0x610);C(!sub[0]&&!sub[1]&&!sub[2]&&!w(sub+4)&&!w(sub+8));for(unsigned v=0;v<14;v++)C(w(sub+0x50+16*v+12)==0x3f800000);}
  fprintf(stderr,"OL1B real row%u parts%u meshes%u\n",i,state->common.model.part_count,state->common.model.script.mesh_count);
 }
 C(count==2&&!memcmp(&before,&hitstate->random,sizeof(before)));
 const float rate=1;gh_game_action_buttons actions={0};gh_game_action_buttons_reset_001f72c0(&actions);gh_om_frame_runtime runtime={.init=hitstate,.canonical_rate=&rate,.solids=&solids,.scene_tables=&tables,.action_buttons=&actions};
#ifdef GH_TEST_R508_PCM_TRANSPORT
 r508_bridge_voice_probe voice={0};r508_bridge_voice_open(&voice,disc,&work,&hitstate->random,&room,heap);
 C(!gh_se_voice_bind_external_adx(voice.voices,disc,&voice.control,elf,elf_size));
 {uint32_t handle=0;const gh_game_mt mt=hitstate->random;C(gh_se_voice_request_origin(voice.voices,2,0x1e,-2,-1,0,0,&handle)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voice.voices)==0x2cb8a0&&!handle&&!gh_se_voice_active_nodes(voice.voices)&&!memcmp(&mt,&hitstate->random,sizeof(mt)));}
#endif
 for(unsigned i=0;i<count;i++){
  const gh_game_mt cold=hitstate->random;gh_om_object*o=factory.objects+i;gh_actor_model*m=&o->initialization->model;gh_object_move_request q={.handle=o->handle,.original_entry=0x17ade0,.actor=o->view};
  for(unsigned n=0;n<6;n++){gh_om_frame_state frame={0};gh_object_move_request bad=q;if(!n)o->resource.source.generation++;if(n==1)o->view.bytes[0x214]^=1;if(n==2)m->native_identity=NULL;if(n==3)o->view.bytes[0x2fe]^=1;if(n==4)bad.original_entry+=8;if(n==5)bad.handle++;
   C(gh_om_frame_move(&frame,&factory,&bad,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)!=GH_OBJSTEP_OK&&!frame.bound);if(!n)o->resource.source.generation--;if(n==1)o->view.bytes[0x214]^=1;if(n==2)m->native_identity=m;if(n==3)o->view.bytes[0x2fe]^=1;
  }
  gh_om_frame_state frame={0};C(!gh_om_frame_bind_runtime(&frame,&runtime));
  C(gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x2db6b0&&frame.special_phase==1&&!frame.complete);
  const gh_game_mt paused=hitstate->random;const size_t used=gh_heap_used(heap);C(gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x2db6b0&&frame.special_phase==1&&gh_heap_used(heap)==used&&!memcmp(&paused,&hitstate->random,sizeof(paused)));
  C(!gh_om_frame_bind_environment(&frame,&env));
  for(unsigned tick=0;tick<3;tick++){if(tick)C(!gh_om_frame_next_call(&frame));gh_object_step_status e=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);if(e)fprintf(stderr,"OL1B row%u Move%d pc%X phase%u special%u\n",i,e,frontier,frame.phase,frame.special_phase);C(!e&&frame.complete&&frame.phase==8&&!frame.opacity_complete&&!memcmp(&cold,&hitstate->random,sizeof(cold)));}
  gh_om_frame_state opening={0};o->view.bytes[0x2f4]=1;C(gh_om_frame_move(&opening,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x17b0d8&&!opening.complete);o->view.bytes[0x2f4]=0;
  /* Damage-dependent wobble remains an honest original sound boundary. */
  const uint16_t timer=6;memcpy(o->view.bytes+0x606,&timer,2);gh_om_frame_state denied={0};C(gh_om_frame_move(&denied,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x2cb8a0&&o->view.bytes[0x606]==5&&denied.special_phase==2&&!memcmp(&cold,&hitstate->random,sizeof(cold)));
  C(gh_om_frame_move(&denied,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x2cb8a0&&o->view.bytes[0x606]==5&&denied.special_phase==2&&!memcmp(&cold,&hitstate->random,sizeof(cold)));memset(o->view.bytes+0x606,0,2);
#ifdef GH_TEST_R508_PCM_TRANSPORT
  /* Six real damage-wobble invocations: five MT draws, six global calls.
   * A corrupt real PCM row pauses AFTER decrement and BEFORE MT/publication. */
  gh_om_frame_runtime voiced=runtime;voiced.context=&voice;voiced.origin_sound=r508_bridge_origin_sound;
  gh_game_mt oracle=hitstate->random;memcpy(o->view.bytes+0x606,&timer,2);
  gh_om_frame_state wobble={0};C(!gh_om_frame_bind_runtime(&wobble,&voiced)&&!gh_om_frame_bind_environment(&wobble,&env));
  gh_sound_span sample,tail;C(!gh_audio_sample_at(voice.registry,2,2,&sample,&tail));const uint32_t rate_bits=w(sample.data+4),bad_rate=16001;
  memcpy((uint8_t*)sample.data+4,&bad_rate,4);const unsigned requests=voice.requests,nodes=gh_se_voice_active_nodes(voice.voices);
  for(unsigned retry=0;retry<2;retry++)C(gh_om_frame_move(&wobble,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x35fc&&o->view.bytes[0x606]==5&&wobble.special_phase==2&&voice.requests==requests&&gh_se_voice_active_nodes(voice.voices)==nodes&&!memcmp(&oracle,&hitstate->random,sizeof(oracle)));
  memcpy((uint8_t*)sample.data+4,&rate_bits,4);
  for(unsigned tick=0;tick<6;tick++){
   if(tick)C(!gh_om_frame_next_call(&wobble));
   const int rounding=fegetround();C(!fesetround(FE_DOWNWARD));C(!gh_om_frame_move(&wobble,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&wobble.complete&&fegetround()==FE_DOWNWARD);C(!fesetround(rounding));
   C(o->view.bytes[0x606]==5-tick);const gh_actor_part*leaf;C(!gh_actor_model_part_at(m,0,&leaf));
   if(tick<5){uint32_t draw;C(!gh_game_mt_next_0030f348(&oracle,&draw));const uint32_t b=gh_frame_jitter_bits_0031d020_word(draw),r=0x3c8efa35;float jitter,rad,base;memcpy(&jitter,&b,4);memcpy(&rad,&r,4);memcpy(&base,o->view.bytes+0x608,4);volatile float twice=jitter+jitter,delta=twice*rad,angle=base+delta;C(!memcmp(leaf->bytes+0x100,(const void*)&angle,4));}
   else C(w(leaf->bytes+0x100)==w(o->view.bytes+0x608));
   C(!memcmp(&oracle,&hitstate->random,sizeof(oracle)));r508_bridge_voice_flush(&voice);
  }
  C(voice.requests==requests+6&&!m->sound_borrowers);
#endif
  /* Original17B6E8 starts the actual dual-leaf90-frame angular operation.
   * Init keeps positions/mount words/W, and does not sample MT. */
  C(!gh_ol1b_close_0017b6e8(o,&frontier)&&w(o->view.bytes+0x2f4)==2&&o->view.bytes[0x600]==1);
  gh_om_frame_state close={0};gh_om_frame_runtime closing=runtime;
#ifdef GH_TEST_R508_PCM_TRANSPORT
  closing.context=&voice;closing.origin_sound=r508_bridge_origin_sound;
#endif
  C(!gh_om_frame_bind_runtime(&close,&closing)&&!gh_om_frame_bind_environment(&close,&env));const gh_game_mt close_random=hitstate->random;
  uint32_t original_position[2][4];for(unsigned n=0;n<2;n++)memcpy(original_position[n],m->parts[2*n].alias_d0,16);
  for(unsigned tick=0;tick<8;tick++){
   if(tick)C(!gh_om_frame_next_call(&close));C(!gh_om_frame_move(&close,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&close.complete&&o->view.bytes[0x2f5]==1&&(int16_t)(o->view.bytes[0x604]|o->view.bytes[0x605]<<8)==6-(int)tick&&!memcmp(&close_random,&hitstate->random,sizeof(close_random)));
   for(unsigned n=0;n<2;n++){uint8_t*sub=o->view.bytes+(n?0x770:0x610);C(sub[3]==10&&!sub[0]&&!sub[1]&&!sub[2]&&w(sub+0x30)==0x42b40000&&w(sub+0x130)==0x3e4ccccd&&!w(sub+0x134)&&w(sub+0xa0)==0x3fb2b8c2&&!w(sub+0xa4)&&!w(sub+0xa8)&&w(sub+0x140)==0x40a00000&&w(sub+0x144)==0x40a00000&&w(sub+0x148)==0x40000000&&w(sub+0x14c)==0x3f000000&&w(sub+0x150)==0x40000000&&!w(sub+4)&&!w(sub+8)&&!w(sub+0x40)&&!memcmp(original_position[n],m->parts[2*n].alias_d0,16));}
  }
  {gh_ol1b_state *b=(gh_ol1b_state*)o->initialization;C(b->initialized_leaves==2);const float angle[3]={1.39626336f,0,0};
   for(unsigned n=0;n<2;n++){uint8_t*sub=o->view.bytes+(n?0x770:0x610),saved[GH_OM_SUB_BYTES],angles[16];memcpy(saved,sub,sizeof(saved));memcpy(angles,m->parts[2*n].bytes+0x100,16);
    C(b->leaves[n].part==m->parts+2*n&&b->leaves[n].stage==2);
    C(gh_om_sub_init_rotation_001c6988(b->leaves+n,sub,GH_OM_SUB_BYTES,m,(int32_t)(2*(1-n)),90,angle,.2f,0,&frontier)==GH_ACTOR_MOTION_BUSY);
    C(gh_om_sub_init_position_001c6898(b->leaves+n,sub,GH_OM_SUB_BYTES,m,(int32_t)(2*n),90,angle,.2f,0,&frontier)==GH_ACTOR_MOTION_BUSY);
    sub[0xc]=1;C(gh_om_sub_apply_rotation(b->leaves+n,angle,0,1,&frontier)==GH_ACTOR_MOTION_UNSUPPORTED&&frontier==0x1c7310);sub[0xc]=0;
    C(!memcmp(saved,sub,sizeof(saved))&&!memcmp(angles,m->parts[2*n].bytes+0x100,16)&&!memcmp(&close_random,&hitstate->random,sizeof(close_random)));
   }
  }
  C(!gh_om_frame_next_call(&close));
#ifdef GH_TEST_R508_PCM_TRANSPORT
  C(!gh_om_frame_move(&close,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&close.complete&&o->view.bytes[0x2f5]==2&&o->view.bytes[0x604]==0xfe&&o->view.bytes[0x605]==0xff);
  r508_bridge_voice_flush(&voice);C(!gh_om_frame_next_call(&close));
  for(unsigned retry=0;retry<2;retry++)C(gh_om_frame_move(&close,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x1c3fc0&&!close.complete&&o->view.bytes[0x604]==0xfe&&!memcmp(&close_random,&hitstate->random,sizeof(close_random)));
#else
  for(unsigned retry=0;retry<2;retry++)C(gh_om_frame_move(&close,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x2cb8a0&&!close.complete&&close.special_phase==2&&o->view.bytes[0x2f5]==2&&o->view.bytes[0x604]==0xff&&o->view.bytes[0x605]==0xff&&!memcmp(&close_random,&hitstate->random,sizeof(close_random)));
#endif
  C(!m->sound_borrowers);
 }
#ifdef GH_TEST_R508_PCM_TRANSPORT
 /* The original17B4CC completion cue is checked separately, without
  * pretending the missing angular Move has completed. */
 C(!r508_bridge_origin_sound(&voice,2,0x20,&frontier));r508_bridge_voice_flush(&voice);
 r508_bridge_voice_close(&voice);
#endif
 /* R508 loaded after a checkpoint with the drawbridge already down. */
 for(unsigned i=0;i<count;i++){
  gh_om_object *o=factory.objects+i;
  C(!gh_ol1b_close_fix_0017b718(o,&frontier)&&!frontier);
  C(!o->view.bytes[0x600]&&!o->view.bytes[0x601]&&!w(o->view.bytes+0x2f4));
  for(unsigned j=0;j<=2;j+=2){
   const gh_actor_part *leaf;
   C(!gh_actor_model_part_at(&o->initialization->model,j,&leaf));
   C(w(leaf->bytes+0x100)==0x3fb2b8c2&&!w(leaf->bytes+0x104)&&!w(leaf->bytes+0x108));
  }
  C(!gh_ol1b_close_fix_0017b718(o,&frontier)&&!frontier);
 }
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids};
 for(unsigned i=0;i<count;i++){gh_om_object*o=factory.objects+i;const uint32_t flags=w(o->view.bytes+0x250)|0xa0000002u;memcpy(o->view.bytes+0x250,&flags,4);const uint16_t timer=7;memcpy(o->view.bytes+0x604,&timer,2);gh_om300_full_retirement retired={0};gh_room_pool_status e=gh_om_retire_0030f8b0(&retired,&rb,o->handle);if(e)fprintf(stderr,"OL1B retire%d pc%X prefix%u full%u\n",e,retired.frontier,retired.prefix.stage,retired.stage);C(!e&&retired.stage==5&&!o->view.bytes&&!o->registered&&!o->acquired);}
 C(!pools.vectors[0].count&&!pools.vectors[3].count&&!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 C(!gh_game_object_pool_release_001fdfa8(hitstate,&frontier)&&!gh_collision_pairs_release(&pairs));free(hitstate);gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(file);free(raw);puts("PASS R508 original2 OL1B constructor/Init/part0 B-sphere/2leaf pitch/3coldMove/noMT/owner negatives/real environment resume/fullmode3/heap0");
}
