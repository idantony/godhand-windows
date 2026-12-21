#include "game_enemy_actor.h"
#include "game_enemy_request.h"
#include "game_enemy_row2.h"
#include "game_effect_em6a.h"
#include "disc.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"EM6A line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t late_word(const void *p){uint32_t n;memcpy(&n,p,4);return n;}
static void late_put(void *p,uint32_t n){memcpy(p,&n,4);}
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
#include "r801_entry_fx_fixture.inc"
static void check(gh_disc *disc,const uint8_t *elf,size_t elf_bytes,unsigned missing)
{
 const unsigned room_id=0x801,row=0,kind=0x26a;
 char path[40];snprintf(path,sizeof(path),"st%u/r%03x.dat",room_id>>8,room_id);size_t rn,en,ln;uint8_t *rd=load(disc,path,&rn);
 snprintf(path,sizeof(path),"em/em%02x.dat",kind-0x200);uint8_t *em=load(disc,path,&en),*language=load(disc,"etc/core_usa.bin",&ln);
 gh_bundle bundle,lang;gh_bundle_entry ems,idd;C(!gh_bundle_open(rd,rn,&bundle)&&!gh_bundle_find(&bundle,"EMS",0,&ems));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(64*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,heap));
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);uint8_t save_data[GH_CORE_SAVE_BYTES]={0},scenario=0,serial=0,stop=0,state=0;float rate=1;
 gh_core_save_view save={save_data,sizeof(save_data)};gh_boot_work work={.room=(uint16_t)room_id,.phase569=2,.canonical_rate574=1};
 C(!gh_core_save_system_init(save)&&!gh_game_init_002a5b18(init,&work,&state,&rate,save));late_put((uint8_t*)&work+0x5e4,0x20000000);work.canonical_rate574=1;
 gh_game_prepare prepare={0};gh_room_state room={0};gh_em_scene_placements placements={.stop_flag=&stop};int loaded=0;
 C(!gh_game_prepare_002a5d40(&prepare,save,(uint16_t)room_id,&state)&&!gh_room_state_select_002bebc8(&prepare,(uint16_t)room_id,0,&room)&&
  !gh_em_scene_load_native_00294b98(&placements,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 gh_enemy_request request={0};int spawn=0;int16_t hp=0;uint32_t pc=0;
 C(!gh_enemy_request_from_room_00294ca0(&room,row,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&request,&spawn,&hp,&pc)&&spawn&&request.object_kind==kind&&gh_enemy_is_cem00_placement(&request,(uint16_t)room_id));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*objects;int added=0;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&!gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
 C(!gh_game_objects_add_pinned_001fece0(objects,kind,em,en,&added)&&added&&!gh_game_objects_set_file_extent(objects,kind,em,en));
 gh_id_state *ids=calloc(1,sizeof(*ids));gh_id_runtime *id_runtime=NULL;gh_game_cockpit *cockpit=NULL;
 C(ids&&!gh_bundle_open(language,ln,&lang)&&!gh_id_find_language_data(&lang,&idd)&&!gh_id_system_init_002acc70(ids,&idd)&&!gh_id_runtime_create(ids,1,&id_runtime)&&!gh_id_runtime_set_path_policy(id_runtime,GH_ID_PATH_REFERENCE_NEAREST)&&!gh_game_cockpit_create(id_runtime,ids,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save));
 uint32_t fog=0;gh_enemy_entry_bindings b={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE,.boot_elf=elf,.boot_elf_bytes=elf_bytes};
 size_t cn;uint8_t *core=load(disc,"etc/core.dat",&cn);gh_game_effects *effects=calloc(1,sizeof(*effects));
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&bundle));b.effects=effects;
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 gh_effect_create_bindings fx={.storage={effects,esp,NULL,0x100180,0x26060,gh_effect_create_actor_match,effects},.work=&work,.random=&init->random};
 gh_enemy_actor_bindings bindings={.entry=b,.cockpit=cockpit,.ik=&ik,.canonical_rate=&work.canonical_rate574,.spawn_effect=&fx,.numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE};
 gh_enemy_actor actor={0};gh_game_title_player *original=NULL;
 gh_actor_motion_status status=gh_enemy_actor_enter_002905d0(&actor,&bindings,&request,0,0,&original);
 fprintf(stderr,"EM6A first status%u pc%X stage%u motion%u effect%u row%u complete%u\n",status,actor.frontier,actor.stage,actor.motion.stage,actor.spawn_effect.stage,actor.spawn_effect.row,actor.spawn_effect.complete);
 C(status==GH_ACTOR_MOTION_UNSUPPORTED&&actor.frontier==0x306528&&actor.stage==3&&actor.motion.stage==2&&!original);
 gh_enemy_entry *entry=&actor.entry;gh_actor_model *model=&entry->initialize.model.model;
 C(entry->initialize.effect_bank.bytes==em+late_word(em+0x3d30)&&actor.spawn_effect.active&&!actor.spawn_effect.stage&&!actor.spawn_effect.complete&&gh_enemy26a_entry_effect_request(model,&actor.spawn_effect));
 unsigned refs=0;for(unsigned i=0;i<64;i++)if(effects->resources[i].kind==0xc2){refs=effects->resources[i].references;C(refs==1&&effects->resources[i].tbl1.bytes&&effects->emd_tables[0xc2].bytes);}C(refs==1);
 const gh_game_mt before=init->random;const size_t allocated=gh_heap_used(heap);
 C(gh_enemy_actor_enter_002905d0(&actor,&bindings,&request,0,0,&original)==status&&actor.frontier==0x306528&&gh_heap_used(heap)==allocated&&!memcmp(&before,&init->random,sizeof(before)));
 gh_effect_create_call copied=actor.spawn_effect;copied.identity=&copied;C(!gh_enemy26a_entry_effect_request(model,&copied));
 for(unsigned bad=0;bad<8;bad++){
  uint32_t action=late_word(entry->object.view.bytes+0x2f4);uint64_t generation=entry->resource.source.generation;gh_effect_create_call *q=&actor.spawn_effect;
  if(bad==0)q->request.mode=0;if(bad==1)q->request.selector=0;if(bad==2)q->request.index=0xb;if(bad==3)entry->resource.source.generation++;if(bad==4)late_put(entry->object.view.bytes+0x2f4,0x100);if(bad==5)q->configuration_nested_scale=0x3f800000;if(bad==6)actor.stage=4;if(bad==7)q->configuration_part4_stun=1;
  C(!gh_enemy26a_entry_effect_request(model,q)&&!memcmp(&before,&init->random,sizeof(before)));
  q->request.mode=1;q->request.selector=-1;q->request.index=0xc;entry->resource.source.generation=generation;late_put(entry->object.view.bytes+0x2f4,action);q->configuration_nested_scale=0;q->configuration_part4_stun=0;actor.stage=3;
 }
 gh_effect_view est={0};C(!gh_effect_est_at_00306030(effects,0xc2,0xc,&est)&&est.bytes&&est.size==16+0x2f0);const uint32_t est_magic=late_word(est.bytes);
 if(missing==1)C(!gh_game_effects_release_26a_00305778(effects,entry->initialize.effect_bank));
 if(missing==2)late_put((void*)est.bytes,0);
 fx.storage.emitters=emit;
 if(!missing){
  gh_effect_create_bindings exact=fx;exact.model=model;
  uint8_t *row=(uint8_t*)est.bytes+16;const uint8_t byte=row[0x12e];row[0x12e]^=1;
  C(gh_game_effect_create_00306528(&actor.spawn_effect,&exact)==GH_EFFECT_UNSUPPORTED&&actor.spawn_effect.frontier==0x3066d0&&!actor.spawn_effect.stage&&!memcmp(&before,&init->random,sizeof(before)));row[0x12e]=byte;
 }
 status=gh_enemy_actor_enter_002905d0(&actor,&bindings,&request,0,0,&original);
 fprintf(stderr,"EM6A resumed status%u pc%X stage%u motion%u effectstage%u row%u count%u complete%u ret%d\n",status,actor.frontier,actor.stage,actor.motion.stage,actor.spawn_effect.stage,actor.spawn_effect.row,actor.spawn_effect.count,actor.spawn_effect.complete,actor.spawn_effect.original_return);
 C(actor.spawn_effect.complete&&actor.stage>=4&&actor.frontier!=0x306528);
 if(missing){
  C(!actor.spawn_effect.original_return&&!actor.spawn_effect.count&&!actor.spawn_effect.row&&!memcmp(&before,&init->random,sizeof(before)));
  if(missing==1)C(!gh_game_effects_register_26a_00305758(effects,entry->initialize.effect_bank));
  if(missing==2)late_put((void*)est.bytes,est_magic);
 }else{
 C(actor.spawn_effect.original_return==1&&actor.spawn_effect.count==1&&actor.spawn_effect.row==1);
 gh_game_mt expected=before;uint32_t draw;C(!gh_game_mt_next_0030f348(&expected,&draw)&&!memcmp(&expected,&init->random,sizeof(expected)));
 gh_effect_emitter_view view;C(!gh_effect_create_emitter_at(effects,actor.spawn_effect.slot,&view)&&view.initialized&&view.record.bytes==actor.spawn_effect.est.bytes+16&&view.actor==&entry->object.view&&late_word(view.payload+0x18c)==0x000c00c2&&late_word(view.payload+0x110)==1&&late_word(view.payload+0x220)==draw);
 check_r801_entry_fx(effects,(gh_effect_release_bindings){effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects},model,init,&work,elf,elf_bytes,actor.spawn_effect.slot);
 C(gh_enemy204_release_effect_bank_00305778(&entry->initialize)==GH_ACTOR_MODEL_BUSY&&entry->initialize.frontier==0x305778&&entry->initialize.effect_bank.bytes);
 /* Reproduce the later EV33 mark after the last child has unlinked.
  * Slot identity survives bank retirement until 300628 destroys it. */
 const unsigned slot=actor.spawn_effect.slot;
 const unsigned off=4*(slot>>5);
 const uint32_t actor_flags=late_word(model->root.bytes+0x250);
 entry->published=0;
 init->enemy_actors[entry->slot]=NULL;
 late_put(model->root.bytes+0x250,actor_flags|0xe0000002u);
 late_put(view.payload+0x114,late_word(view.payload+0x114)|0x40000000u);
 C(!gh_effect_create_prepare_actor_retirement(effects,&entry->object.view));
 C(gh_enemy204_release_effect_bank_00305778(&entry->initialize)==GH_ACTOR_MODEL_BUSY);
 late_put(emit+0x26040+off,late_word(emit+0x26040+off)|(UINT32_C(0x80000000)>>(slot&31)));
 C(!gh_effect_create_prepare_actor_retirement(effects,&entry->object.view));
 gh_effect_emitter_view cleanup;
 C(!gh_effect_create_emitter_at(effects,slot,&cleanup)&&cleanup.cleanup_only&&!cleanup.actor&&
   !cleanup.model&&!cleanup.part&&cleanup.serial==view.serial&&cleanup.record.bytes!=view.record.bytes&&
   !memcmp(cleanup.record.bytes,view.record.bytes,0x2f0));
 C(!gh_enemy204_release_effect_bank_00305778(&entry->initialize)&&!entry->initialize.effect_bank.bytes);
 late_put(model->root.bytes+0x250,actor_flags);
 init->enemy_actors[entry->slot]=&entry->object;
 entry->published=1;
 }
 C(late_word(entry->object.view.bytes+0x2f4)==0x6b00);
 gh_effect_create_forget_on_owner_destroy(effects);C(!gh_enemy_actor_shutdown_native(&actor)&&!gh_game_cockpit_destroy(cockpit));gh_id_runtime_destroy(id_runtime);free(ids);gh_game_objects_destroy(objects);gh_game_objects_destroy(global);free(init);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(language);free(em);free(rd);free(core);free(esp);free(emit);free(effects);
 fprintf(stderr,"PASS R801 EM6A case%u true Entry/C2 registration/exact2049AC: valid1emitter1MT or originalmissing/invalid0return0MT; stable retry/identity negatives/borrowbarrier/native hostabort heap0\n",missing);
}
int main(int argc,char **argv){C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t n=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(n);C(elf&&!gh_disc_read_boot_elf(d,0,elf,n));for(unsigned missing=0;missing<3;missing++)check(d,elf,n,missing);free(elf);gh_disc_close(d);return 0;}
