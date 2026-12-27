#ifndef GH_GAME_EVENT_ACTOR_EXTRA_H
#define GH_GAME_EVENT_ACTOR_EXTRA_H

#include "game_event_actor_factory.h"
#include "game_event_player_reset.h"
#include "game_player_child_attach.h"
#include "game_actor_external_parent.h"
#include "game_math_globals.h"
#include "game_player_springs.h"
#include "game_om_factory.h"
#include "se_voice.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef gh_game_event_status (*gh_event_actor_weapon_parent)(void *,
    const gh_event_weapon_attachment *, gh_actor_model *parent, unsigned part,
    const uint32_t position[3], const uint32_t rotation[3], uint32_t *frontier);

typedef struct {
    gh_event_actor_factory *factory;
    const gh_title_player_view *player;
    gh_game_player_child *child;
    gh_player_child_attachment *attachment;
    const gh_event_weapon_slot *weapon_slot;
    gh_core_save_view save;
    gh_event_actor_weapon_parent attach_weapon;
    void *weapon_context;
    gh_event_actor_roster *roster;
    const gh_event_actor_create *creation;
    const gh_game_math_globals *math;
    gh_om_factory *om_factory;
    gh_se_voice_engine *voices;
    const void *boot_elf;
    size_t boot_elf_size;
} gh_event_actor_extra_bindings;

typedef struct {
    gh_event_actor_extra_bindings bindings;
    gh_player_child_attachment previous;
    uint32_t old_250, old_2f0, old_2088, old_20d4;
    const gh_event_weapon_attachment *weapon;
    uint8_t bound, stage, mesh_cursor, retargeted, weapon_started;
    gh_actor_external_parent_set row_parts[20]; /* EL pairs, EV33 followers, then EV20 EL6E two-eye link. */
    uint8_t row_stage[16], row_mesh_cursor[6];
    gh_event_actor_factory olivia_accessory;
    gh_event_actor_factory ev04_accessory[3];
    gh_event_actor_factory *ev04_el18_accessory;
    gh_actor_external_parent_set accessory_parts;
    uint32_t accessory_handle;
    uint8_t olivia_stage;
    gh_event_spring_profile pendulum_profile;
    gh_event_spring_profile ev04_pendulums[3];
    gh_event_spring_profile ev04_accessory_springs[3];
    gh_actor_model *pendulum_parent;
    uint8_t one_body_mesh[2];
    uint8_t finish_stage;
    uint8_t el05_stage;
    gh_actor_model *jacket_parent;
    gh_game_player_child *el03_jacket; /* EL03 row+38, borrowed GetJacket identity. */
    gh_om_runtime_create ev7b_36e;
    uint8_t ev7b_36e_stage;
} gh_event_actor_extra;

/* Registered native EL4D body; its event source identity is EM76. */
const gh_event_actor_factory *gh_event_actor_ev7b_el4d_owner(const gh_actor_model *);
gh_game_event_status gh_event_actor_extra_release_ev7b_36e(gh_event_actor_extra *, gh_actor_model *,
                                                           uint32_t *);

/* Borrow the same published player, jacket attachment and known weapon slot.
 * Keep the original player/model owners alive until after extra_abort. */
gh_game_event_status gh_event_actor_extra_bind(gh_event_actor_extra *, const gh_event_actor_extra_bindings *);
/* Rebind the original jacket to the selected event actor's part17. */
gh_game_event_status gh_event_actor_extra_attach_jacket_00100ed8(gh_event_actor_extra *, gh_actor_model *);
gh_game_event_status gh_event_actor_extra_run(void *, const gh_event_actor_create_request *,
    uint32_t handle, int *original_success, uint32_t *frontier);
gh_game_event_status gh_event_actor_extra_finish(void *, uint32_t *frontier);
/* Restore the previous jacket attachment before releasing the event models.
 * A positive weapon provider must release its own external link first. */
gh_game_event_status gh_event_actor_extra_abort(gh_event_actor_extra *);

#ifdef __cplusplus
}
#endif
#endif
