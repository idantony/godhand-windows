#include "approach_sample_fixture.h"
/* Both deferred actors keep EM04 MD0 and use 227 after the exchange.
 * Replay the completed leader and the partner's interrupted C1. */
typedef struct {gh_enemy_entry *entry;unsigned count;} balcony_partner_probe;

static gh_actor_motion_status balcony_partner_sound(void *context,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 balcony_partner_probe *probe=context;
 CHECK(cue->actor==&probe->entry->object.view&&cue->model==&probe->entry->initialize.model.model&&
    cue->bank==1&&cue->program==(int16_t)word(cue->actor->bytes+0x424));
 if(!probe->count++){*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 *handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
}

/* The original 358 finish chooses idle before 257E64 calls 262AA8.
 * Run the same issued get-up with player HP0 and HP1; the latter continues
 * through the ordinary facing draw rather than relying on the dead return. */
static gh_actor_motion_status partner_358_sound(void *opaque,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 unsigned *count=opaque;gh_sequence_sound_proof proof;
 CHECK(cue->sequence_owner&&cue->actor==&cue->model->root&&
  gh_actor_motion_sequence_sound_proof(cue,&proof)&&!proof.source_bank&&
  (gh_actor_sequence_core_footstep_base(&proof)>=0||(proof.source_program==0x8d&&!cue->bank&&cue->program==0x8d)));
 ++*count;*handle=0;*pc=0;return GH_ACTOR_MOTION_OK;
}
static int check_r103_partner_358(gh_enemy_actor *enemy,const uint8_t *elf,size_t elf_size,unsigned mirror)
{
 gh_enemy_entry *e=&enemy->entry;gh_game_init_state *init=e->b.init;gh_actor_motion *m=&enemy->motion.motion;gh_actor_model *model=m->b.model;
 const gh_actor_motion old=*m;const gh_actor_model old_model=*model;const gh_object_view resource=e->resource;
 const gh_game_mt random=init->random;const uint32_t score=word(e->b.save.bytes+0x1c);const float *rate=enemy->b.canonical_rate;
 const size_t size=e->object.view.size;uint8_t *p=e->object.view.bytes,*saved=malloc(size),*snapshot=malloc(size),*parts=malloc(model->part_count*0x220u);
 uint8_t raw[GH_TITLE_PLAYER_BYTES]={0},manager[sizeof(init->enemies)];gh_title_player_view player={0};
 CHECK(saved&&snapshot&&parts&&!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 memcpy(saved,p,size);memcpy(manager,init->enemies,sizeof(manager));
 for(unsigned i=0;i<model->part_count;i++)memcpy(parts+i*0x220u,model->parts[i].bytes,0x220);
 const gh_game_camera identity=init->camera;gh_game_camera *active=init->active_camera;gh_game_pl_camera camera={0};
 CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 const float one=1;enemy->b.canonical_rate=&one;gh_object_opacity_environment opacity={init,&camera,&player,1};
 for(unsigned alive=0;alive<2;alive++){
  memcpy(p,saved,size);*model=old_model;*m=old;e->resource=resource;memcpy(init->enemies,manager,sizeof(manager));
  for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+i*0x220u,0x220);
  memcpy(e->b.save.bytes+0x1c,&(uint32_t){3048},4);memcpy(p+0x548,&(uint32_t){(166u<<16)|322u},4);
  memcpy(p+0x17ac,&(uint32_t){178},4);memcpy(p+0x17b4,&(uint32_t){12},4);p[0x17b8]=p[0x17b9]=p[0x17ba]=p[0x17bc]=p[0x17bd]=2;p[0x17bb]=1;
  memcpy(p+0x16d0,&(uint32_t){0x04200802},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);memcpy(p+0x2f4,&(uint32_t){0xd01},4);p[0x17c3]=(uint8_t)mirror;
  memset(p+0x16c4,0,4);memset(p+0x16c0,0,4);memset(p+0x1734,0,4);memset(p+0x1740,0,4);memset(p+0x738,0,4);memset(p+0x770,0,4);
  memset(p+0x6ec,0,4);memset(p+0x6f0,0,4);memset(p+0x5b4,0,8);memset(p+0x16dc,0,4);memset(p+0x16ec,0,4);p[0x1864]=0;
  /* 257D34 reads the landing sample and active stun before opening 358. */
  memcpy(p+0x17cc,&one,4);p[0x16d0]|=0x80;
  memcpy(p+0x3ac,&(uint16_t){0x218},2);
  unsigned sounds=0;m->b.effect=r103_md2_release;m->b.context=e->b.effects;m->b.sound=partner_358_sound;m->b.sound_context=&sounds;
  gh_actor_motion_call bind={0};uint32_t pc=0;int ended=0;
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(resource.bytes+0x358),word(resource.bytes+0x35c),0,10,2u*mirror,1)&&
   !gh_actor_motion_call_step_002a8578(&bind)&&bind.complete&&m->motion.frames==71);
  p[0x2f6]=1;memcpy(p+0x444,&one,4);memcpy(p+0x3a8,&one,4);
  for(unsigned frame=0;frame<70;frame++)CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
  CHECK(m->sequence_time==69&&(word(p+0x3ac)&0xffffu)==0x10&&sounds==5);memset(p+0x17cc,0,4);p[0x16d0]&=(uint8_t)~0x80u;
  /* The stored movement target is ahead while Gene has moved behind.
   * This coherent facing state lets 2705D8 choose idle, then262AA8 turn. */
  memset(e->object.view.alias_f0,0,12);memset(p+0x104,0,4);memcpy(p+0x16a0,(float[]){0,0,2},12);
  memcpy(player.alias_f0,(float[]){0,0,-1},12);memcpy(p+0x1690,player.alias_f0,12);memcpy(p+0x618,&(float){1},4);memcpy(p+0x760,&(float){3},4);
  memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x548,&(uint32_t){(alive<<16)|100u},4);memcpy(raw+0x2f4,&(uint32_t){0},4);
  memset(raw+0x698,0,4);memcpy(p+0x17d0,&(uint32_t){word((const uint8_t *)e->b.work+0x210)^1u},4);
  memset(init->enemies+0x510,0,8);memset(init->enemies+0x530,0,4);init->enemies[0x53b]=init->enemies[0x53c]=init->enemies[0x53d]=init->enemies[0x5b5]=0;
  gh_game_mt expected;uint32_t draw;unsigned seed;
  for(seed=1;seed<32;seed++){gh_game_mt_seed_0030f2b0(&expected,seed);CHECK(!gh_game_mt_next_0030f348(&expected,&draw));if(draw&1u)break;}
  CHECK(seed<32);gh_game_mt_seed_0030f2b0(&init->random,seed);if(!alive)expected=init->random;
  gh_enemy202_move finish={.stage=8,.player_aux_698_known=1};
  gh_game_effects *pool=e->b.effects;
  const gh_effect_create_bindings fx={
   .storage={pool,pool->esp_storage,pool->emitter_storage,pool->esp_storage_bytes,pool->emitter_storage_bytes,
             gh_effect_create_actor_match,pool},
   .work=e->b.work,.random=&init->random,.model=model,.atan_coeff=enemy->b.atan_coeff};
  CHECK(!gh_enemy202_move_bind_opacity(&finish,&opacity)&&!gh_enemy202_move_bind_impact(&finish,&fx));
  int res=gh_enemy202_move_00208be0(&finish,enemy,&player,elf,elf_size);
  CHECK(!res&&finish.original_returned&&
   finish.pending_ai_pc==0x257948&&word(p+0x2f4)==(alive?0x01000800u:0u)&&m->sequence_time==70&&p[0x436]==1&&
   m->motion.offset==word(resource.bytes+0x358)&&m->sequence_offset==word(resource.bytes+0x35c)&&
   word(p+0x17ac)==178&&word(p+0x17b4)==12&&(word(p+0x548)>>16)==166&&word(e->b.save.bytes+0x1c)==3048&&sounds==5&&!memcmp(&expected,&init->random,sizeof(expected)));
  memcpy(snapshot,p,size);CHECK(!gh_enemy202_move_00208be0(&finish,enemy,&player,elf,elf_size)&&
   !memcmp(snapshot,p,size)&&sounds==5&&!memcmp(&expected,&init->random,sizeof(expected)));
  if(!alive){
   const gh_actor_motion issued=*m;
   for(unsigned bad=0;bad<12;bad++){
    if(!bad)e->resource.source.generation++;if(bad==1)m->original_call.release_previous=0;if(bad==2)m->original_call.candidate_offset++;
    if(bad==3)m->b.borrowed_resource_handle=1;if(bad==4)memcpy(p+0x430,&(float){69.5f},4);if(bad==5)p[0x436]=0;
    if(bad==6){m->sequence_time=69;memcpy(p+0x41c,&m->sequence_time,4);}if(bad==7)p[0x3ac]^=1;
    if(bad==8)p[0x17c3]^=1;if(bad==9)p[0x17ac]++;if(bad==10)p[0x17b4]=24;if(bad==11)m->sequence_pending=1;
    uint8_t *input=malloc(size);CHECK(input);memcpy(input,p,size);
    gh_enemy202_move rejected={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x257948,.state1_phase=6,.substate67_stage=236,.player_aux_698_known=1};
    CHECK(gh_enemy202_move_00208be0(&rejected,enemy,&player,elf,elf_size)&&!memcmp(input,p,size)&&
     sounds==5&&!memcmp(&expected,&init->random,sizeof(expected)));free(input);
    memcpy(p,snapshot,size);*m=issued;e->resource=resource;
   }
  }
 }
 init->camera=identity;init->active_camera=active;memcpy(init->enemies,manager,sizeof(manager));enemy->b.canonical_rate=rate;
 memcpy(e->b.save.bytes+0x1c,&score,4);init->random=random;memcpy(p,saved,size);*model=old_model;*m=old;e->resource=resource;
 for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+i*0x220u,0x220);
 free(parts);free(snapshot);free(saved);
 printf("PASS R103 stamp%u 358 mirror%u native last sample/idle->262AA8, player0/1, live turn+oneMT,12 refusals, completed retry\n",e->request.entry_number,mirror);return 0;
}

static int balcony_partner(gh_enemy_ems *owner,gh_game_init_state *init,gh_game_title_player *actor,
 const uint8_t *elf,size_t elf_size,unsigned mirror,unsigned row)
{
 gh_enemy_ems_live live={0};uint32_t handle=0,pc=0;
 CHECK(!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
    !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;
 if(row==0x1ac)CHECK(!check_r103_partner_358(enemy,elf,elf_size,mirror));
 gh_enemy_entry *entry=&enemy->entry;
 gh_actor_motion *m=&enemy->motion.motion;
 const gh_actor_motion prior=*m;
 const gh_actor_model model=*live.model;
 const gh_game_mt random=init->random;
 const uint8_t *r=entry->resource.bytes;
 uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size),*parts=malloc(0x220*model.part_count);
 uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
 gh_title_player_view player={0};
 CHECK(saved&&parts&&m->b.model==live.model&&!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 memcpy(saved,p,actor->view.size);
 for(unsigned i=0;i<model.part_count;i++)memcpy(parts+0x220*i,model.parts[i].bytes,0x220);
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);
 const float *rate=enemy->b.canonical_rate;
 const gh_game_camera identity=init->camera;
 gh_game_camera *old_camera=init->active_camera;
 gh_game_pl_camera camera={0};
 CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 gh_object_opacity_environment opacity={init,&camera,&player,1};
 balcony_partner_probe probe={.entry=entry};
 m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
 m->b.sound=balcony_partner_sound;m->b.sound_context=&probe;
 p[0x17c3]=(uint8_t)mirror;
 memcpy(p+0x16c0,&(float){10},4);
 memcpy(p+0x2f4,&(uint32_t){0x600},4);
 gh_actor_motion_call bind={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r+0xc0),
    word(r+0xc4),0,10,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 p[0x2f6]=1;
 /* Keep the sampled approach that delivered control to 213E48. */
 CHECK(sample_approach_before_choice(m));
 /* 213E48 is reachable even if 213C74 did not reset action 10600. */
 gh_enemy202_move chase={.stage=10,.pending_ai_pc=0x213710,.substate67_stage=79};
 /* Reject the changed sequence at the producer, before 213E48 can
  * call the selector. The same invocation can resume after repair. */
 const gh_game_mt before_chase = init->random;
 m->original_call.candidate_offset++;
 CHECK(gh_enemy202_move_00208be0(&chase,enemy,&player,elf,elf_size)&&
    chase.frontier==0x213710 && chase.substate67_stage == 79 &&
    !memcmp(&before_chase, &init->random, sizeof(before_chase)) && word(p+0x2f4)==0x10600);
 m->original_call.candidate_offset--;
 CHECK(!gh_enemy202_move_bind_opacity(&chase,&opacity));
 CHECK(!gh_enemy202_move_00208be0(&chase,enemy,&player,elf,elf_size)&&
    chase.original_returned&&!chase.frontier&&word(p+0x2f4)==0x1300);

 /* The leader is on the last sample when 2310AC calls 2705D8. */
 if(!mirror&&row==0x1ac){
    memcpy(p+0x2f4,&(uint32_t){0x4200},4);
    bind=(gh_actor_motion_call){0};
    CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r+0x1b8),
        word(r+0x1bc),0,5,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
    p[0x2f6]=1;p[0x1864]=0;memcpy(p+0x430,&(float){60},4);
    memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
    const float step=1;enemy->b.canonical_rate=&step;
    gh_enemy202_move leader={.stage=10,.pending_ai_pc=0x230f20,.substate67_stage=232};
    CHECK(!gh_enemy202_move_bind_opacity(&leader,&opacity));
    m->original_call.release_previous=0;
    CHECK(gh_enemy202_move_00208be0(&leader,enemy,&player,elf,elf_size)&&leader.frontier==0x2705d8&&
        leader.substate67_stage==233&&p[0x436]==1&&m->sequence_time==60);
    m->original_call.release_previous=1;
    p[0x3ac]^=1;
    CHECK(gh_enemy202_move_00208be0(&leader,enemy,&player,elf,elf_size)&&leader.frontier==0x2705d8);
    p[0x3ac]^=1;
    CHECK(!gh_enemy202_move_00208be0(&leader,enemy,&player,elf,elf_size)&&leader.original_returned&&
        word(p+0x2f4)==0x1300&&p[0x436]==1&&!probe.count);
    enemy->b.canonical_rate=rate;
 }
 const int high=row==0x138,guard=row==0x39c,seek=row==0x3b4;
 if(seek)memcpy(p+0x54c,&(float){10},4);
 const unsigned state=seek?0x7000:guard?0x01006900:high?0x1600:row==0xc0?0x600:row==0x3a4?0x26900:row==0x3ec?0x6c00:0x1500;
 memcpy(p+0x2f4,&state,4);
 bind=(gh_actor_motion_call){0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r+row),
    word(r+row+(row==0x6b8||(high&&mirror)?8:4)),seek?0x40000000u:0,seek?2:guard?3:10,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 p[0x2f6]=1;
 memcpy(p+0x430,&(float){seek?16:guard?7:high?33.6f:row==0x6b8?77:row==0x1ac?21:10},4);
 memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
 CHECK(!gh_actor_motion_sequence_002c7fd0(m,high?1.2f:1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    (word(p+0x3ac)&0xffff)==(seek?0x80:guard?0xc0:high?0x9c0:row==0x6b8?0xdc2:row==0x1ac?0x800:0));
 memcpy(p+0x2f4,&(uint32_t){0x6500},4);
 gh_enemy202_move move={.stage=10,.pending_ai_pc=0x2311a8};
 gh_actor_motion_call *call=&move.substate67_motion;
 for(unsigned bad=0;bad<(seek?8u:guard?7u:4u);bad++){
    if(!bad)m->original_call.candidate_offset++;
    if(bad==1)p[0x3ac]^=1;
    if(bad==2)p[0x6ec]=1;
    if(bad==3)m->b.borrowed_resource_snapshot_known=1;
    if(bad==4)m->original_call.release_previous=0;
    if(bad==5)m->original_call.blend_frames=10;
    if(bad==6)m->sequence_time++;
    if(bad==7)m->original_call.start_frame_bits=0;
    CHECK(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_size)&&
        move.frontier==0x2311a8&&!call->active&&!probe.count);
    if(!bad)m->original_call.candidate_offset--;
    if(bad==1)p[0x3ac]^=1;
    if(bad==2)p[0x6ec]=0;
    if(bad==3)m->b.borrowed_resource_snapshot_known=0;
    if(bad==4)m->original_call.release_previous=1;
    if(bad==5)m->original_call.blend_frames=seek?2:3;
    if(bad==6)m->sequence_time--;
    if(bad==7)m->original_call.start_frame_bits=0x40000000u;
 }
 enemy->b.canonical_rate=NULL;
 CHECK(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_size)&&
    move.frontier==0x2cba48&&probe.count==1&&word(p+0x2f4)==0x6500&&
    call->complete&&call->motion_offset==word(r+0x1c0)&&call->candidate_offset==word(r+0x1c4)&&
    call->blend_frames==10&&call->flags==2*mirror&&call->release_previous);
 m->original_call.blend_frames++;
 CHECK(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_size)&&
    move.frontier==0x2311a8&&probe.count==1);
 m->original_call.blend_frames--;
 CHECK(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_size)&&
    move.frontier==0x157c18&&probe.count==2&&word(p+0x2f4)==0x16500&&word(p+0x54c)==0x40000000);
 const float step=1;
 enemy->b.canonical_rate=&step;
 memcpy(p+0x430,&(float){m->motion.frames-1},4);
 CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
 CHECK(!gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_size)&&
    move.original_returned&&!move.frontier&&word(p+0x2f4)==0x1300&&probe.count==2&&
    !memcmp(&random,&init->random,sizeof(random)));
 enemy->b.canonical_rate=rate;
 init->camera=identity;init->active_camera=old_camera;
 *m=prior;*live.model=model;
 memcpy(p,saved,actor->view.size);
 for(unsigned i=0;i<model.part_count;i++)memcpy(model.parts[i].bytes,parts+0x220*i,0x220);
 free(parts);free(saved);
 return 0;
}

/* Registered EM04 MD0's real 518 C1 enters original 25BCC0. The
 * counter owns its subsequent 528 C1 after the pre-grab Take expires. */
typedef struct {
 gh_enemy_entry *entry;unsigned release_calls,sound_calls;int pause_release,pause_sound;
 unsigned death_primary,death_secondary;int pause_secondary,pause_sequence_release,last_kind;uint32_t last_mode;
} r103_escape_counter_probe;
static gh_actor_motion_status r103_escape_counter_release(void *opaque,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *pc)
{
 r103_escape_counter_probe *s=opaque;CHECK(actor&&actor->bytes==s->entry->object.view.bytes);
 ++s->release_calls;s->last_kind=kind;s->last_mode=mode;
 if(s->pause_release||(s->pause_secondary&&kind==9&&mode==2)||
    (s->pause_sequence_release&&kind!=1&&kind!=9)){
  *pc=0x306200;return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 const gh_actor_motion_status result=r103_md2_release(s->entry->b.effects,actor,kind,mode,pc);
 if(!result&&mode==2){if(kind==1)++s->death_primary;if(kind==9)++s->death_secondary;}
 return result;
}
static gh_actor_motion_status r103_escape_counter_sound(void *opaque,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 r103_escape_counter_probe *s=opaque;gh_sequence_sound_proof proof;
 CHECK(cue->model==&s->entry->initialize.model.model&&cue->actor==&cue->model->root&&
  cue->actor->bytes==s->entry->object.view.bytes&&
  gh_actor_motion_sequence_sound_proof(cue,&proof)&&proof.resource==s->entry->resource.bytes);
 ++s->sound_calls;*handle=0;*pc=0;
 if(s->pause_sound){s->pause_sound=0;*pc=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;}
 return GH_ACTOR_MOTION_OK;
}
static int check_r103_escape_counter_case(gh_enemy_ems *owner,const gh_enemy_actor_bindings *b,
 const uint8_t *elf,size_t elf_size,unsigned stamp,const uint8_t *core,size_t core_size,const gh_bundle *room,int lethal)
{
 gh_game_init_state *init=b->entry.init;gh_game_title_player *actor=NULL;
 gh_enemy_ems_live live={0};uint32_t handle=0,pc=0;
 CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&
  !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&
  live.enemy202&&gh_enemy_entry_model_is_r103_balcony(live.model));
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
 gh_actor_motion *m=&enemy->motion.motion;const gh_actor_motion old_motion=*m;
 const gh_actor_model old_model=*live.model;const gh_object_view resource=entry->resource;
 const gh_enemy_request request=entry->request;const gh_core_save_view save=entry->b.save;
 const gh_game_mt random=init->random;const float *rate=enemy->b.canonical_rate;
 const uint8_t wait_count=init->enemies[0x53e];if(lethal)init->enemies[0x53e]=0;
 uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size),*parts=malloc(0x220u*old_model.part_count);
 uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));
 /* This isolated counter runs without the frame tick which retires
  * emitters from earlier tests. Give it its own real CORE pool. */
 gh_game_effects *previous=entry->b.effects,*provider=calloc(1,sizeof(*provider));
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 CHECK(saved&&parts&&provider&&esp&&emit&&((const uint8_t *)entry->b.work)[0x5b1]<=1&&
  !gh_game_effects_initialize_00305a68(provider,esp,0x100180,emit,0x26060,core,core_size,room));
 entry->b.effects=provider;
 const gh_effect_create_bindings isolated={
  .storage={provider,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,provider},
  .work=entry->b.work,.random=&init->random,.model=live.model,.atan_coeff=enemy->b.atan_coeff};
 const gh_effect_create_bindings *effects=&isolated;
 memcpy(saved,p,actor->view.size);
 for(unsigned i=0;i<old_model.part_count;i++)memcpy(parts+0x220u*i,old_model.parts[i].bytes,0x220);
 const gh_game_camera camera_identity=init->camera;gh_game_camera *old_camera=init->active_camera;
 gh_game_pl_camera camera={0};CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player={0};
 CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x10a01},4);
 memcpy(raw+0x548,&(uint32_t){(1u<<16)|100},4);
 gh_object_opacity_environment opacity={init,&camera,&player,1};
 const float step=1;enemy->b.canonical_rate=&step;
 memset(init->heat,0,sizeof(init->heat));memcpy(init->heat,&(float){120},4);
 uint8_t initial_heat[sizeof(init->heat)],expected_heat[sizeof(init->heat)];
 memcpy(initial_heat,init->heat,sizeof(initial_heat));
 CHECK(!gh_game_heat_gain_002a9978(init,entry->b.work,entry->b.save,10,&pc));
 memcpy(expected_heat,init->heat,sizeof(expected_heat));memcpy(init->heat,initial_heat,sizeof(initial_heat));
 r103_escape_counter_probe probe={.entry=entry};
 m->b.effect=r103_escape_counter_release;m->b.context=&probe;
 m->b.sound=r103_escape_counter_sound;m->b.sound_context=&probe;
 memcpy(p+0x2f4,&(uint32_t){0x4d00},4);memcpy(p+0x570,&(uint16_t){0xffff},2);
 gh_actor_motion_call hold={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&hold,m,&m->b,word(resource.bytes+0x518),
  word(resource.bytes+0x51c),0,0,0,1)&&!gh_actor_motion_call_step_002a8578(&hold)&&hold.complete);
 p[0x2f6]=1;memcpy(p+0x430,&(float){20},4);memcpy(p+0x444,&step,4);memcpy(p+0x3a8,&step,4);
 int ended=0;CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
  m->sequence_time==20&&(word(p+0x3ac)&0xffff)==0x10);
 memcpy(p+0x2f4,&(uint32_t){0x01001d01},4);memset(p+0x568,0,2);
 const unsigned hp=lethal?44u:stamp==8?298u:322u;
 const unsigned hp_after=lethal?0u:hp-50u,counter_row=lethal?0x530u:0x528u;
 const unsigned attachment_index=lethal?0x59u:0x27u,attachment_count=lethal?10u:4u;
 memcpy(p+0x548,&(uint32_t){(hp<<16)|322u},4);
 memcpy(p+0x17ac,&(uint32_t){lethal?56u:stamp==8?310u:0u},4);memcpy(p+0x17b4,&(uint32_t){stamp==8?12u:0u},4);
 memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
 memcpy(p+0x618,&(float){7},4);memset(p+0x1734,0,4);memset(p+0x17cc,0,4);memset(p+0x1704,0,4);
 CHECK(gh_enemy_ems_begin_em27_escape(owner,handle,&actor->view,&player));
 memcpy(raw+0x2f4,&(uint32_t){0x00013900},4);memset(raw+0x56e,0,2);
 CHECK(gh_enemy_ems_em27_escape_motion(owner,handle,&player,NULL));
 const gh_actor_motion sampled=*m;uint8_t *held=malloc(actor->view.size);CHECK(held);memcpy(held,p,actor->view.size);
 const unsigned released=probe.release_calls;
 for(unsigned bad=0;bad<15;bad++){
  memcpy(p,held,actor->view.size);*m=sampled;*live.model=old_model;live.model->motion_owner=m;
  entry->request=request;entry->resource=resource;entry->initialize.model.occurrence=0;
  if(bad==0)m->original_call.release_previous=0;if(bad==1)m->original_call.candidate_offset++;
  if(bad==2)m->original_call.complete=0;if(bad==3)m->b.resource++;
  if(bad==4)m->b.borrowed_resource_handle=handle;if(bad==5)m->b.borrowed_resource_snapshot_known=1;
  if(bad==6)entry->resource.source.generation++;if(bad==7)entry->initialize.model.occurrence=1;
  if(bad==8)entry->request.object_kind=0x202;if(bad==9)entry->request.dependency_kind=0x203;
  if(bad==10)p[0x2f7]=0;if(bad==11)memcpy(p+0x568,&(uint16_t){1},2);
  if(bad==12)p[0x3ac]=0;if(bad==13)m->original_call.flags=2;
  if(bad==14){m->sequence_time=25;memcpy(p+0x41c,&(float){25},4);memcpy(p+0x430,&(float){26},4);}
  gh_enemy202_move denied={.stage=8,.dispatch_pc=0x24c0f0,.player_aux_698_known=1};
  CHECK(gh_enemy202_move_00208be0(&denied,enemy,&player,elf,elf_size)&&!denied.substate67_motion.active&&
   (word(p+0x548)>>16)==hp&&probe.release_calls==released&&!memcmp(initial_heat,init->heat,sizeof(initial_heat))&&
   !memcmp(&random,&init->random,sizeof(random)));
 }
 memcpy(p,held,actor->view.size);*m=sampled;*live.model=old_model;live.model->motion_owner=m;
 entry->request=request;entry->resource=resource;entry->initialize.model.occurrence=0;
 probe.pause_sound=1;enemy->b.canonical_rate=NULL;
 gh_enemy202_move move={.stage=8,.dispatch_pc=0x24c0f0,.player_aux_698_known=1};
 CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity)&&!gh_enemy202_move_bind_impact(&move,effects));
 /* The real hold has no old SEQ effects. Pause the next original
  * sample through an absent rate, after C1 and its preview have completed. */
 CHECK(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_size)&&move.frontier==0x157c18&&
  move.substate67_motion.complete&&move.pending_ai_pc==0x25bcc0&&move.substate67_stage==235&&
  m->original_call.release_previous&&m->motion.offset==word(resource.bytes+counter_row)&&
  r103_borrowed_sample(p)==0&&(word(p+0x548)>>16)==hp&&(word(p+0x568)&0xffffu)==(unsigned)lethal&&
  word(p+0x5f4)==1&&!memcmp(&random,&init->random,sizeof(random)));
 m->original_call.flags=2;
 CHECK(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_size)&&move.frontier==0x25bcc0&&
  (word(p+0x548)>>16)==hp&&r103_borrowed_sample(p)==0&&!memcmp(&random,&init->random,sizeof(random)));
 m->original_call.flags=0;enemy->b.canonical_rate=&step;
 gh_effect_view est;CHECK(!gh_effect_est_at_00306030(effects->storage.effects,0x58,attachment_index,&est)&&
  word(est.bytes+4)==attachment_count);
 gh_game_mt expected=random;uint32_t draw;
 for(unsigned i=0;i<attachment_count;i++)if(!est.bytes[16+i*0x2f0+0x28e])CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
 int result=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_size);
 if(result)fprintf(stderr,"R103 counter bind stamp%u pc%X stage%u phase%u\n",stamp,move.frontier,move.substate67_stage,move.state1_phase);
 CHECK(!result&&move.original_returned&&word(p+0x2f4)==0x01011d01&&m->original_call.release_previous&&
  m->motion.offset==word(resource.bytes+counter_row)&&m->sequence_time==0&&(word(p+0x548)>>16)==hp&&word(p+0x5f4)==1&&
  !memcmp(&expected,&init->random,sizeof(expected)));
 unsigned attachments=0;
 for(unsigned i=0;i<256;i++){
  gh_effect_emitter_view v;
  if(!gh_effect_create_emitter_at(effects->storage.effects,i,&v)&&v.actor==&actor->view&&
   word(v.payload+0x18c)==(attachment_index<<16|0x58u)){CHECK(gh_effect_player_attachment_emitter_is_bound(&v));attachments++;}
 }
 CHECK(attachments==attachment_count&&move.death_effect_create.complete&&move.death_effect_create.original_return&&
  move.death_effect_create.configuration_model==live.model&&move.death_effect_create.request.bank==0x58&&
  move.death_effect_create.request.index==attachment_index&&move.death_effect_create.configuration_nested_scale==word(p+0x114));
 /* The raw legacy API has no registered model and must remain closed.
  * The completed real Move above must use the typed model API instead. */
 gh_effect_create_call legacy={0};
 const gh_effect_create_request raw_counter={.bank=0x58,.index=attachment_index,.actor=&actor->view,.mode=0,.selector=-1};
 CHECK(gh_effect_create_actor_sequence_in_room_0014fb48(&legacy,&raw_counter,word(p+0x114),NULL)&&!legacy.active);
 for(unsigned bad=0;bad<8;bad++){
  const gh_actor_motion_invocation issued=m->original_call;gh_actor_model copied=*live.model;
  gh_title_player_view copied_actor=actor->view;
  gh_effect_create_request q={.bank=0x58,.index=bad==5?(lethal?0x27u:0x59u):attachment_index,.actor=bad==6?&copied_actor:&actor->view,
   .mode=0,.selector=-1};
  if(bad==0)m->original_call.release_previous=0;if(bad==1)m->original_call.candidate_offset++;
  if(bad==2)m->b.borrowed_resource_handle=handle;if(bad==3)entry->resource.source.generation++;
  if(bad==7)entry->resource.kind=0x202;
  gh_effect_create_call denied={0};
  CHECK(gh_effect_create_actor_sequence_model_0014fb48(&denied,&q,word(p+0x114),bad==4?&copied:live.model)&&
   !denied.active&&!memcmp(&expected,&init->random,sizeof(expected)));
  if(bad==0)CHECK(gh_enemy_counter_heat_002a9978(enemy,&pc)&&pc==0x2a9978&&
   !memcmp(initial_heat,init->heat,sizeof(initial_heat)));
  m->original_call=issued;m->b.borrowed_resource_handle=0;entry->resource=resource;
 }
 unsigned heat_retry=0,sound_retry=0;
 for(unsigned tick=0;tick<110&&word(p+0x2f4)==0x01011d01;tick++){
  move=(gh_enemy202_move){.stage=8,.dispatch_pc=0x24c0f0,.player_aux_698_known=1};
  CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity)&&!gh_enemy202_move_bind_impact(&move,effects));
  const int heat_fault=!heat_retry&&(word(p+0x3ac)&2u)&&word(p+0x5f4);
  if(heat_fault)entry->b.save.size=0;
  result=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_size);
  if(result&&move.frontier==0x2cba48){
   CHECK(!sound_retry++&&probe.sound_calls==1&&(word(p+0x548)>>16)==hp&&
    !memcmp(initial_heat,init->heat,sizeof(initial_heat))&&!memcmp(&expected,&init->random,sizeof(expected)));
   result=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_size);
  }
  if(heat_fault){
   CHECK(result&&move.frontier==0x2a9978&&move.substate67_stage==234&&(word(p+0x548)>>16)==hp_after&&
    !word(p+0x5f4)&&!memcmp(initial_heat,init->heat,sizeof(initial_heat)));
   entry->b.save=save;
   m->original_call.release_previous=0;
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_size)&&move.frontier==0x25bcc0&&
    (word(p+0x548)>>16)==hp_after&&!memcmp(initial_heat,init->heat,sizeof(initial_heat)));
   m->original_call.release_previous=1;heat_retry++;
   result=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_size);
  }
  if(result)fprintf(stderr,"R103 counter frame stamp%u tick%u pc%X stage%u time%f\n",stamp,tick,move.frontier,move.substate67_stage,m->sequence_time);
  CHECK(!result&&move.original_returned&&!memcmp(&expected,&init->random,sizeof(expected))&&
   (word(raw+0x548)>>16)==1&&!memcmp(heat_retry?expected_heat:initial_heat,init->heat,sizeof(initial_heat)));
 }
 CHECK(word(p+0x2f4)==(lethal?0x202u:0xd01u)&&m->sequence_time==95&&p[0x436]&&
  (word(p+0x3ac)&0xffffu)==(lethal?8u:0x208u)&&
  (word(p+0x548)>>16)==hp_after&&!word(p+0x5f4)&&heat_retry==1&&sound_retry==1&&probe.sound_calls==6&&
  word(p+0x17ac)==(lethal?56u:stamp==8?310u:0u)&&word(p+0x17b4)==(stamp==8?12u:0u));
 if(lethal){
  CHECK(stamp==8&&m->motion.frames==96&&m->motion.offset==word(resource.bytes+0x530)&&
   m->sequence_offset==word(resource.bytes+0x534)&&m->sequence_time==95&&word(p+0x41c)==0x42be0000u&&
   word(p+0x430)==0x42be0000u&&(word(p+0x568)&0xffffu)==1&&!word(p+0x5f4)&&
   word(p+0x17ac)==56&&word(p+0x17b4)==12&&!word(p+0x698)&&!init->enemies[0x53e]);
  /* Component boundary is the terminal output of the real530 flow above.
   * Earlier balcony_lethal_ledger accepts zero/small savedHP; it must not
   * admit a counterfeit530 terminal certificate through that older route. */
  const gh_actor_motion terminal=*m;memcpy(held,p,actor->view.size);
  uint8_t *unchanged=malloc(actor->view.size);CHECK(unchanged);
  const gh_game_mt death_random=init->random;
  const unsigned old_release=probe.release_calls,old_sound=probe.sound_calls;
  for(unsigned bad=0;bad<17;bad++){
   memcpy(p,held,actor->view.size);*m=terminal;entry->resource=resource;entry->initialize.model.occurrence=0;
   if(!bad)memset(p+0x17ac,0,4);if(bad==1)memcpy(p+0x17ac,&(uint32_t){12},4);
   if(bad==2)memcpy(p+0x17ac,&(uint32_t){63},4);if(bad==3)p[0x17b4]=13;
   if(bad==4)memset(p+0x568,0,2);if(bad==5)memcpy(p+0x5f4,&(uint32_t){1},4);
   if(bad==6)p[0x3ad]^=2;if(bad==7)m->sequence_offset++;
   if(bad==8)m->original_call.candidate_offset++;if(bad==9)m->original_call.release_previous=0;
   if(bad==10)entry->resource.source.generation++;if(bad==11)entry->initialize.model.occurrence=1;
   if(bad==12)p[0x436]=0;
   if(bad==13){m->sequence_time=94;memcpy(p+0x41c,&(float){94},4);memcpy(p+0x430,&(float){94},4);}
   if(bad==14)m->b.borrowed_resource_snapshot_known=1;if(bad==15)p[0x2f5]=1;
   if(bad==16)m->original_call.blend_frames=3;
   memcpy(unchanged,p,actor->view.size);
   gh_enemy202_move denied={.stage=8,.dispatch_pc=0x25e600};
   CHECK(!gh_enemy202_move_bind_opacity(&denied,&opacity)&&!gh_enemy202_move_bind_impact(&denied,effects));
   for(unsigned retry=0;retry<2;retry++)CHECK(gh_enemy202_move_00208be0(&denied,enemy,&player,elf,elf_size)&&
    denied.frontier==0x25e600&&!denied.death_phase&&!denied.death_fade_phase&&
    !memcmp(unchanged,p,actor->view.size)&&probe.release_calls==old_release&&probe.sound_calls==old_sound&&
    !memcmp(expected_heat,init->heat,sizeof(expected_heat))&&!memcmp(&death_random,&init->random,sizeof(death_random)));
  }
  memcpy(p,held,actor->view.size);*m=terminal;entry->resource=resource;entry->initialize.model.occurrence=0;
  gh_enemy202_move death={.stage=8,.dispatch_pc=0x25e600};
  CHECK(!gh_enemy202_move_bind_opacity(&death,&opacity)&&!gh_enemy202_move_bind_impact(&death,effects));
  const unsigned primary=probe.death_primary,secondary=probe.death_secondary;
  probe.pause_release=1;
  CHECK(gh_enemy202_move_00208be0(&death,enemy,&player,elf,elf_size)&&death.frontier==0x306200&&
   death.pending_ai_pc==0x25f1f0&&death.death_phase==1&&death.death_fade_phase==1&&
   probe.last_kind==1&&probe.last_mode==2&&probe.death_primary==primary&&probe.death_secondary==secondary&&
   word(p+0x2f4)==0x202&&word(p+0x54c)==0x40400000u&&p[0x617]==1&&
   (word(p+0x16d0)&0x30000u)==0x30000u&&(word(p+0x250)&0x10000u));
  memcpy(unchanged,p,actor->view.size);
  CHECK(gh_enemy202_move_00208be0(&death,enemy,&player,elf,elf_size)&&death.frontier==0x306200&&
   death.death_fade_phase==1&&!memcmp(unchanged,p,actor->view.size)&&probe.death_primary==primary&&
   probe.death_secondary==secondary&&!memcmp(expected_heat,init->heat,sizeof(expected_heat))&&
   !memcmp(&death_random,&init->random,sizeof(death_random)));
  probe.pause_release=0;probe.pause_secondary=1;
  for(unsigned retry=0;retry<2;retry++)CHECK(gh_enemy202_move_00208be0(&death,enemy,&player,elf,elf_size)&&
   death.frontier==0x306200&&death.death_fade_phase==2&&probe.last_kind==9&&probe.last_mode==2&&
   probe.death_primary==primary+1&&probe.death_secondary==secondary&&!memcmp(unchanged,p,actor->view.size)&&
   !(word(p+0x548)>>16)&&word(p+0x17ac)==56&&word(p+0x17b4)==12&&
   !memcmp(expected_heat,init->heat,sizeof(expected_heat))&&!memcmp(&death_random,&init->random,sizeof(death_random)));
  /* Resume9/2 once and stop at the next real stored SEQ handle release.
   * This proves both calls completed before2A84A8, without inventing a
   * downstream item factory or bypassing the ten actual58:59 attachments. */
  probe.pause_secondary=0;probe.pause_sequence_release=1;
  for(unsigned retry=0;retry<2;retry++)CHECK(gh_enemy202_move_00208be0(&death,enemy,&player,elf,elf_size)&&
   death.frontier==0x306200&&death.death_fade_phase==3&&death.substate67_motion.active&&
   !death.substate67_motion.complete&&death.substate67_motion.release_previous&&
   probe.last_kind!=1&&probe.last_kind!=9&&probe.last_mode==2&&
   probe.death_primary==primary+1&&probe.death_secondary==secondary+1&&
   !(word(p+0x548)>>16)&&word(p+0x17ac)==56&&word(p+0x17b4)==12&&
   probe.sound_calls==old_sound&&!memcmp(expected_heat,init->heat,sizeof(expected_heat))&&
   !memcmp(&death_random,&init->random,sizeof(death_random)));
  probe.pause_sequence_release=0;free(unchanged);
 }
 CHECK(!r103_md2_release(entry->b.effects,&actor->view,0,2,&pc));
 gh_enemy_ems_end_em27_escape(owner,&player);
 memcpy(init->heat,heat,sizeof(heat));init->camera=camera_identity;init->active_camera=old_camera;
 enemy->b.canonical_rate=rate;entry->b.save=save;
 *m=old_motion;*live.model=old_model;memcpy(p,saved,actor->view.size);
 for(unsigned i=0;i<old_model.part_count;i++)memcpy(old_model.parts[i].bytes,parts+0x220u*i,0x220);
 /* Original effect initialization consumes the documented seeds. Restore
  * this independent fixture's stream before other original callers run. */
 entry->b.effects=previous;gh_effect_create_forget_on_owner_destroy(provider);free(provider);free(esp);free(emit);
 init->random=random;init->enemies[0x53e]=wait_count;free(held);free(parts);free(saved);
 printf("PASS registered R103 stamp%u original1D/25BCC0 actual518->%X C1, %u real58:%X attachments, singleHIT50/Heat10, retries, counter terminal%s, retainedTake unchanged\n",stamp,counter_row,attachment_count,attachment_index,lethal?"0202 to25F1F0 with17 immutable denials":"0D");
 return 0;
}

/* Keep both original nonlethal stamp cases, then reuse the same producer,
 * attachments, clock and retry checks for the lethal stamp8 counter. */
static int check_r103_escape_counter(gh_enemy_ems *owner,const gh_enemy_actor_bindings *b,
 const uint8_t *elf,size_t elf_size,unsigned stamp,const uint8_t *core,size_t core_size,const gh_bundle *room)
{
 CHECK(!check_r103_escape_counter_case(owner,b,elf,elf_size,stamp,core,core_size,room,0));
 if(stamp==8)CHECK(!check_r103_escape_counter_case(owner,b,elf,elf_size,stamp,core,core_size,room,1));
 return 0;
}
