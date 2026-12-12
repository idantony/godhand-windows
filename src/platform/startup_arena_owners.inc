/* Private startup_host implementation fragment. Include AFTER the complete
 * gh_startup_host definition. Read-only: no release, poll, detach or arena reset.
 * 30ECF8 sets default3C3CF0=754220, not754210. Shared h->heap does NOT imply
 * that every live allocation belongs to the arena currently being reset. */
typedef struct {uint32_t frontier,original_arena;const char *owner;gh_r207_allocation allocation;size_t bytes;int detail;uint8_t frontier_relative;} gh_startup_arena_diagnostic;
typedef struct {gh_r207_allocation allocation;uint32_t arena,release_pc;const char *name;size_t bytes;} gh_startup_heap_owner;
static gh_reset_status startup_arena_block(gh_startup_arena_diagnostic *d,uint32_t pc,uint32_t arena,const char *name,gh_r207_allocation a,size_t bytes,int detail)
{*d=(gh_startup_arena_diagnostic){pc,arena,name,a,bytes,detail,(uint8_t)(pc&&pc<0x10000)};return GH_RESET_UNSUPPORTED;}
static gh_reset_status startup_arena_add(const gh_startup_host *h,uint32_t target,gh_startup_arena_diagnostic *d,
 gh_startup_heap_owner *owners,size_t *count,gh_r207_allocation allocation,uint32_t arena,uint32_t pc,const char *name)
{
 if(!allocation.pointer)return GH_RESET_OK;size_t bytes=0;
 gh_mem_error e=gh_heap_allocation_bytes(h->heap,allocation,&bytes);
 if(e)return startup_arena_block(d,pc,arena,name,allocation,0,e);
 if(arena==target||!arena)return startup_arena_block(d,pc,arena,name,allocation,bytes,0);
 if(*count>=192)return startup_arena_block(d,pc,arena,"owner inventory capacity",allocation,bytes,GH_MEM_CAPACITY);
 owners[(*count)++]=(gh_startup_heap_owner){allocation,arena,pc,name,bytes};return GH_RESET_OK;
}
static gh_reset_status startup_arena_view(uint32_t target,gh_startup_arena_diagnostic *d,const gh_startup_heap_owner *owners,
 size_t count,const void *source,size_t bytes,uint32_t pc,const char *name)
{
 if(!source)return GH_RESET_OK;uintptr_t at=(uintptr_t)source;
 for(size_t i=0;i<count;i++){uintptr_t base=(uintptr_t)owners[i].allocation.pointer;
  if(at>=base&&at-base<=owners[i].bytes&&bytes<=owners[i].bytes-(at-base))return GH_RESET_OK;
 }
 return startup_arena_block(d,pc,0,name,(gh_r207_allocation){(void *)source,NULL},bytes,(int)target);
}
#ifdef GH_NATIVE_STARTUP_QA
#include "id_view_diagnostic.h"
static void startup_trace_id_views(const gh_startup_host *h,uint32_t target,
 const gh_startup_heap_owner *owners,size_t count)
{
 const char *enabled=getenv("GODHAND_QA_ID_VIEW_OWNERS");
 if(!enabled||strcmp(enabled,"1"))return;
 for(unsigned slot=0;slot<32;slot++){
  const gh_id_pair *pair=&h->id.pair[slot];
  if(!pair->bound&&!pair->data.bytes&&!pair->texture_data.bytes)continue;
  for(unsigned part=0;part<2;part++){
   const gh_bundle_entry *view=part?&pair->texture_data:&pair->data;
   gh_id_view_match match=gh_id_view_classify(view->bytes,view->size,NULL,0,0);
   for(size_t i=0;i<count;i++){
    gh_id_view_match candidate=gh_id_view_classify(view->bytes,view->size,
     owners[i].allocation.pointer,owners[i].bytes,i);
    if(candidate.owner_index!=SIZE_MAX){match=candidate;if(!strcmp(match.classification,"contained"))break;}
   }
   const gh_startup_heap_owner *owner=match.owner_index==SIZE_MAX?NULL:owners+match.owner_index;
   fprintf(stderr,"QA_ID_VIEW_OWNER {\"tick\":%llu,\"target_arena\":%u,\"slot\":%u,\"bound\":%u,\"part\":\"%s\",\"pointer\":\"%p\",\"bytes\":%zu,\"classification\":\"%s\",\"owner\":\"%s\",\"owner_pointer\":\"%p\",\"owner_bytes\":%zu,\"owner_offset\":%zu,\"owner_arena\":%u,\"release_pc\":%u}\n",
    (unsigned long long)h->ticks,target,slot,(unsigned)pair->bound,part?"texture":"data",
    (const void*)view->bytes,view->size,match.classification,owner?owner->name:"unknown",
    owner?owner->allocation.pointer:NULL,owner?owner->bytes:0,match.offset,
    owner?owner->arena:0,owner?owner->release_pc:0);
  }
 }
}
#endif
static gh_reset_status gh_startup_external_arena_guard(const gh_startup_host *h,uint32_t target,gh_startup_arena_diagnostic *d)
{
 if(!h||!d||!h->heap||(target!=0x754210&&target!=0x754230))return GH_RESET_FAILED;
 *d=(gh_startup_arena_diagnostic){0};gh_startup_heap_owner owners[192];size_t count=0;
 gh_reset_status status;
#define ARENA_OWNER(a,ar,pc,name) do{status=startup_arena_add(h,target,d,owners,&count,(a),(ar),(pc),(name));if(status)return status;}while(0)
 /* Original30D358 explicitly reads both startup bundles from754200;
  * original30D5C8 likewise retains core/RoomJmpTbl/43 common object buffers. */
 if(h->bundle_count>2)return GH_RESET_FAILED;
 for(unsigned i=0;i<h->bundle_count;i++)ARENA_OWNER(h->bundles[i].allocation,0x754200,0x30d358,"startup core/language bundle");
 ARENA_OWNER(h->game_assets.core,0x754200,0x30d5c8,"retained core.dat");
 ARENA_OWNER(h->game_assets.room_jump,0x754200,0x30d5c8,"retained RoomJmpTbl");
 for(unsigned i=0;i<43;i++)ARENA_OWNER(h->game_assets.objects[i],0x754200,0x30d5c8,"retained common/player buffer");
 /* Event297378/297540 and30F550 load default3C3CF0, assigned754220.
  * Event release remains a separate, earlier original operation. */
 ARENA_OWNER(h->event_module.allocation,0x754220,0x2962f0,"Event module (default754220)");
 ARENA_OWNER(h->event_resource.allocation,0x754220,0x2974f0,"Event DATA (default754220)");
 /* Timing/actor work use the retained default room provider. Their exact
  * default source has not been established here; do not relabel them by size. */
 ARENA_OWNER(h->event_timing.allocation,0,0x5578,"Event timing source not yet mapped");
 ARENA_OWNER(h->event_actor_create.work,0,0x297ad0,"Event actor work source not yet mapped");
 /* MC DLL has explicit754230 in2AE4A8. Subscreen allocations need separate
  * provenance; the host currently passes the same heap for BOTH parameters. */
 const gh_mc_task_state *mc[2]={&h->mc,&h->mc_save_task.common};
 for(unsigned i=0;i<2;i++){
  ARENA_OWNER(mc[i]->module,0x754230,0x2ae5e8,"McPort DLL754230");
  ARENA_OWNER(mc[i]->id_resource.allocation,0,0x83e8,"MC ID resource subscreen source unverified");
  ARENA_OWNER(mc[i]->load_payload,0,0x10f8,"MC load payload subscreen source unverified");
  ARENA_OWNER(mc[i]->checks.icon_work,i?0x754220:0,0x140,"MC icon work (save RoomHeap/load subscreen)");
 }
 ARENA_OWNER(h->mc_save_task.current_record,0x754220,0x3e40,"MC save current RoomHeap record");
 ARENA_OWNER(h->mc_save_task.previous_record,0x754220,0x3e40,"MC save previous RoomHeap record");
 ARENA_OWNER(h->mc_save_task.save_file,0x754220,0x3e40,"MC save RoomHeap file");
 if(target==0x754230){
  for(unsigned i=0;i<2;i++){int live=0;
   if(h->id_runtime){gh_id_error e=gh_id_runtime_base_is_live(h->id_runtime,&mc[i]->id_base,&live);
    if(e)return startup_arena_block(d,0x83e8,0x754230,"MC ID owner observation",(gh_r207_allocation){0},0,e);}
   if(mc[i]->module_loaded||mc[i]->mc_sys_initialized||mc[i]->ui_initialized||mc[i]->id_base.initialized||live||mc[i]->id_resource.pair_bound)
    return startup_arena_block(d,mc[i]->module_loaded?0x2ae5e8:0x83e8,0x754230,"live MC module/UI namespace",mc[i]->module,0,live);
  }
  if(h->id.pair[0xb].bound||h->id.pair[0xb].data.bytes||h->id.pair[0xb].texture_data.bytes)
   return startup_arena_block(d,0x83e8,0x754230,"MC slotB remains bound",(gh_r207_allocation){0},0,0);
 }
 if(h->bgm){
  if(target==0x754210&&(gh_bgm_requests_active(h->bgm)||gh_bgm_requests_pending(h->bgm)))
   return startup_arena_block(d,0x2ccb10,0x754210,"ADX requests/work373BA8",(gh_r207_allocation){0},0,0);
  for(unsigned slot=0;slot<16;slot++)for(unsigned part=0;part<2;part++){gh_r207_allocation a;
   gh_bgm_status e=gh_bgm_requests_heap_owner(h->bgm,slot,part,&a);if(e)return GH_RESET_FAILED;
   ARENA_OWNER(a,0x754210,0x2ccb10,"native ADX work/source owner");}
 }
 ARENA_OWNER(h->sound_scene.loading,0x754210,0x2cf310,"room SES bank2 read owner");
 ARENA_OWNER(h->event_audio.afd,0,0x2cff90,"BGM1 AFD pool not yet mapped");
 ARENA_OWNER(h->event_audio.work,0,0x2cff90,"BGM1 directory pool not yet mapped");
 if(h->enemy_banks){
  if(!gh_enemy_se_banks_uses_registry(h->enemy_banks,h->audio))return GH_RESET_FAILED;
  for(int bank=0;bank<52;bank++)for(unsigned part=0;part<3;part++){gh_r207_allocation a;uint32_t arena=0;
   gh_enemy_se_status e=gh_enemy_se_heap_owner(h->enemy_banks,bank,part,&a,&arena);
   if(e==GH_ENEMY_SE_BOUNDS)break;if(e)return GH_RESET_FAILED;
   ARENA_OWNER(a,arena,0x2cf310,"dynamic SES actual selected pool");}
 }
 if(h->audio){
  for(int16_t bank=0;bank<48;bank++){gh_sound_span a,b,c,e;
   gh_audio_status found=gh_audio_bank_views(h->audio,bank,&a,&b,&c,&e);
   if(found==GH_AUDIO_NOT_FOUND)continue;if(found)return GH_RESET_FAILED;
   uint32_t arena=0x754210;gh_enemy_se_slot_view view;
   const int dynamic=bank==1||(bank>=7&&bank<=13)||(bank>=16&&bank<=19);
   if(dynamic){
    if(!h->enemy_banks||gh_enemy_se_slot_at(h->enemy_banks,bank,&view)!=GH_ENEMY_SE_OK||
       view.state!=2||!view.source_heap_global||!gh_audio_token_complete(h->audio,view.token))
     return startup_arena_block(d,0x2cf310,0,"published dynamic SES generation/provenance unknown",(gh_r207_allocation){0},a.size,bank);
    arena=view.source_heap_global;
   }
   if(arena==target)return startup_arena_block(d,0x2cf310,arena,"published SES source owner",(gh_r207_allocation){0},a.size,bank);
  }
  gh_sound_span table;
  if(gh_audio_bgm0_table(h->audio,&table)==GH_AUDIO_OK)
   return startup_arena_block(d,0x2cff90,0,"BGM0 data pool not yet mapped",(gh_r207_allocation){0},table.size,0);
 }
 if(target==0x754210&&h->voices&&gh_se_voice_external_adx_nodes(h->voices))
  return startup_arena_block(d,0x324ac8,0x754210,"external ADX work still active",(gh_r207_allocation){0},0,0);
 gh_game_services_scene_view scene={0};
 if(h->services){
  if(gh_game_services_get_scene_view(h->services,&scene))return GH_RESET_FAILED;
  if(scene.room_pack)ARENA_OWNER(scene.room_pack->allocation,0x754220,0x2a94f0,"live RoomPack754220");
  gh_r207_allocation room_work[GH_DEFAULT_ROOM_WORK_COUNT];
  if(gh_game_services_default_room_work_owners(h->services,room_work))return GH_RESET_FAILED;
  for(unsigned i=0;i<GH_DEFAULT_ROOM_WORK_COUNT;i++)ARENA_OWNER(room_work[i],0x754220,0x30ee08,"Room REL default754220 work");
  gh_r207_allocation tutorial;size_t tutorial_bytes;
  if(gh_game_services_tutorial_owner(h->services,&tutorial,&tutorial_bytes))return GH_RESET_FAILED;
  /*14706C/147088 pass754220 to200CB0;147188 only detaches its UI.
   * The independent allocation remains live until roomheap teardown. */
  ARENA_OWNER(tutorial,0x754220,0x147188,"tutorial ID source754220");
  /* Room REL heap selection is not exposed by its current native binding.
   * Identify it rather than counting it as an empty module arena. */
  if(scene.module)ARENA_OWNER(scene.module->input.allocation,0,0x2be818,"Room REL source heap unverified");
  if(scene.title_player&&scene.title_player->allocation_domain==GH_PLAYER_ALLOCATION_DEFAULT_HEAP)
   ARENA_OWNER(scene.title_player->allocation,0x754220,0x107e40,"default title object754220");
  if(scene.pools){
   for(unsigned i=0;i<4;i++)ARENA_OWNER(scene.pools->vectors[i].allocation,0x754220,0x2a94f0,"room vector backing754220");
   for(unsigned i=0;i<3;i++)ARENA_OWNER(scene.pools->arenas[i].allocation,0x754220,0x2a94f0,"RHT child-arena backing754220");
   for(unsigned i=0;i<2;i++)ARENA_OWNER(scene.pools->blocks[i].allocation,0x754220,0x2a94f0,"room block backing754220");
  }
 }
 /* A queued read borrows its actual allocation. Other known arenas' jobs
  * remain live; a missing provenance or target-arena job cannot pass. */
 for(unsigned i=0;i<GH_DVD_JOB_COUNT;i++)if(h->dvd.jobs[i].state){
  const gh_dvd_job *job=h->dvd.jobs+i;size_t j;
  for(j=0;j<count;j++)if(owners[j].allocation.pointer==job->allocation.pointer)break;
  if(j==count)return startup_arena_block(d,0x201098,0,"unclassified DVD allocation",job->allocation,job->byte_size,job->id);
 }
 if(h->card){gh_mc_ownership card;gh_mc_error e=gh_memory_card_ownership(h->card,&card);if(e)return GH_RESET_FAILED;
  if(target==0x754230&&(card.pending||card.open_file||card.staged_write||card.read_buffer||card.write_buffer))
   return startup_arena_block(d,0x3148,0x754230,"MC filesystem/borrowed buffer not ended",(gh_r207_allocation){0},0,card.pending);
  if(card.read_buffer){status=startup_arena_view(target,d,owners,count,card.read_buffer,1,0x3148,"MC pending read buffer provenance");if(status)return status;}
  if(card.write_buffer){status=startup_arena_view(target,d,owners,count,card.write_buffer,1,0x3148,"MC pending write buffer provenance");if(status)return status;}
 }
#ifdef GH_NATIVE_STARTUP_QA
 startup_trace_id_views(h,target,owners,count);
#endif
 /* Fonts/UI may legally borrow retained common or later room memory. Only
  * stale/unclassified/target-source views stop; no blanket empty-ID demand. */
 for(unsigned i=0;i<5;i++)if(h->font.slots[i].bound){const gh_font_slot *f=h->font.slots+i;
  status=startup_arena_view(target,d,owners,count,f->mst,f->mst_size,0x83e8,"font MST source lifetime");if(status)return status;
  status=startup_arena_view(target,d,owners,count,f->msa,f->msa_size,0x83e8,"font MSA source lifetime");if(status)return status;
 }
 for(unsigned i=0;i<32;i++)if(h->id.pair[i].bound){const gh_id_pair *pair=h->id.pair+i;
  status=startup_arena_view(target,d,owners,count,pair->data.bytes,pair->data.size,0x83e8,"ID pair source lifetime");if(status)return status;
  status=startup_arena_view(target,d,owners,count,pair->texture_data.bytes,pair->texture_data.size,0x83e8,"ID texture source lifetime");if(status)return status;
 }
 if(h->mc_messages.cursor.bytes){status=startup_arena_view(target,d,owners,count,h->mc_messages.cursor.bytes,h->mc_messages.cursor.size,0x83e8,"packed MC cursor lifetime");if(status)return status;}
 gh_r207_allocation expected[192],unmatched;for(size_t i=0;i<count;i++)expected[i]=owners[i].allocation;
 size_t bytes=0;gh_mem_error e=gh_heap_verify_membership(h->heap,expected,count,&unmatched,&bytes);
 if(e)return startup_arena_block(d,target==0x754210?0x30ed5c:0x30ed74,0,"unclassified shared heap allocation",unmatched,bytes,e);
#undef ARENA_OWNER
 return GH_RESET_OK;
}
