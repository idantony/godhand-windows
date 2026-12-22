/* EM56 attack rows from 4374C0, dispatched by 21EEEC. */
C(room_id==0x406&&kind==0x256);
/* The 25AC idle is still current on the update that chooses a grab.
 * Its first 2BD8 sample and the 5A capture belong to separate handlers. */
C(gh_em56_square_state(0x4b00,0)&&!gh_em56_square_state(0x4b00,1)&&
  !gh_em56_square_state(0x14b00,0)&&!gh_em56_square_state(0x5a00,0));
C(gh_em56_square_state(0x10000, 0) && gh_em56_square_state(0x1500, 0) && gh_em56_square_state(0x1600, 0));
C(!gh_em56_square_state(0x11500, 0) && !gh_em56_square_state(0x11600, 0) &&
  !gh_em56_square_state(0x1700, 0));
C(gh_em56_square_state(0x11500, 1) && !gh_em56_square_state(0x1500, 1) &&
  !gh_em56_square_state(0x10000, 1) && !gh_em56_square_state(0x1600, 1));
const unsigned spec=r806_melee_case-1,mirror=(spec>>2)&1,alt=(spec>>3)&1,hi=spec&3;
static const uint16_t heat[]={0,2999,3000,32767},rows[]={0x2a8c,0x2a98,0x2aa4,0x2ab0,0x2abc,0x2ae4};
memcpy(save_data+0x1c,heat+hi,2);
for(unsigned choice=0;choice<6;choice++){
 unsigned seed=0;gh_game_mt expected;
 for(;;seed++){gh_game_mt_seed_0030f2b0(&expected,seed);uint32_t d;C(!gh_game_mt_next_0030f348(&expected,&d));if(d%6u==choice)break;C(seed<1000);}
 gh_game_mt_seed_0030f2b0(&init->random,seed);late_put(p+0x2f4,0x1500);p[0x17c3]=(uint8_t)mirror;
 late_put(p+0x16d4,(late_word(p+0x16d4)&~0x04000000u)|(alt?0x04000000u:0));
 gh_enemy202_move a={0};C(!gh_enemy202_move_bind_navigation(&a,&nav)&&!gh_enemy202_move_bind_scene_jump(&a,&at,&bundle)&&!gh_enemy202_move_bind_opacity(&a,&opacity)&&!gh_enemy202_move_bind_room_state(&a,&room)&&!gh_enemy204_move_bind_springs(&a,&cloth,&pivot)&&!gh_enemy202_move_bind_player_aux_698(&a,NULL));
 /* Resume the selected attack after the AI decision. */
 a.pending_ai_pc=0x21a538;
 late_put((uint8_t*)&work+0x210,1000+choice);
 gh_actor_motion_status result=gh_enemy202_move_00208be0(&a,&native_enemy,&player.view,elf,elf_bytes);
 unsigned row=choice==4&&hi<2?0x2aa4:rows[choice];gh_actor_motion*m=&native_enemy.motion.motion;
 /* 21EEEC consumes the selector word. The spring update at 2714E8
  * draws once at 10420C with the EM56 flags set to 0x100. */
 uint32_t following;
 C(!result&&!gh_game_mt_next_0030f348(&expected,&following));
 C(a.spring_frame.finish.complete&&a.spring_frame.prefix.operands.config&&
   late_word(a.spring_frame.prefix.operands.config+0x5c)==0x100u&&
   a.spring_frame.prefix.random_words[0]==following&&!a.spring_frame.prefix.random_words[1]);
 C(a.reaction_resource_offset==row&&!memcmp(&expected,&init->random,sizeof(expected)));
 C(m->bound&&m->complete&&m->sequence_valid&&m->original_call.complete&&m->original_call.release_previous&&m->original_call.blend_frames==10&&!m->original_call.start_frame_bits&&m->original_call.flags==2u*mirror&&m->motion.offset==late_word(native_enemy.entry.resource.bytes+row)&&m->sequence_offset==late_word(native_enemy.entry.resource.bytes+row+(alt?8:4)));
 C(late_word(p+0x1874)==40&&late_word(p+0x1888)==40&&late_word(p+0x1870)==(choice==4&&hi>=2?0x11u:0u));
 C(late_word(p+0x1878)==(choice==3||choice==5?0x37u:choice==4&&hi>=2?0x4eu:0x3eu)&&late_word(p+0x188c)==(choice==4&&hi>=2?0x4eu:0x3eu));
 size_t mot=m->motion.offset,seq=m->sequence_offset;C(gh_r806_melee_parameters(&m->b,mot,seq,0,10,2u*mirror));
 C(!gh_r806_melee_parameters(&m->b,mot,seq+1,0,10,2u*mirror)&&!gh_r806_melee_parameters(&m->b,mot,seq,0,3,2u*mirror)&&!gh_r806_melee_parameters(&m->b,mot,seq,0,10,2u*(mirror^1))&&!gh_r806_melee_parameters(&m->b,mot,seq,0x3f800000u,10,2u*mirror));
 native_enemy.entry.reaction_move=NULL;
}
