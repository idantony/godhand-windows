#include "game_effect_r704_attack.h"
static int r704_knockdown_birth(const gh_actor_model *m, const gh_title_player_view *a)
{
  if (!gh_enemy_r704_model(m) || !a || a != &m->enemy_entry->object.view || !m->motion_owner)
    return 0;
  const uint8_t *p = a->bytes, *r = m->enemy_entry->resource.bytes;
  const gh_actor_motion *c = m->motion_owner;
  return w(p + 0x2f4) == 0x701 && !h(p + 0x54a) && w(p + 0x17ac) > 0 && w(p + 0x17ac) <= 12 &&
         w(p + 0x17b4) == 12 && (w(p + 0x16d4) & 0x20000000u) && !p[0x17c3] && c->bound && c->complete &&
         c->sequence_valid && !c->flags && c->blend_frames == 5 && c->motion.offset == w(r + 0x3818) &&
         c->sequence_offset == w(r + 0x381c) &&
         gh_actor_motion_matches_enemy_call(m->enemy_entry, c, 0, 1, 0);
}

static unsigned r704_fx_count(unsigned member)
{
  if(member==1||member==5||member==0x22)return 7;
  if(member==0x2b)return 3;
  if(member==0x1e)return 25;
  if (member == 0x6)
    return 8;
  if (member == 0x7)
    return 8;
  if (member == 0x8)
    return 4;
  if (member == 0xa)
    return 30;
  if (member == 0xb)
    return 30;
  if (member == 0x20)
    return 10;
  if (member == 0x24)
    return 14;
  if (member == 0x25)
    return 14;
  return member == 0x11   ? 14
         : member == 0x12 ? 18
         : member == 0x14 ? 7
         : member == 0x18 ? 31
         : member == 0x19 ? 3
         : member == 0x1a ? 5
         : member == 0x1c ? 13
         : (member == 0x26 || member == 0x27) ? 14
                          : 0;
}
static int r704_fx_row(const gh_game_effects *e, unsigned member, gh_effect_view row)
{
  const unsigned n = r704_fx_count(member);
  gh_effect_view est;
  if (!n || !row.bytes || row.size != 0x2f0 || lookup_est(e, 0xbd, member, &est) || !est.bytes ||
      est.size != 16 + n * 0x2f0u || w(est.bytes + 4) != n)
    return 0;
  unsigned index = 0;
  while (index < n && row.bytes != est.bytes + 16 + index * 0x2f0u)
    index++;
  if (index == n)
    return 0;
  uint64_t h = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < 0x2f0; i++) {
    h ^= row.bytes[i];
    h *= UINT64_C(1099511628211);
  }
  static const uint64_t rows2b[]={UINT64_C(0xC1A716D6A53A5DDF),UINT64_C(0xD044347CBEA1B72F),UINT64_C(0xB19C85CF950DDF17)};
  static const uint64_t rows01[] = {UINT64_C(0x6BEED85BCC8E9009), UINT64_C(0xE28CD6F0D8BAD892),
                                    UINT64_C(0xCBEE5834F366710C), UINT64_C(0x967524BAC2A54677),
                                    UINT64_C(0xB3DD140CBA222D60), UINT64_C(0xC733E16F766C1692),
                                    UINT64_C(0xA277479E2282D8D2)};
  static const uint64_t rows05[] = {UINT64_C(0x97674B85914C4D99), UINT64_C(0x5CA6971E8B875472),
                                    UINT64_C(0x413BB085C2F412B4), UINT64_C(0x5C9D511303B34BD1),
                                    UINT64_C(0x81370F9027A9C85F), UINT64_C(0xDCD6645C56C25AC2),
                                    UINT64_C(0xB9F37B69C95B3152)};
  static const uint64_t rows22[] = {UINT64_C(0x78B5B2A95017578A), UINT64_C(0x20C3376A7E022075),
                                    UINT64_C(0xFB76F1E585A05CCC), UINT64_C(0xFEDCE28EDD78E631),
                                    UINT64_C(0xAE807D0D41A015F6), UINT64_C(0x5568E5DE5A2FE407),
                                    UINT64_C(0xA0612412B59FBEF8)};
  static const uint64_t rows06[] = {UINT64_C(0xd98cd7e0a08d23d4), UINT64_C(0xdd2a68eb0989f712),
                                    UINT64_C(0xc99ab6a7eaf2cc65), UINT64_C(0xc9326fb83f52e960),
                                    UINT64_C(0xc7526831e266b942), UINT64_C(0xdeaed67d6e1f9552),
                                    UINT64_C(0x8a2f1b7c27760546), UINT64_C(0x9bb84ac707c1f629)};
  static const uint64_t rows07[] = {UINT64_C(0x1a5d034776d3501e), UINT64_C(0x89a3ca6ef53509e0),
                                    UINT64_C(0x281328979ab3e5af), UINT64_C(0x6d7594a451984fda),
                                    UINT64_C(0xc6dfbc65899843a4), UINT64_C(0x95b0461dda7cdc48),
                                    UINT64_C(0xfbe2ebba8a38e0d8), UINT64_C(0x784e3ee87419c6bf)};
  static const uint64_t rows08[] = {UINT64_C(0x8d38a2d29ef3daf6), UINT64_C(0x18244351b7af9637),
                                    UINT64_C(0x2bb1e75bc58940e0), UINT64_C(0x16e06281450be128)};
  static const uint64_t rows0a[] = {
      UINT64_C(0xd98cd7e0a08d23d4), UINT64_C(0xdd2a68eb0989f712), UINT64_C(0xc99ab6a7eaf2cc65),
      UINT64_C(0xc9326fb83f52e960), UINT64_C(0xc7526831e266b942), UINT64_C(0xdeaed67d6e1f9552),
      UINT64_C(0x8a2f1b7c27760546), UINT64_C(0x9bb84ac707c1f629), UINT64_C(0xbf4a71b27f6a10d3),
      UINT64_C(0xc1431fa082be7ee5), UINT64_C(0x371a599519b95512), UINT64_C(0xa86a1d4d65a977d7),
      UINT64_C(0xa8e3cf814374a6ed), UINT64_C(0xdbd83102f90289ad), UINT64_C(0xc838ad7a02eb3189),
      UINT64_C(0x1fd982286bf34982), UINT64_C(0x24213065e5662ca2), UINT64_C(0x40b3336fd74f529f),
      UINT64_C(0xc46fc1b8cbfdb427), UINT64_C(0x7526914a0c865ec1), UINT64_C(0x990042839f54f238),
      UINT64_C(0xdb7055276a845458), UINT64_C(0x57005e430933d1c3), UINT64_C(0xafe067dc0dc0423c),
      UINT64_C(0x1e5808a407a6ccaf), UINT64_C(0x1c5f063f38ded72f), UINT64_C(0xdc45c05767e16d64),
      UINT64_C(0xfdba0b3260b557e9), UINT64_C(0xb23c862a413cfe53), UINT64_C(0x7e97f3f301cb23d0)};
  static const uint64_t rows0b[] = {
      UINT64_C(0x61fd04473c38f360), UINT64_C(0x806cd96760249eb2), UINT64_C(0x6c10dc3715589245),
      UINT64_C(0x3a77e3762c558930), UINT64_C(0x1a3e96d05e5ff732), UINT64_C(0xfb22456a6c7db942),
      UINT64_C(0x6e963033b7cfc776), UINT64_C(0x7135df3e161d5ed9), UINT64_C(0xff063fa67a418ded),
      UINT64_C(0x2f3181ea35e07e1f), UINT64_C(0x014edc19db9cfac0), UINT64_C(0xe4c2d5470d1d3805),
      UINT64_C(0x19d7b2046189b783), UINT64_C(0x3ba98244e613f5b7), UINT64_C(0xd1f9ea1f5e020f47),
      UINT64_C(0xc15ce7f02fc0d5cc), UINT64_C(0xa2e3e7e3618df52c), UINT64_C(0xfa74f9d4394968d1),
      UINT64_C(0x83f47bd9a04e31b9), UINT64_C(0x4946812bf488ca3b), UINT64_C(0x979737a01f013802),
      UINT64_C(0xccef83397325a0c8), UINT64_C(0x3917a86e4c553493), UINT64_C(0x3668ad301e22968c),
      UINT64_C(0xec4893de6f81685f), UINT64_C(0x1d485f50cc5e4d11), UINT64_C(0x66af6699d0017792),
      UINT64_C(0x051d6ab33eef3bcb), UINT64_C(0x36108546b2ae8b09), UINT64_C(0xde7b657bffd67966)};
  static const uint64_t rows20[] = {UINT64_C(0x7769d98f23bd045c), UINT64_C(0xdfcf956f2637ebc4),
                                    UINT64_C(0x65473cb74c269dd5), UINT64_C(0x9da4b402a8d91a6d),
                                    UINT64_C(0x3b69decd09e47417), UINT64_C(0xbdc1fdf2d37efb63),
                                    UINT64_C(0xb530fa19384aaa39), UINT64_C(0x9fb2fe8e798806c8),
                                    UINT64_C(0x73a1de29f87ce436), UINT64_C(0x445b439c1c12e3b8)};
  static const uint64_t rows24[] = {
      UINT64_C(0x0744e312a8788428), UINT64_C(0x6e8c6cca8beba67d), UINT64_C(0x593adf1a48ebd7a3),
      UINT64_C(0x330a65e8f90c2dc9), UINT64_C(0x497305d1e2e977fb), UINT64_C(0x91c71d375aa35eef),
      UINT64_C(0xe93367ac639877f6), UINT64_C(0x785898bdc5003735), UINT64_C(0x09ac6265b951cc3a),
      UINT64_C(0x1086f18a855b1c4e), UINT64_C(0x7d1e4c738e17e85a), UINT64_C(0x39a2da40e6177834),
      UINT64_C(0x861b62a358c4ca4b), UINT64_C(0x573e79a1a876f273)};
  static const uint64_t rows25[] = {
      UINT64_C(0xe840f24ca4200166), UINT64_C(0xf4502d5ca2d2032d), UINT64_C(0xe578c78d13aec5a5),
      UINT64_C(0xb8bf98dac3216256), UINT64_C(0x691176ca1029d929), UINT64_C(0x9d29e95f7e415705),
      UINT64_C(0xe8f6a43f3806d63c), UINT64_C(0x1c64f7979bac584b), UINT64_C(0xd1f7555c9a0505f0),
      UINT64_C(0xbb33f5f807c5784c), UINT64_C(0xcd7a345ece778e94), UINT64_C(0xac38c38e96c83c96),
      UINT64_C(0xadefa44e59a3002d), UINT64_C(0xa48b9a0098650f01)};
  static const uint64_t rows11[] = {
      UINT64_C(0x1aa5398e151e4f21), UINT64_C(0x2bfe5b9402049598), UINT64_C(0xb7c1a2e79ce8752c),
      UINT64_C(0x2de729842a467621), UINT64_C(0x0e7332fd10c10076), UINT64_C(0xb081819ea49d6787),
      UINT64_C(0x8e2130b471a74703), UINT64_C(0x38d45067466a3033), UINT64_C(0xeda284b235bc3463),
      UINT64_C(0x2e655091b096c606), UINT64_C(0xf93124ca63da08f0), UINT64_C(0x339df47d89704efc),
      UINT64_C(0x728deeff69bd5005), UINT64_C(0x476db44c57b13c1d)};
  static const uint64_t rows12[] = {
      UINT64_C(0xebe71e7168def47b), UINT64_C(0x242b5c11eaed3ddd), UINT64_C(0x289713227a4e6294),
      UINT64_C(0x4e8ef493a944df6d), UINT64_C(0xda1bfb34634d4b1c), UINT64_C(0x3715b6656c99847e),
      UINT64_C(0x5dcf304223935d3c), UINT64_C(0x202e93be2b8c396c), UINT64_C(0x2dbcc7dbe2287226),
      UINT64_C(0x4435d94ff26ab006), UINT64_C(0x273a2012460b4436), UINT64_C(0x388c258a2f424e83),
      UINT64_C(0x95953e7eead083fd), UINT64_C(0x2f71fc9b4408527b), UINT64_C(0x35aecb3031c2a04a),
      UINT64_C(0x6daae76a93d5a6f7), UINT64_C(0xcb934ac6723be19c), UINT64_C(0x9cdd9c462f15a151)};
  static const uint64_t rows14[] = {UINT64_C(0xaa5bdbddab6d7dfc), UINT64_C(0xdbbc0aaea39d8acb),
                                    UINT64_C(0x54ad1278c426a1f2), UINT64_C(0xe4f3568208f7c65b),
                                    UINT64_C(0xa6a0da7ade13036d), UINT64_C(0x6f5d72a6e4a6a8af),
                                    UINT64_C(0x193668cd6d5b6f39)};
  static const uint64_t rows18[] = {
      UINT64_C(0x22b311d11caa99ab), UINT64_C(0x8cc7a24e36d9ad8e), UINT64_C(0x1b6e6e10ddc047b5),
      UINT64_C(0xf740d7adcb43e949), UINT64_C(0x4dc63536cbcf6391), UINT64_C(0xf16d9b1418eebb76),
      UINT64_C(0x882f0ada3556d1ff), UINT64_C(0x74d1807a84fea6fb), UINT64_C(0x32b6774b5acac63a),
      UINT64_C(0x02852a6b09c53fed), UINT64_C(0x4d68deaea59c62c3), UINT64_C(0xfb1558b15ed81201),
      UINT64_C(0x63da2f35bee42109), UINT64_C(0x3940583298e2577e), UINT64_C(0x243eedfa7dd944df),
      UINT64_C(0xefa069321f8083be), UINT64_C(0xb8729c9fc63825c7), UINT64_C(0x4d8eab642feb345b),
      UINT64_C(0x8d93db49a280aafc), UINT64_C(0x50a3a1449bf22fe3), UINT64_C(0x317ba8af537a5d7f),
      UINT64_C(0x20a2ba12698d9de6), UINT64_C(0x24b79a9c3fb0ed30), UINT64_C(0xe9480fed3ce3ac1d),
      UINT64_C(0x3b9a2946604c69b2), UINT64_C(0xb1e07bc59cd2e4cd), UINT64_C(0x873807228290d0fa),
      UINT64_C(0x740cc9b014f68963), UINT64_C(0x3aaddbb924817464), UINT64_C(0x59069d2d4c22ae31),
      UINT64_C(0xe200ab3420765721)};
  static const uint64_t rows1a[] = {UINT64_C(0xef05f345896fb925), UINT64_C(0x03fc0b0f102d725c),
                                    UINT64_C(0x227137592eab40ed), UINT64_C(0xbeabdee81833b86d),
                                    UINT64_C(0x3a4a1076e39400be)};
  static const uint64_t rows26[] = {
      UINT64_C(0x83911132e5b9aa10), UINT64_C(0x1467ab024bb260d1), UINT64_C(0xb273809b4482a0bd),
      UINT64_C(0x40dd14cb7086c70b), UINT64_C(0x111fde3464a6a89a), UINT64_C(0x4c2d598e7c7fa449),
      UINT64_C(0xe603f80a156804ae), UINT64_C(0xa21d1d8313624f85), UINT64_C(0x55133b6b0ab3ef73),
      UINT64_C(0x15a763c3680f9179), UINT64_C(0x3fd984d92fd99a6a), UINT64_C(0xb1d4faa6581052e3),
      UINT64_C(0x38c730dcf4f61771), UINT64_C(0x7cbfe652c9e37c64)};
  static const uint64_t rows27[] = {
      UINT64_C(0x6832bbf29338bba4), UINT64_C(0xb9e60487a63e6061), UINT64_C(0x29b00f9aab838981),
      UINT64_C(0x757b467136d457bb), UINT64_C(0xb9ed443eacccc7de), UINT64_C(0xf332d44c6d9c0d15),
      UINT64_C(0x746cd7f706c6384a), UINT64_C(0x330a8594dc68d099), UINT64_C(0x9d1b85f9245ed8e3),
      UINT64_C(0x8952a9ca35280f4d), UINT64_C(0xdca91ef33141b116), UINT64_C(0xeb182d5974ba7e97),
      UINT64_C(0xae6fb5e368310115), UINT64_C(0x128b8f328aa5b4f0)};
  static const uint64_t rows19[] = {UINT64_C(0xb55b944246b9f79b), UINT64_C(0x025937b4db47ff1a),
                                    UINT64_C(0x7d38c55e79c26a56)};
  static const uint64_t rows1c[] = {
      UINT64_C(0xf9c5297b39e7af6f), UINT64_C(0xa4b1860823138eb9), UINT64_C(0x944b46d9e26b307f),
      UINT64_C(0xa48e1c002fccb3e7), UINT64_C(0x3f1c4fc0620c2bf9), UINT64_C(0xfa1f5caca7148d50),
      UINT64_C(0x73d550c6e5200d17), UINT64_C(0x7aa3de9f9e80b535), UINT64_C(0x02cdb507895472e3),
      UINT64_C(0xb6857fa0b4af7d23), UINT64_C(0x346b7d714874068d), UINT64_C(0xadace62bf7717ff6),
      UINT64_C(0xcb57f0bd4d1471a9)};
  static const uint64_t rows1e[] = {
      UINT64_C(0xf31ddd07ae8e6827), UINT64_C(0xf617f43879115b58), UINT64_C(0x0765d7d61d123b12),
      UINT64_C(0x20e34e2d25bd8a60), UINT64_C(0x1a5be7c6d081eff5), UINT64_C(0x2e643c4dd1793c6a),
      UINT64_C(0x3ebd3dabfcd8e654), UINT64_C(0x0b2462bd5b5f5376), UINT64_C(0xd1adbc994b8b721c),
      UINT64_C(0x5c2a75b0ded8dad3), UINT64_C(0xc732046fb6419ba9), UINT64_C(0x4d5b1547705f7d24),
      UINT64_C(0x4da482cc106b4506), UINT64_C(0xf11dd4fd24aebf6c), UINT64_C(0x2e9c4375d72aef14),
      UINT64_C(0x2bc25bf4dd9a7a00), UINT64_C(0xac94c81bf8c5ef10), UINT64_C(0xfa4e89e82287306a),
      UINT64_C(0xe78f4d5d597f7a78), UINT64_C(0x2e7542b4e2bb07d4), UINT64_C(0xd3093eacda3858b9),
      UINT64_C(0x332215b98304fdc0), UINT64_C(0xf596a65a544c469a), UINT64_C(0xc0bb0f89fb143b28),
      UINT64_C(0xdd30b1690289cb40)};
  if (member == 0x1e)
    return h == rows1e[index];
  return h == (member == 1      ? rows01
               : member == 5    ? rows05
               : member == 0x22 ? rows22
               : member == 0x2b ? rows2b
               : member == 0x6  ? rows06
               : member == 0x7  ? rows07
               : member == 0x8  ? rows08
               : member == 0xa  ? rows0a
               : member == 0xb  ? rows0b
               : member == 0x20 ? rows20
               : member == 0x24 ? rows24
               : member == 0x25 ? rows25
               : member == 0x11 ? rows11
               : member == 0x12 ? rows12
               : member == 0x14 ? rows14
               : member == 0x18 ? rows18
               : member == 0x1a ? rows1a
               : member == 0x1c ? rows1c
               : member == 0x26 ? rows26
               : member == 0x27 ? rows27
                                : rows19)[index];
}
gh_effect_status gh_effect_create_r704_attack(gh_effect_create_call *c, const gh_effect_create_request *q,
                                              const gh_actor_model *m)
{
  if (!gh_enemy_r704_effect_source(m, c, q))
    return GH_EFFECT_UNSUPPORTED;
  gh_effect_status status = gh_effect_create_begin(c, q);
  if (!status) {
    c->configuration_model = m;
    c->configuration_nested_scale = w(m->root.bytes + 0x114);
    if (!q->mode && (m->root.bytes[0x434] & 2))
      c->configuration_nested_flags = 0x80;
  }
  return status;
}
static int r704_fx_request(const gh_effect_create_call *c, const gh_effect_create_bindings *b)
{
  return c && b && b->model && b->work == b->model->work && c->configuration_model == b->model &&
         c->configuration_nested_scale == w(b->model->root.bytes + 0x114) && !c->attachment_selector &&
         !c->configuration_sequence_part_plus_one && !c->configuration_positioned &&
         gh_enemy_r704_effect_source(b->model, c, &c->request);
}
static int r704_fx_owner(const burst_owner *o, const gh_object_source_witness *source,
                         const gh_actor_model *m, const gh_title_player_view *a)
{
  if (!o || !m || !a || !source || !source->owner || !o->pools || !o->entry || !o->handle)
    return 0;
  void *object = NULL;
  if (gh_room_object_lookup(o->pools, o->handle, GH_ROOM_OBJECT_ENEMY, o->entry, &object) ||
      object != &o->entry->object)
    return 0;
  const gh_enemy_entry *e = o->entry;
  /* Existing emitters/children retain their captured source across290770.
   * The manager link is gone, but30F8B0 has not destroyed this same
   *registered handle/model/DAT. Birth still uses active r704_fx_request. */
  const int native =
      gh_enemy_r704_model(m) ||
      (m->work && m->work == e->b.work && gh_enemy_r704_is_265_entry(&e->request, m->work->room) &&
       m == &e->initialize.model.model && e->resource.kind == 0x265 && e->resource.file_extent_known &&
       e->resource.file_extent == 2102208u && gh_enemy_entry_model_has_marked_resource(m));
  return native && m->enemy_entry == e && m->pools == o->pools && e->b.pools == o->pools &&
         e->handle == o->handle && a == &e->object.view && m->root.bytes == a->bytes &&
         source->owner == e->resource.source.owner &&
         source->owner_identity == e->resource.source.owner_identity &&
         source->generation == e->resource.source.generation && source->bytes == e->resource.bytes &&
         !gh_game_objects_validate_source(source->owner, source, e->resource.bytes,
                                          e->resource.file_extent);
}
static int r704_fx_emitter(const gh_game_effects *e, const gh_effect_emitter_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->payload || v->payload_size != 0x260 ||
      !v->initialized || v->creator != e || v->creator_identity != e->native->identity)
    return 0;
  const uintptr_t at = (uintptr_t)v->payload, base = (uintptr_t)e->native->emitters;
  if (at < base || at - base >= 256u * 0x260u || (at - base) % 0x260u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x260u);
  const emitter_metadata *m = e->native->slots + slot;
  if (!m->associated || !m->initialized || m->quiesced || m->serial != v->serial || !m->record ||
      m->record != v->record.bytes || v->record.size != 0x2f0)
    return 0;
  const uint32_t tag = w(v->payload + 0x18c);
  if ((tag & 65535u) != 0xbd || !r704_fx_count(tag >> 16))
    return 0;
  const int world = tag == 0x001100bdu && w(v->payload + 0x110) == UINT32_MAX && !v->actor &&
                    !v->selector && v->record.bytes[0x136] == 1;
  if (m->actor != v->actor || m->selector != v->selector ||
      v->actor != v->selector || m->model != v->model ||
      !r704_fx_owner(&m->r203_owner, &m->source, m->provider_model,
                     world && m->r203_owner.entry ? &m->r203_owner.entry->object.view : v->actor) ||
      !r704_fx_row(e, tag >> 16, v->record) ||
      (!world && w(v->payload + 0x110) != ((tag >> 16) == 0x19 ? 1u : 0u)) ||
      (world && w(v->payload + 0x1e8)) || (!world && (w(v->payload + 0x1e8) & ~0x82u)) ||
      v->payload[0x1ec] != 255)
    return 0;
  if (v->record.bytes[0xbe] >= 254) {
    if (v->model || v->part)
      return 0;
  } else {
    const gh_actor_part *part = NULL;
    if (m->provider_model != v->model || m->part_index != v->record.bytes[0xbe] || !v->part ||
        gh_actor_model_part_at(v->model, m->part_index, &part) ||
        part != v->part || m->part_handle != part->handle)
      return 0;
  }
  return !!(w(e->native->emitters + 0x26000 + (slot >> 5) * 4) & (0x80000000u >> (slot & 31)));
}
int gh_effect_r704_split_class2_emitter_bound(const gh_game_effects *e, const gh_effect_emitter_view *v)
{
  if (!v || !v->payload || !v->record.bytes || v->record.bytes[0x133] != 0x1a ||
      v->record.bytes[0x128] != 2 || v->record.bytes[0xbe] || v->record.bytes[0x136])
    return 0;
  const uint32_t tag = w(v->payload + 0x18c);
  /* BD1A row1 is the same original304DB0 radial class: six children,
   * interval2, part0, radius1. Its complete row hash was captured at birth. */
  return (tag == 0x001800bdu || tag == 0x001900bdu || tag == 0x001a00bdu) && r704_fx_emitter(e, v);
}
static int r704_fx_esp(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->payload || v->payload_size != 0x400 ||
      v->creator_identity != e->native->identity)
    return 0;
  const uintptr_t at = (uintptr_t)v->payload, base = (uintptr_t)e->native->esp;
  if (at < base || at - base >= 1024u * 0x400u || (at - base) % 0x400u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x400u);
  const esp_metadata *m = e->native->esps + slot;
  const uint32_t tag = m->object_profile;
  if ((tag & 65535u) != 0xbd || !r704_fx_count(tag >> 16))
    return 0;
  const int world = tag == 0x001100bdu && w(v->payload + 0x10c) == UINT32_MAX && !v->actor &&
                    !v->selector && v->record.bytes[0x136] == 1;
  return m->associated && !m->quiesced && m->serial == v->serial && m->type == v->type &&
         m->type == v->record.bytes[0x133] && m->actor == v->actor && m->selector == v->selector &&
         v->actor == v->selector && m->record.bytes == v->record.bytes &&
         r704_fx_owner(&m->r203_owner, &m->source, m->heat_model,
                       world && m->r203_owner.entry ? &m->r203_owner.entry->object.view : v->actor) &&
         r704_fx_row(e, tag >> 16, v->record) &&
         (!m->initialized ||
          (w(v->payload + 0x23a) == tag && w(v->payload + 0x10c) == (world                 ? UINT32_MAX
                                                                     : (tag >> 16) == 0x19 ? 1u
                                                                                           : 0u))) &&
         (w(e->native->esp + 0x100000 + (slot >> 5) * 4) & (0x80000000u >> (slot & 31)));
}
int gh_effect_r704_native_emitter_is_bound(const gh_game_effects *e, const gh_effect_emitter_view *v)
{
  return r704_fx_emitter(e, v);
}
int gh_effect_r704_native_esp_is_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  return r704_fx_esp(e, v);
}
int gh_effect_r704_actor_root_emitter_bound(const gh_game_effects*e,const gh_effect_emitter_view*v)
{return v&&v->record.bytes&&v->record.bytes[0xbe]==254&&v->payload&&
 r704_fx_emitter(e,v);}
int gh_effect_r704_esp10_nested_emitter_bound(const gh_game_effects *e, const gh_effect_emitter_view *v)
{
  return v && v->payload && w(v->payload + 0x18c) == 0x001100bdu && w(v->payload + 0x110) == UINT32_MAX &&
         !v->actor && !v->selector && !v->model && !v->part && v->record.bytes &&
         v->record.bytes[0x136] == 1 && r704_fx_emitter(e, v);
}
int gh_effect_r704_esp10_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  return v && v->type == 0x10 && v->initialized && v->payload && w(v->payload + 0x23a) == 0x001100bdu &&
         r704_fx_esp(e, v);
}
static int r704_nested_request(const gh_effect_create_call *c, const gh_effect_create_bindings *b)
{
  if (!c || !b || !c->configuration_esp10_parent || c->configuration_esp10_parent != b->storage.effects ||
      !gh_enemy_r704_model(c->configuration_model) || c->configuration_model->work != b->work ||
      !c->configuration_esp10 || !c->configuration_positioned || c->configuration_nested_group != 1 ||
      c->configuration_nested_flags || c->request.bank != 0xbd || c->request.index != 0x11 ||
      c->request.actor || c->request.mode != -1 || c->request.selector != -1)
    return 0;
  gh_effect_esp_view parent;
  return !gh_effect_create_esp_at(c->configuration_esp10_parent, c->configuration_esp10_parent_slot,
                                  &parent) &&
         parent.serial == c->configuration_esp10_parent_serial &&
         gh_effect_r704_esp10_bound(c->configuration_esp10_parent, &parent) &&
         parent.actor == &c->configuration_model->enemy_entry->object.view;
}
gh_effect_status gh_effect_create_r704_esp10_nested(gh_effect_create_call *c, gh_game_effects *e,
                                                    unsigned slot, uint32_t serial, const float position[3],
                                                    const float rotation[3], const float color[4],
                                                    float scale)
{
  gh_effect_esp_view parent;
  if (!c || !e || gh_effect_create_esp_at(e, slot, &parent) || parent.serial != serial ||
      !gh_effect_r704_esp10_bound(e, &parent) || w(parent.payload + 0x104) ||
      w(parent.payload + 0x2b0) != UINT32_MAX || w(parent.payload + 0x2b4) != 1 ||
      w(parent.payload + 0x2b8) || h(parent.payload + 0x2bc) || parent.payload[0x2be] ||
      parent.payload[0x2bf] || parent.payload[0x2c0] || !position || !rotation || !color ||
      !isfinite(scale))
    return GH_EFFECT_UNSUPPORTED;
  for (unsigned i = 0; i < 3; i++)
    if (!isfinite(position[i]) || !isfinite(rotation[i]))
      return GH_EFFECT_ARGUMENT;
  for (unsigned i = 0; i < 4; i++)
    if (!isfinite(color[i]))
      return GH_EFFECT_ARGUMENT;
  uint32_t bits[3];
  memcpy(bits, position, 12);
  gh_effect_status status = positioned_begin(c, 0xbd, 0x11, bits, 0);
  if (status)
    return status;
  const esp_metadata *owner = e->native->esps + slot;
  c->configuration_model = owner->heat_model;
  c->configuration_esp10 = 1;
  c->configuration_nested_group = 1;
  c->configuration_esp10_parent = e;
  c->configuration_esp10_parent_slot = slot;
  c->configuration_esp10_parent_serial = serial;
  memcpy(&c->configuration_nested_scale, &scale, 4);
  memcpy(c->configuration_esp10_rotation, rotation, 12);
  memcpy(c->configuration_esp10_color, color, 16);
  return GH_EFFECT_OK;
}
