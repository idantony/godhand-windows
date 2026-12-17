/* Share the registered actor, actual scene, release and camera services with
 * the melee trajectory. 213EA8 uses the same C1 for the two chase variants. */
static void transform_chase_component(const gh_enemy_move_actor *rt,gh_title_player_view *player,
 const gh_effect_create_bindings *effects,const gh_object_opacity_environment *opacity)
{
 gh_enemy_entry *e=rt->entry;gh_actor_motion *m=rt->motion;
 const gh_actor_motion original=*m;const gh_object_view resource=e->resource;
 uint8_t *a=e->object.view.bytes,saved[GH_EM202_BYTES];memcpy(saved,a,sizeof(saved));
 const gh_game_mt rng=e->b.init->random;const int16_t room=e->b.work->room;
 uint8_t manager[sizeof(e->b.init->enemies)];memcpy(manager,e->b.init->enemies,sizeof(manager));
 const gh_enemy_devil_entry *parent=e->transform_owner;
 const uint32_t camera_flags=word((uint8_t*)e->b.work+0x5e4);
 tf_put((uint8_t*)e->b.work+0x5e4,camera_flags&~0x01000000u);
 const int street=e->request.dependency_kind==0x221;
 uint8_t origin[16];memcpy(origin,player->alias_f0,16);
 for(unsigned mirror=0;mirror<2;++mirror){
  memcpy(a,saved,sizeof(saved));*m=original;e->b.work->room=street?0x101:mirror?0x100:0x102;
  uint8_t *mng=e->b.init->enemies;mng[0x53b]=mng[0x53d]=mng[0x5a5]=mng[0x5b5]=0;
  mng[0x53c]=1;tf_put(mng+0x530,0);
  tf_put(a+0x2f4,0x01000700);a[0x17c3]=(uint8_t)mirror;
  tf_put(a+0x16c0,0);tf_put(a+0x1734,0);tf_put(a+0x738,0);tf_put(a+0x770,0);
  tf_put(a+0x16ec,0);tf_put(a+0x760,0);tf_put(a+0x768,0);tf_put(a+0x5a8,0x3f800000);
  tf_put(a+0x618,0x41800000);tf_put(a+0x16d8,0);tf_put(a+0x17cc,0);
  float pos[3];memcpy(pos,e->object.view.alias_f0,12);pos[2]+=4;
  memcpy(player->alias_f0,pos,12);
  for(unsigned tick=0;tick<3;++tick){
   gh_enemy202_move move={.stage=10,.pending_ai_pc=0x213ea8,.impact_bindings=*effects,
    .player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
   if(tick==1){
    const gh_actor_motion bound=*m;
    for(unsigned bad=0;bad<(street?14u:13u);++bad){
     if(bad==0)e->resource.source.generation++;
     if(bad==1)e->transform_owner=NULL;
     if(bad==2)m->b.borrowed_resource_handle=1;
     if(bad==3)m->original_call.release_previous=0;
     if(bad==4)m->original_call.blend_frames=2;
     if(bad==5)m->original_call.candidate_offset++;
     if(bad==6)m->original_call.work=NULL;
     if(bad==7)m->original_call.flags^=2;
     if(bad==8)m->original_call.complete=0;
     if(bad==9)m->motion.offset++;
     if(bad==10)m->start_frame_bits=0x3f800000;
     if(bad==11)rt->timers->room_weapon_stage=1;
     if(bad==12)m->sequence_valid=0;
     if(bad==13)tf_put(a+0x1644,0);
     const gh_actor_motion prior=*m;uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));
     gh_enemy202_move refused=move;
     const gh_actor_motion_status st=gh_enemy_devil_move_00208be0(&refused,rt,player,e->b.boot_elf,e->b.boot_elf_bytes);
     if(!st||memcmp(before,a,sizeof(before))||memcmp(m,&prior,sizeof(prior))||memcmp(&rng,&e->b.init->random,sizeof(rng)))
      fprintf(stderr,"CHASE220 refusal%u mirror%u pc%X status%u stage%u\n",bad,mirror,refused.frontier,st,refused.substate67_stage);
     TM_CHECK(st&&!memcmp(before,a,sizeof(before))&&!memcmp(m,&prior,sizeof(prior))&&
      !memcmp(&rng,&e->b.init->random,sizeof(rng)));
     if(bad==13)tf_put(a+0x1644,e->request.flags);
     e->resource=resource;e->transform_owner=parent;*m=bound;rt->timers->room_weapon_stage=0;
    }
   }
   if(tick)TM_CHECK(!gh_enemy202_move_bind_opacity(&move,opacity));
   gh_actor_motion_status st=gh_enemy_devil_move_00208be0(&move,rt,player,e->b.boot_elf,e->b.boot_elf_bytes);
   if(!tick){
    TM_CHECK(st&&move.frontier==0x26ef60&&move.wait_resource.owner);
    uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));const gh_actor_motion pending=*m;
    e->resource.source.generation++;
    const gh_actor_motion_status refused=gh_enemy_devil_move_00208be0(&move,rt,player,e->b.boot_elf,e->b.boot_elf_bytes);
    /* 221 validates its resource before re-entering the paused handler. */
    TM_CHECK(refused&&(street?(refused==GH_ACTOR_MOTION_ARGUMENT&&move.frontier==0x26ef60):
     move.frontier==0x213ea8)&&!memcmp(&pending,m,sizeof(pending))&&!memcmp(before,a,sizeof(before)));
    e->resource=resource;TM_CHECK(!gh_enemy202_move_bind_opacity(&move,opacity));
    st=gh_enemy_devil_move_00208be0(&move,rt,player,e->b.boot_elf,e->b.boot_elf_bytes);
   }
   if(st)fprintf(stderr,"CHASE220 mirror%u tick%u pc%X stage%u packed%08X sample%08X\n",
    mirror,tick,move.frontier,move.substate67_stage,word(a+0x2f4),word(a+0x430));
   TM_CHECK(!st&&move.original_returned&&!move.enemy&&word(a+0x2f4)==0x01010700&&
    m->motion.offset==word(resource.bytes+0x1c00)&&m->sequence_offset==word(resource.bytes+0x1c04)&&
    m->original_call.complete&&m->original_call.release_previous&&m->original_call.blend_frames==10&&
    m->flags==2*mirror&&m->original_call.flags==m->flags&&move.wait_resource.owner&&
    !memcmp(&rng,&e->b.init->random,sizeof(rng)));
  }
 }
 memcpy(a,saved,sizeof(saved));*m=original;e->b.work->room=room;
 memcpy(e->b.init->enemies,manager,sizeof(manager));memcpy(player->alias_f0,origin,16);
 tf_put((uint8_t*)e->b.work+0x5e4,camera_flags);
 printf("PASS registered EM20 chase C1 1C00/1C04 through 262AA8 and body, %s, mirrors, stale call and owner refusals\n",
   street?"R101":"rooms100/102");
}
