#include "game_hitarea_internal.h"
static uint16_t r400_take_half(const void *p){uint16_t v;memcpy(&v,p,2);return v;}
/* Called only after the real stamp0 EMS Init and native 13F0 C1/sample. */
static void check_r400_wait_give07(gh_enemy_actor *a,gh_title_player_view *player)
{
 gh_game_init_state *init=a->entry.b.init;gh_hitarea_object *body=&a->hitareas.units[0];
 uint8_t *p=a->entry.object.view.bytes;
 const gh_enemy_actor saved=*a;gh_game_init_state *old_init=malloc(sizeof(*init));
 uint8_t *raw=malloc(a->entry.object.view.size),*hitbytes=malloc(body->size),*pl=malloc(player->size);
 C(old_init&&raw&&hitbytes&&pl&&init->hitarea_native);
 *old_init=*init;memcpy(raw,p,a->entry.object.view.size);memcpy(hitbytes,body->bytes,body->size);memcpy(pl,player->bytes,player->size);
 gh_title_player_view *old_source=init->hitarea_native->last_hit_actors[body->index];
 for(unsigned sample=0;sample<6;sample++){
  *a=saved;*init=*old_init;memcpy(p,raw,a->entry.object.view.size);memcpy(body->bytes,hitbytes,body->size);memcpy(player->bytes,pl,player->size);
  const unsigned hp=sample<3?sample+1:sample==3?148:4;
  put(p+0x54c,0); /* Contact after the original Init invulnerability expires. */
  uint16_t life=(uint16_t)hp;memcpy(p+0x54a,&life,2);
  put(player->bytes+0x2f4,0x10b00);put(player->bytes+0x5fc,0);
  const uint16_t kind=0x100;memcpy(player->bytes+0x2fe,&kind,2);
  init->hitarea_native->last_hit_actors[body->index]=player;
  put(body->bytes+0x40,0);put(body->bytes+0x44,0x70064);put(body->bytes+0x4c,3);put(body->bytes+0x60,3);
  if(sample==4)a->entry.resource.source.generation++;
  if(sample==5)a->motion.motion.original_call.release_previous=0;
  gh_enemy202_hit_call hit={0};uint32_t pc=0;const gh_game_mt before=init->random;
  gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,a,player,1,&pc);
  fprintf(stderr,"R400 Give07 sample%u hp%u status%d pc%X phase%u state%X hp%u saved%u power%u\n",sample,hp,status,pc,hit.phase,word(p+0x2f4),r400_take_half(p+0x54a),word(p+0x17ac),word(p+0x17b4));
  if(sample>=4){C(status&&r400_take_half(p+0x54a)==hp&&!memcmp(&before,&init->random,sizeof(before)));continue;}
  C(r400_take_half(p+0x54a)==hp-(hp>3?3:hp)&&word(p+0x17ac)==hp&&word(p+0x17b4)==3);
  C(!status&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==(hp>3?1u:2u));
  if(hp<=3)C(!memcmp(&before,&init->random,sizeof(before)));
  C(!gh_enemy202_hit_0020a178(&hit,a,player,1,&pc));
  const gh_game_mt post=init->random;
  C(!gh_enemy202_hit_stun_0028ed28(a,&pc)&&!memcmp(&post,&init->random,sizeof(post)));
  hit.phase=9;
  C(!gh_enemy202_impact_00271810(&hit,a,player,&pc)&&hit.phase==10&&hit.impact.bank==0x58&&hit.impact.index==0x10);

 }
 *a=saved;*init=*old_init;memcpy(p,raw,a->entry.object.view.size);memcpy(body->bytes,hitbytes,body->size);memcpy(player->bytes,pl,player->size);
 init->hitarea_native->last_hit_actors[body->index]=old_source;
 free(old_init);free(raw);free(hitbytes);free(pl);
 fprintf(stderr,"PASS actual R400 stamp0 MD1 native13F0 Give07 threeHP/148HP debit and death/selector1 continuation, generation+release negatives\n");
}
