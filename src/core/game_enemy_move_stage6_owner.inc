/* One live own-resource certificate for the real stage6 and R702 cEm00 entries.
 * Behavior callers still prove their selector, phase and completed C1. */
static int registered_stage6_owner(const gh_enemy202_move *s,const uint8_t *p)
{
 const gh_enemy_actor *enemy=s?s->enemy:NULL;const gh_enemy_entry *e=enemy?&enemy->entry:NULL;
 const gh_actor_motion *m=enemy?&enemy->motion.motion:NULL;
 if (!e || !e->b.work || e->object.view.bytes != p || e->object.view.size < 0x1978 ||
     !(gh_enemy_stage6_is_cem00_entry(&e->request, e->b.work->room) ||
       gh_enemy_stage7_is_cem00_entry(&e->request, e->b.work->room) ||
       gh_enemy_entry_model_is_em1f_clone(&e->initialize.model.model) ||
       gh_enemy_stage8_is_cem00_entry(&e->request, e->b.work->room) ||
       gh_enemy_mixed_is_cem00_entry(&e->request,e->b.work->room)) ||
     s->runtime.entry != e || s->runtime.motion != m || !registered_motion(&s->runtime) ||
     !registered_own_motion_resource(s) || m->b.model != &e->initialize.model.model ||
     (int16_t)half(p + 0x54a) <= 0 ||
     p[0x17c3] != ((e->b.work->room==0x803 && e->request.appearance==35 &&
       gh_enemy_mixed_is_cem00_entry(&e->request,0x803)) ? ((e->request.flags>>29)&1u) : 0u) || half(p + 0x2fe) != e->request.object_kind ||
     half(p + 0x640) != e->request.entry_number || p[0x1650] != e->request.appearance ||
     (word(p + 0x1644) != e->request.flags &&
      !((e->b.work->room == 0x607 || gh_enemy_stage7_is_cem00_entry(&e->request, e->b.work->room) ||
         gh_enemy_stage8_is_cem00_entry(&e->request, e->b.work->room) ||
         gh_enemy_mixed_is_cem00_entry(&e->request,e->b.work->room)) &&
        word(p + 0x1644) == (e->request.flags & 0xefff7fffu))) ||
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
    (kind==0x379&&gh_enemy_stage8_is_cem00_entry(&e->request,e->b.work->room)))&&
    gh_enemy_entry_model_requests_weapon(m->b.model,(uint16_t)kind)&&
    gh_registered_equipment_owner(e,held,kind)&&gh_registered_equipment_resource(held->weapon,&resource);
}
