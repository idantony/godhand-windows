#include "approach_sample_fixture.h"
#include "r100_live_tasks.h"
#include "bgm_requests.h"
#include "game_effect_release.h"
#include "game_effect_create.h"
#include "game_enemy_other_move.h"
#include "game_enemy_timers.h"
#include "registered_em27_room363.h"
#include "game_enemy_home_rows.h"
#include "game_enemy_sidestep.h"
#include "elf_file_span.h"
#include "game_enemy_ems.h"
#include "game_enemy_row2.h"
#include "game_camera_envelope.h"
#include "game_world_light.h"
#include "game_ray_static.h"
#include "disc.h"
#include "audio_startup.h"
#include "se_voice.h"
#include "game_enemy_retire.h"
#include "display_state.h"
#include <fenv.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(expr) do { if (!(expr)) { fprintf(stderr,"line %d: %s\n",__LINE__,#expr); return 1; } } while (0)

static gh_player_target_status resolve_target(void *context,uint32_t handle,
    gh_title_player_view *out,uint32_t *frontier)
{
    gh_enemy_ems_live live;
    if(gh_enemy_ems_live_at(context,handle,&live)||!live.actor){
        *frontier=0x291510;
        return GH_PLAYER_TARGET_UNSUPPORTED;
    }
    *out=live.actor->view;
    return GH_PLAYER_TARGET_OK;
}

typedef struct {
  const uint8_t *root;
  unsigned releases;
} sidestep_release;

static gh_actor_motion_status pause_sidestep_release(void *context, const gh_title_player_view *actor,
                                                     int32_t kind, uint32_t mode, uint32_t *frontier)
{
  sidestep_release *probe = context;
  if (actor->bytes != probe->root || kind != 0x123 || mode != 2)
    return GH_ACTOR_MOTION_ARGUMENT;
  *frontier = ++probe->releases == 1 ? 0x306200 : 0;
  return *frontier ? GH_ACTOR_MOTION_UNSUPPORTED : GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status release_effect(void *context,const gh_title_player_view *actor,
    int32_t kind,uint32_t mode,uint32_t *frontier)
{
    unsigned slot;
    return gh_game_effect_release_00306200(context,actor,kind,mode,frontier,&slot)?
        GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_OK;
}

static uint8_t *load(gh_disc *disc,const char *path,size_t *size)
{
    size_t index;
    gh_disc_entry file;
    if (gh_disc_find(disc,path,&index) || gh_disc_entry_at(disc,index,&file)) return NULL;
    uint8_t *data=malloc((size_t)file.size);
    if (!data || gh_disc_read(disc,index,0,data,(size_t)file.size)) {free(data);return NULL;}
    *size=(size_t)file.size;
    return data;
}

static uint32_t word(const uint8_t *bytes)
{
    uint32_t value;
    memcpy(&value,bytes,4);
    return value;
}

typedef struct {
    const uint8_t *room;
    unsigned calls,kind;
    uint32_t flags;
    gh_soft_event_start *state;
    gh_room_camera_bindings camera;
    unsigned camera_calls;
} watch_soft_probe;

static gh_r100_script_status watch_soft(void *context,gh_soft_event_start *state,
    unsigned kind,uint32_t *frontier)
{
    watch_soft_probe *probe=context;
    ++probe->calls;
    probe->kind=kind;
    probe->flags=word(probe->room+4);
    probe->state=state;
    *frontier=0;
    return GH_R100_SCRIPT_OK;
}

static gh_r100_script_status watch_camera(void *context,gh_room_camera_start *state,
    const char *name,uint32_t *frontier)
{
    watch_soft_probe *probe=context;
    if(probe->calls!=1||probe->kind||strcmp(name,"A00"))return GH_R100_SCRIPT_CALLEE;
    ++probe->camera_calls;
    int started=0;
    gh_camera_status status=gh_game_room_camera_start_002c3ed8(state,&probe->camera,name,&started,frontier);
    return !status&&started?GH_R100_SCRIPT_OK:GH_R100_SCRIPT_CALLEE;
}

typedef struct {
    gh_r100_live_tasks *tasks;
    gh_r100_live_bindings *bindings;
    unsigned soft,camera,sound,wait,end,pose;
    const gh_title_player_view *player;
} successor_probe;

static gh_r100_script_status successor_register(void *context,uint32_t entry,int32_t request,uint32_t *pc)
{
    successor_probe *probe=context;
    if(entry!=0x1780||request!=-1)return GH_R100_SCRIPT_ARGUMENT;
    return gh_r100_live_register(probe->tasks,probe->bindings,entry,request,pc);
}

static gh_r100_script_status successor_soft(void *context,gh_soft_event_start *state,
    unsigned kind,uint32_t *pc)
{
    successor_probe *probe=context;
    if(!state||kind||probe->soft)return GH_R100_SCRIPT_ARGUMENT;
    ++probe->soft;*pc=0;
    return GH_R100_SCRIPT_OK;
}

static gh_r100_script_status successor_camera(void *context,gh_room_camera_start *state,
    const char *name,uint32_t *pc)
{
    successor_probe *probe=context;
    if(!state||strcmp(name,"A06")||probe->soft!=1||probe->camera)return GH_R100_SCRIPT_ARGUMENT;
    ++probe->camera;*pc=0;
    return GH_R100_SCRIPT_OK;
}

static gh_r100_script_status successor_sound(void *context,int16_t program,uint32_t *pc)
{
    successor_probe *probe=context;
    if(program!=0x36||probe->camera!=1)return GH_R100_SCRIPT_ARGUMENT;
    ++probe->sound;*pc=0;
    return GH_R100_SCRIPT_OK;
}

typedef struct {unsigned calls;gh_motion_sound_request cue;} partner_voice_probe;
static gh_actor_motion_status inspect_partner_cue(void *context,const gh_motion_sound_request *cue,
    uint32_t *handle,uint32_t *pc)
{
    partner_voice_probe *probe=context;
    ++probe->calls;probe->cue=*cue;
    *handle=0;*pc=0x2cba48;
    return GH_ACTOR_MOTION_UNSUPPORTED;
}

static gh_r100_script_status successor_wait(void *context,int *ended,uint32_t *pc)
{
    successor_probe *probe=context;
    if(probe->sound!=1||probe->wait)return GH_R100_SCRIPT_ARGUMENT;
    ++probe->wait;*ended=1;*pc=0;
    return GH_R100_SCRIPT_OK;
}

static gh_r100_script_status successor_end(void *context,gh_soft_event_end *state,uint32_t *pc)
{
    successor_probe *probe=context;
    if(!state||probe->wait!=1||probe->end)return GH_R100_SCRIPT_ARGUMENT;
    ++probe->end;*pc=0;
    return GH_R100_SCRIPT_OK;
}

static gh_r100_script_status successor_pose(void *context,const uint32_t xyz[3],
    const uint32_t euler[3],uint32_t *pc)
{
    successor_probe *probe=context;
    const uint32_t expected_xyz[3]={0x40370a3d,0,0xc27bae14};
    const uint32_t expected_euler[3]={0,0xc0400000,0};
    if(probe->end!=1||probe->pose||memcmp(xyz,expected_xyz,12)||memcmp(euler,expected_euler,12))
        return GH_R100_SCRIPT_ARGUMENT;
    if(gh_title_player_set_script_pose_0012ce60(probe->player,NULL,xyz,euler)){
        *pc=0x12ce60;
        return GH_R100_SCRIPT_UNSUPPORTED;
    }
    ++probe->pose;*pc=0;
    return GH_R100_SCRIPT_OK;
}

static gh_r100_script_status battle_checkpoint(void *context,uint32_t *frontier)
{
    ++*(unsigned *)context;
    *frontier=0;
    return GH_R100_SCRIPT_OK;
}
typedef struct {
    unsigned calls,camera_calls;
    gh_room_camera_bindings camera;
} devil_probe;

static gh_r100_script_status devil_camera(void *context,gh_room_camera_start *state,
    const char *name,uint32_t *frontier)
{
    devil_probe *probe=context;
    if(probe->calls!=3||strcmp(name,"A07"))return GH_R100_SCRIPT_CALLEE;
    ++probe->camera_calls;
    int started=0;
    gh_camera_status status=gh_game_room_camera_start_002c3ed8(state,&probe->camera,name,&started,frontier);
    return !status&&started?GH_R100_SCRIPT_OK:GH_R100_SCRIPT_CALLEE;
}
static gh_r100_script_status devil_soft(void *context,gh_soft_event_start *start,
    unsigned kind,uint32_t *frontier)
{
    if(!start||kind)return GH_R100_SCRIPT_ARGUMENT;
    ++((devil_probe *)context)->calls;
    *frontier=0;
    return GH_R100_SCRIPT_OK;
}
static gh_r100_script_status devil_end(void *context,gh_soft_event_end *end,uint32_t *frontier)
{
    if(!end)return GH_R100_SCRIPT_ARGUMENT;
    ++((devil_probe *)context)->calls;
    *frontier=0;
    return GH_R100_SCRIPT_OK;
}
/* Tail protocol controls: these callbacks inspect ordering only. They
 * do not certify native camera playback, sound or effect emission. */
typedef struct {
  unsigned wait, end, effect, unexpected;
} roof_tail_probe;
static gh_r100_script_status roof_tail_wait(void *context, int *ended, uint32_t *pc)
{
  roof_tail_probe *p = context;
  if (!ended || !pc || p->end || p->effect)
    return GH_R100_SCRIPT_ARGUMENT;
  ++p->wait;
  *ended = p->wait >= 2;
  *pc = 0;
  return GH_R100_SCRIPT_OK;
}
static gh_r100_script_status roof_tail_end(void *context, gh_soft_event_end *call, uint32_t *pc)
{
  roof_tail_probe *p = context;
  if (!call || !pc || p->wait != 2 || p->end || p->effect)
    return GH_R100_SCRIPT_ARGUMENT;
  ++p->end;
  *pc = 0;
  return GH_R100_SCRIPT_OK;
}
static gh_r100_script_status roof_tail_effect(void *context, gh_effect_create_call *call, uint32_t bank,
                                              uint32_t index, uint32_t *pc)
{
  roof_tail_probe *p = context;
  if (!call || !pc || bank != 1 || index != 8 || p->wait != 2 || p->end != 1 || p->effect) {
    ++p->unexpected;
    return GH_R100_SCRIPT_ARGUMENT;
  }
  ++p->effect;
  *pc = 0;
  return GH_R100_SCRIPT_OK;
}
static gh_r100_script_status roof_tail_sound(void *context, int16_t program, uint32_t *pc)
{
  (void)program;
  roof_tail_probe *p = context;
  ++p->unexpected;
  *pc = 0x2cb8a0;
  return GH_R100_SCRIPT_UNSUPPORTED;
}
static gh_r100_script_status roof_tail_break(void *context, const gh_r100_om_view *object, uint32_t *pc)
{
  (void)object;
  roof_tail_probe *p = context;
  ++p->unexpected;
  *pc = 0x1c3b98;
  return GH_R100_SCRIPT_UNSUPPORTED;
}
#include "r100_west_pair_fixture.inc"
#include "r100_at8_pursuit_fixture.inc"

#include "r103_roulette_command7_fixture.inc"
#include "md4_hand_weapon_fixture.inc"

int main(int argc,char **argv)
{
    CHECK(argc==2);
    gh_disc *disc;
    CHECK(!gh_disc_open(argv[1],&disc));
    size_t room_size,model_size,language_size;
    uint8_t *room_data=load(disc,"st1/r100.dat",&room_size);
    uint8_t *model_data=load(disc,"em/em02.dat",&model_size);
    uint8_t *language_data=load(disc,"etc/core_usa.bin",&language_size);
    CHECK(room_data&&model_data&&language_data);
    gh_bundle room_bundle,language;
    gh_bundle_entry ems,idd;
    CHECK(!gh_bundle_open(room_data,room_size,&room_bundle)&&!gh_bundle_find(&room_bundle,"EMS",0,&ems));
    CHECK(!gh_bundle_open(language_data,language_size,&language)&&!gh_id_find_language_data(&language,&idd));
    size_t elf_size=(size_t)gh_disc_boot_elf_size(disc);
    uint8_t *elf=malloc(elf_size);
    CHECK(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_size));
    /* Read the two resource loads at every original switch target. The
     * linked 265 case first reads +744; the final pair has no delay slot. */
    for(unsigned group=0;group<3;group++){
        const uint8_t *table=gh_elf_file_span(elf,elf_size,0x434670+group*0x200,125*4);
        CHECK(table);
        for(unsigned i=0;i<125;i++){
            const unsigned pc=word(table+i*4);
            CHECK(pc>=0x211394&&pc<=0x211960&&!(pc&3));
            const uint8_t *code=gh_elf_file_span(elf,elf_size,pc,16);
            CHECK(code&&word(code)==0x8e420304);
            const unsigned a=word(code+(pc==0x211454||pc==0x2118b0?8:4));
            const unsigned b=word(code+(pc==0x211504||pc==0x211960?8:12));
            const unsigned row=gh_enemy_home_row(0x202+i,group!=0,group==1,0);
            CHECK(a==0x8c430000u+row&&b==0x8c440004u+row);
            CHECK(gh_enemy_home_row(0x202+i,group!=0,group==1,1)==(group?0x454:0x44c));
        }
    }
    CHECK(gh_enemy_home_row(0x200,0,0,0)==0x98&&gh_enemy_home_row(0x27f,1,1,0)==0xb0);
    puts("PASS original 2112F0: 375 ELF idle and signed turn pairs, attachment overrides and both bounds");
    /* 435F60 routes all dependencies through three original continuations.
     * Unknown targets stop. Dependencies outside the unsigned table use
     * the default attack check even without a mapped table. */
    unsigned returns = 0, timed = 0, ordinary = 0;
    for (unsigned i = 0; i < 102; ++i) {
      const gh_sidestep_exit next = gh_sidestep_after_root(elf, elf_size, 0x214u + i);
      returns += next == GH_STEP_RETURN;
      timed += next == GH_STEP_TIMED;
      ordinary += next == GH_STEP_ATTACK;
    }
    CHECK(returns == 19 && timed == 1 && ordinary == 82);
    CHECK(gh_sidestep_after_root(elf, elf_size, 0x279) == GH_STEP_TIMED &&
          gh_sidestep_after_root(elf, elf_size, 0x21a) == GH_STEP_RETURN &&
          gh_sidestep_after_root(elf, elf_size, 0x256) == GH_STEP_ATTACK &&
          gh_sidestep_after_root(NULL, 0, 0x213) == GH_STEP_ATTACK &&
          gh_sidestep_after_root(NULL, 0, 0x27a) == GH_STEP_ATTACK &&
          gh_sidestep_after_root(NULL, 0, 0x214) == GH_STEP_INVALID);
    const uint8_t *branch = gh_elf_file_span(elf, elf_size, 0x435f60, 4);
    uint8_t *patched = malloc(elf_size);
    CHECK(branch && patched);
    memcpy(patched, elf, elf_size);
    const size_t branch_offset = (size_t)(branch - (const uint8_t *)elf);
    memcpy(patched + branch_offset, &(uint32_t){0x214c94}, 4);
    CHECK(gh_sidestep_after_root(patched, elf_size, 0x214) == GH_STEP_ATTACK &&
          gh_sidestep_after_root(elf, elf_size, 0x214) == GH_STEP_RETURN);
    memset(patched + branch_offset, 0, 4);
    CHECK(gh_sidestep_after_root(patched, elf_size, 0x214) == GH_STEP_INVALID);
    free(patched);
    for (unsigned heat = 1; heat <= 5; ++heat) {
      const unsigned limit[] = {0, 1, 2, 3, 3, 100};
      CHECK(gh_sidestep_attack_open(heat, limit[heat] - 1) && !gh_sidestep_attack_open(heat, limit[heat]) &&
            !gh_sidestep_attack_open(heat, UINT32_MAX));
    }
    const uint8_t *sidesteps=gh_elf_file_span(elf,elf_size,0x435d60,125*4);
    CHECK(sidesteps);
    for(unsigned i=0;i<125;i++){
        const unsigned pc=word(sidesteps+i*4);
        CHECK(pc>=0x21487c&&pc<=0x214b74&&!(pc&3));
        const uint8_t *code=gh_elf_file_span(elf,elf_size,pc,40);
        CHECK(code);
        for(unsigned alt=0;alt<2;alt++){
            const unsigned row=gh_enemy_sidestep_row(0x202+i,alt,0);
            CHECK(word(code+(alt?8:24))==0x8c440000u+row&&
                  word(code+(alt?20:pc==0x214b74?32:36))==0x8c430004u+row);
            CHECK(gh_enemy_sidestep_row(0x202+i,alt,1)==(alt?0x46c:0x464));
        }
    }
    CHECK(gh_enemy_sidestep_row(0x201,0,0)==0xcc&&gh_enemy_sidestep_row(0x27f,1,0)==0xd4);
    puts("PASS original 2147D0: both columns at 125 ELF targets, attachment precedence and bounds");
    const uint8_t *partners=gh_elf_file_span(elf,elf_size,0x439090,112*4);
    CHECK(partners);
    for(unsigned i=0;i<112;i++){
        const unsigned pc=word(partners+i*4);
        CHECK(pc==0x231214||pc==0x231224||pc==0x231234);
        const uint8_t *code=gh_elf_file_span(elf,elf_size,pc,16);
        const unsigned row=gh_enemy_partner_row(0x20a+i);
        CHECK(code&&word(code)==0x8e220304&&word(code+4)==0x8c430000u+row&&
            word(code+(pc==0x231234?8:12))==0x8c440004u+row);
    }
    CHECK(gh_enemy_partner_row(0x209)==0x1c0&&gh_enemy_partner_row(0x27a)==0x1c0);
    puts("PASS original 2311A8: all 112 ELF targets and lower and upper defaults");

    gh_heap *heap;
    gh_room_pools pools={0};
    gh_game_init_state *init=calloc(1,sizeof(*init));
    gh_id_state *id=calloc(1,sizeof(*id));
    CHECK(init&&id&&!gh_heap_create(64*1024*1024,&heap));
    CHECK(!gh_game_room_pools_initialize_002a5d80(&pools,&room_bundle,heap));
    gh_game_init_state_initialize(init);
    uint32_t frontier;
    CHECK(!gh_hitarea_objects_construct_001fde00(init,&frontier));
    gh_boot_work work={.room=0x100,.phase569=2,.canonical_rate574=1};
    /* Original Work bit disables enemy SE in this CPU-only fixture. */
    memcpy((uint8_t *)&work+0x5e4,&(uint32_t){0x20000000},4);
    uint8_t save_bytes[GH_CORE_SAVE_BYTES],game_state=0;
    gh_core_save_view save={save_bytes,sizeof(save_bytes)};
    float rate=1;
    CHECK(!gh_core_save_system_init(save)&&!gh_game_init_002a5b18(init,&work,&game_state,&rate,save));
    gh_id_runtime *runtime;
    gh_game_cockpit *cockpit;
    CHECK(!gh_id_system_init_002acc70(id,&idd)&&!gh_id_runtime_create(id,1,&runtime));
    CHECK(!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST));
    CHECK(!gh_game_cockpit_create(runtime,id,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save));

    gh_game_math_globals math={0};
    gh_motion_ik_globals ik={0};
    gh_camera_envelope camera={0};
    gh_enemy_node_names names={0};
    CHECK(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
    CHECK(!gh_motion_ik_globals_from_elf(&ik,elf,elf_size)&&!gh_game_camera_envelope_from_elf(&camera,elf,elf_size,&frontier));
    CHECK(!gh_enemy_node_names_from_elf(&names,elf,elf_size));
    gh_game_world_light light={0};
    gh_game_scene_tables actors={0};
    gh_collision_scroll_mutation scroll={0};
    gh_collision_pairs pairs={0};
    gh_game_collision_solids solids={0};
    CHECK(!gh_game_world_light_construct_002d6d80(&light)&&!gh_game_world_light_initialize_with_heap_002d6f40(&light,&room_bundle,heap));
    CHECK(!gh_scene_actors_0012e670(&actors,&room_bundle));
    CHECK(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
    gh_game_collision_solids_reset_00134690(&solids);

    gh_stage_slots global_slots={0},room_slots={0};
    gh_game_objects *global,*room_objects;
    int pinned;
    CHECK(!gh_game_objects_create(&global_slots,0,&global)&&!gh_game_objects_create(&room_slots,1,&room_objects));
    CHECK(!gh_stage_slots_reset(&global_slots,heap)&&!gh_stage_slots_reset(&room_slots,heap));
    CHECK(!gh_game_objects_add_pinned_001fece0(room_objects,0x202,model_data,model_size,&pinned)&&pinned);
    CHECK(!gh_game_objects_set_file_extent(room_objects,0x202,model_data,model_size));
    gh_game_prepare prepare={0};
    gh_room_state room;
    uint8_t stop=1,scenario=0,serial=255;
    gh_em_scene_placements em={.stop_flag=&stop};
    int loaded;
    CHECK(!gh_game_prepare_002a5d40(&prepare,save,0x100,&game_state)&&!gh_room_state_select_002bebc8(&prepare,0x100,0,&room));
    CHECK(!gh_em_scene_load_native_00294b98(&em,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);

    gh_em_resource_bindings resource_bindings={
        .em=&em,.room=&room,.room_objects=room_objects,.work=&work,.scenario14=&scenario
    };
    size_t weapon_extent;
    uint8_t *weapon_data=load(disc,"om/om63.dat",&weapon_extent);
    CHECK(weapon_data);
    size_t weapon361_extent,weapon362_extent;
    uint8_t *weapon361=load(disc,"om/om61.dat",&weapon361_extent);
    uint8_t *weapon362=load(disc,"om/om62.dat",&weapon362_extent);
    CHECK(weapon361&&weapon362);
    CHECK(!gh_game_objects_add_pinned_001fece0(global,0x361,weapon361,weapon361_extent,&pinned)&&pinned);
    CHECK(!gh_game_objects_add_pinned_001fece0(global,0x362,weapon362,weapon362_extent,&pinned)&&pinned);
    CHECK(!gh_game_objects_add_pinned_001fece0(global,0x363,weapon_data,weapon_extent,&pinned)&&pinned);
    gh_enemy2a2_node_names heavy_names={0};
    gh_enemy_ems_bindings bindings={.actor={
        .entry={.boot_elf=elf,.boot_elf_bytes=elf_size,.init=init,.pools=&pools,.global_objects=global,
            .room_objects=room_objects,.work=&work,.room_heap=heap,.packet_heap=heap,
            .fog_rgb=light.scalar+4,.save=save,.scenario14=&scenario,.factory_serial=&serial,
            .policy=GH_STATIC_BINARY32_REFERENCE},
        .cockpit=cockpit,.ik=&ik,.actors=&actors,.atan_coeff=camera.atan_coeff,
        .canonical_rate=&work.canonical_rate574,.solids=&solids,.default_heap=heap,.node_names=&names,
        .shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE},
        .numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,.weapon_scroll=&scroll
    },.names_2a2=&heavy_names};
    gh_enemy_ems *owner=NULL;
    gh_em_resource_prefix prefix={0};
    int detail;
    CHECK(!gh_em_resources_00294ca0(&prefix,&resource_bindings)&&prefix.stage==9&&stop==0);
    CHECK(!gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&bindings,&frontier,&detail)&&!owner&&serial==255);

    size_t heavy_size,aux_size;
    uint8_t *heavy=load(disc,"em/ema2.dat",&heavy_size);
    uint8_t *aux=load(disc,"em/em20.dat",&aux_size);
    CHECK(heavy&&aux);
    CHECK(!gh_game_objects_add_pinned_001fece0(room_objects,0x2a2,heavy,heavy_size,&pinned)&&pinned);
    CHECK(!gh_game_objects_set_file_extent(room_objects,0x2a2,heavy,heavy_size));
    CHECK(!gh_game_objects_add_pinned_001fece0(room_objects,0x220,aux,aux_size,&pinned)&&pinned);
    CHECK(!gh_game_objects_set_file_extent(room_objects,0x220,aux,aux_size));

    prefix=(gh_em_resource_prefix){0};
    CHECK(gh_em_resources_00294ca0(&prefix,&resource_bindings)==GH_PLACE_UNSUPPORTED);
    CHECK(prefix.stage==5&&prefix.prefix_complete&&prefix.spawn_cursor==0&&prefix.frontier==0x2905d0);
    const size_t baseline=gh_heap_used(heap);
    CHECK(!fesetround(FE_TOWARDZERO));
    CHECK(gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&bindings,&frontier,&detail)==GH_PLACE_UNSUPPORTED);
    CHECK(frontier==0x14b730&&prefix.spawn_cursor==5&&serial==4);
    CHECK(word(init->enemies+0x508)==5&&solids.unit_count==5);
    CHECK(!gh_enemy2a2_node_names_from_elf(&heavy_names,elf,elf_size));
    /* A saved-health write while the initializer is suspended must be read
     * by the original caller after its virtual call returns. */
    memcpy(room.active+12+5*24+22,&(int16_t){11},2);
    CHECK(gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&bindings,&frontier,&detail)==GH_PLACE_BOUNDS);
    CHECK(frontier==0x31ccf0&&prefix.spawn_cursor==13&&serial==9);
    const gh_room_vector *paused_registry;
    CHECK(!gh_room_registry_view(&pools,0x754c58,&paused_registry)&&paused_registry->count==10);
    uint32_t pending_weapon=word((uint8_t*)paused_registry->allocation.pointer+9*4);
    CHECK(!gh_enemy_ems_held_weapon(owner,0,pending_weapon));
    CHECK(!gh_game_objects_set_file_extent(global,0x361,weapon361,weapon361_extent));
    CHECK(!gh_game_objects_set_file_extent(global,0x362,weapon362,weapon362_extent));
    CHECK(!gh_game_objects_set_file_extent(global,0x363,weapon_data,weapon_extent));
    gh_scene_placement_status completion=gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&bindings,&frontier,&detail);
    if(completion)fprintf(stderr,"actual stop %08x detail %d row %u\n",frontier,detail,prefix.spawn_cursor);
    CHECK(!completion&&prefix.stage==9&&!frontier&&!detail&&prefix.spawn_cursor==room.active[8]&&owner&&serial==11);
    CHECK(word(init->enemies+0x508)==11&&word(init->enemies+0x50c)==1&&solids.unit_count==11);
    const unsigned numbers[]={0,3,4,5,6,8,10,11,18};
    const gh_room_vector *v;
    CHECK(!gh_room_registry_view(&pools,0x754c58,&v)&&v->count==12);
    for(unsigned i=0;i<9;i++){
        uint32_t handle=word((uint8_t*)v->allocation.pointer+i*4);
        gh_game_title_player *object=gh_enemy_ems_lookup(owner,handle);
        if(!object||object!=init->enemy_actors[i]||object->view.bytes[0x640]!=numbers[i]) fprintf(stderr,"slot %u handle %u actor %p expected %p stamp %u expected %u\n",i,handle,(void*)object,init->enemy_actors[i],object?object->view.bytes[0x640]:255,numbers[i]);
        CHECK(object&&object==init->enemy_actors[i]&&object->view.bytes[0x640]==numbers[i]);
    }
    gh_enemy_ems_live first_live,second_live,heavy_live;
    uint32_t first_handle=word((uint8_t*)v->allocation.pointer);
    uint32_t next_handle=word((uint8_t*)v->allocation.pointer+4);
    CHECK(!gh_enemy_ems_live_at(owner,first_handle,&first_live)&&first_live.actor==init->enemy_actors[0]&&
        first_live.enemy202&&first_live.model==&first_live.enemy202->entry.initialize.model.model&&
        first_live.move202&&first_live.physical_row==0&&first_live.shadow);
    CHECK(!gh_enemy_ems_live_at(owner,next_handle,&second_live)&&second_live.actor==init->enemy_actors[1]&&
        second_live.move202&&second_live.move202!=first_live.move202&&second_live.physical_row==2);
    CHECK(!gh_enemy_ems_live_at(owner,word((uint8_t*)v->allocation.pointer+4*4),&heavy_live)&&
        heavy_live.actor==init->enemy_actors[4]&&heavy_live.model&&heavy_live.shadow&&!heavy_live.move202);
    CHECK(gh_enemy_actor_from_entry(&first_live.enemy202->entry) == first_live.enemy202);
    CHECK(gh_enemy_actor_motion_owner(first_live.model) == first_live.enemy202);
    CHECK(!gh_enemy_actor_from_entry(NULL) && !gh_enemy_actor_motion_owner(NULL));
    /* Same registered cEm00 path as both R103 bosses and the ordinary fighter. */
    CHECK(!check_registered_roulette(owner, init, &work, elf, elf_size, 0));
    uint32_t reverse=0;
    CHECK(!gh_enemy_ems_handle_for_actor(owner,heavy_live.actor,&reverse)&&
        reverse==word((uint8_t*)v->allocation.pointer+4*4));
    gh_game_title_player copy=*heavy_live.actor;
    CHECK(!gh_enemy_ems_handle_for_actor(owner,&copy,&reverse)&&!reverse);
    const unsigned appearance5_rows[]={6,7,8};
    const uint32_t appearance5_flags[]={0x48800000,0x04000000,0x04000000};
    gh_object_view model_source;
    CHECK(!gh_game_objects_find(room_objects,0x202,&model_source));
    for(unsigned i=0;i<3;i++){
        gh_enemy_request request;
        int eligible;
        int16_t saved;
        CHECK(!gh_enemy_request_from_room_00294ca0(&room,appearance5_rows[i],
            bindings.actor.numeric_policy,&request,&eligible,&saved,&frontier)&&eligible);
        gh_enemy_initial_motion_selection motion;
        CHECK(!gh_enemy202_appearance5_select_00203b3c(&request,&model_source,&motion));
        CHECK(motion.motion_offset==word(model_data+0x3fc)&&motion.sequence_offset==word(model_data+0x400));
        CHECK(motion.substate==1&&motion.phase_detail==3);
        gh_game_title_player *object=init->enemy_actors[i+5];
        const uint8_t *p=object->view.bytes;
        CHECK(!memcmp(p+0x1630,request.position_xyz,12)&&word(p+0x1640)==request.yaw_bits);
        CHECK(word(p+0x1644)==appearance5_flags[i]&&word(p+0x564)==(i==2?0x203:0x200));
        CHECK(word(p+0x2f4)==0x03000100&&p[0x548]==74);
        CHECK((word(p+0x16d0)&0x200u)==(i==0?0x200u:0));
    }
    gh_enemy_request wrong={.object_kind=0x202,.dependency_kind=0x200,.appearance=5,.entry_number=8,.flags=0x04000000};
    gh_enemy_initial_motion_selection untouched={.motion_offset=42,.phase_detail=99};
    CHECK(gh_enemy202_appearance5_select_00203b3c(&wrong,&model_source,&untouched)==GH_ACTOR_MODEL_UNSUPPORTED);
    CHECK(untouched.motion_offset==42&&untouched.phase_detail==99);
    gh_game_title_player *heavy_actor=NULL,*missing=NULL;
    CHECK(!gh_enemy_manager_get_00290868(init,6,&heavy_actor)&&heavy_actor==init->enemy_actors[4]);
    CHECK((word(heavy_actor->view.bytes+0x548)>>16)==11);
    CHECK(!gh_enemy_manager_get_00290868(init,14,&missing)&&!missing);
    CHECK(!gh_enemy_manager_get_00290868(init,255,&missing)&&!missing);
    const float escape[]={8.13f,.13f,19.06f,2.0f};
    uint32_t w=word(heavy_actor->view.bytes+0x159c);
    CHECK(!gh_enemy2a2_set_escape_position_00289038(heavy_actor,escape));
    CHECK(!memcmp(heavy_actor->view.bytes+0x1590,escape,12)&&word(heavy_actor->view.bytes+0x159c)==w);
    CHECK(gh_enemy2a2_set_escape_position_00289038(init->enemy_actors[0],escape)==GH_ACTOR_MOTION_UNSUPPORTED);
    gh_enemy_request residual;
    int eligible;
    int16_t saved;
    CHECK(!gh_enemy_request_from_room_00294ca0(&room,13,bindings.actor.numeric_policy,&residual,&eligible,&saved,&frontier));
    CHECK(eligible&&residual.entry_number==18&&residual.object_kind==0x202&&residual.dependency_kind==0x202&&residual.appearance==9);
    CHECK(residual.flags==0x14000004&&residual.dependency_flags==0);
    gh_enemy_initial_motion_selection appearance9;
    CHECK(!gh_enemy202_appearance9_select_0020393c(&residual,&model_source,&appearance9));
    CHECK(appearance9.motion_offset==word(model_data+0x648)&&appearance9.sequence_offset==word(model_data+0x64c));
    CHECK(appearance9.substate==1&&!appearance9.phase_detail);
    gh_game_title_player *paused=NULL;
    CHECK(!gh_enemy_manager_get_00290868(init,18,&paused)&&paused==init->enemy_actors[8]);
    const uint8_t *paused_bytes=paused->view.bytes;
    CHECK(word(paused_bytes+0x2f4)==0x00000100&&word(paused_bytes+0x1644)==residual.flags);
    uint8_t *runner=paused->view.bytes;
    uint8_t old_goto[24];
    memcpy(old_goto,runner+0x16b0,sizeof(old_goto));
    const uint32_t old_runner_state=word(runner+0x2f4);
    const float authored_goto[]={3.75f,-1.0f,7.5f};
    CHECK(!gh_enemy_ems_set_stamp_goto_timed_00295f80(owner,init,18,authored_goto,12,1,0x41f00000,&frontier)&&!frontier);
    CHECK(!memcmp(runner+0x16b0,authored_goto,sizeof(authored_goto))&&word(runner+0x16c0)==0x41f00000&&
          word(runner+0x16c4)==12&&word(runner+0x2f4)==0x1300);
    int goto_done;
    CHECK(!gh_enemy_ems_check_stamp_goto_00296018(init,18,&goto_done)&&!goto_done);
    memset(runner+0x16c0,0,4);
    CHECK(!gh_enemy_ems_check_stamp_goto_00296018(init,18,&goto_done)&&goto_done);
    CHECK(!gh_enemy_ems_check_stamp_goto_00296018(init,0xff,&goto_done)&&!goto_done);
    memcpy(runner+0x16b0,old_goto,sizeof(old_goto));
    memcpy(runner+0x2f4,&old_runner_state,4);
    CHECK(!memcmp(paused_bytes+0x1630,residual.position_xyz,12)&&word(paused_bytes+0x1640)==residual.yaw_bits);
    uint32_t armed_handle=word((uint8_t*)v->allocation.pointer+8*4);
    uint32_t weapon_handle=word((uint8_t*)v->allocation.pointer+9*4);
    CHECK(gh_enemy_ems_lookup(owner,armed_handle)==paused);
    const gh_enemy_weapon_init *held=gh_enemy_ems_held_weapon(owner,armed_handle,weapon_handle);
    CHECK(held&&weapon_handle==pending_weapon);
    gh_enemy_ems_live weapon_live;
    CHECK(!gh_enemy_ems_live_at(owner,weapon_handle,&weapon_live)&&weapon_live.held_weapon&&
        weapon_live.physical_row==13&&weapon_live.actor==&held->weapon->object&&
        weapon_live.model==&held->model&&!weapon_live.move202&&!weapon_live.shadow);
    uint32_t heavy_handle=word((uint8_t*)v->allocation.pointer+4*4);
    CHECK(!gh_enemy_ems_live_at(owner,heavy_handle,&heavy_live)&&heavy_live.enemy2a2&&heavy_live.actor==heavy_actor);
    CHECK(weapon_live.weapon==held);
    gh_enemy_other_move heavy_move={0},weapon_move={0};
    _Alignas(16) uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};
    gh_title_player_view player;
    CHECK(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
    gh_title_player_view *target=&player;
    work.canonical_rate574=1.0f;
    CHECK(gh_enemy2a2_move_002856c0(&heavy_move,heavy_live.enemy2a2,target)==GH_ACTOR_MOTION_UNSUPPORTED);
    CHECK(heavy_move.frontier==0x291010&&heavy_move.stage==4&&!heavy_move.original_returned);
    CHECK(word(heavy_actor->view.bytes+0x618)!=0);
    CHECK(gh_enemy2a2_move_002856c0(&heavy_move,heavy_live.enemy2a2,target)==GH_ACTOR_MOTION_UNSUPPORTED&&heavy_move.stage==4);
    gh_player_target_bindings targets={.pools=&pools,.player=target,.resolve=resolve_target,
        .context=owner,.elf=elf,.elf_bytes=elf_size};
    CHECK(!gh_enemy_other_move_bind_targets(&heavy_move,&targets));
    CHECK(gh_enemy2a2_move_002856c0(&heavy_move,heavy_live.enemy2a2,target)==GH_ACTOR_MOTION_UNSUPPORTED);
    CHECK(heavy_move.frontier==0x2866f8&&heavy_move.stage==5&&!heavy_move.original_returned);
    CHECK(word(heavy_actor->view.bytes+0x15c0)==0x43160000u);
    CHECK(!memcmp(first_live.actor->view.bytes+0x1680,first_live.actor->view.alias_f0,12));
    CHECK(gh_enemy363_move_001c9860(&weapon_move,weapon_live.weapon,NULL,NULL)==GH_ACTOR_MOTION_UNSUPPORTED);
    CHECK(weapon_move.frontier==0x306200&&weapon_move.stage==5&&!weapon_move.original_returned);
    CHECK(held->weapon->object.view.bytes[0x531]==0xff&&!held->weapon->object.view.bytes[0x2f6]);
    CHECK(word(held->hit[1].bytes+0x4c)==0&&word(held->weapon->object.view.bytes+0x5a8)==0x3f800000u);
    CHECK(gh_enemy363_move_001c9860(&weapon_move,weapon_live.weapon,NULL,NULL)==GH_ACTOR_MOTION_UNSUPPORTED&&weapon_move.stage==5);
    /* Supply the real 306200 consumer over buffers initialized from the ISO. */
    size_t core_bytes;
    uint8_t *core=load(disc,"etc/core.dat",&core_bytes);
    uint8_t *esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);
    gh_game_effects *effects=calloc(1,sizeof(*effects));
    CHECK(core&&esp&&emitters&&effects);
    CHECK(!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,core_bytes,&room_bundle));
    gh_effect_release_bindings effect_bindings={.effects=effects,.esp=esp,.esp_bytes=0x100180,
        .emitters=emitters,.emitter_bytes=0x26060};
    gh_object_opacity_environment opacity={.init=init,.current_player=target,.player_binding_known=1};
    CHECK(!gh_enemy_other_move_bind_2a2_services(&heavy_move,&opacity,release_effect,&effect_bindings,NULL,NULL));
    CHECK(!gh_enemy2a2_move_002856c0(&heavy_move,heavy_live.enemy2a2,target));
    CHECK(heavy_move.original_returned&&!heavy_move.frontier&&heavy_move.stage==20);
    const uint8_t *heavy_raw=heavy_actor->view.bytes;
    CHECK(heavy_raw[0x2f6]==1&&word(heavy_raw+0x430)==0x3f800000u&&(word(heavy_raw+0x15b0)&2u));
    CHECK(!memcmp(heavy_raw+0x490,heavy_actor->view.alias_f0,12));
    CHECK(!gh_enemy2a2_move_002856c0(&heavy_move,heavy_live.enemy2a2,target)&&word(heavy_raw+0x430)==0x3f800000u);
    gh_enemy_other_move next_heavy={0};
    CHECK(!gh_enemy_other_move_bind_targets(&next_heavy,&targets));
    CHECK(!gh_enemy_other_move_bind_2a2_services(&next_heavy,&opacity,release_effect,&effect_bindings,NULL,NULL));
    memset(heavy_actor->view.bytes+0x15bc,0,4);
    gh_game_mt expected_timer_random=init->random;
    uint32_t timer_word,timer_bits;
    CHECK(!gh_game_mt_next_0030f348(&expected_timer_random,&timer_word));
    CHECK(!gh_enemy2a2_mt_timer_reference(timer_word,bindings.actor.numeric_policy,&timer_bits));
    gh_actor_motion_status timer_status=gh_enemy2a2_move_002856c0(&next_heavy,heavy_live.enemy2a2,target);
    CHECK(word(heavy_raw+0x15bc)==timer_bits&&next_heavy.timer_word==timer_word);
    CHECK(!memcmp(&init->random,&expected_timer_random,sizeof(init->random)));
    if(next_heavy.nearby){
        CHECK(timer_status==GH_ACTOR_MOTION_UNSUPPORTED&&next_heavy.frontier==0x2cba48);
        CHECK(next_heavy.sound_request.bank==1&&next_heavy.sound_request.program==0x5a);
        CHECK(gh_enemy2a2_move_002856c0(&next_heavy,heavy_live.enemy2a2,target)==timer_status);
        CHECK(!memcmp(&init->random,&expected_timer_random,sizeof(init->random)));
    }else CHECK(!timer_status&&next_heavy.original_returned);
    CHECK(word(heavy_raw+0x430)==0x40000000u);
    CHECK(!gh_enemy363_move_001c9860(&weapon_move,weapon_live.weapon,release_effect,&effect_bindings));
    CHECK(weapon_move.original_returned&&!weapon_move.frontier&&held->weapon->object.view.bytes[0x2f6]==1);
    CHECK(!memcmp(held->weapon->object.view.bytes+0x490,held->weapon->object.view.alias_f0,12));
    CHECK(!memcmp(held->weapon->object.view.bytes+0x5d0,held->weapon->object.view.bytes+0x100,12));
    gh_enemy_other_move next_weapon={0};
    CHECK(!gh_enemy363_move_001c9860(&next_weapon,weapon_live.weapon,release_effect,&effect_bindings));
    CHECK(next_weapon.original_returned&&!next_weapon.frontier&&held->weapon->object.view.bytes[0x2f6]==1);
    CHECK(held&&held->parent==&paused->view&&held->weapon->resource.bytes==weapon_data);
    CHECK(held->model.external_parent==held->parent_model&&held->parent_model->root.bytes==paused_bytes);
    CHECK(!word(paused_bytes+0x6ec)&&held->attach_stage==5&&held->hit_owned==3);
    CHECK(gh_enemy_ems_held_weapon(owner,0,weapon_handle)==held);
    CHECK(gh_enemy_ems_held_weapon(owner,armed_handle,0)==held);
    CHECK(!gh_enemy_ems_held_weapon(owner,armed_handle-1,weapon_handle));
    gh_game_mt random=init->random;
    CHECK(!gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&bindings,&frontier,&detail));
    CHECK(!frontier&&!detail&&serial==11&&!memcmp(&random,&init->random,sizeof(random)));
    CHECK(!gh_enemy_request_from_room_00294ca0(&room,14,bindings.actor.numeric_policy,&residual,&eligible,&saved,&frontier));
    CHECK(eligible&&residual.entry_number==19&&residual.object_kind==0x202&&
        residual.dependency_kind==0x203&&residual.appearance==0&&residual.flags==0x04000000);
    for(unsigned i=0;i<2;i++){
        CHECK(!gh_enemy_request_from_room_00294ca0(&room,14+i,bindings.actor.numeric_policy,
            &residual,&eligible,&saved,&frontier)&&eligible&&residual.entry_number==19+i);
        gh_enemy_initial_motion_selection selection;
        CHECK(!gh_enemy202_appearance0_select_0020393c(&residual,&model_source,&selection));
        size_t directory=i?0x98:0x648;
        CHECK(selection.motion_offset==word(model_data+directory)&&selection.sequence_offset==word(model_data+directory+4));
        gh_game_title_player *object=gh_enemy_ems_lookup(owner,word((uint8_t*)v->allocation.pointer+(10+i)*4));
        CHECK(object&&object==init->enemy_actors[9+i]&&object->view.bytes[0x640]==19+i);
        CHECK(word(object->view.bytes+0x2f4)==0x100&&object->view.bytes[0x548]==74);
    }
    /* Original BGM checks RoomSave death, not HP or the actor suspend bit.
     * The actual R100 opening roster has no special BGM override. */
    int32_t bgm_event;
    CHECK(!gh_bgm_enemy_override_002d0cd0(init,&room,&bgm_event)&&bgm_event==-2);
    CHECK(gh_bgm_enemy_override_002d0cd0(init,NULL,&bgm_event)==GH_BGM_UNSUPPORTED);
    gh_game_title_player *music_actors[]={init->enemy_actors[0],init->enemy_actors[1],init->enemy_actors[2]};
    const uint16_t music_kinds[]={0x220,0x223,0x209};
    uint8_t *music_rows[3];
    uint8_t saved_death[3];
    uint16_t saved_kind[3];
    for(unsigned i=0;i<3;i++){
        uint8_t *actor=music_actors[i]->view.bytes;
        uint16_t stamp;
        memcpy(&stamp,actor+0x640,2);
        unsigned j=0;
        while(j<room.active[8]&&room.active[12+j*24+0x13]!=stamp)++j;
        CHECK(j<room.active[8]);
        music_rows[i]=room.active+12+j*24;
        saved_death[i]=music_rows[i][0x14];
        music_rows[i][0x14]=0;
        memcpy(&saved_kind[i],actor+0x2fe,2);
        memcpy(actor+0x2fe,&music_kinds[i],2);
    }
    const int32_t music_priority[]={1,0x2e,0x1b};
    for(unsigned i=3;i;i--){
        CHECK(!gh_bgm_enemy_override_002d0cd0(init,&room,&bgm_event)&&bgm_event==music_priority[i-1]);
        music_rows[i-1][0x14]=1;
    }
    CHECK(!gh_bgm_enemy_override_002d0cd0(init,&room,&bgm_event)&&bgm_event==-2);
    for(unsigned i=0;i<3;i++){
        music_rows[i][0x14]=saved_death[i];
        memcpy(music_actors[i]->view.bytes+0x2fe,&saved_kind[i],2);
    }
    uint32_t flags250[12], flags5a0[12];
    for (unsigned i=0; i<12; ++i) {
        gh_game_title_player *object=i==11?weapon_live.actor:init->enemy_actors[i];
        CHECK(object && object->view.size>=0x5a4);
        flags250[i]=word(object->view.bytes+0x250)&~0x8000u;
        flags5a0[i]=word(object->view.bytes+0x5a0)&~8u;
        memcpy(object->view.bytes+0x250,&flags250[i],4);
        memcpy(object->view.bytes+0x5a0,&flags5a0[i],4);
    }
    CHECK(!gh_enemy_ems_set_suspend_002948e8(owner,init,1,&frontier)&&!frontier);
    for (unsigned i=0; i<12; ++i) {
        gh_game_title_player *object=i==11?weapon_live.actor:init->enemy_actors[i];
        CHECK(word(object->view.bytes+0x250)==(flags250[i]|0x8000u)&&
            word(object->view.bytes+0x5a0)==(flags5a0[i]|8u));
    }
    CHECK(!gh_enemy_ems_unsuspend_002948e8(owner,init,&frontier)&&!frontier);
    for (unsigned i=0; i<12; ++i) {
        gh_game_title_player *object=i==11?weapon_live.actor:init->enemy_actors[i];
        CHECK(word(object->view.bytes+0x250)==flags250[i]&&word(object->view.bytes+0x5a0)==flags5a0[i]);
    }
    /* Actual REL2490 with native Scenario fiber and the same eleven-actor EMS owner. */
    gh_scene_at_manager at={0};
    CHECK(!gh_scene_at_initialize_units_002c0f90(&at,&room_bundle,heap,0x100,1));
    gh_at_native_unit at1={0},at2={0},trigger={0},destinations[2]={{0}},unit;
    CHECK(!gh_scene_at_first_unit_002c30c0(&at,&unit));
    while(unit.bytes){
        uint16_t id;memcpy(&id,unit.bytes+0x36,2);
        if(id==1)at1=unit;
        if(id==2)at2=unit;
        if(id==3)trigger=unit;
        if(id==5||id==6)destinations[id-5]=unit;
        CHECK(!gh_scene_at_next_unit_002c30c8(&at,unit,&unit));
    }
    CHECK(at1.bytes&&at2.bytes&&trigger.bytes&&destinations[0].bytes&&destinations[1].bytes);
    uint32_t saved_count=4,flag=0x80000000u;
    memcpy(room.active+0x1610,&saved_count,4);
    flag|=word(trigger.bytes+0x50);
    memcpy(trigger.bytes+0x50,&flag,4);
    gh_r100_init room_runtime={0};
    CHECK(!gh_heap_allocate(heap,12,16,&room_runtime.work));
    room_runtime.heap=heap;
    /* The live counter task normally publishes both the count and work[5].
       This isolated scenario drives these two inputs itself. */
    uint8_t *counter_work = room_runtime.work.pointer;
    counter_work[5] = 0;
    room_runtime.known_work_bytes |= 15u | (1u << 5);
    uint32_t baseline_count=7;
    memcpy(room_runtime.work.pointer,&baseline_count,4);
    gh_task_record32 records[16]={0};
    for(unsigned i=0;i<16;i++)records[i].thread_id=-1;
    gh_task_manager task_manager={.records=records,.count=16,.capacity=16,.current_index=-1};
    gh_task_threads *scenario_threads;
    CHECK(!gh_task_threads_create(&task_manager,&scenario_threads));
    uint8_t scenario_bytes[0x114]={0};
    gh_r100_live_tasks tasks={0};
    gh_display_state display={0};
    gh_game_motion_camera motion_camera={0};
    CHECK(!gh_display_state_from_elf(&display,elf,elf_size));
    CHECK(!gh_display_static_initialize_002a48a8(&display,1,0xffff));
    CHECK(!gh_game_motion_camera_construct_00138be8(&motion_camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
    CHECK(init->camera.mode==1&&init->active_camera==&init->camera);
    const uint32_t prior_work_camera=word((uint8_t *)&work+0x5d8);
    watch_soft_probe soft_probe={.room=room.active,
        .camera={.room=room_bundle,.scenario={scenario_bytes,sizeof(scenario_bytes),&task_manager},
            .init=init,.motion=&motion_camera,.work=&work,
            .display={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,
                &display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE}}};
    const gh_r100_live_bindings live_b={.scenario={scenario_bytes,sizeof(scenario_bytes),&task_manager},
        .threads=scenario_threads,.room_init=&room_runtime,.room=&room,.at=&at,
        .init=init,.work=&work,.player=target,.enemies=&owner,.context=&soft_probe,
        .math=&math,.elf=elf,.elf_size=elf_size,.scene_tables=&actors,.start_soft_event=watch_soft,
        .set_room_camera=watch_camera};
    /* REL2920's real AT1 and original EMS stamps 19/20, with their canonical RoomSave rows. */
    uint8_t *watched_rows[2]={room.active+12+24*14,room.active+12+24*15};
    for(unsigned i=0;i<2;i++){
        gh_game_title_player *watched=NULL;
        CHECK(watched_rows[i][0x13]==19+i&&!watched_rows[i][0x14]);
        CHECK(!gh_enemy_manager_get_00290868(init,(uint8_t)(19+i),&watched)&&watched==init->enemy_actors[9+i]);
    }
    const uint32_t saved_at1_flags=word(at1.bytes+0x50), saved_room_flags=word(room.active+4);
    const uint32_t at1_hit=saved_at1_flags|0x80000000u;
    memcpy(at1.bytes+0x50,&at1_hit,4);
    CHECK(!gh_r100_live_register(&tasks,&live_b,0x2920,-1,&frontier));
    for(unsigned i=0;i<2;i++)CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status==GH_TASK_OK);
    CHECK(tasks.tasks[0].entered&&!tasks.tasks[0].finished&&!tasks.tasks[0].status&&!tasks.tasks[0].frontier);
    watched_rows[0][0x14]=1;
    CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status==GH_TASK_OK);
    CHECK(!tasks.tasks[0].finished&&!tasks.tasks[0].status&&!tasks.tasks[0].frontier);
    gh_game_title_player *stamp0=init->enemy_actors[0];
    CHECK(stamp0->view.original_kind4ac==0x42c7f0);
    float enemy_position[4],zero_position[4],saved_player_position[4];
    CHECK(!gh_r100_enemy_position_00295ab8(init,0,&math,enemy_position,&frontier)&&!frontier);
    CHECK(!memcmp(enemy_position,stamp0->view.alias_f0,16));
    CHECK(!gh_r100_enemy_position_00295ab8(init,UINT8_MAX,&math,zero_position,&frontier)&&!frontier);
    CHECK(!memcmp(zero_position,math.zero_vector,16));
    CHECK(gh_r100_enemy_position_00295ab8(init,UINT8_MAX,NULL,zero_position,&frontier)==GH_R100_SCRIPT_UNSUPPORTED&&frontier==0x295ab8);
    uint8_t *stamp0_save=room.active+12;
    CHECK(!stamp0_save[0x13]&&!stamp0_save[0x14]);
    const uint32_t saved_player_yaw=word(target->bytes+0x104), saved_stamp0_flags=word(stamp0->view.bytes+0x16d0);
    const uint32_t inactive_stamp0=saved_stamp0_flags&~2u, active_stamp0=saved_stamp0_flags|2u;
    memcpy(saved_player_position,target->alias_f0,16);
    memcpy(target->alias_f0,enemy_position,16);
    memcpy(target->bytes+0x104,&(uint32_t){0},4);
    memcpy(stamp0->view.bytes+0x16d0,&inactive_stamp0,4);

    watched_rows[1][0x14]=1;
    CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status==GH_TASK_OK);
    CHECK(!tasks.tasks[0].finished&&tasks.tasks[0].status==GH_R100_SCRIPT_UNSUPPORTED&&tasks.tasks[0].frontier==0x2cb8a0);
    CHECK(soft_probe.calls==1&&!soft_probe.kind&&soft_probe.state==&tasks.tasks[0].soft_start);
    CHECK(soft_probe.flags==(saved_room_flags|0x20000000u)&&word(room.active+4)==soft_probe.flags);
    CHECK(soft_probe.camera_calls==1&&tasks.tasks[0].camera_start.started&&scenario_bytes[0x111]==1);
    CHECK(init->camera.mode==4&&init->active_camera==&motion_camera.identity&&init->camera.previous==&init->camera);
    CHECK(motion_camera.motion.bytes==room_data+1437120&&motion_camera.motion.frames==60&&motion_camera.motion.count==8);
    CHECK(word((uint8_t *)&work+0x5d8)==(prior_work_camera|0x00200000u));
    CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status==GH_TASK_OK);
    CHECK(soft_probe.calls==1&&soft_probe.camera_calls==1&&word(motion_camera.camera.fields+0x3a8)==0x3f800000);
    CHECK(!gh_task_threads_cancel(scenario_threads,tasks.tasks[0].slot));

    /* The real scene camera consumer completes A00 after the original 60 samples. */
    int camera_ended=0;
    CHECK(!gh_game_room_camera_ended_002c4040(soft_probe.camera.scenario,&motion_camera,&camera_ended)&&!camera_ended);
    for(unsigned i=1;i<60;i++){
        CHECK(!gh_game_motion_camera_move_00138600(&motion_camera,init,&work,&soft_probe.camera.display,&frontier));
        CHECK(!gh_game_room_camera_ended_002c4040(soft_probe.camera.scenario,&motion_camera,&camera_ended));
        CHECK(camera_ended==(i==59));
    }
    CHECK(!scenario_bytes[0x111]&&!gh_game_camera_restore_00138d40(init)&&init->active_camera==&init->camera);
    memcpy((uint8_t *)&work+0x5d8,&prior_work_camera,4);

    for(unsigned i=0;i<2;i++){
        /* Active and dead stamp0 each consume the AT1 flag and exit without starting an event. */
        memcpy(stamp0->view.bytes+0x16d0,i?&inactive_stamp0:&active_stamp0,4);
        stamp0_save[0x14]=(uint8_t)i;
        memcpy(room.active+4,&saved_room_flags,4);
        tasks.tasks[0]=(gh_r100_live_task){0};
        CHECK(!gh_r100_live_register(&tasks,&live_b,0x2920,-1,&frontier));
        for(unsigned visit=0;visit<2;visit++)CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status==GH_TASK_OK);
        CHECK(tasks.tasks[0].finished&&!tasks.tasks[0].status&&!tasks.tasks[0].frontier);
        CHECK(soft_probe.calls==1&&word(room.active+4)==(saved_room_flags|0x20000000u));
        CHECK(!gh_task_threads_cancel(scenario_threads,tasks.tasks[0].slot));
    }
    stamp0_save[0x14]=0;
    memcpy(room.active+4,&saved_room_flags,4);
    memcpy(stamp0->view.bytes+0x16d0,&saved_stamp0_flags,4);
    memcpy(target->alias_f0,saved_player_position,16);
    memcpy(target->bytes+0x104,&saved_player_yaw,4);
    watched_rows[0][0x14]=watched_rows[1][0x14]=0;
    memcpy(at1.bytes+0x50,&saved_at1_flags,4);

    CHECK(!verify_west_pair(&live_b,&task_manager));
    CHECK(!verify_at8_pursuit(&live_b,&task_manager));

    /* REL2650 admits one surviving member of the actual AT2 group. */
    uint8_t *at2_rows[3]={room.active+12+24*2,room.active+12+24*3,room.active+12+24*4};
    for(unsigned i=0;i<3;i++){
        gh_game_title_player *watched=NULL;
        CHECK(at2_rows[i][0x13]==3+i&&!at2_rows[i][0x14]);
        CHECK(!gh_enemy_manager_get_00290868(init,(uint8_t)(3+i),&watched)&&watched==init->enemy_actors[1+i]);
    }
    const uint32_t saved_at2_flags=word(at2.bytes+0x50), at2_hit=saved_at2_flags|0x80000000u;
    memcpy(at2.bytes+0x50,&at2_hit,4);
    CHECK(!gh_r100_live_register(&tasks,&live_b,0x2650,-1,&frontier));
    for(unsigned i=0;i<2;i++)CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status==GH_TASK_OK);
    CHECK(tasks.tasks[1].entered&&!tasks.tasks[1].finished&&!tasks.tasks[1].status&&!tasks.tasks[1].frontier);
    at2_rows[0][0x14]=1;
    CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status==GH_TASK_OK);
    CHECK(!tasks.tasks[1].finished&&!tasks.tasks[1].status&&!tasks.tasks[1].frontier);
    at2_rows[1][0x14]=1;
    CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status==GH_TASK_OK);
    CHECK(!tasks.tasks[1].finished&&tasks.tasks[1].status==GH_R100_SCRIPT_UNSUPPORTED&&tasks.tasks[1].frontier==0x2cb8a0);
    CHECK(soft_probe.calls==2&&soft_probe.camera_calls==1&&!soft_probe.kind&&soft_probe.state==&tasks.tasks[1].soft_start);
    CHECK(soft_probe.flags==(saved_room_flags|0x10000000u)&&word(room.active+4)==soft_probe.flags);
    CHECK(!gh_task_threads_cancel(scenario_threads,tasks.tasks[1].slot));
    at2_rows[0][0x14]=at2_rows[1][0x14]=0;
    memcpy(at2.bytes+0x50,&saved_at2_flags,4);
    memcpy(room.active+4,&saved_room_flags,4);
    CHECK(!gh_r100_live_register(&tasks,&live_b,0x2490,-1,&frontier));
    for(unsigned i=0;i<2;i++)CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status==GH_TASK_OK);
    CHECK(tasks.tasks[2].entered&&!tasks.tasks[2].finished&&!tasks.tasks[2].frontier);
    CHECK(word(room_runtime.work.pointer)==7&&serial==11);
    uint16_t prior_saved_hp=1;
    memcpy(room.active+12+26*24+22,&prior_saved_hp,2);
    saved_count=5;
    memcpy(room.active+0x1610,&saved_count,4);
    CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status==GH_TASK_OK);
    if(tasks.tasks[2].status)fprintf(stderr,"AT3 status%d pc%08x stage%u\n",tasks.tasks[2].status,tasks.tasks[2].frontier,tasks.tasks[2].at3_stage);
    CHECK(tasks.tasks[2].finished&&tasks.tasks[2].at3_stage==4&&!tasks.tasks[2].frontier&&serial==13);
    CHECK(word(room_runtime.work.pointer)==9&&word(room.active+0x1610)==5);
    for(unsigned i=0;i<2;i++){
        const uint8_t *record=room.active+12+24*(26+i);
        CHECK(record[0x13]==31+i&&word(record+8)==0x04000000u&&!record[0x14]);
        gh_game_title_player *spawned;
        CHECK(!gh_enemy_manager_get_00290868(init,(uint8_t)(31+i),&spawned)&&spawned);
        const uint8_t *raw=spawned->view.bytes;
        int16_t hp;memcpy(&hp,raw+0x54a,2);
        CHECK(hp>1); /* Single-SetEm does not restore RoomSave HP. */
        CHECK(word(raw+0x16d0)&0x20000000u);
        CHECK(word(raw+0x16c0)==0x497423feu&&!word(raw+0x16c4));
        CHECK(!(word(raw+0x250)&0x8000u)&&!(word(raw+0x5a0)&8u));
        const uint8_t *shape=destinations[i].bytes+4;
        CHECK((destinations[i].bytes[0x34]&1u)&&(shape[1]==1||shape[1]==2));
        float y,actual;
        memcpy(&y,shape+4,4);memcpy(&actual,raw+0x16b4,4);
        CHECK(fabs((double)actual-((double)y+0.4))<0.00001);
        for(unsigned axis=0;axis<2;axis++){
            double expected=0;
            for(unsigned vertex=0;vertex<(shape[1]==1?4u:1u);vertex++){
                float value;memcpy(&value,shape+0x10+axis*4+vertex*8,4);expected+=value;
            }
            if(shape[1]==1)expected/=4;
            memcpy(&actual,raw+0x16b0+axis*8,4);
            CHECK(fabs((double)actual-expected)<0.00002);
        }
        gh_enemy_ems_set_call duplicate={0};gh_game_title_player *none=spawned;
        CHECK(!gh_enemy_ems_set_002952d0(owner,&duplicate,(uint8_t)(31+i),&none,&frontier)&&!none);
    }
    CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status==GH_TASK_OK&&word(room_runtime.work.pointer)==9);
    /* Controlled prerequisite fixture. All subsequent placements and actor
       publication consume the authentic ISO EMS, EM02 and live registries. */
    gh_at_native_unit battle_at={0};
    CHECK(!gh_scene_at_first_unit_002c30c0(&at,&battle_at));
    while(battle_at.bytes&&(battle_at.bytes[0x36]!=10||battle_at.bytes[0x37]))
        CHECK(!gh_scene_at_next_unit_002c30c8(&at,battle_at,&battle_at));
    CHECK(battle_at.bytes);
    uint32_t battle_hit=word(battle_at.bytes+0x50)|0x80000000u;
    memcpy(battle_at.bytes+0x50,&battle_hit,4);
    unsigned checkpoint_calls=0;
    gh_r100_live_bindings battle_b=live_b;
    battle_b.context=&checkpoint_calls;
    battle_b.checkpoint=battle_checkpoint;
    const uint32_t primed_flags=0x02000000,need=12;
    uint32_t observed=need-1;
    memcpy(room.active+4,&primed_flags,4);
    memcpy(room.active+0x1610,&observed,4);
    CHECK(!gh_r100_live_register(&tasks,&battle_b,0x1bd0,-1,&frontier));
    CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status==GH_TASK_OK&&
          !tasks.tasks[7].status&&!tasks.tasks[7].battle_stage&&!checkpoint_calls);
    memcpy(room.active+0x1610,&need,4);
    counter_work[5] = 1;
    CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status == GH_TASK_OK && !tasks.tasks[7].status &&
          !tasks.tasks[7].battle_stage && !tasks.tasks[7].battle_spawn_index && !checkpoint_calls &&
          word(room.active + 4) == primed_flags && word(room_runtime.work.pointer) == 9);
    counter_work[5] = 0;
    CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status==GH_TASK_OK);
    fprintf(stderr,"REL1BD0 stage%u spawn%u status%u frontier%08x checkpoint%u\n",
        tasks.tasks[7].battle_stage,tasks.tasks[7].battle_spawn_index,tasks.tasks[7].status,
        tasks.tasks[7].frontier,checkpoint_calls);
    CHECK(tasks.tasks[7].battle_stage==2&&tasks.tasks[7].battle_spawn_index==8&&
          tasks.tasks[7].frontier_relative&&tasks.tasks[7].frontier==0x1e80&&checkpoint_calls==1&&
          word(room.active+4)==0xc2000000&&word(room_runtime.work.pointer)==16);
    for(unsigned i=0;i<3;i++){
        gh_game_title_player *spawned=NULL;
        const uint8_t *row=room.active+12+(21+i)*24;
        CHECK(row[0x13]==26+i&&word(row+8)==0x04000000u&&
            !gh_enemy_manager_get_00290868(init,(uint8_t)(26+i),&spawned)&&spawned);
        uint32_t handle=0;
        CHECK(!gh_enemy_ems_handle_for_actor(owner,spawned,&handle)&&handle&&
            gh_enemy_ems_lookup(owner,handle)==spawned);
    }
    gh_r100_live_task post_battle=tasks.tasks[7];
    post_battle.battle_tail_stage=13;
    post_battle.b.set_room_camera=NULL;
    CHECK(gh_r100_battle_tail_00001e80(&post_battle)==GH_R100_SCRIPT_UNSUPPORTED&&
          post_battle.battle_tail_stage==17&&post_battle.frontier==0x2c3ed8);
    CHECK(post_battle.battle_destination[0]!=0||post_battle.battle_destination[2]!=0);
    for(unsigned stamp=26;stamp<=28;stamp++){
        gh_game_title_player *spawned=NULL;
        CHECK(!gh_enemy_manager_get_00290868(init,(uint8_t)stamp,&spawned)&&spawned);
        const uint8_t *raw=spawned->view.bytes;
        CHECK(!memcmp(raw+0x16b0,post_battle.battle_destination,12)&&
              word(raw+0x16c0)==0x497423fe&&word(raw+0x16c4)==0&&
              (word(raw+0x16d0)&0x20000000u));
    }
    CHECK(!tasks.tasks[7].set_enemy.stage);
    CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status==GH_TASK_OK&&checkpoint_calls==1&&
          tasks.tasks[7].battle_spawn_index==8&&word(room_runtime.work.pointer)==16);

    gh_game_title_player *stamp2=NULL;
    uint32_t stamp2_handle=0;
    CHECK(!gh_enemy_manager_get_00290868(init,2,&stamp2)&&stamp2&&
          !gh_enemy_ems_handle_for_actor(owner,stamp2,&stamp2_handle));
    const gh_enemy_weapon_init *held361=gh_enemy_ems_held_weapon(owner,stamp2_handle,0);
    CHECK(held361&&held361->weapon->kind==0x361&&held361->weapon->resource.bytes==weapon361&&
          held361->parent==&stamp2->view&&held361->attach_stage==5);
    const uint8_t *bytes361=held361->weapon->object.view.bytes;
    fprintf(stderr,"361 life%u hand%u mirror%u xyz%08x/%08x/%08x yaw%08x\n",
        word(bytes361+0x668),word(bytes361+0x604),stamp2->view.bytes[0x17c3],
        word(bytes361+0x610),word(bytes361+0x614),word(bytes361+0x618),word(bytes361+0x624));
    CHECK(word(bytes361+0x668)==120&&word(bytes361+0x614)==0xbcf5c28f&&word(bytes361+0x618)==0x3e99999a);
    CHECK(word(bytes361+0x604)==(stamp2->view.bytes[0x17c3]?10u:16u)&&
          word(bytes361+0x610)==(stamp2->view.bytes[0x17c3]?0xbe4ccccd:0x3e4ccccd)&&
          word(bytes361+0x624)==(stamp2->view.bytes[0x17c3]?0xbeb2b8c2:0x3eb2b8c2));
    gh_game_title_player *stamp14=NULL;
    uint32_t stamp14_handle=0;
    gh_enemy_ems_live live14;
    CHECK(!gh_enemy_manager_get_00290868(init,14,&stamp14)&&stamp14&&
          !gh_enemy_ems_handle_for_actor(owner,stamp14,&stamp14_handle)&&
          !gh_enemy_ems_live_at(owner,stamp14_handle,&live14)&&live14.enemy2a2&&
          live14.model&&live14.model->ready&&word(stamp14->view.bytes+0x564)==0x2a3);
    gh_enemy_ems_set_call duplicate14={0};
    gh_game_title_player *none14=stamp14;
    const uint8_t prior_serial14=serial;
    CHECK(!gh_enemy_ems_set_002952d0(owner,&duplicate14,14,&none14,&frontier)&&!none14&&
          serial==prior_serial14);
    gh_game_title_player *stamp17=NULL;
    uint32_t stamp17_handle=0;
    gh_enemy_ems_live live17;
    CHECK(!gh_enemy_manager_get_00290868(init,17,&stamp17)&&stamp17&&
          !gh_enemy_ems_handle_for_actor(owner,stamp17,&stamp17_handle)&&
          !gh_enemy_ems_live_at(owner,stamp17_handle,&live17)&&live17.enemy202);
    const gh_enemy_motion *motion17=&live17.enemy202->motion;
    CHECK(motion17->stage>=2&&motion17->motion_offset==word(model_data+0x40c)&&
          motion17->sequence_offset==word(model_data+0x410)&&stamp17->view.bytes[0x2f7]==1);
    gh_game_title_player *stamp13=NULL,*stamp16=NULL;
    uint32_t stamp13_handle=0,stamp16_handle=0;
    gh_enemy_ems_live live13,live361,live362;
    CHECK(!gh_enemy_manager_get_00290868(init,13,&stamp13)&&stamp13&&
          !gh_enemy_ems_handle_for_actor(owner,stamp13,&stamp13_handle)&&
          !gh_enemy_ems_live_at(owner,stamp13_handle,&live13)&&live13.enemy202);
    const gh_enemy_motion *motion13=&live13.enemy202->motion;
    CHECK(motion13->stage>=2&&motion13->motion_offset==word(model_data+0xbd8)&&
          motion13->sequence_offset==word(model_data+0xbdc)&&stamp13->view.bytes[0x2f7]==2);
    gh_at_native_unit at11={0};
    CHECK(!gh_scene_at_first_unit_002c30c0(&at,&at11));
    while(at11.bytes&&(word(at11.bytes+0x34)>>16)!=0xb)
        CHECK(!gh_scene_at_next_unit_002c30c8(&at,at11,&at11));
    CHECK(at11.bytes);
    const uint32_t at11_before=word(at11.bytes+0x50);
    memcpy(at11.bytes+0x50,&(uint32_t){at11_before&~0x80000000u},4);
    const uint32_t active_before=word(stamp13->view.bytes+0x16d0);
    memcpy(stamp13->view.bytes+0x16d0,&(uint32_t){active_before|2u},4);
    const uint32_t escape_before=word(stamp14->view.bytes+0x15b0);
    const uint32_t input_ready_before=word(target->bytes+0x15f4);
    uint8_t old_pose[4][12];
    memcpy(old_pose[0],target->alias_f0,12);
    memcpy(old_pose[1],target->bytes+0x490,12);
    memcpy(old_pose[2],target->bytes+0xb0,12);
    memcpy(old_pose[3],target->bytes+0x100,12);
    successor_probe successor={.tasks=&tasks,.player=target};
    gh_r100_live_bindings next_b=live_b;
    successor.bindings=&next_b;
    next_b.context=&successor;
    next_b.start_soft_event=successor_soft;
    next_b.set_room_camera=successor_camera;
    next_b.program_se=successor_sound;
    next_b.camera_ended=successor_wait;
    next_b.end_soft_event=successor_end;
    next_b.battle_player_pose=successor_pose;
    post_battle.b.context=&successor;
    post_battle.b.battle_register=successor_register;
    post_battle.battle_tail_stage=24;
    CHECK(!gh_r100_battle_tail_00001e80(&post_battle)&&post_battle.finished&&
          tasks.tasks[9].registered&&!tasks.tasks[9].entered);
    for(unsigned tick=0;tick<4&&!tasks.tasks[9].successor_already_active;tick++)
        CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status==GH_TASK_OK);
    CHECK(tasks.tasks[9].entered&&tasks.tasks[9].successor_stage==1&&
          tasks.tasks[9].successor_already_active&&!successor.soft&&
          word(stamp14->view.bytes+0x1590)==0x416051ec&&
          word(stamp14->view.bytes+0x1594)==0x3eeb851f&&
          word(stamp14->view.bytes+0x1598)==0xc260a3d7);
    memcpy(at11.bytes+0x50,&(uint32_t){at11_before|0x80000000u},4);
    memcpy(target->bytes+0x15f4,&(uint32_t){input_ready_before|0x400u},4);
    for(unsigned tick=0;tick<4&&!tasks.tasks[9].status&&!tasks.tasks[9].finished;tick++)
        CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status==GH_TASK_OK);
    fprintf(stderr,"REL1780 frontier%08x stage%u tail%u work%u\n",tasks.tasks[9].frontier,
        tasks.tasks[9].successor_stage,tasks.tasks[9].successor_tail_stage,word(room_runtime.work.pointer));
    CHECK(tasks.tasks[9].finished&&!tasks.tasks[9].frontier&&tasks.tasks[9].successor_short_path&&
          successor.soft==1&&successor.camera==1&&successor.sound==1&&successor.wait==1&&successor.end==1&&successor.pose==1&&
          word(room_runtime.work.pointer)==19&&
          (word(room.active+4)&0x08000000u)&&
          word(stamp14->view.bytes+0x15b0)==(escape_before|8u));
    for(uint8_t stamp=23;stamp<=25;stamp++){
        gh_game_title_player *enemy=NULL;
        CHECK(!gh_enemy_manager_get_00290868(init,stamp,&enemy)&&enemy&&
              word(enemy->view.bytes+0x16c0)==0x497423fe&&word(enemy->view.bytes+0x16c4)==2&&
              (word(enemy->view.bytes+0x16d0)&0x20000000u));
        if(stamp==24){
            gh_enemy_ems_live live;
            uint32_t handle=0;
            CHECK(!gh_enemy_ems_handle_for_actor(owner,enemy,&handle)&&
                !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
            gh_enemy_actor *actor=live.enemy202;
            gh_actor_motion *motion=&actor->motion.motion;
            const gh_actor_motion original=*motion;
            const gh_game_mt random=init->random;
            const float *rate=actor->b.canonical_rate;
            uint8_t *p=enemy->view.bytes,prior[GH_EM202_BYTES],paused[GH_EM202_BYTES];
            CHECK(word(p+0x564)==0x202&&!p[0x1650]&&!actor->timers.held&&
                !actor->timers.room_weapon_handle&&word(p+0x2f4)==0x100);
            memcpy(prior,p,sizeof(prior));
            {
              const gh_actor_motion_bindings *b = &motion->b;
              const uint8_t *r = b->resource;
              /* This physical MD4 dispatches attacks through 202. The model
           * index selects geometry, not a second animation directory. */
              CHECK(gh_unarmed_motion_actor(b) == actor && actor->entry.initialize.model.occurrence == 4);
              actor->entry.initialize.model.occurrence = 1;
              CHECK(!gh_unarmed_motion_actor(b));
              actor->entry.initialize.model.occurrence = 4;
              memcpy(p + 0x2f4, &(uint32_t){0x1500}, 4);
              for (unsigned mirror = 0; mirror < 2; mirror++) {
                p[0x17c3] = (uint8_t)mirror;
                CHECK(gh_actor_motion_parameters_supported(b, word(r + 0x6a4), word(r + 0x6a8), 0, 10,
                                                           2u * mirror));
                CHECK(gh_actor_motion_parameters_supported(b, word(r + 0x6a4), word(r + 0x6ac), 0, 10,
                                                           2u * mirror));
                CHECK(!gh_actor_motion_parameters_supported(b, word(r + 0x6a4), word(r + 0x6b4), 0, 10,
                                                            2u * mirror));
                CHECK(!gh_actor_motion_parameters_supported(b, word(r + 0x6a4), word(r + 0x6ac), 0, 10,
                                                            2u * !mirror));
                CHECK(!gh_actor_motion_parameters_supported(b, word(r + 0x6a4), word(r + 0x6ac), 0, 9,
                                                            2u * mirror));
                CHECK(!gh_actor_motion_parameters_supported(b, word(r + 0x6d0), word(r + 0x6d4), 0, 10,
                                                            2u * mirror));
              }
              p[0x17c3] = 0;
              gh_actor_motion_bindings stale = *b;
              stale.borrowed_resource_snapshot_known = 1;
              CHECK(!gh_actor_motion_parameters_supported(&stale, word(r + 0x6a4), word(r + 0x6a8), 0, 10,
                                                          0));
              stale = *b;
              stale.resource_bytes--;
              CHECK(!gh_actor_motion_parameters_supported(&stale, word(r + 0x6a4), word(r + 0x6a8), 0, 10,
                                                          0));
              actor->entry.request.entry_number++;
              CHECK(!gh_actor_motion_parameters_supported(b, word(r + 0x6a4), word(r + 0x6a8), 0, 10, 0));
              actor->entry.request.entry_number--;
              CHECK(!memcmp(&random, &init->random, sizeof(random)));
              memcpy(p, prior, sizeof(prior));
            }
            actor->b.canonical_rate = NULL;
            for(unsigned walk=0;walk<2;walk++){
                const unsigned pc=walk?0x218c48:0x20fbb8;
                if(walk)memcpy(p+0x2f4,&(uint32_t){0x1300},4);
                gh_enemy202_move move={.stage=10,.pending_ai_pc=pc};
                memcpy(paused,p,sizeof(paused));
                for(unsigned trial=0;trial<3;trial++){
                    if(!trial)actor->entry.request.entry_number++;
                    if(trial==1)actor->timers.room_weapon_stage=1;
                    if(trial==2)motion->b.borrowed_resource_handle=1;
                    CHECK(gh_enemy202_move_00208be0(&move,actor,target,elf,elf_size)!=GH_ACTOR_MOTION_OK&&
                        move.frontier==pc&&!move.substate67_motion.active&&!memcmp(p,paused,sizeof(paused))&&
                        !memcmp(&random,&init->random,sizeof(random)));
                    if(!trial)actor->entry.request.entry_number--;
                    actor->timers.room_weapon_stage=0;motion->b.borrowed_resource_handle=0;
                }
                for(unsigned retry=0;retry<2;retry++){
                    CHECK(gh_enemy202_move_00208be0(&move,actor,target,elf,elf_size)!=GH_ACTOR_MOTION_OK);
                    const gh_actor_motion_call *call=&move.substate67_motion;
                    if(!call->complete)fprintf(stderr,"MD4 entry walk%u pc%X\n",walk,move.frontier);
                    CHECK(call->complete&&call->release_previous&&call->blend_frames==(walk?10:0)&&
                        call->motion_offset==word(model_data+(walk?0x660:0x648))&&
                        call->candidate_offset==word(model_data+(walk?0x664:0x9c))&&
                        word(p+0x5f0)==(walk?90:30)&&!memcmp(&random,&init->random,sizeof(random)));
                    if(retry)CHECK(!memcmp(paused,p,sizeof(paused)));
                    memcpy(paused,p,sizeof(paused));
                }
                memcpy(p,prior,sizeof(prior));*motion=original;
            }
            actor->b.canonical_rate=rate;
            puts("PASS REL1780 unarmed MD4: 648/9C entry and mode2 660/664, six owner negatives, retry and MT");
        }
    }
    CHECK(word(target->alias_f0)==0x40370a3d&&word(target->alias_f0+8)==0xc27bae14&&
          !memcmp(target->alias_f0,target->bytes+0x490,12)&&
          !memcmp(target->alias_f0,target->bytes+0xb0,12)&&word(target->bytes+0x104)==0xc0400000);
    memcpy(target->alias_f0,old_pose[0],12);
    memcpy(target->bytes+0x490,old_pose[1],12);
    memcpy(target->bytes+0xb0,old_pose[2],12);
    memcpy(target->bytes+0x100,old_pose[3],12);
    memcpy(at11.bytes+0x50,&at11_before,4);
    memcpy(target->bytes+0x15f4,&input_ready_before,4);
    memcpy(stamp13->view.bytes+0x16d0,&active_before,4);
    memcpy(stamp14->view.bytes+0x15b0,&escape_before,4);
    puts("PASS REL1780 real stamps23/24/25 and mode2 Goto through original player pose and natural task return");
    {
        gh_enemy_actor *actor=live13.enemy202;
        gh_actor_motion *motion=&actor->motion.motion;
        const gh_actor_motion original=*motion;
        const gh_game_mt random=init->random;
        const float *rate=actor->b.canonical_rate;
        uint8_t *p=actor->entry.object.view.bytes,saved[GH_EM202_BYTES],paused[GH_EM202_BYTES];
        memcpy(saved,p,sizeof(saved));
        actor->b.canonical_rate=NULL;
        for(unsigned variant=0;variant<3;variant++)for(unsigned mirror=0;mirror<2;mirror++){
            gh_enemy202_move move={.stage=10,.pending_ai_pc=0x2147d0};
            memcpy(p+0x2f4,&(uint32_t){0x900u|(variant<<24)},4);
            p[0x17c3]=(uint8_t)mirror;
            memcpy(paused,p,sizeof(paused));
            actor->entry.request.entry_number++;
            CHECK(gh_enemy202_move_00208be0(&move,actor,target,elf,elf_size)!=GH_ACTOR_MOTION_OK&&
                move.frontier==0x2147d0&&!move.substate67_stage&&!memcmp(p,paused,sizeof(paused))&&
                !memcmp(&random,&init->random,sizeof(random)));
            actor->entry.request.entry_number--;
            gh_game_mt expected=random;
            uint32_t choice=variant;
            if(variant==2){CHECK(!gh_game_mt_next_0030f348(&expected,&choice));choice&=1;}
            const unsigned row=(choice^mirror)?0x854:0x84c;
            const unsigned opposite = row == 0x854 ? 0x84c : 0x854;
            const size_t mot = word(model_data + row), seq = word(model_data + row + 4);
            const gh_actor_motion_bindings *binding = &motion->b;
            CHECK(gh_unarmed_motion_actor(binding) == actor);
            CHECK(gh_actor_motion_parameters_supported(binding, mot, seq, 0, 10, 2 * mirror));
            CHECK(!gh_actor_motion_parameters_supported(binding, mot, seq, 0, 9, 2 * mirror));
            CHECK(!gh_actor_motion_parameters_supported(binding, mot, seq, 0x3f800000, 10, 2 * mirror));
            CHECK(!gh_actor_motion_parameters_supported(binding, mot, seq, 0, 10, 2 * !mirror));
            CHECK(!gh_actor_motion_parameters_supported(binding, mot, seq + 4, 0, 10, 2 * mirror));
            CHECK(!gh_actor_motion_parameters_supported(binding, word(model_data + 0x828),
                                                        word(model_data + 0x82c), 0, 10, 2 * mirror));
            CHECK(gh_actor_motion_parameters_supported(binding, word(model_data + opposite),
                                                       word(model_data + opposite + 4), 0, 10,
                                                       2 * mirror) == (variant == 2));
            gh_actor_motion_bindings other = *binding;
            other.borrowed_resource_owner = binding->model;
            CHECK(!gh_unarmed_motion_actor(&other));
            other = *binding;
            --other.resource_bytes;
            CHECK(!gh_unarmed_motion_actor(&other));
            actor->timers.room_weapon_stage = 1;
            CHECK(!gh_unarmed_motion_actor(binding));
            actor->timers.room_weapon_stage = 0;
            CHECK(!memcmp(&random, &init->random, sizeof(random)));
            sidestep_release probe = {p, 0};
            if (variant == 2) {
              /* Suspend the real 2A84A8 release after the random direction
               * has been consumed. Invalid resumes must not call it again. */
              motion->b.effect = pause_sidestep_release;
              motion->b.context = &probe;
              memcpy(p + 0x570, &(uint16_t){0x123}, 2);
              memcpy(p + 0x574, &(uint32_t){2}, 4);
              CHECK(gh_enemy202_move_00208be0(&move, actor, target, elf, elf_size) ==
                        GH_ACTOR_MOTION_UNSUPPORTED &&
                    move.frontier == 0x306200 && probe.releases == 1 && move.substate67_motion.pending &&
                    move.reaction_resource_offset == row &&
                    !memcmp(&expected, &init->random, sizeof(expected)));
              const gh_enemy202_move held = move;
              for (unsigned bad = 0; bad < 8; ++bad) {
                move = held;
                gh_actor_motion_call *call = &move.substate67_motion;
                switch (bad) {
                case 0:
                  call->candidate_offset += 4;
                  break;
                case 1:
                  call->next.resource_bytes--;
                  break;
                case 2:
                  call->release_previous = 0;
                  break;
                case 3:
                  p[0x2f7] = choice;
                  break;
                case 4:
                  actor->timers.room_weapon_stage = 1;
                  break;
                case 5:
                  move.reaction_resource_offset = (uint16_t)opposite;
                  break;
                case 6:
                  call->flags ^= 2;
                  break;
                case 7:
                  call->next.borrowed_resource_owner = binding->model;
                  break;
                }
                const gh_actor_motion_call pending = *call;
                CHECK(gh_enemy202_move_00208be0(&move, actor, target, elf, elf_size) ==
                          GH_ACTOR_MOTION_UNSUPPORTED &&
                      move.frontier == 0x214bd8 && !memcmp(&pending, call, sizeof(pending)) &&
                      probe.releases == 1 && !memcmp(&expected, &init->random, sizeof(expected)));
                p[0x2f7] = 2;
                actor->timers.room_weapon_stage = 0;
              }
              move = held;
            }
            for(unsigned retry=0;retry<2;retry++){
                CHECK(gh_enemy202_move_00208be0(&move,actor,target,elf,elf_size)!=GH_ACTOR_MOTION_OK);
                const gh_actor_motion_call *call=&move.substate67_motion;
                CHECK(probe.releases == (variant == 2 ? 2u : 0u));
                if(move.frontier!=0x157c18)fprintf(stderr,"MD2 sidestep %u/%u pc%X\n",variant,mirror,move.frontier);
                CHECK(move.frontier==0x157c18&&call->complete&&call->release_previous&&call->blend_frames==10&&
                    call->flags==mirror*2&&call->motion_offset==word(model_data+row)&&
                    call->candidate_offset==word(model_data+row+4)&&p[0x2f6]==1&&
                    !memcmp(&expected,&init->random,sizeof(expected)));
                if(retry)CHECK(!memcmp(paused,p,sizeof(paused)));
                memcpy(paused,p,sizeof(paused));
            }
            init->random=random;memcpy(p,saved,sizeof(saved));*motion=original;
        }
        actor->b.canonical_rate=rate;
        puts("PASS registered MD2 sidestep: both mirror directions, random draw, stale registration and retry");
        /* Stamp 13 uses the MD2 8E4 timing record just like the arena pair.
         * The issuing call and published model must survive effect dispatch. */
        {
            gh_actor_motion_call bind={0};
            memcpy(p+0x2f4,&(uint32_t){0x00011500},4);
            p[0x17c3]=0;
            CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,motion,&motion->b,
                  word(model_data+0x8e4),word(model_data+0x8e8),0,10,0,1));
            CHECK(!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
            const gh_actor_model *model=motion->b.model;
            const uint8_t *record=gh_effect_registered_md2_attack_record(model,&stamp13->view,0);
            CHECK(record&&word(record+4)==0x58000000u&&word(record+8)==0x0007ff20u);
            const gh_effect_create_request request={.bank=0x58,.index=0x20,.actor=&stamp13->view,.mode=0,.selector=-1};
            gh_effect_create_call call={0};
            const uint32_t scale=word(p+0x114);
            motion->original_call.candidate_offset+=4;
            CHECK(gh_effect_create_actor_sequence_model_0014fb48(&call,&request,scale,model)==GH_EFFECT_UNSUPPORTED);
            motion->original_call.candidate_offset-=4;
            p[0x17c3]=1;
            CHECK(!gh_effect_registered_md2_attack_record(model,&stamp13->view,0));
            p[0x17c3]=0;
            CHECK(!gh_effect_create_actor_sequence_model_0014fb48(&call,&request,scale,model)&&
                  call.configuration_model==model&&call.active&&!memcmp(&init->random,&random,sizeof(random)));
            memcpy(p,saved,sizeof(saved));*motion=original;
        }
    }

    CHECK(!gh_enemy_manager_get_00290868(init,16,&stamp16)&&stamp16&&
          !gh_enemy_ems_handle_for_actor(owner,stamp16,&stamp16_handle));
    const gh_enemy_weapon_init *held362=gh_enemy_ems_held_weapon(owner,stamp16_handle,0);
    CHECK(held362&&held362->weapon->kind==0x362&&held362->weapon->resource.bytes==weapon362&&
          held362->parent==&stamp16->view&&held362->attach_stage==5&&
          word(held362->weapon->object.view.bytes+0x668)==90);
    /* Exercise the very same EMS registrations, including the actual +6EC
     * attachment. Stop at the first pose dependency after the entry call. */
    gh_enemy_ems_live live16;
    CHECK(!gh_enemy_ems_live_at(owner,stamp16_handle,&live16)&&live16.enemy202);
    CHECK(!check_md4_hand_weapon(live16.enemy202, 0x362));
    for(unsigned which=0;which<2;++which){
        gh_enemy_actor *actor=which?live17.enemy202:live16.enemy202;
        const unsigned row=which?0x40c:0x44c;
        uint8_t *p=actor->entry.object.view.bytes;
        const float *rate=actor->b.canonical_rate;
        const gh_game_mt random=init->random;
        const uint32_t hp=word(p+0x548);
        CHECK(word(p+0x2f4)==(which?0x01000100:0x100));
        actor->b.canonical_rate=NULL;
        gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon_runtime(&actor->timers);
        CHECK(which?!held:held==held362);
        for(unsigned trial=0;trial<3;++trial){
            uint8_t before[GH_EM202_BYTES];
            memcpy(before,p,sizeof(before));
            const gh_object_view resource=actor->entry.resource;
            if(!trial)actor->entry.resource.file_extent_known=0;
            if(trial==1)actor->entry.request.appearance^=1;
            if(trial==2){if(held)held->attach_stage=4;else actor->entry.request.dependency_flags=1;}
            gh_enemy202_move rejected={.stage=10,.pending_ai_pc=0x20fbb8};
            CHECK(gh_enemy202_move_00208be0(&rejected,actor,target,elf,elf_size)!=GH_ACTOR_MOTION_OK&&
                  !rejected.substate67_motion.active&&!memcmp(before,p,sizeof(before)));
            actor->entry.resource=resource;
            if(trial==1)actor->entry.request.appearance^=1;
            if(trial==2){if(held)held->attach_stage=5;else actor->entry.request.dependency_flags=0;}
        }
        if(!which)for(unsigned six_c=0;six_c<2;six_c++){
            const unsigned pc=six_c?0x23c620:0x23b968;
            const uint32_t mode=six_c?0x6c00:0x6b00;
            const gh_actor_motion saved_motion=actor->motion.motion;
            uint8_t saved_state[GH_EM202_BYTES];
            memcpy(saved_state,p,sizeof(saved_state));
            memcpy(p+0x2f4,&mode,4);
            gh_game_mt expected=random;uint32_t draw;
            CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
            held->attach_stage=4;
            gh_enemy202_move reject={.stage=10,.pending_ai_pc=pc};
            CHECK(gh_enemy202_move_00208be0(&reject,actor,target,elf,elf_size)!=GH_ACTOR_MOTION_OK&&
                  reject.frontier==pc&&!memcmp(&init->random,&random,sizeof(random)));
            held->attach_stage=5;
            gh_enemy202_move recovery={.stage=10,.pending_ai_pc=pc};
            for(unsigned repeat=0;repeat<2;repeat++){
                const gh_actor_motion_status status=gh_enemy202_move_00208be0(&recovery,actor,target,elf,elf_size);
                const gh_actor_motion_call *call=&recovery.substate67_motion;
                if(!call->complete)fprintf(stderr,"MD4 recovery pc%X stage%u\n",recovery.frontier,recovery.substate67_stage);
                CHECK(status!=GH_ACTOR_MOTION_OK&&call->complete&&call->release_previous&&call->blend_frames==10&&
                      call->motion_offset==word(model_data+0x3e4)&&call->candidate_offset==word(model_data+0x3e8)&&
                      !memcmp(&expected,&init->random,sizeof(expected))&&word(p+0x2f4)==(0x10000|mode));
            }
            memcpy(p,saved_state,sizeof(saved_state));
            actor->motion.motion=saved_motion;init->random=random;
        }
        gh_enemy202_move entry={.stage=10,.pending_ai_pc=0x20fbb8};
        for(unsigned repeat=0;repeat<2;++repeat){
            gh_actor_motion_status status=gh_enemy202_move_00208be0(&entry,actor,target,elf,elf_size);
            const gh_actor_motion_call *call=&entry.substate67_motion;
            if(entry.frontier!=0x157c18)fprintf(stderr,"entry row%X pc%X stage%u phase%u\n",
                row,entry.frontier,entry.substate67_stage,p[0x2f6]);
            CHECK(status!=GH_ACTOR_MOTION_OK&&entry.frontier==0x157c18&&call->complete&&
                  call->motion_offset==word(model_data+row)&&call->candidate_offset==word(model_data+row+4)&&
                  !call->start_frame_bits&&!call->blend_frames&&call->release_previous&&
                  word(p+0x5f0)==30&&p[0x2f6]==1&&p[0x2f7]==which&&word(p+0x548)==hp&&
                  !memcmp(&random,&init->random,sizeof(random)));
        }
        actor->b.canonical_rate=rate;
    }
    puts("PASS registered EMS MD4 held362 44C/450 and MD0 appearance4 40C/410: entry, retry, six negatives and full MT");
    gh_game_title_player *pursuer=NULL;
    uint32_t pursuer_handle=0;
    gh_enemy_ems_live live24;
    CHECK(!gh_enemy_manager_get_00290868(init,24,&pursuer)&&pursuer&&
          !gh_enemy_ems_handle_for_actor(owner,pursuer,&pursuer_handle)&&
          !gh_enemy_ems_live_at(owner,pursuer_handle,&live24)&&live24.enemy202);
    for(unsigned equipped=0;equipped<2;equipped++){
        /* Authenticated caller pairs for all six locomotion functions,
         * including the phase-2 idle that still owns the first C1. */
        static const struct {unsigned pc,stage,state,plain,held,blend;} calls[]={
            {0x211c08,46,0x20000,0x648,0x44c,10},{0x211c08,46,0x30000,0x650,0x454,10},
            {0x2130c8,188,0x10500,0x650,0x454,10},{0x213710,79,0x10600,0x660,0x4b8,10},
            {0x213ea8,209,0x10700,0x658,0x45c,10},
            {0x214298,56,0x10800,0x67c,0x67c,5},{0x214298,59,0x10800,0x684,0x684,5},
            {0x2147d0,109,0x10900,0x66c,0x464,10},{0x2147d0,109,0x1010900,0x674,0x46c,10}
        };
        gh_enemy_actor *actor=equipped?live16.enemy202:live24.enemy202;
        gh_actor_motion *motion=&actor->motion.motion;
        const gh_actor_motion original=*motion;
        const gh_game_mt random=init->random;
        uint8_t *p=actor->entry.object.view.bytes;
        uint8_t saved[GH_EM202_BYTES];memcpy(saved,p,sizeof(saved));
        const uint32_t player_hp=word(target->bytes+0x548);
        memcpy(target->bytes+0x548,&(uint32_t){0x00640002},4);
        for(unsigned i=0;i<sizeof(calls)/sizeof(calls[0]);i++){
            const unsigned row=equipped?calls[i].held:calls[i].plain;
            gh_actor_motion_call bind={0};
            CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,motion,&motion->b,
                word(model_data+row),word(model_data+row+4),0,calls[i].blend,0,1));
            CHECK(!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
            memcpy(p+0x2f4,&calls[i].state,4);
            memcpy(p+0x618,&(float){56},4);memcpy(p+0x16c0,&(float){1},4);
            memcpy(p+0x16d8,&(uint32_t){0},4);
            if (calls[i].pc == 0x211c08 || calls[i].pc == 0x2130c8) {
              /* Idle, turn and slow walk all need the original
               * caller's completed157C18 sample. A finished C1 alone
               * must not authorize262AA8 or its escape decision. */
              int ended = 0;
              CHECK(!gh_actor_motion_completed_sample(motion, &ended));
              const gh_actor_motion unsampled = *motion;
              uint8_t untouched[GH_EM202_BYTES];
              memcpy(untouched, p, sizeof(untouched));
              gh_enemy202_move denied = {
                  .stage = 10, .pending_ai_pc = calls[i].pc, .substate67_stage = calls[i].stage};
              CHECK(gh_enemy202_move_00208be0(&denied, actor, target, elf, elf_size) !=
                        GH_ACTOR_MOTION_OK &&
                    !memcmp(untouched, p, sizeof(untouched)) &&
                    !memcmp(&unsampled, motion, sizeof(unsampled)) &&
                    !memcmp(&random, &init->random, sizeof(random)));
            }
            if (calls[i].pc == 0x213710 || calls[i].pc == 0x211c08 || calls[i].pc == 0x2130c8)
              CHECK(sample_approach_before_choice(motion));
            gh_enemy202_move move={.stage=10,.pending_ai_pc=calls[i].pc,.substate67_stage=calls[i].stage};
            uint8_t before[GH_EM202_BYTES];memcpy(before,p,sizeof(before));
            gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon_runtime(&actor->timers);
            CHECK(equipped?held==held362:!held&&word(p+0x16c4)==2);
            for(unsigned bad=0;bad<3;bad++){
                if(held)held->attach_stage=bad==0?4:5;
                else actor->timers.room_weapon_stage=bad==0;
                motion->original_call.candidate_offset=motion->sequence_offset+(bad==1?4:0);
                motion->original_call.blend_frames=bad==2?0:calls[i].blend;
                CHECK(gh_enemy202_move_00208be0(&move,actor,target,elf,elf_size)!=GH_ACTOR_MOTION_OK);
                CHECK(!memcmp(before,p,sizeof(before))&&!memcmp(&random,&init->random,sizeof(random)));
            }
            motion->original_call.blend_frames=calls[i].blend;
            (void)gh_enemy202_move_00208be0(&move,actor,target,elf,elf_size);
            if(word(p+0x2f4)!=0x1300)fprintf(stderr,"choice %X row%X pc%X actual%X stage%u\n",
                calls[i].pc,row,move.frontier,word(p+0x2f4),move.substate67_stage);
            CHECK(word(p+0x2f4)==0x1300&&word(p+0x548)==word(saved+0x548)&&
                  !memcmp(&random,&init->random,sizeof(random)));
        }
        memcpy(p,saved,sizeof(saved));*motion=original;memcpy(target->bytes+0x548,&player_hp,4);
        printf(
            "PASS EMS MD4 262AA8 equipped=%u: 6 callers, 9 C1 pairs, 27 owner/row/blend negatives plus unsampled idle/turn refusals, actual157C18 samples, full MT and retry\n",
            equipped);
    }
    {
        gh_enemy_actor *actor=live16.enemy202;
        gh_actor_motion *motion=&actor->motion.motion;
        const gh_actor_motion original=*motion;
        const gh_game_mt random=init->random;
        const float *rate=actor->b.canonical_rate;
        uint8_t *p=actor->entry.object.view.bytes,saved[GH_EM202_BYTES],paused[GH_EM202_BYTES];
        memcpy(saved,p,sizeof(saved));
        uint8_t published[0x28];
        const gh_title_player_view *child=&held362->weapon->object.view;
        const gh_actor_model *parent=&actor->entry.initialize.model.model;
        CHECK(gh_registered_em02_swing362(parent,child,&held362->model)&&
              !gh_registered_em02_swing362(parent,child,NULL)&&
              !gh_registered_em02_swing362(parent,child,parent));
        motion->sequence_held_weapon=child;
        CHECK(gh_registered_em02_swing362(parent,child,NULL));
        gh_title_player_view copy=*child;
        motion->sequence_held_weapon=&copy;
        CHECK(!gh_registered_em02_swing362(parent,&copy,NULL));
        *motion=original;
        actor->b.canonical_rate=NULL;
        for(unsigned i=0;i<4;i++){
            memcpy(p,saved,sizeof(saved));
            const unsigned pc=i==3?0x233738:0x21fd50;
            const uint32_t state=i==3?0x4700:i==2?0x61600:i==1?0x41600:0x1600;
            memcpy(p+0x2f4,&state,4);
            gh_enemy202_move frame={.stage=10,.pending_ai_pc=pc};
            gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon_runtime(&actor->timers);
            CHECK(held==held362);
            held->attach_stage=4;
            memcpy(paused,p,sizeof(paused));
            CHECK(gh_enemy202_move_00208be0(&frame,actor,target,elf,elf_size)!=GH_ACTOR_MOTION_OK&&
                frame.frontier==pc&&!memcmp(paused,p,sizeof(paused))&&!memcmp(&random,&init->random,sizeof(random)));
            held->attach_stage=5;
            gh_game_mt expected=random;
            uint32_t draw=0;
            if(i==3)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
            const unsigned row=i==3?(draw&1?0x4a4:0x474):i==2?0x4e0:i==1?0x4cc:0x4c0;
            for(unsigned retry=0;retry<2;retry++){
                CHECK(gh_enemy202_move_00208be0(&frame,actor,target,elf,elf_size)!=GH_ACTOR_MOTION_OK);
                const gh_actor_motion_call *call=&frame.substate67_motion;
                if(frame.frontier!=(i?0x2a8608:0x157c18))
                    fprintf(stderr,"EM02 row%X PC%X stage%u\n",row,frame.frontier,frame.substate67_stage);
                CHECK(frame.frontier==(i?0x2a8608:0x157c18)&&call->complete&&
                    call->motion_offset==word(model_data+row)&&
                    call->candidate_offset==word(model_data+row+(i==2?8:4))&&
                    !call->start_frame_bits&&call->blend_frames==(i==3?3:i?2:5)&&
                    !memcmp(&init->random,&expected,sizeof(expected)));
                if(!i||i==3)CHECK((word(p+0x1880)&0xffff)==(i?0x141:0x112)&&
                    (word(p+0x1894)&0xffff)==(i?0x141:0x112));
                if(!i)memcpy(published,p+0x1870,sizeof(published));
                if(i==1||i==2){
                    /* Stop before the EST, then test the registered Take at
                     * the next phase using the two real 221DD0 rows. */
                    const unsigned kind=i==1?0x3a:0x3b;
                    const gh_title_player_view *source=&actor->entry.object.view;
                    uint8_t prior[sizeof(published)];
                    memcpy(prior,p+0x1870,sizeof(prior));
                    memcpy(p+0x1870,published,sizeof(published));
                    CHECK(!gh_enemy_ems_armed_combo_take_model(owner,source,kind,0x112));
                    ++p[0x2f6];
                    CHECK(gh_enemy_ems_armed_combo_take_model(owner,source,kind,0x112)==parent);
                    CHECK(!gh_enemy_ems_armed_combo_take_model(owner,source,kind,0x11d));
                    CHECK(!gh_enemy_ems_armed_combo_take_model(owner,source,kind^1,0x112));
                    held->attach_stage=4;
                    CHECK(!gh_enemy_ems_armed_combo_take_model(owner,source,kind,0x112));
                    held->attach_stage=5;
                    const unsigned sequence=motion->sequence_offset;
                    motion->original_call.candidate_offset=motion->sequence_offset=sequence^4;
                    CHECK(!gh_enemy_ems_armed_combo_take_model(owner,source,kind,0x112));
                    motion->original_call.candidate_offset=motion->sequence_offset=sequence;
                    --p[0x2f6];
                    memcpy(p+0x1870,prior,sizeof(prior));
                }
                if(retry)CHECK(!memcmp(paused,p,sizeof(paused)));
                memcpy(paused,p,sizeof(paused));
            }
        }
        memcpy(p,saved,sizeof(saved));*motion=original;actor->b.canonical_rate=rate;init->random=random;
        puts("PASS registered EMS 362: 21FD50 three stages including 4E8, 233738, typed view, cues and retry MT");
    }
    {
        gh_game_title_player *partner=NULL;
        uint32_t handle=0;
        gh_enemy_ems_live live;
        CHECK(!gh_enemy_manager_get_00290868(init,26,&partner)&&partner&&
              !gh_enemy_ems_handle_for_actor(owner,partner,&handle)&&
              !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
        gh_enemy_actor *actor=live.enemy202;
        uint8_t *p=partner->view.bytes;
        CHECK(word(p+0x564)==0x203&&!word(p+0x16c4));
        const gh_game_mt random=init->random;
        gh_actor_motion *motion=&actor->motion.motion;
        const gh_actor_motion original=*motion;
        uint8_t saved[GH_EM202_BYTES];memcpy(saved,p,sizeof(saved));
        const float *rate=actor->b.canonical_rate;
        actor->b.canonical_rate=NULL;
        for(unsigned turn=0;turn<2;turn++){
            const unsigned row=turn?0x650:0x648;
            memcpy(p+0x2f4,&(uint32_t){turn?0x20300:0x300},4);
            memcpy(p+0x618,&(float){100},4);
            gh_enemy202_move home={.stage=10,.pending_ai_pc=0x2112f0};
            uint8_t paused[GH_EM202_BYTES];memcpy(paused,p,sizeof(paused));
            for(unsigned bad=0;bad<3;bad++){
                if(!bad)actor->entry.request.entry_number++;
                if(bad==1)actor->entry.resource.file_extent_known=0;
                if(bad==2)motion->b.borrowed_resource_handle=1;
                CHECK(gh_enemy202_move_00208be0(&home,actor,target,elf,elf_size)!=GH_ACTOR_MOTION_OK&&
                      home.frontier==0x2112f0&&!home.substate67_motion.active&&
                      !memcmp(paused,p,sizeof(paused))&&!memcmp(&random,&init->random,sizeof(random)));
                if(!bad)actor->entry.request.entry_number--;
                actor->entry.resource.file_extent_known=1;motion->b.borrowed_resource_handle=0;
            }
            for(unsigned repeat=0;repeat<2;repeat++){
                CHECK(gh_enemy202_move_00208be0(&home,actor,target,elf,elf_size)!=GH_ACTOR_MOTION_OK);
                const gh_actor_motion_call *call=&home.substate67_motion;
                CHECK(home.frontier==0x157c18&&call->complete&&call->release_previous&&
                      call->motion_offset==word(model_data+row)&&call->candidate_offset==word(model_data+row+4)&&
                      !call->start_frame_bits&&call->blend_frames==10&&call->flags==(p[0x17c3]?2:0)&&
                      p[0x2f6]==(turn?3:1)&&(turn||word(p+0x5f0)==9)&&
                      !memcmp(&random,&init->random,sizeof(random)));
                if(repeat)CHECK(!memcmp(paused,p,sizeof(paused)));
                memcpy(paused,p,sizeof(paused));
            }
            memcpy(p,saved,sizeof(saved));*motion=original;
        }
        actor->b.canonical_rate=rate;
        puts("PASS EMS MD1 2112F0: 648/650 with both C1 calls, six owner negatives, retry and full MT");
        for(unsigned i=0;i<3;i++){
            gh_enemy_actor *walker=i==0?live17.enemy202:i==1?live16.enemy202:actor;
            const unsigned row=i==0?0xc0:i==1?0x4b8:0x660;
            const float *speed=walker->b.canonical_rate;
            gh_actor_motion *clip=&walker->motion.motion;
            const gh_actor_motion old=*clip;
            uint8_t *q=walker->entry.object.view.bytes,backup[GH_EM202_BYTES],paused[GH_EM202_BYTES];
            memcpy(backup,q,sizeof(backup));
            memcpy(q+0x2f4,&(uint32_t){0x1300},4);
            memcpy(q+0x16c4,&(uint32_t){6},4);
            memcpy(q+0x16c0,&(float){5},4);
            memcpy(q+0x16a0,target->alias_f0,12);
            walker->b.canonical_rate=NULL;
            gh_enemy202_move walk={.stage=10,.pending_ai_pc=0x218c48};
            if(i!=2){
                walker->entry.request.entry_number++;
                memcpy(paused,q,sizeof(paused));
                CHECK(gh_enemy202_move_00208be0(&walk,walker,target,elf,elf_size)!=GH_ACTOR_MOTION_OK&&
                      walk.frontier==0x218c48&&!walk.substate67_motion.active&&
                      !memcmp(paused,q,sizeof(paused))&&!memcmp(&init->random,&random,sizeof(random)));
                walker->entry.request.entry_number--;
            }
            for(unsigned retry=0;retry<2;retry++){
                CHECK(gh_enemy202_move_00208be0(&walk,walker,target,elf,elf_size)!=GH_ACTOR_MOTION_OK);
                const gh_actor_motion_call *call=&walk.substate67_motion;
                CHECK(walk.frontier==0x157c18&&call->complete&&call->release_previous&&
                      call->motion_offset==word(model_data+row)&&call->candidate_offset==word(model_data+row+4)&&
                      !call->start_frame_bits&&call->blend_frames==10&&word(q+0x5f0)==90&&
                      !memcmp(&random,&init->random,sizeof(random)));
                if(retry)CHECK(!memcmp(paused,q,sizeof(paused)));
                memcpy(paused,q,sizeof(paused));
            }
            memcpy(q,backup,sizeof(backup));*clip=old;walker->b.canonical_rate=speed;
        }
        puts("PASS EMS 218C48 home return: MD0 C0, MD4 attached 4B8, MD1 660, registration, retry and full MT");
        /* ELF436690[8]->218D04;4366E0[202-202]->218DA4;
         * variant0 reads660/664 at218DC0/218DC8. This proves the
         * walking binding only; the attached MD4 above is not a substitute. */
        for (unsigned i = 0; i < 3; i++) {
          gh_enemy_actor *walker = i == 0 ? live17.enemy202 : i == 1 ? actor : live24.enemy202;
          const unsigned row = i == 0 ? 0xc0 : 0x660;
          gh_actor_motion *clip = &walker->motion.motion;
          const gh_actor_motion old_clip = *clip;
          const float *old_rate = walker->b.canonical_rate;
          const gh_game_mt old_random = init->random;
          uint8_t *q = walker->entry.object.view.bytes;
          uint8_t backup[GH_EM202_BYTES], paused[GH_EM202_BYTES];
          memcpy(backup, q, sizeof(backup));
          CHECK(word(q + 0x564) == (i == 0   ? 0x200u
                                    : i == 1 ? 0x203u
                                             : 0x202u) &&
                !walker->timers.held && !walker->timers.loose && !walker->timers.room_weapon_handle &&
                !walker->timers.room_weapon_factory && !word(q + 0x6ec) && !word(q + 0x6f0));
          memcpy(q + 0x2f4, &(uint32_t){0x1300}, 4);
          memcpy(q + 0x16c4, &(uint32_t){8}, 4);
          memcpy(q + 0x16c0, &(float){5}, 4);
          float destination[3];
          memcpy(destination, walker->entry.object.view.alias_f0, 12);
          destination[2] += 10.0f;
          memcpy(q + 0x16a0, destination, 12);
          float heading, angle, origin[3];
          uint32_t angle_pc = 0;
          memcpy(&heading, q + 0x104, 4);
          memcpy(origin, walker->entry.object.view.alias_f0, 12);
          CHECK(!gh_player_target_angle_002da038(elf, elf_size, origin, destination, heading, 3.1415927f,
                                                 &angle, &angle_pc));
          /* 219434 may choose a turn before the very first walk sample. */
          const unsigned next_state = fabsf(angle) > 1.5707964f ? 0x01000800u : 0x00011300u;
          walker->b.canonical_rate = NULL;
          gh_enemy202_move pickup_walk = {.stage = 10, .pending_ai_pc = 0x218c48};
          memcpy(paused, q, sizeof(paused));
          walker->entry.request.entry_number++;
          CHECK(gh_enemy202_move_00208be0(&pickup_walk, walker, target, elf, elf_size) !=
                    GH_ACTOR_MOTION_OK &&
                pickup_walk.frontier == 0x218c48 && !pickup_walk.substate67_motion.active &&
                !memcmp(paused, q, sizeof(paused)) &&
                !memcmp(&old_random, &init->random, sizeof(old_random)));
          walker->entry.request.entry_number--;
          for (unsigned retry = 0; retry < 2; retry++) {
            CHECK(gh_enemy202_move_00208be0(&pickup_walk, walker, target, elf, elf_size) !=
                  GH_ACTOR_MOTION_OK);
            const gh_actor_motion_call *call = &pickup_walk.substate67_motion;
            CHECK(pickup_walk.frontier == 0x157c18 && call->complete && call->release_previous &&
                  call->current == clip &&
                  call->motion_offset == word(walker->entry.resource.bytes + row) &&
                  call->candidate_offset == word(walker->entry.resource.bytes + row + 4) &&
                  !call->start_frame_bits && call->blend_frames == 10 && call->flags == 2u * q[0x17c3] &&
                  clip->complete && clip->sequence_valid && clip->motion.offset == call->motion_offset &&
                  clip->sequence_offset == call->candidate_offset && word(q + 0x2f4) == next_state &&
                  word(q + 0x5f0) == 90 && word(q + 0x16c4) == 8 &&
                  !memcmp(&old_random, &init->random, sizeof(old_random)));
            if (retry)
              CHECK(!memcmp(paused, q, sizeof(paused)));
            memcpy(paused, q, sizeof(paused));
          }
          /* 219F04 selects 73 on arrival. The next dispatch does
             * not reselect the walk from the old mode or home row. */
          memcpy(q + 0x2f4, &(uint32_t){0x7300}, 4);
          memcpy(q + 0x16c0, &(uint32_t){0}, 4);
          gh_enemy202_move take = {.stage = 10, .pending_ai_pc = 0x23f970};
          for (unsigned attempt = 0; attempt < 2; attempt++) {
            CHECK(gh_enemy202_move_00208be0(&take, walker, target, elf, elf_size) != GH_ACTOR_MOTION_OK);
            const gh_actor_motion_call *issued = &take.substate67_motion;
            CHECK(take.frontier == 0x157c18 && issued->complete && issued->release_previous &&
                  issued->current == clip &&
                  issued->motion_offset == word(walker->entry.resource.bytes + 0x488) &&
                  issued->candidate_offset == word(walker->entry.resource.bytes + 0x48c) &&
                  !issued->start_frame_bits && issued->blend_frames == 3 &&
                  issued->flags == 2u * q[0x17c3] && clip->motion.offset == issued->motion_offset &&
                  clip->sequence_offset == issued->candidate_offset && word(q + 0x2f4) == 0x00017300u &&
                  !memcmp(&old_random, &init->random, sizeof(old_random)));
            if (attempt)
              CHECK(!memcmp(paused, q, sizeof(paused)));
            memcpy(paused, q, sizeof(paused));
          }
          clip->original_call.candidate_offset++;
          CHECK(gh_enemy202_move_00208be0(&take, walker, target, elf, elf_size) != GH_ACTOR_MOTION_OK &&
                take.frontier == 0x23f970 && !memcmp(paused, q, sizeof(paused)) &&
                !memcmp(&old_random, &init->random, sizeof(old_random)));
          clip->original_call.candidate_offset--;
          memcpy(q, backup, sizeof(backup));
          *clip = old_clip;
          walker->b.canonical_rate = old_rate;
        }
        puts(
            "PASS EMS mode8 218C48 pickup walk and 23F970: unarmed MD0 C0/C4, MD1 and MD4 660/664, real binding, owner rejection, retry and full MT");
        for(unsigned trial=0;trial<5;++trial){
            memcpy(p+0x2f4,&(uint32_t){0x6500},4);
            motion->b.sound=NULL;
            if(trial==0)p[0x2f6]=1; /* never bound the response */
            if(trial==1)p[0x2f7]=1;
            if(trial==2)actor->entry.resource.file_extent_known=0;
            if(trial==3)actor->entry.request.entry_number++;
            gh_enemy202_move response={.stage=10,.pending_ai_pc=0x2311a8};
            for(unsigned repeat=0;repeat<2;++repeat){
                CHECK(gh_enemy202_move_00208be0(&response,actor,target,elf,elf_size)!=GH_ACTOR_MOTION_OK);
                const gh_actor_motion_call *call=&response.substate67_motion;
                if(trial<4)CHECK(!call->active);
                else CHECK(response.frontier==0x2cba48&&call->complete&&
                    call->motion_offset==word(model_data+0x1c0)&&call->candidate_offset==word(model_data+0x1c4)&&
                    call->blend_frames==10&&!call->start_frame_bits&&!p[0x2f6]&&word(p+0x54c)==word(saved+0x54c));
                CHECK(!memcmp(&random,&init->random,sizeof(random)));
            }
            if(trial==2)actor->entry.resource.file_extent_known=1;
            if(trial==3)actor->entry.request.entry_number--;
        }
        memcpy(p,saved,sizeof(saved));*motion=original;
        puts("PASS EMS MD1 2311A8 original 1C0/1C4, four negatives, voice pause before 54C and phase, MT unchanged");
        gh_enemy_actor *partners_live[]={live17.enemy202,actor,live13.enemy202,live24.enemy202};
        for(unsigned i=0;i<4;i++){
            gh_enemy_actor *peer=partners_live[i];
            gh_actor_motion *clip=&peer->motion.motion;
            const gh_actor_motion original_clip=*clip;
            const unsigned row=i==2?0x948:0x1c0;
            uint8_t *q=peer->entry.object.view.bytes,backup[GH_EM202_BYTES],paused[GH_EM202_BYTES];
            memcpy(backup,q,sizeof(backup));
            memcpy(q+0x2f4,&(uint32_t){0x6500},4);
            q[0x17c3]=(uint8_t)(i&1);
            if(i&1){
                const unsigned a=word(model_data+row),b=word(model_data+row+4);
                CHECK(gh_actor_motion_parameters_supported(&clip->b,a,b,0,10,2));
                CHECK(!gh_actor_motion_parameters_supported(&clip->b,a,b,0,9,2));
                CHECK(!gh_actor_motion_parameters_supported(&clip->b,a,b+4,0,10,2));
            }
            partner_voice_probe probe={0};
            clip->b.sound=inspect_partner_cue;clip->b.sound_context=&probe;
            gh_enemy202_move response={.stage=10,.pending_ai_pc=0x2311a8};
            memcpy(paused,q,sizeof(paused));
            for(unsigned bad=0;bad<3;bad++){
                if(!bad)peer->entry.request.entry_number++;
                if(bad==1)clip->b.borrowed_resource_handle=1;
                if(bad==2)peer->entry.resource.file_extent_known=0;
                CHECK(gh_enemy202_move_00208be0(&response,peer,target,elf,elf_size)!=GH_ACTOR_MOTION_OK&&
                    response.frontier==0x2311a8&&!response.substate67_motion.active&&!probe.calls&&
                    !memcmp(q,paused,sizeof(paused))&&!memcmp(&random,&init->random,sizeof(random)));
                if(!bad)peer->entry.request.entry_number--;
                clip->b.borrowed_resource_handle=0;peer->entry.resource.file_extent_known=1;
            }
            for(unsigned retry=0;retry<2;retry++){
                CHECK(gh_enemy202_move_00208be0(&response,peer,target,elf,elf_size)!=GH_ACTOR_MOTION_OK);
                const gh_actor_motion_call *call=&response.substate67_motion;
                if(response.frontier!=0x2cba48)fprintf(stderr,"partner MD%u retry%u pc%X\n",i,retry,response.frontier);
                CHECK(response.frontier==0x2cba48&&probe.calls==retry+1&&call->complete&&call->release_previous&&
                    call->motion_offset==word(model_data+row)&&call->candidate_offset==word(model_data+row+4)&&
                    call->flags==(i&1)*2&&!call->start_frame_bits&&call->blend_frames==10&&
                    probe.cue.actor==&peer->entry.object.view&&probe.cue.model==clip->b.model&&
                    probe.cue.bank==1&&probe.cue.program==(int16_t)word(q+0x424)&&!probe.cue.other_actor&&
                    !probe.cue.part&&!probe.cue.argument7&&!probe.cue.argument8&&
                    !q[0x2f6]&&word(q+0x54c)==word(backup+0x54c)&&!memcmp(&random,&init->random,sizeof(random)));
                if(retry)CHECK(!memcmp(paused,q,sizeof(paused)));
                memcpy(paused,q,sizeof(paused));
            }
            memcpy(q,backup,sizeof(backup));*clip=original_clip;
        }
        puts("PASS 2311A8 recipients MD0/1/2/4, exact binding and voice ABI, stale owners and retry before 54C");
    }
    gh_enemy_other_move move361={0},move362={0};
    CHECK(!gh_enemy_ems_live_at(owner,held361->weapon->handle,&live361)&&live361.weapon==held361);
    CHECK(!gh_enemy_ems_live_at(owner,held362->weapon->handle,&live362)&&live362.weapon==held362);
    CHECK(!gh_enemy363_move_001c9860(&move361,live361.weapon,release_effect,&effect_bindings)&&
          move361.original_returned&&bytes361[0x2f6]==1);
    CHECK(!gh_enemy363_move_001c9860(&move362,live362.weapon,release_effect,&effect_bindings)&&
          move362.original_returned&&held362->weapon->object.view.bytes[0x2f6]==1);
    gh_audio_registry *registry=NULL;
    gh_se_voice_engine *voices=NULL;
    gh_se_mix mix;
    int unused_transport;
    CHECK(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc)&&
          !gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
          !gh_se_voice_create(registry,(gh_audio_output *)&unused_transport,&mix,&voices));
    const uint32_t handle361=held361->weapon->handle;
    uint8_t *retiring361=held361->weapon->object.view.bytes;
    CHECK(!gh_enemy_ems_mark_held_weapon_00312708(owner,stamp2_handle,voices,&frontier)&&
          (word(retiring361+0x250)&0x80000002u)==0x80000002u);
    CHECK(!gh_enemy_ems_held_weapon(owner,stamp2_handle,0)&&!held361->model.external_owner);
    gh_enemy_full_retirement retire361={0};
    gh_enemy_retire_bindings retire_bindings={.release_effect=release_effect,.effect_context=&effect_bindings};
    CHECK(gh_enemy_ems_retire_weapon_0030f8b0(owner,&retire361,handle361,&retire_bindings,&frontier)==GH_ACTOR_MOTION_UNSUPPORTED&&
          frontier==0x1c91b0&&!retire361.stage);
    /* Supply the dispatcher-completed phase to this isolated destructor fixture. */
    uint32_t aged_flags=word(retiring361+0x250)|0x60000000u;
    memcpy(retiring361+0x250,&aged_flags,4);
    gh_actor_motion_status retire_status=gh_enemy_ems_retire_weapon_0030f8b0(owner,&retire361,handle361,&retire_bindings,&frontier);
    fprintf(stderr,"361 retire status%d frontier%08x stage%u\n",retire_status,frontier,retire361.stage);
    CHECK(!retire_status&&retire361.stage==7);
    CHECK(!gh_enemy_ems_live_at(owner,handle361,&live361)&&!live361.actor);
    gh_object_view still_pinned;
    CHECK(!gh_game_objects_find(global,0x361,&still_pinned)&&still_pinned.bytes==weapon361&&still_pinned.use_count<0);
    const uint32_t handle362=held362->weapon->handle;
    uint8_t *retiring362=held362->weapon->object.view.bytes;
    CHECK(!gh_enemy_ems_mark_held_weapon_00312708(owner,stamp16_handle,voices,&frontier)&&
          !gh_enemy_ems_held_weapon(owner,stamp16_handle,0)&&!held362->model.external_owner);
    aged_flags=word(retiring362+0x250)|0x60000000u;
    memcpy(retiring362+0x250,&aged_flags,4);
    gh_enemy_full_retirement retire362={0};
    CHECK(!gh_enemy_ems_retire_weapon_0030f8b0(owner,&retire362,handle362,&retire_bindings,&frontier)&&retire362.stage==7);
    CHECK(!gh_enemy_ems_live_at(owner,handle362,&live362)&&!live362.actor&&
          !gh_game_objects_find(global,0x362,&still_pinned)&&still_pinned.bytes==weapon362&&still_pinned.use_count<0);
    gh_se_voice_destroy(voices);
    gh_audio_registry_destroy(registry);
    free(effects);free(emitters);free(esp);free(core);
    puts("PASS REL1BD0 stamps13/16, 0361/0362 first held Moves and marked physical retirements");
    CHECK(!gh_task_threads_cancel(scenario_threads,tasks.tasks[7].slot));
    gh_game_title_player *devil=NULL;
    CHECK(!gh_enemy_manager_get_00290868(init,8,&devil)&&devil);
    uint8_t *devil_bytes=devil->view.bytes;
    uint16_t original_stamp;
    memcpy(&original_stamp,devil_bytes+0x640,2);
    const uint16_t unstamped=0xff;
    memcpy(devil_bytes+0x640,&unstamped,2);
    CHECK(!gh_enemy_ems_set_actor_suspend_00275308(owner,init,devil,1,&frontier)&&
        (word(devil_bytes+0x250)&0x8000u)&&(word(devil_bytes+0x5a0)&8u));
    gh_game_title_player copied_actor=*devil;
    CHECK(gh_enemy_ems_set_actor_suspend_00275308(owner,init,&copied_actor,0,&frontier)==GH_ACTOR_MOTION_UNSUPPORTED&&
        frontier==0x275308&&(word(devil_bytes+0x250)&0x8000u));
    CHECK(!gh_enemy_ems_set_actor_suspend_00275308(owner,init,devil,0,&frontier)&&
        !(word(devil_bytes+0x250)&0x8000u)&&!(word(devil_bytes+0x5a0)&8u));
    memcpy(devil_bytes+0x640,&original_stamp,2);
    uint8_t prior_state[3],prior_dev=devil_bytes[0x614];
    memcpy(prior_state,devil_bytes+0x2f4,3);
    const uint32_t prior_dev_work=word((const uint8_t *)&work+0x5ec);
    uint32_t wait_bit=0x40000000u;
    memcpy((uint8_t *)&work+0x5ec,&wait_bit,4);
    memcpy(room.active+4,&saved_room_flags,4);
    devil_probe devil_events={.camera=soft_probe.camera};
    gh_r100_live_bindings devil_b=live_b;
    devil_b.context=&devil_events;
    devil_b.set_room_camera=devil_camera;
    devil_b.start_soft_event=devil_soft;
    devil_b.end_soft_event=devil_end;
    CHECK(!gh_r100_live_register(&tasks,&devil_b,0x2d68,-1,&frontier));
    CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status==GH_TASK_OK);
    CHECK(!devil_events.calls&&!tasks.tasks[6].devil_event_stage);
    devil_bytes[0x614]=1;
    memcpy(devil_bytes+0x2f4,(uint8_t[]){0,4,2},3); /* controlled original positive state */
    CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status==GH_TASK_OK);
    CHECK(!devil_events.calls&&tasks.tasks[6].devil_event_stage==1&&
        word(room.active+4)==(saved_room_flags|0x02000000u)&&
        word((const uint8_t *)&work+0x5ec)==0x60000000u);
    wait_bit=0x20000000u;
    memcpy((uint8_t *)&work+0x5ec,&wait_bit,4);
    CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status==GH_TASK_OK);
    CHECK(devil_events.calls==1&&tasks.tasks[6].devil_event_stage==4&&!tasks.tasks[6].frontier);
    CHECK(!(word(devil_bytes+0x250)&0x8000u)&&!(word(devil_bytes+0x5a0)&8u));
    CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status==GH_TASK_OK&&devil_events.calls==1);
    devil_bytes[0x2f6]=1;
    CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status==GH_TASK_OK&&devil_events.calls==2&&
          tasks.tasks[6].finished&&!tasks.tasks[6].frontier&&tasks.tasks[8].registered&&
          !(word((uint8_t *)&work+0x5ec)&0x20000000u));
    CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status==GH_TASK_OK&&tasks.tasks[8].entered);
    gh_at_native_unit post_devil={0};
    CHECK(!gh_scene_at_first_unit_002c30c0(&at,&post_devil));
    while(post_devil.bytes&&(post_devil.bytes[0x36]!=22||post_devil.bytes[0x37]))
        CHECK(!gh_scene_at_next_unit_002c30c8(&at,post_devil,&post_devil));
    CHECK(post_devil.bytes);
    const uint32_t post_hit=word(post_devil.bytes+0x50)|0x80000000u;
    memcpy(post_devil.bytes+0x50,&post_hit,4);
    uint8_t *row10=room.active+12+24*7,*row11=room.active+12+24*8;
    CHECK(row10[0x13]==10&&row11[0x13]==11&&!row10[0x14]&&!row11[0x14]);
    row10[0x14]=1;
    CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status==GH_TASK_OK&&devil_events.calls==2);
    const uint32_t roof_total_before=word(live_b.room_init->work.pointer);
    row11[0x14]=1;
    CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status==GH_TASK_OK);
    fprintf(stderr,"REL11B0 stage%u status%u pc%08x camera%u\n",tasks.tasks[8].post_devil_stage,
        tasks.tasks[8].status,tasks.tasks[8].frontier,devil_events.camera_calls);
    CHECK(devil_events.calls==3&&devil_events.camera_calls==1&&
          tasks.tasks[8].post_devil_stage==9&&!tasks.tasks[8].frontier&&
          !tasks.tasks[8].status&&!tasks.tasks[8].finished&&
          word(live_b.room_init->work.pointer)==roof_total_before+2u&&
          (word(room.active+4)&0x00800000u));
    /* REL11B0 completed both real factories, both StartActions and both
     * unsuspends; the original25-update sleep is now genuinely pending. */
    uint32_t app6_handles[2] = {0};
    for (unsigned i = 0; i < 2; i++) {
      gh_game_title_player *spawned = NULL;
      gh_enemy_ems_live registered = {0};
      CHECK(!gh_enemy_manager_get_00290868(init, (uint8_t)(33 + i), &spawned) && spawned &&
            !gh_enemy_ems_handle_for_actor(owner, spawned, &app6_handles[i]) && app6_handles[i] &&
            !gh_enemy_ems_live_at(owner, app6_handles[i], &registered) && registered.enemy202 &&
            registered.actor == spawned && gh_enemy_ems_lookup(owner, app6_handles[i]) == spawned);
      const gh_enemy_entry *entry = &registered.enemy202->entry;
      const uint8_t *p = spawned->view.bytes;
      const gh_actor_motion *m = &registered.enemy202->motion.motion;
      const unsigned dep = word(p + 0x564);
      CHECK(entry->handle == app6_handles[i] && entry->published && entry->b.work == &work &&
            entry->b.init == init && entry->request.object_kind == 0x202 &&
            entry->request.entry_number == 33 + i && entry->request.appearance == 6 &&
            !entry->request.dependency_flags && entry->request.dependency_kind == dep &&
            (dep == 0x200 || dep == 0x202 || dep == 0x203 || dep == 0x20a) && p[0x1650] == 6 &&
            p[0x1651] == 33 + i && (word(p + 0x640) & 0xffffu) == 33 + i &&
            word(p + 0x1644) == entry->request.flags && word(p + 0x2f4) == 0x200 &&
            (word(p + 0x16d0) & 0x20000000u) && !(word(p + 0x250) & 0x8000u) &&
            !(word(p + 0x5a0) & 8u));
      const unsigned row = dep == 0x200 ? 0x98 : dep == 0x20a ? 0x828 : 0x648;
      CHECK(registered.model == &entry->initialize.model.model && registered.model->ready &&
            gh_enemy_entry_model_has_registered_resource(registered.model) &&
            m->b.model == registered.model && m->b.work == &work &&
            m->b.resource == entry->resource.bytes && m->b.resource_bytes == entry->resource.file_extent &&
            m->bound && m->complete && m->motion.offset == word(entry->resource.bytes + row) &&
            m->sequence_offset == word(entry->resource.bytes + row + 4));
      const uint32_t next_handle = pools.next_object_handle;
      const size_t slots = pools.object_slots;
      gh_enemy_ems_set_call duplicate = {0};
      gh_game_title_player *again = spawned;
      CHECK(!gh_enemy_ems_set_002952d0(owner, &duplicate, (uint8_t)(33 + i), &again, &frontier) && !again &&
            pools.next_object_handle == next_handle && pools.object_slots == slots &&
            !gh_enemy_ems_live_at(owner, app6_handles[i], &registered) && registered.actor == spawned);
    }
    CHECK(app6_handles[0] != app6_handles[1]);
    const gh_game_mt roof_random = init->random;
    const uint32_t roof_next_handle = pools.next_object_handle;
    const size_t roof_slots = pools.object_slots;
    for (unsigned elapsed = 1; elapsed <= 25; elapsed++) {
      CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status == GH_TASK_OK);
      CHECK(tasks.tasks[8].post_devil_stage == (elapsed < 25 ? 9 : 10) && !tasks.tasks[8].finished);
      if (elapsed < 25)
        CHECK(!tasks.tasks[8].status && !tasks.tasks[8].frontier);
      else
        CHECK(tasks.tasks[8].status == GH_R100_SCRIPT_UNSUPPORTED && tasks.tasks[8].frontier == 0x14fd98 &&
              !tasks.tasks[8].frontier_relative);
      CHECK(devil_events.calls == 3 && devil_events.camera_calls == 1 &&
            word(live_b.room_init->work.pointer) == roof_total_before + 2u &&
            pools.next_object_handle == roof_next_handle && pools.object_slots == roof_slots &&
            !memcmp(&roof_random, &init->random, sizeof(roof_random)));
    }
    for (unsigned i = 0; i < 2; i++) {
      gh_enemy_ems_live still_live = {0};
      CHECK(!gh_enemy_ems_live_at(owner, app6_handles[i], &still_live) && still_live.enemy202 &&
            (word(still_live.actor->view.bytes + 0x16d0) & 0x20000000u));
    }
    row10[0x14]=row11[0x14]=0;
    CHECK(!gh_task_threads_cancel(scenario_threads,tasks.tasks[8].slot));
    /* A separate continuation starts from the verified post-sleep checkpoint;
     * the failed task above is never revived. A valid empty OM inventory is
     * the real SearchOM missing-object case, with no invented OM resources. */
    {
      gh_room_pools no_roofs = pools;
      no_roofs.vectors[3].count = 0;
      roof_tail_probe control = {0};
      gh_r100_live_tasks tail = {0};
      gh_r100_live_bindings b = devil_b;
      b.context = &control;
      b.pools = &no_roofs;
      b.object_view = NULL;
      b.camera_ended = roof_tail_wait;
      b.end_soft_event = roof_tail_end;
      b.set_effect = roof_tail_effect;
      b.program_se = roof_tail_sound;
      b.start_break = roof_tail_break;
      uint8_t *records[2] = {0}, record_before[2][24];
      uint16_t packed[2][3];
      float original_positions[2][3];
      const float positions[2][3] = {{1.25f, -2.5f, 3.75f}, {4.5f, -5.25f, 6.0f}};
      for (unsigned i = 0; i < 2; i++) {
        for (unsigned j = 0; j < room.active[8]; j++)
          if (room.active[12 + j * 24 + 0x13] == 33 + i)
            records[i] = room.active + 12 + j * 24;
        gh_game_title_player *actor = NULL;
        CHECK(records[i] && records[i][0x10] == 6 && !gh_enemy_manager_get_00290868(init, 33 + i, &actor) &&
              actor);
        memcpy(record_before[i], records[i], 24);
        memcpy(original_positions[i], actor->view.alias_f0, 12);
        /* Exact binary fractions distinguish live actor coordinates from
         * the earlier room record without a float-rounding oracle. */
        memcpy(actor->view.alias_f0, positions[i], 12);
        for (unsigned axis = 0; axis < 3; axis++)
          packed[i][axis] = (uint16_t)(int32_t)(positions[i][axis] * 20.0f);
      }
      CHECK(!gh_r100_live_register(&tail, &b, 0x11b0, -1, &frontier));
      tail.tasks[8].post_devil_stage = 10;
      CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status == GH_TASK_OK && !control.wait);
      CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status == GH_TASK_OK && control.wait == 1 &&
            tail.tasks[8].post_devil_stage == 16 && !tail.tasks[8].finished && !tail.tasks[8].status);
      for (unsigned i = 0; i < 2; i++)
        CHECK(!memcmp(records[i], record_before[i], 24));
      CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status == GH_TASK_OK && control.wait == 2 &&
            control.end == 1 && control.effect == 1 && !control.unexpected &&
            tail.tasks[8].post_devil_stage == 21 && tail.tasks[8].finished && !tail.tasks[8].status &&
            !tail.tasks[8].frontier);
      for (unsigned i = 0; i < 2; i++) {
        gh_game_title_player *actor = NULL;
        CHECK(!memcmp(records[i], packed[i], 6) && !records[i][0x10] &&
              !memcmp(records[i] + 6, record_before[i] + 6, 10) &&
              !memcmp(records[i] + 17, record_before[i] + 17, 7) &&
              !gh_enemy_manager_get_00290868(init, 33 + i, &actor) && actor &&
              !memcmp(positions[i], actor->view.alias_f0, 12));
      }
      for (unsigned repeat = 0; repeat < 2; repeat++)
        CHECK(gh_tasks_run_matching_002d52a0(&task_manager).status == GH_TASK_OK && control.wait == 2 &&
              control.end == 1 && control.effect == 1 && !control.unexpected &&
              pools.next_object_handle == roof_next_handle && pools.object_slots == roof_slots &&
              !memcmp(&roof_random, &init->random, sizeof(roof_random)));
      for (unsigned i = 0; i < 2; i++) {
        gh_game_title_player *actor = NULL;
        CHECK(!gh_enemy_manager_get_00290868(init, 33 + i, &actor) && actor);
        memcpy(actor->view.alias_f0, original_positions[i], 12);
        memcpy(records[i], record_before[i], 24);
      }
    }
    memcpy(devil_bytes+0x2f4,prior_state,3);
    devil_bytes[0x614]=prior_dev;
    memcpy((uint8_t *)&work+0x5ec,&prior_dev_work,4);
    memcpy(room.active+4,&saved_room_flags,4);
    puts("PASS original REL2D68 flag/order and stamp8 unsuspend and original virtual275308, wait until DevilEvent clears, and register the real REL11B0 successor");
    CHECK(!gh_task_threads_destroy(scenario_threads)&&!gh_r100_init_release(&room_runtime));
    CHECK(!gh_scene_at_units_release(&at));
    CHECK(!gh_enemy_ems_release_native(&owner,&frontier)&&!owner&&!frontier);
    CHECK(!gh_collision_pairs_sweep_002ba250(&pairs,&frontier));
    CHECK(!gh_collision_pairs_sweep_002ba250(&pairs,&frontier));
    CHECK(!init->enemy_top&&!init->enemy_last&&gh_collision_solid_units_empty(&solids)&&!gh_collision_pair_shapes_have_live(&pairs));
    CHECK(gh_heap_used(heap)==baseline&&!fesetround(FE_TONEAREST));
    CHECK(!gh_collision_scroll_mutation_release(&scroll));
    gh_scene_ray_triangle_state_release(&actors);
    CHECK(!gh_game_object_pool_release_001fdfa8(init,&frontier)&&!gh_collision_pairs_release(&pairs));
    CHECK(!gh_game_cockpit_destroy(cockpit));
    gh_id_runtime_destroy(runtime);
    gh_game_objects_destroy(room_objects);
    gh_game_objects_destroy(global);
    CHECK(!gh_game_world_light_release_presets(&light)&&!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
    gh_disc_close(disc);
    free(weapon361);free(weapon362);free(weapon_data);free(aux);free(heavy);free(init);free(id);free(elf);free(language_data);free(model_data);free(room_data);
    puts("PASS actual R100 BGM roster/death/priority and eleven EMS actors, attached weapon, retry, full 2A2/held363 Moves, AT1 live/absent GetPos, AT1/AT2 survivor gates, kind0 and the real A00 room camera, and AT3 SetEm31/32, Goto, unsuspend, duplicate gates and scoped release");
    return 0;
}
