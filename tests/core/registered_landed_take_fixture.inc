static gh_actor_motion_status r103_md2_release(void *context,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *pc)
{
 gh_game_effects *effects=context;
 const gh_effect_release_bindings storage={.effects=effects,.esp=effects->esp_storage,
  .esp_bytes=effects->esp_storage_bytes,.emitters=effects->emitter_storage,
  .emitter_bytes=effects->emitter_storage_bytes,
  .actor_match=gh_effect_create_actor_match,.context=effects};
 unsigned slot;
 return gh_game_effect_release_00306200(&storage,actor,kind,mode,pc,&slot)?
  GH_ACTOR_MOTION_CALLEE:GH_ACTOR_MOTION_OK;
}

/* Give12 can reach both the 25EE6C MD2 pair and the 25EE1C..60
 * ordinary pair after the recipient has already reached zero HP. */
static int check_registered_landed_take(gh_enemy_ems *owner,gh_game_init_state *init,unsigned stamp,size_t row)
{
 gh_game_title_player *actor=NULL;gh_enemy_ems_live live={0};uint32_t handle,pc=0;
 CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
  !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;gh_actor_motion *m=&enemy->motion.motion;
 const gh_object_view resource=entry->resource;const gh_actor_motion original=*m;
 const gh_actor_motion *old_owner=live.model->motion_owner;
 gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t packet[0x64];memcpy(packet,body->bytes,sizeof(packet));
 gh_title_player_view *old_source=init->hitarea_native->last_hit_actors[body->index];
 const size_t n=actor->view.size;uint8_t *p=actor->view.bytes,*saved=malloc(n),*bound=malloc(n),*before=malloc(n);
 uint8_t *parts=malloc((size_t)live.model->part_count*0x220),*save=malloc(entry->b.save.size);
 CHECK(saved&&bound&&before&&parts&&save&&entry->b.save.bytes);
 memcpy(saved,p,n);memcpy(save,entry->b.save.bytes,entry->b.save.size);
 for(unsigned i=0;i<live.model->part_count;i++)memcpy(parts+i*0x220,live.model->parts[i].bytes,0x220);
 const gh_game_mt random=init->random;const uint8_t count=init->enemies[0x53e];
 uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));CHECK(!heat[0x10]);
 const int street=entry->b.work->room==0x101;
 if(street)CHECK(entry->request.dependency_kind==0x200&&!entry->initialize.model.occurrence&&row>=0x380);
 const int md2=!street&&(stamp==4||stamp==5);
 const int back=md2?row==0xb44:row>=0x380;
 m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
 memcpy(p+0x2f4,&(uint32_t){0x0102},4);memset(p+0x54a,0,6);
 memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
 memcpy(p+0x1644,&(uint32_t){0x04000000},4);
 p[0x17b9]=street||stamp<4;p[0x17ba]=p[0x17bc]=!md2;p[0x17c3]=0;p[0x17bb]=p[0x17bd]=1;
 memset(p+0x17a4,0,12);memcpy(p+0x17b4,&(uint32_t){12},4);
 memcpy(p+0x17cc,&(uint32_t){stamp==5?0xbea2cc80u:0},4);
 memset(p+0x1734,0,4);memset(p+0x1740,0,4);memset(p+0x6ec,0,4);
 gh_actor_motion_call bind={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(resource.bytes+row),
  word(resource.bytes+row+4),0,5,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 p[0x2f6]=1;memcpy(p+0x430,&(float){md2?(back?14:17):15},4);memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
 int ended;
 CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
  word(p+0x430)==(md2?(back?0x41700000u:0x41900000u):0x41800000u)&&(word(p+0x3ac)&0xffffu)==(back?0x208u:8u));
 if(!street&&row==0x388)CHECK(m->motion.offset==0x234980&&m->sequence_offset==0x2367c0);
 memcpy(bound,p,n);const gh_actor_motion issued=*m;
 gh_title_player_view player;uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x00010b00},4);memcpy(raw+0x5e8,&(uint32_t){29},4);
 init->hitarea_native->last_hit_actors[body->index]=&player;
 memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x46,&(uint16_t){0x12},2);memcpy(body->bytes+0x44,&(uint16_t){10},2);
 memcpy(body->bytes+0x60,&(uint32_t){3},4);
 unsigned seeds[2]={0};
 for(unsigned seed=1;seed<=1024&&(!seeds[0]||!seeds[1]);seed++){
  gh_game_mt candidate;uint32_t draw;
  gh_game_mt_seed_0030f2b0(&candidate,seed);CHECK(!gh_game_mt_next_0030f348(&candidate,&draw));
  seeds[!(draw&7u)]=seed;
 }
 CHECK(seeds[0]&&seeds[1]);
 /* Rank one for ordinary actors uses the existing broad SEQ8 branch.
  * MD2, the arena MD1 back landing and street MD0 take a second roll at rank three. */
 const int arena_back=!street&&back&&entry->request.dependency_kind==0x203;
 const unsigned maximum=street?5u:md2||arena_back?3u:2u;
 for(unsigned rank=maximum;rank;rank--)for(unsigned trial=0;trial<(md2?19:street||rank>=2?14:2);trial++){
  if(street&&rank==1&&trial>=2)continue;
  memcpy(p,bound,n);*m=issued;entry->resource=resource;
  memcpy(body->bytes+0x4c,&(uint32_t){trial==10?11:12},4);
  if(street||arena_back)memcpy(p+0x17ac,&(uint32_t){trial==1?2:0},4);
  if(trial==2)m->original_call.release_previous=0;
  if(trial==3)m->original_call.blend_frames=m->blend_frames=3;
  if(trial==4)m->sequence_offset=m->original_call.candidate_offset=word(resource.bytes+(md2?(back?0xb40:0xb48):(back?0x374:0x384)));
  if(trial==5)++entry->resource.source.generation;
  if(trial==6)p[0x2f7]=1;
  if(trial==7)p[0x3ad]^=2;
  if(trial==8)m->b.borrowed_resource_handle=1;
  if(trial==9)p[0x16d0]^=0x80;
  if(trial==11)p[0x16d4]|=0x40;
  if(trial==12)p[0x17c3]=1;
  if(trial>=14){
   p[0x16d0]|=0x80;memcpy(p+0x17ac,&(uint32_t){4},4);
   memcpy(p+0x17cc,&(uint32_t){trial==16?0x7fc00000u:0x41200000u},4);
   if(trial==17)m->sequence_time+=1;
   if(trial==18)p[0x16d0]|=0x20;
  }
  memcpy(before,p,n);
  gh_game_mt_seed_0030f2b0(&init->random,seeds[trial==1||trial==15]);
  gh_game_mt expected=init->random;uint32_t draw;gh_enemy202_hit_call hit={0};
  gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,&player,trial==13?maximum+1:rank,&pc);
  if(trial>=2&&trial!=14&&trial!=15){
   if(!status||!pc||hit.phase)fprintf(stderr,"landed stamp%u row%zX rank%u invalid trial%u pc%X phase%u\n",
    stamp,row,rank,trial,pc,hit.phase);
   CHECK(status&&pc&&!hit.phase&&!memcmp(p,before,n)&&!memcmp(&expected,&init->random,sizeof(expected)));
  }else{
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   if(rank>=3)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   if(status)fprintf(stderr,"arena corpse stamp%u row%zX rank%u pc%08X phase%u\n",stamp,row,rank,pc,hit.phase);
   CHECK(!status&&!pc&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==0x0701&&!(word(p+0x548)>>16)&&
    !word(p+0x17ac)&&word(p+0x17b4)==12&&word(p+0x17a4)==12&&word(p+0x17a8)==12&&
    !memcmp(&expected,&init->random,sizeof(expected)));
   memcpy(before,p,n);CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&
    !memcmp(p,before,n)&&!memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&
    !memcmp(&expected,&init->random,sizeof(expected)));
   hit.phase=9;for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&hit.phase==10&&
    hit.impact.bank==0x58&&hit.impact.index==0x10&&!memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(!gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
  CHECK(init->enemies[0x53e]==count&&word(p+0x1644)==0x04000000&&
   !memcmp(heat,init->heat,sizeof(heat))&&!memcmp(save,entry->b.save.bytes,entry->b.save.size));
 }
 memcpy(p,saved,n);*m=original;entry->resource=resource;live.model->motion_owner=old_owner;
 memcpy(body->bytes,packet,sizeof(packet));init->hitarea_native->last_hit_actors[body->index]=old_source;init->random=random;
 for(unsigned i=0;i<live.model->part_count;i++)memcpy(live.model->parts[i].bytes,parts+i*0x220,0x220);
 free(save);free(parts);free(before);free(bound);free(saved);
 printf("PASS R%X landed stamp%u row%zX ranks1-%u zero HP restart0701, MT, retry and %d refusals\n",entry->b.work->room,stamp,row,maximum,md2?15:12);
 return 0;
}
