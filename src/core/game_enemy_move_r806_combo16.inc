#include "game_actor_motion_r806_combo16.h"
static gh_actor_motion_status turn_toward_point_002a7498(gh_enemy202_move *,uint8_t *,const float [3],float);
/* EM56 dependency branch21FDF0 and phase8..13, from original437940. */
static gh_actor_motion_status advance_r806_combo16_0021fd50(gh_enemy202_move*s,uint8_t*p)
{
 enum{BIND=240,TURN,SAMPLE,ROTATE,TRANSLATE,CHOOSE,GIVE,FOLLOWUP};
 gh_actor_motion*m=s->runtime.motion;uint32_t pc=0;
 /* Both original EM56 placements share21FDF0 and phases8..13. */
 if (!gh_r406_ranged_binding(&m->b) || !registered_own_motion_resource(s) ||
     invalid_registered_motion_witness(s) || !positive_hp(p) || p[0x2f7] || p[0x17c3] > 1 ||
     word(p + 0x6ec))
   return stop(s, 0x21fd50, GH_ACTOR_MOTION_UNSUPPORTED);
 if(!s->substate67_stage){
  if(half(p+0x2f4)!=0x1600)return stop(s,0x21fd50,GH_ACTOR_MOTION_UNSUPPORTED);
  const gh_actor_motion_status contact = begin_enemy_attack(s,p);
  if (contact) return contact;
  if(!p[0x2f6]){uint32_t draw;if(gh_game_mt_next_0030f348(&s->enemy->b.entry.init->random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);if(draw&3u)p[0x2f6]=8;}
  unsigned phase=p[0x2f6];
  if(phase==0||phase==8||phase==10||phase==12){
   uint32_t row=0,power=0,kind=0;
   p[0x1864]=0;put(p+0x5f4,1);
   if (!phase) {
     gh_combo_opening opening;
     if (!gh_enemy_combo_opening_0021fef8(s->elf, s->elf_bytes, word(p + 0x564), heat_category(s), NULL,
                                          &s->enemy->b.entry.init->random, &opening) ||
         opening.blend != 3 || opening.motion != 0x2c60 || opening.sequence != 0x2c68)
       return stop(s, 0x2213b4, GH_ACTOR_MOTION_UNSUPPORTED);
     row = opening.motion;
     publish_combo_opening(p, &opening);
   } else {
     put(p + 0x5f0, 50);
     if (phase == 8) {
       if (number(word(p + 0x618)) > 4.0f) {
         row = 0x2b0c;
         power = 40;
         kind = 0x37;
       } else {
         row = 0x2a50;
         power = 15;
         kind = 0x3d;
       }
     } else {
       uint32_t draw;
       if (gh_game_mt_next_0030f348(&s->enemy->b.entry.init->random, &draw))
         return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
       if (phase == 10) {
         row = (draw & 1u) ? 0x2b18 : 0x2a5c;
         power = (draw & 1u) ? 30 : 15;
         kind = (draw & 1u) ? 0x37 : 0x3d;
       } else {
         row = (draw & 1u) ? 0x2b34 : 0x2a8c;
         power = 50;
         kind = 0x3e;
       }
     }
   }
   if(phase)stamp19_attack_parameters(p,power,0,kind);
   s->substate67_phase=(uint8_t)((row-0x2a00)/4);s->substate67_stage=BIND;
  }else if(phase==1||phase==9||phase==11||phase==13)s->substate67_stage=TURN;
  else return stop(s,0x21fd50,GH_ACTOR_MOTION_UNSUPPORTED);
 }
 if(s->substate67_stage==BIND){
  gh_actor_motion_call*c=&s->substate67_motion;const unsigned row=0x2a00+4u*s->substate67_phase,alt=row==0x2c60?8:(word(p+0x16d4)&0x04000000u)?8:4;
  if(!c->active){gh_actor_motion_status x=gh_actor_motion_call_open_parameters_002a8578(c,m,&m->b,word(m->b.resource+row),word(m->b.resource+row+alt),0,3,(uint16_t)(2u*p[0x17c3]),1);if(x)return stop(s,c->frontier?c->frontier:0x2a8578,x);}
  gh_actor_motion_status x=gh_actor_motion_call_step_002a8578(c);if(x)return stop(s,c->frontier?c->frontier:0x2a8578,x);
  ++p[0x2f6];if(p[0x2f6]==1)put(p+0x600,word(p+0x104));s->substate67_stage=TURN;
 }
 if(s->substate67_stage==TURN){
  if(p[0x2f6]==1){float delay=number(word(p+0x604));if(delay>0){put(p+0x604,bits(sub(delay,number(word(p+0x5a8)))));put(p+0x16d0,word(p+0x16d0)|0x800000u);}}
  if(word(p+0x5f0)){float target[3];put(p+0x5f0,word(p+0x5f0)-1);if(!position(s->player,target))return stop(s,0x2db6b0,GH_ACTOR_MOTION_BOUNDS);
   if(p[0x2f6]==1){float from[3],turn;const float tracking=number(word(p+0x600));if(!position(&s->enemy->entry.object.view,from)||gh_player_target_angle_002da038(s->elf,s->elf_bytes,from,target,tracking,mul(number(word(p+0x5a8)),number(0x3dc90fdb)),&turn,&pc))return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);float yaw0=add(tracking,turn),yaw1=add(number(word(p+0x104)),turn);if(gh_id_angle_reference_001f7d48(yaw0,&yaw0)||gh_id_angle_reference_001f7d48(yaw1,&yaw1))return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);put(p+0x600,bits(yaw0));put(p+0x104,bits(yaw1));}
   else{gh_actor_motion_status x=turn_toward_point_002a7498(s,p,target,number(0x3e490fdb));if(x)return x;}}
  s->substate67_stage=SAMPLE;
 }
 if(s->substate67_stage==SAMPLE){int ended=0;gh_actor_motion_status x=gh_actor_motion_step_00157c18(m,*s->enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);if(x)return stop(s,pc?pc:0x157c18,x);s->state71_exit=(uint8_t)ended;s->substate67_stage=ROTATE;}
 if(s->substate67_stage==ROTATE){if(gh_player_root_rotation_0014f9f0(&s->enemy->entry.object.view,s->enemy->entry.b.work,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);s->substate67_stage=TRANSLATE;}
 if(s->substate67_stage==TRANSLATE){if(gh_player_root_translation_0014f928(&s->enemy->entry.object.view,s->enemy->entry.b.work,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);s->substate67_stage=s->state71_exit?CHOOSE:GIVE;}
 if(s->substate67_stage==CHOOSE){gh_actor_motion_status x=choose_after_substate_002705d8(s,p);if(x)return x;s->substate67_stage=5;}
 if(s->substate67_stage==GIVE){
  const unsigned phase=p[0x2f6];if((half(p+0x3ac)&0x10u)&&(phase==9||phase==11)){
   const float distance=number(word(p+0x618));uint32_t draw=0;unsigned state=0,direct=0;
   if(phase==9){if(distance>6.25f&&distance<16.0f){if(gh_game_mt_next_0030f348(&s->enemy->b.entry.init->random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);if(draw&1u){if(gh_game_mt_next_0030f348(&s->enemy->b.entry.init->random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);state=(draw&1u)?0x4b:0x17;}}
    if(!state){direct=1;if(gh_game_mt_next_0030f348(&s->enemy->b.entry.init->random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);if(draw&1u)state=0x4b;else ++p[0x2f6];}}
   else if(distance<16.0f){if(distance>6.25f){if(gh_game_mt_next_0030f348(&s->enemy->b.entry.init->random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);if(draw&1u){if(gh_game_mt_next_0030f348(&s->enemy->b.entry.init->random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);state=draw%3u?0x17:0x4b;}}
    if(!state)++p[0x2f6];}
   if(state){put_half(p+0x2f4,(uint16_t)(state<<8));p[0x2f6]=p[0x2f7]=0;}
   if(direct){s->substate67_stage=5;return advance_state0_tail(s,p);}
  }
  if(word(p+0x5f4)){gh_actor_motion_status x=gh_enemy_attack_area_00260b30(s);if(x)return x;}s->substate67_stage=FOLLOWUP;
 }
 if(s->substate67_stage==FOLLOWUP){gh_actor_motion_status x=finish_attack_followup(s,p,1);if(x)return x;}
 return advance_state0_tail(s,p);
}
