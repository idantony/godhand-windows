/* Original REL2198 using the real AT list, canonical EMS actor and Scenario
 * fiber. These fixture writes arrange original dependency/trigger cases only. */
static int verify_at8_pursuit(const gh_r100_live_bindings *original,gh_task_manager *manager)
{
 gh_game_title_player *actor=NULL;
 CHECK(!gh_enemy_manager_get_00290868(original->init,8,&actor)&&actor);
 uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size);
 CHECK(saved);memcpy(saved,p,actor->view.size);
 gh_at_native_unit hit[2]={{0}};
 for(unsigned i=0;i<2;++i){
  CHECK(!gh_scene_at_first_unit_002c30c0(original->at,hit+i));
  while(hit[i].bytes&&(word(hit[i].bytes+0x34)>>16)!=8+i)
   CHECK(!gh_scene_at_next_unit_002c30c8(original->at,hit[i],hit+i));
  CHECK(hit[i].bytes);
 }
 const uint32_t old_hit[2]={word(hit[0].bytes+0x50),word(hit[1].bytes+0x50)};
 uint8_t *work=(uint8_t *)original->work;
 const uint32_t old_event=word(work+0x5e4);
 const gh_game_mt mt=original->init->random;
 gh_title_player_view player=*original->player;
 float position[4]={-19.263044f,.719386f,-29.869911f,1};
 player.alias_f0=(uint8_t *)position;
 for(unsigned trial=0;trial<5;++trial){
  memcpy(p,saved,actor->view.size);
  memcpy(p+0x16d0,&(uint32_t){word(p+0x16d0)&~0x20000000u},4);
  memcpy(p+0x738,&(uint32_t){0},4);
  for(unsigned i=0;i<2;++i)
   memcpy(hit[i].bytes+0x50,&(uint32_t){old_hit[i]&~0x80000000u},4);
  memcpy(work+0x5e4,&(uint32_t){old_event|0x40000000u},4);
  gh_r100_live_bindings b=*original;b.player=&player;
  gh_r100_live_tasks tasks={0};uint32_t pc=0;
  CHECK(!gh_r100_live_register(&tasks,&b,0x2198,-1,&pc));
  gh_r100_live_task *task=&tasks.tasks[4];
  /* No trigger and a blocked original event-ready gate each preserve actor. */
  for(unsigned i=0;i<2;++i)CHECK(gh_tasks_run_matching_002d52a0(manager).status==GH_TASK_OK);
  CHECK(!task->finished&&!task->pursuit_stage&&!(word(p+0x16d0)&0x20000000u));
  const unsigned which=trial==1;
  memcpy(hit[which].bytes+0x50,&(uint32_t){old_hit[which]|0x80000000u},4);
  CHECK(gh_tasks_run_matching_002d52a0(manager).status==GH_TASK_OK&&!task->pursuit_stage);
  memcpy(work+0x5e4,&(uint32_t){old_event&~0x40000000u},4);
  if(trial==2)memcpy(p+0x738,&(uint32_t){1},4);
  if(trial==3)player.alias_f0=NULL;
  if(trial==4)memcpy(p+0x640,&(uint16_t){0xff},2); /* Original missing stamp. */
  CHECK(gh_tasks_run_matching_002d52a0(manager).status==GH_TASK_OK);
  if(trial==2||trial==3){
   CHECK(!task->finished&&task->status==GH_R100_SCRIPT_UNSUPPORTED&&
     task->pursuit_stage==(trial==2?2:1)&&task->frontier==(trial==2?0x1d0408:0x2db6b0));
   CHECK(word(p+0x16d0)&0x20000000u);
   /* A paused call must not repeat StartAction or re-read the captured target. */
   memcpy(p+0x16d0,&(uint32_t){word(p+0x16d0)&~0x20000000u},4);
   memcpy(p+0x738,&(uint32_t){0},4);
   float changed[4]={1,2,3,1};player.alias_f0=(uint8_t *)(trial==2?changed:position);
   task->frontier=0;task->status=GH_R100_SCRIPT_OK;
   CHECK(gh_tasks_run_matching_002d52a0(manager).status==GH_TASK_OK&&task->finished&&!task->frontier);
   CHECK(!(word(p+0x16d0)&0x20000000u));
   player.alias_f0=(uint8_t *)position;
  }
  CHECK(task->finished&&task->pursuit_stage==3&&!task->status&&!task->frontier);
  if(trial!=4){
   CHECK(word(p+0x16c4)==3&&word(p+0x16c0)==0x497423feu&&
     !memcmp(p+0x16b0,position,12)&&!memcmp(p+0x54a,saved+0x54a,2));
   uint8_t *expected=malloc(actor->view.size);CHECK(expected);memcpy(expected,saved,actor->view.size);
   memcpy(expected+0x738,&(uint32_t){0},4);
   memcpy(expected+0x16d0,&(uint32_t){(word(saved+0x16d0)&~0x20000000u)|((trial<2)?0x20000000u:0)},4);
   memcpy(expected+0x16b0,position,12);memcpy(expected+0x16c0,&(uint32_t){0x497423feu},4);
   memcpy(expected+0x16c4,&(uint32_t){3},4);
   CHECK(!memcmp(p,expected,actor->view.size));free(expected);
  }else CHECK(!(word(p+0x16d0)&0x20000000u));
  CHECK(!memcmp(&mt,&original->init->random,sizeof(mt)));
  CHECK(gh_tasks_run_matching_002d52a0(manager).status==GH_TASK_OK&&task->finished);
  CHECK(!gh_task_threads_cancel(original->threads,task->slot));
 }
 memcpy(p,saved,actor->view.size);free(saved);
 for(unsigned i=0;i<2;++i)memcpy(hit[i].bytes+0x50,old_hit+i,4);
 memcpy(work+0x5e4,&old_event,4);
 puts("PASS original REL2198 real Scenario/AT8-or9/EMS stamp8: readiness, StartAction then player +F0/Goto3/default timer, missing actor no-op, dependency pause retains target and prefix, full actor/HP/MT");
 return 0;
}
