/* Use real checkpoint capture/restore and the scenario scheduler. Observe
 * ReleaseEmAll, rendering and the D68 callback at their call boundaries. */
static unsigned releases,started,layer_calls;
static int fail_release,fail_layer;
static gh_door_status room_release_enemies_002908c0(gh_game_services *s,int intermediate,uint32_t *pc)
{
 C(s==driving&&!intermediate&&!releases&&!layer_calls);
 if(fail_release){fail_release=0;*pc=0x290770;return GH_DOOR_UNSUPPORTED;}
 ++releases;return GH_DOOR_OK;
}
static void room_r101_arena_00000d68(void *context,int32_t argument)
{
 C(context==driving&&!argument&&releases==1&&!started);
 ++started;
}
static int layer_step(int object,unsigned layer,int shown)
{
 static const unsigned layers[]={0,1,2,3,2,1,4};
 static const int main_visible[]={1,0,1,0,1,0,0};
 const uint32_t flags=u32(driving->room_state.active+4);
 const int side=!!(flags&0x40000000u);
 C(releases==(unsigned)side&&layer_calls<7&&layers[layer_calls]==layer);
 C(driving->scenario.records[2].running==(side&&!(flags&0x20000000u)?2:0)&&
   !driving->scenario.records[3].running); /* registered, not yet stepped */
 C(object==(layer_calls==4||layer_calls==5)&&shown==(layer_calls==6?0:main_visible[layer_calls]^side));
 if((int)layer_calls==fail_layer){fail_layer=-1;return 1;}
 ++layer_calls;return 0;
}
static gh_scene_status room_r101_om_layer(gh_game_services *s,unsigned layer,int shown)
{
 C(s==driving);
 return layer_step(1,layer,shown)?GH_SCENE_CALLEE:GH_SCENE_OK;
}
static gh_r100_init_status check_scroll(gh_room_pools *pools,gh_scene_meshes *meshes,
 uint32_t layer,int shown,uint32_t *pc)
{
 C(pools==&driving->pools&&meshes==&driving->meshes);
 *pc=0;
 return layer_step(0,layer,shown)?GH_R100_INIT_UNSUPPORTED:GH_R100_INIT_OK;
}
#define gh_r100_scroll_layer_002db2b0 check_scroll
#include "../../src/platform/game_services_r101_layers.inc"
#undef gh_r100_scroll_layer_002db2b0

static void check_r101_retry_layers(void)
{
 gh_game_prepare *prepare=calloc(1,sizeof(*prepare));
 gh_game_init_state *init=calloc(1,sizeof(*init));C(prepare&&init);
 gh_game_services s={0};driving=&s;
 gh_boot_work work={.room=0x101};
 uint8_t save[GH_CORE_SAVE_BYTES]={0},dst[GH_CHECKPOINT_BYTES],player[GH_TITLE_PLAYER_BYTES]={0};
 gh_title_player_view actor_view={.bytes=player,.alias_f0=player+0xb0,.size=sizeof(player),
    .initial_memory=GH_TITLE_MEMORY_PROVIDED_BYTES};
 gh_checkpoint_bindings b={&work,{save,sizeof(save)},prepare,init,&actor_view,dst,sizeof(dst)};
 gh_game_checkpoint checkpoint={0};
 C(!gh_room_state_select_002bebc8(prepare,0x101,0,&s.room_state));
 uint8_t *page=s.room_state.active;
 /* Already handed in one card, carrying another when JMP2 captures 1508. */
 w32(save+0x68,1);w32(page+4,0xc2000000u);w32(page+0x1614,1);
 C(!gh_game_checkpoint_002c05b0(&checkpoint,&b));
 gh_task_record32 records[4]={0};s.scenario=(gh_task_manager){records,4,0,-1,4,0,0,0};
 C(!gh_task_threads_create(&s.scenario,&s.scenario_threads));
 for(int trial=-2;trial<=8;++trial){
  w32(page+4,0xe2000000u);w32(page+0x1614,2);w32(save+0x68,0);
  C(!gh_game_checkpoint_restore_retry_002bf948(&checkpoint,&b)&&
    !gh_room_state_select_002bebc8(prepare,0x101,0x04000000u,&s.room_state));
  C(page==s.room_state.active&&u32(page+4)==0xc2000000u&&u32(page+0x1614)==1&&u32(save+0x68)==1);
  /* Re-enter after D68, or return via JMP3 to the main room. */
  if(trial==7)w32(page+4,0xe2000000u);
  if(trial==8)w32(page+4,0xa2000000u);
  const uint32_t flags=u32(page+4);
  releases=started=layer_calls=0;fail_release=trial==-2;fail_layer=trial;
  uint32_t pc;
  if(trial<7){
   gh_task_threads *threads=s.scenario_threads;
   if(trial==-1)s.scenario_threads=NULL;
   C(room_r101_layers_00001580(&s,&pc)==GH_DOOR_UNSUPPORTED);
   C(pc==(trial==-2?0x290770:trial==-1?0x1628:trial==4||trial==5?0x2db478:0x2db2b0));
   s.scenario_threads=threads;
  }
  C(!room_r101_layers_00001580(&s,&pc)&&!pc&&layer_calls==7&&!s.r101_layer_stage);
  C(gh_tasks_run_matching_002d52a0(&s.scenario).status==GH_TASK_OK&&started==(trial<7));
  C(u32(page+4)==flags&&u32(page+0x1614)==1&&u32(save+0x68)==1);
 }
 C(!gh_task_threads_destroy(s.scenario_threads));
 free(prepare);free(init);driving=NULL;
 puts("PASS R101 REL1580 Retry, partial card progress, ordered release, single arena task and both layer sets");
}
