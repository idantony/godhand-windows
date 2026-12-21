#include "../../src/platform/game_services.c"
#include "disc.h"
#include "game_stage.h"
#include "game_math_globals.h"
#include "game_esp_create.h"
#include "game_effects_frame.h"
#define C(x) do{if(!(x)){fprintf(stderr,"R603room line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
/* Device-free PCM boundary recorder. The real decoder/ADSR/resampler and
 * queued voice engine run; this fixture never creates an audio device. */
static max_align_t slide_audio_identity;static unsigned slide_pcm_count;static uint64_t slide_pcm_hash;static size_t slide_pcm_frames;static int slide_pcm_live[64];
static gh_voice_status slide_record(gh_audio_output*o,const gh_adpcm_pcm*p,uint32_t*h){C(o==(gh_audio_output*)&slide_audio_identity&&p&&p->samples&&p->frames&&!p->loop_frames&&slide_pcm_count<64);uint64_t x=UINT64_C(14695981039346656037);unsigned nonzero=0;for(size_t i=0;i<p->frames;i++){uint16_t v=(uint16_t)p->samples[i];nonzero+=v!=0;x=(x^(v&255))*UINT64_C(1099511628211);x=(x^(v>>8))*UINT64_C(1099511628211);}C(nonzero);slide_pcm_hash=x;slide_pcm_frames=p->frames;slide_pcm_live[slide_pcm_count]=1;*h=++slide_pcm_count;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_play(gh_audio_output*o,const gh_adpcm_pcm*p,uint32_t rate,float l,float r,uint32_t*h){fprintf(stderr,"R603 PCM rate%u gain%.9g/%.9g\n",rate,l,r);C(rate==48000&&l>=0&&r>=0&&l+r>0);return slide_record(o,p,h);}
gh_voice_status __wrap_gh_audio_output_play_stereo(gh_audio_output*o,const gh_adpcm_pcm*p,uint32_t rate,float l,float r,uint32_t*h){(void)o;(void)p;(void)rate;(void)l;(void)r;(void)h;C(0);return GH_VOICE_UNSUPPORTED;}
gh_voice_status __wrap_gh_audio_output_play_q12(gh_audio_output*o,const gh_adpcm_pcm*p,uint16_t pitch,float l,float r,uint32_t*h){C(pitch&&l>0&&r>0);return slide_record(o,p,h);}
gh_voice_status __wrap_gh_audio_output_active(gh_audio_output*o,uint32_t h,int*a,uint64_t*p){C(o==(gh_audio_output*)&slide_audio_identity&&h&&h<=slide_pcm_count);*a=slide_pcm_live[h-1];*p=0;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_stop(gh_audio_output*o,uint32_t h){C(o==(gh_audio_output*)&slide_audio_identity&&h&&h<=slide_pcm_count);slide_pcm_live[h-1]=0;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_voice_gain(gh_audio_output*o,uint32_t h,float l,float r){C(o==(gh_audio_output*)&slide_audio_identity&&h&&h<=slide_pcm_count&&l>=0&&r>=0);return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_voice_pitch_ratio(gh_audio_output*o,uint32_t h,uint16_t a,uint16_t b){C(o==(gh_audio_output*)&slide_audio_identity&&h&&h<=slide_pcm_count&&a&&b);return GH_VOICE_OK;}
typedef struct{gh_sound_scene*scene;const gh_bundle*room;gh_boot_work*work;gh_dvd_jobs*dvd;gh_heap*heap;gh_task_threads*threads;int done;} slide_loader;
static void slide_load(void*ctx,int32_t arg){slide_loader*l=ctx;C(!arg&&!gh_sound_scene_initialize_002cabe8(l->scene,l->room,l->work,l->dvd,l->heap,l->threads));l->done=1;}
typedef struct{gh_actor_attached_sound attached;gh_sound_control control;gh_sound_scene scene;gh_se_voice_engine*voices;gh_game_mt*random;unsigned accepted,attempts,allow;const gh_motion_sound_request*pending;} slide_probe;
static void slide_audio_open(slide_probe*p,gh_audio_registry*r,gh_se_voice_engine*v,gh_disc*d,gh_boot_work*w,gh_game_mt*mt,const gh_bundle*room,gh_heap*heap,gh_game_scene_tables*tables){
 slide_pcm_count=0;memset(slide_pcm_live,0,sizeof(slide_pcm_live));p->voices=v;p->random=mt;C(!gh_sound_control_from_startup(&p->control,d,r)&&!gh_sound_scene_from_startup(&p->scene,&p->control,r));
 gh_task_record32 records[4]={0};gh_task_manager manager={.records=records,.capacity=4,.count=4,.current_index=-1};gh_task_threads*threads;C(!gh_task_threads_create(&manager,&threads));gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,d);slide_loader load={&p->scene,room,w,&dvd,heap,threads,0};int32_t slot=-1;C(!gh_task_threads_start(threads,2,slide_load,&load,0,&slot));for(unsigned i=0;!load.done&&i<32;i++)C(!gh_tasks_run_matching_002d52a0(&manager).status&&!gh_dvd_pump(&dvd));C(load.done&&!gh_task_threads_destroy(threads)&&!gh_se_voice_bind_pitch_reference(v,d));
 const gh_actor_attached_sound_bindings binding={v,&p->control,&p->scene,w,mt};C(!gh_actor_attached_sound_bind(&p->attached,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&p->attached,tables));
}
static void slide_audio_flush(slide_probe*p){const gh_game_mt before=*p->random;gh_voice_status e=gh_se_voice_update(p->voices);if(e)fprintf(stderr,"OL29 PCM e%d pc%X\n",e,gh_se_voice_frontier(p->voices));C(!e&&!memcmp(&before,p->random,sizeof(before)));for(unsigned i=0;i<slide_pcm_count;i++)slide_pcm_live[i]=0;C(!gh_se_voice_update(p->voices)&&!gh_se_voice_active_nodes(p->voices));}

static uint64_t hash(const void*v,size_t n){const uint8_t*p=v;uint64_t h=UINT64_C(14695981039346656037);while(n--)h=(h^*p++)*UINT64_C(1099511628211);return h;}
typedef struct{gh_game_services*s;int done;gh_room_module_status e;}loader;
static void module_load(void*p,int32_t arg){loader*c=p;C(!arg);c->e=gh_room_module_load_002be708(&c->s->module,0x603);c->done=1;}
static unsigned running(gh_game_services*s){unsigned n=0;for(unsigned i=0;i<16;i++)n+=!!s->scenario_records[i].running;return n;}
static void check(gh_disc*disc,const uint8_t*elf,size_t elf_size,uint32_t flags){
 gh_game_services*s=calloc(1,sizeof(*s));C(s);size_t rn;
 uint8_t*raw=load(disc,"st6/r603.dat",&rn);
 const uint64_t rh=hash(raw,rn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placements={0};int original;C(gh_om_scene_bind_001c3cb8(&placements,&oms,&original)==GH_PLACE_UNSUPPORTED&&placements.count==11);
 uint8_t state=0;C(!gh_game_prepare_002a5d40(&s->prepare,(gh_core_save_view){0},0x603,&state)&&!gh_room_state_select_002bebc8(&s->prepare,0x603,0,&s->room_state));
 gh_heap*heap;C(!gh_heap_create(48*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&s->pools,&room,heap));
 gh_boot_work work={.room=0x603,.canonical_rate574=1};gh_game_assets assets={.work=&work,.heap=heap};s->b.work=&work;s->b.assets=&assets;s->b.boot_elf=elf;s->b.boot_elf_bytes=elf_size;
 gh_game_init_state*init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));s->b.init=init;
 w32(s->room_state.active+4,flags);
 uint8_t*save=calloc(1,GH_CORE_SAVE_BYTES);gh_stage_case1*stage=calloc(1,sizeof(*stage));C(save&&stage);s->b.save=(gh_core_save_view){save,GH_CORE_SAVE_BYTES};s->b.stage=stage;C(!gh_core_save_system_init(s->b.save)&&!gh_core_save_game_init(s->b.save,&work));
 int made;C(!gh_game_player_construct_00312f00(&s->title_player,&s->pools,&work,&made)&&made);int16_t hp=100;memcpy(s->title_player.view.bytes+0x54a,&hp,2);

 gh_game_math_globals math={0};C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));s->b.math_globals=&math;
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
 const unsigned kinds[]={0x309,0x325,0x3d9};const char*paths[]={"om/om09.dat","om/om25.dat","om/omd9.dat"};uint8_t*files[3];
 for(unsigned i=0;i<3;i++){size_t n;files[i]=load(disc,paths[i],&n);C(!gh_game_objects_add_pinned_001fece0(global,kinds[i],files[i],n,&added)&&added&&!gh_game_objects_set_file_extent(global,kinds[i],files[i],n));}
 size_t cn;uint8_t*core=load(disc,"etc/core.dat",&cn),*esp=calloc(1,0x100180),*emitters=calloc(1,0x26070);gh_game_effects*effects=calloc(1,sizeof(*effects));C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26070,core,cn,&room));
 gh_effect_release_bindings storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26070,.actor_match=gh_effect_create_actor_match,.context=effects};
 gh_camera_envelope envelope={0};C(!gh_game_camera_envelope_from_elf(&envelope,elf,elf_size,&pc));gh_effect_create_bindings fx={.storage=storage,.work=&work,.random=&init->random,.atan_coeff=envelope.atan_coeff};
 gh_om_door_shared shared={0};C(!gh_om_door_shared_from_elf(&shared,elf,elf_size));
 uint32_t fog=0x123456;gh_om_initializer_bindings initializer={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=init,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size,.effects=&fx,.door_shared=&shared,.player=&s->title_player.view,.save=s->b.save,.room_state=&s->room_state};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings fb={.pools=&s->pools,.work=&work,.room_state=&s->room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&initializer,.resources=&resources};C(!gh_om_factory_bind(&s->om_factory,&fb,12));
 for(unsigned i=0;i<11;i++){gh_om_placement_record row;C(!gh_om_scene_record_at(&placements,i,&row));if(row.type==0x426)continue;gh_scene_placement_status e=gh_om_factory_create_record(&s->om_factory,&row,&original);if(e)fprintf(stderr,"factory row%u e%d pc%x\n",i,e,s->om_factory.frontier);C(!e&&original&&s->om_factory.count==i+1);}




 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);assets.dvd=&dvd;s->module.input.dvd=&dvd;s->module.input.heap=heap;s->module.input.threads=s->scenario_threads;
 loader lc={s,0,0};int32_t slot;C(!gh_task_threads_start(s->scenario_threads,1,module_load,&lc,0,&slot));for(unsigned i=0;!lc.done&&i<8;i++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!gh_dvd_pump(&dvd));
 C(lc.done&&!lc.e&&s->module.room==0x603&&s->module.init_offset==0x1a0&&s->module.move_offset==0x278&&s->module.end_offset==0x280&&!running(s));
 /* Use real core_usa ID data and the original cockpit scroll queue. */
 size_t un;uint8_t*usa=load(disc,"etc/core_usa.bin",&un);gh_bundle ub;gh_bundle_entry idd;gh_id_state*id=calloc(1,sizeof(*id));gh_id_runtime*runtime=NULL;
 C(id&&!gh_bundle_open(usa,un,&ub)&&!gh_id_find_language_data(&ub,&idd)&&!gh_id_system_init_002acc70(id,&idd)&&!gh_id_runtime_create(id,1,&runtime)&&!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST));
 C(!gh_game_cockpit_create(runtime,id,&init->random,&s->cockpit)&&!gh_game_cockpit_initialize_00140c88(s->cockpit,s->b.save)&&!gh_game_cockpit_room_reset_00140de0(s->cockpit,s->b.save,&work,init->heat));
 gh_audio_registry*registry=NULL;gh_se_mix mix;gh_se_voice_engine*voices=NULL;slide_probe audio={0};
 /* Real native item COREFA is decoded at a device-free recorder. */
 C(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(registry,(gh_audio_output*)&slide_audio_identity,&mix,&voices));
 slide_audio_open(&audio,registry,voices,disc,&work,&init->random,&room,heap,&s->scene_tables);

 s->b.voices=voices;s->b.sound_control=&audio.control;s->b.sound_scene=&audio.scene;s->b.id=id;
 C(!gh_scene_at_initialize_units_002c0f90(&s->scene_at,&room,heap,0x603,1));
 gh_bundle_entry ems;C(!gh_bundle_find(&room,"EMS",0,&ems));gh_em_scene_placements em={0};uint8_t stop=0,scenario=0;em.stop_flag=&stop;int loaded;
 C(!gh_em_scene_load_native_00294b98(&em,&s->room_state,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded&&s->room_state.active[8]==5);
 for(unsigned i=0;i<5;i++)s->room_state.active[0xc+i*24+0x14]=1;
 gh_enemy_ems_bindings eb={.actor={.entry={.pools=&s->pools,.init=init,.work=&work,.room_objects=local,.global_objects=global},.numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE}};
 gh_em_resource_bindings rb={.em=&em,.room=&s->room_state,.room_objects=local,.work=&work,.scenario14=&scenario};gh_em_resource_prefix prefix={0};int detail;
 C(!gh_em_resources_00294ca0(&prefix,&rb)&&prefix.stage==9&&prefix.prefix_complete&&prefix.spawn_cursor==5&&!prefix.live_count);C(!gh_enemy_ems_spawn_00294ca0(&s->enemies,&prefix,&s->room_state,&eb,&pc,&detail)&&s->enemies);
 const size_t before=gh_heap_used(heap);work.room=0x602;C(room_r603_init(s,&pc)==GH_SCENE_ARGUMENT&&gh_heap_used(heap)==before&&!s->r603_stage);work.room=0x603;
 gh_game_cockpit*bound=s->cockpit;s->cockpit=NULL;C(room_r603_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x13f330&&s->r603_stage==2&&gh_heap_used(heap)==before+0x30c&&!running(s));
 const size_t held=gh_heap_used(heap);for(unsigned i=0;i<2;i++)C(room_r603_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x13f330&&gh_heap_used(heap)==held&&!running(s));s->cockpit=bound;
 C(!room_r603_init(s,&pc)&&s->r603_stage==7&&running(s)==2&&s->b.sound_control->bgm_state_13c==1&&s->scenario_exit.call==room_r603_exit);
 gh_at_native_unit jump,gate;C(!gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&jump)&&jump.bytes&&!(jump.bytes[0x34]&1)&&!gh_scene_at_find_id_002c3118(&s->scene_at,1,&gate)&&gate.bytes&&u32(gate.bytes+0x3c)==0x4a0);
 gh_scene_at_task_request offer={gate,4,0,0x2c2138,0,2};gh_game_action_buttons_reset_001f72c0(&s->action_buttons);C(!gh_game_services_r603_action_offer(s,&offer,&pc));uint8_t copied[0x9c];memcpy(copied,gate.bytes,sizeof copied);offer.unit.bytes=copied;C(gh_game_services_r603_action_offer(s,&offer,&pc)==GH_AT_UNSUPPORTED);
 C(!gh_tasks_run_matching_002d52a0(&s->scenario).status);fprintf(stderr,"R603 task flags%X frontier%X battle%u item%u count%zu\n",flags,s->r603_frontier,s->r603_battle_phase,s->r603_item.stage,s->om_factory.count);
 if(!flags){C(s->r603_frontier&&!s->r603_battle_phase&&!(u32(s->room_state.active+4)&0xc0000000u)&&!s->checkpoint.captured);}
 else{
  C(!s->r603_frontier&&s->r603_battle_phase==5&&!s->r603_work.pointer&&u32(s->room_state.active+4)==0xc0000000u&&s->r603_item.stage==6&&s->om_factory.count==11&&s->b.sound_control->bgm_state_13c==0);
  slide_audio_flush(&audio);C(slide_pcm_count==1&&slide_pcm_frames&&slide_pcm_hash);
  for(unsigned i=0;i<5;i++){const gh_at_native_unit u=s->r603_messages[i];C(u.bytes&&u.size==0x9c&&u.bytes[0x35]==4&&u.bytes[0x39]==1&&(u.bytes[0x34]&1)&&u32(u.bytes+0x5e)%65536==0x1002+i);}
  const gh_game_mt mt=init->random;const size_t used=gh_heap_used(heap);for(unsigned i=0;i<100;i++)C(!room_r603_init(s,&pc)&&!room_r603_move(s,&pc)&&!room_r603_exit(s,&pc)&&!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!s->r603_frontier&&gh_heap_used(heap)==used&&!memcmp(&mt,&init->random,sizeof mt));
  C(gh_game_services_stage2_action_offer(s,&(gh_scene_at_task_request){jump,jump.bytes[0x39],jump.bytes[0x3a],0x2c2078,0,2},&pc)==GH_AT_UNSUPPORTED);
  gh_bundle_entry jmp;C(!gh_bundle_find(&room,"JMP",0,&jmp));gh_game_loop loop={0};gh_game_door_bindings db={.work=&work,.loop=&loop,.scenario={s->scenario_scalar,sizeof s->scenario_scalar,&s->scenario},.prepare=&s->prepare,.player=&s->title_player};gh_game_door door={0};C(!gh_game_door_from_elf(&door,elf,elf_size));C(gh_game_door_request_jump_002004c8(&door,&db,&jmp,1,0,0,0)==GH_DOOR_UNSUPPORTED&&door.frontier==0x2aecd0&&door.target_room==0x601&&door.point==0);
  room_r603_gate(s,0x4a0);C(s->r603_frontier==0x4e0&&!u32(save+0x6c)&&(gate.bytes[0x34]&1));C(gh_game_services_task_status(s,&pc)==GH_SCENE_STEP_UNSUPPORTED&&pc==0x4e0&&gh_game_services_frontier_module(s)&&!strcmp(gh_game_services_frontier_module(s),"r603.rel"));
 }
 C(!gh_enemy_ems_release_native(&s->enemies,&pc));for(unsigned i=0;i<16;i++)C(!gh_task_threads_cancel(s->scenario_threads,(int32_t)i));C(!gh_task_threads_destroy(s->scenario_threads));s->scenario_threads=NULL;
 C(!gh_actor_attached_sound_abort(&s->om_sound)&&!gh_scene_at_quit_002c1270(&s->scene_at,&pc)&&!gh_effect_create_begin_native_shutdown(effects)&&!gh_om_factory_release(&s->om_factory));C(!release_stage2_room_init(s)&&!s->r603_work.pointer&&!s->r603_stage);C(!release_stage2_room_init(s));
 C(!gh_game_cockpit_destroy(s->cockpit));gh_id_runtime_destroy(runtime);free(id);free(usa);C(!gh_se_voice_active_nodes(voices));gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);
 C(!gh_room_module_release(&s->module)&&!gh_scene_meshes_release_prefix(&s->meshes)&&!gh_scene_dynamic_release(&dynamic)&&!gh_collision_scroll_mutation_release(&s->r100.collision)&&!gh_scene_actors_reset_0012e800(&s->scene_tables));
 C(!gh_game_title_player_release(&s->title_player)&&!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&s->pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));gh_stage_textures_destroy(textures);free(light);C(hash(raw,rn)==rh);free(init);for(unsigned i=0;i<3;i++)free(files[i]);free(raw);free(save);free(stage);gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emitters);free(core);free(s);
 printf("PASS R603 flags%08X ten realOMS (426 independently owned)/fullREL/SCP/SCA/HUD/Init/retry/real5deadEMS StartAction/keyitem+PCM+5messages/100room/JMP1R601/strictUpCut/heap0\n",flags);
}
int main(int argc,char**argv){C(argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t n=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(n);C(elf&&!gh_disc_read_boot_elf(d,0,elf,n));check(d,elf,n,0);check(d,elf,n,0x80000000u);check(d,elf,n,0xc0000000u);free(elf);gh_disc_close(d);return 0;}
