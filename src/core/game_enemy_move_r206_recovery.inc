/* The initial walk and turn still need the authored spawn. 6B/6C
 * resolve the active dependency independently of this placement. */
static int r206_initial_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 const gh_enemy_entry*e=s->runtime.entry;
 if(!s->enemy||!e||!e->b.work||e->b.work->room!=0x206||
    e->request.object_kind!=0x20c||!gh_enemy_stage2_is_cem00_entry(&e->request,0x206)||
    (e->request.entry_number!=0&&e->request.entry_number!=1&&e->request.entry_number!=2&&
     e->request.entry_number!=4&&e->request.entry_number!=5)||
    e->object.view.size<0x1869||half(p+0x2fe)!=0x20c||word(p+0x564)!=e->request.dependency_kind||
    p[0x17c3]||word(p+0x6ec)||!registered_motion(&s->runtime)||!registered_own_motion_resource(s))return 0;
 unsigned occurrence=UINT_MAX;
 if(gh_enemy_model_occurrence_002ddea0(0x20c,e->request.dependency_kind,&occurrence)||
    e->initialize.model.occurrence!=occurrence)return 0;
 const gh_enemy_timers*t=s->runtime.timers;
 if(!t||t->held||t->room_weapon_handle||t->room_weapon_factory||t->room_weapon_stage||t->room_weapon_drop_stage)return 0;
 return 1;
}
