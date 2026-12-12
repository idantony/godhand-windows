#ifndef GH_ROULETTE_R103_OWNER_H
#define GH_ROULETTE_R103_OWNER_H
#include "../core/game_enemy_ems.h"
#include "../core/game_enemy_row2.h"
/* 124540 selects the EMS ledger, not just the two optional boss aliases.
 * Retain only the same currently registered actor/model generation. */
static inline const gh_title_player_view *gh_roulette_r103_owner(const gh_enemy_ems_live *live,
 const gh_boot_work *work,const gh_game_init_state *init,uint32_t handle)
{
 if(!live||!work||!init||!handle||work->room!=0x103||!live->enemy202||
    !live->actor||!live->model||live->held_weapon||live->devil)return NULL;
 const gh_enemy_entry *entry=&live->enemy202->entry;
 if(entry->handle!=handle||live->actor!=&entry->object||
    live->model!=&entry->initialize.model.model||entry->b.work!=work||entry->b.init!=init||
    !gh_enemy204_is_r103_entry(&entry->request,work->room)||
    !gh_enemy_entry_model_is_registered(live->model))return NULL;
 return &entry->object.view;
}
#endif
