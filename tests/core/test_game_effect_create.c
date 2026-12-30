#include "../../src/platform/roulette_r103_owner.h"
#include "game_effect_create.h"
#include "game_actor_sequence.h"
#include "game_enemy_factory.h"
#include "game_enemy_model.h"
#include "game_enemy_entry.h"
#include "game_enemy_actor.h"
#include "game_esp14.h"
#include "game_esp_update.h"
#include "game_effect_r702.h"
#include "display_state.h"
#include "game_effects_frame.h"
#include "game_effects_trans.h"
#include "game_camera_projection.h"
#include "game_camera_envelope.h"
#include <math.h>
#include "game_player_init_tail.h"
#include "game_player_child_tail.h"
#include "game_world_light.h"
#include "game_actor_external_parent.h"
#include <fenv.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL %d %s\n",__LINE__,#x);exit(1);}}while(0)
static void put(uint8_t*p,uint32_t v){memcpy(p,&v,4);}
static uint32_t w(const uint8_t*p){uint32_t v;memcpy(&v,p,4);return v;}
#include "r102_charge_queue_retry.inc"
#include "r701_wave_request_contract.inc"
/* Resume the original EV32 streams at two free emitters. The event
 * integration test also covers the earlier actor-owned rows. */
static gh_effect_status ev32_no_actor(void *context,uint16_t kind,uint8_t code,
 const gh_title_player_view **actor,const gh_actor_model **model,uint32_t *pc)
{
 (void)context;(void)kind;(void)code;*actor=NULL;*model=NULL;*pc=0;return GH_EFFECT_OK;
}
static uint8_t *load(gh_disc *,const char *,size_t *);
static uint32_t ev32_test_clock(void *context){return ++*(uint32_t *)context;}
static float r700_esp25_test_float(const uint8_t *p)
{
  float f;
  memcpy(&f, p, 4);
  return f;
}
static unsigned r700_esp25_test_allocations(const gh_room_pools *p)
{
  unsigned n = 0;
  for (unsigned i = 0; i < sizeof(p->arenas) / sizeof(*p->arenas); i++)
    n += p->arenas[i].live_allocations;
  return n;
}
/* Real room EST1:2 row3, through native emitter/CreateESP/Init/Move.
 * The authored endpoint advances down0.38 per frame. Compare two
 * corresponding seam vertices, an independent center-line oracle. */
static void test_r700_esp25_native_geometry(gh_disc *disc, const void *core, size_t core_size,
                                            const void *elf, size_t elf_size)
{
  size_t room_size;
  uint8_t *raw = load(disc, "st7/r700.dat", &room_size);
  gh_bundle room;
  C(!gh_bundle_open(raw, room_size, &room));
  gh_heap *heap = NULL;
  gh_room_pools pools = {0};
  C(!gh_heap_create(64u * 1024u * 1024u, &heap) &&
    !gh_game_room_pools_initialize_002a5d80(&pools, &room, heap));
  uint8_t *esp = calloc(1, 0x100180), *emit = calloc(1, 0x26060);
  gh_game_effects *effects = calloc(1, sizeof(*effects));
  C(esp && emit && effects &&
    !gh_game_effects_initialize_00305a68(effects, esp, 0x100180, emit, 0x26060, core, core_size, &room));
  C(!r700_esp25_test_allocations(&pools));
  gh_boot_work work = {.room = 0x700};
  put((uint8_t *)&work + 0x574, 0x3f800000u);
  gh_game_init_state *init = calloc(1, sizeof(*init));
  C(init);
  gh_game_init_state_initialize(init);
  gh_game_mt_seed_0030f2b0(&init->random, 700);
  gh_effects_frame_globals globals = {0};
  gh_camera_envelope envelope = {0};
  uint32_t pc = 0;
  C(!gh_effects_frame_globals_from_elf(&globals, elf, elf_size) &&
    !gh_game_camera_envelope_from_elf(&envelope, elf, elf_size, &pc));
  uint32_t speed;
  C(!gh_effects_frame_set_speed_00292f38(&globals, init, &speed, 0x3f800000u));
  const gh_effect_release_bindings storage = {
      .effects = effects, .esp = esp, .esp_bytes = 0x100180, .emitters = emit, .emitter_bytes = 0x26060};
  const gh_effect_create_bindings producer = {
      .storage = storage, .work = &work, .random = &init->random, .atan_coeff = envelope.atan_coeff};
  const gh_effect_create_request request = {.bank = 1, .index = 2, .mode = -1, .selector = -1};
  gh_effect_create_call create = {0};
  gh_effect_view est;
  C(!gh_effect_est_at_00306030(effects, 1, 2, &est) && w(est.bytes + 4) == 8);
  const uint8_t *row = est.bytes + 16 + 3 * 0x2f0;
  C(row[0x133] == 0x25 && w(row + 0x16c) == 350 && w(row + 0x174) == 350 &&
    r700_esp25_test_float(row + 0x158) == -.38f);
  C(!gh_effect_create_begin(&create, &request));
  create.row = 3; /* Retain the actual EST/count; no copied row. */
  C(!gh_game_effect_create_00306528(&create, &producer) && create.complete && create.row == 8);
  gh_effect_emitter_view source;
  C(!gh_effect_create_emitter_at(effects, 0, &source) && source.initialized && source.record.bytes == row);
  const gh_esp_create_bindings cb = {.storage = storage,
                                     .work = &work,
                                     .random = &init->random,
                                     .globals = &globals,
                                     .atan_coeff = envelope.atan_coeff,
                                     .policy = GH_STATIC_BINARY32_REFERENCE};
  /* The native owner exists only after the first emitter. */
  C(!gh_effect_create_bind_trail_pools(effects, &pools));
  gh_esp_create_call particle = {0};
  C(!gh_esp_create_begin_00300e30(&particle, 0, source.serial));
  C(!gh_game_esp_create_00300e30(&particle, &cb) && particle.complete);
  gh_effect_esp_view v;
  C(!gh_effect_create_esp_at(effects, particle.slot, &v) && v.initialized && v.type == 0x25 &&
    v.record.bytes == row);
  gh_effect_esp25_geometry *g = gh_effect_esp25_buffers(effects, &v);
  C(g && gh_effect_r700_esp25_bound(effects, &v) && r700_esp25_test_allocations(&pools) == 4);
  uint8_t *parts[4] = {g->a, g->b, g->ring, g->uv};
  for (unsigned i = 0; i < 4; i++) {
    C(parts[i] && !((uintptr_t)parts[i] & 15u));
    for (unsigned j = 0; j < i; j++)
      C(parts[i] != parts[j]);
  }
  C(w(v.payload + 0xf0) == 0x44f7d0u && w(v.payload + 0x300) == 18 && v.payload[0x31b] == 1);
  C(!memcmp(g->ring, g->ring + 0x80, 16) && !memcmp(g->ring + 0x90, g->ring + 0x110, 16));
  C(r700_esp25_test_float(g->ring) == -3.5f && r700_esp25_test_float(g->ring + 0x24) == 3.5f);
  for (unsigned i = 0; i < 18; i++)
    C(!w(g->ring + 16 * i + 8) && w(g->ring + 16 * i + 12) == 0x3f800000u);
  gh_effect_esp_view stale = v;
  stale.serial++;
  C(!gh_effect_esp25_buffers(effects, &stale) && !gh_effect_r700_esp25_bound(effects, &stale));
  uint8_t copied[0x2f0];
  memcpy(copied, row, sizeof(copied));
  stale = v;
  stale.record.bytes = copied;
  C(!gh_effect_esp25_buffers(effects, &stale));
  uint8_t snapshot[0x400];
  memcpy(snapshot, v.payload, sizeof(snapshot));
  const gh_esp_update_bindings ub = {.storage = storage,
                                     .work = &work,
                                     .random = &init->random,
                                     .globals = &globals,
                                     .atan_coeff = envelope.atan_coeff,
                                     .policy = GH_STATIC_BINARY32_REFERENCE};
  gh_esp_update_call bad = {0};
  C(gh_game_esp_update_002fbed0(&bad, &ub, particle.slot, v.serial + 1) == GH_EFFECT_ARGUMENT);
  C(!memcmp(snapshot, v.payload, sizeof(snapshot)) && r700_esp25_test_allocations(&pools) == 4);
  for (unsigned frame = 1; frame <= 2; frame++) {
    gh_esp_update_call move = {0};
    C(!gh_game_esp_update_002fbed0(&move, &ub, particle.slot, v.serial) && move.complete);
    C(gh_effect_esp25_buffers(effects, &v) == g && r700_esp25_test_allocations(&pools) == 4);
    const float *unused = NULL;
    (void)unused;
    float dx = r700_esp25_test_float(g->uv + 0x90) - r700_esp25_test_float(g->uv);
    float dy = r700_esp25_test_float(g->uv + 0x94) - r700_esp25_test_float(g->uv + 4);
    float dz = r700_esp25_test_float(g->uv + 0x98) - r700_esp25_test_float(g->uv + 8);
    C(fabsf(dx) < .001f && fabsf(dz) < .001f && fabsf(dy + .38f * frame) < .001f);
    C(fabsf(r700_esp25_test_float(v.payload + 0x334) - (24.5f - .38f * frame)) < .0001f);
    C(!memcmp(g->ring, g->ring + 0x80, 16));
  }
  /* The live effect owns four blocks until the room pauses it. Repeating
  * exit or shutting down afterwards must leave the arena empty. */
  C(gh_effect_exit_ambient_trails(effects) == GH_EFFECT_UNSUPPORTED &&
    r700_esp25_test_allocations(&pools) == 4);
  C(!gh_effect_create_esp_pause_002fbe50(effects, particle.slot, v.serial, &pc));
  C(!gh_effect_exit_ambient_trails(effects) && !r700_esp25_test_allocations(&pools));
  C(!gh_effect_esp25_buffers(effects, &v) && !gh_effect_exit_ambient_trails(effects));
  /* A CD tag alone grants no right to detach an unrelated particle.
   * Use the original EM76 bundle and the paused but still allocated ESP25. */
  size_t boss_size;
  uint8_t *boss = load(disc, "em/em76.dat", &boss_size);
  C(boss_size >= 0x2278);
  const unsigned first = w(boss + 0x2270), next = w(boss + 0x2274);
  C(first < next && next <= boss_size && next - first == 260480u);
  const gh_effect_view bank = {boss + first, next - first};
  C(!gh_game_effects_register_boss_00305758(effects, 0x276, 0, bank));
  C(gh_effect_om373_bank_release_is_bound(effects, bank));
  C(!gh_effect_om373_bank_release_is_bound(effects, (gh_effect_view){bank.bytes, bank.size - 1}));
  C(gh_effect_om373_finish_bank_release(effects, bank) == GH_EFFECT_UNSUPPORTED);
  const uint32_t original_tag = w(v.payload + 0x23a);
  put(v.payload + 0x23a, 0x1a00cdu);
  C(!gh_effect_om373_bank_release_is_bound(effects, bank));
  put(v.payload + 0x23a, original_tag);
  const gh_effect_view saved_event = effects->event_data;
  effects->event_data = (gh_effect_view){bank.bytes + 16, bank.size - 16};
  C(!gh_effect_om373_bank_release_is_bound(effects, bank));
  effects->event_data = saved_event;
  C(!gh_game_effects_register_boss_00305758(effects, 0x276, 0, bank));
  C(!gh_effect_om373_bank_release_is_bound(effects, bank));
  C(!gh_game_effects_release_boss_00305778(effects, 0x276, 0, bank));
  C(gh_effect_om373_bank_release_is_bound(effects, bank));
  C(!gh_game_effects_release_boss_00305778(effects, 0x276, 0, bank));
  C(!gh_effect_om373_bank_release_is_bound(effects, bank));
  free(boss);
  C(!gh_effect_create_begin_native_shutdown(effects) && !effects->native &&
    !r700_esp25_test_allocations(&pools));
  C(!gh_effect_esp25_buffers(effects, &v));
  C(!gh_game_room_pools_release(&pools) && !gh_heap_used(heap) && !gh_heap_destroy(heap));
  free(init);
  free(effects);
  free(emit);
  free(esp);
  free(raw);
  puts("PASS R700 realEST ESP25 four arenas/rings/two Move center-lines/stale identity/native teardown0");
}
static void test_ev32_free_effects(gh_disc *disc,const void *core,size_t core_size,
 const void *elf,size_t elf_size)
{
 size_t event_size,room_size;
 uint8_t *event=load(disc,"event/ev32.dat",&event_size);
 uint8_t *room=load(disc,"st8/r806.dat",&room_size);
 gh_bundle bundle;C(!gh_bundle_open(room,room_size,&bundle));
 const size_t eff=w(event+0x1c),end=w(event+0x20);
 C(eff<end&&end<=event_size&&end-eff==0x4cc20);
 const unsigned cuts[]={2,4,4},rows[]={3,21,21},counts[]={7,22,22};
 for(unsigned which=0;which<3;which++){
  uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
  gh_game_effects *effects=calloc(1,sizeof(*effects));
  gh_game_init_state *init=calloc(1,sizeof(*init));
  C(esp&&emit&&effects&&init);
  C(!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,&bundle));
  C(!gh_game_effects_register_event_002fa0b0(effects,event+eff,end-eff));
  gh_effect_view est;C(!gh_effect_est_at_00306030(effects,6,cuts[which],&est));
  C(w(est.bytes+4)==counts[which]);
  const uint8_t *row=est.bytes+16+rows[which]*0x2f0;
  C(row[0xbe]==0xff&&!w(row+0x2a0)&&row[0x128]==(which?2:0)&&row[0x133]==(which?0:0x1a));
  /* Keep the mounted EST in the third pass. Exercise a different host
   * room, a smaller burst and delayed timing outside the authored examples. */
  if (which == 2) {
    uint8_t *variant = (uint8_t *)row;
    variant[0xbc] = 3;
    put(variant + 0xc0, 0x00050004u);
    put(variant + 0x248, 0xbf000000u);
  }
  gh_boot_work work = {.room = which == 2 ? 0x100 : 0x806};
  put((uint8_t *)&work + 0x574, 0x3f800000);
  put((uint8_t *)&work+0x5e4,0x40);
  gh_game_mt_seed_0030f2b0(&init->random,123);
  gh_effects_frame_globals globals={0};gh_camera_envelope envelope={0};
  gh_game_scene_tables actors={0};uint32_t pc=0;
  C(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size));
  C(!gh_game_camera_envelope_from_elf(&envelope,elf,elf_size,&pc));
  C(!gh_scene_actors_0012e670(&actors,&bundle));
  const gh_effect_release_bindings storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,
   .emitters=emit,.emitter_bytes=0x26060};
  const gh_effect_create_bindings producer={.storage=storage,.work=&work,
   .random=&init->random,.atan_coeff=envelope.atan_coeff,.event_actor=ev32_no_actor};
  gh_effect_create_call call={0};C(!gh_effect_create_event_cut_begin_002fa158(&call,cuts[which]-1));
  call.row=rows[which]; /* Keep the original table and count. */
  C(!gh_game_effect_create_00306528(&call,&producer)&&call.complete);
  C(call.row==(which?22u:4u)); /* Cut 2 returns zero for the next absent actor. */
  gh_effect_emitter_view source;C(!gh_effect_create_emitter_at(effects,0,&source));
  C(source.initialized&&source.record.bytes==row&&!source.actor&&!source.model&&!source.part&&!source.selector);
  C(w(source.payload+0x18c)==(cuts[which]<<16|6u));
  if(which){
   C(row[0xbc]==(which == 2 ? 3 : 25)&&w(source.payload+0xf0)==0x44fc98);
   C(gh_effect_event_free_radial_is_bound(effects,&source));
   gh_effect_emitter_view stale=source;stale.serial++;
   C(!gh_effect_event_free_radial_is_bound(effects, &stale));
   stale = source;
   stale.creator_identity++;
   C(!gh_effect_event_free_radial_is_bound(effects, &stale));
   uint8_t copied[0x2f0];
   memcpy(copied, row, sizeof(copied));
   stale = source;
   stale.record.bytes = copied;
   C(!gh_effect_event_free_radial_is_bound(effects, &stale));
   if (which == 2) {
     const unsigned offsets[] = {0, 0xbc, 0xbe, 0xc0, 0x128, 0x130, 0x134, 0x248, 0x24c, 0x2a0};
     const uint32_t invalid[] = {0,           0x00ff00ffu, 0,           0x00040005u, 0,
                                 0x14000001u, 0x10000u,    0x7f800000u, 0x3f800000u, 0x6000000u};
     for (unsigned i = 0; i < sizeof(offsets) / sizeof(*offsets); ++i) {
       uint8_t *field = (uint8_t *)row + offsets[i];
       uint32_t saved = w(field);
       put(field, invalid[i]);
       C(!gh_effect_event_free_radial_is_bound(effects, &source));
       put(field, saved);
     }
     uint8_t *group = (uint8_t *)est.bytes;
     put(group + 4, counts[which] - 1);
     C(!gh_effect_event_free_radial_is_bound(effects, &source));
     put(group + 4, UINT32_MAX);
     C(!gh_effect_event_free_radial_is_bound(effects, &source));
     put(group + 4, counts[which]);
     effects->event_registered_41c = 0;
     C(!gh_effect_event_free_radial_is_bound(effects, &source));
     effects->event_registered_41c = 1;
     C(gh_effect_event_free_radial_is_bound(effects, &source));
   }
   uint32_t clock=0;gh_game_scene_aux profile={0};
   const gh_effects_frame_bindings bindings={.storage=storage,.work=&work,.init=init,
    .globals=&globals,.profile=&profile,.clock=ev32_test_clock,.clock_context=&clock,
    .atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.actors=&actors};
   gh_game_effects_frame frame={0};
   C(!gh_game_effects_frame_update_0030f228(&frame,&bindings));
   /* The first update advances the emitter clock to zero. */
   C(!w(source.payload+0x180));
   for (unsigned tick = 0; tick < row[0xc0]; ++tick) {
     C(!gh_game_effects_frame_update_0030f228(&frame, &bindings));
     for (unsigned bank = 0; bank < 32; bank++)
       C(!w(esp + 0x100000 + 4 * bank));
   }
   for(unsigned bank=0;bank<32;bank++)C(!w(esp+0x100000+4*bank));
   C(!gh_game_effects_frame_update_0030f228(&frame,&bindings));
   unsigned children=0;
   for(unsigned slot=0;slot<1024;slot++)if(w(esp+0x100000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31))){
    gh_effect_esp_view child;C(!gh_effect_create_esp_at(effects,slot,&child));
    C(child.initialized&&child.type==0&&child.record.bytes==row&&child.emitter_serial==source.serial);
    children++;
   }
   C(children==row[0xbc]); /* 3041B8 emits the entire burst. */
   C(!gh_game_effects_frame_update_0030f228(&frame,&bindings));
   /* EV32's ESP00 lifetime is -1. The emitter finishes first and
    * EventEffect::Quit sweeps the independent children by bank. */
   for (unsigned tick = 0; tick < 8 && (w(emit + 0x26000) & 0x80000000u); ++tick)
     C(!gh_game_effects_frame_update_0030f228(&frame, &bindings));
   C(!(w(emit + 0x26000) & 0x80000000u) && w(esp + 0x100000));
   unsigned cursor = 0;
   const gh_game_mt before = init->random;
   C(!gh_game_effect_sweep_003062a8(&storage, &cursor, 0, 6, 0, &pc));
   C(!gh_game_effect_sweep_003062a8(&storage, &cursor, 0, 6, 0, &pc));
   C(!memcmp(&before, &init->random, sizeof(before)));
   for (unsigned tick = 0; tick < 3; ++tick)
     C(!gh_game_effects_frame_update_0030f228(&frame, &bindings));
   for (unsigned bank = 0; bank < 32; bank++)
     C(!w(esp + 0x100000 + 4 * bank));
   C(!gh_effect_event_free_radial_is_bound(effects, &source));
  }else{
   C(w(row+4)==0xa00000);
   const gh_esp_create_bindings bindings={.storage=storage,.work=&work,.random=&init->random,
    .globals=&globals,.atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.actors=&actors};
   gh_esp_create_call particle={0};C(!gh_esp_create_begin_00300e30(&particle,0,source.serial));
   C(!gh_game_esp_create_00300e30(&particle,&bindings)&&particle.complete);
   gh_effect_esp_view child;C(!gh_effect_create_esp_at(effects,particle.slot,&child));
   C(child.initialized&&child.type==0x1a&&child.record.bytes==row);
   C(!gh_esp14_position_move_002fd610(effects,particle.slot,&child,0,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&!pc);
   uint8_t snapshot[0x400],copy[0x2f0];memcpy(snapshot,child.payload,sizeof(snapshot));
   memcpy(copy,row,sizeof(copy));gh_effect_esp_view forged=child;forged.record=(gh_effect_view){copy,sizeof(copy)};
   C(gh_esp14_position_move_002fd610(effects,particle.slot,&forged,0,1,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_EFFECT_UNSUPPORTED);
   C(pc==0x2fd610&&!memcmp(snapshot,child.payload,sizeof(snapshot)));
  }
  C(!gh_effect_create_begin_native_shutdown(effects));
  free(init);free(effects);free(emit);free(esp);
 }
 free(room);free(event);
 puts("PASS EV32 ESP1A radial movement and copy rejection, class 2 bursts of 25 and 3, delayed emission, stale source rejection and recycling");
}

static void test_r102_charge_sequence_owner(void)
{
 uint8_t bytes[0x16c8]={0};
 gh_title_player_view actor={.bytes=bytes,.size=sizeof(bytes),.original_vtable214=0x4479c8};
 gh_boot_work work={.room=0x102};
 put(bytes+0x2fc,0x02020000);put(bytes+0x564,0x20a);put(bytes+0x640,2);
 put(bytes+0x1644,0);bytes[0x1650]=5;bytes[0x1651]=2;
 const struct {uint8_t index,phase;int32_t mode;} cases[]={
  {0x1a,0,-1},{0x1a,1,0},{0x1c,4,-1}};
 for(unsigned i=0;i<sizeof(cases)/sizeof(*cases);++i){
  put(bytes+0x2f4,0x1a00u|((uint32_t)cases[i].phase<<16));
  const gh_effect_create_request request={.bank=0x58,.index=cases[i].index,
      .mode=cases[i].mode,.selector=-1,.actor=&actor};
  gh_effect_create_call call={0};
  C(gh_effect_create_actor_sequence_in_room_0014fb48(&call,&request,0x3f800000u,&work)==GH_EFFECT_OK);
  C(call.active&&!call.complete&&call.configuration_nested_scale==0x3f800000u);
  for(unsigned number=0;number<4;++number){
   if(number==2)continue;
   bytes[0x1651]=(uint8_t)number;memset(&call,0,sizeof(call));
   C(gh_effect_create_actor_sequence_in_room_0014fb48(&call,&request,0x3f800000u,&work)==GH_EFFECT_UNSUPPORTED);
   C(!call.active);
  }
  bytes[0x1651]=2;
  static const uint16_t wrong_rooms[]={0x100,0x101,0x103,0x104,0x200};
  for(unsigned room=0;room<sizeof(wrong_rooms)/sizeof(*wrong_rooms);++room){
   work.room=wrong_rooms[room];memset(&call,0,sizeof(call));
   C(gh_effect_create_actor_sequence_in_room_0014fb48(&call,&request,0x3f800000u,&work)==GH_EFFECT_UNSUPPORTED);
   C(!call.active);
  }
  work.room=0x102;memset(&call,0,sizeof(call));
  C(gh_effect_create_actor_sequence_in_room_0014fb48(&call,&request,0x3f800000u,NULL)==GH_EFFECT_UNSUPPORTED);
 }
}
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
typedef struct {gh_actor_model model;gh_game_player_factory*factory;gh_heap*heap;gh_game_world_light*light;gh_player_shared_vector vector;gh_player_child_tail child_tail;gh_game_player_child*publication;gh_core_save_view save;uint8_t*elf;size_t elf_size;} context;
static gh_player_init_status model_init(void*raw,gh_game_title_player*player,gh_boot_work*work,const gh_bundle_entry*md,const gh_bundle_entry*tm,uint32_t mode,int*original,uint32_t*frontier){context*c=raw;gh_actor_model_status e=gh_actor_model_initialize_00149738(&c->model,&player->view,work,c->factory->b.pools,md,tm,0,mode,GH_STATIC_BINARY32_REFERENCE,original);*frontier=c->model.frontier;return e?GH_PLAYER_INIT_UNSUPPORTED:GH_PLAYER_INIT_OK;}
static gh_title_player_status child_init(void*raw,gh_game_player_child*child,int*original,uint32_t*frontier){context*c=raw;if(!child->model.bound)C(!gh_actor_model_bind_packet_inputs(&child->model,c->heap,c->light->scalar+4));gh_title_player_status e=gh_game_player_child_initialize_00100378(child,original);if(e==GH_PLAYER_UNSUPPORTED&&child->frontier==0x100420)e=gh_game_player_child_finish_00100420(&c->child_tail,child,&c->vector,&c->publication,c->save,c->elf,c->elf_size,GH_STATIC_BINARY32_REFERENCE,original);*frontier=e?(c->child_tail.frontier?c->child_tail.frontier:child->frontier):0;return e;}
static void test_r100_item_and_roulette_player_effects(const void *core,size_t core_size,
 const gh_bundle *room,gh_actor_model *model,gh_title_player_view *player,gh_boot_work *work)
{
 const uint16_t original_room=work->room;
 const uint32_t original_state=w(player->bytes+0x2f4);
 const uint32_t original_boost=w(player->bytes+0x5fc);
 const struct {unsigned index;int32_t mode;uint16_t existing_room,excluded_room;} groups[]={
  {0x0e,-1,0x103,0x101},{0x19,-1,0x103,0x101},{0x2e,-1,0x103,0x101},
  {0x39,0,0x103,0x101},{0x4e,5,0x101,0x103},{0x25,3,0x003,0}};
 work->room=0x100;put(player->bytes+0x2f4,0x00012b00);
 for(unsigned group=0;group<sizeof(groups)/sizeof(groups[0]);++group){
  put(player->bytes+0x5fc,groups[group].index==0x4e?600:original_boost);
  uint8_t *esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);
  gh_game_effects *effects=calloc(1,sizeof(*effects));
  C(esp&&emitters&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,
    emitters,0x26060,core,core_size,room));
  gh_game_mt random;gh_game_mt_seed_0030f2b0(&random,123);
  gh_effect_create_bindings bindings={.storage={.effects=effects,.esp=esp,.emitters=emitters,
    .esp_bytes=0x100180,.emitter_bytes=0x26060},.work=work,.random=&random,.model=model};
  const gh_effect_create_request request={.bank=0,.index=groups[group].index,.actor=player,
    .mode=groups[group].mode,.selector=-1};
  gh_effect_create_call call={0};
  C(!gh_effect_create_begin(&call,&request));
  const gh_effect_status status=gh_game_effect_create_00306528(&call,&bindings);
  if(status)fprintf(stderr,"R100 Roulette effect%02X stage%u row%u frontier%08X\n",
    groups[group].index,call.stage,call.row,call.frontier);
  C(!status&&call.complete&&call.row);
  const gh_game_mt completed=random;
  C(!gh_game_effect_create_00306528(&call,&bindings)&&!memcmp(&random,&completed,sizeof(random)));
  unsigned bound=0;
  for(unsigned slot=0;slot<256;++slot){
   gh_effect_emitter_view view;
   const gh_effect_status emitter_status=gh_effect_create_emitter_at(effects,slot,&view);
   C(emitter_status==GH_EFFECT_OK||emitter_status==GH_EFFECT_UNSUPPORTED);
   if(emitter_status==GH_EFFECT_UNSUPPORTED)continue;
   if(!view.initialized)continue;
   work->room=groups[group].existing_room;
   const int existing=gh_effect_player_attachment_emitter_is_bound(&view);
   work->room=0x100;
   C(gh_effect_player_attachment_emitter_is_bound(&view)==existing);
   bound+=(unsigned)existing;
   if(groups[group].index==0x25){
    C(existing);
    gh_effect_emitter_view stale=view;stale.creator_identity=0;
    C(!gh_effect_player_attachment_emitter_is_bound(&stale));
    stale=view;stale.serial++;
    C(!gh_effect_player_attachment_emitter_is_bound(&stale));
    stale=view;stale.part=model->parts;
    C(!gh_effect_player_attachment_emitter_is_bound(&stale));
   }else{
    work->room=groups[group].excluded_room;
    C(!gh_effect_player_attachment_emitter_is_bound(&view));
   }
   work->room=0x100;
   if(existing){
    gh_effect_emitter_view foreign=view;foreign.selector=NULL;
    C(!gh_effect_player_attachment_emitter_is_bound(&foreign));
    gh_title_player_view other=*view.actor;other.original_vtable214=0;
    foreign=view;foreign.actor=&other;foreign.selector=&other;
    C(!gh_effect_player_attachment_emitter_is_bound(&foreign));
   }
  }
  if(!bound)fprintf(stderr,"R100 Roulette effect%02X returned%d rows%u occupancy%08X has no bound player emitter\n",
    groups[group].index,call.original_return,call.row,w(emitters+0x26000));
  C(bound&&!memcmp(&random,&completed,sizeof(random)));
  if(groups[group].index==0x25)C(bound==11);
  gh_game_effects *copied=malloc(sizeof(*copied));C(copied);*copied=*effects;
  struct gh_effect_native *native=effects->native;C(native);
  C(gh_effect_create_begin_native_shutdown(copied)==GH_EFFECT_ARGUMENT&&
    !copied->native_shutdown&&effects->native==native);free(copied);
  const uint32_t live_emitters=w(emitters+0x26000),live_esps=w(esp+0x100000);
  C(!gh_effect_create_begin_native_shutdown(effects)&&effects->native_shutdown&&!effects->native);
  C(!gh_effect_create_begin_native_shutdown(effects)&&w(emitters+0x26000)==live_emitters&&
    w(esp+0x100000)==live_esps);
  free(effects);free(esp);free(emitters);
 }
 work->room=original_room;put(player->bytes+0x2f4,original_state);put(player->bytes+0x5fc,original_boost);
 puts("PASS R100 item and Roulette player effects 0E/19/2E/39/4E: actual constructors, emitter consumers, identity exclusions and retry RNG");
}

typedef struct {gh_esp14_bindings bindings;gh_esp14_instance instance;unsigned reject,attempts;} core38_model_fixture;
static gh_effect_status core38_model_initialize(void *opaque,const gh_effect_esp_view *view,unsigned slot,
 uint32_t parameter,int *original,uint32_t *frontier)
{
 core38_model_fixture *f=opaque;++f->attempts;
 C(view->type==4&&view->actor&&view->selector==view->actor&&view->record.bytes[0x12e]==5&&
   view->record.bytes[0xbe]==0&&w(view->payload+0x23a)==0x00380000u&&!w(view->payload+0x10c));
 if(f->reject){f->reject=0;*frontier=0x2e64b0;return GH_EFFECT_UNSUPPORTED;}
 return gh_esp04_initialize_002e64b0(&f->instance,&f->bindings,view,slot,parameter,original,frontier);
}
static void test_r103_boss_throw_effects(gh_disc *disc,const void *core,size_t core_size,
 gh_actor_model *model,gh_title_player_view *player,gh_boot_work *work)
{
 const int16_t saved_room=work->room;
 const uint32_t saved_state=w(player->bytes+0x2f4),scale=w(player->bytes+0x114);
 size_t size,rn;
 uint8_t *em=load(disc,"em/em04.dat",&size),*rd=load(disc,"st1/r103.dat",&rn);
 gh_bundle room;C(!gh_bundle_open(rd,rn,&room)&&size>=0x1bc0&&w(em+0x1a94)<size);
 const gh_effect_view bank={em+w(em+0x1a94),size-w(em+0x1a94)};
 for(unsigned paired=0;paired<2;paired++){
  const size_t offset=w(em+(paired?0x1bb4:0x1bbc));
  C(offset<=size-0x20&&!memcmp(em+offset,"SEQ\0",4));
  const uint32_t table=w(em+offset+0x14);
  C((table>>16)==1&&(table&0xffff)<=size-offset-12);
  const uint8_t *record=em+offset+(table&0xffff);
  C(w(record)==UINT32_MAX&&record[7]==0x6c&&record[8]==(paired?0x3b:1)&&record[9]==0xff&&record[10]==1);
  const gh_effect_create_request request={.bank=record[7],.index=record[8],.actor=player,.mode=-1,.selector=-1};
  const unsigned count=paired?15:6;
  gh_effect_create_call call={0};
  work->room=0x103;
  put(player->bytes+0x2f4,0x10f01u|((1-paired)<<24));
  C(gh_effect_create_actor_sequence_0014fb48(&call,&request,scale)==GH_EFFECT_UNSUPPORTED&&!call.active);
  put(player->bytes+0x2f4,0x10f01u|(paired<<24));
  gh_game_mt random;gh_game_mt_seed_0030f2b0(&random,123);
  const gh_game_mt before=random;
  uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
  gh_game_effects *effects=calloc(1,sizeof(*effects));
  C(esp&&emit&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,&room)&&
    !gh_game_effects_register_204_00305758(effects,bank));
  gh_effect_create_bindings b={.storage={.effects=effects,.esp=esp,.emitters=emit,
    .esp_bytes=0x100180,.emitter_bytes=0x26060},.work=work,.model=model,.random=&random};
  gh_effect_view est;
  C(!gh_effect_est_at_00306030(effects,0x6c,request.index,&est)&&w(est.bytes+4)==count&&est.size>=16+count*0x2f0);
  C(!gh_effect_create_actor_sequence_0014fb48(&call,&request,scale));
  /* A bad late spark count rejects the whole group before part publication. */
  uint8_t *copies=(uint8_t *)est.bytes+16+(count-2)*0x2f0+0x18c;
  *copies^=1;
  C(gh_game_effect_create_00306528(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x3066d0&&
    !w(emit+0x26000)&&!memcmp(&random,&before,sizeof(random)));
  *copies^=1;
  call=(gh_effect_create_call){0};
  C(!gh_effect_create_actor_sequence_0014fb48(&call,&request,scale));
  work->room=0x102;
  C(gh_game_effect_create_00306528(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x3066d0&&
    !w(emit+0x26000)&&!memcmp(&random,&before,sizeof(random)));
  work->room=0x103;
  C(!gh_game_effect_create_00306528(&call,&b)&&call.complete&&call.row==count&&call.count==count);
  for(unsigned i=0;i<count;i++){
   gh_effect_emitter_view v;
   C(!gh_effect_create_emitter_at(effects,i,&v)&&v.initialized&&v.actor==player&&v.model==model&&
     v.part==model->parts+est.bytes[16+i*0x2f0+0xbe]&&gh_effect_player_attachment_emitter_is_bound(&v));
  }
  gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(emit);free(esp);
 }
 work->room=saved_room;put(player->bytes+0x2f4,saved_state);
 free(em);free(rd);
}

static void test_em0a_player_hold_impact(const void *core,size_t core_size,const gh_bundle *room,
 gh_actor_model *model,gh_title_player_view *player,gh_boot_work *work)
{
 const int16_t saved_room=work->room;
 const uint32_t saved_state=w(player->bytes+0x2f4);
 put(player->bytes+0x2f4,0x00030801u);
 gh_game_mt random;gh_game_mt_seed_0030f2b0(&random,123);
 uint8_t *esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);
 gh_game_effects *effects=calloc(1,sizeof(*effects));
 C(esp&&emitters&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,core_size,room));
 gh_effect_create_bindings bindings={.storage={.effects=effects,.esp=esp,.emitters=emitters,
   .esp_bytes=0x100180,.emitter_bytes=0x26060},.work=work,.model=model,.random=&random};
 const gh_effect_create_request request={.bank=0,.index=0x35,.mode=-1,.selector=-1,.actor=player};
 gh_effect_create_call call={0};
 C(!gh_effect_create_actor_sequence_0014fb48(&call,&request,w(player->bytes+0x114)));
 work->room=0x101;
 const gh_game_mt before=random;
 C(gh_game_effect_create_00306528(&call,&bindings)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x3066d0&&
   !memcmp(&random,&before,sizeof(random)));
 work->room=0x102;
 C(!gh_game_effect_create_00306528(&call,&bindings)&&call.complete&&call.original_return&&call.row==4&&call.count==4);
 const gh_game_mt after=random;
 C(!gh_game_effect_create_00306528(&call,&bindings)&&!memcmp(&random,&after,sizeof(random)));
 for(unsigned i=0;i<4;++i){
  gh_effect_emitter_view emitter;
  C(!gh_effect_create_emitter_at(bindings.storage.effects,i,&emitter)&&emitter.initialized&&
    emitter.actor==player&&emitter.selector==player&&emitter.model==bindings.model&&
    emitter.part==bindings.model->parts+(i<2?2:0)&&gh_effect_player_attachment_emitter_is_bound(&emitter));
  work->room=0x103;C(gh_effect_player_attachment_emitter_is_bound(&emitter));
  work->room=0x101;C(!gh_effect_player_attachment_emitter_is_bound(&emitter));
  work->room=0x102;
  emitter.part=bindings.model->parts+1;
  C(!gh_effect_player_attachment_emitter_is_bound(&emitter));
 }
 gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(emitters);free(esp);
 work->room=saved_room;put(player->bytes+0x2f4,saved_state);
}

static void test_r103_radial_effect(const void *core,size_t core_size,const gh_bundle *room,
 gh_actor_model *model,gh_title_player_view *player,gh_boot_work *work)
{
 const uint16_t old_room=work->room;const uint32_t old_state=w(player->bytes+0x2f4);
 const uint8_t active=player->bytes[0x1684];const uint32_t scale=w(player->bytes+0x114);
 const gh_effect_create_request request={.bank=0,.index=0x24,.mode=0,.selector=-1,.actor=player};
 gh_effect_create_call call={0};
 work->room=0x102;put(player->bytes+0x2f4,0x00011900);player->bytes[0x1684]=1;
 C(gh_effect_create_actor_sequence_in_room_0014fb48(&call,&request,scale,work)==GH_EFFECT_UNSUPPORTED);
 work->room=0x103;player->bytes[0x1684]=0;
 C(gh_effect_create_actor_sequence_in_room_0014fb48(&call,&request,scale,work)==GH_EFFECT_UNSUPPORTED);
 player->bytes[0x1684]=1;
 uint8_t *esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);gh_game_effects *effects=calloc(1,sizeof(*effects));
 C(esp&&emitters&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,core_size,room));
 gh_game_mt random;gh_game_mt_seed_0030f2b0(&random,123);const gh_game_mt original=random;
 gh_effect_create_bindings b={.storage={.effects=effects,.esp=esp,.emitters=emitters,.esp_bytes=0x100180,.emitter_bytes=0x26060},
   .work=work,.model=model,.random=&random};
 const gh_effect_view table=effects->resources[0].tbl1;uint8_t *copy=malloc(table.size);C(copy);
 memcpy(copy,table.bytes,table.size);copy[w(copy+0x24*4)+16+10*0x2f0+0x18c]^=1;
 effects->resources[0].tbl1=(gh_effect_view){copy,table.size};
 C(!gh_effect_create_actor_sequence_in_room_0014fb48(&call,&request,scale,work)&&
   gh_game_effect_create_00306528(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x3066d0&&
   !w(emitters+0x26000)&&!memcmp(&random,&original,sizeof(random)));
 effects->resources[0].tbl1=table;free(copy);call=(gh_effect_create_call){0};
 C(!gh_effect_create_actor_sequence_in_room_0014fb48(&call,&request,scale,work));
 C(!gh_game_effect_create_00306528(&call,&b)&&call.count==13);
 put(player->bytes+0x2f4,0);
 for(unsigned i=0;i<13;++i){
  gh_effect_emitter_view v;C(!gh_effect_create_emitter_at(effects,i,&v));
  C(v.initialized&&v.actor==player&&v.model==model&&gh_effect_player_attachment_emitter_is_bound(&v));
 }
 gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(emitters);free(esp);
 work->room=old_room;put(player->bytes+0x2f4,old_state);player->bytes[0x1684]=active;
}

static void test_devil_player_hold_effect(const void *core,size_t core_size,const gh_bundle *room,
 gh_actor_model *model,gh_title_player_view *player,gh_boot_work *work,const void *elf,size_t elf_size,
 uint16_t room_id)
{
 const uint16_t old_room=work->room;const uint32_t old_state=w(player->bytes+0x2f4);
 work->room=room_id;put(player->bytes+0x2f4,0x00010d01);
 const gh_effect_create_request request={.bank=0,.index=0x38,.mode=0,.selector=-1,.actor=player};
 const uint32_t scale=w(player->bytes+0x114);gh_effect_create_call call={0};
 C(gh_effect_create_actor_sequence_0014fb48(&call,&request,scale)==GH_EFFECT_UNSUPPORTED);
 for(unsigned variant=0;variant<4;++variant){
  put(player->bytes+0x2f4,(uint32_t[]){0x00000d01,0x00010c01,0x01010d01,0x00010d00}[variant]);
  C(gh_effect_create_actor_sequence_in_room_0014fb48(&call,&request,scale,work)==GH_EFFECT_UNSUPPORTED);
 }
 put(player->bytes+0x2f4,0x00010d01);work->room=0x103;
 C(gh_effect_create_actor_sequence_in_room_0014fb48(&call,&request,scale,work)==GH_EFFECT_UNSUPPORTED);
 work->room=room_id;
 uint8_t *esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);gh_game_effects *effects=calloc(1,sizeof(*effects));
 C(esp&&emitters&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,core_size,room));
 gh_game_mt random;gh_game_mt_seed_0030f2b0(&random,123);const gh_game_mt original=random;
 gh_effect_create_bindings b={.storage={.effects=effects,.esp=esp,.emitters=emitters,.esp_bytes=0x100180,.emitter_bytes=0x26060},
   .work=work,.model=model,.random=&random};
 /* A copied, corrupt original row must fail before reserving an emitter or drawing MT. */
 const gh_effect_view table=effects->resources[0].tbl1;uint8_t *copy=malloc(table.size);C(copy);
 memcpy(copy,table.bytes,table.size);copy[w(copy+0x38*4)+16+0x128]=1;
 effects->resources[0].tbl1=(gh_effect_view){copy,table.size};
 C(!gh_effect_create_actor_sequence_in_room_0014fb48(&call,&request,scale,work)&&
   gh_game_effect_create_00306528(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x3066d0&&
   !w(emitters+0x26000)&&!memcmp(&random,&original,sizeof(random)));
 effects->resources[0].tbl1=table;free(copy);call=(gh_effect_create_call){0};
 C(!gh_effect_create_actor_sequence_in_room_0014fb48(&call,&request,scale,work));
 const unsigned parts=model->parts_allocated;model->parts_allocated=2;
 const gh_effect_status paused=gh_game_effect_create_00306528(&call,&b);model->parts_allocated=parts;
 C(paused==GH_EFFECT_BOUNDS&&call.frontier==0x303a30&&call.row==0&&call.stage==3);
 gh_game_mt expected=original;uint32_t draws[7]={0,0,1,5,1,3,3};
 for(unsigned i=0;i<7;++i)if(!draws[i])C(!gh_game_mt_next_0030f348(&expected,&draws[i]));
 const gh_effect_status resumed=gh_game_effect_create_00306528(&call,&b);
 if(resumed||!call.complete||memcmp(&random,&expected,sizeof(random)))
  fprintf(stderr,"CORE38 resume status%d frontier%08X row%u/%u stage%u complete%u MT%u/%u\n",
   resumed,call.frontier,call.row,call.count,call.stage,call.complete,random.index,expected.index);
 C(!resumed&&call.complete&&call.count==7&&call.row==7&&
   !memcmp(&random,&expected,sizeof(random)));
 for(unsigned i=0;i<7;++i){
  gh_effect_emitter_view view;C(!gh_effect_create_emitter_at(effects,i,&view)&&view.initialized&&
    view.actor==player&&view.selector==player&&view.model==model&&w(view.payload+0x18c)==0x00380000u&&
    w(view.payload+0x220)==draws[i]&&
    gh_effect_player_attachment_emitter_is_bound(&view));
  put(player->bytes+0x2f4,0);C(gh_effect_player_attachment_emitter_is_bound(&view));
  put(player->bytes+0x2f4,0x00010d01);
  work->room=0x103;C(!gh_effect_player_attachment_emitter_is_bound(&view));work->room=room_id;
 }
 C(!gh_game_effect_create_00306528(&call,&b)&&!memcmp(&random,&expected,sizeof(random)));
 gh_effects_frame_globals globals={0};gh_display_state display={0};
 gh_game_scene_tables actors={0};
 gh_camera_envelope envelope={0};uint32_t envelope_pc=0;
 gh_game_camera camera_identity={0};gh_game_pl_camera camera={0};
 C(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size)&&
   !gh_game_camera_envelope_from_elf(&envelope,elf,elf_size,&envelope_pc)&&
   !gh_effect_create_bind_frame_globals(effects,&globals)&&
   !gh_scene_actors_0012e670(&actors,room)&&!gh_effect_create_bind_frame_actors(effects,&actors)&&
   !gh_display_state_from_elf(&display,elf,elf_size)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff)&&
   !gh_game_camera_construct_pl_00139bc8(&camera,&camera_identity,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 const gh_esp_create_bindings create_bind={.storage=b.storage,.work=work,.random=&random,.globals=&globals,.atan_coeff=envelope.atan_coeff,.actors=&actors,
   .policy=GH_STATIC_BINARY32_REFERENCE};
 const gh_esp_update_bindings update_bind={.storage=b.storage,.work=work,.random=&random,.globals=&globals,.atan_coeff=envelope.atan_coeff,
   .policy=GH_STATIC_BINARY32_REFERENCE,.camera=&camera,.active_camera=&camera_identity,.display=&display};
 for(unsigned i=0;i<2;++i){
  gh_effect_emitter_view emitter;C(!gh_effect_create_emitter_at(effects,i,&emitter));
  uint32_t esp_seed;C(!gh_game_mt_next_0030f348(&expected,&esp_seed));
  gh_esp_create_call create={0};
  C(!gh_esp_create_begin_00300e30(&create,i,emitter.serial)&&
    !gh_game_esp_create_00300e30(&create,&create_bind)&&create.complete&&
    w(emitter.payload+0x220)==esp_seed&&!memcmp(&random,&expected,sizeof(random)));
  gh_effect_esp_view view;C(!gh_effect_create_esp_at(effects,create.slot,&view)&&view.initialized&&view.type==7&&
    view.record.bytes==emitter.record.bytes&&view.actor==player&&view.selector==player&&
    gh_effect_esp_type7_record_bound(effects,&view)&&
    w(view.payload+0x2b0)==(i?0x3cccccccu:0x3c23d70au)&&
    w(view.payload+0x2b4)==w(view.payload+0x2b0)&&!w(view.payload+0x2bc)&&!w(view.payload+0x2c8)&&
    !w(view.payload+0x2d0)&&view.payload[0x2cc]==(i?30:10)&&view.payload[0x2ce]==3);
  gh_effect_esp_view forged=view;++forged.serial;C(!gh_effect_esp_type7_record_bound(effects,&forged));
  forged=view;forged.selector=NULL;C(!gh_effect_esp_type7_record_bound(effects,&forged));
  forged=view;forged.record.bytes+=0x2f0;C(!gh_effect_esp_type7_record_bound(effects,&forged));
  put(view.payload+0x10c,1);C(!gh_effect_esp_type7_record_bound(effects,&view));put(view.payload+0x10c,0);
  const uint32_t old_seed=w(view.payload+0x220);gh_esp_update_call update={0};camera.constructed=0;
  const gh_effect_status blocked=gh_game_esp_update_002fbed0(&update,&update_bind,create.slot,view.serial);
  if(blocked!=GH_EFFECT_ARGUMENT||update.frontier!=0x138470||update.stage!=16)
   fprintf(stderr,"CORE38 ESP7 row%u blocked%d pc%08X stage%u complete%u retired%u\n",i,blocked,update.frontier,update.stage,update.complete,update.retired);
  C(blocked==GH_EFFECT_ARGUMENT&&
    update.frontier==0x138470&&update.stage==16);
  const uint32_t retained_clock=w(view.payload+0x234);camera.constructed=1;
  const gh_effect_status updated=gh_game_esp_update_002fbed0(&update,&update_bind,create.slot,view.serial);
  if(updated||!update.complete||!globals.distortion_ready_61b644||w(view.payload+0x234)!=retained_clock||w(view.payload+0x220)!=old_seed)
   fprintf(stderr,"CORE38 ESP7 row%u update%d pc%08X step%u complete%u ready%u clock%08X/%08X seed%08X/%08X\n",
    i,updated,update.frontier,update.stage,update.complete,globals.distortion_ready_61b644,
    w(view.payload+0x234),retained_clock,w(view.payload+0x220),old_seed);
  C(!updated&&update.complete&&
    globals.distortion_ready_61b644&&w(view.payload+0x234)==retained_clock&&w(view.payload+0x220)==old_seed&&
    !memcmp(&random,&expected,sizeof(random)));
  uint32_t pc;float world[4];C(!gh_effect_node_world_position_native(effects,0,create.slot,view.serial,world,
    GH_STATIC_BINARY32_REFERENCE,&pc)&&isfinite(world[0])&&isfinite(world[1])&&isfinite(world[2]));
  C(!gh_game_esp_create_00300e30(&create,&create_bind)&&!memcmp(&random,&expected,sizeof(random))&&
    !gh_effect_create_esp_abort_native(effects,create.slot,view.serial));
 }
 uint8_t model_serial=0;const float model_rate=1;
 for(unsigned row=5;row<7;++row){
  gh_effect_emitter_view emitter;C(!gh_effect_create_emitter_at(effects,row,&emitter));
  core38_model_fixture f={.reject=1,.bindings={.model={.pools=model->pools,.work=work,.factory_serial=&model_serial,
    .packet_heap=model->packet_heap,.fog_rgb=model->borrowed_fog_rgb,.canonical_rate=&model_rate,
    .policy=GH_STATIC_BINARY32_REFERENCE},.effects=effects,.atan_coeff=envelope.atan_coeff}};
  const gh_esp14_provider provider={.context=&f,.initialize=core38_model_initialize};
  gh_esp_create_bindings native=create_bind;native.model_effect=&provider;gh_esp_create_call create={0};
  C(!gh_esp_create_begin_00300e30(&create,row,emitter.serial)&&
    gh_game_esp_create_00300e30(&create,&native)==GH_EFFECT_UNSUPPORTED&&create.frontier==0x2e64b0&&
    create.stage==10&&f.attempts==1&&!memcmp(&random,&expected,sizeof(random)));
  const uint32_t serial=create.serial,source_seed=w(emitter.payload+0x220);
  const gh_effect_status resumed=gh_game_esp_create_00300e30(&create,&native);
  if(resumed)fprintf(stderr,"CORE38 ESP4 row%u status%d pc%08X providerStage%u childStage%u modelpc%08X\n",
    row,resumed,create.frontier,f.instance.stage,f.instance.child.model.stage,f.instance.child.model.frontier);
  C(!resumed&&create.complete&&create.serial==serial&&f.attempts==2&&f.instance.complete&&
    f.instance.child.handle&&f.instance.child.model.parts_ready&&w(emitter.payload+0x220)==source_seed&&
    !memcmp(&random,&expected,sizeof(random)));
  gh_effect_esp_view view;C(!gh_effect_create_esp_at(effects,create.slot,&view)&&view.initialized&&view.type==4&&
    view.record.bytes==emitter.record.bytes&&gh_effect_model_esp_actor_is_bound(effects,&view));
  gh_esp_update_call update={0};uint32_t pc=0;
  const gh_effect_status model_move=gh_esp14_model_move_002b8850(&f.instance.child,work,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(model_move)fprintf(stderr,"CORE38 ESP4 row%u modelMove%d pc%08X\n",row,model_move,pc);
  C(!model_move);
  const gh_effect_status base_move=gh_game_esp_update_002fbed0(&update,&update_bind,create.slot,view.serial);
  if(base_move)fprintf(stderr,"CORE38 ESP4 row%u baseMove%d pc%08X stage%u\n",row,base_move,update.frontier,update.stage);
  C(!base_move);
  const gh_effect_status after_base=gh_esp04_move_after_base_002e6868(&f.instance,&f.bindings,&view,1,&pc);
  if(after_base)fprintf(stderr,"CORE38 ESP4 row%u afterBase%d pc%08X\n",row,after_base,pc);
  C(!after_base);
  C(!gh_esp14_trans_002f2758(&f.instance,&view,&pc)&&
    !gh_esp14_model_dispose(&f.instance.child)&&
    !gh_effect_create_esp_abort_native(effects,create.slot,view.serial)&&
    !memcmp(&random,&expected,sizeof(random)));
 }
 gh_effect_create_forget_on_owner_destroy(effects);free(esp);free(emitters);free(effects);
 work->room=old_room;put(player->bytes+0x2f4,old_state);
 printf("PASS Devil/PL00 CORE38 room%03X seven original EST rows, typed consumers, exclusions, corruption rejection and constructor retry MT\n",room_id);
}

static void test_r105_em00_trail(gh_disc *disc, gh_heap *heap, const void *core, size_t core_size)
{
    size_t room_size, enemy_size;
    uint8_t *room_data=load(disc,"st1/r105.dat",&room_size);
    uint8_t *enemy_data=load(disc,"em/em00.dat",&enemy_size);
    gh_bundle room;
    gh_room_pools pools={0};
    gh_boot_work work={.room=0x105};
    gh_game_title_player enemy={0};
    int original=0;
    C(!gh_bundle_open(room_data,room_size,&room));
    C(!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
    C(!gh_enemy202_allocate_003130e0(&enemy,heap,&work,&original)&&original);
    const uint16_t kind=0x202;
    memcpy(enemy.view.bytes+0x2fe,&kind,2);
    put(enemy.view.bytes+0x564,0x200);
    gh_object_view resource={.bytes=enemy_data,.kind=0x202,.size=enemy_size,
        .file_extent=enemy_size,.file_extent_known=1};
    uint32_t fog=0;
    gh_enemy_model loaded={0};
    C(!gh_enemy_model_initialize_00208268(&loaded,&enemy.view,&resource,&work,&pools,
        heap,&fog,GH_STATIC_BINARY32_REFERENCE,&original)&&original&&loaded.model.parts_ready);
    C(loaded.resource==enemy_data&&loaded.geometry.bytes==enemy_data+loaded.geometry.offset&&
        loaded.geometry.size&&loaded.texture.bytes==enemy_data+loaded.texture.offset&&loaded.texture.size);
    gh_actor_model *model=&loaded.model;
    C(model->work==&work&&model->root.bytes==enemy.view.bytes&&model->part_count>25);
    /* The original disk model is positioned in the observed constructor state. */
    put(enemy.view.bytes+0x2f4,0x00011500u);
    put(enemy.view.bytes+0x114,0x3f851eb8u);

    uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
    gh_game_effects *effects=calloc(1,sizeof(*effects));
    C(esp&&emit&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,
        emit,0x26060,core,core_size,&room));
    gh_effect_view est;
    C(!gh_effect_est_at_00306030(effects,0x58,0x46,&est)&&w(est.bytes)==0x545345&&
        w(est.bytes+4)==6&&est.size>=16+6*0x2f0);
    gh_game_mt random;
    gh_game_mt_seed_0030f2b0(&random,0x105);
    gh_game_mt initial=random;
    gh_effect_create_bindings bindings={.storage={.effects=effects,.esp=esp,.emitters=emit,
        .esp_bytes=0x100180,.emitter_bytes=0x26060},.work=&work,.random=&random,.model=model};
    gh_effect_create_request request={.bank=0x58,.index=0x46,.actor=&enemy.view,.mode=0,.selector=-1};
    gh_effect_create_call call={0};
    gh_boot_work other_room={.room=0x100};
    gh_boot_work other_owner={.room=0x105};
    C(gh_effect_create_actor_sequence_0014fb48(&call,&request,0x3f851eb8u)==GH_EFFECT_UNSUPPORTED);
    C(gh_effect_create_actor_sequence_in_room_0014fb48(&call,&request,0x3f851eb8u,&other_room)==GH_EFFECT_UNSUPPORTED);
    C(!call.active&&!w(emit+0x26000)&&!memcmp(&random,&initial,sizeof(random)));
    C(!gh_effect_create_actor_sequence_in_room_0014fb48(&call,&request,0x3f851eb8u,&work));
    bindings.work=&other_owner;
    C(gh_game_effect_create_00306528(&call,&bindings)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x3066d0);
    C(!w(emit+0x26000)&&!memcmp(&random,&initial,sizeof(random)));

    bindings.work=&work;
    gh_effect_create_call valid={0};
    C(!gh_effect_create_actor_sequence_in_room_0014fb48(&valid,&request,0x3f851eb8u,&work));
    C(!gh_game_effect_create_00306528(&valid,&bindings)&&valid.complete&&valid.row==6&&
        valid.original_return==1&&w(emit+0x26000)==0xfc000000u);
    const uint8_t parts[]={25,24,21,20,24,21};
    const uint8_t children[]={0x12,0x20,0x12,0x20,0x1a,0x1a};
    for(unsigned i=0;i<6;++i){
        gh_effect_emitter_view view;
        const uint8_t *row=est.bytes+16+i*0x2f0;
        C(!gh_effect_create_emitter_at(effects,i,&view)&&view.initialized&&view.record.bytes==row&&
            view.actor->bytes==enemy.view.bytes&&view.model==model&&view.part==&model->parts[parts[i]]&&
            row[0xbe]==parts[i]&&row[0x133]==children[i]);
    }
    gh_effect_create_forget_on_owner_destroy(effects);
    C(!gh_enemy_model_release_prefix(&loaded)&&!gh_game_title_player_release(&enemy));
    C(!gh_game_room_pools_release(&pools));
    free(effects);free(emit);free(esp);free(enemy_data);free(room_data);
    puts("PASS R105 EM00 CORE 58:46: six original EST rows, live model attachment, room and owner rejection");
}

/* Actual registered CORE58 ambient source, isolated from attack emitters. */
static void test_registered_actor_ambient(const void *core,size_t core_size,
 const gh_bundle *room,gh_enemy_entry *entry,unsigned member)
{
 gh_title_player_view *actor=&entry->object.view;
 gh_actor_model *model=&entry->initialize.model.model;
 C(gh_effect_enemy_ambient_member(model,actor)==member);
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 gh_game_effects *effects=calloc(1,sizeof(*effects));
 C(esp&&emit&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,
   emit,0x26060,core,core_size,room));
 gh_effect_view est;C(!gh_effect_est_at_00306030(effects,0x58,member,&est)&&
   est.bytes&&w(est.bytes)==0x545345&&w(est.bytes+4)==2&&est.size>=16+2*0x2f0);
 for(unsigned i=0;i<2;++i){const uint8_t *r=est.bytes+16+i*0x2f0;
  C(r[0xbe]==4&&r[0x133]==0);
 }
 gh_game_mt random;gh_game_mt_seed_0030f2b0(&random,0x58c);gh_game_mt oracle=random;
 gh_effect_create_bindings b={.storage={.effects=effects,.esp=esp,.emitters=emit,
   .esp_bytes=0x100180,.emitter_bytes=0x26060},.work=entry->b.work,.model=model};
 const gh_effect_create_request request={.bank=0x58,.index=member,.actor=actor,
   .mode=4,.selector=-1};
 /* Original Work5D8 suppression returns before model/MT providers and
  * before reserving either real emitter. Restore the shared owner Work. */
 const uint32_t saved_work5d8=w((uint8_t*)entry->b.work+0x5d8);
 put((uint8_t*)entry->b.work+0x5d8,saved_work5d8|0x10000000u);
 gh_effect_create_bindings suppressed_bindings=b;
 suppressed_bindings.model=NULL;suppressed_bindings.random=NULL;
 gh_effect_create_call suppressed={0};C(!gh_effect_create_begin(&suppressed,&request));
 suppressed.configuration_nested_scale=w(actor->bytes+0x114);
 C(!gh_game_effect_create_00306528(&suppressed,&suppressed_bindings)&&
   suppressed.complete&&suppressed.original_return==1&&!suppressed.row&&
   !w(emit+0x26000)&&!w(esp+0x100000)&&!memcmp(&random,&oracle,sizeof(random)));
 put((uint8_t*)entry->b.work+0x5d8,saved_work5d8);
 for(unsigned i=0;i<3;++i){
  gh_effect_create_request invalid=request;gh_title_player_view foreign=*actor;
  if(i==0)invalid.mode=3;if(i==1)invalid.selector=0;if(i==2)invalid.actor=&foreign;
  gh_effect_create_call rejected={0};C(!gh_effect_create_begin(&rejected,&invalid));
  rejected.configuration_nested_scale=w(actor->bytes+0x114);b.random=&random;
  C(gh_game_effect_create_00306528(&rejected,&b)==GH_EFFECT_UNSUPPORTED&&
    !w(emit+0x26000)&&!memcmp(&random,&oracle,sizeof(random)));
 }
 b.random=NULL;
 gh_effect_create_call call={0};C(!gh_effect_create_begin(&call,&request));
 call.configuration_nested_scale=w(actor->bytes+0x114);
 /* The real first record requests global MT. Its reserved slot survives
  * missing-provider retries; neither the EST nor its seed is fabricated. */
 C(!est.bytes[16+0x28e]);
 C(gh_game_effect_create_00306528(&call,&b)==GH_EFFECT_UNSUPPORTED&&
   call.frontier==0x31cfe0&&call.stage==2&&call.row==0&&call.slot==0);
 C(w(emit+0x26000)==0x80000000u&&!memcmp(&random,&oracle,sizeof(random)));
 for(unsigned i=0;i<2;++i)C(gh_game_effect_create_00306528(&call,&b)==GH_EFFECT_UNSUPPORTED&&
   call.frontier==0x31cfe0&&call.stage==2&&call.row==0&&call.slot==0&&
   w(emit+0x26000)==0x80000000u&&!memcmp(&random,&oracle,sizeof(random)));
 b.random=&random;
 const gh_effect_status status=gh_game_effect_create_00306528(&call,&b);
 if(status)fprintf(stderr,"EM0A ambient status%u pc%08X stage%u row%u\n",status,call.frontier,call.stage,call.row);
 C(!status&&call.complete&&call.row==2&&call.original_return==1&&w(emit+0x26000)==0xc0000000u);
 for(unsigned i=0;i<2;++i){
  const uint8_t *r=est.bytes+16+i*0x2f0;uint32_t seed=r[0x28e];
  if(!seed)C(!gh_game_mt_next_0030f348(&oracle,&seed));
  gh_effect_emitter_view v;C(!gh_effect_create_emitter_at(effects,i,&v)&&v.initialized&&
    v.actor==actor&&v.selector==actor&&v.model==model&&v.part==model->parts+4&&
    v.record.bytes==r&&w(v.payload+0x110)==4&&w(v.payload+0x18c)==(member<<16|0x58u)&&
    w(v.payload+0x220)==seed&&gh_effect_enemy_light_emitter_is_bound(effects,&v));
  gh_effect_emitter_view bad=v;++bad.serial;C(!gh_effect_enemy_light_emitter_is_bound(effects,&bad));
  bad=v;bad.part=model->parts+3;C(!gh_effect_enemy_light_emitter_is_bound(effects,&bad));
  bad=v;bad.selector=NULL;C(!gh_effect_enemy_light_emitter_is_bound(effects,&bad));
 }
 /* 268768 removes only kind4 attachments of this actual actor. A cold
  * source-row tuple cannot replace the issued allocation witness. */
 b.storage.actor_match=gh_effect_create_actor_match;b.storage.context=effects;
 uint32_t release_pc=0;unsigned release_slot=0;
 const uint32_t profile=w(emit+0x18c),flags0=w(emit+0x114),flags1=w(emit+0x260+0x114);
 put(emit+0x18c,0x000d0058u);
 C(gh_game_effect_release_00306200(&b.storage,actor,4,2,&release_pc,&release_slot)==GH_EFFECT_UNSUPPORTED&&
   release_pc==0x302918&&release_slot==0&&w(emit+0x114)==flags0&&w(emit+0x260+0x114)==flags1&&
   !memcmp(&random,&oracle,sizeof(random)));
 put(emit+0x18c,profile);
 gh_title_player_view foreign_actor=*actor;uint8_t foreign_bytes[0x214]={0};foreign_actor.bytes=foreign_bytes;foreign_actor.size=sizeof(foreign_bytes);
 C(!gh_game_effect_release_00306200(&b.storage,&foreign_actor,4,2,&release_pc,&release_slot)&&
   w(emit+0x114)==flags0&&w(emit+0x260+0x114)==flags1);
 C(!gh_game_effect_release_00306200(&b.storage,actor,4,2,&release_pc,&release_slot)&&
   w(emit+0x114)==(flags0|0x40000000u)&&w(emit+0x260+0x114)==(flags1|0x40000000u)&&
   w(emit+0x26000)==0xc0000000u&&!memcmp(&random,&oracle,sizeof(random)));
 C(!gh_game_effect_release_00306200(&b.storage,actor,4,2,&release_pc,&release_slot)&&
   w(emit+0x114)==(flags0|0x40000000u)&&w(emit+0x260+0x114)==(flags1|0x40000000u)&&
   !memcmp(&random,&oracle,sizeof(random)));
 if(member==0xb){
  /* Original mode3 ends with base vtable stores before resource/model free.
   * The same pooled allocation/part still owns this already-issued node. */
  const uint8_t published=entry->published;const uint32_t vtable=w(actor->bytes+0x214);
  entry->published=0;put(actor->bytes+0x214,0x41eaf0);
  C(!gh_enemy_entry_model_has_registered_resource(model));
  gh_effect_emitter_view retained;C(!gh_effect_create_emitter_at(effects,0,&retained));
  float matrix[16];uint32_t pc=0;
  const gh_effect_status status=gh_effect_node_world_matrix_native(effects,1,0,retained.serial,matrix,GH_STATIC_BINARY32_REFERENCE,&pc);
  printf("ambient issued MD%u retirement node status%u pc%08X\n",entry->initialize.model.occurrence,status,pc);fflush(stdout);
  C(!status&&!memcmp(&random,&oracle,sizeof(random)));
  /* The retired entry's resource descriptor is no longer this node's input;
   * the original captured registration/MD and actual native part still live. */
  const gh_object_view retained_resource=entry->resource;entry->resource=(gh_object_view){0};
  C(!gh_effect_node_world_matrix_native(effects,1,0,retained.serial,matrix,GH_STATIC_BINARY32_REFERENCE,&pc));
  entry->resource=retained_resource;
  entry->published=published;put(actor->bytes+0x214,vtable);
  const uint8_t ready=model->ready;model->ready=0;
  C(gh_effect_create_emitter_at(effects,0,&retained)==GH_EFFECT_UNSUPPORTED);model->ready=ready;
  /* A genuine native registry erase/re-add at the same actor/owner address
   * makes a valid new registration, but never renews this issued node. */
  const uint32_t old_handle=entry->handle;
  C(!gh_room_object_unregister(entry->b.pools,old_handle,entry)&&
    !gh_room_object_register(entry->b.pools,&entry->object,entry,GH_ROOM_OBJECT_ENEMY,9,&entry->handle));
  C(entry->handle!=old_handle&&gh_enemy_entry_model_has_registered_resource(model));
  C(gh_effect_create_emitter_at(effects,0,&retained)==GH_EFFECT_UNSUPPORTED&&
    !memcmp(&random,&oracle,sizeof(random)));
 }
 C(!memcmp(&random,&oracle,sizeof(random)));
 for(unsigned i=0;i<2;++i)C(!gh_game_effect_create_00306528(&call,&b)&&
   !memcmp(&random,&oracle,sizeof(random))&&w(emit+0x26000)==0xc0000000u);
 /* Pause a second real invocation before its first seed. Replacing the
  * pinned source at the same address/extent must not renew the old owner. */
 gh_effect_create_call pending={0};C(!gh_effect_create_begin(&pending,&request));
 pending.configuration_nested_scale=w(actor->bytes+0x114);b.random=NULL;
 C(gh_game_effect_create_00306528(&pending,&b)==GH_EFFECT_UNSUPPORTED&&
   pending.frontier==0x31cfe0&&pending.stage==2&&pending.row==0&&pending.slot==2);
 uint8_t *saved_emit=malloc(0x26060),*saved_esp=malloc(0x100180);C(saved_emit&&saved_esp);
 memcpy(saved_emit,emit,0x26060);memcpy(saved_esp,esp,0x100180);
 const gh_object_view admitted=entry->resource;
 gh_game_objects *holder=entry->resource_from_room?entry->b.room_objects:entry->b.global_objects;
 C(holder&&admitted.source.owner==holder&&
   !gh_game_objects_validate_source(holder,&admitted.source,admitted.bytes,admitted.file_extent));
 int added=0;gh_object_view replacement;
 C(!gh_game_objects_add_pinned_001fece0(holder,admitted.kind,admitted.bytes,admitted.size,&added)&&added&&
   !gh_game_objects_set_file_extent(holder,admitted.kind,admitted.bytes,admitted.file_extent)&&
   !gh_game_objects_find(holder,admitted.kind,&replacement)&&
   replacement.bytes==admitted.bytes&&replacement.file_extent==admitted.file_extent&&
   replacement.source.generation!=admitted.source.generation&&
   !gh_game_objects_validate_source(holder,&replacement.source,replacement.bytes,replacement.file_extent)&&
   gh_game_objects_validate_source(holder,&admitted.source,admitted.bytes,admitted.file_extent));
 entry->resource=replacement;
 C(gh_enemy_entry_model_has_registered_resource(model));
 gh_effect_emitter_view stale_view;
 C(gh_effect_create_emitter_at(effects,0,&stale_view)==GH_EFFECT_UNSUPPORTED);
 entry->resource=admitted;
 b.random=&random;
 const unsigned stale_member=gh_effect_enemy_ambient_member(model,actor);
 const gh_effect_status stale_status=gh_game_effect_create_00306528(&pending,&b);
 const int same_random=!memcmp(&random,&oracle,sizeof(random));
 const int same_nodes=!memcmp(saved_emit,emit,0x26060)&&!memcmp(saved_esp,esp,0x100180);
 fprintf(stderr,"AMBIENT_SOURCE_REPLACED old%llu new%llu same_address1 same_extent1 member%u status%u pc%08X stage%u row%u MTsame%d nodesSame%d\n",
   (unsigned long long)admitted.source.generation,(unsigned long long)replacement.source.generation,
   stale_member,stale_status,pending.frontier,pending.stage,pending.row,same_random,same_nodes);
 C(!stale_member&&stale_status==GH_EFFECT_UNSUPPORTED&&pending.frontier==0x303a30&&
   pending.stage==2&&!pending.row&&pending.slot==2&&same_random&&same_nodes);
 for(unsigned retry=0;retry<2;++retry)C(gh_game_effect_create_00306528(&pending,&b)==GH_EFFECT_UNSUPPORTED&&
   pending.frontier==0x303a30&&pending.stage==2&&!pending.row&&
   !memcmp(&random,&oracle,sizeof(random))&&!memcmp(saved_emit,emit,0x26060)&&!memcmp(saved_esp,esp,0x100180));
 gh_effect_create_call fresh={0};C(!gh_effect_create_begin(&fresh,&request));
 fresh.configuration_nested_scale=w(actor->bytes+0x114);
 C(gh_game_effect_create_00306528(&fresh,&b)==GH_EFFECT_UNSUPPORTED&&fresh.frontier==0x303a30&&!fresh.stage&&
   !memcmp(&random,&oracle,sizeof(random))&&!memcmp(saved_emit,emit,0x26060)&&!memcmp(saved_esp,esp,0x100180));
 /* Even a valid witness for these bytes in another holder is not this
  * constructor's room/global source. */
 gh_stage_slots foreign_slots={0};gh_game_objects *foreign=NULL;gh_object_view foreign_source;
 C(!gh_game_objects_create(&foreign_slots,1,&foreign)&&!gh_stage_slots_reset(&foreign_slots,NULL)&&
   !gh_game_objects_add_pinned_001fece0(foreign,admitted.kind,admitted.bytes,admitted.size,&added)&&added&&
   !gh_game_objects_set_file_extent(foreign,admitted.kind,admitted.bytes,admitted.file_extent)&&
   !gh_game_objects_find(foreign,admitted.kind,&foreign_source)&&
   !gh_game_objects_validate_source(foreign,&foreign_source.source,admitted.bytes,admitted.file_extent));
 entry->resource.source=foreign_source.source;
 C(!gh_effect_enemy_ambient_member(model,actor)&&
   gh_game_effect_create_00306528(&pending,&b)==GH_EFFECT_UNSUPPORTED&&pending.frontier==0x303a30&&
   !memcmp(&random,&oracle,sizeof(random))&&!memcmp(saved_emit,emit,0x26060)&&!memcmp(saved_esp,esp,0x100180));
 entry->resource=admitted;gh_game_objects_destroy(foreign);free(saved_emit);free(saved_esp);
 gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(emit);free(esp);
 /* The isolated old consumers are gone. Reset only the enclosing fixture's
  * resource witness so its independent charge tests use the current holder. */
 entry->resource.source=replacement.source;
 C(gh_effect_enemy_ambient_member(model,actor)==member);
 printf("PASS registered MD%u CORE58:%02X two real part4/type0 emitters: mode4, serial/part/selector exclusions, missing-MT retry, original seed order and Work5D8 suppression without providers\n",entry->initialize.model.occurrence,member);
 puts("PASS ambient source: real valid same-address/extent A-to-B replacement rejects old pending and fresh calls before MT/nodes; foreign-holder witness rejected");
}

/* Real shared EM02 charge owner in the R102 gate. This fixture intentionally
 * keeps the same room, model, EST and emitter storage alive through ESP18's
 * camera range check, so the type-23 shake is exercised end to end. */
static void test_r102_charge_sequence(gh_disc *disc,gh_heap *heap,const void *core,
 size_t core_size,const void *elf,size_t elf_size)
{
 size_t room_size,enemy_size;
 uint8_t *room_data=load(disc,"st1/r102.dat",&room_size);
 uint8_t *enemy_data=load(disc,"em/em02.dat",&enemy_size);
 gh_bundle room;gh_room_pools pools={0};gh_boot_work work={.room=0x102,.canonical_rate574=1};
 put((uint8_t*)&work+0x5e4,0x20000000);
 C(!gh_bundle_open(room_data,room_size,&room)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*objects;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&
   !gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
 int added,original=0;C(!gh_game_objects_add_pinned_001fece0(objects,0x202,enemy_data,enemy_size,&added)&&added&&
   !gh_game_objects_set_file_extent(objects,0x202,enemy_data,enemy_size));
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);
 C(!gh_game_enemy_reset_00290230(init));
 uint8_t save_bytes[GH_CORE_SAVE_BYTES]={0},scenario=0,serial=0;uint32_t fog=0;
 gh_core_save_view save={save_bytes,sizeof(save_bytes)};
 C(!gh_core_save_system_init(save)&&!gh_core_save_game_init(save,&work));

 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 gh_game_effects *effects=calloc(1,sizeof(*effects));
 C(esp&&emit&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,
   emit,0x26060,core,core_size,&room));
 const gh_enemy_entry_bindings eb={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,
   .work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=&scenario,
   .factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE,.effects=effects};
 const gh_enemy_request er={.object_kind=0x202,.flags=0x10000000u,.dependency_kind=0x20a,
   .entry_number=2,.appearance=5};
 gh_enemy_actor *native=calloc(1,sizeof(*native));C(native);
 C(gh_enemy_entry_002905d0(&native->entry,&eb,&er,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&
   native->entry.frontier==0x28ebf0&&native->entry.published&&native->entry.stage==8);
 gh_enemy_entry *entry=&native->entry;gh_title_player_view *actor=&entry->object.view;
 gh_actor_model *model=&entry->initialize.model.model;
 C(entry->resource.bytes==enemy_data&&entry->resource.kind==0x202&&entry->request.dependency_kind==0x20a&&
   model->parts_ready&&model->enemy_entry==entry&&model->root.bytes==actor->bytes);
 actor->bytes[0x1651]=2;
 put(actor->bytes+0x1644,0);put(actor->bytes+0x164c,0);put(actor->bytes+0x16c4,0);
 put(actor->bytes+0x2f4,0x00031a00);
 gh_effect_create_bindings bindings={.storage={.effects=effects,.esp=esp,.emitters=emit,
   .esp_bytes=0x100180,.emitter_bytes=0x26060},.work=&work,.model=model,.random=&init->random};
 test_registered_actor_ambient(core,core_size,&room,entry,0xc);
 const uint8_t indices[]={0x1b,0x23};
 unsigned shake_emitter=0;gh_effect_view shake_est={0};
 for(unsigned i=0;i<2;++i){
  gh_effect_create_request request={.bank=0x58,.index=indices[i],.actor=actor,
    .mode=0,.selector=-1};
  gh_effect_create_call call={0};
  C(gh_effect_create_actor_sequence_in_room_0014fb48(&call,&request,0x3f800000,&work)==GH_EFFECT_OK);
  C(call.active&&!call.complete&&call.configuration_nested_scale==0x3f800000);
  C(!gh_game_effect_create_00306528(&call,&bindings)&&call.complete&&call.row==1&&call.original_return==1);
  gh_effect_view est;C(!gh_effect_est_at_00306030(effects,0x58,indices[i],&est)&&
    w(est.bytes)==0x545345&&w(est.bytes+4)==1&&est.size==16+0x2f0);
  gh_effect_emitter_view emitter;
  C(!gh_effect_create_emitter_at(effects,call.slot,&emitter)&&emitter.initialized&&
    emitter.record.bytes==est.bytes+16&&emitter.actor->bytes==actor->bytes&&emitter.model==model&&
    emitter.part==&model->parts[0]&&gh_effect_em03_emitter_is_bound(effects,&emitter));
  if(indices[i]==0x23){shake_emitter=call.slot;shake_est=est;}
 }
 C(gh_effect_r102_charge_shake_row(effects,shake_est.bytes+16));
 uint8_t wrong_est_row[0x2f0];memcpy(wrong_est_row,shake_est.bytes+16,sizeof(wrong_est_row));
 put(wrong_est_row,0x1e3e8010u);
 C(!gh_effect_r102_charge_shake_row(effects,wrong_est_row));

 /* Exclude wrong room, AI phase, mode and a copied foreign source before any
  * additional emitter reservation or RNG mutation. */
 gh_effect_create_request valid_request={.bank=0x58,.index=0x23,.actor=actor,.mode=0,.selector=-1};
 gh_effect_create_call rejected={0};gh_boot_work wrong_room={.room=0x101};
 C(gh_effect_create_actor_sequence_in_room_0014fb48(&rejected,&valid_request,0x3f800000,&wrong_room)==GH_EFFECT_UNSUPPORTED&&!rejected.active);
 put(actor->bytes+0x2f4,0x00021a00);
 C(gh_effect_create_actor_sequence_in_room_0014fb48(&rejected,&valid_request,0x3f800000,&work)==GH_EFFECT_UNSUPPORTED&&!rejected.active);
 put(actor->bytes+0x2f4,0x00031a00);
 valid_request.mode=1;
 C(gh_effect_create_actor_sequence_in_room_0014fb48(&rejected,&valid_request,0x3f800000,&work)==GH_EFFECT_UNSUPPORTED&&!rejected.active);
 valid_request.mode=0;
 uint8_t foreign_bytes[0x16c8];memcpy(foreign_bytes,actor->bytes,sizeof(foreign_bytes));
 gh_title_player_view foreign=*actor;foreign.bytes=foreign_bytes;put(foreign_bytes+0x564,0x20b);
 valid_request.actor=&foreign;
 C(gh_effect_create_actor_sequence_in_room_0014fb48(&rejected,&valid_request,0x3f800000,&work)==GH_EFFECT_UNSUPPORTED&&!rejected.active);
 valid_request.actor=actor;

 /* Feed the real emitted 23 row through the native type18 consumer. */
 gh_game_pl_camera camera={0};
 C(!gh_game_camera_restore_00138d40(init)&&
   !gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 gh_effects_frame_globals globals={0};
 C(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size));
 gh_game_mt random;gh_game_mt_seed_0030f2b0(&random,0x102);
 gh_esp_create_bindings cb={.storage=bindings.storage,.globals=&globals,.work=&work,
   .random=&random,.policy=GH_STATIC_BINARY32_REFERENCE,.camera=&camera,
   .active_camera=init->active_camera};
 gh_effect_emitter_view shake;C(!gh_effect_create_emitter_at(effects,shake_emitter,&shake));
 gh_esp_create_call particle={0};
 C(!gh_esp_create_begin_00300e30(&particle,shake_emitter,shake.serial));
 C(!gh_game_esp_create_00300e30(&particle,&cb)&&particle.complete&&particle.allocated&&!particle.frontier);
 gh_effect_esp_view created;C(!gh_effect_create_esp_at(effects,particle.slot,&created)&&
   created.initialized&&created.type==0x18&&(unsigned)created.parent_emitter==shake_emitter);

 /* Fixture hook for the separately owned R102 effect-queue retry test. */
 check_r102_charge_queue_retry(native,&bindings);

 /* Same original knockdown factory/EST rows as the real amplified fall. */
 gh_game_scene_tables fall_actors={0};gh_camera_envelope fall_envelope={0};uint32_t fall_pc=0;
 C(!gh_scene_actors_0012e670(&fall_actors,&room)&&
   !gh_game_camera_envelope_from_elf(&fall_envelope,elf,elf_size,&fall_pc)&&
   !gh_effect_create_bind_trail_pools(effects,&pools));
 cb.actors=&fall_actors;cb.atan_coeff=fall_envelope.atan_coeff;
 put(actor->bytes+0x2f4,0x0701);put(actor->bytes+0x17b4,24);
 memcpy(actor->bytes+0x3ac,&(uint16_t){0x900},2);
 memcpy(actor->bytes+0x54a,&(uint16_t){100},2);
 put(actor->bytes+0x114,0x3f800000);
 gh_effect_view fall_est;C(!gh_effect_est_at_00306030(effects,0x58,0x2f,&fall_est));
 C(fall_est.size>=16&&w(fall_est.bytes)==0x545345);
 gh_effect_create_call fall={0};
 C(!gh_effect_create_enemy_knockdown_model_002a8608(&fall,actor,0x2f,model)&&
   !gh_game_effect_create_00306528(&fall,&bindings)&&fall.complete);
 unsigned matched_fall=0;
 for(unsigned slot=0;slot<256;++slot){
  gh_effect_emitter_view v;if(gh_effect_create_emitter_at(effects,slot,&v))continue;
  if(w(v.payload+0x18c)!=0x002f0058u)continue;
  C(v.record.bytes>=fall_est.bytes+16&&v.record.bytes+v.record.size<=fall_est.bytes+fall_est.size&&
    v.model==model&&v.actor==actor&&v.selector==actor&&v.part==model->parts+v.record.bytes[0xbe]&&
    w(v.record.bytes+4)==0x00c00000&&gh_effect_knockdown_emitter_is_bound(&v));
  matched_fall++;
  C(v.creator == effects && v.creator_identity && v.serial);
  gh_effect_emitter_view stale = v;
  ++stale.serial;
  C(!gh_effect_knockdown_emitter_is_bound(&stale));
  stale = v;
  stale.creator = NULL;
  C(!gh_effect_knockdown_emitter_is_bound(&stale));
  stale = v;
  stale.creator_identity = 0;
  C(!gh_effect_knockdown_emitter_is_bound(&stale));
  C(gh_effect_knockdown_emitter_is_bound(&v));
  const gh_model_view script=model->script;const gh_enemy_request saved_request=entry->request;
  const gh_object_view saved_fall_resource=entry->resource;
  for(unsigned bad=0;bad<7;++bad){
   gh_effect_emitter_view forged=v;
   if(bad==0)forged.part=v.part+1;
   if(bad==1)forged.selector=NULL;
   if(bad==2)model->native_identity=NULL;
   if(bad==3)entry->request.dependency_kind=0x200;
   if(bad==4)model->script.bytes++;
   if(bad==5)model->work=NULL;
   if(bad==6)entry->resource.file_extent--;
   C(!gh_effect_knockdown_emitter_is_bound(&forged));
   model->native_identity=model;model->work=&work;entry->request=saved_request;model->script=script;entry->resource=saved_fall_resource;
   work.room=0x102;actor->bytes[0x1650]=5;
  }
  float world_matrix[16];uint32_t pc=0;
  C(!gh_effect_node_world_matrix_native(effects,1,slot,v.serial,world_matrix,GH_STATIC_BINARY32_REFERENCE,&pc));
  for(unsigned k=0;k<16;++k)C(isfinite(world_matrix[k]));
  gh_esp_create_call child={0};C(!gh_esp_create_begin_00300e30(&child,slot,v.serial));
  const gh_effect_status made=gh_game_esp_create_00300e30(&child,&cb);
  if(made)fprintf(stderr,"R102 fall ESP status%u pc%08X stage%u\n",made,child.frontier,child.stage);
  C(!made&&child.complete&&child.allocated);
  gh_effect_esp_view esp_view;C(!gh_effect_create_esp_at(effects,child.slot,&esp_view)&&
    esp_view.initialized&&esp_view.type==v.record.bytes[0x133]&&esp_view.record.bytes==v.record.bytes&&
    esp_view.actor==actor&&gh_effect_knockdown_esp_is_bound(effects,&esp_view));
  gh_effect_esp_view forged=esp_view;++forged.serial;C(!gh_effect_knockdown_esp_is_bound(effects,&forged));
  forged=esp_view;forged.record.bytes+=0x2f0;C(!gh_effect_knockdown_esp_is_bound(effects,&forged));
  const gh_game_mt after=random;
  C(!gh_game_esp_create_00300e30(&child,&cb)&&!memcmp(&after,&random,sizeof(random)));
  /* A later Move must not invalidate the already bound emitter/ESP source. */
  put(actor->bytes+0x2f4,0x00011100);
  C(gh_effect_knockdown_emitter_is_bound(&v)&&gh_effect_knockdown_esp_is_bound(effects,&esp_view));
 }
 C(matched_fall==6);
 printf("PASS R102 registered amplified fall CORE58:2F: %u immutable part/type rows, native world/ESP0/9/1A, 54 exclusions and completed retry\n",matched_fall);

 gh_effect_create_forget_on_owner_destroy(effects);
 C(!gh_scene_actors_reset_0012e800(&fall_actors));
 C(!gh_enemy_entry_abort_prefix(entry));
 gh_game_objects_destroy(objects);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&pools));
 free(native);free(init);free(effects);free(emit);free(esp);free(enemy_data);free(room_data);
 puts("PASS R102 EM02 CORE58:1B/23 actual EST emitters, guarded source/room/phase/mode and ESP18 camera consumer");
 fflush(stdout);
}

/* Drive the real 230F9C 1B8 call and the authored frame-32 particle into
 * the same part-zero/ESP lifecycle exercised by the landing fixture. */
static void linked_turn_part0(gh_enemy_actor *native,gh_motion_ik_globals *ik,
 const gh_effect_create_bindings *bindings,gh_effect_create_call *attached)
{
 gh_enemy_entry *entry=&native->entry;
 gh_actor_motion *m=&native->motion.motion;
 const uint8_t *data=entry->resource.bytes;
 uint8_t *p=entry->object.view.bytes;
 const gh_actor_motion_bindings b={.model=&entry->initialize.model.model,.resource=data,
   .resource_bytes=entry->resource.file_extent,.work=entry->b.work,.ik_globals=ik};
 const uint32_t mot=w(data+0x1b8),seq=w(data+0x1bc);
 C(mot==1750080&&seq==1757568);
 put(p+0x2f4,0x4200);put(p+0x548,0x01420142);
 memcpy(p+0x570,&(uint16_t){0xffff},2);put(p+0x5a8,0x3f800000);
 C(!gh_actor_motion_begin_initial_00157568(m,&b,mot,seq));
 gh_actor_motion_call bind={0};
 C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&b,mot,seq,0,5,0,1));
 const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(&bind);
 if(status)fprintf(stderr,"linked turn status%u PC%08X detail%08X\n",status,bind.frontier,m->detail);
 C(!status&&bind.complete);
 p[0x2f6]=1;
 put(p+0x430,0x42000000);put(p+0x444,0x3f800000);put(p+0x3a8,0x3f800000);
 uint32_t pc=0;
 C(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc));
 C(w(p+0x3ac)==0x00010100&&p[0x3b0]==0x58&&p[0x3b1]==2&&
   w(p+0x3b4)==UINT32_MAX&&!p[0x3b8]&&p[0x3b9]==1);
 put(p+0x430,0x42040000);
 native->b.entry=entry->b;
 gh_enemy202_move queued={.enemy=native,.pending_ai_pc=0x230f20,
   .runtime={entry,&native->b,&native->nodes,&native->hitareas,m,&native->timers},.impact_bindings=*bindings};
 const gh_game_mt prior=*bindings->random;
 for(unsigned bad=0;bad<9;++bad){
  if(bad==0)p[0x3b1]++;
  if(bad==1)m->original_call.candidate_offset++;
  if(bad==2)m->original_call.release_previous=0;
  if(bad==3)entry->published=0;
  if(bad==4)p[0x3ae]++;
  if(bad==5)m->sequence_time=31;
  if(bad==6)p[0x410]^=0x80;
  if(bad==7)m->original_call.blend_frames++;
  if(bad==8)queued.impact_bindings.storage.effects=NULL;
  C(gh_enemy_sequence_effects_0014fb48(&queued)==GH_ACTOR_MOTION_UNSUPPORTED&&
    queued.frontier==(bad==8?0x306528:0x14fb48)&&!queued.death_effect_cursor&&
    !queued.death_effect_create.active&&!memcmp(&prior,bindings->random,sizeof(prior)));
  p[0x3b1]=2;m->original_call.candidate_offset=seq;m->original_call.release_previous=1;
  entry->published=1;p[0x3ae]=1;m->sequence_time=32;
  if(bad==6)p[0x410]^=0x80;
  m->original_call.blend_frames=5;queued.impact_bindings=*bindings;
 }
 C(!gh_enemy_sequence_effects_0014fb48(&queued)&&queued.death_effect_cursor==1&&
    queued.death_effect_create.complete&&queued.death_effect_create.count==1);
 *attached=queued.death_effect_create;
 const gh_game_mt after=*bindings->random;
 C(!gh_enemy_sequence_effects_0014fb48(&queued)&&!memcmp(&after,bindings->random,sizeof(after))&&
   !memcmp(attached,&queued.death_effect_create,sizeof(*attached)));
 puts("PASS R101 EM27 230F20 1B8 frame32 CORE58:2, eight queue/owner guards and storage retry");
}

static uint32_t death_sprite_clock(void *opaque);
/* 22360C uses the issued rank-specific sequence. Check the emitter
 * after its creator has already moved to a different AI action. */
static void test_registered_capture(gh_enemy_actor *native, gh_effect_create_bindings bindings,
                                    const void *elf, size_t elf_size)
{
  gh_enemy_entry *entry = &native->entry;
  gh_actor_model *model = &entry->initialize.model.model;
  gh_game_effects *effects = bindings.storage.effects;
  gh_actor_motion *m = &native->motion.motion;
  uint8_t *p = entry->object.view.bytes;
  const uint8_t *r = entry->resource.bytes;
  gh_motion_ik_globals ik = {0};
  C(!gh_motion_ik_globals_from_elf(&ik, elf, elf_size));
  const gh_actor_motion_bindings b = {.model = model,
                                      .work = entry->b.work,
                                      .resource = r,
                                      .resource_bytes = entry->resource.file_extent,
                                      .ik_globals = &ik};
  put(p + 0x2f4, 0x1800);
  put(p + 0x548, 0x004a004a);
  put(p + 0x5f4, 0);
  memcpy(p + 0x570, &(uint16_t){0xffff}, 2);
  put(p + 0x5a8, 0x3f800000);
  p[0x17c3] = 0;
  C(!gh_actor_motion_begin_initial_00157568(m, &b, w(r + 0x648), w(r + 0x64c)));
  gh_actor_motion_call bind = {0};
  const size_t seq = w(r + (entry->request.dependency_kind == 0x203 ? 0x6f0 : 0x6ec));
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind, m, &b, w(r + 0x6e8), seq, 0, 3, 0, 1) &&
    !gh_actor_motion_call_step_002a8578(&bind) && bind.complete);
  p[0x2f6] = 1;
  put(p + 0x444, 0x3f800000);
  put(p + 0x3a8, 0x3f800000);
  const uint8_t *interval = r + seq + (w(r + seq + 0x10) & 0xffff);
  unsigned i = 0, count = w(r + seq + 0x10) >> 16;
  while (i < count && !(interval[8 * i + 4] & 2))
    ++i;
  C(i < count);
  const float sample = (float)(w(interval + 8 * i) & 0xffff);
  memcpy(p + 0x430, &sample, 4);
  uint32_t pc = 0;
  C(!gh_actor_motion_sequence_002c7fd0(m, 1, GH_STATIC_BINARY32_REFERENCE, &pc) && (p[0x3ac] & 2));
  gh_effect_create_request request = {
      .bank = 0x58, .index = 0x29, .actor = &entry->object.view, .selector = -1};
  const gh_game_mt prior = *bindings.random;
  gh_effect_create_call rejected = {0}, call = {0};
  m->original_call.candidate_offset++;
  C(!gh_effect_create_begin(&rejected, &request) &&
    gh_game_effect_create_00306528(&rejected, &bindings) == GH_EFFECT_UNSUPPORTED &&
    !memcmp(&prior, bindings.random, sizeof(prior)));
  m->original_call.candidate_offset--;
  C(!gh_effect_create_begin(&call, &request) && !gh_game_effect_create_00306528(&call, &bindings) &&
    call.complete);
  put(p + 0x2f4, 0x10000);
  for (unsigned i = 0; i < 3; i++) {
    gh_effect_emitter_view source;
    unsigned slot;
    uint32_t serial, pc;
    int allocated;
    C(!gh_effect_create_emitter_at(effects, i, &source) && source.part == model->parts + 25);
    C(!gh_effect_create_esp_allocate_002faa88(&bindings.storage, i, source.serial, &slot, &serial,
                                              &allocated, &pc) &&
      allocated);
    gh_effect_esp_view v;
    C(!gh_effect_create_esp_at(effects, slot, &v) && v.type == (i == 1 ? 0x1a : 0));
    C(gh_effect_em00_attack_esp_is_bound(effects, &v));
    gh_effect_esp_view bad = v;
    bad.emitter_serial++;
    C(!gh_effect_em00_attack_esp_is_bound(effects, &bad));
    bad = v;
    bad.serial++;
    C(!gh_effect_em00_attack_esp_is_bound(effects, &bad));
    bad = v;
    bad.creator_identity++;
    C(!gh_effect_em00_attack_esp_is_bound(effects, &bad));
    bad = v;
    bad.record.bytes++;
    C(!gh_effect_em00_attack_esp_is_bound(effects, &bad));
    C(!gh_effect_create_esp_abort_partial(effects, slot, serial) &&
      !gh_effect_em00_attack_esp_is_bound(effects, &v));
  }
  model->motion_owner = NULL;
  model->blend_globals = NULL;
}

/* The measured default253DE8 caller owns the same immutable knockdown rows,
 * with acquired EM02 MD0 orMD1. MD4's measured standing death uses only
 * the part-zero CORE58:2 row here, without room/home/AI-state qualification. */
static void test_registered_default_knockdown(gh_disc *disc,gh_heap *heap,const void *core,
 size_t core_size,const void *elf,size_t elf_size,unsigned dependency,int16_t room_id,int turn)
{
 const int linked=dependency==0x227;
 size_t room_size,enemy_size;
 uint8_t *room_data=load(disc,linked?"st1/r101.dat":"st1/r100.dat",&room_size);
 uint8_t *enemy_data=load(disc,"em/em02.dat",&enemy_size);
 gh_bundle room;gh_room_pools pools={0};gh_boot_work work={.room=room_id,.canonical_rate574=1};
 put((uint8_t*)&work+0x5e4,0x20000000);
 C(!gh_bundle_open(room_data,room_size,&room)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*objects;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&
   !gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
 int added,original=0;C(!gh_game_objects_add_pinned_001fece0(objects,0x202,enemy_data,enemy_size,&added)&&added&&
   !gh_game_objects_set_file_extent(objects,0x202,enemy_data,enemy_size));
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);
 C(!gh_game_enemy_reset_00290230(init));
 uint8_t save_bytes[GH_CORE_SAVE_BYTES]={0},scenario=0,serial=0;uint32_t fog=0;
 gh_core_save_view save={save_bytes,sizeof(save_bytes)};
 C(!gh_core_save_system_init(save)&&!gh_core_save_game_init(save,&work));

 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 gh_game_effects *effects=calloc(1,sizeof(*effects));
 C(esp&&emit&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,
   emit,0x26060,core,core_size,&room));
 const gh_enemy_entry_bindings eb={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,
   .work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=&scenario,
   .factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE,.effects=effects};
 const gh_enemy_request er={.object_kind=0x202,.flags=linked?0:0x04000000u,
   .dependency_kind=linked?0x200:dependency,.dependency_flags=linked,
   .entry_number=linked?9:dependency==0x202?4:dependency==0x203?11:10,.appearance=linked?4:dependency==0x202?2:5};
 gh_enemy_actor *native=calloc(1,sizeof(*native));C(native);
 const gh_actor_model_status created=gh_enemy_entry_002905d0(&native->entry,&eb,&er,0,0,&original);
 C((created==GH_ACTOR_MODEL_OK||created==GH_ACTOR_MODEL_UNSUPPORTED)&&native->entry.published);
 gh_enemy_entry *entry=&native->entry;gh_title_player_view *actor=&entry->object.view;
 gh_actor_model *model=&entry->initialize.model.model;
 C(entry->resource.bytes==enemy_data&&entry->resource.kind==0x202&&entry->request.dependency_kind==er.dependency_kind&&
   model->parts_ready&&model->enemy_entry==entry&&model->root.bytes==actor->bytes);
 C(entry->initialize.model.occurrence==(dependency==0x202?4u:dependency==0x203?1u:0u));
 if(linked)C(gh_effect_registered_r101_em27_short_owner(model,actor));
 else{
  C(gh_enemy_entry_model_is_default_counter(model));
  test_registered_actor_ambient(core,core_size,&room,entry,0xb);
 }
 put(actor->bytes+0x16c4,1);
 gh_effect_create_bindings bindings={.storage={.effects=effects,.esp=esp,.emitters=emit,
   .esp_bytes=0x100180,.emitter_bytes=0x26060},.work=&work,.model=model,.random=&init->random};
 gh_game_pl_camera camera={0};
 C(!gh_game_camera_restore_00138d40(init)&&
   !gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 gh_effects_frame_globals globals={0};
 C(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size));
 gh_game_mt random;gh_game_mt_seed_0030f2b0(&random,0x102);
 gh_esp_create_bindings cb={.storage=bindings.storage,.globals=&globals,.work=&work,
   .random=&random,.policy=GH_STATIC_BINARY32_REFERENCE,.camera=&camera,
   .active_camera=init->active_camera};
 gh_game_scene_tables fall_actors={0};gh_camera_envelope fall_envelope={0};uint32_t fall_pc=0;
 C(!gh_scene_actors_0012e670(&fall_actors,&room)&&
   !gh_game_camera_envelope_from_elf(&fall_envelope,elf,elf_size,&fall_pc));
 cb.actors=&fall_actors;cb.atan_coeff=fall_envelope.atan_coeff;
 put(actor->bytes+0x2f4,0x0701);put(actor->bytes+0x17b4,12);
 memcpy(actor->bytes+0x3ac,&(uint16_t){0},2);
 memcpy(actor->bytes+0x54a,&(uint16_t){0},2);
 put(actor->bytes+0x114,0x3f800000);
 /* Both the fatal 5E0 fall and the surviving 5C0 landing issue CORE58:2. */
 if(linked){
  put(actor->bytes+0x2f4,0x01030801);put(actor->bytes+0x17b4,3);
  put(actor->bytes+0x548,0x013f0142);
 }
 gh_effect_view attached_est;C(!gh_effect_est_at_00306030(effects,0x58,2,&attached_est)&&
   attached_est.size==16+0x2f0&&w(attached_est.bytes+4)==1);
 gh_effect_create_call attached={0};
 gh_motion_ik_globals ik={0};
 if(turn){
  C(linked&&!gh_motion_ik_globals_from_elf(&ik,elf,elf_size));
  linked_turn_part0(native,&ik,&bindings,&attached);
 }else C(!gh_effect_create_enemy_death_part0_00306900(&attached,actor,-1)&&
   !gh_game_effect_create_00306528(&attached,&bindings)&&attached.complete);
 gh_effect_emitter_view attached_view;
 C(!gh_effect_create_emitter_at(effects,attached.slot,&attached_view)&&
   attached_view.record.bytes==attached_est.bytes+16&&attached_view.part==model->parts&&
   gh_effect_stamp19_death_part_is_bound(&attached_view));
 uint8_t copied_attached[0x2f0];memcpy(copied_attached,attached_view.record.bytes,sizeof(copied_attached));
 const gh_model_view attached_script=model->script;
 for(unsigned bad=0;bad<7;++bad){
  gh_effect_emitter_view forged=attached_view;
  if(bad==0)forged.part++;
  if(bad==1)forged.selector=NULL;
  if(bad==2)model->native_identity=NULL;
  if(bad==3)entry->published=0;
  if(bad==4)model->script.bytes++;
  if(bad==5)forged.record.bytes=copied_attached;
  if(bad==6)forged.initialized=0;
  C(!gh_effect_stamp19_death_part_is_bound(&forged));
  model->native_identity=model;entry->published=1;model->script=attached_script;
 }
 float attached_world[16];uint32_t attached_pc=0;
 C(!gh_effect_node_world_matrix_native(effects,1,attached.slot,attached_view.serial,
   attached_world,GH_STATIC_BINARY32_REFERENCE,&attached_pc));
 gh_esp_create_call attached_child={0};
 C(!gh_esp_create_begin_00300e30(&attached_child,attached.slot,attached_view.serial)&&
   !gh_game_esp_create_00300e30(&attached_child,&cb)&&attached_child.complete&&attached_child.allocated);
 gh_effect_esp_view attached_esp;
 C(!gh_effect_create_esp_at(effects,attached_child.slot,&attached_esp)&&attached_esp.type==0x1a&&
   gh_effect_knockdown_esp_is_bound(effects,&attached_esp));
 const gh_game_mt attached_after=random;
 C(!gh_game_esp_create_00300e30(&attached_child,&cb)&&!memcmp(&attached_after,&random,sizeof(random)));
 put(actor->bytes+0x2f4,0x00011100);
 C(gh_effect_stamp19_death_part_is_bound(&attached_view)&&gh_effect_knockdown_esp_is_bound(effects,&attached_esp));
 put(actor->bytes+0x2f4,turn?0x00014200:linked?0x01030801:0x0701);
 printf("PASS registered dep%X CORE58:2 part0/node/ESP1A, seven owner exclusions, state change and retry\n",dependency);
 if(dependency==0x202||linked){
  /* Both the live landing and MD4 standing death reach 3029C0 on part0.
   * Exercise that full emitter/ESP update, including a retained failure
   * after the emitter's flags prefix; a bare node query misses this path. */
  if(!linked)put(actor->bytes+0x2f4,0x00010002);
  gh_game_scene_aux profile={0};uint32_t clock=0;
  const gh_effects_frame_bindings update={.storage=bindings.storage,.work=&work,.init=init,
   .current_player=actor,.globals=&globals,.profile=&profile,.clock=death_sprite_clock,
   .clock_context=&clock,.atan_coeff=fall_envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,
   .camera=&camera,.actors=&fall_actors};
  gh_game_effects_frame frame={0};model->native_identity=NULL;
  C(gh_game_effects_frame_update_0030f228(&frame,&update)==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x2b61b0);
  uint8_t retained[0x260];memcpy(retained,attached_view.payload,sizeof(retained));
  const gh_game_mt paused=init->random;
  C(gh_game_effects_frame_update_0030f228(&frame,&update)==GH_EFFECT_UNSUPPORTED&&
    !memcmp(retained,attached_view.payload,sizeof(retained))&&!memcmp(&paused,&init->random,sizeof(paused)));
  model->native_identity=model;
  const gh_effect_status moved=gh_game_effects_frame_update_0030f228(&frame,&update);
  if(moved)fprintf(stderr,"dep%X landing update status%u pc%08X stage%u emitter%u esp%u\n",
    dependency,moved,frame.frontier,frame.stage,frame.emitter_index,frame.esp_index);
  C(!moved&&(w(attached_view.payload+0x114)&0x800000u)&&
    w(actor->bytes+0x2f4)==(turn?0x00014200:linked?0x01030801:0x00010002)&&
    (w(actor->bytes+0x548)>>16)==(turn?322:linked?319:0)&&
    (linked?gh_effect_registered_r101_em27_short_owner(model,actor):gh_enemy_entry_model_is_default_counter(model)));
  printf("PASS registered dep%X CORE58:2 full3029C0 part0 transform/emitter/ESP update, retained owner failure/retry\n",dependency);
 }
 if(dependency!=0x202&&!turn){
 if(linked){
  put(actor->bytes+0x2f4,0x0701);put(actor->bytes+0x17b4,24);
  put(actor->bytes+0x548,(202u<<16)|322u);put(actor->bytes+0x17ac,226);
 }
 gh_effect_view fall_est;C(!gh_effect_est_at_00306030(effects,0x58,0x2f,&fall_est));
 C(fall_est.size>=16&&w(fall_est.bytes)==0x545345);
 gh_effect_create_call fall={0};
 C(!gh_effect_create_enemy_knockdown_model_002a8608(&fall,actor,0x2f,model)&&
   !gh_game_effect_create_00306528(&fall,&bindings)&&fall.complete);
 /* The first emitter creates the native companion; bind its real room arena
  * afterward, just as the ordinary effects frame does before ESP creation. */
 C(!gh_effect_create_bind_trail_pools(effects,&pools));
 unsigned matched_fall=0;
 for(unsigned slot=0;slot<256;++slot){
  gh_effect_emitter_view v;if(gh_effect_create_emitter_at(effects,slot,&v))continue;
  if(w(v.payload+0x18c)!=0x002f0058u)continue;
  C(v.record.bytes>=fall_est.bytes+16&&v.record.bytes+v.record.size<=fall_est.bytes+fall_est.size&&
    v.model==model&&v.actor==actor&&v.selector==actor&&v.part==model->parts+v.record.bytes[0xbe]&&
    w(v.record.bytes+4)==0x00c00000&&gh_effect_knockdown_emitter_is_bound(&v));
  matched_fall++;
  const gh_model_view script=model->script;const gh_enemy_request saved_request=entry->request;
  uint8_t copied_row[0x2f0];memcpy(copied_row,v.record.bytes,sizeof(copied_row));
  for(unsigned bad=0;bad<7;++bad){
   gh_effect_emitter_view forged=v;
   if(bad==0)forged.part=v.part+1;
   if(bad==1)forged.selector=NULL;
   if(bad==2)model->native_identity=NULL;
   if(bad==3)entry->request.dependency_kind=0x201;
   if(bad==4)model->script.bytes++;
   if(bad==5)forged.record.bytes=copied_row;
   if(bad==6)actor->bytes[0x1650]=linked?5:4;
   C(!gh_effect_knockdown_emitter_is_bound(&forged));
   model->native_identity=model;entry->request=saved_request;model->script=script;
   work.room=room_id;actor->bytes[0x1650]=er.appearance;
  }
  float world_matrix[16];uint32_t pc=0;
  C(!gh_effect_node_world_matrix_native(effects,1,slot,v.serial,world_matrix,GH_STATIC_BINARY32_REFERENCE,&pc));
  for(unsigned k=0;k<16;++k)C(isfinite(world_matrix[k]));
  gh_esp_create_call child={0};C(!gh_esp_create_begin_00300e30(&child,slot,v.serial));
  const gh_effect_status made=gh_game_esp_create_00300e30(&child,&cb);
  if(made)fprintf(stderr,"default fall ESP dep%X room%X status%u pc%08X stage%u work594%08X arena%u/free%u/live%u\n",
    dependency,(unsigned)work.room,made,child.frontier,child.stage,w((const uint8_t*)&work+0x594),
    pools.arenas[1].bytes,pools.arenas[1].free_payload,pools.arenas[1].live_allocations);
  C(!made&&child.complete&&child.allocated);
  gh_effect_esp_view esp_view;C(!gh_effect_create_esp_at(effects,child.slot,&esp_view)&&
    esp_view.initialized&&esp_view.type==v.record.bytes[0x133]&&esp_view.record.bytes==v.record.bytes&&
    esp_view.actor==actor&&gh_effect_knockdown_esp_is_bound(effects,&esp_view));
  gh_effect_esp_view forged=esp_view;++forged.serial;C(!gh_effect_knockdown_esp_is_bound(effects,&forged));
  forged=esp_view;forged.record.bytes+=0x2f0;C(!gh_effect_knockdown_esp_is_bound(effects,&forged));
  const gh_game_mt after=random;
  C(!gh_game_esp_create_00300e30(&child,&cb)&&!memcmp(&after,&random,sizeof(random)));
  /* A later Move must not invalidate the already bound emitter/ESP source. */
  put(actor->bytes+0x2f4,0x00011100);
  C(gh_effect_knockdown_emitter_is_bound(&v)&&gh_effect_knockdown_esp_is_bound(effects,&esp_view));
 }
 C(matched_fall==6);
 printf("PASS registered dep%X CORE58:2F, %u immutable part/type rows, native world/ESP0/9/1A, 54 exclusions and completed retry\n",dependency,matched_fall);
 }

 gh_effect_create_forget_on_owner_destroy(effects);
 if (dependency == 0x202 || dependency == 0x203) {
   /* Reuse the retired buffers for an independent effect pool. */
   memset(effects, 0, sizeof(*effects));
   memset(esp, 0, 0x100180);
   memset(emit, 0, 0x26060);
   C(!gh_game_effects_initialize_00305a68(effects, esp, 0x100180, emit, 0x26060, core, core_size, &room));
   test_registered_capture(native, bindings, elf, elf_size);
   gh_effect_create_forget_on_owner_destroy(effects);
 }
 C(!gh_scene_actors_reset_0012e800(&fall_actors));
 C(!gh_enemy_entry_abort_prefix(entry));
 gh_game_objects_destroy(objects);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&pools));
 free(native);free(init);free(effects);free(emit);free(esp);free(enemy_data);free(room_data);
}

static uint32_t roulette_light_clock(void *context){return ++*(uint32_t*)context;}
static void test_r100_devil_roulette_light(gh_disc *disc,gh_heap *heap,const void *core,size_t core_size,
 const void *elf,size_t elf_size)
{
 size_t rn,en;uint8_t *rd=load(disc,"st1/r100.dat",&rn),*em=load(disc,"em/em20.dat",&en);
 gh_bundle room;gh_room_pools pools={0};gh_boot_work work={.room=0x100};
 gh_game_title_player devil={0};gh_enemy_model model={0};int original;uint32_t fog=0;
 C(!gh_bundle_open(rd,rn,&room)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap)&&
   !gh_enemy202_allocate_003130e0(&devil,heap,&work,&original)&&original);
 /* Actual inherited cEm allocation and EM20 model prefix, without inventing
  * a normal gh_enemy_actor or pretending this fixture runs full Devil Init. */
 uint8_t *actor=devil.view.bytes;memcpy(actor+0x2fe,&(uint16_t){0x220},2);put(actor+0x564,0x220);
 gh_object_view resource={.bytes=em,.kind=0x220,.size=en,.file_extent=en,.file_extent_known=1};
 C(!gh_enemy_model_initialize_00208268(&model,&devil.view,&resource,&work,&pools,heap,&fog,
   GH_STATIC_BINARY32_REFERENCE,&original)&&original&&model.model.part_count&&!model.model.enemy_entry);
 memcpy(actor+0x640,&(uint16_t){0xff},2);actor[0x1650]=0;put(actor+0x16c4,0);put(actor+0x2f4,0x00011500);
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);gh_game_effects *effects=calloc(1,sizeof(*effects));
 C(esp&&emit&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,&room));
 gh_game_mt random;gh_game_mt_seed_0030f2b0(&random,61);gh_game_mt oracle=random;
 gh_effect_create_bindings b={.storage={.effects=effects,.esp=esp,.emitters=emit,
   .esp_bytes=0x100180,.emitter_bytes=0x26060},.work=&work,.random=&random};
 const gh_effect_create_request request={.bank=0,.index=0x61,.actor=&devil.view,.mode=6,.selector=-1};
 gh_effect_create_call call={0};C(!gh_effect_create_begin(&call,&request));
 C(gh_game_effect_create_00306528(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.stage==3&&call.frontier==0x303a30);
 uint32_t seed;C(!gh_game_mt_next_0030f348(&oracle,&seed)&&!memcmp(&random,&oracle,sizeof(random)));
 for(unsigned retry=0;retry<2;++retry)C(gh_game_effect_create_00306528(&call,&b)==GH_EFFECT_UNSUPPORTED&&
   !memcmp(&random,&oracle,sizeof(random))&&w(emit+0x26000)==0x80000000u);
 b.model=&model.model;C(!gh_game_effect_create_00306528(&call,&b)&&call.complete&&call.count==1&&call.row==1);
 gh_effect_view est;gh_effect_emitter_view emitter;
 C(!gh_effect_est_at_00306030(effects,0,0x61,&est)&&w(est.bytes+4)==1&&
   !gh_effect_create_emitter_at(effects,0,&emitter)&&emitter.initialized&&
   emitter.record.bytes==est.bytes+16&&emitter.record.bytes[0x133]==5&&
   emitter.actor==&devil.view&&emitter.selector==&devil.view&&emitter.part==model.model.parts&&
   emitter.model==&model.model&&w(emitter.payload+0x220)==seed&&
   gh_effect_enemy_light_emitter_is_bound(effects,&emitter)&&!memcmp(&random,&oracle,sizeof(random)));
 for(unsigned trial=0;trial<11;++trial){
  gh_effect_emitter_view v=emitter;const uint32_t vt=devil.view.original_vtable214;
  if(trial==0)memcpy(actor+0x2fe,&(uint16_t){0x202},2);
  if(trial==1)put(actor+0x564,0x221);
  if(trial==2)memcpy(actor+0x640,&(uint16_t){0xfe},2);
  if(trial==3)actor[0x1650]=1;
  if(trial==4)put(actor+0x16c4,1);
  if(trial==5)devil.view.original_vtable214=0;
  if(trial==6)work.room=0x200;
  if(trial==7)++v.serial;
  if(trial==8)v.selector=NULL;
  if(trial==9)++v.part;
  if(trial==10)v.record.bytes+=0x2f0;
  C(!gh_effect_enemy_light_emitter_is_bound(effects,&v));
  memcpy(actor+0x2fe,&(uint16_t){0x220},2);put(actor+0x564,0x220);
  memcpy(actor+0x640,&(uint16_t){0xff},2);actor[0x1650]=0;put(actor+0x16c4,0);
  devil.view.original_vtable214=vt;work.room=0x100;
 }
 float world[16];uint32_t pc=0;
 C(!gh_effect_node_world_matrix_native(effects,1,0,emitter.serial,world,GH_STATIC_BINARY32_REFERENCE,&pc));
 for(unsigned i=0;i<16;++i)C(isfinite(world[i]));
 gh_effects_frame_globals globals={0};gh_camera_envelope envelope={0};
 gh_game_world_light *light=calloc(1,sizeof(*light));C(light);
 C(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size)&&
   !gh_game_camera_envelope_from_elf(&envelope,elf,elf_size,&pc)&&
   !gh_game_world_light_construct_002d6d80(light)&&!gh_game_world_light_initialize_with_heap_002d6f40(light,&room,heap)&&
   !gh_effect_create_bind_frame_globals(effects,&globals));
 gh_esp_create_bindings cb={.storage=b.storage,.work=&work,.random=&random,.globals=&globals,
   .atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE};
 gh_esp_create_call create={0};C(!gh_esp_create_begin_00300e30(&create,0,emitter.serial));
 C(gh_game_esp_create_00300e30(&create,&cb)==GH_EFFECT_UNSUPPORTED&&create.frontier==0x2e7750&&create.stage==10);
 uint32_t child_seed;C(!gh_game_mt_next_0030f348(&oracle,&child_seed)&&!memcmp(&random,&oracle,sizeof(random)));
 const uint32_t serial=create.serial;globals.world_light=light;
 C(!gh_game_esp_create_00300e30(&create,&cb)&&create.complete&&create.serial==serial&&
   !memcmp(&random,&oracle,sizeof(random)));
 gh_effect_esp_view child;C(!gh_effect_create_esp_at(effects,create.slot,&child)&&child.initialized&&child.type==5&&
   child.light_part==model.model.parts&&gh_effect_enemy_light_esp_is_bound(effects,&child));
 uint8_t *point=gh_game_world_light_find_owned_002d9038(light,100,actor);
 C(point&&!memcmp(point+0x10,model.model.parts[0].alias_f0,12));
 for(unsigned trial=0;trial<4;++trial){gh_effect_esp_view rejected=child;
  if(!trial)++rejected.serial;if(trial==1)rejected.selector=NULL;
  if(trial==2)++rejected.light_part;if(trial==3)rejected.record.bytes+=0x2f0;
  C(!gh_effect_enemy_light_esp_is_bound(effects,&rejected));}
 /* Original class5 has a world point light; it does not project a sprite. */
 put(actor+0x2f4,0x00010301);C(gh_effect_enemy_light_emitter_is_bound(effects,&emitter)&&
   gh_effect_enemy_light_esp_is_bound(effects,&child));
 uint32_t clock=0;gh_game_scene_aux profile={.effect_stage=1};globals.factor_741dc0=0x3f800000;
 gh_effects_frame_bindings fb={.storage=b.storage,.work=&work,.globals=&globals,.profile=&profile,
   .clock=roulette_light_clock,.clock_context=&clock,.atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE};
 gh_game_effects_frame frame={.b=fb,.stage=4,.bound=1};frame.identity=&frame;
 const gh_effect_status light_updated=gh_game_effects_frame_update_0030f228(&frame,&fb);
 if(light_updated||frame.stage||profile.effect_count_3c3bb8!=1)
  fprintf(stderr,"CORE61 frame status%d pc%08X stage%u espstage%u updater%u count%u\n",
    light_updated,frame.frontier,frame.stage,frame.esp_stage,frame.esp_update.stage,profile.effect_count_3c3bb8);
 C(!light_updated&&!frame.stage&&profile.effect_count_3c3bb8==1);
 float expected[3],angles[3]={0,30*0x1.1df46ap-6f,0},rotation[16],offset[3],local[4];
 memcpy(offset,child.record.bytes+0x7c,12);
 C(!gh_actor_matrix_rotation_00147728(angles,0,rotation,GH_STATIC_BINARY32_REFERENCE,&pc)&&
   !gh_scene_at_apply_world_001508d8(rotation,offset,local));
 for(unsigned axis=0;axis<3;++axis){float origin;memcpy(&origin,model.model.parts[0].alias_f0+axis*4,4);
  expected[axis]=origin+local[axis];}
 C(!memcmp(point+0x10,expected,sizeof(expected))&&!memcmp(&random,&oracle,sizeof(random)));
 C(!gh_effect_create_esp_pause_002fbe50(effects,create.slot,child.serial,&pc));
 /* Two original pool sweeps promote pending -> hidden -> actual destructor. */
 for(unsigned i=0;i<2;++i){profile.effect_stage=1;frame=(gh_game_effects_frame){.b=fb,.stage=4,.bound=1};frame.identity=&frame;
  C(!gh_game_effects_frame_update_0030f228(&frame,&fb));}
 C(!gh_game_world_light_find_owned_002d9038(light,100,actor)&&
   gh_effect_create_esp_at(effects,create.slot,&child)==GH_EFFECT_UNSUPPORTED&&
   !memcmp(&random,&oracle,sizeof(random)));
 gh_effect_create_forget_on_owner_destroy(effects);
 C(!gh_game_world_light_release_presets(light)&&!gh_enemy_model_release_prefix(&model)&&
   !gh_game_title_player_release(&devil)&&!gh_game_room_pools_release(&pools));
 free(light);free(effects);free(esp);free(emit);free(em);free(rd);
 puts("PASS R100 Devil CORE61: actual EM20 prefix and sole EST row, typed class5 node/light update, owner rejects, model/ESP retries, exact MT and original light destructor");
}

static void test_registered_roulette_light(gh_disc *disc,gh_heap *heap,const void *core,size_t core_size,
 const void *elf,size_t elf_size,int r103)
{
 size_t rn,en;uint8_t *rd=load(disc,r103?"st1/r103.dat":"st1/r100.dat",&rn),*em=load(disc,r103?"em/em00.dat":"em/em02.dat",&en);
 gh_bundle room;gh_room_pools pools={0};gh_boot_work work={.room=r103?0x103:0x100,.canonical_rate574=1};
 put((uint8_t*)&work+0x5e4,0x20000000);
 C(!gh_bundle_open(rd,rn,&room)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*objects;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&
   !gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
 int added,original;C(!gh_game_objects_add_pinned_001fece0(objects,r103?0x204:0x202,em,en,&added)&&added&&
   !gh_game_objects_set_file_extent(objects,r103?0x204:0x202,em,en));
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);
 C(!gh_game_enemy_reset_00290230(init));uint8_t save[GH_CORE_SAVE_BYTES]={0},scenario=0,factory_serial=0;uint32_t fog=0;
 const gh_enemy_entry_bindings eb={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,
   .work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save={save,sizeof(save)},
   .scenario14=&scenario,.factory_serial=&factory_serial,.policy=GH_STATIC_BINARY32_REFERENCE};
 const gh_enemy_request er={.object_kind=r103?0x204:0x202,.dependency_kind=r103?0x200:0x20a,.entry_number=r103?2:0,.flags=r103?0x14000000:0,.appearance=r103?24:0};
 gh_enemy_actor registered={0};
 gh_enemy_entry *entry=&registered.entry;
 C(gh_enemy_entry_002905d0(entry,&eb,&er,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&
   entry->frontier==0x28ebf0&&entry->published&&entry->stage==8);
 gh_actor_model *bound_model=&entry->initialize.model.model;
 gh_title_player_view *view=&entry->object.view;uint8_t *actor=view->bytes;
 C(gh_enemy_entry_model_is_registered(bound_model)&&bound_model->part_count);
 if(r103){
  gh_enemy_ems_live live={.actor=&entry->object,.model=bound_model,.enemy202=&registered};
  C(gh_roulette_target_owner(&live,&work,init,entry->handle)==view);
  uint32_t handle=entry->handle;C(!gh_roulette_target_owner(&live,&work,init,handle+1));
  entry->published=0;C(!gh_roulette_target_owner(&live,&work,init,handle));entry->published=1;
  const uint8_t *resource=entry->initialize.model.resource;entry->initialize.model.resource=NULL;
  C(!gh_roulette_target_owner(&live,&work,init,handle));entry->initialize.model.resource=resource;
  uint32_t flags=entry->request.flags;entry->request.flags=0;
  C(!gh_roulette_target_owner(&live, &work, init, handle));
  entry->request.flags = flags;
  live.held_weapon = 1;
  C(!gh_roulette_target_owner(&live, &work, init, handle));
  live.held_weapon = 0;
  gh_boot_work other = work;
  C(!gh_roulette_target_owner(&live, &other, init, handle));
  C(gh_roulette_target_owner(&live, &work, init, handle) == view);
 }

 put(actor+0x2f4,0x00011500);
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);gh_game_effects *effects=calloc(1,sizeof(*effects));
 C(esp&&emit&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,&room));
 gh_game_mt random;gh_game_mt_seed_0030f2b0(&random,61);gh_game_mt oracle=random;
 gh_effect_create_bindings b={.storage={.effects=effects,.esp=esp,.emitters=emit,
   .esp_bytes=0x100180,.emitter_bytes=0x26060},.work=&work,.random=&random};
 const gh_effect_create_request request={.bank=0,.index=0x61,.actor=view,.mode=6,.selector=-1};
 gh_effect_create_call call={0};C(!gh_effect_create_begin(&call,&request));
 C(gh_game_effect_create_00306528(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.stage==3&&call.frontier==0x303a30);
 uint32_t seed;C(!gh_game_mt_next_0030f348(&oracle,&seed)&&!memcmp(&random,&oracle,sizeof(random)));
 for(unsigned retry=0;retry<2;++retry)C(gh_game_effect_create_00306528(&call,&b)==GH_EFFECT_UNSUPPORTED&&
   !memcmp(&random,&oracle,sizeof(random))&&w(emit+0x26000)==0x80000000u);
 b.model=bound_model;C(!gh_game_effect_create_00306528(&call,&b)&&call.complete&&call.count==1&&call.row==1);
 gh_effect_view est;gh_effect_emitter_view emitter;
 C(!gh_effect_est_at_00306030(effects,0,0x61,&est)&&w(est.bytes+4)==1&&
   !gh_effect_create_emitter_at(effects,0,&emitter)&&emitter.initialized&&
   emitter.record.bytes==est.bytes+16&&emitter.record.bytes[0x133]==5&&
   emitter.actor==view&&emitter.selector==view&&emitter.part==bound_model->parts&&
   emitter.model==bound_model&&w(emitter.payload+0x220)==seed&&
   gh_effect_enemy_light_emitter_is_bound(effects,&emitter)&&!memcmp(&random,&oracle,sizeof(random)));
 for(unsigned trial=0;trial<17;++trial){
  gh_effect_emitter_view v=emitter;const gh_actor_model saved_model=*bound_model;
  const gh_object_view saved_resource=entry->resource;
  const uint8_t *resource=entry->initialize.model.resource;
  if(trial==0)memcpy(actor+0x2fe,&(uint16_t){0x203},2);
  if(trial==1)put(actor+0x564,0x20b);
  if(trial==2)memcpy(actor+0x640,&(uint16_t){1},2);
  if(trial==3)entry->published=0;
  if(trial==4)entry->initialize.model.resource=NULL;
  if(trial==5)view->original_vtable214=0;
  if(trial==6)entry->request.dependency_kind=0x203;
  if(trial==7)++v.serial;
  if(trial==8)v.selector=NULL;
  if(trial==9)++v.part;
  if(trial==10)v.record.bytes+=0x2f0;
  if(trial==11)entry->resource.file_extent_known=0;
  if(trial==12)--entry->resource.file_extent;
  if(trial==13)bound_model->native_identity=NULL;
  if(trial==14){entry->request.dependency_kind=0x26a;put(actor+0x564,0x26a);}
  if(trial==15)++entry->resource.source.generation;
  if(trial==16)entry->resource.source.owner=global;
  if(gh_effect_enemy_light_emitter_is_bound(effects,&v))fprintf(stderr,"REGISTERED_LIGHT_ACCEPTED_FAULT %u\n",trial);
  C(!gh_effect_enemy_light_emitter_is_bound(effects,&v));
  memcpy(actor+0x2fe,&(uint16_t){er.object_kind},2);put(actor+0x564,er.dependency_kind);
  memcpy(actor+0x640,&(uint16_t){er.entry_number},2);entry->published=1;entry->request.dependency_kind=er.dependency_kind;
  entry->initialize.model.resource=resource;entry->resource=saved_resource;
  view->original_vtable214=0x4479c8;*bound_model=saved_model;
 }
 /* Mutable action and placement are not the provider's identity. */
 work.room=0x104;C(gh_effect_enemy_light_emitter_is_bound(effects,&emitter));work.room=r103?0x103:0x100;
 float world[16];uint32_t pc=0;
 C(!gh_effect_node_world_matrix_native(effects,1,0,emitter.serial,world,GH_STATIC_BINARY32_REFERENCE,&pc));
 for(unsigned i=0;i<16;++i)C(isfinite(world[i]));
 gh_effects_frame_globals globals={0};gh_camera_envelope envelope={0};
 gh_game_world_light *light=calloc(1,sizeof(*light));C(light);
 C(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size)&&
   !gh_game_camera_envelope_from_elf(&envelope,elf,elf_size,&pc)&&
   !gh_game_world_light_construct_002d6d80(light)&&!gh_game_world_light_initialize_with_heap_002d6f40(light,&room,heap)&&
   !gh_effect_create_bind_frame_globals(effects,&globals));
 gh_esp_create_bindings cb={.storage=b.storage,.work=&work,.random=&random,.globals=&globals,
   .atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE};
 gh_esp_create_call create={0};C(!gh_esp_create_begin_00300e30(&create,0,emitter.serial));
 C(gh_game_esp_create_00300e30(&create,&cb)==GH_EFFECT_UNSUPPORTED&&create.frontier==0x2e7750&&create.stage==10);
 uint32_t child_seed;C(!gh_game_mt_next_0030f348(&oracle,&child_seed)&&!memcmp(&random,&oracle,sizeof(random)));
 const uint32_t serial=create.serial;globals.world_light=light;
 C(!gh_game_esp_create_00300e30(&create,&cb)&&create.complete&&create.serial==serial&&
   !memcmp(&random,&oracle,sizeof(random)));
 gh_effect_esp_view child;C(!gh_effect_create_esp_at(effects,create.slot,&child)&&child.initialized&&child.type==5&&
   child.light_part==bound_model->parts&&gh_effect_enemy_light_esp_is_bound(effects,&child));
 uint8_t *point=gh_game_world_light_find_owned_002d9038(light,100,actor);
 C(point&&!memcmp(point+0x10,bound_model->parts[0].alias_f0,12));
 for(unsigned trial=0;trial<4;++trial){gh_effect_esp_view rejected=child;
  if(!trial)++rejected.serial;if(trial==1)rejected.selector=NULL;
  if(trial==2)++rejected.light_part;if(trial==3)rejected.record.bytes+=0x2f0;
  C(!gh_effect_enemy_light_esp_is_bound(effects,&rejected));}
 /* Original class5 has a world point light; it does not project a sprite. */
 put(actor+0x2f4,0x00010301);C(gh_effect_enemy_light_emitter_is_bound(effects,&emitter)&&
   gh_effect_enemy_light_esp_is_bound(effects,&child));
 uint32_t clock=0;gh_game_scene_aux profile={.effect_stage=1};globals.factor_741dc0=0x3f800000;
 gh_effects_frame_bindings fb={.storage=b.storage,.work=&work,.globals=&globals,.profile=&profile,
   .clock=roulette_light_clock,.clock_context=&clock,.atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE};
 gh_game_effects_frame frame={.b=fb,.stage=4,.bound=1};frame.identity=&frame;
 const gh_effect_status light_updated=gh_game_effects_frame_update_0030f228(&frame,&fb);
 if(light_updated||frame.stage||profile.effect_count_3c3bb8!=1)
  fprintf(stderr,"CORE61 frame status%d pc%08X stage%u espstage%u updater%u count%u\n",
    light_updated,frame.frontier,frame.stage,frame.esp_stage,frame.esp_update.stage,profile.effect_count_3c3bb8);
 C(!light_updated&&!frame.stage&&profile.effect_count_3c3bb8==1);
 float expected[3],angles[3]={0,30*0x1.1df46ap-6f,0},rotation[16],offset[3],local[4];
 memcpy(offset,child.record.bytes+0x7c,12);
 C(!gh_actor_matrix_rotation_00147728(angles,0,rotation,GH_STATIC_BINARY32_REFERENCE,&pc)&&
   !gh_scene_at_apply_world_001508d8(rotation,offset,local));
 for(unsigned axis=0;axis<3;++axis){float origin;memcpy(&origin,bound_model->parts[0].alias_f0+axis*4,4);
  expected[axis]=origin+local[axis];}
 C(!memcmp(point+0x10,expected,sizeof(expected))&&!memcmp(&random,&oracle,sizeof(random)));
 C(!gh_effect_create_esp_pause_002fbe50(effects,create.slot,child.serial,&pc));
 /* Two original pool sweeps promote pending -> hidden -> actual destructor. */
 for(unsigned i=0;i<2;++i){profile.effect_stage=1;frame=(gh_game_effects_frame){.b=fb,.stage=4,.bound=1};frame.identity=&frame;
  C(!gh_game_effects_frame_update_0030f228(&frame,&fb));}
 C(!gh_game_world_light_find_owned_002d9038(light,100,actor)&&
   gh_effect_create_esp_at(effects,create.slot,&child)==GH_EFFECT_UNSUPPORTED&&
   !memcmp(&random,&oracle,sizeof(random)));
 gh_effect_create_forget_on_owner_destroy(effects);
 C(!gh_game_world_light_release_presets(light)&&!gh_enemy_entry_abort_prefix(entry));
 gh_game_objects_destroy(objects);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&pools));
 free(init);free(light);free(effects);free(esp);free(emit);free(em);free(rd);
 puts("PASS registered EM0A CORE61: real factory/root/sole EST,17 owner negatives and ESP serial/part/row rejection, class5 point-light update, suspended create/seed retry and original light destructor");
}


static void test_r103_paired_wide_strike_request(gh_disc *disc)
{
 size_t size;
 uint8_t *resource=load(disc,"em/em04.dat",&size);
 C(size>=0x1a4);
 const size_t sequence=w(resource+0x1a0);
 C(sequence<=size&&size-sequence>=0x20&&!memcmp(resource+sequence,"SEQ\0",4));
 const uint8_t *seq=resource+sequence;
 const size_t table=(size_t)seq[0x14]|((size_t)seq[0x15]<<8);
 C(seq[0x16]==1&&seq[0x17]==0&&table<=size-sequence&&size-sequence-table>=12);
 const uint8_t *record=seq+table;
 C(record[7]==0x58&&record[8]==0x2b&&record[9]==0xff&&record[10]==3);
 uint8_t bytes[0x1651]={0};
 gh_title_player_view actor={.bytes=bytes,.size=sizeof(bytes),.original_vtable214=0x4479c8};
 put(bytes+0x214,actor.original_vtable214);
 memcpy(bytes+0x2fe,&(uint16_t){0x204},2);
 bytes[0x1650]=15;
 put(bytes+0x2f4,0x00011500);
 put(bytes+0x114,0x3f800000);
 gh_effect_create_request request={.bank=record[7],.index=record[8],.actor=&actor,
    .mode=(int32_t)w(record),.selector=-1};
 for(uint16_t stamp=0;stamp<2;++stamp){
  gh_effect_create_call call={0};
  put(bytes+0x564,0x214u+stamp);
  memcpy(bytes+0x640,&(uint16_t){(uint16_t)(1-stamp)},2);
  C(gh_effect_create_actor_sequence_0014fb48(&call,&request,w(bytes+0x114))==GH_EFFECT_UNSUPPORTED&&!call.active);
  memcpy(bytes+0x640,&stamp,2);
  C(!gh_effect_create_actor_sequence_0014fb48(&call,&request,w(bytes+0x114))&&call.active);
 }
 free(resource);
}

static void test_r100_stamp20_wide_strike(gh_disc *disc,gh_heap *heap,const void *core,size_t core_size)
{
 size_t rn,en;uint8_t *rd=load(disc,"st1/r100.dat",&rn),*em=load(disc,"em/em02.dat",&en);
 const uint8_t sequence_effect[]={0,0,0,0,0,0,0,0x58,0x2b,0xff,3,0};
 C(en>0x1a9710&&w(em+0x19c)==0x1a8280&&w(em+0x1a0)==0x1a9680&&
   !memcmp(em+0x1a9704,sequence_effect,sizeof(sequence_effect)));
 gh_bundle room;gh_room_pools pools={0};gh_boot_work work={.room=0x100};
 gh_game_title_player enemy={0};int original;uint32_t fog=0;
 C(!gh_bundle_open(rd,rn,&room)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 C(!gh_enemy202_allocate_003130e0(&enemy,heap,&work,&original)&&original);
 uint8_t *actor=enemy.view.bytes;
 memcpy(actor+0x2fe,&(uint16_t){0x202},2);put(actor+0x564,0x200);
 gh_object_view resource={.bytes=em,.kind=0x202,.size=en,.file_extent=en,.file_extent_known=1};
 gh_enemy_model model={0};
 C(!gh_enemy_model_initialize_00208268(&model,&enemy.view,&resource,&work,&pools,heap,&fog,
   GH_STATIC_BINARY32_REFERENCE,&original)&&original&&model.model.part_count>25);
 memcpy(actor+0x640,&(uint16_t){20},2);actor[0x1650]=0;put(actor+0x16c4,6);
 put(actor+0x2f4,0x00011500);put(actor+0x114,0x3f800000);
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 gh_game_effects *effects=calloc(1,sizeof(*effects));
 C(esp&&emit&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,
   emit,0x26060,core,core_size,&room));
 gh_game_mt random;gh_game_mt_seed_0030f2b0(&random,20);const gh_game_mt initial=random;
 gh_effect_create_bindings b={.storage={.effects=effects,.esp=esp,.emitters=emit,
   .esp_bytes=0x100180,.emitter_bytes=0x26060},.work=&work,.random=&random,.model=&model.model};
 gh_effect_create_request request={.bank=sequence_effect[7],.index=sequence_effect[8],
   .actor=&enemy.view,.mode=(int32_t)w(sequence_effect),.selector=-1};
 for(unsigned trial=0;trial<11;++trial){
  const uint32_t vtable=enemy.view.original_vtable214;
  gh_effect_create_request rejected=request;uint32_t scale=w(actor+0x114);
  if(trial==0)memcpy(actor+0x2fe,&(uint16_t){0x203},2);
  if(trial==1)put(actor+0x564,0x203);
  if(trial==2)memcpy(actor+0x640,&(uint16_t){21},2);
  if(trial==3)actor[0x1650]=1;
  if(trial==4)put(actor+0x16c4,5);
  if(trial==5)put(actor+0x2f4,0x00001500);
  if(trial==6)put(actor+0x2f4,0x01011500);
  if(trial==7)enemy.view.original_vtable214=0;
  if(trial==8)rejected.mode=1;
  if(trial==9)rejected.selector=0;
  if(trial==10)scale=0x3f851eb8;
  gh_effect_create_call call={0};
  C(gh_effect_create_actor_sequence_0014fb48(&call,&rejected,scale)==GH_EFFECT_UNSUPPORTED&&
    !call.active&&!w(emit+0x26000)&&!memcmp(&random,&initial,sizeof(random)));
  memcpy(actor+0x2fe,&(uint16_t){0x202},2);put(actor+0x564,0x200);
  memcpy(actor+0x640,&(uint16_t){20},2);actor[0x1650]=0;put(actor+0x16c4,6);
  put(actor+0x2f4,0x00011500);enemy.view.original_vtable214=vtable;
 }
 gh_effect_view est;C(!gh_effect_est_at_00306030(effects,0x58,0x2b,&est)&&
   est.size>=16+6*0x2f0&&w(est.bytes+4)==6);
 gh_effect_create_call call={0};
 C(!gh_effect_create_actor_sequence_0014fb48(&call,&request,w(actor+0x114)));
 work.room=0x200;
 C(gh_game_effect_create_00306528(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x3066d0&&
   !w(emit+0x26000)&&!memcmp(&random,&initial,sizeof(random)));
 work.room=0x100;
 unsigned bank=0;while(bank<64&&effects->resources[bank].kind!=0x58)++bank;C(bank<64);
 const gh_effect_view table=effects->resources[bank].tbl1;
 uint8_t *bad=malloc(table.size);C(bad);memcpy(bad,table.bytes,table.size);
 bad[(size_t)(est.bytes-table.bytes)+16+0xbe]^=1;
 effects->resources[bank].tbl1=(gh_effect_view){bad,table.size};
 C(gh_game_effect_create_00306528(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x3066d0&&
   !w(emit+0x26000)&&!memcmp(&random,&initial,sizeof(random)));
 effects->resources[bank].tbl1=table;free(bad);
 b.model=NULL;
 C(gh_game_effect_create_00306528(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x303a30&&call.stage==3);
 const gh_game_mt pending=random;
 for(unsigned retry=0;retry<2;++retry)C(gh_game_effect_create_00306528(&call,&b)==GH_EFFECT_UNSUPPORTED&&
   !memcmp(&random,&pending,sizeof(random))&&w(emit+0x26000)==0x80000000u);
 b.model=&model.model;
 C(!gh_game_effect_create_00306528(&call,&b)&&call.complete&&call.row==6&&w(emit+0x26000)==0xfc000000u);
 gh_game_mt oracle=initial;const uint8_t parts[]={25,24,21,20,24,21},types[]={0x12,0x20,0x12,0x20,0x1a,0x1a};
 for(unsigned i=0;i<6;++i){
  gh_effect_emitter_view emitter;const uint8_t *row=est.bytes+16+i*0x2f0;uint32_t seed=row[0x28e];
  if(!seed)C(!gh_game_mt_next_0030f348(&oracle,&seed));
  C(!gh_effect_create_emitter_at(effects,i,&emitter)&&emitter.initialized&&emitter.record.bytes==row&&
    emitter.model==&model.model&&emitter.part==&model.model.parts[parts[i]]&&
    row[0xbe]==parts[i]&&row[0x133]==types[i]&&w(emitter.payload+0x220)==seed&&
    gh_effect_em00_attack_emitter_is_bound(&emitter));
  unsigned slot;uint32_t serial,frontier;int allocated;
  C(!gh_effect_create_esp_allocate_002faa88(&b.storage,i,emitter.serial,&slot,&serial,&allocated,&frontier)&&allocated);
  gh_effect_esp_view child;C(!gh_effect_create_esp_at(effects,slot,&child)&&child.type==types[i]&&
    child.record.bytes==row&&gh_effect_em00_attack_esp_is_bound(effects,&child));
  C(!gh_effect_create_esp_abort_partial(effects,slot,serial));
 }
 C(!memcmp(&random,&oracle,sizeof(random)));
 const gh_game_mt completed=random;
 C(!gh_game_effect_create_00306528(&call,&b)&&!memcmp(&random,&completed,sizeof(random))&&w(emit+0x26000)==0xfc000000u);
 /* Particle consumers retain the authenticated owner after the move changes. */
 put(actor+0x2f4,0x10000);gh_effect_emitter_view retained;
 C(!gh_effect_create_emitter_at(effects,0,&retained)&&gh_effect_em00_attack_emitter_is_bound(&retained));
 /* A different stamp and live dependency cannot turn an unregistered
  * MD0 into the owner of an issued capture. */
 put(actor+0x564,0x202);memcpy(actor+0x640,&(uint16_t){29},2);
 put(actor+0x16c4,2);put(actor+0x2f4,0x11800);
 request.index=0x29;call=(gh_effect_create_call){0};
 C(!gh_effect_create_begin(&call,&request)&&
   gh_game_effect_create_00306528(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x3066d0&&
   !memcmp(&completed,&random,sizeof(random))&&w(emit+0x26000)==0xfc000000u);
 gh_effect_create_forget_on_owner_destroy(effects);
 C(!gh_enemy_model_release_prefix(&model)&&!gh_game_title_player_release(&enemy)&&!gh_game_room_pools_release(&pools));
 free(effects);free(esp);free(emit);free(em);free(rd);
 puts("PASS R100 stamp20 kind202 EM02 row19C/SEQ1A9680 CORE58:2B: real six EST rows and emitter/ESP consumers, 11 tuple rejects, room/descriptor and model retry RNG");
}

typedef struct {unsigned packets,retries;int reject,allow_sweep;} death_sprite_packets;
static gh_effect_status death_sprite_emit(void *opaque,const gh_effect_trans_packet *packet)
{
 death_sprite_packets *p=opaque;
 C((packet->kind==GH_EFFECT_PASS_SPRITE&&(packet->original_callee==0x2fec38||
   (p->allow_sweep&&(packet->original_callee==0x2edf70||packet->original_callee==0x2ec398))))||
   (p->allow_sweep&&((packet->kind==GH_EFFECT_PASS_SCENE_WARP&&packet->original_callee==0x2f02b8)||
    (packet->kind==GH_EFFECT_PASS_SCENE_CAPTURE&&packet->original_callee==0x2fa620))));
 if(p->reject){p->reject=0;++p->retries;return GH_EFFECT_UNSUPPORTED;}
 ++p->packets;return GH_EFFECT_OK;
}
static uint32_t death_sprite_clock(void *opaque){return ++*(uint32_t *)opaque;}
static gh_effect_status death_create_checked(gh_effect_create_call *call,
 const gh_effect_create_bindings *bindings,const char *where)
{
 const gh_effect_status status=gh_game_effect_create_00306528(call,bindings);
 if(status||!call->complete)fprintf(stderr,
   "death20 %s status%u pc%08X stage%u row%u/%u slot%u config%u bank%u index%u mode%d\n",
   where,status,call->frontier,call->stage,call->row,call->count,call->slot,
   call->configuration_positioned,call->request.bank,call->request.index,call->request.mode);
 return status;
}
static void test_r100_stamp20_death_retirement(gh_disc *disc,context *c,
 const void *core,size_t core_size,const gh_title_player_view *player)
{
 size_t rn,en;uint8_t *rd=load(disc,"st1/r100.dat",&rn),*em=load(disc,"em/em02.dat",&en);
 gh_bundle room;gh_room_pools pools={0};gh_boot_work work={.room=0x100,.canonical_rate574=1};
 put((uint8_t *)&work+0x5e4,0x20000000);
 gh_game_title_player enemy={0};int original;uint32_t fog=0;
 C(!gh_bundle_open(rd,rn,&room)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,c->heap));
 C(!gh_enemy202_allocate_003130e0(&enemy,c->heap,&work,&original)&&original);
 uint8_t *actor=enemy.view.bytes;
 memcpy(actor+0x2fe,&(uint16_t){0x202},2);put(actor+0x564,0x200);
 gh_object_view resource={.bytes=em,.kind=0x202,.size=en,.file_extent=en,.file_extent_known=1};
 gh_enemy_model model={0};
 C(!gh_enemy_model_initialize_00208268(&model,&enemy.view,&resource,&work,&pools,c->heap,&fog,
   GH_STATIC_BINARY32_REFERENCE,&original)&&original);
 memcpy(actor+0x640,&(uint16_t){20},2);actor[0x1650]=0;put(actor+0x16c4,0);
 memcpy(actor+0x54a,&(uint16_t){0},2);put(actor+0x2f4,0x00000202);
 put(actor+0x250,0x00210020);put(actor+0x24c,0x3f000000);
 actor[0x2b6]=255;actor[0x2b7]=128;actor[0x2bc]=200;
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 gh_game_effects *effects=calloc(1,sizeof(*effects));
 gh_game_init_state *init=calloc(1,sizeof(*init));
 C(esp&&emit&&effects&&init);gh_game_init_state_initialize(init);
 gh_game_mt_seed_0030f2b0(&init->random,20);
 C(!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,&room));
 const gh_effect_release_bindings storage={.effects=effects,.esp=esp,.emitters=emit,
   .esp_bytes=0x100180,.emitter_bytes=0x26060};
 gh_effect_create_bindings producer={.storage=storage,.work=&work,.random=&init->random,.model=&model.model};
 gh_effect_create_call create={0};
 C(!gh_effect_create_enemy_death_part0_00306900(&create,&enemy.view,-1)&&
   !gh_game_effect_create_00306528(&create,&producer)&&create.complete&&create.count==1);
 gh_effect_emitter_view source;C(!gh_effect_create_emitter_at(effects,create.slot,&source));
 const uint32_t source_serial=source.serial;
 gh_effect_view est;C(!gh_effect_est_at_00306030(effects,0x58,2,&est)&&w(est.bytes+4)==1&&
   source.record.bytes==est.bytes+16&&source.record.bytes[0x133]==0x1a);
 C((uintptr_t)est.bytes>=(uintptr_t)core&&(uintptr_t)est.bytes-(uintptr_t)core<core_size&&
   est.size<=core_size-((uintptr_t)est.bytes-(uintptr_t)core));
 uint8_t original_record[0x2f0];memcpy(original_record,source.record.bytes,sizeof(original_record));
 gh_effects_frame_globals globals={0};gh_camera_envelope envelope={0};uint32_t pc=0,clock=0;
 gh_game_scene_tables actors={0};gh_game_scene_aux profile={0};
 C(!gh_effects_frame_globals_from_elf(&globals,c->elf,c->elf_size)&&
   !gh_game_camera_envelope_from_elf(&envelope,c->elf,c->elf_size,&pc)&&
   !gh_scene_actors_0012e670(&actors,&room));
 producer.atan_coeff=envelope.atan_coeff;
 const gh_effects_frame_bindings update={.storage=storage,.work=&work,.init=init,
   .current_player=player,.globals=&globals,.profile=&profile,.clock=death_sprite_clock,
   .clock_context=&clock,.atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.actors=&actors};
 gh_game_effects_frame frame={0};unsigned age=0;
 for(;age<120;++age){
  gh_effect_status status=gh_game_effects_frame_update_0030f228(&frame,&update);
  if(status)fprintf(stderr,"death20 spawn age%u status%u pc%08X em%u esp%u\n",age,status,frame.frontier,frame.emitter_index,frame.esp_index);
  C(!status);
  if(!(w(emit+0x26000+(create.slot>>5)*4)&(0x80000000u>>(create.slot&31))))break;
 }
 C(age<120);
 unsigned slots[1024],live=0;
 for(unsigned slot=0;slot<1024;++slot){gh_effect_esp_view v;
  if(gh_effect_create_esp_at(effects,slot,&v))continue;
  C(v.initialized&&v.type==0x1a&&v.actor==&enemy.view&&v.selector==&enemy.view&&
    v.parent_emitter==-1&&v.previous==-1&&v.next==-1&&!w(v.payload+4)&&!w(v.payload+0x120)&&
    v.target120_known_null&&v.emitter_slot==create.slot&&v.emitter_serial==source_serial&&
    v.record.bytes==est.bytes+16&&w(v.payload+0x23a)==0x00020058&&w(v.payload+0x10c)==UINT32_MAX);
  slots[live++]=slot;
 }
 C(live>0);
 /* Reuse the original emitter slot for a different immutable EST family;
  * the old ESPs must retain their own birth row and serial independently. */
 gh_effect_create_call other={0};const uint32_t zero_position[3]={0,0,0};
 C(!gh_effect_create_om_sparkle_begin_00306838(&other,zero_position)&&
   !death_create_checked(&other,&producer,"source-slot-reuse")&&other.complete);
 gh_effect_emitter_view replacement;C(!gh_effect_create_emitter_at(effects,create.slot,&replacement)&&
   replacement.serial!=source_serial&&replacement.record.bytes!=est.bytes+16);
 put(actor+0x2f4,0x00040202);put(actor+0x250,0xe0210020);
 const gh_game_mt retained_random=init->random;
 for(unsigned trial=0;trial<8;++trial){
  uint32_t old=0;unsigned offset=0;int borrowed=0;
  switch(trial){case 0:offset=0x640;break;case 1:offset=0x564;break;case 2:offset=0x16c4;break;
   case 3:offset=0x1650;break;case 4:offset=0x548;break;case 5:offset=0x2f4;break;case 6:offset=0x250;break;
   default:break;}
  const uint32_t vt=enemy.view.original_vtable214;
  if(trial<7){old=w(actor+offset);put(actor+offset,old^(trial==4?0x10000u:trial==6?0x8000u:1u));}
  else enemy.view.original_vtable214=0;
  C(!gh_effect_create_prepare_actor_retirement(effects,&enemy.view)&&
    !gh_effect_create_actor_has_live_refs(effects,&enemy.view,&borrowed)&&borrowed);
  if(trial<7)put(actor+offset,old);else enemy.view.original_vtable214=vt;
 }
 for(unsigned trial=0;trial<3;++trial){
  const unsigned offset=trial==0?4:trial==1?0x120:0x11c;
  uint32_t prior[1024];
  for(unsigned i=0;i<live;++i){uint8_t *p=esp+(size_t)slots[i]*0x400;
   prior[i]=w(p+offset);put(p+offset,prior[i]|(trial==2?0x80u:1u));}
  int blocked=0;C(!gh_effect_create_prepare_actor_retirement(effects,&enemy.view)&&
    !gh_effect_create_actor_has_live_refs(effects,&enemy.view,&blocked)&&blocked&&
    !memcmp(&init->random,&retained_random,sizeof(retained_random)));
  for(unsigned i=0;i<live;++i){gh_effect_esp_view v;C(!gh_effect_create_esp_at(effects,slots[i],&v)&&
    v.actor==&enemy.view&&!v.retired_actor.valid);put(v.payload+offset,prior[i]);}
 }
 uint8_t *before=malloc(0x100180);C(before);memcpy(before,esp,0x100180);
 int borrowed=1;
 C(!gh_effect_create_prepare_actor_retirement(effects,&enemy.view)&&
   !gh_effect_create_actor_has_live_refs(effects,&enemy.view,&borrowed)&&!borrowed&&
   !memcmp(before,esp,0x100180)&&!memcmp(&init->random,&retained_random,sizeof(retained_random)));
 for(unsigned i=0;i<live;++i){gh_effect_esp_view v;C(!gh_effect_create_esp_at(effects,slots[i],&v)&&
   !v.actor&&!v.selector&&v.retired_actor.valid&&v.retired_actor.flags==0xe0210020&&
   v.retired_actor.tint_alpha==0.5f&&v.retired_actor.opacity[1]==128&&
   !memcmp(v.record.bytes,original_record,sizeof(original_record))&&gh_effect_knockdown_esp_is_bound(effects,&v));
  gh_effect_esp_view forged=v;++forged.serial;C(!gh_effect_knockdown_esp_is_bound(effects,&forged));
  forged=v;forged.record.bytes+=0x2f0;C(!gh_effect_knockdown_esp_is_bound(effects,&forged));
  float alpha=0;C(!gh_effect_actor_sprite_alpha_002fec38(effects,&v,128,1,&alpha,&pc)&&alpha>25&&alpha<26);
 }
 C(!gh_effect_create_prepare_actor_retirement(effects,&enemy.view)&&!memcmp(before,esp,0x100180));
 const gh_title_player_view *retired_owner=&enemy.view;
 const size_t old_actor_size=enemy.view.size;
 C(!gh_enemy_model_release_prefix(&model));
 /* Poison the actual old backing while it is still a live allocation.
  * Retirement alpha must use the retained snapshot, not the old actor,
  * released model, or overwritten resource. No freed bytes are written. */
 memset(enemy.view.bytes,0xa5,old_actor_size);
 memset(&model,0xa5,sizeof(model));memset(em,0xa5,en);
 for(unsigned i=0;i<live;++i){
  gh_effect_esp_view v;float alpha=0;
  C(!gh_effect_create_esp_at(effects,slots[i],&v)&&!v.actor&&!v.selector&&
    v.retired_actor.valid&&gh_effect_knockdown_esp_is_bound(effects,&v));
  C(!gh_effect_actor_sprite_alpha_002fec38(effects,&v,128,1,&alpha,&pc)&&alpha>25&&alpha<26);
 }
 C(!memcmp(before,esp,0x100180)&&!memcmp(&init->random,&retained_random,sizeof(retained_random)));
 const size_t heap_with_actor=gh_heap_used(c->heap);
 C(heap_with_actor>=old_actor_size&&!gh_game_title_player_release(&enemy)&&
   !enemy.view.bytes&&!enemy.allocation.pointer&&gh_heap_used(c->heap)==heap_with_actor-old_actor_size);
 free(em);em=NULL;
 /* Reuse the published descriptor at a guaranteed identical address via
  * the real allocator/constructor; its new backing may be anywhere. */
 C(!gh_enemy202_allocate_003130e0(&enemy,c->heap,&work,&original)&&original&&
   &enemy.view==retired_owner&&gh_heap_used(c->heap)==heap_with_actor);
 memset(enemy.view.bytes,0xa5,enemy.view.size);
 borrowed=1;
 C(!gh_effect_create_actor_has_live_refs(effects,retired_owner,&borrowed)&&!borrowed);
 gh_display_state display={0};gh_game_pl_camera camera={0};
 C(!gh_display_state_from_elf(&display,c->elf,c->elf_size)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff)&&
   !gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 const float target[3]={0,0,0},eye[3]={2,2,5};memcpy(camera.fields+0x200,target,12);memcpy(camera.fields+0x210,eye,12);
 const gh_camera_projection_display settings={&display.screen_width,&display.screen_height_bits,
   &display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
 C(!gh_game_camera_project_00138740(&camera,&settings,&pc));init->active_camera=camera.identity;
 gh_stage_textures *textures=NULL;C(!gh_stage_textures_create(&textures));
 death_sprite_packets packets={.reject=1};
 const gh_effects_trans_bindings draw={.storage=storage,.work=&work,.globals=&globals,.display=&display,
   .policy=GH_STATIC_BINARY32_REFERENCE,.cvt_policy=GH_FRAME_CHOP_REFERENCE,.emit=death_sprite_emit,
   .context=&packets,.camera=&camera,.init=init,.textures=textures};
 unsigned pending_seen=0,hidden_seen=0;
 for(age=0;age<160;++age){
  gh_game_effects_trans trans={0};gh_effect_status status=gh_game_effects_trans_002fb310(&trans,&draw);
  if(status){C(packets.retries==1&&trans.pending);C(!gh_game_effects_trans_002fb310(&trans,&draw));}
  /* Exercise the original ESP scan/Move/destructor phase independently of
   * the unrelated replacement emitter; it must not spawn extra particles. */
  frame=(gh_game_effects_frame){.b=update,.stage=4,.bound=1};frame.identity=&frame;
  C(trans.complete&&!gh_game_effects_frame_update_0030f228(&frame,&update));
  unsigned remaining=0;for(unsigned i=0;i<32;i++){
   remaining|=w(esp+0x100000+4*i);pending_seen|=w(esp+0x100080+4*i);
   hidden_seen|=w(esp+0x100100+4*i);
  }
  if(!remaining)break;
 }
 C(age<160&&pending_seen&&hidden_seen&&packets.packets>0&&packets.retries==1&&!memcmp(&init->random,&retained_random,sizeof(retained_random))&&
   !memcmp(est.bytes+16,original_record,sizeof(original_record)));
 gh_stage_textures_destroy(textures);gh_effect_create_forget_on_owner_destroy(effects);
 C(!gh_game_title_player_release(&enemy)&&!gh_game_room_pools_release(&pools));
 free(before);free(effects);free(esp);free(emit);free(init);free(rd);
 printf("PASS R100 stamp20 original 58:02: %u live sprites, owner/model/resource freed and reused, unchanged payload/MT, draw retry and natural Move/Trans destruction\n",live);
}

static void test_r100_stamp19_alive_root_effect(gh_disc *disc,context *c,
 const void *core,size_t core_size,const gh_title_player_view *player)
{
 size_t rn,en;uint8_t *rd=load(disc,"st1/r100.dat",&rn),*em=load(disc,"em/em02.dat",&en);
 const uint8_t record[12]={0xff,0xff,0xff,0xff,0,0,0,0x58,2,0,1,0};
 C(en>0x273d80&&w(em+0x630)==0x272a00&&w(em+0x634)==0x273d40&&
   em[0x273d5c]==1&&!memcmp(em+0x273d74,record,sizeof(record)));
 gh_bundle room;gh_room_pools pools={0};gh_boot_work work={.room=0x100,.canonical_rate574=1};
 put((uint8_t *)&work+0x5e4,0x20000000);
 gh_game_title_player enemy={0};int original;uint32_t fog=0;
 C(!gh_bundle_open(rd,rn,&room)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,c->heap)&&
   !gh_enemy202_allocate_003130e0(&enemy,c->heap,&work,&original)&&original);
 uint8_t *actor=enemy.view.bytes;
 memcpy(actor+0x2fe,&(uint16_t){0x202},2);put(actor+0x564,0x203);
 gh_object_view resource={.bytes=em,.kind=0x202,.size=en,.file_extent=en,.file_extent_known=1};
 gh_enemy_model model={0};
 C(!gh_enemy_model_initialize_00208268(&model,&enemy.view,&resource,&work,&pools,c->heap,&fog,
   GH_STATIC_BINARY32_REFERENCE,&original)&&original);
 memcpy(actor+0x640,&(uint16_t){19},2);actor[0x1650]=0;put(actor+0x16c4,0);
 memcpy(actor+0x54a,&(uint16_t){6},2);put(actor+0x2f4,0x00030a01);
 put(actor+0x16d0,0x04210002);put(actor+0x16d4,0x08000000);
 /* Explicit part0 uses original306900's unit scale, independently of114. */
 put(actor+0x114,0x3f851eb8);put(actor+0x24c,0x3f800000);
 actor[0x2b6]=actor[0x2b7]=actor[0x2bc]=255;
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 gh_game_effects *effects=calloc(1,sizeof(*effects));gh_game_init_state *init=calloc(1,sizeof(*init));
 C(esp&&emit&&effects&&init);gh_game_init_state_initialize(init);gh_game_mt_seed_0030f2b0(&init->random,19);
 C(!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,&room));
 const gh_effect_release_bindings storage={.effects=effects,.esp=esp,.emitters=emit,.esp_bytes=0x100180,.emitter_bytes=0x26060};
 gh_effect_create_bindings producer={.storage=storage,.work=&work,.random=&init->random};
 gh_effect_create_call create={0};
 C(!gh_effect_create_enemy_death_part0_00306900(&create,&enemy.view,(int32_t)w(record)));
 C(gh_game_effect_create_00306528(&create,&producer)==GH_EFFECT_UNSUPPORTED&&create.stage==3&&create.frontier==0x303a30);
 const gh_game_mt pending=init->random;
 for(unsigned retry=0;retry<2;++retry)C(gh_game_effect_create_00306528(&create,&producer)==GH_EFFECT_UNSUPPORTED&&
   !memcmp(&pending,&init->random,sizeof(pending))&&w(emit+0x26000)==0x80000000);
 producer.model=&model.model;
 C(!gh_game_effect_create_00306528(&create,&producer)&&create.complete&&create.count==1);
 gh_effect_emitter_view source;gh_effect_view est;
 C(!gh_effect_create_emitter_at(effects,create.slot,&source)&&source.actor==&enemy.view&&source.selector==&enemy.view&&
   source.model==&model.model&&source.part==model.model.parts&&source.payload[0x1ec]==0&&
   w(source.payload+0x18c)==0x00020058&&w(source.payload+0x110)==UINT32_MAX&&w(source.payload+0x1e0)==0x3f800000&&
   gh_effect_stamp19_death_part_is_bound(&source)&&!gh_effect_est_at_00306030(effects,0x58,2,&est)&&
   w(est.bytes+4)==1&&source.record.bytes==est.bytes+16&&source.record.bytes[0x133]==0x1a);
 gh_effect_emitter_view forged=source;forged.part=model.model.parts+1;C(!gh_effect_stamp19_death_part_is_bound(&forged));
 forged=source;forged.selector=NULL;C(!gh_effect_stamp19_death_part_is_bound(&forged));
 const uint32_t program=w(source.payload+0x18c);put(source.payload+0x18c,0x00030058);
 C(!gh_effect_stamp19_death_part_is_bound(&source));put(source.payload+0x18c,program);
 gh_effects_frame_globals globals={0};gh_camera_envelope envelope={0};gh_game_scene_tables actors={0};
 uint32_t pc=0,clock=0;gh_game_scene_aux profile={0};
 C(!gh_effects_frame_globals_from_elf(&globals,c->elf,c->elf_size)&&
   !gh_game_camera_envelope_from_elf(&envelope,c->elf,c->elf_size,&pc)&&!gh_scene_actors_0012e670(&actors,&room));
 const gh_effects_frame_bindings update={.storage=storage,.work=&work,.init=init,.current_player=player,
   .globals=&globals,.profile=&profile,.clock=death_sprite_clock,.clock_context=&clock,
   .atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.actors=&actors};
 gh_display_state display={0};gh_game_pl_camera camera={0};
 C(!gh_display_state_from_elf(&display,c->elf,c->elf_size)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff)&&
   !gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 const float target[3]={0,0,0},eye[3]={2,2,5};memcpy(camera.fields+0x200,target,12);memcpy(camera.fields+0x210,eye,12);
 const gh_camera_projection_display settings={&display.screen_width,&display.screen_height_bits,
   &display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
 C(!gh_game_camera_project_00138740(&camera,&settings,&pc));init->active_camera=camera.identity;
 gh_stage_textures *textures=NULL;C(!gh_stage_textures_create(&textures));death_sprite_packets packets={.reject=1};
 const gh_effects_trans_bindings draw={.storage=storage,.work=&work,.globals=&globals,.display=&display,
   .policy=GH_STATIC_BINARY32_REFERENCE,.cvt_policy=GH_FRAME_CHOP_REFERENCE,.emit=death_sprite_emit,
   .context=&packets,.camera=&camera,.init=init,.textures=textures};
 gh_game_effects_frame frame={0};unsigned age=0,children=0,pending_seen=0,hidden_seen=0;
 for(;age<160;++age){
  const gh_effect_status fx=gh_game_effects_frame_update_0030f228(&frame,&update);
  if(fx)fprintf(stderr,"aliveA01 dust Update age%u status%u pc%08X em%u esp%u\n",age,fx,frame.frontier,frame.emitter_index,frame.esp_index);
  C(!fx&&w(actor+0x2f4)==0x00030a01&&(w(actor+0x548)>>16)==6&&
    w(actor+0x16d0)==0x04210002&&w(actor+0x16d4)==0x08000000);
  for(unsigned slot=0;slot<1024;++slot){gh_effect_esp_view v;if(gh_effect_create_esp_at(effects,slot,&v))continue;
   C(v.type==0x1a&&v.actor==&enemy.view&&v.selector==&enemy.view&&!v.retired_actor.valid&&
     v.record.bytes==est.bytes+16&&gh_effect_knockdown_esp_is_bound(effects,&v));++children;}
  gh_game_effects_trans trans={0};const gh_effect_status rendered=gh_game_effects_trans_002fb310(&trans,&draw);
  if(rendered){C(packets.retries==1&&trans.pending);C(!gh_game_effects_trans_002fb310(&trans,&draw));}
  C(trans.complete);
  unsigned active=w(emit+0x26000);
  for(unsigned i=0;i<32;++i){active|=w(esp+0x100000+4*i);pending_seen|=w(esp+0x100080+4*i);hidden_seen|=w(esp+0x100100+4*i);}
  if(!active)break;
 }
 C(age<160&&children&&pending_seen&&hidden_seen&&packets.packets&&packets.retries==1);
 gh_stage_textures_destroy(textures);gh_effect_create_forget_on_owner_destroy(effects);
 C(!gh_enemy_model_release_prefix(&model)&&!gh_game_title_player_release(&enemy)&&!gh_game_room_pools_release(&pools));
 free(effects);free(esp);free(emit);free(init);free(em);free(rd);
 puts("PASS live R100 stamp19 HP6/A01 phase3: original EM02 SEQ273D40 part0/flags1 CORE58:02 root constructor, retry MT, ESP1A Move/Trans and natural destruction without HP/state edits");
}

/* Real entry prefix owns the EM02 MD2/room registry; no fake enemy wrapper. */
static void test_em0a_attack_effects(gh_disc *disc,context *c,const void *core,size_t core_size,
 const gh_title_player_view *player,int approach)
{
 size_t rn,en;uint8_t *rd=load(disc,approach?"st1/r105.dat":"st1/r100.dat",&rn),*em=load(disc,"em/em02.dat",&en);
 gh_bundle room;gh_room_pools pools={0};gh_boot_work work={.room=approach?0x105:0x100,.canonical_rate574=1};
 put((uint8_t *)&work+0x5e4,0x20000000);
 C(!gh_bundle_open(rd,rn,&room)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,c->heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*objects;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&
   !gh_stage_slots_reset(&gs,c->heap)&&!gh_stage_slots_reset(&rs,c->heap));
 int added,original;C(!gh_game_objects_add_pinned_001fece0(objects,0x202,em,en,&added)&&added&&
   !gh_game_objects_set_file_extent(objects,0x202,em,en));
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);
 C(!gh_game_enemy_reset_00290230(init));uint8_t save[GH_CORE_SAVE_BYTES]={0},scenario=0,serial=0;uint32_t fog=0;
 const gh_enemy_entry_bindings eb={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,
   .work=&work,.room_heap=c->heap,.packet_heap=c->heap,.fog_rgb=&fog,.save={save,sizeof(save)},
   .scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE};
 const gh_enemy_request er={.object_kind=0x202,.dependency_kind=0x20a,.entry_number=approach?3:0};
 gh_enemy_entry entry={0};
 C(gh_enemy_entry_002905d0(&entry,&eb,&er,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&
   entry.frontier==0x28ebf0&&entry.published&&entry.stage==8);
 gh_actor_model *model=&entry.initialize.model.model;gh_title_player_view *actor=&entry.object.view;
 C(model->enemy_entry==&entry&&model->ready&&model->parts_ready&&model->part_count==31&&
   entry.initialize.model.occurrence==2&&model->native_identity==model);
 actor->bytes[0x1650]=approach?0:3;put(actor->bytes+0x16c4,approach?2:9);memcpy(actor->bytes+0x54a,&(uint16_t){148},2);
 put(actor->bytes+0x114,0x3f800000);put(actor->bytes+0x24c,0x3f800000);
 actor->bytes[0x2b6]=actor->bytes[0x2b7]=actor->bytes[0x2bc]=255;
 put(actor->bytes+0x16d0,0x04200002);put(actor->bytes+0x16d4,0x08000400);
 const struct {unsigned group,phase,count;uint32_t mtb,seq;unsigned row;} groups[]={
   {0x15,1,5,0x31ef00,0x320500,0x98c},{0x1f,1,5,0x31ef00,0x320580,0x98c},
   {0x16,3,2,0x320600,0x321040,0x998},{0x17,5,3,0x321080,0x322300,0x9a0},
   {0x18,7,2,0x322380,0x323600,0x9a8},
   {0x1d,1,6,0x304180,0x306580,0x8d8},{0x1e,1,2,0x302540,0x304000,0x8cc},
   {0x22,1,2,0x302540,w(em+0x8d4),0x8cc},{0x26,1,6,0x304180,w(em+0x8e0),0x8d8},
   {0x20,1,4,w(em+0x8e4),w(em+0x8e8),0x8e4},{0x24,1,4,w(em+0x8e4),w(em+0x8ec),0x8e4}};
 unsigned rejects=0;
 for(unsigned g=0;g<sizeof(groups)/sizeof(groups[0]);++g){
   const unsigned member = groups[g].group;
   const int melee = groups[g].row < 0x98c;
   if (!melee && approach)
     continue;
   const int sweep = groups[g].row == 0x8d8;
   const int alternate = g == 1 || member == 0x22 || member == 0x24 || member == 0x26;
   C(w(em + groups[g].row) == groups[g].mtb &&
     w(em + groups[g].row + (alternate ? 8 : 4)) == groups[g].seq);
   const uint8_t record[12] = {0,
                               0,
                               0,
                               0,
                               (uint8_t)(!melee || sweep),
                               0,
                               0,
                               0x58,
                               (uint8_t)member,
                               0xff,
                               (uint8_t)(!melee  ? 5
                                         : sweep ? 3
                                                 : 7),
                               0};
   const uint8_t *seq = em + groups[g].seq;
   const unsigned effect_count = (unsigned)seq[0x16] | ((unsigned)seq[0x17] << 8);
   const unsigned effect_offset = (unsigned)seq[0x14] | ((unsigned)seq[0x15] << 8);
   C(effect_count == 1 && !memcmp(seq + effect_offset, record, 12));
   const uint32_t action = (melee ? 0x1500 : 0x1900) | (groups[g].phase << 16);
   put(actor->bytes + 0x2f4, action);
   gh_actor_motion *motion = NULL;
   gh_motion_ik_globals ik = {0};
   if (melee) {
     motion = calloc(1, sizeof(*motion));
     C(motion && !gh_motion_ik_globals_from_elf(&ik, c->elf, c->elf_size));
     gh_actor_motion_bindings mb = {
         .model = model, .resource = em, .resource_bytes = en, .work = &work, .ik_globals = &ik};
     *motion = (gh_actor_motion){.b = mb, .bound = 1, .complete = 1};
     model->motion_owner = motion;
     actor->bytes[0x17c3] = (uint8_t)approach;
     actor->bytes[0x570] = actor->bytes[0x571] = 0xff;
     gh_actor_motion_call bind = {0};
     gh_actor_motion_status bound = gh_actor_motion_call_open_parameters_002a8578(
         &bind, motion, &mb, groups[g].mtb, groups[g].seq, 0, 10, 2 * approach, 1);
     if (!bound)
       bound = gh_actor_motion_call_step_002a8578(&bind);
     if (bound)
       fprintf(stderr, "MD2 bind %x/%x status%u pc%08X detail%08X\n", work.room, member, bound,
               bind.frontier, motion->detail);
     C(!bound && bind.complete);
     C(gh_effect_registered_md2_attack_record(model, actor, groups[g].row) == seq + effect_offset);
   }
  uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);gh_game_effects *effects=calloc(1,sizeof(*effects));
  C(esp&&emit&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,&room));
  const gh_effect_release_bindings storage={.effects=effects,.esp=esp,.emitters=emit,
    .esp_bytes=0x100180,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=effects};
  gh_game_mt_seed_0030f2b0(&init->random,0x1900+g);gh_game_mt oracle=init->random;
  const gh_effect_create_request request={.bank=0x58,.index=groups[g].group,.actor=actor,.mode=0,.selector=-1};
  /* Exact producer identity and phase rejects occur before any draw/reserve. */
  const struct {unsigned off,size;uint32_t value;} wrong[]={
    {0x214,4,0x4479c9},{0x2fe,2,0x204},{0x564,4,0x200},{0x640,2,1},
    {0x1650,1,4},{0x16c4,4,8},{0x2f4,1,1},{0x2f5,1,0x15},
    {0x2f6,1,0},{0x2f7,1,1},{0x54a,2,0}};
  for(unsigned k=0;k<sizeof(wrong)/sizeof(wrong[0]);++k){
   if(melee&&(k==3||k==4||k==5||k==7||k==10))continue;
   uint8_t old[4];memcpy(old,actor->bytes+wrong[k].off,wrong[k].size);
   memcpy(actor->bytes+wrong[k].off,&wrong[k].value,wrong[k].size);gh_effect_create_call bad={0};
   C(gh_effect_create_actor_sequence_model_0014fb48(&bad,&request,0x3f800000,model)==GH_EFFECT_UNSUPPORTED&&!bad.active);
   memcpy(actor->bytes+wrong[k].off,old,wrong[k].size);++rejects;
  }
  gh_actor_model other=*model;gh_effect_create_call bad={0};
  C(gh_effect_create_actor_sequence_model_0014fb48(&bad,&request,0x3f800000,&other)==GH_EFFECT_UNSUPPORTED);
  const gh_enemy_entry *old_owner=model->enemy_entry;model->enemy_entry=NULL;
  C(gh_effect_create_actor_sequence_model_0014fb48(&bad,&request,0x3f800000,model)==GH_EFFECT_UNSUPPORTED);model->enemy_entry=old_owner;
  const gh_model_view script=model->script;model->script.bytes++;
  C(gh_effect_create_actor_sequence_model_0014fb48(&bad,&request,0x3f800000,model)==GH_EFFECT_UNSUPPORTED);model->script=script;
  work.room=0x103;C(gh_effect_create_actor_sequence_model_0014fb48(&bad,&request,0x3f800000,model)==(melee?GH_EFFECT_OK:GH_EFFECT_UNSUPPORTED));work.room=approach?0x105:0x100;
  if (melee) {
    ++entry.resource.source.generation;
    bad = (gh_effect_create_call){0};
    C(gh_effect_create_actor_sequence_model_0014fb48(&bad, &request, 0x3f800000, model) ==
      GH_EFFECT_UNSUPPORTED);
    --entry.resource.source.generation;
    motion->original_call.release_previous = 0;
    C(gh_effect_create_actor_sequence_model_0014fb48(&bad, &request, 0x3f800000, model) ==
      GH_EFFECT_UNSUPPORTED);
    motion->original_call.release_previous = 1;
    if (approach || (member != 0x1e && member != 0x24))
      C(gh_effect_create_actor_sequence_in_room_0014fb48(&bad, &request, 0x3f800000, &work) ==
        GH_EFFECT_UNSUPPORTED);
  }
  C(!memcmp(&oracle,&init->random,sizeof(oracle))&&!w(emit+0x26000));rejects+=4;
  gh_effect_create_call create={0};
  C(!gh_effect_create_actor_sequence_model_0014fb48(&create,&request,0x3f800000,model)&&
    create.configuration_model==model&&create.configuration_nested_scale==0x3f800000);
  gh_effect_create_bindings producer={.storage=storage,.work=&work,.random=&init->random,.model=model};
  /* Pause a real part provider after reserve/seed; restore the original MD2
   * allocation and resume the same call, without another prefix draw. */
  const unsigned parts=model->parts_allocated;model->parts_allocated=0;
  const gh_effect_status paused=gh_game_effect_create_00306528(&create,&producer);
  C(paused&&create.stage==3&&create.frontier==0x303a30&&create.row==(g==4?1u:0u));
  const unsigned reserved=create.row+1;uint32_t draw;
  for(unsigned i=0;i<reserved;++i)if(!create.est.bytes[16+i*0x2f0+0x28e])
   C(!gh_game_mt_next_0030f348(&oracle,&draw));
  C(!memcmp(&oracle,&init->random,sizeof(oracle)));
  const uint32_t occupancy=UINT32_MAX<<(32-reserved);
  for(unsigned retry=0;retry<2;++retry)C(gh_game_effect_create_00306528(&create,&producer)==paused&&
    !memcmp(&oracle,&init->random,sizeof(oracle))&&w(emit+0x26000)==occupancy);
  model->parts_allocated=parts;
  C(!gh_game_effect_create_00306528(&create,&producer)&&create.complete&&create.count==groups[g].count);
  if (melee) {
    C(!gh_effect_create_bind_trail_pools(effects, &pools));
    /* Once spawned, emitters and ESPs survive the next C1. */
    model->motion_owner = NULL;
  }
  for(unsigned i=reserved;i<groups[g].count;++i)if(!create.est.bytes[16+i*0x2f0+0x28e])
   C(!gh_game_mt_next_0030f348(&oracle,&draw));
  C(!memcmp(&oracle,&init->random,sizeof(oracle)));
  C(!gh_game_effect_create_00306528(&create,&producer)&&!memcmp(&oracle,&init->random,sizeof(oracle)));
  gh_effect_view est;C(!gh_effect_est_at_00306030(effects,0x58,groups[g].group,&est));
  unsigned n=0;
  for(unsigned slot=0;slot<256;++slot){gh_effect_emitter_view v;if(gh_effect_create_emitter_at(effects,slot,&v))continue;
   C(v.initialized&&v.actor==actor&&v.selector==actor&&v.record.bytes==est.bytes+16+n*0x2f0&&
     w(v.payload+0x18c)==(groups[g].group<<16|0x58)&&w(v.payload+0x1e0)==0x3f800000);
   if(v.record.bytes[0xbe]==0xff)C(!v.model&&!v.part&&gh_effect_r103_slide_camera_emitter_is_bound(&v));
   else C(v.model==model&&v.part==model->parts+v.record.bytes[0xbe]&&gh_effect_em00_attack_emitter_is_bound(&v));
   ++n;
  }C(n==groups[g].count);
  gh_effects_frame_globals globals={0};gh_camera_envelope envelope={0};gh_game_scene_tables actors={0};
  uint32_t pc=0,clock=0;gh_game_scene_aux profile={0};
  C(!gh_effects_frame_globals_from_elf(&globals,c->elf,c->elf_size)&&
    !gh_game_camera_envelope_from_elf(&envelope,c->elf,c->elf_size,&pc)&&!gh_scene_actors_0012e670(&actors,&room));
  gh_display_state display={0};gh_game_pl_camera camera={0};
  C(!gh_display_state_from_elf(&display,c->elf,c->elf_size)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff)&&
    !gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
  const float target[3]={0,0,0},eye[3]={2,2,5};memcpy(camera.fields+0x200,target,12);memcpy(camera.fields+0x210,eye,12);
  const gh_camera_projection_display settings={&display.screen_width,&display.screen_height_bits,
    &display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
  C(!gh_game_camera_project_00138740(&camera,&settings,&pc));init->active_camera=camera.identity;
  const gh_effects_frame_bindings update={.storage=storage,.work=&work,.init=init,.current_player=player,
    .globals=&globals,.profile=&profile,.clock=death_sprite_clock,.clock_context=&clock,
    .atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.actors=&actors,.camera=&camera,.display=&display};
  gh_stage_textures *textures=NULL;C(!gh_stage_textures_create(&textures));death_sprite_packets packets={.reject=1,.allow_sweep=melee};
  const gh_effects_trans_bindings render={.storage=storage,.work=&work,.globals=&globals,.display=&display,
    .policy=GH_STATIC_BINARY32_REFERENCE,.cvt_policy=GH_FRAME_CHOP_REFERENCE,.emit=death_sprite_emit,
    .context=&packets,.camera=&camera,.init=init,.textures=textures};
  gh_game_effects_frame frame={0};unsigned age=0,children=0,types=0,pending=0,hidden=0,shake=0;
  for(;age<256;++age){
   /* Travel EST16 is intentionally persistent. The next C1 motion uses
    * this original SEQ record's flags5 => mode0 emitter-stop, leaving its
    * detached children to the normal Update/Trans expiry, never clearing bits. */
   if(g==2&&age==44){unsigned stopped=0;const gh_game_mt retained=init->random;
    C(!(record[10]&2)&&!gh_game_effect_release_00306200(&storage,actor,0,0,&pc,&stopped)&&
      !memcmp(&retained,&init->random,sizeof(retained)));
    for(unsigned i=0;i<groups[g].count;++i)C(w(emit+i*0x260+0x114)&0x40000000u);
   }
   const gh_effect_status status=gh_game_effects_frame_update_0030f228(&frame,&update);
   if(status)fprintf(stderr,"slide%02X age%u status%u pc%08X em%u esp%u stage%u\n",groups[g].group,age,status,frame.frontier,frame.emitter_index,frame.esp_index,frame.stage);
   C(!status&&w(actor->bytes+0x2f4)==action&&
     (w(actor->bytes+0x548)>>16)==148&&w(actor->bytes+0x16d0)==0x04200002&&w(actor->bytes+0x16d4)==0x08000400);
   for(unsigned slot=0;slot<1024;++slot){gh_effect_esp_view v;if(gh_effect_create_esp_at(effects,slot,&v))continue;
    C(v.actor==actor&&v.selector==actor&&(v.type==0||v.type==0x18||v.type==0x1a||(melee&&(v.type==9||v.type==0x12)))&&gh_effect_em00_attack_esp_is_bound(effects,&v));
    types|=1u<<v.type;++children;gh_effect_esp_view forged=v;++forged.serial;
    C(!gh_effect_em00_attack_esp_is_bound(effects,&forged));forged=v;forged.record.bytes+=0x2f0;
    C(!gh_effect_em00_attack_esp_is_bound(effects,&forged));
    if(v.type==0x18){C(v.initialized&&w(v.payload+0x2b0)==5);shake++;}
   }
   gh_game_effects_trans trans={0};const gh_effect_status rendered=gh_game_effects_trans_002fb310(&trans,&render);
   if(rendered){C(packets.retries==1&&trans.pending);const gh_game_mt retained=init->random;
    C(!gh_game_effects_trans_002fb310(&trans,&render)&&!memcmp(&retained,&init->random,sizeof(retained)));}
   C(trans.complete);unsigned active=0;for(unsigned i=0;i<8;++i)active|=w(emit+0x26000+4*i);
   for(unsigned i=0;i<32;++i){active|=w(esp+0x100000+4*i);pending|=w(esp+0x100080+4*i);hidden|=w(esp+0x100100+4*i);}
   if(!active)break;
  }
  C(age<256&&children&&pending&&hidden&&packets.packets&&packets.retries==1&&
    (types&(1u<<0x1a))==(g>=2&&!melee?1u<<0x1a:0));
  if(g!=2&&!melee)C(shake>0);else C(!shake);
  if(g==5&&!approach){
   /* Interrupted own-MD2 attack C1 releases the original 58:1E children,
    * including after their source emitters have received a mode0 stop. */
   const gh_effect_create_request strike_request={.bank=0x58,.index=0x1e,
     .actor=actor,.mode=0,.selector=-1};
   gh_effect_create_call strike={0};
   /* Keep coverage of the original room-bound R100 wrapper. */
   const gh_effect_status strike_begin=gh_effect_create_actor_sequence_in_room_0014fb48(
     &strike,&strike_request,0x3f800000,&work);
   if(strike_begin)fprintf(stderr,"MD2_1E_BEGIN status%u pc%08X stage%u row%u count%u state%08X\n",
     strike_begin,strike.frontier,strike.stage,strike.row,strike.count,w(actor->bytes+0x2f4));
   C(!strike_begin);
   gh_effect_create_bindings strike_producer=producer;
   strike_producer.atan_coeff=envelope.atan_coeff;
   const gh_effect_status strike_spawn=gh_game_effect_create_00306528(&strike,&strike_producer);
   if(strike_spawn||!strike.complete||strike.count!=2)
    fprintf(stderr,"MD2_1E_SPAWN status%u pc%08X stage%u row%u count%u complete%u slot%u\n",
      strike_spawn,strike.frontier,strike.stage,strike.row,strike.count,strike.complete,strike.slot);
   C(!strike_spawn&&strike.complete&&strike.count==2);
   gh_effect_view strike_est;C(!gh_effect_est_at_00306030(effects,0x58,0x1e,&strike_est));
   C(strike_est.bytes&&w(strike_est.bytes+4)==2);
   gh_game_effects_frame strike_frame={0};unsigned strike_age=0,strike_types=0,strike_count=0;
   unsigned strike_slots[1024];
   for(;strike_age<32;++strike_age){
    C(!gh_game_effects_frame_update_0030f228(&strike_frame,&update));
    strike_count=0;strike_types=0;
    for(unsigned slot=0;slot<1024;++slot){gh_effect_esp_view v;
     if(gh_effect_create_esp_at(effects,slot,&v))continue;
     C(v.actor==actor&&v.selector==actor&&w(v.payload+0x23a)==0x001e0058u&&
       (v.type==9||v.type==0x12)&&gh_effect_em00_attack_esp_is_bound(effects,&v));
     C(v.record.bytes==strike_est.bytes+16||v.record.bytes==strike_est.bytes+16+0x2f0);
     uint32_t wrong_serial_pc=0;
     C(gh_effect_create_esp_pause_002fbe50(effects,slot,v.serial+1,&wrong_serial_pc)==GH_EFFECT_ARGUMENT);
     gh_effect_esp_view forged=v;forged.record.bytes+=0x2f0;
     C(!gh_effect_em00_attack_esp_is_bound(effects,&forged));
     strike_slots[strike_count++]=slot;strike_types|=1u<<v.type;
    }
    if(strike_count>=2&&strike_types==((1u<<9)|(1u<<0x12)))break;
    gh_game_effects_trans trans={0};C(!gh_game_effects_trans_002fb310(&trans,&render)&&trans.complete);
   }
   C(strike_age<32&&strike_count>=2);
   const gh_game_mt release_mt=init->random;uint8_t retained_masks[0x180];
   memcpy(retained_masks,esp+0x100000,sizeof(retained_masks));unsigned stopped=0;
   C(!gh_game_effect_release_00306200(&storage,actor,0,0,&pc,&stopped)&&
     !memcmp(&release_mt,&init->random,sizeof(release_mt))&&
     !memcmp(retained_masks,esp+0x100000,sizeof(retained_masks)));
   for(unsigned slot=0;slot<256;++slot){gh_effect_emitter_view v;
    if(!gh_effect_create_emitter_at(effects,slot,&v))
     C(w(v.payload+0x18c)==0x001e0058u&&(w(v.payload+0x114)&0x40000000u));
   }
   /* A real unsupported child token pauses the second ESP after the first
    * was retired. Repeating preserves that partial progress and all MT. */
   gh_effect_esp_view second;C(!gh_effect_create_esp_at(effects,strike_slots[1],&second));
   C(!w(second.payload+4));put(second.payload+4,1);
   C(gh_game_effect_release_00306200(&storage,actor,0,2,&pc,&stopped)==GH_EFFECT_UNSUPPORTED&&
     pc==0x2b5cf0&&!memcmp(&release_mt,&init->random,sizeof(release_mt)));
   const unsigned first_offset=(strike_slots[0]>>5)*4;
   C(w(esp+0x100080+first_offset)&(UINT32_C(0x80000000)>>(strike_slots[0]&31)));
   memcpy(retained_masks,esp+0x100000,sizeof(retained_masks));
   C(gh_game_effect_release_00306200(&storage,actor,0,2,&pc,&stopped)==GH_EFFECT_UNSUPPORTED&&
     pc==0x2b5cf0&&!memcmp(retained_masks,esp+0x100000,sizeof(retained_masks))&&
     !memcmp(&release_mt,&init->random,sizeof(release_mt)));
   put(second.payload+4,0);
   C(!gh_game_effect_release_00306200(&storage,actor,0,2,&pc,&stopped)&&
     !memcmp(&release_mt,&init->random,sizeof(release_mt)));
   for(unsigned i=0;i<strike_count;++i){const unsigned slot=strike_slots[i];
    C(w(esp+0x100080+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31)));
   }
   memcpy(retained_masks,esp+0x100000,sizeof(retained_masks));
   C(!gh_game_effect_release_00306200(&storage,actor,0,2,&pc,&stopped)&&
     !memcmp(retained_masks,esp+0x100000,sizeof(retained_masks))&&
     !memcmp(&release_mt,&init->random,sizeof(release_mt)));
   unsigned release_age=0,release_hidden=0;
   for(;release_age<256;++release_age){
    C(!gh_game_effects_frame_update_0030f228(&strike_frame,&update));
    gh_game_effects_trans trans={0};C(!gh_game_effects_trans_002fb310(&trans,&render)&&trans.complete);
    unsigned active=0;
    for(unsigned i=0;i<8;++i)active|=w(emit+0x26000+4*i);
    for(unsigned i=0;i<32;++i){active|=w(esp+0x100000+4*i);release_hidden|=w(esp+0x100100+4*i);}
    if(!active)break;
   }
   C(release_age<256&&release_hidden&&w(actor->bytes+0x2f4)==action&&
     (w(actor->bytes+0x548)>>16)==148);
   puts("PASS registered MD2 CORE58:1E real ESP9/12: mode0 keeps children, mode2 partial/retry preserves MT, original Update/Trans retirement");
   gh_game_effects *saved_effects=entry.b.effects;entry.b.effects=effects;
   const uint32_t saved_power=w(actor->bytes+0x17b4);
   put(actor->bytes+0x2f4,0x0701);put(actor->bytes+0x17b4,24);
   gh_effect_create_bindings fall_producer=strike_producer;
   gh_effect_view fall_est;C(!gh_effect_est_at_00306030(effects,0x58,0x2f,&fall_est)&&
     fall_est.bytes&&fall_est.size==16+6*0x2f0&&w(fall_est.bytes+4)==6);
   gh_effect_create_call fall={0};
   C(!gh_effect_create_enemy_knockdown_002a8608(&fall,actor,0x2f));
   const gh_effect_status fall_spawn=gh_game_effect_create_00306528(&fall,&fall_producer);
   if(fall_spawn)fprintf(stderr,"MD2_2F_SPAWN status%u pc%08X stage%u row%u count%u\n",
     fall_spawn,fall.frontier,fall.stage,fall.row,fall.count);
   C(!fall_spawn&&fall.complete&&fall.count==6);
   static const uint8_t fall_parts[]={25,20,21,25,25,25},fall_types[]={9,9,0,0,0x1a,0};
   unsigned fall_emitters=0;
   for(unsigned slot=0;slot<256;++slot){gh_effect_emitter_view v;
    if(gh_effect_create_emitter_at(effects,slot,&v))continue;
    C(fall_emitters<6&&v.actor==actor&&v.selector==actor&&v.model==model&&
      v.part==model->parts+fall_parts[fall_emitters]&&
      v.record.bytes==fall_est.bytes+16+fall_emitters*0x2f0&&
      v.record.bytes[0x133]==fall_types[fall_emitters]&&gh_effect_knockdown_emitter_is_bound(&v));
    gh_effect_emitter_view forged=v;forged.part=model->parts+(fall_parts[fall_emitters]+1)%model->part_count;
    C(!gh_effect_knockdown_emitter_is_bound(&forged));
    gh_actor_model *identity=model->native_identity;model->native_identity=NULL;
    C(!gh_effect_knockdown_emitter_is_bound(&v));model->native_identity=identity;
    const gh_model_view script=model->script;model->script.bytes++;
    C(!gh_effect_knockdown_emitter_is_bound(&v));model->script=script;
    forged=v;forged.record.bytes++;C(!gh_effect_knockdown_emitter_is_bound(&forged));
    ++fall_emitters;
   }
   C(fall_emitters==6);
   gh_game_effects_frame fall_frame={0};unsigned fall_age=0,fall_children=0,fall_hidden=0,fall_pending=0;
   int fall_released=0;
   for(;fall_age<256;++fall_age){
    const gh_effect_status status=gh_game_effects_frame_update_0030f228(&fall_frame,&update);
    if(status)fprintf(stderr,"MD2_2F_UPDATE age%u status%u pc%08X stage%u\n",
      fall_age,status,fall_frame.frontier,fall_frame.stage);
    C(!status);
    unsigned live_children=0;
    for(unsigned slot=0;slot<1024;++slot){gh_effect_esp_view v;
     if(gh_effect_create_esp_at(effects,slot,&v))continue;
     C(v.actor==actor&&v.selector==actor&&gh_effect_knockdown_esp_is_bound(effects,&v));
     gh_effect_esp_view forged=v;++forged.serial;C(!gh_effect_knockdown_esp_is_bound(effects,&forged));
     forged=v;forged.record.bytes+=0x2f0;C(!gh_effect_knockdown_esp_is_bound(effects,&forged));
     ++live_children;++fall_children;
    }
    if(live_children&&!fall_released){const gh_game_mt retained=init->random;
     C(!gh_game_effect_release_00306200(&storage,actor,0,2,&pc,&stopped)&&
       !memcmp(&retained,&init->random,sizeof(retained)));
     C(!gh_game_effect_release_00306200(&storage,actor,0,2,&pc,&stopped)&&
       !memcmp(&retained,&init->random,sizeof(retained)));fall_released=1;
    }
    gh_game_effects_trans trans={0};C(!gh_game_effects_trans_002fb310(&trans,&render)&&trans.complete);
    unsigned active=0;for(unsigned i=0;i<8;++i)active|=w(emit+0x26000+4*i);
    for(unsigned i=0;i<32;++i){active|=w(esp+0x100000+4*i);
     fall_pending|=w(esp+0x100080+4*i);fall_hidden|=w(esp+0x100100+4*i);}
    C(w(actor->bytes+0x2f4)==0x0701&&(w(actor->bytes+0x548)>>16)==148&&w(actor->bytes+0x17b4)==24);
    if(!active)break;
   }
   C(fall_age<256&&fall_children&&fall_released&&fall_pending&&fall_hidden);
   entry.b.effects=saved_effects;put(actor->bytes+0x2f4,action);put(actor->bytes+0x17b4,saved_power);
   puts("PASS registered own-MD2 CORE58:2F six original part/type rows, owner/resource negatives, live ESP release without MT and original Update/Trans recycling");
  }
  if(melee){
   model->motion_owner=motion;
   uint32_t source_pc=0;put(actor->bytes+0x430,sweep?0x3f800000:0);
   put(actor->bytes+0x444,0x3f800000);put(actor->bytes+0x3a8,0x3f800000);
   C(!gh_actor_motion_sequence_002c7fd0(motion,1,GH_STATIC_BINARY32_REFERENCE,&source_pc));
   C(actor->bytes[0x3ae]==1&&actor->bytes[0x3b0]==0x58&&actor->bytes[0x3b1]==record[8]&&
     !w(actor->bytes+0x3b4)&&actor->bytes[0x3b8]==0xff&&actor->bytes[0x3b9]==record[10]);
   gh_enemy202_move queued={.pending_ai_pc=0x21a538,.runtime={.entry=&entry,.motion=motion},.impact_bindings=producer};
   const gh_game_mt prior=init->random;
   /* Original packet remains retained; a foreign source/model or altered
    * flags must stop before allocation, not fall through a room exception. */
   const size_t authored_seq=motion->sequence_offset;motion->sequence_offset++;
   C(gh_enemy_sequence_effects_0014fb48(&queued)&&queued.frontier==0x14fb48&&
      !memcmp(&prior,&init->random,sizeof(prior)));
   motion->sequence_offset=authored_seq;actor->bytes[0x3b9]=record[10]^4;
   C(gh_enemy_sequence_effects_0014fb48(&queued)&&queued.frontier==0x14fb48&&
      !memcmp(&prior,&init->random,sizeof(prior)));
   actor->bytes[0x3b9]=record[10];actor->bytes[0x3b1]=sweep?0x1e:0x1d;
   C(gh_enemy_sequence_effects_0014fb48(&queued)&&queued.frontier==0x14fb48&&
      !memcmp(&prior,&init->random,sizeof(prior)));
   actor->bytes[0x3b1]=record[8];
   C(!gh_enemy_sequence_effects_0014fb48(&queued)&&queued.death_effect_cursor==1&&
      queued.death_effect_create.complete&&queued.death_effect_create.count==groups[g].count);
   const gh_game_mt accepted=init->random;
   C(!gh_enemy_sequence_effects_0014fb48(&queued)&&!memcmp(&accepted,&init->random,sizeof(accepted)));
   for(unsigned i=0;i<groups[g].count;i++){gh_effect_emitter_view view;
    C(!gh_effect_create_emitter_at(effects,i,&view)&&view.actor==actor&&
      gh_effect_em00_attack_emitter_is_bound(&view));}
   model->motion_owner=NULL;model->blend_globals=NULL;free(motion);
   printf("PASS registered EM0A row%X publishes 58:%02X, source/packet rejects and queue retries\n",groups[g].row,record[8]);
  }
  printf("PASS registered MD2 58:%02X: %u rows, types%08X, %u children, %u rendered packets, camera%u, natural expiry age%u\n",
    groups[g].group,groups[g].count,types,children,packets.packets,shake,age);
  gh_stage_textures_destroy(textures);gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emit);
 }
 C(!gh_enemy_entry_abort_prefix(&entry));gh_game_objects_destroy(objects);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&pools));free(init);free(em);free(rd);
 if (approach)
   puts("PASS R105 stamp3 both columns of 8CC, 8D8 and 8E4, registered MD2 creation and recycling");
 else
   printf(
       "PASS R100 actor0 five original EM02/MD2 slide ESTs and all six registered trails: %u identity/phase/owner/MD negatives, real factory prefix at28EBF0, original payload/Update/Trans/camera, reserve/seed retry and natural recycling\n",
       rejects);
}

static void test_r100_stamp10_recoil(gh_disc *disc,gh_heap *heap,const void *core,size_t core_size)
{
 size_t room_bytes,resource_bytes;
 uint8_t *room_data=load(disc,"st1/r100.dat",&room_bytes),*resource=load(disc,"em/em00.dat",&resource_bytes);
 gh_bundle room;gh_room_pools pools={0};gh_boot_work work={.room=0x100};
 gh_game_title_player enemy={0};int original;uint32_t fog=0;
 C(!gh_bundle_open(room_data,room_bytes,&room)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 C(!gh_enemy202_allocate_003130e0(&enemy,heap,&work,&original)&&original);
 uint8_t *actor=enemy.view.bytes;
 memcpy(actor+0x2fe,&(uint16_t){0x202},2);put(actor+0x564,0x200);
 gh_object_view view={.bytes=resource,.kind=0x202,.size=resource_bytes,
     .file_extent=resource_bytes,.file_extent_known=1};
 gh_enemy_model loaded={0};
 C(!gh_enemy_model_initialize_00208268(&loaded,&enemy.view,&view,&work,&pools,
     heap,&fog,GH_STATIC_BINARY32_REFERENCE,&original)&&original);
 uint8_t *esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);
 gh_game_effects *effects=calloc(1,sizeof(*effects));
 C(esp&&emitters&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,
     emitters,0x26060,core,core_size,&room));
 gh_game_mt random;gh_game_mt_seed_0030f2b0(&random,10);
 gh_effect_create_bindings bindings={.storage={.effects=effects,.esp=esp,.emitters=emitters,
     .esp_bytes=0x100180,.emitter_bytes=0x26060},.work=&work,.random=&random,.model=&loaded.model};
 const uint32_t identity[]={0x202,0x200,10,5,6,80,0};
 for(unsigned trial=0;trial<8;++trial){
  uint32_t fields[7];memcpy(fields,identity,sizeof(fields));if(trial)++fields[trial-1];
  memcpy(actor+0x2fe,&(uint16_t){(uint16_t)fields[0]},2);put(actor+0x564,fields[1]);
  memcpy(actor+0x640,&(uint16_t){(uint16_t)fields[2]},2);actor[0x1650]=(uint8_t)fields[3];
  put(actor+0x16c4,fields[4]);put(actor+0x17b4,fields[5]);
  memcpy(actor+0x54a,&(uint16_t){(uint16_t)fields[6]},2);put(actor+0x2f4,0x0301);
  const gh_game_mt initial=random;gh_effect_create_call call={0};
  const gh_effect_status status=gh_effect_create_enemy_knockdown_002a8608(&call,&enemy.view,4);
  C(status==(trial?GH_EFFECT_UNSUPPORTED:GH_EFFECT_OK)&&!memcmp(&initial,&random,sizeof(random)));
  if(trial)C(!call.active&&!w(emitters+0x26000));
 }
 memcpy(actor+0x2fe,&(uint16_t){0x202},2);put(actor+0x564,0x200);
 memcpy(actor+0x640,&(uint16_t){10},2);actor[0x1650]=5;put(actor+0x16c4,6);
 put(actor+0x17b4,80);memcpy(actor+0x54a,&(uint16_t){0},2);put(actor+0x2f4,0x0301);
 for(unsigned index=4;index<=8;index+=4){
  gh_effect_view est;C(!gh_effect_est_at_00306030(effects,0x58,index,&est));
  const unsigned count=index==4?1:2;C(est.size>=16+count*0x2f0&&w(est.bytes+4)==count);
  gh_effect_create_call call={0};
  C(!gh_effect_create_enemy_knockdown_002a8608(&call,&enemy.view,index)&&
    !gh_game_effect_create_00306528(&call,&bindings)&&call.complete&&call.row==count);
  for(unsigned i=0;i<count;++i){
   const unsigned slot=index==4?i:i+1;gh_effect_emitter_view emitter;
   C(!gh_effect_create_emitter_at(effects,slot,&emitter)&&emitter.record.bytes==est.bytes+16+i*0x2f0&&
     emitter.actor->bytes==actor&&emitter.model==&loaded.model&&gh_effect_knockdown_emitter_is_bound(&emitter));
  }
 }
 gh_effect_create_forget_on_owner_destroy(effects);
 C(!gh_enemy_model_release_prefix(&loaded)&&!gh_game_title_player_release(&enemy)&&!gh_game_room_pools_release(&pools));
 free(effects);free(esp);free(emitters);free(resource);free(room_data);
 puts("PASS stamp10 recoil CORE58:04/08 actual EST rows, model consumers and seven identity rejections");
}

#include "om363_ground_est_fixture.inc"
#include "registered_pressure_effect_fixture.inc"
/* Original R100 REL144C/1494/1568: NULL actor/config, mode and
 * selector -1. Mount the actual room EFF and keep every authored EST row. */
static void test_r100_roof_room_effects(const void *core, size_t core_size, const gh_bundle *room,
                                        const void *elf, size_t elf_size)
{
  uint8_t *esp = calloc(1, 0x100180), *emit = calloc(1, 0x26060), *emitted = malloc(0x26060);
  gh_game_effects *effects = calloc(1, sizeof(*effects));
  C(esp && emit && emitted && effects &&
    !gh_game_effects_initialize_00305a68(effects, esp, 0x100180, emit, 0x26060, core, core_size, room));
  gh_boot_work work = {.room = 0x100};
  gh_game_mt random, expected;
  gh_game_mt_seed_0030f2b0(&random, 0x100);
  expected = random;
  gh_camera_envelope camera = {0};
  uint32_t pc = 0;
  C(!gh_game_camera_envelope_from_elf(&camera, elf, elf_size, &pc));
  const gh_effect_create_bindings bindings = {.storage = {.effects = effects,
                                                          .esp = esp,
                                                          .esp_bytes = 0x100180,
                                                          .emitters = emit,
                                                          .emitter_bytes = 0x26060},
                                              .work = &work,
                                              .random = &random,
                                              .atan_coeff = camera.atan_coeff};
  static const unsigned offsets[] = {0x158690, 0x159840, 0x15a700}, counts[] = {6, 5, 1};
  unsigned total = 0;
  uint32_t serial = 0;
  for (unsigned index = 6; index <= 8; index++) {
    const unsigned which = index - 6, count = counts[which];
    gh_effect_view est;
    C(!gh_effect_est_at_00306030(effects, 1, index, &est) && est.bytes == room->bytes + offsets[which] &&
      est.size == 16 + count * 0x2f0 && w(est.bytes) == 0x545345 && w(est.bytes + 4) == count);
    uint32_t seeds[6];
    for (unsigned row = 0; row < count; row++) {
      const uint8_t *record = est.bytes + 16 + row * 0x2f0;
      C(record[0xbe] == 0xff && !record[0x128] && !record[0x136]);
      if (record[0x28e])
        seeds[row] = record[0x28e];
      else
        C(!gh_game_mt_next_0030f348(&expected, seeds + row));
    }
    gh_effect_create_call call = {0};
    const gh_effect_create_request request = {.bank = 1, .index = index, .mode = -1, .selector = -1};
    C(!gh_effect_create_begin(&call, &request));
    const gh_effect_status status = gh_game_effect_create_00306528(&call, &bindings);
    if (status)
      fprintf(stderr, "R100 room1:%u status%u pc%X stage%u row%u slot%u\n", index, status, call.frontier,
              call.stage, call.row, call.slot);
    C(!status && call.complete && call.original_return == 1 && call.count == count && call.row == count &&
      call.est.bytes == est.bytes && call.owner == effects && !memcmp(&random, &expected, sizeof(random)));
    for (unsigned row = 0; row < count; row++) {
      gh_effect_emitter_view view;
      C(!gh_effect_create_emitter_at(effects, total + row, &view) && view.initialized &&
        view.serial > serial && view.creator == effects && view.creator_identity &&
        view.record.bytes == est.bytes + 16 + row * 0x2f0 && view.record.size == 0x2f0 && !view.actor &&
        !view.selector && !view.model && !view.part && view.first_esp_child == -1 &&
        view.payload == emit + (total + row) * 0x260 && w(view.payload + 0x18c) == ((index << 16) | 1u) &&
        w(view.payload + 0x110) == UINT32_MAX && w(view.payload + 0x220) == seeds[row]);
      serial = view.serial;
    }
    total += count;
    C(w(emit + 0x26000) == (UINT32_MAX << (32 - total)) && !w(emit + 0x26020) && !w(emit + 0x26040));
    memcpy(emitted, emit, 0x26060);
    /* Polling a completed producer must not allocate a second batch or
   * reseed an existing row, including the single bank1:8 tail emitter. */
    for (unsigned repeat = 0; repeat < 2; repeat++)
      C(!gh_game_effect_create_00306528(&call, &bindings) && call.complete && call.row == count &&
        !memcmp(emitted, emit, 0x26060) && !memcmp(&random, &expected, sizeof(random)));
  }
  C(total == 12 && !w(esp + 0x100000)); /* Producer coverage; no particle Move/render claim. */
  gh_effect_create_forget_on_owner_destroy(effects);
  free(effects);
  free(esp);
  free(emit);
  free(emitted);
  puts(
      "PASS actual R100 room1:6/7/8 twelve native emitters, original rows/seeds/NULL attachment and completed-cursor replay");
}
static void test_om324_break(const void *core,size_t core_size,const gh_bundle *room,
 const void *elf,size_t elf_size)
{
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 gh_game_effects *effects=calloc(1,sizeof(*effects));
 C(esp&&emit&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,room));
 gh_effect_view est;
 C(!gh_effect_est_at_00306030(effects,0,0x1c,&est)&&est.bytes==(const uint8_t *)core+0x10b820&&est.size==2272);
 C(w(est.bytes)==0x545345&&w(est.bytes+4)==3);
 gh_boot_work work={.room=0x100};
 gh_game_mt random;
 gh_game_mt_seed_0030f2b0(&random,0x324);
 gh_game_mt oracle=random;
 uint32_t seeds[3];
 for(unsigned i=0;i<3;++i)C(!gh_game_mt_next_0030f348(&oracle,seeds+i));
 gh_effect_create_bindings b={.storage={.effects=effects,.esp=esp,.emitters=emit,
  .esp_bytes=0x100180,.emitter_bytes=0x26060},.work=&work,.random=&random};
 const uint32_t position[]={0x421a0000,0x40e80000,0xc2b60000};
 const uint32_t yaw=0x3f400000;
 gh_effect_create_call call={0};
 const uint32_t invalid[]={0x7fc00000,0,0};
 C(gh_effect_create_om324_break_begin_001bfd28(&call,invalid,yaw)==GH_EFFECT_UNSUPPORTED&&!call.active);
 C(!gh_effect_create_om324_break_begin_001bfd28(&call,position,yaw));
 C(gh_game_effect_create_00306528(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x147c88&&
   call.stage==3&&call.row==0&&call.slot==0&&w(emit+0x26000)==0x80000000&&w(emit+0x220)==seeds[0]);
 C(gh_effect_create_om324_break_begin_001bfd28(&call,position,yaw)==GH_EFFECT_ARGUMENT);
 gh_effect_emitter_view view;
 C(!gh_effect_create_emitter_at(effects,0,&view)&&!view.initialized);
 gh_camera_envelope camera={0};
 uint32_t frontier=0;
 C(!gh_game_camera_envelope_from_elf(&camera,elf,elf_size,&frontier));
 b.atan_coeff=camera.atan_coeff;
 C(!gh_game_effect_create_00306528(&call,&b)&&call.complete&&call.original_return==1&&
   call.row==3&&w(emit+0x26000)==0xe0000000&&!memcmp(&oracle,&random,sizeof(random)));
 for(unsigned i=0;i<3;++i){
  const uint8_t *row=est.bytes+16+i*0x2f0;
  C(!gh_effect_create_emitter_at(effects,i,&view)&&view.initialized&&view.record.bytes==row&&
    !view.actor&&!view.selector&&!view.model&&!view.part&&view.first_esp_child==-1);
  C(!row[0x128]&&!row[0x136]&&row[0xbe]==0xff&&!row[0x28e]&&w(row+4)==0x800000);
  const uint8_t *p=view.payload;
  C(w(p+0x110)==0xffffffff&&w(p+0x18c)==0x001c0000&&w(p+0x220)==seeds[i]);
  C(w(p+0x1b4)==yaw&&!memcmp(p+0x1c0,position,12)&&!memcmp(p+0x40,position,12));
  float euler[3];memcpy(euler,p+0x30,12);
  C(euler[0]==0&&fabsf(euler[1]-.75f)<0.00001f&&euler[2]==0&&!p[0x16]&&!w(p+0x90));
 }
 C(!gh_game_effect_create_00306528(&call,&b)&&!memcmp(&oracle,&random,sizeof(random))&&w(emit+0x26000)==0xe0000000);
 gh_effect_create_call collateral={0};
 C(!gh_effect_create_enemy_counter_impact_begin_00306838(&collateral,position));
 C(!gh_game_effect_create_00306528(&collateral,&b)&&collateral.complete&&
   collateral.row==4&&w(emit+0x26000)==0xfe000000);
 C(!gh_effect_est_at_00306030(effects,0,0xc,&est)&&w(est.bytes+4)==4);
 const uint8_t items[]={11,57,0,76};
 for(unsigned i=0;i<4;++i){
  C(!gh_effect_create_emitter_at(effects,i+3,&view)&&view.initialized&&
    view.record.bytes==est.bytes+16+i*0x2f0&&view.record.bytes[0x12e]==items[i]&&
    !view.actor&&!view.selector&&!view.model&&!view.part&&view.first_esp_child==-1&&
    w(view.payload+0x18c)==0x000c0000&&w(view.payload+0x110)==0xffffffff&&
    !memcmp(view.payload+0x40,position,12)&&!memcmp(view.payload+0x1c0,position,12));
 }
 const gh_game_mt after_collateral=random;
 C(!gh_game_effect_create_00306528(&collateral,&b)&&
   !memcmp(&after_collateral,&random,sizeof(random))&&w(emit+0x26000)==0xfe000000);
 gh_effects_frame_globals globals={0};
 C(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size));
 gh_esp_create_bindings create={.storage=b.storage,.random=&random,.work=&work,
  .policy=GH_STATIC_BINARY32_REFERENCE,.globals=&globals,.atan_coeff=camera.atan_coeff};
 gh_esp_update_bindings update={.storage=b.storage,.work=&work,.policy=GH_STATIC_BINARY32_REFERENCE,
  .globals=&globals,.atan_coeff=camera.atan_coeff};
 for(unsigned i=0;i<4;++i){
  C(!gh_effect_create_emitter_at(effects,i+3,&view));
  C(gh_effect_core0c_radial_record_bound(effects,view.record)==(i==2));
  uint8_t row_copy[0x2f0];memcpy(row_copy,view.record.bytes,sizeof(row_copy));
  C(!gh_effect_core0c_radial_record_bound(effects,(gh_effect_view){row_copy,sizeof(row_copy)}));
  gh_esp_create_call particle={0};
  C(!gh_esp_create_begin_00300e30(&particle,i+3,view.serial));
  const gh_effect_status status=gh_game_esp_create_00300e30(&particle,&create);
  if(status)fprintf(stderr,"CORE0:C row%u Init status%u stage%u frontier%08X\n",i,status,particle.stage,particle.frontier);
  C(!status&&particle.complete&&!particle.frontier);
  gh_effect_esp_view child;
  C(!gh_effect_create_esp_at(effects,particle.slot,&child)&&child.initialized&&child.type==0&&
    child.record.bytes==view.record.bytes&&child.parent_emitter==(int)i+3&&child.parent_serial==view.serial&&
    !memcmp(row_copy,view.record.bytes,sizeof(row_copy)));
  if(i==2){
   uint32_t prior[5];memcpy(prior,child.payload+0x260,sizeof(prior));
   C(prior[0]==prior[1]&&prior[1]==prior[2]&&prior[3]&&prior[4]);
   gh_esp_update_call move={0};
   const gh_effect_status status=gh_game_esp_update_002fbed0(&move,&update,particle.slot,particle.serial);
   if(status)fprintf(stderr,"CORE0:C radial Move status%u stage%u frontier%08X\n",status,move.stage,move.frontier);
   C(!status&&move.complete&&!move.retired&&!move.frontier);
   C(memcmp(prior,child.payload+0x260,sizeof(prior)));
  }
 }
 gh_effect_create_call amplified={0};
 C(!gh_effect_create_enemy_amplified_impact_begin_00306838(&amplified,position));
 C(!gh_game_effect_create_00306528(&amplified,&b)&&amplified.complete&&amplified.row==4);
 C(!gh_effect_est_at_00306030(effects,0x58,0x12,&est)&&w(est.bytes+4)==4);
 const uint8_t amplified_particles[]={7,0x18,0,0};
 for(unsigned i=0;i<4;i++){
  C(!gh_effect_create_emitter_at(effects,7+i,&view)&&view.initialized&&
    view.record.bytes==est.bytes+16+i*0x2f0&&view.record.bytes[0x133]==amplified_particles[i]&&
    !view.actor&&!view.selector&&!memcmp(view.payload+0x40,position,12));
 }
 puts("PASS actual CORE0:C counter and CORE58:12 amplified hit source rows");
 /* 271D94 follows the optional 58:12 impact with a positioned 0:40.
  * All six rows come from CORE, even when the current area is R105. */
 work.room=0x105;
 gh_effect_create_call follow={0};
 C(!gh_effect_create_enemy_boosted_impact_begin_00306838(&follow,position));
 C(!gh_game_effect_create_00306528(&follow,&b)&&follow.complete&&follow.row==6);
 C(!gh_effect_est_at_00306030(effects,0,0x40,&est)&&w(est.bytes+4)==6);
 const uint8_t texture[]={11,57,51,1,76,15};
 for(unsigned i=0;i<6;i++){
  C(!gh_effect_create_emitter_at(effects,11+i,&view)&&view.initialized&&
    view.record.bytes==est.bytes+16+i*0x2f0&&view.record.bytes[0x133]==(i==5?9:0)&&
    view.record.bytes[0x12e]==texture[i]&&!view.actor&&!memcmp(view.payload+0x40,position,12));
 }
 const gh_game_mt completed=random;
 C(!gh_game_effect_create_00306528(&follow,&b)&&follow.row==6&&
   !memcmp(&completed,&random,sizeof(random))&&w(emit+0x26000)==0xffff8000u);
 puts("PASS six positioned CORE0:40 rows after amplified hit in R105 and retry");
 gh_effect_create_forget_on_owner_destroy(effects);
 free(effects);free(esp);free(emit);
}

int main(int argc,char**argv){C(argc==3);test_r701_wave_request_contract();test_r102_charge_sequence_owner();context c={0};FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long size=ftell(f);C(size>0&&!fseek(f,0,SEEK_SET));c.elf_size=(size_t)size;c.elf=malloc(c.elf_size);C(c.elf&&fread(c.elf,1,c.elf_size,f)==c.elf_size);fclose(f);C(!gh_player_shared_vector_from_elf(&c.vector,c.elf,c.elf_size));gh_game_math_globals math={0};gh_boot_work work={.room=0x100};C(!gh_game_math_globals_from_elf(&math,c.elf,c.elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));gh_game_init_state*init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);C(!gh_hitarea_objects_construct_001fde00(init,NULL)&&!gh_game_object_pool_reset_001fdea8(init));uint8_t save_bytes[GH_CORE_SAVE_BYTES];c.save=(gh_core_save_view){save_bytes,sizeof(save_bytes)};C(!gh_core_save_system_init(c.save)&&!gh_core_save_game_init(c.save,&work));gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t room_size,pl_size,child_size;uint8_t*room=load(d,"st1/r100.dat",&room_size),*pl=load(d,"pl/pl00.dat",&pl_size),*hair=load(d,"pl/pl01.dat",&child_size);gh_bundle bundle;C(!gh_bundle_open(room,room_size,&bundle));gh_room_pools pools={0};C(!gh_heap_create(32*1024*1024,&c.heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,c.heap));gh_game_world_light*light=calloc(1,sizeof(*light));C(light);c.light=light;C(!gh_game_world_light_construct_002d6d80(light)&&!gh_game_world_light_initialize_with_heap_002d6f40(light,&bundle,c.heap));gh_stage_slots gs={0},rs={0};gh_game_objects*global,*objects;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));int added;C(!gh_game_objects_add_pinned_001fece0(global,0x100,pl,pl_size,&added)&&!gh_game_objects_set_file_extent(global,0x100,pl,pl_size)&&!gh_game_objects_add_pinned_001fece0(global,0x101,hair,child_size,&added)&&!gh_game_objects_set_file_extent(global,0x101,hair,child_size));uint8_t serial=33;gh_game_title_player player={0};gh_game_player_factory factory={0};c.factory=&factory;gh_player_factory_bindings fb={&player,&pools,global,objects,&work,d,c.save,&serial};int original;C(!gh_game_player_factory_create_0030fa98(&factory,&fb,&original)&&original&&serial==34);C(!gh_actor_model_bind_packet_inputs(&c.model,c.heap,light->scalar+4));gh_game_player_init prefix={0};gh_player_init_bindings pb={.factory=&factory,.work=&work,.current_player=&player,.model_initialize_00149738=model_init,.model_context=&c};C(gh_game_player_initialize_00107f58(&prefix,&pb)==GH_PLAYER_INIT_UNSUPPORTED&&prefix.frontier==0x30fa98&&prefix.stage==4&&prefix.model_call_complete&&c.model.ready&&c.model.parts_allocated==32);
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,c.heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));gh_game_collision_solids solids={0};gh_game_player_child child={0};gh_player_child_attachment attachment={0};gh_game_player_init_tail tail={0};gh_player_init_tail_bindings tb={.prefix=&prefix,.parent_model=&c.model,.child=&child,.attachment=&attachment,.solids=&solids,.default_heap=c.heap,.save=c.save,.initialize_child=child_init,.child_context=&c,.init=init,.pairs=&pairs,.math_globals=&math,.shape_policy=GH_STATIC_BINARY32_REFERENCE};gh_player_init_status status=gh_game_player_initialize_tail_00107f58(&tail,&tb);fprintf(stderr,"actualtail status%d stage%u frontier%08X take%u give%u serial%u\n",status,tail.stage,tail.frontier,tail.take_step,tail.give_step,serial);C(status==GH_PLAYER_INIT_UNSUPPORTED&&tail.frontier==0x14b730&&tail.stage==11&&tail.take_step==4&&tail.give_step==5&&tail.pending_lookup_name==0x41b828&&tail.active_child&&attachment.attached&&c.publication==&child&&c.child_tail.complete&&c.child_tail.springs.initialized&&serial==35&&tail.take_object.index==160&&tail.solid_unit&&tail.sphere&&gh_collision_pair_shapes_have_live(&pairs));for(unsigned i=0;i<4;i++){C(tail.take_sphere_indices[i]==(int)i&&w(player.view.bytes+0x67c+i*4)==i);const uint8_t*node;gh_collision_pair_shape shape;C(!gh_hitarea_node_at(&tail.take_object,i,&node,&shape)&&w(shape.record)==3&&w(shape.record+0x10)==2&&w(shape.record+0x1f0)==0x3e800000);}for(unsigned i=0;i<5;i++){C(tail.give_objects[i].index==i&&tail.give_shape_indices[i]==(int)i&&w(player.view.bytes+0x5b4+i*8)==i);const uint8_t*node;gh_collision_pair_shape shape;C(!gh_hitarea_node_at(&tail.give_objects[i],0,&node,&shape)&&w(shape.record)==1&&w(shape.record+0x10)==1&&w(shape.record+0xe0)==(i<4?2u:4u));}

 size_t core_size;uint8_t*core=load(d,"etc/core.dat",&core_size);uint8_t*esp=calloc(1,0x100180),*emit=calloc(1,0x26060);gh_game_effects*effects=calloc(1,sizeof(*effects));C(esp&&emit&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,&bundle));
 gh_effect_create_bindings eb={.storage={.effects=effects,.esp=esp,.emitters=emit,.esp_bytes=0x100180,.emitter_bytes=0x26060},.work=&work,.random=&init->random,.model=&c.model};

 test_r103_boss_throw_effects(d,core,core_size,&c.model,&player.view,&work);
 test_em0a_player_hold_impact(core,core_size,&bundle,&c.model,&player.view,&work);
 test_r100_item_and_roulette_player_effects(core,core_size,&bundle,&c.model,&player.view,&work);
 test_r103_radial_effect(core,core_size,&bundle,&c.model,&player.view,&work);
 test_ev32_free_effects(d,core,core_size,c.elf,c.elf_size);
 test_devil_player_hold_effect(core,core_size,&bundle,&c.model,&player.view,&work,c.elf,c.elf_size,0x100);
 test_devil_player_hold_effect(core,core_size,&bundle,&c.model,&player.view,&work,c.elf,c.elf_size,0x101);
 test_devil_player_hold_effect(core,core_size,&bundle,&c.model,&player.view,&work,c.elf,c.elf_size,0x102);
 test_devil_player_hold_effect(core,core_size,&bundle,&c.model,&player.view,&work,c.elf,c.elf_size,0x105);

 gh_effect_view saved_table=effects->resources[0].tbl1;uint8_t malformed[4];put(malformed,0xffffffff);effects->resources[0].tbl1=(gh_effect_view){malformed,sizeof(malformed)};
 gh_effect_create_request bad_request={.bank=0,.index=0x21,.actor=&player.view,.mode=3,.selector=-1};gh_effect_create_call bad={0};C(!gh_effect_create_begin(&bad,&bad_request)&&gh_game_effect_create_00306528(&bad,&eb)==GH_EFFECT_BOUNDS&&bad.frontier==0x306030&&!w(emit+0x26000));effects->resources[0].tbl1=saved_table;
 C(!fesetround(FE_UPWARD));feclearexcept(FE_ALL_EXCEPT);feraiseexcept(FE_INVALID);int old_exceptions=fetestexcept(FE_ALL_EXCEPT);
 gh_game_mt_seed_0030f2b0(&init->random,123);gh_game_mt oracle=init->random;
 gh_effect_create_request request={.bank=0,.index=0x2e,.actor=&player.view,.mode=-1,.selector=-1};gh_effect_create_call ec={0};C(!gh_effect_create_begin(&ec,&request));
 C(!gh_game_effect_create_00306528(&ec,&eb)&&ec.complete&&ec.original_return==1&&ec.row==11&&w(emit+0x26000)==0xffe00000);
 C(fegetround()==FE_UPWARD&&fetestexcept(FE_ALL_EXCEPT)==old_exceptions);
 gh_effect_emitter_view view;C(!gh_effect_create_emitter_at(effects,0,&view)&&view.initialized&&view.actor->bytes==player.view.bytes&&view.selector->bytes==player.view.bytes&&view.model==&c.model&&view.part==&c.model.parts[9]&&view.record.size==0x2f0);
 const uint8_t expected_seeds[11]={3,0,3,0,0,0,0,2,3,1,1};for(unsigned i=0;i<11;i++){uint32_t seed=expected_seeds[i];if(!seed)C(!gh_game_mt_next_0030f348(&oracle,&seed));C(w(emit+i*0x260+0x220)==seed&&w(emit+i*0x260+0x110)==0xffffffff&&emit[i*0x260+0x18e]==0x2e&&w(emit+i*0x260+0xf0)==0x44fd58);}
 C(!memcmp(&oracle,&init->random,sizeof(oracle)));gh_game_mt after=init->random;C(!gh_game_effect_create_00306528(&ec,&eb)&&!memcmp(&after,&init->random,sizeof(after))&&w(emit+0x26000)==0xffe00000);
 int matched;uint32_t frontier;gh_title_player_view wrapper=player.view;C(!gh_effect_create_actor_match(effects,1,0,&wrapper,&matched,&frontier)&&matched);gh_effect_release_bindings rb=eb.storage;rb.actor_match=gh_effect_create_actor_match;rb.context=effects;unsigned slot;C(gh_game_effect_release_00306200(&rb,&player.view,-1,0,&frontier,&slot)==GH_EFFECT_UNSUPPORTED&&frontier==0x302918);
 /* Match the original 123460 producer before allocating the live aura. */
 const int16_t prior_room=work.room;
 work.room=0x106; /* PL00 Heat is independent of the room. */
 player.view.bytes[0x5f2]=3;
 gh_title_player_view not_player = player.view;
 not_player.original_vtable214 = 0;
 gh_effect_create_request rejected = {
     .bank = 0, .index = 0x21, .actor = &not_player, .mode = 3, .selector = -1};
 gh_effect_create_call rejected_call = {0};
 C(!gh_effect_create_begin(&rejected_call, &rejected) &&
   gh_game_effect_create_00306528(&rejected_call, &eb) == GH_EFFECT_UNSUPPORTED &&
   rejected_call.frontier == 0x3066d0);
 rejected.actor = &player.view;
 rejected.mode = 0;
 gh_effect_create_call wrong_mode = {0};
 C(!gh_effect_create_begin(&wrong_mode, &rejected) &&
   gh_game_effect_create_00306528(&wrong_mode, &eb) == GH_EFFECT_UNSUPPORTED &&
   wrong_mode.frontier == 0x3066d0);
 request.index=0x21;request.mode=3;gh_effect_create_call heat={0};C(!gh_effect_create_begin(&heat,&request));C(!gh_game_effect_create_00306528(&heat,&eb)&&heat.complete&&heat.original_return==1&&heat.row==10);
 for(unsigned i=0;i<10;i++){uint32_t seed;C(!gh_game_mt_next_0030f348(&oracle,&seed));C(w(emit+(11+i)*0x260+0x220)==seed);}C(!memcmp(&oracle,&init->random,sizeof(oracle))&&w(emit+0x26000)==0xfffff800);
 for(unsigned i=0;i<3;i++)C(!gh_game_effect_create_00306528(&heat,&eb)&&!memcmp(&oracle,&init->random,sizeof(oracle))&&w(emit+0x26000)==0xfffff800);
 C(w(emit+16*0x260+0x34)==0x80000000&&w(emit+16*0x260+0x50)==0x3f800000&&w(emit+16*0x260+0xb0)==0x3f800000);
 gh_effect_create_call copied=heat;C(gh_game_effect_create_00306528(&copied,&eb)==GH_EFFECT_ARGUMENT);
 C(!gh_effect_create_emitter_at(effects, 11, &view) && gh_effect_player_attachment_emitter_is_bound(&view));
 gh_effect_emitter_view forged = view;
 forged.creator_identity++;
 C(!gh_effect_player_attachment_emitter_is_bound(&forged));
 forged = view;
 forged.model = NULL;
 C(!gh_effect_player_attachment_emitter_is_bound(&forged));

 /* Late model-provider failure preserves actual reserved slot and one MT
  * draw; retry never allocates/reseeds that same emitter again. */
 gh_effect_create_call late={0};C(!gh_effect_create_begin(&late,&request));eb.model=NULL;C(gh_game_effect_create_00306528(&late,&eb)==GH_EFFECT_UNSUPPORTED&&late.frontier==0x303a30&&late.stage==3&&late.row==0&&late.slot==21);
 uint32_t late_seed;C(!gh_game_mt_next_0030f348(&oracle,&late_seed)&&w(emit+21*0x260+0x220)==late_seed&&!memcmp(&oracle,&init->random,sizeof(oracle))&&w(emit+0x26000)==0xfffffc00);
 for(unsigned i=0;i<3;i++)C(gh_game_effect_create_00306528(&late,&eb)==GH_EFFECT_UNSUPPORTED&&late.frontier==0x303a30&&!memcmp(&oracle,&init->random,sizeof(oracle))&&w(emit+0x26000)==0xfffffc00);
 eb.model=&c.model;C(!gh_game_effect_create_00306528(&late,&eb)&&late.complete&&late.original_return==1);for(unsigned i=1;i<10;i++){uint32_t seed;C(!gh_game_mt_next_0030f348(&oracle,&seed));}C(!memcmp(&oracle,&init->random,sizeof(oracle))&&w(emit+0x26000)==0xfffffffe);
 uint32_t saved5d8=w((uint8_t*)&work+0x5d8);put((uint8_t*)&work+0x5d8,0x10000000);gh_effect_create_call suppressed={0};C(!gh_effect_create_begin(&suppressed,&request)&&!gh_game_effect_create_00306528(&suppressed,&eb)&&suppressed.complete&&suppressed.original_return==1&&!memcmp(&oracle,&init->random,sizeof(oracle))&&w(emit+0x26000)==0xfffffffe);put((uint8_t*)&work+0x5d8,saved5d8);
 work.room=prior_room;
 gh_effect_view original_table=effects->resources[0].tbl1;uint8_t unsupported_type[8+16+0x2f0]={0};put(unsupported_type,1);put(unsupported_type+4,8);put(unsupported_type+8,0x545345);put(unsupported_type+12,1);unsupported_type[8+16+0x128]=1;unsupported_type[8+16+0xbe]=0xff;effects->resources[0].tbl1=(gh_effect_view){unsupported_type,sizeof(unsupported_type)};
 gh_effect_create_request unknown={.bank=0,.index=1,.actor=&player.view,.mode=-1,.selector=-1};gh_effect_create_call pending={0};C(!gh_effect_create_begin(&pending,&unknown)&&gh_game_effect_create_00306528(&pending,&eb)==GH_EFFECT_UNSUPPORTED&&pending.frontier==0x304d70&&w(emit+0x26000)==0xfffffffe);effects->resources[0].tbl1=original_table;
 /* Sequence-issued Heat start/finish share the live PL00 model and EST. */
 const int modes_heat[] = {-1, 0};
 const unsigned indices_heat[] = {0x22, 0x28};
 const uint32_t prior_state = w(player.view.bytes + 0x2f4);
 const uint8_t prior_heat_flag = player.view.bytes[0x1684];
 player.view.bytes[0x1684] = 1;
 work.room = 0x503;
 unsigned next_heat_slot = 31;
 for (unsigned i = 0; i < 2; i++) {
   put(player.view.bytes + 0x2f4, i ? 0x00010900u : 0x00010800u);
   gh_effect_create_request seq = {
       .bank = 0, .index = indices_heat[i], .actor = &player.view, .mode = modes_heat[i], .selector = -1};
   gh_effect_create_call call = {0};
   C(!gh_effect_create_actor_sequence_0014fb48(&call, &seq, w(player.view.bytes + 0x114)));
   C(!gh_game_effect_create_00306528(&call, &eb) && call.complete && call.row == (i ? 12u : 21u));
   for (unsigned row = 0; row < call.row; row++) {
     gh_effect_emitter_view ev;
     const unsigned slot = next_heat_slot++;
     C(!gh_effect_create_emitter_at(effects, slot, &ev) && ev.initialized && ev.payload &&
       w(ev.payload + 0x18c) == (indices_heat[i] << 16) && ev.actor &&
       ev.actor->bytes == player.view.bytes && gh_effect_player_attachment_emitter_is_bound(&ev));
     C(ev.record.bytes);
     uint32_t seed = ev.record.bytes[0x28e];
     if (!seed)
       C(!gh_game_mt_next_0030f348(&oracle, &seed));
     C(w(emit + slot * 0x260 + 0x220) == seed);
   }
   C(!memcmp(&oracle, &init->random, sizeof(oracle)));
 }
 C(next_heat_slot == 64 && w(emit + 0x26000) == UINT32_MAX && w(emit + 0x26004) == UINT32_MAX &&
   !w(emit + 0x26008));
 work.room = prior_room;
 put(player.view.bytes + 0x2f4, prior_state);
 player.view.bytes[0x1684] = prior_heat_flag;
 /* Native host destruction detaches only metadata, never fake kills slots. */
 test_r700_esp25_native_geometry(d,core,core_size,c.elf,c.elf_size);
 test_r100_roof_room_effects(core,core_size,&bundle,c.elf,c.elf_size);
 test_om324_break(core,core_size,&bundle,c.elf,c.elf_size);
 test_om363_ground_est(d,&c,core,core_size,&player.view);
 test_r105_em00_trail(d,c.heap,core,core_size);
 test_r102_charge_sequence(d,c.heap,core,core_size,c.elf,c.elf_size);
 test_registered_default_knockdown(d,c.heap,core,core_size,c.elf,c.elf_size,0x200,0x105,0);
 test_registered_default_knockdown(d,c.heap,core,core_size,c.elf,c.elf_size,0x202,0x100,0);
 test_registered_default_knockdown(d,c.heap,core,core_size,c.elf,c.elf_size,0x203,0x107,0);
 test_registered_default_knockdown(d,c.heap,core,core_size,c.elf,c.elf_size,0x227,0x101,0);
 test_registered_default_knockdown(d,c.heap,core,core_size,c.elf,c.elf_size,0x227,0x101,1);
 test_r100_devil_roulette_light(d,c.heap,core,core_size,c.elf,c.elf_size);
 test_registered_roulette_light(d,c.heap,core,core_size,c.elf,c.elf_size,0);
 test_registered_roulette_light(d,c.heap,core,core_size,c.elf,c.elf_size,1);
 test_registered_pressure_effect(d,c.heap,core,core_size,c.elf,c.elf_size);
 test_r100_stamp20_wide_strike(d,c.heap,core,core_size);
 test_r103_paired_wide_strike_request(d);
 test_r100_stamp20_death_retirement(d,&c,core,core_size,&player.view);
 test_r100_stamp19_alive_root_effect(d,&c,core,core_size,&player.view);
 test_em0a_attack_effects(d,&c,core,core_size,&player.view,0);
 test_em0a_attack_effects(d,&c,core,core_size,&player.view,1);
 test_r100_stamp10_recoil(d,c.heap,core,core_size);
 gh_effect_create_forget_on_owner_destroy(effects);
 C(!effects->native && w(emit + 0x26000) == UINT32_MAX && w(emit + 0x26004) == UINT32_MAX &&
   !w(emit + 0x26008));
 free(effects);
 free(esp);
 free(emit);
 free(core);
 C(!gh_hitarea_shapes_abort(init,&frontier)&&!gh_game_object_pool_release_001fdfa8(init,&frontier)&&!gh_collision_solid_units_shutdown(&solids,&frontier));gh_game_player_child_attachment_clear(&attachment);c.publication=NULL;C(!gh_game_player_child_release_prefix(&child)&&!gh_actor_model_release(&c.model)&&!gh_game_player_factory_release_prefix(&factory)&&!gh_collision_pairs_release(&pairs)&&!gh_game_world_light_release_presets(light));free(light);gh_game_objects_destroy(objects);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(c.heap)&&!gh_heap_destroy(c.heap));free(hair);free(pl);free(room);free(init);free(c.elf);gh_disc_close(d);puts("PASS actualISO effects2E eleven realtype0 constructors/partbinds/virtualInit/RNG/occupancy/typedrelease; effect21 ten real Init incl boundedunattachedidentity/retry/cleanup; OM324 actual3-row bank0/1C world transform");return 0;}
