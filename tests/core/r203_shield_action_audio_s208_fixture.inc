typedef struct{r203_combat_local_audio capture;unsigned record;}r203_shield_action_audio;
static gh_actor_motion_status r203_shield_action_sound(void*opaque,const gh_motion_sound_request*r,uint32_t*h,uint32_t*pc)
{
 r203_shield_action_audio*a=opaque;gh_sequence_sound_proof proof={0};C(gh_actor_motion_sequence_sound_proof(r,&proof));
 *h=0;*pc=0;if(proof.record_index!=a->record)return GH_ACTOR_MOTION_OK;
 return r203_combat_local_sound(&a->capture,r,h,pc);
}
static void verify_r203_shield_action_audio(gh_enemy_ems*owner,const gh_enemy_actor_bindings*b,
 gh_dvd_jobs*dvd,gh_enemy_se_banks*banks,r203_tail_audio*audio,gh_sound_scene*scene)
{
 gh_game_title_player*root=NULL;uint32_t handle=0;gh_enemy_ems_live live={0};
 C(!gh_enemy_manager_get_00290868(b->entry.init,2,&root)&&root&&!gh_enemy_ems_handle_for_actor(owner,root,&handle)&&
   !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor*enemy=live.enemy202;gh_actor_motion*m=&enemy->motion.motion;uint8_t*p=root->view.bytes;
 uint8_t*saved=malloc(root->view.size);C(saved);memcpy(saved,p,root->view.size);const gh_actor_motion old=*m;
 const gh_game_mt saved_mt=b->entry.init->random;gh_enemy_se_banks*old_banks=enemy->entry.b.banks;enemy->entry.b.banks=banks;
 const gh_bundle_entry old_seh=scene->seh;scene->seh=(gh_bundle_entry){0};
 const gh_effect_release_bindings storage={b->entry.effects,b->entry.effects->esp_storage,b->entry.effects->emitter_storage,
   b->entry.effects->esp_storage_bytes,b->entry.effects->emitter_storage_bytes,gh_effect_create_actor_match,b->entry.effects};
 int32_t bank=-1;int ready=0;C(!gh_enemy_se_request_002cb278(banks,b->entry.work,0x21c,&bank));
 for(unsigned i=0;i<100&&!ready;i++)C(!gh_dvd_pump(dvd)&&!gh_enemy_se_banks_update_002cf440(banks)&&!gh_enemy_se_ready_002cb778(banks,bank,&ready));
 C(ready&&!gh_enemy_se_resolve_002cb418(banks,0x21c,&bank)&&bank>=1);
 /* Collect local events from the real resource's two authored SEQs.
  * Keep each selected SES alternate as a separate deferred-PCM case. */
 struct {
   unsigned base, record, selected, row, seq, mirror, frame, variants;
 } vectors[256];
 unsigned vector_count = 0, combo107 = 0;
 const uint8_t *resource = enemy->entry.resource.bytes;
 const size_t extent = enemy->entry.resource.file_extent;
 static const unsigned rows[] = {0x1550, 0x117c, 0x1140, 0x11c4};
 for (unsigned ri = 0; ri < sizeof(rows) / sizeof(*rows); ri++) {
   const unsigned row = rows[ri];
   C(row + 12 <= extent);
   for (unsigned hot = 0; hot < (row == 0x1550 ? 1u : 2u); hot++) {
     const unsigned seq = 4 + 4 * hot, offset = word(resource + row + seq);
     C(offset <= extent && extent - offset >= 32 && !memcmp(resource + offset, "SEQ", 4));
     const uint8_t *sequence = resource + offset;
     const unsigned table = sequence[12] | ((unsigned)sequence[13] << 8);
     const unsigned count = sequence[14] | ((unsigned)sequence[15] << 8);
     C(sequence[26] == 1 && table <= extent - offset && count <= (extent - offset - table) / 12);
     if (row == 0x11c4)
       C(count == 15);
     for (unsigned record = 0; record < count; record++) {
       const uint8_t *event = sequence + table + 12 * record;
       if (word(event + 8) != 1)
         continue;
       const unsigned base = event[2] | ((unsigned)event[3] << 8);
       uint8_t descriptor[48];
       C(!gh_audio_get_program(scene->registry, bank, (int16_t)base, 0, descriptor));
       const unsigned variants = descriptor[0x21];
       C(variants <= 2);
       for (unsigned alternate = 0; alternate <= variants; alternate++) {
         C(vector_count < sizeof(vectors) / sizeof(*vectors));
         vectors[vector_count].base = base;
         vectors[vector_count].record = record;
         vectors[vector_count].selected = base + alternate;
         vectors[vector_count].row = row;
         vectors[vector_count].seq = seq;
         vectors[vector_count].mirror = hot;
         vectors[vector_count].frame = event[0] | ((unsigned)event[1] << 8);
         vectors[vector_count].variants = variants;
         vector_count++;
         if (row == 0x11c4)
           combo107++;
       }
     }
   }
 }
 C(vector_count && combo107);
 for (unsigned i = 0; i < vector_count; i++) {
   memcpy(p, saved, root->view.size);
   *m = old;
   put(p + 0x2f4, vectors[i].row == 0x1550 ? 0x5700 : 0x1600);
   p[0x17c3] = (uint8_t)vectors[i].mirror;
   m->b.effect = r203_combat_local_release;
   m->b.context = (void *)&storage;
   r203_shield_action_audio capture = {.capture = {.audio = audio, .motion = m, .base = vectors[i].base},
                                       .record = vectors[i].record};
   m->b.sound = r203_shield_action_sound;
   m->b.sound_context = &capture;
   gh_actor_motion_call call = {0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&call, m, &m->b, word(m->b.resource + vectors[i].row),
                                                    word(m->b.resource + vectors[i].row + vectors[i].seq),
                                                    0, vectors[i].row == 0x1550 ? 0 : 10,
                                                    2u * vectors[i].mirror, 1) &&
     !gh_actor_motion_call_step_002a8578(&call));
   C(vectors[i].frame<m->motion.frames);
   if(vectors[i].row==0x11c4)C(m->motion.frames==107);
   p[0x2f6] = 1;
   unsigned seed = 0;
   gh_game_mt choice;
   uint32_t draw;
   do {gh_game_mt_seed_0030f2b0(&choice,++seed);C(!gh_game_mt_next_0030f348(&choice,&draw));}
  while(vectors[i].variants&&draw%(vectors[i].variants+1)!=vectors[i].selected-vectors[i].base);
  gh_game_mt_seed_0030f2b0(&b->entry.init->random,seed);
  for(unsigned frame=0;frame<=m->motion.frames&&!capture.capture.count;frame++){int ended=0;uint32_t pc=0;
   C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);}
  gh_se_voice_info info={0};C(capture.capture.count==1&&capture.capture.rejected==1&&capture.capture.handle&&
    !gh_se_voice_query(audio->voices,capture.capture.handle,&info)&&info.pending&&info.bank==bank&&info.program==(int)vectors[i].selected);
  const gh_game_mt pending=b->entry.init->random;enemy->entry.resource.source.generation++;
  C(gh_se_voice_update(audio->voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(audio->voices)==0x2ce588);
  enemy->entry.resource.source.generation--;const gh_voice_status sent=gh_se_voice_update(audio->voices);
  if(sent)fprintf(stderr,"SHIELD57 local%X record%u PCM e%d pc%X\n",vectors[i].base,vectors[i].record,sent,gh_se_voice_frontier(audio->voices));
  C(!sent&&!gh_se_voice_query(audio->voices,capture.capture.handle,&info)&&info.native_voice&&!info.pending&&info.frames&&
    info.rate==(vectors[i].base==0x25?16000u:11025u)&&info.sample_slot==(vectors[i].base==0x25?19u:vectors[i].selected)&&
    !memcmp(&pending,&b->entry.init->random,sizeof(pending)));
  C(!gh_se_voice_abort_attached_owner(audio->voices,&audio->adapter));
 }
 memcpy(p,saved,root->view.size);*m=old;free(saved);enemy->entry.b.banks=old_banks;scene->seh=old_seh;b->entry.init->random=saved_mt;
 puts(
     "PASS actual R203 EM1C local events collected from 1550/1140/117C/11C4 real C1/SEQ, 107-frame combo, SES alternates, damaged C1/source rejects, deferred PCM and no retry MT");
}
