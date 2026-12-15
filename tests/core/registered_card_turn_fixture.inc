/* The actual R101 factory and collision pair supply the owner and packet.
 * Vary only the sampled 1B8 turn and the independently seeded counter. */
static void check_registered_card_turn(gh_enemy_actor *enemy,gh_title_player_view *player)
{
 gh_game_init_state *init=enemy->entry.b.init;
 gh_actor_motion *m=&enemy->motion.motion,old=*m;
 gh_hitarea_object *take=&enemy->hitareas.units[0];
 const gh_object_view *resource=&enemy->entry.resource;
 uint8_t *a=enemy->entry.object.view.bytes;
 uint8_t actor[0x1980],packet[0x64],heat[sizeof(init->heat)];
 C(enemy->entry.object.view.size>=sizeof(actor)&&take->size>=sizeof(packet));
 memcpy(actor,a,sizeof(actor));memcpy(packet,take->bytes,sizeof(packet));memcpy(heat,init->heat,sizeof(heat));
 const gh_game_mt saved_rng=init->random;
 C(word(packet+0x44)==0x70064&&word(packet+0x4c)==3&&word(packet+0x60)==3);
 C(enemy->hitareas.created[0]&&word(a+0x564)==0x227&&a[0x1650]==4&&enemy->entry.b.work->room==0x101);
 gh_title_player_view *owner=NULL;C(!gh_hitarea_object_actor(take,&owner)&&owner==&enemy->entry.object.view);
 put(a+0x2f4,0x14200);put(a+0x570,0xffff);a[0x17c3]=0;
 put(a+0x5a8,0x3f800000u);m->sequence_valid=0;
 gh_actor_motion_call bind={0};
 C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,
   word(resource->bytes+0x1b8),word(resource->bytes+0x1bc),0,5,0,1)&&
   !gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 const gh_actor_motion bound=*m;
 uint8_t baseline[0x1980];memcpy(baseline,a,sizeof(baseline));
 uint32_t pc=0;
 /* The room script normally assigns the card after factory entry. Supply
  * that post-script item here, without running the room script in this test. */
 for(unsigned trial=0;trial<71;trial++){
  const unsigned frame=trial<61?trial:10;
  *m=bound;memcpy(a,baseline,sizeof(baseline));memcpy(take->bytes,packet,sizeof(packet));
  memset(init->heat,0,sizeof(init->heat));put(init->heat,0x42f00000);
  put(a+0x560,0x3e3);put(a+0x548,0x01420142);put(a+0x54c,0);put(a+0x16d0,0x04200002);put(a+0x16d4,0x08000000);
  put(a+0x16e8,0);put(a+0x16ec,0);put(a+0x1734,0);put(a+0x1740,0);put(a+0x17cc,0);
  put(a+0x17a4,0);put(a+0x17a8,0);a[0x17bf]=0;a[0x17c1]=0;
  memset(a+0x17ca,0,2);put(player->bytes+0x5fc,0);
  float time=(float)frame;memcpy(a+0x430,&time,4);
  /* Sample real metadata without emitting a second presentation event. */
  memcpy(a+0x41c,&time,4);m->sequence_time=time;
  uint16_t flags=(frame<=31?0x20:0)|(frame>=5&&frame<=6?2:0)|(frame>=10&&frame<=31?0x800:0)|
    (frame>=22&&frame<=32?0x100:0)|(frame>=25&&frame<=30?1:0)|(frame>=49?0x10:0);
  memcpy(a+0x3ac,&flags,2);
  time+=1;memcpy(a+0x430,&time,4);
  gh_game_mt_seed_0030f2b0(&init->random,frame+1);
  const gh_game_mt start=init->random;
  switch(trial){
   case 61:m->original_call.complete=0;break;
   case 62:m->original_call.release_previous=0;break;
   case 63:m->original_call.candidate_offset++;break;
   case 64:m->original_call.motion_offset++;break;
   case 65:m->original_call.blend_frames++;break;
   case 66:m->b.borrowed_resource_handle=7;break;
   case 67:a[0x3ac]^=1;break;
   case 68:m->sequence_time-=1;break;
   case 69:a[0x17b8]=1;break;
   case 70:put(a+0x16e8,196);break;
  }
  gh_enemy202_hit_call hit={0};
  gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,player,2,&pc);
  if(trial>=61&&trial<70){
   C(status&&pc==0x20a178&&!hit.phase&&word(a+0x548)==0x01420142&&!word(a+0x16e8)&&
     !memcmp(&start,&init->random,sizeof(start)));
   continue;
  }
  if(trial==70){
   C(status&&pc==0x26ecd0&&hit.phase==14&&word(a+0x16e8)==201&&(word(a+0x548)>>16)==319);
   C(gh_enemy202_hit_0020a178(&hit,enemy,player,2,&pc)&&pc==0x26ecd0&&
     word(a+0x16e8)==201&&(word(a+0x548)>>16)==319&&!memcmp(&start,&init->random,sizeof(start)));
   continue;
  }
  if(status)fprintf(stderr,"CARD_TURN sample%u flags%X status%u pc%08X phase%u hp%u pressure%u model%X vtbl%X/%X selectors%u/%u\n",
    frame,flags,status,pc,hit.phase,word(a+0x548)>>16,word(a+0x16e8),word(a+0x560),
    player->original_vtable214,word(player->bytes+0x214),a[0x17b8],a[0x17bd]);
  C(!status&&hit.phase==5&&word(a+0x16e8)==5);
  if(frame<=31){
   gh_game_mt expected=start;uint32_t draw=1;
   if(frame<22)C(!gh_game_mt_next_0030f348(&expected,&draw));
   C(!memcmp(&expected,&init->random,sizeof(expected)));
   C(word(a+0x2f4)==((draw&3)?0x01000801u:0x901u));
   C((word(a+0x548)>>16)==((draw&3)?(frame<22?319u:316u):322u));
  }
  gh_game_mt next=init->random;const uint32_t hp=word(a+0x548);
  C(!gh_enemy202_hit_0020a178(&hit,enemy,player,2,&pc)&&word(a+0x548)==hp&&
    word(a+0x16e8)==5&&!memcmp(&next,&init->random,sizeof(next)));
 }
 *m=old;memcpy(a,actor,sizeof(actor));memcpy(take->bytes,packet,sizeof(packet));
 memcpy(init->heat,heat,sizeof(heat));init->random=saved_rng;
 puts("PASS R101 linked turn, all 61 integer flag samples, published Square, 9 invalid samples and pressure retry");
}
