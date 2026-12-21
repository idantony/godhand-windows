#include "game_ol1b.h"
#ifdef GH_TEST_R508_PCM_TRANSPORT
#include "r508_bridge_voice_fixture.inc"
#endif
#include "game_actor_light_normalize.h"
/* Angular curve lanes mirror the already golden-tested position kernel:
 * compare raw110/120/60 to independent position records, plus explicit
 * second-MT angular vibration and complete EE MT snapshots. */
static void check_r508_rotation_kernel(gh_ol1b_state *bridge)
{
 const gh_om_sub_binding *original=bridge->leaves;uint32_t pc=0;
 for(unsigned axis=0;axis<3;axis++)for(unsigned reverse=0;reverse<2;reverse++)for(unsigned speed=0;speed<3;speed++)for(unsigned vibrate=0;vibrate<2;vibrate++){
  uint8_t row[GH_OM_SUB_BYTES],position[GH_OM_SUB_BYTES],angle[GH_OM_SUB_BYTES];memcpy(row,original->record,sizeof(row));
  const float delta[3]={axis==0?1.39626336f:axis==1?-.75f:0,axis==2?.4f:0,axis==2?-.25f:0};memcpy(row+0xa0,delta,12);
  float unused[3];C(!gh_om_sub_reverse_001c7ca0(row,sizeof(row),(int)reverse,unused,&pc));row[3]=(uint8_t)(vibrate?10:2);
  memcpy(position,row,sizeof(row));memcpy(angle,row,sizeof(row));position[3]=angle[3]=1;
  memcpy(angle+0xb0,row+0xc0,12);memcpy(angle+0xd0,row+0xe0,12);
  gh_game_mt random={0},expected={0},dead={0};gh_game_mt_seed_0030f2b0(&random,881);expected=random;dead=random;
  const float rate=speed==0?1:speed==1?.5f:2;unsigned visits=0;int moving=1;
  while(moving){
   gh_om_sub_output a,p,out;float elapsed,total,first,last;memcpy(&elapsed,row+0x2c,4);memcpy(&total,row+0x30,4);memcpy(&first,row+0x140,4);memcpy(&last,row+0x144,4);volatile float t=elapsed+rate;
   float amplitude;memcpy(&amplitude,row+(t<=first?0x148:t>total-last?0x150:0x14c),4);uint32_t vibration_word=0;
   if(vibrate){uint32_t discarded;C(!gh_game_mt_next_0030f348(&expected,&discarded)&&!gh_game_mt_next_0030f348(&expected,&vibration_word));}
   C(!gh_om_sub_step_001c3fc0(position,sizeof(position),1,rate,&dead,&p,&pc)&&!gh_om_sub_step_001c3fc0(angle,sizeof(angle),1,rate,&dead,&a,&pc));
   if(vibrate&&a.count==2){float normalized[4];C(!gh_actor_light_normalize_0030a370(delta,normalized,GH_STATIC_BINARY32_REFERENCE,&pc));uint32_t bits=gh_frame_jitter_bits_0031d020_word(vibration_word),radbits=0x3c8efa35;float jitter,rad;memcpy(&jitter,&bits,4);memcpy(&rad,&radbits,4);volatile float amp=jitter*amplitude;
    for(unsigned k=0;k<3;k++){volatile float direction=normalized[k]*rad,vibration=direction*amp,result=a.value[1][k]+vibration;a.value[1][k]=result;}
   }
   const int rounding=fegetround();C(!fesetround(FE_UPWARD));C(!gh_om_sub_step_001c3fc0(row,sizeof(row),1,rate,&random,&out,&pc)&&fegetround()==FE_UPWARD);C(!fesetround(rounding));
   C(!memcmp(&out,&a,sizeof(out))&&!memcmp(&random,&expected,sizeof(random))&&row[0]==angle[0]&&!memcmp(row+0x2c,angle+0x2c,0x14));
   for(unsigned k=0;k<3;k++)C(w(row+0x110+4*k)==w(angle+0xf0+4*k)&&w(row+0x120+4*k)==w(angle+0x100+4*k)&&w(row+0x60+4*k)==w(angle+0x50+4*k)&&w(row+0xf0+4*k)==w(position+0xf0+4*k)&&w(row+0x100+4*k)==w(position+0x100+4*k)&&w(row+0x50+4*k)==w(position+0x50+4*k));
   moving=out.moving;visits++;C(visits<=181);
  }
  C(visits==(speed==0?91u:speed==1?180u:46u)&&row[0]==7);
  const gh_game_mt before=random;gh_om_sub_output out;C(!gh_om_sub_step_001c3fc0(row,sizeof(row),1,rate,&random,&out,&pc)&&!out.count&&!out.moving);
  if(vibrate){uint32_t n;C(!gh_game_mt_next_0030f348(&expected,&n)&&!gh_game_mt_next_0030f348(&expected,&n)&&!memcmp(&random,&expected,sizeof(random)));}else C(!memcmp(&random,&before,sizeof(random)));
 }
 /* A genuine angular call pauses after two MT and before hierarchy return.
  * Copied/mutated continuations cannot replay its numeric prefix. */
 gh_om_sub_binding *binding=bridge->leaves;gh_actor_model *model=binding->model;uint8_t saved[GH_OM_SUB_BYTES],angles[16];memcpy(saved,binding->record,sizeof(saved));memcpy(angles,binding->angles,16);
 const uint32_t blend=w(model->root.bytes+0x27c),nan=0x7fc00000;memcpy(model->root.bytes+0x27c,&nan,4);
 gh_game_mt random={0};gh_game_mt_seed_0030f2b0(&random,887);gh_om_sub_rotation_call call={0};int moving=0;
 C(gh_om_sub_rotation_move_001c3f38(binding,&call,1,1,&random,&moving,&pc)==GH_ACTOR_MOTION_CALLEE&&pc==0x149eb8&&call.pending&&!call.applied&&!memcmp(angles,binding->angles,16));
 const gh_game_mt paused=random;uint8_t evaluated[GH_OM_SUB_BYTES];memcpy(evaluated,binding->record,sizeof(evaluated));gh_om_sub_rotation_call copied=call;
 C(gh_om_sub_rotation_move_001c3f38(binding,&copied,1,1,&random,&moving,&pc)==GH_ACTOR_MOTION_ARGUMENT);
 call.output.count=3;C(gh_om_sub_rotation_move_001c3f38(binding,&call,1,1,&random,&moving,&pc)==GH_ACTOR_MOTION_ARGUMENT&&!memcmp(&paused,&random,sizeof(paused)));call.output.count=2;
 call.output.relative[1]=0;C(gh_om_sub_rotation_move_001c3f38(binding,&call,1,1,&random,&moving,&pc)==GH_ACTOR_MOTION_ARGUMENT&&!memcmp(&paused,&random,sizeof(paused)));call.output.relative[1]=1;
 for(unsigned retry=0;retry<2;retry++)C(gh_om_sub_rotation_move_001c3f38(binding,&call,1,1,&random,&moving,&pc)==GH_ACTOR_MOTION_CALLEE&&pc==0x149eb8&&!memcmp(&paused,&random,sizeof(paused))&&!memcmp(evaluated,binding->record,sizeof(evaluated))&&!memcmp(angles,binding->angles,16));
 binding->record[0xc]=1;C(gh_om_sub_rotation_move_001c3f38(binding,&call,1,1,&random,&moving,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x1c7310&&!memcmp(&paused,&random,sizeof(paused)));binding->record[0xc]=0;
 memcpy(model->root.bytes+0x27c,&blend,4);C(!gh_om_sub_rotation_move_001c3f38(binding,&call,1,1,&random,&moving,&pc)&&moving&&!call.pending&&!memcmp(&paused,&random,sizeof(paused)));
 /* Relative publication must also roll back if its refresh fails. */
 uint8_t applied[16];memcpy(applied,binding->angles,16);memcpy(model->root.bytes+0x27c,&nan,4);const float relative[3]={.05f,-.01f,0};
 C(gh_om_sub_apply_rotation(binding,relative,1,1,&pc)==GH_ACTOR_MOTION_CALLEE&&pc==0x149eb8&&!memcmp(applied,binding->angles,16));memcpy(model->root.bytes+0x27c,&blend,4);
 memcpy(binding->record,saved,sizeof(saved));memcpy(binding->angles,angles,16);C(!gh_actor_model_update_hierarchy_00149eb8(model,GH_STATIC_BINARY32_REFERENCE));
 puts("PASS angular2/A 36 curves/3rates/reverse/zero+multi-axis/secondMT/no-motion draws; sharedposition raw-lane oracle and real hierarchy retry/copiedcall/mount/relative rollback");
}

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
  check_r508_rotation_kernel((gh_ol1b_state*)o->initialization);
  C(!gh_om_frame_next_call(&close));
#ifdef GH_TEST_R508_PCM_TRANSPORT
  C(!gh_om_frame_move(&close,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&close.complete&&o->view.bytes[0x2f5]==2&&o->view.bytes[0x604]==0xfe&&o->view.bytes[0x605]==0xff);
  r508_bridge_voice_flush(&voice);gh_game_mt expected_motion=hitstate->random;gh_ol1b_state *bridge=(gh_ol1b_state*)o->initialization;
  uint8_t *programs;gh_sound_span programs_span,sys,samples,afd;C(!gh_audio_bank_views(voice.registry,2,&programs_span,&sys,&samples,&afd));programs=(uint8_t*)programs_span.data+w(programs_span.data+4)+0x20*48;
  const uint32_t priority=w(programs+8),wrong_priority=priority+1;const unsigned sounds=voice.requests;
  for(unsigned tick=0;tick<91;tick++){
   C(!gh_om_frame_next_call(&close));
   if(!tick){const uint32_t blend=w(m->root.bytes+0x27c),nan=0x7fc00000;memcpy(m->root.bytes+0x27c,&nan,4);
    for(unsigned retry=0;retry<2;retry++){C(gh_om_frame_move(&close,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_CALLEE&&frontier==0x149eb8&&!close.complete&&close.special_phase==3&&bridge->leaf_cursor==0&&bridge->calls[0].pending&&bridge->leaves[0].record[0]==1&&!bridge->leaves[1].record[0]);
     if(!retry){uint32_t n;C(!gh_game_mt_next_0030f348(&expected_motion,&n)&&!gh_game_mt_next_0030f348(&expected_motion,&n));}C(!memcmp(&expected_motion,&hitstate->random,sizeof(expected_motion)));
    }memcpy(m->root.bytes+0x27c,&blend,4);
   }
   if(tick==1){bridge->leaves[1].part_index=3;
    for(unsigned retry=0;retry<2;retry++){C(gh_om_frame_move(&close,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x14bfe0&&bridge->leaf_cursor==1&&close.special_phase==3);
     if(!retry){uint32_t n;C(!gh_game_mt_next_0030f348(&expected_motion,&n)&&!gh_game_mt_next_0030f348(&expected_motion,&n));}C(!memcmp(&expected_motion,&hitstate->random,sizeof(expected_motion)));
    }bridge->leaves[1].part_index=2;
   }
   if(tick==90)memcpy(programs+8,&wrong_priority,4);
   gh_object_step_status result=gh_om_frame_move(&close,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);
   uint32_t n;unsigned draws=tick<2?2:4;while(draws--)C(!gh_game_mt_next_0030f348(&expected_motion,&n));
   C(!memcmp(&expected_motion,&hitstate->random,sizeof(expected_motion)));
   if(tick<90){C(!result&&close.complete&&o->view.bytes[0x2f5]==2&&o->view.bytes[0x604]==0xfe&&o->view.bytes[0x601]==1&&voice.requests==sounds);}
   else{C(result==GH_OBJSTEP_UNSUPPORTED&&frontier==0x2cdff0&&!close.complete&&close.special_phase==4&&bridge->leaf_cursor==2&&o->view.bytes[0x2f5]==2&&o->view.bytes[0x601]==1&&o->view.bytes[0x604]==0xfe&&bridge->leaves[0].record[0]==7&&bridge->leaves[1].record[0]==7);
    C(gh_om_frame_move(&close,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x2cdff0&&!memcmp(&expected_motion,&hitstate->random,sizeof(expected_motion))&&voice.requests==sounds);
    memcpy(programs+8,&priority,4);C(!gh_om_frame_move(&close,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&close.complete&&o->view.bytes[0x2f5]==3&&o->view.bytes[0x604]==15&&!o->view.bytes[0x605]&&!o->view.bytes[0x601]&&!o->view.bytes[0x600]&&voice.requests==sounds+1&&!memcmp(&expected_motion,&hitstate->random,sizeof(expected_motion)));
   }
   r508_bridge_voice_flush(&voice);
  }
  for(unsigned leaf=0;leaf<2;leaf++)C(!w(m->parts[2*leaf].bytes+0x100)&&!w(m->parts[2*leaf].bytes+0x104)&&!w(m->parts[2*leaf].bytes+0x108)&&!memcmp(original_position[leaf],m->parts[2*leaf].alias_d0,16));
  for(unsigned tick=0;tick<17;tick++){C(!gh_om_frame_next_call(&close)&&!gh_om_frame_move(&close,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&close.complete&&!memcmp(&expected_motion,&hitstate->random,sizeof(expected_motion)));
   C(tick<16?w(o->view.bytes+0x2f4)==0x302u:!w(o->view.bytes+0x2f4));C((int16_t)(o->view.bytes[0x604]|o->view.bytes[0x605]<<8)==14-(int)tick);r508_bridge_voice_flush(&voice);
  }
  C(!gh_ol1b_close_0017b6e8(o,&frontier)&&!w(o->view.bytes+0x2f4));
  puts("PASS actual R508 dual-leaf full117Move/364MT/1F+20/first+second-leaf and completion-audio retries/no duplicate MT/17signedtail/rootposition/closed setter no-op");
#else
  for(unsigned retry=0;retry<2;retry++)C(gh_om_frame_move(&close,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x2cb8a0&&!close.complete&&close.special_phase==2&&o->view.bytes[0x2f5]==2&&o->view.bytes[0x604]==0xff&&o->view.bytes[0x605]==0xff&&!memcmp(&close_random,&hitstate->random,sizeof(close_random)));
#endif
  C(!m->sound_borrowers);
 }
#ifdef GH_TEST_R508_PCM_TRANSPORT
 /* Both original20 cues now arise from the complete dual-leaf operation. */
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
   #ifdef GH_TEST_R508_PCM_TRANSPORT
   C(!w(leaf->bytes+0x100)&&!w(leaf->bytes+0x104)&&!w(leaf->bytes+0x108));
#else
   C(w(leaf->bytes+0x100)==0x3fb2b8c2&&!w(leaf->bytes+0x104)&&!w(leaf->bytes+0x108));
#endif
  }
  C(!gh_ol1b_close_fix_0017b718(o,&frontier)&&!frontier);
 }
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids};
 for(unsigned i=0;i<count;i++){gh_om_object*o=factory.objects+i;const uint32_t flags=w(o->view.bytes+0x250)|0xa0000002u;memcpy(o->view.bytes+0x250,&flags,4);const uint16_t timer=7;memcpy(o->view.bytes+0x604,&timer,2);gh_om300_full_retirement retired={0};gh_room_pool_status e=gh_om_retire_0030f8b0(&retired,&rb,o->handle);if(e)fprintf(stderr,"OL1B retire%d pc%X prefix%u full%u\n",e,retired.frontier,retired.prefix.stage,retired.stage);C(!e&&retired.stage==5&&!o->view.bytes&&!o->registered&&!o->acquired);}
 C(!pools.vectors[0].count&&!pools.vectors[3].count&&!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 C(!gh_game_object_pool_release_001fdfa8(hitstate,&frontier)&&!gh_collision_pairs_release(&pairs));free(hitstate);gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(file);free(raw);puts("PASS R508 original2 OL1B constructor/Init/part0 B-sphere/2leaf pitch/3coldMove/noMT/owner negatives/real environment resume/fullmode3/heap0");
}
