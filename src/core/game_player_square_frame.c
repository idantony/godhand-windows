/* Original ordinary combo state 10D3A8, resumed by exact callee boundary. */
#include "game_player_square_frame.h"
#include "game_player_attack_recent.h"
#include "game_player_square_input.h"
#include "game_player_idle_input.h"
#include "game_player_idle_target.h"
#include "game_player_root_delta.h"
#include "id_layout_rotation.h"
#include <string.h>
#include <fenv.h>
#include <math.h>

static uint32_t word(const void *p){uint32_t n;memcpy(&n,p,4);return n;}
static uint16_t half(const void *p){uint16_t n;memcpy(&n,p,2);return n;}
static float value(const void *p){float n;memcpy(&n,p,4);return n;}
static void put(void *p,uint32_t n){memcpy(p,&n,4);}
static void sh(void *p,uint16_t n){memcpy(p,&n,2);}
static void scalar(void *p,float n){memcpy(p,&n,4);}
static float add(float a,float b){volatile float n=a+b;return n;}
static float mul(float a,float b){volatile float n=a*b;return n;}
static float sub(float a,float b){volatile float n=a-b;return n;}
static gh_player_frame_status stop(gh_player_square_frame *s,uint32_t pc,gh_player_frame_status e)
{
 s->frontier=pc;
 return e;
}
static gh_player_frame_status target_error(gh_player_square_frame *s,uint32_t pc,gh_player_target_status e)
{
 return stop(s,pc,e==GH_PLAYER_TARGET_NUMERIC?GH_PLAYER_FRAME_NUMERIC:
    e==GH_PLAYER_TARGET_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:
    e==GH_PLAYER_TARGET_ARGUMENT?GH_PLAYER_FRAME_ARGUMENT:GH_PLAYER_FRAME_CALLEE);
}
static gh_player_frame_status target_position(gh_player_square_frame *s,
 const gh_player_square_frame_bindings *b,float xyz[3])
{
 const gh_title_player_view *view=&b->target_640->view;
 if(view->original_vtable214==0x4479c8){
  const unsigned kind=view->bytes&&view->size>=0x300?half(view->bytes+0x2fe):0;
  if(kind<0x200||kind>=0x300)return stop(s,0x124e68,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_target_status status=gh_enemy_target_position_bound(b->target_bindings,view,xyz);
  return status?target_error(s,0x275978,status):GH_PLAYER_FRAME_OK;
 }
 /* 124E68 also dispatches the original virtual for registered scene objects. */
 uint32_t pc=0;
 const gh_player_target_status status=gh_player_throw_target_position(
     b->target_bindings,b->target_640,xyz,&pc);
 return status?target_error(s,pc?pc:0x124e68,status):GH_PLAYER_FRAME_OK;
}
static gh_player_frame_status camera_exit(gh_player_square_frame *s,const gh_player_square_frame_bindings *b)
{
 uint8_t *p=b->frame->player->view.bytes;
 if(!s->camera_pending&&!(word(p+0x15f4)&2u))return GH_PLAYER_FRAME_OK;
 if(!b->camera_exit_00124f60)return stop(s,0x124f60,GH_PLAYER_FRAME_UNSUPPORTED);
 if(!s->camera_pending){put(p+0x15f4,word(p+0x15f4)&~2u);s->camera_pending=1;}
 uint32_t pc=0;
 gh_player_frame_status e=b->camera_exit_00124f60(b->context,b->frame,&pc);
 if(e)return stop(s,pc?pc:0x124f60,e);
 s->camera_pending=0;
 return GH_PLAYER_FRAME_OK;
}
/* Narrow original 123938(player,1) route for this attack's SEQ. */
static gh_player_frame_status attack_input(gh_player_square_frame *s,
 const gh_player_square_frame_bindings *b)
{
 const gh_player_frame_bindings *f=b->frame;
 uint8_t *p=f->player->view.bytes;
 const uint8_t *work=(const uint8_t*)f->work;
 const unsigned sequence=half(p+0x3ac);
 const uint32_t pressed=word(work+8),flags=word(p+0x15f4);
 int heat_expired;
 uint32_t heat_frontier=0;
 const gh_player_frame_status heat_status=gh_game_player_input_heat_00123938(
     f,1,&heat_expired,&heat_frontier);
 if(heat_status)return stop(s,heat_frontier,heat_status);
 if(heat_expired){s->input_result=1;return GH_PLAYER_FRAME_OK;}
 if(sequence&0x40){
   if (half(work + 0x5b0) == 0x700) {
     int found;
     uint32_t pc = 0;
     gh_player_frame_status e = gh_game_player_r700_area_input_001169d8(f, &found, &pc);
     if (e)
       return stop(s, pc ? pc : 0x1169d8, e);
     if (found) {
       p[0x2f4] = p[0x2f6] = p[0x2f7] = 0;
       p[0x2f5] = 0x37;
       s->input_result = 1;
       return GH_PLAYER_FRAME_OK;
     }
   }
  if(word(work+0x5d8)&0x2000000u){
   /* 123AA8 ->1244E4 tests only state/substate (the low16 at2F4).
    * Idle returns0 without cleanup; a live action cleans before state0. */
   if(!half(p+0x2f4)){s->input_result=0;return GH_PLAYER_FRAME_OK;}
   uint32_t pc=0;
   const gh_player_frame_status status=gh_game_player_input_cleanup_0012bfb8(f,&pc);
   if(status)return stop(s,pc?pc:0x12bfb8,status);
   put(p+0x2f4,0);s->input_result=1;return GH_PLAYER_FRAME_OK;
  }
 }
 if(!f->auxiliary_bindings_known||f->aux_698||f->aux_6a0||word(p+0x698)||word(p+0x6a0))
  return stop(s,0x123938,GH_PLAYER_FRAME_UNSUPPORTED);
 if(sequence&0x10){
  int release;
  const gh_player_frame_status release_status=gh_game_player_input_release_00123acc(f,&release,&heat_frontier);
  if(release_status)return stop(s,heat_frontier,release_status);
  if(release){
   p[0x2f4]=p[0x2f6]=p[0x2f7]=0;p[0x2f5]=8;
   s->input_result=1;
   return GH_PLAYER_FRAME_OK;
  }
  const int circle=p[0x623]!=0;
  if(!b->target_bindings)return stop(s,0x129cc8,GH_PLAYER_FRAME_UNSUPPORTED);
  uint32_t pc=0;
  if(p[0x622]){
   /* 123BA8 checks close actions before the first link. An existing
    * combo bypasses the scan and goes straight to 123CE4. */
   if(p[0x624]||!b->target_640)return stop(s,0x123ba8,GH_PLAYER_FRAME_UNSUPPORTED);
   if(!half(p+0x5e0)){
    /* Original123BA8 tests5E0, not the room. The shared291010 scan
     * validates live manager/registry, target virtual, geometry and LOS. */
    gh_player_idle_target_result close;
    const gh_player_target_status status=gh_player_scan_close_action_00123ba8(
        b->target_bindings,f->init,b->action_buttons,&close,&pc);
    if(status)return target_error(s,pc?pc:0x123ba8,status);
    if(close.transitioned){
     *b->target_640=close.target_640;
     put(p+0x640,close.target_640.handle);
     s->input_result=1;
     return GH_PLAYER_FRAME_OK;
    }
   }
   const gh_player_target_status target=gh_player_attack_target_00124540(
       b->target_bindings,f->init,b->target_640,&pc);
   if(target)return target_error(s,pc?pc:0x124540,target);
   if(b->target_640->handle&&f->work->room==0x100){
    int variant;
    const gh_player_target_status status=gh_player_attack_height_00123d04(
        b->target_bindings,b->target_640,&variant,&pc);
    if(status)return target_error(s,pc,status);
    if(variant>=0){
     p[0x2f4]=p[0x2f6]=0;
     p[0x2f5]=0x10;
     p[0x2f7]=(uint8_t)variant;
     s->input_result=1;
     return GH_PLAYER_FRAME_OK;
    }
   }else if(b->target_640->handle){
    float xyz[3];
    const gh_player_frame_status status=target_position(s,b,xyz);
    if(status)return status;
    if(p[0x61f]){
     const uint8_t *origin=f->player->view.alias_f0;
     const float dx=sub(xyz[0],value(origin)),dy=sub(xyz[1],value(origin+4));
     const float dz=sub(xyz[2],value(origin+8));
     if(dy>1.2f&&add(mul(dx,dx),mul(dz,dz))<4.0f)
      return stop(s,0x123d80,GH_PLAYER_FRAME_UNSUPPORTED);
    }
   }
  }
  gh_player_target_status e=gh_player_small_object_gate_00129cc8(b->target_bindings,&pc);
  if(e)return target_error(s,pc?pc:0x129cc8,e);
  if(word(f->init->enemies+0x5ac)||word(f->init->enemies+0x5b0))
   return stop(s,0x12a108,GH_PLAYER_FRAME_UNSUPPORTED);
  if(circle){
   const gh_player_frame_status status=gh_player_circle_input_00123de4(
       &f->player->view,f->save,1,&s->input_result,&pc);
   return status?stop(s,pc?pc:0x123de4,status):GH_PLAYER_FRAME_OK;
  }
  if(p[0x622]){
   const gh_player_frame_status status=gh_player_triangle_input_00123f44(
       &f->player->view,f->save,1,&s->input_result,&pc);
   return status?stop(s,pc?pc:0x123f44,status):GH_PLAYER_FRAME_OK;
  }
  if(p[0x621]){
   if((flags&0x8000u)||(p[0x61f]&&value(p+0x608)>2.3561945f))
    return stop(s,0x12c000,GH_PLAYER_FRAME_UNSUPPORTED);
   if(!f->save.bytes||f->save.size<GH_CORE_SAVE_BYTES)return stop(s,0x1fb830,GH_PLAYER_FRAME_UNSUPPORTED);
   int exhausted=!f->init->heat[0x10]&&!half(p+0x5e2)&&
                 half(p+0x5e0)>=word(f->save.bytes+0x1d0);
   if(exhausted&&!(sequence&0x20)){s->input_result=0;return GH_PLAYER_FRAME_OK;}
   if(half(p+0x5e2)){sh(p+0x5e2,0);sh(p+0x5e0,0);}
   p[0x2f4]=p[0x2f6]=p[0x2f7]=0;p[0x2f5]=0xb;
   s->input_result=1;
   return GH_PLAYER_FRAME_OK;
  }
 }
 if(sequence&0x40){
  if(gh_game_player_buffered_evade_00124110(p)){
   s->input_result=1;
   return GH_PLAYER_FRAME_OK;
  }
  put(p+0x15f4,word(p+0x15f4)|0x400u);
  if(p[0x61e]){
   if(!f->camera||!f->camera->constructed||!f->camera->identity)
    return stop(s,0x138f88,GH_PLAYER_FRAME_UNSUPPORTED);
   if(((uint32_t)f->camera->identity->mode&1u)&&word(f->camera->fields+0x520)){
    s->input_result=0;
    return GH_PLAYER_FRAME_OK;
   }
   uint32_t pc=0;
   const gh_player_frame_status status=gh_game_player_directional_dodge_00124154(&f->player->view,&pc);
   if(status)return stop(s,pc?pc:0x124154,status);
   s->input_result=1;
   return GH_PLAYER_FRAME_OK;
  }
 }
 if((sequence&0x10)&&(pressed&4)){
  /* 124244 tests the L1 edge, then 124260 suppresses a repeated
   * turn by comparing only the low half of the packed state. */
  put(p+0x15f4,word(p+0x15f4)|0x400u);
  if(half(p+0x2f4)==0x400){s->input_result=0;return GH_PLAYER_FRAME_OK;}
  p[0x2f4]=p[0x2f6]=p[0x2f7]=0;
  p[0x2f5]=4;
  s->input_result=1;
  return GH_PLAYER_FRAME_OK;
 }
 if(sequence&0x40)put(p+0x15f4,word(p+0x15f4)|0x100u);
 if(sequence&0x20){
  /* 1242E0 opens original movement and interaction handling at a permitted link. */
  put(p+0x15f4,word(p+0x15f4)|0x400u);
  if(word(p+0x15f4)&0x20){
   if(!b->target_bindings)return stop(s,0x12a610,GH_PLAYER_FRAME_UNSUPPORTED);
   gh_player_target found;
   uint32_t pc=0;
   gh_player_target_status e=gh_player_pickup_target_0012a610(b->target_bindings,&found,&pc);
   if(e)return target_error(s,pc?pc:0x12a610,e);
   if(found.handle){
    const gh_player_frame_status prompt=gh_game_player_pickup_prompt_002dbd40(f->idle_input_bindings,&found,&pc);
    if(prompt)return stop(s,pc?pc:0x2dbd40,prompt);
   }
   put(p+0x69c,0);
   e=gh_player_interact_target_0012b328(b->target_bindings,&found,&pc);
   if(e)return target_error(s,pc?pc:0x12b328,e);
   put(p+0x6a4,0);
   if(found.handle){
    const gh_player_frame_status prompt=gh_game_player_interact_prompt_002dc108(
        f->idle_input_bindings,&found,&pc);
    if(prompt)return stop(s,pc?pc:0x2dc108,prompt);
   }
   {uint32_t at=0;const gh_player_frame_status area=gh_game_player_area13_input_0012c758(f,&at);if(area)return stop(s,at?at:0x12c758,area);}
  }
  if(p[0x61f]){
   const float angle=value(p+0x608),magnitude=value(p+0x60c);
   if(!isfinite(angle)||!isfinite(magnitude))
    return stop(s,0x1243ac,GH_PLAYER_FRAME_NUMERIC);
   const unsigned next=angle<1.2217305f?(magnitude<10000.0f?1u:2u):
       angle>2.0943952f?3u:0u;
   if(p[0x2f4]||p[0x2f5]!=next){
    uint32_t pc=0;
    const gh_player_frame_status status=gh_game_player_input_cleanup_0012bfb8(f,&pc);
    if(status)return stop(s,pc?pc:0x12bfb8,status);
    p[0x2f4]=p[0x2f6]=0;
    p[0x2f5]=(uint8_t)next;
    p[0x2f7]=(uint8_t)(next==2&&(word(p+0x15f4)&0x4000u));
    s->input_result=1;
    return GH_PLAYER_FRAME_OK;
   }
  }
 }
 s->input_result=0;
 return GH_PLAYER_FRAME_OK;
}
static gh_player_frame_status body(gh_player_square_frame *s,const gh_player_square_frame_bindings *b)
{
 const gh_player_frame_bindings *f=b->frame;
 uint8_t *p=f->player->view.bytes;
 uint32_t pc=0;
 if(!s->stage){
  uint16_t hp=half(p+0x54a);
  if(!hp||hp>=0x8000)sh(p+0x54a,1);
  s->stage=1;
 }
 if(s->stage==1){
  if(!f->give_binding_known||!f->give_objects||(f->give_present_mask&31u)!=31)
   return stop(s,0x10b2e8,GH_PLAYER_FRAME_UNSUPPORTED);
  int recent=0;
  gh_hitarea_status e=gh_player_attack_recent_0010b2e8(&f->player->view,f->give_objects,&recent,&pc);
  if(e)return stop(s,pc?pc:0x10b2e8,GH_PLAYER_FRAME_CALLEE);
  if(recent&&word(p+0x5e8)==0x5d)return stop(s,0x2cba48,GH_PLAYER_FRAME_UNSUPPORTED);
  const uint32_t skill=word(p+0x5e8);
  if(p[0x2f6]>1||(p[0x2f6]&&!gh_player_combo_motion_supported(skill)))
   return stop(s,0x10d3a8,GH_PLAYER_FRAME_UNSUPPORTED);
  s->stage=p[0x2f6]?5:2;
 }
 if(s->stage==2){
  if(!b->target_bindings||b->target_bindings->player!=&f->player->view)
   return stop(s,0x124540,GH_PLAYER_FRAME_UNSUPPORTED);
  gh_player_target_status e=gh_player_attack_target_00124540(b->target_bindings,f->init,b->target_640,&pc);
  if(e)return target_error(s,pc?pc:0x124540,e);
  put(p+0x1588,0);
  s->stage=3;
 }
 if(s->stage==3){
  if(b->target_640->handle){
   float to[3];gh_player_frame_status e=target_position(s,b,to);if(e)return e;
   float dx=add(value(f->player->view.alias_f0),-to[0]);
   float dz=add(value(f->player->view.alias_f0+8),-to[2]);
   float distance=sqrtf(add(mul(dx,dx),mul(dz,dz)));
   if(!isfinite(distance))return stop(s,0x1f7e80,GH_PLAYER_FRAME_NUMERIC);
   float cap=(!half(p+0x5e0)&&p[0x61f])?1.0f:0.5f;
   float approach=add(distance,-1.2f);
   if(approach>0)scalar(p+0x1588,mul(approach<cap?approach:cap,.15f));
  }
  put(p+0x5ec,half(p+0x5e0)?word(p+0x5e8):0x72u);
  s->stage=4;
 }
 if(s->stage==4){
  gh_player_frame_status e=gh_player_square_attack_begin_00126918(&s->begin,f);
  if(e)return stop(s,s->begin.frontier,e);
  p[0x2f7]=0;put(p+0x5e8,s->begin.skill);put(p+0x15c0,0x3f800000);
  put(p+0x15b8,1);sh(p+0x5f0,10);put(p+0x15c4,0);
  put(p+0x15b0,1);put(p+0x15b4,0);sh(p+0x568,999);sh(p+0x56a,0);
  put(p+0x1598,0x3f000000);
  p[0x2f6]++;
  s->stage=5;
 }
 if(s->stage==5){
  if(half(p+0x3ac)&1)sh(p+0x56a,0);
  if(half(p+0x56a)){sh(p+0x56a,(uint16_t)(half(p+0x56a)-1));put(p+0x15f4,word(p+0x15f4)|0x800);}
  s->turn_pending=(uint8_t)(half(p+0x568)!=0);
  if(s->turn_pending)sh(p+0x568,(uint16_t)(half(p+0x568)-1));
  s->stage=6;
 }
 if(s->stage==6){
  if(b->target_640->handle&&s->turn_pending){
   float to[3],from[3],turn,heading=value(p+0x104);
   gh_player_frame_status e=target_position(s,b,to);if(e)return e;
   memcpy(from,f->player->view.alias_f0,12);
   float cap=mul(0.19634955f,value((const uint8_t*)f->work+0x55c));
   gh_player_target_status t=gh_player_target_angle_002da038(f->elf,f->elf_bytes,from,to,heading,cap,&turn,&pc);
   if(t)return target_error(s,pc?pc:0x2da038,t);
   if(gh_id_angle_reference_001f7d48(add(heading,turn),&heading))return stop(s,0x1f7d48,GH_PLAYER_FRAME_UNSUPPORTED);
   scalar(p+0x104,heading);
  }
  if(b->target_640->handle)p[0x648]=20;
  put(p+0x5dc,0x3f800000);put(p+0x5a8,0x3f800000);
  if(value(p+0x15c4)>0||word(p+0x15b4))return stop(s,0x10d77c,GH_PLAYER_FRAME_UNSUPPORTED);
  s->stage=7;
 }
 if(s->stage==7){
  if(half(p+0x3ac)&3){
   if(!f->effects||!f->current_player)return stop(s,0x306200,GH_PLAYER_FRAME_UNSUPPORTED);
   unsigned slot;
   gh_effect_status e=gh_game_effect_release_00306200(f->effects,f->current_player,2,2,&pc,&slot);
   if(e)return stop(s,pc?pc:0x306200,GH_PLAYER_FRAME_CALLEE);
  }
  s->stage=8;
 }
 if(s->stage==8){
  if(!f->advance_motion)return stop(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  gh_player_frame_status e=f->advance_motion(f->motion_context,&s->motion,&s->ended,&pc);
  if(e)return stop(s,pc?pc:0x157c18,e);
  s->stage=9;
 }
 if(s->stage==9){
  if(s->ended){
   gh_player_frame_status e=camera_exit(s,b);if(e)return e;
   memset(p+0x2f4,0,4);
  }
  scalar(p+0x338,add(value(p+0x338),value(p+0x1588)));
  scalar(p+0x1588,mul(value(p+0x1588),.9f));
  s->stage=10;
 }
 if(s->stage==10){
  if(b->target_640->handle&&!p[0x2f7]){
   float to[3];gh_player_frame_status e=target_position(s,b,to);if(e)return e;
   float dx=add(value(f->player->view.alias_f0),-to[0]),dz=add(value(f->player->view.alias_f0+8),-to[2]);
   float squared=add(mul(dx,dx),mul(dz,dz));
   if(!isfinite(squared))return stop(s,0x1f7eb0,GH_PLAYER_FRAME_NUMERIC);
   if(squared<1.21f){put(p+0x330,0);put(p+0x338,0);}
  }
  s->stage=11;
 }
 if(s->stage==11){
  gh_player_delta_status e=gh_player_root_rotation_0014f9f0(&f->player->view,f->work,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(e)return stop(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->stage=12;
 }
 if(s->stage==12){
  gh_player_delta_status e=gh_player_root_translation_0014f928(&f->player->view,f->work,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(e)return stop(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
  s->stage=13;
 }
 if(s->stage==13){
  unsigned flags=half(p+0x3ac);
  if(flags&0x10){
   unsigned counter=half(p+0x5f0);
   if(counter)sh(p+0x5f0,(uint16_t)(counter-1));
   else{sh(p+0x5e0,0);sh(p+0x5e2,0);}
  }
  put(p+0x1610,word(p+0x15c0));
  s->stage=14;
 }
 if(s->stage==14){
  if(half(p+0x3ac)&3){
   if(!b->hit_area_0010a438)return stop(s,0x10a438,GH_PLAYER_FRAME_UNSUPPORTED);
   gh_player_frame_status e=b->hit_area_0010a438(b->context,&f->player->view,f->give_objects,&pc);
   if(e)return stop(s,pc?pc:0x10a438,e);
   sh(p+0x5e6,1);
  }else if(half(p+0x5e6)){
   /* The supported skills' original secondary power rows are zero. */
   unsigned i=half(p+0x5e4)+1u;if(i>4)i=4;
   sh(p+0x5e4,(uint16_t)i);put(p+0x1668,0);put(p+0x166c,0);sh(p+0x5e6,0);
  }
  s->stage=15;
 }
 if(s->stage==15){
  gh_player_frame_status e=b->input_mode1_00123938?
    b->input_mode1_00123938(b->context,f,&s->input_result,&pc):attack_input(s,b);
  if(e)return s->frontier?e:stop(s,pc?pc:0x123938,e);
  if(!s->input_result&&half(p+0x1618))p[0x1603]=2;
  s->stage=16;
 }
 if(s->stage==16){
  if(s->input_result){gh_player_frame_status e=camera_exit(s,b);if(e)return e;}
  s->stage=17;
 }
 s->frontier=0;
 return GH_PLAYER_FRAME_OK;
}

gh_player_frame_status gh_game_player_square_frame_0010d3a8(
 gh_player_square_frame *s,const gh_player_square_frame_bindings *b)
{
 if(!s||!b||!b->frame||!b->target_640)return GH_PLAYER_FRAME_ARGUMENT;
 const gh_player_frame_bindings *f=b->frame;
 if(!f->player||!f->player->view.bytes||f->player->view.size<GH_TITLE_PLAYER_BYTES||
    !f->player->view.alias_f0||!f->work||!f->init||!f->model||
    f->model->root.bytes!=f->player->view.bytes||!f->rate)return GH_PLAYER_FRAME_ARGUMENT;
 if(s->bindings&&s->bindings!=b)return GH_PLAYER_FRAME_BUSY;
 if(s->stage==17)return GH_PLAYER_FRAME_BUSY;
 if(f->numeric_policy!=GH_CAMERA_NATIVE_BINARY32_REFERENCE)return stop(s,0x10d3a8,GH_PLAYER_FRAME_UNSUPPORTED);
 if(!s->bindings){
  if(word(f->player->view.bytes+0x640)!=b->target_640->handle)
   return stop(s,0x124540,GH_PLAYER_FRAME_ARGUMENT);
  s->bindings=b;
  s->motion=(gh_player_motion_request){.player=f->player,.model=f->model,.work=f->work,
   .resource=f->resource,.resource_bytes=f->resource_bytes,.rate=f->rate};
 }
 fenv_t env;
 if(feholdexcept(&env))return GH_PLAYER_FRAME_NUMERIC;
 if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_PLAYER_FRAME_NUMERIC;}
 s->frontier=0;
 gh_player_frame_status e=body(s,b);
 if(fesetenv(&env))return GH_PLAYER_FRAME_NUMERIC;
 return e;
}

gh_player_frame_status gh_player_square_frame_reset(gh_player_square_frame *s)
{
 if(!s)return GH_PLAYER_FRAME_ARGUMENT;
 if(s->bindings&&s->stage!=17)return GH_PLAYER_FRAME_BUSY;
 memset(s,0,sizeof(*s));
 return GH_PLAYER_FRAME_OK;
}
