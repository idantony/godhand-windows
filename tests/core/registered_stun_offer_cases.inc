/* Exercise the real post-pose caller with each registered model still bound.
 * Keep the prompt identity independent of the shared visibility checks. */
static int registered_stun_offer_cases(gh_enemy_actor *enemy,gh_game_title_player *player,
 const uint8_t *elf,size_t elf_size,int boss)
{
 gh_enemy_entry *entry=&enemy->entry;gh_game_init_state *init=entry->b.init;
 gh_actor_model *model=&entry->initialize.model.model;gh_actor_motion *motion=&enemy->motion.motion;
 const gh_actor_model original_model=*model;const gh_object_view resource=entry->resource;
 const gh_enemy_actor_bindings original_bindings=enemy->b;const gh_actor_motion selected=*motion;
 const size_t n=entry->object.view.size,player_size=player->view.size;
 uint8_t *a=entry->object.view.bytes,*p=player->view.bytes,*actor=malloc(n),*saved_player=malloc(player_size);
 uint8_t manager[sizeof(init->enemies)];
 CHECK(actor&&saved_player&&n>=0x17d0&&player_size>=0x15f8);
 memcpy(actor,a,n);memcpy(saved_player,p,player_size);memcpy(manager,init->enemies,sizeof(manager));
 for(unsigned test=0;test<20;++test){
  memcpy(a,actor,n);memcpy(p,saved_player,player_size);memcpy(init->enemies,manager,sizeof(manager));
  *model=original_model;*motion=selected;entry->resource=resource;enemy->b=original_bindings;
  memcpy(a+0x2f4,&(uint32_t){0x00010101},4);a[0x17c3]=0;a[0x620]=(uint8_t)(test==2||test==3);
  memcpy(a+0x16d0,&(uint32_t){0x04200182},4);memcpy(a+0x16d4,&(uint32_t){boss?0x08001000:0x08000000},4);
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
  if(test==18)memcpy(p+0x104,&(uint32_t){0x3f490fdb},4);
  if(test==19)memcpy(p+0x104,&(uint32_t){0x3f490fdc},4);
  memset(a+0x1680,0xce,12);
  gh_game_action_buttons buttons={0};gh_game_action_buttons_reset_001f72c0(&buttons);
  if(test==16)buttons.heads[10]=(gh_action_link){GH_ACTION_LINK_UNKNOWN,99};
  if(test==17)for(unsigned i=0;i<8;++i)buttons.entries[i].flags=1;
  gh_enemy202_move move={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x24da80,
   .state1_phase=18,.substate67_stage=32,.player_aux_698_known=1,.grab_buttons=test==11?NULL:&buttons};
  const gh_game_mt before=init->random;
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  const int offer=test==0||test==2||test==4||test==18||(!boss&&test==15);
  const int refusal=(test>=11&&test<=14)||test==16||(boss&&test==15);
  if((!status&&refusal)||(status&&!refusal)||(offer&&!buttons.entries[0].callback_id10))
   fprintf(stderr,"STUN OFFER boss%d test%u status%u pc%X stage%u callback%X\n",boss,test,status,move.frontier,
           move.stage,buttons.entries[0].callback_id10);
  if(!status&&(test<7||test>=17))CHECK(!memcmp(a+0x1680,target,12));
  if(offer)CHECK(!status&&move.original_returned&&a[0x620]==1&&buttons.entries[0].callback_id10==(boss?0x2dd270u:0x2dd480u)&&
   buttons.entries[0].callback_argument==a&&buttons.entries[0].priority==10&&buttons.entries[0].life==(boss?0x12:0x10));
  else if(refusal)CHECK(status&&buttons.entries[0].callback_id10==0);
  else CHECK(!status&&move.original_returned&&buttons.entries[0].callback_id10==0);
  if(test==16||test==17)CHECK(a[0x620]==1); /* Original publishes before pool insertion. */
  CHECK(!memcmp(&before,&init->random,sizeof(before)));
  if(!status){const gh_game_action_buttons held=buttons;CHECK(!gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&
   !memcmp(&held,&buttons,sizeof(held))&&!memcmp(&before,&init->random,sizeof(before)));}
 }
 memcpy(a,actor,n);memcpy(p,saved_player,player_size);memcpy(init->enemies,manager,sizeof(manager));
 *model=original_model;*motion=selected;entry->resource=resource;enemy->b=original_bindings;
 free(actor);free(saved_player);
 printf("PASS 2DCD50 dep%X callback%X, radius2/3 height0.5 and angle boundary, manager gates, source retry and pool checks\n",
    word(a+0x564),boss?0x2dd270:0x2dd480);
 return 0;
}
