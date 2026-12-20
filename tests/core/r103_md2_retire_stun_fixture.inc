/* A real arena MD2 CORE4 chain can retain trails after the emitters
 * have stopped. Both actors share the same part-four source. */
static int check_arena_md2_trail_retirement(gh_enemy_ems *owner,gh_game_init_state *init,const uint8_t *elf,
 size_t elf_size,const uint8_t *core,size_t core_size,const gh_bundle *room,unsigned stamp)
{
 gh_game_title_player *actor=NULL,player={0};gh_enemy_ems_live live={0};uint32_t handle;
 uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
 CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
       !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202&&!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
 const gh_game_mt random=init->random;const uint8_t published=entry->published;
 uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size);
 CHECK(saved&&gh_enemy_entry_model_has_registered_resource(live.model));memcpy(saved,p,actor->view.size);
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);
 memcpy(p+0x2f4,&(uint32_t){0x0f01},4);
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 gh_game_effects *provider=calloc(1,sizeof(*provider));
 CHECK(esp&&emit&&provider&&!gh_game_effects_initialize_00305a68(provider,esp,0x100180,emit,0x26060,core,core_size,room));
 const gh_effect_create_bindings b={.storage={provider,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,provider},
   .work=entry->b.work,.random=&init->random,.model=live.model,.atan_coeff=enemy->b.atan_coeff};
 gh_effects_frame_globals globals={0};gh_game_scene_aux profile={0};gh_game_effects_frame frame={0};
 CHECK(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size));
 uint32_t clock=0,pc=0;unsigned slot=0;
 const gh_effects_frame_bindings update={.storage=b.storage,.work=b.work,.init=init,.current_player=&player.view,
   .globals=&globals,.profile=&profile,.clock=boss_stun_clock,.clock_context=&clock,.atan_coeff=enemy->b.atan_coeff,
   .policy=GH_STATIC_BINARY32_REFERENCE,.actors=enemy->b.actors};
 gh_effect_create_call create={0};
 CHECK(!gh_effect_create_em0a_stun_part4_00306900(&create,&actor->view)&&
   !gh_game_effect_create_00306528(&create,&b)&&create.complete&&create.count==2);
 CHECK(!gh_effect_create_bind_trail_pools(provider,entry->b.pools));
 for(unsigned i=0;i<12;i++){
  const gh_effect_status status=gh_game_effects_frame_update_0030f228(&frame,&update);
  if(status)fprintf(stderr,"MD2 trail age%u status%u pc%08X stage%u/%u\n",i,status,frame.frontier,frame.stage,frame.esp_stage);
  CHECK(!status);
 }
 /* Stop the emitters alone. The unlinked children keep their lifetimes. */
 CHECK(!gh_game_effect_release_00306200(&b.storage,&actor->view,3,0,&pc,&slot));
 unsigned slots[1024],trails=0;
 for(unsigned age=0;age<80;age++){
  CHECK(!gh_game_effects_frame_update_0030f228(&frame,&update));
  gh_effect_emitter_view source;
  if(!gh_effect_create_emitter_at(provider,0,&source)||!gh_effect_create_emitter_at(provider,1,&source))continue;
  unsigned count=0,other=0;
  for(unsigned i=0;i<1024;i++){
   gh_effect_esp_view child;if(gh_effect_create_esp_at(provider,i,&child))continue;
   if(child.type!=9||child.actor!=&actor->view||child.parent_emitter!=-1)other++;
   else slots[count++]=i;
  }
  if(!other&&count){trails=count;break;}
 }
 CHECK(trails);
 memcpy(p+0x2f4,&(uint32_t){0x00040202},4);memset(p+0x54a,0,2);
 memcpy(p+0x250,&(uint32_t){0xe0210020},4);memcpy(p+0x24c,&(float){.5f},4);
 p[0x2b6]=210;p[0x2b7]=80;p[0x2bc]=111;entry->published=0;
 const gh_game_mt before=init->random;
 for(unsigned bad=0;bad<6;bad++){
  const unsigned offset=bad==0?0x120:bad==1?0x114:4;
  if(bad<3)for(unsigned i=0;i<trails;i++)esp[0x400*slots[i]+offset]^=1;
  if(bad==3)p[0x54a]=1;
  if(bad==4)p[0x640]^=4;
  if(bad==5)p[0x2f6]=3;
  int borrowed=0;
  CHECK(!gh_effect_create_prepare_actor_retirement(provider,&actor->view)&&
    !gh_effect_create_actor_has_live_refs(provider,&actor->view,&borrowed)&&borrowed);
  if(bad<3)for(unsigned i=0;i<trails;i++)esp[0x400*slots[i]+offset]^=1;
  if(bad==3)p[0x54a]=0;
  if(bad==4)p[0x640]^=4;
  if(bad==5)p[0x2f6]=4;
 }
 int borrowed=1;
 CHECK(!gh_effect_create_prepare_actor_retirement(provider,&actor->view)&&
       !gh_effect_create_actor_has_live_refs(provider,&actor->view,&borrowed)&&!borrowed&&
       !memcmp(&before,&init->random,sizeof(before)));
 for(unsigned i=0;i<trails;i++){
  gh_effect_esp_view child;CHECK(!gh_effect_create_esp_at(provider,slots[i],&child)&&!child.actor&&!child.selector&&
   child.retired_actor.valid&&child.retired_actor.flags==0xe0210020&&child.retired_actor.tint_alpha==.5f&&
   !memcmp(child.retired_actor.opacity,(uint8_t[]){210,80,111},3)&&gh_effect_player_attachment_esp_is_bound(provider,&child));
 }
 memset(p,0xa5,actor->view.size);
 for(unsigned i=0;i<80;i++)CHECK(!gh_game_effects_frame_update_0030f228(&frame,&update));
 for(unsigned i=0;i<1024;i++){gh_effect_esp_view gone;CHECK(gh_effect_create_esp_at(provider,i,&gone));}
 memcpy(p,saved,actor->view.size);entry->published=published;init->random=random;
 gh_effect_create_forget_on_owner_destroy(provider);free(provider);free(esp);free(emit);free(saved);
 printf("PASS R103 MD2 stamp%u releases %u unlinked CORE4 trails, six refusals and natural expiry\n",stamp,trails);
 return 0;
}


/* 24FFAC issued 9F8/9FC C1 before CORE 58:04/08. The Heat wave
 * fixture verifies the Take that publishes this depleted ledger. */
static int check_r103_md2_recoil_effect(gh_enemy_ems *owner,gh_game_init_state *init,const uint8_t *elf,
 size_t elf_size,const uint8_t *core,size_t core_size,const gh_bundle *room)
{
 gh_game_title_player *actor=NULL,player={0};gh_enemy_ems_live live={0};uint32_t handle,pc=0;
 uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
 CHECK(!gh_enemy_manager_get_00290868(init,5,&actor)&&actor&&!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
  !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202&&live.model->motion_owner);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;gh_actor_motion *motion=&enemy->motion.motion;
 CHECK(live.model->motion_owner==motion);
 const gh_actor_motion original=*motion;const gh_actor_model model=*live.model;const gh_game_mt random=init->random;
 const gh_object_view resource=entry->resource;const size_t size=actor->view.size;
 uint8_t *p=actor->view.bytes,*saved=malloc(size),*parts=malloc(model.part_count*0x220u);
 CHECK(saved&&parts&&gh_effect_registered_em0a_charge_owner(live.model,&actor->view)&&
  !gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));memcpy(saved,p,size);
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(player.view.alias_f0,actor->view.alias_f0,12);
 for(unsigned i=0;i<model.part_count;i++)memcpy(parts+i*0x220u,model.parts[i].bytes,0x220);
 memcpy(p+0x2f4,&(uint32_t){0x301},4);memset(p+0x54a,0,2);memcpy(p+0x17ac,&(uint32_t){4},4);
 memcpy(p+0x17b4,&(uint32_t){5},4);memcpy(p+0x16d0,&(uint32_t){0x04201002},4);
 memcpy(p+0x16d4,&(uint32_t){0x08000000},4);p[0x17c3]=0;
 memset(p+0x6ec,0,4);memset(p+0x6f0,0,4);memset(p+0x700,0,8);memset(p+0x70c,0,4);memset(p+0x730,0,4);memset(p+0x738,0,4);
 motion->b.effect=r103_md2_release;motion->b.context=entry->b.effects;
 gh_actor_motion_call bind={0};CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,motion,&motion->b,
  word(resource.bytes+0x9f8),word(resource.bytes+0x9fc),0,2,0,1)&&
  !gh_actor_motion_call_step_002a8578(&bind)&&bind.complete&&word(resource.bytes+0x9f8)==0x36cd80&&word(resource.bytes+0x9fc)==0x36db40);
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);gh_game_effects *provider=calloc(1,sizeof(*provider));
 CHECK(esp&&emit&&provider&&!gh_game_effects_initialize_00305a68(provider,esp,0x100180,emit,0x26060,core,core_size,room));
 const gh_effect_create_bindings b={.storage={provider,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,provider},
  .work=entry->b.work,.random=&init->random,.model=live.model,.atan_coeff=enemy->b.atan_coeff};
 for(unsigned bad=0;bad<5;bad++){
  const gh_actor_motion active=*motion;gh_effect_create_call call={0};
  if(!bad)motion->original_call.release_previous=0;
  if(bad==1)motion->original_call.candidate_offset++;
  if(bad==2)motion->b.borrowed_resource_handle=1;
  if(bad==3)entry->resource.source.generation++;
  if(bad==4)motion->original_call.blend_frames=motion->blend_frames=3;
  CHECK(gh_effect_create_enemy_knockdown_model_002a8608(&call,&actor->view,4,live.model)==GH_EFFECT_UNSUPPORTED&&
   !call.active&&!word(emit+0x26000)&&!memcmp(&random,&init->random,sizeof(random)));
  *motion=active;entry->resource=resource;
 }
 /* 2A8608 stores kind zero and release mode two on the owner. */
 memset(p+0x570,0,2);memcpy(p+0x574,&(uint32_t){2},4);
 for(unsigned index=4;index<=8;index+=4){
  gh_effect_create_call call={0};CHECK(!gh_effect_create_enemy_knockdown_model_002a8608(&call,&actor->view,index,live.model)&&
   !gh_game_effect_create_00306528(&call,&b)&&call.complete&&call.count==(index==4?1u:2u));
 }
 for(unsigned slot=0;slot<3;slot++){
  gh_effect_emitter_view v;CHECK(!gh_effect_create_emitter_at(provider,slot,&v)&&v.creator==provider&&v.creator_identity&&
   v.part==live.model->parts&&v.actor==&actor->view&&gh_effect_knockdown_emitter_is_bound(&v));
  gh_effect_emitter_view bad=v;bad.serial++;CHECK(!gh_effect_knockdown_emitter_is_bound(&bad));
  bad=v;bad.record.bytes+=0x2f0;CHECK(!gh_effect_knockdown_emitter_is_bound(&bad));
  bad=v;bad.part++;CHECK(!gh_effect_knockdown_emitter_is_bound(&bad));
  bad=v;bad.creator_identity++;CHECK(!gh_effect_knockdown_emitter_is_bound(&bad));
  bad=v;bad.selector=NULL;CHECK(!gh_effect_knockdown_emitter_is_bound(&bad));
 }
 memcpy(p+0x3a8,&(float){1},4);memcpy(p+0x444,&(float){1},4);p[0x2f6]=1;
 int ended=0;CHECK(!gh_actor_motion_step_00157c18(motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
  motion->sequence_time==0&&(word(p+0x3ac)&0xffffu)==5&&word(p+0x430)==0x3f999995u);
 gh_effects_frame_globals globals={0};gh_game_scene_aux profile={0};gh_game_effects_frame frame={0};uint32_t clock=0;
 CHECK(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size)&&!gh_effect_create_bind_trail_pools(provider,entry->b.pools));
 gh_effects_frame_bindings update={.storage=b.storage,.work=b.work,.init=init,.current_player=&player.view,
  .globals=&globals,.profile=&profile,.clock=boss_stun_clock,.clock_context=&clock,.atan_coeff=enemy->b.atan_coeff,
  .policy=GH_STATIC_BINARY32_REFERENCE};
 const uint32_t baseline=entry->b.pools->arenas[2].live_allocations;entry->resource.source.generation++;
 CHECK(gh_game_effects_frame_update_0030f228(&frame,&update)==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x2b61b0);
 uint8_t paused[0x260];memcpy(paused,emit,sizeof(paused));const gh_game_mt stopped=init->random;
 CHECK(gh_game_effects_frame_update_0030f228(&frame,&update)==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x2b61b0&&
  !memcmp(paused,emit,sizeof(paused))&&!memcmp(&stopped,&init->random,sizeof(stopped)));
 entry->resource=resource;
 gh_effect_status ground=GH_EFFECT_OK;
 for(unsigned delay=0;delay<32&&!ground;delay++)
  ground=gh_game_effects_frame_update_0030f228(&frame,&update);
 if(ground!=GH_EFFECT_UNSUPPORTED||frame.frontier!=0x131e10||!frame.esp_call.allocated||frame.esp_call.stage!=14)
  fprintf(stderr,"MD2 ground status %u frontier %x frame %u esp %u alloc %u stage %u\n",ground,frame.frontier,frame.stage,frame.esp_stage,frame.esp_call.allocated,frame.esp_call.stage);
 CHECK(ground==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x131e10&&frame.esp_call.allocated&&frame.esp_call.stage==14);
 uint8_t *retained=malloc(0x100180);CHECK(retained);memcpy(retained,esp,0x100180);const gh_game_mt ray_pause=init->random;
 CHECK(gh_game_effects_frame_update_0030f228(&frame,&update)==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x131e10&&
  !memcmp(retained,esp,0x100180)&&!memcmp(&ray_pause,&init->random,sizeof(ray_pause)));
 update.actors=enemy->b.actors;CHECK(update.actors);
 unsigned seen=0,last=0;uint32_t serials[1024]={0};
 for(unsigned age=0;age<512;age++){
  const gh_effect_status status=gh_game_effects_frame_update_0030f228(&frame,&update);
  if(status)fprintf(stderr,"MD2 recoil effect age%u status%u pc%08X stage%u/%u\n",age,status,frame.frontier,frame.stage,frame.esp_stage);
  CHECK(!status&&!frame.stage);
  for(unsigned i=0;i<1024;i++){
   gh_effect_esp_view v;if(gh_effect_create_esp_at(provider,i,&v))continue;
   CHECK(v.initialized&&gh_effect_knockdown_esp_is_bound(provider,&v)&&v.emitter_serial&&v.record.size==0x2f0);
   if(serials[i]!=v.serial){serials[i]=v.serial;seen|=v.type==0x1a?1u:v.type==9?2u:0;}
  }
  unsigned active=0;for(unsigned off=0;off<32;off+=4)active|=word(emit+0x26000+off);
  for(unsigned off=0;off<128;off+=4)active|=word(esp+0x100000+off);
  if(!active){last=age+1;break;}
  if(age==12){
   gh_actor_motion_call release={0};
   CHECK(!gh_actor_motion_call_open_release_002a84a8(&release,motion,r103_md2_release,provider)&&
    !gh_actor_motion_call_release_step_002a84a8(&release)&&release.complete&&
    (word(p+0x570)&0xffffu)==0xffffu&&word(p+0x574)==2);
  }
  /* A published effect owns its birth across a later reaction ledger. */
  if(!age){memcpy(p+0x2f4,&(uint32_t){0x10701},4);memcpy(p+0x17b4,&(uint32_t){12},4);}
 }
 if(seen!=3||!last||entry->b.pools->arenas[2].live_allocations!=baseline)
  fprintf(stderr,"MD2 lifetime seen %u last %u alloc %u/%u masks %x/%x\n",seen,last,(unsigned)entry->b.pools->arenas[2].live_allocations,(unsigned)baseline,word(emit+0x26000),word(esp+0x100000));
 CHECK(seen==3&&last&&entry->b.pools->arenas[2].live_allocations==baseline);
 gh_effect_create_forget_on_owner_destroy(provider);free(provider);free(esp);free(emit);free(retained);
 memcpy(p,saved,size);*motion=original;*live.model=model;entry->resource=resource;init->random=random;
 for(unsigned i=0;i<model.part_count;i++)memcpy(model.parts[i].bytes,parts+i*0x220u,0x220);
 free(parts);free(saved);
 puts("PASS R103 real EMS stamp5 exhausted ledger HP0/saved4/power5,recoil9F8 C1,CORE58:04/08,20 birth/slot guards,owner+ground-ray retries, mutable reaction, 2A84A8 release and ESP lifetime");return 0;
}
