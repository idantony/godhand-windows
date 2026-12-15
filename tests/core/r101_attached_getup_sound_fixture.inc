/* EM02 257D30 with a held OM361. Sound record order differs from
 * playback order: the final table entry is the earlier CORE 8D. */
typedef struct {
 r103_md2_voice_rig *rig;
 linked_voice_environment env;
 linked_voice_random random;
 unsigned row,issued,retries,park;
 uint32_t keys[5];
 const gh_motion_sound_request *pending;
} md1_getup_audio;

static gh_voice_status md1_getup_probe(void *context,const float position[4],int update,
 gh_se_attached_environment *env,uint32_t *pc)
{
 md1_getup_audio *a=context;
 if(!update&&a->park){*pc=0x2cba48;return GH_VOICE_UNSUPPORTED;}
 return linked_voice_probe(&a->env,position,update,env,pc);
}

static gh_actor_motion_status md1_getup_sound(void *context,const gh_motion_sound_request *q,
 uint32_t *handle,uint32_t *pc)
{
 md1_getup_audio *a=context;
 static const unsigned stand[][2]={{15,0},{34,4},{43,1},{58,2},{65,3}};
 static const unsigned turn[][2]={{23,2},{32,0},{41,1}};
 const unsigned i=a->issued;
 CHECK(i<(a->row==0x7a4?5u:3u));
 const unsigned *expected=a->row==0x7a4?stand[i]:turn[i];
 const gh_actor_motion *m=q->sequence_owner;
 const int program=expected[0]==34||expected[0]==23?0x8d:0xaa;
 CHECK(m&&m==q->model->motion_owner&&q->actor==&q->model->root&&!q->part&&!q->other_actor&&
    !q->bank&&q->program==program&&m->sequence_time==expected[0]&&q->sequence_record_index==expected[1]&&
    word(q->sequence_record)==(expected[0]|((unsigned)program<<16))&&
    !word(q->sequence_record+4)&&!word(q->sequence_record+8));
 gh_se_voice_engine *voices=a->rig->voices;
 uint32_t *key=&a->keys[i];
 if(!a->pending){
  gh_motion_sound_request forged=*q;forged.sequence_record[0]++;
  CHECK(gh_se_voice_request_attached_sequence_resolved(voices,a,key,q->model,-1,0,program,0,0,
    linked_voice_probe,&a->env,linked_voice_draw,&a->random,key,&forged,a->rig->banks)==GH_VOICE_UNSUPPORTED&&
    gh_se_voice_frontier(voices)==0x2cbf78&&!*key);
  a->park=1;
 }
 const gh_voice_status result=gh_se_voice_request_attached_sequence_resolved(voices,a,key,q->model,-1,
    0,program,0,0,md1_getup_probe,a,linked_voice_draw,&a->random,key,q,a->rig->banks);
 if(!a->pending){
  CHECK(result==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x2cba48&&!*key);
  a->park=0;a->pending=q;a->retries++;*pc=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 gh_se_voice_info info;
 if(result)fprintf(stderr,"MD1 getup %X cue%u %X status%u pc%X\n",a->row,i,program,result,gh_se_voice_frontier(voices));
 CHECK(a->pending==q&&!result&&*key&&!gh_se_voice_query(voices,*key,&info)&&info.pending&&
    !info.native_voice&&!info.bank&&info.program==program&&info.sample_slot==(program==0x8d?92u:99u)&&
    info.rate==(program==0x8d?16000u:14000u)&&info.frames==(program==0x8d?31844u:9798u));
 a->pending=NULL;a->issued++;*handle=*key;*pc=0;return GH_ACTOR_MOTION_OK;
}

static int check_md1_getup_sound(gh_enemy_actor *enemy,gh_title_player_view *player,
 const gh_effect_create_bindings *impact,r103_md2_voice_rig *rig)
{
 gh_enemy_entry *entry=&enemy->entry;gh_actor_motion *m=&enemy->motion.motion;
 uint8_t *p=entry->object.view.bytes;
 const unsigned side=p[0x17c3];
 const gh_actor_motion_bindings original=m->b;
 for(unsigned row=0x7a4;row<=0x7ac;row+=8){
  md1_getup_audio audio={.rig=rig,.row=row};
  m->b.sound=md1_getup_sound;m->b.sound_context=&audio;
  /* 5E0/5E8 end with 0x218, selecting 7A4. Exercise the other C1
   * independently with the clear-200 input, not as a second landing. */
  if(row==0x7ac){
   memcpy(p+0x2f4,&(uint32_t){0xd01},4);memcpy(p+0x3ac,&(uint16_t){8},2);
   gh_actor_motion_call call={0};
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&call,m,&m->b,
     word(entry->resource.bytes+row),word(entry->resource.bytes+row+4),0,10,2*side,1)&&
     !gh_actor_motion_call_step_002a8578(&call));
   p[0x2f6]=1;
  }
  const unsigned duration=row==0x7a4?71:56;
  CHECK(m->motion.frames==duration&&m->original_call.complete&&m->original_call.flags==2*side);
  for(unsigned frame=row==0x7a4?1:0;frame<duration;frame++){
   p[0x434]&=(uint8_t)~8u;p[0x16d1]&=(uint8_t)~0x10u;
   gh_enemy202_move move={.stage=8,.impact_bindings=*impact};
   const unsigned before=audio.issued;
   int result=gh_enemy202_move_00208be0(&move,enemy,player,entry->b.boot_elf,entry->b.boot_elf_bytes);
   if(audio.pending){
    CHECK(result&&move.frontier==0x2cba48&&m->sequence_pending==4&&before==audio.issued);
    result=gh_enemy202_move_00208be0(&move,enemy,player,entry->b.boot_elf,entry->b.boot_elf_bytes);
   }
   if(!result||move.frontier!=0x26ef60||m->sequence_time!=frame)
    fprintf(stderr,"MD1 getup %X side%u t%u pc%X state%X time%f cues%u surface%u\n",
       row,side,frame,move.frontier,word(p+0x2f4),m->sequence_time,audio.issued,word(p+0x474));
   CHECK(result&&move.frontier==0x26ef60&&!audio.pending&&m->sequence_time==frame&&
     death_half(p+0x3ac)==(frame<=(row==0x7a4?43u:33u)?(row==0x7a4?0x208:8):0));
   const gh_voice_status updated=gh_se_voice_update(rig->voices);
   if(updated)fprintf(stderr,"MD1 getup %X side%u t%u update%u pc%X\n",row,side,frame,updated,gh_se_voice_frontier(rig->voices));
   CHECK(!updated);
   if(before<audio.issued){
    gh_se_voice_info info;
    CHECK(!gh_se_voice_query(rig->voices,audio.keys[before],&info)&&!info.pending&&info.native_voice);
    /* These unit ticks have no real-time output clock. Retire this
     * verified submission before another instance competes for its slot. */
    CHECK(!gh_se_voice_abort_attached_owner(rig->voices,&audio));
   }
  }
  CHECK(audio.issued==(row==0x7a4?5u:3u)&&audio.retries==audio.issued&&p[0x436]);
  printf("PASS MD1 held %X mirror%u %u samples, %u retryable CORE AA/8D cues\n",row,side,duration,audio.issued);
 }
 m->b=original;
 return 0;
}
