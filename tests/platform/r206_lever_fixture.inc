#pragma clang diagnostic push
#pragma clang diagnostic error "-Wshadow"
#include "game_action_button_step.h"
static float r206_lever_float(const void*p){float v;memcpy(&v,p,4);return v;}
static float r206_lever_add(float a,float b){volatile float v=a+b;return v;}
typedef struct {gh_game_services*s;const gh_bundle*room;gh_sound_scene_status result;int done;} r206_lever_audio;
static void r206_lever_load_audio(void*p,int32_t arg){r206_lever_audio*c=p;C(!arg);c->result=gh_sound_scene_initialize_002cabe8(c->s->b.sound_scene,c->room,c->s->b.work,c->s->b.assets->dvd,c->s->b.assets->heap,c->s->scenario_threads);c->done=1;}
static uint64_t r206_lever_hash(const void*data,size_t bytes){const uint8_t*p=data;uint64_t v=UINT64_C(14695981039346656037);for(size_t i=0;i<bytes;i++){v^=p[i];v*=UINT64_C(1099511628211);}return v;}
static gh_object_step_status r206_lever_try_tick(gh_game_services*s,gh_om_object*o,uint32_t entry,uint32_t*pc)
{
 unsigned i;for(i=0;i<s->om_factory.count;i++)if(s->om_factory.objects+i==o)break;C(i<s->om_frames_capacity);
 gh_om_frame_state*f=s->om_frames+i;
 const gh_object_opacity_environment opacity={s->b.init,enemy_scene_camera(s),&s->title_player.view,1};
 const gh_om_frame_runtime runtime=room_om_runtime(s);C(!gh_om_frame_bind_environment(f,&opacity)&&!gh_om_frame_bind_runtime(f,&runtime));
 if(f->complete)C(!gh_om_frame_next_call(f));
 const gh_object_move_request q={.handle=o->handle,.original_entry=entry,.actor=o->view};
 return gh_om_frame_move(f,&s->om_factory,&q,s->b.work,GH_STATIC_BINARY32_REFERENCE,pc);
}
static void r206_lever_tick(gh_game_services*s,gh_om_object*o,uint32_t entry)
{
 uint32_t pc=0;gh_object_step_status e=r206_lever_try_tick(s,o,entry,&pc);if(e)fprintf(stderr,"LEVER Move%x state%x e%d pc%X\n",entry,u32(o->view.bytes+0x2f4),e,pc);C(!e);
}
static void check_r206_lever_hot(gh_disc*disc,gh_game_services*s,gh_om_object*lever,gh_om_object*door,
 const gh_bundle*room,gh_heap*heap,gh_audio_registry*registry,const void*elf,size_t elf_size)
{
 uint32_t pc=0;const gh_game_mt saved=s->b.init->random;float rate=1;float*old_rate=s->b.rate;s->b.rate=&rate;s->b.work->canonical_rate574=1;
 C(!s->b.init->enemy_top&&!gh_game_enemy_reset_00290230(s->b.init)&&!gh_game_camera_restore_00138d40(s->b.init));
 s->b.boot_elf=elf;s->b.boot_elf_bytes=elf_size;
 int made=0;C(!gh_game_player_construct_00312f00(&s->title_player,&s->pools,s->b.work,&made)&&made);int16_t hp=100;memcpy(s->title_player.view.bytes+0x54a,&hp,2);s->player_weapon=(gh_event_weapon_slot){.known=1};
 C(!s->om_frames);s->om_frames=calloc(s->om_factory.capacity,sizeof(*s->om_frames));C(s->om_frames);s->om_frames_capacity=s->om_factory.capacity;
 s->objects=s->om_factory.bindings.objects;s->room_objects=s->om_factory.bindings.room_objects;
 gh_sound_control sound={0};C(!gh_audio_startup_load(registry,disc)&&!gh_sound_control_from_startup(&sound,disc,registry));s->b.sound_control=&sound;s->b.audio_registry=registry;
 gh_sound_scene audio={0};C(!gh_sound_scene_from_startup(&audio,&sound,registry));s->b.sound_scene=&audio;
 gh_dvd_jobs*dvd=s->module.input.dvd;s->b.assets->dvd=dvd;r206_lever_audio audio_load={.s=s,.room=room};int32_t slot;
 C(!gh_task_threads_start(s->scenario_threads,1,r206_lever_load_audio,&audio_load,0,&slot));
 for(unsigned t=0;!audio_load.done&&t<64;t++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!gh_dvd_pump(dvd));C(audio_load.done&&!audio_load.result&&!r206_running(s));
 {uint8_t descriptor[48]={0};C(!gh_audio_get_program(registry,2,0x85,0,descriptor)&&u32(descriptor)==0x00850002u&&(descriptor[4]|(unsigned)descriptor[5]<<8)==10);}
 size_t core_size=0;uint8_t*core=r206_load(disc,"etc/core.dat",&core_size);C(!gh_game_effects_initialize_00305a68(&s->effects,s->scene_buffer_a,0x100180,s->scene_buffer_b,0x26060,core,core_size,room));
 gh_display_state display={0};gh_camera_follow follow={0};C(!gh_display_state_from_elf(&display,elf,elf_size)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff)&&!gh_game_camera_construct_pl_00139bc8(&s->camera,&s->b.init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 C(!gh_game_camera_bind_default_00139db8(&follow,&s->camera,s->b.init,&s->title_player.view,s->b.work,elf,elf_size,&pc));s->b.camera_follow=&follow;s->b.display=&display;
 const gh_camera_projection_display projection={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
 size_t language_size=0;uint8_t*language=r206_load(disc,"etc/core_usa.bin",&language_size);gh_bundle language_bundle={0};gh_bundle_entry idd={0};gh_id_state*ids=calloc(1,sizeof(*ids));gh_id_runtime*id_runtime=NULL;gh_game_cockpit*cockpit=NULL;uint8_t save_bytes[GH_CORE_SAVE_BYTES]={0};gh_core_save_view save={save_bytes,sizeof(save_bytes)};
 C(ids&&!gh_bundle_open(language,language_size,&language_bundle)&&!gh_id_find_language_data(&language_bundle,&idd)&&!gh_id_system_init_002acc70(ids,&idd)&&!gh_id_runtime_create(ids,1,&id_runtime)&&!gh_id_runtime_set_path_policy(id_runtime,GH_ID_PATH_REFERENCE_NEAREST)&&!gh_core_save_system_init(save)&&!gh_game_cockpit_create(id_runtime,ids,&s->b.init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save));
 gh_game_action_buttons_reset_001f72c0(&s->action_buttons);s->b.init->random=saved; /* isolate cockpit construction */
 const float far[3]={500,0,500};memcpy(s->title_player.view.alias_f0,far,12);r206_lever_tick(s,lever,0x1a4528);
 float near[3];memcpy(near,lever->view.bytes+0x780,12);near[2]-=1;memcpy(s->title_player.view.alias_f0,near,12);w32(s->title_player.view.bytes+0x104,0);
 r206_lever_tick(s,lever,0x1a4528);C(!lever->view.bytes[0x761]&&!lever->view.bytes[0x760]);
 gh_action_step_bindings action={.buttons=&s->action_buttons,.work=s->b.work,.cockpit=cockpit,.current_player=&s->title_player.view,.init=s->b.init,.auxiliary_binding_known=1,.callback=gh_game_services_om34f_action,.context=s};
 w32((uint8_t*)s->b.work+0x1a0,8);w32((uint8_t*)s->b.work+0x1a4,0);gh_action_button_frame low={0};C(!gh_action_button_frame_begin(&low)&&!gh_action_button_step_001f7360(&low,&action)&&low.complete&&!lever->view.bytes[0x760]);
 r206_lever_tick(s,lever,0x1a4528);w32((uint8_t*)s->b.work+0x1a4,8);gh_action_button_frame button={0};C(!gh_action_button_frame_begin(&button));
 /* Withdraw the genuine sound-control dependency; the same button/soft
  * invocation must resume without incrementing its depth twice. */
 s->b.sound_control=NULL;gh_action_step_status pressed=gh_action_button_step_001f7360(&button,&action);
 fprintf(stderr,"LEVER button status%d pc%X depth%u state%X\n",pressed,button.frontier,s->scenario_scalar[0xe8],u32(lever->view.bytes+0x2f4));
 C(pressed&&button.stage==3&&lever->view.bytes[0x760]&&!lever->view.bytes[0x2f4]&&s->scenario_scalar[0xe8]==1);
 C(gh_action_button_step_001f7360(&button,&action)==pressed&&s->scenario_scalar[0xe8]==1);s->b.sound_control=&sound;
 C(!gh_action_button_step_001f7360(&button,&action)&&button.complete&&lever->view.bytes[0x2f4]==1&&s->scenario_scalar[0xe8]==1&&s->b.init->camera.mode==0x80&&gh_game_services_active_fixed_camera(s));
 C(gh_game_services_om34f_action(s,0x1a4b90,&button,&pc)==GH_ACTION_STEP_UNSUPPORTED);
 unsigned frames=0,withheld=0;for(;lever->view.bytes[0x2f4]&&frames<80;frames++){
  int16_t timer;memcpy(&timer,lever->view.bytes+0x79c,2);
  if(!withheld&&lever->view.bytes[0x2f5]==1&&timer<0){
   gh_se_voice_engine*real=s->b.voices;s->b.voices=NULL;C(r206_lever_try_tick(s,lever,0x1a4528,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x2cb8a0);
   const uint64_t stopped=r206_lever_hash(lever->view.bytes,lever->view.size);const gh_game_mt blocked=s->b.init->random;
   for(unsigned retry=0;retry<3;retry++)C(r206_lever_try_tick(s,lever,0x1a4528,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x2cb8a0&&stopped==r206_lever_hash(lever->view.bytes,lever->view.size)&&!memcmp(&blocked,&s->b.init->random,sizeof(blocked)));
   s->b.voices=real;withheld=1;
  }
  r206_lever_tick(s,lever,0x1a4528);
  if(gh_game_services_active_fixed_camera(s))C(!gh_game_fixed_camera_step_00138fc8(&s->fixed_camera,&s->camera,s->b.init,&s->acd,&s->title_player.view,s->b.work,&projection,&pc));
 }
 fprintf(stderr,"LEVER finish frames%u state%X opened%u depth%u mode%d rng%u\n",frames,u32(lever->view.bytes+0x2f4),lever->view.bytes[0x761],s->scenario_scalar[0xe8],s->b.init->camera.mode,s->b.init->random.index);
 C(withheld&&frames<80&&lever->view.bytes[0x761]==1&&!s->scenario_scalar[0xe8]&&!s->lever_event_handle&&s->b.init->camera.mode==1&&s->b.init->active_camera==&s->b.init->camera&&!(u32((uint8_t*)s->b.work+0x5d8)&0x2010000u));
 gh_game_mt oracle=saved;for(unsigned i=0;i<26;i++){uint32_t value;C(!gh_game_mt_next_0030f348(&oracle,&value));}C(!memcmp(&oracle,&s->b.init->random,sizeof(oracle)));
 const float original_y=r206_lever_float(door->view.alias_f0+4);r206_lever_tick(s,lever,0x1a4528);C(door->view.bytes[0x2f4]==1);
 unsigned travel=0;for(;door->view.bytes[0x2f4]&&travel<40;travel++){
  r206_lever_tick(s,door,0x1b0c78);
  if(travel<30)C(door->view.bytes[0x774]==0&&door->view.bytes[0x775]==1&&r206_lever_float(door->view.alias_f0+4)>=original_y&&r206_lever_float(door->view.alias_f0+4)<=r206_lever_add(original_y,2.5f));
 }
 fprintf(stderr,"LEVER door frames%u y%.9g delta%.9g\n",travel,r206_lever_float(door->view.alias_f0+4),r206_lever_float(door->view.alias_f0+4)-original_y);
 C(travel==31&&door->view.bytes[0x774]==1&&!door->view.bytes[0x775]&&r206_lever_float(door->view.alias_f0+4)==r206_lever_add(original_y,2.5f)&&!memcmp(&oracle,&s->b.init->random,sizeof(oracle)));
 /* The reverse lever uses its real second button and the same native soft
  * camera. Ordinary close now executes original1BD910/1C6B68 and its bounce. */
 r206_lever_tick(s,lever,0x1a4528);w32((uint8_t*)s->b.work+0x1a4,8);gh_action_button_frame closing={0};C(!gh_action_button_frame_begin(&closing)&&!gh_action_button_step_001f7360(&closing,&action)&&closing.complete&&lever->view.bytes[0x2f4]==2);
 unsigned reverse=0;for(;lever->view.bytes[0x2f4]&&reverse<80;reverse++){r206_lever_tick(s,lever,0x1a4528);if(gh_game_services_active_fixed_camera(s))C(!gh_game_fixed_camera_step_00138fc8(&s->fixed_camera,&s->camera,s->b.init,&s->acd,&s->title_player.view,s->b.work,&projection,&pc));}
 C(reverse==frames&&!lever->view.bytes[0x761]&&!s->scenario_scalar[0xe8]&&!s->lever_event_handle&&s->b.init->camera.mode==1);
 for(unsigned i=0;i<26;i++){uint32_t value;C(!gh_game_mt_next_0030f348(&oracle,&value));}C(!memcmp(&oracle,&s->b.init->random,sizeof(oracle)));
 r206_lever_tick(s, lever, 0x1a4528);
 C(door->view.bytes[0x2f4] == 2);
 /* Keep a real rejection at the original ballistic initializer: byte1
  * selects an unsupported Sub mode. Retrying cannot move the door or draw MT. */
 C(!door->view.bytes[0x611]);
 door->view.bytes[0x611] = 1;
 C(r206_lever_try_tick(s, door, 0x1b0c78, &pc) == GH_OBJSTEP_UNSUPPORTED && pc == 0x1c6b68);
 const uint64_t blocked_door = r206_lever_hash(door->view.bytes, door->view.size);
 for (unsigned retry = 0; retry < 2; retry++)
   C(r206_lever_try_tick(s, door, 0x1b0c78, &pc) == GH_OBJSTEP_UNSUPPORTED && pc == 0x1c6b68 &&
     blocked_door == r206_lever_hash(door->view.bytes, door->view.size) &&
     !memcmp(&oracle, &s->b.init->random, sizeof(oracle)));
 door->view.bytes[0x611] = 0;
 const float close_start = r206_lever_float(door->view.alias_f0 + 4);
 const float close_floor = r206_lever_add(close_start, -r206_lever_float(door->view.bytes + 0x770));
 unsigned close_frames = 0, saw_bounce = 0;
 float previous_y = close_start;
 for (; door->view.bytes[0x2f4] && close_frames < 64; close_frames++) {
   r206_lever_tick(s, door, 0x1b0c78);
   const float current_y = r206_lever_float(door->view.alias_f0 + 4);
   C(current_y >= close_floor && current_y <= close_start &&
     !memcmp(&oracle, &s->b.init->random, sizeof(oracle)));
   if (current_y > previous_y)
     saw_bounce = 1;
   previous_y = current_y;
   if (door->view.bytes[0x2f4])
     C(door->view.bytes[0x774] == 1 && door->view.bytes[0x775] == 1 && door->view.bytes[0x612] == 2 &&
       door->view.bytes[0x613] == 0x10);
 }
 /* Zero initial velocity, fall floatbitsBCA3D70A, bounce3E4CCCCD:
  * at unit rate the authored2.5-unit fall lands/bounces, then settles in22 ticks. */
 C(close_frames == 22 && saw_bounce && !u32(door->view.bytes + 0x2f4) && !door->view.bytes[0x774] &&
   !door->view.bytes[0x775] && door->view.bytes[0x610] == 3 &&
   r206_lever_float(door->view.alias_f0 + 4) == close_floor && close_floor == original_y &&
   !memcmp(&oracle, &s->b.init->random, sizeof(oracle)));
 C(!gh_game_cockpit_destroy(cockpit)&&!ids->pool_used&&!gh_id_runtime_destroy(id_runtime));free(ids);free(language);
 C(!gh_effect_create_begin_native_shutdown(&s->effects));free(core);
 C(!gh_game_title_player_release(&s->title_player));free(s->om_frames);s->om_frames=NULL;s->om_frames_capacity=0;s->b.sound_control=NULL;s->b.sound_scene=NULL;s->b.audio_registry=NULL;s->b.camera_follow=NULL;s->b.display=NULL;s->b.rate=old_rate;s->b.init->random=saved;
 (void)heap;
 puts(
     "PASS R206 actual lever/door button-highword native soft/manual-camera/bothleverturns26+26MT/stable85retry/cameraHandoff/31default-open/22ballistic-close+bounce Moves; invalidSub1C6B68 stable rejection");
}
#pragma clang diagnostic pop
