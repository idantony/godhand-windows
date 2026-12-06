#ifndef GH_TEST_R200_ENTRY_FIXTURE_H
#define GH_TEST_R200_ENTRY_FIXTURE_H
#include "game_enemy_request.h"
#include "game_prepare.h"
#include "game_scene_placements.h"
#include "disc.h"
#include <stdlib.h>
#include <string.h>
/* Test-only genuine original EntryEm publication. Caller supplies CHECK macro. */
typedef struct {
 gh_heap *heap;gh_room_pools pools;gh_game_init_state *init;
 gh_stage_slots global_slots,room_slots;gh_game_objects *global,*objects;
 gh_boot_work work;gh_game_prepare prepare;gh_room_state room;
 gh_em_scene_placements placements;gh_enemy_entry *entry;gh_enemy_request request;
 uint8_t *room_data,*resource;uint8_t saved[GH_CORE_SAVE_BYTES],scenario,serial;
 uint32_t fog;gh_enemy_entry_bindings bindings;
} gh_test_r200_entry;
static uint8_t *gh_test_r200_asset(gh_disc *disc,const char *path,size_t *bytes)
{
 size_t index;gh_disc_entry item;
 GH_R200_CHECK(!gh_disc_find(disc,path,&index)&&!gh_disc_entry_at(disc,index,&item));
 *bytes=(size_t)item.size;uint8_t *result=malloc(*bytes);
 GH_R200_CHECK(result&&!gh_disc_read(disc,index,0,result,*bytes));return result;
}
static gh_test_r200_entry *gh_test_room_entry_create(gh_disc *disc,unsigned room,const char *resource_path,unsigned stamp)
{
 GH_R200_CHECK(room==0x200||room==0x101||room==0x100);
 gh_test_r200_entry *f=calloc(1,sizeof(*f));GH_R200_CHECK(f);
 size_t room_bytes,resource_bytes;
 f->room_data=gh_test_r200_asset(disc,room==0x200?"st2/r200.dat":room==0x100?"st1/r100.dat":"st1/r101.dat",&room_bytes);
 f->resource=gh_test_r200_asset(disc,resource_path,&resource_bytes);
 gh_bundle bundle;GH_R200_CHECK(!gh_bundle_open(f->room_data,room_bytes,&bundle));
 gh_bundle_entry ems;GH_R200_CHECK(!gh_bundle_find(&bundle,"EMS",0,&ems));
 GH_R200_CHECK(!gh_heap_create(64*1024*1024,&f->heap));
 GH_R200_CHECK(!gh_game_room_pools_initialize_002a5d80(&f->pools,&bundle,f->heap));
 f->init=calloc(1,sizeof(*f->init));GH_R200_CHECK(f->init);
 gh_game_init_state_initialize(f->init);GH_R200_CHECK(!gh_game_enemy_reset_00290230(f->init));
 f->work.room=room;const uint32_t disabled=0x20000000u;
 memcpy((uint8_t *)&f->work+0x5e4,&disabled,4);
 gh_core_save_view save={f->saved,sizeof(f->saved)};GH_R200_CHECK(!gh_core_save_system_init(save));
 uint8_t state=0;GH_R200_CHECK(!gh_game_prepare_002a5d40(&f->prepare,save,(uint16_t)room,&state));
 GH_R200_CHECK(!gh_room_state_select_002bebc8(&f->prepare,(uint16_t)room,0,&f->room));
 int loaded;GH_R200_CHECK(!gh_em_scene_load_native_00294b98(&f->placements,&f->room,&ems,&f->work,
    0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 unsigned record_index=0;
 for(;record_index<f->room.active[8];record_index++)
  if(f->room.active[12+(size_t)record_index*24+0x13]==stamp)break;
 GH_R200_CHECK(record_index<f->room.active[8]);
 uint32_t flags;memcpy(&flags,f->room.active+12+(size_t)record_index*24+8,4);
 GH_R200_CHECK(!gh_enemy_set_data_flags_00295498(&f->room,(uint16_t)stamp,flags&0x7fffffffu));
 int spawn;int16_t vitality;uint32_t frontier;
 GH_R200_CHECK(!gh_enemy_request_from_room_00294ca0(&f->room,record_index,
    GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&f->request,&spawn,&vitality,&frontier)&&
    spawn&&f->request.entry_number==stamp);
 GH_R200_CHECK(!gh_game_objects_create(&f->global_slots,0,&f->global)&&
    !gh_game_objects_create(&f->room_slots,1,&f->objects));
 GH_R200_CHECK(!gh_stage_slots_reset(&f->global_slots,f->heap)&&!gh_stage_slots_reset(&f->room_slots,f->heap));
 int added;GH_R200_CHECK(!gh_game_objects_add_pinned_001fece0(f->objects,f->request.object_kind,
    f->resource,resource_bytes,&added)&&added);
 GH_R200_CHECK(!gh_game_objects_set_file_extent(f->objects,f->request.object_kind,f->resource,resource_bytes));
 f->bindings=(gh_enemy_entry_bindings){.init=f->init,.pools=&f->pools,.room_objects=f->objects,
    .global_objects=f->global,.work=&f->work,.room_heap=f->heap,.packet_heap=f->heap,.fog_rgb=&f->fog,
    .save=save,.scenario14=&f->scenario,.factory_serial=&f->serial,.policy=GH_STATIC_BINARY32_REFERENCE};
 f->entry=calloc(1,sizeof(*f->entry));GH_R200_CHECK(f->entry);int original;
 GH_R200_CHECK(gh_enemy_entry_002905d0(f->entry,&f->bindings,&f->request,0,0,&original)==
    GH_ACTOR_MODEL_UNSUPPORTED&&f->entry->frontier==0x28ebf0&&f->entry->published);
 GH_R200_CHECK(room==0x200?gh_enemy_entry_model_is_r200(&f->entry->initialize.model.model):gh_enemy_entry_model_is_registered(&f->entry->initialize.model.model));return f;
}
static gh_test_r200_entry *gh_test_r200_entry_create(gh_disc *disc,unsigned stamp)
{
 return gh_test_room_entry_create(disc,0x200,"em/em01.dat",stamp);
}
static void gh_test_r200_entry_destroy(gh_test_r200_entry *f)
{
 GH_R200_CHECK(!gh_enemy_entry_abort_prefix(f->entry));free(f->entry);
 gh_game_objects_destroy(f->objects);gh_game_objects_destroy(f->global);free(f->init);
 GH_R200_CHECK(!gh_game_room_pools_release(&f->pools)&&!gh_heap_used(f->heap)&&!gh_heap_destroy(f->heap));
 free(f->resource);free(f->room_data);free(f);
}
#endif
