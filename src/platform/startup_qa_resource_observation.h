#ifndef GH_STARTUP_QA_RESOURCE_OBSERVATION_H
#define GH_STARTUP_QA_RESOURCE_OBSERVATION_H
#include "native_enemy_observation.h"
#include "../core/game_init.h"
#include "../core/game_title_player.h"
#include <string.h>
/* Ready is established by the host/room lifecycle, never by nonzero values. */
static inline void gh_startup_qa_read_resources(gh_native_resource_observation *out,int ready,
 const gh_game_init_state *init,gh_core_save_view save,const gh_boot_work *work,
 const gh_title_player_view *player,int player_ready)
{
 memset(out,0,sizeof(*out));
 if(!ready||!init||!work||!save.bytes||save.size<GH_CORE_SAVE_BYTES)return;
 memcpy(out->heat_bits,init->heat,12);out->heat_mode=init->heat[0x10];
 memcpy(&out->heat_level,init->heat+0x14,4);
 memcpy(&out->money,save.bytes+0x20,4);memcpy(&out->ledger_count,save.bytes+0x24,4);
 memcpy(&out->last_award_kind,(const uint8_t *)work+0x610,4);out->known=1;
 if(!player_ready||!player||!player->bytes||player->size<0x15f8)return;
 memcpy(&out->player_event4f0,player->bytes+0x4f0,4);
 memcpy(&out->player_flags15f4,player->bytes+0x15f4,4);out->player_known=1;
}
#endif
