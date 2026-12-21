#include "game_enemy_damage.h"
#include "game_hitarea_internal.h"
static unsigned r202_attack_mirror,r202_attack_hp,r202_attack_early;
static void r202_attack_contact(gh_enemy_actor *enemy,const gh_title_player_view *player,
 const gh_object_opacity_environment *opacity,const gh_cloth_step_bindings *cloth,
 gh_player_shared_vector *pivot,const gh_player_target_bindings *targets,
 const gh_enemy_actor_bindings *b,const void *elf,size_t elf_size)
{
 gh_actor_motion *m=&enemy->motion.motion;uint8_t *p=enemy->entry.object.view.bytes;uint32_t pc=0;
 gh_effect_create_bindings impact=*b->spawn_effect;impact.model=m->b.model;
 /* The actual initial Move and frame-zero EST have already completed. */
 for(unsigned tick=0;tick<12&&!r202_attack_early&&!(r202_opening_half(p+0x3ac)&0x800u);++tick){
  gh_enemy202_move move={0};C(!gh_enemy202_move_bind_impact(&move,&impact)&&!gh_enemy202_move_bind_opacity(&move,opacity)&&
   !gh_enemy204_move_bind_springs(&move,cloth,pivot)&&!gh_enemy202_move_bind_targets(&move,targets));
  const gh_actor_motion_status e=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
  if(e)fprintf(stderr,"attack contact tick%u e%u pc%X\n",tick,e,move.frontier);C(!e&&move.original_returned);
 }
 const unsigned action=r202_melee_case==4?0x16:0x15;const size_t row=action==0x16?0x19bc:0x19e0,seq=action==0x16?0x19c4:0x19e4;
 C(word(p+0x2f4)==(0x10000u|action<<8)&&r202_opening_half(p+0x3ac)==(r202_attack_early?0:0x800)&&gh_actor_motion_bound_r202_melee(m,action));
 C(m->motion.offset==word(m->b.resource+row)&&m->sequence_offset==word(m->b.resource+seq)&&m->flags==2*r202_attack_mirror);
 const uint16_t hp=(uint16_t)r202_attack_hp,pl_hp=51;memcpy(p+0x54a,&hp,2);memcpy(player->bytes+0x54a,&pl_hp,2);
 {const uint16_t kind=0x100;memcpy(player->bytes+0x2fe,&kind,2);}
 put(player->bytes+0x2f4,0x10b00);put(player->bytes+0x5fc,0);put(p+0x54c,0);put(p+0x770,0);put(p+0x1734,0);put(p+0x1740,0);put(p+0x17cc,0);
 p[0x17b9]=p[0x17ba]=p[0x17bc]=p[0x17bd]=2;p[0x17bb]=1;
 gh_hitarea_object *body=&enemy->hitareas.units[0];b->entry.init->hitarea_native->last_hit_actors[body->index]=(gh_title_player_view*)player;
 put(body->bytes+0x40,0);put(body->bytes+0x44,0x70064);put(body->bytes+0x4c,3);put(body->bytes+0x60,3);
 const gh_game_mt before=b->entry.init->random;uint8_t *save=malloc(enemy->entry.object.view.size);C(save);memcpy(save,p,enemy->entry.object.view.size);
 const size_t candidate=m->original_call.candidate_offset;const uint64_t generation=enemy->entry.resource.source.generation;
 for(unsigned bad=0;bad<13;++bad){
  if(!bad)m->original_call.candidate_offset+=4;if(bad==1)--enemy->entry.resource.source.generation;
  if(bad==2)put(p+0x1740,0x3f800000);if(bad==3)put(p+0x1734,0x3f800000);
  if(bad==4)put(p+0x16d0,word(p+0x16d0)|0x800000);if(bad==5)put(p+0x16d0,word(p+0x16d0)|0x40000);
  if(bad==6)put(p+0x16d4,word(p+0x16d4)|0x40);if(bad==7)p[0x3ac]|=4;
  if(bad==8)p[0x3ad]|=1;if(bad==9)p[0x17bc]=1;if(bad==10)p[0x2f6]=0;
  if(bad==11)put(body->bytes+0x4c,4);if(bad==12)p[0x17c3]^=1;
  const uint32_t life=word(p+0x548);gh_enemy202_hit_call denied={0};
  C(gh_enemy202_hit_0020a178(&denied,enemy,player,1,&pc)!=GH_ACTOR_MOTION_OK&&denied.phase==0&&word(p+0x548)==life&&!memcmp(&before,&b->entry.init->random,sizeof(before)));
  memcpy(p,save,enemy->entry.object.view.size);m->original_call.candidate_offset=candidate;enemy->entry.resource.source.generation=generation;put(body->bytes+0x4c,3);
 }
 free(save);gh_enemy202_hit_call hit={0};gh_actor_motion_status e=gh_enemy202_hit_0020a178(&hit,enemy,player,1,&pc);
 fprintf(stderr,"R202 attack Square mirror%u before%u e%u pc%X state%X flags%X sample%X\n",r202_attack_mirror,r202_attack_hp,e,pc,word(p+0x2f4),r202_opening_half(p+0x3ac),word(p+0x430));
 const unsigned after=r202_attack_hp>3?r202_attack_hp-3:0;gh_game_mt expected_take=before;
 if(after){uint32_t probe=0,threshold=0;C(!gh_game_mt_next_0030f348(&expected_take,&probe)&&(probe&31u)!=3&&
  !gh_game_mt_next_0030f348(&expected_take,&threshold)&&((threshold&3u)+5u)>p[0x17bf]);}
 C(!e&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==(after?1u:2u)&&r202_opening_half(p+0x54a)==after&&
  word(p+0x17ac)==r202_attack_hp&&word(p+0x17b4)==3&&!memcmp(&expected_take,&b->entry.init->random,sizeof(expected_take)));
 C(!gh_enemy202_hit_0020a178(&hit,enemy,player,1,&pc)&&word(p+0x17ac)==r202_attack_hp&&r202_opening_half(p+0x54a)==after);
 const uint32_t stun=word(p+0x5b4);put(p+0x17b4,4);C(gh_enemy202_hit_stun_0028ed28(enemy,&pc)!=GH_ACTOR_MOTION_OK&&word(p+0x5b4)==stun);
 put(p+0x17b4,3);C(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(p+0x5b4)>stun&&!memcmp(&expected_take,&b->entry.init->random,sizeof(expected_take)));
 /* The native caller advances from reacted Take to its impact component. */
 hit.phase=9;C(!gh_enemy202_impact_00271810(&hit,enemy,player,&pc)&&hit.phase==10&&hit.impact.bank==0x58&&hit.impact.index==0x10);
 C(word(p+0x17ac)==r202_attack_hp&&word(p+0x17b4)==3&&r202_opening_half(p+0x54a)==after);
 fprintf(stderr,"PASS R202 issued attack Square %s mirror%u /13 admission negatives/retained C1 ledger/stun+impact/original0or2TakeMT\n",after?"live":"lethal",r202_attack_mirror);
}
