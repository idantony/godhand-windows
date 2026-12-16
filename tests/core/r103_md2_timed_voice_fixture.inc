/* Continue the actual 21F658 invocation after the first EST (8E4),
 * or before the first sample of a mirrored attack (8E4/8F0). */
static int check_r103_md2_strike_voice(gh_enemy_actor *enemy,gh_disc *disc,size_t row,unsigned first)
{
 gh_actor_motion *m=&enemy->motion.motion;gh_actor_model *model=m->b.model;
 uint8_t *p=model->root.bytes;uint32_t pc=0;int ended=0;
 const uint32_t state=word(p+0x2f4);
 const unsigned trigger=row==0x950?2:row==0x8e4?9:5;
 /* Rank-five 8E4 has an authored 0x3F9FFFFB speed track, so frame 9
  * is reached on sample 8. The other clips still have unit speed here. */
 const int fast=row==0x8e4&&m->sequence_offset==word(m->b.resource+0x8ec);
 const unsigned sample=fast?8:trigger;
 const uint32_t time=trigger==2?0x40000000:fast?0x411ffffb:trigger==9?0x41100000:0x40a00000;
 const uint32_t after=trigger==2?0x40400000:fast?0x4133fffa:trigger==9?0x41200000:0x40c00000;
 const gh_actor_motion_bindings bindings=m->b;
 linked_sequence_capture cue={0};m->b.sound=pause_linked_sequence;m->b.sound_context=&cue;
 for(unsigned frame=first;frame<=sample;frame++){
  gh_actor_motion_status status=gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
  if(ended||((frame<sample)!=(!status&&!cue.request)))
   fprintf(stderr,"MD2 row%zX frame%u pc%08X status%d stage%u request%u\n",row,frame,pc,status,m->sequence_stage,cue.request!=NULL);
  CHECK(!ended&&(frame<sample?(!status&&!cue.request):
   (status==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x2cba48&&cue.request==&m->pending_sound)));
 }
 const gh_motion_sound_request *request=cue.request;
 CHECK(request->bank==1&&request->program==6&&request->sequence_record_index==(row==0x8e4)&&
  word(request->sequence_record)==(0x60000u|trigger)&&!word(request->sequence_record+4)&&
  word(request->sequence_record+8)==1&&word(p+0x430)==time);
 r103_md2_voice_rig rig={0};CHECK(!r103_md2_voice_open(&rig,disc,model));
 gh_se_voice_engine *voices=rig.voices;gh_enemy_se_banks *banks=rig.banks;
 const int bank=8;
 linked_voice_environment environment={0};uint32_t voice=0;
 gh_voice_status direct=gh_se_voice_request_attached(voices,enemy,&voice,model,-1,bank,6,0,0,
  linked_voice_probe,&environment,NULL,NULL,&voice);
 CHECK(direct==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x2cbf78&&!voice);
 CHECK(!gh_se_voice_abort_attached_owner(voices,enemy)&&!model->sound_borrowers);
 const gh_object_view resource=enemy->entry.resource;
 const gh_actor_motion_invocation issued=m->original_call;
 const float clock=m->sequence_time;
 for(unsigned bad=0;bad<8;bad++){
  if(bad==0)m->original_call.release_previous^=1;
  if(bad==1)m->original_call.candidate_offset++;
  if(bad==2)enemy->entry.resource.source.generation++;
  if(bad==3)p[0x2f7]=1;
  if(bad==4)m->pending_sound.sequence_record[0]++;
  if(bad==5)m->b.borrowed_resource_handle=1;
  if(bad==7)m->sequence_time=0;
  CHECK(gh_se_voice_request_attached_sequence_resolved(voices,enemy,request,model,-1,
   bad==6?7:bank,6,0,0,linked_voice_probe,&environment,NULL,NULL,&voice,request,banks)&&
   !voice&&word(p+0x430)==time);
  CHECK(!gh_se_voice_abort_attached_owner(voices,enemy)&&!model->sound_borrowers);
  m->sequence_time=clock;enemy->entry.resource=resource;m->original_call=issued;p[0x2f7]=0;
  m->pending_sound.sequence_record[0]=(uint8_t)trigger;m->b.borrowed_resource_handle=0;
 }
 gh_voice_status result=gh_se_voice_request_attached_sequence_resolved(voices,enemy,request,model,-1,
  bank,6,0,0,linked_voice_probe,&environment,NULL,NULL,&voice,request,banks);
 if(result)fprintf(stderr,"MD2 row%zX local 6 status%d pc%08X\n",row,result,gh_se_voice_frontier(voices));
 gh_se_voice_info info;
 CHECK(!result&&voice&&!gh_se_voice_query(voices,voice,&info)&&info.pending&&!info.native_voice&&
  info.bank==8&&info.program==6&&info.sample_slot==5&&info.rate==11025&&info.frames==64177);
 cue.accepted_local=voice;cue.request=NULL;
 CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
  !ended&&!cue.request&&word(p+0x430)==after);
 /* The request is already queued. A later AI decision cannot replace
  * its source or suppress preparation of the accepted PCM. */
 memset(p+0x2f4,0,4);
 CHECK(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,voice,&info)&&
  !info.pending&&info.native_voice&&info.bank==8&&info.program==6&&info.sample_slot==5&&info.frames);
 CHECK(!gh_se_voice_abort_attached_owner(voices,enemy)&&!model->sound_borrowers);
 CHECK(!r103_md2_voice_close(&rig));
 m->b=bindings;memcpy(p+0x2f4,&state,4);
 printf("PASS registered MD2 %zX frame%u local 6 bank8 slot5 %u frames, retry, nine refusals\n",
  row,trigger,(unsigned)info.frames);
 return 0;
}
