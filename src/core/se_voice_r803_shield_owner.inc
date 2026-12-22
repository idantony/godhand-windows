/* R803 uses the same original EM1C 15/16/48 local actions as R203,
 * with its own original EMS and EM44 MD3 publication/resource owner. */
static int r803_shield_voice_owner(const gh_actor_model *m)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !m->work || m->work->room != 0x803 || e->b.work != m->work || m != &e->initialize.model.model ||
      !gh_enemy_entry_model_has_registered_resource(m) || m->root.bytes != e->object.view.bytes ||
      m->part_count != 41 || e->request.object_kind != 0x244 || e->request.dependency_kind != 0x21c ||
      e->request.entry_number != 2 || e->request.appearance != 35 || e->request.flags != 0x44080008u ||
      e->request.dependency_flags || !e->resource.file_extent_known ||
      e->resource.file_extent != 5387008u || e->resource.file_extent > e->resource.size)
    return 0;
  const uint8_t *p = m->root.bytes;
  return h(p + 0x2fe) == 0x244 && w(p + 0x564) == 0x21c && h(p + 0x640) == 2 && p[0x1650] == 35 &&
         p[0x1651] == 2 && w(p + 0x1648) == 0x21c && !w(p + 0x164c) && w(p + 0x1644) == e->request.flags;
}
static unsigned r803_shield_voice_pair(const gh_actor_motion *m, unsigned state)
{
  if (!m || !r803_shield_voice_owner(m->b.model) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) || m->blend_frames != 10)
    return 0;
  const uint8_t *p = m->b.model->root.bytes, *r = m->b.resource;
  if (w(p + 0x2f4) != state || p[0x17c3] > 1 || m->flags != 2u * p[0x17c3])
    return 0;
  static const unsigned rows15[] = {0x114c, 0x1158, 0x1164}, rows48[] = {0x1188, 0x11a8, 0x1194},
                        rows16[] = {0x117c, 0x1140},rows45[]={0x1134,0x1158};
  const unsigned *rows = state == 0x11500   ? rows15
                         : state == 0x14800 ? rows48
                         : state == 0x11600 ? rows16
                         : state == 0x14500 ? rows45
                                            : NULL;
  const unsigned count = state == 0x11600||state==0x14500 ? 2 : 3;
  if (!rows)
    return 0;
  for (unsigned i = 0; i < count; i++)
    if (m->motion.offset == w(r + rows[i]) &&
        (m->sequence_offset == w(r + rows[i] + 4) || m->sequence_offset == w(r + rows[i] + 8)))
      return rows[i];
  return 0;
}
