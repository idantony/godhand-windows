#ifndef GH_ID_MIDDLE_BOSS_LABELS_H
#define GH_ID_MIDDLE_BOSS_LABELS_H
#include <stdint.h>
/* Original41E1B0 selects the texture and both UV axes from runtime+564.
 * EM75 and EM76 share right-column UVs but select different textures. */
typedef struct {
  uint32_t dependency, texture, top, bottom, left, right;
} gh_id_middle_boss_label;
static const gh_id_middle_boss_label gh_id_middle_boss_labels[] = {
    {0x214, 2, 0x3e1eb852, 0x3e2f9db2, 0x3f200000, 0x3f300000},
    {0x215, 3, 0x3e8f5c29, 0x3e99db23, 0x3f200000, 0x3f300000},
    {0x20b, 4, 0x3ecf5c29, 0x3edc6a7f, 0x3f200000, 0x3f300000},
    {0x208, 5, 0x3f028f5c, 0x3f0b645a, 0x3f200000, 0x3f300000},
    {0x21c, 6, 0x3f228f5c, 0x3f2be76d, 0x3f200000, 0x3f300000},
    {0x278, 12, 0x3f65a1cb, 0x3f6ef9db, 0x3f200000, 0x3f300000},
    /*41E1B0[21F-208]->13FDD8;[279-208]->13F9E8. */
    {0x21f, 0x13, 0x3e8f5c29, 0x3e99db23, 0x3f200000, 0x3f300000},
    {0x279, 0x18, 0x3f65a1cb, 0x3f6ef9db, 0x3f200000, 0x3f300000},
    {0x275, 13, 0x3e1eb852, 0x3e2f9db2, 0x3f420c4a, 0x3f500000},
    /* 41E1B0[276-208] -> 13F910. */
    {0x276, 0x15, 0x3e1eb852, 0x3e2f9db2, 0x3f420c4a, 0x3f500000},
};
#endif
