/* 21F658 leaves the 6A4 attack bound while 271D5C submits CORE01. */
static int check_r103_md1_critical(gh_enemy_ems *owner,gh_game_init_state *init,unsigned stamp,gh_disc *disc)
{
 gh_game_title_player *actor=NULL,player={0};gh_enemy_ems_live live={0};uint32_t handle,pc=0;
 CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&
  !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
 gh_actor_motion *m=&enemy->motion.motion;gh_hitarea_object *body=&enemy->hitareas.units[0];
 const gh_object_view r=entry->resource;const gh_game_mt random=init->random;
 const gh_actor_motion old=*m;const gh_actor_model model=*live.model;
 uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size);
 uint8_t *parts=malloc(model.part_count*0x220u),raw[GH_TITLE_PLAYER_BYTES]={0};
 uint8_t packet[0x64],heat[sizeof(init->heat)],*score=entry->b.save.bytes+0x1c;
 const uint32_t old_score=word(score);
 gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*previous=*source;
 CHECK(saved&&parts&&gh_enemy_entry_model_has_registered_resource(live.model)&&entry->initialize.model.occurrence==1&&
  r.file_extent>=0x6ac&&!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(saved,p,actor->view.size);memcpy(packet,body->bytes,sizeof(packet));memcpy(heat,init->heat,sizeof(heat));
 for(unsigned i=0;i<model.part_count;i++)memcpy(parts+0x220*i,model.parts[i].bytes,0x220);
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x00010b00},4);
 memcpy(raw+0x5e8,&(uint32_t){29},4);
 arena_front_probe probe={.entry=entry};
 m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
 m->b.sound=arena_front_sound;m->b.sound_context=&probe;
 memcpy(p+0x2f4,&(uint32_t){0x1500},4);
 gh_actor_motion_call bind={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+0x6a4),
  word(r.bytes+0x6a8),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 CHECK(m->motion.offset==0x2ce440&&m->sequence_offset==0x2d0280);
 p[0x2f6]=1;
 memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
 int ended;
 for(unsigned i=0;i<30;i++)CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
 CHECK(word(p+0x3ac)==0x9c0&&word(p+0x430)==1106247680&&m->sequence_time==29);
 memcpy(p+0x548,&(uint32_t){0x0002004a},4);
 memset(p+0x54c,0,4);memset(p+0x17cc,0,4);memset(p+0x1734,0,4);memset(p+0x1740,0,4);
 memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000400},4);
 p[0x17b9]=0;p[0x17ba]=p[0x17bb]=p[0x17bc]=p[0x17bd]=1;
 memset(p+0x760,0,4);memcpy(p+0x104,&(uint32_t){1053220717},4);
 memcpy(actor->view.alias_f0,(uint32_t[]){1096487428,1023546272,3266786375u},12);
 memcpy(player.view.alias_f0,(uint32_t[]){1096549642,1023546272,3266666838u},12);
 memcpy(body->bytes+0x46,&(uint16_t){0x12},2);memcpy(body->bytes+0x4c,&(uint32_t){12},4);
 memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x44,&(uint16_t){10},2);
 memcpy(body->bytes+0x60,&(uint32_t){3},4);*source=&player.view;
 init->heat[0x10]=0;
 gh_enemy202_hit_call hit={0};
 gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,&player.view,1,&pc);
 if(status)fprintf(stderr,"MD1 amplified hit pc%x phase%u status%u hp%u flags%x\n",pc,hit.phase,status,word(p+0x548)>>16,word(p+0x3ac));
 CHECK(!status&&hit.reacted&&hit.phase==5&&word(p+0x2f4)==0x701&&word(p+0x17ac)==2&&
  word(p+0x17b4)==24&&!(word(p+0x548)>>16));
 hit.phase=9;
 CHECK(!gh_enemy202_impact_00271810(&hit,enemy,&player.view,&pc)&&hit.phase==10&&
  hit.impact.bank==0x58&&hit.impact.index==0x12&&hit.impact.heat_after_critical);
 CHECK(!arena_critical_voice(enemy,disc,entry->b.boot_elf,entry->b.boot_elf_bytes));
 *source=previous;entry->resource=r;memcpy(body->bytes,packet,sizeof(packet));memcpy(init->heat,heat,sizeof(heat));
 memcpy(score,&old_score,4);memcpy(p,saved,actor->view.size);*m=old;*live.model=model;
 for(unsigned i=0;i<model.part_count;i++)memcpy(model.parts[i].bytes,parts+0x220*i,0x220);
 init->random=random;free(parts);free(saved);
 puts("PASS R103 MD1 6A4 Take, HP2 to zero, amplified CORE01");return 0;
}
