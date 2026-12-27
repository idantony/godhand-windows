#include "game_enemy_2a2.h"
#include "game_enemy_row2.h"
#include "game_actor_model_material.h"
#include <string.h>

static void put_word(uint8_t *bytes, uint32_t value)
{
    memcpy(bytes,&value,sizeof(value));
}

static uint32_t word(const uint8_t *bytes)
{
    uint32_t value;
    memcpy(&value,bytes,sizeof(value));
    return value;
}

/* R408 REL42C's actual SetEm0 clears the authored80000000 bit.
 * This is EMA3/MD0 appearance8, independent of its four EM0A escorts. */
int gh_enemy2a2_is_r408_entry(const gh_enemy_request *r, uint16_t room)
{
  return r && room == 0x408 && r->object_kind == 0x2a3 && r->dependency_kind == 0x2a7 && !r->entry_number &&
         r->appearance == 8 && !r->flags && !r->dependency_flags;
}
int gh_enemy2a2_is_later_entry(const gh_enemy_request *r, uint16_t room)
{
  if(gh_enemy2a2_is_r408_entry(r,room))return 1;
  if (!r)
    return 0;
  if (room == 0x701 && r->object_kind == 0x2a2 && r->dependency_kind == 0x2a2 && !r->entry_number &&
      !r->appearance && !r->flags && !r->dependency_flags)
    return 1;
  /* Original stage5 A4 resource, shared313820/284A28 class. SetEm
   * clears the R503 row's authored inactive bit before this request. */
  if (r->object_kind == 0x2a4 && r->dependency_kind == 0x2a2 && !r->flags && !r->dependency_flags)
    return (room == 0x501 && r->entry_number == 15 && r->appearance == 14) ||
           (room == 0x503 && r->entry_number == 22 && r->appearance == 5) ||
           (room == 0x508 && r->entry_number == 10 && r->appearance == 5);
  /* Original R600/R601 A8 MD0/1/2 placements, same313820 class. */
  if (r->object_kind == 0x2a8 && !r->flags && !r->dependency_flags) {
    if (room == 0x600)
      return (r->entry_number == 15 && r->dependency_kind == 0x2a2 && r->appearance == 5) ||
             (r->entry_number == 16 && r->dependency_kind == 0x2a3 && r->appearance == 5) ||
             (r->entry_number == 19 && r->dependency_kind == 0x2a2 && r->appearance == 15);
    if (room == 0x601 && r->appearance == 12)
      return (r->entry_number == 2 && r->dependency_kind == 0x2a2) ||
             (r->entry_number == 3 && r->dependency_kind == 0x2a3) ||
             (r->entry_number == 4 && r->dependency_kind == 0x2a6);
    return 0;
  }
  /* Actual R6062A2 rows retain the same default/appearance5 pair. */
  if (room == 0x606 && r->object_kind == 0x2a2 && r->dependency_kind == 0x2a2 && !r->flags &&
      !r->dependency_flags)
    return ((r->entry_number == 2 || r->entry_number == 14) && !r->appearance) ||
           ((r->entry_number == 10 || r->entry_number == 11 || r->entry_number == 12) &&
            r->appearance == 5);
  if (room != 0x402 || r->object_kind != 0x2a7 || r->appearance != 11 || r->flags || r->dependency_flags)
    return 0;
  static const uint16_t dependencies[] = {0x2a2, 0x2a5, 0x2a3, 0x2a2, 0x2a3, 0x2a2};
  return r->entry_number >= 10 && r->entry_number <= 15 &&
         r->dependency_kind == dependencies[r->entry_number - 10];
}

int gh_enemy2a2_is_r101_entry(const gh_enemy_request *r)
{
    return r && r->object_kind==0x2a3 && r->dependency_kind==0x2a7 && !r->appearance && !r->flags &&
        ((r->entry_number==16 && r->dependency_flags==1) ||
         (r->entry_number==17 && !r->dependency_flags));
}
int gh_enemy2a2_is_r200_entry(const gh_enemy_request *request)
{
    return request && request->object_kind==0x2a3 && request->dependency_kind==0x2a7 &&
        request->appearance==4 && !request->flags &&
        ((request->entry_number==0x19 && !request->dependency_flags) ||
         (request->entry_number==0x1a && request->dependency_flags==1));
}

/* R205 REL A18 uses SetEm for EMS stamp 10, after 8, 9 and 11.
 * Appearance 5 selects the shared 284D70 wait (28/2C, variant 1). */
int gh_enemy2a2_is_r205_entry(const gh_enemy_request *r, uint16_t room)
{
  return room == 0x205 && r && r->object_kind == 0x2a3 && r->dependency_kind == 0x2a7 &&
         r->entry_number == 10 && r->appearance == 5 && !r->flags && !r->dependency_flags;
}

int gh_enemy2a2_is_r204_entry(const gh_enemy_request *request,uint16_t room)
{
    return room==0x204&&request&&request->object_kind==0x2a2&&request->dependency_kind==0x2a2&&
        request->entry_number==0x0d&&request->appearance==7&&!request->flags&&!request->dependency_flags;
}

int gh_enemy2a2_is_r500_entry(const gh_enemy_request *r,uint16_t room)
{
 return r&&room==0x500&&r->object_kind==0x2a2&&r->dependency_kind==0x2a2&&
  r->entry_number==10&&r->appearance==9&&!r->flags&&!r->dependency_flags;
}

/* Authored stage3 deposits share the original448A90 appearance selector. */
int gh_enemy2a2_is_stage3_entry(const gh_enemy_request *request,uint16_t room)
{
    if(!request||request->object_kind!=0x2a2||request->dependency_kind!=0x2a2||
       request->dependency_flags)return 0;
    if(room==0x304&&request->entry_number==9&&request->appearance==10&&!request->flags)return 1;
    if(request->appearance)return 0;
    return (room==0x300&&request->entry_number==14&&!request->flags)||
        (room==0x304&&request->entry_number==15&&!request->flags)||
        (room==0x305&&!request->entry_number&&request->flags==0x10000000u);
}

int gh_enemy2a2_is_r102_entry(const gh_enemy_request *request)
{
    return request && request->object_kind == 0x2a2 &&
        request->dependency_kind == 0x2a2 && request->appearance == 5 &&
        !request->dependency_flags &&
        ((request->entry_number == 14 && !request->flags) ||
         (request->entry_number == 17 && request->flags == 0x10000000u));
}

gh_title_player_status gh_enemy2a2_construct_00284a28(void *raw,size_t extent,
    gh_title_player_view *out)
{
    if (!raw || !out) return GH_PLAYER_ARGUMENT;
    if (extent<GH_EM2A2_BYTES) return GH_PLAYER_BOUNDS;
    gh_title_player_view view;
    gh_title_player_status status=gh_enemy_base_construct_0028eb00(raw,extent,&view);
    if (status) return status;

    uint8_t *bytes=raw;
    static const size_t vector_offsets[]={0x1540,0x1570,0x1580,0x1590,0x15a0,0x15f0};
    for (unsigned i=0;i<sizeof(vector_offsets)/sizeof(vector_offsets[0]);i++) {
        uint8_t *vector=bytes+vector_offsets[i];
        memset(vector,0,12);
        put_word(vector+12,0x3f800000);
    }
    bytes[0x1561]=0xff;
    put_word(bytes+0x214,0x448ca0);
    put_word(bytes+0x4ac,0x448a00);
    view.original_vtable214=0x448ca0;
    view.original_kind4ac=0x448a00;
    *out=view;
    return GH_PLAYER_OK;
}

/* cEma5 has its own factory and virtual methods. The first two rooms
 * share the casino staff pack, including inactive SetEm placements.
 * Requests reach this point after the inactive bit has been cleared. */
int gh_enemy_ema5_is_entry(const gh_enemy_request *r, uint16_t room)
{
  if (!r || r->object_kind != 0x2a5 || r->appearance || r->flags)
    return 0;
  const unsigned index = r->entry_number;
  if (room == 0) {
    if (index == 0 || index == 3 || index == 4)
      return r->dependency_kind == 0x2ab && r->dependency_flags == 2;
    return !r->dependency_flags &&
           ((index == 1 && r->dependency_kind == 0x2a4) || (index == 5 && r->dependency_kind == 0x2a5));
  }
  if (room == 6)
    return !index && r->dependency_kind == 0x2ab && r->dependency_flags == 2;
  if (room != 1 || index > 14)
    return 0;
  switch (index) {
  case 0:
  case 5:
  case 6:
    return r->dependency_kind == 0x2ab && r->dependency_flags == 1;
  case 1:
  case 4:
  case 14:
    return r->dependency_kind == 0x2ab && r->dependency_flags == (index == 14 ? 2u : 0u);
  case 2:
  case 11:
    return r->dependency_kind == 0x2a2 && !r->dependency_flags;
  case 3:
    return r->dependency_kind == 0x2a4 && !r->dependency_flags;
  case 7:
  case 9:
    return r->dependency_kind == 0x2a9 && r->dependency_flags == (index == 7);
  case 8:
  case 10:
    return r->dependency_kind == 0x2a7 && r->dependency_flags == (index == 10);
  default:
    return 0;
  }
}

/* 310308 -> 311B78 -> 313890. Only these five quadwords receive
 * the COP2 identity vector after the base cEnemy constructor. */
static gh_title_player_status ema5_construct_00289728(void *raw, size_t extent, gh_title_player_view *out)
{
  if (!raw || !out)
    return GH_PLAYER_ARGUMENT;
  if (extent < GH_EMA5_BYTES)
    return GH_PLAYER_BOUNDS;
  gh_title_player_view view;
  gh_title_player_status status = gh_enemy_base_construct_0028eb00(raw, extent, &view);
  if (status)
    return status;
  uint8_t *bytes = raw;
  static const size_t offsets[] = {0x1540, 0x1570, 0x1580, 0x1590, 0x15e0};
  for (unsigned i = 0; i < sizeof offsets / sizeof offsets[0]; ++i) {
    memset(bytes + offsets[i], 0, 12);
    put_word(bytes + offsets[i] + 12, 0x3f800000);
  }
  bytes[0x1561] = 0xff;
  put_word(bytes + 0x214, 0x448e20);
  put_word(bytes + 0x4ac, 0x448db0);
  view.original_vtable214 = 0x448e20;
  view.original_kind4ac = 0x448db0;
  *out = view;
  return GH_PLAYER_OK;
}

static gh_title_player_status allocate_npc(gh_game_title_player *actor, gh_heap *room_heap,
                                           const gh_boot_work *work, int *original_nonnull, size_t size,
                                           gh_title_player_status (*construct)(void *, size_t,
                                                                               gh_title_player_view *))
{
    if (!actor || !room_heap || !work || !original_nonnull) return GH_PLAYER_ARGUMENT;
    *original_nonnull=0;
    if (actor->allocation.pointer || actor->arena_allocation.pointer) return GH_PLAYER_BUSY;
    if (word((const uint8_t *)work+0x594)&0x100000) return GH_PLAYER_OK;

    gh_r207_allocation allocation;
    gh_mem_error allocated=gh_heap_allocate(room_heap,size,16,&allocation);
    if (allocated==GH_MEM_CAPACITY) return GH_PLAYER_OK;
    if (allocated) return GH_PLAYER_MEMORY;
    memset(allocation.pointer,0,size);
    gh_title_player_view view;
    gh_title_player_status status=construct(allocation.pointer,size,&view);
    if (status) {
        (void)gh_heap_release(room_heap,allocation);
        return status;
    }
    view.initial_memory=GH_TITLE_MEMORY_ORIGINAL_FACTORY_ZERO;
    *actor=(gh_game_title_player){.allocation=allocation,.heap=room_heap,.view=view,.ready=1,
        .allocation_domain=GH_PLAYER_ALLOCATION_DEFAULT_HEAP};
    *original_nonnull=1;
    return GH_PLAYER_OK;
}

gh_title_player_status gh_enemy2a2_allocate_00313820(gh_game_title_player *actor, gh_heap *room_heap,
                                                     const gh_boot_work *work, int *original_nonnull)
{
  return allocate_npc(actor, room_heap, work, original_nonnull, GH_EM2A2_BYTES,
                      gh_enemy2a2_construct_00284a28);
}

gh_title_player_status gh_enemy_ema5_allocate_00313890(gh_game_title_player *actor, gh_heap *room_heap,
                                                       const gh_boot_work *work, int *original_nonnull)
{
  return allocate_npc(actor, room_heap, work, original_nonnull, GH_EMA5_BYTES, ema5_construct_00289728);
}

gh_actor_model_status gh_enemy2a2_model_00288da8(gh_enemy_model *state,
    gh_title_player_view *root,const gh_object_view *resource,gh_boot_work *work,
    gh_room_pools *pools,gh_heap *heap,const void *fog,gh_static_transform_policy policy,
    int *original_return)
{
    if (!state || !root || !root->bytes || root->size<GH_EM2A2_BYTES ||
        !resource || !work || !pools || !heap || !fog || !original_return)
        return GH_ACTOR_MODEL_ARGUMENT;
    *original_return=0;
    state->frontier=0;
    uint16_t kind;
    memcpy(&kind,root->bytes+0x2fe,sizeof(kind));
    const gh_enemy_request later = {.object_kind = kind,
                                    .dependency_kind = word(root->bytes + 0x564),
                                    .appearance = root->bytes[0x1560],
                                    .entry_number = root->bytes[0x1561],
                                    .flags = word(root->bytes + 0x1554),
                                    .dependency_flags = word(root->bytes + 0x155c)};
    const int ema3 = ((work->room == 0x101 || work->room == 0x200) && kind == 0x2a3 &&
                      word(root->bytes + 0x564) == 0x2a7) || gh_enemy2a2_is_r205_entry(&later,work->room) ||
        gh_enemy2a2_is_r408_entry(&later,work->room);
    const int ema7 = (kind == 0x2a7 || kind == 0x2a4 || kind == 0x2a8) && gh_enemy2a2_is_later_entry(&later, work->room);
    if ((!ema3 && !ema7 && kind != 0x2a2) || root->original_vtable214 != 0x448ca0) {
      state->frontier = 0x288da8;
      return GH_ACTOR_MODEL_UNSUPPORTED;
    }
    unsigned occurrence;
    gh_actor_model_status status=gh_enemy_model_occurrence_002ddea0(kind,
        word(root->bytes+0x564),&occurrence);
    if (status) {state->frontier=0x2ddea0;return status;}
    if (resource->kind!=kind || !resource->bytes || !resource->file_extent_known ||
        resource->file_extent>resource->size) return GH_ACTOR_MODEL_ARGUMENT;
    if (state->stage && (state->resource!=resource->bytes || state->occurrence!=occurrence ||
        (state->model.bound && state->model.root.bytes!=root->bytes))) return GH_ACTOR_MODEL_BUSY;

    if (!state->stage) {
        /* 1595E8 stores the dependency's original offset before SearchData. */
        put_word(root->bytes+0x424,ema3?50u:25u*occurrence);
        gh_bundle_error error=gh_enemy_bundle_find(resource->bytes,resource->file_extent,
            "MD",occurrence,&state->geometry);
        if (error && error!=GH_BUNDLE_NOT_FOUND) {state->frontier=0x31ccf0;return GH_ACTOR_MODEL_BOUNDS;}
        error=gh_enemy_bundle_find(resource->bytes,resource->file_extent,
            "TM3",occurrence,&state->texture);
        if (error && error!=GH_BUNDLE_NOT_FOUND) {state->frontier=0x31ccf0;return GH_ACTOR_MODEL_BOUNDS;}
        if (ema3 && (word(root->bytes+0x155c)&1u)) {
            gh_bundle_entry asset;
            uint8_t replacement[16];
            int applied;
            state->frontier=0x149ad8;
            error=gh_enemy_bundle_find(resource->bytes,resource->file_extent,"TXE",0,&asset);
            if (error || resource->file_extent<0x20 ||
                asset.offset!=word(resource->bytes+0x1c))
                return GH_ACTOR_MODEL_UNSUPPORTED;
            status=gh_actor_texture_exchange_00149ad8(&state->texture,&asset,0,replacement,&applied);
            if (status || !applied) return status?status:GH_ACTOR_MODEL_UNSUPPORTED;
            memcpy(root->bytes+0x2d4,replacement,sizeof(replacement));
            put_word(root->bytes+0x254,word(root->bytes+0x254)|0x10000000u);
        }
        state->resource=resource->bytes;
        state->occurrence=occurrence;
        state->stage=1;
    }
    const gh_bundle_entry *entries[]={&state->geometry,&state->texture};
    for (unsigned i=0;i<sizeof(entries)/sizeof(entries[0]);i++) {
        const gh_bundle_entry *entry=entries[i];
        if (entry->bytes && (entry->offset>resource->file_extent ||
            entry->size>resource->file_extent-entry->offset)) {
            state->frontier=0x31ccf0;
            return GH_ACTOR_MODEL_BOUNDS;
        }
    }
    if (!state->texture.bytes) {state->stage=2;return GH_ACTOR_MODEL_OK;}
    status=gh_actor_model_bind_packet_inputs(&state->model,heap,fog);
    if (status) return status;
    status=gh_actor_model_initialize_00149738(&state->model,root,work,pools,
        state->geometry.bytes?&state->geometry:NULL,&state->texture,0,0,policy,original_return);
    state->frontier=state->model.frontier;
    if (!status) state->stage=2;
    return status;
}
