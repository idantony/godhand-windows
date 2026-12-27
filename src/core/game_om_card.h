#ifndef GH_GAME_OM_CARD_H
#define GH_GAME_OM_CARD_H
#include "game_om_initialize.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Original 316700 -> 1C8F80, shared by all five suit/back classes. */
int gh_om_card_resource(const gh_om_object *);
gh_scene_placement_status gh_om_card_construct_001c8f80(void *, size_t, gh_title_player_view *);
gh_scene_placement_status gh_om_card_initialize_001c8ff0(gh_om_init_state *, gh_om_object *,
                                                         const gh_om_initializer_bindings *, unsigned,
                                                         int *);
gh_scene_placement_status gh_om_factory_initialize_runtime_card_001c8ff0(gh_om_factory *, gh_om_object *,
                                                                         unsigned, int *);
struct gh_motion_sound_request;
const gh_om_object *gh_om_card_registered_owner(const gh_actor_model *, const gh_om_factory **);
int gh_om_card_sound_request(const gh_actor_model *, const struct gh_motion_sound_request *);
/* One real cBlackJack card record; native pointer replaces guest +0. */
typedef struct {
  gh_om_object *object;
  uint32_t flags;
} gh_blackjack_card_slot;
gh_scene_placement_status gh_blackjack_card_face_001d0c98(gh_blackjack_card_slot *, int up, int animated);
gh_scene_placement_status gh_blackjack_card_move_001d0ce8(gh_blackjack_card_slot *);
#ifdef __cplusplus
}
#endif
#endif
