/* Continue the actual 23AFD8 guard bound by the front-counter fixture. */
static int check_md2_guard_retake(gh_enemy_actor *enemy,gh_game_title_player *player,arena_front_probe *probe,
 const gh_object_opacity_environment *opacity)
{
 gh_enemy_entry *entry=&enemy->entry;gh_game_init_state *init=entry->b.init;
 gh_actor_motion *m=&enemy->motion.motion;
 uint8_t *p=entry->object.view.bytes;
 const void *elf=entry->b.boot_elf;const size_t size=entry->b.boot_elf_bytes;
 uint32_t pc=0;
 CHECK(m->motion.offset==0x3b2980&&m->sequence_offset==0x3b3a40);
 for(unsigned i=0;i<16;i++){
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x20fa64,.player_aux_698_known=1};
  CHECK(!gh_enemy202_move_bind_opacity(&move,opacity));
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,size);
  CHECK(!status&&move.original_returned&&move.pending_ai_pc==0x23afd8);
 }
 CHECK(word(p+0x16d0)==0x04202402&&word(p+0x430)==0x41880000&&word(p+0x2f4)==0x01016900&&!word(p+0x3ac));
 memcpy(player->view.bytes+0x2f4,&(uint32_t){0x0b00},4);
 memcpy(player->view.bytes+0x5e8,&(uint32_t){10},4);
 /* Reuse the observed actor and player geometry, facing and remaining timer. */
 memset(p+0x54c,0,4);
 memcpy(p+0x760,&(uint32_t){1013814784},4);memcpy(p+0x104,&(uint32_t){1073292602},4);
 memcpy(entry->object.view.alias_f0,(uint32_t[]){1099514918,1023546272,3267111334u},12);
 memcpy(player->view.alias_f0,(uint32_t[]){1100169407,1023546272,3267173137u},12);
 memcpy(p+0x173c,&(uint32_t){0x41872e50},4);
 const gh_object_view r=entry->resource;const gh_actor_motion active=*m;
 uint8_t *snapshot=malloc(entry->object.view.size);
 CHECK(snapshot);memcpy(snapshot,p,entry->object.view.size);
 probe->calls=0;
 for(unsigned trial=0;trial<15;trial++){
  memcpy(p,snapshot,entry->object.view.size);*m=active;entry->resource=r;
  memcpy(p+0x54a,&(uint16_t){118},2);
  gh_enemy202_hit_call pending={.phase=3};gh_game_mt before=init->random;
  if(!trial)entry->resource.source.generation++;
  if(trial==1)m->original_call.release_previous=0;
  if(trial==2)m->motion.offset=m->original_call.motion_offset=word(r.bytes+0xb7c);
  if(trial==3)m->sequence_offset=m->original_call.candidate_offset=word(r.bytes+0xb80);
  if(trial==4)m->b.borrowed_resource_snapshot_known=1;
  if(trial==5)m->blend_frames=m->original_call.blend_frames=2;
  if(trial==6)p[0x17ac]++;
  if(trial==7)p[0x17b4]++;
  if(trial==8)p[0x17bc]=1;
  if(trial==9)p[0x2f7]=0;
  if(trial==10)p[0x17c3]=1;
  if(trial==11)memcpy(p+0x760,&(float){2},4);
  if(trial==12)memcpy(p+0x104,&(float){-1},4);
  if(trial==13)pending.counter.phase=2;
  if(trial==14)memset(p+0x173c,0,4);
  gh_actor_motion_status rejected=gh_enemy202_hit_0020a178(&pending,enemy,&player->view,2,&pc);
  if(trial<14){
   if(trial==11||trial==12)CHECK(pc==0x20b394);
   CHECK(rejected&&pc&&pending.phase==3&&(word(p+0x548)>>16)==118);
  }else CHECK(!rejected&&pending.phase==5&&pending.reacted&&word(p+0x2f4)==0x6f00&&(word(p+0x548)>>16)==122);
  CHECK(!probe->calls&&!memcmp(&before,&init->random,sizeof(before)));
 }
 memcpy(p,snapshot,entry->object.view.size);free(snapshot);*m=active;entry->resource=r;
 gh_enemy202_hit_call call={0};gh_game_mt expected=init->random;
 gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc);
 CHECK(status==GH_ACTOR_MOTION_CALLEE&&pc==0x2cba48&&probe->calls==1&&
    word(p+0x2f4)==0x01006900&&word(p+0x17ac)==122&&word(p+0x17b4)==4&&(word(p+0x548)>>16)==122&&
    !memcmp(&expected,&init->random,sizeof(expected)));
 CHECK(word(p+0x173c)==0x41872e50u&&!call.reacted);
 for(unsigned bad=0;bad<8;bad++){
  const gh_enemy202_hit_call paused=call;
  if(!bad)entry->resource.source.generation++;
  if(bad==1)m->original_call.release_previous=0;
  if(bad==2)call.counter.sound.program++;
  if(bad==3)call.counter.resource.source.generation++;
  if(bad==4)call.counter.owner=NULL;
  if(bad==5)p[0x54a]--;
  if(bad==6)enemy->hitareas.units[0].bytes[0x4c]++;
  CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player->view,bad==7?1:2,&pc)&&pc==0x274238&&
     probe->calls==1&&!memcmp(&expected,&init->random,sizeof(expected)));
  if(bad==5)p[0x54a]++;
  if(bad==6)enemy->hitareas.units[0].bytes[0x4c]--;
  call=paused;entry->resource=r;*m=active;
 }
 uint32_t reset=0;
 CHECK(!gh_game_mt_next_0030f348(&expected,&reset));
 CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc)&&call.phase==5&&
    probe->calls==2&&p[0x17bf]==reset%3&&!memcmp(&expected,&init->random,sizeof(expected)));
 CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc)&&probe->calls==2&&
    word(p+0x173c)==0x41872e50u&&word(p+0x17c4)==UINT32_MAX&&!(word(p+0x17c8)&0xffffu)&&
    !memcmp(&expected,&init->random,sizeof(expected)));
 puts("PASS R103 MD2 B74 rank2 retake, 20B1B0 one reset, 20B1E8 expiry, 14 entry and 8 retry refusals");
 return 0;
}
