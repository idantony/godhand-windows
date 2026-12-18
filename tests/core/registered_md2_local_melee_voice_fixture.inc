/* Drive the original EM02 MD2 SEQs against an issued EM0A bank. 8CC
 * publishes local 44 before local 4 at frame 15. Only 4 draws a variant.
 * The transport records submissions without opening a playback device. */
static void check_md2_local_melee(gh_enemy_entry *entry,gh_audio_registry *registry,
 gh_se_voice_engine *voices,gh_actor_attached_sound *source,
 const gh_actor_attached_sound_bindings *binding,gh_game_scene_tables *tables,int16_t bank)
{
 static const struct {unsigned row,frame;} cues[]={
  {0x8cc,15},{0x8d8,30},{0x918,9},{0x924,14},{0x930,25},{0x93c,15},{0xc5c,20}};
 gh_actor_model *model=&entry->initialize.model.model;
 uint8_t *actor=model->root.bytes,*saved=malloc(model->root.size);
 C(saved);memcpy(saved,actor,model->root.size);
 const gh_actor_motion *owner=model->motion_owner;
 const gh_game_mt rng=*binding->random;
 const int16_t room=entry->b.work->room;
 const uint8_t phase=entry->b.work->phase569;
 const uint8_t *r=entry->resource.bytes;
 const size_t size=entry->resource.file_extent;
 entry->b.work->room=0x105;entry->b.work->phase569=2;
 for(unsigned i=0;i<sizeof(cues)/sizeof(*cues);i++)for(unsigned variant=0;variant<2;variant++){
  memcpy(actor,saved,model->root.size);
  const unsigned row=cues[i].row,t=cues[i].frame;
  const int grab=row==0xc5c;
  const unsigned selected=grab?6:4+variant;
  memcpy(actor+0x2f4,&(uint32_t){grab?0x14b00:0x11500},4);
  store(actor+0x430,(float)t);store(actor+0x41c,(float)t-1);
  store(actor+0x444,1);store(actor+0x3a8,1);store(actor+0x440,1);store(actor+0x5a8,1);actor[0x420]|=1;
  gh_frame_random frame={.auxiliary_word=103,.policy=GH_FRAME_CHOP_REFERENCE};
  square4_sequence_sound sink={.source=source,.require_registered_proof=1};
  gh_actor_motion motion={.b={.model=model,.resource=r,.resource_bytes=size,.work=entry->b.work,
    .sound=square4_sequence_consumer,.sound_context=&sink,.sequence_random=&frame},
    .sequence_offset=word(r+row+(grab&&variant?8:4)),.sequence_valid=1,.bound=1,.complete=1};
  C(!gh_motion_open_mtb3(r,size,word(r+row),&motion.motion));model->motion_owner=&motion;
  C(gh_actor_motion_registered_em0a_resource(&motion.b));
  C(!gh_actor_attached_sound_bind(source,binding)&&!gh_actor_attached_sound_bind_scene_tables(source,tables));
  gh_game_mt expected;
  for(unsigned seed=0;;seed++){
   C(seed<128);
   gh_game_mt_seed_0030f2b0(binding->random,seed);expected=*binding->random;
   if(grab)break;
   uint32_t draw;C(!gh_game_mt_next_0030f348(&expected,&draw));
   if((draw&1)==variant)break;
  }
  uint32_t pc=0;const unsigned before=submissions;
  const gh_actor_motion_status status=gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(status)fprintf(stderr,"MD2 melee %X t%u variant%u status%u pc%08X calls%u\n",row,t,variant,status,pc,sink.calls);
  C(!status&&!pc&&sink.calls==(i?1u:2u)&&sink.handle&&sink.request.program==(grab?6:4));
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices,sink.handle,&info)&&info.pending&&!info.native_voice&&
    info.bank==bank&&info.program==(int)selected&&info.sample_slot==selected-1&&
    info.rate==11025&&submissions==before&&!memcmp(&expected,binding->random,sizeof(expected)));
  gh_sound_span sample,tail;
  C(!gh_audio_sample_at(registry,bank,info.sample_slot,&sample,&tail)&&sample.size==16);
  const int16_t *pcm;size_t frames;
  C(!gh_se_voice_pcm_view(voices,sink.handle,&pcm,&frames)&&frames);
  const uint64_t hash=pcm_hash(pcm,frames);
  memcpy(actor+0x2f4,&(uint32_t){0x16c00},4);
  if(i==1){
   uint8_t *header=(uint8_t *)sample.data;
   header[0]^=16;
   C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==before);
   header[0]^=16;
  }
  const gh_voice_status updated=gh_se_voice_update(voices);
  if(updated)fprintf(stderr,"MD2 melee update %X status%u pc%08X\n",row,updated,gh_se_voice_frontier(voices));
  C(!updated&&!gh_se_voice_query(voices,sink.handle,&info)&&info.native_voice&&!info.pending&&
    submissions==before+sink.calls&&!memcmp(&expected,binding->random,sizeof(expected)));
  int found=0;
  for(unsigned k=before;k<submissions;k++)if(submitted[k].frames==frames&&submitted[k].hash==hash)found++;
  C(found==1&&!gh_actor_attached_sound_abort(source)&&!model->sound_borrowers&&stops==submissions);
 }
 /* The sixth recovery pair is shared. BAC has one local 6 at
  * frame 38. Its already selected sound consumes no random draw. */
 for(unsigned mode=0;mode<2;mode++)for(unsigned side=0;side<2;side++){
  memcpy(actor,saved,model->root.size);
  memcpy(actor+0x2f4,&(uint32_t){mode?0x16c00:0x16b00},4);actor[0x17c3]=(uint8_t)side;
  store(actor+0x430,38);store(actor+0x41c,37);store(actor+0x444,1);store(actor+0x3a8,1);
  store(actor+0x440,1);store(actor+0x5a8,1);actor[0x420]|=1;
  const size_t mtb=word(r+0xbac),seq=word(r+0xbb0);
  const unsigned before=submissions;
  const gh_game_mt prior=*binding->random;
  gh_frame_random frame={.auxiliary_word=103,.policy=GH_FRAME_CHOP_REFERENCE};
  square4_sequence_sound sink={.source=source,.require_registered_proof=1};
  gh_actor_motion motion={.b={.model=model,.resource=r,.resource_bytes=size,.work=entry->b.work,
    .sound=square4_sequence_consumer,.sound_context=&sink,.sequence_random=&frame},
    .sequence_offset=seq,.sequence_valid=1,.bound=1,.complete=1,.blend_frames=10,.flags=2*side,
    .original_call={.model=model,.work=entry->b.work,.resource=r,.resource_bytes=size,
      .motion_offset=mtb,.candidate_offset=seq,.blend_frames=10,.flags=2*side,.complete=1,.release_previous=1}};
  C(!gh_motion_open_mtb3(r,size,mtb,&motion.motion));model->motion_owner=&motion;
  C(!gh_actor_attached_sound_bind(source,binding)&&!gh_actor_attached_sound_bind_scene_tables(source,tables));
  uint32_t pc=0;
  motion.original_call.candidate_offset+=4;
  C(gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    pc==0x2cbf78&&!sink.handle&&submissions==before);
  /* A rejected ownership claim can reserve an unsupported voice.
   * Abort that request before issuing the valid owner on the same record. */
  C(!gh_actor_attached_sound_abort(source)&&!model->sound_borrowers&&stops==submissions);
  C(!gh_actor_attached_sound_bind(source,binding)&&!gh_actor_attached_sound_bind_scene_tables(source,tables));
  motion.original_call.candidate_offset=seq;pc=0;
  const int rc=gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(rc||pc||sink.calls!=2||!sink.handle||sink.request.program!=6||sink.request.bank!=1)
   fprintf(stderr,"BAC retry mode%u side%u rc%d pc%X calls%u handle%u program%d bank%d\n",
      mode,side,rc,pc,sink.calls,sink.handle,sink.request.program,sink.request.bank);
  C(!rc&&!pc&&sink.calls==2&&sink.handle&&sink.request.program==6&&sink.request.bank==1);
  gh_se_voice_info info;
  C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,sink.handle,&info)&&info.native_voice&&
    !info.pending&&info.bank==bank&&info.program==6&&info.sample_slot==5&&info.rate==11025&&
    submissions==before+1&&!memcmp(&prior,binding->random,sizeof(prior)));
  C(!gh_actor_attached_sound_abort(source)&&!model->sound_borrowers&&stops==submissions);
 }
 puts("PASS MD2 6B/6C BAC local 6, both mirrors, stale sequence rejection and one submission on retry");
 *binding->random=rng;memcpy(actor,saved,model->root.size);free(saved);model->motion_owner=owner;
 entry->b.work->room=room;entry->b.work->phase569=phase;
 puts("PASS MD2 six attacks with both local 4 variants, shared frame 44/4, deferred sample retry and both grab SEQs with no draw");
}
