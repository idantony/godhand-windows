#include "game_enemy_damage.h"
#include "game_hitarea_internal.h"
/* qa10034/10046: actual app12 partners retain the completed own walk C1
 * when Give07 interrupts 1500/2B00 or 10600. Keep the real EM1C shield. */
static void verify_r203_pair_death(gh_enemy_ems_live live[2],gh_title_player_view *player)
{
 const uint32_t action=word(player->bytes+0x2f4),kind=word(player->bytes+0x2fe);
 put(player->bytes+0x2f4,0x10b00);put(player->bytes+0x2fe,(kind&0xffff0000u)|0x100u);
 for(unsigned who=0;who<2;who++){
  gh_enemy_actor *e=live[who].enemy202;gh_actor_motion *m=&e->motion.motion;
  gh_game_init_state *init=e->entry.b.init;gh_hitarea_object *body=&e->hitareas.units[0];
  uint8_t *p=e->entry.object.view.bytes,*raw=malloc(e->entry.object.view.size),take[0x64],heat[sizeof(init->heat)];
  C(raw&&body->size>=sizeof(take)&&init->hitarea_native);
  const gh_actor_motion motion=*m;const gh_game_mt mt=init->random;
  gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*old_source=*source;
  memcpy(raw,p,e->entry.object.view.size);memcpy(take,body->bytes,sizeof(take));memcpy(heat,init->heat,sizeof(heat));
  C(who?gh_actor_motion_r203_em1c_binding(&m->b):gh_actor_motion_r203_em08_binding(&m->b));
  C(e->entry.request.entry_number==who+1&&e->entry.initialize.model.occurrence==(who?0:1));
  const size_t walk=who?0x10c0:0x1578,death=who?0x1338:0x1760;
  put(p+0x2f4,0x1300);p[0x17c3]=0;
  gh_actor_motion_call bind={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(m->b.resource+walk),word(m->b.resource+walk+4),0,10,0,1));
  C(!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete&&m->original_call.complete&&m->original_call.release_previous);
  /* The completed real C1 is tested before its first footstep cue; sound
   * providers are independent of this damage/ledger regression. */
  {int ended=0;uint32_t pc=0;C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);}
  C(m->sequence_time==0&&!(word(p+0x3ac)&65535u)&&!m->sequence_pending&&!m->step_stage);
  const gh_actor_motion walk_motion=*m;uint8_t *walk_raw=malloc(e->entry.object.view.size);C(walk_raw);memcpy(walk_raw,p,e->entry.object.view.size);
  for(unsigned state=0;state<(who?1u:3u);state++)for(unsigned trial=0;trial<(state==2?17u:13u);trial++){
   memcpy(p,walk_raw,e->entry.object.view.size);*m=walk_motion;memcpy(init->heat,heat,sizeof(heat));init->random=mt;*source=player;
   put(body->bytes+0x40,0);put(body->bytes+0x44,0x70064);put(body->bytes+0x4c,3);put(body->bytes+0x60,3);
   const unsigned hp=trial==12?3:1;put(p+0x548,(hp<<16)|(word(raw+0x548)&65535u));
   /* s136: the original 213A58 walk is interrupted at sample 6,
    * before the pending attack selector has replaced its own MD2 C1. */
   if (state == 2) {
     C(!who && m->b.resource_bytes == 3746112 && word(m->b.resource + 0x1578) == 0x27d780 &&
       word(m->b.resource + 0x157c) == 0x27ea80);
     put(p + 0x2f4, 0x10600);
     for (unsigned frame = 1; frame < 6; frame++) {
       int ended = 0;
       uint32_t step_pc = 0;
       C(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &step_pc) && !ended);
     }
     C(m->sequence_time == 5 && word(p + 0x430) == 0x40c00000u && !m->step_stage && !m->sequence_stage &&
       !m->sequence_pending && !memcmp(&mt, &init->random, sizeof(mt)));
   }
   put(p + 0x2f4, who ? 0x10600 : state == 2 ? 0x10600 : state ? 0x2b00 : 0x1500);
   put(p + 0x54c, 0);
   put(p + 0x760, 0);
   put(p + 0x5a8, 0x3f800000);
   put(p+0x16d0,0x04200402);put(p+0x16d4,0x08001000);
   put(p+0x1740,0);put(p+0x1734,0);put(p+0x17cc,0);put(p+0x5b4,0);
   p[0x17b8]=2;p[0x17b9]=3;p[0x17ba]=0;p[0x17bb]=1;p[0x17bc]=0;p[0x17bd]=2;
   if(trial==0)m->original_call.candidate_offset+=4;
   if(trial==1)m->original_call.complete=0;
   if(trial==2)m->original_call.blend_frames=3;
   if(trial==3)*source=NULL;
   if(trial==4)p[0x17b9]=1;
   if(trial==5)p[0x17c3]=1;
   if(trial==6)put(body->bytes+0x4c,4);
   if(trial==7)put(p+0x17cc,0x3f800000);
   if(trial==8)put(p+0x548,(4u<<16)|(word(raw+0x548)&65535u));
   if(trial==9)put(p+0x1644,word(p+0x1644)^8u);
   if (trial == 13)
     put(p + 0x2f4, 0x20600); /* unproved stride phase */
   if (trial == 14)
     m->sequence_time = (float)m->motion.frames; /* no live source sample */
   if (trial == 15)
     m->b.resource_bytes--; /* registered resource extent must agree */
   if (trial == 16)
     put(p + 0x3ac, word(p + 0x3ac) | 0x100u); /* not this empty SEQ */
   gh_enemy_held_weapon *held=e->timers.held;
   if(trial==10){if(who)e->timers.held=NULL;else put(p+0x564,0x20b);}
   const uint32_t hp_before=word(p+0x548);gh_enemy202_hit_call hit={0};uint32_t pc=0;
   const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,e,player,1,&pc);
   e->timers.held=held;
   if (trial < 11 || trial >= 13) {
     C(status && pc == 0x20a178 && !hit.phase && word(p + 0x548) == hp_before &&
       !memcmp(&mt, &init->random, sizeof(mt)) && !memcmp(heat, init->heat, sizeof(heat)));
     continue;
   }
   C(!status&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==2&&!(word(p+0x548)>>16)&&word(p+0x17ac)==hp&&word(p+0x17b4)==3&&!memcmp(&mt,&init->random,sizeof(mt)));
   C(!gh_enemy202_hit_stun_0028ed28(e,&pc)&&word(p+0x5b4)==10&&word(p+0x5b8)==0x42b40000);
   C(gh_actor_motion_r203_partner_lethal(p));
   for(unsigned row=0;row<2;row++)for(unsigned mirror=0;mirror<2;mirror++){
    p[0x17c3]=(uint8_t)mirror;const size_t mot=word(m->b.resource+death+8*row),seq=word(m->b.resource+death+8*row+4);
    C(gh_actor_motion_parameters_supported(&m->b,mot,seq,0,5,2*mirror));
    C(!gh_actor_motion_parameters_supported(&m->b,mot,seq+4,0,5,2*mirror));
    C(!gh_actor_motion_parameters_supported(&m->b,mot,seq,0,5,2*(1-mirror)));
    C(!gh_actor_motion_parameters_supported(&m->b,mot,seq,0,3,2*mirror));
    C(!gh_actor_motion_parameters_supported(&m->b,mot,seq,0x3f800000,5,2*mirror));
    put(p+0x17ac,0);C(!gh_actor_motion_parameters_supported(&m->b,mot,seq,0,5,2*mirror));put(p+0x17ac,hp);
    put(p+0x17b4,4);C(!gh_actor_motion_parameters_supported(&m->b,mot,seq,0,5,2*mirror));put(p+0x17b4,3);
    put(p+0x17ac,4);C(!gh_actor_motion_parameters_supported(&m->b,mot,seq,0,5,2*mirror));put(p+0x17ac,hp);
    put(p+0x548,word(p+0x548)|0x10000u);C(!gh_actor_motion_parameters_supported(&m->b,mot,seq,0,5,2*mirror));put(p+0x548,word(p+0x548)&65535u);
    p[0x2f6]=2;C(!gh_actor_motion_parameters_supported(&m->b,mot,seq,0,5,2*mirror));p[0x2f6]=0;
    const uint32_t placement=word(p+0x1644);put(p+0x1644,placement^8u);C(!gh_actor_motion_parameters_supported(&m->b,mot,seq,0,5,2*mirror));put(p+0x1644,placement);
    const gh_actor_motion source_motion=*m;uint8_t *post=malloc(e->entry.object.view.size);C(post);memcpy(post,p,e->entry.object.view.size);
    gh_actor_motion_call dying={0};C(!gh_actor_motion_call_open_parameters_002a8578(&dying,m,&m->b,mot,seq,0,5,(uint16_t)(2*mirror),1));
    C(!gh_actor_motion_call_step_002a8578(&dying)&&dying.complete&&m->original_call.complete&&m->original_call.motion_offset==mot&&m->original_call.candidate_offset==seq&&m->original_call.blend_frames==5&&m->original_call.flags==2*mirror&&m->original_call.release_previous);
    *m=source_motion;memcpy(p,post,e->entry.object.view.size);free(post);
   }
   p[0x17c3]=0;hit.phase=9;C(!gh_enemy202_impact_00271810(&hit,e,player,&pc)&&hit.phase==10&&hit.impact.bank==0x58&&hit.impact.index==0x10);
  }
  memcpy(p,raw,e->entry.object.view.size);*m=motion;memcpy(body->bytes,take,sizeof(take));memcpy(init->heat,heat,sizeof(heat));init->random=mt;*source=old_source;free(walk_raw);free(raw);
 }
 put(player->bytes+0x2f4,action);put(player->bytes+0x2fe,kind);
 puts(
     "PASS R203 real arrived EM08/EM1C walk C1 Give07 HP1+3 lethal/EM08 original MD2 stride sample6/MTstable/shield/11 admission negatives+4 stride negatives/own two completed death C1 pairs/both mirrors/ledger and parameter refusals/impact");
}
