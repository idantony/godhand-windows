#include "../../src/platform/game_services.c"
#include "disc.h"
#include "game_stage.h"
#include "game_math_globals.h"
#include "game_esp_create.h"
#include "game_effects_frame.h"
#include "game_om350.h"
#include "game_actor_sequence.h"
#include <windows.h>
#include "game_om300_retire.h"
#define C(x) do{if(!(x)){fprintf(stderr,"R601room line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint64_t hash(const void*v,size_t n){const uint8_t*p=v;uint64_t h=UINT64_C(14695981039346656037);while(n--)h=(h^*p++)*UINT64_C(1099511628211);return h;}
typedef struct{gh_game_services*s;int done;gh_room_module_status e;const gh_bundle*room;gh_dvd_jobs*dvd;gh_heap*heap;}loader;
static void module_load(void*p,int32_t arg){loader*c=p;C(!arg);c->e=gh_room_module_load_002be708(&c->s->module,0x601);C(!c->e&&!gh_sound_scene_initialize_002cabe8(c->s->b.sound_scene,c->room,c->s->b.work,c->dvd,c->heap,c->s->scenario_threads));c->done=1;}
static unsigned running(gh_game_services*s){unsigned n=0;for(unsigned i=0;i<16;i++)n+=!!s->scenario_records[i].running;return n;}
typedef struct {gh_effect_create_bindings*fx;gh_actor_attached_sound*sound;unsigned calls;uint32_t handles[32];} sound_effect_owner;
static gh_actor_motion_status native_sound(void*raw,const gh_motion_sound_request*q,uint32_t*h,uint32_t*pc)
{
 sound_effect_owner*c=raw;gh_sequence_sound_proof proof;
 C(gh_actor_motion_sequence_sound_proof(q,&proof)&&proof.source_bank==2&&proof.source_program==q->program&&gh_om350_sequence_owner(q->sequence_owner));
 if(!c->calls){
  const unsigned nodes=gh_se_voice_active_nodes(c->sound->b.voices);const gh_game_mt before=*c->sound->b.random;uint32_t rejected=0;
  gh_motion_sound_request clone=*q;C(gh_actor_attached_sound_motion(c->sound,&clone,&rejected,pc)!=GH_ACTOR_MOTION_OK&&!rejected&&gh_se_voice_active_nodes(c->sound->b.voices)==nodes&&!memcmp(&before,c->sound->b.random,sizeof(before)));
  gh_actor_motion*motion=(gh_actor_motion*)q->sequence_owner;const uint8_t completed=motion->original_call.complete;motion->original_call.complete=0;C(!gh_om350_sequence_owner(motion)&&gh_actor_attached_sound_motion(c->sound,q,&rejected,pc)!=GH_ACTOR_MOTION_OK&&!rejected);motion->original_call.complete=completed;
  gh_om_object*object=(gh_om_object*)gh_om350_sequence_owner(motion);C(object);object->resource.source.generation++;C(!gh_om350_sequence_owner(motion)&&gh_actor_attached_sound_motion(c->sound,q,&rejected,pc)!=GH_ACTOR_MOTION_OK&&!rejected);object->resource.source.generation--;
  const gh_actor_part*part=q->part;C(part==q->model->parts+1);motion->pending_sound.part=motion->b.model->parts;
  C(gh_actor_attached_sound_motion(c->sound,q,&rejected,pc)!=GH_ACTOR_MOTION_OK&&!rejected);motion->pending_sound.part=part;
  C(gh_se_voice_active_nodes(c->sound->b.voices)==nodes&&!memcmp(&before,c->sound->b.random,sizeof(before)));
 }
 gh_actor_motion_status e=gh_actor_attached_sound_motion(c->sound,q,h,pc);
 if(e)fprintf(stderr,"350 sound request bank%d program%x record%zu e%d pc%x detail%d\n",q->bank,q->program,q->sequence_record_index,e,*pc,c->sound->detail);
 if(!e){C(c->calls<32);c->handles[c->calls++]=*h;}return e;
}
static gh_object_step_status native_effect(void*context,gh_effect_create_call*call,const gh_actor_model*model,uint32_t*pc)
{gh_effect_create_bindings b=*((sound_effect_owner*)context)->fx;b.model=model;gh_effect_status e=gh_game_effect_create_00306528(call,&b);*pc=call->frontier;return !e?GH_OBJSTEP_OK:e==GH_EFFECT_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE;}
static uint32_t fx_clock(void*raw){uint32_t*p=raw;return ++*p;}
static void check(gh_disc*disc,const uint8_t*elf,size_t elf_size,uint32_t flags){
 gh_game_services*s=calloc(1,sizeof(*s));C(s);size_t rn;
 uint8_t*raw=load(disc,"st6/r601.dat",&rn);
 const uint64_t rh=hash(raw,rn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placements={0};int original;C(gh_om_scene_bind_001c3cb8(&placements,&oms,&original)==GH_PLACE_UNSUPPORTED&&placements.count==13);
 uint8_t state=0;C(!gh_game_prepare_002a5d40(&s->prepare,(gh_core_save_view){0},0x601,&state)&&!gh_room_state_select_002bebc8(&s->prepare,0x601,0,&s->room_state));
 gh_heap*heap;C(!gh_heap_create(48*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&s->pools,&room,heap));
 gh_boot_work work={.room=0x601,.phase569=1,.canonical_rate574=1};gh_game_assets assets={.work=&work,.heap=heap};s->b.work=&work;s->b.assets=&assets;s->b.boot_elf=elf;s->b.boot_elf_bytes=elf_size;
 gh_game_init_state*init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));s->b.init=init;
 w32(s->room_state.active+4,flags);
 uint8_t*save=calloc(1,GH_CORE_SAVE_BYTES);gh_stage_case1*stage=calloc(1,sizeof(*stage));C(save&&stage);s->b.save=(gh_core_save_view){save,GH_CORE_SAVE_BYTES};s->b.stage=stage;C(!gh_core_save_system_init(s->b.save)&&!gh_core_save_game_init(s->b.save,&work));
 int made;C(!gh_game_player_construct_00312f00(&s->title_player,&s->pools,&work,&made)&&made);int16_t hp=100;memcpy(s->title_player.view.bytes+0x54a,&hp,2);

 gh_game_math_globals math={0};C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 uint32_t pc=0;C(!gh_hitarea_objects_construct_001fde00(init,&pc)&&!gh_game_object_pool_reset_001fdea8(init));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 C(!gh_scene_actors_0012e670(&s->scene_tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&s->scene_tables,heap));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 gh_stage_textures *textures;gh_game_world_light*light=calloc(1,sizeof(*light));C(light&&!gh_stage_textures_create(&textures)&&!gh_game_world_light_construct_002d6d80(light));
 uint8_t serial=0;s->meshes.factory_serial=&serial;const gh_scene_mesh_construction_bindings construction={textures,light,elf,elf_size};
 C(!gh_scene_meshes_bind_construction(&s->meshes,&construction));
 gh_scene_mesh_status mesh=gh_scene_meshes_construct_0031d1b0(&s->meshes,&s->scene_tables,&work,&room,&s->pools,heap);
 if(mesh)fprintf(stderr,"mesh%d pc%x idx%zu\n",mesh,s->meshes.frontier,s->meshes.current_index);C(!mesh&&s->meshes.count);
 gh_stage_slots gs={0},rs={0};gh_game_objects*global,*local;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));int added;
 const unsigned kinds[]={0x309,0x325,0x350};const char*paths[]={"om/om09.dat","om/om25.dat","om/om50.dat"};uint8_t*files[3];
 for(unsigned i=0;i<3;i++){size_t n;files[i]=load(disc,paths[i],&n);C(!gh_game_objects_add_pinned_001fece0(global,kinds[i],files[i],n,&added)&&added&&!gh_game_objects_set_file_extent(global,kinds[i],files[i],n));}
 size_t cn;uint8_t*core=load(disc,"etc/core.dat",&cn),*esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);gh_game_effects*effects=calloc(1,sizeof(*effects));C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,cn,&room));
 gh_effect_release_bindings storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=effects};
 gh_camera_envelope envelope={0};C(!gh_game_camera_envelope_from_elf(&envelope,elf,elf_size,&pc));gh_effect_create_bindings fx={.storage=storage,.work=&work,.random=&init->random,.atan_coeff=envelope.atan_coeff};
 gh_om_door_shared shared={0};C(!gh_om_door_shared_from_elf(&shared,elf,elf_size));
 uint32_t fog=0x123456;gh_om_initializer_bindings initializer={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=init,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size,.effects=&fx,.door_shared=&shared,.player=&s->title_player.view,.save=s->b.save};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings fb={.pools=&s->pools,.work=&work,.room_state=&s->room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&initializer,.resources=&resources};C(!gh_om_factory_bind(&s->om_factory,&fb,13));
 unsigned entered=0;for(unsigned i=6;i<13;i++){gh_om_placement_record row;C(!gh_om_scene_record_at(&placements,i,&row));gh_scene_placement_status e=gh_om_factory_create_record(&s->om_factory,&row,&original);if(e)fprintf(stderr,"factory row%u e%d pc%x\n",i,e,s->om_factory.frontier);C(!e&&original&&s->om_factory.count==++entered);}C(entered==7);s->objects=global;s->room_objects=local;




 /* Explicit isolation: first6 original OMS (41E/423x2/424/428x2) are not
  * constructed. REL1E48's genuine missing-gate branch is tested below. */
 gh_audio_registry*audio;gh_audio_output*output;int32_t audio_error=0;gh_se_voice_engine*voices;gh_sound_control control={0};gh_sound_scene sound_scene={0};
 C(!gh_audio_registry_create(&audio)&&!gh_audio_startup_load(audio,disc)&&!gh_audio_output_create(&output,&audio_error)&&!gh_audio_output_set_gain(output,0));
 gh_se_mix mix;C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(audio,output,&mix,&voices)&&!gh_sound_control_from_startup(&control,disc,audio)&&!gh_sound_scene_from_startup(&sound_scene,&control,audio)&&!gh_se_voice_bind_effect_config(voices,&control.effects)&&!gh_se_voice_bind_pitch_reference(voices,disc)&&!gh_se_voice_bind_external_adx(voices,disc,&control,elf,elf_size));
 gh_actor_attached_sound attached={0};const gh_actor_attached_sound_bindings attached_bind={voices,&control,&sound_scene,&work,&init->random};C(!gh_actor_attached_sound_bind(&attached,&attached_bind)&&!gh_actor_attached_sound_bind_scene_tables(&attached,&s->scene_tables));
 s->b.sound_control=&control;s->b.sound_scene=&sound_scene;s->b.audio_registry=audio;s->b.voices=voices;sound_effect_owner provider={&fx,&attached,0,{0}};
 const gh_game_mt mt=init->random;
 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);assets.dvd=&dvd;s->module.input.dvd=&dvd;s->module.input.heap=heap;s->module.input.threads=s->scenario_threads;
 loader lc={s,0,0,&room,&dvd,heap};int32_t slot;C(!gh_task_threads_start(s->scenario_threads,1,module_load,&lc,0,&slot));for(unsigned i=0;!lc.done&&i<8;i++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!gh_dvd_pump(&dvd));
 C(sound_scene.ready&&!gh_sound_scene_release_loading(&sound_scene,&dvd,heap));C(lc.done&&!lc.e&&s->module.room==0x601&&s->module.init_offset==0x1a0&&s->module.move_offset==0x460&&s->module.end_offset==0x468&&!running(s));
 const size_t before=gh_heap_used(heap);work.room=0x607;C(room_r601_init(s,&pc)==GH_SCENE_ARGUMENT&&gh_heap_used(heap)==before&&!s->r601_work.pointer);work.room=0x601;
 gh_bundle_entry ems;C(!gh_bundle_find(&room,"EMS",0,&ems));gh_em_scene_placements em={0};uint8_t stop=0,scenario=0;em.stop_flag=&stop;int loaded;
 C(!gh_em_scene_load_native_00294b98(&em,&s->room_state,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded&&s->room_state.active[8]==22);
 for(unsigned i=0;i<22;i++)s->room_state.active[0xc+i*24+0x14]=1;
 gh_enemy_ems_bindings eb={.actor={.entry={.pools=&s->pools,.init=init,.work=&work,.room_objects=local,.global_objects=global},.numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE}};
 gh_em_resource_bindings rb={.em=&em,.room=&s->room_state,.room_objects=local,.work=&work,.scenario14=&scenario};gh_em_resource_prefix prefix={0};int detail;
 C(room_r601_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x2952d0&&s->r601_stage==6&&!s->r601_spawn_cursor&&s->r601_release_cursor==3&&s->r601_route==2&&running(s)==1);
 size_t held=gh_heap_used(heap);for(unsigned i=0;i<2;i++)C(room_r601_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x2952d0&&gh_heap_used(heap)==held&&!s->r601_spawn_cursor&&running(s)==1);
 C(!gh_em_resources_00294ca0(&prefix,&rb)&&prefix.stage==9&&prefix.prefix_complete&&prefix.spawn_cursor==22&&!prefix.live_count);
 C(!gh_enemy_ems_spawn_00294ca0(&s->enemies,&prefix,&s->room_state,&eb,&pc,&detail)&&s->enemies);
 C(!room_r601_init(s,&pc)&&!pc&&s->r601_stage==9&&s->r601_spawn_cursor==4&&!s->r601_set.stage&&running(s)==1&&s->scenario_exit.call==room_r601_exit&&u32(s->scenario_scalar+0xec)==0x468);
 C(!gh_scene_at_initialize_units_002c0f90(&s->scene_at,&room,heap,0x601,1));const size_t completed=gh_heap_used(heap);const uint8_t saved_serial=serial;
 for(unsigned i=0;i<20;i++)C(!room_r601_init(s,&pc)&&!room_r601_move(s,&pc)&&!room_r601_exit(s,&pc)&&!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!s->r601_frontier&&gh_heap_used(heap)==completed&&serial==saved_serial&&!memcmp(&mt,&init->random,sizeof(mt))&&running(s)==1);
 gh_at_native_unit jump,checked;C(!gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&jump)&&jump.bytes&&!room_action_jump_unit(s,jump.bytes,&checked,&pc)&&checked.bytes==jump.bytes);
 gh_scene_at_task_request q={jump,jump.bytes[0x39],jump.bytes[0x3a],0x2c2078,0,2};gh_game_action_buttons_reset_001f72c0(&s->action_buttons);C(!gh_game_services_stage2_action_offer(s,&q,&pc));uint8_t copy[0x9c];memcpy(copy,jump.bytes,sizeof(copy));q.unit.bytes=copy;C(gh_game_services_stage2_action_offer(s,&q,&pc)==GH_AT_UNSUPPORTED);
 gh_bundle_entry jmp;C(!gh_bundle_find(&room,"JMP",0,&jmp));gh_game_loop loop={0};gh_game_door_bindings db={.work=&work,.loop=&loop,.scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},.prepare=&s->prepare,.player=&s->title_player};gh_game_door door={0};C(!gh_game_door_from_elf(&door,elf,elf_size));C(gh_game_door_request_jump_002004c8(&door,&db,&jmp,1,0,2,0)==GH_DOOR_UNSUPPORTED&&door.frontier==0x2aecd0&&door.target_room==0x605&&door.point==0);
 for(unsigned tick=20;tick<31;tick++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status);
 C(!s->r601_frontier&&running(s)==1&&!s->r601_spawner.bound&&s->om_factory.count==8&&serial==(uint8_t)(saved_serial+1));
 C(!gh_game_services_task_status(s,&pc)&&!pc);
 uint8_t probe[0x8d0];memset(probe,0xcd,sizeof(probe));gh_title_player_view constructed;C(!gh_om350_construct_001a5100(probe,sizeof(probe),&constructed)&&u32(probe+0x214)==0x4272f8&&probe[0x620]==0xcd&&probe[0x62c]==0xcd);
 for(unsigned n=0;n<7;n++){uint8_t*r=probe+0x630+n*0x60;C(!r[0x54]);for(unsigned q=0;q<5;q++)C(!u32(r+16*q)&&!u32(r+16*q+4)&&!u32(r+16*q+8)&&u32(r+16*q+12)==0x3f800000);}
 /* Original478 subtracts292F50 immediately, then sleeps1 until280 expires. */
 const gh_game_mt before_period=init->random;const uint8_t period_serial=serial;
 for(unsigned tick=31;tick<309;tick++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!s->r601_frontier&&s->om_factory.count==8&&serial==period_serial&&!memcmp(&before_period,&init->random,sizeof(before_period)));
 C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!s->r601_frontier&&s->om_factory.count==9&&serial==(uint8_t)(period_serial+1)&&!s->r601_spawner.bound);
 float saved_speed;memcpy(&saved_speed,init->enemies+0x548,4);const float speed=1.5f;memcpy(init->enemies+0x548,&speed,4);work.canonical_rate574=2;
 fenv_t saved_env;C(!fegetenv(&saved_env)&&!fesetround(FE_UPWARD));float product=-1;C(!gh_enemy_manager_speed_rate_00292f50(init,&work,&product)&&product==3&&fegetround()==FE_UPWARD&&!memcmp(&before_period,&init->random,sizeof(before_period)));C(!fesetenv(&saved_env));memcpy(init->enemies+0x548,&saved_speed,4);work.canonical_rate574=1;
 gh_om_object*objects[3]={s->om_factory.objects+7,s->om_factory.objects+8,NULL};gh_om_runtime_create next={0};C(!gh_om_factory_create_0030fa98(&s->om_factory,&next,0x350,0xffff,objects+2)&&objects[2]);
 initializer.shapes=NULL;C(gh_om_factory_initialize_runtime_350(&s->om_factory,objects[2])==GH_PLACE_UNSUPPORTED&&s->om_factory.frontier==0x1fdaf0);
 const size_t retry_heap=gh_heap_used(heap);const uint8_t retry_serial=serial;for(unsigned n=0;n<2;n++)C(gh_om_factory_initialize_runtime_350(&s->om_factory,objects[2])==GH_PLACE_UNSUPPORTED&&s->om_factory.frontier==0x1fdaf0&&gh_heap_used(heap)==retry_heap&&serial==retry_serial);
 initializer.shapes=&shapes;C(!gh_om_factory_initialize_runtime_350(&s->om_factory,objects[2]));
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=&init->camera;gh_object_opacity_environment opacity={init,&camera,&s->title_player.view,1};const float rate=1;gh_om_frame_runtime moving={.init=init,.canonical_rate=&rate,.solids=&solids,.scene_tables=&s->scene_tables,.create_effect=native_effect,.break_sound=native_sound,.context=&provider};
 for(unsigned n=0;n<2;n++){gh_om_object*o=objects[n];gh_om350_state*t=(gh_om350_state*)o->initialization;const gh_actor_part*root;
  C(o->runtime_kind==0x350&&o->view.size==0x8d0&&t->common.stage==13&&t->attack_created&&t->common.hitarea_created&&t->solid_created&&t->solid&&t->sphere&&u32(o->view.bytes+0x548)==0x00140014&&gh_om350_registered_owner(&t->common.model,NULL)==o&&!gh_actor_model_part_at(&t->common.model,0,&root));
  for(unsigned h=0;h<2;h++){const gh_hitarea_object*hit=h?&t->common.hitarea:&t->attack;const uint8_t*node;gh_collision_pair_shape shape;const uint8_t*matrix;C(!gh_hitarea_node_at(hit,0,&node,&shape)&&!gh_collision_pair_shape_source_matrix(&shape,&matrix)&&matrix==root->bytes+0x80&&u32(shape.record+0x1f0)==(h?0x40200000u:0x40000000u));}
  C((t->attack.bytes[0x46]|t->attack.bytes[0x47]<<8)==0x55&&u32(t->attack.bytes+0x4c)==100&&!o->view.alias_f0[0]&&!o->view.alias_f0[1]&&!o->view.alias_f0[2]);
  gh_object_move_request q={.handle=o->handle,.actor=o->view,.original_entry=0x1a5470};
  for(unsigned bad=0;bad<4;bad++){gh_object_move_request changed=q;gh_om_frame_state denied={0};if(!bad)o->resource.source.generation++;if(bad==1)o->view.bytes[0x214]^=1;if(bad==2)changed.original_entry+=8;if(bad==3)changed.handle++;
   C(gh_om_frame_move(&denied,&s->om_factory,&changed,&work,GH_STATIC_BINARY32_REFERENCE,&pc)!=GH_OBJSTEP_OK&&!denied.bound);
   if(!bad)o->resource.source.generation--;if(bad==1)o->view.bytes[0x214]^=1;
  }
  gh_om_frame_state frame={0};C(!gh_om_frame_bind_runtime(&frame,&moving)&&!gh_om_frame_bind_environment(&frame,&opacity));fx.storage.emitters=NULL;
  gh_object_step_status step=gh_om_frame_move(&frame,&s->om_factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc);fprintf(stderr,"350 first move%d pc%x phase%u special%u motion%u/%u trans%u effect%u\n",step,pc,frame.phase,frame.special_phase,t->motion.bound,t->motion.complete,t->transition.stage,t->effect.stage);
  C(step!=GH_OBJSTEP_OK&&!frame.complete&&pc==0x306528&&frame.special_phase==1&&t->motion.complete);
  const gh_game_mt waiting=init->random;const size_t waiting_heap=gh_heap_used(heap);for(unsigned retry=0;retry<2;retry++)C(gh_om_frame_move(&frame,&s->om_factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc)==step&&pc==0x306528&&gh_heap_used(heap)==waiting_heap&&!memcmp(&waiting,&init->random,sizeof(waiting)));
  fx.storage.emitters=emitters;step=gh_om_frame_move(&frame,&s->om_factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc);fprintf(stderr,"350 resumed move%d pc%x effect%u/%u count%u sub%u timer%u\n",step,pc,t->effect.stage,t->effect.complete,t->effect.count,o->view.bytes[0x2f5],o->view.bytes[0x628]);C(!step&&frame.complete&&t->effect.complete&&t->effect.count==7);
  const gh_game_mt after_effect=init->random;
  unsigned ticks=1;gh_voice_status updated=GH_VOICE_OK;
  while(ticks<100){C(!gh_om_frame_next_call(&frame));step=gh_om_frame_move(&frame,&s->om_factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc);ticks++;if(step)break;C(frame.complete);updated=gh_se_voice_update(voices);if(updated)break;}
  fprintf(stderr,"350 actualphase1 ticks%u Move%d SEupdate%d pc%x sub%u timer%u calls%u\n",ticks,step,updated,gh_se_voice_frontier(voices),o->view.bytes[0x2f5],o->view.bytes[0x628],provider.calls);
  C(ticks==19&&!step&&frame.complete&&updated==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x2ce588&&provider.calls==2*(n+1)&&o->view.bytes[0x2f5]==2&&o->view.bytes[0x628]==52);
  gh_se_voice_info pcm_voice,adx_voice;const uint32_t pcm_handle=provider.handles[2*n],adx_handle=provider.handles[2*n+1];
  C(pcm_handle&&adx_handle&&!gh_se_voice_query(voices,pcm_handle,&pcm_voice)&&pcm_voice.bank==2&&pcm_voice.program==0x91&&pcm_voice.pending&&!pcm_voice.native_voice&&pcm_voice.frames&&pcm_voice.attached_part==1&&pcm_voice.attached_model==&t->common.model);
  C(!gh_se_voice_query(voices,adx_handle,&adx_voice)&&adx_voice.bank==2&&adx_voice.program==0x92&&!adx_voice.pending&&adx_voice.native_voice&&adx_voice.frames==62531&&adx_voice.rate==48000&&adx_voice.attached_part==1&&adx_voice.attached_model==&t->common.model&&adx_voice.channel>=48&&adx_voice.channel<50);
  uint64_t played=0;int active=0;for(unsigned wait=0;wait<50&&!played;wait++){Sleep(2);C(!gh_audio_output_active(output,adx_voice.native_voice,&active,&played));}C(played&&active);
  uint8_t descriptor[48],selected_seh=0;gh_audio_reverb_selection wet;
  C(!gh_audio_get_program(audio,2,0x91,0,descriptor)&&!gh_actor_sound_reverb_002cae10(&sound_scene.seh,pcm_voice.source_position,&selected_seh)&&selected_seh==1&&!gh_audio_reverb_select_002ce618(descriptor,5,u32((const uint8_t*)&work+0x5e4),selected_seh,&wet)&&wet.seh_selected&&wet.pcm_wet&&!wet.external);
  const gh_game_mt pending_mt=init->random;uint16_t pending_pitch;C(!gh_se_voice_pitch_state(voices,&pending_pitch));const unsigned pending_nodes=gh_se_voice_active_nodes(voices);
  for(unsigned retry=0;retry<2;retry++){uint16_t pitch;C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x2ce588&&!gh_se_voice_pitch_state(voices,&pitch)&&pitch==pending_pitch&&gh_se_voice_active_nodes(voices)==pending_nodes&&!memcmp(&pending_mt,&init->random,sizeof(pending_mt)));gh_se_voice_info again;C(!gh_se_voice_query(voices,pcm_handle,&again)&&again.pending&&!again.native_voice&&again.frames==pcm_voice.frames);}
  /* Independent real spawn31/spawn310 audio components end at the actual
   * unsupported wet renderer. Cancel their native voices before the next case. */
  C(!gh_se_voice_abort_attached_owner(voices,&attached)&&!t->common.model.sound_borrowers&&!gh_se_voice_active_nodes(voices));
  C(!memcmp(&after_effect,&init->random,sizeof(after_effect)));


 }
 gh_effects_frame_globals fx_globals={0};C(!gh_effects_frame_globals_from_elf(&fx_globals,elf,elf_size));fx_globals.world_light=light;
 gh_game_scene_aux fx_profile={0};uint32_t clock=0;gh_game_effects_frame effect_frame={0};
 const gh_effects_frame_bindings effect_bind={.storage=storage,.work=&work,.init=init,.current_player=&s->title_player.view,.globals=&fx_globals,.profile=&fx_profile,.clock=fx_clock,.clock_context=&clock,.atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.camera=&camera,.actors=&s->scene_tables};
 gh_effect_status fx_step=gh_game_effects_frame_update_0030f228(&effect_frame,&effect_bind);
 fprintf(stderr,"350 effects frame%d pc%x stage%u emitter%u esp%u counts%u/%u\n",fx_step,effect_frame.frontier,effect_frame.stage,effect_frame.emitter_index,effect_frame.esp_index,effect_frame.emitter_count,effect_frame.esp_count);C(!fx_step&&fx_globals.emitter_count_3c3bc0==14);
 for(unsigned tick=1;tick<9;tick++){fx_step=gh_game_effects_frame_update_0030f228(&effect_frame,&effect_bind);if(fx_step)fprintf(stderr,"350 FX tick%u e%d pc%x stage%u emitter%u esp%u\n",tick+1,fx_step,effect_frame.frontier,effect_frame.stage,effect_frame.emitter_index,effect_frame.esp_index);C(!fx_step);}
 unsigned live_sprites=0;for(unsigned slot=0;slot<1024;slot++){gh_effect_esp_view particle;if(!gh_effect_create_esp_at(effects,slot,&particle)&&(particle.actor==&objects[0]->view||particle.actor==&objects[1]->view)){if(!particle.initialized||!gh_effect_registered_object_esp_is_bound(effects,&particle))fprintf(stderr,"350 particle slot%u init%u type%u tag%x mode%x serial%u bound%d parent%d\n",slot,particle.initialized,particle.type,u32(particle.payload+0x23a),u32(particle.payload+0x10c),particle.serial,gh_effect_registered_object_esp_is_bound(effects,&particle),particle.parent_emitter);C(particle.initialized&&gh_effect_registered_object_esp_is_bound(effects,&particle));live_sprites++;}}C(live_sprites);

 gh_effect_emitter_view owned_fx;C(!gh_effect_create_emitter_at(effects,0,&owned_fx)&&gh_effect_registered_object_emitter_is_bound(effects,&owned_fx));gh_effect_emitter_view denied_fx=owned_fx;denied_fx.serial++;C(!gh_effect_registered_object_emitter_is_bound(effects,&denied_fx));denied_fx=owned_fx;denied_fx.selector=NULL;C(!gh_effect_registered_object_emitter_is_bound(effects,&denied_fx));
 uint8_t cloned_fx[0x2f0];memcpy(cloned_fx,owned_fx.record.bytes,sizeof(cloned_fx));denied_fx=owned_fx;denied_fx.record.bytes=cloned_fx;C(!gh_effect_registered_object_emitter_is_bound(effects,&denied_fx));
 objects[0]->resource.source.generation++;C(!gh_effect_registered_object_emitter_is_bound(effects,&owned_fx));objects[0]->resource.source.generation--;C(gh_effect_registered_object_emitter_is_bound(effects,&owned_fx));
 gh_om300_retire_bindings retire={.factory=&s->om_factory,.tables=&s->scene_tables,.scroll=&s->r100.collision,.solids=&solids,.effects=storage};
 for(unsigned n=0;n<3;n++){gh_om_object*o=objects[n];C(!gh_om_retire_mark_00312708(&s->om_factory,o->handle,voices,&pc));w32(o->view.bytes+0x250,u32(o->view.bytes+0x250)|0xa0000002u);gh_om300_full_retirement cursor={0};gh_room_pool_status retired=gh_om_retire_0030f8b0(&cursor,&retire,o->handle);if(retired)fprintf(stderr,"350 retire%d pc%x stage%u prefix%u\n",retired,cursor.frontier,cursor.stage,cursor.prefix.stage);C(!retired&&cursor.stage==5&&!o->view.bytes&&!o->registered);}
 /* Effect births consume their original MT; cold animation draws none. */
 C(!gh_actor_attached_sound_abort(&attached));gh_se_voice_destroy(voices);gh_audio_output_destroy(output);gh_audio_registry_destroy(audio);s->b.voices=NULL;s->b.audio_registry=NULL;s->b.sound_scene=NULL;s->b.sound_control=NULL;C(!gh_enemy_ems_release_native(&s->enemies,&pc));for(unsigned i=0;i<16;i++)C(!gh_task_threads_cancel(s->scenario_threads,(int32_t)i));C(!gh_task_threads_destroy(s->scenario_threads));s->scenario_threads=NULL;
 C(!gh_scene_at_quit_002c1270(&s->scene_at,&pc)&&!gh_effect_create_begin_native_shutdown(effects)&&!gh_om_factory_release(&s->om_factory)&&!release_stage2_room_init(s)&&!s->r601_work.pointer&&!s->r601_stage&&!s->r601_frontier);C(!release_stage2_room_init(s));
 C(!gh_room_module_release(&s->module)&&!gh_scene_meshes_release_prefix(&s->meshes)&&!gh_scene_dynamic_release(&dynamic)&&!gh_collision_scroll_mutation_release(&s->r100.collision)&&!gh_scene_actors_reset_0012e800(&s->scene_tables));
 C(!gh_game_title_player_release(&s->title_player)&&!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&s->pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));gh_stage_textures_destroy(textures);free(light);C(hash(raw,rn)==rh);free(init);for(unsigned i=0;i<3;i++)free(files[i]);free(raw);free(save);free(stage);gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emitters);free(core);free(s);
 printf("PASS R601 flags%08X actual7OMS/6props-isolated/SCP/SCA/REL,real22-killedEMS/Init/retry/R605/native350/realInit/actualphase1-SEQ19/PCM91-wet-frontier/nativeADX92/periodic/heap0\n",flags);
}
int main(int argc,char**argv){C(argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t n=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(n);C(elf&&!gh_disc_read_boot_elf(d,0,elf,n));check(d,elf,n,0x40000000u);check(d,elf,n,0xc0000000u);free(elf);gh_disc_close(d);return 0;}
