/*2714E8 follows290770 in the SAME Move. The registered predicate is
 * correctly false now; only the original marked/unlinked zero-spring tail
 * is valid until physical mode3 destruction. */
#include "game_enemy_move_r702_armed_body_marked.inc"
#include "game_enemy_move_r600_exit_release.inc"
/* 290770 unlinks the original quartet only after312708 has released
 * hitareas/solid/spring records. Resume this same Move's2714E8 tail using
 * the marked registry and captured death resource; no fresh live C1 exists. */
static int r501_four_marked_no_spring(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_actor *a = s ? s->enemy : NULL;
  const gh_enemy_entry *e = a ? &a->entry : NULL;
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  if (!e || !m || !p || s->runtime.entry != e || m != &a->motion.motion ||
      s->runtime.timers != &a->timers || e->object.view.bytes != p ||
      !(gh_r501_em17_marked_resource(&m->b) || gh_r600_reinforcement_marked_resource(&m->b)) ||
      !same_wait_resource(s, e) || s->stage != 8 || s->dispatch_pc != 0x25e600 ||
      s->pending_ai_pc != 0x25f1f0 || s->death_phase != 1 || s->death_fade_phase != 11 ||
      s->substate67_stage != 17 || word(p + 0x2f4) != 0x40202u || !(word(p + 0x250) & 0x80000000u) ||
      half(p + 0x54a) || (word(p + 0x16d4) & 0x101002u) != 2u || p[0x531] != 0xff ||
      !(half(p + 0x62c) & 4u) || a->hitareas.created[0] || word(p + 0x698) || a->solids.unit ||
      a->tail.springs_ready || a->tail.spring_records.pointer || word(p + 0x1860) ||
      m->original_call.complete || !m->bound || !m->complete || !m->sequence_valid || m->start_frame_bits ||
      m->blend_frames != 5 || m->flags != 2u * p[0x17c3] ||
      /*2A84A8 has released the terminal C1;434 is back to its bind flags.
     */
      half(p + 0x434) != m->flags || !p[0x436] || !m->motion.frames || (m->motion.flags & 1u) ||
      number(word(p + 0x430)) != (float)(m->motion.frames - 1) || m->motion.bytes != e->resource.bytes ||
      m->motion.size != e->resource.file_extent)
    return 0;
  const unsigned before = word(p + 0x17ac), power = word(p + 0x17b4);
  const int r600 = gh_r600_reinforcement_marked_resource(&m->b);
  const unsigned base = r600 && !gh_r600_md0_dependency(word(p + 0x564)) ? 0x1338u : 0x338u;
  const int standing = gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, base) ||
                       gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, base + 8);
  if (r600 && power == 1)
    return standing && before == 1 && word(p + 0x17a4) >= 1 && word(p + 0x17a8) >= 1;
  /* Collateral Give2E keeps its own actual source receipt, not late19. */
  if (r600 && standing && power == 10 && before && before <= 10 && a->r702_body_hit.valid &&
      a->r702_body_hit.sender_handle && a->r702_body_hit.before == before && a->r702_body_hit.power == 10 &&
      a->r702_body_hit.ledger_a == word(p + 0x17a4) && a->r702_body_hit.ledger_b == word(p + 0x17a8)) {
    const gh_object_source_witness *x = &a->r702_body_hit.resource, *y = &e->resource.source;
    if (x->owner && x->owner == y->owner && x->owner_identity == y->owner_identity &&
        x->generation == y->generation && x->bytes == y->bytes && x->size == y->size &&
        x->kind == y->kind &&
        !gh_game_objects_validate_source(x->owner, x, e->resource.bytes, e->resource.file_extent))
      return 1;
  }
  /* The EMS clears the per-invocation Move cursor after each returned
  * fade frame. Its optional wait_resource need not survive until retirement.
  * The common guard above validates the real marked registry/resource and
  * any present wait witness; the Square ledger and original338/340 corpse
  * remain required after the actual mark/unlink and physical cleanup. */
  if (power == 3 || power == 4)
    return standing && before && before <= power && word(p + 0x17a4) >= power && word(p + 0x17a8) >= power;
  const gh_object_source_witness *x = &a->late19.resource, *y = &e->resource.source;
  if (!a->late19.valid || !s->player || a->late19.source != s->player ||
      a->late19.source_bytes != s->player->bytes || a->late19.before != before ||
      a->late19.power != power || !before || before > power || (power != 10 && power != 20) || !x->owner ||
      x->owner != y->owner || x->owner_identity != y->owner_identity || x->generation != y->generation ||
      x->bytes != y->bytes || x->size != y->size || x->kind != y->kind ||
      gh_game_objects_validate_source(x->owner, x, e->resource.bytes, e->resource.file_extent))
    return 0;
  /*443CA0 keeps the MD4 falling-corpse1390/1398 family through25F1F0.
   * The common source, terminal sample and actual cleanup proofs above
   * apply equally to both native occurrences. */
  if (r600 && !gh_r600_md0_dependency(word(p + 0x564)))
    return standing || gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1390) ||
           gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1398);
  return standing || gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x370) ||
         gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x378) ||
         gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x380) ||
         gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x388);
}
/*2714E8 only dereferences1860 when nonzero.290770 has already run
 *208858 and unlinked this exact transformed R701 source in this Move.
 *Its retained wall sample is not a terminal death MOT.*/
static int completed_interval_sample(const gh_actor_motion *, const uint8_t *, unsigned);
/* EM1D keeps the same landing sample through 290770. Validate the
 * actual row and interval count both before and after unlinking. */
static int r701_transform_sample(const gh_actor_motion *m, const uint8_t *p)
{
  const unsigned dep = word(p + 0x564);
  if (!m->b.resource || m->b.resource_bytes != 5155392u || m->motion.bytes != m->b.resource || !m->bound ||
      !m->sequence_valid || !(half(p + 0x3ac) & 0x10u))
    return 0;
  /* EM1D owns both landing pairs. The third 1288 interval adds
   * bit 10 to 208, while 1290 reaches the same mask in two. */
  if (m->blend_frames == 5 && dep == 0x225) {
    if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1288))
      return completed_interval_sample(m, p, 3);
    return gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1290) &&
           completed_interval_sample(m, p, 2);
  }
  if (m->blend_frames == 5 && dep == 0x22a) {
    if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x560))
      return completed_interval_sample(m, p, 3);
    return gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x568) &&
           completed_interval_sample(m, p, 2);
  }
  if (m->blend_frames != 3 || !completed_interval_sample(m, p, 2))
    return 0;
  return dep == 0x225 ? (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x12a8) ||
                         gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x12c8))
                      : (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x584) ||
                         gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x5a8));
}
static int r701_transform_marked_no_spring(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_actor *a = s ? s->enemy : NULL;
  const gh_enemy_entry *e = a ? &a->entry : NULL;
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  if (!e || !m || !p || s->runtime.entry != e || m != &a->motion.motion ||
      s->runtime.timers != &a->timers || e->object.view.bytes != p || !e->b.work ||
      e->b.work->room != 0x701 || e->request.object_kind != 0x21d ||
      !gh_enemy_stage7_is_cem00_entry(&e->request, 0x701) ||
      !(gh_enemy_entry_model_has_marked_resource(&e->initialize.model.model) ||
        gh_enemy_entry_model_has_r702_death_tail_resource(&e->initialize.model.model)) ||
      s->stage != 8 || s->dispatch_pc != 0x25e600 || s->pending_ai_pc != 0x25f1f0 || s->death_phase != 1 ||
      s->death_fade_phase != 11 || s->substate67_stage != 17 || word(p + 0x2f4) != 0x40202u ||
      !(word(p + 0x250) & 0x80000000u) || half(p + 0x54a) || word(p + 0x560) != 0x3e3 ||
      !((word(p + 0x564) == 0x22a && (half(p + 0x640) == 1 || half(p + 0x640) == 6)) ||
        (word(p + 0x564) == 0x225 && half(p + 0x640) == 5)) ||
      (word(p + 0x16d4) & 0x101002u) != 2u || (word(p + 0x16d0) & 0x200u) || p[0x531] != 0xff ||
      !(half(p + 0x62c) & 4u) || a->hitareas.created[0] || word(p + 0x698) || a->solids.unit ||
      a->tail.springs_ready || a->tail.spring_records.pointer || word(p + 0x1860) ||
      !isfinite(number(word(p + 0x600))) || number(word(p + 0x600)) > 0 || number(word(p + 0x24c)) != 0 ||
      m->original_call.complete || !m->bound || !m->complete || !m->sequence_valid || m->start_frame_bits ||
      p[0x17c3] > 1 || m->flags != 2u * p[0x17c3] || half(p + 0x434) != m->flags ||
      !m->motion.frames || (m->motion.flags & 1u) || m->motion.bytes != e->resource.bytes ||
      m->motion.size != e->resource.file_extent || e->resource.file_extent != 5155392u ||
      m->b.resource != e->resource.bytes || m->b.resource_bytes != e->resource.file_extent ||
      m->step_stage || m->sequence_stage || m->sequence_pending)
    return 0;
  const gh_object_source_witness *x = &a->late19.resource, *y = &e->resource.source;
  if (!a->late19.valid || !s->player || a->late19.source != s->player ||
      a->late19.source_bytes != s->player->bytes || a->late19.before != word(p + 0x17ac) ||
      a->late19.power != word(p + 0x17b4) || !a->late19.before || a->late19.before > a->late19.power ||
      (a->late19.power != 10 && a->late19.power != 20) || !x->owner || x->owner != y->owner ||
      x->owner_identity != y->owner_identity || x->generation != y->generation || x->bytes != y->bytes ||
      x->size != y->size || x->kind != y->kind ||
      gh_game_objects_validate_source(x->owner, x, e->resource.bytes, e->resource.file_extent))
    return 0;
  const uint32_t dep = word(p + 0x564);
  const uint8_t *selector = elf_span(s->elf, s->elf_bytes, 0x4461d0 + 4u * (dep - 0x214u), 4);
  if (!selector || word(selector) != 0x2714a0u)
    return 0;
  return r701_transform_sample(m,p);
}
static int r702_take19_marked_no_spring(const gh_enemy202_move *s, const uint8_t *p)
{
  if(r701_transform_marked_no_spring(s,p))return 1;
  if(r600_exit_marked_no_spring(s,p)||r501_four_marked_no_spring(s,p)||r702_armed_body_marked_no_spring(s,p))return 1;
  const gh_enemy_actor *a = s ? s->enemy : NULL;
  const gh_enemy_entry *e = a ? &a->entry : NULL;
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  /* The standing-body death has no player Take19 ledger. Its own source
  * witness was captured by the Give2E debit before the death animation. */
  const int body25 = e && e->request.dependency_kind == 0x225 &&
                     (e->request.entry_number == 1 || e->request.entry_number == 4 ||
                      e->request.entry_number == 7 || e->request.entry_number == 10);
  const int body_md2=e&&e->request.dependency_kind==0x20d&&e->request.entry_number==2;
  /*The plain MD0 standing Give2E death uses338/340, even when its
   *runtime TXE is228. Unlike falling Take19 it never binds370..388. */
  /*Original EMS plain MD0 also has the DF1/TXE228 placement. The
   *factory registration, marked resource and captured Give2E ledger below
   *remain mandatory; DF1 is placement metadata, not a surviving weapon. */
  const int body_plain = e && e->request.dependency_kind == 0x201 && e->request.dependency_flags <= 1 &&
                         !(e->request.flags & 1u) && e->initialize.model.occurrence == 2;
  const unsigned body_row = body_plain ? 0x338u : body_md2 ? 0xaccu : body25 ? 0x1338u : 0x1760u;
  const int r802_body = e && m && p && gh_enemy_entry_model_has_r802_death_tail_resource(m->b.model) &&
                        a->r702_body_hit.valid && a->r702_body_hit.sender_handle &&
                        a->r702_body_hit.before == word(p + 0x17ac) && a->r702_body_hit.power == 10 &&
                        a->r702_body_hit.ledger_a == word(p + 0x17a4) &&
                        a->r702_body_hit.ledger_b == word(p + 0x17a8) && word(p + 0x17ac) > 0 &&
                        word(p + 0x17ac) <= 10 && word(p + 0x17b4) == 10 &&
                        /*25E790's standing death keeps338/340 through25F1F0 fade.
     * It never becomes the Take19 falling-corpse370..388 family. */
                        (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x338) ||
                         gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x340));
  const int body =
      r802_body ||
      (e && m && p && a->r702_body_hit.valid && a->r702_body_hit.sender_handle &&
       a->r702_body_hit.before == word(p + 0x17ac) && a->r702_body_hit.power == 10 &&
       a->r702_body_hit.ledger_a == word(p + 0x17a4) && a->r702_body_hit.ledger_b == word(p + 0x17a8) &&
       (e->request.dependency_kind == 0x224 || body25 || body_md2 || body_plain) && e->resource.bytes &&
       e->resource.file_extent >= body_row + 16 && m->b.resource == e->resource.bytes &&
       m->b.resource_bytes == e->resource.file_extent && word(p + 0x17ac) > 0 && word(p + 0x17ac) <= 10 &&
       word(p + 0x17b4) == 10 &&
       (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, body_row) ||
        gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, body_row + 8)));
  const int em1d = e && e->b.work && e->b.work->room == 0x701 && e->request.object_kind == 0x21d &&
                   (e->request.dependency_kind == 0x203 || e->request.dependency_kind == 0x216 ||
                    e->request.dependency_kind == 0x224 || e->request.dependency_kind == 0x225);
  const unsigned r802_dep = e && p ? word(p + 0x564) : 0;
  const uint8_t *r802_selector =
      (s && (r802_dep == 0x23a || r802_dep == 0x242 || r802_dep == 0x243))
          ? elf_span(s->elf, s->elf_bytes, 0x446188 + 4u * (r802_dep - 0x202u), 4)
          : NULL;
  /*243 selects27144C allocation at Init.208858 has now released those
   * spring records; the common zero-pointer checks below authenticate that. */
  const int em802 = e && m && gh_enemy_entry_model_has_r802_death_tail_resource(m->b.model) &&
                    r802_selector && word(r802_selector) == (r802_dep == 0x243 ? 0x27144cu : 0x2714a0u);
  if (!e || s->runtime.entry != e || m != &a->motion.motion || !e->b.work ||
      (!em802 && !em1d && e->b.work->room != 0x702) || s->stage != 8 || s->dispatch_pc != 0x25e600 ||
      s->pending_ai_pc != 0x25f1f0 || s->death_phase != 1 || s->death_fade_phase != 11 ||
      s->substate67_stage != 17 || (!em802 && !em1d && e->request.object_kind != 0x21e) ||
      (!em802&&!gh_enemy_stage7_is_cem00_entry(&e->request, e->b.work->room)) || e->object.view.bytes != p ||
      (!em802 && !em1d && e->request.dependency_kind != 0x201 && e->request.dependency_kind != 0x224 &&
       e->request.dependency_kind != 0x225 && !body_md2) ||
      !(gh_enemy_entry_model_has_marked_resource(&e->initialize.model.model) ||
        gh_enemy_entry_model_has_r702_death_tail_resource(&e->initialize.model.model)) ||
      word(p + 0x2f4) != 0x40202u || !(word(p + 0x250) & 0x80000000u) || half(p + 0x54a) ||
      (word(p + 0x16d4) & 0x101002u) != 2u || p[0x531] != 0xff || !(half(p + 0x62c) & 4u) ||
      a->hitareas.created[0] || word(p + 0x698) || a->solids.unit || a->tail.springs_ready ||
      a->tail.spring_records.pointer || word(p + 0x1860) ||
      (!body && (!a->late19.valid || !s->player || a->late19.source != s->player ||
                 a->late19.source_bytes != s->player->bytes || a->late19.before != word(p + 0x17ac) ||
                 a->late19.power != word(p + 0x17b4) || !a->late19.before ||
                 a->late19.before > a->late19.power || (a->late19.power != 10 && a->late19.power != 20))) ||
      m->original_call.complete || !m->bound || !m->complete || !m->sequence_valid || m->start_frame_bits ||
      m->blend_frames != 5 || p[0x17c3] > 1 || m->flags != 2u * p[0x17c3] || half(p + 0x434) != m->flags ||
      !p[0x436] || !m->motion.frames || number(word(p + 0x430)) != (float)(m->motion.frames - 1) ||
      m->motion.bytes != e->resource.bytes || m->motion.size != e->resource.file_extent ||
      e->resource.file_extent != (em802?5620864u:em1d ? 5155392u : 5711488u))
    return 0;
  const uint32_t dependency = word(p + 0x564);
  if (dependency >= 0x214) {
    if (dependency - 0x214u > 0x60u)
      return 0;
    const uint8_t *selector = elf_span(s->elf, s->elf_bytes, 0x4461d0 + 4u * (dependency - 0x214u), 4);
    /*243's original27144C Init allocated spring records. The R802
     * retained-source and complete208858 zero-spring proof above covers
     * their actual release; do not reclassify it as a2714A0 Init here. */
    if (!selector || word(selector) != (em802 && dependency == 0x243 ? 0x27144cu : 0x2714a0u))
      return 0;
  } else {
    /*271424's unsigned underflow selects the same2714A0 return. */
    const uint8_t *branch = elf_span(s->elf, s->elf_bytes, 0x271424, 12);
    if ((dependency != 0x201 && !body_md2) || !branch || word(branch) != 0x2444fdecu || word(branch + 4) != 0x2c830061u ||
        word(branch + 8) != 0x1060001cu)
      return 0;
  }
 const gh_object_source_witness *x=body?&a->r702_body_hit.resource:&a->late19.resource,*y=&e->resource.source;
  if (!x->owner || x->owner != y->owner || x->owner_identity != y->owner_identity ||
      x->generation != y->generation || x->bytes != y->bytes || x->size != y->size || x->kind != y->kind ||
      gh_game_objects_validate_source(x->owner, x, e->resource.bytes, e->resource.file_extent))
    return 0;
  if(r802_body)return 1;
  /*338/340 is also the original standing death after an authenticated
   *player Take. The common guard above already requires either the body
   *receipt or the retained player ledger and matching resource witness. */
  /*Standing338/340 is an additional terminal pair. Do not return false
   *here for the same MD0's falling370..388 family: it must reach the
   *original shared terminal pair test below (s4188/4198:388). */
  if (body_plain && (body || gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x338) ||
                     gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x340)))
    return 1;
  if(body_md2)return body||gh_r702_pair(&m->b,m->motion.offset,m->sequence_offset,0xb3c)||
    gh_r702_pair(&m->b,m->motion.offset,m->sequence_offset,0xb44);
  if (e->request.dependency_kind == 0x224)
  return body||gh_r702_pair(&m->b,m->motion.offset,m->sequence_offset,0x17b0)||gh_r702_pair(&m->b,m->motion.offset,m->sequence_offset,0x17b8);
  if (e->request.dependency_kind == 0x225)
    return body || gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1390) ||
           gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1398);
  return gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x370) ||
         gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x378) ||
         gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x380) ||
         gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x388);
}
