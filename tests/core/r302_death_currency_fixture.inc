#include "game_om300_retire.h"
/* The live QA11901 drop is original3C4. Test its existing cOmItem
 * constructor/resource/Init/defaultMove/mode3 separately from RNG selection. */
static void check_r302_currency_kind(gh_disc *disc,gh_enemy_actor *enemy,const gh_room_state *room,const gh_object_opacity_environment *environment,const uint8_t *elf,size_t elf_bytes,uint16_t kind)
{
 char path[24];snprintf(path,sizeof(path),"om/om%02x.dat",kind&255u);size_t bytes;uint8_t *data=load(disc,path,&bytes);C(bytes&&(kind!=0x3c4||bytes==16352));const uint64_t original=hash(data,bytes);
 gh_stage_slots slots={0};gh_game_objects *resources;C(!gh_game_objects_create(&slots,1,&resources)&&!gh_stage_slots_reset(&slots,NULL));int added=0;
 C(!gh_game_objects_add_pinned_001fece0(resources,kind,data,bytes,&added)&&added&&!gh_game_objects_set_file_extent(resources,kind,data,bytes));
 uint8_t save[GH_CORE_SAVE_BYTES]={0};for(unsigned i=0;i<128;i++)memset(save+0x28a+16*i,0xff,2);
 gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,enemy->b.actors,enemy->entry.b.room_heap));
 gh_om_initializer_bindings initializer={.save={save,sizeof(save)},.room_state=room,.work=enemy->entry.b.work,.packet_heap=enemy->entry.b.packet_heap,.fog_rgb=enemy->entry.b.fog_rgb,
  .init=enemy->entry.b.init,.dynamic=&dynamic,.shapes=&enemy->b.shapes,.solids=enemy->b.solids,.elf=elf,.elf_bytes=elf_bytes};
 gh_om_factory_bindings b={.pools=enemy->entry.b.pools,.work=enemy->entry.b.work,.room_state=room,.objects=enemy->entry.b.global_objects,.room_objects=resources,.factory_serial=enemy->entry.b.factory_serial,.initializer=&initializer};
 gh_object_resource_bindings unused={0};b.resources=&unused;gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,1));
 gh_om_runtime_create create={0};gh_om_object *item=NULL;C(!gh_om_factory_create_0030fa98(&factory,&create,kind,UINT16_MAX,&item)&&create.complete&&item&&item->registered&&item->allocation.bytes==0x690);
 int done=0;C(!gh_om_factory_initialize_runtime_item_001c0128(&factory,item,&done)&&done&&(!gh_om_item_factory_class(kind)||gh_om_runtime_item_resource(item)));
 C(item->item_creator==0x316540&&item->item_constructor==0x1c0068&&word(item->view.bytes+0x110)==((kind==0x3c3||kind==0x3c4)?0x40000000u:0x3f800000u)&&word(save+0x28a)==((uint32_t)kind<<16|0x302u));
 const uint32_t save_count=word(save+0x288);C(!gh_om_factory_initialize_runtime_item_001c0128(&factory,item,&done)&&done&&word(save+0x288)==save_count);
 if(gh_om_item_factory_class(kind)){const gh_om_object *owned=NULL;C(gh_om_factory_runtime_item_owner(&factory,&item->view,kind,&owned)&&owned==item);item->item_creator^=1;C(!gh_om_factory_runtime_item_owner(&factory,&item->view,kind,&owned));item->item_creator^=1;}
 item->resource.source.generation++;C(gh_game_objects_validate_source(item->resource_manager,&item->resource.source,item->resource.bytes,item->resource.file_extent)!=GH_OBJECT_OK);item->resource.source.generation--;C(!gh_game_objects_validate_source(item->resource_manager,&item->resource.source,item->resource.bytes,item->resource.file_extent));
 C(!gh_om_r101_item_position_001c2630(item->initialization,(const uint8_t*)enemy->entry.object.view.alias_f0));
 gh_om_frame_state frame={0};const float rate=1;gh_om_frame_runtime runtime={.init=enemy->entry.b.init,.scene_tables=enemy->b.actors,.canonical_rate=&rate,.solids=enemy->b.solids};
 const gh_object_opacity_environment opacity=*environment;C(!gh_om_frame_bind_runtime(&frame,&runtime)&&!gh_om_frame_bind_environment(&frame,&opacity));
 gh_object_move_request request={.handle=item->handle,.original_entry=0x1c0378,.actor=item->view};uint32_t pc=0;const gh_object_step_status moved=gh_om_frame_move(&frame,&factory,&request,enemy->entry.b.work,GH_STATIC_BINARY32_REFERENCE,&pc);if(moved)fprintf(stderr,"R302 currency Move status%u pc%X phase%u init%u rawState%X\n",moved,pc,frame.phase,item->initialization->stage,word(item->view.bytes+0x2f4));C(!moved&&frame.complete);
 const gh_game_mt mt=enemy->entry.b.init->random;C(!gh_om_frame_move(&frame,&factory,&request,enemy->entry.b.work,GH_STATIC_BINARY32_REFERENCE,&pc)&&!memcmp(&mt,&enemy->entry.b.init->random,sizeof(mt)));
 const uint32_t handle=item->handle;put(item->view.bytes+0x250,0xa0000002u);gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings retire={.factory=&factory,.tables=enemy->b.actors,.scroll=&scroll,.solids=enemy->b.solids};gh_om300_full_retirement retirement={0};
 const gh_room_pool_status retired=gh_om_retire_0030f8b0(&retirement,&retire,handle);if(retired)fprintf(stderr,"R302 currency retire e%u pc%X prefix%u stage%u model%u\n",retired,retirement.frontier,retirement.prefix.stage,retirement.stage,retirement.model.stage);C(!retired&&retirement.stage==5&&!item->registered&&!item->view.bytes&&!item->acquired&&
  !gh_om_retire_0030f8b0(&retirement,&retire,handle)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_om_factory_release(&factory));
 C(!gh_scene_dynamic_release(&dynamic));gh_game_objects_destroy(resources);C(original==hash(data,bytes));free(data);fprintf(stderr,"PASS R302 runtime%X real%zu-byteDAT/316540/1C0068/Init/saveOnce/owner+epoch refusals/realMove/nativeMode3\n",kind,bytes);
}

static void check_r302_currency(gh_disc *disc,gh_enemy_actor *enemy,const gh_room_state *room,const gh_object_opacity_environment *environment,const uint8_t *elf,size_t elf_bytes)
{const uint16_t kinds[]={0x3c1,0x3c3,0x3c4,0x3df};for(unsigned i=0;i<4;i++)check_r302_currency_kind(disc,enemy,room,environment,elf,elf_bytes,kinds[i]);}
