/* Shared by the timed and airborne EM04 MD2 clips. Keep the actual
 * registry, DVD jobs and bank resolver alive until all PCM is released. */
typedef struct {
 gh_audio_registry *registry;gh_audio_output *output;
 gh_se_mix mix;gh_sound_control control;gh_se_voice_engine *voices;
 gh_heap *heap;gh_dvd_jobs jobs;gh_enemy_se_banks *banks;
} r103_md2_voice_rig;

static int r103_md2_voice_open(r103_md2_voice_rig *rig,gh_disc *disc,const gh_actor_model *model)
{
 int32_t native;gh_dvd_jobs_init(&rig->jobs,disc);
 CHECK(!gh_audio_registry_create(&rig->registry)&&!gh_audio_startup_load(rig->registry,disc)&&
  !gh_sound_control_from_startup(&rig->control,disc,rig->registry)&&!gh_heap_create(8*1024*1024,&rig->heap)&&
  !gh_audio_output_create(&rig->output,&native)&&!gh_audio_output_set_gain(rig->output,0)&&
  !gh_se_mix_boot_defaults_002c9e78(&rig->mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
  !gh_se_voice_create(rig->registry,rig->output,&rig->mix,&rig->voices)&&
  !gh_se_voice_bind_pitch_reference(rig->voices,disc));
 const gh_enemy_se_bindings binding={.control=&rig->control,.registry=rig->registry,.disc=disc,
  .dvd=&rig->jobs,.default_heap=rig->heap,.room_heap=rig->heap,.voices=rig->voices};
 CHECK(!gh_enemy_se_banks_from_startup(&binding,&rig->banks));
 gh_boot_work loading=*model->work;memset((uint8_t *)&loading+0x5e4,0,4);
 const int dependencies[]={0x200,0x203,0x20a};int32_t bank=-1;
 for(unsigned i=0;i<3;i++){
  int ready=0;
  CHECK(!gh_enemy_se_request_002cb278(rig->banks,&loading,dependencies[i],&bank)&&bank>0);
  for(unsigned n=0;n<32&&!ready;n++)CHECK(!gh_dvd_pump(&rig->jobs)&&
   !gh_enemy_se_banks_update_002cf440(rig->banks)&&!gh_enemy_se_ready_002cb778(rig->banks,bank,&ready));
  CHECK(ready);
 }
 CHECK(bank==8);return 0;
}

static int r103_md2_voice_close(r103_md2_voice_rig *rig)
{
 CHECK(!gh_enemy_se_banks_destroy(rig->banks)&&!gh_heap_used(rig->heap)&&!gh_heap_destroy(rig->heap));
 gh_se_voice_destroy(rig->voices);gh_audio_output_destroy(rig->output);gh_audio_registry_destroy(rig->registry);
 return 0;
}

/* Continue the actual 21F658 invocation after the first EST (8E4),
 * or before the first sample of a mirrored attack (8E4/8F0). */
static int check_r103_md2_strike_voice(gh_enemy_actor *enemy,gh_disc *disc,size_t row,unsigned first)
{
 gh_actor_motion *m=&enemy->motion.motion;gh_actor_model *model=m->b.model;
 uint8_t *p=model->root.bytes;uint32_t pc=0;int ended=0;
 const unsigned trigger=row==0x8e4?9:5;
 /* Rank-five 8E4 has an authored 0x3F9FFFFB speed track, so frame 9
  * is reached on sample 8. The other clips still have unit speed here. */
 const int fast=row==0x8e4&&m->sequence_offset==word(m->b.resource+0x8ec);
 const unsigned sample=fast?8:trigger;
 const uint32_t time=fast?0x411ffffb:trigger==9?0x41100000:0x40a00000;
 const uint32_t after=fast?0x4133fffa:trigger==9?0x41200000:0x40c00000;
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
  if(bad==0)m->original_call.release_previous=0;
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
 m->b=bindings;memcpy(p+0x2f4,&(uint32_t){0x00011500},4);
 printf("PASS R103 MD2 %zX frame%u local 6 bank8 slot5 %u frames, retry, nine refusals\n",
  row,trigger,(unsigned)info.frames);
 return 0;
}
