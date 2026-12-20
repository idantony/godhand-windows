#include "r003_event.h"
#include "game_player_abort.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(e) do{if(!(e)){fprintf(stderr,"line %d: %s\n",__LINE__,#e);return 1;}} while(0)

typedef struct {gh_room_module module;gh_room_pack pack;uint16_t room;int done,error;} load_state;

static void load(void *context,int32_t argument)
{
    (void)argument;
    load_state *s=context;
    s->error=gh_game_room_pack_load_0031cc48(&s->pack,s->room);
    if(!s->error)s->error=gh_room_module_load_002be708(&s->module,s->room);
    s->done=1;
}

typedef struct {gh_game_player_abort state;gh_player_abort_bindings bindings;} abort_state;

static gh_soft_event_status abort_player(void *context,uint32_t *frontier)
{
    abort_state *s=context;
    const gh_player_abort_status status=gh_game_player_abort_00126770(&s->state,&s->bindings);
    *frontier=s->state.frontier;
    return status?GH_SOFT_EVENT_CALLEE:GH_SOFT_EVENT_OK;
}

typedef struct {
    gh_game_door door;
    gh_game_door_bindings bindings;
    unsigned end_calls,jump_calls,door_calls;
    uint8_t door_ready;
} flow_state;

static gh_game_event_status end_soft(void *context,uint32_t *frontier)
{
    flow_state *flow=context;
    ++flow->end_calls;
    *frontier=flow->end_calls==1?0x2c3c10:0;
    return *frontier?GH_EVENT_UNSUPPORTED:GH_EVENT_OK;
}

static gh_door_status door_leaf(void *context,uint32_t address,uint32_t *frontier)
{
    flow_state *flow=context;
    ++flow->door_calls;
    *frontier=address;
    if(!flow->door_ready)return GH_DOOR_UNSUPPORTED;
    if(address!=0x12ac60&&address!=0x12b9f0)return GH_DOOR_ARGUMENT;
    *frontier=0;
    return GH_DOOR_OK;
}

static gh_door_status begin_jump(void *context,uint16_t room,const float position[3],float yaw,
    uint8_t kind,uint32_t flags,uint8_t force,uint32_t *frontier)
{
    flow_state *flow=context;
    ++flow->jump_calls;
    const gh_door_status status=gh_game_door_request_001ffeb8(&flow->door,&flow->bindings,
        room,position,yaw,kind,flags,force);
    *frontier=flow->door.frontier;
    return status;
}

int main(int argc,char **argv)
{
    static const struct {uint16_t room;uint32_t move;size_t dat,rel;int32_t event;} cases[]={
      {3,0x228,1031104,5005,2},{2,0x208,1033760,3201,2},{0x110,0x208,778656,3249,3},
      {4,0x208,848928,3201,0x16},{8,0x208,2802272,3201,0x20}};
    for(unsigned ci=0;ci<sizeof(cases)/sizeof(cases[0]);++ci){
    const uint16_t room=cases[ci].room;
    gh_r003_status (*initialize)(gh_r003_event *,const gh_r003_bindings *)=
      room==3?gh_r003_event_init_000001a0:gh_r002_interlude_room(room)?gh_r002_event_init_000001a0:gh_r110_event_init_000001a0;
    gh_disc *disc;
    gh_heap *heap;
    CHECK(argc==2&&!gh_disc_open(argv[1],&disc)&&!gh_heap_create(16*1024*1024,&heap));
    size_t index;
    gh_disc_entry entry;
    char event_path[32];(void)snprintf(event_path,sizeof(event_path),"event/ev%02x.dat",cases[ci].event);
    CHECK(!gh_disc_find(disc,event_path,&index)&&!gh_disc_entry_at(disc,index,&entry)&&entry.size);
    printf("R%03x reserve %s %llu bytes\n",room,event_path,(unsigned long long)entry.size);
    gh_dvd_jobs dvd;
    gh_dvd_jobs_init(&dvd,disc);
    gh_task_record32 records[16]={0};
    gh_task_manager manager={.records=records,.capacity=16,.count=16,.current_index=-1};
    gh_task_threads *threads;
    CHECK(!gh_task_threads_create(&manager,&threads));
    load_state loader={.room=room,.module={.input={.dvd=&dvd,.heap=heap,.threads=threads}},
        .pack={.dvd=&dvd,.heap=heap,.threads=threads}};
    int32_t slot;
    CHECK(!gh_task_threads_start(threads,-1,load,&loader,0,&slot)&&slot==2);
    for(unsigned i=0;i<20&&!loader.done;++i)
        CHECK(!gh_tasks_run_matching_002d52a0(&manager).status&&!gh_dvd_pump(&dvd));
    CHECK(loader.done&&!loader.error&&loader.module.bound&&loader.module.input.file_bytes==cases[ci].rel&&
        loader.module.init_offset==0x1a0&&loader.module.move_offset==cases[ci].move&&!loader.module.end_offset&&
        loader.pack.file_bytes==cases[ci].dat&&loader.module.hook4.kind==GH_SCENE_HOOK_ABSENT&&
        loader.module.hook8.kind==GH_SCENE_HOOK_UNRESOLVED&&loader.module.hook12.kind==GH_SCENE_HOOK_UNRESOLVED);
    gh_bundle bundle;
    CHECK(!gh_game_room_pack_bundle(&loader.pack,&bundle));

    const size_t elf_size=(size_t)gh_disc_boot_elf_size(disc);
    void *elf=malloc(elf_size);
    gh_game_event event;
    gh_game_event_config config={0};
    gh_display_state display={0};
    gh_screen_fade fade={0};
    CHECK(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_size)&&!gh_game_event_from_elf(&event,elf,elf_size)&&
        !gh_game_event_config_from_elf(&config,elf,elf_size)&&!gh_display_state_from_elf(&display,elf,elf_size)&&
        !gh_display_static_initialize_002a48a8(&display,1,0xffff));
    gh_boot_work work={.room=room,.flags=0x800};
    uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};
    gh_game_title_player player={.ready=1};
    CHECK(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player.view));
    gh_sound_control sound={.initialized=1};
    abort_state abort={.bindings={.player=&player,.sound=&sound}};
    uint8_t scenario_bytes[0x114]={0};
    gh_scene_scenario_view scenario={scenario_bytes,sizeof(scenario_bytes),&manager};
    flow_state flow={.bindings={.work=&work,.scenario=scenario,.player=&player,.external=door_leaf}};
    flow.bindings.context=&flow;
    CHECK(!gh_game_door_from_elf(&flow.door,elf,elf_size));
    gh_event_reserve_work reserve={0};
    gh_r003_bindings bindings={.module=&loader.module,.heap=heap,.disc=disc,.scenario=scenario,.threads=threads,
        .reserve=&reserve,.soft={.scenario=scenario,.work=&work,.player_abort_00126770=abort_player,.context=&abort},
        .play={.event=&event,.config=&config,.work=&work,.player=&player.view,.fade=&fade,
            .display=&display,.elf=elf,.elf_bytes=elf_size},
        .end_soft=end_soft,.begin_jump=begin_jump,.context=&flow};

    /* Both reservation bits are required; no task means no R110 flag write. */
    for(uint32_t flags=0;flags<3;++flags){
      reserve.flags=flags;gh_r003_event no_reserve={0};
      CHECK(!initialize(&no_reserve,&bindings)&&no_reserve.slot==-1&&work.flags==0x800&&
        !gh_r003_event_release(&no_reserve));
    }
    gh_r003_event invalid={0};gh_r003_bindings bad=bindings;
    gh_room_module wrong=loader.module;wrong.bound=0;bad.module=&wrong;
    CHECK(initialize(&invalid,&bad)==GH_R003_ARGUMENT&&!invalid.work.pointer);
    wrong=loader.module;wrong.move_offset^=4;
    CHECK(initialize(&invalid,&bad)==GH_R003_ARGUMENT&&!invalid.work.pointer);
    if(room!=0x110)CHECK(gh_r110_event_init_000001a0(&invalid,&bindings)==GH_R003_ARGUMENT&&!invalid.work.pointer);
    reserve=(gh_event_reserve_work){.flags=0xb,.mode=cases[ci].event,.destination_room=0x105};
    const uint32_t position[]={0xc0875c29,0xc03c28f6,0x429a6666},yaw=0xc010a3d7;
    memcpy(reserve.position,position,sizeof(position));
    memcpy(&reserve.yaw,&yaw,sizeof(yaw));
    memcpy((uint8_t *)&work+0x5e4,&(uint32_t){0x10},4);
    gh_r003_event task={0};
    CHECK(!initialize(&task,&bindings)&&task.slot==2&&!event.fields.flags&&!(work.flags&0x20000));
    const uint32_t initial[]={0,0x3f000000,0x3c23d70a};
    if(room==3)CHECK(!memcmp(task.work.pointer,initial,sizeof(initial)));
    const void *allocated=task.work.pointer;
    CHECK(!initialize(&task,&bindings)&&task.work.pointer==allocated&&task.slot==2);
    CHECK(!gh_tasks_run_matching_002d52a0(&manager).status&&task.event_number==cases[ci].event&&
        !task.status&&!event.fields.flags&&reserve.flags==0xb);
    CHECK(!!(work.flags&0x20000)==(room==0x110)&&(work.flags&0x800));
    memset((uint8_t *)&work+0x5e4,0,4);
    CHECK(!gh_tasks_run_matching_002d52a0(&manager).status&&!task.status&&
        event.fields.data_number==cases[ci].event&&(event.fields.flags&1)&&scenario_bytes[0xe0]==4&&reserve.flags==0xb);
    CHECK(!gh_tasks_run_matching_002d52a0(&manager).status&&!task.status&&!flow.end_calls);
    CHECK(gh_r003_event_release(&task)==GH_R003_UNSUPPORTED);

    /* Isolate the original post-play cursor. The fixture has no EV02 playback
     * provider; EndSoft and Door's external leaves report readiness explicitly. */
    event.fields.flags&=~1u;
    CHECK(!gh_tasks_run_matching_002d52a0(&manager).status&&task.status==GH_R003_UNSUPPORTED&&
        task.frontier==0x2c3c10&&reserve.flags==0xb&&flow.end_calls==1&&!flow.jump_calls);
    CHECK(!!(work.flags&0x20000)==(room==0x110));
    work.flags|=0x100;
    CHECK(!gh_tasks_run_matching_002d52a0(&manager).status&&task.status==GH_R003_UNSUPPORTED&&
        task.frontier==0x12ac60&&reserve.flags==0xa&&flow.end_calls==2&&flow.jump_calls==1&&!task.finished);
    CHECK(!(work.flags&0x20000)&&(work.flags&0x800));
    CHECK(flow.door.target_room==0x105&&flow.door.point==0xff&&flow.door.kind==0&&
        !flow.door.flags&&flow.door.force3a==1&&flow.door.yaw_bits==yaw&&
        !memcmp(flow.door.position_bits,position,sizeof(position)));

    reserve.position[0]=1; /* A suspended Door request retains its captured arguments. */
    flow.door_ready=1;
    CHECK(!gh_tasks_run_matching_002d52a0(&manager).status&&!task.status&&task.finished&&
        !task.frontier&&flow.end_calls==2&&flow.jump_calls==2&&flow.door_calls==3);
    CHECK(flow.door.target_room==0x105&&flow.door.yaw_bits==yaw&&
        !memcmp(flow.door.position_bits,position,sizeof(position))&&work.room==room);
    CHECK(!gh_r003_event_release(&task)&&!gh_room_module_release(&loader.module)&&
        !gh_game_room_pack_release(&loader.pack)&&!gh_task_threads_destroy(threads)&&
        !gh_heap_used(heap)&&!gh_heap_destroy(heap));
    free(elf);
    gh_disc_close(disc);
    }
    puts("PASS actual R003/R002/R004/R008/R110 DAT/REL reserved event, PlayStart; R110 flag bracketing, native Door pose/retry, owner negatives");
    return 0;
}
