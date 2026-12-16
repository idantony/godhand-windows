#include "game_actor_motion_step.h"

/* Continue the actual registered Give49 producer after the player collision.
 * The four ranked probes also distinguish the pre-roll and post-roll tests
 * of the typed +6EC at 23E5E8 and 23DCF4. */
static int check_attached_deflect_choice(gh_enemy_actor *enemy,gh_title_player_view *player,
 gh_enemy_weapon_init *held,const uint8_t *elf,size_t elf_size)
{
 gh_game_init_state *init=enemy->entry.b.init;
 uint8_t *p=enemy->entry.object.view.bytes;
 gh_actor_motion *m=&enemy->motion.motion;
 const gh_game_mt saved=init->random;
 const gh_object_view resource=enemy->entry.resource,attachment=held->weapon->resource;
 CHECK(gh_actor_motion_bound_deflect(m,0x3bc)&&word(p+0x2f4)==0x16f00);
 for(unsigned i=0;i<12&&!(word(p+0x3ac)&0x10);i++){
  int ended=0;uint32_t pc=0;
  CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
 }
 CHECK(m->sequence_time==10&&word(p+0x430)==0x41300000u&&(uint16_t)word(p+0x3ac)==0x10);
 const gh_actor_motion motion=*m;
 gh_game_mt stream,kick;
 gh_game_mt_seed_0030f2b0(&stream,0xd8a9523du);
 for(unsigned i=0;i<13*624+101;i++){
  uint32_t draw;
  if(i==11*624+623)kick=stream;
  CHECK(!gh_game_mt_next_0030f348(&stream,&draw));
 }
 CHECK(kick.index==623&&kick.words[0]==3965952763u&&stream.index==101&&stream.words[0]==2049322959u);
 const struct {unsigned seed,draws,state;} cases[]={
  {0,1,0x4700},{0,1,0x4700},{1,1,0x4700},{1,4,0x1600},{3,3,0x4700},{4,2,0x01000a00},{10,4,0x1600}};
 for(unsigned i=0;i<sizeof(cases)/sizeof(*cases);i++){
  const uint16_t score=i<3?0:1000;
  memcpy(enemy->entry.b.save.bytes+0x1c,&score,2);
  gh_game_mt start=i?stream:kick;
  if(cases[i].seed)gh_game_mt_seed_0030f2b0(&start,cases[i].seed);
  gh_game_mt expected=start;uint32_t draw;
  for(unsigned j=0;j<cases[i].draws;j++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  if(i<2)CHECK(draw==(i?585572540u:2845346192u));
  for(unsigned bad=0;bad<(i?1u:14u);bad++){
   init->random=start;*m=motion;enemy->entry.resource=resource;held->weapon->resource=attachment;
   held->attach_stage=5;held->parent=&enemy->entry.object.view;
   memcpy(p+0x548,&(uint32_t){((i?57u:65u)<<16)|74},4);
   memcpy(p+0x2f4,&(uint32_t){0x16f00},4);memcpy(p+0x16d0,&(uint32_t){0x04200402},4);
   memcpy(p+0x16d4,&(uint32_t){0x08000000},4);p[0x17b9]=held->weapon->kind==0x363?0:1;
   memcpy(p+0x618,&(uint32_t){i?1076333352u:1069223156u},4);
   memcpy(p+0x760,&(uint32_t){i?1025496576u:1029378688u},4);
   memcpy(p+0x16dc,&(uint32_t){99},4);memcpy(p+0x16e0,&(uint32_t){75},4);
   memcpy(p+0x17ca,&(uint16_t){7},2);memcpy(p+0x1704,&(uint32_t){0x7fc00000},4);
   memset(p+0x5f0,0,4);memset(p+0x6ec,0,4);memcpy(p+0x3ac,&(uint16_t){0x10},2);
   switch(bad){
    case 1:held->attach_stage=4;break;
    case 2:held->parent=player;break;
    case 3:held->weapon->resource.source.generation++;break;
    case 4:enemy->entry.resource.source.generation++;break;
    case 5:m->original_call.release_previous=0;break;
    case 6:m->original_call.candidate_offset++;break;
    case 7:m->b.borrowed_resource_handle=1;break;
    case 8:m->sequence_time=9;break;
    case 9:p[0x3ac]=0;break;
    case 10:p[0x17b9]=2;break;
    case 11:p[0x6ec]=1;break;
    case 12:enemy->timers.room_weapon_stage=1;break;
    case 13:m->step_stage=1;break;
   }
   gh_enemy202_move move={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x23d7d0,.substate67_stage=107};
   uint8_t pose[0x20];memcpy(pose,p+0x100,sizeof(pose));
   for(unsigned retry=0;retry<2;retry++){
    gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
    if(!bad&&move.frontier!=0x26ea50)
      fprintf(stderr,"OM%X decision case%u pc%08X stage%u state%08X mt%u/%u\n",held->weapon->kind,i,move.frontier,move.substate67_stage,word(p+0x2f4),init->random.index,expected.index);
    CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&word(p+0x16e0)==75&&!memcmp(pose,p+0x100,sizeof(pose)));
    if(bad)CHECK(word(p+0x2f4)==0x16f00&&word(p+0x16dc)==99&&(uint16_t)word(p+0x17ca)==7&&
       !memcmp(&start,&init->random,sizeof(start)));
    else CHECK(move.frontier==0x26ea50&&move.substate67_phase==0x6f&&move.substate67_stage==5&&
       word(p+0x2f4)==cases[i].state&&!word(p+0x16dc)&&(uint16_t)word(p+0x17ca)==30&&
       !memcmp(&expected,&init->random,sizeof(expected)));
   }
   enemy->timers.room_weapon_stage=0;
  }
 }
 init->random=saved;
 printf("PASS registered MD%u OM%X deflect, SEQ10, both rank1 snapshots to 4700 with one MT, rank2 branches, rejected owners and paused tails\n",
    enemy->entry.initialize.model.occurrence,held->weapon->kind);
 return 0;
}
