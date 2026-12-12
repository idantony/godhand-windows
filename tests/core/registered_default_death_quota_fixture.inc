/* Real factory MD0 and original death clip; refused sound is the retry boundary. */
typedef struct {const gh_actor_model *model;const gh_title_player_view *actor;unsigned calls;} default_death_quota_probe;
static gh_actor_motion_status default_death_quota_sound(void *context,const gh_motion_sound_request *request,
 uint32_t *handle,uint32_t *frontier)
{
 default_death_quota_probe *q=context;*handle=0;*frontier=0x2cba48;
 if(request->model!=q->model||request->actor!=q->actor||request->bank!=1||
    request->program!=(int16_t)(death_half(q->actor->bytes+0x424)+8u)||request->part||
    request->other_actor||request->argument7||request->argument8)return GH_ACTOR_MOTION_ARGUMENT;
 ++q->calls;return GH_ACTOR_MOTION_CALLEE;
}
static int check_registered_default_death_quota(gh_enemy_actor *enemy,gh_game_title_player *player,
 const uint8_t *elf,size_t elf_size)
{
 gh_enemy_entry *entry=&enemy->entry;gh_actor_motion *motion=&enemy->motion.motion;
 gh_actor_model *model=&entry->initialize.model.model;uint8_t *p=entry->object.view.bytes;
 const size_t bytes=entry->object.view.size,part_bytes=(size_t)model->part_count*0x220;
 uint8_t *saved=malloc(bytes),*parts=malloc(part_bytes);CHECK(saved&&parts);memcpy(saved,p,bytes);
 for(unsigned i=0;i<model->part_count;i++)memcpy(parts+(size_t)i*0x220,model->parts[i].bytes,0x220);
 const gh_actor_motion saved_motion=*motion;const gh_actor_model saved_model=*model;
 const gh_object_view resource=entry->resource;const gh_game_mt mt=entry->b.init->random;
 const uint8_t manager=entry->b.init->enemies[0x53e];
 const uint8_t counts[]={1,2,255};
 for(unsigned trial=0;trial<9;trial++){
  memcpy(p,saved,bytes);*model=saved_model;*motion=saved_motion;entry->resource=resource;entry->published=1;
  for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+(size_t)i*0x220,0x220);
  memcpy(p+0x2f4,&(uint32_t){2},4);memset(p+0x54a,0,2);memset(p+0x1644,0,4);
  memcpy(p+0x16d0,&(uint32_t){0x04200102},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
  const uint8_t count=counts[trial%3];entry->b.init->enemies[0x53e]=count;entry->b.init->random=mt;
  default_death_quota_probe q={model,&entry->object.view,0};motion->b.sound=default_death_quota_sound;motion->b.sound_context=&q;
  if(trial==3)entry->resource.source.generation++;if(trial==4)entry->published=0;
  if(trial==5)model->native_identity=NULL;if(trial==6)model->script.bytes++;
  if(trial==7)p[0x54a]=1;if(trial==8)motion->b.resource++;
  gh_enemy202_move move={.stage=8,.dispatch_pc=0x25e600};
  const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  if(trial<3){
   gh_game_mt expected=mt;uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   const unsigned row=(draw&1u)?0x340:0x338;
   CHECK(status==GH_ACTOR_MOTION_CALLEE&&move.frontier==0x2cba48&&move.death_phase==4&&q.calls==1&&
    move.substate67_motion.complete&&move.reaction_resource_offset==row&&move.substate67_motion.blend_frames==5&&
    entry->b.init->enemies[0x53e]==(uint8_t)(count-1)&&!memcmp(&expected,&entry->b.init->random,sizeof(expected)));
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)==status&&q.calls==2&&
    move.death_phase==4&&entry->b.init->enemies[0x53e]==(uint8_t)(count-1)&&
    !memcmp(&expected,&entry->b.init->random,sizeof(expected)));
  }else CHECK(status&&entry->b.init->enemies[0x53e]==count&&!q.calls);
 }
 memcpy(p,saved,bytes);*model=saved_model;*motion=saved_motion;entry->resource=resource;entry->published=1;
 for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+(size_t)i*0x220,0x220);
 entry->b.init->random=mt;entry->b.init->enemies[0x53e]=manager;free(parts);free(saved);
 puts("PASS real registered MD0 death338/340: manager1/2/FF decremented once before sound refusal/retry, original1MT clip, six resource/identity/live-HP guards");return 0;
}
