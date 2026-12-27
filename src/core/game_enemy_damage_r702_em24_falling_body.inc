static int r702_em24_falling_body_take(const gh_enemy_actor *enemy, const gh_hitarea_object *body,
                                       const gh_title_player_view *source)
{
  if (!enemy || !source || body != &enemy->hitareas.units[0] || !enemy->hitareas.created[0] ||
      !body->bytes || body->size < 0x64 || body->fallback || body->group != 2 ||
      body->state != enemy->entry.b.init || half(body->bytes + 0x46) != 0x2e ||
      word(body->bytes + 0x4c) != 10 || word(body->bytes + 0x40) != UINT32_MAX ||
      half(body->bytes + 0x44) || word(body->bytes + 0x60) != 3)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = e->object.view.bytes;
  const int em24 = gh_r702_em24_binding(&m->b);
  const int em25 =
      gh_r702_em25_binding(&m->b) &&
      (e->request.entry_number == 1 || e->request.entry_number == 4 ||
       e->request.entry_number == 7 || e->request.entry_number == 10);
  const int md2 = gh_r702_md2_binding(&m->b);
  const int native506=gh_r506_native_resource(&m->b);
  const int plain6=(e->request.entry_number==6||e->request.entry_number==9) && gh_r702_plain_binding(&m->b);
  /* The actual last-hit actor owns Give5. A previous wave's falling
   * enemy may still be in the registry after the next wave appears. */
  /*EM24 also receives the real20-power falling source. Verify its
   *emitted Give5 exactly, then admit the same retained10/20 ledger as
   *the other registered receivers. The collateral Give itself stays10. */
  const int check_give = 1;
  if ((!em24 && !em25 && !md2 && !plain6 && !native506) || m->b.model != &e->initialize.model.model ||
      e->initialize.model.model.motion_owner != m ||
      (!owned_reaction_invocation(enemy) && !(plain6 && gh_r702_md0_evade_pair(m))) ||
      ((m->start_frame_bits || m->flags != 2u * p[0x17c3]) && !(plain6 && gh_r702_md0_evade_pair(m))) ||
      enemy->timers.held || enemy->timers.loose || enemy->timers.room_weapon_handle)
    return 0;
  /* 20A178 sees the live state. The death entry still has the same C1,
   * but the state word is already 2 by then. Verify both at admission. */
  const unsigned state = word(p + 0x2f4);
  const int retired = state == 2;
  const size_t mot = m->motion.offset, seq = m->sequence_offset;
  int matched = native506&&gh_r506_combat_pair(m,retired?NULL:p);
  matched = matched || (plain6&&(gh_r702_md0_queued_pair(m,retired?NULL:p)||
                         gh_r702_md0_evade_incoming(m,retired?NULL:p)));
  if (m->blend_frames == 10) {
    if (em24)
      matched = ((retired || state == 0x10700u) && gh_r702_pair(&m->b, mot, seq, 0x1570)) ||
                ((retired || state == 0x10000u || state == 0x20000u) && gh_r702_pair(&m->b, mot, seq, 0x1560)) ||
                ((retired || state == 0x14b00u) && gh_r702_pair(&m->b, mot, seq, 0x50c));
    if (em25)
      matched = ((retired || state == 0x16b00u || state == 0x16c00u) &&
                 (gh_r702_pair(&m->b, mot, seq, 0x13e8) || gh_r702_pair(&m->b, mot, seq, 0x13f0))) ||
                /*Original210FD8 wait3C88 can take the same falling Give2E.
                 *The paired sender0/6/9 and its real Give5/retained receipt
                 *remain mandatory below, including after the HP debit. */
                ((retired || (!half(p + 0x2f4) && p[0x2f6] <= 2 && !p[0x2f7])) &&
                 gh_r702_pair(&m->b, mot, seq, 0x3c88));
    /*Falling Give2E can interrupt the same registered home/forward/
     *chase C1 as Take19. Full emitted Give5/source/ledger checks follow. */
    if((em24||em25)&&gh_r702_em1e19_locomotion(m,retired?NULL:p))matched=1;
    /*2131E8 retains the actual home3C90 C1 after2705D8 and the
     *next211C08 chooser can publish0700 before rebinding chase3C98.
     *Authenticate the issued home sample, then the unchanged native
     *sender Give5 and lethal receipt below. */
    if (em25 && e->request.entry_number == 10 && (retired || state == 0x700u) &&
        gh_r702_pair(&m->b, mot, seq, 0x3c90) && gh_r702_em1e19_locomotion(m, NULL) &&
        (retired || !memcmp(p + 0x41c, &m->sequence_time, 4)))
      matched = 1;
    /*214D10's completed steering decision can queue melee before the
     *next frame binds its attack. This is still the actual side C1,
     *not permission to use a fresh/borrowed attack motion. */
    /*214D10 calls262AA8 before the next Move binds the queued action.
     * Native0800:0 variant0/1 can therefore still own the sampled side C1.
     * After the real28FB88 saturated debit, state2 retains that same C1;
     * the unchanged published Take, native sender Give5 and retained debit
     * below authenticate its death continuation too. */
    if ((em24 || em25) &&
        (retired || state == 0x1500u || (half(p + 0x2f4) == 0x0800u && !p[0x2f6] && p[0x2f7] <= 1)) &&
        (r702_body_sidestep_pair(m, p, em24 ? 0x1584 : 0x3ca8) ||
         r702_body_sidestep_pair(m, p, em24 ? 0x158c : 0x3cb0)))
      matched = 1;
    /* In waves two and four the preceding EM01 can fall into the
     * following EM25 during 213EA8 or before it replaces the idle C1. */
    if (em25 && (e->request.entry_number == 4 || e->request.entry_number == 10) &&
        (((retired || state == 0x10700u) && gh_r702_pair(&m->b, mot, seq, 0x3c98)) ||
         ((retired || state == 0x700u) && gh_r702_pair(&m->b, mot, seq, 0x3c88))))
      matched = 1;
    /* Both members of the original 21BC74 attack family retain their
     * selected normal or high sequence until the damage handoff. */
    if (em25 && (retired || state == 0x11500u) && gh_r702_em25_pair(m))
      matched = 1;
    if(em25&&(retired||state==0x01014b00u)&&r702_em25_far_grab_call(m))matched=1;
    /* R702 wave1 owner1 can receive owner0's real Give2E while its
     * original2131E8 home walk3C90 is still active. Same10-power body
     * receipt, paired sender0, registered C1 and lethal tail below apply. */
    if (em25 && e->request.entry_number == 1 && word(p + 0x564) == 0x24d &&
        (retired || state == 0x10500u) && gh_r702_pair(&m->b, mot, seq, 0x3c90))
      matched = 1;
    if (md2)
      /* Original chooser can clear the state to idle before this same
       * registered828 C1's collision work. Keep the existing paired
       * EM25 sender, actual Give5 and retained lethal receipt below. */
      matched =
          ((retired || (!half(p + 0x2f4) && p[0x2f6] <= 2 && !p[0x2f7])) &&
           gh_r702_pair(&m->b, mot, seq, 0x828)) ||
          /* The original selector publishes evade0900 before the next
                 * Move enters2147D0. Contact still belongs to the issued
                 *211C08 idle828/830 C1; keep the same exact sender/Give5,
                 *resource and lethal debit checks below. */
          ((retired || state == 0x900u ||
            (state == 0x600u && !m->step_stage && !m->sequence_stage && !m->sequence_pending &&
             gh_r702_pair(&m->b, mot, seq, 0x828) && isfinite(m->sequence_time) && m->sequence_time >= 0 &&
             m->sequence_time < m->motion.frames && !memcmp(p + 0x41c, &m->sequence_time, 4))) &&
           (gh_r702_pair(&m->b, mot, seq, 0x828) || gh_r702_pair(&m->b, mot, seq, 0x830))) ||
          /*2147D0's MD2 left/right evade shares the ordinary Take2E path.
                 *ISO EM1E84C/850 is2DC740/2DE1C0, not an EM25 motion. */
          ((retired || (half(p + 0x2f4) == 0x900 && p[0x2f6] == 1 && p[0x2f7] <= 1)) &&
           (gh_r702_pair(&m->b, mot, seq, 0x84c) || gh_r702_pair(&m->b, mot, seq, 0x854)));
    /* Original213820 binds MD2's real840/844 approach C1 before
     * the preceding EM25 fall reaches Give5. Reuse the complete native
     * sample certificate and retain this same C1 after saturated debit;
     * the registered sender/actual Give5/Take/HP ledger checks below
     * remain mandatory. No player-hit or damage substitution is involved. */
    if (md2 && e->b.work && e->b.work->room == 0x702 &&
        (retired || (half(p + 0x2f4) == 0x600 && p[0x2f6] == 1 && !p[0x2f7])) &&
        r702_body_sidestep_pair(m, p, 0x840))
      matched = 1;
    /* MD2 has published 45 while the sidestep C1 still owns its
     * hitareas. The new attack is only bound in phase one. */
    if (md2 && (retired || state==0x10700u) && gh_r702_pair(&m->b,mot,seq,0x838))
      matched=1;
    /*213EA8 calls2705D8 before replacing MD2's issued838/83C.
     *An idle Take2E therefore still belongs to that registered chase
     *C1; keep the same live Give5, retained sender and debit checks. */
    if (md2 && (retired || !state) && gh_r702_pair(&m->b, mot, seq, 0x838) && !m->step_stage &&
        !m->sequence_stage && !m->sequence_pending && m->motion.frames && isfinite(m->sequence_time) &&
        m->sequence_time >= 0 && m->sequence_time < m->motion.frames &&
        (retired || !memcmp(p + 0x41c, &m->sequence_time, 4)))
      matched = 1;
    /*213EA8 variant1 follows the same MD2 back-chase838/83C pair.
     *The authored variant survives until the real Take2E clears state. */
    if(md2&&gh_r702_back_chase_pair(m,retired?NULL:p))matched=1;
    if (md2 && (retired || state == 0x4500u) &&
        (gh_r702_pair(&m->b, mot, seq, 0x84c) || gh_r702_pair(&m->b, mot, seq, 0x854)))
      matched = 1;
    /* The chase selector publishes 0700 before it replaces the idle C1.
     * Require the registered MD0 98/9C pair both here and after the hit. */
    if (plain6 && (retired || state == 0x700u) && gh_r702_pair(&m->b, mot, seq, 0x98))
      matched = 1;
    if (plain6 && (retired || state == 0x16b00u) && gh_r702_pair(&m->b, mot, seq, 0x3d4))
      matched = 1;
    if (plain6 && (state == 0x10000u || state == 0x20000u) && gh_r702_pair(&m->b, mot, seq, 0x98))
      matched = 1;
    /* Registered plain actors can also take a body hit during navigation. */
    if (plain6 && (gh_r702_plain19_navigation(m, retired ? NULL : p) ||
                   gh_r702_plain19_forward_grab(m, retired ? NULL : p)))
      matched = 1;
    if (!plain6 && !md2 && !matched &&
        (retired || (half(p + 0x2f4) == 0x900 && p[0x2f6] == 1 && p[0x2f7] <= 1))) {
      const unsigned row = em24 ? 0x1584 : 0x3ca8;
      matched = gh_r702_pair(&m->b, mot, seq, row) || gh_r702_pair(&m->b, mot, seq, row + 8);
    }
  } else if (md2 && m->blend_frames == 5 &&
             (retired || (half(p + 0x2f4) == 0x800 && p[0x2f6] == 1 && p[0x2f7] <= 1))) {
    /* The live MD2 turn uses 85C/864 while the previous target falls. */
    matched = gh_r702_pair(&m->b, mot, seq, 0x85c) || gh_r702_pair(&m->b, mot, seq, 0x864);
  } else if (em24 && m->blend_frames == 5 &&
             (retired || (half(p + 0x2f4) == 0x800 && p[0x2f6] == 1 && p[0x2f7] <= 1))) {
    matched=gh_r702_pair(&m->b,mot,seq,0x1594)||gh_r702_pair(&m->b,mot,seq,0x159c);
  } else if (em25 && m->blend_frames == 5 &&
             (retired || (half(p + 0x2f4) == 0x800 && p[0x2f6] == 1 && p[0x2f7] <= 1))) {
    matched = gh_r702_pair(&m->b, mot, seq, 0x3cb8) || gh_r702_pair(&m->b, mot, seq, 0x3cc0);
  } else if (plain6 && m->blend_frames == 5 &&
             (retired || (half(p + 0x2f4) == 0x800 && p[0x2f6] == 1 && p[0x2f7] <= 1))) {
    /* The original MD0 turn has bound DC/E4 before Take20A178.
     * Use the same issued-call proof as its queued continuation, while
     * retaining the physical Give5/source/debit checks below. */
    const unsigned row = gh_r702_md0_issued_row(m);
    matched = (row == 0xdc || row == 0xe4) && (retired || gh_r702_md0_sampled(m));
  }
  /*262AA8/2705D8 publish a new action before Move replaces the
   *MD2 navigation C1. The physical falling Give2E can be consumed in
   *that interval; after saturated28FB88 the same receipt owns state2.
   *Keep all sender/Give5/Take/source-generation checks below unchanged. */
  const int md2_queued = md2 && !p[0x2f6] && !p[0x2f7] &&
                         (state == 0x1500u || state == 0x1700u || state == 0x4b00u || state == 0x4500u);
  if (md2 && (retired || md2_queued) && !m->step_stage && !m->sequence_stage && !m->sequence_pending &&
      !half(p + 0x3ac) && m->motion.frames && isfinite(m->sequence_time) && m->sequence_time >= 0 &&
      m->sequence_time < m->motion.frames && isfinite(m->sequence_window) && m->sequence_window >= 0 &&
      !memcmp(p + 0x41c, &m->sequence_time, 4) && gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0)) {
    static const unsigned rows[] = {0x828, 0x830, 0x838, 0x840, 0x84c, 0x854, 0x85c, 0x864};
    for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
      if (m->blend_frames == (i < 6 ? 10u : 5u) && gh_r702_pair(&m->b, mot, seq, rows[i]))
        matched = 1;
  }
  if (!matched || !((!retired && half(p + 0x54a) > 0 && half(p + 0x54a) <= 10) ||
                    (word(p + 0x2f4) == 2 && !half(p + 0x54a) && word(p + 0x17ac) > 0 &&
                     word(p + 0x17ac) <= 10 && word(p + 0x17b4) == 10)))
    return 0;
  gh_title_player_view *owner = NULL;
  const gh_title_player_view *retained = NULL;
  if (gh_hitarea_object_actor(body, &owner) || owner != &e->object.view ||
      gh_hitarea_object_last_hit_actor(body, &retained) || retained != source)
    return 0;
  const gh_enemy_entry *sender = registered_body_sender(e, source);
  if (!sender || sender == e || sender->resource.bytes != e->resource.bytes)
    return 0;
  const gh_actor_model *model = &sender->initialize.model.model;
  const gh_actor_motion *a = model->motion_owner;
  if (!a || a->b.model != model ||
      !(gh_r702_plain_binding(&a->b) || gh_r702_armed_binding(&a->b) || gh_r702_em25_binding(&a->b) ||
        gh_r702_em24_binding(&a->b) || gh_r702_md2_binding(&a->b) || gh_r506_native_resource(&a->b)))
    return 0;
  const int verify_live_give = check_give || gh_r702_em24_binding(&a->b) || gh_r702_md2_binding(&a->b);
  if (verify_live_give) {
    const gh_enemy_actor *from = (const gh_enemy_actor *)sender;
    if (
        from->stage != 13 || &from->motion.motion != a ||
        !gh_enemy_late_boss_19_retained(from, from->late19.source) || !from->hitareas.created[5])
      return 0;
    const gh_hitarea_object *give = &from->hitareas.units[5];
    gh_title_player_view *giver = NULL;
    if (!give->bytes || give->size < 0x50 || give->fallback || give->group != 1 ||
        give->state != body->state || gh_hitarea_object_actor(give, &giver) || giver != source ||
        word(give->bytes + 0x44) != 0x002e0000u || word(give->bytes + 0x4c) != 10 ||
        word(give->bytes + 0x40) != UINT32_MAX)
      return 0;
  }
  return gh_r702_19_bound_recoil(a) && source->bytes && source->size >= 0x1978 &&
         half(source->bytes + 0x2f4) == 0x301 && source->bytes[0x2f6] == 1 && !source->bytes[0x2f7] &&
         !half(source->bytes + 0x54a) && word(source->bytes + 0x17ac) > 0 &&
         word(source->bytes + 0x17ac) <= (verify_live_give ? 20u : 10u) &&
         (word(source->bytes + 0x17b4) == 10 ||
          (verify_live_give && word(source->bytes + 0x17b4) == 20)) &&
         gh_actor_motion_matches_enemy_call(sender, a, 2, 1, 0);
}
