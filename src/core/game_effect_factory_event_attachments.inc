/* EV36 and EV37 use the event actor model, including the packed EM75.
 * Keep the four unparented 07 records separate from the part-bound nodes.
 * The mounted EST supplies all emitter and particle parameters. */
static int factory_event_attachment(gh_effect_view row, const gh_title_player_view *actor,
                                    const gh_title_player_view *selector, int part)
{
  if (!row.bytes || row.size != 0x2f0 || !actor || !actor->bytes || actor->size < 0x300 ||
      (selector && (!part || selector != actor)) || actor->original_vtable214 != 0x44b528u ||
      w(actor->bytes + 0x214) != 0x44b528u)
    return 0;
  const uint8_t *r = row.bytes;
  const unsigned kind = w(actor->bytes + 0x2fc) >> 16;
  if ((kind != 0x275 && kind != 0x65e) || w(r + 0x2a0) != (kind << 16) || r[0x136] ||
      (part ? r[0xbe] >= 128 : r[0xbe] != 255))
    return 0;
  static const struct {
    uint16_t kind;
    uint8_t part, type;
    uint32_t hash;
  } rows[] = {
      {0x275, 0, 0, 0x059334ebu},   {0x275, 0, 0, 0x0fc464b8u},   {0x275, 0, 0, 0x11b115ddu},
      {0x275, 0, 0, 0x139e6aefu},   {0x275, 0, 0, 0x2068d558u},   {0x275, 0, 0, 0x291239e2u},
      {0x275, 0, 0, 0x2a19888fu},   {0x275, 0, 0, 0x31140f5au},   {0x275, 0, 0, 0x3258deb3u},
      {0x275, 0, 0, 0x34ec38a7u},   {0x275, 0, 0, 0x4f811fa9u},   {0x275, 0, 0, 0x5b9d83ddu},
      {0x275, 0, 0, 0x5ec10687u},   {0x275, 0, 0, 0x5f0c20c2u},   {0x275, 0, 0, 0x5fc585f2u},
      {0x275, 0, 0, 0x6324e49eu},   {0x275, 0, 0, 0x77ff44abu},   {0x275, 0, 0, 0x78917ec6u},
      {0x275, 0, 0, 0x872c21a1u},   {0x275, 0, 0, 0x8817b14eu},   {0x275, 0, 0, 0xaa049e13u},
      {0x275, 0, 0, 0xc6851ee1u},   {0x275, 0, 0, 0xc6ed8637u},   {0x275, 0, 0, 0xd4e058c8u},
      {0x275, 0, 0, 0xdca42b24u},   {0x275, 0, 0, 0xe3027084u},   {0x275, 0, 0, 0xecf77b0au},
      {0x275, 0, 0, 0xf259a332u},   {0x275, 0, 7, 0x0640cc08u},   {0x275, 0, 7, 0x0b4624d5u},
      {0x275, 0, 7, 0x0b5c6ca8u},   {0x275, 0, 7, 0x0ccfb5beu},   {0x275, 0, 7, 0x633dd1e5u},
      {0x275, 0, 7, 0xc299e476u},   {0x275, 0, 7, 0xc2de486au},   {0x275, 1, 0, 0x0eedadf5u},
      {0x275, 1, 0, 0x0fe7c526u},   {0x275, 1, 0, 0x26a595a7u},   {0x275, 1, 0, 0x5a866a75u},
      {0x275, 1, 0, 0x60f8ba57u},   {0x275, 1, 0, 0xdda5fa4fu},   {0x275, 1, 0, 0xe887bfd9u},
      {0x275, 1, 0, 0xeb5a4866u},   {0x275, 3, 0, 0x6499ffcfu},   {0x275, 3, 0, 0xfeac70bbu},
      {0x275, 4, 0, 0x12fcbcb8u},   {0x275, 4, 0, 0x1f8cf5cfu},   {0x275, 4, 0, 0x20c935ceu},
      {0x275, 4, 0, 0x25690225u},   {0x275, 4, 0, 0x618eb250u},   {0x275, 4, 0, 0x635ed9c6u},
      {0x275, 4, 0, 0xdb3cc3cbu},   {0x275, 4, 0, 0xe7d2c96eu},   {0x275, 4, 9, 0x58d723d9u},
      {0x275, 4, 9, 0x928e549cu},   {0x275, 9, 0, 0x3c0198c2u},   {0x275, 9, 0, 0x4a4f34adu},
      {0x275, 9, 0, 0x6dbd8c70u},   {0x275, 9, 0, 0x98f87a1fu},   {0x275, 10, 0, 0xf1224784u},
      {0x275, 15, 0, 0xbbf01703u},  {0x275, 19, 0, 0xbba2f9c9u},  {0x275, 19, 0, 0xbd3b7b09u},
      {0x275, 255, 7, 0x522ac0f2u}, {0x275, 255, 7, 0x94eb0b53u}, {0x65e, 0, 0, 0x1056d95fu},
      {0x65e, 0, 0, 0x2703e75cu},   {0x65e, 0, 0, 0x2ead6a64u},   {0x65e, 0, 0, 0x3355dbddu},
      {0x65e, 0, 0, 0x61cea06fu},   {0x65e, 0, 0, 0x699a9356u},   {0x65e, 0, 0, 0x7dd8b33au},
      {0x65e, 0, 0, 0x82926214u},   {0x65e, 0, 0, 0x87a0871fu},   {0x65e, 0, 0, 0xa5463353u},
      {0x65e, 0, 0, 0xc184c8c7u},   {0x65e, 0, 0, 0xc22f6bc7u},   {0x65e, 0, 0, 0xc58bf336u},
      {0x65e, 0, 0, 0xcbd461f7u},   {0x65e, 0, 0, 0xd53fa8b6u},   {0x65e, 0, 0, 0xd785d3beu},
      {0x65e, 0, 0, 0xebf2e367u},   {0x65e, 0, 0, 0xf0595b16u},   {0x65e, 0, 7, 0x4b8ac0feu},
      {0x65e, 0, 9, 0xb5c37ca2u},   {0x65e, 0, 9, 0xc3887b5fu},
  };
  uint32_t h = 2166136261u;
  for (unsigned j = 0; j < 0x2f0; ++j)
    h = (h ^ r[j]) * 16777619u;
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
    if (rows[i].kind == kind && rows[i].part == r[0xbe] && rows[i].type == r[0x133] && rows[i].hash == h)
      return 1;
  return 0;
}
