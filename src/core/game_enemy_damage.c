#include "game_actor_motion_arena_md2.h"
#include "game_enemy_placement_flags.h"
#include "game_actor_motion_md1_recoil.h"
#include "game_actor_sequence.h"
#include "game_actor_motion_arena_boss.h"
#include "game_enemy_damage.h"
#include "game_actor_motion_r702_md0_transition.h"
#include "game_enemy_r704.h"
#include "game_actor_motion_r104_wall.h"
#include "game_player_frame.h"
#include "game_enemy_recovery_rows.h"
#include "game_enemy_home_rows.h"
#include "game_enemy_md2_take.h"
#include "game_actor_motion_r103_md2_jump_air.h"
#include "game_enemy_counter_timer.h"
#include "registered_em27_room363.h"
#include "registered_exchanged_pickup.h"
#include "game_enemy_move.h"
#include "game_effect_create.h"
#include "native_frontier_summary.h"
#include "game_enemy_row2.h"
#include "game_actor_motion_r202_escort.h"
#include "game_actor_motion_r202_melee.h"
#include "game_actor_motion_late_take.h"
#include "game_camera.h"
#include "frame_state.h"
#include "game_hitarea_frame.h"
#include "game_om303.h"
#include "game_om307.h"
#include "game_actor_external_parent.h"
#include "game_om_frame.h"
#include "game_om364_runtime_owner.h"
#include "game_player_targets.h"
#include "game_player_attack_hitarea.h"
#include <fenv.h>
#include <math.h>
#include <string.h>
#ifdef GH_NATIVE_STARTUP_QA
#include <stdio.h>
#endif

static uint16_t half(const uint8_t *p) {
    return (uint16_t)(p[0] | (uint16_t)p[1] << 8);
}

static uint32_t word(const uint8_t *p) {
    uint32_t value;
    memcpy(&value, p, sizeof(value));
    return value;
}

static gh_actor_motion_status stop(uint32_t *frontier, uint32_t entry) {
    *frontier = entry;
    return GH_ACTOR_MOTION_UNSUPPORTED;
}

#ifdef GH_NATIVE_STARTUP_QA
static gh_actor_motion_status damage_stop_at(uint32_t *frontier, uint32_t entry,
        const char *caller, unsigned line) {
    fprintf(stderr, "QA_ENEMY_DAMAGE_STOP {\"file\":\"game_enemy_damage.c\",\"line\":%u,"
        "\"function\":\"%s\",\"pc\":\"%08X\"}\n", line, caller, (unsigned)entry);
    return stop(frontier, entry);
}
#define stop(frontier, entry) damage_stop_at((frontier), (entry), __func__, __LINE__)
#endif

static gh_actor_motion_status guarded_damage_stop(uint32_t *frontier,uint32_t pc,
    const char *guard,const char *function,unsigned line,const gh_enemy202_hit_call *call,
    const gh_enemy_entry *entry,const gh_hitarea_object *body,
    const gh_title_player_view *source,const gh_title_player_view *player,unsigned rank)
{
    gh_native_frontier_summary record={
        .guard=guard,.function=function,.file="game_enemy_damage.c",.line=line,.stage=call->phase,.rank=rank,.frontier=pc,
        .receiver=&entry->object.view,.receiver_handle=entry->handle,
        .receiver_handle_known=entry->handle!=0,.source=source,.player=player,
        .room=entry->b.work?entry->b.work->room:0,
        .work_clock=entry->b.work?word((const uint8_t *)entry->b.work+0x210):0,
        .work_known=entry->b.work!=NULL,.contact=body->bytes,.contact_size=body->size,
        .heat_known=entry->b.init!=NULL,.heat_active=entry->b.init?entry->b.init->heat[0x10]:0,
        .call_effect_known=1,.call_effect=call->effect,.manager_known=entry->b.init!=NULL,
        .manager=entry->b.init?word(entry->b.init->enemies+0x514):0};
    /* Keep the existing QA source location at the actual rejected guard. */
#ifdef GH_NATIVE_STARTUP_QA
    const gh_actor_motion_status status=damage_stop_at(frontier,pc,function,line);
#else
    const gh_actor_motion_status status=stop(frontier,pc);
#endif
    record.status=(unsigned)status;
    gh_native_frontier_emit(&record);
    return status;
}

#ifdef GH_NATIVE_STARTUP_QA
static void qa_stamp8_take(const char *where,const gh_enemy_actor *enemy,const uint8_t *p,
    const gh_hitarea_object *body,const gh_title_player_view *source,const gh_title_player_view *owner,
    const gh_title_player_view *player,unsigned rank,unsigned phase,unsigned hit_probe_selector,
    unsigned ordinary_punch,unsigned opening_pair,unsigned triangle)
{
    const unsigned effect=half(body->bytes+0x46),hp=half(p+0x54a),dependency=word(p+0x564),flags=half(p+0x3ac);
    char source_kind_json[12]="null";
    if(source&&source->bytes&&source->size>=0x300)
        snprintf(source_kind_json,sizeof(source_kind_json),"%u",half(source->bytes+0x2fe));
            if(enemy->entry.b.work&&enemy->entry.b.work->room==0x100&&
               (half(p+0x640)==8||half(p+0x640)==10||half(p+0x640)==11))
                fprintf(stderr,"%s {\"where\":\"%s\",\"work_clock\":%u,\"rank\":%u,\"phase\":%u,"
                    "\"effect\":%u,\"power\":%u,\"bank\":%u,\"program\":%u,\"take_flags\":%u,"
                    "\"source_is_player\":%u,\"source_kind\":%s,\"source_vtable\":%u,\"source_size\":%zu,"
                    "\"player_state\":%u,\"player_skill\":%u,\"player_raw_vtable\":%u,\"player_boost\":%u,"
                    "\"body_owner_is_enemy\":%u,\"body_owner_bytes_same\":%u,\"request_kind\":%u,\"request_dep\":%u,"
                    "\"request_stamp\":%u,\"receiver_state\":%u,\"hp\":%u,\"appearance\":%u,\"home\":%u,"
                    "\"receiver_vtable\":%u,\"receiver_raw_vtable\":%u,\"receiver_kind\":%u,\"dependency\":%u,"
                    "\"sequence_flags\":%u,\"drain_bits\":%u,\"cooldown_bits\":%u,\"block_bits\":%u,\"armor_bits\":%u,"
                    "\"flags16d0\":%u,\"flags16d4\":%u,\"heat_active\":%u,\"pressure\":%u,\"pressure_timer\":%u,"
                    "\"counter17b9\":%u,\"dodge17ba\":%u,\"threshold17bb\":%u,\"counter17bc\":%u,\"pressure17bd\":%u,\"counter_count\":%u,\"counter_threshold\":%u,"
                    "\"saved_hp\":%u,\"resistance_bits\":%u,\"face_bits\":%u,\"take_timer\":%u,"
                    "\"hit_probe_selector\":%u,\"ordinary_punch\":%u,\"opening_pair\":%u,\"triangle\":%u,"
                    "\"rng_index\":%u,\"rng_block\":%u}\n",
                    half(p+0x640)==8?"QA_R100_STAMP8_TAKE_PHASE0":half(p+0x640)==10?"QA_R100_STAMP10_TAKE_PHASE0":"QA_R100_STAMP11_TAKE_PHASE0",
                    where,word((const uint8_t*)enemy->entry.b.work+0x210),rank,phase,effect,word(body->bytes+0x4c),
                    word(body->bytes+0x40),half(body->bytes+0x44),word(body->bytes+0x60),source==player,
                    source_kind_json,source?source->original_vtable214:0,source?source->size:0,
                    word(player->bytes+0x2f4),word(player->bytes+0x5e8),word(player->bytes+0x214),word(player->bytes+0x5fc),
                    owner==&enemy->entry.object.view,owner&&owner->bytes==p,enemy->entry.request.object_kind,
                    enemy->entry.request.dependency_kind,enemy->entry.request.entry_number,word(p+0x2f4),hp,p[0x1650],word(p+0x16c4),
                    enemy->entry.object.view.original_vtable214,word(p+0x214),half(p+0x2fe),dependency,flags,
                    word(p+0x770),word(p+0x54c),word(p+0x1740),word(p+0x1734),word(p+0x16d0),word(p+0x16d4),
                    body->state->heat[0x10],word(p+0x16e8),word(p+0x16ec),p[0x17b9],p[0x17ba],p[0x17bb],p[0x17bc],p[0x17bd],p[0x17bf],p[0x17c1],
                    word(p+0x17ac),word(p+0x17cc),word(p+0x760),half(p+0x17ca),hit_probe_selector,ordinary_punch,
                    opening_pair,triangle,enemy->entry.b.init->random.index,enemy->entry.b.init->random.words[0]);
    if(enemy->entry.b.work&&enemy->entry.b.work->room==0x100&&(half(p+0x640)==10||half(p+0x640)==11)){
        const gh_enemy_entry *entry=&enemy->entry;
        const gh_actor_model *model=&entry->initialize.model.model;
        const gh_actor_motion *motion=&enemy->motion.motion;
        const gh_game_objects *holder=entry->resource_from_room?entry->b.room_objects:entry->b.global_objects;
        gh_object_view held={0};gh_bundle_entry md={0};
        const int held_ok=holder&&!gh_game_objects_find(holder,entry->request.object_kind,&held);
        const int md_ok=entry->resource.bytes&&entry->resource.file_extent_known&&
            entry->resource.file_extent<=entry->resource.size&&
            !gh_enemy_bundle_find(entry->resource.bytes,entry->resource.file_extent,"MD",entry->initialize.model.occurrence,&md);
        fprintf(stderr,"%s {\"work_clock\":%u,\"handle\":%u,\"published\":%u,"
            "\"registered_model\":%u,\"default_counter_model\":%u,\"model_resource_same\":%u,"
            "\"model_root_same\":%u,\"model_work_same\":%u,\"motion_model_same\":%u,\"model_motion_owner_same\":%u,"
            "\"motion_resource_same\":%u,\"extent\":%zu,\"binding_bytes\":%zu,\"motion_size\":%zu,"
            "\"holder_same\":%u,\"holder_extent_same\":%u,\"occurrence\":%u,\"md_script_same\":%u,"
            "\"body_group\":%u,\"body_index\":%u,\"body_serial\":%u,\"body_generation_same\":%u,"
            "\"request_flags\":%u,\"dependency_flags\":%u,\"request_appearance\":%u}\n",
            half(p+0x640)==10?"QA_R100_STAMP10_TAKE_OWNER":"QA_R100_STAMP11_TAKE_OWNER",
            word((const uint8_t *)entry->b.work+0x210),entry->handle,entry->published,
            gh_enemy_entry_model_is_registered(model),gh_enemy_entry_model_is_default_counter(model),
            entry->initialize.model.resource==entry->resource.bytes,model->root.bytes==p,model->work==entry->b.work,
            motion->b.model==model,model->motion_owner==motion,motion->b.resource==entry->resource.bytes,
            entry->resource.file_extent,motion->b.resource_bytes,motion->motion.size,
            held_ok&&held.bytes==entry->resource.bytes,held_ok&&held.file_extent_known&&held.file_extent==entry->resource.file_extent,
            entry->initialize.model.occurrence,md_ok&&md.bytes==model->script.bytes&&md.size==model->script.size,
            body->group,body->index,body->serial,body->generation==entry->b.init->hitarea_generation,
            entry->request.flags,entry->request.dependency_flags,entry->request.appearance);
    }
}
#endif

static int r100_stamp19(const gh_enemy_actor *enemy, const uint8_t *actor) {
    return word(actor + 0x564) == 0x203 && half(actor + 0x640) == 19 &&
        enemy->entry.b.work && (uint16_t)enemy->entry.b.work->room == 0x100;
}

static int r100_at2_em03(const gh_enemy_actor *enemy, const uint8_t *actor) {
    return enemy->entry.b.work && enemy->entry.b.work->room == 0x100 &&
        word(actor + 0x564) == 0x203 && word(actor + 0x16c4) == 6 &&
        ((half(actor + 0x640) == 5 && actor[0x1650] == 2) ||
         (half(actor + 0x640) == 11 && actor[0x1650] == 5));
}

static int r100_west_em00(const gh_enemy_actor *enemy,const uint8_t *actor)
{
    if(!enemy->entry.b.work||enemy->entry.b.work->room!=0x100||
       enemy->entry.object.view.size<0x16c8||word(actor+0x564)!=0x200)return 0;
    const unsigned stamp=half(actor+0x640);
    const uint32_t home_mode=word(actor+0x16c4);
    return (stamp==3&&actor[0x1650]==2&&home_mode==6)||
        (stamp==10&&actor[0x1650]==5&&home_mode==6)||
        (stamp==31&&!actor[0x1650]&&!home_mode);
}

static int released_formation_triangle_take(const gh_enemy_actor *,const uint8_t *);

static int r100_west_em02_em03(const gh_enemy_actor *enemy, const uint8_t *actor) {
    if(released_formation_triangle_take(enemy,actor))return 1;
    if (!enemy->entry.b.work || enemy->entry.b.work->room != 0x100 ||
        enemy->entry.object.view.size < 0x16c8)
        return 0;
    const unsigned stamp = half(actor + 0x640);
    const uint32_t dependency = word(actor + 0x564);
    const uint32_t mode = word(actor + 0x16c4);
    const unsigned appearance = actor[0x1650];
    const int approach = mode == 2 && appearance == 0 &&
        ((stamp == 29 && dependency == 0x202) || (stamp == 30 && dependency == 0x203));
    const int formation = mode == 6 && appearance == 2 &&
        ((stamp == 4 && dependency == 0x202) || (stamp == 5 && dependency == 0x203));
    const int at3 = mode == 0 && appearance == 0 && stamp == 32 && dependency == 0x202;
    return approach || formation || at3;
}

static int r100_stamp20(const gh_enemy_actor *enemy, const uint8_t *actor) {
    return word(actor + 0x564) == 0x200 && half(actor + 0x640) == 20 &&
        enemy->entry.b.work && (uint16_t)enemy->entry.b.work->room == 0x100;
}

static int r100_stamp8(const gh_enemy_actor *enemy, const uint8_t *actor) {
    return word(actor + 0x564) == 0x200 && half(actor + 0x640) == 8 &&
        enemy->entry.b.work && (uint16_t)enemy->entry.b.work->room == 0x100;
}

/* The certified ordinary Give07 path and its retained 208BE0 suffix only
 * branch on SEQ 8/4/24/100 (20A314,20B528,20B7B8,20B960 and the counter
 * probes). Bit800 is not owner identity. Preserve every orthogonal guest bit;
 * reject the amplified/alternate reaction branches not covered by this path. */
static int ordinary_square_sequence(const uint8_t *actor)
{
    return !(half(actor + 0x3ac) & 0x012cu);
}

/* Actual rank2 Square Take returns true in 01/00/00. The retained typed
 * body/source authenticates its original score/stun/impact continuation. */
static int r100_stamp8_square_post(const gh_enemy_actor *enemy,const uint8_t *p,
    const gh_hitarea_object *body)
{
    if(!r100_stamp8(enemy,p)||enemy->entry.request.object_kind!=0x202||
       enemy->entry.request.dependency_kind!=0x200||enemy->entry.request.entry_number!=8||
       enemy->entry.object.view.size<0x1944||enemy->entry.object.view.original_vtable214!=0x4479c8||
       word(p+0x214)!=0x4479c8||half(p+0x2fe)!=0x202||p[0x1650]!=5||word(p+0x16c4)||
       word(p+0x2f4)!=1||!half(p+0x54a)||!ordinary_square_sequence(p)||
       word(p+0x16d0)!=0x04200202||word(p+0x16d4)!=0x08000400||
       !body->bytes||body->size<0x64||body->fallback||body->group!=2||
       body->state!=enemy->entry.b.init||body->state->heat[0x10]||
       half(body->bytes+0x46)!=7||word(body->bytes+0x40)||word(body->bytes+0x60)!=3)
        return 0;
    gh_title_player_view *owner=NULL;const gh_title_player_view *source=NULL;
    if(gh_hitarea_object_actor(body,&owner)||owner!=&enemy->entry.object.view||
       gh_hitarea_object_last_hit_actor(body,&source)||!source||!source->bytes||source->size<0x15f8||
       source->original_vtable214!=0x41d220||word(source->bytes+0x214)!=0x41d220||
       half(source->bytes+0x2fe)!=0x100||word(source->bytes+0x5fc)||
       (word(source->bytes+0x2f4)!=0xb00&&word(source->bytes+0x2f4)!=0x10b00))return 0;
    const unsigned skill=word(source->bytes+0x5e8),power=word(body->bytes+0x4c),program=half(body->bytes+0x44);
    return word(p+0x17b4)==power&&word(p+0x17ac)==half(p+0x54a)+power&&
        ((skill==0&&power==3&&program==100)||((skill==4||skill==10)&&power==4&&program==100)||
         (skill==13&&power==6&&program==10));
}

static int r103_first_wave_em00(const gh_enemy_actor *enemy)
{
    return enemy->entry.b.work && enemy->entry.request.dependency_kind == 0x200 &&
        gh_enemy204_is_r103_entry(&enemy->entry.request, enemy->entry.b.work->room);
}

static int r103_arena_punch_target(const gh_enemy_actor *enemy,uint32_t dependency)
{
    return enemy->entry.b.work && enemy->entry.request.dependency_kind==dependency &&
        (dependency==0x200||dependency==0x203) &&
        gh_enemy204_is_r103_entry(&enemy->entry.request,enemy->entry.b.work->room);
}

static int r103_arena_em0a(const gh_enemy_actor *enemy,const uint8_t *actor)
{
    return enemy->entry.b.work&&word(actor+0x564)==0x20a&&
        enemy->entry.request.dependency_kind==0x20a&&
        gh_enemy204_is_r103_entry(&enemy->entry.request,enemy->entry.b.work->room);
}

static int r103_boss_player_strike_target(const gh_enemy_actor *enemy,const uint8_t *actor)
{
    const uint32_t dependency=word(actor+0x564);
    return enemy->entry.b.work&&dependency>=0x214&&dependency<=0x215&&
        enemy->entry.request.dependency_kind==dependency&&enemy->entry.request.entry_number==dependency-0x214&&
        gh_enemy204_is_r103_entry(&enemy->entry.request,enemy->entry.b.work->room);
}

static int r101_side_arena_punch(const gh_enemy_actor *enemy,const uint8_t *actor,uint16_t effect)
{
    const unsigned stamp=half(actor+0x640);
    const uint32_t dependency=word(actor+0x564);
    return effect==7&&enemy->entry.b.work&&enemy->entry.b.work->room==0x101&&
        enemy->entry.object.view.size>0x1650&&actor[0x1650]==6&&
        enemy->entry.request.entry_number==stamp&&enemy->entry.request.dependency_kind==dependency&&
        ((dependency==0x200&&(stamp==0x16||stamp==0x18))||
         (stamp==0x27&&dependency==0x202)||(dependency==0x203&&(stamp==0x20||stamp==0x28))||
         (dependency==0x20f&&gh_enemy202_is_r101_em0f_stamp(stamp)));
}

/* 274238's ordinary timer table is shared by registered default EMS and
 * R103's EM04 MD0/MD1 occurrences. Keep resource/ledger authentication in one
 * production capability instead of adding a contact or stamp exception. */
static int em56_counter_source(const gh_actor_model *model)
{
  const gh_late_boss *profile = gh_late_take_profile(model);
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!profile || profile->dependency != 0x256 || !m || m->b.model != model)
    return 0;
  const uint8_t *p = model->root.bytes;
  const unsigned power = gh_late_take_word(p + 0x17b4);
  if (power == 3 && gh_late_square_call(m))
    return 1;
  if (power != 3 && power != 4)
    return 0;
  const unsigned before = gh_late_take_word(p + 0x17ac), hp = gh_late_take_half(p + 0x54a);
  if (!before || before > gh_late_take_half(p + 0x548) || (hp != before && before != hp + power))
    return 0;
  if (gh_late_square_call(m))
    return 1;
  /* D140 refunds17AC before274238 publishes6900. The original
   * front C1 is still issued while its real CORE7C call may retry;
   * do not recertify it as the newly selected counter motion. */
  if (gh_late_take_half(p + 0x2f4) != 0x6900 || p[0x2f6] > 1 || p[0x2f7] > 1 || hp != before ||
      !gh_r406_ranged_binding(&m->b) || m->b.work->room != 0x806 || !m->bound || !m->complete ||
      !m->sequence_valid || m->step_stage || m->sequence_stage || m->sequence_pending ||
      m->blend_frames != 2 || m->flags != 2u * p[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(model->enemy_entry, m, 2, 1, 0))
    return 0;
  for (unsigned heavy = 0; heavy < 2; heavy++)
    for (unsigned k = 0; k < (heavy ? 4u : 3u); k++) {
      const unsigned row = gh_em56_front_row(heavy, k);
      if (m->motion.offset == gh_late_take_word(m->b.resource + row) &&
          m->sequence_offset == gh_late_take_word(m->b.resource + row + 4))
        return 1;
    }
  return 0;
}

static int ordinary_counter_model(const gh_actor_model *model)
{
 if(em56_counter_source(model))return 1;
 if(gh_enemy_entry_model_is_default_counter(model))return 1;
 if(model&&model->motion_owner&&model->motion_owner->b.model==model&&
    (gh_r700_em0d25_owner(&model->motion_owner->b)||
     gh_r700_em24_recovery_binding(&model->motion_owner->b)))return 1;
 if(!gh_enemy_entry_model_has_registered_resource(model))return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 return entry->b.work&&gh_enemy204_is_r103_entry(&entry->request,entry->b.work->room)&&
    (entry->request.dependency_kind==0x200||entry->request.dependency_kind==0x203)&&
    entry->initialize.model.occurrence==(entry->request.dependency_kind==0x203?1u:0u);
}

static int boosted_md1_kick(const gh_enemy_actor *,const uint8_t *,const gh_title_player_view *);

/* The original EM00 probes consume the published Give, not room or later
 * player skill. Authenticate this unarmed selector profile through its owner. */
static int registered_default_contact_domain(const gh_enemy_actor *enemy,const uint8_t *actor,uint16_t effect,int amplified,const gh_om_object *room_weapon)
{
 if((effect!=7&&effect!=0x12&&effect!=0x2a)||!enemy||enemy->entry.object.view.bytes!=actor||enemy->entry.object.view.size<=0x17bd)return 0;
 const gh_enemy_entry *entry=&enemy->entry;const gh_actor_model *model=&entry->initialize.model.model;
 const gh_hitarea_object *body=&enemy->hitareas.units[0];
 const gh_title_player_view *source=NULL;gh_title_player_view *owner=NULL;
 /* 20A178 dispatches the published Take independently of +6EC. EM02
  * keeps its 0/1/1/1/1 selectors when 26AB20 owns an attached OM363.
  * A stale registration cannot be treated as an empty hand. */
 const gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon(&enemy->timers);
 const int activation=effect==0x2a;
 if(activation&&(!amplified||!held||room_weapon||entry->request.dependency_kind!=0x203))return 0;
 const int equipped=entry->request.dependency_kind==0x202&&enemy->timers.held;
 const int dropped=entry->request.dependency_kind==0x202&&enemy->timers.loose;
 if(dropped&&(equipped||room_weapon||enemy->timers.room_weapon_drop_stage||
    !gh_registered_em02_loose363(entry,gh_enemy_timers_loose_weapon_runtime(&enemy->timers))||
    !gh_enemy_entry_model_has_registered_resource(model)))return 0;
 if(equipped&&(room_weapon||enemy->timers.room_weapon_drop_stage||
    !gh_registered_em02_held363(entry,held)||!gh_enemy_entry_model_has_registered_resource(model)))return 0;
 if(!ordinary_counter_model(model)||model->root.bytes!=actor||
    (entry->request.dependency_kind!=0x200&&entry->request.dependency_kind!=0x202&&entry->request.dependency_kind!=0x203)||entry->request.dependency_flags||
    (entry->request.dependency_kind==0x202&&!equipped&&(amplified||room_weapon||
     (effect!=7&&!(effect==0x12&&(dropped||gh_enemy_md4_interrupted_sample(enemy))))))||
    word(actor+0x564)!=entry->request.dependency_kind||
    word(actor+0x214)!=entry->object.view.original_vtable214||
    enemy->motion.motion.b.model!=model||enemy->motion.motion.b.resource!=entry->resource.bytes||
    enemy->motion.motion.b.resource_bytes!=entry->resource.file_extent||word(actor+0x6ec)||
    (!equipped&&!amplified&&held)||
    (room_weapon?gh_enemy_timers_room_weapon(&enemy->timers)!=room_weapon:
     enemy->timers.room_weapon_factory||enemy->timers.room_weapon_handle||enemy->timers.room_weapon_stage)||
    actor[0x17b9]!=(entry->request.dependency_kind==0x200?1:0)||actor[0x17ba]!=1||actor[0x17bb]!=1||actor[0x17bc]!=1||actor[0x17bd]!=1||
    !enemy->hitareas.created[0]||body->fallback||body->group!=2||body->state!=entry->b.init||
    !body->bytes||body->size<0x64||gh_hitarea_object_actor(body,&owner)||owner!=&entry->object.view||
    gh_hitarea_object_last_hit_actor(body,&source)||!source||source->size<0x1684||
    source->original_vtable214!=0x41d220||word(source->bytes+0x214)!=0x41d220||half(source->bytes+0x2fe)!=0x100||
    body->state->heat[0x10]!=activation||
    (word(source->bytes+0x5fc)&&(effect!=0x12||room_weapon||held||amplified||
       !boosted_md1_kick(enemy,actor,source)))||
    half(body->bytes+0x46)!=effect||word(body->bytes+0x40)||word(body->bytes+0x60)!=3)return 0;
 /* 20A4CC..20A574 does not test +6EC. Keep ordinary unarmed probes
  * separate; the amplified caller can retain a real 26AB20-bound OM361. */
 if(held&&!equipped&&(!amplified||!gh_registered_equipment_owner(entry,held,0x361)))return 0;
 const uint32_t power=word(body->bytes+0x4c);const unsigned program=half(body->bytes+0x44);
 if(activation)return power==5&&program==10;
 return effect==0x12?(power==12&&program==10):
    ((power==3||power==4)&&program==100)||(power==6&&program==10);
}

/* Keep the existing unarmed/held361 profile independent of room pickups. */
static int registered_default_contact_profile(const gh_enemy_actor *enemy,const uint8_t *actor,uint16_t effect,int amplified)
{
 return registered_default_contact_domain(enemy,actor,effect,amplified,NULL);
}

/* 26B1E8 leaves the exchanged MD0 in mode 8. A suspended drop or a
 * stale typed slot is not a completed unarmed handoff. */
int gh_enemy_em27_unarmed_exchange(const gh_enemy_actor *enemy)
{
 if(!enemy||!enemy->entry.b.work||enemy->entry.b.work->room!=0x102||
    !gh_registered_exchanged_pickup_owner(&enemy->entry,&enemy->motion.motion))return 0;
 const gh_enemy_timers *t=&enemy->timers;
 const uint8_t *p=enemy->entry.object.view.bytes;
 return !t->held&&!t->room_weapon_factory&&!t->room_weapon_handle&&!t->room_weapon_stage&&
    !t->room_weapon_drop_stage&&!word(p+0x6e4)&&!word(p+0x6e8)&&!word(p+0x6ec);
}

/* 21FD50's 4CC C1 belongs to the real 26AB20 room OM363 attachment.
 * The guest+6EC stays zero in the native typed representation; neither a
 * raw value nor an unregistered lookalike can supply this certificate. */
int gh_enemy_room363_attached(const gh_enemy_actor *enemy)
{
 if(!enemy||enemy->timers.held||!enemy->entry.b.work||enemy->entry.b.work->room!=0x102||
    enemy->entry.request.dependency_kind!=0x200)return 0;
 const gh_om_object *weapon=gh_enemy_timers_room_weapon(&enemy->timers);
 if(!weapon||!weapon->initialization||!enemy->timers.room_weapon_factory)return 0;
 const gh_enemy_entry *entry=&enemy->entry;const gh_actor_model *model=&entry->initialize.model.model;
 const gh_om_factory *factory=enemy->timers.room_weapon_factory;
 const gh_actor_model *child=&weapon->initialization->model;
 gh_actor_model *canonical=NULL;const uint8_t *parent=NULL;
 if(factory->bindings.pools!=entry->b.pools||factory->bindings.work!=entry->b.work||!factory->bindings.initializer||
    factory->bindings.initializer->init!=entry->b.init||factory->bindings.initializer->work!=entry->b.work||
    gh_om_factory_model_at(factory,weapon->handle,&canonical)||canonical!=child||
    child->external_parent!=model||child->external_parent_index!=16||child->external_owner!=weapon||
    gh_actor_model_external_parent_at(child,0,&parent)||model->part_count<=16||parent!=model->parts[16].bytes||
    child->work!=entry->b.work||child->pools!=entry->b.pools||
    child->root.bytes!=weapon->view.bytes||child->root.alias_f0!=weapon->view.alias_f0||
    !weapon->resource_manager||!weapon->resource.bytes||!weapon->resource.file_extent_known||
    weapon->resource.file_extent>weapon->resource.size||weapon->resource.source.owner!=weapon->resource_manager||
    gh_game_objects_validate_source(weapon->resource_manager,&weapon->resource.source,weapon->resource.bytes,weapon->resource.file_extent)||
    word(weapon->view.bytes+0x214)!=0x42aa98||half(weapon->view.bytes+0x2fe)!=0x363)return 0;
 return 1;
}

/* The hit sound runs before the new knockdown C1 replaces this clip. */
static int registered_room363_clip(const gh_actor_model *model,unsigned row)
{
 if(row!=0x4cc&&row!=0x5e0&&row!=0x7a4&&row!=0x7ac)return 0;
 const unsigned blend=row==0x4cc?2:row==0x5e0?5:10;
 if(!model||!model->work||model->work->room!=0x102||!model->motion_owner||
    !gh_enemy_entry_model_is_default_counter(model)||!gh_enemy_entry_model_has_registered_resource(model))return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 const gh_actor_motion *motion=model->motion_owner;const gh_actor_motion_invocation *call=&motion->original_call;
 const gh_object_view *resource=&entry->resource;
 if(entry->request.dependency_kind!=0x200||entry->request.dependency_flags||
    entry->initialize.model.occurrence||motion->b.model!=model||motion->b.work!=model->work||
    motion->b.resource!=resource->bytes||motion->b.resource_bytes!=resource->file_extent||
    !resource->bytes||resource->file_extent<row+8||
    motion->b.borrowed_resource_owner||motion->b.borrowed_resource_entry||motion->b.borrowed_resource_pools||
    motion->b.borrowed_resource_handle||motion->b.borrowed_resource_snapshot_known||
    !motion->bound||!motion->complete||!motion->sequence_valid||
    motion->motion.bytes!=resource->bytes||motion->motion.offset!=word(resource->bytes+row)||
    motion->sequence_offset!=word(resource->bytes+row+4)||motion->start_frame_bits||motion->blend_frames!=blend||motion->flags||
    !call->complete||call->model!=model||call->work!=entry->b.work||call->resource!=resource->bytes||
    call->resource_bytes!=resource->file_extent||call->motion_offset!=motion->motion.offset||
    call->candidate_offset!=motion->sequence_offset||call->start_frame_bits||call->blend_frames!=blend||call->flags||call->release_previous!=1)return 0;
 return 1;
}

int gh_enemy_room363_take_clip(const gh_actor_model *model)
{
 return registered_room363_clip(model,0x4cc);
}

/* Give12 at 20B988 can be published after 253DE8 bound 5E0. The
 * retained hit is attached to the same owner even after HP is updated. */
static int registered_room363_fall_contact(const gh_enemy_actor *enemy,const uint8_t *p)
{
 return gh_enemy_room363_attached(enemy)&&enemy->entry.object.view.bytes==p&&
    enemy->entry.initialize.model.model.motion_owner==&enemy->motion.motion&&
    word(p+0x2f4)==0x00010701u&&half(p+0x3ac)==4&&(word(p+0x16d0)&0x1000u)&&
    !(word(p+0x16d0)&0x80e020u)&&!(word(p+0x16d4)&0x180040u)&&
    registered_room363_clip(&enemy->entry.initialize.model.model,0x5e0)&&
    registered_default_contact_domain(enemy,p,0x12,1,gh_enemy_timers_room_weapon(&enemy->timers));
}

/* 20B630 can run while landing or while the next 257948 get-up is
 * still active. A failed counter restarts 0701 without replacing C1 yet. */
static int registered_room363_ground_contact(const gh_enemy_actor *enemy,const uint8_t *p)
{
 if(!gh_enemy_room363_attached(enemy)||enemy->entry.object.view.bytes!=p||
    enemy->entry.initialize.model.model.motion_owner!=&enemy->motion.motion||
    (word(p+0x16d0)&0x80e020u)||(word(p+0x16d4)&0x180040u)||
    !registered_default_contact_domain(enemy,p,0x12,1,gh_enemy_timers_room_weapon(&enemy->timers)))return 0;
 const gh_actor_model *m=&enemy->entry.initialize.model.model;
 const unsigned flags=half(p+0x3ac),state=word(p+0x2f4);
 const int restarted=state==0x701&&word(p+0x17b4)==12&&word(p+0x17ac)>0&&
    half(p+0x54a)==(word(p+0x17ac)>12?word(p+0x17ac)-12:0);
 if(flags==0x218&&(state==0x10701||restarted)&&registered_room363_clip(m,0x5e0))return 1;
 return (state==0x10d01||restarted)&&(flags==8||flags==0x208||flags==0x218)&&
    registered_room363_clip(m,(flags&0x200)?0x7a4:0x7ac);
}

static int registered_room363_interruption(const gh_enemy_actor *,const uint8_t *);

int gh_enemy_room363_triangle_take(const gh_enemy_actor *enemy,const uint8_t *actor)
{
 if(!gh_enemy_room363_attached(enemy)||enemy->entry.object.view.bytes!=actor||
    enemy->entry.initialize.model.model.motion_owner!=&enemy->motion.motion)return 0;
 if(half(actor+0x3ac)&8u)return registered_room363_ground_contact(enemy,actor);
 return (gh_enemy_room363_take_clip(&enemy->entry.initialize.model.model)||registered_room363_interruption(enemy,actor))&&
    registered_default_contact_domain(enemy,actor,0x12,1,gh_enemy_timers_room_weapon(&enemy->timers));
}

static int registered_room363_triangle_contact(const gh_enemy_actor *enemy,const uint8_t *actor,uint16_t effect)
{
 return effect==0x12&&(gh_enemy_room363_triangle_take(enemy,actor)||registered_room363_fall_contact(enemy,actor));
}

static int registered_default_contact_owner(const gh_enemy_actor *enemy,const uint8_t *actor,uint16_t effect)
{
 return registered_default_contact_profile(enemy,actor,effect,0);
}

static int registered_em00_square_owner(const gh_enemy_actor *enemy,const uint8_t *actor,uint16_t effect)
{
 return effect==7&&enemy&&enemy->entry.request.dependency_kind==0x200&&registered_default_contact_owner(enemy,actor,effect);
}

/* The factory selects MD occurrence4 for dep202. Its plain unarmed
 * selectors are0/1/1/1/1; keep this owner separate from EM00 clip helpers. */
static int registered_em02_square_owner(const gh_enemy_actor *enemy,const uint8_t *actor,uint16_t effect)
{
 return effect==7&&enemy&&enemy->entry.request.dependency_kind==0x202&&
    ordinary_square_sequence(actor)&&registered_default_contact_owner(enemy,actor,effect)&&
    gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model);
}

static float number(const uint8_t *);
static int registered_em03_attached_triangle(const gh_enemy_actor *,const uint8_t *);
static int registered_em00_heat_triangle(const gh_enemy_actor *,const uint8_t *);
static int registered_md4_heat_kick(const gh_enemy_actor *,const uint8_t *);
enum card_sample_role { CARD_INCOMING, CARD_REACTION, CARD_COUNTER };
static int registered_card_triangle_sample(const gh_enemy_actor *,const uint8_t *,enum card_sample_role);

static int registered_default_triangle_owner(const gh_enemy_actor *enemy,const uint8_t *actor,uint16_t effect)
{
 if(effect==0x12&&enemy&&enemy->entry.request.dependency_kind==0x203&&enemy->timers.held)
    return registered_em03_attached_triangle(enemy,actor);
 if(effect==0x12&&enemy&&enemy->entry.request.dependency_kind==0x202&&
    enemy->entry.initialize.model.occurrence==4&&enemy->entry.b.init&&enemy->entry.b.init->heat[0x10])
    return registered_md4_heat_kick(enemy,actor);
 if(effect==0x12&&enemy&&enemy->entry.request.dependency_kind==0x200&&
    enemy->entry.b.init&&enemy->entry.b.init->heat[0x10])
    return registered_em00_heat_triangle(enemy,actor);
 return effect==0x12&&registered_default_contact_owner(enemy,actor,effect);
}

static int attached_exchange_kick(const gh_enemy_actor *,const uint8_t *);

/* The manager reaches 208E48 after the registered Take has committed its
 * amplified power. A lethal contact clamps HP but retains the full power. */
static int registered_default_triangle_post(const gh_enemy_actor *enemy,const uint8_t *actor,uint16_t effect)
{
 if(effect==0x12&&word(actor+0x2f4)==0x701&&word(actor+0x564)==0x227&&
    (half(actor+0x3ac)&0x100u)&&attached_exchange_kick(enemy,actor))return 1;
 if(effect==0x12&&(half(actor+0x3ac)&0x100u)&&word(actor+0x564)==0x227&&
    gh_enemy_em27_triangle_take(enemy,actor)&&
    (registered_card_triangle_sample(enemy,actor,CARD_REACTION)||
     (gh_enemy_entry_has_exchange_item(&enemy->entry)&&gh_enemy_em27_critical_post(&enemy->entry.initialize.model.model))))return 1;
 if(!(half(actor+0x3ac)&0x100u)||(!registered_default_triangle_owner(enemy,actor,effect)&&
    !registered_room363_triangle_contact(enemy,actor,effect)))return 0;
 const uint32_t power=2u*word(enemy->hitareas.units[0].bytes+0x4c);
 const uint32_t previous=word(actor+0x17ac);
 const unsigned damage=enemy->entry.request.dependency_kind==0x200&&
    enemy->entry.b.work&&(enemy->entry.b.work->room==0x105||
    (enemy->entry.b.work->room==0x101&&enemy->entry.request.appearance==6))&&
    enemy->entry.b.init&&enemy->entry.b.init->heat[0x10]&&!actor[0x622]?power*2:power;
 return previous>0&&previous<=INT16_MAX&&word(actor+0x17b4)==power&&
    half(actor+0x54a)==(previous>damage?previous-damage:0u);
}

static int registered_em00_square(const gh_enemy_actor *enemy,const uint8_t *actor,uint16_t effect)
{
 return ordinary_square_sequence(actor)&&registered_em00_square_owner(enemy,actor,effect);
}

/* Retained default Give07 amplified result, authenticated by its published
 * power and canonical owner. 208F34/271810 consume this same invocation. */
static int registered_em02_combo_post(const gh_enemy_actor *,const uint8_t *,uint16_t);

static int registered_default_amplified_post(const gh_enemy_actor *enemy,const uint8_t *actor,uint16_t effect)
{
 if(enemy->entry.request.dependency_kind==0x202)
    return registered_em02_combo_post(enemy,actor,effect);
 return effect==7&&registered_default_contact_profile(enemy,actor,effect,1)&&
    (half(actor+0x3ac)&0x100u)&&
    word(actor+0x17b4)==(word(enemy->hitareas.units[0].bytes+0x4c)<<1);
}

static int registered_em00_amplified_post(const gh_enemy_actor *enemy,const uint8_t *actor,uint16_t effect)
{
 return registered_em00_square_owner(enemy,actor,effect)&&
    (half(actor+0x3ac)&0x100u)&&
    word(actor+0x17b4)==(word(enemy->hitareas.units[0].bytes+0x4c)<<1);
}

static int room_unarmed_punch(const gh_enemy_actor *enemy, const uint8_t *actor, uint16_t effect)
{
    const uint32_t dependency=word(actor+0x564);
    return effect==7&&enemy->entry.b.work&&
        (registered_em00_square(enemy,actor,effect)||registered_em02_square_owner(enemy,actor,effect)||registered_em00_amplified_post(enemy,actor,effect)||(dependency==0x200&&enemy->entry.b.work->room==0x102)||r103_arena_punch_target(enemy,dependency)||
         r101_side_arena_punch(enemy,actor,effect)||r103_boss_player_strike_target(enemy,actor));
}

/* AT0B's original unarmed EM00 uses the same Give07 amplified Take,
 * ordinary reaction and fatal table as the existing R102 close receivers.
 * Keep the published collision source, factory and resource owners intact. */
static int r102_placed_em00_square_proof(const gh_enemy_actor *enemy,const uint8_t *actor)
{
    if(!enemy||enemy->entry.object.view.bytes!=actor||enemy->entry.object.view.size<0x1944)return 0;
    const gh_enemy_entry *entry=&enemy->entry;
    const gh_hitarea_object *body=&enemy->hitareas.units[0];
    const gh_title_player_view *source=NULL;gh_title_player_view *owner=NULL;
    const gh_actor_model *model=&entry->initialize.model.model;
    return entry->b.work&&entry->b.work->room==0x102&&word(actor+0x564)==0x200&&
        entry->request.object_kind==0x202&&entry->request.dependency_kind==0x200&&
        !entry->request.flags&&
        !entry->request.dependency_flags&&gh_enemy_entry_model_is_registered(model)&&
        enemy->motion.motion.b.model==model&&entry->resource.kind==0x202&&
        entry->resource.file_extent_known&&entry->resource.file_extent<=entry->resource.size&&
        enemy->motion.motion.b.resource==entry->resource.bytes&&
        enemy->motion.motion.b.resource_bytes==entry->resource.file_extent&&
        enemy->hitareas.created[0]&&body->bytes&&body->size>=0x64&&!body->fallback&&
        body->group==2&&body->state==entry->b.init&&
        !gh_hitarea_object_actor(body,&owner)&&owner==&entry->object.view&&
        !gh_hitarea_object_last_hit_actor(body,&source)&&source&&source->bytes&&source->size>=0x15f8&&
        source->original_vtable214==0x41d220&&word(source->bytes+0x214)==0x41d220&&
        half(source->bytes+0x2fe)==0x100&&!word(source->bytes+0x5fc)&&
        !word(body->bytes+0x40)&&half(body->bytes+0x44)==100&&half(body->bytes+0x46)==7&&
        word(body->bytes+0x4c)==3&&word(body->bytes+0x60)==3;
}

static int r102_area11_em00_square(const gh_enemy_actor *enemy,const uint8_t *actor)
{
    return r102_placed_em00_square_proof(enemy,actor)&&half(actor+0x640)==7&&
        !actor[0x1650]&&word(actor+0x16c4)==2&&enemy->entry.request.entry_number==7&&
        !enemy->entry.request.appearance;
}

static int r102_east_em00_square(const gh_enemy_actor *enemy,const uint8_t *actor)
{
    return r102_placed_em00_square_proof(enemy,actor)&&half(actor+0x640)==3&&
        actor[0x1650]==1&&word(actor+0x16c4)==8&&enemy->entry.request.entry_number==3&&
        enemy->entry.request.appearance==1;
}

static int r102_close_em00_punch(const gh_enemy_actor *enemy, const uint8_t *actor, uint16_t effect) {
    if(!room_unarmed_punch(enemy,actor,effect)||enemy->entry.b.work->room!=0x102)return 0;
    const unsigned stamp=half(actor+0x640);
    return (stamp==0x10&&!actor[0x1650])||(stamp==0x0b&&actor[0x1650]==5)||
        r102_area11_em00_square(enemy,actor)||r102_east_em00_square(enemy,actor);
}

static int r102_em03_punch(const gh_enemy_actor *enemy,const uint8_t *actor,uint16_t effect) {
    return effect==7&&enemy->entry.object.view.size>0x1650&&
        word(actor+0x564)==0x203&&half(actor+0x640)==8&&!actor[0x1650]&&
        enemy->entry.b.work&&enemy->entry.b.work->room==0x102;
}

/* cEm03's ordinary Square Take uses the same existing selector-1 service.
 * Retain the established direct R102 contract; other placements require the
 * live registered EMS/model owner and its original unarmed selector profile. */
static int em03_punch(const gh_enemy_actor *enemy, const uint8_t *actor, uint16_t effect) {
    if(effect!=7||enemy->entry.object.view.size<=0x1650||
       word(actor+0x564)!=0x203||!enemy->entry.b.work)return 0;
    if(r102_em03_punch(enemy,actor,effect))return 1;
    if(enemy->entry.object.view.size<=0x17bd)return 0;
    const gh_hitarea_object *body=&enemy->hitareas.units[0];
    if(!body->bytes||body->size<0x64)return 0;
    const uint32_t power=word(body->bytes+0x4c);const unsigned program=half(body->bytes+0x44);
    if(half(body->bytes+0x46)!=7||word(body->bytes+0x40)||word(body->bytes+0x60)!=3||
       !(((power==3||power==4)&&program==100)||(power==6&&program==10)))return 0;
    const gh_actor_model *model=&enemy->entry.initialize.model.model;
    return gh_enemy_entry_model_is_default_counter(model)&&model->root.bytes==actor&&
        enemy->motion.motion.b.model==model&&enemy->entry.request.dependency_kind==0x203&&
        /* 20A178 and the existing unarmed probes do not read appearance/home.
         * The registered owner still authenticates the authored appearance. */
        !enemy->entry.request.dependency_flags&&!word(actor+0x6ec)&&!actor[0x17b9]&&actor[0x17ba]==1&&
        actor[0x17bb]==1&&actor[0x17bc]==1&&actor[0x17bd]==1;
}

static int r102_at0b_em02_punch(const gh_enemy_actor *enemy,const uint8_t *actor,uint16_t effect)
{
    return effect==7&&word(actor+0x564)==0x202&&half(actor+0x640)==0x17&&
        !actor[0x1650]&&word(actor+0x16c4)==2&&enemy->entry.b.work&&enemy->entry.b.work->room==0x102;
}

static int r101_key_carrier_punch(const gh_enemy_actor *enemy,const uint8_t *actor,uint16_t effect)
{
    return effect==7&&enemy->entry.object.view.size>0x1650&&enemy->entry.b.work&&
        enemy->entry.b.work->room==0x101&&word(actor+0x564)==0x227&&
        half(actor+0x640)==9&&actor[0x1650]==4&&word(actor+0x560)==0x3e3;
}

static int owned_reaction_invocation(const gh_enemy_actor *);
static int street_high_attack_sample(const gh_actor_motion *,const uint8_t *,unsigned);

/* The original short attacks and 21FD50 combo share this acquired DAT. */
static int registered_card_square_motion(const gh_enemy_actor *enemy,const uint8_t *p)
{
    const gh_actor_motion *motion=&enemy->motion.motion;
    const gh_object_view *resource=&enemy->entry.resource;
    const uint32_t state=word(p+0x2f4);
    if((state!=0x00011600u&&state!=0x00011500u)||
       !gh_effect_registered_r101_em27_short_owner(&enemy->entry.initialize.model.model,&enemy->entry.object.view)||
       !motion->bound||!motion->complete||!motion->sequence_valid||resource->file_extent<0x140||
       motion->b.model!=&enemy->entry.initialize.model.model||
       motion->b.resource!=resource->bytes||motion->b.resource_bytes!=resource->file_extent||
       motion->motion.bytes!=resource->bytes||motion->motion.size!=resource->file_extent)return 0;
    if(state==0x11600u&&enemy->entry.b.init&&!enemy->entry.b.init->heat[0x10]&&owned_reaction_invocation(enemy)&&
       street_high_attack_sample(motion,p,half(p+0x3ac)))return 1;
    static const unsigned rows[]={0x138,0x144,0x150,0x19c,0x1ac};
    for(unsigned i=0;i<sizeof(rows)/sizeof(*rows);++i){
        const unsigned row=rows[i];
        if((state==0x00011600u)!=(row==0x138)||resource->file_extent<row+8)continue;
        if(motion->motion.offset==word(resource->bytes+row)&&
           motion->sequence_offset==word(resource->bytes+row+4))return 1;
    }
    return 0;
}

/* Preserve the existing138-only admission while sharing its owner proof. */
static int registered_card_combo_take(const gh_enemy_actor *enemy,const uint8_t *p)
{
    return word(p+0x2f4)==0x00011600u&&registered_card_square_motion(enemy,p);
}

static int r101_wave4_em27(const gh_enemy_actor *enemy,const uint8_t *actor)
{
    const unsigned stamp=half(actor+0x640);
    return enemy->entry.b.work&&enemy->entry.b.work->room==0x101&&
        enemy->entry.object.view.size>0x1650&&enemy->entry.object.view.original_vtable214==0x4479c8&&
        word(actor+0x564)==0x227&&half(actor+0x2fe)==0x202&&actor[0x1650]==6&&
        gh_enemy202_is_r101_wave4_stamp(stamp);
}

/* 20A4CC amplifies the published Give, including a live 21FD50 swing.
 * Preserve the source and the same held runtime OM through the two
 * post-Take consumers before 24DA80 replaces the outgoing motion. */
static int exchanged_363_square(const gh_enemy_actor *enemy,const uint8_t *p,
    const gh_title_player_view *player,int committed)
{
 if(!enemy||!p||!player||!player->bytes||player->size<0x1684||player->original_vtable214!=0x41d220||
    word(player->bytes+0x214)!=0x41d220||half(player->bytes+0x2fe)!=0x100||word(player->bytes+0x5fc)||
    enemy->entry.object.view.bytes!=p||enemy->entry.object.view.size<=0x17c3||
    (committed?word(p+0x2f4)!=0x101:word(p+0x2f4)!=0x51600)||
    word(p+0x564)!=0x227||word(p+0x6ec)||half(p+0x3ac)!=0x900||
    enemy->timers.held||enemy->timers.room_weapon_drop_stage||!enemy->hitareas.created[0])return 0;
 const gh_actor_model *model=&enemy->entry.initialize.model.model;
 const gh_om_object *object=gh_enemy_timers_room_weapon(&enemy->timers);
 const gh_hitarea_object *body=&enemy->hitareas.units[0];
 const gh_title_player_view *source=NULL;
 gh_title_player_view *owner=NULL;
 if(!object||model->motion_owner!=&enemy->motion.motion||
    gh_registered_em27_room363(model,&object->view)!=object||
    !gh_registered_em27_room363_attack_motion(model)||body->fallback||body->group!=2||
    !body->state||body->state!=enemy->entry.b.init||body->state->heat[0x10]||
    !body->bytes||body->size<0x64||gh_hitarea_object_actor(body,&owner)||owner!=&enemy->entry.object.view||
    gh_hitarea_object_last_hit_actor(body,&source)||source!=player||word(body->bytes+0x40)||
    word(body->bytes+0x60)!=3||half(body->bytes+0x46)!=7)return 0;
 const uint32_t power=word(body->bytes+0x4c);
 const unsigned se=half(body->bytes+0x44);
 if(!(((power==3||power==4)&&se==100)||(power==6&&se==10)))return 0;
 const uint32_t previous=committed?word(p+0x17ac):half(p+0x54a);
 return previous>power*2&&previous<=INT16_MAX&&
    (!committed||(word(p+0x17b4)==2*power&&half(p+0x54a)==previous-2*power));
}

int gh_enemy_em27_room363_square_post(const gh_enemy_actor *enemy,const uint8_t *p,const gh_title_player_view *player)
{
 return exchanged_363_square(enemy,p,player,1);
}

static int original_em27_punch(const gh_enemy_actor *enemy, const uint8_t *actor, uint16_t effect) {
    if(effect!=7||enemy->entry.object.view.size<=0x1650||
       word(actor+0x564)!=0x227||!enemy->entry.b.work)return 0;
    const unsigned room=enemy->entry.b.work->room;
    const unsigned stamp=half(actor+0x640);
    return r101_key_carrier_punch(enemy,actor,effect)||r101_wave4_em27(enemy,actor)||
        (room==0x102&&stamp==4&&!actor[0x1650]);
}

static int r102_stamp2(const gh_enemy_actor *enemy, const uint8_t *actor) {
    return enemy->entry.object.view.size > 0x1650 && word(actor + 0x564) == 0x20a && half(actor + 0x640) == 2 &&
        actor[0x1650] == 5 && enemy->entry.b.work && enemy->entry.b.work->room == 0x102;
}

static int r102_stamp2_punch(const gh_enemy_actor *enemy, const uint8_t *actor, uint16_t effect) {
    return effect == 7 && r102_stamp2(enemy, actor);
}

/* Both registered MD2 and exchanged MD0 use the retained PL00 Give.
 * Power comes from the published Take, never the player's later skill. */
static int registered_player_take_mode(const gh_enemy_actor *enemy,
    const gh_hitarea_object *body,const gh_title_player_view *player,unsigned kind,unsigned heat)
{
    if(!enemy||!body||!player||!player->bytes||player->size<0x15f8||
       !enemy->entry.b.init||!enemy->entry.b.work)return 0;
    const uint8_t *p=enemy->entry.object.view.bytes;
    const gh_title_player_view *source=NULL;gh_title_player_view *owner=NULL;
    const gh_actor_model *model=&enemy->entry.initialize.model.model;
    if(!p||enemy->entry.request.object_kind!=kind||
       enemy->motion.motion.b.model!=model||
       !enemy->hitareas.created[0]||body!=&enemy->hitareas.units[0]||
       !body->bytes||body->size<0x64||body->fallback||body->group!=2||
       body->state!=enemy->entry.b.init||body->state->heat[0x10]!=heat||
       gh_hitarea_object_actor(body,&owner)||owner!=&enemy->entry.object.view||
       gh_hitarea_object_last_hit_actor(body,&source)||source!=player||
       player->original_vtable214!=0x41d220||word(player->bytes+0x214)!=0x41d220||
       half(player->bytes+0x2fe)!=0x100||word(player->bytes+0x5fc)||
       word(body->bytes+0x40)||word(body->bytes+0x60)!=3)return 0;
    return 1;
}

static int registered_player_take(const gh_enemy_actor *enemy,
    const gh_hitarea_object *body,const gh_title_player_view *player,unsigned kind)
{
    return registered_player_take_mode(enemy,body,player,kind,0);
}

static int registered_player_ledger(const gh_enemy_actor *enemy,
    const gh_hitarea_object *body,const gh_title_player_view *player)
{
    return registered_player_take(enemy,body,player,0x202);
}

/* The MD0 combo and Roulette attacks share the 1FDFD8 handoff.
 * Validate the published packet separately from the reaction state. */
#include "game_enemy_r402_short_grab.h"
/* R402's actual EM0A MD0/TXE240 receives Give19 in the original3D4
 * wait C1. 431950[240-20A] ->20C420 checks the published Give19 and
 * goes to20C484 without a live counter or random selection. */
static int r402_wait_combo19_take(const gh_enemy_actor *enemy, const gh_title_player_view *player,
                                  uint16_t effect)
{
  if (!enemy || !player || effect != 0x19)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_model *model = &e->initialize.model.model;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = e->object.view.bytes;
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  if (!e->b.work || e->b.work->room != 0x402 || !gh_r402_short_lender(model) ||
      !registered_player_take(enemy, body, player, 0x20a) || !owned_reaction_invocation(enemy) ||
      m->b.model != model || model->motion_owner != m || m->b.resource != e->resource.bytes ||
      m->b.resource_bytes != e->resource.file_extent || !m->bound || !m->complete || !m->sequence_valid ||
      m->start_frame_bits || (m->blend_frames != 10 && m->blend_frames != 2) || m->flags || m->step_stage ||
      m->sequence_stage || m->sequence_pending ||
      !((m->motion.offset == word(m->b.resource + 0x3d4) &&
         m->sequence_offset == word(m->b.resource + 0x3d8)) ||
        (m->motion.offset == word(m->b.resource + 0x98) &&
         m->sequence_offset == word(m->b.resource + 0x9c)) ||
        (m->motion.offset == word(m->b.resource + 0x2e0) &&
         m->sequence_offset == word(m->b.resource + 0x2e4)) ||
        (m->motion.offset == word(m->b.resource + 0x2e8) &&
         m->sequence_offset == word(m->b.resource + 0x2ec))) ||
      !isfinite(m->sequence_time) || m->sequence_time < 0 || m->sequence_time >= m->motion.frames ||
      memcmp(p + 0x41c, &m->sequence_time, 4) || half(p + 0x3ac) ||
      word(body->bytes + 0x44) != 0x0019000au || word(body->bytes + 0x4c) != 10 ||
      word(player->bytes + 0x2f4) != 0x10b00u || word(player->bytes + 0x5e8) != 37 ||
      memcmp(p + 0x17b8, (const uint8_t[]){1, 1, 1, 1, 1, 1}, 6) || p[0x17c3] || enemy->timers.held ||
      enemy->timers.loose || enemy->timers.room_weapon_handle || word(p + 0x6ec) || word(p + 0x6f0))
    return 0;
  const unsigned state = word(p + 0x2f4), hp = half(p + 0x54a);
  const int front =
      m->motion.offset == word(m->b.resource + 0x2e0) || m->motion.offset == word(m->b.resource + 0x2e8);
  if (front) {
    /*20A2F8's existing cooldown return remains before this admission.
   *Once it expires, the issued front C1 can receive the next Give19.
   *The staged28FB88 call publishes the next saved HP before its debit. */
    return m->blend_frames == 2 && (state & 0xffffu) == 0x101u && p[0x2f6] <= 1 && !p[0x2f7] && hp > 10 &&
           hp <= 148 && word(p + 0x17b4) == 10 && (word(p + 0x17ac) == hp + 10u || word(p + 0x17ac) == hp);
  }
  if (m->blend_frames != 10)
    return 0;
  if (state == 0x16b00u)
    return hp > 10 && hp <= 148 && m->motion.offset == word(m->b.resource + 0x3d4);
  if (state == 0x10000u)
    return hp > 10 && hp <= 148 && m->motion.offset == word(m->b.resource + 0x98);
  return state == 0x101u && hp > 0 && word(p + 0x17ac) == hp + 10u && word(p + 0x17b4) == 10;
}

static int r400_idle_combo19_take(const gh_enemy_actor *, const gh_title_player_view *, uint16_t);

static int r103_standing_take(const gh_enemy_actor *enemy,const gh_title_player_view *player,
    uint16_t effect)
{
    if(r402_wait_combo19_take(enemy,player,effect)||r400_idle_combo19_take(enemy,player,effect))return 1;
    const gh_enemy_entry *entry=&enemy->entry;
    const gh_hitarea_object *body=&enemy->hitareas.units[0];
    const gh_actor_model *model=&entry->initialize.model.model;
    const uint8_t *p=entry->object.view.bytes;
    if(entry->object.view.size<0x17d0)return 0;
    const int radial=effect==0x1c;
    const int twin=(radial||effect==0x22)&&r103_boss_player_strike_target(enemy,p);
    if((!twin&&!r103_first_wave_em00(enemy))||
       !registered_player_take(enemy,body,player,0x204)||
       !gh_enemy_entry_model_is_registered(model)||
       entry->object.view.original_vtable214!=0x4479c8||word(p+0x214)!=0x4479c8||
       half(p+0x2fe)!=0x204||(!twin&&word(p+0x564)!=0x200)||half(p+0x640)!=entry->request.entry_number||
       half(body->bytes+0x46)!=effect||half(body->bytes+0x44)!=(radial?0x123u:10u))return 0;
    if(radial||effect==0x22){
        const gh_actor_motion_bindings *b=&enemy->motion.motion.b;
        if(radial){
            if(!twin||word(body->bytes+0x4c)!=90||word(player->bytes+0x2f4)!=0x00011900u||
               !gh_player_radial_give_side(player,0)||!gh_player_radial_give_side(player,1)||
               word(player->bytes+0x5fc)||body->state->heat[0x10])return 0;
        }else if(word(body->bytes+0x4c)!=50||word(player->bytes+0x2f4)!=0x00012000u||
            !gh_player_command7_give_side(player,0)||!gh_player_command7_give_side(player,1))return 0;
        return
            gh_enemy_entry_model_has_registered_resource(model)&&model->enemy_entry==entry&&
            b->work==entry->b.work&&b->resource==entry->resource.bytes&&
            b->resource_bytes==entry->resource.file_extent&&!b->borrowed_resource_owner&&
            !b->borrowed_resource_entry&&!b->borrowed_resource_pools&&!b->borrowed_resource_handle;
    }
    if(effect!=0x19||word(player->bytes+0x2f4)!=0x00010b00u)return 0;
    /* 3BC7D0 uses a distinct power for each equipped alias. */
    const uint32_t skill=word(player->bytes+0x5e8),power=word(body->bytes+0x4c);
    return (skill==37&&power==10)||(skill==100&&power==20)||(skill==101&&power==30);
}

static int twin_command_sample(const gh_enemy_actor *,const uint8_t *,int radial,int post);

static int r103_standing_post(const gh_enemy_actor *enemy,const gh_title_player_view *player,
    uint16_t effect)
{
    if(!r103_standing_take(enemy,player,effect))return 0;
    const uint8_t *p=enemy->entry.object.view.bytes;
    const uint32_t power=word(enemy->hitareas.units[0].bytes+0x4c);
    const int reaction=effect==0x1c?twin_command_sample(enemy,p,1,1):effect==0x22?
        (r103_boss_player_strike_target(enemy,p)?twin_command_sample(enemy,p,0,1):
         word(p+0x2f4)==0x0001&&half(p+0x3ac)==0x840):
        word(p+0x2f4)==0x0101&&!half(p+0x3ac);
    return reaction&&half(p+0x54a)>0&&
        word(p+0x17ac)==half(p+0x54a)+power&&word(p+0x17b4)==power;
}

int gh_enemy_twin_radial_post(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
    return enemy&&player&&player->bytes&&player->size>0x1684&&enemy->entry.object.view.bytes&&
        r103_standing_post(enemy,player,0x1c);
}

static gh_actor_motion_status prospective_player_power_0028fb88(const uint8_t *,const gh_title_player_view *,
 const gh_game_init_state *,int32_t,int,int32_t *,uint32_t *);

/* Shared native MD0/TXE exchange identity; no current motion/SEQ predicate. */
static int street_card_owner(const gh_actor_model *model)
{
 return model&&model->root.bytes&&model->enemy_entry&&
    gh_effect_registered_r101_em27_short_owner(model,&model->enemy_entry->object.view)&&
    model->root.size>=0x17be&&word(model->root.bytes+0x560)==0x3e3u;
}

/* 207D90 already selected the placement's drop. Neither changing the
 * published item nor borrowing the carrier's 3E3 is a valid contact. */
static int street_exchange_owner(const gh_actor_model *model)
{
 return street_card_owner(model)||gh_enemy_entry_model_is_r101_gate_guard(model)||
    (gh_enemy_entry_model_is_r101_wave4(model)&&gh_enemy_entry_has_exchange_item(model->enemy_entry))||
    (model&&model->work&&model->work->room==0x101&&
    gh_enemy_entry_model_is_placed_em27(model)&&gh_enemy_entry_has_exchange_item(model->enemy_entry));
}

static int registered_em27_contact_owner(const gh_enemy_actor *enemy,const uint8_t *p)
{
 if(!enemy||!p||enemy->entry.object.view.bytes!=p||enemy->entry.object.view.size<=0x17bd||
    enemy->entry.request.dependency_kind!=0x200||!(enemy->entry.request.dependency_flags&1u)||
    word(p+0x564)!=0x227||word(p+0x1648)!=0x200||!(word(p+0x164c)&1u)||
    word(p+0x6ec)||gh_enemy_timers_held_weapon(&enemy->timers)||gh_enemy_timers_room_weapon(&enemy->timers)||
    p[0x17b9]!=2||p[0x17ba]!=2||p[0x17bb]!=1||p[0x17bc]!=2||p[0x17bd]!=2)return 0;
 const gh_actor_motion_bindings *b=&enemy->motion.motion.b;
 return enemy->entry.initialize.model.occurrence==0&&
    b->resource==enemy->entry.resource.bytes&&b->resource_bytes==enemy->entry.resource.file_extent&&
    b->work==enemy->entry.b.work&&!b->borrowed_resource_owner&&!b->borrowed_resource_entry&&
    !b->borrowed_resource_handle&&!b->borrowed_resource_pools&&!b->borrowed_resource_snapshot_known&&
    gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model);
}

static int registered_default_heat_owner(const gh_enemy_actor *enemy)
{
 const gh_enemy_entry *entry=&enemy->entry;const uint8_t *p=entry->object.view.bytes;
 const gh_actor_model *model=&entry->initialize.model.model;
 const gh_actor_motion_bindings *motion=&enemy->motion.motion.b;
 return gh_enemy_entry_model_is_default_counter(model)&&
    gh_enemy_entry_model_has_registered_resource(model)&&model->root.bytes==p&&
    (entry->request.dependency_kind==0x200||entry->request.dependency_kind==0x203)&&!entry->request.dependency_flags&&
    word(p+0x564)==entry->request.dependency_kind&&motion->model==model&&motion->work==entry->b.work&&
    motion->resource==entry->resource.bytes&&motion->resource_bytes==entry->resource.file_extent&&
    !motion->borrowed_resource_owner&&!motion->borrowed_resource_entry&&!motion->borrowed_resource_pools&&
    !motion->borrowed_resource_handle&&!motion->borrowed_resource_snapshot_known&&!word(p+0x6ec)&&
    !enemy->timers.held&&!enemy->timers.room_weapon_factory&&!enemy->timers.room_weapon_handle&&!enemy->timers.room_weapon_stage;
}

/* Published ordinary combo Take after its reaction commit, including active
 * Heat. The original271DA8 tests Heat/12C748 independently of skill/power.
 * Actual released room363 owner returns to mode0; mode2 is also unarmed. */
static int registered_heat_square_post(const gh_enemy_actor *enemy,
 const gh_title_player_view *player)
{
 if(!enemy||!player||!player->bytes||player->size<0x1684||!enemy->entry.b.init||
    !enemy->entry.b.work)return 0;
 const gh_enemy_entry *entry=&enemy->entry;const uint8_t *p=entry->object.view.bytes;
 const gh_hitarea_object *body=&enemy->hitareas.units[0];
 const gh_title_player_view *source=NULL;gh_title_player_view *owner=NULL;
 const int ordinary=registered_default_heat_owner(enemy);
 const int exchanged=entry->b.work->room==0x102&&registered_em27_contact_owner(enemy,p)&&
    half(p+0x640)==4&&!p[0x1650]&&(word(p+0x16c4)==0||word(p+0x16c4)==2);
 if((!ordinary&&!exchanged)||word(p+0x2f4)!=1||
    !enemy->hitareas.created[0]||body->fallback||body->group!=2||body->state!=entry->b.init||
    !body->bytes||body->size<0x64||gh_hitarea_object_actor(body,&owner)||owner!=&entry->object.view||
    gh_hitarea_object_last_hit_actor(body,&source)||source!=player||
    player->original_vtable214!=0x41d220||word(player->bytes+0x214)!=0x41d220||
    half(player->bytes+0x2fe)!=0x100||word(player->bytes+0x5fc)||
    entry->b.init->heat[0x10]!=1||!(word(player->bytes+0x15f4)&0x10u)||
    word(body->bytes+0x40)||half(body->bytes+0x46)!=7||word(body->bytes+0x60)!=3||
    (half(p+0x3ac)&0x100u))return 0;
 const unsigned power=word(body->bytes+0x4c),program=half(body->bytes+0x44);
 if(!(((power==3||power==4)&&program==100)||(power==6&&program==10)))return 0;
 int32_t damage=0;uint32_t frontier=0;
 if(prospective_player_power_0028fb88(p,player,entry->b.init,(int32_t)power,0,&damage,&frontier))return 0;
 const uint32_t previous=word(p+0x17ac);
 return damage>0&&previous>(uint32_t)damage&&previous<=INT16_MAX&&word(p+0x17b4)==power&&
    half(p+0x54a)==previous-(uint32_t)damage;
}

static int registered_md2_player_ledger(const gh_enemy_actor *enemy,
    const gh_hitarea_object *body,const gh_title_player_view *player)
{
    return enemy&&enemy->entry.request.dependency_kind==0x20a&&!enemy->entry.request.dependency_flags&&
        registered_player_ledger(enemy,body,player)&&
        gh_actor_motion_registered_em0a_resource(&enemy->motion.motion.b);
}

/* Original 0200 with the authored TXE exchange retains MD0 and changes
 * its runtime dependency to 0227. Validate the live table selectors. */
int gh_enemy_em27_triangle_take(const gh_enemy_actor *enemy,const uint8_t *p)
{
    if(!registered_em27_contact_owner(enemy,p))return 0;
    const gh_hitarea_object *body=&enemy->hitareas.units[0];const gh_title_player_view *player=NULL;
    const unsigned heat=enemy->entry.b.init->heat[0x10];
    const int balcony=gh_enemy_entry_model_is_r103_balcony(&enemy->entry.initialize.model.model);
    return heat<=1&&!gh_hitarea_object_last_hit_actor(body,&player)&&
        registered_player_take_mode(enemy,body,player,balcony?0x204:0x202,heat)&&
        half(body->bytes+0x46)==0x12&&half(body->bytes+0x44)==10&&word(body->bytes+0x4c)==12&&
        (!heat||((word(player->bytes+0x15f4)&0x10u)&&registered_card_triangle_sample(enemy,p,
            (word(p+0x2f4)==0x101u||word(p+0x2f4)==0x701u)?CARD_REACTION:CARD_INCOMING)));
}

static int square_combo_packet(const gh_hitarea_object *);

/* The two deferred actors share the original EM27 damage selectors.
 * Keep the incoming Give on their actual EM04 body and require PL00 as
 * the recorded source even when the attack motion has advanced. */
static int balcony_player_strike(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
    const uint8_t *p=enemy->entry.object.view.bytes;
    const gh_hitarea_object *body=&enemy->hitareas.units[0];
    if(!gh_enemy_entry_model_is_r103_balcony(&enemy->entry.initialize.model.model)||
       !registered_em27_contact_owner(enemy,p)||!registered_player_take_mode(enemy,body,player,0x204,0))return 0;
    const uint16_t effect=half(body->bytes+0x46);
    return (effect==0x12&&gh_enemy_em27_triangle_take(enemy,p))||
        square_combo_packet(body);
}

int gh_enemy_balcony_strike_post(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
    if(!enemy||!balcony_player_strike(enemy,player))return 0;
    const uint8_t *p=enemy->entry.object.view.bytes;
    const unsigned power=word(p+0x17b4),hp=half(p+0x54a);
    return hp&&power==word(enemy->hitareas.units[0].bytes+0x4c)&&
        word(p+0x17ac)==hp+power&&word(p+0x17ac)<=half(p+0x548);
}

static int registered_md2_player_contact(const gh_enemy_actor *enemy,
    const gh_hitarea_object *body,const gh_title_player_view *player)
{
    if(!registered_md2_player_ledger(enemy,body,player))return 0;
    const unsigned effect=half(body->bytes+0x46),power=word(body->bytes+0x4c),program=half(body->bytes+0x44);
    return (effect==0x12&&power==12&&program==10)||(effect==7&&power==3&&program==100);
}

/* 430E3C dispatches on the retained Give07, not the player's next skill. */
static int square_combo_packet(const gh_hitarea_object *body)
{
    const unsigned power=word(body->bytes+0x4c),program=half(body->bytes+0x44);
    return half(body->bytes+0x46)==7&&(((power==3||power==4)&&program==100)||(power==6&&program==10));
}

static int registered_md2_combo_contact(const gh_enemy_actor *enemy,
    const gh_hitarea_object *body,const gh_title_player_view *player)
{
    return registered_md2_player_ledger(enemy,body,player)&&square_combo_packet(body);
}

static int registered_reaction_call(const gh_enemy_entry *entry,
 const gh_actor_motion *m,unsigned allowed,int release_previous)
{
 return gh_actor_motion_matches_enemy_call(entry,m,allowed,release_previous,0);
}

static int registered_reaction_invocation(const gh_enemy_entry *entry,
 const gh_actor_motion *m,unsigned allowed)
{
 return registered_reaction_call(entry,m,allowed,1);
}

static int owned_reaction_invocation_flags(const gh_enemy_actor *enemy,unsigned allowed)
{
 return registered_reaction_invocation(&enemy->entry,&enemy->motion.motion,allowed);
}

static int owned_reaction_invocation(const gh_enemy_actor *enemy)
{
 return owned_reaction_invocation_flags(enemy,2u);
}

static int registered_r103_md2_take_mode(const gh_enemy_actor *enemy,
 const gh_hitarea_object *body,const gh_title_player_view *player,unsigned allowed,unsigned heat)
{
 const gh_enemy_entry *entry=&enemy->entry;
 const uint8_t *p=entry->object.view.bytes;
 return r103_arena_em0a(enemy,p)&&entry->initialize.model.occurrence==2&&
    gh_enemy_entry_model_has_registered_resource(&entry->initialize.model.model)&&
    registered_player_take_mode(enemy,body,player,0x204,heat)&&!word(p+0x6ec)&&
    !gh_enemy_timers_held_weapon(&enemy->timers)&&!gh_enemy_timers_room_weapon(&enemy->timers)&&
    !p[0x17b9]&&!p[0x17ba]&&p[0x17bb]==1&&!p[0x17bc]&&p[0x17bd]==1&&
    owned_reaction_invocation_flags(enemy,allowed);
}

static int registered_r103_md2_take_owner_flags(const gh_enemy_actor *enemy,
 const gh_hitarea_object *body,const gh_title_player_view *player,unsigned allowed)
{
 return registered_r103_md2_take_mode(enemy,body,player,allowed,0);
}

static int registered_r103_md2_take_owner(const gh_enemy_actor *enemy,
 const gh_hitarea_object *body,const gh_title_player_view *player)
{
 return registered_r103_md2_take_owner_flags(enemy,body,player,2u);
}

/* A retained Give12 can find SEQ8 during the living fall, get-up or
 * landed death. Only positive saved HP allows a successful recovery. */
enum { MD2_AIRBORNE=1, MD2_LANDED, MD2_GETUP, MD2_GROUNDED_FALL,
       R103_MD2_SLIDE_GROUND, R103_MD2_FALL, R103_MD2_BRACED, R103_MD2_FLIP };
/* 257AC4 chooses B0C or draws between B04/B14, then 257D80 binds
 * the selected pair. A later contact must not repeat that draw. */
static size_t md2_getup_row(const gh_enemy_actor *enemy)
{
 const gh_object_view *r=&enemy->entry.resource;
 const gh_actor_motion *m=&enemy->motion.motion;
 if(!r->bytes||!r->file_extent_known||r->file_extent>r->size||r->file_extent<0xb1c)return 0;
 for(size_t row=0xb04;row<=0xb14;row+=8)
    if(m->motion.offset==word(r->bytes+row)&&m->sequence_offset==word(r->bytes+row+4))return row;
 return 0;
}

static int arena_motion_sample(const gh_actor_motion *,const uint8_t *,size_t,unsigned,unsigned,unsigned);
static int arena_motion_sample_flags(const gh_actor_motion *,const uint8_t *,size_t,unsigned,unsigned,unsigned,unsigned);

/* 257AC4 can issue any of the three get-ups. The grounded Give12
 * and 253DE8 both see the same completed sample, even after 20B630
 * selects 0701 and before the fall replaces the get-up. */
int gh_enemy_md2_grounded_getup(const gh_enemy_actor *enemy,unsigned rank)
{
 if(!enemy||!enemy->entry.b.work||
    !((rank==2&&enemy->entry.b.work->room==0x105)||
      (rank==5&&gh_enemy_entry_model_is_r101_md2_carrier(&enemy->entry.initialize.model.model)))||
    !enemy->entry.b.init||enemy->entry.b.init->heat[0x10]||
    !owned_reaction_invocation(enemy))return 0;
 const uint8_t *p=enemy->entry.object.view.bytes;
 const gh_actor_motion *m=&enemy->motion.motion;
 const size_t row=md2_getup_row(enemy);
 if(!row||!p||enemy->entry.object.view.size<0x17c4||
    (word(p+0x16d0)&0x80e020u)||(word(p+0x16d4)&0x180040u)||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
 const unsigned mirror=rank==2?2u*p[0x17c3]:0u;
 return mirror<=2&&arena_motion_sample_flags(m,p,row,10,mirror,2,row==0xb0c?8:0x208);
}


static unsigned registered_md2_ground_contact(const gh_enemy_actor *enemy,
    const gh_hitarea_object *body,const gh_title_player_view *player,unsigned rank)
{
 if((rank!=1&&rank!=2&&rank!=3&&rank!=5)||!registered_md2_player_contact(enemy,body,player)||half(body->bytes+0x46)!=0x12)return 0;
 const uint8_t *p=enemy->entry.object.view.bytes;
 const gh_object_view *r=&enemy->entry.resource;const gh_actor_motion *m=&enemy->motion.motion;
 const unsigned state=half(p+0x2f4),flags=half(p+0x3ac);
 if(p[0x2f6]!=1||p[0x2f7]||
    (word(p+0x16d0)&0x80e020u)||(word(p+0x16d4)&0x180040u)||
    !owned_reaction_invocation(enemy)||r->file_extent<0xb4c)return 0;
 /* The same ordinary MD2 can reach rank3 with its issued ABC/AC4
  * still grounded and stunned. Old17AC belongs to the preceding Take;
  * 20A524 overwrites it before the new20B630 pair of draws. */
 if(rank==3){
    const float stun=number(p+0x17cc);
    return gh_enemy_entry_model_has_registered_resource(m->b.model)&&
       word(p+0x2f4)==0x10701u&&flags==0x218u&&p[0x17c3]<=1&&
       word(p+0x16d0)==0x04201082u&&(word(p+0x16d4)&~1u)==0x08000000u&&
       !body->state->heat[0x10]&&isfinite(stun)&&stun>0&&
       arena_motion_sample_flags(m,p,p[0x17c3]?0xac4:0xabc,5,2u*p[0x17c3],3,flags)?MD2_GROUNDED_FALL:0;
 }
 /* 20B528 sees the same grounded bit on the carrier's B04/B14.
  * Keep the issued row through the debit and the 20B630 counter. */
 if(rank==5){
    if(state==0x0d01&&gh_enemy_md2_grounded_getup(enemy,rank))return MD2_GETUP;
    if(p[0x17c3]>1||word(p+0x16d4)!=0x08000000u||enemy->entry.request.appearance!=6||
       !gh_enemy_entry_model_is_r101_slide_owner(&enemy->entry.initialize.model.model)||
       !(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
    /* A second Take can reach 20BA0C while airborne or 20B630
     * on the B3C/B44 landing. At zero HP only the latter rolls. */
    const int spent=!half(p+0x54a)&&word(p+0x17ac)<=12&&word(p+0x17b4)==12&&!body->state->heat[0x10];
    if(state==0x0102&&spent&&word(p+0x16d0)==0x24200002u&&
       (flags==8||flags==0x208)&&arena_motion_sample_flags(m,p,flags==8?0xb3c:0xb44,5,2u*p[0x17c3],1,flags))
        return MD2_LANDED;
    /* 253DE8's last ABC/AC4 samples still expose SEQ8 before the
     * rising call. 20B630 consumes both rolls at rank five. */
    if(state==0x0701&&(flags==0x218||(flags==4&&spent))&&word(p+0x16d0)==0x24201002u&&
       arena_motion_sample_flags(m,p,p[0x17c3]?0xac4:0xabc,5,2u*p[0x17c3],3,flags))
        return flags==4?MD2_AIRBORNE:MD2_GROUNDED_FALL;
    return 0;
 }
 /* The ABC fall can publish SEQ8 before the get-up handler. Both
  * ranks take the 20B528 ground path and consume one 20B630 draw.
  * Check the completed sample before the rank-two lethal-only cases. */
 const int street_mirror=rank==2&&p[0x17c3]==1&&!body->state->heat[0x10]&&
    enemy->entry.b.work&&(enemy->entry.b.work->room==0x105||r102_stamp2(enemy,p));
 if(state==0x0701&&word(p+0x2f4)==0x10701&&flags==0x218&&
    arena_motion_sample_flags(m,p,street_mirror?0xac4:0xabc,5,street_mirror?2:0,3,flags))
    return MD2_GROUNDED_FALL;
 if(rank==2&&state==0x0d01&&gh_enemy_md2_grounded_getup(enemy,rank))return MD2_GETUP;
 /* 20A524 replaces the last lethal HP with zero before 20B630.
  * The rank-two roll still belongs to this second grounded Take. */
 if(rank==2){
    if(half(p+0x54a)||word(p+0x17ac)>12||word(p+0x17b4)!=12||
       !(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
    if(state==0x0701)return arena_motion_sample_flags(m,p,street_mirror?0xac4:0xabc,
        5,street_mirror?2:0,3,4)?MD2_AIRBORNE:0;
    if(state!=0x0102||p[0x17c3]>1)return 0;
    /* B44 retains the landing side in R105 as well as R102. */
    const unsigned side=street_mirror&&(flags==0x208||r102_stamp2(enemy,p))?2u:0u;
    return arena_motion_sample_flags(m,p,0xb3c,5,side,1,8)||
       arena_motion_sample_flags(m,p,0xb44,5,side,1,0x208)?MD2_LANDED:0;
 }
 if(state==0x0d01&&m->blend_frames==10&&(flags==8||flags==0x208))
    return md2_getup_row(enemy)?MD2_GETUP:0;
 if(half(p+0x54a)||m->blend_frames!=5)return 0;
 const unsigned kind=state==0x0701&&(flags&0x12cu)==4?MD2_AIRBORNE:
    state==0x0102&&(flags&0x12cu)==8?MD2_LANDED:0;
 const size_t row=kind==MD2_AIRBORNE?0xabc:(flags&0x200u)?0xb44:0xb3c;
 return kind&&m->motion.offset==word(r->bytes+row)&&m->sequence_offset==word(r->bytes+row+4)?kind:0;
}

/* The owning C1 and its exact MOT/SEQ pair must still describe the
 * completed sample. The next frame in +430 may cross an interval boundary. */
static int issued_motion_interval(const gh_actor_motion *m,const uint8_t *p,
    size_t row,size_t candidate,unsigned blend,unsigned call_flags,unsigned count,unsigned expected)
{
 if(m->blend_frames!=blend||m->flags!=call_flags||
    m->step_stage||m->sequence_stage||m->sequence_pending||
    !isfinite(m->sequence_time)||memcmp(p+0x41c,&m->sequence_time,4))return 0;
 const uint8_t *r=m->b.resource;const size_t n=m->b.resource_bytes,o=m->sequence_offset;
 gh_motion_view clip;
 if(!row||n<candidate+4||o>n||n-o<0x1c||m->motion.offset!=word(r+row)||o!=word(r+candidate)||
    gh_motion_open_mtb3(r,n,m->motion.offset,&clip)||clip.frames!=m->motion.frames||
    clip.count!=m->motion.count||clip.flags!=m->motion.flags||memcmp(r+o,"SEQ\0",4)||
    r[o+0x1b]!=1||half(r+o+0x12)!=count)return 0;
 const size_t table=half(r+o+0x10);
 if(table>n-o||n-o-table<count*8u)return 0;
 if(!isfinite(m->sequence_window)||m->sequence_window<0)return 0;
 return gh_actor_sequence_interval_mask(r+o+table,count,m->sequence_time,m->sequence_window)==expected;
}

static int motion_sample_data(const gh_actor_motion *m,const uint8_t *p,
    size_t row,size_t candidate,unsigned blend,unsigned call_flags,unsigned count,unsigned expected)
{
 return half(p+0x3ac)==expected&&issued_motion_interval(m,p,row,candidate,blend,call_flags,count,expected);
}

static int arena_motion_sample_pair(const gh_actor_motion *m,const uint8_t *p,
    size_t row,size_t candidate,unsigned blend,unsigned call_flags,unsigned count,unsigned expected)
{
 return p[0x17c3]==((call_flags&2u)>>1)&&
    motion_sample_data(m,p,row,candidate,blend,call_flags,count,expected);
}

static int arena_motion_sample_flags(const gh_actor_motion *m,const uint8_t *p,
    size_t row,unsigned blend,unsigned call_flags,unsigned count,unsigned expected)
{
 /* 21ADA8 selects 6C0. */
 return arena_motion_sample_pair(m,p,row,row+(row==0x6b8?8u:4u),blend,call_flags,count,expected);
}

static int arena_motion_sample(const gh_actor_motion *m,const uint8_t *p,
    size_t row,unsigned blend,unsigned count,unsigned expected)
{
 return arena_motion_sample_flags(m,p,row,blend,0,count,expected);
}

static int default_6c_sample(const gh_actor_motion *,const uint8_t *);
static int default_landed_sample(const gh_actor_motion *,const uint8_t *);
static int default_landed_sample_flags(const gh_actor_motion *,const uint8_t *,unsigned);

/* The unarmed pursuit selector in 21A538 shares the original MD1
 * melee pairs. Accept only ordinary samples from the installed attack.
 * The attack can already have been interrupted by the time impact runs. */
/* R101's unarmed MD0 and MD4 can receive another Give12 after the
 * lethal hit. The actor keeps the registered landed clip until 253DE8
 * installs a new fall. Validate the original timers at both boundaries. */
static int released_street_weapon(const gh_enemy_actor *enemy)
{
 const gh_enemy_entry *entry=&enemy->entry;
 return entry->b.work&&entry->b.work->room==0x101&&!enemy->timers.held&&!enemy->timers.room_weapon_drop_stage&&
    gh_registered_em03_loose361(entry,gh_enemy_timers_loose_weapon_runtime(&enemy->timers));
}

static int unarmed_fall(const gh_enemy_actor *enemy,const uint8_t *p,uint32_t behavior)
{
 const gh_enemy_timers *t=&enemy->timers;
 return word(p+0x16d0)==behavior&&
    !word(p+0x6ec)&&!word(p+0x6f0)&&!word(p+0x708)&&!t->held&&!t->loose&&
    !t->room_weapon_handle&&!t->room_weapon_factory&&!t->room_weapon_stage&&!t->room_weapon_drop_stage;
}

/* 2736F8 consumes the trigger on the delayed MD0 and MD4 actors.
 * Their later falls can retain pursuit without the turn bit. Verify
 * the live EMS identity before reusing their fall and landing checks. */
static int delayed_unarmed_pursuit(const gh_enemy_actor *enemy,const uint8_t *p,uint32_t behavior)
{
 const gh_enemy_entry *e=&enemy->entry;
 return e->b.work&&e->b.work->room==0x105&&e->request.flags==0x50100000u&&
    word(p+0x1644)==gh_enemy_cleared_placement_flags(e->request.flags)&&word(p+0x16c4)==2&&
    half(p+0x640)==e->request.entry_number&&p[0x1650]==e->request.appearance&&
    !e->request.dependency_flags&&word(p+0x564)==e->request.dependency_kind&&
    unarmed_fall(enemy,p,behavior);
}

/* 12C748 tests the remaining boost ticks at contact. 28FCA0 applies
 * 1.5 to HP only. The retained Give12 still selects the ordinary front
 * reaction and 271DA8 requests CORE40 followed by sound 121. */
static int boosted_md1_kick(const gh_enemy_actor *enemy,const uint8_t *p,const gh_title_player_view *player)
{
 const gh_enemy_entry *e=&enemy->entry;
 const gh_actor_motion *m=&enemy->motion.motion;
 if(!e->b.work||e->b.work->room!=0x102||e->request.dependency_kind!=0x203||e->request.dependency_flags||
    e->request.entry_number!=8||half(p+0x640)!=8||e->request.appearance||p[0x1650]||
    e->initialize.model.occurrence!=1||!gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model)||
    !unarmed_fall(enemy,p,0x04200002u)||!word(player->bytes+0x5fc)||word(player->bytes+0x5fc)>600||
    !owned_reaction_invocation(enemy)||!(m->sequence_time>=0&&m->sequence_time<m->motion.frames)||
    !arena_motion_sample(m,p,0x69c,10,5,0x80))return 0;
 const unsigned hp=half(p+0x54a),prior=word(p+0x17ac);
 if(word(p+0x2f4)==0x11500&&word(p+0x16d4)==0x08000400u)
    return (hp>18&&hp<=half(p+0x548))||(hp&&prior==hp+18&&prior<=half(p+0x548)&&word(p+0x17b4)==12);
 return word(p+0x2f4)==0x101&&hp&&prior==hp+18&&prior<=half(p+0x548)&&word(p+0x17b4)==12;
}

static int unarmed_street_fall(const gh_enemy_actor *enemy,const uint8_t *p,uint32_t behavior)
{
 const gh_enemy_entry *e=&enemy->entry;
 return e->b.work&&e->b.work->room==0x101&&unarmed_fall(enemy,p,behavior);
}

/* 28FCD8 doubles HP loss for this unarmed Heat target. 28FD34
 * clamps lethal hits. The reaction and impact still use raw Give12.
 * Move can run after the body ledger was cleared. */
int gh_enemy_md4_heat_debit(const gh_enemy_actor *enemy)
{
 if(!enemy||!enemy->entry.b.init||enemy->entry.b.init->heat[0x10]!=1||
    enemy->entry.request.dependency_kind!=0x202||enemy->entry.request.dependency_flags||
    enemy->entry.initialize.model.occurrence!=4||enemy->entry.object.view.size<=0x17c3)return 0;
 const uint8_t *p=enemy->entry.object.view.bytes;
 if(!p||p[0x622]||!enemy->entry.b.work||enemy->entry.b.work->room!=0x101||
    word(p+0x17b4)!=12||p[0x17c3]||p[0x2f7])return 0;
 const unsigned prior=word(p+0x17ac),hp=half(p+0x54a);
 if(!prior||prior>half(p+0x548))return 0;
 return hp?(half(p+0x2f4)==0x101&&p[0x2f6]<=1&&prior==hp+24):
    (half(p+0x2f4)==0x701&&p[0x2f6]<=1&&prior<=24);
}

/* 21A538 shares these unarmed attacks between MD1 and MD4. Only
 * three rows have a second sequence. Re-read the selected track at
 * the completed sample even if +430 has already left the Give window. */
static int unarmed_attack_sample(const gh_actor_motion *m,const uint8_t *p,
 unsigned flags,int alternate)
{
 if(alternate){
    const unsigned side=2u*p[0x17c3];
    if(arena_motion_sample_pair(m,p,0x6a4,0x6ac,10,side,5,flags)||
       arena_motion_sample_pair(m,p,0x6dc,0x6e4,10,side,4,flags)||
       arena_motion_sample_pair(m,p,0x6f4,0x6fc,10,side,4,flags))return 1;
 }
 return arena_motion_sample(m,p,0x6f4,10,4,flags)||arena_motion_sample(m,p,0x6a4,10,5,flags)||
    arena_motion_sample(m,p,0x6b0,10,6,flags)||arena_motion_sample(m,p,0x6dc,10,4,flags)||
    arena_motion_sample(m,p,0x69c,10,5,flags);
}

int gh_enemy_md4_interrupted_sample(const gh_enemy_actor *enemy)
{
 if(!enemy||enemy->entry.request.dependency_kind!=0x202||!enemy->entry.object.view.bytes||
    enemy->entry.object.view.size<=0x17c3)return 0;
 const uint8_t *p=enemy->entry.object.view.bytes;
 const gh_actor_motion *m=&enemy->motion.motion;
 const unsigned flags=half(p+0x3ac);
 if(enemy->entry.initialize.model.occurrence!=4||enemy->timers.held||enemy->timers.loose||
    enemy->timers.room_weapon_drop_stage||!gh_enemy_entry_model_has_registered_resource(m->b.model)||
    !owned_reaction_invocation(enemy)||!(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
 /* A second Give may overlap the lethal 253DE8 bind. 20DA18
  * sees the newly saved zero HP and keeps the active fall.
  * At frame 13 the simultaneous bit 8 takes priority instead. */
 const int restarted=!word(p+0x17ac)&&unarmed_street_fall(enemy,p,0x04201002u);
 if(flags==4)return word(p+0x2f4)==0x10701&&
    (word(p+0x16d0)==0x24201102u||delayed_unarmed_pursuit(enemy,p,0x24201002u)||restarted)&&
    word(p+0x16d4)==0x08000000u&&!half(p+0x54a)&&word(p+0x17ac)<=12&&
    word(p+0x17ac)<=half(p+0x548)&&word(p+0x17b4)==12&&
    !enemy->timers.room_weapon_stage&&arena_motion_sample(m,p,0x5e0,5,3,4);
 /* 20B798 restarts 0701 without restoring the credited HP. This
  * clip remains installed until 253DE8 replaces it. */
 if(flags==0x208&&(word(p+0x16d0)==0x24200102u||delayed_unarmed_pursuit(enemy,p,0x24200002u)||
    unarmed_street_fall(enemy,p,0x04200002u))&&word(p+0x16d4)==0x08000000u&&
    !half(p+0x54a)&&word(p+0x17b4)==12&&word(p+0x17ac)<=12&&word(p+0x17ac)<=half(p+0x548))
    return (word(p+0x2f4)==0x10102||(word(p+0x2f4)==0x701&&!word(p+0x17ac)))&&
        !enemy->timers.room_weapon_stage&&default_landed_sample(m,p);
 if(flags&0x12cu)return 0;
 /* 24DCD8 owns both front rows. A second Take may arrive before
  * the counter interval opens or the first recoil has finished. */
 /* Both recoil rows publish 0x10 late (39..56 or 30..91). It
  * does not enter 20B528's aerial, landed or counter arms. */
 if(m->blend_frames==2)return !(flags&~0x10u)&&
    (arena_motion_sample(m,p,0x784,2,1,flags)||arena_motion_sample(m,p,0x78c,2,1,flags));
 /* 23D134 recovery and 658 pursuit both have empty SEQ tracks.
  * Match the published state before Take, then the original row
  * through reaction dispatch until the next C1 replaces it. */
 const uint32_t action=word(p+0x2f4);
 if(!flags&&word(p+0x16d4)==0x08000000u){
    const int after=action==0x101||action==0x701;
    const int walking=word(p+0x16d0)==0x24200502u;
    /* 23AFD8 uses 7C4 for MD4 too. 20B18C restores the saved HP
     * and publishes 01006900 before the 274238 cue can suspend. */
    if(((action&~0x01000000u)==0x16900||action==0x01006900)&&word(p+0x16d0)==0x24202502u&&
       isfinite(number(p+0x173c))&&number(p+0x173c)>0&&
       arena_motion_sample(m,p,0x7c4,3,0,0))return 1;
    if((after||((walking||word(p+0x16d0)==0x24200402u)&&action==0x16c00))&&
       default_6c_sample(m,p))return 1;
    if((after||(walking&&action==0x10700))&&arena_motion_sample(m,p,0x658,10,0,0))return 1;
    /* 258D80 draws one of these two rows after Give2E. The next
     * 20A5DC updates saved HP and 20A608 replaces the power before
     * reaction dispatch, while the same clip remains installed. */
    if((after||(action==0x11101&&word(p+0x16d0)==0x24200102u))&&
       (arena_motion_sample_flags(m,p,0x5f8,3,m->flags,0,0)||
        arena_motion_sample_flags(m,p,0x600,3,m->flags,0,0)))return 1;
 }
 /* 223470 and 213710 leave the issued C1 in place across 20D398.
  * A successful counter refunds the debit before 23E6B0 runs. */
 if(!flags&&p[0x17c3]<=1){
    const int after=action==0x101||action==0x701||
        (action==0x7000&&word(p+0x17b4)==12&&half(p+0x54a)&&
         word(p+0x17ac)==half(p+0x54a)&&word(p+0x17ac)<=half(p+0x548));
    if((after||(action==0x11800&&word(p+0x16d0)==0x24200002u&&word(p+0x16d4)==0x08000400u))&&
       m->sequence_time<10&&arena_motion_sample_flags(m,p,0x6e8,3,2u*p[0x17c3],5,0))return 1;
    /* 2311EC falls through to 1C0 for dep202, even though this is
     * MD4. Keep the issued partner call through 20D398 and 24DCD8. */
    if((after||action==0x16500)&&word(p+0x16d0)==0x24200002u&&
       word(p+0x16d4)==0x08000000u&&m->motion.frames==51&&
       arena_motion_sample_flags(m,p,gh_enemy_partner_row(enemy->entry.request.dependency_kind),10,2u*p[0x17c3],0,0))return 1;
    /* 213710 can zero the action after a stride. The next Take runs
     * before dispatch installs a new motion, still on the empty 660 SEQ. */
    if((after||((!action||action==0x10600)&&word(p+0x16d0)==0x24200402u&&word(p+0x16d4)==0x08000000u))&&
       arena_motion_sample_flags(m,p,0x660,10,2u*p[0x17c3],0,0))return 1;
 }
 /* Rank five selects the alternate SEQ on three 21A538 rows.
  * Match the issued interval at +41C, including fractional steps
  * that reach a different mask at the next cursor in +430. */
 if(unarmed_street_fall(enemy,p,0x04200002u)&&
    ((action==0x11500&&word(p+0x16d4)==0x08000400u)||
     ((action==0x101||action==0x701)&&(word(p+0x16d4)&~0x400u)==0x08000000u&&
      word(p+0x17b4)==12&&word(p+0x17ac)<=half(p+0x548)&&
      (word(p+0x17ac)==half(p+0x54a)+12u||gh_enemy_md4_heat_debit(enemy)))||
     (action==0x7000&&word(p+0x16d4)==0x08000000u&&word(p+0x17b4)==12&&
      half(p+0x54a)&&word(p+0x17ac)==half(p+0x54a)&&word(p+0x17ac)<=half(p+0x548)))&&
    p[0x17c3]<=1){
    return unarmed_attack_sample(m,p,flags,1);
 }
 return unarmed_attack_sample(m,p,flags,0);
}

/* A second 20A178 can interrupt either the next swing or the
 * standing response. Authenticate the issued pair before and after
 * 20A524 replaces the saved HP. */
static int registered_md4_heat_kick(const gh_enemy_actor *enemy,const uint8_t *p)
{
 const gh_enemy_entry *entry=&enemy->entry;
 const gh_hitarea_object *body=&enemy->hitareas.units[0];
 const gh_title_player_view *player=NULL;
 if(entry->request.dependency_kind!=0x202||entry->request.dependency_flags||
    !p||entry->object.view.bytes!=p||entry->object.view.size<=0x17c3||word(p+0x564)!=0x202||
    p[0x622]||p[0x17b9]||p[0x17ba]!=1||p[0x17bb]!=1||p[0x17bc]!=1||p[0x17bd]!=1||p[0x17c3]||
    !unarmed_street_fall(enemy,p,0x04200002u)||!gh_enemy_entry_model_is_default_counter(&entry->initialize.model.model)||
    !enemy->hitareas.created[0]||gh_hitarea_object_last_hit_actor(body,&player)||
    !registered_player_take_mode(enemy,body,player,0x202,1)||!(word(player->bytes+0x15f4)&0x10u)||
    word(body->bytes+0x44)!=0x12000a||word(body->bytes+0x4c)!=12||
    !gh_enemy_md4_interrupted_sample(enemy))return 0;
 const unsigned state=word(p+0x2f4),hp=half(p+0x54a),prior=word(p+0x17ac);
 const unsigned status=word(p+0x16d4),blend=enemy->motion.motion.blend_frames;
 if(state==0x11500)return blend==10&&hp&&hp<=half(p+0x548)&&status==0x08000400;
 if(state==0x10101)return blend==2&&status==0x08000000&&hp&&prior<=half(p+0x548)&&
    word(p+0x17b4)==12&&(prior==hp+24||prior==hp);
 return (state==0x101||state==0x701)&&(status&~0x400u)==0x08000000&&
    (blend==2||blend==10)&&gh_enemy_md4_heat_debit(enemy);
}

/* 23D134 publishes the same zero-event flag track on either side of
 * the six ordinary recoveries. Caller checks the registered C1 owner,
 * dependency and hit source before accepting the completed sample. */
static int default_6c_sample(const gh_actor_motion *m,const uint8_t *p)
{
 if(!(m->sequence_time>=0&&m->sequence_time<m->motion.frames)||(m->flags&~2u))return 0;
 for(unsigned i=0;i<DEFAULT_6C_COUNT;i++)
    if(arena_motion_sample_flags(m,p,default_6c_rows[i],10,m->flags,0,0))return 1;
 return 0;
}

/* 24DC38 draws the front recoil once. 20A4CC/20B528/20B960 and
 * 20D45C read neither the next frame nor bit 10 as a damage gate.
 * Match the published flags to the selected row's actual interval. */
static int front_recoil_pair_flags(const gh_actor_motion *m,const uint8_t *p,
    unsigned first,unsigned flags,unsigned call_flags)
{
 return (flags==0||flags==0x10)&&
    (arena_motion_sample_flags(m,p,first,2,call_flags,1,flags)||
     arena_motion_sample_flags(m,p,first+8,2,call_flags,1,flags));
}

static int front_recoil_pair(const gh_actor_motion *m,const uint8_t *p,unsigned first,unsigned flags)
{
 return front_recoil_pair_flags(m,p,first,flags,0);
}

static int front_recoil_sample(const gh_actor_motion *m,const uint8_t *p,unsigned flags)
{
 return front_recoil_pair(m,p,0x2e0,flags);
}

/* 2557F8 can leave pressure active across the next attack. 26ECD0's
 * timer owns the dim effect bit in 16D0. It is independent of the
 * identically numbered attack interval bit in 3AC. */
static int card_behavior(const uint8_t *p,unsigned expected)
{
 const unsigned behavior=word(p+0x16d0),timer=word(p+0x16ec);
 return behavior==expected||(behavior==(expected|0x800u)&&timer&&timer<=300);
}

/* Runtime EM27 has the same 23B074 guard on both sides of timer expiry.
 * The outgoing +430 cursor can have moved beyond the sampled flags. */
static int registered_room363_guard(const gh_enemy_actor *enemy)
{
 const gh_actor_model *model=&enemy->entry.initialize.model.model;
 const gh_om_object *object=gh_enemy_timers_room_weapon(&enemy->timers);
 return object&&gh_registered_em27_room363(model,NULL)==object&&model->motion_owner==&enemy->motion.motion;
}

static int r105_counter_clip(const gh_enemy_actor *enemy,const uint8_t *p)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 return card_behavior(p,0x04202402u)&&word(p+0x16d4)==0x08000000u&&
    p[0x17bc]==2&&p[0x17bd]==2&&!word(p+0x6ec)&&gh_enemy_entry_has_exchange_item(&enemy->entry)&&
    isfinite(number(p+0x173c))&&(gh_enemy_entry_model_is_r105_em27(m->b.model)||registered_room363_guard(enemy)||
      (gh_enemy_em27_unarmed_exchange(enemy)&&m->sequence_time>=0&&m->sequence_time<m->motion.frames))&&
    owned_reaction_invocation_flags(enemy,2)&&arena_motion_sample_flags(m,p,0x39c,3,m->flags,1,0xc0);
}

/* 215C60 can be interrupted on EC/F0. 25886C loops 5F0/F4 while
 * +17CC is positive. Both calls blend for three frames, but only
 * EC carries flag 40 and has the late 10 interval at sample 16. */
static int r105_short_kick_sample(const gh_enemy_actor *enemy,const uint8_t *p,int post)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 const unsigned action=word(p+0x2f4);
 const float timer=number(p+0x17cc);
 if(!gh_enemy_entry_model_is_r105_em27(m->b.model)||!isfinite(timer)||
    !enemy->entry.b.init||enemy->entry.b.init->heat[0x10]||word(p+0x6ec)||p[0x622]||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames)||
    word(p+0x16d4)!=0x08000000u)return 0;
 if(!post&&action==0x01010a00u)
    return timer<=0&&word(p+0x16d0)==0x04200002u&&
       owned_reaction_invocation_flags(enemy,0x42u)&&(m->flags&0x40u)&&
       arena_motion_sample_flags(m,p,0xec,3,m->flags,1,0);
 if(action!=(post?0x701u:0x10f01u)||!(timer>0)||word(p+0x16d0)!=0x04200082u||
    !owned_reaction_invocation_flags(enemy,2))return 0;
 /* 268508 can arm stun while 24DC38's 2E0/2E8 is still playing.
  * A second kick can replace 0101 before 2580B8 issues 5F0. */
 return arena_motion_sample_flags(m,p,0x5f0,3,m->flags,0,0)||
    (post&&front_recoil_pair_flags(m,p,0x2e0,half(p+0x3ac),m->flags));
}

/* 257D88 can start a new stun after binding 368. The 358 row
 * already had time left. Both publish 208 only while grounded. */
/* 257D30 keeps 358/368 from the grounded interval through the
 * upright recovery. 20B528 tests the sampled flag, not the cursor. */
static int street_rise_sample(const gh_enemy_actor *enemy,const uint8_t *p,unsigned state)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 const float timer=number(p+0x17cc);
 const unsigned flags=half(p+0x3ac);
 if(!street_card_owner(m->b.model)||!enemy->entry.b.init||enemy->entry.b.init->heat[0x10]||
    word(p+0x2f4)!=state||!card_behavior(p,timer>0?0x04200082u:0x04200002u)||
    word(p+0x16d4)!=0x08000000u||!isfinite(timer)||p[0x436]||p[0x622]||word(p+0x6ec)||
    p[0x17b8]!=2||p[0x17c3]>1||word(p+0x17b4)!=12||!owned_reaction_invocation(enemy)||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames)||
    (flags!=0x208&&flags&&flags!=0x10))return 0;
 return arena_motion_sample_flags(m,p,0x358,10,2u*p[0x17c3],2,flags)||
    arena_motion_sample_flags(m,p,0x368,10,2u*p[0x17c3],2,flags);
}

static int exchanged_grounded_rise(const gh_enemy_actor *enemy,const uint8_t *p,unsigned state)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 const float timer=number(p+0x17cc);
 const int released=gh_enemy_em27_unarmed_exchange(enemy)&&p[0x17b8]==2&&p[0x17c3]<=1&&
    m->flags==2u*p[0x17c3]&&word(p+0x17b4)==12;
 if(word(p+0x2f4)!=state||!card_behavior(p,timer>0?0x04200082u:0x04200002u)||
    (word(p+0x16d4)&(released?~1u:~0u))!=0x08000000u||!isfinite(timer)||p[0x436]||
    word(p+0x6ec)||p[0x622]||!enemy->entry.b.init||enemy->entry.b.init->heat[0x10]||
    (!released&&!gh_enemy_entry_model_is_r105_em27(m->b.model)&&!gh_enemy_entry_model_is_r103_balcony(m->b.model)&&
     !gh_enemy_entry_model_is_r101_gate_guard(m->b.model))||
    !owned_reaction_invocation(enemy)||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
 return arena_motion_sample_flags(m,p,0x358,10,m->flags,2,0x208)||
    arena_motion_sample_flags(m,p,0x368,10,m->flags,2,0x208);
}

static int reinforcement_md0(const gh_enemy_actor *enemy,const uint8_t *p)
{
 const gh_enemy_entry *entry=&enemy->entry;
 return entry->b.work&&entry->b.work->room==0x105&&entry->request.dependency_kind==0x200&&
    !entry->request.dependency_flags&&!entry->initialize.model.occurrence&&
    word(p+0x564)==0x200&&gh_enemy_entry_model_is_default_counter(&entry->initialize.model.model)&&
    gh_enemy_entry_model_has_registered_resource(&entry->initialize.model.model)&&
    word(p+0x16d0)==0x24200102u;
}

static int side_pursuit_sample_owner(const gh_actor_motion *,const uint8_t *);
static int side_md0_rise(const gh_enemy_actor *enemy,const uint8_t *p)
{
 if(!enemy)return 0;
 const gh_actor_motion *m=&enemy->motion.motion;
 return enemy->entry.request.dependency_kind==0x200&&p[0x17b8]==1&&
    side_pursuit_sample_owner(m,p)&&gh_actor_motion_registered_md0_wave_counter(&m->b);
}

/* 257948 uses the same unarmed 368 pair for MD0 and MD1. The
 * completed sample owns SEQ208 even as +430 advances past its end. */
static int unarmed_rise_sample(const gh_enemy_actor *enemy,const uint8_t *p)
{
 const gh_enemy_entry *entry=&enemy->entry;
 const unsigned dep=entry->request.dependency_kind;
 const gh_enemy_timers *t=&enemy->timers;
 return ((dep==0x200&&!entry->initialize.model.occurrence)||
         (dep==0x203&&entry->initialize.model.occurrence==1))&&word(p+0x564)==dep&&
    !entry->request.dependency_flags&&!t->held&&(!t->loose||released_street_weapon(enemy))&&!t->room_weapon_drop_stage&&
    !t->room_weapon_handle&&!t->room_weapon_stage&&!t->room_weapon_factory&&
    (word(p+0x16d0)==0x04200002u||reinforcement_md0(enemy,p)||side_md0_rise(enemy,p))&&
    word(p+0x16d4)==0x08000000u&&p[0x17c3]<=1&&
    isfinite(number(p+0x17cc))&&owned_reaction_invocation(enemy)&&
    arena_motion_sample_flags(&enemy->motion.motion,p,0x368,10,2u*p[0x17c3],2,0x208);
}

/* 20B6BC restores HP before 2740D8 draws a fresh mirror. */
int gh_enemy_unarmed_rise_flip(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 if(!enemy||!player||!enemy->entry.object.view.bytes||enemy->entry.object.view.size<0x1867)return 0;
 const uint8_t *p=enemy->entry.object.view.bytes;
 return word(p+0x2f4)==0x1401&&
    half(p+0x54a)&&word(p+0x17ac)==half(p+0x54a)&&word(p+0x17ac)<=half(p+0x548)&&
    word(p+0x17b4)==12&&!p[0x1866]&&word(p+0x54c)==0x40a00000u&&
    word(p+0x17c4)==UINT32_MAX&&!half(p+0x17c8)&&number(p+0x17cc)<=0&&
    registered_player_ledger(enemy,&enemy->hitareas.units[0],player)&&
    registered_default_contact_owner(enemy,p,0x12)&&unarmed_rise_sample(enemy,p);
}

int gh_enemy_r105_rise_flip(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 if(!enemy||!player||!enemy->entry.object.view.bytes||enemy->entry.object.view.size<0x1867)return 0;
 const uint8_t *p=enemy->entry.object.view.bytes;
 const gh_title_player_view *source=NULL;
 return gh_enemy_entry_has_exchange_item(&enemy->entry)&&word(p+0x564)==0x227&&number(p+0x17cc)<=0&&
    half(p+0x54a)&&word(p+0x17ac)==half(p+0x54a)&&word(p+0x17ac)<=half(p+0x548)&&
    word(p+0x17b4)==12&&!p[0x1866]&&word(p+0x54c)==0x40a00000u&&
    word(p+0x17c4)==UINT32_MAX&&!half(p+0x17c8)&&exchanged_grounded_rise(enemy,p,0x1401)&&
    gh_enemy_em27_triangle_take(enemy,p)&&
    !gh_hitarea_object_last_hit_actor(&enemy->hitareas.units[0],&source)&&source==player;
}

/* 235338 issued 50C/510. 20BBB0 replaces 4B00 with 0701 on a
 * lethal Give12, before the motion or its attack flags are released. */
/* 234DE0, both ordinary and highest-rank SEQs cover the same
 * lead-in and recovery. 25..27 is the active catch, not a windup. */
static int balcony_grab_interrupt(const gh_actor_motion *m,const uint8_t *p)
{
 const float t=m->sequence_time;
 if(!(t>=0&&t<61)||m->motion.frames!=61||(t>=20&&t<=27))return 0;
 const unsigned flags=t<10?0:t<20?0x800:t<44?0:0x10;
 return arena_motion_sample_pair(m,p,0x50c,0x510,10,m->flags,4,flags)||
    arena_motion_sample_pair(m,p,0x50c,0x514,10,m->flags,4,flags);
}

/* 234DE0 uses either 50C track. The grab's 20..25 vulnerable
 * interval overlaps bit 800 and touches bit 1 at frame 25. */
static int balcony_grab_critical(const gh_actor_motion *m,const uint8_t *p)
{
 const unsigned flags=half(p+0x3ac);
 return (flags==0x900u||flags==0x901u)&&m->motion.frames==61&&
    m->sequence_time>=20&&m->sequence_time<=25&&
    (arena_motion_sample_pair(m,p,0x50c,0x510,10,m->flags,4,flags)||
     arena_motion_sample_pair(m,p,0x50c,0x514,10,m->flags,4,flags));
}

/* Give07 on 234DE0's own 50C interval reaches 20A574 unchanged.
 * The incoming Square is power three; six belongs only to the saved debit. */
static int balcony_grab_square_packet(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 if(!enemy||!balcony_player_strike(enemy,player))return 0;
 const uint8_t *p=enemy->entry.object.view.bytes;
 const gh_hitarea_object *body=&enemy->hitareas.units[0];
 return half(body->bytes+0x46)==7&&half(body->bytes+0x44)==100&&word(body->bytes+0x4c)==3&&
    p[0x17b8]==2&&p[0x17c3]<=1&&!p[0x622]&&word(p+0x16d0)==0x04200002u&&
    (word(p+0x16d4)&~0x400u)==0x08000000u&&owned_reaction_invocation(enemy)&&
    isfinite(number(p+0x17cc))&&number(p+0x17cc)<=0&&
    isfinite(number(p+0x1734))&&number(p+0x1734)<=0&&
    isfinite(number(p+0x1740))&&number(p+0x1740)<=0&&
    balcony_grab_critical(&enemy->motion.motion,p);
}

static int balcony_grab_square_critical(const gh_actor_model *model)
{
 if(!gh_enemy_entry_model_is_r103_balcony(model)||!model->motion_owner)return 0;
 const gh_enemy_entry *e=model->enemy_entry;const uint8_t *p=model->root.bytes;
 return e->b.init&&!e->b.init->heat[0x10]&&p==e->object.view.bytes&&
    word(p+0x2f4)==0x101u&&half(p+0x54a)&&word(p+0x17b4)==6&&
    word(p+0x17ac)==half(p+0x54a)+6u&&word(p+0x17ac)<=half(p+0x548)&&
    p[0x17b8]==2&&p[0x17c3]<=1&&!p[0x622]&&!word(p+0x6ec)&&
    p[0x17b9]==2&&p[0x17ba]==2&&p[0x17bb]==1&&p[0x17bc]==2&&p[0x17bd]==2&&
    word(p+0x16d0)==0x04200002u&&(word(p+0x16d4)&~0x400u)==0x08000000u&&
    registered_reaction_invocation(e,model->motion_owner,2u)&&
    balcony_grab_critical(model->motion_owner,p);
}

int gh_enemy_r103_grab_square_post(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 if(!balcony_grab_square_packet(enemy,player))return 0;
 const uint8_t *p=enemy->entry.object.view.bytes;
 return word(p+0x2f4)==0x101u&&half(p+0x54a)&&word(p+0x17b4)==6&&
    word(p+0x17ac)==half(p+0x54a)+6u&&word(p+0x17ac)<=half(p+0x548);
}

static int md0_grab_windup(const gh_actor_motion *m,const uint8_t *p)
{
 return m->sequence_time>=0&&m->sequence_time<20&&m->sequence_time<m->motion.frames&&
    arena_motion_sample_flags(m,p,0x50c,10,m->flags,4,m->sequence_time<10?0:0x800);
}

/* At 20BB80 an unamplified kick can exhaust HP during an attack
 * as well as during 50C. Retain the owning 144 sample after 0701
 * replaces 1500. Bit 40 survives the active and doubled Give windows. */
static int md0_attack_tail_144(const gh_actor_motion *m,const uint8_t *p)
{
 return m->sequence_time>=0&&m->sequence_time<m->motion.frames&&
    arena_motion_sample_flags(m,p,0x144,10,m->flags,5,0x40);
}

static int north_heat_exchange(const gh_enemy_actor *enemy)
{
 const gh_actor_model *model=enemy->motion.motion.b.model;
 return model&&model->work&&model->work->room==0x101&&model->enemy_entry==&enemy->entry&&
    gh_enemy_entry_model_is_placed_em27(model)&&gh_enemy_entry_has_exchange_item(&enemy->entry)&&
    enemy->entry.b.init&&enemy->entry.b.init->heat[0x10]==1;
}

/* 253F04 can hand off to 0D01 while the last 5E0/5E8 sample
 * still owns SEQ 218. 20B528 tests bit 8 before bit 4. The counter
 * draw at 20B630 still occurs during stun, but cannot restore HP. */
static int exchanged_stunned_ground_sample(const gh_enemy_actor *enemy,const uint8_t *p,int post)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 const unsigned state=word(p+0x2f4);
 return (post?state==0x701u:(state==0xd01u||state==0x10701u))&&
    (north_heat_exchange(enemy)?
       (card_behavior(p,0x04201382u)||(post&&card_behavior(p,0x04200382u))):
       (card_behavior(p,0x04201082u)||(post&&card_behavior(p,0x04200082u))))&&
    word(p+0x16d4)==0x08000000u&&isfinite(number(p+0x17cc))&&number(p+0x17cc)>0&&
    !word(p+0x6ec)&&!p[0x622]&&word(p+0x17b4)==12&&
    p[0x17c3]<=1&&owned_reaction_invocation(enemy)&&
    m->sequence_time>=0&&m->sequence_time<m->motion.frames&&
    arena_motion_sample_flags(m,p,p[0x17c3]?0x5e8:0x5e0,5,2u*p[0x17c3],3,0x218);
}

static int r105_stunned_ground(const gh_enemy_actor *enemy,const uint8_t *p,int post)
{
 return gh_enemy_entry_model_is_r105_em27(enemy->motion.motion.b.model)&&
    exchanged_stunned_ground_sample(enemy,p,post);
}

static int default_landed_sample_flags(const gh_actor_motion *,const uint8_t *,unsigned);

static int exchange_landed_sample(const gh_enemy_actor *enemy,const uint8_t *p)
{
 /* 25EDF4 chooses the pair by the sampled SEQ and one random bit.
  * The mirror comes from 17C3 independently of the row choice. */
 return p[0x17c3]<=1&&owned_reaction_invocation(enemy)&&
    default_landed_sample_flags(&enemy->motion.motion,p,2u*p[0x17c3]);
}

/* 230F20 keeps the leader on 1B8 while 2311A8 switches its
 * partner. During SEQ20 the same Take first tests 20DA18. */
static int arena_leader_loss(const gh_enemy_actor *enemy,const gh_title_player_view *player,const uint8_t *p)
{
 const gh_enemy_entry *e=&enemy->entry;
 const gh_actor_motion *m=&enemy->motion.motion;
 const unsigned flags=half(p+0x3ac),power=flags&0x100u?24u:12u;
 const uint8_t *give=enemy->hitareas.units[0].bytes;
 const int side=e->b.work&&e->b.work->room==0x101&&e->request.appearance==6&&p[0x1650]==6&&
    gh_enemy202_is_room_supported_profile(&e->request,0x101);
 /* 2736F8 has consumed the Set bit on the delayed reinforcement.
  * The registered MD0 binding checks both the request and the live flags. */
 const int street=e->b.work&&e->b.work->room==0x105&&e->request.flags==0x50100000u&&
    word(p+0x16d0)==0x24200002u&&word(p+0x16d4)==0x08000000u&&
    !enemy->timers.held&&!enemy->timers.loose&&!enemy->timers.room_weapon_factory&&
    !enemy->timers.room_weapon_handle&&!enemy->timers.room_weapon_stage&&!enemy->timers.room_weapon_drop_stage;
 /* 20B960 needs the airborne bit, including the lead-in before
  * 800 opens. Match the full sampled mask against the six intervals. */
 return (side||street)&&(flags&0x20u)&&!(flags&8u)&&e->request.dependency_kind==0x200&&
    !e->request.dependency_flags&&gh_actor_motion_registered_md0_wave_counter(&m->b)&&
    !word(p+0x6ec)&&!p[0x17c3]&&!p[0x622]&&p[0x17b8]==1&&p[0x17bd]==1&&
    registered_player_ledger(enemy,&enemy->hitareas.units[0],player)&&owned_reaction_invocation(enemy)&&
    half(give+0x46)==0x12&&word(give+0x4c)==12&&half(p+0x54a)>0&&
    word(p+0x17ac)==half(p+0x54a)+power&&word(p+0x17ac)<=half(p+0x548)&&word(p+0x17b4)==power&&
    m->motion.frames==61&&m->sequence_time>=0&&m->sequence_time<61&&
    arena_motion_sample_flags(m,p,0x1b8,5,0,6,flags);
}

/* 240548's unmirrored MD0 leap: stock100[22,32] overlaps20/800
 * through31. Check the completed interval, not the next430 cursor. */
static int balcony_leap_critical_sample(const gh_actor_motion *m,const uint8_t *p)
{
 const unsigned flags=half(p+0x3ac);
 return (flags==0x920u||flags==0x921u)&&m->motion.frames==61&&
    m->sequence_time>=22&&m->sequence_time<=31&&
    arena_motion_sample_flags(m,p,0x1b8,5,0,6,flags);
}

static int balcony_leap_critical_take(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 if(!enemy||!balcony_player_strike(enemy,player)||!gh_enemy_em27_triangle_take(enemy,enemy->entry.object.view.bytes))return 0;
 const uint8_t *p=enemy->entry.object.view.bytes;
 return p[0x17b8]==2&&!p[0x17c3]&&!p[0x622]&&word(p+0x16d0)==0x04200002u&&
    word(p+0x16d4)==0x08000000u&&owned_reaction_invocation(enemy)&&
    isfinite(number(p+0x1734))&&number(p+0x1734)<=0&&
    isfinite(number(p+0x1740))&&number(p+0x1740)<=0&&
    isfinite(number(p+0x17cc))&&number(p+0x17cc)<=0&&
    balcony_leap_critical_sample(&enemy->motion.motion,p);
}

/* 20BA3C installs0701 before critical impact; the old leap C1 still
 * owns both direct CORE births and the first253DE8 invocation. */
int gh_enemy_r103_leap_critical_post(const gh_actor_model *model)
{
 if(!gh_enemy_entry_model_is_r103_balcony(model)||!model->motion_owner)return 0;
 const gh_enemy_entry *e=model->enemy_entry;const uint8_t *p=model->root.bytes;
 return e->b.init&&!e->b.init->heat[0x10]&&p==e->object.view.bytes&&
    word(p+0x2f4)==0x701u&&half(p+0x54a)&&word(p+0x17b4)==24&&
    word(p+0x17ac)==half(p+0x54a)+24u&&word(p+0x17ac)<=half(p+0x548)&&
    p[0x17b8]==2&&!p[0x17c3]&&!p[0x622]&&!word(p+0x6ec)&&
    p[0x17b9]==2&&p[0x17ba]==2&&p[0x17bb]==1&&p[0x17bc]==2&&p[0x17bd]==2&&
    word(p+0x16d0)==0x04200002u&&word(p+0x16d4)==0x08000000u&&
    registered_reaction_invocation(e,model->motion_owner,2u)&&
    balcony_leap_critical_sample(model->motion_owner,p);
}

/* 20A818 pressure cues precede the leap's0701 store. The exact24
 * debit and old1B8/C1 own both births; queued PCM pins this resource. */
int gh_enemy_r103_leap_pressure_voice(const gh_actor_model *model)
{
 if(!gh_enemy_entry_model_is_r103_balcony(model)||!model->motion_owner)return 0;
 const gh_enemy_entry *e=model->enemy_entry;const uint8_t *p=model->root.bytes;
 return e->b.init&&!e->b.init->heat[0x10]&&p==e->object.view.bytes&&
    word(p+0x2f4)==0x14200u&&half(p+0x54a)&&word(p+0x17b4)==24&&
    word(p+0x17ac)==half(p+0x54a)+24u&&word(p+0x17ac)<=half(p+0x548)&&
    (int32_t)word(p+0x16e8)>200&&word(p+0x54c)==0x40400000u&&
    half(p+0x17ca)==10&&!word(p+0x424)&&!word(p+0x16dc)&&
    p[0x17b8]==2&&!p[0x17c3]&&!p[0x622]&&!word(p+0x6ec)&&
    p[0x17b9]==2&&p[0x17ba]==2&&p[0x17bb]==1&&p[0x17bc]==2&&p[0x17bd]==2&&
    word(p+0x16d0)==0x04200002u&&word(p+0x16d4)==0x08000000u&&
    registered_reaction_invocation(e,model->motion_owner,2u)&&
    balcony_leap_critical_sample(model->motion_owner,p);
}

static int balcony_leap_sample(const gh_actor_motion *m,const uint8_t *p)
{
 return half(p+0x3ac)==0x820&&m->motion.frames==61&&m->sequence_time>=10&&m->sequence_time<22&&
    arena_motion_sample_flags(m,p,0x1b8,5,0,6,0x820);
}

/* 20B960 tests SEQ20 independently of the remaining HP. Retain
 * 28FB88's exact nonlethal loss for the counter and the 0701 fall. */
static int unarmed_em27_leap_loss(const gh_enemy_actor *enemy,const uint8_t *p)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 const unsigned hp=half(p+0x54a);
 return hp&&word(p+0x17ac)==hp+12u&&word(p+0x17ac)<=half(p+0x548)&&word(p+0x17b4)==12&&
    p[0x17b8]==2&&!p[0x17c3]&&!p[0x622]&&!word(p+0x6ec)&&word(p+0x16d4)==0x08000000u&&
    (gh_enemy_entry_model_is_r103_balcony(m->b.model)||
     (gh_enemy_entry_model_is_r101_wave4(m->b.model)&&gh_enemy_entry_has_exchange_item(&enemy->entry)&&
      word(p+0x16d0)==0x24200002u&&!word(p+0x6f0)&&!word(p+0x708)))&&
    owned_reaction_invocation(enemy)&&balcony_leap_sample(m,p);
}

/* Give12 uses 431664 -> 20BBB0. Unless the target is already
 * falling, 20CA90 installs 0701 and retains the interrupted motion. */
static int balcony_lethal_attack(const gh_enemy_entry *entry,const gh_actor_motion *m,const uint8_t *p)
{
 const unsigned action=word(p+0x2f4);
 if(!gh_enemy_entry_model_is_r103_balcony(m->b.model)||p!=entry->object.view.bytes||
    !registered_reaction_invocation(entry,m,2u)||p[0x17c3]>1||m->flags!=2u*p[0x17c3]||
    !word(p+0x17ac)||word(p+0x17ac)>half(p+0x548)||
    half(p+0x54a)||p[0x622]||word(p+0x6ec))return 0;
 /* The 138 attack retains Give12 while +3AC bit 100 doubles the
  * damage ledger. Sample +41C before the frame advances past contact. */
 const unsigned flags=half(p+0x3ac),power=(flags&0x100u)?24u:12u;
 if(word(p+0x17b4)!=power||word(p+0x17ac)>power)return 0;
 /* Heat can expire with the 5F0 stun still bound. The next ordinary
  * Give12 tests clamped HP at 20BB80 before any counter selection. */
 if(power==12&&(action==0x10f01||action==0x701)&&p[0x17b8]==2&&
    word(p+0x16d0)==0x04200082u&&word(p+0x16d4)==0x08000000u&&
    isfinite(number(p+0x17cc))&&number(p+0x17cc)>0&&m->sequence_time>=0&&
    m->sequence_time<m->motion.frames&&arena_motion_sample_flags(m,p,0x5f0,3,m->flags,0,0))return 1;
 if(power==12&&(action==0x14200||action==0x701)&&balcony_leap_sample(m,p))return 1;
 if(power==12&&(action==0x10101||action==0x701)&&
    front_recoil_pair_flags(m,p,0x2e0,flags,2u*p[0x17c3]))return 1;
 /* A selected1600 may still own the previous2E0 in its SEQ10 window.
  * Zero-HP Give12 reaches20BBB0 before a new attack C1 or counter timer. */
 if(power==12&&action==0x1600u&&flags==0x10u&&
    arena_motion_sample_flags(m,p,0x2e0,2,m->flags,1,flags))return 1;
 if(action==0x14b00||action==0x701){
    if(power==12&&balcony_grab_interrupt(m,p))return 1;
    if(power==24&&balcony_grab_critical(m,p))return 1;
 }
 /* 21A538 has two 150 tracks. Before their frame-17 critical
  * window, 20BB80 can finish either with ordinary Give12. */
 if(power==12&&(action==0x11500u||action==0x701u)&&flags==0x880&&
    m->motion.frames==45&&m->sequence_time>=0&&m->sequence_time<17&&
    (arena_motion_sample_pair(m,p,0x150,0x154,10,m->flags,5,flags)||
     arena_motion_sample_pair(m,p,0x150,0x158,10,m->flags,5,flags)))return 1;
 if(power==24&&(action==0x11500u||action==0x701u)&&m->motion.frames==176&&
    m->sequence_time>=63&&m->sequence_time<=105&&
    arena_motion_sample_flags(m,p,0x6b8,10,m->flags,6,flags))return 1;
 return (action==0x11600||action==0x701)&&m->motion.frames==96&&
    (power==12?(m->sequence_time>=0&&m->sequence_time<13&&flags==0x8c0):
        (m->sequence_time>=13&&m->sequence_time<=60&&
         (flags==0x9c0||flags==0x9c1||flags==0x9c2||flags==0x1c0)))&&
    (arena_motion_sample_pair(m,p,0x138,0x13c,10,m->flags,8,flags)||
     arena_motion_sample_pair(m,p,0x138,0x140,10,m->flags,8,flags));
}

/* 20A5DC stores Give12 even when active Heat doubles the HP loss.
 * The front recoil can remain bound while 20BBB0 selects 701. */
static int balcony_heat_recoil_finish(const gh_enemy_actor *enemy,const uint8_t *p)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 const unsigned hp=half(p+0x54a),before=word(p+0x17ac),action=word(p+0x2f4);
 if(!enemy->entry.b.init||!enemy->entry.b.init->heat[0x10]||
    !gh_enemy_entry_model_is_r103_balcony(m->b.model)||!owned_reaction_invocation(enemy)||
    p[0x622]||word(p+0x6ec)||p[0x17b8]!=2||p[0x17c3]>1||m->flags!=2u*p[0x17c3]||
    word(p+0x16d0)!=0x04200002u||word(p+0x16d4)!=0x08000000u||
    !before||before>half(p+0x548)||word(p+0x17b4)!=12||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames)||
    !front_recoil_pair_flags(m,p,0x2e0,half(p+0x3ac),m->flags))return 0;
 if(hp)return hp<=24&&action==0x10101u&&
     (before==hp+24u||(before==hp&&half(p+0x17ca)==10));
 /* Move decrements both timers before dispatching 24C0F0. */
 return before<=24&&(((action==0x10101u||action==0x701)&&half(p+0x17ca)==10)||
     (action==0x701&&half(p+0x17ca)==9&&p[0x17b0]==14));
}

int gh_enemy_r105_kick_fall(const gh_enemy_actor *enemy)
{
 if(!enemy||!enemy->entry.object.view.bytes||enemy->entry.object.view.size<0x17d0)return 0;
 const uint8_t *p=enemy->entry.object.view.bytes;
 if(!half(p+0x54a)&&word(p+0x2f4)==0x701){
    if(balcony_lethal_attack(&enemy->entry,&enemy->motion.motion,p)||balcony_heat_recoil_finish(enemy,p))return 1;
    if(!word(p+0x17ac)&&word(p+0x17b4)==12&&p[0x17b8]==2&&!p[0x622]&&
       !word(p+0x6ec)&&!word(p+0x708)&&!word(p+0x6f0)&&
       street_card_owner(&enemy->entry.initialize.model.model)&&exchange_landed_sample(enemy,p))return 1;
    /* 20B798 may restart 0701 on the first lethal Take of a get-up. */
    if(word(p+0x17b4)==12&&word(p+0x17ac)&&word(p+0x17ac)<=12&&
       word(p+0x17ac)<=half(p+0x548)&&p[0x17c3]<=1&&
       enemy->motion.motion.flags==2u*p[0x17c3]&&
       gh_enemy_entry_model_is_r103_balcony(&enemy->entry.initialize.model.model)&&
       gh_enemy_entry_has_exchange_item(&enemy->entry)&&
       exchanged_grounded_rise(enemy,p,0x701))return 1;
 }
 if(!half(p+0x54a))
    return word(p+0x2f4)==0x701&&gh_enemy_entry_has_exchange_item(&enemy->entry)&&word(p+0x564)==0x227&&
       !p[0x622]&&!word(p+0x6ec)&&word(p+0x17b4)==12&&
       word(p+0x17ac)<=12&&word(p+0x17ac)<=half(p+0x548)&&
       (gh_enemy_entry_model_is_r105_em27(&enemy->entry.initialize.model.model)||
        (!word(p+0x17ac)&&(gh_enemy_entry_model_is_r103_balcony(&enemy->entry.initialize.model.model)||
          gh_enemy_em27_unarmed_exchange(enemy))))&&
       owned_reaction_invocation(enemy)&&(word(p+0x17ac)?
        (md0_grab_windup(&enemy->motion.motion,p)||md0_attack_tail_144(&enemy->motion.motion,p)||
         (p[0x17c3]<=1&&front_recoil_pair_flags(&enemy->motion.motion,p,0x2e0,half(p+0x3ac),2u*p[0x17c3]))):
        exchange_landed_sample(enemy,p));
 return gh_enemy_entry_has_exchange_item(&enemy->entry)&&word(p+0x564)==0x227&&
    word(p+0x17b4)==12&&word(p+0x17ac)==half(p+0x54a)+12u&&
    word(p+0x17ac)<=half(p+0x548)&&((word(p+0x2f4)==0x701&&unarmed_em27_leap_loss(enemy,p))||
        r105_short_kick_sample(enemy,p,1)||exchanged_grounded_rise(enemy,p,0x701)||
        r105_stunned_ground(enemy,p,1));
}

/* Both 23AFD8 variants issue the same 39C guard. Only 20B140 may
 * suspend for the 7C cue. 20B1E8 restores HP and selects 6F without
 * a draw when the timer has reached or crossed zero. */
static int armed_em27_guard_kick(const gh_enemy_actor *enemy,const gh_hitarea_object *body,
 const gh_title_player_view *player,unsigned resume_rank)
{
 const uint8_t *p=enemy->entry.object.view.bytes;
 const uint32_t state=word(p+0x2f4);
 return (resume_rank?state==0x01006900u:(state&~0x01000000u)==0x16900u)&&
    /* 20B184 can clear a positive timer before the suspended 7C cue. */
    (number(p+0x173c)>0||(resume_rank==3&&!word(p+0x173c)))&&word(p+0x564)==0x227&&p[0x17c3]<=1&&
    enemy->motion.motion.flags==2u*p[0x17c3]&&registered_room363_guard(enemy)&&
    r105_counter_clip(enemy,p)&&registered_player_take(enemy,body,player,0x202)&&
    half(body->bytes+0x46)==0x12&&half(body->bytes+0x44)==10&&word(body->bytes+0x4c)==12;
}

static int r105_guard_kick(const gh_enemy_actor *enemy,const gh_hitarea_object *body,
 const gh_title_player_view *player,unsigned resume_rank)
{
 const uint8_t *p=enemy->entry.object.view.bytes;
 const unsigned action=word(p+0x2f4);
 /* A rank-three 20B140 draw may zero 173C before the 7C cue. */
 return (resume_rank?(action==0x01006900u&&(number(p+0x173c)>0||
    (resume_rank==3&&!word(p+0x173c)&&gh_enemy_em27_unarmed_exchange(enemy)))):
    ((action&~0x01000000u)==0x16900u))&&
    !enemy->entry.b.init->heat[0x10]&&registered_player_ledger(enemy,body,player)&&
    gh_enemy_em27_triangle_take(enemy,p)&&r105_counter_clip(enemy,p);
}

/* A positive 173C sends Give07 through 20B140 and the same selector-2
 * guard as Give12. The resumed 7C cue sees restored HP and the original
 * power, while the incoming call still has the previous Take ledger. */
static int r105_guard_square(const gh_enemy_actor *enemy,const gh_hitarea_object *body,
 const gh_title_player_view *player,int resumed)
{
 const uint8_t *p=enemy->entry.object.view.bytes;
 /* 20B05C reads bit 2000 before 274238 writes the new variant.
  * Only a resumed 7C cue requires variant 1. */
 const uint32_t action=word(p+0x2f4);
 return (resumed?action==0x01006900u:(action&~0x01000000u)==0x16900u)&&number(p+0x173c)>0&&
    !enemy->entry.b.init->heat[0x10]&&r105_counter_clip(enemy,p)&&
    registered_player_ledger(enemy,body,player)&&!word(player->bytes+0x5fc)&&
    square_combo_packet(body);
}

/* 20AF18 tests bit 2000 before the attack probes. Give07 goes to
 * 20B05C via 430E30. Bind the actual 23B074 counter SEQ and keep
 * the positive-timer 20B140 probe separate from 20B1E8. */
static int r105_expired_counter_take(const gh_enemy_actor *enemy,const uint8_t *p,
 const gh_hitarea_object *body,const gh_title_player_view *player,int deflected)
{
 /* 20B1E8 restores saved HP and replaces the state, but both post
  * calls still observe the counter motion and the same published Take. */
 return word(p+0x2f4)==(deflected?0x6f00u:0x01016900u)&&r105_counter_clip(enemy,p)&&
    number(p+0x173c)<=0&&registered_player_ledger(enemy,body,player)&&
    !word(player->bytes+0x5fc)&&square_combo_packet(body)&&half(p+0x54a)>word(body->bytes+0x4c)&&
    (!deflected||(word(p+0x17ac)==half(p+0x54a)&&word(p+0x17b4)==word(body->bytes+0x4c)));
}

/* 21A5DC carries 276468 through 21AC98 to the 21F658 call. Both sides
 * use the same SEQ and intervals. Match bit 1 to the published mirror. */
static int md0_attack_sample(const gh_actor_motion *m,const uint8_t *p,
 unsigned action,int post,unsigned flags)
{
 if(post||action==0x11500){
    unsigned variant;
    const gh_em27_short_attack *r=gh_em27_short_pair(m->b.resource,m->b.resource_bytes,
        m->motion.offset,m->sequence_offset,&variant);
    if(r&&(!variant||gh_enemy_entry_model_is_r103_balcony(m->b.model)||
       (street_exchange_owner(m->b.model)&&!word(p+0x6ec)&&p[0x17c3]<=1&&m->flags==2u*p[0x17c3]))&&
       m->motion.frames==r->frames&&arena_motion_sample_pair(m,p,r->row,
       r->row+4u+4u*variant,10,m->flags,r->intervals,flags))return 1;
    if(arena_motion_sample_flags(m,p,0x6b8,10,m->flags,6,flags))return 1;
 }
 if(post||action==0x11600){
    if(arena_motion_sample_flags(m,p,0x138,10,m->flags,8,flags))return 1;
    if((gh_enemy_entry_model_is_r103_balcony(m->b.model)||gh_enemy_entry_model_is_r101_wave4(m->b.model))&&
       arena_motion_sample_pair(m,p,0x138,0x140,10,m->flags,8,flags))return 1;
 }
 return (post||action==0x14200)&&arena_motion_sample_flags(m,p,0x1b8,5,0,6,flags);
}

/* 227 selects 213198/213794/213F68/21487C before the held overrides.
  * The unarmed C1 uses +4 (including C4, not C8). Sidestep variant 2
  * retains either side chosen at entry, even after the action is reset. */
static int em27_stride_sample(const gh_actor_motion *m,const uint8_t *p,unsigned action,int post)
{
    static const struct {unsigned action,row;} strides[]={
        {0x10500,0xb0},{0x10600,0xc0},{0x10700,0xb8},{0x01010700,0xb8},
        {0x10900,0xcc},{0x01010900,0xd4}};
    for(unsigned i=0;i<sizeof(strides)/sizeof(*strides);i++){
        const unsigned row=strides[i].row;
        if((post||action==strides[i].action||(action==0x02010900u&&(row==0xcc||row==0xd4)))&&
           arena_motion_sample(m,p,row,10,0,0))return 1;
    }
    return 0;
}

static int em27_unarmed_6b_sample(const gh_enemy_actor *enemy,const uint8_t *p,unsigned action,int check_status)
{
    const gh_actor_motion *m=&enemy->motion.motion;
    if((action!=0x16b00u&&action!=1)||!registered_reaction_call(&enemy->entry,m,2,0)||
       !(m->sequence_time>=0&&m->sequence_time<m->motion.frames)||
       (check_status&&(word(p+0x16d0)!=0x04008400u||word(p+0x16d4)!=0x08000000u)))return 0;
    for(unsigned i=0;i<DEFAULT_6C_COUNT-1;i++)
       if(arena_motion_sample_flags(m,p,default_6b_row(i),10,m->flags,0,0))return 1;
    return 0;
}

/* 2193B0 uses C0/C8 on the way to the pickup. 214298 can still be
 * turning after the attachment. Authenticate the weapon at contact. */
static int r102_exchange_approach(const gh_enemy_actor *enemy,const uint8_t *p,
    const gh_hitarea_object *body,const gh_title_player_view *player)
{
    const gh_actor_motion *m=&enemy->motion.motion;
    if(!enemy->entry.b.work||enemy->entry.b.work->room!=0x102||half(p+0x640)!=4||
       !gh_enemy_entry_model_is_placed_em27(m->b.model)||!gh_enemy_entry_has_exchange_item(&enemy->entry)||
       p[0x17c3]>1||m->flags!=2u*p[0x17c3]||
       !registered_player_take(enemy,body,player,0x202)||half(p+0x3ac)||
       !(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
    const int kick=half(body->bytes+0x46)==0x12&&half(body->bytes+0x44)==10&&word(body->bytes+0x4c)==12;
    if(!kick&&!square_combo_packet(body))return 0;
    const unsigned action=word(p+0x2f4);
    if(action==0x16b00&&!word(p+0x16c4))
        return registered_em27_contact_owner(enemy,p)&&!enemy->timers.room_weapon_factory&&
            !enemy->timers.room_weapon_handle&&!enemy->timers.room_weapon_stage&&!enemy->timers.room_weapon_drop_stage&&
            em27_unarmed_6b_sample(enemy,p,action,1);
    if(!gh_registered_exchanged_pickup_owner(&enemy->entry,m))return 0;
    if(action==0x1010800&&word(p+0x16d0)==0x04200002u&&word(p+0x16d4)==0x08000001u){
        const gh_om_object *weapon=gh_enemy_timers_room_weapon(&enemy->timers);
        return (weapon?weapon==gh_registered_em27_room363(m->b.model,NULL):
            gh_enemy_em27_unarmed_exchange(enemy)&&registered_em27_contact_owner(enemy,p))&&
            owned_reaction_invocation_flags(enemy,2)&&
            (arena_motion_sample_flags(m,p,0xdc,5,m->flags,0,0)||
             arena_motion_sample_flags(m,p,0xe4,5,m->flags,0,0));
    }
    if(!gh_enemy_em27_unarmed_exchange(enemy)||!registered_em27_contact_owner(enemy,p))return 0;
    return action==0x11300&&word(p+0x16d0)==0x04200402u&&word(p+0x16d4)==0x08000000u&&
        owned_reaction_invocation_flags(enemy,2)&&arena_motion_sample_pair(m,p,0xc0,0xc8,10,m->flags,0,0);
}

/* The published Give can arrive on either side of a SEQ boundary.
 * Keep checking the retained attack after damage replaces the action.
 * 20A4CC and the active Give windows have their own continuations. */
static int r105_interrupted_sample(const gh_enemy_actor *enemy,int check_status)
{
 if(!enemy||!enemy->entry.object.view.bytes||enemy->entry.object.view.size<0x17d0||
    !gh_enemy_entry_model_is_r105_em27(&enemy->entry.initialize.model.model))return 0;
 const uint8_t *p=enemy->entry.object.view.bytes;
 const gh_actor_motion *m=&enemy->motion.motion;
 const unsigned flags=half(p+0x3ac),action=word(p+0x2f4);
 /* 23C340: EM27 binds one of five unarmed 6B rows with release=0.
  * The 6C selection below shares those rows but releases its old SEQ.
  * A Give07 may replace 6B with action 1 before stun, impact and Move. */
 if(!m->original_call.release_previous){
    return em27_unarmed_6b_sample(enemy,p,action,check_status);
 }
 if(!owned_reaction_invocation_flags(enemy,2))return 0;
 if(m->sequence_time<0||!(m->sequence_time<m->motion.frames))return 0;
 /* 6B8/6C0: 260B30 can publish Give over 68..96. Its 16D0
  * bit 100000 lasts until 2090C4, past 20A4CC's SEQ100 test. */
 if(flags==0xdc2&&(action==0x11500||action==0x101)&&m->motion.frames==176&&
    m->sequence_time>=68&&m->sequence_time<=96&&
    arena_motion_sample_flags(m,p,0x6b8,10,m->flags,6,flags))
    return !check_status||((card_behavior(p,0x04300002u)||card_behavior(p,0x04200002u))&&
       word(p+0x16d4)==0x08000400u);
 if(flags&~0x9d0u)return 0;
 /* 20A4CC doubles Give07 on SEQ100. 20BD7C..20BE0C commits
  * the stronger 0101 reaction while the original sample is still live. */
 if(flags&0x100u){
    const int grab=(action==0x14b00||action==0x101)&&enemy->entry.b.init&&
        enemy->entry.b.init->heat[0x10]&&flags==0x900&&arena_motion_sample_flags(m,p,0x50c,10,m->flags,4,flags);
    if(!grab&&((action!=0x11500&&action!=0x11600&&action!=0x101)||m->blend_frames!=10||
       !md0_attack_sample(m,p,action,action==0x101,flags)))return 0;
    if(!check_status)return 1;
    /* 268788's pressure timer can span a new 15/16 and the front
     * reaction. SEQ100 still comes from the interrupted attack. */
    if(!card_behavior(p,0x04200002u))return 0;
    if(word(p+0x16d4)==0x08000400u)return 1;
    /* 21FD50 latches the first Give at +5FC and clears 16D4:400.
     * A later SEQ100 interval still doubles the incoming punch. */
    if(action==0x11500||word(p+0x16d4)!=0x08000000u||word(p+0x5fc)!=1||
       flags!=0x9c0||!arena_motion_sample_flags(m,p,0x138,10,m->flags,8,flags))return 0;
    const uint8_t *seq=m->b.resource+m->sequence_offset;
    const uint8_t *interval=seq+half(seq+0x10);
    for(unsigned i=0;i<8;i++,interval+=8)
       if((word(interval+4)&3u)&&half(interval+2)<=m->sequence_time)return 1;
    return 0;
 }
 /* 259A88 has bound a flip with a three-frame blend. Give07 can
  * reach the clear gap between SEQ208 and the final SEQ10 track.
  * 20A178 replaces the action before Move consumes the same sample. */
 if(m->blend_frames==3&&!flags&&(action==0x11401u||action==1))
    return (!check_status||(card_behavior(p,0x04200002u)&&word(p+0x16d4)==0x08000000u))&&
       (arena_motion_sample_flags(m,p,0x618,3,m->flags,2,0)||
        arena_motion_sample_flags(m,p,0x620,3,m->flags,2,0));
 /* A new Give07 can interrupt 24DC38's two-frame front reaction.
  * Before 20A178 replaces the ledger, prove the preceding strong hit.
  * Afterward the new Take owns the ledger and 2E0/2E8 is still bound. */
 if(m->blend_frames==2&&(action==0x10101u||action==0x10001u||action==1)){
    const unsigned prior=word(p+0x17b4),hp=half(p+0x54a);
    const int heat=enemy->entry.b.init&&enemy->entry.b.init->heat[0x10]&&!p[0x622];
    const unsigned saved=word(p+0x17ac);
    const int strong=prior==6||prior==8||prior==12||(heat&&prior==5);
    const int weak=prior==3||prior==4||prior==6;
    const int short_clip=heat&&!flags&&!m->flags&&
        (arena_motion_sample(m,p,0x2d0,2,0,0)||arena_motion_sample(m,p,0x2d8,2,0,0));
    if(action!=1&&action!=(short_clip?0x10001u:0x10101u))return 0;
    return (action==1||((short_clip?weak:strong)&&hp&&
           saved<=half(p+0x548)&&(prior==5?saved==hp+5:
            gh_enemy_front_combo_debit(&enemy->entry,saved,hp,prior,1))))&&
       (!check_status||(card_behavior(p,0x04200002u)&&(word(p+0x16d4)&~1u)==0x08000000u))&&
       gh_enemy_entry_has_exchange_item(&enemy->entry)&&p[0x17c3]<=1&&
       m->flags==(p[0x17c3]?2u:0u)&&(short_clip||front_recoil_pair_flags(m,p,0x2e0,flags,m->flags));
 }
 /* 2146C4 binds the two ordinary turns with a five-frame blend.
  * 4359DC and 435BDC choose by signed angle and the mirror flag. */
 if(m->blend_frames==5)
    return (action==0x01010800u||action==1)&&
       (!check_status||(word(p+0x16d0)==0x04200002u&&word(p+0x16d4)==0x08000001u))&&
       (arena_motion_sample_flags(m,p,0xdc,5,m->flags,0,0)||
        arena_motion_sample_flags(m,p,0xe4,5,m->flags,0,0));
 if(m->blend_frames!=10)return 0;
 /* 211F1C idle, 2120E8 turning and 23D134 recovery all have empty
  * flag tracks. Preserve the issued pair after 20A178 sets action 1. */
 /* 2705D8 selects 15 or 16 after idle or turn. The next Take
  * can precede the first attack C1 on either 98/9C or B0/B4. */
 const int selected=action==0x1500||action==0x1600;
 const int resting=((action==0x10000||selected||action==1)&&arena_motion_sample(m,p,0x98,10,0,0))||
    ((action==0x30000||selected||action==1)&&arena_motion_sample(m,p,0xb0,10,0,0))||
    /* 23AFD8 can retire phase 3 before the next AI dispatch. */
    ((action==0||action==1)&&p[0x436]&&m->motion.frames==16&&m->sequence_time==15&&
     arena_motion_sample_flags(m,p,0x3a4,10,m->flags,0,0))||
    ((action==0x16c00||action==1)&&default_6c_sample(m,p))||
    em27_stride_sample(m,p,action,action==1);
 /* 234DE0's 50C clears the attack bit after the catch expires.
  * The clear interval through 43 and SEQ10 at 44..60 both retain
  * the grab pair. Never treat the wind-up as the release. */
 if((action==0x14b00||action==1)&&m->sequence_time>=28&&balcony_grab_interrupt(m,p)&&
    (!check_status||(card_behavior(p,0x04200002u)&&word(p+0x16d4)==0x08000000u)))return 1;
 /* 21FD50 latches +5FC on the first active Give and clears 400.
  * The trailing clear interval still belongs to the issued attack. */
 if(!resting&&(action==0x11600||action==1)&&!flags&&word(p+0x5fc)==1&&
    (!check_status||(word(p+0x16d0)==0x04200002u&&word(p+0x16d4)==0x08000000u))&&
    arena_motion_sample_flags(m,p,0x138,10,m->flags,8,0))return 1;
 /* 26F428..26F454 caches the last target ray in bit 21. It can
  * change between the rest/turn C1 and a published player contact.
  * 20A178 still checks the rest of the reaction and guard flags. */
 const unsigned behavior=word(p+0x16d0);
 /* The 268788 pressure effect can outlive multiple attacks. Bit 800
  * is valid only while the actor's original 16EC counter is active. */
 if(check_status&&((resting?(behavior&~0x200000u)!=0x04000402u:!card_behavior(p,0x04200002u))||
    word(p+0x16d4)!=(resting?0x08000000u:0x08000400u)))return 0;
 if(resting)return 1;
 /* 235338 binds 50C/510 at rank one. Before sample 20 the grab has
  * neither the 100 gate at 20D45C nor a live catch. Sample 10 adds
  * 800 to the track. The outgoing +430 can already point at frame 20. */
 if((action==0x14b00||action==1)&&md0_grab_windup(m,p))return 1;
 if(action!=1&&action!=0x11500&&action!=0x11600)return 0;
 return md0_attack_sample(m,p,action,action==1,flags);
}

/* By the time Move consumes the hit, the attack bit has been cleared. */
int gh_enemy_r105_combo_sample(const gh_enemy_actor *enemy)
{
 return r105_interrupted_sample(enemy,0);
}

/* A second contact can land on 24DC38 before the turn bit clears.
 * The issued two-frame blend and current mirrored sample still own it. */
static int r105_second_recoil_kick(const gh_enemy_actor *enemy,const uint8_t *p,unsigned phase)
{
 const unsigned hp=half(p+0x54a);
 return word(p+0x2f4)==0x10101&&owned_reaction_invocation(enemy)&&p[0x17c3]<=1&&
    front_recoil_pair_flags(&enemy->motion.motion,p,0x2e0,half(p+0x3ac),2u*p[0x17c3])&&
    (word(p+0x16d4)&~1u)==0x08000000u&&isfinite(number(p+0x17cc))&&
    card_behavior(p,number(p+0x17cc)>0?0x04200082u:0x04200002u)&&
    number(p+0x1734)<=0&&number(p+0x1740)<=0&&
    (phase<3?hp>0&&hp<=half(p+0x548):word(p+0x17b4)==12u&&word(p+0x17ac)>0&&
     word(p+0x17ac)<=half(p+0x548)&&hp==(word(p+0x17ac)>12u?word(p+0x17ac)-12u:0));
}

enum r105_square_stage { R105_INCOMING, R105_DAMAGE, R105_MOVE };
static int r105_combo_square(const gh_enemy_actor *enemy,const uint8_t *p,
 const gh_hitarea_object *body,const gh_title_player_view *player,enum r105_square_stage stage)
{
 const gh_enemy_entry *e=&enemy->entry;
 const int heat=e->b.init&&e->b.init->heat[0x10]==1;
 if(!e->b.work||e->b.work->room!=0x105||!registered_player_take_mode(enemy,body,player,0x202,heat)||
    (heat&&(!(word(player->bytes+0x15f4)&0x10u)||p[0x622]||!registered_em27_contact_owner(enemy,p)))||
    !square_combo_packet(body)||!gh_enemy_entry_has_exchange_item(e)||word(p+0x6ec)||
    !(number(p+0x1734)<=0)||!(number(p+0x1740)<=0)||!isfinite(number(p+0x17cc))||
    p[0x17b9]!=2||p[0x17ba]!=2||p[0x17bb]!=1||p[0x17bc]!=2||p[0x17bd]!=2)return 0;
 const int stunned=number(p+0x17cc)>0;
 const int amplified=(half(p+0x3ac)&0x100u)!=0;
 const unsigned power=word(body->bytes+0x4c)*(1u+amplified),hp=half(p+0x54a);
 const unsigned loss=power*(1u+heat);
 /* 20BB80 reaches 20BB9C on a grounded Give07 before the two
  * counter rolls. +2F4 becomes 2, but the interrupted attack and
  * its SEQ flags survive through the manager's stun and impact. */
 const unsigned action=word(p+0x2f4),flags=half(p+0x3ac);
 if(!stunned&&(stage==R105_INCOMING?hp<=loss:!hp)){
    const gh_actor_motion *m=&enemy->motion.motion;
    const int post=stage==R105_DAMAGE;
    if(heat||amplified||(flags&0x2cu)||p[0x622]||
       !gh_enemy_entry_model_is_r105_em27(&e->initialize.model.model)||
       !card_behavior(p,0x04200002u)||word(p+0x16d4)!=0x08000400u||
       !owned_reaction_invocation_flags(enemy,2)||
       !(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
    if(post){
       if(action!=2||hp||!word(p+0x17ac)||word(p+0x17ac)>power||word(p+0x17b4)!=power)return 0;
    }else if(stage!=R105_INCOMING||!hp||(action!=0x11500&&action!=0x11600))return 0;
    return md0_attack_sample(m,p,action,post,flags)&&m->blend_frames==10;
 }
 if(stage==R105_DAMAGE&&stunned&&word(p+0x2f4)==2){
    if(hp||!word(p+0x17ac)||word(p+0x17ac)>power||word(p+0x17b4)!=power)return 0;
 }else if(stage!=R105_INCOMING){
    if(word(p+0x2f4)!=((stunned||amplified)?0x101u:1u)||!hp||word(p+0x17b4)!=power||
       !gh_enemy_front_combo_debit(e,word(p+0x17ac),hp,power,0))return 0;
 }else if(word(p+0x2f4)==1||word(p+0x2f4)==0x101||!hp)return 0;
 /* 20BD7C selects the strong reaction for stun, but only SEQ100
  * doubles power. The previous 2580B8 clip survives until Move. */
 if(stunned){
    const gh_actor_motion *m=&enemy->motion.motion;
    return !heat&&!p[0x622]&&word(p+0x564)==0x227&&gh_enemy_entry_model_is_r105_em27(&e->initialize.model.model)&&
       (stage!=R105_INCOMING||word(p+0x2f4)==0x10f01u)&&
       word(p+0x16d0)==0x04200082u&&word(p+0x16d4)==0x08000000u&&
       owned_reaction_invocation_flags(enemy,2)&&m->sequence_time>=0&&m->sequence_time<m->motion.frames&&
       arena_motion_sample_flags(m,p,0x5f0,3,m->flags,0,0);
 }
 return r105_interrupted_sample(enemy,stage!=R105_MOVE);
}

/* 208BE0 clears the attack bit before 24C0F0. The published Give07,
 * the doubled loss and the original SEQ100 interval must still agree. */
int gh_enemy_r105_strong_square_post(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 if(!enemy||!enemy->entry.object.view.bytes||enemy->entry.object.view.size<0x17d0)return 0;
 const uint8_t *p=enemy->entry.object.view.bytes;
 return word(p+0x2f4)==0x101&&card_behavior(p,number(p+0x17cc)>0?0x04200082u:0x04200002u)&&
    word(p+0x16d4)==0x08000000u&&r105_combo_square(enemy,p,&enemy->hitareas.units[0],player,R105_MOVE);
}

/* 21FD50 uses 138/13C below rank five. The 114120 contact replaces
 * 1600 but retains the C1 sample until 24DA80. 430A28 -> 20A578 and
 * 430B18 -> 20A5C0 keep power five even on the last SEQ100 sample. */
static int em27_activation_clip(const gh_actor_model *model)
{
 if(!model||!model->enemy_entry||!model->motion_owner||model->root.size<0x17c4||
    !model->root.bytes)return 0;
 const gh_enemy_entry *e=model->enemy_entry;
 const gh_actor_motion *m=model->motion_owner;
 const uint8_t *p=model->root.bytes;
 const int balcony=gh_enemy_entry_model_is_r103_balcony(model);
 /* 20C8D8 changes the action before 271CF8 consumes the same attack
  * sample. Until then require the pair belonging to the actual attack. */
 const int post=word(p+0x2f4)==0x101u;
 const int side=gh_enemy_entry_model_is_r101_wave4(model)&&gh_enemy_entry_has_exchange_item(e);
 if(!balcony&&!side&&(!gh_effect_registered_r101_em27_short_owner(model,&e->object.view)||
    word(p+0x560)!=0x3e3))return 0;
 return p==e->object.view.bytes&&e->b.init&&e->b.init->heat[0x10]==1&&
    !p[0x622]&&!word(p+0x6ec)&&p[0x17b8]==2&&
    p[0x17b9]==2&&p[0x17ba]==2&&p[0x17bb]==1&&p[0x17bc]==2&&p[0x17bd]==2&&
    word(p+0x16d0)==(side?0x24200002u:0x04200002u)&&(word(p+0x16d4)&~0x400u)==0x08000000u&&
    half(p+0x54a)&&half(p+0x54a)<=half(p+0x548)&&registered_reaction_invocation(e,m,2u)&&
    m->sequence_time>=0&&m->sequence_time<m->motion.frames&&
    (((post||word(p+0x2f4)==0x11600u)&&md0_attack_sample(m,p,0x11600u,0,half(p+0x3ac)))||
     ((balcony||side)&&(post||word(p+0x2f4)==0x11500u)&&md0_attack_sample(m,p,0x11500u,0,half(p+0x3ac)))||
     (side&&(post||word(p+0x2f4)==0x14200u)&&md0_attack_sample(m,p,0x14200u,0,half(p+0x3ac)))||
     (balcony&&(post||word(p+0x2f4)==0x14b00u)&&m->flags==2u*p[0x17c3]&&
        m->sequence_time<10&&balcony_grab_interrupt(m,p)));
}

static int em27_activation_post(const gh_actor_model *model)
{
 if(!em27_activation_clip(model))return 0;
 const uint8_t *p=model->root.bytes;
 return word(p+0x2f4)==0x101u&&word(p+0x17b4)==5&&word(p+0x17ac)==half(p+0x54a)+5u&&
    word(p+0x17ac)<=half(p+0x548);
}

/* Both exchanged MD0 profiles reach 20BF04 and the same fall table.
 * Keep each placement tied to its own item and registered resource. */
int gh_enemy_em27_knockdown_owner(const gh_actor_model *model)
{
 if(!model||!model->enemy_entry||model->root.size<=0x17c3||!model->root.bytes||
    model->root.bytes!=model->enemy_entry->object.view.bytes)return 0;
 const uint8_t *p=model->root.bytes;
 if(word(p+0x564)!=0x227||p[0x17b8]!=2)return 0;
 return gh_enemy_entry_model_is_r103_balcony(model)||
    street_exchange_owner(model)||
    (gh_enemy_entry_has_exchange_item(model->enemy_entry)&&gh_enemy_entry_model_is_r105_em27(model));
}

/* 271D5C is issued after the Take replaced the action. Check the actual
 * interrupted swing and committed HP loss before admitting direct CORE01.
 * Later sound updates hold the same resource, not the old actor state. */
/* The same outgoing grab sequence can still own bit 100 when the hit
 * sound is queued and again when Move enters the knockdown. */
/* The side fight's cEm202 entries keep pursuit and the randomized
 * 200 bit across 20BFFC. Qualify the EMS request and issued side before
 * accepting that behavior for both 271D5C and 253DE8. */
static int side_pursuit_sample_owner(const gh_actor_motion *m,const uint8_t *p)
{
 const gh_actor_model *model=m->b.model;
 if(!model||!model->enemy_entry||model->root.size<=0x17c3||model->root.bytes!=p||
    !model->work||model->work->room!=0x101||model->motion_owner!=m)return 0;
 const gh_enemy_request *request=&model->enemy_entry->request;
 return (word(p+0x16d0)&~0x200u)==0x24200002u&&
    gh_enemy202_is_room_supported_profile(request,0x101)&&
    request->appearance==6&&p[0x1650]==6&&request->entry_number==half(p+0x640)&&
    p[0x17c3]<=1&&m->flags==2u*p[0x17c3];
}

static int md0_amplified_sample(const gh_actor_motion *m,const uint8_t *p)
{
 /* 21A538 also issues the high-rank 18C/194 attack. Authenticate
  * its SEQ100 sample when 271D5C queues CORE01, then on knockdown. */
 return md0_attack_sample(m,p,0,1,half(p+0x3ac))||
    (side_pursuit_sample_owner(m,p)&&gh_actor_motion_registered_md0_wave_counter(&m->b)&&
     (arena_motion_sample_pair(m,p,0x144,0x14c,10,m->flags,5,half(p+0x3ac))||
      balcony_grab_critical(m,p)))||
    (m->b.work&&m->b.work->room==0x101&&gh_actor_motion_registered_md0_wave_counter(&m->b)&&
     p[0x17c3]<=1&&arena_motion_sample_pair(m,p,0x18c,0x194,10,2u*p[0x17c3],4,half(p+0x3ac)))||
    arena_motion_sample(m,p,0x50c,10,4,0x900);
}

/* 21A538 can bind either SEQ. Impact and the subsequent CORE01
 * both read the completed +41C sample, never the next cursor. */
static int side_md0_short_sample(const gh_actor_motion *m,const uint8_t *p)
{
 if(!side_pursuit_sample_owner(m,p)||!gh_actor_motion_registered_md0_wave_counter(&m->b))return 0;
 unsigned variant=0;
 const gh_em27_short_attack *pair=gh_em27_short_pair(m->b.resource,m->b.resource_bytes,
    m->motion.offset,m->sequence_offset,&variant);
 return pair&&m->motion.frames==pair->frames&&
    arena_motion_sample_pair(m,p,pair->row,pair->row+4+4*variant,10,m->flags,pair->intervals,half(p+0x3ac));
}

static int em00_heat_critical_swing(const gh_actor_motion *m,const uint8_t *p)
{
 const unsigned flags=half(p+0x3ac);
 return m->b.work&&m->b.work->room==0x105&&!p[0x622]&&!m->flags&&
    (flags==0x940u||flags==0x900u)&&md0_attack_sample(m,p,0x11500u,0,flags);
}

/* CORE01 and the following 253DE8 share the debit made at 28FCD8.
 * The original +17B4 still holds the SEQ-amplified 24. */
static int em00_critical_loss(const gh_enemy_entry *e,const gh_actor_motion *m,const uint8_t *p)
{
 const uint32_t prior=word(p+0x17ac),hp=half(p+0x54a);
 if(!prior||prior>half(p+0x548)||word(p+0x17b4)!=24)return 0;
 if(e->b.work&&e->b.work->room==0x105&&e->b.init&&e->b.init->heat[0x10])
    return hp&&prior==hp+48u&&em00_heat_critical_swing(m,p);
 if(e->b.init&&e->b.init->heat[0x10]&&side_pursuit_sample_owner(m,p))
    return hp&&prior==hp+48u&&half(p+0x3ac)==0x900&&side_md0_short_sample(m,p);
 return hp==(prior>24?prior-24:0)&&md0_amplified_sample(m,p);
}

int gh_enemy_em00_critical_post(const gh_actor_model *model)
{
 if(!model||!model->work||!model->motion_owner||
    !gh_enemy_entry_model_has_registered_resource(model)||!gh_enemy_entry_model_is_default_counter(model))return 0;
 const gh_enemy_entry *e=model->enemy_entry;
 /* 271D5C queues CORE01 while the interrupted MD0 attack is still
  * bound. Require the same C1 and doubled Take on the return street. */
 if(model->work->room!=0x105&&model->work->room!=0x102&&model->work->room!=0x101)return 0;
 const uint8_t *p=model->root.bytes;
 const gh_actor_motion *m=model->motion_owner;
 if(!p||p!=e->object.view.bytes||model->root.size<0x17cc)return 0;
 /* 271CF8 tests the interrupted sequence bit even when 20A4CC
  * clamps HP to zero. The recorded power stays doubled in both cases. */
 return e->request.dependency_kind==0x200&&!e->request.dependency_flags&&!e->initialize.model.occurrence&&
    word(p+0x564)==0x200&&half(p+0x640)==e->request.entry_number&&!word(p+0x6ec)&&
    word(p+0x2f4)==0x701&&
    p[0x17b0]==15&&half(p+0x17ca)==10&&(half(p+0x3ac)&0x100u)&&
    registered_reaction_invocation(e,m,2u)&&m->sequence_time>=0&&m->sequence_time<m->motion.frames&&
    em00_critical_loss(e,m,p);
}

/* 21FD50 can bind 138/140 at the highest heat category. Keep 114120's
 * activation check on 138/13C. Give12 also reaches the other pair
 * during Heat, while Give07 is verified before activation. */
static int street_high_attack_sample(const gh_actor_motion *m,const uint8_t *p,unsigned flags)
{
 const gh_actor_model *model=m->b.model;
 return street_exchange_owner(model)&&model->enemy_entry->b.init&&
    arena_motion_sample_pair(m,p,0x138,0x140,10,m->flags,8,flags);
}

/* Solids randomize 16D0 bit 200 before the northern entry first moves.
 * The same bit survives the transition from Take to CORE 01. */
static int em27_mode_behavior(const gh_actor_model *model,const uint8_t *p,unsigned expected)
{
 return card_behavior(p,expected)||(gh_enemy_entry_model_is_r101_wave4(model)&&card_behavior(p,expected|0x20000000u))||
    (model&&model->work&&model->work->room==0x101&&
    gh_enemy_entry_model_is_placed_em27(model)&&card_behavior(p,expected|0x200u));
}

/* 2685D0's ambient bit can remain set after Heat expires. It is
 * independent of the 20A4CC critical interval and 20DA18 counter. */
static int north_unarmed_sample(const gh_actor_motion *m,const uint8_t *p)
{
 const gh_actor_model *model=m->b.model;
 return model&&model->work&&model->work->room==0x101&&gh_enemy_entry_model_is_placed_em27(model)&&
    model->motion_owner==m&&model->root.bytes==p&&gh_enemy_entry_has_exchange_item(model->enemy_entry)&&
    model->enemy_entry->b.init&&!model->enemy_entry->b.init->heat[0x10]&&
    !word(p+0x6ec)&&p[0x17c3]<=1&&m->flags==2u*p[0x17c3];
}

static int north_ambient_grab(const gh_actor_motion *m,const uint8_t *p)
{
 return north_unarmed_sample(m,p)&&em27_mode_behavior(m->b.model,p,0x04200102u)&&
    balcony_grab_critical(m,p);
}

/* 234DE0 retains the same grab during Take. The reaction or
 * 20D398 refund can clear the brace before Move checks it again. */
static int street_grab_sample(const gh_actor_motion *m,const uint8_t *p,int post)
{
 return street_exchange_owner(m->b.model)&&!word(p+0x6ec)&&p[0x17c3]<=1&&m->flags==2u*p[0x17c3]&&
    (word(p+0x16d4)==0x08000400u||(post&&word(p+0x16d4)==0x08000000u))&&
    (north_ambient_grab(m,p)||(em27_mode_behavior(m->b.model,p,0x04200002u)&&
     (balcony_grab_interrupt(m,p)||balcony_grab_critical(m,p))));
}

/* 21FD50 can still own an active Give when 20A4CC doubles the
 * interruption. Preserve the same sample through CORE01 and 253DE8. */
static int street_active_combo(const gh_actor_motion *m,const uint8_t *p)
{
 const unsigned flags=half(p+0x3ac);
 const int side=gh_enemy_entry_model_is_r101_wave4(m->b.model);
 /* Move clears the live Give bit before the knockdown consumes
  * the same SEQ. Keep the committed 48 HP loss across that change. */
 const int after=side&&word(p+0x2f4)==0x701&&word(p+0x17b4)==24&&
    word(p+0x17ac)==half(p+0x54a)+48u&&card_behavior(p,0x24200002u);
 const int expired=side&&word(p+0x2f4)==0x101&&word(p+0x17b4)==5&&
    word(p+0x17ac)==half(p+0x54a)+5u&&card_behavior(p,0x24200002u);
 return (after||expired||card_behavior(p,side?0x24300002u:0x04300002u))&&word(p+0x16d4)==0x08000000u&&
    (flags&0x100u)&&(flags&3u)&&!word(p+0x6ec)&&p[0x17c3]<=1&&m->flags==2u*p[0x17c3]&&
    street_high_attack_sample(m,p,flags);
}

/* The 6B8/6C0 short attack can be interrupted while its own Give
 * is live. 2685D0's ambient flag and the 16D0 spawn bit survive Take. */
static int street_active_short_kick(const gh_actor_motion *m,const uint8_t *p)
{
 const gh_actor_model *model=m->b.model;
 const int side=gh_enemy_entry_model_is_r101_wave4(model);
 const unsigned mode=side?0x24200002u:0x04200102u;
 return model&&model->work&&model->work->room==0x101&&
    (side||(gh_enemy_entry_model_is_placed_em27(model)&&gh_enemy_entry_has_exchange_item(model->enemy_entry)))&&
    model->enemy_entry->b.init&&model->enemy_entry->b.init->heat[0x10]==1&&
    !word(p+0x6ec)&&p[0x17c3]<=1&&m->flags==2u*p[0x17c3]&&
    ((em27_mode_behavior(model,p,mode|0x00100000u)&&word(p+0x16d4)==0x08000400u)||
     (word(p+0x2f4)==0x701&&em27_mode_behavior(model,p,mode)&&!word(p+0x6f0)&&
      word(p+0x16d4)==0x08000000u&&word(p+0x17b4)==24&&word(p+0x17ac)==half(p+0x54a)+48u))&&
    registered_reaction_invocation(model->enemy_entry,m,2u)&&
    arena_motion_sample_flags(m,p,0x6b8,10,m->flags,6,0xdc2);
}

/* 21FD50 and 233738 both leave the issued row bound to the pickup
 * until 253DE8. Only SEQ100 can amplify the original Give12. */
static int room363_amplified_swing(const gh_actor_model *model,int post)
{
 if(!model||!model->root.bytes||model->root.size<0x17ce||!model->motion_owner)return 0;
 const uint8_t *p=model->root.bytes;const unsigned flags=half(p+0x3ac);
 const gh_enemy_entry *e=model->enemy_entry;const gh_actor_motion *m=model->motion_owner;
 const int sweep=m->blend_frames==3;
 if(word(p+0x564)!=0x227||word(p+0x2f4)!=(post?0x701u:sweep?0x14700u:0x51600u)||
    (flags!=0x900&&flags!=0x901)||(word(p+0x16d4)&~0x400u)!=0x08000000u||
    (!sweep&&(word(p+0x16d4)&0x400u)&&flags!=0x900)||
    (word(p+0x16d0)!=0x04200002u&&word(p+0x16d0)!=0x04200802u&&
     !(flags==0x901&&word(p+0x16d0)==0x04300002u))||
    p[0x17c3]>1||!gh_registered_em27_room363(model,NULL)||!gh_om363_issued_motion(model)||
    !e->b.init||e->b.init->heat[0x10]||p!=e->object.view.bytes||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames)||!registered_reaction_invocation(e,m,2))return 0;
 if(post&&(word(p+0x17b4)!=24||!half(p+0x54a)||word(p+0x17ac)>half(p+0x548)||
    word(p+0x17ac)!=half(p+0x54a)+24u))return 0;
 if(sweep)return arena_motion_sample_flags(m,p,0x4a4,3,m->flags,4,flags)||
    arena_motion_sample_flags(m,p,0x474,3,m->flags,3,flags);
 return arena_motion_sample_flags(m,p,0x4cc,2,m->flags,3,flags);
}

static int wave4_attack_expiry(const gh_actor_model *);
int gh_enemy_em27_critical_post(const gh_actor_model *model)
{
 if(wave4_attack_expiry(model)&&(half(model->root.bytes+0x3ac)&0x100u)&&word(model->root.bytes+0x2f4)==0x101)return 1;
 if(room363_amplified_swing(model,1))return 1;
 /* 271D5C requests CORE 01 while the interrupted attack is still
  * bound. Check the retained 21A538/21FD50 before 24DA80 binds recoil. */
 if(gh_enemy_entry_model_is_r103_balcony(model)&&model->motion_owner){
    const gh_enemy_entry *e=model->enemy_entry;
    const uint8_t *a=model->root.bytes;
    const gh_actor_motion *motion=model->motion_owner;
    if(e->b.init&&e->b.init->heat[0x10])return (half(a+0x3ac)&0x100u)&&em27_activation_post(model);
    if(balcony_grab_square_critical(model)||gh_enemy_r103_leap_critical_post(model))return 1;
    /* 271CF8 still submits CORE01 when 20A4CC clamps the last HP. */
    if(word(a+0x2f4)==0x701)
        return e->b.init&&!e->b.init->heat[0x10]&&word(a+0x17b4)==24&&
            a[0x17b0]==15&&half(a+0x17ca)==10&&balcony_lethal_attack(e,motion,a);
    return e->b.init&&!e->b.init->heat[0x10]&&a==e->object.view.bytes&&
        word(a+0x2f4)==0x101&&(int16_t)half(a+0x54a)>0&&word(a+0x17b4)==24&&
        word(a+0x17ac)==half(a+0x54a)+24u&&word(a+0x17ac)<=half(a+0x548)&&
        !word(a+0x6ec)&&(half(a+0x3ac)&0x100u)&&
        registered_reaction_invocation(e,motion,2u)&&
        (md0_attack_sample(motion,a,0x11500,0,half(a+0x3ac))||
         md0_attack_sample(motion,a,0x11600,0,half(a+0x3ac))||balcony_grab_critical(motion,a));
 }
 /* 20A4CC doubles the Give12 contact on 138 while the released
  * exchange is attacking. CORE 01 retains this clip only until 253DE8. */
 const int released=model&&model->enemy_entry&&model->motion_owner&&model->root.size>0x17c3&&
    model->root.bytes==model->enemy_entry->object.view.bytes&&
    model->work&&model->work->room==0x102&&gh_registered_exchanged_pickup_owner(model->enemy_entry,model->motion_owner)&&
    !gh_registered_em27_room363(model,NULL)&&word(model->root.bytes+0x2f4)==0x701&&
    (half(model->root.bytes+0x3ac)==0x9c0||half(model->root.bytes+0x3ac)==0x940)&&
    model->root.bytes[0x17b8]==2;
 if((!released&&!gh_enemy_em27_knockdown_owner(model))||!model->motion_owner)return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 const gh_actor_motion *m=model->motion_owner;
 const uint8_t *p=model->root.bytes;
 if(word(p+0x2f4)==0x101u)return word(p+0x560)==0x3e3&&(half(p+0x3ac)&0x100u)&&em27_activation_post(model);
 if(!p||p!=entry->object.view.bytes||!entry->b.init||word(p+0x2f4)!=0x701)return 0;
 const int short_kick=street_active_short_kick(m,p);
 const int combo=street_active_combo(m,p);
 /* All short MD0 swings share 20A4CC's bit 100 test. Validate the
  * actual paired SEQ, including the alternate 150/158, below. */
 const int wave_attack=gh_enemy_entry_model_is_r101_wave4(model)&&
    (combo||md0_attack_sample(m,p,0x11500u,0,half(p+0x3ac))||
     md0_attack_sample(m,p,0x11600u,0,half(p+0x3ac)));
 if((gh_enemy_entry_has_exchange_item(entry)&&entry->b.init->heat[0x10]&&!short_kick&&!wave_attack)||p[0x622]||word(p+0x6ec)||
    (!em27_mode_behavior(model,p,0x04200002u)&&!combo&&!short_kick&&
     !north_ambient_grab(m,p))||(word(p+0x16d4)&~0x400u)!=0x08000000u||
    !half(p+0x54a)||word(p+0x17ac)>half(p+0x548)||word(p+0x17b4)!=24||
    word(p+0x17ac)!=half(p+0x54a)+(entry->b.init->heat[0x10]?48u:24u)||
    !(half(p+0x3ac)&0x100u)||!registered_reaction_invocation(entry,m,2u)||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
 return md0_attack_sample(m,p,0,1,half(p+0x3ac))||street_high_attack_sample(m,p,half(p+0x3ac))||
    street_grab_sample(m,p,1);
}

/* 253F04/254080 retain 5E0/5E8, even across another Give12. The
 * sampled row is shared. The owner and the 20DA18 selector are not. */
static int default_falling_sample(const gh_enemy_actor *enemy,const uint8_t *p)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 return owned_reaction_invocation(enemy)&&m->sequence_time>=0&&m->sequence_time<m->motion.frames&&
    arena_motion_sample_flags(m,p,p[0x17c3]?0x5e8:0x5e0,5,m->flags,3,4);
}

/* 20B528 checks bit 8 before bit 4. At frame 13 both intervals
 * of 5E0/5E8 are active. 257D30 then replaces that fall by a held
 * get-up clip. CA90 can restart 0701 before a new C1 is issued. */
static int default_held_ground_sample(const gh_enemy_actor *enemy,const uint8_t *p)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 const unsigned state=word(p+0x2f4),flags=half(p+0x3ac);
 const int post=state==0x701||state==0x1401;
 if(!(flags&8)||!owned_reaction_invocation(enemy)||p[0x436]||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
 /* 2090C4 clears 1000 before the restarted 253DE8 entry. */
 const unsigned behavior=word(p+0x16d0)&~0x200u;
 if((state==0x10701||post)&&(behavior==0x04201002u||
    (post&&behavior==0x04200002u&&m->blend_frames==5)))
    return arena_motion_sample_flags(m,p,p[0x17c3]?0x5e8:0x5e0,5,m->flags,3,flags);
 return (state==0x10d01||post)&&behavior==0x04200002u&&
    arena_motion_sample_flags(m,p,(flags&0x200)?0x7a4:0x7ac,10,m->flags,1,flags);
}

/* 20DA48 tests the same timer before drawing on a falling Take.
 * Keep the live 80 bit tied to the R105 fall issued during stun. */
static int r105_stunned_fall(const gh_enemy_actor *enemy,const uint8_t *p)
{
 return enemy->entry.object.view.size>=0x17d0&&gh_enemy_entry_has_exchange_item(&enemy->entry)&&
    word(p+0x2f4)==0x10701u&&card_behavior(p,0x04201082u)&&
    isfinite(number(p+0x17cc))&&number(p+0x17cc)>0&&word(p+0x17b4)==12;
}

/* Give12 during the first interval of 253F04's 5E0. The selector-2
 * roll at 20DA18 either retains the fall or restores HP and enters 0901.
 * A later sample may be reached after the attacking player has moved. */
static int registered_card_fall_interval(const gh_enemy_actor *enemy,const uint8_t *p)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 /* After 20DA18 changes the selector, 2090C4 clears the falling bit
  * before 24C0F0. The original 0701 Take still requires that bit. */
 const int released=gh_enemy_em27_unarmed_exchange(enemy)&&
    ((word(p+0x16d4)==0x08000001&&word(p+0x17b4)==12)||
     (word(p+0x16d4)==0x08000000&&(word(p+0x17b4)==24||word(p+0x17b4)==12)))&&
    p[0x17b8]==2&&p[0x17c3]<=1&&m->flags==2u*p[0x17c3]&&
    (r105_stunned_fall(enemy,p)||(isfinite(number(p+0x17cc))&&number(p+0x17cc)<=0&&
      ((card_behavior(p,0x04201002u)&&word(p+0x2f4)==0x10701)||
       (card_behavior(p,0x04200002u)&&word(p+0x2f4)==0x901))));
 if(released)return !p[0x622]&&default_falling_sample(enemy,p);
 /* The ambient 2685D0 bit survives the grabbed fighter's 253DE8
  * bind and 2090C4 clears only the falling bit after a successful roll. */
 const gh_actor_model *model=m->b.model;
 const int north=north_unarmed_sample(m,p)&&
    ((word(p+0x2f4)==0x10701&&em27_mode_behavior(model,p,0x04201102u))||
     (word(p+0x2f4)==0x901&&em27_mode_behavior(model,p,0x04200102u)));
 return gh_enemy_em27_knockdown_owner(model)&&!p[0x622]&&
    (north||em27_mode_behavior(model,p,0x04201002u)||r105_stunned_fall(enemy,p)||
     (em27_mode_behavior(model,p,0x04200002u)&&word(p+0x2f4)==0x901))&&
    word(p+0x16d4)==0x08000000u&&default_falling_sample(enemy,p);
}

int gh_enemy_em27_fall_recovery_post(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 if(!enemy||!player||!enemy->entry.object.view.bytes||enemy->entry.object.view.size<0x17c4)return 0;
 const uint8_t *p=enemy->entry.object.view.bytes;
 const gh_title_player_view *source=NULL;
 return word(p+0x2f4)==0x901&&half(p+0x54a)&&word(p+0x17ac)==half(p+0x54a)&&
    word(p+0x17ac)<=half(p+0x548)&&word(p+0x17b4)==12&&
    word(p+0x17c4)==UINT32_MAX&&!half(p+0x17c8)&&
    ((enemy->entry.object.view.size>0x1867&&!p[0x1867]&&!p[0x622]&&attached_exchange_kick(enemy,p))||
    (gh_enemy_em27_triangle_take(enemy,p)&&(registered_card_fall_interval(enemy,p)||
     (enemy->entry.object.view.size>0x1867&&(gh_enemy_entry_model_is_r103_balcony(enemy->motion.motion.b.model)||
      (gh_enemy_entry_model_is_r101_wave4(enemy->motion.motion.b.model)&&gh_enemy_entry_has_exchange_item(&enemy->entry)))&&
      !p[0x622]&&!p[0x1867]&&word(p+0x16d4)==0x08000000u&&owned_reaction_invocation(enemy)&&
      balcony_leap_sample(&enemy->motion.motion,p)))))&&
    !gh_hitarea_object_last_hit_actor(&enemy->hitareas.units[0],&source)&&source==player;
}

/* 21A538, 21FD50 and 230F20 own the attack and turn samples. The action
 * can be replaced by 0101/0701 before 208F34 and 271810 read its flags.
 * 28FCB0 applies Heat separately from the enlarged Give retained in 17B4. */
/* 2581FC leaves the issued 5F0/5F4 sequence live across the
 * release hit and a subsequent Give12 during the same stun. */
static int card_stun_interval(const gh_enemy_actor *enemy,const uint8_t *p)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 const float timer=number(p+0x17cc);
 const int balcony=gh_enemy_entry_model_is_r103_balcony(m->b.model)&&word(p+0x17b4)==12;
 const int street=gh_enemy_em27_unarmed_exchange(enemy)&&(word(p+0x16d4)&~1u)==0x08000000u;
 const int north=north_heat_exchange(enemy)&&!word(p+0x6ec)&&p[0x17c3]<=1&&m->flags==2u*p[0x17c3]&&
    word(p+0x17b4)==12&&em27_mode_behavior(m->b.model,p,0x04200182u);
 if(p[0x17b8]!=2||p[0x622]||!isfinite(timer)||timer<=0||
    (!north&&word(p+0x16d0)!=0x04200082u)||(!street&&word(p+0x16d4)!=0x08000000u)||
    (!street&&!balcony&&!north&&(word(p+0x560)!=0x3e3||
        !gh_effect_registered_r101_em27_short_owner(m->b.model,&enemy->entry.object.view)))||
    !owned_reaction_invocation(enemy)||!(m->sequence_time>=0&&m->sequence_time<m->motion.frames)||
    !arena_motion_sample_flags(m,p,0x5f0,3,m->flags,0,0))return 0;
 return 1;
}

/* 24E72C binds 540/544 with bit 40. A new Give12 may arrive
 * before 24DA80 releases that rear reaction. */
static int street_rear_sample(const gh_enemy_actor *enemy,const uint8_t *p)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 const unsigned flags=half(p+0x3ac),hp=half(p+0x54a),previous=word(p+0x17ac);
 const int side=gh_enemy_entry_model_is_r101_wave4(m->b.model)&&gh_enemy_entry_has_exchange_item(&enemy->entry);
 return (side||street_card_owner(m->b.model))&&enemy->entry.b.init&&!enemy->entry.b.init->heat[0x10]&&
    p[0x17b8]==2&&p[0x17c3]<=1&&!p[0x622]&&!word(p+0x6ec)&&
    card_behavior(p,side?0x24200002u:0x04200002u)&&word(p+0x16d4)==0x08000000u&&word(p+0x17b4)==12&&
    hp&&previous<=half(p+0x548)&&(previous==hp||previous==hp+12)&&
    (flags==0||flags==0x10)&&m->sequence_time>=0&&m->sequence_time<m->motion.frames&&
    owned_reaction_invocation_flags(enemy,0x42)&&
    arena_motion_sample_flags(m,p,0x540,2,0x40u|2u*p[0x17c3],1,flags);
}

/* The stun timer can start during 24E330, before the 5F0 bind.
 * 20BEF4 tests the timer on a second kick, then 253DE8 replaces
 * the front recoil. A subsequent grounded Take retains 5E0/5E8. */
int gh_enemy_em27_street_stun_sample(const gh_enemy_actor *enemy,const uint8_t *p,int post)
{
 if(!enemy||!p||p!=enemy->entry.object.view.bytes||enemy->entry.object.view.size<=0x17cf||
    !enemy->entry.b.init||enemy->entry.b.init->heat[0x10])return 0;
 const gh_actor_motion *m=&enemy->motion.motion;
 const float timer=number(p+0x17cc);
 const unsigned hp=half(p+0x54a),before=word(p+0x17ac);
 const int side=gh_enemy_entry_model_is_r101_wave4(m->b.model)&&gh_enemy_entry_has_exchange_item(&enemy->entry);
 if((!side&&!street_card_owner(m->b.model))||p[0x17b8]!=2||p[0x622]||word(p+0x6ec)||
    !isfinite(timer)||!hp||word(p+0x17b4)!=12||before>half(p+0x548)||
    (before!=hp+12&&(post||before!=hp||half(p+0x17ca)!=10)))return 0;
 if((timer>0||half(p+0x3ac)==0x208)&&street_rise_sample(enemy,p,post?0x701u:0x10d01u))return 1;
 if(timer<=0)return 0;
 /* 2581FC keeps the same 5F0 pair through the next 20BEF4 Take.
  * 28FCB0 is inactive here. The ordinary 12-point ledger above
  * applies both before the hit and after 0701 replaces 10F01. */
 if(!side&&word(p+0x2f4)==(post?0x701u:0x10f01u)&&p[0x17c3]<=1&&
    m->flags==2u*p[0x17c3]&&card_stun_interval(enemy,p))return 1;
 /* 20B528 tests ground before air. Both bits are set at frame 13.
  * The last sample persists into 0D01 until 257D30 binds the rise. */
 const unsigned flags=half(p+0x3ac),action=word(p+0x2f4);
 if(flags==0x218)return exchanged_stunned_ground_sample(enemy,p,post);
 if(flags==4||flags==0x20c||flags==0x208){
    const int restart=post&&(flags&8u);
    return action==(restart?0x701u:0x10701u)&&p[0x17c3]<=1&&
       (card_behavior(p,side?0x24201082u:0x04201082u)||(restart&&card_behavior(p,side?0x24200082u:0x04200082u)))&&
       word(p+0x16d4)==0x08000000u&&owned_reaction_invocation(enemy)&&
       m->sequence_time>=0&&m->sequence_time<m->motion.frames&&
       arena_motion_sample_flags(m,p,p[0x17c3]?0x5e8:0x5e0,5,2u*p[0x17c3],3,flags);
 }
 return word(p+0x2f4)==(post?0x701u:0x10101u)&&card_behavior(p,side?0x24200082u:0x04200082u)&&
    word(p+0x16d4)==0x08000000u&&p[0x17c3]<=1&&owned_reaction_invocation(enemy)&&
    m->sequence_time>=0&&m->sequence_time<m->motion.frames&&
    front_recoil_pair_flags(m,p,0x2e0,half(p+0x3ac),2u*p[0x17c3]);
}

static int card_stun_kick(const gh_enemy_actor *enemy,const uint8_t *p,int post)
{
 const int ground=half(p+0x3ac)==0x218&&north_heat_exchange(enemy);
 if(word(p+0x2f4)!=(post?0x701u:ground?0x10701u:0x10f01u)||!enemy->entry.b.init->heat[0x10]||
    !(ground?exchanged_stunned_ground_sample(enemy,p,post):card_stun_interval(enemy,p)))return 0;
 const unsigned hp=half(p+0x54a),before=word(p+0x17ac),power=word(p+0x17b4);
 if(!hp||before>half(p+0x548))return 0;
 return power==12?(before==hp+24u||(!post&&before==hp&&half(p+0x17ca)==10&&
    (gh_enemy_entry_model_is_r103_balcony(enemy->motion.motion.b.model)||
     north_heat_exchange(enemy)))):
    !post&&power==5&&(before==hp+5u||(before==hp&&half(p+0x17ca)==10));
}

/* The last update of 21A538 can leave 1600 with the short attack
 * still bound. 20C8D8 replaces the action again before stun and impact.
 * Recover the interrupted branch from the registered C1 and its sample. */
static int balcony_heat_kick_sample(const gh_enemy_actor *enemy,const uint8_t *p,int post)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 const unsigned action=word(p+0x2f4),flags=half(p+0x3ac),status=word(p+0x16d4);
 const unsigned hp=half(p+0x54a),before=word(p+0x17ac),power=word(p+0x17b4);
 if(post&&action==0x701&&balcony_heat_recoil_finish(enemy,p))return 1;
 if(flags==0x218&&p[0x17b8]==2&&hp&&before<=half(p+0x548)&&
    (post||action==0x10701u)&&exchanged_stunned_ground_sample(enemy,p,post))
    return before==hp+24u||(!post&&before==hp&&half(p+0x17ca)==10);
 if(p[0x17b8]!=2||p[0x622]||p[0x17c3]>1||!owned_reaction_invocation(enemy)||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames)||!hp||before>half(p+0x548)||
    !card_behavior(p,0x04200002u)||(status&~0x400u)!=0x08000000u||(flags&0x12cu)||
    (post&&(action!=0x101u||power!=12||before!=hp+24u)))return 0;
 if((post||action==0x11500u||action==0x1600u)&&md0_attack_sample(m,p,0x11500,0,flags))return 1;
 if((post||action==0x11600u)&&flags==0x8c0&&m->motion.frames==96&&m->sequence_time<13&&
    md0_attack_sample(m,p,0x11600,0,flags))return 1;
 if((post||action==0x14b00u)&&balcony_grab_interrupt(m,p))return 1;
 /* A second kick can interrupt 24E330. 20A5DC saves the current
  * HP again inside Take, after the pre-hit ledger has been checked. */
 return (post||action==0x10101u)&&status==0x08000000u&&power==12&&
    (before==hp+24u||(!post&&before==hp&&half(p+0x17ca)==10))&&
    front_recoil_pair_flags(m,p,0x2e0,flags,2u*p[0x17c3]);
}

/* 21FF40 and 234DE0 can be interrupted after the OM363 has gone.
 * Validate the completed, unamplified sample independently of the action
 * byte. Both 20D398 and 20D348 replace it before the next motion call. */
static int released_windup_sample(const gh_enemy_actor *enemy,const uint8_t *p,unsigned action)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 if(!gh_enemy_em27_unarmed_exchange(enemy)||!owned_reaction_invocation(enemy)||
    p[0x17c3]>1||m->flags!=2u*p[0x17c3]||!card_behavior(p,0x04200002u)||
    p[0x17b8]!=2||p[0x622]||!isfinite(number(p+0x17cc))||number(p+0x17cc)>0||
    enemy->entry.b.init->heat[0x10]||!(m->sequence_time>=0))return 0;
 if((!action||action==0x11600u)&&m->motion.frames==96&&m->sequence_time<13&&
    arena_motion_sample_flags(m,p,0x138,10,m->flags,8,0x8c0))return 1;
 return (!action||action==0x14b00u)&&md0_grab_windup(m,p);
}

/* 20D324 restores the HP snapshot and 274238 sets 69 before
 * requesting 7C. On retry the original Take and C1 must still agree. */
static int released_windup_counter(const gh_enemy_actor *enemy,const uint8_t *p,
 const gh_title_player_view *player,unsigned rank,int resumed)
{
 const unsigned hp=half(p+0x54a),before=word(p+0x17ac);
 const unsigned action=word(p+0x2f4);
 return (rank==2||rank==3)&&p[0x17bc]==2&&p[0x17bd]==2&&word(p+0x16d4)==0x08000400u&&
    word(p+0x17b4)==12&&hp&&before<=half(p+0x548)&&before==hp+(resumed?0:12)&&
    (resumed?action==0x01006900u:(action==0x11600u||action==0x14b00u))&&
    !word(player->bytes+0x5fc)&&gh_enemy_em27_triangle_take(enemy,p)&&
    released_windup_sample(enemy,p,resumed?0:action);
}

/* Fresh R102 TXE0 is already native EM27 before its first pickup.
 * Its registered MD0 owner is distinct from a completed mode8 release. */
static int fresh_r102_em27_owner(const gh_enemy_actor *enemy,const uint8_t *p)
{
 if(!registered_em27_contact_owner(enemy,p)||!enemy->entry.b.work||
    enemy->entry.b.work->room!=0x102||word(p+0x16c4)||
    !gh_enemy_entry_model_is_placed_em27(&enemy->entry.initialize.model.model)||
    !gh_enemy_entry_has_exchange_item(&enemy->entry)||p[0x17b8]!=2||p[0x622])return 0;
 const gh_enemy_timers *t=&enemy->timers;
 return !t->held&&!t->room_weapon_factory&&!t->room_weapon_handle&&!t->room_weapon_stage&&
    !t->room_weapon_drop_stage&&!word(p+0x6e4)&&!word(p+0x6e8)&&!word(p+0x6ec);
}

/* The turn can retain the low status bit into a 24DC38 recoil.
 * Use the issued clip once the response has replaced the action. */
static int r102_em27_idle_or_recoil(const gh_actor_motion *m,const uint8_t *p,int resumed)
{
 const unsigned behavior=word(p+0x16d0),status=word(p+0x16d4);
 if(behavior==0x04000402u&&status==0x08000000u&&!half(p+0x3ac)&&
    (resumed||word(p+0x2f4)==0x10000u))
    return arena_motion_sample_flags(m,p,0x98,10,m->flags,0,0);
 return (resumed||word(p+0x2f4)==0x10101u)&&
    ((behavior==0x04000002u&&status==0x08000000u)||
     (card_behavior(p,0x04200002u)&&(status&~1u)==0x08000000u))&&
    front_recoil_pair_flags(m,p,0x2e0,half(p+0x3ac),m->flags);
}

static int r102_em27_unarmed_sample(const gh_enemy_actor *enemy,const uint8_t *p,enum card_sample_role role)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 const unsigned action=word(p+0x2f4),flags=half(p+0x3ac),behavior=word(p+0x16d0),status=word(p+0x16d4);
 const int incoming=role==CARD_INCOMING;
 const int fresh=fresh_r102_em27_owner(enemy,p);
 if((!fresh&&!gh_enemy_em27_unarmed_exchange(enemy))||enemy->entry.b.init->heat[0x10]||p[0x17c3]>1||
    m->flags!=2u*p[0x17c3]||!owned_reaction_invocation(enemy)||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames)||
    !isfinite(number(p+0x17cc))||number(p+0x17cc)>0||p[0x17b8]!=2||p[0x622])return 0;
 if(role==CARD_COUNTER)return (action==0x7000u||action==0x01006900u)&&
    word(p+0x17b4)==12&&half(p+0x54a)&&word(p+0x17ac)==half(p+0x54a)&&
    word(p+0x17ac)<=half(p+0x548)&&r102_em27_idle_or_recoil(m,p,1);
 if(!incoming&&(action!=0x101u||!half(p+0x54a)||word(p+0x17b4)!=12||
    word(p+0x17ac)!=half(p+0x54a)+12u||word(p+0x17ac)>half(p+0x548)))return 0;
 if((fresh||m->blend_frames==2)&&r102_em27_idle_or_recoil(m,p,!incoming))
    return m->blend_frames==10||(word(p+0x17b4)==12&&half(p+0x54a)&&
       word(p+0x17ac)==half(p+0x54a)+12u&&word(p+0x17ac)<=half(p+0x548));
 /* 21ADA0/21ADA8 bind 6B8/6C0; 21FF4C/50 bind138/13C.
  * Keep the actual column and sample: C0 and8C0 are both unamplified. */
 if(behavior==0x04200002u&&status==0x08000400u){
    if((!incoming||action==0x11500u)&&(flags==0xc0||flags==0x8c0))
       return arena_motion_sample_pair(m,p,0x6b8,0x6c0,10,m->flags,6,flags);
    if(!fresh&&(!incoming||action==0x11500u)&&flags==0x840&&m->motion.frames==43)
       return arena_motion_sample_flags(m,p,0x144,10,m->flags,5,flags);
    if(fresh&&(!incoming||action==0x11600u)&&flags==0x8c0)
       return arena_motion_sample_pair(m,p,0x138,0x13c,10,m->flags,8,flags);
 }
 if(!fresh)return 0;
 /* 4359DC/435BDC select DC/E4, and2146BC passes blend5.
  * Status bit1 belongs to this same issued turn until the next C1. */
 if(behavior==0x04200002u&&status==0x08000001u&&!flags&&
    (!incoming||action==0x01000800u||action==0x01010800u))
    return arena_motion_sample_flags(m,p,0xdc,5,m->flags,0,0)||
       arena_motion_sample_flags(m,p,0xe4,5,m->flags,0,0);
 return 0;
}

int gh_enemy_em27_pre_pickup_reply(const gh_enemy_actor *enemy,const uint8_t *p)
{
 if(!enemy||!p||!enemy->entry.b.init||enemy->entry.object.view.size<=0x17d0)return 0;
 return fresh_r102_em27_owner(enemy,p)&&r102_em27_unarmed_sample(enemy,p,CARD_COUNTER);
}

/* 258834 binds98 at phase8, seeds15, then samples/decrements at
 * 258A50/258A7C. The observed unit-rate phase9 pairs are (0,14)..(13,1).
 * The rear side declines D398/CD00 and D140's facing branch; keep frontal
 * post-stun counters outside this completed Take certificate. */
static int released_post_stun_idle(const gh_enemy_actor *enemy,const uint8_t *p)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 const float sample=m->sequence_time,remaining=number(p+0x600),face=number(p+0x760);
 return gh_enemy_em27_unarmed_exchange(enemy)&&!enemy->entry.b.init->heat[0x10]&&
    word(p+0x2f4)==0x90f01u&&word(p+0x16d0)==0x04200002u&&word(p+0x16d4)==0x08000000u&&
    p[0x17b8]==2&&!p[0x622]&&p[0x17c3]<=1&&m->flags==2u*p[0x17c3]&&
    isfinite(number(p+0x17cc))&&number(p+0x17cc)<=0&&isfinite(face)&&face>2.3561945f&&
    word(p+0x5a8)==0x3f800000u&&word(p+0x3a8)==0x3f800000u&&
    sample>=0&&sample<14&&(float)(unsigned)sample==sample&&remaining==14.0f-sample&&
    number(p+0x430)==sample+1.0f&&m->sequence_window==1.0f&&m->step_dt==1.0f&&!p[0x436]&&m->motion.frames==101&&
    owned_reaction_invocation(enemy)&&arena_motion_sample_flags(m,p,0x98,10,m->flags,0,0);
}

/* 20D348 commits the 69 counter before the 7C callback. The refund
 * replaces both the old action and its preceding HP debit. */
static int r102_unarmed_counter(const gh_enemy_actor *enemy,const uint8_t *p,
 const gh_title_player_view *player,int resumed)
{
 if(!player||!player->bytes||player->size<0x600||word(player->bytes+0x5fc)||
    !gh_enemy_em27_triangle_take(enemy,p))return 0;
 if(resumed)return word(p+0x2f4)==0x01006900u&&r102_em27_unarmed_sample(enemy,p,CARD_COUNTER);
 return (fresh_r102_em27_owner(enemy,p)||gh_enemy_em27_unarmed_exchange(enemy))&&
    word(p+0x17b4)==12&&half(p+0x54a)&&word(p+0x17ac)==half(p+0x54a)+12u&&
    word(p+0x17ac)<=half(p+0x548)&&r102_em27_idle_or_recoil(&enemy->motion.motion,p,0);
}

static int registered_card_triangle_sample(const gh_enemy_actor *enemy,const uint8_t *p,enum card_sample_role role)
{
 const int post=role!=CARD_INCOMING;
 const gh_actor_motion *m=&enemy->motion.motion;
 const unsigned action=word(p+0x2f4),flags=half(p+0x3ac);
 if(role!=CARD_COUNTER&&card_stun_kick(enemy,p,post))return 1;
 if(!post&&action==0x10701&&registered_card_fall_interval(enemy,p)){
    const unsigned previous=word(p+0x17ac),power=word(p+0x17b4);
    return !enemy->entry.b.init->heat[0x10]&&half(p+0x54a)&&previous<=half(p+0x548)&&
       (power==12||power==24)&&(previous==half(p+0x54a)+power||
       (previous==half(p+0x54a)&&half(p+0x17ca)==10));
 }
 if(enemy->entry.b.init&&enemy->entry.b.init->heat[0x10]&&gh_enemy_entry_model_is_r103_balcony(m->b.model))
    return role!=CARD_COUNTER&&balcony_heat_kick_sample(enemy,p,post);
 if(r102_em27_unarmed_sample(enemy,p,role))return 1;
 if(fresh_r102_em27_owner(enemy,p))return 0;
 const int unarmed=gh_enemy_em27_unarmed_exchange(enemy)&&!enemy->entry.b.init->heat[0x10]&&
    (word(p+0x16d4)&~0x400u)==0x08000000u&&p[0x17c3]<=1&&m->flags==2u*p[0x17c3]&&
    isfinite(number(p+0x17cc))&&number(p+0x17cc)<=0;
 const int rear=(post||action==0x30101u)&&street_rear_sample(enemy,p);
 /* 215C60 can be interrupted while EC/F0 still owns the step.
  * 20D398 may replace the action before the caller checks it again. */
 const int retreat=(post||action==0x01010a00u)&&!enemy->entry.b.init->heat[0x10]&&
    !word(p+0x6ec)&&word(p+0x16d4)==0x08000000u&&number(p+0x17cc)<=0&&
    gh_enemy_entry_model_is_placed_em27(m->b.model)&&m->b.model->work->room==0x101&&
    owned_reaction_invocation_flags(enemy,0x42u)&&(m->flags&0x40u)&&
    arena_motion_sample_flags(m,p,0xec,3,m->flags,1,flags);
 if((!unarmed&&!street_exchange_owner(m->b.model))||
    p[0x17b8]!=2||p[0x622]||(!rear&&!retreat&&!owned_reaction_invocation(enemy))||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
 if(role==CARD_COUNTER){
    /* 20D398 restores the pre-hit HP without a reaction. 23E6B0
     * still owns the same completed sample until the next C1 opens. */
    if(action!=0x7000u||(flags&0x12cu)||!half(p+0x54a)||word(p+0x17b4)!=12||
       word(p+0x17ac)!=half(p+0x54a)||word(p+0x17ac)>half(p+0x548))return 0;
 }else if(post){
    const unsigned power=flags&0x100u?24u:12u;
    if(action!=((flags&0x120u)?0x701u:0x101u)||!half(p+0x54a)||word(p+0x17b4)!=power||
       word(p+0x17ac)!=half(p+0x54a)+power*(enemy->entry.b.init->heat[0x10]?2u:1u))return 0;
 }
 /* The gate guard may retain 2685D0 bit 100 on the unamplified
  * 6B8 sweep. Preserve its own 6C0 sequence through the Take. */
 if(flags==0xc0&&word(p+0x16d0)==0x04200102u&&
    gh_enemy_entry_model_is_r101_gate_guard(m->b.model)&&!enemy->entry.b.init->heat[0x10]&&
    !word(p+0x6ec)&&m->motion.frames==176&&(post||action==0x11500u)&&
    word(p+0x16d4)==(role==CARD_COUNTER?0x08000000u:0x08000400u))
    return arena_motion_sample_flags(m,p,0x6b8,10,m->flags,6,flags);
 if(unarmed){
    /* A 20D398 refund clears the attack status before the caller
     * checks the same clip. Bit 100 bypasses the refund draw. */
    if((post||action==0x11600u||action==0x14b00u)&&
       word(p+0x16d4)==(role==CARD_COUNTER?0x08000000u:0x08000400u)&&
       released_windup_sample(enemy,p,post?0:action))return 1;
    if(role==CARD_COUNTER&&(flags==0xc0||flags==0x8c0)&&word(p+0x16d4)==0x08000000u&&
       card_behavior(p,0x04200002u)&&arena_motion_sample_pair(m,p,0x6b8,0x6c0,10,m->flags,6,flags))return 1;
    if(flags==0x840||flags==0x9c0||flags==0x940||flags==0xc0){
       const int critical=!!(flags&0x100u);
       const unsigned attack=flags==0x9c0?0x11600:0x11500;
       return (!post?attack==action:critical==(role==CARD_REACTION))&&
          word(p+0x16d4)==(role==CARD_COUNTER?0x08000000u:0x08000400u)&&
          card_behavior(p,0x04200002u)&&md0_attack_sample(m,p,attack,0,flags);
    }
    /* 211CBC's unarmed 98/9C idle can receive Give12 after an earlier
     * doubled hit. 20A524/20A608 replace the old HP/power ledger; the
     * previous 17B4 is not the incoming packet's power. Keep this exception
     * incoming-only and authenticate the exact owned completed sample. */
    if(role==CARD_INCOMING&&action==0x10000u&&word(p+0x16d0)==0x04200402u&&
       word(p+0x16d4)==0x08000000u&&!flags&&
       arena_motion_sample_flags(m,p,0x98,10,m->flags,0,0))return 1;
    if(word(p+0x16d4)!=0x08000000u||word(p+0x17b4)!=12)return 0;
    /* 218C48 publishes 7300 while C0/C8 still owns the final sample.
     * 23F970 does not attach a weapon until SEQ bit 1 becomes active. */
    if(!flags&&card_behavior(p,0x04200002u)&&(post||action==0x17300)&&
       arena_motion_sample_flags(m,p,0x488,3,m->flags,1,0))return 1;
    if(m->blend_frames==10&&(word(p+0x16d0)==0x04200402u||(post&&word(p+0x16d0)==0x04200002u))&&!flags)
       return ((post||action==0x11300u||action==0x7300u)&&arena_motion_sample_pair(m,p,0xc0,0xc8,10,m->flags,0,0))||
          ((post||action==0x10000u)&&arena_motion_sample_flags(m,p,0x98,10,m->flags,0,0));
    if(!card_behavior(p,0x04200002u)||(flags&~0x10u))return 0;
    return (post||action==0x10101u)&&front_recoil_pair_flags(m,p,0x2e0,flags,2u*p[0x17c3]);
 }
 /* The C0/C4 stride can be hit before 26F428 sets the cached-ray bit
  * or the attack status. Its recoil keeps both fields clear. */
 if(word(p+0x16d0)==0x04000402u&&!word(p+0x16d4)&&!flags&&
    (post||action==0x10600u)&&arena_motion_sample(m,p,0xc0,10,0,0))return 1;
 /* The AI can select 4B00 while the previous B0 stride is
  * still bound. The first 234DE0 sample has not run yet. */
 if((post||action==0x4b00u)&&word(p+0x16d0)==0x04200602u&&
    word(p+0x16d4)==0x08000000u&&!flags&&!word(p+0x6ec)&&
    gh_enemy_entry_model_is_placed_em27(m->b.model)&&p[0x17c3]<=1&&
    arena_motion_sample_flags(m,p,0xb0,10,2u*p[0x17c3],0,0))return 1;
 if(gh_enemy_entry_model_is_r101_wave4(m->b.model)&&!flags&&
    (word(p+0x16d0)==0x24200402u||(post&&word(p+0x16d0)==0x24200002u&&
     (arena_motion_sample(m,p,0x98,10,0,0)||arena_motion_sample(m,p,0xb0,10,0,0))))){
    /* 2705D8 may choose the attack after the 98 or B0 sample.
     * The new action does not own a C1 until its first update. */
    const int selected=action==0x1500u||action==0x1600u;
    return word(p+0x16d4)==0x08000000u&&
       (((post||selected||action==0x10000u)&&arena_motion_sample(m,p,0x98,10,0,0))||
        ((post||selected||action==0x30000u)&&arena_motion_sample(m,p,0xb0,10,0,0))||
        ((post||action==0x16c00u)&&default_6c_sample(m,p))||em27_stride_sample(m,p,action,post));
 }
 if(word(p+0x16d0)==0x04200402u){
    if(word(p+0x16d4)!=0x08000000u||flags)return 0;
    /* Mode 8: 4366B0 -> 218D04, 436774 -> 218D5C. With no 6EC
     * override 2193B0 issues C0/C8, distinct from 213794's C0/C4.
     * 20D398 can replace 1300 while the same call remains bound. */
    if((post||action==0x11300u)&&gh_registered_exchanged_pickup_owner(&enemy->entry,m)&&
       arena_motion_sample_pair(m,p,0xc0,0xc8,10,m->flags,0,0))return 1;
    if((post||action==0x16c00u)&&default_6c_sample(m,p))return 1;
    return em27_stride_sample(m,p,action,post);
 }
 const int approach=word(p+0x16d0)==0x04000002u&&!word(p+0x16d4);
 if(rear)return post||word(p+0x17ac)==half(p+0x54a)+12u||half(p+0x17ca)==10;
 if((post||action==0x16500u)&&!flags&&gh_enemy_entry_model_is_r101_wave4(m->b.model)&&
    p[0x17c3]<=1&&m->motion.frames==51&&em27_mode_behavior(m->b.model,p,0x04200002u)&&
    word(p+0x16d4)==0x08000000u&&arena_motion_sample_flags(m,p,0x1c0,10,2u*p[0x17c3],0,0))return 1;
 if((post||action==0x10d01u)&&!(flags&8u)&&number(p+0x17cc)<=0&&
    street_rise_sample(enemy,p,action))return 1;
 if((post||action==0x14b00u)&&street_grab_sample(m,p,post))return 1;
 if(role!=CARD_COUNTER&&(post||action==0x11500u)&&street_active_short_kick(m,p))return 1;
 if((post||action==0x11600u)&&street_active_combo(m,p))return 1;
 /* The northern exchange retains 2685D0's ambient bit on the opening
  * 138/140 samples. Take can clear the attack brace before recoil. */
 if(role!=CARD_COUNTER&&(post||action==0x11600u)&&flags==0x8c0u&&north_heat_exchange(enemy)&&
    em27_mode_behavior(m->b.model,p,0x04200102u)&&!word(p+0x6ec)&&p[0x17c3]<=1&&m->flags==2u*p[0x17c3]&&
    (word(p+0x16d4)==0x08000400u||(post&&word(p+0x16d4)==0x08000000u))&&
    street_high_attack_sample(m,p,flags))return 1;
 if(!approach&&(!em27_mode_behavior(m->b.model,p,0x04200002u)||(word(p+0x16d4)&~0x400u)!=0x08000000u))return 0;
 if((post||action==0x10101u)&&(approach||word(p+0x16d4)==0x08000000u)&&word(p+0x17b4)==12&&
    half(p+0x54a)&&word(p+0x17ac)<=half(p+0x548)&&
    (front_recoil_sample(m,p,flags)||(!approach&&street_exchange_owner(m->b.model)&&p[0x17c3]==1&&
      !word(p+0x6ec)&&front_recoil_pair_flags(m,p,0x2e0,flags,2)))){
    /* Heat can expire during 24E330. Retain the preceding hit's loss
     * separately from the power of this Take. 20A5DC snapshots HP again
     * immediately before its nested 28FB88 call. */
    const unsigned loss=word(p+0x17ac)-half(p+0x54a);
    return loss==12||(!approach&&loss==24)||role==CARD_COUNTER||(!post&&!loss&&half(p+0x17ca)==10);
 }
 /* The prior swing still owns its last 10 interval when 2705D8
  * reselects 15 before 21A538 has rebound the next motion. */
 if(!post&&action==0x1500u&&flags==0x10&&word(p+0x16d4)==0x08000400u&&
    gh_enemy_entry_model_is_r101_wave4(m->b.model)&&md0_attack_sample(m,p,0x11500u,0,flags))return 1;
 return !approach&&(retreat||md0_attack_sample(m,p,action,post,flags)||
    ((post||action==0x11600u)&&street_high_attack_sample(m,p,flags)));
}

/* 43B5C4/43B7CC select the same 23E784 and 23EE04 branches for
 * both exchanged MD0 recipients. Check the issued owner again on seek. */
int gh_enemy_em27_wave_counter_owner(const gh_actor_model *m)
{
 if(!m||!m->work||!m->root.bytes||m->root.size<=0x17c3||
    !gh_enemy_entry_model_has_registered_resource(m))return 0;
 const gh_enemy_entry *e=m->enemy_entry;
 const uint8_t *p=m->root.bytes;
 if(gh_enemy_entry_model_is_r103_balcony(m))return p[0x17c3]<=1&&p[0x17b8]==2;
 return p==e->object.view.bytes&&word(p+0x564)==0x227&&half(p+0x2fe)==0x202&&
    half(p+0x640)==e->request.entry_number&&p[0x17c3]<=1&&p[0x17b8]==2&&
    ((m->work->room==0x102&&word(p+0x2f4)==0x7000&&word(p+0x17b4)==12&&
      word(p+0x17ac)==half(p+0x54a)&&word(p+0x17ac)<=half(p+0x548)&&
      !gh_registered_em27_room363(m,NULL)&&gh_registered_exchanged_pickup_owner(e,m->motion_owner))||
     street_exchange_owner(m)||
     (gh_enemy_entry_model_is_r105_em27(m)&&gh_enemy_entry_has_exchange_item(e)));
}

static int registered_363_swing_sample(const gh_enemy_entry *,const gh_actor_motion *,const uint8_t *);

/* 20D398 changes the action to 70 before Move. Recover the interrupted
 * 21A5DC attack from its issued MD0 pair, including the original side
 * and sampled flags. The previous action is no longer in +2F4. */
int gh_enemy_em00_attack_counter_sample(const gh_enemy_actor *enemy,const uint8_t *p)
{
 if(!enemy||!p||enemy->entry.object.view.bytes!=p||enemy->entry.object.view.size<0x17cc)return 0;
 const gh_actor_motion *m=&enemy->motion.motion;
 const unsigned flags=half(p+0x3ac);
 const int arena=gh_actor_motion_registered_arena_md0_counter(&m->b);
 if(!arena&&!gh_actor_motion_registered_md0_wave_counter(&m->b))return 0;
 /* 20D398 can refund a kick during 23387C. The reaction has already
  * cleared 16D4:400 when 23E784 tests the attachment. */
 if(!arena&&gh_enemy_room363_attached(enemy)){
    return word(p+0x2f4)==0x7000&&half(p+0x54a)&&word(p+0x17ac)==half(p+0x54a)&&
        word(p+0x17ac)<=half(p+0x548)&&word(p+0x17b4)==12&&
        word(p+0x16d0)==0x04200102&&word(p+0x16d4)==0x08000000&&
        !(flags&~0x810u)&&registered_363_swing_sample(&enemy->entry,m,p);
 }
 const int delayed=m->b.work->room==0x105&&enemy->entry.request.entry_number;
 if(!owned_reaction_invocation(enemy))return 0;
 const int attack=md0_attack_sample(m,p,0x11500u,0,flags);
 /* 20D398 restores Give12 during a side-arena swing. Pursuit keeps
  * 16D0:20000000 and the issued MD0 pair until 23E784 opens C1. */
 const int side=!arena&&!word(p+0x6ec)&&side_pursuit_sample_owner(m,p);
 return (arena||side||m->b.work->room==0x105||m->b.work->room==0x102)&&
    word(p+0x2f4)==0x7000&&half(p+0x54a)&&word(p+0x17ac)==half(p+0x54a)&&
    word(p+0x17ac)<=half(p+0x548)&&word(p+0x17b4)==12&&
    (side||word(p+0x16d0)==(delayed?0x24200102u:0x04200002u)||
     /* A delayed 230F20 leader can be in pursuit on a later 21A538.
      * Hold the short attack to its own issued C1, not the prior 1B8. */
     (delayed&&word(p+0x16d0)==0x24200002u&&word(p+0x16c4)==2&&!word(p+0x6ec)&&
      p[0x17c3]<=1&&m->flags==2u*p[0x17c3]&&attack))&&
    word(p+0x16d4)==0x08000000u&&!(flags&~0x8d0u)&&!p[0x436]&&
    m->sequence_time>=0&&m->sequence_time<m->motion.frames-1&&
    m->step_dt>0&&isfinite(m->step_dt)&&number(p+0x430)==m->sequence_time+m->step_dt&&
    (attack||
     /* At rank five 21F658 can bind 1A4 instead of 1A0. Read the
      * retained C1 and its actual interval before opening the counter. */
     (side&&m->motion.frames==34&&arena_motion_sample_pair(m,p,0x19c,0x1a4,10,m->flags,5,flags))||
     /* 20D398 can also refund a kick during MD0's lateral step.
      * The two unarmed 09 variants retain their empty SEQ and C1. */
     (!flags&&((!delayed&&m->b.work->room==0x105)||
       (m->b.work->room==0x102&&!word(p+0x6ec)))&&
       (arena_motion_sample(m,p,0xcc,10,0,0)||arena_motion_sample(m,p,0xd4,10,0,0)))||
     /* 213794's unarmed C0/C4 stride can still own the last sample
      * when 20D398 refunds Give12 before the first attack bind. */
     (m->b.work->room==0x102&&!word(p+0x6ec)&&!flags&&!p[0x17c3]&&
        arena_motion_sample(m,p,0xc0,10,0,0))||
     (delayed&&!flags&&arena_motion_sample(m,p,0xb8,10,0,0)));
}

/* 231254 leaves the partner on its own 1C0/1C4 until 2311A8
 * completes. Both 20D324 and 20D398 can preempt that empty track. */
static int balcony_partner_sample(const gh_actor_motion *m,const uint8_t *p)
{
 return gh_enemy_entry_model_is_r103_balcony(m->b.model)&&p[0x17c3]<=1&&
    m->motion.frames==51&&m->sequence_time>=0&&m->sequence_time<51&&
    arena_motion_sample_flags(m,p,0x1c0,10,2u*p[0x17c3],0,0);
}

static int exchanged_counter_sample(const gh_enemy_actor *enemy,const uint8_t *p)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 const int balcony=gh_enemy_entry_model_is_r103_balcony(m->b.model);
 if((!balcony&&!gh_enemy_entry_model_is_r105_em27(m->b.model))||!gh_enemy_em27_wave_counter_owner(m->b.model)||
    word(p+0x2f4)!=0x7000||!half(p+0x54a)||word(p+0x17b4)!=12||
    word(p+0x17ac)!=half(p+0x54a)||word(p+0x17ac)>half(p+0x548)||
    !card_behavior(p,0x04200002u)||!owned_reaction_invocation(enemy)||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
 const unsigned flags=half(p+0x3ac),status=word(p+0x16d4);
 /* After the 20D398 refund the issued clip still belongs to the
  * approach, even though 7000 replaced its action. */
 if(balcony&&word(p+0x16d0)==0x04200002u&&status==0x08000000u&&!flags&&
    (arena_motion_sample(m,p,0x98,10,0,0)||default_6c_sample(m,p)||em27_stride_sample(m,p,0,1)||
     balcony_partner_sample(m,p)))return 1;
 /* At samples 60..62 of 6B8, bit 400 joins 8C0 before 100
  * turns on. 20D398 can refund Give12 after the attack bit has
  * cleared. Require that exact issued 6B8/6C0 interval. */
 if(balcony&&flags==0xcc0&&status==0x08000000u&&m->motion.frames==176&&
    m->sequence_time>=60&&m->sequence_time<63)
    return arena_motion_sample_flags(m,p,0x6b8,10,m->flags,6,flags);
 /* 20D398 can preempt 21A538, including the six-interval 6B8/6C0. */
 if(balcony)return m->blend_frames==10&&!(flags&~0x8d0u)&&(status&~0x400u)==0x08000000u&&
    (md0_attack_sample(m,p,0x11500,0,flags)||md0_attack_sample(m,p,0x11600,0,flags)||balcony_grab_interrupt(m,p));
 /* 20D398 has replaced idle or turn with 7000 and cleared 400.
  * The 23E784 seek still owns the original empty SEQ track. */
 if(!flags&&status==0x08000000u&&
    (arena_motion_sample(m,p,0x98,10,0,0)||arena_motion_sample(m,p,0xb0,10,0,0)))return 1;
 if(m->blend_frames==10)return !(flags&~0x8d0u)&&(status&~0x400u)==0x08000000u&&
    (md0_attack_sample(m,p,0,1,flags)||md0_grab_windup(m,p));
 if(status!=0x08000000u)return 0;
 if(m->blend_frames==2)return front_recoil_pair_flags(m,p,0x2e0,flags,2u*p[0x17c3]);
 if(flags)return 0;
 return arena_motion_sample_flags(m,p,0xdc,5,m->flags,0,0)||
    arena_motion_sample_flags(m,p,0xe4,5,m->flags,0,0);
}

int gh_enemy_em27_counter_sample(const gh_enemy_actor *enemy,const uint8_t *p)
{
 return enemy&&enemy->entry.b.init&&!enemy->entry.b.init->heat[0x10]&&
    enemy->entry.object.view.size>=0x17ca&&gh_enemy_em27_triangle_take(enemy,p)&&
    word(p+0x54c)==0x40000000u&&word(p+0x17c4)==UINT32_MAX&&!half(p+0x17c8)&&
    (registered_card_triangle_sample(enemy,p,CARD_COUNTER)||exchanged_counter_sample(enemy,p));
}

/* 230F20 binds the same 1B8 turn throughout its response. Validate the
 * sampled SEQ flags from the actual invocation. 20A4CC, 20A7D0 and
 * 20B960 read different bits of this one sample, independent of the
 * player skill number or the time at which the contact was published. */
static int registered_card_turn_square(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 const uint8_t *p=enemy->entry.object.view.bytes;
 const gh_actor_motion *m=&enemy->motion.motion;
 return gh_effect_registered_r101_em27_short_owner(&enemy->entry.initialize.model.model,&enemy->entry.object.view)&&
    registered_player_ledger(enemy,&enemy->hitareas.units[0],player)&&owned_reaction_invocation(enemy)&&
    p[0x17b8]==2&&p[0x17bd]==2&&m->sequence_time>=0&&m->sequence_time<m->motion.frames&&
    arena_motion_sample(m,p,0x1b8,5,6,half(p+0x3ac));
}

/* After 20B960 the state no longer identifies the interrupted action.
 * Check the still-bound turn, the published Give and the saved HP pair. */
int gh_enemy_em27_airborne_turn_post(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 if(!enemy||!player||!enemy->entry.object.view.bytes||!registered_card_turn_square(enemy,player))return 0;
 const uint8_t *p=enemy->entry.object.view.bytes,*hit=enemy->hitareas.units[0].bytes;
 const unsigned flags=half(p+0x3ac),power=flags&0x100u?6u:3u;
 return word(p+0x2f4)==0x01000801u&&(flags&0x20u)&&word(hit+0x44)==0x00070064u&&
    word(hit+0x4c)==3&&word(p+0x17b4)==power&&half(p+0x54a)&&
    word(p+0x17ac)==half(p+0x54a)+power&&word(p+0x17ac)<=half(p+0x548);
}

/* 2338DC and 233A80 issue C1 with blend 3. Until the first attack
 * marker clears 16D4:400, 260B30 has not yet latched a hit in 5FC.
 * Authenticate the completed sample before looking at its SEQ100 bit. */
static int registered_em03_swing_sample(const gh_enemy_entry *entry,const gh_actor_motion *m,const uint8_t *p,int move)
{
 const uint32_t behavior=word(p+0x16d0);
 const unsigned flags=half(p+0x3ac);
 /* The timer pass after the impact clears status 400 and decrements
  * 17CA. The interrupted motion remains bound through 24F788. */
 return (behavior&~0x200u)==0x04200002u&&word(p+0x16d4)==(move?0x08000000u:0x08000400u)&&
    !word(p+0x5fc)&&m->sequence_time>=0&&registered_reaction_invocation(entry,m,0)&&
    gh_enemy_entry_model_has_registered_resource(m->b.model)&&
    ((m->sequence_time<34&&arena_motion_sample(m,p,0x474,3,3,flags))||
     (m->sequence_time<18&&arena_motion_sample(m,p,0x4a4,3,4,flags)));
}

/* 21FD50 advances from 4CC to 4E0 via the phase-4 and phase-6
 * calls. Each retains 276468's side with blend 2 and publishes a
 * three-interval SEQ. After Take, use the issued row, not the new mode. */
static int registered_combo_rows(const gh_enemy_entry *entry,const gh_actor_motion *m,
    const uint8_t *p,unsigned action)
{
 const unsigned flags=half(p+0x3ac);
 if(!(m->sequence_time>=0&&m->sequence_time<m->motion.frames)||
    !registered_reaction_invocation(entry,m,2)||!gh_enemy_entry_model_has_registered_resource(m->b.model))return 0;
 return ((!action||action==0x51600)&&arena_motion_sample_flags(m,p,0x4cc,2,m->flags,3,flags))||
        ((!action||action==0x71600)&&arena_motion_sample_flags(m,p,0x4e0,2,m->flags,3,flags));
}

static int registered_em03_combo_sample(const gh_enemy_entry *entry,const gh_actor_motion *m,
    const uint8_t *p,unsigned action)
{
 if(word(p+0x16d0)!=0x04200002u)return 0;
 /* 21FD50 can still have 16D4:400 on the 4CC windup. The issued
  * blend-2 row and SEQ900 survive 20A4CC until the timer pass. */
 if(word(p+0x16d4)==0x08000400u)
    return (!action||action==0x51600)&&!word(p+0x5fc)&&half(p+0x3ac)==0x900&&
       registered_combo_rows(entry,m,p,0x51600);
 return word(p+0x16d4)==0x08000000u&&registered_combo_rows(entry,m,p,action);
}

static int registered_363_swing_sample(const gh_enemy_entry *entry,
    const gh_actor_motion *m,const uint8_t *p)
{
 if(!(m->sequence_time>=0&&m->sequence_time<m->motion.frames)||
    !registered_reaction_invocation(entry,m,2)||!gh_enemy_entry_model_has_registered_resource(m->b.model))return 0;
 const unsigned flags=half(p+0x3ac);
 return arena_motion_sample_flags(m,p,0x474,3,m->flags,3,flags)||
        arena_motion_sample_flags(m,p,0x4a4,3,m->flags,4,flags);
}

/* 233738's swing and the opening 21FD50 row can both retain
 * 16D4:400. Authenticate the issued motion and the actual room object
 * before 20A7D0 adds pressure, even on an eventual counter refund. */
static int room363_ordinary_strike(const gh_enemy_actor *enemy,const uint8_t *p,
    const gh_hitarea_object *body,const gh_title_player_view *player,int refunded)
{
 const unsigned state=word(p+0x2f4);
 if(!registered_player_take(enemy,body,player,0x202))return 0;
 const int kick=half(body->bytes+0x46)==0x12&&half(body->bytes+0x44)==10&&word(body->bytes+0x4c)==12;
 if(!kick&&!square_combo_packet(body))return 0;
 const gh_actor_model *model=&enemy->entry.initialize.model.model;
 const gh_actor_motion *motion=&enemy->motion.motion;
 const gh_om_object *weapon=gh_enemy_timers_room_weapon(&enemy->timers);
 if(!weapon||weapon!=gh_registered_em27_room363(model,NULL)||model->motion_owner!=motion||
    !(motion->sequence_time>=0&&motion->sequence_time<motion->motion.frames))return 0;
 const int retained=kick&&state==(refunded?0x01006900u:0x101u)&&word(p+0x17b4)==12&&
    word(p+0x17ac)==half(p+0x54a)+(refunded?0u:12u)&&word(p+0x17ac)<=half(p+0x548);
 if(refunded&&(!retained||!half(p+0x54a)))return 0;
 /* 233738 keeps both the wind-up and follow-through on the
  * registered swing. SEQ100 takes the amplified branch separately. */
 if(kick&&(state==0x14700||retained)&&(word(p+0x16d4)&~0x400u)==0x08000000u&&
    p[0x17c3]<=1&&motion->flags==2u*p[0x17c3]&&!(half(p+0x3ac)&~0x810u)&&
    registered_363_swing_sample(&enemy->entry,motion,p))return 1;
 if(kick&&!refunded&&p[0x17b8]==2&&p[0x17c3]<=1&&motion->flags==2u*p[0x17c3]&&
    word(p+0x16d4)==0x08000000&&word(p+0x17ac)<=half(p+0x548)){
    /* 253DE8 can take another kick before the stun timer runs out.
     * Keep checking the C1 pair which actually produced the interval. */
    if(word(p+0x17b4)==12&&isfinite(number(p+0x17cc))&&number(p+0x17cc)>0){
       if(state==0x10701&&card_behavior(p,0x04201082u)&&default_falling_sample(enemy,p))return 1;
       if(card_behavior(p,0x04200082u)&&owned_reaction_invocation_flags(enemy,2)){
          const unsigned seq=half(p+0x3ac);
          if((state==0x10d01||state==0x701)&&!p[0x436]&&(seq&8)&&
             arena_motion_sample_flags(motion,p,(seq&0x200)?0x7a4:0x7ac,10,motion->flags,1,seq))return 1;
          if((state==0x10101||state==0x701)&&
             front_recoil_pair_flags(motion,p,0x2e0,seq,motion->flags))return 1;
       }
    }
    if(((state==0x10701&&(word(p+0x16d0)&~0x800u)==0x04201002u)||
        (state==0x901&&(word(p+0x16d0)&~0x800u)==0x04200002u))&&default_falling_sample(enemy,p))return 1;
    if(default_held_ground_sample(enemy,p))return 1;
 }
 if(kick&&!refunded&&(state==0x51600||state==0x14700||state==0x701)&&
    room363_amplified_swing(model,state==0x701))return 1;
 /* 21FD50's second swing clears the amplified mask at sample
  * 17. Give12 can hit through sample 49 before SEQ10 opens. */
 if(kick&&(state==0x71600||retained)&&word(p+0x16d4)==0x08000000&&p[0x17c3]<=1&&
    motion->flags==2u*p[0x17c3]&&gh_registered_em27_room363_attack_motion(model)&&
    owned_reaction_invocation_flags(enemy,2)&&arena_motion_sample_flags(motion,p,0x4e0,2,motion->flags,3,0))return 1;
 if(kick&&(state==0x16c00||state==0x10500||retained)&&(word(p+0x16d0)&~0x400u)==0x04200002&&
    word(p+0x16d4)==0x08000000&&p[0x17c3]<=1&&motion->flags==2u*p[0x17c3]&&
    owned_reaction_invocation_flags(enemy,2)&&
    ((state!=0x10500&&arena_motion_sample_flags(motion,p,0x3e4,10,motion->flags,0,0))||
     (state!=0x16c00&&arena_motion_sample_flags(motion,p,0x454,10,motion->flags,0,0))))return 1;
 if(kick&&(state==0x10101||retained)&&(word(p+0x16d4)&~1u)==0x08000000&&
    word(p+0x17b4)==12&&p[0x17c3]<=1&&owned_reaction_invocation_flags(enemy,2)&&
    front_recoil_pair_flags(motion,p,0x2e0,half(p+0x3ac),2u*p[0x17c3]))return 1;
 if(kick&&(state==0x1010800||retained)&&word(p+0x16d4)==0x08000001)return p[0x17c3]<=1&&
    owned_reaction_invocation_flags(enemy,2)&&
    (arena_motion_sample_flags(motion,p,0xdc,5,motion->flags,0,0)||
     arena_motion_sample_flags(motion,p,0xe4,5,motion->flags,0,0));
 /* The attack bit is transient. The previous 4C0 certificate and
  * saved debit survive the timer pass up to the first Move. */
 if(kick)return (state==0x31600||retained)&&
    (word(p+0x16d4)==0x08000400||(retained&&word(p+0x16d4)==0x08000000))&&
    gh_om363_combo_motion_matches(model)&&
    (arena_motion_sample_pair(motion,p,0x4c0,0x4c4,5,motion->flags,0,0)||
     arena_motion_sample_pair(motion,p,0x4c0,0x4c8,5,motion->flags,0,0));
 if(state==0x10101)return word(p+0x16d4)==0x08000000&&p[0x17c3]<=1&&
    owned_reaction_invocation_flags(enemy,2)&&front_recoil_pair_flags(motion,p,0x2e0,half(p+0x3ac),2u*p[0x17c3]);
 if((state!=0x14700&&state!=0x31600)||word(p+0x16d4)!=0x08000400||(half(p+0x3ac)&~0x810u))return 0;
 return state==0x14700?registered_363_swing_sample(&enemy->entry,motion,p):
    motion->blend_frames==5&&gh_om363_combo_motion_matches(model);
}

/* 2338DC/233A80 and 21FD50 use the same OM363 attachment. The
 * interrupted swing retains 16D4:400 until the timer pass. Both swings
 * have three-frame blends and separate SEQ tables, unlike the combo. */
static int registered_em02_attack_sample(const gh_enemy_entry *entry,
    const gh_actor_motion *m,const uint8_t *p,unsigned action)
{
 if(word(p+0x16d4)!=0x08000400u)
    return word(p+0x16d4)==0x08000000u&&registered_combo_rows(entry,m,p,action);
 /* At the start of 21FD50's second strike 16D4:400 can still be
  * set. The issued 4CC pair and its blend, not that bit, identify
  * the interruption. Keep authenticating it through the post pass. */
 if((!action||action==0x51600u)&&registered_combo_rows(entry,m,p,0x51600))return 1;
 return (!action||action==0x14700u)&&registered_363_swing_sample(entry,m,p);
}

/* The room pickup uses the ordinary MD0 23387C swing rows.
 * A second kick can arrive on the 24DC38 recoil before it ends. */
static int registered_room363_interruption(const gh_enemy_actor *enemy,const uint8_t *p)
{
 const gh_enemy_entry *entry=&enemy->entry;
 const gh_actor_motion *m=&enemy->motion.motion;
 const unsigned state=word(p+0x2f4),prior=word(p+0x17ac),power=word(p+0x17b4);
 const int retained=(state==0x101||state==0x701)&&prior&&prior<=half(p+0x548)&&
    power==12&&half(p+0x54a)==(prior>power?prior-power:0);
 if(entry->initialize.model.occurrence||word(p+0x16d0)!=0x04200102)return 0;
 if(m->blend_frames==2){
    const unsigned flags=half(p+0x3ac);
    return (state==0x10101||retained)&&word(p+0x16d4)==0x08000000&&power==12&&
       (retained||(prior<=half(p+0x548)&&(prior==half(p+0x54a)+12u||
        (prior==half(p+0x54a)&&half(p+0x17ca)==10))))&&
       p[0x17c3]<=1&&registered_reaction_invocation(entry,m,2)&&
       gh_enemy_entry_model_has_registered_resource(m->b.model)&&
       m->sequence_time>=0&&m->sequence_time<m->motion.frames&&
       front_recoil_pair_flags(m,p,0x2e0,flags,2u*p[0x17c3]);
 }
 /* 23387C retains the issued swing through recovery, after the
  * temporary 16D4:400 bit clears. SEQ100 doubles the power and
  * does not belong to this ordinary Take. */
 return (state==0x14700||retained)&&(word(p+0x16d4)&~0x400u)==0x08000000&&
    !(half(p+0x3ac)&~0x810u)&&m->blend_frames==3&&
    registered_363_swing_sample(entry,m,p);
}

/* 20A4CC tests the live SEQ100 interval even while the outgoing
 * Give is active. 20A574 doubles Square power. 20D218 declines a counter
 * before its draw. The old clip is still bound when 20BD6C selects 0101. */
static int registered_em02_combo_square(const gh_enemy_actor *enemy,const uint8_t *p,
    uint16_t effect,unsigned rank,int committed)
{
 if(effect!=7||rank!=1||enemy->entry.request.dependency_kind!=0x202||
    enemy->entry.initialize.model.occurrence!=4||!enemy->timers.held||
    half(p+0x17ca)||!(half(p+0x3ac)&0x100u)||(half(p+0x3ac)&0x2cu)||
    (word(p+0x16d0)&~0x100u)!=0x04200002u||
    !(number(p+0x1734)<=0)||!(number(p+0x1740)<=0)||!(number(p+0x17cc)<=0)||
    !registered_default_contact_profile(enemy,p,effect,1)||
    !word(p+0x2f4)||!registered_em02_attack_sample(&enemy->entry,&enemy->motion.motion,p,word(p+0x2f4)))return 0;
 const unsigned damage=word(enemy->hitareas.units[0].bytes+0x4c)*2u;
 const unsigned hp=half(p+0x54a);
 return committed?(hp&&word(p+0x17ac)==hp+damage&&word(p+0x17b4)==damage):hp>damage;
}

/* 208F34 and 271810 run before the 24DA80 clip replacement. CORE01
 * and CORE121 see the new action while the original attack is bound. */
int gh_enemy_em02_combo_critical_post(const gh_actor_model *model)
{
 if(!gh_enemy_entry_model_is_default_counter(model)||!model->motion_owner||
    !model->external_borrowers||model->root.size<0x17d0)return 0;
 const gh_enemy_entry *e=model->enemy_entry;
 const uint8_t *p=model->root.bytes;
 const unsigned power=word(p+0x17b4);
 return e->request.dependency_kind==0x202&&e->initialize.model.occurrence==4&&
    !e->request.dependency_flags&&word(p+0x564)==0x202&&!word(p+0x6ec)&&
    word(p+0x2f4)==0x101&&half(p+0x17ca)==10&&(half(p+0x3ac)&0x100u)&&
    !(half(p+0x3ac)&0x2cu)&&(word(p+0x16d0)&~0x100u)==0x04200002u&&
    (power==6||power==8||power==12)&&half(p+0x54a)&&
    word(p+0x17ac)==half(p+0x54a)+power&&word(p+0x17ac)<=half(p+0x548)&&
    registered_em02_attack_sample(e,model->motion_owner,p,0);
}

static int registered_em02_combo_post(const gh_enemy_actor *enemy,const uint8_t *p,uint16_t effect)
{
 return effect==7&&enemy->timers.held&&registered_default_contact_profile(enemy,p,effect,1)&&
    word(p+0x17b4)==2u*word(enemy->hitareas.units[0].bytes+0x4c)&&
    gh_enemy_em02_combo_critical_post(&enemy->entry.initialize.model.model);
}

static int unarmed_md1_critical_sample(const gh_actor_model *model,int move)
{
 const gh_enemy_entry *entry=model->enemy_entry;
 const uint8_t *p=model->root.bytes;
 /* 20BFFC replaces the action with 0701. 271D5C and 253DE8
  * still see the interrupted swing's sampled SEQ100. 28FB88 clamps
  * the remaining HP, never the doubled Give power. */
 if(model->root.size<0x17b8||word(p+0x564)!=0x203||entry->request.dependency_kind!=0x203||
    entry->request.dependency_flags||entry->initialize.model.occurrence!=1||
    !gh_enemy_entry_model_has_registered_resource(model)||word(p+0x6ec)||
    word(p+0x2f4)!=0x701||word(p+0x17b4)!=24||
    word(p+0x16d4)!=(move?0x08000000u:0x08000400u))return 0;
 const unsigned saved=word(p+0x17ac),hp=half(p+0x54a),flags=half(p+0x3ac);
 const gh_actor_motion *m=model->motion_owner;
 if(!saved||saved>half(p+0x548)||hp!=(saved>24?saved-24:0)||!(flags&0x100u)||
    (!registered_reaction_invocation(entry,m,0)&&!registered_reaction_call(entry,m,0,0)))return 0;
 /* 260B30 sets +16D0:100000 when the enemy's own Give opens.
  * 271D5C can run on that same tick, before the boxes are retired. */
 const unsigned behavior=word(p+0x16d0);
 if(behavior!=0x04200002u&&(behavior!=0x04300002u||!(flags&3u))&&
    !side_pursuit_sample_owner(m,p))return 0;
 return unarmed_attack_sample(m,p,flags,1);
}

/* 20C2D4 replaces 4700 with 0301. Give12 instead selects 0701 for
 * an amplified combo interruption. At 271CF8..271D74 the receiver
 * still owns the interrupted C1 and the corresponding doubled loss.
 * No collision source is read again when 2CBA48 queues CORE01. */
int gh_enemy_em03_swing_critical_post(const gh_actor_model *model)
{
 if(!gh_enemy_entry_model_is_default_counter(model)||!model->motion_owner)return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 const uint8_t *p=model->root.bytes;
 if(unarmed_md1_critical_sample(model,0))return 1;
 if(!model->external_borrowers)return 0;
 return entry->request.dependency_kind==0x203&&!entry->request.dependency_flags&&
    entry->initialize.model.occurrence==1&&!entry->request.appearance&&
    (entry->request.flags&255u)==1&&word(p+0x1644)==entry->request.flags&&!word(p+0x6ec)&&
    !entry->b.init->heat[0x10]&&(int32_t)word(entry->b.init->enemies+0x514)<=0&&
    !(word((const uint8_t *)entry->b.work+0x590)&0x800u)&&
    half(p+0x17ca)==10&&half(p+0x54a)&&word(p+0x17ac)<=half(p+0x548)&&
    word(p+0x17ac)==half(p+0x54a)+word(p+0x17b4)&&
    ((word(p+0x2f4)==0x0301&&half(p+0x3ac)==0x900&&word(p+0x17b4)==20&&
      registered_em03_swing_sample(entry,model->motion_owner,p,0))||
     (word(p+0x2f4)==0x0701&&(half(p+0x3ac)&0x100u)&&word(p+0x17b4)==24&&
      (registered_em03_combo_sample(entry,model->motion_owner,p,0)||
       (half(p+0x3ac)==0x900&&registered_em03_swing_sample(entry,model->motion_owner,p,0)))));
}

/* 24DA80 uses the MD1 pair with the same 0/2 C1 calling convention.
 * SEQ10 is a Move decision marker, not a Take exclusion. The previous
 * hit can be either normal Give12 or Give19 before 20A524 overwrites 17AC. */
static int attached_front_sample(const gh_enemy_actor *enemy,const uint8_t *p,int from_walk)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 const uint32_t behavior=word(p+0x16d0);
 return ((behavior&~0x200u)==0x04200002u||(from_walk&&behavior==0x04000002u))&&word(p+0x16d4)==0x08000000u&&
    m->sequence_time>=0&&m->sequence_time<m->motion.frames&&owned_reaction_invocation(enemy)&&
    gh_enemy_entry_model_has_registered_resource(m->b.model)&&front_recoil_pair(m,p,0x784,half(p+0x3ac));
}

/* A retained Give12 can have less HP left than its damage. 20A524
 * stores that positive remainder and 28FB88 clamps the result to zero. */
static int attached_clamped_hit(const uint8_t *p)
{
 const unsigned saved=word(p+0x17ac);
 return !half(p+0x54a)&&saved&&saved<=12&&saved<=half(p+0x548)&&
    word(p+0x17b4)==12&&half(p+0x17ca)==10;
}

static int attached_previous_front_hit(const uint8_t *p)
{
 const unsigned hp=half(p+0x54a),saved=word(p+0x17ac),power=word(p+0x17b4);
 return hp&&saved<=half(p+0x548)&&(power==10||power==12)&&saved==hp+power;
}

enum attached19_result { ATTACHED19_INPUT, ATTACHED19_HIT, ATTACHED19_COUNTER, ATTACHED19_MOVE };
static int registered_em03_attached19(const gh_enemy_actor *enemy,const gh_title_player_view *player,
    enum attached19_result result)
{
 const gh_enemy_entry *entry=&enemy->entry;
 const uint8_t *p=entry->object.view.bytes;
 const gh_hitarea_object *body=&enemy->hitareas.units[0];
 const gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon(&enemy->timers);
 if(!held||entry->request.dependency_kind!=0x203||entry->request.dependency_flags||
    entry->initialize.model.occurrence!=1||entry->object.view.size<0x1944||
    word(p+0x564)!=0x203||half(p+0x2fe)!=0x202||word(p+0x214)!=0x4479c8||
    entry->object.view.original_vtable214!=0x4479c8||word(p+0x6ec)||
    !gh_registered_equipment_owner(entry,held,0x361)||!ordinary_counter_model(&entry->initialize.model.model)||
    enemy->timers.room_weapon_factory||enemy->timers.room_weapon_handle||enemy->timers.room_weapon_stage||
    p[0x17b9]||p[0x17ba]!=1||p[0x17bb]!=1||p[0x17bc]!=1||p[0x17bd]!=1||
    !registered_player_ledger(enemy,body,player)||player->size<0x600||
    word(player->bytes+0x2f4)!=0x00010b00u||word(player->bytes+0x5e8)!=37||
    word(body->bytes+0x44)!=0x0019000au||word(body->bytes+0x4c)!=10)return 0;
 const int swing=registered_em03_swing_sample(entry,&enemy->motion.motion,p,result==ATTACHED19_MOVE);
 if(result==ATTACHED19_MOVE&&(!swing||half(p+0x3ac)!=0x900||half(p+0x17ca)!=9||
    p[0x17b0]!=14||word(p+0x17ac)>half(p+0x548)))return 0;
 if(!swing&&!attached_front_sample(enemy,p,0))return 0;
 if(result==ATTACHED19_INPUT)return word(p+0x2f4)==(swing?0x14700u:0x10101u);
 const unsigned power=half(p+0x3ac)&0x100u?20u:10u;
 if(result==ATTACHED19_COUNTER)
    return power==10&&word(p+0x2f4)==0x7000&&half(p+0x54a)&&
        word(p+0x17ac)==half(p+0x54a)&&word(p+0x17b4)==power;
 return word(p+0x2f4)==(power==20?0x0301u:0x0101u)&&half(p+0x54a)&&
    word(p+0x17b4)==power&&word(p+0x17ac)==half(p+0x54a)+power;
}

/* 23C308 and 23D0F4 replace the selected row with 3E4/3E8 for
 * the held OM361. Both issue 2A8578 with start 0, blend 10 and t1=0. */
static int attached_recovery_action(uint32_t action)
{
 return action==0x00016b00u||action==0x00016c00u;
}

int gh_enemy_em03_swing_recoil_entry(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 return enemy&&registered_em03_attached19(enemy,player,ATTACHED19_MOVE);
}

/* The OM361 overrides at 213398, 213A58, 214110 and 214BA0
 * all select empty flag tracks. A sidestep with variant 2 draws its
 * side once at entry. Preserve the selected pair after Take commits. */
/* 23B094..23B240 binds the same 7C4/7C8 guard on the two MD1
 * variants. Equipment ownership is checked separately by each caller. */
static int registered_em03_guard_sample(const gh_enemy_actor *enemy,const uint8_t *p)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 return enemy->entry.request.object_kind==0x202&&enemy->entry.request.dependency_kind==0x203&&
    enemy->entry.initialize.model.occurrence==1&&p[0x1650]==enemy->entry.request.appearance&&
    gh_enemy_entry_model_has_registered_resource(m->b.model)&&isfinite(number(p+0x173c))&&
    m->sequence_time>=0&&m->sequence_time<m->motion.frames&&
    owned_reaction_invocation_flags(enemy,0)&&arena_motion_sample(m,p,0x7c4,3,0,0);
}

/* 211C08 can hand 05 back to the dispatcher while the last 44C sample
 * is still installed. 23C308 retains 3E4 during recovery. Validate the
 * actual issued pair even after 20CA90 has replaced the action bytes. */
static int attached_walk_interrupt(const gh_enemy_actor *enemy,const uint8_t *p)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 const uint32_t state=word(p+0x2f4),behavior=word(p+0x16d0);
 const int post=state==0x101||state==0x7000;
 const int walk=behavior==0x04000402u&&(post||state==0x500);
 const int recover=behavior==0x04008400u&&(post||attached_recovery_action(state));
 return (walk||recover)&&word(p+0x16d4)==0x08000000u&&
    enemy->entry.request.dependency_kind==0x203&&enemy->entry.initialize.model.occurrence==1&&
    m->sequence_time>=0&&m->sequence_time<m->motion.frames&&
    owned_reaction_invocation_flags(enemy,0)&&arena_motion_sample(m,p,walk?0x44c:0x3e4,10,0,0);
}

static int registered_em03_attached_sample(const gh_enemy_actor *enemy,const uint8_t *p,unsigned effect)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 if(!gh_enemy_timers_held_weapon(&enemy->timers)||
    !registered_default_contact_profile(enemy,p,effect,1)||
    !gh_enemy_entry_model_has_registered_resource(m->b.model)||
    word(p+0x16d4)!=0x08000000u||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
 const unsigned state=word(p+0x2f4);
 if(effect==0x12&&attached_walk_interrupt(enemy,p))return 1;
 if(effect==0x12&&p[0x17b8]==1&&default_held_ground_sample(enemy,p))return 1;
 if(effect==0x12&&(state==0x10701||state==0x901)&&(word(p+0x16d0)&~0x200u)==0x04201002u&&p[0x17b8]==1)
    return default_falling_sample(enemy,p);
 if(word(p+0x16d0)==0x04202402u)
    return effect==0x12&&registered_em03_guard_sample(enemy,p);
 const int post=state==0x0101u||(state==0x7000u&&effect==0x12);
 if(word(p+0x16d0)==0x04200402u){
    if(effect==0x12&&(post||attached_recovery_action(state))&&
       arena_motion_sample(m,p,0x3e4,10,0,0)&&owned_reaction_invocation_flags(enemy,0))return 1;
    static const struct {unsigned action,row;} moves[]={
        {0x00010500,0x454},{0x00010600,0x4b8},{0x00010700,0x45c},{0x01010700,0x45c},
        {0x00010900,0x464},{0x01010900,0x46c}
    };
    for(unsigned i=0;i<sizeof(moves)/sizeof(moves[0]);++i){
        const unsigned row=moves[i].row;
        if((post||state==moves[i].action||(state==0x02010900u&&(row==0x464||row==0x46c)))&&
           arena_motion_sample(m,p,row,10,0,0)&&owned_reaction_invocation_flags(enemy,0))return 1;
    }
    return 0;
 }
 if(effect==0x12&&(post||(state==0x701&&(half(p+0x3ac)&0x100u))||state==0x51600||state==0x71600)&&
    registered_em03_combo_sample(&enemy->entry,m,p,post||state==0x701?0:state))return 1;
 /* 431664 points at 20BBB0. Only 784/78C can supply this
  * interrupted front reaction to stun and impact after 20CA90. */
 if(state==0x0701u&&effect==0x12)return attached_clamped_hit(p)&&attached_front_sample(enemy,p,0);
 /* Keep the separately verified Heat activation on its clear interval. */
 return (post||state==0x00010101u)&&(effect==0x12||
    (word(p+0x16d0)==0x04200002u&&!half(p+0x3ac)))&&attached_front_sample(enemy,p,effect==0x12);
}

/* The first 21FD50 strike binds 4C0 with blend 5. The end marker
 * advances phase 3 to 4 before 20A178, while 222090 has yet to bind
 * 4CC. The timer pass can clear the attack bit after the debit. */
static int attached_combo_opening(const gh_enemy_actor *enemy,const uint8_t *p)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 const unsigned state=word(p+0x2f4),status=word(p+0x16d4);
 const int incoming=state==0x31600||state==0x41600;
 if(enemy->entry.request.dependency_kind!=0x203||word(p+0x16d0)!=0x04200002u||
    !gh_enemy_timers_held_weapon(&enemy->timers)||
    !registered_default_contact_profile(enemy,p,0x12,1)||
    !registered_reaction_invocation(&enemy->entry,m,2)||!gh_enemy_entry_model_has_registered_resource(m->b.model)||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames)||
    (status!=0x08000400u&&(incoming||status!=0x08000000u)))return 0;
 if(incoming){
    if(state==0x41600){
       if(p[0x436]!=1||number(p+0x430)!=m->motion.frames-1||
          m->sequence_time>number(p+0x430)||m->sequence_time<number(p+0x430)-1)return 0;
    }else if(p[0x436])return 0;
 }else{
    const unsigned hp=half(p+0x54a),prior=word(p+0x17ac);
    if((state!=0x101&&state!=0x7000)||!hp||prior>half(p+0x548)||word(p+0x17b4)!=12||
       prior!=hp+(state==0x101?12u:0u))return 0;
 }
 return arena_motion_sample_pair(m,p,0x4c0,0x4c4,5,m->flags,0,0)||
        arena_motion_sample_pair(m,p,0x4c0,0x4c8,5,m->flags,0,0);
}

int gh_enemy_em03_opening_counter(const gh_enemy_actor *enemy)
{
 if(!enemy||!enemy->entry.object.view.bytes||enemy->entry.object.view.size<=0x17ce)return 0;
 const uint8_t *p=enemy->entry.object.view.bytes;
 if(word(p+0x2f4)!=0x7000||word(p+0x16d4)!=0x08000000u)return 0;
 if(attached_combo_opening(enemy,p))return 1;
 /* 20D9A8..20D9F4 refunds the real Give12 and enters 7000 while
  * 233A80's attached 4A4 C1 still owns SEQ800. 43B534 dispatches
  * dep203 directly to 23E7F0: fixed 3AC/start2/blend2, no new draw. */
 const gh_actor_motion *m=&enemy->motion.motion;
 const unsigned hp=half(p+0x54a);
 return enemy->entry.request.dependency_kind==0x203&&enemy->entry.initialize.model.occurrence==1&&
    half(p+0x640)==enemy->entry.request.entry_number&&p[0x1650]==enemy->entry.request.appearance&&
    gh_enemy_timers_held_weapon(&enemy->timers)&&registered_default_contact_profile(enemy,p,0x12,1)&&
    hp&&hp<=half(p+0x548)&&word(p+0x17ac)==hp&&word(p+0x17b4)==12&&
    word(p+0x54c)==0x40000000u&&word(p+0x17c4)==UINT32_MAX&&!half(p+0x17c8)&&
    word(p+0x16d0)==0x04200002u&&half(p+0x3ac)==0x800&&!p[0x436]&&
    m->sequence_window==1.0f&&m->step_dt==1.0f&&number(p+0x430)==m->sequence_time+1.0f&&
    registered_em03_swing_sample(&enemy->entry,m,p,1)&&arena_motion_sample(m,p,0x4a4,3,4,0x800);
}

/* A later Give12 can reach the still-attached fatal 5E0/5E8 after
 * 17CA has ticked below ten. 20A524 replaces the positive lethal
 * receipt with zero; 20DA68 then declines recovery without drawing. */
static int attached_spent_fall_take(const gh_enemy_actor *enemy,const uint8_t *p)
{
 return !half(p+0x54a)&&word(p+0x2f4)==0x10701u&&half(p+0x3ac)==4&&
    word(p+0x16d0)==0x04201002u&&word(p+0x16d4)==0x08000000u&&
    word(p+0x17b4)==12&&word(p+0x17ac)<=12&&word(p+0x17ac)<=half(p+0x548)&&
    half(p+0x17ca)<=10&&p[0x17b8]==1&&
    registered_em03_attached_sample(enemy,p,0x12);
}

static int registered_em03_attached_triangle(const gh_enemy_actor *enemy,const uint8_t *p)
{
 if(enemy->motion.motion.blend_frames==5&&attached_combo_opening(enemy,p))return 1;
 /* An active 474/4A4 can publish SEQ900. 20A4CC doubles Give12 and
  * 20BF04 selects 0701. The dispatcher clears status 400 before Move. */
 const unsigned state=word(p+0x2f4);
 const int falling=state==0x701&&half(p+0x3ac)==0x900&&word(p+0x17b4)==24&&
    half(p+0x54a)&&word(p+0x17ac)==half(p+0x54a)+24u&&word(p+0x17ac)<=half(p+0x548);
 const int move=falling&&half(p+0x17ca)==9&&word(p+0x16d4)==0x08000000u;
 if(word(p+0x16d4)==0x08000400u&&enemy->motion.motion.blend_frames==2)
    return (state==0x51600||(falling&&half(p+0x17ca)==10))&&gh_enemy_timers_held_weapon(&enemy->timers)&&
       registered_default_contact_profile(enemy,p,0x12,1)&&
       registered_em03_combo_sample(&enemy->entry,&enemy->motion.motion,p,falling?0:state);
 if(word(p+0x16d4)==0x08000400u||(move&&enemy->motion.motion.blend_frames==3)){
    if(!gh_enemy_timers_held_weapon(&enemy->timers)||!registered_default_contact_profile(enemy,p,0x12,1)||
       !registered_em03_swing_sample(&enemy->entry,&enemy->motion.motion,p,move))return 0;
    if(half(p+0x3ac)&0x100u)return half(p+0x3ac)==0x900&&(state==0x14700||falling);
    if(word(p+0x2f4)==0x14700)return 1;
 }else{
    if(!registered_em03_attached_sample(enemy,p,0x12))return 0;
    /* 20B6BC can refund the fall contact before the dispatcher polls
     * the completed Take again. The old 5E0/5E8 still owns that sample. */
    if(state==0x901)return half(p+0x3ac)==4&&p[0x17c3]<=1&&
       half(p+0x54a)&&half(p+0x54a)<=half(p+0x548)&&word(p+0x17ac)==half(p+0x54a)&&
       word(p+0x17b4)==12&&default_falling_sample(enemy,p);
    if(word(p+0x16d0)==0x04202402u){
       const unsigned guard_state=word(p+0x2f4),hp=half(p+0x54a);
       if((guard_state&~0x01000000u)==0x16900u)return hp<=half(p+0x548);
       /* 20B1E8's expired branch still needs stun and impact. Both
        * outputs must carry the HP saved by this exact contact. */
       return guard_state==(number(p+0x173c)>0?0x01006900u:0x6f00u)&&hp>12&&hp<=half(p+0x548)&&
          word(p+0x17ac)==hp&&word(p+0x17b4)==12;
    }
    if((half(p+0x3ac)&8u)&&default_held_ground_sample(enemy,p)){
       const unsigned ground_state=word(p+0x2f4),hp=half(p+0x54a),power=word(p+0x17b4),prior=word(p+0x17ac);
       if(!hp||prior>half(p+0x548))return 0;
       if(ground_state==0x701||ground_state==0x1401)return power==12&&prior==hp+(ground_state==0x701?12u:0u);
    }
    if(word(p+0x2f4)==0x10701||word(p+0x2f4)==0x10d01){
       const unsigned hp=half(p+0x54a),power=word(p+0x17b4),prior=word(p+0x17ac);
       if(!hp&&word(p+0x2f4)==0x10701&&half(p+0x3ac)==4)
          return attached_clamped_hit(p)||attached_spent_fall_take(enemy,p);
       return hp&&prior<=half(p+0x548)&&(power==12||power==24)&&
          (prior==hp+power||(prior==hp&&half(p+0x17ca)==10));
    }
    if((word(p+0x2f4)==0x500||attached_recovery_action(word(p+0x2f4)))&&
       attached_walk_interrupt(enemy,p))return 1;
    if(word(p+0x2f4)==0x51600||word(p+0x2f4)==0x71600)return 1;
    if(half(p+0x3ac)&0x100u)return word(p+0x2f4)==0x701&&half(p+0x54a)&&
       word(p+0x17b4)==24&&word(p+0x17ac)==half(p+0x54a)+24u&&word(p+0x17ac)<=half(p+0x548);
    if(word(p+0x2f4)==0x0701)return attached_clamped_hit(p);
    if(p[0x2f6]==1)return word(p+0x16d0)==0x04200402u||word(p+0x17b4)==12||word(p+0x17b4)==10;
 }
 /* The D398 counter restores HP. Both committed results can be observed
  * again without re-running the prefix or advancing the generator. */
 if(!half(p+0x54a)||word(p+0x17b4)!=12)return 0;
 return (word(p+0x2f4)==0x0101u&&word(p+0x17ac)==half(p+0x54a)+12u)||
    (word(p+0x2f4)==0x7000u&&word(p+0x17ac)==half(p+0x54a));
}

/* 20B6BC restores HP on an interrupted 5E0/5E8 or 7A4/7AC. */
int gh_enemy_em03_attached_rise_flip(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 if(!enemy||!player||!enemy->entry.object.view.bytes||enemy->entry.object.view.size<=0x1866)return 0;
 const uint8_t *p=enemy->entry.object.view.bytes;
 return word(p+0x2f4)==0x1401&&word(p+0x54c)==0x40a00000u&&!p[0x1866]&&
    word(p+0x17c4)==UINT32_MAX&&!half(p+0x17c8)&&number(p+0x17cc)<=0&&
    registered_player_ledger(enemy,&enemy->hitareas.units[0],player)&&
    default_held_ground_sample(enemy,p)&&registered_em03_attached_triangle(enemy,p);
}

/* 2090C4 ticks both timers after the hit and before the first
 * 24C0F0 call. The retained Take must still name the actual player. */
int gh_enemy_em03_combo_knockdown(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 if(!enemy||!player||!enemy->entry.object.view.bytes||enemy->entry.object.view.size<=0x17cb||
    enemy->entry.request.dependency_kind!=0x203||enemy->entry.initialize.model.occurrence!=1)return 0;
 const uint8_t *p=enemy->entry.object.view.bytes;
 const gh_title_player_view *source=NULL;
 if(word(p+0x2f4)!=0x701||half(p+0x17ca)!=9||p[0x17b0]!=14||
    gh_hitarea_object_last_hit_actor(&enemy->hitareas.units[0],&source)||source!=player)return 0;
 if(half(p+0x54a)){
    const unsigned power=word(p+0x17b4);
    return (power==24||(power==12&&default_held_ground_sample(enemy,p)))&&
       registered_em03_attached_triangle(enemy,p);
 }
 /* 20BBB0 also reaches this Move on a lethal 24DA80 retake. Keep
  * attached_clamped_hit's pre-timer (10) witness exclusive to Take. */
 const unsigned prior=word(p+0x17ac);
 return prior&&prior<=12&&prior<=half(p+0x548)&&word(p+0x17b4)==12&&
    gh_enemy_timers_held_weapon(&enemy->timers)&&registered_default_contact_profile(enemy,p,0x12,1)&&
    attached_front_sample(enemy,p,0);
}

/* 20CEE8 and 214DE0 observe the same completed approach sample.
 * Validate its flags before the action changes and on entry to evade. */
int gh_enemy_em00_approach_counter_sample(const gh_enemy_actor *enemy,const uint8_t *p)
{
    if(!enemy||!p||p!=enemy->entry.object.view.bytes||!r100_stamp8(enemy,p)||
       word(p+0x16c4)!=3||!ordinary_square_sequence(p))return 0;
    const gh_actor_motion *m=&enemy->motion.motion;
    const unsigned action=word(p+0x2f4);
    /* 20CEE8 replaces the action with 0A00 before the next Move.
     * The completed call still names the attack or the grab windup. */
    if(!(m->sequence_time>=0&&m->sequence_time<m->motion.frames)||
       !owned_reaction_invocation(enemy))return 0;
    /* 211F1C's idle pair supplies both 010000 and the first 1500
     * before the next C1. 23C6A4 retains its own issued 6C pair. */
    if(word(p+0x16d0)==0x24200602u){
        if(word(p+0x16d4)!=0x08000000u||m->flags)return 0;
        return ((action==0x10000u||action==0x1500u||action==0xa00u)&&arena_motion_sample(m,p,0x98,10,0,0))||
            ((action==0x16c00u||action==0xa00u)&&default_6c_sample(m,p));
    }
    if(word(p+0x16d0)!=0x24200202u)return 0;
    if((action==0x14b00u||action==0xa00u)&&md0_grab_windup(m,p))return 1;
    return (action==0x11500u||action==0xa00u)&&
        md0_attack_sample(m,p,0x11500u,0,half(p+0x3ac));
}

/* 20CD00 consumes the completed MD0 attack interval. It checks
 * the same ordinary SEQ mask before the Heat and normal branches.
 * The attack row, trigger list and invocation all belong to this MD0. */
static int em00_square_attack_sample(const gh_actor_motion *m,const uint8_t *p,int retained)
{
 const unsigned flags=half(p+0x3ac);
 return (retained||word(p+0x2f4)==0x11500u)&&word(p+0x16d0)==0x04200002u&&
    word(p+0x16d4)==0x08000400u&&!m->flags&&!(flags&~0x8c0u)&&
    m->sequence_time>=0&&m->sequence_time<m->motion.frames&&
    md0_attack_sample(m,p,0x11500u,0,flags);
}

/* 21A538 binds 144. Use the completed sample on either side of
 * SEQ100, leaving the overlapping Give and double-damage interval
 * to its own handler. */
/* 24DD3C selects one of two front reactions. Both have an empty SEQ
 * table. A later Give must still belong to the issued MOT/SEQ pair. */
static int md2_front_recoil_sample(const gh_actor_motion *m,const uint8_t *p)
{
 if(p[0x17c3]>1)return 0;
 const unsigned mirror=2u*p[0x17c3];
 return arena_motion_sample_flags(m,p,0x9d0,2,mirror,0,0)||
        arena_motion_sample_flags(m,p,0x9d8,2,mirror,0,0);
}

/* The same ordinary MD2 C1 remains active across 20A818's two cues.
 * Validate the last sampled +41C, allowing ADC's next +430 to wrap. */
static int r103_md2_ordinary_pressure_motion(const gh_enemy_entry *e,const gh_actor_motion *m)
{
 const gh_actor_model *model=&e->initialize.model.model;
 const uint8_t *p=e->object.view.bytes;
 if(!e->b.work||e->b.work->room!=0x103||e->request.object_kind!=0x204||
    e->request.dependency_kind!=0x20a||e->initialize.model.occurrence!=2||
    (e->request.entry_number!=4&&e->request.entry_number!=5)||
    !gh_enemy_entry_model_has_registered_resource(model)||m!=model->motion_owner||
    !registered_reaction_invocation(e,m,2u)||e->object.view.size<0x17d0||
    word(p+0x564)!=0x20a||half(p+0x640)!=e->request.entry_number||
    word(p+0x16c4)!=2||
    p[0x17b9]||p[0x17ba]||p[0x17bb]!=1||p[0x17bc]||p[0x17bd]!=1||
    !isfinite(number(p+0x17cc))||!isfinite(number(p+0x173c))||
    !isfinite(number(p+0x1734))||number(p+0x1734)>0||
    !isfinite(number(p+0x1740))||number(p+0x1740)>0||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
 const uint32_t action=word(p+0x2f4),behavior=word(p+0x16d0),status=word(p+0x16d4);
 const unsigned flags=half(p+0x3ac);
 /* 21CD78/21D6C4 issue these own rank-three pairs. 20A818 accepts
  * active intervals. Only SEQ100 doubles the retained Give. Verify
  * the authored mask at the completed sample before +430 advances. */
 if(action==0x11500u&&behavior==0x04200002u&&status==0x08000400u&&
    number(p+0x17cc)<=0&&!(flags&0x100u)&&p[0x17c3]<=1)
  return arena_motion_sample_flags(m,p,0x8cc,10,2u*p[0x17c3],5,flags)||
         arena_motion_sample_flags(m,p,0x8e4,10,2u*p[0x17c3],7,flags);
 if(status!=0x08000000u||flags)return 0;
 /* 28ED28 may activate stun while the previous 24DD3C front
  * recoil remains bound. 26F1D8 declines its later counter before MT. */
 if(action==0x10101u&&((behavior==0x04200002u&&number(p+0x17cc)<=0)||
    (behavior==0x04200082u&&number(p+0x17cc)>0)))
  return md2_front_recoil_sample(m,p);
 if((action==0x16900u||action==0x1016900u)&&behavior==0x04202402u&&number(p+0x17cc)<=0)
  return arena_motion_sample(m,p,0xb74,3,0,0);
 return action==0x10f01u&&behavior==0x04200082u&&number(p+0x17cc)>0&&
  arena_motion_sample(m,p,0xadc,3,0,0);
}

static int r103_md2_ordinary_pressure_sample(const gh_enemy_actor *enemy,
 const gh_hitarea_object *body,const gh_title_player_view *player)
{
 const uint8_t *p=enemy->entry.object.view.bytes;
 if(!registered_r103_md2_take_owner(enemy,body,player)||
    half(body->bytes+0x46)!=0x12||half(body->bytes+0x44)!=10||word(body->bytes+0x4c)!=12||
    !r103_md2_ordinary_pressure_motion(&enemy->entry,&enemy->motion.motion)||
    !isfinite(number(p+0x760))||!isfinite(number(p+0x5a8))||
    !isfinite(number(p+0x104))||!isfinite(number(player->bytes+0x104))||
    !enemy->entry.object.view.alias_f0||!player->alias_f0)return 0;
 float from[3],to[3];memcpy(from,enemy->entry.object.view.alias_f0,sizeof(from));
 memcpy(to,player->alias_f0,sizeof(to));
 for(unsigned i=0;i<3;i++)if(!isfinite(from[i])||!isfinite(to[i]))return 0;
 return 1;
}

/* Only fresh direct F7/14 PCM needs this producer state. Once accepted,
 * queued PCM retains its resource birth witness independently of new AI. */
int gh_enemy_r103_md2_pressure_voice(const gh_actor_model *model)
{
 if(!gh_enemy_entry_model_is_registered(model)||!model->motion_owner)return 0;
 const gh_enemy_entry *e=model->enemy_entry;const uint8_t *p=model->root.bytes;
 if(!r103_md2_ordinary_pressure_motion(e,model->motion_owner)||
    (int32_t)word(p+0x16e8)<=200||word(p+0x54c)!=0x40400000u||
    word(p+0x424)||word(p+0x17b4)!=12||!word(p+0x17ac)||word(p+0x17ac)>half(p+0x548))return 0;
 return half(p+0x54a)==(word(p+0x17ac)>12?word(p+0x17ac)-12u:0u);
}

static int em00_heat_swing_sample(const gh_actor_motion *m,const uint8_t *p)
{
 const unsigned flags=half(p+0x3ac);
 return (flags==0x840||flags==0x40||flags==0x50)&&
    arena_motion_sample(m,p,0x144,10,5,flags);
}

/* 20CD00 and 20D398 see the same published body and completed motion
 * sample. With Heat active and 16D4 bit26 clear, both return before
 * their optional rolls. The earlier 20CAC8 draw still belongs to Take. */
static int em00_heat_sample(const gh_enemy_actor *enemy,const uint8_t *p,uint16_t effect,int incoming)
{
 const gh_hitarea_object *body=&enemy->hitareas.units[0];
 const gh_title_player_view *player=NULL;
 const gh_actor_motion *m=&enemy->motion.motion;
 if(p!=enemy->entry.object.view.bytes||enemy->entry.request.dependency_kind!=0x200||
    !registered_default_heat_owner(enemy)||!owned_reaction_invocation(enemy)||
    gh_hitarea_object_last_hit_actor(body,&player)||!registered_player_take_mode(enemy,body,player,0x202,1)||
    !(word(player->bytes+0x15f4)&0x10u)||half(body->bytes+0x46)!=effect||p[0x622]||
    p[0x17b9]!=1||p[0x17ba]!=1||p[0x17bb]!=1||p[0x17bc]!=1||p[0x17bd]!=1||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
 const unsigned power=word(body->bytes+0x4c),program=half(body->bytes+0x44);
 const unsigned behavior=word(p+0x16d0),action=word(p+0x2f4);
 /* 208F34 still sees the issued swing after Take changes the state. */
 const int retained=!incoming&&(action==1||action==2)&&enemy->entry.b.work->room==0x105;
 const int attack=effect==7&&em00_square_attack_sample(m,p,retained);
 const int grab=effect==7&&(action==0x14b00u||retained)&&behavior==0x04200002u&&
    word(p+0x16d4)==0x08000400u&&md0_grab_windup(m,p);
 /* 20A574 doubles the incoming power first. The independent Heat
  * multiplier at 28FCD8 changes HP loss, not the stored attack power. */
 if(effect==0x12&&word(p+0x16d4)==0x08000400u&&power==12&&program==10&&
    ((behavior==0x04200002u&&em00_heat_critical_swing(m,p))||
     (half(p+0x3ac)==0x900&&side_md0_short_sample(m,p)))){
    const uint32_t hp=half(p+0x54a),prior=word(p+0x17ac);
    if(action==0x11500u)return hp&&hp<=half(p+0x548);
    return action==0x701u&&hp&&word(p+0x17b4)==24&&prior==hp+48&&prior<=half(p+0x548);
 }
 /* The far attack clears its action before Move issues the next clip.
  * 20A178 still reads SEQ10 and 28FCD8 doubles the HP loss only. */
 const int finished=effect==0x12&&behavior==0x04200002u&&word(p+0x16d4)==0x08000400u&&
    p[0x436]==1&&m->sequence_time==m->motion.frames-1&&number(p+0x430)==m->sequence_time&&
    (arena_motion_sample(m,p,0x18c,10,4,0x10)||arena_motion_sample(m,p,0x19c,10,5,0x10));
 const int side=effect==0x12&&side_pursuit_sample_owner(m,p)&&
    gh_actor_motion_registered_md0_wave_counter(&m->b);
 const unsigned mask=half(p+0x3ac);
 const int side_swing=side&&!(mask&0x12cu)&&side_md0_short_sample(m,p);
 const int swing=effect==0x12&&word(p+0x16d4)==0x08000400u&&
    (side_swing||(behavior==0x04200002u&&(em00_heat_swing_sample(m,p)||
       (unarmed_street_fall(enemy,p,0x04200002u)&&!(half(p+0x3ac)&0x12cu)&&
        (arena_motion_sample_pair(m,p,0x1ac,0x1b4,10,0,4,half(p+0x3ac))||
         arena_motion_sample_pair(m,p,0x12c,0x134,10,0,5,half(p+0x3ac)))))));
 if(!attack&&!grab&&!swing&&!finished&&word(p+0x16d4)!=0x08000000u)return 0;
 const int idle=behavior==0x04200402u&&arena_motion_sample(m,p,0x98,10,0,0);
 const unsigned hp=half(p+0x54a),prior=word(p+0x17ac);
 if(effect==7){
    /* 24C3C8 binds one of the two short front reactions. The next
     * strike can arrive with that C1 still live. */
    const int recoil=behavior==0x04200002u&&
        (arena_motion_sample(m,p,0x2d0,2,0,0)||arena_motion_sample(m,p,0x2d8,2,0,0));
    if(!(((power==3||power==4)&&program==100)||(power==6&&program==10)))return 0;
    /* Before 20A4CC the ledger belongs to the pulse or preceding
     * punch. Retain the same idle, flinch, swing or grab sample after
     * 20BB80 replaces the action and skips the live rolls on zero HP. */
    const int passive=(idle&&action==0x10000u)||(recoil&&action==0x10001u);
    const int sampled=passive||attack||grab||(retained&&(idle||recoil));
    if(incoming)return sampled&&hp&&hp<=half(p+0x548);
    if(word(p+0x17b4)!=power||!prior||prior>half(p+0x548))return 0;
    if(action==2)return (recoil||sampled)&&!hp&&prior<=power*2;
    return sampled&&(hp?prior==hp+power*2:!retained&&prior<=power*2);
 }
 if(effect!=0x12||power!=12||program!=10)return 0;
 /* 20A524 replaces the pre-lethal HP with zero on a grounded
  * follow-up. 20B630 still consumes a draw before 20B6A0 declines. */
 if(!hp&&(behavior==0x04200002u||side)&&half(p+0x3ac)==0x208&&p[0x17c3]<=1&&
    word(p+0x17b4)==12&&prior<=24&&prior<=half(p+0x548)&&
    default_landed_sample_flags(m,p,2u*p[0x17c3]))
    return action==0x10102u||(action==0x701u&&!prior);
 /* 26EC60 and 2311A8 share this Heat Give12. Until the next bind
  * the leader retains 1B8 and the recipient its own 1C0. */
 if(side&&word(p+0x16d4)==0x08000000u){
    const unsigned flags=half(p+0x3ac);
    const int partner=m->motion.frames==51&&arena_motion_sample_flags(m,p,0x1c0,10,m->flags,0,0);
    const int leader=(flags==0||flags==0x10)&&arena_motion_sample_flags(m,p,0x1b8,5,m->flags,6,flags);
    const int recovery=front_recoil_pair_flags(m,p,0x2e0,0x10,m->flags);
    if(partner||leader||recovery){
        if(action==(partner?0x16500u:leader?0x14200u:0x1000a00u)||(recovery&&action==0x10101u))return hp&&hp<=half(p+0x548);
        if(recovery&&action==0x701u&&!hp)return prior&&prior<=24u&&prior<=half(p+0x548)&&word(p+0x17b4)==12;
        return action==0x101u&&hp&&prior==hp+24u&&prior<=half(p+0x548)&&word(p+0x17b4)==12;
    }
 }
 const int recoil=behavior==0x04200002u&&front_recoil_sample(m,p,0x10);
 if(finished&&!action)return hp&&hp<=half(p+0x548);
 if((idle&&action==0x10000u)||(recoil&&action==0x10101u)||(swing&&action==0x11500u))return 1;
 if((!idle&&!recoil&&!swing&&!finished)||word(p+0x17b4)!=12)return 0;
 if(action==0x101u)return hp&&prior==hp+24;
 return recoil&&action==0x701u&&!hp&&prior&&prior<=24&&prior<=half(p+0x548);
}

static int em00_heat_contact(const gh_enemy_actor *enemy,const uint8_t *p,uint16_t effect)
{
 return em00_heat_sample(enemy,p,effect,0);
}

/* 211F1C binds 98/9C throughout EM00 idle. The empty SEQ interval
 * table and the clear prefix of 21A654's 1AC both reach 20CE78 for
 * Give07. Check the completed sample, not the advanced +430 cursor. */
static int registered_em00_square_probe(const gh_enemy_actor *enemy,const uint8_t *p,
    uint16_t effect,uint32_t action,uint32_t behavior,uint32_t status)
{
    const int idle=(action==0x10000u||action==0x30000u)&&behavior==0x04200402u&&status==0x08000000u;
    const int close=action==0x00011500u&&behavior==0x04200002u&&status==0x08000400u;
    const int grab=action==0x00014b00u&&behavior==0x04200002u&&status==0x08000400u;
    /* 235670 retains the authored 50C during its clear post-catch window.
     * The regular R103 MD0 actor still reaches 20CE78 by dependency200;
     * this is the same selector-one probe, not a new contact producer. */
    const int r103_grab_tail =
        enemy->entry.b.work && enemy->entry.b.work->room == 0x103 && action == 0x00014b00u &&
        behavior == 0x04200002u && status == 0x08000000u && p[0x2f6] == 1 && p[0x17c3] <= 1 &&
        !half(p + 0x3ac) && enemy->motion.motion.sequence_time >= 27 &&
        enemy->motion.motion.sequence_time < 44 && enemy->motion.motion.motion.frames == 61 &&
        arena_motion_sample_flags(&enemy->motion.motion, p, 0x50c, 10, 2u * p[0x17c3], 4, 0);
    /* 20CE78 sees the completed MD0 sample during the R100 approach.
     * Authenticate the bound clip and recompute its flag intervals. */
    const int advancing=(((action==0x11500u||action==0x14b00u)&&behavior==0x24200202u&&status==0x08000400u)||
        ((action==0x10000u||action==0x1500u||action==0x16c00u)&&behavior==0x24200602u&&status==0x08000000u))&&
        r100_stamp8(enemy,p)&&word(p+0x16c4)==3;
    const gh_actor_model *model=&enemy->entry.initialize.model.model;
    const gh_actor_motion *m=&enemy->motion.motion;
    if(effect==7&&enemy->entry.b.init&&enemy->entry.b.init->heat[0x10])
        return em00_heat_contact(enemy,p,effect);
    /* 20CE34 reaches20CE78 for dependency200, not the DAT holder kind.
     * R103's native204/MD0 opening actors use the same 20CE78 selector1
     * rank2 probe. ordinary_counter_model already authenticates that
     * registered request/occurrence domain for the preceding Take; retain
     * the exact published contact, completed C1 and sample checks here. */
    if((!idle&&!close&&!grab&&!advancing&&!r103_grab_tail)||!registered_em00_square(enemy,p,effect)||
       !ordinary_counter_model(model)||!gh_enemy_entry_model_has_registered_resource(model)||
       !owned_reaction_invocation(enemy)||!(m->sequence_time>=0))return 0;
    if(r103_grab_tail)return 1;
    if(advancing)return gh_enemy_em00_approach_counter_sample(enemy,p);
    /* 234DE0/235670 issues the same MD0 50C at start0/blend10.
     * Give07 reaches 20CE78 during its clear and SEQ800 windup.
     * Preserve the issued mirror and reject the critical catch interval. */
    if(grab)return p[0x17c3]<=1&&m->flags==2u*p[0x17c3]&&md0_grab_windup(m,p);
    /* Turning still owns B0/B4. The 144 swing can publish SEQ10
     * alongside 40 after the active Give, before changing state. */
    if(idle)return m->sequence_time<m->motion.frames&&arena_motion_sample(m,p,action==0x30000u?0xb0:0x98,10,0,0);
    if(half(p+0x3ac)==0x50)return !m->flags&&m->sequence_time<m->motion.frames&&
        arena_motion_sample(m,p,0x144,10,5,0x50);
    return em00_square_attack_sample(m,p,0);
}

/* 24DA80's MD0 0101 recovery retains the 2E0/2E8 sample until
 * the next Move. Unlike activation Give2A, Give12 reaches 28FCB0
 * with t0 zero. The unscaled power remains in 17B4. */
static int registered_em00_heat_triangle(const gh_enemy_actor *enemy,const uint8_t *p)
{
 return em00_heat_contact(enemy,p,0x12);
}

/* Check each registered EM04 MD2 reaction against the actual motion
 * invocation and the published Take, independently of the current skill. */
static unsigned registered_r103_md2_reaction_take(const gh_enemy_actor *enemy,
 const gh_hitarea_object *body,const gh_title_player_view *player,unsigned rank)
{
 /* At rank three the grounded path adds a second 20B630 draw.
  * The airborne SEQ4 path still uses only 20DA18. Both need a sampled clip. */
 if(!rank||rank>5||!enemy||!enemy->entry.object.view.bytes)return 0;
 const gh_enemy_entry *entry=&enemy->entry;const uint8_t *p=entry->object.view.bytes;
 const gh_actor_motion *m=&enemy->motion.motion;
 const gh_object_view *r=&entry->resource;
 const uint32_t action=word(p+0x2f4),behavior=word(p+0x16d0);
 const unsigned flags=half(p+0x3ac);
 /* A later Triangle reaches the spent B44. Keep rank 5
  * limited to its actual zero-HP/zero-saved ledger and its released C1.
  * 20B65C still draws twice before 20B6A4 declines recovery. */
 if(rank>3&&(rank!=5||action!=0x10102u||half(p+0x54a)||word(p+0x17ac)||
    word(p+0x17b4)!=12||behavior!=0x04200002u||flags!=0x208||p[0x17c3]||
    !isfinite(number(p+0x17cc))||m->motion.frames!=61||p[0x436]||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames)||
    m->sequence_window!=1||m->step_dt!=1))return 0;
 if(rank==3&&action!=0x10102&&
    (action!=0x10701||(flags!=4&&flags!=0x218)||!arena_motion_sample(m,p,0xabc,5,3,flags)))return 0;
 size_t row;unsigned blend,reaction;
 if(rank==1&&action==0x00071900u&&flags==8&&behavior==0x04200002u){
    row=0x9a8;blend=2;reaction=R103_MD2_SLIDE_GROUND;
 }else if(rank==2&&action==0x00011401u&&flags==0x10&&behavior==0x04200002u){
    if(p[0x17c3]>1||p[0x1650]!=entry->request.appearance)return 0;
    row=0;blend=3;reaction=R103_MD2_FLIP;
 } else if (action == 0x00014b00u && behavior == 0x04a00002u &&
            (!flags ||
             (flags == 0x800u && arena_motion_sample_flags(m, p, 0xc5c, 10, m->flags, 4, 0x800u)))) {
   /* The authored C5C interval11..26 carries800 before100 begins.
     * It does not cancel the live800000 brace:20B390/20B3B4 still
     * reaches26A338, retaining this4B C1 and the real paid Square. */
   /* 234D30's C5C grab retains 800000 before the trigger. 20AF20
     * bypasses the block timer and 20B3B4 keeps Move via 26A338. */
   row = 0xc5c;
   blend = 10;
   reaction = R103_MD2_BRACED;
 } else if (action == 0x00010102u && !half(p + 0x54a)) {
   /* 25EE6C selects the MD2 death pair by SEQ200. 25F07C binds
     * start0/blend5 with release. 268508 keeps the EST bit while
     * +17CC is positive. It does not change 20B528's SEQ8 test. */
   float stun;
   memcpy(&stun, p + 0x17cc, 4);
   if ((behavior != 0x04200002u && !(behavior == 0x04200082u && isfinite(stun) && stun > 0)) ||
       (flags != 8 && flags != 0x208))
     return 0;
   row = flags == 0x208 ? 0xb44 : 0xb3c;
   blend = 5;
   reaction = MD2_LANDED;
 } else if (action == 0x00010d01u && behavior == 0x04200082u) {
   /* 20B528 tests SEQ8. Dep20A dispatches through 430FC8 to 20B630
     * for both ranks. Only the B04/B14 rows retain bit 200. */
   if (p[0x17c3] || (flags != 8 && flags != 0x208))
     return 0;
   row = 0;
   blend = 10;
   reaction = MD2_GETUP;
 } else if (action == 0x00010701u && ((flags == 4 && behavior == 0x04201002u) ||
                                      (flags == 0x218 && (behavior & ~0x80u) == 0x04201002u))) {
   /* A repeated knockdown can retain the get-up bit. 20B528 tests
     * SEQ8 and 20B630 uses saved HP even if the latest hit was lethal. */
   /* 253E14 sets bit1000. Dep20A selects 253F14 (ABC/AC0), then
     * 254028 starts at zero with blend5. 42EAC0 selects 206588. */
   if (p[0x17c3] || p[0x17b8] != 1)
     return 0;
   /* 20B528 tests bit 8 before 20B960 tests bit 4. The same bound
     * 0701 has landed at SEQ218 and uses the 20B630 grounded probe. */
   row = 0xabc;
   blend = 5;
   reaction = flags == 4 ? R103_MD2_FALL : MD2_GROUNDED_FALL;
 } else
   return 0;
 const int grab=reaction==R103_MD2_BRACED;
 if(!registered_r103_md2_take_owner(enemy,body,player)||
    word(p+0x16d4)!=(grab?0x08000400u:0x08000000u)||
    m->blend_frames!=blend||m->flags!=((grab||reaction==R103_MD2_FLIP)&&p[0x17c3]?2:0))return 0;
 if(reaction==R103_MD2_FLIP)
    return half(body->bytes+0x46)==7&&half(body->bytes+0x44)==100&&
        word(body->bytes+0x4c)==4&&gh_actor_motion_arena_md2_flip_sample(m,p)?reaction:0;
 if(reaction==MD2_GETUP){
    row=md2_getup_row(enemy);
    if(!row||flags!=(row==0xb0c?8u:0x208u))return 0;
 }else if(reaction==MD2_LANDED){
    if(!arena_motion_sample(m,p,row,blend,1,flags))return 0;
 }else if(r->file_extent<row+8||m->motion.offset!=word(r->bytes+row)||
    m->sequence_offset!=word(r->bytes+row+4))return 0;
 if(grab)return square_combo_packet(body)?reaction:0;
 if(half(body->bytes+0x46)!=0x12||word(body->bytes+0x4c)!=12||half(body->bytes+0x44)!=10)return 0;
 return reaction;
}

/* The older lethal pose arm retains its original placement qualification.
 * Shared amplified handling uses the registered resource/Take certificate. */
static int r102_em0a_player_contact(const gh_enemy_actor *enemy,
    const gh_hitarea_object *body,const gh_title_player_view *player)
{
    return (half(body->bytes+0x46)==7?registered_md2_combo_contact(enemy,body,player):
        registered_md2_player_contact(enemy,body,player))&&
        r102_stamp2(enemy,enemy->entry.object.view.bytes)&&
        enemy->entry.request.entry_number==2&&enemy->entry.request.appearance==5;
}

/* 25EE1C..60 selects one of two ordinary death clips on each side.
 * 20B610 sends dependencies below 204 to the same roll as 20A. */
/* 25EDF4 chooses a facing pair from SEQ200, then consumes one MT
 * draw for the row. Check the issued row, never repeat the choice. */
static int default_landed_sample_flags(const gh_actor_motion *m,const uint8_t *p,unsigned call_flags)
{
 const unsigned flags=half(p+0x3ac);
 if((flags!=8&&flags!=0x208)||!(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
 const size_t row=flags==8?0x370:0x380;
 return arena_motion_sample_flags(m,p,row,5,call_flags,1,flags)||
    arena_motion_sample_flags(m,p,row+8,5,call_flags,1,flags);
}

static int default_landed_sample(const gh_actor_motion *m,const uint8_t *p)
{
 return default_landed_sample_flags(m,p,0);
}

/* 20A524 snapshots zero on a second kick. The outgoing fall can
 * still own SEQ218 on the very first 0102 tick. After C1 installs
 * 380/388, the same SEQ8 branch uses the landed SEQ208 instead. */
static int arena_landed_kick(const gh_enemy_actor *enemy,const uint8_t *p,const gh_title_player_view *player,int move)
{
 const gh_enemy_entry *e=&enemy->entry;
 const gh_actor_motion *m=&enemy->motion.motion;
 const int md0=e->request.dependency_kind==0x200;
 /* 25E630 may have released 361 before the first 380 retake.
  * The incoming hit can still hold the lethal HP. 20A524 will save
  * zero on this contact and its retries. */
 const int released=released_street_weapon(enemy);
 const int arena_md1=gh_actor_motion_registered_arena_deflect(&m->b);
 const int md1_ground=e->request.dependency_kind==0x203&&word(p+0x16d0)==0x04200002u&&
    (!word(p+0x17ac)||released||(e->b.work&&(e->b.work->room==0x102||
      /* The R105 placed MD1 can finish pursuit before 25EDF4.
       * Both 380 and 388 retain the pre-lethal HP until 20A524. */
      e->b.work->room==0x105||arena_md1)&&
      unarmed_fall(enemy,p,0x04200002u)))&&half(p+0x3ac)==0x208;
 const int md0_ground=md0&&half(p+0x3ac)==0x208&&
    (unarmed_street_fall(enemy,p,0x04200002u)||delayed_unarmed_pursuit(enemy,p,0x24200002u));
 /* The MD1 in 102 keeps behavior bit 100 throughout its 380 landing,
  * as in 105. Reject stale weapon stages before checking the issued pair. */
 const int unarmed_md1=e->request.dependency_kind==0x203&&half(p+0x3ac)==0x208&&
    unarmed_fall(enemy,p,0x04200102u);
 if(enemy->timers.loose&&!(released&&md1_ground))return 0;
 if(!e->b.work||(!md1_ground&&!md0_ground&&!unarmed_md1&&e->b.work->room!=0x105)||e->request.dependency_flags||
    word(p+0x564)!=e->request.dependency_kind||half(p+0x54a)||word(p+0x17b4)!=12||
    word(p+0x17ac)>(move?0u:12u)||word(p+0x17ac)>half(p+0x548)||word(p+0x6ec)||
    word(p+0x16d4)!=0x08000000u||p[0x17c3]>1||enemy->timers.held||
    gh_enemy_timers_room_weapon(&enemy->timers)||!gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model)||
    !registered_player_take(enemy,&enemy->hitareas.units[0],player,arena_md1?0x204:0x202)||
    !owned_reaction_invocation(enemy))return 0;
 if(md0){
    if(!e->request.entry_number||!gh_actor_motion_registered_md0_wave_counter(&m->b))return 0;
 }else if(e->request.dependency_kind!=0x203||e->initialize.model.occurrence!=1)return 0;
 if(!md0&&half(p+0x3ac)==0x218)
    return word(p+0x2f4)==(move?0x701u:0x102u)&&word(p+0x16d0)==0x04201102u&&
        m->sequence_time>=0&&m->sequence_time<m->motion.frames&&
        arena_motion_sample_flags(m,p,p[0x17c3]?0x5e8:0x5e0,5,2u*p[0x17c3],3,0x218);
 return word(p+0x2f4)==(move?0x701u:0x10102u)&&(md1_ground||md0_ground||word(p+0x16d0)==(md0?0x24200102u:0x04200102u))&&
    half(p+0x3ac)==0x208&&default_landed_sample_flags(m,p,2u*p[0x17c3]);
}

static int rank_two_default_death_sample(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 const uint8_t *p=enemy->entry.object.view.bytes;
 const gh_actor_motion *m=&enemy->motion.motion;
 if(word(p+0x2f4)!=0x00010102u||
    half(p+0x54a)||word(p+0x16d0)!=0x04200002u||
    word(p+0x16d4)!=0x08000000u||!owned_reaction_invocation(enemy))return 0;
 if(r103_arena_punch_target(enemy,word(p+0x564)))return default_landed_sample(m,p);
 /* +17AC still holds the pre-lethal HP if no follow-up landed while
  * falling. A later zero-HP Take overwrites it with zero. Both reach
  * the 20B630 draw and neither can recover at 20B6A0. */
 const gh_enemy_entry *e=&enemy->entry;
 return e->b.work&&e->request.dependency_kind==0x200&&!e->request.dependency_flags&&
    !e->initialize.model.occurrence&&gh_enemy_entry_model_is_default_counter(&e->initialize.model.model)&&
    gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model)&&
    unarmed_fall(enemy,p,0x04200002u)&&
    word(p+0x17b4)==12&&word(p+0x17ac)<=12&&word(p+0x17ac)<=half(p+0x548)&&
    half(p+0x3ac)==0x208&&
    registered_player_ledger(enemy,&enemy->hitareas.units[0],player)&&
    p[0x17c3]<=1&&default_landed_sample_flags(m,p,2u*p[0x17c3]);
}

/* 224498 chooses 95C/964 at rank 3 with C0, start 0 and blend 3. Its
 * authored speed 1.4999977 and two intervals publish 9C1 through the
 * 17-frame charge. The end counter records completed loops. */
static int r103_md2_charge_sample(const gh_actor_model *model)
{
 if(!model||!model->root.bytes||model->root.size<0x17d0||!model->enemy_entry||
    !model->motion_owner||model->enemy_entry->request.object_kind!=0x204||
    !gh_effect_registered_em0a_charge_owner(model,&model->enemy_entry->object.view))return 0;
 const gh_enemy_entry *e=model->enemy_entry;
 const uint8_t *p=model->root.bytes;
 const gh_actor_motion *m=model->motion_owner;
 return p==e->object.view.bytes&&m->b.model==model&&
    !p[0x17b9]&&!p[0x17ba]&&p[0x17bb]==1&&!p[0x17bc]&&p[0x17bd]==1&&
    !p[0x17c3]&&!p[0x622]&&word(p+0x16d0)==0x04301002u&&word(p+0x16d4)==0x08000000u&&
    registered_reaction_call(e,m,0,0)&&m->motion.frames==17&&
    m->sequence_time>=0&&m->sequence_time<16&&word(p+0x3a8)==0x3fbfffedu&&
    m->sequence_window==number(p+0x3a8)&&m->step_dt==number(p+0x3a8)&&
    arena_motion_sample_pair(m,p,0x95c,0x964,3,0,2,0x9c1);
}

/* 271D5C and 271DF4 issue CORE 01 and 121 before 253DE8 binds ABC.
 * Validate the same C0 at birth. Pending voices retain their own owner. */
int gh_enemy_md2_charge_critical_post(const gh_actor_model *model)
{
 if(!r103_md2_charge_sample(model))return 0;
 const uint8_t *p=model->root.bytes;
 return word(p+0x2f4)==0x701u&&half(p+0x54a)&&word(p+0x17ac)==half(p+0x54a)+24u&&
    word(p+0x17ac)<=half(p+0x548)&&word(p+0x17b4)==24;
}

static int registered_r103_md2_charge_critical(const gh_enemy_actor *enemy,
 const gh_hitarea_object *body,const gh_title_player_view *player)
{
 const uint8_t *p=enemy->entry.object.view.bytes;
 return r103_arena_em0a(enemy,p)&&registered_player_take(enemy,body,player,0x204)&&
    half(body->bytes+0x46)==0x12&&half(body->bytes+0x44)==10&&word(body->bytes+0x4c)==12&&
    isfinite(number(p+0x17cc))&&number(p+0x17cc)<=0&&number(p+0x1734)<=0&&number(p+0x1740)<=0&&
    word(p+0x16e8)<=200&&enemy->motion.motion.b.model->motion_owner==&enemy->motion.motion&&
    r103_md2_charge_sample(enemy->motion.motion.b.model);
}

/* Both C5C and 930 overlap SEQ100 and SEQ800 before their first
 * attack interval. +430 can already point at SEQ901. Recheck the
 * completed C1 sample at +41C, including the row's own trigger. */
/* Forward45: own8F0 C1 and all four original intervals survive Take. */
static int r103_md2_forward45_square_sample(const gh_enemy_actor *enemy, const gh_hitarea_object *body,
                                            const gh_title_player_view *player, int after_timers)
{
  const uint8_t *p = enemy->entry.object.view.bytes;
  const gh_actor_motion *m = &enemy->motion.motion;
  if (!registered_r103_md2_take_owner(enemy, body, player) || half(body->bytes + 0x46) != 7 ||
      half(body->bytes + 0x44) != 100 || word(body->bytes + 0x4c) != 3 || word(p + 0x16d0) != 0x04200002u ||
      word(p + 0x16d4) != (after_timers ? 0x08000000u : 0x08000400u) || p[0x17c3] > 1 ||
      m->flags != 2u * p[0x17c3] || m->motion.frames != 51 || m->sequence_window != 1 || m->step_dt != 1 ||
      m->sequence_time < 17 || m->sequence_time > 22)
    return 0;
  const unsigned flags = half(p + 0x3ac);
  if ((flags != 0x900 && flags != 0x901) ||
      (!arena_motion_sample_pair(m, p, 0x8f0, 0x8f4, 10, m->flags, 4, flags) &&
       !arena_motion_sample_pair(m, p, 0x8f0, 0x8f8, 10, m->flags, 4, flags)))
    return 0;
  const uint8_t *seq = m->b.resource + m->sequence_offset, *track = seq + half(seq + 16);
  static const uint16_t first[] = {22, 17, 7, 46}, last[] = {23, 22, 22, 51};
  static const uint32_t mask[] = {1, 0x100, 0x800, 0x10};
  for (unsigned i = 0; i < 4; i++)
    if (half(track + 8 * i) != first[i] || half(track + 8 * i + 2) != last[i] ||
        word(track + 8 * i + 4) != mask[i])
      return 0;
  return 1;
}
static int r103_md2_forward45_square_paid(const gh_enemy_actor *enemy, const gh_hitarea_object *body,
                                          const gh_title_player_view *player, int after_timers)
{
  if (!r103_md2_forward45_square_sample(enemy, body, player, after_timers))
    return 0;
  const uint8_t *p = enemy->entry.object.view.bytes;
  const unsigned before = word(p + 0x17ac), hp = half(p + 0x54a);
  return before && before <= half(p + 0x548) && word(p + 0x17b4) == 6 &&
         hp == (before > 6 ? before - 6 : 0) && half(p + 0x17ca) == 10 && word(p + 0x54c) == 0x40400000u &&
         word(p + 0x17a4) >= 6 && word(p + 0x17a8) >= 6;
}
int gh_enemy_r103_md2_forward45_square_critical(const gh_enemy_actor *enemy,
                                                const gh_title_player_view *player)
{
  return enemy && enemy->entry.object.view.bytes && word(enemy->entry.object.view.bytes + 0x2f4) == 2 &&
         r103_md2_forward45_square_paid(enemy, &enemy->hitareas.units[0], player, 0);
}

static int registered_r103_md2_amplified_take(const gh_enemy_actor *enemy,
 const gh_hitarea_object *body,const gh_title_player_view *player,int after_timers)
{
 const uint8_t *p=enemy->entry.object.view.bytes;
 const gh_actor_motion *m=&enemy->motion.motion;
 if(word(p+0x16d4)!=(after_timers?0x08000000u:0x08000400u)||
    !registered_r103_md2_take_owner(enemy,body,player))return 0;
 if(r103_md2_forward45_square_sample(enemy,body,player,after_timers))return 1;
 const unsigned effect=half(body->bytes+0x46),power=word(body->bytes+0x4c),cue=half(body->bytes+0x44);
 if(effect==0x12&&power==12&&cue==10&&m->blend_frames==3){
    /* 231BB0 ->232090 issues 8FC with C1/blend3. Its original
     * critical interval spans 13..18, adding outgoing Give1 at 18. */
    const unsigned flags=half(p+0x3ac);
    return m->motion.frames==61&&m->sequence_window==1&&m->step_dt==1&&
        (flags==0x900||flags==0x901)&&
        arena_motion_sample(m,p,0x8fc,3,4,flags);
 }
 const size_t row=effect==0x12&&power==12&&cue==10?0xc5c:effect==7&&power==3&&cue==100?0x930:0;
 return arena_motion_sample(m,p,row,10,4,0x900);
}

static int md2_heat_strike_take(const gh_enemy_actor *enemy,const gh_hitarea_object *body,
 const gh_title_player_view *player)
{
 const int regular=enemy->entry.b.work&&enemy->entry.b.work->room==0x105&&
    enemy->entry.request.dependency_kind==0x20a&&!enemy->entry.request.dependency_flags&&
    registered_player_take_mode(enemy,body,player,0x202,1)&&
    gh_actor_motion_registered_em0a_resource(&enemy->motion.motion.b);
 if(!regular&&(!player||!enemy->entry.object.view.bytes||
    !registered_r103_md2_take_mode(enemy,body,player,2,1)))return 0;
 return (word(player->bytes+0x15f4)&0x10u)&&
    ((half(body->bytes+0x46)==0x12&&half(body->bytes+0x44)==10&&word(body->bytes+0x4c)==12)||
     square_combo_packet(body));
}

/* The original 100 bit can overlap an outgoing Give. Use the same
 * bound SEQ sample at 20A4CC and after the receiver changes state. */
static int md2_heat_critical_track(const gh_actor_motion *m,const uint8_t *p,int triangle,unsigned power)
{
 const unsigned flags=half(p+0x3ac);
 switch(flags){
 case 0x8900:
    return arena_motion_sample(m,p,0x8cc,10,5,flags)||arena_motion_sample(m,p,0x8e4,10,7,flags);
 case 0x4900:
    return arena_motion_sample(m,p,0x8e4,10,7,flags);
 case 0x8901:
    return triangle&&arena_motion_sample(m,p,0x8e4,10,7,flags);
 case 0x900:
    return triangle&&(arena_motion_sample(m,p,0x930,10,4,flags)||arena_motion_sample(m,p,0x93c,10,4,flags));
 case 0x901:
    return !triangle&&power==3&&arena_motion_sample(m,p,0x930,10,4,flags);
 default:return 0;
 }
}

static int md2_heat_critical_sample(const gh_actor_motion *m,const uint8_t *p,const uint8_t *give)
{
 return md2_heat_critical_track(m,p,half(give+0x46)==0x12,word(give+0x4c));
}

/* 20A4CC/20A574 test SEQ100 without a Heat condition. The same
 * registered 8E4/8E8 Give12 therefore retains 24 with Heat off as well.
 * Keep its canonical ordinary packet separate from the active Heat proof. */
static int r103_md2_ordinary_timed_critical(const gh_enemy_actor *enemy,
 const gh_hitarea_object *body,const gh_title_player_view *player)
{
 const uint8_t *p=enemy->entry.object.view.bytes;const gh_actor_motion *m=&enemy->motion.motion;
 const gh_object_view *r=&enemy->entry.resource;
 return registered_r103_md2_take_mode(enemy,body,player,0,0)&&
    half(body->bytes+0x46)==0x12&&half(body->bytes+0x44)==10&&word(body->bytes+0x4c)==12&&
    word(player->bytes+0x5e8)==29&&!p[0x17c3]&&m->motion.offset==word(r->bytes+0x8e4)&&
    m->sequence_offset==word(r->bytes+0x8e8)&&word(p+0x16d0)==0x04200002u&&
    word(p+0x16d4)==0x08000400u&&md2_heat_critical_sample(m,p,body->bytes);
}
/* 20A578 retains 24 in the Take. Active Heat doubles only the HP
 * debit at 28FB88. 271D5C and 271DF4 still see the interrupted C1. */
int gh_enemy_md2_heat_critical_post(const gh_actor_model *model)
{
 if(!model||!model->enemy_entry||!model->motion_owner||!model->root.bytes||
    model->root.size<0x17d0||model->enemy_entry->request.object_kind!=0x204||
    !gh_effect_registered_em0a_charge_owner(model,&model->enemy_entry->object.view))return 0;
 const gh_enemy_entry *e=model->enemy_entry;
 const gh_actor_motion *m=model->motion_owner;
 const uint8_t *p=model->root.bytes;
 const unsigned heat=e->b.init?e->b.init->heat[0x10]:2;
 return p==e->object.view.bytes&&heat<=1&&
    (heat||(m->motion.offset==word(e->resource.bytes+0x8e4)&&m->sequence_offset==word(e->resource.bytes+0x8e8)))&&
    word(p+0x2f4)==0x701u&&word(p+0x17b4)==24&&word(p+0x17ac)>0&&
    word(p+0x17ac)<=half(p+0x548)&&
    (half(p+0x54a)?word(p+0x17ac)==half(p+0x54a)+(heat?48u:24u):
      (!heat&&word(p+0x17ac)<=24u))&&
    word(p+0x16d0)==0x04200002u&&word(p+0x16d4)==0x08000400u&&!word(p+0x6ec)&&
    !p[0x17b9]&&!p[0x17ba]&&p[0x17bb]==1&&!p[0x17bc]&&p[0x17bd]==1&&
    registered_reaction_invocation(e,m,0)&&m->sequence_time>=0&&m->sequence_time<m->motion.frames&&
    md2_heat_critical_track(m,p,1,12);
}

/* 21A538 selects 8CC or the timed 8E4. Before the first Give the
 * 8000, 800 and 100 intervals overlap. 20A4CC doubles both retained
 * PL00 strikes without consuming the attack's random row a second time. */
static int r105_md2_early_sample(const gh_enemy_actor *enemy,const uint8_t *p)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 return enemy->entry.b.work&&enemy->entry.b.work->room==0x105&&
    (word(p+0x16d0)&~0x200u)==0x04200002u&&owned_reaction_invocation(enemy)&&
    m->sequence_time>=0&&m->sequence_time<m->motion.frames&&
    p[0x17c3]<=1&&
    (arena_motion_sample_flags(m,p,0x8e4,10,2u*p[0x17c3],7,0x8900)||
     arena_motion_sample_flags(m,p,0x8cc,10,2u*p[0x17c3],5,0x8900));
}

/* 20B528 checks air and ground before 431664 can start a lethal
 * fall. 21F658's mirrored attack also survives a living amplified
 * interruption until 253DE8 binds the fall. */
int gh_enemy_r105_md2_interrupted_melee(const gh_enemy_actor *enemy)
{
 if(!enemy||!enemy->entry.b.work||enemy->entry.b.work->room!=0x105||
    !enemy->entry.b.init||enemy->entry.b.init->heat[0x10]||
    enemy->entry.request.dependency_kind!=0x20a||!owned_reaction_invocation(enemy))return 0;
 const uint8_t *p=enemy->entry.object.view.bytes;
 const gh_actor_motion *m=&enemy->motion.motion;
 if(!p||enemy->entry.object.view.size<=0x17c3||p[0x17c3]>1||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
 const unsigned flags=half(p+0x3ac),mirror=2u*p[0x17c3];
 if(half(p+0x54a))return word(p+0x2f4)==0x701&&word(p+0x17b4)==24&&
    word(p+0x17ac)==half(p+0x54a)+24u&&word(p+0x17ac)<=half(p+0x548)&&
    r105_md2_early_sample(enemy,p);
 return (flags==0x8800&&arena_motion_sample_flags(m,p,0x8cc,10,mirror,5,flags))||
    (flags==0x800&&arena_motion_sample_flags(m,p,0x924,10,mirror,4,flags))||
    (flags==0x10&&arena_motion_sample_flags(m,p,0x8e4,10,mirror,7,flags));
}

static int md2_player_strike_contact(const gh_enemy_actor *enemy,
 const gh_hitarea_object *body,const gh_title_player_view *player)
{
 return half(body->bytes+0x46)==7?registered_md2_combo_contact(enemy,body,player):
    registered_md2_player_contact(enemy,body,player);
}

/* 21A538, 231BB0 and 231AC0 retain the guard's issued attack. Test the
 * sampled interval before 20A4CC and again after 20A574 writes power. */
/* MD2 action 19, phase 3 retains row 998. Sequence bit 100 doubles
 * the hit. Bit 20 selects the airborne table at 4314C0. */
int gh_enemy_r103_md2_jump_square(const gh_enemy_actor *enemy, const gh_title_player_view *player, int post)
{
  if (!enemy || !player)
    return 0;
  /* Fresh19/3 still needs the actual Take below. Once254450 has issued
  * its own C1, the cleared next-frame hitarea cannot revoke it. */
  if (post && gh_r103_jump_air_bound(&enemy->motion.motion))
    return 1;
  const uint8_t *p = enemy->entry.object.view.bytes;
  const gh_actor_motion *m = &enemy->motion.motion;
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  if (!p || !registered_r103_md2_take_owner(enemy, body, player) || !square_combo_packet(body) ||
      !gh_effect_registered_em0a_charge_owner(m->b.model, &enemy->entry.object.view) ||
      m->b.resource_bytes < 0xa80 || p[0x17c3] > 1 || m->flags != 2u * p[0x17c3])
    return 0;
  if (!post)
    return word(p + 0x2f4) == 0x00031900u && word(p + 0x16d0) == 0x04301002u &&
           word(p + 0x16d4) == 0x08000000u && arena_motion_sample_flags(m, p, 0x998, 2, m->flags, 2, 0x921);
  const unsigned debit = word(p + 0x17b4), before = word(p + 0x17ac), power = word(body->bytes + 0x4c);
  if (!before || before > half(p + 0x548) || debit != 2u * power ||
      half(p + 0x54a) != (before > debit ? before - debit : 0))
    return 0;
  if (word(p + 0x2f4) == 0x00031900u)
    return word(p + 0x16d0) == 0x04301002u && word(p + 0x16d4) == 0x08000000u &&
           arena_motion_sample_flags(m, p, 0x998, 2, m->flags, 2, 0x921);
  if (half(p + 0x2f4) != 0x0801 || p[0x2f7] != 1 || p[0x2f6] > 5)
    return 0;
  if (!p[0x2f6] && arena_motion_sample_flags(m, p, 0x998, 2, m->flags, 2, 0x921))
    return 1;
  const unsigned row = p[0x2f6] == 5 ? 0xa78 : p[0x2f6] == 3 ? 0xa70 : 0xa68;
  return m->bound && m->complete && m->sequence_valid && m->motion.offset == word(m->b.resource + row) &&
         m->sequence_offset == word(m->b.resource + row + 4) && m->blend_frames == 3 &&
         owned_reaction_invocation(enemy);
}

/* The two direct critical sounds are requested before 254450 replaces
 * row 998. At that point the interrupted motion and the damage ledger
 * are still attached to the same EM04/MD2 instance. */
int gh_enemy_md2_jump_critical_post(const gh_actor_model *model)
{
  if (!model || !model->enemy_entry || !model->root.bytes || model->root.size < 0x17d0)
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  const gh_actor_motion *m = model->motion_owner;
  const uint8_t *p = model->root.bytes;
  return m && m->b.model == model && e->object.view.bytes == p &&
         gh_enemy_entry_model_has_registered_resource(model) &&
         gh_effect_registered_em0a_charge_owner(model, &e->object.view) &&
         registered_reaction_invocation(e, m, 2u) && m->b.resource_bytes >= 0xa80 &&
         word(p + 0x2f4) == 0x01000801u && word(p + 0x16d0) == 0x04301002u &&
         word(p + 0x16d4) == 0x08000000u && half(p + 0x54a) && word(p + 0x17ac) == half(p + 0x54a) + 6u &&
         word(p + 0x17ac) <= half(p + 0x548) && word(p + 0x17b4) == 6 && p[0x17c3] <= 1 &&
         m->flags == 2u * p[0x17c3] && arena_motion_sample_flags(m, p, 0x998, 2, m->flags, 2, 0x921);
}

static int gate_md2_critical_sample(const gh_enemy_actor *enemy,const gh_hitarea_object *body,
 const gh_title_player_view *player,int post)
{
 const uint8_t *p=enemy->entry.object.view.bytes;
 const gh_actor_motion *m=&enemy->motion.motion;
 if(!r102_em0a_player_contact(enemy,body,player)||!owned_reaction_invocation(enemy)||
    word(p+0x16c4)||!(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
 const unsigned flags=half(p+0x3ac);
 const uint32_t state=word(p+0x2f4);
 if(!post&&state==0x14b00u)
    return word(p+0x16d0)==0x04a00002u&&arena_motion_sample_flags(m,p,0xc5c,10,m->flags,4,0x900);
 /* 20A4CC doubles Give07 on C5C's authored 100 overlap. The committed
  * 0101 clears 4B's braced bit but retains that very same released C1;
  * 24DA80 must not require an unrelated ordinary-attack row at 24C0F0.
  * Keep the original mirror, complete four-interval sample and ledger
  * qualification supplied by gh_enemy_r102_md4_square_recoil. */
 if (post && state == 0x101u && word(p + 0x16d0) == 0x04200002u && p[0x17c3] <= 1 &&
     m->flags == 2u * p[0x17c3] && flags == 0x900 &&
     arena_motion_sample_flags(m, p, 0xc5c, 10, m->flags, 4, 0x900))
   return 1;
 if(word(p+0x16d0)!=0x04200002u)return 0;
 if((!post&&state==0x14400u)||(post&&state==0x701u))
    return (m->flags==0||m->flags==2)&&arena_motion_sample_flags(m,p,0x8fc,3,m->flags,4,0x900);
 /* 437170 ->21CD78 chooses these original ordinary pairs. The issued
  * C1 owns the choice; never draw or reselect from the later distance.
  * 20A4CC tests bit100 regardless of the other authored interval bits. */
 if ((!post && state != 0x11500u) || !(flags & 0x100u) || p[0x17c3] > 1 || m->flags != 2u * p[0x17c3])
   return 0;
 static const struct {
   unsigned row, frames, count;
   uint64_t interval_hash;
 } rows[] = {{0x93c, 58, 4, UINT64_C(0x145cb2b5d8e0817a)}, {0x8d8, 91, 6, UINT64_C(0x02a77a767b0c5dcd)},
             {0x918, 54, 4, UINT64_C(0x174f9203c4c377b4)}, {0x8cc, 61, 5, UINT64_C(0x5d69ea1cd0ddae98)},
             {0x924, 71, 4, UINT64_C(0xba2c1c0b63e4c58f)}, {0x930, 105, 4, UINT64_C(0x1e6f114f6f0e139f)},
             {0x8f0, 51, 4, UINT64_C(0xb81a0a925bc0d269)}, {0x8e4, 77, 7, UINT64_C(0xf340db0295bbe311)}};
 for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); ++i) {
   if (m->motion.frames != rows[i].frames ||
       !arena_motion_sample_flags(m, p, rows[i].row, 10, m->flags, rows[i].count, flags))
     continue;
   const uint8_t *seq = m->b.resource + m->sequence_offset;
   const uint8_t *track = seq + half(seq + 0x10);
   uint64_t hash = UINT64_C(14695981039346656037);
   for (unsigned j = 0; j < rows[i].count * 8u; ++j)
     hash = (hash ^ track[j]) * UINT64_C(1099511628211);
   return hash == rows[i].interval_hash;
 }
 return 0;
}

/* 20A4CC reads bit 100 independently of the attack's 800 and
 * outgoing Give tracks. The 930 kick can still be vulnerable after
 * both have ended. Recheck the very same interval at 208F34. */
static int r105_md2_long_kick(const gh_enemy_actor *enemy,const uint8_t *p)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 return enemy->entry.b.work&&enemy->entry.b.work->room==0x105&&
    (word(p+0x16d0)&~0x200u)==0x04200002u&&owned_reaction_invocation(enemy)&&
    m->sequence_time>=0&&m->sequence_time<m->motion.frames&&
    arena_motion_sample(m,p,0x930,10,4,0x100);
}

static int r105_md2_amplified_take(const gh_enemy_actor *enemy,
 const gh_hitarea_object *body,const gh_title_player_view *player)
{
 const uint8_t *p=enemy->entry.object.view.bytes;
 const gh_actor_motion *m=&enemy->motion.motion;
 if(!enemy->entry.b.work||enemy->entry.b.work->room!=0x105||word(p+0x2f4)!=0x11500||
    word(p+0x16d4)!=0x08000400u||!owned_reaction_invocation(enemy)||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
 const int heat=md2_heat_strike_take(enemy,body,player);
 const unsigned flags=half(p+0x3ac);
 if(flags&1u)
    return heat&&word(p+0x16d0)==0x04300002u&&md2_heat_critical_sample(m,p,body->bytes);
 /* 21D194 can select 8E4 for either placement. A counter may have
  * already set 100 on that attack. */
 const unsigned behavior=word(p+0x16d0);
 if(!heat&&half(body->bytes+0x46)==0x12&&registered_md2_player_contact(enemy,body,player)){
    if(flags==0x100)return r105_md2_long_kick(enemy,p);
    if(behavior==0x00200002u&&word(p+0x16c4)==2)
        return arena_motion_sample(m,p,0x8e4,10,7,0x8900);
 }
 if((behavior&~0x200u)!=0x04200002u)
    return behavior==0x04200102u&&!heat&&registered_md2_player_contact(enemy,body,player)&&
        arena_motion_sample(m,p,0x8e4,10,7,0x8900);
 if(heat)return md2_heat_critical_sample(m,p,body->bytes);
 return md2_player_strike_contact(enemy,body,player)&&r105_md2_early_sample(enemy,p);
}

/* 20B528 tests SEQ8 first, including the frame where SEQ4 is still
 * present. C1 remains on ABC through the declined 20B630 roll. */
static int md2_heat_landing(const gh_enemy_actor *enemy,const uint8_t *p)
{
 const unsigned flags=half(p+0x3ac);
 return (flags==0x20c||flags==0x208||flags==0x218)&&
    ((word(p+0x16d0)&~0x200u)==0x04201002u||
     (word(p+0x2f4)==0x701&&(word(p+0x16d0)&~0x200u)==0x04200002u))&&
    word(p+0x16d4)==0x08000000u&&p[0x17b8]==1&&owned_reaction_invocation(enemy)&&
    arena_motion_sample(&enemy->motion.motion,p,0xabc,5,3,flags);
}

/* 20A4CC doubles the retained Give before 28FCB0 applies Heat to HP.
 * Validate both results while the interrupted 21A538 or 2130C8 pair
 * is still bound. The active player does not consume a second Give. */
int gh_enemy_md2_heat_reaction(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 if(!enemy)return 0;
 const int side=enemy->entry.request.appearance==6&&
    gh_enemy_entry_model_is_r101_slide_owner(&enemy->entry.initialize.model.model)&&
    registered_player_take_mode(enemy,&enemy->hitareas.units[0],player,0x202,1)&&
    gh_actor_motion_registered_em0a_resource(&enemy->motion.motion.b);
 if(!side&&!md2_heat_strike_take(enemy,&enemy->hitareas.units[0],player))return 0;
 const uint8_t *p=enemy->entry.object.view.bytes;
 const gh_actor_motion *m=&enemy->motion.motion;
 const unsigned before=word(p+0x17ac),power=word(p+0x17b4);
 if(!owned_reaction_invocation(enemy)||!(m->sequence_time>=0&&m->sequence_time<m->motion.frames)||
    !before||before>half(p+0x548))return 0;
 const uint8_t *give=enemy->hitareas.units[0].bytes;
 const int triangle=half(give+0x46)==0x12;
 const unsigned flags=half(p+0x3ac),critical=(flags>>8)&1u;
 const int landing=triangle&&md2_heat_landing(enemy,p);
 /* 20BBB0 also selects 0701 when 28FCB0 clamps a second kick
  * to zero during the arena 24DD3C front recoil. */
 const int lethal=!half(p+0x54a);
 if(lethal&&(!triangle||critical||flags||!registered_r103_md2_take_mode(enemy,&enemy->hitareas.units[0],player,2,1)||
    word(p+0x16d0)!=0x04200002u||word(p+0x16d4)!=0x08000000u||!md2_front_recoil_sample(m,p)))return 0;
 const unsigned reaction=triangle?(critical||landing||lethal?0x701:0x101):(critical?0x101:1);
 if(word(p+0x2f4)!=reaction||power!=(word(give+0x4c)<<critical))return 0;
 /* 24DD3C can issue either front recoil after the first strike. A
  * second contact must match that completed call and its empty SEQ.
  * 21A538 can instead still be winding up or already in recovery. */
 if(side){
    if(!triangle||critical||lethal||landing||half(give+0x44)!=10||word(give+0x4c)!=12||
       !(word(player->bytes+0x15f4)&0x10u)||!side_pursuit_sample_owner(m,p))return 0;
    if(word(p+0x16d4)==0x08000000u){
        if(!arena_motion_sample_pair(m,p,0xc5c,0xc64,10,m->flags,4,0))return 0;
    }else if(word(p+0x16d4)!=0x08000400u||
       !arena_motion_sample_pair(m,p,0x8e4,0x8ec,10,m->flags,7,0x8800))return 0;
 }else if(landing){
    if(!enemy->entry.b.init->heat[0x10])return 0;
 }else if(m->blend_frames==2){
    if(flags||p[0x17c3]>1||(!md2_front_recoil_sample(m,p)&&
       (triangle||(!arena_motion_sample(m,p,0x9b0,2,0,0)&&!arena_motion_sample(m,p,0x9b8,2,0,0)&&
                   !arena_motion_sample(m,p,0x9c0,2,1,0)))))return 0;
 }else if(m->blend_frames==3){
    /* 259C08 releases the flip into the ordinary 24DD3C front hit.
     * The old mirror is still part of the completed C1 at impact. */
    if(!triangle||flags!=0x10||p[0x17c3]>1||
       !arena_motion_sample_flags(m,p,0xb2c,3,2u*p[0x17c3],2,0x10))return 0;
 }else if(critical){
    if(!md2_heat_critical_sample(m,p,give))return 0;
 }else if(!triangle){
    if((flags&&flags!=0x10)||(!arena_motion_sample(m,p,0x8e4,10,7,flags)&&
       !arena_motion_sample(m,p,0x8cc,10,5,flags)))return 0;
 }else if((!arena_motion_sample(m,p,0x828,10,0,0)&&!arena_motion_sample(m,p,0x830,10,0,0)&&
    !arena_motion_sample(m,p,0x930,10,4,0)&&!arena_motion_sample(m,p,0x93c,10,4,0)&&
    !arena_motion_sample(m,p,0x8f0,10,4,0)&&
    !((!flags||flags==0xc000)&&arena_motion_sample(m,p,0x8d8,10,6,flags))&&
    !((flags==0x8800||flags==0||flags==0x10)&&
      (arena_motion_sample(m,p,0x8cc,10,5,flags)||arena_motion_sample(m,p,0x8e4,10,7,flags)))))return 0;
 int32_t damage=0;uint32_t pc=0;
 return !prospective_player_power_0028fb88(p,player,enemy->entry.b.init,(int32_t)power,0,&damage,&pc)&&
    damage>0&&(lethal?before<=(unsigned)damage:before==half(p+0x54a)+(unsigned)damage);
}

static int registered_md2_amplified_post(const gh_enemy_actor *enemy,
    const gh_hitarea_object *body,const gh_title_player_view *player,int after_timers)
{
    if(!body||!body->bytes||body->size<0x64)return 0;
    /* Retain the true six-point debit through zero HP, stun and impact. */
    const uint32_t forward45_state = word(enemy->entry.object.view.bytes + 0x2f4);
    if ((forward45_state == 2 || forward45_state == 0x101u) &&
        r103_md2_forward45_square_paid(enemy, body, player, after_timers))
      return 1;
    const uint8_t *p=enemy->entry.object.view.bytes;
    const unsigned effect=half(body->bytes+0x46),power=word(body->bytes+0x4c);
    if(!after_timers&&effect==7&&power==3&&body==&enemy->hitareas.units[0]&&
       gh_enemy_md2_jump_critical_post(&enemy->entry.initialize.model.model)&&
       gh_enemy_r103_md2_jump_square(enemy,player,1))return 1;
    if(effect==0x12&&power==12&&registered_r103_md2_charge_critical(enemy,body,player)&&
       word(p+0x2f4)==0x701u&&half(p+0x54a)&&word(p+0x17ac)==half(p+0x54a)+24u&&
       word(p+0x17ac)<=half(p+0x548)&&word(p+0x17b4)==24)return 1;
    if(effect==0x12&&power==12&&r103_md2_ordinary_timed_critical(enemy,body,player)&&
       gh_enemy_md2_heat_critical_post(&enemy->entry.initialize.model.model))return 1;
    if(enemy->entry.request.object_kind==0x204){
        if(!registered_r103_md2_amplified_take(enemy,body,player,after_timers)||
           word(p+0x16d0)!=0x04200002u||!half(p+0x54a))return 0;
    }else if(!md2_player_strike_contact(enemy,body,player))return 0;
    const unsigned sequence=half(p+0x3ac)&~0x8000u;
    /* The certified8FC can spend fewer than its retained24 HP. Keep
     * the original clamp distinct from a living exact debit. */
    const int reverse_clamped=effect==0x12&&!half(p+0x54a)&&word(p+0x17ac)>0&&
        word(p+0x17ac)<=power*2u&&enemy->motion.motion.blend_frames==3&&
        word(p+0x16d4)==(after_timers?0x08000000u:0x08000400u)&&
        gate_md2_critical_sample(enemy,body,player,1);
    return (sequence==0x900||(effect==7&&sequence==0x901)||
        (effect==0x12&&sequence==0x901&&enemy->entry.request.object_kind==0x204&&
         enemy->motion.motion.blend_frames==3)||
        (effect==0x12&&sequence==0x100&&r105_md2_long_kick(enemy,p))||
        (sequence==0x4900&&gate_md2_critical_sample(enemy,body,player,1)))&&word(p+0x17b4)==power*2&&
        (word(p+0x17ac)==half(p+0x54a)+power*2||reverse_clamped)&&
        word(p+0x2f4)==(effect==0x12?0x701u:0x101u);
}

/* R102's native MD4 uses the same24DD3C front leaf. Keep the paid
 * Square and its own mirrored attack/front C1 distinct from a new roll. */
/* Retain the paid SEQ100 Square's interrupted C1 for271D5C/271DF4. */
int gh_enemy_r102_md4_square_critical(const gh_enemy_actor *enemy, const gh_title_player_view *player)
{
  if (!enemy || !player || !enemy->entry.object.view.bytes || enemy->entry.object.view.size < 0x17d0 ||
      !enemy->entry.b.init)
    return 0;
  const uint8_t *p = enemy->entry.object.view.bytes;
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  return word(p + 0x2f4) == 2 && !half(p + 0x54a) && word(p + 0x17ac) > 0 &&
         word(p + 0x17ac) <= half(p + 0x548) && word(p + 0x17ac) <= word(p + 0x17b4) && body->bytes &&
         body->size >= 0x64 && word(p + 0x17b4) == 2u * word(body->bytes + 0x4c) &&
         !enemy->entry.b.init->heat[0x10] && word(p + 0x16d4) == 0x08000400u &&
         gate_md2_critical_sample(enemy, body, player, 1);
}

int gh_enemy_r102_md4_square_recoil(const gh_enemy_actor *enemy, const gh_title_player_view *player)
{
  if (!enemy || !player || !player->bytes)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const uint8_t *p = e->object.view.bytes;
  const gh_actor_motion *m = &enemy->motion.motion;
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  const gh_title_player_view *source = NULL;
  gh_title_player_view *owner = NULL;
  if (!p || e->object.view.size < 0x17d0 || !r102_stamp2(enemy, p) || e->request.entry_number != 2 ||
      e->request.appearance != 5 || e->request.object_kind != 0x202 ||
      e->request.dependency_kind != 0x20a || e->request.dependency_flags ||
      !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model) ||
      !gh_actor_motion_registered_em0a_resource(&m->b) || !owned_reaction_invocation_flags(enemy, 2) ||
      word(p + 0x2f4) % 0x10000u != 0x101 || p[0x2f6] > 1 || p[0x2f7] || p[0x17c3] > 1 ||
      !half(p + 0x54a) || half(p + 0x54a) >= 0x8000u || (word(p + 0x16d0) & ~0x80u) != 0x04200002u ||
      word(p + 0x16d4) != 0x08000000u || word(p + 0x6ec) || enemy->timers.held ||
      enemy->timers.room_weapon_handle || enemy->timers.room_weapon_stage || !enemy->hitareas.created[0] ||
      !body->bytes || body->size < 0x64 || body->fallback || body->group != 2 || body->state != e->b.init ||
      gh_hitarea_object_actor(body, &owner) || owner != &e->object.view ||
      gh_hitarea_object_last_hit_actor(body, &source) || source != player ||
      player->original_vtable214 != 0x41d220 || player->size < 0x15f8 ||
      word(player->bytes + 0x214) != 0x41d220 || half(player->bytes + 0x2fe) != 0x100 ||
      word(body->bytes + 0x40) || !square_combo_packet(body))
    return 0;
  const unsigned power = word(body->bytes + 0x4c), debit = word(p + 0x17b4), before = word(p + 0x17ac);
  if ((word(p + 0x16d0) & 0x80u) && !(number(p + 0x17cc) > 0))
    return 0;
  if (!before || before > half(p + 0x548) || before != half(p + 0x54a) + debit ||
      (debit != power && debit != 2u * power) || !isfinite(number(p + 0x17cc)))
    return 0;
  if (!p[0x2f6] && !registered_md2_combo_contact(enemy, body, player))
    return 0;
  /* A new combo can interrupt the previous own9D0/9D8. The frame-one
  * continuation keeps that exact completed C1 after its packet is consumed. */
  if (!half(p + 0x3ac) && (arena_motion_sample_flags(m, p, 0x9d0, 2, 2u * p[0x17c3], 0, 0) ||
                           arena_motion_sample_flags(m, p, 0x9d8, 2, 2u * p[0x17c3], 0, 0)))
    return 1;
  if (!p[0x2f6] && debit == power && (word(p + 0x16d0) & 0x80u) && number(p + 0x17cc) > 0 &&
      arena_motion_sample_flags(m, p, 0xadc, 3, 2u * p[0x17c3], 0, 0))
    return 1;
  return !p[0x2f6] && debit == 2u * power && gate_md2_critical_sample(enemy, body, player, 1);
}

int gh_enemy_r105_md2_amplified_square_move(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 const uint8_t *p=enemy?enemy->entry.object.view.bytes:NULL;
 return p&&enemy->entry.object.view.size>=0x17d0&&word(p+0x2f4)==0x101u&&
    word(p+0x16d4)==0x08000000u&&registered_md2_amplified_post(enemy,&enemy->hitareas.units[0],player,1)&&
    r105_md2_early_sample(enemy,p);
}

int gh_enemy_r103_md2_amplified_square_move(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
    return enemy&&enemy->entry.request.object_kind==0x204&&enemy->entry.object.view.bytes&&
        word(enemy->entry.object.view.bytes+0x2f4)==0x101u&&
        registered_md2_amplified_post(enemy,&enemy->hitareas.units[0],player,1);
}

/* The 21A538 timed kick can be interrupted after its attack windows.
 * 231AC0 can be interrupted before its first amplified frame. Neither
 * changes the rear table selected by the 24DB6C heading test. */
int gh_enemy_r103_md2_triangle_rear_move(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 if(!enemy||!enemy->entry.object.view.bytes)return 0;
 const uint8_t *p=enemy->entry.object.view.bytes;
 const gh_hitarea_object *body=&enemy->hitareas.units[0];
 const gh_actor_motion *m=&enemy->motion.motion;
 if(word(p+0x2f4)!=0x101u||word(p+0x16d0)!=0x04200002u||word(p+0x16d4)!=0x08000000u||
    p[0x17b8]!=1||!half(p+0x54a)||half(p+0x54a)>=0x8000||
    word(p+0x17b4)!=12||word(p+0x17ac)!=half(p+0x54a)+12u||
    !registered_r103_md2_take_owner_flags(enemy,body,player,0x40u)||
    half(body->bytes+0x46)!=0x12||word(body->bytes+0x4c)!=12||half(body->bytes+0x44)!=10)return 0;
 float timer;memcpy(&timer,p+0x17cc,4);
 if(!isfinite(timer)||timer>0||p[0x436]||!(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
 const unsigned flags=half(p+0x3ac);
 /* A second Give12 can interrupt 24EB58 itself. Its previous sample
  * belongs to the 24E980 C1 (blend two, flags 40), not the attack. */
 if(m->flags)return arena_motion_sample_flags(m,p,0x9f0,2,0x40,1,0);
 /* 930's 800 window ends at 31. The next sample adds the critical
  * bit and cannot be the ordinary twelve-point debit above. */
 return (m->motion.frames==105&&m->sequence_time<32&&(flags==0||flags==0x800)&&
     arena_motion_sample(m,p,0x930,10,4,flags))||
    (m->sequence_time>38&&(flags==0||flags==0x10)&&arena_motion_sample(m,p,0x8e4,10,7,flags))||
    (m->sequence_time<13&&(flags==0||flags==0x800)&&
     arena_motion_sample(m,p,0x8fc,3,4,flags));
}

static int r104_em03_damage_receiver(const gh_enemy_actor *enemy,const uint8_t *actor)
{
    return gh_enemy203_is_r104_entry(&enemy->entry.request,enemy->entry.b.work->room)&&
        half(actor+0x2fe)==0x203&&word(actor+0x564)==0x250;
}

/* The original amplified Give12 chooses the EM03 fall and doubles its power. */
static int r104_amplified_triangle_fall(const gh_enemy_actor *enemy,const uint8_t *p)
{
    return r104_em03_damage_receiver(enemy,p)&&half(p+0x2f4)==0x0701&&
        !p[0x2f7]&&word(p+0x17b4)==24;
}

static int r200_em02_triangle(const gh_enemy_actor *enemy,const uint8_t *actor)
{
    return enemy&&enemy->entry.b.work&&enemy->entry.b.work->room==0x200&&
        enemy->entry.object.view.original_vtable214==0x4479c8&&half(actor+0x2fe)==0x201&&
        word(actor+0x564)==0x202&&half(actor+0x640)==1&&!actor[0x1650];
}

static int r200_em02_triangle_recoil(const gh_enemy_actor *enemy,const uint8_t *actor)
{
    return r200_em02_triangle(enemy,actor)&&word(actor+0x2f4)==0x0101u&&
        word(actor+0x17b4)==24;
}

static int r200_em1a_triangle(const gh_enemy_actor *enemy,const uint8_t *actor)
{
    return enemy&&enemy->entry.b.work&&enemy->entry.b.work->room==0x200&&
        enemy->entry.object.view.original_vtable214==0x4479c8&&half(actor+0x2fe)==0x201&&
        word(actor+0x564)==0x21a&&!half(actor+0x640)&&!actor[0x1650];
}

/* Original PL00 set1 skill29 publishes fixed Give12/power12/CORE0:A.
 * Keep the retained producer and the registered receiver as the admission:
 * the player's current skill and either actor's next action may have changed. */
static int registered_triangle_take(const gh_enemy_actor *enemy,const uint8_t *actor)
{
    if(!enemy||!actor)return 0;
    const gh_actor_model *model=&enemy->entry.initialize.model.model;
    const gh_title_player_view *receiver=&enemy->entry.object.view,*source=NULL;
    gh_title_player_view *owner=NULL;
    if(!gh_enemy_entry_model_is_registered(model)||model->root.bytes!=actor||
       enemy->entry.request.object_kind!=0x202||enemy->entry.resource.kind!=0x202||
       !enemy->hitareas.created[0])return 0;
    const gh_hitarea_object *body=&enemy->hitareas.units[0];
    return body->bytes&&body->size>=0x64&&!body->fallback&&body->group==2&&
       body->state==enemy->entry.b.init&&!gh_hitarea_object_actor(body,&owner)&&owner==receiver&&
       !gh_hitarea_object_last_hit_actor(body,&source)&&source&&source->bytes&&source->size>=0x15f8&&
       source->original_vtable214==0x41d220&&word(source->bytes+0x214)==0x41d220&&
       half(source->bytes+0x2fe)==0x100&&half(body->bytes+0x46)==0x12&&
       word(body->bytes+0x4c)==12&&word(body->bytes+0x60)==3&&
       !word(body->bytes+0x40)&&half(body->bytes+0x44)==10;
}

/* 20B630 consumes the retained Give even after 0102 has already
 * credited a defeat. Validate the sampled MD4 death clip independently
 * of the living/equipped contact profiles. */
static int registered_md4_death_take(const gh_enemy_actor *enemy,const uint8_t *p,
 const gh_title_player_view *player)
{
 const gh_enemy_entry *e=&enemy->entry;
 const gh_actor_motion *m=&enemy->motion.motion;
 return e->request.dependency_kind==0x202&&!e->request.dependency_flags&&
    e->initialize.model.occurrence==4&&word(p+0x564)==0x202&&
    word(p+0x2f4)==0x00010102u&&!half(p+0x54a)&&
    (word(p+0x16d0)==0x24200002u||
     (half(p+0x3ac)==0x208&&gh_enemy_md4_interrupted_sample(enemy)))&&
    word(p+0x16d4)==0x08000000u&&
    !word(p+0x6ec)&&!gh_enemy_timers_held_weapon(&enemy->timers)&&
    !gh_enemy_timers_room_weapon(&enemy->timers)&&
    gh_enemy_entry_model_is_default_counter(&e->initialize.model.model)&&
    gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model)&&
    registered_triangle_take(enemy,p)&&
    registered_player_ledger(enemy,&enemy->hitareas.units[0],player)&&
    owned_reaction_invocation(enemy)&&default_landed_sample(m,p);
}

/* 20B798 restarts 0701 from the outgoing rise. A continuing
 * airborne retake already has a bound 5E0/5E8 instead. */
static int declined_unarmed_rise(const gh_enemy_actor *enemy,const uint8_t *p)
{
 return word(p+0x2f4)==0x701&&p[0x17b8]==1&&half(p+0x54a)&&
    word(p+0x17b4)==12&&word(p+0x17ac)==half(p+0x54a)+12u&&word(p+0x17ac)<=half(p+0x548)&&
    registered_default_contact_owner(enemy,p,0x12)&&unarmed_rise_sample(enemy,p);
}

/* 2090C4 has ticked both timers and cleared 16D4:400. The hit
 * ledger belongs to the first 253DE8 only, until C1 takes ownership. */
int gh_enemy_em00_unarmed_knockdown(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 if(!enemy||!player)return 0;
 const gh_enemy_entry *entry=&enemy->entry;
 const gh_actor_model *model=&entry->initialize.model.model;
 const uint8_t *p=model->root.bytes;
 const gh_title_player_view *source=NULL;
 return p&&model->root.size>0x17cb&&p==entry->object.view.bytes&&
    entry->request.dependency_kind==0x200&&!entry->request.dependency_flags&&
    entry->initialize.model.occurrence==0&&word(p+0x564)==0x200&&
    gh_enemy_entry_model_is_default_counter(model)&&gh_enemy_entry_model_has_registered_resource(model)&&
    !word(p+0x6ec)&&word(p+0x2f4)==0x701&&half(p+0x17ca)==9&&p[0x17b0]==14&&
    word(p+0x17ac)<=half(p+0x548)&&word(p+0x16d4)==0x08000000u&&
    (!half(p+0x54a)?
     /* 2090C4 has cleared 16EC on zero HP. The outgoing 800 effect
      * remains until 268788 runs after this action. Its lifetime does
      * not change 253EBC's mirror selection or the retained power. */
     (!word(p+0x16ec)&&arena_landed_kick(enemy,p,player,1))||
     (!word(p+0x16ec)&&entry->request.appearance==6&&entry->b.init&&entry->b.init->heat[0x10]&&
      registered_em00_heat_triangle(enemy,p))||
     (word(p+0x17b4)==12&&word(p+0x17ac)&&word(p+0x17ac)<=12&&
      !word(p+0x16ec)&&side_md0_rise(enemy,p)&&unarmed_rise_sample(enemy,p))||
     /* 20A524 can also interrupt 213710 before the next 21A538.
      * 28FB88 clamps HP, retaining the issued C0/C4 and its mirror. */
     (word(p+0x17b4)==12&&word(p+0x17ac)&&word(p+0x17ac)<=12&&
      !word(p+0x16ec)&&side_pursuit_sample_owner(&enemy->motion.motion,p)&&
      owned_reaction_invocation(enemy)&&
      arena_motion_sample_flags(&enemy->motion.motion,p,0xc0,10,2u*p[0x17c3],0,0))||
     (word(p+0x17b4)==12&&word(p+0x17ac)<=12&&
      !word(p+0x16ec)&&(word(p+0x16d0)&~0x800u)==0x04200002u&&
      p[0x17c3]<=1&&owned_reaction_invocation(enemy)&&
      (word(p+0x17ac)?
       arena_motion_sample_flags(&enemy->motion.motion,p,0x1ac,10,2u*p[0x17c3],4,0):
       /* A second Take after 25EDF4 can restart 0701 at zero HP.
        * Verify its existing landed call, without drawing another row. */
       (word(p+0x16d0)==0x04200002u&&half(p+0x3ac)==0x208&&
        (arena_motion_sample_flags(&enemy->motion.motion,p,0x380,5,2u*p[0x17c3],1,0x208)||
         arena_motion_sample_flags(&enemy->motion.motion,p,0x388,5,2u*p[0x17c3],1,0x208))))):
     (arena_leader_loss(enemy,player,p)||(word(p+0x17b4)==12?declined_unarmed_rise(enemy,p):
     ((word(p+0x16d0)==0x04200002u||
       side_pursuit_sample_owner(&enemy->motion.motion,p)||
       /* Pursuit can retain 24200002 after the same SEQ100 double
        * damage. Authenticate the incoming 150/18C instead of matching
        * a room or relaxing the registered reinforcement profile. */
       (word(p+0x16d0)==0x24200002u&&word(p+0x16c4)==2&&
        (arena_motion_sample_flags(&enemy->motion.motion,p,0x150,10,2u*p[0x17c3],5,0x180)||
         arena_motion_sample_flags(&enemy->motion.motion,p,0x18c,10,2u*p[0x17c3],4,0x900)))||
       (reinforcement_md0(enemy,p)&&
        arena_motion_sample_flags(&enemy->motion.motion,p,0x18c,10,2u*p[0x17c3],4,0x900)))&&
      (half(p+0x3ac)&0x100u)&&owned_reaction_invocation(enemy)&&
      em00_critical_loss(entry,&enemy->motion.motion,p)))))&&
    registered_triangle_take(enemy,p)&&
    !gh_hitarea_object_last_hit_actor(&enemy->hitareas.units[0],&source)&&source==player;
}

int gh_enemy_em03_unarmed_knockdown(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 if(!enemy||!player)return 0;
 const gh_actor_model *model=&enemy->entry.initialize.model.model;
 const uint8_t *p=model->root.bytes;
 const gh_title_player_view *source=NULL;
 return gh_enemy_entry_model_is_default_counter(model)&&model->motion_owner==&enemy->motion.motion&&
    model->root.size>0x17cb&&half(p+0x17ca)==9&&p[0x17b0]==14&&
    (unarmed_md1_critical_sample(model,1)||arena_landed_kick(enemy,p,player,1)||
     (enemy->entry.request.dependency_kind==0x203&&declined_unarmed_rise(enemy,p)))&&registered_triangle_take(enemy,p)&&
    !gh_hitarea_object_last_hit_actor(&enemy->hitareas.units[0],&source)&&source==player;
}

int gh_enemy_em0a_triangle_take(const gh_enemy_actor *enemy,const uint8_t *actor)
{
    return enemy&&actor&&enemy->entry.request.dependency_kind==0x20a&&
        word(actor+0x564)==0x20a&&registered_triangle_take(enemy,actor);
}

static int released_formation_triangle_take(const gh_enemy_actor *enemy,const uint8_t *actor)
{
    return enemy&&actor&&gh_enemy_entry_is_released_formation(&enemy->entry)&&
        !gh_enemy_timers_held_weapon(&enemy->timers)&&!gh_enemy_timers_room_weapon(&enemy->timers)&&
        enemy->motion.motion.b.resource==enemy->entry.resource.bytes&&
        enemy->motion.motion.b.resource_bytes==enemy->entry.resource.file_extent&&
        registered_triangle_take(enemy,actor);
}

/* Same published PL00 Give07/12 and live EM0A registration as ordinary Take.
 * Recovery uses no room/stamp admission; its resource and motion must still be
 * borrowed from that exact registered owner. */
static int registered_em0a_recover_take(const gh_enemy_actor *enemy,const uint8_t *p,
    const gh_title_player_view *player,unsigned effect)
{
    const gh_actor_model *model=&enemy->entry.initialize.model.model;
    if(effect==7)return registered_md2_combo_contact(enemy,&enemy->hitareas.units[0],player);
    return effect==0x12&&gh_enemy_em0a_triangle_take(enemy,p)&&enemy->motion.motion.b.model==model&&
        enemy->motion.motion.b.resource==enemy->entry.resource.bytes&&
        enemy->motion.motion.b.resource_bytes==enemy->entry.resource.file_extent&&
        enemy->entry.resource.file_extent_known&&
        enemy->entry.resource.file_extent<=enemy->entry.resource.size;
}

static int attached_exchange_kick(const gh_enemy_actor *enemy,const uint8_t *p)
{
 if(!enemy||enemy->entry.object.view.bytes!=p||enemy->entry.object.view.size<0x17ce||
    word(p+0x564)!=0x227||p[0x17bc]!=2||p[0x17bd]!=2)return 0;
 const unsigned state=word(p+0x2f4),behavior=word(p+0x16d0);
 /* The pressure bit can outlive the two 26ECD0 cues. The Take
  * below still has to match the actual C1 and the live room item. */
 switch(behavior){
 case 0x04200002:break;
 case 0x04200082:case 0x04200882:
    if(state!=0x10101&&state!=0x701&&state!=0x10d01)return 0;
    if(!card_behavior(p,0x04200082u)||!isfinite(number(p+0x17cc))||!(number(p+0x17cc)>0))return 0;
    break;
 case 0x04201082:case 0x04201882:
    if(!card_behavior(p,0x04201082u)||state!=0x10701)return 0;
    break;
 case 0x04201002:case 0x04201802:
    if(state!=0x10701&&state!=0x701&&state!=0x1401)return 0;
    break;
 case 0x04200802:
    if(state!=0x51600&&state!=0x14700&&state!=0x701&&state!=0x901&&
       state!=0x10101&&state!=0x101&&state!=0x31600)return 0;
    break;
 case 0x04300002:
    if(half(p+0x3ac)!=0x901||(state!=0x51600&&state!=0x14700&&state!=0x701))return 0;
    break;
 case 0x04200402:
    if(state!=0x16c00&&state!=0x10500&&state!=0x101)return 0;
    if(enemy->motion.motion.blend_frames!=10)return 0;
    break;
 default:return 0;
 }
 const gh_hitarea_object *body=&enemy->hitareas.units[0];
 const gh_title_player_view *pl=NULL;
 return !gh_hitarea_object_last_hit_actor(body,&pl)&&room363_ordinary_strike(enemy,p,body,pl,0)&&
    half(body->bytes+0x46)==0x12;
}
int gh_enemy_em27_room363_kick_post(const gh_enemy_actor *enemy,const uint8_t *p,
    const gh_title_player_view *player)
{
 const gh_title_player_view *source=NULL;
 return player&&attached_exchange_kick(enemy,p)&&(word(p+0x2f4)==0x101||word(p+0x2f4)==0x701||
     (word(p+0x2f4)==0x1401&&word(p+0x17b4)==12&&word(p+0x17ac)==half(p+0x54a)))&&
    !gh_hitarea_object_last_hit_actor(&enemy->hitareas.units[0],&source)&&source==player;
}

/* 22AD10 may be interrupted between creating and tossing OM364.
 * 24C0F0 detaches the same object before selecting the hurt clip. */
static int md3_throw_hands(const gh_enemy_entry *entry,const uint8_t *p,const gh_actor_motion *m)
{
 const unsigned hand=p[0x17c3];
 if(hand>1||word(p+0x6e4+4*(1-hand)))return 0;
 const uint32_t handle=word(p+0x6e4+4*hand);
 if(!handle)return 1;
 const gh_room_pools *pools=entry->b.pools;
 if(!pools||!pools->initialized||!pools->objects||pools->object_slots>pools->object_capacity)return 0;
 for(size_t i=0;i<pools->object_slots;i++){
    const gh_room_object_binding *b=pools->objects+i;
    if(b->kind!=GH_ROOM_OBJECT_OM||b->handle!=handle||!b->owner||!b->object)continue;
    const gh_om_factory *factory=b->owner;
    const gh_om_object *o=b->object;
    if(!o->registered||!o->runtime_created||o->runtime_kind!=0x364||o->handle!=handle||
       o->view.original_vtable214!=0x4282f0||o->view.size!=0x680||!o->view.bytes||
       factory->bindings.pools!=pools||factory->bindings.work!=entry->b.work)return 0;
    const gh_om364_state *t=(const gh_om364_state *)o->initialization;
    return t&&t->parent==m->b.model&&t->parent_handle==entry->handle&&
       word(o->view.bytes+0x600)==entry->handle&&word(o->view.bytes+0x604)==(hand?16u:10u)&&
       t->fuse_sound_submitted&&o->view.bytes[0x667];
 }
 return 0;
}

/* 20A178 can replace the action before 208F34 and 271810 read the
 * retained Take. 239B88 binds the last lunge with no previous release,
 * while 214298 releases the prior clip for the D40 turn. */
static int r101_em0f_kick(const gh_enemy_actor *enemy,const uint8_t *p,int post)
{
 const gh_enemy_entry *e=&enemy->entry;
 const gh_hitarea_object *body=&enemy->hitareas.units[0];
 const gh_actor_motion *m=&enemy->motion.motion;
 const gh_title_player_view *player=NULL;
 if(!e->b.work||e->b.work->room!=0x101||e->request.appearance!=6||
    e->request.dependency_kind!=0x20f||!gh_enemy202_is_room_supported_profile(&e->request,0x101)||
    !p||e->object.view.bytes!=p||e->object.view.size<0x17d0||p[0x1650]!=6||p[0x17c3]>1||
    e->request.entry_number!=half(p+0x640)||e->initialize.model.occurrence!=3||
    half(p+0x2fe)!=0x202||word(p+0x564)!=0x20f||
    !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model)||
    p[0x17bd]!=2||
    p[0x17bc]||p[0x17bb]||p[0x17ba]||p[0x17b9]||
    gh_hitarea_object_last_hit_actor(body,&player)||!registered_player_ledger(enemy,body,player)||
    half(body->bytes+0x46)!=0x12||half(body->bytes+0x44)!=10||word(body->bytes+0x4c)!=12||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
 const unsigned action=word(p+0x2f4),hp=half(p+0x54a);
 const unsigned behavior=word(p+0x16d0),mirror=2u*p[0x17c3];
 /* 20B988 keeps a falling body in 07/01 on SEQ4. No second
  * fall bind, recovery roll or restoration of the lethal snapshot. */
 if(action==0x10701&&!hp&&word(p+0x17ac)<=12&&word(p+0x17b4)==12&&
    behavior==0x24201002&&registered_reaction_call(e,m,2,1))
    return (!post||!word(p+0x17ac))&&
       arena_motion_sample_flags(m,p,mirror?0xf04:0xefc,5,mirror,3,4);
 if((behavior&~0x400u)!=0x24200002)return 0;
 /* On 25ED00's SEQ8, 20A524 replaces the previous lethal snapshot
  * with zero. 20B630 still draws before declining a recovery. */
 const int blast_fall=!post&&word(p+0x17b4)==50&&
    word(p+0x17ac)<=half(p+0x548)&&word(p+0x17ac)<=50&&
    !word(p+0x6e4)&&!word(p+0x6e8)&&word(p+0x16d4)==0x08000000;
 if(!hp&&((word(p+0x17ac)<=12&&word(p+0x17b4)==12)||blast_fall)&&
    (post?(action==0x701&&!word(p+0x17ac)):action==0x10102)&&
    registered_reaction_call(e,m,2,1)){
    return arena_motion_sample_flags(m,p,0xf64,5,mirror,1,8)||
           arena_motion_sample_flags(m,p,0xf6c,5,mirror,1,0x208);
 }
 /* 235338's side grab has its own SEQ100 interval. The original
  * 20A4CC decision belongs to the common power stage, including
  * suppression by 17CA. 20A524 saves HP before 28FB88 checks the
  * same interval again with the suppressed bit. */
 const unsigned seq=half(p+0x3ac);
 const int grab=(post||action==0x14b00)&&
    (word(p+0x16d4)==0x08000400||(post&&word(p+0x16d4)==0x08000000))&&
    registered_reaction_call(e,m,2,1)&&m->motion.frames==102&&
    (arena_motion_sample_flags(m,p,0xfec,10,mirror,5,seq)||
     ((post||word(p+0x17ac)==hp)&&seq==0x800&&half(p+0x17ca)==10&&
      issued_motion_interval(m,p,0xfec,0xff0,10,mirror,5,0x900)));
 if(post){
    const unsigned prior=word(p+0x17ac),debit=grab&&(seq&0x100u)?24u:12u;
    const int rising_grab=grab&&seq==0x920&&action==0x701;
    if(!prior||prior>half(p+0x548)||word(p+0x17b4)!=debit||
       (hp?((action!=0x101&&action!=0x20101&&!rising_grab)||prior!=hp+debit):(action!=0x701||prior>debit)))return 0;
 }
 if(grab)return 1;
 /* The evade ends before the idle rebind, leaving the D08
  * invocation and its last interval live for this frame. */
 if((post||!action)&&p[0x436]&&word(p+0x16d4)==0x08000000&&
    registered_reaction_call(e,m,0x42,1)&&m->motion.frames==40&&
    arena_motion_sample_flags(m,p,0xd08,3,0x40u|mirror,2,0))return 1;
 /* 219358's mode-seven escape retains the D10 pair, without the
  * previous release used by 213A58 for the same pair. */
 const unsigned status=word(p+0x16d4);
 const int escape=(post||action==0x11300||action==0x1011300)&&!(status&~0x08000000u);
 /* 218C48 can select a turn before the final D10 sample. */
 const int turning=(post||action==0x1000800)&&(status&~0x08000000u)==1;
 if((escape||turning)&&
    (post||word(p+0x16d0)==0x24200402)&&registered_reaction_call(e,m,2,0)&&
    arena_motion_sample_flags(m,p,0xd10,10,mirror,0,0))return 1;
 /* 211C08 installs the idle pair before 262AA8 can change the
  * action to escape. Until 219358, the old SEQ is still current. */
 if((post||action==0x10000||action==0x1300||action==0x1001300)&&
    word(p+0x16d4)==0x08000000&&registered_reaction_call(e,m,2,1)&&
    arena_motion_sample_flags(m,p,0xd18,10,mirror,0,0))return 1;
 /* 214298 picks D28/D30 for the full turn and D40/D48 for
  * the short one. The attack can interrupt either signed yaw. */
 if((status&~0x08000000u)==1&&registered_reaction_call(e,m,2,1)){
    if((post||action==0x10800)&&
       ((m->motion.frames==43&&arena_motion_sample_flags(m,p,0xd28,5,mirror,0,0))||
        (m->motion.frames==45&&arena_motion_sample_flags(m,p,0xd30,5,mirror,0,0))))return 1;
    if((post||action==0x1010800)&&m->motion.frames==15&&
       (arena_motion_sample_flags(m,p,0xd40,5,mirror,0,0)||
        arena_motion_sample_flags(m,p,0xd48,5,mirror,0,0)))return 1;
 }
 /* The long throw selects DC4+8 at rank five. 239B88 uses
  * 1044 in phase five before switching to 104C. */
 /* 22AE20 raw t1=0 releases the previous C1 through 2A84A8. */
 if((post||action==0x13400)&&status==0x08000000&&
    md3_throw_hands(e,p,m)&&registered_reaction_call(e,m,2,1)&&
    arena_motion_sample_pair(m,p,0xdc4,0xdcc,3,mirror,2,0))return 1;
 /* The held approach and lunge can be interrupted before either
  * distance/timeout test advances the phase. */
 /* The held36 phase calls use the same raw t1=0 release contract. */
 if(status==0x08000000&&(post||behavior==0x24200402)&&
    md3_throw_hands(e,p,m)&&registered_reaction_call(e,m,2,1)&&
    (((post||action==0x33600)&&m->motion.frames==25&&arena_motion_sample_flags(m,p,0xde4,3,mirror,0,0))||
     ((post||action==0x53600)&&m->motion.frames==33&&arena_motion_sample_flags(m,p,0xdec,3,mirror,0,0))))return 1;
 if((post||action==0x36300||action==0x46300)&&status==0x08000000&&
    registered_reaction_call(e,m,2,0)&&m->motion.frames==28&&
    arena_motion_sample_flags(m,p,0x103c,3,mirror,1,0))return 1;
 if((post||action==0x56300)&&status==0x08000000&&
    registered_reaction_call(e,m,2,0)&&m->motion.frames==22&&
    arena_motion_sample_flags(m,p,0x1044,3,mirror,0,0))return 1;
 /* 22AD10 returns to idle before the next bind. Its completed
  * close throw still owns DD0/DD4 after both objects were released. */
 if((post||!action)&&p[0x436]&&word(p+0x16d4)==0x08000000&&
    !word(p+0x6e4)&&!word(p+0x6e8)&&registered_reaction_call(e,m,2,1)&&
    arena_motion_sample_flags(m,p,0xdd0,3,mirror,2,0))return 1;
 /* A later published PL00 contact can interrupt the first recoil.
  * 24DB6C changes only the reaction phase before the rear C1 call. */
 const unsigned power=word(p+0x17b4);
 if((power==12||power==24)&&(post||word(p+0x17ac)==hp+power||word(p+0x17ac)==hp)&&
    !(status&~0x08000001u)&&
    registered_reaction_call(e,m,0x42,1)){
    const unsigned mask=half(p+0x3ac);
    if((mask==0||mask==0x10)&&
       (((post||action==0x10101)&&
          (arena_motion_sample_flags(m,p,0x784,2,mirror,1,mask)||
           arena_motion_sample_flags(m,p,0x78c,2,mirror,1,mask)))||
        ((post||action==0x30101)&&arena_motion_sample_flags(m,p,0x540,2,0x40u|mirror,1,mask))))return 1;
 }
 return (post||action==0x76300)&&status==0x08000000&&
    registered_reaction_call(e,m,2,0)&&m->motion.frames==36&&
    (seq==0||seq==0xc000)&&arena_motion_sample_flags(m,p,0x104c,3,mirror,1,seq);
}

int gh_enemy_r101_em0f_kick_post(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 const gh_title_player_view *source=NULL;
 return enemy&&player&&!gh_hitarea_object_last_hit_actor(&enemy->hitareas.units[0],&source)&&
    source==player&&r101_em0f_kick(enemy,enemy->entry.object.view.bytes,1);
}

/* Original20A178 ->20A824 generic265 ->20BB40/431620[Give12-1]
 * ->20BBB0->20CA90: depleted HP enters01:07 without a counter roll.
 * This certificate is deliberately only the observed unamplified lethal12. */
static int r704_float_lethal_triangle(const gh_enemy_actor *enemy, const gh_title_player_view *player)
{
  if (!enemy || !player || !player->bytes || player->size < 0x600 || !enemy->entry.b.init ||
      !gh_enemy_r704_model(&enemy->entry.initialize.model.model) || !enemy->hitareas.created[0])
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const uint8_t *p = e->object.view.bytes;
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  gh_title_player_view *owner = NULL;
  const gh_title_player_view *source = NULL;
  if (body->fallback || body->group != 2 || body->size < 0x64 || body->state != e->b.init ||
      gh_hitarea_object_actor(body, &owner) || owner != &e->object.view ||
      gh_hitarea_object_last_hit_actor(body, &source) || source != player ||
      half(player->bytes + 0x2fe) != 0x100 || word(body->bytes + 0x60) != 3 ||
      half(body->bytes + 0x46) != 0x12 || word(body->bytes + 0x4c) != 12 || word(body->bytes + 0x40) ||
      half(body->bytes + 0x44) != 10 || enemy->entry.b.init->heat[0x10] || word(player->bytes + 0x5fc) ||
      p[0x17c3] || p[0x17b9] || p[0x17ba] || p[0x17bb] || p[0x17bc] || p[0x17bd] != 2 ||
      !(word(p + 0x16d4) & 0x20000000u) || (half(p + 0x3ac) & 0x12cu) || (word(p + 0x16d0) & 0x4000u) ||
      (word(p + 0x16d4) & 0x100040u))
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  /* Give12 can interrupt the last 247B18 clip before the float starts. */
  const int split = m->blend_frames == 3;
  const size_t row = split ? 0x3778 : 0x38b8;
  if (m != e->initialize.model.model.motion_owner || !m->bound || !m->complete || !m->sequence_valid ||
      m->flags || (!split && m->blend_frames != 10) || m->b.resource != e->resource.bytes ||
      m->b.resource_bytes != e->resource.file_extent ||
      m->motion.offset != word(e->resource.bytes + row) ||
      m->sequence_offset != word(e->resource.bytes + row + 4) ||
      !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0))
    return 0;
  const int active = split ? word(p + 0x2f4) == 0x39a00u
                           : half(p + 0x2f4) == 0x9c00 && p[0x2f6] <= 5 && p[0x2f7] <= 1;
  const unsigned hp = half(p + 0x54a);
  if (hp)
    return hp <= 12 && active;
  return word(p + 0x17ac) > 0 && word(p + 0x17ac) <= 12 && word(p + 0x17b4) == 12 &&
         (active || word(p + 0x2f4) == 0x701);
}

static int triangle_take_supported(const gh_enemy_actor *enemy, const uint8_t *actor, uint16_t effect) {
  if (effect == 0x12 && gh_enemy_r704_model(&enemy->entry.initialize.model.model)) {
    const gh_title_player_view *source = NULL;
    if (!gh_hitarea_object_last_hit_actor(&enemy->hitareas.units[0], &source) &&
        r704_float_lethal_triangle(enemy, source))
      return 1;
  }
    if(effect==0x12&&word(actor+0x564)==0x20f)return r101_em0f_kick(enemy,actor,0);
    if(effect==0x12&&word(actor+0x564)==0x227&&(word(actor+0x2f4)&~0x01000000u)==0x16900u){
        const gh_hitarea_object *body=&enemy->hitareas.units[0];const gh_title_player_view *source=NULL;
        if(!gh_hitarea_object_last_hit_actor(body,&source)&&armed_em27_guard_kick(enemy,body,source,0))return 1;
    }
    if(effect==0x12&&attached_exchange_kick(enemy,actor))return 1;
    return effect==0x12&&(registered_default_triangle_owner(enemy,actor,effect)||registered_room363_triangle_contact(enemy,actor,effect)||gh_enemy_em0a_triangle_take(enemy,actor)||gh_enemy_em27_triangle_take(enemy,actor)||r100_stamp19(enemy,actor)||r100_stamp20(enemy,actor)||
        r100_stamp8(enemy,actor)||r100_at2_em03(enemy,actor)||r104_em03_damage_receiver(enemy,actor)||
        r100_west_em00(enemy,actor)||r100_west_em02_em03(enemy,actor)||
        r103_arena_punch_target(enemy,word(actor+0x564))||r103_arena_em0a(enemy,actor)||
        r103_boss_player_strike_target(enemy,actor)||r200_em02_triangle(enemy,actor)||r200_em1a_triangle(enemy,actor));
}

/* 114120 and 1142E0 publish the same centered Give on both sides. */
static int centered_heat_give(const gh_title_player_view *player)
{
 if(player->size<=0x1684||player->bytes[0x1684]!=1)return 0;
 const uint8_t *src=player->bytes;
 for(unsigned i=0;i<2;i++)
    if(word(src+0x1660+i*4)!=0x17||word(src+0x1668+i*4)!=5||
       word(src+0x1670+i*4)!=0x2a||word(src+0x1678+i*4)||half(src+0x1680+i*2)!=10)return 0;
 return 1;
}

/* 2581FC keeps 5F0/5F4 bound while 114120 supplies Give2A.
 * 20C8D8 replaces the action with 0101 before the impact callbacks. */
static int card_stun_activation_clip(const gh_enemy_actor *enemy,const uint8_t *p)
{
 if(!card_stun_interval(enemy,p))return 0;
 const unsigned hp=half(p+0x54a),before=word(p+0x17ac),power=word(p+0x17b4);
 if(!hp||before>half(p+0x548))return 0;
 /* 20A5DC updates 17AC before 28FB88. 17B4 still holds Give07. */
 if(before==hp)return word(p+0x2f4)==0x10f01u&&power==6&&half(p+0x17ca)==10;
 if(before!=hp+power)return 0;
 return (word(p+0x2f4)==0x10f01u&&(power==6||power==5))||
    (word(p+0x2f4)==0x101u&&power==5);
}

/* 21A654 selects 18C/19C for the long unarmed attack. The sampled
 * recovery interval and its original C1 survive 20C8D8 writing 0101.
 * Authenticate that same Take for the later stun and impact calls. */
/* The placed EM27 retains its own exchanged item. 114120 can
 * interrupt 234D30 after the critical interval, including SEQ01. */
static int placed_em27_activation(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 const gh_enemy_entry *e=&enemy->entry;
 const uint8_t *p=e->object.view.bytes;
 const gh_actor_motion *m=&enemy->motion.motion;
 if(!e->b.work||e->b.work->room!=0x101||!gh_enemy_entry_model_is_placed_em27(&e->initialize.model.model)||
    !gh_enemy_entry_has_exchange_item(e)||!registered_em27_contact_owner(enemy,p)||!centered_heat_give(player)||
    !owned_reaction_invocation(enemy)||word(p+0x16d0)!=0x04200a02u||
    word(p+0x16d4)!=0x08000000u||!half(p+0x54a))return 0;
 const unsigned flags=half(p+0x3ac),action=word(p+0x2f4);
 const int post=action==0x101&&word(p+0x17b4)==5&&
     word(p+0x17ac)==half(p+0x54a)+5u&&word(p+0x17ac)<=half(p+0x548);
 if((action==0x11600u||post)&&m->motion.frames==96)
    return !flags&&m->sequence_time>60&&m->sequence_time<96&&
        arena_motion_sample_pair(m,p,0x138,0x140,10,m->flags,8,0);
 return (action==0x14b00u||post)&&m->motion.frames==61&&m->sequence_time>25&&
    m->sequence_time<44&&flags<=1&&arena_motion_sample_pair(m,p,0x50c,0x514,10,m->flags,4,flags);
}

/* 114120 publishes the same centered Give on the R105 exchange.
 * An idle choice still owns 98/9C. After the last contact, 21FD50
 * and 235338 retain their own empty or recovery interval until Move. */
static int r105_em27_activation_sample(const gh_enemy_actor *enemy,const uint8_t *p)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 const unsigned action=word(p+0x2f4);
 const int post=action==0x101u;
 if(!gh_enemy_entry_model_is_r105_em27(m->b.model)||!gh_enemy_entry_has_exchange_item(&enemy->entry)||
    p[0x622]||p[0x17b8]!=2||!half(p+0x54a)||half(p+0x54a)>half(p+0x548)||
    word(p+0x16d4)!=0x08000000u||!registered_reaction_invocation(&enemy->entry,m,2u)||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
 if((post||action==0x1500u||action==0x1600u)&&
    (word(p+0x16d0)==0x04200402u||(post&&word(p+0x16d0)==0x04200002u))&&
    arena_motion_sample(m,p,0x98,10,0,0))return 1;
 if(word(p+0x16d0)!=0x04200002u)return 0;
 return ((post||action==0x11600u)&&arena_motion_sample_flags(m,p,0x138,10,m->flags,8,0xc0))||
    ((post||action==0x14b00u)&&arena_motion_sample_flags(m,p,0x50c,10,m->flags,4,0x10));
}

static int registered_default_heat_activation(const gh_enemy_actor *enemy,
    const gh_title_player_view *player)
{
    const gh_hitarea_object *body=&enemy->hitareas.units[0];
    const gh_actor_motion *m=&enemy->motion.motion;
    const uint8_t *p=enemy->entry.object.view.bytes;
    const int balcony=gh_enemy_entry_model_is_r103_balcony(&enemy->entry.initialize.model.model);
    if(!registered_player_take_mode(enemy,body,player,balcony?0x204:0x202,1)||
       word(player->bytes+0x2f4)!=0x00010800u||word(player->bytes+0x15f4)!=0x10||
       half(body->bytes+0x46)!=0x2a||half(body->bytes+0x44)!=10||word(body->bytes+0x4c)!=5)return 0;
    if(word(p+0x2f4)==0x0101u){
        if(!half(p+0x54a)||word(p+0x17ac)!=half(p+0x54a)+5u||word(p+0x17b4)!=5)return 0;
    }
    if(enemy->entry.request.dependency_kind==0x203)return registered_em03_attached_sample(enemy,p,0x2a);
    if(word(p+0x564)==0x227&&placed_em27_activation(enemy,player))return 1;
    if(word(p+0x564)==0x227)return registered_em27_contact_owner(enemy,p)&&centered_heat_give(player)&&
        m->b.model->motion_owner==m&&
        (r105_em27_activation_sample(enemy,p)||
         ((word(p+0x2f4)==0x11600u||((word(p+0x2f4)==0x11500u||word(p+0x2f4)==0x14200u)&&gh_enemy_entry_model_is_r101_wave4(m->b.model))||
           (balcony&&(word(p+0x2f4)==0x11500u||
            word(p+0x2f4)==0x14b00u)))?em27_activation_clip(m->b.model):
            em27_activation_post(m->b.model)||card_stun_activation_clip(enemy,p)));
    if(enemy->entry.request.dependency_kind!=0x200||!registered_default_heat_owner(enemy)||
       (word(p+0x2f4)!=0x0101u&&word(p+0x2f4)!=0x00011500u)||
       word(p+0x16d0)!=0x04200002u||word(p+0x16d4)!=0x08000400u||
       p[0x17bc]!=1||p[0x17bd]!=1||!owned_reaction_invocation(enemy))return 0;
    /* 20A4D0 and 20A53C test SEQ100 for amplification. SEQ800 alone
     * also occurs before the first active swing in 21ACD4/21AD2C.
     * Check the completed sample even when +430 has advanced into
     * an active interval. Keep the live attack and SEQ100 paths out. */
    const float t=m->sequence_time;
    if(half(p+0x3ac)==0x800)
        return t>=0&&((t<=19&&arena_motion_sample(m,p,0x18c,10,4,0x800))||
                      (t<16&&arena_motion_sample(m,p,0x19c,10,5,0x800)));
    return em00_heat_swing_sample(m,p)||
           (t>19&&t<=31&&arena_motion_sample(m,p,0x18c,10,4,t<28?0:0x10))||
           (t>22&&t<=36&&arena_motion_sample(m,p,0x19c,10,5,t<31?0:0x10));
}

const gh_md2_attack_track gh_md2_attacks[8]={
    {0x93c,58,4},{0x8d8,91,6},{0x918,54,4},{0x8cc,61,5},
    {0x924,71,4},{0x930,105,4},{0x8f0,51,4},{0x8e4,77,7}
};

/* Give07 can exhaust an enemy turning on 830 or starting 93C or 8CC.
 * In both cases SEQ100 and SEQ8 are clear. Reuse the issued sample
 * before and after 20BB9C changes the receiver to standing death. */
static int r103_md2_ordinary_final_sample(const gh_actor_motion *m, const uint8_t *p, int post)
{
  if (!(m->sequence_time >= 0 && m->sequence_time < m->motion.frames))
    return 0;
  if (m->motion.frames == 79)
    return (post ||
            (word(p + 0x2f4) == 0x30000u && word(p + 0x16d0) == 0x04000402u && !word(p + 0x16d4))) &&
           arena_motion_sample(m, p, 0x830, 10, 0, 0);
  if (!post &&
      (word(p + 0x2f4) != 0x11500u || word(p + 0x16d0) != 0x04200002u || word(p + 0x16d4) != 0x08000400u))
    return 0;
  return (m->motion.frames == 58 && arena_motion_sample(m, p, 0x93c, 10, 4, 0x800)) ||
         (m->motion.frames == 61 && arena_motion_sample(m, p, 0x8cc, 10, 5, 0x8800));
}

/* 25E8D4 draws once and replaces the current attack with ACC/AD4.
 * By this point 1FDFD8 can have consumed the original body contact.
 * Keep the attack's issued C1, mirror, actual SEQ and saturated debit. */
int gh_enemy_r103_md2_lethal_attack(const gh_enemy_actor *enemy)
{
  if (!enemy)
    return 0;
  const uint8_t *p = enemy->entry.object.view.bytes;
  const gh_actor_motion *m = &enemy->motion.motion;
  if (!p || word(p + 0x2f4) != 2 || !gh_actor_motion_arena_md2_standing_death(&m->b) ||
      !owned_reaction_invocation(enemy) || m->flags != 2u * p[0x17c3] ||
      !(m->sequence_time >= 0 && m->sequence_time < m->motion.frames))
    return 0;
  const unsigned flags = half(p + 0x3ac);
  if (word(p + 0x17b4) == 3)
    return r103_md2_ordinary_final_sample(m, p, 1);
  return word(p + 0x17b4) == 6 && m->motion.frames == 51 && (flags == 0x900 || flags == 0x901) &&
         (arena_motion_sample_pair(m, p, 0x8f0, 0x8f4, 10, m->flags, 4, flags) ||
          arena_motion_sample_pair(m, p, 0x8f0, 0x8f8, 10, m->flags, 4, flags));
}

/* 21A538 selected row+8 at rank five. 20A4CC checks the 100 bit
 * of the already issued track. The other intervals can overlap it.
 * Keep the same motion and its mirror through 20A574. */
static int md2_melee_interruption(const gh_enemy_actor *enemy,const uint8_t *p)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 const unsigned flags=half(p+0x3ac);
 const int side=enemy->entry.request.appearance==6&&
    gh_enemy_entry_model_is_r101_slide_owner(&enemy->entry.initialize.model.model)&&side_pursuit_sample_owner(m,p);
 const int wide=side&&word(p+0x2f4)==0x14500u;
 if(!(flags&0x100u)||(!wide&&word(p+0x2f4)!=0x11500u)||word(p+0x16d4)!=0x08000400u||
    (!side&&(word(p+0x16d0)&~0x200u)!=0x04200002u)||p[0x17c3]>1||m->flags!=2u*p[0x17c3]||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames)||!owned_reaction_invocation(enemy))return 0;
 for(size_t i=0;i<sizeof(gh_md2_attacks)/sizeof(*gh_md2_attacks);i++){
    const gh_md2_attack_track *track=&gh_md2_attacks[i];
    if(wide&&track->row!=0x8f0)continue;
    if(m->motion.frames==track->frames&&arena_motion_sample_pair(m,p,track->row,track->row+8,
       10,m->flags,track->intervals,flags))return 1;
 }
 return 0;
}

/* PL00 114120 submits Give2A with the original shape17 attachment. */
/* 114120 publishes the centered Give on both sides. The completed
 * 21D0A0 attack sample remains bound until the reaction takes over. */
static int arena_md2_activation(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 const uint8_t *p=enemy->entry.object.view.bytes;
 const gh_hitarea_object *body=&enemy->hitareas.units[0];
 const gh_actor_motion *m=&enemy->motion.motion;
 if(!registered_r103_md2_take_mode(enemy,body,player,2,1)||!centered_heat_give(player)||
    word(player->bytes+0x2f4)!=0x10800u||word(player->bytes+0x15f4)!=0x10||
    half(body->bytes+0x46)!=0x2a||half(body->bytes+0x44)!=10||word(body->bytes+0x4c)!=5||
    word(p+0x16d0)!=0x04200002u||word(p+0x16d4)!=0x08000400u||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
 if(word(p+0x2f4)!=0x11500u&&!(word(p+0x2f4)==0x101u&&half(p+0x54a)&&
    word(p+0x17ac)==half(p+0x54a)+5u&&word(p+0x17b4)==5))return 0;
 for(size_t i=0;i<sizeof(gh_md2_attacks)/sizeof(*gh_md2_attacks);++i){
    const gh_md2_attack_track *track=&gh_md2_attacks[i];
    if(arena_motion_sample_flags(m,p,track->row,10,m->flags,track->intervals,0)||
       (track->row==0x8e4&&arena_motion_sample_flags(m,p,track->row,10,m->flags,track->intervals,0x8800)))return 1;
 }
 return 0;
}

/* 114120 can interrupt 8E4 on either side of the critical interval.
 * Keep the completed +41C sample until both Take and 271D5C consume it.
 * The manager clears 16D4 bit 400 before starting the reaction. */
static int street_md2_activation_sample(const gh_actor_model *model)
{
 if(!model||!model->work||model->work->room!=0x101||!model->motion_owner||
    model->root.size<=0x17c3||!gh_enemy_entry_model_has_registered_resource(model))return 0;
 const gh_enemy_entry *e=model->enemy_entry;
 const uint8_t *p=model->root.bytes;
 const gh_actor_motion *m=model->motion_owner;
 if(p!=e->object.view.bytes||!e->b.init||e->b.init->heat[0x10]!=1||
    e->request.dependency_kind!=0x20a||e->request.dependency_flags||word(p+0x564)!=0x20a||
    !gh_actor_motion_registered_em0a_resource(&m->b)||!registered_reaction_invocation(e,m,2u)||
    (word(p+0x16d0)&~0x200u)!=0x04200002u||p[0x17c3]>1||
    m->motion.frames!=77||!(m->sequence_time>=0&&m->sequence_time<77))return 0;
 const unsigned flags=half(p+0x3ac),action=word(p+0x2f4),hp=half(p+0x54a);
 if((flags&&flags!=0x4900)||!arena_motion_sample_pair(m,p,0x8e4,0x8e8+4u*p[0x17c3],10,m->flags,7,flags))return 0;
 const unsigned status=word(p+0x16d4);
 if(action==0x11500u)return status==0x08000400u;
 const unsigned previous=word(p+0x17ac);
 return (status&~0x400u)==0x08000000u&&previous&&previous<=half(p+0x548)&&word(p+0x17b4)==5&&
    (hp?(action==0x101&&previous==hp+5u):(action==0x301&&previous<=5));
}

int gh_enemy_md2_activation_critical(const gh_actor_model *model)
{
 return street_md2_activation_sample(model)&&word(model->root.bytes+0x2f4)!=0x11500u&&
    (half(model->root.bytes+0x3ac)&0x100u);
}

static int street_md2_activation(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 const gh_hitarea_object *body=&enemy->hitareas.units[0];
 return registered_player_take_mode(enemy,body,player,0x202,1)&&centered_heat_give(player)&&
    word(player->bytes+0x2f4)==0x10800u&&word(player->bytes+0x15f4)==0x10&&
    half(body->bytes+0x46)==0x2a&&half(body->bytes+0x44)==10&&word(body->bytes+0x4c)==5&&
    enemy->motion.motion.b.model->motion_owner==&enemy->motion.motion&&
    street_md2_activation_sample(enemy->motion.motion.b.model);
}

static int r103_heat_activation_contact(const gh_enemy_actor *enemy,
    const gh_title_player_view *player,uint16_t effect,int32_t power)
{
    const uint8_t *target=enemy->entry.object.view.bytes;
    const int side_em02=enemy->entry.b.work&&enemy->entry.b.work->room==0x101&&
        enemy->entry.request.appearance==6&&enemy->entry.request.entry_number==0x27&&
        enemy->entry.request.dependency_kind==0x202&&word(target+0x564)==0x202&&half(target+0x640)==0x27;
    return effect==0x2a&&power==5&&player->size>0x1684&&half(player->bytes+0x2f4)==0x0800&&
        player->bytes[0x1684]==1&&enemy->entry.b.init->heat[0x10]&&
        (word(player->bytes+0x15f4)&0x10u)&&
        ((r103_first_wave_em00(enemy)&&word(target+0x564)!=0x227)||r103_boss_player_strike_target(enemy,target)||side_em02||
         r101_wave4_em27(enemy,target)||registered_default_heat_activation(enemy,player)||
         arena_md2_activation(enemy,player)||street_md2_activation(enemy,player));
}

static int back_circle_contact(const gh_enemy_actor *enemy,
    const gh_title_player_view *player, uint16_t effect)
{
    const uint8_t *target=enemy->entry.object.view.bytes;
    return effect==0x0f&&half(player->bytes+0x2f4)==0x0b00&&
        word(player->bytes+0x5e8)==52&&
        (r103_boss_player_strike_target(enemy,target)||r104_em03_damage_receiver(enemy,target));
}

/* 1142E0 follows the previous Heat kick. When 20A5DC has only
 * refreshed 17AC, 17B4 still holds 12. The issued fall remains
 * bound through 20BAD4 and the 271D7C impact call. */
static int north_fall_exhaustion(const gh_enemy_actor *enemy,const uint8_t *p,
 const gh_title_player_view *player)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 const unsigned action=word(p+0x2f4),hp=half(p+0x54a),saved=word(p+0x17ac),power=word(p+0x17b4);
 if(!enemy->entry.b.work||enemy->entry.b.work->room!=0x101||!registered_em27_contact_owner(enemy,p)||
    !gh_enemy_entry_model_is_placed_em27(m->b.model)||!gh_enemy_entry_has_exchange_item(&enemy->entry)||
    !centered_heat_give(player)||!hp||saved>half(p+0x548)||p[0x17b8]!=2||p[0x17c3]>1||p[0x622]||
    word(p+0x6ec)||(!em27_mode_behavior(m->b.model,p,0x04201182u)&&
     !(action==0x301u&&em27_mode_behavior(m->b.model,p,0x04200182u)))||word(p+0x16d4)!=0x08000000u||
    !isfinite(number(p+0x17cc))||number(p+0x17cc)<=0||!owned_reaction_invocation(enemy)||
    !arena_motion_sample_flags(m,p,p[0x17c3]?0x5e8:0x5e0,5,2u*p[0x17c3],3,4))return 0;
 if(power==5)return (action==0x10701u||action==0x301u)&&saved==hp+5u;
 return action==0x10701u&&power==12&&(saved==hp+24u||(saved==hp&&half(p+0x17ca)==10));
}

/* 114358..1143A8 publishes the centered box on both PL00 sides. The
 * last skill number can still describe the preceding Triangle attack.
 * The card carrier retains the 24DC38 pair until Move starts again. */
/* 1142E0 can catch 21FD50's active combo or 21A538's windup.
 * 20A4CC awards Heat for SEQ100, but Give2A skips doubling.
 * Keep the interrupted pair through the 20C8D8 reaction change. */
static int wave4_attack_expiry(const gh_actor_model *model)
{
 if(!gh_enemy_entry_model_is_r101_wave4(model)||!gh_enemy_entry_has_exchange_item(model->enemy_entry)||
    !model->motion_owner||model->root.size<=0x17c3)return 0;
 const gh_enemy_entry *e=model->enemy_entry;
 const gh_actor_motion *m=model->motion_owner;
 const uint8_t *p=model->root.bytes;
 const unsigned action=word(p+0x2f4),hp=half(p+0x54a),previous=word(p+0x17ac);
 if(!e->b.init||e->b.init->heat[0x10]||!hp||p[0x622]||p[0x17b8]!=2||
    previous>half(p+0x548)||!registered_reaction_invocation(e,m,2u)||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
 const int post=action==0x101u;
 const int combo=(post||action==0x11600u)&&street_active_combo(m,p);
 const int windup=(post||action==0x11500u)&&half(p+0x3ac)==0x880&&
    card_behavior(p,0x24200002u)&&!word(p+0x6ec)&&p[0x17c3]<=1&&
    (word(p+0x16d4)==0x08000400u||(post&&word(p+0x16d4)==0x08000000u))&&
    arena_motion_sample_pair(m,p,0x150,0x158,10,2u*p[0x17c3],5,0x880);
 return (combo||windup)&&((!post&&word(p+0x17b4)==12&&
    (previous==hp+24u||(previous==hp&&half(p+0x17ca)==10)))||
    (word(p+0x17b4)==5&&previous==hp+5u));
}

static int registered_card_exhaustion(const gh_enemy_actor *enemy,const uint8_t *p,
 const gh_title_player_view *player)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 if(!registered_em27_contact_owner(enemy,p)||word(p+0x560)!=0x3e3||p[0x17b8]!=2||p[0x622]||
    !owned_reaction_invocation(enemy)||
    !gh_effect_registered_r101_em27_short_owner(m->b.model,&enemy->entry.object.view)||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames)||
    word(p+0x16d0)!=0x04200002u||word(p+0x16d4)!=0x08000000u||
    !front_recoil_sample(m,p,half(p+0x3ac))||!centered_heat_give(player))return 0;
 const unsigned action=word(p+0x2f4),hp=half(p+0x54a),saved=word(p+0x17ac),power=word(p+0x17b4);
 if(!hp||saved>half(p+0x548))return 0;
 if(power==5)return (action==0x10101u||action==0x101u)&&saved==hp+5u;
 return action==0x10101u&&power==12&&(saved==hp+24u||(saved==hp&&half(p+0x17ca)==10));
}

/* 1142E0 can hit an MD2 target still in 24DD3C. While processing
 * 20A5DC, +17AC has already been refreshed but +17B4 is still the kick. */
/* 1142E0 can catch a braced 235670 before its first 800 sample.
 * 20B3A8 tests HP after the debit. At zero, 431620[2A-1] dispatches
 * to 20BC2C without the live brace return or a counter draw. */
static int arena_md2_exhausted_grab(const gh_enemy_actor *enemy,const uint8_t *p)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 const unsigned hp=half(p+0x54a),saved=word(p+0x17ac),power=word(p+0x17b4);
 const unsigned action=word(p+0x2f4);
 /* The timer sweep drops the attack and brace bits before Move. */
 const int released=action==0x301&&word(p+0x16d0)==0x04200002u&&word(p+0x16d4)==0x08000000u;
 if((!released&&(word(p+0x16d0)!=0x04a00002u||word(p+0x16d4)!=0x08000400u))||
    p[0x17c3]||p[0x436]||m->motion.frames!=108||!(m->sequence_time>=0&&m->sequence_time<11)||
    !arena_motion_sample(m,p,0xc5c,10,4,0)||saved>half(p+0x548))return 0;
 if(!hp)return power==5&&saved&&saved<=5&&(action==0x14b00||action==0x301);
 return hp<=5&&power==12&&action==0x14b00&&
    (saved==hp+24||(saved==hp&&half(p+0x17ca)==10));
}

static int registered_md2_exhaustion(const gh_enemy_actor *enemy,const uint8_t *p,
 const gh_title_player_view *player)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 const int arena=r103_arena_em0a(enemy,p);
 const int side=enemy->entry.request.appearance==6&&
    gh_enemy_entry_model_is_r101_slide_owner(&enemy->entry.initialize.model.model)&&side_pursuit_sample_owner(m,p);
 if(word(p+0x564)!=0x20a||!centered_heat_give(player)||
    (arena?!registered_r103_md2_take_owner(enemy,&enemy->hitareas.units[0],player):
     (!side&&enemy->entry.b.work->room!=0x105)||!registered_md2_player_ledger(enemy,&enemy->hitareas.units[0],player))||
    !owned_reaction_invocation(enemy)||!(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
 if(arena&&arena_md2_exhausted_grab(enemy,p))return 1;
 if(!side&&(word(p+0x16d0)&~0x200u)!=0x04200002u)return 0;
 /* 1142E0 can reach the other MD2 during 21A538 while the first
  * opponent is falling. The old 8E4 and attack bit survive Take. */
 const int melee=side?
    (word(p+0x16d4)==0x08000400u||(word(p+0x2f4)==0x101u&&word(p+0x16d4)==0x08000000u))&&
     arena_motion_sample_pair(m,p,0x8e4,0x8ec,10,m->flags,7,0):
    arena&&word(p+0x16d4)==0x08000400u&&arena_motion_sample(m,p,0x8e4,10,7,0);
 if(side&&!melee)return 0;
 const int landed=arena&&word(p+0x16d4)==0x08000000u&&arena_motion_sample(m,p,0xb44,5,1,0x208);
 if(!melee&&!landed&&(word(p+0x16d4)!=0x08000000u||!md2_front_recoil_sample(m,p)))return 0;
 const unsigned action=word(p+0x2f4),hp=half(p+0x54a),saved=word(p+0x17ac),power=word(p+0x17b4);
 if(saved>half(p+0x548))return 0;
 /* 20A524 saves the pre-debit HP before 28FB88. 20A5DC replaces
  * the prior Give12 with Give2A's power after returning. */
 if(landed){
    if(hp)return 0;
    if(power==5)return !saved&&(action==0x10102u||action==0x1301u);
    return action==0x10102u&&power==12&&(saved?saved<=24:half(p+0x17ca)==10);
 }
 if(melee){
    if(!hp)return 0;
    if(power==5)return saved==hp+5u&&(action==0x11500u||action==0x101u);
    return action==0x11500u&&power==12&&(saved==hp+24u||(saved==hp&&half(p+0x17ca)==10));
 }
 if(!hp)return power==5&&saved&&saved<=5&&(action==0x10101u||action==0x301u);
 if(power==5)return (action==0x10101u||action==0x101u)&&saved==hp+5u;
 return action==0x10101u&&power==12&&(saved==hp+24u||(saved==hp&&half(p+0x17ca)==10));
}

/* 1142E0 can arrive before the outgoing 24C574 reaction finishes.
 * The last punch preceded the gauge clearing. The centered Give2A
 * uses its own five-point power once 20A5DC updates the ledger. */
static int r105_em27_exhaustion(const gh_enemy_actor *enemy,const uint8_t *p,
 const gh_title_player_view *player)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 if(!gh_enemy_entry_model_is_r105_em27(m->b.model)||!registered_em27_contact_owner(enemy,p)||
    !gh_enemy_entry_has_exchange_item(&enemy->entry)||!centered_heat_give(player)||
    !owned_reaction_invocation(enemy)||p[0x622]||p[0x17b8]!=2||m->flags||
    word(p+0x16d0)!=0x04200002u||!(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
 const unsigned hp=half(p+0x54a),saved=word(p+0x17ac),power=word(p+0x17b4),action=word(p+0x2f4);
 if(!hp||saved>half(p+0x548))return 0;
 const int post=action==0x101u;
 const unsigned status=word(p+0x16d4);
 const int short_clip=(post||action==0x10001u)&&status==0x08000000u&&
    (arena_motion_sample(m,p,0x2d0,2,0,0)||arena_motion_sample(m,p,0x2d8,2,0,0));
 const int grab=(post||action==0x14b00u)&&
    (status==0x08000400u||(post&&status==0x08000000u))&&md0_grab_windup(m,p);
 if(!short_clip&&!grab)return 0;
 if(power==5)return saved==hp+5u;
 return !post&&(power==3||power==4||power==6)&&
    (saved==hp+power*2||(saved==hp&&half(p+0x17ca)==10));
}

/* 1142E0 can interrupt the MD0 19C attack while the alternate
 * sequence still publishes 0x802. 20C8D8 keeps this binding
 * until Move consumes the standing reaction. */
static int street_md0_exhaustion_swing(const gh_enemy_actor *enemy,const uint8_t *p,
 const gh_title_player_view *player)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 return enemy->entry.request.dependency_kind==0x200&&!enemy->entry.initialize.model.occurrence&&
    enemy->entry.b.init&&!enemy->entry.b.init->heat[0x10]&&registered_default_heat_owner(enemy)&&
    centered_heat_give(player)&&owned_reaction_invocation(enemy)&&
    unarmed_street_fall(enemy,p,0x04300002u)&&word(p+0x16d4)==0x08000400u&&
    (word(p+0x2f4)==0x11500u||word(p+0x2f4)==0x101u)&&
    m->sequence_time>=0&&m->sequence_time<m->motion.frames&&
    arena_motion_sample_pair(m,p,0x19c,0x1a4,10,0,5,0x802);
}

/* The unarmed MD1 is still swinging when the exhaustion box overlaps
 * it. 20BCE8 ignores the attack latch at +16D4 bit 10. */
static int r105_md1_exhaustion_swing(const gh_enemy_actor *enemy,const uint8_t *p,
 const gh_title_player_view *player)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 const unsigned flags=half(p+0x3ac);
 return enemy->entry.b.work->room==0x105&&enemy->entry.request.dependency_kind==0x203&&
    registered_default_heat_owner(enemy)&&centered_heat_give(player)&&owned_reaction_invocation(enemy)&&
    (word(p+0x2f4)==0x11500u||word(p+0x2f4)==0x101u)&&word(p+0x16d0)==0x04200002u&&
    word(p+0x16d4)==0x08000400u&&
    m->sequence_time>=0&&m->sequence_time<m->motion.frames&&!m->flags&&
    ((flags==0x80&&arena_motion_sample(m,p,0x69c,10,5,flags))||
     (!flags&&arena_motion_sample(m,p,0x6dc,10,4,flags)));
}

static int registered_heat_exhaustion_contact(const gh_enemy_actor *enemy,
 const gh_title_player_view *player,uint16_t effect,int32_t power)
{
 if(effect!=0x2a||power!=5||!enemy||!enemy->entry.b.work)return 0;
 const uint8_t *p=enemy->entry.object.view.bytes;const gh_hitarea_object *body=&enemy->hitareas.units[0];
 const int exchanged=enemy->entry.b.work->room==0x102&&registered_em27_contact_owner(enemy,p)&&
    half(p+0x640)==4&&!p[0x1650]&&(word(p+0x16c4)==0||word(p+0x16c4)==2);
 const int arena=r103_arena_em0a(enemy,p);
 return (arena?registered_player_take(enemy,body,player,0x204):registered_player_ledger(enemy,body,player))&&
    player->size>0x1684&&word(player->bytes+0x2f4)==0x00010900&&player->bytes[0x1684]==1&&
    (word(player->bytes+0x15f4)&0x10u)&&half(body->bytes+0x46)==0x2a&&
    half(body->bytes+0x44)==10&&word(body->bytes+0x4c)==5&&
    ((enemy->entry.b.work->room==0x105&&word(p+0x564)==0x203&&(word(p+0x16d4)&0x400u)?
       r105_md1_exhaustion_swing(enemy,p,player):registered_default_heat_owner(enemy))||
     exchanged||registered_md2_exhaustion(enemy,p,player)||
     (enemy->entry.b.work->room==0x105&&r105_em27_exhaustion(enemy,p,player))||
     (enemy->entry.b.work->room==0x101&&((registered_em27_contact_owner(enemy,p)&&centered_heat_give(player)&&
       wave4_attack_expiry(&enemy->entry.initialize.model.model))||registered_card_exhaustion(enemy,p,player)||
       north_fall_exhaustion(enemy,p,player))));
}

/* 1142E0 delivers Give2A after 2A9CC8 has cleared Heat. The same
 * packet can catch the outgoing swing or a completed SEQ208 landing. */
static int side_md0_exhaustion(const gh_enemy_actor *enemy,const uint8_t *p,
 const gh_title_player_view *player)
{
 if(!enemy||!p||!player||enemy->entry.request.dependency_kind!=0x200||
    enemy->entry.request.appearance!=6||enemy->entry.object.view.bytes!=p||
    !registered_heat_exhaustion_contact(enemy,player,0x2a,5)||!centered_heat_give(player)||
    !owned_reaction_invocation(enemy)||!side_pursuit_sample_owner(&enemy->motion.motion,p))return 0;
 const gh_actor_motion *m=&enemy->motion.motion;
 const unsigned flags=half(p+0x3ac),action=word(p+0x2f4);
 if(flags==0x208)return !half(p+0x54a)&&(action==0x10102u||action==0x1301u)&&
    word(p+0x16d4)==0x08000000u&&gh_actor_motion_registered_md0_wave_counter(&m->b)&&
    default_landed_sample_flags(m,p,m->flags);
 return (action==0x11500u||action==0x301u)&&(flags==0x840||flags==0x800)&&
    (word(p+0x16d4)==0x08000400u||(action==0x301u&&word(p+0x16d4)==0x08000000u))&&
    side_md0_short_sample(m,p);
}

int gh_enemy_md2_activation_reaction(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 if(!enemy||!player||!player->bytes||!enemy->entry.object.view.bytes||enemy->entry.object.view.size<=0x17c3)return 0;
 const unsigned action=word(enemy->entry.object.view.bytes+0x2f4);
 return (action==0x101u||action==0x301u)&&street_md2_activation(enemy,player);
}

int gh_enemy_md0_exhaustion_reaction(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 if(!enemy||!player||!enemy->entry.object.view.bytes||enemy->entry.object.view.size<=0x17cb)return 0;
 const uint8_t *p=enemy->entry.object.view.bytes;
 unsigned action=word(p+0x2f4),prior=word(p+0x17ac);
 return !half(p+0x54a)&&word(p+0x17b4)==5&&prior<=half(p+0x548)&&
    (action==0x1301?!prior:action==0x301&&prior&&prior<=5)&&side_md0_exhaustion(enemy,p,player);
}

int gh_enemy_md2_landed_wave(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 return enemy&&player&&player->bytes&&enemy->entry.object.view.bytes&&
    enemy->entry.object.view.size>0x17cb&&word(enemy->entry.object.view.bytes+0x2f4)==0x1301u&&
    registered_heat_exhaustion_contact(enemy,player,0x2a,5)&&
    registered_md2_exhaustion(enemy,enemy->entry.object.view.bytes,player);
}

int gh_enemy_md2_exhaustion_launch(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 if(!enemy||!player)return 0;
 const uint8_t *p=enemy->entry.object.view.bytes;
 return p&&enemy->entry.object.view.size>0x17c3&&word(p+0x2f4)==0x301&&
    !half(p+0x54a)&&word(p+0x564)==0x20a&&word(p+0x17b4)==5&&
    registered_heat_exhaustion_contact(enemy,player,0x2a,5)&&registered_md2_exhaustion(enemy,p,player);
}

int gh_enemy_heat_exhaustion_post(const gh_enemy_actor *enemy,const uint8_t *p,
 const gh_title_player_view *player)
{
 return enemy&&enemy->entry.object.view.bytes==p&&
    registered_heat_exhaustion_contact(enemy,player,0x2a,5)&&
    (word(p+0x2f4)==0x101||(word(p+0x2f4)==0x301&&north_fall_exhaustion(enemy,p,player)))&&
    half(p+0x54a)>0&&word(p+0x17ac)==half(p+0x54a)+5u&&word(p+0x17b4)==5;
}

int gh_enemy_em27_activation_take(const gh_enemy_actor *enemy,const uint8_t *p,
 const gh_title_player_view *player)
{
 return enemy&&p&&enemy->entry.object.view.bytes==p&&enemy->entry.object.view.size>=0x17c4&&
    word(p+0x2f4)==0x101u&&word(p+0x564)==0x227&&registered_default_heat_activation(enemy,player);
}

/* 1142E0 sends the same Give2A at the start of the exhaustion clip.
 * The Heat manager has already cleared active mode through 1239E4 -> 2A9CC8. */
static int r103_heat_exhaustion_contact(const gh_enemy_actor *enemy,
    const gh_title_player_view *player,uint16_t effect,int32_t power)
{
    const uint8_t *target=enemy->entry.object.view.bytes;
    const int side_em00=enemy->entry.b.work&&enemy->entry.b.work->room==0x101&&
        enemy->entry.request.appearance==6&&enemy->entry.request.entry_number==0x18&&
        enemy->entry.request.dependency_kind==0x200&&word(target+0x564)==0x200&&half(target+0x640)==0x18;
    const int side_em03=enemy->entry.b.work&&enemy->entry.b.work->room==0x101&&
        enemy->entry.request.appearance==6&&enemy->entry.request.entry_number==0x28&&
        enemy->entry.request.dependency_kind==0x203&&word(target+0x564)==0x203&&half(target+0x640)==0x28;
    return effect==0x2a&&power==5&&(r103_boss_player_strike_target(enemy,target)||side_em00||side_em03||
        registered_heat_exhaustion_contact(enemy,player,effect,power))&&player->size>0x1684&&
        word(player->bytes+0x2f4)==0x00010900u&&player->bytes[0x1684]==1&&
        !enemy->entry.b.init->heat[0x10];
}

/* 11B2E8..11B330 sets both sides to shape17 / Give2A / power10,
 * mode zero. 114120 and 1142E0 instead publish power5 with mode one. */
static int wake_kick_packet(const gh_title_player_view *player,const gh_hitarea_object *body,uint32_t action)
{
    const uint8_t *src=player->bytes;
    if(player->size<=0x1684||word(src+0x2f4)!=action||src[0x1684]||
       half(body->bytes+0x46)!=0x2a||half(body->bytes+0x44)!=10||word(body->bytes+0x4c)!=10)return 0;
    for(unsigned i=0;i<2;i++)
        if(word(src+0x1660+4*i)!=0x17||word(src+0x1668+4*i)!=10||word(src+0x1670+4*i)!=0x2a||
           word(src+0x1678+4*i)||half(src+0x1680+2*i)!=10)return 0;
    return 1;
}

/* 22C4FC and 22CCD8 pass flags=0 and release=0 even when
 * +17C3 still holds the mirror of an earlier attack. */
static int twin_paired_stride(const gh_enemy_actor *enemy,const uint8_t *p)
{
    const gh_actor_motion *m=&enemy->motion.motion;
    return word(p+0x16d4)==0x08001004u&&!p[0x436]&&m->motion.frames==36&&
        m->sequence_time>=0&&m->sequence_time<35&&registered_reaction_call(&enemy->entry,m,0,0)&&
        motion_sample_data(m,p,0x10c0,0x10c8,10,0,0,0);
}

/* 11B2E8 publishes the same mode-zero Give2A10 during a plain
 * sweep recovery or early rear evade. These ownC1 samples survive the
 * standing20C8D8 reaction; no current skill or player HP selects power. */
static int registered_twin_recovery_wake(const gh_enemy_actor *enemy,
    const gh_title_player_view *player,const uint8_t *p,const gh_hitarea_object *body,
    const gh_actor_motion *m,unsigned stamp,unsigned action,int post)
{
    if(word(player->bytes+0x15f4)!=0x20u||p[0x17c3]>1||
       word(p+0x16d4)!=0x08001000u||half(p+0x3ac)||p[0x436]||
       !owned_reaction_invocation_flags(enemy,0x42u)||m->blend_frames!=3||
       !isfinite(number(p+0x17cc))||number(p+0x17cc)>0||
       (post&&word(p+0x17ac)>half(p+0x548)))return 0;
    if((post||action==0x01011700u)&&gh_twin_sweep_row(m,p)==0x1b30){
        float next;
        /* Both 11B280 input paths publish the same two hand packets. */
        const uint32_t wake=word(player->bytes+0x2f4);
        return (wake==0x10401u||wake==0x01010401u)&&wake_kick_packet(player,body,wake)&&
            m->sequence_time>29&&
            m->sequence_window==1&&m->sequence_rate_bits==0x3f800000u&&
            word(p+0x444)==0x3f800000u&&word(p+0x3a8)==0x3f800000u&&
            m->step_dt==1&&word(p+0x440)==0x3f800000u&&
            gh_twin_next_cursor(m,&next)&&!memcmp(p+0x430,&next,4);
    }
    return stamp&&(post||action==0x01010a00u)&&wake_kick_packet(player,body,0x01010401u)&&
        gh_twin_rear_evade_sample(m,p)&&gh_actor_motion_fast_cursor(m,p,m->motion.frames);
}

/* 11B280 also reaches 11B2E8 through held input with variant zero.
 * The twins' approach binds the fast 10C8 SEQ with release_previous=0.
 * 20C8D8 changes the action only, leaving that sample for 271810. */
static int registered_twin_inactive_wake(const gh_enemy_actor *enemy,
    const gh_title_player_view *player,uint16_t effect,int32_t power)
{
    if(effect!=0x2a||power!=10)return 0;
    const gh_enemy_entry *entry=&enemy->entry;const uint8_t *p=entry->object.view.bytes;
    const gh_hitarea_object *body=&enemy->hitareas.units[0];const gh_actor_motion *m=&enemy->motion.motion;
    const unsigned stamp=half(p+0x640);
    if(!r103_boss_player_strike_target(enemy,p)||!registered_player_take(enemy,body,player,0x204)||
       stamp>=2||word(p+0x564)!=0x214u+stamp||entry->initialize.model.occurrence!=3u+stamp||
       word(p+0x16d0)!=0x04200002u||p[0x622]!=1||
       p[0x17b9]!=1||p[0x17ba]!=2||p[0x17bb]!=1||p[0x17bc]||p[0x17bd]!=1||p[0x17c1]!=1||
       word(p+0x6ec)||gh_enemy_timers_weapon_kind(&enemy->timers)||
       !gh_enemy_entry_model_has_registered_resource(&entry->initialize.model.model))return 0;
    const uint32_t action=word(p+0x2f4);
    const int post=action==0x0101u;
    if(post&&(!half(p+0x54a)||word(p+0x17ac)!=half(p+0x54a)+10u||word(p+0x17b4)!=10))return 0;
    if(wake_kick_packet(player,body,0x00010401u)&&!word(player->bytes+0x15f4))
        return !stamp&&!p[0x17c3]&&(post||action==0x13c00u)&&twin_paired_stride(enemy,p);
    if(registered_twin_recovery_wake(enemy,player,p,body,m,stamp,action,post))return 1;
    /* 11B280 variant one can interrupt a missed 23566C grab
     * or a 21F658 strike outside its active Give interval. 1AC/1B4
     * has its own fast0..29 span, before its frame25 SEQ100. */
    float sweep_next;
    const int sweep_windup=m->motion.frames==51&&m->sequence_time>=10&&m->sequence_time<25&&
        gh_twin_fast_span(m,29)&&!memcmp(p+0x440,&m->step_dt,4)&&
        gh_twin_next_cursor(m,&sweep_next)&&!memcmp(p+0x430,&sweep_next,4)&&
        arena_motion_sample_pair(m,p,0x1ac,0x1b4,10,2u*p[0x17c3],4,0x800);
    if(!wake_kick_packet(player,body,0x01010401u)||word(player->bytes+0x15f4)!=0x20u||
       !owned_reaction_invocation(enemy)||p[0x17c3]>1||p[0x436]||
       (!gh_twin_fast_sample(m)&&!sweep_windup))return 0;
    /* The 235338 brace is still set at the interruption before
     * frame 26. A missed grab clears it before the recovery. */
    if((post||action==0x14b00u)&&gh_twin_grab_intervals(m,p)&&
       arena_motion_sample_pair(m,p,0x1b4c,0x1b54,10,2u*p[0x17c3],2,0)){
        if(word(p+0x16d4)==0x08001400u)
            return m->sequence_time<26&&gh_actor_motion_fast_cursor(m,p,m->motion.frames);
        return word(p+0x16d4)==0x08001000u&&m->sequence_time>30&&m->sequence_time<55;
    }
    if(word(p+0x16d4)!=0x08001400u||(!post&&action!=0x11500u))return 0;
    if(sweep_windup)return 1;
    /* 150 is still winding up, before SEQ100. The 19C kick is in recovery. */
    if(m->motion.frames==45)
        return m->sequence_time>=0&&m->sequence_time<17&&
            arena_motion_sample_pair(m,p,0x150,0x158,10,2u*p[0x17c3],5,0x880);
    return m->sequence_time>22&&m->sequence_time<31&&
        arena_motion_sample_pair(m,p,0x19c,0x1a4,10,2u*p[0x17c3],5,0);
}

/* 21483C mirrors the chosen side before 2148F4 selects its pair.
 * After the reaction replaces +2F4 only the C1 retains the side. */
static size_t twin_step_row(const uint8_t *p)
{
    if(half(p+0x2f4)!=0x0900||p[0x2f6]!=1||p[0x2f7]>1||p[0x17c3]>1)return 0;
    return (p[0x2f7]^p[0x17c3])?0x10ec:0x10e4;
}

static int registered_boss_wake_kick(const gh_enemy_actor *enemy,
    const gh_title_player_view *player,uint16_t effect,int32_t power)
{
    if(effect!=0x2a||power!=10||player->size<=0x1684)return 0;
    const gh_enemy_entry *entry=&enemy->entry;const uint8_t *p=entry->object.view.bytes;
    const gh_hitarea_object *body=&enemy->hitareas.units[0];const uint8_t *src=player->bytes;
    const gh_actor_motion *m=&enemy->motion.motion;const gh_object_view *r=&entry->resource;
    if(!r103_boss_player_strike_target(enemy,p)||!registered_player_take_mode(enemy,body,player,0x204,1)||
       !(word(src+0x15f4)&0x10u)||!wake_kick_packet(player,body,0x01010401u))return 0;
    if(p[0x622]!=1||word(p+0x16d4)!=0x08001000u||half(p+0x3ac)||
       p[0x17b9]!=1||p[0x17ba]!=2||p[0x17bb]!=1||p[0x17bc]||p[0x17bd]!=1||
       !gh_enemy_entry_model_has_registered_resource(&entry->initialize.model.model)||
       !owned_reaction_invocation(enemy)||m->flags!=(p[0x17c3]?2:0))return 0;
    /* The C1 survives 20C8D8 resetting the action and its variant to
     * 0101. At stun/impact identify the pair by the retained invocation. */
    const int post=word(p+0x2f4)==0x0101u;
    if(post&&(!half(p+0x54a)||word(p+0x17ac)!=half(p+0x54a)+10u||word(p+0x17b4)!=10))return 0;
    size_t row;
    if(word(p+0x16d0)==0x04200002u){ /* 22FC0C */
        if(m->blend_frames!=3||(!post&&word(p+0x2f4)!=0x01011700u))return 0;
        row=0x1b38;
    }else if(word(p+0x16d0)==0x04200402u){
        if(m->blend_frames!=10||word(p+0x6ec)||gh_enemy_timers_weapon_kind(&enemy->timers)||
           r->file_extent<0x10f4)return 0;
        row=post?(m->motion.offset==word(r->bytes+0x10e4)?0x10e4:0x10ec):twin_step_row(p);
        if(!row)return 0;
    }else return 0;
    return r->file_extent>=row+8&&m->motion.offset==word(r->bytes+row)&&
        m->sequence_offset==word(r->bytes+row+4);
}

/* Give2A always retains its five points of damage. The interrupted
 * C1 and its last published sample determine the reaction and cue. */
static int registered_twin_activation(const gh_enemy_actor *enemy,const gh_hitarea_object *body,
    const gh_title_player_view *player)
{
    const uint8_t *p=enemy->entry.object.view.bytes;
    const gh_actor_motion *m=&enemy->motion.motion;
    const unsigned stamp=half(p+0x640);
    return stamp<2&&word(p+0x564)==0x214u+stamp&&enemy->entry.initialize.model.occurrence==3u+stamp&&
        r103_boss_player_strike_target(enemy,p)&&word(p+0x16d4)==0x08001000u&&
        gh_twin_rise_damage(p,5)&&registered_player_take_mode(enemy,body,player,0x204,1)&&
        half(body->bytes+0x44)==10&&half(body->bytes+0x46)==0x2a&&word(body->bytes+0x4c)==5&&
        r103_heat_activation_contact(enemy,player,0x2a,5)&&owned_reaction_invocation(enemy)&&
        p[0x17c3]<=1&&m->flags==2u*p[0x17c3]&&m->blend_frames==10;
}

/* 271CF8 reads the interrupted short C1 after Give2A committed0101.
 * Both twins retain five damage points while SEQ100 selects only the
 * critical impact/voice. Audio captures its resource independently. */
int gh_enemy_r103_twin_activation_short_post(const gh_actor_model *model)
{
 if(!gh_enemy_entry_model_is_registered(model)||!gh_enemy_entry_model_has_registered_resource(model)||
    !model->motion_owner||!model->enemy_entry->b.work||
    model->root.size<0x1944)return 0;
 const gh_enemy_entry *e=model->enemy_entry;const gh_actor_motion *m=model->motion_owner;
 const uint8_t *p=model->root.bytes;const unsigned stamp=half(p+0x640),flags=half(p+0x3ac);
 if(stamp>=2||e->request.object_kind!=0x204||e->request.dependency_kind!=0x214u+stamp||
    e->request.entry_number!=stamp||e->initialize.model.occurrence!=3u+stamp||
    !gh_enemy204_is_r103_entry(&e->request,e->b.work->room)||e->object.view.bytes!=p||
    model!=&e->initialize.model.model||model->root.original_vtable214!=0x4479c8||word(p+0x214)!=0x4479c8||
    word(p+0x564)!=0x214u+stamp||word(p+0x2f4)!=0x101u||p[0x622]!=1||
    !gh_twin_rise_damage(p,5)||word(p+0x6ec)||word(p+0x16d4)!=0x08001400u||
    word(p+0x16d0)!=((flags&1u)?0x04300002u:0x04200002u)||p[0x436]||p[0x17c3]>1||
    m->b.borrowed_resource_snapshot_known||!registered_reaction_invocation(e,m,2u)||
    m->blend_frames!=10||m->flags!=2u*p[0x17c3]||!gh_twin_fast_sample(m))return 0;
 unsigned variant=0;const gh_em27_short_attack *pair=gh_twin_short_pair(m,&variant);
 if(!pair||variant!=1||!((pair->row==0x12c&&flags==0x941)||
    (pair->row==0x150&&flags==0x980)||(pair->row==0x18c&&flags==0x900))||
    !arena_motion_sample_pair(m,p,pair->row,pair->row+8,10,m->flags,pair->intervals,flags))return 0;
 float next;
 return !memcmp(p+0x440,&m->step_dt,4)&&gh_twin_next_cursor(m,&next)&&!memcmp(p+0x430,&next,4);
}

/* 114358's Give2A can interrupt the already active 230EB0 thrust.
 * The receiver certificate survives 20C8D8 changing11700 to0101.
 * Source/Take validation belongs to the hit caller, not queued PCM. */
static int r103_twin_thrust_activation_owner(const gh_actor_model *model,int post)
{
 if(!model||!model->enemy_entry||!model->motion_owner||model->root.size<=0x17c3)return 0;
 const gh_enemy_entry *e=model->enemy_entry;const gh_actor_motion *m=model->motion_owner;
 const uint8_t *p=model->root.bytes;
 return p&&e->b.work&&e->b.init&&e->b.init->heat[0x10]==1&&
    model==&e->initialize.model.model&&p==e->object.view.bytes&&m->b.model==model&&
    e->request.object_kind==0x204&&e->request.dependency_kind==0x214&&!e->request.entry_number&&
    gh_enemy204_is_r103_entry(&e->request,e->b.work->room)&&e->initialize.model.occurrence==3&&
    word(p+0x564)==0x214&&!half(p+0x640)&&p[0x622]==1&&!word(p+0x6ec)&&
    word(p+0x2f4)==(post?0x101u:0x11700u)&&word(p+0x5fc)==1&&
    word(p+0x16d0)==0x04300002u&&word(p+0x16d4)==0x08001000u&&half(p+0x3ac)==0x901&&
    p[0x17b9]==1&&p[0x17ba]==2&&p[0x17bb]==1&&!p[0x17bc]&&p[0x17bd]==1&&
    p[0x17c3]<=1&&m->flags==2u*p[0x17c3]&&
    gh_enemy_entry_model_has_registered_resource(model)&&registered_reaction_invocation(e,m,2u)&&
    gh_twin_fast_thrust_sample(m,p)&&half(p+0x54a)&&half(p+0x54a)<=half(p+0x548)&&
    (!post||(word(p+0x17b4)==5&&word(p+0x17ac)==half(p+0x54a)+5u&&
       word(p+0x17ac)<=half(p+0x548)&&half(p+0x17ca)==10));
}

static int registered_twin_thrust_activation(const gh_enemy_actor *enemy,
 const gh_hitarea_object *body,const gh_title_player_view *player)
{
 return r103_twin_thrust_activation_owner(&enemy->entry.initialize.model.model,0)&&
    registered_player_take_mode(enemy,body,player,0x204,1)&&
    half(body->bytes+0x44)==10&&half(body->bytes+0x46)==0x2a&&word(body->bytes+0x4c)==5&&
    r103_heat_activation_contact(enemy,player,0x2a,5);
}

/* The common 271CF8 producer is shared by the certified fast short
 * attacks and thrust. Each owns its row, mask, C1 and five-point ledger. */
int gh_enemy_r103_twin_activation_critical(const gh_actor_model *model)
{
 return gh_enemy_r103_twin_activation_short_post(model)||r103_twin_thrust_activation_owner(model,1);
}

/* The same registered get-up reaches Take, impact and the next Move.
 * Its SEQ8 remains published until the motion advances again. */
static int registered_twin_heat_rise(const gh_enemy_actor *enemy,const gh_hitarea_object *body,
    const gh_title_player_view *player)
{
    const uint8_t *p=enemy->entry.object.view.bytes;
    return word(p+0x2f4)==0x10d01u&&half(p+0x3ac)==0x208u&&
        registered_twin_activation(enemy,body,player)&&
        gh_twin_rise_contact(&enemy->motion.motion,p,word(p+0x16d0));
}

/* 20A178 replaces the interrupted combo with 0101 before 271CF8.
 * The original SEQ100 is still sampled at +41C. */
static int registered_twin_activation_combo(const gh_enemy_actor *enemy,
    const gh_hitarea_object *body,const gh_title_player_view *player)
{
    const uint8_t *p=enemy->entry.object.view.bytes;
    return word(p+0x2f4)==0x101u&&p[0x622]==1&&registered_twin_activation(enemy,body,player)&&
        gh_twin_amplified_combo(&enemy->motion.motion,p,half(p+0x640));
}

/* 11B2E8 publishes the ordinary wake kick independently of active Heat.
 * The R103 MD0 sidestep retains its own CC/D4 until20C8D8 selects0101. */
static int r103_md0_wake_kick(const gh_enemy_actor *enemy, const gh_title_player_view *player,
                              uint16_t effect, int32_t power)
{
  if (!enemy || !player || effect != 0x2a || power != 10 || !r103_first_wave_em00(enemy))
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const uint8_t *p = e->object.view.bytes;
  const gh_actor_motion *m = &enemy->motion.motion;
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  const gh_actor_model *model = &e->initialize.model.model;
  if (e->initialize.model.occurrence || !ordinary_counter_model(model) ||
      !gh_enemy_entry_model_has_registered_resource(model) ||
      !registered_player_take(enemy, body, player, 0x204) || !owned_reaction_invocation(enemy) ||
      p[0x17c3] > 1 || m->flags != 2u * p[0x17c3] ||     (half(p+0x3ac)&0x12cu)||
    word(p+0x6ec)||gh_enemy_timers_weapon_kind(&enemy->timers)|| p[0x17b9] != 1 || p[0x17ba] != 1 || p[0x17bb] != 1 ||
      p[0x17bc] != 1 || p[0x17bd] != 1)
    return 0;
  const uint32_t wake = word(player->bytes + 0x2f4), action = word(p + 0x2f4);
  if ((wake != 0x10401u && wake != 0x01010401u) || !wake_kick_packet(player, body, wake))
    return 0;
  const int post = action == 0x101u;
  if (post) {
    if (!half(p + 0x54a) || word(p + 0x17b4) != 10 || word(p + 0x17ac) != half(p + 0x54a) + 10u ||
        word(p + 0x17ac) > half(p + 0x548))
      return 0;
  } else if (p[0x2f6] != 1 || p[0x2f7] > 1)
    return 0;
  if (!isfinite(m->sequence_time) || m->sequence_time < 0 || m->sequence_time >= m->motion.frames)
    return 0;
  /* Original23566C's unarmed grab also remains an ordinary Take
  * receiver after its contact window.50C owns four intervals and its
  * final44..61 interval is10, not an attack/Heat or guard qualification.
  * Keep this exact old C1 through the existing paid0101 post consumer. */
  if (word(p + 0x16d0) == 0x04200002u && word(p + 0x16d4) == 0x08000000u &&
      (post || (half(p + 0x2f4) == 0x4b00 && !p[0x2f7])) && half(p + 0x3ac) == 0x10 &&
      m->motion.frames == 61 && arena_motion_sample_flags(m, p, 0x50c, 10, 2u * p[0x17c3], 4, 0x10))
    return 1;
  /* 21F658's ordinary short-pair directory also retains the sampled C1
  * when11B2E8's wake kick interrupts1500. Recompute the exact authored
  * intervals, including150's overlapping SEQ80/10 recovery mask. */
  if (word(p + 0x16d0) == 0x04200002u && word(p + 0x16d4) == 0x08000400u &&
      (post || half(p + 0x2f4) == 0x1500))
    return md0_attack_sample(m, p, 0x11500u, post, half(p + 0x3ac)) ? 2 : 0;
  if (word(p + 0x16d0) != 0x04200402u || word(p + 0x16d4) != 0x08000000u || half(p + 0x3ac) ||
      (!post && half(p + 0x2f4) != 0x900))
    return 0;
  const size_t row = post ? (m->motion.offset == word(m->b.resource + 0xcc) ? 0xcc : 0xd4)
                          : ((p[0x2f7] ^ p[0x17c3]) ? 0xd4 : 0xcc);
  return arena_motion_sample_flags(m, p, row, 10, 2u * p[0x17c3], 0, 0);
}

static int r103_give2a_contact(const gh_enemy_actor *enemy,
    const gh_title_player_view *player,uint16_t effect,int32_t power)
{
    return r103_md0_wake_kick(enemy,player,effect,power)||
        r103_heat_activation_contact(enemy,player,effect,power)||
        r103_heat_exhaustion_contact(enemy,player,effect,power)||
        registered_boss_wake_kick(enemy,player,effect,power)||
        registered_twin_inactive_wake(enemy,player,effect,power);
}

static int r100_amplified_triangle_receiver(const gh_enemy_actor *enemy,const uint8_t *actor)
{
    return r100_stamp20(enemy,actor)||r100_stamp8(enemy,actor)||
        (word(actor+0x564)==0x202&&r100_west_em02_em03(enemy,actor))||
        (r100_stamp19(enemy,actor)&&half(actor+0x2f4)==0x0101&&!actor[0x2f6]);
}

static gh_actor_motion_status take_player_power_0028fb88(uint8_t *,const gh_title_player_view *,
    const gh_game_init_state *,int32_t,int,uint32_t *);

static int r104_turn_is_exposed(const uint8_t *actor)
{
    return half(actor+0x2f4)==0x0800&&actor[0x2f6]==1&&actor[0x2f7]==1&&
        !(half(actor+0x3ac)&0x100u)&&(word(actor+0x16d4)&1u);
}

static int r104_brace_is_exposed(const uint8_t *actor)
{
    return half(actor+0x2f4)==0x2100&&actor[0x2f6]==1&&
        !(half(actor+0x3ac)&0x100u)&&(word(actor+0x16d0)&0x80e020u)==0x800000u;
}

/* Supported ordinary dep0250 probes: 20CAC8/20D398/20CD00/20D140.
 * 24BF20 table43D990 points at the original zero-return24C028. */
static int r104_ordinary_punch_probes(const uint8_t *actor)
{
    return half(actor+0x3ac)==0x10 && actor[0x17bc]==2 &&
        actor[0x17ba]==2 && actor[0x17b9]==2 && actor[0x17bb]==1 &&
        actor[0x17bd]==2 && !(word(actor+0x16d0)&0x802020u) &&
        !(word(actor+0x16d4)&0x80040u);
}

/* The observed45/01 square contact reaches20B8A8, not the standing
 * probe chain. 26A338 preserves its live Move and consumes no MT. */
static int r104_square_brace_is_exposed(const uint8_t *actor)
{
 float block,armor;
 memcpy(&block,actor+0x1740,4);memcpy(&armor,actor+0x1734,4);
 return half(actor+0x2f4)==0x4500&&actor[0x2f6]==1&&!actor[0x2f7]&&
    !half(actor+0x3ac)&&(word(actor+0x16d0)&0x80e020u)==0x800000u&&
    !(word(actor+0x16d4)&0x04080040u)&&
    isfinite(block)&&block<=0&&isfinite(armor)&&armor<=0;
}

/* 434C70[251-202] selects the 18F0 idle at 211DE4. The original
 * 43D994 landing check shares 250's 24C028 return. Keep the issued
 * idle through the HP debit, even when +2F4 is replaced by Take. */
static int r202_idle_punch(const gh_enemy_actor *enemy,const uint8_t *p,uint16_t effect)
{
 return effect==7&&gh_r202_idle_call(&enemy->motion.motion,p)&&!half(p+0x3ac)&&word(p+0x2f4)==0x10000u&&
    p[0x17bc]==2&&p[0x17ba]==2&&p[0x17b9]==2&&p[0x17bb]==1&&p[0x17bd]==2&&
    !(word(p+0x16d0)&0x802020u)&&!(word(p+0x16d4)&0x80040u);
}

/* 20B52C skips the special Give08 branch for Square. Ordinary attack
 * intervals then share 20B8C0/20BB40 and the selector-two probes with idle.
 * Keep amplified, guard/refund and superarmor branches at their own frontier. */
static int r202_attack_punch(const gh_enemy_actor *enemy,const uint8_t *p,uint16_t effect)
{
 const float block=number(p+0x1740),armor=number(p+0x1734);
 return effect==7&&gh_r202_interruptible_melee(&enemy->motion.motion,p)&&
    word(p+0x2f4)==0x11500u&&
    !word(p+0x6ec)&&p[0x17bc]==2&&p[0x17ba]==2&&p[0x17b9]==2&&p[0x17bb]==1&&p[0x17bd]==2&&
    !(word(p+0x16d0)&0x842020u)&&!(word(p+0x16d4)&0x80040u)&&
    isfinite(block)&&block<=0&&isfinite(armor)&&armor<=0;
}

/* The genuine21DEF4 short attack reaches20B960 in SEQ0 or800.
 * Neither bit selects the airborne branch. Depleted Give07 uses20BB80/9C,
 * before live counter probes; authenticate the same C1 and PL00 Take.
 * Only the clamped3-point lethal contact is admitted here. */
static int r104_short_square_take(const gh_enemy_actor *enemy, const uint8_t *p, int committed)
{
  const gh_actor_motion *m = &enemy->motion.motion;
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  const gh_title_player_view *source = NULL;
  const uint32_t state = word(p + 0x2f4);
  const uint16_t seq = half(p + 0x3ac);
  if (!gh_actor_motion_r104_wall_resource(&m->b))
    return 0;
  /* 23BF50 chooses1A30/38/40.23C348 passes t1=0, releasing the
  * old SEQ just like21DEF4.20BB9C may already have replaced6B by02. */
  const int wait = state == 0x16b00u ||
                   (committed && state == 2 && m->b.resource_bytes >= 0x1a48 &&
                    (gh_actor_motion_r104_wall_row(m, 0x1a30) || gh_actor_motion_r104_wall_row(m, 0x1a38) ||
                     gh_actor_motion_r104_wall_row(m, 0x1a40)));
  if ((state != (wait ? 0x16b00u : 0x11500u) && (!committed || state != 2)) ||
      (wait ? seq != 0 : (seq != 0 && seq != 0x800)) || p[0x17bc] != 2 || p[0x17ba] != 2 ||
      p[0x17b9] != 2 || p[0x17bb] != 1 || p[0x17bd] != 2 || (word(p + 0x16d0) & 0x806020u) ||
      (word(p + 0x16d4) & 0x180040u) || !registered_reaction_call(&enemy->entry, m, 2u, 1) ||
      gh_hitarea_object_last_hit_actor(body, &source) || !source ||
      !registered_player_take(enemy, body, source, 0x203) || half(body->bytes + 0x46) != 7 ||
      half(body->bytes + 0x44) != 100 || word(body->bytes + 0x4c) != 3 || word(body->bytes + 0x60) != 3 ||
      word(source->bytes + 0x2f4) != 0x10b00u || word(source->bytes + 0x5e8) || body->state->heat[0x10])
    return 0;
  if (committed) {
    if (half(p + 0x54a) || !word(p + 0x17ac) || word(p + 0x17ac) > 3 || word(p + 0x17b4) != 3)
      return 0;
  } else if (!half(p + 0x54a) || half(p + 0x54a) > 3)
    return 0;
  const size_t o = m->sequence_offset, n = m->b.resource_bytes;
  if (o > n || n - o < 0x20)
    return 0;
  /* Original EM03.DAT headers, independent of the live header being
   * authenticated. In particular1A30/1A38 legitimately have count0. */
  static const struct {
    uint16_t motion, candidate, count, flags_offset, cue_offset, cue_count;
    uint32_t head8;
  } pairs[] = {
      {0x1974, 0x197c, 3, 0x4c, 0x64, 1, 0x00010020}, {0x1974, 0x1980, 3, 0x5c, 0x74, 1, 0x00030020},
      {0x19d0, 0x19d4, 5, 0x94, 0xbc, 1, 0x00010020}, {0x19d0, 0x19dc, 5, 0xa4, 0xcc, 1, 0x00030020},
      {0x19e0, 0x19e4, 4, 0x88, 0xa8, 1, 0x00010020}, {0x924, 0x928, 4, 0x68, 0x88, 0, 0x00000020},
      {0x1a30, 0x1a34, 0, 0x74, 0x74, 0, 0x00000020}, {0x1a38, 0x1a3c, 0, 0x44, 0x44, 0, 0x00000020},
      {0x1a40, 0x1a44, 1, 0x5c, 0x64, 0, 0x00000020}};
  const uint8_t *header = m->b.resource + o;
  for (unsigned i = 0; i < sizeof(pairs) / sizeof(*pairs); ++i)
    if ((i >= 6) == wait && word(header + 8) == pairs[i].head8 &&
        half(header + 0x10) == pairs[i].flags_offset && half(header + 0x12) == pairs[i].count &&
        half(header + 0x14) == pairs[i].cue_offset && half(header + 0x16) == pairs[i].cue_count &&
        word(header + 0x18) == 0x01010101u && word(header + 0x1c) == 0xefefef01u &&
        arena_motion_sample_pair(m, p, pairs[i].motion, pairs[i].candidate, 10, 2u * p[0x17c3],
                                 pairs[i].count, seq))
      return 1;
  return 0;
}

static int r104_player_punch(const gh_enemy_actor *enemy,const uint8_t *actor,uint16_t effect)
{
    if(effect!=7||!gh_enemy203_is_r104_entry(&enemy->entry.request,enemy->entry.b.work->room)||
       half(actor+0x2fe)!=0x203||word(actor+0x564)!=0x250)return 0;
    const uint16_t state=half(actor+0x2f4);
    const unsigned phase=actor[0x2f6],variant=actor[0x2f7];
    const uint16_t flags=half(actor+0x3ac);
    const int amplified=(flags&0x100u)!=0;
    if(state==0x0800)
        return r104_turn_is_exposed(actor);
    return !variant&&((state==0x1a00&&(phase==3||phase==5))||
        (state==0x6b00&&phase==1&&r104_short_square_take(enemy,actor,!half(actor+0x54a)))||
        (state==0x1500&&phase==1&&(amplified||flags==0x800||r104_ordinary_punch_probes(actor)||
            r104_short_square_take(enemy,actor,!half(actor+0x54a))))||
        (state==0x1600&&phase==1&&amplified)||
        r104_brace_is_exposed(actor)||r104_square_brace_is_exposed(actor));
}

/* 20BB9C has replaced only the state; the real amplified attack C1
 * and the retained Take ledger still own stun and271CF8. */
static int r104_critical_square_result(const gh_enemy_actor *enemy,const uint8_t *p,unsigned state)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 const gh_hitarea_object *body=&enemy->hitareas.units[0];
 const gh_title_player_view *source=NULL;
 return gh_actor_motion_r104_wall_resource(&m->b)&&word(p+0x2f4)==state&&!half(p+0x54a)&&
  word(p+0x17ac)>0&&word(p+0x17ac)<=6&&word(p+0x17b4)==6&&p[0x17c3]<=1&&
  !gh_hitarea_object_last_hit_actor(body,&source)&&source&&
  registered_player_take(enemy,body,source,0x203)&&half(body->bytes+0x46)==7&&
  half(body->bytes+0x44)==0x64&&word(body->bytes+0x4c)==3&&word(body->bytes+0x60)==3&&
  word(source->bytes+0x2f4)==0x10b00&&!word(source->bytes+0x5e8)&&owned_reaction_invocation(enemy)&&
  arena_motion_sample_pair(m,p,0x19bc,0x19c4,10,2u*p[0x17c3],8,0x900);
}

/* The same PL00 10E230 strike can hit a 214BD8 sidestep and a
 * 21F658 windup on one tick. Both retain C1 through stun and impact. */
static int twin_evade_strike(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
    const gh_enemy_entry *entry=&enemy->entry;
    const uint8_t *p=entry->object.view.bytes;
    const gh_hitarea_object *body=&enemy->hitareas.units[0];
    const gh_actor_motion *m=&enemy->motion.motion;
    const gh_object_view *r=&entry->resource;
    if(!r103_boss_player_strike_target(enemy,p)||!registered_player_take(enemy,body,player,0x204)||
       half(body->bytes+0x46)!=0x18||half(body->bytes+0x44)!=10||word(body->bytes+0x4c)!=8||
       word(player->bytes+0x2f4)!=0x00010d00u||!(word(player->bytes+0x15f4)&0x40000u)||
       half(p+0x640)!=entry->request.entry_number||entry->initialize.model.occurrence!=3u+half(p+0x640)||
       !gh_enemy_entry_model_has_registered_resource(&entry->initialize.model.model)||
       !owned_reaction_invocation(enemy)||m->blend_frames!=10||p[0x17c3]>1||m->flags!=2*p[0x17c3]||
       p[0x436])return 0;
    if(half(p+0x3ac))return gh_actor_motion_twin_attack_window(m,p,0,0);
    if(m->motion.frames!=26||m->step_stage||m->sequence_stage||m->sequence_pending||
       !(m->sequence_time>=0&&m->sequence_time<25)||memcmp(p+0x41c,&m->sequence_time,4)||
       r->file_extent<0x10f4)return 0;
    const size_t row=m->motion.offset==word(r->bytes+0x10e4)?0x10e4:0x10ec;
    const size_t o=m->sequence_offset;
    return m->motion.offset==word(r->bytes+row)&&o==word(r->bytes+row+4)&&
        o<=r->file_extent&&r->file_extent-o>=0x20&&!memcmp(r->bytes+o,"SEQ\0",4)&&
        r->bytes[o+0x1b]==1&&!half(r->bytes+o+0x12);
}

static int twin_evade_receiver(const uint8_t *p)
{
    if(half(p+0x3ac))
        return word(p+0x2f4)==0x00011500u&&word(p+0x16d0)==0x04200002u&&word(p+0x16d4)==0x08001400u;
    return twin_step_row(p)&&word(p+0x16d0)==0x04200402u&&word(p+0x16d4)==0x08001000u;
}

static int twin_evade_strike_post(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
    const uint8_t *p=enemy->entry.object.view.bytes;
    return word(p+0x2f4)==0x01000201u&&half(p+0x54a)&&word(p+0x17ac)==half(p+0x54a)+8u&&
        word(p+0x17b4)==8&&twin_evade_strike(enemy,player);
}

/* 224A28 phase 3 charges through the 901 interval. The original
 * 20A4CC critical path doubles the punch before 28FB88 and clears bit 23.
 * 20A690 excludes dependency 208 from the bank-1 program-2A override. */
/* The MD2 205 attendants publish their own Take. They share the
 * ordinary standing damage path but do not queue the MD1 2A sound. */
static int escort_square_take(const gh_enemy_actor *enemy,const gh_title_player_view *player,int post)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 const gh_title_player_view *a=&enemy->entry.object.view;
 const gh_hitarea_object *body=&enemy->hitareas.units[0];
 const uint8_t *p=a->bytes;
 if(!gh_r202_escort_model(m->b.model,a)||!registered_player_take(enemy,body,player,0x203)||
    p[0x17b8]!=2||p[0x17b9]!=2||p[0x17ba]||p[0x17bb]!=1||p[0x17bc]||p[0x17bd]!=1||
    !owned_reaction_invocation(enemy)||!square_combo_packet(body)||word(body->bytes+0x4c)!=3||
    word(player->bytes+0x2f4)!=0x10b00||p[0x17c3]||word(p+0x6ec)||word(p+0x6f0)||
    (word(p+0x16d0)&0x46020u)||(word(p+0x16d4)&0x180040u)||
    !(number(p+0x1740)<=0)||!(number(p+0x1734)<=0)||!(number(p+0x17cc)<=0))return 0;
 const uint32_t state=word(p+0x2f4);
 if(post){
    const uint32_t saved=word(p+0x17ac);
    if(!saved||saved>0x7fff||word(p+0x17b4)!=3||half(p+0x54a)!=(saved>3?saved-3:0)||
       state!=(saved>3?1u:2u))return 0;
 }
 const unsigned flags=half(p+0x3ac);
 const int standing=(post||state==0x16b00u||state==0x16c00u)&&!flags&&
    m->b.resource_bytes>=0x1800&&m->motion.offset==word(m->b.resource+0x17f8)&&
    m->sequence_offset==word(m->b.resource+0x17fc)&&!m->start_frame_bits&&m->blend_frames==10;
 const int strike=flags==0x800&&gh_r202_escort_attack_clip(m->b.model,a,post);
 return (standing||strike)&&
    !m->step_stage&&!m->sequence_stage&&!m->sequence_pending&&m->sequence_time>=0&&
    m->sequence_time<(float)m->motion.frames;
}

/* R400 stamp0's registered EM10/MD1 receives the published ordinary
 * Give07 during 23B968's 13F0 wait. Keep its original 1/1/0/1/0/1
 * probes; this is not the EM0B selector-three receiver. */
/* Shared with25E600 after20A524 changes state to2. Validate the same
 * completed source sample; +430 may already point at the next frame. */
int gh_enemy_r400_standing_lethal_sample(const gh_enemy_actor *enemy)
{
  if (!enemy)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = e->object.view.bytes;
  unsigned selected;
  if (!p || e->object.view.size < 0x1898 || !e->b.work || e->b.work->room != 0x400 ||
      !gh_enemy_r400_em10_model(&e->request, word(p + 0x564), &selected) || e->request.flags ||
      e->initialize.model.occurrence != selected ||
      !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model) ||
      m->b.model != &e->initialize.model.model || m->b.resource != e->resource.bytes ||
      m->b.resource_bytes != e->resource.file_extent || e->resource.file_extent != 3634176u ||
      !owned_reaction_invocation(enemy) || p[0x17c3] || enemy->timers.held || enemy->timers.loose ||
      enemy->timers.room_weapon_handle || word(p + 0x6ec) || word(p + 0x6f0))
    return 0;
  /* Counts are the original EM10 SEQ interval headers, not record totals. */
  if (arena_motion_sample_pair(m, p, 0x10cc, 0x10d0, 5, 0, 0, 0) ||
      arena_motion_sample_pair(m, p, 0x10d4, 0x10d8, 5, 0, 0, 0))
    return 1;
  /*211C08's own MD1 idle10A8 and turn10B0 can receive the same
   *original square Take before the next Move. Keep their completed
   *release1/blend10 C1 through20A178's lethal handoff to25E790. */
  static const uint16_t rows[] = {0x13e8, 0x1134, 0x114c, 0x1158, 0x1164, 0x10a8, 0x10b0};
  static const uint8_t counts[] = {1, 4, 5, 5, 5, 0, 0};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
    if (arena_motion_sample_pair(m, p, rows[i], rows[i] + 4, 10, 0, counts[i], half(p + 0x3ac)))
      return 1;
  return 0;
}

static int r400_wait_square_take(const gh_enemy_actor *enemy,
 const gh_title_player_view *player,int post)
{
 const gh_enemy_entry *e=&enemy->entry;
 const gh_actor_motion *m=&enemy->motion.motion;
 const gh_hitarea_object *body=&enemy->hitareas.units[0];
 const uint8_t *p=e->object.view.bytes;
 const gh_actor_model *model=&e->initialize.model.model;
 unsigned native_model;
 if(!e->b.work||e->b.work->room!=0x400||!gh_enemy_r400_em10_model(&e->request,word(p+0x564),&native_model)||
  e->request.flags||e->initialize.model.occurrence!=native_model||
  !gh_enemy_entry_model_has_registered_resource(model)||!owned_reaction_invocation(enemy)||
  m->b.model!=model||m->b.resource!=e->resource.bytes||m->b.resource_bytes!=3634176u||
  m->b.resource_bytes!=e->resource.file_extent||e->object.view.size<0x1898||
  !registered_player_take(enemy,body,player,0x210)||!square_combo_packet(body)||
  word(body->bytes+0x4c)!=3||word(player->bytes+0x2f4)!=0x10b00u||
  half(p+0x640)!=e->request.entry_number||word(p+0x1644)!=e->request.flags||
  word(p+0x1648)!=e->request.dependency_kind||word(p+0x164c)!=e->request.dependency_flags||p[0x1650]||p[0x1651]!=e->request.entry_number||p[0x17c3]||
  memcmp(p+0x17b8,(const uint8_t[]){1,1,0,1,0,1},6)||
  enemy->timers.held||enemy->timers.loose||enemy->timers.room_weapon_handle||
  word(p+0x6ec)||word(p+0x6f0)||
  (word(p+0x16d0)&0x806020u)||(word(p+0x16d4)&0x180040u)||
  !isfinite(number(p+0x760))||!isfinite(number(p+0x5a8))||
  !(number(p+0x1740)<=0)||!(number(p+0x1734)<=0)||!(number(p+0x17cc)<=0))return 0;
 const unsigned hp=half(p+0x54a);const uint32_t state=word(p+0x2f4);
 const int idle = arena_motion_sample_pair(m, p, 0x10a8, 0x10ac, 10, 0, 0, 0);
 const int turn = arena_motion_sample_pair(m, p, 0x10b0, 0x10b4, 10, 0, 0, 0);
 /*211C08 phase2 keeps the idle C1 until211F1C binds the turn.
  *A completed turn can also survive the phase0 idle handoff. */
 const int pivot = arena_motion_sample_pair(m, p, 0x10cc, 0x10d0, 5, 0, 0, 0) ||
                   arena_motion_sample_pair(m, p, 0x10d4, 0x10d8, 5, 0, 0, 0);
 const int navigation_phase =
     (pivot && half(p + 0x2f4) == 0x800 && p[0x2f6] == 1 && p[0x2f7] <= 1) ||
     (!half(p + 0x2f4) && !p[0x2f7] && ((idle && p[0x2f6] <= 2) || (turn && (p[0x2f6] == 3 || !p[0x2f6]))));
 if(post){
  const unsigned saved=word(p+0x17ac);
  if(!saved||saved>148||word(p+0x17b4)!=3||hp!=(saved>3?saved-3:0)||
   (saved>3?(state!=1u&&state!=0x101u):state!=2u))return 0;
 } else if (state == 0x14500u) {
   /* 2326A0 shares two EM10 melee samples with 21BA1C. Only a lethal
   * Give07 has a retained sample for the subsequent 25E600 call. */
   return native_model == 1 && (word(p + 0x564) == 0x248 || word(p + 0x564) == 0x24c) &&
          (hp ? hp <= 3 : word(p + 0x17ac) > 0 && word(p + 0x17ac) <= 3 && word(p + 0x17b4) == 3) &&
          !half(p + 0x3ac) && word(p + 0x16d4) == 0x08000400u &&
          (arena_motion_sample_pair(m, p, 0x1134, 0x1138, 10, 0, 4, 0) ||
           arena_motion_sample_pair(m, p, 0x1158, 0x115c, 10, 0, 5, 0));
 } else if ((state != 0x16b00u && state != 0x11500u && !navigation_phase) || hp > 148 ||
            (!hp && (!word(p + 0x17ac) || word(p + 0x17ac) > 3 || word(p + 0x17b4) != 3)))
   return 0;
 return idle||turn||pivot||(state!=0x11500u&&arena_motion_sample_pair(m,p,0x13f0,0x13f4,10,0,0,0))||
    ((post?word(p+0x17ac)<=3:hp<=3)&&gh_enemy_r400_standing_lethal_sample(enemy));
}

/* 431950[248-20A] ->20C420: Give19 uses the original front reaction. */
static int r400_idle_combo19_take(const gh_enemy_actor *enemy, const gh_title_player_view *player,
                                  uint16_t effect)
{
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_motion *m = &enemy->motion.motion;
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  const uint8_t *p = e->object.view.bytes;
  const gh_actor_model *model = &e->initialize.model.model;
  unsigned native_model;
  if (effect != 0x19 || !e->b.work || e->b.work->room != 0x400 ||
      !gh_enemy_r400_em10_model(&e->request, word(p + 0x564), &native_model) || e->request.flags ||
      word(p + 0x564) != 0x248 || native_model != 1 || e->initialize.model.occurrence != native_model ||
      !gh_enemy_entry_model_has_registered_resource(model) || !owned_reaction_invocation(enemy) ||
      m->b.model != model || m->b.resource != e->resource.bytes || m->b.resource_bytes != 3634176u ||
      m->b.resource_bytes != e->resource.file_extent || e->object.view.size < 0x1898 ||
      !registered_player_take(enemy, body, player, 0x210) || word(body->bytes + 0x44) != 0x0019000au ||
      word(body->bytes + 0x4c) != 10 || word(player->bytes + 0x5e8) != 37 ||
      word(player->bytes + 0x2f4) != 0x10b00u || half(p + 0x640) != e->request.entry_number ||
      word(p + 0x1644) != e->request.flags || word(p + 0x1648) != e->request.dependency_kind ||
      word(p + 0x164c) != e->request.dependency_flags || p[0x1650] ||
      p[0x1651] != e->request.entry_number || p[0x17c3] ||
      memcmp(p + 0x17b8, (const uint8_t[]){1, 1, 0, 1, 0, 1}, 6) || enemy->timers.held ||
      enemy->timers.loose || enemy->timers.room_weapon_handle || word(p + 0x6ec) || word(p + 0x6f0) ||
      (word(p + 0x16d0) & 0x806020u) || (word(p + 0x16d4) & 0x180040u) || !isfinite(number(p + 0x760)) ||
      !isfinite(number(p + 0x5a8)) || !(number(p + 0x1740) <= 0) || !(number(p + 0x1734) <= 0) ||
      !(number(p + 0x17cc) <= 0))
    return 0;
  const unsigned hp = half(p + 0x54a);
  const uint32_t state = word(p + 0x2f4);
  if (!hp || hp > 148 || half(p + 0x3ac))
    return 0;
  const int idle = arena_motion_sample_pair(m, p, 0x10a8, 0x10ac, 0, 0, 0, 0);
  const int front = arena_motion_sample_pair(m, p, 0x1248, 0x124c, 2, 0, 0, 0) ||
                    arena_motion_sample_pair(m, p, 0x1250, 0x1254, 2, 0, 0, 0);
 if(front)return ((half(p+0x2f4)==0x101&&p[0x2f6]<=1)||(!state&&!p[0x2f6]))&&!p[0x2f7]&& word(p + 0x17b4) == 10 &&
           (word(p + 0x17ac) == hp + 10u || word(p + 0x17ac) == hp);
  if (!idle)
    return 0;
  if (state == 0x10100u)
    return hp > 10;
  return state == 0x101u && word(p + 0x17ac) == hp + 10u && word(p + 0x17b4) == 10;
}

static int partner_square_take(const gh_enemy_actor *enemy,const gh_title_player_view *player,int post)
{
    const gh_hitarea_object *body=&enemy->hitareas.units[0];
    const gh_actor_motion *m=&enemy->motion.motion;
    const uint8_t *p=enemy->entry.object.view.bytes;
    const int shield=gh_actor_motion_r203_em1c_binding(&m->b);
    if((shield?(!gh_registered_equipment_owner(&enemy->entry,gh_enemy_timers_held_weapon(&enemy->timers),0x366)||
        enemy->timers.loose||enemy->timers.room_weapon_handle):!gh_actor_motion_r203_em08_binding(&m->b))||
       !registered_player_take(enemy,body,player,0x206)||
       !owned_reaction_invocation(enemy)||!square_combo_packet(body)||word(body->bytes+0x4c)!=3||
       word(player->bytes+0x2f4)!=0x10b00||p[0x17c3]>1||p[0x17b8]!=2||p[0x17b9]!=3||
       p[0x17ba]||p[0x17bb]!=1||p[0x17bc]||p[0x17bd]!=2||
       (word(p+0x16d0)&0x46020u)||(word(p+0x16d4)&0x180040u)||
       !isfinite(number(p+0x760))||!isfinite(number(p+0x5a8))||
       !(number(p+0x1740)<=0)||!(number(p+0x1734)<=0)||!(number(p+0x17cc)<=0))return 0;
    const unsigned hp=half(p+0x54a),flags=half(p+0x3ac);
    const unsigned power=!shield&&flags==0x901?6:flags==0?3:0;
    /* 240548: 75 can be interrupted before the landing rebind.
     * Verify the phase against the actor's actual sequence below. */
    const unsigned jump_row = shield ? 0x110c : 0x15bc;
    const int jumping =
        half(p + 0x2f4) == 0x7500 && !p[0x2f7] && p[0x2f6] >= 1 && p[0x2f6] <= 3 && power == 3;
    const uint32_t state=word(p+0x2f4);
    if(!power)return 0;
    /* Give07 can interrupt the 1578/157C walk from 213A58 in 0600 phase 1,
     * before EM08 starts 15 or 2B. Verify the retained motion below. */
    if(post){
        if(state!=2||!gh_actor_motion_r203_partner_lethal(p)||word(p+0x17b4)!=power)return 0;
    } else if (!hp || hp > power ||
               (!jumping && (shield       ? state != 0x10600
                : power == 6 ? state != 0x31b00
                             : state != 0x1500 && state != 0x2b00 && state != 0x10600)))
      return 0;
    const size_t seq=m->sequence_offset;
    if(seq>m->b.resource_bytes-0x1c)return 0;
    const unsigned count=half(m->b.resource+seq+0x12);
    if ((jumping || post) && power == 3 && m->blend_frames == 3) {
      unsigned row = jump_row + (p[0x2f6] == 3 ? 8u : 0u);
      return arena_motion_sample_pair(m, p, row, row + 4, 3, 2u * p[0x17c3], count, 0) ||
             (post &&
              arena_motion_sample_pair(m, p, jump_row + 8, jump_row + 12, 3, 2u * p[0x17c3], count, 0));
    }
    if(shield)return arena_motion_sample_pair(m,p,0x10c0,0x10c4,10,2u*p[0x17c3],count,0);
    if(power==3)return arena_motion_sample_pair(m,p,0x1578,0x157c,10,2u*p[0x17c3],count,0);
    return count&&(arena_motion_sample_pair(m,p,0x1e20,0x1e24,3,2u*p[0x17c3],count,0x901)||
                   arena_motion_sample_pair(m,p,0x1e20,0x1e28,3,2u*p[0x17c3],count,0x901));
}

/* The three EM0B melee choices share a C1 call and a normal/Heat
 * SEQ pair. Verify the live published Take before Heat, HP or MT changes. */
/* Registered EM52 and EM0B share the rank-one 2/3/0/1/0/2 probes.
 * 20A6C4 excludes 252 from the local 2A impact override. */
/* Same original selector-three probes for the wait and completed A15.
 * The real authored interval distinguishes normal800 from critical900. */
static unsigned em52_square_source(const gh_enemy_entry *e,const gh_actor_motion *m)
{
    if(!e||!e->b.work||!m||!m->b.model||m->b.model->enemy_entry!=e)return 0;
    const uint8_t *p=e->object.view.bytes;
    if(!gh_enemy252_is_r302_entry(&e->request,e->b.work->room)||
       !gh_enemy_entry_model_has_registered_resource(m->b.model)||e->initialize.model.occurrence||
       e->object.view.size<0x186c||word(p+0x564)!=0x252||word(p+0x1644)!=e->request.flags||
       word(p+0x1648)!=0x252||word(p+0x164c)||p[0x1650]||p[0x1651]||half(p+0x640)||
       !registered_reaction_invocation(e,m,0)||m->blend_frames!=10||
       m->b.resource!=e->resource.bytes||m->b.resource_bytes!=e->resource.file_extent||m->b.resource_bytes<0x258c||
       m->step_stage||m->sequence_stage||m->sequence_pending||
       !(m->sequence_time>=0&&m->sequence_time<(float)m->motion.frames)||
       p[0x17c3]||memcmp(p+0x17b8,(const uint8_t[]){2,3,0,1,0,2},6)||
       (word(p+0x16d0)&0x846020u)||(word(p+0x16d4)&0x180040u)||
       !isfinite(number(p+0x760))||!isfinite(number(p+0x5a8))||
       !(number(p+0x1740)<=0)||!(number(p+0x1734)<=0)||!(number(p+0x17cc)<=0))return 0;
    const unsigned flags=half(p+0x3ac);
    const uint16_t rows[]={0x24f4,0x2534,0x2540,0x2570,0x2564,0x257c,0x2584};
    unsigned source=0;
    for(unsigned i=0;i<7;i++){
        const size_t row=rows[i];
        if(m->motion.offset!=word(m->b.resource+row)||flags&~0x900u||(i==0&&flags))continue;
        for(unsigned delta=4;delta<=((i>=1&&i<=4)?8u:4u);delta+=4){
            if(m->sequence_offset!=word(m->b.resource+row+delta)||m->sequence_offset>m->b.resource_bytes-0x1c)continue;
            const unsigned count=half(m->b.resource+m->sequence_offset+0x12);
            if(count&&(arena_motion_sample_pair(m,p,row,row+delta,10,0,count,flags)||
               /* 20A394 clears authored100 while 17CA is already live,
                * then publishes10. Retain that exact original900 sample. */
               (flags==0x800u&&half(p+0x17ca)==10&&
                issued_motion_interval(m,p,row,row+delta,10,0,count,0x900u))))source=i+1;
        }
    }
    return source;
}
static int em52_square_debit(const uint8_t *p,unsigned source,int post)
{
    const unsigned flags=half(p+0x3ac),hp=half(p+0x54a),mode=word(p+0x2f4);
    const unsigned power=(flags&0x100u)?6u:3u;
    if(!post)return hp&&hp<0x8000&&mode==(source==1?0x16b00u:0x11500u);
    const unsigned before=word(p+0x17ac);
    return before&&before<0x8000&&word(p+0x17b4)==power&&hp==(before>power?before-power:0)&&
        mode==(hp?((flags&0x100u)?0x101u:1u):2u);
}
/* CORE 01 and 121 are requested after the debit and before the hurt
 * motion replaces the attack. Keep the same source interval for both. */
int gh_enemy_r302_critical_post(const gh_actor_model *model)
{
    if(!model||!model->work||model->work->room!=0x302||!model->motion_owner||
       model->motion_owner->b.model!=model)return 0;
    const unsigned source=em52_square_source(model->enemy_entry,model->motion_owner);
    return source>1&&half(model->root.bytes+0x3ac)==0x900u&&
      em52_square_debit(model->root.bytes,source,1);
}
static int em52_wait_square(const gh_enemy_actor *enemy,const gh_title_player_view *player,int post)
{
    const gh_hitarea_object *body=&enemy->hitareas.units[0];
    if(!registered_player_take(enemy,body,player,0x252)||!square_combo_packet(body)||
       word(body->bytes+0x4c)!=3||word(player->bytes+0x2f4)!=0x10b00)return 0;
    const unsigned source=em52_square_source(&enemy->entry,&enemy->motion.motion);
    return source&&em52_square_debit(enemy->entry.object.view.bytes,source,post);
}
int gh_enemy_r302_square_take(const gh_enemy_actor *enemy,const gh_title_player_view *player,int post)
{return enemy&&player?em52_wait_square(enemy,player,post):0;}

static int em0b_melee_take(const gh_enemy_actor *enemy,const gh_title_player_view *player,int post)
{
    const gh_hitarea_object *body=&enemy->hitareas.units[0];
    const gh_actor_motion *m=&enemy->motion.motion;
    const uint8_t *p=enemy->entry.object.view.bytes;
    if(!registered_player_take(enemy,body,player,0x206)||
       !gh_actor_motion_r203_em0b_binding(&m->b)||!owned_reaction_invocation(enemy)||
       !square_combo_packet(body)||word(body->bytes+0x4c)!=3||
       word(player->bytes+0x2f4)!=0x00010b00u||
       p[0x17c3]>1||p[0x17b8]!=2||p[0x17b9]!=3||p[0x17ba]||p[0x17bb]!=1||
       p[0x17bc]||p[0x17bd]!=2||half(p+0x3ac)||
       (word(p+0x16d0)&0x846020u)||(word(p+0x16d4)&0x180040u)||
       !isfinite(number(p+0x760))||!isfinite(number(p+0x5a8))||
       !(number(p+0x1740)<=0)||!(number(p+0x1734)<=0)||!(number(p+0x17cc)<=0))return 0;
    const unsigned hp=half(p+0x54a),state=word(p+0x2f4);
    if(post){
        const unsigned previous=word(p+0x17ac);
        if(!previous||previous>=0x8000||word(p+0x17b4)!=3||word(p+0x17c4)!=1||
           half(p+0x17c8)!=0x2a||hp!=(previous>3?previous-3:0)||state!=(hp?1u:2u))return 0;
    } else if (!hp || hp >= 0x8000 || (state != 0x11500 && state != 0x11f00 && state != 0x16b00 && state != 0x16c00))
      return 0;
    /* The same registered EM0B can take Give07 during225E30's
     * original1DE4/1DF0 attack. Reuse its native binding, exact incoming
     * player packet, completed C1 and sampled flag-track certificate.
     * Rank5 selects the third SEQ column; mirror17C3 stays independent.
     * The receipt remains the same after20A178 changes action to1/2. */
    if (post || state == 0x11f00) {
      const uint16_t far_rows[] = {0x1de4, 0x1df0};
      for (unsigned i = 0; p[0x1864] <= 1 && i < 2; i++)
        for (unsigned column = 1; column <= 2; column++) {
          const size_t row = far_rows[i], seq = row + 4u * column;
          if (m->b.resource_bytes < seq + 4 || m->sequence_offset != word(m->b.resource + seq) ||
              m->sequence_offset > m->b.resource_bytes - 0x1c)
            continue;
          const unsigned count = half(m->b.resource + m->sequence_offset + 0x12);
          if (count == (i ? 9u : 5u) &&
              arena_motion_sample_pair(m, p, row, seq, 10, 2u * p[0x17c3], count, 0))
            return 1;
        }
      if (!post)
        return 0;
    }
    /* 23BDA0 / 23CC00 select the same two MD2 recovery rows.
     * A square can interrupt that issued C1 before 2705D8. After
     * damage the action changes, but the same sample is still bound. */
    if (post || state == 0x16b00 || state == 0x16c00) {
      if (arena_motion_sample_pair(m, p, 0x1e4c, 0x1e50, 10, 2u * p[0x17c3], 1, 0) ||
          arena_motion_sample_pair(m, p, 0x1e54, 0x1e58, 10, 2u * p[0x17c3], 1, 0))
        return 1;
      if (!post)
        return 0;
    }
    const uint16_t rows[]={0x1db4,0x1dfc,0x1e08};
    for(unsigned i=0;i<3;i++){
        const size_t row=rows[i],seq=row+4u+4u*p[0x17c3];
        if(word(p+0x5f4)!=(unsigned)(i==1)||m->sequence_offset!=word(m->b.resource+seq)||
           m->sequence_offset>m->b.resource_bytes-0x1c)continue;
        const unsigned count=half(m->b.resource+m->sequence_offset+0x12);
        if(count&&arena_motion_sample_pair(m,p,row,seq,10,2u*p[0x17c3],count,0))return 1;
    }
    return 0;
}

/* 11B280 publishes these two Give2A packets independently of PL00's
 * cached skill number. Keep its native Take and the actual2BD8 C1. */
static int em56_wake2a_contact(const gh_enemy_actor *enemy, const gh_title_player_view *player)
{
  if (!enemy || !player || !player->bytes)
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  const gh_late_boss *b = gh_late_take_profile(m->b.model);
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  const uint8_t *p = enemy->entry.object.view.bytes;
  if (!b || b->dependency != 0x256 || !enemy->entry.b.work || enemy->entry.b.work->room != 0x806 ||
      !registered_player_take(enemy, body, player, b->kind) || word(body->bytes + 0x44) != 0x2a000au ||
      word(body->bytes + 0x40) || word(body->bytes + 0x4c) != 10 || word(body->bytes + 0x60) != 3 ||
      word(player->bytes + 0x5fc) || enemy->entry.b.init->heat[0x10] ||
      /* gh_late_take_profile checked all six EM56 selectors, including 17BD=2. */
      (word(p + 0x16d0) & 0x846020u) || (word(p + 0x16d4) & 0x180040u) || !isfinite(number(p + 0x1740)) ||
      number(p + 0x1740) > 0 || !isfinite(number(p + 0x1734)) || number(p + 0x1734) > 0)
    return 0;
  if (gh_em56_wake2a_paid(m))
    return 1;
  const uint32_t wake = word(player->bytes + 0x2f4);
  return (wake == 0x10401u || wake == 0x01010401u) && wake_kick_packet(player, body, wake) &&
         word(player->bytes + 0x15f4) == 0x20u && half(p + 0x54a) && half(p + 0x54a) <= half(p + 0x548) &&
         ((gh_em56_ground_contact_clip(m) && gh_em56_attack_take_active(m)) ||
          (word(p+0x2f4)==0x10000u && gh_em56_wake_idle_clip(m)));
}
static int em56_wake2a_post(const gh_enemy_actor *enemy, const gh_title_player_view *player)
{
  return em56_wake2a_contact(enemy, player) && gh_em56_wake2a_paid(&enemy->motion.motion);
}

/* Original standing contact. EM76 also accepts the equipped PL00 Give19 strike. */
/* Default saved Square chain0/4/10/13: original3BC7D0 powers3/4/4/6.
 * Its four native controllers publish Give07, CORE64/64/64/0A.
 * The target consumes that already issued packet, not a synthetic3. */
static int r801_default_square_packet(const gh_hitarea_object *body, const gh_title_player_view *player)
{
  const unsigned skill = word(player->bytes + 0x5e8), power = word(body->bytes + 0x4c);
  const unsigned cue = half(body->bytes + 0x44), state = word(player->bytes + 0x2f4);
  return half(body->bytes + 0x46) == 7 && (state == 0xb00u || state == 0x10b00u) &&
         ((!skill && power == 3 && cue == 100) ||
          ((skill == 4 || skill == 10) && power == 4 && cue == 100) ||
          (skill == 13 && power == 6 && cue == 10));
}

static int em56_native_guard_contact(const gh_enemy_actor *enemy, const gh_title_player_view *player)
{
  if (!enemy || !player)
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = enemy->entry.object.view.bytes;
  const gh_late_boss *b = gh_late_take_profile(m->b.model);
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  return b && b->dependency == 0x256 && half(p + 0x2f4) == 0x6900 && gh_em56_guard_take_row(m) &&
         registered_player_take(enemy, body, player, 0x256) && word(body->bytes + 0x44) == 0x70064u &&
         (word(body->bytes + 0x4c) == 3 || word(body->bytes + 0x4c) == 4) &&
         word(body->bytes + 0x60) == 3 && (word(p + 0x16d0) & 0x2000u) && !(word(p + 0x16d0) & 0x804020u) &&
         !(word(p + 0x16d4) & 0x180040u) && isfinite(number(p + 0x1740)) && number(p + 0x1740) <= 0 &&
         isfinite(number(p + 0x1734)) && number(p + 0x1734) <= 0 && isfinite(number(p + 0x173c));
}
static int late_square_contact(const gh_enemy_actor*enemy,const gh_title_player_view*player,
                               int hp_saved)
{
 if(em56_wake2a_contact(enemy,player))return 1;
 if(em56_native_guard_contact(enemy,player))return 1;
 if(!enemy||!player)return 0;const uint8_t*p=enemy->entry.object.view.bytes;const gh_actor_motion*m=&enemy->motion.motion;
 const gh_hitarea_object*body=&enemy->hitareas.units[0];const gh_late_boss*b=gh_late_take_profile(m->b.model);
 if (!b || !gh_late_square_call(m) || !registered_player_take(enemy, body, player, b->kind) ||
     /* 1FDFD8 has already published the player's Give19 contact. The
   * reciprocal hit can put PL00 in 0301 before 20A178 consumes it. */
     !((b->dependency == 0x26a && r801_default_square_packet(body, player)) ||
       /* 1FDFD8 publishes both hits before the player's hurt action.
        * Consume the retained Give07 during either exchange. */
       (b->dependency == 0x256 && !word(player->bytes + 0x5e8) && word(body->bytes + 0x44) == 0x70064u &&
        word(body->bytes + 0x4c) == 3 && word(body->bytes + 0x60) == 3 && word(p + 0x2f4) == 0x11500u &&
        ((word(player->bytes + 0x2f4) == 0x10101u && (half(p + 0x3ac) & 4u)) ||
         (word(player->bytes + 0x2f4) == 0x10301u && (half(p + 0x3ac) & 0x12cu) == 0x100u &&
          gh_em56_ground_contact_clip(m))) &&
        gh_em56_attack_take_active(m)) ||
       (b->dependency == 0x256 && word(body->bytes + 0x44) == 0x70064u && word(body->bytes + 0x4c) == 4 &&
        word(body->bytes + 0x60) == 3 && word(player->bytes + 0x2f4) == 0x10b00u &&
        !word(player->bytes + 0x5fc)) ||
       (word(body->bytes + 0x44) == 0x70064 && word(body->bytes + 0x4c) == 3 &&
        /* The real Give07 packet outlives the attacker's phase1: a new
         * Square can return PL00 to0B00 before this enemy consumes it.
         * Original20F27C dispatches the retained HitArea effect;20F2A8
         * does not query the player's new phase. Keep the canonical
         * published source, exact07/3/CORE64 packet and own EM6A C1. */
        (word(player->bytes + 0x2f4) == 0x10b00 ||
         (b->dependency == 0x26a && word(player->bytes + 0x2f4) == 0x0b00 &&
          !word(player->bytes + 0x5e8)))) ||
       (b->dependency == 0x276 && word(body->bytes + 0x44) == 0x19000a &&
        word(body->bytes + 0x4c) == 10)) ||
     word(p + 0x16d0) &
         ((b->dependency == 0x276 || (b->dependency==0x26a && (gh_em6a_projectile_square_row(m) || gh_em6a_a45_square_call(m))) ||
           (b->dependency == 0x256 &&
            (half(p + 0x2f4) == 0x2300 ||
             (half(p + 0x2f4) == 0x1600 &&
              (word(body->bytes + 0x4c) == 3 || word(body->bytes + 0x4c) == 4) &&
              !(half(p + 0x3ac) & 0x12cu))) &&
            gh_em56_attack_take_active(m)))
              ? 0x046020u
              : 0x846020u) ||
     word(p + 0x16d4) & 0x180040u || !isfinite(number(p + 0x1740)) || number(p + 0x1740) > 0 ||
     !isfinite(number(p + 0x1734)) || number(p + 0x1734) > 0)
   return 0;
 const unsigned state=word(p+0x2f4);
 if (b->dependency == 0x276) {
   const unsigned mode = state & 65535u, phase = (state >> 16) & 255u, variant = state >> 24;
   if (!isfinite(number(p + 0x173c)) || number(p + 0x173c) > 0 ||
       word(p + 0x16d0) & 0x2000u || word(p + 0x16d4) & 0x2000u)
     return 0;
   /* 1FDFD8 can publish Give19 in the same frame that 234D30
    * switches to 53. 20A178 consumes the contact with the attacker's
    * 2400/2414 SEQ still live, before the hold replaces that C1. */
   if (state == 0x5300u && word(player->bytes + 0x2f4) == 0x11001u &&
       word(body->bytes + 0x44) == 0x19000au && word(body->bytes + 0x4c) == 10) {
     const unsigned row = gh_r700_native_own_call_row(m);
     return (row == 0x2400 || row == 0x2414) && gh_r700_hold53_lender(&enemy->entry, m->b.work) &&
            gh_r700_native_grab_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                           m->blend_frames, m->flags);
   }
   /* 20A4E8 overwrites +17AC with current HP before calling 28FB88.
    * Only the second check may use that saved value. Earlier contact
    * still needs the original paid stun, and both require the live C1. */
   if (mode == 0xf01 && !variant) {
     const unsigned row = gh_r700_native_own_call_row(m);
     return (hp_saved ? word(p + 0x17ac) == half(p + 0x54a) && half(p + 0x54a) > 0 &&
                            (word(p + 0x17b4) == 10 || word(p + 0x17b4) == 20)
                      : gh_r700_native19_paid(p)) &&
            (((phase == 1 || phase == 8) && row == 0x5f0) ||
             (phase == 9 && row == 0x2274 && m->blend_frames == 10));
   }
   return (!variant &&
           ((!mode && phase <= 3) || (mode == 0x100 && phase <= 2) ||
            ((mode == 0x6b00 || mode == 0x6c00) && phase <= 1) || (mode == 0x8a00 && phase <= 5))) ||
          /* Original20A178 reads these ordinary live actions too.
           *The high byte is the authored action variant, not an
           *invalid-pointer flag:08 variant1 is the actual turn. */
          ((mode == 0x500 || mode == 0x600 || mode == 0x700) && phase <= 1 && variant <= 1) ||
          (mode == 0x800 && phase <= 2 && variant <= 1) || (mode == 0x900 && phase <= 2 && variant <= 2) ||
          ((mode == 0xa00 || mode == 0x3a00) && phase <= 1 && variant <= 1) ||
          /* Original2193B4 warning run uses228C/2290 with release1;
           *22BD10's three missile clips retain their own release1 call.
           *Take tests flags/timers, not a wait-only action whitelist.
           *Keep all real phases/variants of these restored callers together,
           *and use the same completed catalogue across rank changes. */
          (mode == 0x1300 && phase <= 1 && variant <= 1 && gh_r700_native_own_call_row(m) == 0x228c &&
           m->original_call.release_previous == 1) ||
          (mode == 0x3900 && phase <= 5 && variant <= 1 &&
           (gh_r700_native_own_call_row(m) == 0x2330 || gh_r700_native_own_call_row(m) == 0x233c ||
            gh_r700_native_own_call_row(m) == 0x2348) &&
           m->original_call.release_previous == 1) ||
          ((mode == 0x1500 || mode == 0x1600 || mode == 0x1700 || mode == 0x4b00) && phase <= 1 && !variant) ||
          /*20A178 may Take again during the actual24DA80 front-hurt
          * clip. Retain the genuine2364 C1 and its live SEQ mask;
          * each accepted contact executes the original debit anew. */
          (mode == 0x101 && phase == 1 && !variant && m->motion.offset == word(m->b.resource + 0x2364) &&
           m->sequence_offset == word(m->b.resource + 0x2368) && m->blend_frames == 2) ||
          /* Original20A178 also receives a fresh Give during the rear
           *24E95C clip. The shared own-call certificate above checks
           *236C/2370, release1, flags40 and the live SEQ interval. */
          (mode == 0x101 && phase == 3 && !variant && m->motion.offset == word(m->b.resource + 0x236c) &&
           m->sequence_offset == word(m->b.resource + 0x2370) && m->blend_frames == 2 && m->flags == 0x40);
 }
 /* R801 A9 uses its own 3D3C motion/sequence before taking a punch. */
 if(b->dependency==0x26a)return gh_em6a_square_action(m,state);
 /* R806 returns to its own 25AC idle after the phase change. */
 if(b->dependency==0x256){
  /*First phase remains genuinely6B; let the original Take/debit and
   *live20BCE8 probes run without setting the phase2 activation bit. */
  if (gh_em56_first_wait_square_call(m)) {
    if (state == 0x16b00u || state == 0x16c00u)
      return 1;
    /* 2705D8 has returned from 6B/6C. Until the next 211C08
     * invocation the last wait sample is still the Take owner. */
    if (!state && p[0x436] == 1 && !(m->motion.flags & 1u) && m->motion.frames) {
      const float last = (float)(m->motion.frames - 1);
      if (!memcmp(p + 0x430, &last, 4) && isfinite(m->step_dt) && m->step_dt > 0 &&
          m->sequence_time <= last && m->sequence_time > last - m->step_dt)
        return 1;
    }
  }
  if (gh_em56_front_take_row(m) || gh_em56_attack_take_active(m))
    return 1;
  /* The first stage keeps1000, optionally the ordinary08000000
   *reaction bit. Actual walking is interruptible without04000000. */
  const unsigned walk = gh_em56_square_walk_row(m), mode = state & 0xffffu, phase = (state >> 16) & 255u;
  const unsigned status = word(p + 0x16d4);
  if ((status & 0x1000u) && ((state == 0x10000u && walk == 0x25ac) ||
                             /* The 25DC movement survives 2705D8 selecting idle until
         * the next 211C08 call. It also runs in idle subphase 3. */
                             ((!state || state == 0x30000u) && walk == 0x25dc)))
    return 1;
  /*2147D0 can Take before replacing the idle C1, or during either
   *2148A4 sidestep. gh_late_square_call above checks the registered
   *resource, exact released/mirrored C1 and the current literal SEQ. */
  if ((status & 0x1000u) && mode == 0x900 && phase <= 1 && (state >> 24) <= 2 &&
      (!phase ? (walk == 0x25ac || walk == 0x25dc || walk == 0x25ec || walk == 0x25f4)
              : (walk == 0x66c || walk == 0x674)))
    return 1;
  if((status&0x1000u)&&mode==0x700&&phase==1&&(state>>24)<=1&&walk==0x25e4)return 1;
  if(mode==0x600&&phase==1&&!(state>>24)&&(status&0x4001000u)==0x4001000u&&walk==0x25f4)return 1;
  if ((status == 0x1000u || status == 0x08001000u) && !(state >> 24) && phase <= 1 &&
      (mode == 0x500 || mode == 0x600) && walk &&
      (!phase || (mode == 0x500 ? walk == 0x25dc : walk == 0x25ec)))
    return 1;
  int melee=0;
  if(m->b.resource_bytes>=0x2af0)for(unsigned i=0;i<GH_EM56_MELEE_COUNT;i++)
   if(m->motion.offset==word(m->b.resource+gh_em56_melee_rows[i]))melee=1;
  return gh_em56_square_state(state,melee)&&
      (word(p+0x16d4)&0x04001000u)==0x04001000u;
 }
 if(gh_late_wait_pair(m,b->dependency))return state==0x16b00u||state==0x16c00u;
 return state==(b->dependency==0x250?0x10100u:b->dependency==0x264?0x10900u:0x10700u);
}

static int r501_four_square_take(const gh_enemy_actor *, const gh_title_player_view *);

static int late_square_take(const gh_enemy_actor *enemy, const gh_title_player_view *player)
{
  return late_square_contact(enemy, player, 0);
}

/* R102 MD0 uses the ordinary 431780 Give19 reaction, including an
 * interrupted 1500/4B00 and a second punch on its own front C1. The
 * published Give, live EMS/model epoch and issued/sampled C1 are separate
 * witnesses; neither a room/stamp match nor a retained power alone suffices. */
/* 2736F8 consumes placement bits10000000/8000 in the live actor
 * and its saved EMS row. The registered request remains immutable. */
static int r102_combo19_request_flags(const gh_enemy_entry *e, const uint8_t *p)
{
  return e && p && e->b.work && e->b.work->room == 0x102 &&
         gh_enemy202_is_room_supported_profile(&e->request, 0x102) &&
         gh_enemy_placement_flags_match(e->request.flags, word(p + 0x1644));
}

static int r102_registered_em00_combo19(const gh_enemy_actor *enemy, const gh_title_player_view *player)
{
  if (!enemy || !player)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_model *model = &e->initialize.model.model;
  const gh_actor_motion *m = &enemy->motion.motion;
  const gh_object_view *r = &e->resource;
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  const uint8_t *p = e->object.view.bytes;
  if (!p || e->object.view.size < 0x1944 || !e->b.work || e->b.work->room != 0x102 ||
      e->request.object_kind != 0x202 || e->request.dependency_kind != 0x200 ||
      e->request.dependency_flags || !r102_combo19_request_flags(e, p) || e->initialize.model.occurrence ||
      !gh_enemy_entry_model_is_default_counter(model) ||
      !gh_enemy_entry_model_has_registered_resource(model) || model->root.bytes != p ||
      model->motion_owner != m || m->b.model != model || m->b.work != e->b.work ||
      m->b.resource != r->bytes || m->b.resource_bytes != 4681920u ||
      m->b.resource_bytes != r->file_extent || m->b.borrowed_resource_owner ||
      m->b.borrowed_resource_entry || m->b.borrowed_resource_snapshot_known ||
      !owned_reaction_invocation_flags(enemy, 2) || !registered_player_take(enemy, body, player, 0x202) ||
      word(body->bytes + 0x40) || word(body->bytes + 0x44) != 0x0019000au ||
      word(body->bytes + 0x4c) != 10 || word(body->bytes + 0x60) != 3 ||
      word(player->bytes + 0x2f4) != 0x10b00u || word(player->bytes + 0x5e8) != 37 ||
      word(player->bytes + 0x5fc) || e->b.init->heat[0x10] || word(p + 0x564) != 0x200 ||
      half(p + 0x640) != e->request.entry_number || word(p + 0x1648) != 0x200 ||
      word(p + 0x164c) != e->request.dependency_flags || p[0x1650] != e->request.appearance ||
      p[0x1651] != e->request.entry_number || p[0x17c3] > 1 ||
      memcmp(p + 0x17b8, (const uint8_t[]){1, 1, 1, 1, 1, 1}, 6) || enemy->timers.held ||
      enemy->timers.loose || enemy->timers.room_weapon_handle || word(p + 0x6e4) || word(p + 0x6e8) ||
      word(p + 0x6ec) || word(p + 0x6f0) || !isfinite(number(p + 0x760)) || !isfinite(number(p + 0x5a8)) ||
      !isfinite(number(p + 0x17cc)) || number(p + 0x17cc) > 0 || !isfinite(m->sequence_time) ||
      m->sequence_time < 0 || m->sequence_time >= m->motion.frames)
    return 0;
  const unsigned flags = half(p + 0x3ac), side = 2u * p[0x17c3];
  const int attack15 = arena_motion_sample_pair(m, p, 0x12c, 0x130, 10, side, 5, flags) ||
                       arena_motion_sample_pair(m, p, 0x12c, 0x134, 10, side, 5, flags);
  const int attack4b = arena_motion_sample_pair(m, p, 0x50c, 0x510, 10, side, 4, flags) ||
                       arena_motion_sample_pair(m, p, 0x50c, 0x514, 10, side, 4, flags);
  const int front = arena_motion_sample_pair(m, p, 0x2e0, 0x2e4, 2, side, 1, flags) ||
                    arena_motion_sample_pair(m, p, 0x2e8, 0x2ec, 2, side, 1, flags);
  const unsigned action = half(p + 0x2f4);
  if ((attack15 && action == 0x1500 && p[0x2f6] == 1) || (attack4b && action == 0x4b00 && p[0x2f6] == 1))
    return !p[0x2f7];
  /* HIT retries and the following front reaction retain this issued C1
     * until the original Move binds the new clip. */
  const unsigned debit = word(p + 0x17b4), before = word(p + 0x17ac), hp = half(p + 0x54a);
  return (attack15 || attack4b || front) && (action == 0x0101 || action == 0x0301) && p[0x2f6] <= 1 &&
         !p[0x2f7] && (debit == 10 || debit == 20) && before && before <= half(p + 0x548) &&
         hp == (before > debit ? before - debit : 0u);
}

/* The Move consumes the already paid Give, not a fresh player attack.
 * After C1 is replaced, keep the registered default resource plus its
 * exact ordinary front/heavy rows; the player's later skill is irrelevant. */
int gh_enemy_r102_em00_combo19_recoil(const gh_enemy_actor *enemy, const gh_title_player_view *player)
{
  if (!enemy || !player)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_model *model = &e->initialize.model.model;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = e->object.view.bytes;
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  if (!p || e->object.view.size < 0x1944 || !e->b.work || e->b.work->room != 0x102 ||
      e->request.object_kind != 0x202 || e->request.dependency_kind != 0x200 ||
      e->request.dependency_flags || !r102_combo19_request_flags(e, p) || e->initialize.model.occurrence ||
      !gh_enemy_entry_model_is_default_counter(model) ||
      !gh_enemy_entry_model_has_registered_resource(model) || model->motion_owner != m ||
      model->root.bytes != p || m->b.model != model || m->b.work != e->b.work ||
      m->b.resource != e->resource.bytes || m->b.resource_bytes != 4681920u ||
      m->b.resource_bytes != e->resource.file_extent ||
      !registered_player_take(enemy, body, player, 0x202) || word(body->bytes + 0x44) != 0x0019000au ||
      word(body->bytes + 0x4c) != 10 || word(p + 0x564) != 0x200 ||
      half(p + 0x640) != e->request.entry_number || p[0x1650] != e->request.appearance ||
      word(p + 0x1648) != 0x200 || word(p + 0x164c) != e->request.dependency_flags || enemy->timers.held ||
      enemy->timers.loose || enemy->timers.room_weapon_handle || word(p + 0x6e4) || word(p + 0x6e8) ||
      word(p + 0x6ec) || word(p + 0x6f0) || p[0x17c3] > 1 || !owned_reaction_invocation_flags(enemy, 2))
    return 0;
  const unsigned before = word(p + 0x17ac), debit = word(p + 0x17b4), hp = half(p + 0x54a);
  const unsigned action = half(p + 0x2f4), side = 2u * p[0x17c3], flags = half(p + 0x3ac);
  if (!before || before > half(p + 0x548) || (debit != 10 && debit != 20) ||
      hp != (before > debit ? before - debit : 0u) || p[0x2f7] || (action != 0x101 && action != 0x301) ||
      p[0x2f6] > 3)
    return 0;
  if (!p[0x2f6] && r102_registered_em00_combo19(enemy, player))
    return 1;
  if (action == 0x101)
    return arena_motion_sample_pair(m, p, 0x2e0, 0x2e4, 2, side, 1, flags) ||
           arena_motion_sample_pair(m, p, 0x2e8, 0x2ec, 2, side, 1, flags);
  if (p[0x2f6] <= 1)
    return arena_motion_sample_pair(m, p, 0x548, 0x54c, 2, side, 1, flags) ||
           arena_motion_sample_pair(m, p, 0x550, 0x554, 2, side, 1, flags) ||
           arena_motion_sample_pair(m, p, 0x558, 0x55c, 2, side, 1, flags);
  return arena_motion_sample_pair(m, p, 0x560, 0x564, 5, side, 3, flags) ||
         arena_motion_sample_pair(m, p, 0x568, 0x56c, 5, side, 2, flags);
}

gh_actor_motion_status gh_enemy202_damage_0028fb88(
    gh_enemy_actor *enemy, const gh_title_player_view *player, int32_t power, uint32_t *frontier) {
    if (!frontier) return GH_ACTOR_MOTION_ARGUMENT;
    *frontier = 0;
    if (!enemy || !player || !player->bytes || player->size < 0x600)
        return GH_ACTOR_MOTION_ARGUMENT;
    gh_title_player_view *view = &enemy->entry.object.view;
    if (!view->bytes || view->size < 0x642 || view->original_vtable214 != 0x4479c8 ||
        word(view->bytes + 0x214) != view->original_vtable214 ||
        (half(view->bytes + 0x2fe) != 0x202 && !r103_arena_punch_target(enemy, word(view->bytes + 0x564)) &&
         !r103_arena_em0a(enemy, view->bytes) && !r103_boss_player_strike_target(enemy, view->bytes) &&
         !(power == 5 && word(view->bytes + 0x564) == 0x227 &&
           gh_enemy_entry_model_is_r103_balcony(&enemy->entry.initialize.model.model) &&
           registered_default_heat_activation(enemy, player)) &&
         !(power == 12 && enemy->entry.b.init && enemy->entry.b.init->heat[0x10] &&
           gh_enemy_entry_model_is_r103_balcony(&enemy->entry.initialize.model.model) &&
           gh_enemy_em27_triangle_take(enemy, view->bytes)) &&
         !(balcony_player_strike(enemy, player) &&
           power == (int32_t)(word(enemy->hitareas.units[0].bytes + 0x4c) *
                              ((half(view->bytes + 0x3ac) & 0x100u) ? 2u : 1u))) &&
         !(power == 12 && r704_float_lethal_triangle(enemy, player)) &&
         !((late_square_contact(enemy, player, 1) && power ==
             (int32_t)(word(enemy->hitareas.units[0].bytes + 0x4c) *
               (((word(view->bytes+0x564)==0x276 || word(view->bytes+0x564)==0x256) &&
                  half(enemy->hitareas.units[0].bytes+0x46)!=0x2a &&
                  (half(view->bytes+0x3ac)&0x100u))?2u:1u))) ||
           (r501_four_square_take(enemy, player) &&
            power == (int32_t)word(enemy->hitareas.units[0].bytes + 0x4c))) &&
         !r104_player_punch(enemy, view->bytes, 7) &&
         !(power == 3 &&
           (r202_idle_punch(enemy, view->bytes, 7) || r202_attack_punch(enemy, view->bytes, 7))) &&
         !(power == 25 && back_circle_contact(enemy, player, 0x0f)) &&
         !(power == 3 && r400_wait_square_take(enemy, player, 0)) &&
         !(power == 10 && (r402_wait_combo19_take(enemy,player,0x19)||r400_idle_combo19_take(enemy,player,0x19))) &&
         !(power == 3 && em0b_melee_take(enemy, player, 0)) &&
         !(power == ((half(view->bytes + 0x3ac) & 0x100u) ? 6 : 3) && word(view->bytes + 0x564) == 0x252 &&
           em52_wait_square(enemy, player, 0)) &&
         !(power == 3 && word(view->bytes + 0x564) == 0x205 && escort_square_take(enemy, player, 0)) &&
         !(power == (half(view->bytes + 0x3ac) == 0x901 ? 6 : 3) &&
           partner_square_take(enemy, player, 0)) &&
         !(r200_em1a_triangle(enemy, view->bytes) && power == 12 &&
           word(player->bytes + 0x2f4) == 0x00010b00u) &&
         !(r200_em02_triangle(enemy, view->bytes) && word(player->bytes + 0x2f4) == 0x00010b00u &&
           (power == 24 || (power == 12 && (word(view->bytes + 0x2f4) == 0x00010101u ||
                                            word(view->bytes + 0x2f4) == 0x00011500u)))) &&
         !(r104_em03_damage_receiver(enemy, view->bytes) && word(player->bytes + 0x5e8) == 29 &&
           power == ((half(view->bytes + 0x3ac) & 0x100u) ? 24 : 12))) ||
        !enemy->hitareas.created[0])
      return stop(frontier, 0x20a5dc);
    const gh_hitarea_object *body = &enemy->hitareas.units[0];
    gh_title_player_view *owner;
    const gh_title_player_view *source;
    if (body->fallback || body->group != 2 || body->size < 0x64 ||
        body->state != enemy->entry.b.init || gh_hitarea_object_actor(body, &owner) ||
        owner != view || gh_hitarea_object_last_hit_actor(body, &source) ||
        source != player || half(player->bytes + 0x2fe) != 0x100 ||
        !(word(body->bytes + 0x60) & 1) ||
        (half(body->bytes + 0x46) != 7 &&
            !(power==((half(view->bytes+0x3ac)&0x100u)?20:10)&&
              word(view->bytes+0x564)==0x276&&word(body->bytes+0x44)==0x19000au&&
              late_square_contact(enemy, player, 1))&&
            !(half(body->bytes+0x46)==0x18&&power==8&&view->size>=0x1944&&
              twin_evade_receiver(view->bytes)&&twin_evade_strike(enemy,player)) &&
            !triangle_take_supported(enemy, view->bytes, half(body->bytes + 0x46)) &&
            !back_circle_contact(enemy,player,half(body->bytes+0x46)) &&
            !(half(body->bytes+0x46)==0x19&&power==((half(view->bytes+0x3ac)&0x100u)?20:10)&&
              registered_em03_attached19(enemy,player,ATTACHED19_INPUT))&&
            !(half(body->bytes+0x46)==0x19&&
              power==((half(view->bytes+0x3ac)&0x100u)?20:10)&&
              r102_registered_em00_combo19(enemy,player))&&
            !((half(body->bytes+0x46)==0x19||half(body->bytes+0x46)==0x1c||half(body->bytes+0x46)==0x22)&&
              (uint32_t)power==word(body->bytes+0x4c)&&r103_standing_take(enemy,player,half(body->bytes+0x46))) &&
            !r103_give2a_contact(enemy,player,half(body->bytes+0x46),power)&&
            !(power==10&&em56_wake2a_contact(enemy,player))))
        return stop(frontier, 0x20a5dc);

    /* 430AE0, 430AF8 and 430B18 select 20A5C0 for Give1C, 22 and 2A.
     * 28FCB0 skips Heat scaling after the independent PL00 boost. */
    const int ignore_heat=half(body->bytes+0x46)==0x2a||half(body->bytes+0x46)==0x1c||half(body->bytes+0x46)==0x22;
    return take_player_power_0028fb88(view->bytes,player,body->state,power,ignore_heat,frontier);
}

static gh_actor_motion_status prospective_player_power_0028fb88(const uint8_t *actor,const gh_title_player_view *player,
    const gh_game_init_state *init,int32_t power,int ignore_heat,int32_t *result,uint32_t *frontier)
{
    const uint32_t kind = word(actor + 0x564);
    /*28FD48 bypasses the half-power alias only for the primary615.
     * A real clone is not silently treated as an absent peer: its
     * shared-HP branch remains explicitly unsupported until restored. */
    if (kind == 0x23b || (kind == 0x21f && (!actor[0x615] || !init->enemy_em1f_primary ||
                                            init->enemy_em1f_primary->view.bytes != actor ||
                                            init->enemy_em1f_primary->view.size < 0x186c)))
      return stop(frontier, 0x28fd38);
    fenv_t saved;
    if (feholdexcept(&saved)) return stop(frontier, 0x28fcf8);
    if (fesetround(FE_TOWARDZERO)) {
        (void)fesetenv(&saved);
        return stop(frontier, 0x28fcf8);
    }
    volatile float multiplier = word(player->bytes + 0x5fc) ? 1.5f : 1.0f;
    /* Actual28FCB0 skips only Heat scaling when original t0 was nonzero;
     * the independent player5FC boost above remains in effect. */
    if (!ignore_heat&&init->heat[0x10]) {
        if (actor[0x622] == 1) multiplier = multiplier * 1.5f;
        else multiplier = multiplier + multiplier;
    }
    volatile float input = (float)power;
    volatile float product = input * multiplier;
    volatile float rounded = product + 0.5f;
    if (fesetenv(&saved) || rounded < -2147483648.0f || rounded >= 2147483648.0f)
        return stop(frontier, 0x28fd14);
    int32_t damage = (int32_t)rounded;
    if (damage > 32000) damage = 32000;
    *result = damage;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status take_player_power_0028fb88(uint8_t *actor,const gh_title_player_view *player,
    const gh_game_init_state *init,int32_t power,int ignore_heat,uint32_t *frontier)
{
    int32_t damage;
    gh_actor_motion_status status=prospective_player_power_0028fb88(actor,player,init,power,ignore_heat,&damage,frontier);
    if(status)return status;
    uint16_t hp = (uint16_t)((uint32_t)half(actor + 0x54a) - (uint32_t)damage);
    if (!hp || hp >= 0x8000) hp = 0;
    memcpy(actor + 0x54a, &hp, sizeof(hp));
    return GH_ACTOR_MOTION_OK;
}


static float number(const uint8_t *p) {
    float value;
    memcpy(&value, p, sizeof(value));
    return value;
}

static void put(uint8_t *p, uint32_t value) {
    memcpy(p, &value, sizeof(value));
}

static void put_half(uint8_t *p, uint16_t value) {
    memcpy(p, &value, sizeof(value));
}

static gh_actor_motion_status gain_heat_002a9978(const gh_enemy_entry_bindings *b,float amount,uint32_t *frontier) {
    uint32_t pc=0;
    const gh_init_status status=gh_game_heat_gain_002a9978(b->init,b->work,b->save,amount,&pc);
    return status?stop(frontier,pc):GH_ACTOR_MOTION_OK;
}

/* Actual25BECC passes a1=0/f12=10 after its retained HIT50. The
 * immutable completed528/530 invocation certifies that producer, independent
 * of placement and of HP changed by the preceding original Take. */
static int registered_counter_heat_owner(const gh_enemy_actor *enemy)
{
 const gh_enemy_entry *entry=&enemy->entry;
 const gh_actor_model *model=&entry->initialize.model.model;
 const gh_actor_motion *motion=&enemy->motion.motion;
 const gh_actor_motion_invocation *call=&motion->original_call;
 const gh_object_view *resource=&entry->resource;
 const int balcony=gh_enemy_entry_model_is_r103_balcony(model);
 if(!gh_enemy_entry_model_has_registered_resource(model)||
    entry->request.object_kind!=(balcony?0x204u:0x202u)||entry->request.dependency_kind!=0x200||
    (entry->request.dependency_flags&&((!balcony&&!gh_enemy_entry_model_is_r105_em27(model))||
     word(entry->object.view.bytes+0x564)!=0x227))||
    entry->initialize.model.occurrence||word(entry->object.view.bytes+0x2f4)!=0x01011d01u||
    resource->file_extent<0x538||motion->b.model!=model||motion->b.work!=entry->b.work||
    model->motion_owner!=motion||!motion->bound||!motion->complete||!motion->sequence_valid||
    motion->b.resource!=resource->bytes||motion->b.resource_bytes!=resource->file_extent||
    motion->motion.bytes!=resource->bytes||motion->motion.size!=resource->file_extent||
    motion->b.borrowed_resource_owner||motion->b.borrowed_resource_entry||motion->b.borrowed_resource_pools||
    motion->b.borrowed_resource_handle||motion->b.borrowed_resource_snapshot_known||
    !call->complete||!call->release_previous||call->model!=model||call->work!=entry->b.work||
    call->resource!=resource->bytes||call->resource_bytes!=resource->file_extent||
    call->motion_offset!=motion->motion.offset||call->candidate_offset!=motion->sequence_offset||
    call->start_frame_bits||motion->start_frame_bits||call->blend_frames||motion->blend_frames||call->flags||motion->flags)return 0;
 for(size_t row=0x528;row<=0x530;row+=8)
  if(motion->motion.offset==word(resource->bytes+row)&&motion->sequence_offset==word(resource->bytes+row+4))return 1;
 return 0;
}

gh_actor_motion_status gh_enemy_counter_heat_002a9978(gh_enemy_actor *enemy, uint32_t *frontier) {
    if (!enemy || !enemy->entry.b.init || !enemy->entry.object.view.bytes ||
        enemy->entry.object.view.size < 0x642)
        return stop(frontier, 0x2a9978);
    const gh_title_player_view *view = &enemy->entry.object.view;
    const uint8_t *p = view->bytes;
    const unsigned stamp = word(p + 0x640) & 0xffffu;
    const gh_boot_work *work = enemy->entry.b.work;
    const int story = work && work->room == 0x102 && view->size > 0x1650 &&
        view->original_vtable214 == 0x4479c8 &&
        ((stamp == 11 && p[0x1650] == 5) || (stamp == 3 && p[0x1650] == 1) ||
         (stamp == 7 && view->size >= 0x16c8 && !p[0x1650] && word(p + 0x16c4) == 2)) &&
        p[0x2f4] == 1 &&
        p[0x2f5] == 0x1d && p[0x2f6] == 1 && p[0x2f7] == 1;
    const int wave4 = work && work->room == 0x101 && view->size > 0x1650 &&
        view->original_vtable214 == 0x4479c8 && word(p + 0x564) == 0x227 &&
        half(p + 0x2fe) == 0x202 && p[0x1650] == 6 && gh_enemy202_is_r101_wave4_stamp(stamp) &&
        p[0x2f4] == 1 && p[0x2f5] == 0x1d && p[0x2f6] == 1 && p[0x2f7] == 1;
    const int west31=work&&work->room==0x100&&view->size>=0x16c8&&
        view->original_vtable214==0x4479c8&&word(p+0x214)==0x4479c8&&
        half(p+0x2fe)==0x202&&word(p+0x564)==0x200&&stamp==31&&!p[0x1650]&&
        !word(p+0x16c4)&&word(p+0x2f4)==0x01011d01u;
    const int card=word(p+0x2f4)==0x01011d01u&&
        gh_effect_registered_r101_em27_short_owner(&enemy->entry.initialize.model.model,view);
    if (!registered_counter_heat_owner(enemy)&&!wave4 && !west31 && !card && (word(p + 0x564) != 0x200 || (stamp != 20 && !story && !r103_first_wave_em00(enemy))))
        return stop(frontier, 0x2a9978);
    return gain_heat_002a9978(&enemy->entry.b, 10.0f, frontier);
}
static gh_actor_motion_status first_punch_wall(gh_game_scene_tables *actors,const uint8_t *p,uint32_t *frontier)
{
    /* 24BF40 indexes 43D870 by dependency - 208. MD3's 43D88C and
     * both devil entries return at 24C028 before the scene ray. */
    if(word(p+0x564)==0x20f||word(p+0x564)==0x220||word(p+0x564)==0x221)return GH_ACTOR_MOTION_OK;
    if(!actors)return stop(frontier,0x131e10);
    gh_scene_ray_report wall = {0};
    gh_scene_ray_request ray = {.mask = 1, .report_limit = 1, .segmented = 1,
        .native_reports = &wall};
    fenv_t saved;
    if (feholdexcept(&saved)) return stop(frontier, 0x30a2b0);
    if (fesetround(FE_TOWARDZERO)) {
        (void)fesetenv(&saved);
        return stop(frontier, 0x30a2b0);
    }
    for (unsigned i = 0; i < 3; ++i) {
        volatile float y = number(p + 0x90 + 4*i) * 0.5f;
        volatile float z = number(p + 0xa0 + 4*i) * -0.8f;
        const float translation = number(p + 0xb0 + 4*i);
        volatile float yz = y + z;
        ray.from[i] = y + translation;
        ray.to[i] = yz + translation;
    }
    ray.from[3] = ray.to[3] = 1;
    if (fesetenv(&saved)) return stop(frontier, 0x30a2b0);
    int hit;
    if (gh_scene_ray_query_00131e10(actors, &ray, &hit, frontier))
        return GH_ACTOR_MOTION_UNSUPPORTED;
    if (hit) {
        if (!wall.attributes || wall.attribute_bytes < 8) return stop(frontier, 0x24bf20);
        if (word(wall.attributes + 4) & 0x120u) return stop(frontier, 0x1f8180);
    }
    return GH_ACTOR_MOTION_OK;
}

static int r101_scenery_reaction_enemy(const gh_enemy_actor *enemy, const uint8_t *actor)
{
    return word(actor + 0x564) == 0x227 && half(actor + 0x640) == 9 &&
           actor[0x1650] == 4 && enemy->entry.b.work && enemy->entry.b.work->room == 0x101;
}

static int scenery_reaction_enemy(const gh_enemy_actor *enemy, const uint8_t *actor) {
    const uint32_t dependency = word(actor + 0x564);
    /* Original 20A178 accepts effect 2E from scenery and maps the live
     * receiver to selector 11, including the exchanged R101 actor. */
    const int r102_em27=dependency==0x227&&half(actor+0x640)==4&&!actor[0x1650]&&
        enemy->entry.b.work&&enemy->entry.b.work->room==0x102;
    const uint32_t impact_power=word(actor+0x17b4);
    const int west_em0a=dependency==0x20a&&!half(actor+0x640)&&actor[0x1650]==3&&
        half(actor+0x2f4)==0x1101&&!actor[0x2f6]&&!actor[0x2f7]&&
        (impact_power==0||impact_power==20)&&enemy->entry.b.work&&enemy->entry.b.work->room==0x100;
    return dependency == 0x200 || dependency == 0x202 || dependency == 0x203 ||
           r101_scenery_reaction_enemy(enemy, actor) || r102_em27 || west_em0a ||
           (word(actor+0x2f4)==0x1101&&impact_power==20&&gh_enemy_devil_projectile_take(enemy));
}

static uint32_t scenery_hit_vtable(unsigned kind)
{
    return kind == 0x303 ? 0x423230u : kind == 0x304 ? 0x423338u : 0;
}

/* The counter, critical and Heat arms share the same zero-power Take
 * published by a placed OM303/304. Resolve its live factory once. */
static const gh_om_object *scenery_contact_source(const gh_enemy_entry *entry,
    const gh_hitarea_object *body,const gh_title_player_view *player)
{
 if(!body||!body->bytes||body->fallback||body->state!=entry->b.init||body->group!=2||body->size<0x64||
    half(body->bytes+0x46)!=0x2e||word(body->bytes+0x4c)||
    word(body->bytes+0x40)!=UINT32_MAX||half(body->bytes+0x44)||word(body->bytes+0x60)!=3)return NULL;
 gh_title_player_view *target=NULL;const gh_title_player_view *source=NULL;
 if(gh_hitarea_object_actor(body,&target)||target!=&entry->object.view||
    gh_hitarea_object_last_hit_actor(body,&source)||!source||source==player||
    !source->bytes||source->size<0x300)return NULL;
 const uint32_t vtable=scenery_hit_vtable(half(source->bytes+0x2fe));
 if(!vtable||source->original_vtable214!=vtable||word(source->bytes+0x214)!=vtable)return NULL;
 const gh_room_pools *pools=entry->b.pools;
 if(!pools||!pools->initialized||!pools->objects||pools->object_slots>pools->object_capacity)return NULL;
 for(size_t i=0;i<pools->object_slots;i++){
  const gh_room_object_binding *binding=pools->objects+i;
  if(binding->kind!=GH_ROOM_OBJECT_OM||!binding->object||!binding->owner)continue;
  const gh_om_object *object=binding->object;
  if(source!=&object->view)continue;
  gh_actor_model *canonical=NULL;
  return object->source.bytes&&!object->runtime_created&&object->registered&&object->stage==7&&
     object->source.type==half(source->bytes+0x2fe)&&object->handle==binding->handle&&
     !gh_om_factory_model_at(binding->owner,binding->handle,&canonical)&&canonical&&
     canonical->work==entry->b.work&&canonical->pools==pools&&
     canonical->root.bytes==source->bytes&&canonical->root.size==source->size&&
     canonical->root.alias_f0==source->alias_f0?object:NULL;
 }
 return NULL;
}

static const gh_om_object *registered_zero_power_scenery(const gh_enemy_actor *enemy,
    const gh_hitarea_object *body,const gh_title_player_view *player)
{
 const gh_enemy_entry *e=&enemy->entry;
 return e->request.object_kind==0x202&&gh_enemy_entry_model_is_registered(&e->initialize.model.model)?
    scenery_contact_source(e,body,player):NULL;
}

/* 20C784 selects 1101 for a living EM20 on Give2E. Its original parent
 * may already have left. Resolve both the child and the placed OM again
 * on retries, before the stun draw or impact service. */
static int registered_transform_scenery(const gh_enemy_entry *entry,
    const gh_hitarea_object *body,const gh_title_player_view *player)
{
 return gh_enemy_entry_has_registered_transform_resource(entry)&&
    scenery_contact_source(entry,body,player)!=NULL;
}

/* 271DA8 still reads the active Heat byte when the interrupted player hit
 * is followed by a scenery collision. The collision itself dealt no damage. */
static int registered_heat_scenery_post(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 const gh_enemy_entry *entry=&enemy->entry;
 const uint8_t *p=entry->object.view.bytes;
 const unsigned hp=half(p+0x54a);
 /* At 271DA8 ordinary MD0/MD1 pursuit contacts use the same active Heat
  * arm as the exchanged receiver. The registered collision retains HP,
  * including after an earlier hit. No placement number selects the effect. */
 const gh_actor_model *model=&entry->initialize.model.model;
 const int pursuit=entry->b.work&&entry->b.work->room==0x100&&word(p+0x16c4)==1&&
    entry->request.appearance==5&&!entry->request.dependency_flags&&
    ((entry->request.dependency_kind==0x200&&entry->initialize.model.occurrence==0)||
     (entry->request.dependency_kind==0x203&&entry->initialize.model.occurrence==1))&&
    gh_enemy_entry_model_is_default_counter(model)&&gh_enemy_entry_model_has_registered_resource(model);
 if(!hp||hp>INT16_MAX||hp>half(p+0x548)||word(p+0x17ac)!=hp||word(p+0x17b4)||
    word(p+0x2f4)!=0x1101||(half(p+0x3ac)&0x100u)||!enemy->hitareas.created[0]||
    entry->request.appearance!=p[0x1650]||
    (!pursuit&&(!r101_scenery_reaction_enemy(enemy,p)||!registered_em27_contact_owner(enemy,p)))||
    player->size<0x15f8||player->original_vtable214!=0x41d220||word(player->bytes+0x214)!=0x41d220||
    half(player->bytes+0x2fe)!=0x100||!(word(player->bytes+0x15f4)&0x10u))return 0;
 const gh_om_object *object=registered_zero_power_scenery(enemy,&enemy->hitareas.units[0],player);
 if(!object||(pursuit&&object->source.type!=0x303)||!object->initialization||!object->acquired||!object->resource_manager||
    (object->resource_manager!=entry->b.global_objects&&object->resource_manager!=entry->b.room_objects))return 0;
 const gh_object_view *r=&object->resource;
 if(r->kind!=object->source.type||!r->file_extent_known||!r->file_extent||r->file_extent>r->size||
    r->source.kind!=r->kind||r->source.bytes!=r->bytes||r->source.size!=r->file_extent||
    gh_game_objects_validate_source(object->resource_manager,&r->source,r->bytes,r->file_extent))return 0;
 const gh_om303_state *om=(const gh_om303_state *)object->initialization;
 const gh_hitarea_object *give=&om->sphere_unit;
 gh_title_player_view *owner=NULL;
 return om->common.object==object&&om->sphere_created&&give->state==entry->b.init&&give->group==1&&!give->fallback&&
    give->bytes&&give->size>=0x50&&!gh_hitarea_object_actor(give,&owner)&&owner==&object->view&&
    half(give->bytes+0x46)==0x2e&&!word(give->bytes+0x4c);
}

static const gh_enemy_entry *registered_body_sender(const gh_enemy_entry *receiver,
    const gh_title_player_view *source)
{
    const gh_room_pools *pools=receiver->b.pools;
    if(!pools||!pools->initialized||!pools->objects||pools->object_slots>pools->object_capacity||
       !gh_enemy_entry_model_is_registered(&receiver->initialize.model.model))
        return NULL;
    for(size_t i=0;i<pools->object_slots;i++){
        const gh_room_object_binding *binding=&pools->objects[i];
        if(binding->kind!=GH_ROOM_OBJECT_ENEMY||!binding->object||!binding->owner)continue;
        const gh_game_title_player *object=binding->object;
        if(&object->view!=source)continue;
        const gh_enemy_entry *sender=binding->owner;
        if(object==&sender->object&&sender->handle==binding->handle&&
           sender->b.pools==pools&&sender->b.init==receiver->b.init&&sender->b.work==receiver->b.work&&
           gh_enemy_entry_model_is_registered(&sender->initialize.model.model))return sender;
        break;
    }
    return NULL;
}

/* 262750 publishes the body Give independently of the limb attack.
 * Authenticate the retained Take and both entries in the same live room.
 * The sender may already have advanced its motion by the time Take runs. */
static int registered_em0a_body_take(const gh_enemy_actor *enemy,uint16_t effect)
{
    if(!enemy||(effect!=0x2e&&effect!=0x2f))return 0;
    const gh_enemy_entry *entry=&enemy->entry;
    const gh_hitarea_object *body=&enemy->hitareas.units[0];
    const int arena=effect==0x2f&&entry->b.work&&entry->b.work->room==0x103&&
        gh_effect_registered_em0a_charge_owner(&entry->initialize.model.model,&entry->object.view);
    /* The upstairs partner, exchanged guards and carrier take the same
     * slide. Check each original request before reading the retained Give. */
    const int north=effect==0x2e&&entry->b.work&&entry->b.work->room==0x101;
    if(north){
        const gh_enemy_request *r=&entry->request;
        const int guard=gh_enemy_entry_model_is_r101_gate_guard(&entry->initialize.model.model);
        const int partner=!r->entry_number&&r->dependency_kind==0x203&&!r->dependency_flags&&
            r->appearance==1&&entry->initialize.model.occurrence==1;
        const int md2=gh_enemy_entry_model_is_r101_slide_owner(&entry->initialize.model.model);
        const int side=r->appearance==6&&r->dependency_kind==0x200&&!r->dependency_flags&&
            gh_enemy202_is_room_supported_profile(r,0x101)&&!entry->initialize.model.occurrence&&
            gh_enemy_entry_model_has_registered_resource(&entry->initialize.model.model)&&
            !word(entry->object.view.bytes+0x6ec);
        if(!md2&&(r->flags||r->object_kind!=0x202||(!guard&&!partner&&!side)||
           !gh_enemy_entry_model_has_registered_resource(&entry->initialize.model.model)))return 0;
    }else if(!entry->b.work||(effect==0x2e&&entry->b.work->room!=0x102)||
       (!arena&&(entry->request.object_kind!=0x202||entry->request.dependency_kind!=0x200))||
       (effect==0x2e&&(entry->request.entry_number!=16||entry->request.appearance))||
       entry->request.dependency_flags)return 0;
    if(!enemy->hitareas.created[0]||
       !body->bytes||body->size<0x64||body->group!=2||body->fallback||body->state!=entry->b.init||
       half(body->bytes+0x46)!=effect||word(body->bytes+0x4c)!=(effect==0x2f?20u:10u)||
       word(body->bytes+0x40)!=UINT32_MAX||half(body->bytes+0x44)||word(body->bytes+0x60)!=3)return 0;
    if(!entry->object.view.bytes||entry->object.view.size<=0x1650||
       (effect==0x2e&&entry->object.view.bytes[0x1650]!=entry->request.appearance))return 0;
    gh_title_player_view *target=NULL;
    const gh_title_player_view *source=NULL;
    if(gh_hitarea_object_actor(body,&target)||target!=&entry->object.view||
       gh_hitarea_object_last_hit_actor(body,&source)||!source||source==target||
       !source->bytes||source->size<=0x1650||source->original_vtable214!=0x4479c8||
       word(source->bytes+0x564)!=0x20a||
       (!north&&((effect==0x2e&&half(source->bytes+0x640)!=2)||
        source->bytes[0x1650]!=(arena?24:5))))return 0;
    const gh_enemy_entry *sender=registered_body_sender(entry,source);
    if(north)return sender&&sender!=entry&&sender->resource.bytes==entry->resource.bytes&&
        gh_enemy_entry_model_is_r101_slide_owner(&sender->initialize.model.model);
    if(arena)return sender&&sender!=entry&&sender->request.entry_number!=entry->request.entry_number&&
        sender->resource.bytes==entry->resource.bytes&&
        gh_effect_registered_em0a_charge_owner(&sender->initialize.model.model,source);
    return sender&&sender->request.object_kind==0x202&&sender->request.dependency_kind==0x20a&&
            !sender->request.dependency_flags&&sender->request.appearance==5&&
            (effect!=0x2f||(half(source->bytes+0x2fe)==0x202&&word(source->bytes+0x214)==0x4479c8&&
             sender->resource.kind==0x202));
}

/* 262750's retained EM00 body Give2E10 is independent of placement and
 * appearance. Authenticate both live typed models; the receiver's original
 * behavior1000/ordinary branches select the response after contact. */
static int registered_r102_recoil_take(const gh_enemy_actor *enemy,
    const gh_hitarea_object *body,const gh_title_player_view *source)
{
    if(!enemy||!source||body!=&enemy->hitareas.units[0]||!enemy->hitareas.created[0]||
       !body->bytes||body->size<0x64||body->fallback||body->group!=2||body->state!=enemy->entry.b.init||
       half(body->bytes+0x46)!=0x2e||
       (word(body->bytes+0x4c)!=10&&word(body->bytes+0x4c)!=1)||
       word(body->bytes+0x40)!=UINT32_MAX||half(body->bytes+0x44)||word(body->bytes+0x60)!=3)return 0;
    const gh_enemy_entry *receiver=&enemy->entry;
    const uint8_t *p=receiver->object.view.bytes;
    if(!receiver->b.work||!p||receiver->object.view.size<=0x1650||
       (receiver->request.dependency_kind!=0x200&&receiver->request.dependency_kind!=0x20a)||
       word(p+0x564)!=receiver->request.dependency_kind||
       receiver->initialize.model.occurrence!=(receiver->request.dependency_kind==0x20a?2u:0u)||
       receiver->request.object_kind!=0x202||receiver->request.dependency_flags||
       receiver->resource.kind!=0x202||!source->bytes||source->size<=0x1650||
       half(source->bytes+0x2fe)!=0x202||word(source->bytes+0x564)!=0x200||
       source->original_vtable214!=0x4479c8||word(source->bytes+0x214)!=0x4479c8)
        return 0;
    /* 2516C8 calls 262750(mode 4) with power one. The MD2 already
     * falling returns early. A side-arena MD0 can take the original
     * one-point contact from a second unarmed MD0 instead. */
    const int side=word(body->bytes+0x4c)==1&&receiver->b.work->room==0x101&&
       receiver->request.dependency_kind==0x200&&receiver->request.appearance==6&&p[0x1650]==6&&
       gh_enemy202_is_room_supported_profile(&receiver->request,0x101)&&
       gh_enemy_entry_model_has_registered_resource(&receiver->initialize.model.model)&&!word(p+0x6ec);
    if(word(body->bytes+0x4c)==1&&!side&&
       (receiver->request.dependency_kind!=0x20a||!(word(p+0x16d0)&0x1000u)))return 0;
    gh_title_player_view *owner=NULL;
    const gh_title_player_view *published=NULL;
    if(gh_hitarea_object_actor(body,&owner)||owner!=&receiver->object.view||
       gh_hitarea_object_last_hit_actor(body,&published)||published!=source)return 0;
    const gh_enemy_entry *sender=registered_body_sender(receiver,source);
    return sender&&sender->request.object_kind==0x202&&sender->request.dependency_kind==0x200&&
        !sender->request.dependency_flags&&!sender->initialize.model.occurrence&&sender->resource.kind==0x202&&
        (!side||(sender!=receiver&&sender->request.appearance==6&&source->bytes[0x1650]==6&&
          sender->resource.bytes==receiver->resource.bytes&&gh_enemy202_is_room_supported_profile(&sender->request,0x101)&&
          gh_enemy_entry_model_has_registered_resource(&sender->initialize.model.model)&&
          word(source->bytes+0x2f4)==0x10901&&!word(source->bytes+0x6ec)));
}

#include "game_actor_motion_r701_walk.h"
#include "game_enemy_damage_r206_body.inc"

static int registered_r102_recoil_response(const gh_enemy_actor *enemy)
{
    if(!enemy)return 0;
    const gh_title_player_view *actor=&enemy->entry.object.view,*source=NULL;
    const gh_hitarea_object *body=&enemy->hitareas.units[0];
    return actor->bytes&&actor->size>=0x17b8&&word(actor->bytes+0x564)==0x200&&
        word(actor->bytes+0x2f4)==0x1101&&word(actor->bytes+0x17b4)==10&&
        !gh_hitarea_object_last_hit_actor(body,&source)&&registered_r102_recoil_take(enemy,body,source);
}

/* 255C98 calls 262750(mode 4) with power one. The 0901 owner has
 * already sampled its own 5D0 before EM15 receives the body contact.
 * 431834 selects the ordinary 1101; 4300A0/4302F4 still draw at 208E84. */
enum twin_air_stage { TWIN_AIR_FRESH, TWIN_AIR_REACTED, TWIN_AIR_CUE };

/* 24F638 can also send the first twin into the standing partner.
 * 2501C0 uses Give2E power ten, distinct from the one-point 5D0 fall.
 * Both samples must still belong to the same live EM04. */
static int twin_heavy_body_take(const gh_enemy_actor *enemy,enum twin_air_stage stage)
{
    const gh_enemy_entry *entry=&enemy->entry;
    const uint8_t *p=entry->object.view.bytes;
    const gh_actor_motion *m=&enemy->motion.motion;
    const unsigned hp=half(p+0x54a);
    const int reacted=stage==TWIN_AIR_REACTED;
    /* 22C80C binds 1AA0 with blend 3 and no release, ignoring
     * the previous mirror byte. 20A7F0 skips the twenty pressure
     * points while the countdown from 26ECD0 is positive. */
    const int paired=m->blend_frames==3;
    if(paired){
        if(!registered_reaction_call(entry,m,0,0)||m->motion.frames!=58||
           !(m->sequence_time>=0&&m->sequence_time<57)||
           !motion_sample_data(m,p,0x1aa0,0x1aa4,3,0,0,0)||
           !(word(p+0x16d0)&0x800u)||!gh_twin_recovery_flags(m,p,word(p+0x16d0),0x04200002u)||
           (word(p+0x16d4)!=0x08001004u&&!(reacted&&word(p+0x16d4)==0x08001000u)))return 0;
    }else if(!registered_reaction_invocation(entry,m,2)||m->flags!=2*p[0x17c3]||
       (word(p+0x16d0)!=0x04200402u&&!(reacted&&word(p+0x16d0)==0x04200002u))||
       word(p+0x16d4)!=0x08001000u||word(p+0x16ec)||
       word(p+0x16e8)>(reacted?200u:180u)||m->motion.frames!=121||
       !(m->sequence_time>=0&&m->sequence_time<120)||
       !arena_motion_sample_flags(m,p,0x10a8,10,m->flags,0,0))return 0;
    if(stage==TWIN_AIR_CUE||word(p+0x2f4)!=(reacted?0x1101u:paired?0x73b00u:0x10000u)||
       p[0x17bc]||p[0x17bd]!=1||!hp||hp>half(p+0x548)||p[0x436]||
       (reacted?(word(p+0x17ac)!=hp+10||word(p+0x17ac)>half(p+0x548)||
          word(p+0x17b4)!=10||word(p+0x54c)!=0x41700000u):hp<=10)||
       !(number(p+0x1740)<=0&&number(p+0x1734)<=0&&number(p+0x17cc)<=0)||
       m->start_frame_bits)return 0;
    const gh_hitarea_object *body=&enemy->hitareas.units[0];
    gh_title_player_view *target=NULL;
    const gh_title_player_view *source=NULL;
    if(gh_hitarea_object_actor(body,&target)||target!=&entry->object.view||
       gh_hitarea_object_last_hit_actor(body,&source)||!source||source==target||
       !source->bytes||source->size<0x1944||source->original_vtable214!=0x4479c8)return 0;
    const gh_enemy_entry *sender=registered_body_sender(entry,source);
    if(!sender||sender->resource.bytes!=entry->resource.bytes||sender->initialize.model.occurrence!=3||
       !gh_enemy_entry_model_has_registered_resource(&sender->initialize.model.model))return 0;
    const gh_actor_motion *a=sender->initialize.model.model.motion_owner;
    const uint8_t *s=source->bytes;
    return a&&a->b.model==&sender->initialize.model.model&&word(s+0x214)==0x4479c8&&
        half(s+0x2fe)==0x204&&!half(s+0x640)&&word(s+0x564)==0x214&&word(s+0x2f4)==0x10301u&&
        s[0x17c3]<=1&&a->flags==2u*s[0x17c3]&&(word(s+0x16d0)&0x1000u)&&
        word(s+0x17b4)==80&&word(s+0x17ac)==half(s+0x54a)+80u&&word(s+0x17ac)<=half(s+0x548)&&
        registered_reaction_invocation(sender,a,2)&&a->motion.frames==20&&
        a->sequence_time>=0&&a->sequence_time<20&&arena_motion_sample_flags(a,s,0x548,2,a->flags,1,5);
}

static int registered_twin_air_take(const gh_enemy_actor *enemy,enum twin_air_stage stage)
{
    const gh_enemy_entry *entry=&enemy->entry;
    const gh_hitarea_object *body=&enemy->hitareas.units[0];
    const gh_actor_motion *m=&enemy->motion.motion;
    const uint8_t *p=entry->object.view.bytes;
    const int counter=m->start_frame_bits==0x40000000u;
    if(!p||entry->object.view.size<0x1944||entry->object.view.original_vtable214!=0x4479c8||
       !r103_boss_player_strike_target(enemy,p)||word(p+0x214)!=0x4479c8||half(p+0x2fe)!=0x204||
       half(p+0x640)!=1||word(p+0x564)!=0x215||p[0x1650]!=15||entry->initialize.model.occurrence!=4||
       !gh_enemy_entry_model_has_registered_resource(&entry->initialize.model.model)||
       p[0x17c3]>1||
       !body->bytes||body->size<0x64||body->fallback||body->group!=2||body->state!=entry->b.init||
       word(body->bytes+0x40)!=UINT32_MAX||word(body->bytes+0x44)!=0x002e0000u||
       word(body->bytes+0x60)!=3)return 0;
    if(word(body->bytes+0x4c)==10)return twin_heavy_body_take(enemy,stage);
    if(word(body->bytes+0x4c)!=1||!gh_actor_motion_matches_enemy_call(entry,m,2,1,counter?0x40000000u:0)||
       m->flags!=2*p[0x17c3])return 0;
    /* Retain the interrupted 24DD10 or 231268 C1 through impact.
     * Both front reactions are hittable before their SEQ10 interval. */
    /* At 23C92C the twins also bind 1A98 during 6C. The approach
     * flag survives this sample, unlike the 231268 partner clip. */
    if(counter&&m->blend_frames!=2)return 0;
    const int recovery=m->blend_frames==10&&m->motion.frames==73;
    const int partner=m->blend_frames==10&&!recovery;
    const int repeat=m->blend_frames==3;
    const int long_recoil=m->blend_frames==2&&m->motion.frames==78;
    const size_t row=partner?0x1c0:long_recoil?0x1248:0x1250;
    const unsigned frames=long_recoil?78:61,release=long_recoil?41:34;
    uint16_t count,flags;
    const uint8_t *records=gh_twin_sample_intervals(m,p,1,&count,&flags);
    if(!records||flags!=(counter?0x80:0)||(!recovery&&p[0x436]))return 0;
    /* The first body hit starts 258D80. After the 15 tick cooldown a
     * second contact can arrive on the last sample of the sender's 5D0. */
    if(repeat){
        if(count||m->motion.frames!=37||!(m->sequence_time>=0&&m->sequence_time<36)||
           (!arena_motion_sample_flags(m,p,0x5f8,3,m->flags,0,0)&&
            !arena_motion_sample_flags(m,p,0x600,3,m->flags,0,0)))return 0;
    }else if(counter){
        /* The impact still sees both approach bits. 20905C clears
         * them before 258D80 handles the already committed contact. */
        const int released=stage==TWIN_AIR_REACTED&&word(p+0x16d0)==0x04200002u&&
            word(p+0x16d4)==0x08001000u;
        /* 23E7F0 opens 3B4 at frame two. The partner's body can hit
         * during the SEQ80 windup, before Give37 at sample 13. */
        if(m->motion.frames!=41||count!=3||m->b.resource_bytes<0x3bc||
           m->motion.offset!=word(m->b.resource+0x3b4)||m->sequence_offset!=word(m->b.resource+0x3b8)||
           !(m->sequence_time>=2&&m->sequence_time<13)||
           word(records)!=0xe000du||word(records+4)!=1||word(records+8)!=0x29001eu||
           word(records+12)!=0x10||word(records+16)!=0x150000u||word(records+20)!=0x80||
           (!released&&(word(p+0x16d0)!=0x04200402u||word(p+0x16d4)!=0x08041000u)))return 0;
    }else if(recovery){
        /* Move can reset 6C to idle on the last sample. After the
         * reaction is posted the next dispatch clears the approach bit. */
        if(!arena_motion_sample_flags(m,p,0x1a98,10,m->flags,1,0)||
           (word(p+0x16d0)!=0x04200402u&&
            !(stage==TWIN_AIR_REACTED&&word(p+0x16d0)==0x04200002u))||
           !(p[0x436]?(p[0x436]==1&&m->sequence_time==72&&number(p+0x430)==72):
             (m->sequence_time>=0&&m->sequence_time<72)))return 0;
    }else if(m->b.resource_bytes<row+8||
       m->motion.offset!=word(m->b.resource+row)||m->sequence_offset!=word(m->b.resource+row+4)||
       !(m->sequence_time>=0&&m->sequence_time<(partner?50:release))||
       (partner?count||m->motion.frames!=51:
        m->blend_frames!=2||m->motion.frames!=frames||count!=1||half(records)!=release||
        half(records+2)!=frames||word(records+4)!=0x10))return 0;
    const int hp=(int16_t)half(p+0x54a);
    const uint32_t behavior=word(p+0x16d0);
    const int stunned=(long_recoil||repeat)&&number(p+0x17cc)>0&&(behavior&0x80u);
    if(repeat&&(!(behavior&0x800u)||!gh_twin_recovery_flags(m,p,behavior,stunned?0x04200082u:0x04200002u)||
       word(p+0x17ac)!=(uint32_t)hp+1||word(p+0x17ac)>half(p+0x548)||word(p+0x17b4)!=1))return 0;
    if((!repeat&&!recovery&&!counter&&behavior!=(stunned?0x04200082u:0x04200002u))||
       (!counter&&word(p+0x16d4)!=0x08001000u)||p[0x17bc]||p[0x17bd]!=1||
       !isfinite(number(p+0x1740))||!isfinite(number(p+0x1734))||number(p+0x1740)>0||number(p+0x1734)>0||
       !isfinite(number(p+0x17cc))||hp<=0||hp>half(p+0x548))return 0;
    /* A suspended 26ECD0 already owns the HP delta but still has the
     * interrupted motion. Only the later impact owns state 1101. */
    const uint32_t interrupted=counter?0x17000u:recovery?(p[0x436]?0:0x16c00u):partner?0x16500u:repeat?0x11101u:0x10101u;
    if(word(p+0x2f4)!=(stage==TWIN_AIR_REACTED?0x1101u:interrupted))return 0;
    if(stage==TWIN_AIR_FRESH){
        if(hp<=1)return 0;
    }else if(word(p+0x17ac)!=(uint32_t)hp+1||word(p+0x17ac)>half(p+0x548)||
             word(p+0x17b4)!=1||word(p+0x54c)!=0x41700000u)return 0;
    gh_title_player_view *target=NULL;
    const gh_title_player_view *source=NULL;
    if(gh_hitarea_object_actor(body,&target)||target!=&entry->object.view||
       gh_hitarea_object_last_hit_actor(body,&source)||!source||source==target||
       !source->bytes||source->size<0x1944||source->original_vtable214!=0x4479c8||
       word(source->bytes+0x214)!=0x4479c8||word(source->bytes+0x2f4)!=(repeat?0x20901u:0x10901u)||
       half(source->bytes+0x640)||!(word(source->bytes+0x16d0)&0x1000u))return 0;
    const gh_enemy_entry *sender=registered_body_sender(entry,source);
    if(!sender||sender->resource.bytes!=entry->resource.bytes)return 0;
    const gh_actor_model *model=&sender->initialize.model.model;
    const gh_actor_motion *air=model->motion_owner;
    if(repeat&&(!air||air->motion.frames!=18||air->sequence_time!=17||
       word(source->bytes+0x41c)!=0x41880000u||half(source->bytes+0x3ac)!=4))return 0;
    return air&&air->b.model==model&&gh_actor_motion_bound_boss_air(air)&&
        !air->step_stage&&!air->sequence_stage&&!air->sequence_pending;
}

/* 2501C0 and 250850 call 262750(mode0), including a defeated shockwave victim.
 * 20A3D8 tests the receiver's HP. Bind both canonical MD rows and the
 * sender's active 24F638 clip, never a copied view or a matching stamp. */
/* 25BCC0's MD0 escape counter can publish Give2E against the nearby
 * MD1 in 24DC38. 20BB80 takes the lethal path before the counter RNG.
 * Verify the two original invocations, including the receiver's sample,
 * while the actors still share the room's registered EM02. */
static int md1_counter_knockout(const gh_enemy_actor *enemy,int committed)
{
    const gh_enemy_entry *e=&enemy->entry;
    const uint8_t *p=e->object.view.bytes;
    const gh_actor_motion *m=&enemy->motion.motion;
    const unsigned hp=half(p+0x54a),before=committed?word(p+0x17ac):hp;
    if(e->request.object_kind!=0x202||e->request.dependency_flags||e->initialize.model.occurrence!=1||
       !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model)||
       !before||before>10||before>half(p+0x548)||word(p+0x6ec)||
       word(p+0x16d0)!=0x04200002u||word(p+0x16d4)!=0x08000000u||
       (committed?(hp||word(p+0x2f4)!=2||word(p+0x17b4)!=10||word(p+0x54c)!=0x41700000u):
        word(p+0x2f4)!=0x10101u)||
       !owned_reaction_invocation(enemy)||
       !(arena_motion_sample(m,p,0x784,2,1,0x10)||arena_motion_sample(m,p,0x78c,2,1,0x10)))return 0;
    const gh_hitarea_object *body=&enemy->hitareas.units[0];
    gh_title_player_view *owner=NULL;
    const gh_title_player_view *source=NULL;
    if(gh_hitarea_object_actor(body,&owner)||owner!=&e->object.view||
       gh_hitarea_object_last_hit_actor(body,&source)||!source||!source->bytes||source->size<0x568||
       word(source->bytes+0x2f4)!=0x01011d01u||word(source->bytes+0x564)!=0x200)return 0;
    const gh_enemy_entry *sender=registered_body_sender(e,source);
    if(!sender||sender->request.object_kind!=0x202||sender->request.dependency_kind!=0x200||
       sender->request.dependency_flags||sender->initialize.model.occurrence||
       sender->resource.bytes!=e->resource.bytes||sender->resource.file_extent<0x538||
       !gh_enemy_entry_model_has_registered_resource(&sender->initialize.model.model))return 0;
    const gh_actor_motion *attack=sender->initialize.model.model.motion_owner;
    if(!attack||!registered_reaction_invocation(sender,attack,0)||attack->blend_frames)return 0;
    for(size_t row=0x528;row<=0x530;row+=8)
        if(attack->motion.offset==word(sender->resource.bytes+row)&&
           attack->sequence_offset==word(sender->resource.bytes+row+4))return 1;
    return 0;
}

/* 2501C0 binds Give2E on the falling actor, including after its own
 * HP reached zero. The receiver is still sampling its 21A538 attack. */
static int md1_airborne_collision(const gh_enemy_actor *enemy,int committed)
{
    const gh_enemy_entry *e=&enemy->entry;
    const uint8_t *p=e->object.view.bytes;
    const unsigned hp=half(p+0x54a);
    if(e->request.object_kind!=0x202||e->request.dependency_flags||e->initialize.model.occurrence!=1||
       !gh_enemy_entry_model_is_default_counter(&e->initialize.model.model)||
       !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model)||
       !hp||hp>half(p+0x548)||word(p+0x6ec)||gh_enemy_timers_held_weapon(&enemy->timers)||
       gh_enemy_timers_room_weapon(&enemy->timers)||p[0x17bc]!=1||p[0x17bd]!=1||
       word(p+0x16d0)!=0x04200002u||word(p+0x16d4)!=0x08000400u||
       (committed?(word(p+0x17ac)!=hp+10||word(p+0x2f4)!=0x1101u||
         word(p+0x17b4)!=10||word(p+0x54c)!=0x41700000u):(hp<=10||word(p+0x2f4)!=0x11500u))||
       !owned_reaction_invocation(enemy)||
       !arena_motion_sample(&enemy->motion.motion,p,0x69c,10,5,0x80))return 0;
    const gh_hitarea_object *body=&enemy->hitareas.units[0];
    gh_title_player_view *owner=NULL;
    const gh_title_player_view *source=NULL;
    if(gh_hitarea_object_actor(body,&owner)||owner!=&e->object.view||
       gh_hitarea_object_last_hit_actor(body,&source)||!source||source==owner||
       !source->bytes||source->size<0x1944||half(source->bytes+0x2fe)!=0x202||
       source->original_vtable214!=0x4479c8||word(source->bytes+0x214)!=0x4479c8||
       (source->bytes[0x2f6]!=1&&source->bytes[0x2f6]!=2)||
       !(word(source->bytes+0x16d0)&0x1000u))return 0;
    const gh_enemy_entry *sender=registered_body_sender(e,source);
    if(!sender||sender->request.dependency_kind!=0x20a||sender->request.dependency_flags||
       sender->initialize.model.occurrence!=2||sender->resource.bytes!=e->resource.bytes||
       !gh_enemy_entry_model_has_registered_resource(&sender->initialize.model.model))return 0;
    const gh_actor_motion *m=sender->initialize.model.model.motion_owner;
    return m&&m->b.model==&sender->initialize.model.model&&gh_actor_motion_bound_md2_exhaustion(m);
}

/* 25BCC0 ->262750 publishes ordinary Give2E/10. Its Take may be read
 * after the source has sampled past SEQ1: retain the issued 528 C1, rather
 * than require the sender's current interval to repeat the publishing bit. */
static const gh_enemy_entry *registered_counter_body_sender(const gh_enemy_entry *receiver,
 const gh_title_player_view *source)
{
 if(!source||!source->bytes||source->size<0x1944||source->original_vtable214!=0x4479c8||
    word(source->bytes+0x214)!=0x4479c8||half(source->bytes+0x2fe)!=0x204||
    word(source->bytes+0x564)!=0x227||word(source->bytes+0x2f4)!=0x01011d01u)return NULL;
 const gh_enemy_entry *sender=registered_body_sender(receiver,source);
 if(!sender||!gh_enemy_entry_model_is_r103_balcony(&sender->initialize.model.model)||
    sender->resource.file_extent<0x530)return NULL;
 const gh_actor_motion *m=sender->initialize.model.model.motion_owner;
 if(!m||!registered_reaction_invocation(sender,m,0)||m->blend_frames||
    m->motion.offset!=word(sender->resource.bytes+0x528)||
    m->sequence_offset!=word(sender->resource.bytes+0x52c))return NULL;
 return sender;
}

/* Living EM27's completed 138/140 attack has no airborne/grounded SEQ
 * bits after frame63. 20B528 ->20BCE8 ->431834 ->20C784 selects1101.
 * Selector2 rejects Give2E at20CC20 before any counter-selection RNG. */
static int registered_counter_body_take(const gh_enemy_actor *enemy,int committed)
{
 if(!enemy||!enemy->hitareas.created[0])return 0;
 /* mode2 is the same interrupted11600 while 26ED68's cues pause,
  * after the one HP debit but before 20C784 selects1101. */
 const int cue=committed==2;
 const gh_enemy_entry *e=&enemy->entry;const uint8_t *p=e->object.view.bytes;
 const gh_actor_motion *m=&enemy->motion.motion;const gh_hitarea_object *body=&enemy->hitareas.units[0];
 if(!e->b.work||!p||e->object.view.size<0x1944||e->object.view.original_vtable214!=0x4479c8||
    !gh_enemy_entry_model_is_r103_balcony(&e->initialize.model.model)||
    word(p+0x564)!=0x227||word(p+0x6ec)||gh_enemy_timers_held_weapon(&enemy->timers)||
    gh_enemy_timers_room_weapon(&enemy->timers)||p[0x17bc]!=2||p[0x17bd]!=2||
    word(p+0x16d0)!=0x04200002u||word(p+0x16d4)!=0x08000000u||
    !isfinite(number(p+0x1740))||number(p+0x1740)>0||
    !isfinite(number(p+0x1734))||number(p+0x1734)>0||
    word(p+0x16e8)>(cue?220u:200u)||!owned_reaction_invocation(enemy)||
    m->motion.frames!=96||m->sequence_time<64||m->sequence_time>=96||p[0x436]||
    !arena_motion_sample_pair(m,p,0x138,0x140,10,0,8,0)||
    !body->bytes||body->size<0x64||body->fallback||body->group!=2||body->state!=e->b.init||
    word(body->bytes+0x40)!=UINT32_MAX||word(body->bytes+0x44)!=0x002e0000u||
    word(body->bytes+0x4c)!=10||word(body->bytes+0x60)!=3)return 0;
 const int hp=(int16_t)half(p+0x54a);
 if(cue&&(word(p+0x16e8)<=200u||word(p+0x16ec)))return 0;
 if(committed){
    if(word(p+0x2f4)!=(cue?0x11600u:0x1101u)||hp<=0||word(p+0x17ac)!=(uint32_t)hp+10u||
       word(p+0x17ac)>half(p+0x548)||word(p+0x17b4)!=10||word(p+0x54c)!=0x41700000u)return 0;
 }else if(word(p+0x2f4)!=0x11600u||hp<=10||hp>half(p+0x548))return 0;
 gh_title_player_view *target=NULL;const gh_title_player_view *source=NULL;
 return !gh_hitarea_object_actor(body,&target)&&target==&e->object.view&&
    !gh_hitarea_object_last_hit_actor(body,&source)&&source!=target&&
    registered_counter_body_sender(e,source)!=NULL;
}

/* 26ED68 reads the receiver after the fully authenticated Take. PCM birth
 * must retain this resource/C1/ledger, independently of a later source SEQ. */
int gh_enemy_r103_counter_body_pressure_voice(const gh_actor_model *model)
{
 if(!gh_enemy_entry_model_is_r103_balcony(model)||!model->motion_owner)return 0;
 const gh_enemy_entry *e=model->enemy_entry;const gh_actor_motion *m=model->motion_owner;
 const uint8_t *p=model->root.bytes;
 if(!p||model->root.size<0x1944||e->object.view.bytes!=p||m->b.model!=model||
    !registered_reaction_invocation(e,m,0)||m->motion.frames!=96||p[0x436]||
    !(m->sequence_time>=64&&m->sequence_time<96)||
    !arena_motion_sample_pair(m,p,0x138,0x140,10,0,8,0)||
    word(p+0x564)!=0x227||word(p+0x2f4)!=0x11600u||word(p+0x6ec)||word(p+0x424)||
    word(p+0x16d0)!=0x04200002u||word(p+0x16d4)!=0x08000000u||
    p[0x17bc]!=2||p[0x17bd]!=2||word(p+0x16dc)||word(p+0x16ec)||
    word(p+0x16e8)<=200||word(p+0x16e8)>220||word(p+0x54c)!=0x41700000u||
    word(p+0x17b4)!=10||word(p+0x17ac)>half(p+0x548))return 0;
 const int hp=(int16_t)half(p+0x54a);
 return hp>0&&word(p+0x17ac)==(uint32_t)hp+10u;
}

/* 20A178 can still see Give2E after 25EDF4 selected the grounded
 * death. Verify the issuer and the landed C1 before 20A3D8 tests HP. */
static int registered_counter_landed_take(const gh_enemy_actor *enemy,
 const gh_hitarea_object *body,const gh_title_player_view *source)
{
 const gh_enemy_entry *e=&enemy->entry;
 const gh_actor_motion *m=&enemy->motion.motion;
 const uint8_t *p=e->object.view.bytes;
 if(!enemy->hitareas.created[0]||body!=&enemy->hitareas.units[0]||!body->bytes||body->size<0x64||
    body->fallback||body->group!=2||body->state!=e->b.init||word(body->bytes+0x40)!=UINT32_MAX||
    word(body->bytes+0x44)!=0x002e0000u||word(body->bytes+0x4c)!=10||word(body->bytes+0x60)!=3||
    !gh_enemy_entry_model_is_r103_balcony(&e->initialize.model.model)||!p||e->object.view.size<0x17d0||
    word(p+0x2f4)!=0x10102||half(p+0x54a)||word(p+0x564)!=0x227||word(p+0x6ec)||
    word(p+0x16d0)!=0x04200002u||word(p+0x16d4)!=0x08000000u||p[0x17c3]>1||
    !owned_reaction_invocation(enemy)||!(m->sequence_time>=0&&m->sequence_time<m->motion.frames)||
    !(arena_motion_sample_flags(m,p,0x380,5,2u*p[0x17c3],1,0x208)||
      arena_motion_sample_flags(m,p,0x388,5,2u*p[0x17c3],1,0x208)))return 0;
 gh_title_player_view *target=NULL;const gh_title_player_view *last=NULL;
 return !gh_hitarea_object_actor(body,&target)&&target==&e->object.view&&source!=target&&
    !gh_hitarea_object_last_hit_actor(body,&last)&&last==source&&registered_counter_body_sender(e,source);
}

static int registered_recoil_take(const gh_enemy_actor *enemy,int committed)
{
    if(!enemy||!enemy->hitareas.created[0])return 0;
    const gh_enemy_entry *entry=&enemy->entry;
    if(entry->request.dependency_kind==0x215)return registered_twin_air_take(enemy,committed?TWIN_AIR_REACTED:TWIN_AIR_FRESH);
    const gh_hitarea_object *body=&enemy->hitareas.units[0];
    const uint8_t *p=entry->object.view.bytes;
    if(!entry->b.work||!p||entry->object.view.size<0x1944||entry->object.view.original_vtable214!=0x4479c8||
       !body->bytes||body->size<0x64||body->fallback||body->group!=2||
       body->state!=entry->b.init||word(body->bytes+0x40)!=UINT32_MAX||
       word(body->bytes+0x44)!=0x002e0000u||word(body->bytes+0x4c)!=10||word(body->bytes+0x60)!=3)
        return 0;
    if(registered_counter_body_take(enemy,committed))return 1;
    if(entry->b.work->room==0x105&&entry->request.dependency_kind==0x203)
        return md1_counter_knockout(enemy,committed)||md1_airborne_collision(enemy,committed);
    const int recovery=entry->b.work->room==0x101&&entry->request.dependency_kind==0x200;
    /* 213F68/214130 keeps B8/BC through both chase variants. R103's
     * second MD0 may take the same 262750 body Give while this C1 owns
     * its sample. 20A3D8 tests the receiver; the sender may have zero HP. */
    const gh_actor_motion *chase=&enemy->motion.motion;
    const int md0_chase=entry->request.dependency_kind==0x200&&p[0x1650]==24&&
        gh_enemy204_is_r103_entry(&entry->request,entry->b.work->room)&&
        entry->initialize.model.occurrence==0&&entry->resource.kind==0x204&&
        !word(p+0x6ec)&&!gh_enemy_timers_held_weapon(&enemy->timers)&&
        !gh_enemy_timers_room_weapon(&enemy->timers)&&p[0x17c3]<=1&&
        owned_reaction_invocation(enemy)&&chase->motion.frames==70&&!p[0x436]&&
        chase->sequence_time>=0&&chase->sequence_time<69&&
        arena_motion_sample_flags(chase,p,0xb8,10,2u*p[0x17c3],0,0)&&
        word(p+0x16e8)<=(committed?200u:180u);
    if(recovery){
        /* The unarmed 23C620 receiver retains its own 6C pair through
         * impact. 20A3D8 checks the receiver's HP, not the sender's. */
        if(!gh_enemy_entry_model_is_default_counter(&entry->initialize.model.model)||
           entry->request.dependency_flags||word(p+0x6ec)||gh_enemy_timers_held_weapon(&enemy->timers)||
           gh_enemy_timers_room_weapon(&enemy->timers)||p[0x17bd]!=1||
           !owned_reaction_invocation(enemy)||!default_6c_sample(&enemy->motion.motion,p)||
           (committed?word(p+0x17ac):half(p+0x54a))>half(p+0x548))return 0;
    }else if(!md0_chase&&(entry->request.dependency_kind!=0x203||p[0x1650]!=24||
        !gh_enemy204_is_r103_entry(&entry->request,entry->b.work->room)))return 0;
    /* Standing, ordinary unamplified arm only. 431834 selects 20C784.
     * Retries and the post-hit services must see the actual committed loss. */
    const int hp=(int16_t)half(p+0x54a);
    /* 20C784 keeps the interrupted 69C call until 1101 opens. Its
     * authored 40..57 interval adds 0x800 to 0x80. Neither selects the critical
     * 100, airborne or grounded branches. Preserve the actual sample. */
    const unsigned swing_flags=half(p+0x3ac);
    const int swing=!recovery&&p[0x17bd]==1&&(swing_flags==0x80||(swing_flags==0x880&&
        word(p+0x16e8)<=(committed?200u:180u)))&&
        word(p+0x16d0)==0x04200002u&&word(p+0x16d4)==0x08000400u&&owned_reaction_invocation(enemy)&&
        arena_motion_sample(&enemy->motion.motion,p,0x69c,10,5,swing_flags);
    if((!swing&&(word(p+0x16d0)!=0x04200402u||word(p+0x16d4)!=0x08000000u||half(p+0x3ac)))||
       p[0x17bc]!=1||!isfinite(number(p+0x1740))||!isfinite(number(p+0x1734))||
       number(p+0x1740)>0||number(p+0x1734)>0)return 0;
    if(committed){
        if(word(p+0x2f4)!=0x1101||hp<=0||word(p+0x17ac)!=(uint32_t)hp+10||
           word(p+0x17b4)!=10||word(p+0x54c)!=0x41700000u)return 0;
    }else if(word(p+0x2f4)!=(recovery?0x16c00u:md0_chase?0x01010700u:swing?0x11500u:0x10000u)||hp<=10)return 0;
    gh_title_player_view *target=NULL;
    const gh_title_player_view *source=NULL;
    if(gh_hitarea_object_actor(body,&target)||target!=&entry->object.view||
       gh_hitarea_object_last_hit_actor(body,&source)||!source||source==target||
       !source->bytes||source->size<0x1944||source->original_vtable214!=0x4479c8||
       word(source->bytes+0x564)!=(recovery||swing?0x203u:0x200u)||half(source->bytes+0x2f4)!=0x0301||
       (source->bytes[0x2f6]!=1&&source->bytes[0x2f6]!=2)||
       !(word(source->bytes+0x16d0)&0x1000u))return 0;
    const gh_enemy_entry *sender=registered_body_sender(entry,source);
    if(!sender||sender->resource.bytes!=entry->resource.bytes||
       !gh_enemy_entry_model_has_registered_resource(&entry->initialize.model.model))return 0;
    const gh_actor_model *model=&sender->initialize.model.model;
    if(!model->motion_owner||model->motion_owner->b.model!=model)return 0;
    if(recovery)return half(source->bytes+0x2fe)==0x202&&word(source->bytes+0x214)==0x4479c8&&
        /* 2501C4 sets 3 before publishing Give. 1FDFD8 resets the
         * sender's Take at 1FD4F0 before the 1FCF20 collision query.
         * The normal-speed, unpaused sample therefore carries 2. */
        !(word((const uint8_t *)entry->b.work+0x5d8)&0x80000000u)&&
        entry->b.work->canonical_rate574==1.0f&&word(source->bytes+0x5a8)==0x3f800000u&&
        word(source->bytes+0x54c)==0x40000000u&&
        gh_actor_motion_bound_md1_recoil(model->motion_owner);
    return gh_actor_motion_bound_arena_recoil(model->motion_owner);
}

/* Shared Move stun gate. For MD1, 4300A0 -> 208E48 reaches the same
 * 208E84 draw as the registered R102 response. */
static int gh_stage7_native19_receiver(const gh_enemy_actor *);
static int r803_em44_body_take(const gh_enemy_actor *,const gh_hitarea_object *,const gh_title_player_view *);
static int r803_shield_collateral_take(const gh_enemy_actor *,const gh_hitarea_object *,const gh_title_player_view *);
static int r802_falling_body_take(const gh_enemy_actor *,const gh_hitarea_object *,const gh_title_player_view *);
static int r700_wave_falling_body_take(const gh_enemy_actor *,const gh_hitarea_object *,const gh_title_player_view *);
static int r701_em25_body_take(const gh_enemy_actor *,const gh_hitarea_object *,
                               const gh_title_player_view *);
static int r600_native_falling_body_take(const gh_enemy_actor *,const gh_hitarea_object *,const gh_title_player_view *);
int gh_enemy_registered_body_collateral_take(const gh_enemy_actor *enemy)
{
  const gh_title_player_view *source = NULL;
  const int r206 = enemy && !gh_hitarea_object_last_hit_actor(&enemy->hitareas.units[0], &source) &&
                   r206_jump_body_take(enemy, &enemy->hitareas.units[0], source);
  if(enemy&&gh_enemy_r700_wave_body_retained(enemy))return 1;
  return (enemy && source &&
          (r600_native_falling_body_take(enemy, &enemy->hitareas.units[0], source) ||
           r802_falling_body_take(enemy, &enemy->hitareas.units[0], source) ||
           r803_shield_collateral_take(enemy, &enemy->hitareas.units[0], source))) ||
         (enemy && source &&
          (r701_em25_body_take(enemy, &enemy->hitareas.units[0], source) ||
           r803_em44_body_take(enemy, &enemy->hitareas.units[0], source))) ||
         r206 || registered_em0a_body_take(enemy, 0x2e) || registered_r102_recoil_response(enemy) ||
         registered_recoil_take(enemy, 1);
}

int gh_enemy_registered_charge_body_take(const gh_enemy_actor *enemy)
{
    return registered_em0a_body_take(enemy,0x2f);
}

static int r100_counter_collateral(const gh_enemy_actor *enemy,const uint8_t *actor,
    const gh_title_player_view *source, uint32_t power)
{
    return source&&source!=&enemy->entry.object.view&&source->bytes&&source->size>=0x642&&
        source->original_vtable214==0x4479c8&&word(source->bytes+0x214)==0x4479c8&&
        half(source->bytes+0x2fe)==0x202&&r100_stamp19(enemy,actor)&&
        word(source->bytes+0x564)==0x200&&half(source->bytes+0x640)==20&&
        source->bytes[0x2f4]==1&&source->bytes[0x2f5]==0x1d&&power==10;
}
/* OM3BE publishes the same environmental Give to every valid cEm00 receiver. */
static int r100_devils_stamp10_recoil(const gh_enemy_entry *entry,const gh_hitarea_object *body,
    const gh_title_player_view *source)
{
    const uint8_t *p=entry->object.view.bytes;
    if(!entry->b.work||entry->b.work->room!=0x100||half(p+0x2fe)!=0x220||
       word(p+0x564)!=0x220||half(p+0x640)!=0xff||half(body->bytes+0x46)!=0x2e||
       word(body->bytes+0x4c)!=10||word(body->bytes+0x40)!=UINT32_MAX||half(body->bytes+0x44)||
       !source||!source->bytes||source->size<0x17b8||
       source->original_vtable214!=0x4479c8||word(source->bytes+0x214)!=0x4479c8)
        return 0;
    const uint8_t *from=source->bytes;
    return half(from+0x2fe)==0x202&&word(from+0x564)==0x200&&half(from+0x640)==10&&
        from[0x1650]==5&&word(from+0x16c4)==6&&!half(from+0x54a)&&
        half(from+0x2f4)==0x0301&&from[0x2f6]==1&&!from[0x2f7]&&word(from+0x17b4)==80;
}

static int devil_projectile_source(const gh_title_player_view *source,uint32_t power)
{
    return power==20&&source&&source->bytes&&source->size==0x630&&
        source->original_vtable214==0x4290c8&&word(source->bytes+0x214)==0x4290c8&&
        half(source->bytes+0x2fe)==0x3be&&word(source->bytes+0x610)==3;
}

/* A transformed EM20 can hit the original EMS actors. The retained Take
 * must resolve to the real OM3BE, including while impact is suspended. */
/* OM3BE can interrupt several registered actors. The Take dispatcher
 * overwrites the action before recoil consumes the sample. Keep each
 * original action paired with its clip at entry, then verify only the
 * issued motion and sequence until release. */
static int projectile_motion_sample(const gh_actor_motion *m,const uint8_t *p,int before_take)
{
    static const struct {
        unsigned dependency,row,blend,count,flags,action,behavior,status;
    } samples[]={
        {0x227,0x098,10,0,0x000,0x10000,0x04200502,0x08000000},
        {0x200,0x1b8, 5,6,0x010,0x14200,0x24200102,0x08000000},
        {0x200,0x3c4,10,0,0x000,0x16c00,0x24200502,0x08000000},
        {0x202,0x784, 2,1,0x000,0x10101,0x24200102,0x08000000},
        {0x202,0x78c, 2,1,0x000,0x10101,0x24200102,0x08000000},
        {0x202,0x648,10,0,0x000,0x10000,0x24200502,0x08000000},
        {0x202,0x658,10,0,0x000,0x10700,0x24200502,0x08000000},
        {0x202,0x66c,10,0,0x000,0x1010900,0x24200502,0x08000000},
        {0x202,0x674,10,0,0x000,0x1010900,0x24200502,0x08000000},
        {0x202,0x67c, 5,0,0x000,0x1010800,0x24200102,0x08000001},
        {0x202,0x684, 5,0,0x000,0x1010800,0x24200102,0x08000001},
        {0x200,0x5e0, 5,3,0x004,0x10701,0x24201102,0x08000000},
        {0x203,0x5e0, 5,3,0x004,0x10701,0x04201102,0x08000000},
        {0x20a,0xabc, 5,3,0x004,0x10701,0x04201102,0x08000000},
        {0x202,0x6c4,10,8,0x9c0,0x11600,0x24200102,0x08000000},
        {0x202,0x69c,10,5,0x000,0x11500,0x24200102,0x08000400},
        {0x202,0x69c,10,5,0x880,0x11500,0x24200102,0x08000400},
        {0x202,0x69c,10,5,0x080,0x11500,0x24200102,0x08000400},
        {0x203,0x6a4,10,5,0x9c0,0x11500,0x04200102,0x08000400},
        {0x203,0x6f4,10,4,0x010,0x11500,0x04200102,0x08000400},
        {0x20a,0x828,10,0,0x000,0x10000,0x04200502,0x08000000},
        {0x20a,0x838,10,0,0x000,0x10700,0x04200502,0x08000000}
    };
    for(unsigned i=0;i<sizeof(samples)/sizeof(samples[0]);i++){
        if(word(p+0x564)!=samples[i].dependency)continue;
        if(before_take&&(word(p+0x2f4)!=samples[i].action||word(p+0x16d0)!=samples[i].behavior||
                         word(p+0x16d4)!=samples[i].status))continue;
        if(arena_motion_sample(m,p,samples[i].row,samples[i].blend,samples[i].count,samples[i].flags))return 1;
    }
    return 0;
}

int gh_enemy_devil_projectile_take(const gh_enemy_actor *enemy)
{
    if(!enemy||!enemy->hitareas.created[0])return 0;
    const gh_enemy_entry *e=&enemy->entry;
    const gh_hitarea_object *body=&enemy->hitareas.units[0];
    const uint8_t *p=e->object.view.bytes;
    gh_title_player_view *owner=NULL;
    const gh_title_player_view *source=NULL;
    if(!e->b.work||!p||e->object.view.size<=0x17bd||half(p+0x2fe)!=0x202)return 0;
    /* TXE0 retains the EM00 registration and binds the exchanged EM27
     * to the same MD0. Its live selectors belong to the new dependency. */
    const int exchange=e->b.work->room==0x102&&registered_em27_contact_owner(enemy,p)&&
        gh_enemy_entry_has_exchange_item(e)&&word(p+0x560)==0x9c1;
    if((!exchange&&(e->b.work->room!=0x105||e->request.dependency_flags||
                    word(p+0x564)!=e->request.dependency_kind))||
       !body->bytes||body->size<0x64||body->state!=e->b.init||body->fallback||body->group!=2||
       word(body->bytes+0x40)!=UINT32_MAX||word(body->bytes+0x44)!=0x002e0000||
       word(body->bytes+0x60)!=3||gh_hitarea_object_actor(body,&owner)||owner!=&e->object.view||
       gh_hitarea_object_last_hit_actor(body,&source)||!devil_projectile_source(source,word(body->bytes+0x4c))||
       gh_enemy_timers_held_weapon(&enemy->timers)||gh_enemy_timers_room_weapon(&enemy->timers)||
       !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model)||
       !owned_reaction_invocation(enemy))return 0;
    const gh_actor_motion *m=&enemy->motion.motion;
    if(!(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
    if(!projectile_motion_sample(m,p,0))return 0;
    switch(word(p+0x564)){
    case 0x227:return exchange;
    case 0x200:return !e->initialize.model.occurrence&&p[0x17bc]==1&&gh_actor_motion_registered_md0_wave_counter(&m->b);
    case 0x202:return e->initialize.model.occurrence==4&&p[0x17bc]==1&&
                      !enemy->timers.loose&&!enemy->timers.room_weapon_drop_stage;
    case 0x203:return e->initialize.model.occurrence==1&&p[0x17bc]==1&&
                      gh_enemy_entry_model_is_default_counter(&e->initialize.model.model);
    case 0x20a:return e->initialize.model.occurrence==2&&!p[0x17bc]&&gh_actor_motion_registered_em0a_resource(&m->b);
    default:return 0;
    }
}

static int devil_projectile_contact(const gh_enemy_actor *enemy,
    const gh_title_player_view *source,uint32_t power)
{
    return enemy->entry.b.work&&devil_projectile_source(source,power)&&
        (enemy->entry.b.work->room==0x100||gh_enemy_devil_projectile_take(enemy));
}
static int r103_counter_collateral(const gh_enemy_actor *enemy,const gh_title_player_view *source,
    uint32_t power)
{
    if(!r103_first_wave_em00(enemy)||!source||source==&enemy->entry.object.view||
       !source->bytes||source->size<=0x1650||source->original_vtable214!=0x4479c8||power!=10)return 0;
    const uint8_t *p=source->bytes;
    if(word(p+0x214)!=0x4479c8)return 0;
    const unsigned stamp=half(p+0x640);
    return half(p+0x2fe)==0x204&&word(p+0x564)==0x200&&p[0x1650]==24&&
        (stamp==2||stamp==3)&&p[0x2f4]==1&&p[0x2f5]==0x1d;
}

/* The 24F638 heavy recoil enables the body's original 262750 Give2E.
 * Both twin slots are original 0204 actors with the shared Take vtable. */
static int r103_heavy_recoil_collateral(const gh_enemy_actor *enemy,
    const gh_title_player_view *source,uint32_t power)
{
    const uint8_t *target=enemy->entry.object.view.bytes;
    if(!r103_boss_player_strike_target(enemy,target)||!source||
       source==&enemy->entry.object.view||!source->bytes||source->size<0x642||
       source->original_vtable214!=0x4479c8||power!=10)return 0;
    const uint8_t *p=source->bytes;
    return word(p+0x214)==0x4479c8&&half(p+0x2fe)==0x204&&
        word(p+0x564)==0x215&&half(p+0x640)==1&&
        word(target+0x564)==0x214&&half(target+0x640)==0&&
        half(p+0x2f4)==0x0301&&(p[0x2f6]==1||p[0x2f6]==2)&&!p[0x2f7];
}

/* The live R200 holder's existing 262750 body Give2E reaches the same
 * environment Take arithmetic as the already supported R103 recoil pair. */
static int r200_heavy_recoil_collateral(const gh_enemy202_hit_call *call,
    const gh_enemy_actor *enemy,const gh_title_player_view *source,uint32_t power)
{
    const gh_enemy_entry *entry=&enemy->entry;
    const uint8_t *target=entry->object.view.bytes;
    if(!entry->b.work||!gh_enemy201_is_r200_entry(&entry->request,entry->b.work->room)||
       entry->request.entry_number!=2||entry->request.dependency_kind!=0x200||
       half(target+0x2fe)!=0x201||word(target+0x564)!=0x200||half(target+0x640)!=2||
       target[0x1650]||!source||source==&entry->object.view||!source->bytes||
       source->size<0x17b8||source->original_vtable214!=0x4479c8||power!=10)return 0;
    const uint8_t *p=source->bytes;
    return word(p+0x214)==0x4479c8&&half(p+0x2fe)==0x201&&word(p+0x564)==0x21a&&
        !half(p+0x640)&&!p[0x1650]&&half(p+0x54a)>0&&half(p+0x54a)<0x8000u&&
        word(p+0x17b4)==80&&(word(p+0x16d0)&0x1000u)&&
        half(p+0x2f4)==0x0301&&(p[0x2f6]==1||p[0x2f6]==2)&&!p[0x2f7]&&
        (call->phase||(half(target+0x2f4)==0x6b00&&target[0x2f6]==1&&!target[0x2f7]));
}

static gh_actor_motion_status emit_enemy_sound(gh_motion_sound_request *request,
    gh_enemy_actor *enemy, int16_t bank, uint16_t program, uint32_t *frontier)
{
    const gh_actor_motion_bindings *b = &enemy->motion.motion.b;
    if (!b->sound || !b->model) return stop(frontier, 0x2cba48);
    if (!request->model) {
        *request = (gh_motion_sound_request){
            .model = b->model, .actor = &enemy->entry.object.view, .bank = bank,
        };
        memcpy(&request->program, &program, sizeof(program));
    }
    uint32_t handle;
    gh_actor_motion_status status = b->sound(b->sound_context, request, &handle, frontier);
    if (status) return status;
    *request = (gh_motion_sound_request){0};
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status enemy_receive_sound(gh_enemy202_hit_call *call,
    gh_enemy_actor *enemy,int16_t bank,uint16_t program,uint32_t *frontier)
{
    return emit_enemy_sound(&call->pressure_sound,enemy,bank,program,frontier);
}

enum { PRESSURE_CORE_SOUND = 40, PRESSURE_LOCAL_SOUND };
#include "game_enemy_r700_native276_pressure.h"

/* 445B50[276-250] goes to 26ED10. Both sounds precede the timer
 * write and pressure reset. The second call must resume the same debit. */
int gh_enemy_r700_native276_pressure_sound_request(const gh_actor_model *model,
                                                   const gh_motion_sound_request *q)
{
  const gh_enemy_entry *entry = model ? model->enemy_entry : NULL;
  const gh_enemy202_move *s = entry ? entry->reaction_move : NULL;
  if (!s || !s->enemy || entry != &s->enemy->entry || s->runtime.entry != entry ||
      model != &entry->initialize.model.model || entry->request.dependency_kind != 0x276 || !q ||
      q != &s->damage.pressure_sound || q->model != model || q->actor != &entry->object.view || q->part ||
      q->other_actor || q->argument7 || q->argument8 || q->sequence_owner || q->sequence_record_index ||
      q->sequence_surface || s->damage.reacted || !late_square_take(s->enemy, s->player))
    return 0;
  for (unsigned i = 0; i < sizeof(q->sequence_record); ++i)
    if (q->sequence_record[i])
      return 0;
  const uint8_t *p = entry->object.view.bytes;
  const unsigned before = word(p + 0x17ac), power = word(p + 0x17b4);
  if (!before || before > half(p + 0x548) || p[0x17bd] != 2 || (int32_t)word(p + 0x16e8) <= 200 ||
      (int32_t)word(p + 0x16ec) > 0 || half(p + 0x17ca) != 10 ||
      power != word(s->enemy->hitareas.units[0].bytes + 0x4c) *
                   (1u + !!(half(p + 0x3ac) & 0x100u)) ||
      half(p + 0x54a) != (before > power ? before - power : 0u))
    return 0;
  return (s->damage.phase == PRESSURE_CORE_SOUND && !q->bank && q->program == 0xf7) ||
         (s->damage.phase == PRESSURE_LOCAL_SOUND && q->bank == 1 &&
          (uint16_t)q->program == (uint16_t)(word(p + 0x424) + 0x14u));
}

/* 26ED68 emits CORE F7 and then 1595F0(actor)+14 in the actor bank.
 * 445C10 selects 150 ticks for ranks 1/2, 300 for ranks 3..5.
 * A paused cue must finish before 26EE10 clears either counter. */
gh_actor_motion_status gh_enemy_pressure_cues_0026ed68(gh_enemy_actor *enemy,unsigned rank,
    gh_motion_sound_request *pending,uint8_t *phase,uint32_t *frontier)
{
    if(!enemy||!enemy->entry.object.view.bytes)return stop(frontier,0x26ecd0);
    uint8_t *p=enemy->entry.object.view.bytes;
    if(!phase||!pending||(*phase&&*phase!=PRESSURE_CORE_SOUND&&*phase!=PRESSURE_LOCAL_SOUND))
        return stop(frontier,0x26ed68);
    if(!*phase)*phase=PRESSURE_CORE_SOUND;
    const int local=*phase==PRESSURE_LOCAL_SOUND;
    if(pending->model&&(pending->model!=enemy->motion.motion.b.model||
       pending->actor!=&enemy->entry.object.view||pending->bank!=local||
       (uint16_t)pending->program!=(local?(uint16_t)(word(p+0x424)+0x14u):0xf7u)))
        return stop(frontier,0x2cba48);
    if (*phase == PRESSURE_CORE_SOUND) {
        gh_actor_motion_status status = emit_enemy_sound(pending, enemy, 0, 0xf7, frontier);
        if (status) return status;
        *phase = PRESSURE_LOCAL_SOUND;
    }
    if (*phase == PRESSURE_LOCAL_SOUND) {
        const uint16_t program = (uint16_t)(word(p + 0x424) + 0x14u); /* 1595F0 */
        gh_actor_motion_status status = emit_enemy_sound(pending, enemy, 1, program, frontier);
        if (status) return status;
        put(p + 0x16ec, rank >= 3 && rank <= 5 ? 300u : 150u);
        put(p + 0x16e8, 0);
        put(p + 0x16dc, 0); /* 26EE40(actor, 0, 0) leaves the manager timer alone. */
        *phase = 0;
    }
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status finish_pressure_0026ecd0(gh_enemy202_hit_call *call,
    gh_enemy_actor *enemy,unsigned rank,unsigned resume,uint32_t *frontier)
{
    gh_actor_motion_status status=gh_enemy_pressure_cues_0026ed68(enemy,rank,
        &call->pressure_sound,&call->phase,frontier);
    if(!status)call->phase=(uint8_t)resume;
    return status;
}

static int r200_catapult_contact(const gh_enemy_actor *enemy,const gh_hitarea_object *body,
 const gh_title_player_view *source)
{
    if(!enemy||!body||!body->bytes||body->size<0x50||!source||!source->bytes||source->size!=0x640)
        return 0;
    const gh_enemy_entry *entry=&enemy->entry;
    const uint8_t *p=entry->object.view.bytes;
    return gh_enemy201_is_r200_entry(&entry->request,entry->b.work->room)&&
        word(p+0x564)==0x21a&&!half(p+0x640)&&source->original_vtable214==0x428c20&&
        half(source->bytes+0x2fe)==0x3bd&&word(source->bytes+0x2f4)==0x00000300u&&
        !half(body->bytes+0x44)&&half(body->bytes+0x46)==0x52&&word(body->bytes+0x4c)==20;
}

/* Original scenery Give paths set the environment flag in 20A5DC's VT+AC call. */
static int grenade_contact(const gh_enemy_actor *enemy,const gh_title_player_view *source,
    uint16_t effect,uint32_t power)
{
    if(effect!=0x30||power!=50||!enemy||!source||!source->bytes||source->size!=0x680||
       source->original_vtable214!=0x4282f0||word(source->bytes+0x214)!=0x4282f0||
       half(source->bytes+0x2fe)!=0x364||source->bytes[0x2f4]!=3||
       !enemy->entry.b.work)return 0;
    const uint8_t *actor=enemy->entry.object.view.bytes;
    const unsigned stamp=half(actor+0x640);
    const int wave = enemy->entry.b.work->room == 0x700;
    if (wave) {
      if (enemy->stage != 13 || enemy->motion.motion.b.model != &enemy->entry.initialize.model.model ||
          !(gh_r700_em24_recovery_binding(&enemy->motion.motion.b) ||
            (enemy->entry.request.dependency_kind == 0x20f && !enemy->entry.request.dependency_flags &&
             gh_r700_wave_resource(&enemy->motion.motion.b))) ||
          !gh_r700_om364_actor(enemy->entry.b.pools, source, enemy->entry.b.work))
        return 0;
    } else if (enemy->entry.b.work->room != 0x101)
      return 0;
    if (!wave && word(actor + 0x564) == 0x20f)
      return actor[0x1650] == 6 && gh_enemy202_is_r101_em0f_stamp(stamp);
    /* The last OM364 of an earlier wave is still a real two-group
     * attacker when the next EMS batch enters. Match its live owner,
     * the actual Take packet and the receiver's registered resource. */
    const gh_enemy_entry *entry=&enemy->entry;
    const gh_hitarea_object *body=&enemy->hitareas.units[0];
    const gh_room_pools *pools=entry->b.pools;
    gh_title_player_view *receiver=NULL;
    const gh_title_player_view *giver=NULL;
    if((!wave&&!gh_enemy_entry_model_is_r101_wave4(&entry->initialize.model.model))||
       !enemy->hitareas.created[0]||!body->bytes||body->size<0x64||body->fallback||
       body->state!=entry->b.init||body->group!=2||word(body->bytes+0x60)!=3||
       word(body->bytes+0x40)!=UINT32_MAX||half(body->bytes+0x44)||
       half(body->bytes+0x46)!=effect||word(body->bytes+0x4c)!=power||
       gh_hitarea_object_actor(body,&receiver)||receiver!=&entry->object.view||
       gh_hitarea_object_last_hit_actor(body,&giver)||giver!=source||
       !pools||!pools->initialized||!pools->objects||pools->object_slots>pools->object_capacity)return 0;
    for(size_t i=0;i<pools->object_slots;i++){
        const gh_room_object_binding *binding=pools->objects+i;
        if(binding->kind!=GH_ROOM_OBJECT_OM||!binding->object||!binding->owner)continue;
        const gh_om_object *object=binding->object;
        if(source!=&object->view)continue;
        const gh_om_factory *factory=binding->owner;
        const gh_om364_state *state=(const gh_om364_state *)object->initialization;
        return object->registered && object->runtime_created && object->runtime_kind == 0x364 &&
               object->runtime_resource_id == 0xffff && object->handle == binding->handle &&
               factory->bindings.pools == pools && factory->bindings.work == entry->b.work && state &&
               state->setup_stage == 8 && !state->parent && !state->parent_handle &&
               !word(source->bytes + 0x600) && state->areas_created[0] && state->areas_created[1] &&
               /* Before 1B0F70 clears the two groups, the native wave can
             * consume Give30 and Give48 is still armed. After the clear
             * only the receiver's original Take owns this packet. */
               state->areas[0].bytes && state->areas[1].bytes && state->areas[0].size >= 0x50 &&
               state->areas[1].size >= 0x50 &&
               ((wave && half(state->areas[0].bytes + 0x46) == 0x30 &&
                 word(state->areas[0].bytes + 0x4c) == 50 && half(state->areas[1].bytes + 0x46) == 0x48 &&
                 word(state->areas[1].bytes + 0x4c) == 50) ||
                (!half(state->areas[0].bytes + 0x46) && !word(state->areas[0].bytes + 0x4c) &&
                 !half(state->areas[1].bytes + 0x46) && !word(state->areas[1].bytes + 0x4c)));
    }
    return 0;
}

int gh_enemy_wave4_grenade_post(const gh_enemy_actor *enemy)
{
    if(!enemy||!gh_enemy_entry_model_is_r101_wave4(&enemy->entry.initialize.model.model))return 0;
    const uint8_t *p=enemy->entry.object.view.bytes;
    const gh_title_player_view *source=NULL;
    return word(p+0x2f4)==0x02000801&&word(p+0x17b4)==50&&half(p+0x54a)&&
        word(p+0x17ac)==half(p+0x54a)+50u&&word(p+0x17ac)<=half(p+0x548)&&
        !gh_hitarea_object_last_hit_actor(&enemy->hitareas.units[0],&source)&&
        grenade_contact(enemy,source,0x30,50);
}

/* The R100 OM307's authored A-box (1891CC/1891E0) publishes Give53/10.
 * Its +640 bytes belong to OM307 work, not an enemy placement stamp. */
static int r100_om307_contact(const gh_enemy_actor *enemy,const gh_hitarea_object *body,
    const gh_title_player_view *source)
{
    if(!enemy||!r100_stamp19(enemy,enemy->entry.object.view.bytes)||
       enemy->entry.request.object_kind!=0x202||enemy->entry.request.dependency_kind!=0x203||
       enemy->entry.request.entry_number!=19||!body||!body->bytes||body->size<0x64||
       half(body->bytes+0x46)!=0x53||word(body->bytes+0x4c)!=10||
       word(body->bytes+0x40)!=UINT32_MAX||half(body->bytes+0x44)||word(body->bytes+0x60)!=3||
       !source||!source->bytes||source->size!=0xce0||
       source->original_vtable214!=0x423608||word(source->bytes+0x214)!=0x423608||
       half(source->bytes+0x2fe)!=0x307||
       (word(source->bytes+0x2f4)!=0x00000102u&&word(source->bytes+0x2f4)!=0x00000202u))return 0;
    const gh_title_player_view *v=&enemy->entry.object.view;const uint8_t *p=v->bytes;
    return v->original_vtable214==0x4479c8&&word(p+0x214)==0x4479c8&&
        half(p+0x2fe)==0x202&&!p[0x1650]&&!word(p+0x16c4);
}

/* OM307's original A box supplies Give53/10. Authenticate both registered
 * objects and the real producer, independently of placement or room. This is
 * the ordinary alive Take domain, not the old EM03 counter/death admission. */
static int registered_em0a_om307_contact(const gh_enemy_actor *enemy,
    const gh_hitarea_object *body,const gh_title_player_view *source)
{
 if(!enemy||!body||!body->bytes||body->size<0x64||!gh_om307_breakup_source(source))return 0;
 const gh_enemy_entry *entry=&enemy->entry;
 const gh_actor_model *model=&entry->initialize.model.model;
 gh_title_player_view *target=NULL;const gh_title_player_view *published=NULL;
 if (!gh_enemy_entry_model_is_registered(model) || entry->request.object_kind != 0x202 ||
     /* The same native A-box also hits R100's original MD0 stamp20.
     * Placement does not replace the OMS producer/registry checks below. */
     !((entry->request.dependency_kind == 0x20a && word(model->root.bytes + 0x564) == 0x20a) ||
       (r100_stamp20(enemy, model->root.bytes) && entry->request.dependency_kind == 0x200 &&
        entry->request.entry_number == 20 && !entry->request.appearance &&
        gh_enemy_entry_model_is_default_counter(model)) ||
       (r100_stamp19(enemy, model->root.bytes) && entry->request.dependency_kind == 0x203 &&
        /* The 6900 frontal counter and 630 retake keep their own
         * retry and draw rules, independently of the A-box owner. */
        (word(model->root.bytes + 0x16d0) == 0x04200002u ||
         word(model->root.bytes + 0x16d0) == 0x04210002u) &&
        /* 189818 releases the A-box as the last fragment group expires.
         * In phase 3 the live countdown and break flags must still agree. */
        (word(source->bytes + 0x2f4) != 0x302u ||
         (half(source->bytes + 0xcd0) > 0 && half(source->bytes + 0xcd0) <= 30 &&
          (word(source->bytes + 0x5b0) & 0x1au) == 0x12u)) &&
        entry->request.entry_number == 19 && !entry->request.appearance &&
        gh_enemy_entry_model_is_default_counter(model))) ||
     enemy->motion.motion.b.model != model || enemy->motion.motion.b.resource != entry->resource.bytes ||
     entry->resource.kind != 0x202 || !entry->resource.file_extent_known ||
     entry->resource.file_extent > entry->resource.size || body->fallback || body->group != 2 ||
     body->state != entry->b.init || gh_hitarea_object_actor(body, &target) ||
     target != &entry->object.view || gh_hitarea_object_last_hit_actor(body, &published) ||
     published != source || half(body->bytes + 0x46) != 0x53 || word(body->bytes + 0x4c) != 10 ||
     word(body->bytes + 0x40) != UINT32_MAX || half(body->bytes + 0x44) || word(body->bytes + 0x60) != 3)
   return 0;
 const gh_room_pools *pools=entry->b.pools;
 if(!pools||!pools->initialized||!pools->objects||pools->object_slots>pools->object_capacity)return 0;
 for(size_t i=0;i<pools->object_slots;i++){
  const gh_room_object_binding *binding=pools->objects+i;
  if(binding->kind!=GH_ROOM_OBJECT_OM||!binding->object||!binding->owner)continue;
  const gh_om_object *object=binding->object;
  if(source!=&object->view)continue;
  const gh_om_factory *factory=binding->owner;
  if(!object->registered||object->runtime_created||!object->source.bytes||object->source.type!=0x307||
     !object->initialization||object->handle!=binding->handle||
     factory->bindings.pools!=pools||factory->bindings.work!=entry->b.work)return 0;
  const gh_om307_state *state=(const gh_om307_state *)object->initialization;
  const gh_om_initializer_bindings *b=state->common.bindings;
  gh_actor_model *canonical=NULL;gh_title_player_view *producer=NULL;
  return b&&b==factory->bindings.initializer&&b->init==entry->b.init&&b->work==entry->b.work&&
     state->stage==8&&state->common.object==object&&state->a_created&&
     !gh_om_factory_model_at(factory,object->handle,&canonical)&&canonical==&state->common.model&&
     canonical->root.bytes==source->bytes&&canonical->root.alias_f0==source->alias_f0&&
     canonical->work==entry->b.work&&canonical->pools==pools&&
     state->box_a.bytes&&state->box_a.size==0x60&&!state->box_a.fallback&&
     state->box_a.group==1&&state->box_a.state==entry->b.init&&
     !gh_hitarea_object_actor(&state->box_a,&producer)&&producer==source&&
     half(state->box_a.bytes+0x46)==0x53&&word(state->box_a.bytes+0x4c)==10&&
     word(state->box_a.bytes+0x40)==UINT32_MAX&&!half(state->box_a.bytes+0x44);
 }
 return 0;
}

enum { WEST_COUNTER_SOUND = 33, WEST_COUNTER_RESET, DEFAULT_COUNTER_CALLEE = 54 };
int gh_enemy_registered_om307_take(const gh_enemy_actor *enemy)
{
 if(!enemy)return 0;
 const gh_hitarea_object *body=&enemy->hitareas.units[0];
 const gh_title_player_view *source=NULL;
 return !gh_hitarea_object_last_hit_actor(body,&source)&&
    registered_em0a_om307_contact(enemy,body,source);
}
static void restore_counter_hp(uint8_t *p);
static gh_actor_motion_status finish_west_counter(gh_enemy202_hit_call *,gh_enemy_actor *,uint32_t *);

/* Original 26A338 alternates the recoil angle without replacing the
 * actor's current motion. The three small-angle dependencies share
 * the same wrapping byte counter. */
static void recoil_angle_0026a338(uint8_t *p)
{
    const uint32_t kind=word(p+0x564);
    const uint32_t angle=kind==0x223||kind==0x275||kind==0x276?0x3dfa35ddu:0x3e860a92u;
    put(p+0x16fc,angle|(p[0x1700]&1u?0u:0x80000000u));
    p[0x1700]++;
}

/* 430FC8 selects 20B630 for EM0A, 43103C selects 20B644 for EM27. The rank roll
 * precedes Heat, saved HP and 26F1D8 even if recovery is impossible. */
static gh_actor_motion_status grounded_counter_0020b630(gh_game_init_state *init,uint8_t *p,
    unsigned rank,int *recovered,uint32_t *frontier)
{
    gh_game_mt mt=init->random;
    uint32_t draw;
    if(gh_game_mt_next_0030f348(&mt,&draw))return stop(frontier,0x31cfe0);
    int counter=(draw&gh_enemy_ground_counter_mask_0020b60c(word(p+0x564)))==0;
    if(rank>=3){
        if(gh_game_mt_next_0030f348(&mt,&draw))return stop(frontier,0x31cfe0);
        if(draw%3u==0)counter=1;
    }
    *recovered=0;
    if(counter&&!init->heat[0x10]&&(int32_t)word(p+0x17ac)>0){
        const float stagger=number(p+0x17cc);
        if(!isfinite(stagger))return stop(frontier,0x26f1d8);
        if(stagger<=0){
            restore_counter_hp(p);
            p[0x1866]=0;
            put(p+0x54c,0x40a00000u);
            put(p+0x17c4,UINT32_MAX);
            put_half(p+0x17c8,0);
            p[0x2f4]=1;p[0x2f5]=0x14;p[0x2f6]=p[0x2f7]=0;
            *recovered=1;
        }
    }
    init->random=mt;
    return GH_ACTOR_MOTION_OK;
}

/* 255EB0 phase 3 samples 630 on MD1 and B54 on MD2. Both can still
 * receive the box after the prior cooldown expires. Verify the sampled
 * C1 and the preceding hit separately from the new damage transaction. */
static int registered_om307_fall_retake(const gh_enemy_actor *enemy,const gh_enemy202_hit_call *call,
 int md2)
{
 if(!enemy)return 0;
 const gh_enemy_entry *entry=&enemy->entry;const gh_actor_motion *motion=&enemy->motion.motion;
 const gh_actor_model *model=&entry->initialize.model.model;const uint8_t *p=entry->object.view.bytes;
 const gh_object_view *r=&entry->resource;const gh_actor_motion_invocation *c=&motion->original_call;
 const unsigned row=md2?0xb54:0x630;
 if(!gh_enemy_entry_model_has_registered_resource(model)||model->motion_owner!=motion||
    motion->b.model!=model||motion->b.work!=entry->b.work||motion->b.resource!=r->bytes||
    motion->b.resource_bytes!=r->file_extent||motion->b.borrowed_resource_owner||motion->b.borrowed_resource_entry||
    motion->b.borrowed_resource_pools||motion->b.borrowed_resource_handle||motion->b.borrowed_resource_snapshot_known||
    !motion->bound||!motion->complete||!motion->sequence_valid||motion->motion.bytes!=r->bytes||
    motion->motion.size!=r->file_extent||r->file_extent<row+8||
    motion->motion.offset!=word(r->bytes+row)||motion->sequence_offset!=word(r->bytes+row+4)||
    motion->start_frame_bits||motion->blend_frames||p[0x17c3]>1||motion->flags!=(p[0x17c3]?2u:0u)||
    !c->complete||!c->release_previous||c->model!=model||c->work!=entry->b.work||c->resource!=r->bytes||
    c->resource_bytes!=r->file_extent||c->motion_offset!=motion->motion.offset||c->candidate_offset!=motion->sequence_offset||
    c->start_frame_bits||c->blend_frames||c->flags!=motion->flags||
    word(p+0x16d0)!=(md2?0x04210082u:0x04210002u)||word(p+0x16d4)!=0x08000000u||
    word(p+0x17b4)!=10||!isfinite(number(p+0x770))||!isfinite(number(p+0x1740))||!isfinite(number(p+0x1734))||
    number(p+0x770)>0||number(p+0x1740)>0||number(p+0x1734)>0)return 0;
 /* 630's first sample is clear. Its inclusive [1,31] interval selects
  * SEQ4. Recompute the actual flags before choosing the Take table. */
 const unsigned hp=half(p+0x54a),prior=word(p+0x17ac),seq=half(p+0x3ac);
 if((seq!=4&&(md2||seq||motion->sequence_time!=0))||
    !arena_motion_sample_flags(motion,p,row,0,motion->flags,1,seq))return 0;
 if(md2){
    if(hp)return 0;
 }else if(entry->request.dependency_flags||entry->initialize.model.occurrence!=1||
          p[0x17bc]!=1||p[0x17bd]!=1||prior>half(p+0x548)||!prior||prior>0x7fff||
          hp!=(prior>10?prior-10:0))return 0;
 if(!call->phase)return word(p+0x2f4)==0x00030a01u&&prior&&(md2?prior<=10:hp>0)&&!word(p+0x54c);
 return call->effect==0x53&&call->phase<=12&&(!md2||!prior)&&word(p+0x54c)==0x40400000u&&
    (call->phase<=4?word(p+0x2f4)==0x00030a01u:call->reacted&&word(p+0x2f4)==0x0a01u);
}

/* 20A3B0 refreshes17CA, then20A3EC declines a Give2E while the
 * receiver's 2543xx fall still has behavior1000. Its old12-point ledger
 * and issued5E0 C1 must survive this one-point collateral contact. */
static int twin_5e0_collateral(const gh_enemy_actor *enemy,const gh_hitarea_object *body,
 const gh_title_player_view *source)
{
 const gh_enemy_entry *e=&enemy->entry;const uint8_t *p=e->object.view.bytes;
 const gh_actor_motion *m=&enemy->motion.motion;gh_title_player_view *owner=NULL;const gh_title_player_view *last=NULL;
 if(!p||e->object.view.size<0x1944||!r103_boss_player_strike_target(enemy,p)||
    e->request.dependency_kind!=0x214||e->request.entry_number||e->initialize.model.occurrence!=3||
    word(p+0x564)!=0x214||half(p+0x640)||half(p+0x2fe)!=0x204||p[0x1650]!=15||
    e->object.view.original_vtable214!=0x4479c8||word(p+0x214)!=0x4479c8||
    word(p+0x2f4)!=0x10701u||p[0x622]!=1||p[0x17c3]||p[0x17bc]||p[0x17bd]!=1||
    word(p+0x16d0)!=0x04201002u||word(p+0x16d4)!=0x08001000u||word(p+0x6ec)||
    !half(p+0x54a)||half(p+0x54a)>=0x8000u||word(p+0x17ac)!=half(p+0x54a)+12u||
    word(p+0x17ac)>half(p+0x548)||word(p+0x17b4)!=12||p[0x436]||
    !isfinite(number(p+0x1740))||number(p+0x1740)>0||!isfinite(number(p+0x1734))||number(p+0x1734)>0||
    !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model)||
    !owned_reaction_invocation_flags(enemy,0)||m->blend_frames!=5||m->motion.frames!=48||
    !(m->sequence_time>=0&&m->sequence_time<13)||
    !arena_motion_sample_flags(m,p,0x5e0,5,0,3,4)||
    !enemy->hitareas.created[0]||body!=&enemy->hitareas.units[0]||!body->bytes||body->size<0x64||
    body->fallback||body->group!=2||body->state!=e->b.init||word(body->bytes+0x40)!=UINT32_MAX||
    word(body->bytes+0x44)!=0x002e0000u||word(body->bytes+0x4c)!=1||word(body->bytes+0x60)!=3||
    gh_hitarea_object_actor(body,&owner)||owner!=&e->object.view||source==owner||
    gh_hitarea_object_last_hit_actor(body,&last)||last!=source||!source||!source->bytes||source->size<0x1944||
    source->original_vtable214!=0x4479c8||word(source->bytes+0x214)!=0x4479c8||
    half(source->bytes+0x2fe)!=0x204||half(source->bytes+0x640)!=1||
    word(source->bytes+0x564)!=0x215||word(source->bytes+0x2f4)!=0x10901u||
    !(word(source->bytes+0x16d0)&0x1000u))return 0;
 const gh_enemy_entry *sender=registered_body_sender(e,source);
 if(!sender||sender->request.dependency_kind!=0x215||sender->request.entry_number!=1||
    sender->initialize.model.occurrence!=4||sender->resource.bytes!=e->resource.bytes)return 0;
 const gh_actor_motion *air=sender->initialize.model.model.motion_owner;
 return air&&registered_reaction_invocation(sender,air,2)&&gh_actor_motion_bound_boss_air(air)&&
    !air->step_stage&&!air->sequence_stage&&!air->sequence_pending;
}

/* Both partners can hit the same wall after a single shockwave.
 * 250914 protects each receiver. 20A3B0 refreshes 17CA before
 * 20A3EC declines Give2E without changing HP or drawing. */
static int twin_wall_contact(const gh_enemy_actor *enemy,const gh_hitarea_object *body,
    const gh_title_player_view *source)
{
    const gh_enemy_entry *e=&enemy->entry;
    const uint8_t *p=e->object.view.bytes;
    const gh_actor_motion *m=&enemy->motion.motion;
    gh_title_player_view *owner=NULL;
    const gh_title_player_view *last=NULL;
    if(!enemy->hitareas.created[0]||body!=&enemy->hitareas.units[0]||!body->bytes||
       body->size<0x64||body->fallback||body->group!=2||body->state!=e->b.init||
       word(body->bytes+0x44)!=0x002e0000u||word(body->bytes+0x4c)!=1||word(body->bytes+0x60)!=3||
       gh_hitarea_object_actor(body,&owner)||owner!=&e->object.view||source==owner||
       gh_hitarea_object_last_hit_actor(body,&last)||source!=last||
       m->b.model!=&e->initialize.model.model||!gh_actor_motion_bound_twin_wall(m)||
       p[0x2f6]!=3||!(word(p+0x16d0)&0x1000u)||half(p+0x3ac)!=4||p[0x436]||
       !arena_motion_sample_flags(m,p,0x578,3,m->flags,1,4))return 0;
    const gh_enemy_entry *sender=registered_body_sender(e,source);
    if(!sender||sender->request.entry_number==e->request.entry_number||
       sender->resource.bytes!=e->resource.bytes)return 0;
    const gh_actor_model *model=&sender->initialize.model.model;
    const gh_actor_motion *a=model->motion_owner;
    const uint8_t *s=source->bytes;
    return a&&a->b.model==model&&gh_actor_motion_bound_twin_wall(a)&&
       s[0x2f6]==3&&(word(s+0x16d0)&0x1000u)&&!s[0x436]&&
       arena_motion_sample_flags(a,s,0x578,3,a->flags,1,4);
}

/* 20A7FC adds five for the airborne partner's power-one hit. 26ECD0
 * can pause for both cues before the receiver enters state 1101. */
static int twin_air_recoil(const gh_enemy_actor *enemy,const gh_enemy202_hit_call *call,
    unsigned rank,int impact)
{
    if(!enemy->hitareas.created[0])return 0;
    if(impact)return registered_twin_air_take(enemy,TWIN_AIR_REACTED);
    const int cue=call->phase==PRESSURE_CORE_SOUND||call->phase==PRESSURE_LOCAL_SOUND;
    if(call->phase&&!cue)return 0;
    const gh_enemy_entry *entry=&enemy->entry;
    unsigned saved=0;
    if(!rank||gh_core_save_game_level_001fa010(entry->b.save,entry->b.boot_elf,
       entry->b.boot_elf_bytes,&saved)||rank!=saved||
       !registered_twin_air_take(enemy,cue?TWIN_AIR_CUE:TWIN_AIR_FRESH))return 0;
    const uint8_t *p=entry->object.view.bytes;
    const unsigned points=word(p+0x16e8);
    if(cue)return rank>=3&&!call->reacted&&call->effect==0x2e&&
        !word(p+0x16ec)&&points>200&&points<=205;
    if(word(p+0x2f4)==0x11101u||word(p+0x2f4)==0x73b00u)
        return !points&&word(p+0x16ec)&&word(p+0x16ec)<=300;
    return rank<3||(!word(p+0x16ec)&&points<=200);
}

static int r101_carrier_brace(const gh_enemy_actor *enemy,const uint8_t *p)
{
    return word(p+0x16d0)==0x04a00202u&&word(p+0x16d4)==0x08000400u&&
        word(p+0x2f4)==0x14b00&&enemy->entry.b.work&&enemy->entry.b.work->room==0x101&&
        enemy->entry.request.entry_number==7&&
        gh_enemy_entry_model_is_md2_grab_lender(&enemy->entry.initialize.model.model);
}

static int r101_carrier_brace_scenery(const gh_enemy_actor *enemy,const uint8_t *p,
    const gh_hitarea_object *body,const gh_title_player_view *player)
{
    const gh_om_object *object=registered_zero_power_scenery(enemy,body,player);
    return r101_carrier_brace(enemy,p)&&
        half(p+0x3ac)==0x800&&!p[0x17c3]&&owned_reaction_invocation(enemy)&&
        issued_motion_interval(&enemy->motion.motion,p,0xc5c,0xc60,10,0,4,0x800)&&
        object&&object->source.type==0x303&&
        (int16_t)half(p+0x54a)>0&&!body->state->heat[0x10];
}

#include "game_actor_motion_r702_lethal19.h"
#include "game_actor_motion_r702_take19_wall.h"
#include "game_actor_motion_r702_back_chase.h"
/* Shared live-motion witnesses for contact from a falling body and Take19. */
static int gh_r702_plain19_navigation(const gh_actor_motion *m, const uint8_t *incoming);
static int gh_r702_plain19_forward_grab(const gh_actor_motion *m, const uint8_t *incoming);
/*2705D8 queues4700 after the original completed DC/E4 turn, before
 *2338DC replaces it. Retain that issued sample through the actual debit. */
static int r702_armed_turn_before_sweep_pair(const gh_actor_motion *m)
{
  if (!m || !gh_r702_armed_binding(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->start_frame_bits || m->flags || m->blend_frames != 5 || !m->motion.frames ||
      (m->motion.flags & 1u) || m->step_stage || m->sequence_stage || m->sequence_pending ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0))
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  return p[0x436] && !half(p + 0x3ac) && number(p + 0x430) == (float)(m->motion.frames - 1) &&
         isfinite(m->sequence_time) && m->sequence_time == (float)(m->motion.frames - 1) &&
         !memcmp(p + 0x41c, &m->sequence_time, 4) &&
         (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xdc) ||
          gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xe4));
}
/*23547C far-grab windup is a native EM25 C1 before player capture.
 * Its same ordinary registered C1 may receive either Give19 or Give2E. */
static int r702_em25_far_grab_call(const gh_actor_motion *m)
{
  if (!m ||
      !(gh_r702_em25_binding(&m->b) ||
        /*R701 REL's stamp5 is the same native225 far1494 call in
         *EM1D. Keep its original EMS identity and authored key source.*/
        (gh_r701_take19_owner(&m->b) && m->b.model->enemy_entry->request.dependency_kind == 0x225 &&
         m->b.model->enemy_entry->request.entry_number == 5 &&
         word(m->b.model->root.bytes + 0x564) == 0x225 && half(m->b.model->root.bytes + 0x640) == 5)) ||
      !m->bound || !m->complete || !m->sequence_valid || m->start_frame_bits || m->flags ||
      m->blend_frames != 10 || m->b.model->root.bytes[0x53c] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0))
    return 0;
  const uint8_t *r = m->b.resource;
  return m->motion.offset == word(r + 0x1494) &&
         (m->sequence_offset == word(r + 0x1498) || m->sequence_offset == word(r + 0x149c));
}
#include "game_enemy_damage_r702_armed_body.inc"
#include "game_enemy_damage_r702_armed_body_retained.inc"
#include "game_enemy_damage_r700_wave_body.inc"
/*262750's falling body Give survives the sender's HP debit. Both typed
 * actors and the retained dead sender C1 must still belong to this room. */
static int gh_r702_em1e19_locomotion(const gh_actor_motion *, const uint8_t *);
/* The chooser may publish1500 before the existing EM24/25 sidestep
 * is replaced. MD2 chase variant1 keeps its own838 track. Authenticate
 * the real sampled C1, independently of the next selector and body debit. */
static int r702_body_sidestep_pair(const gh_actor_motion *m, const uint8_t *p, unsigned row)
{
  if (!m || !p || !row || !m->b.model || !m->b.model->enemy_entry || !m->b.resource || !m->bound ||
      !m->complete || !m->sequence_valid || !isfinite(m->sequence_time) || !m->motion.frames ||
      m->sequence_time < 0 || m->sequence_time >= m->motion.frames || m->start_frame_bits ||
      m->blend_frames != 10 || p[0x17c3] > 1 || m->flags != 2u * p[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) ||
      m->sequence_offset > m->b.resource_bytes || m->b.resource_bytes - m->sequence_offset < 0x1c)
    return 0;
  const unsigned count = half(m->b.resource + m->sequence_offset + 0x12);
  return !half(p + 0x3ac) && issued_motion_interval(m, p, row, row + 4, 10, m->flags, count, 0);
}
static int r702_em24_falling_body_take(const gh_enemy_actor *enemy, const gh_hitarea_object *body,
                                       const gh_title_player_view *source)
{
  if (!enemy || !source || body != &enemy->hitareas.units[0] || !enemy->hitareas.created[0] ||
      !body->bytes || body->size < 0x64 || body->fallback || body->group != 2 ||
      body->state != enemy->entry.b.init || half(body->bytes + 0x46) != 0x2e ||
      word(body->bytes + 0x4c) != 10 || word(body->bytes + 0x40) != UINT32_MAX ||
      half(body->bytes + 0x44) || word(body->bytes + 0x60) != 3)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = e->object.view.bytes;
  const int em24 = gh_r702_em24_binding(&m->b);
  const int em25 =
      gh_r702_em25_binding(&m->b) &&
      (e->request.entry_number == 1 || e->request.entry_number == 4 ||
       e->request.entry_number == 7 || e->request.entry_number == 10);
  const int md2 = gh_r702_md2_binding(&m->b);
  const int native506=gh_r506_native_resource(&m->b);
  const int plain6=(e->request.entry_number==6||e->request.entry_number==9) && gh_r702_plain_binding(&m->b);
  /* The actual last-hit actor owns Give5. A previous wave's falling
   * enemy may still be in the registry after the next wave appears. */
  /*EM24 also receives the real20-power falling source. Verify its
   *emitted Give5 exactly, then admit the same retained10/20 ledger as
   *the other registered receivers. The collateral Give itself stays10. */
  const int check_give = 1;
  if ((!em24 && !em25 && !md2 && !plain6 && !native506) || m->b.model != &e->initialize.model.model ||
      e->initialize.model.model.motion_owner != m ||
      (!owned_reaction_invocation(enemy) && !(plain6 && gh_r702_md0_evade_pair(m))) ||
      ((m->start_frame_bits || m->flags != 2u * p[0x17c3]) && !(plain6 && gh_r702_md0_evade_pair(m))) ||
      enemy->timers.held || enemy->timers.loose || enemy->timers.room_weapon_handle)
    return 0;
  /* 20A178 sees the live state. The death entry still has the same C1,
   * but the state word is already 2 by then. Verify both at admission. */
  const unsigned state = word(p + 0x2f4);
  const int retired = state == 2;
  const size_t mot = m->motion.offset, seq = m->sequence_offset;
  int matched = native506&&gh_r506_combat_pair(m,retired?NULL:p);
  matched = matched || (plain6&&(gh_r702_md0_queued_pair(m,retired?NULL:p)||
                         gh_r702_md0_evade_incoming(m,retired?NULL:p)));
  if (m->blend_frames == 10) {
    if (em24)
      matched = ((retired || state == 0x10700u) && gh_r702_pair(&m->b, mot, seq, 0x1570)) ||
                ((retired || state == 0x10000u || state == 0x20000u) && gh_r702_pair(&m->b, mot, seq, 0x1560)) ||
                ((retired || state == 0x14b00u) && gh_r702_pair(&m->b, mot, seq, 0x50c));
    if (em25)
      matched = ((retired || state == 0x16b00u || state == 0x16c00u) &&
                 (gh_r702_pair(&m->b, mot, seq, 0x13e8) || gh_r702_pair(&m->b, mot, seq, 0x13f0))) ||
                /*Original210FD8 wait3C88 can take the same falling Give2E.
                 *The paired sender0/6/9 and its real Give5/retained receipt
                 *remain mandatory below, including after the HP debit. */
                ((retired || (!half(p + 0x2f4) && p[0x2f6] <= 2 && !p[0x2f7])) &&
                 gh_r702_pair(&m->b, mot, seq, 0x3c88));
    /*Falling Give2E can interrupt the same registered home/forward/
     *chase C1 as Take19. Full emitted Give5/source/ledger checks follow. */
    if((em24||em25)&&gh_r702_em1e19_locomotion(m,retired?NULL:p))matched=1;
    /*2131E8 retains the actual home3C90 C1 after2705D8 and the
     *next211C08 chooser can publish0700 before rebinding chase3C98.
     *Authenticate the issued home sample, then the unchanged native
     *sender Give5 and lethal receipt below. */
    if (em25 && e->request.entry_number == 10 && (retired || state == 0x700u) &&
        gh_r702_pair(&m->b, mot, seq, 0x3c90) && gh_r702_em1e19_locomotion(m, NULL) &&
        (retired || !memcmp(p + 0x41c, &m->sequence_time, 4)))
      matched = 1;
    /*214D10's completed steering decision can queue melee before the
     *next frame binds its attack. This is still the actual side C1,
     *not permission to use a fresh/borrowed attack motion. */
    /*214D10 calls262AA8 before the next Move binds the queued action.
     * Native0800:0 variant0/1 can therefore still own the sampled side C1.
     * After the real28FB88 saturated debit, state2 retains that same C1;
     * the unchanged published Take, native sender Give5 and retained debit
     * below authenticate its death continuation too. */
    if ((em24 || em25) &&
        (retired || state == 0x1500u || (half(p + 0x2f4) == 0x0800u && !p[0x2f6] && p[0x2f7] <= 1)) &&
        (r702_body_sidestep_pair(m, p, em24 ? 0x1584 : 0x3ca8) ||
         r702_body_sidestep_pair(m, p, em24 ? 0x158c : 0x3cb0)))
      matched = 1;
    /* In waves two and four the preceding EM01 can fall into the
     * following EM25 during 213EA8 or before it replaces the idle C1. */
    if (em25 && (e->request.entry_number == 4 || e->request.entry_number == 10) &&
        (((retired || state == 0x10700u) && gh_r702_pair(&m->b, mot, seq, 0x3c98)) ||
         ((retired || state == 0x700u) && gh_r702_pair(&m->b, mot, seq, 0x3c88))))
      matched = 1;
    /* Both members of the original 21BC74 attack family retain their
     * selected normal or high sequence until the damage handoff. */
    if (em25 && (retired || state == 0x11500u) && gh_r702_em25_pair(m))
      matched = 1;
    if(em25&&(retired||state==0x01014b00u)&&r702_em25_far_grab_call(m))matched=1;
    /* R702 wave1 owner1 can receive owner0's real Give2E while its
     * original2131E8 home walk3C90 is still active. Same10-power body
     * receipt, paired sender0, registered C1 and lethal tail below apply. */
    if (em25 && e->request.entry_number == 1 && word(p + 0x564) == 0x24d &&
        (retired || state == 0x10500u) && gh_r702_pair(&m->b, mot, seq, 0x3c90))
      matched = 1;
    if (md2)
      /* Original chooser can clear the state to idle before this same
       * registered828 C1's collision work. Keep the existing paired
       * EM25 sender, actual Give5 and retained lethal receipt below. */
      matched =
          ((retired || (!half(p + 0x2f4) && p[0x2f6] <= 2 && !p[0x2f7])) &&
           gh_r702_pair(&m->b, mot, seq, 0x828)) ||
          /* The original selector publishes evade0900 before the next
                 * Move enters2147D0. Contact still belongs to the issued
                 *211C08 idle828/830 C1; keep the same exact sender/Give5,
                 *resource and lethal debit checks below. */
          ((retired || state == 0x900u ||
            (state == 0x600u && !m->step_stage && !m->sequence_stage && !m->sequence_pending &&
             gh_r702_pair(&m->b, mot, seq, 0x828) && isfinite(m->sequence_time) && m->sequence_time >= 0 &&
             m->sequence_time < m->motion.frames && !memcmp(p + 0x41c, &m->sequence_time, 4))) &&
           (gh_r702_pair(&m->b, mot, seq, 0x828) || gh_r702_pair(&m->b, mot, seq, 0x830))) ||
          /*2147D0's MD2 left/right evade shares the ordinary Take2E path.
                 *ISO EM1E84C/850 is2DC740/2DE1C0, not an EM25 motion. */
          ((retired || (half(p + 0x2f4) == 0x900 && p[0x2f6] == 1 && p[0x2f7] <= 1)) &&
           (gh_r702_pair(&m->b, mot, seq, 0x84c) || gh_r702_pair(&m->b, mot, seq, 0x854)));
    /* Original213820 binds MD2's real840/844 approach C1 before
     * the preceding EM25 fall reaches Give5. Reuse the complete native
     * sample certificate and retain this same C1 after saturated debit;
     * the registered sender/actual Give5/Take/HP ledger checks below
     * remain mandatory. No player-hit or damage substitution is involved. */
    if (md2 && e->b.work && e->b.work->room == 0x702 &&
        (retired || (half(p + 0x2f4) == 0x600 && p[0x2f6] == 1 && !p[0x2f7])) &&
        r702_body_sidestep_pair(m, p, 0x840))
      matched = 1;
    /* MD2 has published 45 while the sidestep C1 still owns its
     * hitareas. The new attack is only bound in phase one. */
    if (md2 && (retired || state==0x10700u) && gh_r702_pair(&m->b,mot,seq,0x838))
      matched=1;
    /*213EA8 calls2705D8 before replacing MD2's issued838/83C.
     *An idle Take2E therefore still belongs to that registered chase
     *C1; keep the same live Give5, retained sender and debit checks. */
    if (md2 && (retired || !state) && gh_r702_pair(&m->b, mot, seq, 0x838) && !m->step_stage &&
        !m->sequence_stage && !m->sequence_pending && m->motion.frames && isfinite(m->sequence_time) &&
        m->sequence_time >= 0 && m->sequence_time < m->motion.frames &&
        (retired || !memcmp(p + 0x41c, &m->sequence_time, 4)))
      matched = 1;
    /*213EA8 variant1 follows the same MD2 back-chase838/83C pair.
     *The authored variant survives until the real Take2E clears state. */
    if(md2&&gh_r702_back_chase_pair(m,retired?NULL:p))matched=1;
    if (md2 && (retired || state == 0x4500u) &&
        (gh_r702_pair(&m->b, mot, seq, 0x84c) || gh_r702_pair(&m->b, mot, seq, 0x854)))
      matched = 1;
    /* The chase selector publishes 0700 before it replaces the idle C1.
     * Require the registered MD0 98/9C pair both here and after the hit. */
    if (plain6 && (retired || state == 0x700u) && gh_r702_pair(&m->b, mot, seq, 0x98))
      matched = 1;
    if (plain6 && (retired || state == 0x16b00u) && gh_r702_pair(&m->b, mot, seq, 0x3d4))
      matched = 1;
    if (plain6 && (state == 0x10000u || state == 0x20000u) && gh_r702_pair(&m->b, mot, seq, 0x98))
      matched = 1;
    /* Registered plain actors can also take a body hit during navigation. */
    if (plain6 && (gh_r702_plain19_navigation(m, retired ? NULL : p) ||
                   gh_r702_plain19_forward_grab(m, retired ? NULL : p)))
      matched = 1;
    if (!plain6 && !md2 && !matched &&
        (retired || (half(p + 0x2f4) == 0x900 && p[0x2f6] == 1 && p[0x2f7] <= 1))) {
      const unsigned row = em24 ? 0x1584 : 0x3ca8;
      matched = gh_r702_pair(&m->b, mot, seq, row) || gh_r702_pair(&m->b, mot, seq, row + 8);
    }
  } else if (md2 && m->blend_frames == 5 &&
             (retired || (half(p + 0x2f4) == 0x800 && p[0x2f6] == 1 && p[0x2f7] <= 1))) {
    /* The live MD2 turn uses 85C/864 while the previous target falls. */
    matched = gh_r702_pair(&m->b, mot, seq, 0x85c) || gh_r702_pair(&m->b, mot, seq, 0x864);
  } else if (em24 && m->blend_frames == 5 &&
             (retired || (half(p + 0x2f4) == 0x800 && p[0x2f6] == 1 && p[0x2f7] <= 1))) {
    matched=gh_r702_pair(&m->b,mot,seq,0x1594)||gh_r702_pair(&m->b,mot,seq,0x159c);
  } else if (em25 && m->blend_frames == 5 &&
             (retired || (half(p + 0x2f4) == 0x800 && p[0x2f6] == 1 && p[0x2f7] <= 1))) {
    matched = gh_r702_pair(&m->b, mot, seq, 0x3cb8) || gh_r702_pair(&m->b, mot, seq, 0x3cc0);
  } else if (plain6 && m->blend_frames == 5 &&
             (retired || (half(p + 0x2f4) == 0x800 && p[0x2f6] == 1 && p[0x2f7] <= 1))) {
    /* The original MD0 turn has bound DC/E4 before Take20A178.
     * Use the same issued-call proof as its queued continuation, while
     * retaining the physical Give5/source/debit checks below. */
    const unsigned row = gh_r702_md0_issued_row(m);
    matched = (row == 0xdc || row == 0xe4) && (retired || gh_r702_md0_sampled(m));
  }
  /*262AA8/2705D8 publish a new action before Move replaces the
   *MD2 navigation C1. The physical falling Give2E can be consumed in
   *that interval; after saturated28FB88 the same receipt owns state2.
   *Keep all sender/Give5/Take/source-generation checks below unchanged. */
  const int md2_queued = md2 && !p[0x2f6] && !p[0x2f7] &&
                         (state == 0x1500u || state == 0x1700u || state == 0x4b00u || state == 0x4500u);
  if (md2 && (retired || md2_queued) && !m->step_stage && !m->sequence_stage && !m->sequence_pending &&
      !half(p + 0x3ac) && m->motion.frames && isfinite(m->sequence_time) && m->sequence_time >= 0 &&
      m->sequence_time < m->motion.frames && isfinite(m->sequence_window) && m->sequence_window >= 0 &&
      !memcmp(p + 0x41c, &m->sequence_time, 4) && gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0)) {
    static const unsigned rows[] = {0x828, 0x830, 0x838, 0x840, 0x84c, 0x854, 0x85c, 0x864};
    for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
      if (m->blend_frames == (i < 6 ? 10u : 5u) && gh_r702_pair(&m->b, mot, seq, rows[i]))
        matched = 1;
  }
  if (!matched || !((!retired && half(p + 0x54a) > 0 && half(p + 0x54a) <= 10) ||
                    (word(p + 0x2f4) == 2 && !half(p + 0x54a) && word(p + 0x17ac) > 0 &&
                     word(p + 0x17ac) <= 10 && word(p + 0x17b4) == 10)))
    return 0;
  gh_title_player_view *owner = NULL;
  const gh_title_player_view *retained = NULL;
  if (gh_hitarea_object_actor(body, &owner) || owner != &e->object.view ||
      gh_hitarea_object_last_hit_actor(body, &retained) || retained != source)
    return 0;
  const gh_enemy_entry *sender = registered_body_sender(e, source);
  if (!sender || sender == e || sender->resource.bytes != e->resource.bytes)
    return 0;
  const gh_actor_model *model = &sender->initialize.model.model;
  const gh_actor_motion *a = model->motion_owner;
  if (!a || a->b.model != model ||
      !(gh_r702_plain_binding(&a->b) || gh_r702_armed_binding(&a->b) || gh_r702_em25_binding(&a->b) ||
        gh_r702_em24_binding(&a->b) || gh_r702_md2_binding(&a->b) || gh_r506_native_resource(&a->b)))
    return 0;
  const int verify_live_give = check_give || gh_r702_em24_binding(&a->b) || gh_r702_md2_binding(&a->b);
  if (verify_live_give) {
    const gh_enemy_actor *from = (const gh_enemy_actor *)sender;
    if (
        from->stage != 13 || &from->motion.motion != a ||
        !gh_enemy_late_boss_19_retained(from, from->late19.source) || !from->hitareas.created[5])
      return 0;
    const gh_hitarea_object *give = &from->hitareas.units[5];
    gh_title_player_view *giver = NULL;
    if (!give->bytes || give->size < 0x50 || give->fallback || give->group != 1 ||
        give->state != body->state || gh_hitarea_object_actor(give, &giver) || giver != source ||
        word(give->bytes + 0x44) != 0x002e0000u || word(give->bytes + 0x4c) != 10 ||
        word(give->bytes + 0x40) != UINT32_MAX)
      return 0;
  }
  return gh_r702_19_bound_recoil(a) && source->bytes && source->size >= 0x1978 &&
         half(source->bytes + 0x2f4) == 0x301 && source->bytes[0x2f6] == 1 && !source->bytes[0x2f7] &&
         !half(source->bytes + 0x54a) && word(source->bytes + 0x17ac) > 0 &&
         word(source->bytes + 0x17ac) <= (verify_live_give ? 20u : 10u) &&
         (word(source->bytes + 0x17b4) == 10 ||
          (verify_live_give && word(source->bytes + 0x17b4) == 20)) &&
         gh_actor_motion_matches_enemy_call(sender, a, 2, 1, 0);
}

int gh_enemy_r702_em24_body_death_entry(const gh_enemy_actor *enemy)
{
  const gh_title_player_view *source = NULL;
  return enemy && !gh_hitarea_object_last_hit_actor(&enemy->hitareas.units[0], &source) &&
         r702_em24_falling_body_take(enemy, &enemy->hitareas.units[0], source);
}

static int r701_em25_sidestep(const gh_actor_motion *m);
/*The original2501C4 falling body publishes Give2E/10 after lethal
 *Take19. R701 MD1 receivers share the same20A340 debit/reaction chain;
 *prove both published actors, the actual Give and retained source debit. */
static int r701_em25_body_take(const gh_enemy_actor *enemy, const gh_hitarea_object *body,
                               const gh_title_player_view *source)
{
  if (!enemy || !body || !source || body != &enemy->hitareas.units[0] || !enemy->hitareas.created[0] ||
      !body->bytes || body->size < 0x64 || body->fallback || body->group != 2 ||
      body->state != enemy->entry.b.init || half(body->bytes + 0x46) != 0x2e ||
      word(body->bytes + 0x4c) != 10 || word(body->bytes + 0x40) != UINT32_MAX ||
      half(body->bytes + 0x44) || word(body->bytes + 0x60) != 3)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = e->object.view.bytes;
  if (e->request.dependency_kind != 0x225 || !gh_stage7_native19_receiver(enemy) || m->blend_frames != 10)
    return 0;
  const int side = r701_em25_sidestep(m);
  if (!side && !gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x13e8) &&
      !gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x13f0))
    return 0;
  const int incoming =
      side ? (half(p + 0x2f4) == 0x900 && p[0x2f6] == 1 && p[0x2f7] <= 1) : word(p + 0x2f4) == 0x16b00u;
  if (!incoming && !(word(p + 0x17b4) == 10 && word(p + 0x17ac) > 0 &&
                     half(p + 0x54a) == (word(p + 0x17ac) > 10 ? word(p + 0x17ac) - 10 : 0)))
    return 0;
  gh_title_player_view *owner = NULL;
  const gh_title_player_view *published = NULL;
  if (gh_hitarea_object_actor(body, &owner) || owner != &e->object.view ||
      gh_hitarea_object_last_hit_actor(body, &published) || published != source)
    return 0;
  const gh_enemy_entry *sender = registered_body_sender(e, source);
  if (!sender || sender == e || sender->resource.bytes != e->resource.bytes ||
      sender->resource.file_extent != e->resource.file_extent || sender->request.dependency_kind != 0x225)
    return 0;
  const gh_enemy_actor *from = (const gh_enemy_actor *)sender;
  const gh_actor_motion *a = &from->motion.motion;
  if (from->stage != 13 || !gh_r701_take19_owner(&a->b) || a->b.model != &sender->initialize.model.model ||
      a->b.model->motion_owner != a || !gh_r702_19_bound_recoil(a) ||
      !gh_actor_motion_matches_enemy_call(sender, a, 2, 1, 0) ||
      !gh_enemy_late_boss_19_retained(from, from->late19.source) || !from->hitareas.created[5] ||
      half(source->bytes + 0x2f4) != 0x301 || source->bytes[0x2f6] != 1 || source->bytes[0x2f7] ||
      half(source->bytes + 0x54a) || word(source->bytes + 0x17b4) != 10)
    return 0;
  const gh_hitarea_object *give = &from->hitareas.units[5];
  gh_title_player_view *giver = NULL;
  return give->bytes && give->size >= 0x50 && !give->fallback && give->group == 1 &&
         give->state == body->state && !gh_hitarea_object_actor(give, &giver) && giver == source &&
         word(give->bytes + 0x44) == 0x002e0000u && word(give->bytes + 0x4c) == 10 &&
         word(give->bytes + 0x40) == UINT32_MAX;
}
/* Original2501C4 Give2E/10 remains owned by the lethal22C fall.
 * The MD0 receiver can still retain its actual appearance36F8 C1. */
static int r803_em44_body_take(const gh_enemy_actor *enemy, const gh_hitarea_object *body,
                               const gh_title_player_view *source)
{
  if (!enemy || enemy->stage != 13 || !source || body != &enemy->hitareas.units[0] ||
      !enemy->hitareas.created[0] || !body->bytes || body->size < 0x64 || body->fallback ||
      body->group != 2 || body->state != enemy->entry.b.init || word(body->bytes + 0x40) != UINT32_MAX ||
      word(body->bytes + 0x44) != 0x002e0000u || word(body->bytes + 0x4c) != 10 ||
      word(body->bytes + 0x60) != 3)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = e->object.view.bytes;
  if (!gh_r803_native_take19_binding(&m->b) || word(p + 0x564) != 0x244 ||
      m->b.model != &e->initialize.model.model || m->b.model->motion_owner != m || p[0x17c3] || m->flags ||
      word(p + 0x6ec) || word(p + 0x6f0) || word(p + 0x708) || enemy->timers.held || enemy->timers.loose ||
      enemy->timers.room_weapon_handle)
    return 0;
  const int entry = m->blend_frames == 3 &&
                    gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x36f8) &&
                    gh_actor_motion_matches_enemy_call(e, m, 0, 0, 0);
  if (!entry && (!gh_r803_em2c_take19_pair(m, NULL) || !owned_reaction_invocation(enemy)))
    return 0;
  if (half(p + 0x2f4) != 0x9500 && half(p + 0x2f4) != 0x1101 &&
      !(word(p + 0x17b4) == 10 && word(p + 0x17ac) == half(p + 0x54a) + 10u))
    return 0;
  gh_title_player_view *owner = NULL;
  const gh_title_player_view *last = NULL;
  if (gh_hitarea_object_actor(body, &owner) || owner != &e->object.view ||
      gh_hitarea_object_last_hit_actor(body, &last) || last != source)
    return 0;
  const gh_enemy_entry *sender = registered_body_sender(e, source);
  if (!sender || sender == e || sender->resource.bytes != e->resource.bytes ||
      sender->resource.file_extent != e->resource.file_extent)
    return 0;
  const gh_enemy_actor *from = (const gh_enemy_actor *)sender;
  const gh_actor_motion *a = &from->motion.motion;
  if (!gh_r803_em2c_take19_binding(&a->b) || !gh_r702_19_bound_recoil(a) ||
      !gh_enemy_late_boss_19_retained(from, from->late19.source) || !from->hitareas.created[5] ||
      word(source->bytes + 0x2f4) != 0x10301u || !gh_actor_motion_matches_enemy_call(sender, a, 2, 1, 0))
    return 0;
  const gh_hitarea_object *give = &from->hitareas.units[5];
  gh_title_player_view *giver = NULL;
  return give->bytes && give->size >= 0x50 && !give->fallback && give->group == 1 &&
         give->state == body->state && !gh_hitarea_object_actor(give, &giver) && giver == source &&
         word(give->bytes + 0x44) == 0x002e0000u && word(give->bytes + 0x40) == UINT32_MAX &&
         word(give->bytes + 0x4c) == 10;
}
#include "game_enemy_damage_r702_dead_fall_body.inc"

/* R803: the shield's real airborne Give2E sphere strikes its EM2C
 * teammate. Resolve both registered actors and the published body ledger. */
/* R501's four original EMS[1] actors share actual Give5 collision
 * publication. A wall transition may advance the sender before the
 * previous falling Take is consumed; certify both native C1 forms. */
static int r600_em01_take19_navigation(const gh_actor_motion *, const uint8_t *);
static int r600_md4_take19_navigation(const gh_actor_motion *, const uint8_t *);
/*13C8 body contacts retain the real native C1 independently of the
 *player counter/dodge selectors, including the MD4 authored zero. */
static int r600_native_body_receiver_call(const gh_enemy_actor *a)
{
  const gh_actor_motion *m = a ? &a->motion.motion : NULL;
  if (!m || a->stage != 13 || !gh_r600_reinforcement_resource(&m->b) || !owned_reaction_invocation(a) ||
      !m->bound || !m->complete || !m->sequence_valid || m->start_frame_bits ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3])
    return 0;
  if (r600_em01_take19_navigation(m, NULL) || r600_md4_take19_navigation(m, NULL))
    return 1;
  const int md0 = gh_r600_md0_dependency(word(m->b.model->root.bytes + 0x564));
  if (m->blend_frames == 3) {
    const unsigned base = md0 ? 0x104u : 0x110cu;
    return (md0 && (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xf4) ||
                    gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xfc))) ||
           gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, base) ||
           gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, base + 8);
  }
  if (m->blend_frames != 10)
    return 0;
  static const unsigned plain[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac, 0x21c, 0x22c, 0x1fc, 0x50c};
  static const unsigned tall[] = {0x1134, 0x114c, 0x1158, 0x1164};
  const unsigned *rows = md0 ? plain : tall;
  const unsigned count = md0 ? sizeof(plain) / sizeof(*plain) : sizeof(tall) / sizeof(*tall);
  for (unsigned i = 0; i < count; i++)
    if (m->motion.offset == word(m->b.resource + rows[i]) &&
        (m->sequence_offset == word(m->b.resource + rows[i] + 4) ||
         m->sequence_offset == word(m->b.resource + rows[i] + 8)))
      return 1;
  return 0;
}
static int r600_native_falling_body_take(const gh_enemy_actor *enemy, const gh_hitarea_object *body,
                                         const gh_title_player_view *source)
{
  if (!enemy || !source || !source->bytes || source->size < 0x1978 || !body ||
      body != &enemy->hitareas.units[0] || !enemy->hitareas.created[0] || !body->bytes ||
      body->size < 0x64 || body->fallback || body->group != 2 || body->state != enemy->entry.b.init ||
      word(body->bytes + 0x40) != UINT32_MAX || word(body->bytes + 0x44) != 0x002e0000u ||
      word(body->bytes + 0x4c) != 10 || word(body->bytes + 0x60) != 3)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_motion *receiver = &enemy->motion.motion;
  if (!gh_r600_reinforcement_resource(&receiver->b) || receiver->b.model != &e->initialize.model.model ||
      !owned_reaction_invocation(enemy) || !r600_native_body_receiver_call(enemy))
    return 0;
  gh_title_player_view *owner = NULL;
  const gh_title_player_view *published = NULL;
  if (gh_hitarea_object_actor(body, &owner) || owner != &e->object.view ||
      gh_hitarea_object_last_hit_actor(body, &published) || published != source)
    return 0;
  const gh_enemy_entry *sender = registered_body_sender(e, source);
  if (!sender || sender == e || sender->resource.bytes != e->resource.bytes ||
      sender->resource.file_extent != e->resource.file_extent)
    return 0;
  const gh_enemy_actor *from = (const gh_enemy_actor *)sender;
  const gh_actor_motion *m = &from->motion.motion;
  const uint32_t state = word(source->bytes + 0x2f4);
  const int falling = (state & 65535u) == 0x301u && gh_r702_19_bound_recoil(m);
  const int wall = (state & 65535u) == 0x401u && gh_r702_19_bound_wall(m);
  if (!gh_r600_reinforcement_resource(&m->b) || m->b.model != &sender->initialize.model.model ||
      half(source->bytes + 0x54a) || (!falling && !wall) || !m->bound || !m->complete ||
      !m->sequence_valid || !gh_actor_motion_matches_enemy_call(sender, m, 2, 1, 0) ||
      !from->hitareas.created[5])
    return 0;
  const gh_hitarea_object *give = &from->hitareas.units[5];
  gh_title_player_view *giver = NULL;
  return give->bytes && give->size >= 0x50 && !give->fallback && give->group == 1 &&
         give->state == body->state && !gh_hitarea_object_actor(give, &giver) && giver == source &&
         word(give->bytes + 0x40) == UINT32_MAX && word(give->bytes + 0x44) == 0x002e0000u &&
         (word(give->bytes + 0x4c) == 10 || (wall && word(give->bytes + 0x4c) == 1));
}
static int r501_native_falling_body_take(const gh_enemy_actor *enemy, const gh_hitarea_object *body,
                                         const gh_title_player_view *source)
{
  if (!enemy || !source || !source->bytes || source->size < 0x1978 || !body ||
      body != &enemy->hitareas.units[0] || !enemy->hitareas.created[0] || !body->bytes ||
      body->size < 0x64 || body->fallback || body->group != 2 || body->state != enemy->entry.b.init ||
      word(body->bytes + 0x40) != UINT32_MAX || word(body->bytes + 0x44) != 0x002e0000u ||
      word(body->bytes + 0x4c) != 10 || word(body->bytes + 0x60) != 3)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_motion *receiver = &enemy->motion.motion;
  if (!gh_r501_em17_resource(&receiver->b) || receiver->b.model != &e->initialize.model.model ||
      !owned_reaction_invocation(enemy) || !gh_r501_combat_pair(receiver, NULL))
    return 0;
  gh_title_player_view *owner = NULL;
  const gh_title_player_view *published = NULL;
  if (gh_hitarea_object_actor(body, &owner) || owner != &e->object.view ||
      gh_hitarea_object_last_hit_actor(body, &published) || published != source)
    return 0;
  const gh_enemy_entry *sender = registered_body_sender(e, source);
  if (!sender || sender == e || sender->resource.bytes != e->resource.bytes ||
      sender->resource.file_extent != e->resource.file_extent)
    return 0;
  const gh_enemy_actor *from = (const gh_enemy_actor *)sender;
  const gh_actor_motion *m = &from->motion.motion;
  const uint32_t state = word(source->bytes + 0x2f4);
  const int falling = state == 0x10301u && gh_r702_19_bound_recoil(m);
  const int wall = state == 0x30401u && gh_r702_19_bound_wall(m);
  if (!gh_r501_em17_resource(&m->b) || m->b.model != &sender->initialize.model.model ||
      half(source->bytes + 0x54a) || (!falling && !wall) || !m->bound || !m->complete ||
      !m->sequence_valid || !gh_actor_motion_matches_enemy_call(sender, m, 2, 1, 0) ||
      !from->hitareas.created[5])
    return 0;
  const gh_hitarea_object *give = &from->hitareas.units[5];
  gh_title_player_view *giver = NULL;
  return give->bytes && give->size >= 0x50 && !give->fallback && give->group == 1 &&
         give->state == body->state && !gh_hitarea_object_actor(give, &giver) && giver == source &&
         word(give->bytes + 0x40) == UINT32_MAX && word(give->bytes + 0x44) == 0x002e0000u &&
         (word(give->bytes + 0x4c) == 10 || (wall && word(give->bytes + 0x4c) == 1));
}
static int r803_shield_collateral_take(const gh_enemy_actor *enemy, const gh_hitarea_object *body,
                                       const gh_title_player_view *source)
{
  if(r501_native_falling_body_take(enemy,body,source))return 1;
  if (!enemy || !body || !source || !source->bytes || source->size < 0x17b8 ||
      body != &enemy->hitareas.units[0] || !enemy->hitareas.created[0] || !body->bytes ||
      body->size < 0x64 || body->fallback || body->group != 2 || body->state != enemy->entry.b.init ||
      half(body->bytes + 0x46) != 0x2e || word(body->bytes + 0x4c) != 10 ||
      word(body->bytes + 0x40) != UINT32_MAX || half(body->bytes + 0x44) || word(body->bytes + 0x60) != 3)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const uint8_t *p = e->object.view.bytes;
  if (!e->b.work || e->b.work->room != 0x803 || !p || e->object.view.size < 0x17b8 ||
      (!gh_r803_native_take19_binding(&enemy->motion.motion.b) &&
       !gh_r803_em1c_take19_binding(&enemy->motion.motion.b)) ||
      enemy->motion.motion.b.model != &e->initialize.model.model || !owned_reaction_invocation(enemy) ||
      !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model))
    return 0;
  gh_title_player_view *owner = NULL;
  const gh_title_player_view *published = NULL;
  if (gh_hitarea_object_actor(body, &owner) || owner != &e->object.view ||
      gh_hitarea_object_last_hit_actor(body, &published) || published != source)
    return 0;
  const gh_enemy_entry *sender = registered_body_sender(e, source);
  if (!sender || sender == e || sender->request.object_kind != 0x244 ||
      sender->resource.bytes != e->resource.bytes ||
      sender->resource.file_extent != e->resource.file_extent ||
      !gh_enemy_entry_model_has_registered_resource(&sender->initialize.model.model) ||
      half(source->bytes + 0x2f4) != 0x301 ||
      source->bytes[0x2f6] != 1 || source->bytes[0x2f7] || half(source->bytes + 0x54a) ||
      (word(source->bytes + 0x17b4) != 10 && word(source->bytes + 0x17b4) != 20))
    return 0;
  const gh_enemy_actor *from = (const gh_enemy_actor *)sender;
  const gh_actor_motion *m = &from->motion.motion;
  if ((!gh_r803_native_take19_binding(&m->b) && !gh_r803_em1c_take19_binding(&m->b)) ||
      !gh_r702_19_bound_recoil(m) ||
      (!gh_enemy_late_boss_19_retained(from, from->late19.source) && !gh_enemy_r702_body_retained(from)) ||
      !from->hitareas.created[5] || !gh_actor_motion_matches_enemy_call(sender, m, 2, 1, 0) || !m->bound ||
      !m->complete || !m->sequence_valid)
    return 0;
  const gh_hitarea_object *give = &from->hitareas.units[5];
  gh_title_player_view *giver = NULL;
  return give->bytes && give->size >= 0x50 && !give->fallback && give->group == 1 &&
         give->state == body->state && !gh_hitarea_object_actor(give, &giver) && giver == source &&
         word(give->bytes + 0x40) == UINT32_MAX && word(give->bytes + 0x44) == 0x002e0000u &&
         word(give->bytes + 0x4c) == 10;
}
/* The same authenticated R803 airborne Give2E has already passed
 *20A178 and28FB88 before271810. Its power is10; HP loss is saturated,
 *so previous HP1..10 selects the original death action2 with HP0. */
static int r803_shield_collateral_post(const gh_enemy_actor *enemy, const gh_hitarea_object *body,
                                       const gh_title_player_view *source)
{
  /* Same real saturated Give2E debit on13C8's MD0/MD4 receivers.
   * Keep the common before/after HP and native reaction checks below. */
  if (!r803_shield_collateral_take(enemy, body, source) &&
      !r600_native_falling_body_take(enemy, body, source))
    return 0;
  const uint8_t *p = enemy->entry.object.view.bytes;
  const unsigned before = word(p + 0x17ac), after = half(p + 0x54a);
  if (!before || before > half(p + 0x548) || word(p + 0x17b4) != 10 ||
      after != (before > 10 ? before - 10 : 0))
    return 0;
  return word(p + 0x2f4) == (after ? 0x1101u : 2u);
}
static int r802_falling_body_take(const gh_enemy_actor *enemy, const gh_hitarea_object *body,
                                  const gh_title_player_view *source)
{
  if (!enemy || !body || !source || !source->bytes || source->size < 0x17b8 ||
      body != &enemy->hitareas.units[0] || !enemy->hitareas.created[0] || !body->bytes ||
      body->size < 0x64 || body->fallback || body->group != 2 || body->state != enemy->entry.b.init ||
      half(body->bytes + 0x46) != 0x2e || word(body->bytes + 0x4c) != 10 ||
      word(body->bytes + 0x40) != UINT32_MAX || half(body->bytes + 0x44) || word(body->bytes + 0x60) != 3)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const uint8_t *p = e->object.view.bytes;
  const gh_actor_motion *receiver_motion = &enemy->motion.motion;
  const unsigned state = p ? half(p + 0x2f4) : 0;
  /*The original chooser can zero the action while retaining the issued
   *idle/home/chase C1. Both phase0 B8 and phase1 98 are observed sources
   *of the same ordinary Give2E receipt; keep exact resource pairs. */
  const unsigned dep = p ? word(p + 0x564) : 0;
  const unsigned idle = dep == 0x23a ? 0x98 : 0x35cc;
  const unsigned wait = dep == 0x23a ? 0xb0 : 0x35d4;
  const unsigned chase = dep == 0x23a ? 0xb8 : 0x35dc;
  const unsigned walk = dep == 0x23a ? 0xc0 : 0x35e4;
  const int idle_pair = p && dep == 0x23a && gh_r802_take19_binding(&receiver_motion->b) &&
                        receiver_motion->blend_frames == 10 &&
                        (gh_r702_pair(&receiver_motion->b, receiver_motion->motion.offset,
                                      receiver_motion->sequence_offset, idle) ||
                         gh_r702_pair(&receiver_motion->b, receiver_motion->motion.offset,
                                      receiver_motion->sequence_offset, wait) ||
                         gh_r702_pair(&receiver_motion->b, receiver_motion->motion.offset,
                                      receiver_motion->sequence_offset, chase) ||
                         gh_r702_pair(&receiver_motion->b, receiver_motion->motion.offset,
                                      receiver_motion->sequence_offset, walk));
  /*20A3D8 returns for HP0 before consulting a new reaction table.
   * Keep the corpse's issued C1 and lethal receipt; do not debit again. */
  int retained_corpse = 0;
  if (p && word(p + 0x2f4) == 0x10102u && !half(p + 0x54a) && receiver_motion->bound &&
      receiver_motion->complete && receiver_motion->sequence_valid && receiver_motion->blend_frames == 5 &&
      !receiver_motion->start_frame_bits &&
      gh_actor_motion_matches_enemy_call(e, receiver_motion, 2, 1, 0) &&
      (gh_enemy_r702_body_retained(enemy) || gh_enemy_late_boss_19_retained(enemy, enemy->late19.source))) {
    static const unsigned rows[] = {0x370, 0x378, 0x380, 0x388};
    for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
      if (gh_r702_pair(&receiver_motion->b, receiver_motion->motion.offset,
                       receiver_motion->sequence_offset, rows[i]))
        retained_corpse = 1;
  }
  if (!p || !gh_r802_take19_binding(&receiver_motion->b) ||
      receiver_motion->b.model != &e->initialize.model.model || !owned_reaction_invocation(enemy) ||
      receiver_motion->flags != 2u * p[0x17c3] || p[0x17c3] > 1 || enemy->timers.held ||
      enemy->timers.loose || enemy->timers.room_weapon_handle || word(p + 0x6ec) || word(p + 0x6f0) ||
      !(retained_corpse || (state == 0 && p[0x2f6] <= 1 && !p[0x2f7] && idle_pair) ||
        /* The chase state is written before it replaces the idle C1. */
        (word(p+0x2f4)==0x700u && idle_pair &&
         gh_r702_pair(&receiver_motion->b,receiver_motion->motion.offset,receiver_motion->sequence_offset,idle)) ||
        (state == 2 && !p[0x2f6] && !p[0x2f7] && gh_enemy_r702_body_retained(enemy) &&
         (gh_r802_take19_pair(receiver_motion, NULL) || idle_pair)) ||
        /* Native next-state publication retains idle/forward C1 until
         *0800/1500 issues its own motion. Same domain as player Take19. */
        ((state==0x800||state==0x1500)&&!p[0x2f6]&&gh_r802_take19_pair(receiver_motion,p)) ||
        (state == 0x900 && p[0x2f6] == 1 && p[0x2f7] <= 2 && gh_r802_take19_pair(receiver_motion, p)) ||
        (word(p + 0x17b4) == 10 && word(p + 0x17ac) == half(p + 0x54a) + 10u &&
         ((state == 0x900 && gh_r802_take19_pair(receiver_motion, p)) ||
          (state == 0x1101 && (idle_pair || gh_r802_take19_pair(receiver_motion,NULL) ||
                              gh_r702_19_bound_recoil(receiver_motion)))))))
    return 0;
  gh_title_player_view *owner = NULL;
  const gh_title_player_view *published = NULL;
  if (gh_hitarea_object_actor(body, &owner) || owner != &e->object.view ||
      gh_hitarea_object_last_hit_actor(body, &published) || published != source)
    return 0;
  const gh_enemy_entry *sender = registered_body_sender(e, source);
  if (!sender || sender == e || sender->request.object_kind != 0x23a ||
      sender->resource.bytes != e->resource.bytes ||
      sender->resource.file_extent != e->resource.file_extent ||
      !gh_enemy_entry_model_has_registered_resource(&sender->initialize.model.model) ||
      !((half(source->bytes+0x2f4)==0x301&&source->bytes[0x2f6]==1&&!source->bytes[0x2f7]) ||
        (half(source->bytes+0x2f4)==0x401&&source->bytes[0x2f6]>=3&&source->bytes[0x2f6]<=5&&source->bytes[0x2f7]<=1)) ||
      half(source->bytes + 0x54a) ||
      (word(source->bytes + 0x17b4) != 10 && word(source->bytes + 0x17b4) != 20))
    return 0;
  const gh_enemy_actor *from = (const gh_enemy_actor *)sender;
  const gh_actor_motion *m = &from->motion.motion;
  const int source_motion =
      half(source->bytes + 0x2f4) == 0x401 ? gh_r702_19_bound_wall(m) : gh_r702_19_bound_recoil(m);
  if (!gh_r802_take19_binding(&m->b) || !source_motion ||
      (!gh_enemy_late_boss_19_retained(from, from->late19.source) && !gh_enemy_r702_body_retained(from)) ||
      !from->hitareas.created[5] || !gh_actor_motion_matches_enemy_call(sender, m, 2, 1, 0) || !m->bound ||
      !m->complete || !m->sequence_valid)
    return 0;
  const gh_hitarea_object *give = &from->hitareas.units[5];
  gh_title_player_view *giver = NULL;
  return give->bytes && give->size >= 0x50 && !give->fallback && give->group == 1 &&
         give->state == body->state && !gh_hitarea_object_actor(give, &giver) && giver == source &&
         word(give->bytes + 0x40) == UINT32_MAX && word(give->bytes + 0x44) == 0x002e0000u &&
         word(give->bytes + 0x4c) == 10;
}
static gh_actor_motion_status environment_hit(gh_enemy202_hit_call *call,
    const gh_enemy_entry *entry, const gh_hitarea_object *body, gh_enemy_actor *enemy,
    const gh_title_player_view *source, const gh_title_player_view *player,
    unsigned rank, uint32_t *frontier)
{
    const gh_title_player_view *actor = &entry->object.view;
    uint8_t *p = actor->bytes;
    if (!source || !source->bytes || source->size < 0x300)
        return stop(frontier, 0x20a178);
    const unsigned source_kind = half(source->bytes + 0x2fe);
    const uint32_t power = word(body->bytes + 0x4c);
    const uint16_t effect = half(body->bytes + 0x46);
    const int charge_body=effect==0x2f&&registered_em0a_body_take(enemy,effect);
    const int arena_charge=charge_body&&source_kind==0x204;
    /* 430FC8 -> 20B630 rolls once at rank one before the grounded
     * branch decides whether to recover. Give2F at 431258 rejoins 20B8C0. */
    const int charge_ground=arena_charge&&word(p+0x2f4)==0x00010d01u&&
        half(p+0x3ac)==8&&word(source->bytes+0x2f4)==0x00031a00u;
    /* 20A3C4..3EC reaches the same behavior1000 return for authenticated
     * Give2F before the ordinary rank/SEQ/reaction table is consulted. */
    const int protected_charge=charge_body&&(word(p+0x16d0)&0x1000u);
    /* The standing MD2 has no hit/dodge/counter selector. 20A7B8
     * still accumulates pressure from rank three before 20BCE8. */
    const int walking_charge=arena_charge&&rank>=2&&rank<=3&&
        word(p+0x2f4)==0x10600u&&word(source->bytes+0x2f4)==0x31a00u&&
        !p[0x17b9]&&!p[0x17ba]&&!p[0x17bc]&&p[0x17bd]==1&&
        word(p+0x16d0)==0x04200402u&&word(p+0x16d4)==0x08000000u&&
        !half(p+0x3ac)&&word(p+0x16e8)<=180;
    /* The registered 224090 body publishes Give2F independently of its limb.
     * The surviving unamplified ordinary path reaches 431838 independently
     * of the previous motion (20B394..20BB40). Keep special reaction arms out. */
    if(effect==0x2f&&(!charge_body||(!call->phase&&!protected_charge&&
       ((rank!=1&&!walking_charge)||entry->b.init->heat[0x10]||word(entry->b.init->enemies+0x514)||
        !player||!player->bytes||player->size<0x600||word(player->bytes+0x5fc)||
        (int16_t)half(p+0x54a)<=(int32_t)power||
        (half(p+0x3ac)&(charge_ground?0x124u:0x12cu))||(word(p+0x16d0)&0x806020u)||(word(p+0x16d4)&0x80040u)||
        (p[0x2f4]==1&&p[0x2f5]==0x16&&p[0x2f6]<4)||
        number(p+0x1740)>0||number(p+0x1734)>0||(arena_charge?p[0x17bd]>2:p[0x17bd]!=1)))))
        return guarded_damage_stop(frontier,0x20a178,"registered_charge.reaction",__func__,
            __LINE__,call,entry,body,source,player,rank);
    /* A 302 A-box can remain published through a 630 retake.
     * Validate its source without switching the receiver to MD2's B54. */
    const int issued_om307 = effect == 0x53 && registered_em0a_om307_contact(enemy, body, source);
    const int registered_om307 =
        issued_om307 && !(r100_stamp19(enemy, p) && word(p + 0x16d0) == 0x04210002u);
    const int om307 = effect == 0x53 && (issued_om307 || r100_om307_contact(enemy, body, source));
    /* R100's original stamp19 MD1 and stamp20 MD0 both retain the
     * default counter selector. Their registered A-box source is identical;
     *20CAC8 draws once for17BC==1 before Give53 selects20C9A8/A01. */
    const int om_default_counter = registered_om307 &&
                                   ((r100_stamp20(enemy, p) && entry->request.dependency_kind == 0x200) ||
                                    (r100_stamp19(enemy, p) && entry->request.dependency_kind == 0x203)) &&
                                   gh_enemy_entry_model_is_default_counter(&entry->initialize.model.model);
    const int om_fall_retake=om307&&rank==1&&registered_om307_fall_retake(enemy,call,registered_om307);
    /* SAME registered zero-power scenery source proof used by the existing
     * impact service; the current counter branch is certified separately. */
    const int scenery_counter_source=enemy&&effect==0x2e&&
        gh_enemy_entry_model_is_default_counter(&entry->initialize.model.model)&&
        registered_zero_power_scenery(enemy,body,player);
    const int carrier_scenery=enemy&&rank==3&&source_kind==0x303&&
        r101_carrier_brace_scenery(enemy,p,body,player);
    const uint32_t om_behavior=word(p+0x16d0);
    const int om_counter=om_behavior==0x04202402u&&
        (call->phase||(word(p+0x2f4)==0x01016900u&&(int16_t)half(p+0x54a)>10));
    /* Actual2512 and2515: Give53 reaches the same death table even when
     * current HP is already0. A3D8's HP early-out belongs only to Give2E. */
    const int om_a01_dead_take=om_behavior==0x04210002u&&
        (call->phase||(word(p+0x2f4)==0x00030a01u&&
          (int16_t)half(p+0x54a)>=0&&(uint32_t)half(p+0x54a)<=power));
    /* 431768 ->20BC88 routes the registered MD2's fatal ordinary hit to
     * A01 before any counter RNG. During the first knockdown the original
     * cooldown can expire while the box is still published. Verify the
     * previous loss before admitting that second hit. */
    const int om_registered_repeat=word(p+0x2f4)==0x00030a01u&&om_behavior==0x04210002u&&
        word(p+0x17b4)==10&&word(p+0x17ac)==half(p+0x54a)+10u&&!word(p+0x54c);
    const int om_registered_lethal =
        registered_om307 && !call->phase && (int16_t)half(p + 0x54a) > 0 && half(p + 0x54a) <= power &&
        ((word(p + 0x2f4) == 0x00010101u && om_behavior == 0x04200082u) || om_registered_repeat ||
         (om_default_counter && word(p + 0x2f4) == 0x00011500u && om_behavior == 0x04200002u)) &&
        (word(p + 0x16d4) == 0x08000000u || (om_default_counter && word(p + 0x16d4) == 0x08000400u)) &&
        (!half(p + 0x3ac) ||
         (om_default_counter &&
          (half(p + 0x3ac) == 0x50u || (r100_stamp19(enemy, p) && half(p + 0x3ac) == 0x80u)))) &&
        number(p + 0x1740) <= 0 && number(p + 0x1734) <= 0 && number(p + 0x770) <= 0 &&
        gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model);
    const int om_registered_lethal_done=registered_om307&&call->phase>=5&&call->phase<=12&&call->reacted&&
        call->effect==0x53&&!half(p+0x54a)&&word(p+0x2f4)==0x0a01u&&
        word(p+0x17ac)>0&&word(p+0x17ac)<=power&&word(p+0x17b4)==10&&
        word(p+0x54c)==0x40400000u&&(om_behavior==0x04200082u||om_behavior==0x04210002u||(om_default_counter&&om_behavior==0x04200002u))&&
        gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model);
    if(effect==0x53&&(!om307||(rank!=1&&(!om_a01_dead_take||rank!=2))||entry->b.init->heat[0x10]||
       !player||!player->bytes||player->size<0x600||word(player->bytes+0x5fc)||
       (!om_counter&&!om_a01_dead_take&&!registered_om307&&!om_fall_retake)||
       (!registered_om307&&word(p+0x16d4)!=0x08000000u)||
       (registered_om307&&((om_behavior&0x80e020u)||(word(p+0x16d4)&0x80040u)||
          ((int16_t)half(p+0x54a)<=0&&!om_registered_lethal_done&&!om_fall_retake)||
          (!call->phase&&half(p+0x54a)<=power&&!om_registered_lethal&&!om_fall_retake)||
          (!om_default_counter&&p[0x17bc])||(om_default_counter&&p[0x17bc]>1)||p[0x17bd]>1))||
       (!om_fall_retake&&((half(p+0x3ac)&0x12cu)||(om_a01_dead_take&&half(p+0x3ac)))))){
#ifdef GH_NATIVE_STARTUP_QA
        gh_title_player_view *qa_owner=NULL;const gh_title_player_view *qa_source=NULL;
        const int owner_status=gh_hitarea_object_actor(body,&qa_owner);
        const int source_status=gh_hitarea_object_last_hit_actor(body,&qa_source);
        fprintf(stderr,"QA_R100_OM307_TAKE_STOP {\"work_clock\":%u,\"phase\":%u,\"om307\":%u,"
            "\"effect\":%u,\"power\":%u,\"bank\":%u,\"program\":%u,\"take_flags\":%u,"
            "\"body_owner_status\":%u,\"body_owner_is_enemy\":%u,\"source_status\":%u,"
            "\"source_is_player\":%u,\"source_matches_ledger\":%u,\"source_size\":%zu,"
            "\"source_kind\":%u,\"source_vtable\":%u,\"source_raw_vtable\":%u,\"source_state\":%u,"
            "\"receiver_state\":%u,\"receiver_hp\":%u,\"rank\":%u,\"heat\":%u,\"boost\":%u,"
            "\"flags16d0\":%u,\"flags16d4\":%u,\"sequence_flags\":%u,\"cooldown_bits\":%u,"
            "\"drain_bits\":%u,\"block_bits\":%u,\"armor_bits\":%u,\"timer_bits\":%u,"
            "\"stun_timer_bits\":%u,\"saved_hp\":%u,\"counter17bc\":%u,\"pressure17bd\":%u,"
            "\"pending_bank\":%u,\"pending_program\":%u,\"take_timer\":%u,\"player_state\":%u,"
            "\"rng_index\":%u,\"rng_block\":%u}\n",
            word((const uint8_t *)entry->b.work+0x210),call->phase,(unsigned)om307,effect,power,
            word(body->bytes+0x40),half(body->bytes+0x44),word(body->bytes+0x60),
            (unsigned)owner_status,qa_owner==actor,(unsigned)source_status,source==player,source==qa_source,
            source->size,source_kind,source->original_vtable214,word(source->bytes+0x214),word(source->bytes+0x2f4),
            word(p+0x2f4),half(p+0x54a),rank,entry->b.init->heat[0x10],
            player&&player->bytes&&player->size>=0x600?word(player->bytes+0x5fc):0,
            word(p+0x16d0),word(p+0x16d4),half(p+0x3ac),word(p+0x54c),word(p+0x770),
            word(p+0x1740),word(p+0x1734),word(p+0x173c),word(p+0x17cc),word(p+0x17ac),
            p[0x17bc],p[0x17bd],word(p+0x17c4),half(p+0x17c8),half(p+0x17ca),
            player&&player->bytes&&player->size>=0x2f8?word(player->bytes+0x2f4):0,
            entry->b.init->random.index,entry->b.init->random.words[0]);
#endif
        return stop(frontier,0x20a178);
    }
    const int barrel = enemy && effect == 0x52 && source_kind == 0x310 && source->size >= 0x920 &&
        r102_stamp2(enemy, p) && power == 80 && !half(body->bytes + 0x44) &&
        !word(source->bytes + 0x2f4);
    const int grenade=grenade_contact(enemy,source,effect,power);
    const int explosive=barrel||grenade;
    /* R200's catapult impact sphere gives the original effect 52 with power 20. */
    const int catapult = r200_catapult_contact(enemy,body,source);
    const int md1_recoil=source_kind==0x202&&entry->b.work&&entry->b.work->room==0x101&&
        entry->request.dependency_kind==0x200;
    const int counter_recoil=source_kind==0x202&&entry->b.work&&entry->b.work->room==0x105&&
        entry->request.dependency_kind==0x203;
    const int body_source=enemy&&effect==0x2e&&source!=player&&!entry->b.init->heat[0x10]&&
        player&&player->bytes&&player->size>=0x600&&!word(player->bytes+0x5fc);
    const int impact=call->phase>=5&&call->phase<=12&&call->reacted&&call->effect==0x2e;
    const int twin=body_source&&source_kind==0x204&&entry->request.dependency_kind==0x215;
    const int twin_recoil=twin&&twin_air_recoil(enemy,call,rank,impact);
    const int protected_fall=body_source&&source_kind==0x204&&rank==5&&!call->reacted&&
        (!call->phase||(call->phase==5&&call->effect==0x2e))&&twin_5e0_collateral(enemy,body,source);
    const int protected_wall=body_source&&source_kind==0x204&&!call->phase&&twin_wall_contact(enemy,body,source);
    const int counter_pressure=(call->phase==PRESSURE_CORE_SOUND||call->phase==PRESSURE_LOCAL_SOUND)&&
        rank==5&&!call->reacted&&call->effect==0x2e;
    const int counter_body=body_source&&source_kind==0x204&&
        registered_counter_body_take(enemy,counter_pressure?2:call->phase!=0);
    const int body_recoil=protected_fall||protected_wall||twin_recoil||(!twin&&body_source&&(source_kind==0x204||md1_recoil||counter_recoil)&&
        (call->phase?(impact||(counter_pressure&&counter_body)):counter_body?rank==5:md1_recoil?rank==2:
          (source_kind==0x204&&(half(p+0x3ac)==0x80||half(p+0x3ac)==0x880||entry->request.dependency_kind==0x200))?rank==3:
          rank==1||(rank==2&&counter_recoil&&word(p+0x2f4)==0x11500u))&&
        (counter_body||registered_recoil_take(enemy,call->phase!=0)));
    const int slide_body=enemy&&source_kind==0x202&&effect==0x2e&&
        entry->b.work&&entry->b.work->room==0x101&&registered_em0a_body_take(enemy,0x2e);
    const int landed_counter=!call->phase&&body_source&&source_kind==0x204&&
        registered_counter_landed_take(enemy,body,source);
    const int r206_body=r206_jump_body_take(enemy,body,source)||r803_em44_body_take(enemy,body,source);
    const int r700_wave_body=enemy&&effect==0x2e&&r700_wave_falling_body_take(enemy,body,source);
    const int r702_armed_body=r702_armed6c_body_take(enemy,body,source);
    const int r702_body=r702_em24_falling_body_take(enemy,body,source)||r702_armed_body;
    const int r702_dead_fall = r702_dead_fall_body_take(enemy, body, source, player)||
      r701_em25_body_take(enemy,body,source);
    const int r803_body=r600_native_falling_body_take(enemy,body,source)||
        r802_falling_body_take(enemy,body,source)||r803_shield_collateral_take(enemy,body,source);
    const int recoil = r803_body || r702_dead_fall || r702_body || r206_body || body_recoil || landed_counter ||
                       (enemy && (r103_heavy_recoil_collateral(enemy, source, power) ||
                                  r200_heavy_recoil_collateral(call, enemy, source, power)));
    const int arena_counter = recoil || arena_charge || (enemy && r103_counter_collateral(enemy,source,power));
    const int recoil_body=source_kind==0x202&&source!=player&&registered_r102_recoil_take(enemy,body,source);
    const int protected_body=recoil_body&&word(p+0x564)==0x20a&&(word(p+0x16d0)&0x1000u);
    /* The standing EM00 reaches the ordinary 431834 response. Its selector
     * at 17BC draws in CAC8 before 2E is rejected by the counter tables. */
    const int side_bump=recoil_body&&power==1&&word(p+0x564)==0x200&&
        ((call->phase==5&&call->reacted&&call->effect==0x2e&&word(p+0x2f4)==0x1101&&
          word(p+0x17b4)==1&&word(p+0x17ac)==half(p+0x54a)+1u)||
        (!call->phase&&word(p+0x2f4)==0x10101&&word(p+0x16d0)==0x24200002u&&
        word(p+0x16d4)==0x08000000u&&half(p+0x54a)>1&&!half(p+0x3ac)&&
        word(p+0x17ac)==half(p+0x54a)+12u&&word(p+0x17b4)==12&&p[0x17bc]==1&&p[0x17bd]==1));
    const int standing_body=recoil_body&&power==10&&word(p+0x564)==0x200&&
        ((call->phase==5&&call->reacted&&call->effect==0x2e&&word(p+0x2f4)==0x1101&&word(p+0x17b4)==10)||
        (rank==1&&
        !entry->b.init->heat[0x10]&&player&&player->bytes&&player->size>=0x600&&!word(player->bytes+0x5fc)&&
        !word(p+0x2f4)&&word(p+0x16d0)==0x04200402u&&word(p+0x16d4)==0x08000000u&&
        !half(p+0x3ac)&&(int16_t)half(p+0x54a)>10&&p[0x17bc]==1&&p[0x17bd]==1&&
        number(p+0x1740)<=0&&number(p+0x1734)<=0));
    const int devil_contact = enemy && devil_projectile_contact(enemy,source,power);
    const int crossfire=devil_contact&&(entry->b.work->room==0x105||entry->b.work->room==0x102);
    /* A second hit after 20B798 finds a spent MD0, MD1 or MD2 fall. The
     * environment branch refreshes 17CA then returns before 28FB88. */
    const int fallen_shot=crossfire&&(word(p+0x564)==0x203||word(p+0x564)==0x200||word(p+0x564)==0x20a)&&
        word(p+0x2f4)==0x10701&&
        !half(p+0x54a)&&!word(p+0x17ac)&&word(p+0x17b4)==12&&half(p+0x17ca)<=10;
    /* 20A78C skips pressure below rank 3 for selector one. These
     * MD4 samples have no 20B528 grounded bit or Give2B source. */
    const int low_md4=crossfire&&rank==1&&word(p+0x564)==0x202&&p[0x17bd]==1;
    if(crossfire&&!call->phase&&
       ((!low_md4&&rank!=2)||entry->b.init->heat[0x10]||!player||!player->bytes||player->size<0x600||word(player->bytes+0x5fc)||
        (word(p+0x2f4)==0x10701?!fallen_shot:((int16_t)half(p+0x54a)<=20||half(p+0x17ca)))||
        number(p+0x1740)>0||number(p+0x1734)>0||
        !projectile_motion_sample(&enemy->motion.motion,p,1)))
        return stop(frontier,0x20a178);
    const uint16_t receiver_state=half(p+0x2f4);
    const int west_em0a = enemy && entry->b.work && entry->b.work->room==0x100 &&
        word(p+0x564)==0x20a && !half(p+0x640) && p[0x1650]==3 && p[0x2f6]==1 &&
        ((devil_contact && !receiver_state && !p[0x2f7]) ||
         (source_kind==0x303 && !power && ((receiver_state==0x0700 && p[0x2f7]==1) ||
                                           (receiver_state==0x1101 && !p[0x2f7]))));
    /* The summoned R100 EM20 shares the scenery Take handler and resource
     * family. Its runtime supplies the real OM303 body owner. */
    const int devil_scenery = !enemy && entry->b.work &&
        half(p + 0x2fe) == 0x220 && word(p + 0x564) == 0x220 &&
        half(p + 0x640) == 0xff && !power &&
        ((entry->b.work->room == 0x100 && source_kind == 0x303) ||
         registered_transform_scenery(entry,body,player));
    const int devil_recoil=!enemy&&r100_devils_stamp10_recoil(entry,body,source)&&
        (call->phase||(!receiver_state&&p[0x2f6]==1&&!p[0x2f7]&&rank==5));
    const uint32_t source_vtable =
        om307                                                                                    ? 0x423608u
        : catapult                                                                               ? 0x428c20u
        : grenade                                                                                ? 0x4282f0u
        : barrel                                                                                 ? 0x423e48u
        : source_kind == 0x202 || arena_counter || r206_body || r702_dead_fall || r700_wave_body ? 0x4479c8u
        : devil_contact ? 0x4290c8u
                        : scenery_hit_vtable(source_kind);
    if ((effect != 0x2e && !charge_body && !explosive && !catapult && !om307) || !source_vtable ||
        source->original_vtable214 != source_vtable || word(source->bytes + 0x214) != source_vtable ||
        actor->original_vtable214 != 0x4479c8 || word(p + 0x214) != 0x4479c8 ||
        (!devil_scenery && !devil_recoil &&
         (!enemy ||
          (half(p + 0x2fe) != 0x202 && !arena_counter && !catapult && !r206_body && !r702_dead_fall &&
           !r700_wave_body && !grenade) ||
          (!explosive && !catapult && !recoil && !arena_charge && !crossfire && !west_em0a &&
           !registered_om307 && !protected_body && !slide_body && !carrier_scenery && !r700_wave_body &&
           !scenery_reaction_enemy(enemy, p)))) ||
        word(body->bytes + 0x40) != UINT32_MAX)
      return guarded_damage_stop(frontier, 0x20a178, "environment_hit.source_or_receiver", __func__,
                                 __LINE__, call, entry, body, source, player, rank);
    if (source_kind == 0x202) {
        if (!devil_recoil&&(!enemy||(!r100_counter_collateral(enemy,p,source,power)&&
            !registered_em0a_body_take(enemy,0x2e)&&!charge_body&&!protected_body&&!side_bump&&!standing_body&&!body_recoil)))
            return guarded_damage_stop(frontier,0x20a178,"environment_hit.body_source",
                __func__,__LINE__,call,entry,body,source,player,rank);
    } else if (power && !r206_body && !r702_dead_fall && !r700_wave_body && !arena_counter && !explosive && !catapult && !devil_contact && !om307) {
        return stop(frontier, 0x20a178);
    }

    if (call->phase == 0) {
        const float drain = number(p + 0x770), cooldown = number(p + 0x54c);
        const float block = number(p + 0x1740), armor = number(p + 0x1734);
        const int16_t hp = (int16_t)half(p + 0x54a);
        uint32_t behavior = word(p + 0x16d0);
        uint16_t flags = half(p + 0x3ac);
        if (!isfinite(drain) || !isfinite(cooldown) || !isfinite(block) || !isfinite(armor) ||
            (drain > 0 && hp > 0))
            return stop(frontier, 0x20a178);
        if (cooldown > 0) return GH_ACTOR_MOTION_OK;
        call->effect = effect;
        if (half(p + 0x17ca)) flags &= (uint16_t)~0x100u;
        if ((behavior & 0x40000u) || block > 0 || armor > 0) {
            flags |= 0x100;
            put(p + 0x16d4, word(p + 0x16d4) | 0x8000u);
        }
        put_half(p + 0x3ac, flags);
        put_half(p + 0x17ca, 10);
        if (!om307&&(hp <= 0 || (behavior & 0x1000u))) {
            call->phase = 5;
            return GH_ACTOR_MOTION_OK;
        }
        if (flags & 0x100) {
            behavior &= ~0x800000u;
            put(p + 0x16d0, behavior);
        }
        put(p + 0x17ac, (uint32_t)hp);
        /* The non-player branch of 28FB88 subtracts the original Give power. */
        put_half(p + 0x54a, (uint16_t)((uint32_t)hp>power?(uint32_t)hp-power:0));
        put(p + 0x17a4, word(p + 0x17a4)+power);
        put(p + 0x17a8, word(p + 0x17a8)+power);
        put(p + 0x17b4, power);
        if((r702_body||r803_body)&&!half(p+0x54a))r702_body_capture(enemy,source);
        if(r700_wave_body)r702_body_capture(enemy,source);
        if (grenade && entry->b.work->room == 0x700) {
          /* The transient Take is overwritten on the next collision pass.
           * Retain the actual projectile handle and the paid HP pair, never
           * a native pointer into the soon-to-retire grenade. */
          const gh_room_pools *pools = entry->b.pools;
          for (size_t i = 0; i < pools->object_slots; i++) {
            const gh_room_object_binding *binding = pools->objects + i;
            if (binding->kind != GH_ROOM_OBJECT_OM || !binding->object)
              continue;
            const gh_om_object *o = binding->object;
            if (source == &o->view) {
              capture_collateral_hit(enemy, binding->handle);
              break;
            }
          }
        }
        if (barrel) {
            put(p + 0x17c4, 1);
            put_half(p + 0x17c8, 0x2a);
        }
        put(p + 0x1940, 0xbd4ccccd);
        /* Give53:430CE8 ->20A758 retains the default3 written at20A708. */
        put(p + 0x54c, om307 ? 0x40400000u : 0x41700000u);
        put(p + 0x16dc, 0);
        call->phase = 1;
    }
    if (call->phase == 1) {
        /* 20A768 skips pressure when the newly saved pre-hit HP is0. */
        if ((!om307||word(p+0x17ac))&&
            ((p[0x17bd] == 1 && rank >= 3) || (p[0x17bd] == 2 && rank >= 2))) {
            uint32_t points = word(p + 0x16e8);
            /* 20A7FC compares the committed Give power in s3 with ten. */
            if ((int32_t)word(p + 0x16ec) < 1) points += (int32_t)word(p + 0x17b4) >= 10 ? 20 : 5;
            if ((int32_t)points > 200) {
                if (!enemy) return stop(frontier, 0x26ecd0);
                const int em03 = word(p + 0x564) == 0x203 && half(p + 0x640) == 13 &&
                    !p[0x1650] && enemy->entry.b.work && enemy->entry.b.work->room == 0x101;
                const unsigned stamp=half(p+0x640), state=half(p+0x2f4);
                const uint32_t dependency=word(p+0x564);
                const int west_patrol=entry->b.work->room==0x100&&effect==0x2e&&
                    source_kind==0x303&&!power&&p[0x1650]==5&&p[0x2f6]==1&&!p[0x2f7]&&
                    ((dependency==0x200&&stamp==10&&(state==0x1101||state==0x1300))||
                     (dependency==0x203&&stamp==11&&(state==0x1300||
                       (state==0x1101&&word(p+0x16c4)==6&&half(p+0x2fe)==0x202&&
                        source->original_vtable214==0x423230&&word(source->bytes+0x214)==0x423230&&
                        !half(body->bytes+0x44)))));
#ifdef GH_NATIVE_STARTUP_QA
                if(entry->b.work->room==0x100&&(stamp==10||stamp==11)){
                    fprintf(stderr,"QA_R100_PRESSURE_PREFLIGHT {\"work_clock\":%u,\"phase\":%u,"
                        "\"stamp\":%u,\"dependency\":%u,\"appearance\":%u,\"home\":%u,"
                        "\"state\":%u,\"rank\":%u,\"hp\":%u,\"pressure\":%u,\"next_pressure\":%u,"
                        "\"pressure_timer\":%u,\"effect\":%u,\"power\":%u,\"bank\":%u,\"program\":%u,"
                        "\"take_flags\":%u,\"source_kind\":%u,\"source_vtable\":%u,\"source_raw_vtable\":%u,"
                        "\"source_state\":%u,\"sequence_flags\":%u,\"flags16d0\":%u,\"flags16d4\":%u,"
                        "\"west_patrol\":%u}\n",
                        word((const uint8_t*)entry->b.work+0x210),call->phase,stamp,dependency,p[0x1650],
                        word(p+0x16c4),word(p+0x2f4),rank,half(p+0x54a),word(p+0x16e8),points,
                        word(p+0x16ec),effect,power,word(body->bytes+0x40),half(body->bytes+0x44),
                        word(body->bytes+0x60),source_kind,source->original_vtable214,word(source->bytes+0x214),
                        word(source->bytes+0x2f4),half(p+0x3ac),word(p+0x16d0),word(p+0x16d4),(unsigned)west_patrol);
                }
#endif
                if (!west_patrol && !em03 && !twin_recoil && !counter_body && !r101_scenery_reaction_enemy(enemy, p))
                    return stop(frontier, 0x26ecd0);
                call->phase = PRESSURE_CORE_SOUND;
            }
            put(p + 0x16e8, points);
        }
        if (!rank && (p[0x17bd] == 1 || p[0x17bd] == 2))
            return stop(frontier, 0x1fa010);
        if (call->phase == 1) call->phase = 2;
    }
    if(call->phase==PRESSURE_CORE_SOUND||call->phase==PRESSURE_LOCAL_SOUND){
        const gh_actor_motion_status status=finish_pressure_0026ecd0(call,enemy,rank,2,frontier);
        if(status)return status;
    }
    if(call->phase==WEST_COUNTER_SOUND||call->phase==WEST_COUNTER_RESET){
        if(!om307&&!scenery_counter_source)return stop(frontier,0x20a178);
        return finish_west_counter(call,enemy,frontier);
    }
    if (call->phase == 2) {
        const uint16_t flags = half(p + 0x3ac);
        const uint32_t behavior = word(p + 0x16d0), status = word(p + 0x16d4);
        /* 20B3D4 branches away from the ordinary route only for the
         * outer1/selector16 reaction before phase4. Variant is not read. */
        const int early_reaction = p[0x2f4] == 1 && p[0x2f5] == 0x16 && p[0x2f6] < 4;
        const int grounded_barrel=barrel&&(flags&8u)&&p[0x2f4]==1&&p[0x2f5]==8&&
            p[0x2f6]==3&&p[0x2f7]==2;
        const int scenery_counter=scenery_counter_source&&rank==1&&p[0x17bc]==1&&
            !(flags&0x12cu)&&!body->state->heat[0x10]&&player&&player->bytes&&
            player->size>=0x600&&!word(player->bytes+0x5fc);
        /* Give2E on the live C5C brace follows 20AF20 -> 20B390 ->
         * 20B8A8. Keep the grab and its elapsed sample across recoil. */
        if(carrier_scenery&&behavior==0x04a00202u&&flags==0x800){
            recoil_angle_0026a338(p);
            call->reacted=1;
            call->phase=5;
            return GH_ACTOR_MOTION_OK;
        }
        if((om307||scenery_counter)&&(behavior&0x2000u)){
            /* 430ECC/430F60 ->20B05C tests the actual OM source, not PL00. */
            const float facing=number(p+0x760),timer=number(p+0x173c);
            float from[3],to[3],angle;
            if(!isfinite(facing)||!isfinite(timer)||!actor->alias_f0||!source->alias_f0)
                return stop(frontier,0x20b05c);
            memcpy(from,actor->alias_f0,sizeof(from));memcpy(to,source->alias_f0,sizeof(to));
            if(gh_player_target_angle_002da038(entry->b.boot_elf,entry->b.boot_elf_bytes,
                from,to,number(p+0x104),3.1415927f,&angle,frontier))return stop(frontier,0x2da038);
            if(fabsf(angle)<=1.5707964f&&facing<1.5707964f){
                if(timer>0){
                    /* CAC8 selector1 always draws; Give53 then returns false.
                     * Existing2000 skips274238's timer write and jitter. */
                    uint32_t draw;
                    if(gh_game_mt_next_0030f348(&body->state->random,&draw))return stop(frontier,0x31cfe0);
                    restore_counter_hp(p);
                    p[0x2f4]=p[0x2f6]=0;p[0x2f5]=0x69;p[0x2f7]=1;
                    call->phase=WEST_COUNTER_SOUND;
                    return finish_west_counter(call,enemy,frontier);
                }
                restore_counter_hp(p);
                p[0x2f4]=p[0x2f6]=p[0x2f7]=0;p[0x2f5]=0x6f;
                call->reacted=1;call->phase=5;
                return GH_ACTOR_MOTION_OK;
            }
            /* The rear arm reaches20B394. Give53's ordinary probes cannot
             * counter; its alive table4318C8 selects20C9A8 (0A01). */
        }
        /* Actual R102 registered EM0A body -> EM00 Take2E. 20B05C
         * tests the retained source, before the front-facing timer branch.
         * This rear arm reaches the existing ordinary probes below; C0 has
         * no grounded bit, so it must not use the nested26A338 table. */
        int r102_rear_body=0;
        if(enemy&&source_kind==0x202&&effect==0x2e&&call->effect==0x2e&&rank==1&&
           gh_enemy_registered_body_collateral_take(enemy)&&entry->b.init&&
           player&&player->bytes&&player->size>=0x600&&
           !entry->b.init->heat[0x10]&&!word(player->bytes+0x5fc)&&
           word(p+0x2f4)==0x01016900u&&behavior==0x04202402u&&
           status==0x08000000u&&flags==0xc0u&&half(p+0x54a)>0&&
           p[0x17bc]==1&&word(source->bytes+0x2f4)==0x00031900u&&
           actor->alias_f0&&source->alias_f0){
            float from[3],to[3],angle;
            memcpy(from,actor->alias_f0,sizeof(from));
            memcpy(to,source->alias_f0,sizeof(to));
            if(gh_player_target_angle_002da038(entry->b.boot_elf,entry->b.boot_elf_bytes,
                from,to,number(p+0x104),3.1415927f,&angle,frontier))
                return stop(frontier,0x2da038);
            r102_rear_body=fabsf(angle)>1.5707964f;
        }
        int native_body_guard_return = 0;
        if (r700_wave_body && (behavior & 0x2000u)) {
          /*430E20[Give2E-3]->20B05C. A source behind the current
           * guard, or a player-facing value outside its cone, falls
           * through20B394 without treating2000 as a rejection mask. */
          float from[3], to[3], angle;
          const float facing = number(p + 0x760);
          if (!isfinite(facing) || !actor->alias_f0 || !source->alias_f0)
            return stop(frontier, 0x20b05c);
          memcpy(from, actor->alias_f0, 12);
          memcpy(to, source->alias_f0, 12);
          if (gh_player_target_angle_002da038(entry->b.boot_elf, entry->b.boot_elf_bytes, from, to,
                                              number(p + 0x104), 3.1415927f, &angle, frontier))
            return stop(frontier, 0x2da038);
          native_body_guard_return = fabsf(angle) > 1.5707964f || !(facing < 1.5707964f);
        }
        if ((status & (grounded_barrel?0x180040u:0x80040u)) ||
            (behavior & ((om307||scenery_counter||r102_rear_body||native_body_guard_return)?0x804020u:0x806020u)) ||
            (flags & ((grounded_barrel||charge_ground)?0x24u:om_fall_retake?0x28u:(r206_body||r700_wave_body)?0x8u:0x2cu)) || early_reaction){
#ifdef GH_NATIVE_STARTUP_QA
            if(enemy&&effect==0x2e&&source_kind==0x303){
                gh_title_player_view *qa_owner=NULL;const int owner_status=gh_hitarea_object_actor(body,&qa_owner);
                qa_stamp8_take("environment-counter",enemy,p,body,source,qa_owner,player,rank,call->phase,0,0,0,0);
                float from[3],to[3],angle=0;uint32_t angle_bits=0,qa_pc=0;
                const uintptr_t ab=(uintptr_t)actor->bytes,aa=(uintptr_t)actor->alias_f0,
                    sb=(uintptr_t)source->bytes,sa=(uintptr_t)source->alias_f0;
                const int bounded=aa>=ab&&aa-ab<=actor->size&&actor->size-(aa-ab)>=12&&
                    sa>=sb&&sa-sb<=source->size&&source->size-(sa-sb)>=12;
                fenv_t qa_env;const int saved_env=!feholdexcept(&qa_env);int angle_status=-1;
                if(saved_env&&bounded){memcpy(from,actor->alias_f0,12);memcpy(to,source->alias_f0,12);
                    angle_status=gh_player_target_angle_002da038(entry->b.boot_elf,entry->b.boot_elf_bytes,
                        from,to,number(p+0x104),3.1415927f,&angle,&qa_pc);}
                if(saved_env)fesetenv(&qa_env);memcpy(&angle_bits,&angle,4);
                fprintf(stderr,"QA_R100_ENV_COUNTER {\"tick\":%u,\"phase\":%u,\"source_kind\":%u,\"source_vtable\":%u,\"source_raw_vtable\":%u,\"source_state\":%u,\"source_bytes\":%zu,\"scenery_owner\":%u,\"default_counter_owner\":%u,\"body_owner_status\":%d,\"body_owner_same\":%u,\"positions_bounded\":%u,\"angle_status\":%d,\"angle_frontier\":%u,\"angle_bits\":%u,\"face_bits\":%u,\"counter_timer_bits\":%u}\n",
                    word((const uint8_t *)entry->b.work+0x210),call->phase,source_kind,source->original_vtable214,
                    word(source->bytes+0x214),word(source->bytes+0x2f4),source->size,
                    registered_zero_power_scenery(enemy,body,player)!=NULL,gh_enemy_entry_model_is_default_counter(&entry->initialize.model.model),
                    owner_status,qa_owner==actor,bounded,angle_status,qa_pc,angle_bits,word(p+0x760),word(p+0x173c));
            }
#endif
            return guarded_damage_stop(frontier, 0x20b394, "environment_reaction", __func__,
                __LINE__, call, entry, body, source, player, rank);
        }

        if(grounded_barrel||charge_ground){
            int recovered;
            gh_actor_motion_status result=grounded_counter_0020b630(body->state,p,rank,&recovered,frontier);
            if(result)return result;
            if(recovered){call->reacted=0;call->phase=5;return GH_ACTOR_MOTION_OK;}
        }

        if ((r206_body || r700_wave_body) && (flags & 0x24u)) {
          /* 20B960 sees SEQ24,20DA18's Give2E arm returns false;
             * 4314C0[2E-1] ->20B9F0 is the default0801/variant1.
             * It precedes20CAC8, so this arm consumes no counter draw. */
          p[0x2f4] = 1;
          p[0x2f5] = 8;
          p[0x2f6] = 0;
          p[0x2f7] = 1;
          call->reacted = 1;
          call->phase = 5;
          return GH_ACTOR_MOTION_OK;
        }

        if(om_fall_retake&&(flags&4u)){
            /* 20B9B0 -> 20DA18 sees saved HP zero at 20DA68 or
             * Give53 -> 432568 -> 20DC50. Both return zero without
             * drawing. SEQ4 then takes 431608 -> 20BAE0 (A01). */
            p[0x2f4]=1;p[0x2f5]=0x0a;p[0x2f6]=p[0x2f7]=0;
            call->reacted=1;call->phase=5;return GH_ACTOR_MOTION_OK;
        }

        /* Dead 2E uses20BB80; Give53 table431768 ->20BC88 instead
         * returns A01, before BCE8 and all ordinary counter probes. */
        const int dead=!half(p+0x54a);
        if(power&&dead&&!explosive&&!catapult){
            p[0x2f4]=om307?1:2;
            p[0x2f5]=om307?0x0a:(flags&8u)?1:0;
            p[0x2f6]=p[0x2f7]=0;
            call->reacted=1;
            call->phase=5;
            return GH_ACTOR_MOTION_OK;
        }

        /* A living Give53 at 630 sample zero also reaches 20BCE8.
         * Selector 1 draws once at 20CB18, then 4318C8 selects 20C9A8.
         * The remaining counter tables reject 2E/52/53 before RNG.
         * For Give30, 20CAC8 likewise draws only for 17BC==1.
         * 43237C/431F6C/4321FC point directly to the false exits
         * 20D3EC/20D11C/20D380, independent of rank and 17BB. */
        if (((effect != 0x52 && !grenade) || !dead) && p[0x17bc] == 1) {
            uint32_t random;
            if (gh_game_mt_next_0030f348(&body->state->random, &random))
                return stop(frontier, 0x31cfe0);
        }
        p[0x2f4] = 1;
        /* Live kind52 selects 20C74C, the variant2 knockdown. */
        /* Give2F -> 431838 -> 20C790. The first 431CD0 slot
         * (dependency 20A) points to 20C7BC, not the default 20C7C8. */
        p[0x2f5] = charge_body && !arena_charge ? 3 : om307 ? 0x0a : (effect == 0x52 || grenade) ? 8 : 0x11;
        p[0x2f6] = 0;
        p[0x2f7] = (effect == 0x52 || grenade) ? 2 : 0;
        call->reacted = 1;
        call->phase = 5;
    }
    return GH_ACTOR_MOTION_OK;
}

static void restore_counter_hp(uint8_t *p)
{
    const int32_t before=(int32_t)word(p+0x17ac);
    const int16_t maximum=(int16_t)half(p+0x548);
    put_half(p+0x54a,(uint16_t)(before<maximum?before:maximum));
}

static void counter_mode(uint8_t *p,unsigned mode,int extra_cooldown)
{
    restore_counter_hp(p);
    if(extra_cooldown)put(p+0x54c,0x40000000);
    put(p+0x17c4,UINT32_MAX);
    put_half(p+0x17c8,0);
    p[0x2f5]=(uint8_t)mode;
    p[0x2f4]=p[0x2f6]=p[0x2f7]=0;
}

/* Called after 20CAC8's selector-dependent draw (none for selector0).
 * The caller authenticates effect12 and the supported 20D398/20CD00
 * selector pair. A successful counter returns Take's original false. */
static unsigned triangle_counter(uint8_t *p,const gh_title_player_view *player,
    gh_game_init_state *init,unsigned rank,int secondary_counter,gh_game_mt *mt,uint32_t *pc)
{
    if(rank<2||number(p+0x1740)>0||number(p+0x17cc)>0||
       (int32_t)word(p+0x17ac)<1||(half(p+0x3ac)&0x12cu))return 0;
    const uint32_t status=word(p+0x16d4);
    const int ignore_heat=(status&0x4000000u)!=0;
    const int player_power=word(player->bytes+0x5fc)!=0;
    const float facing=number(p+0x760);
    const float speed=number(p+0x5a8);
    if(!isfinite(facing)||!isfinite(speed)){
        *pc=0x20d398;
        return 0;
    }
    uint32_t random;
    if(!player_power&&(ignore_heat||!init->heat[0x10])&&
       ((status&0x40000u)||facing<=1.5707964f)){
        if(gh_game_mt_next_0030f348(mt,&random)){
            *pc=0x31cfe0;
            return 0;
        }
        if(!(random&3u))return 0x70;
    }
    if(secondary_counter&&(ignore_heat||(!init->heat[0x10]&&!player_power))&&
       facing<=2.3561945f&&speed>=1){
        if(gh_game_mt_next_0030f348(mt,&random)){
            *pc=0x31cfe0;
            return 0;
        }
        if((random&31u)==3)return 10;
    }
    return 0;
}

/* Use the same registered OMS instance that published the timed Give sphere. */
int gh_enemy_r102_om338_take(const gh_enemy_actor *enemy,const gh_title_player_view *source)
{
 if(!enemy)return 0;
 const gh_enemy_entry *entry=&enemy->entry;
 if(!entry->b.work||entry->b.work->room!=0x102||entry->request.object_kind!=0x202||
    entry->request.dependency_kind!=0x20a||entry->request.entry_number!=2||
    entry->request.appearance!=5||!gh_enemy_entry_model_is_registered(&entry->initialize.model.model))return 0;
 const gh_om_object *object=gh_om338_break_owner(entry->b.pools,source);
 if(!object||!object->initialization)return 0;
 const gh_om303_state *prop=(const gh_om303_state *)object->initialization;
 const gh_hitarea_object *give=&prop->sphere_unit,*take=&enemy->hitareas.units[0];
 gh_title_player_view *owner=NULL,*receiver=NULL;
 const gh_title_player_view *last=NULL;
 return prop->sphere_created&&give->group==1&&!give->fallback&&take->group==2&&!take->fallback&&
     give->state==entry->b.init&&take->state==give->state&&
     !gh_hitarea_object_actor(give,&owner)&&owner==source&&
     !gh_hitarea_object_actor(take,&receiver)&&receiver==&entry->object.view&&
     !gh_hitarea_object_last_hit_actor(take,&last)&&last==source&&
     give->bytes&&give->size>=0x50&&take->bytes&&take->size>=0x64&&
     half(give->bytes+0x46)==0x32&&!word(give->bytes+0x4c)&&
     half(take->bytes+0x46)==0x32&&!word(take->bytes+0x4c)&&
     word(take->bytes+0x40)==UINT32_MAX&&!half(take->bytes+0x44)&&(word(take->bytes+0x60)&1u);
}

static gh_actor_motion_status prop_hit_reaction(gh_enemy202_hit_call *call,
 gh_enemy_actor *enemy, unsigned rank, uint32_t *frontier)
{
 uint8_t *p=enemy->entry.object.view.bytes;
 const uint32_t f0=word(p+0x16d0),f4=word(p+0x16d4);
 const uint16_t sequence=half(p+0x3ac);
 if((int16_t)half(p+0x54a)<1||(f0&0x806020u)||(f4&0x180040u)||
    (sequence&0x2cu)||(p[0x2f4]==1&&p[0x2f5]==0x16&&p[0x2f6]<4))
  return stop(frontier,0x20b394);

 /* 26EE40(0,0) resets only this actor's attack lock, at every rank. */
 put(p+0x16dc,0);
 const unsigned rage=p[0x17bd];
 if((rage==1&&rank>=3)||(rage==2&&rank>=2)){
  const int32_t old=(int32_t)word(p+0x16e8);
  const uint32_t increment=(int32_t)word(p+0x16ec)<1?(call->effect==0x32?5u:20u):0;
  if((int64_t)old+increment>200)return stop(frontier,0x26ecd0);
  put(p+0x16e8,(uint32_t)old+increment);
 }

 /* 20D138 returns zero. The four counter probes exclude effects 32 and 36.
  * 20CAC8's initial mode1 RNG draw precedes the effect test. */
 if(p[0x17bc]==1){
  uint32_t draw;
  if(gh_game_mt_next_0030f348(&enemy->entry.b.init->random,&draw))
   return stop(frontier,0x31cfe0);
 }
 p[0x2f4]=1;
 p[0x2f5]=1;
 p[0x2f6]=0;
 p[0x2f7]=0;
 call->phase=5;
 call->reacted=1;
 return GH_ACTOR_MOTION_OK;
}

static int thrown_prop_take(const gh_enemy_actor *enemy,const gh_hitarea_object *body)
{
 const gh_title_player_view *source=NULL;
 if(!enemy||!body||!body->bytes||body->size<0x64||half(body->bytes+0x46)!=0x36||
    gh_hitarea_object_last_hit_actor(body,&source)||!source||!source->bytes||source->size<0x648)return 0;
 const gh_enemy_entry *entry=&enemy->entry;
 const uint8_t *p=entry->object.view.bytes;
 if(!entry->b.work||entry->object.view.original_vtable214!=0x4479c8)return 0;
 if(entry->b.work->room==0x101&&word(p+0x564)==0x227&&half(p+0x640)==9)
  return source->original_vtable214==0x4238d8&&word(source->bytes+0x214)==0x4238d8&&
     half(source->bytes+0x2fe)==0x30a&&half(source->bytes+0x2f4)==0x100;
 const gh_actor_model *model=&entry->initialize.model.model;
 gh_title_player_view *receiver=NULL;
 return entry->request.dependency_kind==0x200&&!entry->request.dependency_flags&&
    word(p+0x564)==0x200&&!entry->initialize.model.occurrence&&
    gh_enemy_entry_model_is_default_counter(model)&&gh_enemy_entry_model_has_registered_resource(model)&&
    body==&enemy->hitareas.units[0]&&enemy->hitareas.created[0]&&!body->fallback&&body->group==2&&
    body->state==entry->b.init&&!gh_hitarea_object_actor(body,&receiver)&&receiver==&entry->object.view&&
    word(body->bytes+0x40)==UINT32_MAX&&!half(body->bytes+0x44)&&word(body->bytes+0x60)==3&&
    gh_om_thrown_owner(entry->b.pools,entry->b.work,source);
}

/* Both prop sources use the non-player 28FB88 path with flags 4/5 zero.
 * The final 431780 table selects 20C9D0 for both 32 and 36. */
static gh_actor_motion_status prop_hit(gh_enemy202_hit_call *call,
 gh_enemy_actor *enemy,const gh_title_player_view *source,unsigned rank,uint32_t *frontier)
{
 enum { BOX_DAMAGE_COMMITTED=32 };
 uint8_t *p=enemy->entry.object.view.bytes;
 const gh_hitarea_object *body=&enemy->hitareas.units[0];
 const uint16_t effect=half(body->bytes+0x46);
 if(effect==0x32){
  const uint32_t state=word(p+0x2f4);
  /* The final live sphere query can publish a new Take after cooldown,
   * while the receiver is still sampling the rear reaction. */
  if(!gh_enemy_r102_om338_take(enemy,source))return guarded_damage_stop(frontier,0x20a178,
    "prop_hit.om338_owner",__func__,__LINE__,call,&enemy->entry,body,source,NULL,rank);
  const gh_actor_motion *motion=&enemy->motion.motion;
  /* OM338 can break during the preceding player kick. Its zero-power
   * sphere then hits the same EM0A after 24DD3C has bound the recoil. */
  if(!call->phase&&state!=0x00031a00u&&state!=0x00030101u&&
     !(state==0x00010101u&&word(p+0x16d0)==0x04200002u&&
       word(p+0x16d4)==0x08000000u&&owned_reaction_invocation(enemy)&&
       motion->sequence_time>=0&&motion->sequence_time<motion->motion.frames&&
       md2_front_recoil_sample(motion,p)))
   return guarded_damage_stop(frontier,0x20a178,"prop_hit.om338_receiver_state",
    __func__,__LINE__,call,&enemy->entry,body,source,NULL,rank);
 }else if(!thrown_prop_take(enemy,body))
  return guarded_damage_stop(frontier,0x20a178,"prop_hit.thrown_owner",
    __func__,__LINE__,call,&enemy->entry,body,source,NULL,rank);
 if(call->effect==effect&&call->phase==BOX_DAMAGE_COMMITTED)
  return prop_hit_reaction(call,enemy,rank,frontier);
 if(call->effect==effect&&call->phase>=5&&call->reacted)
  return GH_ACTOR_MOTION_OK;
 if(call->phase)return stop(frontier,0x20a178);

 const float drain=number(p+0x770),cooldown=number(p+0x54c);
 const float block=number(p+0x1740),armor=number(p+0x1734);
 const int16_t previous=(int16_t)half(p+0x54a);
 if(!isfinite(drain)||drain>0||!isfinite(cooldown)||cooldown>0||
    !isfinite(block)||!isfinite(armor)||previous<=0)
  return stop(frontier,0x20a178);
 uint32_t power=word(body->bytes+0x4c);
 if(power>16000)return stop(frontier,0x28fb88);
 uint16_t flags=half(p+0x3ac);
 if(half(p+0x17ca))flags&=0xfeffu;
 if((word(p+0x16d0)&0x40000u)||block>0||armor>0){
  flags|=0x100u;
  put(p+0x16d4,word(p+0x16d4)|0x8000u);
 }
 put_half(p+0x3ac,flags);
 put_half(p+0x17ca,10);
 /* This effect's Heat value is zero, even with armor active. */
 put(p+0x17ac,(uint32_t)previous);
 if(flags&0x100u){
  power<<=1;
  put(p+0x16d0,word(p+0x16d0)&~0x800000u);
 }
 put_half(p+0x54a,power>=(uint32_t)previous?0:(uint16_t)((uint32_t)previous-power));
 put(p+0x17a4,word(p+0x17a4)+power);
 put(p+0x17a8,word(p+0x17a8)+power);
 put(p+0x17b4,power);
 put(p+0x1940,0xbd4ccccdu);
 if(effect==0x32){ /* EM0A's 20A6F0 attached sound request. */
  put(p+0x17c4,1);
  put_half(p+0x17c8,0x2a);
 }
 put(p+0x54c,0x40400000u);
 call->effect=(uint8_t)effect;
 call->phase=BOX_DAMAGE_COMMITTED;
 return prop_hit_reaction(call,enemy,rank,frontier);
}

/* 20A7F0 skips the pressure gain while 16EC is positive. 26EE14
 * has cleared the previous points. The first two Square contacts
 * share selector one, even after 274310 has installed the guard. */
static int twin_pressure_square(const gh_enemy_actor *enemy,const gh_hitarea_object *body,
 const gh_title_player_view *player,unsigned rank)
{
    const gh_enemy_entry *entry=&enemy->entry;
    const gh_actor_motion *m=&enemy->motion.motion;
    const uint8_t *p=entry->object.view.bytes;
    const unsigned stamp=half(p+0x640),power=word(body->bytes+0x4c);
    if(rank<3||rank>5||stamp>=2||p[0x17c3]>1||p[0x436]||
       word(p+0x564)!=0x214u+stamp||entry->initialize.model.occurrence!=3u+stamp||
       word(p+0x17b8)!=0x01020101u||p[0x17bc]||p[0x17bd]!=1||
       !r103_boss_player_strike_target(enemy,p)||!registered_player_take(enemy,body,player,0x204)||
       !gh_enemy_entry_model_has_registered_resource(&entry->initialize.model.model)||
       !owned_reaction_invocation_flags(enemy,word(p+0x2f4)==0x01010a00u?0x42u:2u)||
       !m->motion.frames||!(m->sequence_time>=0&&m->sequence_time<m->motion.frames-1))return 0;
    const unsigned action=word(p+0x2f4),mirror=2u*p[0x17c3];
    /* Give07 can survive the switch to the next punch or a sidestep.
     * Keep power and program tied to the published hit on this target. */
    const unsigned skill=word(player->bytes+0x5e8);
    const int first_pair=(power==3&&!skill)||(power==4&&skill==4);
    const unsigned move=word(player->bytes+0x2f4);
    /* 368 loses SEQ8 before its final frame. The next Give07 uses
     * the standing counter probes even though the move is still 0D01. */
    if(half(body->bytes+0x44)!=100)
        return half(body->bytes+0x44)==10&&power==6&&skill==13&&rank==5&&
           move==0x10b00u&&action==0x10d01u&&!word(p+0x16ec)&&
           word(p+0x16d0)==0x04200002u&&word(p+0x16d4)==0x08001000u&&
           m->sequence_time>25&&arena_motion_sample_pair(m,p,0x368,0x36c,10,mirror,2,0);
    const int punch=move==0xb00u||move==0x10b00u;
    /* The first Square can meet 230EB0 after 230EC8 latches +5FC.
     * SEQ100 doubles Give07 before the selector-one pressure test. */
    if(action==0x01011700u||action==0x11700u)
        return rank==3&&punch&&power==3&&!skill&&!word(p+0x16ec)&&
            word(p+0x5fc)==1&&half(p+0x3ac)==0x901u&&word(p+0x16d0)==0x04300002u&&
            word(p+0x16d4)==0x08001000u&&!word(p+0x6ec)&&!gh_enemy_timers_weapon_kind(&enemy->timers)&&
            gh_twin_amplified_thrust(m,p);
    /* 214298 selects the turn from 10CC/10D4. The second Square
     * can arrive after the C1 opens, before the first rotation step. */
    if(action==0x10800u)
        return rank==3&&move==0x10b00u&&skill==4&&power==4&&!word(p+0x16ec)&&
            word(p+0x16d0)==0x04200002u&&word(p+0x16d4)==0x08001001u&&
            m->motion.frames==16&&m->sequence_time==0&&
            (arena_motion_sample_flags(m,p,0x10cc,5,mirror,0,0)||
             arena_motion_sample_flags(m,p,0x10d4,5,mirror,0,0));
    if(action==0x10101u)
        return (rank==5||rank==3)&&punch&&first_pair&&!word(p+0x16ec)&&
           word(p+0x16d0)==0x04200002u&&word(p+0x16d4)==0x08001000u&&
           front_recoil_pair_flags(m,p,0x1248,half(p+0x3ac),mirror);
    /* The player can enter either lateral dodge before the second
     * target consumes Give07. Phase zero selects the direction and
     * phase one runs the step. Keep the original skill/power pair. */
    const int sidestep=(move&~0x01010000u)==0x02000600u;
    const int retained=sidestep&&((power==4&&skill==10)||(power==3&&!skill));
    /* 20A7B8 -> 20A7EC. With no active timer, each normal Square
     * adds five to the actor it actually hits. A later punch can reach
     * the second twin for the first time or hit a newly bound swing. */
    if(action==0x11500u||action==0x11600u){
        const unsigned flags=half(p+0x3ac);
        if(rank!=5||(!punch&&!retained)||word(p+0x16ec)||
           !(first_pair||(power==4&&skill==10))||
           word(p+0x16d0)!=0x04200002u||word(p+0x16d4)!=0x08001400u||
           (flags!=0x800&&flags!=0x880))return 0;
        if(action==0x11600u)
            return gh_twin_combo_sample(m,p,stamp,0)&&m->flags==mirror&&
              m->sequence_offset==word(m->b.resource+(stamp?0x138:0x1b24)+8);
        unsigned variant=0;
        const gh_em27_short_attack *swing=gh_twin_short_pair(m,&variant);
        return swing&&variant==1&&
            arena_motion_sample_pair(m,p,swing->row,swing->row+8,10,mirror,swing->intervals,flags);
    }
    /* A published power-four Give07 survives the transition to the next
     * player skill. The sampled get-up still carries the grounded bit. */
    if(action==0x10d01u)
        return rank==5&&power==4&&(punch||retained)&&
          !word(p+0x16ec)&&word(p+0x16d0)==0x04200002u&&word(p+0x16d4)==0x08001000u&&
          half(p+0x3ac)==0x208&&m->flags==mirror&&m->blend_frames==10&&
          gh_twin_rise_contact(m,p,word(p+0x16d0));
    /* A front recoil can choose 0A00 or 6900 before punch two.
     * A guard alone does not imply the 26ECD0 timer is active. */
    if(!first_pair)return 0;
    if(action==0x01010a00u)
        return rank==5&&punch&&word(p+0x16d0)==0x04200002u&&
            word(p+0x16d4)==0x08001000u&&!word(p+0x16ec)&&gh_twin_rear_evade_sample(m,p);
    if(action==0x01016900u&&!word(p+0x16ec))
        return rank==5&&punch&&word(p+0x16d0)==0x04202402u&&word(p+0x16d4)==0x08001000u&&
            isfinite(number(p+0x173c))&&isfinite(number(p+0x600))&&
            arena_motion_sample_flags(m,p,0x1b80,3,mirror,0,0);
    if((int32_t)word(p+0x16ec)<=0||word(p+0x16e8))return 0;
    if(action==0x14b00u)
        return word(p+0x16d0)==0x04200802u&&word(p+0x16d4)==0x08001400u&&
            m->sequence_time<26&&arena_motion_sample_pair(m,p,0x1b4c,rank==5?0x1b54:0x1b50,10,mirror,2,0);
    return action==0x01016900u&&word(p+0x16d0)==0x04202c02u&&word(p+0x16d4)==0x08001000u&&
        isfinite(number(p+0x173c))&&isfinite(number(p+0x600))&&
        arena_motion_sample_flags(m,p,0x1b80,3,mirror,0,0);
}

/* EM14/15 share 43A688/68C -> 23B084. 23B3E4 sets phase 2 only
 * after both timers expire, before the next Move binds 1B88. */
static int registered_boss_guard_take(const gh_enemy_actor *enemy,
 const gh_hitarea_object *body,const gh_title_player_view *player,unsigned rank)
{
 const gh_enemy_entry *entry=&enemy->entry;const uint8_t *p=entry->object.view.bytes;
 const gh_actor_motion *m=&enemy->motion.motion;const gh_object_view *r=&entry->resource;
 const float gate=number(p+0x173c),delay=number(p+0x600);
 const int exit=p[0x2f6]==2;
 /* 20B128 shares the same 1B80 guard on both sides of the timer.
  * 20B168 takes the extra rank-three-or-higher roll only if positive. */
 return (exit?(rank==1||rank==2):(p[0x2f6]==1&&rank>=3&&rank<=5))&&
    p[0x2f7]<=1&&(exit?word(p+0x16d0)==0x04202402u:
        gh_twin_recovery_flags(m,p,word(p+0x16d0),0x04202402u))&&
    word(p+0x16d4)==0x08001000u&&!half(p+0x3ac)&&
    isfinite(gate)&&isfinite(delay)&&(!exit||(gate<=0&&delay<=0))&&
    p[0x17b9]==1&&p[0x17ba]==2&&p[0x17bb]==1&&!p[0x17bc]&&p[0x17bd]==1&&
    (exit?(registered_player_take(enemy,body,player,0x204)&&half(body->bytes+0x44)==100&&
        word(body->bytes+0x4c)==3):gh_enemy_em14_triangle_contact(enemy,player))&&
    gh_enemy_entry_model_has_registered_resource(&entry->initialize.model.model)&&
    owned_reaction_invocation(enemy)&&m->blend_frames==3&&m->flags==(p[0x17c3]?2:0)&&
    r->file_extent>=0x1b88&&m->motion.offset==word(r->bytes+0x1b80)&&
    m->sequence_offset==word(r->bytes+0x1b84);
}

int gh_enemy_em14_triangle_contact(const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
    if(!enemy)return 0;
    const gh_hitarea_object *body=&enemy->hitareas.units[0];
    const uint8_t *p=enemy->entry.object.view.bytes;
    const int heat=p&&enemy->entry.object.view.size>0x17c3&&word(p+0x2f4)==0x0701&&
        gh_twin_heat_fall_damage(p);
    return registered_player_take_mode(enemy,body,player,0x204,heat)&&half(body->bytes+0x46)==0x12&&
        half(body->bytes+0x44)==10&&word(body->bytes+0x4c)==12&&
        (!heat||(r103_boss_player_strike_target(enemy,p)&&owned_reaction_invocation(enemy)&&
         gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model)&&
         (word(p+0x17b4)==24?gh_twin_heat_impact(&enemy->motion.motion,p):
          p[0x17c3]<=1&&enemy->motion.motion.flags==2*p[0x17c3]&&enemy->motion.motion.blend_frames==5&&
          gh_actor_motion_twin_contact_sample(&enemy->motion.motion,p,p[0x17c3]?0x5e8:0x5e0,1))));
}

/* 21FD50 selects EM14 row 1B24. The twins' 21F658 attacks share
 * the same Take packet but require the overlapping SEQ masks at +41C. */
static int registered_twin_amplified_take(const gh_enemy_actor *enemy,
    const gh_hitarea_object *body,const gh_title_player_view *player,unsigned rank)
{
    const gh_enemy_entry *entry=&enemy->entry;
    const gh_object_view *r=&entry->resource;
    const uint8_t *p=entry->object.view.bytes;
    const gh_actor_motion *m=&enemy->motion.motion;
    const unsigned stamp=half(p+0x640);
    /* 230CC4 selects the SEQ when opening the move. A later rank
     * change at 20A4E8 selects the Heat gain but keeps that SEQ.
     * 28FCB0 scales the doubled 24 to 36 in mode one. */
    const int valid_rank=rank>=2&&rank<=5;
    const int heated=valid_rank&&p[0x622]==1&&body->state->heat[0x10]==1;
    /* The ordinary thrust can be interrupted before activation at frame
     * 23. The Give pass latches 5FC and clears 400 on the first hit. */
    /* Variant one can still be tracking. The activation pass in
     * 230EB0..230EC8 publishes the Give before latching +5FC. */
    const int paired=half(p+0x2f4)==0x1700&&p[0x2f6]==1&&p[0x2f7]<=1;
    /* Heat does not advance a completed sample across the Give edge.
     * EM15 can retain variant0/latch0 with the next cursor already24. */
    const int heat_opening=heated&&rank==5&&stamp==1&&word(p+0x2f4)==0x11700u&&
        half(p+0x3ac)==0x900&&gh_twin_fast_thrust_sample(m,p);
    const int opening=(!heated||heat_opening)&&valid_rank&&paired&&!word(p+0x5fc)&&
        m->sequence_time<23&&word(p+0x16d4)==0x08001400u;
    /* 230EB0 publishes the thrust before 230EC8 latches 5FC.
     * Phase one can still have variant zero after the first contact. */
    const int live_thrust=word(p+0x2f4)==0x11700u&&word(p+0x5fc)==1&&
        (half(p+0x3ac)&3u)&&m->sequence_time>=23;
    const int engaged=!opening&&valid_rank&&(word(p+0x2f4)==0x01011700u||live_thrust||
        (heated&&word(p+0x2f4)==0x11700u));
    const int thrust=opening||engaged;
    if(thrust&&(!r->file_extent_known||r->file_extent>r->size))return 0;
    /* The owned call and gh_twin_amplified_thrust check the actual
     * 1B40 pair, including a fast SEQ retained after Heat expires. */
    /* Heat preserves the already issued EM14 combo between punches.
     * Its fast SEQ, completed sample and first-Give latch remain owned. */
    const int combo=(!heated||gh_twin_heat_combo_sample(m,p))&&stamp<2&&word(p+0x2f4)==0x11600;
    /* 2233D0 clears the opening 400 bit after the first contact. The
     * emitted 1B24 C1 remains active for the later SEQ100 intervals. */
    const int latched=combo&&!stamp&&word(p+0x5fc)==1;
    /* 260B30 publishes the enemy Give when SEQ1/2 opens. A heated
     * interruption in the earlier SEQ100 window can precede it. */
    const int strike=(half(p+0x3ac)&3u)!=0;
    /* 223418 latches the first active sample of the 1B24 combo.
     * 5FC stays set between punches even after the Give closes. */
    if(combo&&!stamp&&strike&&!latched)return 0;
    /* The outgoing Give can already be active on the 144 jab (SEQ1)
     * or 1AC swing (SEQ2). Check the issued C1 and its interval below. */
    unsigned variant=0;
    const gh_em27_short_attack *swing=strike&&!thrust&&word(p+0x2f4)==0x11500u?
        gh_twin_short_pair(m,&variant):NULL;
    const int normal_give=swing&&!variant&&((swing->row==0x144&&half(p+0x3ac)==0x941)||
        (swing->row==0x1ac&&half(p+0x3ac)==0x902))&&
        (word(p+0x16d0)&0x100000u);
    /* The outgoing Give can lower PL00's rank before the reciprocal
     * Take. 21F658 already bound the fast SEQ. Check its actual speed
     * here and its complete interval mask in the attack window below. */
    const int fast_give=swing&&variant;
    /* 2C7FD0 applies speed on [start,end). On 1AC the last Give
     * at 29 is already back at unit speed. A normal SEQ cannot own
     * an accelerated sample even if the two Give intervals agree. */
    if(swing){
        const unsigned end=swing->row==0x1ac?29:swing->frames;
        if(fast_give&&m->sequence_time<end){
            if(!gh_twin_fast_span(m,end)||memcmp(p+0x440,&m->step_dt,4))return 0;
        }else if(word(p+0x440)!=0x3f800000u||(fast_give&&m->step_dt!=1))return 0;
    }
    const int active_give=strike&&(latched||(swing&&(heated||normal_give||fast_give)));
    if(!(gh_twin_recovery_flags(m,p,word(p+0x16d0)&~(combo&&stamp?0x100000u:0u),
            engaged||active_give?0x04300002u:0x04200002u)&&
        word(p+0x16d4)==(engaged||latched||(combo&&stamp)?0x08001000u:0x08001400u)&&
        p[0x17b9]==1&&p[0x17ba]==2&&p[0x17bb]==1&&!p[0x17bc]&&p[0x17bd]==1&&
        body==&enemy->hitareas.units[0]&&
        (heated?(registered_player_take_mode(enemy,body,player,0x204,1)&&half(body->bytes+0x46)==0x12&&
         half(body->bytes+0x44)==10&&word(body->bytes+0x4c)==12):gh_enemy_em14_triangle_contact(enemy,player))&&
        gh_enemy_entry_model_has_registered_resource(&entry->initialize.model.model)&&
        owned_reaction_invocation(enemy)&&m->blend_frames==(thrust?3u:10u)&&m->flags==(p[0x17c3]?2:0)))return 0;
    if(thrust||(rank>=2&&rank<=5&&word(p+0x2f4)==0x00011500u))
        return stamp<2&&word(p+0x564)==0x214u+stamp&&entry->initialize.model.occurrence==3u+stamp&&
            p[0x17c3]<=1&&!word(p+0x6ec)&&!gh_enemy_timers_weapon_kind(&enemy->timers)&&
            (thrust?gh_twin_amplified_thrust(m,p):
             /* Activating Heat does not rebind a normal-speed 21F658
              * already in progress. Validate its actual row and sample. */
             gh_actor_motion_twin_attack_window(m,p,rank==5||heated||fast_give,1)||
             (heated&&gh_actor_motion_twin_attack_sample(m,p)));
    /* The rank at 20A4E8 determines Heat only. 21FD50 already issued
     * its SEQ before the player's rank could change. Validate the
     * retained pair and the mask sampled from that exact SEQ. */
    return combo&&rank>=1&&rank<=5&&word(p+0x564)==0x214u+stamp&&
        entry->initialize.model.occurrence==3u+stamp&&p[0x17c3]<=1&&!word(p+0x6ec)&&
        !gh_enemy_timers_weapon_kind(&enemy->timers)&&gh_twin_amplified_combo(m,p,stamp);
}

enum { EM0A_COUNTER_START=15, EM0A_COUNTER_SOUND=42, EM0A_COUNTER_FINISH };

/*20D140 may choose274238 before an ordinary own-MD2 attack has
 * reached its100 interval. Preserve its actual complete eight-row choice;
 * no new choice, sample mask, HP debit, or MT draw is manufactured here. */
static int r103_md2_melee_square_counter(const gh_enemy_actor *enemy, const gh_title_player_view *player,
                                         int refunded)
{
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = enemy->entry.object.view.bytes;
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  if (!registered_r103_md2_take_owner(enemy, body, player) || !square_combo_packet(body) ||
      word(p + 0x2f4) != (refunded ? 0x01006900u : 0x11500u) || word(p + 0x16d0) != 0x04200002u ||
      word(p + 0x16d4) != 0x08000400u || p[0x17c3] > 1 || m->flags != 2u * p[0x17c3] ||
      (half(p + 0x3ac) & 0x12cu) || !isfinite(m->sequence_time) || m->sequence_time < 0 ||
      m->sequence_time >= m->motion.frames || !isfinite(number(p + 0x760)))
    return 0;
  const unsigned before = word(p + 0x17ac), power = word(body->bytes + 0x4c);
  if (!before || before > half(p + 0x548) || word(p + 0x17b4) != power ||
      half(p + 0x54a) != (refunded         ? before
                          : before > power ? before - power
                                           : 0u))
    return 0;
  for (unsigned i = 0; i < 8; i++) {
    const gh_md2_attack_track *track = &gh_md2_attacks[i];
    if (m->motion.frames == track->frames &&
        arena_motion_sample_flags(m, p, track->row, 10, m->flags, track->intervals, half(p + 0x3ac)))
      return 1;
  }
  return 0;
}
int gh_enemy_r103_md2_melee_counter_sound_request(const gh_actor_model *model,
                                                  const gh_motion_sound_request *q)
{
  if (!model || !model->enemy_entry || !q || model->counter_sound_request != q || q->model != model ||
      q->actor != &model->enemy_entry->object.view || q->bank || q->program != 0x7c || q->part ||
      q->other_actor || q->argument7 || q->argument8 || q->sequence_owner || q->sequence_record_index ||
      q->sequence_surface || memcmp(q->sequence_record, (const uint8_t[12]){0}, 12))
    return 0;
  const gh_enemy_actor *enemy = (const gh_enemy_actor *)(const void *)model->enemy_entry;
  const gh_title_player_view *source = NULL;
  return !gh_hitarea_object_last_hit_actor(&enemy->hitareas.units[0], &source) && source &&
         r103_md2_melee_square_counter(enemy, source, 1);
}

static gh_actor_motion_status em0a_counter_00274238(gh_enemy202_hit_call *call,
    gh_enemy_actor *enemy,uint8_t *p,const gh_title_player_view *player,unsigned effect,
    unsigned rank,uint32_t *frontier)
{
    if((!r103_arena_em0a(enemy,p)&&!r103_boss_player_strike_target(enemy,p)&&
        !(rank<=2&&registered_em0a_recover_take(enemy,p,player,effect)))||!rank||rank>5)
        return stop(frontier,0x274238);
    gh_actor_motion *motion=&enemy->motion.motion;
    gh_game_mt *random=&enemy->entry.b.init->random;
    if(call->phase==EM0A_COUNTER_START){
        /* Original 447130 dispatch for the admitted actors. EM0A uses
         * 27428C, EM14/15 use 274310. Retry sound only after this commit. */
        uint32_t pc;
        gh_actor_motion_status status=gh_enemy_counter_duration_00274238(
            &enemy->entry,rank,&pc);
        if(status)return stop(frontier,status==GH_ACTOR_MOTION_CALLEE?0x274448:pc);
        p[0x2f4]=0;p[0x2f5]=0x69;p[0x2f6]=0;p[0x2f7]=1;
        call->pressure_sound=(gh_motion_sound_request){.model=motion->b.model,
            .actor=&enemy->entry.object.view,.bank=0,.program=0x7c};
        call->phase=EM0A_COUNTER_SOUND;
    }
    if(call->phase==EM0A_COUNTER_SOUND){
        const gh_motion_sound_request *sound=&call->pressure_sound;
        if(!motion->b.sound||sound->actor!=&enemy->entry.object.view||
           sound->model!=motion->b.model||sound->bank||sound->program!=0x7c)
            return stop(frontier,0x2cba48);
        uint32_t handle=0;
        const void *previous=motion->b.model->counter_sound_request;
        if(rank==1&&r103_md2_melee_square_counter(enemy,player,1))
          motion->b.model->counter_sound_request=&call->pressure_sound;
        gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,
            &call->pressure_sound,&handle,frontier);
        motion->b.model->counter_sound_request=previous;
        if(status)return status;
        call->phase=EM0A_COUNTER_FINISH;
    }
    uint32_t draw;
    if(gh_game_mt_next_0030f348(random,&draw))return stop(frontier,0x31cfe0);
    put(p+0x17c4,UINT32_MAX);put_half(p+0x17c8,0);
    p[0x17bf]=(uint8_t)(draw%3u);
    call->phase=5;
    return GH_ACTOR_MOTION_OK;
}

static int r200_shockwave_receiver(const gh_enemy_actor *enemy,const uint8_t *p)
{
    const unsigned stamp=half(p+0x640);
    return enemy->entry.b.work&&
        gh_enemy201_is_r200_entry(&enemy->entry.request,enemy->entry.b.work->room)&&
        stamp==0&&enemy->entry.request.dependency_kind==0x21a&&!p[0x1650]&&word(p+0x214)==0x4479c8;
}

/* 20A178 Give27 uses the projectile as the damage source. Its unscaled
 * VT+AC call, heat gain, and recovery enter 20CA90's 01/03 state. */
static int r100_stamp10_roulette_receiver(const gh_enemy_actor *enemy,const uint8_t *actor)
{
    return r100_west_em00(enemy,actor)&&half(actor+0x640)==10&&half(actor+0x2fe)==0x202;
}

/* Same original Give27 service for registered cEm00 receivers. Authenticate
 * the retained Take and actual registered runtime OM3BE/subtype2C producer;
 * neither room placement nor the receiver's current action selects damage. */
static int registered_shockwave_ledger(const gh_enemy_entry *entry,const gh_hitarea_object *body,
 const gh_title_player_view *required_shooter)
{
 const gh_actor_model *receiver=&entry->initialize.model.model;
 const gh_title_player_view *source=NULL;gh_title_player_view *actor=NULL;
 if(!gh_enemy_entry_model_is_registered(receiver)||!entry->b.init||!entry->b.work||
    !body->bytes||body->size<0x64||body->fallback||body->group!=2||
    body->state!=entry->b.init||gh_hitarea_object_actor(body,&actor)||actor!=&entry->object.view||
    half(body->bytes+0x46)!=0x27||word(body->bytes+0x4c)!=80||word(body->bytes+0x60)!=3||
    word(body->bytes+0x40)!=UINT32_MAX||half(body->bytes+0x44)||
    gh_hitarea_object_last_hit_actor(body,&source)||!source||!source->bytes||source->size!=0x630||
    source->original_vtable214!=0x4290c8||word(source->bytes+0x214)!=0x4290c8||
    half(source->bytes+0x2fe)!=0x3be||word(source->bytes+0x610)!=0x2c)return 0;
 const gh_room_pools *pools=entry->b.pools;
 if(!pools||!pools->initialized||!pools->objects||pools->object_slots>pools->object_capacity)return 0;
 for(size_t i=0;i<pools->object_slots;i++){
  const gh_room_object_binding *binding=pools->objects+i;
  if(binding->kind!=GH_ROOM_OBJECT_OM||!binding->object||!binding->owner)continue;
  const gh_om_object *object=binding->object;
  if(source!=&object->view)continue;
  const gh_om_factory *factory=binding->owner;
  if(!object->runtime_created||object->runtime_kind!=0x3be||object->runtime_resource_id!=0xffff||
     object->source.bytes||!object->registered||object->handle!=binding->handle||!object->initialization||
     factory->bindings.work!=entry->b.work||factory->bindings.pools!=pools)return 0;
  const gh_om3be_state *state=(const gh_om3be_state *)object->initialization;
  const gh_om_initializer_bindings *b=state->common.bindings;
  gh_actor_model *model=NULL;gh_title_player_view *producer=NULL;
  return b&&b==factory->bindings.initializer&&b->work==entry->b.work&&b->init==entry->b.init&&
     state->common.object==object&&state->stage==9&&state->shooter&&state->shooter==b->player&&
     (!required_shooter||state->shooter==required_shooter)&&
     state->shooter->bytes&&state->shooter->size>=0x15f8&&
     state->shooter->original_vtable214==0x41d220&&word(state->shooter->bytes+0x214)==0x41d220&&
     half(state->shooter->bytes+0x2fe)==0x100&&
     !gh_om_factory_model_at(factory,object->handle,&model)&&model==&state->common.model&&
     model->work==entry->b.work&&model->pools==pools&&model->root.bytes==source->bytes&&
     model->root.alias_f0==source->alias_f0&&
     state->attack_created&&state->attack.bytes&&state->attack.size==0x60&&
     !state->attack.fallback&&state->attack.group==1&&state->attack.state==entry->b.init&&
     !gh_hitarea_object_actor(&state->attack,&producer)&&producer==source&&
     half(state->attack.bytes+0x46)==0x27&&word(state->attack.bytes+0x4c)==80&&
     word(state->attack.bytes+0x40)==UINT32_MAX&&!half(state->attack.bytes+0x44);
 }
 return 0;
}

int gh_enemy_registered_roulette_shockwave_take(const gh_enemy_actor *enemy)
{
    return enemy&&enemy->hitareas.created[0]&&
        registered_shockwave_ledger(&enemy->entry,&enemy->hitareas.units[0],NULL);
}

int gh_enemy_transform_shockwave_take(const gh_enemy_entry *entry,const gh_hitarea_object *body,
    const gh_title_player_view *player)
{
    return entry&&body&&player&&gh_enemy_entry_has_registered_transform_resource(entry)&&
        registered_shockwave_ledger(entry,body,player);
}

static gh_actor_motion_status apply_roulette_shockwave(gh_enemy202_hit_call *,
    const gh_enemy_entry *,uint32_t,unsigned,uint32_t *);

static gh_actor_motion_status roulette_shockwave_hit(gh_enemy202_hit_call *call,
    gh_enemy_actor *enemy, const gh_title_player_view *source, unsigned rank,
    uint32_t *frontier)
{
    uint8_t *p=enemy->entry.object.view.bytes;
    const gh_hitarea_object *body=&enemy->hitareas.units[0];
    const uint32_t dependency=word(p+0x564);
    const uint32_t power=word(body->bytes+0x4c);
    if (!source || !source->bytes || source->size!=0x630 ||
        source->original_vtable214!=0x4290c8 || word(source->bytes+0x214)!=0x4290c8 ||
        half(source->bytes+0x2fe)!=0x3be || word(source->bytes+0x610)!=0x2c ||
        enemy->entry.request.dependency_kind!=dependency || !enemy->entry.b.work ||
        word(p+0x214)!=0x4479c8 || power!=80 || !rank || rank>5)
        return stop(frontier,0x20a178);
    const int arena=(dependency==0x214||dependency==0x215)&&p[0x1650]==15&&
        gh_enemy204_is_r103_entry(&enemy->entry.request,enemy->entry.b.work->room);
    const unsigned move=half(p+0x2f4);
    const int charge_recovery=move==0x1a00&&p[0x2f6]==5&&!p[0x2f7];
    /* 20A178 takes the same projectile hit for either authored turn side. */
    const int turn=move==0x0800&&p[0x2f6]==1&&p[0x2f7]<=1;
    const int em03=r104_em03_damage_receiver(enemy,p)&&(call->phase||
        ((charge_recovery||turn)&&rank==1));
    const int r200=r200_shockwave_receiver(enemy,p)&&(call->phase||
        (move==0x0700&&p[0x2f6]==1&&p[0x2f7]==1));
    const int west_stamp10=r100_stamp10_roulette_receiver(enemy,p)&&(call->phase||
        (move==0x0700&&p[0x2f6]==1&&p[0x2f7]==1&&rank==5));
    if(!arena&&!em03&&!r200&&!west_stamp10&&!gh_enemy_registered_roulette_shockwave_take(enemy))
        return stop(frontier,0x20a178);
    return apply_roulette_shockwave(call,&enemy->entry,power,rank,frontier);
}

/* 20A5DC passes the OM3BE itself to 28FB88. It is not the shooter, so
 * PL00 scaling is inapplicable. Give27 selects 0301 before counter probes. */
static gh_actor_motion_status apply_roulette_shockwave(gh_enemy202_hit_call *call,
    const gh_enemy_entry *entry,uint32_t power,unsigned rank,uint32_t *frontier)
{
    uint8_t *p=entry->object.view.bytes;
    if (call->phase==0) {
        const float drain=number(p+0x770), cooldown=number(p+0x54c);
        const float block=number(p+0x1740), armor=number(p+0x1734);
        const uint16_t hp=half(p+0x54a);
        if (!isfinite(drain)||drain>0||!isfinite(cooldown)||!isfinite(block)||
            !isfinite(armor)||hp>=0x8000)
            return stop(frontier,0x20a178);
        uint16_t flags=half(p+0x3ac);
        if (half(p+0x17ca)) flags&=(uint16_t)~0x100u;
        if ((word(p+0x16d0)&0x40000u)||block>0||armor>0) {
            flags|=0x100u;
            put(p+0x16d4,word(p+0x16d4)|0x8000u);
        }
        put_half(p+0x3ac,flags);
        put_half(p+0x17ca,10);
        call->effect=0x27;
        call->phase=1;
    }
    if (call->phase==1) {
        if (half(p+0x54a)) {
            gh_actor_motion_status status=gain_heat_002a9978(&entry->b,3.0f,frontier);
            if (status) return status;
        }
        call->phase=2;
    }
    if (call->phase==2) {
        uint16_t hp=half(p+0x54a);
        if ((half(p+0x3ac)&0x100u)&&hp) {
            gh_actor_motion_status status=gain_heat_002a9978(&entry->b,rank==5?1.0f:4.0f,frontier);
            if (status) return status;
        }
        if (half(p+0x3ac)&0x100u) put(p+0x16d0,word(p+0x16d0)&~0x800000u);
        put(p+0x17ac,hp);
        put_half(p+0x54a,hp>power?(uint16_t)(hp-power):0);
        put(p+0x17a4,word(p+0x17a4)+power);
        put(p+0x17a8,word(p+0x17a8)+power);
        put(p+0x17b4,power);
        put(p+0x1940,0xbd4ccccd);
        put(p+0x54c,0x41700000);
        put(p+0x16dc,0);
        call->phase=3;
    }
    if (call->phase==3) {
        if (word(p+0x17ac)&&((p[0x17bd]==1&&rank>=3)||(p[0x17bd]==2&&rank>=2))) {
            const uint32_t points=word(p+0x16e8)+((int32_t)word(p+0x16ec)<1?20u:0u);
            if ((int32_t)points>200) return stop(frontier,0x26ecd0);
            put(p+0x16e8,points);
        }
        p[0x2f4]=1;
        p[0x2f5]=3;
        p[0x2f6]=p[0x2f7]=0;
        call->reacted=1;
        call->phase=5;
    }
    return GH_ACTOR_MOTION_OK;
}

#ifdef GH_NATIVE_STARTUP_QA
static void trace_counter_cue_complete(const gh_enemy_actor *enemy,unsigned cleared)
{
    const uint8_t *p=enemy->entry.object.view.bytes;
    if(gh_enemy_entry_model_is_default_counter(enemy->motion.motion.b.model))
        fprintf(stderr,"QA_REGISTERED_COUNTER_CUE_COMPLETE {\"tick\":%u,\"stamp\":%u,"
            "\"dependency\":%u,\"hp\":%u,\"saved_hp\":%u,\"state\":%u,\"timer_bits\":%u,"
            "\"counter_count\":%u,\"rng_index\":%u,\"rng_block_word\":%u,\"cue_request_cleared\":%u}\n",
            word((const uint8_t *)enemy->entry.b.work+0x210),half(p+0x640),word(p+0x564),
            half(p+0x54a),word(p+0x17ac),word(p+0x2f4),word(p+0x173c),p[0x17bf],
            enemy->entry.b.init->random.index,enemy->entry.b.init->random.words[0],cleared);
}
#endif

static gh_actor_motion_status finish_west_counter(gh_enemy202_hit_call *call,
    gh_enemy_actor *enemy,uint32_t *frontier)
{
    uint8_t *p=enemy->entry.object.view.bytes;
    if(call->phase==WEST_COUNTER_SOUND){
        const gh_actor_motion_status status=enemy_receive_sound(call,enemy,0,0x7c,frontier);
        if(status)return status;
        put_half(p+0x17c8,0);
        put(p+0x17c4,UINT32_MAX);
        call->phase=WEST_COUNTER_RESET;
    }
    uint32_t reset;
    if(gh_game_mt_next_0030f348(&enemy->entry.b.init->random,&reset))
        return stop(frontier,0x31cfe0);
    p[0x17bf]=(uint8_t)(reset%3u);
#ifdef GH_NATIVE_STARTUP_QA
    trace_counter_cue_complete(enemy,call->pressure_sound.model==NULL);
#endif
    call->phase=5;
    return GH_ACTOR_MOTION_OK;
}

/* The registered22C recoil remains the source through D140's6900 cue. */
static int r803_front_native_retake_source(const gh_actor_model *model)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  return m && m->b.model == model && gh_r803_em2c_take19_binding(&m->b) && model->root.bytes[0x17c3] == 1 &&
         !m->start_frame_bits && m->blend_frames == 2 && m->flags == 2 &&
         gh_actor_motion_matches_enemy_call(model->enemy_entry, m, 2, 1, 0) &&
         (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1248) ||
          gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1250));
}
typedef enum {
  COUNTER_ORDINARY,
  COUNTER_TRANSFORM,
  COUNTER_BOSS_FRONT,
  COUNTER_MD2_FRONT,
  COUNTER_EM27_GUARD,
  COUNTER_R803_FRONT
} counter_domain;

/* 24C62C selects 1238/1240 for the twins. 24C658 chooses one of three
 * MD2 rows. The completed clip survives the next 1500 selection and the
 * suspended 6900 cue. Authenticate that invocation on entry and retry. */
static int arena_front_counter_clip(const gh_enemy_actor *enemy,counter_domain domain)
{
    const gh_enemy_entry *entry=&enemy->entry;
    const gh_actor_motion *m=&enemy->motion.motion;
    const gh_object_view *r=&entry->resource;
    const uint8_t *p=entry->object.view.bytes;
    const int md2=domain==COUNTER_MD2_FRONT;
    if(!(md2?r103_arena_em0a(enemy,p):r103_boss_player_strike_target(enemy,p))||!entry->published||
       !gh_enemy_entry_model_has_registered_resource(&entry->initialize.model.model)||
       !owned_reaction_invocation(enemy))return 0;
    /* 21A538 may already have opened the selected attack. 8CC and the
     * timed 8E4 both have an 8800 interval before SEQ100 begins. */
    if(md2&&half(p+0x3ac)==0x8800){
        const unsigned timed=word(p+0x5f4);
        return timed<=1&&arena_motion_sample(m,p,timed?0x8e4:0x8cc,10,timed?7:5,0x8800);
    }
    /* 24CB20 uses 276468 to mirror the twin's front clip before D140.
     * Keep the MD2 front rows restricted to the observed unmirrored call. */
    const unsigned mirror=p[0x17c3];
    if(mirror>(md2?0u:1u)||m->flags!=2*mirror||m->blend_frames!=2||
       m->step_stage||m->sequence_stage||m->sequence_pending)return 0;
    const size_t last=md2?0x9c0:0x1240;
    if(r->file_extent<last+8)return 0;
    for(size_t row=md2?0x9b0:0x1238;row<=last;row+=8)
        if(m->motion.offset==word(r->bytes+row)&&m->sequence_offset==word(r->bytes+row+4))return 1;
    return 0;
}

/* A selected 1500 still owns its previous front clip. Step one owns
 * the attack itself, with the 260B30 pre-trigger status still set. */
static int arena_counter_state(const uint8_t *p,int md2)
{
    const uint32_t state=word(p+0x2f4),status=word(p+0x16d4);
    const unsigned sequence=half(p+0x3ac);
    if(md2&&state==0x11500u)return sequence==0x8800&&status==0x08000400u;
    return !sequence&&state==(md2?0x1500u:0x10001u)&&status==(md2?0x08000000u:0x08001000u);
}

static int arena_front_counter_take(const gh_enemy_actor *enemy,const gh_hitarea_object *body,
    const gh_title_player_view *player,counter_domain domain)
{
    const uint8_t *p=enemy->entry.object.view.bytes;
    const uint32_t power=word(body->bytes+0x4c);
    const int md2=domain==COUNTER_MD2_FRONT;
    return arena_counter_state(p,md2)&&registered_player_take(enemy,body,player,0x204)&&
        (!md2||(enemy->entry.initialize.model.occurrence==2&&!word(p+0x6ec)&&
            !gh_enemy_timers_held_weapon(&enemy->timers)&&!gh_enemy_timers_room_weapon(&enemy->timers)))&&
        square_combo_packet(body)&&word(p+0x17b4)==power&&word(p+0x17ac)==half(p+0x54a)+power&&
        word(p+0x16d0)==0x04200002u&&
        isfinite(number(p+0x760))&&isfinite(number(p+0x17cc))&&arena_front_counter_clip(enemy,domain);
}

/* 20B1B0 keeps the 39C guard while 274238 resets the variant.
 * The caller revalidates either the live OM363 attachment or its
 * released owner on every entry and on a paused 7C call. */
static int room363_guard_cue(const gh_actor_model *model,unsigned rank)
{
    if((rank!=2&&rank!=3)||!model||!model->motion_owner||!model->root.bytes||model->root.size<=0x17c3)return 0;
    const gh_actor_motion *m=model->motion_owner;
    const uint8_t *p=model->root.bytes;
    if(!gh_registered_em27_room363(model,NULL)&&
       !(model->work&&model->work->room==0x102&&
         gh_registered_exchanged_pickup_owner(model->enemy_entry,m)&&
         p[0x17bc]==2&&p[0x17bd]==2&&!word(p+0x6ec)&&word(p+0x16d4)==0x08000000u&&
         word(p+0x16d0)==0x04202402u&&(number(p+0x173c)>0||(rank==3&&!word(p+0x173c)))))return 0;
    return (word(p+0x2f4)&~0x01010000u)==0x6900u&&word(p+0x17b4)==12&&
        word(p+0x17ac)==half(p+0x54a)&&word(p+0x17ac)<=half(p+0x548)&&
        p[0x17c3]<=1&&registered_reaction_invocation(model->enemy_entry,m,2)&&
        arena_motion_sample_flags(m,p,0x39c,3,2u*p[0x17c3],1,0xc0);
}

static int north_md2_guard(const gh_enemy_entry *entry,unsigned rank)
{
    const uint8_t *p=entry->object.view.bytes;
    const gh_actor_model *model=&entry->initialize.model.model;
    return entry->b.work&&entry->b.work->room==0x101&&
        ((rank==3&&entry->request.entry_number==7&&gh_enemy_entry_model_is_md2_grab_lender(model)&&
          word(p+0x16d0)==0x04202602u)||
         (rank==5&&entry->request.appearance==6&&gh_enemy_entry_model_is_r101_slide_owner(model)&&
          word(p+0x16d0)==0x24202402u))&&word(p+0x16d4)==0x08000000u&&
        !p[0x17bc]&&p[0x17bd]==1;
}

/*23B0C4 owns B74 for the registered MD2. Rank one follows the
 * same20B140 refund and274238 kind1 arm as later guard repeats. */
static int r103_md2_rank1_guard_model(const gh_actor_model *model)
{
  if (!model || !model->motion_owner || !model->enemy_entry)
    return 0;
  const gh_actor_motion *m = model->motion_owner;
  const gh_enemy_entry *e = model->enemy_entry;
  const uint8_t *p = model->root.bytes;
  return p && model->root.size >= 0x17d0 && e->b.work && e->b.work->room == 0x103 &&
         e->request.object_kind == 0x204 && e->request.dependency_kind == 0x20a &&
         !e->request.dependency_flags && e->initialize.model.occurrence == 2 &&
         gh_enemy204_is_r103_entry(&e->request, 0x103) &&
         gh_enemy_entry_model_has_registered_resource(model) && m->b.model == model &&
         model == &e->initialize.model.model && word(p + 0x16d0) == 0x04202402u &&
         word(p + 0x16d4) == 0x08000000u && !p[0x17b9] && !p[0x17ba] && p[0x17bb] == 1 && !p[0x17bc] &&
         p[0x17bd] == 1 && !p[0x17c3] && !word(p + 0x6ec) && m->motion.frames == 24 &&
         isfinite(m->sequence_time) && m->sequence_time >= 0 && m->sequence_time < 24 &&
         owned_reaction_invocation((const gh_enemy_actor *)(const void *)e) &&
         arena_motion_sample(m, p, 0xb74, 3, 0, 0);
}

static gh_actor_motion_status counter_cue_00274238(
    gh_enemy_default_counter_call *call,const gh_enemy_entry *entry,const gh_actor_motion *motion,
    unsigned rank,unsigned kind,counter_domain domain,uint32_t *frontier)
{
    if(!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    if(!call||!entry||!motion||rank<1||rank>5||kind!=1||call->phase>2)
        return stop(frontier,0x274238);
    gh_actor_model *model=motion->b.model;
    if(model!=&entry->initialize.model.model)return stop(frontier,0x274238);
    if(domain==COUNTER_MD2_FRONT&&(north_md2_guard(entry,rank)||
       (rank==1&&r103_md2_rank1_guard_model(model)))){
        if(model->motion_owner!=motion)return stop(frontier,0x274238);
    }else if(domain==COUNTER_BOSS_FRONT||domain==COUNTER_MD2_FRONT){
        const int md2=domain==COUNTER_MD2_FRONT;
        if((rank!=(md2?2u:1u)&&!(md2&&rank==3&&kind==1&&
             (word(entry->object.view.bytes+0x16d0)&0x2000u)))||
           !gh_enemy_entry_model_has_registered_resource(model)||
           !gh_enemy204_is_r103_entry(&entry->request,entry->b.work->room)||
           (md2?entry->request.dependency_kind!=0x20a:entry->request.entry_number>=2)||model->motion_owner!=motion)
            return stop(frontier,0x274238);
    }else if(domain==COUNTER_R803_FRONT){
        if(rank!=1||!r803_front_native_retake_source(model))return stop(frontier,0x274238);
    }else if(domain==COUNTER_TRANSFORM){
        if(model->motion_owner!=motion||motion->b.work!=entry->b.work||
           motion->b.resource!=entry->resource.bytes||motion->b.resource_bytes!=entry->resource.file_extent||
           motion->b.borrowed_resource_owner||motion->b.borrowed_resource_entry||
           motion->b.borrowed_resource_pools||motion->b.borrowed_resource_handle||
           motion->b.borrowed_resource_snapshot_known||!gh_enemy_entry_has_registered_transform_resource(entry))
            return stop(frontier,0x274238);
    }else if(domain==COUNTER_EM27_GUARD){
        if(model->motion_owner!=motion||
           !(room363_guard_cue(model,rank)||((rank==3||rank==5)?(gh_enemy_entry_model_is_r103_balcony(model)||street_exchange_owner(model)):
             (rank<=2&&gh_enemy_entry_model_is_r105_em27(model))||
             (rank==2&&gh_enemy_entry_model_is_r103_balcony(model))))||
           !(word(entry->object.view.bytes+0x16d0)&0x2000u))return stop(frontier,0x274238);
    }else if(domain!=COUNTER_ORDINARY||!ordinary_counter_model(model))
        return stop(frontier,0x274238);
    const gh_object_view *resource=&entry->resource;
    if(!call->owner){
        if(call->phase)return stop(frontier,0x274238);
        call->owner=entry;
        call->rank=rank;
        call->motion=motion;
        call->work=entry->b.work;
        call->sound_consumer=motion->b.sound;
        call->sound_context=motion->b.sound_context;
        call->resource=*resource;
        call->actor_bytes=entry->object.view.bytes;
        call->actor_size=entry->object.view.size;
        call->handle=entry->handle;
    }
    const gh_object_view *saved=&call->resource;
    if(call->owner!=entry||call->rank!=rank||call->motion!=motion||call->work!=entry->b.work||
       call->actor_bytes!=entry->object.view.bytes||call->actor_size!=entry->object.view.size||
       call->handle!=entry->handle||saved->bytes!=resource->bytes||saved->size!=resource->size||
       saved->kind!=resource->kind||saved->file_extent!=resource->file_extent||
       saved->file_extent_known!=resource->file_extent_known||
       saved->source.owner!=resource->source.owner||
       saved->source.owner_identity!=resource->source.owner_identity||
       saved->source.generation!=resource->source.generation||
       saved->source.bytes!=resource->source.bytes||saved->source.size!=resource->source.size||
       saved->source.kind!=resource->source.kind||
       (saved->source.owner&&gh_game_objects_validate_source(saved->source.owner,
          &saved->source,saved->bytes,saved->file_extent))||
       (call->sound.model&&(call->sound.model!=model||call->sound.actor!=&entry->object.view||
          call->sound_consumer!=motion->b.sound||call->sound_context!=motion->b.sound_context)))
        return stop(frontier,0x274238);
    uint8_t *p=entry->object.view.bytes;
    if(!call->phase){
        gh_actor_motion_status status=gh_enemy_counter_duration_00274238(entry,rank,frontier);
        if(status)return status;
        p[0x2f4]=p[0x2f6]=0;
        p[0x2f5]=0x69;
        p[0x2f7]=1;
        call->phase=1;
    }
    if(call->phase==1){
        if(!motion->b.sound)return stop(frontier,0x2cba48);
        if(!call->sound.model){
            call->sound_consumer=motion->b.sound;
            call->sound_context=motion->b.sound_context;
            call->sound=(gh_motion_sound_request){.model=model,
                .actor=&entry->object.view,.bank=0,.program=0x7c};
        }
        uint32_t handle=0;
        /* Original274238 has no new task or motion owner. Publish only
         * this synchronous nativeMD1 CORE7C callback as its live witness. */
        const void *previous = model->counter_sound_request;
        if (gh_r700_em0d25_owner(&motion->b) || gh_r700_em24_recovery_binding(&motion->b) ||
            (domain==COUNTER_MD2_FRONT&&rank==1&&r103_md2_rank1_guard_model(model)))
          model->counter_sound_request = &call->sound;
        const gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,
            &call->sound,&handle,frontier);
        model->counter_sound_request=previous;
        if(status)return status;
        call->sound=(gh_motion_sound_request){0};
        call->phase=2;
    }
    return GH_ACTOR_MOTION_OK;
}

int gh_enemy_r700_md1_counter_sound_request(const gh_actor_model *model, const gh_motion_sound_request *q)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || !q || model->counter_sound_request != q ||
      !(gh_r700_em0d25_owner(&m->b) || gh_r700_em24_recovery_binding(&m->b)) || m->b.model != model ||
      model != &e->initialize.model.model || model->root.bytes != e->object.view.bytes ||
      q->model != model || q->actor != &e->object.view || q->bank || q->program != 0x7c || q->other_actor ||
      q->part || q->argument7 || q->argument8 || q->sequence_owner || q->sequence_record_index ||
      q->sequence_surface || memcmp(q->sequence_record, (const uint8_t[12]){0}, 12))
    return 0;
  const uint8_t *p = model->root.bytes;
  const unsigned before = word(p + 0x17ac), power = word(p + 0x17b4);
  return word(p + 0x2f4) == 0x01006900u && p[0x17bb] == 1 && before && before <= half(p + 0x548) &&
         half(p + 0x54a) == before && (power == 10 || power == 20) && word(p + 0x17a4) >= power &&
         word(p + 0x17a8) >= power;
}

gh_actor_motion_status gh_enemy_default_counter_00274238(
    gh_enemy_default_counter_call *call,gh_enemy_entry *entry,gh_actor_motion *motion,unsigned rank,
    unsigned kind,uint32_t *frontier)
{
    return counter_cue_00274238(call,entry,motion,rank,kind,COUNTER_ORDINARY,frontier);
}

/* 20B1B8 and 20D350 both clear the cue and reset the counter after
 * 274238 returns. A suspended cue must not consume this draw. */
static gh_actor_motion_status finish_kind_one_counter(gh_enemy202_hit_call *call,
    const gh_enemy_entry *entry,unsigned rank,counter_domain domain,uint32_t *frontier)
{
    const gh_actor_motion *motion=entry->initialize.model.model.motion_owner;
    if(domain==COUNTER_ORDINARY&&(room363_guard_cue(&entry->initialize.model.model,rank)||
       gh_enemy_entry_model_is_r105_em27(&entry->initialize.model.model)||
       gh_enemy_entry_model_is_r103_balcony(&entry->initialize.model.model)||
       ((rank==3||rank==5)&&street_exchange_owner(&entry->initialize.model.model))))
        domain=COUNTER_EM27_GUARD;
    gh_actor_motion_status status=counter_cue_00274238(&call->counter,entry,motion,rank,1,domain,frontier);
    if(status)return status;
    uint8_t *p=entry->object.view.bytes;
    put_half(p+0x17c8,0);
    put(p+0x17c4,UINT32_MAX);
    uint32_t reset;
    if(gh_game_mt_next_0030f348(&entry->b.init->random,&reset))return stop(frontier,0x31cfe0);
    p[0x17bf]=(uint8_t)(reset%3u);
    call->phase=5;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status finish_transform_d140_counter(gh_enemy202_hit_call *call,
    const gh_enemy_entry *entry,unsigned rank,uint32_t *frontier)
{
    return finish_kind_one_counter(call,entry,rank,COUNTER_TRANSFORM,frontier);
}

/* 430E3C and 430E5C map Give07 and Give12 to 20B05C. After
 * 23AFD8 sets 2000, 274258 skips the duration draw on re-entry. */
enum { MD2_GUARD_CUE = 56, ORDINARY_GUARD_CUE = 57 };
static int arena_md2_guard_take(const gh_enemy_actor *enemy,const gh_hitarea_object *body,
    const gh_title_player_view *player,unsigned rank,int resumed)
{
    const gh_actor_motion *m=&enemy->motion.motion;
    const uint8_t *p=enemy->entry.object.view.bytes;
    const uint32_t power=word(body->bytes+0x4c);
    const int triangle=half(body->bytes+0x46)==0x12;
    /* A rank-three kick can meet B74 before or after the first
     * guard. 20AF18 tests behavior 2000 on either variant. */
    const uint32_t action=word(p+0x2f4);
    const int guard=triangle?(action==0x16900u||(rank==3&&action==0x1016900u)):action==0x1016900u;
    const int first_square=rank==1&&!triangle&&r103_md2_rank1_guard_model(m->b.model)&&
      (resumed?action==0x01006900u:(action==0x16900u||action==0x1016900u));
    const int north=triangle&&north_md2_guard(&enemy->entry,rank)&&
        (action==(resumed?0x1006900u:0x1016900u)||(!resumed&&rank==5&&action==0x16900u))&&
        registered_md2_player_contact(enemy,body,player)&&
        owned_reaction_invocation(enemy)&&arena_motion_sample(m,p,0xb74,3,0,0);
    return (first_square || north ||
            ((rank == 2 || (rank == 3 && triangle)) && (resumed ? action == 0x1006900u : guard))) &&
           (north || word(p + 0x16d0) == 0x04202402u) && word(p + 0x16d4) == 0x08000000u &&
           !half(p + 0x3ac) && !p[0x17c3] && isfinite(number(p + 0x173c)) &&
           (!resumed || number(p + 0x173c) > 0 || ((rank == 3 || north) && !word(p + 0x173c))) &&
           (north || registered_r103_md2_take_owner(enemy, body, player)) &&
           (triangle ? (power == 12 && half(body->bytes + 0x44) == 10) : square_combo_packet(body)) &&
           word(p + 0x17b4) == power && (half(p + 0x54a) || first_square) &&
           (first_square ? (!word(p + 0x17ac)
                                ? 0
                                : half(p + 0x54a) == (resumed                    ? word(p + 0x17ac)
                                                      : word(p + 0x17ac) > power ? word(p + 0x17ac) - power
                                                                                 : 0u))
                         : word(p + 0x17ac) == half(p + 0x54a) + (resumed ? 0u : power)) &&
           word(p + 0x17ac) <= half(p + 0x548) && !m->flags && m->blend_frames == 3 && !m->step_stage &&
           !m->sequence_stage && !m->sequence_pending && m->b.resource_bytes >= 0xb7c &&
           m->motion.offset == word(m->b.resource + 0xb74) &&
           m->sequence_offset == word(m->b.resource + 0xb78);
}

int gh_enemy_r103_md2_guard_sound_request(const gh_actor_model *model, const gh_motion_sound_request *q)
{
  if (!model || !q || model->counter_sound_request != q || !r103_md2_rank1_guard_model(model) ||
      q->model != model || q->actor != &model->enemy_entry->object.view || q->bank || q->program != 0x7c ||
      q->part || q->other_actor || q->argument7 || q->argument8 || q->sequence_owner ||
      q->sequence_record_index || q->sequence_surface ||
      memcmp(q->sequence_record, (const uint8_t[12]){0}, 12))
    return 0;
  const gh_enemy_actor *enemy = (const gh_enemy_actor *)(const void *)model->enemy_entry;
  const gh_title_player_view *source = NULL;
  if (gh_hitarea_object_last_hit_actor(&enemy->hitareas.units[0], &source) || !source)
    return 0;
  return arena_md2_guard_take(enemy, &enemy->hitareas.units[0], source, 1, 1);
}

/* 4B can be selected while the issued B74 guard remains. 20AF18 still
 * reads behavior2000 from the issued B74 guard. Only the expired,
 * frontal Give12 handoff is admitted here; positive timers keep the
 * existing counter/cue domain. */
static int md2_expired_guard_handoff(const gh_enemy_actor *enemy,const gh_hitarea_object *body,
 const gh_title_player_view *player,unsigned rank)
{
 const gh_actor_motion *m=&enemy->motion.motion;
 const uint8_t *p=enemy->entry.object.view.bytes;
 const float timer=number(p+0x173c);
 return rank==2&&word(p+0x2f4)==0x4b00&&registered_md2_player_contact(enemy,body,player)&&
    half(body->bytes+0x46)==0x12&&word(body->bytes+0x4c)==12&&half(body->bytes+0x44)==10&&
    word(p+0x16d0)==0x04202402u&&word(p+0x16d4)==0x08000000u&&
    !p[0x17b9]&&!p[0x17ba]&&p[0x17bb]==1&&!p[0x17bc]&&p[0x17bd]==1&&
    !p[0x17c3]&&isfinite(timer)&&timer<=0&&half(p+0x54a)&&
    word(p+0x17b4)==12&&word(p+0x17ac)==half(p+0x54a)+12u&&word(p+0x17ac)<=half(p+0x548)&&
    owned_reaction_invocation(enemy)&&gh_enemy_entry_model_has_registered_resource(m->b.model)&&
    m->motion.frames==24&&m->sequence_time>=0&&
    m->sequence_time<24&&arena_motion_sample(m,p,0xb74,3,0,0);
}

/* 430E5C sends Give12 to 20B05C. 20B190 restores saved HP.
 * Both unarmed guards restore even when Take temporarily clamped HP
 * to zero. Keep the separate attached profile nonlethal. */
/* 20CB18 samples selector one before 20CC08 rejects Give07/12.
 * 20B168 makes a separate unit draw for rank three and above. */
static gh_actor_motion_status guard_timer_roll(gh_game_init_state *init,uint8_t *p,
    unsigned rank,int probe,uint32_t *frontier)
{
    gh_game_mt random=init->random;
    uint32_t draw;
    if(probe&&gh_game_mt_next_0030f348(&random,&draw))return stop(frontier,0x31cfe0);
    if(rank>=3){
        if(gh_game_mt_next_0030f348(&random,&draw))return stop(frontier,0x31d000);
        if(gh_frame_unit_bits_0030f518_word(draw)<=0x3f000000u)put(p+0x173c,0);
    }
    init->random=random;
    return GH_ACTOR_MOTION_OK;
}

/* 20D30C can select the same counter during a front recoil and an
 * interrupted attack. Check the retained motion before refunding HP. */
static int balcony_attack_queued(const gh_enemy_actor *enemy,const uint8_t *p)
{
    /* 211F1C advances idle once before 2705D8 selects 15 or 16.
     * The new attack binds its clip on the following Move. */
    const gh_actor_motion *m=&enemy->motion.motion;
    const uint32_t action=word(p+0x2f4);
    return (action==0x1500u||action==0x1600u)&&word(p+0x16d0)==0x04200402u&&
        word(p+0x16d4)==0x08000000u&&word(p+0x430)==0x3f800000u&&
        m->sequence_time==0&&owned_reaction_invocation(enemy)&&arena_motion_sample(m,p,0x98,10,0,0);
}

static int balcony_approach_sample(const gh_actor_motion *m,const uint8_t *p,unsigned action)
{
    return (action==0x10000u&&arena_motion_sample(m,p,0x98,10,0,0))||
        (action==0x16c00u&&default_6c_sample(m,p))||em27_stride_sample(m,p,action,0);
}

/* 20A7D0 admits selector two from rank two. The exchange retains the
 * original EM04 clips. The 3AC interval determines the Give12 power. */
static int balcony_rank_two_sample(const gh_enemy_actor *enemy,const uint8_t *p,unsigned flags)
{
    const gh_actor_motion *m=&enemy->motion.motion;
    const unsigned action=word(p+0x2f4),status=word(p+0x16d4);
    if(p[0x17c3]>1||!owned_reaction_invocation(enemy))return 0;
    if(action==0x10d01u)return exchanged_grounded_rise(enemy,p,action);
    if(action==0x10101u&&card_behavior(p,0x04200082u)){
        const float timer=number(p+0x17cc);
        return isfinite(timer)&&timer>0&&status==0x08000000u&&
            front_recoil_pair_flags(m,p,0x2e0,flags,2u*p[0x17c3]);
    }
    if(action==0x10f01u)return card_stun_interval(enemy,p);
    if(word(p+0x16d0)==0x04200402u)
        return status==0x08000000u&&!flags&&
            (balcony_approach_sample(m,p,action)||balcony_attack_queued(enemy,p));
    if(!card_behavior(p,0x04200002u)&&
       !(word(p+0x16d0)==0x04300002u&&(action==0x11500u||action==0x11600u)&&(flags&0x100u)))return 0;
    if(action==0x1010800u&&status==0x08000001u)
        return !flags&&(arena_motion_sample_flags(m,p,0xdc,5,m->flags,0,0)||
            arena_motion_sample_flags(m,p,0xe4,5,m->flags,0,0));
    /* The turn flag survives into a front recoil until Move clears it. */
    if(action==0x10101u)return (status&~1u)==0x08000000u&&
        front_recoil_pair_flags(m,p,0x2e0,flags,2u*p[0x17c3]);
    if((status&~0x400u)!=0x08000000u)return 0;
    if(action==0x14b00u)return balcony_grab_interrupt(m,p)||balcony_grab_critical(m,p);
    return md0_attack_sample(m,p,action,0,flags);
}

static int balcony_counter_source(const gh_enemy_actor *enemy,const gh_title_player_view *player,
 unsigned effect,unsigned flags)
{
    const uint8_t *p=enemy->entry.object.view.bytes;
    const gh_actor_motion *m=&enemy->motion.motion;
    const unsigned action=word(p+0x2f4);
    if(!gh_enemy_balcony_strike_post(enemy,player))return 0;
    if(effect==7&&(action==0x11500||balcony_attack_queued(enemy,p)))return 1;
    if(effect!=7&&(effect!=0x12||word(p+0x17b4)!=12))return 0;
    if(p[0x17c3]>1||!owned_reaction_invocation(enemy))return 0;
    if(action==0x10101)return front_recoil_pair_flags(m,p,0x2e0,flags,2u*p[0x17c3]);
    if(effect==7)return 0;
    if(action==0x16500)return !flags&&balcony_partner_sample(m,p);
    if(action==0x14b00)return balcony_grab_interrupt(m,p);
    if(!flags&&word(p+0x16d0)==0x04200402u&&word(p+0x16d4)==0x08000000u&&
       balcony_approach_sample(m,p,action))return 1;
    return (action==0x11500||action==0x11600)&&md0_attack_sample(m,p,action,0,flags);
}

/* Both 430E30 (Give07) and 430E5C (Give12) select 20B05C on this body.
 * The square can land during the 39C guard it just triggered. At ranks three and five
 * 20B140 may clear 173C before a suspended 7C call is resumed. */
static int em27_uses_guard_clip(const gh_actor_model *model,unsigned rank)
{
    return rank==3||rank==5||(rank==2&&gh_enemy_entry_model_is_r103_balcony(model));
}

static int em27_guard_strike(const gh_enemy_actor *enemy,const gh_title_player_view *player,int resumed)
{
    const uint8_t *p=enemy->entry.object.view.bytes;
    const gh_actor_motion *m=&enemy->motion.motion;
    const uint32_t state=word(p+0x2f4);
    const int side=gh_enemy_entry_model_is_r101_wave4(m->b.model)&&
        gh_enemy_entry_has_exchange_item(&enemy->entry)&&registered_em27_contact_owner(enemy,p);
    return (resumed?state==0x1006900u:(state&~0x1000000u)==0x16900u)&&
        (side?em27_mode_behavior(m->b.model,p,0x04202402u):card_behavior(p,0x04202402u))&&
        word(p+0x16d4)==0x08000000u&&
        p[0x17bc]==2&&p[0x17bd]==2&&!word(p+0x6ec)&&isfinite(number(p+0x173c))&&
        (balcony_player_strike(enemy,player)||((side||street_card_owner(m->b.model))&&
          !enemy->entry.b.init->heat[0x10]&&registered_player_ledger(enemy,&enemy->hitareas.units[0],player)&&
          gh_enemy_em27_triangle_take(enemy,p)))&&
        owned_reaction_invocation(enemy)&&arena_motion_sample_flags(m,p,0x39c,3,m->flags,1,0xc0);
}

/* 23B094's genuine R103 MD1 7C4 guard uses hit selector17B9=0,
 *counter selector17BC=1. 20B140 passes literal1 toCAC8, then refunds
 *even a clamped lethal Take before274238 and its captured7C cue. */
/* 430E20[Give07-3] reaches20B05C just like Give12. The wrapper's
 * own MD0 uses39C/238300/239340 with its full0..31 C0 interval. */
static int r103_md0_native_guard_square(const gh_enemy_actor *enemy, const gh_hitarea_object *body,
                                        const gh_title_player_view *player, unsigned rank, int resumed)
{
 if(!enemy||!player||(rank!=1&&rank!=2)||!r103_first_wave_em00(enemy))return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = e->object.view.bytes;
  if (!p || !gh_actor_motion_registered_arena_md0_counter(&m->b) ||
      !registered_player_take(enemy, body, player, 0x204) || !owned_reaction_invocation_flags(enemy, 2) ||
      !square_combo_packet(body) || p[0x17c3] > 1 || m->flags != 2u * p[0x17c3] ||
      word(p + 0x1644) != (e->request.flags & ~0x10000000u) || word(p + 0x1648) != 0x200 ||
      word(p + 0x164c) != e->request.dependency_flags || word(p + 0x16d0) != 0x04202402u ||
      word(p + 0x16d4) != 0x08000000u || p[0x17b9] != 1 || p[0x17ba] != 1 || p[0x17bb] != 1 ||
      p[0x17bc] != 1 || p[0x17bd] != 1 || half(p + 0x3ac) != 0xc0 || word(p + 0x6ec) ||
      enemy->timers.held || enemy->timers.loose || enemy->timers.room_weapon_handle ||
      enemy->timers.room_weapon_factory || body->state->heat[0x10] || word(player->bytes + 0x5fc))
    return 0;
  const uint32_t saved = word(p + 0x17ac), power = word(body->bytes + 0x4c), state = word(p + 0x2f4);
  if (resumed ? state != 0x01006900u : (half(p + 0x2f4) != 0x6900 || p[0x2f6] != 1 || p[0x2f7] > 1))
    return 0;
  return saved && saved <= half(p + 0x548) && word(p + 0x17b4) == power &&
         half(p + 0x54a) == (resumed         ? saved
                             : saved > power ? saved - power
                                             : 0) &&
         isfinite(number(p + 0x173c)) && (!resumed || number(p + 0x173c) > 0) && m->sequence_time >= 0 &&
         m->sequence_time < m->motion.frames &&
         arena_motion_sample_flags(m, p, 0x39c, 3, m->flags, 1, 0xc0);
}

static int r103_md1_native_guard_take(const gh_enemy_actor *enemy,const gh_hitarea_object *body,
                                     const gh_title_player_view *player,unsigned rank,int resumed)
{
  if (!enemy || !player || (rank != 1 && rank != 2))
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_model *model = &e->initialize.model.model;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = e->object.view.bytes;
  if (!p || !e->b.work || e->b.work->room != 0x103 || e->request.object_kind != 0x204 ||
      e->request.dependency_kind != 0x203 ||
      (e->request.entry_number != 6 && e->request.entry_number != 7) ||
      !gh_enemy204_is_r103_entry(&e->request, e->b.work->room) || e->initialize.model.occurrence != 1 ||
      !gh_enemy_entry_model_has_registered_resource(model) || !ordinary_counter_model(model) ||
      !gh_actor_motion_registered_arena_deflect(&m->b) ||
      !registered_player_take(enemy, body, player, 0x204) || !owned_reaction_invocation_flags(enemy, 2) ||
      p[0x17c3] > 1 || m->flags != 2u * p[0x17c3] || word(p + 0x564) != 0x203 ||
      half(p + 0x640) != e->request.entry_number || p[0x1650] != e->request.appearance ||
      word(p + 0x1644) != (e->request.flags & ~0x10000000u) || word(p + 0x1648) != 0x203 ||
      word(p + 0x164c) != e->request.dependency_flags || word(p + 0x16d0) != 0x04202402u ||
      word(p + 0x16d4) != 0x08000000u || p[0x17b9] || p[0x17ba] != 1 || p[0x17bb] != 1 || p[0x17bc] != 1 ||
      p[0x17bd] != 1 || half(p + 0x3ac) || word(p + 0x6ec) || enemy->timers.held || enemy->timers.loose ||
      enemy->timers.room_weapon_factory || enemy->timers.room_weapon_handle)
    return 0;
  const unsigned effect = half(body->bytes + 0x46), power = word(body->bytes + 0x4c);
  /* Both original430E20 Give07 and Give12 arms join20B05C. Preserve
  * the exact published packet rather than inferring it from later input. */
  if (effect == 7) {
    if (!square_combo_packet(body))
      return 0;
  } else if (effect != 0x12 || power != 12 || half(body->bytes + 0x44) != 10 ||
             word(player->bytes + 0x2f4) != 0x10b00u || word(player->bytes + 0x5e8) != 29)
    return 0;
  const uint32_t state = word(p + 0x2f4), saved = word(p + 0x17ac);
  if (resumed ? state != 0x01006900u : (half(p + 0x2f4) != 0x6900 || p[0x2f6] != 1 || p[0x2f7] > 1))
    return 0;
  if (!saved || saved > half(p + 0x548) || word(p + 0x17b4) != power ||
      half(p + 0x54a) != (resumed         ? saved
                          : saved > power ? saved - power
                                          : 0) ||
      !isfinite(number(p + 0x173c)) || (resumed && !(number(p + 0x173c) > 0)) || m->sequence_time < 0 ||
      m->sequence_time >= m->motion.frames || m->motion.frames != 31)
    return 0;
  /*23B094 selects7C4;23B21C takes276468's real mirror, then
  *23B23C passes start0/blend3/rawt1=0. Its originalSEQ has no intervals. */
  return arena_motion_sample_flags(m, p, 0x7c4, 3, m->flags, 0, 0);
}

static int ordinary_guard_take(const gh_enemy_actor *enemy,const gh_hitarea_object *body,
    const gh_title_player_view *player,unsigned rank,int resumed)
{
    const gh_enemy_entry *entry=&enemy->entry;
    const uint8_t *p=entry->object.view.bytes;
    const uint32_t saved=word(p+0x17ac),state=word(p+0x2f4);
    const int md1=entry->request.dependency_kind==0x203;
    if(r103_md0_native_guard_square(enemy,body,player,rank,resumed)||
       r103_md1_native_guard_take(enemy,body,player,rank,resumed))return 1;
    if(word(p+0x564)==0x227&&half(body->bytes+0x46)==7){
        const unsigned power=word(body->bytes+0x4c);
        return (rank==3?em27_guard_strike(enemy,player,resumed):
            (rank==1||(rank==2&&registered_em27_contact_owner(enemy,p)))&&r105_guard_square(enemy,body,player,resumed))&&
            word(p+0x17b4)==power&&saved&&saved<=half(p+0x548)&&
            half(p+0x54a)==(resumed?saved:saved>power?saved-power:0);
    }
    if(word(p+0x564)==0x227)
        return (((rank==2||rank==3)&&(armed_em27_guard_kick(enemy,body,player,resumed?rank:0)||
            (gh_enemy_em27_unarmed_exchange(enemy)&&r105_guard_kick(enemy,body,player,resumed?rank:0))))||
            (em27_uses_guard_clip(&entry->initialize.model.model,rank)?
            em27_guard_strike(enemy,player,resumed):
            (rank==1||(rank==2&&registered_em27_contact_owner(enemy,p)))&&r105_guard_kick(enemy,body,player,resumed?rank:0)))&&
            word(p+0x17b4)==12&&saved&&saved<=half(p+0x548)&&
            half(p+0x54a)==(resumed?saved:saved>12?saved-12:0);
    if(entry->request.dependency_kind==0x202)
        return rank==1&&(resumed?state==0x01006900u:(state&~0x01000000u)==0x16900u)&&
            p[0x17bc]==1&&p[0x17bd]==1&&word(p+0x17b4)==12&&saved&&saved<=half(p+0x548)&&
            half(p+0x54a)==(resumed?saved:saved>12?saved-12:0)&&
            !enemy->timers.held&&!enemy->timers.loose&&
            registered_player_take(enemy,body,player,0x202)&&
            registered_default_triangle_owner(enemy,p,0x12)&&gh_enemy_md4_interrupted_sample(enemy);
    /* A placed MD0 and the arena wrapper enter the same 39C guard.
     * Require the issued clip, its sampled interval and the Take owner. */
    const int placed=entry->request.object_kind==0x202&&entry->request.dependency_kind==0x200&&
        !entry->request.dependency_flags&&gh_enemy_entry_model_is_default_counter(&entry->initialize.model.model)&&
        gh_enemy_entry_model_has_registered_resource(&entry->initialize.model.model);
    /* The same unarmed MD1 guard is published on 7C4 with or without
     * bit 100. 20B05C tests facing and the timer in both cases. */
    /* The first 7C4 block can be followed immediately by a second
     * contact. 20B168 can clear the timer before its paused cue. */
    const int north_md1=rank==5&&entry->b.work&&entry->b.work->room==0x101&&
        !entry->request.entry_number&&half(body->bytes+0x46)==0x12&&
        word(p+0x16d0)==0x04202402u&&p[0x17bc]==1&&p[0x17bd]==1&&
        state==(resumed?0x01006900u:0x01016900u)&&registered_em03_guard_sample(enemy,p);
    const int guard_md1=(rank==2||north_md1)&&md1&&entry->b.work&&
        !entry->request.dependency_flags&&!enemy->timers.held&&!enemy->timers.loose&&
        !enemy->timers.room_weapon_handle&&!enemy->timers.room_weapon_stage&&
        (word(p+0x16d0)&~0x100u)==0x04202402u;
    /* A second Square on 7C4 takes the same selector-one probe as a
     * kick. 20CC04 rejects Give07 after the draw. Keep the issued
     * guard and the debited or refunded ledger across the 7C cue. */
    if(half(body->bytes+0x46)==7){
        const unsigned power=word(body->bytes+0x4c);
        return guard_md1&&state==(resumed?0x01006900u:0x01016900u)&&
            p[0x17bc]==1&&p[0x17bd]==1&&word(p+0x16d4)==0x08000000u&&
            !word(p+0x6ec)&&(!resumed||number(p+0x173c)>0)&&
            square_combo_packet(body)&&registered_player_take(enemy,body,player,0x202)&&!word(player->bytes+0x5fc)&&
            gh_enemy_entry_model_is_default_counter(&entry->initialize.model.model)&&
            registered_em03_guard_sample(enemy,p)&&word(p+0x17b4)==power&&
            saved>power&&saved<=half(p+0x548)&&half(p+0x54a)==(resumed?saved:saved-power);
    }
    /* The retained 39C guard can still carry the approach's 0200 bit.
     * 20AF18 selects on 2000, then 20B05C reads facing and timer. */
    const int street_guard=rank==5&&unarmed_street_fall(enemy,p,0x04202402u);
    /* 23AFD8 retains pursuit bit 20000000 on the delayed MD0.
     * 20B140 still uses selector one and rank two skips the timer roll. */
    const int reinforcement_guard=rank==2&&entry->b.work&&entry->b.work->room==0x105&&
        entry->request.flags==0x50100000u&&word(p+0x16d0)==0x24202402u&&
        gh_actor_motion_registered_md0_wave_counter(&enemy->motion.motion.b)&&
        !enemy->timers.held&&!enemy->timers.loose;
    /* 20AF18 checks guard bit 2000 before 20B05C tests facing and
     * 173C. The unarmed MD0 keeps this bit through its 3A4 exit.
     * Below rank three, 20B15C skips the extra timer draw. */
    const int md0_guard=rank==2&&placed&&p[0x17bc]==1&&p[0x17bd]==1&&
        !entry->initialize.model.occurrence&&half(p+0x640)==entry->request.entry_number&&
        unarmed_fall(enemy,p,0x04202402u)&&!body->state->heat[0x10]&&!word(player->bytes+0x5fc)&&
        enemy->motion.motion.sequence_time>=0&&enemy->motion.motion.sequence_time<enemy->motion.motion.motion.frames;
    const int placed_guard=placed&&p[0x17bc]==1&&p[0x17bd]==1&&half(p+0x3ac)==0xc0&&
        (md0_guard||street_guard||reinforcement_guard||(rank==3&&word(p+0x16d0)==0x04202402u)||(rank==1&&word(p+0x16d0)==0x04202602u));
    /* 23AFD8 keeps bit 2000 set while 3A4 plays. A frontal kick
     * after 173C expires reaches 20B1E8 even in phase three. */
    const int exit_guard=(md0_guard||(guard_md1&&entry->initialize.model.occurrence==1))&&
        !resumed&&state==0x01036900u&&number(p+0x173c)<=0&&
        gh_enemy_entry_model_has_registered_resource(&entry->initialize.model.model)&&
        enemy->motion.motion.sequence_time>=0&&enemy->motion.motion.sequence_time<enemy->motion.motion.motion.frames&&
        owned_reaction_invocation_flags(enemy,0)&&
        arena_motion_sample(&enemy->motion.motion,p,0x3a4,10,0,0);
    return (guard_md1||placed_guard||exit_guard||(rank==1&&word(p+0x16d0)==0x04202402u))&&
        (resumed?state==0x01006900u:exit_guard||(state&~0x01000000u)==0x00016900u)&&
        word(p+0x16d4)==0x08000000u&&
        p[0x1650]==entry->request.appearance&&isfinite(number(p+0x173c))&&
        (!resumed||number(p+0x173c)>0||((north_md1||((rank==3||street_guard)&&placed_guard))&&!word(p+0x173c)))&&
        registered_player_take(enemy,body,player,(md1||placed)?0x202:0x204)&&
        word(p+0x17b4)==12&&saved&&saved<=half(p+0x548)&&
        half(p+0x54a)==(resumed?saved:saved>12?saved-12:0)&&
        (md1?(enemy->timers.held?(saved>12&&registered_em03_attached_sample(enemy,p,0x12)):
            (registered_default_triangle_owner(enemy,p,0x12)&&(exit_guard||registered_em03_guard_sample(enemy,p)))):
            ((placed||r103_first_wave_em00(enemy))&&entry->initialize.model.occurrence==0&&
             registered_default_triangle_owner(enemy,p,0x12)&&(exit_guard||(owned_reaction_invocation(enemy)&&
             arena_motion_sample(&enemy->motion.motion,p,0x39c,3,1,half(p+0x3ac))))));
}

static gh_actor_motion_status finish_default_d140_counter(gh_enemy202_hit_call *call,
    gh_enemy_actor *enemy,unsigned rank,uint32_t *frontier)
{
    const gh_actor_motion_status status=gh_enemy_default_counter_00274238(
        &call->counter,&enemy->entry,&enemy->motion.motion,rank,1,frontier);
    if(status)return status;
    uint8_t *p=enemy->entry.object.view.bytes;
    put_half(p+0x17c8,0);
    put(p+0x17c4,UINT32_MAX);
    call->phase=WEST_COUNTER_RESET;
    return finish_west_counter(call,enemy,frontier);
}

#include "game_enemy_d140_original.inc"

/* 20BCE8, after the normal Give07 debit. EM56's original selector 3
 * consumes a unit draw on the second form, then a separate integer draw
 * on every fallthrough. The 15% sidestep keeps damage. The 70 counter
 * restores HP, resets the cycle and adds the two-frame cooldown. */
enum { EM56_NATIVE_GUARD_CUE = 58 };
/*20AF18 precedes lethal/ordinary Take reactions. Both guard timer
 *exits restore17AC; expired20B1E8 writes6F without a new draw/cue. */
static gh_actor_motion_status em56_native_guard_hit(gh_enemy202_hit_call *call, gh_enemy_actor *enemy,
                                                    const gh_title_player_view *player, unsigned rank,
                                                    uint32_t *frontier)
{
  uint8_t *p = enemy->entry.object.view.bytes;
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  const float facing = number(p + 0x760), timer = number(p + 0x173c);
  if (!em56_native_guard_contact(enemy, player) || !rank || rank > 5 || body->state->heat[0x10] ||
      word(player->bytes + 0x5fc) || !isfinite(facing) || !enemy->entry.object.view.alias_f0 ||
      !player->alias_f0 || word(p + 0x17b4) != word(body->bytes + 0x4c) || !word(p + 0x17ac) ||
      word(p + 0x17ac) > half(p + 0x548) ||
      half(p + 0x54a) != (word(p + 0x17ac) > word(p + 0x17b4) ? word(p + 0x17ac) - word(p + 0x17b4) : 0))
    return stop(frontier, 0x20b05c);
  float from[3], to[3], angle;
  memcpy(from, enemy->entry.object.view.alias_f0, 12);
  memcpy(to, player->alias_f0, 12);
  const gh_enemy_entry_bindings *b = &enemy->entry.b;
  if (gh_player_target_angle_002da038(b->boot_elf, b->boot_elf_bytes, from, to, number(p + 0x104),
                                      3.1415927f, &angle, frontier))
    return stop(frontier, 0x2da038);
  if (fabsf(angle) > 1.5707964f || facing >= 1.5707964f)
    return stop(frontier, 0x20b394);
  if (word(p + 0x16d4) & 0x2000u) {
    restore_counter_hp(p);
    put(p + 0x16d4, word(p + 0x16d4) | 0x4000u);
    call->reacted = 1;
    call->phase = 5;
    return GH_ACTOR_MOTION_OK;
  }
  if (timer > 0) {
    const gh_actor_motion_status r = guard_timer_roll(body->state, p, rank, 0, frontier);
    if (r)
      return r;
    restore_counter_hp(p);
    call->phase = EM56_NATIVE_GUARD_CUE;
    return finish_kind_one_counter(call, &enemy->entry, rank, COUNTER_ORDINARY, frontier);
  }
  restore_counter_hp(p);
  put(p + 0x2f4, 0x6f00u);
  call->reacted = 1;
  call->phase = 5;
  return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status em56_live_square(gh_enemy202_hit_call *call, gh_enemy_actor *enemy,
                                               const gh_hitarea_object *body,
                                               const gh_title_player_view *player, unsigned rank,
                                               uint32_t *frontier)
{
  uint8_t *p = enemy->entry.object.view.bytes;
  const unsigned status = word(p + 0x16d4), mask = half(p + 0x3ac);
  const float face = number(p + 0x760), rate = number(p + 0x5a8), resist = number(p + 0x17cc);
  if (!rank || rank > 5 || p[0x17bc] || p[0x17ba] != 3 || p[0x17b9] != 3 || p[0x17bb] != 1 ||
      !isfinite(face) || !isfinite(rate) || !isfinite(resist) || (status & 0x40000u) || (mask & 0x12cu) ||
      half(body->bytes + 0x46) != 7 ||
      (word(body->bytes+0x4c)!=3&&word(body->bytes+0x4c)!=4) ||
      word(p+0x17b4)!=word(body->bytes+0x4c) || word(p+0x17ac)!=half(p+0x54a)+word(p+0x17b4))
    return stop(frontier, 0x20d398);
  const int boosted = word(player->bytes + 0x5fc) != 0;
  const int heat = enemy->entry.b.init->heat[0x10] != 0;
  const int second = (status & 0x04000000u) != 0;
  uint32_t draw;
  if (!boosted && resist <= 0 && face <= 1.5707964f && !(word(p + 0x16d0) & 0x800000u) &&
      (second || !heat) && (word(p + 0x2f4) & 0xffffu) != 0x7000u) {
    /* 20D50C sets the variant. 20D8C4 also sets s1 even when
         * 20D8E0 falls through, so 20D918 cannot clear that value. */
    if (second) {
      if (gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &draw))
        return stop(frontier, 0x31d000);
      if (gh_frame_unit_bits_0030f518_word(draw) < 0x3e19999au) {
        put(p + 0x2f4, 0xa00u);
        call->phase = 5;
        return GH_ACTOR_MOTION_OK;
      }
    }
    if (gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &draw))
      return stop(frontier, 0x31cfe0);
    if (second || !(draw & 3u)) {
      counter_mode(p, 0x70, 1);
      p[0x2f7] = 1;
      call->phase = 5;
      return GH_ACTOR_MOTION_OK;
    }
  }
  /* 20CD24 bypasses both Heat and PL boost on the second form. */
  if ((second || (!heat && !boosted)) && resist <= 0 && face <= 2.3561945f && rate >= 1.0f) {
    if (gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &draw))
      return stop(frontier, 0x31cfe0);
    if ((draw & (rank < 2 ? 31u : 15u)) == 3u) {
      counter_mode(p, 0xa, 0);
      call->phase = 5;
      return GH_ACTOR_MOTION_OK;
    }
  }
  int selected;
  const gh_actor_motion_status result =
      original_d140_step(call, enemy, body, player, rank, &selected, frontier);
  if (result || selected)
    return result;
  /* 431780[6] -> 20BD6C. 43D9A8 sends EM56's wall probe
     * directly to 24C028. 26F1D8 distinguishes light and heavy hurt. */
  put(p + 0x2f4, resist > 0 ? 0x101u : 1u);
  call->reacted = 1;
  call->phase = 5;
  return GH_ACTOR_MOTION_OK;
}

/* 274238's default timer arm is shared by the native ordinary200..203
 * species. Bind it through the registered actor/model owner, independent of
 * room, placement number, current motion and the player's later combo skill.
 * The typed Take owner/source were already authenticated by20A178. */
static int registered_default_counter_owner(const gh_enemy_actor *enemy,
    const gh_hitarea_object *body,const gh_title_player_view *player)
{
    const gh_actor_model *model=&enemy->entry.initialize.model.model;
    const uint32_t power=word(body->bytes+0x4c);
    const unsigned program=half(body->bytes+0x44);
    return gh_enemy_entry_model_is_default_counter(model)&&enemy->motion.motion.b.model==model&&
        player->size>=0x1684&&player->original_vtable214==0x41d220&&
        word(player->bytes+0x214)==0x41d220&&half(player->bytes+0x2fe)==0x100&&
        half(body->bytes+0x46)==7&&!word(body->bytes+0x40)&&word(body->bytes+0x60)==3&&
        (((power==3||power==4)&&program==100)||(power==6&&program==10));
}

/* Registered R103 second-wave MD1 keeps the original forward20B05C
 * counter retake. A live EMS/resource and retained Give12 certify the call;
 * the boss wrappers and other effects cannot borrow this admission. */
static int r103_md1_counter_retake(const gh_enemy_actor *enemy,
 const gh_hitarea_object *body,const gh_title_player_view *player)
{
 const gh_enemy_entry *entry=&enemy->entry;
 const gh_actor_model *model=&entry->initialize.model.model;
 const uint8_t *p=entry->object.view.bytes;
 return entry->b.work&&entry->b.work->room==0x103&&
  entry->request.object_kind==0x204&&entry->request.dependency_kind==0x203&&
  entry->request.entry_number==7&&entry->request.appearance==24&&
  gh_enemy204_is_r103_entry(&entry->request,entry->b.work->room)&&
  registered_player_take(enemy,body,player,0x204)&&
  gh_enemy_entry_model_is_registered(model)&&gh_enemy_entry_model_has_registered_resource(model)&&
  entry->initialize.model.occurrence==1&&model->root.bytes==p&&
  enemy->motion.motion.b.resource==entry->resource.bytes&&
  enemy->motion.motion.b.resource_bytes==entry->resource.file_extent&&
  p&&entry->object.view.size>=0x17d0&&entry->object.view.original_vtable214==0x4479c8&&
  word(p+0x214)==0x4479c8&&half(p+0x2fe)==0x204&&word(p+0x564)==0x203&&
  half(p+0x640)==7&&p[0x1650]==24&&
  /* The next contact within the same Give window can see the 274238
   * variant. 20B05C consults the counter bit and timer for both. */
  half(p+0x2f4)==0x6900&&p[0x2f6]==1&&p[0x2f7]<=1&&
  word(p+0x16d0)==0x04202402u&&word(p+0x16d4)==0x08000000u&&
  !p[0x17b9]&&p[0x17ba]==1&&p[0x17bb]==1&&p[0x17bc]==1&&
  half(body->bytes+0x46)==0x12&&word(body->bytes+0x4c)==12&&half(body->bytes+0x44)==10&&
  word(player->bytes+0x2f4)==0x00010b00u&&word(player->bytes+0x5e8)==29&&
  isfinite(number(p+0x173c));
}

/* The collision ledger preserves both sides of the published contact, even
 * when the player has moved on to a new skill before the enemy update. */
static int registered_transform_contact(const gh_enemy_entry *entry,
    const gh_hitarea_object *body,const gh_title_player_view *player)
{
    const gh_title_player_view *source=NULL;gh_title_player_view *owner=NULL;
    return body&&body->bytes&&body->size>=0x64&&body->group==2&&!body->fallback&&
        body->state==entry->b.init&&gh_enemy_entry_has_registered_transform_resource(entry)&&
        !gh_hitarea_object_actor(body,&owner)&&owner==&entry->object.view&&
        !gh_hitarea_object_last_hit_actor(body,&source)&&source==player&&
        player&&player->bytes&&player->size>=0x600&&player->original_vtable214==0x41d220&&
        word(player->bytes+0x214)==0x41d220&&half(player->bytes+0x2fe)==0x100&&
        !word(player->bytes+0x5fc)&&!word(body->bytes+0x40)&&word(body->bytes+0x60)==3;
}

/* The transformed receiver keeps the published PL00 skill37 Give19.
 * This packet certificate survives the grounded reaction's state write;
 * admission of a fresh hit additionally authenticates the actual wait C1. */
static int registered_transform_ground19_contact(const gh_enemy_entry *entry, const gh_hitarea_object *body,
                                                 const gh_title_player_view *player)
{
  /*430FB0 dispatches all three native220/221/222 dependencies
     *to20B630. Their registered resource occurrence remains distinct;
     *the fresh admission below still requires the exact issued wait C1. */
  return entry->request.dependency_kind >= 0x220 && entry->request.dependency_kind <= 0x222 &&
         registered_transform_contact(entry, body, player) && !entry->b.init->heat[0x10] &&
         word(player->bytes + 0x2f4) == 0x00010b00u && word(player->bytes + 0x5e8) == 37 &&
         half(body->bytes + 0x46) == 0x19 && half(body->bytes + 0x44) == 10 &&
         word(body->bytes + 0x4c) == 10;
}

/* EM20 owns a distinct native runtime and shares the original 208BE0 Take
 * entry for the live scenery or direct player body contacts. */
/* The actual PL00 activation producer is shared by the two observed receivers.
 * This authenticates the retained Take, never manufactures a player source. */
static int activation_wave_source(const gh_enemy_entry *entry,const gh_hitarea_object *body,
    const gh_title_player_view *source,const gh_title_player_view *player)
{
    return entry->b.init&&entry->b.work&&entry->b.init->heat[0x10]==1&&
        (entry->b.work->room==0x100||(entry->b.work->room==0x102&&
         gh_enemy_entry_standing_transform(entry)&&registered_transform_contact(entry,body,player)))&&
        source==player&&player->bytes&&player->size>0x1684&&
        player->original_vtable214==0x41d220&&word(player->bytes+0x214)==0x41d220&&
        half(player->bytes+0x2fe)==0x100&&word(player->bytes+0x2f4)==0x00010800u&&
        word(player->bytes+0x15f4)==0x10&&player->bytes[0x1684]==1&&
        body->bytes&&body->size>=0x64&&half(body->bytes+0x46)==0x2a&&
        !word(body->bytes+0x40)&&half(body->bytes+0x44)==10&&
        word(body->bytes+0x4c)==5&&word(body->bytes+0x60)==3;
}

/* The rank-five child's 257E90 exit is still installed on the first
 * 6B tick. 20A178 consumes the published Give12 even with Heat active.
 * Keep the source check valid when the reaction replaces the AI state. */
static int street_devil_heat_kick(const gh_enemy_entry *e,const gh_hitarea_object *body,
    const gh_title_player_view *player)
{
    if(e->request.dependency_kind!=0x221||!registered_transform_contact(e,body,player))return 0;
    const uint8_t *p=e->object.view.bytes;
    return word(p+0x564)==0x221&&word(p+0x1644)==0x01000000u&&half(p+0x640)==0xff&&
        e->b.init->heat[0x10]==1&&player->size>0x1684&&(word(player->bytes+0x15f4)&0x10u)&&
        half(body->bytes+0x46)==0x12&&word(body->bytes+0x4c)==12&&half(body->bytes+0x44)==10;
}

static int registered_transform_triangle(const gh_enemy_entry *entry,
    const gh_hitarea_object *body,const gh_title_player_view *player)
{
    /* 20A524 and the rank-one counter probes use the published Give12
     * and the transformed receiver even during R100's 6B recovery. */
    if(!entry->b.init||!entry->b.work)return 0;
    if(entry->b.init->heat[0x10])return street_devil_heat_kick(entry,body,player);
    if(!registered_transform_contact(entry,body,player))return 0;
    if(entry->request.dependency_kind==0x221&&
       !gh_enemy_entry_r101_devil_matches(entry,entry->object.view.bytes))return 0;
    return half(body->bytes+0x46)==0x12&&word(body->bytes+0x4c)==12&&half(body->bytes+0x44)==10;
}

/* 1142E0 publishes Give2A after Heat has cleared. The damage selector is
 * shared with activation, but 271DA8 now chooses the ordinary impact. */
/* Both inactive-Heat Give2A producers use 20C8D8. Distinguish the
 * ten-power wake kick from the five-power exhaustion wave at the source. */
static int registered_transform_inactive_2a(const gh_enemy_entry *entry,
    const gh_hitarea_object *body,const gh_title_player_view *player)
{
    if(!registered_transform_contact(entry,body,player)||entry->b.init->heat[0x10]||
       player->size<=0x1684)return 0;
    if(word(body->bytes+0x4c)==10)
        return entry->request.dependency_kind==0x220&&word(player->bytes+0x15f4)==0x20&&
            wake_kick_packet(player,body,0x01010401u);
    return word(player->bytes+0x2f4)==0x00010900u&&
        word(player->bytes+0x15f4)==0x10&&player->bytes[0x1684]==1&&
        half(body->bytes+0x46)==0x2a&&half(body->bytes+0x44)==10&&word(body->bytes+0x4c)==5;
}
static int r100_stamp31_heat_receiver(const gh_enemy_entry *entry)
{
    const gh_title_player_view *v=&entry->object.view;const uint8_t *p=v->bytes;
    return entry->b.work&&entry->b.work->room==0x100&&p&&v->size>=0x1944&&
        v->original_vtable214==0x4479c8&&word(p+0x214)==0x4479c8&&half(p+0x2fe)==0x202&&
        word(p+0x564)==0x200&&half(p+0x640)==31&&!p[0x1650]&&!word(p+0x16c4);
}
/* 431EB0 and 432140 dispatch both Give7 and Give12 to the same 220
 * retreat and counter decisions. Enter only after the CAC8 selector draw
 * and D398 rejection. Keep both the wall and counter retry phases stable. */
static gh_actor_motion_status transform_counter_choice(gh_enemy202_hit_call *call,
    const gh_enemy_entry *entry,const gh_title_player_view *player,unsigned rank,
    unsigned wall_phase,uint32_t *frontier)
{
    uint8_t *p=entry->object.view.bytes;
    const float resistance=number(p+0x17cc),face=number(p+0x760),rate=number(p+0x5a8);
    if(!half(p+0x54a)||!isfinite(resistance)||!isfinite(face)||!isfinite(rate)||
       !rank||rank>5)return stop(frontier,0x20cd00);
    if(resistance>0||entry->b.init->heat[0x10]||word(player->bytes+0x5fc)||
       (half(p+0x3ac)&0x100u)){
        call->phase=wall_phase;
        return GH_ACTOR_MOTION_OK;
    }
    gh_game_mt next=entry->b.init->random;
    uint32_t draw;
    if(face<=2.3561945f&&rate>=1.0f){
        if(gh_game_mt_next_0030f348(&next,&draw))return stop(frontier,0x31cfe0);
        if((draw&7u)==3u){
            entry->b.init->random=next;
            counter_mode(p,0x12,0);
            p[0x2f7]=1;
            call->phase=5;
            return GH_ACTOR_MOTION_OK;
        }
    }
    unsigned phase=wall_phase;
    if(p[0x17bb]==1){
        static const uint8_t threshold[]={0,5,4,3,3,2};
        if(gh_game_mt_next_0030f348(&next,&draw))return stop(frontier,0x31cfe0);
        const unsigned needed=threshold[rank]+(draw&3u)-(p[0x17c1]?2u:0u);
        const uint8_t count=(uint8_t)(p[0x17bf]+1u);
        const uint8_t hits=count>100?100:count;
        if(hits>=needed){
            if(gh_game_mt_next_0030f348(&next,&draw))return stop(frontier,0x31cfe0);
            if(!(draw&3u)&&face<=1.5707964f){
                restore_counter_hp(p);
                phase=15;
            }
        }
        p[0x17bf]=hits;
    }
    entry->b.init->random=next;
    call->phase=phase;
    return GH_ACTOR_MOTION_OK;
}

/* Original 432420 maps Give07 and Give12 to 20DB14. A successful recovery is
 * reported separately from the caller's preserved-fall return value. */
static gh_actor_motion_status fall_counter_0020da18(const gh_enemy_entry *entry,const gh_enemy_actor *enemy,
    const gh_title_player_view *player,int *recovered,uint32_t *frontier)
{
    uint8_t *p=entry->object.view.bytes;
    *recovered=0;
    if(entry->b.init->heat[0x10])return GH_ACTOR_MOTION_OK;
    const float stagger=number(p+0x17cc);
    if(!isfinite(stagger))return stop(frontier,0x26f1d8);
    if(stagger>0||(half(p+0x3ac)&0x100u)||(int32_t)word(p+0x17ac)<=0)
        return GH_ACTOR_MOTION_OK;
    const float block=number(p+0x1740);
    if(!isfinite(block))return stop(frontier,0x20da18);
    if(block>0||word(player->bytes+0x5fc))return GH_ACTOR_MOTION_OK;
    const unsigned selector=p[0x17b8];
    /* 20DB24/28 heads directly to 20DC54 with a zero choice. */
    if (!selector && enemy &&
        (registered_room363_fall_contact(enemy, p) || registered_em00_square_owner(enemy, p, 7) ||
         gh_r600_reinforcement_resource(&enemy->motion.motion.b)))
      return GH_ACTOR_MOTION_OK;
    if(selector!=1&&selector!=2)return stop(frontier,0x20db14);
    uint32_t draw;
    if(gh_game_mt_next_0030f348(&entry->b.init->random,&draw))
        return stop(frontier,0x31cfe0);
    if(selector==1?draw%6u:draw&3u)return GH_ACTOR_MOTION_OK;
    restore_counter_hp(p);
    put(p+0x54c,0x40000000u);
    put(p+0x17c4,UINT32_MAX);
    put_half(p+0x17c8,0);
    p[0x1867]=0;
    p[0x2f4]=1;p[0x2f5]=9;p[0x2f6]=p[0x2f7]=0;
    *recovered=1;
    return GH_ACTOR_MOTION_OK;
}

/* 21F5A4, 21E760, 23566C and 21FD50 publish the same standing Take.
 * Verify the interrupted clip before replacing the packed AI state.
 * The post-Take path can still check its retained invocation. */
static int transform_strike_sample(const gh_enemy_entry *e,int retained)
{
    const uint8_t *p=e->object.view.bytes;
    const gh_actor_motion *m=e->initialize.model.model.motion_owner;
    if(!m||!registered_reaction_invocation(e,m,2)||m->sequence_time<0||
       m->sequence_time>=m->motion.frames||word(p+0x6ec)||p[0x17c3]>1)return 0;
    /* 24DA80 can select guard on the 1D08 recovery interval. The
     * next Take still precedes the first 69 guard motion dispatch. */
    const int guard_entry=word(p+0x2f4)==0x6900&&!(half(p+0x3ac)&~0x10u)&&
        word(p+0x17b4)==12&&word(p+0x17ac)==half(p+0x54a)+12u;
    if(!retained&&(word(p+0x2f4)==0x10101||guard_entry)&&word(p+0x16d4)==0x08100000u&&
       gh_actor_motion_bound_transform_front(m,1))
        return arena_motion_sample_flags(m,p,0x1d08,2,2u*p[0x17c3],1,half(p+0x3ac));
    /* 218AF8 holds C1 after the retreat. 6B owns the two recovery
     * clips. Both can take a fresh standing kick with SEQ flags clear. */
    if(!retained&&word(p+0x16d4)==0x08100000u&&!half(p+0x3ac)){
        const unsigned mirror=2u*p[0x17c3];
        /* 235160 uses +4 even at rank five. After the last reach
         * interval the same issued 1D90 is interruptible until its end. */
        if(e->request.dependency_kind==0x221&&word(p+0x2f4)==0x14b00)
            return arena_motion_sample_pair(m,p,0x1d90,0x1d94,10,mirror,2,0);
        /* 21867C combines previous and current mirror for the first
         * two landings. A sideways landing uses only the current side. */
        if((word(p+0x2f4)&0x00ffffffu)==0x51200&&p[0x2f7]<4){
            const size_t row=gh_actor_motion_transform_retreat_row(p[0x2f7],mirror,4);
            return (m->flags==mirror||(p[0x2f7]<2&&m->flags==2))&&
                motion_sample_data(m,p,row,row+4,2,m->flags,0,0);
        }
        /* 2187E0 can select 4B before the next Take. Until 23566C
         * binds 1D90 it still owns the last landing sample. */
        if(word(p+0x2f4)==0x4b00&&m->motion.frames==6&&m->sequence_time==5.0f){
            for(unsigned v=0;v<4;v++){
                const size_t row=gh_actor_motion_transform_retreat_row(v,mirror,4);
                if((m->flags==mirror||(v<2&&m->flags==2))&&
                   motion_sample_data(m,p,row,row+4,2,m->flags,0,0))return 1;
            }
        }
        if((word(p+0x2f4)&0x00ffffffu)==0x71200&&p[0x2f7]<4)
            return arena_motion_sample_flags(m,p,0x1bc0,10,mirror,0,0);
        if(word(p+0x2f4)==0x16b00&&gh_actor_motion_bound_transform_recovery(m))
            return arena_motion_sample_flags(m,p,0x1d68,10,mirror,0,0)||
                   arena_motion_sample_flags(m,p,0x1d70,10,mirror,0,0);
    }
    if(word(p+0x16d4)!=0x08100400u)return 0;
    /* At rank five 21E760 uses +8 except for 1C28. Its sole +4
     * sequence first exposes a standing counter, then sets 0x24
     * on takeoff. Never count an airborne sample as a standing hit. */
    if(e->request.dependency_kind==0x221&&(retained||word(p+0x2f4)==0x11500)){
        unsigned index;
        if(gh_actor_motion_street_melee(m,&index)){
            if(!index)
                return !(half(p+0x3ac)&0x24u)&&
                    arena_motion_sample_pair(m,p,0x1c28,0x1c2c,10,2u*p[0x17c3],4,half(p+0x3ac));
            static const struct {uint16_t row;uint8_t count;} attacks[]={
                {0x1c30,4},{0x1cb8,2},{0x1cc4,1}
            };
            for(unsigned i=0;i<sizeof(attacks)/sizeof(*attacks);++i){
                const size_t row=attacks[i].row;
                if(arena_motion_sample_pair(m,p,row,row+8,10,2u*p[0x17c3],
                                            attacks[i].count,half(p+0x3ac)))return 1;
            }
            return 0;
        }
    }
    static const struct {uint32_t state;uint16_t row;uint8_t blend,count;} pairs[]={
        {0x11500,0x1c30,10,4},{0x11500,0x1c44,10,5},{0x14b00,0x1d90,10,2},
        {0x31600,0x1c7c,5,4},{0x51600,0x1c90,2,4},{0x71600,0x1ca4,2,2}
    };
    for(unsigned i=0;i<sizeof(pairs)/sizeof(*pairs);++i){
        const size_t row=pairs[i].row;
        /* Rank five selects +8 for the three combo clips. */
        const int alternate=e->request.dependency_kind==0x221;
        if(alternate&&(pairs[i].state&0xffff)!=0x1600)continue;
        if((retained||word(p+0x2f4)==pairs[i].state)&&
           arena_motion_sample_pair(m,p,row,row+(alternate?8:4),pairs[i].blend,2u*p[0x17c3],
                                    pairs[i].count,half(p+0x3ac)))return 1;
    }
    return 0;
}

/* At 1C28 the completed interval changes from 900 to 924 on
 * takeoff. Check the interrupted clip again after 20BA3C replaces
 * the attack with 0701, before the next motion is issued. */
static int transform_takeoff_sample(const gh_enemy_entry *e)
{
    const uint8_t *p=e->object.view.bytes;
    const gh_actor_motion *m=e->initialize.model.model.motion_owner;
    unsigned effect;
    /* Take still owns attack bit 400. The move dispatcher clears
     * it before 253DE8 consumes the same interrupted invocation. */
    const uint32_t status=word(p+0x16d4);
    return !e->b.init->heat[0x10]&&half(p+0x3ac)==0x924&&
        (status==0x08100400u||(word(p+0x2f4)==0x701&&status==0x08100000u))&&
        !word(p+0x6ec)&&m&&registered_reaction_invocation(e,m,2)&&
        m->sequence_time>=0&&m->sequence_time<m->motion.frames&&
        gh_actor_motion_street_melee(m,&effect)&&!effect&&
        arena_motion_sample_pair(m,p,0x1c28,0x1c2c,10,2u*p[0x17c3],4,0x924);
}

int gh_enemy_transform_takeoff_hit(const gh_actor_model *model)
{
    if(!gh_enemy_entry_model_is_registered(model)||!model->enemy_entry->b.init||
       model->root.size<=0x17c3)return 0;
    const gh_enemy_entry *entry=model->enemy_entry;
    const uint8_t *p=model->root.bytes;
    return gh_enemy_entry_r101_devil_matches(entry,p)&&word(p+0x2f4)==0x701&&
        half(p+0x54a)&&word(p+0x17ac)==half(p+0x54a)+24u&&word(p+0x17ac)<=half(p+0x548)&&
        word(p+0x17b4)==24&&transform_takeoff_sample(entry);
}

static int transform_critical_kick(const gh_enemy_entry *e,const gh_enemy202_hit_call *call,
    const gh_hitarea_object *body,const gh_title_player_view *player)
{
    const uint8_t *p=e->object.view.bytes;
    const unsigned hp=half(p+0x54a),previous=word(p+0x17ac);
    const int takeoff=word(p+0x2f4)==0x701&&gh_enemy_transform_takeoff_hit(&e->initialize.model.model);
    const int applied=hp?((takeoff||word(p+0x2f4)==0x101)&&previous==hp+24u):
        (word(p+0x2f4)==0x202&&previous&&previous<=24u&&(word(p+0x16d4)&0x100000u));
    return call->effect==0x12&&call->reacted&&applied&&
        (half(p+0x3ac)&0x100u)&&word(p+0x17b4)==24&&previous<=half(p+0x548)&&
        registered_transform_triangle(e,body,player)&&(takeoff||transform_strike_sample(e,1));
}

/* 20A2F8 can admit a new contact after cooldown expires while the
 *previous24C3C8/24DA80 C1 is still installed. The receiver's authored
 *hurt SEQ is a standing source, not a257E90 wait-row alias. */
static int registered_transform_hurt19_sample(const gh_enemy_entry *e, const gh_actor_motion *m,
                                              const uint8_t *p)
{
  if (!e || !m || e->request.dependency_kind < 0x220 || e->request.dependency_kind > 0x222 ||
      !gh_enemy_entry_has_registered_transform_resource(e) || m->b.model != &e->initialize.model.model ||
      e->object.view.bytes != p || word(p + 0x1644) != e->request.flags || word(p + 0x16d4) != 0x100000u ||
      (word(p + 0x16d0) & 0xe000u) || half(p + 0x2f4) != 0x101 || p[0x2f7] || p[0x17c3] > 1 ||
      !isfinite(m->sequence_time) || m->sequence_time < 0 || m->sequence_time >= m->motion.frames)
    return 0;
  const unsigned mirror = 2u * p[0x17c3], sample = half(p + 0x3ac);
  if (p[0x2f6] == 1 && gh_actor_motion_bound_transform_front(m, 1))
    return arena_motion_sample_flags(m, p, 0x1d08, 2, mirror, 1, sample);
  if (p[0x2f6] == 1 && gh_actor_motion_bound_transform_front(m, 0))
    return arena_motion_sample_flags(m, p, 0x1cf8, 2, mirror, 0, sample) ||
           arena_motion_sample_flags(m, p, 0x1d00, 2, mirror, 0, sample);
  /* The same native resource owns24E95C's signed rear540 pair. */
  return p[0x2f6] == 3 && m->flags == (0x40u | mirror) &&
         gh_actor_motion_matches_enemy_call(e, m, 0x42u, 1, 0) &&
         arena_motion_sample_flags(m, p, 0x540, 2, 0x40u | mirror, 1, sample);
}
static gh_actor_motion_status direct_player_hit(gh_enemy202_hit_call *call,const gh_enemy_entry *entry,
    const gh_hitarea_object *body,gh_enemy_actor *normal_enemy,gh_game_scene_tables *actors,
    const gh_title_player_view *source,const gh_title_player_view *player,unsigned rank,uint32_t *frontier)
{
    uint8_t *p=entry->object.view.bytes;
    const uint16_t effect=half(body->bytes+0x46);
    /* R100's higher ranks retain their own 20A78C pressure path. */
    const int triangle=effect==0x12&&!normal_enemy&&
        (rank==1||entry->b.work->room!=0x100)&&registered_transform_triangle(entry,body,player);
    /* 20B528 tests the completed SEQ. Both 257E90 exit rows set
     * 208 even after 1CF0's plain bit 8. Ground wins the 4/8 boundary. */
    const gh_actor_motion *motion=entry->initialize.model.model.motion_owner;
    const unsigned sequence=half(p+0x3ac);
    const int alternate_wait=entry->request.flags==0x01000000u;
    const int ground19=effect==0x19&&!normal_enemy&&
        registered_transform_ground19_contact(entry,body,player);
    const int wait_source=(triangle||ground19)&&(rank>=1&&rank<=5)&&(alternate_wait||entry->request.flags==0x02000000u)&&
        word(p+0x1644)==entry->request.flags&&word(p+0x16d4)==0x100000u&&
        !(word(p+0x16d0)&0xe000u)&&motion&&registered_reaction_invocation(entry,motion,0)&&
        motion->sequence_time>=0&&motion->sequence_time<motion->motion.frames;
    const int landed_source = wait_source && (rank == 1 || rank == 2);
    /* 257E90's own wait SEQ clears208 after frame11.20B528 then
     * takes the standing arm, retaining the same registered C1. */
    const int standing19 =
        ground19 && rank >= 1 && rank <= 5 &&
        (registered_transform_hurt19_sample(entry, motion, p) ||
         (wait_source && gh_actor_motion_bound_transform_wait(motion) && !sequence &&
          ((word(p + 0x2f4) == 0x10e01u && (arena_motion_sample(motion, p, 0x1ce8, 3, 1, 0) ||
                                            arena_motion_sample(motion, p, 0x1cf0, 3, 1, 0))) ||
           (word(p + 0x2f4) == 0x30e01u && (arena_motion_sample(motion, p, 0x1d40, 3, 1, 0) ||
                                            arena_motion_sample(motion, p, 0x1d48, 3, 1, 0))))));
    const int falling=landed_source&&word(p+0x2f4)==0x10701u&&
        arena_motion_sample(motion,p,0x5e0,5,3,sequence);
    const int grounded=(falling&&(sequence&8u))||(landed_source&&
        gh_actor_motion_bound_transform_wait(motion)&&
        ((word(p+0x2f4)==0x10e01u&&(arena_motion_sample(motion,p,0x1ce8,3,1,0x208)||
                                       arena_motion_sample(motion,p,0x1cf0,3,1,8)))||
         (word(p+0x2f4)==0x30e01u&&(arena_motion_sample(motion,p,0x1d40,3,1,0x208)||
                                       arena_motion_sample(motion,p,0x1d48,3,1,0x208)))));
    const int takeoff=triangle&&rank==5&&word(p+0x2f4)==0x11500&&transform_takeoff_sample(entry);
    const int airborne=(falling&&sequence==4)||takeoff;
    if(!call->phase){
        /* 20A2F8 checks the registered contact's cooldown before 20A314
         * reads SEQ. A repeated Give can arrive during the new hurt clip. */
        const float cooldown=number(p+0x54c),drain=number(p+0x770);
        if(ground19&&isfinite(cooldown)&&cooldown>0)return GH_ACTOR_MOTION_OK;
        if(ground19&&((!grounded&&!standing19)||(sequence&0x100u)))return stop(frontier,0x20a178);
        const float block=number(p+0x1740),armor=number(p+0x1734);
        if(!isfinite(cooldown)||!isfinite(drain)||!isfinite(block)||!isfinite(armor))
            return stop(frontier,0x20a178);
        if(cooldown>0)return GH_ACTOR_MOTION_OK;
        if(triangle){
            int32_t damage;
            /* 20A340 clears a retained critical only during the cooldown.
             * A fresh 20A538 critical uses the issued SEQ at either rank
             * and bypasses the ordinary 20D398/20CD00 probes. */
            /* 20A340 reads the completed sequence even during the
             * 21867C landing. Let transform_strike_sample validate the
             * action and issued pair once, including the four retreats.
             * Only the fresh critical path is verified for the combo. */
            const int street_strike=rank==5&&entry->request.dependency_kind==0x221&&
                !entry->b.init->heat[0x10]&&
                ((sequence&0x100u)?!half(p+0x17ca):half(p+0x2f4)!=0x1600);
            const int strike=(street_strike||((rank==2||(rank==1&&(sequence&0x100u)&&!half(p+0x17ca)))&&
                (entry->request.flags==0x02000000u||
                 (rank==1&&entry->request.dependency_kind==0x220&&entry->request.flags==0x400000u&&
                  word(p+0x2f4)==0x11500)||
                 (rank==2&&gh_enemy_entry_standing_transform(entry)))))&&
                word(p+0x1644)==entry->request.flags&&!(word(p+0x16d0)&0xe000u)&&p[0x17b9]==3&&!p[0x17ba]&&
                p[0x17bb]==1&&!p[0x17bc]&&p[0x17bd]==1&&
                isfinite(number(p+0x760))&&isfinite(number(p+0x17cc))&&isfinite(number(p+0x5a8))&&
                (takeoff||transform_strike_sample(entry,0));
            const int exit_kick=rank==5&&street_devil_heat_kick(entry,body,player)&&
                word(p+0x2f4)==0x6b00&&word(p+0x16d4)==0x100000u&&!(word(p+0x16d0)&0xe000u)&&
                p[0x17b9]==3&&!p[0x17ba]&&p[0x17bb]==1&&!p[0x17bc]&&p[0x17bd]==1&&
                p[0x436]==1&&motion&&registered_reaction_invocation(entry,motion,0)&&
                arena_motion_sample(motion,p,0x1d48,3,1,0);
            const int critical=strike&&(sequence&0x100u)&&!half(p+0x17ca);
            gh_actor_motion_status status=prospective_player_power_0028fb88(p,player,entry->b.init,critical?24:12,0,&damage,frontier);
            if(status)return status;
            /* The 1D08 reaction can still be running when the next
             * Give12 lands. 20B91C checks the new HP and 100000 before
             * the live counter, including a clamped second kick. */
            const unsigned prior=word(p+0x17b4);
            const int opening_retake=rank==1&&entry->request.dependency_kind==0x220&&
                entry->request.flags==0x400000u&&word(p+0x1644)==entry->request.flags&&
                word(p+0x2f4)==0x10101u&&!sequence&&!entry->b.init->heat[0x10]&&
                (prior==12||prior==24)&&word(p+0x17ac)==half(p+0x54a)+prior&&
                word(p+0x17ac)<=half(p+0x548)&&transform_strike_sample(entry,0);
            const int standing_finish=((strike&&!takeoff)||opening_retake)&&
                (word(p+0x16d4)&0x100000u)&&!word(player->bytes+0x5fc);
            if((rank!=1&&!grounded&&!airborne&&!strike&&!exit_kick)||
               ((int16_t)half(p+0x54a)<=damage&&!standing_finish)||
               word(p+0x16d4)&0x04040000u||(!strike&&(sequence&0x100u))||
               word(p+0x16d0)&0x40000u)
                return guarded_damage_stop(frontier,0x20a394,"direct_player_hit.standing_kick",
                    __func__,__LINE__,call,entry,body,source,player,rank);
        }
        const uint16_t hp=half(p+0x54a);
        const uint32_t behavior=word(p+0x16d0),status=word(p+0x16d4);
        uint16_t flags=half(p+0x3ac);
        if(half(p+0x17ca))flags&=(uint16_t)~0x100u;
        const int inactive_2a=!normal_enemy&&effect==0x2a&&registered_transform_inactive_2a(entry,body,player);
        /* 20B920 skips the 100000 death selector while HP stays positive.
         * Active 2A uses five raw damage with no Heat multiplier here. */
        const int live_wave=!normal_enemy&&effect==0x2a&&hp>5&&
            activation_wave_source(entry,body,source,player)&&!word(player->bytes+0x5fc);
        if(!hp||hp>=0x8000||drain>0||block>0||armor>0||(!grounded&&!airborne&&(flags&(triangle?0x2cu:0x12cu)))||
           (behavior&0x840020u)||(status&((inactive_2a||live_wave||triangle||ground19)?0x080040u:0x180040u))||
           /* Give2A's20C8D8 receiver arm does not inspect packed state.
            * A genuine exhaustion contact can interrupt the live1200 attack. */
           (inactive_2a&&(hp<=word(body->bytes+0x4c)||!rank||rank>5||
                       (status&0x04040000u)||(behavior&0xe000u))))
            return stop(frontier,0x20a394);
        put_half(p+0x3ac,flags);
        put_half(p+0x17ca,10);
        call->effect=effect;
        call->phase=1;
    }
    if(call->phase==1){
        /* Original430934 selects zero gain for2A and skips amp gain as well.
         * The native gain helper intentionally rejects zero; no gain is due. */
        if(call->effect!=0x2a){
            gh_actor_motion_status status=gain_heat_002a9978(&entry->b,2.0f,frontier);
            if(status)return status;
        }
        call->phase=2;
    }
    /* 20A4CC and 20A524 precede 28FB88. A retry after the
     * additional gain must not award Heat twice. */
    enum { DEVIL_CRITICAL_POWER=19 };
    if(call->phase==2&&triangle&&(half(p+0x3ac)&0x100u)){
        gh_actor_motion_status status=gain_heat_002a9978(&entry->b,4.0f,frontier);
        if(status)return status;
        call->phase=DEVIL_CRITICAL_POWER;
    }
    if(call->phase==2||call->phase==DEVIL_CRITICAL_POWER){
        put(p+0x17ac,half(p+0x54a));
        const uint32_t raw=word(body->bytes+0x4c)*(call->phase==DEVIL_CRITICAL_POWER?2u:1u);
        int32_t power;
        memcpy(&power,&raw,4);
        gh_actor_motion_status status=take_player_power_0028fb88(p,player,entry->b.init,power,
            call->effect==0x2a,frontier);
        if(status)return status;
        put(p+0x17a4,word(p+0x17a4)+raw);
        put(p+0x17a8,word(p+0x17a8)+raw);
        put(p+0x17b4,raw);
        put(p+0x1940,0xbd4ccccdu);
        put(p+0x54c,0x40400000u);
        put(p+0x16dc,0);
        call->phase=3;
    }
    enum { DEVIL_DIRECT_COUNTER = 16 };
    if(call->phase==3){
        if(!rank||rank>5||(call->effect!=0x2a&&!triangle&&p[0x17bd]!=1)){
#ifdef GH_NATIVE_STARTUP_QA
            fprintf(stderr,"QA_R100_DEVIL_DIRECT_GUARD {\"phase\":%u,\"rank\":%u,\"hp\":%u,"
                "\"state\":%u,\"give\":%u,\"power\":%u,\"bank\":%u,\"program\":%u,"
                "\"take_flags\":%u,\"rage\":%u,\"pressure\":%u,\"pressure_timer\":%u,"
                "\"flags17b8\":%u,\"flags17bc\":%u,\"counter\":%u,\"heat\":%u,"
                "\"source_is_player\":%u,\"player5fc\":%u,\"resistance\":%u,\"face\":%u,"
                "\"rate\":%u,\"flags16d0\":%u,\"flags16d4\":%u,\"rng_index\":%u,\"rng_block\":%u}\n",
                call->phase,rank,half(p+0x54a),word(p+0x2f4),effect,word(body->bytes+0x4c),
                word(body->bytes+0x40),half(body->bytes+0x44),word(body->bytes+0x60),p[0x17bd],
                word(p+0x16e8),word(p+0x16ec),word(p+0x17b8),word(p+0x17bc),p[0x17bf],
                entry->b.init->heat[0x10],source==player,word(player->bytes+0x5fc),word(p+0x17cc),
                word(p+0x760),word(p+0x5a8),word(p+0x16d0),word(p+0x16d4),
                entry->b.init->random.index,entry->b.init->random.words[0]);
#endif
            return guarded_damage_stop(frontier,0x20a7e0,"direct_player_hit.rank_or_mode",
                __func__,__LINE__,call,entry,body,source,player,rank);
        }
        /* 20A78C..20A81C: ordinary rank3+ pressure is still added when
         * 16EC is zero. 26ECD0's220..223 branch skips both voices; the
         * original signed threshold is200, then timer300 and attack reset.
         * Commit before counter probes so a late strict stop cannot add it twice. */
        const int pressure_eligible=(p[0x17bd]==1&&rank>=3)||(p[0x17bd]==2&&rank>=2);
        if((int32_t)word(p+0x17ac)>0&&pressure_eligible){
            uint32_t points=word(p+0x16e8);
            if((int32_t)word(p+0x16ec)<=0){
                const int32_t power=(int32_t)word(p+0x17b4);
                points+=power<10?5u:20u;
                put(p+0x16e8,points);
            }
            if((int32_t)points>200){
                if(normal_enemy)call->phase=PRESSURE_CORE_SOUND; /* Original26ECD0 dep200 voices. */
                else {put(p+0x16ec,rank>=3?300u:150u);put(p+0x16e8,0);put(p+0x16dc,0);}
            }
        }
        if(call->phase==3)call->phase=DEVIL_DIRECT_COUNTER;
    }
    if(call->phase==PRESSURE_CORE_SOUND||call->phase==PRESSURE_LOCAL_SOUND){
        const gh_actor_motion_status status=finish_pressure_0026ecd0(call,normal_enemy,rank,DEVIL_DIRECT_COUNTER,frontier);
        if(status)return status;
    }
    /* 20B91C..20B948 selects 02/02 before any live counter or wall
     * probe for this own220 receiver, including a clamped overkill. */
    if(call->phase==DEVIL_DIRECT_COUNTER&&(triangle||ground19)&&!half(p+0x54a)&&(word(p+0x16d4)&0x100000u)){
        put(p+0x2f4,0x0202u);
        call->reacted=1;call->phase=5;
        return GH_ACTOR_MOTION_OK;
    }
    if(call->phase==DEVIL_DIRECT_COUNTER&&call->effect==0x2a){
        /* 20D138 returns0. The2A entries of20D398/CD00/D140 return0
         * before their ordinary12 fields. CAC8 mode1 alone draws first;
         * active Heat returns0 and exhaustion rejects 2A at 20CC20
         * (only 17, 18 and 1B can proceed). Modes 0/2 draw nothing. */
        if(p[0x17bc]==1){
            uint32_t draw;
            if(gh_game_mt_next_0030f348(&entry->b.init->random,&draw))
                return stop(frontier,0x31cfe0);
        }
        call->phase=4;
    }
    if(call->phase==DEVIL_DIRECT_COUNTER&&airborne){
        /* 431504 -> 20BA0C preserves an existing 0701 with SEQ4.
         * A critical 1C28 bypasses the roll and starts a fresh fall. */
        int recovered;
        gh_actor_motion_status status=fall_counter_0020da18(entry,NULL,player,&recovered,frontier);
        if(status)return status;
        if(takeoff&&!recovered)put(p+0x2f4,0x701);
        call->reacted=!recovered;call->phase=5;
        return GH_ACTOR_MOTION_OK;
    }
    if(call->phase==DEVIL_DIRECT_COUNTER&&grounded){
        /* 431020 selects 20B630, then 4311E4 selects 20B798 on
         * a failed recovery. The 20CAC8 standing draw is not taken. */
        int recovered;
        gh_actor_motion_status status=grounded_counter_0020b630(entry->b.init,p,rank,&recovered,frontier);
        if(status)return status;
        if (!recovered) {
          if (ground19) {
            /*431200[Give19] ->20B778: retain the current C1 and
                 *26A338 angle while alive; zero HP selects1301. */
            if (half(p + 0x54a))
              recoil_angle_0026a338(p);
            else {
              p[0x2f4] = 1;
              p[0x2f5] = 0x13;
              p[0x2f6] = p[0x2f7] = 0;
            }
          } else {
            p[0x2f4] = 1;
            p[0x2f5] = 7;
            p[0x2f6] = p[0x2f7] = 0;
          }
        }
        call->reacted=!recovered;call->phase=5;
        return GH_ACTOR_MOTION_OK;
    }
    /* Live Give19:20D138 returns0; selector0 CAC8 returns0 without
     * a draw. Keep D398's unit draw before CD00/D140, once per Take. */
    enum { TRANSFORM_WAIT19_DEFAULT = 20, TRANSFORM_WAIT19_PROBES = 21 };
    if (call->phase == DEVIL_DIRECT_COUNTER && standing19) {
      if (p[0x17ba] || p[0x17bc] || p[0x17bb] != 1 || p[0x17b9] < 2)
        return guarded_damage_stop(frontier, 0x20d398, "direct_player_hit.wait19_selectors", __func__,
                                   __LINE__, call, entry, body, source, player, rank);
      const float face = number(p + 0x760), resistance = number(p + 0x17cc), rate = number(p + 0x5a8);
      if (!isfinite(face) || !isfinite(resistance) || !isfinite(rate))
        return stop(frontier, 0x20d398);
      if (rank >= 2 && resistance <= 0 && face <= 1.5707964f) {
        uint32_t draw;
        if (gh_game_mt_next_0030f348(&entry->b.init->random, &draw))
          return stop(frontier, 0x31d000);
        if (gh_frame_unit_bits_0030f518_word(draw) < 0x3e4ccccdu) {
          counter_mode(p, 0x12, 0);
          p[0x2f7] = 1;
          call->phase = 5;
          return GH_ACTOR_MOTION_OK;
        }
      }
      call->phase = TRANSFORM_WAIT19_PROBES;
    }
    if (call->phase == TRANSFORM_WAIT19_PROBES) {
      if (!standing19)
        return stop(frontier, 0x20cd00);
      const gh_actor_motion_status status =
          transform_counter_choice(call, entry, player, rank, TRANSFORM_WAIT19_DEFAULT, frontier);
      if (status)
        return status;
    }
    if (call->phase == TRANSFORM_WAIT19_DEFAULT) {
      /* 431780[Give19] ->20C288;220..222's431950 entry and
         * rank5 default20C484 select0101 unless26F1D8 selects0301.
         * This leaf has no24BF20 wall probe. */
      if (!ground19)
        return stop(frontier, 0x20c288);
      put(p + 0x2f4, number(p + 0x17cc) > 0 ? 0x301u : 0x101u);
      call->reacted = 1;
      call->phase = 5;
      return GH_ACTOR_MOTION_OK;
    }
    if(call->phase==DEVIL_DIRECT_COUNTER&&triangle){
        /* CAC8 mode1 draws before its Give12 kind rejection. */
        if(p[0x17bc]==1){uint32_t draw;if(gh_game_mt_next_0030f348(&entry->b.init->random,&draw))return stop(frontier,0x31cfe0);}
        /* 432304 -> 20D51C. Selector zero with 17B9=3 probes a
         * unit float at 20D5D0 before CD00. 20D64C refunds the hit
         * and keeps the three-frame cooldown for own220. */
        if((rank==2||(rank>=3&&entry->request.dependency_kind==0x221&&!entry->b.init->heat[0x10]))&&
           !(half(p+0x3ac)&0x100u)&&number(p+0x760)<=1.5707964f&&number(p+0x17cc)<=0){
            uint32_t draw;
            if(gh_game_mt_next_0030f348(&entry->b.init->random,&draw))return stop(frontier,0x31d000);
            if(gh_frame_unit_bits_0030f518_word(draw)<0x3e4ccccdu){
                counter_mode(p,0x12,0);p[0x2f7]=1;call->phase=5;
                return GH_ACTOR_MOTION_OK;
            }
        }
        call->phase=18;
    }
    if(call->phase==DEVIL_DIRECT_COUNTER||call->phase==18){
        if(call->phase==DEVIL_DIRECT_COUNTER&&(p[0x17bc]||p[0x17ba]||p[0x17bb]!=1||
           number(p+0x17cc)>0))return stop(frontier,0x20cac8);
        gh_actor_motion_status status=transform_counter_choice(call,entry,player,rank,4,frontier);
        if(status)return status;
    }
    if(call->phase==15){
        if(!triangle&&!ground19)return stop(frontier,0x274238);
        return finish_transform_d140_counter(call,entry,rank,frontier);
    }
    if(call->phase==4){
        /* 431824 selects20C8D8; dep220 takes20C91C directly to0101.
         * The ordinary12 default alone probes24BF20 at20BD6C. */
        if(call->effect!=0x2a){
            gh_actor_motion_status status=first_punch_wall(actors,p,frontier);
            if(status)return status;
        }
        p[0x2f4]=1;
        p[0x2f5]=1;
        p[0x2f6]=p[0x2f7]=0;
        call->reacted=1;
        call->phase=5;
    }
    return GH_ACTOR_MOTION_OK;
}

/* The retained original PL00 Give7 is shared by registered own220 in any
 * room. Current attack/recovery selector does not identify this Take. */
static int registered_transform_punch(const gh_enemy_entry *entry,
    const gh_hitarea_object *body,const gh_title_player_view *player)
{
    if(!registered_transform_contact(entry,body,player)||half(body->bytes+0x46)!=7)return 0;
    const unsigned power=word(body->bytes+0x4c),program=half(body->bytes+0x44);
    /* 3BC7D0 and the two 10A408 sides for skills 0, 4, 10 and 13. */
    if(!((power==6&&program==10)||((power==3||power==4)&&program==100)))return 0;
    if(!entry->b.init->heat[0x10])return 1;
    /* 1FDFD8 publishes both sides before either Move. A buffered attack,
     * hit reaction or dodge can replace PL00's action before 20A178
     * reads the retained Give. Only the active Heat state is still live. */
    return player->size>0x1684&&entry->b.init->heat[0x10]==1&&
        (word(player->bytes+0x15f4)&0x10u);
}
/* 20A608 retains the doubled Give7 power even when 28FCB0 has
 * applied Heat. The registered PL00 contact excludes the separate 5FC boost.
 * Only the direct 271D5C window still has both Take and post-Take timers
 * untouched. Do not consult those mutable fields on pending voice updates. */
int gh_enemy_transform_lethal_critical_post(const gh_actor_model *model)
{
    if(!gh_enemy_entry_model_is_registered(model))return 0;
    const gh_enemy_entry *entry=model->enemy_entry;
    const uint8_t *p=model->root.bytes;
    const uint32_t power=word(p+0x17b4),hp=word(p+0x17ac);
    if(!entry->transform_owner||entry->request.object_kind!=0x220||
       entry->request.dependency_kind!=0x220||entry->request.entry_number!=0xff||
       word(p+0x2f4)!=0x0202u||half(p+0x54a)||(word(p+0x16d4)&0x108000u)!=0x100000u||
       !(half(p+0x3ac)&0x100u)||(power!=6&&power!=8&&power!=12&&power!=24)||!hp||hp>half(p+0x548))return 0;
    if(power==24)return hp<=power&&!entry->b.init->heat[0x10]&&transform_strike_sample(entry,1);
    if(hp<=power)return 1;
    /* All three doubled powers are even, so both products are exact. */
    return entry->b.init->heat[0x10]==1&&(int32_t)word(entry->b.init->enemies+0x514)<=0&&
        !(word((const uint8_t *)entry->b.work+0x590)&0x800u)&&!(half(p+0x3ac)&0x2cu)&&
        half(p+0x17ca)==10&&p[0x17b0]==15&&word(p+0x54c)==0x40400000u&&
        hp<=(p[0x622]==1?3*power/2:2*power);
}

/* 25825C binds the unarmed stun loop. The 20AF18 Give7 branch
 * tests the recovery bit 2000 separately. An active 17CC still
 * contributes to the reaction after the wall check at 20B394. */
static int transform_stun_interval(const gh_enemy_entry *entry,const gh_actor_motion *m,
    const uint8_t *p)
{
    const float timer=number(p+0x17cc);
    return word(p+0x2f4)==0x10f01u&&entry->request.dependency_kind==0x220&&
        (word(p+0x16d0)&0x80u)&&!word(p+0x6ec)&&!half(p+0x3ac)&&p[0x17c3]<=1&&
        isfinite(timer)&&timer>0&&registered_reaction_invocation(entry,m,2)&&
        m->sequence_time>=0&&m->sequence_time<m->motion.frames&&
        arena_motion_sample_flags(m,p,0x5f0,3,2u*p[0x17c3],0,0);
}

static gh_actor_motion_status transform_punch_take(gh_enemy202_hit_call *call,
    const gh_enemy_entry *entry,const gh_hitarea_object *body,gh_game_scene_tables *actors,
    const gh_title_player_view *player,unsigned rank,uint32_t *frontier)
{
    uint8_t *p=entry->object.view.bytes;
    /* 20AF18 reads behavior2000, not the current motion. 20B138's
     * expired-timer arm restores HP and enters6F without a counter call,
     * ray or MT draw. Keep the existing positive-timer69 domain bounded. */
    const float counter_timer=number(p+0x173c);
    const int recovering=(word(p+0x16d0)&0x2000u)&&
        ((half(p+0x2f4)==0x6900&&p[0x2f6]==1&&p[0x2f7]<=1)||
         (isfinite(counter_timer)&&counter_timer<=0));
    if(!rank||rank>5)return stop(frontier,0x20a7e0);
    if(!call->phase){
        const float cooldown=number(p+0x54c),drain=number(p+0x770);
        const float block=number(p+0x1740),armor=number(p+0x1734),stun=number(p+0x17cc);
        if(!isfinite(cooldown)||!isfinite(drain)||!isfinite(block)||!isfinite(armor)||!isfinite(stun))
            return stop(frontier,0x20a178);
        if(cooldown>0)return GH_ACTOR_MOTION_OK;
        uint16_t flags=half(p+0x3ac);if(half(p+0x17ca))flags&=(uint16_t)~0x100u;
        if(word(p+0x16d0)&0x40000u)flags|=0x100u;
        /* 4322C0[7-1] reaches 20D50C. Only selector 3 can proceed
         * beyond that test for an ordinary, unamplified punch. */
        if(recovering){
            /* 20B05C compares the current source direction as well as the
             * stored facing angle. Validate both before publishing damage. */
            float from[3],to[3],angle;
            const float face=number(p+0x760);
            /* 20B138 goes directly to 20B1E8 when expired, at every rank.
             * With time left, ranks 1 and 2 skip the extra 20B168 draw. */
            if((counter_timer>0&&rank>=3)||entry->b.init->heat[0x10]||(flags&0x100u)||
               (word(p+0x16d4)&0x42000u)||!entry->object.view.alias_f0||!player->alias_f0||
               !isfinite(face)||!isfinite(number(p+0x173c))||face>=1.5707964f)
                return stop(frontier,0x20b140);
            memcpy(from,entry->object.view.alias_f0,sizeof(from));
            memcpy(to,player->alias_f0,sizeof(to));
            if(gh_player_target_angle_002da038(entry->b.boot_elf,entry->b.boot_elf_bytes,
                 from,to,number(p+0x104),3.1415927f,&angle,frontier))return stop(frontier,0x2da038);
            if(!isfinite(angle)||fabsf(angle)>1.5707964f)return stop(frontier,0x20b394);
        }else if(!entry->b.init->heat[0x10]&&((word(p+0x16d4)&0x40000u)||
           /* 20D50C rejects Give7 unless selector 17BA is 3. For
            * dependency 220 the 20CE44 branch then bypasses 17B9 and
            * takes the same 20D0B8 draw at every rank. 20D140 uses rank
            * only after a failed retreat. Check both inputs before Take. */
           (!(flags&0x100u)&&(p[0x17ba]==3||!isfinite(number(p+0x760))||
                              !isfinite(number(p+0x5a8))))))
            return guarded_damage_stop(frontier,0x20d398,"transform_punch.counter",
                __func__,__LINE__,call,entry,body,player,player,rank);
        /* 20B3C0 compares 1601, not 0E01. An interruptible 257E90 wait
         * follows the same grounded Give7 path. Check its original bind
         * only on entry, before the reaction replaces the selector. */
        const gh_actor_model *model=&entry->initialize.model.model;
        const gh_actor_motion *motion=model->motion_owner;
        if(drain>0||block>0||armor>0||
           (flags&0x2cu)||(word(p+0x16d0)&(recovering?0x80c020u:0x80e020u))||
           (word(p+0x16d4)&0x04080040u)||
           (p[0x2f4]&&word(p+0x2f4)!=0x00010001u&&word(p+0x2f4)!=0x00010101u&&
            (!motion||motion->b.model!=model||(!gh_actor_motion_bound_transform_wait(motion)&&
             !transform_stun_interval(entry,motion,p)))))
            return stop(frontier,0x20a394);
        /* Evaluate cleared-then-forced SEQ100 before publication. Keep
         * recovery HP restoration and the SEQ8 arm separate. */
        const uint32_t prospective_power=word(body->bytes+0x4c)*((flags&0x100u)?2u:1u);
        int32_t damage;
        gh_actor_motion_status status=prospective_player_power_0028fb88(p,player,entry->b.init,
            (int32_t)prospective_power,0,&damage,frontier);
        if(status)return status;
        const int32_t hp=(int16_t)half(p+0x54a);
        if(hp<=0||(hp<=damage&&(recovering||(flags&8u))))
            return stop(frontier,0x20a394);
        if(word(p+0x16d0)&0x40000u)put(p+0x16d4,word(p+0x16d4)|0x8000u);
        put_half(p+0x3ac,flags);put_half(p+0x17ca,10);call->effect=7;call->phase=1;
    }
    if(call->phase==1){
        gh_actor_motion_status status=gain_heat_002a9978(&entry->b,0.8f,frontier);
        if(status)return status;call->phase=2;
    }
    if(call->phase==2){
        if(half(p+0x3ac)&0x100u){
            gh_actor_motion_status status=gain_heat_002a9978(&entry->b,rank==5?1.0f:4.0f,frontier);
            if(status)return status;
        }
        call->phase=3;
    }
    if(call->phase==3){
        const uint32_t power=word(body->bytes+0x4c)*((half(p+0x3ac)&0x100u)?2u:1u);
        put(p+0x17ac,half(p+0x54a));
        gh_actor_motion_status status=take_player_power_0028fb88(p,player,entry->b.init,(int32_t)power,0,frontier);
        if(status)return status;
        put(p+0x17a4,word(p+0x17a4)+power);put(p+0x17a8,word(p+0x17a8)+power);put(p+0x17b4,power);
        put(p+0x1940,0xbd4ccccdu);put(p+0x54c,0x40400000u);put(p+0x16dc,0);call->phase=4;
    }
    if(call->phase==4){
        const int eligible=(p[0x17bd]==1&&rank>=3)||(p[0x17bd]==2&&rank>=2);
        if(eligible){
            uint32_t points=word(p+0x16e8);
            if((int32_t)word(p+0x16ec)<=0){points+=word(p+0x17b4)<10?5u:20u;put(p+0x16e8,points);}
            if((int32_t)points>200){put(p+0x16ec,rank>=3?300u:150u);put(p+0x16e8,0);put(p+0x16dc,0);}
        }
        /* At 20B138 an expired timer goes straight to 20B1E8. No CAC8
         * draw, no wall probe and no timer restart on the deflect arm. */
        if(recovering){
            const int restart=number(p+0x173c)>0;
            if(restart&&p[0x17bc]==1){
                uint32_t draw;
                if(gh_game_mt_next_0030f348(&entry->b.init->random,&draw))return stop(frontier,0x31cfe0);
            }
            restore_counter_hp(p);
            if(!restart){
                put(p+0x2f4,0x6f00u);
                call->reacted=1;
                call->phase=5;
                return GH_ACTOR_MOTION_OK;
            }
            call->phase=15;
            return finish_transform_d140_counter(call,entry,rank,frontier);
        }
        /* 20B91C checks signed HP before the live counters. For status
         * 100000, 20B938..48 and 20CA9C publish 02/02/00/00 and return 1.
         * Otherwise Give7 table 431638 -> 20BB80 selects 02/00/00/00.
         * Both still owe the caller's post-Take and original death Move. */
        if(!half(p+0x54a)){
            put(p+0x2f4,(word(p+0x16d4)&0x100000u)?0x0202u:2u);
            call->reacted=1;call->phase=5;
            return GH_ACTOR_MOTION_OK;
        }
        /* CAC8 selector1 draws even when Heat, SEQ100 or the Give7 kind
         * subsequently rejects it. A paused wall probe cannot redraw. */
        if(p[0x17bc]==1){uint32_t draw;if(gh_game_mt_next_0030f348(&entry->b.init->random,&draw))return stop(frontier,0x31cfe0);}
        call->phase=18;
    }
    if(call->phase==18){
        gh_actor_motion_status status=transform_counter_choice(call,entry,player,rank,17,frontier);
        if(status)return status;
    }
    if(call->phase==15)return finish_transform_d140_counter(call,entry,rank,frontier);
    if(call->phase==17){
        gh_actor_motion_status status=first_punch_wall(actors,p,frontier);if(status)return status;
        p[0x2f4]=1;p[0x2f5]=(uint8_t)((half(p+0x3ac)&0x100u)||number(p+0x17cc)>0);
        p[0x2f6]=p[0x2f7]=0;call->reacted=1;call->phase=5;
    }
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_devil_hit_0020a178(gh_enemy202_hit_call *call,
    const gh_enemy_entry *entry,const gh_enemy_hitareas *hitareas,gh_game_scene_tables *actors,
    const gh_title_player_view *player,unsigned rank,uint32_t *frontier)
{
    if(!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0;
    if(!call||!entry||!entry->b.init||!entry->b.work||!hitareas||!player||!player->bytes||
       player->size<0x600)return GH_ACTOR_MOTION_ARGUMENT;
    const gh_title_player_view *view=&entry->object.view;
    uint8_t *p=view->bytes;
    const gh_hitarea_object *body=&hitareas->units[0];
    gh_title_player_view *owner=NULL;
    const gh_title_player_view *source=NULL;
    if((entry->b.work->room!=0x100&&!gh_enemy_entry_has_registered_transform_resource(entry))||!p||view->size<0x1944||
       view->original_vtable214!=0x4479c8||word(p+0x214)!=0x4479c8||
       half(p+0x2fe)!=0x220||half(p+0x640)!=0xff||
       word(p+0x564)!=(entry->b.work->room==0x100?0x220:entry->request.dependency_kind)||
       !hitareas->created[0]||!body->bytes||body->fallback||body->group!=2||body->size<0x64||
       body->state!=entry->b.init||gh_hitarea_object_actor(body,&owner)||owner!=view||
       gh_hitarea_object_last_hit_actor(body,&source)||!(word(body->bytes+0x60)&1u))
        return stop(frontier,0x20a178);
    const uint16_t effect=half(body->bytes+0x46);
    if(effect==0x27&&gh_enemy_transform_shockwave_take(entry,body,player)){
        /* HIT_CHECK can revisit the completed Take while the effect (10)
         * or fallback bank0/program10 (11) is pending. */
        if(rank!=1||entry->b.init->heat[0x10]||word(player->bytes+0x5fc)||
           (call->phase&&call->effect!=effect)||call->phase==4||call->phase==6||call->phase>11||
           (call->phase>=5&&(!call->reacted||word(p+0x2f4)!=0x301||word(p+0x17b4)!=80)))
            return stop(frontier,0x20a178);
        if(!call->phase){
            const float drain=number(p+0x770),cooldown=number(p+0x54c);
            if(!isfinite(drain)||drain>0||!isfinite(cooldown))return stop(frontier,0x20a178);
            if(cooldown>0)return GH_ACTOR_MOTION_OK;
            /* Keep lethal and amplified continuations outside this live
             * standing contact. 20A338 clears SEQ100 before 20A394. */
            const unsigned flags=half(p+0x3ac)&(half(p+0x17ca)?0xfeffu:0xffffu);
            if((int16_t)half(p+0x54a)<=(int32_t)word(body->bytes+0x4c)||
               (flags&0x100u)||(word(p+0x16d0)&0x40000u)||number(p+0x1740)>0||number(p+0x1734)>0)
                return stop(frontier,0x20a394);
        }
        return apply_roulette_shockwave(call,entry,word(body->bytes+0x4c),rank,frontier);
    }
    if(registered_transform_punch(entry,body,player))
        return transform_punch_take(call,entry,body,actors,player,rank,frontier);
    if(registered_transform_ground19_contact(entry,body,player))
        return direct_player_hit(call,entry,body,NULL,actors,source,player,rank,frontier);
    if(effect==0x12&&entry->transform_owner&&(!entry->b.init->heat[0x10]||
       (rank==5&&street_devil_heat_kick(entry,body,player)))){
        if(!registered_transform_triangle(entry,body,player))return stop(frontier,0x20a178);
        return direct_player_hit(call,entry,body,NULL,actors,source,player,rank,frontier);
    }
    if(effect==0x2a&&registered_transform_inactive_2a(entry,body,player))
        return direct_player_hit(call,entry,body,NULL,actors,source,player,rank,frontier);
    const int opening=entry->b.work->room==0x100;
    if(effect==0x2e&&(opening||registered_transform_scenery(entry,body,player)))
        return environment_hit(call,entry,body,NULL,source,player,rank,frontier);
    /* Active PL00 row10 wave: Give2A/5, with original t0=1 at 20A5C0.
     * A cooling request retains 20A2F4's side-effect-free early return. */
    const uint32_t cooldown_bits=word(p+0x54c);
    const int cooling=!(cooldown_bits&0x80000000u)&&(cooldown_bits&0x7fffffffu)&&
        (cooldown_bits&0x7f800000u)!=0x7f800000u;
    /* 21FD50 issues its three attacks on phases 2/4/6. On the
     * following sampling phases an activation can interrupt any of them. */
    const int combo=half(p+0x2f4)==0x1600&&!p[0x2f7]&&
        (p[0x2f6]==3||p[0x2f6]==5||p[0x2f6]==7)&&
        !word(p+0x6ec)&&!(half(p+0x3ac)&0x12cu)&&registered_transform_contact(entry,body,player);
    /* 431824 -> 20C8D8 tests dependency, not the attack row. At rank
     * one a registered 220 can take the wave during a live action.
     * 20B960 tests 24h, so an attack marker of 40h still uses 20BCE8.
     * A completed call has already replaced its action with 0101. */
    const int resume_wave=call->phase&&call->effect==0x2a;
    const int fresh_wave=!call->phase&&!p[0x2f4]&&!word(p+0x6ec)&&
        !(half(p+0x3ac)&0x12cu)&&!(word(p+0x16d0)&0x4e000u)&&
        !(word(p+0x16d4)&0x04040000u)&&p[0x17bc]<=2&&p[0x17bd]<=2;
    /* On the street the activation can interrupt a registered 21F5A4
     * attack. The issued C1 and SEQ must match before Take overwrites it. */
    const int wave_retry=resume_wave||(!call->phase&&cooling);
    const int heat_wave=effect==0x2a&&activation_wave_source(entry,body,source,player)&&
        !p[0x1650]&&!word(p+0x16c4)&&
        (opening?((rank==2&&(word(p+0x2f4)==0x00051200u||combo||wave_retry))||
                  (rank==1&&registered_transform_contact(entry,body,player)&&(fresh_wave||wave_retry))):
                 (rank==2&&(wave_retry||(fresh_wave&&word(p+0x2f4)==0x11500&&transform_strike_sample(entry,0)))));
    if(source!=player||half(player->bytes+0x2fe)!=0x100||(!(opening&&effect==0x12)&&!heat_wave)||
       word(body->bytes+0x40)||half(body->bytes+0x44)!=10){
#ifdef GH_NATIVE_STARTUP_QA
        const uint8_t *from=source&&source->bytes&&source->size>=0x300?source->bytes:NULL;
        fprintf(stderr,"QA_R100_DEVIL_TAKE_PREFLIGHT {\"work_clock\":%u,\"phase\":%u,\"rank\":%u,"
            "\"effect\":%u,\"power\":%u,\"bank\":%u,\"program\":%u,\"take_flags\":%u,"
            "\"source_is_player\":%u,\"source_kind\":%u,\"source_state\":%u,\"source_vtable\":%u,"
            "\"source_raw_vtable\":%u,\"player_kind\":%u,\"player_state\":%u,\"player15f4\":%u,"
            "\"heat_active\":%u,\"receiver_state\":%u,\"hp\":%u,\"cooldown_bits\":%u,"
            "\"drain_bits\":%u,\"pressure\":%u,\"pressure_timer\":%u,\"sequence_flags\":%u,"
            "\"flags16d0\":%u,\"flags16d4\":%u,\"rng_index\":%u,\"rng_block\":%u}\n",
            word((const uint8_t*)entry->b.work+0x210),call->phase,rank,effect,word(body->bytes+0x4c),
            word(body->bytes+0x40),half(body->bytes+0x44),word(body->bytes+0x60),source==player,
            from?half(from+0x2fe):0,from?word(from+0x2f4):0,source?source->original_vtable214:0,
            from?word(from+0x214):0,half(player->bytes+0x2fe),word(player->bytes+0x2f4),
            player->size>=0x15f8?word(player->bytes+0x15f4):0,entry->b.init->heat[0x10],
            word(p+0x2f4),half(p+0x54a),word(p+0x54c),word(p+0x770),word(p+0x16e8),word(p+0x16ec),
            half(p+0x3ac),word(p+0x16d0),word(p+0x16d4),entry->b.init->random.index,entry->b.init->random.words[0]);
#endif
        return stop(frontier,0x20a178);
    }
    return direct_player_hit(call,entry,body,NULL,actors,source,player,rank,frontier);
}

/* 274FE8 can select 0D01 before 2579C0 has issued 358. The ended
 * 5E0/5E8 still supplies SEQ 218 to 20B528, just as on the preceding
 * 0701 ticks. The bound 358 or 368 identifies the get-up itself.
 * 257988 saves 276468(+17C3) in s4. 257D74 passes it as flags
 * to the get-up on either side, with blend 10. */
/* SEQ8 precedes SEQ4 at 20B528. A Give12 on the 368 rise can
 * consume the remaining HP before 20B630 rolls for recovery. */
static int twin_ground_finish_state(const uint8_t *p)
{
    return (word(p+0x2f4)==0x10701u&&half(p+0x3ac)==0x218)||
           (word(p+0x2f4)==0x10d01u&&half(p+0x3ac)==0x208);
}

static int registered_twin_retake(const gh_enemy_actor *enemy,
 const gh_title_player_view *player,unsigned rank,int grounded)
{
 const gh_enemy_entry *entry=&enemy->entry;const uint8_t *p=entry->object.view.bytes;
 const gh_actor_motion *m=&enemy->motion.motion;
 const unsigned stamp=half(p+0x640),behavior=word(p+0x16d0),mirror=p[0x17c3];
 const int getup=grounded&&word(p+0x2f4)==0x00010d01u;
 const int landed=grounded&&!getup;
 const int heated=landed&&word(p+0x2f4)==0x10701&&p[0x622]==1&&
    entry->b.init->heat[0x10]==1&&half(p+0x3ac)==0x218;
 const gh_hitarea_object *body=&enemy->hitareas.units[0];
 const size_t row=mirror?0x5e8:0x5e0;
 const int flank=!grounded&&word(p+0x2f4)==0x000b3c00u;
 const int exit_air=!grounded&&word(p+0x2f4)==0x00113c00u;
 const int landing=grounded&&word(p+0x2f4)==0x01030301u;
 /* 432464 -> 20DB14 uses selector 17B8. Both ground entries select
  * 20B630. Its second draw at 20B668 occurs at rank three and above. */
 const int finished=grounded&&twin_ground_finish_state(p)&&
    word(p+0x17ac)&&gh_twin_lethal_fall_damage(p);
 /* 0102p1 publishes SEQ208. 20A524 records zero before 20B630,
  * so 20B668 still draws at higher ranks but 20B6A4 cannot revive. */
 const int dying=landed&&word(p+0x2f4)==0x00010102u;
 const int owner=rank&&rank<=5&&(rank<=2||half(p+0x54a)||finished||dying)&&stamp<2&&word(p+0x564)==0x214u+stamp&&
    p[0x17b8]==1&&p[0x17b9]==1&&p[0x17ba]==2&&p[0x17bb]==1&&!p[0x17bc]&&p[0x17bd]==1&&
    mirror<=1&&(!getup||(!p[0x436]&&(half(p+0x3ac)==8?
        gh_twin_radial_damage(p)||gh_twin_live_fall_damage(p):finished||gh_twin_getup_damage(p))))&&
    !word(p+0x6ec)&&isfinite(number(p+0x17cc))&&
    number(p+0x1740)<=0&&number(p+0x1734)<=0&&
    entry->initialize.model.occurrence==3u+stamp&&
    (heated?(registered_player_take_mode(enemy,body,player,0x204,1)&&half(body->bytes+0x46)==0x12&&
       half(body->bytes+0x44)==10&&word(body->bytes+0x4c)==12):gh_enemy_em14_triangle_contact(enemy,player))&&
    gh_enemy_entry_model_has_registered_resource(&entry->initialize.model.model)&&
    registered_reaction_call(entry,m,flank||exit_air?0u:2u,!(flank||exit_air));
 if(!owner)return 0;
 if(exit_air)return behavior==0x04200002u&&word(p+0x16d4)==0x08001004u&&gh_twin_flank_exit_air(m,p);
 if(flank||landing)return behavior==(flank?0x04300002u:0x04201002u)&&
    word(p+0x16d4)==(flank?0x08001004u:0x08001000u)&&gh_twin_pincer_sample(m,p,landing);
 if(word(p+0x2f4)==0x00014200u)return !grounded&&
    behavior==((half(p+0x3ac)&1u)?0x04300002u:0x04200002u)&&
    word(p+0x16d4)==0x08001000u&&gh_actor_motion_twin_formation_sample(m,p);
 /* 25EDF4 retains the lethal Give12, unless another Take has already
  * overwritten the previous HP during the airborne fall. */
 if(dying)return !half(p+0x54a)&&word(p+0x17ac)<=12&&
    word(p+0x17b4)==12&&gh_twin_lethal_stun(m,p,behavior)&&word(p+0x16d4)==0x08001000u&&
    gh_actor_motion_twin_death_sample(m,p);
 /* The 26ECD0 timer can survive into 22D4E4. It does not replace
  * the 1AD8 invocation or its two published Give records. */
 if(word(p+0x2f4)==0x000d3c00u||word(p+0x2f4)==0x000e3c00u)
    return !grounded&&gh_twin_recovery_flags(m,p,behavior,0x04300002u)&&
    word(p+0x16d4)==0x08001004u&&gh_actor_motion_twin_flank_sample(m,p);
 /* An interrupted turn can retain bit zero through the original
  * front stun, fall, follow-up and get-up. The 20B630 rolls ignore it. */
 if((word(p+0x16d4)&~(landed?0u:1u))!=0x08001000u||m->flags!=2*mirror)return 0;
 if(getup&&half(p+0x3ac)==8)return behavior==0x04200002u&&
    word(p+0x16d4)==0x08001000u&&gh_twin_radial_rise_sample(m,p);
 if(getup){
    if(finished||(half(p+0x54a)<=12&&!entry->b.init->heat[0x10]))
        return gh_twin_lethal_rise_sample(m,p,behavior);
    return m->blend_frames==10&&gh_twin_rise_contact(m,p,behavior);
 }
 return word(p+0x2f4)==(landed&&p[0x436]?0x0d01u:0x00010701u)&&
    gh_twin_recovery_flags(m,p,behavior&~0x80u,0x04201002u)&&m->blend_frames==5&&
    gh_actor_motion_twin_contact_sample(m,p,row,landed);
}

/* 211EE8 can select the rear evade before 215C60 binds EC.
 * Both the pending evade and 214BD8 step retain bit 400 and an
 * empty interval table across the two pressure calls. */
static int twin_movement_pressure(const gh_enemy_actor *enemy,const uint8_t *p)
{
    const gh_actor_motion *m=&enemy->motion.motion;
    if(word(p+0x16d0)!=0x04200402u||word(p+0x16d4)!=0x08001000u||
       p[0x436]||!owned_reaction_invocation(enemy))return 0;
    const int idle=word(p+0x2f4)==0x01000a00u;
    const size_t row=idle?0x10a8:twin_step_row(p);
    if(idle?(m->motion.frames!=121||m->sequence_time!=0):
       (!row||m->motion.frames!=26||!(m->sequence_time>=0&&m->sequence_time<25)))return 0;
    return arena_motion_sample_pair(m,p,row,row+4,10,2u*p[0x17c3],0,0);
}

/* 26ECD0 may run during the paired sweep or after the Give closes.
 * 230EC8 keeps the latch set through the end of the attack. */
static int twin_pair_pressure_sample(const gh_enemy_actor *enemy,const uint8_t *p)
{
    const gh_actor_motion *m=&enemy->motion.motion;
    const uint32_t state=word(p+0x2f4),behavior=word(p+0x16d0);
    const unsigned mirror=2u*p[0x17c3];
    if((state!=0x01011700u&&state!=0x16c00u)||word(p+0x16d4)!=0x08001000u||
       p[0x436]||!owned_reaction_invocation(enemy))return 0;
    if(state==0x16c00u)return behavior==0x04200402u&&m->motion.frames==73&&
        m->sequence_time>27&&m->sequence_time<72&&
        arena_motion_sample_pair(m,p,0x1a98,0x1a9c,10,mirror,1,0);
    if(word(p+0x5fc)!=1)return 0;
    if(m->motion.frames!=61){
        const size_t row=gh_twin_sweep_row(m,p);
        const unsigned flags=half(p+0x3ac);
        return row&&!(flags&0x10u)&&behavior==(flags?0x04300002u:0x04200002u)&&
            arena_motion_sample_pair(m,p,row,row+4,3,mirror,2,flags);
    }
    return behavior==0x04200002u&&m->motion.frames==61&&m->sequence_time>=30&&m->sequence_time<58&&
        (arena_motion_sample_pair(m,p,0x1b40,0x1b44,3,mirror,4,0)||
         arena_motion_sample_pair(m,p,0x1b40,0x1b48,3,mirror,4,0));
}

/* The 1B40 thrust is interruptible before the frame-18 amplification.
 * 20CAC8 selector zero returns directly. The Give22 dispatches at
 * 4322C0, 431EB0 and 432140 also return without advancing MT. */
static int twin_command_sample(const gh_enemy_actor *enemy,const uint8_t *p,int radial,int post)
{
    const gh_actor_motion *m=&enemy->motion.motion;
    const uint32_t reaction=radial?0x02000801u:1u;
    /* Give22 takes the 10A8 idle. Give1C can interrupt the turn or stride before the
     * thrust starts. The post-hit call still owns this sample until
     * the airborne handler binds 5B8. The faster 10C8 is a separate SEQ. */
    if(m->blend_frames==10){
        const int idle=m->motion.frames==121,turn=m->motion.frames==61;
        const size_t row=idle?0x10a8:turn?0x10b0:0x10c0;
        const int stride=m->motion.frames==36;
        if(radial?(!turn&&!stride):!idle)return 0;
        /* The 2090C4 Move mask clears 0400 before the new reaction. */
        const uint32_t behavior=word(p+0x16d0);
        if(behavior!=0x04200402u&&(!post||behavior!=0x04200002u))return 0;
        /* 213A58 binds the stride without overwriting the previous
         * attack latch. A missed attack leaves zero in this slot. */
        const uint32_t latch=word(p+0x5fc);
        return word(p+0x2f4)==(post?reaction:idle?0x10000u:turn?0x30000u:0x10600u)&&word(p+0x16d4)==0x08001000u&&
            (latch==1||(stride&&!latch))&&!word(p+0x6ec)&&!word(p+0x16ec)&&
            p[0x17b9]==1&&p[0x17ba]==2&&p[0x17bb]==1&&!p[0x17bc]&&p[0x17bd]==1&&
            p[0x17c3]<=1&&!p[0x436]&&
            m->sequence_time>=0&&m->sequence_time<m->motion.frames&&owned_reaction_invocation(enemy)&&
            arena_motion_sample_pair(m,p,row,row+4,10,2u*p[0x17c3],0,0);
    }
    /* 230CF8's 1B40 thrust has a clear recovery after the final
     * 901 interval. Command 7 still carries an unamplified Give22. */
    /* The 209040 update mask clears 0400 after impact and before
     * 24C0F0. The interrupted thrust has not been replaced yet. */
    const int recovery=m->sequence_time>=30&&m->sequence_time<58;
    const unsigned flags=recovery?0:0x800;
    return word(p+0x2f4)==(post?reaction:recovery?0x01011700u:0x11700u)&&
        word(p+0x5fc)==(unsigned)recovery&&!word(p+0x6ec)&&
        word(p+0x16d0)==0x04200002u&&
        (word(p+0x16d4)==(recovery?0x08001000u:0x08001400u)||
         (radial&&post&&!recovery&&word(p+0x16d4)==0x08001000u))&&
        !word(p+0x16ec)&&p[0x17bd]==1&&p[0x17bc]==0&&p[0x17ba]==2&&
        p[0x17b9]==1&&p[0x17bb]==1&&p[0x17c3]<=1&&
        (recovery||(m->sequence_time>=8&&m->sequence_time<18))&&
        !p[0x436]&&m->motion.frames==61&&owned_reaction_invocation(enemy)&&
        (arena_motion_sample_pair(m,p,0x1b40,0x1b44,3,2u*p[0x17c3],4,flags)||
         arena_motion_sample_pair(m,p,0x1b40,0x1b48,3,2u*p[0x17c3],4,flags));
}

#include "game_enemy_damage_late19.inc"
#include "game_enemy_damage_r702_corpse19.inc"
#include "game_enemy_damage_r702_take19.inc"

gh_actor_motion_status gh_enemy202_hit_0020a178(
    gh_enemy202_hit_call *call, gh_enemy_actor *enemy, const gh_title_player_view *player,
    unsigned rank, uint32_t *frontier) {
    if (!frontier) return GH_ACTOR_MOTION_ARGUMENT;
    *frontier = 0;
    if (!call || !enemy || !enemy->entry.b.init || !player || !player->bytes || player->size < 0x600)
        return GH_ACTOR_MOTION_ARGUMENT;
    if(enemy->d140_cancelled)return stop(frontier,0x20d140);
    uint8_t *p = enemy->entry.object.view.bytes;
    const gh_hitarea_object *body = &enemy->hitareas.units[0];
    if (!p || enemy->entry.object.view.size < 0x1944 || !enemy->hitareas.created[0])
        return stop(frontier, 0x20a178);
    const gh_title_player_view *source;
    gh_title_player_view *owner;
    if (body->fallback || body->group != 2 || body->size < 0x64 ||
        body->state != enemy->entry.b.init || gh_hitarea_object_actor(body, &owner) ||
        owner != &enemy->entry.object.view || gh_hitarea_object_last_hit_actor(body, &source) ||
        !(word(body->bytes + 0x60) & 1))
        return stop(frontier, 0x20a178);

    if(enemy->d140_invocation){
        int selected=0;
        const gh_actor_motion_status status=original_d140_step(call,enemy,body,player,rank,&selected,frontier);
        if(status)return status;
        if (r700_em0d_melee19_receiver(enemy)) {
          if (selected) {
            call->reacted = 1;
            return GH_ACTOR_MOTION_OK;
          }
          /* Resume after D140; never repeat Heat, HP, pressure or CD00 MT. */
          call->phase = 4;
          return gh_r702_hit19(call, enemy, player, rank, frontier);
        }
        return selected?GH_ACTOR_MOTION_OK:stop(frontier,0x20d140);
    }
    if(half(body->bytes+0x46)==0x19&&r702_corpse19_owner(enemy))
        return r702_corpse19_take(call,enemy,player,rank,frontier);
    if((half(body->bytes+0x46)==0x19||gh_r702_wake2a_packet(enemy,player))&&gh_r702_19_receiver(enemy))
        return gh_r702_hit19(call,enemy,player,rank,frontier);
    if(half(body->bytes+0x46)==0x19&&gh_late_boss_19_receiver(enemy))
        return gh_late_boss_hit19(call,enemy,player,rank,frontier);
    enum { amplified_power_ready = 16, stamp2_counter_cue = 18, stamp2_counter_reset = 19 };
    if(call->phase==55)return stop(frontier,0x20d140);
    /* 20D348 already refunded HP and installed 69 before a paused
     * 7C sound. The previous attack is still bound. Never re-run Take. */
    if((call->phase==stamp2_counter_cue||call->phase==stamp2_counter_reset)&&
       word(p+0x564)==0x227&&call->effect==0x12&&enemy->entry.b.work&&enemy->entry.b.work->room==0x102){
        const gh_motion_sound_request *pending=&call->pressure_sound;
        const gh_actor_motion *m=&enemy->motion.motion;
        if((rank!=2&&rank!=3)||call->reacted||p[0x17bc]!=2||p[0x17bd]!=2||
           (!room363_ordinary_strike(enemy,p,body,player,1)&&
            (source!=player||(!released_windup_counter(enemy,p,player,rank,1)&&
             !r102_unarmed_counter(enemy,p,player,1))))||
           (pending->model&&(pending->model!=m->b.model||pending->actor!=owner||
            pending->bank||pending->program!=0x7c)))return stop(frontier,0x274238);
        goto counter_cue;
    }
    if (call->phase == EM56_NATIVE_GUARD_CUE) {
      if (!em56_native_guard_contact(enemy, player) || call->reacted || call->effect ||
          word(p + 0x17ac) != half(p + 0x54a) || call->counter.owner != &enemy->entry ||
          call->counter.phase != 1 || call->counter.sound.model != &enemy->entry.initialize.model.model ||
          call->counter.sound.actor != &enemy->entry.object.view || call->counter.sound.bank ||
          call->counter.sound.program != 0x7c)
        return stop(frontier, 0x274238);
      return finish_kind_one_counter(call, &enemy->entry, rank, COUNTER_ORDINARY, frontier);
    }
    if(call->phase==MD2_GUARD_CUE||call->phase==ORDINARY_GUARD_CUE){
        const int ordinary=call->phase==ORDINARY_GUARD_CUE;
        if(!(ordinary?ordinary_guard_take(enemy,body,player,rank,1):arena_md2_guard_take(enemy,body,player,rank,1))||
           call->reacted||call->effect!=(half(body->bytes+0x46)==0x12?0x12:0)||
           call->counter.owner!=&enemy->entry||call->counter.phase!=1||
           call->counter.sound.model!=&enemy->entry.initialize.model.model||
           call->counter.sound.actor!=&enemy->entry.object.view||
           call->counter.sound.bank||call->counter.sound.program!=0x7c)return stop(frontier,0x274238);
        return finish_kind_one_counter(call,&enemy->entry,rank,ordinary?COUNTER_ORDINARY:COUNTER_MD2_FRONT,frontier);
    }

    /* 20A2F4 rejects a new contact while the existing hit is cooling. */
    if (!call->phase && number(p + 0x54c) > 0.0f)
        return GH_ACTOR_MOTION_OK;

    const uint16_t effect = half(body->bytes + 0x46);
    /* 20A340..20A3F0: the already bound fall rejects another Give12.
     * Preserve the native critical-bit clear and ten-frame Take timer;
     * do not restart the reaction, damage HP, award Heat or draw MT. */
    if (!call->phase && rank == 1 && source == player && effect == 0x12 &&
        gh_enemy_r704_model(&enemy->entry.initialize.model.model) && !half(p + 0x54a) &&
        word(p + 0x2f4) == 0x10701u && word(p + 0x17ac) > 0 && word(p + 0x17ac) <= 12 &&
        word(p + 0x17b4) == 12 && word(body->bytes + 0x60) == 3 && word(body->bytes + 0x4c) == 12 &&
        !word(body->bytes + 0x40) && half(body->bytes + 0x44) == 10 &&
        half(player->bytes + 0x2fe) == 0x100 && !enemy->entry.b.init->heat[0x10] &&
        !word(player->bytes + 0x5fc) && !p[0x17c3] && !p[0x17b9] && !p[0x17ba] && !p[0x17bb] &&
        !p[0x17bc] && p[0x17bd] == 2 &&
        (word(p + 0x16d0) & 0x1000u) &&
        gh_enemy_r704_fall_flags(word(p + 0x16d0) & ~0x1000u, word(p + 0x16d4)) &&
        !half(p + 0x3ac) && isfinite(number(p + 0x770)) && number(p + 0x770) <= 0 &&
        isfinite(number(p + 0x54c)) && number(p + 0x54c) <= 0 && isfinite(number(p + 0x1740)) &&
        number(p + 0x1740) <= 0 && isfinite(number(p + 0x1734)) && number(p + 0x1734) <= 0) {
      const gh_actor_motion *m = &enemy->motion.motion;
      const gh_enemy_entry *e = &enemy->entry;
      if (m == e->initialize.model.model.motion_owner && m->bound && m->complete && m->sequence_valid &&
          !m->flags && m->blend_frames == 5 && m->b.resource == e->resource.bytes &&
          m->b.resource_bytes == e->resource.file_extent &&
          m->motion.offset == word(e->resource.bytes + 0x3818) &&
          m->sequence_offset == word(e->resource.bytes + 0x381c) &&
          gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0)) {
        /* The admitted sequence flags are zero; 20A348's clear is a no-op. */
        put_half(p + 0x17ca, 10);
        return GH_ACTOR_MOTION_OK;
      }
    }
#ifdef GH_NATIVE_STARTUP_QA
    if(!call->phase&&enemy->entry.b.work&&enemy->entry.b.work->room==0x100&&
       half(p+0x640)==10){
        fprintf(stderr,"QA_R100_STAMP10_CONTACT {\"effect\":%u,\"power\":%u,"
            "\"bank\":%u,\"program\":%u,\"source_is_player\":%u,\"source_kind\":%u,"
            "\"source_state\":%u,\"receiver_state\":%u,\"sequence\":%u,\"hp\":%u,"
            "\"rank\":%u,\"pressure\":%u,\"flags_16d0\":%u,\"flags_16d4\":%u}\n",
            effect,word(body->bytes+0x4c),word(body->bytes+0x40),half(body->bytes+0x44),
            source==player,source&&source->bytes&&source->size>=0x300?half(source->bytes+0x2fe):0,
            source&&source->bytes&&source->size>=0x300?word(source->bytes+0x2f4):0,
            word(p+0x2f4),half(p+0x3ac),half(p+0x54a),rank,word(p+0x16e8),
            word(p+0x16d0),word(p+0x16d4));
    }
#endif
    if (effect == 0x2e || effect == 0x30 || effect == 0x52 || effect == 0x53 ||
        (effect==0x2f&&source!=player&&registered_em0a_body_take(enemy,effect)))
        return environment_hit(call, &enemy->entry, body, enemy, source, player, rank, frontier);
    if(effect==0x32||effect==0x36)return prop_hit(call,enemy,source,rank,frontier);
    if(effect==0x27)return roulette_shockwave_hit(call,enemy,source,rank,frontier);
    if(effect==0x2a&&rank==5&&r100_stamp31_heat_receiver(&enemy->entry)&&
       activation_wave_source(&enemy->entry,body,source,player)&&
       (word(p+0x2f4)==0x00011500u||(call->phase&&call->effect==0x2a)))
        return direct_player_hit(call,&enemy->entry,body,enemy,enemy->b.actors,
            source,player,rank,frontier);
#ifdef GH_NATIVE_STARTUP_QA
    if(effect==0x2a&&!call->phase&&enemy->entry.b.work&&enemy->entry.b.work->room==0x100){
        const uint8_t *from=source&&source->bytes&&source->size>=0x300?source->bytes:NULL;
        fprintf(stderr,"QA_R100_NORMAL_TAKE_PREFLIGHT {\"work_clock\":%u,\"rank\":%u,\"effect\":%u,"
            "\"power\":%u,\"bank\":%u,\"program\":%u,\"take_flags\":%u,\"source_is_player\":%u,"
            "\"source_kind\":%u,\"source_state\":%u,\"source_vtable\":%u,\"player15f4\":%u,"
            "\"heat_active\":%u,\"stamp\":%u,\"dependency\":%u,\"appearance\":%u,\"home\":%u,"
            "\"receiver_state\":%u,\"hp\":%u,\"cooldown_bits\":%u,\"sequence_flags\":%u}\n",
            word((const uint8_t*)enemy->entry.b.work+0x210),rank,effect,word(body->bytes+0x4c),
            word(body->bytes+0x40),half(body->bytes+0x44),word(body->bytes+0x60),source==player,
            from?half(from+0x2fe):0,from?word(from+0x2f4):0,source?source->original_vtable214:0,
            player->size>=0x15f8?word(player->bytes+0x15f4):0,enemy->entry.b.init->heat[0x10],
            half(p+0x640),word(p+0x564),p[0x1650],word(p+0x16c4),word(p+0x2f4),
            half(p+0x54a),word(p+0x54c),half(p+0x3ac));
    }
#endif
    const int r704_lethal=rank==1&&effect==0x12&&r704_float_lethal_triangle(enemy,player);
    const int triangle = call->phase==5&&effect==0x12&&word(p+0x564)==0x20f?
        call->reacted&&call->effect==effect&&gh_enemy_r101_em0f_kick_post(enemy,player):
        triangle_take_supported(enemy, p, effect);
    const int em56_wake=effect==0x2a&&rank>=1&&rank<=5&&em56_wake2a_contact(enemy,player);
    const int heat_contact=em56_wake||r103_give2a_contact(enemy,player,effect,(int32_t)word(body->bytes+0x4c));
    const int street_expiry=heat_contact&&enemy->entry.b.work&&enemy->entry.b.work->room==0x101&&
        word(p+0x564)==0x200&&(word(p+0x16d4)&0x400u)&&word(player->bytes+0x2f4)==0x10900u;
    const int side_expiry=heat_contact&&rank==5&&side_md0_exhaustion(enemy,p,player);
    const int side_landed=side_expiry&&word(p+0x2f4)==0x10102u;
    if(side_expiry&&call->phase<5&&(!(number(p+0x1734)<=0)||!(number(p+0x1740)<=0)||
       !(number(p+0x17cc)<=0)||p[0x17bd]!=1||p[0x17bc]!=1||
       word(p+0x16e8)>(call->phase<3?195u:200u)||
       (call->phase<3?(word(p+0x17b4)!=12||(side_landed?word(p+0x17ac)!=0:
          (!half(p+0x54a)||half(p+0x54a)>5||word(p+0x17ac)!=half(p+0x54a)+24u))):
          (half(p+0x54a)||word(p+0x17b4)!=5||(side_landed?word(p+0x17ac)!=0:
           (!word(p+0x17ac)||word(p+0x17ac)>5))))))return stop(frontier,0x20a178);
    if(street_expiry&&((!side_expiry&&!street_md0_exhaustion_swing(enemy,p,player))||
       !registered_heat_exhaustion_contact(enemy,player,effect,(int32_t)word(body->bytes+0x4c))||
       (call->phase<5&&word(p+0x2f4)!=0x11500u)))return stop(frontier,0x20a178);
    const int r105_exhaustion=heat_contact&&rank==2&&enemy->entry.b.work->room==0x105&&
        word(player->bytes+0x2f4)==0x10900u&&!body->state->heat[0x10];
    const int card_exhaustion=heat_contact&&enemy->entry.b.work->room==0x101&&
        word(p+0x564)==0x227&&word(player->bytes+0x2f4)==0x10900u;
    const int falling_exhaustion=card_exhaustion&&rank==5&&north_fall_exhaustion(enemy,p,player);
    const int combo_expiry=card_exhaustion&&rank==5&&wave4_attack_expiry(&enemy->entry.initialize.model.model);
    if(card_exhaustion&&call->phase<5&&(!(number(p+0x1734)<=0)||!(number(p+0x1740)<=0)||
       (falling_exhaustion?word(p+0x2f4)!=0x10701u:
        !(number(p+0x17cc)<=0)||(combo_expiry?(word(p+0x2f4)!=0x11600u&&word(p+0x2f4)!=0x11500u):
          !rank||rank>2||word(p+0x2f4)!=0x10101u))||
       (call->phase<2&&(word(p+0x17b4)!=12||word(p+0x17ac)!=half(p+0x54a)+24u))))
        return stop(frontier,0x20a178);
    const int balcony_activation=heat_contact&&half(player->bytes+0x2f4)==0x800&&
        word(p+0x564)==0x227&&gh_enemy_entry_model_is_r103_balcony(&enemy->entry.initialize.model.model);
    const int default_activation=balcony_activation||(heat_contact&&enemy->entry.request.object_kind==0x202&&
        (enemy->entry.request.dependency_kind==0x200||enemy->entry.request.dependency_kind==0x203)&&
        half(player->bytes+0x2f4)==0x0800);
    const int street_heat=heat_contact&&street_md2_activation(enemy,player);
    if(street_heat&&call->phase<5&&(rank!=5||word(p+0x2f4)!=0x11500u||
       !(number(p+0x1734)<=0)||!(number(p+0x1740)<=0)||!(number(p+0x17cc)<=0)||
       p[0x17bd]!=1||p[0x17bc]||word(p+0x16e8)>(call->phase<3?195u:200u)||
       (call->phase<3?(!half(p+0x54a)||half(p+0x54a)>half(p+0x548)):
          (!word(p+0x17ac)||word(p+0x17b4)!=5||
           (half(p+0x54a)?word(p+0x17ac)!=half(p+0x54a)+5u:word(p+0x17ac)>5)))))
        return stop(frontier,0x20a178);
    const int md2_activation=heat_contact&&r103_arena_em0a(enemy,p)&&half(player->bytes+0x2f4)==0x0800;
    const int arena_expiry=heat_contact&&r103_arena_em0a(enemy,p)&&half(player->bytes+0x2f4)==0x0900;
    const int side_md2_expiry=heat_contact&&enemy->entry.request.appearance==6&&word(p+0x564)==0x20a&&
        registered_md2_exhaustion(enemy,p,player);
    if(side_md2_expiry&&call->phase<5&&(rank!=5||word(p+0x2f4)!=0x11500u||p[0x17bc]||p[0x17bd]!=1||
       !(number(p+0x1734)<=0)||!(number(p+0x1740)<=0)||!(number(p+0x17cc)<=0)||
       (call->phase<3?(half(p+0x54a)<=5||word(p+0x16e8)>195u||word(p+0x17ac)!=half(p+0x54a)+24u):
          (!half(p+0x54a)||word(p+0x17ac)!=half(p+0x54a)+5u||word(p+0x17b4)!=5))))
        return stop(frontier,0x20a178);
    const int arena_melee_expiry=arena_expiry&&(word(p+0x16d4)&0x400u);
    const int arena_landed_expiry=arena_expiry&&!half(p+0x54a)&&word(p+0x2f4)==0x10102u;
    if(arena_landed_expiry&&(!rank||rank>3||!(number(p+0x1734)<=0)||!(number(p+0x1740)<=0)||
       (call->phase<3?(!word(p+0x17ac)||word(p+0x17b4)!=12):(word(p+0x17ac)||word(p+0x17b4)!=5))))
        return stop(frontier,0x20a178);
    const int grab_expiry=arena_expiry&&arena_md2_exhausted_grab(enemy,p);
    const int lethal_expiry=grab_expiry||(arena_expiry&&rank==3&&word(p+0x2f4)==0x10101u&&
        half(p+0x54a)<=5&&registered_md2_exhaustion(enemy,p,player));
    if(lethal_expiry&&(rank!=3||!(number(p+0x1734)<=0)||!(number(p+0x1740)<=0)||
       !(number(p+0x17cc)<=0)||word(p+0x16e8)>(call->phase<3?195u:200u)||
       (call->phase<3?(!half(p+0x54a)||word(p+0x17ac)!=half(p+0x54a)+24u):
        (half(p+0x54a)||word(p+0x17b4)!=5))))return stop(frontier,0x20a178);
    if((md2_activation||arena_expiry)&&!arena_landed_expiry&&!lethal_expiry&&call->phase<5&&(!rank||rank>3||
       word(p+0x2f4)!=(md2_activation||arena_melee_expiry?0x11500u:0x10101u)||
       !(number(p+0x1734)<=0)||!(number(p+0x1740)<=0)||!(number(p+0x17cc)<=0)||
       (call->phase<3?(half(p+0x54a)<=5||(rank==3&&word(p+0x16e8)>195)):
          (!half(p+0x54a)||word(p+0x17ac)!=half(p+0x54a)+5u||word(p+0x17b4)!=5))))
        return stop(frontier,0x20a178);
    const int card_activation=default_activation&&!balcony_activation&&word(p+0x564)==0x227&&
        enemy->entry.request.entry_number==9;
    const int placed_activation=default_activation&&word(p+0x564)==0x227&&placed_em27_activation(enemy,player);
    if(placed_activation&&call->phase<5&&(rank!=5||(word(p+0x2f4)!=0x14b00u&&word(p+0x2f4)!=0x11600u)||
       !(number(p+0x17cc)<=0)||word(p+0x16e8)>(call->phase<3?195u:200u)))return stop(frontier,0x20a178);
    const int r105_activation=default_activation&&word(p+0x564)==0x227&&
        gh_enemy_entry_model_is_r105_em27(&enemy->entry.initialize.model.model);
    const int wave4_activation=default_activation&&rank==5&&(word(p+0x2f4)==0x11500u||word(p+0x2f4)==0x14200u)&&
        gh_enemy_entry_model_is_r101_wave4(&enemy->entry.initialize.model.model)&&
        registered_default_heat_activation(enemy,player)&&word(p+0x16e8)<=(call->phase<3?195u:200u);
    const int em27_activation=balcony_activation||card_activation||placed_activation||r105_activation||wave4_activation;
    const int stun_activation=card_activation&&rank==5&&word(p+0x2f4)==0x10f01u&&
        (call->phase>=2||word(p+0x17ac)!=half(p+0x54a))&&
        card_stun_activation_clip(enemy,p)&&word(p+0x17b4)==(call->phase<3?6u:5u)&&
        word(p+0x16e8)<=(call->phase<3?195u:200u);
    if(em27_activation&&!stun_activation&&call->phase<5&&
       ((card_activation&&word(p+0x2f4)!=0x11600u)||!(number(p+0x17cc)<=0)||
       (!call->phase&&half(p+0x17ca)&&(half(p+0x3ac)&0x100u))))return stop(frontier,0x20a178);
    /* Mode 1 reaches the pressure increment only at rank three and up.
     * Keep unverified pressure, armor and lethal paths before the HP write. */
    if(balcony_activation&&call->phase<5&&((rank!=5&&rank!=3)||
       word(p+0x16e8)>(call->phase<3?195u:200u)))return stop(frontier,0x20a178);
    if(default_activation&&call->phase<5&&(!rank||(rank>2&&!stun_activation&&!balcony_activation&&!placed_activation&&!wave4_activation)||
       (p[0x2f6]!=1&&!(r105_activation&&!p[0x2f6]))||
       !(number(p+0x1734)<=0)||!(number(p+0x1740)<=0)||
       (call->phase<3?half(p+0x54a)<=5:(!half(p+0x54a)||word(p+0x17ac)!=half(p+0x54a)+5u||
        word(p+0x17b4)!=5))))return stop(frontier,0x20a178);
    const int approach_wake=heat_contact&&word(body->bytes+0x4c)==10&&!enemy->entry.b.init->heat[0x10]&&
        !em56_wake&&!r103_md0_wake_kick(enemy,player,effect,10);
    /* EM56's selector 2 does not use MD0's rank 2/5 approach lanes. */
    if(heat_contact&&!em56_wake&&word(body->bytes+0x4c)==10&&call->phase<5&&
       ((approach_wake?(rank!=5||word(p+0x16e8)>(call->phase<3?180u:200u)):rank!=2)||word(p+0x2f4)==0x0101u||
        (!call->phase&&(half(p+0x54a)<=10||number(p+0x1734)>0||number(p+0x1740)>0))||
        (call->phase==3&&(!half(p+0x54a)||word(p+0x17ac)!=half(p+0x54a)+10u||
         word(p+0x17b4)!=10))))return stop(frontier,0x20a178);
    const int back_circle=back_circle_contact(enemy,player,effect);
    const int twin_command=(effect==0x22||effect==0x1c)&&r103_boss_player_strike_target(enemy,p);
    const int standing_take=(twin_command?(rank==3||rank==5):rank==1)&&(effect==0x19||effect==0x22||effect==0x1c)&&
        r103_standing_take(enemy,player,effect);
    if(standing_take&&twin_command&&call->phase<5&&
       (!twin_command_sample(enemy,p,effect==0x1c,0)||word(p+0x16e8)>(call->phase<3?180u:200u)))
        return guarded_damage_stop(frontier,0x20a178,"twin_command_receiver",__func__,__LINE__,
            call,&enemy->entry,body,source,player,rank);
    const int evade=effect==0x18&&rank==2&&twin_evade_strike(enemy,player);
    if(evade&&call->phase<5){
        const unsigned hp=half(p+0x54a);
        if(!twin_evade_receiver(p)||
           p[0x17b9]!=1||p[0x17ba]!=2||p[0x17bb]!=1||p[0x17bc]||p[0x17bd]!=1||p[0x17c1]!=1||
           !(number(p+0x1734)<=0)||!(number(p+0x1740)<=0)||!isfinite(number(p+0x17cc))||number(p+0x17cc)>0||
           !isfinite(number(p+0x760))||!isfinite(number(p+0x5a8))||
           (call->phase&&call->effect!=effect)||(call->phase<3?hp<=8:
           (!hp||word(p+0x17ac)!=hp+8u||word(p+0x17b4)!=8)))return stop(frontier,0x20a178);
    }
    const int attached19=effect==0x19&&rank==2&&registered_em03_attached19(enemy,player,
        call->phase!=5?ATTACHED19_INPUT:call->reacted?ATTACHED19_HIT:ATTACHED19_COUNTER);
    if(attached19&&call->phase<5){
        if(call->phase<2&&word(p+0x2f4)==0x10101u&&!attached_previous_front_hit(p))return stop(frontier,0x20a178);
        const unsigned damage=half(p+0x3ac)&0x100u?20u:10u;
        if((!call->phase&&damage==20&&half(p+0x17ca))||!(number(p+0x1734)<=0)||
           !(number(p+0x1740)<=0)||!(number(p+0x17cc)<=0)||!isfinite(number(p+0x760))||
           !isfinite(number(p+0x5a8))||(call->phase&&call->effect!=effect)||
           (call->phase<3?half(p+0x54a)<=damage:(!half(p+0x54a)||
             word(p+0x17ac)!=half(p+0x54a)+damage||word(p+0x17b4)!=damage)))return stop(frontier,0x20a178);
    }
    /* Original selector2 pressure starts at rank2 (20A7D0);
     *20CD00/20D574 below use the real rank for their separate probes.
     *The equipped Give19 producer and shared own-C1 receipt are unchanged. */
    const int em76_combo19 = effect == 0x19 && rank >= 1 && rank <= 5 && word(p + 0x564) == 0x276 &&
                             source == player && late_square_take(enemy, player);
    const int r102_combo19=effect==0x19&&rank>=1&&rank<=5&&source==player&&
        r102_registered_em00_combo19(enemy,player);
    const int combo19=(standing_take&&effect==0x19)||attached19||em76_combo19||r102_combo19;
    const int command7=standing_take&&effect==0x22;
    const int radial=standing_take&&effect==0x1c;
    if (source != player || half(player->bytes + 0x2fe) != 0x100 ||
        (effect != 7 && !triangle && !heat_contact && !back_circle && !standing_take && !attached19 && !em76_combo19 && !r102_combo19 && !evade)){
#ifdef GH_NATIVE_STARTUP_QA
        qa_stamp8_take("contact",enemy,p,body,source,owner,player,rank,call->phase,0,0,0,triangle);
        if(r100_stamp19(enemy,p)){
            const uint8_t *from=source&&source->bytes?source->bytes:NULL;
            const size_t bytes=from?source->size:0;
            fprintf(stderr,"QA_R100_TAKE_ENTRY_STOP {\"work_clock\":%u,\"effect\":%u,\"power\":%u,"
                "\"bank\":%u,\"program\":%u,\"take_flags\":%u,\"source_status\":0,"
                "\"source_is_player\":%u,\"source_bytes_same_player\":%u,\"source_size\":%zu,"
                "\"source_kind_known\":%u,\"source_kind\":%u,\"source_vtable\":%u,\"source_raw_vtable\":%u,"
                "\"source_dependency\":%u,\"source_stamp_known\":%u,\"source_stamp\":%u,\"source_state\":%u,"
                "\"body_owner_is_enemy\":%u,\"body_owner_bytes_same_enemy\":%u,\"source_is_owner\":%u,"
                "\"player_state\":%u,\"player_skill\":%u,\"receiver_state\":%u,\"receiver_hp\":%u}\n",
                word((const uint8_t *)enemy->entry.b.work+0x210),effect,word(body->bytes+0x4c),
                word(body->bytes+0x40),half(body->bytes+0x44),word(body->bytes+0x60),source==player,
                from&&from==player->bytes,bytes,(unsigned)(bytes>=0x300),bytes>=0x300?half(from+0x2fe):UINT16_MAX,
                source?source->original_vtable214:0,bytes>=0x218?word(from+0x214):0,
                bytes>=0x568?word(from+0x564):UINT32_MAX,(unsigned)(bytes>=0x642),
                bytes>=0x642?half(from+0x640):UINT16_MAX,bytes>=0x2f8?word(from+0x2f4):0,
                owner==&enemy->entry.object.view,owner&&owner->bytes==p,source==owner,
                word(player->bytes+0x2f4),word(player->bytes+0x5e8),word(p+0x2f4),half(p+0x54a));
        }
#endif
        return guarded_damage_stop(frontier,0x20a178,"gh_enemy202_hit.contact_source_or_effect",
            __func__,__LINE__,call,&enemy->entry,body,source,player,rank);
    }

    /* The R100 EM03 receivers have the same original 0203 reaction probes.
     * The west formation enters through the actual Triangle effect. */
    /* 20D140 reads the published Take effect, not the player's current skill.
     * 10A438 fills Give parameters and 1FDFD8 copies them into the receiver;
     * the player may select another combo skill before this Take is consumed.
     * Keep the supported published parameter pairs independently authenticated. */
    const unsigned opening_square_program=half(body->bytes+0x44);
    const uint32_t opening_square_power=word(body->bytes+0x4c);
    const int opening_square_producer=
        ((opening_square_power==3||opening_square_power==4)&&opening_square_program==100)||
        (opening_square_power==6&&opening_square_program==10);
    const uint32_t dependency = word(p + 0x564);
    const int canonical_triangle=registered_default_triangle_owner(enemy,p,effect)||registered_room363_triangle_contact(enemy,p,effect);
    /* 20A5DC refreshes 17AC only inside Take. Never admit that
     * intermediate value as another incoming kick at 20A178. */
    if(!call->phase&&triangle&&dependency==0x20f&&
       (word(p+0x2f4)==0x10101||word(p+0x2f4)==0x30101||
        (word(p+0x2f4)==0x10102&&word(p+0x17b4)==50))&&
       word(p+0x17ac)==half(p+0x54a))return stop(frontier,0x20a178);
    if(!call->phase&&canonical_triangle&&dependency==0x200&&enemy->timers.room_weapon_factory&&
       word(p+0x2f4)==0x10101&&word(p+0x17ac)==half(p+0x54a))return stop(frontier,0x20a178);
    const int heat_retake=canonical_triangle&&body->state->heat[0x10]&&
        (dependency==0x200||(dependency==0x202&&registered_md4_heat_kick(enemy,p)));
    const int street_heat_kick=heat_retake&&enemy->entry.b.work&&enemy->entry.b.work->room==0x101;
    if(!call->phase&&street_heat_kick&&dependency==0x202&&word(p+0x2f4)==0x10101&&
       word(p+0x17ac)==half(p+0x54a))return stop(frontier,0x20a178);
    const int attached=canonical_triangle&&dependency==0x203&&enemy->timers.held;
    const int finishing_swing=attached&&(word(p+0x2f4)==0x51600||word(p+0x2f4)==0x71600);
    const int combo_opening=attached&&(word(p+0x2f4)==0x31600||word(p+0x2f4)==0x41600);
    const int attached_swing=attached&&word(p+0x2f4)==0x14700;
    const int amplified_swing=attached_swing&&half(p+0x3ac)==0x900;
    const int pending_combo=finishing_swing&&word(p+0x16d4)==0x08000400u;
    if((amplified_swing||pending_combo)&&!call->phase&&half(p+0x17ca))return stop(frontier,0x20a178);
    const unsigned retake_power=(finishing_swing||amplified_swing||heat_retake)&&(half(p+0x3ac)&0x100u)?24u:12u;
    const unsigned retake_damage=heat_retake?2u*retake_power:retake_power;
    /* At rank one these OM361 recoveries enter the ordinary D140
     * threshold after CAC8. D398 has no rank-one draw. */
    const int attached_step=attached&&attached_walk_interrupt(enemy,p)&&
        (word(p+0x2f4)==0x500||attached_recovery_action(word(p+0x2f4)));
    const int attached_recovery=attached&&attached_recovery_action(word(p+0x2f4));
    const int attached_hurt=attached&&word(p+0x2f4)==0x10101u;
    const int attached_airborne=attached&&word(p+0x2f4)==0x10701&&half(p+0x3ac)==4&&
        (word(p+0x16d0)&~0x200u)==0x04201002u;
    const int attached_ground=attached&&(half(p+0x3ac)&8u)&&default_held_ground_sample(enemy,p);
    /* 20B65C adds the second grounded roll for every rank >= 3. */
    const int high_rank=rank>=3&&rank<=5;
    const int high_ground=high_rank&&attached_ground;
    const int high_air=high_rank&&attached_airborne;
    const int combo_pressure=high_rank&&(combo_opening||finishing_swing);
    const int attached_pressure=combo_pressure||attached_step||attached_swing||attached_airborne||attached_ground||pending_combo||
        (attached_hurt&&word(p+0x16d0)==0x04000002u);
    const int attached_fall=attached&&(word(p+0x2f4)==0x10701u||attached_ground);
    const int attached_spent_fall=attached_fall&&rank==1&&attached_spent_fall_take(enemy,p);
    const int attached_guard=attached&&word(p+0x16d0)==0x04202402u;
    /* The lethal Give12 table precedes CAC8 and D398. 20A524 replaces
     * the previous receipt once. 28FB88 clamps HP but retains raw 12. */
    const int heat_ground=heat_retake&&word(p+0x2f4)==0x10102u&&
        (call->phase<3||(!word(p+0x17ac)&&call->effect==0x12));
    const int heat_finish=heat_retake&&(word(p+0x2f4)==0x10101u||
        (street_heat_kick&&word(p+0x2f4)==0x11500))&&word(p+0x17b4)==12&&
        word(p+0x17ac)<=half(p+0x548)&&(call->phase<3?
          (half(p+0x54a)&&half(p+0x54a)<=24&&word(p+0x17ac)==half(p+0x54a)+24u):
          (!half(p+0x54a)&&word(p+0x17ac)&&word(p+0x17ac)<=24&&call->effect==0x12));
    const int last_kick=call->phase<3?(half(p+0x54a)&&half(p+0x54a)<=12):attached_clamped_hit(p);
    const int front_finish=attached_hurt&&last_kick;
    const int fall_finish=attached_spent_fall||(high_air&&last_kick);
    if(attached&&word(p+0x2f4)==0x0701u&&
       (call->phase<5||!call->reacted||call->effect!=0x12||(rank!=1&&rank!=2&&
         !high_ground&&!(half(p+0x3ac)==0x900&&word(p+0x17b4)==24&&
             (rank==3||(high_rank&&registered_em03_combo_sample(&enemy->entry,&enemy->motion.motion,p,0)))))))
        return stop(frontier,0x20a178);
    if(attached_guard&&(rank!=1||(call->phase&&call->effect!=effect)||
       (call->phase>=5&&(p[0x2f6]||call->reacted!=(word(p+0x2f4)==0x6f00u)))))
        return stop(frontier,0x20a178);
    if((heat_retake||attached)&&call->phase<5&&
       ((rank!=2&&!combo_pressure&&!(high_rank&&street_heat_kick)&&!(rank==3&&attached_pressure)&&!high_ground&&!high_air&&
         !(rank==1&&(heat_retake||finishing_swing||attached_recovery||attached_swing||attached_hurt||attached_guard||attached_fall)))||
        (!finishing_swing&&!combo_opening&&!attached_step&&p[0x2f6]!=1&&
         !(heat_retake&&(!word(p+0x2f4)||(street_heat_kick&&dependency==0x200&&word(p+0x2f4)==0x1000a00u))))||
        (attached_fall&&!attached_spent_fall&&call->phase<2&&word(p+0x17ac)==half(p+0x54a))||
        (attached_hurt&&call->phase<2&&!attached_previous_front_hit(p))||!(number(p+0x17cc)<=0)||
        !(number(p+0x1734)<=0)||!(number(p+0x1740)<=0)||
        (!front_finish&&!fall_finish&&!heat_finish&&!heat_ground&&(call->phase<3?half(p+0x54a)<=retake_damage:(!half(p+0x54a)||
         word(p+0x17ac)!=half(p+0x54a)+retake_damage||word(p+0x17b4)!=retake_power)))))
        return stop(frontier,0x20a178);
    const int opening_203 = attached19||(canonical_triangle&&(dependency==0x202||dependency==0x203))||
        r100_stamp19(enemy,p)||em03_punch(enemy,p,effect)||(triangle&&
        (r100_at2_em03(enemy,p)||r100_west_em02_em03(enemy,p)||(dependency==0x203&&r103_arena_punch_target(enemy,dependency))));
    const int west_em00=triangle&&((canonical_triangle&&dependency==0x200)||r100_west_em00(enemy,p));
    const int stamp8_square_contact=effect==7&&rank==2&&opening_square_producer&&
        r100_stamp8(enemy,p)&&enemy->entry.request.object_kind==0x202&&
        enemy->entry.request.dependency_kind==0x200&&enemy->entry.request.entry_number==8&&
        enemy->entry.object.view.original_vtable214==0x4479c8&&word(p+0x214)==0x4479c8&&
        half(p+0x2fe)==0x202&&p[0x1650]==5&&!word(p+0x16c4)&&
        !word(body->bytes+0x40)&&word(body->bytes+0x60)==3&&
        player->size>=0x15f8&&player->original_vtable214==0x41d220&&
        word(player->bytes+0x214)==0x41d220&&
        (word(player->bytes+0x2f4)==0x00000b00u||word(player->bytes+0x2f4)==0x00010b00u)&&
        !word(player->bytes+0x5fc)&&!body->state->heat[0x10];
    const int opening_200 = r100_stamp20(enemy,p)||
        (triangle&&(r100_stamp8(enemy,p)||r103_first_wave_em00(enemy)))||
        (heat_contact&&r103_first_wave_em00(enemy))||west_em00||stamp8_square_contact||(standing_take&&!twin_command);
    const int opening_pair = opening_203 || opening_200;
    const uint32_t opening_move=word(p+0x2f4);
    if(stamp8_square_contact&&!call->phase&&
        (opening_move!=0x00011500u||word(p+0x16d0)!=0x04200202u||
         word(p+0x16d4)!=0x08000400u||!ordinary_square_sequence(p))){
#ifdef GH_NATIVE_STARTUP_QA
        qa_stamp8_take("entry-shape",enemy,p,body,source,owner,player,rank,call->phase,
            UINT32_MAX,UINT32_MAX,opening_pair,triangle);
#endif
        return stop(frontier,0x20a178);
    }
    const int opening_square_followup=opening_move==0x00011800u&&rank==3&&
        word(p+0x16d0)==0x04200002u&&word(p+0x16d4)==0x08000400u&&
        !half(p+0x3ac)&&!word(p+0x16ec);
    const int opening_square_collateral=r100_stamp20(enemy,p)&&opening_move==0x00011500u&&rank==3&&
        word(p+0x16d0)==0x04200002u&&word(p+0x16d4)==0x08000400u&&
        half(p+0x3ac)==0x0840u&&!word(p+0x16ec);
    const int pressured_square=effect==7&&twin_pressure_square(enemy,body,player,rank);
    const int thrust_square=pressured_square&&half(p+0x2f4)==0x1700;
    if(effect==7&&rank>=3&&call->phase<5&&r103_boss_player_strike_target(enemy,p)&&
       (((word(p+0x2f4)==0x14b00u||word(p+0x2f4)==0x01016900u)&&
         ((word(p+0x16d0)&0x800u)||(int32_t)word(p+0x16ec)>0))||
        ((word(p+0x2f4)==0x11500u||word(p+0x2f4)==0x11600u||
          word(p+0x2f4)==0x10101u||word(p+0x2f4)==0x10d01u||
          word(p+0x2f4)==0x01010a00u||word(p+0x2f4)==0x01016900u||
          word(p+0x2f4)==0x10800u||word(p+0x2f4)==0x01011700u||word(p+0x2f4)==0x11700u)&&p[0x17bd]==1))){
        const unsigned power=word(body->bytes+0x4c)*(thrust_square?2u:1u);
        if(!pressured_square||(call->phase<3?half(p+0x54a)<=power:
            (!half(p+0x54a)||word(p+0x17ac)!=half(p+0x54a)+power||word(p+0x17b4)!=power)))
            return guarded_damage_stop(frontier,0x26ecd0,"twin_pressure_square",__func__,__LINE__,
                call,&enemy->entry,body,source,player,rank);
    }
    /* 20A78C tests selector 17BD and rank independently of the effect.
     * An interrupted 474/4A4 swing has selector one. Its 17B9 is zero,
     * so it reaches D140 without the secondary CD00 draw. */
    const int attached_punch=rank==3&&dependency==0x203&&effect==7&&opening_move==0x14700&&enemy->timers.held;
    if(attached_punch&&(!gh_enemy_timers_held_weapon(&enemy->timers)||
       !registered_default_contact_profile(enemy,p,effect,1)||(half(p+0x3ac)&~0x800u)||
       !registered_em03_swing_sample(&enemy->entry,&enemy->motion.motion,p,0)))return stop(frontier,0x20a178);
    const int opening_square_pressure = effect==7&&
        ((r100_stamp19(enemy,p)&&(opening_move==0x00001500u||opening_square_followup))||opening_square_collateral)&&
        !p[0x1650]&&!word(p+0x16c4)&&
        word(body->bytes+0x4c)==3&&word(player->bytes+0x2f4)==0x00010b00u&&
        !word(player->bytes+0x5e8);
    /* Actual R100 opening Square contact during stamp19's attack. The
     * 20D140 probe is shared; its reached threshold still needs the second
     * draw even when the original face test will decline the counter. */
    const int opening_square_contact=effect==7&&rank==1&&
        r100_stamp19(enemy,p)&&enemy->entry.request.object_kind==0x202&&
        enemy->entry.request.dependency_kind==0x203&&enemy->entry.request.entry_number==19&&
        enemy->entry.object.view.original_vtable214==0x4479c8&&word(p+0x214)==0x4479c8&&
        half(p+0x2fe)==0x202&&!p[0x1650]&&!word(p+0x16c4)&&
        opening_square_producer&&
        !word(body->bytes+0x40)&&word(body->bytes+0x60)==3&&
        (word(player->bytes+0x2f4)==0x00000b00u||word(player->bytes+0x2f4)==0x00010b00u)&&
        player->size>=0x15f8&&
        player->original_vtable214==0x41d220&&word(player->bytes+0x214)==0x41d220&&
        half(player->bytes+0x2fe)==0x100;
    const int opening_square_melee_counter=(opening_square_contact&&
        opening_move==0x00011500u&&word(p+0x16d0)==0x04200002u&&word(p+0x16d4)==0x08000400u)||stamp8_square_contact;
    /* The same published Take reaches20B05C while a registered default
     * counter is active. Its current skill may already name the next punch. */
    /* 20AF18/B02C/B05C do not read packed state or authored flag20000000.
     * The registered owner and retained Take select the same counter window. */
    const gh_actor_motion *guard_motion=&enemy->motion.motion;
    /* 23B39C can select 1500 at 23B3D0 once both clocks expire.
     * A new Take runs before Move replaces 39C. The committed action
     * carries phase zero but the sampled counter still owns bit 2000. */
    const int selected_punch=opening_move==0x1500u&&
        isfinite(number(p+0x173c))&&number(p+0x173c)<=0&&
        isfinite(number(p+0x600))&&number(p+0x600)<=0;
    const int approach_guard=rank==2&&effect==7&&(opening_move==0x01016900u||selected_punch)&&
        dependency==0x200&&r100_stamp8(enemy,p)&&
        enemy->entry.initialize.model.occurrence==0&&word(p+0x16c4)==3&&
        word(p+0x16d0)==0x24202602u&&guard_motion->sequence_time>=0&&
        guard_motion->sequence_time<guard_motion->motion.frames&&
        gh_enemy_entry_model_has_registered_resource(guard_motion->b.model)&&
        owned_reaction_invocation(enemy)&&arena_motion_sample(guard_motion,p,0x39c,3,1,0xc0);
    /* 20B140 probes the retained selector. At rank two 20B160 skips
     * the extra timer roll, including an unarmed MD0 already in 69. */
    const int active_em00_retake=opening_move==0x01016900u&&dependency==0x200&&
        enemy->entry.initialize.model.occurrence==0&&word(p+0x16d0)==0x04202402u&&
        half(p+0x3ac)==0xc0&&!enemy->timers.held&&!enemy->timers.loose;
    const int rank2_counter_retake=rank==2&&effect==7&&
        ((opening_move==0x01016900u&&dependency==0x202&&enemy->entry.initialize.model.occurrence==4)||
         active_em00_retake||approach_guard)&&
        registered_default_contact_owner(enemy,p,effect)&&registered_default_counter_owner(enemy,body,player);
    /* 20A7D0 and 20CEC4 share the recipient's selector and rank.
     * Authenticate its Take before using the rank-two profile. */
    const int hot_square=rank==2&&dependency==0x227&&effect==7&&body->state->heat[0x10]&&
        r105_combo_square(enemy,p,body,player,R105_INCOMING);
    const int r105_second_rank=rank==2&&dependency==0x227&&
        gh_enemy_entry_has_exchange_item(&enemy->entry)&&registered_em27_contact_owner(enemy,p)&&
        gh_enemy_entry_model_is_r105_em27(&enemy->entry.initialize.model.model)&&
        (registered_player_ledger(enemy,body,player)||hot_square)&&
        isfinite(number(p+0x760))&&isfinite(number(p+0x5a8));
    const int armed_guard=rank==2&&dependency==0x227&&effect==7&&registered_room363_guard(enemy)&&
        registered_player_take(enemy,body,player,0x202)&&isfinite(number(p+0x760))&&isfinite(number(p+0x5a8));
    const int expired_em27=dependency==0x227&&(rank==1||r105_second_rank||armed_guard)&&effect==7&&
        r105_expired_counter_take(enemy,p,body,player,0);
    const int ordinary_counter_retake=(rank2_counter_retake||(opening_square_contact&&opening_move==0x01016900u)||
        (rank==1&&(r103_md1_counter_retake(enemy,body,player)||registered_default_counter_owner(enemy,body,player)||
            (canonical_triangle&&isfinite(number(p+0x173c))&&number(p+0x173c)<=0))))&&
        /* 20AF18 reads2000; auxiliary pose bits such as0200 do not select
         * this parent. Keep the unimplemented special reaction arms out. */
        p[0x17bd]==1&&(word(p+0x16d0)&0x2000u)&&!(word(p+0x16d0)&0x804020u)&&
        word(p+0x16d4)==0x08000000u&&p[0x17bc]==1&&!body->state->heat[0x10]&&
        !word(player->bytes+0x5fc);
    const int heated_swing=effect==7&&rank==2&&dependency==0x200&&enemy->entry.b.work&&
        enemy->entry.b.work->room==0x105&&body->state->heat[0x10]==1&&
        em00_heat_sample(enemy,p,effect,call->phase<2);
    const int ordinary_punch = heated_swing||room_unarmed_punch(enemy,p,effect)||registered_em00_square_owner(enemy,p,effect)||
        registered_em02_combo_square(enemy,p,effect,rank,call->phase==3||call->phase==4);
    const int em0f_kick=dependency==0x20f&&triangle;
    const int side_em0f=em0f_kick||(dependency==0x20f&&r101_side_arena_punch(enemy,p,effect));
    /* 20CC04 rejects Give12 without a selector-1 roll. 432304
     * selects 20D51C; 20D7B4 declines at rank one. 431EF4 and 432028
     * reach 20CEC4, sharing the original rank-one CD00 roll. */
    const int turn_contact=word(p+0x2f4)==0x00014200u&&r101_key_carrier_punch(enemy,p,effect);
    const int card_turn=turn_contact&&registered_card_turn_square(enemy,player);
    if(turn_contact&&rank>=2&&!call->phase&&!card_turn)
        return guarded_damage_stop(frontier,0x20a178,"linked_turn_sample",__func__,
            __LINE__,call,&enemy->entry,body,source,player,rank);
    /* Skill 29 publishes Give12 through the same 1FDFD8 ledger during
     * an MD0 attack. 20A4CC still tests the sampled +3AC,
     * not the flags at the next +430 cursor. */
    const unsigned kick_flags=half(p+0x3ac),kick_power=kick_flags&0x100u?24u:12u;
    /* Give12 and Give07 can interrupt the same issued MD0 attack,
     * stride, idle, grab, dodge or stun. Only the pre-reaction action is
     * eligible here. The 0101 recoil uses its own Take path below. */
    /* Once 257D74 has issued 358 or 368, the same bit-8 arm remains
     * live through the authored interval. 20B630 tests stun after the roll. */
    const int rise_kick=triangle&&dependency==0x227&&
        (((rank==1||r105_second_rank)&&exchanged_grounded_rise(enemy,p,0x10d01))||
         (r105_second_rank&&r105_stunned_ground(enemy,p,0)));
    const unsigned pre_hit_hp=call->phase<3?half(p+0x54a):word(p+0x17ac);
    const int lethal_interruption=kick_power==12&&p[0x17bd]==2&&
        ((r105_second_rank&&word(p+0x2f4)==0x10101&&r105_second_recoil_kick(enemy,p,call->phase))||
         word(p+0x2f4)==0x14b00||(word(p+0x2f4)==0x11500&&dependency==0x227&&
         owned_reaction_invocation(enemy)&&md0_attack_tail_144(&enemy->motion.motion,p)))&&
        !p[0x622]&&!word(p+0x6ec)&&pre_hit_hp&&pre_hit_hp<=12&&pre_hit_hp<=half(p+0x548)&&
        (call->phase<3||(!half(p+0x54a)&&word(p+0x17b4)==12));
    /* 2146C4's DC/E4 turns are interrupted on the last published
     * sample. At rank two 20D7A8 precedes the 20CEC4 probe. */
    const int turning_kick=triangle&&dependency==0x227&&word(p+0x2f4)==0x01010800u&&
        enemy->motion.motion.blend_frames==5&&!kick_flags&&number(p+0x17cc)<=0&&
        r105_interrupted_sample(enemy,1);
    /* Standing attacks and the pre-catch part of 50C share the Take.
     * SEQ100 doubles the hit and skips both probes before D140. */
    const int standing_kick=triangle&&dependency==0x227&&!p[0x2f4]&&
        enemy->motion.motion.blend_frames==10&&number(p+0x17cc)<=0&&
        enemy->motion.motion.original_call.release_previous&&r105_interrupted_sample(enemy,1);
    /* 211F1C and 2120E8 can still be active when the kick lands.
     * The issued sample above authenticates each idle/turn or attack. */
    const uint32_t interrupted_action=word(p+0x2f4);
    const int second_attack=r105_second_rank&&standing_kick&&!(kick_flags&0x2cu)&&
        (interrupted_action==0x10000u||interrupted_action==0x30000u||
         interrupted_action==0x1500u||interrupted_action==0x1600u||
         interrupted_action==0x11500u||interrupted_action==0x11600u||
         interrupted_action==0x14b00u)&&pre_hit_hp>kick_power;
    const int interrupted_kick=triangle&&dependency==0x227&&(rank==1||rise_kick||second_attack||(r105_second_rank&&turning_kick))&&
        gh_enemy_entry_has_exchange_item(&enemy->entry)&&
        registered_player_ledger(enemy,body,player)&&gh_enemy_em27_triangle_take(enemy,p)&&
        number(p+0x1734)<=0&&number(p+0x1740)<=0&&
        (call->phase||kick_power!=24||!half(p+0x17ca))&&
        (lethal_interruption||(call->phase<3?half(p+0x54a)>kick_power:
           half(p+0x54a)&&word(p+0x17ac)==half(p+0x54a)+kick_power&&word(p+0x17b4)==kick_power))&&
        (standing_kick||r105_short_kick_sample(enemy,p,0)||rise_kick||turning_kick);
    /* 25EDF4 has already bound 370/378 or 380/388. A new Take on
     * that grounded sample goes through 20B630 even at zero HP. */
    const int balcony_attack=rank==2&&triangle&&dependency==0x227&&pre_hit_hp>kick_power&&
        gh_enemy_entry_model_is_r103_balcony(&enemy->entry.initialize.model.model)&&
        balcony_rank_two_sample(enemy,p,kick_flags);
    const int balcony_square_scope=dependency==0x227&&rank==5&&effect==7&&
        word(p+0x2f4)==0x14b00u&&gh_enemy_entry_model_is_r103_balcony(&enemy->entry.initialize.model.model);
    const int balcony_square_grab=balcony_square_scope&&balcony_grab_square_packet(enemy,player);
    if(balcony_square_scope&&(call->phase<5||call->phase==amplified_power_ready)){
        const int committed=call->phase==3||call->phase==4;
        /* Refuse unproved lethal/cue crossings before any Heat, HP or MT.
         * A suspended wall probe must still own the exact saved debit. */
        if(!balcony_square_grab||(!call->phase&&half(p+0x17ca))||
           (call->phase&&call->effect)||!isfinite(number(p+0x760))||!isfinite(number(p+0x5a8))||
           (committed?(!half(p+0x54a)||word(p+0x17ac)!=half(p+0x54a)+6u||word(p+0x17b4)!=6):
             (half(p+0x54a)<=6||half(p+0x54a)>half(p+0x548)||
              word(p+0x16d4)!=0x08000400u||
              (int32_t)(word(p+0x16e8)+((int32_t)word(p+0x16ec)<1?5u:0u))>200)))
            return guarded_damage_stop(frontier,0x20a178,"r103_grab_square",__func__,__LINE__,
                call,&enemy->entry,body,source,player,rank);
    }
    const int balcony_leap_scope=effect==0x12&&word(p+0x2f4)==0x14200u&&
        gh_enemy_entry_model_is_r103_balcony(&enemy->entry.initialize.model.model)&&
        ((half(p+0x3ac)&0x100u)||(enemy->entry.resource.file_extent>=0x1c0&&
          enemy->motion.motion.motion.offset==word(enemy->entry.resource.bytes+0x1b8)&&
          enemy->motion.motion.sequence_time>=22&&enemy->motion.motion.sequence_time<=31));
    const int balcony_critical_leap=balcony_leap_scope&&rank==5&&balcony_leap_critical_take(enemy,player);
    if(balcony_leap_scope&&(call->phase<5||call->phase==amplified_power_ready||
       call->phase==PRESSURE_CORE_SOUND||call->phase==PRESSURE_LOCAL_SOUND)){
        const int committed=call->phase==3||call->phase==4||
            call->phase==PRESSURE_CORE_SOUND||call->phase==PRESSURE_LOCAL_SOUND;
        if(!balcony_critical_leap||(!call->phase&&half(p+0x17ca))||
           (call->phase&&call->effect!=0x12)||!isfinite(number(p+0x760))||!isfinite(number(p+0x5a8))||
           (committed?(!half(p+0x54a)||word(p+0x17ac)!=half(p+0x54a)+24u||word(p+0x17b4)!=24):
             (half(p+0x54a)<=24||half(p+0x54a)>half(p+0x548))))
            return guarded_damage_stop(frontier,0x20a4e8,"r103_leap_critical",__func__,__LINE__,
                call,&enemy->entry,body,source,player,rank);
    }
    const int balcony_strike=balcony_square_grab||
        (dependency==0x227&&(rank==3||(rank==5&&triangle)||balcony_attack)&&balcony_player_strike(enemy,player));
    /* A new Give12 can reach 20A178 during the carrier's zero-HP
     * landing. 20A524 replaces the saved lethal HP with zero. */
    const int carrier_retake=triangle&&dependency==0x227&&!half(p+0x54a)&&
        (rank==3||rank==5)&&p[0x17b8]==2&&!word(p+0x708)&&!word(p+0x6f0)&&
        word(p+0x17ac)<=half(p+0x548)&&street_card_owner(&enemy->entry.initialize.model.model)&&
        registered_player_ledger(enemy,body,player)&&gh_enemy_em27_triangle_take(enemy,p);
    const int dead_kick=triangle&&dependency==0x227&&!half(p+0x54a)&&
        (balcony_strike||((((rank==2||rank==3)&&gh_enemy_em27_unarmed_exchange(enemy))||
         ((rank==1||r105_second_rank)&&gh_enemy_entry_model_is_r105_em27(&enemy->entry.initialize.model.model)))&&
         registered_player_ledger(enemy,body,player)&&gh_enemy_em27_triangle_take(enemy,p)));
    /* 25ED00 keeps the zero-HP Take body until the fade. 20A524
     * replaces the old two-point snapshot before 20B630 rolls. */
    const int north_retake=triangle&&dependency==0x227&&rank==5&&!half(p+0x54a)&&
        p[0x17b8]==2&&!word(p+0x708)&&!word(p+0x6f0)&&word(p+0x17ac)<=half(p+0x548)&&
        north_unarmed_sample(&enemy->motion.motion,p)&&!p[0x622]&&
        em27_mode_behavior(enemy->motion.motion.b.model,p,word(p+0x2f4)==0x10701u?0x04201102u:0x04200102u)&&
        word(p+0x16d4)==0x08000000u&&registered_player_ledger(enemy,body,player)&&gh_enemy_em27_triangle_take(enemy,p);
    const int repeated_kick=carrier_retake||north_retake;
    const int landed_em27=(repeated_kick||(dead_kick&&gh_enemy_entry_has_exchange_item(&enemy->entry)))&&
        word(p+0x2f4)==0x10102&&word(p+0x17b4)==12&&
        word(p+0x17ac)<=12&&!body->state->heat[0x10]&&!p[0x622]&&!word(p+0x6ec)&&
        exchange_landed_sample(enemy,p);
    /* 20B988 retains a lethal 0701 when another published Give12 arrives
     * on the falling interval. 20A5DC then snapshots the clamped HP. */
    const int lethal_follow=((repeated_kick&&half(p+0x3ac)==4)||(dead_kick&&gh_enemy_entry_has_exchange_item(&enemy->entry)))&&
        word(p+0x2f4)==0x10701&&word(p+0x17b4)==12&&
        word(p+0x17ac)<=12&&word(p+0x17ac)<=half(p+0x548)&&!body->state->heat[0x10]&&
        !word(p+0x6ec)&&registered_card_fall_interval(enemy,p);
    const int em27_kick=triangle&&dependency==0x227&&
        (rank==1||(r105_second_rank&&r105_second_recoil_kick(enemy,p,call->phase)))&&
        gh_enemy_em27_triangle_take(enemy,p)&&!(half(p+0x3ac)&0x12cu)&&
        !(word(p+0x16d0)&0x80e020u)&&!(word(p+0x16d4)&0x180040u)&&
        (word(p+0x2f4)==0x00010700u||word(p+0x2f4)==0x00010101u);
    /* 20A5DC refreshes the ledger between entry and the actual debit. */
    /* 20B65C adds the rank3 draw on this same issued358/368 get-up.
     * A positive stun timer is tested after both draws, not at admission. */
    const int released_kick=triangle&&dependency==0x227&&
        (rank==2||(rank==3&&exchanged_grounded_rise(enemy,p,0x10d01)))&&!body->state->heat[0x10]&&
        (word(p+0x16d4)&~1u)==0x08000000&&word(p+0x17b4)==12&&p[0x17b8]==2&&
        gh_enemy_em27_unarmed_exchange(enemy)&&gh_enemy_em27_triangle_take(enemy,p)&&
        word(p+0x17ac)<=half(p+0x548)&&(word(p+0x17ac)==half(p+0x54a)+12u||
        (call->phase==2&&word(p+0x17ac)==half(p+0x54a))||
        (call->phase>=3&&!half(p+0x54a)&&word(p+0x17ac)&&word(p+0x17ac)<=12));
    const int street_stun=(released_kick&&word(p+0x2f4)==0x10f01&&card_stun_interval(enemy,p))||
        (triangle&&dependency==0x227&&(rank==3||rank==5)&&gh_enemy_em27_street_stun_sample(enemy,p,0)&&
         gh_enemy_em27_triangle_take(enemy,p));
    const int armed_stun=triangle&&dependency==0x227&&(rank==2||rank==3)&&
        (word(p+0x16d0)&0x80u)&&attached_exchange_kick(enemy,p);
    const int stun_kick=street_stun||armed_stun||(triangle&&dependency==0x227&&rank==5&&card_stun_kick(enemy,p,0));
    const int balcony_heat_kick=triangle&&dependency==0x227&&body->state->heat[0x10]&&
        gh_enemy_entry_model_is_r103_balcony(&enemy->entry.initialize.model.model);
    /* 20A800 adds 20. Do not start this Take if the next operation
     * would require an unverified 26ECD0 pressure sound. */
    if(balcony_heat_kick&&call->phase<5&&((rank!=5&&rank!=3)||word(p+0x16e8)>(call->phase<3?180u:200u)))
        return stop(frontier,0x20a178);
    const int gate_rise=rank==5&&triangle&&dependency==0x227&&
        gh_enemy_entry_model_is_r101_gate_guard(&enemy->entry.initialize.model.model)&&
        gh_enemy_em27_triangle_take(enemy,p)&&word(p+0x17b4)==12&&
        word(p+0x17ac)<=half(p+0x548)&&(word(p+0x17ac)==half(p+0x54a)+12u||
        (call->phase==2&&word(p+0x17ac)==half(p+0x54a)));
    const int exchange_rise=(released_kick||gate_rise)&&exchanged_grounded_rise(enemy,p,0x10d01);
    /* 20A7B8 and 20A7D0 join at 20A7E4. The square probe still
     * uses 17B9 at 20CE78, independently of the pressure selector. */
    const int east_square=rank==3&&effect==7&&source==player&&
        enemy->entry.b.work&&enemy->entry.b.work->room==0x102&&half(p+0x640)==3&&p[0x1650]==1&&
        (word(p+0x16c4)==8||!word(p+0x16c4))&&gh_actor_motion_registered_md0_wave_counter(&enemy->motion.motion.b)&&
        registered_player_take(enemy,body,player,0x202)&&
        square_combo_packet(body)&&registered_em00_square_probe(enemy,p,effect,
            word(p+0x2f4),word(p+0x16d0),word(p+0x16d4));
    const int east_exchange=rank==3&&dependency==0x227&&p[0x17bd]==2&&
        r102_exchange_approach(enemy,p,body,player);
    /* 26B1E8 consumed the typed handle during the amplified knockdown.
     * The following Give12 still lands on the same MD0 falling row. */
    const int released_fall_kick=triangle&&dependency==0x227&&rank==3&&!body->state->heat[0x10]&&
        word(p+0x2f4)==0x10701u&&half(p+0x3ac)==4&&p[0x17b8]==2&&
        gh_enemy_em27_unarmed_exchange(enemy)&&gh_enemy_entry_has_exchange_item(&enemy->entry)&&
        gh_enemy_em27_triangle_take(enemy,p)&&registered_card_fall_interval(enemy,p)&&
        (call->phase>=3||registered_card_triangle_sample(enemy,p,CARD_INCOMING));
    /* 255CE0 can finish with the restored HP still in 17AC.
     * A new Give12 may land during the next 21FF40 wind-up. */
    const int released_grab_finish=triangle&&dependency==0x227&&rank==3&&word(p+0x2f4)==0x14b00&&
        word(p+0x16d4)==0x08000400u&&(word(p+0x16d0)&0x800u)&&word(p+0x17b4)==12&&
        word(p+0x17ac)<=half(p+0x548)&&
        (call->phase<3?(half(p+0x54a)&&half(p+0x54a)<=12&&word(p+0x17ac)==half(p+0x54a)+12u):
          (!half(p+0x54a)&&word(p+0x17ac)&&word(p+0x17ac)<=12))&&
        gh_enemy_entry_has_exchange_item(&enemy->entry)&&gh_enemy_em27_triangle_take(enemy,p)&&
        released_windup_sample(enemy,p,0x14b00u);
    const int released_finish=released_grab_finish||(triangle&&dependency==0x227&&rank==3&&!body->state->heat[0x10]&&
        word(p+0x2f4)==0x11600&&half(p+0x3ac)==0x8c0&&word(p+0x16d4)==0x08000400u&&
        word(p+0x17ac)&&word(p+0x17ac)<=12&&word(p+0x17b4)==12&&
        half(p+0x54a)==(call->phase<3?word(p+0x17ac):0)&&
        (word(p+0x16d0)&0x800u)&&card_behavior(p,0x04200002u)&&
        p[0x17b8]==2&&!p[0x622]&&p[0x17c3]<=1&&enemy->motion.motion.flags==2u*p[0x17c3]&&
        gh_enemy_em27_unarmed_exchange(enemy)&&gh_enemy_entry_has_exchange_item(&enemy->entry)&&
        gh_enemy_em27_triangle_take(enemy,p)&&owned_reaction_invocation(enemy)&&
        md0_attack_sample(&enemy->motion.motion,p,0x11600,0,0x8c0));
    const int released_critical=triangle&&dependency==0x227&&rank==3&&
        (half(p+0x3ac)==0x9c0||half(p+0x3ac)==0x940)&&gh_enemy_em27_unarmed_exchange(enemy)&&
        gh_enemy_em27_triangle_take(enemy,p)&&registered_card_triangle_sample(enemy,p,CARD_INCOMING);
    const int street_unarmed_take=triangle&&dependency==0x227&&(rank==2||rank==3)&&
        gh_enemy_em27_triangle_take(enemy,p)&&(r102_em27_unarmed_sample(enemy,p,CARD_INCOMING)||
         (rank==3&&word(p+0x16d4)==0x08000400u&&
          (word(p+0x2f4)==0x14b00u||word(p+0x2f4)==0x11600u)&&released_windup_sample(enemy,p,word(p+0x2f4))));
    const int post_stun_idle=triangle&&dependency==0x227&&rank==3&&
        gh_enemy_em27_triangle_take(enemy,p)&&released_post_stun_idle(enemy,p);
    const int card_triangle=released_critical||post_stun_idle||street_unarmed_take||released_finish||released_fall_kick||(east_exchange&&triangle)||exchange_rise||street_stun||(triangle&&
        (rank==2||(rank==3&&(word(p+0x2f4)==0x31600||word(p+0x2f4)==0x71600||
         word(p+0x2f4)==0x10500||word(p+0x2f4)==0x14700||word(p+0x2f4)==0x51600||word(p+0x2f4)==0x10701||word(p+0x2f4)==0x10d01||
         word(p+0x2f4)==0x10101)))&&attached_exchange_kick(enemy,p))||(triangle&&dependency==0x227&&
        (stun_kick||rank==1||rank==2||(balcony_strike&&word(p+0x2f4)==0x10701)||
         balcony_heat_kick||
         ((rank==3||rank==5)&&street_exchange_owner(&enemy->entry.initialize.model.model)&&
          (!body->state->heat[0x10]||(rank==5&&(gh_enemy_entry_model_is_r101_wave4(&enemy->entry.initialize.model.model)||word(p+0x2f4)==0x11500||
           word(p+0x2f4)==0x11600||word(p+0x2f4)==0x10101)))))&&
        gh_enemy_em27_triangle_take(enemy,p)&&registered_card_triangle_sample(enemy,p,CARD_INCOMING));
    const int r105_square=effect==7&&(rank==1||r105_second_rank)&&
        (body->state->heat[0x10]?hot_square:r105_combo_square(enemy,p,body,player,R105_INCOMING));
    /* 20A7D0 reaches 20A800 at rank two for selector two. 16EC
     * gates the +5 (ordinary punch) or +20 (kick) increase. */
    /* The next Give12 can land on the just-issued 39C even after
     * the original weapon was released. Selector two skips CAC8. */
    const int equipped_kick_guard=(rank==2||rank==3)&&triangle&&dependency==0x227&&
        (armed_em27_guard_kick(enemy,body,player,0)||(gh_enemy_em27_unarmed_exchange(enemy)&&
         r105_guard_kick(enemy,body,player,0)));
    const int em27_guard=equipped_kick_guard||(dependency==0x227&&(em27_uses_guard_clip(&enemy->entry.initialize.model.model,rank)?
        ((triangle||(rank==3&&effect==7))&&em27_guard_strike(enemy,player,0)):
        (rank==1||r105_second_rank)&&((triangle&&r105_guard_kick(enemy,body,player,0))||
         (effect==7&&r105_guard_square(enemy,body,player,0)))));
    const int r105_pressure=r105_second_rank&&(r105_square||expired_em27||em27_guard||interrupted_kick||em27_kick);
    /* 20A7B8 selects the rank-three threshold for the original MD2
     * selector one. The live wide kick keeps its row until 20B528. */
    const int carrier_pressure=(rank==3||rank==5)&&triangle&&effect==0x12&&
        word(p+0x2f4)==0x10101u&&word(p+0x16d0)==0x04200202u&&word(p+0x16d4)==0x08000000u&&
        gh_enemy_entry_model_is_r101_md2_carrier(&enemy->entry.initialize.model.model)&&
        registered_md2_player_contact(enemy,body,player)&&owned_reaction_invocation(enemy)&&
        md2_front_recoil_sample(&enemy->motion.motion,p);
    const int ordinary_md2_pressure_site=rank>=3&&effect==0x12&&r103_arena_em0a(enemy,p)&&
        (half(p+0x2f4)==0x0101||half(p+0x2f4)==0x6900||half(p+0x2f4)==0x0f01||
         (half(p+0x2f4)==0x1500&&!(half(p+0x3ac)&0x100u)));
    const int ordinary_md2_pressure=ordinary_md2_pressure_site&&rank==3&&
        (!call->phase||call->effect==0x12)&&r103_md2_ordinary_pressure_sample(enemy,body,player)&&
        (call->phase<3?(half(p+0x54a)>0&&half(p+0x54a)<=half(p+0x548)):
          (word(p+0x17ac)&&word(p+0x17ac)<=half(p+0x548)&&word(p+0x17b4)==12&&
           half(p+0x54a)==(word(p+0x17ac)>12?word(p+0x17ac)-12u:0u)));
    /* Reject an unsupported crossing before Heat, Take debit or MT. Lower
     * ranks keep 20A7C8's original no-pressure route. Pending cues use the
     * committed ledger above and the existing 40/41 request validation. */
    const uint32_t ordinary_md2_next=word(p+0x16e8)+((int32_t)word(p+0x16ec)<1?20u:0u);
    if(ordinary_md2_pressure_site&&call->phase<3&&(int32_t)ordinary_md2_next>200&&
       !ordinary_md2_pressure)return stop(frontier,0x20a178);
    const int md2_pressure=carrier_pressure||ordinary_md2_pressure||(rank==3&&triangle&&effect==0x12&&word(p+0x2f4)==0x14500u&&
        word(p+0x16d0)==0x04200002u&&word(p+0x16d4)==0x08000400u&&
        half(body->bytes+0x44)==10&&word(body->bytes+0x4c)==12&&
        registered_r103_md2_take_owner(enemy,body,player)&&
        arena_motion_sample(&enemy->motion.motion,p,0x8f0,10,4,0x800));
    /* 20A4E8 gives ranks one and two the same Heat. 20A7D0 starts
     * adding pressure for selector two at rank two, after doubling. */
    const int swing_square=effect==7&&source==player&&(rank==1||rank==2)&&
        exchanged_363_square(enemy,p,player,0);
    const int room_swing=rank==2&&effect==7&&room363_ordinary_strike(enemy,p,body,player,0);
    /* EM04/MD0 keeps selector 2 after TXE0. Give07 and Give12 share
     * the 20A7D0 threshold and 20CEC4 low-four-bit draw. */
    /* R102 EMS04 is the registered200->227 exchange. During the
     * original23F970 pre-attachment488 sample, selector2 still receives
     * ordinary Give07 pressure before20BB80 checks depleted HP. */
    const int r102_pickup_square =
        (rank == 1 || rank == 2) && effect == 7 && source == player && enemy->entry.b.work &&
        enemy->entry.b.work->room == 0x102 && half(p + 0x640) == 4 && !p[0x1650] &&
        registered_em27_contact_owner(enemy, p) && registered_player_take(enemy, body, player, 0x202) &&
        square_combo_packet(body) && word(body->bytes + 0x4c) == 3 && word(p + 0x2f4) == 0x17300u &&
        word(p + 0x16d0) == 0x04200002u && word(p + 0x16d4) == 0x08000000u &&
        arena_motion_sample_flags(&enemy->motion.motion, p, 0x488, 3, enemy->motion.motion.flags, 1, 0);
    const int selector_two_pressure =
        r102_pickup_square || em0f_kick || equipped_kick_guard || east_exchange ||
        (armed_guard && expired_em27) || room_swing || swing_square || balcony_strike || r105_pressure ||
        (em27_guard && (rank == 3 || rank == 5)) || card_triangle || card_turn || card_exhaustion ||
        em27_activation || (r105_exhaustion && dependency == 0x227) ||
        (effect == 7 && registered_card_square_motion(enemy, p));
    /* 20DA18 rolls against saved HP even when Give12 clamped the
     * current HP to zero. Both EM04 exchanges use selector two. */
    const int exchange_fall=card_triangle&&word(p+0x2f4)==0x10701u&&half(p+0x3ac)==4&&
        (balcony_strike||released_fall_kick||((rank==3||rank==5)&&!body->state->heat[0x10]&&
         street_exchange_owner(&enemy->entry.initialize.model.model)&&p[0x17b8]==2))&&
        registered_card_fall_interval(enemy,p);
    const int heat_recoil_finish=card_triangle&&balcony_heat_kick&&balcony_heat_recoil_finish(enemy,p);
    const int finish_card_kick=exchange_fall||exchange_rise||released_finish||heat_recoil_finish;
    if(card_triangle&&call->phase<5){
        const unsigned power=(half(p+0x3ac)&0x100u)?24u:12u;
        const unsigned damage=power*(body->state->heat[0x10]?2u:1u);
        /* An equal HP snapshot is valid only inside 20A5DC, never at entry. */
        if(call->phase<2&&(stun_kick||word(p+0x2f4)==0x10101u||word(p+0x2f4)==0x30101u||word(p+0x2f4)==0x10701u)&&word(p+0x17ac)==half(p+0x54a))
            return stop(frontier,0x20a178);
        if((!call->phase&&power==24&&half(p+0x17ca))||!(number(p+0x1734)<=0)||
           !(number(p+0x1740)<=0)||(!(number(p+0x17cc)<=0)&&!stun_kick&&!exchange_rise&&!r105_stunned_fall(enemy,p))||
           !isfinite(number(p+0x760))||
           !isfinite(number(p+0x5a8))||(call->phase<3?(!finish_card_kick&&half(p+0x54a)<=damage):
             ((!half(p+0x54a)||word(p+0x17ac)!=half(p+0x54a)+damage)&&
              !(finish_card_kick&&!half(p+0x54a)&&word(p+0x17ac)&&word(p+0x17ac)<=damage))||
             word(p+0x17b4)!=power))
            return stop(frontier,0x20a178);
    }
    const int em27_punch = r105_square||em27_guard||original_em27_punch(enemy,p,effect)||em27_kick||interrupted_kick||lethal_follow||landed_em27||card_triangle||
        balcony_strike||
        registered_heat_exhaustion_contact(enemy,player,effect,(int32_t)word(body->bytes+0x4c));
    const int boss_strike=(effect==7||triangle||heat_contact||back_circle||evade||twin_command)&&r103_boss_player_strike_target(enemy,p);
    const int twin_activation_thrust=heat_contact&&boss_strike&&rank==5&&
        registered_twin_thrust_activation(enemy,body,player);
    /* Reject a malformed active thrust before Heat, cooldown, HP or MT.
     * Give2A skips amplification and retains its fixed five-point loss. */
    if(heat_contact&&boss_strike&&word(p+0x2f4)==0x11700u&&(half(p+0x3ac)&0x100u)&&
       (!twin_activation_thrust||(call->phase<3?half(p+0x54a)<=5:
        (word(p+0x17b4)!=5||word(p+0x17ac)!=half(p+0x54a)+5u))))
        return guarded_damage_stop(frontier,0x20a4e8,"amplified_thrust_activation",__func__,
            __LINE__,call,&enemy->entry,body,source,player,rank);
    /* Give12 can cross 200 on the second kick during a front recoil.
     * Both twin dependencies take 26ED10 and the two cues at 26ED68.
     * Preserve the original motion and Take across both sound retries. */
    /* A positive stun timer blocks the counter after 26ECD0. The
     * preceding front recoil can still cross 200 and play both cues. */
    const int stunned_front=word(p+0x2f4)==0x10101u&&word(p+0x16d0)==0x04200082u&&
        isfinite(number(p+0x17cc))&&number(p+0x17cc)>0;
    const int twin_pressure_target=boss_strike&&triangle&&rank>=3&&rank<=5&&
        half(p+0x640)==dependency-0x214u&&enemy->entry.initialize.model.occurrence==3u+half(p+0x640)&&
        gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model)&&
        p[0x17bd]==1&&p[0x17c3]<=1&&gh_enemy_em14_triangle_contact(enemy,player);
    const gh_actor_motion *twin_motion=&enemy->motion.motion;
    const int twin_pair_pressure=twin_pressure_target&&twin_pair_pressure_sample(enemy,p);
    const int twin_pressure_contact=twin_pressure_target&&(word(p+0x16d0)==0x04200002u||stunned_front);
    const int twin_pressure_owner=twin_pressure_contact&&owned_reaction_invocation(enemy);
    const int twin_move_pressure=twin_pressure_target&&twin_movement_pressure(enemy,p);
    const int twin_evade_pressure=twin_pressure_contact&&word(p+0x2f4)==0x01010a00u&&
        word(p+0x16d4)==0x08001000u&&owned_reaction_invocation_flags(enemy,0x42u)&&
        gh_twin_rear_evade_sample(&enemy->motion.motion,p);
    const int twin_front_pressure=twin_pressure_owner&&word(p+0x2f4)==0x00010101u&&
        word(p+0x16d4)==0x08001000u&&front_recoil_pair_flags(&enemy->motion.motion,p,0x1248,half(p+0x3ac),2u*p[0x17c3]);
    const int twin_heat=boss_strike&&triangle&&body->state->heat[0x10]==1&&p[0x622]==1;
    const unsigned twin_loss=twin_heat?36u:24u;
    const int formation_amplified=boss_strike&&triangle&&!twin_heat&&rank>=2&&rank<=5&&
        word(p+0x2f4)==0x14200u&&(half(p+0x3ac)&0x920u)==0x920u&&(call->phase||!half(p+0x17ca));
    const int boss_amplified=formation_amplified||(boss_strike&&triangle&&
        (half(p+0x2f4)==0x1600||((rank>=2&&rank<=5)&&(half(p+0x2f4)==0x1500||half(p+0x2f4)==0x1700)&&
         ((half(p+0x3ac)&0x800u)||
          (word(p+0x2f4)==0x11500u&&(half(p+0x3ac)==0x180u||half(p+0x3ac)==0x141u)))))&&
        (half(p+0x3ac)&0x100u)&&(call->phase||!half(p+0x17ca)));
    if(boss_amplified&&(!(formation_amplified?registered_twin_retake(enemy,player,rank,0):
        registered_twin_amplified_take(enemy,body,player,rank))||
        (call->phase<=2&&half(p+0x54a)<=twin_loss)||
        ((call->phase==3||call->phase==4)&&(!half(p+0x54a)||
         word(p+0x17ac)!=half(p+0x54a)+twin_loss||word(p+0x17b4)!=24))))
        return guarded_damage_stop(frontier,0x20a4e8,"amplified_motion",__func__,
            __LINE__,call,&enemy->entry,body,source,player,rank);
    const int boss_guard_exit=boss_strike&&effect==7&&half(p+0x2f4)==0x6900&&p[0x2f6]==2;
    if(boss_guard_exit&&(!registered_boss_guard_take(enemy,body,player,rank)||
        (!call->phase&&half(p+0x54a)<=3)||
        (call->phase==3&&(!half(p+0x54a)||word(p+0x17ac)!=half(p+0x54a)+3u||
         word(p+0x17b4)!=3))))return stop(frontier,0x20a178);
    const int side_heat=heat_contact&&enemy->entry.b.work->room==0x101;
    const int escort_square=dependency==0x205&&rank==1&&effect==7&&escort_square_take(enemy,player,0);
    const int partner_square=escort_square||((dependency==0x208||dependency==0x21c)&&rank==1&&effect==7&&partner_square_take(enemy,player,0));
    const int em0b_square=dependency==0x20b&&rank==1&&effect==7&&em0b_melee_take(enemy,player,0);
    const int selector3_square=em0b_square||(dependency==0x252&&rank==1&&effect==7&&em52_wait_square(enemy,player,0));
    const int r400_square=rank==1&&effect==7&&source==player&&r400_wait_square_take(enemy,player,0);
    const int r200_triangle=triangle&&r200_em02_triangle(enemy,p)&&
        word(body->bytes+0x4c)==12&&half(body->bytes+0x44)==0xa&&rank==1&&
        word(player->bytes+0x2f4)==0x00010b00u;
    const int hit_probe_selector =
        !r400_idle_combo19_take(enemy, player, effect) &&
        (r102_combo19 || r402_wait_combo19_take(enemy, player, effect) || opening_pair ||
         (ordinary_punch && !boss_strike) || r102_at0b_em02_punch(enemy, p, effect) || r200_triangle ||
         side_heat || default_activation);
    /* 20A7D0 adds pressure for selector 2 at rank two before the HP check. */
    const int late_square =
        em76_combo19 || (effect == 7 && (rank == 1 || rank == 2) && source == player &&
                         (late_square_take(enemy, player) || r501_four_square_take(enemy, player)));
    const int r202_square=(r202_idle_punch(enemy,p,effect)||r202_attack_punch(enemy,p,effect))&&word(body->bytes+0x4c)==3&&
        rank==1&&!body->state->heat[0x10]&&source==player&&!word(player->bytes+0x5fc);
    const int r104_punch=r104_player_punch(enemy,p,effect)&&
        word(body->bytes+0x4c)==3&&rank==1&&!body->state->heat[0x10];
    /* The charge recovery, rear turn and early melee reach the same ordinary dep0250 probes. */
    const int r104_ordinary=r104_punch&&half(p+0x2f4)==0x1500&&p[0x2f6]==1&&r104_ordinary_punch_probes(p);
    const int r104_recovery=r104_punch&&(p[0x2f6]==5||p[0x2f5]==8||
        (p[0x2f5]==0x15&&half(p+0x3ac)==0x800));
    const int r104_square_brace=r104_punch&&r104_square_brace_is_exposed(p);
    const int r104_braced=r104_punch&&(p[0x2f5]==0x21||r104_square_brace);
    /* Give12 from default set1 ID29 uses the same original dep0250 probes
     * at the rear of the charge and during the melee ending contact. */
    const int em03_combo=half(p+0x2f4)==0x1600&&p[0x2f6]<=1;
    const int fast_melee=half(p+0x2f4)==0x1500&&p[0x2f6]==1&&half(p+0x3ac)==0x800&&
        (word(p+0x16d4)&0x400u);
    const int r104_triangle_recoil=half(p+0x2f4)==0x0101&&
        (p[0x2f6]==3||(p[0x2f6]==1&&!half(p+0x3ac)));
    const int falling=half(p+0x2f4)==0x0701&&p[0x2f6]==1&&
        (half(p+0x3ac)&0x12cu)==4&&
        !(word(p+0x16d0)&0x4000u)&&!(word(p+0x16d4)&0x100040u);
    /* 42EB00/42EB04 select 206588 (17B8=1). 20B9B0 tries 20DA18 before
     * 431504 -> 20BA0C preserves 0701p1 on a failed recovery. */
    const int pressure_retry=call->phase==PRESSURE_CORE_SOUND||call->phase==PRESSURE_LOCAL_SOUND;
    /* A landed Give12 can consume the final HP. Resume its pressure
     * sounds and 20B630 using the saved HP, without charging damage again. */
    const int landed_retry=!half(p+0x54a)&&(pressure_retry||call->phase==3)&&
        twin_ground_finish_state(p);
    const int live_twin=boss_strike&&triangle&&(half(p+0x54a)||landed_retry)&&
        (call->phase<5||(pressure_retry&&(half(p+0x2f4)==0x0701||landed_retry)));
    const int twin_fall=live_twin&&half(p+0x2f4)==0x0701&&(half(p+0x3ac)&4u);
    /* 20B528 tests SEQ8 first. 430FF0/430FF4 select 20B630.
     * A declined roll reaches 4311E4 -> 20B798 and restarts 0701. */
    const int twin_ground=live_twin&&(half(p+0x2f4)==0x0d01||half(p+0x2f4)==0x0701||word(p+0x2f4)==0x01030301u)&&(half(p+0x3ac)&8u);
    const int twin_interrupted=live_twin&&((half(p+0x2f4)==0x3c00&&(p[0x2f6]==11||p[0x2f6]==13||p[0x2f6]==14||
        (p[0x2f6]==17&&(half(p+0x3ac)&0x20u))))||
        (half(p+0x2f4)==0x4200&&p[0x2f6]==1&&(half(p+0x3ac)&0x20u)));
    const unsigned follow_loss=twin_ground&&twin_heat?18u:12u;
    const int landed_finish=twin_ground&&!twin_heat&&twin_ground_finish_state(p)&&half(p+0x54a)<=12&&
        (call->phase<3?gh_twin_live_fall_damage(p):
         (landed_retry&&word(p+0x17ac)&&gh_twin_lethal_fall_damage(p)&&call->effect==0x12));
    if(!formation_amplified&&(twin_fall||twin_ground||twin_interrupted)&&(!registered_twin_retake(enemy,player,rank,twin_ground)||
        (call->phase<3&&word(p+0x2f4)==0x10d01u&&half(p+0x3ac)==8&&!gh_twin_radial_damage(p))||
        (!landed_finish&&(call->phase<3?half(p+0x54a)<=follow_loss:
         (call->effect!=0x12||!half(p+0x54a)||word(p+0x17ac)!=half(p+0x54a)+follow_loss||word(p+0x17b4)!=12)))))
        return guarded_damage_stop(frontier,0x20a7e0,"twin_retake",__func__,
            __LINE__,call,&enemy->entry,body,source,player,rank);
    /* 20A7B8 charges pressure before 20B528 tests SEQ4/8. A retry
     * must still own the validated 5E0/5E8 and the committed Give12. */
    unsigned twin_variant=0;
    const gh_em27_short_attack *swing=twin_pressure_owner&&word(p+0x2f4)==0x11500u?
        gh_twin_interrupted_strike(twin_motion,p,&twin_variant):NULL;
    const int twin_stride_pressure=twin_pressure_contact&&word(p+0x2f4)==0x13c00u&&
        twin_paired_stride(enemy,p)&&gh_twin_fast_sample(twin_motion);
    /* 235338 holds the brace before the grab. A miss clears it
     * after the 26..30 Give and before the recovery at frame 55. */
    const int twin_grab_pressure=twin_pressure_owner&&word(p+0x2f4)==0x14b00u&&
        !p[0x436]&&twin_motion->motion.frames==66&&
        ((word(p+0x16d4)==0x08001400u&&twin_motion->sequence_time>=0&&twin_motion->sequence_time<26)||
         (word(p+0x16d4)==0x08001000u&&twin_motion->sequence_time>30&&twin_motion->sequence_time<55))&&
        arena_motion_sample_pair(twin_motion,p,0x1b4c,rank==5?0x1b54:0x1b50,10,2u*p[0x17c3],2,0);
    const int twin_swing_pressure=swing&&twin_variant==(rank==5)&&
        (word(p+0x16d4)&~0x400u)==0x08001000u&&!(half(p+0x3ac)&0x12cu)&&
        !p[0x436]&&twin_motion->sequence_time>=0&&twin_motion->sequence_time<swing->frames-1&&
        arena_motion_sample_pair(twin_motion,p,swing->row,swing->row+4+4*twin_variant,
            10,2u*p[0x17c3],swing->intervals,half(p+0x3ac));
    /* On a repeat Take 20A178 clears SEQ100 before charging pressure.
     * Only restore it for checking the original 21FD50 sample. Both
     * sound retries retain Give12, and 20D45C reads the cleared mask. */
    const unsigned combo_stamp=half(p+0x640);
    const int twin_combo_pressure=twin_pressure_owner&&!boss_amplified&&!twin_heat&&
        (word(p+0x16d4)&~0x400u)==0x08001000u&&
        twin_motion->flags==2u*p[0x17c3]&&!(half(p+0x3ac)&0x2cu)&&
        (!call->phase||(!(half(p+0x3ac)&0x100u)&&half(p+0x17ca)==10))&&
        ((word(p+0x2f4)==0x11600u&&
          gh_twin_combo_sample(twin_motion,p,combo_stamp,call->phase&&call->cleared_amplification))||
         (!word(p+0x2f4)&&word(p+0x16d4)==0x08001400u&&!call->cleared_amplification&&
          gh_twin_combo_end(twin_motion,p,combo_stamp)));
    /* 20A818 runs before the 20B128 guard roll. Both 26ECD0 cues
     * still belong to the sampled 23B084 guard, even on a refund. */
    const int twin_guard_pressure=boss_strike&&triangle&&half(p+0x2f4)==0x6900&&
        p[0x2f6]==1&&!word(p+0x16ec)&&word(p+0x16d0)==0x04202402u&&
        p[0x17c3]<=1&&!p[0x436]&&twin_motion->motion.frames==42&&
        twin_motion->sequence_time>=0&&twin_motion->sequence_time<41&&
        registered_boss_guard_take(enemy,body,player,rank)&&
        arena_motion_sample_flags(twin_motion,p,0x1b80,3,2u*p[0x17c3],0,0);
    const int twin_pressure=twin_pair_pressure||twin_guard_pressure||twin_front_pressure||twin_move_pressure||twin_evade_pressure||
        twin_stride_pressure||twin_grab_pressure||twin_swing_pressure||twin_combo_pressure||((twin_fall||twin_ground)&&
        (half(p+0x2f4)==0x0701||landed_finish)&&rank>=3&&rank<=5);
    const int amplified_pressure=boss_amplified&&rank>=3&&rank<=5;
    /* 20A818 issues 26ECD0 before the reaction. The sampled attack
     * or recoil still owns the Take across both sound requests. */
    const int falling_pressure=r105_second_rank&&!body->state->heat[0x10]&&
        half(p+0x3ac)==4&&r105_stunned_fall(enemy,p)&&registered_card_fall_interval(enemy,p);
    const int card_pressure=card_triangle&&(released_critical||post_stun_idle||street_unarmed_take||released_fall_kick||falling_pressure||
        attached_exchange_kick(enemy,p)||((rank==3||rank==5)&&
        street_exchange_owner(&enemy->entry.initialize.model.model)));
    const unsigned card_loss=(half(p+0x3ac)&0x100u?24u:12u)*(body->state->heat[0x10]?2u:1u);
    const int idle_move=!half(p+0x2f4)&&p[0x2f6]==1&&!half(p+0x3ac);
    /* The angry grab can take original contact before its SEQ bit 800.
     * Its authored brace is already active on that earlier frame. */
    const int braced_grab=half(p+0x2f4)==0x4b00&&p[0x2f6]==1&&
        (word(p+0x16d4)&0x400u);
    const int grab_windup=braced_grab&&half(p+0x3ac)==0x800;
    const int angry_grab_windup=braced_grab&&!half(p+0x3ac)&&
        (int32_t)word(p+0x16ec)>0&&(word(p+0x16d0)&0x800000u);
    const int brace_windup=r104_brace_is_exposed(p);
    /* 20A178's phase-zero contact gate has no exclusion for the original
     * dep0250 recovery at 00/6C/01. The unbraced Give12 uses its standing probes. */
    const int reverse_recovery=half(p+0x2f4)==0x6c00&&p[0x2f6]==1&&!half(p+0x3ac)&&
        (word(p+0x16d0)&0x80e420u)==0x400u&&!(word(p+0x16d4)&0x4180440u);
    const int r104_back_circle=back_circle&&grab_windup&&!p[0x2f7]&&
        r104_em03_damage_receiver(enemy,p)&&word(body->bytes+0x4c)==25&&
        rank==1&&!body->state->heat[0x10];
    const int r104_triangle=triangle&&r104_em03_damage_receiver(enemy,p)&&
        (r104_turn_is_exposed(p)||(!p[0x2f7]&&
         ((half(p+0x2f4)==0x1a00&&p[0x2f6]==5)||r104_triangle_recoil||falling||
          em03_combo||fast_melee||idle_move||grab_windup||angry_grab_windup||brace_windup||reverse_recovery)))&&
        word(player->bytes+0x5e8)==29&&
        word(body->bytes+0x4c)==12&&rank==1&&!body->state->heat[0x10];
    const int boss_recovery=r202_square||r104_recovery||r104_ordinary||r104_triangle||em27_punch;
    const int r200_em1a=triangle&&r200_em1a_triangle(enemy,p)&&word(body->bytes+0x4c)==12&&
        half(body->bytes+0x44)==0xa&&rank==1&&word(player->bytes+0x2f4)==0x00010b00u&&
        (word(p+0x2f4)==0x00010900u||word(p+0x2f4)==0x00010101u);
    const int counter_selector = r102_combo19 || r400_square || opening_200 || (ordinary_punch && dependency==0x200) || boss_strike||r200_em1a;
    const int arena_em0a=triangle&&r103_arena_em0a(enemy,p);
    const int arena_stun_airborne=arena_em0a&&effect==0x12&&number(p+0x17cc)>0;
    const int dead_airborne=triangle&&!half(p+0x54a)&&
        ((dependency==0x203&&r103_arena_punch_target(enemy,dependency))||arena_em0a||
         r103_first_wave_em00(enemy)||boss_strike);
    const int continuing_knockdown=(dead_airborne||arena_stun_airborne)&&
        half(p+0x2f4)==0x0701&&(half(p+0x3ac)&0x2cu)==4&&
        !(word(p+0x16d4)&0x100040u);
    const int heat_landing=rank==2&&effect==0x12&&source==player&&dependency==0x20a&&
        word(p+0x2f4)==0x10701&&body->state->heat[0x10]&&
        md2_heat_strike_take(enemy,body,player)&&md2_heat_landing(enemy,p);
    const unsigned md2_contact=heat_landing?MD2_GROUNDED_FALL:enemy->entry.request.object_kind==0x204?
        registered_r103_md2_reaction_take(enemy,body,player,rank):
        registered_md2_ground_contact(enemy,body,player,rank);
    /* Revalidate a suspended spent-B44 transaction before it can fall
     * through to a different reaction. The retained packet and C1 must
     * still be the same zero-saved rank5 MD2 contact on a counter retry. */
    const int spent_arena_md2=rank==5&&(effect==0x12||call->effect==0x12)&&
        r103_arena_em0a(enemy,p)&&half(p+0x2f4)==0x0102&&!half(p+0x54a);
    if(spent_arena_md2&&call->phase<5&&
       (md2_contact!=MD2_LANDED||(call->phase&&call->effect!=0x12)))
        return stop(frontier,call->phase?0x20a7e0:0x20a178);
    /* 20A818 calls 26ECD0 before the grounded counter, even if the
     * latest ordinary kick spent the remaining HP. Validate the retained
     * debit separately on either suspended sound request. */
    const int md2_ground_pressure=triangle&&md2_contact==MD2_GROUNDED_FALL&&
        (rank==3||rank==5)&&!body->state->heat[0x10]&&
        p[0x17bd]==1&&word(p+0x2f4)==0x10701u&&half(p+0x3ac)==0x218;
    /* 20A818 tests pressure before the 20BB40 zero-HP branch.
     * Both suspended sound calls still belong to the opening 8F0. */
    const int side_wide_pressure=rank==5&&triangle&&effect==0x12&&!body->state->heat[0x10]&&
        word(p+0x2f4)==0x14500u&&
        word(p+0x16d4)==0x08000400u&&p[0x17bd]==1&&!half(p+0x3ac)&&
        gh_enemy_entry_model_is_r101_slide_owner(&enemy->entry.initialize.model.model)&&
        registered_md2_player_contact(enemy,body,player)&&owned_reaction_invocation(enemy)&&
        side_pursuit_sample_owner(&enemy->motion.motion,p)&&
        arena_motion_sample_pair(&enemy->motion.motion,p,0x8f0,0x8f8,10,enemy->motion.motion.flags,4,0);
    const int em76_pressure=late_square && dependency==0x276 && p[0x17bd]==2 && rank>=2 && rank<=5;
    const int pressure_cue=em76_pressure||r102_pickup_square||exchange_rise||card_pressure||r105_pressure||md2_pressure||
        md2_ground_pressure||side_wide_pressure||balcony_strike||twin_pressure||amplified_pressure||attached_pressure||attached_punch;
    const int continued_fall=triangle&&(em0f_kick||lethal_follow||md2_contact==MD2_AIRBORNE||canonical_triangle||west_em00||r100_west_em02_em03(enemy,p))&&
        half(p+0x2f4)==0x0701&&p[0x2f6]==1&&!p[0x2f7]&&
        !half(p+0x54a)&&(half(p+0x3ac)&4u);

    /* A published Take can reach the original SEQ8 table after death began.
     * Certify the live registered native binding, not HP0 as a no-op. */
    const gh_actor_motion *dead_motion=&enemy->motion.motion;
    const gh_actor_model *dead_model=&enemy->entry.initialize.model.model;
    gh_motion_view dead_view;gh_bundle_entry dead_md;
    /* 20B630 draws once for ranks one and two. 20B6A0 then rejects
     * recovery with saved HP zero, including the original MD0/1 rows. */
    /* 20B65C skips the second draw only below rank three. Even a
     * zero-HP retake consumes it before 20B6A4 declines recovery. */
    const int default_repeat=(rank==3||((rank==4||rank==5)&&dependency==0x200&&
        unarmed_street_fall(enemy,p,0x04200002u)))&&
        (dependency==0x203||dependency==0x200)&&word(p+0x16d0)==0x04200002u&&
        word(p+0x17ac)<=12&&half(p+0x3ac)==0x208;
    const int arena_landing=canonical_triangle&&(rank==2||default_repeat)&&arena_landed_kick(enemy,p,player,0);
    const int ordinary_corpse=(em0f_kick&&word(p+0x2f4)==0x10102)||arena_landing||heat_ground||(canonical_triangle&&(rank==1||(rank==2&&rank_two_default_death_sample(enemy,player))))||
        (triangle&&(rank==1||rank==2||((rank>=3&&rank<=5)&&unarmed_street_fall(enemy,p,0x04200002u)))&&
         registered_md4_death_take(enemy,p,player));
    /* 20A524 overwrites 17AC with the current zero HP before 20B630.
     * A retry at the draw must never restore the previous lethal HP. */
    const int twin_corpse=boss_strike&&triangle&&word(p+0x2f4)==0x00010102u&&
        (call->phase<3||(!word(p+0x17ac)&&call->effect==0x12))&&registered_twin_retake(enemy,player,rank,1);
    const int corpse_sequence=(ordinary_corpse||landed_em27||md2_contact==MD2_LANDED||arena_landed_expiry||side_landed||twin_corpse)&&!half(p+0x54a)&&
        half(p+0x2f4)==0x0102&&(p[0x2f6]==1||arena_landing)&&!p[0x2f7]&&
        (half(p+0x3ac)&0x12cu)==8&&!(word(p+0x16d0)&0x80e020u)&&
        !(word(p+0x16d4)&0x180040u)&&dead_motion->bound&&dead_motion->complete&&dead_motion->sequence_valid&&
        !gh_enemy_bundle_find(enemy->entry.resource.bytes,enemy->entry.resource.file_extent,"MD",enemy->entry.initialize.model.occurrence,&dead_md)&&
        dead_model->script.bytes==dead_md.bytes&&dead_model->script.size==dead_md.size&&
        dead_model->motion_owner==dead_motion&&dead_motion->b.model==dead_model&&dead_motion->b.work==enemy->entry.b.work&&
        dead_motion->motion.bytes==dead_motion->b.resource&&dead_motion->motion.size==dead_motion->b.resource_bytes&&
        !dead_motion->b.borrowed_resource_owner&&!dead_motion->b.borrowed_resource_entry&&
        !dead_motion->b.borrowed_resource_pools&&!dead_motion->b.borrowed_resource_handle&&
        dead_motion->sequence_offset<=dead_motion->b.resource_bytes&&
        dead_motion->b.resource_bytes-dead_motion->sequence_offset>=0x18&&
        !memcmp(dead_motion->b.resource+dead_motion->sequence_offset,"SEQ\0",4)&&
        !gh_motion_open_mtb3(dead_motion->b.resource,dead_motion->b.resource_bytes,dead_motion->motion.offset,&dead_view);

    /* 20A4CC tests SEQ100 independently of the original optional8000 bit.
     * Use the same own-MD2/retained PL00 Take for the complete reaction tail. */
    /* Give07 reaches 20A574 directly. 20A578 clears bit 800000 after
     * doubling, while the 100 bit survives. Keep unrelated flags closed. */
    /* The contact can be published before the grab reaches its target.
     * 235Axx switches to 4C00 with the trigger bit still present when
     * 20A4CC reads the previous PL00 Give on the next enemy update. */
    const unsigned md2_sequence=half(p+0x3ac)&~0x8000u;
    /* 20A4E8 selects +4 Heat below rank five. 20A574 doubles Give07
     * and Give12, clearing the grab brace before the standing probes.
     * Authenticate before the first Heat grant and again on resume. */
    const int arena_charge_input=effect==0x12&&r103_arena_em0a(enemy,p)&&word(p+0x2f4)==0x31a00u;
    const int arena_charge_amplified=arena_charge_input&&rank==3&&
        registered_r103_md2_charge_critical(enemy,body,player);
    if(arena_charge_input){
        const int committed=call->phase==3||call->phase==4;
        if(!arena_charge_amplified||(!call->phase&&half(p+0x17ca))||
           (call->phase&&call->effect!=0x12)||
           (committed?(!half(p+0x54a)||word(p+0x17ac)!=half(p+0x54a)+24u||word(p+0x17b4)!=24):
             (half(p+0x54a)<=24||word(p+0x16e8)>180)))
            return guarded_damage_stop(frontier,0x20a4e8,"amplified_motion",__func__,
                __LINE__,call,&enemy->entry,body,source,player,rank);
    }
    /* A broken 8F0 must not drop into ordinary Heat before the
     * amplified Take has authenticated its owner and attack. */
    const int arena_forward45_site = rank == 1 && effect == 7 && source == player && enemy->entry.b.work &&
                                     enemy->entry.b.work->room == 0x103 &&
                                     enemy->entry.request.object_kind == 0x204 &&
                                     enemy->entry.request.dependency_kind == 0x20a &&
                                     word(p + 0x2f4) == 0x14500u && (md2_sequence & 0x100u);
    const int arena_forward45_square = arena_forward45_site && (call->phase || !half(p + 0x17ca)) &&
                                       r103_md2_forward45_square_sample(enemy, body, player, 0);
    if (arena_forward45_site && !arena_forward45_square)
      return guarded_damage_stop(frontier, 0x20a4e8, "amplified_motion", __func__, __LINE__, call,
                                 &enemy->entry, body, source, player, rank);
    const int arena_reverse_amplified=effect==0x12&&half(p+0x2f4)==0x4400;
    const int arena_md2_amplified=r103_arena_em0a(enemy,p)&&(md2_sequence&0x100u)&&
        (call->phase||!half(p+0x17ca))&&
        ((effect==0x12&&(half(p+0x2f4)==0x4b00||arena_reverse_amplified))||
         (effect==7&&half(p+0x2f4)==0x1500));
    if(arena_md2_amplified){
        const int committed=call->phase==3||call->phase==4;
        const unsigned power=word(body->bytes+0x4c)*2u;
        if((rank!=1&&rank!=2&&!(rank==3&&effect==0x12))||(arena_reverse_amplified&&rank!=3)||
           p[0x2f6]!=1||p[0x2f7]||
           (call->phase&&call->effect!=(effect==0x12?0x12:0))||
           !registered_r103_md2_amplified_take(enemy,body,player,0)||
           word(p+0x16d0)!=(effect==0x12&&!arena_reverse_amplified&&!committed?0x04a00002u:0x04200002u)||
           !isfinite(number(p+0x17cc))||number(p+0x17cc)>0||
           (committed?(!half(p+0x54a)||word(p+0x17ac)!=half(p+0x54a)+power||
                       word(p+0x17b4)!=power):half(p+0x54a)<=power))
            return guarded_damage_stop(frontier,0x20a4e8,"amplified_motion",__func__,
                __LINE__,call,&enemy->entry,body,source,player,rank);
    }
    /* SEQ100 doubles the retained Give12 at 20A578.
     * Active Heat at 28FB88 then doubles the HP loss. 20BF04
     * tests the sampled SEQ100 to choose the falling reaction. */
    const int arena_timed_input=effect==0x12&&rank==3&&r103_arena_em0a(enemy,p)&&
        word(p+0x2f4)==0x11500u&&(md2_sequence&0x100u);
    const int arena_ordinary_timed=arena_timed_input&&body->state&&!body->state->heat[0x10];
    const int arena_timed_verified=arena_timed_input&&((md2_heat_strike_take(enemy,body,player)&&
        md2_heat_critical_sample(&enemy->motion.motion,p,body->bytes))||
        (arena_ordinary_timed&&r103_md2_ordinary_timed_critical(enemy,body,player)));
    if(arena_timed_input&&(!arena_timed_verified||
       (arena_ordinary_timed&&((!call->phase&&half(p+0x17ca))||
        (call->phase&&call->effect!=0x12)||
        ((call->phase==3||call->phase==4)?
          (!word(p+0x17ac)||word(p+0x17ac)>half(p+0x548)||word(p+0x17b4)!=24||
           half(p+0x54a)!=(word(p+0x17ac)>24u?word(p+0x17ac)-24u:0u)):
          (!half(p+0x54a)||half(p+0x54a)>half(p+0x548)||
           /* A new clamped ordinary case has no verified 26ECD0 cue yet.
            * Reject that unsupported crossing before Heat, HP or MT. */
           (half(p+0x54a)<=24u&&(int32_t)(word(p+0x16e8)+
             ((int32_t)word(p+0x16ec)<1?20u:0u))>200)))))))
        return guarded_damage_stop(frontier,0x20a4e8,"amplified_motion",__func__,
            __LINE__,call,&enemy->entry,body,source,player,rank);
    const int arena_heat_critical=effect==0x12&&rank==3&&r103_arena_em0a(enemy,p)&&
        word(p+0x2f4)==0x11500u&&word(p+0x16d4)==0x08000400u&&
        (call->phase||!half(p+0x17ca))&&
        arena_timed_verified;
    const int north_timed=rank==5&&effect==0x12&&dependency==0x20a&&
        enemy->entry.b.work&&enemy->entry.b.work->room==0x101&&
        (call->phase||!half(p+0x17ca))&&registered_md2_player_contact(enemy,body,player)&&
        md2_melee_interruption(enemy,p);
    const int gate_md2_amplified=(rank==2||
        (rank==3&&effect==0x12&&word(p+0x2f4)==0x14400u))&&dependency==0x20a&&r102_stamp2(enemy,p)&&
        (md2_sequence&0x100u)&&(call->phase||!half(p+0x17ca))&&
        (word(p+0x2f4)==0x11500u||word(p+0x2f4)==0x14400u||word(p+0x2f4)==0x14b00u);
    if(gate_md2_amplified&&(call->phase<=2||call->phase==amplified_power_ready)&&
       (word(p+0x16d4)!=0x08000400u||!gate_md2_critical_sample(enemy,body,player,0)))
        return guarded_damage_stop(frontier,0x20a4e8,"amplified_motion",__func__,
            __LINE__,call,&enemy->entry,body,source,player,rank);
    const int md2_amplified=arena_forward45_square||arena_charge_amplified||gate_md2_amplified||north_timed||arena_heat_critical||arena_md2_amplified||
        (rank==2&&dependency==0x20a&&r105_md2_amplified_take(enemy,body,player))||
        (rank==1&&word(p+0x16d4)==0x08000400u&&
        ((effect==0x12&&word(p+0x2f4)==0x00011500u&&md2_sequence==0x900&&word(p+0x16d0)==0x04200002u&&
          registered_md2_player_contact(enemy,body,player))||
         (effect==7&&((word(p+0x2f4)==0x00014b00u&&md2_sequence==0x900)||
                     (word(p+0x2f4)==0x4c00u&&md2_sequence==0x901))&&
          (word(p+0x16d0)&~0x800100u)==0x04200002u&&
          registered_md2_combo_contact(enemy,body,player))));

    if (call->phase == 0) {
        const float drain = number(p + 0x770), cooldown = number(p + 0x54c);
        const float block = number(p + 0x1740), armor = number(p + 0x1734);
        const uint16_t hp = half(p + 0x54a);
        uint16_t flags = half(p + 0x3ac);
        if(hp<=5&&!arena_landed_expiry&&!side_expiry&&!lethal_expiry&&registered_heat_exhaustion_contact(enemy,player,effect,(int32_t)word(body->bytes+0x4c))&&
           !(hp&&rank==2&&registered_md2_exhaustion(enemy,p,player)&&word(p+0x17b4)==12&&
             word(p+0x17ac)==hp+24u&&!p[0x17bc]&&p[0x17bd]==1&&block<=0&&armor<=0))
            return stop(frontier,0x20a394);
        if ((!hit_probe_selector && !em0f_kick && !em27_punch && !expired_em27 && !boss_strike &&
             !em56_wake && !late_square && !r202_square && !r104_punch && !r104_triangle && !r104_back_circle &&
             !r200_em1a && !selector3_square && !partner_square && !r400_square && !r400_idle_combo19_take(enemy,player,effect) && !r704_lethal &&
             dependency != 0x20a) ||
            (effect == 7 && dependency == 0x20a && enemy->entry.request.object_kind == 0x204 &&
             half(p + 0x2f4) == 0x1401 && hp <= opening_square_power && md2_contact != R103_MD2_FLIP) ||
            (triangle && dependency == 0x20a && half(p + 0x2f4) == 0x0d01 && (flags & 8u) &&
             (md2_contact != MD2_GETUP || !isfinite(number(p + 0x17cc)))) ||
            (triangle && dependency == 0x20a && half(p + 0x2f4) == 0x0701 &&
             (flags == 0x218 || (rank == 2 && (flags & 8u) && body->state->heat[0x10] &&
                                 enemy->entry.b.work && enemy->entry.b.work->room == 0x105)) &&
             (md2_contact != MD2_GROUNDED_FALL || !isfinite(number(p + 0x17cc)))) ||
            /* A bad retained guard timer must fail before the HP debit.
             * A valid high-rank guard may reset this timer at 20B18C. */
            (dependency == 0x200 && effect == 0x12 && (opening_move & ~0x01000000u) == 0x16900u &&
             !isfinite(number(p + 0x173c))) ||
            (!hp && !continuing_knockdown && !continued_fall && !corpse_sequence) || hp >= 0x8000 ||
            !isfinite(drain) || drain > 0 || !isfinite(cooldown) || cooldown > 0 || !isfinite(block) ||
            !isfinite(armor)) {
#ifdef GH_NATIVE_STARTUP_QA
            qa_stamp8_take("phase0",enemy,p,body,source,owner,player,rank,call->phase,
                hit_probe_selector,ordinary_punch,opening_pair,triangle);
#endif
            return guarded_damage_stop(frontier,0x20a178,"phase0_contact",__func__,__LINE__,call,&enemy->entry,body,source,player,rank);
        }
        /* Standing, unamplified first wave. Refuse unverified knockdowns,
         * counters and lethal contacts before changing Heat, MT or HP. */
        const int standing19=opening_move==0x00010700u||opening_move==0x00010900u||
            opening_move==0x00011500u||opening_move==0x00010101u||r402_wait_combo19_take(enemy,player,effect)||r400_idle_combo19_take(enemy,player,effect);
        const int ordinary_stance=command7?
            opening_move==0x00011500u&&flags==0x840&&word(p+0x16d0)==0x04200002u&&
            word(p+0x16d4)==0x08000400u:standing19&&!flags;
        if(standing_take&&((!ordinary_stance&&!twin_command)||
            hp<=opening_square_power||block>0||armor>0||
            !isfinite(number(p+0x17cc))||number(p+0x17cc)>0||
            word(p+0x16d0)&0x846020u||word(p+0x16d4)&0x04080040u||
            (!twin_command&&!r400_idle_combo19_take(enemy,player,effect)&&(p[0x17b9]!=1||p[0x17ba]!=1||p[0x17bb]!=1||p[0x17bc]!=1||p[0x17bd]!=1))))
            return guarded_damage_stop(frontier,0x20a394,radial?"radial_thrust":command7?"command7_standing":"combo19_standing",__func__,__LINE__,
                call,&enemy->entry,body,source,player,rank);
        call->cleared_amplification=half(p+0x17ca)&&(flags&0x100u);
        if (half(p + 0x17ca)) flags &= (uint16_t)~0x100u;
        if ((word(p + 0x16d0) & 0x40000u) || block > 0 || armor > 0) {
            call->cleared_amplification=0;
            flags |= 0x100;
            put(p + 0x16d4, word(p + 0x16d4) | 0x8000u);
        }
        put_half(p + 0x3ac, flags);
        put_half(p + 0x17ca, 10);
        /* Native Give19 retains its real effect for208DC0 rank points,
         *271CF8 impact and the synchronous CORE01/121 consumers too. */
        if (triangle||heat_contact||back_circle||standing_take||attached19||em76_combo19||r102_combo19||evade) call->effect = effect;
        call->phase = 1;
    }
    if (call->phase == 1) {
        /* 430890[22h-1] selects 20A490 (zero Heat). */
        if (half(p + 0x54a)&&!heat_contact&&!command7) {
            gh_actor_motion_status status = gain_heat_002a9978(&enemy->entry.b, (back_circle||radial) ? 3.0f : (triangle||combo19||evade) ? 2.0f : 0.8f, frontier);
            if (status) return status;
        }
        call->phase = 2;
    }
    if (call->phase == 2 && (half(p + 0x3ac) & 0x100u)) {
        const int amplified_triangle = triangle && (r100_amplified_triangle_receiver(enemy,p) ||
            r103_first_wave_em00(enemy) || r103_arena_em0a(enemy,p) ||
            (p[0x2f6]==1&&r103_boss_player_strike_target(enemy,p)));
        const int boss_square = boss_strike && effect==7 && p[0x2f6]==1;
        /* EM03's authored attack can carry the original 20A4CC amplified flag. */
        const int opening_attack_contact = triangle && r100_stamp19(enemy,p) &&
            p[0x2f6]==1 && (half(p+0x3ac)&0x80u);
        const int r102_em00 = r102_close_em00_punch(enemy, p, effect);
        const int r101_square=p[0x2f6]==1&&
            (r101_key_carrier_punch(enemy,p,effect)||(em27_punch&&enemy->entry.b.work->room==0x101)||r101_side_arena_punch(enemy,p,effect));
        const int formation_capture = amplified_triangle && dependency == 0x202 &&
            r100_west_em02_em03(enemy,p) && p[0x2f5] == 0x18 && p[0x2f6] == 1;
        const int boss_heat=heat_contact&&boss_strike&&p[0x2f6]==1&&
            (p[0x2f5]==0x4b||(dependency==0x214&&p[0x2f5]==0x16)||twin_activation_thrust);
        const int east_square_windup=rank==1&&effect==7&&r102_east_em00_square(enemy,p)&&
            half(p+0x2f4)==0x4700&&p[0x2f6]==1&&!p[0x2f7]&&half(p+0x3ac)==0x900&&
            word(p+0x16d0)==0x04200002u&&word(p+0x16d4)==0x08000400u;
        /* Original20A4CC tests SEQ100, then awards Heat and doubles ordinary
         * Give power. The registered21FD50 row138 is the same caller branch. */
        const int card_combo=combo_expiry||em27_activation||(effect==7&&registered_card_combo_take(enemy,p));
        /* 20A4CC..20A574 tests SEQ100 and the published Take kind, not
         * EM00 versus EM03 or the current attack row.  Keep the same live
         * default owner, unarmed selectors and retained Give contract. */
        const int canonical_square=effect==7&&registered_default_contact_profile(enemy,p,effect,1);
        const int armed_square=em27_punch&&swing_square;
        const int balcony_combo=balcony_strike&&(amplified_triangle||balcony_square_grab)&&owned_reaction_invocation(enemy)&&
            ((word(p+0x2f4)==0x11600&&md0_attack_sample(&enemy->motion.motion,p,0x11600,0,half(p+0x3ac)))||
             (word(p+0x2f4)==0x14b00&&balcony_grab_critical(&enemy->motion.motion,p)));
        const int side_grab=triangle&&dependency==0x20f&&word(p+0x2f4)==0x14b00;
        const int late_amplified =
            late_square &&
            (dependency == 0x276 ||
             (dependency == 0x256 && gh_em56_attack_take_active(&enemy->motion.motion) &&
              (gh_em56_raised_swing(&enemy->motion.motion) ||
               gh_em56_ground_contact_clip(&enemy->motion.motion))));
        const int verified_motion =
            gh_enemy_r103_md2_jump_square(enemy,player,0)||
            em56_wake || late_amplified || r102_combo19 || r400_square || selector3_square || partner_square ||
            balcony_critical_leap || side_grab || thrust_square || balcony_combo || r105_square ||
            attached19 || card_turn || card_triangle || interrupted_kick || boss_amplified ||
            armed_square || card_combo || canonical_square || canonical_triangle || east_square_windup ||
            md2_amplified || (r200_triangle && p[0x2f5] == 0x15 && p[0x2f6] == 1) ||
            (r104_triangle && em03_combo) || boss_heat ||
            ((amplified_triangle || heat_contact || boss_square || opening_attack_contact || back_circle ||
              r102_em00 || r101_square || (r102_stamp2_punch(enemy, p, effect) && p[0x2f6] == 1)) &&
             p[0x2f5] == 0x15) ||
            formation_capture || ((r102_em00 || r101_square) && p[0x2f5] == 0x4b && p[0x2f6] == 1) ||
            (effect == 7 && r101_wave4_em27(enemy, p) && p[0x2f5] == 0x16 && p[0x2f6] == 1);
        if ((!verified_motion && (!r104_punch || r104_recovery || r104_braced)) ||
            (!late_amplified && !balcony_critical_leap && !balcony_square_grab && !canonical_square &&
             !canonical_triangle && !boss_amplified && !thrust_square && (p[0x2f4] || p[0x2f7])) ||
            !rank)
          return guarded_damage_stop(frontier, 0x20a4e8, "amplified_motion", __func__, __LINE__, call,
                                     &enemy->entry, body, source, player, rank);
        /* 20A4CC adds a separate Heat gain before switching on the hit kind. */
        gh_actor_motion_status status = gain_heat_002a9978(&enemy->entry.b, rank == 5 ? 1.0f : 4.0f, frontier);
        if (status) return status;
        call->phase = amplified_power_ready;
    }
    if (call->phase == 2 || call->phase == amplified_power_ready) {
        put(p + 0x17ac, half(p + 0x54a));
        uint32_t power_bits = word(body->bytes + 0x4c);
        if (call->phase == amplified_power_ready) {
            /* Give2A jumps to 20A578 and skips the default power doubling. */
            if(!heat_contact)power_bits <<= 1;
            put(p + 0x16d0, word(p + 0x16d0) & ~0x800000u);
        }
        int32_t power;
        memcpy(&power, &power_bits, sizeof(power));
        gh_actor_motion_status status = gh_enemy202_damage_0028fb88(enemy, player, power, frontier);
        if (status) return status;
        put(p + 0x17a4, word(p + 0x17a4) + (uint32_t)power);
        put(p + 0x17a8, word(p + 0x17a8) + (uint32_t)power);
        put(p + 0x17b4, (uint32_t)power);
        put(p + 0x1940, 0xbd4ccccd);
        /* 20A6F0 queues the extra bank1 SE only for the original list,
         * whose range starts at dependency 20A. Stamp19 falls through. */
        if (dependency == 0x20a || em0b_square || r202_square || r104_ordinary || r104_square_brace) {
            put(p + 0x17c4, 1);
            put_half(p + 0x17c8, 0x2a);
        }
        put(p + 0x54c, radial ? 0x41700000u : back_circle ? 0x41200000u : 0x40400000u);
        put(p + 0x16dc, 0); /* 26EE40(actor, 0, 0) */
        /* 20A7B8/20A7D0 converge at 20A7E4. Add pressure exactly once
         * before 26ECD0(actor,0) tests the default threshold of 200. */
        if(word(p+0x17ac)&&(((triangle||twin_command||approach_wake||east_square||opening_square_pressure||pressured_square||attached_punch||street_heat||street_expiry||md2_activation||arena_expiry||side_md2_expiry)&&p[0x17bd]==1&&rank>=3)||
                            ((selector_two_pressure||late_square||em56_wake)&&p[0x17bd]==2&&rank>=2))){
            const uint32_t increase=(int32_t)word(p+0x16ec)<1?(power>9?20u:5u):0u;
            const uint32_t total=word(p+0x16e8)+increase;
            if(increase)put(p+0x16e8,total);
            if((int32_t)total>200){
                if(!pressure_cue){call->phase=14;return stop(frontier,0x26ecd0);}
                call->phase=PRESSURE_CORE_SOUND;
            }
        }
        if(call->phase!=PRESSURE_CORE_SOUND)call->phase=3;
        /* 430E84 -> 20B220 bypasses CAC8. The living table also selects
         * 0801 variant 2 at 20C74C. CA9C clears the interrupted phase. */
        if(radial){
            put(p+0x2f4,0x02000801u);
            call->reacted=1;call->phase=5;
            return GH_ACTOR_MOTION_OK;
        }
    }
    if(call->phase==PRESSURE_CORE_SOUND||call->phase==PRESSURE_LOCAL_SOUND){
        /* The front recoil can consume the last HP before the two
         * 26ECD0 voices. The retained Give still carries its full power. */
        const int twin_front_finish=twin_front_pressure&&call->effect==0x12&&gh_twin_lethal_fall_damage(p);
        if(!pressure_cue||(int32_t)word(p+0x16e8)<=200||!word(p+0x17ac)||
           (balcony_critical_leap&&(!gh_enemy_r103_leap_pressure_voice(&enemy->entry.initialize.model.model)||
             call->effect!=0x12||call->reacted))||
           (exchange_rise&&(!half(p+0x54a)||word(p+0x17ac)!=half(p+0x54a)+12u))||
           (card_pressure&&!(released_fall_kick&&!half(p+0x54a)&&word(p+0x17ac)<=card_loss&&
              word(p+0x17ac)<=half(p+0x548))&&(!half(p+0x54a)||word(p+0x17ac)!=half(p+0x54a)+card_loss))||
           (em76_pressure&&(word(p+0x17ac)>half(p+0x548)||call->reacted||
             half(p+0x54a)!=(word(p+0x17ac)>word(p+0x17b4)?word(p+0x17ac)-word(p+0x17b4):0u)))||
           ((md2_ground_pressure||side_wide_pressure)&&(word(p+0x17ac)>half(p+0x548)||
             half(p+0x54a)!=(word(p+0x17ac)>12?word(p+0x17ac)-12u:0u)))||
           ((md2_pressure||twin_pressure||amplified_pressure)&&!ordinary_md2_pressure&&!landed_finish&&!twin_front_finish&&(!half(p+0x54a)||
             word(p+0x17ac)!=half(p+0x54a)+(amplified_pressure?twin_loss:follow_loss)))||
           word(p+0x17b4)!=word(body->bytes+0x4c)*(1u+!!(half(p+0x3ac)&0x100u)))
            return stop(frontier,0x26ecd0);
        const gh_actor_motion_status status=finish_pressure_0026ecd0(call,enemy,rank,3,frontier);
        if(status)return status;
    }
    if (call->phase == 14) return stop(frontier,0x26ecd0);
    if (call->phase == 6) return stop(frontier,0x20d2a0);
    if(call->phase==EM0A_COUNTER_START||call->phase==EM0A_COUNTER_SOUND||
       call->phase==EM0A_COUNTER_FINISH)return em0a_counter_00274238(call,enemy,p,player,effect,rank,frontier);
    if (call->phase == WEST_COUNTER_SOUND || call->phase == WEST_COUNTER_RESET)
        return finish_west_counter(call,enemy,frontier);
    if(call->phase==DEFAULT_COUNTER_CALLEE)
        return finish_default_d140_counter(call,enemy,rank,frontier);
    if (call->phase == 3) {
        const uint16_t flags = half(p + 0x3ac);
        const uint32_t behavior = word(p + 0x16d0), status = word(p + 0x16d4);
        /*20BB40 tests HP before the live counter probes;431620's
         *Give07 leaf20BB80/9C writes02 because8F0 has no SEQ8 bit. */
        if (arena_forward45_square && !half(p + 0x54a) &&
            r103_md2_forward45_square_paid(enemy, body, player, 0)) {
          put(p + 0x2f4, 2);
          call->reacted = 1;
          call->phase = 5;
          return GH_ACTOR_MOTION_OK;
        }
        if (r704_lethal && !half(p + 0x54a)) {
          /*20BBB0 has no live-HP counter probes and preserves variant0.*/
          put(p + 0x2f4, 0x701);
          call->reacted = 1;
          call->phase = 5;
          return GH_ACTOR_MOTION_OK;
        }
        const int r104_braced_triangle=r104_triangle&&(grab_windup||angry_grab_windup||brace_windup)&&
            (behavior&0x800000u)&&!body->state->heat[0x10];
        const int r104_braced_kick=r104_back_circle&&(behavior&0x800000u);
        if (late_square && dependency == 0x276) {
          /*20DCF0: lethal takes20E34C; positive HP continues20E360.
             * This exact native profile has17BC/17BB/17BA=0 and17B9=2. */
          if (!half(p + 0x54a)) {
            put(p + 0x2f4, 0x1901u);
            call->reacted = 1;
            call->phase = 5;
            return GH_ACTOR_MOTION_OK;
          }
          /* 20E298 checks live HP and the global Heat byte before any
           * counter probe. 20E314 applies pitch without changing the
           * action, phase or hit area, and without consuming a draw. */
          if ((behavior & 0x800000u) && !enemy->entry.b.init->heat[0x10]) {
            recoil_angle_0026a338(p);
            call->reacted = 1;
            call->phase = 5;
            return GH_ACTOR_MOTION_OK;
          }
          if (p[0x17bc] || p[0x17bb] || p[0x17ba] || p[0x17b9] != 2 || (effect != 7 && effect != 0x19) ||
              enemy->entry.b.init->heat[0x10] || word(player->bytes + 0x5fc))
            return stop(frontier, 0x20e360);
          const float resistance = number(p + 0x17cc), face = number(p + 0x760), rate = number(p + 0x5a8);
          if (!isfinite(resistance) || !isfinite(face) || !isfinite(rate) || rate <= 0)
            return stop(frontier, 0x20cd00);
          if (word(p + 0x16d4) & 0x40000u)
            return stop(frontier, 0x20d3f4);
          const unsigned heat = rank;
          if (!heat || heat > 5)
            return stop(frontier, 0x1fa010);
          int evade76 = 0;
          uint32_t draw;
          /*20D138 is zero.20CAC8 selector0 is zero.20CD00 uses
             * selector2: exactly one draw iff its own probes permit it. */
          if (!(flags & 0x12cu) && resistance <= 0 && face <= 2.3561945f && rate >= 1.0f) {
            if (gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &draw))
              return stop(frontier, 0x31cfe0);
            evade76 = (draw & (heat < 2 ? 31u : 15u)) == 3u;
          }
          /*20D140's17BB=0 declines. Give07's20D398/20D4F4
             * declines on17BA=0. Give19 instead reaches20D574 and,
             * at Heat>=2, consumes its separate31D000 probability. */
          if (!evade76 && !(flags & 0x12cu) && effect == 0x19 && resistance <= 0 && face <= 1.5707964f && heat >= 2) {
            if (gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &draw))
              return stop(frontier, 0x31d000);
            evade76 = gh_frame_unit_bits_0030f518_word(draw) < 0x3e4ccccdu;
          }
          if (evade76) {
            const unsigned before = word(p + 0x17ac), maximum = half(p + 0x548);
            put_half(p + 0x54a, (uint16_t)(before < maximum ? before : maximum));
            put(p + 0x17c4, UINT32_MAX);
            put_half(p + 0x17c8, 0);
            put(p + 0x2f4, 0xa00u); /*20D0A0 or20D630, no fake debit*/
          } else {
            /*4326E0[Give07-1] ->20E3E4; Give19 ->20E448. */
            put(p + 0x2f4, effect == 7 ? 1u : 0x101u);
            if (effect == 0x19)
              put(p + 0x17a4, 0);
          }
          call->reacted = 1;
          call->phase = 5;
          return GH_ACTOR_MOTION_OK;
        }
        if(late_square&&dependency==0x26a){
            /*20A828 ->20EF08. Keep the original paired-owner domain
             * separate; the unpaired real EM6A is already certified by
             * late_square's registered source/issued C1/paid Take. */
            /* Original20F128..20F150 retains the issued attack and the
 * paid debit before checking the paired actor or drawing recovery. */
            if ((behavior & 0x800000u) && half(p + 0x54a) && !enemy->entry.b.init->heat[0x10]) {
              call->reacted = 1;
              call->phase = 5;
              return GH_ACTOR_MOTION_OK;
            }
            if (word(p + 0x748))
              return stop(frontier, 0x2815d0);
            if (!half(p + 0x54a)) {
              put(p + 0x2f4, 0x1a01u);
              call->reacted = 1;
              call->phase = 5;
              return GH_ACTOR_MOTION_OK;
            }
            /* 20F1A8 tests the exposed arm after the lethal branch.
 * 432AC0[Give07-1] selects 20F1E8: 1B, variant zero. */
            if (behavior & 0x01000000u) {
              if (effect != 7 || !gh_em6a_a45_square_call(&enemy->motion.motion) ||
                  gh_r801_a45_row(&enemy->motion.motion) != 0x3d7cu)
                return stop(frontier, 0x20f1b8);
              put(p + 0x2f4, 0x1b01u);
              call->reacted = 1;
              call->phase = 5;
              return GH_ACTOR_MOTION_OK;
            }
            /*20F244 reads26F1D8 before26F120, then reads it again.
             * A live hit normally retains its current action. Only a
             * newly triggered recovery calls270C78 and selects0F01. */
            const float resistance = number(p + 0x17cc);
            if (!isfinite(resistance))
              return stop(frontier, 0x26f1d8);
            if (resistance <= 0 || call->live_recovery_phase) {
              gh_enemy_recovery_call recovery = {call->live_recovery_phase, call->live_recovery_sound};
              int triggered = 0;
              const gh_actor_motion_status result = gh_enemy_recovery_0026f120(
                  &recovery, &enemy->entry.object.view, enemy->motion.motion.b.model,
                  enemy->motion.motion.b.sound, enemy->motion.motion.b.sound_context,
                  &enemy->entry.b.init->random, &triggered, frontier);
              call->live_recovery_phase = recovery.phase;
              call->live_recovery_sound = recovery.sound;
              if (result)
                return result;
              if (triggered && number(p + 0x17cc) > 0) {
                put(p + 0x2f4, 0x0f01u);
                call->reacted = 1;
                call->phase = 5;
                return GH_ACTOR_MOTION_OK;
              }
            }
            /*432C10[Give07-1] ->20F2A8: only notify+748 when
             * present. With no paired object this returns1 unchanged;
             * it does not bind a generic short-hurt C1 or draw MT. */
            call->reacted = 1;
            call->phase = 5;
            return GH_ACTOR_MOTION_OK;
        }
        if(late_square){
          if(dependency==0x256&&em56_native_guard_contact(enemy,player))
            return em56_native_guard_hit(call,enemy,player,rank,frontier);
          /* 20B960 tests the airborne interval before 20BB40.
             * SEQ100 makes 20DA18 decline without a random draw. */
          if (dependency == 0x256 && (flags & 4u)) {
            if (!(flags & 0x100u) || word(p + 0x17b4) != 6 || effect != 7)
              return stop(frontier, 0x20da18);
            put(p + 0x2f4, 0x01000801u);
            call->reacted = 1;
            call->phase = 5;
            return GH_ACTOR_MOTION_OK;
          }
            /*20BB40 ->431620[Give07-1] ->20BB80/9C, before all live probes. */
            if(!half(p+0x54a)){
                put(p+0x2f4,2);call->reacted=1;call->phase=5;return GH_ACTOR_MOTION_OK;
            }
            /* 20B390 precedes the ordinary live-hit selector. A ranged
             * attack with 16D0 bit23 set reacts with pitch alone. */
            if (dependency == 0x256 && (behavior & 0x800000u) && !enemy->entry.b.init->heat[0x10]) {
              recoil_angle_0026a338(p);
              call->reacted = 1;
              call->phase = 5;
              return GH_ACTOR_MOTION_OK;
            }
            /* 20D464, 20CD68 and 20D218 all decline a critical
             * interval before drawing. 20BD90 then selects heavy front. */
            if (dependency == 0x256 && (flags & 0x100u) && effect == 7 &&
                gh_em56_ground_contact_clip(&enemy->motion.motion) && word(p + 0x17b4) == 6 &&
                word(p + 0x17ac) == half(p + 0x54a) + 6u && !(status & 0x40000u) && !(flags & 0x2cu)) {
              put(p + 0x2f4, 0x101u);
              call->reacted = 1;
              call->phase = 5;
              return GH_ACTOR_MOTION_OK;
            }
            if(dependency==0x256)return em56_live_square(call,enemy,body,player,rank,frontier);
            /* Retain the committed debit at the exact unrecovered live branch. */
            return stop(frontier,0x20bce8);
        }
        if(r104_braced||r104_braced_triangle||r104_braced_kick){
            /* Original 20B394/20B8A8 calls 26A338 and preserves the live Move. */
            if((flags&0x12cu)||(status&0x04080040u)||!half(p+0x54a))
                return stop(frontier,0x20af20);
            recoil_angle_0026a338(p);
            call->reacted=1;
            call->phase=5;
            return GH_ACTOR_MOTION_OK;
        }
        /* 20B97C/20BB40 tests current HP before the live20BCE8 probes.
         * 431620[Give07-1] selects20BB80; noSEQ8 takes20BB9C ->0200. */
        if(r104_punch&&!r104_recovery&&!r104_ordinary&&!half(p+0x54a)&&
           word(p+0x17ac)>0&&word(p+0x17ac)<=6&&word(p+0x17b4)==6&&
           word(body->bytes+0x4c)==3&&(flags&0x100u)&&!(flags&0x2cu)&&
           !(behavior&0x806020u)&&!(status&0x04140040u)&&
           r104_critical_square_result(enemy,p,0x11600)){
            p[0x2f4]=2;p[0x2f5]=p[0x2f6]=p[0x2f7]=0;
            call->reacted=1;call->phase=5;return GH_ACTOR_MOTION_OK;
        }
        /* A depleted short attack takes the same 20BB80 death branch
         * before the live 20BCE8 probes, even outside the SEQ800 window. */
        const int r104_short_lethal = r104_punch && source == player && r104_short_square_take(enemy, p, 1);
        if (r104_punch && !r104_recovery && !r104_ordinary && !r104_short_lethal) {
          /* Give07 reaches 20BCE8 on the standing amplified Take. */
          if (!(flags & 0x100u) || (flags & 0x2cu) || (behavior & 0x806020u) || (status & 0x04140040u) ||
              !half(p + 0x54a))
            return stop(frontier, 0x20bce8);
          if (p[0x17bc] == 1) {
            uint32_t draw;
            if (gh_game_mt_next_0030f348(&body->state->random, &draw))
              return stop(frontier, 0x31cfe0);
          }
          /* 20D398, 20CD00 and 20D140 decline with flag100. Original
             * 24BF20 returns zero for dep0250 and 20BDDC selects 01/01. */
          p[0x2f4] = p[0x2f5] = 1;
          p[0x2f6] = p[0x2f7] = 0;
          call->reacted = 1;
          call->phase = 5;
          return GH_ACTOR_MOTION_OK;
        }
        if(back_circle){
            /* Give0F reaches 20C4A0 after the standing counter probes decline.
             * Selector0 returns before consuming MT in 20CAC8. */
            const float stun=number(p+0x17cc);
            if(rank!=1||p[0x17bc]||p[0x17b9]>1||!half(p+0x54a)||
                p[0x2f4]||p[0x2f5]!=0x15||p[0x2f6]!=1||p[0x2f7]||
                (flags&0x2cu)||(behavior&0x804020u)||(status&0x04100040u)||
                !isfinite(stun))
                return stop(frontier,0x20b394);
            p[0x2f4]=1;
            p[0x2f5]=stun>0||flags&0x100u?4:3;
            p[0x2f6]=p[0x2f7]=0;
            call->reacted=1;
            call->phase=5;
            return GH_ACTOR_MOTION_OK;
        }
        /* SEQ8 reaches 20B630 before the standing probes. Give07 at
         * 4311B8 and Give2A at 431244 both select 20B778 for live HP.
         * Heat cancels recovery only after the rank draws. */
        if((pressured_square&&word(p+0x2f4)==0x10d01u&&(flags&8u))||
           (heat_contact&&boss_strike&&rank&&rank<=5&&registered_twin_heat_rise(enemy,body,player))){
            int recovered;
            const gh_actor_motion_status result=grounded_counter_0020b630(body->state,p,rank,&recovered,frontier);
            if(result)return result;
            if(!recovered)recoil_angle_0026a338(p);
            call->reacted=!recovered;
            call->phase=5;
            return GH_ACTOR_MOTION_OK;
        }
        if((arena_landed_expiry||side_landed)&&corpse_sequence){
            /* 431244 selects 20B778. After 20A524 copied zero HP,
             * recovery still draws but cannot restore the actor. */
            int recovered;
            gh_actor_motion_status result=grounded_counter_0020b630(body->state,p,rank,&recovered,frontier);
            if(result)return result;
            put(p+0x2f4,0x1301);call->reacted=1;call->phase=5;
            return GH_ACTOR_MOTION_OK;
        }
        if(heat_contact){
          if (em56_wake) {
            /* CAC8 selector0 declines. 4322C0[41]->20D3EC,
                 *431EB0[41]->20D11C andD140's kind switch decline
                 *before MT. 431780[41]->20C8D8 writes0101 for256;
                 *zeroHP instead takes431620[41]->20BC2C/0301. */
            if (word(p + 0x17b4) != 10 || !word(p + 0x17ac) ||
                half(p + 0x54a) != (word(p + 0x17ac) > 10 ? word(p + 0x17ac) - 10 : 0))
              return stop(frontier, 0x20bce8);
            put(p + 0x2f4, half(p + 0x54a) ? 0x101u : 0x301u);
            call->reacted = 1;
            call->phase = 5;
            return GH_ACTOR_MOTION_OK;
          }
            /* 20B960 sees SEQ 4. With a positive 17CC, 26F1D8
             * declines 20DA18 before its roll. 4314C0[2A-1] selects
             * 20BAD4, which enters 01/03 through 20CA90. */
            if(rank==5&&flags==4&&word(p+0x2f4)==0x10701u&&word(p+0x17b4)==5&&
               north_fall_exhaustion(enemy,p,player)){
                put(p+0x2f4,0x301);call->reacted=1;call->phase=5;
                return GH_ACTOR_MOTION_OK;
            }
            /* Depleted HP branches at 20BB40 before 20CAC8. Dispatch
             * 431620[(2A-1)] -> 20BC2C -> 20CA90, with no counter roll. */
            if(!half(p+0x54a)&&(street_heat||side_expiry||lethal_expiry||(rank==2&&word(p+0x2f4)==0x10101u&&
               registered_heat_exhaustion_contact(enemy,player,effect,(int32_t)word(body->bytes+0x4c))&&
               registered_md2_exhaustion(enemy,p,player)))){
                put(p+0x2f4,0x301);call->reacted=1;call->phase=5;
                return GH_ACTOR_MOTION_OK;
            }
            /* 20CAC8 selector1 draws before the active-Heat early return.
             * 20C8D8 uses the standing Take on the admitted original contacts. */
            const int em14_activation=boss_strike&&dependency==0x214&&
                half(player->bytes+0x2f4)==0x0800;
            const int em15_expiry_evade=boss_strike&&dependency==0x215&&
                half(player->bytes+0x2f4)==0x0900&&p[0x2f5]==9&&p[0x2f6]==1&&p[0x2f7]==1;
            const uint8_t action=boss_strike?(em14_activation?0x16:0x4b):0x15;
            const uint32_t status_mask=boss_strike?0x01401000u:0x01401400u;
            const int running_em00=side_heat&&dependency==0x200;
            const int recoiling_em03=side_heat&&dependency==0x203&&half(p+0x2f4)==1&&
                p[0x2f6]==1&&!p[0x2f7];
            /* 20CAC8 selector 2 reaches the active-Heat return without an MT draw.
             * Give2A then uses the original 20C8D8 standing reaction for 0227. */
            const int wave4=r101_wave4_em27(enemy,p)&&half(p+0x2f4)==0x0900&&
                p[0x2f6]==1&&p[0x2f7]==1&&p[0x17b9]==2&&p[0x17ba]==2&&
                p[0x17bb]==1&&p[0x17bc]==2&&p[0x17bd]==2;
            const int ordinary=(p[0x17bd]==1&&p[0x17bc]==(boss_strike?0:1)&&
                (recoiling_em03||(!p[0x2f4]&&(p[0x2f5]==(running_em00?6:action)||em15_expiry_evade)))&&
                (!em14_activation||(p[0x2f6]==1&&!p[0x2f7]))&&
                (status&status_mask)==((running_em00||recoiling_em03)?0u:boss_strike?0x1000u:0x400u));
            const gh_actor_model *standing_model=&enemy->entry.initialize.model.model;
            const gh_object_view *standing_resource=&enemy->entry.resource;
            /* Original20BCE8 probes D138, CAC8, D398, CD00, D140 in order.
             * D138 is zero. CAC8 selector1 alone draws before declining
             * Give2A; selectors0/default return immediately. Its selector2
             * reaches the Give-kind rejection without drawing. D398's 2A
             * table entry returns zero, as do CD00 and D140's kind switches,
             * before consulting their selectors or drawing. 20C8D8 then
             * selects 01/01 for dependencies214/215 without a rank,
             * current-state or variant test. Keep the outer20B3D4 special
             * 1601-before-step4, status and SEQ branches guarded; do not
             * impose an observed attack/reaction state on this common arm.
             * Preserve the published contact and completed damage prefix. */
            /* 1142E0 can reach both receivers with the attack bit still set.
             * The registered contact above already verified their C1 and SEQ. */
            const int latched_expiry=(status&0x400u)&&
                ((combo_expiry&&word(p+0x2f4)==0x11500u)||
                 (r105_exhaustion&&((dependency==0x203&&word(p+0x2f4)==0x11500u)||
                  (dependency==0x227&&word(p+0x2f4)==0x14b00u))));
            const int registered_standing =
                (r103_md0_wake_kick(enemy, player, effect, (int32_t)word(body->bytes + 0x4c)) ||
                 boss_strike || street_heat || md2_activation ||
                 registered_heat_exhaustion_contact(enemy, player, effect,
                                                    (int32_t)word(body->bytes + 0x4c))) &&
                !(half(p + 0x2f4) == 0x1601 && p[0x2f6] < 4) && !(status & 0x00080040u) &&
                (int16_t)half(p + 0x54a) > 0 &&
                (status & status_mask) ==
                    (boss_strike ? 0x1000u
                     : (street_heat || street_expiry || md2_activation || arena_melee_expiry ||
                        side_md2_expiry || latched_expiry ||
                        /* Attack receipt2 selects the authored400 expectation;
                  * do not derive the expected mask from the observed status. */
                        r103_md0_wake_kick(enemy, player, effect, (int32_t)word(body->bytes + 0x4c)) == 2)
                         ? 0x400u
                         : 0u) &&
                gh_enemy_entry_model_is_registered(standing_model) &&
                enemy->motion.motion.b.model == standing_model && standing_resource->file_extent_known &&
                standing_resource->file_extent <= standing_resource->size &&
                enemy->motion.motion.b.resource == standing_resource->bytes &&
                enemy->motion.motion.b.resource_bytes == standing_resource->file_extent;
            if((rank!=1&&!registered_standing&&!default_activation)||(int32_t)word(p+0x17ac)<=0||!half(p+0x54a)||
                (flags&0x2cu)||(behavior&0x80e020u)||
                (wave4?(status&0x01401400u)!=0:!(ordinary||registered_standing||default_activation)))
                return guarded_damage_stop(frontier,0x20bce8,"heat_standing_reaction",__func__,
                    __LINE__,call,&enemy->entry,body,source,player,rank);
            if(p[0x17bc]==1){
                uint32_t random;
                if(gh_game_mt_next_0030f348(&body->state->random,&random))
                    return stop(frontier,0x31cfe0);
            }
            p[0x2f4]=1;
            p[0x2f5]=1;
            p[0x2f6]=p[0x2f7]=0;
            call->reacted=1;
            call->phase=5;
            return GH_ACTOR_MOTION_OK;
        }
        const gh_actor_motion *fall_motion=&enemy->motion.motion;
        const gh_object_view *fall_resource=&enemy->entry.resource;
        const uint32_t saved_hp=word(p+0x17ac);
        /* 253F04 selects 5E0 for the ordinary unmirrored 0701.
         * 20B988/20B9B0 use the same selector-1 roll as MD2's ABC.
         * Validate the completed sample and the post-Take ledger here. */
        const int live_arena_fall=saved_hp>12&&saved_hp<0x8000u&&
            word(p+0x17b4)==12&&half(p+0x54a)==saved_hp-12;
        /* 20DA68 reads the HP saved before 28FB88 clamped it. Even
         * an exact or excess hit on MD0 or a released MD1 can be undone. */
        const int clamped_fall=saved_hp&&saved_hp<=12&&
            !half(p+0x54a)&&word(p+0x17b4)==12&&
            registered_default_contact_owner(enemy,p,effect)&&
            gh_enemy_entry_model_is_default_counter(fall_motion->b.model);
        /* 20DB14 reads the retained selector after a second contact.
         * The live MD0 pursuit fall still takes 20DB40's one %6 draw. */
        const int side_fall=high_rank&&enemy->entry.request.appearance==6&&p[0x1650]==6&&
            unarmed_street_fall(enemy,p,0x24201002u)&&gh_enemy202_is_room_supported_profile(&enemy->entry.request,0x101)&&
            gh_actor_motion_registered_md0_wave_counter(&fall_motion->b);
        /* A delayed MD0 can leave 230F20 directly for 253DE8, keeping
         * pursuit without bit 100. 20DA68 tests the saved HP, including
         * the second kick that just clamped the current HP to zero. */
        const int delayed_fall=rank==2&&delayed_unarmed_pursuit(enemy,p,0x24201002u)&&
            gh_actor_motion_registered_md0_wave_counter(&fall_motion->b)&&(live_arena_fall||clamped_fall);
        const int pursuit_fall=behavior==0x24201002u&&dependency==0x200&&
            (delayed_fall||(((word(p+0x16c4)==2&&rank==3)||side_fall)&&live_arena_fall))&&canonical_triangle&&
            registered_default_contact_owner(enemy,p,effect)&&
            gh_enemy_entry_model_is_default_counter(fall_motion->b.model)&&default_falling_sample(enemy,p);
        const int street_fall=high_rank&&live_arena_fall&&dependency==0x200&&
            unarmed_street_fall(enemy,p,0x04201002u)&&
            gh_actor_motion_registered_md0_wave_counter(&fall_motion->b)&&default_falling_sample(enemy,p);
        /* 253E6C can drop OM361 before the next hit on 5E0/5E8.
         * 20DA18 still rolls selector one from the receiver, even
         * while the released item has its own live room slot. */
        const int released_fall=dependency==0x203&&high_rank&&(live_arena_fall||clamped_fall)&&
            source==player&&canonical_triangle&&behavior==0x04201002u&&status==0x08000000u&&
            word(p+0x2f4)==0x10701u&&p[0x17b8]==1&&released_street_weapon(enemy)&&
            saved_hp<=half(p+0x548)&&p[0x17c3]<=1&&fall_motion->flags==2u*p[0x17c3]&&default_falling_sample(enemy,p);
        /* A second Give12 can arrive inside the arena MD1's 5E0 fall.
         * 20B988 still reaches the rank-dependent 20DA18 draw. */
        const int arena_md1_fall=high_rank&&live_arena_fall&&dependency==0x203&&
            behavior==0x04201002u&&gh_actor_motion_registered_arena_deflect(&fall_motion->b)&&
            registered_player_take(enemy,body,player,0x204)&&unarmed_fall(enemy,p,behavior)&&
            owned_reaction_invocation(enemy)&&arena_motion_sample(fall_motion,p,0x5e0,5,3,4);
        /* Give12 can spend the last HP of the upstairs MD1 on the
         * active 5E0 fall. 20DA68 still uses the saved positive HP. */
        const int north_fall=clamped_fall&&rank==5&&dependency==0x203&&
            enemy->entry.b.work&&enemy->entry.b.work->room==0x101&&
            !enemy->entry.request.entry_number&&!enemy->entry.request.flags&&
            !enemy->entry.request.dependency_flags&&enemy->entry.request.appearance==1&&
            !enemy->timers.room_weapon_handle&&!enemy->timers.room_weapon_factory&&
            !enemy->timers.room_weapon_stage&&behavior==0x04201002u&&flags==4;
        const int ordinary_fall=(live_arena_fall||(dependency==0x200&&clamped_fall)||north_fall||fall_finish)&&canonical_triangle&&source==player&&
            (rank==1||rank==2||pursuit_fall||street_fall||arena_md1_fall||north_fall||high_air)&&word(p+0x2f4)==0x00010701u&&p[0x17b8]==1&&
            (behavior==0x04201002u||pursuit_fall||attached_airborne||(behavior==0x24201102u&&dependency==0x200&&
              enemy->entry.b.work&&enemy->entry.b.work->room==0x105&&
              registered_default_contact_owner(enemy,p,effect)&&gh_enemy_entry_model_is_default_counter(fall_motion->b.model)))&&
            status==0x08000000u&&(fall_finish||(live_arena_fall&&attached_fall)||(((dependency==0x203&&enemy->entry.initialize.model.occurrence==1)||
              (dependency==0x200&&!enemy->entry.initialize.model.occurrence&&
               !enemy->timers.room_weapon_handle&&!enemy->timers.room_weapon_factory&&!enemy->timers.room_weapon_stage))&&
             p[0x17c3]<=1&&fall_motion->flags==2u*p[0x17c3]&&
             !enemy->timers.held&&!enemy->timers.loose&&!enemy->timers.room_weapon_drop_stage&&
             saved_hp<=half(p+0x548)&&default_falling_sample(enemy,p))||
             (live_arena_fall&&r103_arena_punch_target(enemy,dependency)&&owned_reaction_invocation(enemy)&&
             arena_motion_sample(fall_motion,p,0x5e0,5,3,4)));
        /* 20DA68 tests the pre-hit HP. The same sampled ABC can recover
         * even when this kick consumes the last of it at 28FB88. */
        const int arena_fall_finish=rank==3&&saved_hp&&saved_hp<=12&&!half(p+0x54a)&&
            word(p+0x17b4)==12&&md2_contact==R103_MD2_FALL;
        const int md2_fall=arena_fall_finish||(live_arena_fall&&md2_contact==R103_MD2_FALL)||(effect==0x12&&falling&&flags==4&&!p[0x2f7]&&
            registered_md2_player_contact(enemy,body,player)&&
            fall_motion->bound&&fall_motion->complete&&fall_motion->sequence_valid&&
            fall_motion->motion.bytes==fall_resource->bytes&&fall_motion->motion.size==fall_resource->file_extent&&
            ((fall_motion->motion.offset==word(fall_resource->bytes+0xabc)&&
              fall_motion->sequence_offset==word(fall_resource->bytes+0xac0))||
             (enemy->entry.b.work&&((enemy->entry.b.work->room==0x101&&enemy->entry.request.entry_number==20)||
              ((enemy->entry.b.work->room==0x105||r102_stamp2(enemy,p))&&rank==2&&!body->state->heat[0x10]))&&
              p[0x17c3]==1&&
              word(p+0x2f4)==0x10701&&owned_reaction_invocation(enemy)&&
              arena_motion_sample_flags(fall_motion,p,0xac4,5,2,3,4))));
        const int pickup_fall=effect==0x12&&falling&&registered_room363_fall_contact(enemy,p);
        /* 20B528 skips the grounded arm. 20B960 tests either SEQ bit
         * 04/20 before the standing probes, including a hit on the way
         * down from 240548. 4314C0[Give07-1] selects 20B9F0. */
        const int airborne_square=gh_enemy_r103_md2_jump_square(enemy,player,1)||(effect==7&&source==player&&(flags&0x24u)&&
            !(flags&8u)&&!(behavior&0x80e020u)&&!(status&0x80040u)&&(int16_t)half(p+0x54a)>0&&
            !(half(p+0x2f4)==0x1601&&p[0x2f6]<4)&&
            (card_turn||(rank==1&&!(flags&0x100u)&&registered_em00_square_owner(enemy,p,effect))));
        const int airborne_balcony=balcony_strike&&triangle&&word(p+0x2f4)==0x14200u&&p[0x17b8]==2&&
            ((flags==0x820&&(balcony_lethal_attack(&enemy->entry,&enemy->motion.motion,p)||unarmed_em27_leap_loss(enemy,p)))||
             (balcony_critical_leap&&word(p+0x17b4)==24&&saved_hp==half(p+0x54a)+24u));
        const int airborne_leader=triangle&&source==player&&word(p+0x2f4)==0x14200u&&
            arena_leader_loss(enemy,player,p);
        /* A kick on the rising interval of the registered EM0F grab
         * takes 20B960 before the standing selector. SEQ100 vetoes
         * the recovery draw at 20DA18 even when HP is still positive. */
        const int airborne_grab=em0f_kick&&word(p+0x2f4)==0x14b00&&flags==0x920&&
            word(p+0x17b4)==24&&saved_hp==half(p+0x54a)+24u;
        /* R103 MD1 75 owns EM04 row104/108 (1C9F40/1CBD80), blend3.
         * 20B960 tests SEQ04/20 before the standing reaction admission:
         * 20B9B0 ->20DA18, then Give12 table431504 ->20BA0C/CA90.
         * Authenticate the original sampled invocation and native Take;
         * do not make the standing flags2C refusal accept this airborne hit. */
        const int wave_em03_air =
            rank == 2 && dependency == 0x203 && triangle && source == player && canonical_triangle &&
            r103_arena_punch_target(enemy, dependency) &&
            gh_actor_motion_registered_arena_deflect(&fall_motion->b) &&
            registered_player_take(enemy, body, player, 0x204) && word(p + 0x2f4) == 0x17500u &&
            behavior == 0x04231000u && status == 0x08000000u && (flags & 0x24u) && !(flags & 0x108u) &&
            saved_hp > 0 && saved_hp <= half(p + 0x548) && word(p + 0x17b4) == 12 &&
            half(p + 0x54a) == (saved_hp > 12 ? saved_hp - 12 : 0) && owned_reaction_invocation(enemy) &&
            arena_motion_sample(fall_motion, p, 0x104, 3, 2, flags);
        /* After75 enters0701, 253DE8 clears the old action bits. The
         * live MD1 fall therefore retains00201002, not04201002. It still
         * reaches20B9B0's exact same recovery before the standing test. */
        const int wave_em03_fall =
            rank == 2 && dependency == 0x203 && triangle && source == player && canonical_triangle &&
            r103_arena_punch_target(enemy, dependency) &&
            gh_actor_motion_registered_arena_deflect(&fall_motion->b) &&
            registered_player_take(enemy, body, player, 0x204) && word(p + 0x2f4) == 0x10701u &&
            behavior == 0x00201002u && status == 0x08000000u && flags == 4 && saved_hp > 0 &&
            saved_hp <= half(p + 0x548) && word(p + 0x17b4) == 12 &&
            half(p + 0x54a) == (saved_hp > 12 ? saved_hp - 12 : 0) && owned_reaction_invocation(enemy) &&
            arena_motion_sample(fall_motion, p, 0x5e0, 5, 3, 4);
        const int airborne_triangle = airborne_balcony || airborne_leader || airborne_grab ||
                                      wave_em03_air || wave_em03_fall || twin_interrupted ||
                                      (card_triangle && (flags & 0x20u));
        /* 20DA68 tests the saved HP, even when 28FB88 clamped the current
         * value to zero. Stun still prevents recovery at 20DA18. */
        const int card_fall=card_triangle&&flags==4&&word(p+0x2f4)==0x10701u&&
            (live_arena_fall||(exchange_fall&&saved_hp&&saved_hp<=12&&
             !half(p+0x54a)&&word(p+0x17b4)==12));
        if (airborne_square||airborne_triangle||((r104_triangle||ordinary_fall||released_fall||md2_fall||pickup_fall||twin_fall||card_fall) && falling && !(flags & 0x100u))) {
            int recovered;
#ifdef GH_NATIVE_STARTUP_QA
            const unsigned before_rng=body->state->random.index;
#endif
            gh_actor_motion_status result=fall_counter_0020da18(&enemy->entry,enemy,player,&recovered,frontier);
            if(result)return result;
#ifdef GH_NATIVE_STARTUP_QA
            const char *trace=getenv("GODHAND_TRACE_NATIVE_INPUT");
            if(md2_fall&&trace&&!strcmp(trace,"1"))
                fprintf(stderr,"QA_MD2_FALL_COUNTER {\"selector17b8\":%u,\"recovered\":%d,\"rng_index_before\":%u,\"rng_index_after\":%u,\"saved_hp\":%u,\"hp\":%u,\"state\":%u}\n",
                    p[0x17b8],recovered,before_rng,body->state->random.index,
                    word(p+0x17ac),half(p+0x54a),word(p+0x2f4));
#endif
            /* 20B9B8 returns zero after recovery. On refusal Give07 enters
             * 01/08 variant 1. Give12 retains the current 01/07 fall. */
            if(airborne_square&&!recovered){
                p[0x2f4]=1;p[0x2f5]=8;p[0x2f6]=0;p[0x2f7]=1;
            }else if(airborne_triangle&&!recovered){
                /* 431504 -> 20BA0C keeps only 0701 with SEQ4.
                 * 3C00 and 4200 take 20BA3C -> 20CA90. */
                put(p+0x2f4,0x701);
            }
            call->reacted=!recovered;
            call->phase=5;
            return GH_ACTOR_MOTION_OK;
        }
        const int pickup_ground=effect==0x12&&(flags&8u)&&((rank==1&&registered_room363_ground_contact(enemy,p))||
            (card_triangle&&attached_exchange_kick(enemy,p)&&(armed_stun||default_held_ground_sample(enemy,p))));
        const int slide_ground=md2_contact==R103_MD2_SLIDE_GROUND;
        /* 20B528 checks bit 8 even when 28FB88 just clamped HP to zero. */
        const int street_rise=high_rank&&
            ((dependency==0x200&&unarmed_street_fall(enemy,p,0x04200002u)&&
              gh_actor_motion_registered_md0_wave_counter(&fall_motion->b))||
             (dependency==0x203&&p[0x17b8]==1&&released_street_weapon(enemy)));
        /* 20B60C selects the MD0 draw by dependency. 20B65C adds
         * another draw only at rank three, after the grounded test. */
        const int rank_two_rise=rank==2&&dependency==0x200&&
            (unarmed_fall(enemy,p,0x04200002u)||reinforcement_md0(enemy,p));
        const int unarmed_rise=(rank==1||street_rise||rank_two_rise||
            (rank>=2&&rank<=5&&side_md0_rise(enemy,p)))&&effect==0x12&&source==player&&
            word(p+0x2f4)==0x10d01&&saved_hp<=half(p+0x548)&&
            registered_default_contact_owner(enemy,p,effect)&&unarmed_rise_sample(enemy,p);
        /* 43103C selects 20B644 for the same exchanged 227 during
         * the 358/368 grounded interval. Check the EM04 Take first. */
        const int balcony_rise=balcony_strike&&triangle&&saved_hp<=half(p+0x548)&&
            word(body->bytes+0x4c)==12&&exchanged_grounded_rise(enemy,p,0x10d01);
        const int heated_fall=card_triangle&&flags==0x218&&(balcony_heat_kick||north_heat_exchange(enemy))&&
            word(p+0x2f4)==0x10701u&&exchanged_stunned_ground_sample(enemy,p,0);
        const int street_stun_landing=street_stun&&(flags&8u);
        const int grounded_kick=(exchange_rise||unarmed_rise||balcony_rise||heated_fall||street_stun_landing||md2_contact==MD2_GETUP||md2_contact==MD2_GROUNDED_FALL||pickup_ground||attached_ground||slide_ground||twin_ground||(interrupted_kick&&rise_kick))&&
            saved_hp>0&&saved_hp<0x8000u&&
            word(p+0x17b4)==12&&((heat_landing||heated_fall)?saved_hp==half(p+0x54a)+24u:
              half(p+0x54a)==(saved_hp>follow_loss?saved_hp-follow_loss:0));
        if(corpse_sequence||grounded_kick){
            /* 20B748 table 4311E4 ->20B798. A declined recovery restarts
             * 0701 through CA90, even for a lethal hit with saved HP. */
            int recovered;
            gh_actor_motion_status result=grounded_counter_0020b630(body->state,p,rank,&recovered,frontier);
            if(result)return result;
            if(recovered){call->reacted=0;call->phase=5;return GH_ACTOR_MOTION_OK;}
            p[0x2f4]=1;p[0x2f5]=7;p[0x2f6]=p[0x2f7]=0;
            call->reacted=1;call->phase=5;
            return GH_ACTOR_MOTION_OK;
        }
        /* 20DA18 declines a counter during stun or with previous HP <= 0. */
        if (continuing_knockdown) {
            call->reacted = 1;
            call->phase = 5;
            return GH_ACTOR_MOTION_OK;
        }
        if (!triangle && !east_square && !opening_square_pressure && !pressured_square && !attached_punch && !twin_command && p[0x17bd] == 1 && rank >= 3)
            return stop(frontier, 0x26ecd0);
        /* 20B988 routes an active fall through 20DA18. Its saved HP
         * is zero here, so 20BA0C preserves 01/07 and returns one. */
        if(continued_fall&&!word(p+0x17ac)&&!(behavior&0x802000u)&&!(status&0x180040u)){
            call->reacted=1;
            call->phase=5;
            return GH_ACTOR_MOTION_OK;
        }
        /* A registered MD2 can receive this same published combo during
         * either melee or a grab. Validate the actor and original Give
         * independently of the placement and the player's current skill. */
        const int md2_square=rank==1&&effect==7&&source==player&&
            (registered_md2_combo_contact(enemy,body,player)||r103_md2_melee_square_counter(enemy,player,0))&&
            gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model);
        /* The early C5C grab reaches 20B390 on either punch or kick.
         * Its first SEQ800 interval starts after the brace is already live.
         * Bind both sides of that edge to the completed, unmirrored sample. */
        const int north_grab=rank==5&&
            ((behavior==0x04a00102u&&flags==0x800&&enemy->entry.request.entry_number==20)||
             (behavior==0x24a00002u&&enemy->entry.request.appearance==6))&&
            gh_enemy_entry_model_is_r101_slide_owner(&enemy->entry.initialize.model.model);
        const int md2_grab=(effect==0x12||(effect==7&&rank==2&&enemy->entry.b.work&&
            enemy->entry.b.work->room==0x105))&&source==player&&
            word(p+0x2f4)==0x14b00&&status==0x08000400u&&
            ((rank==2&&behavior==0x04a00002u)||(rank==1&&behavior==0x04a00102u&&flags==0x800)||
             (rank==3&&r101_carrier_brace(enemy,p))||north_grab)&&
            (!flags||flags==0x800)&&word(p+0x17b4)==word(body->bytes+0x4c)&&
            word(p+0x17ac)==half(p+0x54a)+word(p+0x17b4)&&
            md2_player_strike_contact(enemy,body,player)&&owned_reaction_invocation(enemy)&&
            /* A second hit inside +17CA clears 100 before testing the brace.
             * Validate the authored interval prior to that one-bit change. */
            !p[0x17c3]&&half(p+0x3ac)==flags&&
            issued_motion_interval(&enemy->motion.motion,p,0xc5c,north_grab?0xc64:0xc60,10,0,4,
                flags|(call->cleared_amplification?0x100u:0));
        const int md2_braced=(md2_square||md2_grab)&&(behavior&0x882000u)==0x800000u&&
            !(flags&0x12cu)&&!(status&0x04080040u);
        if ((md2_contact==R103_MD2_BRACED||md2_braced||(r102_stamp2_punch(enemy,p,effect)&&(behavior&0x882000u)==0x800000u)||
             (arena_em0a&&(behavior&0x800000u))) &&
            !p[0x2f4] && p[0x2f5] == 0x4b && p[0x2f6] == 1 && !p[0x2f7] &&
            (int16_t)half(p + 0x54a)>0 &&
            !body->state->heat[0x10]) {
            /* 20AF20 goes directly to 20B390 with no block timer flag.
             * Live HP and Heat inactive reach 26A338 without resetting Move. */
            recoil_angle_0026a338(p);
            call->reacted = 1;
            call->phase = 5;
            return GH_ACTOR_MOTION_OK;
        }
#ifdef GH_NATIVE_STARTUP_QA
        if(gh_enemy_entry_model_is_default_counter(enemy->motion.motion.b.model)&&half(p+0x2f4)==0x6900&&(behavior&0x2000u))
            fprintf(stderr,"QA_REGISTERED_COUNTER69_TAKE {\"work_clock\":%u,\"effect\":%u,\"power\":%u,"
                "\"bank\":%u,\"program\":%u,\"take_flags\":%u,\"source_is_player\":%u,"
                "\"player_state\":%u,\"skill\":%u,\"state\":%u,\"hp\":%u,\"previous_hp\":%u,"
                "\"rank\":%u,\"face_bits\":%u,\"timer_bits\":%u,\"probe\":%u,\"sequence\":%u,"
                "\"flags16d0\":%u,\"flags16d4\":%u,\"heat_active\":%u,\"boost\":%u,\"rng_index\":%u}\n",
                word((const uint8_t *)enemy->entry.b.work+0x210),effect,word(body->bytes+0x4c),
                word(body->bytes+0x40),half(body->bytes+0x44),word(body->bytes+0x60),source==player,
                word(player->bytes+0x2f4),word(player->bytes+0x5e8),word(p+0x2f4),half(p+0x54a),
                word(p+0x17ac),rank,word(p+0x760),word(p+0x173c),p[0x17bc],flags,behavior,status,
                body->state->heat[0x10],word(player->bytes+0x5fc),body->state->random.index);
#endif
        const int ordinary_guard=(effect==0x12||em27_guard||(dependency==0x203&&effect==7&&rank==2)||
            (effect==7&&(r103_first_wave_em00(enemy)||r103_arena_punch_target(enemy,0x203))))&&
            ordinary_guard_take(enemy,body,player,rank,0);
        if(attached_guard&&!ordinary_guard)return stop(frontier,0x20b05c);
        if(ordinary_counter_retake||ordinary_guard||expired_em27){
            /* 430E20[7-3] -> 20B05C checks facing and 173C before death.
             * Both 20B18C and 20B1E8 restore the pre-hit HP. An already
             * dead actor has no positive Take to restore. */
            const int lethal_guard=rank2_counter_retake&&approach_guard&&
                word(p+0x17ac)>0&&word(p+0x17ac)<=half(p+0x548)&&
                word(p+0x17b4)==word(body->bytes+0x4c)&&word(p+0x17ac)<=word(p+0x17b4);
            const float facing=number(p+0x760),timer=number(p+0x173c);
            if((!ordinary_guard&&!lethal_guard&&!half(p+0x54a))||(flags&0x12cu)||!isfinite(facing)||!isfinite(timer)||
               !enemy->entry.object.view.alias_f0||!player->alias_f0)
                return stop(frontier,0x20b05c);
            float from[3],to[3],angle;
            memcpy(from,enemy->entry.object.view.alias_f0,sizeof(from));
            memcpy(to,player->alias_f0,sizeof(to));
            const gh_enemy_entry_bindings *binding=&enemy->entry.b;
            if(gh_player_target_angle_002da038(binding->boot_elf,binding->boot_elf_bytes,
                from,to,number(p+0x104),3.1415927f,&angle,frontier))return stop(frontier,0x2da038);
            /* The unobserved rear branch remains a strict frontier instead
             * of ignoring2000 and running D140's unrelated threshold. */
            if(fabsf(angle)>1.5707964f||facing>=1.5707964f)
                return stop(frontier,0x20b05c);
            if(timer>0){
                if(ordinary_guard&&(call->counter.phase||call->counter.owner||call->counter.sound.model||
                   call->effect!=(effect==7?0:0x12)||call->reacted))return stop(frontier,0x20b1b0);
                /* 20CB08 sends selector 2 directly to 20CB2C, skipping
                 * the selector 1 draw. Give07/12 fail at 20CC08.
                 * At ranks 1/2, 274238 retains 173C and the 7C cue
                 * precedes the single reset draw at 20B1C0. */
                const gh_actor_motion_status roll=guard_timer_roll(body->state,p,rank,!em27_guard,frontier);
                if(roll)return roll;
                restore_counter_hp(p);
                if(ordinary_guard){
                    call->phase=ORDINARY_GUARD_CUE;
                    return finish_kind_one_counter(call,&enemy->entry,rank,COUNTER_ORDINARY,frontier);
                }
                if(rank2_counter_retake){
                    call->phase=DEFAULT_COUNTER_CALLEE;
                    return finish_default_d140_counter(call,enemy,rank,frontier);
                }
                p[0x2f4]=p[0x2f6]=0;p[0x2f5]=0x69;p[0x2f7]=1;
                call->phase=WEST_COUNTER_SOUND;
                return finish_west_counter(call,enemy,frontier);
            }
            /* B1E8 restores HP before selecting6F; no probe/cue/reset MT. */
            restore_counter_hp(p);
            p[0x2f4]=p[0x2f6]=p[0x2f7]=0;p[0x2f5]=0x6f;
            call->reacted=1;call->phase=5;
            return GH_ACTOR_MOTION_OK;
        }
        const int at0b_counter=r102_at0b_em02_punch(enemy,p,effect)&&half(p+0x2f4)==0x6900&&
            p[0x2f6]==1&&p[0x2f7]==1&&(behavior&0x2000u)&&!(behavior&0x804020u)&&
            !(status&0x182040u)&&!(flags&0x12cu)&&p[0x17bc]==1&&rank&&rank<=2;
        if(at0b_counter&&!body->state->heat[0x10]&&!word(player->bytes+0x5fc)){
            const gh_enemy_entry_bindings *binding=&enemy->entry.b;
            const gh_title_player_view *receiver=&enemy->entry.object.view;
            float origin[3],target[3],angle;
            const float face=number(p+0x760),timer=number(p+0x173c);
            if(!isfinite(face)||!isfinite(timer)||!receiver->alias_f0||!player->alias_f0)
                return stop(frontier,0x20b140);
            memcpy(origin,receiver->alias_f0,sizeof(origin));
            memcpy(target,player->alias_f0,sizeof(target));
            if(gh_player_target_angle_002da038(binding->boot_elf,binding->boot_elf_bytes,
                origin,target,number(p+0x104),3.1415927f,&angle,frontier))return stop(frontier,0x2da038);
            if(fabsf(angle)<=1.5707964f&&face<1.5707964f){
                if(timer>0){
                    /* 20B140's original selector1 draw occurs before it rejects Give07. */
                    uint32_t draw;
                    if(gh_game_mt_next_0030f348(&body->state->random,&draw))
                        return stop(frontier,0x31cfe0);
                    restore_counter_hp(p);
                    p[0x2f4]=p[0x2f6]=0;
                    p[0x2f5]=0x69;
                    p[0x2f7]=1;
                    call->phase=stamp2_counter_cue;
                    goto counter_cue;
                }
                restore_counter_hp(p);
                p[0x2f4]=p[0x2f6]=p[0x2f7]=0;
                p[0x2f5]=0x6f;
                call->reacted=1;
                call->phase=5;
                return GH_ACTOR_MOTION_OK;
            }
        }
        /* 20B3A8 skips the 0x800000 live bracing response at zero HP.
         * The registered standing receiver then uses the same dead-HP
         * table: Give07 -> 20BB80, Give12 -> 20BBB0. */
        /* 431638 ->20BB80: ordinary Give07 with SEQ0 selects20BB9C.
         * That dead-HP arm does not read current appearance/home/phase.
         * Retain the original earlier special-state/status/flags gates below. */
        /* 431664 -> 20BBB0 keeps an existing 0701 fall only with SEQ4.
         * The unamplified PL00 kick instead starts 0701 at phase zero,
         * including a final hit during recoil or the 6C recovery. */
        const gh_actor_motion *current_md2=&enemy->motion.motion;
        /* 8D8 adds C000 before its SEQ100 interval. Neither upper bit
         * participates in 20B528's ground/airborne tests. */
        const int md2_attack_lethal=rank==2&&effect==0x12&&
            enemy->entry.b.work&&enemy->entry.b.work->room==0x105&&word(p+0x2f4)==0x11500&&
            word(p+0x16d4)==0x08000400u&&owned_reaction_invocation(enemy)&&
            (((word(p+0x16d0)&~0x200u)==0x04200002u&&arena_motion_sample(current_md2,p,0x918,10,4,0x800))||
             (word(p+0x16d0)==0x04200102u&&arena_motion_sample(current_md2,p,0x8d8,10,6,0xc800))||
             (word(p+0x16d0)==0x04200002u&&gh_enemy_r105_md2_interrupted_melee(enemy)));
        /* 20A4CC tests SEQ100. The early 93C interval has only 800,
 * so 28FB88 receives the original PL00 power. A depleted receiver
 * takes 431638 -> 20BB80/20BB9C before the live counter probes. */
        const int arena_early_square_lethal =
            rank == 1 && effect == 7 && source == player && !half(p + 0x54a) && word(p + 0x17ac) > 0 &&
            word(p + 0x17ac) <= half(p + 0x548) && word(p + 0x17ac) <= 3 && word(p + 0x17b4) == 3 &&
            word(body->bytes + 0x4c) == 3 && square_combo_packet(body) &&
            registered_r103_md2_take_owner(enemy, body, player) &&
            r103_md2_ordinary_final_sample(current_md2, p, 0);
        const int md2_ordinary_lethal =
            arena_early_square_lethal ||
            ((!half(p + 0x3ac) || md2_attack_lethal) &&
             (effect == 7 || (effect == 0x12 && word(p + 0x17b4) == 12 && word(p + 0x17ac) > 0 &&
                              word(p + 0x17ac) <= 12)) &&
             (effect == 7 ? registered_md2_combo_contact(enemy, body, player)
                          : registered_md2_player_contact(enemy, body, player)));
        /* 431664 -> 20BBB0 does not probe rank on a depleted target.
         * The second kick can arrive on either 24DD3C front recoil,
         * including a frame where the turn bit has not cleared. */
        const int carrier_final=rank==5&&word(p+0x16d0)==0x04200a02u&&word(p+0x16d4)==0x08000000u&&
            gh_enemy_entry_model_is_r101_md2_carrier(&enemy->entry.initialize.model.model);
        const int md2_final_kick=(rank==2||carrier_final)&&effect==0x12&&md2_ordinary_lethal&&
            (md2_attack_lethal||(word(p+0x2f4)==0x10101u&&owned_reaction_invocation(enemy)&&
             current_md2->sequence_time>=0&&current_md2->sequence_time<current_md2->motion.frames&&
             !p[0x17c3]&&md2_front_recoil_sample(current_md2,p)));
        /* 20BBB0 starts0701 on the exhausted reverse kick before any
         * live counter probe. The same issued8FC proves the doubled Take. */
        const int gate_reverse_lethal=rank==3&&gate_md2_amplified&&effect==0x12&&
            word(p+0x2f4)==0x14400u&&!half(p+0x54a)&&word(p+0x17b4)==24&&
            word(p+0x17ac)>0&&word(p+0x17ac)<=24&&gate_md2_critical_sample(enemy,body,player,0);
        /*20A7B8/C8 skips mode1 pressure at rank2. Once28FB88 has
         *clamped this ordinary R102 MD2 Give12,20BB40/431664 goes straight
         *to20BBB0 (01/07); neither the interrupted attack nor idle phase
         *selects a live counter probe. Keep the actual Take/debit witness. */
        const int gate_rank2_lethal =
            rank == 2 && effect == 0x12 && source == player && !body->state->heat[0x10] && !p[0x622] &&
            !p[0x2f4] && !half(p + 0x3ac) && !half(p + 0x54a) && word(p + 0x17ac) > 0 &&
            word(p + 0x17ac) <= 12 && word(p + 0x17ac) <= half(p + 0x548) && word(p + 0x17b4) == 12 &&
            r102_em0a_player_contact(enemy, body, player) &&
            gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model) &&
            owned_reaction_invocation(enemy);
        /* 20A4CC/20A574 retained twice the actual Square power on the
         * issued normal attack's SEQ100. 20BB40 tests clamped HP before
         * the live counter probes; 431620[Give07-1] ->20BB80/20BB9C
         * starts02/00 without reselecting the interrupted attack. */
        const int gate_square_lethal =
            rank == 2 && effect == 7 && source == player && !body->state->heat[0x10] && !half(p + 0x54a) &&
            word(p + 0x2f4) == 0x11500u && word(p + 0x17ac) > 0 && word(p + 0x17ac) <= half(p + 0x548) &&
            word(p + 0x17ac) <= word(p + 0x17b4) && word(p + 0x17b4) == 2u * word(body->bytes + 0x4c) &&
            gate_md2_critical_sample(enemy, body, player, 1);
        /* 431620[Give07-1] ->20BB80/20BB9C also applies when the
         * completed2580B8 stun still owns ADC. The depleted-HP arm skips
         * live pressure/CAC8 probes; retain the real PL00 Take and exact
         * released, mirror-preserving ADC sample instead of treating0F01
         * as a live reaction after28FB88 has clamped its HP to zero. */
        const int gate_stun_square_lethal =
            rank == 2 && effect == 7 && source == player && !body->state->heat[0x10] && !half(p + 0x54a) &&
            word(p + 0x2f4) == 0x00010f01u && word(p + 0x16d0) == 0x04200082u &&
            word(p + 0x16d4) == 0x08000000u && p[0x17c3] <= 1 && current_md2->flags == 2u * p[0x17c3] &&
            isfinite(number(p + 0x17cc)) && number(p + 0x17cc) > 0 && word(p + 0x17ac) > 0 &&
            word(p + 0x17ac) <= half(p + 0x548) && word(p + 0x17ac) <= word(p + 0x17b4) &&
            word(p + 0x17b4) == word(body->bytes + 0x4c) && r102_em0a_player_contact(enemy, body, player) &&
            owned_reaction_invocation(enemy) &&
            arena_motion_sample_flags(current_md2, p, 0xadc, 3, current_md2->flags, 0, 0);
        const int gate_em0a_lethal =
            gate_reverse_lethal || gate_square_lethal || gate_stun_square_lethal ||
            (!half(p + 0x54a) && (rank == 1 || md2_final_kick || side_wide_pressure || gate_rank2_lethal) &&
             (md2_ordinary_lethal ||
              (!p[0x2f4] && (p[0x2f5] == 0x4b || p[0x2f5] == 0x15) && p[0x2f6] == 1 && !p[0x2f7] &&
               r102_em0a_player_contact(enemy, body, player))));
        const uint32_t excluded_behavior = gate_em0a_lethal ? 0x6020u : 0x806020u;

        const int r102_em00 = r102_close_em00_punch(enemy, p, effect);
        const int lethal_wave4=effect==7&&r101_wave4_em27(enemy,p)&&half(p+0x2f4)==0x0f01&&
            p[0x2f6]==1&&!p[0x2f7]&&word(p+0x17b4)==3&&p[0x17bd]==2;
        /* Registered AT0B EM02 on the same original Give07 dead-HP table. */
        const int lethal_area11_em02=effect==7&&r102_at0b_em02_punch(enemy,p,effect)&&
            registered_default_counter_owner(enemy,body,player)&&half(p+0x2f4)==0x0f01&&
            p[0x2f6]==1&&!p[0x2f7]&&word(p+0x17b4)==3&&p[0x17bd]==1;
        /* 431620[Give07-1] ->20BB80: with SEQ8 clear the dead-HP
         * branch writes02/00/00/00. It does not read placement/home/pose
         * or run the live counter probes. Keep the certified PL00 Take
         * profile and the original outer flags/status branches intact. */
        /* At rank two both MD0 and MD4 use mode one. 20A7C8 skips
         * pressure before 431638 -> 20BB80. The separate 20B05C guard
         * above still owns qualifying timed or expired blocks. */
        const unsigned occurrence=enemy->entry.initialize.model.occurrence;
        const int rank_two_square=rank==2&&((dependency==0x200&&occurrence==0)||
            (dependency==0x202&&occurrence==4));
        const int registered_square_lethal=(rank==1||rank_two_square)&&effect==7&&source==player&&ordinary_square_sequence(p)&&
            (heated_swing||registered_default_contact_owner(enemy,p,effect))&&
            gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model);
        /* 20A7B8 skips mode-1 pressure at rank two. SEQ10 clears the
         * 20B528/20B960 masks, so the lethal flip joins 20BB9C directly.
         * Move still owns the pending sound, impact, and death dispatch. */
        const int flip_lethal=md2_contact==R103_MD2_FLIP&&!call->effect&&word(p+0x17ac)>0&&
            word(p+0x17ac)<=4&&word(p+0x17b4)==4&&word(p+0x17c4)==1&&half(p+0x17c8)==0x2a;
        /* 20BB80 checks the clamped HP before the three counter probes.
         * A second kick on 2E0/2E8 can finish the target during recoil. */
        const int r102_pickup_lethal=r102_pickup_square&&word(p+0x17b4)==3&&
            word(p+0x17ac)>0&&word(p+0x17ac)<=3;
        /* The R101 carrier can take the last ordinary Square while the
         * issued MD0 idle or chase is active. 20BB40 tests depleted HP before
         * any live probes, and 431638 -> 20BB80 goes to 02/00 with SEQ8
         * clear. Mode two must not send this hit back to live pressure. */
        const int carrier_square_lethal =
            rank == 1 && !call->effect && source == player && !body->state->heat[0x10] &&
            !half(p + 0x54a) && r101_key_carrier_punch(enemy, p, effect) && p[0x17bd] == 2 &&
            word(p + 0x16d4) == 0x08000000u && !word(p + 0x6ec) && word(p + 0x17ac) > 0 &&
            word(p + 0x17ac) <= 3 && word(p + 0x17ac) <= half(p + 0x548) && word(p + 0x17b4) == 3 &&
            word(body->bytes + 0x4c) == 3 && square_combo_packet(body) &&
            gh_effect_registered_r101_em27_short_owner(&enemy->entry.initialize.model.model,
                                                       &enemy->entry.object.view) &&
            registered_player_ledger(enemy, body, player) && owned_reaction_invocation(enemy) &&
            current_md2->sequence_time >= 0 && current_md2->sequence_time < current_md2->motion.frames &&
            ((word(p + 0x2f4) == 0x20000u && word(p + 0x16d0) == 0x04000402u &&
              arena_motion_sample(current_md2, p, 0x98, 10, 0, 0)) ||
             (word(p + 0x2f4) == 0x10700u && word(p + 0x16d0) == 0x04000502u &&
              arena_motion_sample(current_md2, p, 0xb8, 10, 0, 0)));
        const int lethal_em27 =
            carrier_square_lethal || r102_pickup_lethal || released_finish || heat_recoil_finish ||
            (r105_square && p[0x17bd] == 2 &&
             (word(p + 0x2f4) == 0x10f01 || word(p + 0x2f4) == 0x11500 || word(p + 0x2f4) == 0x11600) &&
             word(p + 0x17ac) && word(p + 0x17ac) <= word(p + 0x17b4) &&
             word(p + 0x17b4) == word(body->bytes + 0x4c)) ||
            ((interrupted_kick || em27_kick) && lethal_interruption && word(p + 0x17b4) == 12) ||
            (balcony_strike && triangle && p[0x17bd] == 2 &&
             balcony_lethal_attack(&enemy->entry, &enemy->motion.motion, p));
        const int lethal_em0f=em0f_kick&&word(p+0x17ac)&&word(p+0x17ac)<=12&&word(p+0x17b4)==12;
        if ((opening_pair || r102_em00 || gate_em0a_lethal || arena_em0a || boss_strike || lethal_em27 ||
             lethal_em0f || r101_side_arena_punch(enemy, p, effect) || lethal_wave4 || lethal_area11_em02 ||
             registered_square_lethal || flip_lethal || r400_square || selector3_square || r202_square || partner_square ||
             r104_short_lethal) &&
            !half(p + 0x54a) && rank && (triangle || rank < 3) &&
            (p[0x17bd] == 1 || lethal_wave4 || lethal_em27 || lethal_em0f || selector3_square ||
             r202_square || partner_square || r104_short_lethal) &&
            !(flags & 0x2cu) && !(behavior & excluded_behavior) && !(status & 0x180040u) &&
            !(p[0x2f4] == 1 && p[0x2f5] == 0x16)) {
          p[0x2f4] = triangle ? 1 : 2;
          p[0x2f5] = triangle ? 7 : 0;
          p[0x2f6] = p[0x2f7] = 0;
          call->reacted = 1;
          call->phase = 5;
          return GH_ACTOR_MOTION_OK;
        }
        /* 431620[19-1] ->20BC2C: a genuine exhausted Give19 goes to
         *0301 before any live CAC8/D398/CD00/D140 probe. */
        if (r102_combo19 && !half(p + 0x54a) && word(p + 0x17ac) > 0 &&
            word(p + 0x17ac) <= word(p + 0x17b4) && !(flags & 0x2cu) && !(behavior & 0x806020u) &&
            !(status & 0x180040u)) {
          put(p + 0x2f4, 0x0301u);
          call->reacted = 1;
          call->phase = 5;
          return GH_ACTOR_MOTION_OK;
        }
        const int guard_counter=triangle&&r100_west_em02_em03(enemy,p)&&
            !p[0x2f4]&&p[0x2f5]==0x69&&p[0x2f6]==1&&p[0x2f7]==1&&
            (behavior&0x2000u)&&!(status&0x80040u)&&!body->state->heat[0x10]&&
            !word(player->bytes+0x5fc);

        if (guard_counter) {
            /* HEADINGS computed 2DA038 against this same live Player. */
            const float angle=number(p+0x760),timer=number(p+0x173c);
            if(!isfinite(angle)||!isfinite(timer))return stop(frontier,0x20b394);
            if(angle<1.5707964f){
                if(status&0x2000u){
                    restore_counter_hp(p);
                    put(p+0x16d4,status|0x4000u);
                    call->reacted=1;
                    call->phase=5;
                    return GH_ACTOR_MOTION_OK;
                }
                if(timer>0){
                    /* 20CAC8 draws for probe 1, then rejects effect12 before
                     * the timed 274238 counter is restarted. */
                    const gh_actor_motion_status roll=guard_timer_roll(body->state,p,rank,p[0x17bc]==1,frontier);
                    if(roll)return roll;
                    restore_counter_hp(p);
                    p[0x2f4]=p[0x2f6]=0;
                    p[0x2f5]=0x69;
                    p[0x2f7]=1;
                    call->phase=WEST_COUNTER_SOUND;
                    return finish_west_counter(call,enemy,frontier);
                }
                restore_counter_hp(p);
                p[0x2f4]=p[0x2f6]=p[0x2f7]=0;
                p[0x2f5]=0x6f;
                call->reacted=1;
                call->phase=5;
                return GH_ACTOR_MOTION_OK;
            }
        }
        /* 20B140 accepts frontal Give07 and Give12 during the bosses' recovery.
         * 20CAC8 selector0 returns false without the earlier draw. */
        const int boss_recover=boss_strike&&p[0x2f7]<=1&&!p[0x17bc];
        /* 430E20 maps both Give07 and Give12 to 20B05C. Each registered
         * MD2 script uses that same direction test after 20AF18. Keep
         * the independent arena fallback limited to its known variant. */
        const int md2_guard=(effect==7||effect==0x12)&&arena_md2_guard_take(enemy,body,player,rank,0);
        const int em0a_recover=p[0x2f7]<=1&&half(p+0x2f4)==0x6900&&
            (md2_guard||(arena_em0a&&p[0x2f7]==1&&effect==0x12)||registered_em0a_recover_take(enemy,p,player,effect));
        const int side_recover=r101_side_arena_punch(enemy,p,effect)&&p[0x2f7]==1&&p[0x17bc]==1;
        const int expired_guard=effect==0x12&&md2_expired_guard_handoff(enemy,body,player,rank);
        const int recover=(expired_guard||((boss_recover||em0a_recover||side_recover)&&
            half(p+0x2f4)==0x6900&&(p[0x2f6]==1||boss_guard_exit)))&&
            /* 20AF18 tests bit2000, including the guard-to-grab handoff.
             * 20B128 selects20B1E8 without CAC8 or a new cue. */
            (behavior&0x2000u)&&!(behavior&0x804020u)&&
            !(status&0x180040u)&&!(flags&0x12cu)&&p[0x17bd]==1&&rank&&(rank<=2||md2_guard||
            (boss_recover&&triangle&&registered_boss_guard_take(enemy,body,player,rank))||pressured_square);
        if(recover&&!body->state->heat[0x10]&&!word(player->bytes+0x5fc)){
            const gh_enemy_entry_bindings *binding=&enemy->entry.b;
            float from[3],to[3],angle;
            const float facing=number(p+0x760),timer=number(p+0x173c);
            if(!isfinite(facing)||!isfinite(timer)||!enemy->entry.object.view.alias_f0||!player->alias_f0)
                return stop(frontier,0x20b140);
            memcpy(from,enemy->entry.object.view.alias_f0,sizeof(from));
            memcpy(to,player->alias_f0,sizeof(to));
            if(gh_player_target_angle_002da038(binding->boot_elf,binding->boot_elf_bytes,from,to,
               number(p+0x104),3.1415927f,&angle,frontier))return stop(frontier,0x2da038);
            if(fabsf(angle)<=1.5707964f&&facing<1.5707964f){
                if(boss_recover&&(status&0x2000u)){
                    restore_counter_hp(p);
                    put(p+0x16d4,status|0x4000u);
                    call->reacted=1;
                    call->phase=5;
                    return GH_ACTOR_MOTION_OK;
                }
                if(timer>0){
                    if(md2_guard&&(call->counter.phase||call->counter.owner||call->counter.sound.model||
                       call->effect!=(effect==0x12?0x12:0)||call->reacted))return stop(frontier,0x20b1b0);
                    /* 20B168 can clear the B74 timer before the cue.
                     * The suspended cue never draws this roll again. */
                    const gh_actor_motion_status roll=guard_timer_roll(body->state,p,rank,p[0x17bc]==1,frontier);
                    if(roll)return roll;
                    restore_counter_hp(p);
                    if(md2_guard){
                        call->phase=MD2_GUARD_CUE;
                        return finish_kind_one_counter(call,&enemy->entry,rank,COUNTER_MD2_FRONT,frontier);
                    }
                    if(side_recover){
                        /* 20B1B0 restarts 274238's variant-1 cue without
                         * refreshing the timer while the 2000 flag is set. */
                        p[0x2f4]=p[0x2f6]=0;
                        p[0x2f5]=0x69;
                        p[0x2f7]=1;
                        call->phase=stamp2_counter_cue;
                        goto counter_cue;
                    }
                    call->phase=EM0A_COUNTER_START;
                    return em0a_counter_00274238(call,enemy,p,player,effect,rank,frontier);
                }
                restore_counter_hp(p);
                p[0x2f4]=0;p[0x2f5]=0x6f;p[0x2f6]=p[0x2f7]=0;
                call->reacted=1;
                call->phase=5;
                return GH_ACTOR_MOTION_OK;
            }
        }
        if(md2_guard||expired_guard)return stop(frontier,0x20b394); /* off-axis B74 probes */
        if(boss_guard_exit)return stop(frontier,0x20b390); /* off-axis exit */
        const uint32_t ignored=(recover||guard_counter)?0x2000u:0u;
        /* 20A7D0 suppresses the ordinary pressure gain for EM27 at rank one. */
        const int card_combo=effect==7&&registered_card_combo_take(enemy,p);
        if((em27_punch||side_em0f)&&p[0x17bd]==2&&rank>=2&&!selector_two_pressure)return stop(frontier,0x26ecd0);
        if (!rank || p[0x17bd] != ((boss_recovery||side_em0f||card_combo||selector3_square) ? 2u : 1u) || !half(p + 0x54a) || (flags & 0x2cu) ||
            (behavior & (opening_pair ? 0x806020u : 0x802020u) & ~ignored) ||
            (status & 0x80040u) || (p[0x2f4] == 1 && p[0x2f5] == 0x16)) {
#ifdef GH_NATIVE_STARTUP_QA
            qa_stamp8_take("reaction-state",enemy,p,body,source,owner,player,rank,call->phase,
                (unsigned)hit_probe_selector,ordinary_punch,opening_pair,triangle);
            if(half(p+0x640)==11&&enemy->entry.object.view.alias_f0&&player->alias_f0){
                float from[3],to[3],angle=0;uint32_t angle_bits=0,qa_pc=0;
                memcpy(from,enemy->entry.object.view.alias_f0,12);memcpy(to,player->alias_f0,12);
                fenv_t qa_env;const int saved_env=!feholdexcept(&qa_env);
                const int result=saved_env?gh_player_target_angle_002da038(enemy->entry.b.boot_elf,
                    enemy->entry.b.boot_elf_bytes,from,to,number(p+0x104),3.1415927f,&angle,&qa_pc):-1;
                if(saved_env)fesetenv(&qa_env);memcpy(&angle_bits,&angle,4);
                fprintf(stderr,"QA_R100_COUNTER_GEOMETRY {\"work_clock\":%u,\"angle_status\":%d,\"angle_frontier\":%u,\"angle_bits\":%u,\"face_bits\":%u,\"counter_timer_bits\":%u,\"behavior\":%u,\"counter_owner\":%u}\n",
                    word((const uint8_t *)enemy->entry.b.work+0x210),result,qa_pc,angle_bits,
                    word(p+0x760),word(p+0x173c),word(p+0x16d0),registered_default_counter_owner(enemy,body,player));
            }
            fprintf(stderr, "QA_ENEMY_HIT_STATE {\"pc\":\"0020A7E0\",\"rank\":%u,"
                "\"mode\":%u,\"hp\":%u,\"flags\":%u,\"behavior\":%u,\"status\":%u,"
                "\"state\":%u,\"phase\":%u,\"effect\":%u}\n",
                (unsigned)rank, (unsigned)p[0x17bd], (unsigned)half(p + 0x54a),
                (unsigned)flags, (unsigned)behavior, (unsigned)status,
                (unsigned)p[0x2f4], (unsigned)p[0x2f5], (unsigned)effect);
#endif
            return guarded_damage_stop(frontier,0x20a7e0,"gh_enemy202_hit.reaction_state",
                __func__,__LINE__,call,&enemy->entry,body,source,player,rank);
        }
        /* Both bosses use 20CAC8 selector0, 20D398 selector2, and 20CD00 selector1.
         * At rank one the original probes decline Give07 and Give12 without MT. */
        const unsigned hit_probe=boss_recovery?2u:(boss_strike||side_em0f)?0u:(unsigned)hit_probe_selector;
        const unsigned dodge_probe=(boss_recovery||boss_strike)?2u:side_em0f?0u:(unsigned)hit_probe_selector;
        /* 20CE94 aliases selectors two and three. At rank one both
         * reach the low-five-bit probe at 20CEE8. */
        const unsigned counter_kind=r400_idle_combo19_take(enemy,player,effect)?1u:
            selector3_square?3u:(boss_recovery||escort_square)?2u:(unsigned)counter_selector;
        if (p[0x17bc] != hit_probe || p[0x17ba] != dodge_probe ||
            p[0x17b9] != counter_kind || p[0x17bb] != (side_em0f?0u:1u))
            return stop(frontier, 0x20cac8);
        /* 20D138 returns 0. With selector 1, 20CAC8 draws once before
         * rejecting effect 7. 20D398 requires selector 3 for effect 7,
         * and 20CD00 rejects selector 0. Selector 1 returns at rank 1.
         * The rank2+ selector1 branch has an additional counter draw. */
        /* Selector zero returns from CAC8 without a draw. For the verified
         * amplified Give12, 20D45C, 20CD60 and 20D210 each decline on
         * SEQ100 before any MT draw. Keep the ordinary probe order below. */
        if (boss_strike && triangle && rank >= 2 && (flags&0x100u)&&!boss_amplified)
            return stop(frontier, 0x20d398);
        const int opening_collateral_counter=(opening_square_pressure&&opening_square_collateral)||stamp8_square_contact;
        /* 20CEA4 selects the low-five-bit roll from rank two onward
         * for Give07 selector one, including the pressured grab. */
        const gh_actor_model *counter_model=&enemy->entry.initialize.model.model;
        const gh_object_view *counter_resource=&enemy->entry.resource;
        const int boss_square_counter=boss_strike&&effect==7&&counter_selector==1&&
            (rank==2||pressured_square)&&source==player&&gh_enemy_entry_model_is_registered(counter_model)&&
            enemy->motion.motion.b.model==counter_model&&counter_resource->file_extent_known&&
            counter_resource->file_extent<=counter_resource->size&&
            enemy->motion.motion.b.resource==counter_resource->bytes&&
            enemy->motion.motion.b.resource_bytes==counter_resource->file_extent;
        /* 431EB0[7-1] -> 20CE34, dep200 -> 20CE78: selector 1 at rank
         * two uses the same 20CEE8 low-five-bit probe as the twins. */
        const int em00_counter=rank==2&&source==player&&
            registered_em00_square_probe(enemy,p,effect,opening_move,behavior,status);
        const int square_probe=r102_combo19||east_square||east_exchange||opening_collateral_counter||boss_square_counter||em00_counter||
            (r105_square&&r105_pressure);
        if (!triangle && counter_selector && rank >= 2 && !square_probe&&!evade&&!twin_command){
#ifdef GH_NATIVE_STARTUP_QA
            fprintf(stderr,"QA_COUNTER_PROBE_STOP {\"pc\":\"0020CD00\",\"handle\":%u,\"rank\":%u,"
                "\"effect\":%u,\"power\":%u,\"bank\":%u,\"program\":%u,\"take_flags\":%u,"
                "\"source_is_player\":%u,\"registered_model\":%u,\"motion_model_matches\":%u,"
                "\"resource_matches\":%u,\"counter_selector\":%u,\"selector17b9\":%u,"
                "\"face_bits\":%u,\"rate_bits\":%u,\"stun_bits\":%u,\"block_bits\":%u,"
                "\"counter_vital\":%u,\"sequence_flags\":%u,\"heat\":%u,\"player_boost\":%u,"
                "\"status\":%u,\"rng_index\":%u}\n",
                enemy->entry.handle,rank,effect,word(body->bytes+0x4c),word(body->bytes+0x40),
                half(body->bytes+0x44),word(body->bytes+0x60),source==player,
                gh_enemy_entry_model_is_registered(&enemy->entry.initialize.model.model),
                enemy->motion.motion.b.model==&enemy->entry.initialize.model.model,
                enemy->motion.motion.b.resource==enemy->entry.resource.bytes,
                counter_selector,p[0x17b9],word(p+0x760),word(p+0x5a8),word(p+0x17cc),
                word(p+0x1740),word(p+0x17ac),flags,body->state->heat[0x10],
                word(player->bytes+0x5fc),status,body->state->random.index);
#endif
            return guarded_damage_stop(frontier,0x20cd00,"counter_selector_rank",__func__,
                __LINE__,call,&enemy->entry,body,source,player,rank);
        }
        /* Selector 2 validates the east EM27 row without the selector 1 draw. */
        if ((hit_probe_selector || (boss_strike&&triangle) || card_triangle || (triangle&&r105_pressure)) && !side_em0f) {
            gh_game_mt mt=body->state->random;
            uint32_t probe_random;
            /* A balcony fighter retains the EM00 spawn request after its
             * EM27 exchange. CAC8 draws at CB18 for selector one only.
             * D7A8 then uses its own roll and CD00 runs once below. */
            const int exchanged=balcony_strike&&triangle&&p[0x17bc]==2;
            if (hit_probe_selector&&!exchanged&&gh_game_mt_next_0030f348(&mt, &probe_random))
                return stop(frontier, 0x31cfe0);
            /* 432320 -> D51C uses the same selector-one D398 draw
             * for Give19. 432044 -> CE78 with 17B9 zero skips CD00. */
            if(triangle||attached19||r102_combo19){
                uint32_t pc=0;
                const unsigned counter=triangle_counter(p,player,body->state,rank,(opening_200&&!exchanged)||boss_strike,&mt,&pc);
                if(pc)return stop(frontier,pc);
                if(counter){
                    body->state->random=mt;
                    counter_mode(p,counter,counter==0x70);
                    call->phase=5;
                    return GH_ACTOR_MOTION_OK;
                }
            }
            body->state->random=mt;
        }
        /* Give22 consumes CAC8 only with selector one. 4322C0 and 431EB0
         * select the D398/CD00 returns. D140 rejects it before the
         * threshold draw. 431780[22h-1] shares Give07's 20BD6C wall ray. */
        if(command7)goto d140_finished;
        const float block = number(p + 0x1740);
        if (!isfinite(block)) return stop(frontier, 0x20d140);
        if(selector3_square||escort_square||boss_recovery||square_probe||evade){
            /* 20CD00 handles the rank/selector-specific second probe. */
            const float face=number(p+0x760),rate=number(p+0x5a8),stun=number(p+0x17cc);
            if(!isfinite(face)||!isfinite(rate)||!isfinite(stun))
                return stop(frontier,0x20cd00);
            if(((status&0x04000000u)||(!body->state->heat[0x10]&&!word(player->bytes+0x5fc)))&&
                !(flags&0x100u)&&(int32_t)word(p+0x17ac)>0&&face<=2.3561945f&&
                rate>=1.0f&&block<=0&&stun<=0){
                uint32_t draw;
                if(gh_game_mt_next_0030f348(&body->state->random,&draw))
                    return stop(frontier,0x31cfe0);
                /* Give18 skips D398 (4322C0), then 432010 selects 20CFF0.
                 * At rank two 20D034..54 selects 0A00 on three low zero bits. */
                /* 20CEC4 selects the low four bits for selector two
                 * from rank two. Rank one retains 20CEE8's five bits. */
                const unsigned mask=selector_two_pressure&&rank>=2?15u:31u;
                if(evade?!(draw&7u):(draw&mask)==3){
                    counter_mode(p,0xa,0);
                    call->phase=5;
                    return GH_ACTOR_MOTION_OK;
                }
            }
        }
        /* 20D218 returns before the counter RNG on the amplified effect-7 Take. */
        /* Matched20D140: SEQ100 returns before rank/threshold RNG for every
         * admitted receiver. Earlier CAC8/D398/CD00 probes retain their order. */
        /* Bind the certified published Take as well as its canonical owner.
         * Original C must not turn an unsupported/corrupted host contract
         * into a newly admitted caller merely because its model is valid. */
        /* 20CEA4 declines selector 1 at rank one. MD2 selector 0 also
         * reaches 20D140 without a CD00 roll, with the rank-two limit. */
        const int front_counter=effect==7&&behavior==0x04200002u&&
            !body->state->heat[0x10]&&!word(player->bytes+0x5fc)&&
            ((rank==1&&boss_strike&&arena_counter_state(p,0))||
             (rank==2&&r103_arena_em0a(enemy,p)&&arena_counter_state(p,1)));
        if(front_counter||(rank==1&&source==player&&isfinite(number(p+0x760))&&number(p+0x760)<=1.5707964f&&
           isfinite(number(p+0x17cc))&&registered_default_contact_profile(enemy,p,effect,1)&&
           ordinary_counter_model(&enemy->entry.initialize.model.model))){
            int selected=0;
            const gh_actor_motion_status counter_result=original_d140_step(call,enemy,body,player,rank,&selected,frontier);
            if(counter_result)return counter_result;
            if(selected)return GH_ACTOR_MOTION_OK;
            goto d140_finished;
        }
        const int skip_counter = (flags & 0x100u) != 0;
        if (p[0x17bb] && !skip_counter && !word(player->bytes + 0x5fc) && block <= 0 &&
            !body->state->heat[0x10] && !(number(p + 0x17cc) > 0)) {
            uint32_t random;
            if (gh_game_mt_next_0030f348(&body->state->random, &random))
                return stop(frontier, 0x31cfe0);
            unsigned threshold = (random & 3) + (rank == 5 ? 2u : rank >= 3 ? 3u : rank == 2 ? 4u : 5u);
            if (p[0x17c1]) threshold -= 2;
            p[0x17bf]++;
            if (p[0x17bf] > 100) p[0x17bf] = 100;
            if (p[0x17bf] >= threshold) {
                const int close_punch = r102_combo19 || r102_close_em00_punch(enemy, p, effect);
                const int stamp2=r102_stamp2_punch(enemy,p,effect);
                const int east_em00=ordinary_punch&&dependency==0x200&&enemy->entry.b.work->room==0x102&&
                    half(p+0x640)==3&&p[0x1650]==1;
                const int at0b_em02=r102_at0b_em02_punch(enemy,p,effect);
                /* 20D348 uses variant 1 for the authored arena EM00/EM03,
                 * with 274238's default timer class for both dependencies. */
                const int key_carrier=r101_key_carrier_punch(enemy,p,effect);
                /* The original frontal 20D348 branch uses the same dep0250 timer
                 * for the ordinary Give07 in the turning clip and the grab windup. */
                const int r104_turn_counter=r104_recovery&&word(p+0x2f4)==0x01010800u&&
                    !half(p+0x3ac);
                const int r104_counter=r104_ordinary||(r104_triangle&&grab_windup)||r104_turn_counter;
                /* 447130[227 - 204] selects 27438C for the exchanged
                 * actor as well. The live Give was checked before damage. */
                const int recoil_kick=em27_kick&&word(p+0x2f4)==0x10101u&&gh_enemy_entry_has_exchange_item(&enemy->entry)&&
                    gh_enemy_entry_model_is_r105_em27(&enemy->entry.initialize.model.model)&&
                    registered_player_ledger(enemy,body,player)&&!word(p+0x6ec)&&
                    word(p+0x17ac)==half(p+0x54a)+12u&&word(p+0x17b4)==12&&
                    owned_reaction_invocation(enemy)&&front_recoil_pair_flags(&enemy->motion.motion,p,
                        0x2e0,kick_flags,enemy->motion.motion.flags);
                const int balcony_counter=balcony_strike&&balcony_counter_source(enemy,player,effect,kick_flags);
                const int em27_counter=east_exchange||room_swing||
                    (street_unarmed_take&&source==player&&r102_unarmed_counter(enemy,p,player,0))||
                    (card_triangle&&(attached_exchange_kick(enemy,p)||released_windup_counter(enemy,p,player,rank,0)))||
                    r105_square||recoil_kick||(interrupted_kick&&kick_power==12)||
                    balcony_counter||key_carrier||(em27_punch&&enemy->entry.b.work->room==0x101);
                const int synchronous_counter=r102_combo19||stamp2||east_em00||r102_em03_punch(enemy,p,effect)||at0b_em02||
                    r101_side_arena_punch(enemy,p,effect)||em27_counter||r104_counter;
                const int registered_counter=registered_default_counter_owner(enemy,body,player);
                const int faces=number(p+0x760)<=1.5707964f;
                /* 20D2F8 sets the face result; 20D30C still draws after the facing test has ruled out the counter. */
                const int r104_rear_pressure=r104_recovery&&p[0x2f5]==8&&!faces;
                uint32_t retry=UINT32_MAX;
                gh_game_mt random_state = body->state->random;
                if ((!at0b_em02||faces)&&gh_game_mt_next_0030f348(&random_state,&retry))
                    return stop(frontier,0x31cfe0);
                if(!(retry&3u)&&faces){
                    /* 20D140 tests facing and the mandatory second draw before
                     * calling 274238. An unavailable counter target must not
                     * reject the ordinary Take when that call is not selected. */
                    const int boss_punch=boss_square_counter&&opening_square_producer&&
                        !word(body->bytes+0x40)&&word(body->bytes+0x60)==3;
                    if(!triangle&&!evade&&!close_punch&&!synchronous_counter&&!r103_arena_punch_target(enemy,dependency)&&
                       !r104_rear_pressure&&!opening_square_pressure&&!opening_square_melee_counter&&
                       !registered_counter&&!boss_punch&&!md2_square){
                        body->state->random=random_state;
#ifdef GH_NATIVE_STARTUP_QA
                        fprintf(stderr,"QA_SQUARE_COUNTER_STOP {\"effect\":%u,\"power\":%u,"
                            "\"bank\":%u,\"program\":%u,\"take_flags\":%u,\"source_is_player\":%u,"
                            "\"player_state\":%u,\"player_skill\":%u,\"state\":%u,\"hp\":%u,"
                            "\"rank\":%u,\"face_bits\":%u,\"flags16d0\":%u,\"flags16d4\":%u,"
                            "\"sequence\":%u,\"counter_count\":%u,\"threshold\":%u,\"rng_index\":%u}\n",
                            effect,word(body->bytes+0x4c),word(body->bytes+0x40),half(body->bytes+0x44),
                            word(body->bytes+0x60),source==player,word(player->bytes+0x2f4),word(player->bytes+0x5e8),
                            word(p+0x2f4),half(p+0x54a),rank,word(p+0x760),word(p+0x16d0),word(p+0x16d4),
                            half(p+0x3ac),p[0x17bf],threshold,body->state->random.index);
#endif
                        call->phase = 6;
                        return stop(frontier, 0x20d2a0);
                    }
                    /* 20D324 restores capped HP before 274238. Use the
                     * same resumable 7C cue and final MT reset as 20B140. */
                    if(arena_em0a||boss_strike||md2_square){
                        body->state->random=random_state;
                        restore_counter_hp(p);
                        call->phase=EM0A_COUNTER_START;
                        return em0a_counter_00274238(call,enemy,p,player,effect,rank,frontier);
                    }
                    /* The disc's 447130 entry for dependency 20A selects the
                     * same default timer at 27428C. The existing Take binding
                     * identifies both the player contact and the receiver. */
                    const int queued_counter=(triangle&&(canonical_triangle||r100_west_em02_em03(enemy,p)||
                        gh_enemy_em0a_triangle_take(enemy,p)))||opening_square_melee_counter||registered_counter;
                    if(queued_counter&&rank==1&&gh_enemy_entry_model_is_default_counter(
                        &enemy->entry.initialize.model.model)){
                        body->state->random=random_state;
                        restore_counter_hp(p);
                        call->phase=DEFAULT_COUNTER_CALLEE;
                        return finish_default_d140_counter(call,enemy,rank,frontier);
                    }
                    if(close_punch||synchronous_counter||queued_counter){
                        /* Preserve 20D140's earlier pressure and retry draws on
                         * the staged stream until the original commit point. */
                        uint32_t duration=0;
                        const int refresh_timer=!(word(p+0x16d0)&0x2000u);
                        if(refresh_timer){
                            const gh_counter_timer_arm arm=gh_enemy_counter_profile_00274238(word(p+0x564));
                            uint32_t pc;
                            if(gh_enemy_counter_delay_00274238(arm,rank,&random_state,&duration,&pc))
                                return stop(frontier,pc);
                        }
                        if(queued_counter||synchronous_counter){
                            /* 20D348 passes variant 1. Both cue paths commit
                             * once before sound, and draw the reset after it. */
                            body->state->random=random_state;
                            restore_counter_hp(p);
                            if(refresh_timer)memcpy(p+0x173c,&duration,4);
                            p[0x2f4]=p[0x2f6]=0;
                            p[0x2f5]=0x69;
                            p[0x2f7]=1;
                            if(queued_counter){
                                call->phase=WEST_COUNTER_SOUND;
                                return finish_west_counter(call,enemy,frontier);
                            }
                            call->phase=stamp2_counter_cue;
                        }else{
                            uint32_t reset;
                            if(gh_game_mt_next_0030f348(&random_state,&reset))return stop(frontier,0x31cfe0);
                            body->state->random=random_state;
                            counter_mode(p,0x69,0);
                            if(refresh_timer)memcpy(p+0x173c,&duration,4);
                            p[0x17bf]=(uint8_t)(reset%3u);
                            call->phase=5;
                            return GH_ACTOR_MOTION_OK;
                        }
                    }else{
                        body->state->random=random_state;
                        restore_counter_hp(p);
                        call->phase=15;
                        return guarded_damage_stop(frontier,0x274238,"gh_enemy202_hit.counter_owner",
                            __func__,__LINE__,call,&enemy->entry,body,source,player,rank);
                    }
                }
                body->state->random=random_state;
            }
        }
d140_finished:
        if(call->phase==3)call->phase=4;
    }
counter_cue:
    if(call->phase==stamp2_counter_cue){
        gh_actor_motion_status status=enemy_receive_sound(call,enemy,0,0x7c,frontier);
        if(status)return status;
        put(p+0x17c4,UINT32_MAX);
        put_half(p+0x17c8,0);
        call->phase=stamp2_counter_reset;
    }
    if(call->phase==stamp2_counter_reset){
        uint32_t reset;
        if(gh_game_mt_next_0030f348(&body->state->random,&reset))return stop(frontier,0x31cfe0);
        p[0x17bf]=(uint8_t)(reset%3u);
        call->phase=5;
    }
    if (call->phase == 4) {
        /* 431780[18-1] -> 20C0C4. For the unstunned twins 17C1
         * bypasses the rank test, and 20C248 selects 0201 variant one. */
        if(evade){
            put(p+0x2f4,0x01000201u);
            call->reacted=1;call->phase=5;
            return GH_ACTOR_MOTION_OK;
        }
        /* 431780[19-1] ->20C288. Ordinary 200/203 reach C484.
         * With SEQ100, C2D4 commits 0301 through CA90. */
        if(combo19){
          if (r102_combo19) {
            /* Committed real Take19; never reconstruct it from a later packet. */
            enemy->r102_wall19.resource = enemy->entry.resource.source;
            enemy->r102_wall19.source = player;
            enemy->r102_wall19.source_bytes = player->bytes;
            enemy->r102_wall19.handle = enemy->entry.handle;
            enemy->r102_wall19.request_flags = enemy->entry.request.flags;
            enemy->r102_wall19.saved = word(p + 0x17ac);
            enemy->r102_wall19.power = word(p + 0x17b4);
            enemy->r102_wall19.before = half(p + 0x54a);
            enemy->r102_wall19.after = half(p + 0x54a);
            enemy->r102_wall19.debit = 0;
            enemy->r102_wall19.stage = ((const uint8_t *)enemy->entry.b.work)[0x5b1];
            enemy->r102_wall19.valid = 2;
          }
            put(p+0x2f4,(attached19||r102_combo19)&&(half(p+0x3ac)&0x100u)?0x0301:0x0101);
            call->reacted=1;call->phase=5;
            return GH_ACTOR_MOTION_OK;
        }
        /* 43D870[20B-208], 214, 215 and 250 all select the 24C028 return. */
        if(!selector3_square&&!boss_strike&&!r202_square&&!r104_recovery&&!r104_ordinary&&!r104_triangle){
            gh_actor_motion_status status = first_punch_wall(enemy->b.actors,p,frontier);
            if (status) return status;
        }
        p[0x2f4] = 1;
        const int stunned = number(p + 0x17cc) > 0;
        /* Original20BD7C..20BE0C selects the standing reaction from stun
         * orSEQ100, then dependency. Rank, room and incoming motion are not
         * selectors. The exceptional dependencies take01/08/variant4. */
        const int amplified_square = effect==7&&(half(p+0x3ac)&0x100u);
        const int exceptional_square=effect==7&&(stunned||amplified_square)&&
            (dependency==0x226||(dependency>=0x20f&&dependency<=0x211)||
             (dependency>=0x270&&dependency<=0x274));
        /* 20BF04..20BFFC selects 0701 for an amplified Give12 on
         * the ordinary dependency path, including the arena bosses. */
        const int triangle_fall=stunned||((canonical_triangle||card_triangle||interrupted_kick||r104_triangle||md2_amplified||boss_strike)&&
            (half(p+0x3ac)&0x100u));
        p[0x2f5] = exceptional_square?8:triangle ? (triangle_fall ? 7 : 1) : (stunned || amplified_square ? 1 : 0);
        p[0x2f6] = 0;
        p[0x2f7] = exceptional_square?4:0;
        call->reacted = 1;
        call->phase = 5;
    }
    return GH_ACTOR_MOTION_OK;
}


static unsigned save_rank_for(int score, const uint8_t *thresholds) {
    unsigned bracket = 0;
    while (bracket < 5 && (int32_t)word(thresholds + bracket * 4) <= score) bracket++;
    return bracket < 3 ? bracket + 1 : 5;
}

static gh_actor_motion_status hit_rank_points_001fa280(const gh_enemy_entry_bindings *b,
    const uint8_t *thresholds,unsigned points,uint32_t *frontier)
{
    if(!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0;
    if(!b||!thresholds||points>INT16_MAX||!b->work||!b->init)return GH_ACTOR_MOTION_ARGUMENT;
    gh_core_save_view save = b->save;
    if (!save.bytes) return GH_ACTOR_MOTION_OK;
    if (save.size < 0x20) return stop(frontier, 0x1fa280);
    if ((word((const uint8_t *)b->work + 0x5e4) & 0x400000u) || save.bytes[0x1f] == 2)
        return GH_ACTOR_MOTION_OK;
    if (word(save.bytes + 0x14) & 0x4000000u)
        return stop(frontier, 0x1fa2ec); /* 568240's cheat-path input owner. */

    const int old = (int16_t)half(save.bytes + 0x1c);
    const unsigned old_rank = save_rank_for(old, thresholds);
    static const float gain[] = {1.5f, 1.2f, 1.0f, 0.7f, 0.5f};
    fenv_t saved;
    if (feholdexcept(&saved)) return stop(frontier, 0x1fa3fc);
    if (fesetround(FE_TOWARDZERO)) {
        (void)fesetenv(&saved);
        return stop(frontier, 0x1fa3fc);
    }
    volatile float multiplier = gain[old_rank-1];
    if ((uint16_t)b->init->continue_count > 1) multiplier = multiplier * 0.8f;
    volatile float gain_points = multiplier * (float)points;
    if (fesetenv(&saved)) return stop(frontier, 0x1fa3fc);

    int score = (int16_t)(uint16_t)(old + (int)gain_points);
    if (score < 0) score = 0;
    int32_t maximum = (int32_t)word(thresholds + (save.bytes[0x1f] == 0 ? 4 : 16));
    if (maximum < 1 || maximum > INT16_MAX) return stop(frontier, 0x1fa4bc);
    if (score >= maximum) score = maximum - 1;
    unsigned rank = save_rank_for(score, thresholds);
    if (rank + 1 < old_rank) rank = old_rank - 1;
    if (rank == 4) rank = 3;
    if (old_rank < rank) save.bytes[0x1e] = 1;
    if (rank < old_rank && save.bytes[0x1e]) {
        save.bytes[0x1e]--;
        score = (int16_t)half(thresholds + (rank - 1) * 4);
    }
    put_half(save.bytes + 0x1c, (uint16_t)score);
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy202_hit_rank_points_001fa280(gh_enemy_actor *enemy,
    const uint8_t *thresholds,unsigned points,uint32_t *frontier)
{
    return hit_rank_points_001fa280(enemy?&enemy->entry.b:NULL,thresholds,points,frontier);
}

gh_actor_motion_status gh_enemy202_hit_rank_001fa280(
    gh_enemy_actor *enemy, const uint8_t *thresholds, uint32_t *frontier)
{
    return gh_enemy202_hit_rank_points_001fa280(enemy, thresholds, 4, frontier);
}

/* The two 123-entry tables at 4300C0 and 4302B0 split on the
 * runtime dependency (+564), including TXE exchanges. The first
 * supplies fixed Give07 points. The second supplies the base before
 * 208E84 doubles it according to one MT bit. */
unsigned gh_enemy_stun_base_00208e08(uint32_t dependency,int variable)
{
    switch(dependency){
    case 0x227: case 0x228: case 0x229: case 0x22a: case 0x22b:
    case 0x22c: case 0x22d: case 0x22e: case 0x22f:
    case 0x23a: case 0x241: case 0x24a: case 0x24b: case 0x25a:
        return variable?12u:8u;
    case 0x204: case 0x209: case 0x21f: case 0x220: case 0x221:
    case 0x222: case 0x223: case 0x244: case 0x24f: case 0x250:
    case 0x251: case 0x252: case 0x256: case 0x25b: case 0x260:
    case 0x264: case 0x265: case 0x26a: case 0x275: case 0x276:
    case 0x278: case 0x279: case 0x27e:
        return variable?8u:5u;
    default:return variable?15u:10u;
    }
}

gh_actor_motion_status gh_enemy202_hit_stun_0028ed28(gh_enemy_actor *enemy, uint32_t *frontier) {
    if (!frontier) return GH_ACTOR_MOTION_ARGUMENT;
    *frontier = 0;
    if (!enemy || !enemy->entry.object.view.bytes || enemy->entry.object.view.size < 0x17d0)
        return GH_ACTOR_MOTION_ARGUMENT;
    uint8_t *p = enemy->entry.object.view.bytes;
    const float timer = number(p + 0x17cc);
    const gh_hitarea_object *body = &enemy->hitareas.units[0];
    const uint16_t effect = body->bytes && body->size >= 0x48 ? half(body->bytes + 0x46) : 0;
    const gh_title_player_view *ceramic_source=NULL;
    const int ceramic=effect==0x32;
    /* 4300B0 and 4302C8 dispatch this contact to the existing single-draw
     * 208E84 increment before the common amplification and 17CC timer test. */
    if(ceramic&&(word(p+0x2f4)!=0x00000101u||
       gh_hitarea_object_last_hit_actor(body,&ceramic_source)||!gh_enemy_r102_om338_take(enemy,ceramic_source)))
        return stop(frontier,0x208e48);
    const gh_title_player_view *source=NULL;
    const int has_source=(effect==0x18||effect==0x2a||effect==0x0f||effect==0x30||effect==0x19||effect==0x1c||effect==0x22)&&body->bytes&&body->size>=0x50&&
        !gh_hitarea_object_last_hit_actor(body,&source)&&source&&source->bytes&&source->size>=0x600;
    const int heat_contact=has_source&&
        ((effect==0x2a&&(gh_r702_wake2a_post(enemy,source)||em56_wake2a_post(enemy,source)))||
         r103_give2a_contact(enemy,source,effect,(int32_t)word(body->bytes+0x4c))||
         (r100_stamp31_heat_receiver(&enemy->entry)&&word(p+0x2f4)==0x0101&&word(p+0x17b4)==5&&
          activation_wave_source(&enemy->entry,body,source,source)));
    const int back_circle=has_source&&back_circle_contact(enemy,source,effect);
    /* 42FFF0[18-2] and 4302B0[214/215-204] both reach 208E84. */
    const int attached19 =
        has_source && effect == 0x19 &&
        (registered_em03_attached19(enemy, source, ATTACHED19_HIT) ||
         /* 42FFF0[19-2] ->208E48, 276 ->208E80:
                             * the genuine paid Give19 uses one MT bit and
                             * base8, including an interrupted4B own-C1. */
         (word(p + 0x564) == 0x276 && word(body->bytes + 0x44) == 0x19000au &&
          word(body->bytes + 0x4c) == 10 && registered_player_take(enemy, body, source, 0x276) &&
          gh_late_square_post(&enemy->motion.motion)) ||
         gh_late_boss_19_post(enemy, source) || gh_r702_19_post(enemy, source) ||
         /* 42FFF0[19-2] ->208E48: dep200 keeps the default base15,
          * one MT bit at208E84 and SEQ100's factor3 at208F64. */
         gh_enemy_r102_em00_combo19_recoil(enemy, source));
    const int standing=attached19||(has_source&&(effect==0x18?twin_evade_strike_post(enemy,source):
        (effect==0x19||effect==0x1c||effect==0x22)&&r103_standing_post(enemy,source,effect)));
    const int grenade=has_source&&grenade_contact(enemy,source,effect,word(body->bytes+0x4c));
    const gh_title_player_view *om307_source=NULL;
    const int om307=effect==0x53&&!gh_hitarea_object_last_hit_actor(body,&om307_source)&&
        (r100_om307_contact(enemy,body,om307_source)||registered_em0a_om307_contact(enemy,body,om307_source))&&
        (word(p+0x2f4)==0x00000a01u||word(p+0x2f4)==0x00006f00u);
    if(effect==0x53&&!om307)return stop(frontier,0x208f34);
    const int triangle = effect==0x12&&word(p+0x564)==0x20f?r101_em0f_kick(enemy,p,1):
        triangle_take_supported(enemy, p, effect);
    const int amplified = (half(p + 0x3ac) & 0x100u) != 0;
    const int shockwave=effect==0x27&&(gh_enemy_registered_roulette_shockwave_take(enemy)||word(p+0x564)==0x214||word(p+0x564)==0x215||
        r104_em03_damage_receiver(enemy,p)||r200_shockwave_receiver(enemy,p)||r100_stamp10_roulette_receiver(enemy,p));
    const int boss_square=effect==7&&r103_boss_player_strike_target(enemy,p);
    const gh_title_player_view *catapult_source=NULL;
    const int catapult=effect==0x52&&!gh_hitarea_object_last_hit_actor(body,&catapult_source)&&
        r200_catapult_contact(enemy,body,catapult_source);
    const int r202_punch =
        (effect==0x19&&word(body->bytes+0x44)==0x19000au&&word(body->bytes+0x4c)==10&&
         word(p+0x564)==0x276&&word(p+0x17b4)==((half(p+0x3ac)&0x100u)?20u:10u)&&gh_late_square_post(&enemy->motion.motion))||
        (effect == 7 &&
        ((word(body->bytes + 0x4c) == 3 && (gh_r202_square_result(&enemy->motion.motion, p) ||
                                            gh_late_square_post(&enemy->motion.motion))) ||
         (word(body->bytes + 0x4c) == word(p + 0x17b4) &&
          (((word(p+0x564)==0x26a || (word(p+0x564)==0x256&&word(p+0x17b4)==4)) && gh_late_square_post(&enemy->motion.motion)) ||
           gh_r501_square_result(&enemy->motion.motion)))));
    const int r104_punch = effect == 7 && word(body->bytes + 0x4c) == 3 &&
                           gh_enemy203_is_r104_entry(&enemy->entry.request, enemy->entry.b.work->room) &&
                           (((half(p + 0x2f4) == 0x0101 || half(p + 0x2f4) == 0x0001 ||
                              r104_critical_square_result(enemy, p, 2) ||
                              (half(p + 0x2f4) == 2 && r104_short_square_take(enemy, p, 1))) &&
                             !p[0x2f6] && !p[0x2f7]) ||
                            ((half(p + 0x2f4) == 0x2100 || r104_square_brace_is_exposed(p)) &&
                             r104_player_punch(enemy, p, effect)));
    const int stamp8_square=r100_stamp8_square_post(enemy,p,body);
    const int body_collateral=effect==0x2e?gh_enemy_registered_body_collateral_take(enemy):
        registered_em0a_body_take(enemy,effect);
    const gh_title_player_view *amplified_source=NULL;
    const int registered_amplified=(effect==7||triangle)&&
        !gh_hitarea_object_last_hit_actor(body,&amplified_source)&&
        ((effect==0x12&&gh_enemy_r103_leap_critical_post(&enemy->entry.initialize.model.model)&&
          balcony_leap_critical_take(enemy,amplified_source))||
         registered_md2_amplified_post(enemy,body,amplified_source,0)||
         gh_enemy_md2_heat_reaction(enemy,amplified_source)||
         (effect==7&&(exchanged_363_square(enemy,p,amplified_source,1)||
          gh_enemy_r103_grab_square_post(enemy,amplified_source))));
    if((!half(p+0x54a)||word(p+0x17ac)<=24u)&&amplified&&r103_arena_em0a(enemy,p)&&!registered_amplified)
        return stop(frontier,0x208f34);
    const int balcony_square=effect==7&&(gh_enemy_balcony_strike_post(enemy,amplified_source)||gh_enemy_r103_grab_square_post(enemy,amplified_source));
    const int r105_square=effect==7&&((word(p+0x2f4)==1u&&enemy->entry.b.work->room==0x105&&
        registered_heat_square_post(enemy,amplified_source)&&em00_heat_contact(enemy,p,7))||
        (word(p+0x2f4)==2u&&enemy->entry.b.work->room==0x105&&em00_heat_contact(enemy,p,7))||
        r105_combo_square(enemy,p,body,amplified_source,R105_DAMAGE)||
        r105_expired_counter_take(enemy,p,body,amplified_source,1));
    const gh_title_player_view *em0b_source=NULL;
    const int em0b=effect==7&&word(p+0x564)==0x20b&&
        !gh_hitarea_object_last_hit_actor(body,&em0b_source)&&em0b_melee_take(enemy,em0b_source,1);
    const int partner=effect==7&&!gh_hitarea_object_last_hit_actor(body,&em0b_source)&&
        (word(p+0x564)==0x205?escort_square_take(enemy,em0b_source,1):
         word(p+0x564)==0x252?em52_wait_square(enemy,em0b_source,1):
         (r400_wait_square_take(enemy,em0b_source,1)||
         ((word(p+0x564)==0x208||word(p+0x564)==0x21c)&&partner_square_take(enemy,em0b_source,1))));
    if (!isfinite(timer) || (!partner && !em0b && !catapult && !grenade && !shockwave && !r202_punch && !r104_punch && !r105_square && !balcony_square && !body_collateral &&
         !registered_em02_combo_post(enemy,p,effect) && word(p + 0x564) != 0x20a && !r100_stamp19(enemy, p) &&
         !r100_stamp20(enemy, p) && !stamp8_square && !triangle && !heat_contact && !back_circle && !standing && !room_unarmed_punch(enemy, p, effect) &&
         !em03_punch(enemy, p, effect) && !original_em27_punch(enemy, p, effect) &&
         !r102_at0b_em02_punch(enemy,p,effect)) ||
        (amplified && !(r202_punch&&word(p+0x564)==0x256&&word(p+0x17b4)==6) &&
         !partner && !attached19 && !ceramic && !grenade && !shockwave && !heat_contact && !back_circle && !boss_square && !r104_punch &&
         !r101_key_carrier_punch(enemy,p,effect) &&
         !(enemy->entry.b.work->room==0x101&&original_em27_punch(enemy,p,effect)) && !r101_side_arena_punch(enemy,p,effect) &&
         !registered_amplified && !r105_square && !(triangle && (word(p+0x564)==0x20f||registered_default_triangle_post(enemy,p,effect)||
        r200_em02_triangle_recoil(enemy,p)||r100_amplified_triangle_receiver(enemy,p) ||
        r104_amplified_triangle_fall(enemy,p) || r103_first_wave_em00(enemy) || r103_arena_em0a(enemy,p) || r103_boss_player_strike_target(enemy,p))) &&
         !registered_default_amplified_post(enemy,p,effect) && !r102_close_em00_punch(enemy, p, effect) && !r102_stamp2_punch(enemy, p, effect)))
        return stop(frontier, 0x208f34);
    const int variable=body_collateral||ceramic||triangle||standing||effect==0x52||
        grenade||heat_contact||shockwave||back_circle||om307;
    unsigned increment=gh_enemy_stun_base_00208e08(word(p+0x564),variable);
    if (variable) {
        uint32_t random;
        if (gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &random))
            return stop(frontier, 0x31cfe0);
        increment <<= random & 1u;
    }
    /* 208F58 triples the selected stun increment for the same hit marker. */
    if (amplified) increment *= 3;
    if (timer <= 0) {
        const int32_t sum = (int32_t)(word(p + 0x5b4) + increment);
        put(p + 0x5b4, sum < 0 ? 0u : sum > 100000 ? 100000u : (uint32_t)sum);
        put(p + 0x5b8, 0x42b40000);
    }
    return GH_ACTOR_MOTION_OK;
}


static int activation_wave_impact(const gh_enemy202_hit_call *call,const gh_enemy_entry *entry,
    const gh_hitarea_object *body,gh_enemy_actor *enemy,const gh_title_player_view *player)
{
    const gh_title_player_view *actor=&entry->object.view,*source=NULL;
    gh_title_player_view *owner=NULL;const uint8_t *p=actor->bytes;
    if(call->effect!=0x2a||!p||actor->size<0x1944||!body->bytes||body->size<0x64||
       word(p+0x2f4)!=0x0101||!half(p+0x54a)||word(p+0x17b4)!=5||
       gh_hitarea_object_actor(body,&owner)||owner!=actor||
       gh_hitarea_object_last_hit_actor(body,&source)||
       !activation_wave_source(entry,body,source,player))return 0;
    if(enemy)return r100_stamp31_heat_receiver(entry);
    return actor->original_vtable214==0x4479c8&&word(p+0x214)==0x4479c8&&
        half(p+0x2fe)==0x220&&word(p+0x564)==0x220&&half(p+0x640)==0xff&&
        !p[0x1650]&&!word(p+0x16c4);
}

static gh_actor_motion_status take_impact_00271810(gh_enemy202_hit_call *call,
    const gh_enemy_entry *entry,const gh_hitarea_object *body,gh_enemy_actor *enemy,
    const gh_title_player_view *player,uint32_t *frontier)
{
    if(!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0;
    if(!call||!entry||!body||!player||!player->bytes||player->size<0x600||
       !entry->b.init||!entry->object.view.bytes)return GH_ACTOR_MOTION_ARGUMENT;
    if(call->phase==10)return GH_ACTOR_MOTION_OK;
    if(call->phase!=9)return stop(frontier,0x271810);
    const gh_title_player_view *actor=&entry->object.view;
    const uint8_t *p=actor->bytes;
    gh_game_init_state *init=entry->b.init;
    gh_core_save_view save=entry->b.save;
    if (actor->size < 0x1944 || !actor->alias_f0 || !body->bytes || body->size < 0x50)
        return stop(frontier, 0x271810);
    const uint32_t dependency = word(p + 0x564);
    const int manager_active = (int32_t)word(init->enemies + 0x514) > 0;
    const int heat_wave=activation_wave_impact(call,entry,body,enemy,player);
    const int transform_punch=!enemy&&call->effect==7&&registered_transform_punch(entry,body,player);
    const gh_title_player_view *exhausted_source=NULL;
    gh_title_player_view *exhausted_owner=NULL;
    const gh_actor_model *exhausted_model=enemy?&enemy->entry.initialize.model.model:NULL;
    const gh_object_view *exhausted_resource=enemy?&enemy->entry.resource:NULL;
    /* 271CF8 unamplified ->271DA8 reads actual Heat and12C748.
     * Active Heat uses CORE0:40 then the existing attachedCORE121 cursor;
     * exhaustion instead reads costume and uses ordinaryCORE58:10.
     * 20A5E4 retains the published Give2A power, independent of the
     * final HP delta computed inside 28FB88. */
    const int registered_heat=enemy&&call->effect==0x2a&&body->size>=0x64&&
        !manager_active&&!word(player->bytes+0x5fc)&&
        (!(half(p+0x3ac)&0x100u)||wave4_attack_expiry(exhausted_model))&&
        (word(p+0x2f4)==0x0101u||(word(p+0x2f4)==0x301u&&north_fall_exhaustion(enemy,p,player))||
         gh_enemy_md0_exhaustion_reaction(enemy,player)||
         (word(p+0x2f4)==0x301u&&!half(p+0x54a)&&
          (registered_md2_exhaustion(enemy,p,player)||street_md2_activation(enemy,player)))||
         (call->reacted&&word(p+0x2f4)==0x10d01u&&registered_twin_heat_rise(enemy,body,player)))&&
        word(p+0x17b4)==word(body->bytes+0x4c)&&
        half(body->bytes+0x46)==0x2a&&
        !word(body->bytes+0x40)&&half(body->bytes+0x44)==10&&word(body->bytes+0x60)==3&&
        !gh_hitarea_object_actor(body,&exhausted_owner)&&exhausted_owner==actor&&
        !gh_hitarea_object_last_hit_actor(body,&exhausted_source)&&exhausted_source==player&&
        r103_give2a_contact(enemy,player,0x2a,(int32_t)word(body->bytes+0x4c))&&
        gh_enemy_entry_model_is_registered(exhausted_model)&&
        enemy->motion.motion.b.model==exhausted_model&&exhausted_resource->file_extent_known&&
        exhausted_resource->file_extent<=exhausted_resource->size&&
        enemy->motion.motion.b.resource==exhausted_resource->bytes&&
        enemy->motion.motion.b.resource_bytes==exhausted_resource->file_extent;
    const int street_kick=!enemy&&dependency==0x221&&call->effect==0x12&&
        registered_transform_triangle(entry,body,player);
    const int active_heat=(registered_heat||transform_punch||street_kick)&&init->heat[0x10];
    const int inactive_transform=!enemy&&call->effect==0x2a&&!manager_active&&
        word(p+0x2f4)==0x0101&&half(p+0x54a)&&registered_transform_inactive_2a(entry,body,player)&&
        word(p+0x17b4)==word(body->bytes+0x4c);
    const int own_wave=!enemy&&call->effect==0x27&&gh_enemy_transform_shockwave_take(entry,body,player);
    const int ground19 =
        !enemy && call->effect == 0x19 && registered_transform_ground19_contact(entry, body, player);
    const int devil = !enemy && (dependency == 0x220 || street_kick || ground19) &&
                      half(p + 0x2fe) == 0x220 && half(p + 0x640) == 0xff &&
                      (own_wave || inactive_transform || street_kick || ground19 ||
                       registered_transform_triangle(entry, body, player) ||
                       (call->effect == 0x2e && registered_transform_scenery(entry, body, player)) ||
                       ((call->effect == 0x12 || call->effect == 0x2e || heat_wave) && entry->b.work &&
                        entry->b.work->room == 0x100));
    const int thrown_box=call->effect==0x36&&thrown_prop_take(enemy,body);
    if(manager_active&&!heat_wave&&!own_wave){
        if(!enemy&&!devil)return stop(frontier,0x271810);
        const gh_title_player_view *source = NULL;
        if ((call->effect != 0x2e && !thrown_box) ||
            gh_hitarea_object_last_hit_actor(body,&source) || !source || !source->bytes || source->size < 0x300)
            return stop(frontier, 0x271810);
        const uint32_t power = word(body->bytes + 0x4c);
        const uint32_t vtable = scenery_hit_vtable(half(source->bytes + 0x2fe));
        const int scenery = vtable && source->original_vtable214 == vtable &&
            word(source->bytes + 0x214) == vtable && !power && word(body->bytes + 0x40) == UINT32_MAX;
        /* 271CA8 branches on the enemy manager, including when a scene prop
         * supplied the already validated Take. */

        const int arena_counter = enemy&&word(body->bytes + 0x40) == UINT32_MAX &&
            r103_counter_collateral(enemy,source,power);
        const int devil_contact = enemy&&word(body->bytes + 0x40) == UINT32_MAX &&
            devil_projectile_contact(enemy,source,power);
        const int source_recoil=devil&&r100_devils_stamp10_recoil(entry,body,source);
        if ((!enemy&&!source_recoil)||(!scenery&&!thrown_box&&!source_recoil&&
            !(enemy&&r100_counter_collateral(enemy,p,source,power))&&!arena_counter&&!devil_contact))
            return stop(frontier, 0x271810);
        /* The positive manager arm always creates CORE0:C. Only active
         * Heat or original 12C748 (player+5FC != 0) adds attached CORE121. */
        if (init->heat[0x10] || word(player->bytes+0x5fc))
            return stop(frontier, 0x271df4);
    }
    const int amplified = (half(p + 0x3ac) & 0x100u) != 0;
    const int amplified_triangle = enemy&&call->effect==0x12&&r100_amplified_triangle_receiver(enemy,p);
    const int armored_devil=devil&&amplified&&!manager_active&&
        (call->effect==0x2e||transform_critical_kick(entry,call,body,player));
    const int native_wake2a=enemy&&call->effect==0x2a&&call->reacted&&(gh_r702_wake2a_post(enemy,player)||em56_wake2a_post(enemy,player));
    if(amplified&&!armored_devil&&!transform_punch&&!native_wake2a&&(!enemy||manager_active||
        (!amplified_triangle && !(registered_heat&&wave4_attack_expiry(&entry->initialize.model.model))&&
         !(half(body->bytes+0x46)==7&&!call->effect&&r105_combo_square(enemy,p,body,player,R105_DAMAGE)) &&
         !registered_em00_amplified_post(enemy,p,half(body->bytes+0x46)) && !r102_close_em00_punch(enemy, p, half(body->bytes + 0x46)))))
        return stop(frontier, 0x271cf8);
    const int skip_critical=amplified&&((word((const uint8_t *)entry->b.work+0x590)&0x800u)||
                                      (word(p+0x16d4)&0x8000u));
    if(skip_critical&&!armored_devil&&!transform_punch)
        return stop(frontier, 0x271d7c);
    if ((!native_wake2a&&!heat_wave&&!registered_heat&&!transform_punch&&!devil&&(!enemy||(!thrown_box&&(call->effect==0x2e?!scenery_reaction_enemy(enemy,p):
            dependency != 0x20a && !r100_stamp19(enemy, p) && !r100_stamp20(enemy, p) &&
            !triangle_take_supported(enemy, p, call->effect) &&
            !room_unarmed_punch(enemy,p,half(body->bytes+0x46))))))||
        ((init->heat[0x10]||word(player->bytes+0x5fc))&&!heat_wave&&!active_heat) ||
        (!manager_active&&!active_heat && (!save.bytes || save.size < 0xaf)))
        return stop(frontier, 0x271810);
    const unsigned costume = manager_active||active_heat ? 0 : gh_core_save_costume(save);
    /* 446380 dispatches odd costumes 1..7 to 271E48 (CORE40).
     * Amplified attacks branch earlier at 271D00. */
    const int costume_flash=!amplified&&costume<8&&(costume&1u);
    const uintptr_t base = (uintptr_t)p, origin = (uintptr_t)actor->alias_f0;
    if (origin < base || origin - base > actor->size - 16)
        return stop(frontier, 0x271518);

    const float x = number(actor->alias_f0), z = number(actor->alias_f0 + 8);
    const float hit_x = number(body->bytes + 0x20), hit_y = number(body->bytes + 0x24);
    const float hit_z = number(body->bytes + 0x28);
    if (!isfinite(x) || !isfinite(z) || !isfinite(hit_x) || !isfinite(hit_y) || !isfinite(hit_z))
        return stop(frontier, 0x271518);
    fenv_t saved;
    if (feholdexcept(&saved)) return stop(frontier, 0x271518);
    if (fesetround(FE_TOWARDZERO)) {
        (void)fesetenv(&saved);
        return stop(frontier, 0x271518);
    }
    volatile float dx = hit_x - x, dz = hit_z - z;
    float angle, angles[3] = {0}, rotation[16];
    if (gh_game_angle_001f8180(dx, dz, &angle, GH_CAMERA_NATIVE_BINARY32_REFERENCE, frontier)) {
        (void)fesetenv(&saved);
        return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    angles[1] = angle;
    if (gh_actor_matrix_rotation_00147728(angles, 0, rotation, GH_STATIC_BINARY32_REFERENCE, frontier)) {
        (void)fesetenv(&saved);
        return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    uint32_t noise[3];
    for (unsigned i = 0; i < 3; ++i) {
        if (gh_game_mt_next_0030f348(&init->random, &noise[i])) {
            (void)fesetenv(&saved);
            return stop(frontier, 0x31d020);
        }
        noise[i] = gh_frame_jitter_bits_0031d020_word(noise[i]);
    }
    volatile float local_x = number((const uint8_t *)noise) * 0.2f;
    volatile float local_y = number((const uint8_t *)(noise + 1)) * 0.2f;
    volatile float jitter_z = number((const uint8_t *)(noise + 2)) * 0.1f;
    volatile float local_z = 0.4f + jitter_z;
    float world[3];
    for (unsigned i = 0; i < 3; ++i) {
        volatile float a = rotation[i] * local_x;
        volatile float b = rotation[4+i] * local_y;
        volatile float c = rotation[8+i] * local_z;
        volatile float ab = a + b;
        world[i] = ab + c;
    }
    volatile float out_x = x + world[0], out_z = z + world[2];
    if (fesetenv(&saved) || !isfinite(out_x) || !isfinite(out_z))
        return stop(frontier, 0x30a2b0);
    call->impact = (gh_enemy202_impact_request){
        .position = {out_x, hit_y, out_z, 1.0f},
        .bank = (manager_active||costume_flash||heat_wave||(active_heat&&!(transform_punch&&amplified))) ? 0 : 0x58,
        .index = manager_active ? 0xc : (costume_flash||heat_wave||(active_heat&&!(transform_punch&&amplified))) ? 0x40 : amplified ? 0x12 : 0x10,
        .scale = 1.0f, .mode = -1,
    };
    /* 271CA4 retains the manager in a0 through the call to 292F08. */
    if (amplified && !manager_active && init->enemies[0x538]) call->impact.index = 0;
    if(armored_devil||(transform_punch&&amplified)){
        /* 271D7C follows CORE01 and the critical effect, or is entered
         * directly when Work590/actor16D4 suppress that pair. */
        if(skip_critical){
            call->impact.bank=0;
            call->impact.index=0x40;
        }else call->impact.heat_after_critical=1;
    }
    call->phase = 10;
    return GH_ACTOR_MOTION_OK;
}

#ifdef GH_NATIVE_STARTUP_QA
/* Called only after the impact path has checked the target, player and hit record. */
static void trace_impact_stop(const char *tag,uint32_t frontier,const gh_enemy202_hit_call *call,
        const gh_enemy_actor *enemy,const gh_title_player_view *player)
{
    const gh_boot_work *work=enemy->entry.b.work;
    if(!work)return;
    const uint8_t *p=enemy->entry.object.view.bytes;
    const gh_hitarea_object *body=&enemy->hitareas.units[0];
    const gh_game_init_state *init=enemy->entry.b.init;
    const gh_title_player_view *source=NULL;
    const gh_hitarea_status status=gh_hitarea_object_last_hit_actor(body,&source);
    const int known=!status&&source&&source->bytes&&source->size>=0x300;
    fprintf(stderr,"%s {\"pc\":\"%08X\",\"room\":%u,\"work_clock\":%u,\"phase\":%u,\"effect\":%u,"
        "\"take_effect\":%u,\"take_power\":%d,\"take_bank\":%u,\"hp\":%u,"
        "\"dependency\":%u,\"stamp\":%u,\"appearance\":%u,\"home_mode\":%u,"
        "\"state\":%u,\"heat\":%u,\"boost_timer\":%u,\"manager_active\":%d,"
        "\"amplified\":%d,\"flags16d0\":%u,\"flags16d4\":%u,"
        "\"source_status\":%d,\"source_player\":%d,\"source_kind\":%u,"
        "\"source_vtable214\":%u,\"source_raw214\":%u,\"source_state\":%u}\n",
        tag,(unsigned)frontier,(unsigned)work->room,word((const uint8_t *)work+0x210),call->phase,call->effect,
        half(body->bytes+0x46),(int32_t)word(body->bytes+0x4c),word(body->bytes+0x40),half(p+0x54a),
        word(p+0x564),half(p+0x640),p[0x1650],word(p+0x16c4),word(p+0x2f4),init->heat[0x10],
        word(player->bytes+0x5fc),(int32_t)word(init->enemies+0x514)>0,(half(p+0x3ac)&0x100u)!=0,
        word(p+0x16d0),word(p+0x16d4),status,source==player,known?half(source->bytes+0x2fe):0,
        known?source->original_vtable214:0,known?word(source->bytes+0x214):0,known?word(source->bytes+0x2f4):0);
}
#endif

gh_actor_motion_status gh_enemy202_impact_00271810(
    gh_enemy202_hit_call *call, gh_enemy_actor *enemy, const gh_title_player_view *player,
    uint32_t *frontier) {
    if (!frontier) return GH_ACTOR_MOTION_ARGUMENT;
    *frontier = 0;
    if (!call || !enemy || !player || !player->bytes || player->size < 0x600 ||
        !enemy->entry.b.init || !enemy->entry.object.view.bytes)
        return GH_ACTOR_MOTION_ARGUMENT;
    if (call->phase == 10) return GH_ACTOR_MOTION_OK;
    if (call->phase != 9) return stop(frontier, 0x271810);
    gh_title_player_view *actor = &enemy->entry.object.view;
    const gh_hitarea_object *body = &enemy->hitareas.units[0];
    const uint8_t *p = actor->bytes;
    gh_game_init_state *init = enemy->entry.b.init;
    gh_core_save_view save = enemy->entry.b.save;
    if (actor->size < 0x1944 || !actor->alias_f0 || !body->bytes || body->size < 0x50)
        return stop(frontier, 0x271810);
    if(call->effect==0x32){
        const gh_title_player_view *source=NULL;
        if(!enemy->entry.b.work||body->size<0x64||body->fallback||body->group!=2||
           body->state!=init||half(body->bytes+0x46)!=0x32||word(body->bytes+0x4c)||
           word(body->bytes+0x40)!=UINT32_MAX||half(body->bytes+0x44)||
           word(body->bytes+0x60)!=3||gh_hitarea_object_last_hit_actor(body,&source)||
           source==player||!gh_enemy_r102_om338_take(enemy,source)||
           word(p+0x2f4)!=0x00000101u)
            return stop(frontier,0x271810);
        /* The positive-manager CORE0:C arm has a different sound tail.
         * Keep that unverified caller continuation at its original branch. */
        if((int32_t)word(init->enemies+0x514)>0)return stop(frontier,0x271ca8);
    }
    /* 271CF8 reads the interrupted SEQ after activation has landed. */
    const int activation_critical=call->effect==0x2a&&call->reacted&&(half(p+0x3ac)&0x100u)&&
        (int32_t)word(init->enemies+0x514)<=0&&
        (gh_enemy_em27_activation_take(enemy,p,player)||registered_twin_activation_combo(enemy,body,player)||
         (gh_enemy_r103_twin_activation_critical(&enemy->entry.initialize.model.model)&&
          registered_player_take_mode(enemy,body,player,0x204,1)&&half(body->bytes+0x44)==10&&
          half(body->bytes+0x46)==0x2a&&word(body->bytes+0x4c)==5&&
          r103_heat_activation_contact(enemy,player,0x2a,5))||street_md2_activation(enemy,player));
    if((call->effect==0x32||activation_critical)&&(half(p+0x3ac)&0x100u)){
        gh_actor_motion_status status=gh_enemy202_impact_position_00271518(
            enemy,call->impact.position,frontier);
        if(status)return status;
        const int critical=!(word((const uint8_t *)enemy->entry.b.work+0x590)&0x800u)&&
            !(word(p+0x16d4)&0x8000u);
        /* 271CA4 retains the manager as a0 through 271D28 ->292F08.
         * Its byte538 suppresses only CORE58:12, not CORE01 or CORE0:40. */
        call->impact.bank=critical?0x58:0;
        call->impact.index=critical?(init->enemies[0x538]?0:0x12):0x40;
        call->impact.scale=1;
        call->impact.mode=-1;
        call->impact.heat_after_critical=(uint8_t)critical;
        call->phase=10;
        return GH_ACTOR_MOTION_OK;
    }
    if(call->effect==0x2a)
        return take_impact_00271810(call,&enemy->entry,body,enemy,player,frontier);
    /* The old narrow guard covered only Give12. Forward45 now has
     * the same certified paid6/zeroHP Square source consumed below. */
    const int forward45_square_impact =
        call->reacted && !call->effect && gh_enemy_r103_md2_forward45_square_critical(enemy, player);
    if((!half(p+0x54a)||word(p+0x17ac)<=24u)&&(half(p+0x3ac)&0x100u)&&r103_arena_em0a(enemy,p)&&
       !forward45_square_impact&&
       (call->effect!=0x12||!registered_md2_amplified_post(enemy,body,player,0)))
        return stop(frontier,0x271810);
    const gh_title_player_view *triangle_source=NULL;
    const int registered_triangle=call->effect==0x12&&(int32_t)word(init->enemies+0x514)<=0&&
        (registered_default_triangle_post(enemy,p,half(body->bytes+0x46))||
         (gh_enemy_r103_leap_critical_post(&enemy->entry.initialize.model.model)&&balcony_leap_critical_take(enemy,player))||
         (word(p+0x564)==0x20f&&(half(p+0x3ac)&0x100u)&&gh_enemy_r101_em0f_kick_post(enemy,player)))&&
        !gh_hitarea_object_last_hit_actor(body,&triangle_source)&&triangle_source==player;
    const gh_title_player_view *square_source=NULL;
    const int registered_square=!call->effect&&(int32_t)word(init->enemies+0x514)<=0&&
        (registered_default_amplified_post(enemy,p,half(body->bytes+0x46))||
         exchanged_363_square(enemy,p,player,1)||gh_enemy_r103_grab_square_post(enemy,player))&&
        !gh_hitarea_object_last_hit_actor(body,&square_source)&&square_source==player;
    /*20E448 has already published0101/phase0. Its interrupted C1
     *and paid Take remain authoritative; the pre-hit action whitelist
     *must not be rerun against that newly selected reaction. */
    const int native276_critical =
        call->reacted && call->effect == 0x19 && (half(p + 0x3ac) & 0x100u) && word(p + 0x564) == 0x276 &&
        registered_player_take(enemy, body, player, 0x276) && word(body->bytes + 0x44) == 0x19000au &&
        word(body->bytes + 0x4c) == 10 && word(p + 0x17b4) == 20 &&
        gh_late_square_post(&enemy->motion.motion);
    const int em56_critical = call->reacted && half(body->bytes + 0x46) == 7 && word(p + 0x564) == 0x256 &&
                              registered_player_take(enemy, body, player, 0x256) &&
                              word(body->bytes + 0x44) == 0x70064u && word(body->bytes + 0x4c) == 3 &&
                              word(p + 0x17b4) == 6 && (half(p + 0x3ac) & 0x100u) &&
                              gh_late_square_post(&enemy->motion.motion);
    if (native276_critical || em56_critical || registered_triangle || registered_square ||
        (registered_md2_amplified_post(enemy, body, player, 0) &&
         (call->effect == 0x12 || (!call->effect && half(body->bytes + 0x46) == 7)))) {
      gh_actor_motion_status status =
          gh_enemy202_impact_position_00271518(enemy, call->impact.position, frontier);
      if (status)
        return status;
      /* 271CA8 precedes the SEQ100 and critical checks. The registered
         * MD2 ledger proves Heat and PL00+5FC are both clear, so 271CC8
         * emits CORE0:C once and 271CE8 returns without either extra cue. */
      if ((int32_t)word(init->enemies + 0x514) > 0) {
        call->impact.bank = 0;
        call->impact.index = 0xc;
        call->impact.scale = 1;
        call->impact.mode = -1;
        call->impact.heat_after_critical = 0;
        call->phase = 10;
        return GH_ACTOR_MOTION_OK;
      }
      const int critical =
          !(word((const uint8_t *)enemy->entry.b.work + 0x590) & 0x800u) && !(word(p + 0x16d4) & 0x8000u);
      call->impact.bank = critical ? 0x58 : 0;
      call->impact.index = critical ? (init->enemies[0x538] ? 0 : 0x12) : 0x40;
      call->impact.scale = 1;
      call->impact.mode = -1;
      call->impact.heat_after_critical = (uint8_t)critical;
      call->phase = 10;
      return GH_ACTOR_MOTION_OK;
    }
    const uint32_t dependency = word(p + 0x564);
    const int manager_active = (int32_t)word(init->enemies + 0x514) > 0;
    const uint32_t boost_timer=word(player->bytes+0x5fc);
    const int boosted_scenery=call->effect==0x2e&&dependency==0x227&&half(p+0x640)==4&&
        half(p+0x2f4)==0x1101;
    const uint16_t take_effect=half(body->bytes+0x46);
    const int boosted_at0b=take_effect==7&&word(p+0x16c4)==2&&half(p+0x2f4)==1&&
        !p[0x2f6]&&!p[0x2f7]&&((dependency==0x200&&half(p+0x640)==7)||
        r102_at0b_em02_punch(enemy,p,take_effect));
    const int boosted_impact=!manager_active&&!init->heat[0x10]&&boost_timer&&boost_timer<=600&&
        !p[0x1650]&&enemy->entry.b.work&&enemy->entry.b.work->room==0x102&&
        (boosted_scenery||boosted_at0b||
         (call->effect==0x12&&take_effect==0x12&&word(p+0x2f4)==0x101&&
          boosted_md1_kick(enemy,p,player)&&registered_triangle_take(enemy,p)));
    const gh_title_player_view *heat_source=NULL;
    const int32_t take_power=(int32_t)word(body->bytes+0x4c);
    const uint16_t reaction=half(p+0x2f4);
    const int triangle=take_effect==0x12&&call->effect==0x12&&take_power==12&&reaction==0x0101;
    const int em15_square=take_effect==7&&!call->effect&&take_power==3&&
        dependency==0x215&&reaction==0x0001;
    const gh_title_player_view *take_source=NULL;
    const int r104_braced_kick=r104_em03_damage_receiver(enemy,p)&&reaction==0x4b00&&
        p[0x2f6]==1&&!p[0x2f7]&&(word(p+0x16d0)&0x800000u);
    const int back_circle=call->effect==0x0f&&
        (reaction==0x0301||reaction==0x0401||r104_braced_kick)&&take_power==25&&
        back_circle_contact(enemy,player,take_effect)&&
        !gh_hitarea_object_last_hit_actor(body,&take_source)&&take_source==player;
    const int active_boss_strike=(triangle||em15_square||back_circle)&&r103_boss_player_strike_target(enemy,p)&&
        !p[0x2f6]&&!p[0x2f7]&&init->heat[0x10]&&player->size>=0x15f8&&
        (word(player->bytes+0x15f4)&0x10u);
    const int exhausted_impact=call->effect==0x2a&&(reaction==0x0101||
        (word(p+0x2f4)==0x301u&&half(p+0x54a)&&north_fall_exhaustion(enemy,p,player))||
        ((word(p+0x2f4)==0x301u||word(p+0x2f4)==0x1301u)&&!half(p+0x54a)&&
         (registered_md2_exhaustion(enemy,p,player)||gh_enemy_md0_exhaustion_reaction(enemy,player))))&&
        r103_heat_exhaustion_contact(enemy,player,take_effect,take_power)&&
        !gh_hitarea_object_last_hit_actor(body,&heat_source)&&heat_source==player;
    const int active_side_square=!call->effect&&take_power==3&&
        (reaction==0x0001||(reaction==0x0002&&!half(p+0x54a)))&&
        (r101_side_arena_punch(enemy,p,take_effect)||
         (take_effect==7&&r101_wave4_em27(enemy,p)))&&!p[0x2f6]&&!p[0x2f7]&&
        init->heat[0x10]&&player->size>=0x15f8&&(word(player->bytes+0x15f4)&0x10u);
    /* 271CF8 tests the interrupted SEQ, then 271D7C/271DF4 follow
     * even if PL00 has already taken a lethal hit on this same tick. */
    const int heat_fall=call->effect==0x12&&call->reacted&&reaction==0x0701&&init->heat[0x10]&&
        (registered_em00_heat_triangle(enemy,p)||registered_md4_heat_kick(enemy,p)||
         gh_enemy_em14_triangle_contact(enemy,player)||gh_enemy_em27_triangle_take(enemy,p));
    const int heat_retake=call->effect==0x12&&call->reacted&&word(p+0x2f4)==0x0101u&&
        init->heat[0x10]&&(registered_em00_heat_triangle(enemy,p)||registered_md4_heat_kick(enemy,p)||
         gh_enemy_em27_triangle_take(enemy,p));
    const int md2_heat=(call->effect==0x12||(!call->effect&&take_effect==7))&&call->reacted&&
        init->heat[0x10]&&gh_enemy_md2_heat_reaction(enemy,player);
    /* 20BB9C has already selected 02/00. 271DA8 still dispatches
     * the same unmanaged Heat impact on this lethal short recoil. */
    const int heat_finish=!call->effect&&call->reacted&&take_effect==7&&reaction==2&&
        init->heat[0x10]&&em00_heat_contact(enemy,p,7);
    const int hot_combo=!call->effect&&take_effect==7&&init->heat[0x10]&&
        r105_combo_square(enemy,p,body,player,R105_DAMAGE);
    const int heat_impact=(heat_retake||heat_fall||heat_finish||md2_heat||hot_combo||active_boss_strike||active_side_square||(call->effect==0x2a&&
        r103_heat_activation_contact(enemy,player,take_effect,take_power)))&&
        !gh_hitarea_object_last_hit_actor(body,&heat_source)&&heat_source==player;
    const gh_title_player_view *scenery_source=NULL;
    const int west_scenery_impact=(init->heat[0x10]||boost_timer)&&!manager_active&&
        enemy->entry.b.work&&enemy->entry.b.work->room==0x100&&
        ((dependency==0x203&&half(p+0x640)==11)||
         (dependency==0x200&&enemy->entry.request.dependency_kind==0x200&&
          half(p+0x640)==10&&boost_timer&&!init->heat[0x10]&&
          !(half(p+0x3ac)&0x100u)))&&
        p[0x1650]==5&&word(p+0x16c4)==6&&reaction==0x1101&&
        !p[0x2f6]&&!p[0x2f7]&&call->effect==0x2e&&take_effect==0x2e&&!take_power&&
        word(body->bytes+0x40)==UINT32_MAX&&
        !gh_hitarea_object_last_hit_actor(body,&scenery_source)&&scenery_source&&
        scenery_source->bytes&&scenery_source->size>=0x300&&
        (!boost_timer||half(scenery_source->bytes+0x2fe)==0x303)&&
        scenery_source->original_vtable214==scenery_hit_vtable(half(scenery_source->bytes+0x2fe))&&
        scenery_source->original_vtable214&&
        word(scenery_source->bytes+0x214)==scenery_source->original_vtable214;
    /* Actual9312 is scenery Give2E/0 during active Heat, distinct from2A. */
    const gh_title_player_view *stamp10_heat_source=NULL;
    const int stamp10_heat_scenery=init->heat[0x10]==1&&!boost_timer&&!manager_active&&
        enemy->entry.b.work&&enemy->entry.b.work->room==0x100&&dependency==0x200&&
        enemy->entry.request.dependency_kind==0x200&&half(p+0x640)==10&&p[0x1650]==5&&
        word(p+0x16c4)==6&&word(p+0x2f4)==0x1101&&half(p+0x54a)==74&&!word(p+0x17b4)&&
        actor->original_vtable214==0x4479c8&&word(p+0x214)==0x4479c8&&half(p+0x2fe)==0x202&&
        !(half(p+0x3ac)&0x100u)&&call->effect==0x2e&&take_effect==0x2e&&!take_power&&
        body->size>=0x64&&word(body->bytes+0x40)==UINT32_MAX&&!half(body->bytes+0x44)&&
        word(body->bytes+0x60)==3&&
        !gh_hitarea_object_last_hit_actor(body,&stamp10_heat_source)&&stamp10_heat_source&&
        stamp10_heat_source->bytes&&stamp10_heat_source->size>=0x300&&
        half(stamp10_heat_source->bytes+0x2fe)==0x303&&
        stamp10_heat_source->original_vtable214==0x423230&&
        word(stamp10_heat_source->bytes+0x214)==0x423230;
    const gh_title_player_view *west_triangle_source=NULL;
    const int west_triangle_reaction=triangle||(take_effect==0x12&&call->effect==0x12&&
        take_power==12&&reaction==0x0701&&!half(p+0x54a));
    const int west_triangle_phase=!p[0x2f6]||(reaction==0x0701&&!half(p+0x54a)&&p[0x2f6]==1);
    const int west_boosted_triangle=boost_timer&&!init->heat[0x10]&&!manager_active&&west_triangle_reaction&&
        enemy->entry.b.work&&enemy->entry.b.work->room==0x100&&dependency==0x202&&
        enemy->entry.request.dependency_kind==0x202&&half(p+0x640)==32&&!p[0x1650]&&
        !word(p+0x16c4)&&west_triangle_phase&&!p[0x2f7]&&!(half(p+0x3ac)&0x100u)&&
        actor->original_vtable214==0x4479c8&&word(p+0x214)==0x4479c8&&half(p+0x2fe)==0x202&&
        !word(body->bytes+0x40)&&
        !gh_hitarea_object_last_hit_actor(body,&west_triangle_source)&&west_triangle_source==player;
    const int heat_scenery=call->effect==0x2e&&call->reacted&&init->heat[0x10]==1&&
        !manager_active&&!boost_timer&&registered_heat_scenery_post(enemy,player);
    if(heat_impact||heat_scenery||west_scenery_impact||stamp10_heat_scenery||west_boosted_triangle||
       (!call->effect&&registered_heat_square_post(enemy,player))){
        /* 271CA8 keeps the manager path distinct. The unmanaged original
         * 271DA8 Heat/12C748 arm uses CORE0:40 at the 271518 point and
         * CORE121. Actual R100 tick7714 has OM303 Give2E/0 and boost591;
         * 12C748 tests player+5FC != 0 without another random draw. */
        if(manager_active)return stop(frontier,0x271ca8);
        gh_actor_motion_status status=gh_enemy202_impact_position_00271518(
            enemy,call->impact.position,frontier);
        if(status)return status;
        const int critical=(half(p+0x3ac)&0x100u)&&
            !(word((const uint8_t *)enemy->entry.b.work+0x590)&0x800u)&&
            !(word(p+0x16d4)&0x8000u);
        call->impact.bank=critical?0x58:0;
        call->impact.index=critical?(init->enemies[0x538]?0:0x12):0x40;
        call->impact.scale=1;
        call->impact.mode=-1;
        call->impact.heat_after_critical=(uint8_t)critical;
        call->phase=10;
        return GH_ACTOR_MOTION_OK;
    }
    const int attached19 =
        call->effect == 0x19 && (registered_em03_attached19(enemy, player, ATTACHED19_HIT) ||
                                 gh_late_boss_19_post(enemy, player) || gh_r702_19_post(enemy, player) ||
                                 gh_enemy_r102_em00_combo19_recoil(enemy,player));
    const int standing=attached19||(call->effect==0x2a&&(gh_r702_wake2a_post(enemy,player)||em56_wake2a_post(enemy,player)))||
        (call->effect==0x18?twin_evade_strike_post(enemy,player):
        (call->effect==0x19||call->effect==0x1c||call->effect==0x22)&&r103_standing_post(enemy,player,call->effect));
    const int roulette=standing&&(call->effect==0x22||call->effect==0x1c);
    const int shockwave=call->effect==0x27&&(gh_enemy_registered_roulette_shockwave_take(enemy)||dependency==0x214||dependency==0x215||
        r104_em03_damage_receiver(enemy,p)||r200_shockwave_receiver(enemy,p)||r100_stamp10_roulette_receiver(enemy,p));
    const gh_title_player_view *grenade_source=NULL;
    const int grenade=call->effect==0x30&&take_effect==0x30&&
        !gh_hitarea_object_last_hit_actor(body,&grenade_source)&&
        grenade_contact(enemy,grenade_source,take_effect,(uint32_t)take_power);
    const int thrown_box=call->effect==0x36&&thrown_prop_take(enemy,body);
    const gh_title_player_view *recoil_source=NULL;
    const int recoil =
        call->effect == 0x2e && word(body->bytes + 0x40) == UINT32_MAX &&
        !gh_hitarea_object_last_hit_actor(body, &recoil_source) &&
        ((recoil_source != player &&
          (registered_recoil_take(enemy, 1) || r206_jump_body_take(enemy, body, recoil_source))) ||
         r103_heavy_recoil_collateral(enemy, recoil_source, word(body->bytes + 0x4c)) ||
         r200_heavy_recoil_collateral(call, enemy, recoil_source, word(body->bytes + 0x4c)) ||
         r702_em24_falling_body_take(enemy, body, recoil_source) ||
         (call->reacted&&r802_falling_body_take(enemy,body,recoil_source))||
         /*The authenticated R701 Take2E has already debited HP and
          *selected1101; retain its actual Give and source receipt for271810. */
         r701_em25_body_take(enemy, body, recoil_source) ||
         (call->reacted&&gh_enemy_r700_wave_body_retained(enemy)&&
          r700_wave_falling_body_take(enemy,body,recoil_source)) ||
         r803_em44_body_take(enemy, body, recoil_source) ||
         r702_armed6c_body_take(enemy, body, recoil_source) ||
         /* Same original Give2E receipt already accepted by20A178.
          * Preserve271810's real position, CORE58 and costume branches. */
         (call->reacted && r803_shield_collateral_post(enemy,body,recoil_source)));
    const gh_title_player_view *catapult_source=NULL;
    const int catapult=call->effect==0x52&&reaction==0x0801&&!p[0x2f6]&&p[0x2f7]==2&&
        !gh_hitarea_object_last_hit_actor(body,&catapult_source)&&
        r200_catapult_contact(enemy,body,catapult_source);
    const gh_title_player_view *om307_source=NULL;
    const int om307=call->effect==0x53&&
        (word(p+0x2f4)==0x00000a01u||word(p+0x2f4)==0x00006f00u)&&
        !gh_hitarea_object_last_hit_actor(body,&om307_source)&&(r100_om307_contact(enemy,body,om307_source)||registered_em0a_om307_contact(enemy,body,om307_source));
    if(call->effect==0x53&&!om307)return stop(frontier,0x271810);
    if (manager_active) {
        const gh_title_player_view *source = NULL;
        /* 271CAC branches before the amplified test. An ordinary arena
         * kick still uses CORE 0:C while the manager counter is positive. */
        const int twin_kick=call->reacted&&r103_boss_player_strike_target(enemy,p)&&
            half(p+0x640)==dependency-0x214u&&
            enemy->entry.initialize.model.occurrence==dependency-0x214u+3u;
        const int arena_kick=triangle&&(r103_arena_punch_target(enemy,dependency)||twin_kick)&&
            gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model)&&
            registered_player_take(enemy,body,player,0x204)&&owned_reaction_invocation(enemy)&&
            half(body->bytes+0x44)==10&&word(p+0x2f4)==0x101&&
            word(p+0x17b4)==12&&half(p+0x54a)&&word(p+0x17ac)==half(p+0x54a)+12u&&
            word(p+0x17ac)<=half(p+0x548);
        const int approved=thrown_box||grenade||shockwave||catapult||om307||roulette||arena_kick||
            (call->effect==0x19&&call->reacted&&gh_enemy_r102_em00_combo19_recoil(enemy,player));
        if ((call->effect != 0x2e && !approved) ||
            gh_hitarea_object_last_hit_actor(body,&source) || !source || !source->bytes || source->size < 0x300)
            return stop(frontier, 0x271810);
        const uint32_t power = word(body->bytes + 0x4c);
        const uint32_t vtable = scenery_hit_vtable(half(source->bytes + 0x2fe));
        const int scenery = vtable && source->original_vtable214 == vtable &&
            word(source->bytes + 0x214) == vtable && !power && word(body->bytes + 0x40) == UINT32_MAX;
        /* 271CA8 branches on the enemy manager, including when a scene prop
         * supplied the already validated Take. */

        const int arena_counter = word(body->bytes + 0x40) == UINT32_MAX &&
            r103_counter_collateral(enemy,source,power);
        if (!scenery && !approved && !r100_counter_collateral(enemy,p,source,power) && !arena_counter && !recoil &&
            !(word(body->bytes + 0x40) == UINT32_MAX && devil_projectile_contact(enemy,source,power)))
            return stop(frontier, 0x271810);
        /* The positive manager arm always creates CORE0:C. Only active
         * Heat or original 12C748 (player+5FC != 0) adds attached CORE121. */
        if (init->heat[0x10] || word(player->bytes+0x5fc))
            return stop(frontier, 0x271df4);
    }
    const int amplified = (half(p + 0x3ac) & 0x100u) != 0;
    const int amplified_triangle = call->effect == 0x12 &&
        (r200_em02_triangle_recoil(enemy,p)||r100_amplified_triangle_receiver(enemy,p) || r104_amplified_triangle_fall(enemy,p) ||
         r103_first_wave_em00(enemy) ||
         r103_arena_em0a(enemy,p) || r103_boss_player_strike_target(enemy,p));
    /* 271CF8 reads SEQ100 for the impact. A falling enemy's Give5
     * still debits its actual power once, even on a lethal contact. */
    const int falling_em25 =
        recoil && call->reacted && take_effect == 0x2e && take_power == 10 && word(p + 0x2f4) == 2 &&
        !half(p + 0x54a) && word(p + 0x17b4) == 10 && gh_r702_em25_binding(&enemy->motion.motion.b) &&
        gh_enemy_r702_body_retained(enemy) && r702_em24_falling_body_take(enemy, body, recoil_source);
    const int amplified_scenery =
        amplified && call->effect == 0x2e && !manager_active && !init->heat[0x10] && !boost_timer &&
        (falling_em25 || (reaction == 0x1101 && !p[0x2f6] && !p[0x2f7] &&
                          (registered_zero_power_scenery(enemy, body, player) ||
                           (word(p + 0x17b4) == 20 && gh_enemy_devil_projectile_take(enemy)))));
    const int boss_square=take_effect==7&&r103_boss_player_strike_target(enemy,p);
    const int r202_punch = (take_effect==0x19&&(!call->effect||call->effect==0x19)&&take_power==10&&word(p+0x564)==0x276&&
                            word(p+0x17b4)==((half(p+0x3ac)&0x100u)?20u:10u)&&gh_late_square_post(&enemy->motion.motion))||
                           (take_effect == 7 && !call->effect &&
                           ((take_power == 3 && (gh_r202_square_result(&enemy->motion.motion, p) ||
                                                 gh_late_square_post(&enemy->motion.motion))) ||
                            (take_power > 0 && (uint32_t)take_power == word(p + 0x17b4) &&
                             (((word(p+0x564)==0x26a || (word(p+0x564)==0x256&&word(p+0x17b4)==4)) && gh_late_square_post(&enemy->motion.motion)) ||
                              gh_r501_square_result(&enemy->motion.motion)))));
    const int r104_punch =
        take_effect == 7 && !call->effect && take_power == 3 &&
        gh_enemy203_is_r104_entry(&enemy->entry.request, enemy->entry.b.work->room) &&
        (((reaction == 0x0101 || reaction == 0x0001 || r104_critical_square_result(enemy, p, 2) ||
           (half(p + 0x2f4) == 2 && r104_short_square_take(enemy, p, 1))) &&
          !p[0x2f6] && !p[0x2f7]) ||
         ((reaction == 0x2100 || r104_square_brace_is_exposed(p)) &&
          r104_player_punch(enemy, p, take_effect)));
    const int stamp8_square=!call->effect&&r100_stamp8_square_post(enemy,p,body);
    const int r105_square=take_effect==7&&!call->effect&&(r105_combo_square(enemy,p,body,player,R105_DAMAGE)||
        r105_expired_counter_take(enemy,p,body,player,1));
    /* Original271CAC reaches271CF8 only when manager+514 <=0.
     * The authenticated positive-manager contacts above use CORE0:C,
     * independently of amplified/critical fields and292F08 byte538. */
    const int partner=take_effect==7&&!call->effect&&
    (dependency==0x205?escort_square_take(enemy,player,1):
     dependency==0x252?em52_wait_square(enemy,player,1):
     (r400_wait_square_take(enemy,player,1)||
     ((dependency==0x208||dependency==0x21c)&&partner_square_take(enemy,player,1))));
    /*271CF8 tests the retained SEQ100 even though Give2A deliberately
     *keeps power10. Authenticate its committed native source/ledger;
     *preserve the original CORE12/byte538 critical selection below. */
    const int native_wake2a = call->effect == 0x2a && call->reacted && (gh_r702_wake2a_post(enemy, player)||em56_wake2a_post(enemy,player));
    if (amplified && !manager_active && !partner && !native_wake2a &&
        (!(take_effect == 0x2a && gh_enemy_heat_exhaustion_post(enemy, p, player) &&
           wave4_attack_expiry(&enemy->entry.initialize.model.model)) &&
         !r105_square && !attached19 && !registered_em00_amplified_post(enemy, p, take_effect) &&
         !amplified_scenery && !amplified_triangle && !boss_square && !r104_punch && !back_circle &&
         !r101_key_carrier_punch(enemy, p, take_effect) &&
         !(enemy->entry.b.work->room == 0x101 && original_em27_punch(enemy, p, take_effect)) &&
         !r101_side_arena_punch(enemy, p, take_effect) &&
         !r102_close_em00_punch(enemy, p, half(body->bytes + 0x46)) &&
         !r102_stamp2_punch(enemy, p, half(body->bytes + 0x46)))) {
#ifdef GH_NATIVE_STARTUP_QA
        trace_impact_stop("QA_IMPACT_STOP",0x271cf8,call,enemy,player);
#endif
        return stop(frontier, 0x271cf8);
    }
    if (amplified && !manager_active && ((word((const uint8_t *)enemy->entry.b.work + 0x590) & 0x800u) ||
                      (word(p + 0x16d4) & 0x8000u)))
        return stop(frontier, 0x271d7c);
    const int carrier_scenery=call->effect==0x2e&&call->reacted&&!manager_active&&!amplified&&
        !word(p+0x17b4)&&word(p+0x17ac)==half(p+0x54a)&&
        r101_carrier_brace_scenery(enemy,p,body,player);
    const int slide_body=call->effect==0x2e&&call->reacted&&!manager_active&&!amplified&&
        enemy->entry.b.work&&enemy->entry.b.work->room==0x101&&word(p+0x2f4)==0x1101&&
        word(p+0x17b4)==10&&registered_em0a_body_take(enemy,0x2e);
    const int charge_body=call->effect==0x2f&&!manager_active&&!amplified&&
        reaction==(dependency==0x20a?0x1101:0x0301)&&!p[0x2f6]&&!p[0x2f7]&&registered_em0a_body_take(enemy,0x2f);
    const int balcony_square=take_effect==7&&!call->effect&&reaction==1&&
        gh_enemy_balcony_strike_post(enemy,player);
    const int em0b=take_effect==7&&!call->effect&&dependency==0x20b&&em0b_melee_take(enemy,player,1);
    if ((!partner && !em0b && !r105_square && !balcony_square && !charge_body && !amplified_scenery && !thrown_box && !grenade && !shockwave && !catapult && !exhausted_impact && !r202_punch && !r104_punch && !stamp8_square && (call->effect == 0x2e ? !recoil && !slide_body && !carrier_scenery && !scenery_reaction_enemy(enemy,p) :
            dependency != 0x20a && !r100_stamp19(enemy, p) && !r100_stamp20(enemy, p) &&
            !(dependency==0x20f?west_triangle_reaction&&gh_enemy_r101_em0f_kick_post(enemy,player):triangle_take_supported(enemy,p,call->effect)) && !back_circle &&
            !standing &&
            !room_unarmed_punch(enemy, p, half(body->bytes + 0x46)) &&
            !em03_punch(enemy, p, half(body->bytes + 0x46)) &&
            !original_em27_punch(enemy, p, half(body->bytes + 0x46)) &&
            !r102_at0b_em02_punch(enemy,p,take_effect))) ||
        init->heat[0x10] || (boost_timer&&!boosted_impact) ||
        (!manager_active && !boosted_impact && (!save.bytes || save.size < 0xaf))){
#ifdef GH_NATIVE_STARTUP_QA
        if(enemy->entry.b.work&&(enemy->entry.b.work->room==0x100||enemy->entry.b.work->room==0x102)){
            trace_impact_stop(enemy->entry.b.work->room==0x100?"QA_R100_IMPACT_STOP":"QA_R102_IMPACT_STOP",0x271810,call,enemy,player);
            if(dependency==0x227)fprintf(stderr,"QA_EXCHANGED_IMPACT_GUARD {\"call_effect\":%u,\"phase\":%u,\"reacted\":%u,\"owner\":%d,\"post\":%d,\"previous_hp\":%u,\"committed_power\":%u,\"actor622\":%u,\"selectors\":[%u,%u,%u,%u,%u],\"player_flags\":%u,\"source_vtable\":%u,\"take_program\":%u,\"take_flags\":%u,\"room_stage\":%u,\"room_handle\":%u}\n",
                call->effect,call->phase,call->reacted,registered_em27_contact_owner(enemy,p),registered_heat_square_post(enemy,player),word(p+0x17ac),word(p+0x17b4),p[0x622],p[0x17b9],p[0x17ba],p[0x17bb],p[0x17bc],p[0x17bd],player->size>=0x15f8?word(player->bytes+0x15f4):0,player->original_vtable214,half(body->bytes+0x44),body->size>=0x64?word(body->bytes+0x60):0,enemy->timers.room_weapon_stage,enemy->timers.room_weapon_handle);
        }
#endif
        return stop(frontier, 0x271810);
    }
    const unsigned costume = manager_active||boosted_impact ? 0 : gh_core_save_costume(save);
    /* 446380 dispatches odd costumes 1..7 to 271E48 (CORE40).
     * Amplified attacks branch earlier at 271D00. */
    const int costume_flash=!amplified&&costume<8&&(costume&1u);
    gh_actor_motion_status position_status=gh_enemy202_impact_position_00271518(enemy,call->impact.position,frontier);
    if(position_status)return position_status;
    call->impact.bank=manager_active||boosted_impact||costume_flash ? 0 : 0x58;
    call->impact.index=manager_active ? 0xc : (boosted_impact||costume_flash) ? 0x40 : amplified ? 0x12 : 0x10;
    call->impact.scale=1;
    call->impact.mode=-1;
    /* 292F08 tests the original actor byte before the unbound effect. */
    if (amplified && !manager_active && init->enemies[0x538]) call->impact.index = 0;
    call->phase = 10;
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy202_impact_position_00271518(gh_enemy_actor *enemy,
    float result[4], uint32_t *frontier)
{
    return gh_enemy_entry_impact_position_00271518(enemy?&enemy->entry:NULL,
        enemy?&enemy->hitareas.units[0]:NULL,result,frontier);
}

gh_actor_motion_status gh_enemy_entry_impact_position_00271518(const gh_enemy_entry *entry,
    const gh_hitarea_object *body,float result[4],uint32_t *frontier)
{
    if(!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0;
    if(!entry||!body||!result||!entry->b.init)return GH_ACTOR_MOTION_ARGUMENT;
    const gh_title_player_view *actor=&entry->object.view;
    gh_game_init_state *init=entry->b.init;
    const uint8_t *p=actor->bytes;
    const uintptr_t base = (uintptr_t)p, origin = (uintptr_t)actor->alias_f0;
    if (!p||actor->size<16||!body->bytes||body->size<0x2c||origin < base || origin - base > actor->size - 16)
        return stop(frontier, 0x271518);

    const float x = number(actor->alias_f0), z = number(actor->alias_f0 + 8);
    const float hit_x = number(body->bytes + 0x20), hit_y = number(body->bytes + 0x24);
    const float hit_z = number(body->bytes + 0x28);
    if (!isfinite(x) || !isfinite(z) || !isfinite(hit_x) || !isfinite(hit_y) || !isfinite(hit_z))
        return stop(frontier, 0x271518);
    fenv_t saved;
    if (feholdexcept(&saved)) return stop(frontier, 0x271518);
    if (fesetround(FE_TOWARDZERO)) {
        (void)fesetenv(&saved);
        return stop(frontier, 0x271518);
    }
    volatile float dx = hit_x - x, dz = hit_z - z;
    float angle, angles[3] = {0}, rotation[16];
    if (gh_game_angle_001f8180(dx, dz, &angle, GH_CAMERA_NATIVE_BINARY32_REFERENCE, frontier)) {
        (void)fesetenv(&saved);
        return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    angles[1] = angle;
    if (gh_actor_matrix_rotation_00147728(angles, 0, rotation, GH_STATIC_BINARY32_REFERENCE, frontier)) {
        (void)fesetenv(&saved);
        return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    uint32_t noise[3];
    for (unsigned i = 0; i < 3; ++i) {
        if (gh_game_mt_next_0030f348(&init->random, &noise[i])) {
            (void)fesetenv(&saved);
            return stop(frontier, 0x31d020);
        }
        noise[i] = gh_frame_jitter_bits_0031d020_word(noise[i]);
    }
    volatile float local_x = number((const uint8_t *)noise) * 0.2f;
    volatile float local_y = number((const uint8_t *)(noise + 1)) * 0.2f;
    volatile float jitter_z = number((const uint8_t *)(noise + 2)) * 0.1f;
    volatile float local_z = 0.4f + jitter_z;
    float world[3];
    for (unsigned i = 0; i < 3; ++i) {
        volatile float a = rotation[i] * local_x;
        volatile float b = rotation[4+i] * local_y;
        volatile float c = rotation[8+i] * local_z;
        volatile float ab = a + b;
        world[i] = ab + c;
    }
    volatile float out_x = x + world[0], out_z = z + world[2];
    if (fesetenv(&saved) || !isfinite(out_x) || !isfinite(out_z))
        return stop(frontier, 0x30a2b0);
    result[0]=out_x;
    result[1]=hit_y;
    result[2]=out_z;
    result[3]=1;
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_devil_take_post_00208be0(gh_enemy202_hit_call *call,
    const gh_enemy_entry *entry,const gh_enemy_hitareas *hitareas,const gh_title_player_view *player,
    const uint8_t *thresholds,uint32_t *frontier)
{
    uint8_t *p=entry->object.view.bytes;
    if(call->effect==0x12&&entry->transform_owner&&entry->b.work&&
       (entry->b.work->room!=0x100||!entry->b.init->heat[0x10])&&
       !registered_transform_triangle(entry,&hitareas->units[0],player))return stop(frontier,0x208be0);
    const int transform_punch=call->effect==7&&registered_transform_punch(entry,&hitareas->units[0],player);
    const int ground19=call->effect==0x19&&
        registered_transform_ground19_contact(entry,&hitareas->units[0],player);
    if(call->effect==7&&!transform_punch)return stop(frontier,0x208be0);
    const int own_wave=call->effect==0x27;
    if(own_wave&&(call->phase<5||call->phase==6||call->phase>10||
       !hitareas->created[0]||!gh_enemy_transform_shockwave_take(entry,&hitareas->units[0],player)||
       word(p+0x2f4)!=0x301||word(p+0x17b4)!=80||!call->reacted||
       (half(p+0x3ac)&0x100u)||entry->b.init->heat[0x10]||word(player->bytes+0x5fc)))
        return stop(frontier,0x208be0);
    if(call->effect==0x2a&&entry->transform_owner&&!entry->b.init->heat[0x10]&&
       !registered_transform_inactive_2a(entry,&hitareas->units[0],player))
        return stop(frontier,0x208be0);
    const int amplified=!!(half(p+0x3ac)&0x100u);
    const int environmental_contact=call->effect==0x2e&&entry->b.work&&
        word(p+0x564)==0x220&&half(p+0x2fe)==0x220&&half(p+0x640)==0xff&&
        (entry->b.work->room==0x100||(hitareas->created[0]&&
         registered_transform_scenery(entry,&hitareas->units[0],player)));
    if(call->effect==0x2e&&!environmental_contact)return stop(frontier,0x208be0);
    const int armored_contact=amplified&&(environmental_contact||
        transform_critical_kick(entry,call,&hitareas->units[0],player));
    if(call->phase==5){
        if(amplified&&!armored_contact&&!transform_punch)return stop(frontier,0x208ec0);
        p[0x17b0]=15;
        if(word(p+0x16c4)==6)put(p+0x16c0,0);
        if(armored_contact||(amplified&&transform_punch)){
            gh_actor_motion_status status=hit_rank_points_001fa280(&entry->b,thresholds,15,frontier);
            if(status)return status;
        }
        call->phase=7;
    }
    if(call->phase==7){
        gh_actor_motion_status status=hit_rank_points_001fa280(&entry->b,thresholds,transform_punch?4u:16u,frontier);
        if(status)return status;
        call->phase=8;
    }
    if(call->phase==8){
        if(call->effect==0x12||call->effect==0x2a||environmental_contact||transform_punch||own_wave||ground19){
            const float timer=number(p+0x17cc);
            if(!isfinite(timer))return stop(frontier,0x208f34);
#ifdef GH_NATIVE_STARTUP_QA
            const uint32_t qa_mt_index=entry->b.init->random.index;
            const uint32_t qa_mt_block=entry->b.init->random.words[0];
            const uint32_t qa_stun=word(p+0x5b4);
#endif
            uint32_t draw=0;
            if(!transform_punch&&gh_game_mt_next_0030f348(&entry->b.init->random,&draw))return stop(frontier,0x31cfe0);
            /* Give12/27/2A/2E ->208E48, dep0220 table430320 ->208E80.
             * Effect2E minus2 is44, inside 208DE0's unsigned52-entry range.
             * Both ordinary and seq100 contacts draw before the timer test;
             * Give03 alone selects the separate 208E98 probability branch. */
            /* Give7 ->430004/208E08, dep220 ->430130/208E40 is
             * fixed5, before the common amplified multiplier; no MT. */
            unsigned increment=gh_enemy_stun_base_00208e08(word(p+0x564),!transform_punch)<<(draw&1u);
            if(amplified)increment*=3;
            if(timer<=0){
                const int32_t sum=(int32_t)(word(p+0x5b4)+increment);
                put(p+0x5b4,sum<0?0u:sum>100000?100000u:(uint32_t)sum);
                put(p+0x5b8,0x42b40000u);
            }
#ifdef GH_NATIVE_STARTUP_QA
            if(entry->b.work&&entry->b.work->room==0x100){
                const gh_hitarea_object *body=&hitareas->units[0];
                const gh_title_player_view *source=NULL;
                const gh_hitarea_status source_status=gh_hitarea_object_last_hit_actor(body,&source);
                const uint8_t *from=!source_status&&source&&source->bytes&&source->size>=0x300?source->bytes:NULL;
                fprintf(stderr,"QA_R100_DEVIL_STUN {\"work_clock\":%u,\"effect\":%u,\"power\":%u,"
                    "\"hp\":%u,\"state\":%u,\"sequence\":%u,\"timer_bits\":%u,"
                    "\"draw\":%u,\"increment\":%u,\"stun_before\":%u,\"stun_after\":%u,"
                    "\"rng_before\":%u,\"rng_after\":%u,\"rng_block_before\":%u,\"rng_block_after\":%u,"
                    "\"source_status\":%u,\"source_kind\":%u,\"source_dependency\":%u,\"source_stamp\":%u,\"source_state\":%u}\n",
                    word((const uint8_t *)entry->b.work+0x210),call->effect,
                    body->bytes&&body->size>=0x50?word(body->bytes+0x4c):0,
                    half(p+0x54a),word(p+0x2f4),half(p+0x3ac),word(p+0x17cc),draw,increment,
                    qa_stun,word(p+0x5b4),qa_mt_index,entry->b.init->random.index,
                    qa_mt_block,entry->b.init->random.words[0],source_status,from?half(from+0x2fe):0,
                    from&&source->size>=0x568?word(from+0x564):0,
                    from&&source->size>=0x642?half(from+0x640):0,from?word(from+0x2f4):0);
            }
#endif
        }
        call->phase=9;
    }
    if(call->phase==9)return take_impact_00271810(call,entry,&hitareas->units[0],NULL,player,frontier);
    return GH_ACTOR_MOTION_OK;
}
