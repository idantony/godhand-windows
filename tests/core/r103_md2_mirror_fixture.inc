/* Enter the real state-zero calls with the issued EM04 MD2 owner. Block
 * at the first sample so a retry must retain the exact C1 and RNG cursor. */
static int check_r103_md2_mirror(gh_enemy_ems *owner,gh_game_init_state *init,
 const uint8_t *elf,size_t elf_size,unsigned stamp,gh_disc *disc)
{
 gh_game_title_player *actor=NULL;gh_enemy_ems_live live={0};uint32_t handle;
 CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&
  !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
 gh_actor_motion *m=&enemy->motion.motion;
 const gh_actor_motion original=*m;const gh_actor_model model=*live.model;
 const gh_game_mt initial=init->random;const float *rate=enemy->b.canonical_rate;
 uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size),*parts=malloc(model.parts_allocated*0x220u);
 uint8_t *score=entry->b.save.bytes+0x1c;
 const uint32_t old_score=word(score);const uint8_t *r=entry->resource.bytes;
 CHECK(saved&&parts&&model.motion_owner==m&&gh_enemy_entry_model_has_registered_resource(live.model));
 memcpy(saved,p,actor->view.size);
 for(unsigned i=0;i<model.parts_allocated;i++)memcpy(parts+0x220u*i,model.parts[i].bytes,0x220);
 gh_game_title_player player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
 CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(player.view.alias_f0,(float[]){0,0,6},12);
 static const struct {uint32_t state,pc;unsigned row,rank5,angle_miss;} cases[]={
  {0x0500,0x2130c8,0x830,0,0},{0x0700,0x213ea8,0x838,0,0},{0x01000700,0x213ea8,0x838,0,0},
  {0x0900,0x2147d0,0x854,0,0},{0x01000900,0x2147d0,0x84c,0,0},{0x02000900,0x2147d0,0,0,0},
  {0x1500,0x21a538,0x8d8,0,0},{0x1500,0x21a538,0x8d8,1,0},
  {0x1500,0x21a538,0x93c,0,0},{0x1500,0x21a538,0x93c,1,0},
  {0x1500,0x21a538,0x918,0,0},{0x1500,0x21a538,0x918,1,0},
  {0x1500,0x21a538,0x8cc,0,0},{0x1500,0x21a538,0x8cc,1,0},
  {0x1500,0x21a538,0x924,0,0},{0x1500,0x21a538,0x924,1,0},
  {0x1500,0x21a538,0x930,0,0},{0x1500,0x21a538,0x930,1,0},
  {0x1500,0x21a538,0x8f0,0,0},{0x1500,0x21a538,0x8f0,1,0},
  {0x1500,0x21a538,0x918,0,1},{0x1500,0x21a538,0x918,1,1},
  {0x1500,0x21a538,0x8e4,1,0},
  {0x4500,0x232500,0x8f0,0,0},{0x4500,0x232500,0x8f0,1,0},
  {0x4b00,0x234d30,0xc5c,1,0},{0x4b00,0x234d30,0xc5c,0,0}};
 for(unsigned trial=0;trial<sizeof(cases)/sizeof(*cases);trial++){
  *live.model=model;*m=original;memcpy(p,saved,actor->view.size);
  for(unsigned i=0;i<model.parts_allocated;i++)memcpy(model.parts[i].bytes,parts+0x220u*i,0x220);
  m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
  const uint32_t state=cases[trial].state;const unsigned high=cases[trial].rank5;
  memcpy(score,&(uint16_t){high?4000:0},2);memcpy(p+0x2f4,&state,4);p[0x17c3]=1;
  memcpy(p+0x548,&(uint32_t){0x00940094},4);memcpy(p+0x618,&(float){6},4);
  memcpy(p+0x5a8,&(float){1},4);memset(actor->view.alias_f0,0,12);memset(p+0x104,0,4);
  memcpy(p+0x16a0,player.view.alias_f0,12);memcpy(p+0x16d0,&(uint32_t){0x04200002},4);
  memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
  gh_game_mt expected=init->random;uint32_t draw=0;
  if(state==0x0500||state==0x02000900)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  const size_t row=cases[trial].row?cases[trial].row:(draw&1)?0x84c:0x854;
  const size_t mot=word(r+row),seq=word(r+row+(high?8:4));
  const int melee=state==0x1500;
  if(melee){
   /* Exercise the actual 21CD78 selector. Seeds give first draw &3 of
    * 0/1/2/3, the angle override, or the high-rank timed override.
    * 21D194 uses DIVU. Seed 13 keeps 918 and seed 14 selects 8F0.
    * Both second draws have bit 31 set and both third draws are even. */
   const int angle=cases[trial].angle_miss||row==0x8f0;
   const unsigned seed=cases[trial].angle_miss?13:row==0x93c?25:row==0x8d8?16:row==0x918||row==0x924?3:
    row==0x8f0?14:row==0x8e4?1:5;
   gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
   for(unsigned i=0;i<1+high+angle;i++){
    CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    if(angle&&i==1)CHECK(draw==(row==0x8f0?0xec013558u:0x9b7ab8b0u));
   }
   memcpy(p+0x618,&(float){row==0x924||row==0x930?6:1},4);
   memcpy(p+0x760,&(float){angle?1:0},4);
   memcpy(p+0x5f4,&(uint32_t){row==0x8e4},4);
   gh_motion_view clip;
   CHECK(!gh_motion_open_mtb3(r,entry->resource.file_extent,mot,&clip)&&
    seq<=entry->resource.file_extent-4&&!memcmp(r+seq,"SEQ",4));
   CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r+0xc5c),word(r+0xc60),0,10,2)&&
    !gh_actor_motion_parameters_supported(&m->b,word(r+0x8fc),word(r+0x900),0,10,2));
   if(row==0x8d8){
    memcpy(p+0x618,&(float){6},4);
    CHECK(!gh_actor_motion_parameters_supported(&m->b,mot,seq,0,10,2));
    memcpy(p+0x618,&(float){1},4);
   }
   if(row==0x8f0){
    memset(p+0x760,0,4);
    CHECK(!gh_actor_motion_parameters_supported(&m->b,mot,seq,0,10,2));
    memcpy(p+0x760,&(float){1},4);
   }
   if(row==0x8e4){
    memset(p+0x5f4,0,4);
    CHECK(!gh_actor_motion_parameters_supported(&m->b,mot,seq,0,10,2));
    memcpy(p+0x5f4,&(uint32_t){1},4);
   }
  }
  if(!gh_actor_motion_parameters_supported(&m->b,mot,seq,0,10,2))
   fprintf(stderr,"MD2 rejected state%X row%zX mot%zX seq%zX parts%u/%u\n",state,row,mot,seq,model.part_count,model.parts_allocated);
  CHECK(gh_actor_motion_parameters_supported(&m->b,mot,seq,0,10,2)&&
   !gh_actor_motion_parameters_supported(&m->b,mot+4,seq,0,10,2)&&
   !gh_actor_motion_parameters_supported(&m->b,mot,seq+4,0,10,2)&&
   !gh_actor_motion_parameters_supported(&m->b,mot,seq,0,3,2)&&
   !gh_actor_motion_parameters_supported(&m->b,mot,seq,0x3f800000,10,2)&&
   !gh_actor_motion_parameters_supported(&m->b,mot,seq,0,10,0x42));
  if((melee||state==0x4b00||state==0x4500)&&word(r+row+4)!=word(r+row+8))
   CHECK(!gh_actor_motion_parameters_supported(&m->b,mot,word(r+row+(high?4:8)),0,10,2));
  if((state&0xffffu)==0x0900&&state!=0x02000900){
   const size_t other=row==0x84c?0x854:0x84c;
   CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r+other),word(r+other+4),0,10,2));
  }
  if((state==0x4b00||(melee&&row==0x8d8))&&!high){
   CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r+0x8f0),word(r+0x8f4),0,10,2));
   for(unsigned bad=0;bad<15;bad++){
    gh_actor_motion_bindings b=m->b;
    const gh_object_view held=entry->resource;
    if(bad==0)++entry->resource.source.generation;
    if(bad==1)++live.model->script.bytes;
    if(bad==2)--b.resource_bytes;
    if(bad==3)b.borrowed_resource_handle=1;
    if(bad==4)b.borrowed_resource_snapshot_known=1;
    if(bad==5)live.model->native_identity=NULL;
    if(bad==6)live.model->motion_owner=NULL;
    if(bad==7)live.model->parts[1].alias_d0=NULL;
    if(bad==8){live.model->parts[1].mirror_is_self=0;live.model->parts[1].mirror=255;}
    if(bad==9)entry->initialize.model.occurrence=1;
    if(bad==10)p[0x2f6]=1;
    if(bad==11)p[0x2f7]=1;
    if(bad==12)p[0x17c3]=2;
    if(bad==13)p[0x6ec]=1;
    if(bad==14)memset(p+0x54a,0,2);
    gh_actor_motion_call denied={0};
    CHECK(gh_actor_motion_call_open_parameters_002a8578(&denied,m,&b,mot,seq,0,10,2,1)&&
     denied.frontier==0x157568&&!denied.active);
    entry->resource=held;*live.model=model;entry->initialize.model.occurrence=2;
    p[0x2f6]=p[0x2f7]=p[0x6ec]=0;p[0x17c3]=1;memcpy(p+0x54a,&(uint16_t){148},2);
   }
  }
  if(melee)memset(p+0x5f4,0,4);
  enemy->b.canonical_rate=NULL;
  gh_enemy202_move move={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=cases[trial].pc};
  for(unsigned retry=0;retry<2;retry++){
   const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size);
   if(move.frontier!=0x157c18||memcmp(&expected,&init->random,sizeof(expected)))
    fprintf(stderr,"MD2 state%X pc%X stage%u status%d random%u/%u\n",state,move.frontier,move.substate67_stage,status,init->random.index,expected.index);
   const gh_actor_motion_invocation *call=&m->original_call;
   CHECK(status&&move.frontier==0x157c18&&call->complete&&call->release_previous&&
    call->model==live.model&&call->resource==r&&call->motion_offset==mot&&call->candidate_offset==seq&&
    call->flags==2&&!call->start_frame_bits&&call->blend_frames==10&&m->flags==2&&m->sequence_valid&&
    !memcmp(&expected,&init->random,sizeof(expected)));
   if(melee)CHECK(word(p+0x2f4)==0x00011500u&&move.reaction_resource_offset==row&&
    word(p+0x5f4)==(row==0x8e4)&&word(p+0x5f0)==(high?14u:10u));
   if(state==0x4b00)CHECK(word(p+0x2f4)==0x00014b00u&&word(p+0x5f0)==(high?39u:29u)&&word(p+0x5f4)==29);
  }
  enemy->b.canonical_rate=rate;
  if(stamp==4&&melee&&(row==0x8f0||row==0x8e4))
   CHECK(!check_r103_md2_strike_voice(enemy,disc,row,0)&&!memcmp(&expected,&init->random,sizeof(expected)));
  if(state==0x4b00){
   /* Resume the original sample and actor tail, then enter phase1 without
    * releasing or selecting the motion a second time. */
   const gh_game_camera identity=init->camera;gh_game_camera *active=init->active_camera;
   gh_game_pl_camera camera={0};CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
   init->active_camera=camera.identity;
   memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
   gh_object_opacity_environment opacity={init,&camera,&player.view,1};
   for(unsigned tick=1;tick<=3;tick++){
    if(tick>1)move=(gh_enemy202_move){.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=cases[trial].pc};
    CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
    const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size);
    if(status)fprintf(stderr,"MD2 grab tick%u pc%X stage%u\n",tick,move.frontier,move.substate67_stage);
    CHECK(!status&&move.original_returned&&m->motion.offset==mot&&m->sequence_offset==seq&&
     word(p+0x2f4)==0x00014b00u&&word(p+0x5f0)==(high?40u:30u)-tick&&word(p+0x5f4)==30-tick&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   }
   init->active_camera=active;init->camera=identity;
  }
 }
 *live.model=model;*m=original;memcpy(p,saved,actor->view.size);
 for(unsigned i=0;i<model.parts_allocated;i++)memcpy(model.parts[i].bytes,parts+0x220u*i,0x220);
 memcpy(score,&old_score,4);init->random=initial;free(saved);free(parts);
 printf("PASS R103 MD2 stamp%u 05/07/09/15 (eight rows)/45/4B real mirrored Move C1, rank1/5, 3 grab ticks per rank, retained RNG and retry, 15 ownership and state refusals\n",stamp);
 fflush(stdout);return 0;
}
