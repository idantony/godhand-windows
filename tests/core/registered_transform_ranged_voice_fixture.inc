/* Real EM20 ranged C1, literal CORE 3D and a queued source change. */
typedef struct {gh_actor_attached_sound *source;uint32_t handle;unsigned calls;} ranged_voice_probe;
static gh_actor_motion_status ranged_voice_callback(void *opaque,const gh_motion_sound_request *r,
 uint32_t *handle,uint32_t *pc)
{
 ranged_voice_probe *p=opaque;gh_sequence_sound_proof proof;
 C(gh_actor_motion_sequence_sound_proof(r,&proof)&&!proof.source_bank&&proof.source_program==0x3d&&
   !proof.variations&&!r->bank&&r->program==0x3d);
 gh_actor_motion_status status=gh_actor_attached_sound_motion(p->source,r,handle,pc);
 if(!status){p->calls++;p->handle=*handle;}
 return status;
}

/* The sound-only probe starts at a cue frame and owns no live emitters.
 * 2A84A8 must still visit the single mode-zero entry before rebinding. */
static gh_actor_motion_status ranged_voice_release(void *context,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *pc)
{
 unsigned *count=context;
 C(actor&&actor->bytes&&kind==0&&!mode&&!*count);
 ++*count;*pc=0;return GH_ACTOR_MOTION_OK;
}

static void verify_transform_ranged_voice(gh_enemy_entry *e,gh_actor_motion *motion,
 gh_actor_attached_sound *source,const gh_actor_attached_sound_bindings *binding,
 gh_game_scene_tables *geometry,gh_se_voice_engine *voices)
{
 gh_actor_model *model=&e->initialize.model.model;
 uint8_t *a=model->root.bytes,*saved=malloc(model->root.size);C(saved);memcpy(saved,a,model->root.size);
 const gh_game_mt initial=e->b.init->random;const uint16_t room=e->b.work->room;
 const gh_actor_motion_bindings prior=motion->b;const gh_object_view resource=e->resource;
 const unsigned frames[]={22,22,43,43};uint64_t sample_hash=0;
 for(unsigned i=0;i<4;i++){
  memcpy(a,saved,model->root.size);
  e->b.work->room=e->request.dependency_kind==0x221?0x101:0x105;
  model->motion_owner=motion;
  memcpy(a+0x2f4,&(uint32_t){0x02002300},4);a[0x17c3]=(uint8_t)(i&1);
  memcpy(a+0x548,&(uint32_t){((i<2?306u:165u)<<16)|330u},4);
  const unsigned row=i<2?0x1cd0:0x1cdc;
  ranged_voice_probe probe={.source=source};gh_actor_motion_bindings b=prior;
  b.sound=ranged_voice_callback;b.sound_context=&probe;
  memcpy(a+0x570,&(uint32_t){0xffff},4);
  gh_actor_motion_call call={0};
  int bind=gh_actor_motion_call_open_parameters_002a8578(&call,motion,&b,word(resource.bytes+row),
    word(resource.bytes+row+4+4*(i&1)),0,10,(i&1)*2,1);
  if(!bind)bind=gh_actor_motion_call_step_002a8578(&call);
  if(bind)fprintf(stderr,"Ranged SE bind i%u pc%X status%d\n",i,call.frontier,bind);
  C(!bind);
  C(gh_actor_motion_transform_ranged_effect(motion)==0x42+i);
  motion->original_call.candidate_offset++;C(!gh_actor_motion_transform_ranged_effect(motion));
  motion->original_call.candidate_offset--;
  memcpy(a+0x2f4,&(uint32_t){0x02012300},4);memcpy(a+0x430,&(float){(float)frames[i]},4);
  C(!gh_actor_attached_sound_bind(source,binding)&&!gh_actor_attached_sound_bind_scene_tables(source,geometry));
  const unsigned before=submissions;
  int ended=0;uint32_t pc=0;
  const int status=gh_actor_motion_step_00157c18(motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
  if(status||!probe.calls)fprintf(stderr,"Ranged SE %u status%d pc%X calls%u\n",i,status,pc,probe.calls);
  C(!status&&probe.calls==1&&probe.handle&&submissions==before);
  gh_se_voice_info info;C(!gh_se_voice_query(voices,probe.handle,&info)&&info.pending&&
    !info.bank&&info.program==0x3d&&info.sample_slot==41&&info.rate==22050);
  const gh_game_mt queued=e->b.init->random;
  e->resource.source.generation++;
  C(gh_se_voice_update(voices)&&submissions==before&&!memcmp(&queued,&e->b.init->random,sizeof(queued)));
  e->resource=resource;
  memcpy(a+0x2f4,&(uint32_t){0x1500},4);
  recorded_output_fail_once=1;
  C(gh_se_voice_update(voices)&&!recorded_output_fail_once&&submissions==before);
  const int16_t *pcm;size_t count;C(!gh_se_voice_pcm_view(voices,probe.handle,&pcm,&count)&&count);
  if(!i)sample_hash=pcm_hash(pcm,count);
  C(pcm_hash(pcm,count)==sample_hash&&!gh_se_voice_update(voices)&&submissions==before+1&&
    submitted[before].hash==sample_hash&&submitted[before].frames==count&&submitted[before].rate==48000&&
    !memcmp(&queued,&e->b.init->random,sizeof(queued)));
  C(!gh_actor_attached_sound_abort(source)&&!model->sound_borrowers);
  gh_actor_motion_call release={0};unsigned visits=0;
  gh_actor_motion_bindings idle=prior;idle.effect=ranged_voice_release;idle.context=&visits;
  memset(a+0x2f4,0,4);a[0x17c3]=0;
  C(!gh_actor_motion_call_open_parameters_002a8578(&release,motion,&idle,word(resource.bytes+0x1bc0),
     word(resource.bytes+0x1bc4),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&release)&&visits==1);
  motion->b=prior;
 }
 motion->b=prior;e->b.work->room=room;e->b.init->random=initial;memcpy(a,saved,model->root.size);free(saved);
 puts("PASS own220 ranged CORE3D four authored sequences, stale source, changed action and PCM retry");
}
