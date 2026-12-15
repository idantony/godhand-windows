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
