/* Exercise all grounded samples of an issued C1 through the real Take.
 * At 5E0/5E8 frame 13 the SEQ4 and SEQ8 intervals overlap. Only the
 * grounded counter draws &7, and its success branch restores saved HP. */
static int check_md1_ground_take(gh_enemy_actor *enemy,gh_title_player_view *player,unsigned row)
{
 gh_enemy_entry *entry=&enemy->entry;gh_game_init_state *init=entry->b.init;
 gh_actor_motion *m=&enemy->motion.motion,clip=*m;
 uint8_t *p=entry->object.view.bytes,saved[0x1944],heat[sizeof(init->heat)];
 memcpy(saved,p,sizeof(saved));memcpy(heat,init->heat,sizeof(heat));
 gh_game_mt initial=init->random,input[2];uint32_t draw;
 gh_game_mt_seed_0030f2b0(&input[0],0xd8a9523du);
 for(unsigned i=0;i<10*624+363;i++)CHECK(!gh_game_mt_next_0030f348(&input[0],&draw));
 input[1]=input[0];
 for(unsigned i=0;i<6;i++)CHECK(!gh_game_mt_next_0030f348(&input[1],&draw));
 uint16_t flags[128];const int rise=row==0x7a4;
 const unsigned frames=test_attack_intervals(entry->resource.bytes,entry->resource.file_extent,row,row+4,flags,128);
 CHECK(frames>43&&(rise||flags[13]==0x20c));
 unsigned count=0;
 for(unsigned t=0;t<frames;t++)if(flags[t]&8u){
  for(unsigned rank=1;rank<=5;rank+=rank==1?2:1)for(unsigned test=0;test<5;test++){
   const unsigned index=test==1;
   *m=clip;memcpy(p,saved,sizeof(saved));memcpy(init->heat,heat,sizeof(heat));init->random=input[index];
   if(rank==3)p[0x16d1]|=2;
   m->sequence_time=(float)t;memcpy(p+0x41c,&m->sequence_time,4);memcpy(p+0x430,&(float){t+1.0f},4);
   memcpy(p+0x3ac,flags+t,2);memset(p+0x54c,0,4);memset(p+0x17ca,0,2);p[0x17b0]=0;
   if(test==2)p[0x3ac]^=0x10;
   if(test==3)m->original_call.release_previous=0;
   if(test==4)p[0x17c3]^=1;
   uint32_t pc=0;gh_enemy202_hit_call hit={0};
   int rc=gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc);
   if(test>1){
    CHECK(rc&&!hit.phase&&death_half(p+0x54a)==38&&!memcmp(&init->random,input,sizeof(init->random)));
    continue;
   }
   gh_game_mt expected=input[index];
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&((draw&7u)==0)==index);
   int counter=index;
   if(rank>=3){
    CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    if(draw%3u==0)counter=1;
   }
   /* 20B798 leaves the fall in its current phase during the SEQ4 overlap. */
   const uint32_t miss=!rise&&(flags[t]&4u)?0x10701u:0x701u;
   if(rc||hit.phase!=5||word(p+0x2f4)!=(counter?0x1401u:miss))
     fprintf(stderr,"MD1 ground row%X frame%u test%u pc%X phase%u state%X hp%u mode%X idx%u\n",
        row,t,test,pc,hit.phase,word(p+0x2f4),death_half(p+0x54a),word(p+0x16d0),init->random.index);
   CHECK(!rc&&hit.phase==5&&hit.reacted==!counter&&word(p+0x2f4)==(counter?0x1401u:miss)&&
      word(p+0x17ac)==38&&word(p+0x17b4)==12&&death_half(p+0x54a)==(counter?38:26)&&
      !memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
   if(counter&&rank==3&&test==1&&t==(rise?3u:13u)){
    const unsigned side=p[0x17c3];
    CHECK(gh_enemy_em03_attached_rise_flip(enemy,player));
    --p[0x17ac];CHECK(!gh_enemy_em03_attached_rise_flip(enemy,player));++p[0x17ac];
    /* 2090C4 clears the air bit before the 259A88 dispatcher.
     * A native attachment represents +6EC and suppresses 2740D8's draw. */
    p[0x434]&=(uint8_t)~8u;p[0x16d1]&=(uint8_t)~0x10u;
    for(unsigned fail=3;;fail--){
     gh_enemy202_move move={.stage=8};
     if(fail==3)p[0x17c3]^=1;
     if(fail==2)m->original_call.release_previous=0;
     if(fail==1)p[0x17c8]=1;
     int result=gh_enemy202_move_00208be0(&move,enemy,player,entry->b.boot_elf,entry->b.boot_elf_bytes);
     if(fail){
      CHECK(result&&move.frontier==0x24c0f0&&!memcmp(&expected,&init->random,sizeof(expected)));
      p[0x17c3]=(uint8_t)side;m->original_call.release_previous=1;p[0x17c8]=0;
      continue;
     }
     if(move.frontier!=0x26ef60)fprintf(stderr,"MD1 flip row%X t%u pc%X side%u stage%u idx%u\n",
       row,t,move.frontier,side,move.substate67_stage,init->random.index);
     CHECK(result&&move.frontier==0x26ef60&&move.pending_ai_pc==0x259a88&&
        word(p+0x2f4)==0x11401&&p[0x17c3]==side&&m->original_call.flags==2*side&&
        m->motion.offset==word(entry->resource.bytes+0x618)&&m->sequence_offset==word(entry->resource.bytes+0x61c)&&
        m->original_call.release_previous&&m->blend_frames==3&&!memcmp(&expected,&init->random,sizeof(expected)));
     break;
    }
   }
   if(!counter){
    /* 208BE0 writes the reaction timer before the isolated stun call. */
    p[0x17b0]=15;
    CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc));
    hit.phase=9;
    CHECK(!gh_enemy202_impact_00271810(&hit,enemy,player,&pc)&&hit.phase==10);
    CHECK(death_half(p+0x17ca)==10&&p[0x17b0]==15);
    p[0x17ca]--;p[0x17b0]--;p[0x16d1]&=(uint8_t)~0x10u;
    if (miss == 0x10701u) {
      /* The entry-only knockdown must refuse a continuing fall. Move
      * advances the issued C1 without a second bind or random draw. */
      CHECK(!gh_enemy_attached_combo_knockdown(enemy, player));
      for (unsigned valid = 0; valid < 2; valid++) {
        m->original_call.release_previous = valid;
        gh_enemy202_move move = {.stage = 8};
        const gh_game_mt prior = init->random;
        CHECK(gh_enemy202_move_00208be0(&move, enemy, player, entry->b.boot_elf, entry->b.boot_elf_bytes) &&
              move.frontier == (valid ? 0x26ef60u : 0x24c0f0u) &&
              !memcmp(&prior, &init->random, sizeof(prior)));
        if (valid)
          CHECK(move.pending_ai_pc == 0x253de8 && word(p + 0x2f4) == miss &&
                m->motion.offset == word(entry->resource.bytes + row));
      }
    } else {
      CHECK(gh_enemy_attached_combo_knockdown(enemy, player));
      m->original_call.release_previous = 0;
      CHECK(!gh_enemy_attached_combo_knockdown(enemy, player));
    }
   }
   count++;
  }
 }
 *m=clip;memcpy(p,saved,sizeof(saved));memcpy(init->heat,heat,sizeof(heat));init->random=initial;
 printf("PASS MD1 ground %X side%u %u contacts, 20B528 bit8 first\n",row,p[0x17c3],count);
 return 0;
}
