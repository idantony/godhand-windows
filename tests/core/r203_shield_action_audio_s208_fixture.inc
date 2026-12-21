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
 static const struct {
   unsigned base, record, selected, row, seq, mirror;
 } vectors[] = {{0x4, 0x0, 0x4, 0x1550, 0x4, 0x0},   {0x4, 0x0, 0x5, 0x1550, 0x4, 0x0},
                {0x4, 0x0, 0x6, 0x1550, 0x4, 0x0},   {0x6, 0x5, 0x6, 0x1550, 0x4, 0x0},
                {0x25, 0x1, 0x25, 0x1550, 0x4, 0x0}, {0x25, 0x2, 0x25, 0x1550, 0x4, 0x0},
                {0x4, 0x4, 0x4, 0x117c, 0x4, 0x0},   {0x4, 0xd, 0x5, 0x117c, 0x4, 0x0},
                {0x4, 0xe, 0x6, 0x117c, 0x4, 0x0},   {0x25, 0x5, 0x25, 0x117c, 0x4, 0x0},
                {0x25, 0x6, 0x25, 0x117c, 0x4, 0x0}, {0x25, 0x7, 0x25, 0x117c, 0x4, 0x0},
                {0x25, 0x8, 0x25, 0x117c, 0x4, 0x0}, {0x6, 0xf, 0x6, 0x117c, 0x4, 0x0},
                {0x4, 0x8, 0x4, 0x1140, 0x4, 0x0},   {0x4, 0x9, 0x5, 0x1140, 0x4, 0x0},
                {0x4, 0xa, 0x6, 0x1140, 0x4, 0x0},   {0x6, 0xb, 0x6, 0x1140, 0x4, 0x0},
                {0x4, 0x4, 0x4, 0x117c, 0x8, 0x1},   {0x4, 0xd, 0x5, 0x117c, 0x8, 0x1},
                {0x4, 0xe, 0x6, 0x117c, 0x8, 0x1},   {0x25, 0x5, 0x25, 0x117c, 0x8, 0x1},
                {0x25, 0x6, 0x25, 0x117c, 0x8, 0x1}, {0x25, 0x7, 0x25, 0x117c, 0x8, 0x1},
                {0x25, 0x8, 0x25, 0x117c, 0x8, 0x1}, {0x6, 0xf, 0x6, 0x117c, 0x8, 0x1},
                {0x4, 0x8, 0x4, 0x1140, 0x8, 0x1},   {0x4, 0x9, 0x5, 0x1140, 0x8, 0x1},
                {0x4, 0xa, 0x6, 0x1140, 0x8, 0x1},   {0x6, 0xb, 0x6, 0x1140, 0x8, 0x1}};
 for (unsigned i = 0; i < sizeof(vectors) / sizeof(vectors[0]); i++) {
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
   p[0x2f6] = 1;
   unsigned seed = 0;
   gh_game_mt choice;
   uint32_t draw;
   do {gh_game_mt_seed_0030f2b0(&choice,++seed);C(!gh_game_mt_next_0030f348(&choice,&draw));}
  while(vectors[i].base==4&&draw%3!=vectors[i].selected-4);
  gh_game_mt_seed_0030f2b0(&b->entry.init->random,seed);
  for(unsigned frame=0;frame<60&&!capture.capture.count;frame++){int ended=0;uint32_t pc=0;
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
 puts("PASS actualR203 EM1C57 local4three/25two/6,real1550C1/SEQ,damagedC1+source rejects,deferred native PCM11025/16000");
}
