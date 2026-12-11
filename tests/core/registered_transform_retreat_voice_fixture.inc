/* Real launch C1 and dynamic EM20 SES, recorded PCM transport only. */
static void verify_transform_retreat_voice(gh_enemy_entry *e,gh_actor_motion *motion,
 gh_actor_attached_sound *source,const gh_actor_attached_sound_bindings *binding,
 gh_game_scene_tables *geometry,gh_se_voice_engine *voices,gh_audio_registry *registry)
{
 gh_actor_model *model=&e->initialize.model.model;uint8_t *a=model->root.bytes;
 uint8_t *saved=malloc(model->root.size);C(saved);memcpy(saved,a,model->root.size);
 const gh_game_mt random=e->b.init->random;const gh_object_view resource=e->resource;
 const uint16_t room=e->b.work->room;e->b.work->room=0x102;
 unsigned positives=0,negatives=0;
 for(unsigned variant=0;variant<4;++variant)for(unsigned mirror=0;mirror<2;++mirror)
 for(unsigned start=0;start<2;++start)for(unsigned wanted=0;wanted<2;++wanted){
  memcpy(a,saved,model->root.size);memcpy(a+0x2f4,&(uint32_t){0x1200u|(variant<<24)},4);
  a[0x17c3]=(uint8_t)mirror;memcpy(a+0x424,&(uint16_t){0},2);
  const size_t row=variant==0?0x1be8:variant==1?0x1bf8:
    ((variant==2)==!mirror?0x1c08:0x1c18);
  model->motion_owner=motion;
  gh_actor_motion_call launch={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&launch,motion,&motion->b,
    word(resource.bytes+row),word(resource.bytes+row+4),start?0x40000000u:0,2,mirror?2:0,1)&&
    !gh_actor_motion_call_step_002a8578(&launch));
  gh_game_mt input=random,expected;uint32_t draw=0;
  for(unsigned n=0;;++n){C(n<64);expected=input;C(!gh_game_mt_next_0030f348(&expected,&draw));
   if(draw%2==wanted)break;C(!gh_game_mt_next_0030f348(&input,&draw));}
  e->b.init->random=input;
  C(!gh_actor_attached_sound_bind(source,binding)&&!gh_actor_attached_sound_bind_scene_tables(source,geometry));
  gh_motion_sound_request request={.model=model,.actor=&e->object.view,.bank=1,.program=10};
  uint32_t handle=0,pc=0;const unsigned before=submissions;
  /* Identity refusal occurs after original SES variant draw. Repairing the
   * same request must not draw again or renew an already captured source. */
  if(!variant&&!mirror&&!start){
   const gh_actor_motion_invocation original=motion->original_call;
   const uint32_t borrowed=motion->b.borrowed_resource_handle;
   for(unsigned bad=0;bad<9;++bad){
    motion->original_call=original;e->resource=resource;
    motion->b.borrowed_resource_handle=borrowed;a[0x2f6]=0;
    if(bad==0)motion->original_call.release_previous=0;
    if(bad==1)motion->original_call.blend_frames=10;
    if(bad==2)motion->original_call.motion_offset++;
    if(bad==3)motion->original_call.start_frame_bits=0x3f800000;
    if(bad==4)e->resource.source.generation++;
    if(bad==5)a[0x2f6]=1;
    if(bad==6)motion->original_call.complete=0;
    if(bad==7)motion->original_call.flags^=2;
    if(bad==8)motion->b.borrowed_resource_handle=1;
    C(gh_actor_attached_sound_motion(source,&request,&handle,&pc)&&!handle&&pc&&
      submissions==before&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
    ++negatives;
   }
   a[0x2f6]=0;motion->original_call=original;e->resource=resource;motion->b.borrowed_resource_handle=borrowed;
  }
  C(!gh_actor_attached_sound_motion(source,&request,&handle,&pc)&&handle&&!pc&&
    submissions==before&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
  gh_se_voice_info info;C(!gh_se_voice_query(voices,handle,&info)&&info.bank==16&&info.program==10+(int)wanted&&info.pending);
  const int16_t *pcm;size_t frames;C(!gh_se_voice_pcm_view(voices,handle,&pcm,&frames)&&frames);
  gh_sound_span sample,tail;C(!gh_audio_sample_at(registry,16,7+wanted,&sample,&tail));
  C(word(sample.data)==(wanted?85808u:76576u)&&word(sample.data+4)==11025);
  uint8_t header[16];memcpy(header,sample.data,16);
  memcpy((uint8_t*)sample.data,&(uint32_t){word(sample.data)+16},4);
  C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==before&&
    !memcmp(&expected,&e->b.init->random,sizeof(expected)));
  memcpy((uint8_t*)sample.data,header,16);
  C(!gh_se_voice_update(voices)&&submissions==before+1&&
    !memcmp(&expected,&e->b.init->random,sizeof(expected)));
  C(!gh_actor_attached_sound_abort(source)&&!model->sound_borrowers);++positives;
 }
 printf("PASS own220 retreat direct logical1:+10 physical16 variants10/11: %u real launch C1 vectors, %u identity refusals, one MT and sample retry without redraw\n",positives,negatives);
 memcpy(a,saved,model->root.size);free(saved);e->resource=resource;e->b.work->room=room;e->b.init->random=random;
}
