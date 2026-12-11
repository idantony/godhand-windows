/* Same real MD2 front C1, through the original post-pose2DCD50 caller. */
static int check_registered_md2_stun_offer(gh_enemy_actor *enemy,gh_game_title_player *player,
 const gh_effect_create_bindings *effects,const uint8_t *elf,size_t elf_size)
{
 gh_enemy_entry *entry=&enemy->entry;gh_game_init_state *init=entry->b.init;gh_actor_model *model=&entry->initialize.model.model;
 uint8_t *a=entry->object.view.bytes,*p=player->view.bytes;
 uint8_t actor[GH_EM202_BYTES],saved_player[GH_TITLE_PLAYER_BYTES],manager[sizeof(init->enemies)];
 memcpy(actor,a,sizeof(actor));memcpy(saved_player,p,sizeof(saved_player));memcpy(manager,init->enemies,sizeof(manager));
 const gh_game_mt random=init->random;const gh_actor_motion original_motion=enemy->motion.motion;
 const gh_actor_model original_model=*model;const gh_object_view resource=entry->resource;
 const gh_enemy_actor_bindings original_bindings=enemy->b;
 uint8_t *parts=malloc(model->part_count*0x220u);CHECK(parts);
 for(unsigned i=0;i<model->part_count;++i)memcpy(parts+i*0x220u,model->parts[i].bytes,0x220);
 gh_actor_motion *motion=&enemy->motion.motion;
 memcpy(a+0x2f4,&(uint32_t){0x101},4);a[0x17c3]=0;
 motion->b.effect=release_stamp19_effect;motion->b.context=(void*)effects;
 gh_actor_motion_call bind={0};CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,motion,&motion->b,
  word(resource.bytes+0x9d0),word(resource.bytes+0x9d4),0,2,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 const gh_actor_motion selected=*motion;
 for(unsigned test=0;test<18;++test){
  memcpy(a,actor,sizeof(actor));memcpy(p,saved_player,sizeof(saved_player));memcpy(init->enemies,manager,sizeof(manager));
  *model=original_model;*motion=selected;entry->resource=resource;enemy->b=original_bindings;
  memcpy(a+0x2f4,&(uint32_t){0x00010101},4);a[0x17c3]=0;a[0x620]=(uint8_t)(test==2||test==3);
  memcpy(a+0x16d0,&(uint32_t){0x04200182},4);memcpy(a+0x16d4,&(uint32_t){0x08000000},4);
  memcpy(a+0x17cc,&(float){150},4);memset(a+0x3ac,0,2);memset(a+0x16c4,0,4);
  init->enemies[0x53c]=0;memset(init->enemies+0x514,0,4);
  memcpy(p+0x54a,&(uint16_t){30},2);memset(p+0x15f4,0,4);memset(p+0x104,0,4);
  float target[3];memcpy(target,entry->object.view.alias_f0,12);
  const float distance=test==0?2.f:test==1?2.01f:test==2?3.f:test==3?3.01f:1.f;
  float from[3]={target[0],target[1],target[2]-distance};
  if(test==4)from[1]+=.5f;if(test==5)from[1]+=.501f;
  memcpy(player->view.alias_f0,from,12);
  if(test==6)memcpy(p+0x104,&(float){.8f},4);
  if(test==7)init->enemies[0x53c]=1;if(test==8)memset(p+0x54a,0,2);
  if(test==9)memcpy(p+0x15f4,&(uint32_t){0x400000},4);
  if(test==10)memcpy(init->enemies+0x514,&(uint32_t){1},4);
  if(test==12)enemy->b.actors=NULL;if(test==13)model->native_identity=NULL;
  if(test==14)entry->resource.source.generation++;
  if(test==15){memcpy(a+0x16d0,&(uint32_t){0x04240182},4);memset(a+0x17cc,0,4);}
  gh_game_action_buttons buttons={0};gh_game_action_buttons_reset_001f72c0(&buttons);
  if(test==16)buttons.heads[10]=(gh_action_link){GH_ACTION_LINK_UNKNOWN,99};
  if(test==17)for(unsigned i=0;i<8;++i)buttons.entries[i].flags=1;
  gh_enemy202_move move={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x24da80,
   .state1_phase=18,.substate67_stage=32,.player_aux_698_known=1,.grab_buttons=test==11?NULL:&buttons};
  const gh_game_mt before=init->random;
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  fprintf(stderr,"MD2 OFFER test%u status%u pc%X stage%u statephase%u hysteresis%u callback%X\n",test,status,move.frontier,
   move.stage,move.state1_phase,a[0x620],buttons.entries[0].callback_id10);
  const int offer=test==0||test==2||test==4||test==15;
  const int refusal=(test>=11&&test<=14)||test==16;
  if(offer)CHECK(!status&&move.original_returned&&a[0x620]==1&&buttons.entries[0].callback_id10==0x2dd480&&
   buttons.entries[0].callback_argument==a&&buttons.entries[0].priority==10&&buttons.entries[0].life==0x10);
  else if(refusal)CHECK(status&&buttons.entries[0].callback_id10==0);
  else CHECK(!status&&move.original_returned&&buttons.entries[0].callback_id10==0);
  if(test==16||test==17)CHECK(a[0x620]==1); /* Original publishes before pool insertion. */
  CHECK(!memcmp(&before,&init->random,sizeof(before)));
  if(!status){const gh_game_action_buttons held=buttons;CHECK(!gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&
   !memcmp(&held,&buttons,sizeof(held))&&!memcmp(&before,&init->random,sizeof(before)));}
 }
 entry->resource=resource;*model=original_model;*motion=selected;enemy->b=original_bindings;
 gh_actor_motion_call release={0};CHECK(!gh_actor_motion_call_open_release_002a84a8(&release,motion,release_stamp19_effect,(void*)effects)&&
  !gh_actor_motion_call_release_step_002a84a8(&release));
 memcpy(a,actor,sizeof(actor));memcpy(p,saved_player,sizeof(saved_player));memcpy(init->enemies,manager,sizeof(manager));
 *model=original_model;*motion=original_motion;init->random=random;
 for(unsigned i=0;i<model->part_count;++i)memcpy(model->parts[i].bytes,parts+i*0x220u,0x220);free(parts);
 puts("PASS registered MD2 original2DCD50: real9D0 C1/post-pose caller, radius2/3 and height.5 bounds, facing/manager/player gates, real action16 callback2DD480, source/owner/dependency refusals, full pool/ordered hysteresis and exact-once fullMT");return 0;
}
