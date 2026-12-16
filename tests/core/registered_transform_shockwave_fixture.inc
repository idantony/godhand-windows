static void tf_wall_radial_component(gh_game_effects *effects,const gh_title_player_view *actor)
{
 gh_effect_view group;
 TM_CHECK(!gh_effect_est_at_00306030(effects,0x58,1,&group)&&group.size>=16+4*0x2f0);
 unsigned count=0;
 for(unsigned slot=0;slot<256;slot++){
  gh_effect_emitter_view emitter;
  if(gh_effect_create_emitter_at(effects,slot,&emitter)||emitter.actor!=actor||
     word(emitter.payload+0x18c)!=0x00010058)continue;
  TM_CHECK(gh_effect_knockdown_emitter_is_bound(&emitter));
  ++count;
  uint8_t payload[0x400]={0};tf_put(payload+0x220,2);uint32_t pc=0;
  float xyz[3]={0};
  if(emitter.record.bytes!=group.bytes+16){
   TM_CHECK(gh_effect_transform_position_00301c20(payload,effects,&emitter,0,1,xyz,&pc)&&
      pc==0x301c20&&word(payload+0x220)==2);continue;
  }
  gh_effect_emitter_view bad=emitter;bad.selector=NULL;
  TM_CHECK(gh_effect_transform_position_00301c20(payload,effects,&bad,0,1,xyz,&pc)&&pc==0x301c20&&
    gh_effect_transform_position_00301c20(payload,effects,&emitter,0,2,xyz,&pc)&&pc==0x301c20&&
    word(payload+0x220)==2&&!xyz[0]&&!xyz[1]&&!xyz[2]);
  /* This EST varies angle (2B8=100), not amplitude (2B9=0).
   * LCG(2) yields -1.484995 rad and the XY radius is 0.3. */
  TM_CHECK(emitter.record.bytes[0x2b8]==100&&!emitter.record.bytes[0x2b9]&&
    !gh_effect_transform_position_00301c20(payload,effects,&emitter,0,1,xyz,&pc)&&!pc&&
    word(payload+0x220)==0x305f0c13u&&xyz[0]>-.29891f&&xyz[0]<-.29888f&&
    xyz[1]>.02569f&&xyz[1]<.02573f&&!xyz[2]);
 }
 TM_CHECK(count==4);
 puts("PASS registered own220 wall CORE58:1 four emitters, row0 only, three local draws, owner/scale negatives");
}

/* No playback in this component. Refuse each direct request once and verify
 * that resuming Move only repeats the outstanding operation. */
typedef struct {const gh_enemy_entry *entry;unsigned pending,done,wall;} tf_recoil_cues;
static gh_actor_motion_status tf_recoil_sound(void *context,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 tf_recoil_cues *check=context;const gh_enemy_entry *e=check->entry;
 TM_CHECK(cue->model==&e->initialize.model.model&&cue->actor->bytes==e->object.view.bytes);
 if(!cue->sequence_owner){
  TM_CHECK(check->done<3&&cue->bank==(int)(check->done==2)&&
   cue->program==(check->done==0?0x2b:check->done==1?0x2e:(int)word(cue->actor->bytes+0x424)+12));
  if(!check->pending){check->pending=1;*handle=0;*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
  check->pending=0;++check->done;
 }else if(death_half(cue->actor->bytes+0x2f4)==0x401){
  gh_sequence_sound_proof proof;
  TM_CHECK(check->wall<2&&gh_actor_motion_sequence_sound_proof(cue,&proof)&&
    proof.model==cue->model&&!proof.source_bank&&!proof.source_flags&&!proof.variations&&
    !proof.record_index&&proof.source_program==(check->wall?0xb4:7)&&proof.source_program==cue->program&&
    proof.resource==e->resource.bytes&&proof.resource_bytes==e->resource.file_extent&&
    proof.sequence_offset==word(proof.resource+(check->wall?0x588:0x57c))&&
    gh_actor_motion_bound_transform_wall(cue->sequence_owner,check->wall));
  ++check->wall;
 }
 *pc=0;*handle=1;return GH_ACTOR_MOTION_OK;
}

static void tf_recoil_component(gh_enemy_entry *e,gh_enemy_devil_finish *finish,
 const gh_enemy_actor_bindings *b,gh_actor_motion *m,gh_effect_create_bindings fx,
 gh_title_player_view *player,const gh_enemy202_hit_call *damage)
{
 uint8_t *p=e->object.view.bytes;const gh_actor_motion saved=*m;
 fx.storage.actor_match=gh_effect_create_actor_match;fx.storage.context=fx.storage.effects;
 original_motion_release_fixture release={&fx,&e->object.view,0,0,0};
 tf_recoil_cues sound={.entry=e};m->b.sound=tf_recoil_sound;m->b.sound_context=&sound;
 m->b.effect=original_motion_release;m->b.context=&release;
 gh_game_pl_camera camera={0};gh_game_camera *old=e->b.init->active_camera;
 TM_CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&e->b.init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 e->b.init->active_camera=camera.identity;
 float eye[4];memcpy(eye,e->object.view.alias_f0,16);eye[1]+=4;eye[3]=1;
 float target[4];memcpy(target,eye,16);target[2]+=3;
 memcpy(camera.fields+0x210,eye,16);memcpy(camera.fields+0x200,target,16);
 gh_object_opacity_environment opacity={e->b.init,&camera,player,1};
 gh_enemy_actor_bindings bindings=*b;
 bindings.effect=original_motion_release;bindings.effect_context=&release;
 const gh_enemy_move_actor rt={e,&bindings,&finish->nodes,&finish->hitareas,m,&finish->timers};
 gh_game_effects *saved_effects=e->b.effects;e->b.effects=fx.storage.effects;
 uint8_t *body=finish->hitareas.units[0].bytes;
 /* This component enters at SELECT_AI, after the normal pre-move position snapshot. */
 memcpy(p+0x490,e->object.view.alias_f0,12);
 tf_put(body+0x18,0x3f800000);tf_put(p+0x5a8,0x3f800000);tf_put(p+0x1704,0);
 tf_put(p+0x250,word(p+0x250)&~0x8000u);
 tf_put((uint8_t*)e->b.work+0x5e4,word((uint8_t*)e->b.work+0x5e4)&~0x20000000u);
 gh_enemy202_move move={.stage=8,.devil_selector=transform_reaction_unused_selector,
    .damage=*damage,.impact_bindings=fx};
 TM_CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
 const gh_game_mt start=e->b.init->random;
 for(unsigned bad=0;bad<3;++bad){
  gh_enemy202_move denied=move;
  if(bad==0)++e->resource.source.generation;
  if(bad==1)tf_put(body+0x4c,79);
  if(bad==2)denied.damage.effect=7;
  uint8_t before[GH_EM202_BYTES];memcpy(before,p,sizeof(before));
  TM_CHECK(gh_enemy_devil_move_00208be0(&denied,&rt,player,e->b.boot_elf,e->b.boot_elf_bytes)&&
   denied.frontier==0x24c0f0&&!memcmp(before,p,sizeof(before))&&!memcmp(&start,&e->b.init->random,sizeof(start)));
  if(bad==0)--e->resource.source.generation;
  if(bad==1)tf_put(body+0x4c,80);
 }
 gh_actor_motion_status status=gh_enemy_devil_move_00208be0(&move,&rt,player,e->b.boot_elf,e->b.boot_elf_bytes);
 for(unsigned cue=0;cue<3;++cue){
  if(!status||move.frontier!=0x2cba48)fprintf(stderr,"TF_RECOIL cue%u pc%08x status%u stage%u sub%u row%zx\n",
    cue,move.frontier,status,move.state1_phase,move.substate67_stage,(size_t)move.reaction_resource_offset);
  TM_CHECK(status&&move.frontier==0x2cba48&&sound.pending&&sound.done==cue&&
    move.wait_resource.owner&&!move.enemy&&move.pending_ai_pc==0x24f638);
  const gh_game_mt paused=e->b.init->random;
  ++move.wait_resource.generation;
  TM_CHECK(gh_enemy_devil_move_00208be0(&move,&rt,player,e->b.boot_elf,e->b.boot_elf_bytes)&&
    move.frontier==0x24c0f0&&sound.done==cue&&!memcmp(&paused,&e->b.init->random,sizeof(paused)));
  --move.wait_resource.generation;
  status=gh_enemy_devil_move_00208be0(&move,&rt,player,e->b.boot_elf,e->b.boot_elf_bytes);
  if(cue<2){
   gh_game_mt expected=paused;
   if(cue==1){
    uint32_t side,row;TM_CHECK(!gh_game_mt_next_0030f348(&expected,&side)&&!gh_game_mt_next_0030f348(&expected,&row));
    TM_CHECK(p[0x17c3]==(side&1)&&move.reaction_resource_offset==0x548+8*(row%3));
   }
   TM_CHECK(!memcmp(&expected,&e->b.init->random,sizeof(expected)));
  }
 }
 if(status)fprintf(stderr,"TF_RECOIL first pc%08x status%u stage%u sub%u row%zx vt%x packed%x hp%u\n",
    move.frontier,status,move.state1_phase,move.substate67_stage,(size_t)move.reaction_resource_offset,
    word(p+0x214),word(p+0x2f4),death_half(p+0x54a));
 TM_CHECK(!status&&move.original_returned&&sound.done==3&&
   gh_actor_motion_bound_transform_recoil(m,0)&&!gh_actor_motion_bound_transform_recoil(m,1));
 TM_CHECK(word(p+0x54c)==0x40400000&&finish->hitareas.created[5]&&
    death_half(finish->hitareas.units[5].bytes+0x46)==0x2e&&word(finish->hitareas.units[5].bytes+0x4c)==10);
 unsigned frames=1,landed=0;
 while(death_half(p+0x2f4)==0x301&&frames<180){
  const unsigned step=p[0x2f6];
  memcpy(p+0x490,e->object.view.alias_f0,12);
  gh_enemy202_move next={.stage=8,.devil_selector=transform_reaction_unused_selector,.impact_bindings=fx};
  TM_CHECK(!gh_enemy202_move_bind_opacity(&next,&opacity));
  status=gh_enemy_devil_move_00208be0(&next,&rt,player,e->b.boot_elf,e->b.boot_elf_bytes);
  if(status)fprintf(stderr,"TF_RECOIL frame%u step%u pc%08x status%u stage%u sub%u row%zx SEQ%x\n",
    frames,step,next.frontier,status,next.state1_phase,next.substate67_stage,(size_t)next.reaction_resource_offset,
    death_half(p+0x3ac));
  TM_CHECK(!status&&next.original_returned&&!next.enemy);
  if(step==2)++landed;
  TM_CHECK(gh_actor_motion_bound_transform_recoil(m,landed!=0));
  ++frames;
 }
 TM_CHECK(!landed&&word(p+0x2f4)==0x20401&&death_half(p+0x54a)==118&&sound.done==3);
 const gh_game_mt wall_start=e->b.init->random;
 p[0x17c1]=1;tf_put(p+0x618,0x3f800000); /* 251BC4 bypasses the ordinary short-range draw. */
 unsigned wall_frames=0,recovered=0,root_packets=0;
 while(death_half(p+0x2f4)==0x401&&wall_frames<180){
  const unsigned step=p[0x2f6];
  memcpy(p+0x490,e->object.view.alias_f0,12);
  gh_enemy202_move next={.stage=8,.devil_selector=transform_reaction_unused_selector,.impact_bindings=fx};
  TM_CHECK(!gh_enemy202_move_bind_opacity(&next,&opacity));
  if(step==2||step==4){
   gh_enemy202_move bad=next;const uint32_t blend=m->original_call.blend_frames;
   ++m->original_call.blend_frames;
   TM_CHECK(gh_enemy_devil_move_00208be0(&bad,&rt,player,e->b.boot_elf,e->b.boot_elf_bytes)&&
      bad.frontier==0x24c0f0&&p[0x2f6]==step&&death_half(p+0x54a)==118);
   m->original_call.blend_frames=blend;
  }
  if(step==2)next.impact_bindings.storage.effects=NULL;
  status=gh_enemy_devil_move_00208be0(&next,&rt,player,e->b.boot_elf,e->b.boot_elf_bytes);
  if(step==2){
   TM_CHECK(status&&next.frontier==0x306528&&!next.death_effect_cursor&&death_half(p+0x3ae)==1&&
     p[0x3b0]==0x58&&p[0x3b1]==1&&p[0x2f6]==3);
   const gh_game_mt paused=e->b.init->random;
   const uint32_t sample=word(p+0x430);
   next.impact_bindings.storage.effects=fx.storage.effects;
   p[0x3b1]=2;
   TM_CHECK(gh_enemy_devil_move_00208be0(&next,&rt,player,e->b.boot_elf,e->b.boot_elf_bytes)&&
      next.frontier==0x14fb48&&!next.death_effect_cursor&&word(p+0x430)==sample);
   p[0x3b1]=1;
   status=gh_enemy_devil_move_00208be0(&next,&rt,player,e->b.boot_elf,e->b.boot_elf_bytes);
   TM_CHECK(word(p+0x430)==sample&&!memcmp(&paused,&e->b.init->random,sizeof(paused)));
  }
  if(status)fprintf(stderr,"TF_RECOIL wall%u step%u pc%08x status%u stage%u sub%u SEQ%x\n",
    wall_frames,step,next.frontier,status,next.state1_phase,next.substate67_stage,death_half(p+0x3ac));
  TM_CHECK(!status&&next.original_returned&&!next.enemy&&death_half(p+0x54a)==118);
  if(next.death_effect_cursor){
   if(!root_packets)tf_wall_radial_component(fx.storage.effects,&e->object.view);
   TM_CHECK(next.death_effect_cursor==1&&next.death_effect_create.complete&&
     next.death_effect_create.request.index==root_packets+1&&
     next.death_effect_create.count==(root_packets?1:4));
   ++root_packets;
  }
  if(step==4)++recovered;
  TM_CHECK(gh_actor_motion_bound_transform_wall(m,recovered!=0));
  if(!recovered)TM_CHECK(death_half(finish->hitareas.units[5].bytes+0x46)==0x2e&&
    word(finish->hitareas.units[5].bytes+0x4c)==1);
  ++wall_frames;
 }
 TM_CHECK(wall_frames<180&&recovered==1&&root_packets==2&&word(p+0x2f4)==0xe01&&sound.done==3&&sound.wall==2&&
   !memcmp(&wall_start,&e->b.init->random,sizeof(wall_start)));
 printf("PASS own220 wall 0401 step2 -> 0E01 in %u updates, no second charge or short-range MT\n",wall_frames);
 gh_game_mt expected=wall_start;uint32_t draw;
 TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
 unsigned timer=5;
 if(!(draw&1u)){TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));timer=draw%90u+30u;}
 const size_t row=(death_half(p+0x3ac)&0x200)?0x1ce8:0x1cf0;
 for(unsigned frame=0;frame<2;frame++){
  gh_enemy202_move wait={.stage=8,.devil_selector=transform_reaction_unused_selector,.impact_bindings=fx};
  TM_CHECK(!gh_enemy202_move_bind_opacity(&wait,&opacity));
  memcpy(p+0x490,e->object.view.alias_f0,12);
  status=gh_enemy_devil_move_00208be0(&wait,&rt,player,e->b.boot_elf,e->b.boot_elf_bytes);
  if(status)fprintf(stderr,"TF_RECOIL wait%u pc%08x stage%u sub%u\n",frame,wait.frontier,wait.state1_phase,wait.substate67_stage);
  TM_CHECK(!status&&wait.original_returned&&word(p+0x2f4)==0x00010e01&&
    word(p+0x5f0)==timer-frame-1&&m->motion.offset==word(e->resource.bytes+row)&&
    !memcmp(&expected,&e->b.init->random,sizeof(expected)));
 }
 printf("PASS own220 24F638 ->%08x HP%u, %u updates, exact mirror/row MT, three cue retries, stale-owner refusals\n",
    word(p+0x2f4),death_half(p+0x54a),frames);
 /* Exercise the real release of the registered C1 and the two clocks using
  * the same owner. Only the component starts directly at the lethal Take. */
 tf_put(p+0x548,330);tf_put(p+0x2f4,0x0202);tf_put(p+0x16d4,0x08100000);
 tf_put(p+0x240,0x3f800000);tf_put(p+0x5a8,0x3f800000);
 uint8_t *save=e->b.save.bytes;
 const uint8_t manager=e->b.init->enemies[0x53e];
 const uint8_t gate=e->b.init->enemies[0x539];
 const uint8_t *heat=(const uint8_t *)e->b.boot_elf+0x3bf160-0xff000;
 unsigned row_rank=0;
 while(row_rank<5&&(int32_t)word(heat+row_rank*4)<=(int16_t)death_half(save+0x1c))++row_rank;
 if(row_rank>=3)row_rank=4;
 const uint8_t *local=save+0x8c+2*row_rank,*total=save+0xbac+2*row_rank;
 TM_CHECK(!death_half(local)&&!death_half(total));
 /* Probe 25E600 before any actor mutation. A live R105 owner must reach
  * 26A938. A stale resource, nonzero HP or a lost special bit cannot. */
 const int16_t before_fade_room=e->b.work->room;
 e->b.work->room=0x105;
 TM_CHECK(!word(p+0x6e4));tf_put(p+0x6e4,1);
 for(unsigned test=0;test<4;test++){
  gh_enemy202_move probe={.stage=8,.devil_selector=transform_reaction_unused_selector,.impact_bindings=fx};
  TM_CHECK(!gh_enemy202_move_bind_opacity(&probe,&opacity));
  if(!test)++e->resource.source.generation;
  if(test==1)p[0x54a]=1;
  if(test==2)tf_put(p+0x16d4,0x08000000);
  status=gh_enemy_devil_move_00208be0(&probe,&rt,player,e->b.boot_elf,e->b.boot_elf_bytes);
  if(!test)--e->resource.source.generation;
  if(test==1)p[0x54a]=0;
  if(test==2)tf_put(p+0x16d4,0x08100000);
  TM_CHECK(status&&probe.frontier==(test==3?0x26a938:0x25e600)&&!probe.death_phase&&
     !death_half(local)&&!death_half(total)&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
 }
 tf_put(p+0x6e4,0);e->b.work->room=before_fade_room;
 for(unsigned frame=0;frame<15;++frame){
  gh_enemy202_move fade={.stage=8,.devil_selector=transform_reaction_unused_selector,.impact_bindings=fx};
  TM_CHECK(!gh_enemy202_move_bind_opacity(&fade,&opacity));
  memcpy(p+0x490,e->object.view.alias_f0,12);
  if(!frame){
   release.reject=1;
   status=gh_enemy_devil_move_00208be0(&fade,&rt,player,e->b.boot_elf,e->b.boot_elf_bytes);
   if(fade.frontier!=0x306200)fprintf(stderr,"TF_FADE release pc%08x phase%u status%u\n",fade.frontier,fade.death_fade_phase,status);
   TM_CHECK(status&&fade.frontier==0x306200&&!death_half(local)&&!p[0x2f6]);
   ++e->resource.source.generation;
   TM_CHECK(gh_enemy_devil_move_00208be0(&fade,&rt,player,e->b.boot_elf,e->b.boot_elf_bytes)&&!death_half(total));
   --e->resource.source.generation;
   tf_put(p+0x704,1);
   status=gh_enemy_devil_move_00208be0(&fade,&rt,player,e->b.boot_elf,e->b.boot_elf_bytes);
   TM_CHECK(status&&fade.frontier==0x1cf4a8&&!death_half(total)&&!death_half(local)&&
     word(p+0x600)==0x41700000&&word(p+0x604)==0x41900000);
   tf_put(p+0x704,0);
  }
  if(frame==14)fade.impact_bindings.storage.effects=NULL;
  status=gh_enemy_devil_move_00208be0(&fade,&rt,player,e->b.boot_elf,e->b.boot_elf_bytes);
  if(status&&frame!=14)fprintf(stderr,"TF_FADE %u pc%08x phase%u sub%u status%u\n",
     frame,fade.frontier,fade.death_fade_phase,fade.substate67_stage,status);
  if(frame==14){
   gh_effect_create_call *call=&fade.death_effect_create;
   TM_CHECK(status&&!fade.original_returned&&fade.frontier==0x306528&&call->active&&!call->complete&&
     call->request.actor==&e->object.view&&call->request.bank==0x58&&call->request.index==0x3d&&
     !call->request.mode&&call->request.selector==-1);
   TM_CHECK(gh_enemy_devil_move_00208be0(&fade,&rt,player,e->b.boot_elf,e->b.boot_elf_bytes)&&
     fade.frontier==0x306528&&!word(p+0x600));
  }else TM_CHECK(!status&&fade.original_returned);
  float time;memcpy(&time,p+0x600,4);
  TM_CHECK(time==(float)(14-frame)&&word(p+0x604)==0x41900000&&!word(p+0x608)&&
    word(p+0x240)==word(p+0x244)&&word(p+0x244)==word(p+0x248)&&(frame<9||!word(p+0x240))&&
    word(p+0x2f4)==0x10202&&!(word(p+0x16d4)&2u)&&!death_half(p+0x54a)&&
    death_half(local)==1&&death_half(total)==1&&e->b.init->enemies[0x53e]==manager&&
    e->b.init->enemies[0x539]==gate&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
  if(frame==14){
   gh_effect_create_call *call=&fade.death_effect_create;
   TM_CHECK(!gate);
   for(unsigned bad=0;bad<5;++bad){
    gh_effect_create_request q=call->request;
    gh_effect_create_bindings bindings=fx;
    if(!bad)bindings.model=NULL;
    if(bad==1)++e->resource.source.generation;
    if(bad==2)q.mode=-1;
    if(bad==3)p[0x2f6]=0;
    if(bad==4)p[0x54a]=1;
    gh_effect_create_call denied={0};
    TM_CHECK(!gh_effect_create_begin(&denied,&q)&&gh_game_effect_create_00306528(&denied,&bindings)&&
      denied.frontier==0x304db0&&!denied.serial&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
    if(bad==1)--e->resource.source.generation;
    p[0x2f6]=1;p[0x54a]=0;
   }
   fade.impact_bindings=fx;fade.impact_bindings.random=NULL;
   status=gh_enemy_devil_move_00208be0(&fade,&rt,player,e->b.boot_elf,e->b.boot_elf_bytes);
   if(fade.frontier!=0x31cfe0)fprintf(stderr,"TF_BURST pc%08x row%u stage%u\n",fade.frontier,call->row,call->stage);
   TM_CHECK(status&&fade.frontier==0x31cfe0&&call->row==7&&call->stage==2&&
      !e->b.init->enemies[0x539]&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
   const unsigned paused=call->serial;
   fade.impact_bindings=fx;
   status=gh_enemy_devil_move_00208be0(&fade,&rt,player,e->b.boot_elf,e->b.boot_elf_bytes);
   if(status)fprintf(stderr,"TF_BURST resume pc%08x index%x row%u stage%u\n",fade.frontier,call->request.index,call->row,call->stage);
   TM_CHECK(!status&&fade.original_returned&&call->complete&&call->original_return&&call->request.index==0x3e&&
     call->serial==paused+7&&e->b.init->enemies[0x539]==15&&word(p+0x608)==0x40800000&&
     !word(p+0x600)&&word(p+0x604)==0x41900000&&death_half(local)==1&&death_half(total)==1);
   gh_effect_view est[2];
   for(unsigned i=0;i<2;i++)TM_CHECK(!gh_effect_est_at_00306030(fx.storage.effects,0x58,0x3d+i,&est[i]));
   uint32_t seeds[15];
   for(unsigned i=0;i<15;i++){
    const uint8_t *row=est[i==14].bytes+16+(i==14?0:i)*0x2f0;
    seeds[i]=row[0x28e];
    if(!seeds[i])TM_CHECK(!gh_game_mt_next_0030f348(&expected,seeds+i));
   }
   unsigned seen=0,first_slot=256;
   for(unsigned slot=0;slot<256;slot++){
    gh_effect_emitter_view v;
    if(gh_effect_create_emitter_at(fx.storage.effects,slot,&v)||v.serial<paused-7||v.serial>paused+7)continue;
    unsigned i=v.serial-(paused-7);
    const uint8_t *row=est[i==14].bytes+16+(i==14?0:i)*0x2f0;
    TM_CHECK(!(seen&(1u<<i))&&v.initialized&&v.actor==&e->object.view&&v.selector==v.actor&&v.record.bytes==row&&
      word(v.payload+0x220)==seeds[i]&&word(v.payload+0xf0)==(i?0x44fd58:0x44fc98));
    if(i==14)TM_CHECK(!v.model&&!v.part&&row[0xbe]==0xfc);
    else TM_CHECK(v.model==m->b.model&&v.part==v.model->parts+row[0xbe]);
    if(i>=8&&i<=13){
     uint8_t next[0x400]={0};tf_put(next+0x220,2);
     float position[3]={0};uint32_t pc=0;gh_effect_emitter_view bad=v;
     ++bad.serial;
     TM_CHECK(gh_effect_transform_position_00301c20(next,fx.storage.effects,&bad,0,1,position,&pc)&&
       pc==0x301c20&&word(next+0x220)==2);
     bad=v;bad.part=v.model->parts;
     TM_CHECK(gh_effect_transform_position_00301c20(next,fx.storage.effects,&bad,0,1,position,&pc)&&
       pc==0x301c20&&word(next+0x220)==2);
     TM_CHECK(!gh_effect_transform_position_00301c20(next,fx.storage.effects,&v,0,1,position,&pc)&&
       !pc&&word(next+0x220)==0x305f0c13u&&position[0]<-.1992f&&position[0]>-.1994f&&
       position[1]>.0256f&&position[1]<(i==8?.043f:.0258f)&&!position[2]);
    }
    if(!i){
     first_slot=slot;
     TM_CHECK(!memcmp(v.payload+0x240,row+0x248,12)&&word(v.payload+0x24c)==0x3f800000&&!v.payload[0x254]);
    }
    seen|=1u<<i;
   }
   TM_CHECK(seen==0x7fff&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
   puts("PASS own220 25F690: 14 attached rows, 292F18, one partless flash, 2 MT, row7 resume, five refusals");
   gh_effect_emitter_view root;
   TM_CHECK(first_slot<256&&!gh_effect_create_emitter_at(fx.storage.effects,first_slot,&root)&&
     gh_effect_devil_emitter_is_bound(fx.storage.effects,&root)&&root.part==root.model->parts&&
     !death_half(root.payload+0x18a));
   uint8_t before[0x260];memcpy(before,root.payload,sizeof(before));
   for(unsigned bad=0;bad<5;++bad){
    gh_effect_emitter_view stale=root;uint32_t pc=0;
    if(!bad)++stale.serial;
    if(bad==1)stale.part++;
    if(bad==2)stale.selector=NULL;
    if(bad==3)++e->resource.source.generation;
    TM_CHECK(gh_effect_transform_detach_00304a48(fx.storage.effects,first_slot,&stale,
     bad==4?NULL:b->atan_coeff,GH_STATIC_BINARY32_REFERENCE,&pc)&&pc==(bad==4?0x147c88u:0x304a48u)&&
     !memcmp(root.payload,before,sizeof(before))&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
    if(bad==3)--e->resource.source.generation;
   }
   gh_effects_frame_globals globals={0};gh_game_scene_aux profile={0};uint32_t ticks=0;
   TM_CHECK(!gh_effects_frame_globals_from_elf(&globals,e->b.boot_elf,e->b.boot_elf_bytes));
   TM_CHECK(!gh_effects_frame_set_speed_00292f38(&globals,e->b.init,&globals.canonical_ratio_754c48,0x3f800000));
   tf_put((uint8_t*)e->b.work+0x574,0x3f800000);
   gh_game_effects_frame frame_fx={.emitter_index=first_slot};
   gh_display_state display={0};
   TM_CHECK(!gh_display_state_from_elf(&display,e->b.boot_elf,e->b.boot_elf_bytes)&&
     !gh_display_static_initialize_002a48a8(&display,1,0xffff));
   /* As in the ESP07 projection fixture, use a controlled matrix only
    * on this component's camera, independent of the gameplay capture. */
   const float matrix[16]={[12]=2048,[13]=2000,[15]=1};
   memcpy(camera.fields,matrix,sizeof(matrix));
   const gh_effects_frame_bindings fb={.storage=fx.storage,.work=e->b.work,.init=e->b.init,
    .globals=&globals,.profile=&profile,.clock=rise_clock,.clock_context=&ticks,.atan_coeff=b->atan_coeff,
    .policy=GH_STATIC_BINARY32_REFERENCE,.actors=b->actors,.current_player=player,.camera=&camera,.display=&display};
   /* A real 304A48 pause after 2FA350 consumed one tick. */
   root.payload[0x18a]=3;
   gh_effect_status update=gh_game_effects_frame_update_0030f228(&frame_fx,&fb);
   TM_CHECK(update&&frame_fx.frontier==0x304a48&&frame_fx.emitter_stage==8&&
     word(root.payload+0x228)==0x3f800000&&!word(root.payload+0x180)&&
     !memcmp(&expected,&e->b.init->random,sizeof(expected)));
   root.payload[0x18a]=0;
   update=gh_game_effects_frame_update_0030f228(&frame_fx,&fb);
   if(update)fprintf(stderr,"TF_BURST update pc%08x status%u stage%u emitter%u/%u initial%u serial%u left%d spawn%u esp%u time%x MT%u\n",
      frame_fx.frontier,update,frame_fx.stage,frame_fx.emitter_index,frame_fx.emitter_stage,first_slot,
      frame_fx.emitter_serial,frame_fx.emitter_spawn_count,frame_fx.esp_started,frame_fx.esp_call.stage,
      word(root.payload+0x180),e->b.init->random.index);
   gh_effect_emitter_view detached;
   TM_CHECK(!gh_effect_create_emitter_at(fx.storage.effects,first_slot,&detached)&&
     !detached.part&&!detached.model&&detached.actor==root.actor&&detached.serial==root.serial&&
     gh_effect_transform_root_emitter_is_bound(fx.storage.effects,&detached)&&
     !gh_effect_devil_emitter_is_bound(fx.storage.effects,&root));
   unsigned born=0;
   for(unsigned j=0;j<1024;++j){
    gh_effect_esp_view child;
    if(gh_effect_create_esp_at(fx.storage.effects,j,&child)||child.emitter_serial!=root.serial)continue;
    TM_CHECK(child.actor==root.actor&&child.selector==root.actor&&child.initialized&&!child.type&&
      child.parent_emitter==(int)first_slot&&child.parent_serial==root.serial&&
      !child.payload[0x103]&&(word(child.payload+0x11c)&0x8000)&&
      gh_effect_devil_esp_is_bound(fx.storage.effects,&child)&&
      gh_effect_transform_burst_part(fx.storage.effects,j,child.serial)==root.part&&
      !gh_effect_transform_burst_part(fx.storage.effects,j,child.serial+1));
    ++born;
   }
   fprintf(stderr,"TF_BURST born%u elapsed%x MT%u->%u\n",born,word(root.payload+0x228),expected.index,e->b.init->random.index);
   TM_CHECK(!update&&born==12&&word(root.payload+0x228)==0x3f800000);
   /* Use the same engine and owner for the delayed emitters. Row 8 starts
    * ten clocks after the radial burst. Verify all six move past creation. */
   unsigned moved=0,distortion=0;
   for(unsigned age=2;age<=62;++age){
    frame_fx=(gh_game_effects_frame){.emitter_index=first_slot};
    update=gh_game_effects_frame_update_0030f228(&frame_fx,&fb);
    if(update)fprintf(stderr,"TF_FADE clock%u pc%08x status%u stage%u emitter%u/%u first%u esp%u/%u child%u step%u\n",
      age,frame_fx.frontier,update,frame_fx.stage,frame_fx.emitter_index,frame_fx.emitter_stage,
      first_slot,frame_fx.esp_index,frame_fx.esp_stage,frame_fx.esp_call.slot,frame_fx.esp_call.stage);
    TM_CHECK(!update);
    if(age==11||age==12){
     for(unsigned index=0;index<1024;++index){
      gh_effect_esp_view child;
      if(gh_effect_create_esp_at(fx.storage.effects,index,&child)||child.actor!=root.actor||
         word(child.payload+0x23a)!=0x003d0058u)continue;
      if(age==12&&child.type==7){
       gh_effect_esp_view stale=child;++stale.serial;
       TM_CHECK(child.record.bytes==est[0].bytes+16+7*0x2f0&&child.initialized&&
         gh_effect_esp_type7_record_bound(fx.storage.effects,&child)&&
         !gh_effect_esp_type7_record_bound(fx.storage.effects,&stale)&&
         child.payload[0x2cc]==30&&child.payload[0x2ce]==3&&globals.distortion_ready_61b644&&
         word(child.payload+0x2c0)==0x43800000&&word(child.payload+0x2c4)==0x43300000&&
         word(child.payload+0x2c8)==0x46c35000);
       ++distortion;
      }
      if(age!=11)continue;
      for(unsigned i=8;i<=13;i++)if(child.record.bytes==est[0].bytes+16+i*0x2f0){
       TM_CHECK(child.initialized&&!child.type&&gh_effect_devil_esp_is_bound(fx.storage.effects,&child)&&
         word(child.payload+0x26c)&&word(child.payload+0x270));
       moved|=1u<<(i-8);
      }
     }
    }
   }
   TM_CHECK(moved==63&&distortion==1);
   puts("PASS transform 58:3D radial slots, 301C20 and 2FD610, all six rows through 62 clocks");
   /* Replay the manager/backing lifetime split from the stock removal.
    * Neither the retired emitter slot nor a newer resource generation
    * can grant a particle permission to keep a native actor pointer. */
   const uint32_t state=word(p+0x2f4),flags=word(p+0x250),behavior=word(p+0x16d4);
   const gh_game_mt before_unlink=e->b.init->random;
   unsigned slots[1024],count=0,paused_count=0,hidden=0;
   for(unsigned i=0;i<1024;++i){
    gh_effect_esp_view child;
    if(gh_effect_create_esp_at(fx.storage.effects,i,&child)||child.actor!=&e->object.view||
       word(child.payload+0x23a)!=0x003d0058u)continue;
    TM_CHECK(child.initialized&&child.parent_emitter==-1&&!child.parent_serial&&
      child.previous==-1&&child.next==-1&&!word(child.payload+0x120));
    slots[count++]=i;
    const uint32_t bit=UINT32_C(0x80000000)>>(i&31);
    const uint8_t *mask=fx.storage.esp+0x100000+4*(i>>5);
    paused_count+=!!(word(mask+0x80)&bit);
    hidden+=!!(word(mask+0x100)&bit);
   }
   fprintf(stderr,"TF_FADE_REFS clock62 %u paused%u hidden%u\n",count,paused_count,hidden);
   TM_CHECK(count==41&&paused_count==21&&hidden==10&&e->published);
   e->published=0;
   tf_put(p+0x2f4,0x00040202);tf_put(p+0x16d4,behavior|2u);
   tf_put(p+0x250,0x00210020);
   gh_effect_esp_view particle;
   TM_CHECK(gh_effect_create_esp_at(fx.storage.effects,slots[0],&particle));
   tf_put(p+0x250,0x80210020);
   ++e->resource.source.generation;
   TM_CHECK(gh_effect_create_esp_at(fx.storage.effects,slots[0],&particle));
   --e->resource.source.generation;
   for(unsigned i=0;i<count;++i){
    TM_CHECK(!gh_effect_create_esp_at(fx.storage.effects,slots[i],&particle)&&
      gh_effect_devil_esp_is_bound(fx.storage.effects,&particle)&&!particle.retired_actor.valid);
   }
   for(unsigned age=63;age<=67;++age){
    if(age==64){
     tf_put(p+0x250,0xa0210020);
     TM_CHECK(!gh_effect_create_prepare_actor_retirement(fx.storage.effects,&e->object.view)&&
       !gh_effect_create_prepare_actor_retirement(fx.storage.effects,&e->object.view));
     ++e->resource.source.generation;
    }
    frame_fx=(gh_game_effects_frame){.emitter_index=first_slot};
    update=gh_game_effects_frame_update_0030f228(&frame_fx,&fb);
    if(update)fprintf(stderr,"TF_FADE_REFS clock%u pc%08x slot%u stage%u\n",age,frame_fx.frontier,
      frame_fx.esp_index,frame_fx.esp_stage);
    TM_CHECK(!update);
    unsigned remaining=0;
    for(unsigned k=0;k<count;++k){
     const unsigned i=slots[k];
     if(!(word(fx.storage.esp+0x100000+4*(i>>5))&(UINT32_C(0x80000000)>>(i&31))))continue;
     TM_CHECK(!gh_effect_create_esp_at(fx.storage.effects,i,&particle)&&
       gh_effect_devil_esp_is_bound(fx.storage.effects,&particle));
     if(age>=64)TM_CHECK(!particle.actor&&!particle.selector&&particle.retired_actor.valid);
     ++remaining;
    }
    fprintf(stderr,"TF_FADE_REFS clock%u remain%u\n",age,remaining);
    if(age==63)TM_CHECK(remaining==31);
    if(age==67)TM_CHECK(!remaining);
   }
   --e->resource.source.generation;
   tf_put(p+0x2f4,state);tf_put(p+0x250,flags);tf_put(p+0x16d4,behavior);e->published=1;
   TM_CHECK(!memcmp(&before_unlink,&e->b.init->random,sizeof(before_unlink)));
   puts("PASS transform removal: unlinked EMS, hidden destructor, paused distortion, retained world particles, MT unchanged");
  }
 }
 puts("PASS own220 0202 special fade: C1 release, 15/18, one FF tally, no early reward, 58:3D retry");
 *m=saved;e->b.init->active_camera=old;e->b.effects=saved_effects;
}

/* A real transform resource and a factory-created OM3BE. Place its attack
 * box at a registered body for this component only; the production replay
 * supplies the actual trajectory, timer and collision. */
static void transform_shockwave_component(gh_disc *disc,gh_enemy_entry *e,
 gh_enemy_devil_finish *finish,const gh_enemy_actor_bindings *b,gh_actor_motion *m,
 const gh_effect_create_bindings *effects)
{
 gh_game_init_state *init=e->b.init,*prior=malloc(sizeof(*prior));TM_CHECK(prior);*prior=*init;
 struct gh_hitarea_native *prior_native=malloc(sizeof(*prior_native));
 TM_CHECK(prior_native&&init->hitarea_native);*prior_native=*init->hitarea_native;
 uint8_t *a=e->object.view.bytes,saved[GH_EM202_BYTES],packet[0x70];memcpy(saved,a,sizeof(saved));
 const gh_boot_work work=*e->b.work;const gh_core_save_view old_save=e->b.save;
 gh_hitarea_object *body=&finish->hitareas.units[0];TM_CHECK(body->size<=sizeof(packet));
 memcpy(packet,body->bytes,body->size);
 uint8_t save[GH_CORE_SAVE_BYTES]={0};e->b.save=(gh_core_save_view){save,sizeof(save)};
 _Alignas(16) uint8_t pl[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player={0};
 TM_CHECK(!gh_title_player_construct_00107e40(pl,sizeof(pl),&player));
 memcpy(pl+0x2fe,&(uint16_t){0x100},2);tf_put(pl+0x5fc,0);tf_put(pl+0x2f4,0x12300);
 e->b.work->room=0x100;
 size_t n,rn;uint8_t *data=load(disc,"om/ombe.dat",&n),*page=load(disc,"st1/r100.dat",&rn);
 gh_room_state room={.active=page,.size=rn};
 gh_stage_slots slots={0};gh_game_objects *objects;int ok=0;
 TM_CHECK(data&&page&&!gh_game_objects_create(&slots,0,&objects)&&!gh_stage_slots_reset(&slots,NULL)&&
  !gh_game_objects_add_pinned_001fece0(objects,0x3be,data,n,&ok)&&ok&&
  !gh_game_objects_set_file_extent(objects,0x3be,data,n));
 gh_om_initializer_bindings ib={.work=e->b.work,.packet_heap=e->b.packet_heap,.fog_rgb=e->b.fog_rgb,
  .init=init,.shapes=&b->shapes,.player=&player};
 uint8_t serial=0;gh_om_factory factory={0};
 gh_om_factory_bindings fb={.pools=e->b.pools,.work=e->b.work,.room_state=&room,.objects=objects,
  .room_objects=objects,.factory_serial=&serial,.initializer=&ib};
 gh_om_runtime_create create={0};gh_om_object *object=NULL;
 TM_CHECK(!gh_om_factory_bind(&factory,&fb,1)&&
  !gh_om_factory_create_0030fa98(&factory,&create,0x3be,0xffff,&object)&&object&&
  !gh_om_factory_initialize_runtime_3be(&factory,object));
 gh_om3be_state *shot=(gh_om3be_state *)object->initialization;
 const uint8_t *node,*center;gh_collision_pair_shape sphere;uint32_t pc=0;
 TM_CHECK(!gh_hitarea_node_at(body,0,&node,&sphere)&&!gh_collision_pair_shape_position(&sphere,&center));
 float origin[3];memcpy(origin,center,12);origin[1]+=1.5f;
 gh_collision_pair_shape box;
 TM_CHECK(!gh_om3be_launch_roulette_001bb548(shot,&player,origin,(float[]){0,0,1},1)&&
  shot->attack_created&&!gh_hitarea_object_set_active_001fd668(&shot->attack,1,&pc)&&
  !gh_hitarea_object_set_mode_001fd988(&shot->attack,0,&pc)&&
  !gh_hitarea_node_at(&shot->attack,0,&node,&box)&&
  !gh_collision_pair_shape_offset_002bb258(&box,(float[]){0,-1.5f,0},&pc)&&
  !gh_collision_pair_box_size_002baaa8(&box,(float[]){.7f,3,2},&pc));
 tf_put(shot->attack.bytes+0x44,0x270000);tf_put(shot->attack.bytes+0x4c,80);
 tf_put(a+0x250,word(a+0x250)&~0x8000u);tf_put(a+0x54c,0);
 uint32_t pause[2];TM_CHECK(!gh_hitarea_pause_words_from_elf(e->b.boot_elf,e->b.boot_elf_bytes,pause));
 gh_hitarea_frame ledger={0};gh_hitarea_frame_bindings lb={b->actors,e->b.boot_elf,e->b.boot_elf_bytes,&player,pause};
 TM_CHECK(!gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
  !gh_hitarea_frame_resume_bound_001fdfd8(init,e->b.work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&pc));
 const gh_title_player_view *source=NULL;
 TM_CHECK(!gh_hitarea_object_last_hit_actor(body,&source));
 if(source!=&object->view)fprintf(stderr,"OM3BE source match %d flags %x/%x contact %x/%x/%x\n",
  source!=NULL,word(a+0x250),word(object->view.bytes+0x250),word(body->bytes+0x44),
  word(body->bytes+0x4c),word(body->bytes+0x60));
 TM_CHECK(source==&object->view&&
  word(body->bytes+0x44)==0x270000&&word(body->bytes+0x4c)==80&&word(body->bytes+0x60)==3);
 const size_t offset=0x3bf160-0xff000;TM_CHECK(e->b.boot_elf_bytes>=offset+20);
 const uint8_t *thresholds=(const uint8_t*)e->b.boot_elf+offset;
 const gh_object_view resource=e->resource;
 for(unsigned test=0;test<15;++test){
  tf_put(a+0x548,0x00d0014a);tf_put(a+0x54c,0);tf_put(a+0x770,0);tf_put(a+0x1734,0);
  tf_put(a+0x1740,0);tf_put(a+0x17cc,0);tf_put(a+0x16d0,0x04200502);tf_put(a+0x16d4,0x08100000);
  tf_put(a+0x2f4,0x10000);tf_put(a+0x17a4,13);tf_put(a+0x17a8,17);tf_put(a+0x5b4,0);
  memset(a+0x3ac,0,2);memset(save,0,sizeof(save));memset(init->heat,0,sizeof(init->heat));
  save[0x1f]=test==11; /* 2A9978 scales the three points by 1.25 on easy. */
  tf_put(init->heat,0x42f00000);tf_put(init->heat+4,0x42a00000);tf_put(init->heat+12,0x42f00000);
  tf_put(init->enemies+0x514,test==11?1:0);gh_game_mt_seed_0030f2b0(&init->random,7+test);
  gh_game_mt expected=init->random;gh_enemy202_hit_call call={0};
  gh_title_player_view copy=player;
  if(test==1)e->resource.source.generation++;
  if(test==2)shot->stage=8;
  if(test==3)tf_put(shot->attack.bytes+0x4c,79);
  if(test==4)tf_put(body->bytes+0x60,1);
  if(test==5)tf_put(a+0x548,0x0050014a);
  if(test==6)tf_put(a+0x1734,0x3f800000);
  if(test==7)object->registered=0;
  if(test==9)tf_put(a+0x54c,0x3f800000);
  if(test==12)tf_put(a+0x17cc,0x3f800000);
  if(test==13){tf_put(a+0x770,0x3f800000);tf_put(a+0x54c,0x3f800000);}
  uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));
  gh_actor_motion_status result=gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,NULL,
      test==8?&copy:&player,1,&pc);
  TM_CHECK(!memcmp(&expected,&init->random,sizeof(expected)));
  if((test&&test<10)||test==13){
   TM_CHECK((test==9?!result:result!=0)&&!call.phase&&!call.reacted&&
    !memcmp(a,before,sizeof(before))&&word(init->heat+4)==0x42a00000);
   e->resource=resource;shot->stage=9;tf_put(shot->attack.bytes+0x4c,80);tf_put(body->bytes+0x60,3);
   object->registered=1;continue;
  }
  TM_CHECK(!result&&call.phase==5&&call.reacted&&call.effect==0x27&&death_half(a+0x54a)==128&&
   word(a+0x17ac)==208&&word(a+0x17b4)==80&&word(a+0x17a4)==93&&word(a+0x17a8)==97&&
   word(a+0x2f4)==0x301&&word(a+0x54c)==0x41700000&&
   word(init->heat+4)==(test==11?0x42a60000:0x42a78000));
  TM_CHECK(!gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,NULL,&player,1,&pc)&&
   word(a+0x17a4)==93&&death_half(a+0x54a)==128);
  shot->stage=8;
  TM_CHECK(gh_enemy_devil_take_post_00208be0(&call,e,&finish->hitareas,&player,thresholds,&pc)&&
   call.phase==5&&!memcmp(&expected,&init->random,sizeof(expected)));
  shot->stage=9;
  uint32_t draw;TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  const uint32_t stun=test==12?0:8u<<(draw&1u);
  if(test==10){
   uint32_t x=word(body->bytes+0x20);tf_put(body->bytes+0x20,0x7fc00000);
   TM_CHECK(gh_enemy_devil_take_post_00208be0(&call,e,&finish->hitareas,&player,thresholds,&pc)&&
    pc==0x271518&&call.phase==9&&!memcmp(&expected,&init->random,sizeof(expected)));
   tf_put(body->bytes+0x20,x);
  }
  for(unsigned i=0;i<3;++i)TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  for(unsigned i=0;i<2;++i)TM_CHECK(!gh_enemy_devil_take_post_00208be0(&call,e,&finish->hitareas,&player,thresholds,&pc)&&
   call.phase==10&&word(a+0x5b4)==stun&&death_half(save+0x1c)==24&&call.impact.bank==(test==11?0:0x58)&&
   call.impact.index==(test==11?0xc:0x10)&&!memcmp(&expected,&init->random,sizeof(expected)));
  memcpy(before,a,sizeof(before));
  for(unsigned phase=10;phase<=11;++phase){
   call.phase=phase;
   TM_CHECK(!gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,NULL,&player,1,&pc)&&
    call.phase==phase&&!memcmp(before,a,sizeof(before))&&!memcmp(&expected,&init->random,sizeof(expected))&&
    death_half(save+0x1c)==24);
  }
  if(test==14)tf_recoil_component(e,finish,b,m,*effects,&player,&call);
 }
 TM_CHECK(!gh_hitarea_forget_actor_native(init,&player)&&!gh_om_factory_release(&factory));
 /* Retry can interrupt Devil's subtype 3 projectile. Its 58:40 emitters
  * must all stop before 312708 can retire the shorter OM3BE owner. */
 factory=(gh_om_factory){0};create=(gh_om_runtime_create){0};object=NULL;
 TM_CHECK(!gh_om_factory_bind(&factory,&fb,1));
 gh_enemy_entry stale=*e;
 const uint8_t prior_serial=serial;
 TM_CHECK(gh_om_factory_create_transform_3be(&factory,&create,&stale,&object)==GH_PLACE_UNSUPPORTED&&
  !object&&!create.bound&&!factory.count&&serial==prior_serial);
 TM_CHECK(!gh_om_factory_create_transform_3be(&factory,&create,e,&object)&&object&&
  !gh_om_factory_initialize_runtime_3be(&factory,object));
 gh_om_object *again=NULL;
 TM_CHECK(!gh_om_factory_create_transform_3be(&factory,&create,e,&again)&&again==object&&
  serial==(uint8_t)(prior_serial+1)&&factory.count==1);
 shot=(gh_om3be_state *)object->initialization;
 size_t core_size;uint8_t *core=load(disc,"etc/core.dat",&core_size);
 gh_game_effects *exit_fx=calloc(1,sizeof(*exit_fx));gh_bundle room_bundle;
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 TM_CHECK(core&&exit_fx&&esp&&emit&&!gh_bundle_open(page,rn,&room_bundle)&&
  !gh_game_effects_initialize_00305a68(exit_fx,esp,0x100180,emit,0x26060,core,core_size,&room_bundle));
 gh_effect_create_bindings fx=*effects;
 fx.storage=(gh_effect_release_bindings){.effects=exit_fx,.esp=esp,.esp_bytes=0x100180,
  .emitters=emit,.emitter_bytes=0x26060};
 TM_CHECK(!gh_om3be_launch_001bb548(shot,&e->object.view,origin,(float[]){0,0,1},1,3,&fx)&&
  shot->stage==9&&shot->launch_effect.complete&&shot->launch_effect.count==4);
 uint8_t *raw=object->view.bytes;int borrowed=0;
 TM_CHECK(!gh_effect_create_actor_has_live_refs(exit_fx,&object->view,&borrowed)&&borrowed&&
  gh_effect_create_quiesce_actor_room_exit(exit_fx,&object->view)==GH_EFFECT_ARGUMENT);
 tf_put(raw+0x250,word(raw+0x250)|0xe0000000u);
 for(unsigned i=0;i<4;i++){
  gh_effect_emitter_view live;
  TM_CHECK(gh_effect_create_quiesce_actor_room_exit(exit_fx,&object->view)==GH_EFFECT_UNSUPPORTED&&
   !gh_effect_create_emitter_at(exit_fx,0,&live)&&gh_effect_devil_emitter_is_bound(exit_fx,&live));
  uint8_t *flags=emit+0x260*i+0x114;tf_put(flags,word(flags)|0x40000000u);
 }
 tf_put(raw+0x610,0x2c);
 TM_CHECK(gh_effect_create_quiesce_actor_room_exit(exit_fx,&object->view)==GH_EFFECT_ARGUMENT);
 tf_put(raw+0x610,3);
 tf_put(emit+3*0x260+0x18c,0x00030058);
 TM_CHECK(gh_effect_create_quiesce_actor_room_exit(exit_fx,&object->view)==GH_EFFECT_UNSUPPORTED&&
  !gh_effect_create_actor_has_live_refs(exit_fx,&object->view,&borrowed)&&borrowed);
 tf_put(emit+3*0x260+0x18c,0x00400058);
 TM_CHECK(!gh_effect_create_quiesce_actor_room_exit(exit_fx,&object->view)&&
  !gh_effect_create_quiesce_actor_room_exit(exit_fx,&object->view)&&
  !gh_effect_create_actor_has_live_refs(exit_fx,&object->view,&borrowed)&&!borrowed);
 gh_effect_create_forget_on_owner_destroy(exit_fx);free(exit_fx);free(esp);free(emit);free(core);
 TM_CHECK(!gh_om_factory_release(&factory));
 puts("PASS Devil OM3BE room exit validates subtype, 58:40 ownership and all four stops before release");
 gh_game_objects_destroy(objects);free(data);free(page);
 memcpy(a,saved,sizeof(saved));memcpy(body->bytes,packet,body->size);*init=*prior;free(prior);
 *init->hitarea_native=*prior_native;free(prior_native);
 *e->b.work=work;e->b.save=old_save;
 puts("PASS registered OM3BE/2C -> own220: Give27/80, 0301, stun+impact MT, retry and owner guards");
}
