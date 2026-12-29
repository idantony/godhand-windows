#include "game_enemy_behavior.h"
#include "game_enemy_hit_reaction.h"
#include <string.h>
static uint32_t word(const uint8_t *p,size_t offset){uint32_t value;memcpy(&value,p+offset,4);return value;}
/* 2064FC..206740 indexes six independent switches by the live
 * dependency after texture exchange. The defaults apply only outside
 * the table. Decode a known arm of the corresponding switch, never
 * interpret an address as executable code. */
int gh_enemy_behavior_selectors(const gh_enemy_entry *e, uint8_t out[6])
{
  if (!e || !out || !e->b.work || !e->object.view.bytes || e->object.view.size < 0x16d8)
    return 0;
  const uint8_t *p = e->object.view.bytes;
  const unsigned dependency = word(p, 0x564);
  const unsigned action = word(p, 0x16d4) & 0x100000u;
  /* Slots in actor order. Missing values have no corresponding arm. */
  static const struct {
    uint32_t table;
    uint16_t first, count;
    uint32_t fallback, zero, one, two, three, conditional;
  } selectors[] = {
      {0x42eac0, 0x204, 0x7b, 0x206588, 0x2065a4, 0x206588, 0x2065ac, 0, 0x206590},
      {0x42e8c0, 0x202, 0x7d, 0x206528, 0x20654c, 0x206528, 0x206554, 0x206530, 0x206538},
      {0x42ecb0, 0x200, 0x7f, 0x206608, 0x206608, 0x2065e4, 0x206610, 0x2065ec, 0x2065f4},
      {0x42f0a0, 0x20f, 0x68, 0x2066bc, 0x2066c8, 0x2066bc, 0, 0, 0x2066a8},
      {0x42f240, 0x200, 0x61, 0x20670c, 0x20670c, 0x2066fc, 0x206704, 0, 0},
      {0x42eeb0, 0x204, 0x7b, 0x206648, 0, 0x206648, 0x20666c, 0, 0x206650},
  };
  uint8_t values[6];
  for (unsigned i = 0; i < sizeof(values); ++i) {
    const uint32_t arm =
        gh_enemy_switch_target(e->b.boot_elf, e->b.boot_elf_bytes, selectors[i].table, selectors[i].count,
                               dependency - selectors[i].first, selectors[i].fallback);
    if (!arm)
      return 0;
    if (arm == selectors[i].conditional)
      values[i] = action ? 0 : i == 3 ? 1 : 2;
    else if (arm == selectors[i].zero)
      values[i] = 0;
    else if (arm == selectors[i].one)
      values[i] = 1;
    else if (arm == selectors[i].two)
      values[i] = 2;
    else if (arm == selectors[i].three)
      values[i] = 3;
    else
      return 0;
  }
  /* The room override happens after all six stores and preserves +17BD. */
  if (dependency == 0x218 && (uint16_t)e->b.work->room == 1)
    memset(values, 0, 5);
  memcpy(out, values, sizeof(values));
  return 1;
}

/* 42F5B0 groups the original labels by rate, not by model or room.
 * In the two regular runs the labels are 16 bytes apart. 206A78 has
 * an extra instruction for 1.65. A fixed rate skips the rank product. */
static int attack_factor(uint32_t arm, uint32_t *rate, int *ranked)
{
  *ranked = 1;
  if (arm == 0x2067e0) {
    *rate = 0x3f800000;
    return 1;
  }
  if ((arm >= 0x2067d8 && arm <= 0x206a78 && (arm & 15) == 8) ||
      (arm >= 0x206a8c && arm <= 0x206bbc && (arm & 15) == 12)) {
    switch (arm) {
    case 0x206828:
    case 0x206838:
    case 0x206888:
    case 0x2068a8:
    case 0x2068b8:
    case 0x206918:
    case 0x206928:
    case 0x206938:
    case 0x206998:
    case 0x2069a8:
    case 0x206a18:
    case 0x206a28:
    case 0x206a38:
    case 0x206a48:
    case 0x206a58:
    case 0x206a8c:
    case 0x206abc:
    case 0x206b5c:
      *rate = 0x3fc00000;
      break;
    case 0x206848:
    case 0x206858:
    case 0x2068c8:
    case 0x2068d8:
    case 0x2068e8:
    case 0x2069b8:
    case 0x206acc:
    case 0x206aec:
    case 0x206b0c:
    case 0x206b2c:
      *rate = 0x40000000;
      break;
    case 0x206a78:
      *rate = 0x3fd33333;
      break;
    case 0x206adc:
    case 0x206afc:
      *rate = 0x40800000;
      break;
    case 0x206b1c:
      *rate = 0x40400000;
      break;
    case 0x206b4c:
      *rate = 0x3fa00000;
      break;
    default:
      *rate = 0x3f800000;
      break;
    }
    return 1;
  }
  *ranked = arm == 0x206c0c;
  switch (arm) {
  case 0x206bcc:
  case 0x206bec:
  case 0x206bfc:
  case 0x206c30:
  case 0x206c40:
  case 0x206c50:
  case 0x206c60:
    *rate = 0x3f800000;
    break;
  case 0x206bdc:
    *rate = 0x3fc00000;
    break;
  case 0x206c0c:
    *rate = 0x40200000;
    break;
  case 0x206c1c:
    *rate = 0x3f4ccccd;
    break;
  case 0x206c70:
    *rate = 0x3f99999a;
    break;
  case 0x206c84:
    *rate = 0x3fe66666;
    break;
  case 0x206c98:
    *rate = 0x40800000;
    break;
  case 0x206ca8:
    *rate = 0x40c00000;
    break;
  case 0x206cb8:
    *rate = 0;
    break;
  case 0x206cc0:
    *rate = 0x40000000;
    break;
  default:
    return 0;
  }
  return 1;
}

/* 206D8C. The ranked factors are positive normal binary32 values.
 * Keep the high 24 bits of the product without changing the host FPU. */
static uint32_t attack_product(uint32_t a, uint32_t b)
{
  const uint64_t product = (uint64_t)((a & 0x7fffffu) | 0x800000u) * ((b & 0x7fffffu) | 0x800000u);
  const unsigned carry = (unsigned)(product >> 47);
  return (((a >> 23) + (b >> 23) - 127u + carry) << 23) | ((uint32_t)(product >> (23 + carry)) & 0x7fffffu);
}

static int attack_power_rate(const gh_enemy_entry *e, uint32_t dependency, uint32_t *rate)
{
  const void *elf = e->b.boot_elf;
  const size_t bytes = e->b.boot_elf_bytes;
  const gh_boot_work *work = e->b.work;
  const unsigned room = (uint16_t)work->room;
  const uint8_t *p = e->object.view.bytes;
  const unsigned level = p[0x186b];
  const uint32_t target = gh_enemy_switch_target(elf, bytes, 0x42f5b0, 0x7f, dependency - 0x200u, 0x2067e0);
  int ranked;
  if (!attack_factor(target, rate, &ranked))
    return 0;
  if (ranked) {
    static const uint32_t factors[] = {0x3f99999a, 0x3fb33333, 0x3fcccccd, 0x3ff33333,
                                       0x40066666, 0x40133333, 0x40200000};
    const uint32_t rank = gh_enemy_switch_target(elf, bytes, 0x42f7b0, 8, level - 1u, 0x206d94);
    if (rank != 0x206d94) {
      const unsigned offset = rank - 0x206d04u;
      if (offset > 120 || offset % 20)
        return 0;
      *rate = attack_product(*rate, factors[offset / 20]);
    }
  }
  if (dependency == 0x256 && level == 8)
    *rate = 0x3fc00000;
  if (room == 0x801 || (dependency == 0x21f && (word(p, 0x16d4) & 0x100000u)))
    *rate = 0x3f800000;
  /* 747A3C and 747A50 are Work+59C and Work+5B0. */
  if (!(room >> 8)) {
    switch (gh_enemy_switch_target(elf, bytes, 0x42f7d0, 22, dependency - 0x250u, 0x206ec0)) {
    case 0x206e4c:
    case 0x206e60:
      *rate = 0x40133333;
      break;
    case 0x206e74:
      *rate = 0x40b66666;
      break;
    case 0x206e88:
      *rate = 0x3f99999a;
      break;
    case 0x206e9c:
      *rate = 0x3f8ccccd;
      break;
    case 0x206eb0:
      *rate = 0x3f800000;
      break;
    case 0x206ec0:
      break;
    default:
      return 0;
    }
    if (dependency == 0x250 && (work->flags59c & 0xc000u) && room == 0x45)
      *rate = 0x3f800000;
  }
  return 1;
}

gh_actor_motion_status gh_enemy_behavior_initialize_002064fc(gh_enemy_behavior *s, gh_enemy_timers *timers)
{
  if (!s || !timers || timers->stage != 2 || !timers->nodes || !timers->nodes->solids)
    return GH_ACTOR_MOTION_ARGUMENT;
  if (s->stage && s->timers != timers)
    return GH_ACTOR_MOTION_BUSY;
  gh_enemy_entry *e = timers->nodes->solids->shadow->pose->motion->hp->tail->entry;
  uint8_t *p = e->object.view.bytes;
  if (!p || e->object.view.size <= 0x186b || !e->b.work ||
      ((e->request.object_kind == 0x220 || e->request.dependency_kind == 0x220) &&
       !gh_enemy_entry_has_registered_transform_resource(e)))
    return GH_ACTOR_MOTION_ARGUMENT;
  if (!s->stage) {
    if (e->object.view.size < 0x17be || !gh_enemy_behavior_selectors(e, p + 0x17b8)) {
      s->frontier = 0x2064fc;
      return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    s->timers = timers;
    s->stage = 1;
  }
  if (s->stage == 1) {
    const unsigned room = (uint16_t)e->b.work->room;
    const uint32_t dependency = word(p, 0x564);
    const uint32_t keep = gh_enemy_switch_target(e->b.boot_elf, e->b.boot_elf_bytes, 0x42f3d0, 0x77,
                                                 dependency - 0x208u, 0x206778);
    if (keep != 0x206770 && keep != 0x206778) {
      s->frontier = 0x206744;
      return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    /* 274140 is idempotent. Either dispatch can request the same bit. */
    if (keep == 0x206770 || room - 0x803u <= 2u) {
      uint32_t pc = 0;
      if (gh_enemy_set_no_lost_00274140(&e->initialize.model.model, &pc)) {
        s->frontier = pc ? pc : 0x274140;
        return GH_ACTOR_MOTION_UNSUPPORTED;
      }
    }
    uint32_t rate;
    if (!attack_power_rate(e, dependency, &rate)) {
      s->frontier = 0x20679c;
      return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    memcpy(p + 0x76c, &rate, 4);
    s->stage = 2;
  }
  /* 20A skips theoriginalspecialboss Cockpitregistration switch. */
  s->frontier = 0x1fe218;
  e->frontier = s->frontier;
  return GH_ACTOR_MOTION_UNSUPPORTED;
}
