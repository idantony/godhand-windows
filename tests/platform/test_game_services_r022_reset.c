#include "../../src/platform/game_services.c"
#define C(x) do{if(!(x)){fprintf(stderr,"R022reset line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
typedef struct {gh_game_services*s;gh_heap*heap;gh_player_shared_vector vector;const uint8_t*elf;size_t en;gh_game_player_child *publication;} fixture;
static gh_player_init_status init_model(void*p,gh_game_title_player*player,gh_boot_work*work,const gh_bundle_entry*md,const gh_bundle_entry*tm,uint32_t mode,int*original,uint32_t*pc)
{fixture*c=p;gh_actor_model_status e=gh_actor_model_initialize_00149738(&c->s->player_model,&player->view,work,&c->s->pools,md,tm,0,mode,GH_STATIC_BINARY32_REFERENCE,original);*pc=c->s->player_model.frontier;return e?GH_PLAYER_INIT_UNSUPPORTED:GH_PLAYER_INIT_OK;}
static gh_title_player_status init_child(void*p,gh_game_player_child*child,int*original,uint32_t*pc)
{fixture*c=p;if(!child->model.bound)C(!gh_actor_model_bind_packet_inputs(&child->model,c->heap,c->s->world_light.scalar+4));gh_title_player_status e=gh_game_player_child_initialize_00100378(child,original);if(e==GH_PLAYER_UNSUPPORTED&&child->frontier==0x100420)e=gh_game_player_child_finish_00100420(&c->s->child_tail,child,&c->vector,&c->s->work5f8,c->s->b.save,c->elf,c->en,GH_STATIC_BINARY32_REFERENCE,original);*pc=e?(c->s->child_tail.frontier?c->s->child_tail.frontier:child->frontier):0;return e;}
int main(int argc,char**argv)
{
 C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t en=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(en);C(elf&&!gh_disc_read_boot_elf(d,0,elf,en));
 gh_game_services*s=calloc(1,sizeof(*s));gh_game_init_state*init=malloc(sizeof(*init));C(s&&init);gh_game_init_state_initialize(init);C(!gh_hitarea_objects_construct_001fde00(init,NULL)&&!gh_game_object_pool_reset_001fdea8(init));
 gh_boot_work work={.room=0x22};work.canonical_rate574=1;w32((uint8_t*)&work+0x584,0x8000);
 uint8_t save[GH_CORE_SAVE_BYTES];gh_core_save_view saveview={save,sizeof(save)};C(!gh_core_save_system_init(saveview)&&!gh_core_save_game_init(saveview,&work));
 s->b.work=&work;s->b.init=init;s->b.save=saveview;
 size_t rn,pn,hn;uint8_t*raw=load(d,"st0/r022.dat",&rn),*pl=load(d,"pl/pl00.dat",&pn),*hair=load(d,"pl/pl01.dat",&hn);gh_bundle room;C(!gh_bundle_open(raw,rn,&room));
 gh_heap*heap;C(!gh_heap_create(32*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&s->pools,&room,heap));
 gh_stage_slots gs={0},rs={0};C(!gh_game_objects_create(&gs,0,&s->objects)&&!gh_game_objects_create(&rs,1,&s->room_objects)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));int added;
 C(!gh_game_objects_add_pinned_001fece0(s->objects,0x100,pl,pn,&added)&&!gh_game_objects_set_file_extent(s->objects,0x100,pl,pn)&&!gh_game_objects_add_pinned_001fece0(s->objects,0x101,hair,hn,&added)&&!gh_game_objects_set_file_extent(s->objects,0x101,hair,hn));
 gh_game_math_globals math={0};C(!gh_game_math_globals_from_elf(&math,elf,en)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 C(!gh_game_world_light_construct_002d6d80(&s->world_light)&&!gh_game_world_light_initialize_with_heap_002d6f40(&s->world_light,&room,heap));
 C(!gh_scene_actors_0012e670(&s->scene_tables,&room)&&!gh_scene_dynamic_bind(&s->dynamic_objects,&s->scene_tables,heap));
 gh_stage_textures*textures;C(!gh_stage_textures_create(&textures));uint8_t serial=33;
 gh_scene_mesh_construction_bindings construction={textures,&s->world_light,elf,en};s->meshes.factory_serial=&serial;
 C(!gh_scene_meshes_bind_construction(&s->meshes,&construction)&&!gh_scene_meshes_construct_0031d1b0(&s->meshes,&s->scene_tables,&work,&room,&s->pools,heap)&&s->meshes.constructed_count==1);
 gh_player_factory_bindings fb={&s->title_player,&s->pools,s->objects,s->room_objects,&work,d,saveview,&serial};int original;
 C(!gh_game_player_factory_create_0030fa98(&s->player_factory,&fb,&original)&&original&&!gh_actor_model_bind_packet_inputs(&s->player_model,heap,s->world_light.scalar+4));
 fixture c={s,heap,{0},elf,en,NULL};C(!gh_player_shared_vector_from_elf(&c.vector,elf,en));
 gh_player_init_bindings pb={.factory=&s->player_factory,.work=&work,.current_player=&s->title_player,.model_initialize_00149738=init_model,.model_context=&c};
 C(gh_game_player_initialize_00107f58(&s->player_init,&pb)==GH_PLAYER_INIT_UNSUPPORTED&&s->player_init.frontier==0x30fa98&&s->player_model.ready);
 C(!gh_collision_pairs_construct_002b8ae0(&s->collision_pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&s->collision_pairs));gh_game_collision_solids_reset_00134690(&s->collision_solids);
 gh_player_node_names names={0};C(!gh_player_node_names_from_elf(&names,elf,en));
 gh_player_init_tail_bindings tb={.prefix=&s->player_init,.parent_model=&s->player_model,.child=&s->player_child,.attachment=&s->player_attachment,.solids=&s->collision_solids,.default_heap=heap,.save=saveview,.initialize_child=init_child,.child_context=&c,.init=init,.pairs=&s->collision_pairs,.math_globals=&math,.shape_policy=GH_STATIC_BINARY32_REFERENCE,.node_names=&names};
 gh_player_init_status made=gh_game_player_initialize_tail_00107f58(&s->player_tail,&tb);
 fprintf(stderr,"R022 reset real graph init%d PC%X vectors%u/%u/%u/%u parts%u/%u blocks%u/%u\n",made,s->player_tail.frontier,s->pools.vectors[0].count,s->pools.vectors[1].count,s->pools.vectors[2].count,s->pools.vectors[3].count,s->player_model.parts_allocated,s->player_child.model.parts_allocated,s->pools.blocks[0].used_count,s->pools.blocks[1].used_count);
 C(made==GH_PLAYER_INIT_UNSUPPORTED&&s->player_tail.frontier==0x2a8578&&s->player_attachment.attached&&s->child_tail.complete&&s->player_model.ready&&s->player_child.model.ready&&s->pools.vectors[0].count==3&&s->pools.vectors[1].count==1&&s->pools.vectors[2].count==0&&s->pools.vectors[3].count==2);
 /* Unknown actors and an expired authored source fail before any side effect. */
 uint32_t pc=0;gh_room_object_binding *binding=NULL;for(size_t i=0;i<s->pools.object_slots;i++)if(s->pools.objects[i].kind==GH_ROOM_OBJECT_PLAYER)binding=s->pools.objects+i;C(binding);
 C(s->work5f8==&s->player_child&&s->child_tail.work5f8==&s->work5f8);
 s->child_tail.work5f8=NULL;
 C(gh_game_services_soft_reset_owners_0030f5f0(s,&pc)==GH_SERVICES_FRONTIER&&pc==0x100420&&!s->soft_reset_owners_stage);
 s->child_tail.work5f8=&s->work5f8;
 uint16_t kind=binding->kind;binding->kind=0xffff;C(gh_game_services_soft_reset_owners_0030f5f0(s,&pc)==GH_SERVICES_FRONTIER&&pc==0x312708&&!s->soft_reset_owners_stage);binding->kind=kind;
 s->player_factory.resource.source.generation++;C(gh_game_services_soft_reset_owners_0030f5f0(s,&pc)==GH_SERVICES_FRONTIER&&pc==0x30f8b0&&!s->soft_reset_owners_stage);s->player_factory.resource.source.generation--;
 /* A real native model borrow pauses disposal without a fake death flag. */
 C(!gh_actor_model_sound_borrow(&s->player_model));const gh_game_mt random=init->random;const uint32_t flags=u32(s->title_player.view.bytes+0x250);
 gh_game_services_status e=gh_game_services_soft_reset_owners_0030f5f0(s,&pc);fprintf(stderr,"R022 reset pause%d PC%X stage%u\n",e,pc,s->soft_reset_owners_stage);
 C(e==GH_SERVICES_FRONTIER&&pc==0x149738&&s->soft_reset_owners_stage==3&&s->player_model.ready&&u32(s->title_player.view.bytes+0x250)==flags);
 const size_t used=gh_heap_used(heap);for(unsigned retry=0;retry<2;retry++)C(gh_game_services_soft_reset_owners_0030f5f0(s,&pc)==e&&pc==0x149738&&gh_heap_used(heap)==used&&!memcmp(&random,&init->random,sizeof(random)));
 C(!gh_actor_model_sound_return(&s->player_model));e=gh_game_services_soft_reset_owners_0030f5f0(s,&pc);fprintf(stderr,"R022 reset complete%d PC%X stage%u\n",e,pc,s->soft_reset_owners_stage);
 C(!e&&!s->work5f8&&!s->child_tail.complete&&!s->child_tail.child&&!s->child_tail.work5f8&&s->soft_reset_owners_stage==5&&!s->title_player.ready&&!s->player_factory.handle&&!s->player_child.handle&&!s->player_model.ready&&!s->player_child.model.ready&&!s->pools.vectors[0].count&&!s->pools.vectors[1].count&&!s->pools.vectors[3].count&&!s->pools.blocks[0].used_count&&!s->pools.blocks[1].used_count&&!memcmp(&random,&init->random,sizeof(random)));
 C(!gh_game_services_soft_reset_owners_0030f5f0(s,&pc)&&!gh_room_registries_release_0030f5f0(&s->pools)&&!gh_room_model_pool_release_00150078(&s->pools)&&!gh_room_aux_pool_release_001492c8(&s->pools));
 /* 754220 precedes 754240 on the warm path, even with a stale REL hook. */
 void *backing=s->pools.arenas[1].allocation.pointer;C(backing&&s->pools.initialized);
 C(!gh_scene_at_initialize_units_002c0f90(&s->scene_at,&room,heap,0x22,1)&&s->scene_at.native_units&&s->scene_at.ready);
 s->room_pack.room=0x22;s->results_state=8;
 s->scenario_exit=(gh_scene_hook){GH_SCENE_HOOK_NATIVE,room_all_clear_exit,s};
 s->pools.arenas[1].live_allocations=1;
 C(gh_game_services_arena_phase_0030ecf8(s,1,0x754220,&pc)==GH_SERVICES_BUSY&&pc==0x2a94f0&&s->scenario_exit.call);
 s->pools.arenas[1].live_allocations=0;s->results_pair_bound=1;
 C(gh_game_services_arena_phase_0030ecf8(s,1,0x754220,&pc)==GH_SERVICES_BUSY&&s->scenario_exit.call);
 s->results_pair_bound=0;s->scenario_exit.context=&pc;
 C(gh_game_services_arena_phase_0030ecf8(s,1,0x754220,&pc)==GH_SERVICES_BUSY&&s->scenario_exit.call);
 C(s->scene_at.ready&&s->scene_at.native_units);s->scenario_exit.context=s;
 C(!gh_game_services_arena_phase_0030ecf8(s,1,0x754220,&pc)&&!pc&&!s->scenario_exit.call&&s->pools.arenas[1].allocation.pointer==backing);
 C(!s->scene_at.ready&&!s->scene_at.native_units);
 C(!gh_game_services_arena_phase_0030ecf8(s,1,0x754240,&pc)&&!s->pools.initialized&&!s->pools.arenas[1].allocation.pointer);
 C(!gh_scene_actors_reset_0012e800(&s->scene_tables)&&!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_game_world_light_release_presets(&s->world_light)&&!gh_collision_pairs_release(&s->collision_pairs)&&!gh_game_room_pools_release(&s->pools));
 gh_stage_textures_destroy(textures);gh_game_objects_destroy(s->room_objects);gh_game_objects_destroy(s->objects);C(!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 free(s);free(init);free(raw);free(pl);free(hair);free(elf);gh_disc_close(d);puts("PASS real R022 mesh+PL00/PL01 full model/child/hitarea graph bulk reset, source/foreign denial, borrow pause/retry, registry+block release and heap0; no original actor death/Move");return 0;
}
