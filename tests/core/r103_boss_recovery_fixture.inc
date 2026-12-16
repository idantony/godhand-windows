/* Exercise the successor selected by the complete 253DE8 motion. */
typedef struct {
 gh_enemy_actor *enemy;
 gh_se_voice_engine *voices;
 const gh_effect_create_bindings *effects;
 linked_voice_environment env;
 linked_voice_random random;
 uint32_t handles[5];
 unsigned cues,row,releases;
} twin_recovery_audio;

static gh_actor_motion_status twin_recovery_cue(void *opaque,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 twin_recovery_audio *audio=opaque;
 static const unsigned stand[]={0xaa,0x8d,0xaa,0xaa,0xaa};
 static const unsigned rise[]={0x29,0xaa,0xaa};
 const unsigned i=audio->cues;
 CHECK(cue&&cue->sequence_owner==&audio->enemy->motion.motion&&cue->model==cue->sequence_owner->b.model&&
  cue->actor==&cue->model->root&&!cue->bank&&!cue->part&&!cue->other_actor&&
  (audio->row==0x618?(!i&&cue->program==0x8d&&cue->sequence_record[0]==1):
   audio->row==0x358?(i<5&&(unsigned)cue->program==stand[i]):(i<3&&(unsigned)cue->program==rise[i])));
 uint32_t *key=audio->handles+i;
 const gh_voice_status status=gh_se_voice_request_attached_sequence(audio->voices,audio->enemy,key,
  cue->model,-1,cue->bank,cue->program,0,0,linked_voice_probe,&audio->env,linked_voice_draw,&audio->random,key,cue);
 if(status)fprintf(stderr,"twin recovery %X cue%u program%X status%u pc%X\n",
  audio->row,i,cue->program,status,gh_se_voice_frontier(audio->voices));
 gh_se_voice_info info;
 CHECK(!status&&*key&&!gh_se_voice_query(audio->voices,*key,&info)&&info.pending&&!info.native_voice);
 *handle=*key;*pc=0;++audio->cues;return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status twin_recovery_release(void *opaque,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *pc)
{
 twin_recovery_audio *audio=opaque;
 if(!audio->releases++){*pc=0x306200;return GH_ACTOR_MOTION_UNSUPPORTED;}
 gh_effect_release_bindings storage=audio->effects->storage;
 storage.actor_match=gh_effect_create_actor_match;storage.context=storage.effects;
 unsigned slot;
 return gh_game_effect_release_00306200(&storage,actor,kind,mode,pc,&slot)?
    GH_ACTOR_MOTION_CALLEE:GH_ACTOR_MOTION_OK;
}

static int check_twin_recovery(gh_enemy_actor *enemy,gh_title_player_view *player,
 gh_se_voice_engine *voices,const void *elf,size_t elf_size,const gh_effect_create_bindings *effects,
 const gh_object_opacity_environment *opacity,const gh_cloth_step_bindings *cloth,gh_player_shared_vector *pivot,int far)
{
 gh_enemy_entry *e=&enemy->entry;
 gh_actor_motion *m=&enemy->motion.motion;
 uint8_t *p=e->object.view.bytes;
 const uint32_t state=word(p+0x2f4);
 const gh_actor_motion_bindings original=m->b;
 const int flip=state==0x1401;
 const unsigned pressure=word(p+0x16ec);
 const unsigned mirror=p[0x17c3];
 /* Exercise expiration between 274FE8 and 257948 as well as a live timer. */
 if(!flip&&!e->request.entry_number)memset(p+0x17cc,0,4);
 const unsigned row=flip?0x618:word(p+0x17cc)?0x358:0x368;
 CHECK((flip||state==0xd01)&&m->motion.offset==word(e->resource.bytes+(mirror?0x5e8:0x5e0)));
 twin_recovery_audio audio={.enemy=enemy,.voices=voices,.effects=effects,.row=row};
 m->b.sound=twin_recovery_cue;m->b.sound_context=&audio;
 m->b.effect=twin_recovery_release;m->b.context=&audio;
 const unsigned duration=flip?44:row==0x358?71:46;
 unsigned tick=0;
 for(;tick<duration;tick++){
  if(tick<=1){
   const gh_game_mt before=e->b.init->random;
   for(unsigned bad=0;bad<5;bad++){
    gh_enemy202_move reject={.stage=8,.player_aux_698_known=1};
    if(!bad)++e->resource.source.generation;
    if(bad==1)++p[0x17ac];
    if(bad==2)m->original_call.release_previous=0;
    if(bad==3)++m->sequence_offset;
    if(bad==4)++m->original_call.blend_frames;
    CHECK(gh_enemy202_move_00208be0(&reject,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
     reject.frontier==0x24c0f0&&!reject.state1_phase&&!memcmp(&before,&e->b.init->random,sizeof(before)));
    if(!bad)--e->resource.source.generation;
    if(bad==1)--p[0x17ac];
    if(bad==2)m->original_call.release_previous=1;
    if(bad==3)--m->sequence_offset;
    if(bad==4)--m->original_call.blend_frames;
   }
  }
  gh_enemy202_move move={.stage=8,.player_aux_698_known=1};
  CHECK(!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy204_move_bind_springs(&move,cloth,pivot)&&
   !gh_enemy202_move_bind_impact(&move,effects));
  if(!tick){
   gh_game_mt expected=e->b.init->random;uint32_t draw=mirror;
   if(flip)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)&&move.frontier==0x306200&&
    audio.releases==1&&!audio.cues&&move.substate67_motion.active&&!move.substate67_motion.complete&&
    !memcmp(&e->b.init->random,&expected,sizeof(expected))&&p[0x17c3]==(draw&1u));
   ++move.substate67_motion.candidate_offset;
   CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
    move.frontier==(flip?0x259a88u:0x257948u)&&audio.releases==1&&!audio.cues&&
    !memcmp(&e->b.init->random,&expected,sizeof(expected)));
   --move.substate67_motion.candidate_offset;
  }
  const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
  if(status)fprintf(stderr,"twin recovery %X tick%u result%u pc%X stage%u/%u state%X cues%u\n",
   row,tick,status,move.frontier,move.stage,move.substate67_stage,word(p+0x2f4),audio.cues);
  CHECK(!status&&move.original_returned&&move.spring_frame.finish.complete&&
   move.pending_ai_pc==(flip?0x259a88u:0x257948u)&&m->motion.offset==word(e->resource.bytes+row)&&
   m->sequence_offset==word(e->resource.bytes+row+4)&&m->original_call.blend_frames==(flip?3:10)&&
   (flip||p[0x17c3]==mirror)&&m->original_call.flags==(p[0x17c3]?2:0)&&m->original_call.release_previous);
  CHECK(!gh_se_voice_update(voices));
  if(word(p+0x2f4)!=(state|0x10000u))break;
 }
 /* With the pressure timer running, 262AA8 skips the home-range
  * choice at SEQ10. The final 368 cue now precedes the idle return. */
 if(far&&pressure)CHECK(pressure==299&&word(p+0x16ec)==pressure&&row==0x368&&tick+1==46&&
  audio.cues==3&&(word(p+0x3ac)&0x10)&&word(p+0x618)==0x42800000u&&!word(p+0x2f4));
 else if(far)CHECK(row==0x368&&tick+1==36&&audio.cues==2&&(word(p+0x3ac)&0x10)&&
  word(p+0x618)==0x42800000u&&word(p+0x2f4)==0x1300u);
 else CHECK(tick+1==(flip?29u:duration)&&audio.cues==(flip?1u:row==0x358?5u:3u)&&
  word(p+0x2f4)==(row==0x358?0xf01u:0u));
 printf("PASS R103 stamp%u recovery %X, %u Move ticks, SEQ requests %u, state%X\n",
  p[0x640],row,tick+1,audio.cues,word(p+0x2f4));
 if(row==0x358){
  /* 257DAC calls 270C78 after the last sample. Let the next dispatch
   * open 5F0 from the real get-up instead of a synthetic front recoil. */
  const gh_game_mt before=e->b.init->random;
  CHECK(word(p+0x41c)==0x428c0000u&&word(p+0x430)==0x428c0000u&&
    (word(p+0x3ac)&0xffff)==0x10&&p[0x436]==1);
  uint8_t *bad[]={p+0x17ac,p+0x436,p+0x3ac,p+0x41c,p+0x430,p+0x17c3,&m->original_call.release_previous};
  for(unsigned i=0;i<sizeof(bad)/sizeof(*bad);i++){
   gh_enemy202_move reject={.stage=8,.player_aux_698_known=1};
   *bad[i]^=1;
   CHECK(gh_enemy202_move_00208be0(&reject,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
    reject.frontier==0x24c0f0&&!reject.state1_phase&&!memcmp(&before,&e->b.init->random,sizeof(before)));
   *bad[i]^=1;
  }
  gh_enemy202_move stun={.stage=8,.player_aux_698_known=1};
  /* Pressure can expire after the get-up. The effect release must use
   * the same emitter owner as creation, including this resumed Move. */
  gh_effect_create_bindings release=*effects;
  release.storage.actor_match=gh_effect_create_actor_match;
  release.storage.context=release.storage.effects;
  CHECK(!gh_enemy202_move_bind_opacity(&stun,opacity)&&!gh_enemy204_move_bind_springs(&stun,cloth,pivot)&&
    !gh_enemy202_move_bind_impact(&stun,&release));
  const gh_actor_motion_status result=gh_enemy202_move_00208be0(&stun,enemy,player,elf,elf_size);
  if(result)fprintf(stderr,"twin stun after rise pc%X flags%X timer%X state%X step%u\n",
      stun.frontier,word(p+0x16d0),word(p+0x17cc),word(p+0x2f4),stun.state1_phase);
  CHECK(!result&&stun.original_returned&&stun.spring_frame.finish.complete&&stun.pending_ai_pc==0x2580b8&&
    word(p+0x2f4)==0x10f01u&&m->motion.offset==word(e->resource.bytes+0x5f0)&&
    m->sequence_offset==word(e->resource.bytes+0x5f4)&&m->original_call.complete&&
    m->original_call.release_previous&&m->original_call.blend_frames==3&&m->original_call.flags==2*mirror);
 }
 m->b=original;
 memcpy(p+0x2f4,&state,4);
 return 0;
}
