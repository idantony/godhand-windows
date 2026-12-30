#include "game_actor_motion_r200_em29_368.h"
#include "game_actor_motion_r603_pair_getup.h"
#include "game_actor_motion_r602_em64_attack.h"
#include "game_actor_motion_r602_em64_hurt.h"
#include "game_actor_motion_r602_em64_grab.h"
#include "game_enemy_r602_hold.h"
#include "game_actor_motion_r602_em64_wait.h"
#include "game_actor_motion_r200_em28_death.h"
#include "game_actor_motion_r200_em1a_square.h"
#include "game_actor_motion_r200_em1a_stun.h"
#include "game_actor_motion_r303_em78_approach.h"
#include "game_enemy_placement_flags.h"
#include "game_enemy_sidestep.h"
#include "game_enemy_unarmed_motion.h"
#include "game_enemy_stride_plan.h"
#include "game_enemy_destination.h"
#include "game_enemy_grab.h"
#include "game_enemy_wait_choice.h"
#include "game_actor_motion_r303_em78_wait.h"
#include "game_om371.h"
#include "game_enemy_actor.h"
#include "game_actor_motion_r102_take19_wall.h"
#include "game_enemy_move.h"
#include "game_actor_motion_r101_em0f_getup.h"
#include "game_enemy_r204_3b7_movement.h"
#include "game_actor_motion_r204_unarmed.h"
#include "game_actor_motion_r204_far_exchange.h"
#include "game_actor_motion_r204_md2_locomotion.h"
#include "game_actor_motion_r204_unarmed_death.h"
#include "game_actor_motion_r300_md2_square_death.h"
#include "game_actor_motion_r303_em78_square_death.h"
#include "game_actor_motion_r300_md4_square_death.h"
#include "game_actor_motion_r205_carrier_small_hurt.h"
#include "game_actor_motion_r205_carriers.h"
#include "game_actor_motion_r205_carrier_attack.h"
#include "game_actor_motion_r205_carrier_combo.h"
#include "game_actor_motion_r201_small_hurt.h"
#include "game_actor_motion_r201_wave_death.h"
#include "game_actor_motion_r205_em1a.h"
#include "game_actor_motion_r205_em01_wait.h"
#include "game_enemy_r205_em01_wait.h"
#include "game_actor_motion_r201_guard_attack.h"
#include "game_actor_motion_r201_solo_locomotion.h"
#include "game_actor_motion_r300_at2.h"
#include "game_player_r301_cannon.h"
#include "game_actor_motion_r301_armed16.h"
#include "game_actor_motion_r301_devil222_attack.h"
#include "game_actor_motion_r301_em0c_jump.h"
#include "game_actor_motion_r301_em0c_grab.h"
#include "game_actor_motion_r301_em0c_attack.h"
#include "game_actor_motion_r300_carrier_attack.h"
#include "game_actor_motion_r300_wave245.h"
#include "game_actor_motion_r300_street_walk.h"
#include "game_actor_motion_r304_em05.h"
#include "game_actor_motion_r300_md4_sidestep.h"
#include "game_actor_motion_r300_md3_attack.h"
#include "game_actor_motion_r201_solo_turn.h"
#include "game_actor_motion_r201_solo_attack.h"
#include "game_actor_motion_r204_3b7_death.h"
#include "game_actor_motion_em60_heavy22.h"
#include "game_actor_motion_em60_ranged23.h"
#include "game_actor_motion_r506_grab.h"
#include "game_enemy_r402_short_grab.h"
#include "game_om350.h"
#include "game_actor_motion_md1_recoil.h"
#include "game_actor_motion_r104_wall.h"
#include "game_actor_motion_r200_grab.h"
#include "game_actor_motion_r200_square.h"
#include "game_actor_motion_r200_counter.h"
#include "game_actor_motion_r202_escort.h"
#include "game_actor_motion_r202_escort29.h"
#include "game_actor_motion_r202_escort11.h"
#include "game_actor_motion_r202_escort_death.h"
#include "game_actor_motion_r302_square.h"
#include "game_actor_motion_r302_signal8f.h"
#include "game_actor_motion_r302_reinforcement.h"
#include "game_actor_motion_r302_reinforcement_attack.h"
#include "game_actor_motion_r302_recovery.h"
#include "game_actor_motion_r403_em06.h"
#include "game_actor_motion_r401_wait.h"
#include "game_actor_motion_r804_entry.h"
#include "game_actor_motion_r704_ranged23.h"
#include "game_actor_motion_r506_entry.h"
#include "game_actor_motion_r704_hold5e.h"
#include "game_actor_motion_late19_death.h"
#include "game_actor_motion_r703_square_death.h"
#include "game_enemy_late_death.h"
#include "game_actor_motion_r702_em25.h"
#include "game_actor_motion_r805_attack.h"
#include "game_actor_motion_r605_em11.h"
#include "game_actor_motion_r703_recoil.h"
#include "game_actor_motion_r804_recoil.h"
#include "game_actor_motion_r804_weak_square_death.h"
#include "game_actor_motion_r702_em09.h"
#include "game_actor_motion_r702_native.h"
#include "game_actor_motion_r700_em0d25.h"
#include "game_actor_motion_r100_om307_getup.h"
#include "game_actor_motion_r701_em26.h"
#include "game_actor_motion_em26_stun.h"
#include "game_actor_motion_em26_32.h"
#include "game_actor_motion_r700_warning.h"
#include "game_actor_motion_r806_counter70.h"
#include "game_actor_motion_r701_long.h"
#include "game_actor_motion_r701_melee.h"
#include "game_actor_motion_r702_lethal19.h"
#include "game_actor_motion_r700_em0d_counter69.h"
#include "game_actor_motion_r700_em0d_hurt.h"
#include "game_actor_motion_r700_em24_getup.h"
#include "game_actor_motion_r803_surviving19_front.h"
#include "game_actor_motion_r702_take19_wall.h"
#include "game_actor_motion_r702_lethal19_death.h"
#include "game_actor_motion_r702_armed_body_death.h"
#include "game_actor_motion_r702_corpse19.h"
#include "game_actor_motion_r801_wait.h"
#include "game_actor_motion_r801_arm_recoil.h"
#include "game_actor_motion_r801_a1.h"
#include "game_actor_motion_r801_a29.h"
#include "game_actor_motion_r801_ac.h"
#include "game_actor_motion_r801_a6.h"
#include "game_actor_motion_r801_a8.h"
#include "game_actor_motion_r801_a3.h"
#include "game_actor_motion_r801_a45.h"
#include "game_actor_motion_r801_aaab.h"
#include "game_actor_motion_r202_melee.h"
#include "game_enemy_fall.h"
#include "game_enemy_turn.h"
#include "game_enemy_recovery_rows.h"
#include "game_enemy_high_attack.h"
#include "game_enemy_home_rows.h"
#include "game_actor_motion_r408_bridge_home.h"
#include "game_actor_motion_r408_bridge_combat.h"
#include "registered_em27_room363.h"
#include "game_actor_axis_rotation.h"
#include "game_actor_motion.h"
#include "game_om359.h"
#include "game_enemy_r101_md3_square_death.h"
#include "game_actor_motion_r103_md1_stun.h"
#include "game_actor_motion_r103_md0_stun.h"
#include "game_actor_motion_r103_md2_jump_air.h"
#include "game_actor_motion_r100_launch.h"
#include "game_actor_motion_r103_twin_death.h"
#include "game_enemy_r700_body_air.h"
#include "game_actor_motion_r301_em71_square4.h"
#include "game_actor_motion_r700_em0f_grenade_air.h"
#include "game_actor_motion_r700_em0f_reverse44.h"
#include "game_actor_motion_r303_em78_attack.h"
#include "game_om382.h"
#include "game_enemy_3031.h"
#include "game_actor_motion_arena_md2.h"
#include "game_actor_motion_arena_boss.h"
#include "game_actor_motion_r103_md0_strong.h"
#include "game_actor_motion_card_air.h"
#include "game_player_square_attack.h"
#include "game_player_frame.h"
#include "game_actor_motion_ik.h"
#include "game_actor_inverse.h"
#include "game_actor_external_parent.h"
#include "game_enemy_model.h"
#include "game_enemy_entry.h"
#include "game_enemy_damage.h"
#include "game_enemy_hit_reaction.h"
#include "game_enemy_r700_wall_debit.h"
#include "game_enemy_row2.h"
#include "game_actor_motion_r500_em0e.h"
#include "game_actor_motion_r500_em0e_wait.h"
#include "game_actor_motion_r500_em0e_attack.h"
#include "game_actor_motion_em16_attack.h"
#include "game_effect_create.h"
#include <fenv.h>
#include <string.h>
#include <math.h>
static uint32_t rd(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}
static unsigned half(const uint8_t*p){return p[0]|(unsigned)p[1]<<8;}
int gh_actor_motion_capture_borrowed_resource(gh_actor_motion_bindings *b,const gh_actor_model *owner)
{
 if(!b||!owner||!gh_enemy_entry_model_is_registered(owner))return 0;
 const gh_enemy_entry *entry=owner->enemy_entry;const gh_object_view *r=&entry->resource;
 const unsigned occurrence=entry->initialize.model.occurrence;
 gh_bundle_entry md;
 if((entry->request.dependency_kind==0x203&&occurrence==1)||
    (entry->request.dependency_kind==0x202&&occurrence==4)){
  b->borrowed_resource_snapshot=(gh_object_view){0};b->borrowed_resource_md=(gh_model_view){0};
  b->borrowed_resource_occurrence=(uint8_t)occurrence;b->borrowed_resource_snapshot_known=1;
 }
 if(!((entry->request.dependency_kind==0x203&&occurrence==1)||
      (entry->request.dependency_kind==0x202&&occurrence==4))||
    owner->work!=b->work||b->resource!=r->bytes||b->resource_bytes!=r->size||
    !r->file_extent_known||r->file_extent>r->size||r->file_extent<0x818||
    !r->source.owner||gh_game_objects_validate_source(r->source.owner,&r->source,r->bytes,r->file_extent)||
    gh_enemy_bundle_find(r->bytes,r->file_extent,"MD",occurrence,&md)||
    owner->script.bytes!=md.bytes||owner->script.size!=md.size)return 0;
 b->borrowed_resource_snapshot=*r;b->borrowed_resource_md=owner->script;
 b->borrowed_resource_occurrence=(uint8_t)occurrence;b->borrowed_resource_snapshot_known=1;
 return 1;
}
/* 11CEE8 phase1 reads694/550/76C, never the lender's AI state. A completed
 * native C1 is the continuation authority after2705D8 returns the lender. */
static int bound_player_hold(const gh_actor_motion *s,int charge)
{
 const size_t row=charge?0x1e5c:0x1da0;
 if(!s||!s->bound||!s->complete||!s->sequence_valid||!s->b.model||!s->b.work||
    !s->b.borrowed_resource_owner||!s->b.borrowed_resource_entry||!s->b.borrowed_resource_pools||
    !s->b.borrowed_resource_handle||s->b.borrowed_resource_snapshot_known||s->b.borrowed_sequence_resource)return 0;
 const gh_enemy_entry *e=s->b.borrowed_resource_entry;void *registered=NULL;
 if(gh_room_object_lookup(s->b.borrowed_resource_pools,s->b.borrowed_resource_handle,
     GH_ROOM_OBJECT_ENEMY,e,&registered)||registered!=&e->object)return 0;
 const gh_actor_model *m=s->b.model,*owner=s->b.borrowed_resource_owner;
 const uint8_t *p=m->root.bytes;const gh_object_view *r=&e->resource;
 if(owner!=&e->initialize.model.model||owner->work!=s->b.work||owner->pools!=s->b.borrowed_resource_pools||
    e->handle!=s->b.borrowed_resource_handle||
    (charge?(!owner->motion_owner||!gh_actor_motion_r203_charge_owner(&owner->motion_owner->b)):
            !gh_enemy_entry_devil_hold_source(e))||
    !gh_enemy_entry_model_has_registered_resource(owner)||
    !p||m->native_identity!=m||!m->bound||!m->parts_ready||m->enemy_entry||m->motion_owner!=s||
    m->work!=s->b.work||m->root.size<GH_TITLE_PLAYER_BYTES||m->root.original_vtable214!=0x41d220||
    rd(p+0x214)!=0x41d220||half(p+0x2fe)!=0x100||(charge?(rd(p+0x2f4)!=0x1b01&&rd(p+0x2f4)!=0x11b01):
     (rd(p+0x2f4)!=0x00010d01u||rd(p+0x694)!=e->handle))||
    s->flags||s->start_frame_bits||s->blend_frames||
    !r->file_extent_known||r->file_extent<row+8||r->file_extent>r->size||
    s->b.resource!=r->bytes||s->b.resource_bytes!=r->size||s->motion.bytes!=r->bytes||s->motion.size!=r->size||
    s->motion.offset!=rd(r->bytes+row)||s->sequence_offset!=rd(r->bytes+row+4))return 0;
 const gh_actor_motion_invocation *c=&s->original_call;gh_motion_view clip;
 return c->complete&&c->release_previous&&c->model==m&&c->work==s->b.work&&
    c->resource==r->bytes&&c->resource_bytes==r->size&&c->motion_offset==s->motion.offset&&
    c->candidate_offset==s->sequence_offset&&!c->start_frame_bits&&!c->blend_frames&&!c->flags&&
    !gh_motion_open_mtb3(r->bytes,r->file_extent,s->motion.offset,&clip)&&
    clip.frames==s->motion.frames&&clip.count==s->motion.count&&clip.flags==s->motion.flags;
}

int gh_actor_motion_bound_devil_hold(const gh_actor_motion *s){return bound_player_hold(s,0);}
int gh_actor_motion_bound_r203_hold(const gh_actor_motion *s){return bound_player_hold(s,1);}

static void wr(uint8_t*p,uint32_t n){memcpy(p,&n,4);}
static float scalar(const uint8_t*p){float x;memcpy(&x,p,4);return x;}
static int span(size_t n,size_t o,size_t z){return o<=n&&z<=n-o;}
static gh_actor_motion_status fail(gh_actor_motion*s,uint32_t pc,uint32_t detail){s->frontier=pc;s->detail=detail;return GH_ACTOR_MOTION_UNSUPPORTED;}
static gh_actor_motion_status effect(gh_actor_motion*s,int32_t kind,uint32_t mode){
 if(!s->b.effect)return fail(s,0x306200,(uint32_t)kind);return s->b.effect(s->b.context,&s->b.model->root,kind,mode,&s->frontier);
}
static gh_actor_motion_status reset_pose(gh_actor_motion*s){
 gh_actor_model*m=s->b.model;gh_model_mesh mesh;if(gh_model_mesh_at(&m->script,0,&mesh))return GH_ACTOR_MOTION_BOUNDS;
 size_t base=mesh.data_offset;if(!span(m->script.size,base,12))return GH_ACTOR_MOTION_BOUNDS;
 uint32_t rel=rd(m->script.bytes+base+4);size_t positions=base+rel;
 if(positions<base||!span(m->script.size,positions,(size_t)m->part_count*16))return GH_ACTOR_MOTION_BOUNDS;
 for(unsigned i=0;i<m->part_count;i++){gh_actor_part*p=&m->parts[i];if(!p->bytes||!p->alias_d0)return GH_ACTOR_MOTION_ARGUMENT;uint32_t flags=rd(p->bytes+0x154);
  if(flags&1)continue;
  if(!(flags&0x200)){memcpy(p->bytes+0xe0,m->script.bytes+positions+(size_t)i*16,12);memcpy(p->alias_d0,p->bytes+0xe0,12);}
  if(!(flags&0x100))memset(p->bytes+0x100,0,12);
  if(!(flags&0x400))for(unsigned a=0;a<3;a++)wr(p->bytes+0x110+a*4,0x3f800000);
 }
 return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status capture_blend(gh_actor_motion*s)
{
 gh_actor_model*m=s->b.model;
 const uint8_t*external=NULL;
 if(m->external_owner){
  if(gh_actor_model_external_parent_at(m,0,&external))return fail(s,0x1501d0,0);
 }else if(m->external_parent)return fail(s,0x1501d0,0);
 if(m->external_parts)return fail(s,0x1501d0,0);
 for(;s->release_index<m->part_count;s->release_index++){
  unsigned i=(unsigned)s->release_index,index=i;
  gh_actor_part*part=&m->parts[i];
  if(!part->bytes)return GH_ACTOR_MOTION_ARGUMENT;
  int affected=0;
  for(unsigned n=0;;n++){
   if(n>m->part_count)return GH_ACTOR_MOTION_BOUNDS;
   gh_actor_part*q=&m->parts[index];
   if(!q->bytes)return GH_ACTOR_MOTION_ARGUMENT;
   if(rd(q->bytes+0x154)&0x800u){affected=1;break;}
   if(!index&&external){affected=!!(rd(external+0x154)&0x800u);break;}
   if(q->parent_is_model){affected=!!(rd(m->root.bytes+0x154)&0x800u);break;}
   if(q->parent<0||(unsigned)q->parent>=m->part_count)return GH_ACTOR_MOTION_BOUNDS;
   index=(unsigned)q->parent;
  }
  const uint8_t*parent=(!i&&external)?external:part->parent_is_model?m->root.bytes:
   part->parent>=0&&(unsigned)part->parent<m->part_count?m->parts[part->parent].bytes:NULL;
  if(!parent)return GH_ACTOR_MOTION_BOUNDS;
  uint32_t pc=0;
  if(affected){
   uint32_t flags=rd(part->bytes+0x154);
   wr(part->bytes+0x154,flags&~0x800u);
   if(gh_actor_part_world_001501d0(part,parent,rd(m->root.bytes+0x250),
      GH_STATIC_BINARY32_REFERENCE,&pc)){
    wr(part->bytes+0x154,flags);
    return fail(s,pc?pc:0x1501d0,i);
   }
   /* 157840 sets this bit even when only the ancestor originally had it. */
   wr(part->bytes+0x154,flags|0x800u);
  }
  float pm[16],world[16],inverse[16],captured[16];
  memcpy(pm,parent+0x80,64);memcpy(world,part->bytes+0x80,64);
  if(gh_actor_matrix_inverse_00147568(pm,inverse,GH_STATIC_BINARY32_REFERENCE,&pc)||
     gh_actor_matrix_product_00147548(inverse,world,captured,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x147568,i);
  memcpy(part->bytes+0x40,captured,64);
 }
 s->release_index=0;
 m->blend_globals=s->b.ik_globals;
 return GH_ACTOR_MOTION_OK;
}
static int registered_unarmed_resource(const gh_actor_motion_bindings *b,uint32_t dependency,
                                      unsigned occurrence,size_t extent)
{
 if(!b||!b->model||!b->model->root.bytes||b->model->root.size<0x17c4||
    rd(b->model->root.bytes+0x564)!=dependency||!gh_enemy_entry_model_is_registered(b->model))return 0;
 const gh_enemy_entry *entry=b->model->enemy_entry;
 const uint8_t *p=entry->object.view.bytes;
 const gh_object_view *r=&entry->resource;gh_bundle_entry md;
 return entry->request.object_kind==0x202&&entry->request.dependency_kind==dependency&&
    !entry->request.dependency_flags&&p[0x17c3]<=1&&
    !rd(p+0x6e4)&&!rd(p+0x6e8)&&!rd(p+0x6ec)&&!rd(p+0x70c)&&!rd(p+0x730)&&!rd(p+0x738)&&
    b->work==entry->b.work&&r->kind==0x202&&r->bytes&&r->file_extent_known&&
    r->file_extent>=extent&&r->file_extent<=r->size&&
    b->resource==r->bytes&&b->resource_bytes==r->file_extent&&
    !gh_enemy_bundle_find(r->bytes,r->file_extent,"MD",occurrence,&md)&&
    b->model->script.bytes==md.bytes&&b->model->script.size==md.size;
}

static int live_charge_receiver(const gh_actor_motion_bindings *b)
{
 const uint8_t *p=b->model->root.bytes;
 /* The caller authenticates the same registered unarmed MD0/resource.
  * 24F638's positive20-power reaction does not inspect room placement or
  * appearance; preserve its live numeric domain independently of those. */
 return (int16_t)half(p+0x54a)>0&&rd(p+0x17b4)==20;
}

static int registered_em00_recoil_resource(const gh_actor_motion_bindings *b)
{
 if(!b||!b->model||!b->model->root.bytes||b->model->root.size<0x17c4)return 0;
 const uint8_t *p=b->model->root.bytes;
 if(half(p+0x2f4)!=0x0301||p[0x2f6]>3||p[0x2f7]||
    !registered_unarmed_resource(b,0x200,0,0x570))return 0;
 /* 20C49C and the depleted 20BC2C leaf both launch 0301. Keep
  * 24F638's motion and effects on the same clamped payment. */
 if (gh_enemy_paid_hit(p, 25) && half(p + 0x54a) < 0x8000 &&
     gh_enemy_entry_model_is_default_counter(b->model) &&
     gh_enemy_entry_model_has_registered_resource(b->model))
   return 1;
 if(!half(p+0x54a))return rd(p+0x17b4)==80||
    (rd(p+0x17b4)==5&&rd(p+0x17ac)&&rd(p+0x17ac)<=5&&b->work&&b->work->room==0x101&&
     p[0x1650]==6&&gh_actor_motion_registered_md0_wave_counter(b));
 /* The live charge enters 24F638 with its registered body Take. Its
  * callbacks use this receiver's MD0 and the same default 548..568 rows. */
 return live_charge_receiver(b);
}

int gh_actor_motion_registered_em00_recoil(const gh_actor_motion_bindings *b)
{
 if(!registered_em00_recoil_resource(b))return 0;
 const uint8_t *p=b->model->root.bytes;
 return !half(p+0x54a)||(rd(p+0x16d0)&0x1000u)!=0;
}

static int bound_resource_rows(const gh_actor_motion *motion,size_t first,size_t last)
{
 if(!motion||!motion->b.model||motion->b.model->motion_owner!=motion||
    !motion->bound||!motion->complete||!motion->sequence_valid||
    !motion->b.resource||motion->b.resource_bytes<last+8||
    motion->motion.bytes!=motion->b.resource||motion->motion.size!=motion->b.resource_bytes)return 0;
 const uint8_t *resource=motion->b.resource;
 for(size_t row=first;row<=last;row+=8){
  if(motion->motion.offset==rd(resource+row)&&motion->sequence_offset==rd(resource+row+4))return 1;
 }
 return 0;
}

/* 24F92C subtracts 205 from the dependency. Both ordinary R103
 * fighters fall below this table, selecting the 548..568 rows of
 * their own MD0/MD1 bundle. Require the same live EMS generation. */
static int r103_wake_md1_owner(const gh_actor_motion_bindings *b);
static int registered_arena_projectile_resource(const gh_actor_motion_bindings *b)
{
 if(!b||!b->model||!b->work||b->work->room!=0x103||b->model->work!=b->work||
    !b->model->root.bytes||b->model->root.size<0x17c4)return 0;
 const uint8_t *p=b->model->root.bytes;
 /* 271EB0 changes the action while retaining the outgoing MD1
  * flight. The same R103 wall tables apply to this spent body. */
 if(half(p+0x2f4)==0x0401 && gh_actor_motion_r103_wake_recoil_resource(b))return 1;
 /* 25ED00 keeps the preceding MD1 wall recovery until 25F07C.
  * The impact ledger remains the original lethal Give2A. */
 if (((half(p + 0x2f4) == 0x0102 && p[0x2f6] <= 1) || (half(p + 0x2f4) == 0x0202 && p[0x2f6] <= 4)) &&
     !p[0x2f7] && r103_wake_md1_owner(b))
   return 1;
 if(half(p+0x54a)||
    rd(p+0x17b4)!=80||p[0x17c3]>1||p[0x1650]!=24||
    (rd(p+0x564)!=0x200&&rd(p+0x564)!=0x203)||
    rd(p+0x6e4)||rd(p+0x6e8)||rd(p+0x6ec)||rd(p+0x70c)||rd(p+0x730)||rd(p+0x738)||
    !gh_enemy_entry_model_has_registered_resource(b->model))return 0;
 const gh_enemy_entry *entry=b->model->enemy_entry;
 return gh_enemy204_is_r103_entry(&entry->request,b->work->room)&&
    b->resource==entry->resource.bytes&&b->resource_bytes==entry->resource.file_extent&&
    b->resource_bytes>=0x570;
}

int gh_actor_motion_registered_arena_recoil(const gh_actor_motion_bindings *b)
{
 if(!registered_arena_projectile_resource(b))return 0;
 const uint8_t *p=b->model->root.bytes;
 return half(p+0x2f4)==0x0301&&p[0x2f6]<=3&&!p[0x2f7];
}

int gh_actor_motion_bound_arena_recoil(const gh_actor_motion *motion)
{
 return motion&&gh_actor_motion_registered_arena_recoil(&motion->b)&&
    bound_resource_rows(motion,0x548,0x568);
}

/* Both arena fighters reach 259A88 after the 254414 landing.
 * The same hit debit survives the 2740D8 mirror draw and motion change. */
int gh_actor_motion_arena_landing_flip(const gh_actor_motion_bindings *b)
{
 if(!b||!b->model||!b->work||b->work->room!=0x103||b->model->work!=b->work||
    !b->model->root.bytes||b->model->root.size<0x17c4||
    !gh_enemy_entry_model_has_registered_resource(b->model))return 0;
 const gh_enemy_entry *e=b->model->enemy_entry;
 const uint8_t *p=b->model->root.bytes;
 const unsigned dependency=rd(p+0x564);
 return (dependency==0x200||dependency==0x203)&&e->request.dependency_kind==dependency&&
    gh_enemy204_is_r103_entry(&e->request,b->work->room)&&b->resource==e->resource.bytes&&
    b->resource_bytes==e->resource.file_extent&&b->resource_bytes>=0x628&&
    half(p+0x2f4)==0x1401&&p[0x2f6]<=1&&!p[0x2f7]&&p[0x17c3]<=1&&
    (int16_t)half(p+0x54a)>0&&rd(p+0x17b4)==12&&rd(p+0x17ac)==half(p+0x54a)+12u&&
    rd(p+0x17ac)<=half(p+0x548)&&!rd(p+0x6ec)&&!rd(p+0x6f0)&&!rd(p+0x700)&&!rd(p+0x704);
}

/* 271EB0 keeps the impact clip through phase 2. The 203 jump targets
 * 2512A8, 25142C, 25174C and 2518A8 use the same MOT/SEQ pairs as
 * the 200 fallthrough in room 103, selected by wall face. */
int gh_actor_motion_bound_arena_wall(const gh_actor_motion *motion)
{
 if(!motion||!registered_arena_projectile_resource(&motion->b))return 0;
 const uint8_t *p=motion->b.model->root.bytes;
 if(half(p+0x2f4)!=0x0401||p[0x2f7]>1)return 0;
 if(p[0x2f6]==2)return bound_resource_rows(motion,0x548,0x568);
 if(p[0x2f6]<3||p[0x2f6]>5)return 0;
 const size_t row=(p[0x2f7]?0x59c:0x578)+(p[0x2f6]==5?12u:0u);
 return bound_resource_rows(motion,row,row);
}

/* 25EDCC subtracts 205. Both dependencies use the default death pair.
 * The previous landing or wall recovery is still bound before 25F07C. */
int gh_actor_motion_bound_arena_death(const gh_actor_motion *motion)
{
 if(!motion||!registered_arena_projectile_resource(&motion->b))return 0;
 const uint8_t *p=motion->b.model->root.bytes;
 const unsigned state=half(p+0x2f4);
 if(p[0x2f7]||(state!=0x0102&&state!=0x0202))return 0;
 if(state==0x0102&&!p[0x2f6])
  return bound_resource_rows(motion,0x560,0x568)||bound_resource_rows(motion,0x584,0x584)||
         bound_resource_rows(motion,0x5a8,0x5a8);
 return p[0x2f6]<=(state==0x0102?1u:4u)&&bound_resource_rows(motion,0x370,0x388);
}

/* Damage and effects consume the same completed 2A8578 invocation.
 * The caller chooses C0 or C1 and validates the authored row and blend. */
int gh_actor_motion_matches_enemy_call(const gh_enemy_entry *entry,
 const gh_actor_motion *m,unsigned allowed,int release_previous,uint32_t start)
{
 if(!entry||!m)return 0;
 const gh_actor_motion_invocation *c=&m->original_call;
 const gh_object_view *r=&entry->resource;
 if(!m->bound||!m->complete||!m->sequence_valid||m->b.model!=&entry->initialize.model.model||
    m->b.model->motion_owner!=m||m->b.work!=entry->b.work||
    !r->bytes||m->b.resource!=r->bytes||m->b.resource_bytes!=r->file_extent||
    m->motion.bytes!=r->bytes||m->motion.size!=r->file_extent||
    m->b.borrowed_resource_owner||m->b.borrowed_resource_entry||m->b.borrowed_resource_pools||
    m->b.borrowed_resource_handle||m->b.borrowed_resource_snapshot_known||
    !c->complete||c->release_previous!=release_previous||c->model!=m->b.model||c->work!=m->b.work||
    c->resource!=r->bytes||c->resource_bytes!=r->file_extent||c->motion_offset!=m->motion.offset||
    c->candidate_offset!=m->sequence_offset||c->start_frame_bits!=start||m->start_frame_bits!=start||
    c->blend_frames!=m->blend_frames||c->flags!=m->flags||(c->flags&~allowed))return 0;
 return 1;
}

static int bound_zero_start_call(const gh_actor_motion *,uint32_t);

/* EM27 uses the MD0 flight rows at 24F958 and landing rows at 250210.
 * 2740D8 may choose either mirror before the first 24FFAC invocation. */
static int em27_launch_owner(const gh_actor_motion_bindings *b,unsigned lost)
{
 if(!b||!b->model||!b->work||b->work->room!=0x101||b->model->work!=b->work||
    !b->model->root.bytes||b->model->root.size<=0x17c3||!b->resource||b->resource_bytes<0x570||
    b->borrowed_resource_owner||b->borrowed_resource_entry||b->borrowed_resource_pools||
    b->borrowed_resource_handle||b->borrowed_resource_snapshot_known)return 0;
 const uint8_t *p=b->model->root.bytes;
 if(p[0x17c3]>1||rd(p+0x564)!=0x227||rd(p+0x6ec)||!half(p+0x54a)||rd(p+0x17b4)!=5||
    rd(p+0x17ac)!=half(p+0x54a)+lost||rd(p+0x17ac)>half(p+0x548)||
    !gh_enemy_entry_model_is_placed_em27(b->model))return 0;
 const gh_enemy_entry *e=b->model->enemy_entry;
 return e->resource.file_extent_known&&e->resource.file_extent<=e->resource.size&&
    gh_enemy_entry_has_exchange_item(e)&&e->resource.bytes==b->resource&&
    e->resource.file_extent==b->resource_bytes;
}

/* 254450 takes the default air pair for a surviving OM364 victim.
 * Its Take source can retire during flight. Retain the receiver's loss,
 * registered MD0 and original call instead of holding the OM slot. */
static int wave4_blast_resource(const gh_actor_motion_bindings *b)
{
 if(!b||!gh_enemy_entry_model_is_r101_wave4(b->model)||b->model->root.size<=0x17c3||
    b->borrowed_resource_owner||b->borrowed_resource_entry||b->borrowed_resource_pools||
    b->borrowed_resource_handle||b->borrowed_resource_snapshot_known)return 0;
 const gh_enemy_entry *entry=b->model->enemy_entry;
 const uint8_t *p=b->model->root.bytes;
 return b->work==entry->b.work&&b->resource==entry->resource.bytes&&
    b->resource_bytes==entry->resource.file_extent&&b->resource_bytes>=0x5d0&&
    half(p+0x2f4)==0x0801&&p[0x2f7]==2&&p[0x2f6]<=5&&p[0x17c3]<=1&&
    (int16_t)half(p+0x54a)>0&&rd(p+0x17b4)==50&&rd(p+0x17ac)==half(p+0x54a)+50u&&
    rd(p+0x17ac)<=half(p+0x548)&&!rd(p+0x6ec)&&!rd(p+0x6f0)&&!rd(p+0x700)&&!rd(p+0x704);
}

int gh_actor_motion_bound_wave4_blast(const gh_actor_motion *m)
{
 if(!m||!wave4_blast_resource(&m->b)||!bound_zero_start_call(m,3))return 0;
 const uint8_t *p=m->b.model->root.bytes;
 /* 254C7C sets bit 8 on the last air sample after the ray has committed phase 2 or 4. */
 return (p[0x2f6]==1||p[0x2f6]==2||p[0x2f6]==4)&&m->flags==2u*p[0x17c3]&&
    bound_resource_rows(m,0x5b8,0x5b8);
}

static int em27_recoil_resource(const gh_actor_motion_bindings *b)
{
 if(!em27_launch_owner(b,5))return 0;
 const uint8_t *p=b->model->root.bytes;
 return half(p+0x2f4)==0x301&&!p[0x2f7]&&p[0x2f6]<=3;
}

/* 272134 and 272344 use the same 28FB88 direct damage as MD1.
 * Stages zero and one add ten to the retained five-point loss. */
int gh_actor_motion_em27_wall_resource(const gh_actor_motion_bindings *b)
{
 if(!em27_launch_owner(b,15)||b->resource_bytes<0x5b0||((const uint8_t *)b->work)[0x5b1]>1)return 0;
 const uint8_t *p=b->model->root.bytes;
 return half(p+0x2f4)==0x401&&p[0x2f6]>=2&&p[0x2f6]<=5&&p[0x2f7]<=1&&!rd(p+0x6f4);
}

int gh_actor_motion_bound_em27_recoil(const gh_actor_motion *motion)
{
 if(!motion||!em27_recoil_resource(&motion->b))return 0;
 const uint8_t *p=motion->b.model->root.bytes;
 const int landing=p[0x2f6]==3;
 return (p[0x2f6]||(rd(p+0x16d0)&0x1000u))&&
    bound_resource_rows(motion,landing?0x560:0x548,landing?0x568:0x558)&&
    bound_zero_start_call(motion,landing?5:2)&&motion->flags==2u*p[0x17c3];
}

int gh_actor_motion_bound_em00_recoil(const gh_actor_motion *motion)
{
 if(!motion||!registered_em00_recoil_resource(&motion->b)||
    !bound_resource_rows(motion,0x548,0x568))return 0;
 const uint8_t *p=motion->b.model->root.bytes;
 /* On a later step the bound motion/SEQ pair survives the per-frame
  * behavior reset. The fresh entry still requires the original hit flag. */
 return !half(p+0x54a)||p[0x2f6]!=0||(rd(p+0x16d0)&0x1000u)!=0;
}

static int registered_arena_md2_resource(const gh_actor_motion_bindings *,size_t);

/* Both 4413CC/D0 and 4415BC/C0 select the ordinary air and landing
 * pairs of the registered boss's own EM04 resource. */
static int registered_boss_recoil_resource(const gh_actor_motion_bindings *b)
{
 if(!b||!b->model||!b->work||b->work->room!=0x103||b->model->work!=b->work||
    !b->model->root.bytes||b->model->root.size<=0x17c3||b->borrowed_resource_owner||
    b->borrowed_resource_entry||b->borrowed_resource_pools||b->borrowed_resource_handle||
    b->borrowed_resource_snapshot_known)return 0;
 const uint8_t *p=b->model->root.bytes;
 const unsigned stamp=half(p+0x640);
 if(stamp>1||p[0x1650]!=15||
    half(p+0x2fe)!=0x204||rd(p+0x564)!=0x214u+stamp||p[0x17c3]>1||
    (int16_t)half(p+0x54a)<=0||rd(p+0x6e4)||rd(p+0x6e8)||rd(p+0x6ec)||
    rd(p+0x6f0)||rd(p+0x700)||rd(p+0x704)||rd(p+0x70c)||rd(p+0x730)||rd(p+0x738)||
    !gh_enemy_entry_model_has_registered_resource(b->model))return 0;
 const gh_enemy_entry *e=b->model->enemy_entry;
 return gh_enemy204_is_r103_entry(&e->request,b->work->room)&&e->request.entry_number==stamp&&
    e->request.dependency_kind==0x214u+stamp&&e->initialize.model.occurrence==3u+stamp&&
    b->work==e->b.work&&b->resource==e->resource.bytes&&b->resource_bytes==e->resource.file_extent&&
    b->resource_bytes>=0x5e0;
}

/* 254C7C sets bit 8 after updating the phase on the landing sample.
 * 2 and 4 therefore still refer to the airborne clip, not the floor. */
int gh_actor_motion_bound_twin_radial(const gh_actor_motion *m)
{
 if(!m||!registered_boss_recoil_resource(&m->b)||!bound_zero_start_call(m,3))return 0;
 const uint8_t *p=m->b.model->root.bytes;
 const unsigned phase=p[0x2f6];
 if(half(p+0x2f4)!=0x0801||p[0x2f7]!=2||phase>5||!gh_twin_radial_damage(p)||
    m->flags!=2u*p[0x17c3])return 0;
 const size_t row=phase==3?0x5c0:phase==5?0x5c8:0x5b8;
 return bound_resource_rows(m,row,row);
}

static int registered_boss_air(const gh_actor_motion_bindings *b)
{
 if(!registered_boss_recoil_resource(b))return 0;
 const uint8_t *p=b->model->root.bytes;
 return half(p+0x2f4)==0x0901&&p[0x2f6]<=3&&!p[0x2f7];
}

/* 2515DC binds 578 and 2519DC binds 584 after the extra ten
 * wall damage. Authenticate the caller separately from the lethal
 * EM00/EM03 projectile path, which also binds these two rows. */
int gh_actor_motion_bound_twin_wall(const gh_actor_motion *m)
{
 if(!m||!registered_boss_recoil_resource(&m->b)||!bound_zero_start_call(m,3))return 0;
 const uint8_t *p=m->b.model->root.bytes;
 if((rd(p+0x2f4)!=0x30401u&&rd(p+0x2f4)!=0x50401u)||m->flags!=2u*p[0x17c3]||
    !gh_twin_wall_damage(p))return 0;
 const size_t row=p[0x2f6]==3?0x578:0x584;
 return bound_resource_rows(m,row,row);
}

int gh_actor_motion_registered_card_air(const gh_actor_motion_bindings *b)
{
 if(!b||!b->model||!b->model->enemy_entry||!b->work||
    b->borrowed_resource_owner||b->borrowed_resource_entry||b->borrowed_resource_pools||
    b->borrowed_resource_handle||b->borrowed_resource_snapshot_known)return 0;
 const gh_enemy_entry *e=b->model->enemy_entry;
 if(b->work!=e->b.work||b->resource!=e->resource.bytes||
    b->resource_bytes!=e->resource.file_extent||b->resource_bytes<0x5e8||
    (!gh_enemy_em27_knockdown_owner(b->model)&&!gh_registered_em27_room_air(b->model)))return 0;
 const uint8_t *p=b->model->root.bytes;
 return half(p+0x2f4)==0x0901&&p[0x2f6]<=3&&!p[0x2f7]&&p[0x17c3]<=1&&
    (int16_t)half(p+0x54a)>0&&
    rd(p+0x17ac)==half(p+0x54a)&&rd(p+0x17ac)<=half(p+0x548)&&rd(p+0x17b4)==12&&
    !rd(p+0x6e4)&&!rd(p+0x6e8)&&!rd(p+0x6ec)&&!rd(p+0x6f0)&&!rd(p+0x700)&&
    !rd(p+0x704)&&!rd(p+0x708)&&!rd(p+0x70c)&&!rd(p+0x730)&&!rd(p+0x738);
}


static int bound_default_air(const gh_actor_motion *motion)
{
 const uint8_t *p=motion->b.model->root.bytes;
 const int landed=p[0x2f6]==3;
 const size_t row=landed?0x5d8:0x5d0;
 return bound_zero_start_call(motion,landed?0:3)&&bound_resource_rows(motion,row,row)&&
    motion->flags==(p[0x17c3]?2u:0u);
}

int gh_actor_motion_bound_boss_air(const gh_actor_motion *motion)
{
 return motion&&registered_boss_air(&motion->b)&&bound_default_air(motion);
}

int gh_actor_motion_bound_card_air(const gh_actor_motion *motion)
{
 return motion&&gh_actor_motion_registered_card_air(&motion->b)&&bound_default_air(motion);
}

/* R103 unarmed MD1 uses the same default5D0/5D8 air pair. */
/* Unarmed EM03 in the opening formation uses the second EM02 skeleton.
 * Keep the recoil bound to the actual damage debit through every Move. */
int gh_opening_unarmed_md1(const gh_actor_motion_bindings *b)
{
  if (!b || !b->work || !registered_unarmed_resource(b, 0x203, 1, 0x5e0) ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known ||
      !gh_enemy_entry_model_is_default_counter(b->model) ||
      !gh_enemy_entry_model_has_registered_resource(b->model))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  return b->model->root.size >= 0x1944 && e->initialize.model.occurrence == 1 && !e->request.appearance &&
         half(p + 0x640) == e->request.entry_number && !p[0x1650] && !rd(p + 0x16c4) &&
         !rd(p + 0x6f0) && !rd(p + 0x700) && !rd(p + 0x704) && !rd(p + 0x708);
}

static int opening_launch_actor(const gh_actor_motion_bindings *b)
{
  if (!gh_opening_unarmed_md1(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned hp = half(p + 0x54a);
  return hp && hp < 0x8000 && rd(p + 0x17ac) <= half(p + 0x548);
}

/* 20DC5C restored HP. This remains the same real enemy and resource
 * during the lift, landing and the final AI selection in 2557F8. */
int gh_opening_escape_resource(const gh_actor_motion_bindings *b)
{
  if (!opening_launch_actor(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return rd(p + 0x17b4) == 6 && rd(p + 0x17ac) == half(p + 0x54a) && (p[0x17b8] == 1 || p[0x17b8] == 2) &&
         !p[0x1867] && rd(p + 0x17c4) == UINT32_MAX && !half(p + 0x17c8);
}

int gh_opening_recoil_resource(const gh_actor_motion_bindings *b)
{
  if (!gh_opening_unarmed_md1(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned action = half(p + 0x2f4), power = rd(p + 0x17b4), hp = half(p + 0x54a);
  const unsigned before = rd(p + 0x17ac);
  if (before > half(p + 0x548) || hp >= 0x8000)
    return 0;
  /* 20BAD4 can relaunch a spent MD1. The current hit already saved
   * zero before setting 0301, while the previous damage stays paid. */
  if (!hp) {
    if (power != 10 || (before ? !gh_enemy_paid_hit(p, power)
                              : (rd(p + 0x17a4) < power || rd(p + 0x17a8) < power)))
      return 0;
    return (action == 0x301 && !p[0x2f7] && p[0x2f6] <= 3) ||
           (action == 0x401 && p[0x2f7] <= 1 && p[0x2f6] >= 2 && p[0x2f6] <= 5 && !rd(p + 0x6f4) &&
            ((const uint8_t *)b->work)[0x5b1] <= 8);
  }
  return ((action == 0x401 && gh_enemy_paid_hit_with_extra(p, 25, 10) && p[0x2f7] <= 1 &&
           !rd(p + 0x6f4) && p[0x2f6] >= 2 && p[0x2f6] <= 5 && ((const uint8_t *)b->work)[0x5b1] <= 1) ||
          (!p[0x2f7] && gh_enemy_paid_hit(p, power) &&
           ((action == 0x801 && power == 6 && p[0x2f6] <= 5) ||
            (action == 0x301 && power == 25 && p[0x2f6] <= 3))));
}

int gh_opening_air_bound(const gh_actor_motion *m)
{
  if (!m || !gh_opening_recoil_resource(&m->b) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  if (half(p + 0x2f4) != 0x801 || !p[0x2f6] || m->blend_frames != 3 || m->flags != 2u * p[0x17c3])
    return 0;
  /* Landing is selected one sample before the next bind. */
  const size_t row = 0x5b8u + 8u * ((p[0x2f6] - 1u) / 2u);
  return bound_resource_rows(m, row, row);
}

static int registered_r103_md1_air(const gh_actor_motion_bindings *b)
{
  if (!b || !b->work || b->work->room != 0x103 || !gh_actor_motion_registered_arena_deflect(b) ||
      !gh_enemy_entry_model_has_registered_resource(b->model))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (int16_t)half(p + 0x54a) > 0 && rd(p + 0x17ac) == half(p + 0x54a) && rd(p + 0x17b4) == 12 &&
         p[0x17c3] <= 1 && !rd(p + 0x6e4) && !rd(p + 0x6e8) && !rd(p + 0x6ec) && !rd(p + 0x6f0) &&
         !rd(p + 0x700) && !rd(p + 0x704) && !rd(p + 0x708) && !rd(p + 0x70c) && !rd(p + 0x730) &&
         !rd(p + 0x738);
}
static int registered_attached_air(const gh_actor_motion_bindings *b)
{
 if(registered_r103_md1_air(b)||gh_opening_escape_resource(b))return 1;
 return b->work&&b->work->room==0x101&&registered_unarmed_resource(b,0x203,1,0x5f0)&&
    gh_registered_em03_owner361(b->model->enemy_entry)&&b->model->external_borrowers&&
    !b->borrowed_resource_owner&&!b->borrowed_resource_entry&&!b->borrowed_resource_handle&&
    !b->borrowed_resource_pools&&!b->borrowed_resource_snapshot_known;
}

/*2557F8 sets434 bit8 for the last airborne sample even after the
 * floor query publishes phase2. Phase3 alone samples the landing A8C. */
static int bound_r104_air_recovery(const gh_actor_motion *motion)
{
  if (!motion || !gh_actor_motion_r104_wall_resource(&motion->b))
    return 0;
  const uint8_t *p = motion->b.model->root.bytes;
  const unsigned phase = p[0x2f6];
  if (half(p + 0x2f4) != 0x901 || phase < 1 || phase > 3 || p[0x2f7] || !half(p + 0x54a) ||
      half(p + 0x54a) >= 0x8000 || rd(p + 0x17ac) != half(p + 0x54a) || rd(p + 0x17b4) != 12 ||
      rd(p + 0x16d4) != 0x08001000u || rd(p + 0x6e4) || rd(p + 0x6e8) || rd(p + 0x700) || rd(p + 0x704) ||
      rd(p + 0x70c))
    return 0;
  /* 268788 publishes the pressure tint after the first air sample.
  * The next dispatch sees it before 2557F8 sets 1000 for sampling. */
  const unsigned behavior = rd(p + 0x16d0);
  if ((behavior & ~0x11800u) != 0x24200002u || (!(behavior & 0x1000u) && !(behavior & 0x800u)) ||
      ((behavior & 0x800u) && (!rd(p + 0x16ec) || rd(p + 0x16ec) > 300u)))
    return 0;
  const int landing = phase == 3;
  if (!gh_actor_motion_r104_wall_call(motion, landing ? 0 : 3) ||
      !gh_actor_motion_r104_wall_row(motion, landing ? 0xa8c : 0xa84) ||
      motion->motion.frames != (landing ? 24u : 20u))
    return 0;
  const size_t o = motion->sequence_offset, n = motion->b.resource_bytes;
  if (o > n || n - o < 0x20)
    return 0;
  const uint8_t *seq = motion->b.resource + o;
  return !memcmp(seq, "SEQ\0", 4) && rd(seq + 8) == 0x20 && half(seq + 0xc) == 0x20 &&
         half(seq + 0xe) == (landing ? 2u : 1u) && half(seq + 0x10) == (landing ? 0x38u : 0x2cu) &&
         half(seq + 0x12) == (landing ? 0u : 1u) && half(seq + 0x14) == (landing ? 0x38u : 0x34u) &&
         !half(seq + 0x16);
}

/* 20DB14 restored the saved HP. 2557F8 shares the two MD2 pairs
 * with the arena. Validate this formation's own EM02 and hit ledger. */
int gh_actor_motion_opening_md2_air(const gh_actor_motion_bindings *b)
{
  if (!b || !b->work || b->work->room != 0x100 || !gh_actor_motion_registered_em0a_resource(b) ||
      !gh_enemy_entry_model_has_registered_resource(b->model) || b->model->root.size <= 0x17c3)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  return e && !e->request.entry_number && e->request.appearance == 3 && !half(p + 0x640) &&
         p[0x1650] == 3 && rd(p + 0x564) == 0x20a && half(p + 0x2f4) == 0x901 && p[0x2f6] <= 3 &&
         !p[0x2f7] && p[0x17c3] <= 1 && (int16_t)half(p + 0x54a) > 0 &&
         half(p + 0x54a) <= half(p + 0x548) && rd(p + 0x17ac) == half(p + 0x54a) && rd(p + 0x17b4) == 12 &&
         !rd(p + 0x6e4) && !rd(p + 0x6e8) && !rd(p + 0x6ec) && !rd(p + 0x70c) && !rd(p + 0x730) &&
         !rd(p + 0x738);
}

int gh_actor_motion_bound_em00_air_recovery(const gh_actor_motion *motion)
{
 if(!motion)return 0;
 if(bound_r104_air_recovery(motion))return 1;
 if(gh_r605_em11_bound_air(motion))return 1;
 if(gh_actor_motion_bound_boss_air(motion)||gh_actor_motion_bound_card_air(motion))
    return motion->b.model->root.bytes[0x2f6]!=0;
 const gh_actor_motion_bindings *b=&motion->b;
 const int gate=b->work&&b->work->room==0x102&&gh_actor_motion_registered_em0a_resource(b)&&
    gh_enemy_entry_model_has_registered_resource(b->model)&&half(b->model->root.bytes+0x640)==2&&
    b->model->root.bytes[0x1650]==5&&!rd(b->model->root.bytes+0x16c4);
 const int arena=gate||registered_arena_md2_resource(b,0xa94)||gh_actor_motion_opening_md2_air(b);
 const int attached=registered_attached_air(b);
 if(!arena&&!attached&&(!registered_unarmed_resource(&motion->b,0x200,0,0x5e0)||
    !gh_enemy_entry_model_has_registered_resource(motion->b.model)))return 0;
 const uint8_t *p=motion->b.model->root.bytes;
 if(half(p+0x2f4)!=0x0901||p[0x2f7]||p[0x2f6]<1||p[0x2f6]>3||
    (int16_t)half(p+0x54a)<=0||rd(p+0x6f0)||rd(p+0x700)||rd(p+0x704))return 0;
 /* The floor ray commits phase 2 before the final airborne sample.
  * Phase 3 alone owns the landing row and its zero-frame blend. */
 if(arena&&(p[0x17c3]>1||rd(p+0x6e4)||rd(p+0x6e8)||rd(p+0x6ec)||
    rd(p+0x70c)||rd(p+0x730)||rd(p+0x738)))return 0;
 const size_t row=(arena?0xa84u:0x5d0u)+(p[0x2f6]==3?8u:0u);
 const gh_actor_motion_invocation *call=&motion->original_call;
 return bound_resource_rows(motion,row,row)&&!motion->start_frame_bits&&
    motion->blend_frames==(p[0x2f6]==3?0u:3u)&&motion->flags==(p[0x17c3]?2u:0u)&&
    call->complete&&call->release_previous&&call->model==motion->b.model&&
    call->resource==motion->b.resource&&call->resource_bytes==motion->b.resource_bytes&&
    call->work==motion->b.work&&call->motion_offset==motion->motion.offset&&
    call->candidate_offset==motion->sequence_offset&&!call->start_frame_bits&&
    call->blend_frames==motion->blend_frames&&call->flags==motion->flags;
}

int gh_actor_motion_registered_em00_wall_resource(const gh_actor_motion_bindings *b)
{
 return gh_r102_wall_resource(b)||(registered_unarmed_resource(b,0x200,0,0x58c)&&live_charge_receiver(b));
}

/* 271EB0 changes the selector while the recoil clip is still bound.
 * Once 2508D8 binds its own clip, validate that row for the next phase. */
int gh_actor_motion_bound_em00_wall(const gh_actor_motion *motion)
{
 if(motion&&gh_r102_wall_resource(&motion->b))return gh_r102_wall_bound(motion);
 if(!motion||!gh_actor_motion_registered_em00_wall_resource(&motion->b))return 0;
 const uint8_t *p=motion->b.model->root.bytes;
 if(half(p+0x2f4)!=0x0401||p[0x2f7])return 0;
 switch(p[0x2f6]){
 case 2: return bound_resource_rows(motion,0x548,0x568);
 case 3: case 4: return bound_resource_rows(motion,0x578,0x578);
 case 5: return bound_resource_rows(motion,0x584,0x584);
 default: return 0;
 }
}

int gh_actor_motion_bound_em00_death(const gh_actor_motion *motion)
{
 if(!motion||!motion->b.model||!motion->b.model->root.bytes||
    motion->b.model->root.size<0x17c4)return 0;
 const uint8_t *p=motion->b.model->root.bytes;
 const unsigned state=half(p+0x2f4);
 if((state!=0x0102&&state!=0x0202)||p[0x2f7]||half(p+0x54a)||rd(p+0x17b4)!=80||
    !registered_unarmed_resource(&motion->b,0x200,0,0x570))return 0;
 /* The landed clip remains bound until 25ED00 selects the default death row. */
 if(state==0x0102&&!p[0x2f6]&&bound_resource_rows(motion,0x560,0x568))return 1;
 return p[0x2f6]<=(state==0x0102?1u:4u)&&bound_resource_rows(motion,0x370,0x388);
}

/* EM04's arena MD2 shares the EM0A rows, but must retain its own issued
 * model, motion resource and occurrence across 2A8578 transitions. */
static int registered_arena_md2_resource(const gh_actor_motion_bindings *b,size_t extent)
{
 if(!b||!b->work||b->work->room!=0x103||!b->model||b->model->work!=b->work||
    !b->model->enemy_entry||b->borrowed_resource_owner||b->borrowed_resource_entry||
    b->borrowed_resource_pools||b->borrowed_resource_handle||b->borrowed_resource_snapshot_known)return 0;
 const gh_enemy_entry *e=b->model->enemy_entry;
 return e->request.object_kind==0x204&&b->work==e->b.work&&
    gh_effect_registered_em0a_charge_owner(b->model,&e->object.view)&&
    b->resource==e->resource.bytes&&b->resource_bytes==e->resource.file_extent&&
    b->resource_bytes>=extent;
}

int gh_actor_motion_registered_arena_md2_lethal_fall(const gh_actor_motion_bindings *b)
{
 if(!registered_arena_md2_resource(b,0xacc)||!b->model->root.bytes||
    b->model->root.size<0x17d0||!gh_enemy_entry_model_has_registered_resource(b->model))return 0;
 const uint8_t *p=b->model->root.bytes;
 const gh_actor_motion *m=b->model->motion_owner;
 const uint32_t saved=rd(p+0x17ac),behavior=rd(p+0x16d0);
 return m&&m->b.model==b->model&&m->b.work==b->work&&m->b.resource==b->resource&&
    m->b.resource_bytes==b->resource_bytes&&half(p+0x2f4)==0x0701&&p[0x2f6]<=1&&!p[0x2f7]&&
    p[0x17c3]==1&&!half(p+0x54a)&&saved&&saved<=12&&saved<=half(p+0x548)&&rd(p+0x17b4)==12&&
    (behavior==0x04200002u||behavior==0x04201002u)&&rd(p+0x16d4)==0x08000000u&&
    rd(p+0x16c4)==2&&!p[0x17b9]&&!p[0x17ba]&&p[0x17bb]==1&&!p[0x17bc]&&p[0x17bd]==1&&
    !rd(p+0x6e4)&&!rd(p+0x6e8)&&!rd(p+0x6ec)&&!rd(p+0x6f0)&&!rd(p+0x700)&&
    !rd(p+0x704)&&!rd(p+0x70c)&&!rd(p+0x730)&&!rd(p+0x738);
}

/* The ordinary front response uses EM04's own MD2, not a borrowed EM02. */
int gh_actor_motion_registered_arena_md2_front(const gh_actor_motion_bindings *b)
{
 if(!registered_arena_md2_resource(b,0x9c8))return 0;
 const uint8_t *p=b->model->root.bytes;
 return half(p+0x2f4)==1&&p[0x2f6]<=1&&!p[0x2f7]&&!p[0x17c3]&&
    half(p+0x54a)>0&&half(p+0x54a)<0x8000&&
    !rd(p+0x6e4)&&!rd(p+0x6e8)&&!rd(p+0x6ec)&&!rd(p+0x6f0)&&
    !rd(p+0x700)&&!rd(p+0x704)&&!rd(p+0x70c)&&!rd(p+0x730)&&!rd(p+0x738);
}

int gh_actor_motion_registered_em0a_recoil(const gh_actor_motion_bindings *b)
{
 if(b&&b->work&&b->work->room==0x103){
  if(!registered_arena_md2_resource(b,0xa28))return 0;
  const uint8_t *p=b->model->root.bytes;
  return half(p+0x2f4)==0x0301&&p[0x2f6]<=3&&!p[0x2f7]&&p[0x17c3]<=1&&
      ((rd(p+0x17b4)==20&&half(p+0x54a)>0&&half(p+0x54a)<0x8000)||
       (rd(p+0x17b4)==5&&!half(p+0x54a)&&rd(p+0x17ac)>0&&rd(p+0x17ac)<=5&&
        !rd(p+0x6f0)&&!rd(p+0x700)&&!rd(p+0x704)))&&
      !rd(p+0x6ec)&&!rd(p+0x70c)&&!rd(p+0x730)&&!rd(p+0x738);
 }
 if(!registered_unarmed_resource(b,0x20a,2,0xa28))return 0;
 const uint8_t *p=b->model->root.bytes;
 const int exhausted=b->work&&(b->work->room==0x105||b->work->room==0x101)&&rd(p+0x17b4)==5&&p[0x17c3]<=1&&
    !half(p+0x54a)&&rd(p+0x17ac)>0&&rd(p+0x17ac)<=5&&!rd(p+0x6ec)&&
    !rd(p+0x6f0)&&!rd(p+0x700)&&!rd(p+0x704);
 const int launch = gh_enemy_unarmed_launch_paid(p) && gh_actor_motion_registered_em0a_resource(b) &&
                    gh_enemy_entry_model_has_registered_resource(b->model);
 return half(p+0x2f4)==0x0301&&p[0x2f6]<=3&&!p[0x2f7]&&(rd(p+0x17b4)==80||exhausted||launch);
}

int gh_actor_motion_registered_em0a_resource(const gh_actor_motion_bindings *b)
{
 if(!registered_unarmed_resource(b,0x20a,2,0xb5c))return 0;
 const uint8_t *p=b->model->root.bytes;
 return !rd(p+0x6f0)&&!rd(p+0x700)&&!rd(p+0x704);
}

static int registered_md2_wall_paid(const gh_actor_motion_bindings *b)
{
  if (!b || !b->work || !b->model || !b->model->root.bytes || b->model->root.size < 0x17c4 ||
      !gh_actor_motion_registered_em0a_resource(b) ||
      !gh_enemy_entry_model_has_registered_resource(b->model))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (p[0x17c3] > 1)
    return 0;
  const unsigned power = rd(p + 0x17b4), hp = half(p + 0x54a);
  if (power == 5)
    return b->work->room == 0x101 && !hp && !rd(p + 0x6ec) && gh_enemy_paid_hit(p, power);
  const unsigned extra = gh_enemy_wall_debit(((const uint8_t *)b->work)[0x5b1]);
  if (!hp)
    return extra && gh_enemy_unarmed_launch_paid(p);
  return hp < 0x8000 && (gh_enemy_unarmed_launch_power(power) || power == 80) && extra &&
         gh_enemy_paid_hit_with_extra(p, power, extra);
}

int gh_actor_motion_registered_em0a_wall_resource(const gh_actor_motion_bindings *b)
{
  if (!registered_md2_wall_paid(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return half(p + 0x2f4) == 0x401 && p[0x2f6] >= 2 && p[0x2f6] <= 5 && p[0x2f7] <= 1;
}

int gh_actor_motion_registered_em0a_wall_clip(const gh_actor_motion_bindings *b, size_t motion,
                                              size_t sequence)
{
  if (!gh_actor_motion_registered_em0a_wall_resource(b))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  const unsigned row =
      gh_enemy_wall_row(e->b.boot_elf, e->b.boot_elf_bytes, p, b->work->room, p[0x2f6] >= 4);
  return row && span(b->resource_bytes, row, 8) && motion == rd(b->resource + row) &&
         sequence == rd(b->resource + row + 4);
}

int gh_actor_motion_bound_md2_wall(const gh_actor_motion *m)
{
  if (!m || !gh_actor_motion_registered_em0a_wall_clip(&m->b, m->motion.offset, m->sequence_offset))
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  return (p[0x2f6] == 3 || p[0x2f6] == 5) && m->flags == 2u * p[0x17c3] && m->blend_frames == 3 &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0);
}

/* 274FE8 clears the collision side before entering the get-up.
 * The original call still identifies the issued recovery. */
int gh_actor_motion_md2_wall_landing(const gh_actor_motion *m)
{
  return m && registered_md2_wall_paid(&m->b) && half(m->b.model->root.bytes + 0x2f4) != 0x401 &&
         m->blend_frames == 3 && m->flags == 2u * m->b.model->root.bytes[0x17c3] &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) &&
         (bound_resource_rows(m, 0xa38, 0xa38) || bound_resource_rows(m, 0xa58, 0xa58));
}

/* 250654 and 251A40 both reach 274FE8. Once it selects a get-up
 * the landing is still bound but the flight selector no longer exists. */
int gh_actor_motion_md2_getup_landing(const gh_actor_motion *m)
{
  if (!m || !gh_actor_motion_registered_em0a_resource(&m->b))
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  if (rd(p + 0x2f4) != 0xd01 || !half(p + 0x54a) || p[0x17c3] > 1)
    return 0;
  if (m->blend_frames == 3)
    return gh_actor_motion_md2_wall_landing(m);
  return gh_enemy_entry_model_has_registered_resource(m->b.model) && gh_enemy_unarmed_launch_paid(p) &&
         bound_zero_start_call(m, 5) && m->flags == 2u * p[0x17c3] && bound_resource_rows(m, 0xa10, 0xa20);
}

/* 443170[20A-205] -> 259C08 chooses B2C/B34 using the *prior* SEQ200.
 * Both flips later publish SEQ10. Verify the completed sample at +41C,
 * not the next time at +430 or a guessed choice from the new flags. */
int gh_actor_motion_arena_md2_flip_sample(const gh_actor_motion *m,const uint8_t *p)
{
 if(!m||!m->b.resource||!p)return 0;
 const uint8_t *r=m->b.resource;const size_t n=m->b.resource_bytes,o=m->sequence_offset;
 if(n<0xb3c||o>n||n-o<0x1c||m->step_stage||m->sequence_stage||m->sequence_pending||
    !isfinite(m->sequence_time)||memcmp(p+0x41c,&m->sequence_time,4))return 0;
 const size_t row=m->motion.offset==rd(r+0xb2c)?0xb2c:0xb34;
 gh_motion_view clip;
 if(m->motion.offset!=rd(r+row)||o!=rd(r+row+4)||
    gh_motion_open_mtb3(r,n,m->motion.offset,&clip)||clip.frames!=m->motion.frames||
    clip.count!=m->motion.count||clip.flags!=m->motion.flags||memcmp(r+o,"SEQ\0",4)||
    r[o+0x1b]!=1||half(r+o+0x12)!=2)return 0;
 const size_t table=half(r+o+0x10);
 if(table>n-o||n-o-table<16)return 0;
 const uint8_t *interval=r+o+table+8;
 return half(interval+4)==0x10&&m->sequence_time>=half(interval)&&m->sequence_time<=half(interval+2);
}

/* 25E790 sends EM04's own dependency 20A to the 25E8D4 pair.
 * The old flip is replaced during 2A8578, before the sound callback. */
int gh_actor_motion_arena_md2_standing_death(const gh_actor_motion_bindings *b)
{
 if(!b||!b->model||!b->model->root.bytes||b->model->root.size<0x17c4)return 0;
 const uint8_t *p=b->model->root.bytes;
 const uint32_t before=rd(p+0x17ac),power=rd(p+0x17b4);
 return half(p+0x2f4)==2&&p[0x2f6]<=1&&!p[0x2f7]&&!half(p+0x54a)&&p[0x17c3]<=1&&
    /* The retained receipt stores nominal damage, including a saturated
     * final3/4/6 Square debit. Neither own death row changes this ledger. */
    (power==3||power==4||power==6)&&before>0&&before<=power&&before<=half(p+0x548)&&
    !rd(p+0x6e4)&&!rd(p+0x6e8)&&!rd(p+0x6ec)&&!rd(p+0x6f0)&&!rd(p+0x700)&&
    !rd(p+0x704)&&!rd(p+0x708)&&!rd(p+0x70c)&&!rd(p+0x730)&&!rd(p+0x738)&&
    registered_arena_md2_resource(b,0xb3c);
}

int gh_actor_motion_bound_em0a_standing_death(const gh_actor_motion *motion)
{
 if(!motion)return 0;
 if(gh_actor_motion_arena_md2_standing_death(&motion->b))
  return !motion->start_frame_bits&&motion->blend_frames==5&&
     motion->flags==(motion->b.model->root.bytes[0x17c3]?2u:0u)&&bound_resource_rows(motion,0xacc,0xad4);
 if(!gh_actor_motion_registered_em0a_resource(&motion->b))return 0;
 const uint8_t *p=motion->b.model->root.bytes;
 return half(p+0x2f4)==2&&p[0x2f6]<=1&&!p[0x2f7]&&!half(p+0x54a)&&
    bound_resource_rows(motion,0xacc,0xad4);
}

int gh_actor_motion_registered_em0a_recover(const gh_actor_motion_bindings *b)
{
 if(!gh_actor_motion_registered_em0a_resource(b))return 0;
 const uint8_t *p=b->model->root.bytes;const unsigned state=half(p+0x2f4),hp=half(p+0x54a);
 const unsigned power=rd(p+0x17b4);
 const int legacy=hp&&hp<0x8000u&&!p[0x2f7]&&
    ((power==10&&state==0x0801&&(p[0x2f6]==2||p[0x2f6]==3))||
     ((power==10||power==80)&&state==0x0d01&&p[0x2f6]<=1));
 if(legacy)return 1;
 if (state == 0xd01 && !p[0x2f6] && !p[0x2f7] && hp && b->model->motion_owner &&
     b->model->motion_owner->b.model == b->model &&
     gh_actor_motion_md2_getup_landing(b->model->motion_owner))
   return 1;
 /* 2566C8 enters selector08 with HP0 as well: 254D58 binds A70 before
  * 254F04 first tests HP for death. Retain the genuine B54/A70 owner
  * across C1 release; no other zero-HP recovery or get-up is admitted. */
 if(!hp&&power==10&&state==0x0801&&!p[0x2f7]&&(p[0x2f6]==2||p[0x2f6]==3)&&
    gh_enemy_entry_model_has_registered_resource(b->model)){
  const gh_actor_motion *motion=b->model->motion_owner;
  if(motion&&motion->b.model==b->model&&motion->b.work==b->work&&
     motion->b.resource==b->resource&&motion->b.resource_bytes==b->resource_bytes&&
     motion->motion.bytes==b->resource&&!motion->start_frame_bits&&
     (p[0x2f6]==2||(motion->bound&&motion->complete&&motion->sequence_valid))){
   for(size_t row=0xa70;row<=0xb54;row+=0xe4)
    if(motion->motion.offset==rd(b->resource+row)&&
       motion->sequence_offset==rd(b->resource+row+4)&&
       (row==0xb54||motion->flags==(p[0x17c3]?2u:0u)))return 1;
  }
 }
 /* 274FE8 may select 010D with either of 253DE8's fall rows still bound.
  * 257948 does not read Take power. C1 clears original_call before old
  * effects are released, so retain the native row/phase witness as well
  * as validating a committed invocation when one is present. */
 if(!hp||hp>=0x8000u||state!=0x0d01||p[0x2f6]>1||p[0x2f7])return 0;
 const gh_actor_motion *motion=b->model->motion_owner;
 if(!motion||motion->b.model!=b->model||motion->b.work!=b->work||
    motion->b.resource!=b->resource||motion->b.resource_bytes!=b->resource_bytes||
    motion->motion.bytes!=b->resource||motion->motion.size!=b->resource_bytes||
    motion->start_frame_bits)return 0;
 const gh_actor_motion_invocation *call=&motion->original_call;
 if(call->complete&&(!call->release_previous||call->model!=b->model||call->work!=b->work||
    call->resource!=b->resource||call->resource_bytes!=b->resource_bytes||
    call->motion_offset!=motion->motion.offset||call->candidate_offset!=motion->sequence_offset||
    call->start_frame_bits||call->blend_frames!=motion->blend_frames||
    call->flags!=motion->flags))return 0;
 if(!call->complete&&(call->model||call->work||call->resource||call->resource_bytes||
    call->motion_offset||call->candidate_offset||call->start_frame_bits||
    call->blend_frames||call->flags||call->release_previous))return 0;
 /* A slide ends on 9A8 and can retain the prior kick. C1 may release it before
  * binding the B0C get-up. Require the same resource throughout. */
 if(!p[0x2f6]&&!p[0x17c3]&&motion->blend_frames==2&&
    !motion->flags&&gh_enemy_entry_model_has_r101_md2_recovery(b->model)&&
    motion->motion.offset==rd(b->resource+0x9a8)&&motion->sequence_offset==rd(b->resource+0x9ac)){
    if(motion->bound&&motion->complete&&motion->sequence_valid)return 1;
    return !call->complete&&!motion->bound&&!motion->complete&&!motion->sequence_valid&&
       motion->stage==1&&!motion->step_stage&&!motion->sequence_stage;
 }
 const int mirrored=p[0x17c3]==1&&b->work&&b->work->room==0x105;
 const size_t fall=mirrored?0xac4:0xabc;
 if(!p[0x2f6]&&motion->motion.offset==rd(b->resource+fall)&&
    motion->sequence_offset==rd(b->resource+fall+4)&&motion->blend_frames==5&&
    motion->flags==(mirrored?2u:0u)){
    if(motion->bound&&motion->complete&&motion->sequence_valid)return 1;
    /* motion_call stage2 has finished genuine C1 release but has not yet
     * replaced the old row. Move retains the pending get-up arguments. */
    return !call->complete&&!motion->bound&&!motion->complete&&
       !motion->sequence_valid&&motion->stage==1&&!motion->step_stage&&!motion->sequence_stage;
 }
 if(!motion->bound||!motion->sequence_valid||motion->stage<1||motion->stage>5||
    motion->blend_frames!=10||motion->flags!=(p[0x17c3]?2u:0u))return 0;
 if(!motion->complete&&(motion->step_stage||motion->sequence_stage))return 0;
 for(size_t row=0xb04;row<=0xb14;row+=8)
    if(motion->motion.offset==rd(b->resource+row)&&motion->sequence_offset==rd(b->resource+row+4))
       return !p[0x2f6]||motion->complete;
 return 0;
}

int gh_actor_motion_registered_em0a_fall(const gh_actor_motion_bindings *b)
{
 if(!registered_unarmed_resource(b,0x20a,2,0xb5c))return 0;
 const uint8_t *p=b->model->root.bytes;
 if(p[0x2f7]||rd(p+0x17b4)!=10||rd(p+0x6f0)||rd(p+0x700)||rd(p+0x704))return 0;
 if(half(p+0x2f4)==0x0a01&&p[0x2f6]<=3)return 1;
 /* 2566C8 writes0801/phase2 before25684C samples the STILL bound B54.
  * This authenticates that invocation suffix, not the next selector08 bind. */
 const gh_actor_motion *motion=b->model->motion_owner;
 return half(p+0x2f4)==0x0801&&p[0x2f6]==2&&motion&&motion->b.model==b->model&&
    motion->bound&&motion->sequence_valid&&motion->motion.bytes==b->resource&&
    motion->motion.offset==rd(b->resource+0xb54)&&motion->sequence_offset==rd(b->resource+0xb58);
}

/* The original R100 EM20 motion uses selector bit 2 for mirroring. */
int gh_actor_motion_mirror_supported(const gh_actor_model *model){
 if(!model||!model->root.bytes||model->root.size<0x642||!model->work||model->work->room!=0x100)return 0;
 const uint8_t *p=model->root.bytes;
 const int devil=half(p+0x2fe)==0x220&&rd(p+0x564)==0x220&&half(p+0x640)==0xff;
 const int west_recoil=model->root.size>0x17c3&&model->root.original_vtable214==0x4479c8&&
    half(p+0x2fe)==0x202&&rd(p+0x564)==0x200&&half(p+0x640)==10&&
    p[0x1650]==5&&rd(p+0x16c4)==6&&rd(p+0x17b4)==80&&!half(p+0x54a)&&
    (half(p+0x2f4)==0x0301||half(p+0x2f4)==0x0401||half(p+0x2f4)==0x0102)&&p[0x17c3];
 const gh_actor_motion *motion=model->motion_owner;
 return devil||west_recoil||(motion&&motion->b.model==model&&model->root.size>0x17c3&&
    p[0x17c3]&&(gh_actor_motion_registered_em0a_recoil(&motion->b)||
                 gh_actor_motion_registered_em00_recoil(&motion->b)));
}

int gh_actor_motion_r200_em01_approach_owner(const gh_actor_motion_bindings *b)
{
 if(!b||!b->model||!b->work||b->model->work!=b->work||
    !gh_enemy_entry_model_is_r200(b->model)||!gh_enemy_entry_model_has_registered_resource(b->model))return 0;
 const gh_enemy_entry *e=b->model->enemy_entry;const gh_object_view *r=&e->resource;
 const uint8_t *p=e->object.view.bytes;
 return b->work==e->b.work&&b->model==&e->initialize.model.model&&b->model->root.bytes==p&&
    e->object.view.size>=0x17d4&&e->object.view.original_vtable214==0x4479c8&&rd(p+0x214)==0x4479c8&&
    half(p+0x2fe)==0x201&&e->request.dependency_kind==0x201&&!e->request.dependency_flags&&
    rd(p+0x564)==0x201&&half(p+0x640)==e->request.entry_number&&p[0x1650]==e->request.appearance&&
    (int16_t)half(p+0x54a)>0&&p[0x17c3]<=1&&e->initialize.model.occurrence==1&&r->kind==0x201&&
    r->file_extent_known&&r->file_extent>=0xc8&&b->resource==r->bytes&&b->resource_bytes==r->file_extent&&
    !b->borrowed_resource_owner&&!b->borrowed_resource_entry&&!b->borrowed_resource_pools&&
    !b->borrowed_resource_handle&&!b->borrowed_resource_snapshot_known&&
    !rd(p+0x6ec)&&!rd(p+0x6f0)&&!rd(p+0x6f4)&&!rd(p+0x708)&&!rd(p+0x730)&&!rd(p+0x738);
}

unsigned gh_actor_motion_begin_flags(const gh_actor_motion_bindings *b)
{
 const gh_title_player_view *root=&b->model->root;
 const uint8_t *p=root->bytes;
 const int blowaway=p&&root->size>0x1650&&b->work&&b->work->room==0x102&&
    root->original_vtable214==0x4479c8&&half(p+0x2fe)==0x202&&rd(p+0x564)==0x20a&&
    half(p+0x640)==2&&p[0x1650]==5&&
    ((p[0x2f4]==1&&((p[0x2f5]==8&&p[0x2f7]==2)||(p[0x2f5]==0xd&&!p[0x2f7])))||
     (p[0x2f4]==2&&p[0x2f5]==1&&!p[0x2f7]&&!half(p+0x54a)));
 const int east_rear=p&&root->size>0x1650&&b->work&&b->work->room==0x102&&
    root->original_vtable214==0x4479c8&&half(p+0x2fe)==0x202&&rd(p+0x564)==0x200&&
    half(p+0x640)==3&&p[0x1650]==1&&p[0x2f4]==1&&!p[0x2f5]&&p[0x2f6]==2&&!p[0x2f7];
 const int r103_boss=p&&root->size>0x17c3&&b->work&&b->work->room==0x103&&
    root->original_vtable214==0x4479c8&&half(p+0x2fe)==0x204&&p[0x1650]==15&&
    half(p+0x640)<2&&rd(p+0x564)==0x214u+half(p+0x640);
 /* 276468 returns bit 2 from actor+17C3. The recovered caller passes that
  * bit with the selected clip across recoils, recovery and movement. */
 const int r104_em03=p&&root->size>=0x17c4&&b->work&&b->work->room==0x104&&
    root->original_vtable214==0x4479c8&&half(p+0x2fe)==0x203&&rd(p+0x564)==0x250&&
    !half(p+0x640);
 /* Original 276468 supplies the EM03 mirror bit to movement, recoil and
  * get-up. Only callers that request bit 2 use the mirrored pose. */
 const int boss_mirror=(r103_boss||r104_em03)&&p[0x17c3];
 const int r200_blowaway=p&&root->size>=0x17c4&&b->work&&b->work->room==0x200&&
    root->original_vtable214==0x4479c8&&half(p+0x2fe)==0x201&&rd(p+0x564)==0x21a&&
    !half(p+0x640)&&rd(p+0x17b4)==20&&p[0x17c3]&&
    ((half(p+0x2f4)==0x0801&&p[0x2f7]==2)||(half(p+0x2f4)==0x0d01&&!p[0x2f7])||
     ((half(p+0x2f4)==0x0800||half(p+0x2f4)==0x0600||!half(p+0x2f4))&&!p[0x2f7])||
     (half(p+0x2f4)==0x0900&&p[0x2f7]<=2)||
     ((half(p+0x2f4)==0x0500||half(p+0x2f4)==0x0700||half(p+0x2f4)==0x1500)&&!p[0x2f7]));
 const unsigned stamp=p&&root->size>0x1650?half(p+0x640):0;
 const int r101_grenade=p&&root->size>0x17c3&&b->work&&b->work->room==0x101&&
    root->original_vtable214==0x4479c8&&half(p+0x2fe)==0x202&&rd(p+0x564)==0x20f&&p[0x1650]==6&&
    gh_enemy202_is_r101_em0f_stamp(stamp)&&!half(p+0x54a)&&rd(p+0x17b4)==50&&
    ((half(p+0x2f4)==0x0801&&p[0x2f7]==2)||
     (half(p+0x2f4)==0x0102&&!p[0x2f6]&&!p[0x2f7]&&p[0x17c3]));
 /* 276468 carries the original 259B78 mirror choice into ordinary movement. */
 const int side_em27=p&&root->size>0x17c3&&b->work&&b->work->room==0x101&&
    root->original_vtable214==0x4479c8&&half(p+0x2fe)==0x202&&rd(p+0x564)==0x227&&
    p[0x1650]==6&&gh_enemy202_is_r101_wave4_stamp(stamp)&&p[0x17c3];
 const int r200_recoil=p&&root->size>=0x17c4&&b->work&&b->work->room==0x200&&
    root->original_vtable214==0x4479c8&&half(p+0x2fe)==0x201&&rd(p+0x564)==0x21a&&
    !half(p+0x640)&&rd(p+0x17b4)==80&&p[0x17c3]&&
    ((half(p+0x2f4)==0x0301&&!p[0x2f7])||
     (half(p+0x2f4)==0x0401&&p[0x2f7]<=1)||
     (half(p+0x2f4)==0x0102&&!p[0x2f7]&&!half(p+0x54a)));
 return (((gh_actor_motion_registered_em0a_recoil(b) || gh_actor_motion_registered_em0a_fall(b) ||
           gh_actor_motion_registered_em0a_recover(b) || gh_actor_motion_registered_arena_recoil(b)) &&
          p[0x17c3]) ||
         r101_grenade || side_em27 || blowaway || east_rear || boss_mirror || r200_blowaway ||
         r200_recoil ||
         (gh_r200_square_resource(b) && p[0x17c3] && rd(p + 0x17b4) == 20 &&
          ((half(p + 0x2f4) == 0x801 && p[0x2f7] == 2) || (half(p + 0x2f4) == 0x800 && p[0x2f7] <= 1) ||
           ((half(p + 0x2f4) == 0xd01 || half(p + 0x2f4) == 0x1300 || half(p + 0x2f4) == 0x300) &&
            !p[0x2f7]))) ||
         (gh_r804_lethal_recoil_binding(b) && p[0x17c3]) ||
         /* Short actors also enter here. Authenticate a full enemy before reading
       * its mirror byte, including during 284AF8 scenery setup. */
         (p && root->size > 0x17c3 && p[0x17c3] &&
          (gh_late19_death_binding(b) || gh_late19_wall_row(b, 0))) ||
         gh_actor_motion_mirror_supported(b->model))
            ? 0x42u
            : 0x40u;
}

/* 255EB0 passes276468's original mirror2 to its two clips;254E48/E50
 * and25F07C retain it for the HP0 landing/death. 1575FC stores it independently of a3.
 * Admit these actual rows on the same native EM02/MD owner only. */
static int md1_fall_mirror_start(const gh_actor_motion_bindings *b,size_t motion,
 size_t candidate,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(flags!=2||start||!b||!b->model||!b->resource||!b->work)return 0;
 const gh_actor_model *m=b->model;const gh_title_player_view *v=&m->root;const uint8_t *p=v->bytes;
 if(m->native_identity!=m||m->work!=b->work||!p||v->size<0x17c4||
    v->original_vtable214!=0x4479c8||rd(p+0x214)!=0x4479c8||half(p+0x2fe)!=0x202||
    rd(p+0x564)!=0x203||p[0x1650]||rd(p+0x16c4)||
    p[0x2f7]||!p[0x17c3])return 0;
 /* The registered actor owns the MD selection, even after moving
  * between rooms. A detached model has only its original local binding. */
 if (m->enemy_entry) {
   if (!gh_opening_unarmed_md1(b))
     return 0;
 } else if (b->work->room != 0x100 || half(p + 0x640) != 19)
   return 0;
 const unsigned state=half(p+0x2f4);
 size_t row=SIZE_MAX;
 if(state==0x0a01)row=p[0x2f6]==0&&blend==3?0x628:p[0x2f6]==2&&!blend?0x630:SIZE_MAX;
 else if(state==0x0801&&p[0x2f6]==2&&!half(p+0x54a)&&blend==3)row=0x5c0;
 else if(state==0x0102&&!p[0x2f6]&&!half(p+0x54a)&&rd(p+0x17b4)==10&&blend==5){
  /* 25ED00 defaultdependency203 selects these four authored pairs before
   * entering2A8578. This callee neither selects a row nor draws again. */
  for(size_t at=0x370;at<=0x388;at+=8)
   if(span(b->resource_bytes,at,8)&&motion==rd(b->resource+at)&&candidate==rd(b->resource+at+4)){row=at;break;}
 }
 if(row==SIZE_MAX||!span(b->resource_bytes,row,8)||motion!=rd(b->resource+row)||
    candidate!=rd(b->resource+row+4))return 0;
 if (m->enemy_entry) return 1;
 gh_bundle_entry md;
 /* 2DDEA0 selects MD occurrence1 for original kind202/dependency203.
  * Enemy bundles also permit their authored empty directory entries. */
 return !gh_enemy_bundle_find(b->resource,b->resource_bytes,"MD",1,&md)&&
    m->script.bytes==md.bytes&&m->script.size==md.size;
}

/* Original runtime227 callers carry276468's mirror bit into their authored rows. */
static int registered_em27_motion_parameters(const gh_actor_motion_bindings *b,size_t motion,
 size_t candidate,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(flags!=2||start||!b||!b->model||!b->work||!b->resource||
    !gh_enemy_entry_model_is_registered(b->model))return 0;
 const gh_enemy_entry *entry=b->model->enemy_entry;
 const uint8_t *p=b->model->root.bytes;
 if(!entry->resource.file_extent_known||entry->resource.file_extent>entry->resource.size||
    b->work!=entry->b.work||b->resource!=entry->resource.bytes||
    b->resource_bytes!=entry->resource.file_extent||rd(p+0x564)!=0x227||!p[0x17c3])return 0;
 if(half(p+0x2f4)==0x0800&&blend==5){
  for(size_t row=0xdc;row<=0xe4;row+=8)
   if(span(b->resource_bytes,row,8)&&motion==rd(b->resource+row)&&
      candidate==rd(b->resource+row+4))return 1;
 }
 if(blend==3&&wave4_blast_resource(b)&&!(p[0x2f6]&1)){
  const size_t row=p[0x2f6]==4?0x5c8:p[0x2f6]==2?0x5c0:0x5b8;
  return motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4);
 }
 /* 2740D8 can change the mirror before 259A88. All subsequent
  * MD0 rows still come from the same registered factory bundle. */
 const int md0=(entry->request.object_kind==0x202&&entry->resource.kind==0x202)||
    (p[0x17c3]==1&&gh_enemy_entry_model_is_r103_balcony(b->model));
 /* 253DE8 uses the mirrored fall. 25EDF4 then picks a landing
  * from SEQ200 and one draw, independently of that mirror. */
 if(md0&&p[0x17c3]==1&&blend==5&&!rd(p+0x6ec)&&gh_enemy_entry_model_is_r103_balcony(b->model)){
  if(rd(p+0x2f4)==0x701)
   return span(b->resource_bytes,0x5e8,8)&&motion==rd(b->resource+0x5e8)&&candidate==rd(b->resource+0x5ec);
  if(rd(p+0x2f4)==0x102&&!half(p+0x54a)){
   const size_t first=(half(p+0x3ac)&0x200u)?0x380:0x370;
   for(size_t at=first;at<=first+8;at+=8)
    if(span(b->resource_bytes,at,8)&&motion==rd(b->resource+at)&&candidate==rd(b->resource+at+4))return 1;
   return 0;
  }
 }
 /* 2581FC and 25886C retain 276468's side while entering and
  * leaving stun. Both rows use the deferred EM04's own MD0. */
 if(md0&&p[0x17c3]==1&&half(p+0x2f4)==0xf01&&!p[0x2f7]&&!rd(p+0x6ec)&&
    gh_enemy_entry_model_is_r103_balcony(b->model)&&!b->borrowed_resource_owner&&
    !b->borrowed_resource_entry&&!b->borrowed_resource_handle&&!b->borrowed_resource_pools&&
    !b->borrowed_resource_snapshot_known&&((!p[0x2f6]&&blend==3)||(p[0x2f6]==8&&blend==10))){
  const size_t row=p[0x2f6]?0x98:0x5f0;
  return span(b->resource_bytes,row,8)&&motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4);
 }
 if(md0&&p[0x17c3]==1&&half(p+0x2f4)==0x6900&&p[0x2f7]<=1&&!rd(p+0x6ec)&&
    ((!p[0x2f6]&&blend==3)||(p[0x2f6]==2&&blend==10))){
  const size_t row=p[0x2f6]?0x3a4u:0x39cu;
  return span(b->resource_bytes,row,8)&&motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4);
 }
 if(md0&&p[0x17c3]==1&&blend==2&&!rd(p+0x6ec)&&
    (rd(p+0x2f4)==1||rd(p+0x2f4)==0x101)){
  const size_t first=p[0x2f5]?0x2e0:0x2d0;
  for(size_t row=first;row<=first+8;row+=8)
   if(span(b->resource_bytes,row,8)&&motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4))return 1;
 }
 if(!half(p+0x2f4)&&!p[0x2f7]&&(p[0x2f6]==0||p[0x2f6]==2)&&blend==10&&
    md0&&!rd(p+0x6ec)){
  const size_t row=p[0x2f6]?0xb0u:0x98u;
  return span(b->resource_bytes,row,8)&&motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4);
 }
 if(!p[0x2f6]&&blend==10&&md0&&!rd(p+0x6ec)){
  const unsigned mode=half(p+0x2f4),variant=p[0x2f7];
  size_t row=SIZE_MAX;
  if(mode==0x0500&&!variant)row=0xb0;
  else if(mode==0x6c00&&!variant){
   /* Original23C620 default selects one of these six paired records.
    * Its caller preserves276468's mirror flag, start0 and blend10. */
   for(size_t at=0x3c4;at<=0x3ec;at+=8)
    if(span(b->resource_bytes,at,8)&&motion==rd(b->resource+at)&&candidate==rd(b->resource+at+4))return 1;
  }
  else if(mode==0x0600&&!variant)row=0xc0;
  /* 2311DC mirrors the partner's own 1C0/1C4 pair after the exchange. */
  else if(mode==0x6500&&!variant&&gh_enemy_entry_model_is_r103_balcony(b->model)&&
          !b->borrowed_resource_owner&&!b->borrowed_resource_entry&&!b->borrowed_resource_pools&&
          !b->borrowed_resource_handle&&!b->borrowed_resource_snapshot_known)row=0x1c0;
  else if(mode==0x0700&&variant<=1)row=0xb8;
  else if(mode==0x1300&&variant<=1&&rd(p+0x16c4)==7&&p[0x17c3]==1&&
          gh_enemy_entry_model_is_r101_wave4(b->model))row=0x114;
  else if(mode==0x4b00&&!variant&&p[0x17c3]==1&&gh_enemy_entry_model_is_r103_balcony(b->model)){
   /* 235670 retains the mirror for both 50C sequences. */
   return span(b->resource_bytes,0x50c,12)&&motion==rd(b->resource+0x50c)&&
       (candidate==rd(b->resource+0x510)||candidate==rd(b->resource+0x514));
  }
  else if(mode==0x1500&&!variant&&p[0x17c3]==1&&gh_enemy_entry_model_is_r103_balcony(b->model)){
   /* 21A538 mirrors the same ordinary attacks. 21ADA8 takes 6C0. */
   return gh_em27_short_pair(b->resource,b->resource_bytes,motion,candidate,NULL)||
       (span(b->resource_bytes,0x6b8,12)&&motion==rd(b->resource+0x6b8)&&candidate==rd(b->resource+0x6c0));
  }
  else if(mode==0x1600&&!variant){
   if(!span(b->resource_bytes,0x138,12)||motion!=rd(b->resource+0x138))return 0;
   return candidate==rd(b->resource+0x13c)||candidate==rd(b->resource+0x140);
  }
  else if(mode==0x0900&&variant<=2){
   /* Variant2's original caller already drew and retained its selected row. */
   if(variant==2){
    for(size_t at=0xcc;at<=0xd4;at+=8)
     if(span(b->resource_bytes,at,8)&&motion==rd(b->resource+at)&&candidate==rd(b->resource+at+4))return 1;
   }else row=(variant^(p[0x17c3]!=0))?0xd4:0xcc;
  }
  return row!=SIZE_MAX&&span(b->resource_bytes,row,8)&&motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4);
 }
 return 0;
}

/* Matched259A88 carries276468's mirror selector into the default618/620 pair. */
static int registered_default_flip_motion(const gh_actor_motion_bindings *b,
 size_t motion,size_t candidate,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(gh_r104_triangle_flip_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(flags!=2||start||blend!=3||!b||!b->model||!b->work||!b->resource||
    !gh_enemy_entry_model_is_registered(b->model))return 0;
 const gh_enemy_entry *entry=b->model->enemy_entry;
 const uint8_t *p=b->model->root.bytes;
 if (gh_r804_entry_binding(b) && rd(p + 0x2f4) == 0x1401u && p[0x17c3] == 1) {
   const size_t row = half(p + 0x3ac) & 0x200u ? 0xb2c : 0xb34;
   return motion == rd(b->resource + row) && candidate == rd(b->resource + row + 4);
 }
 /* A refunded MD2 counter can replace a grounded get-up in any room.
  * Keep the earlier standing-counter paths separate. */
 const int md2_refund = b->model->root.size >= 0x17c4 && rd(p + 0x564) == 0x20a &&
                        rd(p + 0x2f4) == 0x1401u && (half(p + 0x3ac) & 8u) && half(p + 0x54a) &&
                        rd(p + 0x17ac) == half(p + 0x54a) && rd(p + 0x17b4) &&
                        rd(p + 0x17b4) < rd(p + 0x17ac);
 if ((b->work->room == 0x103 ||
      ((b->work->room == 0x105 || md2_refund) && gh_actor_motion_registered_em0a_resource(b) &&
       gh_enemy_entry_model_has_registered_resource(b->model))) &&
     rd(p + 0x564) == 0x20a && rd(p + 0x2f4) == 0x1401u &&
     gh_effect_registered_em0a_charge_owner(b->model, &entry->object.view)) {
   const size_t row = half(p + 0x3ac) & 0x200u ? 0xb2c : 0xb34;
   return p[0x17c3] == 1 && b->work == entry->b.work && b->resource == entry->resource.bytes &&
          b->resource_bytes == entry->resource.file_extent && span(b->resource_bytes, row, 8) &&
          motion == rd(b->resource + row) && candidate == rd(b->resource + row + 4);
 }
 const size_t row=half(p+0x3ac)&0x200u?0x618u:0x620u;
 if(p[0x17c3]==1&&!p[0x2f6]&&(half(p+0x3ac)&8u)&&gh_actor_motion_arena_landing_flip(b))
  return motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4);
 /* 20B630 restored HP before 2740D8 selected the mirror. The prior
  * 368 row has SEQ208 and dispatches 618, never its opposite pair. */
 const int md1=rd(p+0x564)==0x203&&entry->request.dependency_kind==0x203&&
    !entry->request.dependency_flags&&entry->initialize.model.occurrence==1&&
    gh_enemy_entry_model_is_default_counter(b->model)&&gh_enemy_entry_model_has_registered_resource(b->model)&&
    half(p+0x3ac)==0x208&&p[0x17c3]==1&&half(p+0x54a)&&rd(p+0x17ac)==half(p+0x54a)&&
    rd(p+0x17b4)==12&&!rd(p+0x6ec)&&!rd(p+0x6f0)&&!rd(p+0x700)&&!rd(p+0x704);
 return (md1||rd(p+0x564)==0x227)&&rd(p+0x2f4)==0x00001401u&&p[0x17c3]&&
    ((entry->request.object_kind==0x202&&entry->resource.kind==0x202)||
     gh_enemy_entry_model_is_r103_balcony(b->model))&&
    b->work==entry->b.work&&b->resource==entry->resource.bytes&&
    entry->resource.file_extent_known&&entry->resource.file_extent<=entry->resource.size&&
    b->resource_bytes==entry->resource.file_extent&&span(b->resource_bytes,row,8)&&
    motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4);
}

/* 274238 reopens MD0/MD1 counters with variant 1. 23B298 adds the
 * impulse but retains the 39C/7C4 opening and common 3A4 exit. */
int gh_actor_motion_registered_arena_counter(const gh_actor_motion_bindings *b)
{
 if(!b||!b->work||b->work->room!=0x103||!b->model||b->model->work!=b->work||
    !b->model->root.bytes||b->model->root.size<0x17c4)return 0;
 const uint8_t *p=b->model->root.bytes;
 if(half(p+0x2f4)!=0x6900||p[0x2f6]>3||p[0x2f7]!=1||p[0x17c3]>1||
    p[0x1650]!=24||!half(p+0x54a)||half(p+0x54a)>=0x8000||
    !gh_enemy_entry_model_has_registered_resource(b->model))return 0;
 const gh_enemy_entry *e=b->model->enemy_entry;
 const unsigned dep=rd(p+0x564);
 return gh_enemy204_is_r103_entry(&e->request,b->work->room)&&
    (dep==0x200||dep==0x203)&&e->request.dependency_kind==dep&&
    e->initialize.model.occurrence==(dep==0x203?1u:0u)&&
    b->resource==e->resource.bytes&&b->resource_bytes==e->resource.file_extent&&
    b->resource_bytes>=(dep==0x203?0x7ccu:0x3acu);
}

static int registered_arena_md1_resource(const gh_actor_motion_bindings *b)
{
 if(!b||!b->model||!b->work||b->work->room!=0x103||b->work!=b->model->work||
    b->borrowed_resource_owner||b->borrowed_resource_entry||b->borrowed_resource_pools||
    b->borrowed_resource_handle||b->borrowed_resource_snapshot_known||
    !gh_enemy_entry_model_is_long_grab_lender(b->model))return 0;
 const gh_enemy_entry *e=b->model->enemy_entry;
 return e->request.object_kind==0x204&&e->request.dependency_kind==0x203&&
    b->resource==e->resource.bytes&&b->resource_bytes==e->resource.file_extent;
}

static unsigned md1_attack_intervals(const gh_actor_motion_bindings *b, size_t motion, size_t sequence)
{
  const gh_md1_attack_row *row=b?gh_md1_attack_pair(b->resource,b->resource_bytes,motion,sequence):NULL;
  return row?row->intervals:0;
}

unsigned gh_arena_md1_attack_intervals(const gh_actor_motion_bindings *b, size_t motion, size_t sequence)
{
  return registered_arena_md1_resource(b) ? md1_attack_intervals(b, motion, sequence) : 0;
}

/* Ordinary 257D34 get-up directory. Caller-specific identity and paid
 * admission stay at the existing gates below. The first call selects one
 * pair; phase one retains that exact issued C1 after 26F120 changes17CC.
 * Equipped, MD2, EM56 and other alternate directories do not enter here. */
static int ordinary_rise_parameters(const gh_actor_motion_bindings *b, size_t motion, size_t candidate,
                                    uint32_t start, uint32_t blend, uint16_t flags, int release_previous)
{
  if (!b || !b->model || !b->model->root.bytes || b->model->root.size < 0x17d0 || !b->model->enemy_entry ||
      !gh_enemy_entry_model_has_registered_resource(b->model))
    return 0;
  const gh_enemy_entry *entry = b->model->enemy_entry;
  const gh_object_view *r = &entry->resource;
  const uint8_t *p = b->model->root.bytes;
  if (half(p + 0x2f4) != 0xd01 || p[0x2f6] > 1 || p[0x2f7] || p[0x17c3] > 1 || start || blend != 10 ||
      flags != 2u * p[0x17c3] || !isfinite(scalar(p + 0x17cc)) || b->work != entry->b.work ||
      b->resource != r->bytes || !r->file_extent_known || r->file_extent > r->size ||
      b->resource_bytes != r->file_extent || b->borrowed_resource_owner || b->borrowed_resource_entry ||
      b->borrowed_resource_pools || b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  if (!p[0x2f6]) {
    const unsigned row = gh_enemy_ordinary_rise_row(half(p + 0x3ac), scalar(p + 0x17cc));
    return row && span(r->file_extent, row, 8) && motion == rd(r->bytes + row) &&
           candidate == rd(r->bytes + row + 4);
  }
  const gh_actor_motion *m = b->model->motion_owner;
  return gh_actor_motion_matches_enemy_call(entry, m, 2, release_previous, start) &&
         m->motion.offset == motion && m->sequence_offset == candidate && m->blend_frames == blend &&
         m->flags == flags && bound_resource_rows(m, 0x358, 0x368);
}

/* Shared original MD1 reaction C1 capability. Take/Move own the hit
 * ledger, row draw and phase transition;157568 consumes the registered
 * skeleton, issued pair and mirror. Do not require an obsolete attack
 * or reset17C3 simply because the actor entered a hurt state. */
static int registered_arena_md1_reaction_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                                    size_t candidate, uint32_t start, uint32_t blend,
                                                    uint16_t flags)
{
  if (!registered_arena_md1_resource(b) || !gh_enemy_entry_model_has_registered_resource(b->model) ||
      b->model->root.size <= 0x17c3)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (p[0x17c3] > 1 || rd(p + 0x564) != 0x203 || (int16_t)half(p + 0x54a) <= 0 || rd(p + 0x6ec) ||
      rd(p + 0x6f0) || rd(p + 0x700) || rd(p + 0x704) || rd(p + 0x708) || rd(p + 0x70c) || rd(p + 0x730) ||
      rd(p + 0x738))
    return 0;
  const unsigned action = half(p + 0x2f4), phase = p[0x2f6], variant = p[0x2f7], mirror = 2u * p[0x17c3];
  size_t row = 0, limit = 0;
  if ((action == 1 || action == 0x101) && !variant && phase <= 3 && blend == 2) {
    if (flags == (0x40u | mirror) && (start == 0 || start == 0x41200000u))
      row = limit = 0x540;
    else if (flags == mirror && !start) {
      row = action == 0x101 ? 0x784u : 0x774u;
      limit = row + 8;
    }
  } else {
    if (start || flags != mirror)
      return 0;
    if (action == 0x701 && variant <= 1 && phase <= 1 && blend == 5) {
      const gh_enemy_entry *e = b->model->enemy_entry;
      row = limit = gh_enemy_fall_row_00253de8(e->b.boot_elf, e->b.boot_elf_bytes, rd(p + 0x564), variant,
                                               p[0x17c3], NULL);
    } else if (action == 0x901 && !variant && ((!phase && blend == 3) || (phase == 2 && !blend)))
      row = limit = phase ? 0x5d8u : 0x5d0u;
    else if (action == 0xa01 && !variant && ((!phase && blend == 3) || (phase == 2 && !blend)))
      row = limit = phase ? 0x630u : 0x628u;
    else if (action == 0xd01 && !variant && phase <= 1 && blend == 10)
      return ordinary_rise_parameters(b, motion, candidate, start, blend, flags, 1);
    else if (action == 0x1401 && !variant && phase <= 1 && blend == 3)
      row = limit = (half(p + 0x3ac) & 0x200u) ? 0x618u : 0x620u;
    else if (action == 0x301 && variant <= 1 && ((!phase && blend == 2) || (phase == 2 && blend == 5))) {
      row = phase ? 0x560u : 0x548u;
      limit = phase ? 0x568u : 0x558u;
    } else if (action == 0x401 && variant <= 1 && (phase == 2 || phase == 4) && blend == 3)
      row = limit = (variant ? 0x59cu : 0x578u) + (phase == 4 ? 12u : 0u);
    else if (action == 0x801 && (variant == 1 || variant == 2) &&
             (phase == 0 || phase == 2 || phase == 4) && blend == 3)
      row = limit = phase == 0 ? 0x5b8u : phase == 2 ? 0x5c0u : 0x5c8u;
  }
  if (!row)
    return 0;
  for (size_t r = row; r <= limit; r += 8)
    if (span(b->resource_bytes, r, 8) && motion == rd(b->resource + r) &&
        candidate == rd(b->resource + r + 4))
      return 1;
  return 0;
}

/* EM04's original published MD1 keeps276468 across unarmed native
 * calls. Model/resource registration is the capability, not the old hit
 * ledger or the arena DAT holder's204 label. Callers still own row,
 * sequence, mirror, phase and RNG selection. */
static int registered_arena_md1_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                           size_t candidate, uint32_t start, uint32_t blend, uint16_t flags)
{
  /* 211C08 preserves 17C3 after get-up. The unarmed 202 and 204
   * owners issue the same mirrored locomotion and attack rows from EM02. */
  const int opening =
      b && b->work && b->work->room == 0x100 && flags == 2 && gh_opening_unarmed_md1(b) &&
      (half(b->model->root.bytes + 0x2f4) <= 0x900 || half(b->model->root.bytes + 0x2f4) == 0x1500 ||
       half(b->model->root.bytes+0x2f4)==0x4b00||
       half(b->model->root.bytes+0x2f4)==0x6b00||half(b->model->root.bytes+0x2f4)==0x6c00);
  if ((!opening && !registered_arena_md1_resource(b)) ||
      !gh_enemy_entry_model_has_registered_resource(b->model) || b->model->root.size <= 0x17c3 || start)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (p[0x17c3] > 1 || flags != 2u * p[0x17c3] || (int16_t)half(p + 0x54a) <= 0 || rd(p + 0x564) != 0x203 ||
      rd(p + 0x6ec) || rd(p + 0x6f0) || rd(p + 0x700) || rd(p + 0x704) || rd(p + 0x708) || rd(p + 0x70c) ||
      rd(p + 0x730) || rd(p + 0x738))
    return 0;
  const unsigned state = half(p + 0x2f4), phase = p[0x2f6], variant = p[0x2f7];
  size_t row = 0;
  /* 214298 picks a side from the facing delta before 2146C4 opens the
   * turn with a five-frame blend. The two rows have distinct SEQs. */
  if (state == 0x800 && variant <= 1 && phase <= 1 && blend == 5)
    return gh_enemy_bound_turn_row(b,motion,candidate) != 0;
  if (blend == 10) {
    if (!state && !variant && phase <= 3)
      row = phase < 2 ? 0x648u : 0x650u;
    else if (state == 0x500 && !variant && phase <= 1)
      row = 0x650;
    else if (state == 0x600 && !variant && phase <= 1)
      row = 0x660;
    else if (state == 0x700 && variant <= 1 && phase <= 1)
      row = 0x658;
    else if (state == 0x1300 && !variant && phase <= 1) {
      const unsigned mode = rd(p + 0x16c4);
      if (mode != 0 && mode != 1 && mode != 2 && mode != 6)
        return 0;
      row = mode == 1 ? 0x650u : 0x660u;
    } else if (state == 0x900 && variant <= 2 && phase <= 1) {
      /*2147D0 resolves variant2 once, then XORs17C3. Capability checks
    * reuse the original side-row trait without drawing another MT. */
      if (variant < 2)
        row = gh_enemy_sidestep_row(0x203, (int)(variant ^ (p[0x17c3] != 0)), 0);
      else {
        for (unsigned side = 0; side < 2; ++side) {
          const unsigned r = gh_enemy_sidestep_row(0x203, (int)side, 0);
          if (span(b->resource_bytes, r, 8) && motion == rd(b->resource + r) &&
              candidate == rd(b->resource + r + 4))
            return 1;
        }
        return 0;
      }
    } else if (opening&&state==0x4b00&&!variant&&phase<=1) {
      /* 23566C opens the approach with the current facing. */
      row=0x7cc;
    } else if (state == 0x1500 && !variant && phase <= 1) {
      /*21A538's unarmed MD1 close/far set; rank5 uses the alternate
    * SEQ only on6A4/6DC/6F4. Selection stays with21A538. */
      return md1_attack_intervals(b,motion,candidate)!=0;
    } else if (state == 0x1600 && !variant && phase <= 1) {
      /*437988/8C ->220408: both issued6C4 continuations. */
      return span(b->resource_bytes, 0x6c4, 12) && motion == rd(b->resource + 0x6c4) &&
             (candidate == rd(b->resource + 0x6c8) || candidate == rd(b->resource + 0x6cc));
    } else if ((state == 0x6b00 || state == 0x6c00) && !variant && phase <= 1) {
      return gh_default_wait_row(b->resource, b->resource_bytes, motion, candidate, state == 0x6c00) != 0;
    }
  } else if (blend == 3 && state == 0x6f00 && !phase && variant <= 1)
    row = 0x3bc;
  return row && span(b->resource_bytes, row, 8) && motion == rd(b->resource + row) &&
         candidate == rd(b->resource + row + 4);
}

/* 236680 binds 7F0 when a lethal hold advances to phase 5.
 * The same registered invocation supplies both local sound requests. */
int gh_actor_motion_bound_arena_throw(const gh_actor_motion *m)
{
 return bound_zero_start_call(m,3)&&!m->flags&&registered_arena_md1_resource(&m->b)&&
    bound_resource_rows(m,0x7f0,0x7f0);
}

/* 23D860 uses the default row in the EM04 owner's own MD1 package.
 * The 6F selector can change before the enclosing Move returns. */
int gh_actor_motion_registered_arena_deflect(const gh_actor_motion_bindings *b)
{
 return registered_arena_md1_resource(b);
}

static int registered_balcony_resource(const gh_actor_motion_bindings *b,size_t end)
{
 if(!b||!gh_enemy_entry_model_is_r103_balcony(b->model)||b->work!=b->model->work||
    b->borrowed_resource_owner||b->borrowed_resource_entry||b->borrowed_resource_pools||
    b->borrowed_resource_handle||b->borrowed_resource_snapshot_known)return 0;
 const gh_enemy_entry *e=b->model->enemy_entry;
 return b->resource==e->resource.bytes&&b->resource_bytes==e->resource.file_extent&&
    b->resource_bytes>=end&&b->model->root.size>0x17c3&&rd(b->model->root.bytes+0x564)==0x227;
}

/* 43B140[227-205] also selects 23D860. The exchanged MD0 and the
 * original MD1 share 3BC, but only MD1 can lend the long grab. */
int gh_actor_motion_arena_default_deflect(const gh_actor_motion_bindings *b)
{
 return registered_arena_md1_resource(b)||registered_balcony_resource(b,0x3c4)||
    gh_actor_motion_registered_arena_md0_counter(b);
}

int gh_actor_motion_arena_md2_deflect(const gh_actor_motion_bindings *b)
{
 return registered_arena_md2_resource(b,0xb6c)&&b->model->root.size>0x17c3&&
    b->model->root.bytes[0x17c3]<=1;
}

/* A new strike on a depleted body saves zero. Authenticate the Give
 * at entry to 259548, then require its own issued landing call. */
int gh_actor_motion_md2_landed_hit(const gh_actor_motion_bindings *b)
{
  if (!gh_actor_motion_registered_em0a_resource(b) ||
      !gh_enemy_entry_model_has_registered_resource(b->model))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return !half(p + 0x54a) && !rd(p + 0x17ac) && gh_enemy_unarmed_ground_power(rd(p + 0x17b4));
}

int gh_actor_motion_bound_landed_wave(const gh_actor_motion *m)
{
 if(gh_r702_corpse19_bound(m))return 1;
 if(!m)return 0;
 const int side=gh_actor_motion_registered_md0_wave_counter(&m->b)&&
    m->b.work->room==0x101&&m->b.model->root.bytes[0x1650]==6;
 const size_t row=side?0x608:0xb1c;
 const int spent = !side && gh_actor_motion_md2_landed_hit(&m->b);
 if((!side&&!spent&&!registered_arena_md2_resource(&m->b,0xb24))||!bound_resource_rows(m,row,row)||
    m->b.model->root.size<=0x17c3)return 0;
 const uint8_t *p=m->b.model->root.bytes;
 const gh_actor_motion_invocation *c=&m->original_call;
 return (rd(p+0x2f4)==0x11301u||rd(p+0x2f4)==0x202u||rd(p+0x2f4)==0x302u)&&!half(p+0x54a)&&!rd(p+0x17ac)&&(spent||rd(p+0x17b4)==5)&&
    p[0x17c3]<=1&&m->flags==2u*p[0x17c3]&&c->flags==m->flags&&
    c->complete&&c->release_previous&&c->model==m->b.model&&c->work==m->b.work&&
    c->resource==m->b.resource&&c->resource_bytes==m->b.resource_bytes&&
    c->motion_offset==m->motion.offset&&c->candidate_offset==m->sequence_offset&&
    !c->start_frame_bits&&!m->start_frame_bits&&c->blend_frames==3&&m->blend_frames==3;
}

#include "game_actor_motion_r806_counter70.h"
int gh_actor_motion_bound_deflect(const gh_actor_motion *m,size_t row)
{
 if(row==0x2bb0)return gh_em56_deflect_clip(m);
 if((row!=0x3bc&&row!=0xb64&&row!=0x1d60)||!bound_resource_rows(m,row,row))return 0;
 if((row==0x3bc||(row==0xb64&&m->b.work&&m->b.work->room==0x103))&&(!m->b.model->root.bytes||m->b.model->root.size<=0x17c3||
    m->b.model->root.bytes[0x17c3]>1||m->flags!=2u*m->b.model->root.bytes[0x17c3]))return 0;
 const gh_actor_motion_invocation *c=&m->original_call;
 return c->complete&&c->release_previous&&c->model==m->b.model&&c->work==m->b.work&&
    c->resource==m->b.resource&&c->resource_bytes==m->b.resource_bytes&&
    c->motion_offset==m->motion.offset&&c->candidate_offset==m->sequence_offset&&
    !c->start_frame_bits&&!m->start_frame_bits&&c->blend_frames==1&&m->blend_frames==1&&
    c->flags==m->flags&&!(c->flags&~2u);
}

/* 43B530[0..1] -> 23E7F0: own MD4/MD1 3AC/3B0 with frame 2 and blend 2.
 * Validate the same call both at admission and when seeding the root. */
static int registered_em02_counter_seek(const gh_actor_motion_bindings *b,
 size_t motion,size_t candidate,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(start!=0x40000000u||blend!=2||!b||!b->model||!b->resource||!b->work||
    !b->model->root.bytes||b->model->root.size<=0x17c3||
    (!gh_enemy_entry_model_is_default_counter(b->model)&&!registered_arena_md1_resource(b))||
    !gh_enemy_entry_model_has_registered_resource(b->model))return 0;
 const gh_enemy_entry *entry=b->model->enemy_entry;
 const uint8_t *p=b->model->root.bytes;
 const uint32_t dep=entry->request.dependency_kind;
 return ((dep==0x202&&entry->initialize.model.occurrence==4)||
         (dep==0x203&&entry->initialize.model.occurrence==1))&&
    !entry->request.dependency_flags&&b->work==entry->b.work&&
    b->resource==entry->resource.bytes&&b->resource_bytes==entry->resource.file_extent&&
    !b->borrowed_resource_owner&&!b->borrowed_resource_entry&&!b->borrowed_resource_pools&&
    !b->borrowed_resource_handle&&!b->borrowed_resource_snapshot_known&&
    rd(p+0x564)==dep&&rd(p+0x2f4)==0x7000&&!rd(p+0x6ec)&&flags==(p[0x17c3]?2:0)&&
    span(b->resource_bytes,0x3ac,8)&&motion==rd(b->resource+0x3ac)&&candidate==rd(b->resource+0x3b0);
}

/* 2311DC calls 276468. Both registered MD1 and MD4 use the default
 * pair at 231214 with mirror 2 when the actor's own 17C3 is nonzero. */
/* Original241F58/2420F0 preserve276468 into this own20F scripted entrance. */
static int registered_r303_partner_motion(const gh_actor_motion_bindings *b,
 size_t motion,size_t candidate,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(!b||!b->model||!b->work||!b->resource||start||flags!=2||
    !gh_enemy_entry_model_is_registered(b->model)||!gh_enemy_entry_model_has_registered_resource(b->model))return 0;
 const gh_enemy_entry *e=b->model->enemy_entry;const uint8_t *p=b->model->root.bytes;
 if(!gh_enemy278_is_r303_partner(&e->request,b->work->room)||e->b.work!=b->work||
    b->model!=&e->initialize.model.model||e->initialize.model.occurrence!=1||p[0x17c3]!=1||
    rd(p+0x564)!=0x20f||rd(p+0x1644)!=e->request.flags||rd(p+0x1648)!=0x20f||p[0x1650]!=13||p[0x1651]!=1||
    b->resource!=e->resource.bytes||b->resource_bytes!=e->resource.file_extent||
    b->borrowed_resource_owner||b->borrowed_resource_entry||b->borrowed_resource_pools||
    b->borrowed_resource_handle||b->borrowed_resource_snapshot_known)return 0;
 const size_t row=rd(p+0x2f4)==0x7b00&&!blend?0xd60:rd(p+0x2f4)==0x27b00&&blend==3?0xd68:0;
 return row&&span(b->resource_bytes,row,8)&&motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4);
}

static int registered_default_partner_motion(const gh_actor_motion_bindings *b,
 size_t motion,size_t candidate,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(flags!=2||start||blend!=10||!b||!b->model||!b->resource||!b->work||
    !b->model->root.bytes||b->model->root.size<=0x17c3)return 0;
 const uint8_t *p=b->model->root.bytes;
 if(rd(p+0x2f4)!=0x6500||!p[0x17c3]||rd(p+0x6ec)||
    !gh_enemy_entry_model_is_default_counter(b->model)||
    !gh_enemy_entry_model_has_registered_resource(b->model))return 0;
 const gh_enemy_entry *entry=b->model->enemy_entry;
 const unsigned dep=rd(p+0x564),md=entry->initialize.model.occurrence;
 return ((dep==0x202&&md==4)||(dep==0x203&&md==1))&&
    entry->request.dependency_kind==dep&&!entry->request.dependency_flags&&
    b->work==entry->b.work&&b->resource==entry->resource.bytes&&b->resource_bytes==entry->resource.file_extent&&
    !b->borrowed_resource_owner&&!b->borrowed_resource_entry&&!b->borrowed_resource_pools&&
    !b->borrowed_resource_handle&&!b->borrowed_resource_snapshot_known&&
    span(b->resource_bytes,0x1c0,8)&&motion==rd(b->resource+0x1c0)&&candidate==rd(b->resource+0x1c4);
}

/* 23AFD8 uses raw mirror2 and raw-t1-zero for both default counter clips. */
static int registered_default_counter_motion(const gh_actor_motion_bindings *b,
 size_t motion,size_t candidate,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(flags!=2||start||!b||!b->model||!b->work||!b->resource||
    (!gh_enemy_entry_model_is_default_counter(b->model)&&!gh_actor_motion_registered_arena_counter(b)))return 0;
 const gh_enemy_entry *entry=b->model->enemy_entry;
 const uint8_t *p=b->model->root.bytes;
 if(b->work!=entry->b.work||b->resource!=entry->resource.bytes||
    b->resource_bytes!=entry->resource.file_extent||half(p+0x2f4)!=0x6900||
    p[0x2f7]>1||!p[0x17c3])return 0;
 const unsigned phase=p[0x2f6],dependency=rd(p+0x564);
 if((phase!=0&&phase!=2)||blend!=(phase?10u:3u))return 0;
 const size_t row=phase?0x3a4:(dependency<=0x201?0x39c:0x7c4);
 return span(b->resource_bytes,row,8)&&motion==rd(b->resource+row)&&
    candidate==rd(b->resource+row+4);
}

/* Existing218C48 mode6 passes276468's retained mirror selector to the
 * registered EM0A walk pair840/844. Authenticate this call, not every clip
 * on an actor which happened to finish a mirrored recovery. The existing
 * matched214298 turn uses the same original parameter with85C/864. */
static int registered_em0a_movement_motion(const gh_actor_motion_bindings *b,size_t motion,
 size_t candidate,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(flags!=2||start)return 0;
 const int arena=registered_arena_md2_resource(b,0x86c);
 if(!arena&&!gh_actor_motion_registered_em0a_resource(b))return 0;
 const uint8_t *p=b->model->root.bytes;
 const unsigned hp=half(p+0x54a);
 if(!hp||hp>=0x8000u||p[0x17c3]!=1)return 0;
 if(arena){
  if(rd(p+0x6e4)||rd(p+0x6e8)||rd(p+0x6ec)||rd(p+0x70c)||rd(p+0x730)||rd(p+0x738))return 0;
  /* 211F1C/212550 retain 276468's mirror after the 259A88 recovery. */
  if((rd(p+0x2f4)==0||rd(p+0x2f4)==0x00020000u)&&blend==10){
   const size_t row=p[0x2f6]?0x830:0x828;
   return motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4);
  }
 }
 /* 23C344 / 23D134 use the same 276468 mirror bit on the MD2
  * recovery tables. Only 6B has the last three pairs. */
 if(!arena&&blend==10&&(rd(p+0x2f4)==0x6b00||rd(p+0x2f4)==0x6c00)&&!rd(p+0x6ec)){
  return gh_md2_wait_pair(b->resource, b->resource_bytes, motion, candidate, p[0x2f5] == 0x6c) != 0;
 }
 /* 21375C reads mirror through 276468. 213814 and 213AD0 use the
  * same 840/844 pair as 218C48 with blend 10 and raw t1 zero. */
 const int approach=arena&&rd(p+0x2f4)==0x0600;
 const int walk=rd(p+0x2f4)==0x1300&&rd(p+0x16c4)==6;
 if((approach||walk)&&blend==10)
  return motion==rd(b->resource+0x840)&&candidate==rd(b->resource+0x844);
 /* Matched2112F0's complete idle/retarget call uses828 or830 respectively. */
 if(half(p+0x2f4)==0x0300&&!p[0x2f7]&&rd(p+0x16c4)==6&&blend==10&&
    (p[0x2f6]==0||p[0x2f6]==2)){
  const size_t row=p[0x2f6]?0x830:0x828;
  return motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4);
 }
 return 0;
}

/* 23E764 sends MD0 below the 43B530 table to 23E784. Check the same unarmed MD0 resource
 * before the selection draw and when opening the 3AC/3B4 seek. */
int gh_actor_motion_registered_md0_wave_counter(const gh_actor_motion_bindings *b)
{
 if(!registered_unarmed_resource(b,0x200,0,0x3bc)||!b->work||
    !gh_enemy_entry_model_is_default_counter(b->model)||
    !gh_enemy_entry_model_has_registered_resource(b->model))return 0;
 const gh_enemy_entry *e=b->model->enemy_entry;
 const uint8_t *p=b->model->root.bytes;
 return half(p+0x2fe)==0x202&&e->request.entry_number==half(p+0x640)&&
    (b->work->room==0x101||(b->work->room==0x100&&e->request.entry_number==20&&!p[0x1650])||
     /* 2736F8 clears the trigger on the active actor and its EMS
      * record. The creation request still identifies the delayed entry. */
     (b->work->room==0x102&&e->request.entry_number&&!rd(p+0x1644)&&
      p[0x1650]==e->request.appearance&&(e->request.entry_number==16?
        !e->request.appearance&&e->request.flags==0x10000000u:!e->request.flags))||
     (b->work->room==0x105&&p[0x1650]==e->request.appearance&&
      ((!e->request.entry_number&&!e->request.appearance)||
       /* 2736F8 consumes the Set bit on the actor and EMS record.
        * The request still carries the original delayed spawn flags. */
       (e->request.flags==0x50100000u&&rd(p+0x1644)==gh_enemy_cleared_placement_flags(e->request.flags)))));
}

/* The 204 factory binds EM04.DAT's MD0 for both ordinary arena
 * EM00 actors. Their 23E784 choice remains distinct from boss rows. */
int gh_actor_motion_registered_arena_md0_counter(const gh_actor_motion_bindings *b)
{
 if(!b||!b->model||!b->work||b->work->room!=0x103||!b->model->root.bytes||
    b->borrowed_resource_owner||b->borrowed_resource_entry||b->borrowed_resource_pools||
    b->borrowed_resource_handle||b->borrowed_resource_snapshot_known||
    b->model->root.size<0x17c4||!gh_enemy_entry_model_is_registered(b->model)||
    !gh_enemy_entry_model_has_registered_resource(b->model))return 0;
 const gh_enemy_entry *e=b->model->enemy_entry;
 const uint8_t *p=b->model->root.bytes;
 const gh_object_view *r=&e->resource;
 gh_bundle_entry md;
 return gh_enemy204_is_r103_entry(&e->request,b->work->room)&&e->request.dependency_kind==0x200&&
    e->request.entry_number==half(p+0x640)&&p[0x1650]==e->request.appearance&&
    half(p+0x2fe)==0x204&&rd(p+0x564)==0x200&&!e->initialize.model.occurrence&&p[0x17c3]<=1&&
    !rd(p+0x6e4)&&!rd(p+0x6e8)&&!rd(p+0x6ec)&&b->work==e->b.work&&
    r->kind==0x204&&r->bytes&&r->file_extent_known&&r->file_extent>=0x3bc&&r->file_extent<=r->size&&
    r->bytes==b->resource&&r->file_extent==b->resource_bytes&&
    !gh_enemy_bundle_find(r->bytes,r->file_extent,"MD",0,&md)&&
    b->model->script.bytes==md.bytes&&b->model->script.size==md.size;
}

/* EM00 takes 23E784 directly. 43B578/57C select the same branch.
 * The draw selecting 3B4 also set cooldown ten before the seek. */
static int registered_wave_counter_seek(const gh_actor_motion_bindings *b,size_t motion,
 size_t candidate,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(!b||!b->model||!b->model->root.bytes||b->model->root.size<=0x17c3||
    !b->work||start!=0x40000000u||blend!=2)return 0;
 const uint8_t *p=b->model->root.bytes;
 if(rd(p+0x2f4)!=0x7000||flags!=(p[0x17c3]?2u:0u)||
    !half(p+0x54a)||half(p+0x54a)>=0x8000||rd(p+0x6ec)||
    b->borrowed_resource_owner||b->borrowed_resource_entry||b->borrowed_resource_pools||
    b->borrowed_resource_handle||b->borrowed_resource_snapshot_known||
    !gh_enemy_entry_model_has_registered_resource(b->model))return 0;
 const gh_enemy_entry *e=b->model->enemy_entry;
 const uint32_t cooldown=rd(p+0x54c);
 const size_t row=cooldown==0x41200000u?0x3b4:0x3ac;
 const int attached=cooldown==0x40a00000u&&rd(p+0x17ac)==half(p+0x54a)&&rd(p+0x17b4)==12&&
    gh_registered_em27_room363(b->model,NULL);
 const int card=attached||gh_enemy_em27_wave_counter_owner(b->model);
 const int owner=card||gh_actor_motion_registered_md0_wave_counter(b)||gh_actor_motion_registered_arena_md0_counter(b)||
    (b->work->room==0x103&&p[0x1650]==15&&gh_enemy204_is_r103_entry(&e->request,b->work->room)&&
     e->request.entry_number<2);
 return owner&&(cooldown==0x40a00000u||cooldown==0x41200000u)&&
    b->work==e->b.work&&b->resource==e->resource.bytes&&b->resource_bytes==e->resource.file_extent&&
    span(b->resource_bytes,row,8)&&motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4);
}

/* 214DE0's shared EC/F0 call starts at zero or five by original variant. */
static int registered_default_evade_motion(const gh_actor_motion_bindings *b,size_t motion,
 size_t candidate,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(!b||!b->model||!b->work||!b->resource||!b->model->root.bytes||
    b->model->root.size<=0x17c3||blend!=3||(start&&start!=0x40a00000u)||
    !gh_enemy_entry_model_is_registered(b->model))return 0;
 const gh_enemy_entry *entry=b->model->enemy_entry;
 const uint8_t *p=b->model->root.bytes;
 const unsigned dependency=rd(p+0x564);
 /* 214E68 reads the mirror through 276468 before the variant
  * branch. 215238 combines it with 40 even on the frame-five seek.
  * registered_unarmed_resource validates the selector below. */
 const int em00=dependency==0x200&&start&&!p[0x2f6]&&
    registered_unarmed_resource(b,0x200,0,0xf4)&&
    gh_enemy_entry_model_is_default_counter(b->model)&&gh_enemy_entry_model_has_registered_resource(b->model)&&
    p[0x17b9]==1&&!b->borrowed_resource_owner&&!b->borrowed_resource_entry&&
    !b->borrowed_resource_pools&&!b->borrowed_resource_handle&&!b->borrowed_resource_snapshot_known;
 /* 214DE0 follows the exchanged dependency, while 157568 reads the
  * skeleton retained by the factory. R103's TXE0 actors keep EM04 MD0. */
 const int balcony=dependency==0x227&&gh_enemy_entry_model_is_r103_balcony(b->model);
 const unsigned kind=(dependency==0x227&&!balcony)||em00?0x202u:0x204u;
 return (em00||dependency==0x227||dependency==0x214||dependency==0x215)&&
    entry->request.object_kind==kind&&entry->resource.kind==kind&&
    b->work==entry->b.work&&half(p+0x2f4)==0x0a00&&
    p[0x2f7]<=1&&start==(p[0x2f7]?0u:0x40a00000u)&&flags==(p[0x17c3]?0x42u:0x40u)&&
    entry->resource.bytes==b->resource&&entry->resource.file_extent_known&&
    entry->resource.file_extent==b->resource_bytes&&b->resource_bytes<=entry->resource.size&&
    span(b->resource_bytes,0xec,8)&&motion==rd(b->resource+0xec)&&candidate==rd(b->resource+0xf0);
}

/* 24D12C/24D14C select the receiver's 540/544 pair; 24D3B8 chooses zero or ten. */
static int registered_square_rear_motion(const gh_actor_motion_bindings *b,size_t motion,
 size_t candidate,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(!b||!b->work||!b->model||!b->resource||
    !b->model->root.bytes||b->model->root.size<=0x17c3||blend!=2||
    (start&&start!=0x41200000u))return 0;
 const uint8_t *p=b->model->root.bytes;
 if(rd(p+0x2f4)!=0x00020001u||flags!=(p[0x17c3]?0x42u:0x40u)||
    !gh_enemy_entry_model_is_registered(b->model))return 0;
 const gh_enemy_entry *entry=b->model->enemy_entry;
 /* 43DDD0/4 -> 24D394. A rear hit on an arena twin seeks 1268,
  * never the 540 pair used by the ordinary MD0/MD2 handlers. */
 if(b->work->room==0x103&&entry->request.object_kind==0x204&&entry->request.entry_number<2){
    const unsigned stamp=half(p+0x640);
    return entry->request.entry_number==stamp&&entry->b.work==b->work&&
       rd(p+0x564)==0x214u+stamp&&entry->initialize.model.occurrence==3u+stamp&&
       gh_enemy204_is_r103_entry(&entry->request,b->work->room)&&
       gh_enemy_entry_model_has_registered_resource(b->model)&&
       b->resource==entry->resource.bytes&&b->resource_bytes==entry->resource.file_extent&&
       p[0x17c3]<=1&&!rd(p+0x6ec)&&
       half(p+0x54a)&&half(p+0x54a)<0x8000&&rd(p+0x17b4)==6&&
       rd(p+0x17ac)==half(p+0x54a)+6u&&rd(p+0x17ac)<=half(p+0x548)&&
       start==rd(p+0x608)&&span(b->resource_bytes,0x1268,8)&&
       motion==rd(b->resource+0x1268)&&candidate==rd(b->resource+0x126c);
 }
 const int em00=half(p+0x640)==11&&rd(p+0x564)==0x200&&p[0x1650]==5;
 const int reinforcement=half(p+0x640)==0x17&&rd(p+0x564)==0x202&&!p[0x1650]&&
    rd(p+0x16c4)==2&&entry->request.object_kind==0x202&&entry->request.dependency_kind==0x202&&
    entry->request.entry_number==0x17&&!entry->request.appearance&&entry->resource.kind==0x202;
 const int r101_card=b->work->room==0x101&&rd(p+0x17b4)==3&&
    gh_effect_registered_r101_em27_short_owner(b->model,&entry->object.view);
 const uint32_t power=rd(p+0x17b4);
 const int em03=gh_enemy_entry_model_is_default_counter(b->model)&&
    entry->request.dependency_kind==0x203&&!entry->request.dependency_flags&&
    !rd(p+0x6ec)&&!p[0x17b9]&&p[0x17ba]==1&&p[0x17bb]==1&&
    p[0x17bc]==1&&p[0x17bd]==1&&half(p+0x54a)&&half(p+0x54a)<0x8000&&
    (power==3||power==4||power==6);
 const int exchanged=gh_enemy_entry_model_is_r105_em27(b->model)&&
    rd(p+0x564)==0x227&&gh_enemy_entry_has_exchange_item(entry)&&!rd(p+0x6ec)&&
    (power==3||power==4||power==6)&&half(p+0x54a)&&half(p+0x54a)<0x8000&&
    rd(p+0x17ac)==half(p+0x54a)+power;
 if(!em03&&!r101_card&&!exchanged&&!(b->work->room==0x102&&(em00||reinforcement)))return 0;
 return entry->b.work==b->work&&entry->resource.bytes==b->resource&&
    entry->resource.file_extent_known&&entry->resource.file_extent==b->resource_bytes&&
    entry->resource.file_extent<=entry->resource.size&&span(b->resource_bytes,0x540,8)&&
    rd(b->resource+0x540)==motion&&rd(b->resource+0x544)==candidate;
}

/* 437170 dispatches dependency 20A to 21CD78. The selector has already
 * drawn the row, including the angle and timed overrides. Validate the
 * matching pair without consuming another draw or mixing rank-five SEQs. */
static int arena_md2_attack_pair(const uint8_t *p,const uint8_t *resource,size_t size,
 size_t motion,size_t candidate,unsigned rank)
{
 const float distance=scalar(p+0x618),face=scalar(p+0x760);
 const uint32_t timed=rd(p+0x5f4);
 if(!isfinite(distance)||!isfinite(face)||timed>1||(timed&&rank<2))return 0;
 const gh_md2_attack_track *track = gh_md2_attack_pair(resource, size, motion, candidate);
 if (!track || candidate != rd(resource + track->row + (rank == 5 ? 8 : 4)))
   return 0;
 if (timed)
   return track == &gh_md2_attacks[GH_MD2_TIMED];
 if (track == &gh_md2_attacks[GH_MD2_ANGLE])
   return face > 0.52359879f;
 for (unsigned i = 0; i < 4; ++i)
   if (track == gh_md2_distance_choice(distance, i))
     return 1;
 return 0;
}

/* EM04's own MD2 shares EM02's skeleton checks below. Keep 2557F8's
 * separate air/landing blends and the movement callers' rank-five SEQ switch. */
static int arena_md2_mirror_pair(const gh_actor_motion_bindings *b,size_t motion,
 size_t candidate,uint32_t start,uint32_t blend,uint16_t flags)
{
 const gh_actor_model *model=b->model;
 const uint8_t *p=model->root.bytes;
 if(!p||model->root.size<=0x17c3||flags!=2||start||p[0x17c3]!=1)return 0;
 if(rd(p+0x2f4)==2&&blend==5&&gh_actor_motion_arena_md2_standing_death(b)){
  const gh_actor_motion *owner=model->motion_owner;
  return owner&&owner->b.model==model&&owner->b.resource==b->resource&&owner->b.work==b->work&&
     owner->b.resource_bytes==b->resource_bytes&&model->part_count&&model->part_count==model->parts_allocated&&
     ((motion==rd(b->resource+0xacc)&&candidate==rd(b->resource+0xad0))||
      (motion==rd(b->resource+0xad4)&&candidate==rd(b->resource+0xad8)));
 }
 /* 253EC0 reads the retained side even after 28FB88 clamped HP.
  * 4404F4 selects254090: own AC4/AC8, start0, blend5, flags2. */
 if(!p[0x2f6]&&blend==5&&gh_actor_motion_registered_arena_md2_lethal_fall(b))
  return motion==rd(b->resource+0xac4)&&candidate==rd(b->resource+0xac8);
 if(!half(p+0x54a)||half(p+0x54a)>=0x8000u||rd(p+0x6e4)||rd(p+0x6e8)||
    rd(p+0x6ec)||rd(p+0x70c)||rd(p+0x730)||rd(p+0x738))return 0;
 const unsigned state=half(p+0x2f4),variant=p[0x2f7];
 /*223AC0 calls276468;223B38 passes that side for the original
  * phase2 jump takeoff998/99C, start0/blend2/release1. */
 if (state == 0x1900 && !variant && p[0x2f6] == 2 && blend == 2 &&
     registered_arena_md2_resource(b, 0x9a0)) {
   const gh_actor_motion *owner = model->motion_owner;
   return owner && owner->b.model == model && owner->b.work == b->work &&
          owner->b.resource == b->resource && owner->b.resource_bytes == b->resource_bytes &&
          model->part_count && model->part_count == model->parts_allocated &&
          motion == rd(b->resource + 0x998) && candidate == rd(b->resource + 0x99c);
 }
 if(state!=0x0901&&state!=0x0101&&(blend!=10||p[0x2f6]))return 0;
 size_t row;
 switch(state){
 case 0x0101:
  /* 24DC00 takes the side from 276468. 24DD3C selects 9D0 or
   * 9D8 and 24E028 passes the same mirror, start zero and blend two. */
  if(variant||p[0x2f6]||blend!=2||b->resource_bytes<0x9e0||
     rd(p+0x16d0)!=0x04200002u||rd(p+0x16d4)!=0x08000000u||
     rd(p+0x17b4)!=12||rd(p+0x17ac)!=half(p+0x54a)+12u||rd(p+0x17ac)>half(p+0x548))return 0;
  row=motion==rd(b->resource+0x9d0)?0x9d0:0x9d8;
  break;
 case 0x0901:
  if(variant||rd(p+0x6f0)||rd(p+0x700)||rd(p+0x704))return 0;
  if(!p[0x2f6]&&blend==3)row=0xa84;
  else if(p[0x2f6]==2&&!blend)row=0xa8c;
  else return 0;
  break;
 case 0x0500: if(variant)return 0;row=0x830;break; /* 2133D0 */
 case 0x0700: if(variant>1)return 0;row=0x838;break; /* 214138 */
 case 0x0900: /* 21481C resolves variant2 once before 214BD8. */
  if(variant>2)return 0;
  row=variant==1?0x84c:0x854;
  break;
 case 0x1500: if(variant)return 0;row=0;break; /* 21F658 */
 case 0x4500: if(variant)return 0;row=0x8f0;break; /* 232FA0 */
 case 0x4b00: if(variant)return 0;row=0xc5c;break; /* 23566C */
 default:return 0;
 }
 const gh_actor_motion *owner=model->motion_owner;
 if(!registered_arena_md2_resource(b,0xc68)||!model->part_count||
    model->part_count!=model->parts_allocated||!owner||owner->b.model!=model||
    owner->b.work!=b->work||owner->b.resource!=b->resource||owner->b.resource_bytes!=b->resource_bytes)return 0;
 if(state==0x0900&&variant==2&&motion==rd(b->resource+0x84c)&&candidate==rd(b->resource+0x850))return 1;
 unsigned rank=1;
 if(state==0x1500||state==0x4500||state==0x4b00){
  const gh_enemy_entry_bindings *entry=&model->enemy_entry->b;
  if(gh_core_save_game_level_001fa010(entry->save,entry->boot_elf,entry->boot_elf_bytes,&rank)||!rank)return 0;
 }
 if(state==0x1500)return arena_md2_attack_pair(p,b->resource,b->resource_bytes,motion,candidate,rank);
 return motion==rd(b->resource+row)&&candidate==rd(b->resource+row+(rank==5?8:4));
}

/* Validate the same links that 157568 will consume before a new
 * mirrored call is allowed to release the previous animation. */
static int motion_part_links_valid(const gh_actor_model *model)
{
  if (!model || !model->part_count || model->part_count > sizeof(model->parts) / sizeof(model->parts[0]) ||
      model->part_count != model->parts_allocated)
    return 0;
  for (unsigned i = 0; i < model->part_count; ++i) {
    const gh_actor_part *part = &model->parts[i];
    if (!part->bytes || !part->alias_d0 ||
        (!part->mirror_is_self && part->mirror >= 0 && (unsigned)part->mirror >= model->part_count))
      return 0;
  }
  return 1;
}

/* 157568 and158328 consume the selected skeleton and mirror bit, not AI mode.
 * Keep this capability on registered own-resource MD0/MD1/MD2 skeletons;
 * original callers retain row/start/blend selection and SEQ consumers. */
/* Native21A uses23BBF4/23C998.
 * Both choose one own13E8/13F0 pair, then retain276468's mirror
 * through23C348/23D134's zero-start, ten-frame released C1. */
static int registered_r200_em1a_wait_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                                size_t candidate, uint32_t start, uint32_t blend,
                                                uint16_t flags)
{
  if (!b || !b->model || !b->work || !b->resource || start || (blend != 10 && blend != 5) || flags != 2 ||
      b->work->room != 0x200 || !gh_enemy_entry_model_is_r200(b->model) ||
      !gh_enemy_entry_model_has_registered_resource(b->model))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  if (!p || b->model->root.size <= 0x17c3 || b->model->native_identity != b->model ||
      b->model != &e->initialize.model.model || b->work != e->b.work || e->request.object_kind != 0x201 ||
      e->request.dependency_kind != 0x21a || e->request.dependency_flags || half(p + 0x2fe) != 0x201 ||
      rd(p + 0x564) != 0x21a || half(p + 0x640) != e->request.entry_number || p[0x17c3] != 1 ||
      p[0x2f6] > 1 || p[0x2f7] > 1 || !e->resource.file_extent_known ||
      e->resource.file_extent > e->resource.size || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->resource_bytes < 0x13f8 ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const unsigned state = half(p + 0x2f4);
  if ((state == 0x6b00 || state == 0x6c00) && blend == 10 && !p[0x2f7])
    return (motion == rd(b->resource + 0x13e8) && candidate == rd(b->resource + 0x13ec)) ||
           (motion == rd(b->resource + 0x13f0) && candidate == rd(b->resource + 0x13f4));
  /*435940/435B40[21A-200] select2143B8/214564.2146C4
  * passes276468's mirror, start0, blend5 and raw t1=0.
  * Keep both16-frame10CC/10D4 turns through the original
  * 262AA8 and2705D8 tail; no wait clip may stand in for them. */
  if (state == 0x0800 && blend == 5)
    return (motion == rd(b->resource + 0x10cc) && candidate == rd(b->resource + 0x10d0)) ||
           (motion == rd(b->resource + 0x10d4) && candidate == rd(b->resource + 0x10d8));
  return 0;
}
#include "game_actor_motion_r200_em1a_group.h"
#include "game_actor_motion_r200_at07_goto.h"
#include "game_actor_motion_r200_creep05.h"
#include "game_actor_motion_r200_em00_grab.h"
#include "game_actor_motion_r200_em1a_combat.h"
#include "game_actor_motion_r200_em1a_pair.h"
#include "game_actor_motion_r200_md4_idle.h"
static int registered_enemy_mirror_backend(const gh_actor_motion_bindings *b,
 size_t motion,size_t candidate,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(gh_r200_md4_idle_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r200_em1a_combat_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r200_em00_short_grab_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r200_creep05_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r200_em1a_square_front_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r200_em29_368_wait_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r200_em28_death_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r200_em1a_square_death_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r205_em1a_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r205_em01_wait_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r200_em1a_group_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(registered_r200_em1a_wait_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r103_twin_dead_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r103_jump_air_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(!b||!b->model||!b->resource||(flags!=2u&&flags!=0x42u)||
    !gh_enemy_entry_model_is_registered(b->model))return 0;
 const gh_actor_model *model=b->model;
 const gh_enemy_entry *entry=model->enemy_entry;
 const int md2=entry->request.dependency_kind==0x20a&&!entry->request.dependency_flags;
 const int md0=entry->request.dependency_kind==0x200&&entry->request.dependency_flags<=1u;
 const int md1=entry->request.dependency_kind==0x203&&!entry->request.dependency_flags;
 const int md4=entry->request.dependency_kind==0x202&&!entry->request.dependency_flags;
 const unsigned occurrence=md2?2u:md1?1u:md4?4u:0u;
 /* 2234C4 gets the mirror from 276468. The original selector has
  * already chosen 18. Both skeletons use their own 6E8 directory. */
 const int capture=(md1||md4)&&!start&&blend==3&&flags==2&&
    registered_unarmed_resource(b,entry->request.dependency_kind,occurrence,0x6f4)&&
    gh_enemy_entry_model_is_default_counter(model)&&rd(model->root.bytes+0x2f4)==0x1800&&
    gh_unarmed_capture_pair(b,motion,candidate);
 const int arena=entry->request.object_kind==0x204;
 if(arena){
  if(!md2||!arena_md2_mirror_pair(b,motion,candidate,start,blend,flags))return 0;
 }else if(entry->request.object_kind!=0x202||entry->resource.kind!=0x202||(!md0&&!md1&&!md2&&!capture))return 0;
 /* MD1 has two 21FD50 continuations and the matching 253DE8 fall.
  * The unrelated 234D30 grab uses this skeleton too. */
 if((md1||md4)&&(start||b->borrowed_resource_snapshot_known||
    model->root.size<=0x17c3||model->root.bytes[0x17c3]!=1||
    !gh_enemy_entry_model_has_registered_resource(model)))return 0;
 if(((md1||md2||md4)&&(flags!=2u||b->borrowed_resource_owner||b->borrowed_resource_entry||
       b->borrowed_resource_pools||b->borrowed_resource_handle))||
    rd(model->root.bytes+0x564)!=(entry->request.dependency_flags?0x227u:entry->request.dependency_kind)||b->work!=entry->b.work||
    !entry->resource.file_extent_known||entry->resource.file_extent>entry->resource.size||
    b->resource!=entry->resource.bytes||b->resource_bytes!=entry->resource.file_extent||
    entry->initialize.model.occurrence!=occurrence||model->part_count>255||model->script.bytes!=entry->initialize.model.geometry.bytes||
    model->script.size!=entry->initialize.model.geometry.size)return 0;
 if(md1&&!capture){
  const uint8_t *p=model->root.bytes;
  const int fall=rd(p+0x2f4)==0x701&&entry->b.work&&entry->b.work->room==0x101&&
    entry->request.flags==1&&!entry->request.appearance&&(rd(p+0x16d0)&0x1000)&&
    (int16_t)half(p+0x54a)>0&&(rd(p+0x17b4)==24||
      (rd(p+0x17b4)==12&&(half(p+0x3ac)&8u)&&gh_registered_em03_owner361(entry)))&&
    rd(p+0x17ac)==half(p+0x54a)+rd(p+0x17b4)&&rd(p+0x17ac)<=half(p+0x548);
  const int combo=rd(p+0x2f4)==0x1600&&b->resource_bytes>=0x6d0&&!rd(p+0x6ec)&&
    (int16_t)half(p+0x54a)>0&&motion==rd(b->resource+0x6c4)&&
    (candidate==rd(b->resource+0x6c8)||candidate==rd(b->resource+0x6cc));
  const int attached=entry->b.work&&entry->b.work->room==0x101&&
    entry->request.flags==1&&!entry->request.appearance&&model->external_borrowers&&
    gh_registered_em03_owner361(entry)&&(int16_t)half(p+0x54a)>0;
  const int getup=attached&&rd(p+0x2f4)==0xd01;
  /* 2740D8 can mirror an unarmed 259A88 after the original 5E0/5E8
   * landing. Its amplified debit survives the side change. */
  const int landing=rd(p+0x2f4)==0x1401&&(half(p+0x3ac)&0x208u)==0x208u&&
     gh_enemy_entry_model_is_default_counter(model)&&p[0x17b8]==1&&
     !rd(p+0x6ec)&&!rd(p+0x6f0)&&!rd(p+0x700)&&!rd(p+0x704)&&
     (int16_t)half(p+0x54a)>0&&rd(p+0x17b4)==24&&
     rd(p+0x17ac)==half(p+0x54a)+24u&&rd(p+0x17ac)<=half(p+0x548);
  const int flip=landing||(attached&&rd(p+0x2f4)==0x1401&&(half(p+0x3ac)&8u));
  /* 221F1C passes the side returned by 276468 on the windup too.
   * Both sequences share the same 4C0 motion and a five-frame blend. */
  const int windup=attached&&rd(p+0x2f4)==0x21600&&!rd(p+0x6ec)&&
     b->resource_bytes>=0x4cc&&motion==rd(b->resource+0x4c0)&&
     (candidate==rd(b->resource+0x4c4)||candidate==rd(b->resource+0x4c8));
  if(blend!=((getup||combo)?10u:(fall||windup)?5u:flip?3u:2u))return 0;
  const size_t row=flip?((half(p+0x3ac)&0x200)?0x618:0x620):
                   getup?((half(p+0x3ac)&0x200)?0x7a4:0x7ac):
                   fall?0x5e8:rd(p+0x2f4)==0x41600?0x4cc:
                   rd(p+0x2f4)==0x61600?0x4e0:0;
  if(!combo&&!windup&&(!row||b->resource_bytes<row+8||rd(b->resource+row)!=motion||
     rd(b->resource+row+4)!=candidate))return 0;
 }
 gh_bundle_entry md;
 /* The arena resource check already resolved the issued MD2 script. */
 if(!arena&&(gh_enemy_bundle_find(b->resource,b->resource_bytes,"MD",occurrence,&md)||
    md.bytes!=model->script.bytes||md.size!=model->script.size))return 0;
 if(!motion_part_links_valid(model))return 0;
 gh_motion_view view;
 return !gh_motion_open_mtb3(b->resource,b->resource_bytes,motion,&view)&&
    (candidate==SIZE_MAX||span(b->resource_bytes,candidate,4));
}

size_t gh_actor_motion_transform_retreat_row(unsigned variant,int mirror,unsigned phase)
{
 if(variant>3)return SIZE_MAX;
 if(phase==6)return 0x1bc0;
 if(phase!=0&&phase!=4)return SIZE_MAX;
 const size_t launch=variant==0?0x1be8:variant==1?0x1bf8:
    ((variant==2)==!mirror?0x1c08:0x1c18);
 return launch+(phase==4?8u:0u);
}

/* Bind a real issued MD0/texture and its authored clip pair. During a
 * 2A8578 transition b can be the by-value copy held by the call. */
static int registered_transform_pair(const gh_actor_motion_bindings *b,size_t row,
 size_t sequence_row,size_t motion,size_t candidate)
{
 if(!b||!b->model||!b->model->root.bytes||b->model->root.size<=0x17c3)return 0;
 const gh_actor_model *model=b->model;
 const uint8_t *p=model->root.bytes;
 if(half(p+0x2fe)!=0x220||half(p+0x640)!=0xff)return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 if(!entry||model!=&entry->initialize.model.model||!model->motion_owner||
    model->motion_owner->b.model!=model||b->work!=entry->b.work||
    b->resource!=entry->resource.bytes||b->resource_bytes!=entry->resource.file_extent||
    b->borrowed_resource_owner||b->borrowed_resource_entry||b->borrowed_resource_pools||
    b->borrowed_resource_handle||b->borrowed_resource_snapshot_known||
    !gh_enemy_entry_has_registered_transform_resource(entry)||!span(b->resource_bytes,row,4)||
    !span(b->resource_bytes,sequence_row,4)||rd(b->resource+row)!=motion||
    rd(b->resource+sequence_row)!=candidate)return 0;
 gh_motion_view clip;
 return !gh_motion_open_mtb3(b->resource,b->resource_bytes,motion,&clip)&&
    span(b->resource_bytes,candidate,0x18)&&!memcmp(b->resource+candidate,"SEQ\0",4);
}

static int registered_transform_row(const gh_actor_motion_bindings *b,size_t row,
 size_t motion,size_t candidate)
{
 return registered_transform_pair(b,row,row+4,motion,candidate);
}

/* 21821C can start at frame two. 21867C retains the old mirror bit
 * across the random side change for a front/back landing. */
int gh_actor_motion_registered_transform_retreat(const gh_actor_motion_bindings *b,
 size_t motion,size_t candidate,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(!b||!b->model||!b->model->root.bytes||b->model->root.size<=0x17c3)return 0;
 const uint8_t *p=b->model->root.bytes;
 if(half(p+0x2f4)!=0x1200)return 0;
 const unsigned phase=p[0x2f6],variant=p[0x2f7],mirror=p[0x17c3]?2u:0u;
 const size_t row=gh_actor_motion_transform_retreat_row(variant,mirror,phase);
 return row!=SIZE_MAX&&blend==(phase==6?10u:2u)&&
    (!start||(!phase&&start==0x40000000u))&&
    (flags==mirror||(phase==4&&variant<2&&flags==2))&&
    registered_transform_row(b,row,motion,candidate);
}

static int registered_transform_recovery_row(const gh_actor_motion_bindings *b,
 size_t motion,size_t candidate)
{
 return registered_transform_row(b,0x1d68,motion,candidate)||
    registered_transform_row(b,0x1d70,motion,candidate);
}

static int bound_zero_start_call(const gh_actor_motion *m,uint32_t blend)
{
 if(!m||!m->bound||!m->complete||!m->sequence_valid||!m->b.model||
    m->b.model->motion_owner!=m||m->motion.bytes!=m->b.resource||
    m->motion.size!=m->b.resource_bytes||m->start_frame_bits||m->blend_frames!=blend)return 0;
 const gh_actor_motion_invocation *call=&m->original_call;
 return call->complete&&call->release_previous&&call->model==m->b.model&&
    call->work==m->b.work&&call->resource==m->b.resource&&call->resource_bytes==m->b.resource_bytes&&
    call->motion_offset==m->motion.offset&&call->candidate_offset==m->sequence_offset&&
    !call->start_frame_bits&&call->blend_frames==blend&&call->flags==m->flags;
}

/* 24F958 and 250210 use the same default 548..568 rows as EM00.
 * Only a registered release can remove the attachment and let 2740D8
 * select a new mirror. Move also checks the actual typed timer slot. */
/* In R103, EMS 6 had one HP left when the wake-up kick dealt ten.
 * Its original MD1 resource stays bound through flight and wall impact. */
int gh_actor_motion_r103_wake_recoil_resource(const gh_actor_motion_bindings *b)
{
  if (!r103_wake_md1_owner(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (half(p + 0x2f4) == 0x301 && p[0x2f6] <= 3 && !p[0x2f7]) ||
         (half(p + 0x2f4) == 0x401 && p[0x2f6] >= 2 && p[0x2f6] <= 5 && p[0x2f7] <= 1);
}
static int r103_wake_md1_owner(const gh_actor_motion_bindings *b)
{
  if (!registered_arena_md1_resource(b) || !b->work || b->work->room != 0x103 || !b->model->root.bytes ||
      b->model->root.size < 0x17c4 || !gh_enemy_entry_model_has_registered_resource(b->model) ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known || b->borrowed_sequence_resource)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  return e->request.entry_number == 6 && e->request.appearance == 24 &&
         gh_enemy204_is_r103_entry(&e->request, 0x103) && e->initialize.model.occurrence == 1 &&
         e->resource.kind == 0x204 && e->resource.file_extent_known &&
         e->resource.file_extent <= e->resource.size && e->resource.file_extent == 5274560u &&
         e->object.view.original_vtable214 == 0x4479c8u && rd(p + 0x214) == 0x4479c8u &&
         half(p + 0x2fe) == 0x204 && half(p + 0x640) == 6 && p[0x1650] == 24 &&
         p[0x17c3] <= 1 && !half(p + 0x54a) && rd(p + 0x17ac) == 1 && rd(p + 0x17b4) == 10 &&
         (rd(p + 0x16d0) & ~0x1000u) == 0x04200002u && rd(p + 0x16d4) == 0x08000000u && !rd(p + 0x6e4) &&
         !rd(p + 0x6e8) && !rd(p + 0x6ec) && !rd(p + 0x6f0) && !rd(p + 0x700) && !rd(p + 0x704) &&
         !rd(p + 0x708) && !rd(p + 0x70c) && !rd(p + 0x730) && !rd(p + 0x738);
}

static int registered_md1_recoil_owner(const gh_actor_motion_bindings *b,size_t extent)
{
 if(!registered_unarmed_resource(b,0x203,1,extent)||
    b->borrowed_resource_owner||b->borrowed_resource_entry||b->borrowed_resource_pools||
    b->borrowed_resource_handle||b->borrowed_resource_snapshot_known||
    !gh_enemy_entry_model_has_registered_resource(b->model))return 0;
 const uint8_t *p=b->model->root.bytes;
 return ((!p[0x17c3]&&b->model->external_borrowers)||gh_registered_em03_released361(b->model->enemy_entry))&&
    (int16_t)half(p+0x54a)>0&&rd(p+0x17b4)==20&&rd(p+0x17ac)<=half(p+0x548);
}

static int registered_md1_recoil_resource(const gh_actor_motion_bindings *b)
{
 if(gh_opening_recoil_resource(b)&&half(b->model->root.bytes+0x2f4)==0x301)return 1;
 if(!registered_md1_recoil_owner(b,0x570))return 0;
 const uint8_t *p=b->model->root.bytes;
 return half(p+0x2f4)==0x0301&&p[0x2f6]<=3&&!p[0x2f7]&&
    (p[0x2f6]||(rd(p+0x16d0)&0x1000u))&&rd(p+0x17ac)==half(p+0x54a)+20u;
}

/* VT+AC(10,NULL,1,0) leaves 17AC and 17B4 from the original Give19.
 * On stages 0/1 the additional wall loss is exactly ten. */
int gh_actor_motion_md1_wall_resource(const gh_actor_motion_bindings *b)
{
 if(gh_opening_recoil_resource(b)&&half(b->model->root.bytes+0x2f4)==0x401)return 1;
 if(!registered_md1_recoil_owner(b,0x5b0)||!b->work||b->work->room!=0x101||((const uint8_t *)b->work)[0x5b1]>1)return 0;
 const uint8_t *p=b->model->root.bytes;
 return half(p+0x2f4)==0x0401&&p[0x2f6]>=2&&p[0x2f6]<=5&&p[0x2f7]<=1&&
    !rd(p+0x6f4)&&rd(p+0x17ac)==half(p+0x54a)+30u;
}

static int bound_north_wall_call(const gh_actor_motion *m)
{
 const uint8_t *p=m->b.model->root.bytes;
 if(!bound_zero_start_call(m,p[0x2f6]==2?2:3)||m->flags!=(p[0x17c3]?2u:0u))return 0;
 if(p[0x2f6]==2)return bound_resource_rows(m,0x548,0x558);
 const size_t row=(p[0x2f7]?0x59c:0x578)+(p[0x2f6]==5?12u:0u);
 return bound_resource_rows(m,row,row);
}

int gh_actor_motion_bound_md1_wall(const gh_actor_motion *m)
{
 return m&&gh_actor_motion_md1_wall_resource(&m->b)&&bound_north_wall_call(m);
}

int gh_actor_motion_bound_em27_wall(const gh_actor_motion *m)
{
 return m&&gh_actor_motion_em27_wall_resource(&m->b)&&bound_north_wall_call(m);
}

/* 24F638 changes from a two-frame flight blend to a five-frame
 * landing blend. Both use the same mirror and published owner. */
int gh_actor_motion_bound_md2_recoil(const gh_actor_motion *m)
{
  if (!m || !gh_actor_motion_registered_em0a_recoil(&m->b))
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  const int landed = p[0x2f6] == 3;
  return p[0x2f6] && bound_zero_start_call(m, landed ? 5 : 2) && m->flags == 2u * p[0x17c3] &&
         bound_resource_rows(m, landed ? 0xa10 : 0x9f8, landed ? 0xa20 : 0xa08);
}

int gh_actor_motion_bound_md2_exhaustion(const gh_actor_motion *m)
{
  return gh_actor_motion_bound_md2_recoil(m) && rd(m->b.model->root.bytes + 0x17b4) == 5;
}

int gh_actor_motion_bound_md1_recoil(const gh_actor_motion *m)
{
 if(!m||(!registered_md1_recoil_resource(&m->b)&&!gh_actor_motion_r103_wake_recoil_resource(&m->b)))return 0;
 const int landed=m->b.model->root.bytes[0x2f6]==3;
 return bound_zero_start_call(m,landed?5:2)&&m->flags==(m->b.model->root.bytes[0x17c3]?2u:0u)&&
    bound_resource_rows(m,landed?0x560:0x548,landed?0x568:0x558);
}

/* 20A574 keeps the outgoing C1 through 271D5C, even though
 * the receiver now owns a reaction selector. */
int gh_actor_motion_arena_critical(const gh_actor_motion *m)
{
 if(!m||!m->b.model||m->flags||m->b.model->root.size<=0x17c3||
    !m->b.model->root.bytes)return 0;
 const uint8_t *p=m->b.model->root.bytes;
 const int grab=rd(p+0x2f4)==0x0701;
 if(rd(p+0x564)==0x203){
    /* 6A4 overlaps 9C0 at 29..31. On 6E8 the 100 and 800 intervals
     * overlap at 22..27. Both retain full power after the HP clamp. */
    const int attack=bound_zero_start_call(m,10)&&bound_resource_rows(m,0x6a4,0x6a4)&&
        m->sequence_time>=29&&m->sequence_time<=31&&half(p+0x3ac)==0x9c0;
    const int follow=bound_zero_start_call(m,3)&&bound_resource_rows(m,0x6e8,0x6e8)&&
        m->sequence_time>=22&&m->sequence_time<=27&&half(p+0x3ac)==0x900;
    /* The 69C track adds the grab bit only on frames 61 and 62. */
    const int wide=bound_zero_start_call(m,10)&&bound_resource_rows(m,0x69c,0x69c)&&
        m->sequence_time>=58&&m->sequence_time<=63&&
        half(p+0x3ac)==((m->sequence_time>=61&&m->sequence_time<63)?0x981:0x980);
    const unsigned before=rd(p+0x17ac);
    return grab&&(attack||follow||wide)&&registered_arena_md1_resource(&m->b)&&
        !p[0x17c3]&&!m->step_stage&&!m->sequence_stage&&!m->sequence_pending&&
        !memcmp(p+0x41c,&m->sequence_time,4)&&rd(p+0x17b4)==24&&before&&
        before<=half(p+0x548)&&half(p+0x54a)==(before>24?before-24:0);
 }
 /* The reverse kick keeps its own blend3 C1 through both direct
  * critical cues, before 253DE8 replaces it with ABC. Unlike C0 charge,
  * 8FC releases the preceding sequence and has no loop counter. */
 if(grab&&m->blend_frames==3&&registered_arena_md2_resource(&m->b,0x904)&&
    gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry,m,0,1,0)&&
    bound_resource_rows(m,0x8fc,0x8fc)){
    const unsigned flags=half(p+0x3ac);
    return !p[0x17c3]&&!p[0x17b9]&&!p[0x17ba]&&p[0x17bb]==1&&!p[0x17bc]&&p[0x17bd]==1&&
        rd(p+0x16d0)==0x04200002u&&rd(p+0x16d4)==0x08000400u&&
        m->motion.frames==61&&m->sequence_time>=13&&m->sequence_time<=18&&
        flags==(m->sequence_time==18?0x901u:0x900u)&&
        !m->step_stage&&!m->sequence_stage&&!m->sequence_pending&&
        m->sequence_window==m->step_dt&&m->step_dt==1&&
        !memcmp(p+0x41c,&m->sequence_time,4)&&rd(p+0x17b4)==24&&half(p+0x54a)&&
        rd(p+0x17ac)==half(p+0x54a)+24u&&rd(p+0x17ac)<=half(p+0x548);
 }
 if(!bound_zero_start_call(m,10)||!registered_arena_md2_resource(&m->b,0xc64))return 0;
 const size_t row=grab?0xc5c:0x930;
 return (grab||rd(p+0x2f4)==0x0101)&&!p[0x17c3]&&half(p+0x3ac)==0x900&&
    rd(p+0x17b4)==(grab?24u:6u)&&half(p+0x54a)&&
    rd(p+0x17ac)==half(p+0x54a)+rd(p+0x17b4)&&rd(p+0x17ac)<=half(p+0x548)&&
    bound_resource_rows(m,row,row);
}

/* 24CCD4 sets bit 8 for the 24CD20 sample after 24CB40 released
 * the previous motion. Only the issued 24C658 front pairs qualify. */
int gh_actor_motion_bound_arena_md2_front(const gh_actor_motion *m)
{
 return bound_zero_start_call(m,2)&&!m->flags&&
    gh_actor_motion_registered_arena_md2_front(&m->b)&&
    m->b.model->root.bytes[0x2f6]==1&&bound_resource_rows(m,0x9b0,0x9c0);
}

/* 23C344 and 23D134 run 2A84A8 before binding. 2705D8 may replace the selector
 * before the final root deltas and the marker-triggered cue are consumed. */
int gh_actor_motion_bound_transform_recovery(const gh_actor_motion *m)
{
 return bound_zero_start_call(m,10)&&
    registered_transform_recovery_row(&m->b,m->motion.offset,m->sequence_offset)&&
    m->flags==(m->b.model->root.bytes[0x17c3]?2u:0u);
}

/* 258D80 advances the selected row with the original mirror until
 * the three CORE AA markers have been consumed. */
int gh_actor_motion_bound_transform_scenery(const gh_actor_motion *m)
{
 if(!bound_zero_start_call(m,3)||
    (!registered_transform_row(&m->b,0x5f8,m->motion.offset,m->sequence_offset)&&
     !registered_transform_row(&m->b,0x600,m->motion.offset,m->sequence_offset)))return 0;
 const uint8_t *p=m->b.model->root.bytes;
 return rd(p+0x2f4)==0x11101&&rd(p+0x564)==0x220&&half(p+0x54a)&&
    rd(p+0x17ac)==half(p+0x54a)&&!rd(p+0x17b4)&&
    p[0x17c3]<=1&&m->flags==2u*p[0x17c3];
}

static int transform_front_row(const gh_actor_motion_bindings *b,size_t motion,
 size_t candidate,int strong)
{
 if(strong)return registered_transform_row(b,0x1d08,motion,candidate);
 return registered_transform_row(b,0x1cf8,motion,candidate)||
    registered_transform_row(b,0x1d00,motion,candidate);
}

int gh_actor_motion_bound_transform_front(const gh_actor_motion *m,int strong)
{
 return bound_zero_start_call(m,2)&&
    transform_front_row(&m->b,m->motion.offset,m->sequence_offset,strong)&&
    m->flags==(m->b.model->root.bytes[0x17c3]?2u:0u);
}

/* Dependency 220: 43E8CC -> 24FE6C and 43EAAC -> 250498.
 * Phase two retains the flight C1 until the landing bind succeeds. */
static int transform_recoil_row(const gh_actor_motion_bindings *b,size_t motion,
 size_t candidate,int landing)
{
 for(size_t row=landing?0x560:0x548;row<=(landing?0x568:0x558);row+=8)
  if(registered_transform_row(b,row,motion,candidate))return 1;
 return 0;
}

/* 226EFC issues C1. The frame-zero CORE effect identifies the sequence
 * for subsequent sound callbacks even if HP or rank has changed. */
unsigned gh_actor_motion_transform_ranged_effect(const gh_actor_motion *m)
{
 if(!bound_zero_start_call(m,10)||(m->flags&~2u))return 0;
 for(unsigned i=0;i<4;++i){
  const size_t row=i<2?0x1cd0:0x1cdc;
  if(registered_transform_pair(&m->b,row,row+4+(i&1)*4,m->motion.offset,m->sequence_offset))
   return 0x42+i;
 }
 return 0;
}

/* 21E760 chooses one of four MD1 attacks. 1C28 has no attached effect.
 * The remaining pairs distinguish normal and rank-five sequences. */
int gh_actor_motion_street_melee(const gh_actor_motion *m,unsigned *effect)
{
 if(!effect||!bound_zero_start_call(m,10)||!m->b.model->enemy_entry||
    m->b.model->enemy_entry->request.dependency_kind!=0x221)return 0;
 const gh_title_player_view *actor=&m->b.model->root;
 if(!actor->bytes||actor->size<=0x17c3||
    !gh_enemy_entry_r101_devil_matches(m->b.model->enemy_entry,actor->bytes)||actor->bytes[0x17c3]>1||
    m->flags!=2u*actor->bytes[0x17c3])return 0;
 static const struct {unsigned row,index;} clips[]={{0x1c28,0},{0x1c30,0xae},{0x1cb8,0x39},{0x1cc4,0xa1}};
 for(unsigned i=0;i<sizeof(clips)/sizeof(*clips);++i){
  const size_t row=clips[i].row;
  for(unsigned high=0;high<=(clips[i].index!=0);++high)
   if(registered_transform_pair(&m->b,row,row+4+4*high,m->motion.offset,m->sequence_offset)){
    *effect=clips[i].index+high;
    return 1;
   }
 }
 return 0;
}

int gh_actor_motion_bound_transform_air(const gh_actor_motion *m,int landed)
{
 if(!bound_zero_start_call(m,landed?0:3)||!m->b.model||m->b.model->root.size<=0x17c3||
    !m->b.model->root.bytes||m->b.model->root.bytes[0x17c3]>1||
    m->flags!=2u*m->b.model->root.bytes[0x17c3])return 0;
 return registered_transform_row(&m->b,landed?0x5d8:0x1d10,m->motion.offset,m->sequence_offset);
}

int gh_actor_motion_bound_transform_fall(const gh_actor_motion *m)
{
  if (!bound_zero_start_call(m, 5) || !m->b.model || m->b.model->root.size <= 0x17c3 ||
      !m->b.model->root.bytes || m->b.model->root.bytes[0x17c3] > 1 ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3])
    return 0;
  return registered_transform_row(&m->b, 0x5e0, m->motion.offset, m->sequence_offset) ||
         registered_transform_row(&m->b, 0x5e8, m->motion.offset, m->sequence_offset);
}

int gh_actor_motion_bound_transform_recoil(const gh_actor_motion *m,int landing)
{
 return bound_zero_start_call(m,landing?5:2)&&
    transform_recoil_row(&m->b,m->motion.offset,m->sequence_offset,landing)&&
    m->flags==(m->b.model->root.bytes[0x17c3]?2u:0u);
}

int gh_actor_motion_bound_transform_wall(const gh_actor_motion *m,int recovery)
{
 return bound_zero_start_call(m,3)&&
    (registered_transform_row(&m->b,recovery?0x584:0x578,m->motion.offset,m->sequence_offset)||
     registered_transform_row(&m->b,recovery?0x5a8:0x59c,m->motion.offset,m->sequence_offset))&&
    m->flags==(m->b.model->root.bytes[0x17c3]?2u:0u);
}

/* 257E90 selects a pair from the previous SEQ. After 2A8578 the new
 * interval describes contact, not which side selected the pair. */
static int issued_wait_pair(const gh_actor_motion *m, size_t row)
{
  return registered_transform_row(&m->b, row, m->motion.offset, m->sequence_offset) ||
         registered_transform_row(&m->b, row + 8, m->motion.offset, m->sequence_offset);
}

static int issued_transform_wait(const gh_actor_motion *m, int interrupted)
{
  if (!bound_zero_start_call(m, 3) || !m->b.model->root.bytes || m->b.model->root.size <= 0x17c3 ||
      (m->flags & ~2u))
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  if (!interrupted &&
      (half(p + 0x2f4) != 0x0e01 || p[0x2f7] || !p[0x2f6] || p[0x2f6] > 3 || m->flags != 2u * p[0x17c3]))
    return 0;
  /* Steps 1 and 2 hold the wait. Step 3 holds the exit. 20B524 can
   * replace both the phase and the mirror before the next Move. */
  return ((interrupted || p[0x2f6] != 3) && issued_wait_pair(m, 0x1ce8)) ||
         ((interrupted || p[0x2f6] == 3) && issued_wait_pair(m, 0x1d40));
}

int gh_actor_motion_bound_transform_wait(const gh_actor_motion *m)
{
  return issued_transform_wait(m, 0);
}

int gh_actor_motion_interrupted_transform_wait(const gh_actor_motion *m)
{
  return issued_transform_wait(m, 1);
}

/* 23F028 selects the same MD0 pair with the original serial offset on
 * R304 EM0B and on EM02 exchanged to EM27. Check the actual runtime row. */
static int registered_state71_idle_seek(const gh_actor_motion_bindings *b,size_t motion,
 size_t candidate,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(!b||!b->model||!b->work||!b->resource||!b->model->root.bytes||
    b->model->root.size<0x17d4||blend!=10||!start||b->resource_bytes<0x424||
    b->borrowed_resource_owner||b->borrowed_resource_entry||b->borrowed_resource_pools||
    b->borrowed_resource_handle||b->borrowed_resource_snapshot_known)return 0;
 const uint8_t *p=b->model->root.bytes;
 if(half(p+0x2f4)!=0x7100||p[0x2f6]||half(p+0x568)||
    flags!=(p[0x17c3]?2u:0u)||
    start!=gh_state71_start_bits(rd(p+0x17d0))||
    !gh_enemy_entry_model_has_registered_resource(b->model))return 0;
 const gh_enemy_entry *e=b->model->enemy_entry;
 const int exchanged=half(p+0x2fe)==0x202&&rd(p+0x564)==0x227&&e->request.dependency_flags==1;
 const int placed=half(p+0x2fe)==0x20b&&rd(p+0x564)==0x200&&b->work->room==0x304&&
    e->request.appearance==2&&gh_enemy_stage3_is_cem00_entry(&e->request,b->work->room)&&
    e->request.entry_number==half(p+0x640);
 const int stage6=half(p+0x2fe)==0x20d&&e->request.appearance==2&&p[0x1650]==2&&!p[0x17c3]&&
    e->request.dependency_kind==0x21a&&gh_enemy_stage6_is_cem00_entry(&e->request,b->work->room)&&
    e->request.entry_number==half(p+0x640)&&rd(p+0x1644)==e->request.flags&&
    rd(p+0x564)==(e->request.dependency_flags?0x22cu:0x21au);
 /* R205 A18 SetEm places two EM01/21A reinforcements. 23F118
  * uses their serial modulo three, just like other appearance-2 actors. */
 const int lever_pair =
     b->work->room == 0x205 && half(p + 0x2fe) == 0x201 && e->request.object_kind == 0x201 &&
     rd(p + 0x564) == 0x21a && e->request.dependency_kind == 0x21a && !e->request.dependency_flags &&
     e->request.flags == 0x40000000u && rd(p + 0x1644) == e->request.flags && rd(p + 0x1648) == 0x21a &&
     !rd(p + 0x164c) && e->request.appearance == 2 && p[0x1650] == 2 &&
     (e->request.entry_number == 8 || e->request.entry_number == 9) &&
     p[0x1651] == e->request.entry_number && half(p + 0x640) == e->request.entry_number && !p[0x17c3] &&
     !p[0x2f7] && e->object.view.bytes == p && b->model == &e->initialize.model.model &&
     e->resource.kind == 0x201 && e->resource.file_extent_known && e->resource.file_extent == 5101120 &&
     e->resource.file_extent <= e->resource.size;
 /* R408 REL0388/0AA8: the four real MD0 bridge followers arrive
  * through mode15 and23F028. Only serial%3's authored0/20/60 seek on
  * 41C/420 is admitted; the enclosing checks retain phase0/568=0. */
 const int bridge_pair =
     b->work->room == 0x408 && e->b.work == b->work && e->object.view.bytes == p &&
     b->model == &e->initialize.model.model && b->model->native_identity == b->model &&
     e->request.object_kind == 0x20a && e->request.dependency_kind == 0x240 &&
     !e->request.dependency_flags && !e->request.appearance && e->request.flags == 0x54000000u &&
     e->request.entry_number >= 1 && e->request.entry_number <= 4 &&
     gh_enemy_stage4_is_cem00_entry(&e->request, 0x408) && !e->initialize.model.occurrence &&
     b->model->part_count == 30 && e->resource.file_extent_known && e->resource.file_extent == 4351616u &&
     e->resource.file_extent <= e->resource.size && half(p + 0x2fe) == 0x20a && rd(p + 0x564) == 0x240 &&
     rd(p + 0x1648) == 0x240 && !rd(p + 0x164c) &&
     (rd(p + 0x1644) == 0x54000000u || rd(p + 0x1644) == 0x44000000u) && !p[0x1650] &&
     p[0x1651] == e->request.entry_number && half(p + 0x640) == e->request.entry_number && !p[0x17c3] &&
     p[0x2f7] <= 1 && half(p + 0x54a) > 0 && half(p + 0x54a) < 0x8000 && !rd(p + 0x6e4) && !rd(p + 0x6e8) &&
     !rd(p + 0x6ec) && !rd(p + 0x6f0);
 return (((exchanged || placed) && e->request.dependency_kind == 0x200) || stage6 || lever_pair ||
         bridge_pair) &&
        b->work == e->b.work && b->resource == e->resource.bytes &&
        b->resource_bytes == e->resource.file_extent && motion == rd(b->resource + 0x41c) &&
        candidate == rd(b->resource + 0x420);
}

/* Original246698 entry: the authored1A group seeks its own dependency row
 * by stamp&7 before StartAction. No other row, owner or shifted sample uses
 * this admission; the existing dispatcher still owns all later phases. */
static int r500_appearance1a_motion(const gh_actor_motion_bindings *b,size_t motion,
 size_t candidate,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(!b||!b->model||!b->work||b->model->native_identity!=b->model||!b->model->root.bytes||
    b->model->root.size<0x1978||b->model->root.original_vtable214!=0x4479c8)return 0;
 const gh_enemy_entry *e=b->model->enemy_entry;const uint8_t *p=b->model->root.bytes;
 if(!e||!gh_enemy_stage5_is_cem00_entry(&e->request,b->work->room)||e->request.appearance!=0x1a||
    e->b.work!=b->work||b->model->work!=b->work||e->object.view.bytes!=p||
    p[0x1650]!=0x1a||half(p+0x2f4)!=0x9000||p[0x2f6]>3||p[0x17c3]>1||
    half(p+0x640)!=e->request.entry_number||!gh_enemy_entry_model_has_registered_resource(b->model)||
    b->resource!=e->resource.bytes||b->resource_bytes!=e->resource.file_extent||
    blend!=10||flags!=(p[0x17c3]?2u:0u))return 0;
 static const uint32_t samples[]={0,0x41f00000,0x41700000,0x42340000,0x41200000,0x42200000,0x40a00000,0x41c80000};
 const uint32_t dep = rd(p + 0x564);
 const unsigned phase = p[0x2f6];
 if (phase > 3)
   return 0;
 const size_t row = phase >= 2 ? (dep == 0x20a ? 0xc54 : 0x504) : (dep == 0x20a ? 0xbf8 : 0x43c);
 return (dep == 0x203 || dep == 0x24b || dep == 0x20a) &&
        start == (phase >= 2 ? 0 : samples[e->request.entry_number & 7u]) && b->resource_bytes >= row + 8 &&
        motion == rd(b->resource + row) && candidate == rd(b->resource + row + 4);
}

/* 23AF58 calls157568 at64 for the existing R608 bridge participant.
 * The original app23 also has two zero-start phase0/2 calls. */
static int r608_event_motion(const gh_actor_motion_bindings*b,size_t motion,size_t candidate,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(!b||!b->model||!b->work||!b->resource||!gh_enemy_entry_model_has_registered_resource(b->model))return 0;
 const gh_enemy_entry*e=b->model->enemy_entry;const uint8_t*p=b->model->root.bytes;
 if(!e||!gh_enemy214_is_r608_entry(&e->request,b->work->room)||e->b.work!=b->work||e->object.view.bytes!=p||
    b->model->work!=b->work||b->resource!=e->resource.bytes||b->resource_bytes!=e->resource.file_extent||
    b->resource_bytes<0xbf8||p[0x17c3]>1||flags!=(p[0x17c3]?2u:0u)||half(p+0x2f4)!=0x6800||p[0x2f7]||
    p[0x1650]!=23||half(p+0x640)||rd(p+0x564)!=0x20a||b->borrowed_resource_owner||b->borrowed_resource_entry||
    b->borrowed_resource_pools||b->borrowed_resource_handle||b->borrowed_resource_snapshot_known)return 0;
 const unsigned phase=p[0x2f6];const size_t row=phase?0xbf0:0xbe8;
 if(phase!=0&&phase!=2&&phase!=4)return 0;
 return start==(phase==4?0x42800000u:0)&&blend==(phase==0?10u:phase==2?3u:0u)&&
  motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4);
}

/* EM06's registered R203 leader owns the 224A28/225E30 C1 rows.
 * This certificate does not select an attack or consume random numbers. */
int gh_actor_motion_r203_em0b_owner(const gh_actor_motion_bindings *b)
{
 return gh_actor_motion_r203_em0b_binding(b)&&(int16_t)half(b->model->root.bytes+0x54a)>0;
}

/* An interrupted C1 remains bound after the last point of HP is lost. */
int gh_actor_motion_r203_em0b_binding(const gh_actor_motion_bindings *b)
{
 if(gh_r403_em06_resource(b,0x20b))return 1;
 if(!b||!b->model||!b->work||b->work->room!=0x203||!b->resource||
    !gh_enemy_entry_model_has_registered_resource(b->model))return 0;
 const gh_actor_model*m=b->model;const gh_enemy_entry*e=m->enemy_entry;const uint8_t*p=m->root.bytes;
 if(!e||!p||m!=&e->initialize.model.model||m->root.size<0x1978||m->native_identity!=m||
    m->work!=b->work||e->b.work!=b->work||e->object.view.bytes!=p||
    e->request.object_kind!=0x206||e->request.dependency_kind!=0x20b||
    e->request.entry_number||e->request.appearance||e->request.flags!=0x80000||
    e->request.dependency_flags||!gh_enemy_stage2_is_cem00_entry(&e->request,0x203)||
    e->initialize.model.occurrence!=2||half(p+0x2fe)!=0x206||rd(p+0x564)!=0x20b||
    rd(p+0x1644)!=0x80000||half(p+0x1648)!=0x20b||rd(p+0x164c)||p[0x1650]||p[0x1651]||
    half(p+0x640)||rd(p+0x6ec)||
    b->resource!=e->resource.bytes||b->resource_bytes!=e->resource.file_extent||
    b->resource_bytes<0x1e20||b->borrowed_resource_owner||b->borrowed_resource_entry||
    b->borrowed_resource_pools||b->borrowed_resource_handle||b->borrowed_resource_snapshot_known)return 0;
 return 1;
}
/* Original R203 app12 entrants keep their own MD occurrence after
 * landing. EM08 uses224A28's two unarmed wind-up/chase rows. */
static int r203_partner_binding(const gh_actor_motion_bindings*b,unsigned dep,unsigned stamp)
{
 if(!b||!b->model||!b->work||b->work->room!=0x203||!b->resource||
    !gh_enemy_entry_model_has_registered_resource(b->model))return 0;
 const gh_actor_model*m=b->model;const gh_enemy_entry*e=m->enemy_entry;const uint8_t*p=m->root.bytes;
 if(!e||!p||m!=&e->initialize.model.model||m->native_identity!=m||m->root.size<0x1978||
    m->work!=b->work||e->b.work!=b->work||e->object.view.bytes!=p||
    !gh_enemy_stage2_is_cem00_entry(&e->request,0x203)||e->request.object_kind!=0x206||
    e->request.appearance!=12||e->request.dependency_flags||
    e->request.dependency_kind!=dep||e->request.entry_number!=stamp||e->initialize.model.occurrence!=(dep==0x208)||
    half(p+0x2fe)!=0x206||rd(p+0x564)!=e->request.dependency_kind||
    rd(p+0x1644)!=e->request.flags||half(p+0x1648)!=e->request.dependency_kind||rd(p+0x164c)||
    half(p+0x640)!=e->request.entry_number||p[0x1650]!=12||p[0x1651]!=e->request.entry_number||
    rd(p+0x6ec)||
    b->resource!=e->resource.bytes||b->resource_bytes!=e->resource.file_extent||b->resource_bytes<0x1e2c||
    b->borrowed_resource_owner||b->borrowed_resource_entry||b->borrowed_resource_pools||
    b->borrowed_resource_handle||b->borrowed_resource_snapshot_known)return 0;
 return 1;
}
int gh_actor_motion_r203_em08_binding(const gh_actor_motion_bindings*b)
{
 return gh_r403_em06_resource(b,0x208)||r203_partner_binding(b,0x208,1);
}
int gh_actor_motion_r203_em1c_binding(const gh_actor_motion_bindings*b)
{
 return (gh_r403_em06_resource(b,0x21c)||r203_partner_binding(b,0x21c,2))&&gh_enemy_entry_model_requests_weapon(b->model,0x366)&&
    !rd(b->model->root.bytes+0x6f0);
}
int gh_actor_motion_r203_em08_owner(const gh_actor_motion_bindings*b)
{
 return gh_actor_motion_r203_em08_binding(b)&&(int16_t)half(b->model->root.bytes+0x54a)>0;
}

int gh_actor_motion_r203_charge_owner(const gh_actor_motion_bindings*b)
{
 return gh_actor_motion_r203_em0b_owner(b)||gh_actor_motion_r203_em08_owner(b);
}

/* Damage is retained across the switch to an MD1 death C1. Walking
 * into 15/2B takes the original 3. 1B's 901 window doubles it. */
int gh_actor_motion_r203_partner_lethal(const uint8_t *p)
{
 const uint32_t power=rd(p+0x17b4);
 return (power==3||(power==6&&rd(p+0x564)==0x208))&&!half(p+0x54a)&&rd(p+0x17ac)&&rd(p+0x17ac)<=power;
}

#include "game_actor_motion_r203_shield_combo.h"
#include "game_actor_motion_r203_partner_air.h"
static int r203_partner_windup_parameters(const gh_actor_motion_bindings*b,size_t motion,
 size_t candidate,uint32_t start,uint32_t blend,uint16_t flags)
{
 const int shield=gh_actor_motion_r203_em1c_binding(b);
 if(!shield&&!gh_actor_motion_r203_em08_binding(b))return 0;
 const uint8_t*p=b->model->root.bytes;
 if(half(p+0x2f4)==2){
  if(start||blend!=5||p[0x2f6]>1||p[0x2f7]||p[0x17c3]>1||flags!=2u*p[0x17c3]||
     !gh_actor_motion_r203_partner_lethal(p))return 0;
  const unsigned base=shield?0x1338:0x1760;
  for(unsigned row=base;row<=base+8;row+=8)
   if(motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4))return 1;
  return 0;
 }
 if((int16_t)half(p+0x54a)<=0)return 0;
 if(shield&&(half(p+0x2f4)==0x6b00||half(p+0x2f4)==0x6c00)){
  if(start||blend!=10||p[0x2f6]||p[0x2f7]||p[0x17c3]>1||flags!=2u*p[0x17c3]||b->resource_bytes<0x13f8)return 0;
  return (motion==rd(b->resource+0x13e8)&&candidate==rd(b->resource+0x13ec))||
    (motion==rd(b->resource+0x13f0)&&candidate==rd(b->resource+0x13f4));
 }
 /*232010 uses the same original EM1C/EM44 reverse1200 pair. */
 if (gh_r803_shield_binding(b) && half(p + 0x2f4) == 0x4400) {
   if (start || blend != 3 || p[0x2f6] || p[0x2f7] || flags || b->resource_bytes < 0x120c)
     return 0;
   unsigned rank;
   const gh_enemy_entry *e = b->model->enemy_entry;
   if (gh_core_save_game_level_001fa010(e->b.save, e->b.boot_elf, e->b.boot_elf_bytes, &rank) || !rank ||
       rank > 5)
     return 0;
   return motion == rd(b->resource + 0x1200) &&
          candidate == rd(b->resource + (rank == 5 ? 0x1208 : 0x1204));
 }
 if((shield||gh_r803_shield_binding(b))&&half(p+0x2f4)==0x4b00){
  if(start||blend!=10||p[0x2f6]||p[0x2f7]||p[0x17c3]>1||flags!=2u*p[0x17c3]||b->resource_bytes<0x1550)return 0;
  unsigned rank;const gh_enemy_entry*e=b->model->enemy_entry;
  if(gh_core_save_game_level_001fa010(e->b.save,e->b.boot_elf,e->b.boot_elf_bytes,&rank)||!rank||rank>5)return 0;
  return motion==rd(b->resource+0x1544)&&candidate==rd(b->resource+(rank==5?0x154c:0x1548));
 }
 if(!start&&blend==10&&!p[0x2f6]&&!p[0x2f7]&&flags==(p[0x17c3]?2u:0u)&&
    (half(p+0x2f4)==0x6b00||half(p+0x2f4)==0x6c00)&&b->resource_bytes>=0x1ea8)
  return motion==rd(b->resource+0x1ea0)&&candidate==rd(b->resource+0x1ea4);
 if(start||blend!=3||half(p+0x2f4)!=0x1b00||p[0x2f7]||flags!=(p[0x17c3]?2u:0u))return 0;
 if(p[0x2f6]==4||p[0x2f6]==6){
  const size_t finish=p[0x2f6]==4?0x96c:0x1e2c;
  return finish+8<=b->resource_bytes&&motion==rd(b->resource+finish)&&candidate==rd(b->resource+finish+4);
 }
 if(p[0x2f6]!=0&&p[0x2f6]!=2)return 0;
 const size_t row=p[0x2f6]?0x1e20:0x1e14;
 return motion==rd(b->resource+row)&&(candidate==rd(b->resource+row+4)||candidate==rd(b->resource+row+8));
}

static int r203_em0b_attack_parameters(const gh_actor_motion_bindings*b,size_t motion,
 size_t candidate,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(!gh_actor_motion_r203_em0b_owner(b))return 0;
 const uint8_t*p=b->model->root.bytes;
 if(start||p[0x2f7]||flags!=(p[0x17c3]?2u:0u))return 0;
 const uint16_t state=half(p+0x2f4);
 size_t rows[3],count;
 if(state==0x1b00&&blend==3&&(p[0x2f6]==4||p[0x2f6]==6)){
  const size_t row=p[0x2f6]==4?0x96c:0x1e2c;
  return row+8<=b->resource_bytes&&motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4);
 }
 if(state==0x1b00&&blend==3&&(p[0x2f6]==0||p[0x2f6]==2)){
  rows[0]=p[0x2f6]?0x1e20:0x1e14;
  count=1;
 }else if(state==0x1f00&&blend==10&&!p[0x2f6]){
  rows[0]=0x1de4;
  rows[1]=0x1df0;
  count=2;
 }else if(state==0x1500&&blend==10&&!p[0x2f6]){
  rows[0]=0x1db4;
  rows[1]=0x1dfc;
  rows[2]=0x1e08;
  count=3;
 }else return 0;
 for(size_t i=0;i<count;++i){
  const size_t r=rows[i];
  if(r+12>b->resource_bytes)return 0;
  if(motion==rd(b->resource+r)&&(candidate==rd(b->resource+r+4)||candidate==rd(b->resource+r+8)))return 1;
 }
 return 0;
}

#include "game_actor_motion_r406_ranged.h"
#include "game_actor_motion_em42_hold.h"
#include "game_actor_motion_r507_em42.h"
#include "game_actor_motion_r806_melee.h"
#include "game_actor_motion_r806_phase8d.h"
#include "game_actor_motion_em08_em60_melee.h"
#include "game_actor_motion_em60_charge1a.h"
#include "game_actor_motion_r806_combo16.h"
#include "game_actor_motion_r203_shield_guard.h"
#include "game_actor_motion_r203_shield_combo.h"
#include "game_actor_motion_r203_shield48.h"
#include "game_actor_motion_r206_body.h"
#include "game_actor_motion_r203_shield_step.h"
/* 21BA1C opens the same four EM10 strikes on either side. The
 * mirrored invocation starts at frame zero and carries flag 2. */
static int em10_strike_parameters(const gh_actor_motion_bindings *b, size_t motion, size_t sequence,
                                  uint32_t start, uint32_t blend, uint16_t flags)
{
  const gh_actor_model *m = b->model;
  if (!b->work || b->work->room != 0x400 || !m->root.bytes || m->root.size < 0x186c || !m->enemy_entry ||
      start || blend != 10 || !gh_enemy_entry_model_has_registered_resource(m))
    return 0;
  const gh_enemy_entry *e = m->enemy_entry;
  const uint8_t *p = m->root.bytes;
  unsigned md;
  if (m != &e->initialize.model.model || m->work != b->work || p != e->object.view.bytes ||
      !gh_enemy_r400_em10_model(&e->request, rd(p + 0x564), &md) || md != 1 ||
      e->initialize.model.occurrence != md || p[0x2f6]>1 || p[0x2f7] ||
      (half(p+0x2f4)!=0x1500 && half(p+0x2f4)!=0x4500) || p[0x17c3] > 1 ||
      flags != 2u * p[0x17c3] || !b->resource || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->resource_bytes < 0x1170 ||
      b->borrowed_resource_owner || b->borrowed_resource_handle)
    return 0;
  if (half(p + 0x2f4) == 0x4500)
    return gh_attack_pair_at(b->resource, b->resource_bytes, motion, sequence, 0x1134, 0) ||
           gh_attack_pair_at(b->resource, b->resource_bytes, motion, sequence, 0x1158, 0);
  return gh_high_attack_row(b->resource, b->resource_bytes, motion, sequence) != 0;
}

/* 436690[2] -> 218D04. The ship preview and the live boarding wave
 * use the same SetEm rows. Select on the post-exchange dependency. */
static unsigned r501_deck_native_row(const gh_actor_motion_bindings *b, unsigned *sequence, int walking)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !sequence || !b->work || b->work != m->work || b->work->room != 0x501 || e->b.work != b->work ||
      m != &e->initialize.model.model || !gh_enemy_entry_model_has_registered_resource(m) ||
      e->request.object_kind != 0x21c || e->request.appearance != 24 ||
      !gh_enemy_stage5_is_cem00_entry(&e->request, 0x501) || m->root.size < 0x17c4 || !m->root.bytes ||
      m->root.bytes != e->object.view.bytes || !e->resource.file_extent_known ||
      e->resource.file_extent > e->resource.size || !b->resource || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  if (p[0x1650] != 24 || p[0x1651] != e->request.entry_number ||
      half(p + 0x640) != e->request.entry_number || (walking && rd(p + 0x16c4) != 2) || rd(p + 0x6ec) || rd(p + 0x6f0) ||
      p[0x17c3] > 1)
    return 0;
  uint32_t dep = e->request.dependency_kind;
  unsigned exchange = 0, row;
  gh_enemy_texture_exchange_selection_002082c0(dep, e->request.dependency_flags, &exchange, &dep);
  if (rd(p + 0x564) != dep)
    return 0;
  switch (dep) {
  case 0x201:
  case 0x228:
  case 0x22b:
    row = 0xc0;
    break;
  case 0x202:
  case 0x203:
  case 0x216:
  case 0x229:
  case 0x22a:
  case 0x24b:
    row = 0x660;
    break;
  case 0x248:
  case 0x24c:
    row = 0x10c0;
    break;
  default:
    return 0;
  }
  *sequence = row + ((dep == 0x228 || dep == 0x22b) ? 8 : 4);
  return b->resource_bytes >= *sequence + 4 ? row : 0;
}
unsigned gh_r501_deck_walk_row(const gh_actor_motion_bindings *b, unsigned *sequence)
{
  const unsigned row = r501_deck_native_row(b, sequence, 1);
  if (!row)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const gh_enemy_actor *a = gh_enemy_actor_motion_owner(b->model);
  if (a && a->stage == 13 && gh_enemy_entry_model_requests_weapon(b->model, 0x368)) {
    const gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon(&a->timers);
    gh_object_view resource;
    if (gh_registered_equipment_owner(e, held, 0x368) &&
        gh_registered_equipment_resource(held->weapon, &resource)) {
      *sequence = 0x4bc;
      return 0x4b8;
    }
  }
  return row;
}
int gh_r501_deck_native_binding(const gh_actor_motion_bindings *b)
{
  unsigned sequence = 0;
  return r501_deck_native_row(b, &sequence, 0) != 0;
}
/* The real flag10 OM368 is attached by the existing weapon initializer.
 * Authenticate its typed parent and source before the native +6EC override. */
static int r501_deck_368_parameters(const gh_actor_motion_bindings *b, size_t motion, size_t sequence,
                                    uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r501_deck_native_binding(b) || flags)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  /* reaction_move is scoped to callbacks. Match the actor-owned motion
   * before inspecting the live attachment during an ordinary AI call. */
  const gh_enemy_actor *a = gh_enemy_actor_motion_owner(b->model);
  if (!a || a->stage != 13 ||
      a->motion.motion.b.model != b->model || a->motion.motion.b.resource != b->resource ||
      !gh_enemy_entry_model_requests_weapon(b->model, 0x368) || a->timers.loose ||
      a->timers.room_weapon_handle || a->timers.room_weapon_factory || a->timers.room_weapon_stage)
    return 0;
  const gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon(&a->timers);
  gh_object_view resource;
  if (!gh_registered_equipment_owner(e, held, 0x368) ||
      !gh_registered_equipment_resource(held->weapon, &resource))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const float sample = (float)(7u - (e->request.entry_number & 7u));
  uint32_t sample_bits;
  memcpy(&sample_bits, &sample, 4);
  /*21FE60 starts armed phase2;221F1C binds the shared4C0
   * windup, followed by2227xx's4CC and4E0 continuation. */
  if (half(p + 0x2f4) == 0x1600 && !p[0x2f7] && !start && p[0x2f6] >= 2 && p[0x2f6] <= 7) {
    const unsigned phase = p[0x2f6], row = phase <= 3 ? 0x4c0 : phase <= 5 ? 0x4cc : 0x4e0;
    return blend == (phase <= 3 ? 5u : 2u) && motion == rd(b->resource + row) &&
           (sequence == rd(b->resource + row + 4) || (phase <= 3 && sequence == rd(b->resource + row + 8)));
  }
  if (half(p + 0x2f4) == 0x100 && p[0x2f6] <= 1 && !p[0x2f7] && !blend && start == sample_bits)
    return motion == rd(b->resource + 0x44c) && sequence == rd(b->resource + 0x450);
  if (half(p + 0x2f4) == 0x100 && p[0x2f6] >= 2 && p[0x2f6] <= 3 && !p[0x2f7] && !start && blend == 10)
    return motion == rd(b->resource + 0x7b4) && sequence == rd(b->resource + 0x7b8);
  if (!half(p + 0x2f4) && p[0x2f6] <= 3 && !p[0x2f7] && !start && blend == 10) {
    const unsigned row = p[0x2f6] >= 2 ? 0x454 : 0x44c;
    return motion == rd(b->resource + row) && sequence == rd(b->resource + row + 4);
  }
  return 0;
}
/* 240548 indexes 43C240 and 43C420 by the exchanged dependency.
 * The MD2 entries have a separate fall/landing pair. */
unsigned gh_r501_deck_jump_row(const gh_actor_motion_bindings *b)
{
  unsigned seq = 0;
  if (!gh_r501_deck_walk_row(b, &seq))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (half(p + 0x2f4) != 0x7500 || p[0x2f6] > 3 || p[0x2f7])
    return 0;
  const unsigned dep = rd(p + 0x564);
  const unsigned row = dep == 0x248 || dep == 0x24c ? 0x110c : 0x104;
  return b->resource_bytes >= row + 16 ? row : 0;
}
static int r501_deck_walk_parameters(const gh_actor_motion_bindings *b, size_t motion, size_t candidate,
                                     uint32_t start, unsigned blend, uint16_t flags)
{
  if(r501_deck_368_parameters(b,motion,candidate,start,blend,flags))return 1;
  if (start || (blend != 10 && blend != 3) || !b || !b->work || b->work->room != 0x501)
    return 0;
  if (blend == 3) {
    const unsigned jump = gh_r501_deck_jump_row(b);
    if (!jump)
      return 0;
    const uint8_t *p = b->model->root.bytes;
    const unsigned at = jump + (p[0x2f6] >= 2 ? 8 : 0);
    return flags == 2u * p[0x17c3] && motion == rd(b->resource + at) &&
           candidate == rd(b->resource + at + 4);
  }
  unsigned seq = 0, row = gh_r501_deck_walk_row(b, &seq);
  if (row && blend == 10 && !flags && (rd(b->model->root.bytes + 0x2f4) & 0xffffu) == 0 &&
      b->model->root.bytes[0x2f6] <= 3 && !b->model->root.bytes[0x2f7]) {
    const unsigned idle =
        gh_enemy_home_row(rd(b->model->root.bytes + 0x564), b->model->root.bytes[0x2f6] >= 2, 1, 0);
    if (idle && motion == rd(b->resource + idle) && candidate == rd(b->resource + idle + 4))
      return 1;
  }
  const uint8_t *deck_p = b->model->root.bytes;
  if (row && blend == 10 && !flags && half(deck_p + 0x2f4) == 0x1600 && deck_p[0x2f6] <= 1 &&
      !deck_p[0x2f7]) {
    const gh_enemy_actor *a = gh_enemy_actor_motion_owner(b->model);
    const unsigned dep = rd(deck_p + 0x564);
    if (a && a->stage == 13 &&
        !gh_enemy_timers_weapon_kind(&a->timers) &&
        (dep == 0x202 || dep == 0x203 || dep == 0x216 || dep == 0x229 || dep == 0x22a || dep == 0x24b)) {
      const unsigned rows[] = {0x6c4, 0x700, 0x724};
      for (unsigned i = 0; i < 3; i++) {
        const unsigned at = rows[i];
        if ((at == 0x700 && dep != 0x22a) || (at == 0x724 && dep != 0x24b) || (at == 0x6c4 && dep == 0x24b))
          continue;
        if (motion == rd(b->resource + at) &&
            (candidate == rd(b->resource + at + 4) ||
             candidate == rd(b->resource + (at == 0x700 ? 0x6cc : at + 8))))
          return 1;
      }
    }
  }
  if (row && blend == 10 && !flags && half(deck_p + 0x2f4) == 0x900 && deck_p[0x2f6] <= 1 &&
      deck_p[0x2f7] <= 2) {
    const gh_enemy_actor *a = gh_enemy_actor_motion_owner(b->model);
    const int attached = a && gh_enemy_timers_weapon_kind(&a->timers) == 0x368;
    if (a && a->stage == 13)
      for (unsigned side = 0; side < 2; side++) {
        const unsigned at = gh_enemy_sidestep_row(rd(deck_p + 0x564), side, attached);
        if (motion == rd(b->resource + at) && candidate == rd(b->resource + at + 4))
          return 1;
      }
  }
  if (row && blend == 10 && !flags && half(deck_p + 0x2f4) == 0x500 && deck_p[0x2f6] <= 1 &&
      !deck_p[0x2f7]) {
    const gh_enemy_actor *a = gh_enemy_actor_motion_owner(b->model);
    const int attached = a && gh_enemy_timers_weapon_kind(&a->timers) == 0x368;
    const unsigned creep = gh_enemy_home_row(rd(deck_p + 0x564), 1, 0, attached);
    if (a && a->stage == 13 && creep &&
        motion == rd(b->resource + creep) && candidate == rd(b->resource + creep + 4))
      return 1;
  }
  if (row && blend == 10 && !flags && half(deck_p + 0x2f4) == 0x600 && deck_p[0x2f6] <= 1 &&
      !deck_p[0x2f7] && motion == rd(b->resource + row) && candidate == rd(b->resource + row + 4))
    return 1;
  return row && rd(b->model->root.bytes + 0x2f4) == 0x1300 && flags == 2u * b->model->root.bytes[0x17c3] &&
         motion == rd(b->resource + row) && candidate == rd(b->resource + seq);
}
static int later_appearance24_motion(const gh_actor_motion_bindings *b, size_t motion, size_t sequence,
                                    uint32_t start, unsigned blend, uint16_t flags)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || m->work != b->work || m != &e->initialize.model.model ||
      !gh_enemy_entry_model_has_registered_resource(m) ||
      !((b->work->room==0x604&&e->request.object_kind==0x225&&
         gh_enemy_stage6_is_cem00_entry(&e->request,0x604)) ||
        (b->work->room==0x702&&e->request.object_kind==0x21e&&
         gh_enemy_stage7_is_cem00_entry(&e->request,0x702)) ||
        (b->work->room == 0x701 && e->request.object_kind == 0x21d && e->request.dependency_kind == 0x225 &&
         gh_enemy_stage7_is_cem00_entry(&e->request, 0x701)) ||
        (b->work->room == 0x607 && e->request.object_kind == 0x242 &&
         gh_enemy_stage6_is_cem00_entry(&e->request, 0x607)) ||
        gh_enemy_stage5_is_cem00_entry(&e->request, b->work->room)) ||
      e->request.appearance != 24 || m->root.size < 0x1652 || m->root.bytes[0x1650] != 24 ||
      half(m->root.bytes + 0x640) != e->request.entry_number || e->object.view.bytes != m->root.bytes ||
      rd(m->root.bytes + 0x2f4) != 0x100 || b->borrowed_resource_handle || b->borrowed_resource_owner ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent || blend || flags)
    return 0;
  const float sample = (float)(7u - (e->request.entry_number & 7u));
  unsigned txe = 0;
  uint32_t runtime = e->request.dependency_kind;
  gh_enemy_texture_exchange_selection_002082c0(runtime, e->request.dependency_flags, &txe, &runtime);
  const unsigned offset = gh_enemy_appearance24_offset_0020fec8(runtime);
  return offset && rd(m->root.bytes + 0x564) == runtime && e->resource.file_extent >= offset + 8 &&
         start == rd((const uint8_t *)&sample) && motion == rd(b->resource + offset) &&
         sequence == rd(b->resource + offset + 4);
}

#include "game_actor_motion_mixed_app35.h"
#include "game_actor_motion_r805_arrival.h"
#include "game_actor_motion_r701_walk.h"
#include "game_actor_motion_r600_initial_melee.h"
#include "game_actor_motion_r301_cannon_wait.h"
#include "game_actor_motion_r600_mount.h"
#include "game_actor_motion_r607_lighter.h"
#include "game_actor_motion_r607_3b7.h"
#include "game_actor_motion_r603_attack.h"
#include "game_actor_motion_r301_em70_home.h"
#include "game_actor_motion_r301_em71_pair.h"
#include "game_actor_motion_r301_em71_grab.h"
#include "game_actor_motion_r301_em71_turn.h"
#include "game_actor_motion_r603_chase.h"
#include "game_actor_motion_r301_em70_dash3f.h"
#include "game_actor_motion_r603_pair3e.h"
#include "game_actor_motion_r603_pair3d.h"
#include "game_actor_motion_r701_em26_pair.h"
#include "game_actor_motion_r700_em0f64.h"
#include "game_enemy_r704.h"
#include "game_actor_motion_r703_sidestep.h"
#include "game_actor_motion_em1f_clone.h"

static int r703_em1f_attack_parameters(const gh_actor_motion_bindings *b, size_t motion, size_t sequence,
                                       uint32_t start, unsigned blend, uint16_t flags)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x703 || m->work != b->work ||
      !gh_enemy_entry_is_em1f_combatant(e) || e->request.dependency_kind != 0x21f ||
      m != &e->initialize.model.model || !gh_enemy_entry_model_has_registered_resource(m) ||
      !m->root.bytes || m->root.size < 0x17c4 || e->object.view.bytes != m->root.bytes ||
      (half(m->root.bytes + 0x2f4) != 0x1500 && half(m->root.bytes + 0x2f4) != 0x1600) || m->root.bytes[0x2f6] > 1 || m->root.bytes[0x2f7] ||
      m->root.bytes[0x17c3] > 1 || flags != 2u * m->root.bytes[0x17c3] || start || blend != 10 ||
      b->borrowed_resource_owner || b->borrowed_resource_handle || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->resource_bytes < 0x35b8)
    return 0;
  static const unsigned rows[] = {0x3514, 0x3520, 0x352c, 0x3564, 0x35ac,0x3550,0x3570};
  for (unsigned i = 0; i < 7; i++) {
    const uint8_t *r = b->resource + rows[i];
    if ((i>=5)==(half(m->root.bytes+0x2f4)==0x1600) && motion == rd(r) && (sequence == rd(r + 4) || sequence == rd(r + 8)))
      return 1;
  }
  return 0;
}

int gh_actor_motion_parameters_supported(const gh_actor_motion_bindings *b,size_t motion,
size_t candidate,uint32_t start,uint32_t blend,uint16_t flags)
{
  /* An ordinary MD1 rise is a claimed call domain, not a successful
   * optional backend. A bad row/receipt must not reach the zero-flag
   * generic capability at the end of this function. */
  if (b && b->model && b->model->root.bytes && b->model->root.size > 0x2f7 &&
      half(b->model->root.bytes + 0x2f4) == 0xd01 && registered_arena_md1_resource(b))
    return registered_arena_md1_reaction_parameters(b, motion, candidate, start, blend, flags);
  /* 214BD8 supplies a paired motion and sequence. For this owner a
   * different motion must not fall through to the zero-flag backend. */
  if (b && b->model && b->model->root.bytes && b->model->root.size >= 0x1978 &&
      half(b->model->root.bytes + 0x2f4) == 0x900 && gh_unarmed_motion_actor(b)) {
    const uint8_t *p = b->model->root.bytes;
    return !start && blend == 10 && flags == 2u * p[0x17c3] && p[0x2f6] <= 1 && p[0x2f7] <= 2 &&
           gh_bound_sidestep_row(b, motion, candidate, 0);
  }
  if (b && b->model && b->model->root.bytes && b->model->root.size >= 0x1978) {
    const uint8_t *p = b->model->root.bytes;
    const unsigned state = half(p + 0x2f4);
    /* A phase-zero own turn chooses its side in Move. Reject a mixed
     * pair here, including when the mirror flag is zero. Equipped actors
     * and borrowed animations have independent motion providers. */
    if (state == 0x800 && !p[0x2f6]) {
      const gh_enemy_entry *entry = b->model->enemy_entry;
      const gh_enemy_actor *owner = gh_enemy_actor_from_entry(entry);
      if (owner && owner->stage == 13 && gh_motion_hands_empty(owner, p) && !b->borrowed_resource_owner &&
          !b->borrowed_resource_entry && !b->borrowed_resource_pools && !b->borrowed_resource_handle &&
          !b->borrowed_resource_snapshot_known) {
        gh_enemy_turn_rows rows;
        if (gh_enemy_turn_rows_00214298(entry->b.boot_elf, entry->b.boot_elf_bytes, rd(p + 0x564), p[0x2f7],
                                        rd(p + 0x16d4), &rows))
          return 0;
        if (gh_enemy_md2_turn(rows))
          return !start && blend == 5 && p[0x2f7] <= 1 && flags == 2u * p[0x17c3] &&
                 gh_unarmed_motion_actor(b) == owner && motion_part_links_valid(b->model) &&
                 gh_enemy_turn_pair(b, rows, motion, candidate);
      }
    }
    /* 234D30 phase zero issues an own-resource grab. Retained clips,
     * borrowed holds, shield and distance-dependent providers have
     * different entry conditions. */
    if (state == 0x4b00 && !p[0x2f6]) {
      const gh_enemy_entry *entry = b->model->enemy_entry;
      const gh_enemy_actor *actor = gh_enemy_actor_from_entry(entry);
      if (actor && actor->stage == 13 && gh_motion_hands_empty(actor, p)) {
        const unsigned label =
            gh_enemy_grab_target_00234da8(entry->b.boot_elf, entry->b.boot_elf_bytes, rd(p + 0x564));
        if (!label || gh_unarmed_motion_actor(b) != actor)
          return 0;
        if (!gh_enemy_grab_variable_row(label)) {
          const gh_enemy_grab_start plan = gh_enemy_grab_layout(label, 0, 0, 0);
          if (!plan.row || plan.row > b->resource_bytes ||
              b->resource_bytes - plan.row < (plan.fixed_sequence ? 8u : 12u))
            return 0;
          /* A pending AI change can leave another complete pair playing.
           * Only a request for a grab component belongs to this call. */
          const uint8_t *pair = b->resource + plan.row;
          if (motion == rd(pair) || candidate == rd(pair + 4) ||
              (!plan.fixed_sequence && candidate == rd(pair + 8)))
            return !start && blend == 10 && flags == 2u * p[0x17c3] && p[0x2f7] == (label == 0x2354e4) &&
                   gh_enemy_grab_pair(b->resource, b->resource_bytes, motion, candidate, plan) &&
                   (!flags || motion_part_links_valid(b->model));
        }
      }
    }
    /* Walk, approach and chase bind a new animation in phase zero.
     * The previous clip may still be playing when the selector writes the
     * new action. The issuer checks that earlier call before releasing it.
     * Equipment has separate ownership and override rules. */
    if ((state == 0x500 || state == 0x600 || state == 0x700) && !p[0x2f6]) {
      const gh_enemy_entry *entry = b->model->enemy_entry;
      const gh_enemy_actor *actor = gh_enemy_actor_from_entry(entry);
      if (actor && actor->stage == 13 && gh_motion_hands_empty(actor, p)) {
        if (gh_unarmed_motion_actor(b) != actor || start || blend != 10 || flags != 2u * p[0x17c3] ||
            p[0x2f7] > (state == 0x700))
          return 0;
        const unsigned dep = rd(p + 0x564);
        unsigned row;
        int alternate = 0;
        if (state == 0x700) {
          row = gh_enemy_chase_motion_row_00213ea8(dep);
        } else {
          float range;
          memcpy(&range, p + 0x618, sizeof(range));
          if (!isfinite(range) || range < 0 || !motion_part_links_valid(b->model))
            return 0;
          if (state == 0x500) {
            gh_enemy_stride_plan plan;
            if (gh_enemy_stride_plan_002130c8(entry->b.boot_elf, entry->b.boot_elf_bytes, dep, range,
                                              &plan))
              return 0;
            row = plan.motion;
            alternate = plan.choose_variant;
          } else {
            gh_enemy_approach_plan plan;
            if (gh_enemy_approach_00213768(entry->b.boot_elf, entry->b.boot_elf_bytes, dep, rd(p + 0x16d4),
                                           &plan))
              return 0;
            row = plan.row;
            alternate = plan.choose_sequence && range > 64.0f;
          }
        }
        return gh_enemy_motion_pair_at(b->resource, b->resource_bytes, motion, candidate, row, 4) ||
               (alternate &&
                gh_enemy_motion_pair_at(b->resource, b->resource_bytes, motion, candidate, row, 8));
      }
    }
    /* 23C344 and 23D134 issue recovery in phase zero. Phase one can
     * retain a different animation after an interruption. */
    if ((state == 0x6b00 || state == 0x6c00) && !p[0x2f6]) {
      const gh_enemy_entry *entry = b->model->enemy_entry;
      const gh_enemy_actor *actor = gh_enemy_actor_from_entry(entry);
      const int six_c = state == 0x6c00;
      gh_enemy_wait_plan plan;
      if (actor && actor->stage == 13 && gh_motion_hands_empty(actor, p) &&
          gh_enemy_unarmed_wait_plan(entry->b.boot_elf, entry->b.boot_elf_bytes, rd(p + 0x564), six_c,
                                     p[0x2f7], &plan)) {
        return !start && blend == 10 && flags == 2u * p[0x17c3] && gh_unarmed_motion_actor(b) == actor &&
               gh_enemy_wait_bound(&plan, b->resource, b->resource_bytes, motion, candidate) != 0;
      }
    }
  }
  /* 21A5C4 only issues 21F658 in phase zero. Phase one jumps to
   * 21F7D8 and consumes the existing sample, which can outlast the
   * action that issued it. Do not infer a new attack from that state.
   * The active dependency selects the directory, the registered
   * model retains its own physical MD occurrence. */
  if (b && b->model && b->model->root.bytes && b->model->root.size >= 0x1978 &&
      half(b->model->root.bytes + 0x2f4) == 0x1500 && !b->model->root.bytes[0x2f6]) {
    const uint8_t *p = b->model->root.bytes;
    const unsigned dependency = rd(p + 0x564);
    const gh_md0_attack_set md0 = gh_md0_unarmed_directory(dependency);
    const int standard = gh_md1_attack_family(dependency) == GH_MD1_STANDARD;
    const gh_enemy_actor *actor = gh_enemy_actor_from_entry(b->model->enemy_entry);
    if ((md0 != GH_MD0_NONE || standard) && actor && actor->stage == 13 && gh_motion_hands_empty(actor, p)) {
      if (gh_unarmed_motion_actor(b) != actor || start || blend != 10 || flags != 2u * p[0x17c3] ||
          p[0x2f7])
        return 0;
      if (md0 != GH_MD0_NONE)
        return gh_md0_attack_row(b->resource, b->resource_bytes, motion, candidate, md0) != 0;
      return gh_md1_issued_attack(b->resource, b->resource_bytes, motion, candidate, GH_MD1_STANDARD,
                                  NULL) != NULL;
    }
  }
  /* 25E790 binds one of two standing-death pairs before 25EC50.
   * A mirrored unarmed MD0 or MD1 has the same rows as its opposite
   * facing. Match the selected resource, start, blend and mirror. */
  if (b && b->model && b->model->root.bytes && b->model->root.size > 0x17c3 &&
      rd(b->model->root.bytes + 0x2f4) == 2 && !half(b->model->root.bytes + 0x54a) &&
      gh_enemy_entry_model_is_default_counter(b->model) &&
      gh_enemy_entry_model_has_registered_resource(b->model) && !b->borrowed_resource_owner &&
      !b->borrowed_resource_entry && !b->borrowed_resource_pools && !b->borrowed_resource_handle &&
      !b->borrowed_resource_snapshot_known &&
      (registered_unarmed_resource(b, 0x200, 0, 0x348) ||
       registered_unarmed_resource(b, 0x203, 1, 0x348))) {
    const uint8_t *p = b->model->root.bytes;
    if (motion == rd(b->resource + 0x338) || motion == rd(b->resource + 0x340))
      return !start && blend == 5 && flags == 2u * p[0x17c3] &&
             ((motion == rd(b->resource + 0x338) && candidate == rd(b->resource + 0x33c)) ||
              (motion == rd(b->resource + 0x340) && candidate == rd(b->resource + 0x344)));
  }
  if(b&&gh_om359_registered_owner(b->model,NULL))
    return gh_om359_parameters(b,motion,candidate,start,blend,flags);
  /* An unmirrored call has the same paired MOT/SEQ requirement as
     * arena_md2_mirror_pair. Do not let a crossed ACC/AD4 pair through
     * the default unmirrored backend. */
  if (!flags && b && b->work && b->work->room == 0x103 && gh_actor_motion_arena_md2_standing_death(b) &&
      (motion == rd(b->resource + 0xacc) || motion == rd(b->resource + 0xad4))) {
    const size_t row = motion == rd(b->resource + 0xacc) ? 0xacc : 0xad4;
    return !start && blend == 5 && !b->model->root.bytes[0x17c3] && candidate == rd(b->resource + row + 4);
  }
  if (gh_r103_twin_dead_parameters(b, motion, candidate, start, blend, flags))
    return 1;
  if (!start && blend == 5 && gh_r200_square_resource(b)) {
    const uint8_t *p = b->model->root.bytes;
    if (half(p + 0x2f4) == 0x800 && p[0x2f6] <= 1 && p[0x2f7] <= 1 && rd(p + 0x17b4) == 20 &&
        rd(p + 0x17ac) == (uint32_t)half(p + 0x54a) + 20u && flags == 2u * p[0x17c3]) {
      return (rd(b->resource + 0x67c) == motion && rd(b->resource + 0x680) == candidate) ||
             (rd(b->resource + 0x684) == motion && rd(b->resource + 0x688) == candidate);
    }
  }
  if (!start && blend == 10 && gh_r200_square_resource(b)) {
    const uint8_t *p = b->model->root.bytes;
    if (half(p + 0x2f4) == 0x300 && !p[0x2f7] && p[0x2f6] <= 3 && rd(p + 0x16c4) == 6 && !rd(p + 0x6ec) &&
        rd(p + 0x17b4) == 20 && rd(p + 0x17ac) == (uint32_t)half(p + 0x54a) + 20u) {
      const size_t row = gh_enemy_home_row(0x202, p[0x2f6] >= 2, 0, 0);
      return flags == 2u * p[0x17c3] && rd(b->resource + row) == motion &&
             rd(b->resource + row + 4) == candidate;
    }
    if (half(p + 0x2f4) == 0x1300 && !p[0x2f7] && p[0x2f6] <= 1 && rd(p + 0x16c4) == 6 && !rd(p + 0x6ec) &&
        rd(p + 0x17b4) == 20 && rd(p + 0x17ac) == (uint32_t)half(p + 0x54a) + 20u)
      return flags == 2u * p[0x17c3] && rd(b->resource + 0x660) == motion &&
             rd(b->resource + 0x664) == candidate;
    if (half(p + 0x2f4) == 0xd01 && !p[0x2f7] && p[0x2f6] <= 1 && rd(p + 0x17b4) == 20 &&
        rd(p + 0x17ac) == (uint32_t)half(p + 0x54a) + 20u) {
      return ordinary_rise_parameters(b, motion, candidate, start, blend, flags, 1);
    }
  }
  if (!start && blend == 3 && gh_r200_square_resource(b)) {
    const uint8_t *p = b->model->root.bytes;
    if (half(p + 0x2f4) == 0x801 && p[0x2f7] == 2 && p[0x2f6] <= 4 && !(p[0x2f6] & 1) &&
        rd(p + 0x17b4) == 20 && rd(p + 0x17ac) == (uint32_t)half(p + 0x54a) + 20u) {
      const size_t row = 0x5b8u + 4u * p[0x2f6];
      return flags == 2u * p[0x17c3] && rd(b->resource + row) == motion &&
             rd(b->resource + row + 4) == candidate;
    }
  }
  /* 442670[200] ->2581FC and 442860[200] ->25886C.
   * Keep the actual paid MD0 source and 276468 mirror. */
  if (!start && gh_actor_motion_registered_arena_md0_counter(b) && b->resource_bytes == 5274560u) {
    const uint8_t *p = b->model->root.bytes;
    if (half(p + 0x2f4) == 0xf01 && !p[0x2f7] && p[0x17c3] <= 1 && gh_r103_md0_stun_paid(b) &&
        !rd(p + 0x708) && flags == 2u * p[0x17c3] &&
        ((!p[0x2f6] && blend == 3) || (p[0x2f6] == 8 && blend == 10))) {
      const size_t row = p[0x2f6] == 8 ? 0x98u : 0x5f0u;
      return motion == rd(b->resource + row) && candidate == rd(b->resource + row + 4);
    }
  }
  if (gh_r103_jump_air_parameters(b, motion, candidate, start, blend, flags))
    return 1;
  if (b && b->model && b->work && b->work->room == 0x402 && gh_r402_short_lender(b->model) &&
      b->resource == b->model->enemy_entry->resource.bytes && b->resource_bytes == 4351616u) {
    const uint8_t *p = b->model->root.bytes;
    if (rd(p + 0x2f4) % 0x10000u == 0x101 && p[0x2f6] <= 1 && !p[0x2f7] && !p[0x17c3] && !start &&
        blend == 2 && !flags && rd(p + 0x17b4) == 10 && rd(p + 0x17ac) == (unsigned)half(p + 0x54a) + 10u) {
      for (unsigned row = 0x2e0; row <= 0x2e8; row += 8)
        if (motion == rd(b->resource + row) && candidate == rd(b->resource + row + 4))
          return 1;
    }
  }

  if (b && b->work && b->work->room == 0x400 && b->model && b->model->enemy_entry) {
    const gh_enemy_entry *e = b->model->enemy_entry;
    const uint8_t *p = b->model->root.bytes;
    unsigned md = 0;
    if (p && b->model == &e->initialize.model.model &&
        gh_enemy_entry_model_has_registered_resource(b->model) &&
        gh_enemy_r400_em10_model(&e->request, rd(p + 0x564), &md) && md == 1 && !e->request.flags &&
        rd(p + 0x564) == 0x248 && e->initialize.model.occurrence == md &&
        b->resource == e->resource.bytes && b->resource_bytes == 3634176u && half(p + 0x2f4) == 0x101 &&
        p[0x2f6] <= 1 && !p[0x2f7] && !p[0x17c3] && !start && blend == 2 && !flags &&
        rd(p + 0x17b4) == 10 && rd(p + 0x17ac) == (unsigned)half(p + 0x54a) + 10u) {
      for (unsigned row = 0x1248; row <= 0x1250; row += 8)
        if (motion == rd(b->resource + row) && candidate == rd(b->resource + row + 4))
          return 1;
    }
  }
  if (b && !start && blend == 5 && gh_em60_ranged23_resource(b) &&
      half(b->model->root.bytes + 0x2f4) == 0x0800 && b->model->root.bytes[0x2f7] <= 1 &&
      b->model->root.bytes[0x17c3] <= 1 && flags == 2u * b->model->root.bytes[0x17c3] &&
      ((motion == rd(b->resource + 0x3068) && candidate == rd(b->resource + 0x306c)) ||
       (motion == rd(b->resource + 0x3070) && candidate == rd(b->resource + 0x3074))))
    return 1;
  if (b && gh_em08_em60_melee_family(b) == 0x260 && !start && blend == 5 && !flags &&
      b->model->root.bytes && half(b->model->root.bytes + 0x2f4) == 0x1600 &&
      b->model->root.bytes[0x2f6] >= 2 && b->model->root.bytes[0x2f6] <= 3 &&
      !b->model->root.bytes[0x2f7] && !b->model->root.bytes[0x17c3] && motion == rd(b->resource + 0x30e4) &&
      (candidate == rd(b->resource + 0x30e8) || candidate == rd(b->resource + 0x30ec)))
    return 1;
  if (b && gh_em08_em60_melee_family(b) == 0x260 && !start && blend == 2 && !flags &&
      b->model->root.bytes && half(b->model->root.bytes + 0x2f4) == 0x1600 &&
      b->model->root.bytes[0x2f6] >= 4 && b->model->root.bytes[0x2f6] <= 7 &&
      !b->model->root.bytes[0x2f7] && !b->model->root.bytes[0x17c3]) {
    const unsigned row = b->model->root.bytes[0x2f6] < 6 ? 0x30f0 : 0x30fc;
    if (motion == rd(b->resource + row) && (candidate == rd(b->resource + row + 4) ||
                                            (row == 0x30f0 && candidate == rd(b->resource + row + 8))))
      return 1;
  }
 if(gh_r607_3b7_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r607_lighter_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r603_pair3d_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r603_pair3e_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r603_pair_getup_parameters(b,motion,candidate,start,blend,flags))return 1;
 if (gh_r301_em70_after_shot_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r301_em70_home_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r301_em71_idle_parameters(b,motion,candidate,start,blend,flags)||
    gh_r301_em71_mirrored_chase(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r301_em71_wait_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r301_em71_pair_enemy_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r301_em71_grab_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r301_em71_turn_parameters(b,motion,candidate,start,blend,flags))return 1;
 if (gh_r301_em70_dash3f_parameters(b,motion,candidate,start,blend,flags)||gh_r603_attack_parameters(b, motion, candidate, start, blend, flags))
   return 1;
 if(b&&gh_r700_wave_walk_binding(b)&&
    (b->model->enemy_entry->request.dependency_kind==0x20f||
     b->model->enemy_entry->request.dependency_kind==0x226)){
   const uint8_t *p = b->model->root.bytes;
   if (half(p + 0x2f4) == 0xa00 && p[0x2f6] <= 1 && p[0x2f7] <= 1 && p[0x17c3] <= 1 &&
       start == (p[0x2f7] ? 0u : 0x40c00000u) && blend == 3 && flags == (0x40u | 2u * p[0x17c3]) &&
       motion == rd(b->resource + 0xd08) && candidate == rd(b->resource + 0xd0c))
     return 1;
 }
 if (gh_r603_attack_owner(b)) {
   const uint8_t *p = b->model->root.bytes;
   if (half(p + 0x2f4) == 0xa00 && p[0x2f6] <= 1 && p[0x2f7] <= 1 && !p[0x17c3] &&
       start == (p[0x2f7] ? 0u : 0x40c00000u) && blend == 3 && flags == 0x40 &&
       motion == rd(b->resource + 0xd08) && candidate == rd(b->resource + 0xd0c))
     return 1;
 }
 if(!b||!b->model)return 0;
 /*435940[08]/435B40[08] and2289B8 use the actual MD1 EM08
  * directory. Do not substitute the R202 MD2 constructor identity. */
 if (gh_actor_motion_r203_em08_owner(b)) {
   const uint8_t *p = b->model->root.bytes;
   const unsigned state = half(p + 0x2f4);
   /*43612C->215124: EM08's real15A4 evade. Variant0 enters at
   * four ticks, variant1 starts at zero; both retain original40 flag. */
   if (state == 0xa00 && p[0x2f6] <= 1 && p[0x2f7] <= 1 && !p[0x17c3] &&
       start == (p[0x2f7] ? 0u : 0x40800000u) && blend == 3 && flags == 0x40 &&
       b->resource_bytes >= 0x15ac && motion == rd(b->resource + 0x15a4) &&
       candidate == rd(b->resource + 0x15a8))
     return 1;
   if (!start && !flags && !p[0x17c3] && b->resource_bytes >= 0x1610) {
     if ((state == 0x500 || state == 0x600 || state == 0x700) && p[0x2f6] <= 1 &&
         p[0x2f7] <= (state == 0x700 ? 1u : 0u) && blend == 10) {
       const unsigned row = state == 0x500 ? 0x1568 : state == 0x600 ? 0x1578 : 0x1570;
       if (motion == rd(b->resource + row) && candidate == rd(b->resource + row + 4))
         return 1;
     }
     if(state==0x2d00&&!p[0x2f7]&&p[0x2f6]<=1&&blend==10&&b->resource_bytes>=0x1e84&&
        motion==rd(b->resource+0x1e7c)&&candidate==rd(b->resource+0x1e80))return 1;
     if(state==0x2a00&&!p[0x2f7]&&p[0x2f6]<=5&&blend==3){
       const unsigned row = p[0x2f6] <= 1 ? 0x1e84 : p[0x2f6] <= 3 ? 0x1e8c : 0x1e98;
       if (b->resource_bytes >= row + 12 && motion == rd(b->resource + row) &&
           (candidate == rd(b->resource + row + 4) ||
            (row == 0x1e8c && candidate == rd(b->resource + row + 8))))
         return 1;
     }
     if (state == 0x2b00 && !p[0x2f7] && p[0x2f6] <= 3 && blend == (p[0x2f6] >= 2 ? 1u : 3u)) {
       const unsigned row = p[0x2f6] >= 2 ? 0x1604 : 0x15f8;
       if (motion == rd(b->resource + row) &&
           (candidate == rd(b->resource + row + 4) || candidate == rd(b->resource + row + 8)))
         return 1;
     }
     if (state == 0x0800 && p[0x2f6] <= 1 && p[0x2f7] <= 1 && blend == 5) {
       for (unsigned row = 0x1594; row <= 0x159c; row += 8)
         if (motion == rd(b->resource + row) && candidate == rd(b->resource + row + 4))
           return 1;
     }
     /*2149E4 selects the original EM08 1584/158C pair. Variant2
    * consumes its sole direction draw in21482C; later capability checks
    * authenticate either issued row without drawing or rebinding. */
     if (state == 0x0900 && p[0x2f6] <= 1 && p[0x2f7] <= 2 && blend == 10) {
       for (unsigned side = 0; side < 2; side++) {
         const unsigned row = 0x1584 + 8u * side;
         if ((p[0x2f7] == 2 || p[0x2f7] == side) && motion == rd(b->resource + row) &&
             candidate == rd(b->resource + row + 4))
           return 1;
       }
     }
   }
 }

 /* R701 PL00 selector0C owns one exclusive borrowed-resource route.
  * Failed lender identity/handle checks must never reach legacy defaults. */
 if (b->work && (b->work->room == 0x701 || b->work->room == 0x605 || b->work->room == 0x301) && b->model->root.bytes &&
     b->model->root.size >= GH_TITLE_PLAYER_BYTES && !b->model->enemy_entry &&
     (rd(b->model->root.bytes + 0x2f4) & 65535u) == 0xc01u)
   return gh_r701_em26_pair_parameters(b, motion, candidate, start, blend, flags);
 if(gh_r700_em0f64_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r700_em0f64_player_parameters(b,motion,candidate,start,blend,flags))return 1;
 if (gh_r701_em26_pair_parameters(b, motion, candidate, start, blend, flags))
   return 1;
 if(gh_em1f_clone_initial_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_em1f_recoil_parameters(b,motion,candidate,start,blend,flags))return 1;
 if (b->model->root.bytes && b->model->root.size > 0x17c3 && b->model->root.bytes[0x2f4] == 1 &&
     b->model->root.bytes[0x2f5] == 4) {
   const uint8_t *p = b->model->root.bytes;
   unsigned row = gh_late19_wall_row(b, p[0x2f6] >= 4);
   if (row)
     return !start && blend == 3 && flags == 2u * p[0x17c3] &&
            motion == gh_em1f_recoil_word(b->resource + row) &&
            candidate == gh_em1f_recoil_word(b->resource + row + 4);
 }
 if(gh_late19_death_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r703_square_death_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r700_em0d25_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r700_native_grab_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r700_player10_parameters(b,motion,candidate,start,blend,flags))return 1;
 if (b && b->model && gh_em1f_recoil_effect_resource(b->model) && b->work == b->model->work &&
     b->resource == b->model->enemy_entry->resource.bytes && b->resource_bytes == 1312256u &&
     !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_pools &&
     !b->borrowed_resource_handle && b->model->root.size > 0x17c3 &&
     half(b->model->root.bytes + 0x2f4) == 0x8b00 && b->model->root.bytes[0x2f6] <= 1 &&
     !b->model->root.bytes[0x2f7] && !b->model->root.bytes[0x17c3] && !start && blend == 3 && !flags &&
     motion == rd(b->resource + 0x3538) && candidate == rd(b->resource + 0x353c))
   return 1;
 /* 245DB8: 8B scatter settles into the common idle row. */
 if (b && b->model && b->model->root.bytes && b->model->root.size > 0x17c3 &&
     (gh_em1f_recoil_effect_resource(b->model) || gh_enemy_entry_model_is_em1f_clone(b->model)) &&
     b->work == b->model->work && b->model->enemy_entry &&
     b->resource == b->model->enemy_entry->resource.bytes && b->resource_bytes == 1312256u &&
     !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_pools &&
     !b->borrowed_resource_handle && half(b->model->root.bytes + 0x2f4) == 0x8b00 &&
     b->model->root.bytes[0x2f6] == 3 && b->model->root.bytes[0x2f7] < 5 && !b->model->root.bytes[0x17c3] &&
     !start && blend == 3 && !flags && motion == rd(b->resource + 0x3418) &&
     candidate == rd(b->resource + 0x341c))
   return 1;
 if (b && b->model && gh_em1f_recoil_effect_resource(b->model) && b->work == b->model->work &&
     b->resource == b->model->enemy_entry->resource.bytes && b->resource_bytes == 1312256u &&
     !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_pools &&
     !b->borrowed_resource_handle && half(b->model->root.bytes + 0x2f4) == 0x8b00 &&
     (b->model->root.bytes[0x2f6] == 4 || b->model->root.bytes[0x2f6] == 5) &&
     !b->model->root.bytes[0x2f7] && !b->model->root.bytes[0x17c3] && !start && blend == 3 && !flags &&
     motion == rd(b->resource + 0x3544) &&
     (candidate == rd(b->resource + 0x3548) || candidate == rd(b->resource + 0x354c)))
   return 1;
 if (b && b->model && gh_enemy_entry_model_is_em1f_clone(b->model) && b->work == b->model->work &&
     b->model->enemy_entry && b->resource == b->model->enemy_entry->resource.bytes &&
     b->resource_bytes == 1312256u && !b->borrowed_resource_owner && !b->borrowed_resource_entry &&
     !b->borrowed_resource_pools && !b->borrowed_resource_handle && !start && blend == 10 && !flags) {
   const uint8_t *p = b->model->root.bytes;
   if (half(p + 0x2f4) == 0x1300 && p[0x2f6] <= 1 && !p[0x2f7] && !p[0x17c3] && rd(p + 0x16c4) == 6 &&
       gh_enemy_entry_is_em1f_combatant(b->model->enemy_entry) && motion == rd(b->resource + 0x3430) &&
       candidate == rd(b->resource + 0x3434))
     return 1;
   if ((!half(p + 0x2f4) || (half(p + 0x2f4) == 0x300 && rd(p + 0x16c4) == 6 &&
                             gh_enemy_entry_is_em1f_combatant(b->model->enemy_entry))) &&
       p[0x2f6] <= 3 && !p[0x2f7] && !p[0x17c3]) {
     const unsigned off = gh_enemy_home_row(0x21f, p[0x2f6] >= 2, 1, 0);
     if (motion == rd(b->resource + off) && candidate == rd(b->resource + off + 4))
       return 1;
   }
 }
 if(r703_em1f_attack_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_enemy3031_motion_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_enemy_r704_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r701_em16_long_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r701_melee_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_em16_long_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r605_em11_attack_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r303_em78_approach_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r303_em78_wait_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r605_em11_wait_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r605_em11_air_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r602_em64_attack_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r602_em64_hurt_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r602_em64_turn_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r602_em64_reverse_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r805_em4f_attack_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r700_em0f_throw_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_em56_counter70_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_em56_guard_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_em56_deflect_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r700_warning_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r203_partner_air_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r301_em71_square4_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r700_body_air_parameters(b,motion,candidate,start,blend,flags,0))return 1;
 if(gh_r700_em0f_grenade_air_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r700_em0f_reverse44_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_em26_stun_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_em26_32_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r701_em26_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r703_sidestep_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r703_turn_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(r501_deck_walk_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r507_em42_follow_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(later_appearance24_motion(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r702_corpse19_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r702_armed_body_death_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r702_19_death_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r702_19_wall_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r702_19_recoil_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r803_surviving19_front_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r700_em0d_counter_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r700_em0d_hurt_parameters(b,motion,candidate,start,blend,flags))return 1;
 if (!start && blend == 3 && gh_r700_em24_recovery_binding(b)) {
   const uint8_t *p = b->model->root.bytes;
   if (half(p + 0x2f4) == 0x801 && p[0x2f7] == 2 && p[0x2f6] <= 5 && p[0x17c3] <= 1 &&
       flags == 2u * p[0x17c3] &&
       gh_enemy_r700_grenade_retained(gh_enemy_actor_from_entry(b->model->enemy_entry)))
     return gh_r702_pair(b, motion, candidate, 0x1710u + (p[0x2f6] / 2u) * 8);
 }
 if (!start && blend == 10 && gh_r700_em24_recovery_binding(b)) {
   const uint8_t *p = b->model->root.bytes;
   if (half(p + 0x2f4) == 0x4500 && !p[0x2f7] && p[0x2f6] <= 1 && p[0x17c3] <= 1 && flags == 2u * p[0x17c3])
     return gh_r702_pair(b, motion, candidate, 0x15dc);
 }
 if(gh_r101_em0f_getup_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r700_em24_getup_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r700_em24_combo_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r700_em24_29_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r700_em24_0c_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r700_em24_11_parameters(b,motion,candidate,start,blend,flags))return 1;
 if (gh_r700_em24_0d_parameters(b, motion, candidate, start, blend, flags))
   return 1;
 if (!start && blend == 10 && gh_r700_em24_recovery_binding(b)) {
   const uint8_t *p = b->model->root.bytes;
   if (!half(p + 0x2f4) && p[0x2f6] <= 3 && !p[0x2f7] && p[0x17c3] <= 1 && flags == 2u * p[0x17c3])
     return gh_r702_pair(b, motion, candidate, gh_enemy_home_row(0x224, p[0x2f6] >= 2, 1, 0));
 }
 if(gh_r702_native_parameters(b,motion,candidate,start,blend,flags))return 1;
    if(gh_r702_em09_wait_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r702_em09_sidestep_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r702_em25_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r200_em1a_player15_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r200_em1a_hold58_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r702_em25_player16_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r805_arrival_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_mixed_app35_parameters(b,motion,candidate,start,blend,flags))return 1;
 if (gh_r802_body_recoil_parameters(b,motion,candidate,start,blend,flags))return 1;
 if (gh_r802_pickup_walk_parameters(b, motion, candidate, start, blend, flags))
   return 1;
 if (gh_r802_grab_parameters(b, motion, candidate, start, blend, flags))
   return 1;
 if (gh_r802_recovery_parameters(b, motion, candidate, start, blend, flags))
   return 1;
 if (gh_r802_step_parameters(b, motion, candidate, start, blend, flags))
   return 1;
 if(gh_r600_mount_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r600_jump75_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r301_em0c_jump_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r301_em0c_walk_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r301_em0c_grab_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r301_em0c_attack_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r301_em0c_creep_turn_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r301_em0c_step_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r301_em0c_hold_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r301_em0c_wait_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r704_hold_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r506_entry_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r204_md2_locomotion_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r201_solo_evade_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r201_solo_idle_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r301_cannon_parameters(b,motion,candidate,start,blend,flags))return 1;
 if (gh_r300_at2_walk_parameters(b, motion, candidate, start, blend, flags))
   return 1;
  if (gh_r300_md4_sidestep_parameters(b,motion,candidate,start,blend,flags))return 1;
if(gh_r300_street_walk_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r304_em05_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r300_md3_attack_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r300_md3_combo_parameters(b,motion,candidate,start,blend,flags))return 1;
 if (gh_r300_carrier_attack_parameters(b, motion, candidate, start, blend, flags))
   return 1;
 if (gh_r300_245_attack_parameters(b, motion, candidate, start, blend, flags))
   return 1;
 if(gh_r201_solo_attack_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r205_carrier_small_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r201_small_hurt_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r205_carrier_combo_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r205_carrier_attack_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r205_carrier_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r201_wave_death_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r300_md4_square_death_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r303_em78_square_death_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r300_md2_square_death_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r204_unarmed_death_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r204_3b7_death_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r204_3b7_approach_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r204_3b7_chase_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r204_3b7_locomotion_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r204_far_exchange_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r204_3b7_wait_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r204_3b7_armed_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r204_3b7_jump75_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r506_em13_grab_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r704_ranged_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_registered_turn_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r201_solo_turn_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r600_initial_approach_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r602_em64_wait_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r602_em64_grab_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r602_em64_player1d_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r602_em64_hold_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r600_initial_melee_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r600_em01_attack_parameters(b,motion,candidate,start,blend,flags))return 1;
 if (gh_r301_cannon_wait_parameters(b, motion, candidate, start, blend, flags))
   return 1;
 if (gh_r301_cannon_turn_parameters(b, motion, candidate, start, blend, flags))
   return 1;
 if (gh_r301_cannon_grab_parameters(b, motion, candidate, start, blend, flags))
   return 1;
 if (gh_r301_armed_move_parameters(b, motion, candidate, start, blend, flags))
   return 1;
 if (gh_r301_armed47_parameters(b, motion, candidate, start, blend, flags))
   return 1;
 if(gh_r301_armed16_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r301_devil222_attack_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r701_walk_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_mixed_803_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(em10_strike_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r203_shield_step_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r206_body_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r203_shield15_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r203_shield48_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r203_shield_combo_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r203_shield_guard_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r103_md0_strong_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r403_em08_contact_recoil_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(registered_arena_md1_reaction_parameters(b,motion,candidate,start,blend,flags))return 1;
 if (gh_opening_recoil_resource(b) && half(b->model->root.bytes + 0x2f4) == 0x801) {
   const uint8_t *a = b->model->root.bytes;
   const size_t row = 0x5b8u + (a[0x2f6] / 2u) * 8u;
   return !(a[0x2f6] & 1u) && !start && blend == 3 && flags == 2u * a[0x17c3] &&
          motion == rd(b->resource + row) && candidate == rd(b->resource + row + 4);
 }
 if(registered_arena_md1_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_em60_charge1a_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_em08_em60_melee_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_em60_ranged23_parameters(b,motion,candidate,start,blend,flags))return 1;
if(gh_em60_heavy22_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r806_turn_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_em56_walk_wait_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_em56_front_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_em56_short_rear_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_em56_air_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_em56_recover_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r103_md1_stun_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_em56_death_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r806_sidestep_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r806_melee_parameters(b,motion,candidate,start,blend,flags))return 1;
 /*120100/118 ->23A300 lends the live EM56 paired escape clip to PL00. */
 if (b->borrowed_resource_owner && b->borrowed_resource_entry && b->borrowed_resource_pools &&
     b->borrowed_resource_handle && b->model->root.bytes && b->model->root.size > 0x2f7 &&
     b->model->root.bytes[0x2f4] == 1 &&
     (b->model->root.bytes[0x2f5] == 0x13 || b->model->root.bytes[0x2f5] == 0x11) &&
     !b->model->root.bytes[0x2f7]) {
   const gh_enemy_entry *e = b->borrowed_resource_entry;
   void *registered = NULL;
   const size_t row = b->model->root.bytes[0x2f5]==0x11 ?
       gh_em79_hold17_row(b->model->root.bytes[0x2f6]) : gh_em79_hold_row(b->model->root.bytes[0x2f6]);
   return row &&
          !gh_room_object_lookup(b->borrowed_resource_pools, b->borrowed_resource_handle,
                                 GH_ROOM_OBJECT_ENEMY, e, &registered) &&
          registered == &e->object && e->handle == b->borrowed_resource_handle &&
          e->b.pools == b->borrowed_resource_pools && gh_em79_lender(e, b->work) &&
          b->borrowed_resource_owner == &e->initialize.model.model && b->resource == e->resource.bytes &&
          b->resource_bytes == e->resource.size && !start && !blend && !flags &&
          motion == rd(b->resource + row) && candidate == rd(b->resource + row + 4);
 }
 if (b->borrowed_resource_owner && b->borrowed_resource_entry && b->borrowed_resource_pools &&
     b->borrowed_resource_handle && b->model->root.bytes && b->model->root.size > 0x2f7 &&
     b->model->root.bytes[0x2f4] == 1 && (b->model->root.bytes[0x2f5] == 0x19 || b->model->root.bytes[0x2f5] == 0x1f) &&
     !b->model->root.bytes[0x2f7]) {
   const gh_enemy_entry *e = b->borrowed_resource_entry;
   void *registered = NULL;
   const int em65 = b->model->root.bytes[0x2f5] == 0x1f;
   const size_t row = em65 ? gh_em65_hold_row(b->model->root.bytes[0x2f6]) : gh_em42_hold_row(b->model->root.bytes[0x2f6]);
   return row &&
          !gh_room_object_lookup(b->borrowed_resource_pools, b->borrowed_resource_handle,
                                 GH_ROOM_OBJECT_ENEMY, e, &registered) &&
          registered == &e->object && e->handle == b->borrowed_resource_handle &&
          e->b.pools == b->borrowed_resource_pools && (em65 ? gh_em65_lender(e, b->work) : gh_em42_lender(e, b->work)) &&
          b->borrowed_resource_owner == &e->initialize.model.model && b->resource == e->resource.bytes &&
          b->resource_bytes == e->resource.size && !start && !blend && !flags &&
          motion == rd(b->resource + row) && candidate == rd(b->resource + row + 4);
 }
 if (b->borrowed_resource_owner && b->borrowed_resource_entry && b->borrowed_resource_pools &&
     b->borrowed_resource_handle && b->model->root.bytes && b->model->root.size > 0x2f7 &&
     b->model->root.bytes[0x2f4] == 1 && b->model->root.bytes[0x2f5] == 0x18 &&
     b->model->root.bytes[0x2f6] == 2 && b->model->root.bytes[0x2f7] <= 1) {
   const gh_enemy_entry *e = b->borrowed_resource_entry;
   void *registered = NULL;
   if (gh_room_object_lookup(b->borrowed_resource_pools, b->borrowed_resource_handle, GH_ROOM_OBJECT_ENEMY,
                             e, &registered))
     return 0;
   const gh_actor_model *owner = b->borrowed_resource_owner;
   const size_t row = b->model->root.bytes[0x2f7] ? 0x2c50u : 0x2c58u;
   return registered == &e->object && e->handle == b->borrowed_resource_handle &&
          e->b.pools == b->borrowed_resource_pools && e->published && owner == &e->initialize.model.model &&
          owner->motion_owner && gh_r406_ranged_binding(&owner->motion_owner->b) && e->b.work == b->work &&
          b->resource == e->resource.bytes && b->resource_bytes == e->resource.size &&
          e->resource.file_extent_known && e->resource.file_extent >= row + 8 && !start && !blend &&
          !flags && motion == rd(b->resource + row) && candidate == rd(b->resource + row + 4);
 }
 if (gh_r406_ranged_binding(b) && b->model->root.bytes[0x2f4] == 0 && b->model->root.bytes[0x2f5] == 0x17 &&
     b->model->root.bytes[0x2f6] == 0 && b->model->root.bytes[0x2f7] <= 1) {
   const uint8_t *p = b->model->root.bytes;
   const size_t rows[] = {0x2a30, 0x2a3c, 0x2670};
   if (start || blend != 3 || flags != 2u * p[0x17c3])
     return 0;
   for (unsigned i = 0; i < 3; i++) {
     const size_t row = rows[i], alt = i == 2 ? 4 : (rd(p + 0x16d4) & 0x04000000u) ? 8 : 4;
     if (b->resource_bytes >= row + alt + 4 && motion == rd(b->resource + row) &&
         candidate == rd(b->resource + row + alt))
       return 1;
   }
   return 0;
 }
 if(gh_r806_combo16_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r806_phase8d_parameters(b,motion,candidate,start,blend,flags))return 1;
 if (gh_r406_ranged_binding(b)) {
   const uint8_t *p = b->model->root.bytes;
   const unsigned state = p[0x2f5];
   size_t row = 0;
   if (!p[0x2f4] && state == 0x4b && !p[0x2f6] && !p[0x2f7]) {
     if (start || blend != 10 || flags != 2u * p[0x17c3] || b->resource_bytes < 0x2be4)
       return 0;
     return motion == rd(b->resource + 0x2bd8) &&
            (candidate == rd(b->resource + 0x2bdc) || candidate == rd(b->resource + 0x2be0));
   }
   if (!p[0x2f4] && state == 0x5a && p[0x2f7] <= 1 && (p[0x2f6] == 0 || p[0x2f6] == 2)) {
     row = (p[0x2f7] ? 0x2b24u : 0x2b40u) + (p[0x2f6] == 2 ? 8u : 0u);
     return !start && !blend && flags == 2u * p[0x17c3] && b->resource_bytes >= row + 8 &&
            motion == rd(b->resource + row) && candidate == rd(b->resource + row + 4);
   }
 }
 if(gh_em56_rear_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r406_ranged_binding(b)&&(rd(b->model->root.bytes+0x2f4)&0xffffu)==0x2300)
  return gh_r406_ranged_parameters(b,motion,candidate,start,blend,flags);
 if(gh_r801_wait_binding(b)&&(b->model->root.bytes[0x2f5]==0xaa||b->model->root.bytes[0x2f5]==0xab))
  return gh_r801_aaab_parameters(b,motion,candidate,start,blend,flags);
 if(gh_r801_wait_binding(b)&&b->model->root.bytes[0x2f5]==0x1b)
  return gh_r801_arm_recoil_parameters(b,motion,candidate,start,blend,flags);
 if(gh_r801_wait_binding(b)&&b->model->root.bytes[0x2f5]==0x1a){
  const uint8_t *p=b->model->root.bytes;
  const size_t row=0x3dec+8u*p[0x2f7];
  return p[0x2f4]==1&&!p[0x2f6]&&p[0x2f7]<=1&&!p[0x54a]&&!p[0x54b]&&
     !start&&blend==2&&flags==2u*p[0x17c3]&&b->resource_bytes>=row+8&&
     motion==gh_r801_wait_word(b->resource+row)&&candidate==gh_r801_wait_word(b->resource+row+4);
 }
 if(gh_r801_wait_binding(b)&&(b->model->root.bytes[0x2f5]==0xa4||b->model->root.bytes[0x2f5]==0xa5))
  return gh_r801_a45_parameters(b,motion,candidate,start,blend,flags);
 if(gh_r801_wait_binding(b)&&b->model->root.bytes[0x2f5]==0xa3)
  return gh_r801_a3_parameters(b,motion,candidate,start,blend,flags);
 if(gh_r801_wait_binding(b)&&b->model->root.bytes[0x2f5]==0xa8)
  return gh_r801_a8_parameters(b,motion,candidate,start,blend,flags);
 if(gh_r801_wait_binding(b)&&b->model->root.bytes[0x2f5]==0xa6)
  return gh_r801_a6_parameters(b,motion,candidate,start,blend,flags);
 if(gh_r801_wait_binding(b)&&b->model->root.bytes[0x2f5]==0xac)
  return gh_r801_ac_parameters(b,motion,candidate,start,blend,flags);
 if(gh_r801_wait_binding(b)&&(b->model->root.bytes[0x2f5]==0xa2||b->model->root.bytes[0x2f5]==0xa9))
  return gh_r801_a29_parameters(b,motion,candidate,start,blend,flags);
 if(gh_r801_wait_binding(b)&&b->model->root.bytes[0x2f5]==0xa1)
  return gh_r801_a1_parameters(b,motion,candidate,start,blend,flags);
 if(gh_r801_wait_binding(b)&&(b->model->root.bytes[0x2f5]==0x6b||b->model->root.bytes[0x2f5]==0x6c))
  return gh_r801_wait_parameters(b,motion,candidate,start,blend,flags);
 if(gh_r804_weak_square_death_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r804_lethal_recoil_binding(b))
  return gh_r804_lethal_recoil_parameters(b,motion,candidate,start,blend,flags);
 if (gh_r804_entry_binding(b)) {
   const uint8_t *p = b->model->root.bytes;
   if (half(p + 0x2f4) == 0x800 && p[0x2f6] <= 1 && p[0x2f7] <= 1 && p[0x17c3] <= 1 &&
       !start && blend == 5 && flags == 2u * p[0x17c3])
     return gh_r804_turn_pair(b, motion, candidate);
   /*435D60 ->2149BC: EM79's actual1FF4/1FF8 and1FFC/2000.
    *2147D0 retains276468 mirror and binds start0/blend10/release1. */
   if (half(p + 0x2f4) == 0x900 && p[0x2f6] <= 1 && p[0x2f7] <= 2 && p[0x17c3] <= 1 && !start &&
       blend == 10 && flags == 2u * p[0x17c3]) {
     const unsigned first = (p[0x2f7] ^ p[0x17c3]) & 1u;
     for (unsigned i = 0; i < (p[0x2f7] == 2 ? 2u : 1u); i++) {
       const unsigned row = 0x1ff4 + 8u * (first ^ i);
       if (motion == rd(b->resource + row) && candidate == rd(b->resource + row + 4))
         return 1;
     }
     return 0;
   }
   if (half(p + 0x2f4) == 0x4a00 && p[0x2f6] <= 1 && !p[0x2f7] && p[0x17c3] <= 1 && !start && blend == 10 &&
       flags == 2u * p[0x17c3])
     return motion == rd(b->resource + 0x2030) &&
            (candidate == rd(b->resource + 0x2034) || candidate == rd(b->resource + 0x2038));
   if (half(p + 0x2f4) == 0x1600 && p[0x2f6] <= 1 && !p[0x2f7] && p[0x17c3] <= 1 && !start && blend == 10 &&
       flags == 2u * p[0x17c3])
     return motion == rd(b->resource + 0x2024) &&
            (candidate == rd(b->resource + 0x2028) || candidate == rd(b->resource + 0x202c));
   /*438E90[279-209] ->22FEC0, three own MD0 pairs.230CE0
    *retains276468 mirror and binds blend3, release_previous1. */
   if (half(p + 0x2f4) == 0x1700 && p[0x2f6] <= 1 && !p[0x2f7] && p[0x17c3] <= 1 && !start && blend == 3 &&
       flags == 2u * p[0x17c3]) {
     const unsigned rows[] = {0x203c, 0x2048, 0x2054};
     for (unsigned i = 0; i < 3; i++)
       if (motion == rd(b->resource + rows[i]) &&
           (candidate == rd(b->resource + rows[i] + 4) || candidate == rd(b->resource + rows[i] + 8)))
         return 1;
     return 0;
   }
   if ((half(p + 0x2f4) == 0x6b00 || half(p + 0x2f4) == 0x6c00) && p[0x2f6] <= 1 && !p[0x2f7] &&
       p[0x17c3]<=1 && !start && blend == 10 && flags==2u*p[0x17c3]) {
     for (size_t row = 0x2084; row <= 0x209c; row += 8)
       if (motion == rd(b->resource + row) && candidate == rd(b->resource + row + 4))
         return 1;
     return 0;
   }
   if (half(p + 0x2f4) == 0x1500 && p[0x2f6] <= 1 && !p[0x2f7] && p[0x17c3]<=1 && !start && blend == 10 &&
       flags==2u*p[0x17c3])
     return gh_em79_attack_pair(b, motion, candidate);
   if (!p[0x2f4] && (p[0x2f5] == 5 || p[0x2f5] == 6) && p[0x2f6] <= 1 && !p[0x2f7] && p[0x17c3]<=1 &&
       !start && blend == 10 && flags==2u*p[0x17c3]) {
     const unsigned row = p[0x2f5] == 5 ? 0x1fb8 : 0x1fc8;
     return motion == gh_r804_entry_word(b->resource + row) &&
            candidate == gh_r804_entry_word(b->resource + row + 4);
   }
   /* 21413C uses the retained 17C3 mirror on both chase variants. */
   if (half(p + 0x2f4) == 0x700 && p[0x2f6] <= 1 && p[0x2f7] <= 1 && p[0x17c3] <= 1 && !rd(p + 0x6ec) &&
       !rd(p + 0x6f0) && !start && blend == 10 && flags == 2u * p[0x17c3])
     return motion == rd(b->resource + 0x1fc0) && candidate == rd(b->resource + 0x1fc4);
   /* 211C84/211F10 carries the retained 276468 mirror into both
    * EM79 idle1FB0 and turn1FB8 after its backwards flip. */
   if (!p[0x2f4] && !p[0x2f5] && p[0x2f6] <= 3 && !p[0x2f7] && p[0x17c3] <= 1 && !start && blend == 10 &&
       flags == 2u * p[0x17c3]) {
     for (size_t row = 0x1fb0; row <= 0x1fb8; row += 8)
       if (motion == gh_r804_entry_word(b->resource + row) &&
           candidate == gh_r804_entry_word(b->resource + row + 4))
         return 1;
     return 0;
   }
 }
 if (gh_r804_entry_binding(b) && b->model->root.bytes[0x2f5] == 0x98)
   return gh_r804_entry_parameters(b, motion, candidate, start, blend, flags);
 if (gh_r401_em75_binding(b)) {
   const uint8_t *p = b->model->root.bytes;
   if (half(p + 0x2f4) == 0x6b00 || half(p + 0x2f4) == 0x6c00)
     return !p[0x2f7] && p[0x2f6] <= 1 && half(p + 0x54a) && p[0x17c3] <= 1 && !start && blend == 10 &&
            flags == 2u * p[0x17c3] && motion == rd(b->resource + 0x23e8) &&
            candidate == rd(b->resource + 0x23ec);
   if (half(p + 0x2f4) == 0x3900) {
     if (p[0x2f6] > 5 || p[0x2f7] > 1 || p[0x17c3] || !half(p + 0x54a) || start || blend != 3 || flags)
       return 0;
     const unsigned row = p[0x2f6] < 2 ? 0x2330 : p[0x2f6] < 4 ? 0x233c : 0x2348;
     return motion == rd(b->resource + row) &&
            (candidate == rd(b->resource + row + 4) || candidate == rd(b->resource + row + 8));
   }
   if (half(p + 0x2f4) == 0xa00)
     return p[0x2f7] <= 1 && p[0x2f6] <= 1 && p[0x17c3] <= 1 && half(p + 0x54a) && !start && blend == 3 &&
            flags == (0x40u | 2u * p[0x17c3]) && motion == rd(b->resource + 0x22b4) &&
            candidate == rd(b->resource + 0x22b8);
   if (half(p + 0x2f4) == 0x1901)
     return !p[0x2f7]&&p[0x2f6]<=1&&!half(p+0x54a) && !start && !blend && !flags &&
            motion == rd(b->resource + 0x2374) && candidate == rd(b->resource + 0x2378);
   if (half(p + 0x2f4) == 0x1700) {
     const unsigned row = (rd(p + 0x16d4) & 0x80u) ? 0x22ec : 0x2324;
     return !p[0x2f7] && p[0x2f6] <= 1 && half(p + 0x54a) && !start && blend == 3 && !flags &&
            motion == rd(b->resource + row) &&
            (candidate == rd(b->resource + row + 4) || candidate == rd(b->resource + row + 8));
   }
 }
 if (gh_r401_em75_binding(b) && (b->model->root.bytes[0x2f5] == 5 || b->model->root.bytes[0x2f5] == 8)) {
   const uint8_t *p = b->model->root.bytes;
   if (p[0x2f4] || p[0x2f6] > 1 || p[0x17c3] || start || flags)
     return 0;
   if (p[0x2f5] == 5)
     return !p[0x2f7] && blend == 10 && motion == rd(b->resource + 0x227c) &&
            candidate == rd(b->resource + 0x2280);
   return p[0x2f7] <= 1 && blend == 5 &&
          ((motion == rd(b->resource + 0x22a4) && candidate == rd(b->resource + 0x22a8)) ||
           (motion == rd(b->resource + 0x22ac) && candidate == rd(b->resource + 0x22b0)));
 }
 /*435D60[275/276-202] shares214B74: original2294/229C,
  *selected direction or the single native variant2 MT draw. */
 if (gh_r401_em75_binding(b) && half(b->model->root.bytes + 0x2f4) == 0x900) {
   const uint8_t *p = b->model->root.bytes;
   if (p[0x2f6] > 1 || p[0x2f7] > 2 || p[0x17c3] || start || blend != 10 || flags || !half(p + 0x54a))
     return 0;
   const unsigned row =
       gh_r700_native_authored_call_row(b->resource, b->resource_bytes, motion, candidate, blend, flags);
   return (row == 0x2294 || row == 0x229c) && (p[0x2f7] == 2 || row == 0x2294 + 8u * p[0x2f7]);
 }
 if (gh_r401_em75_binding(b) && b->model->root.bytes[0x2f5] == 6) {
   const uint8_t *p = b->model->root.bytes;
   return !p[0x2f4] && !p[0x2f7] && p[0x2f6] <= 1 && !start && p[0x17c3] <= 1 && flags == 2u * p[0x17c3] &&
          blend == 10 && motion == rd(b->resource + 0x228c) && candidate == rd(b->resource + 0x2290);
 }
 if (gh_r401_em75_binding(b) && b->model->root.bytes[0x2f5] == 0x8a) {
   const uint8_t *p = b->model->root.bytes;
   unsigned phase = p[0x2f6];
   unsigned row = phase < 2 ? 0x23d8 : phase < 4 ? 0x23e0 : 0x2388;
   return !p[0x2f4] && !p[0x2f7] && phase <= 5 && !start && !flags && blend == (phase < 2 ? 3u : 0u) &&
          motion == rd(b->resource + row) && candidate == rd(b->resource + row + 4);
 }
 if(gh_r401_wait_binding(b)&&b->model->root.bytes[0x2f5]==0x96)
  return gh_r401_wait_parameters(b,motion,candidate,start,blend,flags);
 if(b->work&&b->work->room==0x203&&b->model->root.bytes&&b->model->root.size>0x17c3&&
    half(b->model->root.bytes+0x2fe)==0x206&&
    ((rd(b->model->root.bytes+0x564)==0x21c&&(half(b->model->root.bytes+0x2f4)==2||half(b->model->root.bytes+0x2f4)==0x4b00||
      half(b->model->root.bytes+0x2f4)==0x6b00||half(b->model->root.bytes+0x2f4)==0x6c00))||
    (rd(b->model->root.bytes+0x564)==0x208&&
    (half(b->model->root.bytes+0x2f4)==2||half(b->model->root.bytes+0x2f4)==0x1b00||half(b->model->root.bytes+0x2f4)==0x6b00||
     half(b->model->root.bytes+0x2f4)==0x6c00))))
  return r203_partner_windup_parameters(b,motion,candidate,start,blend,flags);
 if(b->work&&b->work->room==0x202&&b->model->enemy_entry&&
    gh_enemy203_is_r202_entry(&b->model->enemy_entry->request,0x202)&&b->model->enemy_entry->request.entry_number&&half(b->model->root.bytes+0x2f4)==2){
  const uint8_t *p=b->model->root.bytes;const gh_actor_motion *m=b->model->motion_owner;
  if(!m||!gh_r202_escort_death_ledger(m)||start||blend!=5||flags||p[0x2f6]>1)return 0;
  for(unsigned row=0x1760;row<=0x1768;row+=8)if(motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4))return 1;
  return 0;
 }
 if (b->work && b->model->enemy_entry && b->model->root.bytes && b->model->root.size > 0x2f7 &&
     gh_enemy252_is_r302_entry(&b->model->enemy_entry->request, b->work->room) &&
     half(b->model->root.bytes + 0x2f4) == 0x4b00)
   return gh_r302_grab_parameters(b, motion, candidate, start, blend, flags);
 if(gh_r302_signal8f_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r408_bridge_approach_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r408_bridge_home_parameters(b,motion,candidate,start,blend,flags))return 1;
 /*234DE0/2361E0: own50C catch and518 hold, both原release1. */
 if (b && b->model && gh_r408_bridge_short_lender(b->model) && !start && !flags) {
   const uint8_t *p = b->model->root.bytes;
   const unsigned state = half(p + 0x2f4);
   if (!p[0x2f7] && p[0x2f6] <= 1 && !rd(p + 0x16c4)) {
     if (state == 0x4b00 && blend == 10)
       return motion == rd(b->resource + 0x50c) &&
              (candidate == rd(b->resource + 0x510) || candidate == rd(b->resource + 0x514));
     if (state == 0x4d00 && !blend)
       return motion == rd(b->resource + 0x518) && candidate == rd(b->resource + 0x51c);
   }
 }
 if(gh_r408_bridge_attack_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r408_bridge_idle_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r408_bridge_step_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r408_bridge_wait_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r302_reinforcement_wait_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r403_em06_follow_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r302_reinforcement_jump_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r302_recovery_parameters(b,motion,candidate,start,blend,flags))return 1;
 if (gh_r302_reinforcement_attack_parameters(b, motion, candidate, start, blend, flags))
   return 1;
 if (gh_r302_reinforcement_approach_parameters(b, motion, candidate, start, blend, flags))
   return 1;
 if(gh_r302_reinforcement_creep_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r302_reinforcement_step_parameters(b,motion,candidate,start,blend,flags))return 1;
 if (gh_r403_em06_entry_parameters(b, motion, candidate, start, blend, flags))
   return 1;
 if (gh_r403_em06_home_parameters(b, motion, candidate, start, blend, flags)) return 1;
 if(gh_r302_reinforcement_home_parameters(b,motion,candidate,start,blend,flags))return 1;
 /* Original24C62C's two MD0 front rows have an independent receipt. */
 if(b->work&&b->model->enemy_entry&&b->model->root.bytes&&b->model->root.size>0x2f7&&
    (gh_enemy252_is_r302_entry(&b->model->enemy_entry->request,b->work->room)||
     (b->work->room==0x400&&b->model->enemy_entry->request.dependency_kind==0x248))&&
    (half(b->model->root.bytes+0x2f4)==1||half(b->model->root.bytes+0x2f4)==0x101))
  return gh_front_hit_parameters(b,motion,candidate,start,blend,flags);
 /* Actual24C6B8/24CB40 live251 three-point debit; death and
  * Triangle retain their independent original call domains. */
 if(!start&&blend==2&&gh_actor_motion_r202_entry_owner(b)){
  const uint8_t *p=b->model->root.bytes;
  if(half(p+0x2f4)==1&&p[0x2f6]<=1&&!p[0x2f7]&&p[0x17c3]<=1&&
     flags==2u*p[0x17c3]&&half(p+0x54a)&&rd(p+0x17b4)==3&&
     rd(p+0x17ac)==half(p+0x54a)+3u&&rd(p+0x17ac)<=half(p+0x548)&&!rd(p+0x6ec)){
   for(size_t row=0x9b0;row<=0x9c0;row+=8)
    if(motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4))return 1;
   return 0;
  }
 }
 if(gh_actor_motion_r202_melee_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_actor_motion_r202_entry_owner(b)){
  const uint8_t *p=b->model->root.bytes;const unsigned state=half(p+0x2f4);
  if(state==0x4c00){
   const unsigned phase=p[0x2f6];
   if(start||flags||blend!=(phase?3u:0u)||(phase&1u)||phase>4||p[0x2f7]||rd(p+0x6ec)||b->resource_bytes<0x1a7c)return 0;
   const uint8_t *row=b->resource+0x1a64+4u*phase;
   return motion==rd(row)&&candidate==rd(row+4);
  }
  if(state==0x4b00)return 0;
  if(state==0x2300){
   const size_t row=p[0x2f7]?0x19a4:0x19c8;
   return !start&&blend==10&&p[0x17c3]<=1&&flags==2u*p[0x17c3]&&
    !p[0x2f6]&&p[0x2f7]<=1&&!rd(p+0x6ec)&&motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4);
  }
  if(state==0x2200)return !start&&blend==10&&p[0x17c3]<=1&&flags==2u*p[0x17c3]&&
    !p[0x2f6]&&!p[0x2f7]&&!rd(p+0x6ec)&&motion==rd(b->resource+0x19ac)&&candidate==rd(b->resource+0x19b0);
  if(state==0x2100)return !start&&blend==10&&p[0x17c3]<=1&&flags==2u*p[0x17c3]&&
    !p[0x2f6]&&!p[0x2f7]&&!rd(p+0x6ec)&&motion==rd(b->resource+0x19b4)&&candidate==rd(b->resource+0x19b8);
  if(state==0x900){
   if(start||blend!=10||p[0x17c3]>1||flags!=2u*p[0x17c3]||p[0x2f6]||p[0x2f7]>2)return 0;
   for(unsigned direction=0;direction<2;direction++){
    if(p[0x2f7]!=2&&(p[0x2f7]^p[0x17c3])!=direction)continue;
    size_t off=0x1914u+8u*direction;
    if(motion==rd(b->resource+off)&&candidate==rd(b->resource+off+4))return 1;
   }
   return 0;
  }
  if(state==0||state==0x500||state==0x600||state==0x800||state==0xb00){
   if(start||p[0x17c3]>1||flags!=2u*p[0x17c3]||p[0x2f7]>1)return 0;
   if(state==0x500&&p[0x2f7])return 0;
   size_t row=state==0?(p[0x2f6]==2?0x18f8:0x18f0):state==0x500?0x18f8:state==0x600?0x1908:
      state==0xb00?0x1934u+4u*p[0x2f6]:0x1924;
   if((state==0&&(p[0x2f6]!=0&&p[0x2f6]!=2))||
      (state==0xb00?(p[0x2f6]>4||(p[0x2f6]&1u)):(state!=0&&p[0x2f6]))||blend!=(state==0x800?5u:10u))return 0;
   return (motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4))||
      (state==0x800&&motion==rd(b->resource+0x192c)&&candidate==rd(b->resource+0x1930));
  }
 }
 if(r608_event_motion(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r500_em0e_home_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r500_em0e_approach_parameters(b,motion,candidate,start,blend,flags))return 1;
if(gh_r500_em0e_turn_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r500_em0e_attack_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r500_em0e_wait_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(r500_appearance1a_motion(b,motion,candidate,start,blend,flags))return 1;
 if(gh_om_r506_37a_motion_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(b->model->root.original_vtable214==0x4272f8)return gh_om350_motion_parameters(b,motion,candidate,start,blend,flags);
 if(b->model->root.original_vtable214==0x4283d8)return gh_om371_motion_parameters(b,motion,candidate,start,blend,flags);
 if(b->work&&b->work->room==0x203&&b->model->root.bytes&&b->model->root.size>=0x1978&&
    half(b->model->root.bytes+0x2fe)==0x206&&rd(b->model->root.bytes+0x564)==0x20b&&
    (half(b->model->root.bytes+0x2f4)==0x1500||half(b->model->root.bytes+0x2f4)==0x1b00||half(b->model->root.bytes+0x2f4)==0x1f00))
  return r203_em0b_attack_parameters(b,motion,candidate,start,blend,flags);
 if(b->work&&b->work->room==0x203&&gh_actor_motion_r203_em0b_binding(b)){
  const uint8_t *p=b->model->root.bytes;
  const unsigned state=half(p+0x2f4);
  if((state==1||state==2)&&p[0x2f6]<=1&&!p[0x2f7]){
   const unsigned hp=half(p+0x54a),previous=rd(p+0x17ac);
   if(start||p[0x17c3]>1||flags!=2u*p[0x17c3]||rd(p+0x17b4)!=3||
      !previous||previous>=0x8000||hp!=(previous>3?previous-3:0)||
      state!=(hp?1u:2u)||blend!=(hp?2u:5u))return 0;
   for(size_t row=hp?0x9b0:0xacc;row<=(hp?0x9c0u:0xad4u);row+=8)
    if(motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4))return 1;
   return 0;
  }
 }
 /* 276468 mirrors these MD3 C1 pairs independently of the prior clip.
  * The rear hit also passes bit 6, unlike the two frontal variants. */
 if(!start&&(flags==2||flags==0x42)&&b->work&&b->work->room==0x101&&
    b->model->root.size>=0x17c4&&b->model->root.bytes&&rd(b->model->root.bytes+0x564)==0x20f){
    const gh_enemy_entry *e=b->model->enemy_entry;
    const uint8_t *p=b->model->root.bytes;
    if(!e||e->b.work!=b->work||b->model->work!=b->work||e->object.view.bytes!=p||
       p[0x17c3]!=1||p[0x1650]!=6||e->request.appearance!=6||e->request.dependency_kind!=0x20f||
       e->request.entry_number!=half(p+0x640)||!gh_enemy202_is_room_supported_profile(&e->request,0x101)||
       !gh_enemy_entry_model_has_registered_resource(b->model)||e->initialize.model.occurrence!=3||
       b->resource!=e->resource.bytes||b->resource_bytes!=e->resource.file_extent)return 0;
    const uint32_t action=rd(p+0x2f4);
    size_t row=0;
    size_t pair=4;
    if(flags==0x42&&action==0x20101&&blend==2)row=0x540;
    if(flags==0x42&&action==0x1000a00&&blend==3)row=0xd08;
    if(flags==2){
       /* 239B88 issues four consecutive pairs at phases 0,2,4,6.
        * 214298 picks the turn length before testing the yaw sign. */
       if((action&~0x60000u)==0x6300&&blend==(action==0x6300?5u:3u))
          row=0x1034u+4u*p[0x2f6];
       if((action==0x800||action==0x1000800)&&blend==5){
          row=p[0x2f7]?0xd40:0xd28;
          if(b->resource_bytes>=row+16&&motion==rd(b->resource+row+8))row+=8;
       }
       if((action==0x3600||action==0x23600||action==0x43600)&&blend==3)
          row=0xddcu+4u*p[0x2f6];
       if(action==0x1003400&&blend==3)row=0xdd0;
       if(action==0x3400&&blend==3){
          row=0xdc4;
          if(b->resource_bytes>=row+12&&candidate==rd(b->resource+row+8))pair=8;
       }
       if(action==0x4b00&&blend==10)row=0xfec;
       if(!action&&blend==10)row=0xd18;
       if((action==0x1300||action==0x1001300)&&blend==10)row=0xd10;
       if(action==0x101&&blend==2&&b->resource_bytes>=0x794)
          row=motion==rd(b->resource+0x784)?0x784:0x78c;
       if(action==0x701&&blend==5)row=0xf04;
       if(action==0x102&&blend==5&&gh_enemy202_is_r101_em0f_defeat(&b->model->root))
          row=half(p+0x3ac)&0x200u?0xf6c:0xf64;
    }
    if(row)return b->resource_bytes>=row+pair+4&&motion==rd(b->resource+row)&&candidate==rd(b->resource+row+pair);
 }
 if(start&&registered_state71_idle_seek(b,motion,candidate,start,blend,flags))return 1;
 if((flags==2||start)&&gh_actor_motion_registered_transform_retreat(b,motion,candidate,start,blend,flags))
  return 1;
 const uint8_t *root=b->model->root.bytes;
 /* 21376C underflows for201. The original276468 mirror belongs to
  * this C0/C4 C1, not every movement row in the EM01 resource. */
 if(root&&b->model->root.size>=0x17d4&&b->work&&b->work->room==0x200&&
    half(root+0x2fe)==0x201&&rd(root+0x564)==0x201&&half(root+0x2f4)==0x0600){
    return gh_actor_motion_r200_em01_approach_owner(b)&&!root[0x2f6]&&!root[0x2f7]&&
       !start&&blend==10&&flags==2u*root[0x17c3]&&motion==rd(b->resource+0xc0)&&candidate==rd(b->resource+0xc4);
 }
 if (gh_r102_wall_resource(b)) {
   if ((root[0x2f6] != 2 && root[0x2f6] != 4) || start || blend != 3 || flags != 2u * root[0x17c3])
     return 0;
   const unsigned row = gh_r102_wall_row(b, root[0x2f6] == 4);
   return motion == rd(b->resource + row) && candidate == rd(b->resource + row + 4);
 }
 /* 2515DC/2519DC:250 uses its own four wall pairs, never default578. */
 if(root&&b->model->root.size>=0x17d0&&half(root+0x2fe)==0x203&&rd(root+0x564)==0x250&&
    half(root+0x2f4)==0x0401){
    if(!gh_actor_motion_r104_wall_ledger(b,10)||root[0x2f7]>1||
       (root[0x2f6]!=2&&root[0x2f6]!=4)||start||blend!=3||flags!=2u*root[0x17c3])return 0;
    const size_t row=(root[0x2f7]?0xa50u:0xa30u)+(root[0x2f6]==4?8u:0u);
    return motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4);
 }
 if(root&&b->model->root.size>=0x17c4&&(half(root+0x2fe)==0x202||gh_actor_motion_r103_wake_recoil_resource(b))&&
    (half(root+0x2f4)==0x0301||half(root+0x2f4)==0x0401)&&
    ((rd(root+0x564)==0x203&&(rd(root+0x17b4)==20||gh_opening_recoil_resource(b)||gh_actor_motion_r103_wake_recoil_resource(b)))||
     (rd(root+0x564)==0x227&&rd(root+0x17b4)==5&&b->work&&b->work->room==0x101))){
    const int north=rd(root+0x564)==0x227;
    if(half(root+0x2f4)==0x0401){
       if((root[0x2f6]!=2&&root[0x2f6]!=4)||start||blend!=3||
          flags!=(root[0x17c3]?2u:0u)||
          !(north?gh_actor_motion_em27_wall_resource(b):
              (gh_actor_motion_md1_wall_resource(b)||gh_actor_motion_r103_wake_recoil_resource(b))))return 0;
       const size_t row=(root[0x2f7]?0x59c:0x578)+(root[0x2f6]==4?12u:0u);
       return motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4);
    }
    const int landing=root[0x2f6]==2;
    if((root[0x2f6]&&!landing)||start||blend!=(landing?5u:2u)||
       flags!=(root[0x17c3]?2u:0u)||
       !(north?em27_recoil_resource(b):(registered_md1_recoil_resource(b)||gh_actor_motion_r103_wake_recoil_resource(b))))return 0;
    for(size_t row=landing?0x560:0x548;row<=(landing?0x568:0x558);row+=8)
       if(motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4))return 1;
    return 0;
 }
 if(root&&b->model->root.size>=0x568&&half(root+0x2f4)==0x7000&&b->work&&
    ((b->work->room==0x103&&half(root+0x2fe)==0x204&&(rd(root+0x564)==0x214||rd(root+0x564)==0x215))||
     (b->work->room==0x100&&b->model->root.size>=0x642&&half(root+0x640)==20&&rd(root+0x564)==0x200)||
     (b->work->room==0x101&&half(root+0x2fe)==0x202&&rd(root+0x564)==0x200)||
     gh_enemy_em27_wave_counter_owner(b->model)||gh_registered_em27_room363(b->model,NULL)))
  return registered_wave_counter_seek(b,motion,candidate,start,blend,flags);
 if (root && b->model->root.size > 0x17c3 && half(root + 0x2f4) == 0x0901 &&
     gh_actor_motion_opening_md2_air(b)) {
   const int landing = root[0x2f6] == 2;
   const size_t row = landing ? 0xa8c : 0xa84;
   return (!root[0x2f6] || landing) && !start && blend == (landing ? 0u : 3u) &&
          flags == 2u * root[0x17c3] && motion == rd(b->resource + row) &&
          candidate == rd(b->resource + row + 4);
 }
 if(root&&b->model->root.size>0x17c3&&half(root+0x2f4)==0x0901&&rd(root+0x564)==0x220){
  const int land=root[0x2f6]==2;
  return (!root[0x2f6]||land)&&!root[0x2f7]&&!start&&root[0x17c3]<=1&&
     flags==2u*root[0x17c3]&&blend==(land?0u:3u)&&
     registered_transform_row(b,land?0x5d8:0x1d10,motion,candidate);
 }
 if(root&&b->model->root.size>0x17c3&&half(root+0x2f4)==0x0901&&rd(root+0x564)==0x203){
  const int land=root[0x2f6]==2;
  const size_t row=land?0x5d8:0x5d0;
  return registered_attached_air(b)&&(!root[0x2f6]||land)&&!root[0x2f7]&&!start&&
     (int16_t)half(root+0x54a)>0&&rd(root+0x17ac)==half(root+0x54a)&&
     (rd(root+0x17b4)==12||gh_opening_escape_resource(b))&&
     root[0x17c3]<=1&&flags==2u*root[0x17c3]&&blend==(land?0u:3u)&&
     motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4);
 }
 if(root&&b->model->root.size>=0x568&&half(root+0x2f4)==0x0901&&b->work&&
    ((b->work->room==0x103&&(rd(root+0x564)==0x214||rd(root+0x564)==0x215))||
     ((b->work->room==0x101||b->work->room==0x105||
       gh_enemy_entry_model_is_r103_balcony(b->model))&&rd(root+0x564)==0x227))){
  const size_t row=root[0x2f6]?0x5d8:0x5d0;
  return (registered_boss_air(b)||gh_actor_motion_registered_card_air(b))&&
     (!root[0x2f6]||root[0x2f6]==2)&&!start&&
     flags==(root[0x17c3]?2u:0u)&&blend==(root[0x2f6]?0u:3u)&&
     motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4);
 }
 /* 253EBC..253ECC XORs the side and reads276468 for220/221/222
  * exactly as for the ordinary actors. Authenticate the own pair before
  * the generic mirrored-bind guard; the Move caller owns paid admission. */
 if (!start && blend == 5 && root && b->model->root.size > 0x17c3 && half(root + 0x2f4) == 0x701 &&
     root[0x2f6] <= 1 && root[0x2f7] <= 1 && root[0x17c3] <= 1 && flags == 2u * root[0x17c3] &&
     !rd(root + 0x6ec)) {
   const gh_enemy_entry *e = b->model->enemy_entry;
   const size_t row = e ? gh_enemy_fall_row_00253de8(e->b.boot_elf,e->b.boot_elf_bytes,rd(root+0x564),root[0x2f7],root[0x17c3],NULL) : 0;
   if ((row == 0x5e0 || row == 0x5e8) && registered_transform_row(b, row, motion, candidate))
     return 1;
 }
 if(flags==2&&!start&&blend==10&&root&&b->model->root.size>0x17c3&&root[0x17c3]==1&&
    rd(root+0x2f4)==0x02002300&&b->resource_bytes>=0x1ce8){
  const size_t row=half(root+0x54a)>half(root+0x548)/2?0x1cd0:0x1cdc;
  if(registered_transform_row(b,row,motion,candidate)||
     registered_transform_pair(b,row,row+8,motion,candidate))return 1;
 }
 /* 259DB8 resolves both ground orientations to 618 before applying 276468. */
 if(flags==2&&!start&&blend==3&&root&&b->model->root.size>0x17c3&&root[0x17c3]==1&&
    rd(root+0x2f4)==0x1401&&registered_transform_row(b,0x618,motion,candidate))return 1;
 if(flags==2&&!start&&blend==3&&root&&b->model->root.size>0x17c3&&root[0x17c3]&&
    half(root+0x2f4)==0x0e01&&!root[0x2f7]&&
    (rd(root+0x17b4)==80||
     ((rd(root+0x17b4)==12||rd(root+0x17b4)==24)&&gh_enemy_paid_hit(root,rd(root+0x17b4))))&&
    (!root[0x2f6]||root[0x2f6]==2)){
  const size_t row=(root[0x2f6]?0x1d40:0x1ce8)+((half(root+0x3ac)&0x200u)?0:8);
  if(registered_transform_row(b,row,motion,candidate))return 1;
 }
 if(flags==2&&!start&&blend==3&&root&&b->model->root.size>0x17c3&&root[0x17c3]&&
    half(root+0x2f4)==0x0401&&root[0x2f7]<=1&&rd(root+0x17b4)==80&&
    (root[0x2f6]==2||root[0x2f6]==4)){
  const size_t row=(root[0x2f7]?0x59c:0x578)+(root[0x2f6]==4?12:0);
  if(registered_transform_row(b,row,motion,candidate))return 1;
 }
 if(flags==2&&!start&&root&&b->model->root.size>0x17c3&&root[0x17c3]&&
    half(root+0x2f4)==0x0301&&!root[0x2f7]&&rd(root+0x17b4)==80&&
    ((!root[0x2f6]&&blend==2)||(root[0x2f6]==2&&blend==5))&&
    transform_recoil_row(b,motion,candidate,root[0x2f6]==2))return 1;
 if(flags==2&&!start&&blend==1&&root&&b->model->root.size>0x17c3&&
    root[0x17c3]&&rd(root+0x2f4)==0x6f00&&
    registered_transform_row(b,0x1d60,motion,candidate))return 1;
 /* 442ACC -> 258FF4: the transformed EM20 uses 276468's mirror
  * and one of the two own-resource rows after a zero-power hit. */
 if(!start&&blend==3&&root&&b->model->root.size>0x17c3&&
    rd(root+0x2f4)==0x1101&&half(root+0x2fe)==0x220&&rd(root+0x564)==0x220&&
    half(root+0x640)==0xff&&half(root+0x54a)&&rd(root+0x17ac)==half(root+0x54a)&&
    !rd(root+0x17b4)&&root[0x17c3]==1&&flags==2&&
    (registered_transform_row(b,0x5f8,motion,candidate)||
     registered_transform_row(b,0x600,motion,candidate)))return 1;
 /* 442A74 -> 258E24 selects one of two MD2 clips after Give2F. */
 if(root&&b->model->root.size>0x17c3&&rd(root+0x2f4)==0x1101&&
    half(root+0x2fe)==0x204&&rd(root+0x564)==0x20a&&b->work&&b->work->room==0x103){
    if(start||blend!=3||root[0x17c3]>1||flags!=2u*root[0x17c3]||
       rd(root+0x17b4)!=20||!half(root+0x54a)||rd(root+0x17ac)!=half(root+0x54a)+20u||
       !registered_arena_md2_resource(b,0xb04))return 0;
    for(size_t row=0xaf4;row<=0xafc;row+=8)
       if(motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4))return 1;
    return 0;
 }
 /* 43B154 -> 23D8A0 supplies B64/B68 to the same mirror call as MD1. */
 if(root&&b->model->root.size>=0x568&&rd(root+0x2f4)==0x6f00&&
    half(root+0x2fe)==0x204&&rd(root+0x564)==0x20a&&b->work&&b->work->room==0x103)
  return !start&&blend==1&&gh_actor_motion_arena_md2_deflect(b)&&flags==2u*root[0x17c3]&&
     motion==rd(b->resource+0xb64)&&candidate==rd(b->resource+0xb68);
 /* 23DA28 passes 276468's mirror only with this own 3BC/3C0 pair. */
 if(!start&&blend==1&&root&&b->model->root.size>0x17c3&&
    root[0x17c3]<=1&&flags==2u*root[0x17c3]&&rd(root+0x2f4)==0x6f00&&
    gh_actor_motion_arena_default_deflect(b)&&
    motion==rd(b->resource+0x3bc)&&candidate==rd(b->resource+0x3c0))return 1;
 /* 213F30 keeps 276468's mirror through 2140D0 and 214138. */
 if(flags==2&&!start&&blend==10&&root&&b->model->root.size>0x17c3&&root[0x17c3]&&
    half(root+0x2f4)==0x0700&&!root[0x2f6]&&root[0x2f7]<=1&&
    registered_transform_row(b,0x1c00,motion,candidate))return 1;
 /* Matched23566C passes the current mirror, start0/mix10 for EM20 grab.
  * The exact issued MD0/row is room-independent; this is not a new script. */
 if(flags==2&&!start&&blend==10&&root&&b->model->root.size>0x17c3&&root[0x17c3]&&
    half(root+0x2f4)==0x4b00&&root[0x2f6]<=1&&!root[0x2f7]&&
    registered_transform_row(b,0x1d90,motion,candidate))return 1;
 /* 21F5A4 forwards the current mirror for both 21A538 melee clips.
  * Only the near row has a second sequence for the highest rank. */
 if(flags==2&&!start&&blend==10&&root&&b->model->root.size>0x17c3&&
    root[0x17c3]&&rd(root+0x2f4)==0x1500&&
    (registered_transform_row(b,0x1c30,motion,candidate)||
     registered_transform_pair(b,0x1c30,0x1c38,motion,candidate)||
     registered_transform_row(b,0x1c44,motion,candidate)))return 1;
 if(flags==2&&!start&&blend==10&&root&&b->model->root.size>0x17c3&&
    root[0x17c3]==1&&rd(root+0x2f4)==0x1500&&
    gh_enemy_entry_r101_devil_matches(b->model->enemy_entry,root)&&
    (registered_transform_row(b,0x1c28,motion,candidate)||
     registered_transform_row(b,0x1cb8,motion,candidate)||registered_transform_pair(b,0x1cb8,0x1cc0,motion,candidate)||
     registered_transform_row(b,0x1cc4,motion,candidate)||registered_transform_pair(b,0x1cc4,0x1ccc,motion,candidate)))return 1;
 /* 21FD50 sends the same mirror through all three EM20 combo calls. */
 if(flags==2&&!start&&root&&b->model->root.size>0x17c3&&root[0x17c3]==1&&
    half(root+0x2f4)==0x1600&&!root[0x2f7]&&!rd(root+0x6ec)){
  const unsigned phase=root[0x2f6];
  const size_t row=phase==2?0x1c7c:phase==4?0x1c90:0x1ca4;
  if((phase==2||phase==4||phase==6)&&blend==(phase==2?5u:2u)&&
     (registered_transform_row(b,row,motion,candidate)||
      registered_transform_pair(b,row,row+8,motion,candidate)))return 1;
 }
 /* 257D34 preserves the selected side while the stunned target
  * rises from a 5E0/5E8 landing. 17CC selects the 358 recovery. */
 if(root&&b->model->root.size>=0x17d0&&rd(root+0x2f4)==0xd01&&
    gh_enemy_entry_model_is_r103_balcony(b->model)&&half(root+0x3ac)==0x218&&
    (rd(root+0x16d0)&0x80u)&&scalar(root+0x17cc)>0)
    return !rd(root+0x6ec)&&registered_balcony_resource(b,0x360)&&
       half(root+0x54a)&&rd(root+0x17b4)==12&&rd(root+0x17ac)==half(root+0x54a)+12u&&
       rd(root+0x17ac)<=half(root+0x548)&&
       ordinary_rise_parameters(b,motion,candidate,start,blend,flags,1);
 /* The activation pulse and both kicks can enter 24E980.
  * Validate the retained loss before generic bit 40 admission. */
 if(root&&b->model->root.size>0x17c3&&rd(root+0x2f4)==0x20101&&
    (rd(root+0x17b4)==5||rd(root+0x17b4)==12||rd(root+0x17b4)==24)&&gh_enemy_entry_model_is_r103_balcony(b->model))
    return !start&&blend==2&&root[0x17c3]<=1&&flags==(0x40u|2u*root[0x17c3])&&
       !rd(root+0x6ec)&&registered_balcony_resource(b,0x548)&&
       half(root+0x54a)&&rd(root+0x17ac)==half(root+0x54a)+rd(root+0x17b4)&&
       rd(root+0x17ac)<=half(root+0x548)&&
       (rd(root+0x17b4)==5||(root[0x17b8]==2&&
        (rd(root+0x17b4)==24?half(root+0x3ac)==0x940:
         (half(root+0x3ac)==0||half(root+0x3ac)==0x840||gh_enemy_em27_ordinary_sweep_flags(half(root+0x3ac))))))&&
       motion==rd(b->resource+0x540)&&candidate==rd(b->resource+0x544);
 /*43DE00/04 ->24D374, then24D3B8 chooses start0 or10 with
  * one draw.24D3FC adds40 to the actual mirror; rawt1=0 releases. */
 if (blend == 2 && root && b->model->root.size > 0x17c3 && root[0x17c3] <= 1 &&
     flags == (0x40u | 2u * root[0x17c3]) && rd(root + 0x2f4) == 0x20001u &&
     (!start || start == 0x41200000u) && !rd(root + 0x6ec) &&
     (rd(root + 0x564) == 0x220 || rd(root + 0x564) == 0x221) &&
     (rd(root + 0x17b4) == 3 || rd(root + 0x17b4) == 4) && half(root + 0x54a) &&
     rd(root + 0x17ac) == half(root + 0x54a) + rd(root + 0x17b4) &&
     rd(root + 0x17ac) <= half(root + 0x548) && registered_transform_row(b, 0x540, motion, candidate))
   return 1;
 /* 43E370 selects 24E918. 24E96C adds bit 40 to the mirror. */
 if(!start&&blend==2&&root&&b->model->root.size>0x17c3&&root[0x17c3]<=1&&
    flags==(0x40u|2u*root[0x17c3])&&rd(root+0x2f4)==0x20101&&!rd(root+0x6ec)&&
    registered_transform_row(b,0x540,motion,candidate))return 1;
 /* 25825C and 2589BC select the unarmed 220 stun and return pairs. */
 if(flags==2&&!start&&root&&b->model->root.size>0x17c3&&root[0x17c3]&&
    !rd(root+0x6ec)&&((rd(root+0x2f4)==0x0f01&&blend==3&&registered_transform_row(b,0x5f0,motion,candidate))||
     (rd(root+0x2f4)==0x80f01&&blend==10&&registered_transform_row(b,0x1bc0,motion,candidate))))return 1;
 /* Original211F1C/212550 pass276468's current mirror, start0/mix10.
  * Only the issued own220 MD0 and the exact idle/turn row are admitted. */
 if(flags==2&&!start&&blend==10&&root&&b->model->root.size>0x17c3&&root[0x17c3]&&
    (rd(root+0x2f4)==0||rd(root+0x2f4)==0x00020000u)&&
    registered_transform_row(b,root[0x2f6]?0x1bc8:0x1bc0,motion,candidate))return 1;
 /* Matched23B23C/23B5B8 own220: rawt1 zero, start zero, mirror2. */
 if(flags==2&&!start&&root&&b->model->root.size>0x17c3&&root[0x17c3]&&
    half(root+0x2f4)==0x6900&&root[0x2f7]<=1&&
    ((!root[0x2f6]&&blend==3&&registered_transform_row(b,0x1d50,motion,candidate))||
     (root[0x2f6]==2&&blend==10&&registered_transform_row(b,0x1d58,motion,candidate))))return 1;
 if(flags==2&&!start&&blend==2&&root&&b->model->root.size>0x17c3&&root[0x17c3]&&
    (rd(root+0x2f4)==1||rd(root+0x2f4)==0x101)&&
    transform_front_row(b,motion,candidate,root[0x2f5]==1))return 1;
 if(flags==2&&!start&&blend==10&&root&&b->model->root.size>0x17c3&&
    (rd(root+0x2f4)==0x6b00||rd(root+0x2f4)==0x6c00)&&root[0x17c3]&&registered_transform_recovery_row(b,motion,candidate))
  return 1;
 int leap=md1_fall_mirror_start(b,motion,candidate,start,blend,flags);
 if(flags==2&&!start&&gh_actor_motion_registered_em0a_fall(b)){
  const uint8_t *p=b->model->root.bytes;
  const size_t row=!p[0x2f6]&&blend==3?0xb4c:p[0x2f6]==2&&!blend?0xb54:SIZE_MAX;
  if(row!=SIZE_MAX&&motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4))leap=1;
 }
 const int em27=registered_em27_motion_parameters(b,motion,candidate,start,blend,flags);
 if(flags==2&&registered_em02_counter_seek(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r303_em78_attack_parameters(b,motion,candidate,start,blend,flags))return 1;
 if(registered_r303_partner_motion(b,motion,candidate,start,blend,flags))return 1;
 if(registered_default_partner_motion(b,motion,candidate,start,blend,flags))return 1;
 if(gh_r101_md3_square_death_parameters(b,motion,candidate,start,blend,flags))return 1;
 const int registered_mirror=registered_enemy_mirror_backend(b,motion,candidate,start,blend,flags);
 /* An accepted own-resource mirror has already validated its flags and
  * nonzero blend. Avoid rescanning the same arena bundle for every lane. */
 if(registered_mirror&&!start&&flags==2&&blend)return 1;
 /* 255EB0 publishes 0801/2 while the last 630 sample is live.
  * 254450 installs 5C0 even when the object hit was nonfatal. */
 if (root && b->model->root.size >= 0x1944 && rd(root + 0x2f4) == 0x20801u && !start && blend == 3 &&
     gh_r100_om307_getup_binding(b) && rd(root + 0x17b4) == 10 && rd(root + 0x564) == 0x203 &&
     flags == 2u * root[0x17c3] && motion == rd(b->resource + 0x5c0) &&
     candidate == rd(b->resource + 0x5c4))
   return 1;
 if(gh_r100_om307_getup_parameters(b,motion,candidate,start,blend,flags))return 1;
 const int counter=registered_default_counter_motion(b,motion,candidate,start,blend,flags);
 const int flip=registered_default_flip_motion(b,motion,candidate,start,blend,flags);
 const int rear=registered_square_rear_motion(b,motion,candidate,start,blend,flags);
 const int evade=registered_default_evade_motion(b,motion,candidate,start,blend,flags);
 const int home=registered_em0a_movement_motion(b,motion,candidate,start,blend,flags);
 if(flags==2&&!start&&registered_arena_projectile_resource(b)&&root[0x17c3]){
  size_t row=0;
  if(half(root+0x2f4)==0x0401&&blend==3&&root[0x2f7]<=1&&
     (root[0x2f6]==2||root[0x2f6]==4))
   row=(root[0x2f7]?0x59c:0x578)+(root[0x2f6]==4?12u:0u);
  if(rd(root+0x2f4)==0x0102&&blend==5){
   row=(half(root+0x3ac)&0x200u)?0x380:0x370;
   if(motion!=rd(b->resource+row)||candidate!=rd(b->resource+row+4))row+=8;
  }
  if(row&&b->resource_bytes>=row+8&&motion==rd(b->resource+row)&&candidate==rd(b->resource+row+4))return 1;
 }
 const int wall=flags==2&&!start&&blend==3&&gh_actor_motion_registered_em0a_wall_clip(b,motion,candidate)&&
    b->model->root.bytes[0x17c3];
 return !(flags&~(gh_actor_motion_begin_flags(b)|((leap||em27||registered_mirror||counter||flip||rear||evade||wall||home)?2u:0u)))&&
    (!start||gh_actor_motion_seek_start_for_motion(b,motion,candidate,start,blend,flags))&&(!flags||blend||leap||registered_mirror);
}

int gh_actor_motion_seek_start(const gh_actor_motion_bindings *b,uint32_t start_bits,
 uint32_t blend_frames,uint16_t flags){
 if(!b||!b->model||!b->model->root.bytes||b->model->root.size<0x5ac)return 0;
 const uint8_t *p=b->model->root.bytes;
 const uint16_t kind=half(p+0x2fe);
 const uint32_t dependency=rd(p+0x564);
 if(kind==0x100&&b->work&&b->work->room==0x103&&b->model->root.original_vtable214==0x41d220&&
    half(p+0x2f4)==0x0501&&!p[0x2f6]&&!p[0x2f7]&&blend_frames==2&&!flags)
  return start_bits==0x41700000u; /* 11B3E8 starts the original PL00 270 row at 15. */
 if(kind==0x100&&b->model->root.original_vtable214==0x41d220&&
    half(p+0x2f4)==0x0700&&!p[0x2f6]&&!p[0x2f7]&&blend_frames==3&&!flags)
  return start_bits==0x40000000u; /* 10D0E0 starts each forward evade clip at frame two. */
 /* 1274B8 starts skill29 at five; 1293E8 keeps the style-selected blend.
  * 5E8 still names the previous skill until ComboObj_startNext completes.
  * Both configured strike sides identify this already selected PL00 call. */
 if(kind==0x100&&b->model->root.original_vtable214==0x41d220&&
    b->model->root.size>=0x1684&&half(p+0x2f4)==0x0b00&&!p[0x2f6]&&
    rd(p+0x1660)==1&&rd(p+0x1664)==1&&
    rd(p+0x1670)==0x12&&rd(p+0x1674)==0x12&&flags==0x40u&&
    blend_frames==(half(p+0x5f2)==3?5u:7u))
  return start_bits==0x40a00000u;
 /* 126F54 applies the one-frame seek to skills13/14/15, regardless of
  * their equipped slot. 5E8 is not updated until this begin succeeds. */
 if(kind==0x100&&b->model->root.original_vtable214==0x41d220&&
    b->model->root.size>=0x1684&&half(p+0x2f4)==0x0b00&&!p[0x2f6]&&
    !rd(p+0x1660)&&!rd(p+0x1664)&&rd(p+0x1670)==7&&rd(p+0x1674)==7&&
    half(p+0x1680)==10&&half(p+0x1682)==10&&flags==0x40u&&
    blend_frames==(half(p+0x5f2)==3?5u:7u))
  return start_bits==0x3f800000u;
 if(kind==0x204&&b->work&&b->work->room==0x103&&b->model->root.size>=0x1651&&
    !p[0x2f4]&&!p[0x2f6]&&!flags){
  const unsigned stamp=half(p+0x640);
  if(dependency==0x215&&stamp==1&&p[0x2f5]==0x7d&&blend_frames==10)
   return start_bits==0x41c80000u; /* 242754 starts EM15's first 7D clip at 25. */
  if(p[0x1650]==24&&stamp>=2&&stamp<=7&&p[0x2f5]==1&&!blend_frames&&
     dependency==(stamp<4?0x200u:stamp<6?0x20au:0x203u)){
   /* 20FBB8's appearance-18 table staggers these R103 rows by stamp. */
   const float start=(float)(7u-stamp);
   return start_bits==rd((const uint8_t *)&start);
  }
 }
 if(kind==0x220&&dependency==0x220&&b->work&&b->work->room==0x100&&
    b->model->root.size>=0x642&&half(p+0x640)==0xff&&!p[0x2f4]&&
    p[0x2f5]==0x12&&!p[0x2f6]&&blend_frames==2&&!(flags&~2u))
  return start_bits==0x40000000u; /* 21821C starts the original retreat at frame 2. */
 if(kind==0x203&&dependency==0x250&&b->work&&b->work->room==0x104&&
    b->model->root.size>=0x17c4&&b->model->root.original_vtable214==0x4479c8&&
    !half(p+0x640)&&half(p+0x2f4)==0x0a00&&!p[0x2f6]&&!p[0x2f7]&&
    blend_frames==3&&flags==(p[0x17c3]?0x42u:0x40u))
  return start_bits==0x40e00000u; /* R104 EM03 variant zero at 21521C. */
 if(kind!=0x202)return 0;
 if(dependency!=0x200&&dependency!=0x202&&dependency!=0x203&&dependency!=0x20a)return 0;
 if(b->work&&b->work->room==0x100&&b->model->root.size>0x1650&&
    !p[0x2f4]&&p[0x2f5]==0x70&&!p[0x2f6]&&!p[0x2f7]&&blend_frames==2&&!(flags&~2u)){
  const unsigned stamp=half(p+0x640);
  const int opening=!p[0x1650]&&(((stamp==29||stamp==32)&&dependency==0x202)||
      ((stamp==19||stamp==30)&&dependency==0x203)||(stamp==31&&dependency==0x200));
  const int north=dependency==0x200&&stamp==10&&b->model->root.size>=0x16c8&&
      p[0x1650]==5&&rd(p+0x16c4)==6;
  if(opening||north)return start_bits==0x40000000u; /* Original 23E6B0 starts at sample two. */
 }
 if(!p[0x2f4]&&p[0x2f5]==0x71&&!p[0x2f6]&&blend_frames==10&&!flags)
  return start_bits==0x41a00000u||start_bits==0x42700000u;
 const int east_rear=dependency==0x200&&b->work&&b->work->room==0x102&&
    b->model->root.size>0x17c3&&b->model->root.original_vtable214==0x4479c8&&
    half(p+0x640)==3&&p[0x1650]==1&&!p[0x2f7]&&flags==(p[0x17c3]?0x42u:0x40u);
 return (east_rear||(dependency==0x20a&&flags==0x40u))&&
    p[0x2f4]==1&&!p[0x2f5]&&p[0x2f6]==2&&blend_frames==2&&
    (!start_bits||start_bits==0x41200000u);
}

int gh_actor_motion_seek_start_for_motion(const gh_actor_motion_bindings *b,
 size_t motion,size_t candidate,uint32_t start_bits,uint32_t blend_frames,uint16_t flags)
{
 if(gh_r200_em1a_stun_parameters(b,motion,candidate,start_bits,blend_frames,flags))return 1;
 if(gh_r200_at07_goto_parameters(b,motion,candidate,start_bits,blend_frames,flags))return 1;
 if(gh_r200_grab_parameters(b,motion,candidate,start_bits,blend_frames,flags))return 1;
 if(gh_r200_counter_parameters(b,motion,candidate,start_bits,blend_frames,flags))return 1;
 if(gh_r200_square_parameters(b,motion,candidate,start_bits,blend_frames,flags))return 1;
 if(gh_em56_counter70_parameters(b,motion,candidate,start_bits,blend_frames,flags))return 1;
 if(gh_em56_guard_parameters(b,motion,candidate,start_bits,blend_frames,flags))return 1;
 if(gh_em1f_clone_initial_parameters(b,motion,candidate,start_bits,blend_frames,flags))return 1;
 if(gh_enemy3031_motion_parameters(b,motion,candidate,start_bits,blend_frames,flags))return 1;
 if(r501_deck_walk_parameters(b,motion,candidate,start_bits,blend_frames,flags))return 1;
 if(gh_r507_em42_follow_parameters(b,motion,candidate,start_bits,blend_frames,flags))return 1;
 if(later_appearance24_motion(b,motion,candidate,start_bits,blend_frames,flags))return 1;
 if(gh_r206_wall_evade_parameters(b,motion,candidate,start_bits,blend_frames,flags))return 1;
 /* 2151E8 seeks four samples into 205's variant-zero rear evade. */
 if(start_bits==0x40800000u&&blend_frames==3&&flags==0x40&&b&&b->model&&b->model->enemy_entry&&
    b->work&&b->work->room==0x202&&b->model->work==b->work&&
    gh_r202_escort_model(b->model,&b->model->enemy_entry->object.view)){
  const gh_object_view *r=&b->model->enemy_entry->resource;
  const uint8_t *p=b->model->root.bytes;
  return b->resource==r->bytes&&b->resource_bytes==r->file_extent&&r->file_extent>=0x15ac&&
   rd(p+0x2f4)==0xa00&&!p[0x17c3]&&!rd(p+0x6ec)&&!rd(p+0x6f0)&&
   motion==rd(r->bytes+0x15a4)&&candidate==rd(r->bytes+0x15a8);
 }
 if(gh_r500_em0e_attack_parameters(b,motion,candidate,start_bits,blend_frames,flags))return 1;
 if(gh_r500_em0e_wait_parameters(b,motion,candidate,start_bits,blend_frames,flags))return 1;
 if(r500_appearance1a_motion(b,motion,candidate,start_bits,blend_frames,flags))return 1;
 if(start_bits==0x41200000u&&!blend_frames&&!flags&&gh_actor_motion_r202_entry_owner(b)&&
    rd(b->model->root.bytes+0x2f4)==0x00027700u&&motion==rd(b->resource+0x18f0)&&candidate==rd(b->resource+0x18f4))return 1; /* Original2413D0. */
 if(start_bits&&r608_event_motion(b,motion,candidate,start_bits,blend_frames,flags))return 1;
 /* 4333E0/433600 stagger groups 24 and 25 by the original EMS stamp.
  * Check the active MD pair here as well as the requested sample. */
 if(start_bits&&b&&b->model&&b->model->root.bytes&&b->model->root.size>0x17c3&&
    (half(b->model->root.bytes+0x2fe)==0x20b||
     (b->work&&b->work->room==0x405&&half(b->model->root.bytes+0x2fe)==0x20a))&&
    rd(b->model->root.bytes+0x2f4)==0x100){
  const gh_enemy_entry *e=b->model->enemy_entry;
  const uint8_t *p=b->model->root.bytes;
  if(!b->work||!e||e->b.work!=b->work||e->object.view.bytes!=p||flags||blend_frames||
     p[0x17c3]||p[0x1650]!=e->request.appearance||half(p+0x640)!=e->request.entry_number||
     !(gh_enemy_stage3_is_cem00_entry(&e->request,b->work->room)||
       (b->work->room==0x405&&gh_enemy_stage4_is_cem00_entry(&e->request,b->work->room)))||
     !gh_enemy_entry_model_has_registered_resource(b->model)||
     b->resource!=e->resource.bytes||b->resource_bytes!=e->resource.file_extent)return 0;
  const uint32_t dep=rd(p+0x564);
  size_t row;
  float sample;
  if(p[0x1650]==24){
    if (b->work->room == 0x405) {
      unsigned txe = 0;
      uint32_t expected = e->request.dependency_kind;
      gh_enemy_texture_exchange_selection_002082c0(expected, e->request.dependency_flags, &txe, &expected);
      if (dep != expected)
        return 0;
      row = (dep == 0x240 || dep == 0x24a) ? 0x3f4 : 0x13f8; /*433400. */
    } else
      row = dep == 0x21e ? 0x13f8 : dep == 0x245 ? 0xbcc : 0x3f4;
    sample = (float)(7u - (e->request.entry_number & 7u));
  }else if(p[0x1650]==25&&e->request.entry_number==7){row=0x43c;sample=25;}
  else return 0;
  uint32_t bits;memcpy(&bits,&sample,4);
  return bits==start_bits&&b->resource_bytes>=row+8&&motion==rd(b->resource+row)&&
    candidate==rd(b->resource+row+4);
 }
 if(start_bits&&registered_state71_idle_seek(b,motion,candidate,start_bits,blend_frames,flags))return 1;
 if(registered_square_rear_motion(b,motion,candidate,start_bits,blend_frames,flags))return 1;
 if(registered_em02_counter_seek(b,motion,candidate,start_bits,blend_frames,flags))return 1;
 if(start_bits&&gh_actor_motion_registered_transform_retreat(b,motion,candidate,start_bits,blend_frames,flags))return 1;
 /* Start zero uses157B98's ordinary root seeds, not the nonzero seek path. */
 if(start_bits&&registered_default_evade_motion(b,motion,candidate,start_bits,blend_frames,flags))return 1;
 if(start_bits&&registered_wave_counter_seek(b,motion,candidate,start_bits,blend_frames,flags))return 1;
 if(b&&b->model&&b->model->root.bytes&&b->model->root.size>=0x300){
  const uint8_t *p=b->model->root.bytes;
  if(half(p+0x2fe)==0x100&&b->model->root.original_vtable214==0x41d220&&
     half(p+0x2f4)==0x0b00&&!p[0x2f6])
   return flags==0x40u&&gh_player_combo_motion_seek_supported(b,motion,candidate,
       start_bits,blend_frames);
 }
 if(start_bits&&registered_arena_md1_reaction_parameters(b,motion,candidate,start_bits,blend_frames,flags))return 1;
 return gh_actor_motion_seek_start(b,start_bits,blend_frames,flags);
}

/* Actual 157568 seeds the root tracks at start - motion speed before the
 * first step. Flag 40 copies only the previous translation, in 157B98. */
static gh_actor_motion_status seed_seek_root(gh_actor_motion *s,uint8_t *p){
 float start;
 memcpy(&start,&s->start_frame_bits,4);
 const float speed=scalar(p+0x444);
 if(speed>start)return GH_ACTOR_MOTION_OK;
 fenv_t env;
 if(feholdexcept(&env))return fail(s,0x157568,0x430);
 if(fesetround(FE_TOWARDZERO)){(void)fesetenv(&env);return fail(s,0x157568,0x430);}
 volatile float time=start-speed;
 if(fesetenv(&env))return fail(s,0x157568,0x430);
 float root[9]={0,0,0,0,0,0,1,1,1};
 for(unsigned i=0;i<s->motion.count;i++){
  gh_motion_track track;
  if(gh_motion_track_at(&s->motion,i,&track))return GH_ACTOR_MOTION_BOUNDS;
  if(track.part==0x7f)break;
  if(track.part!=0xff||track.channel>8)continue;
  uint32_t pc=0;
  gh_motion_cache cache;
  float value;
  if(gh_motion_sample_reference(&s->motion,i,time,&value,&cache,&pc))
   return fail(s,pc?pc:0x159ad0,i);
  if(track.channel<3){
   if((track.method==1||track.method==3||track.method==5)&&track.keys<=1)value=0;
   else s->caches[i]=cache;
  }
  root[track.channel]=value;
 }
 if(s->flags&2u)root[0]=-root[0];
 memcpy(p+0x310,root,12);
 if(s->flags&0x40u)memcpy(p+0x320,root,12);
 memcpy(p+0x340,root+3,12);
 memcpy(p+0x370,root+6,12);
 return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status begin_motion(gh_actor_motion*s,const gh_actor_motion_bindings*b,size_t motion,size_t sequence,uint32_t start_frame_bits,uint32_t blend_frames,uint16_t flags,int direct_initial){
 if(!s||!b||!b->model||!b->model->parts_ready||!b->model->root.bytes||b->model->part_count>255||!b->resource||!b->work)return GH_ACTOR_MOTION_ARGUMENT;
 /* The direct NULL-sequence path is also used by the original 0x4E0
  * kind500 model. Its direct init and step only access fields up to 448. */
 size_t required=direct_initial&&sequence==SIZE_MAX&&!b->ik_globals?0x44c:0x5ac;
 if(b->model->root.size<required)return GH_ACTOR_MOTION_ARGUMENT;
 uint8_t*p=b->model->root.bytes;
 const int seek=gh_actor_motion_seek_start_for_motion(b,motion,sequence,start_frame_bits,blend_frames,flags);
 if(!gh_actor_motion_parameters_supported(b,motion,sequence,start_frame_bits,blend_frames,flags))return fail(s,0x157568,flags?flags:start_frame_bits);
 if(blend_frames&&b->model->native_identity!=b->model)return GH_ACTOR_MOTION_ARGUMENT;
 if(blend_frames&&(!b->ik_globals||!b->ik_globals->initialized||(b->model->blend_globals&&b->model->blend_globals!=b->ik_globals)))return fail(s,0x156d70,0);
 if(s->bound&&(s->initial_zero_rate!=(unsigned)(direct_initial==2)||s->b.model!=b->model||s->b.resource!=b->resource||s->b.work!=b->work||s->motion.offset!=motion||s->sequence_offset!=sequence||s->flags!=flags||s->start_frame_bits!=start_frame_bits||s->blend_frames!=blend_frames))return GH_ACTOR_MOTION_BUSY;
 if(s->bound&&s->b.ik_globals&&b->ik_globals!=s->b.ik_globals)return GH_ACTOR_MOTION_BUSY;
 s->frontier=0;s->detail=0;
 if(!s->bound){
  s->original_call=(gh_actor_motion_invocation){0};
  if(!direct_initial){
   if(rd(p+0x428)||rd(p+0x42c))return fail(s,0x2a84a8,0x42c);
   if(!isfinite(scalar(p+0x5a8))||scalar(p+0x5a8)<=0)return fail(s,0x157568,0x5a8);
  }
  if(!isfinite(scalar(p+0x34c)))return fail(s,0x157568,direct_initial?0x34c:0x5a8);
  gh_motion_view view;if(gh_motion_open_mtb3(b->resource,b->resource_bytes,motion,&view))return GH_ACTOR_MOTION_BOUNDS;
  float start;memcpy(&start,&start_frame_bits,4);
  if(start_frame_bits&&start>(float)(view.frames-1))return fail(s,0x157568,0x430);
  if(sequence!=SIZE_MAX&&!span(b->resource_bytes,sequence,4))return GH_ACTOR_MOTION_BOUNDS;
  int sequence_valid=sequence!=SIZE_MAX&&!memcmp(b->resource+sequence,"SEQ\0",4);
  if(sequence_valid&&!span(b->resource_bytes,sequence,0x18))return GH_ACTOR_MOTION_BOUNDS;
  s->b=*b;s->motion=view;s->sequence_offset=sequence;s->flags=flags;s->start_frame_bits=start_frame_bits;s->blend_frames=blend_frames;s->step_stage=0;s->sequence_stage=0;s->sequence_pending=0;s->sequence_valid=(uint8_t)sequence_valid;s->initial_zero_rate=(uint8_t)(direct_initial==2);s->bound=1;b->model->motion_owner=s;
 }
 if(s->complete)return GH_ACTOR_MOTION_OK;
 if(!s->stage){
  if(!direct_initial){
   int kind=(int16_t)half(p+0x570);if(kind!=-1){gh_actor_motion_status e=effect(s,kind,rd(p+0x574));if(e)return e;}
   p[0x570]=p[0x571]=0xff;wr(p+0x574,2);
  }
  s->stage=1;
 }
 if(s->stage==1){
  /* FreshBegin has provenNULL oldSEQ; repeatedcalls enter this stage
   * only AFTER genuine oldSEQ/570 release via motion_call (or originalskip).
   * Native42C identity is sequence_valid, rawzero is merelya pointertoken. */
  if(blend_frames){gh_actor_motion_status e=capture_blend(s);if(e)return e;}
  wr(p+0x428,0); /* Native owner carries the original motion pointer. */
  wr(p+0x430,start_frame_bits);
  p[0x434]=(uint8_t)flags;p[0x435]=0;
  wr(p+0x440,0x3f800000);
  wr(p+0x444,direct_initial==2?0:direct_initial?0x3f800000:rd(p+0x5a8));
  float duration=0;
  if(blend_frames){fenv_t env;if(feholdexcept(&env))return GH_ACTOR_MOTION_UNSUPPORTED;if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_ACTOR_MOTION_UNSUPPORTED;}volatile float frames=(float)blend_frames;if(b->work->phase569==1)frames=frames+frames;duration=frames;if(fesetenv(&env))return GH_ACTOR_MOTION_UNSUPPORTED;}
  p[0x436]=0;
  memcpy(p+0x438,&duration,4);memcpy(p+0x43c,&duration,4);
  wr(p+0x42c,0); /* Native sequence_valid carries the selected SEQ pointer. */
  const unsigned vectors[]={0x310,0x320,0x330,0x340,0x350,0x360};for(unsigned i=0;i<6;i++)memset(p+vectors[i],0,12);wr(p+0x35c,rd(p+0x34c));wr(p+0x27c,blend_frames?0x3f800000:0);s->stage=2;
 }
 if(s->stage==2){gh_actor_motion_status e=reset_pose(s);if(e)return e;s->stage=3;}
 if(s->stage==3){
  for(unsigned i=0;i<s->motion.count;i++){gh_motion_track track;if(gh_motion_track_at(&s->motion,i,&track))return GH_ACTOR_MOTION_BOUNDS;
   if(track.part==0x7f)break;float value;uint32_t f=0;gh_motion_status e=gh_motion_sample_reference(&s->motion,i,0,&value,&s->caches[i],&f);
   if(e)return fail(s,f?f:0x1595f8,i);
   if((track.method==1||track.method==3||track.method==5)&&track.keys<=1){s->caches[i].method=0;s->caches[i].first_value=0;}
   /* 157B98 seeds previous translation from the initial root sample. */
   if(!seek&&(flags&0x40u)&&track.part==0xff&&track.channel<3){
    if((track.method==1||track.method==3||track.method==5)&&track.keys<=1)value=0;
    memcpy(p+0x310+track.channel*4,&value,4);
    memcpy(p+0x320+track.channel*4,&value,4);
   }
  }
  if(seek){gh_actor_motion_status status=seed_seek_root(s,p);if(status)return status;}
  s->stage=4;
 }
 if(s->stage==4){wr(p+0x448,0x3f800000);wr(p+0x250,rd(p+0x250)&~0x20u);
  for(unsigned i=0;i<b->model->part_count;i++){uint8_t*q=b->model->parts[i].bytes;wr(q+0x158,0);wr(q+0x154,rd(q+0x154)&0xffb01ff7u);}s->stage=5;}
 if(s->stage==5&&b->ik_globals){unsigned part=0;gh_actor_motion_status e=gh_actor_motion_ik_00152448(b->model,&s->motion,b->ik_globals,GH_STATIC_BINARY32_REFERENCE,&s->frontier,&part);s->detail=part;if(e)return e;s->b.ik_globals=b->ik_globals;s->complete=1;return GH_ACTOR_MOTION_OK;}
 if(s->stage==5){
  while(s->release_index<b->model->part_count){unsigned i=(unsigned)s->release_index;uint32_t control=0;
   for(unsigned k=0;k<s->motion.count;k++){gh_motion_track t;if(gh_motion_track_at(&s->motion,k,&t))return GH_ACTOR_MOTION_BOUNDS;if(t.part==0x7f||t.part==i){control=t.control;break;}}
   if((control&255)!=0)return fail(s,0x152448,i); /* actualIK dependency, not a sampled bindpose */
   s->release_index++;
  }s->complete=1;
 }
 return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_actor_motion_begin_initial_00157568(gh_actor_motion *state,
 const gh_actor_motion_bindings *bindings,size_t motion,size_t sequence)
{
 return begin_motion(state,bindings,motion,sequence,0,0,0,1);
}

gh_actor_motion_status gh_actor_motion_begin_initial_zero_rate_00157568(gh_actor_motion *state,
 const gh_actor_motion_bindings *bindings,size_t motion,size_t sequence)
{
 return begin_motion(state,bindings,motion,sequence,0,0,0,2);
}

gh_actor_motion_status gh_actor_motion_begin_parameters_002a8578(gh_actor_motion*s,
 const gh_actor_motion_bindings*b,size_t motion,size_t sequence,uint32_t start_frame_bits,
 uint32_t blend_frames,uint16_t flags)
{
 return begin_motion(s,b,motion,sequence,start_frame_bits,blend_frames,flags,0);
}

gh_actor_motion_status gh_actor_motion_begin_002a8578(gh_actor_motion*s,const gh_actor_motion_bindings*b,size_t motion,size_t sequence,uint16_t flags){return gh_actor_motion_begin_parameters_002a8578(s,b,motion,sequence,0,0,flags);}
