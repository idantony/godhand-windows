#ifndef GH_ROULETTE_R103_OWNER_H
#define GH_ROULETTE_R103_OWNER_H
#include "../core/game_enemy_ems.h"
/* 124540 selects a live actor from the EMS ledger. The model, handle and
 * original request are proved by the factory and manager, independently of
 * the placement number or which room happened to load this enemy. */
static inline const gh_title_player_view *gh_roulette_target_owner(const gh_enemy_ems_live *live,
                                                                   const gh_boot_work *work,
                                                                   const gh_game_init_state *init,
                                                                   uint32_t handle)
{
 if(!live||!handle||!live->enemy202||!live->model||live->held_weapon||live->devil)return NULL;
 const gh_enemy_entry *entry=&live->enemy202->entry;
 if(entry->handle!=handle||live->actor!=&entry->object||live->model!=&entry->initialize.model.model||
    !gh_enemy_entry_matches_spawn(entry,work,init))return NULL;
 return &entry->object.view;
}
#endif
