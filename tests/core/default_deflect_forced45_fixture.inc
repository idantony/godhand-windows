/* Real registered EM03 model/entry from default_deflect_fixture. */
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
 else for(unsigned seed=1;;seed++){gh_game_mt_seed_0030f2b0(&start,seed);gh_game_mt probe=start;C(!gh_game_mt_next_0030f348(&probe,&draw));if(!(draw&3u))break;}
 gh_game_mt expected=start;C(!gh_game_mt_next_0030f348(&expected,&draw)&&!(draw&3u));
 gh_actor_model *model=&enemy->entry.initialize.model.model;
 const uint8_t *motion_resource=enemy->motion.motion.b.resource;
 const uint32_t resource_kind=enemy->entry.resource.kind;
 for(unsigned bad=0;bad<24;++bad){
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
  if(bad==2)p[0x17b9]=1;if(bad==3)word_at(p+0x760,0x40000000);
  if(bad==4)word_at(p+0x618,0x40880000);if(bad==5)word_at(p+0x16d4,0x08000080);
  if(bad==6)word_at(p+0x16d0,0x04000402);if(bad==7)word_at(p+0x16d4,0);
  if(bad==8)word_at(p+0x6ec,1);if(bad==9)enemy->timers.room_weapon_handle=1;
  if(bad==10)enemy->timers.room_weapon_stage=1;if(bad==11)p[0x2f6]=0;
  if(bad==12)p[0x2f7]=1;if(bad==13)model->native_identity=NULL;
  if(bad==14)enemy->entry.published=0;if(bad==15)enemy->entry.request.dependency_kind=0x200;
  if(bad==16)enemy->entry.b.save=(gh_core_save_view){0};
  if(bad==17||bad>=22){
   for(unsigned seed=1;;seed++){gh_game_mt_seed_0030f2b0(&init->random,seed);gh_game_mt next=init->random;uint32_t first,second;
    C(!gh_game_mt_next_0030f348(&next,&first)&&!gh_game_mt_next_0030f348(&next,&second));
    if((first&3u)&&(bad==17?(second&7u)!=0:(second&7u)==0))break;}
   float target[3];memcpy(target,enemy->entry.object.view.alias_f0,12);target[1]+=bad==23?.2f:0;target[2]+=1;
   memcpy(player->alias_f0,target,12);
  }
  if(bad==18)word_at(p+0x618,0x7fc00000);if(bad==19)word_at(p+0x760,0x7fc00000);
  if(bad==20)enemy->entry.resource.kind=0x203;if(bad==21)enemy->motion.motion.b.resource=motion_resource+4;
  const gh_game_mt before=init->random;const uint32_t state=read_word(p+0x2f4),lock=read_word(p+0x16dc);
  const uint16_t timer=(uint16_t)read_word(p+0x17ca);uint8_t pose[0x20];memcpy(pose,p+0x100,sizeof(pose));
  gh_enemy202_move call={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x23d7d0,.substate67_stage=107};
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&call,enemy,player,elf,elf_size);
  if(bad==17||bad>=22){
   gh_game_mt fallback=before;uint32_t first,second;C(!gh_game_mt_next_0030f348(&fallback,&first)&&
     !gh_game_mt_next_0030f348(&fallback,&second)&&(first&3u));
   const uint32_t selected=bad==22?0x4b00u:0x1500u;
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
  }else{
   if(status!=GH_ACTOR_MOTION_UNSUPPORTED||call.frontier!=0x26ea50)fprintf(stderr,"FORCED45 mismatch status%u pc%08X cursor%u MT%u->%u\n",status,call.frontier,call.substate67_stage,start.index,init->random.index);
   C(status==GH_ACTOR_MOTION_UNSUPPORTED&&call.frontier==0x26ea50&&call.substate67_stage==5&&call.substate67_phase==0x6f&&
     read_word(p+0x2f4)==0x4500&&(uint16_t)read_word(p+0x17ca)==30&&!read_word(p+0x16dc)&&
     read_word(p+0x16e0)==0xabcdef&&read_word(init->enemies+0x510)==91&&
     !memcmp(pose,p+0x100,sizeof(pose))&&!memcmp(&expected,&init->random,sizeof(expected)));
   for(unsigned retry=0;retry<2;++retry)C(gh_enemy202_move_00208be0(&call,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
     call.frontier==0x26ea50&&!memcmp(&expected,&init->random,sizeof(expected))&&read_word(p+0x2f4)==0x4500);
   /* Once committed, a paused tail must not replay timers or touch even a
    * caller-changed MT. This is a suffix test, not a new decision. */
   memcpy(p+0x17ca,&(uint16_t){29},2);word_at(p+0x16dc,99);gh_game_mt_seed_0030f2b0(&init->random,77);const gh_game_mt changed=init->random;
   C(gh_enemy202_move_00208be0(&call,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&call.frontier==0x26ea50&&
     (uint16_t)read_word(p+0x17ca)==29&&read_word(p+0x16dc)==99&&!memcmp(&changed,&init->random,sizeof(changed)));
   /* A pending forced service after the original draw retains that draw
    * across an unavailable input, then commits45 without another draw. */
   init->random=expected;word_at(p+0x2f4,0x00016f00);word_at(p+0x618,0x7fc00000);
   call=(gh_enemy202_move){.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x23d7d0,.substate67_stage=110,.substate67_phase=0x6f};
   C(gh_enemy202_move_00208be0(&call,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&call.frontier==0x268068&&
     !memcmp(&expected,&init->random,sizeof(expected))&&read_word(p+0x2f4)==0x00016f00);
   word_at(p+0x618,1068181368);
   C(gh_enemy202_move_00208be0(&call,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&call.frontier==0x26ea50&&
     read_word(p+0x2f4)==0x4500&&!memcmp(&expected,&init->random,sizeof(expected)));
   printf("FORCED45 real EM03 owner MT%u->%u draw%u, original timer/lock then45/0; early return, paused prefix/tail retry once%s\n",start.index,expected.index,draw,mt_path?" (captured full MT)":"");
  }
 }
 enemy->entry.request=original_request;model->native_identity=model;enemy->entry.published=1;
 enemy->entry.resource.kind=resource_kind;enemy->motion.motion.b.resource=motion_resource;
 enemy->timers.room_weapon_handle=0;enemy->timers.room_weapon_stage=0;
 enemy->entry.b.save=original_save;enemy->b.entry.save=original_actor_save;
 memcpy(player->alias_f0,saved_player_position,12);
 memcpy(p,saved,enemy->entry.object.view.size);init->random=original_random;word_at(init->enemies+0x510,original_manager);
 free(saved);free(elf);puts("PASS default deflect: forced45 plus original two-draw fallback15/grab4B/height rejection;20 unsupported profiles, exact prefix/state order and paused-tail retries");
}
