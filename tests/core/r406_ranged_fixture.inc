/* Same registered actor selected by the real idle->walk->23 route. */
if(room_id==0x406){
 /* Additional cases control only native rank/heat/MT inputs on this real EMS actor. */
 if(r406_ranged_case){
  p[0x186b]=r406_ranged_case==4?4:1;
  uint16_t heat=r406_ranged_case==5?0:32767;memcpy(save_data+0x1c,&heat,2);
  const unsigned want=r406_ranged_case==1||r406_ranged_case==5?6:r406_ranged_case==3?9:7;
  unsigned seed=0;
  for(;;seed++){
   gh_game_mt probe;gh_game_mt_seed_0030f2b0(&probe,seed);uint32_t d=0;unsigned v=6;
   if(p[0x186b]!=4){C(!gh_game_mt_next_0030f348(&probe,&d));if(d&1u)v=9;}
   if(v!=9){C(!gh_game_mt_next_0030f348(&probe,&d));if(!(d&1u)&&heat)v=7;}
   if(v==want)break;C(seed<100);
  }
  gh_game_mt_seed_0030f2b0(&init->random,seed);
 }
 gh_game_mt expected=init->random;uint32_t d=0;unsigned v=6,draws=0;
 if(p[0x186b]!=4){C(!gh_game_mt_next_0030f348(&expected,&d));draws++;if(d&1u)v=9;}
 if(v!=9){C(!gh_game_mt_next_0030f348(&expected,&d));draws++;if(!(d&1u)&&r406_ranged_case&&r406_ranged_case!=5)v=7;}
 gh_enemy202_move attack={0};C(!gh_enemy202_move_bind_navigation(&attack,&nav)&&!gh_enemy202_move_bind_scene_jump(&attack,&at,&bundle)&&!gh_enemy202_move_bind_opacity(&attack,&opacity)&&!gh_enemy202_move_bind_room_state(&attack,&room)&&!gh_enemy204_move_bind_springs(&attack,&cloth,&pivot)&&!gh_enemy202_move_bind_player_aux_698(&attack,NULL));
 late_put((uint8_t*)&work+0x210,601);
 gh_actor_motion_status result=gh_enemy202_move_00208be0(&attack,&native_enemy,&player.view,elf,elf_bytes);
 fprintf(stderr,"R406 ranged v%u phase%u row%zx sample%08X result%d pc%X MT%u\n",p[0x2f7],p[0x2f6],(size_t)attack.reaction_resource_offset,late_word(p+0x430),result,attack.frontier,draws);
 C(p[0x2f7]==v&&!memcmp(&expected,&init->random,sizeof(expected)));
 gh_actor_motion*m=&native_enemy.motion.motion;const size_t row=v==9?0x278c:v==7?0x2910:0x28a8;
 C(m->bound&&m->complete&&m->original_call.complete&&m->original_call.release_previous&&m->original_call.blend_frames==10&&!m->original_call.start_frame_bits&&!m->original_call.flags&&m->motion.offset==late_word(native_enemy.entry.resource.bytes+row)&&m->sequence_offset==late_word(native_enemy.entry.resource.bytes+row+4));
 C(result&&attack.frontier==0x14fb48&&p[0x2f6]==1&&(late_word(p+0x16d4)&0x00400000u));
 C(late_word(p+0x5f0)==(r406_ranged_case&&r406_ranged_case!=5?(v==9?79u:24u):(v==9?59u:17u))&&late_word(p+0x5f4)==(v==9?79u:29u));
 C(gh_actor_motion_bound_r406_ranged(m));
 const gh_actor_motion_invocation call=m->original_call;
 const uint64_t generation=native_enemy.entry.resource.source.generation;
 for(unsigned bad=0;bad<6;bad++){
  if(!bad)m->original_call.release_previous=0;
  if(bad==1)m->original_call.candidate_offset++;
  if(bad==2)m->original_call.blend_frames=3;
  if(bad==3)native_enemy.entry.resource.source.generation++;
  if(bad==4)m->original_call.start_frame_bits=0x3f800000;
  if(bad==5)m->original_call.flags^=2;
  C(!gh_actor_motion_bound_r406_ranged(m));m->original_call=call;native_enemy.entry.resource.source.generation=generation;
 }
 C(gh_actor_motion_bound_r406_ranged(m));
 const gh_game_mt held=init->random;const uint32_t sample=late_word(p+0x430);uint8_t queue[12];memcpy(queue,p+0x3b0,12);
 for(unsigned retry=0;retry<2;retry++)C(gh_enemy202_move_00208be0(&attack,&native_enemy,&player.view,elf,elf_bytes)&&attack.frontier==0x14fb48&&!memcmp(&held,&init->random,sizeof(held))&&sample==late_word(p+0x430)&&!memcmp(queue,p+0x3b0,12));
}
