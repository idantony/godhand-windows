/* Native-only: actual entered MD2 EM0A and its acquired DAT. Timer values below
 * are fixture inputs, NOT claimed observations of the old15959 frame. */
typedef struct {
 const gh_actor_model *model;const gh_title_player_view *actor;
 unsigned effects,sounds;
} r102_square_stun_probe;
static gh_actor_motion_status r102_square_stun_effect(void *context,
 const gh_title_player_view *actor,int32_t kind,uint32_t mode,uint32_t *frontier)
{
 r102_square_stun_probe *p=context;(void)kind;(void)mode;*frontier=0;
 if(!actor||actor->bytes!=p->actor->bytes)return GH_ACTOR_MOTION_ARGUMENT;
 ++p->effects;return GH_ACTOR_MOTION_OK; /* mock only the old-SEQ cleanup service */
}
static gh_actor_motion_status r102_square_stun_sound(void *context,
 const gh_motion_sound_request *request,uint32_t *handle,uint32_t *frontier)
{
 r102_square_stun_probe *p=context;*handle=0;*frontier=0x2cba48;
 if(!request||request->model!=p->model||request->actor->bytes!=p->actor->bytes)
  return GH_ACTOR_MOTION_ARGUMENT;
 ++p->sounds;return GH_ACTOR_MOTION_UNSUPPORTED; /* bound front row, before real cue */
}
static int check_r102_square_stun_fixture(gh_enemy_actor *enemy,
 gh_game_title_player *player,const uint8_t *elf,size_t elf_size)
{
 gh_enemy_entry *entry=&enemy->entry;gh_game_init_state *init=entry->b.init;
 gh_actor_motion *motion=&enemy->motion.motion;gh_actor_model *model=&entry->initialize.model.model;
 uint8_t *e=entry->object.view.bytes;const size_t actor_size=entry->object.view.size;
 CHECK(entry->published&&entry->request.dependency_kind==0x20a&&
  entry->request.entry_number==2&&entry->request.appearance==5&&
  gh_actor_motion_registered_em0a_resource(&motion->b));
 uint8_t *actor=malloc(actor_size),*parts=malloc((size_t)model->part_count*0x220);
 CHECK(actor&&parts);memcpy(actor,e,actor_size);
 for(unsigned i=0;i<model->part_count;++i)memcpy(parts+(size_t)i*0x220,model->parts[i].bytes,0x220);
 const gh_actor_motion saved_motion=*motion;const gh_actor_model saved_model=*model;
 const gh_object_view saved_resource=entry->resource;const gh_game_mt saved_random=init->random;
 gh_actor_motion selected={0};uint8_t *selected_actor=malloc(actor_size);CHECK(selected_actor);
 r102_square_stun_probe probe={model,&entry->object.view,0,0};
 unsigned seen=0;
 /* Choose real MT seeds covering all unsigned draw%3 outcomes. No forced draw. */
 for(unsigned row_index=0;row_index<3;++row_index){
  memcpy(e,actor,actor_size);*model=saved_model;*motion=saved_motion;
  for(unsigned i=0;i<model->part_count;++i)memcpy(model->parts[i].bytes,parts+(size_t)i*0x220,0x220);
  motion->b.effect=r102_square_stun_effect;motion->b.context=&probe;
  motion->b.sound=r102_square_stun_sound;motion->b.sound_context=&probe;
  uint32_t seed,draw=0;gh_game_mt expected;
  for(seed=1;seed<4096;++seed){gh_game_mt_seed_0030f2b0(&expected,seed);
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));if(draw%3u==row_index)break;}
  CHECK(seed<4096);gh_game_mt_seed_0030f2b0(&init->random,seed);
  memcpy(e+0x2f4,&(uint32_t){1},4);memcpy(e+0x54a,&(uint16_t){52},2);
  memcpy(e+0x17b4,&(uint32_t){3},4);memset(e+0x6ec,0,4);
  memset(e+0x3ac,0,2);memset(e+0x17cc,0,4);memset(e+0x5b4,0,4);
  gh_enemy202_move move={.stage=8,.pending_ai_pc=0x24c3c8,.state1_phase=6};
  const unsigned sounds=probe.sounds;
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  const size_t row=0x9b0u+8u*(draw%3u);const gh_actor_motion_call *call=&move.substate67_motion;
  if(status!=GH_ACTOR_MOTION_UNSUPPORTED||move.frontier!=0x2cba48)
   fprintf(stderr,"R102_SQUARE_FRONT row%zX status%d pc%08X phase%u call%u complete%u\n",
    row,status,move.frontier,move.state1_phase,call->stage,call->complete);
  CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2cba48&&move.state1_phase==8&&
   move.reaction_resource_offset==row&&call->complete&&call->release_previous==1&&
   !call->start_frame_bits&&call->blend_frames==2&&!call->flags&&
   motion->bound&&motion->complete&&motion->sequence_valid&&
   motion->motion.bytes==entry->resource.bytes&&motion->motion.offset==word(entry->resource.bytes+row)&&
   motion->sequence_offset==word(entry->resource.bytes+row+4)&&
   motion->original_call.complete&&motion->original_call.release_previous==1&&
   probe.sounds==sounds+1&&!memcmp(&expected,&init->random,sizeof(expected)));
  const gh_actor_motion invocation=*motion;
  CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
   move.frontier==0x2cba48&&move.reaction_resource_offset==row&&
   motion->original_call.motion_offset==invocation.original_call.motion_offset&&
   !memcmp(&expected,&init->random,sizeof(expected))); /* paused cue cannot redraw/rebind */
  seen|=1u<<row_index;
  if(!row_index){selected=*motion;memcpy(selected_actor,e,actor_size);}
 }
 CHECK(seen==7);
 /* Continue one actually bound9B0 row; the old774 pair must not acquire it.
  * Pause the shared 26EA50 fade with a nonfinite duration after countdown.
  * Valid positive durations now update alpha and collision in this tail. */
 for(unsigned test=0;test<9;++test){
  memcpy(e,selected_actor,actor_size);*model=saved_model;*motion=selected;
  for(unsigned i=0;i<model->part_count;++i)memcpy(model->parts[i].bytes,parts+(size_t)i*0x220,0x220);
  model->motion_owner=motion;entry->resource=saved_resource;
  memcpy(e+0x2f4,&(uint32_t){0x00010001},4);memcpy(e+0x54a,&(uint16_t){52},2);
  memcpy(e+0x17cc,&(float){150},4);memcpy(e+0x600,&(float){test==1?1:3},4);
  memcpy(e+0x5a8,&(float){1},4);memcpy(e+0x604,&(float){2},4);
  memcpy(e+0x5f4,&(uint32_t){1},4);memcpy(e+0x1704,&(uint32_t){0x7fc00000},4);
  memset(e+0x434,0,2);memset(e+0x3ac,0,2);
  if(test==2)memcpy(e+0x2f4,&(uint32_t){0x00010f01},4); /* already0F skips600 */
  if(test==3)motion->b.resource_bytes--;
  if(test==4)model->native_identity=NULL;
  if(test==5){CHECK(!gh_motion_open_mtb3(entry->resource.bytes,entry->resource.file_extent,
    word(entry->resource.bytes+0x774),&motion->motion));motion->sequence_offset=word(entry->resource.bytes+0x778);}
  if(test==6)motion->sequence_offset++;
  if(test==7)memcpy(e+0x600,&(uint32_t){0x7fc00000},4);
  if(test==8)memcpy(e+0x5a8,&(uint32_t){0x7fc00000},4);
  const uint32_t old_timer=word(e+0x600),old_state=word(e+0x2f4),hp=word(e+0x548);
  const gh_game_mt before=init->random;
  gh_enemy202_move move={.stage=8,.pending_ai_pc=0x24c3c8,.state1_phase=14};
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  if(test<3){
   CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x26ea50&&move.state1_phase==18&&
    move.substate67_stage==5&&word(e+0x1704)==0x7fc00000u&&
    word(e+0x600)==(test==0?0x40000000u:test==1?0u:old_timer)&&
    (test==1?death_half(e+0x2f4)==0x0f01:word(e+0x2f4)==old_state));
  }else{
   CHECK(status!=GH_ACTOR_MOTION_OK&&move.frontier!=0x26ea50&&
    word(e+0x600)==old_timer&&word(e+0x2f4)==old_state);
   if(test==5||test==6)CHECK(move.frontier==0x24ccf0);
   if(test>=7)CHECK(move.frontier==0x24cd88);
  }
  CHECK(word(e+0x548)==hp&&!memcmp(&before,&init->random,sizeof(before)));
  const uint32_t timer=word(e+0x600),state=word(e+0x2f4);
  CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)==status&&
   word(e+0x600)==timer&&word(e+0x2f4)==state&&word(e+0x548)==hp&&
   !memcmp(&before,&init->random,sizeof(before)));
 }
 entry->resource=saved_resource;memcpy(e,actor,actor_size);*model=saved_model;*motion=saved_motion;
 for(unsigned i=0;i<model->part_count;++i)memcpy(model->parts[i].bytes,parts+(size_t)i*0x220,0x220);
 init->random=saved_random;free(selected_actor);free(parts);free(actor);
 puts("PASS real MD2 EM0A Square9B0/9B8/9C0 one unsigned MT/C1 start0 blend2, paused cue stable, bound-row stun600 countdown/zero/0F skip, wrong owner/resource/stale774/SEQ/NaN negatives and retry");
 return 0;
}
