#include "game_enemy_retire.h"
#include "game_object_live_trans.h"
#include "r206_shield_idle_fixture.inc"
#include "r206_shield_landing_fixture.inc"
#ifdef GH_TEST_R206_EVADE
#include "r206_evade_fixture.inc"
#endif
#ifdef GH_TEST_R206_ENTRY
#include "r206_entry_fixture.inc"
#include "r206_body_collateral_fixture.inc"
#endif
typedef struct {gh_enemy_ems*owner;gh_enemy_retire_bindings bindings;gh_enemy_full_retirement call;unsigned invokes,erases;} r206_ems_retire_context;
static gh_object_step_status r206_ems_resolve(void*p,uint32_t handle,gh_title_player_view*out,uint32_t*pc){r206_ems_retire_context*c=p;gh_enemy_ems_live live;if(gh_enemy_ems_live_at(c->owner,handle,&live)||!live.actor){*pc=0x30f69c;return GH_OBJSTEP_POOLS;}*out=live.actor->view;return GH_OBJSTEP_OK;}
static gh_object_step_status r206_ems_unused_move(void*p,const gh_object_move_request*r,const gh_boot_work*w,uint32_t*pc){(void)p;(void)r;(void)w;*pc=0x30f15c;return GH_OBJSTEP_UNSUPPORTED;}
static gh_object_step_status r206_ems_destroy(void*p,const gh_object_trans_request*r,const gh_boot_work*w,uint32_t*pc){r206_ems_retire_context*c=p;(void)w;c->invokes++;C(r->kind==GH_OBJECT_TRANS_DESTROY&&r->argument==3&&!r->this_delta&&r->original_vtable==0x4479c8&&r->original_entry==0x202058);gh_actor_motion_status s=gh_enemy_ems_destroy_detached_mode3(c->owner,&c->call,r->handle,&r->actor,&c->bindings,pc);return s?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_OK;}
static gh_object_step_status r206_ems_erase(void*p,const gh_object_trans_request*r,const void*owner,int*handled,uint32_t*pc){r206_ems_retire_context*c=p;c->erases++;gh_actor_motion_status s=gh_enemy_ems_finish_detached_mode3(c->owner,&c->call,r->handle,owner,pc);if(s)return GH_OBJSTEP_UNSUPPORTED;*handled=1;return GH_OBJSTEP_OK;}

static void verify_r206_ems_entry(gh_disc *disc,const gh_enemy_actor_bindings *parent)
{
 const uint16_t target=0x206;const int common3=0;
 const int arms=target==0x201,street=target==0x205,bosses=target==0x203,heavy3=(target==0x300||target==0x304||target==0x305)&&!common3;
 char stage3_path[24];snprintf(stage3_path,sizeof(stage3_path),"st3/r%03x.dat",target);
 size_t rn,en,cn,hn,an,xn,bn,sn;uint8_t *rd=load(disc,(heavy3||common3)?stage3_path:arms?"st2/r201.dat":street?"st2/r205.dat":bosses?"st2/r203.dat":"st2/r206.dat",&rn),*em=load(disc,(heavy3||common3)?"em/em0b.dat":arms?"em/em08.dat":street?"em/em01.dat":bosses?"em/em06.dat":"em/em0c.dat",&en),
  *core=load(disc,"etc/core.dat",&cn),*heavy=load(disc,"em/ema2.dat",&hn),*scenery=load(disc,"em/emad.dat",&an),*aux=load(disc,"em/em20.dat",&xn);
 uint8_t *weapon_b7=load(disc,"om/omb7.dat",&bn),*shield=load(disc,"om/om66.dat",&sn);
 const uint64_t room_hash=hash(rd,rn),em_hash=hash(em,en),shield_hash=hash(shield,sn);
 gh_bundle bundle;gh_bundle_entry ems;C(!gh_bundle_open(rd,rn,&bundle)&&!gh_bundle_find(&bundle,"EMS",0,&ems)&&
  ems.size==((heavy3||common3)?(target==0x300?1536:target==0x304?1600:128):arms?1216:street?832:bosses?256:1600)&&ems.bytes[4]==((heavy3||common3)?(target==0x300?23:target==0x304?24:1):arms?18:street?12:bosses?3:24)&&
  en==((heavy3||common3)?5366464:arms?4093120:street?5101120:bosses?3746112:5574336));
 gh_heap *heap=NULL;gh_room_pools pools={0};gh_game_init_state *init=calloc(1,sizeof(*init));
 C(init&&!gh_heap_create(64*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,heap));
 gh_game_init_state_initialize(init);uint32_t pc=0;C(!gh_hitarea_objects_construct_001fde00(init,&pc)&&!gh_game_enemy_reset_00290230(init));
 gh_boot_work work={.room=target,.phase569=2,.canonical_rate574=1};put((uint8_t *)&work+0x5e4,0x20000000);
 uint8_t saved[GH_CORE_SAVE_BYTES],scenario=0,serial=0,stop=0;gh_core_save_view save={saved,sizeof(saved)};
 C(!gh_core_save_system_init(save));
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room={0};gh_em_scene_placements placements={.stop_flag=&stop};int loaded=0;
 float init_rate=1;C(!gh_game_init_002a5b18(init,&work,&state,&init_rate,save));work.canonical_rate574=1;
 C(!gh_game_prepare_002a5d40(&prepare,save,target,&state)&&!gh_room_state_select_002bebc8(&prepare,target,0,&room)&&
  !gh_em_scene_load_native_00294b98(&placements,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded&&room.active[8]==ems.bytes[4]);
 gh_stage_slots gs={0},rs={0};gh_game_objects *global=NULL,*objects=NULL;int added=0;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&
  !gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
 const unsigned kinds[]={(heavy3||common3)?0x20b:arms?0x208:street?0x201:bosses?0x206:0x20c,0x2a2,0x2ad,0x220};const uint8_t *data[]={em,heavy,scenery,aux};const size_t sizes[]={en,hn,an,xn};
 for(unsigned i=0;i<4;i++)C(!gh_game_objects_add_pinned_001fece0(objects,kinds[i],data[i],sizes[i],&added)&&added&&
  !gh_game_objects_set_file_extent(objects,kinds[i],data[i],sizes[i]));
 C(!gh_game_objects_add_pinned_001fece0(global,0x3b7,weapon_b7,bn,&added)&&added&&
  !gh_game_objects_set_file_extent(global,0x3b7,weapon_b7,bn)&&
  !gh_game_objects_add_pinned_001fece0(global,0x366,shield,sn,&added)&&added&&
  !gh_game_objects_set_file_extent(global,0x366,shield,sn));
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&bundle));
 gh_game_scene_tables actors={0};C(!gh_scene_actors_0012e670(&actors,&bundle));
 gh_game_math_globals math=*parent->shapes.math;C(!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 gh_enemy_actor_bindings b=*parent;uint32_t fog=0;
 b.entry=(gh_enemy_entry_bindings){.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,
  .room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=&scenario,.factory_serial=&serial,
  .effects=effects,.policy=GH_STATIC_BINARY32_REFERENCE};
 b.actors=&actors;b.canonical_rate=&work.canonical_rate574;b.solids=&solids;b.default_heap=heap;
 b.shapes=(gh_hitarea_shape_bindings){&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 size_t elf_bytes=(size_t)gh_disc_boot_elf_size(disc);uint8_t *elf=malloc(elf_bytes);
 C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_bytes));
 gh_enemy2a2_node_names names={0};C(!gh_enemy2a2_node_names_from_elf(&names,elf,elf_bytes));
 C(word(elf+0x28fe48-0xff000)==0x03e00008u&&!word(elf+0x28fe4c-0xff000));
 gh_collision_scroll_mutation scroll={0};b.weapon_scroll=&scroll;
 gh_em_resource_bindings rb={.em=&placements,.room=&room,.room_objects=objects,.work=&work,.scenario14=&scenario};
 b.entry.boot_elf=elf;b.entry.boot_elf_bytes=elf_bytes;
 gh_em_resource_prefix prefix={0};gh_enemy_ems_bindings eb={.actor=b,.names_2a2=&names};gh_enemy_ems *owner=NULL;int detail=0;
 C(gh_em_resources_00294ca0(&prefix,&rb)==GH_PLACE_UNSUPPORTED&&prefix.prefix_complete&&prefix.frontier==0x2905d0);
 gh_scene_placement_status spawned=gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail);
 if(spawned)fprintf(stderr,"R206 initial spawn status%d pc%X detail%d cursor%u serial%u\n",spawned,pc,detail,prefix.spawn_cursor,serial);
 C(!spawned&&owner&&serial==5&&prefix.spawn_cursor==24&&prefix.stage==9);
 const gh_game_mt initial_rng=init->random;const uint8_t initial_serial=serial;
 C(!gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail)&&serial==initial_serial&&!memcmp(&initial_rng,&init->random,sizeof(initial_rng)));
 gh_enemy_ems_live live[24]={0};uint32_t handles[24]={0};unsigned initial_count=0;
 for(unsigned row=0;row<24;++row){const uint8_t*raw=room.active+12+24*row;const uint8_t stamp=raw[19];gh_game_title_player*actor=NULL;
  if(word(raw+8)&0x80000000u){C(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&!actor);continue;}
  C(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&!gh_enemy_ems_handle_for_actor(owner,actor,handles+row)&&!gh_enemy_ems_live_at(owner,handles[row],live+row)&&live[row].actor==actor&&live[row].enemy202&&live[row].enemy202->final.complete);initial_count++;
  C((word(actor->view.bytes+0x2fc)>>16)==0x20c&&word(actor->view.bytes+0x564)==(row?0x201u:0x20cu)&&word(actor->view.bytes+0x2f4)==0x100u&&word(actor->view.bytes+0x548)==(row?96u:192u)*0x10001u);
 }
 C(initial_count==5);
#ifdef GH_TEST_R206_EVADE
 verify_r206_evade(live,&b,&bundle,elf,elf_bytes);
#endif
 /* Genuine initial State5 manager-save/remove, then two ordinary native
  * Trans aging visits and the original202058 destructor on the third. */
 gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&actors,heap));
 gh_audio_registry*registry;gh_se_mix mix;gh_se_voice_engine*voices;max_align_t unused_output;
 C(!gh_audio_registry_create(&registry)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(registry,(gh_audio_output*)&unused_output,&mix,&voices));
 const gh_game_mt retire_rng=init->random;
 for(unsigned row=0;row<5;++row){const uint32_t handle=handles[row];gh_actor_model*model=live[row].model;gh_game_title_player*actor=live[row].actor;const uint32_t hp=word(actor->view.bytes+0x548)>>16;
  gh_enemy_manager_remove remove={0};int removed=0;
  if(!row){const uint32_t flags=word(actor->view.bytes+0x250);C(gh_enemy_ems_remove_00290770(owner,&remove,handle,voices,&removed,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x2956f0&&!removed&&word(actor->view.bytes+0x250)==flags&&actor==init->enemy_actors[live[row].enemy202->entry.slot]);}
  remove = (gh_enemy_manager_remove){.release_placements = 1};
  C(!gh_enemy_ems_remove_00290770(owner, &remove, handle, voices, &removed, &pc) && removed &&
    remove.stage == 2 && (word(actor->view.bytes + 0x250) & 0x80000002u) == 0x80000002u);
  uint16_t saved_hp;
  memcpy(&saved_hp, room.active + 12 + 24 * row + 22, 2);
  C(saved_hp == hp);
  r206_ems_retire_context context={.owner=owner,.bindings={.effects=effects,.dynamic=&dynamic}};
  gh_game_object_step trans={0};C(!gh_game_object_step_construct_002c53a8(&trans,init));const gh_object_move_bindings resolver={r206_ems_resolve,r206_ems_unused_move,&context,elf,elf_bytes};const gh_object_trans_bindings destroy={.invoke=r206_ems_destroy,.context=&context,.erase=r206_ems_erase};C(!gh_game_object_step_bind_live(&trans,&resolver)&&!gh_game_object_step_bind_trans(&trans,&destroy));
  int erased=0;C(!gh_object_live_trans_one_0030f650(&trans,&pools,&work,handle,&erased,&pc)&&!erased&&!context.invokes&&(word(actor->view.bytes+0x250)&0xc0000000u)==0xc0000000u);
  C(!gh_object_live_trans_one_0030f650(&trans,&pools,&work,handle,&erased,&pc)&&!erased&&!context.invokes&&(word(actor->view.bytes+0x250)&0xe0000000u)==0xe0000000u);
  if(!row){C(!gh_actor_model_sound_borrow(model));C(gh_object_live_trans_one_0030f650(&trans,&pools,&work,handle,&erased,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x1496c0&&!erased&&trans.trans_live_phase==4&&context.invokes==1&&model->ready);C(!gh_actor_model_sound_return(model));}
  gh_object_step_status retired=gh_object_live_trans_one_0030f650(&trans,&pools,&work,handle,&erased,&pc);if(retired)fprintf(stderr,"R206 mode3 row%u pc%X status%d stage%u\n",row,pc,retired,context.call.stage);C(!retired&&erased&&!trans.trans_live_phase&&context.erases==1&&context.call.stage==7);live[row]=(gh_enemy_ems_live){0};handles[row]=0;
 }
 /* Original clearShapes marks collision rows200; the real manager ages
  * them400 on one frame and runs their actual destructor on the next. */
 C(gh_collision_pair_shapes_have_live(&pairs)&&!gh_collision_pairs_step_002b9d58(&pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&gh_collision_pair_shapes_have_live(&pairs));
 C(!gh_collision_pairs_step_002b9d58(&pairs,GH_STATIC_BINARY32_REFERENCE,&pc));
 C(!init->enemy_top&&!init->enemy_last&&gh_collision_solid_units_empty(&solids)&&!gh_collision_pair_shapes_have_live(&pairs)&&!memcmp(&retire_rng,&init->random,sizeof(retire_rng)));gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);
 for(unsigned row=0;row<24;++row){const uint8_t*raw=room.active+12+24*row;const uint8_t stamp=raw[19];
  if(handles[row])continue;
  gh_enemy_ems_set_call set={0};gh_game_title_player*actor=NULL;gh_scene_placement_status status=gh_enemy_ems_set_002952d0(owner,&set,stamp,&actor,&pc);
  if(status)fprintf(stderr,"R206 SetEm row%u stamp%u dep%X app%u status%d pc%X phase%u\n",row,stamp,0x200u+raw[17],raw[16],status,pc,set.stage);
  C(!status&&actor&&set.stage==2&&!gh_enemy_ems_handle_for_actor(owner,actor,handles+row)&&!gh_enemy_ems_live_at(owner,handles[row],live+row)&&live[row].enemy202&&live[row].enemy202->final.complete);
  const gh_game_mt rng=init->random;const uint8_t serial_before=serial;gh_game_title_player*again=NULL;C(!gh_enemy_ems_set_002952d0(owner,&set,stamp,&again,&pc)&&again==actor&&serial==serial_before&&!memcmp(&rng,&init->random,sizeof(rng)));
 }
 C(serial==37);
 verify_r206_shield_idle(live,&b);
 verify_r206_landing(live, &b, &bundle, core, cn, elf, elf_bytes, 7, 0x37500, 0);
 verify_r206_landing(live, &b, &bundle, core, cn, elf, elf_bytes, 7, 0x37500, 1);
 verify_r206_landing(live, &b, &bundle, core, cn, elf, elf_bytes, 7, 0x57400, 1);
 verify_r206_landing(live, &b, &bundle, core, cn, elf, elf_bytes, 4, 0x37500, 0);
#ifdef GH_TEST_R206_ENTRY
 verify_r206_shield_entry(owner,live,&b,&bundle,&room,elf,elf_bytes);
 verify_r206_body_collateral(owner,live,&b,&bundle,elf,elf_bytes);
#endif
 for(unsigned row=0;row<24;++row){const gh_enemy_request request=live[row].enemy202->entry.request;C(gh_enemy_is_cem00_placement(&request,target));
  for(unsigned bad=0;bad<6;++bad){gh_enemy_request wrong=request;const uint16_t wrong_room=bad==5?0x205:target;if(!bad)wrong.appearance^=1;if(bad==1)wrong.flags|=0x80000000u;if(bad==2)wrong.dependency_flags=1;if(bad==3)wrong.object_kind=0x202;if(bad==4)wrong.entry_number=63;C(!gh_enemy_is_cem00_placement(&wrong,wrong_room));}
  const gh_enemy_weapon_init*held=gh_enemy_timers_held_weapon(&live[row].enemy202->timers);if(request.flags&8u)C(held&&held->weapon&&held->weapon->kind==0x366&&held->attach_stage==5);else C(!held);
  unsigned occurrence=99;C(!gh_enemy_model_occurrence_002ddea0(0x20c,request.dependency_kind,&occurrence)&&live[row].enemy202->entry.initialize.model.occurrence==occurrence);
 }
 C(!gh_enemy_ems_release_native(&owner,&pc)&&!owner&&!init->enemy_top&&!init->enemy_last&&gh_collision_solid_units_empty(&solids)&&!gh_collision_pair_shapes_have_live(&pairs));
 C(!gh_scene_dynamic_release(&dynamic));

 free(elf);
 C(!gh_collision_scroll_mutation_release(&scroll));gh_scene_ray_triangle_state_release(&actors);C(!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));
 gh_game_objects_destroy(objects);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 C(room_hash==hash(rd,rn)&&em_hash==hash(em,en)&&shield_hash==hash(shield,sn));
 free(init);free(effects);free(esp);free(emit);free(rd);free(em);free(core);free(heavy);free(scenery);free(aux);free(weapon_b7);free(shield);
 puts("PASS R206 real24-row EMS initial5 +19 SetEm, shared Init/native owner/retry/source immutability and cleanup");
}
