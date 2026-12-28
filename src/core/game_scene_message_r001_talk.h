#ifndef GH_GAME_SCENE_MESSAGE_R001_TALK_H
#define GH_GAME_SCENE_MESSAGE_R001_TALK_H
#include <stdint.h>
#include <stddef.h>
/* Original R001 English MSD rows used by all ten native NPC talk slots.
 * Each exact row has only glyphs and A001/A301/A101/8001; each page
 * has at most one line break and at most96 glyphs. The ordinary original
 * ROOM_TEXT interpreter retains page timing, input waits and close. */
static inline int gh_r001_talk_message_row(const gh_game_scene_ui *ui,
                                           const gh_scene_message_sources *source, const gh_boot_work *work,
                                           uint16_t id)
{
  if (!ui || !source || !work || work->room != 1 || work->language != 1 || !source->bound ||
      source->ruby.bytes || source->ruby.size || !ui->room_data.bytes || ui->room_data.size != 4736)
    return 0;
  static const struct {
    uint16_t id, offset, length;
    uint64_t hash;
  } rows[] = {
      {0x1002, 408, 360, UINT64_C(0x56ba6a3c7259c54a)},  {0x1005, 1008, 198, UINT64_C(0x14711262fb302bd1)},
      {0x1006, 1208, 190, UINT64_C(0xeaf4e73c5e379ad9)}, {0x1007, 1400, 116, UINT64_C(0x521db2e118791dfc)},
      {0x1008, 1516, 140, UINT64_C(0x845f38cae24454e9)}, {0x1009, 1656, 144, UINT64_C(0xf2ecbd6e4e30a0a6)},
      {0x100a, 1800, 126, UINT64_C(0x2d0d612e93643bfd)}, {0x100b, 1928, 270, UINT64_C(0x19fd7b2b9e9db088)},
      {0x100c, 2200, 136, UINT64_C(0xbad82ed538eb78f1)}, {0x100d, 2336, 218, UINT64_C(0x4085b6670cf99df3)},
      {0x100e, 2556, 128, UINT64_C(0x2efc755390820cf1)}, {0x100f, 2684, 180, UINT64_C(0xc786fefba44c46cb)},
      {0x1010, 2864, 178, UINT64_C(0xf13af4ebe58fe6c3)}, {0x1011, 3044, 338, UINT64_C(0x6520aad4facbe7fe)},
      {0x1012, 3384, 94, UINT64_C(0x9cb7a17fc16d0bda)},  {0x1013, 3480, 306, UINT64_C(0x15a13e913cab937e)},
      {0x1014, 3788, 116, UINT64_C(0x63597e729f021f0a)}, {0x1015, 3904, 152, UINT64_C(0xad6c03fd3cb9d28a)},
      {0x1016, 4056, 118, UINT64_C(0x705877751222d466)}, {0x1017, 4176, 108, UINT64_C(0x463e9791b08af67f)},
      {0x1018, 4284, 144, UINT64_C(0x51d2f2592be4372d)}, {0x1019, 4428, 132, UINT64_C(0xf329efde37d5659b)},
      {0x101a, 4560, 114, UINT64_C(0xba60409133bd93b8)}};
  const uint8_t *bank = ui->room_data.bytes;
  const uint32_t count =
      (uint32_t)bank[0] | (uint32_t)bank[1] << 8 | (uint32_t)bank[2] << 16 | (uint32_t)bank[3] << 24;
  if (count != 27)
    return 0;
  for (size_t r = 0; r < sizeof(rows) / sizeof(*rows); ++r) {
    if (rows[r].id != id)
      continue;
    const uint8_t *directory = bank + 4 + (id & 0xfffu) * 8;
    const uint32_t offset = (uint32_t)directory[0] | (uint32_t)directory[1] << 8 |
                            (uint32_t)directory[2] << 16 | (uint32_t)directory[3] << 24;
    if (offset != rows[r].offset || rows[r].length > ui->room_data.size - offset ||
        source->primary.bytes != bank + offset || source->primary.size != ui->room_data.size - offset)
      return 0;
    uint64_t hash = UINT64_C(14695981039346656037);
    for (size_t i = 0; i < rows[r].length; ++i)
      hash = (hash ^ source->primary.bytes[i]) * UINT64_C(1099511628211);
    return hash == rows[r].hash;
  }
  return 0;
}
#endif
