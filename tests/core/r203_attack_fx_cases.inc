 {
  const uint16_t saved_heat=(uint16_t)(b->entry.save.bytes[0x1c]|b->entry.save.bytes[0x1d]<<8);unsigned all_types=0;
  for(unsigned member=1;member<=4;member++){
   const unsigned heat=(member&1)?1000:4000,odd=member>=3;uint32_t draw=0;unsigned seed=0;gh_game_mt expected={0};
   do{gh_game_mt_seed_0030f2b0(&expected,++seed);C(!gh_game_mt_next_0030f348(&expected,&draw));}while((draw&1u)!=odd);
   b->entry.save.bytes[0x1c]=(uint8_t)heat;b->entry.save.bytes[0x1d]=(uint8_t)(heat>>8);gh_game_mt_seed_0030f2b0(&init->random,seed);put(p+0x2f4,0x1f00);p[0x17c3]=(member&1)?0:1;
   gh_enemy202_move move={0};C(!gh_enemy202_move_bind_navigation(&move,&nav)&&!gh_enemy202_move_bind_scene_jump(&move,&areas,room)&&!gh_enemy202_move_bind_opacity(&move,&opacity)&&!gh_enemy202_move_bind_impact(&move,&impact));
   gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,a,&player.view,elf,elf_size);if(status)fprintf(stderr,"R2031F member%u e%d pc%X stage%u\n",member,status,move.frontier,move.stage);C(!status&&move.original_returned&&move.death_effect_create.complete&&move.death_effect_create.request.bank==0x63&&move.death_effect_create.request.index==member);
   const unsigned rows=member<=2?5:member==3?13:15;C(move.death_effect_create.count==rows);
   for(unsigned row=0;row<rows;row++)if(!move.death_effect_create.est.bytes[16+row*0x2f0+0x28e])C(!gh_game_mt_next_0030f348(&expected,&draw));
   C(!memcmp(&expected,&init->random,sizeof(expected)));
   unsigned count=0;for(unsigned i=0;i<256;i++){gh_effect_emitter_view v={0};if(!gh_effect_create_emitter_at(effects,i,&v)&&v.actor==&boss->view){C(gh_effect_em00_attack_emitter_is_bound(&v)&&word(v.payload+0x18c)==(member<<16|0x63));count++;}}C(count==rows);
   r203_attack_probe_initializers(&update,model,&all_types);put(p+0x2f4,0);r203_attack_stop_cold(&update,&boss->view);
  }
  C((all_types&((1u<<0x12)|(1u<<0x15)|(1u<<0x18)))==((1u<<0x12)|(1u<<0x15)|(1u<<0x18)));
  for(unsigned heat=0;heat<2;heat++){
   b->entry.save.bytes[0x1c]=(uint8_t)(heat?4000:1000);b->entry.save.bytes[0x1d]=(uint8_t)((heat?4000:1000)>>8);put(p+0x2f4,0x21b00);p[0x17c3]=(uint8_t)heat;
   gh_actor_motion_call swap={0};C(!gh_actor_motion_call_open_parameters_002a8578(&swap,m,&m->b,word(m->b.resource+0x1e20),word(m->b.resource+0x1e20+(heat?8:4)),0,3,heat?2:0,1)&&!gh_actor_motion_call_step_002a8578(&swap));put(p+0x2f4,0x31b00);
   for(unsigned n=0;n<3&&!(p[0x3ae]==2&&(p[0x410]&0x80));n++){int ended=0;C(!gh_actor_motion_step_00157c18(m,*b->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc));}
   const uint8_t*record=gh_effect_registered_r203_evade_record(model,&boss->view);C(record&&record[8]==12&&p[0x3ae]==2);
   const gh_game_mt before=init->random;gh_effect_create_request q={.bank=0x63,.index=12,.actor=&boss->view,.selector=-1};
   const uint8_t second=p[0x3bd];p[0x3bd]^=1;gh_effect_create_call refused={0};C(gh_effect_create_r203_evade_0014fb48(&refused,&q,word(p+0x114),model)==GH_EFFECT_UNSUPPORTED&&!refused.active&&!memcmp(&before,&init->random,sizeof(before)));p[0x3bd]=second;
   gh_game_mt expected=before;for(unsigned k=0;k<2;k++){
    q.bank=k?0x58:0x63;q.index=k?0x23:12;gh_effect_create_call call={0};C(!gh_effect_create_r203_evade_0014fb48(&call,&q,word(p+0x114),model)&&!gh_game_effect_create_00306528(&call,&impact)&&call.complete&&call.count==(k?1u:3u));
    for(unsigned row=0;row<call.count;row++)if(!call.est.bytes[16+row*0x2f0+0x28e]){uint32_t raw;C(!gh_game_mt_next_0030f348(&expected,&raw));}
   }
   C(!memcmp(&expected,&init->random,sizeof(expected)));r203_attack_probe_initializers(&update,model,&all_types);put(p+0x2f4,0);r203_attack_stop_cold(&update,&boss->view);
  }
  b->entry.save.bytes[0x1c]=(uint8_t)saved_heat;b->entry.save.bytes[0x1d]=(uint8_t)(saved_heat>>8);
#include "r203_melee_fx_cases.inc"
  C((all_types&((1u<<0)|(1u<<0x1a)))==((1u<<0)|(1u<<0x1a)));puts("PASS R203 1F63:1..4+1B63:C/58:23 exactSEQ batches/trueemitters/shared12+15+18+00+1A Init/nativeStopDrain/strictESP14provider");
 }
