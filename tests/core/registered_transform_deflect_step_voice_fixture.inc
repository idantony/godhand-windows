/* Real23D7D0 C1 -> frame6 COREAA -> physical SES16:11/12. */
typedef struct {gh_enemy_entry *entry;gh_actor_attached_sound *source;const gh_actor_attached_sound_bindings *binding;gh_game_scene_tables *geometry;gh_game_mt input;unsigned calls;uint32_t handle;int negatives;} transform_deflect_step_probe;
static void verify_transform_step_output(transform_deflect_step_probe *probe, gh_se_voice_engine *voices,
                                         unsigned before, const gh_game_mt *expected)
{
  gh_enemy_entry *e = probe->entry;
  gh_actor_model *model = &e->initialize.model.model;
  const gh_object_view resource = e->resource;
  e->resource.source.generation++;
  C(gh_se_voice_update(voices) && submissions == before &&
    !memcmp(expected, &e->b.init->random, sizeof(*expected)));
  e->resource = resource;
  /* Each physical voice can have a different pitch. Compare this
    * prepared buffer to the exact samples the retry actually submits. */
  recorded_output_fail_once = 1;
  C(gh_se_voice_update(voices) && !recorded_output_fail_once && submissions == before);
  const int16_t *samples;
  size_t count;
  C(!gh_se_voice_pcm_view(voices, probe->handle, &samples, &count) && count);
  const uint64_t hash = pcm_hash(samples, count);
  C(!gh_se_voice_update(voices) && submissions == before + 1 && submitted[before].hash == hash &&
    submitted[before].frames == count && submitted[before].rate == 48000 &&
    !memcmp(expected, &e->b.init->random, sizeof(*expected)));
  C(!gh_actor_attached_sound_abort(probe->source) && !model->sound_borrowers);
}
static gh_actor_motion_status transform_deflect_step_sound(void *opaque,const gh_motion_sound_request *r,uint32_t *handle,uint32_t *pc)
{
 transform_deflect_step_probe *p=opaque;gh_sequence_sound_proof proof;
 C(gh_actor_motion_sequence_sound_proof(r,&proof)&&!proof.source_bank&&proof.source_program==0xaa&&
  !proof.source_flags&&!proof.variations&&proof.record_index==p->calls&&r->bank==1&&r->program==0x11);
 fprintf(stderr,"DEFLECT_PROOF bank%d program%d source%d/%d surface%u row%zX record%zu key%d\n",proof.bank,proof.program,proof.source_bank,proof.source_program,proof.surface,proof.sequence_offset,proof.record_index,r==&r->sequence_owner->pending_sound);
 gh_enemy_entry *e=p->entry;gh_actor_motion *motion=(gh_actor_motion*)r->sequence_owner;
 const gh_actor_motion saved_motion=*motion;const gh_object_view resource=e->resource;
 const gh_model_view script=r->model->script;const uint32_t state=word(e->object.view.bytes+0x2f4);
 const unsigned before=submissions;
 if(p->negatives)for(unsigned bad=0;bad<10;++bad){
  *motion=saved_motion;e->resource=resource;r->model->script=script;memcpy(e->object.view.bytes+0x2f4,&state,4);e->b.init->random=p->input;
  gh_motion_sound_request direct=*r;const gh_motion_sound_request *request=r;
  if(bad==0)e->object.view.bytes[0x2f6]=0;if(bad==1)e->object.view.bytes[0x2f6]=2;if(bad==2)e->object.view.bytes[0x2f7]=1;
  if(bad==3)motion->original_call.release_previous=0;if(bad==4)motion->original_call.blend_frames^=3;
  if(bad==5)motion->original_call.flags^=2;if(bad==6)r->model->script.bytes++;
  if(bad==7)e->resource.source.generation++;if(bad==8)motion->b.borrowed_resource_handle=1;
  if(bad==9){direct.sequence_owner=NULL;request=&direct;}
  uint32_t denied=0,frontier=0;C(gh_actor_attached_sound_motion(p->source,request,&denied,&frontier)&&!denied&&frontier&&submissions==before);
  const gh_game_mt once=e->b.init->random;
  C(gh_actor_attached_sound_motion(p->source,request,&denied,&frontier)&&!denied&&submissions==before&&!memcmp(&once,&e->b.init->random,sizeof(once)));
  C(!gh_actor_attached_sound_abort(p->source));
  C(!gh_actor_attached_sound_bind(p->source,p->binding)&&!gh_actor_attached_sound_bind_scene_tables(p->source,p->geometry));
 }
 *motion=saved_motion;e->resource=resource;r->model->script=script;memcpy(e->object.view.bytes+0x2f4,&state,4);e->b.init->random=p->input;
 ++p->calls;gh_actor_motion_status status=gh_actor_attached_sound_motion(p->source,r,handle,pc);if(!status)p->handle=*handle;return status;
}
static void verify_transform_deflect_step_voice(gh_enemy_entry *e,gh_actor_motion *motion,
 gh_actor_attached_sound *source,const gh_actor_attached_sound_bindings *binding,
 gh_game_scene_tables *geometry,gh_se_voice_engine *voices,gh_audio_registry *registry)
{
 gh_actor_model *model=&e->initialize.model.model;uint8_t *a=model->root.bytes,*saved=malloc(model->root.size);C(saved);memcpy(saved,a,model->root.size);
 const gh_game_mt random=e->b.init->random;const uint16_t room=e->b.work->room;const gh_actor_motion_bindings old=motion->b;
 gh_object_view resource=e->resource;uint64_t pcm_hashes[2]={0};size_t pcm_frames[2]={0};
 for(unsigned mirror=0;mirror<2;++mirror)for(unsigned wanted=0;wanted<2;++wanted){
  memcpy(a,saved,model->root.size);memcpy(a+0x2f4,&(uint32_t){0x6f00},4);a[0x17c3]=(uint8_t)mirror;e->b.work->room=mirror?0x104:0x102;
  memcpy(a+0x424,&(uint16_t){0},2);model->motion_owner=motion;
  gh_game_mt input=random,expected;uint32_t draw;
  for(unsigned n=0;;++n){C(n<64);expected=input;C(!gh_game_mt_next_0030f348(&expected,&draw));if(draw%2==wanted)break;input=expected;}
  transform_deflect_step_probe probe={e,source,binding,geometry,input,0,0,!mirror&&!wanted};
  gh_actor_motion_bindings b=motion->b;b.sound=transform_deflect_step_sound;b.sound_context=&probe;
  gh_actor_motion_call call={0};C(!gh_actor_motion_call_open_parameters_002a8578(&call,motion,&b,
   word(resource.bytes+0x1d60),word(resource.bytes+0x1d64),0,1,mirror?2:0,1)&&!gh_actor_motion_call_step_002a8578(&call));
  memcpy(a+0x2f4,&(uint32_t){0x00016f00},4);
  C(!gh_actor_attached_sound_bind(source,binding)&&!gh_actor_attached_sound_bind_scene_tables(source,geometry));e->b.init->random=input;
  unsigned before=submissions;uint32_t pc=0;int ended=0;
  for(unsigned tick=0;tick<10&&!probe.calls;++tick){gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
   if(status)fprintf(stderr,"DEFLECT_STEP mirror%u wanted%u status%u pc%X calls%u frame%X\n",mirror,wanted,status,pc,probe.calls,word(a+0x430));C(!status);}
  C(probe.calls==1&&probe.handle&&submissions==before&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
  gh_se_voice_info info;C(!gh_se_voice_query(voices,probe.handle,&info)&&info.bank==16&&info.program==(int16_t)(17+wanted)&&info.pending&&info.sample_slot==10+wanted&&info.rate==14000);
  gh_sound_span sample,tail;C(!gh_audio_sample_at(registry,16,(int16_t)(10+wanted),&sample,&tail)&&word(sample.data)==94144&&word(sample.data+4)==14000);
  uint8_t header[16];memcpy(header,sample.data,16);memcpy((uint8_t*)sample.data,&(uint32_t){94160},4);
  C(gh_se_voice_update(voices)&&submissions==before&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));memcpy((uint8_t*)sample.data,header,16);
  e->resource.source.generation++;C(gh_se_voice_update(voices)&&submissions==before&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));e->resource=resource;
  /* Original decision may select15/4B/45 while this one-shot is queued. */
  memcpy(a+0x2f4,&(uint32_t){wanted?0x4b00:0x1500},4);
  recorded_output_fail_once=1;C(gh_se_voice_update(voices)&&!recorded_output_fail_once&&submissions==before&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
  const int16_t *pcm;size_t frames;C(!gh_se_voice_pcm_view(voices,probe.handle,&pcm,&frames)&&frames);
  const uint64_t hash=pcm_hash(pcm,frames);
  if(!mirror){pcm_hashes[wanted]=hash;pcm_frames[wanted]=frames;}
  fprintf(stderr,"DEFLECT_PCM mirror%u wanted%u frames%zu hash%llX\n",mirror,wanted,frames,(unsigned long long)hash);
  C(!gh_se_voice_update(voices)&&submissions==before+1&&submitted[before].hash==hash&&submitted[before].frames==frames&&submitted[before].rate==48000);
  memcpy(a+0x2f4,&(uint32_t){0},4);C(!gh_se_voice_update(voices)&&submissions==before+1&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
  C(!gh_actor_attached_sound_abort(source)&&!model->sound_borrowers);
  if(e->request.flags&&mirror&&wanted){
   /* Same-address/extent validB must not renew already queued sourceA. */
   memcpy(a+0x2f4,&(uint32_t){0x6f00},4);probe.input=e->b.init->random;probe.calls=probe.handle=0;
   call=(gh_actor_motion_call){0};C(!gh_actor_motion_call_open_parameters_002a8578(&call,motion,&motion->b,
    word(resource.bytes+0x1d60),word(resource.bytes+0x1d64),0,1,2,1)&&!gh_actor_motion_call_step_002a8578(&call));
   memcpy(a+0x2f4,&(uint32_t){0x00016f00},4);
   C(!gh_actor_attached_sound_bind(source,binding)&&!gh_actor_attached_sound_bind_scene_tables(source,geometry));
   const unsigned before_replace=submissions;
   for(unsigned tick=0;tick<10&&!probe.calls;++tick)C(!gh_actor_motion_step_00157c18(motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc));C(probe.handle);
   const gh_game_mt committed=e->b.init->random;const gh_object_view old_source=e->resource;int added;
   C(!gh_game_objects_add_pinned_001fece0(e->b.room_objects,0x220,old_source.bytes,old_source.size,&added)&&added&&
    !gh_game_objects_set_file_extent(e->b.room_objects,0x220,old_source.bytes,old_source.file_extent)&&
    !gh_game_objects_find(e->b.room_objects,0x220,&e->resource)&&e->resource.bytes==old_source.bytes&&
    e->resource.source.generation!=old_source.source.generation&&gh_enemy_entry_has_registered_transform_resource(e));
   C(gh_se_voice_update(voices)&&gh_se_voice_update(voices)&&submissions==before_replace&&!memcmp(&committed,&e->b.init->random,sizeof(committed)));
   C(!gh_actor_attached_sound_abort(source)&&!model->sound_borrowers);resource=e->resource;
  }
 }
 /* 24E918 rear C1 retains the four authored COREAA records, for both
  * the ordinary rear hit and the kick. No direct cue is issued here. */
 if (!e->request.flags)
   for (unsigned critical = 0; critical < 2; critical++)
     for (unsigned mirror = 0; mirror < 2; mirror++) {
       memcpy(a, saved, model->root.size);
       model->motion_owner = motion;
       e->b.work->room = 0x102;
       memcpy(a + 0x2f4, &(uint32_t){critical ? 0x20101u : 0x20001u}, 4);
       memcpy(a + 0x3ac, &(uint16_t){critical ? 0x940 : 0x840}, 2);
       a[0x17c3] = (uint8_t)mirror;
       memcpy(a + 0x54a, &(uint16_t){100}, 2);
       memcpy(a + 0x17ac, &(uint32_t){critical ? 112u : 103u}, 4);
       memcpy(a + 0x17b4, &(uint32_t){critical ? 12u : 3u}, 4);
       memset(a + 0x424, 0, 2);
       transform_deflect_step_probe probe = {e,      source, binding, geometry,
                                             random, 0,      0,       !critical && !mirror};
       gh_actor_motion_bindings b = old;
       b.sound = transform_deflect_step_sound;
       b.sound_context = &probe;
       gh_actor_motion_call call = {0};
       C(!gh_actor_motion_call_open_parameters_002a8578(&call, motion, &b, word(resource.bytes + 0x540),
                                                        word(resource.bytes + 0x544), 0, 2,
                                                        0x40u | 2u * mirror, 1) &&
         !gh_actor_motion_call_step_002a8578(&call));
       gh_game_mt expected = random;
       e->b.init->random = random;
       a[0x2f6] = 3;
       const unsigned frames[] = {10, 17, 33, 37};
       for (unsigned i = 0; i < 4; i++) {
         probe.input = expected;
         probe.handle = 0;
         C(!gh_actor_attached_sound_bind(source, binding) &&
           !gh_actor_attached_sound_bind_scene_tables(source, geometry));
         const unsigned before = submissions;
         uint32_t pc = 0, draw;
         int ended = 0;
         C(!gh_game_mt_next_0030f348(&expected, &draw));
         /* Isolate each authored sound marker from the speed ramp. The
    * production sampler and sound queue still consume the real clip. */
         memcpy(a + 0x430, &(float){(float)frames[i]}, 4);
         C(!gh_actor_motion_step_00157c18(motion, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc));
         const uint8_t *record = resource.bytes + motion->sequence_offset + 0x28 + i * 12;
         C(probe.calls == i + 1 && probe.handle && (unsigned)(record[0] | record[1] << 8) == frames[i] &&
           !memcmp(&expected, &e->b.init->random, sizeof(expected)) && submissions == before);
         probe.negatives = 0;
         gh_se_voice_info info;
         C(!gh_se_voice_query(voices, probe.handle, &info) && info.pending && info.bank == 16 &&
           info.program == (int)(17 + (draw & 1u)) && info.sample_slot == 10 + (draw & 1u) &&
           info.rate == 14000);
         verify_transform_step_output(&probe, voices, before, &expected);
       }
     }
 if (!e->request.flags)
   puts("PASS both rear hits share 540/544, 4 COREAA markers, both mirrors and PCM retries");
 /* Original 258D80. Each SEQ has three different source frames.
  * End each submitted sound before the next marker to isolate its MT. */
 if(!e->request.flags)for(unsigned row=0x5f8;row<=0x600;row+=8)for(unsigned mirror=0;mirror<2;mirror++){
  memcpy(a,saved,model->root.size);e->b.work->room=0x102;model->motion_owner=motion;
  memcpy(a+0x2f4,&(uint32_t){0x1101},4);a[0x17c3]=(uint8_t)mirror;memset(a+0x424,0,2);
  memcpy(a+0x54a,&(uint16_t){259},2);memcpy(a+0x17ac,&(uint32_t){259},4);memset(a+0x17b4,0,4);
  transform_deflect_step_probe probe={e,source,binding,geometry,random,0,0,0};
  gh_actor_motion_bindings b=old;b.sound=transform_deflect_step_sound;b.sound_context=&probe;
  gh_actor_motion_call call={0};C(!gh_actor_motion_call_open_parameters_002a8578(&call,motion,&b,
   word(resource.bytes+row),word(resource.bytes+row+4),0,3,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&call));
  memcpy(a+0x2f4,&(uint32_t){0x11101},4);
  C(gh_actor_motion_bound_transform_scenery(motion));
  motion->original_call.flags^=2;C(!gh_actor_motion_bound_transform_scenery(motion));motion->original_call.flags^=2;
  a[0x17ac]++;C(!gh_actor_motion_bound_transform_scenery(motion));a[0x17ac]--;
  gh_game_mt expected=random;e->b.init->random=random;
  for(unsigned i=0;i<3;i++){
   probe.negatives=!i&&!mirror;probe.input=expected;probe.handle=0;
   C(!gh_actor_attached_sound_bind(source,binding)&&!gh_actor_attached_sound_bind_scene_tables(source,geometry));
   const unsigned before=submissions;uint32_t pc=0,draw;int ended=0;
   C(!gh_game_mt_next_0030f348(&expected,&draw));
   for(unsigned tick=0;tick<40&&probe.calls==i;tick++){
    gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
    if(status)fprintf(stderr,"transform scenery row%X mirror%u record%u pc%X status%u\n",row,mirror,i,pc,status);
    C(!status);
   }
   const unsigned wanted=draw&1;gh_se_voice_info info;
   C(probe.calls==i+1&&probe.handle&&submissions==before&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
   C(!gh_se_voice_query(voices,probe.handle,&info)&&info.pending&&info.bank==16&&info.program==(int)(17+wanted));
   verify_transform_step_output(&probe,voices,before,&expected);
  }
 }
 if(!e->request.flags)puts("PASS own220 scenery steps 5F8/600 both mirrors, three physical cues per row, stale pending and exact PCM");
 printf("PASS own220 6F frame6 COREAA->SES16:11/12 both mirrors,10 origin refusals, one SES MT, pending sample/source rejection, retained15/4B/idle PCM %zu/%zu hash%llX/%llX\n",pcm_frames[0],pcm_frames[1],(unsigned long long)pcm_hashes[0],(unsigned long long)pcm_hashes[1]);
 motion->b=old;e->b.work->room=room;e->resource=resource;e->b.init->random=random;memcpy(a,saved,model->root.size);free(saved);
}
