#include "game_enemy_weapon.h"
#include "game_effects_frame.h"
#include "game_camera_envelope.h"
#include "game_actor_external_parent.h"
#include <math.h>
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(x) do {if(!(x)){fprintf(stderr,"line %d: %s\n",__LINE__,#x);return 1;}} while(0)

static uint32_t word(const uint8_t *bytes)
{
    uint32_t v;
    memcpy(&v,bytes,4);
    return v;
}

static uint8_t *load(gh_disc *disc,const char *name,size_t *extent)
{
    size_t index;
    gh_disc_entry entry;
    if(gh_disc_find(disc,name,&index)||gh_disc_entry_at(disc,index,&entry))return NULL;
    uint8_t *data=malloc((size_t)entry.size);
    if(!data||gh_disc_read(disc,index,0,data,(size_t)entry.size)){free(data);return NULL;}
    *extent=(size_t)entry.size;
    return data;
}

int main(int argc,char **argv)
{
    CHECK(argc==2);
    gh_disc *disc;
    CHECK(!gh_disc_open(argv[1],&disc));
    size_t room_extent,weapon_extent;
    char path[12];
    CHECK(!gh_game_object_path(0x361,path)&&!strcmp(path,"om/om61.dat"));
    uint8_t *room_bytes=load(disc,"st1/r101.dat",&room_extent);
    uint8_t *weapon_bytes=load(disc,path,&weapon_extent);
    CHECK(room_bytes&&weapon_bytes);
    gh_bundle room,model;
    gh_bundle_entry geometry;
    CHECK(!gh_bundle_open(room_bytes,room_extent,&room));
    CHECK(!gh_bundle_open(weapon_bytes,weapon_extent,&model)&&!gh_bundle_find(&model,"MD",0,&geometry));

    gh_heap *heap;
    gh_room_pools pools={0};
    gh_stage_slots gs={0},rs={0};
    gh_game_objects *global,*local;
    CHECK(!gh_heap_create(64*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
    CHECK(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local));
    CHECK(!gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
    int result;
    CHECK(!gh_game_objects_add_pinned_001fece0(global,0x361,weapon_bytes,weapon_extent,&result)&&result);
    CHECK(!gh_game_objects_set_file_extent(global,0x361,weapon_bytes,weapon_extent));
    gh_boot_work work={.room=0x101};
    gh_game_init_state *init=calloc(1,sizeof(*init));
    CHECK(init);
    gh_game_init_state_initialize(init);
    uint32_t pc;
    CHECK(!gh_hitarea_objects_construct_001fde00(init,&pc));
    size_t elf_bytes=(size_t)gh_disc_boot_elf_size(disc);
    void *elf=malloc(elf_bytes);
    gh_game_math_globals math={0};
    CHECK(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_bytes));
    CHECK(!gh_game_math_globals_from_elf(&math,elf,elf_bytes)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
    gh_collision_pairs pairs={0};
    CHECK(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
    const gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
    const uint32_t fog=0;
    const size_t baseline=gh_heap_used(heap);
    uint8_t serial=255;
    const gh_enemy_entry_bindings bindings={.pools=&pools,.room_objects=local,.global_objects=global,
        .work=&work,.factory_serial=&serial,.init=init,.packet_heap=heap,.fog_rgb=&fog,
        .policy=GH_STATIC_BINARY32_REFERENCE};
    gh_enemy_weapon weapon={0};
    CHECK(!gh_enemy_weapon_create_kind_0030fa98(&weapon,&bindings,0x361,&result)&&result);
    gh_enemy_weapon_init state={0};CHECK(!gh_enemy_weapon_initialize_001c9268(&state,&weapon,&shapes,&result)&&result);
    gh_game_title_player enemy={0};CHECK(!gh_enemy202_allocate_003130e0(&enemy,heap,&work,&result)&&result);
    memcpy(enemy.view.bytes+0x2fe,&(uint16_t){0x202},2);memcpy(enemy.view.bytes+0x564,&(uint32_t){0x203},4);
    memcpy(enemy.view.bytes+0x640,&(uint16_t){13},2);enemy.view.bytes[0x1650]=0;
    memcpy(enemy.view.bytes+0x114,&(uint32_t){0x3f800000},4);
    size_t core_size;uint8_t *core=load(disc,"etc/core.dat",&core_size);CHECK(core);
    gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
    CHECK(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,&room));
    gh_effect_release_bindings storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=effects};
    gh_camera_envelope envelope={0};gh_effects_frame_globals globals={0};
    CHECK(!gh_game_camera_envelope_from_elf(&envelope,elf,elf_bytes,&pc)&&!gh_effects_frame_globals_from_elf(&globals,elf,elf_bytes));
    gh_game_mt_seed_0030f2b0(&init->random,42);
    gh_effect_create_call create={0};CHECK(!gh_effect_create_r101_weapon_002a8608(&create,&weapon.object.view,&enemy.view,0x7c,0x3f800000));
    gh_effect_create_bindings eb={.storage=storage,.work=&work,.random=&init->random,.model=&state.model,.atan_coeff=envelope.atan_coeff};
    CHECK(!gh_game_effect_create_00306528(&create,&eb)&&create.complete);
    unsigned found=0;gh_effect_esp_view child={0};unsigned slot=0;
    for(unsigned i=0;i<256;i++){gh_effect_emitter_view em;
      if(gh_effect_create_emitter_at(effects,i,&em)||!em.initialized||em.record.bytes[0x133]!=0x12)continue;
      gh_esp_create_call call={0};CHECK(!gh_esp_create_begin_00300e30(&call,i,em.serial));
      gh_esp_create_bindings bb={.storage=storage,.random=&init->random,.work=&work,.policy=GH_STATIC_BINARY32_REFERENCE,.globals=&globals,.atan_coeff=envelope.atan_coeff};
      gh_effect_status status=gh_game_esp_create_00300e30(&call,&bb);
      if(status)fprintf(stderr,"weapon ESP status%u pc%08x stage%u\n",status,call.frontier,call.stage);
      CHECK(!status&&call.complete&&call.allocated);slot=call.slot;CHECK(!gh_effect_create_esp_at(effects,slot,&child));found++;break;
    }
    CHECK(found&&child.type==0x12&&child.actor->bytes==weapon.object.view.bytes&&child.selector->bytes==enemy.view.bytes);
    CHECK(gh_effect_weapon_esp_is_bound(effects,&child));
    gh_game_mt before=init->random;unsigned released;
    /* A wrong owner binding may not release the selector-matched effect. */
    memcpy(enemy.view.bytes+0x564,&(uint32_t){0x204},4);
    CHECK(gh_game_effect_release_00306200(&storage,&enemy.view,0,1,&pc,&released)==GH_EFFECT_UNSUPPORTED&&pc==0x2fbe50);
    memcpy(enemy.view.bytes+0x564,&(uint32_t){0x203},4);
    CHECK(!gh_game_effect_release_00306200(&storage,&weapon.object.view,0,1,&pc,&released));
    CHECK(!(word(esp+0x100080+(slot>>5)*4)&(0x80000000u>>(slot&31))));
    CHECK(!gh_game_effect_release_00306200(&storage,&enemy.view,0,1,&pc,&released));
    CHECK(word(esp+0x100080+(slot>>5)*4)&(0x80000000u>>(slot&31)));
    CHECK(!gh_game_effect_release_00306200(&storage,&enemy.view,0,1,&pc,&released)&&!memcmp(&before,&init->random,sizeof(before)));
    gh_effect_create_forget_on_owner_destroy(effects);
    free(effects);free(esp);free(emit);free(core);
    CHECK(!gh_game_title_player_release(&enemy)&&!gh_enemy_weapon_release_init(&state)&&!gh_enemy_weapon_release_factory(&weapon));
    CHECK(gh_heap_used(heap)==baseline);
    CHECK(!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));
    gh_game_objects_destroy(local);gh_game_objects_destroy(global);CHECK(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
    free(init);free(elf);free(weapon_bytes);free(room_bytes);gh_disc_close(disc);
    puts("PASS real R101 OM361 CORE7C type12 selector-owner release, bad selector binding rejection, paused mask, no MT/replay");return 0;
}
