#include "game_player_idle_target.h"
#include "game_action_button_set.h"
#include <fenv.h>
#include <math.h>
#include <string.h>

static uint16_t half(const void *p){uint16_t value;memcpy(&value,p,2);return value;}
static uint32_t word(const void *p){uint32_t value;memcpy(&value,p,4);return value;}
static float number(const void *p){float value;memcpy(&value,p,4);return value;}
static gh_player_target_status stop(uint32_t *f,uint32_t entry,gh_player_target_status status)
{
    *f=entry;
    return status;
}

static gh_player_target_status height_vector(const gh_player_target_bindings *bindings,
    const gh_title_player_view *player,const gh_title_player_view *target,uint32_t handle,
    float scratch[3],const uint8_t **position,uint32_t *f)
{
    if(!target->alias_f0||target->size<0x568||
       target->original_vtable214!=word(target->bytes+0x214))
        return stop(f,0x123c08,GH_PLAYER_TARGET_ARGUMENT);
    switch(target->original_vtable214){
    case 0x427cf0: {
      /* 123C08 invokes +68, not +80. The real OM359 search and this
         * second virtual must use the same registered hitarea/shape point.
         * Reuse the existing 1AA058 adapter with its factory/source proof;
         * a bare lookalike view cannot authorize this virtual. */
      if (!bindings || bindings->player != player || !handle)
        return stop(f, 0x123c08, GH_PLAYER_TARGET_UNSUPPORTED);
      const gh_player_target selected = {handle, *target};
      const gh_player_target_status e = gh_player_throw_target_position(bindings, &selected, scratch, f);
      if (e)
        return e;
      *position = (const uint8_t *)(const void *)scratch;
      return GH_PLAYER_TARGET_OK;
    }
    case 0x4479c8: {
        /* 275BAC replaces head/arm point Y with the player's Y. */
        if(word(target->bytes+0x564)==0x26a&&target->size>=0x16d4){
            const unsigned n=target->bytes[0x2b4],flags=word(target->bytes+0x16d0);
            *position=n>16||(n>9&&(flags&0x1000000u))||(n>14&&(flags&0x2000000u))?
                player->alias_f0:target->alias_f0;
            return GH_PLAYER_TARGET_OK;
        }
        /* EM64's parts4/37 and EM65's own/child target both inherit
         * the actor root Y (275AC0..275BA8). This123C20 test reads Y only. */
        if((word(target->bytes+0x564)==0x264||word(target->bytes+0x564)==0x265)&&target->size>=0x168c&&
           (uintptr_t)target->alias_f0>=(uintptr_t)target->bytes&&
           (uintptr_t)target->alias_f0-(uintptr_t)target->bytes<=target->size-12){
            *position=target->alias_f0;
            return GH_PLAYER_TARGET_OK;
        }
        float xyz[3];
        gh_player_target_status result=gh_enemy_target_position_00275978(target,xyz);
        if(result)return stop(f,0x275978,result);
        *position=target->bytes+0x1680;
        return GH_PLAYER_TARGET_OK;
    }
    case 0x42aa98:
    case 0x448ca0:
    case 0x44a660:
        /* The original 2A93A8 chain resolves VT+80/+84 to 2A9458. */
        *position=target->alias_f0;
        return GH_PLAYER_TARGET_OK;
    default:return stop(f,0x123c08,GH_PLAYER_TARGET_UNSUPPORTED);
    }
}

static gh_player_target_status idle_target_bound(const gh_player_target_bindings *,
                                                 const gh_title_player_view *, const gh_player_target *,
                                                 const gh_game_init_state *, gh_game_action_buttons *, int,
                                                 int, gh_player_idle_target_result *, uint32_t *);

/* 123D04 calls the attack target's position method, then 1F7EB0
 * measures only XZ when testing the airborne Triangle transition. */
gh_player_target_status gh_player_attack_height_00123d04(
    const gh_player_target_bindings *bindings,const gh_player_target *target,
    int *variant,uint32_t *f)
{
    const gh_title_player_view *player=bindings?bindings->player:NULL;
    if(!player||!player->bytes||player->size<=0x61f||!player->alias_f0||!target||!target->view.bytes||
       target->view.size<0x218||target->view.original_vtable214!=word(target->view.bytes+0x214)||!variant||!f)
        return GH_PLAYER_TARGET_ARGUMENT;
    *f=0;
    *variant=-1;
    float xyz[3];
    const gh_player_target_status status=gh_player_throw_target_position(bindings,target,xyz,f);
    if(status)return stop(f,0x123d04,status);
    const uint8_t *p=player->bytes,*origin=player->alias_f0;
    if(!p[0x61f])return GH_PLAYER_TARGET_OK;
    const float angle=number(p+0x608);
    fenv_t env;
    if(feholdexcept(&env))return stop(f,0x1f7eb0,GH_PLAYER_TARGET_NUMERIC);
    if(fesetround(FE_TOWARDZERO)){
        (void)fesetenv(&env);
        return stop(f,0x1f7eb0,GH_PLAYER_TARGET_NUMERIC);
    }
    volatile float dx=xyz[0]-number(origin),dz=xyz[2]-number(origin+8);
    volatile float dx2=dx*dx,dz2=dz*dz,distance=dx2+dz2;
    volatile float height=xyz[1]-number(origin+4);
    if(fesetenv(&env)||!isfinite(distance)||!isfinite(height)||!isfinite(angle))
        return stop(f,0x123d80,GH_PLAYER_TARGET_NUMERIC);
    if(height>1.2f&&distance<4.0f)*variant=angle>2.3561945f;
    return GH_PLAYER_TARGET_OK;
}

gh_player_target_status gh_player_scan_close_action_00123ba8(
    const gh_player_target_bindings *targets,const gh_game_init_state *init,
    gh_game_action_buttons *buttons,gh_player_idle_target_result *result,uint32_t *f)
{
    if(!targets||!init||!result||!f)return GH_PLAYER_TARGET_ARGUMENT;
    gh_player_target nearby;
    gh_player_target_status status=gh_player_enemy_target_00291010(
        targets,init,2.5f,1.57079637f,&nearby,f);
    if(status)return status;
    return idle_target_bound(targets,targets->player,&nearby,init,buttons,0,0,result,f);
}

static gh_player_target_status idle_target_bound(const gh_player_target_bindings *bindings,
    const gh_title_player_view *player,const gh_player_target *nearby,
    const gh_game_init_state *init,gh_game_action_buttons *buttons,
    int aux_6a0_present,int aux_698_present,
    gh_player_idle_target_result *out,uint32_t *f)
{
    if(!out||!f)return GH_PLAYER_TARGET_ARGUMENT;
    *out=(gh_player_idle_target_result){0};
    *f=0;
    if(!nearby||!nearby->handle)return GH_PLAYER_TARGET_OK;
    if(!player||!player->bytes||player->size<0x15f8||!player->alias_f0||
       !nearby->view.bytes)return GH_PLAYER_TARGET_ARGUMENT;

    const uint8_t *height;float scratch[3];
    gh_player_target_status status=height_vector(bindings,player,&nearby->view,nearby->handle,scratch,&height,f);
    if(status)return status;
    fenv_t env;
    if(feholdexcept(&env))return stop(f,0x123c20,GH_PLAYER_TARGET_NUMERIC);
    if(fesetround(FE_TONEAREST)){
        (void)fesetenv(&env);
        return stop(f,0x123c20,GH_PLAYER_TARGET_NUMERIC);
    }
    volatile float difference=number(player->alias_f0+4)-number(height+4);
    if(fesetenv(&env)||!isfinite(difference))
        return stop(f,0x123c20,GH_PLAYER_TARGET_NUMERIC);

    const uint8_t *target=nearby->view.bytes;
    unsigned kind=half(target+0x2fe);
    if(kind<0x200||kind>=0x2a0||!(half(target+0x3ac)&8)||
       half(target+0x2f4)==0x0202||fabsf(difference)>=.5f)
        return GH_PLAYER_TARGET_OK;

    uint8_t *p=player->bytes;
    uint32_t angle_bits=0x3f490fdb;
    if(p[0x622]&&p[0x61f]&&number(p+0x608)<number(&angle_bits)){
        out->target_640=*nearby;
        p[0x648]=60;
        p[0x2f4]=0;
        p[0x2f5]=14;
        p[0x2f6]=0;
        p[0x2f7]=0;
        out->transitioned=1;
        return GH_PLAYER_TARGET_OK;
    }
    if(aux_6a0_present||aux_698_present)return GH_PLAYER_TARGET_OK;
    if(!init)return stop(f,0x2dbc10,GH_PLAYER_TARGET_ARGUMENT);
    int16_t hp;
    int32_t busy;
    memcpy(&hp,p+0x54a,2);
    memcpy(&busy,init->enemies+0x514,4);
    if(hp<=0||(word(p+0x15f4)&0x400000)||busy>0||init->enemies[0x53c])
        return GH_PLAYER_TARGET_OK;

    const gh_action_set_request request={.priority=10,.life=4,
        .callback_id=0x2dbca0,.argument=nearby->view.bytes};
    unsigned slot;
    if(gh_action_button_set_001f7858(buttons,&request,&out->prompt_emitted,&slot,f)){
        if(!*f)*f=0x1f7858;
        return GH_PLAYER_TARGET_CALLEE;
    }
    return GH_PLAYER_TARGET_OK;
}

gh_player_target_status gh_player_idle_target_00123bf0(const gh_title_player_view *player,
                                                       const gh_player_target *nearby,
                                                       const gh_game_init_state *init,
                                                       gh_game_action_buttons *buttons, int aux_6a0_present,
                                                       int aux_698_present,
                                                       gh_player_idle_target_result *out, uint32_t *f)
{
  return idle_target_bound(NULL, player, nearby, init, buttons, aux_6a0_present, aux_698_present, out, f);
}
