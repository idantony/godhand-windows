/* Pure native ownership proof: no startup boot, gameplay, audio or graphics. */
#include "../../src/platform/startup_host.c"
#include <stdio.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static void pass(gh_startup_host *h,uint32_t arena){gh_startup_arena_diagnostic d;
 gh_reset_status s=gh_startup_external_arena_guard(h,arena,&d);if(s)fprintf(stderr,"guard%08X status%d owner%s at%08X arena%08X bytes%zu detail%d\n",arena,s,d.owner?d.owner:"?",d.frontier,d.original_arena,d.bytes,d.detail);C(!s&&!d.frontier);}
static void load_bytes(gh_startup_host *h,const char *name,gh_r207_allocation *out,uint32_t *size){
 uint32_t job=gh_dvd_read_alloc_sized(&h->dvd,name,out,h->heap,0,size,0,0);C(job);
 for(unsigned i=0;i<8&&gh_dvd_check(&h->dvd,job);i++)C(!gh_dvd_pump(&h->dvd));C(!gh_dvd_check(&h->dvd,job));
}
static int unavailable_audio(void *host){return entry_frontier(host,0x2ca798,0,GH_VOICE_UNSUPPORTED);}
static int failed_audio(void *host){return failure(host,GH_HOST_AUDIO,GH_VOICE_ARGUMENT);}
static void check_asset_task_errors(gh_startup_host *owner)
{
 gh_startup_host *h=calloc(1,sizeof(*h));C(h);
 h->game_assets=(gh_game_assets){.work=&h->work,.dvd=&owner->dvd,.heap=owner->heap,
     .threads=owner->threads,.sound_context=h};
 game_assets_entry(h,0);
 C(h->phase==GH_HOST_FRONTIER&&h->unavailable_entry==0x2ca798);
 h->error=GH_HOST_OK;h->game_assets.sound_startup=unavailable_audio;
 game_assets_entry(h,0);
 C(h->phase==GH_HOST_FRONTIER&&h->error==GH_HOST_ENTRY_UNAVAILABLE&&h->subsystem_error==GH_VOICE_UNSUPPORTED);
 h->error=GH_HOST_OK;h->game_assets.sound_startup=failed_audio;
 game_assets_entry(h,0);
 C(h->phase==GH_HOST_FAILED&&h->error==GH_HOST_AUDIO&&h->subsystem_error==GH_VOICE_ARGUMENT);
 free(h);
}
static void check_warm_save_owners(gh_startup_host *h,gh_game_services_scene_view *scene)
{
 gh_game_prepare *prepare=scene->prepare;
 gh_room_state *room=scene->room_state;
 memset(prepare,0xa5,sizeof(*prepare));
 C(!gh_room_state_select_002bebc8(prepare,0x102,0,room));
 const gh_room_record *record=room->record;
 const uint32_t handle=room->native_handle;
 C(handle&&room->active);
 uint8_t expected[GH_CORE_SAVE_BYTES];
 C(!gh_core_save_system_init((gh_core_save_view){expected,sizeof(expected)}));
 memset(h->save_bytes,0xab,sizeof(h->save_bytes));
 const gh_screen_fade fade=h->fade;
 uint32_t debug=0x800,frontier=0;
 memcpy(h->work.pad590+4,&debug,4);
 h->warm_root_stage=4; /* The independent test begins after display setup. */
 C(warm_root_advance(h,&frontier)==GH_RESET_FAILED&&frontier==0x15fd98);
 C(h->save_bytes[0]==0xab&&room->native_handle==handle);
 C(!gh_game_children_create(NULL,&h->game_children));
 C(warm_root_advance(h,&frontier)==GH_RESET_UNSUPPORTED&&frontier==0x201ad0);
 C(h->warm_root_stage==6&&!memcmp(&fade,&h->fade,sizeof(fade)));
 C(!memcmp(h->save_bytes,expected,sizeof(expected))&&prepare->global_0061a994==0xa5a5a5a5u);
 C(!room->active&&!room->native_handle&&!room->size&&room->record==record);
 for(unsigned i=0;i<sizeof(prepare->fields);i++){
  uint8_t value=(i>=4&&i<8)||(i>=0x165c&&i<0x1660)?0xa5:0;
  if(i==0x1658)value=1; /* Selected R102 page index is preserved. */
  C(prepare->fields[i]==value);
 }
 /* A later missing provider must not cause either in-RAM reset to run again. */
 h->save_bytes[0]=0x7b;prepare->fields[8]=0xb7;
 C(warm_root_advance(h,&frontier)==GH_RESET_UNSUPPORTED&&frontier==0x201ad0);
 C(h->save_bytes[0]==0x7b&&prepare->fields[8]==0xb7);
 gh_game_children_destroy(h->game_children);h->game_children=NULL;
 memset(h->work.pad590+4,0,4);
 C(!gh_system_menu_from_disc(&h->system_menu,h->disc));
 for(unsigned warm=0;warm<2;++warm){
  h->warm_root_stage=7;h->startup_returned=1;
  h->work.flags=warm?0x80000u:0;
  h->system_menu.active_3c2554=1;*scene->system_menu_enabled=1;
  const unsigned previous=h->next_tasks;
  (void)warm_root_advance(h,&frontier);
  C(h->warm_root_stage>=10&&h->records[3].running==2);
  C(h->records[0].running==(warm?2:0)&&h->next_tasks==previous+1+warm);
  C(h->startup_returned==(int)warm&&!h->system_menu.active_3c2554&&!*scene->system_menu_enabled);
  C(!gh_task_threads_cancel(h->threads,3));
  if(warm)C(!gh_task_threads_cancel(h->threads,0));
 }
}
static void check_default_room_work(void)
{
 gh_heap *heap,*foreign;C(!gh_heap_create(4096,&heap)&&!gh_heap_create(4096,&foreign));
 gh_r207_allocation owners[GH_DEFAULT_ROOM_WORK_COUNT]={0};
 static const size_t sizes[]={12,4,0x138,4,0x24,8};
 _Static_assert(sizeof(sizes)/sizeof(sizes[0]) == GH_DEFAULT_ROOM_WORK_COUNT,
                "Every room work owner needs an independent allocation test");
 C(gh_default_room_work_valid(heap,owners));
 for(unsigned i=0;i<GH_DEFAULT_ROOM_WORK_COUNT;i++){
  C(!gh_heap_allocate(heap,sizes[i],16,owners+i));memset(owners[i].pointer,0x5a,sizes[i]);
  C(gh_default_room_work_valid(heap,owners));
 }
 size_t used=gh_heap_used(heap);C(used==376);
 for(unsigned i=0;i<GH_DEFAULT_ROOM_WORK_COUNT;i++){
  gh_r207_allocation original=owners[i],bad;
  owners[i].owner=foreign;C(!gh_default_room_work_valid(heap,owners));owners[i]=original;
  C(!gh_heap_allocate(heap,sizes[i]+1,16,&bad));owners[i]=bad;
  C(!gh_default_room_work_valid(heap,owners));owners[i]=original;C(!gh_heap_release(heap,bad));
  owners[i].pointer=NULL;C(!gh_default_room_work_valid(heap,owners));owners[i]=original;
 }
 gh_r207_allocation save=owners[3];owners[3]=owners[1];C(!gh_default_room_work_valid(heap,owners));owners[3]=save;
 C(gh_default_room_work_valid(heap,owners)&&gh_heap_used(heap)==used);
 for(unsigned i=0;i<GH_DEFAULT_ROOM_WORK_COUNT;i++){
  C(((uint8_t*)owners[i].pointer)[0]==0x5a);
  C(!gh_heap_release(heap,owners[i]));C(!gh_default_room_work_valid(heap,owners));
  owners[i]=(gh_r207_allocation){0};C(gh_default_room_work_valid(heap,owners));
 }
 C(!gh_heap_used(heap)&&!gh_heap_destroy(heap)&&!gh_heap_destroy(foreign));
}
int main(int argc,char **argv){
 check_default_room_work();
 C(argc==3);gh_startup_host *h=calloc(1,sizeof(*h));C(h&&!gh_heap_create(64*1024*1024,&h->heap));gh_startup_arena_diagnostic d;
 pass(h,0x754210);pass(h,0x754230);
 gh_r207_allocation unknown;C(!gh_heap_allocate(h->heap,37,16,&unknown));
 C(gh_startup_external_arena_guard(h,0x754210,&d)==GH_RESET_UNSUPPORTED&&d.frontier==0x30ed5c&&d.allocation.pointer==unknown.pointer&&d.bytes==37&&!d.original_arena);
 C(gh_heap_used(h->heap)==37&&!gh_heap_release(h->heap,unknown));
 C(!gh_heap_allocate(h->heap,0x138,16,&unknown));
 C(gh_startup_external_arena_guard(h,0x754210,&d)==GH_RESET_UNSUPPORTED&&d.bytes==0x138&&d.allocation.pointer==unknown.pointer);
 C(!gh_heap_release(h->heap,unknown)); /* Equal size never establishes R103 identity. */
 /* R102's default heap slot is identified by its real allocation. */
 C(!gh_heap_allocate(h->heap, 8, 16, &unknown));
 C(gh_startup_external_arena_guard(h, 0x754210, &d) == GH_RESET_UNSUPPORTED && d.bytes == 8 &&
   d.allocation.pointer == unknown.pointer && d.frontier == 0x30ed5c);
 C(!gh_heap_release(h->heap, unknown));
 gh_r207_allocation a,b,foreign;C(!gh_heap_allocate(h->heap,11,16,&a)&&!gh_heap_allocate(h->heap,13,16,&b));size_t bytes;gh_r207_allocation unmatched;
 gh_r207_allocation expected[]={a,b};C(!gh_heap_verify_membership(h->heap,expected,2,&unmatched,&bytes)&&!bytes);
 expected[1]=a;C(gh_heap_verify_membership(h->heap,expected,2,&unmatched,&bytes)==GH_MEM_OWNER);expected[1]=b;
 foreign=b;foreign.owner=NULL;C(gh_heap_allocation_bytes(h->heap,foreign,&bytes)==GH_MEM_OWNER);
 C(!gh_heap_release(h->heap,a)&&!gh_heap_release(h->heap,b));
 C(!gh_disc_open(argv[2],&h->disc));gh_dvd_jobs_init(&h->dvd,h->disc);
 /* Real startup read in754200 remains live AND may still be pending. */
 void *raw;int32_t job;C(!read_alloc(h,"etc/core_usa.bin",&raw,&job));pass(h,0x754210);pass(h,0x754230);
 for(unsigned i=0;i<8&&gh_dvd_check(&h->dvd,(uint32_t)job);i++)C(!gh_dvd_pump(&h->dvd));C(!gh_dvd_check(&h->dvd,(uint32_t)job));
 C(!gh_bundle_open(raw,h->bundles[0].bytes,&h->bundles[0].view));h->bundles[0].opened=1;
 C(!gh_id_find_language_data(&h->bundles[0].view,&h->idd)&&!gh_id_system_init_002acc70(&h->id,&h->idd));h->id_global=&h->id;
 C(!gh_id_runtime_create(&h->id,1,&h->id_runtime));int live=99;C(!gh_id_runtime_base_is_live(h->id_runtime,&h->mc.id_base,&live)&&!live);
 gh_id_pool_run run;C(!gh_id_pool_allocate_002ace48(h->id_runtime,1,777,0,&run));pass(h,0x754210);pass(h,0x754230); /* Other UI run is not globally erased. */
 int freed;C(!gh_id_pool_release_002acf30(h->id_runtime,run,777,&freed)&&freed);
 h->font.slots[3]=(gh_font_slot){.bound=1,.mst=(const uint8_t*)raw,.mst_size=4,.msa=(const uint8_t*)raw+4,.msa_size=4};pass(h,0x754210);pass(h,0x754230);
 uint8_t stale[16]={0};h->font.slots[3].msa=stale;
 C(gh_startup_external_arena_guard(h,0x754230,&d)==GH_RESET_UNSUPPORTED&&d.frontier==0x83e8&&d.allocation.pointer==stale&&h->font.slots[3].msa==stale);h->font.slots[3]=(gh_font_slot){0};
 /* Actual filesystem command is observed, never polled/completed by guard. */
 C(!gh_memory_card_open(argv[1],&h->card)&&!gh_memory_card_request_info(h->card));gh_mc_ownership before,after;
 C(!gh_memory_card_ownership(h->card,&before)&&before.pending);
 pass(h,0x754210);C(gh_startup_external_arena_guard(h,0x754230,&d)==GH_RESET_UNSUPPORTED&&d.frontier==0x3148);
 C(!gh_memory_card_ownership(h->card,&after)&&after.pending==before.pending);int done;gh_mc_result result;
 C(!gh_memory_card_poll(h->card,&done,&result)&&done);pass(h,0x754230);
 /* Explicit McPort DLL754230 remains live while checking754210. */
 h->mc.module_job=gh_dvd_read_alloc(&h->dvd,"dll/debugoptimize/mcport.rel",&h->mc.module,h->heap,0,0,0,0);C(h->mc.module_job);
 pass(h,0x754210);C(gh_startup_external_arena_guard(h,0x754230,&d)==GH_RESET_UNSUPPORTED&&d.frontier==0x2ae5e8&&d.original_arena==0x754230&&h->mc.module.pointer);
 C(gh_dvd_cancel(&h->dvd,h->mc.module_job)&&!gh_heap_release(h->heap,h->mc.module));h->mc=(gh_mc_task_state){0};
 /* Real Event module default754220 is not either target arena. */
 h->event.initialized=1;C(!gh_game_event_module_begin_00297378(&h->event_module,&h->event,&h->work,&h->dvd,h->heap));pass(h,0x754210);pass(h,0x754230);C(!gh_game_event_module_abort(&h->event_module));
 /* Constructor-only services expose a real RoomPack and RHT child arena.
  * No Main/state1/state3 or game task is run. */
 h->manager=(gh_task_manager){.records=h->records,.capacity=4,.count=4,.current_index=-1};for(unsigned i=0;i<4;i++)h->records[i].thread_id=-1;
 C(!gh_task_threads_create(&h->manager,&h->threads));h->game_assets=(gh_game_assets){.work=&h->work,.dvd=&h->dvd,.heap=h->heap,.threads=h->threads};h->game_loop.work=&h->work;h->game_loop.threads=h->threads;
 gh_game_services_bindings bindings={.assets=&h->game_assets,.loop=&h->game_loop,.init=&h->game_init,.stage=&h->game_stage,.children=&h->game_children,.save={h->save_bytes,sizeof(h->save_bytes)},.rate=&h->game_rate,.work=&h->work,.threads=h->threads,.id=&h->id,.id_global=&h->id_global,.runtime=&h->id_runtime,.font=&h->font,.menu=&h->menu,.core_bin=raw,.core_bin_size=h->bundles[0].bytes,.language=&h->bundles[0].view};
 C(!gh_game_services_create(&bindings,&h->services));gh_game_services_scene_view scene;C(!gh_game_services_get_scene_view(h->services,&scene));
 char path[20];C(!gh_game_room_path(0x101,path));load_bytes(h,path,&scene.room_pack->allocation,&scene.room_pack->allocated_bytes);
 size_t index;gh_disc_entry entry;C(!gh_disc_find(h->disc,path,&index)&&!gh_disc_entry_at(h->disc,index,&entry));scene.room_pack->file_bytes=(size_t)entry.size;scene.room_pack->loaded=1;
 gh_bundle room;C(!gh_bundle_open(scene.room_pack->allocation.pointer,scene.room_pack->file_bytes,&room)&&!gh_game_room_pools_initialize_002a5d80(scene.pools,&room,h->heap));
 gh_room_arena_allocation child;C(!gh_room_arena_allocate_002a9538(scene.pools,0x754c10,0,32,16,&child)&&child.pointer);memset(child.pointer,0x5a,32);
 size_t used=gh_heap_used(h->heap);pass(h,0x754210);pass(h,0x754230);C(gh_heap_used(h->heap)==used&&((uint8_t*)child.pointer)[0]==0x5a&&scene.room_pack->allocation.pointer&&scene.pools->arenas[2].live_allocations);
 C(!gh_room_arena_free_002a9680(scene.pools,child)&&!gh_game_room_pools_release(scene.pools)&&!gh_game_room_pack_release(scene.room_pack));
 check_warm_save_owners(h,&scene);
 check_asset_task_errors(h);
 C(!gh_game_services_destroy(h->services));h->services=NULL;C(!gh_task_threads_destroy(h->threads));h->threads=NULL;
 /* A real published CORE SES belongs to754210, never754230. No output device. */
 C(!gh_audio_registry_create(&h->audio));gh_r207_allocation ses;uint32_t ses_bytes;load_bytes(h,"se/core.ses",&ses,&ses_bytes);C(!gh_disc_find(h->disc,"se/core.ses",&index)&&!gh_disc_entry_at(h->disc,index,&entry));gh_audio_token token;
 C(!gh_audio_commit_se(h->audio,0,ses.pointer,(size_t)entry.size,&token)&&!gh_heap_release(h->heap,ses));pass(h,0x754230);
 C(gh_startup_external_arena_guard(h,0x754210,&d)==GH_RESET_UNSUPPORTED&&d.frontier==0x2cf310&&d.original_arena==0x754210&&gh_audio_token_complete(h->audio,token));C(!gh_audio_release_bank(h->audio,0));
 pass(h,0x754210);pass(h,0x754230);
 /* Read-only sound ownership on genuine prepared allocations, no endpoint. */
 C(!gh_audio_startup_load(h->audio,h->disc)&&!gh_sound_control_from_startup(&h->sound_control,h->disc,h->audio));
 C(!gh_bgm_requests_create(h->audio,&h->sound_control,h->disc,h->heap,&h->bgm));
 C(gh_bgm_event_set_prefix_002d15a8(h->bgm,0,0,0)==GH_BGM_UNSUPPORTED);
 gh_r207_allocation bgm_work,bgm_source;C(!gh_bgm_requests_heap_owner(h->bgm,0,0,&bgm_work)&&bgm_work.pointer&&!gh_bgm_requests_heap_owner(h->bgm,0,1,&bgm_source)&&bgm_source.pointer);
 C(!gh_heap_allocation_bytes(h->heap,bgm_work,&bytes)&&bytes&&!gh_heap_allocation_bytes(h->heap,bgm_source,&bytes)&&bytes);
 C(gh_startup_external_arena_guard(h,0x754210,&d)==GH_RESET_UNSUPPORTED&&d.frontier==0x2ccb10);
 C(!gh_bgm_requests_abort_pending(h->bgm));
 gh_enemy_se_bindings enemy={.control=&h->sound_control,.registry=h->audio,.disc=h->disc,.dvd=&h->dvd,.default_heap=h->heap,.room_heap=h->heap};
 C(!gh_enemy_se_banks_from_startup(&enemy,&h->enemy_banks));
 C(!gh_audio_release_bank(h->audio,0)&&!gh_audio_release_bank(h->audio,3)&&!gh_audio_bgm0_reset_data(h->audio));
 int32_t slot;h->work.room=0x504;C(!gh_enemy_se_request_002cb278(h->enemy_banks,&h->work,0x20a,&slot)&&slot==1);
 gh_r207_allocation image;uint32_t source_arena;C(!gh_enemy_se_heap_owner(h->enemy_banks,slot,0,&image,&source_arena)&&image.pointer&&source_arena==0x754220);
 pass(h,0x754210);pass(h,0x754230); /* mapped other arena and actual pending DVD stay alive */
 /* A present foreign registry generation must not inherit a pending slot's
  *754220 provenance. The token/ready owner must prove the publication. */
 gh_enemy_se_slot_view pending_slot;C(!gh_enemy_se_slot_at(h->enemy_banks,slot,&pending_slot));
 for(unsigned i=0;i<8&&gh_dvd_check(&h->dvd,pending_slot.job);i++)C(!gh_dvd_pump(&h->dvd));
 const uint8_t *source_image;C(!gh_enemy_se_source_view(h->enemy_banks,slot,&source_image,&bytes));
 gh_audio_token foreign_token;C(!gh_audio_commit_se(h->audio,(int16_t)slot,source_image,bytes,&foreign_token));
 C(gh_startup_external_arena_guard(h,0x754210,&d)==GH_RESET_UNSUPPORTED&&!d.original_arena&&d.frontier==0x2cf310);
 C(!gh_audio_release_bank(h->audio,(int16_t)slot));
 C(!gh_enemy_se_release_002cf310(h->enemy_banks,slot));h->work.room=0x100;
 C(!gh_enemy_se_request_002cb278(h->enemy_banks,&h->work,0x20a,&slot)&&slot==1);
 C(gh_startup_external_arena_guard(h,0x754210,&d)==GH_RESET_UNSUPPORTED&&d.frontier==0x2cf310&&d.original_arena==0x754210);
 pass(h,0x754230); /* same source in754210 does not poison754230 */
 C(!gh_enemy_se_release_002cf310(h->enemy_banks,slot)&&!gh_enemy_se_banks_destroy(h->enemy_banks));h->enemy_banks=NULL;
 gh_bgm_requests_destroy(h->bgm);h->bgm=NULL;pass(h,0x754210);pass(h,0x754230);
 C(!gh_memory_card_end(h->card));gh_memory_card_close(h->card);gh_audio_registry_destroy(h->audio);C(!gh_id_runtime_destroy(h->id_runtime));
 C(!gh_heap_release(h->heap,h->bundles[0].allocation)&&!gh_heap_used(h->heap)&&!gh_heap_destroy(h->heap));gh_disc_close(h->disc);free(h);
 puts("PASS exact two-arena guard: common/DVD/Event754220/real RoomPack+live child arena/other UI survive; MC754230 and CORE754210 scoped; pending card, stale font and unknown heap block; no gameplay/audio/reset mutation");return 0;
}
