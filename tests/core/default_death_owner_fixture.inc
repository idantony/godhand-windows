/* A real MD1 registration and original wrapper, paused at an unsupported
 * held-object consumer. This proves admission, not a complete death frame. */
static void check_default_death_owner_component(gh_enemy_actor *enemy,gh_disc *disc,
 const gh_title_player_view *player)
{
 gh_enemy_entry *entry=&enemy->entry;gh_actor_model *model=&entry->initialize.model.model;
 gh_actor_motion *motion=&enemy->motion.motion;uint8_t *p=entry->object.view.bytes;
 const gh_enemy_request request=entry->request;
 const gh_actor_motion_bindings previous=motion->b;
 uint8_t *saved=malloc(model->root.size);C(saved);memcpy(saved,p,model->root.size);
 const size_t elf_size=(size_t)gh_disc_boot_elf_size(disc);uint8_t *elf=malloc(elf_size);
 C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_size));
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_size));
 entry->request.entry_number=11;entry->request.appearance=5;
 memcpy(p+0x640,&(uint16_t){11},2);p[0x1650]=5;word_at(p+0x16c4,1);
 word_at(p+0x2f4,0x0701);word_at(p+0x17b4,12);p[0x17ba]=p[0x17bb]=p[0x17bc]=p[0x17bd]=1;
 word_at(p+0x5a8,0x3f800000);word_at(p+0x3a8,0x3f800000);word_at(p+0x444,0x3f800000);
 memcpy(p+0x570,&(uint16_t){0xffff},2);
 gh_actor_motion_bindings bindings=previous;bindings.ik_globals=&ik;
 /* Establish a real native MTB with no previous SEQ before the observed C1
  * wrapper; no release callback is replaced by a success spy. */
 C(!gh_actor_motion_begin_002a8578(motion,&bindings,read_word(entry->resource.bytes+0x5e0),SIZE_MAX,0));
 gh_actor_motion_call bind={0};
 gh_actor_motion_status opened=gh_actor_motion_call_open_parameters_002a8578(&bind,motion,&bindings,
   read_word(entry->resource.bytes+0x5e0),read_word(entry->resource.bytes+0x5e4),0,5,0,1);
 if(opened)fprintf(stderr,"death fixture bind status%u pc%08X registered%d default%d hp%u\n",
   opened,bind.frontier,gh_enemy_entry_model_is_registered(model),gh_enemy_entry_model_is_default_counter(model),
   (unsigned)(p[0x54a]|p[0x54b]<<8));
 C(!opened);
 C(!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete&&motion->original_call.complete);
 word_at(p+0x2f4,0x0102);word_at(p+0x6e4,1);
 const gh_game_mt random=entry->b.init->random;const gh_model_view script=model->script;
 const size_t extent=entry->resource.file_extent;
 const gh_actor_motion_invocation invocation=motion->original_call;
 for(unsigned bad=0;bad<9;++bad){
  entry->published=bad!=1;model->native_identity=bad==2?NULL:model;
  model->script=script;entry->resource.file_extent=extent;entry->request.dependency_flags=request.dependency_flags;
  motion->original_call=invocation;
  if(bad==3)model->script.bytes++;
  if(bad==4)--entry->resource.file_extent;
  if(bad==5)entry->request.dependency_flags=2;
  if(bad==6)motion->original_call.complete=0;
  if(bad==7)motion->original_call.resource++;
  if(bad==8)motion->original_call.release_previous=0;
  gh_enemy202_move call={.stage=8};
  const gh_actor_motion_status status=gh_enemy202_move_00208be0(&call,enemy,player,elf,elf_size);
  if(!status||(!bad&&call.frontier!=0x26a938))fprintf(stderr,"death owner bad%u status%u pc%08X\n",bad,status,call.frontier);
  C(status!=GH_ACTOR_MOTION_OK);
  C(bad?call.frontier!=0x26a938:call.frontier==0x26a938);
  C(!memcmp(&random,&entry->b.init->random,sizeof(random))&&!read_word(p+0x54c));
 }
 entry->published=1;model->native_identity=model;model->script=script;
 entry->resource.file_extent=extent;entry->request.dependency_flags=request.dependency_flags;
 motion->original_call=invocation;word_at(p+0x6e4,0);
 gh_actor_motion_call release={0};
 C(!gh_actor_motion_call_open_release_002a84a8(&release,motion,motion->b.effect,motion->b.context)&&
   !gh_actor_motion_call_release_step_002a84a8(&release)&&release.complete);
 motion->b=previous;entry->request=request;memcpy(p,saved,model->root.size);free(saved);free(elf);
 puts("PASS registered MD1 default death: original fall invocation,8 owner/provenance exclusions,held-cleanup boundary and no MT");
}
