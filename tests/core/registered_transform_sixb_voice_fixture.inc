/* Original6B row ownership survives the end-of-motion chooser. */
typedef struct {gh_actor_attached_sound *source;unsigned program,calls;uint32_t handle;} sixb_voice_probe;
static gh_actor_motion_status sixb_voice_sequence(void *opaque,const gh_motion_sound_request *r,uint32_t *h,uint32_t *pc)
{
 sixb_voice_probe *p=opaque;gh_sequence_sound_proof proof;
 C(gh_actor_motion_sequence_sound_proof(r,&proof)&&proof.source_bank==1&&
   proof.source_program==p->program&&!proof.source_flags&&!proof.variations);
 ++p->calls;gh_actor_motion_status status=gh_actor_attached_sound_motion(p->source,r,h,pc);
 if(!status)p->handle=*h;return status;
}
static void verify_transform_sixb_voice(gh_enemy_entry *e,gh_actor_motion *motion,
 gh_actor_attached_sound *source,const gh_actor_attached_sound_bindings *binding,
 gh_game_scene_tables *geometry,gh_se_voice_engine *voices)
{
 gh_actor_model *model=&e->initialize.model.model;uint8_t *a=model->root.bytes;
 uint8_t *saved=malloc(model->root.size);C(saved);memcpy(saved,a,model->root.size);
 const gh_game_mt random=e->b.init->random;const gh_object_view resource=e->resource;
 const gh_actor_motion_bindings original_binding=motion->b;
 const uint16_t room=e->b.work->room;e->b.work->room=0x102;
 unsigned vectors=0;
 for(unsigned six_c=0;six_c<2;++six_c)for(unsigned row=0;row<2;++row)for(unsigned mirror=0;mirror<2;++mirror)
 for(unsigned request_program=10;request_program<=11;++request_program)
 for(unsigned wanted=0;wanted<(request_program==10?2u:1u);++wanted){
  memcpy(a,saved,model->root.size);memcpy(a+0x2f4,&(uint32_t){six_c?0x6c00u:0x6b00u},4);
  a[0x17c3]=(uint8_t)mirror;memcpy(a+0x424,&(uint16_t){0},2);model->motion_owner=motion;
  const size_t offset=row?0x1d70:0x1d68;gh_actor_motion_call bind={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,motion,&motion->b,
    word(resource.bytes+offset),word(resource.bytes+offset+4),0,10,mirror?2:0,1)&&
    !gh_actor_motion_call_step_002a8578(&bind));
  C(gh_actor_motion_bound_transform_recovery(motion));
  /* Original chooser may have selected idle before2744E0 is called. */
  memcpy(a+0x2f4,&(uint32_t){0},4);
  gh_game_mt input=random,expected;uint32_t draw=0;
  if(request_program==10){
   for(unsigned n=0;;++n){C(n<64);expected=input;C(!gh_game_mt_next_0030f348(&expected,&draw));
    if(draw%2==wanted)break;C(!gh_game_mt_next_0030f348(&input,&draw));}
  }else expected=input;
  e->b.init->random=input;C(!gh_actor_attached_sound_bind(source,binding)&&
    !gh_actor_attached_sound_bind_scene_tables(source,geometry));
  gh_motion_sound_request request={.model=model,.actor=&e->object.view,.bank=1,.program=(int16_t)request_program};
  uint32_t handle=0,pc=0;const unsigned before=submissions;
  const gh_actor_motion_invocation call=motion->original_call;
  for(unsigned bad=0;bad<6;++bad){
   motion->original_call=call;e->resource=resource;
   if(bad==0)motion->original_call.release_previous=0;
   if(bad==1)motion->original_call.blend_frames=2;
   if(bad==2)motion->original_call.start_frame_bits=0x40000000;
   if(bad==3)motion->original_call.motion_offset++;
   if(bad==4)motion->original_call.flags^=2;
   if(bad==5)e->resource.source.generation++;
   C(gh_actor_attached_sound_motion(source,&request,&handle,&pc)&&!handle&&pc&&
     submissions==before&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
  }
  motion->original_call=call;e->resource=resource;
  C(!gh_actor_attached_sound_motion(source,&request,&handle,&pc)&&handle&&!pc&&
    submissions==before&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
  gh_se_voice_info info;C(!gh_se_voice_query(voices,handle,&info)&&info.bank==16&&
    info.program==(int16_t)(request_program==10?10+wanted:11)&&info.pending);
  const gh_object_source_witness witness=e->resource.source;e->resource.source.generation++;
  C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==before&&
    !memcmp(&expected,&e->b.init->random,sizeof(expected)));e->resource.source=witness;
  C(!gh_se_voice_update(voices)&&submissions==before+1&&
    !memcmp(&expected,&e->b.init->random,sizeof(expected)));
  C(!gh_actor_attached_sound_abort(source)&&!model->sound_borrowers);++vectors;
 }
 /* Actual authored literal SEQ: row1D68 frame5 local10 and row1D70
  * frame11 local11, zero SEQ variation; SES10 alone consumes its draw. */
 for(unsigned row=0;row<2;++row){
  memcpy(a,saved,model->root.size);memcpy(a+0x2f4,&(uint32_t){0x00016b00},4);
  a[0x17c3]=0;memcpy(a+0x424,&(uint16_t){0},2);model->motion_owner=motion;
  sixb_voice_probe probe={.source=source,.program=row?11:10};
  gh_actor_motion_bindings mb=motion->b;mb.sound=sixb_voice_sequence;mb.sound_context=&probe;
  const size_t offset=row?0x1d70:0x1d68;gh_actor_motion_call bind={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,motion,&mb,
   word(resource.bytes+offset),word(resource.bytes+offset+4),0,10,0,1)&&
   !gh_actor_motion_call_step_002a8578(&bind));
  C(!gh_actor_attached_sound_bind(source,binding)&&!gh_actor_attached_sound_bind_scene_tables(source,geometry));
  e->b.init->random=random;gh_game_mt expected=random;uint32_t draw=0;
  if(!row)C(!gh_game_mt_next_0030f348(&expected,&draw));
  const float frame=row?11.0f:5.0f;memcpy(a+0x430,&frame,4);int ended=0;uint32_t pc=0;
  const unsigned before=submissions;
  C(!gh_actor_motion_step_00157c18(motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
    probe.calls==1&&probe.handle&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
  C(!gh_se_voice_update(voices)&&submissions==before+1&&
    !memcmp(&expected,&e->b.init->random,sizeof(expected)));
  C(!gh_actor_attached_sound_abort(source)&&!model->sound_borrowers);
 }
 printf("PASS own220 6B direct10/11: %u real row/mirror/variant vectors, C1/source refusals, post-chooser ownership and no redraw on retry\n",vectors);
 memcpy(a,saved,model->root.size);free(saved);e->resource=resource;e->b.work->room=room;e->b.init->random=random;
 motion->b.sound=original_binding.sound;motion->b.sound_context=original_binding.sound_context;
}
