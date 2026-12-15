#ifndef GH_TEST_ATTACK_INTERVAL_FIXTURE_H
#define GH_TEST_ATTACK_INTERVAL_FIXTURE_H
#include "motion.h"
#include <string.h>

/* Independent test oracle for the inclusive SEQ intervals. The production
 * query checks a single time. Here we expand all events onto a timeline
 * so each fixture can publish the sample through its own native caller. */
static unsigned test_attack_intervals(const uint8_t *r,size_t bytes,size_t mot_row,size_t seq_row,
    uint16_t *out,size_t capacity)
{
 if(!r||!out||bytes<4||mot_row>bytes-4||seq_row>bytes-4)return 0;
 uint32_t mot,seq;
 memcpy(&mot,r+mot_row,4);memcpy(&seq,r+seq_row,4);
 gh_motion_view clip;
 if(gh_motion_open_mtb3(r,bytes,mot,&clip)||!clip.frames||clip.frames>capacity||
    seq>bytes||bytes-seq<0x1c||memcmp(r+seq,"SEQ\0",4)||r[seq+0x1b]!=1)return 0;
 uint16_t begin,count;
 memcpy(&begin,r+seq+0x10,2);memcpy(&count,r+seq+0x12,2);
 if(begin>bytes-seq||count>(bytes-seq-begin)/8)return 0;
 memset(out,0,clip.frames*sizeof(*out));
 for(unsigned k=0;k<count;k++){
  uint16_t interval[3];
  memcpy(interval,r+seq+begin+8*k,sizeof(interval));
  if(interval[0]>interval[1])return 0;
  for(unsigned t=interval[0];t<=interval[1]&&t<clip.frames;t++)out[t]|=interval[2];
 }
 return clip.frames;
}
#endif
