/* Real 24DA80 hurt and 20CD00 Take predecessors on the factory MD0.
 * 42E8C4 selects 20654C on MD1, so its 784/78C cannot issue this evade. */
static gh_actor_motion_status evade_cue(void *opaque,const gh_motion_sound_request *request,
 uint32_t *handle,uint32_t *frontier)
{
 unsigned *count=opaque;(void)frontier;
 C(*count<3&&request->bank==0&&request->program==(*count?170:141));
 ++*count;*handle=1;return GH_ACTOR_MOTION_OK;
}

/* 144 and 19C release their own SEQ effect before the actor's +570 slot.
 * A paused release must retry kind 0 before consuming kind 7. */
static gh_actor_motion_status swing_evade_release(void *opaque,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *frontier)
{
 landing_release_probe *p=opaque;
 if(p->accepted)return landing_release(opaque,actor,kind,mode,frontier);
 C(actor==p->actor&&kind==0&&mode==2);++p->attempts;
 if(p->reject){*frontier=0x306200;return GH_ACTOR_MOTION_UNSUPPORTED;}
 ++p->accepted;return GH_ACTOR_MOTION_OK;
}

static void registered_rear_evade(const uint8_t *elf,size_t elf_bytes,gh_enemy_actor *enemy,
 const gh_title_player_view *player,const gh_motion_ik_globals *ik,const uint8_t *baseline)
{
 gh_enemy_entry *e=&enemy->entry;gh_boot_work *work=e->b.work;
 gh_actor_model *model=&e->initialize.model.model;
 uint8_t *p=model->root.bytes;const uint8_t *r=e->resource.bytes;
 gh_actor_motion *m=&enemy->motion.motion;const int md1=e->request.dependency_kind==0x203;
 const gh_actor_motion saved_motion=*m,*saved_owner=model->motion_owner;
 const float *saved_rate=enemy->b.canonical_rate;
 const gh_game_mt saved_mt=e->b.init->random;
 const gh_boot_work saved_work=*work;
 const unsigned rows[]={0x2e8,0x2e0,0x98,0x1ac,0x784,0x78c,0x12c,0x50c,0x98,0x3ec,0x3bc,0xb0,0x144,0x19c,0x19c};
 const float samples[]={72,40,12,9,42,41,11,11,0,69,10,4,38,13,13};
 work->canonical_rate574=1;enemy->b.canonical_rate=&work->canonical_rate574;
 word_at((uint8_t *)work+0x55c,0x3f800000);
 const int approach=work->room==0x100&&e->request.entry_number==8;
 const int r102=work->room==0x102&&e->request.entry_number==16;
 const uint32_t heat=read_word(e->b.save.bytes+0x1c);
 for(unsigned trial=0;trial<sizeof(rows)/sizeof(*rows);trial++){
  const unsigned row=rows[trial],deflect=row==0x3bc;
  const int md1_clip=row==0x784||row==0x78c;
  const int approach_clip=trial>=6&&trial<=9;
  const int long_step=trial>=13;
  const int sequence_release=row==0x144||row==0x19c;
  if(md1!=md1_clip||approach!=approach_clip||r102!=long_step)continue;
  const unsigned variant=trial<2||md1||deflect,mirror=trial==1||trial==14;
  memcpy(p,baseline,GH_EM202_BYTES);unsigned cues=0;
  landing_release_probe release={.actor=&model->root,.reject=1};
  *m=(gh_actor_motion){.bound=1,.complete=1,.b={.model=model,.work=work,.resource=r,
   .resource_bytes=e->resource.file_extent,.ik_globals=ik,.effect=sequence_release?swing_evade_release:landing_release,.context=&release,
   .sound=evade_cue,.sound_context=&cues}};
  model->motion_owner=m;word_at(p+0x570,0xffff);word_at(p+0x5a8,0x3f800000);
  p[0x17b9]=!md1;p[0x17ba]=p[0x17bb]=p[0x17bc]=p[0x17bd]=1;p[0x17c3]=(uint8_t)mirror;
  word_at(p+0x548,variant?0x003e004a:0x004a004a);word_at(p+0x17ac,74);word_at(p+0x17b4,variant?12:4);
  word_at(p+0x17c4,UINT32_MAX);word_at(p+0x2f4,variant?0x101:trial==2?0:0x1500);
  if(long_step){
   /* 2736F8 consumed the delayed spawn; the request retains its Set bit. */
   word_at(p+0x1644,0);word_at(e->b.save.bytes+0x1c,1000);
   word_at(p+0x2f4,0x11500);word_at(p+0x17b4,12);
   word_at(p+0x16d0,0x04200002);word_at(p+0x16d4,0x08000000);
  }
  if(row==0xb0||row==0x144){
   word_at(p+0x2f4,row==0xb0?0x30000:0x11500);
   word_at(p+0x16d0,0x04200002);word_at(p+0x16d4,0x08000000);
  }
  if(deflect){
   word_at(e->b.save.bytes+0x1c,1000);word_at(p+0x2f4,0x6f00);
   word_at(p+0x548,(71u<<16)|74u);word_at(p+0x17ac,71);word_at(p+0x17b4,6);
   word_at(p+0x16d0,0x04200002);word_at(p+0x16d4,0x08000000);
  }
  if(approach){
   word_at(p+0x2f4,row==0x50c?0x14b00:0x11500);
   word_at(p+0x548,(53u<<16)|74u);word_at(p+0x17ac,53);word_at(p+0x17b4,6);
   word_at(p+0x16c4,3);word_at(p+0x16d0,trial>=8?0x24200602:0x24200202);word_at(p+0x16d4,0x08000000);
  }
  gh_actor_motion_call old={0};uint32_t pc=0;int ended=0;
  C(!gh_actor_motion_call_open_parameters_002a8578(&old,m,&m->b,read_word(r+row),read_word(r+row+4),
      0,deflect?1:variant?2:10,mirror?2:0,1)&&!gh_actor_motion_call_step_002a8578(&old));
  memcpy(p+0x430,&samples[trial],4);
  C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
  word_at(p+0x2f4,variant?0x01000a00:0xa00);word_at(p+0x570,7);word_at(p+0x574,2);
  word_at(p+0x54c,0);word_at(p+0x16c0,0x41200000);word_at(p+0x604,0);
  const gh_game_mt before=e->b.init->random;
  uint8_t raw[GH_EM202_BYTES];memcpy(raw,p,sizeof(raw));
  for(unsigned bad=0;bad<(long_step?19u:deflect?16u:15u);bad++){
   gh_enemy202_move denied={.stage=10,.pending_ai_pc=0x214de0};
   const gh_actor_motion saved=*m;const gh_object_view resource=e->resource;
   switch(bad){
   case 0:if(!md1)p[0x640]^=1;break;
   case 1:e->resource.source.owner=NULL;break;
   case 2:m->original_call.release_previous=0;break;
   case 3:m->original_call.candidate_offset++;break;
   case 4:m->b.borrowed_resource_handle=1;break;
   case 5:p[0x2f7]^=1;break;
   case 6:p[0x2f6]=1;break;
   case 7:p[0x17c3]^=1;break;
   case 8:p[0x17b9]=0;break;
   case 9:p[0x3ac]^=0x10;break;
   case 10:p[0x41c]^=1;break;
   case 11:word_at(p+0x17ac,72);break;
   case 12:enemy->timers.room_weapon_handle=3;break;
   case 13:word_at(p+0x17b4,0);break;
   case 14:if(md1)p[0x17b9]=1;else p[0x17bc]=0;break;
   case 15:word_at(e->b.save.bytes+0x1c,0);break;
   case 16:word_at(p+0x17c4,0);break;
   case 17:p[0x17c8]=1;break;
   case 18:m->original_call.start_frame_bits=0x40a00000;break;
   }
   const gh_actor_motion_status rejected=gh_enemy202_move_00208be0(&denied,enemy,player,elf,elf_bytes);
   if(denied.frontier!=0x214de0)fprintf(stderr,"evade denied row%X bad%u pc%X\n",row,bad,denied.frontier);
   C(rejected&&denied.frontier==0x214de0&&
     !denied.substate67_motion.active&&!release.attempts&&!read_word(p+0x604)&&
     !memcmp(&before,&e->b.init->random,sizeof(before)));
   if(deflect||long_step)word_at(e->b.save.bytes+0x1c,1000);
   *m=saved;e->resource=resource;memcpy(p,raw,sizeof(raw));enemy->timers.room_weapon_handle=0;
  }
  if(trial==4||trial==5)continue;
  if(!variant){
   if(long_step){
    C(gh_actor_motion_parameters_supported(&m->b,read_word(r+0xec),read_word(r+0xf0),0x40a00000,3,mirror?0x42:0x40));
    C(!gh_actor_motion_parameters_supported(&m->b,read_word(r+0xec),read_word(r+0xf0),0x40a00000,3,mirror?0x40:0x42));
   }
   C(!gh_actor_motion_parameters_supported(&m->b,read_word(r+0xec),read_word(r+0xf0),0x40800000,3,0x40));
   C(!gh_actor_motion_parameters_supported(&m->b,read_word(r+0xec),read_word(r+0xf0)+4,0x40a00000,3,0x40));
  }
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x214de0};
  gh_actor_motion_call *call=&move.substate67_motion;
  const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes);
  if(move.frontier!=0x306200)fprintf(stderr,"evade binding row%X pc%X at %g flags%X check%d hp%u release%u\n",
    row,move.frontier,m->sequence_time,p[0x3ac]|(p[0x3ad]<<8),gh_enemy_em00_approach_counter_sample(enemy,p),
    read_word(p+0x548)>>16,release.attempts);
  C(status&&move.frontier==0x306200&&
    release.attempts==1&&call->release_previous&&call->start_frame_bits==(variant?0:0x40a00000u)&&
    call->flags==(mirror?0x42:0x40)&&call->blend_frames==3&&
    call->motion_offset==read_word(r+0xec)&&call->candidate_offset==read_word(r+0xf0)&&
    read_word(p+0x604)==0x3f19999a&&read_word(p+0x54c)==(variant?0:0x41700000u));
  call->candidate_offset++;
  C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)&&move.frontier==0x214de0&&release.attempts==1);
  call->candidate_offset--;call->next.borrowed_resource_snapshot_known=1;
  C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)&&move.frontier==0x214de0&&release.attempts==1);
  call->next.borrowed_resource_snapshot_known=0;release.reject=0;
  gh_game_mt expected;uint32_t draw;
  for(unsigned seed=1;;seed++){
   C(seed<1024);gh_game_mt_seed_0030f2b0(&e->b.init->random,seed);expected=e->b.init->random;
   C(!gh_game_mt_next_0030f348(&expected,&draw));if((draw&1u)==(trial&1u))break;
  }
  float sample=variant?0:5;
  for(unsigned frame=0;;frame++){
   C(frame<20);
   if(frame)move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x214de0};
   C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes));
   if(move.frontier!=0x2db6b0)fprintf(stderr,"evade row%X frame%u pc%X stage%u state%X time%g\n",
     row,frame,move.frontier,move.substate67_stage,read_word(p+0x2f4),m->sequence_time);
   C(move.frontier==0x2db6b0&&release.accepted==1u+sequence_release&&m->sequence_time==sample&&
     read_word(p+0x54c)==(!variant||frame>=4?0x41700000u:0)&&
     read_word(p+0x2f4)==(sample>=16?0x1300u:variant?0x01010a00u:0x10a00u));
   m->original_call.release_previous=0;
   C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)&&move.frontier==0x214de0);
   m->original_call.release_previous=1;
   C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)&&move.frontier==0x2db6b0&&
     m->sequence_time==sample&&release.attempts==2u+sequence_release);
   if(sample>=16)break;
   memcpy(&sample,p+0x430,4);
  }
  C(cues==3&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
 }
 memcpy(p,baseline,GH_EM202_BYTES);*work=saved_work;e->b.init->random=saved_mt;enemy->b.canonical_rate=saved_rate;
 word_at(e->b.save.bytes+0x1c,heat);
 *m=saved_motion;model->motion_owner=saved_owner;
 if(!md1)puts("PASS registered rear evade: original recoil/counter rows, R102 retained 19C, C1 release, SEQ10 and MT retries, MD1 exclusions");
}
