#ifndef GH_GAME_PLAYER_ATTACK_HITAREA_H
#define GH_GAME_PLAYER_ATTACK_HITAREA_H
#include "game_hitarea_shapes.h"

#ifdef __cplusplus
extern "C" {
#endif
/* The PL00 motion producer and 10A438 must agree even on the final
 * sample, when PL00 has already cleared the action bytes. */
typedef struct gh_player_reel_attack {
  uint32_t entry, initial_rate, contact_rate;
  uint16_t offset, power, flags;
  uint8_t action, shape, effect, cost, bind_first, radial;
} gh_player_reel_attack;

const gh_player_reel_attack *gh_player_reel_attack_for(uint32_t entry);
int gh_player_radial_give_side(const gh_title_player_view *player,unsigned side);
int gh_player_command7_give_side(const gh_title_player_view *player,unsigned side);
/* Original 10A438 after the motion sequence publishes player+3AC.
 * Class 0 uses the same five Give DamageUnits created by player Init. */
gh_hitarea_status gh_player_attack_hitarea_0010a438(
    const gh_title_player_view *, const gh_hitarea_object give[5], uint32_t *frontier);
#ifdef __cplusplus
}
#endif
#endif
