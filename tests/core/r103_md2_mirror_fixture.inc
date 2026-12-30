/* Component boundary: real registered stamp4 + authored C1/sample and PL00
 * Take. Enter Move after the stun/impact/timer sweep, retaining that packet. */
typedef struct {gh_enemy_entry *entry;gh_game_effects *effects;unsigned releases,sounds,sequence;int pause;} mirror_fall_probe;
static gh_actor_motion_status mirror_fall_release(void *context,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *pc)
{
 mirror_fall_probe *q=context;CHECK(actor->bytes==q->entry->object.view.bytes);
 if(q->pause){CHECK(kind==0&&mode==2);if(!q->releases++){*pc=0x306200;return GH_ACTOR_MOTION_CALLEE;}}
 return r103_md2_release(q->effects,actor,kind,mode,pc);
}
static gh_actor_motion_status mirror_fall_sound(void *context,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 mirror_fall_probe *q=context;CHECK(cue->model==&q->entry->initialize.model.model);
 if(cue->sequence_owner){CHECK(cue->actor==&cue->model->root&&cue->sequence_owner==cue->model->motion_owner);++q->sequence;}
 else{
  CHECK(cue->actor==&q->entry->object.view&&cue->bank==1&&cue->program==(int16_t)word(cue->actor->bytes+0x424));
  if(!q->sounds++){*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 }
 *pc=0;*handle=0;return GH_ACTOR_MOTION_OK;
}
static int check_r103_md2_mirror_fall(gh_enemy_actor *enemy,gh_game_init_state *init,
 const uint8_t *elf,size_t elf_size,gh_disc *disc)
{
 gh_enemy_entry *e=&enemy->entry;gh_actor_model *model=&e->initialize.model.model;gh_actor_motion *m=&enemy->motion.motion;
 const gh_actor_model old_model=*model;const gh_actor_motion original=*m;const gh_object_view resource=e->resource;
 const gh_game_mt random=init->random;const uint32_t score=word(e->b.save.bytes+0x1c);
 const size_t size=e->object.view.size;uint8_t *a=e->object.view.bytes,*saved=malloc(size),*snapshot=malloc(size),*parts=malloc(model->part_count*0x220u);
 gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t packet[0x64],heat[sizeof(init->heat)],raw[GH_TITLE_PLAYER_BYTES]={0};
 gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*old_source=*source;
 gh_game_title_player player={0};CHECK(saved&&snapshot&&parts&&!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(saved,a,size);memcpy(packet,body->bytes,sizeof(packet));memcpy(heat,init->heat,sizeof(heat));
 for(unsigned i=0;i<model->part_count;i++)memcpy(parts+i*0x220u,model->parts[i].bytes,0x220);
 size_t core_size,room_size;uint8_t *core=load(disc,"etc/core.dat",&core_size),*rd=load(disc,"st1/r103.dat",&room_size);gh_bundle room;
 CHECK(core&&rd&&!gh_bundle_open(rd,room_size,&room));
 const gh_game_camera camera_state=init->camera;gh_game_camera *active=init->active_camera;gh_game_pl_camera camera={0};
 CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 gh_object_opacity_environment opacity={init,&camera,&player.view,1};
 static const unsigned initial_hp[]={1,11,12};
 for(unsigned row_index=0;row_index<2;row_index++)for(unsigned health=0;health<3;health++){
  const size_t row=row_index?0x8e4:0x8cc;const unsigned hp=initial_hp[health];
  memcpy(a,saved,size);*model=old_model;*m=original;e->resource=resource;memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;init->random=random;
  for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+i*0x220u,0x220);
  memcpy(e->b.save.bytes+0x1c,&(uint32_t){3048},4);memcpy(a+0x548,&(uint32_t){(hp<<16)|148u},4);
  memcpy(a+0x2f4,&(uint32_t){0x1500},4);memcpy(a+0x16d0,&(uint32_t){0x04200002},4);memcpy(a+0x16d4,&(uint32_t){0x08000400},4);
  memcpy(a+0x16c4,&(uint32_t){2},4);memset(a+0x54c,0,4);memset(a+0x17a4,0,20);memset(a+0x17ca,0,2);memset(a+0x17cc,0,4);
  memset(a+0x1734,0,4);memset(a+0x173c,0,4);memset(a+0x1740,0,4);memset(a+0x16e8,0,8);memset(a+0x5b4,0,8);memset(a+0x6e4,0,16);
  memset(a+0x6f0,0,4);memset(a+0x700,0,16);memset(a+0x730,0,4);memset(a+0x738,0,4);a[0x622]=0;a[0x17c3]=1;
  a[0x17b8]=a[0x17bb]=a[0x17bd]=1;a[0x17b9]=a[0x17ba]=a[0x17bc]=0;
  memset(e->object.view.alias_f0,0,12);memset(a+0x104,0,4);memcpy(a+0x5a8,&(float){1},4);memset(a+0x760,0,4);
  memcpy(a+0x618,&(float){2},4);memcpy(a+0x5f4,&(uint32_t){row_index},4);
  memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x10b00},4);memcpy(raw+0x5e8,&(uint32_t){13},4);
  memset(raw+0x5fc,0,4);memset(raw+0x15f4,0,4);memcpy(player.view.alias_f0,(float[]){0,0,2},12);
  memcpy(body->bytes,packet,sizeof(packet));memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x44,&(uint32_t){0x12000a},4);
  memcpy(body->bytes+0x4c,&(uint32_t){12},4);memcpy(body->bytes+0x60,&(uint32_t){3},4);*source=&player.view;
  uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);gh_game_effects *effects=calloc(1,sizeof(*effects));
  CHECK(esp&&emit&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,&room));
  mirror_fall_probe q={.entry=e,.effects=effects};m->b.effect=mirror_fall_release;m->b.context=&q;m->b.sound=mirror_fall_sound;m->b.sound_context=&q;
  const gh_effect_create_bindings fx={.storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects},
   .work=e->b.work,.random=&init->random,.model=model,.atan_coeff=enemy->b.atan_coeff};
  gh_actor_motion_call bind={0};uint32_t pc=0;int ended=0;
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(resource.bytes+row),word(resource.bytes+row+4),0,10,2,1)&&
   !gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  a[0x2f6]=1;memcpy(a+0x444,&(float){1},4);memcpy(a+0x3a8,&(float){1},4);
  CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&m->sequence_time==0&&
   (word(a+0x3ac)&0xffffu)==(row_index?0x8800u:0x800u));
  gh_enemy202_hit_call take={0};CHECK(!gh_enemy202_hit_0020a178(&take,enemy,&player.view,3,&pc)&&take.phase==5&&take.reacted&&
   word(a+0x2f4)==0x701u&&!(word(a+0x548)>>16)&&word(a+0x17ac)==hp&&word(a+0x17b4)==12&&!memcmp(&random,&init->random,sizeof(random)));
  /* Enter at the post-impact dispatcher, after the attack bit clears. */
  CHECK(word(a+0x16d4)==0x08000400u);
  a[0x16d5]&=(uint8_t)~4u;
  CHECK(gh_actor_motion_parameters_supported(&m->b,word(resource.bytes+0xac4),word(resource.bytes+0xac8),0,5,2));
  CHECK(!gh_actor_motion_parameters_supported(&m->b,word(resource.bytes+0xabc),word(resource.bytes+0xac0),0,5,2));
  CHECK(!gh_actor_motion_parameters_supported(&m->b,word(resource.bytes+0xac4),word(resource.bytes+0xac8)+4,0,5,2));
  CHECK(!gh_actor_motion_parameters_supported(&m->b,word(resource.bytes+0xac4),word(resource.bytes+0xac8),1,5,2));
  CHECK(!gh_actor_motion_parameters_supported(&m->b,word(resource.bytes+0xac4),word(resource.bytes+0xac8),0,3,2));
  CHECK(!gh_actor_motion_parameters_supported(&m->b,word(resource.bytes+0xac4),word(resource.bytes+0xac8),0,5,0x42));
  uint8_t committed_heat[sizeof(init->heat)];memcpy(committed_heat,init->heat,sizeof(committed_heat));const uint32_t committed_score=word(e->b.save.bytes+0x1c);
  /* The retained packet survives the original timer sweep by one tick. */
  a[0x17b0]=14;memcpy(a+0x17ca,&(uint16_t){9},2);memcpy(snapshot,a,size);const gh_actor_motion outgoing=*m;
  for(unsigned bad=0;bad<16;bad++){
   if(!bad)e->resource.source.generation++;if(bad==1)m->original_call.release_previous=0;if(bad==2)m->original_call.candidate_offset++;
   if(bad==3)m->b.borrowed_resource_snapshot_known=1;if(bad==4)memset(a+0x17ac,0,4);if(bad==5)memcpy(a+0x17ac,&(uint32_t){13},4);
   if(bad==6)memcpy(a+0x17b4,&(uint32_t){24},4);if(bad==7)a[0x17c3]=2;if(bad==8)body->bytes[0x4c]=11;
   if(bad==9)body->bytes[0x44]=11;if(bad==10)body->bytes[0x60]=1;
   gh_title_player_view fake=player.view;if(bad==11)*source=&fake;if(bad==12)m->sequence_time++;
   if(bad==13)a[0x3ad]^=1;if(bad==15)a[0x436]=1;
   gh_enemy202_move denied={.stage=8,.player_aux_698_known=1};
   if(bad==14){denied.wait_resource=resource.source;denied.wait_resource.generation++;}
   uint8_t *input=malloc(size);CHECK(input);memcpy(input,a,size);
   int rejection=gh_enemy202_move_00208be0(&denied,enemy,&player.view,elf,elf_size);
   CHECK(rejection&&denied.frontier==(bad==14?0x24c0f0u:0x253de8u)&&!q.releases&&!q.sounds&&
    !memcmp(input,a,size)&&!memcmp(committed_heat,init->heat,sizeof(committed_heat))&&word(e->b.save.bytes+0x1c)==committed_score&&
    !memcmp(&random,&init->random,sizeof(random)));free(input);
   memcpy(a,snapshot,size);*m=outgoing;e->resource=resource;memcpy(body->bytes+0x44,&(uint32_t){0x12000a},4);
   memcpy(body->bytes+0x4c,&(uint32_t){12},4);memcpy(body->bytes+0x60,&(uint32_t){3},4);*source=&player.view;
  }
  q.pause=1;gh_enemy202_move fall={.stage=8,.player_aux_698_known=1};CHECK(!gh_enemy202_move_bind_opacity(&fall,&opacity));
  CHECK(gh_enemy202_move_00208be0(&fall,enemy,&player.view,elf,elf_size)==GH_ACTOR_MOTION_CALLEE&&fall.frontier==0x306200&&
   fall.state1_phase==7&&fall.reaction_resource_offset==0xac4&&fall.wait_resource.owner&&q.releases==1&&!m->original_call.complete);
  const gh_actor_motion_call held=fall.substate67_motion;fall.substate67_motion.candidate_offset++;
  memcpy(snapshot,a,size);
  CHECK(gh_enemy202_move_00208be0(&fall,enemy,&player.view,elf,elf_size)&&fall.frontier==0x253de8&&q.releases==1&&!q.sounds&&
   !memcmp(snapshot,a,size)&&!memcmp(&random,&init->random,sizeof(random)));fall.substate67_motion=held;
  CHECK(gh_enemy202_move_00208be0(&fall,enemy,&player.view,elf,elf_size)&&fall.frontier==0x2a8608&&fall.state1_phase==8&&q.releases==2&&
   m->original_call.complete&&m->original_call.release_previous&&m->original_call.blend_frames==5&&m->original_call.flags==2&&
   m->motion.offset==word(resource.bytes+0xac4)&&m->sequence_offset==word(resource.bytes+0xac8)&&!q.sounds&&!memcmp(&random,&init->random,sizeof(random)));
  CHECK(!gh_enemy202_move_bind_impact(&fall,&fx));
  CHECK(gh_enemy202_move_00208be0(&fall,enemy,&player.view,elf,elf_size)==GH_ACTOR_MOTION_CALLEE&&fall.frontier==0x2cba48&&
   fall.state1_phase==9&&fall.death_effect_create.complete&&fall.death_effect_create.count==6&&q.sounds==1&&q.releases==2&&
   fall.death_effect_create.configuration_nested_flags==0x80&&fall.death_effect_create.request.index==0x30);
  const gh_actor_motion bound=*m;m->original_call.candidate_offset++;
  CHECK(gh_enemy202_move_00208be0(&fall,enemy,&player.view,elf,elf_size)&&fall.frontier==0x253de8&&q.sounds==1&&q.releases==2&&
   !memcmp(&random,&init->random,sizeof(random)));*m=bound;
  /* Once C1 and 19's source-angle read finished, later phases no longer
   * read the consumed Take packet. Do not freeze it across a sound retry. */
  memset(body->bytes+0x44,0,4);memset(body->bytes+0x4c,0,4);*source=NULL;
  int resumed=gh_enemy202_move_00208be0(&fall,enemy,&player.view,elf,elf_size);
  CHECK(!resumed&&fall.original_returned&&q.sounds==2&&q.releases==2&&
   word(a+0x2f4)==0x10701u&&m->sequence_time==0&&(word(a+0x3ac)&0xffffu)==4&&!(word(a+0x548)>>16)&&
   word(a+0x17ac)==hp&&word(a+0x17b4)==12&&!memcmp(&random,&init->random,sizeof(random)));
  memcpy(snapshot,a,size);CHECK(!gh_enemy202_move_00208be0(&fall,enemy,&player.view,elf,elf_size)&&!memcmp(snapshot,a,size)&&q.sounds==2&&q.releases==2);
  gh_enemy202_move next={.stage=8,.player_aux_698_known=1};CHECK(!gh_enemy202_move_bind_opacity(&next,&opacity)&&!gh_enemy202_move_bind_impact(&next,&fx));
  const int advanced=gh_enemy202_move_00208be0(&next,enemy,&player.view,elf,elf_size);
  CHECK(!advanced&&next.original_returned&&m->sequence_time==1&&
   word(a+0x2f4)==0x10701u&&!(word(a+0x548)>>16)&&word(a+0x17ac)==hp&&word(a+0x17b4)==12&&
   q.sounds==2&&q.releases==2&&!memcmp(&random,&init->random,sizeof(random)));
  /* A second published Give12 reaches the same issued AC4 at sample2.
   * 20A524 stores currentHP0 in17AC;20DA68 then refuses recovery before MT.
   * The remaining 253DE8 phase1 still owns that C1, not the first Take. */
  gh_enemy202_move second={.stage=8,.player_aux_698_known=1};
  CHECK(!gh_enemy202_move_bind_opacity(&second,&opacity)&&!gh_enemy202_move_bind_impact(&second,&fx)&&
   !gh_enemy202_move_00208be0(&second,enemy,&player.view,elf,elf_size)&&second.original_returned&&m->sequence_time==2&&
   (word(a+0x3ac)&0xffffu)==4&&q.releases==2&&q.sounds==2&&!memcmp(&random,&init->random,sizeof(random)));
  memset(a+0x54c,0,4);memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x44,&(uint32_t){0x12000a},4);
  memcpy(body->bytes+0x4c,&(uint32_t){12},4);memcpy(body->bytes+0x60,&(uint32_t){3},4);*source=&player.view;
  const uint32_t pressure_before=word(a+0x16e8),pressure_timer=word(a+0x16ec);
  uint8_t receipt[sizeof(m->original_call)];memcpy(receipt,&m->original_call,sizeof(receipt));
  gh_enemy202_hit_call retake={0};
  CHECK(!gh_enemy202_hit_0020a178(&retake,enemy,&player.view,3,&pc)&&retake.phase==5&&retake.reacted&&
   word(a+0x2f4)==0x10701u&&!(word(a+0x548)>>16)&&!word(a+0x17ac)&&word(a+0x17b4)==12&&
   word(a+0x16e8)==pressure_before&&word(a+0x16ec)==pressure_timer&&m->sequence_time==2&&
   !memcmp(receipt,&m->original_call,sizeof(receipt))&&q.releases==2&&q.sounds==2&&!memcmp(&random,&init->random,sizeof(random)));
  /* The original fresh binding domain remains strict after this reset. */
  CHECK(!gh_actor_motion_registered_arena_md2_lethal_fall(&m->b));
  uint8_t retake_heat[sizeof(init->heat)];memcpy(retake_heat,init->heat,sizeof(retake_heat));
  const uint32_t retake_score=word(e->b.save.bytes+0x1c);memcpy(snapshot,a,size);
  CHECK(!gh_enemy202_hit_0020a178(&retake,enemy,&player.view,3,&pc)&&!memcmp(snapshot,a,size)&&
   !memcmp(retake_heat,init->heat,sizeof(retake_heat))&&word(e->b.save.bytes+0x1c)==retake_score&&!memcmp(&random,&init->random,sizeof(random)));
  /* These consumers no longer read the already-consumed source packet. */
  memset(body->bytes+0x44,0,4);memset(body->bytes+0x4c,0,4);*source=NULL;const gh_actor_motion continuing=*m;
  for(unsigned bad=0;bad<16;bad++){
   if(!bad)e->resource.source.generation++;if(bad==1)m->original_call.release_previous=0;
   if(bad==2)m->original_call.candidate_offset++;if(bad==3)m->original_call.flags=0;
   if(bad==4)m->original_call.start_frame_bits=1;if(bad==5)m->original_call.blend_frames=3;
   if(bad==6)m->flags=0;if(bad==7)m->motion.offset++;if(bad==8)m->sequence_offset++;
   if(bad==9)m->b.borrowed_resource_snapshot_known=1;if(bad==10)model->motion_owner=NULL;
   if(bad==11)a[0x17c3]=2;if(bad==12)a[0x2f6]=0;if(bad==13)memcpy(a+0x54a,&(uint16_t){1},2);
   if(bad==14)m->original_call.complete=0;
   gh_enemy202_move denied={.stage=8,.player_aux_698_known=1};
   if(bad==15){denied.wait_resource=resource.source;denied.wait_resource.generation++;}
   uint8_t *input=malloc(size);CHECK(input);memcpy(input,a,size);
   int denied_status=gh_enemy202_move_00208be0(&denied,enemy,&player.view,elf,elf_size);
   if(!denied_status||denied.frontier!=(bad==15?0x24c0f0u:0x253de8u))
    fprintf(stderr,"MD2 fall repeat bad=%u status=%d pc=%x\n",bad,denied_status,denied.frontier);
   CHECK(denied_status&&denied.frontier==(bad==15?0x24c0f0u:0x253de8u)&&
    !memcmp(input,a,size)&&q.releases==2&&q.sounds==2&&!memcmp(retake_heat,init->heat,sizeof(retake_heat))&&
    word(e->b.save.bytes+0x1c)==retake_score&&!memcmp(&random,&init->random,sizeof(random)));free(input);
   memcpy(a,snapshot,size);*m=continuing;model->motion_owner=m;e->resource=resource;
  }
  for(unsigned sample=3;sample<=4;sample++){
   gh_enemy202_move resumed={.stage=8,.player_aux_698_known=1};
   CHECK(!gh_enemy202_move_bind_opacity(&resumed,&opacity)&&!gh_enemy202_move_bind_impact(&resumed,&fx)&&
    !gh_enemy202_move_00208be0(&resumed,enemy,&player.view,elf,elf_size)&&resumed.original_returned&&!resumed.death_effect_create.active&&
    m->sequence_time==(float)sample&&word(a+0x2f4)==0x10701u&&!(word(a+0x548)>>16)&&!word(a+0x17ac)&&word(a+0x17b4)==12&&
    !memcmp(receipt,&m->original_call,sizeof(receipt))&&q.releases==2&&q.sounds==2&&
    !memcmp(retake_heat,init->heat,sizeof(retake_heat))&&word(e->b.save.bytes+0x1c)==retake_score&&!memcmp(&random,&init->random,sizeof(random)));
   memcpy(snapshot,a,size);CHECK(!gh_enemy202_move_00208be0(&resumed,enemy,&player.view,elf,elf_size)&&
    !memcmp(snapshot,a,size)&&q.releases==2&&q.sounds==2&&!memcmp(&random,&init->random,sizeof(random)));
  }
  gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(emit);free(esp);
 }
 init->active_camera=active;init->camera=camera_state;*source=old_source;memcpy(body->bytes,packet,sizeof(packet));
 memcpy(init->heat,heat,sizeof(heat));init->random=random;memcpy(e->b.save.bytes+0x1c,&score,4);memcpy(a,saved,size);*model=old_model;*m=original;e->resource=resource;
 for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+i*0x220u,0x220);
 free(rd);free(core);free(parts);free(snapshot);free(saved);
 puts("PASS R103 MD2 mirrored lethal8CC/8E4 HP1/11/12 ->AC4/58:30, release+FX+sound resumes, next sample and96 incoming refusals");return 0;
}

/* Enter the real state-zero calls with the issued EM04 MD2 owner. Block
 * at the first sample so a retry must retain the exact C1 and RNG cursor. */
static int check_r103_md2_mirror(gh_enemy_ems *owner,gh_game_init_state *init,
 const uint8_t *elf,size_t elf_size,unsigned stamp,gh_disc *disc)
{
 gh_game_title_player *actor=NULL;gh_enemy_ems_live live={0};uint32_t handle;
 CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&
  !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
 if(stamp==4)CHECK(!check_r103_md2_mirror_fall(enemy,init,elf,elf_size,disc));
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
  if ((melee || state == 0x4b00 || state == 0x4500) && word(r + row + 4) != word(r + row + 8)) {
    const size_t other_sequence = word(r + row + (high ? 4 : 8));
    const gh_game_mt before_validation = init->random;
    /* 2355A8 latches the ordinary SEQ in s1;2355B0..2355C0 can
    * replace it for level5.235658 then passes that selected s1 to
    * 2A8578. The playback capability accepts either authored grab
    * column; the real selector/retry assertions below still require
    * this invocation's exact rank-selected candidate. */
    const int supported = gh_actor_motion_parameters_supported(&m->b, mot, other_sequence, 0, 10, 2);
    CHECK(state == 0x4b00 ? supported : !supported);
    CHECK(!memcmp(&before_validation, &init->random, sizeof(before_validation)));
  }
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
  if (cases[trial].pc == 0x213ea8) {
    /* Use the same registered mirrored 838 pair both before and at a
    * wrap. 2141EC can consume an unfinished stride. 214184 cannot. */
    const int wrap = state == 0x01000700;
    const float t = wrap ? (float)(m->motion.frames - 1) : 0.0f;
    memcpy(p + 0x430, &t, 4);
    memcpy(p + 0x444, &(float){1}, 4);
    memcpy(p + 0x3a8, &(float){1}, 4);
    memcpy(p + 0x618, &(float){16}, 4);
    memcpy(p + 0x16c0, &(float){1}, 4);
    memset(p + 0x738, 0, 4);
    p[0x1864] = 0;
    int ended;
    uint32_t sample_pc;
    CHECK(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &sample_pc) &&
          ended == wrap);
    const uint32_t endpoint = word(p + 0x430);
    move.substate67_stage = wrap ? 203 : 207;
    for (unsigned bad = 0; bad < 2; bad++) {
      if (bad)
        m->original_call.candidate_offset += 4;
      else
        memcpy(p + 0x430, &(uint32_t){endpoint + 1}, 4);
      CHECK(gh_enemy202_move_00208be0(&move, enemy, &player.view, elf, elf_size) &&
            move.frontier == 0x2705d8 && !memcmp(&expected, &init->random, sizeof(expected)));
      memcpy(p + 0x430, &endpoint, 4);
      m->original_call.candidate_offset = seq;
    }
    gh_enemy202_move_00208be0(&move, enemy, &player.view, elf, elf_size);
    if (word(p + 0x2f4) != 0x1300u)
      fprintf(stderr, "MD2 chase wrap%d pc%X stage%u action%X\n", wrap, move.frontier,
              move.substate67_stage, word(p + 0x2f4));
    CHECK(word(p + 0x2f4) == 0x1300u && move.frontier != 0x2705d8 &&
          !memcmp(&expected, &init->random, sizeof(expected)));
  }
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
