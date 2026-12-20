/* The same registered stamp9, real sphere collision and 1FDFD8 publication
 * as the card Triangle tests. PL00 has left Heat during 24DC38 recovery. */
#include "registered_card_activation_fixture.inc"
static void check_card_exhaustion(gh_disc *disc,gh_enemy_actor *enemy,gh_title_player_view *player,
 gh_hitarea_object *give,const gh_hitarea_frame_bindings *lb,const uint8_t *elf,size_t elfBytes)
{
 gh_game_init_state *init=enemy->entry.b.init;gh_actor_motion *m=&enemy->motion.motion,old=*m;
 const gh_game_mt saved=init->random;const gh_object_view resource=enemy->entry.resource;
 gh_hitarea_object *body=&enemy->hitareas.units[0];
 uint8_t *a=enemy->entry.object.view.bytes,*p=player->bytes;
 uint8_t actor[0x1980],heat[sizeof(init->heat)],pl[GH_TITLE_PLAYER_BYTES];
 C(player->size>=sizeof(pl)&&enemy->entry.object.view.size>=sizeof(actor));
 memcpy(actor,a,sizeof(actor));memcpy(pl,p,sizeof(pl));memcpy(heat,init->heat,sizeof(heat));
 memset(init->heat,0,sizeof(init->heat));put(init->heat,0x42f00000u);
 put(p+0x2f4,0x10900);put(p+0x5e8,29);put(p+0x15f4,0x10);p[0x1684]=1;put(p+0x5fc,0);
 for(unsigned i=0;i<2;i++){
  put(p+0x1660+i*4,0x17);put(p+0x1668+i*4,5);put(p+0x1670+i*4,0x2a);put(p+0x1678+i*4,0);
 }
 put(p+0x1680,0xa000a);
 uint32_t pc=0,draw;
 C(!gh_hitarea_object_set_active_001fd668(give,0,&pc));
 put(a+0x54c,0);put(give->bytes+0x44,0x2a000a);put(give->bytes+0x4c,5);
 C(!gh_hitarea_object_set_active_001fd668(give,1,&pc)&&!gh_hitarea_object_set_active_001fd668(body,1,&pc)&&
   !gh_collision_pairs_step_002b9d58(enemy->b.shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc));
 gh_hitarea_frame ledger={0};
 C(!gh_frame_counter_advance(enemy->entry.b.work)&&
   !gh_hitarea_frame_resume_bound_001fdfd8(init,enemy->entry.b.work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,lb,&pc));
 const gh_title_player_view *source=NULL;
 C(!gh_hitarea_object_last_hit_actor(body,&source)&&source==player&&word(body->bytes+0x44)==0x2a000a&&
   word(body->bytes+0x4c)==5&&!word(body->bytes+0x40)&&word(body->bytes+0x60)==3);
 gh_game_mt start;gh_game_mt_seed_0030f2b0(&start,0xd8a9523du);
 for(unsigned i=0;i<83*624+297;i++)C(!gh_game_mt_next_0030f348(&start,&draw));
 C(start.index==297&&start.words[0]==257887911u);
 for(unsigned pair=0;pair<2;pair++){
  *m=old;memcpy(a,actor,sizeof(actor));m->sequence_valid=0;
  put(a+0x2f4,0x10101);put(a+0x570,0xffff);a[0x17c3]=0;put(a+0x5a8,0x3f800000u);
  const unsigned row=pair?0x2e8:0x2e0;
  gh_actor_motion_call bind={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(resource.bytes+row),
    word(resource.bytes+row+4),0,2,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  put(a+0x560,0x3e3);put(a+0x548,(202u<<16)|322);put(a+0x54c,0);put(a+0x16d0,0x04200002);
  put(a+0x16d4,0x08000000);put(a+0x6ec,0);put(a+0x760,1043696904u);
  put(a+0x16e8,100);put(a+0x16ec,0);put(a+0x1734,0);put(a+0x1740,0);put(a+0x17cc,0);
  put(a+0x17ac,226);put(a+0x17b4,12);put(a+0x5b4,0);memset(a+0x17ca,0,2);a[0x17bf]=0;a[0x17c1]=0;
  put(a+0x3ac,pair?0:0x10);m->sequence_time=pair?32.f:44.f;
  memcpy(a+0x41c,&m->sequence_time,4);memcpy(a+0x430,&(float){m->sequence_time+1},4);
  const gh_actor_motion bound=*m;uint8_t baseline[sizeof(actor)];memcpy(baseline,a,sizeof(actor));
  for(unsigned trial=0;trial<17;trial++){
   *m=bound;memcpy(a,baseline,sizeof(actor));init->random=start;
   enemy->entry.resource=resource;put(p+0x166c,5);p[0x1684]=1;init->heat[0x10]=0;
   const unsigned rank=trial==1?1:2;
   switch(trial){
    case 2:put(a+0x16ec,1);break;
    case 3:put(a+0x16e8,196);break;
    case 4:put(p+0x166c,10);break;
    case 5:p[0x1684]=0;break;
    case 6:init->heat[0x10]=1;break;
    case 7:enemy->entry.resource.source.generation++;break;
    case 8:m->original_call.release_previous=0;break;
    case 9:m->original_call.candidate_offset+=4;break;
    case 10:a[0x3ac]^=0x10;break;
    case 11:put(a+0x17ac,202);a[0x17ca]=10;break;
    case 12:put(a+0x17b4,5);put(a+0x17ac,207);break;
    case 13:put(a+0x548,(5u<<16)|322);put(a+0x17ac,29);break;
    case 14:put(a+0x560,0);break;
    case 15:m->b.borrowed_resource_handle=1;break;
    case 16:put(a+0x2f4,0x11500);break;
   }
   gh_enemy202_hit_call hit={0};gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc);
   if(trial>=4){
    C(status&&!hit.phase&&(word(a+0x548)>>16)==(trial==13?5:202)&&word(a+0x16e8)==100&&
      !word(init->heat+4)&&!memcmp(&start,&init->random,sizeof(start)));continue;
   }
   if(trial==3){
    C(status&&pc==0x26ecd0&&hit.phase==14&&word(a+0x16e8)==201&&(word(a+0x548)>>16)==197);
    C(gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&pc==0x26ecd0&&word(a+0x16e8)==201&&
      !memcmp(&start,&init->random,sizeof(start)));continue;
   }
   if(status)fprintf(stderr,"CARD_EXHAUST trial%u pc%X phase%u\n",trial,pc,hit.phase);
   C(!status&&hit.phase==5&&hit.reacted&&word(a+0x2f4)==0x101&&gh_enemy_heat_exhaustion_post(enemy,a,player));
   C(!gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&(word(a+0x548)>>16)==197&&
     word(a+0x16e8)==(trial?100:105)&&!memcmp(&start,&init->random,sizeof(start))&&!word(init->heat+4));
   gh_game_mt expected=start;
   C(!gh_game_mt_next_0030f348(&expected,&draw)&&draw==186199681u);
   C(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(a+0x5b4)==24&&!memcmp(&expected,&init->random,sizeof(expected)));
   for(unsigned j=0;j<3;j++)C(!gh_game_mt_next_0030f348(&expected,&draw));
   hit.phase=9;
   C(!gh_enemy202_impact_00271810(&hit,enemy,player,&pc)&&hit.phase==10&&hit.impact.bank==0x58&&
     hit.impact.index==0x10&&!memcmp(&expected,&init->random,sizeof(expected)));
   if(!trial){
    put(a+0x104,0);stamp9_6b_sound_probe sounds={.pause=1};m->b.sound_context=&sounds;
    gh_enemy202_move move={.stage=8,.pending_ai_pc=0x24da80,.state1_phase=6};
    status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes);
    if(move.frontier!=0x2cba48)fprintf(stderr,"CARD_EXHAUST_MOVE pc%X phase%u\n",move.frontier,move.state1_phase);
    C(status&&move.frontier==0x2cba48&&move.substate67_motion.complete&&move.substate67_motion.release_previous);
    sounds.pause=0;status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes);
    C(status&&move.frontier==0x26ef60&&word(a+0x2f4)==0x10101&&word(a+0x17b4)==5);
   }
  }
  enemy->entry.resource=resource;
 }
 *m=old;memcpy(a,actor,sizeof(actor));put(p+0x166c,5);p[0x1684]=1;
 check_card_activation(disc,enemy,player,elf,elfBytes);
 *m=old;memcpy(a,actor,sizeof(actor));memcpy(p,pl,sizeof(pl));memcpy(init->heat,heat,sizeof(heat));init->random=saved;
 puts("PASS R101 registered exhaustion Give2A/5 interrupts 2E0/2E8, HP202->197, rank pressure, MT and Move retries");
}
