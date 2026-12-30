#ifndef GH_GAME_ENEMY_RECOVERY_ROWS_H
#define GH_GAME_ENEMY_RECOVERY_ROWS_H
#include <stdint.h>
#include <string.h>
#include <math.h>

/* 257D34's preliminary unarmed get-up row. Special dispatches may
 * replace this row before binding; an active C1 never reselects it. */
static inline unsigned gh_enemy_ordinary_rise_row(unsigned sequence_flags, float timer)
{
  if (!isfinite(timer))
    return 0;
  return !(sequence_flags & 0x200u) ? 0x360u : timer > 0 ? 0x358u : 0x368u;
}

struct gh_actor_motion;
/* 257E90 retains the issued pair after Take replaces the live state. */
int gh_actor_motion_interrupted_transform_wait(const struct gh_actor_motion *);

/* 23BC30/23C9F8 use the same six recovery pairs. Only 6B
 * can issue the final three. After a Take, the old action is gone
 * but the issued pair still has to belong to this resource. */
static inline unsigned gh_md2_wait_pair(const uint8_t *data, size_t bytes, size_t motion, size_t sequence,
                                        int six_c)
{
  const unsigned end = six_c ? 0xbb4 : 0xbcc;
  if (!data || bytes < end)
    return 0;
  for (unsigned row = 0xb84; row < end; row += 8) {
    uint32_t pair[2];
    memcpy(pair, data + row, sizeof(pair));
    if (pair[0] == motion && pair[1] == sequence)
      return row;
  }
  return 0;
}

/* 21F634 passes the already selected SEQ to 2A8578. The low nibble
 * retains the word offset in bytes. EM52 keeps effect flags above it. */
static inline unsigned gh_melee_sequence_word(unsigned row, unsigned phase)
{
  const unsigned delta = phase & 15u;
  if (!row || (row & 3u) || (delta != 4 && delta != 8 && delta != 12) || row > UINT16_MAX - delta)
    return 0;
  return row + delta;
}

static inline unsigned gh_melee_heat_column(unsigned heat)
{
  return heat == 5 ? 8 : 4;
}

/* 437150 dispatches on the runtime dependency. 21B1C8 and 21B5C4
 * share the near and far strikes. Only 216 can replace a far choice
 * with 6D0 at 21B470. The resource belongs to the actor, not this table. */
typedef struct {
  uint16_t row, frames;
  uint8_t intervals, columns, power, kind, tracking, sounds;
} gh_md1_attack_row;

static const gh_md1_attack_row gh_md1_attacks[] = {
    {0x69c, 137, 5, 1, 30, 0x3e, 50, 14}, {0x6a4, 64, 5, 2, 20, 0x37, 15, 3},
    {0x6b0, 123, 6, 1, 60, 0x3e, 50, 12}, {0x6dc, 81, 4, 2, 20, 0x37, 15, 7},
    {0x6f4, 64, 4, 2, 20, 0x37, 15, 4},   {0x6d0, 181, 10, 2, 20, 0x37, 140, 34}};
enum { GH_MD1_ATTACK_COUNT = sizeof(gh_md1_attacks) / sizeof(*gh_md1_attacks) };

typedef enum { GH_MD1_NONE, GH_MD1_STANDARD, GH_MD1_SHORT, GH_MD1_EXTENDED } gh_md1_attack_set;

static inline gh_md1_attack_set gh_md1_attack_family(unsigned dependency)
{
  switch (dependency) {
  case 0x202:
  case 0x203:
    return GH_MD1_STANDARD;
  case 0x216:
    return GH_MD1_EXTENDED;
  case 0x22a:
  case 0x24b:
    return GH_MD1_SHORT;
  default:
    return GH_MD1_NONE;
  }
}

static inline int gh_md1_issued_by(const gh_md1_attack_row *t, gh_md1_attack_set set)
{
  if (set == GH_MD1_EXTENDED)
    return 1;
  if (set == GH_MD1_SHORT)
    return t->row == 0x69c || t->row == 0x6dc || t->row == 0x6f4;
  return set == GH_MD1_STANDARD && t->row != 0x6d0;
}

static inline const gh_md1_attack_row *gh_md1_attack_at(size_t row, gh_md1_attack_set set)
{
  for (unsigned i = 0; i < GH_MD1_ATTACK_COUNT; ++i)
    if (gh_md1_attacks[i].row == row && gh_md1_issued_by(&gh_md1_attacks[i], set))
      return &gh_md1_attacks[i];
  return NULL;
}

static inline unsigned gh_md1_sequence_delta(const gh_md1_attack_row *t, unsigned heat)
{
  return t && t->columns == 2 ? gh_melee_heat_column(heat) : 4;
}

/* An issued call retains its actual SEQ even when Heat changes. Filter
 * by dispatcher before comparing offsets, since directory entries can alias. */
static inline const gh_md1_attack_row *gh_md1_issued_attack(const uint8_t *data, size_t size, size_t motion,
                                                            size_t sequence, gh_md1_attack_set set,
                                                            size_t *sequence_word)
{
  if (!data)
    return NULL;
  for (unsigned i = 0; i < GH_MD1_ATTACK_COUNT; ++i) {
    const gh_md1_attack_row *t = &gh_md1_attacks[i];
    uint32_t mot, seq;
    if (!gh_md1_issued_by(t, set) || size < (size_t)t->row + 8)
      continue;
    memcpy(&mot, data + t->row, 4);
    if (mot != motion)
      continue;
    for (unsigned j = 1; j <= t->columns; ++j) {
      const size_t at = t->row + 4u * j;
      if (size < at + 4)
        break;
      memcpy(&seq, data + at, 4);
      if (seq == sequence) {
        if (sequence_word)
          *sequence_word = at;
        return t;
      }
    }
  }
  return NULL;
}

static inline const gh_md1_attack_row *gh_md1_attack_pair(const uint8_t *data, size_t size, size_t motion,
                                                          size_t sequence)
{
  return gh_md1_issued_attack(data,size,motion,sequence,GH_MD1_STANDARD,NULL);
}

/* 21A538 selects one MOT. 21F658 binds either SEQ at +4 or +8.
 * The meter can change before a contact or the last frame. Use the
 * pair retained by the original call. 21ADA8 forces 6B8/6C0 and has
 * a separate frame-one effect, outside this frame-zero table. */
typedef struct {
 uint16_t row,frames,intervals,end_flags;
 uint8_t effect[2];
} gh_em27_short_attack;

static const gh_em27_short_attack gh_md0_short_tracks[] = {
    {0x12c,31,5,0x10,{0,0}}, {0x144,43,5,0x50,{0x2c,0x5a}},
    {0x150,45,5,0x10,{0,0}}, {0x18c,31,4,0x10,{0,0}},
    {0x19c,34,5,0x10,{0x2b,0x46}}, {0x1ac,51,4,0x10,{0,0}},
    {0x21c,70,5,0x10,{0,0}}
 };

static inline const gh_em27_short_attack *
gh_em27_short_pair(const uint8_t *data, size_t bytes, size_t motion, size_t sequence, unsigned *variant)
{
  if (!data)
    return NULL;
  for (unsigned i = 0; i < sizeof(gh_md0_short_tracks) / sizeof(*gh_md0_short_tracks); i++) {
    const size_t at=gh_md0_short_tracks[i].row;
    uint32_t pair[3];
    if(bytes<at+sizeof(pair))continue;
    memcpy(pair,data+at,sizeof(pair));
    if(pair[0]!=motion)continue;
    for(unsigned v=0;v<2;v++)if(pair[1+v]==sequence){
        if(variant)*variant=v;
        return &gh_md0_short_tracks[i];
    }
 }
 return NULL;
}

/* 21A654 shares seven MD0 attacks. Some original callers also
 * select 22C/1FC, allow the 50C grab, or force 6B8's second column.
 * Match the issued MOT and SEQ together, independently of current Heat. */
typedef enum {
  GH_MD0_SHORT,
  GH_MD0_MELEE,
  GH_MD0_MELEE_OR_GRAB,
  GH_MD0_SHORT_OR_LONG,
  GH_MD0_BASE,
  GH_MD0_FIVE_WAY,
  GH_MD0_NONE
} gh_md0_attack_set;

/* The 437350 alternate uses the active dependency, even when the
 * physical model or the original spawn request names a different pack.
 * Only the unarmed phase-zero callers handled here use this mapping. */
static inline gh_md0_attack_set gh_md0_unarmed_directory(uint32_t dependency)
{
  switch (dependency) {
  case 0x200:
    return GH_MD0_SHORT;
  case 0x23a:
    return GH_MD0_FIVE_WAY;
  case 0x240:
    return GH_MD0_BASE;
  default:
    return GH_MD0_NONE;
  }
}

/* 21AA28 follows the same six base attacks as tracking-only 21AC0C.
 * The loaded switch at 437440 indexes targets, not directory order. */
typedef struct {
  uint32_t target;
  uint16_t row, shape;
} gh_md0_alternate;
static const gh_md0_alternate gh_md0_alternates[] = {{0x21aa68, 0x1dc, 2},
                                                     {0x21aabc, 0x1fc, 7},
                                                     {0x21ab10, 0x20c, 0},
                                                     {0x21ab64, 0x21c, 0},
                                                     {0x21abb8, 0x22c, 0}};
enum { GH_MD0_ALTERNATES = sizeof(gh_md0_alternates) / sizeof(gh_md0_alternates[0]) };

static inline const gh_md0_alternate *gh_md0_alternate_at(uint32_t target)
{
  for (unsigned i = 0; i < GH_MD0_ALTERNATES; ++i)
    if (gh_md0_alternates[i].target == target)
      return &gh_md0_alternates[i];
  return NULL;
}

static inline int gh_attack_pair_at(const uint8_t *resource, size_t bytes, size_t motion, size_t sequence,
                                    unsigned row, int second_only)
{
  uint32_t pair[3];
  if (!resource || row > bytes || bytes - row < sizeof(pair))
    return 0;
  memcpy(pair, resource + row, sizeof(pair));
  return motion == pair[0] && (sequence == pair[2] || (!second_only && sequence == pair[1]));
}

static inline unsigned gh_md0_attack_row(const uint8_t *resource, size_t bytes, size_t motion,
                                         size_t sequence, gh_md0_attack_set set)
{
  if (set != GH_MD0_SHORT && set != GH_MD0_MELEE && set != GH_MD0_MELEE_OR_GRAB &&
      set != GH_MD0_SHORT_OR_LONG && set != GH_MD0_BASE && set != GH_MD0_FIVE_WAY)
    return 0;
  const gh_em27_short_attack *track = gh_em27_short_pair(resource, bytes, motion, sequence, NULL);
  if (set == GH_MD0_BASE || set == GH_MD0_FIVE_WAY) {
    /* 21C is an alternate in both the rank and five-way switches. */
    if (track && track->row != 0x21c)
      return track->row;
    if (set == GH_MD0_FIVE_WAY)
      for (unsigned i = 0; i < GH_MD0_ALTERNATES; ++i) {
        unsigned row = gh_md0_alternates[i].row;
        if (gh_attack_pair_at(resource, bytes, motion, sequence, row, 0))
          return row;
      }
    return 0;
  }
  if (track)
    return track->row;
  if (set == GH_MD0_SHORT_OR_LONG)
    return gh_attack_pair_at(resource, bytes, motion, sequence, 0x6b8, 1) ? 0x6b8 : 0;
  if (set != GH_MD0_MELEE && set != GH_MD0_MELEE_OR_GRAB)
    return 0;
  static const uint16_t extra[] = {0x22c, 0x1fc};
  for (unsigned i = 0; i < sizeof(extra) / sizeof(*extra); ++i)
    if (gh_attack_pair_at(resource, bytes, motion, sequence, extra[i], 0))
      return extra[i];
  return set == GH_MD0_MELEE_OR_GRAB && gh_attack_pair_at(resource, bytes, motion, sequence, 0x50c, 0)
             ? 0x50c
             : 0;
}

/* 23B9BC and 23C674 select one layout. The secondary switches at
 * 43AE50 and 43B0E0 share the first four pairs and the last pair.
 * Keep selection, pending-call validation and later MOT/SEQ recognition
 * on this layout. An issued pair does not consume another random draw. */
typedef struct {
  unsigned base, count, last, seq_delta, override_row;
  unsigned gate, frame_byte;
  unsigned child_slot;
} gh_enemy_wait_plan;

enum { GH_DEFAULT_WAIT_BASE = 0x3c4, DEFAULT_6C_COUNT = 6 };
static inline gh_enemy_wait_plan gh_default_wait_plan(int six_c)
{
  const unsigned count = six_c ? DEFAULT_6C_COUNT : DEFAULT_6C_COUNT - 1;
  gh_enemy_wait_plan p = {GH_DEFAULT_WAIT_BASE, count, 0x3ec, 4, 0, 0, 0, 0};
  return p;
}

/* 23BBF4/23C998 use the same two pairs in reverse directory order. */
static inline gh_enemy_wait_plan gh_reverse_wait_plan(void)
{
  gh_enemy_wait_plan p = {0x13f0, 2, 0x13e8, 4, 0, 0, 0, 0};
  return p;
}

static inline unsigned gh_enemy_wait_row_at(const gh_enemy_wait_plan *p, unsigned i)
{
  return p->last && i + 1 == p->count ? p->last : p->base + 8 * i;
}

/* The right-hand override follows selection, including the optional
 * second draw. It also overrides a layout with a nonstandard SEQ column. */
static inline int gh_enemy_wait_accepts(const gh_enemy_wait_plan *p, unsigned row, int armed)
{
  if (armed)
    return row == 0x3e4;
  if (p->gate && row == 0x2b4)
    return 1;
  if (p->override_row)
    return row == p->override_row;
  if (p->last && row == p->last)
    return 1;
  const unsigned count = p->count - (p->last != 0);
  return row >= p->base && !((row - p->base) & 7u) && (row - p->base) / 8 < count;
}

static inline int gh_enemy_motion_pair_at(const uint8_t *data, size_t size, size_t mot, size_t seq, size_t row,
                                  unsigned delta)
{
  if (!data || row > size || size - row < 4 || size - row - 4 < delta)
    return 0;
  uint32_t m, s;
  memcpy(&m, data + row, sizeof(m));
  memcpy(&s, data + row + delta, sizeof(s));
  return m == mot && s == seq;
}

static inline unsigned gh_enemy_wait_bound(const gh_enemy_wait_plan *p, const uint8_t *data, size_t size,
                                           size_t mot, size_t seq)
{
  if (p->gate && gh_enemy_motion_pair_at(data, size, mot, seq, 0x2b4, p->seq_delta))
    return 0x2b4;
  if (p->override_row)
    return gh_enemy_motion_pair_at(data, size, mot, seq, p->override_row, p->seq_delta) ? p->override_row : 0;
  for (unsigned i = 0; i < p->count; ++i) {
    const unsigned row = gh_enemy_wait_row_at(p, i);
    if (gh_enemy_motion_pair_at(data, size, mot, seq, row, p->seq_delta))
      return row;
  }
  return 0;
}

static inline unsigned gh_default_wait_row(const uint8_t *data, size_t size, size_t mot, size_t seq,
                                           int allow_equipment_row)
{
  const gh_enemy_wait_plan p = gh_default_wait_plan(allow_equipment_row);
  return gh_enemy_wait_bound(&p, data, size, mot, seq);
}

/* Return the physical directory index. In 6B the fifth choice still
 * uses physical index five, since index four is reserved for equipment. */
static inline unsigned gh_default_wait_index(const uint8_t *data, size_t size, size_t mot, size_t seq,
                                             int allow_equipment_row)
{
  const unsigned row = gh_default_wait_row(data, size, mot, seq, allow_equipment_row);
  return row ? (row - GH_DEFAULT_WAIT_BASE) / 8 : DEFAULT_6C_COUNT;
}

/* The sequence owns the frame and cue index. Match the pending
 * record to its source bytes. Each caller still checks its own bank,
 * descriptor and live resource generation. */
static inline int gh_default_wait_cue(const uint8_t *data, size_t size, size_t mot, size_t seq,
                                      int allow_equipment_row, unsigned program, size_t index,
                                      const uint8_t *record)
{
  if (!record || gh_default_wait_index(data, size, mot, seq, allow_equipment_row) == DEFAULT_6C_COUNT ||
      seq > size || size - seq < 0x1b)
    return 0;
  const uint8_t *header = data + seq;
  if (memcmp(header, "SEQ\0", 4) || header[0x1a] != 1)
    return 0;
  uint16_t table[2];
  memcpy(table, header + 12, sizeof(table));
  if (table[0] > size - seq || table[1] > (size - seq - table[0]) / 12 || index >= table[1] ||
      memcmp(record, header + table[0] + index * 12, 12))
    return 0;
  uint32_t cue[3];
  memcpy(cue, record, sizeof(cue));
  return cue[0] >> 16 == program && !cue[1] && cue[2] == 1;
}
#endif
