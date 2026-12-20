#include "game_message_step.h"
/* Actual R304 REL1788 gate, exercised after the complete existing EMS/OMS Init. */
typedef struct{gh_game_services*s;gh_bundle room;gh_sound_scene*sound;gh_dvd_jobs*dvd;int done;gh_sound_scene_status result;}r304_sound_load;
static void r304_exit_load_sound(void*p,int32_t argument){r304_sound_load*c=p;C(!argument);c->result=gh_sound_scene_initialize_002cabe8(c->sound,&c->room,c->s->b.work,c->dvd,c->s->b.assets->heap,c->s->scenario_threads);c->done=1;}
static void check_r304_exit(gh_game_services*s,gh_disc*disc,const gh_bundle*room,gh_core_save_view save,const gh_title_player_view*player,const uint8_t*elf,size_t elf_bytes){
 uint32_t pc=0;C(s->b.work->room==0x304&&s->r304_init_stage==8&&!r206_running(s));gh_at_native_unit jump;C(!gh_scene_at_get_jump_002c2ae0(&s->scene_at,1,&jump)&&jump.bytes&&u32(jump.bytes+0x3c)==0x1788);
 const gh_game_mt random=s->b.init->random;const uint32_t room_flags=u32(s->room_state.active+4);uint8_t old_save[GH_CORE_SAVE_BYTES];memcpy(old_save,save.bytes,sizeof(old_save));
 const gh_core_save_view oldsave=s->b.save;const gh_title_player_view oldplayer=s->title_player.view;const gh_event_weapon_slot oldweapon=s->player_weapon;
 s->b.save=save;s->title_player.view=*player;s->player_weapon=(gh_event_weapon_slot){.known=1};s->b.boot_elf=elf;s->b.boot_elf_bytes=elf_bytes;
 gh_audio_registry*registry=NULL;gh_sound_control sound={0};gh_sound_scene scene={0};C(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc)&&!gh_sound_control_from_startup(&sound,disc,registry)&&!gh_sound_scene_from_startup(&scene,&sound,registry));
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);gh_dvd_jobs*old_dvd=s->b.assets->dvd;s->b.assets->dvd=&dvd;
 r304_sound_load load={s,*room,&scene,&dvd,0,0};int32_t task;C(!gh_task_threads_start(s->scenario_threads,2,r304_exit_load_sound,&load,0,&task));
 for(unsigned n=0;!load.done&&n<16;n++){r206_visits(s,1);C(!gh_dvd_pump(&dvd));}C(load.done&&!load.result&&scene.ready&&!r206_running(s));
 gh_se_mix mix;gh_se_voice_engine*voices=NULL;max_align_t unused_device;C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(registry,(gh_audio_output*)&unused_device,&mix,&voices));
 s->b.audio_registry=registry;s->b.sound_control=&sound;s->b.sound_scene=&scene;s->b.voices=voices;
 gh_menu_state menu={0};C(!gh_scene_message_initialize_002aea18(&s->scene_ui,&menu,room,1)&&s->scene_ui.room_data.bytes);s->b.work->language=1;
 s->scenario_scalar[0x112]=s->scenario_scalar[0x113]=0xff;gh_game_action_buttons_reset_001f72c0(&s->action_buttons);
 const gh_scene_at_task_request request={.unit=jump,.group=4,.mode=0x20,.entry_address=0x2c2138,.argument_mode=2};
 for(unsigned bad=0;bad<6;bad++){gh_scene_at_task_request r=request;uint8_t copy[0x9c];memcpy(copy,jump.bytes,sizeof(copy));const uint8_t enabled=jump.bytes[0x34];const uint32_t callback=u32(jump.bytes+0x3c);
  if(!bad)r.unit.bytes=copy;if(bad==1)r.unit.handle++;if(bad==2)r.group++;if(bad==3)jump.bytes[0x34]&=0xfe;if(bad==4)w32(jump.bytes+0x3c,0x178c);if(bad==5)r.raw_argument=1;
  C(gh_game_services_stage2_action_offer(s,&r,&pc)==GH_AT_UNSUPPORTED&&!r206_running(s));jump.bytes[0x34]=enabled;w32(jump.bytes+0x3c,callback);
 }
 /* No-key and signed negative branches retain the callback and all keys. */
 for(unsigned pass=0;pass<3;pass++){
  const uint32_t keys=pass==0?0:pass==1?UINT32_MAX:3;w32(save.bytes+0x6c,keys);s->r304_task_frontier=0;
  C(!gh_game_services_stage2_action_offer(s,&request,&pc)&&!pc);gh_action_link link;const gh_action_prompt*prompt;C(!gh_action_button_first(&s->action_buttons,&link));while(link.kind==GH_ACTION_LINK_HEADER)C(!gh_action_button_next(&s->action_buttons,link,&link));C(!gh_action_button_prompt(&s->action_buttons,link,&prompt)&&prompt->callback_id10==0x2c2138&&prompt->callback_argument==jump.bytes&&prompt->kind==2);
  C(!gh_game_services_stage2_gate_action(s,0x2c2138,jump.bytes,&pc)&&!pc&&r206_running(s)==1);r206_visits(s,1);
  if(s->r304_task_frontier)fprintf(stderr,"R304 gate pass%u pc%x\n",pass,s->r304_task_frontier);
  C(!s->r304_task_frontier&&r206_running(s)==1&&s->scene_ui.active_head>=0&&u32(save.bytes+0x6c)==(pass==2?0:keys));
  const uint16_t message=pass==2?0x1001:0x1000;int active=0;const gh_scene_scenario_view scenario={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};C(!gh_scenario_message_active_002c4350(scenario,&s->scene_ui,&active,&pc)&&active&&(s->scenario_scalar[0xd8]|s->scenario_scalar[0xd9]<<8)==message&&u32(jump.bytes+0x3c)==0x1788);
  C(!gh_scene_message_delete_by_id_002aec40(&s->scene_ui,message,&pc));r206_visits(s,2);if(s->r304_task_frontier)fprintf(stderr,"R304 gate end pass%u pc%x\n",pass,s->r304_task_frontier);
  C(!s->r304_task_frontier&&!r206_running(s)&&!s->scenario_scalar[0xe8]&&!s->scenario_scalar[0xe9]&&u32(s->room_state.active+4)==room_flags&&!memcmp(&random,&s->b.init->random,sizeof(random)));
  C(u32(jump.bytes+0x3c)==(pass==2?0u:0x1788u));C(!gh_action_button_reset_entry_001f7228(&s->action_buttons,link.index,&pc));
 }
 uint32_t denied_handle=77;
 C(gh_se_voice_request_origin(voices,2,0x14,0,-1,0,0,&denied_handle)==GH_VOICE_UNSUPPORTED&&!denied_handle);
 C(gh_se_voice_request_origin(voices,2,0x14,-1,-1,4,0,&denied_handle)==GH_VOICE_UNSUPPORTED&&!denied_handle);
 C(gh_se_voice_request_origin(voices,2,0x14,-1,-1,0,1,&denied_handle)==GH_VOICE_UNSUPPORTED&&!denied_handle);
 C(gh_se_voice_request_origin(voices,0,0x14,-1,-1,0,0,&denied_handle)==GH_VOICE_UNSUPPORTED&&!denied_handle);
 gh_se_voice_info cue;const int16_t*pcm=NULL;size_t frames=0;C(!gh_se_voice_query(voices,1,&cue)&&cue.bank==2&&cue.program==0x14&&cue.pending&&!gh_se_voice_pcm_view(voices,1,&pcm,&frames)&&pcm&&frames);
 /* The unlocked second action uses the genuine JMP1 descriptor to R305. */
 gh_at_native_unit opened;C(!room_action_jump_unit(s,jump.bytes,&opened,&pc)&&opened.bytes==jump.bytes);gh_scene_at_task_request next=request;next.entry_address=0x2c2078;C(!gh_game_services_stage2_action_offer(s,&next,&pc));
 gh_bundle_entry jmp;C(!gh_bundle_find(room,"JMP",0,&jmp)&&jmp.size>=44);const uint8_t*destination=jmp.bytes+24;C((destination[8]|destination[9]<<8)==0x305);gh_game_door door={0};C(!gh_game_door_from_elf(&door,elf,elf_bytes));
 /* The real decoded destination is published before the required fade;
  * this isolated CPU fixture deliberately reports the missing fade frontier. */
 const gh_game_door_bindings db={.work=s->b.work,.messages=&s->scene_ui};C(gh_game_door_request_jump_002004c8(&door,&db,&jmp,1,0,3,0)==GH_DOOR_UNSUPPORTED&&door.frontier==0x307208&&door.target_room==0x305&&door.point==destination[10]);C(!gh_action_button_reset_entry_001f7228(&s->action_buttons,0,&pc));

 C(!gh_scene_at_set_jump_info_002c2750(&s->scene_at,jump,0xff,0x1788,0,0));gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);s->b.voices=NULL;s->b.audio_registry=NULL;s->b.sound_scene=NULL;s->b.sound_control=NULL;s->b.assets->dvd=old_dvd;
 s->scene_ui=(gh_game_scene_ui){0};s->b.save=oldsave;s->title_player.view=oldplayer;s->player_weapon=oldweapon;memcpy(save.bytes,old_save,sizeof(old_save));s->r304_task_frontier=0;
 puts("PASS R304 REL1788: real complete EMS/OMS+JMP;6 refusal;zero/negative no-key message keeps gate;3keys clear-before actual2:14PCM+1001;no RoomSave flag;second normalJMP1 targetR305;noMT");
}
