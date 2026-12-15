/* Reuse the actual Square ledger for all three powers, including the
 * second contact at 71 HP. The caller restores actors, model, Take and MT. */
static int check_em00_idle_counter(gh_enemy_actor *enemy,gh_game_title_player *player,unsigned power)
{
 gh_enemy_entry *entry=&enemy->entry;gh_game_init_state *init=entry->b.init;
 gh_actor_motion *m=&enemy->motion.motion;uint8_t *e=entry->object.view.bytes,*p=player->view.bytes;
 const uint8_t *row=entry->resource.bytes+0x98;
 CHECK(word(row)==0x1792c0&&word(row+4)==0x17bd00);
 entry->b.work->room=0x101;entry->request.entry_number=12;entry->request.appearance=e[0x1650]=4;
 memcpy(e+0x640,&(uint16_t){12},2);memset(e+0x2f4,0,4);e[0x17c3]=0;
 gh_actor_motion_call bind={0};uint32_t pc=0;
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(row),word(row+4),0,10,0,1)&&
       !gh_actor_motion_call_step_002a8578(&bind)&&m->motion.frames==101);
 e[0x2f6]=1;memcpy(e+0x548,&(uint32_t){(71u<<16)|74u},4);
 memset(e+0x54c,0,4);memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);
 memcpy(e+0x16d0,&(uint32_t){0x04200402},4);memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
 memset(e+0x17ca,0,2);memset(e+0x16e8,0,8);memset(e+0x17b9,1,5);e[0x17bf]=1;e[0x17c1]=0;
 memcpy(e+0x760,&(uint32_t){1036773600},4);memcpy(e+0x5a8,&(float){1},4);
 memcpy(p+0x2f4,&(uint32_t){0x10b00},4);memset(p+0x5fc,0,4);init->heat[0x10]=0;
 uint8_t *saved=malloc(entry->object.view.size);CHECK(saved);
 memcpy(saved,e,entry->object.view.size);
 const gh_actor_motion bound=*m;const gh_object_view resource=entry->resource;
 for(unsigned trial=0;trial<12;++trial){
  memcpy(e,saved,entry->object.view.size);*m=bound;
  float sample=trial==2?0:trial==3?99:4;
  memcpy(e+0x430,&sample,4);
  CHECK(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&!death_half(e+0x3ac));
  sample+=1;memcpy(e+0x430,&sample,4);
  switch(trial){
  case 4:m->original_call.release_previous=0;break;
  case 5:m->original_call.candidate_offset+=4;break;
  case 6:m->original_call.blend_frames=m->blend_frames=5;break;
  case 7:m->sequence_time+=1;break;
  case 8:m->sequence_time=101;memcpy(e+0x41c,&m->sequence_time,4);break;
  case 9:m->b.borrowed_resource_handle=1;break;
  case 10:entry->resource.source.owner=NULL;break;
  case 11:m->motion.offset=m->original_call.motion_offset=word(entry->resource.bytes+0xb0);break;
  }
  const unsigned counter=trial&1u;
  gh_game_mt expected;uint32_t draw;
  for(unsigned seed=1;;++seed){
   CHECK(seed<1024);gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw));
   if(((draw&31u)==3u)==counter)break;
  }
  const gh_game_mt initial=init->random;
  gh_enemy202_hit_call call={0};
  const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc);
  if(trial>=4){
   CHECK(status&&pc==0x20cd00&&call.phase==3&&death_half(e+0x54a)==71u-power&&
     !memcmp(&initial,&init->random,sizeof(initial)));
   CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc)&&pc==0x20cd00&&
         death_half(e+0x54a)==71u-power&&!memcmp(&initial,&init->random,sizeof(initial)));
   entry->resource=resource;
   continue;
  }
  if(status)fprintf(stderr,"idle Square power%u trial%u pc%08X phase%u hp%u\n",power,trial,pc,call.phase,death_half(e+0x54a));
  if(!counter)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  CHECK(!status&&!pc&&call.phase==5&&word(e+0x2f4)==(counter?0xa00u:1u)&&
    death_half(e+0x54a)==(counter?71u:71u-power)&&e[0x17bf]==(counter?1:2)&&
    word(e+0x17ac)==71&&word(e+0x17b4)==power&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc)&&
    death_half(e+0x54a)==(counter?71u:71u-power)&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 free(saved);
 printf("PASS EM00 idle 20CD00 Square power%u: rank2 probe, MT, retry, stale bindings\n",power);
 return 0;
}
