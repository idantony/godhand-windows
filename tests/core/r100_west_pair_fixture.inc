typedef struct {unsigned soft,camera,sound,wait,end,allow_camera;} west_pair_probe;
static gh_r100_script_status west_pair_soft(void *c,gh_soft_event_start *s,unsigned kind,uint32_t *pc)
{west_pair_probe *p=c;if(!s||kind||p->soft)return GH_R100_SCRIPT_ARGUMENT;++p->soft;*pc=0;return GH_R100_SCRIPT_OK;}
static gh_r100_script_status west_pair_camera(void *c,gh_room_camera_start *s,const char *name,uint32_t *pc)
{west_pair_probe *p=c;if(!s||strcmp(name,"A02")||p->soft!=1||p->camera)return GH_R100_SCRIPT_ARGUMENT;++p->camera;*pc=0;return GH_R100_SCRIPT_OK;}
static gh_r100_script_status west_pair_sound(void *c,int16_t cue,uint32_t *pc)
{west_pair_probe *p=c;if(cue!=0x34||p->camera!=1)return GH_R100_SCRIPT_ARGUMENT;++p->sound;*pc=p->sound==1?0x2cb8a0:0;return p->sound==1?GH_R100_SCRIPT_UNSUPPORTED:GH_R100_SCRIPT_OK;}
static gh_r100_script_status west_pair_wait(void *c,int *ended,uint32_t *pc)
{west_pair_probe *p=c;++p->wait;*ended=p->allow_camera;*pc=0;return GH_R100_SCRIPT_OK;}
static gh_r100_script_status west_pair_end(void *c,gh_soft_event_end *s,uint32_t *pc)
{west_pair_probe *p=c;if(!s||!p->allow_camera||!p->wait||p->end)return GH_R100_SCRIPT_ARGUMENT;++p->end;*pc=0;return GH_R100_SCRIPT_OK;}

/* Real EMS actors, AT units and Scenario fiber. Only the unavailable platform
 * callback seams are recorded; the actual replay validates those services. */
static int verify_west_pair(const gh_r100_live_bindings *original,gh_task_manager *manager)
{
 gh_game_init_state *init=original->init;gh_game_title_player *a[2]={0};uint8_t *saved[2]={0};
 uint8_t *row[2]={0};uint8_t old_dead[2];
 for(unsigned i=0;i<2;++i){
  CHECK(!gh_enemy_manager_get_00290868(init,(uint8_t)(10+i),a+i)&&a[i]);
  saved[i]=malloc(a[i]->view.size);CHECK(saved[i]);memcpy(saved[i],a[i]->view.bytes,a[i]->view.size);
  for(unsigned r=0;r<original->room->active[8];++r){uint8_t *candidate=original->room->active+12+r*24;
   if(candidate[0x13]==10+i){row[i]=candidate;break;}}
  CHECK(row[i]);old_dead[i]=row[i][0x14];row[i][0x14]=0;
  uint8_t *p=a[i]->view.bytes;memcpy(p+0x16d0,&(uint32_t){word(p+0x16d0)&~0x20000002u},4);
  memcpy(p+0x250,&(uint32_t){word(p+0x250)|0x8000u},4);
 }
 gh_at_native_unit hit={0};CHECK(!gh_scene_at_first_unit_002c30c0(original->at,&hit));
 while(hit.bytes&&(word(hit.bytes+0x34)>>16)!=7)CHECK(!gh_scene_at_next_unit_002c30c8(original->at,hit,&hit));
 CHECK(hit.bytes);const uint32_t old_hit=word(hit.bytes+0x50);memcpy(hit.bytes+0x50,&(uint32_t){old_hit|0x80000000u},4);
 uint8_t *work=(uint8_t*)original->work;const uint32_t old_event=word(work+0x5e4),old_input=word(original->player->bytes+0x15f4);
 memcpy(work+0x5e4,&(uint32_t){old_event|0x40000000u},4);
 memcpy(original->player->bytes+0x15f4,&(uint32_t){old_input|0x400u},4);
 const gh_game_mt mt=init->random;west_pair_probe probe={0};gh_r100_live_bindings b=*original;
 b.context=&probe;b.start_soft_event=west_pair_soft;b.set_room_camera=west_pair_camera;b.program_se=west_pair_sound;
 b.camera_ended=west_pair_wait;b.end_soft_event=west_pair_end;
 gh_r100_live_tasks tasks={0};uint32_t pc=0;
 CHECK(!gh_r100_live_register(&tasks,&b,0x2288,-1,&pc));gh_r100_live_task *task=&tasks.tasks[3];
 for(unsigned i=0;i<3;++i)CHECK(gh_tasks_run_matching_002d52a0(manager).status==GH_TASK_OK);
 CHECK(!probe.soft&&!task->west_pair_stage&&!task->frontier);
 memcpy(work+0x5e4,&(uint32_t){old_event&~0x40000000u},4);
 CHECK(gh_tasks_run_matching_002d52a0(manager).status==GH_TASK_OK&&task->west_pair_stage==2&&
   task->frontier==0x2cb8a0&&probe.soft==1&&probe.camera==1&&probe.sound==1);
 CHECK(!(word(a[0]->view.bytes+0x16d0)&0x20000000u)&&!(word(a[1]->view.bytes+0x16d0)&0x20000000u));
 task->status=GH_R100_SCRIPT_OK;task->frontier=0;
 unsigned first=0,second=0;
 for(unsigned frame=1;frame<40&&!second;++frame){
  CHECK(gh_tasks_run_matching_002d52a0(manager).status==GH_TASK_OK&&!task->frontier);
  if(!first&&(word(a[1]->view.bytes+0x16d0)&0x20000000u))first=frame;
  if(word(a[0]->view.bytes+0x16d0)&0x20000000u)second=frame;
 }
 CHECK(first&&second-first==15&&task->west_pair_stage==11&&probe.soft==1&&probe.camera==1&&probe.sound==2);
 for(unsigned i=0;i<2;++i){const uint8_t *p=a[i]->view.bytes;
  CHECK(!(word(p+0x250)&0x8000u)&&word(p+0x16c4)==1&&word(p+0x16c0)==0x497423feu&&
    !memcmp(p+0x16b0,task->west_pair_destination,12)&&!memcmp(p+0x54a,saved[i]+0x54a,2));}
 for(unsigned i=0;i<3;++i)CHECK(gh_tasks_run_matching_002d52a0(manager).status==GH_TASK_OK&&!task->finished);
 probe.allow_camera=1;CHECK(gh_tasks_run_matching_002d52a0(manager).status==GH_TASK_OK&&task->finished&&probe.end==1);
 CHECK(gh_tasks_run_matching_002d52a0(manager).status==GH_TASK_OK&&probe.soft==1&&probe.camera==1&&probe.sound==2&&probe.end==1&&
   !memcmp(&mt,&init->random,sizeof(mt)));
 CHECK(!gh_task_threads_cancel(original->threads,task->slot));
 /* Original already-active and dead exits never start this payload. */
 for(unsigned trial=0;trial<2;++trial){
  for(unsigned i=0;i<2;++i){memcpy(a[i]->view.bytes,saved[i],a[i]->view.size);
   memcpy(a[i]->view.bytes+0x16d0,&(uint32_t){word(a[i]->view.bytes+0x16d0)&~2u},4);row[i][0x14]=0;}
  if(!trial)row[0][0x14]=1;else memcpy(a[1]->view.bytes+0x16d0,&(uint32_t){word(a[1]->view.bytes+0x16d0)|2u},4);
  tasks=(gh_r100_live_tasks){0};probe=(west_pair_probe){0};CHECK(!gh_r100_live_register(&tasks,&b,0x2288,-1,&pc));
  for(unsigned i=0;i<3;++i)CHECK(gh_tasks_run_matching_002d52a0(manager).status==GH_TASK_OK);
  CHECK(tasks.tasks[3].finished&&!probe.soft&&!probe.camera&&!probe.sound&&!probe.end);
  CHECK(!gh_task_threads_cancel(original->threads,tasks.tasks[3].slot));
 }
 for(unsigned i=0;i<2;++i){memcpy(a[i]->view.bytes,saved[i],a[i]->view.size);row[i][0x14]=old_dead[i];free(saved[i]);}
 memcpy(hit.bytes+0x50,&old_hit,4);memcpy(work+0x5e4,&old_event,4);memcpy(original->player->bytes+0x15f4,&old_input,4);
 puts("PASS original REL2288 real Scenario+EMS: readiness gate, soft/A02/room34 pause retry, unsuspend10+11, StartAction11/Goto1 then15-frame stagger10, wait camera/end once; dead/active exits and unchanged HP/MT");
 return 0;
}
