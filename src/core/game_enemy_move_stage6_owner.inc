/* One live own-resource certificate for the real stage6 and R702 cEm00 entries.
 * Behavior callers still prove their selector, phase and completed C1. */
#include "game_actor_motion_r607_lighter.h"
/*Shared canonical identity; callers retain their own authored mirror policy. */
static int registered_stage6_owner_mirror(const gh_enemy202_move *s,const uint8_t *p,unsigned mirror)
{
 const gh_enemy_actor *enemy=s?s->enemy:NULL;const gh_enemy_entry *e=enemy?&enemy->entry:NULL;
 const gh_actor_motion *m=enemy?&enemy->motion.motion:NULL;
 if (!e || !e->b.work || e->object.view.bytes != p || e->object.view.size < 0x1978 ||
     !(gh_r403_em06_resource(&m->b, 0) || gh_r205_carrier_resource(&m->b) || gh_r205_em1a_resource(&m->b) ||
       gh_r201_wave456_resource(&m->b) || gh_r201_solo_resource(&m->b) || gh_r501_em17_binding(&m->b) ||
       gh_r501_deck_native_binding(&m->b) || gh_enemy_stage6_is_cem00_entry(&e->request, e->b.work->room) ||
       gh_enemy_stage7_is_cem00_entry(&e->request, e->b.work->room) ||
       gh_enemy_entry_model_is_em1f_clone(&e->initialize.model.model) ||
       gh_enemy_stage8_is_cem00_entry(&e->request, e->b.work->room) ||
       gh_enemy_mixed_is_cem00_entry(&e->request, e->b.work->room)) ||
     s->runtime.entry != e || s->runtime.motion != m || !registered_motion(&s->runtime) ||
     !registered_own_motion_resource(s) || m->b.model != &e->initialize.model.model ||
     (int16_t)half(p + 0x54a) <= 0 || mirror > 1 || p[0x17c3] != mirror ||
     half(p + 0x2fe) != e->request.object_kind || half(p + 0x640) != e->request.entry_number ||
     p[0x1650] != e->request.appearance ||
     (word(p + 0x1644) != e->request.flags &&
      !((gh_r501_deck_native_binding(&m->b) || e->b.work->room == 0x607 ||
         gh_enemy_stage7_is_cem00_entry(&e->request, e->b.work->room) ||
         gh_enemy_stage8_is_cem00_entry(&e->request, e->b.work->room) ||
         gh_enemy_mixed_is_cem00_entry(&e->request, e->b.work->room)) &&
        word(p + 0x1644) == gh_enemy_cleared_placement_flags(e->request.flags))) ||
     word(p + 0x164c) != e->request.dependency_flags)
   return 0;
 unsigned txe=0;uint32_t expected=e->request.dependency_kind;
 gh_enemy_texture_exchange_selection_002082c0(expected,e->request.dependency_flags,&txe,&expected);
 if(word(p+0x564)!=expected||enemy->timers.loose||enemy->timers.room_weapon_factory||
    enemy->timers.room_weapon_stage||enemy->timers.room_weapon_handle||word(p+0x6ec)||word(p+0x6f0))return 0;
 const unsigned kind=gh_enemy_timers_weapon_kind(&enemy->timers);
 if(!kind)return !enemy->timers.held;
 const gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon(&enemy->timers);gh_object_view resource;
 return (kind==0x366||kind==0x363||kind==0x368||kind==0x361||
    (kind==0x3b7&&gh_r607_lighter_resource(&m->b))||
    (kind==0x379&&gh_enemy_stage8_is_cem00_entry(&e->request,e->b.work->room)))&&
    gh_enemy_entry_model_requests_weapon(m->b.model,(uint16_t)kind)&&
    gh_registered_equipment_owner(e,held,kind)&&gh_registered_equipment_resource(held->weapon,&resource);
}

/* Existing AI owners preserve their original zero/default mirror policy. */
static int registered_stage6_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_entry *e = s && s->enemy ? &s->enemy->entry : NULL;
  const unsigned mirror = e && e->b.work && e->b.work->room == 0x803 && e->request.appearance == 35 &&
                                  gh_enemy_mixed_is_cem00_entry(&e->request, 0x803)
                              ? ((e->request.flags >> 29) & 1u)
                              : 0u;
  return registered_stage6_owner_mirror(s, p, mirror);
}

/* R600 REL13C8's real appearance-zero six. 436690 modes2/6 use
 * 218D30 C0/C4 for201, and4366E0->218E00 10C0/10C4 for21A/TXE22C.
 * Do not certify the previous generic660 fallback against this owner. */
static int r600_reinforcement_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !s->enemy->entry.b.work || s->enemy->entry.b.work->room != 0x600 ||
      !registered_stage6_owner(s, p) || !registered_own_motion_resource(s))
    return 0;
  const gh_enemy_request *r = &s->enemy->entry.request;
  if (r->object_kind != 0x20d ||
      !((r->entry_number>=20&&r->entry_number<=25&&!r->appearance)||
        (r->entry_number>=27&&r->entry_number<=30&&r->appearance==6)) ||
      r->flags != 0x44020000u || s->enemy->timers.held || word(p + 0x6ec) || word(p + 0x6f0))
    return 0;
  const unsigned dep = word(p + 0x564);
  return gh_r600_md0_dependency(dep) || dep == 0x21a || dep == 0x22c;
}
static unsigned r600_reinforcement_walk_row(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r600_reinforcement_owner(s, p) || (word(p + 0x16c4) != 2 && word(p + 0x16c4) != 6))
    return 0;
  switch (word(p + 0x564)) {
  case 0x201:case 0x228:
    return 0xc0;
  case 0x21a:
  case 0x22c:
    return 0x10c0;
  default:
    return 0;
  }
}
