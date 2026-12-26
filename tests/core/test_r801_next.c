#include "game_enemy_actor.h"
#include "game_actor_motion_r801_a1.h"
#include "game_actor_motion_r801_a8.h"
#include "game_actor_motion_r801_a45.h"
#include "game_actor_motion_r801_a3.h"
#include "game_actor_motion_late_take.h"
#include "game_actor_motion_r801_arm_recoil.h"
#include "game_actor_motion_step.h"
#include "game_action_buttons.h"
#include "game_actor_motion_r801_a29.h"
#include "game_actor_motion_r801_ac.h"
#include "game_actor_motion_r801_aaab.h"
#include "game_enemy_request.h"
#include "game_enemy_move.h"
#include "game_enemy_ground_pose_scalar.h"
#include "game_enemy_late_choice.h"
#include "game_cloth_runtime.h"
#include "game_enemy_row2.h"
#include "game_effect_em6a.h"
#include "game_effect_r801_a9.h"
#include "game_camera_envelope.h"
#include "game_effects_frame.h"
#include "display_state.h"
#include "game_room_death_dispatch.h"
#include "se_voice.h"
#include "disc.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fenv.h>
#include <math.h>
#define C(x) do{if(!(x)){fprintf(stderr,"R801 line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t late_word(const void *p){uint32_t n;memcpy(&n,p,4);return n;}
static void late_put(void *p,uint32_t n){memcpy(p,&n,4);}
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
static unsigned r801_test_half(const uint8_t *p){return p[0]|(unsigned)p[1]<<8;}
#include "r801_wait_audio_fixture.inc"
static gh_actor_motion_status r801_full_sound(void*ctx,const gh_motion_sound_request*q,uint32_t*h,uint32_t*pc){(void)ctx;return gh_actor_attached_sound_motion(&r801_audio.adapter,q,h,pc);}
/* Resolve only canonical registered typed objects; never fabricate a view. */
static gh_player_target_status r801_native_resolve(void*ctx,uint32_t handle,gh_title_player_view*v,uint32_t*pc){const gh_room_pools*pools=ctx;for(size_t i=0;i<pools->object_slots;i++){const gh_room_object_binding*b=pools->objects+i;if(b->handle!=handle||!b->object)continue;void*object=NULL;if(gh_room_object_lookup(pools,handle,b->kind,b->owner,&object)||object!=b->object)break;if(b->kind==GH_ROOM_OBJECT_OM){if(gh_om_factory_object_view(b->owner,handle,v))break;}else if(b->kind==GH_ROOM_OBJECT_ENEMY||b->kind==GH_ROOM_OBJECT_PLAYER)*v=((const gh_game_title_player*)object)->view;else break;*pc=0;return GH_PLAYER_TARGET_OK;}*pc=0x2dddf8;return GH_PLAYER_TARGET_UNSUPPORTED;}
static int r801_test_a9_fx;
#include "r801_a9_fx_fixture.inc"
/* Use the existing real-disc/native-entry fixture. Each positive case
 * binds the actual own MTB/SEQ and records an original C1 invocation;
 * negative cases change one proof field, with no fabricated DAT or QA API. */
static gh_actor_motion_status r801_a45_release(void *context, const gh_title_player_view *actor,
                                               int32_t kind, uint32_t mode, uint32_t *pc)
{
  unsigned slot = 0;
  return gh_game_effect_release_00306200(context, actor, kind, mode, pc, &slot) ? GH_ACTOR_MOTION_CALLEE
                                                                                : GH_ACTOR_MOTION_OK;
}
static void r801_a45_owned_call_regression(gh_enemy_actor *enemy, gh_effect_release_bindings *storage)
{
  gh_actor_motion *m = &enemy->motion.motion;
  gh_enemy_entry *e = &enemy->entry;
  uint8_t *p = e->object.view.bytes;
  const uint32_t old_state = late_word(p + 0x2f4);
  const uint8_t old_side = p[0x17c3];
  const gh_motion_effect_consumer previous_effect = m->b.effect;
  void *previous_context = m->b.context;
  m->b.effect = r801_a45_release;
  m->b.context = storage;
  const gh_game_mt random = e->b.init->random;
  static const unsigned rows[] = {0x3d70, 0x3d7c, 0x3d84}, frames[] = {49, 52, 60};
  static const uint32_t states[] = {0xa400u, 0xa500u, 0x2a500u};
  for (unsigned side = 0; side < 2; side++)
    for (unsigned i = 0; i < 3; i++) {
      late_put(p + 0x2f4, states[i]);
      p[0x17c3] = (uint8_t)side;
      const size_t motion = late_word(m->b.resource + rows[i]),
                   sequence = late_word(m->b.resource + rows[i] + 4);
      C(gh_r801_a45_parameters(&m->b, motion, sequence, 0, 10, (uint16_t)(2 * side)));
      C(!gh_r801_a45_parameters(&m->b, motion, sequence, 0, 9, (uint16_t)(2 * side)) &&
        !gh_r801_a45_parameters(&m->b, motion, sequence, 0, 10, (uint16_t)(2 * side ^ 2)) &&
        !gh_r801_a45_parameters(&m->b, motion, sequence, 0x3f800000, 10, (uint16_t)(2 * side)) &&
        !gh_r801_a45_parameters(&m->b, motion, sequence + 4, 0, 10, (uint16_t)(2 * side)) &&
        !gh_r801_a45_parameters(&m->b, motion + 4, sequence, 0, 10, (uint16_t)(2 * side)));
      gh_actor_motion_call call = {0};
      C(!gh_actor_motion_call_open_parameters_002a8578(&call, m, &m->b, motion, sequence, 0, 10,
                                                       (uint16_t)(2 * side), 1));
      C(!gh_actor_motion_call_step_002a8578(&call));
      C(call.complete);
      C(gh_r801_a45_row(m) == rows[i]);
      C(m->motion.frames == frames[i]);
      const gh_actor_motion_invocation issued = m->original_call;
      m->original_call.complete = 0;
      C(!gh_r801_a45_row(m));
      m->original_call = issued;
      m->original_call.release_previous = 0;
      C(!gh_r801_a45_row(m));
      m->original_call = issued;
      m->original_call.flags ^= 2;
      C(!gh_r801_a45_row(m));
      m->original_call = issued;
      const uint64_t generation = e->resource.source.generation;
      e->resource.source.generation++;
      C(!gh_r801_a45_row(m));
      e->resource.source.generation = generation;
      const uint32_t count = m->motion.frames;
      m->motion.frames = count - 1;
      C(!gh_r801_a45_row(m));
      m->motion.frames = count;
      const size_t candidate = m->sequence_offset;
      m->sequence_offset = candidate + 4;
      C(!gh_r801_a45_row(m));
      m->sequence_offset = candidate;
      C(gh_r801_a45_row(m) == rows[i]);
      /* Pure issued-call ownership survives the real A4->A5 and hold->release
   * AI handoff. Rebinding still requires the original initialization phase. */
      late_put(p + 0x2f4, i == 0 ? 0xa500u : i == 1 ? 0x2a500u : 0x3a500u);
      C(gh_r801_a45_row(m) == rows[i]);
      if (i == 0)
        C(!gh_r801_a45_parameters(&m->b, motion, sequence, 0, 10, (uint16_t)(2 * side)));
      C(!memcmp(&random, &e->b.init->random, sizeof(random)));
    }
  /* Restore the actual zero-blend initial6B own call before the preexisting
  * wait/choice regression. No test leaves an A5 pose or borrowed receipt. */
  late_put(p + 0x2f4, old_state);
  p[0x17c3] = old_side;
  gh_actor_motion_call initial = {0};
  C(old_state == 0x6b00u &&
    !gh_actor_motion_call_open_parameters_002a8578(&initial, m, &m->b, late_word(m->b.resource + 0x3d34),
                                                   late_word(m->b.resource + 0x3d38), 0, 0, 0, 1) &&
    !gh_actor_motion_call_step_002a8578(&initial) && initial.complete && !gh_r801_a45_row(m));
  m->b.effect = previous_effect;
  m->b.context = previous_context;
  C(!memcmp(&random, &e->b.init->random, sizeof(random)));
}
/* Component regression uses the registered real-disc actor and the real C1
 * transaction and sampler. No completion flag, MOT or SEQ is fabricated. */
static void r801_arm_recoil_18_frame_regression(gh_enemy_actor *enemy, gh_effect_release_bindings *storage)
{
  gh_actor_motion *m = &enemy->motion.motion;
  gh_enemy_entry *e = &enemy->entry;
  uint8_t *p = e->object.view.bytes;
  uint8_t *saved = malloc(e->object.view.size);
  C(saved);
  memcpy(saved, p, e->object.view.size);
  const gh_game_mt random = e->b.init->random;
  const gh_motion_effect_consumer previous_effect = m->b.effect;
  void *previous_context = m->b.context;
  m->b.effect = r801_a45_release;
  m->b.context = storage;
  const size_t mo = late_word(m->b.resource + 0x3dc4);
  const size_t se = late_word(m->b.resource + 0x3dc8);
  C(mo == 0x152f00 && se == 0x153680);
  const unsigned maximum = late_word(p + 0x548) & 65535u;
  C(maximum >= 7 && maximum < 0x8000);
  for (unsigned side = 0; side != 2; ++side) {
    late_put(p + 0x2f4, 0x1b01);
    p[0x17c3] = (uint8_t)side;
    late_put(p + 0x548, maximum | ((maximum - 3) << 16));
    late_put(p + 0x17ac, maximum);
    late_put(p + 0x17b4, 3);
    const uint16_t flags = (uint16_t)(side * 2);
    C(gh_r801_arm_recoil_parameters(&m->b, mo, se, 0, 2, flags));
    C(!gh_r801_arm_recoil_parameters(&m->b, mo, se, 0, 3, flags));
    C(!gh_r801_arm_recoil_parameters(&m->b, mo, se, 0x3f800000, 2, flags));
    C(!gh_r801_arm_recoil_parameters(&m->b, mo, se, 0, 2, flags ^ 2));
    C(!gh_r801_arm_recoil_parameters(&m->b, late_word(m->b.resource + 0x3dbc), se, 0, 2, flags));
    C(!gh_r801_arm_recoil_parameters(&m->b, mo, se + 4, 0, 2, flags));
    late_put(p + 0x2f4, 0x101b01);
    C(!gh_r801_arm_recoil_parameters(&m->b, mo, se, 0, 2, flags));
    late_put(p + 0x2f4, 0x1b01);
    gh_actor_motion_bindings foreign = m->b;
    foreign.resource_bytes--;
    C(!gh_r801_arm_recoil_parameters(&foreign, mo, se, 0, 2, flags));
    foreign = m->b;
    foreign.borrowed_resource_handle = 1;
    C(!gh_r801_arm_recoil_parameters(&foreign, mo, se, 0, 2, flags));
    gh_actor_motion_call call = {0};
    C(!gh_actor_motion_call_open_parameters_002a8578(&call, m, &m->b, mo, se, 0, 2, flags, 1));
    C(!gh_actor_motion_call_step_002a8578(&call) && call.complete);
    C(gh_actor_motion_bound_r801_arm_recoil(m) && m->motion.frames == 18);
    const gh_actor_motion_invocation issued = m->original_call;
    m->original_call.complete = 0;
    C(!gh_actor_motion_bound_r801_arm_recoil(m));
    m->original_call = issued;
    m->original_call.release_previous = 0;
    C(!gh_actor_motion_bound_r801_arm_recoil(m));
    m->original_call = issued;
    m->original_call.resource_bytes--;
    C(!gh_actor_motion_bound_r801_arm_recoil(m));
    m->original_call = issued;
    const uint64_t generation = e->resource.source.generation;
    e->resource.source.generation++;
    C(!gh_actor_motion_bound_r801_arm_recoil(m));
    e->resource.source.generation = generation;
    C(gh_actor_motion_bound_r801_arm_recoil(m));
    C(late_word(p + 0x430) == 0 && p[0x436] == 0);
    for (unsigned frame = 0; frame < 18; ++frame) {
      int ended = -1;
      uint32_t pc = 0;
      C(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc));
      C(!pc && m->sequence_time == (float)frame);
      C(ended == (frame == 17));
      C(p[0x436] == (frame == 17));
      C(gh_actor_motion_bound_r801_arm_recoil(m));
    }
    float cursor;
    memcpy(&cursor, p + 0x430, sizeof(cursor));
    C(cursor == 17);
    /* The retained issued call survives the real terminal A5 handoff;
     * it cannot authorize a fresh bind in A5. */
    late_put(p + 0x2f4, 0x2a500);
    C(gh_actor_motion_bound_r801_arm_recoil(m));
    C(!gh_r801_arm_recoil_parameters(&m->b, mo, se, 0, 2, flags));
  }
  memcpy(p, saved, e->object.view.size);
  free(saved);
  gh_actor_motion_call initial = {0};
  C(late_word(p + 0x2f4) == 0x6b00 &&
    !gh_actor_motion_call_open_parameters_002a8578(&initial, m, &m->b, late_word(m->b.resource + 0x3d34),
                                                   late_word(m->b.resource + 0x3d38), 0, 0, 0, 1) &&
    !gh_actor_motion_call_step_002a8578(&initial) && initial.complete);
  C(!gh_actor_motion_bound_r801_arm_recoil(m));
  m->b.effect = previous_effect;
  m->b.context = previous_context;
  C(!memcmp(&random, &e->b.init->random, sizeof(random)));
}
/* Real EM6A A3 has150 frames and the authored57..72 inclusive
 * projectile interval in both rank columns. Sample proof is kept separate
 * from mutableAI selectors; no resource data is manufactured. */
static void r801_a3_take_interval_regression(gh_enemy_actor *enemy, gh_effect_release_bindings *storage)
{
  gh_actor_motion *m = &enemy->motion.motion;
  gh_enemy_entry *e = &enemy->entry;
  uint8_t *p = e->object.view.bytes;
  uint8_t *saved = malloc(e->object.view.size);
  C(saved);
  memcpy(saved, p, e->object.view.size);
  const gh_game_mt random = e->b.init->random;
  const gh_motion_effect_consumer effect = m->b.effect;
  void *context = m->b.context;
  m->b.effect = r801_a45_release;
  m->b.context = storage;
  static const struct {
    float frame;
    unsigned mask;
  } samples[] = {{56, 0}, {56.999f, 0}, {57, 1}, {71.999f, 1}, {72, 1}, {72.001f, 0}, {73, 0}, {149, 0}};
  for (unsigned mirror = 0; mirror < 2; mirror++)
    for (unsigned hot = 0; hot < 2; hot++) {
      p[0x17c3] = (uint8_t)mirror;
      late_put(p + 0x2f4, 0xa300);
      const size_t mot = late_word(m->b.resource + 0x3d64),
                   seq = late_word(m->b.resource + 0x3d68 + 4 * hot);
      C(gh_r801_a3_parameters(&m->b, mot, seq, 0, 10, (uint16_t)(2 * mirror)));
      gh_actor_motion_call call = {0};
      C(!gh_actor_motion_call_open_parameters_002a8578(&call, m, &m->b, mot, seq, 0, 10,
                                                       (uint16_t)(2 * mirror), 1));
      C(!gh_actor_motion_call_step_002a8578(&call) && call.complete && m->motion.frames == 150);
      C(gh_r801_a3_sequence_row(m) == 0x3d68 + 4 * hot && gh_r801_a3_row(m) == 0x3d64);
      const uint8_t *data = m->b.resource + seq;
      const unsigned off = r801_test_half(data + 16);
      C(r801_test_half(data + 18) == 1 && off >= 32 && seq + off + 8 <= m->b.resource_bytes);
      C(r801_test_half(data + off) == 57 && r801_test_half(data + off + 2) == 72 &&
        late_word(data + off + 4) == 1);
      late_put(p + 0x2f4, 0x1a300);
      for (unsigned i = 0; i < sizeof(samples) / sizeof(*samples); i++) {
        m->sequence_time = samples[i].frame;
        m->sequence_window = 1;
        memcpy(p + 0x41c, &m->sequence_time, 4);
        p[0x3ac] = (uint8_t)samples[i].mask;
        p[0x3ad] = 0;
        C(gh_em6a_projectile_square_row(m) == 0x3d64);
        /* Both mirrors are genuine ownC1 bindings, but the nativeEM6A
         * full Take profile currently admits only its authoredmirror0.
         * Keep mirror1 as a positive C1/sample case and an explicit
         * negative full-profile case; never broaden production to fit it. */
        if (!mirror)
          C(gh_late_take_profile(m->b.model) && gh_late_square_call(m));
        else
          C(!gh_late_take_profile(m->b.model) && !gh_late_square_call(m));
        C(!!gh_r801_a3_source(e) == !!samples[i].mask);
        p[0x3ac] ^= 1;
        C(!gh_em6a_projectile_square_row(m));
        p[0x3ac] ^= 1;
      }
      const gh_actor_motion_invocation issued = m->original_call;
      m->original_call.complete = 0;
      C(!gh_em6a_projectile_square_row(m));
      m->original_call = issued;
      m->original_call.release_previous = 0;
      C(!gh_em6a_projectile_square_row(m));
      m->original_call = issued;
      m->original_call.flags ^= 2;
      C(!gh_em6a_projectile_square_row(m));
      m->original_call = issued;
      m->sequence_offset = late_word(m->b.resource + 0x3d68 + 4 * (hot ^ 1u));
      C(!gh_em6a_projectile_square_row(m));
      m->sequence_offset = seq;
      m->original_call.motion_offset = late_word(m->b.resource + 0x3d8c);
      C(!gh_em6a_projectile_square_row(m));
      m->original_call = issued;
      const size_t extent = m->b.resource_bytes;
      m->b.resource_bytes = seq + off + 7;
      C(!gh_em6a_projectile_square_row(m));
      m->b.resource_bytes = extent;
      const uint64_t generation = e->resource.source.generation;
      e->resource.source.generation++;
      C(!gh_em6a_projectile_square_row(m));
      e->resource.source.generation = generation;
      late_put(p + 0x41c, 0);
      C(!gh_em6a_projectile_square_row(m));
      memcpy(p + 0x41c, &m->sequence_time, 4);
      C(gh_em6a_projectile_square_row(m) == 0x3d64 && !memcmp(&random, &e->b.init->random, sizeof(random)));
    }
  memcpy(p, saved, e->object.view.size);
  free(saved);
  gh_actor_motion_call initial = {0};
  C(late_word(p + 0x2f4) == 0x6b00 &&
    !gh_actor_motion_call_open_parameters_002a8578(&initial, m, &m->b, late_word(m->b.resource + 0x3d34),
                                                   late_word(m->b.resource + 0x3d38), 0, 0, 0, 1) &&
    !gh_actor_motion_call_step_002a8578(&initial) && initial.complete);
  m->b.effect = effect;
  m->b.context = context;
  C(!memcmp(&random, &e->b.init->random, sizeof(random)));
}
static void check(gh_disc *disc,const uint8_t *elf,size_t elf_bytes,unsigned room_id,unsigned kind,unsigned seed,unsigned mirror,int pressure)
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


 gh_game_world_light light={0};C(!gh_game_world_light_construct_002d6d80(&light)&&!gh_game_world_light_initialize_with_heap_002d6f40(&light,&bundle,heap));bindings.world_light=&light;
 gh_enemy_actor native_enemy={0};gh_game_title_player *actor=NULL;
 gh_actor_motion_status entered=gh_enemy_actor_enter_002905d0(&native_enemy,&bindings,&request,0,0,&actor);
 if(entered)fprintf(stderr,"Entry R%X e%d pc%X stage%u\n",room_id,entered,native_enemy.frontier,native_enemy.stage);
 C(!entered&&actor&&native_enemy.stage==13);uint8_t*p=actor->view.bytes;native_enemy.motion.motion.b.sound=r801_full_sound;
 if(!seed&&!mirror&&!pressure)r801_a45_owned_call_regression(&native_enemy,&fx.storage);
 if(!seed&&!mirror&&!pressure)r801_arm_recoil_18_frame_regression(&native_enemy,&fx.storage);
 if(!seed&&!mirror&&!pressure)r801_a3_take_interval_regression(&native_enemy,&fx.storage);
 r801_audio_open(disc,heap,init,&work,&native_enemy.entry,elf,elf_bytes,&bundle);work.phase569=2;work.canonical_rate574=1;p[0x17c3]=(uint8_t)mirror;gh_game_mt_seed_0030f2b0(&init->random,seed);gh_game_mt expected=init->random;uint32_t draw=0;C(!gh_game_mt_next_0030f348(&expected,&draw));const unsigned row=0x3d54+8u*(draw&1u),end=row==0x3d54?81u:61u;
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
 const gh_player_target_bindings targets={.pools=&pools,.actors=&actors,.player=&player.view,.resolve=r801_native_resolve,.context=&pools,.elf=elf,.elf_bytes=elf_bytes,.init=init};
 gh_effect_create_bindings impact=fx;impact.atan_coeff=camera.atan_coeff;impact.model=&native_enemy.entry.initialize.model.model;
 if(r801_test_a9_fx)a9_fx_step(effects,fx.storage,init,&work,elf,elf_bytes,&player.view,&native_enemy.entry.initialize.model.model,&actors,1);
 gh_game_action_buttons a8_buttons={0};
 unsigned a8_offered=0;
 unsigned returned=0,boundary=0,cue_accounted=0,a2_phases=0,completed_a2=0;
 /* Original209C3C excludes nativeEM6A from wall/floor/gravity after
  *1348E8. The real initial6B has no10000 bypass flag: testing it is
  * essential; A1's later30400 flags alone would conceal this regression. */
 const uint32_t r801_native_height = late_word(actor->view.alias_f0 + 4);
 const uint32_t r801_native_gravity = late_word(p + 0x170c);
 C(room_id == 0x801 && kind == 0x26a);
 C(r801_native_gravity == 0x3ca3d70au && !(late_word(p + 0x16d0) & 0x10000u));
 unsigned r801_wait_height_checks = 0;
 for(unsigned frame=0;frame<(pressure==7&&!seed?400u:200u);frame++){
  gh_enemy202_move move={0};C(!gh_enemy202_move_bind_impact(&move,&impact)&&!gh_enemy202_move_bind_targets(&move,&targets)&&!gh_enemy202_move_bind_navigation(&move,&nav)&&!gh_enemy202_move_bind_scene_jump(&move,&at,&bundle)&&!gh_enemy202_move_bind_opacity(&move,&opacity)&&!gh_enemy202_move_bind_room_state(&move,&room)&&!gh_enemy204_move_bind_springs(&move,&cloth,&pivot)&&!gh_enemy202_move_bind_player_aux_698(&move,NULL));
  late_put((uint8_t*)&work+0x210,frame+1);const unsigned phase_before=p[0x2f6],action_before=p[0x2f5];if(action_before==0xa2&&phase_before<6)a2_phases|=1u<<phase_before;
  if(pressure==2&&frame==end)init->heat[0x10]=1;
  if(pressure==3&&frame==end)late_put(p+0x16e4,0);
  if(pressure==8&&frame==end){uint16_t one_hp=1;memcpy(p+0x54a,&one_hp,2);}
  if (pressure >= 4 && pressure <= 7 && frame == end) {
    float probe[3];
    memcpy(probe, actor->view.alias_f0, 12);
    if (pressure == 4) {
      probe[2] += 2;
      late_put(p + 0x16e0, 100);
    } else if (pressure == 7)
      probe[2] += 12;
    else {
      probe[0] = probe[2] = 0;
      /* Pressure5/6 exercise the ordinary far selector. With the original
     * authoredBossY retained, this target has worldcenter_range>64.
     * A positive native16E0 cooldown prevents its earlierA2/A9 branch;
     * pressure7 keepszero and separately verifies that full branch. */
      late_put(p + 0x16e0, 100);
      if (pressure == 6) {
        uint16_t half_hp = 6000;
        memcpy(p + 0x54a, &half_hp, 2);
      }
    }
    memcpy(player.view.alias_f0, probe, 12);
    memcpy(player.view.bytes + 0x630, probe, 12);
  }

  if(pressure==1&&frame+1==end)late_put(p+0x16d0,late_word(p+0x16d0)|0x01000000u);
  if(!frame){native_enemy.hitareas.created[0]=0;late_put(p+0x16f8,2);}
  if(pressure==2&&frame==end)native_enemy.hitareas.created[0]=0;
  if(action_before==0xa9||action_before==0xa3||action_before==0xa4||action_before==0xa6||action_before==0xab)move.impact_bindings.storage.emitters=NULL;
  gh_actor_motion_status moved=gh_enemy202_move_00208be0(&move,&native_enemy,&player.view,elf,elf_bytes);
  if(!frame){
   C(moved==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x1fd610&&move.substate67_stage==7&&late_word(p+0x16f8)==2);
   const gh_game_mt paused=init->random;const uint32_t cursor=late_word(p+0x430);native_enemy.hitareas.created[0]=1;init->active_camera=NULL;
   for(unsigned retry=0;retry<2;retry++)C(gh_enemy202_move_00208be0(&move,&native_enemy,&player.view,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x26ef60&&move.substate67_stage==8&&late_word(p+0x16f8)==1&&late_word(p+0x430)==cursor&&!memcmp(&paused,&init->random,sizeof(paused)));
   init->active_camera=pl.identity;moved=gh_enemy202_move_00208be0(&move,&native_enemy,&player.view,elf,elf_bytes);C(!moved&&late_word(p+0x16f8)==1&&late_word(p+0x430)==cursor&&!memcmp(&paused,&init->random,sizeof(paused)));
  }

  if(pressure==2&&frame==end){
   C(moved==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x1fd610&&move.substate67_stage==7&&gh_actor_motion_bound_r801_a1(&native_enemy.motion.motion));
   const gh_game_mt paused=init->random;const uint32_t cursor=late_word(p+0x430);uint8_t orbit[12];memcpy(orbit,actor->view.alias_f0,12);const uint32_t facing=late_word(p+0x104);native_enemy.hitareas.created[0]=1;init->active_camera=NULL;
   for(unsigned retry=0;retry<2;retry++)C(gh_enemy202_move_00208be0(&move,&native_enemy,&player.view,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x26ef60&&move.substate67_stage==8&&late_word(p+0x430)==cursor&&late_word(p+0x104)==facing&&!memcmp(orbit,actor->view.alias_f0,12)&&!memcmp(&paused,&init->random,sizeof(paused)));
   init->active_camera=pl.identity;moved=gh_enemy202_move_00208be0(&move,&native_enemy,&player.view,elf,elf_bytes);C(!moved&&late_word(p+0x430)==cursor&&late_word(p+0x104)==facing&&!memcmp(orbit,actor->view.alias_f0,12)&&!memcmp(&paused,&init->random,sizeof(paused)));
  }
  if (!moved && action_before == 0x6b) {
    /* Full realMove, including the existing paused/retried first-frame
    * solid/tail path, must retain authoredY while preserving gravity
    * state and still commit209DE8's previous position and209DB4 delta. */
    C(late_word(actor->view.alias_f0 + 4) == r801_native_height);
    C(late_word(p + 0x1710) == 0 && late_word(p + 0x170c) == r801_native_gravity);
    C(!(late_word(p + 0x16d0) & 0x04000000u));
    C(late_word(p + 0x494) == r801_native_height);
    C((late_word(p + 0x554) & 0x7fffffffu) == 0);
    ++r801_wait_height_checks;
  }
  if(moved||!frame||frame==end||frame==199||action_before!=p[0x2f5]||(action_before==0xa2&&phase_before!=p[0x2f6]))fprintf(stderr,"R801 trueMove f%u e%u pc%X stage%u tail%u ai%X raw%X sample%g\n",frame,moved,move.frontier,move.stage,move.substate67_stage,move.pending_ai_pc,late_word(p+0x2f4),native_enemy.motion.motion.sequence_time);
  if (frame == end && (pressure == 5 || pressure == 6)) {
    float far_distance;
    memcpy(&far_distance, p + 0x618, 4);
    C(isfinite(far_distance) && far_distance > 100);
    C(late_word(p + 0x16e0) > 0 && late_word(p + 0x16e0) <= 100);
    /* Two genuine draws remain: distance>36 and the ordinary far table.
    * The existing completeMT comparison and all action/C1/frontier
    * assertions below remain unchanged. */
  }
  if(row==0x3d5c&&frame==2&&!cue_accounted){C(!gh_game_mt_next_0030f348(&expected,&draw));cue_accounted=1;}
  if(frame==end&&pressure!=2){const unsigned draws=pressure>=4&&pressure<=7?2:1;for(unsigned i=0;i<draws;i++)C(!gh_game_mt_next_0030f348(&expected,&draw));}
  if(action_before==0xa2&&phase_before==2)C(!gh_game_mt_next_0030f348(&expected,&draw));
  if(action_before==0xaa&&native_enemy.motion.motion.sequence_time==2.0f){
   /* The frame-two local 20/21 sound consumes one variation draw. */
   uint32_t cue_draw;
   C(!moved&&gh_r801_aaab_row(&native_enemy.motion.motion)==0x3da4);
   C(!gh_game_mt_next_0030f348(&expected,&cue_draw));
  }
  if(pressure==3&&action_before==0xac){
   const gh_actor_motion *ac=&native_enemy.motion.motion;
   C(!moved&&gh_r801_ac_row(ac)==0x3e14&&late_word(p+0x2f4)==0x1ac00);
   C(late_word(p+0x16e4)==0x4528c000u);
   if(move.r801_ac_drawn){
    C(ac->sequence_time==45.0f&&!late_word(p+0x5f0));
    C(!gh_game_mt_next_0030f348(&expected,&draw)&&move.r801_ac_draw_bit==(draw&1u));
   }
  }
  if(memcmp(&expected,&init->random,sizeof(expected)))fprintf(stderr,"R801 MT mismatch frame %u action %X sample %g pressure %d\n",frame,action_before,native_enemy.motion.motion.sequence_time,pressure);
  C(!memcmp(&expected,&init->random,sizeof(expected)));
  if(action_before==0xa8&&moved&&move.frontier==0x1f7858){
   /* Sample 30 offers the actual counter prompt. Retry the missing
    * action pool twice, then let 1F7858 publish exactly one offer. */
   gh_actor_motion *m=&native_enemy.motion.motion;
   C(!a8_offered&&move.pending_ai_pc==0x24abc0&&m->sequence_time==30.f&&
     gh_r801_a8_row(m)==0x3d9c&&(r801_test_half(p+0x3ac)&0x10u));
   const uint32_t cursor=late_word(p+0x430);
   const unsigned cues=r801_record_count;
   for(unsigned retry=0;retry<2;retry++){
    C(gh_enemy202_move_00208be0(&move,&native_enemy,&player.view,elf,elf_bytes)==moved&&
      move.frontier==0x1f7858&&late_word(p+0x430)==cursor&&m->sequence_time==30.f&&
      r801_record_count==cues&&!memcmp(&expected,&init->random,sizeof(expected)));
   }
   gh_game_action_buttons_reset_001f72c0(&a8_buttons);
   move.grab_buttons=&a8_buttons;
   moved=gh_enemy202_move_00208be0(&move,&native_enemy,&player.view,elf,elf_bytes);
   const gh_action_prompt *offer=&a8_buttons.entries[0];
   C(!moved&&move.original_returned&&late_word(p+0x430)==cursor&&
     offer->callback_id10==0x2dc548&&offer->callback_argument==p&&
     offer->priority==11&&offer->life==12&&(offer->flags&1u)&&
     !(a8_buttons.entries[1].flags&1u)&&r801_record_count==cues&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   a8_offered=1;
  }
  if(moved){boundary=move.frontier;if(move.pending_ai_pc==0x24ae50&&boundary==0x306528){
   gh_actor_motion*m=&native_enemy.motion.motion;fprintf(stderr,"pending row%X count%u q",gh_r801_a29_row(m),r801_test_half(p+0x3ae));for(unsigned z=0;z<12;z++)fprintf(stderr," %02X",p[0x3b0+z]);fprintf(stderr,"\n");C(gh_r801_a29_row(m)==0x3d3c&&r801_test_half(p+0x3ae)==1&&p[0x3b0]==0xc2&&p[0x3b1]==0xa&&p[0x3b8]==0xff&&p[0x3b9]==7&&!late_word(p+0x3b4));
   const gh_game_mt paused=init->random;const uint32_t cursor=late_word(p+0x430),yaw_now=late_word(p+0x104);uint8_t xyz_now[12],queued[12];memcpy(xyz_now,actor->view.alias_f0,12);memcpy(queued,p+0x3b0,12);const gh_actor_motion_invocation issued=m->original_call;
   for(unsigned retry=0;retry<2;retry++)C(gh_enemy202_move_00208be0(&move,&native_enemy,&player.view,elf,elf_bytes)==moved&&move.frontier==boundary&&late_word(p+0x430)==cursor&&late_word(p+0x104)==yaw_now&&!memcmp(xyz_now,actor->view.alias_f0,12)&&!memcmp(queued,p+0x3b0,12)&&!memcmp(&issued,&m->original_call,sizeof(issued))&&!memcmp(&paused,&init->random,sizeof(paused)));
   m->original_call.complete=0;C(!gh_actor_motion_bound_r801_a29(m));m->original_call=issued;m->original_call.flags^=2;C(!gh_actor_motion_bound_r801_a29(m));m->original_call=issued;C(gh_actor_motion_bound_r801_a29(m));
   if(r801_test_a9_fx){
   const gh_actor_model *model=&native_enemy.entry.initialize.model.model;C(gh_r801_a9_record(model));
   const gh_game_mt fx_paused=init->random;const uint32_t fx_cursor=late_word(p+0x430);const gh_effect_create_call pending=move.death_effect_create;
   for(unsigned retry=0;retry<2;retry++)C(gh_enemy202_move_00208be0(&move,&native_enemy,&player.view,elf,elf_bytes)==moved&&move.frontier==boundary&&late_word(p+0x430)==fx_cursor&&!memcmp(&fx_paused,&init->random,sizeof(fx_paused))&&!memcmp(&pending,&move.death_effect_create,sizeof(pending)));
   gh_effect_create_request q={0xc2,0xa,&native_enemy.entry.object.view,0,-1};gh_effect_create_call *call=&move.death_effect_create;
   native_enemy.entry.reaction_move=&move;C(gh_enemy_r801_a9_source(model,call,&q));
   gh_effect_create_call copy=*call;C(!gh_enemy_r801_a9_source(model,&copy,&q));q.mode=1;C(!gh_enemy_r801_a9_source(model,call,&q));q.mode=0;
   q.selector=0;C(!gh_enemy_r801_a9_source(model,call,&q));q.selector=-1;q.index=0xb;C(!gh_enemy_r801_a9_source(model,call,&q));q.index=0xa;
   p[0x3b9]^=1;C(!gh_enemy_r801_a9_source(model,call,&q));p[0x3b9]^=1;
   native_enemy.entry.reaction_move=NULL;C(!gh_enemy_r801_a9_source(model,call,&q));
   impact.storage.emitters=emit;C(!gh_enemy202_move_bind_impact(&move,&impact));
   moved=gh_enemy202_move_00208be0(&move,&native_enemy,&player.view,elf,elf_bytes);
   fprintf(stderr,"A9 actualcreate error%u pc%X cstage%u row%u count%u ret%u complete%u cursor%u original%u live%u\n",moved,move.frontier,call->stage,call->row,call->count,call->original_return,call->complete,move.death_effect_cursor,move.original_returned,a9_emitters(effects));
   C(!moved&&move.original_returned&&move.death_effect_cursor==1&&call->complete&&call->count==10&&call->original_return==1&&a9_emitters(effects)==10);
   for(unsigned j=0;j<256;j++){gh_effect_emitter_view v;if(gh_effect_create_emitter_at(effects,j,&v))continue;C(gh_effect_em6a_entry_emitter_is_bound(&v));gh_effect_emitter_view bad=v;bad.creator_identity++;C(!gh_effect_em6a_entry_emitter_is_bound(&bad));bad=v;bad.record.size--;C(!gh_effect_em6a_entry_emitter_is_bound(&bad));}
   a9_fx_step(effects,fx.storage,init,&work,elf,elf_bytes,&player.view,&native_enemy.entry.initialize.model.model,&actors,0);
   }
  }break;}
  C(move.original_returned);returned++;
  if(move.pending_ai_pc==0x249960){if(!pressure)C(late_word(p+0x16e0)==600);C(gh_actor_motion_bound_r801_a1(&native_enemy.motion.motion)&&native_enemy.motion.motion.motion.offset==late_word(em+0x3d34)&&native_enemy.motion.motion.sequence_offset==late_word(em+0x3d38)&&native_enemy.motion.motion.motion.frames==111);if(frame==end){fprintf(stderr,"A1 first x%g z%g yaw%g rankTimer%g raw%X\n",((float*)actor->view.alias_f0)[0],((float*)actor->view.alias_f0)[2],*(float*)(p+0x104),*(float*)(p+0x16e4),late_word(p+0x2f4));if(pressure==2){const gh_actor_motion*m=&native_enemy.motion.motion;C(gh_r801_a1_parameters(&m->b,m->motion.offset,m->sequence_offset,0,10,m->flags));C(!gh_r801_a1_parameters(&m->b,m->motion.offset,m->sequence_offset,0,9,m->flags)&&!gh_r801_a1_parameters(&m->b,m->motion.offset,m->sequence_offset,0,10,m->flags^2)&&!gh_r801_a1_parameters(&m->b,m->motion.offset,m->sequence_offset,0x3f800000,10,m->flags)&&!gh_r801_a1_parameters(&m->b,m->motion.offset,m->sequence_offset+4,0,10,m->flags));}}}

  C(!gh_se_voice_update(r801_audio.voices));
  if(a8_offered)break;
  if(pressure==3&&move.r801_ac_drawn)break;
  if(action_before==0xaa&&native_enemy.motion.motion.sequence_time==2.0f)break;
  if(action_before==0xa2&&p[0x2f5]==0xa1){completed_a2=1;break;}
 }
 fprintf(stderr,"R801 trueMove row%X seed%u mirror%u pressure%u returned%u boundary%X\n",row,seed,mirror,pressure,returned,boundary);
 fprintf(stderr,"END timer%u cueCount%u flags%X A29row%X\n",late_word(p+0x16e0),r801_record_count,late_word(p+0x16d0),gh_r801_a29_row(&native_enemy.motion.motion));
 if(!pressure||pressure==8)C(returned==end+1&&boundary==0x306528&&p[0x2f5]==0xa9u&&gh_r801_a29_row(&native_enemy.motion.motion)==0x3d3c&&r801_record_count==1);
 else if(pressure==1)C(late_word(p+0x2f4)==0xa500u&&boundary==0x209fe4&&returned+1==end);
 else if(pressure==2)C(returned==200&&!boundary&&late_word(p+0x2f4)==0x1a100u&&gh_actor_motion_bound_r801_a1(&native_enemy.motion.motion));
 else if(pressure==3)C(!boundary&&returned==end+47&&late_word(p+0x2f4)==0x1ac00&&!late_word(p+0x5f0));
 else if(pressure==7&&!seed)C(completed_a2&&!boundary&&a2_phases==0x3f&&p[0x2f5]==0xa1&&late_word(p+0x604)==0);
 else if(pressure==7)C(boundary==0x306528&&p[0x2f5]==0xa9&&gh_r801_a29_row(&native_enemy.motion.motion)==0x3d3c);
 else{unsigned action=0;if(pressure==4){const uint32_t target_pc=late_word(elf+0x444bb0-0xff000+4*(draw%5u));action=late_word(elf+target_pc-0xff000+4)&0xffffu;}else if(pressure==7)action=(draw&1u)?0xa2:0xa9;else{const unsigned pick=pressure==6?draw%3u:draw&1u;action=pick==1?0xab:pick==2?0xa8:0xa6;}
  C(p[0x2f5]==action);
  if(action==0xa8)C(!boundary&&a8_offered&&returned==end+32&&late_word(p+0x2f4)==0x1a800u);
  else if(action==0xaa)C(!boundary&&returned==end+4&&late_word(p+0x2f4)==0x1aa00u&&gh_r801_aaab_row(&native_enemy.motion.motion)==0x3da4);
  else{
   C(returned==end+1&&boundary);
   if(action==0xab)C(boundary==0x306528&&gh_r801_aaab_row(&native_enemy.motion.motion)==0x3db0);
   if (action == 0xa4) {
     gh_actor_motion *m = &native_enemy.motion.motion;
     /* The original near selector now reaches the first real C205 queue,
     * not the old unimplemented24A0B0 boundary. Missing storage must pause
     * before issuing EST/ESP or rerunning approach, sample or random work. */
     C(boundary == 0x306528 && late_word(p + 0x2f4) == 0x1a400u && gh_r801_a45_row(m) == 0x3d70 &&
       m->motion.frames == 49 && r801_test_half(p + 0x3ae) == 1 && p[0x3b0] == 0xc2 && p[0x3b1] == 5 &&
       p[0x3b8] == 255 && p[0x3b9] == 7 && !late_word(p + 0x3b4));
     C(m->original_call.complete && m->original_call.release_previous &&
       m->original_call.flags == 2u * mirror);
   }
  }
 }


 r801_audio_close();native_enemy.entry.b.banks=NULL;
 C(r801_wait_height_checks>0);
 init->active_camera=prior;C(!gh_scene_at_units_release(&at));gh_scene_nearcheck_release(&nav);
 /* Whole native host cancellation uses the production shutdown barrier.
  * InitialC2 ESP14 model-provider/drain is an independent effects frontier,
  * not claimed as an original successful FX teardown by this Move test. */
 C(!gh_effect_create_begin_native_shutdown(effects));

 C(!gh_enemy_actor_shutdown_native(&native_enemy)&&!gh_game_title_player_release(&player));
 C(!gh_scene_actors_reset_0012e800(&actors)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs)&&!gh_game_cockpit_destroy(cockpit));
 gh_id_runtime_destroy(id_runtime);free(ids);gh_game_objects_destroy(objects);gh_game_objects_destroy(global);free(init);
 C(!gh_game_world_light_release_presets(&light)&&!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(language);free(em);free(rd);free(core);free(esp);free(emit);free(effects);
 fprintf(stderr,"PASS R%X nativeEntry-to-EM6A chooser returned%u boundary%X heap0\n",room_id,returned,boundary);
}
static float r801_ground_number(uint32_t raw){float value;memcpy(&value,&raw,4);return value;}
static uint32_t r801_ground_bits(float value){uint32_t raw;memcpy(&raw,&value,4);return raw;}
static void test_ground_pose_underflow(void)
{
 fenv_t saved;C(!fegetenv(&saved));C(!fesetround(FE_TOWARDZERO));
 /* Both observed failed Y values are exponent-zero negative operands. */
 C(r801_ground_bits(gh_ground_pose_scalar_zero(r801_ground_number(0x80792bb3u)))==0x80000000u);
 C(r801_ground_bits(gh_ground_pose_scalar_zero(r801_ground_number(0x807a10f5u)))==0x80000000u);
 C(r801_ground_bits(gh_ground_pose_scalar_zero(r801_ground_number(0x007fffffu)))==0);
 C(r801_ground_bits(gh_ground_pose_scalar_zero(r801_ground_number(0x00800000u)))==0x00800000u);
 C(r801_ground_bits(gh_ground_pose_scalar_mul(r801_ground_number(0x00800000u),.5f))==0);
 C(r801_ground_bits(gh_ground_pose_scalar_mul(r801_ground_number(0x80800000u),.5f))==0x80000000u);
 C(r801_ground_bits(gh_ground_pose_scalar_mul(1,.5f))==0x3f000000u);
 C(r801_ground_bits(gh_ground_pose_scalar_sub(r801_ground_number(0x00800001u),r801_ground_number(0x00800000u)))==0);
 /* 275830's first underflow retires1758. 27585C then preserves authored
  * part0 Y=0, instead of leaking a negative subnormal into149EB8. */
 float history=gh_ground_pose_scalar_sub(1,gh_ground_pose_scalar_mul(1,.15f));
 float current=gh_ground_pose_scalar_add(gh_ground_pose_scalar_mul(r801_ground_number(0x00800000u),history),
     gh_ground_pose_scalar_mul(0,gh_ground_pose_scalar_sub(1,history)));
 C(r801_ground_bits(current)==0);C(r801_ground_bits(gh_ground_pose_scalar_sub(0,current))==0);
 current=.5f;
 for(unsigned i=0;i<4096;i++){
  current=gh_ground_pose_scalar_add(gh_ground_pose_scalar_mul(current,history),0);
  uint32_t magnitude=r801_ground_bits(current)&0x7fffffffu;
  C(!magnitude||magnitude>=0x00800000u);
 }
 C(r801_ground_bits(current)==0);
 C(!fesetenv(&saved));
}

int main(int argc,char **argv){test_ground_pose_underflow();(void)r801_audio_sound;(void)r801_audio_finish;C(argc==2||argc==3);r801_test_a9_fx=argc==3;C(!r801_test_a9_fx||!strcmp(argv[2],"--a9-effects"));gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t bytes=(size_t)gh_disc_boot_elf_size(d);uint8_t *elf=malloc(bytes);C(elf&&!gh_disc_read_boot_elf(d,0,elf,bytes));if(r801_test_a9_fx){for(unsigned seed=0;seed<2;seed++)for(unsigned mirror=0;mirror<2;mirror++)check(d,elf,bytes,0x801,0x26a,seed,mirror,0);}else{for(unsigned seed=0;seed<2;seed++)for(unsigned mirror=0;mirror<2;mirror++)check(d,elf,bytes,0x801,0x26a,seed,mirror,0);check(d,elf,bytes,0x801,0x26a,0,0,1);check(d,elf,bytes,0x801,0x26a,0,0,2);check(d,elf,bytes,0x801,0x26a,1,1,2);check(d,elf,bytes,0x801,0x26a,0,0,3);for(unsigned c=4;c<=7;c++)for(unsigned seed=0;seed<2;seed++)check(d,elf,bytes,0x801,0x26a,seed,seed,c);check(d,elf,bytes,0x801,0x26a,0,1,7);check(d,elf,bytes,0x801,0x26a,0,1,8);check(d,elf,bytes,0x801,0x26a,1,0,8);
 /* Native seed3 consumes the normal wait draw, then two close-choice
  * draws and selects444BB0[2] -> A4. Exercise both actual mirrors. */
 check(d,elf,bytes,0x801,0x26a,3,0,4);check(d,elf,bytes,0x801,0x26a,3,1,4);
 r801_test_a9_fx=1;
 for(unsigned seed=0;seed<2;seed++)for(unsigned mirror=0;mirror<2;mirror++)check(d,elf,bytes,0x801,0x26a,seed,mirror,0);
 }free(elf);gh_disc_close(d);return 0;}
