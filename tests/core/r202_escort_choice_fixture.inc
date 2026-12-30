#include "r202_escort_motion_fixture.inc"
#include "r202_escort_evade_fixture.inc"
#include "r202_escort_attack_fixture.inc"
#include "r202_escort_0d_fx_fixture.inc"
#include "r202_escort_focus_fixture.inc"
#ifdef GH_TEST_R202_ESCORT11
#include "r202_escort11_fixture.inc"
#endif
/* Continue the two registered escorts from their genuine211C08 idle C1. */
static void check_r202_escort_choice(gh_enemy_actor*a,gh_game_title_player*player,
 gh_room_state*room,const gh_object_opacity_environment*opacity,const void*elf,size_t elf_size)
{
 uint8_t*p=a->entry.object.view.bytes;gh_game_init_state*init=a->entry.b.init;
 const uint32_t saved_state=word(p+0x2f4);C(!r202_opening_half(p+0x2f4)&&a->motion.motion.original_call.complete);
 const size_t actor_bytes=a->entry.object.view.size;uint8_t*saved=malloc(actor_bytes);gh_game_init_state*saved_init=malloc(sizeof(*init));C(saved&&saved_init);
 memcpy(saved,p,actor_bytes);*saved_init=*init;const gh_actor_motion idle=a->motion.motion;const gh_enemy_timers timers=a->timers;
 uint8_t saved_player[GH_TITLE_PLAYER_BYTES];memcpy(saved_player,player->view.bytes,sizeof(saved_player));
 const unsigned seeds[]={1,2,3,4,5,6,18};
 for(unsigned far=0;far<2;far++)for(unsigned si=0;si<sizeof(seeds)/sizeof(seeds[0]);si++){const unsigned seed=seeds[si];
  memcpy(p,saved,actor_bytes);*init=*saved_init;a->motion.motion=idle;a->timers=timers;memcpy(player->view.bytes,saved_player,sizeof(saved_player));
  put(p+0x16d0,word(p+0x16d0)|0x200000u);put(p+0x16d4,word(p+0x16d4)&~0x08000000u);
  put(p+0x16dc,0);put(p+0x16e0,0);put(p+0x16ec,0);put(init->enemies+0x510,0);put(init->enemies+0x514,0);
  float from[4];memcpy(from,a->entry.object.view.alias_f0,16);float yaw=field(p+0x104);const float reach=far?7.0f:1.0f;from[0]+=reach*sinf(yaw);from[2]+=reach*cosf(yaw);memcpy(player->view.alias_f0,from,16);memcpy(player->view.bytes+0x630,from,12);const float facing=yaw+3.14159265358979323846f;memcpy(player->view.bytes+0x104,&facing,4);
  gh_game_mt_seed_0030f2b0(&init->random,seed);gh_game_mt expected=init->random;uint32_t first,second=0,third=0,selected=0;C(!gh_game_mt_next_0030f348(&expected,&first));
  if(!far){if(first&3)C(!gh_game_mt_next_0030f348(&expected,&second));selected=!(first&3)?0x01000a00u:(second&1)?0x2b00u:0x1500u;}
  else{selected=0x600;if(!(first&1)){C(!gh_game_mt_next_0030f348(&expected,&second));if(second&3){C(!gh_game_mt_next_0030f348(&expected,&third));selected=(third&1)?0x1100:0xc00;}}}
  gh_enemy202_move branch={0};C(!gh_enemy202_move_bind_room_state(&branch,room)&&!gh_enemy202_move_bind_opacity(&branch,opacity)&&!gh_enemy202_move_bind_player_aux_698(&branch,NULL));
  /* Complete the ordinary Move prefix, pausing at the real idle sample.
   * Mutate the downstream dependency only after157C18 has consumed the
   * valid registered actor. Resume at its actual root-step continuation. */
  const gh_game_mt before_sample = init->random;
  const float *sample_rate = a->b.canonical_rate;
  a->b.canonical_rate = NULL;
  C(gh_enemy202_move_00208be0(&branch, a, &player->view, elf, elf_size) == GH_ACTOR_MOTION_UNSUPPORTED &&
    branch.frontier == 0x157c18 && (branch.substate67_stage == 41 || branch.substate67_stage == 49) &&
    !memcmp(&before_sample, &init->random, sizeof(before_sample)));
  a->b.canonical_rate = sample_rate;
  C(sample_approach_before_choice(&a->motion.motion));
  branch.substate67_stage =
      branch.substate67_stage == 49 ? 50 : 43; /*Original successful sample continuation.*/
  if((!far&&seed==1)||(far&&seed==3)){
   const size_t at=far?0x690:0x700;uint8_t*block=far?player->view.bytes:p;const uint32_t original=word(block+at),sample=word(p+0x430);const gh_game_mt paused=init->random;put(block+at,1);
   for(unsigned retry=0;retry<2;retry++)C(gh_enemy202_move_00208be0(&branch,a,&player->view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&branch.frontier==(far?0x2673bcu:0x1d0b08u)&&word(p+0x430)==sample&&!memcmp(&paused,&init->random,sizeof(paused)));
   if(!far){
    const gh_actor_motion held_motion=a->motion.motion;const gh_enemy_request request=a->entry.request;const gh_object_view resource=a->entry.resource;const unsigned occurrence=a->entry.initialize.model.occurrence;
    for(unsigned bad=0;bad<10;bad++){
     if(bad==0)a->motion.motion.original_call.candidate_offset++;
     if(bad==1)a->motion.motion.original_call.release_previous=0;
     if(bad==2)a->motion.motion.original_call.blend_frames=3;
     if(bad==3)a->motion.motion.original_call.start_frame_bits=0x3f800000;
     if(bad==4)a->entry.resource.source.generation++;
     if(bad==5)a->entry.request.flags^=1;
     if(bad==6)a->entry.initialize.model.occurrence=1;
     if(bad==7)put(p+0x6ec,1);
     if(bad==8)put(p+0x6f0,1);
     if(bad==9)p[0x17c3]=1;
     for(unsigned retry=0;retry<2;retry++){gh_actor_motion_status bad_status=gh_enemy202_move_00208be0(&branch,a,&player->view,elf,elf_size);
      if(!bad_status||word(p+0x430)!=sample||memcmp(&paused,&init->random,sizeof(paused)))fprintf(stderr,"ESCORT BAD%u retry%u e%u pc%X\n",bad,retry,bad_status,branch.frontier);
      C(bad_status!=GH_ACTOR_MOTION_OK&&!branch.original_returned&&word(p+0x430)==sample&&!memcmp(&paused,&init->random,sizeof(paused)));}
     a->motion.motion=held_motion;a->entry.request=request;a->entry.resource=resource;a->entry.initialize.model.occurrence=occurrence;put(p+0x6ec,0);put(p+0x6f0,0);p[0x17c3]=0;
    }
   }
   put(block+at,original);
  }
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&branch,a,&player->view,elf,elf_size);
  fprintf(stderr,"ESCORT BRANCH far%u stamp%u seed%u e%u pc%X state%X distance%g locks%u/%u RNG%u/%u angle%g flags%X\n",far,r202_opening_half(p+0x640),seed,status,branch.frontier,word(p+0x2f4),field(p+0x618),word(p+0x16dc),word(init->enemies+0x510),init->random.index,expected.index,field(p+0x768),word(p+0x16d0));
  C(!status&&branch.original_returned);
#ifndef GH_TEST_R202_OPENING_PCM
  if(!far&&seed==3)check_r202_escort_attack(a,player,room,opacity,elf,elf_size);
#endif
#ifdef GH_TEST_R202_ESCORT11
  if(far&&seed==2)check_r202_escort11(a,player,room,opacity,elf,elf_size);
#endif
  C(word(p+0x2f4)==selected);C(word(p+0x16dc)==((selected==0x1500||selected==0x2b00||selected==0xc00||selected==0x1100)?50u:0u));C(!memcmp(&expected,&init->random,sizeof(expected)));
#ifndef GH_TEST_R202_OPENING_PCM
  if(!far&&seed==2)check_r202_escort_evade(a,player,room,opacity,elf,elf_size);
#endif
 }
 memcpy(p,saved,actor_bytes);*init=*saved_init;a->motion.motion=idle;a->timers=timers;memcpy(player->view.bytes,saved_player,sizeof(saved_player));free(saved);free(saved_init);
 check_r202_escort_focus(a,player,room,opacity,elf,elf_size);
 check_r202_escort_motion(a,player,room,opacity,elf,elf_size);
 const gh_game_mt before=init->random;gh_enemy202_move move={0};
 C(!gh_enemy202_move_bind_room_state(&move,room)&&!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy202_move_bind_player_aux_698(&move,NULL));
 gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,a,&player->view,elf,elf_size);
 fprintf(stderr,"ESCORT CHOICE stamp%u status%u pc%X stage%u sub%u state%X prior%X distance%g behavior%X RNG%u->%u\n",r202_opening_half(p+0x640),status,move.frontier,move.stage,move.substate67_stage,word(p+0x2f4),saved_state,field(p+0x618),word(p+0x16d0),before.index,init->random.index);
 C(!status&&move.original_returned&&word(p+0x2f4)==0x900&&!memcmp(&before,&init->random,sizeof(before)));
 printf("PASS R202205 stamp%u originalidle/14nearFarChoices/fullMT+locks/10ownerC1negatives/2dependencyRetries/naturalTurn900\n",r202_opening_half(p+0x640));
}
