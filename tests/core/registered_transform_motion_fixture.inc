/* Finite constructor successor components, not a replayed full spawn or PCM claim. */
#define TM_CHECK(x) do{if(!(x)){fprintf(stderr,"transform-motion line%d: %s\n",__LINE__,#x);exit(1);}}while(0)
#define C(x) TM_CHECK(x)
#include "transform_factory_fixture.h"
#undef C
typedef struct {gh_disc*disc;const gh_enemy_actor_bindings*b;gh_enemy_devil_entry*call;const gh_motion_sound_request*pending;unsigned core_calls,seq_refusals;} transform_motion_probe;
static gh_actor_motion_status transform_motion_cue(void*opaque,const gh_motion_sound_request*r,uint32_t*handle,uint32_t*pc)
{
 transform_motion_probe*p=opaque;const gh_enemy_entry*e=&p->call->entry;*handle=0;*pc=0x2cba48;
 TM_CHECK(r->model==&e->initialize.model.model&&r->actor==&e->object.view);
 if(r->bank||r->program!=5){++p->seq_refusals;return GH_ACTOR_MOTION_CALLEE;} /* Unknown SEQ voice is never acknowledged. */
 TM_CHECK(!r->part&&!r->other_actor&&!r->argument7&&!r->argument8&&(word(e->object.view.bytes+0x16d4)&0x100000));
 if(!p->core_calls++){p->pending=r;return GH_ACTOR_MOTION_CALLEE;}
 TM_CHECK(p->core_calls==2&&p->pending==r);
 /* Unit callback contract only: acknowledge the independently implemented
  * CORE05 operation. This is not native PCM preparation or game-path bypass. */
 *handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
}
/* Real factory/model/resource component. Unknown SEQ voices stay refused. */
static void transform_wake_component(gh_enemy_entry *e,gh_actor_motion *motion,
 const gh_enemy_actor_bindings *b)
{
 uint8_t *a=e->object.view.bytes;
 gh_enemy202_move move={.runtime={.entry=e,.bindings=b,.motion=motion},
  .elf=e->b.boot_elf,.elf_bytes=e->b.boot_elf_bytes};
 const gh_game_mt random=e->b.init->random;
 uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));
 const gh_actor_motion prior=*motion;
 if(e->request.flags){
  TM_CHECK(gh_enemy_devil_wake_00212c08(&move)!=GH_ACTOR_MOTION_OK&&
   !memcmp(before,a,sizeof(before))&&!memcmp(&prior,motion,sizeof(prior))&&
   !memcmp(&random,&e->b.init->random,sizeof(random)));
  puts("PASS own220 wake rejects actual02000000 initializer without actor/motion/MT writes");return;
 }
 /* A stale holder is refused before releasing the genuine initial clip. */
 const gh_object_source_witness witness=e->resource.source;e->resource.source.generation++;
 TM_CHECK(gh_enemy_devil_wake_00212c08(&move)!=GH_ACTOR_MOTION_OK&&
  !memcmp(before,a,sizeof(before))&&!memcmp(&prior,motion,sizeof(prior))&&
  !memcmp(&random,&e->b.init->random,sizeof(random)));
 e->resource.source=witness;
 /* The current R102 mirror backend refuses this row. Keep the actual
  * 276468 result instead of silently binding the unmirrored clip. */
 TM_CHECK(!a[0x17c3]);a[0x17c3]=1;
 TM_CHECK(gh_enemy_devil_wake_00212c08(&move)&&move.frontier==0x157568&&
  !a[0x2f6]&&!memcmp(&prior,motion,sizeof(prior))&&!memcmp(&random,&e->b.init->random,sizeof(random)));
 a[0x17c3]=0;
 TM_CHECK(gh_enemy_devil_wake_00212c08(&move)&&move.frontier==0x157568&&
  !a[0x2f6]&&!memcmp(&prior,motion,sizeof(prior))&&!memcmp(&random,&e->b.init->random,sizeof(random)));
 /* Separate component invocation with mirror zero. The refused call never
  * resumes with a rewritten flag, even if the actor byte changes. */
 move=(gh_enemy202_move){.runtime=move.runtime,.elf=move.elf,.elf_bytes=move.elf_bytes};
 gh_actor_motion_status status=gh_enemy_devil_wake_00212c08(&move);
 fprintf(stderr,"TRANSFORM_WAKE first status%u pc%08X cursor%u state%08X sample%08X\n",
  status,move.frontier,move.devil_wake_stage,word(a+0x2f4),word(a+0x430));
 TM_CHECK(!status&&a[0x2f6]==1&&motion->motion.offset==word(e->resource.bytes+0x1d08)&&
  motion->sequence_offset==word(e->resource.bytes+0x1d0c)&&motion->original_call.complete&&
  !motion->original_call.start_frame_bits&&motion->original_call.blend_frames==3&&
  motion->original_call.flags==(a[0x17c3]?2:0)&&motion->original_call.release_previous==1&&
  !memcmp(&random,&e->b.init->random,sizeof(random)));
 /* A completed nonended frame owns no pending consumer; teardown can use
  * the genuine release service. Later frame11 voice remains unacknowledged. */
 TM_CHECK(!motion->step_stage&&!motion->sequence_stage);
 puts("PASS own220 wake real initial clip ->1D08 mix3 nonended frame; stale source retry preserves actor/motion/fullMT; no fabricated voice");

 /* Isolated end-of-clip call vector. Start at the last authored sample to
  * exercise chooser and root retries independently of the intervening SEQ
  * voices. This is a component test, not a played clip or a room replay. */
 move=(gh_enemy202_move){.runtime=move.runtime,.elf=move.elf,.elf_bytes=move.elf_bytes};
 const float last=(float)(motion->motion.frames-1);
 memcpy(a+0x430,&last,4);
 tf_put(a+0x738,1);
 TM_CHECK(gh_enemy_devil_wake_00212c08(&move)&&move.frontier==0x1d0408);
 const uint32_t sampled=word(a+0x430);const uint8_t completions=a[0x436];
 TM_CHECK(completions&&!memcmp(&random,&e->b.init->random,sizeof(random)));
 tf_put(a+0x738,0);
 /* Positive pending1864 at level5 consumes exactly one global MT word.
  * An odd draw clears it and the far branch returns normal. */
 const gh_core_save_view saved=e->b.save;
 uint8_t level[0x1e]={0};level[0x1c]=0xff;level[0x1d]=0x7f;
 e->b.save=(gh_core_save_view){level,sizeof(level)};
 tf_put(a+0x16c0,0);tf_put(a+0x1734,0);tf_put(a+0x16ec,0);
 tf_put(a+0x760,0);tf_put(a+0x618,0x41100000);a[0x1864]=1;
 gh_game_mt expected=random;uint32_t draw;
 TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
 /* The enclosing fixture disables both root-delta services. Exercise their
  * real enabled path for this call, then restore the original work word. */
 uint8_t *work_bytes=(uint8_t *)e->b.work;
 const uint32_t root_flags=word(work_bytes+0x5e4);
 tf_put(work_bytes+0x5e4,root_flags&~0x20000000u);
 const uint32_t scale=word(a+0x110);
 tf_put(a+0x110,0x7fc00000);
 status=gh_enemy_devil_wake_00212c08(&move);
 fprintf(stderr,"TRANSFORM_WAKE end-vector status%u pc%08X state%08X pending%u draw%08X mt%u/%u ends%u/%u sample%08X/%08X work5E4%08X\n",
  status,move.frontier,word(a+0x2f4),a[0x1864],draw,e->b.init->random.index,expected.index,
  a[0x436],completions,word(a+0x430),sampled,word((const uint8_t *)e->b.work+0x5e4));
 TM_CHECK(status&&move.frontier==0x14f928&&
  word(a+0x2f4)==((draw&1u)?0u:0x6b00u)&&!a[0x1864]&&
  a[0x436]==completions&&word(a+0x430)==sampled&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
 uint8_t rotation[12];memcpy(rotation,a+0x100,sizeof(rotation));
 tf_put(a+0x110,scale);
 const uint32_t used_rotation_delta=word(a+0x360);
 tf_put(a+0x360,0x7fc00000); /* Rereading the completed rotation must fail. */
 TM_CHECK(!gh_enemy_devil_wake_00212c08(&move)&&!memcmp(rotation,a+0x100,sizeof(rotation))&&
  a[0x436]==completions&&word(a+0x430)==sampled&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
 tf_put(a+0x360,used_rotation_delta);
 tf_put(work_bytes+0x5e4,root_flags);
 e->b.save=saved;
 /* Restore the outer fixture's native globals before testing its teardown. */
 e->b.init->random=random;
 puts("PASS own220 final-sample component: 1D0408 before draw, one MT at choice, 14F928 resume with no second sample or draw");
}
static gh_actor_motion_status transform_reaction_unused_selector(void *context,uint32_t *pc)
{(void)context;*pc=0x212c08;return GH_ACTOR_MOTION_UNSUPPORTED;}

/* Direct original268788 component on a genuinely constructed registered220.
 * Each fresh move is one invocation, not an injected room/replay frame. */
static void transform_timer_effect_component(gh_enemy_entry *e,const gh_enemy_actor_bindings *b,
 gh_enemy_devil_finish *finish,gh_actor_motion *motion,const gh_effect_create_bindings *effects)
{
 uint8_t *a=e->object.view.bytes;uint8_t saved[GH_EM202_BYTES];memcpy(saved,a,sizeof(saved));
 const gh_enemy_move_actor runtime={e,b,&finish->nodes,&finish->hitareas,motion,&finish->timers};
 const gh_game_mt random=e->b.init->random;
 const uint32_t original_flags=word(a+0x16d0);
 const struct {uint32_t timer,alpha,result;int active;} cases[]={
  {1,0x3f000000,0x3ecccccc,1}, /* toward-zero .5-.1 */
  {1,0x3d4ccccd,0,1},         /* positive timer lower clamp */
  {0,0x3f000000,0x3f199999,0}, /* toward-zero .5+.1 */
  {UINT32_MAX,0x3f733333,0x3f800000,0}, /* signed -1, upper clamp */
  {0x80000000u,0,0x3dcccccd,0} /* signed INT_MIN is not positive */
 };
 for(unsigned i=0;i<sizeof(cases)/sizeof(cases[0]);++i){
  memcpy(a,saved,sizeof(saved));tf_put(a+0x16ec,cases[i].timer);tf_put(a+0x16f0,cases[i].alpha);
  tf_put(a+0x16d0,cases[i].active?original_flags|0x800u:original_flags&~0x800u);
  uint8_t expected[GH_EM202_BYTES];memcpy(expected,a,sizeof(expected));tf_put(expected+0x16f0,cases[i].result);
  gh_enemy202_move move={.runtime=runtime,.impact_bindings=*effects};
  TM_CHECK(!gh_enemy_timer_effect_00268788(&move)&&!move.frontier&&
   !memcmp(expected,a,sizeof(expected))&&!memcmp(&random,&e->b.init->random,sizeof(random)));
  TM_CHECK(!gh_enemy_timer_effect_00268788(&move)&&!memcmp(expected,a,sizeof(expected))&&
   !memcmp(&random,&e->b.init->random,sizeof(random)));
 }
 /* The first actual create must pause on absent storage. Resuming this same
  * call with genuine storage must perform both effects despite the set bit. */
 memcpy(a,saved,sizeof(saved));tf_put(a+0x16ec,1);tf_put(a+0x16f0,0x3f000000);
 tf_put(a+0x16d0,original_flags&~0x800u);
 uint8_t expected_create[GH_EM202_BYTES];memcpy(expected_create,a,sizeof(expected_create));
 tf_put(expected_create+0x16d0,word(expected_create+0x16d0)|0x800u);
 tf_put(expected_create+0x16f0,0x3ecccccc);
 gh_enemy202_move create={.runtime=runtime,.impact_bindings=*effects};
 create.impact_bindings.storage.effects=NULL;
 uint8_t expected_pause[GH_EM202_BYTES];memcpy(expected_pause,a,sizeof(expected_pause));
 tf_put(expected_pause+0x16d0,word(expected_pause+0x16d0)|0x800u);
 TM_CHECK(gh_enemy_timer_effect_00268788(&create)!=GH_ACTOR_MOTION_OK&&
  !memcmp(expected_pause,a,sizeof(expected_pause))&&!memcmp(&random,&e->b.init->random,sizeof(random)));
 TM_CHECK(gh_enemy_timer_effect_00268788(&create)!=GH_ACTOR_MOTION_OK&&
  !memcmp(expected_pause,a,sizeof(expected_pause))&&!memcmp(&random,&e->b.init->random,sizeof(random)));
 create.impact_bindings=*effects;
 /* Original allocation exhaustion returns zero. Preserve the real authored
  * EST/tuple, fill only the allocator bitmap, and restore it afterwards. */
 uint8_t emitter_mask[32];memcpy(emitter_mask,effects->storage.emitters+0x26000,32);
 memset(effects->storage.emitters+0x26000,0xff,32);
 TM_CHECK(!gh_enemy_timer_effect_00268788(&create)&&!create.frontier&&
  !memcmp(expected_create,a,sizeof(expected_create))&&!memcmp(&random,&e->b.init->random,sizeof(random)));
 memcpy(effects->storage.emitters+0x26000,emitter_mask,32);
 uint8_t created[GH_EM202_BYTES];memcpy(created,a,sizeof(created));const gh_game_mt after_create=e->b.init->random;
 TM_CHECK(!gh_enemy_timer_effect_00268788(&create)&&!memcmp(created,a,sizeof(created))&&
  !memcmp(&after_create,&e->b.init->random,sizeof(after_create)));
 /* A new invocation with signed -1 performs the actual owner/type5 query;
  * exhaustion created no matching instance, so the release is a real no-op. */
 tf_put(a+0x16ec,UINT32_MAX);gh_enemy202_move release={.runtime=runtime,.impact_bindings=*effects};
 uint8_t expected_release[GH_EM202_BYTES];memcpy(expected_release,a,sizeof(expected_release));
 tf_put(expected_release+0x16d0,word(expected_release+0x16d0)&~0x800u);
 tf_put(expected_release+0x16f0,0x3effffff);
 TM_CHECK(!gh_enemy_timer_effect_00268788(&release)&&!release.frontier&&
  !memcmp(expected_release,a,sizeof(expected_release)));
 uint8_t released[GH_EM202_BYTES];memcpy(released,a,sizeof(released));const gh_game_mt after_release=e->b.init->random;
 TM_CHECK(!gh_enemy_timer_effect_00268788(&release)&&!memcmp(released,a,sizeof(released))&&
  !memcmp(&after_release,&e->b.init->random,sizeof(after_release)));
 /* Real nonempty CORE58 rows, separate invocation after the exhausted-pool
  * case, using the native emitter constructors and original bindings. */
 memcpy(a,saved,sizeof(saved));tf_put(a+0x16ec,1);tf_put(a+0x16f0,0x3f000000);
 tf_put(a+0x16d0,original_flags&~0x800u);
 /* Exercise both original config+48 modes and an explicitly zero scale. */
 uint8_t *work_flags=(uint8_t *)e->b.work+0x5e4;
 const uint32_t saved_work_flags=word(work_flags);
 const int alternate_config=e->request.flags!=0;
 tf_put(work_flags,(saved_work_flags&~0x40u)|(alternate_config?0x40u:0));
 if(alternate_config){tf_put(a+0x114,0);tf_put(expected_create+0x114,0);}
 uint8_t before_mask[32];memcpy(before_mask,effects->storage.emitters+0x26000,32);
 const gh_game_mt before_live=e->b.init->random;gh_game_mt expected_live=before_live;
 uint32_t seeds[2];for(unsigned i=0;i<2;++i)TM_CHECK(!gh_game_mt_next_0030f348(&expected_live,&seeds[i]));
 gh_enemy202_move live={.runtime=runtime,.impact_bindings=*effects};
 TM_CHECK(!gh_enemy_timer_effect_00268788(&live)&&!live.frontier&&
  !memcmp(expected_create,a,sizeof(expected_create))&&!memcmp(&expected_live,&e->b.init->random,sizeof(expected_live)));
 gh_effect_view est7,estf;TM_CHECK(!gh_effect_est_at_00306030(effects->storage.effects,0x58,7,&est7)&&
  !gh_effect_est_at_00306030(effects->storage.effects,0x58,0xf,&estf)&&word(est7.bytes+4)==2&&word(estf.bytes+4)==3);
 unsigned slots[5],count=0;uint32_t first_serial=0;
 for(unsigned slot=0;slot<256;++slot){
  const uint32_t mask=0x80000000u>>(slot&31);const unsigned off=(slot>>5)*4;
  if(!(word(effects->storage.emitters+0x26000+off)&mask)||(word(before_mask+off)&mask))continue;
  TM_CHECK(count<5);gh_effect_emitter_view v;TM_CHECK(!gh_effect_create_emitter_at(effects->storage.effects,slot,&v));
  const unsigned row=count<2?count:count-2;const uint8_t *source=(count<2?est7.bytes:estf.bytes)+16+row*0x2f0;
  if(!count)first_serial=v.serial;
  TM_CHECK(v.actor==&e->object.view&&v.selector==&e->object.view&&v.model==&e->initialize.model.model&&
   v.record.bytes==source&&v.record.size==0x2f0&&v.serial==first_serial+count&&v.initialized&&
   word(v.payload+0x110)==(count<2?5u:UINT32_MAX)&&
   word(v.payload+0x18c)==(count<2?0x00070058u:0x000f0058u)&&
   word(v.payload+0x1e0)==word(a+0x114)&&word(v.payload+0x1e8)==(alternate_config?2u:0u)&&
   v.payload[0x1ec]==0xff&&v.payload[0x1ef]==0xff&&
   word(v.payload+0x220)==(count<2?seeds[count]:(count==2?1u:count==3?2u:8u)));
  slots[count++]=slot;
 }
 TM_CHECK(count==5);
 tf_put(a+0x16ec,UINT32_MAX);
 gh_enemy202_move live_release={.runtime=runtime,.impact_bindings=*effects};
 live_release.impact_bindings.storage.actor_match=gh_effect_create_actor_match;
 live_release.impact_bindings.storage.context=effects->storage.effects;
 uint8_t live_actor[GH_EM202_BYTES];memcpy(live_actor,a,sizeof(live_actor));tf_put(live_actor+0x16d0,word(live_actor+0x16d0)&~0x800u);
 uint32_t serials[5];for(unsigned i=0;i<5;++i){gh_effect_emitter_view v;TM_CHECK(!gh_effect_create_emitter_at(effects->storage.effects,slots[i],&v));serials[i]=v.serial;}
 /* Keep the original302918 refusal for a genuinely lost native owner.
  * A valid issued pressure emitter now follows the real stop request. */
 gh_actor_model *native_identity=e->initialize.model.model.native_identity;
 e->initialize.model.model.native_identity=NULL;
 TM_CHECK(gh_enemy_timer_effect_00268788(&live_release)==GH_ACTOR_MOTION_UNSUPPORTED&&
  live_release.frontier==0x302918&&!memcmp(live_actor,a,sizeof(live_actor))&&
  !memcmp(&expected_live,&e->b.init->random,sizeof(expected_live)));
 TM_CHECK(gh_enemy_timer_effect_00268788(&live_release)==GH_ACTOR_MOTION_UNSUPPORTED&&
  live_release.frontier==0x302918&&!memcmp(live_actor,a,sizeof(live_actor))&&
  !memcmp(&expected_live,&e->b.init->random,sizeof(expected_live)));
 e->initialize.model.model.native_identity=native_identity;tf_put(live_actor+0x16f0,0x3effffff);
 TM_CHECK(!gh_enemy_timer_effect_00268788(&live_release)&&!live_release.frontier&&
  !memcmp(live_actor,a,sizeof(live_actor))&&!memcmp(&expected_live,&e->b.init->random,sizeof(expected_live)));
 TM_CHECK(!gh_enemy_timer_effect_00268788(&live_release)&&!memcmp(live_actor,a,sizeof(live_actor))&&
  !memcmp(&expected_live,&e->b.init->random,sizeof(expected_live)));
 for(unsigned i=0;i<5;++i){gh_effect_emitter_view v;TM_CHECK(!gh_effect_create_emitter_at(effects->storage.effects,slots[i],&v)&&v.serial==serials[i]&&
   !!(word(v.payload+0x114)&0x40000000u)==(i<2));}
 tf_put(work_flags,saved_work_flags);memcpy(a,saved,sizeof(saved));e->b.init->random=random;
 printf("PASS registered220 original268788 signed timer/800/fade clamps, whole actor+MT, full-pool original0/empty release; actual 58:07/0F five emitters serial %u..%u, two global draws, lost-owner302918/retry then real mode5 release\n",first_serial,serials[4]);
}


#include "registered_transform_idle_fixture.inc"
#include "registered_transform_chase_fixture.inc"
#include "registered_transform_attack_fixture.inc"
#include "registered_transform_scenery_fixture.inc"
#include "registered_transform_grab_fixture.inc"
#include "registered_transform_counter_fixture.inc"
#include "registered_transform_sixc_fixture.inc"
#include "registered_transform_take7_fixture.inc"
#include "registered_transform_shockwave_fixture.inc"
#include "registered_transform_normal_combo_fixture.inc"
#include "registered_transform_give7_fixture.inc"

typedef struct {const gh_enemy_entry *entry;unsigned attempts;const gh_motion_sound_request *pending;int16_t program;} transform_end_probe;
static gh_actor_motion_status transform_end_refuse(void *opaque,const gh_motion_sound_request *r,
 uint32_t *handle,uint32_t *pc)
{
 transform_end_probe *p=opaque;TM_CHECK(r->actor==&p->entry->object.view&&r->model==&p->entry->initialize.model.model);
 if(!p->attempts)p->pending=r;else TM_CHECK(p->pending==r);
 ++p->attempts;p->program=r->program;*handle=0;*pc=0x2cba48;
 return GH_ACTOR_MOTION_CALLEE; /* No SEQ/8C sound is fabricated or acknowledged. */
}

static void transform_reaction_diagnostic(const gh_enemy202_move *s,const gh_actor_motion *m,
 const gh_enemy_entry *e)
{
 const gh_actor_motion_call *c=&s->substate67_motion;
 fprintf(stderr,"TRANSFORM_0E01_BIND row%04X motion%zX sequence%zX same_owner%d blend%u release%u complete%u mt%u\n",
  s->reaction_resource_offset,c->motion_offset,c->candidate_offset,c->current==m,c->blend_frames,
  c->release_previous,c->complete,e->b.init->random.index);
}

/* Marked component entry at the real SELECT_AI stage8. Uses the completed
 * actual flags02000000 child; no replay state or RNG is injected. */
static void transform_reaction_component(gh_enemy_devil_entry *call,gh_actor_motion *motion,
 gh_enemy_devil_finish *finish,const gh_enemy_actor_bindings *b)
{
 gh_enemy_entry *e=&call->entry;if(!e->request.flags)return;
 const int alt=e->request.flags==0x01000000u;
 const unsigned wait=alt?0x1cf0:0x1ce8,exit_row=alt?0x1d48:0x1d40;
 uint8_t *a=e->object.view.bytes;
 TM_CHECK(word(a+0x1644)==e->request.flags&&word(a+0x2f4)==0x0e01u&&
  gh_enemy_entry_is_registered_transform(e)&&motion->b.model==&e->initialize.model.model&&
  death_half(a+0x3ac)==(alt?8:0x208));
 float component_rate=*b->canonical_rate;gh_enemy_actor_bindings component_bindings=*b;component_bindings.canonical_rate=&component_rate;
 const gh_enemy_move_actor runtime={e,&component_bindings,&finish->nodes,&finish->hitareas,motion,&finish->timers};
 _Alignas(16) uint8_t player_bytes[0x640]={0};
 gh_title_player_view player={.bytes=player_bytes,.size=sizeof(player_bytes),.alias_f0=player_bytes+0xf0};
 memcpy(player.alias_f0,e->object.view.alias_f0,16);
 uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));
 const gh_game_mt random=e->b.init->random;
 const gh_object_view resource=e->resource;const gh_enemy_request request=e->request;
 /* Source and flag failures must leave the genuine clip and complete MT intact. */
 for(unsigned bad=0;bad<3;++bad){
  if(bad==0)e->resource.source.generation++;
  if(bad==1){e->request.flags=0;tf_put(a+0x1644,0);}
  gh_actor_model *saved_model=motion->b.model;
  gh_actor_model foreign=*saved_model;if(bad==2)motion->b.model=&foreign;
  gh_enemy202_move move={.stage=8,.devil_selector=transform_reaction_unused_selector};
  uint8_t rejected[GH_EM202_BYTES];memcpy(rejected,a,sizeof(rejected));
  const gh_actor_motion pending=*motion;
  TM_CHECK(gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
   !memcmp(rejected,a,sizeof(rejected))&&!memcmp(&pending,motion,sizeof(pending))&&
   !memcmp(&random,&e->b.init->random,sizeof(random)));
  e->resource=resource;e->request=request;motion->b.model=saved_model;memcpy(a,before,sizeof(before));
 }
 const uint32_t root_flags=word((uint8_t*)e->b.work+0x5e4);
 tf_put((uint8_t*)e->b.work+0x5e4,root_flags&~0x20000000u);
 /* Two independent source-level component vectors exercise the original
  * odd one-draw timer5 and even second-draw %90+30 branches. */
 for(unsigned parity=0;parity<2;++parity){
  tf_put(a+0x2f4,0x0e01u);
  gh_game_mt expected;uint32_t first=0,second=0;unsigned seed=0;
  do{gh_game_mt_seed_0030f2b0(&expected,seed++);TM_CHECK(!gh_game_mt_next_0030f348(&expected,&first));}while((first&1u)!=parity&&seed<1000);
  TM_CHECK(seed<1000);if(!parity)TM_CHECK(!gh_game_mt_next_0030f348(&expected,&second));
  gh_game_mt_seed_0030f2b0(&e->b.init->random,seed-1);
  /* The second vector follows a real rebind/release of the first, rather
   * than restoring a copied motion cursor over live ownership. */
  const uint32_t nan_rate=0x7fc00000u;memcpy(&component_rate,&nan_rate,4);
  gh_enemy202_move move={.stage=8,.devil_selector=transform_reaction_unused_selector};
  gh_actor_motion_status status=gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
  fprintf(stderr,"TRANSFORM_0E01 parity%u status%u pc%08X dispatch%08X callee%08X sample%08X timer%08X\n",
   parity,status,move.frontier,move.dispatch_pc,move.pending_ai_pc,word(a+0x430),word(a+0x5f0));
  transform_reaction_diagnostic(&move,motion,e);
  const uint32_t timer_bits=parity?5u:second%90u+30u; /* signed timerA, original integer decrement */
  TM_CHECK(status&&move.frontier==0x157c18&&move.dispatch_pc==0x24c0f0&&move.pending_ai_pc==0x257e90&&
   a[0x2f6]==1&&motion->motion.offset==word(resource.bytes+wait)&&
   motion->sequence_offset==word(resource.bytes+wait+4)&&motion->original_call.blend_frames==3&&
   motion->original_call.release_previous==1&&word(a+0x5f0)==timer_bits&&
   !memcmp(&expected,&e->b.init->random,sizeof(expected)));
  const uint32_t sampled=word(a+0x430);
  /* The caller captured the resource generation before this suspended
   * sample. A changed witness must not re-enter sample/root work. */
  uint8_t paused_actor[GH_EM202_BYTES];memcpy(paused_actor,a,sizeof(paused_actor));
  const gh_actor_motion paused_motion=*motion;
  const gh_object_source_witness captured=move.wait_resource;TM_CHECK(captured.owner);
  ++move.wait_resource.generation;
  TM_CHECK(gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
   !memcmp(paused_actor,a,sizeof(paused_actor))&&!memcmp(&paused_motion,motion,sizeof(paused_motion))&&
   !memcmp(&expected,&e->b.init->random,sizeof(expected)));
  move.wait_resource=captured;
  component_rate=*b->canonical_rate;
  /* Parent publication is no longer needed by a live own-resource child. */
  gh_enemy_entry *component_parent=(gh_enemy_entry *)call->parent;
  const uint8_t parent_published=component_parent->published;component_parent->published=0;
  a[0x1866]=0x39;tf_put(a+0x5b4,1);
  const uint32_t counter_timer=word(a+0x5b8),fade_before=word(a+0x1704);
  status=gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
  component_parent->published=parent_published;
  fprintf(stderr,"TRANSFORM_0E01_AFTER_RATE parity%u status%u pc%08X returned%u sample%08X->%08X timer%u\n",parity,status,move.frontier,move.original_returned,sampled,word(a+0x430),word(a+0x5f0));
  /* The test has no active camera. This stop follows the reaction fade. */
  TM_CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x26ef60&&move.substate67_stage==8&&
   word(a+0x1704)!=fade_before&&a[0x1866]==0x39&&word(a+0x5b4)==1&&word(a+0x5b8)==counter_timer&&
   word(a+0x430)==0x3f800000&&word(a+0x5f0)==timer_bits-1&&a[0x2f6]==1&&
   !memcmp(&expected,&e->b.init->random,sizeof(expected)));
  const uint32_t fade_after=word(a+0x1704);
  TM_CHECK(gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&
   move.frontier==0x26ef60&&word(a+0x1704)==fade_after&&word(a+0x430)==0x3f800000&&
   word(a+0x5f0)==timer_bits-1&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
  /* Resume this same own-resource extra actor with a genuinely constructed
   * active camera. Keep its authored SEQ0208 and original bodyfinish chain;
   * the missing-camera rejection above must not conceal later NULL legacy
   * actor access. This component does not acknowledge any sound/effect. */
  gh_game_pl_camera camera={0};
  gh_game_camera *saved_camera=e->b.init->active_camera;
  TM_CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&e->b.init->camera,
   GH_CAMERA_NATIVE_BINARY32_REFERENCE));
  e->b.init->active_camera=&e->b.init->camera;
  float eye[4];memcpy(eye,e->object.view.alias_f0,16);eye[1]+=4;eye[3]=1;
  float target[4];memcpy(target,eye,sizeof(target));target[2]+=3;
  memcpy(camera.fields+0x210,eye,sizeof(eye));memcpy(camera.fields+0x200,target,sizeof(target));
  gh_object_opacity_environment opacity={e->b.init,&camera,&player,1};
  TM_CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
  TM_CHECK(!move.enemy&&death_half(a+0x3ac)==(alt?8:0x208));
  /* Missing scene data is a resumable original ground-query failure,
   * not a reason to skip bodyfinish or access a legacy actor wrapper. */
  component_bindings.actors=NULL;
  status=gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
  TM_CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x131e10&&
   move.substate67_stage==11&&!move.death_ground_cursor&&!move.original_returned&&
   word(a+0x1704)==fade_after&&word(a+0x430)==0x3f800000&&
   word(a+0x5f0)==timer_bits-1&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
  component_bindings.actors=b->actors;
  /* The first camera query already succeeded. Now fail the distinct
   * post-ground 209B38 query, after both ground rays and 275668. */
  tf_put(a+0x1758,0x3e000000u); /* Nonzero pose history makes a repeated adjustment observable. */
  move.opacity=NULL;
  status=gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
  TM_CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x26ef60&&
   move.substate67_stage==13&&move.death_ground_cursor==2&&!move.original_returned);
  const gh_actor_part *ground_root=NULL;
  TM_CHECK(!gh_actor_model_part_at(&e->initialize.model.model,0,&ground_root)&&ground_root->alias_d0);
  uint8_t ground_position[16];memcpy(ground_position,ground_root->alias_d0,16);
  const uint32_t ground_history=word(a+0x1758);
  TM_CHECK(ground_history&&ground_history!=0x3e000000u);
  TM_CHECK(gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&
   move.frontier==0x26ef60&&move.substate67_stage==13&&move.death_ground_cursor==2&&
   !memcmp(ground_position,ground_root->alias_d0,16)&&word(a+0x1758)==ground_history&&
   word(a+0x430)==0x3f800000&&word(a+0x5f0)==timer_bits-1&&
   !memcmp(&expected,&e->b.init->random,sizeof(expected)));
  tf_put(a+0x16f0,0x3f000000u);
  TM_CHECK((int32_t)word(a+0x16ec)<=0&&!(word(a+0x16d0)&0x800u));
  TM_CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
  status=gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
  e->b.init->active_camera=saved_camera;
  TM_CHECK(status==GH_ACTOR_MOTION_OK&&!move.frontier&&move.original_returned&&
   move.substate67_stage==32&&move.death_ground_cursor==2&&!move.enemy&&word(a+0x16f0)==0x3f199999u&&
   word(a+0x1704)==fade_after&&word(a+0x430)==0x3f800000&&
   word(a+0x5f0)==timer_bits-1&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
  puts("PASS own220 SEQ0208 bodyfinish: scene/second-camera retries preserve ground/sample/timer/MT; original lowbyte1 camera true -> complete");
  if(!parity){
   /* Explicit post-ground component vectors on the registered own220 model.
    * Unlike the real 0E01 path above, lowbyte0 permits camera culling. These
    * are original 209B38 branch parameters, not a replayed actor decision. */
   const uint32_t saved_state=word(a+0x2f4),saved_flags=word(a+0x16d0);
   const uint8_t saved_fade=a[0x1868];uint8_t saved_previous[12];memcpy(saved_previous,a+0x490,12);
   tf_put(a+0x2f4,0x00010e00u);tf_put(a+0x16d0,saved_flags&~0x8000u);
   memcpy(eye,e->object.view.alias_f0,16);eye[2]+=200;eye[3]=1;
   memcpy(target,eye,sizeof(target));target[2]+=3;
   memcpy(camera.fields+0x210,eye,sizeof(eye));memcpy(camera.fields+0x200,target,sizeof(target));
   e->b.init->active_camera=&e->b.init->camera;
   for(unsigned fade=0;fade<2;++fade){
    memcpy(a+0x490,e->object.view.alias_f0,12);
    a[0x1868]=(uint8_t)fade;
    gh_enemy202_move culled={.stage=8,.state1_phase=14,.substate67_stage=12,
     .dispatch_pc=0x24c0f0,.pending_ai_pc=0x257e90,.wait_resource=e->resource.source,
     .devil_selector=transform_reaction_unused_selector};
    TM_CHECK(!gh_enemy202_move_bind_opacity(&culled,&opacity));
    const gh_game_mt branch_random=e->b.init->random;
    const uint32_t branch_sample=word(a+0x430),branch_timer=word(a+0x5f0);
    if(!fade)component_bindings.actors=NULL;
    status=gh_enemy_devil_move_00208be0(&culled,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
    if(!fade){
     /* 152A20 clears its cursor on success. Its actual scene-table
      * refusal distinguishes a call from a skipped pose. */
     fprintf(stderr,"POST_GROUND_IK status=%u frontier=%08X stage=%u\n",status,culled.frontier,culled.substate67_stage);
     TM_CHECK(status==GH_ACTOR_MOTION_ARGUMENT&&culled.frontier==0x152a20&&culled.substate67_stage==15);
     component_bindings.actors=b->actors;
     status=gh_enemy_devil_move_00208be0(&culled,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
    }
    TM_CHECK(!status&&!culled.frontier&&culled.original_returned&&culled.substate67_stage==32&&
     (fade?(!culled.post_finish.model&&!culled.post_finish.stage):
      (culled.post_finish.model==&e->initialize.model.model&&culled.post_finish.stage==5))&&
     word(a+0x430)==branch_sample&&word(a+0x5f0)==branch_timer&&
     !memcmp(&branch_random,&e->b.init->random,sizeof(branch_random)));
   }
   tf_put(a+0x2f4,saved_state);memcpy(a+0x490,saved_previous,12);
   /* 209A78 is the alternate path. After its camera succeeds, a pose
    * retry must not request another camera at 209B38. */
   tf_put(a+0x16d0,saved_flags|0x8000u);a[0x1868]=1;
   const uint32_t pose_history=word(a+0x1758);
   tf_put(a+0x1758,0x7fc00000u);tf_put(a+0x16f0,0x3f000000u);
   gh_enemy202_move prechecked={.stage=8,.state1_phase=14,.substate67_stage=10,
    .dispatch_pc=0x24c0f0,.pending_ai_pc=0x257e90,.wait_resource=e->resource.source,
    .devil_selector=transform_reaction_unused_selector};
   TM_CHECK(!gh_enemy202_move_bind_opacity(&prechecked,&opacity));
   TM_CHECK(gh_enemy_devil_move_00208be0(&prechecked,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&
    prechecked.frontier==0x27571c&&prechecked.substate67_stage==12);
   tf_put(a+0x1758,pose_history);prechecked.opacity=NULL;
   TM_CHECK(!gh_enemy_devil_move_00208be0(&prechecked,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
    prechecked.original_returned&&prechecked.post_finish.stage==5&&word(a+0x16f0)==0x3f000000u);
   tf_put(a+0x16d0,saved_flags);a[0x1868]=saved_fade;e->b.init->active_camera=saved_camera;
   puts("PASS own220 post-ground camera-false component:1868 nonzero skips model/IK; zero retains model/IK, MT/sample/timer unchanged");
  }
 }
 /* Signed timerA continuation: a negative original int is expired,
  * sampled once and transitions to step2 without any timer or MT draw. */
 tf_put(a+0x2f4,0x00010e01u);tf_put(a+0x5f0,UINT32_MAX);
 const gh_game_mt before_negative=e->b.init->random;
 gh_enemy202_move negative_timer={.stage=8,.devil_selector=transform_reaction_unused_selector};
 gh_actor_motion_status negative_status=gh_enemy_devil_move_00208be0(&negative_timer,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
 if(negative_status)fprintf(stderr,"TRANSFORM_0E01_NEGATIVE_TIMER status%u pc%08X step%u timer%08X\n",negative_status,negative_timer.frontier,a[0x2f6],word(a+0x5f0));
 TM_CHECK(a[0x2f6]==2&&word(a+0x5f0)==UINT32_MAX&&
  !memcmp(&before_negative,&e->b.init->random,sizeof(before_negative)));
 /* Separate, explicitly last-authored-sample component vector. First
  * bind the actual step2 row while canonical rate rejects sampling; only
  * then choose its last authored sample to isolate the terminal branch. */
 tf_put(a+0x2f4,0x00020e01u);tf_put(a+0x17cc,0x3f800000u);
 const gh_motion_sound_consumer saved_sound=motion->b.sound;
 void *saved_sound_context=motion->b.sound_context;
 transform_end_probe ending={.entry=e};motion->b.sound=transform_end_refuse;motion->b.sound_context=&ending;
 gh_enemy202_move ending_move={.stage=8,.devil_selector=transform_reaction_unused_selector};
 const gh_game_mt before_ending=e->b.init->random;
 const uint32_t reject_rate=0x7fc00000u;memcpy(&component_rate,&reject_rate,4);
 gh_actor_motion_status ending_status=gh_enemy_devil_move_00208be0(&ending_move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
 transform_reaction_diagnostic(&ending_move,motion,e);
 TM_CHECK(ending_status&&ending_move.frontier==0x157c18&&a[0x2f6]==3&&
   motion->motion.offset==word(resource.bytes+exit_row)&&motion->sequence_offset==word(resource.bytes+exit_row+4)&&
   motion->original_call.blend_frames==3&&motion->original_call.release_previous==1&&!ending.attempts&&
   !memcmp(&before_ending,&e->b.init->random,sizeof(before_ending)));
 const float last_authored=(float)(motion->motion.frames-1);memcpy(a+0x430,&last_authored,4);
 component_rate=*b->canonical_rate;
 ending_status=gh_enemy_devil_move_00208be0(&ending_move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
 fprintf(stderr,"TRANSFORM_0E01_END_COMPONENT status%u pc%08X program%04X sample%08X ends%u\n",ending_status,ending_move.frontier,(unsigned)(uint16_t)ending.program,word(a+0x430),a[0x436]);
 TM_CHECK(ending_status==GH_ACTOR_MOTION_CALLEE&&ending_move.frontier==0x2cba48&&ending.attempts==1);
 const uint32_t ending_sample=word(a+0x430),ending_timer=word(a+0x5f0);
 const uint8_t ending_ends=a[0x436];const gh_game_mt paused_random=e->b.init->random;
 TM_CHECK(gh_enemy_devil_move_00208be0(&ending_move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)==GH_ACTOR_MOTION_CALLEE&&
  ending_move.frontier==0x2cba48&&ending.attempts==2&&word(a+0x430)==ending_sample&&
  word(a+0x5f0)==ending_timer&&a[0x436]==ending_ends&&
  !memcmp(&paused_random,&e->b.init->random,sizeof(paused_random)));
 TM_CHECK(ending.program==0x8c&&ending_ends==1&&word(a+0x2f4)==0x00030e01u);
 puts("PASS own220 final-sample vector: positive17CC CORE8C refusal retried without resampling or redrawing");
 motion->b.sound=saved_sound;motion->b.sound_context=saved_sound_context;
 tf_put((uint8_t*)e->b.work+0x5e4,root_flags);
 e->b.init->random=random;
 /* Preserve the completed current clip for the caller's real release. */
 puts("PASS own220 wait and exit rows through 0E01, odd/even original draws, same-frame timer, sample-rate retry no redraw, stale/flags/holder rejects and parent-publication-independent own resource");
}

static void transform_motion_hook(gh_enemy_devil_entry*call,gh_enemy_entry_tail*tail,void*opaque)
{
 transform_motion_probe*p=opaque;const gh_enemy_actor_bindings*b=p->b;p->call=call;p->pending=NULL;p->core_calls=p->seq_refusals=0;
 gh_enemy_entry*e=&call->entry;uint8_t*a=e->object.view.bytes;
 TM_CHECK(gh_enemy_devil_continue_002022d0(tail,call,b->cockpit)==GH_ACTOR_MODEL_UNSUPPORTED&&tail->stage==3&&tail->frontier==0x202b88);
 const gh_game_mt random=e->b.init->random;const uint32_t before_status=word(a+0x16d4);
 gh_enemy_devil_initialize init={0};init.tail=*tail;
 gh_enemy_devil_bindings binding={.cockpit=b->cockpit,.solids=b->solids,.ik=b->ik,.sound=transform_motion_cue,.sound_context=p,.rate=*b->canonical_rate};
 gh_actor_motion_status status=gh_enemy_devil_initialize_0028ebf0(&init,call,&binding);
 TM_CHECK(status==GH_ACTOR_MOTION_CALLEE&&init.frontier==0x2cba48&&init.stage==2&&p->core_calls==1&&
  word(a+0x16d4)==(before_status|0x100000)&&word(a+0x54c)==0x40a00000&&!init.motion.motion.bound&&!memcmp(&random,&e->b.init->random,sizeof(random)));
 fprintf(stderr,"TRANSFORM_COMMON flags%08X status%08X->%08X fullMTunchanged CORE05refused-before-solid-opacity\n",e->request.flags,before_status,word(a+0x16d4));
 const int street=e->request.dependency_kind==0x221;
 const uint8_t saved_app=e->request.appearance;const gh_enemy_request request=e->request;const gh_object_view resource=e->resource;const uint8_t published=e->published;const uint32_t occurrence=e->initialize.model.occurrence;const gh_enemy_devil_entry*owner=e->transform_owner;
 uint8_t saved[GH_EM202_BYTES],after[GH_EM202_BYTES];memcpy(saved,a,sizeof(saved));
 gh_enemy_devil_motion_selection selected={0};uint32_t pc=0;
 TM_CHECK(!gh_enemy_devil_initial_motion_select_00204400(e,&selected,&pc)&&!pc&&selected.row==(request.flags==0x01000000u?0x1cf0u:request.flags?0x1ce8u:0x1bc0u)&&!memcmp(saved,a,sizeof(saved)));
 for(unsigned test=0;test<10;++test){
  if(test==0)e->published=0;if(test==1)e->resource.bytes++;
  if(test==2)e->resource.source.generation++;if(test==3)e->resource.file_extent=0;
  if(test==4)e->request.dependency_kind^=1;if(test==5)e->initialize.model.occurrence^=1;
  if(test==6){e->request.flags^=0x1000000;memcpy(a+0x1644,&e->request.flags,4);}
  if(test==7){e->request.appearance=0x1e;a[0x1650]=0x1e;}
  if(test==8)e->request.flags^=1;if(test==9)e->transform_owner=NULL;
  memcpy(after,a,sizeof(after));TM_CHECK(gh_enemy_devil_initial_motion_select_00204400(e,&selected,&pc)&&!memcmp(after,a,sizeof(after))&&!memcmp(&random,&e->b.init->random,sizeof(random)));
  e->resource=resource;e->request=request;e->published=published;e->initialize.model.occurrence=occurrence;e->transform_owner=owner;memcpy(a,saved,sizeof(saved));
 }
 /* Captured invocation parameters do not drift while the real consumer is paused. */
 const uint32_t flags=word(a+0x1644);memcpy(a+0x1644,&(uint32_t){flags^0x2000000},4);
 TM_CHECK(gh_enemy_devil_initialize_0028ebf0(&init,call,&binding)==GH_ACTOR_MOTION_BUSY&&p->core_calls==1);memcpy(a+0x1644,&flags,4);
 status=gh_enemy_devil_initialize_0028ebf0(&init,call,&binding);
 fprintf(stderr,"TRANSFORM_INITIAL flags%08X status%u pc%08X row%04zX state%08X SEQ%04X sample%08X coreAckUnitOnly%u SEQrefusals%u\n",flags,status,init.frontier,init.selected.row,word(a+0x2f4),death_half(a+0x3ac),word(a+0x430),p->core_calls,p->seq_refusals);
 TM_CHECK(init.selected.row==(flags==0x01000000u?0x1cf0u:flags?0x1ce8u:0x1bc0u)&&init.motion.motion_offset==word(resource.bytes+init.selected.row)&&init.motion.sequence_offset==word(resource.bytes+init.selected.row+4)&&
  init.motion.motion.bound&&init.motion.motion.complete&&init.motion.motion.sequence_valid&&word(a+0x2f4)==(flags?0x00000e01u:0x00000400u)&&
  word(a+0x54c)==0x41700000&&!word(a+0x24c)&&word(a+0x1704)==0x3f800000&&(word(a+0x250)&0x10)&&p->core_calls==2&&!memcmp(&random,&e->b.init->random,sizeof(random)));
 TM_CHECK((status==GH_ACTOR_MOTION_UNSUPPORTED&&init.frontier==0x152a20&&init.motion.stage==4)||init.frontier==0x2cba48);
 if(init.frontier==0x152a20){
  TM_CHECK((death_half(a+0x3ac)&0x200u)==(flags==0x02000000u?0x200u:0));
  TM_CHECK(gh_enemy_devil_initialize_0028ebf0(&init,call,&binding)==GH_ACTOR_MOTION_UNSUPPORTED&&init.frontier==0x152a20&&p->core_calls==2);
  gh_enemy_devil_pose pose={0};
  gh_motion_solve_bindings solve={.model=&e->initialize.model.model,.work=e->b.work,
   .actors=b->actors,.ray=b->ray,.context=b->ray_context,.ik_globals=b->ik,.atan_coeff=b->atan_coeff};
  const unsigned units=b->solids->unit_count;
  const gh_game_mt before_pose=e->b.init->random;
  status=gh_enemy_devil_pose_00152a20(&pose,&init,&solve,b->default_heap);
  fprintf(stderr,"TRANSFORM_SHARED_POSE flags%08X status%u pc%08X pose%u shadow%u solid%u\n",flags,status,pose.frontier,pose.pose.stage,pose.shadow.stage,pose.solids.stage);
  TM_CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&pose.frontier==0x306528&&
   pose.pose.stage==3&&pose.shadow.stage==1&&pose.solids.stage==5&&
   pose.shadow.shadow.packets[0]==a+0x780&&pose.shadow.shadow.packets[1]==a+0xed0&&
   pose.shadow.shadow.pattern_original==0x3c3f68&&pose.solids.unit&&pose.solids.sphere&&
   pose.solids.unit->object==&e->object.view&&b->solids->unit_count==units+1&&
   a[0x1868]==1&&a[0x614]==1&&a[0x531]==5&&word(a+0x16cc)==0x3ecccccd&&
   !word(a+0x16f0)&&!memcmp(&before_pose,&e->b.init->random,sizeof(before_pose)));
  memcpy(saved,a,sizeof(saved));
  for(unsigned test=0;test<6;++test){
   if(test==0)e->published=0;if(test==1)e->resource.bytes++;
   if(test==2)e->resource.source.generation++;if(test==3)e->resource.file_extent=0;
   if(test==4)e->request.dependency_kind^=1;if(test==5)e->transform_owner=NULL;
   gh_enemy_shadow bad_shadow={0};gh_enemy_solids bad_solids={0};
   TM_CHECK(gh_enemy_shadow_initialize_00204b10(&bad_shadow,&pose.pose)==GH_ACTOR_MOTION_ARGUMENT&&!bad_shadow.stage&&
    gh_enemy_solids_initialize_00204b4c(&bad_solids,&pose.shadow,b->solids,b->default_heap)==GH_ACTOR_MOTION_ARGUMENT&&!bad_solids.stage&&
    !memcmp(saved,a,sizeof(saved))&&b->solids->unit_count==units+1&&!memcmp(&before_pose,&e->b.init->random,sizeof(before_pose)));
   e->resource=resource;e->request=request;e->published=published;e->transform_owner=owner;
  }
  const uint16_t room=e->b.work->room;
  static const uint16_t rooms[]={0x100,0x102,0x104};
  for(unsigned i=0;!street&&i<3;++i){
   e->b.work->room=rooms[i];gh_enemy_shadow shared={0};
   TM_CHECK(gh_enemy_shadow_initialize_00204b10(&shared,&pose.pose)==GH_ACTOR_MOTION_UNSUPPORTED&&shared.stage==1&&shared.frontier==0x204b4c&&
    gh_enemy_devil_pose_00152a20(&pose,&init,&solve,b->default_heap)==GH_ACTOR_MOTION_UNSUPPORTED&&pose.frontier==0x306528&&
    !memcmp(saved,a,sizeof(saved))&&b->solids->unit_count==units+1&&!memcmp(&before_pose,&e->b.init->random,sizeof(before_pose)));
  }
  e->b.work->room=room;
  size_t core_n,room_n;uint8_t*core=load(p->disc,"etc/core.dat",&core_n),*room_data=load(p->disc,street?"st1/r101.dat":"st1/r102.dat",&room_n);
  gh_bundle room_bundle;TM_CHECK(!gh_bundle_open(room_data,room_n,&room_bundle));
  gh_game_effects*fx=calloc(1,sizeof(*fx));uint8_t*esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);
  TM_CHECK(fx&&esp&&emitters&&!gh_game_effects_initialize_00305a68(fx,esp,0x100180,emitters,0x26060,core,core_n,&room_bundle));
  gh_effect_create_bindings effect={.storage={.effects=fx,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26060},
   .work=e->b.work,.random=&e->b.init->random,.model=&e->initialize.model.model,.atan_coeff=b->atan_coeff};
  TM_CHECK(gh_enemy_devil_spawn_effect_00306528(&pose,&effect)==GH_ACTOR_MOTION_UNSUPPORTED&&pose.frontier==0x14b730&&
   pose.spawn_effect.complete&&pose.solids.stage==4&&!a[0x1868]&&word(a+0x16f0)==0x3f800000);
  gh_enemy_devil_finish finish={0};int original=0;uint32_t draw=0;
  const gh_game_mt before_finish=e->b.init->random;memcpy(saved,a,sizeof(saved));
  for(unsigned test=0;test<6;++test){
   if(test==0)e->published=0;if(test==1)e->resource.bytes++;
   if(test==2)e->resource.source.generation++;if(test==3)e->resource.file_extent=0;
   if(test==4)e->request.dependency_kind^=1;if(test==5)e->transform_owner=NULL;
   gh_enemy_devil_finish refused={0};int result=9;
   TM_CHECK(gh_enemy_devil_finish_002055b8(&refused,&pose,b->node_names,&b->shapes,&result)==GH_ACTOR_MOTION_ARGUMENT&&
    !result&&!refused.stage&&!refused.pose&&!memcmp(saved,a,sizeof(saved))&&!memcmp(&before_finish,&e->b.init->random,sizeof(before_finish)));
   e->resource=resource;e->request=request;e->published=published;e->transform_owner=owner;
  }
  gh_game_mt expected=e->b.init->random;for(unsigned i=0;i<4;++i)TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  status=gh_enemy_devil_finish_002055b8(&finish,&pose,b->node_names,&b->shapes,&original);
  fprintf(stderr,"TRANSFORM_SHARED_FINISH flags%08X status%u pc%08X stage%u return%d\n",flags,status,finish.frontier,finish.stage,original);
  /* 42F5B0 selects 206B3C/206B4C/206B5C at rank one regardless of room. */
  const uint32_t factor = word(a+0x564) == 0x221 ? 0x3fa00000u :
                          word(a+0x564) == 0x222 ? 0x3fc00000u : 0x3f800000u;
  TM_CHECK(!status&&original&&finish.final.complete&&finish.hitareas.stage==4&&finish.behavior.stage==2&&
   a[0x17b9]==3&&a[0x17b8]==1&&!a[0x17ba]&&a[0x17bd]==1&&a[0x17bb]==1&&!a[0x17bc]&&
   word(a+0x76c)==factor&&word(a+0x560)==0xffff&&a[0x17bf]==draw%3&&
   !memcmp(&expected,&e->b.init->random,sizeof(expected)));
  for(unsigned i=0;i<6;++i)TM_CHECK(finish.hitareas.created[i]&&!finish.hitareas.units[i].fallback);
  memcpy(saved,a,sizeof(saved));
  for(unsigned test=0;test<6;++test){
   if(test==0)e->published=0;if(test==1)e->resource.bytes++;
   if(test==2)e->resource.source.generation++;if(test==3)e->resource.file_extent=0;
   if(test==4)e->request.dependency_kind^=1;if(test==5)e->transform_owner=NULL;
   gh_enemy_behavior behavior={0};gh_enemy_hitareas hitareas={0};gh_enemy_finalize final={0};int result=9;
   TM_CHECK(gh_enemy_behavior_initialize_002064fc(&behavior,&finish.timers)==GH_ACTOR_MOTION_ARGUMENT&&!behavior.stage&&
    gh_enemy_hitareas_initialize_00207018(&hitareas,&finish.behavior,&b->shapes)==GH_ACTOR_MOTION_ARGUMENT&&!hitareas.stage&&
    gh_enemy_finalize_00207d40(&final,&finish.hitareas,&result)==GH_ACTOR_MOTION_ARGUMENT&&!result&&!final.stage&&
    !memcmp(saved,a,sizeof(saved))&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
   e->resource=resource;e->request=request;e->published=published;e->transform_owner=owner;
  }
  TM_CHECK(!gh_enemy_devil_finish_002055b8(&finish,&pose,b->node_names,&b->shapes,&original)&&original&&
   !memcmp(saved,a,sizeof(saved))&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
  if(street){
   static const unsigned parts[]={4,4,10,10,8,16,16,14};
   for(unsigned i=0;i<8;i++){
    gh_effect_emitter_view emit={0};
    TM_CHECK(!gh_effect_create_emitter_at(fx,i,&emit)&&emit.part==effect.model->parts+parts[i]&&
       gh_effect_devil_emitter_is_bound(fx,&emit));
    e->resource.source.generation++;
    TM_CHECK(!gh_effect_devil_emitter_is_bound(fx,&emit));
    e->resource.source.generation--;
    /* An issued aura remains identifiable until the room object is
     * destroyed. Losing publication alone is insufficient. */
    const uint32_t flags250=word(a+0x250);
    e->published=0;
    TM_CHECK(!gh_effect_devil_emitter_is_bound(fx,&emit));
    tf_put(a+0x250,flags250|0x80000002u);
    TM_CHECK(!gh_effect_create_emitter_at(fx,i,&emit)&&gh_effect_devil_emitter_is_bound(fx,&emit));
    e->resource.source.generation++;
    TM_CHECK(gh_effect_create_emitter_at(fx,i,&emit)&&!gh_effect_devil_emitter_is_bound(fx,&emit));
    e->resource.source.generation--;
    tf_put(a+0x250,flags250);e->published=published;
    emit.part=effect.model->parts;
    TM_CHECK(!gh_effect_devil_emitter_is_bound(fx,&emit));
   }
   transform_triangle_take_component(e,&finish,b,&effect);
   transform_attack_component(e,&init.motion.motion,&finish,b,&effect);
   if(flags==0x01000000u){
    transform_recovery_component(e,&init.motion.motion,&finish,b,&effect);
    transform_grab_component(e,&init.motion.motion,&finish,b,&effect);
   }
   puts("PASS rank-five child bound all eight CORE 58/03 rows and rejected stale generation and wrong part");
  }else{
  transform_timer_effect_component(e,b,&finish,&init.motion.motion,&effect);
  transform_attack_component(e,&init.motion.motion,&finish,b,&effect);
  transform_grab_component(e,&init.motion.motion,&finish,b,&effect);
  transform_counter_component(e,&init.motion.motion,&finish,b,&effect);
  transform_recovery_component(e,&init.motion.motion,&finish,b,&effect);
  transform_heat_take_component(e,&finish,b,&effect);
  for(unsigned index=0x2f;index<=0x30;index++){
   gh_game_effects *previous=e->b.effects;e->b.effects=fx;
   gh_effect_view rows;
   TM_CHECK(!gh_effect_est_at_00306030(fx,0x58,index,&rows)&&rows.size==16+6*0x2f0);
   uint8_t payload[0x260]={0};tf_put(payload+0x18c,(index<<16)|0x58);
   const gh_actor_model *owner=&e->initialize.model.model;
   for(unsigned i=0;i<6;i++){
    const uint8_t *r=rows.bytes+16+i*0x2f0;
    gh_effect_emitter_view emit={.payload=payload,.payload_size=sizeof(payload),.initialized=1,
      .actor=&e->object.view,.selector=&e->object.view,.model=owner,
      .record={.bytes=r,.size=0x2f0},.part=owner->parts+r[0xbe]};
    TM_CHECK(gh_effect_knockdown_emitter_is_bound(&emit));
    emit.part=owner->parts;TM_CHECK(!gh_effect_knockdown_emitter_is_bound(&emit));
    emit.part=owner->parts+r[0xbe];e->resource.source.generation++;
    TM_CHECK(!gh_effect_knockdown_emitter_is_bound(&emit));e->resource.source.generation--;
    emit.serial=1;TM_CHECK(!gh_effect_knockdown_emitter_is_bound(&emit));emit.serial=0;
    tf_put(payload+0x18c,((index==0x2f?0x30u:0x2fu)<<16)|0x58u);
    TM_CHECK(!gh_effect_knockdown_emitter_is_bound(&emit));tf_put(payload+0x18c,(index<<16)|0x58);
   }
   e->b.effects=previous;
  }
  if(!flags){
   /* This trajectory now ends with 15 live death emitters. The unrelated
    * positive-HP tests below must not inherit a retired actor's bindings. */
   gh_game_effects *burst=calloc(1,sizeof(*burst));
   uint8_t *particles=calloc(1,0x100180),*emit=calloc(1,0x26060);
   TM_CHECK(burst&&particles&&emit&&!gh_game_effects_initialize_00305a68(
     burst,particles,0x100180,emit,0x26060,core,core_n,&room_bundle));
   gh_effect_create_bindings separate=effect;
   separate.storage.effects=burst;separate.storage.esp=particles;separate.storage.emitters=emit;
   transform_shockwave_component(p->disc,e,&finish,b,&init.motion.motion,&separate);
   gh_effect_create_forget_on_owner_destroy(burst);
   free(emit);free(particles);free(burst);
  }
  if(!flags)transform_scenery_component(p->disc,e,&finish,b,&room_bundle,room_data,room_n);
  transform_normal_combo_component(e,&finish,b,&init.motion.motion);
  transform_give7_component(e,&init.motion.motion,&finish,b,&effect);
  transform_reaction_component(call,&init.motion.motion,&finish,b);
  }
  gh_effect_create_forget_on_owner_destroy(fx);
  TM_CHECK(!gh_enemy_hitareas_abort_prefix(&finish.hitareas)&&!gh_enemy_timers_release_native(&finish.timers));
  TM_CHECK(!gh_enemy_solids_abort_prefix(&pose.solids)&&b->solids->unit_count==units);
  free(emitters);free(esp);free(fx);free(room_data);free(core);
 }
 if(!street)transform_wake_component(e,&init.motion.motion,b);
 if(!street||flags==0x01000000u)transform_idle_component(e,&init.motion.motion,b);
 gh_actor_motion_call release={0};TM_CHECK(!gh_actor_motion_call_open_release_002a84a8(&release,&init.motion.motion,NULL,NULL)&&!gh_actor_motion_call_release_step_002a84a8(&release));
 /* Native fixture teardown after real release; no game step reads this stack owner. */
 e->initialize.model.model.motion_owner=NULL;e->request.appearance=saved_app;
}
static void check_registered_transform_motion(gh_disc*disc,const gh_enemy_actor_bindings*b,
 const void *elf,size_t elf_size)
{
 (void)check_transform_factory; /* Shared no-hook entry is exercised by its own entry fixture. */
 /* Isolated component invocations must not seed the later room-replay fixture. */
 gh_game_init_state*saved=malloc(sizeof(*saved));TM_CHECK(saved);*saved=*b->entry.init;
 const uint8_t serial=*b->entry.factory_serial;gh_id_base*bar=NULL;
 TM_CHECK(!gh_game_cockpit_base(b->cockpit,0xe00,&bar));const gh_id_base saved_bar=*bar;
 const size_t entries_bytes=bar->entry_count*sizeof(*bar->entries);void*entries=malloc(entries_bytes?entries_bytes:1);TM_CHECK(entries);
 if(entries_bytes)memcpy(entries,bar->entries,entries_bytes);
 gh_enemy_entry_bindings entry=b->entry;entry.boot_elf=elf;entry.boot_elf_bytes=elf_size;
 transform_motion_probe probe={.disc=disc,.b=b};check_transform_factory_vectors(disc,&entry,transform_motion_hook,&probe,0,1,transform_motion_hook,transform_motion_hook);
 *b->entry.init=*saved;*b->entry.factory_serial=serial;
 if(entries_bytes)memcpy(saved_bar.entries,entries,entries_bytes);*bar=saved_bar;
 free(entries);free(saved);
 puts("PASS own220 actual flags0/01000000/02000000 original init rows/states/SEQ, commonstatus/zeroMT, CORE05 refusal then component-only callback ack, resource/input/specialflags rejects; no native PCM or live constructor completion claim");
}

#undef TM_CHECK
