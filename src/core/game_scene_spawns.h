#ifndef GH_GAME_SCENE_SPAWNS_H
#define GH_GAME_SCENE_SPAWNS_H
#include "game_init.h"
#ifdef __cplusplus
extern "C" {
#endif
/* ExactnextCreateObj inputs andsaveditemdata; no fabricatednativeobject. */
typedef struct {uint32_t index;uint16_t stage,kind,serial,extra;
 uint8_t flags;int8_t yaw_two_degrees;int16_t position_tenths[3];} gh_saved_item_spawn;
typedef enum {GH_SPAWN_OK,GH_SPAWN_ARGUMENT,GH_SPAWN_BOUNDS,GH_SPAWN_UNSUPPORTED,GH_SPAWN_FOUND} gh_saved_item_spawn_status;
gh_saved_item_spawn_status gh_core_save_translate_items_001fb4d8(gh_core_save_view save,
 uint16_t destination,uint16_t source,const float matrix[16],uint32_t *frontier);
/* Scan the 128 serialized slots starting at first_slot (128 denotes the end).
 * A matching slot returns GH_SPAWN_FOUND and its decoded fields.
 * The room loader advances only after it finishes restoring that object. */
gh_saved_item_spawn_status gh_core_save_next_room_item(gh_core_save_view,
 uint16_t room,unsigned first_slot,gh_saved_item_spawn *pending);
/* Bounded integer-significand ChopZero reference, as in enemy placement.
 * XYZ: signed16 * binary32(3DCCCCCD); yaw: signed8 * 2 * binary32(3C8EFA35).
 * No host floating operations: caller rounding mode/exception flags unchanged.
 * This is the existing PCSX2 numerical reference, not PS2 hardware proof.
 * All pointers are required; argument errors leave both outputs untouched. */
gh_saved_item_spawn_status gh_saved_item_decode_pose(const gh_saved_item_spawn *,
 uint32_t xyz[3],uint32_t *yaw);

gh_saved_item_spawn_status gh_core_save_spawn_items_001fb330(gh_core_save_view,
 uint16_t room,gh_saved_item_spawn *pending,uint32_t *frontier);
#ifdef __cplusplus
}
#endif
#endif
