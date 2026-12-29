#ifndef GH_ROULETTE_R103_COMMAND7_H
#define GH_ROULETTE_R103_COMMAND7_H
#include "roulette_r103_owner.h"
#include "../core/game_roulette.h"
#include "../core/game_player_frame_tail.h"
#include "../core/game_player_targets.h"
#include "../core/game_scene_step.h"
#include "../core/game_actor_matrix.h"
#include "../core/game_scene_at_geometry.h"
#include "../core/id_layout_rotation.h"
#include <fenv.h>
#include <math.h>
#include <string.h>
static uint32_t gh_rc7_word(const void *p){uint32_t x;memcpy(&x,p,4);return x;}
static float gh_rc7_float(const void *p){float x;memcpy(&x,p,4);return x;}
static float gh_rc7_add(float a,float b){volatile float x=a+b;return x;}
static float gh_rc7_mul(float a,float b){volatile float x=a*b;return x;}
/* 41CA80 and 41CB00. A zero alignment flag preserves both facing
 * angles and the player's position, even with a target in range. */
typedef struct gh_roulette_placement {
 uint8_t action,align;
 float x,z;
} gh_roulette_placement;
typedef gh_scene_step_status (*gh_roulette_end_sound)(void *,uint8_t *,uint32_t *);

/* Prepare numeric outputs before committing or stopping a voice. The
 * registered actor's GetPosition virtual retains its scratch writes. */
static gh_scene_step_status gh_roulette_r103_geometry(const gh_roulette_placement *choice,
 const gh_title_player_view *player,const gh_title_player_view *target,
 const void *elf,size_t elf_bytes,float *player_yaw,float *target_yaw,float out[4],int *accepted,uint32_t *pc)
{
 float from[3],to[3];memcpy(from,player->alias_f0,12);
 for(unsigned i=0;i<3;i++)if(!isfinite(from[i])){*pc=0x1f7eb0;return GH_SCENE_STEP_UNSUPPORTED;}
 if(gh_enemy_target_position_00275978(target,to)){*pc=0x275978;return GH_SCENE_STEP_UNSUPPORTED;}
 float x=gh_rc7_add(from[0],-to[0]),z=gh_rc7_add(from[2],-to[2]);
 float distance=gh_rc7_add(gh_rc7_mul(x,x),gh_rc7_mul(z,z));
 if(!isfinite(distance)){*pc=0x1f7eb0;return GH_SCENE_STEP_UNSUPPORTED;}
 if(distance>gh_reel_range_squared(gh_rc7_word(target->bytes+0x564),1)){*accepted=0;*pc=0;return GH_SCENE_STEP_OK;}
 if(gh_rc7_word(player->bytes+0x698)||gh_rc7_word(player->bytes+0x6a0)){
  *pc=gh_rc7_word(player->bytes+0x698)?0x12ac28:0x12b928;return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(!choice->align){*accepted=1;*pc=0;return GH_SCENE_STEP_OK;}
 float delta;
 if(gh_enemy_target_position_00275978(target,to)){*pc=0x275978;return GH_SCENE_STEP_UNSUPPORTED;}
 if(gh_player_target_angle_002da038(elf,elf_bytes,from,to,gh_rc7_float(player->bytes+0x104),3.1415927f,&delta,pc))return GH_SCENE_STEP_UNSUPPORTED;
 if(gh_id_angle_reference_001f7d48(gh_rc7_add(gh_rc7_float(player->bytes+0x104),delta),player_yaw)){
  *pc=0x1f7d48;return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(gh_enemy_target_position_00275978(target,to)){*pc=0x275978;return GH_SCENE_STEP_UNSUPPORTED;}
 if(gh_player_target_angle_002da038(elf,elf_bytes,to,from,gh_rc7_float(target->bytes+0x104),3.1415927f,&delta,pc))return GH_SCENE_STEP_UNSUPPORTED;
 if(gh_id_angle_reference_001f7d48(gh_rc7_add(gh_rc7_float(target->bytes+0x104),delta),target_yaw)){
  *pc=0x1f7d48;return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(gh_enemy_target_position_00275978(target,to)){*pc=0x275978;return GH_SCENE_STEP_UNSUPPORTED;}
 float bearing,euler[3]={0},rotation[16],local[3]={choice->x,0,choice->z};
 x=gh_rc7_add(from[0],-to[0]);z=gh_rc7_add(from[2],-to[2]);
 if(gh_game_angle_001f8180(x,z,&bearing,GH_CAMERA_NATIVE_BINARY32_REFERENCE,pc))return GH_SCENE_STEP_UNSUPPORTED;
 euler[1]=bearing;
 if(gh_actor_matrix_rotation_00147728(euler,0,rotation,GH_STATIC_BINARY32_REFERENCE,pc))return GH_SCENE_STEP_UNSUPPORTED;
 if(gh_scene_at_apply_world_001508d8(rotation,local,out)){*pc=0x30a2b0;return GH_SCENE_STEP_UNSUPPORTED;}
 if(gh_enemy_target_position_00275978(target,to)){*pc=0x275978;return GH_SCENE_STEP_UNSUPPORTED;}
 for(unsigned i=0;i<3;i++){out[i]=gh_rc7_add(to[i],out[i]);if(!isfinite(out[i])){*pc=0x30a2b0;return GH_SCENE_STEP_UNSUPPORTED;}}
 *accepted=1;*pc=0;return GH_SCENE_STEP_OK;
}
static gh_scene_step_status gh_roulette_r103_target_command(unsigned command,
 gh_roulette_end_sound stop_sound,void *context,const gh_enemy_ems_live *live,
 gh_boot_work *work,gh_game_init_state *init,uint32_t handle,gh_title_player_view *player,
 const gh_player_tail_target_slot *slot,const void *elf,size_t elf_bytes,uint32_t *pc)
{
 if(!pc)return GH_SCENE_STEP_ARGUMENT;*pc=0x125f38;
 gh_roulette_placement choice;
 switch(command){
 case 1: choice=(gh_roulette_placement){0x18,1,0,2.5f};break;       /* 1260D8 */
 case 2: choice=(gh_roulette_placement){0x1d,1,0,3.3f};break;       /* 1260FC */
 case 3: choice=(gh_roulette_placement){0x19,0,0,0};break;          /* 12613C */
 case 7: choice=(gh_roulette_placement){0x20,1,-.14f,1.34f};break;  /* 126198 */
 case 15:choice=(gh_roulette_placement){0x2a,1,0,2.0f};break;       /* 126300 */
 default:return GH_SCENE_STEP_UNSUPPORTED;
 }
 if(!work||work->room!=0x103||!init||!player||!player->bytes||player->size<0x1660||
    player->alias_f0!=player->bytes+0xb0||player->original_vtable214!=0x41d220||
    gh_rc7_word(player->bytes+0x214)!=0x41d220||
    (gh_rc7_word(player->bytes+0x2fe)&0xffffu)!=0x100||gh_rc7_word(player->bytes+0x2f4)!=0x00012b00)
  return GH_SCENE_STEP_UNSUPPORTED;
 if(!handle&&!gh_rc7_word(player->bytes+0x640)){*pc=0;return GH_SCENE_STEP_OK;}
 const gh_title_player_view *target=gh_roulette_r103_owner(live,work,init,handle);
 if(!target||!slot||slot->known!=1||slot->view!=target||slot->expected_guest_token!=handle||
    gh_rc7_word(player->bytes+0x640)!=handle||!target->bytes||target->size<0x168c||
    (gh_rc7_word(target->bytes+0x2fe)&0xffffu)!=0x204||target->original_vtable214!=0x4479c8||
    gh_rc7_word(target->bytes+0x214)!=target->original_vtable214)
  return GH_SCENE_STEP_UNSUPPORTED;
 /* 125FF0 only changes the range for 260, 264, 265 and 26A.
  * The two registered EM14/15 actors use the ordinary 49 test. */
 const gh_enemy_request *request=&live->enemy202->entry.request;
 if(request->entry_number<2&&
    (gh_rc7_word(target->bytes+0x564)!=request->dependency_kind||
     (gh_rc7_word(target->bytes+0x640)&0xffffu)!=request->entry_number))
  return GH_SCENE_STEP_UNSUPPORTED;
 fenv_t env;if(feholdexcept(&env))return GH_SCENE_STEP_UNSUPPORTED;
 if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_SCENE_STEP_UNSUPPORTED;}
 int accepted=0;float pyaw=0,tyaw=0,out[4];
 const gh_scene_step_status status=gh_roulette_r103_geometry(&choice,player,target,elf,elf_bytes,&pyaw,&tyaw,out,&accepted,pc);
 if(fesetenv(&env))return GH_SCENE_STEP_UNSUPPORTED;
 if(status||!accepted)return status;
 uint8_t *p=player->bytes;
 /* Only 126300 reaches the 12651C sound stop in this group. */
 if(command==15){
  if(!stop_sound){*pc=0x2cbba0;return GH_SCENE_STEP_UNSUPPORTED;}
  const gh_scene_step_status ended=stop_sound(context,p,pc);
  if(ended)return ended;
 }
 memcpy(p+0x2f4,&(uint32_t){(uint32_t)choice.action<<8},4);
 memcpy(p+0x54c,&(uint32_t){0x41f00000},4);
 memset(p+0x165c,0,4);p[0x648]=0x5a;
 if(choice.align){
  memcpy(p+0x104,&pyaw,4);memcpy(target->bytes+0x104,&tyaw,4);
  memcpy(player->alias_f0,out,4);memcpy(player->alias_f0+8,out+2,4);
 }
 return GH_SCENE_STEP_OK;
}
#endif
