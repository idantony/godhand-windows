#ifndef GH_GAME_ACTOR_MOTION_R203_SHIELD_CATCH_H
#define GH_GAME_ACTOR_MOTION_R203_SHIELD_CATCH_H
#include "game_actor_sequence.h"
#include "game_enemy_actor.h"
#include "game_actor_motion_arena_boss.h"
#include "registered_em27_room363.h"
#include "game_actor_motion_r203_shield_combo.h"
static inline uint32_t gh_r203_shield_catch_word(const void*p){uint32_t x;memcpy(&x,p,4);return x;}
/* Original2359xx arg15 catch, before the shared129718 abort. The
 * authentic1544 C1 remains live after the attacker selects57/0. */
static inline int gh_r203_shield_catch(const gh_enemy_actor*a)
{
 if(!a||a->stage!=13||!a->entry.published||!a->entry.handle||!a->entry.b.work||
    !((a->entry.b.work->room==0x203&&gh_actor_motion_r203_em1c_binding(&a->motion.motion.b))||
      (a->entry.b.work->room==0x803&&gh_r803_shield_binding(&a->motion.motion.b))))return 0;
 const gh_actor_motion*m=&a->motion.motion;const gh_enemy_entry*e=&a->entry;const uint8_t*p=e->object.view.bytes;
 const gh_enemy_weapon_init*left=gh_enemy_timers_held_weapon(&a->timers);gh_object_view weapon;
 if(e->object.view.size<0x1978||m->b.model!=&e->initialize.model.model||
    gh_r203_shield_catch_word(p+0x2f4)!=0x5700u||p[0x17c3]>1||
    (int16_t)(uint16_t)gh_r203_shield_catch_word(p+0x54a)<=0||
    gh_r203_shield_catch_word(p+0x6ec)||gh_r203_shield_catch_word(p+0x6f0)||
    a->timers.loose||a->timers.room_weapon_handle||a->timers.room_weapon_factory||
    !gh_registered_equipment_owner(e,left,0x366)||!gh_registered_equipment_resource(left->weapon,&weapon)||
    !gh_actor_motion_matches_enemy_call(e,m,2,1,0)||m->blend_frames!=10||m->flags!=2u*p[0x17c3]||
    m->b.resource_bytes<0x1550||m->motion.offset!=gh_r203_shield_catch_word(m->b.resource+0x1544)||
    (m->sequence_offset!=gh_r203_shield_catch_word(m->b.resource+0x1548)&&
     m->sequence_offset!=gh_r203_shield_catch_word(m->b.resource+0x154c)))return 0;
 uint16_t count=0,mask=0;const uint8_t*track=gh_twin_sample_intervals(m,p,1,&count,&mask);
 return track&&(mask&1u)&&gh_actor_sequence_interval_mask(track,count,m->sequence_time,m->sequence_window)==mask;
}
#endif
