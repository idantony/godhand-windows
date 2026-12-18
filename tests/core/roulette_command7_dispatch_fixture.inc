typedef struct {unsigned calls,command;} command7_dispatch_probe;
static gh_scene_step_status command7_dispatch(void *context,uint32_t address,uint32_t argument,uint32_t *pc)
{
 command7_dispatch_probe *probe=context;C(address==0x125f38);++probe->calls;probe->command=argument;
 *pc=0x12ac28;return GH_SCENE_STEP_UNSUPPORTED;
}
static void test_roulette_command_dispatch(gh_game_scene_step_bindings b)
{
 gh_game_init_state *init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);
 C(!gh_game_enemy_reset_00290230(init));gh_boot_work work={.room=0x103,.canonical_rate574=1};
 uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_game_title_player player={.ready=1};
 C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));player.view.initial_memory=GH_TITLE_MEMORY_PROVIDED_BYTES;
 gh_game_action_buttons buttons={0};gh_game_action_buttons_reset_001f72c0(&buttons);
 gh_roulette_option option={.icon=1,.command=7};uint32_t handle,pc;
 C(!gh_action_roulette_open_001f7900(&buttons,&option,1,(const float*)(raw+0x80),&handle,&pc)&&handle);
 put(raw+0x165c,handle);gh_action_step_bindings action={.buttons=&buttons};
 b.init=init;b.work=&work;b.title_player=&player;b.action_native=&action;b.binary32_reference=1;
 command7_dispatch_probe probe={0};b.external=command7_dispatch;b.external_context=&probe;
 const unsigned commands[]={7,14,7,7,4,7,1,2,3,11,15,11,15};
 for(unsigned trial=0;trial<sizeof(commands)/sizeof(commands[0]);++trial){
  unsigned command=commands[trial];
  work.room=trial==2||trial>=11?0x100:0x103;buttons.entries[handle-1].unknown2c=(int32_t)command;
  buttons.entries[handle-1].kind=trial==5?2:3;
  gh_game_scene_step state={.stage=10,.enemy_stage=2};probe=(command7_dispatch_probe){0};
  C(gh_game_scene_step_002a6690(&state,&b)!=GH_SCENE_STEP_OK);
  if(trial==0||trial==1||trial==3||(trial>=6&&trial<=10)){
   C(state.frontier==0x12ac28&&state.enemy_stage==2&&probe.calls==1&&probe.command==command);
   C(gh_game_scene_step_002a6690(&state,&b)==GH_SCENE_STEP_UNSUPPORTED&&state.frontier==0x12ac28&&probe.calls==2);
  }else C(state.frontier==0x125f38&&!probe.calls);
 }
 free(init);
 puts("PASS original scene Roulette 1/2/3/7/11/15 R103 dispatch/retry, unchanged14, wrong-room/unknown-command/corrupt-prompt refusal");
}
