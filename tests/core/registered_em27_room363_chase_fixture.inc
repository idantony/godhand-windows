/* Reuse the genuine exchanged factory + runtime363 pickup in the attack
 * fixture. No second resource/registry setup and no enemy-wrapper casts. */
static int check_registered_em27_room363_chase(gh_enemy_actor *enemy,gh_om_object *weapon,
 gh_game_title_player *player,const gh_scene_nearcheck *navigation,
 const gh_object_opacity_environment *opacity,const gh_effect_create_bindings *effects,const uint8_t *elf,size_t elf_size)
{
 gh_actor_motion *motion=&enemy->motion.motion;gh_game_init_state *init=enemy->b.entry.init;
 uint8_t *p=enemy->entry.object.view.bytes;const size_t bytes=enemy->entry.object.view.size;
 uint8_t *saved=malloc(bytes);CHECK(saved);memcpy(saved,p,bytes);
 const gh_actor_motion saved_motion=*motion;const gh_game_mt random=init->random;
 const gh_enemy_timers timers=enemy->timers;const gh_object_source_witness source=weapon->resource.source;
 const uint8_t published=enemy->entry.published;float player_position[3];memcpy(player_position,player->view.alias_f0,12);
 for(unsigned approach=0;approach<=1;approach++)for(unsigned trial=0;trial<7;trial++){
  init->random=random;
  const unsigned row=approach?0x4b8:0x45c;
  memcpy(p,saved,bytes);*motion=saved_motion;enemy->timers=timers;weapon->resource.source=source;enemy->entry.published=published;
  memcpy(p+0x2f4,&(uint32_t){approach?0x600:0x700},4);memcpy(p+0x16d8,&(uint32_t){approach?0:100},4);
  memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
  memcpy(p+0x5a8,&(float){1},4);memcpy(p+0x618,&(float){approach?25:4},4);
  memset(p+0x6ec,0,4);memset(p+0x16c0,0,4);memset(p+0x1734,0,4);memset(p+0x17cc,0,4);
  float target[3];memcpy(target,enemy->entry.object.view.alias_f0,12);target[2]+=approach?5:2;
  memcpy(player->view.alias_f0,target,12);memcpy(p+0x16a0,target,12);
  if(trial==1)enemy->timers.room_weapon_stage=4;
  if(trial==2)enemy->timers.room_weapon_handle++;
  if(trial==3)weapon->resource.source.generation++;
  if(trial==4)enemy->entry.published=0;
  if(trial==5)p[0x17c3]^=1;
  if(trial==6)memcpy(p+0x6ec,&(uint32_t){1},4);
  gh_enemy202_move move={0};
  CHECK(!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy202_move_bind_navigation(&move,navigation)&&
    !gh_enemy202_move_bind_player_aux_698(&move,NULL)&&!gh_enemy202_move_bind_impact(&move,effects));
  move.stage=10;
  const gh_game_mt before=init->random;
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  if(trial){CHECK(status&&!move.substate67_motion.active&&!memcmp(&before,&init->random,sizeof(before)));continue;}
  if(status)fprintf(stderr,"EM27 chase status%u pc%08X stage%u handler%u\n",status,move.frontier,move.stage,move.substate67_stage);
  gh_game_mt expected=before;uint32_t draw;
  if(approach)CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&word(p+0x5f4)==120+draw%60u);
  CHECK(!status&&move.original_returned&&move.pending_ai_pc==(approach?0x213710:0x213ea8)&&p[0x2f6]==1&&
    move.substate67_motion.complete&&move.substate67_motion.release_previous&&
    move.substate67_motion.motion_offset==word(enemy->entry.resource.bytes+row)&&
    move.substate67_motion.candidate_offset==word(enemy->entry.resource.bytes+row+4)&&
    move.substate67_motion.blend_frames==10&&!memcmp(&expected,&init->random,sizeof(before)));
  const gh_actor_motion_invocation issued=motion->original_call;
  motion->original_call.release_previous=0;gh_enemy202_move retry={0};
  CHECK(!gh_enemy202_move_bind_opacity(&retry,opacity)&&!gh_enemy202_move_bind_navigation(&retry,navigation)&&
    !gh_enemy202_move_bind_player_aux_698(&retry,NULL)&&!gh_enemy202_move_bind_impact(&retry,effects));
  retry.stage=10;
  CHECK(gh_enemy202_move_00208be0(&retry,enemy,&player->view,elf,elf_size)&&retry.frontier==(approach?0x213a58:0x2140e8)&&
    !memcmp(&expected,&init->random,sizeof(before)));
  motion->original_call=issued;retry=(gh_enemy202_move){0};
  CHECK(!gh_enemy202_move_bind_opacity(&retry,opacity)&&!gh_enemy202_move_bind_navigation(&retry,navigation)&&
    !gh_enemy202_move_bind_player_aux_698(&retry,NULL)&&!gh_enemy202_move_bind_impact(&retry,effects));
  retry.stage=10;
  CHECK(!gh_enemy202_move_00208be0(&retry,enemy,&player->view,elf,elf_size)&&retry.original_returned&&
    !retry.substate67_motion.active&&motion->original_call.motion_offset==issued.motion_offset&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  if(approach){
   /* At rank three the first comparison is strict. Crossing it runs
    * 2705D8 and 262AA8 in the same update on the already issued walk. */
   memcpy(p+0x16d8,&(uint32_t){3},4);p[0x1864]=0;
   for(unsigned inside=0;inside<2;inside++){
    memcpy(p+0x618,&(float){inside?48.0f:49.0f},4);
    gh_enemy202_move tail={0};
    CHECK(!gh_enemy202_move_bind_opacity(&tail,opacity)&&!gh_enemy202_move_bind_navigation(&tail,navigation)&&
     !gh_enemy202_move_bind_player_aux_698(&tail,NULL)&&!gh_enemy202_move_bind_impact(&tail,effects));
    tail.stage=10;
    const unsigned remaining=word(p+0x5f0);
    status=gh_enemy202_move_00208be0(&tail,enemy,&player->view,elf,elf_size);
    if(status)fprintf(stderr,"attached walk tail pc%X substage%u action%X\n",
        tail.frontier,tail.substate67_stage,word(p+0x2f4));
    CHECK(!status&&tail.original_returned&&tail.pending_ai_pc==0x213710&&
      word(p+0x2f4)==(inside?0u:0x10600u)&&word(p+0x5f0)+1==remaining&&
      !tail.substate67_motion.active&&motion->original_call.motion_offset==issued.motion_offset&&
      !memcmp(&expected,&init->random,sizeof(expected)));
   }
  }
 }
 init->random=random;
 /* The turn, pursuit and sidestep tails all need the original release flag.
  * At squared distance 25 the armed selector must not draw from MT. */
 const uint32_t yaw=word(player->view.bytes+0x104);
 for(unsigned path=0;path<4;path++)for(unsigned side=0;side<2;side++){
  const int reset=path==3;
  const unsigned mode=reset?0:path;
  const uint32_t action=mode==0?0x10800:mode==1?0x10700:0x10900;
  const unsigned variant=mode==2?side^(saved[0x17c3]!=0):mode==1?side:0;
  memcpy(p,saved,bytes);*motion=saved_motion;enemy->timers=timers;
  weapon->resource.source=source;enemy->entry.published=published;
  memcpy(p+0x2f4,&(uint32_t){action|(variant<<24)},4);memset(p+0x16d8,0,4);
  memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000001},4);
  memcpy(p+0x5a8,&(float){1},4);memcpy(p+0x618,&(float){25},4);
  memset(p+0x104,0,4);memset(p+0x16c0,0,4);memset(p+0x1734,0,4);memset(p+0x17cc,0,4);
  memset(p+0x1864,0,8);memset(p+0x16dc,0,4);
  float target[3];memcpy(target,enemy->entry.object.view.alias_f0,12);target[2]+=5;
  memcpy(player->view.alias_f0,target,12);memcpy(p+0x1690,target,12);memcpy(p+0x16a0,target,12);
  memcpy(player->view.bytes+0x104,&(uint32_t){0x40490fdb},4);
  const size_t row=mode==0?(side?0xe4:0xdc):mode==1?0x45c:(side?0x46c:0x464);const uint8_t *r=enemy->entry.resource.bytes;
  gh_actor_motion_call turn={0};
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&turn,motion,&motion->b,
    word(r+row),word(r+row+4),0,mode?10:5,p[0x17c3]?2:0,1)&&!gh_actor_motion_call_step_002a8578(&turn));
  if(reset){
   uint32_t pc=0;int ended=0;
   memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
   memcpy(p+0x430,&(float){10},4);
   const int result=gh_actor_motion_step_00157c18(motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
   if(result||!ended)fprintf(stderr,"turn step status%d pc%X t%g dt%g ended%d\n",
     result,pc,motion->sequence_time,motion->step_dt,ended);
   CHECK(!result&&ended&&motion->sequence_time==10&&p[0x436]==1);
   memset(p+0x2f4,0,4);
  }
  const gh_actor_motion_invocation issued=motion->original_call;
  for(int trial=reset?-1:0;trial<3;trial++){
   if(reset)p[0x436]=trial>=0;
   motion->original_call=issued;
   if(trial==0)motion->original_call.release_previous=0;
   if(trial==1)motion->original_call.candidate_offset++;
   gh_enemy202_move move={0};
   CHECK(!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy202_move_bind_navigation(&move,navigation)&&
     !gh_enemy202_move_bind_player_aux_698(&move,NULL)&&!gh_enemy202_move_bind_impact(&move,effects));
   move.stage=10;move.pending_ai_pc=mode==0?0x214298:mode==1?0x213ea8:0x2147d0;
   move.substate67_stage=mode==0?59:mode==1?209:109;
   const gh_game_mt before=init->random;
   gh_actor_motion_status rc=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
   if((trial==2&&rc)||(trial<2&&move.frontier!=(mode==1?0x2140e8:0x263560)))
    fprintf(stderr,"EM27 approach path%u side%u trial%d pc%X stage%u action%X\n",
     path,side,trial,move.frontier,move.substate67_stage,word(p+0x2f4));
   if(trial<2){CHECK(rc&&move.frontier==(mode==1?0x2140e8:0x263560));}
   else CHECK(!rc&&move.original_returned&&word(p+0x2f4)==(reset?0:(action|(variant<<24))));
   CHECK(!memcmp(&before,&init->random,sizeof(before))&&!move.substate67_motion.active);
  }
 }
 memcpy(player->view.bytes+0x104,&yaw,4);
 memcpy(p,saved,bytes);free(saved);*motion=saved_motion;enemy->timers=timers;weapon->resource.source=source;
 enemy->entry.published=published;init->random=random;memcpy(player->view.alias_f0,player_position,12);
 puts("PASS registered EM27/OM363 chase 45C and approach 4B8, owner rejects, two samples and exact MT");return 0;
}

/* R102 idle-to-chase and the incoming kick after a drop.
 * The caller already owns live R102 camera/PFD/effects and a genuinely
 * acquired then released OM363. No registry/publication flag is fabricated. */
typedef struct {const gh_effect_release_bindings *storage;unsigned pauses,calls,commits;} east98_release_probe;
static gh_actor_motion_status east98_release(void *opaque,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *pc)
{
 east98_release_probe *p=opaque;++p->calls;
 if(p->pauses){--p->pauses;*pc=0x306200;return GH_ACTOR_MOTION_UNSUPPORTED;}
 unsigned slot=0;
 if(gh_game_effect_release_00306200(p->storage,actor,kind,mode,pc,&slot))return GH_ACTOR_MOTION_UNSUPPORTED;
 ++p->commits;return GH_ACTOR_MOTION_OK;
}

static int check_east98_plain_approach(gh_enemy_actor *released,gh_game_title_player *player,
 gh_room_state *room,const uint8_t *elf,size_t elf_size,const gh_object_opacity_environment *opacity,
 const gh_scene_nearcheck *navigation,const gh_effect_create_bindings *fx)
{
 gh_enemy_actor_bindings b=released->b;gh_game_init_state *init=b.entry.init;
 uint8_t saved_player[GH_TITLE_PLAYER_BYTES];memcpy(saved_player,player->view.bytes,sizeof(saved_player));
 memcpy(player->view.bytes+0x54a,&(uint16_t){21},2);
 gh_enemy_request request={0};uint32_t pc=0;unsigned i;
 for(i=0;i<64;i++){
  int spawn=0;int16_t hp=0;
  CHECK(!gh_enemy_request_from_room_00294ca0(room,i,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&request,&spawn,&hp,&pc));
  if(spawn&&request.entry_number==3)break;
 }
 CHECK(i<64&&request.object_kind==0x202&&request.dependency_kind==0x200&&!request.dependency_flags);
 gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));CHECK(enemy);gh_game_title_player *original=NULL;
 CHECK(!gh_enemy_actor_enter_002905d0(enemy,&b,&request,0,0,&original)&&original==&enemy->entry.object&&
  enemy->entry.published&&word(enemy->entry.object.view.bytes+0x564)==0x200&&
  gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model));
 enemy->b.actors=released->b.actors;
 gh_actor_motion *m=&enemy->motion.motion;const gh_object_view resource=enemy->entry.resource;
 gh_actor_motion_bindings mb=m->b;gh_motion_ik_globals ik={0};
 CHECK(!gh_motion_ik_globals_from_elf(&ik,elf,elf_size));mb.ik_globals=&ik;
 const size_t bytes=enemy->entry.object.view.size;uint8_t *e=enemy->entry.object.view.bytes;
 uint8_t *baseline=malloc(bytes),*before=malloc(bytes);CHECK(baseline&&before);memcpy(baseline,e,bytes);
 const gh_enemy_request saved_request=enemy->entry.request;const gh_game_mt saved_rng=init->random;
 const float rate=1;enemy->b.canonical_rate=&rate;
 east98_release_probe release={.storage=&fx->storage};
 gh_effect_create_bindings owned_fx=*fx;owned_fx.model=&enemy->entry.initialize.model.model;
 for(unsigned mirror=0;mirror<2;mirror++){
  memcpy(e,baseline,bytes);e[0x17c3]=(uint8_t)mirror;
  /* Bind idle before the selector publishes slow walk. */
  memset(e+0x2f4,0,4);memcpy(e+0x5a8,&rate,4);
  memcpy(e+0x54a,&(uint16_t){14},2);memcpy(e+0x16d0,&(uint32_t){0x04200402},4);
  memcpy(e+0x16d4,&(uint32_t){0x08000000},4);memset(e+0x6ec,0,4);
  memcpy(e+0x618,&(float){100},4);memcpy(e+0x16c0,&rate,4);
  memset(e+0x1734,0,4);memset(e+0x17cc,0,4);memset(e+0x770,0,4);
  float target[3];memcpy(target,enemy->entry.object.view.alias_f0,12);target[2]+=10;
  memcpy(e+0x16a0,target,12);memset(e+0x104,0,4);
  release=(east98_release_probe){.storage=&fx->storage};mb.effect=east98_release;mb.context=&release;
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};enemy->entry.initialize.model.model.motion_owner=m;
  gh_actor_motion_call idle={0};
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&idle,m,&mb,
   word(resource.bytes+0x98),word(resource.bytes+0x9c),0,10,2u*mirror,1)&&
   !gh_actor_motion_call_step_002a8578(&idle)&&idle.complete&&m->original_call.complete);
  memcpy(e+0x2f4,&(uint32_t){0x500},4);
  /* Make the actor's separate effect slot request an actual 306200
   * scan on release, even though this idle has no SEQ handles. */
  memset(e+0x570,0,8);
  const gh_actor_motion bound=*m;memcpy(before,e,bytes);
  gh_game_mt_seed_0030f2b0(&init->random,91);const gh_game_mt initial=init->random;
  for(unsigned bad=0;bad<7;bad++){
   memcpy(e,before,bytes);*m=bound;enemy->entry.resource=resource;enemy->entry.request=saved_request;
   if(bad==0)e[0x17c3]=2;
   if(bad==1)e[0x2f7]=1;
   if(bad==2)memcpy(e+0x6ec,&(uint32_t){1},4);
   if(bad==3)enemy->entry.resource.source.generation++;
   if(bad==4)enemy->entry.request.entry_number++;
   if(bad==5)m->b.resource_bytes--;
   if(bad==6)m->b.borrowed_resource_handle=1;
   uint8_t *denied=malloc(bytes);CHECK(denied);memcpy(denied,e,bytes);
   gh_enemy202_move move={.stage=10,.pending_ai_pc=0x2130c8};
   const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
   if(!status||move.substate67_motion.active)fprintf(stderr,"east98 invalid case%u pc%X stage%u\n",bad,move.frontier,move.substate67_stage);
   CHECK(status&&!move.substate67_motion.active&&!memcmp(denied,e,bytes)&&!memcmp(&initial,&init->random,sizeof(initial)));
   free(denied);
  }
  memcpy(e,before,bytes);*m=bound;enemy->entry.resource=resource;enemy->entry.request=saved_request;
  release.pauses=2;release.calls=release.commits=0;
  gh_enemy202_move move={0};
  CHECK(!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy202_move_bind_navigation(&move,navigation)&&
    !gh_enemy202_move_bind_player_aux_698(&move,NULL)&&!gh_enemy202_move_bind_impact(&move,&owned_fx));
  move.stage=10;move.pending_ai_pc=0x2130c8;
  for(unsigned retry=0;retry<2;retry++){
   const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
   if(move.frontier!=0x306200)fprintf(stderr,"east98 retry%u pc%X stage%u pending%u calls%u\n",retry,move.frontier,move.substate67_stage,move.substate67_motion.pending,release.calls);
   CHECK(status&&move.frontier==0x306200&&move.substate67_motion.pending&&!memcmp(&initial,&init->random,sizeof(initial))&&
    !memcmp(before,e,bytes)&&!release.commits&&release.calls==retry+1);
  }
  gh_game_mt expected=initial;uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  const gh_actor_motion_status result=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  if(result)fprintf(stderr,"east98 approach mirror%u pc%X stage%u state%X\n",mirror,move.frontier,move.substate67_stage,word(e+0x2f4));
  CHECK(!result&&move.original_returned&&move.substate67_motion.complete&&release.commits==1&&
   m->motion.offset==word(resource.bytes+0xb0)&&m->sequence_offset==word(resource.bytes+0xb4)&&
   m->flags==2u*mirror&&m->blend_frames==10&&m->original_call.release_previous&&
   word(e+0x5f4)==120+draw%60u&&word(e+0x2f4)==0x1300&&death_half(e+0x54a)==14&&
   !memcmp(&expected,&init->random,sizeof(expected)));
 }
 CHECK(!gh_enemy_actor_shutdown_native(enemy));free(enemy);free(baseline);free(before);init->random=saved_rng;
 memcpy(player->view.bytes,saved_player,sizeof(saved_player));
 puts("PASS R102 actual EMS stamp3 mirrored98->B0 full approach, real camera/PFD/effect release, two retries, exact timer/MT, seven ownership negatives");
 return 0;
}

/* 21FC4C sees the outgoing interval after 260B30. The unarmed 19C
 * jab still owns its 1A0 sample after 258290 detached the OM363. */
static int check_released_short_followup(gh_enemy_actor *enemy,gh_game_title_player *player,
 const gh_scene_nearcheck *navigation,const gh_object_opacity_environment *opacity,
 const gh_effect_create_bindings *effects,const uint8_t *elf,size_t elf_size)
{
 gh_enemy_entry *entry=&enemy->entry;gh_game_init_state *init=entry->b.init;
 gh_actor_motion *m=&enemy->motion.motion;const gh_actor_motion original=*m;
 gh_actor_model *model=&entry->initialize.model.model;const gh_actor_model old_model=*model;
 const gh_enemy_timers timers=enemy->timers;const gh_game_mt random=init->random;
 uint8_t *p=entry->object.view.bytes,*a=player->view.bytes,*score=entry->b.save.bytes+0x1c;
 const size_t size=entry->object.view.size;const uint16_t saved_score=death_half(score);
 uint8_t *base=malloc(size),*parts=malloc(0x220u*model->parts_allocated),pl[GH_TITLE_PLAYER_BYTES],heat[sizeof(init->heat)];
 CHECK(base&&parts&&gh_enemy_em27_unarmed_exchange(enemy)&&word(p+0x16c4)==8);
 memcpy(base,p,size);memcpy(pl,a,sizeof(pl));memcpy(heat,init->heat,sizeof(heat));
 for(unsigned i=0;i<model->parts_allocated;i++)memcpy(parts+0x220u*i,model->parts[i].bytes,0x220);
 memcpy(score,&(uint16_t){3000},2);memset(init->heat,0,sizeof(init->heat));
 for(unsigned side=0;side<2;side++)for(unsigned trial=0;trial<8;trial++){
  memcpy(p,base,size);memcpy(a,pl,sizeof(pl));*m=original;enemy->timers=timers;*model=old_model;init->random=random;
  for(unsigned i=0;i<model->parts_allocated;i++)memcpy(model->parts[i].bytes,parts+0x220u*i,0x220);
  memcpy(p+0x2f4,&(uint32_t){0x11500},4);memcpy(p+0x16d0,&(uint32_t){0x04200002},4);
  memcpy(p+0x16d4,&(uint32_t){0x08000400},4);memcpy(p+0x54a,&(uint16_t){82},2);
  memcpy(p+0x5a8,&(float){1},4);memcpy(p+0x5f4,&(uint32_t){1},4);memset(p+0x5fc,0,4);
  memset(p+0x17cc,0,4);memset(p+0x1734,0,4);memset(p+0x1870,0,40);p[0x1864]=0;p[0x17c3]=(uint8_t)side;
  memcpy(a+0x15f4,&(uint32_t){0x1000},4);
  gh_actor_motion_call bind={0};uint32_t pc=0;int ended=0;
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(entry->resource.bytes+0x19c),
        word(entry->resource.bytes+0x1a0),0,10,2u*side,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  memcpy(p+0x3a8,&(float){1},4);memcpy(p+0x430,&(float){31},4);
  CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
        m->sequence_time==31&&death_half(p+0x3ac)==0x10);
  if(trial==0)m->original_call.release_previous=0;
  if(trial==1)m->original_call.candidate_offset+=4;
  if(trial==2)m->b.borrowed_resource_handle=1;
  if(trial==3)m->original_call.blend_frames=m->blend_frames=3;
  if(trial==4)enemy->timers.room_weapon_drop_stage=1;
  if(trial==5)m->sequence_pending=1;
  if(trial==6)m->sequence_time=1;
  gh_enemy202_move move={0};
  CHECK(!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy202_move_bind_navigation(&move,navigation)&&
    !gh_enemy202_move_bind_player_aux_698(&move,NULL)&&!gh_enemy202_move_bind_impact(&move,effects));
  move.stage=10;move.pending_ai_pc=0x21a538;move.substate67_stage=166;
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  if((!status)!=(trial==7))fprintf(stderr,"east19C trial%u status%u pc%X action%X stage%u\n",
      trial,status,move.frontier,word(p+0x2f4),move.substate67_stage);
  CHECK(!memcmp(&init->random,&random,sizeof(random)));
  if(trial<7){
   CHECK(status&&word(p+0x2f4)==0x11500&&!word(p+0x1874)&&!word(p+0x1888)&&
     (move.frontier==0x21f8f8||move.frontier==0x21a538));continue;
  }
  CHECK(!status&&move.original_returned&&word(p+0x2f4)==0x6c00);
  for(unsigned i=0x1870;i<=0x1884;i+=0x14)
   CHECK(!word(p+i)&&word(p+i+4)==15&&word(p+i+8)==0x3d&&word(p+i+12)==UINT32_MAX&&!death_half(p+i+16));
  CHECK(!gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&
    word(p+0x2f4)==0x6c00&&!memcmp(&init->random,&random,sizeof(random)));
 }
 memcpy(p,base,size);memcpy(a,pl,sizeof(pl));*m=original;enemy->timers=timers;*model=old_model;init->random=random;
 for(unsigned i=0;i<model->parts_allocated;i++)memcpy(model->parts[i].bytes,parts+0x220u*i,0x220);
 memcpy(score,&saved_score,2);memcpy(init->heat,heat,sizeof(heat));free(parts);free(base);
 puts("PASS R102 released 19C/1A0 sample31 both sides, timed Give15 pair, 21FC4C activation, stale owners and retry");
 return 0;
}

static int check_east98_released_take(gh_enemy_actor *enemy,gh_game_title_player *player,
 const gh_hitarea_object give[5],gh_hitarea_frame *ledger,const gh_hitarea_frame_bindings *lb,unsigned post_stun)
{
 uint8_t *e=enemy->entry.object.view.bytes,*p=player->view.bytes;gh_game_init_state *init=enemy->entry.b.init;
 CHECK(word(e+0x16c4)==8&&gh_enemy_em27_unarmed_exchange(enemy)&&enemy->b.actors);
 const size_t bytes=enemy->entry.object.view.size;uint8_t *base=malloc(bytes),*before=malloc(bytes);CHECK(base&&before);
 memcpy(base,e,bytes);uint8_t old_player[GH_TITLE_PLAYER_BYTES],old_give[5][0x50],heat[sizeof(init->heat)];
 memcpy(old_player,p,sizeof(old_player));memcpy(heat,init->heat,sizeof(heat));
 for(unsigned i=0;i<5;i++)memcpy(old_give[i],give[i].bytes,0x50);
 const gh_actor_motion old_motion=enemy->motion.motion;const gh_object_view resource=enemy->entry.resource;
 const gh_enemy_request request=enemy->entry.request;const gh_game_mt saved_rng=init->random;
 const gh_enemy_timers saved_timers=enemy->timers;
 const uint16_t old_rank=death_half(enemy->entry.b.save.bytes+0x1c);
 memcpy(enemy->entry.b.save.bytes+0x1c,&(uint16_t){post_stun?3048:1000},2);
 gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t old_body[0x64];memcpy(old_body,body->bytes,sizeof(old_body));
 for(unsigned mirror=0;mirror<2;mirror++)
 for(unsigned previous_power=12;previous_power<=(post_stun?12u:24u);previous_power+=12)
 for(unsigned sample=post_stun?0u:4u;sample<(post_stun?14u:5u);sample++){
  const unsigned hp=post_stun?130u:298u;
  memcpy(e,base,bytes);memcpy(p,old_player,sizeof(old_player));enemy->motion.motion=old_motion;
  gh_actor_motion *m=&enemy->motion.motion;e[0x17c3]=(uint8_t)mirror;
  memcpy(e+0x54a,&(uint16_t){(uint16_t)hp},2);memcpy(e+0x2f4,&(uint32_t){post_stun?0x90f01u:0x10000u},4);
  memcpy(e+0x17ac,&(uint32_t){hp+previous_power},4);memcpy(e+0x17b4,&previous_power,4);
  memcpy(e+0x16d0,&(uint32_t){post_stun?0x04200002u:0x04200402u},4);memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
  memset(e+0x54c,0,4);memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);
  memset(e+0x17cc,0,4);memset(e+0x17ca,0,2);memset(e+0x16dc,0,20);
  memcpy(e+0x760,&(float){post_stun?2.5781107f:.25f},4);memcpy(e+0x5a8,&(float){1},4);
  e[0x17b9]=e[0x17ba]=e[0x17bc]=e[0x17bd]=2;e[0x17bb]=1;e[0x17bf]=post_stun?2:0;e[0x17c1]=0;
  init->heat[0x10]=0;memset(init->heat+4,0,4);
  gh_actor_motion_call idle={0};CHECK(!gh_actor_motion_call_open_parameters_002a8578(&idle,m,&m->b,
   word(resource.bytes+0x98),word(resource.bytes+0x9c),0,10,2u*mirror,1)&&!gh_actor_motion_call_step_002a8578(&idle));
  uint32_t pc=0;int ended=0;
  /* Reproduce 258A30..258A8C after the real owning C1: sample then
   * decrement15 at unit rate. All14 post-stun pairs include the observed
   * sample2/timer12 and sample11/timer3, retaining old HP142/power12. */
  memcpy(e+0x3a8,&(float){1},4);
  if(post_stun){
   /* Drive the post-stun sequence at the room's normal gameplay rate. */
   const uint8_t saved_phase=m->b.work->phase569;enemy->entry.b.work->phase569=2;
   memcpy(e+0x440,&(float){1},4);memcpy(e+0x444,&(float){1},4);
   memcpy(e+0x600,&(float){15},4);
   for(unsigned tick=0;tick<=sample;tick++){
    CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
    float remaining;memcpy(&remaining,e+0x600,4);remaining-=1;memcpy(e+0x600,&remaining,4);
   }
   enemy->entry.b.work->phase569=saved_phase;
  }else{
   memcpy(e+0x430,&(float){4},4);
   CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
  }
  CHECK(m->sequence_time==(float)sample&&!death_half(e+0x3ac));
  const uint8_t *node,*center;gh_collision_pair_shape shape;
  CHECK(!gh_hitarea_node_at(body,0,&node,&shape)&&!gh_collision_pair_shape_position(&shape,&center));
  float xyz[3],matrix[16]={0};memcpy(xyz,center,12);xyz[1]-=.75f;
  for(unsigned i=0;i<4;i++)matrix[i*5]=1;
  memcpy(p+0x80,matrix,64);memcpy(p+0xb0,xyz,12);memcpy(player->view.alias_f0,xyz,12);memset(p+0x100,0,12);
  memcpy(p+0x2f4,&(uint32_t){0x10b00},4);memcpy(p+0x5e8,&(uint32_t){29},4);memset(p+0x5fc,0,4);memset(p+0x15f4,0,4);
  memcpy(p+0x3ac,&(uint16_t){1},2);memcpy(p+0x1610,&(float){1},4);
  for(unsigned i=0;i<2;i++){
   memcpy(p+0x1660+4*i,&(uint32_t){1},4);memcpy(p+0x1668+4*i,&(uint32_t){12},4);
   memcpy(p+0x1670+4*i,&(uint32_t){0x12},4);memset(p+0x1678+4*i,0,4);memcpy(p+0x1680+2*i,&(uint16_t){10},2);
  }
  CHECK(!gh_hitarea_object_set_active_001fd668(body,1,&pc)&&!gh_player_attack_hitarea_0010a438(&player->view,give,&pc)&&
   !gh_collision_pairs_step_002b9d58(enemy->b.shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
   !gh_hitarea_frame_resume_bound_001fdfd8(init,enemy->entry.b.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
  const gh_title_player_view *source=NULL;CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view&&
   death_half(body->bytes+0x46)==0x12&&word(body->bytes+0x4c)==12&&death_half(body->bytes+0x44)==10&&word(body->bytes+0x60)==3);
  /* Original D398 low2, selector2 CD00 low4, then D140's threshold draw.
   * Select an ordinary (non-refund) seed without copying the implementation. */
  gh_game_mt expected;uint32_t a=0,b=0,c=0;unsigned seed;
  for(seed=0;seed<100;seed++){
   gh_game_mt_seed_0030f2b0(&expected,seed);
   CHECK(!gh_game_mt_next_0030f348(&expected,&a));
   if(post_stun){
    /* Prior count2 becomes3: low2 zero selects the threshold3 and
     * 20D30C consumes a retry even though this rear facing declines it. */
    if(!(a&3u)){CHECK(!gh_game_mt_next_0030f348(&expected,&b));break;}
   }else{
    CHECK(!gh_game_mt_next_0030f348(&expected,&b)&&!gh_game_mt_next_0030f348(&expected,&c));
    if((a&3u)&&(b&15u)!=3)break;
   }
  }
  CHECK(seed<100);gh_game_mt_seed_0030f2b0(&init->random,seed);const gh_game_mt initial=init->random;
  const gh_actor_motion sampled=*m;memcpy(before,e,bytes);
  for(unsigned bad=0;bad<(post_stun?21u:8u);bad++){
   memcpy(e,before,bytes);*m=sampled;enemy->entry.resource=resource;enemy->entry.request=request;enemy->timers=saved_timers;
   if(bad==0)e[0x17c3]=2;
   if(bad==1)m->original_call.candidate_offset++;
   if(bad==2)m->sequence_time+=1;
   if(bad==3)m->sequence_pending=1;
   if(bad==4)enemy->entry.resource.source.generation++;
   if(bad==5)enemy->entry.request.dependency_flags=0;
   if(bad==6)enemy->timers.room_weapon_drop_stage=1;
   if(bad==7)memcpy(e+0x6ec,&(uint32_t){1},4);
   if(bad==8)memcpy(e+0x600,&(float){15},4); /* before the first decrement */
   if(bad==9){float t=14.25f-(float)sample;memcpy(e+0x600,&t,4);}
   if(bad==10)memset(e+0x600,0,4); /* expired phase9 */
   if(bad==11)memcpy(e+0x17cc,&(float){1},4);
   if(bad==12)memcpy(e+0x760,&(float){2.3561945f},4);
   if(bad==13)memcpy(e+0x430,&(float){(float)sample+2},4);
   if(bad==14)memcpy(e+0x16d0,&(uint32_t){0x04200082},4);
   if(bad==15)memcpy(e+0x2f4,&(uint32_t){0x10d01},4);
   if(bad==16)memcpy(e+0x5a8,&(float){.5f},4);
   if(bad==17)memcpy(e+0x3a8,&(float){.5f},4);
   if(bad==18){m->sequence_time=14;memcpy(e+0x41c,&(float){14},4);memcpy(e+0x430,&(float){15},4);memset(e+0x600,0,4);}
   if(bad==19)e[0x436]=1; /* a completed/wrapped clip cannot be this exit */
   if(bad==20)m->step_dt=.5f;
   uint8_t *denied=malloc(bytes);CHECK(denied);memcpy(denied,e,bytes);
   gh_enemy202_hit_call call={0};
   const gh_actor_motion_status rejected=gh_enemy202_hit_0020a178(&call,enemy,&player->view,post_stun?3:2,&pc);
   if(!rejected||memcmp(denied,e,bytes))fprintf(stderr,"east98 Take rejected case%u phase%u pc%X\n",bad,call.phase,pc);
   CHECK(rejected&&!memcmp(denied,e,bytes)&&!memcmp(&initial,&init->random,sizeof(initial))&&!word(init->heat+4));free(denied);
  }
  memcpy(e,before,bytes);*m=sampled;enemy->entry.resource=resource;enemy->entry.request=request;enemy->timers=saved_timers;
  gh_enemy202_hit_call call={0};const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,post_stun?3:2,&pc);
  if(status)fprintf(stderr,"east98 Take mirror%u sample%u oldpower%u pc%X phase%u\n",mirror,sample,previous_power,pc,call.phase);
  CHECK(!status&&call.phase==5&&call.reacted&&death_half(e+0x54a)==hp-12&&word(e+0x17ac)==hp&&
   word(e+0x17b4)==12&&word(e+0x2f4)==0x101&&word(e+0x16e8)==20&&e[0x17bf]==(post_stun?3:1)&&
   word(init->heat+4)==0x40000000u&&!memcmp(&expected,&init->random,sizeof(expected))&&
   (!post_stun||(!memcmp(e+0x600,&(float){14.0f-(float)sample},4)&&!memcmp(m,&sampled,sizeof(*m)))));
  memcpy(before,e,bytes);
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,post_stun?3:2,&pc)&&!memcmp(before,e,bytes)&&
   word(init->heat+4)==0x40000000u&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 memcpy(e,base,bytes);memcpy(p,old_player,sizeof(old_player));enemy->motion.motion=old_motion;
 enemy->entry.resource=resource;enemy->entry.request=request;enemy->timers=saved_timers;
 memcpy(body->bytes,old_body,sizeof(old_body));memcpy(init->heat,heat,sizeof(heat));init->random=saved_rng;
 memcpy(enemy->entry.b.save.bytes+0x1c,&old_rank,2);
 for(unsigned i=0;i<5;i++)memcpy(give[i].bytes,old_give[i],0x50);
 free(base);free(before);if(post_stun)puts("PASS R102 released post-stun90F01 own98: samples0..13/timers14..1, both mirrors, old142->130->118 ledger, rank3 exact2MT, complete retry and21 immutable refusals");else puts("PASS R102 real released stamp4 home8 idle98 sample4 Give12: old12/24, both mirrors, HP298->286, refreshed ledger and exact3MT, complete retry and8 immutable refusals");
 return 0;
}
