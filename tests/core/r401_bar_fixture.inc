#include "game_player_init.h"
#include "game_camera.h"
static gh_id_error r401_bar_resolve(void *context,uint32_t handle,gh_title_player_view *view,uint32_t *pc)
{
 gh_enemy_entry *entry=context;
 if(handle==entry->handle&&gh_enemy_entry_model_has_registered_resource(&entry->initialize.model.model)){*view=entry->object.view;return GH_ID_OK;}
 *pc=0x143d20;return GH_ID_NOT_FOUND;
}
static void check_r401_bar(gh_disc *disc,const uint8_t *elf,size_t elf_bytes,gh_enemy_entry *entry,
 gh_game_cockpit *cockpit,gh_id_runtime *runtime,gh_id_state *ids,gh_room_state *room,gh_heap *heap,gh_core_save_view save,uint8_t *scenario)
{
 gh_boot_work *work=entry->b.work;gh_game_init_state *init=entry->b.init;const uint32_t old_flags=late_word((uint8_t*)work+0x5e4);
 late_put((uint8_t*)work+0x5e4,old_flags&~0x20000000u);
 C(!gh_game_cockpit_room_reset_00140de0(cockpit,save,work,init->heat)&&!gh_game_cockpit_bind_frame_elf(cockpit,elf,elf_bytes));
 gh_game_title_player player={0};int present;
 C(!gh_game_player_construct_00312f00(&player,entry->b.pools,work,&present)&&present);
 late_put(player.view.bytes+0x548,0x00330064);late_put(player.view.bytes+0x574,2);late_put(player.view.bytes+0x15f4,32);
 gh_game_pl_camera camera={0};gh_game_camera *prior=init->active_camera;
 C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=camera.identity;
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);C(!gh_game_cockpit_load_middle_boss_0013f330(cockpit,ids,&dvd,heap));
 const gh_cockpit_gameplay_bindings hud={.init=init,.player=&player.view,.pools=entry->b.pools,.camera=&camera,.resolve_handle=r401_bar_resolve,.context=entry,.player_known=1,.room=room};
 C(!gh_game_cockpit_bind_gameplay(cockpit,&hud)&&!gh_game_cockpit_register_middle_boss_0013f558(cockpit,work,&entry->object.view));
 const gh_cockpit_frame_callbacks callbacks={.save=save,.scenario_mode14=scenario};
 size_t bytes;const uint8_t *fields=gh_game_cockpit_fields(cockpit,&bytes);C(fields&&bytes>0x21e8&&fields[0x21e8]==1);
 const gh_game_mt random=init->random;const gh_id_error moved=gh_game_cockpit_move_00140e58(cockpit,work,&callbacks);
 if(moved)fprintf(stderr,"R401 HUD status%u pc%X\n",moved,gh_game_cockpit_frontier(cockpit));C(!moved);
 C(late_word(fields+0x2198)==0x3f420c4a&&late_word(fields+0x219c)==0x3e1eb852&&late_word(fields+0x21a0)==0x3f500000&&late_word(fields+0x21a4)==0x3e2f9db2);
 gh_id_base *root;gh_id_entry *name;gh_id_texture expected={0};
 C(!gh_game_cockpit_base(cockpit,0x1e90,&root)&&!gh_id_base_get_work_002aa410(runtime,root,1,&name,NULL)&&!gh_id_texture_open(ids,0xd,13,&expected)&&name->texture.bytes==expected.source.bytes&&name->texture.size==expected.source.size&&name->texture.offset==expected.source.offset);
 C(!memcmp(&random,&init->random,sizeof(random)));
 gh_game_cockpit_forget_middle_boss(cockpit,&entry->object.view);C(!gh_game_cockpit_abort_middle_boss(cockpit));
 init->active_camera=prior;C(!gh_game_title_player_release(&player));late_put((uint8_t*)work+0x5e4,old_flags);
 fprintf(stderr,"PASS R401 real EM75/HUD IDD textureD:13/right-column UV and live cockpit Move\n");
}
