/* A genuine CORE01 reservation rejects a later claimed SEQ producer even
 * after the actor's phase changes. The SEQ record itself remains original;
 * only its normalized program is deliberately forged in this negative case. */
static unsigned md2_critical_retry_probe_calls;
static int md2_critical_retry_pause;

static gh_voice_status md2_critical_retry_probe(void *opaque,const float *position,
 int check_seh,gh_se_attached_environment *out,uint32_t *frontier)
{
 const gh_voice_status status=registry_probe(opaque,position,check_seh,out,frontier);
 if(status)return status;
 ++md2_critical_retry_probe_calls;
 if(md2_critical_retry_pause){
  /* attached_request_body's first environment probe is setup stage4. */
  C(!check_seh);
  md2_critical_retry_pause=0;
  *frontier=0x2cdd18;
  return GH_VOICE_UNSUPPORTED;
 }
 return GH_VOICE_OK;
}

static void check_registered_md2_critical_retry(gh_enemy_entry *entry,
 gh_se_voice_engine *voices,gh_actor_attached_sound *source,uint64_t critical_hash,
 gh_game_mt *random)
{
 gh_actor_model *model=&entry->initialize.model.model;
 uint8_t *actor=model->root.bytes;
 C(source->bound&&source->b.voices==voices&&source->b.random==random&&
   source->b.work==model->work&&!model->sound_borrowers&&
   gh_enemy_entry_model_has_registered_resource(model)&&
   entry->request.dependency_kind==0x20a);
 const gh_enemy_entry original_entry=*entry;
 const gh_actor_attached_sound original_source=*source;
 const gh_game_mt original_random=*random;
 const gh_actor_motion *original_motion=model->motion_owner;
 uint8_t *original_actor=malloc(model->root.size);
 uint8_t *expected_actor=malloc(model->root.size);
 C(original_actor&&expected_actor);
 memcpy(original_actor,actor,model->root.size);

 memcpy(actor+0x2f4,&(uint32_t){0x0701},4);
 memcpy(actor+0x3ac,&(uint16_t){0x8900},2);
 memcpy(actor+0x17b4,&(uint32_t){24},4);
 memcpy(actor+0x54a,&(uint16_t){124},2);
 store(actor+0x5a8,1);store(actor+0x430,7);store(actor+0x41c,-1);
 store(actor+0x444,1);store(actor+0x3a8,1);store(actor+0x440,1);
 memcpy(expected_actor,actor,model->root.size);

 /* A private owner keeps this fixture's abort independent of other voices
  * using the shared provider. All reservation arguments stay identical. */
 unsigned owner=0,key=0;
 const unsigned before=submissions;
 uint32_t handle=0;
 md2_critical_retry_probe_calls=0;
 md2_critical_retry_pause=1;
 C(gh_se_voice_request_attached(voices,&owner,&key,model,-1,0,1,0,0,
   md2_critical_retry_probe,source,registry_random,source,&handle)==GH_VOICE_UNSUPPORTED&&
   !handle&&gh_se_voice_frontier(voices)==0x2cdd18&&
   md2_critical_retry_probe_calls==1&&!md2_critical_retry_pause&&
   model->sound_borrowers==1&&submissions==before&&
   !memcmp(actor,expected_actor,model->root.size)&&
   !memcmp(random,&original_random,sizeof(original_random)));

 const uint8_t *data=entry->resource.bytes;
 const size_t extent=entry->resource.file_extent;
 C(extent>=0xc28);
 const size_t sequence=word(data+0xc24);
 C(sequence<=extent&&extent-sequence>=0x20&&
   !memcmp(data+sequence,"SEQ\0",4)&&data[sequence+0x1a]==1);
 const uint8_t *header=data+sequence;
 const size_t table=sequence+(header[12]|(unsigned)header[13]<<8);
 C(table<=extent&&extent-table>=3*12&&header[14]>=3&&!header[15]);
 const uint8_t *record=data+table+2*12;
 C(!memcmp(record,(uint32_t[]){0x00b40017,0,0},12));
 gh_actor_motion motion={.b={.model=model,.resource=data,.resource_bytes=extent,
   .work=model->work},.sequence_offset=sequence,.sequence_valid=1,.bound=1,
   .complete=1,.sequence_stage=1,.sequence_pending=4,.sequence_index=2,
   .sequence_source_flags=record[6]};
 C(!gh_motion_open_mtb3(data,extent,word(data+0xc20),&motion.motion));
 model->motion_owner=&motion;
 motion.pending_sound=(gh_motion_sound_request){.model=model,.actor=&model->root,
   .bank=0,.program=1,.sequence_owner=&motion,.sequence_record_index=2};
 memcpy(motion.pending_sound.sequence_record,record,12);
 gh_sequence_sound_proof proof;
 C(gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof)&&
   proof.source_program==0xb4&&proof.program==1&&!proof.source_bank&&!proof.bank);

 actor[0x2f6]=expected_actor[0x2f6]=1;
 C(gh_se_voice_request_attached_sequence(voices,&owner,&key,model,-1,0,1,0,0,
   md2_critical_retry_probe,source,registry_random,source,&handle,
   &motion.pending_sound)==GH_VOICE_UNSUPPORTED&&!handle&&
   gh_se_voice_frontier(voices)==0x2cbf78&&md2_critical_retry_probe_calls==1&&
   model->sound_borrowers==1&&submissions==before&&
   !memcmp(actor,expected_actor,model->root.size)&&
   !memcmp(random,&original_random,sizeof(original_random)));

 actor[0x2f6]=expected_actor[0x2f6]=0;
 model->motion_owner=original_motion;
 C(!gh_se_voice_request_attached(voices,&owner,&key,model,-1,0,1,0,0,
   md2_critical_retry_probe,source,registry_random,source,&handle)&&handle&&
   md2_critical_retry_probe_calls==2&&model->sound_borrowers==1&&submissions==before);
 gh_se_voice_info info;
 C(!gh_se_voice_query(voices,handle,&info)&&info.pending&&!info.native_voice&&
   info.sample_slot==26&&info.rate==48000);
 C(!gh_se_voice_update(voices)&&submissions==before+1&&
   submitted[before].channels==2&&submitted[before].frames==130514&&
   submitted[before].hash==critical_hash&&
   !memcmp(actor,expected_actor,model->root.size)&&
   !memcmp(random,&original_random,sizeof(original_random)));
 C(!gh_se_voice_update(voices)&&submissions==before+1&&
   !memcmp(actor,expected_actor,model->root.size)&&
   !memcmp(random,&original_random,sizeof(original_random)));
 C(!gh_se_voice_abort_attached_owner(voices,&owner)&&!model->sound_borrowers);

 memcpy(actor,original_actor,model->root.size);
 C(!memcmp(entry,&original_entry,sizeof(original_entry))&&
   !memcmp(source,&original_source,sizeof(original_source))&&
   !memcmp(random,&original_random,sizeof(original_random)));
 free(expected_actor);free(original_actor);
 puts("PASS registered MD2 CORE01 reservation: phase-changed claimed SEQ rejected, direct retry retains one stereo PCM/fullMT and releases its private owner");
}
