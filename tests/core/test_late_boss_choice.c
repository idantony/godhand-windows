#include "game_enemy_actor.h"
#include "game_om_initialize.h"
#include "game_om_factory.h"
#include "game_scene_dynamic.h"
#include "game_actor_motion_r406_ranged.h"
#include "game_actor_motion_r806_melee.h"
#include "game_actor_motion_r806_counter70.h"
#include "game_actor_motion_late_take.h"
#include "game_effect_r406_attack.h"
#include "game_effect_r406_attack_count.h"
#include "game_enemy_request.h"
#include "game_enemy_move.h"
#include "game_enemy_grab.h"
#include "game_enemy_r602_hold.h"
#include "game_enemy_late_choice.h"
#include "game_cloth_runtime.h"
#include "game_enemy_row2.h"
#include "game_effect_em6a.h"
#include "game_effects_frame.h"
#include "game_camera_envelope.h"
#include "game_room_death_dispatch.h"
#include "se_voice.h"
#include "disc.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fenv.h>
#include <math.h>
typedef struct {const void *identity;gh_game_effects *owner;gh_effect_create_request request;
 gh_effect_view est;uint32_t stage,row,count,slot,serial,frontier,config_flags;gh_game_mt *random_identity;int original_return;
 const gh_actor_model *configuration_model; /* borrowed SAME original sequence owner across retry */
 const gh_title_player_view *attachment_selector;
 const gh_title_player_view *event_row_actor;const gh_actor_model *event_row_model;
 uint8_t active,complete,configuration_305e88,configuration_2fa158,configuration_nested_group;
 uint32_t configuration_nested_scale,configuration_nested_flags;
 uint8_t configuration_scale_explicit;
 const float *configuration_positioned_atan_coeff;
 uint32_t configuration_positioned_position[3],configuration_positioned_yaw;
 float configuration_esp10_rotation[3],configuration_esp10_color[4];
 uint8_t configuration_positioned,configuration_part4_stun,configuration_death_part_zero,configuration_05288;
 uint8_t configuration_held_impact_part_zero,configuration_esp10;} gh_effect_call_before;
_Static_assert(sizeof(gh_effect_create_call)==sizeof(gh_effect_call_before),"call ABI unchanged");
#define C(x) do{if(!(x)){fprintf(stderr,"EM60 line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t late_word(const void *p){uint32_t n;memcpy(&n,p,4);return n;}
static void late_put(void *p,uint32_t n){memcpy(p,&n,4);}

typedef struct {
  gh_action_button_frame frame;
  gh_enemy_entry *enemy;
  uint32_t captor;
  unsigned calls;
} pressed_grab;

static gh_soft_event_status pause_grab_abort(void *context, uint32_t *pc)
{
  pressed_grab *test = context;
  ++test->calls;
  *pc = test->calls == 1 ? 0x126770 : 0;
  return *pc ? GH_SOFT_EVENT_UNSUPPORTED : GH_SOFT_EVENT_OK;
}

static gh_action_step_status press_grab(void *context, uint32_t entry, void *argument, uint32_t *pc)
{
  pressed_grab *test = context;
  C(entry == test->frame.callback_entry && argument == test->frame.callback_argument);
  return gh_enemy_prompt_press(&test->frame, test->enemy, pause_grab_abort, test, &test->captor, pc);
}

static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
static uint64_t late_parts_seen;static unsigned late_part_esp_visits,r406_esp_visits;
static uint32_t late_clock(void*context){return ++*(uint32_t*)context;}
static void late_fx_step(gh_game_effects_frame*call,const gh_effects_frame_bindings*b,unsigned *births)
{
 for(unsigned i=0;i<256;i++)if(late_word(b->storage.emitters+0x26000+(i>>5)*4)&(0x80000000u>>(i&31))){
  gh_effect_emitter_view v;C(!gh_effect_create_emitter_at(b->storage.effects,i,&v));
  const unsigned tag=late_word(v.payload+0x18c);
  if(tag==0x100bc||tag==0x1d00b8){
   C(gh_effect_registered_object_emitter_is_bound(b->storage.effects,&v)&&v.part&&v.model&&v.actor==v.selector&&(v.payload[0x1ec]==35||v.payload[0x1ec]==25||v.payload[0x1ec]==21)&&late_word(v.payload+0x1e0)==0x3f800000);if(!late_word(v.payload+0x180)){C(late_word(v.payload+0x220)==16);late_parts_seen|=UINT64_C(1)<<v.payload[0x1ec];(*births)++;
    gh_enemy_entry*e=(gh_enemy_entry*)v.model->enemy_entry;uint64_t gen=e->resource.source.generation;e->resource.source.generation++;C(!gh_effect_registered_object_emitter_is_bound(b->storage.effects,&v));e->resource.source.generation=gen;
   }
  }
 }
 gh_effect_status result=gh_game_effects_frame_update_0030f228(call,b);
 if(result)fprintf(stderr,"FX status%d pc%X stage%u emitter%u es%u ESP%u ps%u type%u\n",result,call->frontier,call->stage,call->emitter_index,call->emitter_stage,call->esp_index,call->esp_stage,0u);
 C(!result);
 for(unsigned i=0;i<1024;i++)if(late_word(b->storage.esp+0x100000+(i>>5)*4)&(0x80000000u>>(i&31))){
  gh_effect_esp_view v;C(!gh_effect_create_esp_at(b->storage.effects,i,&v));unsigned tag=late_word(v.payload+0x23a);
  if((tag&0xffffu)==0xae){
   if(!v.record.bytes&&((late_word(b->storage.esp+0x100080+(i>>5)*4)|late_word(b->storage.esp+0x100100+(i>>5)*4))&(0x80000000u>>(i&31))))C(v.initialized&&!v.type&&!v.actor&&!v.selector&&!v.record.bytes&&!v.texture.bytes&&!v.secondary_texture.bytes);
   else C(v.initialized&&gh_effect_registered_object_esp_is_bound(b->storage.effects,&v));
   r406_esp_visits++;
  }
  if(tag==0x100bc||tag==0x1d00b8){C(v.initialized&&v.type==0x1a&&gh_effect_registered_object_esp_is_bound(b->storage.effects,&v));late_part_esp_visits++;}
 }
}
static gh_player_target_status late_target_resolve(void*context,uint32_t handle,gh_title_player_view*out,uint32_t*pc)
{
 gh_enemy_entry*e=context;void*object=NULL;
 if(!e||!out||!pc||gh_room_object_lookup(e->b.pools,handle,GH_ROOM_OBJECT_ENEMY,e,&object)||object!=&e->object)return GH_PLAYER_TARGET_UNSUPPORTED;
 *out=e->object.view;*pc=0;return GH_PLAYER_TARGET_OK;
}
static unsigned r406_ranged_case,r806_melee_case,r406_pair17_case;
static unsigned direct_cues,paused_once,pause_pending;static gh_game_mt pause_random;
static gh_actor_motion_status quiet_seq(void*ctx,const gh_motion_sound_request*q,uint32_t*h,uint32_t*pc)
{
 (void)ctx;C(q);if(!q->sequence_owner){
  C(gh_enemy_late_boss_recovery_sound_request(q->model,q));direct_cues++;
  if(pause_pending)C(!memcmp(&pause_random,&q->model->enemy_entry->b.init->random,sizeof(pause_random)));
  gh_motion_sound_request saved=*q,copy=*q,*pending=(gh_motion_sound_request*)q;const gh_actor_part*wrong_part;C(!gh_actor_model_part_at(q->model,0,&wrong_part));
  C(!gh_enemy_late_boss_recovery_sound_request(q->model,&copy));
  for(unsigned bad=0;bad<7;bad++){
   if(!bad)pending->bank=0;if(bad==1)pending->argument7=1;if(bad==2)pending->argument8=1;
   if(bad==3)pending->program=99;if(bad==4)pending->part=wrong_part;if(bad==5)pending->sequence_record_index=1;if(bad==6)pending->sequence_surface=1;
   C(!gh_enemy_late_boss_recovery_sound_request(q->model,q));*pending=saved;
  }
  gh_enemy_entry*e=(gh_enemy_entry*)q->model->enemy_entry;const gh_enemy202_move*move=e->reaction_move;gh_actor_motion*m=move->runtime.motion;
  const uint64_t gen=e->resource.source.generation;e->resource.source.generation++;C(!gh_enemy_late_boss_recovery_sound_request(q->model,q));e->resource.source.generation=gen;
  const gh_actor_motion_invocation call=m->original_call;m->original_call.candidate_offset++;C(!gh_enemy_late_boss_recovery_sound_request(q->model,q));m->original_call=call;
  m->original_call.release_previous=0;C(!gh_enemy_late_boss_recovery_sound_request(q->model,q));m->original_call=call;
  C(gh_enemy_late_boss_recovery_sound_request(q->model,q));*h=0;*pc=0;
  if(!paused_once){paused_once=1;pause_pending=1;pause_random=e->b.init->random;*pc=0x2cbf78;return GH_ACTOR_MOTION_UNSUPPORTED;}
  pause_pending=0;return GH_ACTOR_MOTION_OK;
 }const gh_actor_motion*m=q->sequence_owner;
 C(m->b.model==q->model&&m->b.model->enemy_entry&&gh_enemy_entry_model_has_registered_resource(q->model));
 const uint8_t*seq=m->b.resource+m->sequence_offset;const size_t n=seq[14]|(unsigned)seq[15]<<8,off=seq[12]|(unsigned)seq[13]<<8;
 C(q->sequence_record_index<n&&off>=32&&m->sequence_offset+off+12*n<=m->b.resource_bytes&&!memcmp(seq+off+12*q->sequence_record_index,q->sequence_record,12));
 *h=0;*pc=0;return GH_ACTOR_MOTION_OK;
}
static const gh_effects_frame_bindings*late_death_fx_bindings;
#include "late_boss_take_fixture.inc"
#include "em08_em60_melee_fixture.inc"
/* 21934C, 2144D8/214684, 21508C and 22BD10 share EM76's directory.
 * Check both authored sequence alternatives against the disc. A +8 word
 * on a single-sequence row belongs to the next motion. */
static void check_em76_motion_pairs(gh_disc *disc)
{
  static const struct {
    unsigned row, frames, blend, flags, variants;
  } actions[] = {{0x5f0, 86, 3, 0, 1}, {0x2274, 130, 10, 0, 1}, {0x2284,110,10,0,1},{0x2294,88,10,0,1},{0x229c,90,10,0,1},
                 {0x22ec,65,3,0,2},{0x228c, 47, 10, 0, 1},   {0x22a4, 31, 5, 0, 1}, {0x22ac, 31, 5, 0, 1},
                 {0x22b4, 34, 3, 0x40, 1}, {0x2330, 27, 3, 0, 2}, {0x233c, 28, 3, 0, 2},
                 {0x2348, 21, 3, 0, 2}};
  size_t n = 0;
  uint8_t *data = load(disc, "em/em76.dat", &n);
  C(n == 5777856);
  for (size_t i = 0; i < sizeof(actions) / sizeof(actions[0]); i++) {
    const unsigned row = actions[i].row, blend = actions[i].blend, flags = actions[i].flags;
    const size_t mot = late_word(data + row);
    gh_motion_view clip;
    C(!gh_motion_open_mtb3(data, n, mot, &clip) && clip.frames == actions[i].frames);
    for (unsigned v = 0; v < 2; v++) {
      const size_t seq = late_word(data + row + 4 + v * 4);
      C(seq <= n - 32);
      if (v >= actions[i].variants) {
        C(!memcmp(data + seq, "mtb3", 4));
        C(!gh_r700_native_authored_call_row(data, n, mot, seq, blend, flags));
        continue;
      }
      C(!memcmp(data + seq, "SEQ\0", 4));
      C(gh_r700_native_authored_call_row(data, n, mot, seq, blend, flags) == row);
      C(!gh_r700_native_authored_call_row(data, n, mot, seq + 1, blend, flags));
      C(!gh_r700_native_authored_call_row(data, n, mot, seq, blend + 1, flags));
      C(!gh_r700_native_authored_call_row(data, n, mot, seq, blend, flags ^ 0x40u));
      C(!gh_r700_native_authored_call_row(data, row + 4, mot, seq, blend, flags));
    }
  }
  /* 2581FC loops the five AA cues. 2589DC's recovery clip is silent. */
  const unsigned stun_cues[] = {18, 29, 48, 59, 71};
  for (unsigned i = 0; i < 2; ++i) {
    const size_t seq = late_word(data + (i ? 0x2278 : 0x5f4));
    const unsigned count = i ? 0 : sizeof(stun_cues) / sizeof(stun_cues[0]);
    C(seq <= n - 32 && late_word(data + seq + 12) == (32u | (count << 16)));
    C(seq + 32 + 12 * count <= n && !(late_word(data + seq + 20) >> 16));
    for (unsigned j = 0; j < count; ++j) {
      const uint8_t *cue = data + seq + 32 + j * 12;
      C(late_word(cue) == (stun_cues[j] | (0xaau << 16)));
      C(!late_word(cue + 4) && !late_word(cue + 8));
    }
  }
  /* 21EBFC chooses seven 15 attacks. Their ordinary and Heat SEQs
   * share the motion, but not necessarily the same attachment group. */
  static const struct {
    unsigned row, frames, intervals, normal, heat;
  } attacks[] = {{0x22bc, 52, 4, 1, 1},  {0x22c8, 52, 4, 3, 3},   {0x22d4, 55, 4, 5, 5},
                 {0x2310, 76, 1, 15, 0}, {0x2318, 39, 4, 27, 28}, {0x22ec, 65, 1, 9, 9},
                 {0x2324, 54, 1, 16, 17}};
  for (size_t i = 0; i < sizeof(attacks) / sizeof(attacks[0]); i++) {
    const unsigned row = attacks[i].row;
    const size_t mot = late_word(data + row);
    gh_motion_view clip;
    C(!gh_motion_open_mtb3(data, n, mot, &clip) && clip.frames == attacks[i].frames);
    for (unsigned v = 0; v < 2; v++) {
      const size_t seq = late_word(data + row + 4 + 4 * v);
      const unsigned member = v ? attacks[i].heat : attacks[i].normal;
      C(seq <= n - 32);
      if (!member) {
        C(!gh_r700_native_authored_call_row(data, n, mot, seq, 10, 0));
        continue;
      }
      C(gh_r700_native_authored_call_row(data, n, mot, seq, 10, 0) == row);
      C(!gh_r700_native_authored_call_row(data, n, mot, seq + 1, 10, 0));
      const uint8_t *header = data + seq;
      C(!memcmp(header, "SEQ\0", 4) && header[0x1c] == 1);
      const uint32_t gates = late_word(header + 16), fx = late_word(header + 20);
      const size_t start = gates & 65535u, offset = fx & 65535u;
      C((gates >> 16) == attacks[i].intervals && (fx >> 16) == 1);
      C(start >= 32 && start + 8 * attacks[i].intervals <= n - seq && offset >= 32 &&
        offset + 12 <= n - seq);
      static const unsigned masks[] = {1, 0x100, 0x800, 0x10};
      for (unsigned j = 0; j < attacks[i].intervals; j++)
        C(late_word(header + start + 8 * j + 4) == masks[j]);
      const uint8_t record[] = {0, 0, 0, 0, 0, 0, 0, 0xcd, (uint8_t)member, 255, 7, 0};
      C(!memcmp(header + offset, record, sizeof(record)));
    }
  }
  /* Check the original normal and Heat SEQ directories, including
   * the 0x1000 interval during a grab. */
  static const struct {
    unsigned row, frame, mask;
  } take_windows[] = {
      {0x22bc, 9, 0},       {0x22bc, 10, 0x800},  {0x22bc, 20, 0x900},  {0x22bc, 25, 0x901},
      {0x22bc, 26, 0x901},  {0x22bc, 27, 0},      {0x22bc, 45, 0x10},   {0x22c8, 20, 0x900},
      {0x22c8, 25, 0x901},  {0x22c8, 26, 1},      {0x22d4, 20, 0x900},  {0x22d4, 25, 0x901},
      {0x22d4, 26, 1},      {0x2318, 15, 0x900},  {0x2318, 20, 0x901},  {0x2318, 21, 1},
      {0x2318, 23, 0},      {0x2400, 5, 0x1000},  {0x2400, 13, 0x1000}, {0x2400, 14, 0x1100},
      {0x2400, 19, 0x1101}, {0x2400, 20, 0x1101}, {0x2400, 21, 0},      {0x2400, 49, 0x10},
      {0x2414, 15, 0x900},  {0x2414, 20, 0x901},  {0x2414, 32, 0x901},  {0x2414, 33, 0}};
  unsigned authored_masks = 0;
  for (unsigned i = 0; i < sizeof(take_windows) / sizeof(*take_windows); i++) {
    const unsigned row = take_windows[i].row;
    for (unsigned hot = 0; hot < 2; hot++) {
      const size_t mot = late_word(data + row), seq = late_word(data + row + 4 + 4 * hot);
      C(seq <= n - 32 && !memcmp(data + seq, "SEQ\0", 4));
      const unsigned off = gh_late_take_half(data + seq + 16), count = gh_late_take_half(data + seq + 18);
      C(off >= 32 && off <= n - seq && count <= (n - seq - off) / 8);
      C(gh_r700_native_authored_call_row(data, n, mot, seq, 10, 0) == row);
      C(!gh_r700_native_authored_call_row(data, n, mot, seq + 1, 10, 0));
      C(!gh_r700_native_authored_call_row(data, n, mot, seq, 3, 0));
      C(!gh_r700_native_authored_call_row(data, n, mot, seq, 10, 2));
      C(gh_actor_sequence_interval_mask(data + seq + off, count, (float)take_windows[i].frame, 1.0f) ==
        take_windows[i].mask);
      authored_masks |= take_windows[i].mask;
    }
  }
  C(authored_masks == 0x1911);
  /* 2212DC and 221304 both select 2308. There is an adjacent valid
   * sequence at 230C, but this action never selects it. */
  {
    const size_t mot = late_word(data + 0x2304), seq = late_word(data + 0x2308),
                 other = late_word(data + 0x230c);
    gh_motion_view clip;
    C(!gh_motion_open_mtb3(data, n, mot, &clip) && clip.frames == 92);
    C(seq <= n - 32 && other <= n - 32 && seq != other && !memcmp(data + seq, "SEQ\0", 4) &&
      !memcmp(data + other, "SEQ\0", 4));
    C(gh_r700_native_authored_call_row(data, n, mot, seq, 10, 0) == 0x2304);
    C(!gh_r700_native_authored_call_row(data, n, mot, other, 10, 0));
    C(!gh_r700_native_authored_call_row(data, n, mot, seq, 3, 0));
    const size_t off = gh_late_take_half(data + seq + 16), fx = gh_late_take_half(data + seq + 20);
    C(off >= 32 && off <= n - seq && n - seq - off >= 48 && gh_late_take_half(data + seq + 18) == 6);
    C(fx >= 32 && fx <= n - seq && n - seq - fx >= 12 && gh_late_take_half(data + seq + 22) == 1);
    const uint8_t cue[12] = {0, 0, 0, 0, 0, 0, 0, 0xcd, 13, 255, 7, 0};
    C(!memcmp(data + seq + fx, cue, sizeof(cue)));
    static const struct {
      unsigned frame, mask;
    } windows[] = {{14, 0},     {15, 0x800}, {25, 0x900}, {30, 0x901}, {32, 0x900},
                   {50, 0x902}, {52, 0x900}, {70, 0x903}, {72, 0},     {84, 0x10}};
    for (size_t j = 0; j < sizeof(windows) / sizeof(*windows); ++j)
      C(gh_actor_sequence_interval_mask(data + seq + off, 6, (float)windows[j].frame, 1.0f) ==
        windows[j].mask);
  }
  /* The paid leaf is deliberately independent of the previous SEQ100:
   *2364/236C has replaced that SEQ before the hurt voice/return checks.
   *This byte array tests only the scalar debit contract, not an owner. */
  for (unsigned power = 0; power <= 21; ++power) {
    unsigned base = gh_r700_native_square_base(power);
    if (power == 3 || power == 6)
      C(base == 3);
    else if (power == 10 || power == 20)
      C(base == 10);
    else
      C(!base);
    C(gh_r700_native_square_power(power, 0x800) == (power == 3 || power == 10));
    C(gh_r700_native_square_power(power, 0x900) == (power == 6 || power == 20));
  }
  uint8_t paid[0x17b8] = {0};
  for (unsigned power = 10; power <= 20; power += 10) {
    late_put(paid + 0x548, 2500u | ((2500u - power) << 16));
    late_put(paid + 0x17ac, 2500);
    late_put(paid + 0x17b4, power);
    C(gh_r700_native19_paid(paid));
    late_put(paid + 0x3ac, 0x100);
    C(gh_r700_native19_paid(paid));
    late_put(paid + 0x3ac, 0);
    C(gh_r700_native19_paid(paid));
    late_put(paid + 0x17ac, 2499);
    C(!gh_r700_native19_paid(paid));
    late_put(paid + 0x17ac, 2501);
    C(!gh_r700_native19_paid(paid));
    late_put(paid + 0x17ac, 2500);
    late_put(paid + 0x17b4, power + 1);
    C(!gh_r700_native19_paid(paid));
    late_put(paid + 0x17b4, power);
    late_put(paid + 0x548, 2499u | ((2500u - power) << 16));
    C(!gh_r700_native19_paid(paid));
    late_put(paid + 0x548, 2500);
    late_put(paid + 0x17ac, power);
    C(!gh_r700_native19_paid(paid)); /* lethal is a separate native19 receipt */
    late_put(paid + 0x548, 0xffffu | (0x8000u << 16));
    late_put(paid + 0x17ac, 0x8000u + power);
    C(!gh_r700_native19_paid(paid));
  }
  free(data);
  puts("PASS EM76 turns, escape, step, missile/attack pairs, 0x100/0x1000 windows and 10/20 HP debits");
}
static gh_actor_motion_status release_effect(void *,const gh_title_player_view *,int32_t,uint32_t,uint32_t *);
/* Retained death proofs use the realR806 actor/DAT, not invented clips.
 * C1 release is deliberately paused before delegating to the genuine306200. */
typedef struct {
  gh_effect_release_bindings *storage;
  unsigned blocked, calls;
} em56_death_release_probe;
static gh_actor_motion_status em56_death_release_retry(void *ctx, const gh_title_player_view *actor,
                                                       int32_t kind, uint32_t mode, uint32_t *pc)
{
  em56_death_release_probe *probe = ctx;
  probe->calls++;
  if (probe->blocked) {
    *pc = 0x306200;
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  return release_effect(probe->storage, actor, kind, mode, pc);
}
static void check_em56_native_death_receipts(gh_enemy_actor *enemy, gh_effect_release_bindings *storage)
{
  gh_actor_motion *m = &enemy->motion.motion;
  gh_enemy_entry *entry = &enemy->entry;
  uint8_t *p = entry->object.view.bytes;
  gh_actor_model *model = &entry->initialize.model.model;
  C(entry->b.work->room == 0x806 && gh_em56_counter70_resource(&m->b));
  const gh_actor_motion saved_motion = *m;
  const gh_game_mt random = entry->b.init->random;
  uint8_t *raw = malloc(entry->object.view.size), *parts = malloc((size_t)model->part_count * 0x220u);
  C(raw && parts);
  memcpy(raw, p, entry->object.view.size);
  for (unsigned i = 0; i < model->part_count; i++)
    memcpy(parts + (size_t)i * 0x220u, model->parts[i].bytes, 0x220);
  const size_t used = gh_heap_used(entry->b.room_heap);
  unsigned cases = 0;
  static const unsigned powers[] = {3, 4, 6};
  for (unsigned side = 0; side < 2; side++)
    for (unsigned pi = 0; pi < 3; pi++) {
      const unsigned power = powers[pi];
      const uint16_t zero = 0, one = 1;
      memcpy(p + 0x54a, &zero, 2);
      p[0x17c3] = (uint8_t)side;
      late_put(p + 0x2f4, 2);
      late_put(p + 0x17b4, power);
      /* Saturating HP0 receipt: every actual priorHP1..power is legal,
   * including the real2HP/critical6 case. None underflows unsignedHP. */
      for (unsigned before = 1; before <= power; before++) {
        late_put(p + 0x17ac, before);
        C(gh_em56_lethal_debit(p));
      }
      late_put(p + 0x17ac, 0);
      C(!gh_em56_lethal_debit(p));
      late_put(p + 0x17ac, power + 1);
      C(!gh_em56_lethal_debit(p));
      late_put(p + 0x17ac, 2);
      late_put(p + 0x17b4, 5);
      C(!gh_em56_lethal_debit(p));
      late_put(p + 0x17b4, power);
      memcpy(p + 0x54a, &one, 2);
      C(!gh_em56_lethal_debit(p));
      memcpy(p + 0x54a, &zero, 2);
      for (unsigned row = 0x338; row <= 0x340; row += 8) {
        const size_t mot = late_word(m->b.resource + row), seq = late_word(m->b.resource + row + 4);
        const uint16_t flags = (uint16_t)(2u * side);
        gh_motion_view disc_clip;
        C(!gh_motion_open_mtb3(m->b.resource, m->b.resource_bytes, mot, &disc_clip));
        C(disc_clip.frames == (row == 0x338 ? 41u : 39u) && !disc_clip.flags);
        C(gh_em56_death_parameters(&m->b, mot, seq, 0, 5, flags));
        C(!gh_em56_death_parameters(&m->b, mot, seq, 0, 5, flags ^ 2u));
        C(!gh_em56_death_parameters(&m->b, mot, seq, 0, 4, flags));
        C(!gh_em56_death_parameters(&m->b, mot, seq, 0x3f800000u, 5, flags));
        C(!gh_em56_death_parameters(&m->b, mot, seq + 4, 0, 5, flags));
        gh_actor_motion_bindings truncated = m->b;
        truncated.resource_bytes = 0x347;
        C(!gh_em56_death_parameters(&truncated, mot, seq, 0, 5, flags));
        if (!cases)
          C(!gh_late_bound_death(m)); /* issued attackC1 is not deathC1 */
        /* A real old-effect field makes the release operation observable even
    * when its EST pool is empty; no successfulrelease is fabricated. */
        p[0x570] = 1;
        p[0x571] = 0;
        late_put(p + 0x574, 2);
        em56_death_release_probe probe = {storage, 1, 0};
        gh_actor_motion_bindings next = m->b;
        next.effect = em56_death_release_retry;
        next.context = &probe;
        const size_t old_mot = m->motion.offset, old_seq = m->sequence_offset;
        gh_actor_motion_call call = {0};
        C(!gh_actor_motion_call_open_parameters_002a8578(&call, m, &next, mot, seq, 0, 5, flags, 1));
        C(!m->original_call.complete && !gh_late_bound_death(m));
        for (unsigned retry = 0; retry < 2; retry++) {
          C(gh_actor_motion_call_step_002a8578(&call) == GH_ACTOR_MOTION_UNSUPPORTED &&
            call.frontier == 0x306200);
          C(call.active && !call.complete && call.pending && m->motion.offset == old_mot &&
            m->sequence_offset == old_seq);
          C(gh_actor_motion_matches_pending_enemy_call(entry, &call, m, row, row + 4, 0, 5, flags, 1));
          C(!gh_actor_motion_matches_pending_enemy_call(entry, &call, m, row, row + 4, 0, 5, flags ^ 2u,
                                                        1));
          const size_t extent = call.next.resource_bytes;
          call.next.resource_bytes = 0x347;
          C(!gh_actor_motion_matches_pending_enemy_call(entry, &call, m, row, row + 4, 0, 5, flags, 1));
          call.next.resource_bytes = extent;
          C(gh_em56_lethal_debit(p) && late_word(p + 0x17ac) == 2 && late_word(p + 0x17b4) == power);
          C(!memcmp(&random, &entry->b.init->random, sizeof(random)));
        }
        probe.blocked = 0;
        C(!gh_actor_motion_call_step_002a8578(&call) && call.complete && probe.calls >= 3);
        C(gh_late_bound_death(m) && m->motion.offset == mot && m->sequence_offset == seq &&
          m->flags == flags);
        C(m->original_call.complete && m->original_call.release_previous &&
          m->original_call.flags == flags);
        const gh_actor_motion_invocation issued = m->original_call;
        m->original_call.complete = 0;
        C(!gh_late_bound_death(m));
        m->original_call = issued;
        m->original_call.flags ^= 2;
        C(!gh_late_bound_death(m));
        m->original_call = issued;
        m->original_call.candidate_offset += 4;
        C(!gh_late_bound_death(m));
        m->original_call = issued;
        const uint64_t generation = entry->resource.source.generation;
        entry->resource.source.generation++;
        C(!gh_late_bound_death(m));
        entry->resource.source.generation = generation;
        const size_t extent = m->b.resource_bytes;
        m->b.resource_bytes = 0x347;
        C(!gh_late_bound_death(m));
        m->b.resource_bytes = extent;
        C(gh_late_bound_death(m));
        /* The corpse keeps its same issued ownC1 after native25F900 phase6. */
        const uint8_t ended = p[0x436];
        late_put(p + 0x2f4, 0x60202u);
        p[0x436] = 1;
        C(gh_late_bound_death(m));
        late_put(p + 0x2f4, 2);
        p[0x436] = ended;
        C(!memcmp(&random, &entry->b.init->random, sizeof(random)));
        cases++;
      }
    }
  C(cases == 12 && gh_heap_used(entry->b.room_heap) == used);
  *m = saved_motion;
  memcpy(p, raw, entry->object.view.size);
  for (unsigned i = 0; i < model->part_count; i++)
    memcpy(model->parts[i].bytes, parts + (size_t)i * 0x220u, 0x220);
  free(parts);
  free(raw);
  fprintf(
      stderr,
      "PASS R806 native death3/4/6 saturated receipts,12 real mirrored338/340 C1s,oldclip release retries,epoch/truncation and retainedphase6\n");
}
/* Exercise the actual2148A4 Move binding and next-frame owner, rather
 * than only listing two accepted offsets. Both direction/mirror pairs use
 * genuine118/115-frame EM56 sidesteps and zero interval tables. */
static void check_em56_native_sidestep_mirrors(gh_enemy_actor *enemy, gh_game_title_player *player,
                                               const gh_effect_create_bindings *fx, gh_scene_nearcheck *nav,
                                               gh_scene_at_manager *at, const gh_bundle *bundle,
                                               gh_object_opacity_environment *opacity, gh_room_state *room,
                                               const gh_cloth_step_bindings *cloth,
                                               gh_player_shared_vector *pivot)
{
  gh_actor_motion *m = &enemy->motion.motion;
  gh_enemy_entry *entry = &enemy->entry;
  uint8_t *p = entry->object.view.bytes;
  gh_actor_model *model = &entry->initialize.model.model;
  const gh_actor_motion saved_motion = *m;
  const gh_game_mt random = entry->b.init->random;
  const uint32_t clock = late_word((uint8_t *)entry->b.work + 0x210);
  float saved_player_position[4], saved_player_anchor[3];
  memcpy(saved_player_position, player->view.alias_f0, sizeof(saved_player_position));
  memcpy(saved_player_anchor, player->view.bytes + 0x630, sizeof(saved_player_anchor));
  uint8_t *raw = malloc(entry->object.view.size), *parts = malloc((size_t)model->part_count * 0x220u);
  C(raw && parts);
  memcpy(raw, p, entry->object.view.size);
  for (unsigned i = 0; i < model->part_count; i++)
    memcpy(parts + (size_t)i * 0x220u, model->parts[i].bytes, 0x220);
  unsigned cases = 0;
  for (unsigned mirror = 0; mirror < 2; mirror++)
    for (unsigned direction = 0; direction < 2; direction++) {
      p[0x17c3] = (uint8_t)mirror;
      late_put(p + 0x2f4, 0);
      gh_actor_motion_bindings old = m->b;
      old.effect = release_effect;
      old.context = (void *)&fx->storage;
      gh_actor_motion_call idle = {0};
      C(!gh_actor_motion_call_open_parameters_002a8578(&idle, m, &old, late_word(old.resource + 0x25ac),
                                                       late_word(old.resource + 0x25b0), 0, 10,
                                                       (uint16_t)(2 * mirror), 1));
      C(!gh_actor_motion_call_step_002a8578(&idle) && idle.complete);
      const unsigned row = (direction ^ mirror) ? 0x674u : 0x66cu;
      late_put(p + 0x2f4, (direction << 24) | 0x900u);
      const size_t mot = late_word(m->b.resource + row), seq = late_word(m->b.resource + row + 4);
      C(gh_r806_sidestep_parameters(&m->b, mot, seq, 0, 10, (uint16_t)(2 * mirror)));
      C(!gh_r806_sidestep_parameters(&m->b, mot, seq, 0, 10, (uint16_t)(2 * mirror ^ 2)));
      C(!gh_r806_sidestep_parameters(&m->b, mot, seq, 0, 5, (uint16_t)(2 * mirror)));
      C(!gh_r806_sidestep_parameters(&m->b, mot, seq + 4, 0, 10, (uint16_t)(2 * mirror)));
      /*262AA8/264xxx uses squared horizontal distance. The old6.4m
       * target was40.96 and legitimately selected ranged2300. A neutral
       * player2.8m ahead gives7.84: outside the largest near6.25 branch,
       * below the9..16 midrange and below the>16 ranged branch. Let the
       * realMove compute618; do not overwrite distance or bypass choice. */
      float target[4], facing;
      memcpy(target, entry->object.view.alias_f0, sizeof(target));
      memcpy(&facing, p + 0x104, sizeof(facing));
      target[0] += 2.8f * sinf(facing);
      target[2] += 2.8f * cosf(facing);
      memcpy(player->view.alias_f0, target, sizeof(target));
      memcpy(player->view.bytes + 0x630, target, 12);
      p[0x570] = 1;
      p[0x571] = 0;
      late_put(p + 0x574, 2);
      em56_death_release_probe probe = {(gh_effect_release_bindings *)&fx->storage, 1, 0};
      m->b.effect = em56_death_release_retry;
      m->b.context = &probe;
      gh_enemy202_move move = {0};
      C(!gh_enemy202_move_bind_targets(&move,
                                       &(gh_player_target_bindings){.pools = entry->b.pools,
                                                                    .actors = enemy->b.actors,
                                                                    .player = &player->view,
                                                                    .resolve = late_target_resolve,
                                                                    .context = entry,
                                                                    .elf = entry->b.boot_elf,
                                                                    .elf_bytes = entry->b.boot_elf_bytes,
                                                                    .init = entry->b.init}));
      C(!gh_enemy202_move_bind_impact(&move, fx) && !gh_enemy202_move_bind_navigation(&move, nav) &&
        !gh_enemy202_move_bind_scene_jump(&move, at, bundle) &&
        !gh_enemy202_move_bind_opacity(&move, opacity) && !gh_enemy202_move_bind_room_state(&move, room) &&
        !gh_enemy204_move_bind_springs(&move, cloth, pivot) &&
        !gh_enemy202_move_bind_player_aux_698(&move, NULL));
      gh_actor_motion_status status = gh_enemy202_move_00208be0(&move, enemy, &player->view,
                                                                entry->b.boot_elf, entry->b.boot_elf_bytes);
      C(status == GH_ACTOR_MOTION_UNSUPPORTED && move.frontier == 0x306200 &&
        move.substate67_stage == 103 && move.reaction_resource_offset == row);
      const gh_game_mt paused = entry->b.init->random;
      for (unsigned retry = 0; retry < 2; retry++) {
        C(gh_actor_motion_matches_pending_enemy_call(entry, &move.substate67_motion, m, row, row + 4, 0, 10,
                                                     (uint16_t)(2 * mirror), 1));
        C(gh_enemy202_move_00208be0(&move, enemy, &player->view, entry->b.boot_elf,
                                    entry->b.boot_elf_bytes) == status &&
          move.frontier == 0x306200);
        C(move.reaction_resource_offset == row && !memcmp(&paused, &entry->b.init->random, sizeof(paused)));
      }
      probe.blocked = 0;
      C(!gh_enemy202_move_00208be0(&move, enemy, &player->view, entry->b.boot_elf,
                                   entry->b.boot_elf_bytes));
      C(move.original_returned && p[0x2f6] == 1 && m->motion.offset == mot && m->sequence_offset == seq &&
        m->motion.frames == (row == 0x66c ? 118u : 115u) && m->flags == 2u * mirror);
      float distance;
      memcpy(&distance, p + 0x618, sizeof(distance));
      C(isfinite(distance) && distance > 6.25f && distance < 9.0f);
      C(gh_em56_square_walk_row(m) == row && gh_late_square_call(m));
      /* Keep the same real no-attack distance for the next Move, after
       * the first root-motion update has translated the sidestep owner. */
      memcpy(target, entry->object.view.alias_f0, sizeof(target));
      memcpy(&facing, p + 0x104, sizeof(facing));
      target[0] += 2.8f * sinf(facing);
      target[2] += 2.8f * cosf(facing);
      memcpy(player->view.alias_f0, target, sizeof(target));
      memcpy(player->view.bytes + 0x630, target, 12);
      /* A newMove must authenticate mirror2 on the already issued row too. */
      gh_enemy202_move next = {0};
      C(!gh_enemy202_move_bind_targets(&next, &move.targets) && !gh_enemy202_move_bind_impact(&next, fx) &&
        !gh_enemy202_move_bind_navigation(&next, nav) &&
        !gh_enemy202_move_bind_scene_jump(&next, at, bundle) &&
        !gh_enemy202_move_bind_opacity(&next, opacity) && !gh_enemy202_move_bind_room_state(&next, room) &&
        !gh_enemy204_move_bind_springs(&next, cloth, pivot) &&
        !gh_enemy202_move_bind_player_aux_698(&next, NULL));
      C(!gh_enemy202_move_00208be0(&next, enemy, &player->view, entry->b.boot_elf,
                                   entry->b.boot_elf_bytes) &&
        next.original_returned);
      memcpy(&distance, p + 0x618, sizeof(distance));
      C(isfinite(distance) && distance > 6.25f && distance < 9.0f &&
        (late_word(p + 0x2f4) & 0xffffu) == 0x900 && p[0x2f6] == 1);
      C(gh_em56_square_walk_row(m) == row && gh_late_square_call(m));
      const gh_actor_motion_invocation issued = m->original_call;
      m->original_call.flags ^= 2;
      C(!gh_late_square_call(m));
      m->original_call = issued;
      const uint64_t generation = entry->resource.source.generation;
      entry->resource.source.generation++;
      C(!gh_late_square_call(m));
      entry->resource.source.generation = generation;
      C(gh_late_square_call(m));
      cases++;
    }
  C(cases == 4);
  *m = saved_motion;
  memcpy(p, raw, entry->object.view.size);
  for (unsigned i = 0; i < model->part_count; i++)
    memcpy(model->parts[i].bytes, parts + (size_t)i * 0x220u, 0x220);
  entry->b.init->random = random;
  late_put((uint8_t *)entry->b.work + 0x210, clock);
  memcpy(player->view.alias_f0, saved_player_position, sizeof(saved_player_position));
  memcpy(player->view.bytes + 0x630, saved_player_anchor, sizeof(saved_player_anchor));
  free(parts);
  free(raw);
  fprintf(stderr,
          "PASS R806066C/0674 both mirrors/directions: realMove pendingretry and next-frame Take owner\n");
}
#include "r804_initial_solids_fixture.inc"

static void check(gh_disc *disc,const uint8_t *elf,size_t elf_bytes,unsigned room_id,unsigned kind)
{
 char path[40];snprintf(path,sizeof(path),"st%u/r%03x.dat",room_id>>8,room_id);size_t rn,en,ln;uint8_t *rd=load(disc,path,&rn);
 snprintf(path,sizeof(path),"em/em%02x.dat",kind-0x200);uint8_t *em=load(disc,path,&en),*language=load(disc,"etc/core_usa.bin",&ln);
 gh_bundle bundle,lang;gh_bundle_entry ems,idd;C(!gh_bundle_open(rd,rn,&bundle)&&!gh_bundle_find(&bundle,"EMS",0,&ems));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(64*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,heap));
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);uint32_t cold_pc=0;C(!gh_hitarea_objects_construct_001fde00(init,&cold_pc));uint8_t save_data[GH_CORE_SAVE_BYTES]={0},scenario=0,serial=0,stop=0,state=0;float rate=1;
 gh_core_save_view save={save_data,sizeof(save_data)};gh_boot_work work={.room=(uint16_t)room_id,.phase569=2,.canonical_rate574=1};
 C(!gh_core_save_system_init(save)&&!gh_game_init_002a5b18(init,&work,&state,&rate,save));late_put((uint8_t*)&work+0x5e4,0x20000000);work.canonical_rate574=1;
 gh_game_prepare prepare={0};gh_room_state room={0};gh_em_scene_placements placements={.stop_flag=&stop};int loaded=0;
 C(!gh_game_prepare_002a5d40(&prepare,save,(uint16_t)room_id,&state)&&!gh_room_state_select_002bebc8(&prepare,(uint16_t)room_id,0,&room)&&
  !gh_em_scene_load_native_00294b98(&placements,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 gh_enemy_request request={0};int spawn=0;int16_t hp=0;uint32_t pc=0;
 /* R806's room event enables its sole dormant placement. */
 if (room_id == 0x806) {
   C(room.active[8] == 1 && late_word(room.active + 20) == 0xc40a0000u);
   late_put(room.active + 20, late_word(room.active + 20) & 0x7fffffffu);
 }
 C(!gh_enemy_request_from_room_00294ca0(&room,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&request,&spawn,&hp,&pc)&&spawn&&request.object_kind==kind&&gh_enemy_is_cem00_placement(&request,(uint16_t)room_id));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*objects;int added=0;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&!gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
 C(!gh_game_objects_add_pinned_001fece0(objects,kind,em,en,&added)&&added&&!gh_game_objects_set_file_extent(objects,kind,em,en));
 gh_id_state *ids=calloc(1,sizeof(*ids));gh_id_runtime *id_runtime=NULL;gh_game_cockpit *cockpit=NULL;
 C(ids&&!gh_bundle_open(language,ln,&lang)&&!gh_id_find_language_data(&lang,&idd)&&!gh_id_system_init_002acc70(ids,&idd)&&!gh_id_runtime_create(ids,1,&id_runtime)&&!gh_id_runtime_set_path_policy(id_runtime,GH_ID_PATH_REFERENCE_NEAREST)&&!gh_game_cockpit_create(id_runtime,ids,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save));
 uint32_t fog=0;gh_enemy_entry_bindings b={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE,.boot_elf=elf,.boot_elf_bytes=elf_bytes};
 size_t cn;uint8_t *core=load(disc,"etc/core.dat",&cn);gh_game_effects *effects=calloc(1,sizeof(*effects));
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&bundle));b.effects=effects;
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 gh_effect_create_bindings fx={.storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects},.work=&work,.random=&init->random};
 gh_game_scene_tables actors={0};gh_game_math_globals math={0};gh_camera_envelope camera={0};gh_enemy_node_names names={0};
 C(!gh_scene_actors_0012e670(&actors,&bundle)&&!gh_game_math_globals_from_elf(&math,elf,elf_bytes)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff)&&!gh_game_camera_envelope_from_elf(&camera,elf,elf_bytes,&pc)&&!gh_enemy_node_names_from_elf(&names,elf,elf_bytes));
 gh_collision_pairs pairs={0};gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));gh_collision_scroll_mutation scroll={0};
 gh_enemy_actor_bindings bindings={.entry=b,.cockpit=cockpit,.ik=&ik,.canonical_rate=&work.canonical_rate574,.spawn_effect=&fx,.numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
  .actors=&actors,.atan_coeff=camera.atan_coeff,.solids=&solids,.default_heap=heap,.node_names=&names,.shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE},.weapon_scroll=&scroll};


 gh_enemy_actor native_enemy={0};gh_game_title_player *actor=NULL;
 if (room_id == 0x804) {
   check_r804_initial_solids(&native_enemy, &bindings, &request);
   C(!gh_enemy_actor_shutdown_native(&native_enemy) && gh_collision_solid_units_empty(&solids) &&
     !gh_collision_pair_shapes_have_live(&pairs));
   C(!gh_scene_actors_reset_0012e800(&actors) && !gh_collision_scroll_mutation_release(&scroll) &&
     !gh_game_object_pool_release_001fdfa8(init, &pc) && !gh_collision_pairs_release(&pairs) &&
     !gh_game_cockpit_destroy(cockpit));
   gh_id_runtime_destroy(id_runtime);
   free(ids);
   gh_game_objects_destroy(objects);
   gh_game_objects_destroy(global);
   free(init);
   C(!gh_game_room_pools_release(&pools) && !gh_heap_used(heap) && !gh_heap_destroy(heap));
   free(language);
   free(em);
   free(rd);
   free(core);
   free(esp);
   free(emit);
   free(effects);
   return;
 }
 gh_actor_motion_status entered=gh_enemy_actor_enter_002905d0(&native_enemy,&bindings,&request,0,0,&actor);
 if(entered)fprintf(stderr,"Entry R%X e%d pc%X stage%u\n",room_id,entered,native_enemy.frontier,native_enemy.stage);
 C(!entered&&actor&&native_enemy.stage==13);uint8_t*p=actor->view.bytes;native_enemy.motion.motion.b.sound=quiet_seq;
 gh_game_title_player player={0};int present;C(!gh_game_player_construct_00312f00(&player,&pools,&work,&present)&&present);
 float target[4];memcpy(target,actor->view.alias_f0,16);float yaw;memcpy(&yaw,p+0x104,4);
 target[0]+=6.4f*sinf(yaw);target[2]+=6.4f*cosf(yaw);memcpy(player.view.alias_f0,target,16);memcpy(player.view.bytes+0x630,target,12);
 late_put(player.view.bytes+0x548,0x00330064);late_put(player.view.bytes+0x574,2);late_put(player.view.bytes+0x15f4,32);
 gh_scene_nearcheck nav={0};gh_scene_at_manager at={0};gh_bundle_entry pfd;
 int pf=gh_bundle_find(&bundle,"PFD",0,&pfd);int nb=gh_scene_nearcheck_bind_0031c1d0(&nav,pf?NULL:&pfd);int ab=gh_scene_at_initialize_units_002c0f90(&at,&bundle,heap,(uint16_t)room_id,1);fprintf(stderr,"Room deps PFD%d nav%d AT%d pc%X\n",pf,nb,ab,at.frontier);C(!nb&&!ab);
 gh_game_pl_camera pl={0};gh_game_camera*prior=init->active_camera;C(!gh_game_camera_construct_pl_00139bc8(&pl,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=pl.identity;
 memcpy(pl.fields+0x200,actor->view.alias_f0,12);memcpy(pl.fields+0x210,target,12);gh_object_opacity_environment opacity={init,&pl,&player.view,1};
 gh_cloth_templates templates={0};gh_cloth_runtime_globals globals={0};gh_player_shared_vector pivot={0};
 C(!gh_cloth_templates_from_elf(&templates,elf,elf_bytes)&&!gh_cloth_templates_initialize_00100fb8(&templates,1,0xffff)&&!gh_cloth_runtime_from_elf(&globals,elf,elf_bytes)&&!gh_cloth_runtime_initialize_00107de0(&globals,1,0xffff)&&!gh_player_shared_vector_from_elf(&pivot,elf,elf_bytes));
 const gh_cloth_step_bindings cloth={.templates=&templates,.globals=&globals,.random=&init->random,.actors=&actors,.matrix_policy=GH_STATIC_BINARY32_REFERENCE,.random_policy=GH_FRAME_CHOP_REFERENCE};
 const gh_room_vector*weapons;C(!gh_room_registry_view(&pools,0x754c58,&weapons)&&weapons->count==1);
 gh_player_target_bindings target_bind={.pools=&pools,.actors=&actors,.player=&player.view,.resolve=late_target_resolve,.context=&native_enemy.entry,.elf=elf,.elf_bytes=elf_bytes,.init=init};
 gh_effects_frame_globals effect_globals={0};C(!gh_effects_frame_globals_from_elf(&effect_globals,elf,elf_bytes));
 gh_game_scene_aux effect_profile={0};uint32_t effect_clock=0;gh_game_effects_frame effect_frame={0};unsigned part_births=0;
 gh_effects_frame_bindings frame_bind={.storage=fx.storage,.work=&work,.init=init,.current_player=&player.view,.globals=&effect_globals,.profile=&effect_profile,.clock=late_clock,.clock_context=&effect_clock,.atan_coeff=camera.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.camera=&pl,.actors=&actors};
 late_death_fx_bindings=&frame_bind;late_parts_seen=0;late_part_esp_visits=0;fx.atan_coeff=camera.atan_coeff;unsigned retry_proved=room_id==0x406;unsigned returned=0,boundary=0,chosen_idle=0,walks=0,walk_return=0,sidesteps=0,side_returns=0;const unsigned cues_before=direct_cues;
 if (room_id == 0x806) {
   gh_actor_motion *m = &native_enemy.motion.motion;
   const gh_game_mt before_guard = init->random;
   C(gh_em56_counter70_resource(&m->b));
   const uint8_t original_side = p[0x17c3];
   for (uint8_t side = 0; side < 2; ++side) {
     const uint16_t flags = (uint16_t)(side * 2);
     p[0x17c3] = side;
     /* 25E8 is the sequence of 25E4. Its next word starts another motion. */
     late_put(p + 0x2f4, 0x10700u);
     C(gh_em56_walk_wait_parameters(&m->b, late_word(em + 0x25e4), late_word(em + 0x25e8), 0, 10, flags));
     C(!gh_em56_walk_wait_parameters(&m->b, late_word(em + 0x25e8), late_word(em + 0x25ec), 0, 10, flags));
     const unsigned wait_rows[] = {0x2afc, 0x2b04, 0x2be4};
     for (unsigned i = 0; i < 3; i++) {
       const unsigned row = wait_rows[i];
       const unsigned mo = late_word(em + row), sq = late_word(em + row + 4);
       late_put(p + 0x2f4, 0x6b00u);
       C(gh_em56_walk_wait_parameters(&m->b, mo, sq, 0, 10, flags) == (i < 2));
       late_put(p + 0x2f4, 0x6c00u);
       C(gh_em56_walk_wait_parameters(&m->b, mo, sq, 0, 10, flags));
       C(!gh_em56_walk_wait_parameters(&m->b, mo, sq, 0, 10, flags ^ 2u));
     }
     for (unsigned variant = 0; variant < 2; variant++) {
       for (unsigned phase = 0; phase <= 2; phase += 2) {
         const unsigned row = phase ? 0x2bb8 : 0x2ba8, blend = phase ? 10 : 3;
         const uint32_t mo = late_word(em + row), sq = late_word(em + row + 4);
         late_put(p + 0x2f4, (variant << 24) | (phase << 16) | 0x6900u);
         C(gh_em56_guard_parameters(&m->b, mo, sq, 0, blend, flags));
         C(!gh_em56_guard_parameters(&m->b, mo, sq, 0, phase ? 3 : 10, flags));
         C(!gh_em56_guard_parameters(&m->b, mo, sq, 0, blend, flags ^ 2u));
         C(!gh_em56_guard_parameters(&m->b, mo, sq, 0x40000000u, blend, flags));
         C(!gh_em56_guard_parameters(&m->b, mo, late_word(em + (phase ? 0x2bac : 0x2bbc)), 0, blend,
                                     flags));
         gh_actor_motion_call guard = {0};
         C(!gh_actor_motion_call_open_parameters_002a8578(&guard, m, &m->b, mo, sq, 0, blend, flags, 1));
         C(!gh_actor_motion_call_step_002a8578(&guard));
         C(gh_actor_motion_matches_enemy_call(&native_enemy.entry, m, flags, 1, 0));
         C(m->motion.offset == mo && m->sequence_offset == sq && m->blend_frames == blend &&
           m->flags == flags);
         ++p[0x2f6];
         C(!gh_em56_guard_parameters(&m->b, mo, sq, 0, blend, flags));
       }
     }
   }
   p[0x17c3] = original_side;
   /* The Take consumes the released attack C1. Exercise both 17
    * swings, its short thrust and the first 16 follow-up. */
   static const struct {
     unsigned row, mode, phase, sample, mask;
   } clips[] = {{0x2670, 0x1700, 1, 12, 0x40},
                {0x2a30, 0x1700, 1, 11, 0xd04},
                {0x2a3c, 0x1700, 1, 24, 0xd04},
                {0x2a50, 0x1600, 9, 12, 0x9c1}};
   const unsigned saved_status = late_word(p + 0x16d4);
   for (unsigned i = 0; i < sizeof(clips) / sizeof(clips[0]); i++) {
     const unsigned row = clips[i].row;
     const uint32_t mo = late_word(em + row), sq = late_word(em + row + 4);
     const unsigned flags = 2u * original_side;
     late_put(p + 0x16d4, 0x08001000u);
     late_put(p + 0x2f4, clips[i].mode | ((clips[i].phase - 1u) << 16));
     gh_actor_motion_call attack = {0};
     gh_actor_motion_bindings next = m->b;
     next.effect = release_effect;
     next.context = &fx.storage;
     C(!gh_actor_motion_call_open_parameters_002a8578(&attack, m, &next, mo, sq, 0, 3, flags, 1));
     C(!gh_actor_motion_call_step_002a8578(&attack));
     p[0x2f6] = (uint8_t)clips[i].phase;
     m->sequence_time = (float)clips[i].sample;
     m->sequence_window = 1.0f;
     memcpy(p + 0x41c, &m->sequence_time, 4);
     p[0x3ac] = (uint8_t)clips[i].mask;
     p[0x3ad] = (uint8_t)(clips[i].mask >> 8);
     C(gh_em56_attack_take_row(m) == row && gh_em56_attack_take_active(m));
     C(!!gh_em56_raised_swing(m) == !!(clips[i].mask & 4u));
     p[0x3ac] ^= 1;
     C(!gh_em56_attack_take_row(m));
     p[0x3ac] ^= 1;
     p[0x2f6] = 6;
     C(!gh_em56_attack_take_active(m));
     p[0x3ac] = p[0x3ad] = 0;
   }
   late_put(p + 0x16d4, saved_status);
   C(!memcmp(&before_guard, &init->random, sizeof(before_guard)));
   check_em56_native_death_receipts(&native_enemy,&fx.storage);
   check_em56_native_sidestep_mirrors(&native_enemy,&player,&fx,&nav,&at,&bundle,&opacity,&room,&cloth,&pivot);
   C(!memcmp(&before_guard,&init->random,sizeof(before_guard)));
   goto late_choice_cleanup;
 }
 if (r406_pair17_case) {
#include "r406_pair17_fixture.inc"
   goto late_choice_cleanup;
 }
 if(r806_melee_case){
 #include "r806_melee_fixture.inc"
 goto late_choice_cleanup;
 }
 for(unsigned frame=0;frame<600;frame++){
  gh_enemy202_move move={0};C(!gh_enemy202_move_bind_targets(&move,&target_bind)&&!gh_enemy202_move_bind_impact(&move,&fx)&&!gh_enemy202_move_bind_navigation(&move,&nav)&&!gh_enemy202_move_bind_scene_jump(&move,&at,&bundle)&&!gh_enemy202_move_bind_opacity(&move,&opacity)&&!gh_enemy202_move_bind_room_state(&move,&room)&&!gh_enemy204_move_bind_springs(&move,&cloth,&pivot)&&!gh_enemy202_move_bind_player_aux_698(&move,NULL));
  late_put((uint8_t*)&work+0x210,frame+1);
  const unsigned old_state=late_word(p+0x2f4)&0xffffu;

  /* This fixture measures the idle, approach and sidestep handoff.
   * The next 21A538 now consumes its own MT draw and spawns BC effects.
   * Stop on natural selection before adding those to the sidestep counts. */
  if (room_id == 0x602 && old_state == 0x1500) {
    C(!p[0x2f6] && !p[0x2f7] && !native_enemy.entry.reaction_move && sidesteps && side_returns);
    break;
  }
  if(old_state==0x600&&walks>=40){float close[4];memcpy(close,actor->view.alias_f0,16);float facing;memcpy(&facing,p+0x104,4);close[0]+=.1f*sinf(facing);close[2]+=.1f*cosf(facing);memcpy(player.view.alias_f0,close,16);memcpy(player.view.bytes+0x630,close,12);}

  if(old_state==0x600&&!p[0x2f6]){
   gh_enemy_actor*a=&native_enemy;gh_enemy_request request=a->entry.request;gh_object_view resource=a->entry.resource;gh_actor_motion motion=a->motion.motion;
   uint8_t*raw=malloc(a->entry.object.view.size);C(raw);memcpy(raw,p,a->entry.object.view.size);const gh_game_mt random=init->random;const size_t used=gh_heap_used(heap);
   for(unsigned bad=0;bad<7;bad++){
    if(!bad)a->entry.request.flags^=1;if(bad==1)a->entry.resource.source.generation++;if(bad==2)a->motion.motion.original_call.candidate_offset++;
    if(bad==3)a->motion.motion.original_call.release_previous=0;if(bad==4)late_put(p+0x118,0x3f99999a);if(bad==5)p[0x2f7]=1;if(bad==6)late_put(p+0x6ec,1);
    gh_enemy202_move denied={0};gh_actor_motion_status rejected=gh_enemy202_move_00208be0(&denied,a,&player.view,elf,elf_bytes);
    C(rejected&&!denied.original_returned&&!memcmp(&random,&init->random,sizeof(random))&&gh_heap_used(heap)==used);
    a->entry.request=request;a->entry.resource=resource;a->motion.motion=motion;memcpy(p,raw,a->entry.object.view.size);
   }
   free(raw);
  }

  const int first_side=old_state==0x900&&!p[0x2f6];
  if(first_side&&room_id==0x602){
   gh_game_mt before=init->random;gh_enemy_actor*a=&native_enemy;const gh_enemy_actor saved_actor=*a;
   gh_game_init_state*saved_init=malloc(sizeof(*init));uint8_t*saved_raw=malloc(a->entry.object.view.size);C(saved_init&&saved_raw);*saved_init=*init;memcpy(saved_raw,p,a->entry.object.view.size);const size_t saved_heap=gh_heap_used(heap);
   for(unsigned bad=0;bad<2;bad++){
    if(!bad)a->entry.resource.source.generation++;else late_put(p+0x6ec,1);
    gh_enemy202_move denied={0};C(gh_enemy202_move_00208be0(&denied,a,&player.view,elf,elf_bytes)&&!denied.original_returned&&!memcmp(&before,&init->random,sizeof(before)));
    C(gh_heap_used(heap)==saved_heap);*a=saved_actor;*init=*saved_init;memcpy(p,saved_raw,a->entry.object.view.size);
   }
   free(saved_init);free(saved_raw);
  }
  const int first_walk=old_state==0x600&&!p[0x2f6];if(!retry_proved)move.impact_bindings=(gh_effect_create_bindings){0};gh_game_mt timer_random=init->random;uint32_t timer_draw=0;
  const size_t walk_row=room_id==0x406?(late_word(p+0x16d4)&0x04000000u?0x25f4:0x25ec):room_id==0x504?0x3050:0x3274;
  if(first_walk)C(!gh_game_mt_next_0030f348(&timer_random,&timer_draw));
  gh_actor_motion_status moved=gh_enemy202_move_00208be0(&move,&native_enemy,&player.view,elf,elf_bytes);
  if(moved&&!retry_proved&&p[0x3ae]){
   C(move.frontier==0x306900&&!move.death_effect_cursor&&!late_word(emit+0x26000));
   const gh_game_mt held_random=init->random;const uint32_t sample=late_word(p+0x430);uint8_t queue[12];memcpy(queue,p+0x3b0,12);
   for(unsigned retry=0;retry<2;retry++)C(gh_enemy202_move_00208be0(&move,&native_enemy,&player.view,elf,elf_bytes)&&move.frontier==0x306900&&!move.death_effect_cursor&&!memcmp(&held_random,&init->random,sizeof(held_random))&&late_word(p+0x430)==sample&&!memcmp(queue,p+0x3b0,12));
   C(!gh_enemy202_move_bind_impact(&move,&fx));retry_proved=1;
   moved=gh_enemy202_move_00208be0(&move,&native_enemy,&player.view,elf,elf_bytes);
  }
  if(moved&&move.frontier==0x2cbf78&&move.reaction_sound.model){
   const gh_motion_sound_request held=move.reaction_sound;
   moved=gh_enemy202_move_00208be0(&move,&native_enemy,&player.view,elf,elf_bytes);
   C(!moved&&!pause_pending&&!memcmp(&held,&move.reaction_sound,sizeof(held))&&!native_enemy.entry.reaction_move);
  }

  if(!moved)late_fx_step(&effect_frame,&frame_bind,&part_births);
  if(first_side&&!moved&&room_id==0x602){check_late_take(&native_enemy,&player);}
  if(first_side){const gh_actor_motion*m=&native_enemy.motion.motion;C(!moved&&m->motion.offset==late_word(native_enemy.entry.resource.bytes+0x326c)&&m->sequence_offset==late_word(native_enemy.entry.resource.bytes+0x3270)&&m->original_call.complete&&m->original_call.release_previous&&!m->original_call.start_frame_bits&&m->original_call.blend_frames==10&&!m->original_call.flags&&late_word(p+0x600)==0x42b40000&&late_word(p+0x604)==0x42b40000);}
  if(old_state==0x900&&!moved){sidesteps++;if((late_word(p+0x2f4)&0xffffu)!=0x900)side_returns++;}
  if(first_walk){const gh_actor_motion*m=&native_enemy.motion.motion;C(m->bound&&m->complete&&m->original_call.complete&&m->original_call.release_previous&&!m->original_call.start_frame_bits&&m->original_call.blend_frames==10&&!m->original_call.flags&&m->motion.offset==late_word(native_enemy.entry.resource.bytes+walk_row)&&m->sequence_offset==late_word(native_enemy.entry.resource.bytes+walk_row+4)&&late_word(p+0x5f4)==120+timer_draw%60u);}
  if(move.pending_ai_pc==0x211c08&&!moved&&!chosen_idle){chosen_idle++;C(late_word(p+0x2f4)==0x600&&!native_enemy.entry.reaction_move);}
  if(old_state==0x600&&!moved){walks++;if((late_word(p+0x2f4)&0xffffu)!=0x600){walk_return=1;returned++;if(room_id==0x406)break;continue;}}
  if(moved){
   boundary=move.frontier;fprintf(stderr,"STOP ai%X sub%u phase%u state%X row%zx\n",move.pending_ai_pc,move.substate67_stage,p[0x2f6],late_word(p+0x2f4),(size_t)move.reaction_resource_offset);C(boundary!=0x262aa8&&boundary!=0x213710);

   break;
  }
  C(move.original_returned);returned++;
 }
 fprintf(stderr,"WALK R%X moves%u return%u boundary%X state%X\n",room_id,walks,walk_return,boundary,late_word(p+0x2f4));C(returned&&walks>=1&&chosen_idle==1);if(room_id==0x406)C(walk_return&&!boundary&&late_word(p+0x2f4)==0x2300&&late_word(p+0x16e0)==450);if(room_id==0x602)C(walks>4&&boundary!=0x14fb48);if(room_id==0x504)C(walks>10&&boundary!=0x14fb48);if(room_id==0x406)C(direct_cues>cues_before);
 gh_display_state display={0};C(!gh_display_state_from_elf(&display,elf,elf_bytes)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));
 frame_bind.display=&display;r406_esp_visits=0;
 const uint32_t retire_flags=late_word(p+0x250);const uint8_t slot_flag=init->enemies[native_enemy.entry.slot*20+16];
 #include "r406_ranged_fixture.inc"
 if (room_id == 0x602) {
   C(sidesteps && side_returns && !boundary && late_word(p + 0x2f4) == 0x1500);
   fprintf(stderr, "SIDESTEP R602 completeMoves%u naturalReturns%u selected 1500\n", sidesteps,
           side_returns);
 }
#include "r406_projectile_fixture.inc"
 if(room_id!=0x406){C(retry_proved&&part_births==(room_id==0x602?2u:4u)&&late_part_esp_visits);C(late_parts_seen==((UINT64_C(1)<<25)|(UINT64_C(1)<<(room_id==0x602?35:21))));}
 for(unsigned drain=0;drain<(room_id==0x406?600u:180u);drain++)late_fx_step(&effect_frame,&frame_bind,&part_births);
 for(unsigned mask=0;mask<8;mask++)C(!late_word(emit+0x26000+mask*4));for(unsigned mask=0;mask<32;mask++)C(!late_word(esp+0x100000+mask*4));
 #include "r602_idle3274_melee_handoff_fixture.inc"
 /* Exercise 235D48 on its real 33C0 animation. The original distance
  * uses part 4, the vertical test uses the root. Only the input target
  * and the initial action are selected here. */
 if (room_id == 0x602) {
   gh_actor_motion *clip = &native_enemy.motion.motion;
   const gh_actor_motion_bindings old_bindings = clip->b;
   em56_death_release_probe release_probe = {(gh_effect_release_bindings *)&fx.storage, 0, 0};
   clip->b.effect = em56_death_release_retry;
   clip->b.context = &release_probe;
   gh_actor_motion_call bind = {0};
   late_put(p + 0x2f4, 0x4b00);
   C(!gh_actor_motion_call_open_parameters_002a8578(&bind, clip, &clip->b,
                                                    late_word(clip->b.resource + 0x33c0),
                                                    late_word(clip->b.resource + 0x33c4), 0, 10, 0, 1));
   C(!gh_actor_motion_call_step_002a8578(&bind) && bind.complete);
   clip->b.effect = old_bindings.effect;
   clip->b.context = old_bindings.context;
   late_put(p + 0x2f4, 0x14b00);
   int finished = 0;
   C(!gh_actor_motion_step_00157c18(clip, 1, GH_STATIC_BINARY32_REFERENCE, &finished, &pc) && !finished &&
     (late_word(p + 0x3ac) & 0x10u));
   const gh_actor_part *part;
   C(!gh_actor_model_part_at(clip->b.model, 4, &part) && part->alias_f0);
   float from[3];
   memcpy(from, part->alias_f0, 12);
   memcpy(from + 1, actor->view.alias_f0 + 4, 4);
   from[2] -= 1;
   memcpy(player.view.alias_f0, from, 12);
   late_put(player.view.bytes + 0x104, 0);
   gh_game_action_buttons buttons = {0};
   gh_game_action_buttons_reset_001f72c0(&buttons);
   gh_enemy202_move tail = {
       .stage = 10, .pending_ai_pc = 0x234d30, .substate67_stage = 180, .grab_buttons = &buttons};
   const gh_game_mt saved_random = init->random;
   const int result = gh_enemy202_move_00208be0(&tail, &native_enemy, &player.view, elf, elf_bytes);
   const gh_action_prompt *offer = &buttons.entries[0];
   if (!offer->flags)
     fprintf(stderr, "part4 offer result%d pc%X stage%u gate %u player %X %X %X %X %X manager %X %X\n",
             result, tail.frontier, tail.substate67_stage, p[0x2b4], late_word(player.view.bytes + 0x548),
             late_word(player.view.bytes + 0x54c), late_word(player.view.bytes + 0x6a0),
             late_word(player.view.bytes + 0x15f4), late_word(p + 0x3ac), late_word(init->enemies + 0x514),
             init->enemies[0x53c]);
   C(offer->callback_id10 == 0x2dc420 && offer->callback_argument == p && offer->life == 33 &&
     offer->priority == 11 && (offer->flags & 1u) &&
     !memcmp(&saved_random, &init->random, sizeof(saved_random)));
   pressed_grab press = {.enemy = &native_enemy.entry};
   gh_action_step_bindings dispatch = {.work = &work,
                                       .init = init,
                                       .cockpit = cockpit,
                                       .buttons = &buttons,
                                       .current_player = &player.view,
                                       .auxiliary_binding_known = 1,
                                       .callback = press_grab,
                                       .context = &press};
   uint8_t *pl = player.view.bytes;
   uint8_t *input = (uint8_t *)&work + 0x1a4;
   const uint32_t saved_button = late_word(input), before = late_word(p + 0x2f4);
   const uint32_t old_state = late_word(pl + 0x2f4), old_gate = late_word(pl + 0x15f4);
   const uint32_t old_cd = late_word(pl + 0x54c), count = late_word(init->enemies + 0x514);
   const gh_action_actor_ref ref = buttons.actor_refs[0];
   C(ref.handle && ref.handle == native_enemy.entry.handle && ref.callback == 0x2dc420);
   late_put(pl + 0x15f4, old_gate | 0x100u);
   late_put(input, 8);
   C(!gh_action_button_frame_begin(&press.frame));
   /* A stale resource must fail before any write, even with the original argument. */
   ++buttons.actor_refs[0].generation;
   C(gh_action_button_step_001f7360(&press.frame, &dispatch) == GH_ACTION_STEP_UNSUPPORTED &&
     press.frame.stage == 3 && press.frame.pressed && !press.calls && !press.captor &&
     late_word(p + 0x2f4) == before && late_word(pl + 0x2f4) == old_state);
   buttons.actor_refs[0] = ref;
   C(gh_action_button_step_001f7360(&press.frame, &dispatch) == GH_ACTION_STEP_UNSUPPORTED &&
     !press.calls && !press.captor);
   /* Restoring the slot cannot substitute a different offer in a latched frame.
    * Start another frame to check the manager against the original live offer. */
   press.frame = (gh_action_button_frame){0};
   C(!gh_action_button_frame_begin(&press.frame));
   late_put(init->enemies + 0x514, 1);
   C(!gh_action_button_step_001f7360(&press.frame, &dispatch) && press.frame.complete &&
     press.frame.pressed && !press.calls && !press.captor && !buttons.actor_refs[0].handle &&
     late_word(p + 0x2f4) == before && late_word(pl + 0x2f4) == old_state);
   late_put(init->enemies + 0x514, count);
   int emitted;
   unsigned index;
   const gh_action_set_request request = {
       .priority = 11, .life = 33, .callback_id = ref.callback, .argument = p};
   C(!gh_action_button_set_001f7858(&buttons, &request, &emitted, &index, &pc) && emitted && !index);
   buttons.actor_refs[index] = ref;
   C(!gh_action_button_frame_begin(&press.frame));
   C(gh_action_button_step_001f7360(&press.frame, &dispatch) == GH_ACTION_STEP_UNSUPPORTED &&
     press.frame.frontier == 0x126770 && press.frame.grab_pending && press.calls == 1 && !press.captor &&
     late_word(pl + 0x2f4) == 0x1e01 && late_word(p + 0x2f4) == 0x25d00 && !init->enemies[0x53c] &&
     late_word(init->enemies + 0x514) == count);
   late_put(input, 0);
   ++buttons.actor_refs[0].handle;
   C(gh_action_button_step_001f7360(&press.frame, &dispatch) == GH_ACTION_STEP_UNSUPPORTED &&
     press.calls == 1 && !press.captor);
   buttons.actor_refs[0] = ref;
   C(!gh_action_button_step_001f7360(&press.frame, &dispatch) && press.frame.complete &&
     !press.frame.grab_pending && press.calls == 2 && press.captor == ref.handle &&
     late_word(pl + 0x54c) == 0x40a00000 && init->enemies[0x53c] == 2 &&
     late_word(init->enemies + 0x514) == 2 && !buttons.actor_refs[0].handle &&
     !memcmp(&saved_random, &init->random, sizeof(saved_random)));
   late_put(input, saved_button);
   late_put(p + 0x2f4, before);
   late_put(pl + 0x2f4, old_state);
   late_put(pl + 0x15f4, old_gate);
   late_put(pl + 0x54c, old_cd);
   late_put(init->enemies + 0x514, count);
   init->enemies[0x53c] = 0;
 }
 /* Same real R602 EntryEm and acquired DAT as the part-four offer.
 * Exercise both player borrow directories without a second enemy factory. */
 if (room_id == 0x602) {
   const gh_object_view *r = &native_enemy.entry.resource;
   const size_t pl_bytes = player.view.size;
   uint8_t *saved_pl = malloc(pl_bytes);
   C(saved_pl && r->file_extent >= 0x33ec);
   memcpy(saved_pl, player.view.bytes, pl_bytes);
   const gh_game_mt rng = init->random;
   gh_actor_model pl_model = {0};
   pl_model.root = player.view;
   pl_model.work = &work;
   pl_model.native_identity = &pl_model;
   gh_actor_motion_bindings pair = {.model = &pl_model,
                                    .work = &work,
                                    .resource = r->bytes,
                                    .resource_bytes = r->size,
                                    .borrowed_resource_owner = &native_enemy.entry.initialize.model.model,
                                    .borrowed_resource_entry = &native_enemy.entry,
                                    .borrowed_resource_pools = native_enemy.entry.b.pools,
                                    .borrowed_resource_handle = native_enemy.entry.handle};
   for (unsigned selector = 0x1d; selector <= 0x1e; ++selector) {
     const unsigned row = selector == 0x1d ? 0x33dc : 0x33e4;
     const uint32_t mot = late_word(r->bytes + row), seq = late_word(r->bytes + row + 4);
     for (unsigned phase = 0; phase < 2; ++phase) {
       late_put(player.view.bytes + 0x2f4, 1u | (selector << 8) | (phase << 16));
       C(gh_r602_em64_player1d_parameters(&pair, mot, seq, 0, 0, 0));
       C(gh_actor_motion_parameters_supported(&pair, mot, seq, 0, 0, 0));
       C(!gh_r602_em64_player1d_parameters(&pair, mot, seq, 1, 0, 0));
       C(!gh_r602_em64_player1d_parameters(&pair, mot, seq, 0, 1, 0));
       C(!gh_r602_em64_player1d_parameters(&pair, mot, seq, 0, 0, 2));
       C(!gh_r602_em64_player1d_parameters(
           &pair, mot, late_word(r->bytes + (selector == 0x1d ? 0x33e8 : 0x33e0)), 0, 0, 0));
       const uint32_t handle = pair.borrowed_resource_handle;
       pair.borrowed_resource_handle ^= 1;
       C(!gh_r602_em64_player1d_parameters(&pair, mot, seq, 0, 0, 0));
       pair.borrowed_resource_handle = handle;
       pair.borrowed_resource_snapshot_known = 1;
       C(!gh_r602_em64_player1d_parameters(&pair, mot, seq, 0, 0, 0));
       pair.borrowed_resource_snapshot_known = 0;
       player.view.bytes[0x2f7] = 1;
       C(!gh_r602_em64_player1d_parameters(&pair, mot, seq, 0, 0, 0));
       player.view.bytes[0x2f7] = 0;
     }
   }
   C(!memcmp(&rng, &init->random, sizeof(rng)));
   memcpy(player.view.bytes, saved_pl, pl_bytes);
   free(saved_pl);
 }
#include "r504_em60_6b_fx_fixture.inc"
 if(room_id==0x406&&!r406_ranged_case&&native_enemy.bound){native_enemy.entry.published=1;init->enemy_actors[native_enemy.entry.slot]=&native_enemy.entry.object;init->enemies[native_enemy.entry.slot*20+16]=slot_flag;late_put(p+0x250,retire_flags);}
 if(room_id==0x406)C(r406_esp_visits);
late_choice_cleanup:
 fprintf(stderr,"PART R%X births%u native drain%u passed espVisits%u\n",room_id,part_births,room_id==0x406?600:180,room_id==0x406?r406_esp_visits:late_part_esp_visits);
 init->active_camera=prior;C(!gh_scene_at_units_release(&at));gh_scene_nearcheck_release(&nav);
 C((!native_enemy.bound||!gh_enemy_actor_shutdown_native(&native_enemy))&&!gh_game_title_player_release(&player));
 C(!gh_scene_actors_reset_0012e800(&actors)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs)&&!gh_game_cockpit_destroy(cockpit));
 gh_id_runtime_destroy(id_runtime);free(ids);gh_game_objects_destroy(objects);gh_game_objects_destroy(global);free(init);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(language);free(em);free(rd);free(core);free(esp);free(emit);free(effects);
 fprintf(stderr,"PASS R%X nativeEntry-to-idle chooser returned%u boundary%X heap0\n",room_id,returned,boundary);
}
static gh_actor_motion_status release_effect(void *context,const gh_title_player_view *actor,int32_t kind,uint32_t mode,uint32_t *pc){unsigned slot;return gh_game_effect_release_00306200(context,actor,kind,mode,pc,&slot)?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_OK;}
#include "game_enemy_em60_sequence_fx.h"
static gh_actor_motion_status combo_offer(void *context, const gh_enemy_actor *enemy, unsigned argument,
                                          uint32_t *pc)
{
  unsigned *offers = context;
  C(argument == 11 && gh_enemy_grab_active_offer(enemy, argument) && !gh_enemy_grab_active_offer(enemy, 3));
  C(late_word(enemy->entry.object.view.bytes + 0x2f4) == 0x51600u);
  *pc = ++*offers == 1 ? 0x129718 : 0;
  return *pc ? GH_ACTOR_MOTION_CALLEE : GH_ACTOR_MOTION_OK;
}

static void check_260(gh_disc *disc,const uint8_t *elf,size_t elf_bytes,int check_attack)
{
 const unsigned room_id=0x504,kind=0x260;
 unsigned offers = 0, combo_effects = 0;
 gh_display_state display = {0};
 C(!gh_display_state_from_elf(&display, elf, elf_bytes) &&
   !gh_display_static_initialize_002a48a8(&display, 1, 0xffff));
 char path[40];snprintf(path,sizeof(path),"st%u/r%03x.dat",room_id>>8,room_id);size_t rn,en,ln;uint8_t *rd=load(disc,path,&rn);
 snprintf(path,sizeof(path),"em/em%02x.dat",kind-0x200);uint8_t *em=load(disc,path,&en),*language=load(disc,"etc/core_usa.bin",&ln);
 gh_bundle bundle,lang;gh_bundle_entry ems,idd;C(!gh_bundle_open(rd,rn,&bundle)&&!gh_bundle_find(&bundle,"EMS",0,&ems));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(64*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,heap));
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);uint32_t cold_pc=0;C(!gh_hitarea_objects_construct_001fde00(init,&cold_pc));uint8_t save_data[GH_CORE_SAVE_BYTES]={0},scenario=0,serial=0,stop=0,state=0;float rate=1;
 gh_core_save_view save={save_data,sizeof(save_data)};gh_boot_work work={.room=(uint16_t)room_id,.phase569=2,.canonical_rate574=1};
 C(!gh_core_save_system_init(save)&&!gh_game_init_002a5b18(init,&work,&state,&rate,save));late_put((uint8_t*)&work+0x5e4,0x20000000);work.canonical_rate574=1;
 gh_game_prepare prepare={0};gh_room_state room={0};gh_em_scene_placements placements={.stop_flag=&stop};int loaded=0;
 C(!gh_game_prepare_002a5d40(&prepare,save,(uint16_t)room_id,&state)&&!gh_room_state_select_002bebc8(&prepare,(uint16_t)room_id,0,&room)&&
  !gh_em_scene_load_native_00294b98(&placements,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 gh_enemy_request request={0};int spawn=0;int16_t hp=0;uint32_t pc=0;
 C(!gh_enemy_request_from_room_00294ca0(&room,1,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&request,&spawn,&hp,&pc)&&spawn&&request.object_kind==kind&&gh_enemy_is_cem00_placement(&request,(uint16_t)room_id));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*objects;int added=0;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&!gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
 C(!gh_game_objects_add_pinned_001fece0(objects,kind,em,en,&added)&&added&&!gh_game_objects_set_file_extent(objects,kind,em,en));
 gh_id_state *ids=calloc(1,sizeof(*ids));gh_id_runtime *id_runtime=NULL;gh_game_cockpit *cockpit=NULL;
 C(ids&&!gh_bundle_open(language,ln,&lang)&&!gh_id_find_language_data(&lang,&idd)&&!gh_id_system_init_002acc70(ids,&idd)&&!gh_id_runtime_create(ids,1,&id_runtime)&&!gh_id_runtime_set_path_policy(id_runtime,GH_ID_PATH_REFERENCE_NEAREST)&&!gh_game_cockpit_create(id_runtime,ids,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save));
 uint32_t fog=0;gh_enemy_entry_bindings b={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE,.boot_elf=elf,.boot_elf_bytes=elf_bytes};
 size_t cn;uint8_t *core=load(disc,"etc/core.dat",&cn);gh_game_effects *effects=calloc(1,sizeof(*effects));
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&bundle));b.effects=effects;
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 gh_effect_create_bindings fx={.storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects},.work=&work,.random=&init->random};
 gh_game_scene_tables actors={0};gh_game_math_globals math={0};gh_camera_envelope camera={0};gh_enemy_node_names names={0};
 C(!gh_scene_actors_0012e670(&actors,&bundle)&&!gh_game_math_globals_from_elf(&math,elf,elf_bytes)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff)&&!gh_game_camera_envelope_from_elf(&camera,elf,elf_bytes,&pc)&&!gh_enemy_node_names_from_elf(&names,elf,elf_bytes));
 gh_collision_pairs pairs={0};gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));gh_collision_scroll_mutation scroll={0};
 gh_enemy_actor_bindings bindings={.entry=b,.cockpit=cockpit,.ik=&ik,.canonical_rate=&work.canonical_rate574,.spawn_effect=&fx,.numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
  .actors=&actors,.atan_coeff=camera.atan_coeff,.solids=&solids,.default_heap=heap,.node_names=&names,.shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE},.weapon_scroll=&scroll};

 size_t aux_n;uint8_t *aux=load(disc,"em/em20.dat",&aux_n);C(!gh_game_objects_add_pinned_001fece0(objects,0x220,aux,aux_n,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x220,aux,aux_n));
 size_t aux23_n;uint8_t *aux23=load(disc,"em/em23.dat",&aux23_n);C(!gh_game_objects_add_pinned_001fece0(objects,0x223,aux23,aux23_n,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x223,aux23,aux23_n));
 gh_frame_random frame_random={0};C(!gh_frame_seed_0031ceb8(&frame_random,&init->random,GH_FRAME_CHOP_REFERENCE));
 gh_enemy_ems_bindings eb={.actor=bindings};gh_em_resource_bindings rb={.em=&placements,.room=&room,.room_objects=objects,.work=&work,.scenario14=&scenario,.frame_random=&frame_random,.save=save,.elf=elf,.elf_bytes=elf_bytes};
 gh_em_resource_prefix prefix={0};gh_enemy_ems *owner=NULL;int detail=0;C(gh_em_resources_00294ca0(&prefix,&rb)==GH_PLACE_UNSUPPORTED&&prefix.prefix_complete);
 gh_scene_placement_status placed=gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail);if(placed)fprintf(stderr,"EM50 first status%u pc%X detail%d\n",placed,pc,detail);C(!placed&&owner&&prefix.stage==9);
 gh_game_title_player *em50=NULL;C(!gh_enemy_manager_get_00290868(init,1,&em50)&&em50);uint32_t handle50;C(!gh_enemy_ems_handle_for_actor(owner,em50,&handle50));
 gh_game_title_player player={0};int present;C(!gh_game_player_construct_00312f00(&player,&pools,&work,&present)&&present);
 gh_enemy_ems_live late_live50;C(!gh_enemy_ems_live_at(owner,handle50,&late_live50)&&late_live50.enemy202);
 float em50_near[4];memcpy(em50_near,em50->view.alias_f0,16);em50_near[0]+=.5f;memcpy(player.view.alias_f0,em50_near,16);memcpy(player.view.bytes+0x630,em50_near,12);
 gh_enemy202_move em50_first={0};gh_actor_motion_status em50_step=gh_enemy202_move_00208be0(&em50_first,late_live50.enemy202,&player.view,elf,elf_bytes);
 fprintf(stderr,"EM50 first nativeMove %u pc%X state%X row%zx\n",em50_step,em50_first.frontier,late_word(em50->view.bytes+0x2f4),late_live50.enemy202->motion.motion.motion.offset);
 check_late_take(late_live50.enemy202,&player);
 gh_audio_registry *audio;gh_audio_output *output;gh_se_voice_engine *voices;gh_se_mix mix;int32_t native;
 C(!gh_audio_registry_create(&audio)&&!gh_audio_startup_load(audio,disc)&&!gh_audio_output_create(&output,&native)&&!gh_audio_output_set_gain(output,0)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(audio,output,&mix,&voices));
 gh_enemy_manager_remove removal={0};int removed=0;C(!gh_enemy_ems_remove_00290770(owner,&removal,handle50,voices,&removed,&pc)&&removed&&!init->enemy_top);
 gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&actors,heap));gh_scene_meshes empty_meshes={.pools=&pools,.heap=heap};
 gh_effect_release_bindings storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects};gh_room_death_bindings retirement={.scroll_meshes=&empty_meshes,.hitarea=init,.pairs=&pairs,.dynamic=&dynamic,.effects=effects,.voices=voices,.enemies=owner,.enemy={.effects=effects,.dynamic=&dynamic,.release_effect=release_effect,.effect_context=&storage,.voices=voices}};
 gh_room_death_dispatch death={0};const gh_room_vector *primary;unsigned visits=0;
 for(;visits<8;visits++){gh_room_pool_status s=gh_room_death_dispatch_0030f8b0(&death,&retirement);if(s)fprintf(stderr,"EM50 retire%d pc%X\n",s,death.frontier);C(!s&&!gh_room_registry_view(&pools,0x754c30,&primary));if(!primary->count)break;}
 C(visits<8&&!gh_collision_pairs_sweep_002ba250(&pairs,&pc)&&!gh_collision_pairs_sweep_002ba250(&pairs,&pc));
 gh_enemy_ems_set_call spawn0={0};gh_game_title_player *original=NULL;
 gh_scene_placement_status status=gh_enemy_ems_set_002952d0(owner,&spawn0,0,&original,&pc);if(status)fprintf(stderr,"EM60 set status%u pc%X\n",status,pc);C(!status&&original);
 uint32_t handle;C(!gh_enemy_ems_handle_for_actor(owner,original,&handle));gh_enemy_ems_live live;C(!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);gh_enemy_actor *actor=live.enemy202;
 gh_enemy_entry *entry=&actor->entry;gh_actor_model *model=&entry->initialize.model.model;const uint8_t *raw=entry->object.view.bytes;request=entry->request;
 fprintf(stderr,"EM60 actual SetEm flags%X HP%u parts%u stage%u\n",request.flags,actor->hp.hp,model->part_count,actor->stage);
 C(actor->stage==13&&request.dependency_kind==0x260&&request.flags==0x40080000&&!request.appearance&&!request.entry_number&&entry->initialize.model.occurrence==0&&late_word(raw+0x118)==0x3f800000&&late_word(raw+0x2f4)==0x100&&actor->motion.motion.motion.offset==late_word(em+0x3038)&&actor->motion.motion.sequence_offset==late_word(em+0x303c));
 C(actor->hp.hp==2634&&late_word(raw+0x548)==0x0a4a0a4a&&raw[0x622]==1&&raw[0x17c1]==1);
 C((late_word(raw+0x16d0)&0x20000000u)&&!(late_word(raw+0x16d0)&0x200u));
 C(!actor->tail.springs_ready&&!actor->tail.spring_records.pointer&&raw[0x615]==1&&!memcmp(raw+0x17b8,(uint8_t[]){0,2,0,0,2,2},6));
 C(entry->initialize.effect_bank.bytes&&entry->initialize.second_effect_bank.bytes);unsigned banks=0;for(unsigned i=0;i<64;i++)if(effects->resources[i].kind==0xa8||effects->resources[i].kind==0xb8){C(effects->resources[i].references==1);banks++;}C(banks==2);
 static const unsigned parts[]={1,2,19,23};static const uint32_t radii[]={0x3f19999a,0x3f19999a,0x3e99999a,0x3e99999a};
 for(unsigned i=0;i<4;i++){const uint8_t *node,*matrix;gh_collision_pair_shape shape;const gh_actor_part *part;C(!gh_hitarea_node_at(&actor->hitareas.units[0],i,&node,&shape)&&!gh_actor_model_part_at(model,parts[i],&part)&&!gh_collision_pair_shape_source_matrix(&shape,&matrix)&&matrix==part->bytes+0x80&&late_word(shape.record+0x1f0)==radii[i]&&late_word(shape.record+0x138)==(i<2?0x3e4ccccd:0));}
 const gh_game_mt done=init->random;const size_t negative_heap=gh_heap_used(heap);const uint8_t negative_serial=serial;
 for(unsigned bad=0;bad<7;bad++){
  gh_enemy_request wrong=request;if(!bad)wrong.flags=0;if(bad==1)wrong.dependency_kind=0x250;if(bad==2)wrong.entry_number=1;if(bad==3)wrong.appearance=1;if(bad==4)wrong.dependency_flags=1;if(bad==5)wrong.object_kind=0x264;if(bad==6)work.room=0x505;
  gh_enemy_entry denied={0};int present=0;C(gh_enemy_entry_002905d0(&denied,&b,&wrong,0,0,&present)==GH_ACTOR_MODEL_UNSUPPORTED&&!present&&!denied.published&&!denied.object.allocation.pointer&&gh_heap_used(heap)==negative_heap&&serial==negative_serial&&!memcmp(&done,&init->random,sizeof(done)));work.room=0x504;
 }
 for(unsigned frame=0;frame<10;frame++)C(!gh_enemy_spring_frame_002714e8(&actor->tail,NULL,NULL,NULL,&pc)&&!pc&&!memcmp(&done,&init->random,sizeof(done)));
 const uint64_t generation=entry->resource.source.generation;const uint32_t scale=late_word(raw+0x118);const uint32_t dependency=late_word(raw+0x564);
 for(unsigned bad=0;bad<3;bad++){
  if(!bad)late_put(entry->object.view.bytes+0x118,0x3f99999a);if(bad==1)late_put(entry->object.view.bytes+0x564,0x250);if(bad==2)entry->resource.source.generation++;
  gh_enemy_hitareas denied={0};C(gh_enemy_hitareas_initialize_00207018(&denied,&actor->behavior,&bindings.shapes)==GH_ACTOR_MOTION_UNSUPPORTED&&denied.frontier==0x2073a4&&!denied.stage&&gh_heap_used(heap)==negative_heap&&!memcmp(&done,&init->random,sizeof(done)));
  entry->resource.source.generation=generation;late_put(entry->object.view.bytes+0x118,scale);late_put(entry->object.view.bytes+0x564,dependency);
 }
 uint8_t*p=actor->entry.object.view.bytes;actor->motion.motion.b.sound=quiet_seq;

 float target[4];memcpy(target,original->view.alias_f0,16);float yaw;memcpy(&yaw,p+0x104,4);
 target[0]+=6.4f*sinf(yaw);target[2]+=6.4f*cosf(yaw);memcpy(player.view.alias_f0,target,16);memcpy(player.view.bytes+0x630,target,12);
 late_put(player.view.bytes+0x548,0x00330064);late_put(player.view.bytes+0x574,2);late_put(player.view.bytes+0x15f4,32);
 gh_scene_nearcheck nav={0};gh_scene_at_manager at={0};gh_bundle_entry pfd;
 int pf=gh_bundle_find(&bundle,"PFD",0,&pfd);int nb=gh_scene_nearcheck_bind_0031c1d0(&nav,pf?NULL:&pfd);int ab=gh_scene_at_initialize_units_002c0f90(&at,&bundle,heap,(uint16_t)room_id,1);fprintf(stderr,"Room deps PFD%d nav%d AT%d pc%X\n",pf,nb,ab,at.frontier);C(!nb&&!ab);
 gh_game_pl_camera pl={0};gh_game_camera*prior=init->active_camera;C(!gh_game_camera_construct_pl_00139bc8(&pl,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=pl.identity;
 memcpy(pl.fields+0x200,original->view.alias_f0,12);memcpy(pl.fields+0x210,target,12);gh_object_opacity_environment opacity={init,&pl,&player.view,1};
 gh_cloth_templates templates={0};gh_cloth_runtime_globals globals={0};gh_player_shared_vector pivot={0};
 C(!gh_cloth_templates_from_elf(&templates,elf,elf_bytes)&&!gh_cloth_templates_initialize_00100fb8(&templates,1,0xffff)&&!gh_cloth_runtime_from_elf(&globals,elf,elf_bytes)&&!gh_cloth_runtime_initialize_00107de0(&globals,1,0xffff)&&!gh_player_shared_vector_from_elf(&pivot,elf,elf_bytes));
 const gh_cloth_step_bindings cloth={.templates=&templates,.globals=&globals,.random=&init->random,.actors=&actors,.matrix_policy=GH_STATIC_BINARY32_REFERENCE,.random_policy=GH_FRAME_CHOP_REFERENCE};
 const gh_room_vector*weapons;C(!gh_room_registry_view(&pools,0x754c58,&weapons)&&weapons->count==1);
 gh_player_target_bindings target_bind={.pools=&pools,.actors=&actors,.player=&player.view,.resolve=late_target_resolve,.context=entry,.elf=elf,.elf_bytes=elf_bytes,.init=init};
 gh_effects_frame_globals effect_globals={0};C(!gh_effects_frame_globals_from_elf(&effect_globals,elf,elf_bytes));
 gh_game_scene_aux effect_profile={0};uint32_t effect_clock=0;gh_game_effects_frame effect_frame={0};unsigned part_births=0;
 gh_effects_frame_bindings frame_bind={.storage=fx.storage,.work=&work,.init=init,.current_player=&player.view,.globals=&effect_globals,.profile=&effect_profile,.clock=late_clock,.clock_context=&effect_clock,.atan_coeff=camera.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.camera=&pl,.actors=&actors};
 frame_bind.display = &display;
 late_death_fx_bindings=&frame_bind;late_parts_seen=0;late_part_esp_visits=0;fx.atan_coeff=camera.atan_coeff;unsigned retry_proved=room_id==0x406;unsigned returned=0,boundary=0,chosen_idle=0,walks=0,walk_return=0;
 for(unsigned frame=0;frame<600;frame++){
  gh_enemy202_move move={0};C(!gh_enemy202_move_bind_targets(&move,&target_bind)&&!gh_enemy202_move_bind_impact(&move,&fx)&&!gh_enemy202_move_bind_navigation(&move,&nav)&&!gh_enemy202_move_bind_scene_jump(&move,&at,&bundle)&&!gh_enemy202_move_bind_opacity(&move,&opacity)&&!gh_enemy202_move_bind_room_state(&move,&room)&&!gh_enemy204_move_bind_springs(&move,&cloth,&pivot)&&!gh_enemy202_move_bind_player_aux_698(&move,NULL));
  late_put((uint8_t*)&work+0x210,frame+1);
  const unsigned old_state=late_word(p+0x2f4)&0xffffu;

  /* Keep only the target in reach. The AI and SEQ own the phase,
   * active window, capture decision and subsequent state. */
  if (check_attack && old_state == 0x1600) {
    move.player_grab = combo_offer;
    move.player_grab_context = &offers;
    if (p[0x2f6] == 4 || p[0x2f6] == 5) {
      float close[4], heading;
      memcpy(close, original->view.alias_f0, 16);
      memcpy(&heading, p + 0x104, 4);
      close[0] += .65f * sinf(heading);
      close[2] += .65f * cosf(heading);
      memcpy(player.view.alias_f0, close, 16);
      memcpy(player.view.bytes + 0x630, close, 12);
    }
  }
  if(old_state==0x600&&walks>=40){float close[4];memcpy(close,original->view.alias_f0,16);float facing;memcpy(&facing,p+0x104,4);close[0]+=.1f*sinf(facing);close[2]+=.1f*cosf(facing);memcpy(player.view.alias_f0,close,16);memcpy(player.view.bytes+0x630,close,12);}

  if(old_state==0x600&&!p[0x2f6]){
   check_em08_em60_melee(actor,&player.view,elf,elf_bytes);
   gh_enemy_actor*a=actor;gh_enemy_request request=a->entry.request;gh_object_view resource=a->entry.resource;gh_actor_motion motion=a->motion.motion;
   uint8_t*raw=malloc(a->entry.object.view.size);C(raw);memcpy(raw,p,a->entry.object.view.size);const gh_game_mt random=init->random;const size_t used=gh_heap_used(heap);
   for(unsigned bad=0;bad<7;bad++){
    if(!bad)a->entry.request.flags^=1;if(bad==1)a->entry.resource.source.generation++;if(bad==2)a->motion.motion.original_call.candidate_offset++;
    if(bad==3)a->motion.motion.original_call.release_previous=0;if(bad==4)late_put(p+0x118,0x3f99999a);if(bad==5)p[0x2f7]=1;if(bad==6)late_put(p+0x6ec,1);
    gh_enemy202_move denied={0};gh_actor_motion_status rejected=gh_enemy202_move_00208be0(&denied,a,&player.view,elf,elf_bytes);
    C(rejected&&!denied.original_returned&&!memcmp(&random,&init->random,sizeof(random))&&gh_heap_used(heap)==used);
    a->entry.request=request;a->entry.resource=resource;a->motion.motion=motion;memcpy(p,raw,a->entry.object.view.size);
   }
   free(raw);
  }

  const int first_walk=old_state==0x600&&!p[0x2f6];if(!retry_proved)move.impact_bindings=(gh_effect_create_bindings){0};gh_game_mt timer_random=init->random;uint32_t timer_draw=0;
  const size_t walk_row=room_id==0x406?(late_word(p+0x16d4)&0x04000000u?0x25f4:0x25ec):room_id==0x504?0x3050:0x3274;
  if(first_walk)C(!gh_game_mt_next_0030f348(&timer_random,&timer_draw));
  gh_actor_motion_status moved=gh_enemy202_move_00208be0(&move,actor,&player.view,elf,elf_bytes);
  if(moved&&!retry_proved&&p[0x3ae]){
   C(move.frontier==0x306900&&!move.death_effect_cursor&&!late_word(emit+0x26000));
   const gh_game_mt held_random=init->random;const uint32_t sample=late_word(p+0x430);uint8_t queue[12];memcpy(queue,p+0x3b0,12);
   for(unsigned retry=0;retry<2;retry++)C(gh_enemy202_move_00208be0(&move,actor,&player.view,elf,elf_bytes)&&move.frontier==0x306900&&!move.death_effect_cursor&&!memcmp(&held_random,&init->random,sizeof(held_random))&&late_word(p+0x430)==sample&&!memcmp(queue,p+0x3b0,12));
   C(!gh_enemy202_move_bind_impact(&move,&fx));retry_proved=1;
   moved=gh_enemy202_move_00208be0(&move,actor,&player.view,elf,elf_bytes);
  }
  if(moved&&move.frontier==0x2cbf78&&move.reaction_sound.model){
   const gh_motion_sound_request held=move.reaction_sound;
   moved=gh_enemy202_move_00208be0(&move,actor,&player.view,elf,elf_bytes);
   C(!moved&&!pause_pending&&!memcmp(&held,&move.reaction_sound,sizeof(held))&&!actor->entry.reaction_move);
  }

  if (check_attack && !moved && late_word(p + 0x2f4) == 0x51600u && p[0x3ae]) {
    const uint8_t *fx_row = gh_em60_melee_sequence_attach_record(model, &entry->object.view);
    C(fx_row && fx_row[7] == 0xb8 &&
      fx_row[8] == (actor->motion.motion.sequence_offset == late_word(entry->resource.bytes + 0x30f4)
                        ? 0x15
                        : 0x22) &&
      fx_row[10] == 3);
    C(move.death_effect_cursor == 1);
    /* A different member, mode, flag or busy bit must fail even when
     * it names a valid sibling in the mounted EFF bank. */
    const unsigned fields[] = {0x3b1, 0x3b4, 0x3b9, 0x410};
    for (unsigned n = 0; n < sizeof(fields) / sizeof(*fields); n++) {
      const uint8_t saved = p[fields[n]];
      p[fields[n]] ^= (uint8_t)(n == 3 ? 0x80 : n == 2 ? 4 : 1);
      C(!gh_em60_melee_sequence_attach_record(model, &entry->object.view));
      p[fields[n]] = saved;
    }
    const uint64_t epoch = entry->resource.source.generation;
    entry->resource.source.generation++;
    C(!gh_em60_melee_sequence_attach_record(model, &entry->object.view));
    entry->resource.source.generation = epoch;
    C(gh_em60_melee_sequence_attach_record(model, &entry->object.view) == fx_row);
    combo_effects++;
  }
  if (check_attack && moved && move.frontier == 0x129718 && offers == 1) {
    const uint32_t sample = late_word(p + 0x430);
    const gh_game_mt paused = init->random;
    C(!actor->entry.reaction_move && !gh_enemy_grab_active_offer(actor, 11));
    moved = gh_enemy202_move_00208be0(&move, actor, &player.view, elf, elf_bytes);
    C(offers == 2 && !actor->entry.reaction_move && !gh_enemy_grab_active_offer(actor, 11) &&
      sample == late_word(p + 0x430) && !memcmp(&paused, &init->random, sizeof(paused)));
  }
  if(!moved)late_fx_step(&effect_frame,&frame_bind,&part_births);
  if (check_attack && !moved && old_state == 0x1600 && late_word(p+0x2f4) == 0x31600) {
   const gh_actor_motion *m = &actor->motion.motion;
   C(move.original_returned && move.pending_ai_pc == 0x21fd50 && m->complete &&
     m->original_call.complete && m->original_call.release_previous &&
     !m->original_call.start_frame_bits && m->original_call.blend_frames == 5 &&
     !m->original_call.flags && m->motion.offset == late_word(entry->resource.bytes+0x30e4) &&
     (m->sequence_offset == late_word(entry->resource.bytes+0x30e8) ||
      m->sequence_offset == late_word(entry->resource.bytes+0x30ec)));
   returned++;
   continue;
  }
  if (check_attack && !moved && offers == 2) {
    C(move.original_returned && late_word(p + 0x2f4) == 0x5c00u && effect_globals.distortion_ready_61b644 &&
      actor->motion.motion.motion.offset == late_word(entry->resource.bytes + 0x30f0));
    returned++;
    break;
  }
  /* The original chooser now continues into attack 16. Capture the
   * transition before that attack takes ownership of C1 and the hit areas.
   * The separate run/Take case below starts with the walk binding. */
  if (!check_attack && !moved && old_state == 0x600 && late_word(p+0x2f4) == 0x1600) {
   const gh_actor_motion *m = &actor->motion.motion;
   C(move.original_returned && m->complete && m->original_call.complete &&
     m->original_call.release_previous && !m->original_call.start_frame_bits &&
     m->original_call.blend_frames == 10 && !m->original_call.flags &&
     m->motion.offset == late_word(entry->resource.bytes+0x3050) &&
     m->sequence_offset == late_word(entry->resource.bytes+0x3054));
   walks++;
   walk_return = 1;
   returned++;
   break;
  }
  if(first_walk){const gh_actor_motion*m=&(*actor).motion.motion;C(m->bound&&m->complete&&m->original_call.complete&&m->original_call.release_previous&&!m->original_call.start_frame_bits&&m->original_call.blend_frames==10&&!m->original_call.flags&&m->motion.offset==late_word((*actor).entry.resource.bytes+walk_row)&&m->sequence_offset==late_word((*actor).entry.resource.bytes+walk_row+4)&&late_word(p+0x5f4)==120+timer_draw%60u);}
  if(move.pending_ai_pc==0x211c08&&!moved&&!chosen_idle){chosen_idle++;C((late_word(p+0x2f4)==0x600||late_word(p+0x2f4)==0x700)&&!actor->entry.reaction_move);}
  if(old_state==0x600&&!moved){walks++;if((late_word(p+0x2f4)&0xffffu)!=0x600){walk_return=1;returned++;if(room_id==0x406)break;continue;}}
  if(moved){
   boundary=move.frontier;fprintf(stderr,"STOP ai%X sub%u phase%u state%X row%zx\n",move.pending_ai_pc,move.substate67_stage,p[0x2f6],late_word(p+0x2f4),(size_t)move.reaction_resource_offset);C(boundary!=0x262aa8&&boundary!=0x213710);

   break;
  }
  C(move.original_returned);returned++;
 }
 C(!check_attack || (offers==2 && combo_effects==1));
 C(!boundary && walk_return && late_word(p+0x2f4)==(check_attack ? 0x5c00u : 0x1600u));
 if (!check_attack) {
  /* Exercise the captured run separately from the AI-selected attack. */
  late_put(p+0x2f4,0x10700);
  gh_actor_motion_call captured_run={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(
        &captured_run,&actor->motion.motion,&actor->motion.motion.b,
        late_word(entry->resource.bytes+0x3048),late_word(entry->resource.bytes+0x304c),0,10,0,1));
  C(!gh_actor_motion_call_step_002a8578(&captured_run));
  for(unsigned sample=0;sample<8;sample++){
   int ended=0;
   C(!gh_actor_motion_step_00157c18(&actor->motion.motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
  }
  C(!p[0x3ae]&&gh_late_square_call(&actor->motion.motion));
  check_late_take(actor,&player);
 }
 fprintf(stderr,"WALK R%X moves%u return%u boundary%X state%X\n",room_id,walks,walk_return,boundary,late_word(p+0x2f4));
 C(returned && chosen_idle == 1 && retry_proved);
 C(part_births==4&&late_part_esp_visits);
 for(unsigned drain=0;drain<180;drain++)late_fx_step(&effect_frame,&frame_bind,&part_births);
 for(unsigned mask=0;mask<8;mask++)C(!late_word(emit+0x26000+mask*4));for(unsigned mask=0;mask<32;mask++)C(!late_word(esp+0x100000+mask*4));
 fprintf(stderr,"PART R%X births%u natural drain180 passed espVisits%u\n",room_id,part_births,late_part_esp_visits);
 init->active_camera=prior;C(!gh_scene_at_units_release(&at));gh_scene_nearcheck_release(&nav);
 C(!gh_game_title_player_release(&player));

fprintf(stderr,"PASS R504 originalSetEm Entry/idle chooser returned%u boundary%X\n",returned,boundary);
const gh_game_mt after_moves=init->random;const size_t used=gh_heap_used(heap);gh_game_title_player *same=NULL;C(!gh_enemy_ems_set_002952d0(owner,&spawn0,0,&same,&pc)&&same==original&&used==gh_heap_used(heap)&&!memcmp(&after_moves,&init->random,sizeof(after_moves)));
 C(!gh_enemy_ems_release_native(&owner,&pc)&&!owner&&!gh_collision_pair_shapes_have_live(&pairs)&&gh_collision_solid_units_empty(&solids));gh_se_voice_destroy(voices);gh_audio_output_destroy(output);gh_audio_registry_destroy(audio);
 C(!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&actors)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs)&&!gh_game_cockpit_destroy(cockpit));gh_id_runtime_destroy(id_runtime);free(ids);gh_game_objects_destroy(objects);gh_game_objects_destroy(global);free(init);free(aux);free(aux23);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(language);free(em);free(rd);free(core);free(esp);free(emit);free(effects);
 puts("PASS R504 actual EM50 retirement→SetEm stamp0 flags40080000/EM60 MD0 dualA8+B8/HP/body0.6+0.3/actual boss registration/7Entry+3body negatives/10noSPR frames/fullEntry idempotence/native cleanup heap0");
}

int main(int argc, char **argv)
{
  C(argc == 2);
  gh_disc *d;
  C(!gh_disc_open(argv[1], &d));
  check_em76_motion_pairs(d);
  size_t n = (size_t)gh_disc_boot_elf_size(d);
  uint8_t *elf = malloc(n);
  C(elf && !gh_disc_read_boot_elf(d, 0, elf, n));
  check(d, elf, n, 0x804, 0x279);
  check(d, elf, n, 0x806, 0x256);
  for (r406_pair17_case = 1; r406_pair17_case <= 4; r406_pair17_case++)
    check(d, elf, n, 0x406, 0x256);
  r406_pair17_case = 0;
  for (r806_melee_case = 1; r806_melee_case <= 16; r806_melee_case++)
    check(d, elf, n, 0x406, 0x256);
  r806_melee_case = 0;
  for (r406_ranged_case = 0; r406_ranged_case < 6; r406_ranged_case++)
    check(d, elf, n, 0x406, 0x256);
  check(d, elf, n, 0x602, 0x264);
  check_260(d, elf, n, 0);
  check_260(d, elf, n, 1);
  C(late_take_profiles >= 3);
  free(elf);
  gh_disc_close(d);
  return 0;
}
