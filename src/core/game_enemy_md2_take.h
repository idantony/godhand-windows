#ifndef GH_GAME_ENEMY_MD2_TAKE_H
#define GH_GAME_ENEMY_MD2_TAKE_H
#include "game_enemy_actor.h"

int gh_enemy_r105_md2_interrupted_melee(const gh_enemy_actor *);
int gh_enemy_md2_issued_rear(const gh_enemy_actor *);
int gh_enemy_md2_issued_getup(const gh_enemy_actor *);
int gh_enemy_md2_grounded_getup(const gh_enemy_actor *,unsigned rank);
/* Validate the retained 930 Take after the Move timer sweep. */
int gh_enemy_r102_md4_square_recoil(const gh_enemy_actor *,const gh_title_player_view *);
int gh_enemy_r102_md4_square_critical(const gh_enemy_actor *,const gh_title_player_view *);
int gh_enemy_r103_md2_forward45_square_critical(const gh_enemy_actor *,const gh_title_player_view *);
int gh_enemy_r103_md2_guard_sound_request(const gh_actor_model *,const gh_motion_sound_request *);
int gh_enemy_r103_md2_melee_counter_sound_request(const gh_actor_model *,const gh_motion_sound_request *);
int gh_enemy_r105_md2_amplified_square_move(const gh_enemy_actor *,const gh_title_player_view *);
int gh_enemy_r103_md2_amplified_square_move(const gh_enemy_actor *,const gh_title_player_view *);
int gh_enemy_r103_md2_lethal_attack(const gh_enemy_actor *);
int gh_enemy_r103_md2_jump_square(const gh_enemy_actor *,const gh_title_player_view *,int post);
int gh_enemy_md2_jump_critical_post(const gh_actor_model *);
/* 24DB6C can select 24E75C from a non-amplified Give12. */
int gh_enemy_r103_md2_triangle_rear_move(const gh_enemy_actor *,const gh_title_player_view *);
#endif
