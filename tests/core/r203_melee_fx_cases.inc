 {
  const uint16_t original_heat=(uint16_t)(b->entry.save.bytes[0x1c]|b->entry.save.bytes[0x1d]<<8);unsigned melee_types=0;
  for(unsigned hot=0;hot<2;hot++){
   const unsigned heat=hot?4000:1000,member=7+hot;b->entry.save.bytes[0x1c]=(uint8_t)heat;b->entry.save.bytes[0x1d]=(uint8_t)(heat>>8);
   put(p+0x2f4,0x1500);p[0x17c3]=(uint8_t)hot;const gh_game_mt pending=init->random;
   gh_enemy202_move move={0};C(!gh_enemy202_move_bind_navigation(&move,&nav)&&!gh_enemy202_move_bind_scene_jump(&move,&areas,room)&&!gh_enemy202_move_bind_opacity(&move,&opacity));
   gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,a,&player.view,elf,elf_size);
   if(status!=GH_ACTOR_MOTION_UNSUPPORTED||move.frontier!=0x306528)fprintf(stderr,"R203 melee member%u noimpact status%d pc%X row%X stage%u\n",member,status,move.frontier,move.reaction_resource_offset,move.stage);
   C(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x306528&&!move.original_returned&&move.reaction_resource_offset==0x1e08&&p[0x3ae]==1&&p[0x3b0]==0x63&&p[0x3b1]==member&&!memcmp(&pending,&init->random,sizeof(pending)));
   uint8_t*snapshot=malloc(boss->view.size);C(snapshot);memcpy(snapshot,p,boss->view.size);
   C(gh_enemy202_move_00208be0(&move,a,&player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x306528&&!memcmp(snapshot,p,boss->view.size)&&!memcmp(&pending,&init->random,sizeof(pending)));free(snapshot);
   C(!gh_enemy202_move_bind_impact(&move,&impact));status=gh_enemy202_move_00208be0(&move,a,&player.view,elf,elf_size);
   if(status)fprintf(stderr,"R203 melee member%u resume status%d pc%X\n",member,status,move.frontier);
   C(!status&&move.original_returned&&move.death_effect_create.complete&&move.death_effect_create.request.bank==0x63&&move.death_effect_create.request.index==member&&move.death_effect_create.count==13);
   gh_game_mt expected=pending;for(unsigned row=0;row<13;row++)if(!move.death_effect_create.est.bytes[16+row*0x2f0+0x28e]){uint32_t raw=0;C(!gh_game_mt_next_0030f348(&expected,&raw));}C(!memcmp(&expected,&init->random,sizeof(expected)));
   unsigned count=0;for(unsigned i=0;i<256;i++){gh_effect_emitter_view v={0};if(!gh_effect_create_emitter_at(effects,i,&v)&&v.actor==&boss->view){C(gh_effect_em00_attack_emitter_is_bound(&v)&&word(v.payload+0x18c)==(member<<16|0x63));count++;}}C(count==13);
   if(!hot)r203_square_cases(a,&player.view);
   r203_attack_probe_initializers(&update,model,&melee_types);verify_r203_esp02_melee_samples(&update,model,member);put(p+0x2f4,0);r203_attack_stop_cold(&update,&boss->view);
  }
  /* These two authored siblings have no particle record in either C1.
   * Their combat/timing tests remain owned by the separate melee fixture. */
  for(unsigned row=0;row<2;row++)for(unsigned hot=0;hot<2;hot++){
   const size_t slot=(row?0x1dfc:0x1db4)+4+hot*4,seq=word(m->b.resource+slot);
   C(seq<=m->b.resource_bytes&&m->b.resource_bytes-seq>=0x20&&!memcmp(m->b.resource+seq,"SEQ\0",4)&&!(word(m->b.resource+seq+0x14)>>16));
  }
  b->entry.save.bytes[0x1c]=(uint8_t)original_heat;b->entry.save.bytes[0x1d]=(uint8_t)(original_heat>>8);
  C((melee_types&((1u<<0)|(1u<<2)|(1u<<7)|(1u<<9)|(1u<<0x12)|(1u<<0x1a)))==((1u<<0)|(1u<<2)|(1u<<7)|(1u<<9)|(1u<<0x12)|(1u<<0x1a)));
  puts("PASS R203 melee1E08 normal/Heat63:7/8 true13emitters/missingimpact306528 retry-resume/shared00+02+07+09+12+1A Init/nativeStopDrain;1DB4/1DFC actualemptySEQ");
 }
