/* R100 Retry. The real skill 29 ledger remains live while 20D398
 * selects 7000 during the 2E8 recoil. Carry it into 23E784 and 23ECAC. */
static int check_retry_wave_counter(gh_enemy_actor *enemy,gh_game_title_player *player,
 const uint8_t *elf,size_t elf_size,const gh_object_opacity_environment *opacity,const gh_scene_nearcheck *navigation)
{
 gh_enemy_entry *entry=&enemy->entry;gh_game_init_state *init=entry->b.init;
 gh_actor_model *model=&entry->initialize.model.model;gh_actor_motion *m=&enemy->motion.motion;
 const gh_actor_motion before=*m;const gh_game_mt random=init->random;
 uint8_t *e=entry->object.view.bytes,*p=player->view.bytes;
 uint8_t *parts=malloc(model->part_count*0x220),*raw=malloc(entry->object.view.size),*pl=malloc(player->view.size);
 CHECK(parts&&raw&&pl&&entry->request.entry_number==20&&entry->b.work->room==0x100);
 for(unsigned j=0;j<model->part_count;++j)memcpy(parts+j*0x220,model->parts[j].bytes,0x220);
 memcpy(raw,e,entry->object.view.size);memcpy(pl,p,player->view.size);
 uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));init->heat[0x10]=0;
 uint8_t *score=entry->b.save.bytes+0x1c;const uint16_t points=death_half(score);
 memcpy(score,&(uint16_t){1000},2);
 memcpy(p+0x2f4,&(uint32_t){0x10b00},4);memcpy(p+0x5e8,&(uint32_t){29},4);
 memcpy(p+0x15f4,&(uint32_t){0x520},4);memset(p+0x5fc,0,4);
 memcpy(e+0x2f4,&(uint32_t){0x101},4);e[0x17c3]=0;
 memcpy(e+0x548,&(uint32_t){(62u<<16)|74},4);memset(e+0x54c,0,4);
 memcpy(e+0x16d0,&(uint32_t){0x04200002},4);memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
 memset(e+0x17cc,0,4);memset(e+0x1740,0,4);memset(e+0x1734,0,4);memset(e+0x16e8,0,8);
 memcpy(e+0x760,&(float){1},4);memcpy(e+0x5a8,&(float){1},4);
 memcpy(e+0x17ac,&(uint32_t){74},4);memcpy(e+0x17b4,&(uint32_t){12},4);
 memset(e+0x17b9,1,5);memset(e+0x17ca,0,2);memset(e+0x17bf,0,1);
 e[0x17c1]=0;memset(e+0x770,0,4);
 const uint8_t *r=entry->resource.bytes;
 gh_actor_motion_call bind={0};uint32_t pc=0,draw;int ended=0;
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r+0x2e8),word(r+0x2ec),0,2,0,1)&&
   !gh_actor_motion_call_step_002a8578(&bind));
 e[0x2f6]=1;memcpy(e+0x430,&(float){2},4);
 CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
   !ended&&m->sequence_time==2&&word(e+0x430)==0x40400000&&!death_half(e+0x3ac));
 gh_game_mt expected;gh_game_mt_seed_0030f2b0(&expected,0xd8a9523du);
 for(unsigned i=0;i<80*624+563;++i)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
 init->random=expected;
 gh_enemy202_move move={.stage=10,.pending_ai_pc=0x20fa64};
 CHECK(!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy202_move_bind_navigation(&move,navigation));
 const gh_actor_motion_status hit=gh_enemy202_hit_0020a178(&move.damage,enemy,&player->view,2,&pc);
 if(hit||word(e+0x2f4)!=0x7000)fprintf(stderr,"retry hit pc%X state%X phase%u hp%u\n",pc,word(e+0x2f4),move.damage.phase,death_half(e+0x54a));
 CHECK(!hit&&move.damage.effect==0x12&&!move.damage.reacted&&move.damage.phase==5&&
   word(e+0x2f4)==0x7000&&word(e+0x17ac)==62&&death_half(e+0x54a)==62&&
   !gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw)&&
   !memcmp(&expected,&init->random,sizeof(expected)));
 for(unsigned i=0;i<6;i++){
  gh_enemy202_move attempt=move;
  if(i==0)m->original_call.release_previous=0;
  if(i==1)m->original_call.candidate_offset++;
  if(i==2)attempt.damage.reacted=1;
  if(i==3)e[0x17ac]++;
  if(i==4)e[0x640]++;
  if(i==5)enemy->timers.room_weapon_handle=7;
  CHECK(gh_enemy202_move_00208be0(&attempt,enemy,&player->view,elf,elf_size)&&attempt.frontier==0x23e6b0&&
    !attempt.substate67_stage&&!memcmp(&expected,&init->random,sizeof(expected)));
  m->original_call.release_previous=1;m->original_call.candidate_offset=m->sequence_offset;
  e[0x17ac]=62;e[0x640]=20;enemy->timers.room_weapon_handle=0;
 }
 const gh_actor_motion_status result=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
 if(result)fprintf(stderr,"retry counter pc%X stage%u state%X clock%g\n",move.frontier,move.substate67_stage,word(e+0x2f4),m->sequence_time);
 CHECK(!result&&move.original_returned&&word(e+0x2f4)==0x17000&&word(e+0x5f0)==9&&
   m->original_call.complete&&m->original_call.release_previous&&m->sequence_time==2&&
   m->motion.offset==word(r+0x3ac)&&m->sequence_offset==word(r+0x3b0)&&
   !gh_game_mt_next_0030f348(&expected,&draw)&&!memcmp(&expected,&init->random,sizeof(expected)));
 memcpy(score,&points,2);init->random=random;memcpy(init->heat,heat,sizeof(heat));
 memcpy(e,raw,entry->object.view.size);memcpy(p,pl,player->view.size);*m=before;
 for(unsigned j=0;j<model->part_count;++j)memcpy(model->parts[j].bytes,parts+j*0x220,0x220);
 free(parts);free(raw);free(pl);
 puts("PASS R100 Retry registered stamp20 Give12 to 20D398 and 23E784, 2E8 -> 3AC, owner and draw parity");
 return 0;
}
