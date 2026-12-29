#include "game_subscreen_save.h"
#include "game_roulette.h"
#include "game_player_frame.h"
#include "game_player_idle_input.h"
#include "game_cockpit.h"
#include "game_door.h"
#include "game_stage.h"
#include "game_scene_exit.h"
#include "id_jobs.h"
#include "id_number.h"
#include "id_text.h"
#include "id_texture_polygon.h"
#include "audio_startup.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL %d %s\n",__LINE__,#x);exit(1);}}while(0)
typedef struct {gh_audio_registry *registry;unsigned count;uint16_t last;} sound_state;
typedef struct {
    gh_game_scene_exit exit;
    gh_game_scene_exit_bindings bindings;
    unsigned calls;
} scenario_state;
static gh_door_status end_empty_scenario(void *context,uint32_t entry,uint32_t *frontier)
{
    scenario_state *s=context;
    C(entry==0x2c3858);
    C(gh_game_scene_scenario_stop_002c3858(&s->exit,&s->bindings)==GH_SCENE_EXIT_OK);
    ++s->calls;
    *frontier=s->exit.frontier;
    return GH_DOOR_OK;
}
static gh_child_status sound(void *context,uint16_t program,uint32_t *frontier)
{
    sound_state *s=context;
    uint8_t row[48];
    C(gh_audio_get_program(s->registry,0,program,0,row)==GH_AUDIO_OK);
    ++s->count;s->last=program;*frontier=0;
    return GH_CHILD_OK;
}
typedef struct {
    const gh_save_map_bindings *map;
    gh_id_base *base;
    gh_render_draw_env *env;
    unsigned cover_count,trans_count;
    uint32_t failure;
} draw_fixture;

typedef struct {
  gh_id_base *order[4];
  gh_id_state *id;
  gh_font_state *font;
  gh_packed_message_state *packed;
  gh_id_view palette;
  unsigned digits, text;
  unsigned seen, fans, visible;
} pause_packet;

static gh_id_error pause_trans(void *context, gh_id_base *base, uint32_t *frontier)
{
  pause_packet *draw = context;
  C(draw->seen < 4 && draw->order[draw->seen] == base);
  C(draw->fans == (draw->seen != 0));
  gh_id_draw_job jobs[128];
  gh_id_frontier detail;
  size_t count = 0;
  C(!gh_id_jobs_collect_visible(base, jobs, 128, &count, &detail));
  if (base->hide)
    C(count == 0);
  for (size_t i = 0; i < count; ++i) {
    const gh_id_entry *e = jobs[i].entry;
    gh_id_texture_quad quads[10];
    if (e->kind == 1) {
      size_t used = 0;
      C(!gh_id_number_prepare(draw->id, base, e, quads, 10, &used, frontier) && used);
      const gh_id_texture *t = &quads[0].texture;
      if (t->width == 64 && t->height == 64) {
        uint8_t pixels[64 * 64 * 4];
        C(!gh_id_number_texture_rgba(t, pixels, sizeof pixels));
        C(gh_id_number_texture_rgba(t, pixels, sizeof pixels - 1) == GH_ID_CAPACITY);
        gh_id_texture bad = *t;
        bad.width *= 2;
        C(gh_id_number_texture_rgba(&bad, pixels, sizeof pixels) == GH_ID_UNSUPPORTED);
        ++draw->digits;
      }
    } else if (e->kind == 2) {
      gh_menu_state menu = {0};
      gh_id_text_glyph glyphs[256];
      gh_id_text_result result = {0};
      gh_id_text_context cfg = {1, 512, 448, 1824, draw->palette};
      C(!gh_id_text_prepare(base, e, &menu, draw->packed, draw->font, &cfg, glyphs, 256, &result));
      C(result.glyph_count && !result.frontier_address);
      ++draw->text;
    } else {
      gh_id_texture_polygon poly;
      C(!gh_id_texture_quad_prepare(draw->id, base, e, quads) ||
        !gh_id_texture_polygon_prepare(draw->id, base, e, &poly));
    }
  }
  draw->visible += (unsigned)count;
  ++draw->seen;
  *frontier = 0;
  return GH_ID_OK;
}

static gh_id_error pause_fan(void *context, const gh_cockpit_fan *fan, uint32_t *frontier)
{
  pause_packet *draw = context;
  C(draw->seen == 1 && !draw->fans && fan->ready && fan->bank == 6 && fan->depth == 5);
  C(fan->x[0] == 46 && fan->y[0] == 334 && fan->x[1] == 50.5f && fan->y[1] == 369);
  C(fan->u[0] == 0 && fan->v[0] == 1 && fan->u[32] == .5f && fan->v[32] == 0);
  uint8_t pixels[16 * 16 * 4];
  C(!gh_cockpit_fan_texture_rgba(&fan->texture, pixels, sizeof pixels));
  ++draw->fans;
  *frontier = 0;
  return GH_ID_OK;
}

static gh_child_status cover(void *context,const gh_child_cover_quad *quad,
    int *emitted,uint32_t *frontier)
{
    draw_fixture *draw=context;
    C(quad);
    ++draw->cover_count;
    *emitted=1;
    *frontier=0;
    return GH_CHILD_OK;
}

static gh_child_status trans(void *context,gh_id_base *base,uint16_t chapter_message,
    uint32_t *frontier)
{
    draw_fixture *draw=context;
    C(draw->cover_count==draw->trans_count+1&&base==draw->base&&chapter_message==0x2024);
    C(draw->env->scalar.bank==7&&draw->env->scalar.depth==1);
    ++draw->trans_count;
    if(draw->failure){*frontier=draw->failure;return GH_CHILD_UNSUPPORTED;}
    const gh_save_map_bindings *map=draw->map;
    int original;
    C(gh_packed_message_bind(base,map->manager,map->font,map->packed,map->language,1,7,1,&original)==GH_ID_OK&&original==1);
    gh_id_draw_job jobs[128];
    size_t count;
    gh_id_frontier job_frontier;
    C(gh_id_jobs_collect_visible(base,jobs,128,&count,&job_frontier)==GH_ID_OK&&count>0);
    unsigned chapter_jobs=0;
    for(size_t i=0;i<count;++i)
        if(jobs[i].entry->message==0x2022){
            C(jobs[i].consumer_address==0x2ab0b8);
            ++chapter_jobs;
        }
    C(chapter_jobs>0);
    *frontier=0;
    return GH_CHILD_OK;
}
static uint32_t word(const void *p){uint32_t v;memcpy(&v,p,4);return v;}
static void set(gh_boot_work *w,unsigned at,uint32_t value){memcpy((uint8_t*)w+at,&value,4);}
int main(int argc,char **argv)
{
    gh_disc *disc;gh_heap *heap;
    gh_game_children *children;
    gh_id_state *manager=calloc(1,sizeof(*manager));
    gh_id_runtime *runtime;
    gh_dvd_jobs dvd;
    gh_r207_allocation allocation;
    gh_bundle language;
    gh_bundle_entry idd;
    gh_disc_entry entry;
    size_t file;
    gh_packed_message_state packed={0};
    gh_font_state font={0};
    gh_screen_fade fade={0};
    gh_game_scene_aux cursor={0};
    gh_boot_work work={.room=0x100,.language=1};
    uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0},save_bytes[GH_CORE_SAVE_BYTES];
    gh_game_title_player player={.ready=1};
    C(argc==2&&manager&&gh_disc_open(argv[1],&disc)==GH_DISC_OK);
    C(gh_heap_create(12*1024*1024,&heap)==GH_MEM_OK);
    gh_dvd_jobs_init(&dvd,disc);
    C(gh_dvd_read_alloc(&dvd,"etc/core_usa.bin",&allocation,heap,0,0,0,0));
    C(gh_dvd_pump(&dvd)==GH_DVD_OK&&gh_disc_find(disc,"etc/core_usa.bin",&file)==GH_DISC_OK);
    C(gh_disc_entry_at(disc,file,&entry)==GH_DISC_OK&&gh_bundle_open(allocation.pointer,(size_t)entry.size,&language)==GH_BUNDLE_OK);
    C(gh_id_find_language_data(&language,&idd)==GH_MENU_OK&&gh_id_system_init_002acc70(manager,&idd)==GH_MENU_OK);
    C(gh_id_runtime_create(manager,1,&runtime)==GH_ID_OK&&gh_font_initialize(&font,&language,1)==GH_FONT_OK);
    C(gh_game_children_create(NULL,&children)==GH_CHILD_OK&&gh_game_children_initialize_0015fd98(children)==GH_CHILD_OK);
    C(gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player.view)==GH_PLAYER_OK);
    gh_core_save_view save={save_bytes,sizeof(save_bytes)};
    C(gh_core_save_system_init(save)==GH_INIT_OK);
    sound_state audio={0};
    C(gh_audio_registry_create(&audio.registry)==GH_AUDIO_OK&&gh_audio_startup_load(audio.registry,disc)==GH_AUDIO_OK);
    gh_save_map_bindings b={.work=&work,.player=&player,.cursor=&cursor,.save=save,.dvd=&dvd,
       .subscreen_heap=heap,.manager=manager,.id_runtime=runtime,.font=&font,.packed=&packed,.language=&language,
       .fade=&fade,.fade_context={512,1824,0,0},.map_room=0x100,.target_room=0x101,.sound=sound,.sound_context=&audio};
    uint32_t frontier=0;
    int started=-1;
    set(&work,0x5e4,0x20000000);
    C(gh_game_children_save_map_open_00160020(children,&b,&started,&frontier)==GH_CHILD_OK&&!started);
    gh_game_door door={0};
    C(gh_game_door_from_disc(&door,disc)==GH_DOOR_OK);
    door.target_room=0x101;
    door.position_bits[0]=0x3f800000;
    gh_sound_control control={0};
    C(gh_sound_control_from_startup(&control,disc,audio.registry)==GH_VOICE_OK);
    control.bgm_state_13c=2;
    uint8_t scenario_bytes[0x114]={0};
    gh_task_record32 records[4]={{0}};
    gh_task_manager tasks={records,4,0,-1,4,0,0,0};
    gh_task_threads *threads;
    C(gh_task_threads_create(&tasks,&threads)==GH_THREAD_OK);
    scenario_state scenario={.bindings={.scenario={.bytes=scenario_bytes,.size=sizeof(scenario_bytes),.manager=&tasks},
        .scenario_threads=threads}};
    const gh_door_save_prompt prompt={children,&b,&control,end_empty_scenario,&scenario};
    const gh_game_door_bindings door_bindings={.work=&work,.player=&player,.fade=&fade,.save_prompt=&prompt};
    set(&work,0x5e4,0x02000000);
    set(&work,0x5d8,0x00012000);
    set(&work,0x5e0,0x00100000);
    C(gh_game_door_step_001ffe10(&door,&door_bindings)==GH_DOOR_OK&&!door.frontier);
    C(door.verify_phase39==1&&scenario.calls==1&&control.bgm_state_13c==0);
    C(!memcmp(door.backup,(const uint8_t*)&door+4,sizeof(door.backup)));
    C(gh_game_door_step_001ffe10(&door,&door_bindings)==GH_DOOR_OK&&scenario.calls==1);
    C(word((uint8_t*)&work+0x5e4)==0x0a000000&&word(player_bytes+0x54c)==0x40a00000);
    const uint8_t *state;
    size_t bytes;
    C(gh_game_children_manager_view(children,&state,&bytes)==GH_CHILD_OK&&bytes>=0xf18);
    gh_save_map_view view;
#define TICK() do{gh_child_status e=gh_game_children_save_map_move_001601d8(children,&b,&frontier); \
 if(e)fprintf(stderr,"status%u frontier%06x state%u\n",e,frontier,state[0x50]);C(e==GH_CHILD_OK&&!frontier); \
 C(gh_dvd_pump(&dvd)==GH_DVD_OK);if(fade.state&&!(fade.state&4)){gh_fade_draw draw; \
 C(gh_screen_fade_step_00307388(&fade,&b.fade_context,&draw)==GH_FADE_OK);} }while(0)
    const size_t baseline=gh_heap_used(heap);
    for(unsigned frame=0;frame<30&&state[0x50]!=5;++frame)TICK();
    C(state[0x50]==5&&manager->pair[7].bound&&packed.initialized);
    C(gh_game_children_save_map_view(children,&view)==GH_CHILD_OK&&view.visible&&view.variant==2);
    C(view.chapter_message==0x2024&&view.selected==0&&view.base->resource_number==7);
    const size_t elf_size=(size_t)gh_disc_boot_elf_size(disc);
    uint8_t *elf=malloc(elf_size);
    gh_render_draw_env env;
    C(elf&&gh_disc_read_boot_elf(disc,0,elf,elf_size)==GH_DISC_OK);
    C(gh_render_draw_env_from_elf(&env,elf,elf_size)==GH_RENDER_STEP_OK);
    draw_fixture draw={.map=&b,.base=view.base,.env=&env};
    work.system_flags|=0x80000000;
    C(gh_game_children_draw_with_save_map_00160b90(children,&work,&env,cover,trans,&draw,&frontier)==GH_CHILD_OK&&!frontier);
    work.system_flags&=~0x80000000u;
    set(&work,0x5dc,0x100000);
    C(gh_game_children_draw_with_save_map_00160b90(children,&work,&env,cover,trans,&draw,&frontier)==GH_CHILD_OK&&!frontier);
    set(&work,0x5dc,0);
    C(!draw.cover_count&&!draw.trans_count);
    C(gh_game_children_draw_with_save_map_00160b90(children,&work,&env,cover,trans,&draw,&frontier)==GH_CHILD_OK&&!frontier);
    C(draw.cover_count==1&&draw.trans_count==1);
    draw.failure=0x2ab0b8;
    C(gh_game_children_draw_with_save_map_00160b90(children,&work,&env,cover,trans,&draw,&frontier)==GH_CHILD_UNSUPPORTED&&frontier==0x2ab0b8);
    C(draw.cover_count==2&&draw.trans_count==2);
    C(gh_game_children_draw_00160b90(children,&work,&env,cover,&draw,&frontier)==GH_CHILD_UNSUPPORTED&&frontier==0x1640e8);
    C(draw.cover_count==3&&draw.trans_count==2);
    gh_id_entry *pointer;
    C(gh_id_base_get_work_002aa410(runtime,view.base,18,&pointer,NULL)==GH_ID_OK&&pointer->pos_y==22);
    set(&work,0x1b0,0x01000000);TICK();
    C(gh_game_children_save_map_view(children,&view)==GH_CHILD_OK&&view.selected==3&&pointer->pos_y==156&&audio.last==0x15f);
    set(&work,0x1b0,0x02000000);TICK();
    C(gh_game_children_save_map_view(children,&view)==GH_CHILD_OK&&view.selected==0&&pointer->pos_y==22);
    set(&work,0x1b0,0);
    set(&work,0x1a0,0x10000000);TICK();
    C(state[0x50]==10&&audio.last==0x15e&&audio.count==3);
    set(&work,0x1a0,0);
    for(unsigned frame=0;frame<25&&state[0x50]!=12;++frame)TICK();
    C(state[0x50]==12&&!manager->pair[7].bound&&gh_heap_used(heap)==baseline);
    TICK();
    C(state[0x50]==12&&state[0x52]==1&&cursor.save_load[0]==3&&cursor.save_mode==0);
    C((word((uint8_t*)&work+0x5e8)&0x40000000)&&word((uint8_t*)&work+0x5e4)==0x0a000000);
    TICK();
    C(state[0x50]==12&&state[0x52]==1&&audio.count==3);
    C(gh_game_children_save_map_quit_0015ff10(children,&b,&frontier)==GH_CHILD_OK);
    gh_game_mt mt={.index=625};
    gh_game_cockpit *cockpit;
    const uint8_t heat[0x18]={0};
    C(gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST)==GH_ID_OK);
    C(gh_game_cockpit_create(runtime,manager,&mt,&cockpit)==GH_ID_OK);
    C(gh_game_cockpit_initialize_00140c88(cockpit,save)==GH_ID_OK);
    b.cockpit=cockpit;b.heat=heat;
    work.room=0x20;work.flags=0x40;fade=(gh_screen_fade){0};cursor=(gh_game_scene_aux){0};
    set(&work,0x5e4,0);set(&work,0x5e8,0);
    C(gh_game_children_save_map_open_00160020(children,&b,&started,&frontier)==GH_CHILD_OK&&started);
    for(unsigned frame=0;frame<30&&state[0x50]!=5;++frame)TICK();
    C(state[0x50]==5&&gh_game_children_save_map_view(children,&view)==GH_CHILD_OK&&view.selected==1);
    gh_id_entry *save_label;
    C(gh_id_base_get_work_002aa410(runtime,view.base,27,&save_label,NULL)==GH_ID_OK&&(save_label->flags&0x08000000));
    set(&work,0x1b0,0x01000000);TICK();
    C(gh_game_children_save_map_view(children,&view)==GH_CHILD_OK&&view.selected==3);
    set(&work,0x1b0,0x02000000);TICK();
    C(gh_game_children_save_map_view(children,&view)==GH_CHILD_OK&&view.selected==1);
    set(&work,0x1b0,0);set(&work,0x1a0,0x10000000);TICK();
    C(state[0x50]==8&&gh_game_children_save_map_view(children,&view)==GH_CHILD_OK&&view.target==0x101);
    set(&work,0x1a0,0);
    for(unsigned frame=0;frame<25&&view.active;++frame){
        TICK();
        C(gh_game_children_save_map_view(children,&view)==GH_CHILD_OK);
    }
    C(!view.active&&!manager->pair[7].bound&&view.target==0x101);
    /*1645A4 calls1645E0 on the short R021 result menu too. Exercise
     * the real USA ID/font/audio menu through open/input/fade/quit. */
    static const struct {
      uint32_t mask, unlock;
      uint16_t room, target;
    } routes[] = {
        {1, 0, 0x21, 0}, /*bit0 alone never advances*/
        {2, 0, 0x21, 0x200},       {3, 0, 0x21, 0x200},
        {6, 0, 0x21, 0x300},       {0xa, 0, 0x21, 0x200}, /*stop at first gap*/
        {0x1fe, 0, 0x21, 0x806},   {0x1ff, 0, 0x21, 0x806},
        {0, 0x80000, 0x21, 0x806}, {0x1ff, 0, 0x100, 0x101} /*ordinary door keeps backed-up target*/
    };
    for (unsigned trial = 0; trial < sizeof(routes) / sizeof(*routes); trial++) {
      work.room = routes[trial].room;
      work.flags = 0x40;
      fade = (gh_screen_fade){0};
      cursor = (gh_game_scene_aux){0};
      memcpy(save_bytes + 0xa4, &routes[trial].mask, 4);
      set(&work, 0x59c, routes[trial].unlock);
      set(&work, 0x5e4, 0);
      set(&work, 0x5e8, 0);
      set(&work, 0x5dc, 0);
      set(&work, 0x1a0, 0);
      set(&work, 0x1b0, 0);
      C(gh_game_children_save_map_open_00160020(children, &b, &started, &frontier) == GH_CHILD_OK &&
        started);
      for (unsigned frame = 0; frame < 30 && state[0x50] != 5; frame++)
        TICK();
      C(state[0x50] == 5 && gh_game_children_save_map_view(children, &view) == GH_CHILD_OK &&
        view.selected == 1);
      set(&work, 0x1a0, 0x10000000);
      TICK();
      set(&work, 0x1a0, 0);
      C(gh_game_children_save_map_view(children, &view) == GH_CHILD_OK &&
        view.target == routes[trial].target);
      for (unsigned frame = 0; frame < 30 && view.active; frame++) {
        TICK();
        C(gh_game_children_save_map_view(children, &view) == GH_CHILD_OK);
      }
      C(!view.active && view.target == routes[trial].target && !manager->pair[7].bound);
      C(gh_game_children_save_map_quit_0015ff10(children, &b, &frontier) == GH_CHILD_OK);
    }
    C(gh_game_cockpit_destroy(cockpit)==GH_ID_OK);
#undef TICK
    /* On the same runtime, start the actual kind0 child. Abort once while
     * each independent DVD job is pending, then observe a full Init. */
    player.view.initial_memory = GH_TITLE_MEMORY_PROVIDED_BYTES;
    C(!gh_disc_find(disc, "etc/core.bin", &file) && !gh_disc_entry_at(disc, file, &entry));
    uint8_t *core = malloc((size_t)entry.size);
    C(core && !gh_disc_read(disc, file, 0, core, (size_t)entry.size));
    gh_stage_case1 *stage = calloc(1, sizeof(*stage));
    C(stage);
    stage->core_bin = core;
    stage->core_bin_bytes = (size_t)entry.size;
    b.stage = stage;
    uint32_t world_ticks = (100 * 3600 + 11 * 60 + 19) * 30 + 29;
    uint32_t stage_ticks = 30 * 60 * 30;
    b.world_ticks = &world_ticks;
    b.stage_ticks = &stage_ticks;
    b.boot_elf = elf;
    b.boot_elf_bytes = elf_size;
    uint8_t pause_heat[0x18] = {0};
    memcpy(pause_heat, (float[2]){120.0f, 60.0f}, 8);
    b.heat = pause_heat;
    b.cockpit = NULL;
    const size_t before_pause = gh_heap_used(heap);
    const gh_packed_message_state prior_messages = packed;
    const gh_font_slot prior_font = font.slots[3];
    for (unsigned trial = 0; trial < 3; trial++) {
      C(!gh_game_children_initialize_0015fd98(children));
      work = (gh_boot_work){.language = 1, .room = 0x100};
      set(&work, 0x5e0, 0x120);
      memcpy(player_bytes + 0x548, (uint16_t[2]){100, 75}, 4);
      memcpy(save_bytes + 0x80, &(uint32_t){100}, 4);
      memset(save_bytes + 0x1c, 0, 2);
      memcpy(save_bytes + 0x20, &(uint32_t){12345}, 4);
      memcpy(save_bytes + 0x8c, (uint16_t[]){1, 1, 1, 90, 1}, 10);
      memcpy(save_bytes + 0x130, &(uint32_t){0x8000000fu}, 4);
      memset(save_bytes + 0xa4, 0, 4);
      memset(save_bytes + 0xb90, 0, 4);
      save_bytes[0x156] = 2;
      save_bytes[0xa8] = 1;
      save_bytes[0xa9] = 0;
      C(!gh_game_children_open_00160020(children, &work, &player, 0, 0, 1, &started, &frontier) && started);
      C(!gh_game_children_bound_move_001601d8(children, &b, NULL, NULL, &frontier) && state[0x50] == 2);
      C(!gh_game_children_bound_move_001601d8(children, &b, NULL, NULL, &frontier) && !frontier);
      const uint8_t *p = state + 0x60;
      uint32_t first = word(p + 0x54);
      C(first && gh_dvd_check(&dvd, first) && !manager->pair[4].bound && !word(p + 0x50));
      C(word(p + 0x68) == word((uint8_t *)&work + 0x5d8) && word(p + 0x6c) == 0x02000120);
      C(!gh_game_children_bound_move_001601d8(children, &b, NULL, NULL, &frontier) &&
        word(p + 0x54) == first);
      if (trial) {
        C(!gh_dvd_pump(&dvd));
        C(!gh_game_children_bound_move_001601d8(children, &b, NULL, NULL, &frontier) && !frontier);
        uint32_t photo = word(p + 0x29c);
        C(photo && photo != first && gh_dvd_check(&dvd, photo) && !word(p + 0x298));
        C(manager->pair[4].bound && state[0x50] == 2);
        gh_id_base *secondary, *common, *main_base, *last;
        C(!gh_game_children_id_base(children, 0x60, &main_base) && main_base->initialized);
        C(!gh_game_children_id_base(children, 0x160, &secondary) && secondary->hide);
        C(!gh_game_children_id_base(children, 0x1e0, &common) && common->initialized);
        C(!gh_game_children_id_base(children, 0x290, &last) && last->hide);
        gh_id_entry *life, *meter, *dice, *spare, *origin;
        C(!gh_id_base_get_work_002aa410(runtime, secondary, 6, &life, NULL) && life->scale_x == .75f);
        C(!gh_id_base_get_work_002aa410(runtime, secondary, 7, &meter, NULL) && meter->scale_x == .5f);
        C(!gh_id_base_get_work_002aa410(runtime, common, 0, &dice, NULL) && !(dice->flags & 0x08000000u));
        C(!gh_id_base_get_work_002aa410(runtime, common, 1, &spare, NULL) && (spare->flags & 0x08000000u));
        C(!gh_id_base_get_work_002aa410(runtime, secondary, 0, &origin, NULL));
        float y = origin->pos_y;
        C(!gh_game_children_bound_move_001601d8(children, &b, NULL, NULL, &frontier) &&
          origin->pos_y == y && word(p + 0x29c) == photo);
        if (trial == 2) {
          C(!gh_dvd_pump(&dvd));
          /* A failed clock binding must not advance the manager or re-run Init. */
          b.world_ticks = NULL;
          C(gh_game_children_bound_move_001601d8(children, &b, NULL, NULL, &frontier) ==
                GH_CHILD_UNSUPPORTED &&
            frontier == 0x165638 && stage->skills.image && stage->skills.count > 0);
          const void *skills = stage->skills.image;
          b.world_ticks = &world_ticks;
          const unsigned frame = main_base->frame;
          set(&work, 0x1a0, 0x20200000u);
          gh_child_status moved = gh_game_children_bound_move_001601d8(children, &b, NULL, NULL, &frontier);
          if (moved)
            fprintf(stderr, "Pause Move %u pc%08X phase%u\n", moved, frontier, state[0x50]);
          C(!moved && !frontier && state[0x50] == 3 && !word(p + 0x60) && !p[0x5a] && !p[0x5b]);
          C(skills == stage->skills.image && main_base->frame == frame + 1);
          gh_id_entry *item[31];
          for (unsigned i = 0; i < 31; ++i)
            C(!gh_id_base_get_work_002aa410(runtime, main_base, i, &item[i], NULL));
          C(!(item[0]->flags & 0x08000000) && (item[1]->flags & 0x08000000));
          C(item[5]->pos_y == 46.0f && item[6]->seed == 12345 && item[7]->seed == 27);
          C(item[9]->seed == stage->skills.available && item[10]->seed == 114);
          C(item[11]->seed == 2 && item[12]->seed == 29);
          C(item[13]->seed == 100 && item[14]->seed == 11 && item[15]->seed == 19);
          C(item[16]->message == 0x2000 && item[17]->message == 0x2000);
          C((item[18]->flags & 0x08000000u) && !item[19]->seed && !item[20]->rotation_speed);
          C(p[0x2a4] == 3 && !(item[21]->flags & 0x08000000u) && !(item[30]->flags & 0x08000000u));
          C(item[22]->message == 0x2005 && word((uint8_t *)&work + 0x5e0) == 0xfe200120);
          C(!gh_game_children_bound_move_001601d8(children, &b, NULL, NULL, &frontier) &&
            state[0x50] == 4 && main_base->frame == frame + 1 && origin->pos_y == y);
          for (unsigned i = 0; i < 20 && state[0x50] == 4; ++i) {
            gh_fade_draw draw = {0};
            C(!gh_game_children_bound_move_001601d8(children, &b, NULL, NULL, &frontier));
            C(!gh_screen_fade_step_00307388(&fade, &b.fade_context, &draw));
          }
          C(state[0x50] == 5 && main_base->frame == frame + 1);
          pause_packet packet = {.order = {last, secondary, common, main_base},
                                 .id = manager,
                                 .packed = &packed,
                                 .font = &font};
          C(!gh_id_text_palette_from_elf(elf, elf_size, &packet.palette));
          const gh_cockpit_frame_callbacks callbacks = {
              .context = &packet, .save = save, .fan = pause_fan, .trans = pause_trans};
          draw_fixture backdrop = {0};
          memcpy(save_bytes + 0x1c, &(uint16_t){500}, 2);
          C(!gh_game_children_draw_with_menus_00160b90(children, &work, &env, cover, NULL, &callbacks,
                                                       &backdrop, &frontier));
          C(!frontier && backdrop.cover_count == 1 && packet.fans == 1 && packet.digits && packet.text &&
            packet.seen == 4 && packet.visible && main_base->frame == frame + 1 &&
            word(p + 0x220) == 0x3f000000);
          memset(save_bytes + 0x1c, 0, 2);
          const unsigned plays = audio.count;
          set(&work, 0x5dc, 0x100000);
          C(!gh_game_children_bound_move_001601d8(children, &b, NULL, NULL, &frontier));
          C(audio.count == plays && main_base->frame == frame + 1 && !word(p + 0x60));
          set(&work, 0x5dc, 0);
          set(&work, 0x1a0, 0);
          set(&work, 0x1b0, 0x01000000);
          world_ticks = 101 * 108000;
          stage_ticks = 108000;
          memcpy(save_bytes + 0xb90, &(uint32_t){15}, 4);
          memset(save_bytes + 0x8c, 0, 10);
          C(!gh_game_children_bound_move_001601d8(children, &b, NULL, NULL, &frontier));
          C(audio.count == plays + 1 && audio.last == 0x15f && p[0x5a] == 4 && item[5]->pos_y == 254);
          C(!item[7]->seed && item[13]->seed == 99 && item[14]->seed == 59 && item[15]->seed == 59);
          C(p[0x2a4] == 4 && (item[30]->flags & 0x08000000u) && item[16]->message == 0x2004);
          set(&work, 0x1b0, 0);
          set(&work, 0x1b4, 0x20000);
          C(!gh_game_children_bound_move_001601d8(children, &b, NULL, NULL, &frontier));
          C(!p[0x5a] && item[5]->pos_y == 46 && audio.count == plays + 2);
          set(&work, 0x1b4, 0);
          /* Both wrap edges and a replacement without leaving detail mode.
           * Each transition is driven by repeat input and the original data. */
          const unsigned steps[] = {1, 2, 1, 0, 4, 0};
          const uint32_t forward = 0x100, back = 0x10;
          const uint32_t buttons[] = {forward, forward, back, back, back, forward};
          const size_t resident = gh_heap_used(heap);
          uint32_t generation = gh_game_children_picture_generation(children);
          C(generation && generation == word(p + 0x29c));
          memset(save_bytes + 0xb90, 0, 4);
          unsigned viewed = 0;
          for (unsigned n = 0; n < sizeof steps / sizeof *steps; n++) {
            const unsigned page = steps[n];
            const unsigned previous = p[0x2a1];
            set(&work, 0x1b4, buttons[n]);
            for (unsigned tick = 0; tick < 17; tick++) {
              const gh_child_status rc =
                  gh_game_children_bound_move_001601d8(children, &b, NULL, NULL, &frontier);
              if (rc)
                fprintf(stderr, "Detail %u tick%u phase%u status%u pc%08X\\n", page, tick, p[0x5b], rc,
                        frontier);
              C(!rc && !frontier && state[0x50] == 5 && p[0x2a0] == page);
              set(&work, 0x1b4, 0);
              const unsigned alpha = tick < 2    ? 48 * (tick + 1)
                                     : tick < 11 ? 128
                                     : tick < 15 ? 128 - 32 * (tick - 10)
                                                 : 0;
              const unsigned phase = tick < 2     ? 1
                                     : tick < 10  ? 2
                                     : tick == 10 ? 3
                                     : tick < 15  ? 4
                                     : tick == 15 ? 5
                                                  : 0;
              C(p[0x5b] == phase && item[23]->color_base >> 24 == alpha);
              C(item[19]->seed == page && item[22]->message == 0x2005 + page);
              C(p[0x2a1] == (tick == 16 ? page : previous));
              C(word(save_bytes + 0xb90) == (tick == 16 ? (viewed | (1u << page)) : viewed));
              if (tick == 11 && page) {
                const uint32_t next = gh_game_children_picture_generation(children);
                C(next != generation && word(p + 0x29c) == next && !gh_dvd_check(&dvd, next));
                generation = next;
                gh_id_texture_quad image;
                C(!gh_id_texture_quad_prepare(manager, main_base, item[18], &image));
                C(image.texture.width == 512 && image.texture.height == 256 &&
                  image.texture.source.size == item[18]->texture.size);
                const size_t len = (size_t)image.texture.width * image.texture.height * 4;
                void *rgba = malloc(len);
                C(rgba && !gh_id_texture_rgba(&image.texture, rgba, len));
                free(rgba);
              }
            }
            viewed |= 1u << page;
            C(!p[0x2a2] && audio.last == 0x164 && gh_heap_used(heap) == resident);
            C(!!(item[18]->flags & 0x08000000u) == !page);
          }
          set(&work, 0x1a0, 0x30000000);
          C(!gh_game_children_bound_move_001601d8(children, &b, NULL, NULL, &frontier));
          C(state[0x50] == 8 && word(p + 0x60) == UINT32_MAX && audio.count == plays + 4 + sizeof steps/sizeof *steps &&
            audio.last == 0x161 && state[0xf15] == 1);
          set(&work, 0x1a0, 0);
          for (unsigned i = 0; i < 20 && state[0x50] == 8; ++i) {
            gh_fade_draw draw = {0};
            C(!gh_game_children_bound_move_001601d8(children, &b, NULL, NULL, &frontier));
            C(!gh_screen_fade_step_00307388(&fade, &b.fade_context, &draw));
          }
          C(state[0x50] == 9 && manager->pair[4].bound);
          C(!gh_game_children_bound_move_001601d8(children, &b, NULL, NULL, &frontier));
          C(state[0x50] == 21 && !manager->pair[4].bound && word(state + 0x48) == UINT32_MAX &&
            word((uint8_t *)&work + 0x5e0) == 0x120 && gh_heap_used(heap) == before_pause);
          C(!gh_game_children_bound_move_001601d8(children, &b, NULL, NULL, &frontier));
          C(!state[0x50] && !word((uint8_t *)&work + 0x5d8) && !word((uint8_t *)&work + 0x5e4));
          C(audio.count == plays + 4 + sizeof steps/sizeof *steps);
        }
      }
      C(!gh_game_children_pause_dispose(children) && !gh_game_children_pause_dispose(children));
      C(!manager->pair[4].bound && gh_heap_used(heap) == before_pause && !gh_dvd_check(&dvd, first));
      C(packed.cursor.bytes == prior_messages.cursor.bytes && packed.cursor.size == prior_messages.cursor.size &&
        font.slots[3].mst == prior_font.mst && font.slots[3].msa == prior_font.msa);
    }
    /* Exercise the nested child through real input. The ordinary pause map
     * never owns a Door task, even with an alternate scenario room. */
    uint8_t alternate_room = 0;
    b.scenario_room_override = &alternate_room;
    memcpy((uint8_t *)&work + 0x5b6, &(uint16_t){0x302}, 2);
    work.room = 0x101;
    set(&work, 0x1a0, 0);
    set(&work, 0x1b4, 0);
#define FRAME()                                                                                            \
    do {                                                                                                   \
      gh_fade_draw output = {0};                                                                           \
      gh_child_status rc = gh_game_children_bound_move_001601d8(children, &b, NULL, NULL, &frontier);      \
      if (rc)                                                                                              \
        fprintf(stderr, "menu %u phase %u status %u pc %08X\\n", word(state + 0x48), state[0x50], rc,      \
                frontier);                                                                                 \
      C(!rc && !frontier && !gh_dvd_pump(&dvd));                                                           \
      C(!gh_screen_fade_step_00307388(&fade, &b.fade_context, &output));                                   \
    } while (0)
    C(!gh_game_children_open_00160020(children, &work, &player, 0, 0, 1, &started, &frontier) && started);
    for (unsigned i = 0; i < 40 && state[0x50] != 5; ++i)
      FRAME();
    C(state[0x50] == 5 && manager->pair[4].bound);
    set(&work, 0x1b4, 0x20000);
    FRAME();
    FRAME();
    set(&work, 0x1b4, 0);
    C(state[0xba] == 2);
    for (unsigned visit = 0; visit < 2; ++visit) {
      set(&work, 0x1a0, 0x10000000);
      FRAME();
      C(state[0x50] == 6 && word(state + 0x4c) == 3 && state[0xf15] == 2 && !word(state + 0xeec));
      C(audio.last == 0x15e && manager->pair[4].bound && !manager->pair[7].bound);
      set(&work, 0x1a0, 0);
      FRAME();
      C(state[0xedc] & 0x80);
      for (unsigned i = 0; i < 20 && state[0x50] == 6; ++i)
        FRAME();
      C(state[0x50] == 7 && manager->pair[4].bound);
      FRAME();
      C(state[0x50] == 2 && word(state + 0x48) == 3 && !manager->pair[4].bound && !manager->pair[7].bound &&
        gh_heap_used(heap) == before_pause);
      for (unsigned i = 0; i < 40 && state[0x50] != 5; ++i)
        FRAME();
      C(state[0x50] == 5 && manager->pair[7].bound && !(state[0xedc] & 0x80));
      C(!gh_game_children_save_map_view(children, &view) && !view.active && view.visible && !view.variant &&
        !view.target && !view.exit_kind && view.base->resource_number == 7);
      gh_id_entry *point, *label;
      C(!gh_id_base_get_work_002aa410(runtime, view.base, 0, &point, NULL));
      C(!gh_id_base_get_work_002aa410(runtime, view.base, 25, &label, NULL));
      C(view.chapter_message == (visit ? 0x2045 : 0x2024) && label->message == view.chapter_message);
      C(point->pos_x == (visit ? 134 : 102) && point->pos_y == (visit ? 92 : 266));
      alternate_room = !alternate_room;
      FRAME();
      C(point->pos_x == (visit ? 102 : 134) && label->message == view.chapter_message);
      unsigned sounds = audio.count;
      set(&work, 0x1a0, visit ? 0x20200000 : 0x20000000);
      FRAME();
      set(&work, 0x1a0, 0);
      if (!visit) {
        C(audio.count == sounds && state[0x50] == 6 && state[0xf15] == 1 &&
          word(state + 0xeec) == UINT32_MAX && !word(state + 0x4c));
        for (unsigned i = 0; i < 50 && state[0x50] != 5; ++i)
          FRAME();
        C(state[0x50] == 5 && !word(state + 0x48) && state[0xba] == 2 && manager->pair[4].bound &&
          !manager->pair[7].bound);
      } else {
        C(audio.count == sounds + 1 && audio.last == 0x161 && state[0x50] == 8);
        for (unsigned i = 0; i < 40 && state[0x50]; ++i)
          FRAME();
        C(!state[0x50] && !manager->pair[4].bound && !manager->pair[7].bound &&
          !word((uint8_t *)&work + 0x5e4) && gh_heap_used(heap) == before_pause);
        C(packed.cursor.bytes == prior_messages.cursor.bytes && font.slots[3].msa == prior_font.msa);
      }
    }
    /* Real nested roulette. A gap in the ELF list makes index 11 select
     * ID 12. Rebuilding the list must put the displaced ID back. */
    C(!gh_game_children_initialize_0015fd98(children));
    memset(save.bytes + 0x98, GH_REEL_EMPTY, GH_REEL_SLOTS);
    memset(save.bytes + 0x130, 0, 4);
    gh_reel_acquire_001fb8b8(save, 1);
    gh_reel_acquire_001fb8b8(save, 12);
    gh_reel_set_001fc170(save, 1, GH_REEL_EMPTY);
    set(&work, 0x598, 2);
    C(!gh_reel_owned_001fb928(save, &work, 8));
    set(&work, 0x598, 0);
    C(gh_reel_owned_001fb928(save, &work, 12) && !gh_reel_equipped(save, 12));
    C(!gh_game_children_open_00160020(children, &work, &player, 0, 0, 1, &started, &frontier) && started);
    for (unsigned i = 0; i < 40 && state[0x50] != 5; ++i)
      FRAME();
    C(state[0x50] == 5 && !state[0xba]);
    set(&work, 0x1b4, 0x20000);
    FRAME();
    set(&work, 0x1b4, 0);
    set(&work, 0x1a0, 0x10000000);
    FRAME();
    set(&work, 0x1a0, 0);
    C(state[0x50] == 6 && word(state + 0x4c) == 2);
    for (unsigned i = 0; i < 60 && state[0x50] != 5; ++i)
      FRAME();
    const uint8_t *reel = state + 0x620;
    C(state[0x50] == 5 && !manager->pair[4].bound && manager->pair[6].bound && reel[0xf0] == 1 &&
      reel[0xf1] == 11 && word(reel + 0x60) == 2);
    gh_id_base *reel_base;
    C(!gh_game_children_id_base(children, 0x620, &reel_base));
    gh_id_entry *hint, *label, *bar;
    C(!gh_id_base_get_work_002aa410(runtime, reel_base, 25, &hint, NULL) && hint->message == 0x2086);
    C(!gh_id_base_get_work_002aa410(runtime, reel_base, 12, &label, NULL) && label->message == 0x30dd &&
      label->b8b == 6);
    C(!gh_id_base_get_work_002aa410(runtime, reel_base, 24, &bar, NULL) && bar->scale_y == 1);
    set(&work, 0x1a0, 0x10000000);
    FRAME();
    C(reel[0x5a] == 1 && hint->message == 0x2091);
    FRAME();
    C(gh_reel_at_001fc198(save, 0) == 12 && gh_reel_equipped(save, 12) && !gh_reel_equipped(save, 1));
    C(reel[0xf0] == 1 && reel[0xf1] == 1 && hint->message == 0x2086 && label->message == 0x30d2);
    /* A blank row beeps without equipping the empty sentinel. */
    set(&work, 0x1b4, 0x20000);
    FRAME();
    C(reel[0xee] == 1 && audio.last == 0x160 && hint->message == 0x2000 &&
      gh_reel_at_001fc198(save, 0) == 12);
    set(&work, 0x1a0, 0);
    set(&work, 0x1b4, 0);
    set(&work, 0x594, 2);
    FRAME();
    C(reel[0xf0] == 27 && bar->scale_y > 0 && bar->scale_y < 1);
    set(&work, 0x1b4, 0x10000);
    FRAME();
    FRAME();
    C(reel[0xee] == 5 && reel[0xef] == 21 && hint->message == 0x20a3);
    set(&work, 0x1b4, 0x20000);
    FRAME();
    C(!reel[0xee] && !reel[0xef]);
    set(&work, 0x1b4, 0);
    set(&work, 0x594, 0);
    set(&work, 0x1a0, 0x20000000);
    FRAME();
    C(!reel[0x5a] && hint->message == 0x2091 && state[0x50] == 5);
    FRAME();
    set(&work, 0x1a0, 0);
    C(state[0x50] == 6 && !word(state + 0x4c));
    for (unsigned i = 0; i < 60 && state[0x50] != 5; ++i)
      FRAME();
    C(state[0xba] == 1 && !manager->pair[6].bound && manager->pair[4].bound);
    set(&work, 0x1a0, 0x200000);
    FRAME();
    set(&work, 0x1a0, 0);
    for (unsigned i = 0; i < 40 && state[0x50]; ++i)
      FRAME();
    C(!state[0x50] && gh_heap_used(heap) == before_pause && font.slots[3].msa == prior_font.msa &&
      packed.cursor.bytes == prior_messages.cursor.bytes && gh_reel_at_001fc198(save, 0) == 12);
    /* Hand the unchanged menu save to the original PL00 roulette entry.
     * The old technique is still owned. Only the equipped one may appear. */
    {
      gh_game_init_state *init = calloc(1, sizeof(*init));
      gh_game_action_buttons buttons = {0};
      gh_game_title_player combat = {0};
      uint8_t raw[GH_TITLE_PLAYER_BYTES] = {0};
      gh_boot_work fight = {.room = 0x100};
      C(init && !gh_title_player_construct_00107e40(raw, sizeof(raw), &combat.view));
      gh_player_idle_input_bindings input = {
          .targets = {.player = &combat.view, .elf = elf, .elf_bytes = elf_size},
          .action_buttons = &buttons};
      gh_player_frame_bindings bindings = {.player = &combat,
                                           .work = &fight,
                                           .init = init,
                                           .save = save,
                                           .current_player = &combat.view,
                                           .elf = elf,
                                           .elf_bytes = elf_size,
                                           .idle_input_bindings = &input,
                                           .numeric_policy = GH_CAMERA_NATIVE_BINARY32_REFERENCE};
      memcpy(raw + 0x2f4, &(uint32_t){0x12b00}, 4);
      memcpy(raw + 0x3ac, &(uint32_t){0x100}, 4);
      memcpy(raw + 0x15b0, (uint32_t[]){102, 1}, 8);
      memcpy(raw + 0x548, (uint16_t[]){100, 12}, 4);
      gh_game_mt_seed_0030f2b0(&init->random, 4);
      gh_game_action_buttons_reset_001f72c0(&buttons);
      gh_game_player_frame pl = {
          .b = bindings, .bound = 1, .stage = 15, .state_entry = 0x114608, .hurt_phase = 6};
      C(gh_game_player_frame_00108ab0(&pl, &bindings) == GH_PLAYER_FRAME_UNSUPPORTED &&
        pl.frontier == 0x2cba48 && pl.hurt_phase == 7 && word(raw + 0x165c) == 1);
      const gh_action_prompt *wheel = &buttons.entries[0];
      C(wheel->command_count == 2 && wheel->id_table[0] == 11 && wheel->id_table[1] == 12 &&
        gh_reel_owned_001fb928(save, &fight, 1));
      free(init);
    }
    for (unsigned i = 1; i < GH_REEL_SLOTS; ++i)
      gh_reel_set_001fc170(save, i, i);
    gh_reel_acquire_001fb8b8(save, 28);
    C(gh_reel_owned_001fb928(save, &work, 28) && !gh_reel_equipped(save, 28));
#undef FRAME
    gh_stage_skills_clear(&stage->skills);
    free(stage);
    free(core);
    free(elf);
    puts("PASS USA pause DVD waits, gauges, skills, time, rank, photos, first Move and partial-init shutdown");
    C(gh_task_threads_destroy(threads)==GH_THREAD_OK);
    gh_game_children_destroy(children);
    gh_audio_registry_destroy(audio.registry);
    C(gh_id_runtime_destroy(runtime)==GH_ID_OK&&gh_heap_release(heap,allocation)==GH_MEM_OK&&gh_heap_destroy(heap)==GH_MEM_OK);
    gh_disc_close(disc);free(manager);
    puts("PASS actual USA Door map outer cover gates, typed 1640E8 Trans, selection, fade and OpenSave handoff");
    return 0;
}
