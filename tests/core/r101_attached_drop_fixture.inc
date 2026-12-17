#include "registered_em27_room363.h"
#include "r101_attached_landing_fixture.inc"

/* 26B1E8 retains the same published OM across both resumable calls. */
static int check_r101_attached_drop(gh_enemy_ems *owner,gh_enemy_actor *enemy,gh_enemy_actor *receiver,gh_enemy_weapon_init *held,gh_disc *disc,const gh_bundle *room_bundle)
{
 gh_enemy_timers *t=&enemy->timers;gh_enemy_entry *entry=&enemy->entry;
 gh_game_scene_tables *actors=enemy->b.actors;gh_actor_model *parent=held->parent_model,*model=&held->model;
 gh_enemy_weapon *item=held->weapon;uint8_t *q=model->root.bytes;
 const gh_game_mt random=entry->b.init->random;const uint32_t borrows=parent->external_borrowers;
 const uint32_t before=actors->ray.native_queries,blend=word(q+0x27c);uint32_t pc=0;
 CHECK(actors->actors_ready&&borrows&&gh_registered_equipment_owner(entry,held,0x361)&&
    !gh_registered_em03_loose361(entry,held)&&!item->loose_source_handle);
 item->resource.source.generation++;
 CHECK(gh_enemy_timers_drop_equipped_0026b1e8(t,entry,actors,&pc)&&pc==0x1cf4a8&&!t->room_weapon_drop_stage);
 item->resource.source.generation--;
 entry->request.dependency_kind=0x202;
 CHECK(gh_enemy_timers_drop_equipped_0026b1e8(t,entry,actors,&pc)&&pc==0x26b1e8&&!t->room_weapon_drop_stage);
 entry->request.dependency_kind=0x203;
 actors->actors_ready=0;
 for(unsigned i=0;i<2;i++)CHECK(gh_enemy_timers_drop_equipped_0026b1e8(t,entry,actors,&pc)&&
    pc==0x131e10&&t->room_weapon_drop_stage==1&&actors->ray.native_queries==before&&
    model->external_owner==held&&parent->external_borrowers==borrows);
 actors->actors_ready=1;memcpy(q+0x27c,&(uint32_t){0x7fc00000},4);
 CHECK(gh_enemy_timers_drop_equipped_0026b1e8(t,entry,actors,&pc)&&pc==0x149eb8&&
    t->room_weapon_drop_stage==3&&!model->external_owner&&parent->external_borrowers==borrows-1);
 const uint32_t after=actors->ray.native_queries;
 CHECK(after>before&&!gh_enemy_timers_loose_weapon_runtime(t)&&!item->loose_source_handle&&
    !memcmp(q+0x490,model->root.alias_f0,12)&&word(q+0x24c)==0x3f800000&&
    !(word(q+0x250)&0x10)&&word(q+0x630)==0x3d851eb8&&!word(q+0x600));
 CHECK(gh_enemy_timers_drop_equipped_0026b1e8(t,entry,actors,&pc)&&pc==0x149eb8&&
    t->room_weapon_drop_stage==3&&actors->ray.native_queries==after);
 memcpy(q+0x27c,&blend,4);
 CHECK(!gh_enemy_timers_drop_equipped_0026b1e8(t,entry,actors,&pc)&&!pc&&!t->room_weapon_drop_stage&&
    !word(q+0x2f4)&&!gh_enemy_timers_held_weapon(t)&&gh_enemy_timers_loose_weapon_runtime(t)==held&&
    gh_registered_em03_loose361(entry,held)&&!gh_registered_em02_loose363(entry,held)&&
    model->parts[0].parent_is_model&&parent->external_borrowers==borrows-1&&actors->ray.native_queries==after&&
    !memcmp(&random,&entry->b.init->random,sizeof(random)));
 item->loose_source_handle++;CHECK(!gh_registered_em03_loose361(entry,held));item->loose_source_handle--;
 item->resource.source.generation++;CHECK(!gh_registered_em03_loose361(entry,held));item->resource.source.generation--;
 CHECK(gh_registered_em03_loose361(entry,held));
 printf("PASS R101 OM361 26B1E8/1CF4A8 owner, ray and hierarchy retries, single detach, live loose registration\n");
 return check_r101_attached_landing(owner,enemy,receiver,disc,room_bundle,held);
}
