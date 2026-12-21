/* Resume a real paused death, resolving the same bank and SEQ as the host.
 * Capture decoded samples only at the final output boundary. */
static gh_actor_motion_status em52_hit_sound(void *opaque,const gh_motion_sound_request *q,uint32_t *handle,uint32_t *pc)
{
 em52_voice_rig *r=opaque;gh_sequence_sound_proof proof;
 if(!r->calls)C(gh_enemy_r302_death_sound_request(q->model,q)&&q->bank==1&&q->program==8);
 else C(gh_actor_motion_sequence_sound_proof(q,&proof)&&!proof.source_bank&&q->program==0xb4);
 const int16_t bank=q->bank?(int16_t)r->bank:0;
 gh_motion_sound_request copy=*q;uint32_t refused=0;
 C(gh_se_voice_request_attached_sequence_resolved(r->voices,r,&copy,q->model,-1,bank,q->program,0,0,em52_probe,r,em52_random,r,&refused,&copy,r->banks)==GH_VOICE_UNSUPPORTED&&!refused);
 const gh_voice_status e=gh_se_voice_request_attached_sequence_resolved(r->voices,r,q,q->model,-1,bank,q->program,0,0,em52_probe,r,em52_random,r,handle,q,r->banks);
 if(e){*pc=gh_se_voice_frontier(r->voices);fprintf(stderr,"EM52 hit request %u e%d pc%X record%u\n",r->calls,e,*pc,(unsigned)q->sequence_record_index);return GH_ACTOR_MOTION_UNSUPPORTED;}
 r->handle=*handle;r->calls++;return GH_ACTOR_MOTION_OK;
}
static void em52_hit_output(em52_voice_rig *r,gh_enemy_actor *enemy)
{
 gh_se_voice_info info;
 C(r->handle&&!gh_se_voice_query(r->voices,r->handle,&info)&&info.pending&&
   info.attached_model==&enemy->entry.initialize.model.model&&em52_pcm.plays+1==r->calls);
 if(r->calls==1)C(info.bank==1&&info.program==(int)(8+r302_death_choice));else C(!info.bank&&info.program==0xb4);
 const gh_game_mt mt=*r->random;enemy->entry.resource.source.generation++;
 int rejected=gh_se_voice_update(r->voices);
 C(rejected==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(r->voices)==0x2ce588&&em52_pcm.plays+1==r->calls);enemy->entry.resource.source.generation--;
 const int tick=gh_se_voice_update(r->voices);
 C(!tick&&r->draws==1&&em52_pcm.plays==r->calls&&!memcmp(&mt,r->random,sizeof(mt)));
 const unsigned i=r->calls==1?(unsigned)info.program-8:r->calls;
 static const size_t frames[]={65785,42946,42599,43524};
 static const uint64_t hashes[]={UINT64_C(0xb50609ee30dd5354),UINT64_C(0xa3a86b589d6502d8),
  UINT64_C(0x386deff2ae109b84),UINT64_C(0x443de1780cbd1207)};
 C(i<4&&em52_pcm.frames==frames[i]&&em52_pcm.hash==hashes[i]);
 fprintf(stderr,"EM52 hit PCM program%d frames%zu hash%016llX\n",info.program,em52_pcm.frames,(unsigned long long)em52_pcm.hash);
 C(!gh_se_voice_abort_attached_owner(r->voices,r)&&!enemy->entry.initialize.model.model.sound_borrowers);
}
static void check_r302_death_pcm(gh_disc *disc,gh_game_scene_tables *tables,gh_heap *heap,gh_enemy202_move *move,
 gh_enemy_actor *enemy,const gh_title_player_view *player,const uint8_t *elf,size_t bytes,size_t row)
{
 em52_voice_rig rig;em52_rig_open(&rig,disc,enemy,tables,heap);
 gh_enemy_se_banks *prior=enemy->entry.b.banks;enemy->entry.b.banks=rig.banks;enemy->b.entry.banks=rig.banks;
 gh_actor_motion *m=&enemy->motion.motion;m->b.sound=em52_hit_sound;m->b.sound_context=&rig;
 gh_actor_motion_status status=gh_enemy202_move_00208be0(move,enemy,player,elf,bytes);
 C(!status&&move->original_returned&&!enemy->entry.reaction_move&&rig.calls==1);
 em52_hit_output(&rig,enemy);
 C((rig.control.flags_ac&rig.control.flags_b0&0x4000000u)!=0);
 const unsigned end=row==0x1338?44:19;
 for(unsigned i=2;i<=end;i++){
  int ended=0;uint32_t pc=0;
  C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
  status=gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(status)fprintf(stderr,"EM52 SEQ %u status%d pc%X calls%u\n",i,status,pc,rig.calls);
  if(rig.calls>em52_pcm.plays)em52_hit_output(&rig,enemy);
  C(!status);
 }
 C(rig.calls==(row==0x1338?3u:2u));
 m->b.sound=NULL;m->b.sound_context=NULL;enemy->entry.b.banks=prior;enemy->b.entry.banks=prior;
 C(!gh_enemy_se_banks_destroy(rig.banks));gh_se_voice_destroy(rig.voices);gh_audio_registry_destroy(rig.registry);
}
