#ifndef GH_GAME_OM_FACTORY_H
#define GH_GAME_OM_FACTORY_H
#include "game_scene_placements.h"
#include "game_objects.h"
#include "game_effects.h"
#include "game_om_sub.h"
#include "game_title_player.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Nativehandle kind distinct from scrollmesh1/player2. No guestvtable call. */
enum {GH_ROOM_OBJECT_OM=3};
/* Verified30FE68 branches sharing316150/790/1C9140/42AA98. */
/* The original 1C96BC parked family is distinct from 1C96A8 ground
 * weapons. 375..37A all use the same 316150 creator and ordinary Init;
 * none takes the special 3AE/3B7..3BA effect-registration branches. */
static inline int gh_om_parked_weapon_kind(unsigned kind)
{return (kind>=0x3a8&&kind<=0x3ab)||kind==0x3ae||kind==0x3b4;}
static inline int gh_om_ground_weapon_kind(unsigned kind)
{return kind==0x363||(kind>=0x375&&kind<=0x37a);}
static inline int gh_om_placed_weapon_kind(unsigned kind)
{return kind==0x382||gh_om_parked_weapon_kind(kind)||gh_om_ground_weapon_kind(kind);}
struct gh_om_initializer_bindings;struct gh_om_init_state;
struct gh_enemy_entry;
typedef struct {gh_room_pools *pools;const gh_boot_work *work;const gh_room_state *room_state;
 gh_game_objects *objects,*room_objects;uint8_t *factory_serial;
 const gh_object_resource_bindings *resources;const struct gh_om_initializer_bindings *initializer;} gh_om_factory_bindings;
typedef struct {gh_room_arena_allocation allocation;gh_title_player_view view;
 gh_om_placement_record source;gh_object_view resource;gh_object_resource_load resource_load;gh_game_objects *resource_manager;uint32_t handle,stage;uint8_t acquired,registered;struct gh_om_init_state *initialization;
 /* Real runtime CreateObj has no OMS record. These are call arguments,
  * never a fabricated placement source or a copied second actor owner. */
 uint16_t runtime_kind,runtime_resource_id;uint8_t runtime_created;
 uint8_t casino_range_long; /* R001 original1C25A0 bit4, safe cOmea adjunct. */
 /* Minted by the native 316540 -> 1C0068 constructor, before registration. */
 struct gh_om_factory *r007_card_factory;uint8_t r007_card_rank,r007_card_initialized;
 const struct gh_motion_sound_request *r007_card_sound;
 const struct gh_om_factory *item_factory;
 uint32_t item_creator,item_constructor;uint16_t item_kind;
 /* Original 1C1E00 display-book birth; the parent handle is never an item id. */
 struct gh_om_factory *r204_book_factory;uint32_t r204_book_parent;
 struct gh_om_factory *r300_3b3_factory;
 struct gh_om_factory *cannon3b2_factory;gh_om_sub_binding cannon3b2_motion;
 const struct gh_motion_sound_request *r301_ball_sound_call;uint8_t r301_ball_sound_complete;
 const struct gh_om_frame_state *r700_casket_pending_frame;
 uint32_t r700_casket_reward_parent; /* generation-bearing native producer receipt */
 struct gh_om_factory *r500_1a_factory;uint32_t r500_1a_parent_handle;
 const struct gh_enemy_entry *r506_parent;struct gh_om_factory *r506_factory;uint32_t r506_parent_handle;
 const struct gh_enemy_entry *em11_parent;struct gh_om_factory *em11_factory;uint32_t em11_parent_handle;
 gh_game_objects *em11_bank_owner;gh_object_view em11_bank_resource;
 /* Retain the parent bank registration until its actual child dtor. */
 gh_game_effects *em11_deferred_effects;gh_effect_view em11_deferred_bank;unsigned em11_deferred_esp;
} gh_om_object;
typedef struct gh_om_factory {gh_om_factory_bindings bindings;gh_om_object *objects;size_t capacity,count;
 uint32_t frontier,detail;uint8_t bound;void *runtime_pending;
 /* A placed Init can itself call originalCreateObj; retain its reserved slot. */
 gh_om_object *placement_pending;} gh_om_factory;
gh_scene_placement_status gh_om_factory_bind(gh_om_factory *,const gh_om_factory_bindings *,size_t capacity);
/* Real300 door allocation/constructor and originalfactory resourceprefix.
 * Unknown classes stop attheiractualcreator; virtual1B7118 remainsunported.
 * Retries resume partialobject and neverrepeatserial/acquire/register. */
gh_scene_placement_status gh_om_factory_create_record(gh_om_factory *,const gh_om_placement_record *,int *original_nonnull);
typedef struct {gh_om_factory *factory;gh_om_object *object;uint16_t kind,resource_id;
 uint8_t bound,complete;} gh_om_runtime_create;
/* One original30FA98 invocation, initially zero companion. A repeated call
 * retries/completes the SAME invocation; a new original call uses a fresh
 * companion. Returns constructed+registered object BEFORE virtualInit44.
 * Supports observed runtime 3EB, 376, 3BE and 3D6 calls with idFFFF.
 * Factory storage must already reserve native capacity for runtime objects. */
/* R501 native CreateObj(3B2/427,FFFF) returns the registered object;
 * its separate original virtualInit calls use these retryable adapters. */
gh_scene_placement_status gh_om_factory_initialize_runtime_3b2_001b37d0(gh_om_factory *, gh_om_object *);
gh_scene_placement_status gh_om3b2_set_move_001b3910(gh_om_object *,const float rotation[4],const float velocity[4],float fall,uint32_t *pc);
gh_scene_placement_status gh_om_factory_initialize_runtime_427_001b6fb8(gh_om_factory *, gh_om_object *);
/* Display only: the real casket awards the skill, not this cOm. */
struct gh_se_voice_engine;
const gh_om_factory *gh_om_r204_book_owner(const gh_om_object *);
gh_scene_placement_status gh_om_factory_initialize_runtime_book_001b6fb8(gh_om_factory *, gh_om_object *,
                                                                         uint32_t *);
gh_scene_placement_status gh_om_r204_book_configure(gh_om_object *, const gh_om_object *, uint32_t *);
gh_scene_placement_status gh_om_r204_book_lift(gh_om_object *, const gh_om_object *, uint32_t *);
gh_scene_placement_status gh_om_r204_book_mark(gh_om_object *, const gh_om_object *,
                                               struct gh_se_voice_engine *, uint32_t *);

gh_scene_placement_status gh_om_factory_initialize_runtime_350(gh_om_factory *,gh_om_object *);
gh_scene_placement_status gh_om_factory_initialize_runtime_mount_001a7820(gh_om_factory *,gh_om_object *);
struct gh_enemy_entry;
gh_scene_placement_status gh_om_factory_create_r605_em11_3b8(gh_om_factory *,gh_om_runtime_create *,const struct gh_enemy_entry *,gh_om_object **);

gh_scene_placement_status gh_om_factory_create_r203_em0b_3be(gh_om_factory *,gh_om_runtime_create *,const struct gh_enemy_entry *,gh_om_object **);
gh_scene_placement_status gh_om_factory_create_r801_3be(gh_om_factory *,gh_om_runtime_create *,const struct gh_enemy_entry *,gh_om_object **);
gh_scene_placement_status gh_om_factory_create_r704_3be(gh_om_factory *,gh_om_runtime_create *,const struct gh_enemy_entry *,gh_om_object **);
gh_scene_placement_status gh_om_factory_create_r406_3be(gh_om_factory *,gh_om_runtime_create *,const struct gh_enemy_entry *,gh_om_object **);
gh_scene_placement_status gh_om_factory_create_r202_em50_3be(gh_om_factory *,gh_om_runtime_create *,const struct gh_enemy_entry *,gh_om_object **);
gh_scene_placement_status gh_om_factory_create_transform_3be(gh_om_factory *,gh_om_runtime_create *,
 const struct gh_enemy_entry *,gh_om_object **);
gh_scene_placement_status gh_om_factory_create_0030fa98(gh_om_factory *,gh_om_runtime_create *,uint16_t kind,uint16_t resource_id,gh_om_object **original_object);
gh_scene_placement_status gh_om_factory_initialize_runtime_ticket_001c0128(gh_om_factory *,gh_om_object *);
gh_scene_placement_status gh_om_factory_initialize_runtime_364(gh_om_factory *,gh_om_object *);
gh_scene_placement_status gh_om_factory_initialize_runtime_3eb(gh_om_factory *,gh_om_object *,int *original_return);
gh_scene_placement_status gh_om_factory_initialize_runtime_376(gh_om_factory *,gh_om_object *);
gh_scene_placement_status gh_om_factory_initialize_runtime_3bb(gh_om_factory *,gh_om_object *);
gh_scene_placement_status gh_om_factory_initialize_runtime_3bd(gh_om_factory *,gh_om_object *);
gh_scene_placement_status gh_om_factory_initialize_runtime_3be(gh_om_factory *,gh_om_object *);
/* Gold carried by the three R101 placements in the original item award table. */
/* Physical coin leaves; transformed-player sound remains2:C8. */
typedef struct {
  uint16_t value;
  uint8_t program;
} gh_om_currency_benefit;
const gh_om_currency_benefit *gh_om_currency_benefit_001c0678(uint32_t kind);
unsigned gh_om_runtime_currency_value(uint32_t kind);
int gh_om_runtime_currency_item(const gh_om_object *);
unsigned gh_om_placed_currency_value(int16_t room,uint32_t kind);
/* Same cOmItem currency class, whether OMS-placed or restored by CreateObj.
 * Does not classify currency as an automatic field pickup. */
int gh_om_currency_item(const gh_om_object *,int16_t room);
/* Original item-class OMS placement/fixed position, independently of payout. */
int gh_om_placed_item_class(const gh_om_object *,int16_t room);
/* Authored runtime kinds with the ordinary 1C24E8 collection path. */
int gh_om_runtime_field_item(uint32_t kind);
/* Number of 1FAB50 calls from the three roulette pickup leaves of 1C0678. */
unsigned gh_om_roulette_orbs(uint32_t kind);
/* Class support is independent of the original pickup benefit. E2 uses the
 * original 312238 -> 316540 -> 1C0068 factory branch. */
int gh_om_item_factory_class(uint16_t kind);
int gh_om_runtime_item_class(const gh_om_object *);
int gh_om_runtime_item_resource(const gh_om_object *);
/* Physical3DA/3DB shared Init, independently of encoded reward support. */
int gh_om_runtime_casket_item(const gh_om_object *);
int gh_om_r700_reward_casket_resource(const gh_om_object *);
int gh_om_r700_reward_casket(const gh_om_object *);
int gh_om_r204_reward_ticket(const gh_om_object *);
int gh_om_r500_rescue_ticket(const gh_om_object *);
int gh_om_red_book_ticket(const gh_om_object *);
int gh_om_r104_skill_ticket(const gh_om_object *);
int gh_om_book_ticket(const gh_om_object *);
int gh_om_r302_placed_roulette(const gh_om_object *);
int gh_om_r301_key_casket(const gh_om_object *);
const gh_om_object *gh_om_r301_ball_sound_owner(const gh_actor_model *,const gh_om_factory **);
int gh_om_r301_ball_sound_request(const gh_actor_model *,const struct gh_motion_sound_request *);
/* Exact original EM65 DAT@371C pinned companion, not an external OM DAT. */
int gh_om_r704_37e_resource(const gh_om_object *);
int gh_om_r506_37a_resource(const gh_om_object *);
int gh_om_ev7b_36e_view(const gh_object_view *);
int gh_om_r700_36a_resource(const gh_om_object *);
int gh_om_ev7b_36e_resource(const gh_om_object *);
gh_scene_placement_status gh_om_ev7b_36e_abort_prefix(gh_om_factory *,gh_om_object *);
int gh_om_runtime_pickup_supported(int16_t room,uint16_t kind);
/* Current registered cOmItem owner and acquired resource, never a borrowed
 * actor/vtable resemblance. Establishes registry lifetime before raw reads. */
int gh_om_factory_runtime_item_owner(const gh_om_factory *,const gh_title_player_view *,
 uint16_t kind,const gh_om_object **original_object);
gh_scene_placement_status gh_om_factory_initialize_runtime_item_001c0128(gh_om_factory *,gh_om_object *,int *original_return);
gh_scene_placement_status gh_om_factory_initialize_runtime_3d6(gh_om_factory *,gh_om_object *,int *original_return);
gh_scene_placement_status gh_om_factory_object_view(const gh_om_factory *,uint32_t handle,gh_title_player_view *);
/* Native abort of this constructor-only prefix. No originalvirtualInit ran;
 * releases acquiredreference and SAMEarena, unregistering ONLYownhandles. */
gh_scene_placement_status gh_om_factory_release(gh_om_factory *);
/* Discard descriptors only after the ordinary room retirement has released
 * every object, resource reference and allocation. */
gh_scene_placement_status gh_om_factory_release_retired(gh_om_factory *);
/* Instantaneous original1C9D24 landing producer; not a retained lifetime gate. */
struct gh_actor_model;
const gh_om_object *gh_om_landing_363_owner(const struct gh_actor_model *,const gh_title_player_view *);
#ifdef __cplusplus
}
#endif
#endif
