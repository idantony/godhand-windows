#include "game_actor_motion_r200_em29_368.h"
#include "game_actor_motion_r202_escort_death.h"
#include "game_actor_motion_r201_small_hurt.h"
#include "game_actor_motion_r201_wave_death.h"
#include "game_actor_motion_r200_em28_death.h"
#include "game_actor_motion_r205_carrier_small_hurt.h"
#include "game_actor_motion_r200_em1a_square.h"
#include "game_actor_motion_r200_em00_grab.h"
#include "game_actor_motion_md1_recoil.h"
#include "game_actor_motion_r200_square.h"
#include "game_actor_motion_r103_md2_jump_air.h"
#include "game_actor_motion_r100_launch.h"
#include "game_actor_motion_r103_twin_death.h"
#include "game_enemy_r700_body_air.h"
#include "game_actor_motion_r301_em71_square4.h"
#include "game_actor_motion_r203_partner_air.h"
#include "game_actor_motion_r700_em0f_grenade_air.h"
#include "game_actor_motion_r700_em0f_reverse44.h"
#include "game_actor_motion_r104_wall.h"
#include "game_actor_motion_r202_escort.h"
#include "game_actor_motion_step.h"
#include "game_actor_motion_r204_md2_locomotion.h"
#include "game_actor_motion_r204_unarmed_death.h"
#include "game_actor_motion_r300_md2_square_death.h"
#include "game_actor_motion_r303_em78_square_death.h"
#include "game_actor_motion_r300_md4_square_death.h"
#include "game_actor_motion_r204_3b7_death.h"
#include "game_enemy_r101_md3_square_death.h"
#include "game_effect_create.h"
#include "game_enemy_r402_short_grab.h"
#include "game_actor_motion_r701_em26_pair.h"
#include "game_actor_motion_r702_native.h"
#include "game_actor_motion_r302_death.h"
#include "game_enemy_late_death.h"
#include "game_actor_motion_r202_grab_receiver.h"
#include "game_actor_motion_r302_square.h"
#include "game_om3bb.h"
#include "game_enemy_row2.h"
#include "game_actor_motion_arena_boss.h"
#include "game_actor_matrix.h"
#include "game_actor_sequence.h"
#include "game_enemy_model.h"
#include "game_enemy_entry.h"
#include "game_enemy_damage.h"
#include "game_enemy_prop_fall.h"
#include "game_actor_motion_late19_death.h"
#include "game_actor_motion_r703_square_death.h"
#include "game_actor_motion_r804_weak_square_death.h"
#include "game_actor_motion_late_take.h"
#include "game_actor_motion_r806_counter70.h"
#include "game_actor_motion_r704_hold5e.h"
#include "game_actor_motion_late19_recoil.h"
#include "game_actor_motion_r702_lethal19.h"
#include "game_actor_motion_r702_take19_wall.h"
#include "game_actor_motion_r702_lethal19_death.h"
#include "game_actor_motion_r702_armed_body_death.h"
#include "game_actor_motion_r702_corpse19.h"
#include <string.h>
#include <math.h>
#include <fenv.h>
static uint32_t rd(const uint8_t*p){uint32_t x;memcpy(&x,p,4);return x;}
static unsigned half(const uint8_t*p){return p[0]|(unsigned)p[1]<<8;}
static void wr(uint8_t*p,uint32_t x){memcpy(p,&x,4);}
static float rf(const uint8_t*p){float x;memcpy(&x,p,4);return x;}
static void wf(uint8_t*p,float x){memcpy(p,&x,4);}
static float add(float a,float b){volatile float x=a+b;return x;}
static float sub(float a,float b){volatile float x=a-b;return x;}
static float mul(float a,float b){volatile float x=a*b;return x;}
static gh_actor_motion_status fail(uint32_t*f,uint32_t a){*f=a;return GH_ACTOR_MOTION_UNSUPPORTED;}
/* 255EB0 shares the two airborne rows between EM02 MD0 and MD1.
 * For the MD0 counter, only sample the issued call after the 307 hit. */
static int r100_md0_throw_sample(const gh_actor_motion *s)
{
  const gh_actor_model *m = s->b.model;
  const uint8_t *p = m->root.bytes;
  if (!s->b.work || s->b.work->room != 0x100 || m->root.size < 0x17c4 || half(p + 0x640) != 20 ||
      rd(p + 0x564) != 0x200 || p[0x1650] || p[0x2f7] || p[0x17c3] > 1 || rd(p + 0x17b4) != 10 ||
      s->flags != 2u * p[0x17c3] || s->start_frame_bits || s->motion.flags ||
      !gh_enemy_entry_model_is_default_counter(m) || !gh_enemy_entry_model_has_registered_resource(m))
    return 0;
  const unsigned before = rd(p + 0x17ac);
  if (!before || before > half(p + 0x548) || half(p + 0x54a) != (before > 10 ? before - 10 : 0))
    return 0;
  const gh_enemy_entry *e = m->enemy_entry;
  if (e->request.entry_number != 20 || e->request.dependency_flags || e->initialize.model.occurrence ||
      !e->published || e->resource.file_extent < 0x638 || s->b.resource != e->resource.bytes ||
      s->b.resource_bytes != e->resource.file_extent || s->motion.bytes != s->b.resource ||
      s->motion.size != s->b.resource_bytes || !s->sequence_valid ||
      !gh_actor_motion_matches_enemy_call(e, s, 2, 1, 0))
    return 0;
  const unsigned state = rd(p + 0x2f4);
  if (state == 0x10a01 && s->blend_frames == 3)
    return gh_r702_pair(&s->b, s->motion.offset, s->sequence_offset, 0x628);
  return (state == 0x30a01 || state == 0x20801) && !s->blend_frames &&
         gh_r702_pair(&s->b, s->motion.offset, s->sequence_offset, 0x630);
}
/* The completed invocation carries MOT, SEQ, mirror and blend across
 * the 0A -> 08 handoff. Reuse the same four-table selection as Move.
 * A weapon, room or placement is not part of 255EB0's sampling rule. */
static int retained_prop_sample(const gh_actor_motion *s)
{
  const gh_actor_model *model = s->b.model;
  const gh_enemy_entry *entry = model->enemy_entry;
  const gh_enemy_actor *enemy = gh_enemy_actor_from_entry(entry);
  const uint8_t *p = model->root.bytes;
  if (!enemy || !p || model->root.size < 0x1944 || p[0x2f7] || p[0x17c3] > 1 ||
      !gh_enemy_retains_take(enemy, p, 0x53, 10) || s->flags != 2u * p[0x17c3] ||
      !gh_enemy_entry_model_has_registered_resource(model) ||
      !gh_actor_motion_matches_enemy_call(entry, s, 2, 1, 0))
    return 0;
  const unsigned action = half(p + 0x2f4), phase = p[0x2f6];
  if (action != 0xa01 && action != 0x801)
    return 0;
  gh_enemy_prop_fall plan;
  if (!gh_enemy_prop_fall_plan(entry->b.boot_elf, entry->b.boot_elf_bytes, rd(p + 0x564), &plan))
    return 0;
  const int first = action == 0xa01 && phase == 1 && s->blend_frames == 3;
  const int second = !s->blend_frames &&
                     ((action == 0xa01 && phase == 3) || (action == 0x801 && (phase == 2 || phase == 4)));
  return (first || second) && gh_enemy_prop_bound_pair(&plan, second, s->b.resource, s->b.resource_bytes,
                                                       s->motion.offset, s->sequence_offset);
}

/* 255EB0 sets434 bit8 before both original samples. The two authored
 * nonloop clips use the existing complete sample/root-delta path. */
static int west_leap_sample(const gh_actor_motion *s)
{
 const gh_actor_model *m=s->b.model;const gh_title_player_view *root=&m->root;
 const uint8_t *p=root->bytes,*data=s->b.resource;const size_t n=s->b.resource_bytes;
 if(!data||n<0x638||!m->parts_ready||m->native_identity!=m||!m->work||m->work!=s->b.work||
    m->work->room!=0x100||root->size<0x17c4||root->original_vtable214!=0x4479c8||
    rd(p+0x214)!=0x4479c8||half(p+0x2fe)!=0x202||rd(p+0x564)!=0x203||
    half(p+0x640)!=19||p[0x1650]||rd(p+0x16c4)||p[0x2f7]||p[0x17c3]||
    s->flags||s->start_frame_bits||!s->sequence_valid||s->motion.bytes!=data||s->motion.size!=n||s->motion.flags)
  return 0;
 size_t row=SIZE_MAX;
 if(half(p+0x2f4)==0x0a01&&p[0x2f6]==1&&s->blend_frames==3)row=0x628;
 if(((half(p+0x2f4)==0x0a01&&p[0x2f6]==3)||
     (half(p+0x2f4)==0x0801&&p[0x2f6]==2))&&!s->blend_frames)row=0x630;
 if(row==SIZE_MAX||s->motion.offset!=rd(data+row)||s->sequence_offset!=rd(data+row+4))return 0;
 gh_motion_view clip;gh_bundle_entry md;
 return !gh_motion_open_mtb3(data,n,s->motion.offset,&clip)&&!clip.flags&&
    clip.frames==s->motion.frames&&clip.count==s->motion.count&&
    !gh_enemy_bundle_find(data,n,"MD",1,&md)&&m->script.bytes==md.bytes&&m->script.size==md.size;
}
/* Original24CCCC/24CCD4 keepsbit8 on this nonloop frontal reaction.
 * Both active rows use the complete existing SEQ/pose/rootdelta sampler. */
static int md0_front_square_sample(const gh_actor_motion *s)
{
 const gh_actor_model *m=s->b.model;const gh_title_player_view *root=&m->root;
 const uint8_t *p=root->bytes,*data=s->b.resource;const size_t n=s->b.resource_bytes;
 if(!p||!data||n<0x2e0||!m->parts_ready||m->native_identity!=m||!m->work||m->work!=s->b.work||
    root->size<0x17c4||root->original_vtable214!=0x4479c8||
    rd(p+0x214)!=0x4479c8||rd(p+0x2f4)!=0x00010001||
    !half(p+0x54a)||half(p+0x54a)>=0x8000||
    (rd(p+0x17b4)!=3&&rd(p+0x17b4)!=4&&rd(p+0x17b4)!=6)||p[0x17c3]||
    s->flags||s->start_frame_bits||s->blend_frames!=2||!s->sequence_valid||
    s->motion.bytes!=data||s->motion.size!=n||s->motion.flags)return 0;
 const int west=half(p+0x2fe)==0x202&&m->work->room==0x100&&rd(p+0x564)==0x200&&half(p+0x640)==8&&
    p[0x1650]==5&&!rd(p+0x16c4);
 const int exchanged=(gh_enemy_entry_model_is_r105_em27(m)||gh_enemy_entry_model_is_r103_balcony(m))&&
    m->motion_owner==s&&data==m->enemy_entry->resource.bytes&&n==m->enemy_entry->resource.file_extent&&
    !rd(p+0x6ec)&&gh_enemy_front_combo_debit(m->enemy_entry,rd(p+0x17ac),
        half(p+0x54a),rd(p+0x17b4),1);
 if(!west&&!exchanged)return 0;
 size_t row=SIZE_MAX;
 for(size_t at=0x2d0;at<=0x2d8;at+=8)
  if(s->motion.offset==rd(data+at)&&s->sequence_offset==rd(data+at+4)){row=at;break;}
 if(row==SIZE_MAX)return 0;
 gh_motion_view clip;gh_bundle_entry md;
 return !gh_motion_open_mtb3(data,n,s->motion.offset,&clip)&&!clip.flags&&
    clip.frames==s->motion.frames&&clip.count==s->motion.count&&
    !gh_enemy_bundle_find(data,n,"MD",0,&md)&&m->script.bytes==md.bytes&&m->script.size==md.size;
}
/* Original24CCCC sets bit8 on the registered default frontal hurt pairs.
 * Reuse the sampler only for the owner's actual nonloop MTB/SEQ and MD. */
static int registered_default_square_sample(const gh_actor_motion *s)
{
 const gh_actor_model *m=s->b.model;
 if(!gh_enemy_entry_model_is_default_counter(m))return 0;
 const gh_enemy_entry *entry=m->enemy_entry;const uint8_t *p=m->root.bytes,*data=s->b.resource;
 const size_t n=s->b.resource_bytes,extent=entry->resource.file_extent;
 const uint32_t power=rd(p+0x17b4),dependency=entry->request.dependency_kind;
 const int rear=rd(p+0x2f4)==0x00030001u;
 if((dependency!=0x200&&dependency!=0x202&&dependency!=0x203)||entry->request.dependency_flags||
    (dependency==0x202&&!gh_enemy_entry_model_has_registered_resource(m))||
    m->work!=s->b.work||data!=entry->resource.bytes||extent<(dependency==0x200?0x2e0u:0x784u)||n<extent||
    rd(p+0x6ec)||p[0x17b9]!=(dependency==0x200?1:0)||p[0x17ba]!=1||
    p[0x17bb]!=1||p[0x17bc]!=1||p[0x17bd]!=1||(!rear&&rd(p+0x2f4)!=0x00010001)||
    !half(p+0x54a)||half(p+0x54a)>=0x8000||(power!=3&&power!=4&&power!=6)||p[0x17c3]||
    s->flags!=(rear?0x40u:0u)||(rear?(s->start_frame_bits&&s->start_frame_bits!=0x41200000u):s->start_frame_bits)||s->blend_frames!=2||!s->sequence_valid||
    s->motion.bytes!=data||s->motion.size!=n||s->motion.flags)return 0;
 size_t row=SIZE_MAX;
 for(size_t at=rear?0x540:dependency==0x200?0x2d0:0x774;at<=(rear?0x540:dependency==0x200?0x2d8:0x77c);at+=8)
  if(s->motion.offset==rd(data+at)&&s->sequence_offset==rd(data+at+4)){row=at;break;}
 if(row==SIZE_MAX)return 0;
 gh_motion_view clip;gh_bundle_entry md;
 return !gh_motion_open_mtb3(data,extent,s->motion.offset,&clip)&&!clip.flags&&
    clip.frames==s->motion.frames&&clip.count==s->motion.count&&
    !gh_enemy_bundle_find(data,extent,"MD",entry->initialize.model.occurrence,&md)&&m->script.bytes==md.bytes&&m->script.size==md.size;
}
/* 11C348 sets bit8 after lethal damage while continuing the SAME borrowed
 * row520. Validate registry identity before touching a possibly retired owner. */
static int bound_grab_death(const gh_actor_motion *s,int paired)
{
 if(!s||!s->bound||!s->complete||!s->b.model||!s->b.work)return 0;
 const gh_actor_model *model=s->b.model;const uint8_t *p=model->root.bytes;
 if(!p||model->native_identity!=model||!model->bound||!model->parts_ready||
    model->work!=s->b.work||model->motion_owner!=s||model->enemy_entry||
    model->root.size<GH_TITLE_PLAYER_BYTES||model->root.original_vtable214!=0x41d220||
    rd(p+0x214)!=0x41d220||half(p+0x2fe)!=0x100||
    rd(p+0x2f4)!=(paired?0x00030801u:0x00010a01u)||half(p+0x54a)||
    s->flags||s->start_frame_bits||s->blend_frames!=(paired?3u:0u)||!s->sequence_valid)return 0;
 const gh_enemy_entry *entry=s->b.borrowed_resource_entry;void *registered=NULL;
 if(!entry||!s->b.borrowed_resource_pools||!s->b.borrowed_resource_handle||
    gh_room_object_lookup(s->b.borrowed_resource_pools,s->b.borrowed_resource_handle,
       GH_ROOM_OBJECT_ENEMY,entry,&registered)||registered!=&entry->object)return 0;
 const gh_actor_model *owner=s->b.borrowed_resource_owner;
 if(owner!=&entry->initialize.model.model||owner->work!=model->work||
    owner->pools!=s->b.borrowed_resource_pools||!gh_enemy_entry_model_is_registered(owner)||
    entry->handle!=s->b.borrowed_resource_handle||(entry->request.dependency_kind!=(paired?0x20au:0x200u)&&
       ((paired&&!gh_enemy_entry_model_is_md2_grab_lender(owner))||(!paired&&!gh_r402_short_lender(owner)&&
         !(owner->motion_owner&&gh_stage7_em24_short_binding(&owner->motion_owner->b))))))return 0;
 const gh_object_view *resource=&entry->resource;
 if(!resource->bytes||!resource->file_extent_known||resource->file_extent<(paired?0xc90u:0x528u)||
    resource->file_extent>resource->size||resource->bytes!=s->b.resource||
    resource->size!=s->b.resource_bytes||s->motion.bytes!=resource->bytes||
    s->motion.size!=resource->size||s->motion.offset!=rd(resource->bytes+(paired?0xc88:0x520))||
    s->sequence_offset!=rd(resource->bytes+(paired?0xc8c:0x524)))return 0;
 if(paired){
  gh_bundle_entry md;
  const unsigned occurrence=entry->initialize.model.occurrence;
  if((occurrence!=2&&!gh_enemy_entry_model_is_md2_grab_lender(owner))||
     gh_enemy_bundle_find(resource->bytes,resource->file_extent,"MD",occurrence,&md)||
     owner->script.bytes!=md.bytes||owner->script.size!=md.size)return 0;
 }
 gh_motion_view clip;
 return !gh_motion_open_mtb3(resource->bytes,resource->file_extent,s->motion.offset,&clip)&&
    clip.flags==s->motion.flags&&clip.frames==s->motion.frames&&clip.count==s->motion.count;
}
int gh_actor_motion_bound_short_grab_death(const gh_actor_motion *s)
{ return bound_grab_death(s,0); }
/* Original11BAF8 phase3 keeps its existing GetPlMotion(1) C88/C8C bind
 * after lethal damage sets bit8. No new clip or Begin is performed. */
int gh_actor_motion_bound_paired_grab_death(const gh_actor_motion *s)
{ return bound_grab_death(s,1); }
/* 11C608 case5 samples the already-bound GetPlMotion(9), after writing bit8.
 * Its remaining readset contains no lender: validate the captured resource
 * registration before reading the original810/814 pair. */
int gh_actor_motion_bound_long_grab_death(const gh_actor_motion *s)
{
 if(!s||!s->bound||!s->complete||!s->sequence_valid||!s->b.model||!s->b.work||
    !s->b.borrowed_resource_snapshot_known)return 0;
 const gh_actor_model *model=s->b.model;const uint8_t *p=model->root.bytes;
 const gh_object_view *r=&s->b.borrowed_resource_snapshot;
 const unsigned occurrence=s->b.borrowed_resource_occurrence;
 if(!p||model->native_identity!=model||!model->bound||!model->parts_ready||
    model->work!=s->b.work||model->motion_owner!=s||model->enemy_entry||
    model->root.size<GH_TITLE_PLAYER_BYTES||model->root.original_vtable214!=0x41d220||
    rd(p+0x214)!=0x41d220||half(p+0x2fe)!=0x100||rd(p+0x2f4)!=0x00050b01u||half(p+0x54a)||
    s->flags||s->start_frame_bits||s->blend_frames!=3||
    (occurrence!=1&&occurrence!=4)||!r->source.owner||!r->file_extent_known||
    r->file_extent<0x818||r->file_extent>r->size||r->bytes!=s->b.resource||r->size!=s->b.resource_bytes||
    gh_game_objects_validate_source(r->source.owner,&r->source,r->bytes,r->file_extent))return 0;
 gh_bundle_entry md;gh_motion_view clip;
 const gh_actor_motion_invocation *call=&s->original_call;
 return !gh_enemy_bundle_find(r->bytes,r->file_extent,"MD",occurrence,&md)&&
    md.bytes==s->b.borrowed_resource_md.bytes&&md.size==s->b.borrowed_resource_md.size&&
    s->motion.bytes==r->bytes&&s->motion.size==r->size&&
    s->motion.offset==rd(r->bytes+0x810)&&s->sequence_offset==rd(r->bytes+0x814)&&
    call->complete&&call->model==model&&call->work==s->b.work&&call->resource==r->bytes&&
    call->resource_bytes==r->size&&call->motion_offset==s->motion.offset&&
    call->candidate_offset==s->sequence_offset&&!call->start_frame_bits&&call->blend_frames==3&&
    !call->flags&&call->release_previous&&
    !gh_motion_open_mtb3(r->bytes,r->file_extent,s->motion.offset,&clip)&&!clip.flags&&
    clip.flags==s->motion.flags&&clip.frames==s->motion.frames&&clip.count==s->motion.count;
}
/* 25EC50 samples AT0B's registered EM00 standing-death row with bit8.
 * Authenticate the existing bind; this does not admit arbitrary state2 clips. */
static int r102_seven_standing_death_sample(const gh_actor_motion *s)
{
 const gh_actor_model *m=s->b.model;
 if(!m||!gh_enemy_entry_model_is_registered(m)||m->motion_owner!=s||!m->work||
    m->work->room!=0x102||m->root.size<0x17c4)return 0;
 const uint8_t *p=m->root.bytes;const gh_enemy_entry *entry=m->enemy_entry;
 const gh_object_view *r=&entry->resource;
 if(entry->request.object_kind!=0x202||entry->request.dependency_kind!=0x200||
    entry->request.entry_number!=7||entry->request.appearance||entry->request.flags||entry->request.dependency_flags||
    half(p+0x640)!=7||rd(p+0x564)!=0x200||p[0x1650]||rd(p+0x16c4)!=2||
    half(p+0x2f4)!=2||p[0x2f6]>1||p[0x2f7]||half(p+0x54a)||
    (rd(p+0x17b4)!=3&&rd(p+0x17b4)!=6)||r->kind!=0x202||!r->bytes||
    !r->file_extent_known||r->file_extent<0x348||r->file_extent>r->size||
    s->b.work!=entry->b.work||s->b.resource!=r->bytes||s->b.resource_bytes!=r->file_extent||
    !s->bound||!s->complete||!s->sequence_valid||s->flags||s->start_frame_bits||s->blend_frames!=5||
    s->motion.bytes!=r->bytes||s->motion.size!=r->file_extent)return 0;
 for(size_t row=0x338;row<=0x340;row+=8)
  if(s->motion.offset==rd(r->bytes+row)&&s->sequence_offset==rd(r->bytes+row+4))return 1;
 return 0;
}
/* 25E790's default dependency branch binds338/340, then writes434 bit8
 * before moveMotion. Authenticate that completed original call and its live
 * resource/MD owner; placement and home mode are not original read fields. */
static int registered_default_standing_death_sample(const gh_actor_motion *s)
{
 const gh_actor_model *m=s->b.model;
 if(!gh_enemy_entry_model_has_registered_resource(m)||m->motion_owner!=s)return 0;
 const gh_enemy_entry *entry=m->enemy_entry;const gh_object_view *r=&entry->resource;
 const uint8_t *p=m->root.bytes;const gh_actor_motion_invocation *call=&s->original_call;
 /*25E790 has already released488 and bound338/340 before setting
  * sample bit8. Validate the new death C1 below, never require the old
  * pre-pickup clip to remain bound during a resumed death sample. */
 const int r102_exchange = m->work && m->work->room == 0x102 && entry->request.entry_number == 4 &&
                           gh_enemy_entry_model_is_placed_em27(m) && !rd(p + 0x6ec) &&
                           !entry->initialize.model.occurrence && rd(p + 0x1648) == 0x200u &&
                           (rd(p + 0x164c) & 1u) && p[0x17b9] == 2 && p[0x17ba] == 2 && p[0x17bb] == 1 &&
                           p[0x17bc] == 2 && p[0x17bd] == 2;
 const int wave4_square = gh_enemy_entry_model_is_r101_wave4(m) && !rd(p + 0x6ec) &&
                          (rd(p + 0x17b4) == 3 || rd(p + 0x17b4) == 6) && p[0x17bd] == 2 &&
                          !s->b.borrowed_resource_owner && !s->b.borrowed_resource_entry &&
                          !s->b.borrowed_resource_pools && !s->b.borrowed_resource_handle &&
                          !s->b.borrowed_resource_snapshot_known;
 const int exchanged = (wave4_square || r102_exchange || gh_enemy_entry_model_is_r105_em27(m)) &&
                       gh_enemy_entry_has_exchange_item(entry) && rd(p + 0x564) == 0x227 &&
                       p[0x17c3] <= 1 && rd(p + 0x17ac) && rd(p + 0x17ac) <= rd(p + 0x17b4) &&
                       (rd(p + 0x17b4) == 3 || rd(p + 0x17b4) == 4 || rd(p + 0x17b4) == 6);
 /*R802's genuine Give2E lethal receipt uses the same original
  *25E790338/340 table. Preserve all completed-call/clip checks below. */
 const int r802_body = gh_r802_take19_binding(&s->b) && entry->request.dependency_kind == 0x23a &&
                       gh_enemy_r702_body_retained(gh_enemy_actor_from_entry(entry));
 /* The R101 card carrier and R103 MD0 and MD1 reach 25E790 through a paid Square
  * death entry. The registered own-MD identity is independent of the
  * released attack C1; retain every new death-C1/clip check below. */
 const int card_carrier = !rd(p + 0x6ec) && rd(p + 0x560) == 0x3e3 && half(p + 0x640) == 9 &&
                          p[0x17c3] <= 1 && rd(p + 0x17b4) == 3 &&
                          gh_effect_registered_r101_em27_short_owner(m, &entry->object.view);
 const int paid_square = (card_carrier || gh_actor_motion_registered_arena_md0_counter(&s->b) ||
                          (entry->initialize.model.occurrence == 1 && p[0x17c3] <= 1 &&
                           gh_actor_motion_registered_arena_deflect(&s->b))) &&
                         !s->b.borrowed_resource_owner && !s->b.borrowed_resource_entry &&
                         !s->b.borrowed_resource_pools && !s->b.borrowed_resource_handle &&
                         !s->b.borrowed_resource_snapshot_known && rd(p + 0x17ac) &&
                         rd(p + 0x17ac) <= rd(p + 0x17b4) &&
                         (rd(p + 0x17b4) == 3 || rd(p + 0x17b4) == 4 || rd(p + 0x17b4) == 6);
 if ((!exchanged && !r802_body && !paid_square &&
      (!gh_enemy_entry_model_is_default_counter(m) || entry->request.dependency_flags)) ||
     rd(p + 0x2f4) != 0x00010002u || half(p + 0x54a) || r->file_extent < 0x348 || s->b.work != m->work ||
     s->b.resource != r->bytes || s->b.resource_bytes != r->file_extent || !s->bound || !s->complete ||
     !s->sequence_valid || s->start_frame_bits || s->blend_frames != 5 ||
     s->flags != (p[0x17c3] ? 2u : 0u) || s->motion.bytes != r->bytes || s->motion.size != r->file_extent ||
     s->motion.flags || !call->complete || !call->release_previous || call->model != m ||
     call->work != m->work || call->resource != r->bytes || call->resource_bytes != r->file_extent ||
     call->motion_offset != s->motion.offset || call->candidate_offset != s->sequence_offset ||
     call->start_frame_bits || call->blend_frames != 5 || call->flags != s->flags)
   return 0;
 int row_known=0;
 for(size_t row=0x338;row<=0x340;row+=8)
  if(s->motion.offset==rd(r->bytes+row)&&s->sequence_offset==rd(r->bytes+row+4))row_known=1;
 gh_motion_view clip;
 return row_known&&!gh_motion_open_mtb3(r->bytes,r->file_extent,s->motion.offset,&clip)&&
    !clip.flags&&clip.frames==s->motion.frames&&clip.count==s->motion.count;
}
/* 1B83E8/1B840C retain bit8 on cOmbb's own MOT0 while it burns. */
static int registered_om3bb_sample(const gh_actor_motion *s)
{
 const gh_actor_model *model=s->b.model;
 const gh_om_object *object=gh_om3bb_registered_owner(model,NULL);
 if(!object)return 0;
 const gh_om3bb_state *fire=(const gh_om3bb_state *)object->initialization;
 const uint8_t *p=model->root.bytes;
 if(&fire->motion!=s||model->motion_owner!=s||!s->bound||!s->complete||s->flags||
    s->start_frame_bits||s->blend_frames||s->sequence_valid||s->sequence_offset!=SIZE_MAX||
    p[0x2f4]||p[0x2f6]!=3||s->b.work!=model->work||
    s->b.resource!=object->resource.bytes||s->b.resource_bytes!=object->resource.file_extent||
    s->b.borrowed_resource_owner||s->b.borrowed_resource_entry||s->b.borrowed_resource_snapshot_known||
    !fire->clip.bytes||s->motion.offset!=fire->clip.offset||
    fire->clip.bytes!=object->resource.bytes+fire->clip.offset)return 0;
 gh_motion_view clip;
 return !gh_motion_open_mtb3(object->resource.bytes,object->resource.file_extent,fire->clip.offset,&clip)&&
   clip.frames==s->motion.frames&&clip.count==s->motion.count&&clip.flags==s->motion.flags;
}
static unsigned motion_flags_allowed(const gh_actor_motion *s){
 const gh_actor_model *model=s->b.model;
 const uint8_t *p=model->root.bytes;
 const unsigned admitted=gh_actor_motion_begin_flags(&s->b)|(s->flags&2u);
 /* 11CDA4..11CDB4 raises bit8 on PL00 0C phase5 before 157C18.
  * Preserve the authenticated lender and the original 1024/1028 C1. */
 if (rd(p + 0x2f4) == 0x00050c01u && s->bound && s->complete && s->sequence_valid &&
     s->original_call.complete && s->original_call.release_previous && s->original_call.model == model &&
     s->original_call.work == s->b.work && s->original_call.resource == s->b.resource &&
     s->original_call.resource_bytes == s->b.resource_bytes &&
     s->original_call.motion_offset == s->motion.offset &&
     s->original_call.candidate_offset == s->sequence_offset &&
     s->original_call.start_frame_bits == s->start_frame_bits &&
     s->original_call.blend_frames == s->blend_frames && s->original_call.flags == s->flags &&
     gh_r701_em26_pair_parameters(&s->b, s->motion.offset, s->sequence_offset, s->start_frame_bits,
                                  s->blend_frames, s->flags))
   return admitted | 8u;
 /*1168D8..1168E8 raises434:8 on PL00 trap37's own8F8 C1. */
 if (rd(p + 0x2f4) == 0x00053700u && model->root.size >= GH_TITLE_PLAYER_BYTES &&
     model->native_identity == model && !model->enemy_entry && model->ready && model->parts_ready &&
     s->b.work && s->b.work->room == 0x700 && model->work == s->b.work &&
     model->root.original_vtable214 == 0x41d220 && rd(p + 0x214) == 0x41d220 &&
     (rd(p + 0x2fc) >> 16) == 0x100 && s->bound && s->complete && s->sequence_valid &&
     !s->start_frame_bits && !s->blend_frames && !s->flags && s->b.resource &&
     s->b.resource_bytes >= 1990496u && !s->b.borrowed_resource_owner && !s->b.borrowed_resource_entry &&
     !s->b.borrowed_resource_pools && !s->b.borrowed_resource_handle &&
     !s->b.borrowed_resource_snapshot_known && s->motion.offset == rd(s->b.resource + 0x8f8) &&
     s->sequence_offset == rd(s->b.resource + 0x8fc) && s->original_call.complete &&
     s->original_call.release_previous && s->original_call.model == model &&
     s->original_call.work == s->b.work && s->original_call.resource == s->b.resource &&
     s->original_call.resource_bytes == s->b.resource_bytes &&
     s->original_call.motion_offset == s->motion.offset &&
     s->original_call.candidate_offset == s->sequence_offset && !s->original_call.start_frame_bits &&
     !s->original_call.blend_frames && !s->original_call.flags) {
   gh_bundle bundle;
   gh_bundle_entry md;
   if (!gh_bundle_open(s->b.resource, 1990496u, &bundle) && !gh_bundle_find(&bundle, "MD", 0, &md) &&
       md.bytes == model->script.bytes && md.size == model->script.size)
     return admitted | 8u;
 }
 if(gh_r703_square_death_row(s))return admitted|8u;
 /* 25E790 sets 434:8 after binding the EM79 ACC/AD4 death clip. */
 if(gh_r804_weak_square_death_bound(s))return admitted|8u;
 if(registered_om3bb_sample(s)||gh_late_bound_death(s))return admitted|8u;
 /* 25EC50/25EC6C sets bit8 before sampling this exact native death C1. */
 if(gh_r204_md2_locomotion_bound(s))return admitted|8u;
 if(rd(p+0x2f4)==0x10002u&&gh_r300_md4_square_death_bound(s))return admitted|8u;
 if(rd(p+0x2f4)==0x10002u&&gh_r300_md2_square_death_bound(s))return admitted|8u;
 if(rd(p+0x2f4)==0x10002u&&gh_r303_em78_square_death_bound(s))return admitted|8u;
 if(rd(p+0x2f4)==0x10002u&&gh_r204_unarmed_death_bound(s))return admitted|8u;
 if(rd(p+0x2f4)==0x10002u&&gh_r204_3b7_death_bound(s))return admitted|8u;
 /*24D400 raises the same root bit for the registered paid2BEC call. */
 if(gh_em56_short_rear_call(s))return admitted|8u;
 /*24C7BC selects one of3300/3308/3310;24CCD4 sets434:8. */
 if(gh_em64_front_take_step_row(s))return admitted|8u;
 /* 24C3C8 and 24DA80 raise root bit 8 for a paid EM56 front hit. */
 if ((rd(p + 0x2f4) == 0x10001u || rd(p + 0x2f4) == 0x10101u) &&
     gh_em56_front_parameters(&s->b, s->motion.offset, s->sequence_offset, s->start_frame_bits,
                              s->blend_frames, s->flags) &&
     gh_actor_motion_matches_enemy_call(model->enemy_entry, s, 2, 1, 0))
   return admitted | 8u;
 /*25EC50 sets434:8 before sampling the real25EA24 standing C1.
  *This death came from239184's certified escape, not a Take19 ledger. */
 if (rd(p + 0x2f4) == 0x10002u && gh_r704_hold_death_binding(&s->b) && gh_r704_hold_bound(s, 0x3988) &&
     !(s->motion.flags & 1u))
   return admitted | 8u;
 /* 25B158 raises the same root-motion flag while sampling the native
  * EM76 stagger. Bind it to the original MD0 pair and completed C1. */
 if (rd(p + 0x2f4) == 0x11901u && model->root.size >= 0x1978 && model->work && (model->work->room == 0x700 || model->work->room == 0x401)) {
   const gh_late_boss *boss = gh_late_take_profile(model);
   if (boss && (boss->dependency == 0x275 || boss->dependency == 0x276) && s->b.resource_bytes >= 0x237c &&
       gh_actor_motion_matches_enemy_call(model->enemy_entry, s, 0, 1, 0) && !s->blend_frames &&
       s->motion.offset == rd(s->b.resource + 0x2374) && s->sequence_offset == rd(s->b.resource + 0x2378) &&
       s->motion.frames == 32 && !(s->motion.flags & 1u))
     return admitted | 8u;
 }
 /* A genuine retained OM364 blast keeps its own EAC/EBC/A78 C1
  *through the floor phase update; do not substitute EB4's Take2E ledger. */
 if ((gh_r700_em0f_grenade_air_row(s) ||
      (half(p + 0x2f4) == 0xd01 &&
       gh_r700_em0f_grenade_air_parameters(&s->b, s->motion.offset, s->sequence_offset, s->start_frame_bits,
                                           s->blend_frames, s->flags) &&
       gh_actor_motion_matches_enemy_call(model->enemy_entry, s, 2, 1, 0))) &&
     gh_enemy_r700_grenade_retained(gh_enemy_actor_from_entry(model->enemy_entry)))
   return admitted | 8u;
 if(gh_r103_twin_dead_bound(s))return admitted|8u;
 if(gh_r103_jump_air_bound(s)||gh_opening_air_bound(s))return admitted|8u;
 /* 254450 raises434:8 on the issued native208/21C flight and floor C1. */
 if(half(p+0x2f4)==0x801&&p[0x2f7]==1&&p[0x2f6]<=5&&
    gh_r203_partner_air_row(s))return admitted|8u;
 if(gh_r700_em0f_reverse44_clip(s))return admitted|8u;
 if(gh_em56_air_parameters(&s->b,s->motion.offset,s->sequence_offset,s->start_frame_bits,s->blend_frames,s->flags)&&
    gh_actor_motion_matches_enemy_call(model->enemy_entry,s,2,1,0))return admitted|8u;
 if(gh_em56_recover_row(s))return admitted|8u;
 /* 254450 raises root bit 8 before both flight and landing samples. */
 if (half(p + 0x2f4) == 0x801 && p[0x2f7] == 4 && p[0x2f6] >= 1 && p[0x2f6] <= 3 &&
     gh_r301_em71_square4_row(s) == (p[0x2f6] == 3 ? 0xebc : 0xeb4))
   return admitted | 8u;
 if (gh_r700_body_air_parameters(&s->b, s->motion.offset, s->sequence_offset, s->start_frame_bits,
                                 s->blend_frames, s->flags, 1) &&
     gh_actor_motion_matches_enemy_call(model->enemy_entry, s, 2, 1, 0))
   return admitted | 8u;
 if(gh_em56_deflect_clip(s))return admitted|8u;
 /*24C3C8 raises434:8 before its first157C18 sample. */
 if(gh_r200_em00_short_catch_bound(s))return admitted|8u;
 if(gh_r201_wave_grab_parameters(&s->b,s->motion.offset,s->sequence_offset,s->start_frame_bits,s->blend_frames,s->flags)&&
    gh_actor_motion_matches_enemy_call(model->enemy_entry,s,2,1,0))return admitted|8u;
 if(gh_r200_square_recoil_bound(s)||gh_r200_em1a_square_front_bound(s))return admitted|8u;
 if(gh_r200_em29_368_wait_bound(s))return admitted|8u;
 if(gh_r205_carrier_small_bound(s)&&rd(p+0x2f4)==0x10001u)return admitted|8u;
 if(gh_r200_em28_death_bound(s))return admitted|8u;
 if(gh_r200_em1a_square_death_bound(s))return admitted|8u;
 if(gh_late19_bound_death(s))return admitted|8u;
 if(gh_r702_corpse19_bound(s))return admitted|8u;
 if(gh_r702_armed_body_bound_death(s))return admitted|8u;
 if(gh_r702_19_bound_death(s))return admitted|8u;
 if(gh_r702_19_bound_wall(s)||gh_r702_19_wall_tail(s))return admitted|8u;
 if(gh_r702_19_bound_recoil(s)||gh_r702_19_landing_tail(s))return admitted|8u;
 if(gh_late19_bound_recoil(s)||gh_late19_bound_wall(s))return admitted|8u;
 if(s->b.borrowed_resource_snapshot_known&&model->root.size>=GH_TITLE_PLAYER_BYTES&&
    half(p+0x2f4)==0x0b01u&&p[0x2f6]==5)
  return admitted|(gh_actor_motion_bound_long_grab_death(s)?8u:0u);
 /* 11D140..11D14C marks PL00's borrowed clip after the lethal cue,
  * fade and score. The clip continues sampling until 11D078 signals exit. */
 if(model->root.size>=GH_TITLE_PLAYER_BYTES&&rd(p+0x2f4)==0x00010d01u&&
    !half(p+0x54a)&&!rd(p+0x15b0)&&gh_actor_motion_bound_devil_hold(s))
  return admitted|8u;
 if(admitted&2u)return admitted|8u;
 /* The two aerial attacks set bit 8 on an active clip. Gravity or
  * ground contact can advance 0C to its next phase before that sample. */
 if (model->enemy_entry && s->b.work && (half(p + 0x2f4) == 0xc00 || half(p + 0x2f4) == 0xd00) &&
     !p[0x2f7] &&
     (gh_r202_escort_model(model, &model->enemy_entry->object.view) ||
      gh_r206_wall_jump_model(model, &model->enemy_entry->object.view) ||
      /* Native EM24 has the same 216078/216760 airborne sample even
      * when 276468 selects the unmirrored side. */
      (gh_r700_em24_0c_owner(&s->b) && s->flags == 2u * p[0x17c3])) &&
     s->b.resource_bytes>=0x1658&&gh_actor_motion_matches_enemy_call(model->enemy_entry,s,gh_r700_em24_0c_owner(&s->b)?2u:0u,1,0)&&
    s->blend_frames==3) {
   const unsigned phase = p[0x2f6];
   if (p[0x2f5] == 0xd) {
     if (phase == 3 && s->motion.offset == rd(s->b.resource + 0x164c) &&
         (s->sequence_offset == rd(s->b.resource + 0x1650) ||
          s->sequence_offset == rd(s->b.resource + 0x1654)))
       return admitted | 8u;
   } else {
     if ((phase == 3 || phase == 4 || phase == 6) && s->motion.offset == rd(s->b.resource + 0x1624) &&
         s->sequence_offset == rd(s->b.resource + 0x1628))
       return admitted | 8u;
     if ((phase == 4 || phase == 7) && s->motion.offset == rd(s->b.resource + 0x1634) &&
         s->sequence_offset == rd(s->b.resource + 0x1638))
       return admitted | 8u;
   }
 }
 if(gh_actor_motion_bound_r104_square_death(s))return admitted|8u;
 if (gh_actor_motion_bound_front_hit(s))
   return admitted | 8u;
 /* 25EC50's bit8 also belongs to the registered R400/MD1 death C1.
  * Authenticate the issued native call and both original1338/1340 pairs. */
 if (s->b.work && s->b.work->room == 0x400 && model->enemy_entry &&
     model == &model->enemy_entry->initialize.model.model && model->root.size >= 0x1898 &&
     gh_enemy_r400_em10_model(&model->enemy_entry->request, rd(p + 0x564), NULL) &&
     !model->enemy_entry->request.flags && gh_enemy_entry_model_has_registered_resource(model) &&
     half(p + 0x640) == model->enemy_entry->request.entry_number && rd(p + 0x2f4) == 0x10002u &&
     !half(p + 0x54a) && rd(p + 0x17ac) && rd(p + 0x17ac) <= 3 && rd(p + 0x17b4) == 3 && !p[0x17c3] &&
     !s->flags && !s->start_frame_bits && s->blend_frames == 5 &&
     s->b.resource == model->enemy_entry->resource.bytes && s->b.resource_bytes == 3634176u &&
     gh_actor_motion_matches_enemy_call(model->enemy_entry, s, 2, 1, 0) &&
     ((s->motion.offset == rd(s->b.resource + 0x1338) &&
       s->sequence_offset == rd(s->b.resource + 0x133c)) ||
      (s->motion.offset == rd(s->b.resource + 0x1340) && s->sequence_offset == rd(s->b.resource + 0x1344))))
   return admitted | 8u;

 /*25EC50's bit8 belongs to the actual R201 EM08 native205 death
  * C1 as well. Keep the real paid3 ledger and current invocation. */
 if (gh_r201_pair205_death_model(model) && gh_r202_escort_bound_death(s) && rd(p + 0x2f4) == 0x10002u &&
     gh_actor_motion_matches_enemy_call(model->enemy_entry, s, 0, 1, 0))
   return admitted | 8u;
 if(gh_r201_wave_death_bound(s)&&rd(p+0x2f4)==0x10002u)return admitted|8u;
 /* R202 marks both the standing hit and standing death with bit 8.
  * Verify the issued C1 and HP transition before sampling either clip. */
 if(s->b.work&&s->b.work->room==0x202&&model->enemy_entry&&
    (gh_actor_motion_r202_entry_owner(&s->b)||gh_r202_escort_model(model,&model->enemy_entry->object.view))&&
    gh_actor_motion_matches_enemy_call(model->enemy_entry,s,2,1,0)&&
    !s->flags&&!p[0x17c3]&&rd(p+0x17b4)==3){
  const uint32_t mode=rd(p+0x2f4),hp=half(p+0x54a),saved=rd(p+0x17ac);
  const int lethal=mode==0x10002&&!hp&&saved&&saved<=3&&s->blend_frames==5;
  const int live=mode==0x10001&&hp&&saved==hp+3&&saved<=half(p+0x548)&&s->blend_frames==2;
  if(lethal||live){
   const int escort=model->enemy_entry->request.entry_number!=0;
   const size_t first=escort?(lethal?0x1760:0x1680):(lethal?0xacc:0x9b0);
   const size_t last=first+((escort||lethal)?8:16);
   if(s->b.resource_bytes<last+8)return admitted;
   for(size_t row=first;row<=last;row+=8)
    if(s->motion.offset==rd(s->b.resource+row)&&s->sequence_offset==rd(s->b.resource+row+4))return admitted|8u;
  }
 }
 /* EM0B uses the same bit during both standing reactions. Only the
  * live issued C1 with its matching MOT/SEQ pair can sample it. */
 if(s->b.work&&s->b.work->room==0x203&&
    ((gh_actor_motion_r203_em0b_binding(&s->b)&&(rd(p+0x2f4)==0x10001||rd(p+0x2f4)==0x10002))||
     ((gh_actor_motion_r203_em08_binding(&s->b)||gh_actor_motion_r203_em1c_binding(&s->b))&&rd(p+0x2f4)==0x10002))&&
    gh_actor_motion_matches_enemy_call(model->enemy_entry,s,2,1,0)&&
    gh_actor_motion_parameters_supported(&s->b,s->motion.offset,s->sequence_offset,
      s->start_frame_bits,s->blend_frames,s->flags))return admitted|8u;
 if(gh_r302_bound_death(s)&&rd(p+0x2f4)==0x10002&&
    gh_actor_motion_matches_enemy_call(model->enemy_entry,s,2,1,0))return admitted|8u;
 /* 25EC50 sets bit 8 before advancing the bound standing death clip. */
 if(gh_actor_motion_bound_short_grab_death(s)||gh_actor_motion_bound_paired_grab_death(s)||gh_actor_motion_bound_em0a_standing_death(s)||
    r102_seven_standing_death_sample(s)||registered_default_standing_death_sample(s))return admitted|8u;
 if(gh_actor_motion_registered_em0a_recoil(&s->b)||gh_actor_motion_bound_em00_recoil(s)||
    gh_actor_motion_bound_em27_recoil(s)||gh_actor_motion_bound_md1_recoil(s)||
    gh_actor_motion_bound_wave4_blast(s)||
    gh_actor_motion_bound_arena_recoil(s)||gh_actor_motion_bound_arena_death(s)||
    ((p[0x2f6]==3||p[0x2f6]==5)&&(gh_actor_motion_bound_arena_wall(s)||gh_actor_motion_bound_md1_wall(s)||
      gh_actor_motion_bound_em27_wall(s)))||
    (p[0x2f5]==9&&p[0x2f6]<=2&&gh_actor_motion_bound_em00_air_recovery(s))||
    ((p[0x2f6]==3||p[0x2f6]==5)&&(gh_actor_motion_bound_em00_wall(s)||gh_actor_motion_bound_r104_wall(s))))
  return admitted|8u;
 if(s->motion.bytes==s->b.resource&&s->sequence_valid&&
    gh_actor_motion_registered_em0a_wall_clip(&s->b,s->motion.offset,s->sequence_offset))
  return admitted|8u;
 if(gh_actor_motion_registered_em0a_fall(&s->b)){
  const size_t row=p[0x2f6]<=1?0xb4c:0xb54;
  if(s->motion.bytes==s->b.resource&&s->sequence_valid&&
     s->motion.offset==rd(s->b.resource+row)&&s->sequence_offset==rd(s->b.resource+row+4))
   return admitted|8u;
 }
 if(gh_actor_motion_registered_em0a_recover(&s->b)&&s->motion.bytes==s->b.resource&&s->sequence_valid){
  static const size_t rows[]={0xa70,0xb04,0xb0c,0xb14};
  for(unsigned i=0;i<4;++i)if(s->motion.offset==rd(s->b.resource+rows[i])&&
     s->sequence_offset==rd(s->b.resource+rows[i]+4))return admitted|8u;
 }
 /* Original 24C3C8 sets 434 bit 8 for the ordinary frontal reaction.
  * Sample tests bit 2, sequence tests bit 20, and advance tests 1/4/10. */
 if(model->root.size<0x568)return 0x40u;
 const unsigned kind=half(p+0x2fe);
 const uint32_t dependency=rd(p+0x564);
 /* 24C3C8 samples the same weak frontal rows on a native 220
  * resource after 260054 selected the transformed dependency. */
 if (kind == 0x220 &&
     (dependency == 0x220 ||
      ((dependency == 0x221 || dependency == 0x222) && model->work && model->work->room == 0x200 &&
       model->enemy_entry && model->enemy_entry->request.dependency_kind == dependency &&
       gh_enemy_entry_has_registered_transform_resource(model->enemy_entry))) &&
     rd(p + 0x2f4) == 0x10001u && gh_actor_motion_bound_transform_front(s, 0))
   return admitted | 8u;
 /* 259928 holds bit 8 for the grounded wave through the last sample. */
 if(rd(p+0x2f4)==0x11301u&&gh_actor_motion_bound_landed_wave(s))return admitted|8u;
 if(model->work&&model->work->room==0x103){
  if(kind==0x204&&p[0x2f5]==8&&(p[0x2f6]==1||p[0x2f6]==2||p[0x2f6]==4)&&
     gh_actor_motion_bound_twin_radial(s))return admitted|8u;
  if(kind==0x204&&dependency==0x227&&md0_front_square_sample(s))return admitted|8u;
  if(kind==0x204&&dependency==0x20a&&rd(p+0x2f4)==0x10001u&&
     gh_actor_motion_bound_arena_md2_front(s))return admitted|8u;
  if(kind==0x204&&model->root.original_vtable214==0x4479c8&&
     model->root.size>0x1650&&p[0x2f4]==1&&(!p[0x2f5]||p[0x2f5]==3||p[0x2f5]==4)){
   const unsigned stamp=half(p+0x640);
   const unsigned appearance=p[0x1650];
   /* 25002C and 251614 set the same bit for the two original boss recoil clips. */
   if((!p[0x2f5]&&appearance==24&&((dependency==0x200&&(stamp==2||stamp==3))||
       (dependency==0x203&&(stamp==6||stamp==7))))||
      (appearance==15&&((dependency==0x214&&stamp==0)||(dependency==0x215&&stamp==1))))
    return 0x48u;
  }
  /* The lethal 11D4B0 and 11C608 phases set bit 8 before moveMotion. */
  if(kind==0x100&&model->root.original_vtable214==0x41d220&&p[0x2f4]==1&&
     ((p[0x2f5]==0xf&&p[0x2f6]==1)||(p[0x2f5]==0xb&&p[0x2f6]==5))&&
     !half(p+0x54a))return 0x48u;
 }
 /* 11BF20 sets the same bit in the original lethal R104 hold clip. */
 if(kind==0x100&&model->work&&(model->work->room==0x104||gh_actor_motion_bound_r202_pair(s))&&
    model->root.original_vtable214==0x41d220&&half(p+0x2f4)==0x0901&&
    p[0x2f6]==3&&!p[0x2f7]&&!half(p+0x54a))return 0x48u;
 /* 11C608's paired lethal clip sets the original sample bit before Step. */
 if(kind==0x100&&model->work&&model->work->room==0x100&&
    model->root.original_vtable214==0x41d220&&half(p+0x2f4)==0x0b01&&
    p[0x2f6]==5&&!half(p+0x54a))return 0x48u;
 /* The dep0250 frontal Give07 reaction reaches the same original bit 8 write. */
 if(kind==0x203&&dependency==0x250&&model->work&&model->work->room==0x104&&
    model->root.original_vtable214==0x4479c8&&model->root.size>0x1651&&
    rd(p+0x1644)==0x80000&&!half(p+0x640)&&!p[0x1650]&&!p[0x1651]&&
    p[0x2f4]==1&&p[0x2f6]==1&&!p[0x2f7]&&
    /* 25002C raises bit 8 for the same 0301 flight after Give19. */
    (!p[0x2f5]||(p[0x2f5]==3&&model->root.size>=0x17b8&&
      (rd(p+0x17b4)==80||((rd(p+0x16d0)&0x1000u)&&gh_r104_critical_recoil(s))))))return 0x48u;
 /* 25002C sets bit8 before 157C18 for the genuine live 0301 recoil.
  * It is a sample/advance flag, independent of the random mirror bit2. */
 if(kind==0x201&&dependency==0x21a&&model->work&&model->work->room==0x200&&
    model->root.original_vtable214==0x4479c8&&model->root.size>=0x17b8&&
    !half(p+0x640)&&!p[0x1650]&&half(p+0x54a)>0&&half(p+0x54a)<0x8000u&&
    half(p+0x2f4)==0x0301&&p[0x2f6]>=1&&p[0x2f6]<=3&&!p[0x2f7]&&
    rd(p+0x17b4)==80&&(rd(p+0x16d0)&0x1000u))return 0x48u;
 /* 254C8C sets sample bit 8 while the Stage 2 catapult victim is airborne. */
 if (dependency == 0x202 && gh_r200_square_resource(&s->b) && half(p + 0x2f4) == 0x801 && p[0x2f7] == 2 &&
     p[0x2f6] >= 1 && p[0x2f6] <= 5 && rd(p + 0x17b4) == 20 && rd(p + 0x17ac) == half(p + 0x54a) + 20u &&
     s->blend_frames == 3 && !s->start_frame_bits && s->flags == 2u * p[0x17c3] &&
     gh_actor_motion_matches_enemy_call(model->enemy_entry, s, 2, 1, 0)) {
   const unsigned row = 0x5b8u + 8u * ((p[0x2f6] - 1u) / 2u);
   if (s->motion.offset == rd(s->b.resource + row) && s->sequence_offset == rd(s->b.resource + row + 4))
     return admitted | 8u;
 }
 if(kind==0x201&&dependency==0x21a&&model->work&&model->work->room==0x200&&
    model->root.original_vtable214==0x4479c8&&model->root.size>=0x17b8&&!half(p+0x640)&&
    half(p+0x2f4)==0x0801&&p[0x2f7]==2&&p[0x2f6]<=4&&rd(p+0x17b4)==20)
  return 0x48u;
 if(gh_r201_small_hurt_bound(s)&&rd(p+0x2f4)==0x10001u)return admitted|8u;
 if(kind==0x270&&rd(p+0x2f4)==0x10002u&&gh_r101_md3_square_death_row(s))return admitted|8u;
 if(kind!=0x202)return 0x40u;
 /* 25FA18 sets the same sample bit for the R100 transform death clip. */
 if(model->root.size>=0x642&&dependency==0x200&&half(p+0x640)==8&&
    model->work&&(uint16_t)model->work->room==0x100&&p[0x2f4]==2&&p[0x2f5]==3)
  return 0x48u;
 if(gh_r101_md3_square_death_row(s)&&rd(p+0x2f4)==0x10002u)return admitted|8u;
 if(r100_md0_throw_sample(s))return admitted|8u;
 if(retained_prop_sample(s))return admitted|8u;
 if(west_leap_sample(s)||md0_front_square_sample(s)||registered_default_square_sample(s))return 0x48u;
 if(p[0x2f5])return 0x40u;
 const int stamp19=model->root.size>=0x642&&dependency==0x203&&half(p+0x640)==19&&
    model->work&&(uint16_t)model->work->room==0x100;
 /* 25E790 uses the same bit while sampling either opening actor's death clip. */
 const int stamp20=model->root.size>=0x642&&dependency==0x200&&half(p+0x640)==20&&
    model->work&&(uint16_t)model->work->room==0x100;
 const int r102_em00=dependency==0x200&&model->work&&(uint16_t)model->work->room==0x102;
 const int r102_death=r102_em00&&model->root.size>0x1650&&!half(p+0x54a)&&
    ((half(p+0x640)==0x10&&!p[0x1650])||(half(p+0x640)==11&&p[0x1650]==5));
 const int r102_em03=dependency==0x203&&model->root.size>0x1650&&model->work&&
    model->work->room==0x102&&half(p+0x640)==8&&!p[0x1650];
 const int at0b_em02=dependency==0x202&&model->root.size>=0x16c8&&model->work&&
    model->work->room==0x102&&half(p+0x640)==0x17&&!p[0x1650]&&rd(p+0x16c4)==2&&
    p[0x2f6]==1&&!p[0x2f7];
 const int em27_reaction=dependency==0x227&&model->root.size>0x1650&&model->work&&
    p[0x2f6]==1&&!p[0x2f7]&&
    ((model->work->room==0x102&&half(p+0x640)==4&&!p[0x1650])||
     (model->work->room==0x101&&((half(p+0x640)==9&&p[0x1650]==4)||
      (gh_enemy202_is_r101_wave4_stamp(half(p+0x640))&&p[0x1650]==6))));
 const unsigned stamp=model->root.size>0x1650?half(p+0x640):UINT16_MAX;
 const int r101_wave=model->root.size>0x1650&&model->work&&model->work->room==0x101&&
    p[0x1650]==6&&p[0x2f6]==1&&!p[0x2f7]&&
    ((dependency==0x200&&(stamp==0x16||stamp==0x18))||
     (stamp==0x27&&dependency==0x202)||(dependency==0x203&&(stamp==0x20||stamp==0x28)));
 const int r101_em0f=dependency==0x20f&&model->root.size>0x1650&&
    model->root.original_vtable214==0x4479c8&&model->work&&model->work->room==0x101&&
    p[0x1650]==6&&p[0x2f6]==1&&!p[0x2f7]&&
    gh_enemy202_is_r101_em0f_stamp(stamp);
 const int allowed=(p[0x2f4]==1&&(dependency==0x20a||stamp19||stamp20||r102_em00||r102_em03||
                       em27_reaction||at0b_em02||r101_wave||r101_em0f))||
                   (p[0x2f4]==2&&(stamp19||stamp20||r102_death||
                       ((r102_em03||r101_wave||at0b_em02)&&!half(p+0x54a))));
 return allowed?0x48u:0x40u;
}
static gh_actor_motion_status track_value(gh_actor_motion*s,unsigned index,float time,int cached,float*out,uint32_t*f){
 gh_motion_track t;if(gh_motion_track_at(&s->motion,index,&t))return GH_ACTOR_MOTION_BOUNDS;
 if(cached&&(t.method==1||t.method==3||t.method==5)&&t.keys<=1){*out=0;return GH_ACTOR_MOTION_OK;}
 gh_motion_cache cache;gh_motion_status e=gh_motion_sample_reference(&s->motion,index,time,out,&cache,f);if(e)return fail(f,*f?*f:0x159ad0);if(cached)s->caches[index]=cache;return GH_ACTOR_MOTION_OK;
}
#ifdef GH_NATIVE_STARTUP_QA
#include "qa_cpu_actor_timing.h"
#define GH_QA_TIMED_FUNCTION gh_actor_motion_sample_00158328_timed_body
#else
#define GH_QA_TIMED_FUNCTION gh_actor_motion_sample_00158328
#endif
gh_actor_motion_status GH_QA_TIMED_FUNCTION(gh_actor_motion*s,gh_static_transform_policy policy,uint32_t*f){
 if(!s||!s->bound||!s->complete||!s->b.model||!f)return GH_ACTOR_MOTION_ARGUMENT;*f=0;gh_actor_model*m=s->b.model;uint8_t*p=m->root.bytes;
 if(policy!=GH_STATIC_BINARY32_REFERENCE||(half(p+0x434)&~motion_flags_allowed(s)))return fail(f,0x158328);if(m->part_count>255)return GH_ACTOR_MOTION_BOUNDS;
 float time=rf(p+0x430),blend=rf(p+0x27c);if(!isfinite(time)||!isfinite(blend)||time<0||time>s->motion.frames-1)return fail(f,0x158328);
 /* Only rows [0,part_count) can own part channels. Keep the root last so
  * sampling, partial cache commits and failures stay in owner/channel order.
  * MTB3's byte count bounds every track index to 0..254. */
 const unsigned root=m->part_count;
 uint8_t indices[256][9];
 memset(indices,UINT8_MAX,(root+1)*sizeof(indices[0]));
 unsigned previous_key=0;int have_key=0,ordered=1,unbound=0;
 for(unsigned k=0;k<s->motion.count;k++){gh_motion_track t;if(gh_motion_track_at(&s->motion,k,&t))return GH_ACTOR_MOTION_BOUNDS;
  if(t.part==0x7f)break;
  if(t.channel>8)return fail(f,0x158328);
  const unsigned key=((t.part==0xff?0u:(unsigned)t.part+1u)<<4)|t.channel;
  if(have_key&&key<=previous_key)ordered=0;
  previous_key=key;have_key=1;
  /* Original158644..158C88 stops its actual-part loop before consuming
   * a shared clip's unbound scale suffix. Keep the native subset strict:
   * validate suffix channels and data using a throwaway cache, never write
   * a nonexistent part or renew one of the live model's caches. */
  if(unbound&&(t.part==0xff||t.part<root))return fail(f,0x158328);
  if(t.part!=0xff&&t.part>=root){
   if(!ordered||t.part>=0x7f||t.channel<6)return fail(f,0x158328);
   unbound=1;float unused;gh_motion_cache cache={0};uint32_t pc=0;
   if(gh_motion_sample_reference(&s->motion,k,time,&unused,&cache,&pc))return fail(f,pc?pc:0x158328);
   continue;
  }
  const unsigned owner=t.part==0xff?root:t.part;
  if(indices[owner][t.channel]!=UINT8_MAX)return fail(f,0x158328);
  indices[owner][t.channel]=(uint8_t)k;
 }
 float values[UINT8_MAX];
 for(unsigned i=0;i<=root;i++)for(unsigned j=0;j<9;j++){
  const unsigned k=indices[i][j];
  if(k==UINT8_MAX)continue;
  gh_actor_motion_status e=track_value(s,k,time,i==root?j<3:j>=3&&j<6,&values[k],f);
  if(e)return e;
 }
 for(unsigned j=0;j<9;j++){
  const unsigned k=indices[root][j];
  float v=k!=UINT8_MAX?values[k]:(j<6?0:1);
  wf(p+(j<3?0x310+j*4:j<6?0x340+(j-3)*4:0x370+(j-6)*4),v);
 }
 const int mirror=(half(p+0x434)&2u)!=0;
 if(mirror)wf(p+0x310,-rf(p+0x310));
 float angle[4],wrapped[4];memcpy(angle,p+0x340,16);if(gh_actor_euler_adjust_001f7da0(angle,wrapped,policy,f))return GH_ACTOR_MOTION_UNSUPPORTED;
 if(mirror){wrapped[1]=-wrapped[1];wrapped[2]=-wrapped[2];}
 memcpy(p+0x340,wrapped,12);
 for(unsigned i=0;i<m->part_count;i++){
  gh_actor_part*part=&m->parts[i];
  uint8_t*q=part->bytes;
  if(!q||!part->alias_d0)return GH_ACTOR_MOTION_ARGUMENT;
  uint32_t flags=rd(q+0x154);
  if(flags&0x2000)flags|=0x400000;
  if(flags&0x8000)flags|=0x200000;
  wr(q+0x154,flags);
  /* 1586D4 uses typed part14C for the target, including original self links.
   * The source flags independently mask the reflected rotation channels. */
  const int mirror_part=mirror&&(part->mirror_is_self||part->mirror>=0)&&!(flags&0x00800000u);
  const int mirror_angles=mirror_part&&!(flags&0x03000000u);
  if(mirror_part&&!part->mirror_is_self){
   if((unsigned)part->mirror>=m->part_count)return fail(f,0x158730);
   part=&m->parts[part->mirror];
   q=part->bytes;
   if(!q||!part->alias_d0)return GH_ACTOR_MOTION_ARGUMENT;
   flags=rd(q+0x154);
  }
  flags&=~0x80u;
  wr(q+0x154,flags);
  if(flags&1)continue;
  for(unsigned j=0;j<9;j++){
   if((j<3&&(flags&0x200))||(j>=3&&j<6&&(flags&0x100))||(j>=6&&(flags&0x400)))continue;
   uint8_t*target=j<3?part->alias_d0+j*4:j<6?q+0x100+(j-3)*4:q+0x110+(j-6)*4;
   const unsigned k=indices[i][j];
   if(k!=UINT8_MAX){
    const int negate=(j==0&&mirror_part)||((j==4||j==5)&&mirror_angles);
    wf(target,negate?-values[k]:values[k]);
    flags|=0x80;
    wr(q+0x154,flags);
   }
   else if(j<3&&blend>0&&!(flags&0x100000))memcpy(target,q+0xe0+j*4,4);
   else if(j>=3&&j<6&&(flags&0x8000))wr(target,0);
  }
 }
 return GH_ACTOR_MOTION_OK;
}
/* 157C18 compares the advanced time strictly past the final frame.
 * The player and the enemy chooser must agree even on a loop wrap.
 * Returns -1 on invalid time, 0 on a live sample, 1 on an end. */
static int advance_sample_time(const gh_actor_motion *s, float sample, float *endpoint)
{
  const float dt = s->step_dt;
  float next = add(sample, dt);
  if (!isfinite(next))
    return -1;
  if (dt == 1) {
    const float adjusted = add(next, .0001f);
    if (adjusted > 2147483520.0f || adjusted < -2147483648.0f)
      return -1;
    next = (float)(int32_t)adjusted;
  }
  const float last = (float)(s->motion.frames - 1);
  if (next <= last) {
    *endpoint = next;
    return 0;
  }
  *endpoint = last;
  if (s->motion.flags & 1) {
    const float excess = sub(next, last);
    *endpoint = excess < 0 ? 0 : excess > last ? last : excess;
  }
  return 1;
}

int gh_actor_motion_completed_sample(const gh_actor_motion *s, int *ended)
{
  if (!s || !s->bound || !s->complete || !s->sequence_valid || !s->motion.frames || s->step_stage ||
      s->sequence_stage || s->sequence_pending || !s->b.model || !s->b.model->root.bytes ||
      s->b.model->root.size <= 0x436)
    return 0;
  const uint8_t *p = s->b.model->root.bytes;
  if (!ended || memcmp(p + 0x41c, &s->sequence_time, 4) || !isfinite(s->sequence_time) ||
      s->sequence_time < 0 || s->sequence_time > (float)(s->motion.frames - 1) || !isfinite(s->step_dt) ||
      s->step_dt <= 0)
    return 0;
  fenv_t env;
  if (feholdexcept(&env))
    return 0;
  float next;
  const int crossed = fesetround(FE_TONEAREST) ? -1 : advance_sample_time(s, s->sequence_time, &next);
  if (fesetenv(&env) || crossed < 0 || (crossed && !p[0x436]) || memcmp(p + 0x430, &next, 4))
    return 0;
  *ended = crossed;
  return 1;
}

int gh_actor_motion_ended_sample(const gh_actor_motion *s)
{
  int ended;
  return gh_actor_motion_completed_sample(s, &ended) && ended;
}

gh_actor_motion_status gh_actor_motion_step_00157c18(gh_actor_motion*s,float rate,gh_static_transform_policy policy,int*ended,uint32_t*f){
 if(!s||!s->bound||!s->complete||!s->b.model||!s->b.work||!ended||!f)return GH_ACTOR_MOTION_ARGUMENT;*f=0;*ended=0;uint8_t*p=s->b.model->root.bytes;uint32_t rate_bits;memcpy(&rate_bits,&rate,4);
 if(policy!=GH_STATIC_BINARY32_REFERENCE||(half(p+0x434)&~motion_flags_allowed(s))||!isfinite(rate)||rate<0)return fail(f,0x157c18);
 if(s->step_stage&&rate_bits!=s->step_rate_bits)return GH_ACTOR_MOTION_BUSY;
 fenv_t env;if(feholdexcept(&env))return fail(f,0x157c18);if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return fail(f,0x157c18);}gh_actor_motion_status result=GH_ACTOR_MOTION_OK;
 if(!s->step_stage){result=gh_actor_motion_sequence_002c7fd0(s,rate,policy,f);if(result)goto finish;s->step_rate_bits=rate_bits;s->step_stage=4;}
 if(s->step_stage==4){if(!isfinite(rf(p+0x444))||!isfinite(rf(p+0x440))||rf(p+0x444)<0||rf(p+0x440)<0){result=fail(f,0x157c18);goto finish;}float remaining=rf(p+0x438),duration=rf(p+0x43c);if(!isfinite(remaining)||!isfinite(duration)||remaining<0||duration<0){result=fail(f,0x157c18);goto finish;}float dt=mul(mul(rf(p+0x444),rf(p+0x440)),s->b.work->phase569==1?mul(rate,.5f):rate);if(!isfinite(dt)){result=fail(f,0x157c18);goto finish;}float next=sub(remaining,dt);if(next<0)next=0;float ratio=0;if(next>0){if(!(duration>0)){result=fail(f,0x157c18);goto finish;}volatile float q=next/duration;ratio=q;if(!isfinite(ratio)){result=fail(f,0x157c18);goto finish;}}s->step_dt=dt;s->step_ratio=ratio;s->step_rate_bits=rate_bits;wf(p+0x438,next);s->step_stage=1;}
 if(s->step_stage==1){/*158328 reads PREVIOUS27C. Only aftercomplete sample store nextfactor. */result=gh_actor_motion_sample_00158328(s,policy,f);if(result)goto finish;wf(p+0x27c,s->step_ratio);s->step_stage=2;}
 if(s->step_stage==2){float delta[4]={0},angles[4]={0},rotation[16],translated[3];for(unsigned j=0;j<3;j++)delta[j]=sub(rf(p+0x310+j*4),rf(p+0x320+j*4));delta[3]=1;memcpy(angles,p+0x340,16);angles[1]=-angles[1];if(gh_actor_matrix_rotation_00147728(angles,0,rotation,policy,f)){result=GH_ACTOR_MOTION_UNSUPPORTED;goto finish;}
 for(unsigned row=0;row<3;row++){translated[row]=add(add(add(mul(rotation[row],delta[0]),mul(rotation[4+row],delta[1])),mul(rotation[8+row],delta[2])),rotation[12+row]);if(!isfinite(translated[row])){result=fail(f,0x150830);goto finish;}}
 float dif[4],wrapped[4],scale_delta[3];for(unsigned j=0;j<4;j++)dif[j]=sub(rf(p+0x340+j*4),rf(p+0x350+j*4));if(gh_actor_euler_adjust_001f7da0(dif,wrapped,policy,f)){result=GH_ACTOR_MOTION_UNSUPPORTED;goto finish;}for(unsigned j=0;j<3;j++){scale_delta[j]=sub(rf(p+0x370+j*4),rf(p+0x380+j*4));if(!isfinite(scale_delta[j])){result=fail(f,0x157c18);goto finish;}}
 memcpy(p+0x330,translated,12);memcpy(p+0x320,p+0x310,12);memcpy(p+0x360,wrapped,12);memcpy(p+0x350,p+0x340,16);memcpy(p+0x390,scale_delta,12);memcpy(p+0x380,p+0x370,12);s->step_stage=3;}
 if (s->step_stage == 3) {
   float next;
   const int crossed = advance_sample_time(s, rf(p + 0x430), &next);
   if (crossed < 0) {
     result = fail(f, 0x157c18);
     goto finish;
   }
   if (crossed) {
     if (s->motion.flags & 1) {
       memset(p + 0x320, 0, 12);
       memset(p + 0x350, 0, 12);
     }
     if (p[0x436] != 255)
       p[0x436]++;
     *ended = 1;
   }
   wf(p + 0x430, next);
   s->step_stage = 0;
 }
finish:if(fesetenv(&env))return fail(f,0x157c18);return result;
}

#ifdef GH_NATIVE_STARTUP_QA
#undef GH_QA_TIMED_FUNCTION
gh_actor_motion_status gh_actor_motion_sample_00158328(gh_actor_motion*s,gh_static_transform_policy policy,uint32_t*f)
{
 const unsigned token=gh_qa_actor_timing_begin(0);
 const gh_actor_motion_status result=gh_actor_motion_sample_00158328_timed_body(s,policy,f);
 gh_qa_actor_timing_end(token,result!=0);return result;
}
#endif
