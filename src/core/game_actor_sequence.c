#include "game_actor_sequence.h"
#include "game_actor_motion_r301_armed47.h"
#include "game_actor_motion_r301_armed16.h"
#include "game_enemy_actor.h"
#include "game_enemy_r204_3b7_movement.h"
#include "game_actor_motion_r607_3b7.h"
#include "game_actor_motion_late_take.h"
#include "game_actor_motion_r805_attack.h"
#include "game_enemy_r402_short_grab.h"
#include "game_actor_motion_r203_shield_hold.h"
#include "game_actor_motion_r202_grab_receiver.h"
#include "game_actor_motion_r406_ranged.h"
#include "game_actor_motion_r804_entry.h"
#include "game_enemy_r704.h"
#include "game_enemy_r602_hold.h"
#include "registered_em27_room363.h"
#include "game_actor_motion_r702_native.h"
#include "game_actor_motion_r701_em26_pair.h"
#include "game_actor_motion_r700_em0f64.h"
#include "game_actor_motion_r702_em25.h"
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
#include "game_om350.h"
#include "game_om359.h"
#include "game_effect_create.h"
#include "../assets/core_bundle.h"
#include <string.h>
#include <math.h>
#include <fenv.h>
static uint32_t w(const void*p){uint32_t n;memcpy(&n,p,4);return n;}static unsigned h(const uint8_t*p){return p[0]|(unsigned)p[1]<<8;}static float rf(const void*p){float n;memcpy(&n,p,4);return n;}static void put(void*p,uint32_t n){memcpy(p,&n,4);}static void sh(uint8_t*p,unsigned n){p[0]=(uint8_t)n;p[1]=(uint8_t)(n>>8);}static float mul(float a,float b){volatile float n=a*b;return n;}static float add(float a,float b){volatile float n=a+b;return n;}static int span(size_t n,size_t o,size_t z){return o<=n&&z<=n-o;}static gh_actor_motion_status fail(uint32_t*f,uint32_t pc,gh_actor_motion_status e){*f=pc;return e;}

static unsigned surface(unsigned,const unsigned [4],unsigned);
static const unsigned player_walk_surface[4]={0x48,0x55,0x52,0x4c};

/* Host ownership/extent verification only; never executes a game instruction. */
#include "game_actor_motion_r200_em1a_pair.h"
int gh_actor_motion_sequence_sound_proof(const gh_motion_sound_request *r,gh_sequence_sound_proof *out)
{
 if(out)memset(out,0,sizeof(*out));
 if(!r||!out||!r->sequence_owner||!r->model)return 0;
 const gh_actor_motion *s=r->sequence_owner;
 const gh_actor_model *m=r->model;
 if(m->motion_owner!=s||r!=&s->pending_sound||s->b.model!=m||
    !s->bound||!s->complete||!s->sequence_valid||s->sequence_stage!=1||s->sequence_pending!=4||
    r->actor!=&m->root||r->other_actor||r->argument7||r->argument8||s->b.work!=m->work)return 0;
 const uint8_t *data=s->b.resource;
 size_t n=s->b.resource_bytes;
 const size_t o=s->sequence_offset;
 int borrowed=0,literal_core_origin=0,release_steps=0,r104_pair_phase=0;
 if(gh_enemy_entry_model_is_registered(m)||gh_enemy_entry_model_is_registered_heavy(m)||
    gh_enemy_entry_model_is_r101_ema3(m)){
  const gh_object_view *resource=&m->enemy_entry->resource;
  if(!resource->bytes||data!=resource->bytes||n!=resource->file_extent||
     !resource->file_extent_known||resource->file_extent>resource->size)return 0;
 }else if(gh_om350_sequence_owner(s)||gh_om359_motion_row(s)){
  /* Actual runtime OM owns its published model and the original C1/SEQ. */
 }else{
  /* PL00 has no EMS entry. Authenticate its native model/MD resource and
   * current motion binding. Ordinary steps and attacks carry SEQ provenance
   * too; the consumer still checks each supported program/descriptor. */
  if(m->enemy_entry||m->native_identity!=m||!m->bound||!m->parts_ready||!m->work||
     !m->root.bytes||m->root.size<GH_TITLE_PLAYER_BYTES||m->root.original_vtable214!=0x41d220||
     w(m->root.bytes+0x214)!=0x41d220||h(m->root.bytes+0x2fe)!=0x100||
     !data||s->motion.bytes!=data||s->motion.size!=n)return 0;
  gh_bundle bundle;gh_bundle_entry md;
  if(s->b.borrowed_sequence_resource){
   const gh_object_view *source=s->b.borrowed_sequence_resource(s->b.context,s);
   if(!source||source->kind!=0x202||source->bytes!=data||source->size!=n||
      !source->file_extent_known||source->file_extent>n)return 0;
   n=source->file_extent;
   /* 11BAF8 installs the grabber's C88 motion on PL00 before phase 3. */
   if(m->work->room!=0x102||w(m->root.bytes+0x2f4)!=0x00030801u||
      n<0xc90||s->motion.offset!=w(data+0xc88)||o!=w(data+0xc8c))return 0;
   borrowed=1;
  }else if(s->b.borrowed_resource_owner){
   /* Validate the retained registry identity BEFORE dereferencing an owner
    * which the original retirement path may already have destroyed. */
   const gh_enemy_entry *entry=s->b.borrowed_resource_entry;void *registered=NULL;
   if(!entry||!s->b.borrowed_resource_pools||!s->b.borrowed_resource_handle||
      gh_room_object_lookup(s->b.borrowed_resource_pools,s->b.borrowed_resource_handle,
          GH_ROOM_OBJECT_ENEMY,entry,&registered)||registered!=&entry->object)return 0;
   const gh_actor_model *owner=s->b.borrowed_resource_owner;
   if(owner!=&entry->initialize.model.model||owner->work!=m->work||
      owner->pools!=s->b.borrowed_resource_pools||
      (!gh_enemy_entry_model_is_registered(owner)&&
       !(owner->motion_owner&&gh_r805_em4f_attack_binding(&owner->motion_owner->b))&&
       !gh_r700_hold53_lender(entry,m->work) && !gh_r700_em0f64_lender(entry,m->work) &&
       !gh_r602_em64_hold_lender(entry,m->work)))return 0;
   const gh_object_view *resource=&entry->resource;
   if(entry->handle!=s->b.borrowed_resource_handle||
      !resource->file_extent_known||resource->file_extent>resource->size||
      data!=resource->bytes||n!=resource->size)return 0;
   /* Original 129718/11C608 retains the registered EM03 resource while
    * PL00 consumes its borrowed motion/SEQ. These three observed state/row
    * pairs share the full original record proof below; sound programs remain
    * subject to their existing native normalization and backend descriptors. */
   const uint32_t state=w(m->root.bytes+0x2f4);
   const int em26_pair=(state&65535u)==0xc01&&m->root.bytes[0x2f6]<=7&&
     (m->root.bytes[0x2f6]&1u)&&!m->root.bytes[0x2f7]&&
     gh_r701_em26_pair_parameters(&s->b,s->motion.offset,o,s->start_frame_bits,s->blend_frames,s->flags);
   const int r702_short=owner->motion_owner&&gh_stage7_em24_short_binding(&owner->motion_owner->b);
   const int short_grab=(entry->request.dependency_kind==0x200||gh_r402_short_lender(owner)||r702_short)&&state==0x00010a01;
   /* 11FD10/23A300 lends2C50/2C58 to PL00 phase3. Registry/source
    * validation above authenticates the live lender; CORE23/28 remain
    * literal original SEQ requests, not claimed PL00 resource rows. */
   const int em25_hold = (state == 0x00011601u || state == 0x00031601u) && owner->motion_owner &&
                         gh_stage7_em25_paired_binding(&owner->motion_owner->b);
   const int em79_hold17 = (state == 0x11101u || state == 0x31101u) && gh_em79_lender(entry, m->work) &&
                           !s->b.borrowed_resource_snapshot_known;
   const int em79_hold = (state == 0x11301u || state == 0x31301u || em79_hold17) &&
                         gh_em79_lender(entry, m->work) && !s->b.borrowed_resource_snapshot_known;
   const int em56_hold = h(m->root.bytes + 0x2f4) == 0x1801 && m->root.bytes[0x2f6] == 3 &&
                         m->root.bytes[0x2f7] <= 1 && entry->published && owner->motion_owner &&
                         !s->b.borrowed_resource_snapshot_known &&
                         gh_r406_ranged_binding(&owner->motion_owner->b);
   /* 117600 binds the same live EM00 lender's 538/53C escape pair.
    * Resource identity comes from its registry entry, not the DAT filename:
    * the R102 type-200 actor can use an exchanged EM02 resource. */
   const int exchanged_escape=state==0x00013900u&&w(owner->root.bytes+0x564)==0x227&&
      ((gh_enemy_entry_model_is_r105_em27(owner)&&h(owner->root.bytes+0x640)==2)||
       gh_enemy_entry_model_is_r103_balcony(owner));
   const int escape=(entry->request.dependency_kind==0x200||gh_r402_short_lender(owner)||r702_short)&&state==0x00013900u&&
      (!entry->request.dependency_flags||r702_short||exchanged_escape||gh_enemy_entry_model_is_r103_balcony(owner)||
       gh_effect_registered_r101_em27_short_owner(owner,&entry->object.view));
   /* 11BAF8 borrows MD2 C88 in phase 2 and C90 in phase 4. The phase
    * increments before sampling. Only C88 is the frame-25 ground impact.
    * EM04 is registered through the live lender, not the EM02 callback. */
   /* EM4F's original hold uses the same C88/C90 PL00 pair. The live
    * registry above and exact EM4F archive binding authenticate its source;
    * the common invocation, row, literal frame25 CORE11C proof stays below. */
   const int em4f_pair = (state == 0x00030801u || state == 0x00050801u) &&
                         !s->b.borrowed_resource_snapshot_known && owner->motion_owner &&
                         gh_r805_em4f_attack_binding(&owner->motion_owner->b);
   const int md2_pair =
       em4f_pair || ((state == 0x00030801u || state == 0x00050801u) &&
                     (gh_enemy_entry_model_is_md2_grab_lender(owner) ||
                      (entry->request.dependency_kind == 0x20a && entry->initialize.model.occurrence == 2 &&
                       gh_enemy204_is_r103_entry(&entry->request, m->work->room) &&
                       gh_enemy_entry_model_has_registered_resource(owner))));
   /* 11C608 uses the same four EM04 rows for the first twin and MD1.
    * The twin stays live and must still own boss slot zero. Unlike MD1,
    * there is no authority to use a retained clip after retirement. */
   const int dead_long=state==0x00050b01&&(int16_t)h(m->root.bytes+0x54a)<1;
   const int long_phase=state==0x00010b01||state==0x00030b01||state==0x00070b01||dead_long;
   const int twin_grab=long_phase&&entry->request.dependency_kind==0x214&&
      gh_enemy204_is_r103_entry(&entry->request,m->work->room)&&
      entry->b.init->enemy_r103_boss[0]==&entry->object&&owner->root.bytes[0x1650]==15&&
      !s->b.borrowed_resource_snapshot_known&&gh_enemy_entry_model_has_registered_resource(owner);
   /* 11BF20/23A300 selector3 borrows the registered R104 EM03.
    * Phase0 binds1A7C before PL00 becomes1; phases2/4 bind1A84/1A8C
    * before becoming3/5. Do not confuse these with MD2's C88 impact. */
   if((state==0x00010901u||state==0x00030901u||state==0x00050901u)&&
      (gh_enemy203_is_r104_entry(&entry->request,m->work->room)||gh_actor_motion_bound_r202_pair(s))&&
      gh_enemy_entry_model_has_registered_resource(owner))r104_pair_phase=m->root.bytes[0x2f6];
   /* 1209A0 lends the live or lethal player pair from the same
    * registered EM0F that initiated 239FB4. Retain the literal record
    * while normalizing its CORE46 footsteps with PL00's surface. */
   const int em0f_hold = state == 0x11a01u && gh_r700_em0f64_player_bound(s);
   const int em76_hold=(state==0x00011001u||state==0x00031001u)&&
     gh_r700_hold53_lender(entry,m->work);
   /* 1212D0 uses the real EM64 33DC/33E0 on PL00 through phase one. */
   const int em64_hold=(state==0x00011d01u||state==0x00011e01u) && !s->b.borrowed_resource_snapshot_known &&
                        gh_r602_em64_player1d_row(s);
   const int em65_hold=(state==0x00011f01u||state==0x00031f01u)&&
       !s->b.borrowed_resource_snapshot_known&&gh_em65_lender(entry,m->work);
   const int r200_near=(state==0x00011501u||state==0x00031501u)&&gh_r200_em1a_player15_bound(s);
   if(r200_near||em76_hold||em64_hold||em65_hold||em26_pair||md2_pair||twin_grab||exchanged_escape||r104_pair_phase||em56_hold||em79_hold||em25_hold){
    const gh_actor_motion_invocation *call=&s->original_call;
    if (!call->complete || !call->release_previous || call->model != m || call->work != m->work ||
        call->resource != data || call->resource_bytes != n || call->motion_offset != s->motion.offset ||
        call->candidate_offset != o ||
        /* Pair parameters above already validate the lender-specific first frame. */
        call->start_frame_bits != (em26_pair ? s->start_frame_bits : 0u) ||
        call->flags || call->blend_frames != s->blend_frames)
      return 0;
    borrowed=state==0x00030801u;
   }
   const int paired_release=state==0x00050801u&&(md2_pair||
      (m->work->room==0x102&&entry->request.dependency_kind==0x20a&&!entry->request.dependency_flags&&
       entry->request.entry_number==2&&entry->request.appearance==5));
   /* Canonical202 uses the same original type3 player rows. The resource
    * lender is authenticated separately from PL00's own MD and actor. */
   gh_bundle_entry lender_md;
   const int canonical_md4=entry->request.dependency_kind==0x202&&
      entry->initialize.model.occurrence==4&&
      !gh_enemy_bundle_find(resource->bytes,resource->file_extent,"MD",4,&lender_md)&&
      lender_md.bytes==owner->script.bytes&&lender_md.size==owner->script.size;
   const int r702_long=owner->motion_owner&&gh_r702_plain_binding(&owner->motion_owner->b);
   const int stage7_long=m->work->room==0x701&&entry->request.object_kind==0x21d&&
       (entry->request.dependency_kind==0x203||entry->request.dependency_kind==0x216)&&
       gh_enemy_entry_model_is_long_grab_lender(owner);
   const int long_grab=twin_grab||(long_phase&&gh_enemy_entry_model_is_long_grab_lender(owner)&&
      (entry->request.dependency_kind==0x203||canonical_md4||r702_long||stage7_long||
       (owner->motion_owner&&gh_r501_em17_binding(&owner->motion_owner->b)))&&
      (!entry->request.dependency_flags||r702_long||stage7_long)&&!w(owner->root.bytes+0x6ec));
   /* Existing11D4B0 binds the registered EM15 lender's two original throw
    * rows before PL00 advances phase0 to1. The variant selects the row. */
   const int boss_throw=m->work->room==0x103&&
      entry->request.object_kind==0x204&&entry->request.dependency_kind==0x215&&
      !entry->request.dependency_flags&&entry->request.entry_number==1&&
      entry->request.appearance==15&&h(m->root.bytes+0x2f4)==0x0f01&&
      m->root.bytes[0x2f6]==1&&m->root.bytes[0x2f7]<=1;
   /* 11CEE8/23A300 lends the live Devil's 1DA0 player motion. The
    * registry and source witness survive independently of its old parent. */
   const int shield_hold=state==0x00011401u&&gh_r203_shield_hold_bound(s);
   const int devil_hold=state==0x00010d01u&&gh_enemy_entry_devil_hold_source(entry)&&
      gh_enemy_entry_has_registered_transform_resource(entry)&&
      ((!owner->root.bytes[0x2f4]&&
        (owner->root.bytes[0x2f5]==0x50||owner->root.bytes[0x2f5]==0x6c)&&
        owner->root.bytes[0x2f6]<=1&&!owner->root.bytes[0x2f7])||gh_actor_motion_bound_devil_hold(s));
   const size_t row = r200_near ? (m->root.bytes[0x2f6]==1?0x1474u:0x147cu) : em0f_hold ? (h(m->root.bytes + 0x54a) ? 0x1064u : 0x106cu)
                      : em64_hold ? (state==0x00011e01u?0x33e4u:0x33dcu)
                      : em76_hold ? (m->root.bytes[0x2f6]==1?0x2428u:0x2430u) : em65_hold ? (m->root.bytes[0x2f6]==1?0x39ec:0x39f4)
                      : em26_pair ? gh_r701_em26_pair_row(m->root.bytes[0x2f6]) : r104_pair_phase       ? 0x1a7cu + 4u * (r104_pair_phase - 1u)
                      : borrowed            ? 0xc88
                      : em25_hold ? (m->root.bytes[0x2f6]==1?0x14b0:0x14b8)
                      : em79_hold ? (em79_hold17?gh_em79_hold17_row(m->root.bytes[0x2f6]-1u):gh_em79_hold_row(m->root.bytes[0x2f6]-1u))
                      : em56_hold           ? (m->root.bytes[0x2f7] ? 0x2c50u : 0x2c58u)
                      : shield_hold         ? 0x1558
                      : devil_hold          ? 0x1da0
                      : boss_throw          ? (m->root.bytes[0x2f7] ? 0x1bb0 : 0x1bb8)
                      : paired_release      ? 0xc90
                      : escape              ? 0x538
                      : short_grab          ? 0x520
                      : dead_long           ? 0x810
                      : state == 0x00070b01 ? 0x800
                      : state == 0x00030b01 ? 0x7f8
                                            : 0x808;
   if ((!r200_near && !borrowed && !short_grab && !long_grab && !escape && !paired_release && !boss_throw &&
        !devil_hold && !shield_hold && !r104_pair_phase && !em56_hold && !em79_hold && !em25_hold &&
        !em26_pair && !em64_hold && !em65_hold && !em76_hold && !em0f_hold) ||
       !span(resource->file_extent, row, 8) || s->motion.offset != w(data + row) ||
       s->sequence_offset != w(data + row + 4) ||
       (!em26_pair && s->start_frame_bits) || s->flags ||
       s->blend_frames != ((r104_pair_phase && r104_pair_phase != 1) ||
                                   (long_grab && (state == 0x00070b01 || dead_long)) || paired_release ||
                                   borrowed || (em26_pair && m->root.bytes[0x2f6] >= 4)
                               ? 3
                               : 0))
     return 0;
   /* Allocation padding is not authored SEQ data. */
   n=resource->file_extent;
   /* The last two PL13 cues in EM79 213C are surface-dependent CORE46 steps. */
   release_steps=r200_near||em0f_hold||em65_hold||em26_pair||paired_release||r104_pair_phase==5||(em79_hold&&state==0x11301u);
   literal_core_origin = em64_hold || r200_near || em0f_hold || em76_hold || em65_hold || em26_pair || escape || paired_release || boss_throw ||
                         devil_hold || shield_hold || twin_grab || r104_pair_phase || em56_hold ||
                         em79_hold;
  }else if(s->b.borrowed_resource_handle||s->b.borrowed_resource_entry||s->b.borrowed_resource_pools||gh_bundle_open(data,n,&bundle)||gh_bundle_find(&bundle,"MD",0,&md)||
     m->script.bytes!=md.bytes||m->script.size!=md.size)return 0;
  if(!span(n,s->motion.offset,4)||memcmp(data+s->motion.offset,"mtb3",4))return 0;
 }
 if(!span(n,o,0x20))return 0;
 const uint8_t *seq=data+o;
 if(memcmp(seq,"SEQ\0",4)||seq[0x1a]!=1)return 0;
 const unsigned count=h(seq+14),offset=h(seq+12);
 if(offset>n-o)return 0;
 const size_t table=o+offset;
 if(count>(n-table)/12||s->sequence_index>=count||r->sequence_record_index!=s->sequence_index)return 0;
 const uint8_t *record=data+table+s->sequence_index*12;
 if(memcmp(record,r->sequence_record,12)||s->sequence_source_flags!=record[6])return 0;
 /* C90 starts with CD and 29. Its later CORE46 footsteps use the
  * player's surface and costume selected before the first audio attempt. */
 unsigned expected=h(record+2);
 /*Keep the literal SEQ program and its original PL00 normalization
  *distinct:39F4 frame87 authors4A, which is54 on captured surface4. */
 if(release_steps&&(expected==0x46||expected==0x4a)){
    if(!s->b.save_binding_known||(s->b.save.bytes&&s->b.save.size<=0xae))return 0;
    const unsigned costume=s->b.save.bytes?s->b.save.bytes[0xae]:0;
    const unsigned running = expected == 0x4a;
    static const unsigned run[4] = {0x4b, 0x57, 0x54, 0x4e};
    expected = costume == 4 || costume == 5
                   ? (running ? 0x10b : 0x109)
                   : surface(r->sequence_surface, running ? run : player_walk_surface, expected);
 }
 if(literal_core_origin&&(r->part||r->bank||r->program!=(int16_t)expected||
    h(record+4)||record[6]||w(record+8)))return 0;
 if(borrowed&&(count!=1||r->part||r->bank||r->program!=0x11c||
    w(record)!=0x011c0019u||w(record+4)||w(record+8)))return 0;
 *out = (gh_sequence_sound_proof){
     .model = m,
     .resource = data,
     .resource_bytes = n,
     /*11F438's real14B0 SEQ layers CORE11C/123 at frame36.
     * Reuse the established ground-impact receipt after certifying the
     * live225 lender, exact player16 C1 and literal queued record. */
     .borrowed_grab_impact =
         (uint8_t)(borrowed ||
                   (gh_r702_em25_player16_parameters(&s->b, s->motion.offset, s->sequence_offset,
                                                     s->start_frame_bits, s->blend_frames, s->flags) &&
                    m->root.bytes[0x2f6] == 1 && count == 5 && s->sequence_index == 3 && !r->part &&
                    !r->bank && r->program == 0x11c && w(record) == 0x011c0024u && !w(record + 4) &&
                    !w(record + 8))),
     .borrowed_r104_pair = (uint8_t)r104_pair_phase,
     .sequence_offset = o,
     .record_index = s->sequence_index,
     .source_program = (uint16_t)(h(record + 2) + (record[8] & 0x30) * 16),
     .surface = r->sequence_surface,
     .variations = (uint16_t)h(record + 4),
     .source_bank = record[8],
     .source_flags = record[6],
     .bank = r->bank,
     .program = r->program};
 return 1;
}

static int local_footstep(unsigned kind){switch(kind){case 0x20a:case 0x20b:case 0x20c:case 0x20d:case 0x20e:case 0x218:case 0x220:case 0x221:case 0x222:case 0x223:case 0x23b:case 0x245:case 0x246:case 0x247:case 0x250:case 0x251:case 0x260:case 0x264:case 0x265:case 0x275:case 0x276:case 0x278:case 0x279:return 1;default:return 0;}}
static const unsigned enemy_walk_surface[4]={0xac,0xb9,0xb6,0xb0};
static const unsigned enemy_run_surface[4]={0xaf,0xbb,0xb8,0xb2};
static unsigned surface(unsigned value,const unsigned table[4],unsigned original){switch(value){case 2:return table[0];case 3:return table[1];case 4:return table[2];case 6:return table[3];default:return original;}}
int gh_actor_sequence_core_footstep_base(const gh_sequence_sound_proof *p)
{
 if(!p||p->source_bank||p->bank||p->variations)return -1;
 unsigned normalized;
 if(p->source_program==0xaa)normalized=surface(p->surface,enemy_walk_surface,0xaa);
 else if(p->source_program==0xae)normalized=surface(p->surface,enemy_run_surface,0xae);
 else return -1;
 return p->program==(int16_t)normalized?(int)normalized:-1;
}

/* Original44C970/44CAD0 keep CORE111/113 unchanged for OM361.
 * Resolve the supplied held view against its real published weapon factory. */
static int r702_held_swing361(const gh_actor_motion *s, const gh_title_player_view *view)
{
  if (!s || !view || !gh_r702_armed_binding(&s->b) || !s->b.model->pools)
    return 0;
  const gh_actor_model *parent = s->b.model;
  const gh_room_pools *pools = parent->pools;
  if (!pools->initialized || !pools->objects || pools->object_slots > pools->object_capacity)
    return 0;
  for (size_t i = 0; i < pools->object_slots; i++) {
    const gh_room_object_binding *b = pools->objects + i;
    if (b->kind != GH_ROOM_OBJECT_ENEMY_WEAPON || !b->owner)
      continue;
    const gh_enemy_weapon *item = b->owner;
    gh_object_view resource;
    if (b->object != &item->object || view != &item->object.view)
      continue;
    return item->kind == 0x361 && item->handle && item->handle == b->handle && !item->loose_model &&
           item->bindings.work == parent->work && item->bindings.pools == pools &&
           gh_registered_equipment_resource(item, &resource);
  }
  return 0;
}
static int normalize_weapon_swing_program(gh_actor_motion *s,unsigned program)
{
 const gh_title_player_view *weapon=s->sequence_held_weapon;
 const gh_title_player_view *actor=&s->b.model->root;
 const uint8_t *p=actor->bytes;
 if (!s->pending_sound.bank && weapon && gh_r301_armed16_row(s) && (w(p + 0x2f4) & 65535u) == 0x1600) {
   const gh_enemy_actor *a = (const gh_enemy_actor *)(const void *)s->b.model->enemy_entry;
   const gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon(&a->timers);
   if (held && held->weapon && held->weapon->kind == 0x368 && weapon == &held->weapon->object.view &&
       (program == 0x113 || program == 0x111))
     return 1;
 }
 /*44C970[368-361] ->2C8604 writes CORE113. The authored498
  * record says114; preserve that literal while normalizing the actual
  * request from this same published typed OM368 hand only. */
 if (!s->pending_sound.bank && program == 0x114 && weapon && gh_r301_armed47_bound(s) &&
     w(p + 0x2f4) == 0x14700u && s->sequence_index == 2 &&
     w(s->pending_sound.sequence_record) == 0x01140010u && !w(s->pending_sound.sequence_record + 4) &&
     !w(s->pending_sound.sequence_record + 8)) {
   const gh_enemy_actor *enemy = (const gh_enemy_actor *)(const void *)s->b.model->enemy_entry;
   const gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon(&enemy->timers);
   if (held && held->weapon && held->weapon->kind == 0x368 && weapon == &held->weapon->object.view) {
     s->pending_sound.program = 0x113;
     return 1;
   }
 }
 /*44C970[3B7-361] ->2C861C (room2:23),
  *44CAD0[3B7-361] ->2C8688 (CORE11D). Pin the actual typed hand. */
 if (!s->pending_sound.bank && weapon && (gh_r204_3b7_armed_bound(s)||gh_r607_3b7_row(s))) {
   const gh_enemy_actor *enemy = (const gh_enemy_actor *)s->b.model->enemy_entry;
   const gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon(&enemy->timers);
   if (held && held->weapon && weapon == &held->weapon->object.view && held->weapon->kind == 0x3b7) {
     if (program == 0x113 || program == 0x114) {
       s->pending_sound.bank = 2;
       s->pending_sound.program = 0x23;
       return 1;
     }
     if (program == 0x111 || program == 0x112 || program == 0x11d) {
       s->pending_sound.program = 0x11d;
       return 1;
     }
   }
 }
 if(s->pending_sound.bank||!s->b.work||actor->size<=0x1650||
    (w(p+0x4ac)!=0x42c7f0&&!gh_r702_armed_binding(&s->b)&&!gh_r804_side4a_pair(s))||!weapon||!weapon->bytes||weapon->size<0x300)
  return 0;
 const unsigned kind=h(weapon->bytes+0x2fe);
 const uint32_t dependency=w(p+0x564);
 /* Original 2C85BC compares the cEm00 names and branches on +6EC.
  * The 0363 entries of 44C970 and 44CAD0 select CORE 113 and 11D. */
 const unsigned stamp=h(p+0x640);
 const int r100=s->b.work->room==0x100&&dependency==0x202&&stamp==18&&
    p[0x1650]==9&&(p[0x2f5]==0x16||p[0x2f5]==0x47);
 const int r102=s->b.work->room==0x102&&dependency==0x200&&stamp==3&&
    p[0x1650]==1&&(p[0x2f5]==0x16||p[0x2f5]==0x47);
 const int exchanged=s->b.work->room==0x102&&(p[0x2f5]==0x16||p[0x2f5]==0x47)&&
    gh_registered_em27_room363(s->b.model,weapon);
 /* 44C974 -> 2C8614. In the equipped combination and both sweep
  * variants, the registered 362 rows carry 113 or 114, never 111. */
 if(kind==0x362&&(program==0x113||program==0x114)&&
    (p[0x2f5]==0x16||p[0x2f5]==0x47||gh_r804_side4a_pair(s))&&
    gh_registered_em02_swing362(s->b.model,weapon,NULL)){
  s->pending_sound.program=0x114;
  return 1;
 }
 if(kind==0x363&&(r100||r102||exchanged)){
  s->pending_sound.program=(int16_t)((program==0x113||program==0x114)?0x113:0x11d);
  return 1;
 }
 if((program==0x111||program==0x113)&&kind==0x361&&r702_held_swing361(s,weapon))return 1;
 /* 44C970[0] and 44CAD0[0] normalize the two sound families
  * to CORE113 and CORE111 for the registered OM361. */
 if (kind != 0x361 || (p[0x2f5] != 0x16 && p[0x2f5] != 0x47) ||
     !gh_registered_hand_swing(s->b.model, weapon, NULL, kind))
   return 0;
 s->pending_sound.program = (int16_t)((program == 0x113 || program == 0x114) ? 0x113 : 0x111);
 return 1;
}
static gh_actor_motion_status normalize(gh_actor_motion*s,uint32_t*f){uint8_t*p=s->b.model->root.bytes;gh_motion_sound_request*q=&s->pending_sound;unsigned program=(uint16_t)q->program,id=h(p+0x2fe);if(s->sequence_pending==1){if(id==0x100){if(program==0x4a||program==0x1e||program==0x46){static const unsigned run[4]={0x4b,0x57,0x54,0x4e};q->sequence_surface=w(p+0x474);q->program=(int16_t)surface(q->sequence_surface,program==0x4a?run:player_walk_surface,program);s->sequence_costume_override=(uint8_t)(program==0x4a?0x0b:0x09);s->sequence_pending=2;}else if(program==0x113||program==0x114||program==0x111||program==0x112||program==0x11d)return fail(f,0x3a5678,GH_ACTOR_MOTION_UNSUPPORTED);else s->sequence_pending=3;}else if(id>=0x200&&id<=0x2ff){if(program==0xaa||program==0xae){q->sequence_surface=w(p+0x474);q->program=(int16_t)surface(q->sequence_surface,program==0xaa?enemy_walk_surface:enemy_run_surface,program);if(local_footstep(w(p+0x564))){q->bank=1;q->program=(int16_t)((h(p+0x424)+0x11)&0xffff);}}else if((program==0x111||program==0x112||program==0x113||program==0x114||program==0x11d)&&!normalize_weapon_swing_program(s,program))return fail(f,0x3a5678,GH_ACTOR_MOTION_UNSUPPORTED);s->sequence_pending=3;}else s->sequence_pending=3;}
 if(s->sequence_pending==2){if(!s->b.save_binding_known)return fail(f,0x1fc0a8,GH_ACTOR_MOTION_UNSUPPORTED);unsigned costume=0;if(s->b.save.bytes){if(s->b.save.size<=0xae)return fail(f,0x1fc0a8,GH_ACTOR_MOTION_BOUNDS);costume=s->b.save.bytes[0xae];}if(costume==4||costume==5)q->program=(int16_t)(0x100|s->sequence_costume_override);s->sequence_pending=3;}
 return GH_ACTOR_MOTION_OK;}
static gh_actor_motion_status sound(gh_actor_motion*s,uint32_t*f){uint8_t*p=s->b.model->root.bytes;gh_actor_motion_status e=normalize(s,f);if(e)return e;if(s->sequence_pending==3){if((s->sequence_source_flags&1)&&p[0x436]){s->sequence_pending=0;s->sequence_index++;return GH_ACTOR_MOTION_OK;}unsigned id=h(p+0x2fe),index=UINT32_MAX;gh_motion_sound_request*q=&s->pending_sound;if(id==0x350)index=1;else if(id==0x359)index=5;else if(id>=0x200&&id<=0x2ff&&w(p+0x564)==0x26a)index=16;if(index!=UINT32_MAX&&p[0x2b4]>index){if(index>=s->b.model->part_count||!s->b.model->parts[index].bytes)return fail(f,0x2c7fd0,GH_ACTOR_MOTION_BOUNDS);q->part=&s->b.model->parts[index];}if(id>=0x200&&id<=0x2ff&&q->bank!=0&&q->bank!=2&&!s->b.sound)return fail(f,0x2cb418,GH_ACTOR_MOTION_UNSUPPORTED);if(s->sequence_variations){
  uint8_t choice;
  if(!s->b.sequence_random||gh_frame_random_byte_0031cef8(s->b.sequence_random,&choice))
   return fail(f,0x31cef8,GH_ACTOR_MOTION_UNSUPPORTED);
  uint16_t program=(uint16_t)((uint16_t)q->program+choice%s->sequence_variations);
  memcpy(&q->program,&program,sizeof(program));
 }s->sequence_pending=4;}
 if(s->sequence_pending==4){if(!s->b.sound)return fail(f,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);uint32_t original_handle=0;e=s->b.sound(s->b.sound_context,&s->pending_sound,&original_handle,f);if(e){if(!*f)*f=0x2cba48;return e;}/* Original2C7FD0 ignores genuineoriginalhandle0(poolfull). */s->sequence_pending=0;s->sequence_index++;}return GH_ACTOR_MOTION_OK;}
/* The owning C1 and its exact MOT/SEQ pair must still describe the
 * completed sample. The next frame in +430 may cross an interval boundary. */
int gh_actor_sequence_completed_mask(const gh_actor_motion *m, const uint8_t *p, int expected_count,
                                     unsigned expected)
{
  if (!m || !p || m->step_stage || m->sequence_stage || m->sequence_pending ||
      !isfinite(m->sequence_time) || memcmp(p + 0x41c, &m->sequence_time, 4))
    return 0;
  const uint8_t *r = m->b.resource;
  const size_t n = m->b.resource_bytes, o = m->sequence_offset;
  gh_motion_view clip;
  if (!r || o > n || n - o < 0x1c || gh_motion_open_mtb3(r, n, m->motion.offset, &clip) ||
      clip.frames != m->motion.frames || clip.count != m->motion.count || clip.flags != m->motion.flags ||
      memcmp(r + o, "SEQ\0", 4) || r[o + 0x1b] != 1 ||
      (expected_count >= 0 && h(r + o + 0x12) != (unsigned)expected_count))
    return 0;
  const unsigned count = h(r + o + 0x12);
  const size_t table = h(r + o + 0x10);
  if (table > n - o || n - o - table < count * 8u)
    return 0;
  if (!isfinite(m->sequence_window) || m->sequence_window < 0)
    return 0;
  return gh_actor_sequence_interval_mask(r + o + table, count, m->sequence_time, m->sequence_window) ==
         expected;
}

/* 2C8864..2C8974, with original 2C7E30 decoding an eight-byte
 * record only for format 1. The selected masks are ORed into 3AC. */
unsigned gh_actor_sequence_interval_mask(const uint8_t *records,unsigned count,float time,float window)
{
 unsigned flags=0;
 for(unsigned i=0;i<count;i++){
  const uint8_t *record=records+(size_t)i*8;
  const float first=(float)h(record),last=(float)h(record+2);
  if((first<=time && time<=last) ||
     (time<=last && add(last,window)<time) ||
     (first<=time && time<add(first,window)))flags|=h(record+4);
 }
 return flags;
}

static gh_actor_motion_status sequence_interval_flags(gh_actor_motion *s,
 const uint8_t *sequence,uint32_t *frontier)
{
 const unsigned count=h(sequence+0x12);
 if(!count || sequence[0x1b]!=1)return GH_ACTOR_MOTION_OK;
 const size_t offset=s->sequence_offset+h(sequence+0x10);
 if(offset<s->sequence_offset || !span(s->b.resource_bytes,offset,(size_t)count*8))
  return fail(frontier,0x2c7e30,GH_ACTOR_MOTION_BOUNDS);
 uint8_t *actor=s->b.model->root.bytes;
 const float time=rf(actor+0x430);
 const float rate=rf(&s->sequence_rate_bits);
 const float phase_rate=s->b.work->phase569==1?mul(rate,.5f):rate;
 const float window=mul(mul(rf(actor+0x444),rf(actor+0x3a8)),phase_rate);
 if(!isfinite(time)||!isfinite(window))return fail(frontier,0x2c7e30,GH_ACTOR_MOTION_UNSUPPORTED);
 sh(actor+0x3ac,gh_actor_sequence_interval_mask(s->b.resource+offset,count,time,window));
 return GH_ACTOR_MOTION_OK;
}

/* 2C8978 selects in file order, not frame order. A busy destination
 * blocks the rest of the queue because only a write advances the slot.
 * For a completed sample the high bits already include our own writes. */
static gh_sequence_effect_queue select_effects(const uint8_t *rows, unsigned count, float time,
                                               float window, const uint8_t *busy)
{
  gh_sequence_effect_queue selected = {0};
  static const uint8_t zero[12] = {0};
  for (unsigned i = 0; i < count && selected.count < 8; i++) {
    if (busy && (busy[selected.count] & 0x80))
      break;
    const uint8_t *record = rows ? rows + 12 * i : zero;
    const float first = (float)h(record + 4);
    if (first <= time && time < add(first, window))
      selected.records[selected.count++] = record;
  }
  return selected;
}

int gh_actor_sequence_effect_queue(const gh_actor_motion *m, const gh_title_player_view *actor,
                                   gh_sequence_effect_queue *out)
{
  if (!m || !out || !actor || !actor->bytes || actor->size < 0x420 || !m->b.model ||
      m->b.model->root.bytes != actor->bytes || !m->bound || !m->complete || !m->sequence_valid ||
      m->sequence_stage || m->sequence_pending || !m->sequence_effect_gate || !m->b.resource)
    return 0;
  const uint8_t *p = actor->bytes;
  const unsigned queued = h(p + 0x3ae);
  if (!queued || queued > 8 || !isfinite(m->sequence_time) || !isfinite(m->sequence_window) ||
      m->sequence_window <= 0 || memcmp(p + 0x41c, &m->sequence_time, 4) ||
      !span(m->b.resource_bytes, m->sequence_offset, 0x20))
    return 0;
  const uint8_t *seq = m->b.resource + m->sequence_offset;
  const unsigned count = h(seq + 0x16), offset = h(seq + 0x14);
  if (memcmp(seq, "SEQ\0", 4) || seq[0x1c] != 1 || count < queued || offset < 0x20 ||
      !span(m->b.resource_bytes - m->sequence_offset, offset, 12u * count))
    return 0;
  /* Match the producer's binary32 window even during an enclosing call
   * with a different rounding mode. Never expose a partial match. */
  fenv_t env;
  if (feholdexcept(&env))
    return 0;
  if (fesetround(FE_TONEAREST)) {
    (void)fesetenv(&env);
    return 0;
  }
  const gh_sequence_effect_queue selected =
      select_effects(seq + offset, count, m->sequence_time, m->sequence_window, NULL);
  if (fesetenv(&env) || selected.count != queued)
    return 0;
  for (unsigned i = 0; i < queued; i++) {
    const uint8_t *slot = p + 0x3b0 + 12 * i, *r = selected.records[i];
    if (!(p[0x410 + i] & 0x80) || h(slot) != h(r + 7) || w(slot + 4) != w(r) || h(slot + 8) != h(r + 9))
      return 0;
  }
  *out = selected;
  return 1;
}

/* Original 002C8978..002C8A7C queues up to eight effects. 002C7F00
 * copies a 12-byte record for format one and returns zeros otherwise. */
static gh_actor_motion_status sequence_effects(gh_actor_motion *s,
 const uint8_t *sequence,uint32_t *frontier)
{
 const unsigned count=h(sequence+0x16);
 const size_t offset=s->sequence_offset+h(sequence+0x14);
 const int stored=sequence[0x1c]==1;
 if(stored && count && (offset<s->sequence_offset ||
     !span(s->b.resource_bytes,offset,(size_t)count*12)))
  return fail(frontier,0x2c7f00,GH_ACTOR_MOTION_BOUNDS);

 uint8_t *actor=s->b.model->root.bytes;
 const float time=rf(actor+0x430);
 const float rate=rf(&s->sequence_rate_bits);
 const float phase_rate=s->b.work->phase569==1?mul(rate,.5f):rate;
 const float window=mul(mul(rf(actor+0x444),rf(actor+0x3a8)),phase_rate);
 if(count && (!isfinite(time)||!isfinite(window)))
  return fail(frontier,0x2c7f00,GH_ACTOR_MOTION_UNSUPPORTED);

 const gh_sequence_effect_queue selected =
     select_effects(stored && count ? s->b.resource + offset : NULL, count, time, window, actor + 0x410);
 for (unsigned queued = 0; queued < selected.count; queued++) {
   const uint8_t *record = selected.records[queued];
   uint8_t *entry = actor + 0x3b0 + queued * 12;
   memcpy(entry + 4, record, 4);
   entry[0] = record[7];
   entry[1] = record[8];
   entry[8] = record[9];
   entry[9] = record[10];
   actor[0x410 + queued] |= 0x80;
 }
 sh(actor+0x3ae,selected.count);
 return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status body(gh_actor_motion*s,float rate,uint32_t*f){if(!s->sequence_valid)return s->sequence_stage?GH_ACTOR_MOTION_ARGUMENT:GH_ACTOR_MOTION_OK;const uint8_t*b=s->b.resource;size_t n=s->b.resource_bytes,o=s->sequence_offset;if(!span(n,o,0x20))return GH_ACTOR_MOTION_BOUNDS;const uint8_t*seq=b+o;uint8_t*p=s->b.model->root.bytes;if(memcmp(seq,"SEQ\0",4))return GH_ACTOR_MOTION_BOUNDS;uint32_t rate_bits;memcpy(&rate_bits,&rate,4);if(s->sequence_stage&&s->sequence_rate_bits!=rate_bits)return GH_ACTOR_MOTION_BUSY;
 if(!s->sequence_stage){if(w(p+0x418))return fail(f,0x2c7fd0,GH_ACTOR_MOTION_UNSUPPORTED);float time=rf(p+0x430),step=mul(mul(rf(p+0x444),rf(p+0x3a8)),s->b.work->phase569==1?mul(rate,.5f):rate);if(!isfinite(time)||!isfinite(step)||step<0)return fail(f,0x2c7fd0,GH_ACTOR_MOTION_UNSUPPORTED);s->sequence_time=time;s->sequence_window=step;s->sequence_rate_bits=rate_bits;
 /* Actual802C/8080 bug:418 is assigned only when ALREADYequal. OriginalNULL
  * therefore staysNULL and clears410 every invocation; never repair it. */
 if(!(h(p+0x434)&0x20)){memset(p+0x410,0,8);unsigned count=h(seq+10);size_t table=o+h(seq+8);if(seq[0x19]==1&&count&&(table<o||!span(n,table,(size_t)count*8)))return GH_ACTOR_MOTION_BOUNDS;if(count)put(p+0x440,0x3f800000);for(unsigned i=0;i<count;i++){uint8_t zero[8]={0};const uint8_t*r=seq[0x19]==1?b+table+i*8:zero;if((float)h(r)<=time&&time<(float)h(r+2)){float speed=rf(r+4);if(!isfinite(speed))return fail(f,0x2c7d18,GH_ACTOR_MOTION_UNSUPPORTED);memcpy(p+0x440,&speed,4);}}}
 if(h(seq+14)){sh(p+0x3a0,0);sh(p+0x3a2,0);sh(p+0x3a4,0);}s->sequence_index=0;s->sequence_pending=0;s->sequence_stage=1;}
 if(s->sequence_stage==1){unsigned count=h(seq+14);size_t table=o+h(seq+12);if(seq[0x1a]==1&&count&&(table<o||!span(n,table,(size_t)count*12)))return GH_ACTOR_MOTION_BOUNDS;while(s->sequence_index<count){if(!s->sequence_pending){uint8_t zero[12]={0};const uint8_t*r=seq[0x1a]==1?b+table+s->sequence_index*12:zero;float first=(float)h(r);if(!(first<=s->sequence_time&&s->sequence_time<add(first,s->sequence_window)&&rf(p+0x41c)!=s->sequence_time)){s->sequence_index++;continue;}unsigned program=h(r+2)+(r[8]&0x30)*16;sh(p+0x3a0,h(r+2));sh(p+0x3a2,r[8]);sh(p+0x3a4,h(r+4));s->pending_sound=(gh_motion_sound_request){.model=s->b.model,.actor=&s->b.model->root,.bank=(int16_t)r[8],.program=(int16_t)program};s->pending_sound.sequence_owner=s;s->pending_sound.sequence_record_index=s->sequence_index;memcpy(s->pending_sound.sequence_record,r,12);s->sequence_source_flags=r[6];s->sequence_variations=(uint16_t)h(r+4);s->sequence_pending=1;}gh_actor_motion_status e=sound(s,f);if(e)return e;}sh(p+0x3ac,0);s->sequence_stage=2;}
 if(s->sequence_stage==2){gh_actor_motion_status status=sequence_interval_flags(s,seq,f);if(status)return status;s->sequence_effect_gate=(uint8_t)(!(p[0x420]&1));s->sequence_stage=3;}
 if(s->sequence_stage==3){if(s->sequence_effect_gate){gh_actor_motion_status status=sequence_effects(s,seq,f);if(status)return status;}put(p+0x41c,w(p+0x430));put(p+0x3a8,w(p+0x440));s->sequence_stage=0;}
 return GH_ACTOR_MOTION_OK;}
gh_actor_motion_status gh_actor_motion_sequence_002c7fd0(gh_actor_motion*s,float rate,gh_static_transform_policy policy,uint32_t*f){if(!s||!s->bound||!s->complete||!s->b.model||!s->b.work||!f)return GH_ACTOR_MOTION_ARGUMENT;*f=0;if(policy!=GH_STATIC_BINARY32_REFERENCE||!isfinite(rate)||rate<0)return fail(f,0x2c7fd0,GH_ACTOR_MOTION_UNSUPPORTED);fenv_t env;if(feholdexcept(&env))return GH_ACTOR_MOTION_UNSUPPORTED;if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_ACTOR_MOTION_UNSUPPORTED;}gh_actor_motion_status e=body(s,rate,f);if(fesetenv(&env))return GH_ACTOR_MOTION_UNSUPPORTED;return e;}
