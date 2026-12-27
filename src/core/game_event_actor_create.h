#ifndef GH_GAME_EVENT_ACTOR_CREATE_H
#define GH_GAME_EVENT_ACTOR_CREATE_H

#include "game_event_data_prefix.h"
#include "game_objects.h"
#include "game_room_pools.h"
#include "game_title_player.h"
#include "../platform/task_threads.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef gh_game_event_status (*gh_event_create_actor_view)(
    void *, uint32_t handle, gh_title_player_view *, uint32_t *frontier);

typedef struct {
    const uint8_t *info;
    uint8_t *work;
    const gh_event_data_prefix *data;
    size_t actor_index;
    uint16_t source_kind, create_kind, resource_kind, create_argument;
    gh_object_view loaded_resource;
    unsigned pack_index;
    uint8_t packed_resource;
} gh_event_actor_create_request;

typedef gh_game_event_status (*gh_event_create_factory)(void *, const gh_event_actor_create_request *,
    int *original_nonnull, uint32_t *frontier);
typedef gh_game_event_status (*gh_event_create_initialize)(void *, const gh_event_actor_create_request *,
    uint32_t *handle, uint32_t *frontier);
typedef gh_game_event_status (*gh_event_create_extra)(void *, const gh_event_actor_create_request *,
    uint32_t handle, int *original_success, uint32_t *frontier);
typedef gh_game_event_status (*gh_event_create_finish)(void *, uint32_t *frontier);

typedef struct {
    gh_event_components *components;
    const gh_event_data_prefix *data;
    gh_heap *heap;
    const gh_room_pools *pools;
    const gh_game_objects *objects;
    gh_task_threads *global_threads;
    gh_core_save_view save;
    gh_event_create_actor_view object_view;
    void *context;
    gh_event_create_factory factory;
    void *factory_context;
    gh_event_create_initialize initialize;
    gh_event_create_extra extra;
    void *extra_context;
    /* Zero retains the legacy single-row provider contract. */
    size_t row_limit;
    gh_event_create_finish finish;
    const gh_stage_slots *room_enemy_slots;
} gh_event_actor_create_bindings;

typedef struct {
    gh_event_actor_create_bindings bindings;
    gh_r207_allocation work;
    gh_event_actor_create_request pending;
    size_t object_cursor;
    int32_t task_slot;
    uint32_t frontier;
    gh_game_event_status task_error;
    uint8_t stage, task_entered, task_live;
    /* Native counterpart of work row 0's object pointer. */
    uint32_t first_actor_handle;
    /* Event.rel offset when frontier names the enclosing main-ELF import. */
    uint32_t frontier_rel;
    size_t actor_cursor;
    uint32_t actor_handles[255];
} gh_event_actor_create;

/* Source IDs from EV04's complete original 17-row actor table. */
int gh_event_actor_ev05_ev06_source_kind(int32_t event,size_t row,uint16_t source);
int gh_event_actor_ev08_el5b(int32_t event,size_t row,uint16_t source,uint8_t code);
int gh_event_actor_ev07_shared_source_kind(int32_t event,size_t row,uint16_t source,uint8_t code);
int gh_event_actor_ev04_source_kind(uint16_t);
/* Original event REL7B8 maps71..73 to70 for model-pack lookup only.
 * The authored actor source ID and per-row lifetime remain distinct. */
uint16_t gh_event_actor_pack_dependency(int32_t event,size_t row,uint16_t source,uint8_t code);
int gh_event_actor_packed_enemy(int32_t event,size_t row,uint16_t source,uint8_t code);
int gh_event_actor_ev2c_prop(int32_t event,size_t row,uint16_t source,uint8_t code);
int gh_event_actor_r203_prop(int32_t event,size_t row,uint16_t source,uint8_t code);
int gh_event_actor_authored_03_09_10(int32_t,size_t,uint16_t,uint8_t);
int gh_event_actor_el05_jacket(int32_t,size_t);
/* setId 14E690 classifies the active id at each constructor, event
 * assignment and release. The selected resource pack is independent. */
static inline uint32_t gh_event_actor_category_0014e690(uint16_t kind)
{
    if(kind>=0x100&&kind<0x1ff)return 0x80000000u;
    if(kind>=0x200&&kind<0x300)return 0x40000000u;
    if(kind>=0x300&&kind<0x500)return 0x20000000u;
    if(kind>=0x500&&kind<0x600)return 0x10000000u;
    return kind>=0x600&&kind<0x700?0x800000u:0;
}
/* Shared REL accessory visibility and destruction. */
static inline int gh_event_actor_uses_el_accessory(int event)
{
    return event==0x4c||event==0x6f||event==4||event==7||event==0x11||event==0x13||event==0x14||event==0x15||event==0x19||event==0x20||
        event==0x23||event==0x27||event==0x17||event==0x18||event==0x25||event==0x26||event==0x32||event==0x33||event==0x34||event==0x8a;
}
int gh_event_actor_authored_source_kind(int32_t,size_t,uint16_t,uint8_t);
int gh_event_actor_authored_accessory(const gh_event_actor_create_request *);

/* After the actual Env allocation, run REL+0AC0, +0BA8 and +0D20.
 * Success here means the original create task was registered. Its first
 * actual object request remains strict at 312A80 if the factory is absent.
 * A positive factory result next requires virtual initialization. */
gh_game_event_status gh_event_actor_create_start_002979f0(
    gh_event_actor_create *, const gh_event_actor_create_bindings *, uint32_t *frontier);
/* REL work+44 association as a bounded resource offset. */
gh_game_event_status gh_event_actor_create_work_at(const gh_event_actor_create *,
    size_t actor, const uint8_t **work, size_t *cut_offset);
/* Check the scheduled fiber's strict frontier before the original ready poll. */
gh_game_event_status gh_event_actor_create_task_status(const gh_event_actor_create *, uint32_t *frontier);
/* Host shutdown, after cancelling execution of the main Event controller. */
gh_game_event_status gh_event_actor_create_abort(gh_event_actor_create *);

#ifdef __cplusplus
}
#endif
#endif
