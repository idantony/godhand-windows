#include "r103_wall_audio_fixture.inc"
#include "r103_md1_mirror_core_fixture.inc"
/* Genuine EM04/MD1 registered R103 stamp6/7, isolated from damage fixtures. */
static void check_r103_em03_core7c(gh_disc *disc,gh_heap *heap,gh_audio_registry *registry,
 const gh_se_mix *mix,const gh_actor_attached_sound_bindings *template)
{
 size_t rn,en;uint8_t *rd=read_file(disc,"st1/r103.dat",&rn),*em=read_file(disc,"em/em04.dat",&en);
 gh_bundle room;gh_room_pools pools={0};gh_game_scene_tables tables={0};
 C(!gh_bundle_open(rd,rn,&room)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap)&&!gh_scene_actors_0012e670(&tables,&room));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*objects;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&!gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
 int added,original;C(!gh_game_objects_add_pinned_001fece0(objects,0x204,em,en,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x204,em,en));
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));
 gh_boot_work work=*template->work;work.room=0x103;memcpy((uint8_t*)&work+0x5e4,&(uint32_t){0x20000000},4);
 uint8_t save[GH_CORE_SAVE_BYTES]={0},scenario=0,serial=0;uint32_t fog=0;
 gh_enemy_entry_bindings eb={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,
  .room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save={save,sizeof(save)},.scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE};
 gh_sound_span programs,sys,samples,afd,sample,tail;
 C(!gh_audio_bank_views(registry,0,&programs,&sys,&samples,&afd)&&!gh_audio_sample_at(registry,0,84,&sample,&tail));
 C(word(sample.data)==0x38280&&word(sample.data+4)==20000&&word(sample.data+8)==0x5fc080ff&&!word(sample.data+12));
 gh_adpcm_pcm pcm={0};C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&pcm)&&pcm.frames);size_t raw_frames=pcm.frames;gh_audio_pcm_release(&pcm);
 uint8_t *row=(uint8_t*)programs.data+word(programs.data+4)+0x7c*48,saved_row[48];memcpy(saved_row,row,48);
 uint32_t offset=word(sample.data);uint64_t baseline_hash=0;size_t baseline_frames=0;
 for(unsigned stamp=6;stamp<=7;stamp++){
  gh_enemy_actor enemy={0};gh_enemy_entry *entry=&enemy.entry;
  gh_enemy_request request={.object_kind=0x204,.dependency_kind=0x203,.entry_number=stamp,.flags=0x14000000,.appearance=24};
  C(gh_enemy_entry_002905d0(entry,&eb,&request,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&entry->published);
  gh_actor_model *model=&entry->initialize.model.model;uint8_t *raw=entry->object.view.bytes;
  C(gh_enemy_entry_model_has_registered_resource(model)&&entry->initialize.model.occurrence==1);
  if(stamp==6)check_r103_md1_mirror_core(disc,entry);
  if(stamp==7)check_r103_wall_audio(disc,registry,mix,template,&tables,entry);
  uint8_t *saved=malloc(model->root.size);C(saved);memcpy(saved,raw,model->root.size);
  for(unsigned trial=0;trial<12;trial++){
   memcpy(raw,saved,model->root.size);memcpy(raw+0x2f4,&(uint32_t){0x01006900},4);memcpy(row,saved_row,48);
   const gh_object_view resource=entry->resource;
   if(trial==2)raw[0x2f6]=1;
   if(trial==3)raw[0x2f7]=0;
   if(trial==4)entry->published=0;
   if(trial==5)entry->request.flags=0;
   if(trial==6)++entry->resource.source.generation;
   if(trial==7)row[16]^=1;
   if(trial==8)raw[0x1650]=15;
   if(trial==9)memcpy((uint8_t*)sample.data,&(uint32_t){offset+16},4);
   if(trial==10)model->native_identity=NULL;
   gh_se_voice_engine *voices;C(!gh_se_voice_create(registry,(gh_audio_output*)&transport,mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc));
   gh_actor_attached_sound source={0};gh_actor_attached_sound_bindings b=*template;b.voices=voices;b.work=&work;b.random=&init->random;
   gh_game_mt_seed_0030f2b0(&init->random,3);const gh_game_mt before_mt=init->random;
   C(!gh_actor_attached_sound_bind(&source,&b)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
   gh_motion_sound_request cue={.model=model,.actor=&entry->object.view,.bank=0,.program=0x7c};
   uint32_t handle=0,pc=0;unsigned before=submissions;
   gh_actor_motion_status status=gh_actor_attached_sound_motion(&source,&cue,&handle,&pc);
   if((trial>=2&&trial<=8)||trial==10){
    if(!status){gh_voice_status updated=gh_se_voice_update(voices);if(!updated)fprintf(stderr,"R1037C accepted trial%u stamp%u handle%u submissions%u/%u\n",trial,stamp,handle,submissions,before);C(handle&&updated);}
    C(submissions==before);
   }
   else {
    if(trial==9){C(status&&pc==0x35fc&&model->sound_borrowers==1);memcpy((uint8_t*)sample.data,&offset,4);raw[0x2f6]=2;
     C(!gh_actor_attached_sound_motion(&source,&cue,&handle,&pc)&&handle);}
    else C(!status&&handle&&!pc);
    if(trial==1||trial==11)memcpy(raw+0x2f4,&(uint32_t){0x00011500},4);
    if(trial==11){++entry->resource.source.generation;C(gh_se_voice_update(voices)&&submissions==before);entry->resource=resource;}
    C(!gh_se_voice_update(voices)&&submissions==before+1);gh_se_voice_info info;
    C(!gh_se_voice_query(voices,handle,&info)&&info.native_voice&&!info.pending&&info.sample_slot==84&&info.rate==20000&&submitted[before].frames>=raw_frames&&submitted[before].hash);
    if(!baseline_hash){baseline_hash=submitted[before].hash;baseline_frames=submitted[before].frames;}
    else C(submitted[before].hash==baseline_hash&&submitted[before].frames==baseline_frames);
   }
   C(!memcmp(&init->random,&before_mt,sizeof(before_mt)));
   entry->published=1;entry->request.flags=request.flags;entry->resource=resource;model->native_identity=model;
   memcpy((uint8_t*)sample.data,&offset,4);memcpy(row,saved_row,48);
   C(!gh_actor_attached_sound_abort(&source)&&!model->sound_borrowers);gh_se_voice_destroy(voices);
  }
  memcpy(raw,saved,model->root.size);free(saved);C(!gh_enemy_entry_abort_prefix(entry));
 }
 C(raw_frames==5292&&baseline_frames==12523&&baseline_hash==UINT64_C(0x19A6B5EFD96986CE));
 C(!gh_scene_actors_reset_0012e800(&tables)&&!gh_game_room_pools_release(&pools));
 gh_game_objects_destroy(objects);gh_game_objects_destroy(global);free(init);free(rd);free(em);
 printf("PASS registered R103 EM03 stamps6/7 CORE7C actual EM04/MD1 sample84 raw%zu PCM%zu hash%016llX, direct/pending/retained identity and zeroMT\n",raw_frames,baseline_frames,(unsigned long long)baseline_hash);
}
