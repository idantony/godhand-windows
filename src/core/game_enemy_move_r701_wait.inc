/* R607 and R701 authored appearance1/4/24 and ordinary waits use the same
 * original20FBB8 controller, with its exact mixed MOT/SEQ selectors. */
static int r701_wait_rows(unsigned dependency, unsigned appearance, int enter, unsigned *mot, unsigned *seq)
{
  if (appearance == 1) {
    if (dependency != 0x22a)
      return 1;
    *mot = enter ? 0x3fc : 0x404;
  } else if (appearance == 4) {
    if (dependency != 0x224)
      return 1;
    *mot = enter ? 0x1800 : 0x1808;
  } else if (appearance == 24) {
    const unsigned initial = gh_enemy_appearance24_offset_0020fec8(dependency);
    if (!initial)
      return 1;
    const int em42 = dependency == 0x242 || dependency == 0x243;
    *mot = enter ? initial : em42 ? 0x7b4 : (dependency == 0x228 || dependency==0x201 || dependency==0x20d) ? 0x414 : 0x1420;
  } else if (!appearance || (appearance==27&&dependency==0x229)) {
    /*433170 only indexes appearances below26. R301's authored27 falls
     *through20FC7C to the same dependency pair as its ordinary stamp8. */
    switch (dependency) {
    case 0x23a:case 0x204:case 0x22b:*mot=enter?0x98:0x414;break;
    case 0x242:case 0x243:*mot=enter?0x35cc:0x7b4;break;
    /* Actual4331E0/433E70: the mixed original selector pairs. */
    case 0x202:
    case 0x229:
    case 0x213:
    case 0x217:
      *mot = enter ? 0x648 : 0x7b4;
      break;
    case 0x218:
      /*4331E0[218-202]->20FD38;433E70[218-202]->210B34.
       * The Init828/82C is not the later idle3BB4/3BB8. */
      *mot = enter ? 0x3bb4 : 0x414;
      break;
    case 0x20d:
    case 0x20e:
      *mot = enter ? 0x828 : 0x414;
      break;
    case 0x21d:
    case 0x22e:
    case 0x22c:
    case 0x21c:
      *mot = enter ? 0x10a8 : 0x1420;
      break;
    case 0x207:
      *mot = enter ? 0x1560 : 0x1808;
      break;
    case 0x244:
      *mot = enter ? 0x35cc : 0x7b4;
      break;
    case 0x211:
    case 0x270:
    case 0x271:
    case 0x272:
    case 0x273:
    case 0x274:
      *mot = enter ? 0xcf8 : 0xfcc;
      break;
    /*4331E0 ->20FDA4;433E70 ->210B34.*/
    case 0x20c:case 0x24f:*mot=enter?0x1eac:0x414;break;
    case 0x201:*mot=enter?0x98:0x414;break;
    case 0x206:*mot=enter?0x1560:0x1808;break;
    case 0x21a:*mot=enter?0x10a8:0x1420;break;
    case 0x216:
    case 0x22a:
      *mot = enter ? 0x648 : 0x7b4;
      break;
    case 0x224:
      *mot = enter ? 0x1560 : 0x1808;
      break;
    case 0x225:
    case 0x24d:
      *mot = enter ? 0x3c88 : 0x1420;
      break;
    case 0x226:
      *mot = enter ? 0xcf8 : 0xfcc;
      break;
    default:
      return 1;
    }
  } else
    return 1;
  *seq = enter && (!appearance || appearance == 27) &&
                 (dependency == 0x202 || dependency == 0x229 || dependency == 0x216 ||
                  dependency == 0x22a || dependency == 0x213 || dependency == 0x217)
             ? 0x9c
             : *mot + 4;
  return 0;
}
/*23F028 already implements the original MT choice between6B and2705D8.
 *Both returns retain the issued71 C1; no new draw or forced selector. */
static int r701_state71_return_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !s->runtime.entry || !s->runtime.entry->b.work ||
      s->runtime.entry->b.work->room != 0x701 || s->pending_ai_pc != 0x23f028 ||
      (s->state71_phase != 14 && s->state71_phase != 19) || half(p + 0x2f4) != 0x7100 ||
      (p[0x2f6] != 1 && p[0x2f6] != 3) || p[0x2f7] || p[0x17c3] || !registered_stage6_owner(s, p) ||
      !registered_own_motion_resource(s))
    return 0;
  const unsigned row = p[0x2f6] == 1 ? 0x41c : 0x1430;
  const uint32_t start = p[0x2f6] == 1 ? gh_state71_start_bits(word(p + 0x17d0)) : 0;
  return bound_recovery_row(s, row) && completed_registered_motion_call(s, start, 10, 0);
}
static int r701_wait_return_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_actor *a = s ? s->enemy : NULL;
  if (!a || !a->entry.b.work ||
      (a->entry.b.work->room != 0x607 && a->entry.b.work->room != 0x701 &&
       !((a->entry.b.work->room==0x702||a->entry.b.work->room==0x604)&&a->entry.request.appearance==24) &&
       !gh_enemy_stage8_is_cem00_entry(&a->entry.request, a->entry.b.work->room) &&
       !gh_enemy_mixed_is_cem00_entry(&a->entry.request,a->entry.b.work->room)) ||
      s->pending_ai_pc != 0x20fbb8 || half(p + 0x2f4) != 0x100 || !registered_stage6_owner(s, p))
    return 0;
  const unsigned appearance = a->entry.request.appearance;
  if (p[0x2f7] != (appearance == 1 ? 2u : appearance == 4 ? 1u : 0u))
    return 0;
  const int enter = s->substate67_stage == 93 && p[0x2f6] == 2;
  if (!enter && !(s->substate67_stage == 77 && p[0x2f6] == 3))
    return 0;
  unsigned mot = 0, seq = 0;
  if (r701_wait_rows(word(p + 0x564), appearance, enter, &mot, &seq))
    return 0;
  /* Original21058C uses a live right-hand OM3B7 exactly like the other
   * real held weapons. Its exit433E70 remains the normal414/418 pair. */
  if (enter && gh_r607_lighter_resource(&s->runtime.motion->b) &&
      gh_enemy_timers_weapon_kind(&a->timers) == 0x3b7) {
    mot = 0x44c;
    seq = 0x450;
  }
  const uint32_t start =
      enter && appearance == 24 ? bits((float)(7u - (a->entry.request.entry_number & 7u))) : 0;
  const gh_actor_motion *m = s->runtime.motion;
  const gh_object_view *r = &a->entry.resource;
  return completed_registered_motion_call(s, start, enter ? 0 : 10, 0) && r->file_extent > mot + 4 &&
         r->file_extent > seq + 4 && m->motion.bytes == r->bytes &&
         m->motion.offset == word(r->bytes + mot) && m->sequence_offset == word(r->bytes + seq);
}
