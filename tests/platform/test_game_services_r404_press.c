#include "../../src/platform/game_services.c"
#include "disc.h"
#include "game_stage.h"
#include "game_math_globals.h"
#include "game_esp_create.h"
#include "game_effects_frame.h"
#define C(x) do{if(!(x)){fprintf(stderr,"R404press line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint64_t hash(const void*v,size_t n){const uint8_t*p=v;uint64_t h=UINT64_C(14695981039346656037);while(n--)h=(h^*p++)*UINT64_C(1099511628211);return h;}
typedef struct{gh_game_services*s;int done;gh_room_module_status e;}loader;
static void module_load(void*p,int32_t arg){loader*c=p;C(!arg);c->e=gh_room_module_load_002be708(&c->s->module,0x404);c->done=1;}
static unsigned running(gh_game_services*s){unsigned n=0;for(unsigned i=0;i<16;i++)n+=!!s->scenario_records[i].running;return n;}
/* Optional real PCM transport is supplied by the independent voice fixture.
 * With no provider, original B5 remains a failure; no empty voice succeeds. */
static gh_motion_sound_consumer r404_press_real_sound;
static void *r404_press_real_context;
static void (*r404_press_voice_open_hook)(gh_disc *,gh_boot_work *,gh_game_mt *,const gh_bundle *,gh_game_scene_tables *,gh_heap *);
static void (*r404_press_voice_flush_hook)(void);
static void (*r404_press_voice_close_hook)(void);
#include "../core/r404_31f_voice_transport.inc"
typedef struct {unsigned requests,programs[3],effects,children,paused;int allow_real;gh_effect_create_bindings fx;
 unsigned child_slot[2];uint32_t child_serial[2];gh_esp_create_bindings child_bindings;gh_effects_frame_globals globals;} r404_press_sound_context;
static gh_actor_motion_status r404_press_sound(void *context,const gh_motion_sound_request *q,uint32_t *handle,uint32_t *pc)
{
 r404_press_sound_context *probe=context;probe->requests++;probe->programs[q->program-0xb5]++;
 C(gh_om31f_direct_sound_request(q->model,q)&&q->bank==2&&q->program>=0xb5&&q->program<=0xb7);
 gh_motion_sound_request copy=*q;C(!gh_om31f_direct_sound_request(q->model,&copy));
 if(!probe->allow_real||!r404_press_real_sound){*pc=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;}
 if(q->program!=0xb5){const unsigned bit=1u<<(q->program-0xb5);if(!(probe->paused&bit)){probe->paused|=bit;*pc=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;}}
 return r404_press_real_sound(r404_press_real_context,q,handle,pc);
}
static gh_object_step_status r404_press_create(void *context,gh_effect_create_call *call,const gh_actor_model *model,uint32_t *pc)
{
 r404_press_sound_context *p=context;gh_effect_create_bindings b=p->fx;b.model=model;
 C(gh_om31f_cycle_effect_request(model,call));gh_effect_create_call copy=*call;C(!gh_om31f_cycle_effect_request(model,&copy));
 uint32_t previous[256]={0};for(unsigned i=0;i<256;i++){gh_effect_emitter_view v;if(!gh_effect_create_emitter_at(b.storage.effects,i,&v))previous[i]=v.serial;}
 if(!p->effects){gh_effect_view est;C(!gh_effect_est_at_00306030(b.storage.effects,0x177,1,&est)&&u32(est.bytes+4)==2);
  uint8_t *field=(uint8_t*)est.bytes+16+0x144;const uint8_t old=*field;*field^=1;const gh_game_mt mt=*b.random;
  for(unsigned retry=0;retry<2;retry++)C(gh_game_effect_create_00306528(call,&b)==GH_EFFECT_UNSUPPORTED&&call->frontier==0x3066d0&&!memcmp(&mt,b.random,sizeof(mt)));
  *field=old;
 }
 gh_effect_status e=gh_game_effect_create_00306528(call,&b);if(e){*pc=call->frontier;return GH_OBJSTEP_UNSUPPORTED;}
 C(call->complete&&call->count==2);unsigned found=0;
 for(unsigned i=0;i<256;i++){gh_effect_emitter_view v;if(!gh_effect_create_emitter_at(b.storage.effects,i,&v)&&v.serial!=previous[i]){
  C(found<2&&gh_effect_registered_object_emitter_is_bound(b.storage.effects,&v)&&u32(v.payload+0x18c)==0x10177);
  p->child_slot[found]=i;p->child_serial[found++]=v.serial;
 }}C(found==2);p->effects++;return GH_OBJSTEP_OK;
}
static void r404_press_children(r404_press_sound_context *p)
{
 for(unsigned i=0;i<2;i++){gh_esp_create_call c={0};C(!gh_esp_create_begin_00300e30(&c,p->child_slot[i],p->child_serial[i]));
  gh_effect_status e=gh_game_esp_create_00300e30(&c,&p->child_bindings);if(e)fprintf(stderr,"child%u e%d pc%X stage%u\n",i,e,c.frontier,c.stage);
  C(!e&&c.complete&&c.allocated);gh_effect_esp_view view;C(!gh_effect_create_esp_at(p->fx.storage.effects,c.slot,&view)&&view.initialized&&gh_effect_registered_object_esp_is_bound(p->fx.storage.effects,&view));
  C(view.type==(i?0x18:0x1a));if(!i)C(c.detach.complete&&c.stage==17);else C(u32(view.payload+0x2b8)==0x461c4000u);
  const gh_game_mt mt=*p->fx.random;const size_t serial=c.serial;C(!gh_game_esp_create_00300e30(&c,&p->child_bindings)&&c.serial==serial&&!memcmp(&mt,p->fx.random,sizeof(mt)));p->children++;
  gh_esp_update_call update={0};const gh_esp_update_bindings ub={.storage=p->child_bindings.storage,.work=p->child_bindings.work,
   .globals=p->child_bindings.globals,.atan_coeff=p->child_bindings.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,
   .random=p->child_bindings.random,.camera=p->child_bindings.camera,.active_camera=p->child_bindings.active_camera};
  gh_effect_emitter_view emitter;C(!gh_effect_create_emitter_at(p->fx.storage.effects,p->child_slot[i],&emitter));
  gh_om_object *owner=(gh_om_object*)gh_om31f_registered_owner(emitter.model,NULL);C(owner);const uint64_t generation=owner->resource.source.generation;
  owner->resource.source.generation++;
  C(!gh_effect_registered_object_emitter_is_bound(p->fx.storage.effects,&emitter)&&!gh_effect_registered_object_esp_is_bound(p->fx.storage.effects,&view));
  C(gh_game_esp_update_002fbed0(&update,&ub,c.slot,c.serial)==GH_EFFECT_UNSUPPORTED&&update.frontier==0x2fbed0&&!u32(view.payload+0x228)&&!memcmp(&mt,p->fx.random,sizeof(mt)));
  owner->resource.source.generation=generation;
  unsigned moves=0;do{
   if(moves)update=(gh_esp_update_call){0};e=gh_game_esp_update_002fbed0(&update,&ub,c.slot,c.serial);if(e)fprintf(stderr,"childMove%u e%d pc%X stage%u\n",i,e,update.frontier,update.stage);
   C(!e&&update.complete&&!memcmp(&mt,p->fx.random,sizeof(mt)));moves++;
  }while(!update.retired&&moves<32);
  C(update.retired&&moves==(i?1u:26u));
 }
}
static void check_r404_press_prefix(gh_game_services *s,gh_disc *disc,gh_boot_work *work,
 gh_game_init_state *init,gh_game_collision_solids *solids,const gh_bundle *room,gh_heap *heap)
{
 uint32_t pc=0;uint8_t *player_bytes=calloc(1,GH_TITLE_PLAYER_BYTES);C(player_bytes);
 C(!gh_title_player_construct_00107e40(player_bytes,GH_TITLE_PLAYER_BYTES,&s->title_player.view));
 /* Same actual R404 entry pose observed at qa7381, no action/state spoof. */
 const float position[]={20,8,-24,1};memcpy(s->title_player.view.alias_f0,position,16);
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=&init->camera;
 const float identity[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};memcpy(camera.fields,identity,64);
 work->canonical_rate574=1;gh_om_initializer_bindings *binding=(gh_om_initializer_bindings *)s->om_factory.bindings.initializer;binding->player=&s->title_player.view;
 const gh_object_opacity_environment environment={init,&camera,&s->title_player.view,1};r404_press_sound_context sound={.fx=*binding->effects};
 C(!gh_effects_frame_globals_from_elf(&sound.globals,s->b.boot_elf,s->b.boot_elf_bytes));
 sound.child_bindings=(gh_esp_create_bindings){.storage=sound.fx.storage,.random=&init->random,.work=work,.policy=GH_STATIC_BINARY32_REFERENCE,
  .globals=&sound.globals,.actors=&s->scene_tables,.atan_coeff=sound.fx.atan_coeff,.camera=&camera,.active_camera=&init->camera};
 const gh_om_frame_runtime runtime={.init=init,.canonical_rate=&work->canonical_rate574,.solids=solids,.context=&sound,.break_sound=r404_press_sound,.create_effect=r404_press_create,.scene_tables=&s->scene_tables};
 if(r404_press_voice_open_hook)r404_press_voice_open_hook(disc,work,&init->random,room,&s->scene_tables,heap);
 unsigned impacts=0;gh_game_mt expected=init->random;
 for(unsigned index=0;index<5;index++){
  gh_om_object *o=s->om_factory.objects+16+index;gh_om31f_state *state=(gh_om31f_state *)o->initialization;
  gh_om_frame_state frame={0};C(!gh_om_frame_bind_runtime(&frame,&runtime)&&!gh_om_frame_bind_environment(&frame,&environment));
  const gh_object_move_request q={.handle=o->handle,.actor=o->view,.original_entry=0x194480};
  if(index<2){const unsigned requests=sound.requests;sound.allow_real=0;
   gh_object_step_status first_e=gh_om_frame_move(&frame,&s->om_factory,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc);
   C(first_e==GH_OBJSTEP_UNSUPPORTED&&pc==0x2cba48&&!frame.complete&&state->direct_sound_active&&gh_om31f_direct_sound_request(&state->common.model,&state->direct_sound)&&u32(o->view.bytes+0x2f4)==1&&!u32(o->view.bytes+0xb20));
   const size_t used=gh_heap_used(heap);const uint8_t*request=(const uint8_t*)&state->direct_sound;
   C(gh_om_frame_move(&frame,&s->om_factory,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x2cba48&&gh_heap_used(heap)==used&&request==(const uint8_t*)&state->direct_sound&&sound.requests==requests+2&&!memcmp(&expected,&init->random,sizeof(expected)));
   if(!r404_press_real_sound)continue;
   sound.allow_real=1;
  }
  unsigned jitter=0,calls=0,cycles=0;float home_y=0;int stopped=0;
  unsigned prior_effects=sound.effects,prior_b6=sound.programs[1],prior_b7=sound.programs[2];
  for(unsigned tick=0;tick<600;tick++){
   const uint32_t before=u32(o->view.bytes+0x2f4);const uint16_t before_timer=(uint16_t)(o->view.bytes[0xaf0]|(unsigned)o->view.bytes[0xaf1]<<8);uint32_t draw=0;
   const int warm=(before&0xffffu)==0x201&&((before>>16)&255u)<=1;
   if(warm){C(!gh_game_mt_next_0030f348(&expected,&draw));jitter++;}
   const int serial_failure=index==2&&cycles==0&&(before&0xffffffu)==0x010201u&&!before_timer;
   const int heat_failure=index==3&&cycles==0&&(before&0xffffffu)==0x000201u;
   if(serial_failure)state->attack.serial++;
   if(heat_failure)init->heat[0x10]=1;
   const unsigned created=sound.effects;
   gh_object_step_status e=gh_om_frame_move(&frame,&s->om_factory,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc);calls++;
   if(sound.effects!=created){C(sound.effects==created+1);for(unsigned n=0;n<2;n++){uint32_t v;C(!gh_game_mt_next_0030f348(&expected,&v));}}
   if(serial_failure||heat_failure){const uint32_t stop=serial_failure?0x1fd718:0x1fdd38;C(e!=GH_OBJSTEP_OK&&pc==stop&&!frame.complete&&!memcmp(&expected,&init->random,sizeof(expected)));
    const size_t paused_heap=gh_heap_used(heap);C(gh_om_frame_move(&frame,&s->om_factory,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc)!=GH_OBJSTEP_OK&&pc==stop&&gh_heap_used(heap)==paused_heap&&!memcmp(&expected,&init->random,sizeof(expected)));
    if(serial_failure)state->attack.serial--;
    if(heat_failure)init->heat[0x10]=0;
    e=gh_om_frame_move(&frame,&s->om_factory,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc);
   }
   if(e&&r404_press_real_sound&&pc==0x2cba48&&state->direct_sound_active){
    C((state->direct_sound.program==0xb6||state->direct_sound.program==0xb7)&&!frame.complete&&state->cycle_effect.complete);
    const uint32_t phase=u32(o->view.bytes+0x2f4);const size_t paused_heap=gh_heap_used(heap);const unsigned effects=sound.effects;
    uint8_t sub[GH_OM_SUB_BYTES];memcpy(sub,o->view.bytes+0x990,sizeof(sub));const uint16_t timer=(uint16_t)(o->view.bytes[0xaf0]|(unsigned)o->view.bytes[0xaf1]<<8);
    sound.allow_real=0;C(gh_om_frame_move(&frame,&s->om_factory,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x2cba48&&!frame.complete&&sound.effects==effects&&u32(o->view.bytes+0x2f4)==phase&&gh_heap_used(heap)==paused_heap&&!memcmp(sub,o->view.bytes+0x990,sizeof(sub))&&!memcmp(&expected,&init->random,sizeof(expected))&&(uint16_t)(o->view.bytes[0xaf0]|(unsigned)o->view.bytes[0xaf1]<<8)==timer);
    sound.allow_real=1;e=gh_om_frame_move(&frame,&s->om_factory,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc);
    C(sound.effects==effects&&!memcmp(&expected,&init->random,sizeof(expected)));
    /* Requests include the two deliberate original-provider retries. */
    sound.programs[state->direct_sound.program-0xb5]-=2;
   }
   if(e){fprintf(stderr,"press%u tick%u status%d pc%x state%x phase%u special%u MT%d effects%u\n",index,tick,e,pc,u32(o->view.bytes+0x2f4),frame.phase,frame.special_phase,memcmp(&expected,&init->random,sizeof(expected)),sound.effects);
    C(!r404_press_real_sound&&e==GH_OBJSTEP_UNSUPPORTED&&pc==0x2cba48&&!frame.complete&&state->cycle_effect.complete&&state->cycle_effect.count==2&&state->direct_sound.program==0xb6);
    C(!memcmp(&expected,&init->random,sizeof(expected)));stopped=1;break;}
   C(frame.complete&&!memcmp(&expected,&init->random,sizeof(expected)));
   if(sound.effects!=created){r404_press_children(&sound);for(unsigned n=0;n<2;n++){uint32_t v;C(!gh_game_mt_next_0030f348(&expected,&v));}C(!memcmp(&expected,&init->random,sizeof(expected)));}
   if(r404_press_voice_flush_hook)r404_press_voice_flush_hook();
   if(warm){const gh_actor_part *part;C(!gh_actor_model_part_at(&state->common.model,2,&part));if(((before>>16)&255u)==0)memcpy(&home_y,o->view.bytes+0xb08,4);
    float expected_y=home_y;
    if(before_timer||((before>>16)&255u)==0){const uint32_t noise=gh_frame_jitter_bits_0031d020_word(draw);float value;memcpy(&value,&noise,4);volatile float term=value*.05f;volatile float y=home_y+term;expected_y=y;}
    C(!memcmp(part->alias_d0+4,&expected_y,4));
   }
   const uint32_t after=u32(o->view.bytes+0x2f4);
   if((before&0xffffffu)==0x050201u){cycles++;C(o->view.bytes[0xaf3]==0&&o->view.bytes[0x2f5]==(index<2?0:1)&&o->view.bytes[0x2f6]==0&&sound.effects==prior_effects+cycles&&sound.programs[1]==prior_b6+cycles&&sound.programs[2]==prior_b7+cycles);}
   C(!gh_om_frame_next_call(&frame));
   if(cycles==2){C(jitter==62&&after==((index<2)?1u:0x101u));break;}
  }
  C((r404_press_real_sound&&cycles==2)||(!r404_press_real_sound&&stopped&&jitter==31));
  C(!memcmp(&expected,&init->random,sizeof(expected)));impacts++;printf("actual press%u completecycles%u calls%u exactjitter%u / FX2MTpercycle / Sub0MT\n",index,cycles,calls,jitter);

 }
 C(impacts==(r404_press_real_sound?5u:3u));
 if(r404_press_voice_close_hook)r404_press_voice_close_hook();binding->player=NULL;free(player_bytes);s->title_player.view=(gh_title_player_view){0};
}

static void check(gh_disc*disc,const uint8_t*elf,size_t elf_size,uint32_t flags){
 gh_game_services*s=calloc(1,sizeof(*s));C(s);size_t rn;
 uint8_t*raw=load(disc,"st4/r404.dat",&rn);
 const uint64_t rh=hash(raw,rn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placements={0};int original;C(gh_om_scene_bind_001c3cb8(&placements,&oms,&original)==GH_PLACE_UNSUPPORTED&&placements.count==23);
 gh_game_prepare prepare={0};uint8_t state=0;C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x404,&state)&&!gh_room_state_select_002bebc8(&prepare,0x404,0,&s->room_state));
 gh_heap*heap;C(!gh_heap_create(48*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&s->pools,&room,heap));
 gh_boot_work work={.room=0x404};gh_game_assets assets={.work=&work,.heap=heap};s->b.work=&work;s->b.assets=&assets;s->b.boot_elf=elf;s->b.boot_elf_bytes=elf_size;
 gh_game_init_state*init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));s->b.init=init;
 w32(s->room_state.active+4,flags);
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
 const unsigned kinds[]={0x30a,0x33f,0x35f,0x31f,0x314};const char*paths[]={"om/om0a.dat","om/om3f.dat","om/om5f.dat","om/om1f.dat","om/om14.dat"};uint8_t*files[5];
 for(unsigned i=0;i<5;i++){size_t n;files[i]=load(disc,paths[i],&n);C(!gh_game_objects_add_pinned_001fece0(global,kinds[i],files[i],n,&added)&&added&&!gh_game_objects_set_file_extent(global,kinds[i],files[i],n));}
 size_t cn;uint8_t*core=load(disc,"etc/core.dat",&cn),*esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);gh_game_effects*effects=calloc(1,sizeof(*effects));C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,cn,&room));
 gh_effect_release_bindings storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=effects};
 gh_camera_envelope envelope={0};C(!gh_game_camera_envelope_from_elf(&envelope,elf,elf_size,&pc));gh_effect_create_bindings fx={.storage=storage,.work=&work,.random=&init->random,.atan_coeff=envelope.atan_coeff};
 gh_om_door_shared shared={0};C(!gh_om_door_shared_from_elf(&shared,elf,elf_size));
 uint32_t fog=0x123456;gh_om_initializer_bindings initializer={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=init,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size,.effects=&fx,.door_shared=&shared};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings fb={.pools=&s->pools,.work=&work,.room_state=&s->room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&initializer,.resources=&resources};C(!gh_om_factory_bind(&s->om_factory,&fb,23));
 for(unsigned i=0;i<23;i++){gh_om_placement_record row;C(!gh_om_scene_record_at(&placements,i,&row));gh_scene_placement_status e=gh_om_factory_create_record(&s->om_factory,&row,&original);if(e)fprintf(stderr,"factory row%u e%d pc%x\n",i,e,s->om_factory.frontier);C(!e&&original&&s->om_factory.count==i+1);}
 const gh_game_mt mt=init->random;
 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);assets.dvd=&dvd;s->module.input.dvd=&dvd;s->module.input.heap=heap;s->module.input.threads=s->scenario_threads;
 loader lc={s,0,0};int32_t slot;C(!gh_task_threads_start(s->scenario_threads,1,module_load,&lc,0,&slot));
 for(unsigned i=0;!lc.done&&i<8;i++){C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!gh_dvd_pump(&dvd));}C(lc.done&&!lc.e&&s->module.room==0x404&&s->module.init_offset==0x1a0&&s->module.move_offset==0xaf0&&!running(s));
 C(!gh_scene_at_initialize_units_002c0f90(&s->scene_at,&room,heap,0x404,1));
 const size_t before=gh_heap_used(heap);work.room=0x300;C(room_r404_init(s,&pc)==GH_SCENE_ARGUMENT&&gh_heap_used(heap)==before&&!s->r404_work.pointer);work.room=0x404;
 /* Door preflight cannot consume a stale actual OM14 resource generation. */
 gh_om_object*stale_door=s->om_factory.objects+21;const uint64_t door_before=hash(stale_door->view.bytes,stale_door->view.size);stale_door->resource.source.generation++;
 C(room_r404_init(s,&pc)==GH_SCENE_UNSUPPORTED&&pc==0x14fd98&&s->r404_init_stage==1&&!s->r404_door_cursor&&door_before==hash(stale_door->view.bytes,stale_door->view.size));
 const size_t door_pause=gh_heap_used(heap);C(room_r404_init(s,&pc)==GH_SCENE_UNSUPPORTED&&pc==0x14fd98&&s->r404_init_stage==1&&!s->r404_door_cursor&&gh_heap_used(heap)==door_pause);stale_door->resource.source.generation--;
 /* A stale real press resource may not be replaced by a forged model. */
 gh_om_object*first=s->om_factory.objects+16;first->resource.source.generation++;
 gh_scene_status paused=room_r404_init(s,&pc);C(paused==GH_SCENE_UNSUPPORTED&&pc==0x14fd98&&s->r404_init_stage==8&&s->r404_work.pointer);
 const size_t stop_heap=gh_heap_used(heap);C(room_r404_init(s,&pc)==GH_SCENE_UNSUPPORTED&&pc==0x14fd98&&s->r404_init_stage==8&&gh_heap_used(heap)==stop_heap);first->resource.source.generation--;
 const int rounding=fegetround();C(!fesetround(FE_DOWNWARD)&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
 gh_scene_status status=room_r404_init(s,&pc);if(status)fprintf(stderr,"Init flags%x status%d pc%x stage%u\n",flags,status,pc,s->r404_init_stage);C(!status&&!pc&&s->r404_init_stage==23&&fegetround()==FE_DOWNWARD&&fetestexcept(FE_DIVBYZERO));C(!fesetround(rounding));
 const size_t done_heap=gh_heap_used(heap);const uint8_t done_serial=serial;C(!room_r404_init(s,&pc)&&!room_r404_move(s,&pc)&&!pc&&gh_heap_used(heap)==done_heap&&serial==done_serial&&!memcmp(&mt,&init->random,sizeof(mt)));
 C(!u32(s->r404_work.pointer)&&!running(s));
 const uint32_t event_bits[]={0x80000000u,0x08000000u,0x40000000u,0x20000000u,0x10000000u};const uint32_t ids[]={3,4,5,6,7},entries[]={0xc88,0xaf8,0x11e0,0x1358,0x14d0};
 for(unsigned i=0;i<5;i++){gh_at_native_unit u;C(!gh_scene_at_find_id_002c3118(&s->scene_at,ids[i],&u)&&u.bytes);C(u32(u.bytes+0x3c)==((flags&event_bits[i])?0:entries[i]));if(!(flags&event_bits[i]))C(u.bytes[0x44]==0xff&&!u32(u.bytes+0x40));}
 const int all=(flags&0x70000000u)==0x70000000u;
 for(unsigned i=0;i<2;i++){gh_om_object*o=s->om_factory.objects+21+i;C((u32(o->view.bytes+0x620)&3)==((flags&0x80000000u)?3u:2u));}
 gh_om_object*event=s->om_factory.objects+15;C(event->source.type==0x35f&&event->view.bytes[0x774]==all&&!!(u32(event->view.bytes+0x250)&2)==all);
 for(unsigned i=0;i<5;i++){gh_om_object*o=s->om_factory.objects+16+i;C(u32((uint8_t*)s->r404_work.pointer+4+4*i)==o->handle&&u32(o->view.bytes+0x600)==(i>=2)&&u32(o->view.bytes+0x2f4)==(i>=2?0x101u:1u));
  const gh_actor_part*part;C(!gh_actor_model_part_at(&o->initialization->model,1,&part)&&(u32(part->bytes+0x154)&0x18)==(i<2?0x18u:0u));
  for(unsigned n=0;n<o->initialization->model.script.mesh_count;n++){const gh_actor_node_packets*node;C(!gh_actor_model_packet_at(&o->initialization->model,n,&node));if(!node->node[0x40c])C(!!(u32(node->node+0x380)&1)==(i>=2));}
  if(i<2){const uint32_t z=i?0xc13b3333u:0xbe99999au;C(u32(o->view.alias_f0+8)==z&&!memcmp(o->view.bytes+0xb10,o->view.alias_f0,12));const uint32_t range[]={0x4134cccdu,0x420e999au,i?0xc13b3333u:0xc099999au,i?0xc0e66666u:0xbe99999au};C(!memcmp(o->view.bytes+0xaf8,range,16));}
 }
 /* Each authored lamp name has real SCR descriptors and uses original bit2. */
 unsigned lamps=0;for(unsigned i=0;i<s->meshes.count;i++){const gh_scene_mesh_object*o;C(!gh_scene_meshes_object_at(&s->meshes,i,&o));const char*name=o->descriptor.mesh.name;for(unsigned n=0;n<3;n++)if(!strncmp(name,(const char*[]){"lamp0","lamp1","lamp2"}[n],8)){lamps++;if(!all)C(!!(u32((uint8_t*)o->allocation.pointer+0x250)&2)==!(flags&event_bits[n+2]));}}
 C(lamps==3&&!memcmp(&mt,&init->random,sizeof(mt))&&u32(s->room_state.active+4)==flags);
 check_r404_press_prefix(s,disc,&work,init,&solids,&room,heap);const gh_game_mt cleanup_mt=init->random;
 C(!gh_scene_at_quit_002c1270(&s->scene_at,&pc));
 C(!gh_task_threads_destroy(s->scenario_threads));s->scenario_threads=NULL;
 C(!gh_effect_create_begin_native_shutdown(effects)&&!gh_om_factory_release(&s->om_factory));
 C(!gh_heap_release(heap,s->r404_work));s->r404_work=(gh_r207_allocation){0};
 C(!gh_room_module_release(&s->module)&&!gh_scene_meshes_release_prefix(&s->meshes)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&s->scene_tables));
 C(!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&s->pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));gh_stage_textures_destroy(textures);free(light);
 C(hash(raw,rn)==rh&&!memcmp(&cleanup_mt,&init->random,sizeof(cleanup_mt)));free(init);for(unsigned i=0;i<5;i++)free(files[i]);free(raw);gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emitters);free(core);free(s);
 printf("PASS R404 press cycle flags%08x: real23OMS Init, B5 original-provider boundary,31jitter/press,linearSub zeroMT,late retries,177:1 real2rows / B6 B7 / two fullcycles,hostcleanup heap0\n",flags);
}
int main(int argc,char**argv){C(argc==3||(argc==4&&!strcmp(argv[3],"--no-voice")));
#ifdef GH_TEST_R404_PCM_TRANSPORT
 if(argc==3)r404_press_configure_real_voice();
#endif
gh_disc*d;C(!gh_disc_open(argv[1],&d));FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long n=ftell(f);C(n>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)n);C(elf&&fread(elf,1,(size_t)n,f)==(size_t)n);fclose(f);check(d,elf,(size_t)n,0);free(elf);gh_disc_close(d);return 0;}
