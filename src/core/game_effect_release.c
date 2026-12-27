#include "game_effect_create.h"
#include "game_effect_em6a.h"
#include "game_effect_r704_attack.h"
#include <string.h>
static uint32_t rd(const uint8_t*p){uint32_t x;memcpy(&x,p,4);return x;}
/* EV25 issues Erase(NULL,0,2) on the free room flash. The first
 * record is ESP06, followed by the flash and its 30 sprite rows. */
static int event_room_flash(const gh_game_effects *effects, uint32_t profile, gh_effect_view row)
{
 if (!effects || !effects->event_registered_41c || profile!=0x20001u ||
     !row.bytes || row.size!=0x2f0) return 0;
 gh_effect_view group;
 if (gh_effect_est_at_00306030(effects,1,2,&group) || !group.bytes ||
     group.size<16+32*0x2f0 || rd(group.bytes+4)!=32) return 0;
 const uint8_t *first=group.bytes+16;
 if (rd(first)!=0x1e3e0010u || rd(first+0x130)!=0x6000001u ||
     rd(first+0xbc)!=0xff0001u || rd(first+0xc0)!=0x10000u) return 0;
 for (unsigned i=0;i<32;i++) if (row.bytes==first+i*0x2f0)
  return !rd(row.bytes+0x2a0) && !row.bytes[0x136] &&
      row.bytes[0x133]==(i==0?6:i==1?8:0) && row.bytes[0xbe]==(i==1?0xfc:0xff);
 return 0;
}
/* EV22 clears the four unattached CORE 09 rows as one kind-1 effect.
 * Match the registered table and the original sprite, distortion pair
 * and grid in order. A tag alone is not ownership of a live child. */
static int core_flash_row(const gh_game_effects *effects, uint32_t profile, gh_effect_view row)
{
  if (!effects || profile != 0x90000u || !row.bytes || row.size != 0x2f0)
    return 0;
  gh_effect_view group;
  if (gh_effect_est_at_00306030(effects, 0, 9, &group) || !group.bytes || group.size < 16 + 4 * 0x2f0 ||
      rd(group.bytes + 4) != 4)
    return 0;
  static const uint32_t keys[4][5] = {{0x1e3e8010, 0xfffc0001, 0x10000, 0xff000100, 0x00000001},
                                      {0x1e3e0010, 0xfffc0001, 0x20001, 0xff000100, 0x07000001},
                                      {0x1e3e8010, 0xfffc0001, 0x10000, 0xff000000, 0x07000001},
                                      {0x1e3e8010, 0x00fc0001, 0x60005, 0xff000000, 0x08000001}};
  int member = 0;
  for (unsigned i = 0; i < 4; i++) {
    const uint8_t *r = group.bytes + 16 + i * 0x2f0;
    if (rd(r) != keys[i][0] || rd(r + 4) != 0x800000u || rd(r + 0xbc) != keys[i][1] ||
        rd(r + 0xc0) != keys[i][2] || rd(r + 0x128) != keys[i][3] || rd(r + 0x130) != keys[i][4] ||
        rd(r + 0x134) || rd(r + 0x2a0))
      return 0;
    if (row.bytes == r)
      member = 1;
  }
  return member;
}
static int final_room_burst_row(const gh_game_effects*effects,uint32_t profile,gh_effect_view row)
{
 if(!effects||profile!=0x20001u||!row.bytes||row.size!=0x2f0)return 0;
 gh_effect_view est;if(gh_effect_est_at_00306030(effects,1,2,&est)||!est.bytes||est.size!=16+28*0x2f0||rd(est.bytes+4)!=28)return 0;
 static const uint32_t keys[28][8]={
 {0x1e360010u,0x00800000u,0x00ff0001u,0x00010000u,0xff000100u,0x00000001u,0x00000000u,0x00000000u},
 {0x1ef60010u,0x00800000u,0x00ff0a01u,0xffff0000u,0xff000100u,0x00000001u,0x0000051eu,0x00000000u},
 {0x1e360010u,0x00800000u,0x00ff0001u,0x00010000u,0xff000100u,0x00000001u,0x00000000u,0x00000000u},
 {0x1ef60010u,0x00800000u,0x00ff0a01u,0xffff0000u,0xff000100u,0x00000001u,0x0000051eu,0x00000000u},
 {0x1e360010u,0x00800000u,0x00ff0001u,0x00010000u,0xff000100u,0x00000001u,0x00000000u,0x00000000u},
 {0x1ef60010u,0x00800000u,0x00ff0a01u,0xffff0000u,0xff000100u,0x00000001u,0x0000051eu,0x00000000u},
 {0x1e360010u,0x00800000u,0x00ff0001u,0x00010000u,0xff000100u,0x00000001u,0x00000000u,0x00000000u},
 {0x1ef60010u,0x00800000u,0x00ff0a01u,0xffff0000u,0xff000100u,0x00000001u,0x0000051eu,0x00000000u},
 {0x1e360010u,0x00800000u,0x00ff0001u,0x00010000u,0xff000100u,0x00000001u,0x00000000u,0x00000000u},
 {0x1ef60010u,0x00800000u,0x00ff0a01u,0xffff0000u,0xff000100u,0x00000001u,0x0000051eu,0x00000000u},
 {0x1e360010u,0x00800000u,0x00ff0001u,0x00010000u,0xff000100u,0x00000001u,0x00000000u,0x00000000u},
 {0x1ef60010u,0x00800000u,0x00ff0a01u,0xffff0000u,0xff000100u,0x00000001u,0x0000051eu,0x00000000u},
 {0x1e360010u,0x00800000u,0x00ff0001u,0x00010000u,0xff000100u,0x00000001u,0x00000000u,0x00000000u},
 {0x1ef60010u,0x00800000u,0x00ff0a01u,0xffff0000u,0xff000100u,0x00000001u,0x0000051eu,0x00000000u},
 {0x1e360010u,0x00800000u,0x00ff0001u,0x00010000u,0xff000100u,0x00000001u,0x00000000u,0x00000000u},
 {0x1ef60010u,0x00800000u,0x00ff0a01u,0xffff0000u,0xff000100u,0x00000001u,0x0000051eu,0x00000000u},
 {0x1e360010u,0x00800000u,0x00ff0001u,0x00010000u,0xff000100u,0x00000001u,0x00000000u,0x00000000u},
 {0x1ef60010u,0x00800000u,0x00ff0a01u,0xffff0000u,0xff000100u,0x00000001u,0x0000051eu,0x00000000u},
 {0x1e360010u,0x00800000u,0x00ff0001u,0x00010000u,0xff000100u,0x00000001u,0x00000000u,0x00000000u},
 {0x1ef60010u,0x00800000u,0x00ff0a01u,0xffff0000u,0xff000100u,0x00000001u,0x0000051eu,0x00000000u},
 {0x1e360010u,0x00800000u,0x00ff0001u,0x00010000u,0xff000100u,0x00000001u,0x00000000u,0x00000000u},
 {0x1ef60010u,0x00800000u,0x00ff0a01u,0xffff0000u,0xff000100u,0x00000001u,0x0000051eu,0x00000000u},
 {0x1e360010u,0x00800000u,0x00ff0001u,0x00010000u,0xff000100u,0x00000001u,0x00000000u,0x00000000u},
 {0x1ef60010u,0x00800000u,0x00ff0a01u,0xffff0000u,0xff000100u,0x00000001u,0x0000051eu,0x00000000u},
 {0x1e360010u,0x00800000u,0x00ff0001u,0x00010000u,0xff000100u,0x00000001u,0x00000000u,0x00000000u},
 {0x1ef60010u,0x00800000u,0x00ff0a01u,0xffff0000u,0xff000100u,0x00000001u,0x0000051eu,0x00000000u},
 {0x1e360010u,0x00800000u,0x00ff0001u,0x00010000u,0xff000100u,0x00000001u,0x00000000u,0x00000000u},
 {0x1ef60010u,0x00800000u,0x00ff0a01u,0xffff0000u,0xff000100u,0x00000001u,0x0000051eu,0x00000000u},
 };
 static const unsigned offsets[]={0,4,0xbc,0xc0,0x128,0x130,0x134,0x2a0};
 for(unsigned i=0;i<28;i++)if(row.bytes==est.bytes+16+i*0x2f0){for(unsigned j=0;j<8;j++)if(rd(row.bytes+offsets[j])!=keys[i][j])return 0;return 1;}return 0;
}
static gh_effect_status scan(const gh_effect_release_bindings*b,const gh_title_player_view*actor,int32_t kind,int emitter,uint32_t*f,unsigned*slot){
 uint8_t*base=emitter?b->emitters:b->esp;unsigned count=emitter?256:1024,stride=emitter?0x260:0x400,bits=emitter?0x26000:0x100000,bank=emitter?0x20:0x80;
 for(unsigned i=0;i<count;i++){
  unsigned off=(i>>5)*4;uint32_t mask=0x80000000u>>(i&31);
  if(!(rd(base+bits+off)&mask)||(rd(base+bits+bank+off)&mask)||(rd(base+bits+bank*2+off)&mask))continue;
  const uint8_t*p=base+(size_t)i*stride;unsigned kindoff=emitter?0x110:0x10c;
  if(rd(p+kindoff)!=(uint32_t)kind)continue;*slot=i;int match=0;
  if(!b->actor_match){*f=emitter?0x3039e8:0x2feb80;return GH_EFFECT_UNSUPPORTED;}
  gh_effect_status e=b->actor_match(b->context,emitter,i,actor,&match,f);if(e)return e;
  if(!match)continue;
  const uint32_t profile=rd(p+(emitter?0x18c:0x23a));
  const uint32_t ambient_index=profile>>16;
  const int ambient=!actor&&(profile&0xffffu)==3&&kind==0x2200+(int32_t)ambient_index;
  /* The three authenticated forward-evade attachments share mode zero.
   * A lateral evade or another bind can release them before their expiry. */
  const int forward_evade=kind==0&&!(profile&0xffffu)&&
      (profile>>16)>=0x29&&(profile>>16)<=0x2b;
  const int em03_effect=kind==0&&(profile&0xffffu)==0xa8u;
  const int catapult=kind==0&&profile==0x00130000u;
  const int em11=kind==8&&profile==0x00040069u&&actor&&actor->size==0x790&&actor->bytes[0x2fe]==0xb8&&actor->bytes[0x2ff]==3;
  /* 2C7F00 attaches OM59 hold and retract rows in mode 1. A motion
   * change releases both families before rebinding the attack. */
  const int arm_sequence =
      kind == 1 && (profile & 0xffffu) == 1 &&
      ((ambient_index >= 7 && ambient_index <= 9) || (ambient_index >= 12 && ambient_index <= 14)) &&
      actor && actor->bytes && actor->size == 0xa00 && actor->original_vtable214 == 0x427cf0 &&
      (rd(actor->bytes + 0x2fc) >> 16) == 0x359;
  const int om359 =
      (kind == 3 && profile == 0x00030001u) || (kind == 0xb && profile == 0x000b0001u) || arm_sequence;
  /* OM37E's BD:1F trail shares the mode 8 impact release with
   * OM365. Validate each linked emitter and particle against its owner. */
  const int pod = kind == 8 && (profile == 0x00010206u || profile == 0x00510058u ||
                                profile == 0x00530058u || profile == 0x001f00bdu ||
                                profile == 0x001900cdu || profile == 0x001a00cdu);
  /* Original2A8514 releases the previous Run mode1 emitter before rebinding.
   * The public bound proof pins the captured371 factory/resource/part epoch;
   * current C1 may already be changing and is not a release precondition. */
  const int race_dog = kind == 1 && profile == 0x00540000u && actor && actor->bytes &&
                       actor->size == 0x610 && actor->original_vtable214 == 0x4283d8 &&
                       rd(actor->bytes + 0x214) == 0x4283d8 && (rd(actor->bytes + 0x2fc) >> 16) == 0x371;
  const int pressure=kind==5&&profile==0x00070058u;
  const int enemy_ambient=kind==4&&(profile==0x000b0058u||profile==0x000c0058u||profile==0x000e0058u);
  const int attached=(kind==-1&&(profile==0x003c0063u||profile==0x001900a8u))||(kind==7&&profile==0x00050058u)||kind==4||(kind==5&&profile==0x004e0000u)||(kind==3&&(profile==0x00040000u||profile==0x00210000u||profile==0x00250000u))||
      forward_evade||(kind==0&&(profile==0x00270058u||profile==0x00590058u||
      profile==0x002900bdu||profile==0x002a00bdu||
      profile==0x004600d0u||profile==0x000600d0u||profile==0x007800d0u||profile==0x007900d0u||
      profile==0x005d0058u||profile==0x005f0058u||profile==0x00390000u||
      profile==0x00240000u||profile==0x00490000u||(emitter&&profile==0x00420000u)));
  /* These authored mode-0 strikes can remain on the boss after the motion ends. */
  const int boss_strike=kind==0&&(profile==0x002c0058u||profile==0x00320058u||
      profile==0x00340058u||profile==0x004f0058u)&&
      actor&&actor->size>0x1650&&actor->original_vtable214==0x4479c8&&
      actor->bytes[0x1650]==15&&
      (rd(actor->bytes+0x564)==0x214||rd(actor->bytes+0x564)==0x215);
  if(emitter){
   gh_effect_emitter_view view;
   if (!gh_effect_create_emitter_at(b->effects, i, &view) && view.payload == p &&
       ((!actor && kind == 1 && view.initialized && !view.actor && !view.selector &&
         (final_room_burst_row(b->effects, profile, view.record) || core_flash_row(b->effects, profile, view.record))) ||
        (!actor && !kind && !view.actor && !view.selector && view.initialized &&
         event_room_flash(b->effects, profile, view.record)) ||
        (ambient && !view.actor && !view.selector && view.initialized &&
         gh_effect_ambient_row_is_bound(b->effects, ambient_index, view.record)) ||
        (actor && view.actor && view.actor->bytes == actor->bytes &&
         ((kind == 2 && profile == 0x00020001u &&
           gh_effect_el10_erase_bound(b->effects, view.record, view.actor, view.selector)) ||
          (kind == 2 && profile == 0x00030001u &&
           gh_effect_el15_erase_bound(b->effects, view.record, view.actor, view.selector)) ||
          (kind == 1 && profile == 0x00010001u &&
           gh_effect_r602_room1_erase_bound(b->effects, view.record, view.actor, view.selector)) ||
          (kind == 0 && gh_effect_r101_weapon_emitter_is_bound(&view)) ||
          ((kind==0||kind==1)&&gh_effect_r704_native_emitter_is_bound(b->effects,&view)) ||
          gh_effect_stamp19_attack_part_is_bound(&view) ||
          gh_effect_r200_attack_emitter_is_bound(b->effects, &view) ||
          gh_effect_stamp19_death_part_is_bound(&view) || gh_effect_knockdown_emitter_is_bound(&view) ||
          gh_effect_em00_attack_emitter_is_bound(&view) ||
          gh_effect_devil_emitter_is_bound(b->effects, &view) ||
          ((pressure || enemy_ambient) && gh_effect_enemy_light_emitter_is_bound(b->effects, &view)) ||
          (catapult && gh_effect_r200_catapult_part_is_bound(view.record, view.actor, view.selector)) ||
          ((om359 || pod || em11 || race_dog) &&
           (gh_effect_registered_object_emitter_is_bound(b->effects, &view) ||
            gh_effect_registered_object_root_emitter_is_bound(b->effects, &view))) ||
          (kind == 0 && ((gh_effect_em6a_entry_emitter_is_bound(&view) ||
                          gh_effect_em03_emitter_is_bound(b->effects, &view) ||
                          gh_effect_r500_drinking_emitter_is_bound(b->effects, &view)) ||
                         gh_effect_registered_object_emitter_is_bound(b->effects, &view))) ||
          (attached && (gh_effect_player_attachment_emitter_is_bound(&view) ||
                        gh_effect_player_heat_root_emitter_is_bound(&view))))))) {
     /* 302918 only sets the stop request. The Effects step owns child
     * links, pending masks, and final destruction. */
     const uint32_t stopped = rd(p + 0x114) | 0x40000000u;
     memcpy(view.payload + 0x114, &stopped, sizeof(stopped));
     continue;
   }
  }
  if(!emitter){
   gh_effect_esp_view view;
   if(!gh_effect_create_esp_at(b->effects,i,&view)&&view.payload==p&&
      ((!actor&&kind==1&&view.initialized&&!view.actor&&!view.selector&&
        ((view.type==0 && final_room_burst_row(b->effects,profile,view.record)) ||
         (core_flash_row(b->effects,profile,view.record) && view.type==view.record.bytes[0x133])))||
       (!actor&&!kind&&!view.actor&&!view.selector&&view.initialized&&
        event_room_flash(b->effects,profile,view.record))||
       (!actor&&kind==1&&view.type==8&&view.initialized&&!view.actor&&!view.selector&&
        view.parent_emitter==-1&&rd(p+0xf0)==0x44e820u&&
        gh_effect_special_grid_bound(b->effects,view.record,profile,(uint32_t)kind))||
       (actor&&kind==0&&view.selector&&view.selector->bytes==actor->bytes&&
        gh_effect_weapon_esp_is_bound(b->effects,&view))||
       (ambient&&!view.actor&&!view.selector&&view.initialized&&
        gh_effect_ambient_row_is_bound(b->effects,ambient_index,view.record))||
       (actor&&view.actor&&view.actor->bytes==actor->bytes&&
        ((kind==2&&profile==0x00020001u&&
           gh_effect_el10_erase_bound(b->effects,view.record,view.actor,view.selector))||
         (kind==2&&profile==0x00030001u&&gh_effect_el15_erase_bound(b->effects,view.record,view.actor,view.selector))||
         (kind==1&&profile==0x00010001u&&gh_effect_r602_room1_erase_bound(b->effects,view.record,view.actor,view.selector))||
         (kind==0&&gh_effect_r200_attack_esp_is_bound(b->effects,&view))||
         ((kind==0||kind==1)&&gh_effect_r704_native_esp_is_bound(b->effects,&view))||
         gh_effect_devil_esp_is_bound(b->effects,&view)||
         ((pressure||enemy_ambient)&&gh_effect_enemy_light_esp_is_bound(b->effects,&view))||
         (catapult&&gh_effect_r200_catapult_part_is_bound(view.record,view.actor,view.selector))||
         ((om359||pod||em11)&&gh_effect_registered_object_esp_is_bound(b->effects,&view))||
         (kind==0&&((gh_effect_em6a_entry_esp_is_bound(b->effects,&view)||gh_effect_em03_esp_is_bound(b->effects,&view)||gh_effect_r500_drinking_esp_is_bound(b->effects,&view))||gh_effect_registered_object_esp_is_bound(b->effects,&view)))||
         (em03_effect&&gh_effect_attack_esp_is_bound(b->effects,&view))||
         ((kind==0||boss_strike)&&
          gh_effect_em00_attack_esp_is_bound(b->effects,&view))||
         /* 306200 stops EM03's interrupted attack trail. */
         (kind==0&&profile==0x002d0058u&&gh_effect_attack_esp_is_bound(b->effects,&view))||
       (kind==0&&gh_effect_knockdown_esp_is_bound(b->effects,&view))||
         (attached&&gh_effect_player_attachment_esp_is_bound(b->effects,&view)))))){
    e=gh_effect_create_esp_pause_002fbe50(b->effects,i,view.serial,f);
    if(e)return e;
    continue;
   }
  }
  *f=emitter?0x302918:0x2fbe50;
  return GH_EFFECT_UNSUPPORTED;
 }
 return GH_EFFECT_OK;
}
gh_effect_status gh_game_effect_release_00306200(const gh_effect_release_bindings*b,const gh_title_player_view*actor,int32_t kind,uint32_t mode,uint32_t*f,unsigned*slot){
 if(!f||!slot)return GH_EFFECT_ARGUMENT;*f=0;*slot=0;
 /* Actual306200 accepts non-0/1/2 mode as genuineempty switchdefault. */
 if((!actor&&kind==-1)||mode>2)return GH_EFFECT_OK;
 if(!b||!b->effects||!b->effects->ready||!b->esp||b->esp_bytes<0x100180||!b->emitters||b->emitter_bytes<0x26060)return GH_EFFECT_ARGUMENT;
 if(actor&&(!actor->bytes||actor->size<0x214))return GH_EFFECT_ARGUMENT;
 gh_effect_status e;if(mode==1||mode==2){e=scan(b,actor,kind,0,f,slot);if(e)return e;}
 if(mode==0||mode==2){e=scan(b,actor,kind,1,f,slot);if(e)return e;}
 return GH_EFFECT_OK;
}

/* Actual3063B8: mode1/2 runs2FBA60's ESP VT+34 first; mode0/2
 * then requests3009F8 emitter stop.2FEBE0 only stores the byte timer. */
gh_effect_status gh_game_effect_release_timed_003063b8(const gh_effect_release_bindings *b,
                                                       const gh_title_player_view *actor, int32_t kind,
                                                       uint32_t mode, uint8_t ticks, uint32_t *f,
                                                       unsigned *slot)
{
  if (!f || !slot)
    return GH_EFFECT_ARGUMENT;
  *f = 0;
  *slot = 0;
  if ((!actor && kind == -1) || mode > 2)
    return GH_EFFECT_OK;
  if (!b || !b->effects || !b->effects->ready || !b->esp || b->esp_bytes < 0x100180 || !b->emitters ||
      b->emitter_bytes < 0x26060 || (actor && (!actor->bytes || actor->size < 0x214)))
    return GH_EFFECT_ARGUMENT;
  if (mode == 1 || mode == 2)
    for (unsigned i = 0; i < 1024; i++) {
      const unsigned off = (i >> 5) * 4;
      const uint32_t bit = UINT32_C(0x80000000) >> (i & 31);
      if (!(rd(b->esp + 0x100000 + off) & bit) || (rd(b->esp + 0x100080 + off) & bit) ||
          (rd(b->esp + 0x100100 + off) & bit))
        continue;
      uint8_t *p = b->esp + (size_t)i * 0x400;
      if (rd(p + 0x10c) != (uint32_t)kind)
        continue;
      *slot = i;
      int match = 0;
      if (!b->actor_match) {
        *f = 0x2feb80;
        return GH_EFFECT_UNSUPPORTED;
      }
      gh_effect_status status = b->actor_match(b->context, 0, i, actor, &match, f);
      if (status)
        return status;
      if (!match)
        continue;
      gh_effect_esp_view view;
      if (!actor || actor->size != 0xa00 || actor->original_vtable214 != 0x427cf0 ||
          rd(actor->bytes + 0x214) != 0x427cf0 || (rd(actor->bytes + 0x2fc) >> 16) != 0x359 || kind != 3 ||
          gh_effect_create_esp_at(b->effects, i, &view) || !view.initialized || view.type != 0x26 ||
          view.payload != p || view.actor != actor || view.selector != actor || rd(p + 0xf0) != 0x44f880u ||
          rd(p + 0x23a) != 0x00030001u || !gh_effect_registered_object_esp_is_bound(b->effects, &view)) {
        *f = 0x2febe0;
        return GH_EFFECT_UNSUPPORTED;
      }
      /* Keep the native2FEC38 lifetime and hidden virtual destructor. */
      p[0x24c] = ticks;
    }
  if (mode == 0 || mode == 2)
    return gh_game_effect_release_00306200(b, actor, kind, 0, f, slot);
  return GH_EFFECT_OK;
}

/* Shared original bank/flag retirement; mode2 visits ESP before emitters. */
static int live(const uint8_t *masks, unsigned stride, unsigned slot)
{
    const unsigned offset = (slot >> 5) * 4;
    const uint32_t bit = UINT32_C(0x80000000) >> (slot & 31);
    return (rd(masks + offset) & bit) && !(rd(masks + offset + stride) & bit) &&
           !(rd(masks + offset + 2 * stride) & bit);
}

static int selected(const uint8_t *p, unsigned offset, uint32_t flags, int bank, int exclude) {
    if (flags && !(rd(p + offset) & flags)) return 0;
    if (bank < 0) return 1;
    unsigned tag_offset = offset == 0x104 ? 0x23a : 0x18c;
    unsigned tag = p[tag_offset] | (unsigned)p[tag_offset + 1] << 8;
    return (tag == (unsigned)bank) != exclude;
}

/* R806's typed KillEffect(bank1,id1,mode2) selects the exact profile;
 * flags are not an actor token and are not the sweep bitmask. */
/* R702 REL4E8 KillEffect(1,1,2), separate from R806's forty-row EST. */
gh_effect_status gh_effect_r702_kill_00306168(const gh_effect_release_bindings *b, unsigned *next_esp,
                                              uint32_t *f)
{
  if (!b || !b->effects || !b->effects->ready || !next_esp || *next_esp > 1024 || !f || !b->esp ||
      b->esp_bytes < 0x100180 || !b->emitters || b->emitter_bytes < 0x26060)
    return GH_EFFECT_ARGUMENT;
  gh_effect_view est;
  if (gh_effect_est_at_00306030(b->effects, 1, 1, &est) || !est.bytes || est.size != 16 + 4 * 0x2f0 ||
      rd(est.bytes + 4) != 4)
    return GH_EFFECT_UNSUPPORTED;
  const uint32_t headers[] = {0x1efe8010u, 0x1efe8010u, 0x1e300010u, 0x1efe8010u};
  const uint8_t parts[] = {0xfc, 0xfc, 0xff, 0xff}, texture[] = {43, 14, 15, 1};
  for (unsigned k = 0; k < 4; k++) {
    const uint8_t *r = est.bytes + 16 + k * 0x2f0;
    if (rd(r) != headers[k] || rd(r + 4) != 0x800000u || r[0xbe] != parts[k] || r[0x133] ||
        r[0x128] != (k < 2 ? 0 : 2) || r[0x136] || r[0x12e] != texture[k])
      return GH_EFFECT_UNSUPPORTED;
  }
  for (; *next_esp < 1024; (*next_esp)++) {
    const unsigned i = *next_esp;
    const uint8_t *p = b->esp + i * 0x400;
    if (!live(b->esp + 0x100000, 0x80, i) || rd(p + 0x23a) != 0x10001u)
      continue;
    gh_effect_esp_view v;
    if (gh_effect_create_esp_at(b->effects, i, &v) || v.actor || v.selector)
      return GH_EFFECT_UNSUPPORTED;
    unsigned k = 0;
    for (; k < 4; k++)
      if (v.record.bytes == est.bytes + 16 + k * 0x2f0)
        break;
    if (k == 4)
      return GH_EFFECT_UNSUPPORTED;
    gh_effect_status status = gh_effect_create_esp_pause_002fbe50(b->effects, i, v.serial, f);
    if (status)
      return status;
  }
  for (unsigned i = 0; i < 256; i++) {
    uint8_t *p = b->emitters + i * 0x260;
    if (!live(b->emitters + 0x26000, 0x20, i) || rd(p + 0x18c) != 0x10001u)
      continue;
    gh_effect_emitter_view v;
    if (gh_effect_create_emitter_at(b->effects, i, &v) || v.actor || v.selector)
      return GH_EFFECT_UNSUPPORTED;
    unsigned k = 0;
    for (; k < 4; k++)
      if (v.record.bytes == est.bytes + 16 + k * 0x2f0)
        break;
    if (k == 4)
      return GH_EFFECT_UNSUPPORTED;
    const uint32_t flags = rd(p + 0x114) | 0x40000000u;
    memcpy(p + 0x114, &flags, 4);
  }
  *next_esp = 0;
  *f = 0;
  return GH_EFFECT_OK;
}

/* REL1954 KillEffect(1,2,2), only the original R700 room2 EST.
 * Keep original increasing ESP pause and deferred emitter-stop semantics. */
gh_effect_status gh_effect_r700_second_kill_00306168(const gh_effect_release_bindings *b,
                                                     unsigned *next_esp, uint32_t *f)
{
  if (!b || !b->effects || !b->effects->ready || !next_esp || *next_esp > 1024 || !f || !b->esp ||
      b->esp_bytes < 0x100180 || !b->emitters || b->emitter_bytes < 0x26060)
    return GH_EFFECT_ARGUMENT;
  *f = 0x306168;
  gh_effect_view est;
  if (gh_effect_est_at_00306030(b->effects, 1, 2, &est) || !est.bytes || est.size != 16 + 8 * 0x2f0 ||
      rd(est.bytes) != 0x545345u || rd(est.bytes + 4) != 8)
    return GH_EFFECT_UNSUPPORTED;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (size_t k = 0; k < est.size; k++)
    hash = (hash ^ est.bytes[k]) * UINT64_C(0x100000001b3);
  if (hash != UINT64_C(0xc188a5bdea10ed92))
    return GH_EFFECT_UNSUPPORTED;
  for (; *next_esp < 1024; (*next_esp)++) {
    const unsigned i = *next_esp;
    const uint8_t *p = b->esp + i * 0x400;
    if (!live(b->esp + 0x100000, 0x80, i) || rd(p + 0x23a) != 0x20001u)
      continue;
    gh_effect_esp_view v;
    if (gh_effect_create_esp_at(b->effects, i, &v) || v.actor || v.selector || v.record.size != 0x2f0)
      return GH_EFFECT_UNSUPPORTED;
    unsigned row;
    for (row = 0; row < 8; row++)
      if (v.record.bytes == est.bytes + 16 + row * 0x2f0)
        break;
    if (row == 8)
      return GH_EFFECT_UNSUPPORTED;
    gh_effect_status status = gh_effect_create_esp_pause_002fbe50(b->effects, i, v.serial, f);
    if (status)
      return status;
  }
  for (unsigned i = 0; i < 256; i++) {
    uint8_t *p = b->emitters + i * 0x260;
    if (!live(b->emitters + 0x26000, 0x20, i) || rd(p + 0x18c) != 0x20001u)
      continue;
    gh_effect_emitter_view v;
    if (gh_effect_create_emitter_at(b->effects, i, &v) || v.actor || v.selector || v.record.size != 0x2f0)
      return GH_EFFECT_UNSUPPORTED;
    unsigned row;
    for (row = 0; row < 8; row++)
      if (v.record.bytes == est.bytes + 16 + row * 0x2f0)
        break;
    if (row == 8)
      return GH_EFFECT_UNSUPPORTED;
    uint32_t flags = rd(p + 0x114) | 0x40000000u;
    memcpy(p + 0x114, &flags, 4);
  }
  *next_esp = 0;
  *f = 0;
  return GH_EFFECT_OK;
}
gh_effect_status gh_effect_r806_kill_00306168(const gh_effect_release_bindings*b,unsigned*next_esp,uint32_t*f)
{
 if(!b||!b->effects||!b->effects->ready||!next_esp||*next_esp>1024||!f||
  !b->esp||b->esp_bytes<0x100180||!b->emitters||b->emitter_bytes<0x26060)return GH_EFFECT_ARGUMENT;
 for(;*next_esp<1024;(*next_esp)++){
  const unsigned i=*next_esp;const uint8_t*p=b->esp+i*0x400;
  if(!live(b->esp+0x100000,0x80,i)||rd(p+0x23a)!=0x10001u)continue;
  gh_effect_esp_view v;if(gh_effect_create_esp_at(b->effects,i,&v)||v.actor||v.selector)return GH_EFFECT_UNSUPPORTED;
  unsigned row=0;for(;row<40;row++)if(gh_effect_r806_row_is_bound(b->effects,v.record,row))break;
  if(row==40)return GH_EFFECT_UNSUPPORTED;
  gh_effect_status status=gh_effect_create_esp_pause_002fbe50(b->effects,i,v.serial,f);if(status)return status;
 }
 for(unsigned i=0;i<256;i++){
  uint8_t*p=b->emitters+i*0x260;
  if(!live(b->emitters+0x26000,0x20,i)||rd(p+0x18c)!=0x10001u)continue;
  gh_effect_emitter_view v;if(gh_effect_create_emitter_at(b->effects,i,&v)||v.actor||v.selector)return GH_EFFECT_UNSUPPORTED;
  unsigned row=0;for(;row<40;row++)if(gh_effect_r806_row_is_bound(b->effects,v.record,row))break;
  if(row==40)return GH_EFFECT_UNSUPPORTED;
  uint32_t flags=rd(p+0x114)|0x40000000u;memcpy(p+0x114,&flags,4);
 }
 *next_esp=0;*f=0;return GH_EFFECT_OK;
}

gh_effect_status gh_game_effect_sweep_003062a8(const gh_effect_release_bindings *storage, unsigned *next_esp,
    uint32_t flags, int bank, int exclude, uint32_t *frontier)
{
    if (!storage || !storage->effects || !storage->effects->ready || !next_esp || *next_esp>1024 ||
        !frontier || !storage->esp || storage->esp_bytes<0x100180 ||
        !storage->emitters || storage->emitter_bytes<0x26060 || bank < -1 || bank>=1250 ||
        (exclude!=0 && exclude!=1)) return GH_EFFECT_ARGUMENT;
    for (; *next_esp < 1024; ++*next_esp) {
        const unsigned i = *next_esp;
        const uint8_t *p = storage->esp + i * 0x400;
        if (!live(storage->esp + 0x100000, 0x80, i) || !selected(p, 0x104, flags, bank, exclude)) continue;
        *frontier = 0x2fbe50;
        gh_effect_esp_view view;
        if (gh_effect_create_esp_at(storage->effects, i, &view) || view.payload != p)
            return GH_EFFECT_UNSUPPORTED;
        uint32_t child = 0;
        gh_effect_status status = gh_effect_create_esp_pause_002fbe50(storage->effects, i, view.serial, &child);
        if (status) {
            if (child) *frontier = child;
            return status;
        }
    }
    /* 302918 only requests emitter retirement. 300628 owns its actual
     * deferred child unlink, mask progression, and destructor. */
    for (unsigned i = 0; i < 256; ++i) {
        uint8_t *p = storage->emitters + i * 0x260;
        if (live(storage->emitters + 0x26000, 0x20, i) && selected(p, 0x118, flags, bank, exclude))
            { uint32_t stop=rd(p+0x114)|0x40000000u; memcpy(p+0x114,&stop,4); }
    }
    *next_esp = 0;
    return GH_EFFECT_OK;
}
