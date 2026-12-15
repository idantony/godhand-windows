/* Real registered EM03 model/entry: matched268068 default returns0. */
static void check_default_deflect_forced45(gh_disc *disc,gh_enemy_actor *enemy,
 gh_title_player_view *player,const char *mt_path)
{
 size_t elf_size=(size_t)gh_disc_boot_elf_size(disc);uint8_t *elf=malloc(elf_size);C(elf&&elf_size&&!gh_disc_read_boot_elf(disc,0,elf,elf_size));
 uint8_t *p=enemy->entry.object.view.bytes,*saved=malloc(enemy->entry.object.view.size);C(saved);
 memcpy(saved,p,enemy->entry.object.view.size);
 gh_game_init_state *init=enemy->entry.b.init;const gh_game_mt original_random=init->random;
 const gh_enemy_request original_request=enemy->entry.request;
 float saved_player_position[3];memcpy(saved_player_position,player->alias_f0,12);
 const gh_core_save_view original_save=enemy->entry.b.save,original_actor_save=enemy->b.entry.save;
 const uint32_t original_manager=read_word(init->enemies+0x510);
 uint8_t save[GH_CORE_SAVE_BYTES]={0};memcpy(save+0x1c,&(uint16_t){54},2);
 enemy->entry.b.save=enemy->b.entry.save=(gh_core_save_view){save,sizeof(save)};
 gh_game_mt start;uint32_t draw;
 if(mt_path){FILE *f=fopen(mt_path,"rb");C(f&&fread(&start,1,sizeof(start),f)==sizeof(start)&&fgetc(f)==EOF);fclose(f);}
 else for(unsigned seed=1;;seed++){gh_game_mt_seed_0030f2b0(&start,seed);gh_game_mt probe=start;uint32_t second;C(!gh_game_mt_next_0030f348(&probe,&draw)&&!gh_game_mt_next_0030f348(&probe,&second));if(!(draw&3u)&&(second&7u))break;}

 gh_actor_model *model=&enemy->entry.initialize.model.model;
 const uint8_t *motion_resource=enemy->motion.motion.b.resource;
 const uint32_t resource_kind=enemy->entry.resource.kind;
 for(unsigned bad=0;bad<32;++bad){
  memcpy(p,saved,enemy->entry.object.view.size);enemy->entry.request=original_request;
  memcpy(player->alias_f0,saved_player_position,12);
  model->native_identity=model;enemy->entry.published=1;enemy->entry.resource.kind=resource_kind;
  enemy->motion.motion.b.resource=motion_resource;enemy->timers.room_weapon_handle=0;enemy->timers.room_weapon_stage=0;
  enemy->entry.b.save=enemy->b.entry.save=(gh_core_save_view){save,sizeof(save)};memcpy(save+0x1c,&(uint16_t){54},2);
  word_at(p+0x548,0x00320032);word_at(p+0x2f4,0x00016f00);word_at(p+0x16d0,0x04200402);word_at(p+0x16d4,0x08000000);
  p[0x17b9]=0;word_at(p+0x6ec,0);word_at(p+0x618,1068181368);word_at(p+0x760,1030104088);
  memcpy(p+0x17ca,&(uint16_t){0x1234},2);word_at(p+0x16dc,77);word_at(p+0x1704,0x7fc00000);
  word_at(p+0x16e0,0xabcdef);word_at(init->enemies+0x510,91);init->random=start;
  if(bad==1)memcpy(save+0x1c,&(uint16_t){32767},2);
  if(bad==2)p[0x17b9]=2;if(bad==3)word_at(p+0x760,0x40000000);
  if(bad==4)word_at(p+0x618,0xbf800000);if(bad==5)word_at(p+0x16d4,0x08000080);
  if(bad==6)word_at(p+0x16d0,0x04000402);if(bad==7)word_at(p+0x16d4,0);
  if(bad==8)word_at(p+0x6ec,1);if(bad==9)enemy->timers.room_weapon_handle=1;
  if(bad==10)enemy->timers.room_weapon_stage=1;if(bad==11)p[0x2f6]=0;
  if(bad==12)p[0x2f7]=1;if(bad==13)model->native_identity=NULL;
  if(bad==14)enemy->entry.published=0;if(bad==15)enemy->entry.request.dependency_kind=0x200;
  if(bad==16)enemy->entry.b.save=(gh_core_save_view){0};
  if(bad==17||bad==22||bad==23){
   for(unsigned seed=1;;seed++){gh_game_mt_seed_0030f2b0(&init->random,seed);gh_game_mt next=init->random;uint32_t first,second;
    C(!gh_game_mt_next_0030f348(&next,&first)&&!gh_game_mt_next_0030f348(&next,&second));
    if((first&3u)&&(bad==17?(second&7u)!=0:(second&7u)==0))break;}
   float target[3];memcpy(target,enemy->entry.object.view.alias_f0,12);target[1]+=bad==23?.2f:0;target[2]+=1;
   memcpy(player->alias_f0,target,12);
  }
  if(bad==18)word_at(p+0x618,0x7fc00000);if(bad==19)word_at(p+0x760,0x7fc00000);
  if(bad==20)enemy->entry.resource.kind=0x203;if(bad==21)enemy->motion.motion.b.resource=motion_resource+4;
  if(bad==24){
   /* Captured17231 field tuple; MT is an independent same-branch component
    * sample, never installed into the actual replay. */
   p[0x17b9]=1;word_at(p+0x618,1084167673);word_at(p+0x760,1025398715);
   word_at(p+0x16d0,0x24200402);word_at(p+0x16d4,0x08000000);
  }
  if(bad>=25){
   /* Level 2. Exercise both 23DD00 and 23E610 and both height results,
    * plus the early 0A return, with actual shared MT stream values. */
   memcpy(save+0x1c,&(uint16_t){1000},2);
   float target[3];memcpy(target,enemy->entry.object.view.alias_f0,12);
   if(bad==30||bad==31)target[1]+=.2f;
   target[2]+=1;memcpy(player->alias_f0,target,12);
   for(unsigned seed=1;;++seed){
    C(seed<10000);gh_game_mt_seed_0030f2b0(&init->random,seed);gh_game_mt q=init->random;
    uint32_t d[4];for(unsigned i=0;i<4;i++)C(!gh_game_mt_next_0030f348(&q,d+i));
    if(bad==25){if(!(d[0]&3u)&&!(d[1]%6u))break;continue;}
    if(d[1]%6u&&(!(d[2]&3u))==(bad==26||bad==28||bad==30)&&
       (!(d[3]&7u))==(bad>=28))break;
   }
  }
  const gh_game_mt before=init->random;const uint32_t state=read_word(p+0x2f4),lock=read_word(p+0x16dc);
  const uint16_t timer=(uint16_t)read_word(p+0x17ca);uint8_t pose[0x20];memcpy(pose,p+0x100,sizeof(pose));
  gh_enemy202_move call={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x23d7d0,.substate67_stage=107};
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&call,enemy,player,elf,elf_size);
  if(!bad||bad==17||bad>=22){
   gh_game_mt fallback=before;uint32_t first,second;C(!gh_game_mt_next_0030f348(&fallback,&first)&&
     !gh_game_mt_next_0030f348(&fallback,&second)&&(bad>=25||((!bad||bad==24)?!(first&3u):(first&3u))));
   if(bad>25)C(!gh_game_mt_next_0030f348(&fallback,&draw)&&!gh_game_mt_next_0030f348(&fallback,&draw));
   const uint32_t selected=bad==25?0x01000a00u:(bad==26||bad==30)?0x1600u:
    (bad==22||bad==28||bad==29)?0x4b00u:0x1500u;
   C(status==GH_ACTOR_MOTION_UNSUPPORTED&&call.frontier==0x26ea50&&call.substate67_stage==5&&call.substate67_phase==0x6f&&
     read_word(p+0x2f4)==selected&&(uint16_t)read_word(p+0x17ca)==30&&!read_word(p+0x16dc)&&
     !memcmp(&fallback,&init->random,sizeof(fallback)));
   uint8_t after_pose[0x20];memcpy(after_pose,p+0x100,sizeof(after_pose));
   for(unsigned retry=0;retry<2;++retry)C(gh_enemy202_move_00208be0(&call,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
     call.frontier==0x26ea50&&!memcmp(&fallback,&init->random,sizeof(fallback))&&read_word(p+0x2f4)==selected&&
     !memcmp(after_pose,p+0x100,sizeof(after_pose)));
  }else if(bad){
   for(unsigned retry=0;retry<2;++retry){
    C(status!=GH_ACTOR_MOTION_OK&&!memcmp(&before,&init->random,sizeof(before))&&read_word(p+0x2f4)==state&&
      (uint16_t)read_word(p+0x17ca)==timer&&read_word(p+0x16dc)==lock);
    status=gh_enemy202_move_00208be0(&call,enemy,player,elf,elf_size);
   }

  }
 }
 enemy->entry.request=original_request;model->native_identity=model;enemy->entry.published=1;
 enemy->entry.resource.kind=resource_kind;enemy->motion.motion.b.resource=motion_resource;
 enemy->timers.room_weapon_handle=0;enemy->timers.room_weapon_stage=0;
 enemy->entry.b.save=original_save;enemy->b.entry.save=original_actor_save;
 memcpy(player->alias_f0,saved_player_position,12);
 memcpy(p,saved,enemy->entry.object.view.size);init->random=original_random;word_at(init->enemies+0x510,original_manager);
 free(saved);free(elf);puts("PASS default200/203 deflect:268068 returns0 forfront selectors0/1, original first0/non0 then fallback15/grab4B/height rejection, actual17231 fields atdistance>4, guarded profiles and two-draw paused-tail retries");
}
