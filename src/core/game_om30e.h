#ifndef GH_GAME_OM30E_H
#define GH_GAME_OM30E_H
#include "game_om303.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef gh_om303_state gh_om30e_state;
gh_scene_placement_status gh_om30e_construct_0018ec98(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om30e_initialize_0018ed30(gh_om30e_state *,gh_om_object *,const gh_om_initializer_bindings *,int *original_return);
gh_scene_placement_status gh_om30e_abort(gh_om30e_state *);
/* 310578 and 310EB8..310F40 select five subclasses of the same box. */
static inline int gh_om_simple_box_kind(unsigned kind){return kind==0x330||kind==0x431||(kind>=0x406&&kind<=0x409);}
static inline uint32_t gh_om_simple_box_vtable(unsigned kind)
{
    static const uint32_t vt[]={0x4205e0,0x4206b0,0x420780,0x420850};
    if(kind==0x330)return 0x425ac0;
    if(kind==0x431)return 0x422b48; /* 183348 */
    return gh_om_simple_box_kind(kind)?vt[kind-0x406]:0;
}
gh_scene_placement_status gh_om_simple_box_construct(unsigned,void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om_simple_box_initialize(gh_om30e_state *,gh_om_object *,const gh_om_initializer_bindings *,int *);
gh_scene_placement_status gh_om326_construct_00199dc0(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om326_initialize_00199e58(gh_om30e_state *,gh_om_object *,const gh_om_initializer_bindings *,int *original_return);
#ifdef __cplusplus
}
#endif
#endif
