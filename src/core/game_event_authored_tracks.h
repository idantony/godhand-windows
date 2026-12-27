#ifndef GH_GAME_EVENT_AUTHORED_TRACKS_H
#define GH_GAME_EVENT_AUTHORED_TRACKS_H
#include "game_event_data_prefix.h"
#include <string.h>
/* Audited authored metadata, not copied motion/light payloads. Existing native
 * track bodies consume the actual disc records after this closed admission. */
typedef struct {uint8_t cut,mode,flags,kind,id;uint16_t frame;} gh_event_authored_key;
/* These sequences share an ordered anonymous camera lane. Validate the
 * shape, supported lighting operations and frame order while leaving every
 * transform, color and filter parameter in the mounted event resource. */
typedef struct {uint8_t event,cuts,counts[5];} gh_boss_track_profile;
static inline const gh_boss_track_profile *gh_boss_track_lookup(unsigned event)
{
  static const gh_boss_track_profile profiles[] = {
      {0x17, 13, {5, 5, 11, 2, 45}},
      {0x18, 8, {0, 3, 8, 1, 39}},
      {0x22, 10, {2, 2, 9, 0, 30}},
      {0x25, 18, {1, 4, 21, 2, 68}},
      {0x26, 9, {4, 1, 9, 0, 27}},
      {0x29, 15, {11, 5, 14, 0, 48}},
      {0x40, 7, {5, 5, 7, 2, 21}},
      {0x5c, 10, {3, 3, 10, 0, 33}},
      {0x7a, 7, {0, 1, 2, 0, 18}},
      {0x7b, 7, {1, 1, 0, 0, 24}},
      {0x32, 17, {1, 1, 17, 2, 86}},
      {0x33, 18, {5, 9, 23, 2, 78}},
      {0x3b, 17, {0, 1, 9, 0, 48}},
      {0x3c, 7, {0, 1, 5, 0, 12}},
      {0x8a, 4, {1, 1, 3, 1, 12}},
      /* EV6C: absent scroll-light; one object origin; filter per camera;
   * one original layer28 mask; three ordinary lights per cut. */
      {0x6c, 12, {0, 1, 12, 1, 36}},
      {0x8b, 2, {0, 1, 2, 0, 6}},
      {0x6b, 13, {0, 1, 13, 1, 29}}};
  for (unsigned i = 0; i < sizeof(profiles) / sizeof(*profiles); i++)
    if (profiles[i].event == event)
      return profiles + i;
  return NULL;
}
static inline unsigned gh_event_authored_camera_count(unsigned event)
{
 /* EV15 original DAT: eighteen primary camera cuts. */
 if(event==0x15)return 18;
 if(event==0x16)return 8;
 if(event==0x23)return 14;
 if(event==0x24)return 14;
 if(event==0x27)return 9;
 if(event==0x28)return 17;
 if(event==0x30)return 8;
 if(event==0x31)return 3;
 if(event==0x19||event==0x20)return 18;
 if(event==0x5d)return 8;
 if(event==0x5e)return 7;
 if(event==0x5f)return 2;
 if(event==0x2d)return 2;
 if(event==0x5a)return 9;
 if(event==0x5b)return 5;
 if (event == 0x36)
   return 9;
 if (event == 0x37)
   return 9;
 if (event == 0x4a)
   return 6;
 if (event == 0x4b)
   return 8;
 if(event==0x4c)return 10;
 if(event==0x6f)return 7;
 if(event==0x34)return 35;
 const gh_boss_track_profile *boss=gh_boss_track_lookup(event);
 if(boss)return boss->cuts;
 return event==0x21?12:event==3?23:event==9?18:(event==0x10||event==0x3a)?5:(event==0x11||event==0x12)?13:event==0x13?19:event==0x14?10:event==0x2b?6:0;}
static inline uint32_t gh_event_authored_word(const uint8_t *p){uint32_t v;memcpy(&v,p,4);return v;}
static inline unsigned gh_event_authored_half(const uint8_t *p){return p[0]|(unsigned)p[1]<<8;}
static inline int gh_boss_track_light(unsigned event,const uint8_t *p)
{
 const unsigned mode=gh_event_authored_word(p+8),flag=p[13],type=p[14],id=gh_event_authored_half(p+16);
 if(event==0x33){
  /* EV33 also keys the second and third light groups. */
  const unsigned group=p[15];
  if(p[12]||mode||type!=2||group>2||!id||id>6||(group==2)!=(id>3))return 0;
  if(group==1)return flag==1||(!flag&&id==3);
  return id%3 ? (flag==1||flag==5) : (flag==0||flag==1||flag==4);
 }
 if(p[12]||p[15]||!id||id>4)return 0;
 if(event==0x6b)return !mode&&id<=3&&type<=2&&flag==1;
 if(event==0x22||event==0x8a||event==0x6c||event==0x8b)return !mode&&id<=3&&type==2&&!flag;
 if(event==0x32)return !mode&&type==2&&(id==4?(flag==2||flag==6):(flag==0||flag==4));
 if(event==0x25){
  if(id==4)return !mode&&!type&&(flag==2||flag==3);
  return mode==0xffff&&type==2&&(flag==1||flag==5);
 }
 if(mode!=0xffff)return 0;
 if(event==0x26)return id<=3&&type==2&&flag<=1;
 if(id==4)return event==0x17&&type==2&&flag==2;
 if(type!=2&&!(event==0x17&&!type&&id==3))return 0;
 return !flag||(flag==4&&(event!=0x17||id!=3||!type));
}

/* The first-visit tracks use the same light, filter and layer operations.
 * Validate key placement and channel order separately from the payload. */
static inline int gh_event_first_visit_key(unsigned event, unsigned component, unsigned i, const uint8_t *p,
                                           unsigned frame)
{
  const unsigned cut = p[3], mode = gh_event_authored_word(p + 8);
  if (component == 14) {
    const unsigned id = gh_event_authored_half(p + 16), type = p[14], flags = p[13];
    if (p[12] || p[15] || !id || id > 3)
      return 0;
    if (event == 0x7a)
      return !mode && !frame && cut == i / 3 + 1 && id == i % 3 + 1 && type == 2 && !flags;
    if (event == 0x40)
      return !frame && cut == i / 3 && type == 2 && flags == 1 &&
             mode == ((i == 8 || i == 17) ? 0u : 0xffffu) &&
             id == (i + ((cut == 1 || cut == 2 || cut == 5) ? 0 : 1)) % 3 + 1;
    if (event == 0x5c) {
      /* The first channel also interpolates three times in cut 3. */
      const unsigned extra = i >= 12 && i < 15;
      const unsigned time = i == 12 ? 37u : i == 13 ? 74u : i == 14 ? 191u : 0u;
      return !mode && frame == time && cut == (extra ? 3u : i / 3 - (i >= 15)) && type == 2 &&
             id == (extra ? 1u : i % 3 + 1) &&
             flags == ((i == 9 || i == 12 || i == 13 || i == 18 || i == 24) ? 4u : 0u);
    }
    const unsigned group = i / 3;
    static const unsigned order[3][3] = {{1, 2, 3}, {2, 1, 3}, {2, 3, 1}};
    const unsigned lane = (group == 10 || group == 12) ? 1u : group == 13 ? 2u : 0u;
    return !mode && frame == (group == 5 ? 152u : 0u) && cut == group - (group >= 5) &&
           id == order[lane][i % 3] && flags == 1 && type == ((i == 7 || i == 37 || i == 38) ? 0u : 2u);
  }
  if (component == 10)
    return event == 0x40 && !frame && cut == (i ? 6u : 0u) && mode == (i ? 0x60000000u : 0x40000000u);
  if (component == 7) {
    if (event == 0x7a)
      return cut == 6 && frame == (i ? 202u : 189u) && mode == 1;
    return cut == i && !frame && mode == (unsigned)(event == 0x29 && (i == 9 || i == 13));
  }
  if (component == 6) {
    static const uint8_t cuts[][5] = {{0, 12, 12, 13, 13}, {0, 5, 5, 5, 6}, {0, 1, 8}, {1}};
    static const uint8_t frames[][5] = {{0, 102, 139, 60, 68}, {0, 0, 11, 37, 0}, {0}, {0}};
    const unsigned row = event == 0x29 ? 0 : event == 0x40 ? 1 : event == 0x5c ? 2 : 3;
    return i < 5 && cut == cuts[row][i] && frame == frames[row][i] &&
           mode == (unsigned)((row == 0 && (i == 1 || i == 3)) || (row == 1 && i == 2));
  }
  static const uint8_t scroll29[] = {0, 2, 3, 5, 6, 7, 8, 9, 11, 12, 14};
  return component == 5 && !mode && !frame && i < sizeof(scroll29) &&
         cut == (event == 0x29             ? scroll29[i]
                 : event == 0x40 && i >= 3 ? i + 2
                                           : i);
}

static inline int gh_boss_track_valid(const gh_boss_track_profile *profile,unsigned component,
 const gh_event_sequence_view *track)
{
 static const uint16_t sizes[]={96,28,744,40,68};
 unsigned lane;
 switch(component){
 case 5:case 6:case 7:lane=component-5;break;
 case 10:lane=3;break;
 case 14:lane=4;break;
 default:return 0;
 }
 const unsigned count=profile->counts[lane],stride=sizes[lane];
 if(!count)return !track->count&&!track->stride&&!track->records&&!track->resource_offset&&!track->bytes;
 if(!track->records||track->count!=count||track->stride!=stride||track->bytes!=count*stride)return 0;
 /* Closed original EV7B records; consume their mounted payload unchanged.
  * Light type0/1/2, ID4 and flag8 already use REL4140's native writer. */
 if (profile->event == 0x7b) {
   static const uint32_t hashes[5] = {0x87d2d7fd, 0x46318bce, 0, 0, 0x973c2b2d};
   uint32_t hash = 2166136261u;
   for (size_t i = 0; i < track->bytes; ++i)
     hash = (hash ^ track->records[i]) * 16777619u;
   return hash == hashes[lane];
 }
 uint32_t previous=0;
 for(unsigned i=0;i<count;++i){
  const uint8_t *p=track->records+i*stride;
  unsigned frame=gh_event_authored_half(p+6),time=((unsigned)p[3]<<16)|frame;
  if(gh_event_authored_word(p)!=(0xffffu|((unsigned)p[3]<<24))||p[3]>=profile->cuts||
     gh_event_authored_half(p+4)||time<previous||frame>INT16_MAX)return 0;
  previous=time;
  if (profile->event == 0x3b || profile->event == 0x3c) {
    /* The same five actors bookend the deck fight. Both events inherit
     * lighting across cuts without new keys. Read values from the disc. */
    const int intro = profile->event == 0x3b;
    if (frame)
      return 0;
    if (component == 14) {
      const unsigned cut = intro ? i / 3 + (i >= 21) : (i >= 9 ? 6 : i / 3);
      const unsigned flag = intro ? (cut == 6                             ? 0
                                     : (i == 12 || cut == 5 || cut == 15) ? 5
                                                                          : 1)
                                  : (cut == 0             ? 1
                                     : (i == 5 || i == 6) ? 2
                                                          : 0);
      if (p[3] != cut || gh_event_authored_word(p + 8) != (intro ? 0xffffu : 0u) || p[12] ||
          p[13] != flag || p[14] != (intro && i == 2 ? 0 : 2) || p[15] ||
          gh_event_authored_half(p + 16) != i % 3 + 1)
        return 0;
    } else {
      static const uint8_t before[] = {0, 1, 2, 4, 10, 11, 14, 15, 16}, after[] = {0, 2, 3, 4, 6};
      if (gh_event_authored_word(p + 8) || p[3] != (component == 6 ? 0 : intro ? before[i] : after[i]))
        return 0;
    }
    continue;
  }
  if (profile->event == 0x29 || profile->event == 0x40 || profile->event == 0x5c ||
      profile->event == 0x7a) {
    if (!gh_event_first_visit_key(profile->event, component, i, p, frame))
      return 0;
    continue;
  }
  if (profile->event == 0x6b) {
    if (component == 6 && p[3])
      return 0;
    if (component == 7 && p[3] != i)
      return 0;
    if (component == 14) {
      /* Camera cut, light type, light ID. The seventh cut sends ID 2 first. */
      static const uint16_t light[] = {0x021, 0x022, 0x023, 0x121, 0x221, 0x222, 0x223, 0x321, 0x421, 0x422,
                                       0x423, 0x511, 0x512, 0x611, 0x612, 0x712, 0x711, 0x821, 0x822, 0x823,
                                       0x921, 0x922, 0xa21, 0xa22, 0xa23, 0xb11, 0xb22, 0xc21, 0xc02};
      if (frame || i >= sizeof(light) / sizeof(*light) ||
          light[i] != ((unsigned)p[3] << 8 | (unsigned)p[14] << 4 | gh_event_authored_half(p + 16)))
        return 0;
    }
  }
  if (profile->event == 0x6c || profile->event == 0x8b) {
    if (component == 6 && p[3])
      return 0;
    if (component == 7 && p[3] != i)
      return 0;
    if (component == 14 && (p[3] != i / 3 || gh_event_authored_half(p + 16) != i % 3 + 1))
      return 0;
  }
  unsigned mode=gh_event_authored_word(p+8);
  if(component==14){
   if(!gh_boss_track_light(profile->event,p))return 0;
  }else if(component==10){
    if (profile->event == 0x6b) {
      if (p[3] != 12 || frame || mode != 0x200000u)
        return 0;
    } else if (profile->event == 0x6c) {
      if (p[3] || frame || mode != 0x10000000u)
        return 0;
    } else if (profile->event == 0x32) {
      if (p[3] != (i ? 4 : 0) || frame || mode != (i ? 2u : 0x00200002u))
        return 0;
    } else if (profile->event == 0x8a) {
      if (p[3] || frame || mode != 2u)
        return 0;
    } else if (profile->event == 0x33) {
      if (p[3] != (i ? 13 : 0) || frame != (i ? 101 : 0) || mode != (i ? 0x50000002u : 0x30000002u))
        return 0;
    } else if (profile->event == 0x25) {
      if (p[3] || frame != i * 75 || mode != (i << 30))
        return 0;
    } else if (frame || p[3] != (i ? 10 : 0) ||
               mode != (i || profile->event == 0x18 ? 0x60000000u : 0x20000000u))
      return 0;
  }else if(profile->event==0x33){
   if(mode>1&&!(component==7&&mode==2&&p[3]==12&&!frame))return 0;
  }else if(profile->event==0x25&&component==7){
   if(mode>1)return 0;
  }else if(profile->event==0x8b&&component==7){
   if(mode!=i||frame)return 0;
  }else if(mode||frame)return 0;
 }
 return 1;
}
static inline int gh_ev21_track_valid(unsigned component,const gh_event_sequence_view*t)
{
 if(!t)return 0;
 if(component==5){
  static const uint32_t keys[][3]={
   {0x0000ffffu,0x00000000u,0x00000000u},
   {0x0a00ffffu,0x00000000u,0x00000102u},
  };
  if(!t->records||t->count!=2||t->stride!=96||t->bytes!=192)return 0;
  for(unsigned i=0;i<2;i++)for(unsigned j=0;j<3;j++)if(gh_event_authored_word(t->records+i*96+j*4)!=keys[i][j])return 0;
  return 1;
 }
 if(component==6){
  static const uint32_t keys[][3]={
   {0x0000ffffu,0x00000000u,0x00000000u},
   {0x0800ffffu,0x00000000u,0x00000000u},
   {0x0800ffffu,0x00bd0000u,0x00000001u},
   {0x0800ffffu,0x00d10000u,0x00000000u},
   {0x0900ffffu,0x00000000u,0x00000000u},
   {0x0900ffffu,0x000e0000u,0x00000001u},
   {0x0900ffffu,0x00190000u,0x00000000u},
   {0x0a00ffffu,0x00000000u,0x00000000u},
  };
  if(!t->records||t->count!=8||t->stride!=28||t->bytes!=224)return 0;
  for(unsigned i=0;i<8;i++)for(unsigned j=0;j<3;j++)if(gh_event_authored_word(t->records+i*28+j*4)!=keys[i][j])return 0;
  return 1;
 }
 if(component==7){
  static const uint32_t keys[][3]={
   {0x0000ffffu,0x00000000u,0x00000000u},
   {0x0100ffffu,0x00000000u,0x00000000u},
   {0x0200ffffu,0x00000000u,0x00000000u},
   {0x0300ffffu,0x00000000u,0x00000000u},
   {0x0400ffffu,0x00000000u,0x00000000u},
   {0x0500ffffu,0x00000000u,0x00000000u},
   {0x0600ffffu,0x00000000u,0x00000000u},
   {0x0700ffffu,0x00000000u,0x00000000u},
   {0x0800ffffu,0x00000000u,0x00000000u},
   {0x0800ffffu,0x00c70000u,0x00000001u},
   {0x0800ffffu,0x00d80000u,0x00000000u},
   {0x0900ffffu,0x00000000u,0x00000000u},
   {0x0a00ffffu,0x00000000u,0x00000000u},
   {0x0b00ffffu,0x00000000u,0x00000000u},
  };
  if(!t->records||t->count!=14||t->stride!=744||t->bytes!=10416)return 0;
  for(unsigned i=0;i<14;i++)for(unsigned j=0;j<3;j++)if(gh_event_authored_word(t->records+i*744+j*4)!=keys[i][j])return 0;
  return 1;
 }
 if(component==10){
  return !t->count&&!t->stride&&!t->records&&!t->resource_offset&&!t->bytes;
 }
 if(component==14){
  static const uint32_t keys[][5]={
   {0x0000ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000002u},
   {0x0000ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000003u},
   {0x0000ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000001u},
   {0x0100ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000001u},
   {0x0100ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000002u},
   {0x0100ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000003u},
   {0x0200ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000001u},
   {0x0200ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000002u},
   {0x0200ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000003u},
   {0x0300ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000001u},
   {0x0300ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000002u},
   {0x0300ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000003u},
   {0x0400ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000001u},
   {0x0400ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000002u},
   {0x0400ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000003u},
   {0x0500ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000001u},
   {0x0500ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000002u},
   {0x0500ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000003u},
   {0x0600ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000001u},
   {0x0600ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000002u},
   {0x0600ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000003u},
   {0x0700ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000001u},
   {0x0700ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000002u},
   {0x0700ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000003u},
   {0x0800ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000001u},
   {0x0800ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000002u},
   {0x0800ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000003u},
   {0x0800ffffu,0x00bd0000u,0x0000ffffu,0x00020400u,0x00000003u},
   {0x0800ffffu,0x00d10000u,0x0000ffffu,0x00020000u,0x00000003u},
   {0x0900ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000001u},
   {0x0900ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000002u},
   {0x0900ffffu,0x00000000u,0x0000ffffu,0x00020000u,0x00000003u},
   {0x0900ffffu,0x000e0000u,0x0000ffffu,0x00020000u,0x00000001u},
   {0x0900ffffu,0x000e0000u,0x0000ffffu,0x00020000u,0x00000002u},
   {0x0900ffffu,0x000e0000u,0x0000ffffu,0x00020000u,0x00000003u},
   {0x0900ffffu,0x00190000u,0x0000ffffu,0x00020000u,0x00000001u},
   {0x0900ffffu,0x00190000u,0x0000ffffu,0x00020000u,0x00000002u},
   {0x0900ffffu,0x00190000u,0x0000ffffu,0x00020000u,0x00000003u},
   {0x0a00ffffu,0x00000000u,0x0000ffffu,0x01020000u,0x00000001u},
   {0x0a00ffffu,0x00000000u,0x0000ffffu,0x01020000u,0x00000002u},
   {0x0a00ffffu,0x00000000u,0x0000ffffu,0x01020000u,0x00000003u},
   {0x0a00ffffu,0x00000000u,0x0000ffffu,0x02020000u,0x00000004u},
   {0x0a00ffffu,0x00000000u,0x0000ffffu,0x02020000u,0x00000006u},
   {0x0a00ffffu,0x00000000u,0x0000ffffu,0x02020000u,0x00000007u},
   {0x0b00ffffu,0x00000000u,0x0000ffffu,0x00020400u,0x00000001u},
   {0x0b00ffffu,0x00000000u,0x0000ffffu,0x00020400u,0x00000002u},
   {0x0b00ffffu,0x00000000u,0x0000ffffu,0x00020400u,0x00000003u},
   {0x0b00ffffu,0x002a0000u,0x0000ffffu,0x00020400u,0x00000003u},
   {0x0b00ffffu,0x00390000u,0x0000ffffu,0x00020000u,0x00000001u},
   {0x0b00ffffu,0x00390000u,0x0000ffffu,0x00020000u,0x00000002u},
   {0x0b00ffffu,0x00390000u,0x0000ffffu,0x00020000u,0x00000003u},
  };
  if(!t->records||t->count!=51||t->stride!=68||t->bytes!=3468)return 0;
  for(unsigned i=0;i<51;i++)for(unsigned j=0;j<5;j++)if(gh_event_authored_word(t->records+i*68+j*4)!=keys[i][j])return 0;
  return 1;
 }
 return 0;
}
static inline int gh_ev34_track_valid(unsigned component,const gh_event_sequence_view*t)
{
 if(!t)return 0;
 if(component==5){
  static const uint32_t keys[][3]={
   {0x0000ffffu,0x00000000u,0x00000000u},
   {0x0100ffffu,0x00000000u,0x00000000u},
   {0x0200ffffu,0x00000000u,0x00000000u},
   {0x0300ffffu,0x00000000u,0x00000000u},
   {0x0d00ffffu,0x00000000u,0x00000001u},
   {0x0d00ffffu,0x00770000u,0x00000000u},
  };
  if(!t->records||t->count!=6||t->stride!=96||t->bytes!=576)return 0;
  for(unsigned i=0;i<6;i++)for(unsigned j=0;j<3;j++)if(gh_event_authored_word(t->records+i*96+j*4)!=keys[i][j])return 0;
  return 1;
 }
 if(component==6){
  static const uint32_t keys[][3]={
   {0x0000ffffu,0x00000000u,0x00000000u},
   {0x0100ffffu,0x00000000u,0x00000000u},
   {0x0a00ffffu,0x00000000u,0x00000000u},
   {0x0d00ffffu,0x00000000u,0x00000000u},
   {0x1a00ffffu,0x00000000u,0x00000000u},
  };
  if(!t->records||t->count!=5||t->stride!=28||t->bytes!=140)return 0;
  for(unsigned i=0;i<5;i++)for(unsigned j=0;j<3;j++)if(gh_event_authored_word(t->records+i*28+j*4)!=keys[i][j])return 0;
  return 1;
 }
 if(component==7){
  static const uint32_t keys[][3]={
   {0x0000ffffu,0x00000000u,0x00000000u},
   {0x0100ffffu,0x00000000u,0x00000000u},
   {0x0200ffffu,0x00000000u,0x00000000u},
   {0x0300ffffu,0x00000000u,0x00000000u},
   {0x0400ffffu,0x00000000u,0x00000000u},
   {0x0500ffffu,0x00000000u,0x00000000u},
   {0x0600ffffu,0x00000000u,0x00000000u},
   {0x0700ffffu,0x00000000u,0x00000000u},
   {0x0800ffffu,0x00000000u,0x00000000u},
   {0x0900ffffu,0x00000000u,0x00000000u},
   {0x0b00ffffu,0x00000000u,0x00000000u},
   {0x0c00ffffu,0x00000000u,0x00000000u},
   {0x0d00ffffu,0x00000000u,0x00000000u},
   {0x1000ffffu,0x00000000u,0x00000000u},
   {0x1100ffffu,0x00000000u,0x00000000u},
   {0x1400ffffu,0x00000000u,0x00000000u},
   {0x1500ffffu,0x00000000u,0x00000000u},
   {0x1600ffffu,0x00000000u,0x00000000u},
   {0x1700ffffu,0x00000000u,0x00000000u},
   {0x1800ffffu,0x00000000u,0x00000000u},
   {0x1900ffffu,0x00000000u,0x00000000u},
   {0x1a00ffffu,0x00000000u,0x00000000u},
   {0x1b00ffffu,0x00000000u,0x00000000u},
   {0x1c00ffffu,0x00000000u,0x00000000u},
   {0x1d00ffffu,0x00000000u,0x00000000u},
   {0x1e00ffffu,0x00000000u,0x00000000u},
   {0x1f00ffffu,0x00000000u,0x00000000u},
   {0x2000ffffu,0x00000000u,0x00000000u},
   {0x2100ffffu,0x00000000u,0x00000000u},
   {0x2200ffffu,0x00000000u,0x00000000u},
  };
  if(!t->records||t->count!=30||t->stride!=744||t->bytes!=22320)return 0;
  for(unsigned i=0;i<30;i++)for(unsigned j=0;j<3;j++)if(gh_event_authored_word(t->records+i*744+j*4)!=keys[i][j])return 0;
  return 1;
 }
 if(component==10){
  static const uint32_t keys[][3]={
   {0x0000ffffu,0x00000000u,0x50000002u},
   {0x0d00ffffu,0x00000000u,0x60200000u},
   {0x0e00ffffu,0x00000000u,0x60200002u},
   {0x1600ffffu,0x00000000u,0x60200000u},
   {0x1700ffffu,0x00000000u,0x60200002u},
  };
  if(!t->records||t->count!=5||t->stride!=40||t->bytes!=200)return 0;
  for(unsigned i=0;i<5;i++)for(unsigned j=0;j<3;j++)if(gh_event_authored_word(t->records+i*40+j*4)!=keys[i][j])return 0;
  return 1;
 }
 if(component==14){
  static const uint32_t keys[][5]={
   {0x0000ffffu,0x00000000u,0x00000000u,0x01020100u,0x00000001u},
   {0x0000ffffu,0x00000000u,0x00000000u,0x01020100u,0x00000002u},
   {0x0000ffffu,0x00000000u,0x00000000u,0x01020100u,0x00000003u},
   {0x0000ffffu,0x00000000u,0x00000000u,0x02020100u,0x00000004u},
   {0x0000ffffu,0x00000000u,0x00000000u,0x02020100u,0x00000005u},
   {0x0000ffffu,0x00000000u,0x00000000u,0x02020100u,0x00000006u},
   {0x0100ffffu,0x00000000u,0x00000000u,0x00020500u,0x00000001u},
   {0x0100ffffu,0x00000000u,0x00000000u,0x00020500u,0x00000002u},
   {0x0100ffffu,0x00000000u,0x00000000u,0x00020500u,0x00000003u},
   {0x0100ffffu,0x001b0000u,0x00000000u,0x00020500u,0x00000001u},
   {0x0100ffffu,0x001b0000u,0x00000000u,0x00020500u,0x00000002u},
   {0x0100ffffu,0x001b0000u,0x00000000u,0x00020500u,0x00000003u},
   {0x0100ffffu,0x00540000u,0x00000000u,0x00020100u,0x00000003u},
   {0x0100ffffu,0x00540000u,0x00000000u,0x00020500u,0x00000002u},
   {0x0100ffffu,0x00540000u,0x00000000u,0x00020500u,0x00000001u},
   {0x0200ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x0200ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x0200ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x0300ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x0300ffffu,0x00000000u,0x00000000u,0x00020900u,0x00000002u},
   {0x0300ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x0400ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x0400ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x0400ffffu,0x00000000u,0x00000000u,0x00020900u,0x00000003u},
   {0x0500ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x0500ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x0500ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x0600ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x0600ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x0600ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x0700ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x0700ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x0700ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x0800ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x0800ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x0800ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x0900ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x0900ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x0900ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x0a00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x0a00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x0a00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x0b00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x0b00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x0b00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x0c00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x0c00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x0c00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x0d00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x0d00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x0d00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x0d00ffffu,0x00af0000u,0x00000000u,0x00020100u,0x00000001u},
   {0x0d00ffffu,0x00af0000u,0x00000000u,0x00020100u,0x00000002u},
   {0x0d00ffffu,0x00af0000u,0x00000000u,0x00020100u,0x00000003u},
   {0x0e00ffffu,0x00000000u,0x00000000u,0x00020500u,0x00000002u},
   {0x0e00ffffu,0x00000000u,0x00000000u,0x00020500u,0x00000001u},
   {0x0e00ffffu,0x00000000u,0x00000000u,0x00020500u,0x00000003u},
   {0x0e00ffffu,0x00340000u,0x00000000u,0x00020500u,0x00000002u},
   {0x0e00ffffu,0x00340000u,0x00000000u,0x00020500u,0x00000003u},
   {0x0e00ffffu,0x00340000u,0x00000000u,0x00020500u,0x00000001u},
   {0x0e00ffffu,0x00750000u,0x00000000u,0x00020500u,0x00000002u},
   {0x0e00ffffu,0x00750000u,0x00000000u,0x00020500u,0x00000003u},
   {0x0e00ffffu,0x00750000u,0x00000000u,0x00020500u,0x00000001u},
   {0x0e00ffffu,0x00a50000u,0x00000000u,0x00020100u,0x00000001u},
   {0x0e00ffffu,0x00a50000u,0x00000000u,0x00020100u,0x00000003u},
   {0x0e00ffffu,0x00a50000u,0x00000000u,0x00020100u,0x00000002u},
   {0x0f00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x0f00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x0f00ffffu,0x00000000u,0x00000000u,0x00020500u,0x00000001u},
   {0x0f00ffffu,0x001e0000u,0x00000000u,0x00020100u,0x00000001u},
   {0x1000ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x1000ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x1000ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x1100ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x1100ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x1100ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x1200ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x1200ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x1200ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x1300ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x1300ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x1300ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x1400ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x1400ffffu,0x00000000u,0x00000000u,0x00020500u,0x00000003u},
   {0x1400ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x1400ffffu,0x00270000u,0x00000000u,0x00020100u,0x00000003u},
   {0x1500ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x1500ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x1500ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x1600ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x1600ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x1600ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x1700ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x1700ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x1700ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x1800ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x1800ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x1800ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x1900ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x1900ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x1900ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x1a00ffffu,0x00000000u,0x00000000u,0x00020500u,0x00000001u},
   {0x1a00ffffu,0x00000000u,0x00000000u,0x00020500u,0x00000002u},
   {0x1a00ffffu,0x00000000u,0x00000000u,0x00020500u,0x00000003u},
   {0x1a00ffffu,0x002b0000u,0x00000000u,0x00020100u,0x00000003u},
   {0x1a00ffffu,0x002b0000u,0x00000000u,0x00020100u,0x00000001u},
   {0x1a00ffffu,0x002b0000u,0x00000000u,0x00020100u,0x00000002u},
   {0x1b00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x1b00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x1b00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x1c00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x1c00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x1c00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x1d00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x1d00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x1d00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x1d00ffffu,0x00450000u,0x00000000u,0x00020500u,0x00000003u},
   {0x1d00ffffu,0x00450000u,0x00000000u,0x00020500u,0x00000002u},
   {0x1d00ffffu,0x00750000u,0x00000000u,0x00020100u,0x00000003u},
   {0x1d00ffffu,0x00750000u,0x00000000u,0x00020100u,0x00000002u},
   {0x1e00ffffu,0x00000000u,0x00000000u,0x00020500u,0x00000001u},
   {0x1e00ffffu,0x00000000u,0x00000000u,0x00020500u,0x00000002u},
   {0x1e00ffffu,0x00000000u,0x00000000u,0x00020500u,0x00000003u},
   {0x1e00ffffu,0x001a0000u,0x00000000u,0x00020500u,0x00000001u},
   {0x1e00ffffu,0x001a0000u,0x00000000u,0x00020500u,0x00000002u},
   {0x1e00ffffu,0x001a0000u,0x00000000u,0x00020500u,0x00000003u},
   {0x1e00ffffu,0x002c0000u,0x00000000u,0x00020100u,0x00000003u},
   {0x1e00ffffu,0x002c0000u,0x00000000u,0x00020100u,0x00000002u},
   {0x1e00ffffu,0x002c0000u,0x00000000u,0x00020100u,0x00000001u},
   {0x1f00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x1f00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x1f00ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x2000ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x2000ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x2000ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x2100ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x2100ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x2100ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
   {0x2200ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000001u},
   {0x2200ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000002u},
   {0x2200ffffu,0x00000000u,0x00000000u,0x00020100u,0x00000003u},
  };
  if(!t->records||t->count!=141||t->stride!=68||t->bytes!=9588)return 0;
  for(unsigned i=0;i<141;i++)for(unsigned j=0;j<5;j++)if(gh_event_authored_word(t->records+i*68+j*4)!=keys[i][j])return 0;
  return 1;
 }
 return 0;
}
static inline int gh_event_authored_track_domain(unsigned event,unsigned cameras,unsigned component,const gh_event_sequence_view *track)
{
 if(!track||!gh_event_authored_camera_count(event)||cameras!=gh_event_authored_camera_count(event))return 0;
 /* Exact fingerprints of the supplied original event records. Native
  * consumers still evaluate mounted light/filter payloads in order. */
 if (event == 0x5d || event == 0x5e || event == 0x5f ||
     event == 0x23 || event == 0x24 || event == 0x27 || event == 0x28 || event == 0x30 || event == 0x31 ||
     event == 0x19 || event == 0x20 || event == 0x16 || event == 0x15 || event == 0x2d || event == 0x4c || event == 0x6f || event == 0x36 ||
     event == 0x37 || event == 0x4a || event == 0x4b || event == 0x5a || event == 0x5b) {
   static const struct {
     unsigned event, component, count, stride;
     uint32_t hash;
   } rows[] = {/* Factory fights: light, filter and layer tracks from the mounted DATs. */
               {0x27, 5, 2, 96, 0x956289bdu},
               {0x27, 6, 1, 28, 0x6fef0f84u},
               {0x27, 7, 12, 744, 0x59d4d922u},
               {0x27, 10, 8, 40, 0xbac924a5u},
               {0x27, 14, 27, 68, 0x9ddb25efu},
               {0x30, 5, 4, 96, 0x55503e1au},
               {0x30, 6, 3, 28, 0x5cbdcb44u},
               {0x30, 7, 8, 744, 0xc12ef008u},
               {0x30, 10, 0, 0, 0x811c9dc5u},
               {0x30, 14, 24, 68, 0x0b4d8d46u},
               {0x31, 5, 0, 0, 0x811c9dc5u},
               {0x31, 6, 2, 28, 0xca3128a3u},
               {0x31, 7, 3, 744, 0xfa7374e2u},
               {0x31, 10, 0, 0, 0x811c9dc5u},
               {0x31, 14, 9, 68, 0x016ee0a8u},
               {0x28, 5, 1, 96, 0x7d36086eu},
               {0x28, 6, 1, 28, 0x27026818u},
               {0x28, 7, 14, 744, 0x314202a0u},
               {0x28, 10, 5, 40, 0xe75eeee6u},
               {0x28, 14, 57, 68, 0x7fb36767u},
               {0x23, 5, 1, 96, 0x3373d498u},
               {0x23, 6, 3, 28, 0x96413757u},
               {0x23, 7, 16, 744, 0x39ecbb75u},
               {0x23, 10, 4, 40, 0x19c8ee48u},
               {0x23, 14, 42, 68, 0x433031d8u},
               {0x24, 4, 1, 44, 0xd186c518u},
               {0x24, 5, 4, 96, 0xd722f653u},
               {0x24, 6, 4, 28, 0x4f251472u},
               {0x24, 7, 14, 744, 0xb4509a41u},
               {0x24, 10, 1, 40, 0x3d45dd6bu},
               {0x24, 14, 42, 68, 0x3fa6cc82u},
               {0x19, 5, 1, 96, 0x3373d498u},
               {0x19, 6, 5, 28, 0xf3ef7e9eu},
               {0x19, 7, 18, 744, 0x3d517e8fu},
               {0x19, 10, 7, 40, 0xc304fefbu},
               {0x19, 14, 60, 68, 0x5e25270eu},
               {0x20, 5, 7, 96, 0x6fc424c7u},
               {0x20, 6, 4, 28, 0x4d382514u},
               {0x20, 7, 20, 744, 0x2478b818u},
               {0x20, 10, 5, 40, 0xe916d1dcu},
               {0x20, 14, 54, 68, 0x826ac40eu},
               {0x5d, 5, 0, 0, 0x811c9dc5u},
               {0x5d, 6, 1, 28, 0x9de90db5u},
               {0x5d, 7, 0, 0, 0x811c9dc5u},
               {0x5d, 10, 1, 40, 0x0d032c2bu},
               {0x5d, 14, 20, 68, 0xb416c0b7u},
               {0x5e, 5, 1, 96, 0x418bdb73u},
               {0x5e, 6, 1, 28, 0xb9ec1730u},
               {0x5e, 7, 6, 744, 0x84000e8au},
               {0x5e, 10, 1, 40, 0x0d032c2bu},
               {0x5e, 14, 21, 68, 0xb7c1bd02u},
               {0x5f, 5, 0, 0, 0x811c9dc5u},
               {0x5f, 6, 1, 28, 0x3801e435u},
               {0x5f, 7, 2, 744, 0xfec257efu},
               {0x5f, 10, 1, 40, 0x0d032c2bu},
               {0x5f, 14, 6, 68, 0x3e2537b6u},
               {0x36, 5, 10, 96, 0x36e712edu},
               {0x36, 6, 6, 28, 0xbda68402u},
               {0x36, 7, 9, 744, 0x26497da6u},
               {0x36, 10, 1, 40, 0xac5b59cbu},
               {0x36, 14, 31, 68, 0xa00ee1c9u},
               {0x37, 5, 1, 96, 0xcbfef1beu},
               {0x37, 6, 1, 28, 0xd9259000u},
               {0x37, 7, 8, 744, 0x99272d5du},
               {0x37, 10, 0, 0, 0x811c9dc5u},
               {0x37, 14, 113, 68, 0xc9dfbdb0u},
               {0x4a, 5, 0, 0, 0x811c9dc5u},
               {0x4a, 6, 1, 28, 0x33a8bc2du},
               {0x4a, 7, 8, 744, 0x685616a4u},
               {0x4a, 10, 1, 40, 0x16a5a2dbu},
               {0x4a, 14, 30, 68, 0x9594343au},
               {0x4b, 5, 2, 96, 0x92ca83d9u},
               {0x4b, 6, 1, 28, 0xf6390642u},
               {0x4b, 7, 8, 744, 0x489d9a32u},
               {0x4b, 10, 2, 40, 0xe092291au},
               {0x4b, 14, 54, 68, 0x7d2ce02fu},
               /* Supplied EV15.DAT SHA256 495788c1a70f6bbb1e6ac34879e29f0ce7b7989375ea59827db5bcda57e5a643.
                * Keep complete original payload fingerprints. Existing native
                * side-track bodies evaluate the mounted parameters in order. */
               /* EV16.DAT SHA256 2b659ab06aca2bb2352832dc33f8431e82c329a11f1e8ff9c4193942626e52be.
                * All mounted side-track bytes are verified before native play. */
               {22, 5, 7, 96, 0x6d42572au},
               {22, 6, 1, 28, 0xb6037212u},
               {22, 7, 8, 744, 0x4220e7f8u},
               {22, 10, 3, 40, 0x1d29f371u},
               {22, 14, 24, 68, 0xff39608du},
               {21, 5, 10, 96, 0x85789993u},
               {21, 6, 1, 28, 0x751f9935u},
               {21, 7, 22, 744, 0x7de3c705u},
               {21, 10, 1, 40, 0x29f5c023u},
               {21, 14, 54, 68, 0xcd3fb6adu},
               {45, 5, 0, 0, 0x811c9dc5u},
               {45, 6, 1, 28, 0x4a38ed86u},
               {45, 7, 1, 744, 0x213f029au},
               {45, 10, 0, 0, 0x811c9dc5u},
               {45, 14, 6, 68, 0x7ae720e6u},
               {76, 5, 0, 0, 0x811c9dc5u},
               {76, 6, 1, 28, 0x3ff5b4eau},
               {76, 7, 9, 744, 0xcd9c840fu},
               {76, 10, 0, 0, 0x811c9dc5u},
               {76, 14, 31, 68, 0x4d87bcaau},
               {111, 5, 0, 0, 0x811c9dc5u},
               {111, 6, 1, 28, 0x2ba99e4au},
               {111, 7, 0, 0, 0x811c9dc5u},
               {111, 10, 0, 0, 0x811c9dc5u},
               {111, 14, 21, 68, 0x76784be5u},
               {90, 5, 1, 96, 0x5a027550u},
               {90, 6, 1, 28, 0xb6a0d7d4u},
               {90, 7, 9, 744, 0xea7b8c9fu},
               {90, 10, 1, 40, 0xc11cf463u},
               {90, 14, 28, 68, 0x97608164u},
               {91, 5, 0, 0, 0x811c9dc5u},
               {91, 6, 1, 28, 0x3a9e5a1au},
               {91, 7, 5, 744, 0xabc97e99u},
               {91, 10, 1, 40, 0xc11cf463u},
               {91, 14, 15, 68, 0x076b508eu}};
   for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
     if (rows[i].event == event && rows[i].component == component) {
       if (track->count != rows[i].count || track->stride != rows[i].stride ||
           track->bytes != track->count * track->stride)
         return 0;
       if (track->bytes && !track->records)
         return 0;
       uint32_t hash = 2166136261u;
       for (size_t j = 0; j < track->bytes; j++)
         hash = (hash ^ track->records[j]) * 16777619u;
       return hash == rows[i].hash;
     }
   return 0;
 }
 if(event==0x21)return gh_ev21_track_valid(component,track);
 if(event==0x34)return gh_ev34_track_valid(component,track);
 const gh_boss_track_profile *boss=gh_boss_track_lookup(event);
 if(boss)return gh_boss_track_valid(boss,component,track);
 const gh_event_authored_key *keys=NULL;size_t count=0,stride=0;
 if(event==3){
  if(component==5){
 stride=96;
  }
  if(component==6){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows); stride=28;
  }
  if(component==7){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},{2,0,0,0,0,0},{3,0,0,0,0,0},{4,1,0,0,0,0},{4,1,0,0,0,60},
    {4,1,0,0,0,68},{4,1,0,0,0,85},{4,0,0,0,0,106},{5,0,0,0,0,0},{5,1,0,0,0,105},
    {5,0,0,0,0,127},{6,0,0,0,0,0},{7,0,0,0,0,0},{8,0,0,0,0,0},{9,0,0,0,0,0},
    {10,0,0,0,0,0},{10,1,0,0,0,62},{10,0,0,0,0,72},{11,0,0,0,0,0},{11,0,0,0,0,82},
    {11,0,0,0,0,93},{12,0,0,0,0,0},{13,0,0,0,0,0},{14,0,0,0,0,0},{15,0,0,0,0,0},
    {16,0,0,0,0,0},{17,0,0,0,0,0},{18,0,0,0,0,0},{19,0,0,0,0,0},{20,0,0,0,0,0},
    {21,0,0,0,0,0},{22,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows); stride=744;
  }
  if(component==10){
 stride=40;
  }
  if(component==14){
   static const gh_event_authored_key rows[]={
    {0,0,1,2,1,0},{0,0,1,2,2,0},{0,0,1,2,3,0},{1,0,1,2,1,0},{1,0,1,2,2,0},
    {1,0,1,2,3,0},{2,0,1,2,1,0},{2,0,1,2,2,0},{2,0,1,2,3,0},{2,0,8,2,4,0},
    {3,0,1,2,1,0},{3,0,1,2,2,0},{3,0,1,2,3,0},{4,0,1,2,1,0},{4,0,1,2,2,0},
    {4,0,1,2,3,0},{5,0,1,2,1,0},{5,0,1,2,2,0},{5,0,1,2,3,0},{6,0,0,2,1,0},
    {6,0,0,2,2,0},{6,0,0,2,3,0},{6,0,8,2,4,0},{15,0,1,2,1,0},{15,0,1,2,2,0},
    {15,0,1,2,3,0},{15,0,8,2,4,0},{16,0,1,2,1,0},{16,0,1,2,2,0},{16,0,1,2,3,0},
    {16,0,8,2,4,0},{17,0,1,2,1,0},{17,0,1,2,2,0},{17,0,1,2,3,0},{18,0,1,2,1,0},
    {18,0,1,2,2,0},{18,0,8,2,4,0},{19,0,1,2,1,0},{19,0,1,2,2,0},{19,0,1,2,3,0},
    {20,0,1,2,1,0},{20,0,1,2,2,0},{20,0,1,2,3,0},{21,0,1,2,1,0},{21,0,1,2,2,0},
    {21,0,1,2,3,0},{21,0,8,2,4,0},{22,0,1,2,1,0},{22,0,1,2,2,0},{22,0,1,2,3,0},
    {22,0,8,2,4,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows); stride=68;
  }
 }
 if(event==9){
  if(component==5){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},{1,0,0,0,0,0},{2,0,0,0,0,0},{3,0,0,0,0,0},{4,0,0,0,0,0},
    {5,0,0,0,0,0},{6,0,0,0,0,0},{7,0,0,0,0,0},{8,0,0,0,0,0},{9,0,0,0,0,0},
    {10,0,0,0,0,0},{11,0,0,0,0,0},{12,0,0,0,0,0},{13,0,0,0,0,0},{14,0,0,0,0,0},
    {15,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows); stride=96;
  }
  if(component==6){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows); stride=28;
  }
  if(component==7){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},{1,0,0,0,0,0},{2,0,0,0,0,0},{3,0,0,0,0,0},{4,0,0,0,0,0},
    {5,0,0,0,0,0},{6,0,0,0,0,0},{7,0,0,0,0,0},{8,0,0,0,0,0},{9,0,0,0,0,0},
    {10,0,0,0,0,0},{11,0,0,0,0,0},{12,0,0,0,0,0},{13,0,0,0,0,0},{14,0,0,0,0,0},
    {16,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows); stride=744;
  }
  if(component==10){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows); stride=40;
  }
  if(component==14){
   static const gh_event_authored_key rows[]={
    {0,0,1,2,1,0},{0,0,1,2,2,0},{1,0,1,2,1,0},{1,0,1,2,2,0},{1,0,1,2,3,0},
    {2,0,1,2,1,0},{2,0,1,2,3,0},{2,0,1,2,2,0},{3,0,1,2,1,0},{3,0,1,2,2,0},
    {3,0,1,2,3,0},{4,0,1,2,1,0},{4,0,1,2,2,0},{4,0,1,2,3,0},{5,0,1,2,1,0},
    {5,0,1,2,2,0},{5,0,1,2,3,0},{6,0,1,2,1,0},{6,0,1,2,2,0},{6,0,1,2,3,0},
    {7,0,1,2,1,0},{7,0,1,2,3,0},{7,0,1,2,2,0},{8,0,1,2,1,0},{8,0,1,2,2,0},
    {8,0,1,2,3,0},{9,0,1,2,1,0},{9,0,1,2,2,0},{9,0,1,2,3,0},{10,0,0,2,1,0},
    {10,0,0,2,2,0},{10,0,0,2,3,0},{11,0,1,2,1,0},{11,0,1,2,2,0},{11,0,1,2,3,0},
    {12,0,1,2,1,0},{12,0,1,2,2,0},{12,0,1,2,3,0},{13,0,1,2,1,0},{13,0,1,2,2,0},
    {13,0,1,2,3,0},{14,0,1,2,1,0},{14,0,1,2,2,0},{14,0,1,2,3,0},{15,0,1,2,1,0},
    {15,0,1,2,2,0},{15,0,1,2,3,0},{16,0,1,2,1,0},{16,0,1,2,2,0},{16,0,1,2,3,0},
    {17,0,1,2,2,0},{17,0,0,2,3,0},{17,0,0,2,1,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows); stride=68;
  }
 }
 if(event==16){
  if(component==5){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows); stride=96;
  }
  if(component==6){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows); stride=28;
  }
  if(component==7){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},{1,0,0,0,0,0},{2,0,0,0,0,0},{3,0,0,0,0,0},{4,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows); stride=744;
  }
  if(component==10){
   static const gh_event_authored_key rows[]={
    {3,0,0,0,0,0},{3,0,0,0,0,49},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows); stride=40;
  }
  if(component==14){
   static const gh_event_authored_key rows[]={
    {0,0,0,2,1,0},{0,0,0,2,2,0},{0,0,0,2,3,0},{1,0,0,2,1,0},{1,0,0,2,2,0},
    {1,0,0,2,3,0},{2,0,0,2,1,0},{2,0,0,2,2,0},{2,0,0,2,3,0},{3,0,0,2,1,0},
    {3,0,0,2,2,0},{3,0,0,2,3,0},{4,0,0,2,1,0},{4,0,0,2,2,0},{4,0,0,2,3,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows); stride=68;
  }
 }
 if(event==17){
  if(component==5){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},{3,0,0,0,0,0},{4,0,0,0,0,0},{5,0,0,0,0,0},{6,0,0,0,0,0},
    {7,0,0,0,0,0},{8,0,0,0,0,0},{9,0,0,0,0,0},{10,0,0,0,0,0},{11,0,0,0,0,0},
    {12,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows); stride=96;
  }
  if(component==6){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows); stride=28;
  }
  if(component==7){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},{1,0,0,0,0,0},{2,0,0,0,0,0},{4,0,0,0,0,0},{5,0,0,0,0,0},
    {6,0,0,0,0,0},{7,1,0,0,0,0},{8,0,0,0,0,0},{9,0,0,0,0,0},{10,1,0,0,0,0},
    {10,0,0,0,0,178},{11,0,0,0,0,0},{12,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows); stride=744;
  }
  if(component==10){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},{1,0,0,0,0,0},{4,0,0,0,0,0},{5,0,0,0,0,0},{8,0,0,0,0,0},
    {9,0,0,0,0,0},{11,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows); stride=40;
  }
  if(component==14){
   static const gh_event_authored_key rows[]={
    {0,0,1,2,1,0},{0,0,1,2,2,0},{0,0,1,2,3,0},{1,0,1,2,1,0},{1,0,1,2,2,0},
    {1,0,1,2,3,0},{2,0,1,2,1,0},{2,0,1,2,2,0},{2,0,1,2,3,0},{3,0,1,2,1,0},
    {3,0,1,2,2,0},{3,0,1,2,3,0},{4,0,1,2,1,0},{4,0,1,2,2,0},{4,0,1,2,3,0},
    {5,0,1,2,1,0},{5,0,1,2,2,0},{5,0,1,2,3,0},{6,0,1,2,1,0},{6,0,1,2,2,0},
    {6,0,1,2,3,0},{7,0,1,2,1,0},{7,0,1,2,2,0},{7,0,1,2,3,0},{8,0,1,2,1,0},
    {8,0,1,2,2,0},{8,0,1,2,3,0},{9,0,17,2,1,0},{9,0,1,2,2,0},{9,0,1,2,3,0},
    {10,0,1,2,1,0},{10,0,1,2,2,0},{10,0,1,2,3,0},{11,0,1,2,1,0},{11,0,1,2,2,0},
    {11,0,1,2,3,0},{12,0,1,2,1,0},{12,0,1,2,2,0},{12,0,1,2,3,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows); stride=68;
  }
 }
 if(event==18){
  if(component==5){
 stride=96;
  }
  if(component==6){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows); stride=28;
  }
  if(component==7){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},{1,0,0,0,0,0},{2,0,0,0,0,0},{3,0,0,0,0,0},{4,0,0,0,0,0},
    {5,0,0,0,0,0},{6,0,0,0,0,0},{7,0,0,0,0,0},{8,0,0,0,0,0},{9,0,0,0,0,0},
    {10,0,0,0,0,0},{12,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows); stride=744;
  }
  if(component==10){
 stride=40;
  }
  if(component==14){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,1,0},{0,0,0,0,2,0},{0,0,0,0,3,0},{1,0,4,0,1,0},{1,0,0,0,2,0},
    {1,0,0,0,3,0},{1,0,0,0,1,84},{2,0,1,0,1,0},{2,0,1,0,2,0},{2,0,1,0,3,0},
    {3,0,1,0,1,0},{3,0,1,0,2,0},{3,0,1,0,3,0},{4,0,1,0,1,0},{4,0,1,0,2,0},
    {4,0,1,0,3,0},{5,0,1,0,1,0},{5,0,1,0,2,0},{5,0,1,0,3,0},{6,0,5,0,1,0},
    {6,0,1,0,2,0},{6,0,5,0,3,0},{6,0,1,0,1,21},{6,0,1,0,3,21},{7,0,1,0,1,0},
    {7,0,1,0,2,0},{7,0,1,0,3,0},{7,0,5,0,1,84},{7,0,1,0,1,105},{8,0,1,2,1,0},
    {8,0,1,2,2,0},{8,0,1,2,3,0},{9,0,1,0,1,0},{9,0,1,0,2,0},{9,0,1,0,3,0},
    {10,0,1,0,1,0},{10,0,1,0,2,0},{10,0,1,0,3,0},{11,0,4,2,1,0},{11,0,4,2,2,0},
    {11,0,4,2,3,0},{11,0,0,2,1,56},{11,0,0,2,2,56},{11,0,4,2,3,56},{11,0,0,2,3,79},
    {12,0,0,0,1,0},{12,0,0,0,2,0},{12,0,0,0,3,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows); stride=68;
  }
 }
 if(event==0x3a){
  if(component==5){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},{1,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows);
   stride=96;
  }
  if(component==6){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},{1,0,0,0,0,0},{2,0,0,0,0,0},{3,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows);
   stride=28;
  }
  if(component==7){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},{1,0,0,0,0,0},{2,0,0,0,0,0},{3,0,0,0,0,0},{4,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows);
   stride=744;
  }
  if(component==10){
   static const gh_event_authored_key rows[]={
    {1,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows);
   stride=40;
  }
  if(component==14){
   static const gh_event_authored_key rows[]={
    {0,0,1,2,1,0},{0,0,1,2,2,0},{0,0,1,2,3,0},{1,0,1,0,1,0},{1,0,0,2,2,0},
    {1,0,0,2,3,0},{1,0,0,0,4,0},{2,0,1,2,1,0},{2,0,1,2,2,0},{2,0,1,2,3,0},
    {3,0,0,0,1,0},{3,0,0,2,2,0},{3,0,0,2,3,0},{4,0,0,2,1,0},{4,0,0,2,2,0},
    {4,0,0,2,3,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows);
   stride=68;
  }
 }
 if(event==0x13){
  if(component==5){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},{1,0,0,0,0,0},{8,0,0,0,0,0},{14,0,0,0,0,0},{16,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows);
   stride=96;
  }
  if(component==6){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows);
   stride=28;
  }
  if(component==7){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},{1,0,0,0,0,0},{4,0,0,0,0,0},{5,0,0,0,0,0},{6,0,0,0,0,0},
    {7,0,0,0,0,0},{8,0,0,0,0,0},{9,0,0,0,0,0},{10,0,0,0,0,0},{12,0,0,0,0,0},
    {14,0,0,0,0,0},{16,0,0,0,0,0},{17,0,0,0,0,0},{18,1,0,0,0,0},{18,1,0,0,0,121},
    {18,0,0,0,0,142},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows);
   stride=744;
  }
  if(component==10){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},{4,0,0,0,0,0},{5,0,0,0,0,0},{9,0,0,0,0,0},{18,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows);
   stride=40;
  }
  if(component==14){
   static const gh_event_authored_key rows[]={
    {0,0,1,2,1,0},{0,0,1,2,2,0},{0,0,1,2,3,0},{1,0,1,2,1,0},{1,0,1,2,2,0},
    {1,0,1,2,3,0},{2,0,1,2,1,0},{2,0,1,2,2,0},{2,0,1,2,3,0},{3,0,1,2,1,0},
    {3,0,1,2,2,0},{3,0,1,2,3,0},{4,0,1,2,1,0},{4,0,1,2,2,0},{4,0,1,2,3,0},
    {5,0,1,2,1,0},{5,0,1,2,2,0},{5,0,1,2,3,0},{6,0,1,2,1,0},{6,0,1,2,2,0},
    {6,0,1,2,3,0},{7,0,1,2,1,0},{7,0,1,2,2,0},{7,0,1,2,3,0},{8,0,1,2,1,0},
    {8,0,1,2,2,0},{8,0,1,2,3,0},{9,0,1,2,1,0},{9,0,1,2,2,0},{9,0,1,2,3,0},
    {10,0,1,2,1,0},{10,0,1,2,2,0},{10,0,1,2,3,0},{11,0,1,2,1,0},{11,0,1,2,2,0},
    {11,0,1,2,3,0},{12,0,1,2,1,0},{12,0,1,2,2,0},{12,0,1,2,3,0},{13,0,1,2,1,0},
    {13,0,1,2,2,0},{13,0,1,2,3,0},{14,0,1,2,1,0},{14,0,1,2,2,0},{14,0,1,2,3,0},
    {15,0,0,1,1,0},{15,0,0,1,2,0},{16,0,1,2,1,0},{16,0,1,2,2,0},{16,0,1,2,3,0},
    {17,0,1,2,1,0},{17,0,1,2,2,0},{17,0,1,2,3,0},{18,0,1,2,2,0},{18,0,1,2,3,0},
    {18,0,1,2,1,0},{18,0,5,2,2,122},{18,0,5,2,3,122},{18,0,5,2,1,122},{18,0,1,2,2,134},
    {18,0,1,2,3,134},{18,0,1,2,1,134},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows);
   stride=68;
  }
 }
 if(event==0x2b){
  if(component==5){
   stride=96;
  }
  if(component==6){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows);
   stride=28;
  }
  if(component==7){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},{1,0,0,0,0,0},{2,0,0,0,0,0},{3,0,0,0,0,0},{4,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows);
   stride=744;
  }
  if(component==10){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},{5,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows);
   stride=40;
  }
  if(component==14){
   static const gh_event_authored_key rows[]={
    {0,0,1,2,1,0},{0,0,1,2,2,0},{0,0,1,2,3,0},{1,0,5,2,1,0},{1,0,5,2,2,0},
    {1,0,5,2,3,0},{1,0,1,2,1,125},{1,0,1,2,2,125},{1,0,1,2,3,125},{2,0,1,2,1,0},
    {2,0,1,2,2,0},{2,0,1,2,3,0},{3,0,1,2,1,0},{3,0,1,2,2,0},{3,0,1,2,3,0},
    {4,0,1,2,3,0},{4,0,1,2,1,0},{4,0,1,2,2,0},{5,0,1,2,3,0},{5,0,1,2,1,0},
    {5,0,1,2,2,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows);
   stride=68;
  }
 }
 if(event==0x14){
  if(component==5){
   stride=96;
  }
  if(component==6){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows);
   stride=28;
  }
  if(component==7){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},{1,0,0,0,0,0},{2,0,0,0,0,0},{3,0,0,0,0,0},{4,0,0,0,0,0},
    {5,0,0,0,0,0},{6,0,0,0,0,0},{7,0,0,0,0,0},{8,0,0,0,0,0},{9,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows);
   stride=744;
  }
  if(component==10){
   static const gh_event_authored_key rows[]={
    {0,0,0,0,0,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows);
   stride=40;
  }
  if(component==14){
   static const gh_event_authored_key rows[]={
    {0,0,1,0,2,0},{0,0,1,2,3,0},{0,0,1,0,1,0},{1,0,1,0,3,0},{1,0,1,0,2,0},
    {1,0,1,0,1,0},{2,0,1,0,2,0},{2,0,1,0,3,0},{2,0,1,0,1,0},{3,0,1,0,3,0},
    {3,0,1,0,2,0},{3,0,1,0,1,0},{4,0,1,0,2,0},{4,0,1,0,3,0},{4,0,1,0,1,0},
    {5,0,1,2,3,0},{5,0,1,2,2,0},{5,0,1,2,1,0},{6,0,1,1,1,0},{6,0,1,2,2,0},
    {6,0,1,1,3,0},{7,0,1,0,3,0},{7,0,1,0,2,0},{7,0,1,0,1,0},{8,0,1,0,3,0},
    {8,0,1,0,2,0},{8,0,1,0,1,0},{9,0,1,0,3,0},{9,0,1,0,2,0},{9,0,1,0,1,0},
   };
   keys=rows;count=sizeof(rows)/sizeof(*rows);
   stride=68;
  }
 }
 if(!stride)return 0;
 if(!count)return !track->records&&!track->count&&!track->bytes&&!track->stride&&!track->resource_offset;
 if(!track->records||track->count!=count||track->stride!=stride||track->bytes!=count*stride)return 0;
 for(size_t i=0;i<count;i++){
  const uint8_t *k=track->records+i*stride;const gh_event_authored_key *e=keys+i;
  if(gh_event_authored_word(k)!=(0xffffu|(unsigned)e->cut<<24)||gh_event_authored_half(k+4)||gh_event_authored_half(k+6)!=e->frame)return 0;
  if(component==5||component==6||component==7){if(gh_event_authored_word(k+8)!=e->mode)return 0;}
  if(component==14&&(gh_event_authored_word(k+8)!=0xffffu||k[0xc]||k[0xd]!=e->flags||k[0xe]!=e->kind||k[0xf]||gh_event_authored_half(k+0x10)!=e->id))return 0;
 }
 return 1;
}
#endif
