#ifndef GH_GAME_ENEMY_RECOVERY_ROWS_H
#define GH_GAME_ENEMY_RECOVERY_ROWS_H
#include <stdint.h>
#include <string.h>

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
