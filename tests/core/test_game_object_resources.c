#include "game_objects.h"
#include "game_enemy_model.h"
#include "../assets/tm3.h"
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
typedef struct {gh_game_objects *manager;gh_object_resource_bindings bindings;gh_object_resource_load op;gh_object_view view;gh_object_status status;uint32_t frontier;int done;int reference;} task;
static void load(void*p,int32_t kind){task*t=p;t->status=gh_game_objects_load_wait_001fe8a0(&t->op,t->manager,(uint32_t)kind,&t->bindings,t->reference,&t->view,&t->frontier);t->done=1;}
static uint32_t word(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}

/* Only public holder/DVD/fiber/heap APIs; no fabricated owned source records. */
typedef struct {
    const uint8_t *source[34];
    size_t size[34];
    unsigned held[34], calls[34], fail_once[34], count, sound_calls;
} source_borrows;

static gh_object_status source_borrowed(void *context, const void *source,
    size_t size, int *borrowed)
{
    source_borrows *b = context;
    for (unsigned n = b->count; n; --n) {
        unsigned i = n - 1;
        if (b->source[i] != source) continue;
        C(b->size[i] == size);
        b->calls[i]++;
        if (b->fail_once[i]) {
            b->fail_once[i]--;
            return GH_OBJECT_UNSUPPORTED;
        }
        *borrowed = b->held[i] != 0;
        return GH_OBJECT_OK;
    }
    C(0); /* Every probe must refer to an actually loaded source allocation. */
    return GH_OBJECT_ARGUMENT;
}

static gh_object_status release_empty_sound(void *context, int32_t slot,
    uint32_t *frontier)
{
    source_borrows *b = context;
    C(slot == -1);
    b->sound_calls++;
    *frontier = 0;
    return GH_OBJECT_OK;
}

static task load_owned_source(gh_game_objects *objects,
    gh_object_resource_bindings bindings, gh_task_manager *manager,
    source_borrows *borrows)
{
    task t = {.manager = objects, .bindings = bindings, .reference = 1};
    int32_t slot;
    C(!gh_task_threads_start(bindings.threads, 2, load, &t, 0x300, &slot));
    for (unsigned visit = 0; !t.done && visit < 32; ++visit)
        C(!gh_tasks_run_matching_002d52a0(manager).status && !gh_dvd_pump(bindings.dvd));
    C(t.done && t.status == GH_OBJECT_OK && !t.frontier &&
        t.view.state == 3 && t.view.use_count == 1 && borrows->count < 34);
    unsigned i = borrows->count++;
    borrows->source[i] = t.view.bytes;
    borrows->size[i] = t.view.size;
    borrows->held[i] = 1;
    return t;
}

static gh_object_status release_owned_source(gh_game_objects *objects,
    const task *t, source_borrows *borrows, uint32_t *frontier)
{
    C(!gh_game_objects_release_event_001fed78(objects, 0x300, t->view.bytes,
        release_empty_sound, borrows, frontier));
    C(!gh_game_objects_update_001fe748(objects, frontier)); /* 5 -> 6 */
    C(!gh_game_objects_update_001fe748(objects, frontier)); /* 6 -> 7 */
    return gh_game_objects_update_001fe748(objects, frontier); /* real source retirement */
}

static const gh_stage_material *warm_owned_texture(const task *t,gh_stage_textures *cache)
{
 gh_bundle_entry texture;const gh_stage_material *material=NULL;
 C(!gh_enemy_bundle_find(t->view.bytes,t->view.file_extent,"TM3",0,&texture)&&
  !gh_stage_tm3_resolve(cache,texture.bytes,texture.size,0,1,&material)&&material&&material->rgba_gs);
 return material;
}
/* Exercise real DVD allocations and final native heap ownership, while a
 * material/pixels view is still queued. Source identity is revoked on free;
 * decoded pixels survive until the explicit next-frame queue-reset boundary. */
static void verify_owned_texture_retirement(gh_disc *disc,gh_task_manager *manager,gh_task_threads *threads)
{
 gh_heap *heap=NULL;C(!gh_heap_create(1024*1024,&heap));gh_stage_textures *cache=NULL,*other=NULL;
 C(!gh_stage_textures_create(&cache)&&!gh_stage_textures_create(&other));
 gh_stage_slots slots={0};gh_game_objects *objects=NULL;gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);
 C(!gh_game_objects_create(&slots,0,&objects)&&!gh_stage_slots_reset(&slots,heap));
 C(gh_game_objects_bind_texture_cache(NULL,cache)==GH_OBJECT_ARGUMENT&&gh_game_objects_bind_texture_cache(objects,NULL)==GH_OBJECT_ARGUMENT);
 C(!gh_game_objects_bind_texture_cache(objects,cache)&&!gh_game_objects_bind_texture_cache(objects,cache)&&gh_game_objects_bind_texture_cache(objects,other)==GH_OBJECT_BUSY);
 gh_stage_textures_destroy(other);source_borrows borrows={0};gh_game_objects_bind_source_borrower(objects,source_borrowed,&borrows);
 const gh_object_resource_bindings bindings={.dvd=&dvd,.heap=heap,.threads=threads};uint32_t frontier=0;
 task first=load_owned_source(objects,bindings,manager,&borrows);const gh_stage_material *old=warm_owned_texture(&first,cache);
 const uint64_t old_id=old->cache_id;const size_t rgba_bytes=old->rgba_bytes;uint8_t *expected=malloc(rgba_bytes);C(expected);memcpy(expected,old->rgba_gs,rgba_bytes);
 borrows.held[0]=0;C(!release_owned_source(objects,&first,&borrows,&frontier)&&!gh_heap_used(heap));
 C(old->cache_id==old_id&&old->rgba_bytes==rgba_bytes&&!memcmp(old->rgba_gs,expected,rgba_bytes));
 task second=load_owned_source(objects,bindings,manager,&borrows);const gh_stage_material *live=warm_owned_texture(&second,cache);
 C(live!=old&&live->cache_id>old_id&&second.view.source.generation>first.view.source.generation);
 C(!memcmp(old->rgba_gs,expected,rgba_bytes)&&!memcmp(live->rgba_gs,expected,rgba_bytes));
 C(gh_stage_texture_collect_retired(cache)==1&&gh_stage_texture_collect_retired(cache)==0);
 C(!release_owned_source(objects,&second,&borrows,&frontier)&&gh_heap_used(heap)>0);
 C(warm_owned_texture(&second,cache)==live&&gh_stage_texture_collect_retired(cache)==0);
 borrows.held[1]=0;C(!gh_game_objects_update_001fe748(objects,&frontier)&&!gh_heap_used(heap));
 C(live->rgba_bytes==rgba_bytes&&!memcmp(live->rgba_gs,expected,rgba_bytes));
 C(gh_stage_texture_collect_retired(cache)==1&&gh_stage_texture_collect_retired(cache)==0);
 task aborted=load_owned_source(objects,bindings,manager,&borrows);const gh_stage_material *last=warm_owned_texture(&aborted,cache);borrows.held[2]=0;
 C(last->cache_id>old_id);gh_game_objects_destroy(objects);objects=NULL;C(!gh_heap_used(heap));
 C(last->rgba_bytes==rgba_bytes&&!memcmp(last->rgba_gs,expected,rgba_bytes));
 C(gh_stage_texture_collect_retired(cache)==1&&gh_stage_texture_collect_retired(cache)==0);
 gh_stage_textures_destroy(cache);free(expected);C(!gh_heap_destroy(heap));
 puts("PASS owned-source immediate/deferred/abort frees revoke texture identity, queued decoded pixels survive until explicit reset; monotonic reload and lease preservation");
}
static void verify_deferred_sources(gh_disc *disc, gh_task_manager *manager,
    gh_task_threads *threads)
{
    gh_stage_slots slots = {0};
    gh_game_objects *objects;
    gh_heap *heap;
    gh_dvd_jobs dvd;
    source_borrows borrows = {0};
    size_t index;
    gh_disc_entry file;
    C(!gh_disc_find(disc, "om/om00.dat", &index) && !gh_disc_entry_at(disc, index, &file));
    size_t bytes = ((size_t)file.size + 2047) & ~(size_t)2047;
    C(bytes && bytes < SIZE_MAX / 35 && !gh_heap_create(bytes * 35, &heap));
    gh_dvd_jobs_init(&dvd, disc);
    gh_object_resource_bindings bindings = {.dvd = &dvd, .heap = heap, .threads = threads};
    C(!gh_game_objects_create(&slots, 0, &objects) && !gh_stage_slots_reset(&slots, heap));
    gh_game_objects_bind_source_borrower(objects, source_borrowed, &borrows);
    uint32_t frontier;
    task old = load_owned_source(objects, bindings, manager, &borrows);
    uint8_t proof[128];
    C(bytes >= sizeof(proof));
    memcpy(proof, old.view.bytes, sizeof(proof));
    C(!release_owned_source(objects, &old, &borrows, &frontier));
    gh_object_view view;
    int unloaded;
    C(!gh_game_objects_is_unloaded_001fefd0(objects, 0x300, &unloaded) && unloaded);
    C(gh_game_objects_find(objects, 0x300, &view) == GH_OBJECT_MISSING);
    C(gh_heap_used(heap) == bytes && !memcmp(proof, old.view.bytes, sizeof(proof)));
    C(!gh_game_objects_update_001fe748(objects, &frontier) && gh_heap_used(heap) == bytes);

    task current = load_owned_source(objects, bindings, manager, &borrows);
    C(current.op.index == old.op.index && current.view.bytes != old.view.bytes);
    C(gh_heap_used(heap) == bytes * 2);
    borrows.held[0] = 0;
    C(!gh_game_objects_update_001fe748(objects, &frontier));
    size_t allocation_bytes;
    C(gh_heap_allocation_bytes(heap, (gh_r207_allocation){(void *)old.view.bytes, heap},
        &allocation_bytes) == GH_MEM_OWNER);
    C(!gh_heap_allocation_bytes(heap, (gh_r207_allocation){(void *)current.view.bytes, heap},
        &allocation_bytes) && allocation_bytes == bytes);
    C(!gh_game_objects_find(objects, 0x300, &view) && view.bytes == current.view.bytes &&
        view.use_count == 1 && gh_heap_used(heap) == bytes &&
        !memcmp(proof, current.view.bytes, sizeof(proof)));
    unsigned old_probes = borrows.calls[0];
    for (unsigned i = 0; i < 3; ++i)
        C(!gh_game_objects_update_001fe748(objects, &frontier));
    C(borrows.calls[0] == old_probes && gh_heap_used(heap) == bytes);
    C(!release_owned_source(objects, &current, &borrows, &frontier));
    C(gh_heap_used(heap) == bytes);
    task newest = load_owned_source(objects, bindings, manager, &borrows);
    C(newest.op.index == old.op.index && newest.view.bytes != current.view.bytes);
    /* No FX borrows this new generation yet. An expired old lease must not
     * free its source, even if the native allocator reused the old address. */
    borrows.held[2] = 0;
    for (unsigned i = 0; i < 3; ++i)
        C(!gh_game_objects_update_001fe748(objects, &frontier));
    C(!gh_heap_allocation_bytes(heap, (gh_r207_allocation){(void *)newest.view.bytes, heap},
        &allocation_bytes) && allocation_bytes == bytes);
    C(gh_heap_used(heap) == bytes * 2 && borrows.calls[0] == old_probes &&
        !gh_game_objects_find(objects, 0x300, &view) && view.bytes == newest.view.bytes &&
        !memcmp(proof, newest.view.bytes, sizeof(proof)));
    printf("OBSERVE deferred source generation3 reused-old-address=%d\n",
        newest.view.bytes == old.view.bytes);
    C(!release_owned_source(objects, &newest, &borrows, &frontier) && gh_heap_used(heap) == bytes);
    borrows.held[1] = 0;
    C(!gh_game_objects_update_001fe748(objects, &frontier) && !gh_heap_used(heap));
    C(borrows.sound_calls == 30);
    gh_game_objects_destroy(objects);

    /* The 33rd real owned source reaches the 32-entry defer capacity normally. */
    borrows = (source_borrows){0};
    slots = (gh_stage_slots){0};
    C(!gh_game_objects_create(&slots, 0, &objects) && !gh_stage_slots_reset(&slots, heap));
    gh_game_objects_bind_source_borrower(objects, source_borrowed, &borrows);
    task last = {0};
    for (unsigned i = 0; i < 33; ++i) {
        last = load_owned_source(objects, bindings, manager, &borrows);
        gh_object_status status = release_owned_source(objects, &last, &borrows, &frontier);
        C(status == (i < 32 ? GH_OBJECT_OK : GH_OBJECT_CAPACITY));
        C(gh_heap_used(heap) == bytes * (i + 1));
    }
    C(frontier == 0x2a9680 && borrows.sound_calls == 320);
    C(!gh_game_objects_find(objects, 0x300, &view) && view.bytes == last.view.bytes && view.state == 7);
    C(gh_game_objects_update_001fe748(objects, &frontier) == GH_OBJECT_CAPACITY &&
        gh_heap_used(heap) == bytes * 33 && borrows.sound_calls == 320);
    /* Only the oldest source ends its FX borrow; generation33 stays live.
     * A failed collector probe must preserve the pending original release. */
    borrows.held[0] = 0;
    borrows.fail_once[0] = 1;
    C(gh_game_objects_update_001fe748(objects, &frontier) == GH_OBJECT_UNSUPPORTED &&
        frontier == 0x2a9680 && gh_heap_used(heap) == bytes * 33 &&
        borrows.sound_calls == 320);
    C(!gh_game_objects_find(objects, 0x300, &view) && view.bytes == last.view.bytes && view.state == 7);
    C(!gh_game_objects_update_001fe748(objects, &frontier) && !frontier);
    C(borrows.held[32] && gh_heap_used(heap) == bytes * 32 && borrows.sound_calls == 330);
    C(gh_game_objects_find(objects, 0x300, &view) == GH_OBJECT_MISSING);
    C(gh_heap_allocation_bytes(heap, (gh_r207_allocation){(void *)borrows.source[0], heap},
        &allocation_bytes) == GH_MEM_OWNER);
    for (unsigned i = 1; i < borrows.count; ++i) {
        C(!gh_heap_allocation_bytes(heap, (gh_r207_allocation){(void *)borrows.source[i], heap},
            &allocation_bytes) && allocation_bytes == bytes);
        C(!memcmp(proof, borrows.source[i], sizeof(proof)));
    }
    C(!gh_game_objects_update_001fe748(objects, &frontier) &&
        gh_heap_used(heap) == bytes * 32 && borrows.sound_calls == 330);
    puts("PASS full deferred32 collects only unborrowed oldest; live generation33 and failed-probe retry preserved");
    for (unsigned i = 0; i < borrows.count; ++i) borrows.held[i] = 0;
    C(!gh_game_objects_update_001fe748(objects, &frontier) && !gh_heap_used(heap));
    C(borrows.sound_calls == 330);
    gh_game_objects_destroy(objects);
    C(!gh_heap_destroy(heap));
    puts("PASS actual public-API EST source lease, source/slot generation isolation, deferred recycle and 32-capacity no-free retry");
}

/* Resources carry manager A's backend, but original Sleep must suspend
 *the task executing on manager B. Exercise both genuine DVD and SE waits. */
typedef struct {gh_task_threads *executing;int ready;unsigned calls;} cross_wait_sound;
static gh_object_status cross_wait_check(void *context,int32_t slot,int *ready,uint32_t *frontier)
{
 cross_wait_sound *sound=context;C(slot==0&&gh_task_threads_current()==sound->executing);
 ++sound->calls;*ready=sound->ready;*frontier=0;return GH_OBJECT_OK;
}
static void verify_cross_manager_wait(gh_disc *disc,gh_task_manager *outer,gh_task_threads *threads_a)
{
 gh_task_record32 records_b[4]={0};
 gh_task_manager manager_b={.records=records_b,.capacity=4,.count=4,.current_index=-1};
 gh_task_threads *threads_b=NULL;C(!gh_task_threads_create(&manager_b,&threads_b));
 const size_t snapshot_bytes=outer->capacity*sizeof(*outer->records);
 void *snapshot=malloc(snapshot_bytes);C(snapshot);memcpy(snapshot,outer->records,snapshot_bytes);
 gh_heap *heap=NULL;gh_stage_slots slots={0};gh_game_objects *objects=NULL;gh_dvd_jobs dvd;
 C(!gh_heap_create(4*1024*1024,&heap));gh_dvd_jobs_init(&dvd,disc);
 C(!gh_game_objects_create(&slots,0,&objects)&&!gh_stage_slots_reset(&slots,heap));
 uint32_t zero=0;memcpy(slots.records+0x24,&zero,4);
 cross_wait_sound sound={.executing=threads_b};
 task t={.manager=objects,.bindings={.dvd=&dvd,.heap=heap,.threads=threads_a,
  .sound_check=cross_wait_check,.sound_context=&sound},.reference=1};
 int32_t slot=-1;C(!gh_task_threads_start(threads_b,2,load,&t,0x300,&slot)&&slot==2);
 C(!gh_tasks_run_matching_002d52a0(&manager_b).status);
 C(!t.done&&t.op.stage==1&&records_b[slot].running==1&&dvd.id_counter&&
  !memcmp(snapshot,outer->records,snapshot_bytes));
 /* No DVD completion: another B visit must yield again, never fake ready. */
 C(!gh_tasks_run_matching_002d52a0(&manager_b).status&&!t.done&&t.op.stage==1);
 while(gh_dvd_check(&dvd,dvd.id_counter))C(!gh_dvd_pump(&dvd));
 C(!gh_tasks_run_matching_002d52a0(&manager_b).status);
 C(!t.done&&t.op.stage==2&&sound.calls&&records_b[slot].running==1);
 const unsigned checks=sound.calls;
 C(!gh_tasks_run_matching_002d52a0(&manager_b).status&&!t.done&&sound.calls>checks);
 sound.ready=1;C(!gh_tasks_run_matching_002d52a0(&manager_b).status);
 C(t.done&&!t.status&&!t.frontier&&t.op.stage==4&&t.view.state==3&&t.view.use_count==1&&
  !records_b[slot].running&&!memcmp(snapshot,outer->records,snapshot_bytes));
 gh_game_objects_destroy(objects);C(!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 free(snapshot);C(!gh_task_threads_destroy(threads_b));
 puts("PASS resource bindings A execute on B: real DVD and SE waits yield/resume B, preserve A records");
}
int main(int argc,char**argv){C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));gh_heap*heap;C(!gh_heap_create(8*1024*1024,&heap));gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,d);gh_task_record32 records[4]={0};gh_task_manager manager={.records=records,.capacity=4,.count=4,.current_index=-1};gh_task_threads*threads;C(!gh_task_threads_create(&manager,&threads));
 gh_stage_slots slots={0};gh_game_objects*objects;C(!gh_game_objects_create(&slots,0,&objects)&&!gh_stage_slots_reset(&slots,heap));
 task t={.manager=objects,.bindings={.dvd=&dvd,.heap=heap,.threads=threads},.reference=1};int32_t slot;C(!gh_task_threads_start(threads,2,load,&t,0x300,&slot));
 C(!gh_tasks_run_matching_002d52a0(&manager).status);
 gh_object_view pending;C(!gh_game_objects_find(objects,0x300,&pending)&&pending.state==1&&(pending.flags&1)&&!t.done&&pending.file_extent_known&&pending.file_extent<=pending.size);
 uint32_t job=dvd.id_counter;const uint8_t*first=pending.bytes;size_t used=gh_heap_used(heap);unsigned visits=0;
 while(!t.done&&visits++<12){C(!gh_tasks_run_matching_002d52a0(&manager).status&&!gh_dvd_pump(&dvd));}
 C(t.done&&t.status==GH_OBJECT_OK&&!t.frontier&&t.op.stage==4&&t.view.bytes==first&&t.view.state==3&&t.view.use_count==1&&!(t.view.flags&1)&&gh_heap_used(heap)==used);
 size_t index;gh_disc_entry entry;C(!gh_disc_find(d,"om/om00.dat",&index)&&!gh_disc_entry_at(d,index,&entry)&&t.view.file_extent==entry.size&&t.view.size==((entry.size+2047)&~UINT64_C(2047)));
 uint8_t*expected=malloc(t.view.size);C(expected&&!gh_disc_read_blocks(d,index,0,expected,t.view.size/2048)&&!memcmp(expected,t.view.bytes,t.view.size));free(expected);
 // Resuming completedoperation neverreacquires; neworiginalcall does.
 C(!gh_game_objects_load_wait_001fe8a0(&t.op,objects,0x300,&t.bindings,1,&t.view,&t.frontier)&&t.view.use_count==1&&dvd.id_counter==job);
 gh_object_resource_load existing={0};gh_object_resource_bindings noio={0};gh_object_view same;
 C(!gh_game_objects_load_wait_001fe8a0(&existing,objects,0x300,&noio,0,&same,&t.frontier)&&same.bytes==first&&same.use_count==2&&dvd.id_counter==job&&gh_heap_used(heap)==used);
 C(gh_game_objects_set_file_extent(objects,0x300,first+1,1)==GH_OBJECT_BOUNDS&&gh_game_objects_set_file_extent(objects,0x300,first,t.view.size+1)==GH_OBJECT_BOUNDS);
 C(gh_game_objects_reset_records_001ff028(objects,&t.frontier)==GH_OBJECT_BUSY&&t.frontier==0x2a9680);
 // A realnonempty soundslot isNOT silentlyready. The lateunsupportedreturn
 // retains actualloadedbuffer/recordstate1 andoperation2 forrealcontinuation.
 task blocked={.manager=objects,.bindings=t.bindings,.reference=0};uint8_t*free_record=slots.records+0x5c;C(!word(free_record));uint32_t sound=0;memcpy(free_record+0x24,&sound,4);
 C(!gh_task_threads_start(threads,2,load,&blocked,0x303,&slot));visits=0;while(!blocked.done&&visits++<12){C(!gh_tasks_run_matching_002d52a0(&manager).status&&!gh_dvd_pump(&dvd));}
 C(blocked.done&&blocked.status==GH_OBJECT_UNSUPPORTED&&blocked.frontier==0x2cb778&&blocked.op.stage==2&&word(free_record)==1);
 uint32_t empty=UINT32_MAX;memcpy(free_record+0x24,&empty,4);blocked.done=0;
 C(!gh_task_threads_start(threads,2,load,&blocked,0x303,&slot));while(!blocked.done)C(!gh_tasks_run_matching_002d52a0(&manager).status);
 C(blocked.status==GH_OBJECT_OK&&blocked.view.state==2&&blocked.view.use_count==-100);
 // Nativeabort: canceltheactualtask beforemanager destroysownedpendingjob.
 gh_game_objects_destroy(objects);C(!gh_heap_used(heap));slots=(gh_stage_slots){0};C(!gh_game_objects_create(&slots,0,&objects)&&!gh_stage_slots_reset(&slots,heap));
 task abort={.manager=objects,.bindings=t.bindings,.reference=1};C(!gh_task_threads_start(threads,2,load,&abort,0x304,&slot));C(!gh_tasks_run_matching_002d52a0(&manager).status&&!abort.done&&gh_heap_used(heap)>0);
 C(!gh_task_threads_cancel(threads,2));uint32_t pending_job=dvd.id_counter;gh_game_objects_destroy(objects);objects=NULL;C(!gh_dvd_check(&dvd,pending_job)&&!gh_heap_used(heap));
 verify_owned_texture_retirement(d,&manager,threads);
 verify_deferred_sources(d,&manager,threads);
 verify_cross_manager_wait(d,&manager,threads);
 C(!gh_task_threads_destroy(threads));C(!gh_heap_used(heap)&&!gh_heap_destroy(heap));gh_disc_close(d);
 printf("PASS actual1FE8A0 om00/om03 DVD+fiber resources, fullsectorbytes/fileextent-capacity/state/ref/pinnedreuse/noIOshortcut/unknownsoundfrontier/ownedcleanup in%u visits; notmodelready\n",visits);return 0;
}
