#ifndef GH_GAME_ENEMY_RECOVERY_ROWS_H
#define GH_GAME_ENEMY_RECOVERY_ROWS_H
#include <stdint.h>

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
