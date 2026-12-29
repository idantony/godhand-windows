#ifndef GH_GAME_ENEMY_RECOVERY_ROWS_H
#define GH_GAME_ENEMY_RECOVERY_ROWS_H
#include <stdint.h>
#include <string.h>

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

/* MD1 has five short attacks. A second SEQ exists only on the rows
 * selected twice by the original dispatcher. Resolve by both offsets:
 * mode, HP and meter can all change while the clip remains bound. */
typedef struct {
  uint16_t row, sequence, frames, intervals;
} gh_md1_attack_row;

static inline const gh_md1_attack_row *gh_md1_attack_pair(const uint8_t *data, size_t size, size_t motion,
                                                          size_t sequence)
{
  static const gh_md1_attack_row rows[] = {
      {0x69c, 0x6a0, 137, 5}, {0x6a4, 0x6a8, 64, 5}, {0x6a4, 0x6ac, 64, 5}, {0x6b0, 0x6b4, 123, 6},
      {0x6dc, 0x6e0, 81, 4},  {0x6dc, 0x6e4, 81, 4}, {0x6f4, 0x6f8, 64, 4}, {0x6f4, 0x6fc, 64, 4}};
  if (!data)
    return NULL;
  for (size_t i = 0; i < sizeof(rows) / sizeof(*rows); i++) {
    const gh_md1_attack_row *row = &rows[i];
    uint32_t mot, seq;
    if (size < (size_t)row->sequence + 4)
      continue;
    memcpy(&mot, data + row->row, 4);
    memcpy(&seq, data + row->sequence, 4);
    if (mot == motion && seq == sequence)
      return row;
  }
  return NULL;
}

/* 21A538 selects one MOT. 21F658 binds either SEQ at +4 or +8.
 * The meter can change before a contact or the last frame. Use the
 * pair retained by the original call. 21ADA8 forces 6B8/6C0 and has
 * a separate frame-one effect, outside this frame-zero table. */
typedef struct {
 uint16_t row,frames,intervals,end_flags;
 uint8_t effect[2];
} gh_em27_short_attack;

static inline const gh_em27_short_attack *gh_em27_short_pair(
 const uint8_t *data,size_t bytes,size_t motion,size_t sequence,unsigned *variant)
{
 static const gh_em27_short_attack rows[]={
    {0x12c,31,5,0x10,{0,0}}, {0x144,43,5,0x50,{0x2c,0x5a}},
    {0x150,45,5,0x10,{0,0}}, {0x18c,31,4,0x10,{0,0}},
    {0x19c,34,5,0x10,{0x2b,0x46}}, {0x1ac,51,4,0x10,{0,0}},
    {0x21c,70,5,0x10,{0,0}}
 };
 if(!data)return NULL;
 for(unsigned i=0;i<sizeof(rows)/sizeof(*rows);i++){
    const size_t at=rows[i].row;
    uint32_t pair[3];
    if(bytes<at+sizeof(pair))continue;
    memcpy(pair,data+at,sizeof(pair));
    if(pair[0]!=motion)continue;
    for(unsigned v=0;v<2;v++)if(pair[1+v]==sequence){
        if(variant)*variant=v;
        return &rows[i];
    }
 }
 return NULL;
}


/* 43B0E0 selects the ordinary MOT/SEQ pairs after 23C6A4. The
 * preceding 6B table skips 3E4. An equipment override is applied by
 * the caller after the draw. Other dependencies have separate tables. */
static const uint16_t default_6c_rows[]={0x3c4,0x3cc,0x3d4,0x3dc,0x3e4,0x3ec};
enum { DEFAULT_6C_COUNT=sizeof(default_6c_rows)/sizeof(*default_6c_rows) };
static inline uint16_t default_6b_row(uint32_t draw)
{
 const unsigned i=draw%(DEFAULT_6C_COUNT-1);
 return default_6c_rows[i<4?i:i+1];
}
#endif
