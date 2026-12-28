#include "game_enemy_r704.h"
#include "game_actor_motion_late_take.h"
#include "game_actor_motion_em42_hold.h"
#include "game_actor_motion_r702_em25.h"
#include "game_actor_motion_r804_entry.h"
#include "game_actor_motion_r701_em26_pair.h"
#include "game_actor_motion_r200_em1a_pair.h"
#include "game_enemy_r602_hold.h"
/* 23A4FC/23A50C similarly lend EM79 rows 2138/2140 to PL00 in R804.
 * Both pairs issue frame-zero actor effects with an explicit bank. */
static unsigned player_hold_count(unsigned bank, unsigned member)
{
  if (!bank)
    return (member==0x47||member==0x48)?6u:member == 0x49 ? 3u : member == 0x59 ? 8u : member == 0x5a ? 6u : 0u;
  if (bank == 0xbd) return member == 0x29 ? 10u : member == 0x2a ? 15u : 0u;
  if(bank==0x72)return member==1?2u:0u;
  if(bank==0xcd)return member==0x71?16u:member==0x1d?6u:0u;
  if(bank==0xbc)return member==0x65?17u:0u;
  if (bank == 0xd0)
    return member == 0x46 ? 22u : member == 6 ? 2u : member == 0x78 ? 6u : member == 0x79 ? 4u : 0u;
  return 0;
}
static unsigned player_hold_bank(unsigned member)
{
  if(member==0x71||member==0x1d)return 0xcd;
  if(member==0x65)return 0xbc;
  if (member == 0x29 || member == 0x2a) return 0xbd;
  return member==1?0x72:member == 6 || member == 0x46 || member == 0x78 || member == 0x79 ? 0xd0 : 0;
}
/* 23A5B0/23A5D0 lend 36D8/36E8 to PL00 01/19. The two frame-zero
 * C2 records are CORE0:59 and 5A, not the enemy CORE58:59 family. */
static int paired_hold_owner(const gh_actor_model *m, const gh_title_player_view *a)
{
  return m && a && a->bytes && a->size >= GH_TITLE_PLAYER_BYTES && m->root.bytes == a->bytes &&
         m->native_identity == m && m->ready && m->parts_ready && m->part_count && m->work &&
         (m->work->room == 0x101 || m->work->room == 0x301 || m->work->room == 0x700 || m->work->room == 0x704 ||
          m->work->room == 0x607 || m->work->room == 0x804 || m->work->room == 0x702 ||
          m->work->room == 0x701 || m->work->room == 0x200 || m->work->room == 0x602) &&
         a->original_vtable214 == 0x41d220 && w(a->bytes + 0x214) == 0x41d220 &&
         w(a->bytes + 0x2fc) >> 16 == 0x100;
}
/*11C988 phase2 borrows the real lender1014/1018 and publishes phase3.
 * That original SEQ alone authors CORE0:49 at frame0, mode0/partFF/flags7. */
const uint8_t *gh_effect_em0f_player_hold_record(const gh_actor_model *m, const gh_title_player_view *a)
{
  if (!paired_hold_owner(m, a) || !m->motion_owner || w(a->bytes + 0x2f4) != 0x30c01u)
    return NULL;
  const gh_actor_motion *x = m->motion_owner;
  if (!gh_r701_em26_pair_parameters(&x->b, x->motion.offset, x->sequence_offset, 0, 0, 0) || !x->bound ||
      !x->complete || !x->sequence_valid || x->start_frame_bits || x->blend_frames || x->flags ||
      !x->original_call.complete || !x->original_call.release_previous || x->original_call.model != m ||
      x->original_call.work != m->work || x->original_call.resource != x->b.resource ||
      x->original_call.resource_bytes != x->b.resource_bytes || x->original_call.start_frame_bits ||
      x->original_call.blend_frames || x->original_call.flags ||
      x->original_call.motion_offset != x->motion.offset ||
      x->original_call.candidate_offset != x->sequence_offset || !x->sequence_effect_gate ||
      x->sequence_stage || !isfinite(x->sequence_time) || !isfinite(x->sequence_window) ||
      x->sequence_window <= 0 || x->sequence_time < 0 || x->sequence_time >= x->sequence_window)
    return NULL;
  const uint8_t *p = a->bytes;
  const gh_enemy_entry *e = x->b.borrowed_resource_entry;
  const size_t seq = x->sequence_offset, n = e->resource.file_extent;
  if (!e->resource.file_extent_known || n > e->resource.size || seq > n || n - seq < 0x20 ||
      h(p + 0x3ae) != 1 || w(p + 0x3b0) != 0x4900u || w(p + 0x3b4) || w(p + 0x3b8) != 0x7ffu ||
      !(p[0x410] & 0x80) || memcmp(p + 0x41c, &x->sequence_time, 4))
    return NULL;
  const uint8_t *s = e->resource.bytes + seq;
  const size_t off = h(s + 20);
  static const uint8_t record[12] = {0, 0, 0, 0, 0, 0, 0, 0, 0x49, 255, 7, 0};
  if (w(s) != 0x00514553u || s[28] != 1 || h(s + 22) != 1 || off < 0x20 || off > n - seq ||
      n - seq - off < 12 || memcmp(s + off, record, 12))
    return NULL;
  return s + off;
}
static const uint8_t *paired_hold_record(const gh_actor_model *m, const gh_title_player_view *a)
{
  if (paired_hold_owner(m, a) && m->work->room == 0x602) {
    const uint8_t *r = gh_r602_em64_hold_effect_record(m->motion_owner);
    return r && r[7] == 0xbc && r[8] == 0x65 && r[9] == 255 && r[10] == 7 && !w(r) ? r : NULL;
  }
  const uint8_t *em0f=gh_effect_em0f_player_hold_record(m,a);
  if(em0f)return em0f;
  /* Only the borrowed 1014/1018 call above belongs to R101. */
  if (!paired_hold_owner(m, a) || m->work->room == 0x101 || m->work->room == 0x301 || !m->motion_owner)
    return NULL;
  const gh_actor_motion *x = m->motion_owner;
  const uint8_t *p = a->bytes;
  const gh_enemy_entry *e = x->b.borrowed_resource_entry;
  const int r200=m->work->room==0x200&&h(p+0x2f4)==0x1501;
  const int em25=m->work->room==0x702||m->work->room==0x701;
  const int em76=m->work->room==0x700&&h(p+0x2f4)==0x1001;
  const int em65 = m->work->room == 0x704;
  const int em79 = m->work->room == 0x804;
  const unsigned phase = p[0x2f6];
  const int hold17=em79&&h(p+0x2f4)==0x1101;
  const unsigned row = r200         ? (phase == 1   ? 0x1474u
                                       : phase == 3 ? 0x147cu
                                                    : 0)
                       : em76       ? (phase == 1   ? 0x2428u
                                       : phase == 3 ? 0x2430u
                                                    : 0)
                       : em65       ? (phase == 1 || phase == 3 ? gh_em65_hold_row(phase - 1) : 0)
                       : em25       ? (phase == 1 ? 0x14b0 : 0)
                       : phase == 1 ? (em79 ? (hold17 ? 0x20e0 : 0x2138) : 0x36d8)
                       : phase == 3 ? (em79 ? (hold17 ? 0x20e8 : 0x2140) : 0x36e8)
                                    : 0;
  const unsigned member = r200 ? (phase==1?0x47u:0x48u) : em76 ? (phase==1?0x71u:0x1du) : em65 ? (phase == 1 ? 0x29 : 0x2a) :
                          em25   ? 1
                          : em79 ? (hold17 ? (phase == 1 ? 0x46 : 6) : (phase == 1 ? 0x78 : 0x79))
                                 : (phase == 1 ? 0x59 : 0x5a);
  const unsigned bank = player_hold_bank(member);
  if (!row ||
      h(p + 0x2f4) != (r200 ? 0x1501 : em76   ? 0x1001
                       : em65 ? 0x1f01
                       : em25 ? 0x1601
                       : em79 ? (hold17 ? 0x1101 : 0x1301)
                              : 0x1901) ||
      p[0x2f7] || !e ||
      !(r200 ? gh_r200_em1a_player15_bound(x) : em76   ? gh_r700_hold53_lender(e, m->work)
        : em65 ? gh_em65_lender(e, m->work)
        : em25 ? gh_r702_em25_player16_parameters(&x->b, x->motion.offset, x->sequence_offset, 0, 0, 0)
        : em79 ? gh_em79_lender(e, m->work)
               : gh_em42_lender(e, m->work)) ||
      x->b.model != m || x->b.work != m->work ||
      x->b.borrowed_resource_owner != &e->initialize.model.model ||
      x->b.borrowed_resource_handle != e->handle || x->b.borrowed_resource_pools != e->b.pools ||
      x->b.resource != e->resource.bytes || x->b.resource_bytes != e->resource.size ||
      !x->original_call.complete || !x->original_call.release_previous || x->original_call.model != m ||
      x->original_call.work != m->work || x->original_call.resource != e->resource.bytes ||
      x->original_call.resource_bytes != e->resource.size || x->original_call.start_frame_bits ||
      x->original_call.blend_frames || x->original_call.flags || x->start_frame_bits || x->blend_frames ||
      x->original_call.motion_offset != w(e->resource.bytes + row) ||
      x->motion.offset != w(e->resource.bytes + row) ||
      x->original_call.candidate_offset != w(e->resource.bytes + row + 4) ||
      x->sequence_offset != w(e->resource.bytes + row + 4) || !x->sequence_valid ||
      !x->sequence_effect_gate || x->sequence_stage || !isfinite(x->sequence_time) ||
      !isfinite(x->sequence_window) || x->sequence_time < 0 || x->sequence_time >= x->sequence_window ||
      h(p + 0x3ae) != 1 || w(p + 0x3b0) != ((member << 8) | bank) || w(p + 0x3b4) || w(p + 0x3b8) != 0x7ff)
    return NULL;
  const size_t seq = x->sequence_offset;
  if (seq > e->resource.file_extent || e->resource.file_extent - seq < 24)
    return NULL;
  const uint8_t *s = e->resource.bytes + seq;
  const unsigned offset = h(s + 20);
  if (w(s) != 0x00514553u || h(s + 22) != 1 || offset > e->resource.file_extent - seq ||
      e->resource.file_extent - seq - offset < 12)
    return NULL;
  const uint8_t *r = s + offset;
  static const uint8_t prefix[8] = {0};
  if (memcmp(r, prefix, 7) || r[7]!=bank || r[8] != member || r[9] != 0xff || r[10] != 7 || r[11])
    return NULL;
  return r;
}
static int paired_hold_row(const uint8_t *r, unsigned member, unsigned ordinal)
{
  static const uint64_t hashes[2][8] = {
      {UINT64_C(0xF52250944D035206), UINT64_C(0x4E065B2A5C660BB3), UINT64_C(0x45F2F7CCCC5268AA),
       UINT64_C(0x1305E0C0C7AA028B), UINT64_C(0x40C196068CB55775), UINT64_C(0x648A53C664E16C57),
       UINT64_C(0x4EE2DE7E6F25723B), UINT64_C(0x81A7EEA3C6423339)},
      {UINT64_C(0x0A24B19F234B4153), UINT64_C(0xB9206B913557650D), UINT64_C(0x28646EC6180F3229),
       UINT64_C(0x41906E79138F9DAD), UINT64_C(0x6F1D2EE42EB335A3), UINT64_C(0xB25B690948F8BD67)}};
  static const uint64_t em79[2][6] = {{UINT64_C(0xD4F3D543539D0607), UINT64_C(0xE0BFA0F89F28B4E1),
                                       UINT64_C(0x2308241A0D8B99D0), UINT64_C(0xB330896EC5EEB552),
                                       UINT64_C(0x53E627D9369A34B6), UINT64_C(0x1036DF385E40EAEB)},
                                      {UINT64_C(0xD4F3D543539D0607), UINT64_C(0xE0BFA0F89F28B4E1),
                                       UINT64_C(0x54CDEAA3E3599373), UINT64_C(0xB330896EC5EEB552)}};
  if (!r || ordinal >= player_hold_count(player_hold_bank(member), member))
    return 0;
  uint64_t value = UINT64_C(0xcbf29ce484222325);
  for (unsigned j = 0; j < 0x2f0; j++)
    value = (value ^ r[j]) * UINT64_C(0x100000001b3);
  static const uint64_t hold17_6[] = {UINT64_C(0x3b833477ff832577), UINT64_C(0xcfeba556a0dfea40)};
  static const uint64_t hold17_46[] = {
      UINT64_C(0x9f9b8706706711ca), UINT64_C(0xca1ba14e2bdf5e94), UINT64_C(0x84a66dcb4c081225),
      UINT64_C(0xd3c003f0a9466842), UINT64_C(0x5134c8ab4be4574e), UINT64_C(0xc0d32a316a029045),
      UINT64_C(0xafa513758e8c3482), UINT64_C(0x3b09cf2b6c2406b1), UINT64_C(0xe04cab0279ddfa0e),
      UINT64_C(0xa3592aa5039e81f6), UINT64_C(0x96b7d507c51f15a9), UINT64_C(0x76a59bf0ee96e862),
      UINT64_C(0x6564d5dcd632bcee), UINT64_C(0x05aa57770d8cbcfa), UINT64_C(0x6a411e996a03e585),
      UINT64_C(0xdb5a00e5e4a39030), UINT64_C(0x46b5f21f7e8439a3), UINT64_C(0xbf965b25a83e22bc),
      UINT64_C(0x1038ef5ce1aa2304), UINT64_C(0xc94394f78399f1c7), UINT64_C(0xd5725ae9a151df84),
      UINT64_C(0xf0f06998a2f3ac80)};
  /*Original CD71/1D are the complete16/6 ESP10 authored lines.*/
  if (member == 0x71) {
    static const uint64_t hashes[] = {
        UINT64_C(0xabf4d4dd76e69cb1), UINT64_C(0x9884c6e2845ebf71), UINT64_C(0x46003293fc5d53bd),
        UINT64_C(0xe30c3db1fad278a7), UINT64_C(0xa5fb59b3e387dd45), UINT64_C(0xea6353ade991cf2b),
        UINT64_C(0x221469187e12fa8d), UINT64_C(0x3910c48b2d62bc5e), UINT64_C(0x5c97e2371c1360f5),
        UINT64_C(0x20f5e1d0535062ef), UINT64_C(0x587687d973f0b350), UINT64_C(0x26467b3b7eddcba5),
        UINT64_C(0x58b5b53dccfe5301), UINT64_C(0x0333466635279adb), UINT64_C(0xe1a27ff8fc7cd0ab),
        UINT64_C(0xc6f52f3f3c741e4d)};
    return value == hashes[ordinal];
  }
  if (member == 0x1d) {
    static const uint64_t hashes[] = {UINT64_C(0xa15eaabf1beaf83a), UINT64_C(0x0e3762867f4f4be6),
                                      UINT64_C(0xf563803a096919d2), UINT64_C(0x63ba6aedf401a766),
                                      UINT64_C(0x359c353d0476f481), UINT64_C(0xc3e2474b17ba0f6d)};
    return value == hashes[ordinal];
  }
  if (member == 0x47 || member == 0x48) {
    static const uint64_t rows[2][6] = {
        {UINT64_C(0x31c361948864e15e), UINT64_C(0xeb953bab33bdffb1), UINT64_C(0x13d2031106bc1007),
         UINT64_C(0x5634e35ac5d93b59), UINT64_C(0x3e93ad490ed7f2ab), UINT64_C(0x588605b6e91b8ea0)},
        {UINT64_C(0x0213783e4ac48277), UINT64_C(0x128f715eba4a9aa2), UINT64_C(0xa029a5f480631ae3),
         UINT64_C(0x3f9140f822166849), UINT64_C(0x3ff1996e59b80994), UINT64_C(0xe245e8a003ffced5)}};
    return value == rows[member - 0x47][ordinal];
  }
  if (member == 0x49) {
    static const uint64_t em0f[3] = {UINT64_C(0x57b960a507006884), UINT64_C(0x71ef31e7e7dd54f0),
                                     UINT64_C(0x4319027ef84e12aa)};
    return value == em0f[ordinal];
  }
  /* Original EM64 EFF/TBL1:65 at1384D0, all17 authored rows. */
  if (member == 0x65) {
    static const uint64_t em64[17] = {
        UINT64_C(0x688867e3c5d86ae2), UINT64_C(0xa01d0ca4c0d13027), UINT64_C(0x7c75f5de7e7d106a),
        UINT64_C(0xe5b67d9b902a4b9e), UINT64_C(0x3714fb27a25b7c6b), UINT64_C(0x6142e2ff515c8897),
        UINT64_C(0xa624d2b7369012a8), UINT64_C(0x6c6044039363d41e), UINT64_C(0xdd72823692b3159e),
        UINT64_C(0xc40a7f67634dd243), UINT64_C(0x789f804e573639df), UINT64_C(0x672d9887f1e57716),
        UINT64_C(0xffd6927b16687eb0), UINT64_C(0xd216135e87a6783e), UINT64_C(0x3f640961ac7626ea),
        UINT64_C(0x7387ecb4ae4e6f1b), UINT64_C(0xa25e9e7d248e87e4)};
    return value == em64[ordinal];
  }
  if (member == 1) {
    static const uint64_t em25[2] = {UINT64_C(0xef638245a9efd50b), UINT64_C(0x50f53a979691e231)};
    return value == em25[ordinal];
  }
  /* The two EM65 SEQs attach BD:29 and BD:2A to PL00 at frame zero. */
  static const uint64_t em65_29[] = {UINT64_C(0xb6915e590f7b786b), UINT64_C(0x0c65efe53ba6e983),
                                     UINT64_C(0x75335058187084a5), UINT64_C(0xc4f352cfe9cb70fd),
                                     UINT64_C(0x59e253a480c718fd), UINT64_C(0xfd07f27cb238f286),
                                     UINT64_C(0xb8a26cca7e588357), UINT64_C(0x8cfc95a1aca0b8bc),
                                     UINT64_C(0xa5b1afa3dc20169a), UINT64_C(0x4fd37c95be4cd6d2)};
  static const uint64_t em65_2a[] = {
      UINT64_C(0x69ef88beeb66010f), UINT64_C(0x38cd3663212ef615), UINT64_C(0x6763c9519516a36f),
      UINT64_C(0xbbc348ba71d20ba8), UINT64_C(0xbd8e515e3a86f3e0), UINT64_C(0x53f7c98fd2f68946),
      UINT64_C(0x16f23a04e58d9325), UINT64_C(0xdeaf87d8984d8bc8), UINT64_C(0x12e978561b3936cf),
      UINT64_C(0xc4739ab007c358d7), UINT64_C(0x1c05c3b3fbadf466), UINT64_C(0x52306f8bd337b40d),
      UINT64_C(0x3487220e9d1072be), UINT64_C(0xb418e3340eb22f1c), UINT64_C(0x411c508ba2e84bd2)};
  if (member == 0x29)
    return value == em65_29[ordinal];
  if (member == 0x2a)
    return value == em65_2a[ordinal];
  if (member == 6)
    return value == hold17_6[ordinal];
  if (member == 0x46)
    return value == hold17_46[ordinal];
  return value == (player_hold_bank(member)?em79[member-0x78][ordinal]:hashes[member-0x59][ordinal]);
}
gh_effect_status gh_effect_create_paired_hold_0014fb48(gh_effect_create_call *c,
                                                            const gh_effect_create_request *r,
                                                            uint32_t scale, const gh_actor_model *m)
{
  const uint8_t *record = r ? paired_hold_record(m, r->actor) : NULL;
  if (!record || r->bank != record[7] || r->index != record[8] || r->mode || r->selector != -1 || !scale ||
      scale != w(r->actor->bytes + 0x114) || (scale & 0x80000000u) || (scale & 0x7f800000u) == 0x7f800000u)
    return GH_EFFECT_UNSUPPORTED;
  gh_effect_status status = gh_effect_create_begin(c, r);
  if (!status) {
    c->configuration_model = m;
    c->configuration_nested_scale = scale;
  }
  return status;
}
static int paired_hold_request(const gh_effect_create_call *c, const gh_effect_create_bindings *b)
{
  if (!c || !b || c->request.mode || c->request.selector != -1 ||
      !player_hold_count(c->request.bank,c->request.index) || !c->configuration_nested_scale ||
      c->configuration_model != b->model || !b->model || b->work != b->model->work)
    return 0;
  const uint8_t *r = paired_hold_record(b->model, c->request.actor);
  return r && r[7]==c->request.bank && r[8] == c->request.index &&
         c->configuration_nested_scale == w(c->request.actor->bytes + 0x114);
}
/* Canonical pointer/ordinal survives original emitter expiry and slot reuse. */
static int paired_hold_registered_row(const gh_game_effects *owner, gh_effect_view row,
                                           unsigned member)
{
  if (!player_hold_count(player_hold_bank(member),member) || !row.bytes || row.size != 0x2f0)
    return 0;
  gh_effect_view est;
  const unsigned count = player_hold_count(player_hold_bank(member),member);
  if (gh_effect_est_at_00306030(owner, player_hold_bank(member), member, &est) || !est.bytes || est.size != 16 + count * 0x2f0 ||
      w(est.bytes + 4) != count)
    return 0;
  const uintptr_t base = (uintptr_t)est.bytes + 16, at = (uintptr_t)row.bytes;
  if (at < base || at - base >= count * 0x2f0 || (at - base) % 0x2f0)
    return 0;
  return paired_hold_row(row.bytes, member, (unsigned)((at - base) / 0x2f0));
}

const uint8_t *gh_effect_r607_player_hold_record(const gh_actor_model *m, const gh_title_player_view *a)
{
  return m && m->work && m->work->room == 0x607 ? paired_hold_record(m, a) : NULL;
}
gh_effect_status gh_effect_create_r607_player_hold_0014fb48(gh_effect_create_call *c,
                                                            const gh_effect_create_request *r,
                                                            uint32_t scale, const gh_actor_model *m)
{
  if (!m || !m->work || m->work->room != 0x607)
    return GH_EFFECT_UNSUPPORTED;
  return gh_effect_create_paired_hold_0014fb48(c, r, scale, m);
}
