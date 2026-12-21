#ifndef GH_GAME_EVENT_AUTHORED_TRACKS_H
#define GH_GAME_EVENT_AUTHORED_TRACKS_H
#include "game_event_data_prefix.h"
#include <string.h>
/* Audited authored metadata, not copied motion/light payloads. Existing native
 * track bodies consume the actual disc records after this closed admission. */
typedef struct {uint8_t cut,mode,flags,kind,id;uint16_t frame;} gh_event_authored_key;
static inline unsigned gh_event_authored_camera_count(unsigned event)
{return event==3?23:event==9?18:(event==0x10||event==0x3a)?5:(event==0x11||event==0x12)?13:event==0x13?19:event==0x14?10:event==0x2b?6:0;}
static inline uint32_t gh_event_authored_word(const uint8_t *p){uint32_t v;memcpy(&v,p,4);return v;}
static inline unsigned gh_event_authored_half(const uint8_t *p){return p[0]|(unsigned)p[1]<<8;}
static inline int gh_event_authored_track_domain(unsigned event,unsigned cameras,unsigned component,const gh_event_sequence_view *track)
{
 if(!track||!gh_event_authored_camera_count(event)||cameras!=gh_event_authored_camera_count(event))return 0;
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
