/* Genuine R104 EntryEm, original C1 and Take. Bounded post-clamp seam. */
#include "r104_retained_drop_fixture.inc"
static void check_r104_square_dead(gh_enemy_actor *enemy,const gh_title_player_view *player,
 const uint8_t *elf,size_t en)
{
 gh_enemy_entry *e=&enemy->entry;gh_actor_motion *m=&enemy->motion.motion;
 gh_game_init_state *init=e->b.init;uint8_t *p=e->object.view.bytes;
 gh_hitarea_object *body=&enemy->hitareas.units[0];const size_t n=e->object.view.size;
 uint8_t *saved=malloc(n),*base=malloc(n),packet[0x64];C(saved&&base&&body->bytes&&body->size>=sizeof(packet));
 memcpy(saved,p,n);memcpy(packet,body->bytes,sizeof(packet));
 gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*old_source=*source;
 const gh_actor_motion old=*m;const gh_object_view resource=e->resource;const gh_game_mt random=init->random;
 wr(p+0x2f4,0x101);r104_wall_put_half(p+0x548,1166);r104_wall_put_half(p+0x54a,0);
 wr(p+0x17ac,1);wr(p+0x17b4,6);p[0x17c3]=0;wr(p+0x16d0,0x24200002);wr(p+0x16d4,0x08001000);
 memset(p+0x16ec,0,4);memset(p+0x17cc,0,4);p[0x17b0]=15;
 wr(body->bytes+0x40,0);wr(body->bytes+0x44,0x00070064);wr(body->bytes+0x4c,3);wr(body->bytes+0x60,3);*source=(gh_title_player_view *)player;
 gh_actor_motion_call call={0};uint32_t pc=0;int ended=0;
 C(!gh_actor_motion_call_open_parameters_002a8578(&call,m,&m->b,rd(resource.bytes+0x19bc),rd(resource.bytes+0x19c4),0,10,0,1)&&
   !gh_actor_motion_call_step_002a8578(&call)&&call.complete);
 wr(p+0x430,0x41d80000);wr(p+0x3a8,0x3f800000);wr(p+0x444,0x3f800000);
 C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
   (rd(p+0x3ac)&0xffffu)==0x900);m->b.sound=NULL;
 memcpy(base,p,n);

 /* Exact producer seam after the actual HP clamp, before20BB40 chooses. */
 wr(p+0x2f4,0x11600);const uint32_t player_mode=rd(player->bytes+0x2f4);
 const unsigned player_kind=r104_wall_short(player->bytes+0x2fe);r104_wall_put_half(player->bytes+0x2fe,0x100);
 wr(player->bytes+0x2f4,0x10b00);const uint32_t skill=rd(player->bytes+0x5e8);wr(player->bytes+0x5e8,0);
 memcpy(base,p,n);const gh_actor_motion sampled=*m;
 for(unsigned bad=0;bad<12;bad++){
  gh_title_player_view clone=*player;gh_enemy202_hit_call wrong={.phase=3};
  if(!bad)wr(p+0x17ac,0);if(bad==1)wr(p+0x17ac,7);if(bad==2)wr(p+0x17b4,5);
  if(bad==3)r104_wall_put_half(p+0x54a,0xffff);if(bad==4)*source=&clone;
  if(bad==5)e->resource.source.generation++;if(bad==6)m->original_call.release_previous=0;
  if(bad==7)m->original_call.candidate_offset++;if(bad==8)wr(p+0x41c,rd(p+0x41c)^1);
  if(bad==9)r104_wall_put_half(body->bytes+0x44,10);if(bad==10)wr(player->bytes+0x5e8,29);
  if(bad==11)wr(body->bytes+0x40,1);
  const gh_actor_motion_status denied=gh_enemy202_hit_0020a178(&wrong,enemy,player,1,&pc);
  C((denied||rd(p+0x2f4)!=2)&&!memcmp(&random,&init->random,sizeof(random)));
  memcpy(p,base,n);*m=sampled;e->resource=resource;*source=(gh_title_player_view*)player;
  r104_wall_put_half(body->bytes+0x44,0x64);wr(body->bytes+0x40,0);wr(player->bytes+0x5e8,0);
 }
 gh_enemy202_hit_call hit={.phase=3};
 gh_actor_motion_status result=gh_enemy202_hit_0020a178(&hit,enemy,player,1,&pc);
 if(result)fprintf(stderr,"R104 dead Square stage%u pc%X state%X selectors%u/%u/%u/%u/%u/%u\n",hit.phase,pc,rd(p+0x2f4),p[0x17b8],p[0x17b9],p[0x17ba],p[0x17bb],p[0x17bc],p[0x17bd]);
 C(!result&&hit.reacted&&hit.phase==5&&rd(p+0x2f4)==2&&
   rd(p+0x17ac)==1&&rd(p+0x17b4)==6&&!memcmp(&random,&init->random,sizeof(random)));
 gh_game_mt expected=random;uint32_t draw;C(!gh_game_mt_next_0030f348(&expected,&draw));
 gh_enemy202_move move={.stage=8,.player_aux_698_known=1};
 for(unsigned retry=0;retry<2;retry++){
  result=gh_enemy202_move_00208be0(&move,enemy,player,elf,en);
  if(result)fprintf(stderr,"R104 dead Move stage%u pc%X death%u row%X state%X\n",move.stage,move.frontier,move.death_phase,move.reaction_resource_offset,rd(p+0x2f4));
  C(result&&move.frontier==0x2cba48&&move.pending_ai_pc==0x25e790&&move.death_phase==12&&
    move.reaction_resource_offset==((draw&1)?0xacc:0xad4)&&
    !memcmp(&expected,&init->random,sizeof(expected))&&rd(p+0x2f4)==2&&
    rd(p+0x17ac)==1&&rd(p+0x17b4)==6&&m->motion.offset==rd(resource.bytes+0x19bc));
 }
 for(unsigned row=0xacc;row<=0xad4;row+=8){
  gh_actor_motion_call death={0};wr(p+0x2f4,0x10002);
  C(!gh_actor_motion_call_open_parameters_002a8578(&death,m,&m->b,rd(resource.bytes+row),rd(resource.bytes+row+4),0,5,0,1)&&
    !gh_actor_motion_call_step_002a8578(&death)&&gh_actor_motion_bound_r104_square_death(m));
  const gh_actor_motion dead=*m;uint8_t *snapshot=malloc(n);C(snapshot);memcpy(snapshot,p,n);
  for(unsigned bad=0;bad<10;bad++){
   if(!bad)r104_wall_put_half(p+0x54a,1);if(bad==1)wr(p+0x17b4,5);if(bad==2)wr(p+0x17ac,0);
   if(bad==3)wr(p+0x2f4,0x10001);if(bad==4)p[0x2f6]=2;if(bad==5)m->original_call.release_previous=0;
   if(bad==6)m->blend_frames=2;if(bad==7)m->original_call.start_frame_bits=1;
   if(bad==8)m->original_call.candidate_offset++;if(bad==9)e->resource.source.generation++;
   C(!gh_actor_motion_bound_r104_square_death(m));memcpy(p,snapshot,n);*m=dead;e->resource=resource;
  }
  r104_wall_put_half(p+0x434,r104_wall_short(p+0x434)|8);
  C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
    !ended&&gh_actor_motion_bound_r104_square_death(m)&&!memcmp(&expected,&init->random,sizeof(expected)));
  check_r104_retained_pity(enemy,player,elf,en);
  free(snapshot);
 }
 wr(player->bytes+0x5e8,skill);r104_wall_put_half(player->bytes+0x2fe,player_kind);wr(player->bytes+0x2f4,player_mode);memcpy(p,saved,n);*m=old;e->resource=resource;init->random=random;
 memcpy(body->bytes,packet,sizeof(packet));*source=old_source;
 free(base);free(saved);puts("PASS R104 critical Give07 native20BB40 zeroHP selects0200 (no recoil), twelve altered packets cannot selectdeath; original25E908 ACC/AD4 oneMT + retained local23 provider pause/retry");
}
