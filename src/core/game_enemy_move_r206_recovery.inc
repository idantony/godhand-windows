/* SLUS23B9C0: dep201 underflows to the default five rows; dep20C
 * maps43AC78 to the independent two-row23BDD8 selector. Only the five
 * original initially published R206 placements are admitted here. */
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
static int registered_r206_6b_recovery(const gh_enemy202_move *s, const uint8_t *p)
{
  if (s->pending_ai_pc != 0x23b968 || p[0x2f7] || !r206_initial_owner(s, p))
    return 0;
  const gh_enemy_entry *e = s->runtime.entry;
  const unsigned stage = s->substate67_stage;
  const int resumed =
      s->substate67_phase == 0x6b && ((stage >= 106 && stage <= 109) || (stage >= 5 && stage <= 32));
  if (!resumed && half(p + 0x2f4) != 0x6b00)
    return 0;
  if (!resumed && !p[0x2f6])
    return 1;
  if ((!resumed && p[0x2f6] != 1) || !completed_registered_motion_call(s, 0, 10, 0))
    return 0;
  if (e->request.dependency_kind == 0x20c)
    return bound_recovery_row(s, 0x1f98) || bound_recovery_row(s, 0x1fa0);
  for (unsigned i = 0; i < DEFAULT_6C_COUNT - 1; i++)
    if (bound_recovery_row(s, default_6b_row(i)))
      return 1;
  return 0;
}
