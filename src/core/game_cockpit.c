#include "game_actor_matrix.h"
#include "game_ee_acos.h"
/* Actual patched SLUS_215.03, original140C88 and concrete widget initializers.
 * Host handles replace every guest pointer. Finite UI source reconstruction,
 * not a GS interpreter or a claim of Cockpit Move/Trans implementation. */
#include "game_cockpit.h"
#include "game_core_gold.h"
#include "../rooms/r100_counter_task.h"
#include "id_entry_reset.h"
#include "id_animation.h"
#include "id_tick.h"
#include "id_middle_boss_labels.h"
#include "id_layout_rotation.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <fenv.h>
static const uint32_t offsets[]={0,0xd0,0x3a0,0x460,0x540,0x5f0,0x670,0x6e0,0xb90,0xbe0,0xc30,
 0xcc0,0xd60,0xdb0,0xe00,0xe50,0xea0,0xfa0,0xff0,0x1040,0x1090,0x10e0,0x12d0,0x1320,
 0x1380,0x1470,0x1520,0x15c0,0x1650,0x16a0,0x16f0,0x1740,0x1790,0x17e0,0x1830,0x1880,
 0x1910,0x19c0,0x1a20,0x1ae0,0x1b90,0x1cb0,0x1d50,0x1dc0,0x1e90,0x1f50,0x1fa0,0x1ff0,0x2040,0x2090,0x2220};
#define BASES (sizeof(offsets)/sizeof(*offsets))
static const gh_cockpit_widget registry[]={
 {0x6e0,1,0x41e6c8,0x143b70,0},{0x460,3,0x41e620,0x141b18,0},
 {0xea0,6,0x41e7f8,0x144b50,0},{0xcc0,4,0x41de90,0x13d048,0},
 {0x1380,7,0x41dc20,0x13bc28,0},{0x1470,8,0x41dc80,0x13c220,0},
 {0x1520,14,0x41e138,0x13f118,0},{0x15c0,9,0x41dfb0,0x13df70,0},
 {0x1cb0,15,0x41e8c0,0x1467e8,0},{0x1910,16,0x41e038,0x13e380,0},
 {0x1ae0,17,0x41e668,0x143558,0}};
struct gh_game_cockpit {
 gh_id_runtime *runtime;const gh_id_state *manager;gh_game_mt *random;
 gh_id_base bases[BASES],*owned[BASES];unsigned owned_count;
 gh_cockpit_widget widgets[11];uint8_t fields[0x23c0];
 struct {uint32_t offset;gh_id_entry *entry;} refs[160];unsigned ref_count;
 gh_id_view gauge_texture[5],icon_texture,roulette_texture[35];uint32_t frontier;int begun,ready,room_begun,room_ready;
 float radar_curve[5][2],radar_uv[7][4];uint8_t radar_color_curve[5][5],radar_pulse,frame_bound;
 unsigned update_stage,draw_stage,radar_stage,heat_stage;
 unsigned money_draw_index,middle_boss_draw_index,roulette_draw_index;
 uint8_t money_draw_moved;
 unsigned radar_draw_pass,radar_draw_index;uint8_t radar_arrow_moved;gh_cockpit_fan heat_fan;
 gh_cockpit_gameplay_bindings gameplay;const gh_title_player_view *radar_player;
 uint8_t gameplay_bound,hud_cold_known;unsigned gameplay_index,radar_move_stage,radar_move_index,radar_marker_count;
 gh_id_error gameplay_error;uint32_t gameplay_error_frontier;
 /* Original mutable function statics, initialized from PT_LOAD (including
  * its zero-fill), retained across room resets, never inferred from calloc. */
 float life_origin_y,life_shake;uint32_t life_origin_known;
 uint8_t life_level_counter,life_level_direction,life_level_sound,action_rock_forward;unsigned heat_move_stage;
 unsigned widget_step;
 unsigned game_over_step,game_over_entry,game_over_choice_step;
 uint8_t game_over_accepted;
 struct {
  gh_dvd_jobs *dvd;
  gh_heap *heap;
  gh_id_state *manager;
  gh_r207_allocation resource;
  gh_bundle_entry image;
  uint32_t job;
  uint8_t stage;
 } ticket,middle_boss,boss;
 gh_id_entry *boss_entries[5];
 uint8_t last_boss;
 const gh_title_player_view *single_boss_actor;
 const gh_title_player_view *middle_boss_actors[5];
 gh_id_base *middle_boss_bars[5];
 gh_id_base *middle_boss_draw_order[5];
 gh_id_texture middle_boss_names[5];
 /* Known native forget operations only; unknown NULL slots remain invalid. */
 uint8_t middle_boss_forgotten;
};
static uint32_t u32(const uint8_t *p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static void w32(gh_game_cockpit *s,unsigned o,uint32_t n){for(unsigned i=0;i<4;i++)s->fields[o+i]=(uint8_t)(n>>(8*i));}
static void w16(gh_game_cockpit *s,unsigned o,unsigned n){s->fields[o]=(uint8_t)n;s->fields[o+1]=(uint8_t)(n>>8);}
static void wf(gh_game_cockpit *s,unsigned o,float f){uint32_t n;memcpy(&n,&f,4);w32(s,o,n);}
static float add(float a,float b){volatile float n=a+b;return n;}
static float mul(float a,float b){volatile float n=a*b;return n;}
static uint32_t rnd(void *p){uint32_t n=0;(void)gh_game_mt_next_0030f348(p,&n);return n;}
static gh_id_base *base(gh_game_cockpit *s,unsigned o){for(unsigned i=0;i<BASES;i++)if(offsets[i]==o)return &s->bases[i];return NULL;}
static gh_id_error init(gh_game_cockpit *s,unsigned o,int id){
 gh_id_base *b=base(s,o);int original;gh_id_error e;
 if(!b)return GH_ID_ARGUMENT;e=gh_id_base_initialize_002a9ea0(s->runtime,b,1,id,rnd,s->random,&original);
 if(b->owns_run)s->owned[s->owned_count++]=b;if(e)s->frontier=b->first_unported;return e;
}
static gh_id_error work(gh_game_cockpit *s,unsigned o,int id,unsigned field,gh_id_entry **out){
 int dummy;gh_id_error e=gh_id_base_get_work_002aa410(s->runtime,base(s,o),id,out,&dummy);
 if(e)return e;if(field){
  /* Original writes a pointer at self+field. The native pointer sidecar is
   * keyed by that field, not a history of stores across room resets. */
  for(unsigned i=0;i<s->ref_count;i++)if(s->refs[i].offset==field){s->refs[i].entry=*out;return GH_ID_OK;}
  if(s->ref_count>=160)return GH_ID_CAPACITY;s->refs[s->ref_count].offset=field;s->refs[s->ref_count++].entry=*out;
 }return GH_ID_OK;
}
static gh_id_error hide(gh_game_cockpit *s,unsigned o,int id){return gh_id_base_set_family_display(s->runtime,base(s,o),id,0);}
static gh_id_error restart(gh_game_cockpit *s,unsigned o){return gh_id_base_restart_anim(base(s,o),rnd,s->random);}
#define TRY(x) do{gh_id_error error_=(x);if(error_)return error_;}while(0)
static gh_id_error cache(gh_game_cockpit *s,unsigned o,unsigned count,unsigned field,int restore_source){
 /* Original 2AA3D8 resolves the entry and invokes 2AA2D0. It restores
  * source fields; SetFamilyDisplay(false) is a different invocation. */
 for(unsigned i=0;i<count;i++){gh_id_entry *e;TRY(work(s,o,(int)i,field+i*4,&e));
  if(restore_source)TRY(gh_id_entry_restore_source_002aa2d0(base(s,o),e));}return GH_ID_OK;
}
/* Actual1468B0 resets source fields on both ID bases. 2AA2D0 does not
 * write message90; preserve that halfword around the shared source adapter. */
static gh_id_error scroll_reset_entries_001468b0(gh_game_cockpit *s)
{
 const unsigned o=0x1cb0;memset(s->fields+o+0x79,0,4);
 for(unsigned k=0;k<2;k++){
  const unsigned b=o+k*0xa0;
  for(unsigned id=0;id<4;id++){gh_id_entry*e;TRY(work(s,b,(int)id,0,&e));const uint16_t message=e->message;
   TRY(gh_id_entry_restore_source_002aa2d0(base(s,b),e));e->message=message;
  }
  gh_id_entry*first;TRY(work(s,b,0,0,&first));first->pos_y=-50.0f;
 }
 w16(s,o+0x102,90);return GH_ID_OK;
}

/* Actual2ACDC8 pointer lookup, without assuming its texture format/decoding. */
static gh_id_error texture(gh_game_cockpit *s,uint32_t n,gh_id_view *out){
 const gh_bundle_entry *t=&s->manager->pair[1].texture_data;uint32_t count,off;size_t end;
 if(!t->bytes||t->size<4)return GH_ID_BOUNDS;count=u32(t->bytes);if(count>(t->size-4)/4)return GH_ID_BOUNDS;
 if(!n||n>count)return GH_ID_NOT_FOUND;off=u32(t->bytes+4*n);if(!off)return GH_ID_NOT_FOUND;
 if(off<4+(size_t)count*4||off>=t->size)return GH_ID_BOUNDS;end=t->size;
 for(unsigned i=1;i<=count;i++){uint32_t v=u32(t->bytes+4*i);if(v&&(v<4+(size_t)count*4||v>t->size))return GH_ID_BOUNDS;if(v>off&&v<end)end=v;}
 out->bytes=t->bytes+off;out->size=end-off;out->offset=off;return GH_ID_OK;
}
static int level(gh_core_save_view save){static const int threshold[]={1000,3000,4000,4000,5000};int n=0,v=(int)(save.bytes[0x1c]|(unsigned)save.bytes[0x1d]<<8);if(v>=32768)v-=65536;while(n<5&&v>=threshold[n])n++;return (n<3?n:4)+1;}
static gh_id_error gauge(gh_game_cockpit *s,int restore_source){
 const unsigned o=0xea0;gh_id_entry *m[5][5];static const float scale[]={0,1.2f,1,.8f};
 wf(s,o+0x290,155);wf(s,o+0x294,-59);wf(s,o+0x298,0);
 for(unsigned id=0;id<5;id++)for(unsigned b=0;b<5;b++){
  unsigned p=o+0x100+b*0x50;
  if(restore_source){
   TRY(work(s,p,(int)id,o+0x94+b*0x14+id*4,&m[b][id]));
   if(!m[b][id])return GH_ID_NOT_FOUND;
   TRY(gh_id_entry_restore_source_002aa2d0(base(s,p),m[b][id]));
  }else TRY(hide(s,p,(int)id));
  TRY(restart(s,p));base(s,p)->playing=0;
  TRY(work(s,p,(int)id,o+0x94+b*0x14+id*4,&m[b][id]));
 }
 for(unsigned b=0;b<4;b++){
  gh_id_entry *a=m[b][0],*c=m[b][1];a->color_base=b==1?u32(a->source+0x50):0x50808080;
  c->texture=s->gauge_texture[b];a->scale_x=a->scale_y=c->scale_x=c->scale_y=0;
  a->pos_x=add(add(a->pos_x,155),mul(add(mul(a->f68,scale[b]),-a->f68),.5f));
  a->pos_y=add(add(a->pos_y,-59),(float)(b*32));wf(s,o+0x33c+b*4,a->pos_y);wf(s,o+0x350+b*4,a->pos_x);
 }
 m[4][1]->texture=s->gauge_texture[4];m[4][0]->scale_x=m[4][0]->scale_y=m[4][1]->scale_x=m[4][1]->scale_y=0;
 m[4][0]->pos_x=add(add(m[4][0]->pos_x,155),-mul(m[4][0]->f68,.5f));m[4][0]->pos_y=m[3][0]->pos_y;
 wf(s,o+0x360,m[4][0]->pos_x);wf(s,o+0x34c,m[4][0]->pos_y);m[4][0]->flags|=8;
 w16(s,o+0x41e,1);w16(s,o+0x420,0);w32(s,o+0x368,0x80808080);w32(s,o+0x364,0x80808080);w32(s,o+0x2a4,0);
 for(unsigned i=0;i<5;i++){gh_id_frontier f={0};gh_id_error e=gh_id_jobs_move(base(s,o+0x100+i*0x50),NULL,NULL,&f);if(e){s->frontier=f.address;return e;}}
 return GH_ID_OK;
}
static gh_id_error widget(gh_game_cockpit *s,unsigned i,gh_core_save_view save){
 unsigned o=registry[i].offset;gh_id_entry *e;
 switch(i){
 case 0:w32(s,o+0x90,0);TRY(init(s,o,15));TRY(init(s,o+0x500,14));TRY(init(s,o+0x550,21));TRY(init(s,o+0x4b0,13));TRY(texture(s,0x36,&s->icon_texture));break;
 case 1:
  TRY(init(s,o,0));TRY(init(s,o+0xe0,12));TRY(init(s,o+0x190,1));TRY(init(s,o+0x210,20));
  TRY(cache(s,o,18,o+0x98,1));TRY(cache(s,o+0xe0,19,o+0x130,1));TRY(cache(s,o+0x190,12,o+0x1e0,1));
  TRY(restart(s,o));TRY(restart(s,o+0x210));for(int id=12;id<=15;id++){TRY(work(s,o,id,0,&e));e->flags|=0x400;}
  w16(s,o+0x17c,(unsigned)level(save));s->fields[o+0x26d]=1;s->fields[o+0x26c]=0;break;
 case 2:
  for(unsigned j=0;j<5;j++)TRY(init(s,o+0x100+j*0x50,5));TRY(init(s,o+0x430,25));TRY(init(s,o+0x480,26));
  w32(s,o+0x368,0x80808080);w32(s,o+0x364,0x80808080);TRY(gauge(s,0));w16(s,o+0x41e,0);w16(s,o+0x420,0);w32(s,o+0x90,0);w16(s,o+0x4d0,95);break;
 case 3:TRY(init(s,o,6));TRY(init(s,o+0x140,7));TRY(init(s,o+0x190,8));TRY(init(s,o+0xa0,27));TRY(init(s,o+0xf0,28));break;
 case 4:w32(s,o+0x90,0);TRY(init(s,o,4));TRY(cache(s,o,13,o+0xb0,0));TRY(work(s,o,0,0,&e));wf(s,o+0xa0,e->pos_x);wf(s,o+0xa4,e->pos_y);w32(s,o+0xe4,0xffffffff);break;
 case 5:w32(s,o+0x90,0);TRY(init(s,o,10));TRY(cache(s,o,4,o+0x98,0));break;
 case 6:TRY(init(s,o,17));w16(s,o+0x9c,0xffff);break;
 case 7:for(unsigned j=0;j<8;j++){unsigned p=o+0x90+j*0x50;uint32_t bits=0x3bed72ca;TRY(init(s,p,18));memcpy(&base(s,p)->f40,&bits,4);base(s,p)->h44=1;}break;
 case 8:
  TRY(init(s,o,29));TRY(init(s,o+0xa0,30));TRY(cache(s,o,4,o+0x90,0));w16(s,o+0x100,0);
  TRY(scroll_reset_entries_001468b0(s));break;
 case 9:TRY(init(s,o,31));TRY(cache(s,o,2,o+0x9c,0));w32(s,o+0x90,0);break;
 case 10:TRY(init(s,o,19));TRY(init(s,o+0xb0,24));break;
 default:return GH_ID_ARGUMENT;
 }return GH_ID_OK;
}
gh_id_error gh_game_cockpit_create(gh_id_runtime *r,const gh_id_state *m,gh_game_mt *random,gh_game_cockpit **out){
 gh_game_cockpit *s;if(!r||!m||!m->initialized||!random||!out)return GH_ID_ARGUMENT;*out=NULL;
 s=calloc(1,sizeof(*s));if(!s)return GH_ID_MEMORY;s->runtime=r;s->manager=m;s->random=random;
 for(unsigned i=0;i<BASES;i++){
  unsigned o=offsets[i];gh_id_base_clear_002a9df8(&s->bases[i]);
  w32(s,o+0x2c,0x3f800000);w32(s,o+0x3c,0x3f800000);w32(s,o+0x40,0x3c23d70a);w16(s,o+0x44,128);s->fields[o+0x46]=6;
 }
 /* Cold BSS storage supplies the untouched fields. 2D5D60 on five7C-byte
  * subobjects writes only0,+4,+8,+28,+48,+5C, all zero here. */
 static const unsigned vectors[]={0x1130,0x1420,0x2100,0x2110,0x2120,0x2130,0x2140};
 for(unsigned i=0;i<sizeof(vectors)/sizeof(*vectors);i++)w32(s,vectors[i]+12,0x3f800000);
 for(unsigned i=0;i<11;i++)w32(s,registry[i].offset+0x80,registry[i].vtable);
 w32(s,0x80,0x41df60);w32(s,0x420,0x41e0f0);w32(s,0x1e40,0x41de48);w32(s,0x1f10,0x41e548);w32(s,0x22a0,0x41e0a0);w32(s,0x1aa0,0x41e9b8);
 *out=s;return GH_ID_OK;
}
gh_id_error gh_game_cockpit_stage_reset_ready(const gh_game_cockpit *s,const gh_id_runtime *runtime,const gh_id_state *manager){
 if(!s||!runtime||!manager)return GH_ID_ARGUMENT;
 if(s->runtime!=runtime||s->manager!=manager||!s->begun||!s->ready||
    s->ticket.stage||s->middle_boss.stage||s->boss.stage)return GH_ID_BUSY;
 /* An inactive MC/other resource can still own a bound pair without an ID
  * run. Its actual owner must retire it before a whole-manager reset. */
 for(unsigned i=0;i<32;i++)if(i!=1&&(manager->pair[i].bound||
    manager->pair[i].data.bytes||manager->pair[i].texture_data.bytes))return GH_ID_BUSY;
 return gh_id_runtime_check_owner_group(runtime,manager,s->owned,s->owned_count);
}
gh_id_error gh_game_cockpit_prepare_stage_reset(gh_game_cockpit *s,gh_id_runtime *runtime,const gh_id_state *manager){
 gh_id_error error=gh_game_cockpit_stage_reset_ready(s,runtime,manager);if(error)return error;
 /* This is native view retirement for the upcoming manager-wide reset,
  * not a recovered extra game destructor or a cold Cockpit reconstruction. */
 while(s->owned_count){int original=0,freed=0;
  error=gh_id_base_release_002aa078(runtime,s->owned[s->owned_count-1],&original,&freed);
  if(error||!original||!freed)return error?error:GH_ID_BUSY;
  --s->owned_count;
 }
 memset(s->refs,0,sizeof(s->refs));s->ref_count=0;
 s->begun=s->ready=s->room_begun=s->room_ready=0;s->frontier=0;
 s->gameplay_bound=0;s->radar_player=NULL;
 s->update_stage=s->draw_stage=s->radar_stage=s->heat_stage=0;
 s->gameplay_index=s->radar_move_stage=s->radar_move_index=s->heat_move_stage=s->widget_step=0;
 s->game_over_step=s->game_over_entry=s->game_over_choice_step=s->game_over_accepted=0;
 s->money_draw_index=s->middle_boss_draw_index=s->roulette_draw_index=s->money_draw_moved=0;
 s->radar_draw_pass=s->radar_draw_index=s->radar_arrow_moved=0;
 s->gameplay_error=GH_ID_OK;s->gameplay_error_frontier=0;
 return GH_ID_OK;
}
gh_id_error gh_game_cockpit_initialize_00140c88(gh_game_cockpit *s,gh_core_save_view save){
 if(!s||!save.bytes||save.size<GH_CORE_SAVE_BYTES)return GH_ID_ARGUMENT;if(s->begun)return GH_ID_BUSY;s->begun=1;
 memset(s->fields+0x22f0,0,0xcc);memcpy(s->widgets,registry,sizeof(registry));
 for(unsigned i=0;i<11;i++)w32(s,0x22f0+i*12,registry[i].kind);
 /* Original six direct initializer calls precede the registered dispatch. */
 TRY(init(s,0,3));TRY(init(s,0xd0,32));w16(s,0x92,0);
 TRY(init(s,0x3a0,2));w16(s,0x3a0+0xbe,0xffff);
 w32(s,0x1dc0+0x9c,0);w32(s,0x1dc0+0x94,0);w32(s,0x1e90+0xa0,0);
 for(unsigned i=0;i<5;i++)w32(s,0x1e90+0x250+i*4,0);s->fields[0x1e90+0x358]=0;
 s->hud_cold_known=7;w32(s,0x2220+0x9c,0);w32(s,0x2220+0x94,0);w32(s,0x1a20+0xb0,0);w16(s,0x1a20+0xac,0xffff);
 for(unsigned i=0;i<11;i++){TRY(widget(s,i,save));s->widgets[i].initialized=1;}
 s->fields[0x23bc]=0;s->ready=1;return GH_ID_OK;
}
static gh_id_error reset_only(gh_game_cockpit*s,unsigned o){gh_id_base*b=base(s,o);uint8_t playing=b->playing;gh_id_error e=restart(s,o);b->playing=playing;return e;}
static const gh_id_animation_profile room_animation_profile={1,0}; /*explicitnativeadaptation: originalunwrittenstackdistance seed0*/
static gh_id_error move_only(gh_game_cockpit*s,unsigned o){gh_id_frontier f={0};gh_id_error e=gh_id_jobs_move_reference(base(s,o),NULL,NULL,&room_animation_profile,&f);if(e)s->frontier=f.address;return e;}
static gh_id_error reset_family(gh_game_cockpit*s,unsigned o,int id,int16_t hidden){gh_id_entry*e;gh_id_frontier f={0};TRY(work(s,o,id,0,&e));gh_id_error result=gh_id_entry_reset_family_reference(base(s,o),e,hidden,&room_animation_profile,&f);if(result)s->frontier=f.address;return result;}
static gh_id_error flag_entry(gh_game_cockpit*s,unsigned o,int id,uint32_t set,uint32_t clear){gh_id_entry*e;TRY(work(s,o,id,0,&e));e->flags=(e->flags&~clear)|set;return GH_ID_OK;}
/* 2A9C98 uses the live canonical current and maximum. Keep the
 * binary32 division under an explicit reference FEnv for room entry too. */
/* 1426C8, 1426E0, 1426E4 are separate single-precision operations.
 * In particular, the correction can underflow while the displayed
 * width is still normal. Keep the EE signed-zero rule local to the
 * gauge and leave the host floating-point environment untouched. */
static float heat_result(float value)
{
 uint32_t bits;memcpy(&bits,&value,sizeof(bits));
 if(!(bits&0x7f800000u)){
  bits&=0x80000000u;memcpy(&value,&bits,sizeof(value));
 }
 return value;
}
/* 146978 queues a scroll in one of four slots. */
gh_id_error gh_game_cockpit_on_scroll_00146978(gh_game_cockpit *s,uint16_t message,uint16_t kind)
{
 if(!s||!s->room_ready||kind>1)return GH_ID_ARGUMENT;
 const unsigned widget=0x1cb0;
 int16_t slot;memcpy(&slot,s->fields+widget+0x100,2);
 if(slot<0)return GH_ID_ARGUMENT;
 if(slot>=4)return GH_ID_OK;
 w16(s,widget+0xf0+slot*2,(uint16_t)(message+(kind?0x304e:0x30d1)));
 uint8_t *flags=s->fields+widget+0x104;
 if(*flags&2){
  gh_id_entry *entry;
  TRY(gh_game_cockpit_entry_at(s,widget+0x90,&entry));
  entry->pos_x=add(entry->pos_x,50.0f); /* original1469E0 writes38, not3C */
 }
 *flags&=(uint8_t)~2u;
 w16(s,widget+0xf8+slot*2,kind);w16(s,widget+0x100,(uint16_t)(slot+1));
 return GH_ID_OK;
}

static int heat_ratio_002a9c98(const uint8_t heat[0x18],float *ratio)
{
 float maximum,current;
 memcpy(&maximum,heat,4);memcpy(&current,heat+4,4);
 if(!isfinite(maximum)||maximum<0||!isfinite(current))return 0;
 if(maximum==0){*ratio=0;return 1;}
 fenv_t env;
 if(feholdexcept(&env))return 0;
 if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return 0;}
 volatile float result=current/maximum;
 if(fesetenv(&env)||!isfinite(result))return 0;
 *ratio=result;
 return 1;
}
static gh_id_error room_heat_reset_00141ce8(gh_game_cockpit*s,gh_core_save_view save,const uint8_t heat[0x18]){
 gh_id_entry*e;unsigned o;float heat_ratio;
 if(!heat_ratio_002a9c98(heat,&heat_ratio)){s->frontier=0x2a9c98;return GH_ID_UNSUPPORTED;}
 /*141CE8: saved level, upgrade icons and original per-entry/directchild
  * reset do not call wholeMove or advance unrelatedentries. */
 o=0x460;w32(s,o+0x90,0);TRY(restart(s,o));TRY(restart(s,o+0x210));for(int id=12;id<=15;id++)TRY(flag_entry(s,o,id,0x8000000,0));
 TRY(restart(s,o+0xe0));TRY(restart(s,o+0x190));base(s,o+0x190)->playing=0;w32(s,o+0x180,0);
 int lev=level(save);if(lev==4)lev=3;else if(lev==5)lev=4;lev--;w16(s,o+0x17c,(unsigned)lev);
 TRY(flag_entry(s,o,lev+12,0,0x8000000));TRY(reset_family(s,o,lev+12,0));
 for(int id=7;id<=9;id++)TRY(flag_entry(s,o+0x190,id,0x8000000,0));for(int id=12;id<=15;id++)TRY(flag_entry(s,o,id,0x400,0));
 TRY(flag_entry(s,o+0x190,6,0x1000,0));TRY(work(s,o+0x190,6,0,&e));e->scale_x=e->scale_y=.75f;
 unsigned upgrades=0;for(unsigned i=0;i<6&&i<save.bytes[0x156];i++)if(save.bytes[0xa8+i])upgrades++;s->fields[o+0x260]=(uint8_t)upgrades;
 for(unsigned i=0;i<6;i++)TRY(flag_entry(s,o+0xe0,(int)i,i<upgrades?0:0x8000000,i<upgrades?0x8000000:0));
 wf(s,o+0x264,heat_ratio);wf(s,o+0x268,heat_ratio);
 for(int id=13;id<=18;id++)TRY(flag_entry(s,o+0xe0,id,0x8000000,0));TRY(flag_entry(s,o,17,0x8000000,0));TRY(flag_entry(s,o,6,0x8000000,0));
 TRY(reset_family(s,o,11,1));TRY(work(s,o,11,0,&e));e->color_base&=0xffffff;
 static const int reset_ids[]={2,10,11};for(unsigned i=0;i<3;i++){TRY(reset_family(s,o+0x190,reset_ids[i],1));TRY(work(s,o+0x190,reset_ids[i],0,&e));e->color_base=(e->color_base&0xffffff)|(i==2?0x80000000:0);}
 s->fields[o+0x26f]=0;
 return GH_ID_OK;
}

gh_id_error gh_game_cockpit_room_reset_00140de0(gh_game_cockpit*s,gh_core_save_view save,const gh_boot_work*work_state,const uint8_t heat[0x18]){
 gh_id_entry*e;const uint8_t*wr=(const uint8_t*)work_state;unsigned o;
 if(!s||!s->ready||!save.bytes||save.size<GH_CORE_SAVE_BYTES||!work_state||!heat)return GH_ID_ARGUMENT;
 if(s->room_begun)return GH_ID_BUSY;s->room_begun=1;s->frontier=0;
 /*143BE8, firstnonNULL registryrow. Allpointercachefields stay native. */
 o=0x6e0;w32(s,o+0x90,0);if(u32(wr+0x5f4)){s->frontier=0x2db6b0;return GH_ID_UNSUPPORTED;}w32(s,o+0x98,0);wf(s,o+0x5d0,20);
 TRY(restart(s,o));TRY(restart(s,o+0x500));TRY(move_only(s,o+0x500));TRY(restart(s,o+0x550));TRY(move_only(s,o+0x550));TRY(restart(s,o+0x4b0));
 TRY(cache(s,o,2,o+0x4a0,0));TRY(work(s,o+0x500,0,o+0x5a4,&e));TRY(work(s,o+0x550,0,o+0x5a8,&e));TRY(work(s,o+0x4b0,0,o+0x5a0,&e));
 s->fields[o+0x5dc]=s->fields[o+0x5dd]=0;w32(s,o+0x5d8,0x80808080);
 TRY(room_heat_reset_00141ce8(s,save,heat));
 /*144C08 then13D0B8: actualreset-only preserves baseplaying. */
 o=0xea0;TRY(gauge(s,0));for(unsigned i=0;i<5;i++)TRY(reset_only(s,o+0x100+i*0x50));TRY(reset_only(s,o+0x430));TRY(reset_only(s,o+0x480));w16(s,o+0x41e,0);w16(s,o+0x420,0);w32(s,o+0x90,0);w16(s,o+0x4d0,95);
 o=0xcc0;TRY(reset_only(s,o));TRY(reset_only(s,o+0x140));TRY(reset_only(s,o+0x190));TRY(reset_only(s,o+0xa0));TRY(reset_only(s,o+0xf0));
 o=0x1380;w32(s,o+0x90,0);TRY(restart(s,o));TRY(cache(s,o,13,o+0xb0,0));s->fields[o+0x95]=s->fields[o+0x94]=0;
 o=0x1470;w32(s,o+0x90,0);TRY(restart(s,o));TRY(cache(s,o,4,o+0x98,0));w32(s,o+0x94,0);
 o=0x1520;TRY(restart(s,o));TRY(cache(s,o,3,o+0x90,0));
 o=0x15c0;for(unsigned i=0;i<8;i++)TRY(restart(s,o+0x90+i*0x50));memset(s->fields+o+0x33c,255,8);
 /*146878->1468B0 restores both actual source sets, retaining typed runs. */
 o=0x1cb0;TRY(scroll_reset_entries_001468b0(s));w16(s,o+0x100,0);TRY(restart(s,o));
 s->fields[0x1910+0x104]=0;
 o=0x1ae0;TRY(restart(s,o));if(u32(wr+0x594)&0x2000000)for(unsigned i=0;i<4;i++)save.bytes[0x20+i]=(uint8_t)(999999u>>(8*i));
 uint32_t money=u32(save.bytes+0x20);w32(s,o+0x90,money);TRY(cache(s,o,4,o+0x94,0));memset(s->fields+o+0x1b0,0,16);TRY(flag_entry(s,o,2,0x8000000,0));TRY(work(s,o,0,0,&e));e->seed=money;memset(save.bytes+0x24,0,4);s->fields[o+0x1c0]=0;
 s->fields[0x23bc]=0;s->game_over_step=s->game_over_entry=s->game_over_choice_step=0;s->game_over_accepted=0;for(unsigned i=0;i<11;i++){s->fields[registry[i].offset+0x76]=0;s->fields[registry[i].offset+0x75]=1;}
 s->room_ready=1;return GH_ID_OK;
}

static gh_id_error room_id_error(gh_game_cockpit *s,uint32_t address,gh_id_error error)
{
 s->frontier=address;
 return error;
}

gh_id_error gh_game_cockpit_load_ticket_0013e418(gh_game_cockpit *s,gh_id_state *manager,
 gh_dvd_jobs *dvd,gh_heap *heap,int32_t language)
{
 static const char *const paths[]={"id/iditem.idd","id/local/US/iditem_US.idd", "id/local/EN/iditem_EN.idd",
  "id/local/FR/iditem_FR.idd","id/local/GE/iditem_GE.idd","id/local/IT/iditem_IT.idd","id/local/SP/iditem_SP.idd"};
 if(!s||!s->ready||!manager||s->manager!=manager||!dvd||!dvd->disc||!heap)return GH_ID_ARGUMENT;
 s->frontier=0;
 if(s->ticket.stage&&(s->ticket.dvd!=dvd||s->ticket.heap!=heap||s->ticket.manager!=manager))
  return room_id_error(s,0x13e418,GH_ID_ARGUMENT);
 if(s->ticket.stage==0){
  if(manager->pair[0x19].bound||base(s,0x19c0)->owns_run)
   return room_id_error(s,0x2accf8,GH_ID_BUSY);
  size_t index;
  const char *path=paths[(unsigned)language<7?(unsigned)language:0];
  gh_disc_error found=gh_disc_find(dvd->disc,path,&index);
  if(found==GH_DISC_NOT_FOUND&&path!=paths[0]){
   path=paths[0];
   found=gh_disc_find(dvd->disc,path,&index);
  }
  if(found)return room_id_error(s,0x2acfa8,found==GH_DISC_NOT_FOUND?GH_ID_NOT_FOUND:GH_ID_BOUNDS);
  gh_disc_entry entry;
  if(gh_disc_entry_at(dvd->disc,index,&entry)||entry.size>SIZE_MAX)
   return room_id_error(s,0x200cb0,GH_ID_BOUNDS);
  s->ticket.job=gh_dvd_read_alloc(dvd,path,&s->ticket.resource,heap,0,0,0,0);
  if(!s->ticket.job)return room_id_error(s,0x200cb0,dvd->last_error==GH_DVD_MEMORY?GH_ID_MEMORY:GH_ID_FORMAT);
  s->ticket.dvd=dvd;s->ticket.heap=heap;s->ticket.manager=manager;
  s->ticket.image=(gh_bundle_entry){.bytes=s->ticket.resource.pointer,.size=(size_t)entry.size};
  w32(s,0x19a0,1);w32(s,0x19a4,s->ticket.job);s->ticket.stage=1;
 }
 if(s->ticket.stage==1){
  while(gh_dvd_check(dvd,s->ticket.job))
   if(gh_dvd_pump(dvd))return room_id_error(s,0x201160,GH_ID_FORMAT);
  if(dvd->failed_id==s->ticket.job)return room_id_error(s,0x201160,GH_ID_FORMAT);
  s->ticket.stage=2;
 }
 if(s->ticket.stage==2){
  if(gh_id_set_data_002accf8(manager,0x19,&s->ticket.image))
   return room_id_error(s,0x2accf8,GH_ID_FORMAT);
  s->ticket.stage=3;
 }
 if(s->ticket.stage==3){
  gh_id_base *ticket=base(s,0x19c0);
  if(ticket->owns_run)return room_id_error(s,0x2a9ea0,GH_ID_BUSY);
  if(s->owned_count>=BASES)return room_id_error(s,0x2a9ea0,GH_ID_CAPACITY);
  int original;
  const gh_id_error error=gh_id_base_initialize_002a9ea0(s->runtime,ticket,0x19,0,rnd,s->random,&original);
  if(ticket->owns_run)s->owned[s->owned_count++]=ticket;
  if(error)return room_id_error(s,ticket->first_unported?ticket->first_unported:0x2a9ea0,error);
  if(original!=1)return room_id_error(s,0x2a9ea0,GH_ID_NOT_FOUND);
  s->ticket.stage=4;
 }
 if(s->ticket.stage==4){
  const gh_id_error error=restart(s,0x19c0);
  if(error)return room_id_error(s,0x2abbe8,error);
  s->fields[0x19dc]=1;s->ticket.stage=5;
 }
 return GH_ID_OK;
}


/* R103's original 13F330 binds bank 0D and initializes six ID bases. The
 * source data must remain owned until all native ID views are detached. */
gh_id_error gh_game_cockpit_set_casino_ticket_count(gh_game_cockpit *s, int32_t count)
{
  if (!s || !s->ready || s->ticket.stage != 5 || count < -32768 || count > 32767)
    return GH_ID_ARGUMENT;
  w32(s, 0x1a10, 0);
  w32(s, 0x1a10, (uint32_t)count);
  return GH_ID_OK;
}

gh_id_error gh_game_cockpit_load_middle_boss_0013f330(gh_game_cockpit *s,
 gh_id_state *manager,gh_dvd_jobs *dvd,gh_heap *heap)
{
 static const char path[]="id/idmiddlebossstage1.idd";
 const unsigned widget=0x1e90;
 if(!s||!s->ready||!manager||s->manager!=manager||!dvd||!dvd->disc||!heap)return GH_ID_ARGUMENT;
 s->frontier=0;
 if(s->middle_boss.stage&&(s->middle_boss.manager!=manager||
    s->middle_boss.dvd!=dvd||s->middle_boss.heap!=heap))
  return room_id_error(s,0x13f330,GH_ID_ARGUMENT);
 if(s->middle_boss.stage==0){
  if(manager->pair[0x0d].bound)return room_id_error(s,0x2accf8,GH_ID_BUSY);
  size_t index;
  gh_disc_entry entry;
  if(gh_disc_find(dvd->disc,path,&index)||gh_disc_entry_at(dvd->disc,index,&entry))
   return room_id_error(s,0x2acfa8,GH_ID_NOT_FOUND);
  s->middle_boss.job=gh_dvd_read_alloc(dvd,path,&s->middle_boss.resource,heap,0,0,0,0);
  if(!s->middle_boss.job)return room_id_error(s,0x200cb0,GH_ID_MEMORY);
  s->middle_boss.manager=manager;s->middle_boss.dvd=dvd;s->middle_boss.heap=heap;
  s->middle_boss.image=(gh_bundle_entry){.bytes=s->middle_boss.resource.pointer,.size=(size_t)entry.size};
  w32(s,widget+0xa0,1);w32(s,widget+0xa4,s->middle_boss.job);
  s->middle_boss.stage=1;
 }
 if(s->middle_boss.stage==1){
  while(gh_dvd_check(dvd,s->middle_boss.job))
   if(gh_dvd_pump(dvd))return room_id_error(s,0x201160,GH_ID_FORMAT);
  if(dvd->failed_id==s->middle_boss.job)return room_id_error(s,0x201160,GH_ID_FORMAT);
  if(gh_id_set_data_002accf8(manager,0x0d,&s->middle_boss.image))
   return room_id_error(s,0x2accf8,GH_ID_FORMAT);
  s->middle_boss.stage=2;
 }
 while(s->middle_boss.stage<8){
  const unsigned index=s->middle_boss.stage-2;
  const unsigned offset=index?widget+0xc0+(index-1)*0x50:widget;
  gh_id_base *id=base(s,offset);
  if(!id)return room_id_error(s,0x2a9ea0,GH_ID_NOT_FOUND);
  if(!id->owns_run){
   if(s->owned_count>=BASES)return room_id_error(s,0x2a9ea0,GH_ID_CAPACITY);
   int original;
   gh_id_error error=gh_id_base_initialize_002a9ea0(s->runtime,id,0x0d,index!=0,rnd,s->random,&original);
   if(id->owns_run)s->owned[s->owned_count++]=id;
   if(error)return room_id_error(s,id->first_unported?id->first_unported:0x2a9ea0,error);
   if(original!=1)return room_id_error(s,0x2a9ea0,GH_ID_NOT_FOUND);
  }
  const uint8_t playing=id->playing;
  gh_id_error error=gh_id_base_restart_anim(id,rnd,s->random);
  id->playing=playing;
  if(error)return room_id_error(s,0x2aba78,error);
  gh_id_entry *entry;
  error=gh_id_base_get_work_002aa410(s->runtime,id,0,&entry,NULL);
  if(error||!entry)return room_id_error(s,0x2aa410,error?error:GH_ID_NOT_FOUND);
  if(!index){
   entry->pos_x=-100.0f;
   w32(s,widget+0x90,0);
  }else{
   gh_id_entry *root;
   error=gh_id_base_get_work_002aa410(s->runtime,base(s,widget),0,&root,NULL);
   if(error||!root)return room_id_error(s,0x2aa410,error?error:GH_ID_NOT_FOUND);
   const unsigned actor=index-1;
   w32(s,widget+0x2c0+actor*4,0x3f800000);
   w32(s,widget+0x2d4+actor*4,0x3f800000);
   w32(s,widget+0x2e8+actor*4,0x3f800000);
   w16(s,widget+0x2fc+actor*2,0);
   w32(s,widget+0x370+actor*4,0);
   w32(s,widget+0xa8+actor*4,0);
   entry->pos_y=root->pos_y;
  }
  ++s->middle_boss.stage;
 }
 /* 13F330 sets the bit on each call. R103Init clears it immediately. */
 w32(s,widget+0x90,0x80000000);
 return GH_ID_OK;
}

gh_id_error gh_game_cockpit_show_middle_boss(gh_game_cockpit *s)
{
 if(!s||s->middle_boss.stage!=8)return GH_ID_ARGUMENT;
 w32(s,0x1f20,u32(s->fields+0x1f20)|0x80000000u);
 return GH_ID_OK;
}

gh_id_error gh_game_cockpit_hide_middle_boss(gh_game_cockpit *s)
{
 if(!s||s->middle_boss.stage!=8)return GH_ID_ARGUMENT;
 w32(s,0x1f20,u32(s->fields+0x1f20)&0x7fffffffu);
 return GH_ID_OK;
}

gh_id_error gh_game_cockpit_register_middle_boss_0013f558(gh_game_cockpit *s,
 const gh_boot_work *work,const gh_title_player_view *actor)
{
 if(!s||!s->ready||!work||!actor||!actor->bytes||actor->size<0x2f4)return GH_ID_ARGUMENT;
 if((u32((const uint8_t *)work+0x5e4)&0x20000000u)||(u32(actor->bytes+0x2f0)&0x1000u))return GH_ID_OK;
 const unsigned widget=0x1e90;
 const unsigned index=s->fields[widget+0x358];
 if(index>=5)return GH_ID_OK;
 s->middle_boss_actors[index]=actor;
 s->middle_boss_forgotten&=(uint8_t)~(1u<<index);
 s->middle_boss_bars[index]=base(s,widget+0xc0+index*0x50);
 s->middle_boss_draw_order[index]=s->middle_boss_bars[index]; /* Original13F5B0 +35C store. */
 w32(s,widget+0xa8+index*4,0);
 ++s->fields[widget+0x358];
 return GH_ID_OK;
}

void gh_game_cockpit_forget_middle_boss(gh_game_cockpit *s,const gh_title_player_view *actor)
{
 if(!s||!actor)return;
 for(unsigned i=0;i<5;++i)if(s->middle_boss_actors[i]==actor){
  s->middle_boss_actors[i]=NULL;s->middle_boss_bars[i]=NULL;
  s->middle_boss_forgotten|=(uint8_t)(1u<<i);
 }
}

/* The two single-boss widgets use distinct banks and disjoint room
 * lifetimes. Do not retarget an existing allocation across retry calls. */
static gh_id_error load_single_boss(gh_game_cockpit *s,gh_id_state *manager,
 gh_dvd_jobs *dvd,gh_heap *heap,int last)
{
 const char *path=last?"id/idlastbossstage.idd":"id/idbossstage.idd";
 const unsigned widget=last?0x2220:0x1dc0,bank=last?0x1c:3;
 if(!s||!s->ready||!manager||s->manager!=manager||!dvd||!dvd->disc||!heap)return GH_ID_ARGUMENT;
 s->frontier=0;
 if(s->boss.stage&&(s->last_boss!=last||s->boss.manager!=manager||s->boss.dvd!=dvd||s->boss.heap!=heap))
  return room_id_error(s,last?0x13e7e8:0x13c818,GH_ID_ARGUMENT);
 if(!s->boss.stage){
  if(manager->pair[bank].bound)return room_id_error(s,0x2accf8,GH_ID_BUSY);
  size_t index;
  gh_disc_entry entry;
  if(gh_disc_find(dvd->disc,path,&index)||gh_disc_entry_at(dvd->disc,index,&entry))
   return room_id_error(s,0x2acfa8,GH_ID_NOT_FOUND);
  s->boss.job=gh_dvd_read_alloc(dvd,path,&s->boss.resource,heap,0,0,0,0);
  if(!s->boss.job)return room_id_error(s,0x200cb0,GH_ID_MEMORY);
  s->last_boss=(uint8_t)last;
  s->boss.manager=manager;
  s->boss.dvd=dvd;
  s->boss.heap=heap;
  s->boss.image=(gh_bundle_entry){.bytes=s->boss.resource.pointer,.size=(size_t)entry.size};
  w32(s,widget+0x98,s->boss.job);
  s->boss.stage=1;
 }
 if(s->boss.stage==1){
  while(gh_dvd_check(dvd,s->boss.job))
   if(gh_dvd_pump(dvd))return room_id_error(s,0x201160,GH_ID_FORMAT);
  if(dvd->failed_id==s->boss.job)return room_id_error(s,0x201160,GH_ID_FORMAT);
  if(gh_id_set_data_002accf8(manager,bank,&s->boss.image))
   return room_id_error(s,0x2accf8,GH_ID_FORMAT);
  s->boss.stage=2;
 }
 gh_id_base *id=base(s,widget);
 if(!id->owns_run){
  if(s->owned_count>=BASES)return room_id_error(s,0x2a9ea0,GH_ID_CAPACITY);
  int original;
  gh_id_error error=gh_id_base_initialize_002a9ea0(s->runtime,id,bank,0,rnd,s->random,&original);
  if(id->owns_run)s->owned[s->owned_count++]=id;
  if(error)return room_id_error(s,id->first_unported?id->first_unported:0x2a9ea0,error);
  if(original!=1)return room_id_error(s,0x2a9ea0,GH_ID_NOT_FOUND);
 }
 TRY(restart(s,widget));
 id->playing=1;
 w32(s,widget+0x94,1);
 w32(s,widget+0xa0,0x20000000);
 w32(s,widget+0xa4,0x3f800000);
 if(!last){w16(s,widget+0xb4,0);w32(s,widget+0xb8,0);}
 for(unsigned i=0;i<(last?4u:5u);++i){
  gh_id_entry *entry;
  gh_id_error error=gh_id_base_get_work_002aa410(s->runtime,id,i,&entry,NULL);
  if(error||!entry)return room_id_error(s,0x2aa410,error?error:GH_ID_NOT_FOUND);
  s->boss_entries[i]=entry;
 }
 if(last)memset(s->fields+widget+0x79,0,4);
 return GH_ID_OK;
}
gh_id_error gh_game_cockpit_load_boss_0013c818(gh_game_cockpit *s,
 gh_id_state *manager,gh_dvd_jobs *dvd,gh_heap *heap)
{
 return load_single_boss(s,manager,dvd,heap,0);
}
gh_id_error gh_game_cockpit_load_last_boss_0013e7e8(gh_game_cockpit *s,
 gh_id_state *manager,gh_dvd_jobs *dvd,gh_heap *heap)
{
 return load_single_boss(s,manager,dvd,heap,1);
}

/* 206FC0 supplies the native counterpart of Cockpit+1E5C. */
gh_id_error gh_game_cockpit_register_boss_00206fc0(gh_game_cockpit *s,
 const gh_boot_work *work,const gh_title_player_view *actor)
{
 if(!s||!work||!actor||!actor->bytes||actor->size<0x1652||actor->original_vtable214!=0x4479c8)return GH_ID_ARGUMENT;
 uint16_t kind;memcpy(&kind,actor->bytes+0x2fe,sizeof(kind));
 const uint32_t dependency=u32(actor->bytes+0x564);
 if(!((work->room==0x202&&kind==0x203&&dependency==0x251&&
       !actor->bytes[0x1651]&&actor->bytes[0x1650]==11&&!u32(actor->bytes+0x1644)&&!u32(actor->bytes+0x164c))||
      (work->room==0x104&&kind==0x203&&dependency==0x250)||
      (kind==0x256&&dependency==kind&&!actor->bytes[0x1651]&&!actor->bytes[0x1650]&&
       !u32(actor->bytes+0x164c)&&((work->room==0x406&&!u32(actor->bytes+0x1644))||
       (work->room==0x806&&u32(actor->bytes+0x1644)==0x440a0000u)))||
      (work->room==0x504&&kind==0x260&&dependency==kind&&!actor->bytes[0x1651]&&
       !actor->bytes[0x1650]&&u32(actor->bytes+0x1644)==0x40080000u&&!u32(actor->bytes+0x164c))||
      (work->room==0x602&&kind==0x264&&dependency==kind&&!actor->bytes[0x1651]&&
       !actor->bytes[0x1650]&&u32(actor->bytes+0x1644)==0x440a0000u&&!u32(actor->bytes+0x164c))||
      (work->room==0x302&&kind==0x252&&dependency==0x252)))return GH_ID_ARGUMENT;
 if(s->single_boss_actor&&s->single_boss_actor!=actor)return GH_ID_BUSY;
 s->single_boss_actor=actor;return GH_ID_OK;
}
gh_id_error gh_game_cockpit_register_r104_boss(gh_game_cockpit *s,
 const gh_boot_work *work,const gh_title_player_view *actor)
{
 if(!work||work->room!=0x104)return GH_ID_ARGUMENT;
 return gh_game_cockpit_register_boss_00206fc0(s,work,actor);
}

void gh_game_cockpit_hide_single_boss(gh_game_cockpit *s)
{
 if(s)w32(s,0x1e60,u32(s->fields+0x1e60)&~0x20000000u);
}

void gh_game_cockpit_forget_r104_boss(gh_game_cockpit *s,const gh_title_player_view *actor)
{
 if(s&&s->single_boss_actor==actor)s->single_boss_actor=NULL;
}

static gh_id_error release_boss(gh_game_cockpit *s,int compact)
{
 s->single_boss_actor=NULL;
 if(!s->boss.stage)return GH_ID_OK;
 if(gh_dvd_check(s->boss.dvd,s->boss.job)&&!gh_dvd_cancel(s->boss.dvd,s->boss.job))
  return room_id_error(s,0x201018,GH_ID_BUSY);
 const unsigned widget=s->last_boss?0x2220:0x1dc0;
 gh_id_base *id=base(s,widget);
 if(id->owns_run){
  int original,freed;
  gh_id_error error=compact?gh_id_base_detach_for_compaction(s->runtime,id):
   gh_id_base_release_002aa078(s->runtime,id,&original,&freed);
  if(error||(!compact&&!freed))return room_id_error(s,0x2aa078,error?error:GH_ID_BUSY);
  for(unsigned i=0;i<s->owned_count;++i)if(s->owned[i]==id){
   --s->owned_count;
   memmove(s->owned+i,s->owned+i+1,(s->owned_count-i)*sizeof(*s->owned));
   break;
  }
 }
 if(s->boss.stage>=2)s->boss.manager->pair[s->last_boss?0x1c:3]=(gh_id_pair){0};
 if(gh_heap_release(s->boss.heap,s->boss.resource))return room_id_error(s,0x30ee40,GH_ID_MEMORY);
 memset(&s->boss,0,sizeof(s->boss));
 memset(s->boss_entries,0,sizeof(s->boss_entries));
 w32(s,widget+0x94,0);s->last_boss=0;
 return GH_ID_OK;
}

gh_id_error gh_game_cockpit_abort_boss(gh_game_cockpit *s)
{
 return s?release_boss(s,0):GH_ID_ARGUMENT;
}

static gh_id_error release_middle_boss(gh_game_cockpit *s,int compact)
{
 memset(s->middle_boss_actors,0,sizeof(s->middle_boss_actors));
 s->middle_boss_forgotten=0;
 memset(s->middle_boss_bars,0,sizeof(s->middle_boss_bars));
 memset(s->middle_boss_draw_order,0,sizeof(s->middle_boss_draw_order));
 s->middle_boss_draw_index=0;
 memset(s->middle_boss_names,0,sizeof(s->middle_boss_names));
 s->fields[0x21e8]=0;
 if(!s->middle_boss.stage)return GH_ID_OK;
 if(gh_dvd_check(s->middle_boss.dvd,s->middle_boss.job)&&
    !gh_dvd_cancel(s->middle_boss.dvd,s->middle_boss.job))return room_id_error(s,0x201018,GH_ID_BUSY);
 for(unsigned i=6;i>0;--i){
  gh_id_base *id=base(s,i==1?0x1e90:0x1f50+(i-2)*0x50);
  if(!id->owns_run)continue;
  int original,freed;
  gh_id_error error=compact?gh_id_base_detach_for_compaction(s->runtime,id):
   gh_id_base_release_002aa078(s->runtime,id,&original,&freed);
  if(error||(!compact&&!freed))return room_id_error(s,0x2aa078,error?error:GH_ID_BUSY);
  for(unsigned k=0;k<s->owned_count;++k)if(s->owned[k]==id){
   --s->owned_count;
   memmove(s->owned+k,s->owned+k+1,(s->owned_count-k)*sizeof(*s->owned));
   break;
  }
 }
 if(s->middle_boss.stage>=2)s->middle_boss.manager->pair[0x0d]=(gh_id_pair){0};
 if(gh_heap_release(s->middle_boss.heap,s->middle_boss.resource))
  return room_id_error(s,0x30ee40,GH_ID_MEMORY);
 memset(&s->middle_boss,0,sizeof(s->middle_boss));w32(s,0x1f30,0);
 return GH_ID_OK;
}

gh_id_error gh_game_cockpit_abort_middle_boss(gh_game_cockpit *s)
{
 return s?release_middle_boss(s,0):GH_ID_ARGUMENT;
}

gh_id_error gh_game_cockpit_set_ticket_visible(gh_game_cockpit *s,int visible)
{
 if(!s||!s->ready||(visible!=0&&visible!=1))return GH_ID_ARGUMENT;
 s->fields[0x1a14]=(uint8_t)visible;
 return GH_ID_OK;
}

static gh_id_error release_ticket(gh_game_cockpit *s,int compact)
{
 if(!s->ticket.stage)return GH_ID_OK;
 if(gh_dvd_check(s->ticket.dvd,s->ticket.job)&&!gh_dvd_cancel(s->ticket.dvd,s->ticket.job))
  return room_id_error(s,0x201018,GH_ID_BUSY);
 gh_id_base *ticket=base(s,0x19c0);
 if(ticket->owns_run){
  int original,freed;
  gh_id_error error=compact?gh_id_base_detach_for_compaction(s->runtime,ticket):
   gh_id_base_release_002aa078(s->runtime,ticket,&original,&freed);
  if(error)return room_id_error(s,0x2aa078,error);
  if(!compact&&!freed)return room_id_error(s,0x2aa078,GH_ID_BUSY);
  for(unsigned i=0;i<s->owned_count;++i)if(s->owned[i]==ticket){
   --s->owned_count;
   memmove(s->owned+i,s->owned+i+1,(s->owned_count-i)*sizeof(*s->owned));
   break;
  }
 }
 gh_id_pair *pair=&s->ticket.manager->pair[0x19];
 const uintptr_t first=(uintptr_t)s->ticket.image.bytes;
 const uintptr_t data=(uintptr_t)pair->data.bytes,texture=(uintptr_t)pair->texture_data.bytes;
 if((data>=first&&data-first<s->ticket.image.size)||(texture>=first&&texture-first<s->ticket.image.size))
  *pair=(gh_id_pair){0};
 if(gh_heap_release(s->ticket.heap,s->ticket.resource))return room_id_error(s,0x30ee40,GH_ID_MEMORY);
 memset(&s->ticket,0,sizeof(s->ticket));w32(s,0x19a0,0);
 return GH_ID_OK;
}

gh_id_error gh_game_cockpit_abort_ticket(gh_game_cockpit *s)
{
 return s?release_ticket(s,0):GH_ID_ARGUMENT;
}

gh_id_error gh_game_cockpit_destroy(gh_game_cockpit *s){
 gh_id_error result=GH_ID_OK;if(!s)return GH_ID_ARGUMENT;
 while(s->owned_count){int original,freed;gh_id_error e=gh_id_base_release_002aa078(s->runtime,s->owned[--s->owned_count],&original,&freed);if(e)result=e;else if(!freed)result=GH_ID_BUSY;}
 const gh_id_error resource=release_ticket(s,0);
 if(resource)result=resource;
 const gh_id_error boss_resource=release_middle_boss(s,0);
 if(boss_resource)result=boss_resource;
 free(s);return result;
}
gh_id_error gh_game_cockpit_base(gh_game_cockpit *s,uint32_t o,gh_id_base **out){if(!s||!out)return GH_ID_ARGUMENT;*out=base(s,o);return *out?GH_ID_OK:GH_ID_NOT_FOUND;}
gh_id_error gh_game_cockpit_widget_at(const gh_game_cockpit *s,unsigned i,gh_cockpit_widget *out){if(!s||!out)return GH_ID_ARGUMENT;if(i>=11)return GH_ID_BOUNDS;*out=s->widgets[i];return GH_ID_OK;}
gh_id_error gh_game_cockpit_entry_at(const gh_game_cockpit *s,uint32_t o,gh_id_entry **out){if(!s||!out)return GH_ID_ARGUMENT;for(unsigned i=0;i<s->ref_count;i++)if(s->refs[i].offset==o){*out=s->refs[i].entry;return GH_ID_OK;}return GH_ID_NOT_FOUND;}
gh_id_error gh_game_cockpit_refresh_money_00143a90(gh_game_cockpit *s, gh_core_save_view save,
                                                   const gh_boot_work *work)
{
  if (!s || !work || !save.bytes || save.size < 0x28)
    return GH_ID_ARGUMENT;
  gh_id_entry *entry = NULL;
  gh_id_error result = gh_game_cockpit_entry_at(s, 0x1ae0 + 0x94, &entry);
  if (result == GH_ID_NOT_FOUND)
    return GH_ID_OK;
  if (result || !entry)
    return result ? result : GH_ID_ARGUMENT;
  w32(s, 0x1ae0 + 0x90, (uint32_t)gh_core_save_get_gold_001fa710(save, work));
  entry->seed = (uint32_t)gh_core_save_get_gold_001fa710(save, work);
  /* Actual1FA820, only after the live widget updated its number. */
  memset(save.bytes + 0x24, 0, 4);
  return GH_ID_OK;
}

const uint8_t *gh_game_cockpit_fields(const gh_game_cockpit *s,size_t *n){if(n)*n=s?sizeof(s->fields):0;return s?s->fields:NULL;}
uint32_t gh_game_cockpit_frontier(const gh_game_cockpit *s){return s?s->frontier:0;}
int gh_game_cockpit_ready(const gh_game_cockpit *s){return s&&s->ready;}
uint8_t *gh_game_cockpit_action_flags_1414(gh_game_cockpit*s){return s?s->fields+0x1414:NULL;}
uint8_t *gh_game_cockpit_auxiliary_flags_1ca0(gh_game_cockpit*s){return s?s->fields+0x1ca0:NULL;}
static gh_id_error frame_stop(gh_game_cockpit*s,uint32_t f){s->frontier=f;return GH_ID_UNSUPPORTED;}
static const uint8_t *frame_elf(const uint8_t*e,size_t z,uint32_t va,size_t n){
 if(z<52||memcmp(e,"\177ELF\1\1\1",7)||e[18]!=8||e[19])return NULL;
 uint32_t table=u32(e+28);unsigned stride=e[42]|(unsigned)e[43]<<8,count=e[44]|(unsigned)e[45]<<8;
 if(stride<32||count>128||table>z||count>(z-table)/stride)return NULL;
 for(unsigned i=0;i<count;i++){const uint8_t*p=e+table+(size_t)i*stride;uint32_t off=u32(p+4),v=u32(p+8),files=u32(p+16);
  if(u32(p)!=1||v>va||(uint64_t)va+n>(uint64_t)v+files)continue;if(files>u32(p+20)||off>z||files>z-off)return NULL;return e+off+(va-v);
 }return NULL;
}
static int frame_elf_value(const uint8_t*e,size_t z,uint32_t va,void*out,size_t n){
 if(z<52||memcmp(e,"\177ELF\1\1\1",7)||e[18]!=8||e[19])return 0;
 uint32_t table=u32(e+28);unsigned stride=e[42]|(unsigned)e[43]<<8,count=e[44]|(unsigned)e[45]<<8;
 if(stride<32||count>128||table>z||count>(z-table)/stride)return 0;
 for(unsigned i=0;i<count;i++){const uint8_t*p=e+table+(size_t)i*stride;uint32_t off=u32(p+4),v=u32(p+8),files=u32(p+16),mem=u32(p+20);
  if(u32(p)!=1||va<v||(uint64_t)va+n>(uint64_t)v+mem)continue;
  if(files>mem||off>z||files>z-off)return 0;size_t delta=va-v,copied=delta<files?files-delta:0;if(copied>n)copied=n;
  memset(out,0,n);if(copied)memcpy(out,e+off+delta,copied);return 1;
 }return 0;
}
gh_id_error gh_game_cockpit_bind_frame_elf(gh_game_cockpit*s,const void*data,size_t z){
 if(!s||!data)return GH_ID_ARGUMENT;if(s->frame_bound)return GH_ID_BUSY;const uint8_t*e=data;
 const uint8_t*a=frame_elf(e,z,0x41e780,40),*b=frame_elf(e,z,0x41e7a8,25),*p=frame_elf(e,z,0x3bd6f4,1);
 const uint8_t *action_direction=frame_elf(e,z,0x3bd6e0,1);
 const uint8_t *uv=frame_elf(e,z,0x41e710,sizeof(s->radar_uv));
 if(!a||!b||!p||!uv||!action_direction)return GH_ID_BOUNDS;
 uint8_t life[8],origin[8];if(!frame_elf_value(e,z,0x3bd6ec,life,8)||!frame_elf_value(e,z,0x466440,origin,8))return GH_ID_BOUNDS;
 float curve[5][2];memcpy(curve,a,40);
 for(unsigned i=0;i<5;i++)if(!isfinite(curve[i][0])||!isfinite(curve[i][1])||(i&&curve[i][0]<=curve[i-1][0])||(i&&b[i*5]<=b[(i-1)*5]))return GH_ID_FORMAT;
 if(curve[0][0]!=0||curve[4][0]!=16||b[0]!=0||b[20]!=16)return GH_ID_UNSUPPORTED;
 float shake,origin_y;memcpy(&shake,life,4);memcpy(&origin_y,origin,4);if(!isfinite(shake)||!isfinite(origin_y))return GH_ID_FORMAT;
 s->action_rock_forward=*action_direction;
 s->life_shake=shake;s->life_origin_y=origin_y;s->life_origin_known=u32(origin+4);s->life_level_counter=life[4];s->life_level_direction=life[5];
 memcpy(s->radar_uv,uv,sizeof(s->radar_uv));
 memcpy(s->radar_curve,curve,40);memcpy(s->radar_color_curve,b,25);s->radar_pulse=*p;s->frame_bound=1;return GH_ID_OK;
}
static gh_id_error frame_move_base(gh_game_cockpit*s,unsigned o,const gh_cockpit_frame_callbacks*c){gh_id_frontier f={0};
 gh_id_error e=gh_id_jobs_move_reference(base(s,o),c?c->post:NULL,c?c->post_context:NULL,&room_animation_profile,&f);if(e)s->frontier=f.address;return e;
}
static float frame_number(const uint8_t*p){uint32_t n=u32(p);float f;memcpy(&f,&n,4);return f;}
gh_id_error gh_game_cockpit_bind_gameplay(gh_game_cockpit*s,const gh_cockpit_gameplay_bindings*b){
 if(!s||!b||!b->init||!b->pools||b->player_known>1||(b->player&&(!b->player->bytes||b->player->size<0x300)))return GH_ID_ARGUMENT;
 if(s->gameplay_bound){const gh_cockpit_gameplay_bindings*a=&s->gameplay;int same=a->init==b->init&&a->pools==b->pools&&a->resolve_handle==b->resolve_handle&&a->context==b->context;if(!same)return GH_ID_BUSY;
  if(a->camera!=b->camera&&(s->update_stage||s->draw_stage||!b->camera||b->camera->identity!=b->init->active_camera))return GH_ID_BUSY;
  if(a->player_known&&(a->player_known!=b->player_known||a->player!=b->player))return GH_ID_BUSY;if(!a->player_known&&s->radar_move_stage)return GH_ID_BUSY;}
 s->gameplay=*b;s->gameplay_bound=1;return GH_ID_OK;
}
static gh_id_error gameplay_move_base(gh_game_cockpit*s,unsigned o,const gh_cockpit_frame_callbacks*c){
 if(s->gameplay_error){s->frontier=s->gameplay_error_frontier;return s->gameplay_error;}
 gh_id_error e=frame_move_base(s,o,c);if(e){s->gameplay_error=e;s->gameplay_error_frontier=s->frontier;}return e;
}
/* Original146A18 seven states and both real ID29/30 runs. The existing
 * widget cursor retains state mutations before a suspended ID Move. */
static gh_id_error scroll_move_reference(gh_game_cockpit*s,const gh_cockpit_frame_callbacks*c)
{
 const unsigned o=0x1cb0;uint8_t*p=s->fields+o;unsigned state=p[0x79];
 int16_t queued;memcpy(&queued,p+0x100,2);
 if(queued<0||queued>4||state>6)return frame_stop(s,0x146a18);
 if(!s->widget_step){
  if(state&&state!=6){const unsigned selected=(p[0xf8]|(unsigned)p[0xf9]<<8)?o+0xa0:o;
   for(unsigned i=0;i<4;i++){gh_id_entry*e;TRY(work(s,selected,(int)i,o+0x90+i*4,&e));}
  }
  gh_id_entry*entry[4];for(unsigned i=0;i<4;i++)TRY(gh_game_cockpit_entry_at(s,o+0x90+i*4,entry+i));
  const float shift=(p[0x104]&1u)?50.0f:0.0f;p[0x104]&=0xfeu;
  switch(state){
  case 0:if(queued)p[0x79]++;break;
  case 1:{gh_id_entry*e=entry[0];if(!e->source)return frame_stop(s,0x146b64);
   const float target=frame_number(e->source+0xc),y=add(e->pos_y,10.0f),denominator=add(target,50.0f);
   if(!isfinite(target)||!isfinite(y)||denominator==0)return frame_stop(s,0x146b70);
   volatile float quotient=add(target,-y)/denominator;float turn;uint32_t turn_bits=0x4116cbe2;memcpy(&turn,&turn_bits,4);
   e->pos_y=y;e->rotation_speed=mul(add(1.0f,-quotient),turn);
   if(y>add(target,shift)){e->rotation_speed=0;e->pos_y=add(target,shift);p[0x79]++;}
   break;}
  case 2:{gh_id_entry*e=entry[1];e->scale_x=add(e->scale_x,.3f);e->flags&=~0x08000000u;
   if(e->scale_x>1.3f){e->scale_x=1.3f;w16(s,o+0x102,90);p[0x79]++;}break;}
  case 3:{if(!c||!c->menu)return frame_stop(s,0x146c2c);
   c->menu->current_message=(uint16_t)(p[0xf0]|(unsigned)p[0xf1]<<8);
   entry[2]->message=0x30f0;entry[2]->flags&=~0x08000000u;
   const uint16_t remaining=(uint16_t)((p[0x102]|(unsigned)p[0x103]<<8)-1u);w16(s,o+0x102,remaining);
   if(remaining&0x8000u){entry[2]->flags|=0x08000000u;p[0x79]++;}break;}
  case 4:{gh_id_entry*e=entry[1];e->scale_x=add(e->scale_x,-.3f);
   if(e->scale_x<0){e->flags|=0x08000000u;e->scale_x=0;p[0x79]++;}break;}
  case 5:{gh_id_entry*e=entry[0];e->pos_x=add(e->pos_x,-10.0f);
   if(e->pos_x<-50.0f){e->pos_y=-50.0f;p[0x79]++;}break;}
  case 6:
   if(!queued)return frame_stop(s,0x146d2c);
   for(unsigned i=0;i<(unsigned)queued-1;i++){
    w16(s,o+0xf0+i*2,(uint16_t)(p[0xf2+i*2]|(unsigned)p[0xf3+i*2]<<8));
    w16(s,o+0xf8+i*2,(uint16_t)(p[0xfa+i*2]|(unsigned)p[0xfb+i*2]<<8));
   }
   w16(s,o+0xf0+(queued-1)*2,0);w16(s,o+0xf8+(queued-1)*2,0);w16(s,o+0x100,(uint16_t)(queued-1));
   TRY(scroll_reset_entries_001468b0(s));p[0x79]=0;break;
  }
  s->widget_step=1;
 }
 state=p[0x79];
 if(state&&state!=6){gh_id_entry*header;TRY(gh_game_cockpit_entry_at(s,o+0x9c,&header));
  const int alternate=(p[0xf8]|(unsigned)p[0xf9]<<8)!=0;header->message=(uint16_t)(alternate?0x30c5:0x30f1);
  TRY(gameplay_move_base(s,alternate?o+0xa0:o,c));
 }
 s->widget_step=0;return GH_ID_OK;
}
gh_id_error gh_game_cockpit_scroll_move_00146a18(gh_game_cockpit*s,const gh_cockpit_frame_callbacks*c)
{
 if(!s||!s->ready||!s->room_ready)return GH_ID_ARGUMENT;fenv_t saved;if(feholdexcept(&saved))return GH_ID_UNSUPPORTED;
 if(fesetround(FE_TONEAREST)){(void)fesetenv(&saved);return GH_ID_UNSUPPORTED;}
 gh_id_error result=scroll_move_reference(s,c);if(fesetenv(&saved))return GH_ID_UNSUPPORTED;return result;
}

/* 143D20 uses an identity-seeded SDK Z,Y,X matrix and multiplies the
 * horizontal displacement as a column vector. Keep the original float
 * operation order under the surrounding binary32 reference environment. */
static gh_id_error radar_add_marker(gh_game_cockpit *s,const gh_title_player_view *actor)
{
 const unsigned o=0x6e0;
 const gh_title_player_view *player=s->radar_player;
 const unsigned code=actor->bytes[0x531];
 if(code==255)return GH_ID_OK;
 if(!player||!player->alias_f0||!actor->alias_f0)return frame_stop(s,0x2db6b0);
 if(actor->size<0x568)return GH_ID_BOUNDS;
 float dx=add(frame_number(actor->alias_f0),-frame_number(player->alias_f0));
 float dz=add(frame_number(actor->alias_f0+8),-frame_number(player->alias_f0+8));
 float limit=frame_number(s->fields+o+0x5d0);
 if(!isfinite(dx)||!isfinite(dz)||!isfinite(limit)||limit<=3)return frame_stop(s,0x143e4c);
 int special=code==5||code==6||code==1||code==4;
 if(!special&&(fabsf(dx)>limit||fabsf(dz)>limit))return GH_ID_OK;
 float distance=sqrtf(add(mul(dx,dx),mul(dz,dz)));
 if(!isfinite(distance))return frame_stop(s,0x1f7df8);
 if(!special&&distance>limit)return GH_ID_OK;
 float angle[3],matrix[16];
 for(unsigned i=0;i<3;i++)angle[i]=-frame_number(player->bytes+0x100+i*4);
 uint32_t frontier=0;
 if(gh_actor_matrix_rotation_00147728(angle,5,matrix,GH_STATIC_BINARY32_REFERENCE,&frontier))
  return frame_stop(s,frontier==0x147728?0x30a870:frontier);
 float v[3];
 for(unsigned i=0;i<3;i++)v[i]=add(mul(matrix[i],dx),mul(matrix[8+i],dz));
 float shifted=add(v[2],-6.0f);
 distance=sqrtf(add(add(mul(v[0],v[0]),mul(v[1],v[1])),mul(shifted,shifted)));
 if(!isfinite(distance))return frame_stop(s,0x1f7df8);
 float range=add(limit,-3.0f);
 unsigned record=o+0x9c+s->radar_marker_count*16;
 if(range<distance){
  if(!special)return GH_ID_OK;
  float length=sqrtf(add(add(mul(v[0],v[0]),mul(v[1],v[1])),mul(v[2],v[2])));
  if(!isfinite(length)||length==0)return frame_stop(s,0x30a370);
  volatile float inverse=1.0f/length;
  float heading;
  if(gh_game_ee_acos_reference_001f8140(mul(v[2],inverse),&heading,GH_CAMERA_NATIVE_BINARY32_REFERENCE,&frontier))
   return frame_stop(s,frontier?frontier:0x1f8140);
  int right=code==4||code==1;
  gh_id_entry *entry;
  TRY(gh_game_cockpit_entry_at(s,o+(right?0x5a8:0x5a4),&entry));
  entry->flags&=~0x8000000u;
  wf(s,record,v[0]>0?-heading:heading);
  s->fields[record+12]=(uint8_t)(right?9:8);
 }else{
  float height=fabsf(add(frame_number(actor->alias_f0+4),-frame_number(player->alias_f0+4)));
  if(!isfinite(height))return frame_stop(s,0x144208);
  volatile float inverse=1.0f/range;
  unsigned alpha=128;
  if(height>=3.0f)alpha=5;
  else if(height>0.5f){
   volatile float fraction=add(height,-0.5f)/2.5f;
   alpha=(unsigned)(int)mul(add(1.0f,-fraction),122.0f)+5;
  }
  if(u32(actor->bytes+0x564)==0x26a)alpha=128;
  wf(s,record,add(-mul(mul(v[0],inverse),38.0f),455.0f));
  wf(s,record+4,add(-mul(mul(v[2],inverse),38.0f),65.0f));
  w32(s,record+8,(alpha<<24)|0x808080);
  s->fields[record+12]=(uint8_t)code;
 }
 s->radar_marker_count++;
 return GH_ID_OK;
}
static gh_id_error gameplay_radar_body(gh_game_cockpit*s,const gh_cockpit_frame_callbacks*c){
 const unsigned o=0x6e0;const gh_cockpit_gameplay_bindings*b=&s->gameplay;gh_id_entry*entry;
 if(!s->radar_move_stage){if(!s->gameplay_bound||!b->player_known)return frame_stop(s,0x2db6b0);s->radar_player=b->player;s->radar_marker_count=0;TRY(gh_game_cockpit_entry_at(s,o+0x5a4,&entry));entry->flags|=0x8000000;TRY(gh_game_cockpit_entry_at(s,o+0x5a8,&entry));entry->flags|=0x8000000;s->radar_move_stage=1;}
 if(s->radar_move_stage==1){const gh_room_vector*v;if(gh_room_registry_view(b->pools,0x754c58,&v)||(!v->allocation.pointer&&v->count))return frame_stop(s,0x143d20);
  while(s->radar_move_index<v->count&&s->radar_marker_count<64){if(!b->resolve_handle)return frame_stop(s,0x143d20);uint32_t handle=u32((const uint8_t*)v->allocation.pointer+(size_t)s->radar_move_index*4),f=0;gh_title_player_view actor;gh_id_error e=b->resolve_handle(b->context,handle,&actor,&f);if(e){s->frontier=f?f:0x143d20;return e;}if(!actor.bytes||actor.size<0x300)return GH_ID_ARGUMENT;unsigned k=actor.bytes[0x2fe]|(unsigned)actor.bytes[0x2ff]<<8;
   if(k>=0x200&&k<0x500){if(actor.size<0x532)return GH_ID_BOUNDS;TRY(radar_add_marker(s,&actor));}
   s->radar_move_index++;
  }w32(s,o+0x49c,s->radar_marker_count);TRY(gh_game_cockpit_entry_at(s,o+0x4a4,&entry));entry->flags|=0x8000000;s->radar_move_stage=2;
 }
 if(s->radar_move_stage==2){TRY(gameplay_move_base(s,o,c));s->radar_move_stage=3;}
 if(s->radar_move_stage==3){TRY(gameplay_move_base(s,o+0x4b0,c));s->radar_move_stage=4;}
 if(s->radar_move_stage==4){gh_id_error e=gh_id_tick_entries_002aaba0(base(s,o+0x500));if(e){s->frontier=0x2aaba0;return e;}s->radar_move_stage=5;}
 if(s->radar_move_stage==5){gh_id_error e=gh_id_tick_entries_002aaba0(base(s,o+0x550));if(e){s->frontier=0x2aaba0;return e;}s->radar_move_stage=6;}
 return GH_ID_OK;
}
static gh_id_error gameplay_radar(gh_game_cockpit*s,const gh_cockpit_frame_callbacks*c){fenv_t env;if(feholdexcept(&env))return GH_ID_UNSUPPORTED;if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_ID_UNSUPPORTED;}gh_id_error e=gameplay_radar_body(s,c);if(fesetenv(&env))return GH_ID_UNSUPPORTED;return e;}
static gh_id_error heat_entry(gh_game_cockpit*s,unsigned field,gh_id_entry**out){return gh_game_cockpit_entry_at(s,0x460+field,out);}
/* Actual readiness query stores its result back in the same Heat owner. */
static int heat_ready_002a9bc0(uint8_t *heat,float current,float threshold)
{
 uint32_t ready=(uint32_t)(!(current<threshold));
 memcpy(heat+0x14,&ready,4);
 return (int)ready;
}

static gh_id_error heat_visual(gh_game_cockpit *s,uint8_t *heat,float ratio,float smoothed,
 float release_alpha)
{
 const unsigned o=0x460;
 const unsigned releasing=heat[0x10]!=0;
 const uint32_t flags=u32(s->fields+o+0x90);
 gh_id_entry *e;
 unsigned alpha=s->fields[o+0x26e];
 if(!releasing){
  if(s->fields[o+0x26f]==1){
   alpha=(alpha+3)&255;
   if(alpha>76){alpha=76;s->fields[o+0x26f]=0;}
  }else if(alpha<3){alpha=0;s->fields[o+0x26f]=1;}
  else alpha-=3;
  s->fields[o+0x26e]=(uint8_t)alpha;
 }
 TRY(heat_entry(s,0xc4,&e));
 if(frame_number(s->fields+o+0x264)==ratio||!(e->flags&0x8000000)){
  if(!alpha)e->flags|=0x8000000;
 }else{
  e->flags&=~0x8000000u;
  e->scale_x=1;
  s->fields[o+0x26f]=1;
  s->fields[o+0x26e]=0;
 }
 wf(s,o+0x264,ratio);wf(s,o+0x268,smoothed);
 if(add(ratio,-smoothed)<.01f&&(flags&0x2000000))
  w32(s,o+0x90,flags&0xfcffffffu); /* Actual stopped handle is zero here. */
 gh_id_entry *bar,*flash,*fill;
 TRY(heat_entry(s,0xa4,&bar));bar->scale_x=smoothed;
 TRY(heat_entry(s,0xc0,&flash));flash->flags|=0x8000000;
 TRY(heat_entry(s,0xc4,&fill));
 fill->color_base=(fill->color_base&0xffffff)|(uint32_t)s->fields[o+0x26e]<<24;
 if(releasing){
  fill->flags&=~0x8000000u;flash->flags&=~0x8000000u;
  bar->scale_x=fill->scale_x=ratio;
  fill->color_base=(fill->color_base&0xffffff)|((uint32_t)(int32_t)release_alpha&255u)<<24;
  return GH_ID_OK;
 }
 const float current=frame_number(heat+4),threshold=frame_number(heat+0xc);
 if(bar->scale_x>.999f&&heat_ready_002a9bc0(heat,current,threshold)){
  flash->flags&=~0x8000000u;
  return GH_ID_OK;
 }
 TRY(heat_entry(s,0xbc,&e));
 if(current>=240.0f&&heat_ready_002a9bc0(heat,current,threshold))
  e->color_base=0x80808080;
 else if(current>=120.0f&&heat_ready_002a9bc0(heat,current,threshold))
  e->color_base=0x804e6060;
 else e->color_base=0x80744042;
 return GH_ID_OK;
}
static gh_id_error heat_rank_reset(gh_game_cockpit *s,unsigned field,gh_id_entry **entry)
{
 gh_id_frontier f={0};
 TRY(heat_entry(s,field,entry));
 gh_id_error status=gh_id_entry_reset_family_reference(base(s,0x5f0),*entry,0,&room_animation_profile,&f);
 if(status)s->frontier=f.address;
 return status;
}

/* Original DIE rank keeps each warning latched at the exact life threshold. */
static gh_id_error gameplay_heat_die_warnings(gh_game_cockpit *s,float ratio,int life_changed)
{
 const unsigned o=0x460;
 gh_id_entry *entry;
 if(life_changed){
  TRY(heat_rank_reset(s,0x1e8,&entry));
  TRY(heat_rank_reset(s,0x1fc,&entry));
  entry->flags&=~0x08000000u;
 }
 static const uint32_t bits[]={0x10000000u,0x08000000u,0x04000000u};
 static const float thresholds[]={.8f,.5f,.25f};
 uint32_t flags=u32(s->fields+o+0x90);
 for(unsigned i=0;i<3;i++){
  const unsigned field=0x1ec+i*4;
  if(ratio<thresholds[i]&&!(flags&bits[i])){
   TRY(heat_entry(s,field,&entry));
   entry->flags&=~0x08000000u;
   TRY(heat_rank_reset(s,field,&entry));
   flags|=bits[i];
   w32(s,o+0x90,flags);
  }else if(ratio>thresholds[i]){
   flags&=~bits[i];
   w32(s,o+0x90,flags);
   TRY(heat_entry(s,field,&entry));
   entry->flags|=0x08000000u;
  }
 }
 return GH_ID_OK;
}

/* Original 142060 keeps the old portrait until its rank-level family completes. */
static gh_id_error gameplay_heat_rank(gh_game_cockpit *s,unsigned level,int32_t life,
 float ratio,int life_changed)
{
 const unsigned o=0x460;
 unsigned old=s->fields[o+0x17c]|(unsigned)s->fields[o+0x17d]<<8;
 uint32_t flags=u32(s->fields+o+0x90);
 gh_id_entry *previous,*next,*entry;
 if(old!=level){
  s->fields[o+0x1ac]=1;
  if(!(flags&0x20000000u)){
   w32(s,o+0x90,flags|0x20000000u);
   TRY(reset_family(s,o,(int)(old+12),0));
  }
  TRY(heat_entry(s,0x98+(old+12)*4,&previous));
  if(previous->flags&0x400u){
   TRY(reset_family(s,o,(int)(level+12),0));
   TRY(heat_entry(s,0x98+(level+12)*4,&next));
   next->flags=(next->flags&~0x08000000u)|0x400u;
   previous->flags|=0x08000000u;
   TRY(heat_rank_reset(s,0x1f8,&entry));
   TRY(heat_rank_reset(s,0x1fc,&entry));
   entry->flags&=~0x08000000u;
   s->life_level_counter++;
   s->life_level_direction=(uint8_t)(level<old);
   s->life_level_sound=level<old?0x38:0x35;
   w16(s,o+0x17c,(uint16_t)level);
   w32(s,o+0x90,u32(s->fields+o+0x90)&~0x20000000u);
   old=level;
  }
 }else if(flags&0x20000000u){
  TRY(reset_family(s,o,(int)(old+12),0));
  TRY(heat_entry(s,0x98+(old+12)*4,&entry));
  entry->flags|=0x400u;
 }
 if(s->life_level_counter&&++s->life_level_counter==15&&life>0){
  TRY(heat_rank_reset(s,s->life_level_direction?0x200:0x204,&entry));
  entry->flags&=~0x08000000u;
  s->life_level_counter=0;
 }
 TRY(heat_entry(s,0x1f8,&entry));
 entry->seed=old+1;
 if(old==3){
  entry->flags|=0x08000000u;
  TRY(heat_entry(s,0x1e4,&entry));
  entry->flags&=~0x08000000u;
  return gameplay_heat_die_warnings(s,ratio,life_changed);
 }
 entry->flags&=~0x08000000u;
 TRY(heat_entry(s,0x1e4,&entry));
 entry->flags|=0x08000000u;
 return GH_ID_OK;
}

static gh_id_error gameplay_heat_body(gh_game_cockpit*s,const gh_boot_work*work_state,const gh_cockpit_frame_callbacks*c){
 const unsigned o=0x460;gh_id_entry*e;const uint8_t*w=(const uint8_t*)work_state;
 if(s->gameplay_error){s->frontier=s->gameplay_error_frontier;return s->gameplay_error;}
 if(!s->heat_move_stage){
  if(!c||!c->save.bytes||c->save.size<GH_CORE_SAVE_BYTES)return frame_stop(s,0x1fac68);
  if(!s->gameplay_bound)return frame_stop(s,0x2a9c98);
  if(!s->frame_bound)return frame_stop(s,0x142060);
  gh_core_save_view save=c->save;uint8_t*h=s->gameplay.init->heat;
  int32_t life,maximum;uint32_t raw=u32(save.bytes+0x84);memcpy(&life,&raw,4);raw=u32(save.bytes+0x80);memcpy(&maximum,&raw,4);
  float heatmax=frame_number(h),current=frame_number(h+4),heat_ratio,release_alpha=0;
  if(!heat_ratio_002a9c98(h,&heat_ratio))return frame_stop(s,0x2a9c98);
  if(h[0x10]){
   float baseline=frame_number(h+8);
   volatile float fraction=add(current,-baseline)/add(heatmax,-baseline);
   release_alpha=mul(fraction,128.0f);
   if(!isfinite(release_alpha)||release_alpha< -2147483648.0f||release_alpha>=2147483648.0f)
    return frame_stop(s,0x2a9d28);
  }
  if(life < -16777216||life>16777216||maximum<=0||maximum>16777216)return frame_stop(s,0x1fac80);
  unsigned upgrades=0;for(unsigned i=0;i<6&&i<save.bytes[0x156];i++)if(save.bytes[0xa8+i])upgrades++;
  int lev=level(save);if(lev==4)lev=3;else if(lev==5)lev=4;lev--;
  unsigned oldlev=s->fields[o+0x17c]|(unsigned)s->fields[o+0x17d]<<8;
  if(lev<0||lev>3||oldlev>3||s->fields[o+0x260]>6)return frame_stop(s,0x142060);
  uint32_t heat_flags=u32(s->fields+o+0x90);
  float smoothed=heat_flags&0x40000000?frame_number(s->fields+o+0x268):heat_ratio;
  const float delta=heat_result(add(smoothed,-heat_ratio));
  const float correction=heat_result(mul(delta,.1f));
  smoothed=heat_result(add(smoothed,-correction));
  float gap=add(heat_ratio,-smoothed);
  if(!isfinite(smoothed)||!isfinite(gap))return frame_stop(s,0x2a9c98);
  if(!h[0x10]&&(smoothed>.999f||current>=120.0f)&&!isfinite(frame_number(h+0xc)))
   return frame_stop(s,0x2a9bc0);
  /* No native start/stop callback has been bound for the original HUD loop. */
  if(gap>=.05f&&(heat_flags&0x3000000)==0x1000000)return frame_stop(s,0x2cb8a0);
  if(gap<.01f&&(heat_flags&0x2000000)&&u32(s->fields+o+0x270))return frame_stop(s,0x2cbba0);
  float ratio=(float)life/(float)maximum;
  s->heat_move_stage=10;/* A failed reset/calc cannot replay earlier mutations. */
  if(!s->life_origin_known){TRY(heat_entry(s,0xa8,&e));s->life_origin_y=e->pos_y;s->life_origin_known=1;}
  if(!(u32(s->fields+o+0x90)&0x40000000)){
   w32(s,o+0x94,u32(save.bytes+0x84));wf(s,o+0x264,heat_ratio);wf(s,o+0x268,heat_ratio);w32(s,o+0x90,u32(s->fields+o+0x90)|0x40000000);
   static const unsigned hidden[]={0xa0,0xb4,0xac,0xb0};for(unsigned i=0;i<4;i++){TRY(heat_entry(s,hidden[i],&e));e->flags|=0x8000000;}
   static const unsigned warnings[]={0x1ec,0x1f0,0x1f4};const float threshold[]={.8f,.5f,.25f};for(unsigned i=0;i<3;i++){TRY(heat_entry(s,warnings[i],&e));e->color_base=(e->color_base&0xffffff)|0x80000000;if(ratio<threshold[i])e->flags&=~0x8000000u;else e->flags|=0x8000000;}
   TRY(heat_entry(s,0xa4,&e));e->flags|=0x400;w32(s,o+0x90,u32(s->fields+o+0x90)|0x1c000000);
  }
  int32_t oldlife;raw=u32(s->fields+o+0x94);memcpy(&oldlife,&raw,4);
  if(life!=oldlife){
   s->fields[o+0x1ac]=1;s->life_shake=1;
   gh_id_entry*bar;TRY(heat_entry(s,0x9c,&bar));TRY(heat_entry(s,0xa0,&e));e->scale_x=bar->scale_x;TRY(heat_entry(s,0xb4,&e));e->scale_x=bar->scale_x;
   unsigned changed[]={2,7,life<oldlife?5u:17u,6};
   for(unsigned i=0;i<4;i++){TRY(heat_entry(s,0x98+changed[i]*4,&e));e->flags&=~0x8000000u;}
   for(unsigned i=0;i<4;i++)TRY(reset_family(s,o,(int)changed[i],0));
  }
  TRY(heat_entry(s,0xa8,&e));e->pos_y=add(s->life_origin_y,mul(s->life_shake,5));s->life_shake=mul(s->life_shake,-.8f);
  gh_id_entry*bar;TRY(heat_entry(s,0x9c,&bar));bar->scale_x=ratio;TRY(heat_entry(s,0xb8,&e));
  if(life<oldlife){e->pos_x=add(add(bar->draw_x,mul(bar->f68,bar->draw_scale_x)),-8);TRY(reset_family(s,o,8,0));TRY(heat_entry(s,0xb8,&e));e->flags&=~0x8000000u;}
  else if((e->flags&0x400)||life==oldlife)e->flags|=0x8000000;
  TRY(heat_visual(s,h,heat_ratio,smoothed,release_alpha));
  const unsigned old=s->fields[o+0x260];
  for(unsigned i=upgrades;i<old;++i){
   gh_id_entry *spent,*filled;
   TRY(heat_entry(s,0x130+(i+13)*4,&spent));
   TRY(heat_entry(s,0x130+(old-1)*4,&filled));
   gh_id_frontier frontier={0};
   const gh_id_error spent_reset=gh_id_entry_reset_family_reference(
     base(s,o+0xe0),spent,0,&room_animation_profile,&frontier);
   if(spent_reset){s->frontier=frontier.address?frontier.address:0x2ac9b8;return spent_reset;}
   const gh_id_error filled_reset=gh_id_entry_reset_family_reference(
     base(s,o+0xe0),filled,0,&room_animation_profile,&frontier);
   if(filled_reset){s->frontier=frontier.address?frontier.address:0x2ac9b8;return filled_reset;}
   spent->flags&=~0x08000000u;
  }
  for(unsigned i=0;i<6;i++){
   TRY(heat_entry(s,0x130+i*4,&e));if(i<old)e->flags&=~0x8000000u;else e->flags|=0x8000000;
   /* Original 1FAEE0 is called inside this loop, after 1FABB0 above. */
   if(u32(w+0x598)&0x8000000)save.bytes[0x156]=6;
   TRY(heat_entry(s,0x130+(i+7)*4,&e));if(i<save.bytes[0x156])e->flags&=~0x8000000u;else e->flags|=0x8000000;
  }s->fields[o+0x260]=(uint8_t)upgrades;
  TRY(gameplay_heat_rank(s,(unsigned)lev,life,ratio,life!=oldlife));
  /* Actual 1FACB0 mutates Save.maximum, not the player's HP/profile. */
  if(u32(w+0x598)&0x8000000)save.bytes[0x154]=13;uint32_t maxlife=100u+20u*save.bytes[0x154];memcpy(save.bytes+0x80,&maxlife,4);
  TRY(heat_entry(s,0xa8,&e));e->scale_x=add(mul(add((float)maxlife,-100)/260,2.6f),1);
  TRY(heat_entry(s,0xd8,&e));e->scale_x=add(mul(add(heatmax,-120)/150,1.25f),1);w32(s,o+0x94,u32(save.bytes+0x84));s->heat_move_stage=1;
 }
 if(s->life_level_sound){
  if(!c||!c->rank_sound)return frame_stop(s,0x2cb8a0);
  uint32_t frontier=0;
  gh_id_error status=c->rank_sound(c->context,s->life_level_sound,&frontier);
  if(status){s->frontier=frontier?frontier:0x2cb8a0;return status;}
  s->life_level_sound=0;
 }
 static const unsigned ordered[]={0x460,0x540,0x5f0,0x670};while(s->heat_move_stage<=4){TRY(gameplay_move_base(s,ordered[s->heat_move_stage-1],c));s->heat_move_stage++;}
 w32(s,o+0x90,u32(s->fields+o+0x90)&0xfeffffff);s->heat_move_stage=0;return GH_ID_OK;
}
gh_id_error gh_game_cockpit_heat_move_00142060(gh_game_cockpit*s,const gh_boot_work*w,const gh_cockpit_frame_callbacks*c){
 if(!s||!w||!s->room_ready)return GH_ID_ARGUMENT;fenv_t env;if(feholdexcept(&env))return GH_ID_UNSUPPORTED;if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_ID_UNSUPPORTED;}
 gh_id_error e=gameplay_heat_body(s,w,c);if(e&&s->heat_move_stage==10){s->gameplay_error=e;s->gameplay_error_frontier=s->frontier;}if(fesetenv(&env))return GH_ID_UNSUPPORTED;return e;
}
static gh_id_error widget_moves(gh_game_cockpit*s,const gh_cockpit_frame_callbacks*c,const unsigned*list,unsigned count,int tick){
 if(!s->widget_step)s->widget_step=1;
 while(s->widget_step<=count){unsigned o=list[s->widget_step-1];if(tick){gh_id_error e=gh_id_tick_entries_002aaba0(base(s,o));if(e){s->frontier=0x2aaba0;return e;}}else TRY(gameplay_move_base(s,o,c));s->widget_step++;}
 s->widget_step=0;return GH_ID_OK;
}
/* 13BD40 handles buttons, recovery and the two moving arrows.
 * Inputs remain the original ActionButton-owned Cockpit fields. */
static gh_id_error action_prompt_move(gh_game_cockpit *s,unsigned o,const gh_cockpit_frame_callbacks *c)
{
 if(!(s->fields[o+0x94]&1))return GH_ID_OK;
 const unsigned icon=s->fields[o+0x95];
 if(!s->frame_bound)return frame_stop(s,0x13bd40);
 gh_id_entry *entry[13];
 for(unsigned i=0;i<13;i++)TRY(gh_game_cockpit_entry_at(s,o+0xb0+i*4,&entry[i]));
 if((icon==5&&!entry[11]->source)||(icon==6&&!entry[12]->source))
  return frame_stop(s,icon==5?0x13c0d8:0x13c134);
 const uint32_t hidden=0x8000000u,message=u32(s->fields+o+0xe4);
 entry[0]->pos_x=frame_number(s->fields+o+0xa0);
 entry[0]->pos_y=frame_number(s->fields+o+0xa4);
 for(unsigned i=1;i<=6;i++)entry[i]->flags|=hidden;
 entry[9]->flags|=8u;
 for(unsigned i=10;i<=12;i++)entry[i]->flags|=hidden;
 for(unsigned i=7;i<=8;i++){
  if(message==UINT32_MAX)entry[i]->flags|=hidden;
  else{
   entry[i]->flags&=~hidden;
   entry[i]->message=(uint16_t)message;
  }
 }
 if(icon<4){
  entry[5]->flags&=~hidden;
  entry[6]->flags&=~hidden;
  entry[1+icon]->flags&=~hidden;
 }else if(icon==4){
  entry[9]->flags&=~8u;
  gh_id_entry *rock=entry[10];
  rock->flags&=~hidden;
  const int forward=s->action_rock_forward==1;
  const float step=0x1.0c152cp-1f,limit=0x1.0c1520p-1f;
  rock->rotation_speed=add(rock->rotation_speed,forward?step:-step);
  rock->pos_x=add(rock->pos_x,forward?5.0f:-5.0f);
  if(forward?rock->rotation_speed>limit:rock->rotation_speed < -limit){
   rock->rotation_speed=forward?limit:-limit;
   rock->pos_x=forward?5.0f:-5.0f;
   s->action_rock_forward=(uint8_t)!forward;
  }
 }else if(icon==5){
  /* 13C094 uses the authored Y as both the anchor and the wrap position. */
  gh_id_entry *arrow=entry[11];
  const float start=frame_number(arrow->source+0xc);
  arrow->flags&=~hidden;
  arrow->pos_y=add(arrow->pos_y,4.0f);
  if(arrow->pos_y>add(start,10.0f))arrow->pos_y=start;
 }else if(icon==6){
  gh_id_entry *arrow=entry[12];
  const float start=frame_number(arrow->source+8);
  arrow->flags&=~hidden;
  arrow->pos_x=add(arrow->pos_x,-6.0f);
  if(arrow->pos_x<add(start,-20.0f))arrow->pos_x=start;
 }
 return gameplay_move_base(s,o,c);
}

enum { ROULETTE_WIDGET = 0xea0 };
static unsigned roulette_half(const gh_game_cockpit *s,unsigned offset)
{
 const uint8_t *p=s->fields+ROULETTE_WIDGET+offset;
 return p[0]|(unsigned)p[1]<<8;
}
void gh_game_cockpit_roulette_flag(gh_game_cockpit*s,uint32_t flag)
{
 if(s&&s->ready)w32(s,0xf30,u32(s->fields+0xf30)|flag);
}
uint16_t gh_game_cockpit_roulette_counter(const gh_game_cockpit*s)
{
 return s?(uint16_t)roulette_half(s,0x422):0;
}
int gh_game_cockpit_roulette_result_001451e0(const gh_game_cockpit*s)
{
 if(!s||!s->ready)return -1;
 const unsigned mode=roulette_half(s,0x41e);
 if(mode==3&&!roulette_half(s,0x420)){
  const unsigned index=roulette_half(s,0x422)+1;
  return (int)roulette_half(s,0x36c+2*(index<roulette_half(s,0x3b2)?index:0));
 }
 return mode?-1:-2;
}
/* 125048 takes the TIM2 entries directly from Work+558's language bundle.
 * 144FD8 copies views of those textures and the original id/label/disable rows. */
gh_id_error gh_game_cockpit_roulette_start_00144fd8(gh_game_cockpit*s,const gh_bundle *language,
 const int32_t *icons,const uint16_t *ids,const uint8_t *disabled,unsigned count,uint16_t index)
{
 const unsigned o=ROULETTE_WIDGET;
 if(!s||!s->ready||!language||!icons||!ids||!disabled||!count)return GH_ID_ARGUMENT;
 if(count>35||roulette_half(s,0x41e))return GH_ID_UNSUPPORTED;
 static const uint16_t style[]={1,0,2,1,0,2,2,3,2,1,95,0,0,0,0,0,68,0,128,0,65,0,128,0,73,0,128,0,161,0,128,0,9,0,128};
 gh_id_view resolved[35];
 for(unsigned i=0;i<count;i++){
  gh_bundle_entry entry;
  if(icons[i]<0||icons[i]>=31||gh_bundle_at(language,(uint32_t)icons[i],&entry)||
     entry.size!=9280||memcmp(entry.bytes,"TIM2",4))return GH_ID_FORMAT;
  resolved[i]=(gh_id_view){entry.bytes,entry.size,entry.offset};
 }
 for(unsigned i=0;i<count;i++){
  s->roulette_texture[i]=resolved[i];
  w16(s,o+0x36c+i*2,ids[i]);
  w16(s,o+0x3b4+i*2,style[i]);
  s->fields[o+0x3fa+i]=disabled[i];
 }
 w16(s,o+0x334,count);
 w16(s,o+0x3b2,count);
 w16(s,o+0x422,index?(index>36?35:index-1):count-1);
 w16(s,o+0x4d0,95);
 gh_game_cockpit_roulette_flag(s,0x40000000u);
 return GH_ID_OK;
}

static const float roulette_scale[5]={0,1.2f,1,.8f,0};
static gh_id_error roulette_rows(gh_game_cockpit*s,gh_id_entry **bar,gh_id_entry **icon)
{
 for(unsigned i=0;i<5;i++){
  TRY(gh_game_cockpit_entry_at(s,ROULETTE_WIDGET+0x94+i*0x14,&bar[i]));
  TRY(gh_game_cockpit_entry_at(s,ROULETTE_WIDGET+0x98+i*0x14,&icon[i]));
 }
 return GH_ID_OK;
}
static void roulette_icon(gh_game_cockpit*s,gh_id_entry*icon,unsigned index)
{
 icon->texture=s->roulette_texture[index];
 icon->color_base=(icon->color_base&0xff000000u)|
    (s->fields[ROULETTE_WIDGET+0x3fa+index]&1?0x303030u:0x808080u);
 const float bounds[]={0,0,1,.5f};
 memcpy(icon->f70,bounds,sizeof bounds);
}
/* 145460's four opening phases. Reuses the same original ID entries and
 * calculations as 144C90, never allocates replacement widgets. */
static gh_id_error roulette_intro(gh_game_cockpit*s)
{
 const unsigned o=ROULETTE_WIDGET,phase=roulette_half(s,0x420);
 gh_id_entry *bar[5],*icon[5];
 TRY(roulette_rows(s,bar,icon));
 if(phase==0){
  for(unsigned i=0;i<4;i++){
   const float scale=add(bar[i]->scale_x,roulette_scale[i]/3.0f);
   if(scale>roulette_scale[i]-.001f){bar[i]->scale_x=bar[i]->scale_y=roulette_scale[i];w16(s,o+0x420,1);}
   else bar[i]->scale_x=bar[i]->scale_y=scale;
  }
 }else if(phase==1){
  unsigned row=roulette_half(s,0x422),count=roulette_half(s,0x3b2);
  if(!count||row>=count)return frame_stop(s,0x145460);
  w16(s,o+0x420,2);
  wf(s,o+0x338,1);
  for(unsigned i=0;i<5;i++){
   icon[i]->flags&=~0x08000000u;
   roulette_icon(s,icon[i],row);
   bar[i]->scale_x=bar[i]->scale_y=roulette_scale[i];
   row=(row+1)%count;
  }
 }else if(phase==2){
  const float decay=mul(frame_number(s->fields+o+0x338),.3f);
  wf(s,o+0x338,decay);
  for(unsigned i=0;i<5;i++)icon[i]->scale_x=icon[i]->scale_y=add(1,-decay);
  if(decay<.01f)w16(s,o+0x420,3);
 }else if(phase==3){
  for(unsigned i=0;i<5;i++){
   icon[i]->scale_x=icon[i]->scale_y=1;
   bar[i]->scale_x=bar[i]->scale_y=roulette_scale[i];
  }
  w16(s,o+0x41e,2);
 }else return frame_stop(s,0x145460);
 return GH_ID_OK;
}

static void roulette_scale_entry(gh_id_entry *entry,float x,float y)
{
 entry->scale_x=x;
 entry->scale_y=y;
}

static void roulette_row_style(gh_game_cockpit*s,gh_id_entry*icon,gh_id_entry*label,unsigned index)
{
 roulette_icon(s,icon,index);
 label->seed=roulette_half(s,0x3b4+index*2);
}

/* 145810 applies the original directional/confirm masks. Rows move as
 * the five allocated ID bases; there is no native menu or simulated input. */
static gh_id_error roulette_select(gh_game_cockpit*s,const gh_boot_work *work_state)
{
 const unsigned o=ROULETTE_WIDGET,count=roulette_half(s,0x3b2);
 const uint8_t *raw=(const uint8_t *)work_state;
 const uint32_t pressed=u32(raw+0x1a4);
 unsigned selected=roulette_half(s,0x422);
 if(!count||selected>=count)return frame_stop(s,0x145810);
 gh_id_entry *bar[5],*icon[5],*label[5];
 TRY(roulette_rows(s,bar,icon));
 for(unsigned i=0;i<5;i++)TRY(gh_game_cockpit_entry_at(s,o+0xa4+i*0x14,&label[i]));
 float slide=mul(frame_number(s->fields+o+0x2a4),.7f);
 float step=mul(frame_number(s->fields+o+0x338),.7f);
 if(slide<1)bar[4]->flags|=8;
 if(pressed&0x30100u){
  step=1;slide=32;
  bar[4]->flags&=~8u;
  selected=(selected+1)%count;
  w16(s,o+0x422,selected);
 }
 const int moving=slide>1;
 const float moved=add(1,-step);
 const float first_x=frame_number(s->fields+o+0x350),tail_x=frame_number(s->fields+o+0x360);
 bar[0]->pos_x=moving?add(mul(add(tail_x,-first_x),moved),first_x):first_x;
 roulette_scale_entry(bar[0],roulette_scale[0],roulette_scale[0]);
 bar[4]->pos_x=add(mul(add(frame_number(s->fields+o+0x35c),-tail_x),moved),tail_x);
 roulette_scale_entry(bar[4],mul(roulette_scale[3],moved),mul(roulette_scale[3],moved));
 unsigned row=moving?(selected+count-1)%count:selected;
 for(unsigned i=0;i<5;i++){
  if(i>0&&i<4){
   const float x=frame_number(s->fields+o+0x350+i*4);
   const float y=frame_number(s->fields+o+0x33c+i*4);
   if(moving){
    bar[i]->pos_x=add(mul(add(frame_number(s->fields+o+0x34c+i*4),-x),moved),x);
    bar[i]->pos_y=add(frame_number(s->fields+o+0x338+i*4),slide);
    const float scale=add(mul(add(roulette_scale[i-1],-roulette_scale[i]),moved),roulette_scale[i]);
    roulette_scale_entry(bar[i],scale,scale);
   }else{
    bar[i]->pos_x=x;bar[i]->pos_y=y;
    roulette_scale_entry(bar[i],roulette_scale[i],roulette_scale[i]);
   }
  }
  roulette_row_style(s,icon[i],label[i],row);
  bar[i]->color_base=(bar[i]->color_base&0xffffffu)|(i==1+(unsigned)moving?0x80000000u:0x50000000u);
  row=(row+1)%count;
 }
 wf(s,o+0x2a4,slide);wf(s,o+0x338,step);
 const uint32_t flags=u32(s->fields+o+0x90);
 if(flags&0x20000000u){w16(s,o+0x420,0);w16(s,o+0x41e,4);return GH_ID_OK;}
 const unsigned chosen=(selected+1)%count;
 const uint32_t confirm=u32(raw+0x56c)?0xau:8u;
 if(!((pressed&confirm)||(flags&0x10000000u))||(s->fields[o+0x3fa+chosen]&1))return GH_ID_OK;
 gh_id_frontier f={0};
 gh_id_entry *highlight;
 TRY(gh_game_cockpit_entry_at(s,o+0xb4,&highlight));
 gh_id_error e=gh_id_entry_reset_family_reference(base(s,o+0x150),highlight,0,&room_animation_profile,&f);
 if(e){s->frontier=f.address?f.address:0x2ac9b8;return e;}
 TRY(restart(s,o+0x150));
 icon[1]->flags&=~0x08000000u;
 w16(s,o+0x420,0);w16(s,o+0x41e,3);
 w32(s,o+0x368,0x80808080u);w32(s,o+0x364,0x80808080u);
 if(moving){
  bar[4]->flags&=~0x08000000u;
  row=selected;
  for(unsigned i=0;i<5;i++){
   bar[i]->color_base=i==1?u32(bar[i]->source+0x50):0x50808080u;
   bar[i]->pos_x=frame_number(s->fields+o+0x350+i*4);
   bar[i]->pos_y=frame_number(s->fields+o+0x33c+i*4);
   roulette_scale_entry(bar[i],roulette_scale[i],roulette_scale[i]);
   roulette_row_style(s,icon[i],label[i],row);
   row=(row+1)%count;
  }
 }
 const float highlight_uv[4]={0,.5f,1,1};
 memcpy(icon[1]->f70,highlight_uv,sizeof highlight_uv);
 wf(s,o+0x338,1);
 return GH_ID_OK;
}

static gh_id_error roulette_finish(gh_game_cockpit*s,unsigned state)
{
 const unsigned o=ROULETTE_WIDGET,phase=roulette_half(s,0x420);
 gh_id_entry *bar[5],*icon[5];
 TRY(roulette_rows(s,bar,icon));
 float scale=frame_number(s->fields+o+0x338);
 if(state==3){
  scale=mul(scale,.7f);
  wf(s,o+0x338,scale);
  if(phase<=1){
   uint32_t color=u32(s->fields+o+0x364)-0x20000000u;
   w32(s,o+0x364,color);
   if(color==0x808080u){scale=1;wf(s,o+0x338,1);w16(s,o+0x420,2);}
   else if(phase==0)w16(s,o+0x420,1);
   for(unsigned i=0;i<5;i++){
    gh_id_entry *aux;
    TRY(gh_game_cockpit_entry_at(s,o+0x9c+i*0x14,&aux));
    roulette_scale_entry(aux,mul(roulette_scale[i],add(2,-scale)),mul(roulette_scale[i],scale));
    if(i!=1)bar[i]->color_base=color;
   }
   gh_id_entry *aux;
   TRY(gh_game_cockpit_entry_at(s,o+0xb0,&aux));
   aux->color_base=color;
   return GH_ID_OK;
  }
  if(phase==2){
   const uint32_t color=u32(s->fields+o+0x368)-0x10000000u;
   w32(s,o+0x368,color);
   if(color==0x808080u)w16(s,o+0x420,3);
   icon[1]->color_base=color;
   roulette_scale_entry(icon[1],mul(roulette_scale[1],add(2,-scale)),mul(roulette_scale[1],scale));
   return GH_ID_OK;
  }
 }else if(state==4){
  if(!phase){wf(s,o+0x338,1);w16(s,o+0x420,1);return GH_ID_OK;}
  if(phase==1){
   scale=mul(scale,.3f);wf(s,o+0x338,scale);
   for(unsigned i=0;i<5;i++)roulette_scale_entry(icon[i],scale,scale);
   if(scale<.01f)w16(s,o+0x420,2);
   return GH_ID_OK;
  }
  if(phase==2){
   int closed=0;
   for(unsigned i=0;i<4;i++){
    const float cut=roulette_scale[i]/3.0f;
    roulette_scale_entry(bar[i],add(bar[i]->scale_x,-cut),add(bar[i]->scale_y,-cut));
    closed|=bar[i]->scale_x<.001f;
   }
   if(!closed)return GH_ID_OK;
  }
 }
 w16(s,o+0x420,0);
 w16(s,o+0x41e,0);
 w32(s,o+0x90,u32(s->fields+o+0x90)&0x9fffffffu);
 return GH_ID_OK;
}

/* Original 145238 updates the clock UI after the five cyclic row bases. */
static gh_id_error roulette_timer_move(gh_game_cockpit*s,const gh_cockpit_frame_callbacks*c)
{
 const unsigned o=ROULETTE_WIDGET;
 if(s->widget_step==6){
  unsigned left=roulette_half(s,0x4d0);
  if(left)--left;
  w16(s,o+0x4d0,left);
  gh_id_entry *face,*hand,*text,*overlay;
  TRY(work(s,o+0x430,0,0,&face));
  TRY(work(s,o+0x430,1,0,&hand));
  TRY(work(s,o+0x430,2,0,&text));
  TRY(work(s,o+0x480,0,0,&overlay));
  face->pos_x=overlay->pos_x=320;
  face->pos_y=overlay->pos_y=290;
  hand->rotation_speed=(float)left*6.28f/95.0f;
  text->message=0x30f2;
  s->widget_step=7;
 }
 if(s->widget_step==7){TRY(gameplay_move_base(s,o+0x430,c));s->widget_step=8;}
 if(s->widget_step==8){TRY(gameplay_move_base(s,o+0x480,c));s->widget_step=0;}
 return GH_ID_OK;
}

static gh_id_error roulette_timer_fan(gh_game_cockpit*s,const gh_cockpit_frame_callbacks*c)
{
 gh_id_view source;
 TRY(texture(s,14,&source));
 gh_cockpit_fan fan={.texture={.source=source,.width=16,.height=16,.tex0=UINT64_C(0x111408000)},
                     .color=0x80808080,.bank=6,.depth=5,.ready=1};
 const unsigned o=ROULETTE_WIDGET;
 gh_id_entry *face;
 TRY(work(s,o+0x430,0,0,&face));
 const float x=face->pos_x+1,y=face->pos_y;
 fan.x[0]=x;fan.y[0]=y;fan.v[0]=1;
 fan.x[1]=x;fan.y[1]=y-26;
 float sine,cosine;
 const float angle=((float)roulette_half(s,0x4d0)*6.284f/95.0f)/31.0f;
 TRY(gh_id_sincos_reference(angle,&sine,&cosine));
 float px=0,py=-26;
 for(unsigned i=2;i<33;i++){
  const float nx=add(mul(px,cosine),-mul(py,sine));
  py=add(mul(px,sine),mul(py,cosine));px=nx;
  fan.x[i]=add(mul(px,.9f),x);fan.y[i]=add(mul(py,.99f),y);
  fan.u[i]=(float)(i-2)/31.0f;
 }
 if(!c||!c->fan)return frame_stop(s,0x15c410);
 uint32_t f=0;
 gh_id_error result=c->fan(c->context,&fan,&f);
 if(result)s->frontier=f?f:0x15c410;
 return result;
}

static gh_id_error gameplay_widget_body(gh_game_cockpit*s,unsigned index,const gh_boot_work*work_state,const gh_cockpit_frame_callbacks*c){
 const unsigned o=registry[index].offset;const uint8_t*w=(const uint8_t*)work_state;gh_id_entry*e;unsigned list[5];
 if(s->gameplay_error){s->frontier=s->gameplay_error_frontier;return s->gameplay_error;}
 switch(index){
 case 2:{/*145238 ->145410 coldstate0. No request means no144C90. */
  unsigned state=s->fields[o+0x41e]|(unsigned)s->fields[o+0x41f]<<8;
  if(!s->widget_step){
   if(state==2)TRY(roulette_select(s,work_state));
   if(state==3||state==4)TRY(roulette_finish(s,state));
   if(state==1)TRY(roulette_intro(s));
   if(state==0&&(u32(s->fields+o+0x90)&0x40000000u)){
    unsigned count=roulette_half(s,0x3b2);
    if(!count)return frame_stop(s,0x144c90);
    for(unsigned i=0;i<5;i++)s->gauge_texture[i]=s->roulette_texture[i%count];
    TRY(gauge(s,1));
    w32(s,o+0x90,u32(s->fields+o+0x90)&~0x10000000u);
   }
  }
  if(!s->widget_step)s->widget_step=1;
  while(s->widget_step<=5){
   TRY(gameplay_move_base(s,o+0x100+(s->widget_step-1)*0x50,c));
   s->widget_step++;
  }
  if(roulette_half(s,0x41e)==2)return roulette_timer_move(s,c);
  s->widget_step=0;
  return GH_ID_OK;
 }
 case 3:/*13D100: five originalcounter advances, no wholeIDMove. */
  list[0]=o;list[1]=o+0x140;list[2]=o+0x190;list[3]=o+0xa0;list[4]=o+0xf0;return widget_moves(s,c,list,5,1);
 case 4:return action_prompt_move(s,o,c);
 case 5:/*13C318 four one-frame high-bit indicators, then clear requests. */
  if(!s->widget_step){uint32_t request=u32(s->fields+o+0x94);for(unsigned i=0;i<4;i++){TRY(gh_game_cockpit_entry_at(s,o+0x98+i*4,&e));if(request&(UINT32_C(0x80000000)>>i))e->flags&=~0x8000000u;else e->flags|=0x8000000;}w32(s,o+0x94,request&0xfffffff);}
  list[0]=o;return widget_moves(s,c,list,1,0);
 case 6:/*13F1C0's comparison is fullword, source value copied ashalf. */
  if(!s->widget_step&&u32(s->fields+o+0x9c)!=0xffff){uint16_t message=(uint16_t)u32(s->fields+o+0x9c);TRY(work(s,o,0,0,&e));e->message=message;TRY(work(s,o,1,0,&e));e->message=message;}
  list[0]=o;return widget_moves(s,c,list,1,0);
 case 7:/*13E0B0 all eight signedcounters-1 genuinely skip work. */
  for(unsigned i=0;i<8;i++)if(s->fields[o+0x33c+i]!=255)return frame_stop(s,0x13e0b0);return GH_ID_OK;
 case 8:return gh_game_cockpit_scroll_move_00146a18(s,c);
 case 9:/*13E4F0 cache9C is a nativeentry, never inferNULL fromraw0. */
  if((u32(w+0x584)&8)||(u32(w+0x58c)&0x80000000))return GH_ID_OK;
  if(!s->widget_step){
   if(!c||!c->save.bytes||c->save.size<GH_CORE_SAVE_BYTES)return frame_stop(s,0x1fa950);
   for(unsigned i=0;i<2;i++){uint32_t value=u32(c->save.bytes+0x68+i*4);TRY(gh_game_cockpit_entry_at(s,o+0x9c+i*4,&e));if(!(value&0x80000000)&&value){e->flags&=~0x8000000u;e->seed=value;}else e->flags|=0x8000000;}
   s->widget_step=1;
  }
  if(s->widget_step==1){
   TRY(gameplay_move_base(s,o,c));
   if(!u32(s->fields+o+0x90)){s->widget_step=0;return GH_ID_OK;}
   if(s->ticket.stage!=5)return frame_stop(s,0x13e4f0);
   s->widget_step=2;
  }
  for(;s->widget_step<=3;++s->widget_step){
   const unsigned id=s->widget_step-2;
   const uint32_t value=u32(s->fields+o+0x100);
   TRY(work(s,o+0xb0,(int)id,0,&e));
   if((id==0&&value)||(id==1&&s->fields[o+0x104]==1)){e->flags&=~0x8000000u;e->seed=value;}
   else e->flags|=0x8000000u;
   TRY(gameplay_move_base(s,o+0xb0,c));
  }
  s->widget_step=0;
  return GH_ID_OK;
 case 10:/* 143670 stages the canonical reward queue before the widget Move. */
  if(!s->widget_step){
   if(!c||!c->save.bytes||c->save.size<GH_CORE_SAVE_BYTES)return frame_stop(s,0x1fa710);
   uint8_t *save=c->save.bytes;
   uint32_t money=u32(save+0x20),count=u32(save+0x24),target=u32(s->fields+o+0x90);
   if(u32(w+0x594)&0x2000000u)money=999999;
   gh_id_entry *caption,*total,*gain,*label;
   TRY(gh_game_cockpit_entry_at(s,o+0x9c,&caption));
   TRY(gh_game_cockpit_entry_at(s,o+0x94,&total));
   TRY(gh_game_cockpit_entry_at(s,o+0x98,&gain));
   TRY(gh_game_cockpit_entry_at(s,o+0xa0,&label));
   if((s->fields[o+0x1c0]&3)==1&&!c->scenario_mode14)return frame_stop(s,0x143670);
   if(money!=target&&count){
    gh_id_frontier frontier={0};
    const gh_id_error status=gh_id_entry_reset_family_reference(base(s,o),gain,0,&room_animation_profile,&frontier);
    if(status){s->frontier=frontier.address;return status;}
    gain->flags&=~0x8000000u;
   }
   caption->flags|=0x8000000u;
   uint32_t seed=total->seed;
   if(seed+1000u<target)seed+=1000;else if(seed+100u<target)seed+=100;
   else if(seed+10u<target)seed+=10;else seed++;
   total->seed=target<seed?target:seed;
   if(money!=target){
    unsigned row=0;
    for(unsigned i=0;i<16&&row<count;i++){
     if(s->fields[o+0x1b0+i])continue;
     s->fields[o+0x1b0+i]=1;
     wf(s,o+0x100+4*i,(float)((i+1)*20));
     s->fields[o+0x1a0+i]=128;
     w32(s,o+0x140+4*i,u32(save+0x28+4*row++));
     w16(s,o+0x180+2*i,20);
    }
   }
   memcpy(save+0x20,&money,4);
   for(unsigned i=0;i<16;i++){
    if(s->fields[o+0x1b0+i]!=1)continue;
    const unsigned timer=o+0x180+2*i,y=o+0x100+4*i;
    const uint16_t ticks=(uint16_t)((s->fields[timer]|(unsigned)s->fields[timer+1]<<8)-1u);
    w16(s,timer,ticks);
    if((int16_t)ticks<=0){
     const volatile float next=frame_number(s->fields+y)*0.5f;
     wf(s,y,next);
     if(next<0.1f)s->fields[o+0x1b0+i]=0;
     const volatile float alpha=(float)s->fields[o+0x1a0+i]*0.8f;
     s->fields[o+0x1a0+i]=(uint8_t)(int)alpha;
    }else money-=u32(s->fields+o+0x140+4*i);
   }
   w32(s,o+0x90,money);memset(save+0x24,0,4);
   if((s->fields[o+0x1c0]&3)==1&&!*c->scenario_mode14){
    caption->flags&=~0x8000000u;
    caption->message=label->message=0x3010;
   }
   s->fields[o+0x1c0]&=0xfc;
  }
  list[0]=o;return widget_moves(s,c,list,1,0);
 default:return GH_ID_ARGUMENT;
 }
}
static gh_id_error gameplay_widget(gh_game_cockpit*s,unsigned i,const gh_boot_work*w,const gh_cockpit_frame_callbacks*c){
 fenv_t env;if(feholdexcept(&env))return GH_ID_UNSUPPORTED;if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_ID_UNSUPPORTED;}gh_id_error e=gameplay_widget_body(s,i,w,c);if(fesetenv(&env))return GH_ID_UNSUPPORTED;return e;
}

static gh_id_error middle_boss_select_00140718(gh_game_cockpit *s,unsigned selected,int force)
{
 const unsigned widget=0x1e90;
 uint8_t *timer=s->fields+widget+0x384;
 if(*timer&&!force)return GH_ID_OK;
 *timer=(uint8_t)(*timer+10);
 s->middle_boss_draw_order[0]=base(s,widget+0xc0+selected*0x50);
 gh_id_entry *entry;
 TRY(work(s,widget+0xc0+selected*0x50,0,0,&entry));
 entry->color_base=(entry->color_base&0xffffffu)|0x80000000u;
 unsigned order=1;
 for(unsigned i=selected;i>0;i--){
  const unsigned offset=widget+0xc0+(i-1)*0x50;
  s->middle_boss_draw_order[order++]=base(s,offset);
  TRY(work(s,offset,0,0,&entry));
  entry->color_base=(entry->color_base&0xffffffu)|0x20000000u;
 }
 for(unsigned i=selected+1;i<s->fields[widget+0x358];i++){
  const unsigned offset=widget+0xc0+i*0x50;
  s->middle_boss_draw_order[order++]=base(s,offset);
  TRY(work(s,offset,0,0,&entry));
  entry->color_base=(entry->color_base&0xffffffu)|0x20000000u;
 }
 return GH_ID_OK;
}

static gh_id_error middle_boss_cleanup_00140860(gh_game_cockpit *s,int clear_all)
{
 const unsigned widget=0x1e90;
 uint8_t *count=s->fields+widget+0x358;
 for(unsigned i=0;i<*count;){
  int dead;
  /* A matched actor was explicitly forgotten before native allocation
   * release. Do not dereference it, or turn an arbitrary NULL into success. */
  if (!s->middle_boss_actors[i] && (s->middle_boss_forgotten & (1u << i)))
    dead = 1;
  else if (gh_enemy_placement_dead_0028fb38(s->gameplay.room, s->middle_boss_actors[i], &dead))
    return frame_stop(s, 0x28fb38);
  if(!dead&&!clear_all){i++;continue;}
  const unsigned bar=widget+0xc0+i*0x50;
  TRY(restart(s,bar));
  s->middle_boss_actors[i]=NULL;
  s->middle_boss_names[i]=(gh_id_texture){0};
  w32(s,widget+0x2c0+i*4,0x3f800000u);
  w32(s,widget+0x2d4+i*4,0x3f800000u);
  w32(s,widget+0x2e8+i*4,0x3f800000u);
  w16(s,widget+0x2fc+i*2,0);
  w32(s,widget+0xa8+i*4,0);
  for(unsigned j=i;j+1<*count;j++){
   s->middle_boss_actors[j]=s->middle_boss_actors[j+1];
   s->middle_boss_names[j]=s->middle_boss_names[j+1];
   static const unsigned shifted_fields[]={0x2c0,0x2d4,0x2e8,0xa8};
   for(unsigned k=0;k<sizeof(shifted_fields)/sizeof(shifted_fields[0]);k++){
    const unsigned slot=widget+shifted_fields[k]+j*4;
    w32(s,slot,u32(s->fields+slot+4));
   }
   memcpy(s->fields+widget+0x2fc+j*2,s->fields+widget+0x2fc+(j+1)*2,2);
   memcpy(s->fields+widget+0x308+j*16,s->fields+widget+0x308+(j+1)*16,16);
   memcpy(s->fields+widget+0x270+j*16,s->fields+widget+0x270+(j+1)*16,12);
  }
  TRY(middle_boss_select_00140718(s,(unsigned)*count-1,1));
  s->middle_boss_forgotten=(uint8_t)((s->middle_boss_forgotten&((1u<<i)-1u))|
      ((s->middle_boss_forgotten>>(i+1u))<<i));
  --*count;
  s->middle_boss_actors[*count]=NULL;
 }
 return GH_ID_OK;
}

static const gh_id_middle_boss_label *middle_boss_name(uint32_t dependency)
{
 for(size_t i=0;i<sizeof(gh_id_middle_boss_labels)/sizeof(gh_id_middle_boss_labels[0]);++i)
  if(gh_id_middle_boss_labels[i].dependency==dependency)return gh_id_middle_boss_labels+i;
 return NULL;
}
/* 13CD7C and 1402C8 both use SUB.S, MUL.S, SUB.S. Each EE
 *single operation flushes a denormal operand/result to signed zero.
 *Retain this module's explicit nearest-binary32 reference without changing the
 *caller floating-point environment. */
static float boss_scale_scalar(float value)
{
  uint32_t raw;
  memcpy(&raw, &value, 4);
  if (!(raw & 0x7f800000u)) {
    raw &= 0x80000000u;
    memcpy(&value, &raw, 4);
  }
  return value;
}
static float boss_trailing_scale(float delayed, float hp)
{
  delayed = boss_scale_scalar(delayed);
  hp = boss_scale_scalar(hp);
  const float delta = boss_scale_scalar(add(delayed, -hp));
  const float cut = boss_scale_scalar(mul(delta, .07f));
  return boss_scale_scalar(add(delayed, -cut));
}
static gh_id_error middle_boss_move_0013f5d0(gh_game_cockpit *s,const gh_boot_work *work_state,
 const gh_cockpit_frame_callbacks *callbacks)
{
 const unsigned widget=0x1e90;
 const uint8_t *work_bytes=(const uint8_t *)work_state;
 if((u32(work_bytes+0x584)&8)||(u32(work_bytes+0x58c)&0x80000000u))return GH_ID_OK;
 if(!(s->hud_cold_known&2))return frame_stop(s,0x140860);
 if(!s->fields[widget+0x358]&&!u32(s->fields+widget+0xa0))return GH_ID_OK;
 /* Original13F5D0 is shared across rooms; only recovered name profiles
  * below are admitted. R203 and R403 register three bars (20B, 208, 21C). */
 const unsigned limit=(work_state->room==0x203||work_state->room==0x403)?3u:2u;
 if(s->fields[widget+0x358]>limit||s->middle_boss.stage!=8||
    !s->gameplay.room||!u32(s->fields+widget+0xa0))return frame_stop(s,0x140860);
 TRY(middle_boss_cleanup_00140860(s,!!(u32(work_bytes+0x5e4)&0x20000000u)));
 const unsigned count=s->fields[widget+0x358];
 gh_id_entry *root,*caption;
 TRY(work(s,widget,0,0,&root));
 TRY(work(s,widget,2,0,&caption));
 if(!root->source)return frame_stop(s,0x14048c);
 for(unsigned i=0;i<count;i++){
  const unsigned bar=widget+0xc0+i*0x50;
  const unsigned bank=i*4,uv=i*16;
  const uint8_t *actor=s->middle_boss_actors[i]->bytes;
  const uint32_t dependency=u32(actor+0x564);
  const gh_id_middle_boss_label *label=middle_boss_name(dependency);
  /* The late encounters register concrete EM1F/76/79 actors. A changed
   * dependency on an existing bar cannot turn EM78 into that owner. */
  if (!label || ((dependency == 0x21f || dependency == 0x279 || dependency == 0x276) && (u32(actor + 0x2fc) >> 16) != dependency))
    return frame_stop(s, 0x13ffd0);
  int16_t maximum,current,timer;
  memcpy(&maximum,actor+0x548,2);
  memcpy(&current,actor+0x54a,2);
  memcpy(&timer,s->fields+widget+0x2fc+i*2,2);
  if(maximum<=0)continue;
  const volatile float hp=(float)current/(float)maximum;
  const unsigned flags=u32(s->fields+widget+0xa8+bank);
  if(flags&0x80000000u)return frame_stop(s,0x14016c);
  gh_id_entry *position,*fill,*lag;
  TRY(work(s,bar,0,0,&position));
  TRY(work(s,bar,1,0,&fill));
  TRY(work(s,bar,2,0,&lag));
  if(!(flags&0x40000000u)){
   TRY(gh_id_texture_open(s->manager,0xd,label->texture,s->middle_boss_names+i));
   w32(s,widget+0x308+uv,label->left);
   w32(s,widget+0x30c+uv,label->top);
   w32(s,widget+0x310+uv,label->right);
   w32(s,widget+0x314+uv,label->bottom);
   position->color_base=(position->color_base&0xffffffu)|(i?0x20000000u:0x80000000u);
   wf(s,widget+0x274+uv,root->pos_y);
   wf(s,widget+0x2e8+bank,hp);
   w32(s,widget+0xa8+bank,flags|0x40000000u);
  }
  /* 140104 starts each damaged bar's independent 30-frame shadow timer.
   * 140718 applies the 10-frame throttle to switching the selected label. */
  gh_id_base *actor_bar=base(s,bar);
  if(frame_number(s->fields+widget+0x2e8+bank)!=hp){
   timer=30;
   if(s->middle_boss_draw_order[0]!=actor_bar)
    TRY(middle_boss_select_00140718(s,i,0));
  }
  if(s->middle_boss_draw_order[0]==actor_bar){
   gh_id_entry *name;
   TRY(work(s,widget,1,0,&name));
   name->texture=s->middle_boss_names[i].source;
  }
  fill->f70[0]=frame_number(s->fields+widget+0x30c+uv);
  fill->f70[1]=frame_number(s->fields+widget+0x308+uv);
  fill->f70[2]=frame_number(s->fields+widget+0x314+uv);
  fill->f70[3]=frame_number(s->fields+widget+0x310+uv);
  fill->scale_x=hp;
  const float delayed=frame_number(s->fields+widget+0x2d4+bank);
  lag->scale_x=delayed;
  if(timer)w16(s,widget+0x2fc+i*2,(uint16_t)((unsigned)timer-1u));
  else wf(s,widget+0x2d4+bank,boss_trailing_scale(delayed,hp));
  wf(s,widget+0x2e8+bank,hp);
  const float target=add(add(frame_number(root->source+0xc),mul(14.0f,(float)i)),14.0f);
  const float old_y=frame_number(s->fields+widget+0x274+uv);
  position->pos_x=add(mul((float)i,6.0f),75.0f);
  position->pos_y=add(old_y,mul(add(target,-old_y),.5f));
  const int visible=!!(u32(s->fields+widget+0x90)&0x80000000u);
  wf(s,widget+0x274+uv,visible?position->pos_y:-100.0f);
  TRY(gameplay_move_base(s,bar,callbacks));
 }
 caption->flags&=~0x08000000u;
 const float goal_x=frame_number(root->source+8);
 const float goal_y=frame_number(root->source+0xc);
 wf(s,widget+0x94,goal_x);
 wf(s,widget+0x98,goal_y);
 if(count){
  root->pos_x=fminf(add(root->pos_x,10.0f),goal_x);
  root->pos_y=fminf(add(root->pos_y,10.0f),goal_y);
 }else{
  root->pos_x=fmaxf(add(root->pos_x,-10.0f),-100.0f);
  root->pos_y=fmaxf(add(root->pos_y,-10.0f),goal_y);
 }
 if(!(u32(s->fields+widget+0x90)&0x80000000u))root->pos_x=-100.0f;
 if(s->fields[widget+0x384])--s->fields[widget+0x384];
 return gameplay_move_base(s,widget,callbacks);
}

static gh_id_error middle_boss_move(gh_game_cockpit *s,const gh_boot_work *work_state,
 const gh_cockpit_frame_callbacks *callbacks)
{
 fenv_t environment;
 if(feholdexcept(&environment))return GH_ID_UNSUPPORTED;
 if(fesetround(FE_TONEAREST)){(void)fesetenv(&environment);return GH_ID_UNSUPPORTED;}
 gh_id_error status=middle_boss_move_0013f5d0(s,work_state,callbacks);
 return fesetenv(&environment)?GH_ID_UNSUPPORTED:status;
}

/* Original 13C950 for the R104 single boss. */
static gh_id_error r104_boss_move(gh_game_cockpit *s,const uint8_t *work,
 const gh_cockpit_frame_callbacks *callbacks)
{
 const unsigned widget=0x1dc0;
 const uint8_t *actor=s->single_boss_actor->bytes;
 int16_t maximum,current;
 memcpy(&maximum,actor+0x548,sizeof(maximum));
 memcpy(&current,actor+0x54a,sizeof(current));
 if(!u32(s->fields+widget+0x94)||(u32(work+0x584)&8u)||
    (u32(work+0x58c)&0x80000000u)||!maximum)return GH_ID_OK;
 uint32_t flags=u32(s->fields+widget+0xa0);
 if(u32(work+0x5e4)&0x20000000u){
  w32(s,widget+0xa0,flags&~0x40000000u);
  return GH_ID_OK;
 }
 gh_id_entry *fill=s->boss_entries[0],*trailing=s->boss_entries[1];
 gh_id_entry *name=s->boss_entries[2],*vertical=s->boss_entries[3],*horizontal=s->boss_entries[4];
 if(!fill||!trailing||!name||!vertical||!horizontal||!vertical->source||!horizontal->source)
  return frame_stop(s,0x13c950);
 const volatile float ratio=(float)current/(float)maximum;
 if(!(flags&0x40000000u)){
  wf(s,widget+0xb0,ratio);
  wf(s,widget+0xac,ratio);
  w32(s,widget+0xb8,1);
  const uint32_t fill_uv[]={0x3e1eb852,0x3f000000,0x3e2f9db2,0x3f100000};
  const uint32_t trailing_uv[]={0x3e1eb852,0x3f200000,0x3e2f9db2,0x3f300000};
  memcpy(fill->f70,fill_uv,sizeof(fill_uv));
  memcpy(trailing->f70,trailing_uv,sizeof(trailing_uv));
  w16(s,widget+0xb4,0);
  flags|=0x40000000u;
  w32(s,widget+0xa0,flags);
 }
 unsigned hold=s->fields[widget+0xb4]|(unsigned)s->fields[widget+0xb5]<<8;
 if(frame_number(s->fields+widget+0xac)!=ratio)hold=40;
 fill->scale_x=ratio;
 if(!hold){
  const float before=frame_number(s->fields+widget+0xa8);
  trailing->scale_x=before;
  wf(s,widget+0xa8,boss_trailing_scale(before,ratio));
 }else{
  w16(s,widget+0xb4,hold-1);
 }
 wf(s,widget+0xac,ratio);
 vertical->pos_y=fminf(add(vertical->pos_y,10.0f),frame_number(vertical->source+0xc));
 horizontal->pos_x=fminf(add(horizontal->pos_x,10.0f),frame_number(horizontal->source+8));
 if(!(flags&0x20000000u))vertical->pos_y=horizontal->pos_x=-100.0f;
 name->b8b=(uint8_t)(s->fields[widget+0xb8]-1);
 return gameplay_move_base(s,widget,callbacks);
}

gh_id_error gh_game_cockpit_move_00140e58(gh_game_cockpit*s,const gh_boot_work*work_state,const gh_cockpit_frame_callbacks*c){
 if(!s||!s->ready||!s->room_ready||!work_state)return GH_ID_ARGUMENT;const uint8_t*w=(const uint8_t*)work_state;s->frontier=0;
 if(!s->update_stage){if(u32(w+0x58c)&0x80000000)return GH_ID_OK;
  if(!(u32(w+0x5d8)&0x40000)){s->update_stage=10;}
  else{if(u32(s->fields+0x15bc)!=0xffff){gh_id_entry*a,*b;TRY(gh_game_cockpit_entry_at(s,0x15b0,&a));TRY(gh_game_cockpit_entry_at(s,0x15b4,&b));uint32_t n=u32(s->fields+0x15bc)&0xffff;a->seed=(a->seed&0xffff0000)|n;b->seed=(b->seed&0xffff0000)|n;}s->update_stage=1;}
 }
 if(s->update_stage==10){
  /* Original 13C950 returns for a cold widget or when the boss pointer is NULL. */
  const unsigned widget=0x1dc0;
  if(!(s->hud_cold_known&1)||
     (s->boss.stage&&!s->last_boss?(s->boss.stage!=2||!base(s,widget)->owns_run||u32(s->fields+widget+0x9c)):
      (u32(s->fields+widget+0x94)||base(s,widget)->owns_run)))return frame_stop(s,0x13c950);
  if(s->single_boss_actor)TRY(r104_boss_move(s,w,c));
  s->update_stage=11;
 }
 if(s->update_stage==11){TRY(middle_boss_move(s,work_state,c));s->update_stage=12;}
 if(s->update_stage==12){
  /* 13E980..13E98C returns early until the final boss registers an actor. */
  if(!(s->hud_cold_known&4)||(s->last_boss?
    (s->boss.stage!=2||!base(s,0x2220)->owns_run||!u32(s->fields+0x22b4)||u32(s->fields+0x22bc)):
    (u32(s->fields+0x22b4)||base(s,0x2220)->owns_run)))return frame_stop(s,0x13e970);
  s->update_stage=13;
 }
 if(s->update_stage==13){if(u32(s->fields+0x1a20+0xb0)){unsigned state=s->fields[0x1a20+0xb8];if(!s->gameplay_error&&state>=1&&state<=5)TRY(gh_game_cockpit_tutorial_move_001471f0(s));TRY(gameplay_move_base(s,0x1a20,c));}s->update_stage=14;}
 if(s->update_stage==14){/* First true registeredwidget,unlessoriginal77 gate. */if(!s->fields[0x6e0+0x77])TRY(gameplay_radar(s,c));s->gameplay_index=1;s->update_stage=15;}
 if(s->update_stage==15){while(s->gameplay_index<11){unsigned i=s->gameplay_index;if(!s->fields[registry[i].offset+0x77]){if(i==1)TRY(gh_game_cockpit_heat_move_00142060(s,work_state,c));else TRY(gameplay_widget(s,i,work_state,c));}s->gameplay_index++;}s->update_stage=2;}
 if(s->update_stage==1){TRY(frame_move_base(s,0x1520,c));s->update_stage=2;}
 if(s->update_stage==2){int a=(s->single_boss_actor||u32(s->fields+0x1e5c))&&(u32(s->fields+0x1e60)&0x20000000);int b=s->fields[0x21e8]&&(u32(s->fields+0x1f20)&0x80000000);int d=u32(s->fields+0x22bc)&&(u32(s->fields+0x22c0)&0x20000000);if(a||b||d)s->fields[0x1ca0]|=2;if(a||b)s->fields[0x1db4]|=1;else if(d)s->fields[0x1db4]|=2;s->update_stage=3;}
 if(u32(w+0x584)&0x20000){if(!c||!c->set_draw_order)return frame_stop(s,0x2c7850);uint32_t f=0;gh_id_error e=c->set_draw_order(c->context,6,5,&f);if(e){s->frontier=f?f:0x2c7850;return e;}}
 s->update_stage=s->gameplay_index=s->radar_move_stage=s->radar_move_index=0;s->gameplay_error=GH_ID_OK;s->gameplay_error_frontier=0;return GH_ID_OK;
}
static gh_id_error frame_trans_base(gh_game_cockpit *s,gh_id_base *drawing,
 const gh_cockpit_frame_callbacks *c)
{
 if(!c||!c->trans)return frame_stop(s,0x2aac28);
 uint32_t frontier=0;
 gh_id_error status=c->trans(c->context,drawing,&frontier);
 if(status)s->frontier=frontier?frontier:0x2aac28;
 return status;
}

static gh_id_error frame_trans(gh_game_cockpit*s,unsigned o,const gh_cockpit_frame_callbacks*c)
{
 return frame_trans_base(s,base(s,o),c);
}

/* The selected boss bar is first in the original reverse-priority draw list. */
static gh_id_error middle_boss_draw_00140638(gh_game_cockpit *s,const uint8_t *work,
 const gh_cockpit_frame_callbacks *c)
{
 const unsigned widget=0x1e90;
 if(!u32(s->fields+widget+0xa0)||(u32(work+0x584)&8)||
    (u32(work+0x58c)&0x80000000u)||!(u32(s->fields+widget+0x90)&0x80000000u))
  return GH_ID_OK;
 if(!c)return frame_stop(s,0x1fc708);
 if(c->save.bytes){
  if(c->save.size<0xbbc)return frame_stop(s,0x1fc708);
  if(c->save.bytes[0xbba]&1)return GH_ID_OK;
 }

 const unsigned count=s->fields[widget+0x358];
 if(count>sizeof(s->middle_boss_draw_order)/sizeof(s->middle_boss_draw_order[0]))
  return frame_stop(s,0x140638);
 while(s->middle_boss_draw_index<count){
  gh_id_base *drawing=s->middle_boss_draw_order[s->middle_boss_draw_index];
  if(!drawing)break;
  TRY(frame_trans_base(s,drawing,c));
  ++s->middle_boss_draw_index;
 }
 TRY(frame_trans(s,widget,c));
 s->middle_boss_draw_index=0;
 return GH_ID_OK;
}
static gh_id_error radar_prefix(gh_game_cockpit*s){
 if(!s->frame_bound)return frame_stop(s,0x144368);unsigned frame=s->fields[0x6e0+0x5dc];if(frame>=16)return frame_stop(s,0x144368);
 fenv_t env;if(feholdexcept(&env))return GH_ID_UNSUPPORTED;if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_ID_UNSUPPORTED;}
 unsigned i=0,j=0;while(i<3&&s->radar_curve[i+1][0]<=(float)frame)i++;while(j<3&&s->radar_color_curve[j+1][0]<=frame)j++;
 volatile float a=(float)frame-s->radar_curve[i][0],b=s->radar_curve[i+1][0]-s->radar_curve[i][0],q=a/b;
 volatile float delta=s->radar_curve[i+1][1]-s->radar_curve[i][1],v=delta*q;float scale=add(v,s->radar_curve[i][1]);
 volatile float colorq=((float)frame-(float)s->radar_color_curve[j][0])/(float)(s->radar_color_curve[j+1][0]-s->radar_color_curve[j][0]);uint8_t color[4];
 for(unsigned k=0;k<4;k++){int old=s->radar_color_curve[j][k+1],next=s->radar_color_curve[j+1][k+1];volatile float p=(float)(next-old)*colorq;color[k]=(uint8_t)(old+(int)p);}
 if(fesetenv(&env))return GH_ID_UNSUPPORTED;
 unsigned pulse=(s->radar_pulse+5u)&255u;s->radar_pulse=(uint8_t)(pulse>128?0:pulse);
 wf(s,0x6e0+0x5d4,scale);s->fields[0x6e0+0x5db]=color[0];s->fields[0x6e0+0x5d8]=color[1];s->fields[0x6e0+0x5d9]=color[2];s->fields[0x6e0+0x5da]=color[3];s->fields[0x6e0+0x5dc]=(uint8_t)((frame+1)&15);return GH_ID_OK;
}
static gh_id_error radar_make_quad(const gh_game_cockpit *s,unsigned record,
 unsigned code,gh_cockpit_radar_quad *quad)
{
 fenv_t env;
 if(feholdexcept(&env))return GH_ID_UNSUPPORTED;
 if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_ID_UNSUPPORTED;}
 const unsigned o=0x6e0;
 float size=code==4?10.0f:code==5?3.5f:code==6?4.3f:2.0f;
 uint32_t rgba=u32(s->fields+record+8);
 if(code==1){
  size=mul(frame_number(s->fields+o+0x5d4),7.0f);
  rgba=u32(s->fields+o+0x5d8);
 }else if(code==4)rgba=((uint32_t)s->radar_pulse<<24)|0x808080;
 float x=frame_number(s->fields+record),y=frame_number(s->fields+record+4);
 gh_cockpit_radar_quad out={.texture=s->icon_texture,
  .xy={add(x,-size),add(y,-size),add(x,size),add(y,size)},.rgba=rgba};
 memcpy(out.uv,s->radar_uv[code],sizeof(out.uv));
 if(fesetenv(&env))return GH_ID_UNSUPPORTED;
 *quad=out;
 return GH_ID_OK;
}

static gh_id_error radar_draw_markers(gh_game_cockpit *s,const gh_cockpit_frame_callbacks *c)
{
 const unsigned o=0x6e0;
 unsigned count=u32(s->fields+o+0x49c);
 if(count>64)return frame_stop(s,0x144368);
 if(!s->radar_draw_pass)s->radar_draw_pass=1;
 while(s->radar_draw_pass<7){
  while(s->radar_draw_index<count){
   unsigned record=o+0x9c+s->radar_draw_index*16;
   unsigned code=s->fields[record+12];
   if(code!=s->radar_draw_pass&&code!=8&&code!=9){
    if(code>=7||!s->icon_texture.bytes||!c||!c->radar)return frame_stop(s,0x15bcf0);
    gh_cockpit_radar_quad quad;
    gh_id_error e=radar_make_quad(s,record,code,&quad);
    if(e)return frame_stop(s,0x144888);
    /* 144844 starts the key pulse at scale zero. A zero-area GS sprite
     * after 15BCF0's 12.4 coordinate conversion covers no pixels. */
    if(code==1&&((int)(quad.xy[0]*16)>=(int)(quad.xy[2]*16)||
                 (int)(quad.xy[1]*16)>=(int)(quad.xy[3]*16))){
     s->radar_draw_index++;
     continue;
    }
    uint32_t frontier=0;
    e=c->radar(c->context,&quad,&frontier);
    if(e){s->frontier=frontier?frontier:0x15bcf0;return e;}
    if(code==4){s->fields[record+12]=3;continue;}
   }
   s->radar_draw_index++;
  }
  s->radar_draw_pass++;
  s->radar_draw_index=0;
 }
 while(s->radar_draw_index<count){
  unsigned record=o+0x9c+s->radar_draw_index*16;
  unsigned code=s->fields[record+12];
  if(code==8||code==9){
   unsigned bo=o+(code==8?0x500:0x550);
   if(!s->radar_arrow_moved){
    gh_id_entry *entry;
    TRY(gh_game_cockpit_entry_at(s,o+(code==8?0x5a4:0x5a8),&entry));
    entry->rotation_speed=frame_number(s->fields+record);
    TRY(gameplay_move_base(s,bo,c));
    s->radar_arrow_moved=1;
   }
   TRY(frame_trans(s,bo,c));
   s->radar_arrow_moved=0;
  }
  s->radar_draw_index++;
 }
 return GH_ID_OK;
}

/* Original 13D400 and 13D698. The five anchored custom work records are
 * initially inactive. 2D5DA8 caches four entry values, 2D6490 hides them,
 * and 2D5DE0 changes nothing before the save-specific 13DB50 setup. */
static gh_id_error game_over_panel_initialize(gh_game_cockpit *s,const gh_cockpit_frame_callbacks *c)
{
 if(s->game_over_step==0){
  w16(s,0x92,0);
  s->game_over_step=1;
 }
 if(s->game_over_step==1){
  while(s->game_over_entry<11){
   int id=(int)s->game_over_entry;
   gh_id_entry *entry;
   TRY(work(s,0,id,0x94+4*(unsigned)id,&entry));
   TRY(gh_id_entry_restore_source_002aa2d0(base(s,0),entry));
   TRY(reset_family(s,0,id,0));
   ++s->game_over_entry;
  }
  TRY(restart(s,0));
  gh_id_entry *grow;
  TRY(work(s,0,4,0,&grow));
  grow->scale_x=grow->f70[2]=0.0f;
  s->fields[0x90]=1;
  s->game_over_step=2;
 }
 if(s->game_over_step==2){
  TRY(gameplay_move_base(s,0,c));
  TRY(restart(s,0xd0));
  s->game_over_step=3;
 }
 if(s->game_over_step==3){
  for(unsigned i=0;i<5;i++){
   unsigned off=0x120+0x7c*i;
   gh_id_entry *entry;
   TRY(work(s,0xd0,(int)i,off+4,&entry));
   wf(s,off+0xc,entry->pos_x);
   wf(s,off+0x10,entry->pos_y);
   w32(s,off+0x4c,entry->color_base);
   s->fields[off+0x78]=(uint8_t)entry->layer;
   entry->flags|=0x20000000u;
  }
  s->game_over_step=4;
 }
 TRY(gameplay_move_base(s,0xd0,c));
 s->fields[0x38c]=0;
 s->game_over_step=s->game_over_entry=0;
 return GH_ID_OK;
}

static gh_id_error game_over_panel_grow(gh_game_cockpit *s,const gh_cockpit_frame_callbacks *c)
{
 gh_id_entry *grow;
 TRY(work(s,0,4,0,&grow));
 if(!grow->source)return frame_stop(s,0x13d698);
 if(s->game_over_step==1){
  grow->scale_x=add(grow->scale_x,0.03f);
  grow->f70[2]=add(grow->f70[2],0.0207f);
  s->game_over_entry=0;
  s->game_over_step=grow->scale_x>=1.0f?2:4;
 }
 if(s->game_over_step==2){
  grow->scale_x=frame_number(grow->source+0x28);
  grow->f70[2]=frame_number(grow->source+0x48);
  base(s,0)->playing=1;
  const int entries[]={7,1,2};
  while(s->game_over_entry<3){
   const int id=entries[s->game_over_entry];
   gh_id_entry *entry;
   TRY(work(s,0,id,0,&entry));
   entry->flags&=~0x08000000u;
   TRY(reset_family(s,0,id,0));
   ++s->game_over_entry;
  }
  w16(s,0x92,1);
  s->game_over_step=3;
 }
 if(s->game_over_step==3){
  TRY(gameplay_move_base(s,0,c));
  s->game_over_step=4;
 }
 if(s->game_over_step==4){
  TRY(gameplay_move_base(s,0xd0,c));
  s->game_over_step=5;
 }
 if(s->game_over_step==5){
  TRY(gameplay_move_base(s,0,c));
  s->game_over_step=6;
 }
 return GH_ID_OK;
}

static gh_id_error game_over_show_entry(gh_game_cockpit *s,int id)
{
 gh_id_entry *entry;
 TRY(work(s,0,id,0,&entry));
 entry->flags&=~0x08000000u;
 return reset_family(s,0,id,0);
}

static gh_id_error game_over_sound(gh_game_cockpit *s,const gh_cockpit_frame_callbacks *c,unsigned program)
{
 if(!c->game_over_sound)return frame_stop(s,0x2cb8a0);
 uint32_t pc=0;
 gh_id_error result=c->game_over_sound(c->context,program,&pc);
 if(result)s->frontier=pc?pc:0x2cb8a0;
 return result;
}

/* Original 13D7B0. Sound callbacks suspend a single selection iteration;
 * they cannot toggle the selection or increment continue statistics twice. */
static gh_id_error game_over_choose(gh_game_cockpit *s,const uint8_t *w,const gh_cockpit_frame_callbacks *c)
{
 const uint32_t low=u32(w+0x1a0),high=u32(w+0x1a4);
 if(s->game_over_choice_step==0){
  int selection=s->fields[0x90],next=selection;
  if(selection==1&&((low&0x04000000u)||(high&0x00080000u)))next=0;
  else if(selection==0&&((low&0x08000000u)||(high&0x00040000u)))next=1;
  s->game_over_accepted=(low&0x10000000u)!=0;
  if(next!=selection){
   TRY(game_over_show_entry(s,next?2:3));
   TRY(flag_entry(s,0,next?3:2,0x08000000u,0));
   s->fields[0x90]=(uint8_t)next;
   s->game_over_choice_step=1;
  }else s->game_over_choice_step=2;
 }
 if(s->game_over_choice_step==1){
  TRY(game_over_sound(s,c,0x15f));
  s->game_over_choice_step=2;
 }
 if(s->game_over_choice_step==2){
  if(s->game_over_accepted){
   base(s,0)->playing=1;
   TRY(game_over_sound(s,c,0x15e));
   s->game_over_choice_step=3;
  }else s->game_over_choice_step=5;
 }
 if(s->game_over_choice_step==3){
  const int retry=s->fields[0x90];
  TRY(game_over_show_entry(s,retry?5:6));
  TRY(flag_entry(s,0,retry?2:3,0x08000000u,0));
  TRY(flag_entry(s,0,0,0,0x08000000u));
  TRY(flag_entry(s,0,9,0,0x10000000u));
  TRY(reset_family(s,0,9,0));
  TRY(reset_family(s,0,0,0));
  if(retry){
   uint8_t *save=c->save.bytes;
   const unsigned a=(save[0x12]|(unsigned)save[0x13]<<8)+1;
   const unsigned b=(save[0xbb8]|(unsigned)save[0xbb9]<<8)+1;
   save[0x12]=(uint8_t)a;save[0x13]=(uint8_t)(a>>8);
   save[0xbb8]=(uint8_t)b;save[0xbb9]=(uint8_t)(b>>8);
   ++s->gameplay.init->continue_count;
  }
  s->game_over_choice_step=4;
 }
 if(s->game_over_choice_step==4){
  TRY(gameplay_move_base(s,0,c));
  w16(s,0x92,2);
  s->game_over_choice_step=5;
 }
 if(s->game_over_choice_step==5){
  gh_id_entry *timer;
  TRY(work(s,0,1,0,&timer));
  if((uint16_t)timer->jitter[4]>15&&!(timer->flags&0x08000000u)){
   TRY(flag_entry(s,0,8,0,0x08000000u));
   TRY(gameplay_move_base(s,0,c));
  }
  s->game_over_choice_step=0;
  s->game_over_step=4;
 }
 return GH_ID_OK;
}

static gh_id_error game_over_panel_wait(gh_game_cockpit *s,const gh_cockpit_frame_callbacks *c)
{
 if(s->game_over_step==1){
  gh_id_entry *entry;
  TRY(work(s,0,0,0,&entry));
  if(entry->flags&0x400u){
   TRY(gameplay_move_base(s,0,c));
   w16(s,0x92,3);
  }
  s->game_over_step=4;
 }
 return GH_ID_OK;
}

static gh_id_error game_over_trans(gh_game_cockpit *s,const uint8_t *w,const gh_cockpit_frame_callbacks *c)
{
 if(s->fields[0x23bc]==0){
  if(!c||!c->scenario_mode14||!s->gameplay_bound)return frame_stop(s,0x1410a8);
  if(*c->scenario_mode14||(s->gameplay.init->cheat_00568240.flags00&8))
   return frame_stop(s,0x307208);
  TRY(game_over_panel_initialize(s,c));
  w16(s,0x23be,150);
  s->fields[0x23bc]=1;
  return GH_ID_OK;
 }
 if(s->fields[0x23bc]==2){
  /* Case2 shares Main5 teardown. Retry keeps the selected room/pose;
   * No follows the original2BE998 title jump, through its own host binding. */
  if(!c)return frame_stop(s,0x2be980);
  gh_id_error (*chosen)(void *,uint32_t *)=s->fields[0x90]?c->game_over_retry:c->game_over_return_title;
  if(!chosen)return frame_stop(s,0x2be980);
  uint32_t f=0;
  gh_id_error result=chosen(c->context,&f);
  if(result){s->frontier=f?f:0x2be980;return result;}
  s->fields[0x23bc]=0;
  return GH_ID_OK;
 }
 if(s->fields[0x23bc]!=1)return frame_stop(s,0x1410a8);
 if(!c||!c->save.bytes||c->save.size<GH_CORE_SAVE_BYTES||!s->gameplay_bound)return frame_stop(s,0x13d540);
 if(u32(c->save.bytes+0x14)&0x04000000u)return frame_stop(s,0x13db50);
 if(!s->game_over_step){
  const unsigned ticks=s->fields[0x23be]|(unsigned)s->fields[0x23bf]<<8;
  if(ticks&&ticks<0x8000)w16(s,0x23be,ticks-1);
  else{
   /* 1410A8 keeps drawing the selection after the 150-frame gameplay delay. */
   if(!c->game_over_timeout)return frame_stop(s,0x31bd88);
   uint32_t frontier=0;
   gh_id_error result=c->game_over_timeout(c->context,&frontier);
   if(result){s->frontier=frontier?frontier:0x31bd88;return result;}
  }
  s->game_over_step=1;
 }
 if(s->game_over_step<4){
  switch(s->fields[0x92]){
   case 0:TRY(game_over_panel_grow(s,c));break;
   case 1:TRY(game_over_choose(s,w,c));break;
   case 2:TRY(game_over_panel_wait(s,c));break;
   default:return frame_stop(s,0x13d540);
  }
 }
 if(s->game_over_step==4){
  TRY(gameplay_move_base(s,0xd0,c));
  s->game_over_step=5;
 }
 if(s->game_over_step==5){
  TRY(gameplay_move_base(s,0,c));
  s->game_over_step=6;
 }
 if(s->game_over_step==6){
  if(!(u32(w+0x5e4)&0x0a000000u))TRY(frame_trans(s,0,c));
  s->game_over_step=7;
 }
 if(s->fields[0x92]==3){
  if(!c->game_over_fade)return frame_stop(s,0x307208);
  uint32_t f=0;
  gh_id_error result=c->game_over_fade(c->context,&f);
  if(result){s->frontier=f?f:0x307208;return result;}
  s->fields[0x23bc]=2;
 }
 s->game_over_step=0;
 return GH_ID_OK;
}

gh_id_error gh_game_cockpit_trans_001410a8(gh_game_cockpit*s,const gh_boot_work*work_state,const gh_cockpit_frame_callbacks*c){
 if(!s||!s->ready||!s->room_ready||!work_state)return GH_ID_ARGUMENT;const uint8_t*w=(const uint8_t*)work_state;s->frontier=0;
 if(!s->draw_stage){if(u32(w+0x58c)&0x80000000)return GH_ID_OK;
  if((u32(w+0x584)&8)&&!(u32(w+0x594)&0x800)){
   fenv_t env;if(feholdexcept(&env))return GH_ID_UNSUPPORTED;
   if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_ID_UNSUPPORTED;}
   gh_id_error result=game_over_trans(s,w,c);
   return fesetenv(&env)?GH_ID_UNSUPPORTED:result;
  }
  if(u32(w+0x5e0)&0x2000000){if(u32(s->fields+0x15bc)!=0xffff)TRY(frame_trans(s,0x1520,c));return GH_ID_OK;}
  /* Four direct draw gates, in original order, before17registered slots. */
  if(u32(s->fields+0x1e54)&&s->single_boss_actor&&!(u32(w+0x584)&8u)&&
     !(u32(w+0x58c)&0x80000000u)&&(s->single_boss_actor->bytes[0x548]||
     s->single_boss_actor->bytes[0x549])&&(u32(s->fields+0x1e60)&0x20000000u)){
   if(!c||(c->save.bytes&&c->save.size<0xbbc))return frame_stop(s,0x1fc708);
   if(!c->save.bytes||!(c->save.bytes[0xbba]&1))TRY(frame_trans(s,0x1dc0,c));
  }else if(u32(s->fields+0x1e5c))return frame_stop(s,0x13cf20);
  TRY(middle_boss_draw_00140638(s,w,c));
  s->draw_stage=15;
 }
 if(s->draw_stage==15){
  if(u32(s->fields+0x22b4)&&u32(s->fields+0x22bc))return frame_stop(s,0x13eba0);
  unsigned kind=s->fields[0x1ad8];if(u32(s->fields+0x1ad0)&&kind>0&&kind<5)TRY(frame_trans(s,0x1a20,c));
  s->draw_stage=1;
 }
 /* ActualfirstregisteredRadar, no widget hidden to bypass its consumer. */
 if(s->draw_stage==1){if(!s->fields[0x6e0+0x78]){
   if(!s->radar_stage){TRY(radar_prefix(s));s->radar_stage=1;}
   if(s->radar_stage==1){TRY(frame_trans(s,0x6e0+0x4b0,c));s->radar_stage=2;}
   if(s->radar_stage==2){TRY(radar_draw_markers(s,c));s->radar_stage=3;}
   TRY(frame_trans(s,0x6e0,c));s->radar_stage=0;
   s->radar_draw_pass=s->radar_draw_index=s->radar_arrow_moved=0;
  }s->draw_stage=2;
 }
 if(s->draw_stage==2){if(!s->fields[0x460+0x78]){
   if(!s->heat_stage){TRY(frame_trans(s,0x5f0,c));s->heat_stage=1;}
   if(s->heat_stage==1){if(!c)return frame_stop(s,0x1fa080);uint32_t f=0;gh_id_error e=gh_cockpit_fan_prepare(s->manager,c->save,&s->heat_fan,&f);if(e){s->frontier=f?f:0x1430e8;return e;}wf(s,0x5e0,s->heat_fan.u[32]);s->heat_stage=2;}
   if(s->heat_stage==2){if(!c||!c->fan)return frame_stop(s,0x15c410);uint32_t f=0;gh_id_error e=c->fan(c->context,&s->heat_fan,&f);if(e){s->frontier=f?f:0x15c410;return e;}s->heat_stage=3;}
   if(s->heat_stage==3){TRY(frame_trans(s,0x460,c));s->heat_stage=4;}
   if(s->heat_stage==4){TRY(frame_trans(s,0x540,c));s->heat_stage=5;}
   if(s->heat_stage==5){if(!c||!c->save.bytes||c->save.size<GH_CORE_SAVE_BYTES)return frame_stop(s,0x1fac80);int32_t current=(int32_t)u32(c->save.bytes+0x84),maximum=(int32_t)u32(c->save.bytes+0x80);
    if(current<0||maximum<=0)return frame_stop(s,0x1fac80);fenv_t env;if(feholdexcept(&env))return GH_ID_UNSUPPORTED;if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_ID_UNSUPPORTED;}volatile float ratio=(float)current/(float)maximum;int warning=ratio<.2f;if(fesetenv(&env))return GH_ID_UNSUPPORTED;s->heat_stage=warning?6:7;
   }
   if(s->heat_stage==6){TRY(frame_trans(s,0x670,c));s->heat_stage=7;}s->heat_stage=0;
  }s->draw_stage=3;
 }
 if(s->draw_stage==3){
  if(!s->fields[ROULETTE_WIDGET+0x78]){
   const unsigned mode=roulette_half(s,0x41e);
   if(mode){
    if(mode==2){
     if(s->roulette_draw_index==0){TRY(frame_trans(s,ROULETTE_WIDGET+0x430,c));s->roulette_draw_index++;}
     if(s->roulette_draw_index==1){TRY(roulette_timer_fan(s,c));s->roulette_draw_index++;}
     if(s->roulette_draw_index==2){TRY(frame_trans(s,ROULETTE_WIDGET+0x480,c));s->roulette_draw_index++;}
    }else if(!s->roulette_draw_index)s->roulette_draw_index=3;
    const unsigned moving=mode==2&&frame_number(s->fields+ROULETTE_WIDGET+0x2a4)>1;
    const unsigned order[]={moving?0x1a0:0x150,moving?0x150:0x100,
                            moving?0x100:0x1a0,0x1f0,0x240};
    while(s->roulette_draw_index<8){
     TRY(frame_trans(s,ROULETTE_WIDGET+order[s->roulette_draw_index-3],c));
     s->roulette_draw_index++;
    }
    s->roulette_draw_index=0;
   }
  }
  s->draw_stage=4;
 }
 /* kind4 Draw13D148 is actual jrra/nop. */
 if(s->draw_stage==4)s->draw_stage=5;
 if(s->draw_stage==5){if(!s->fields[0x1380+0x78]&&(s->fields[0x1380+0x94]&1))TRY(frame_trans(s,0x1380,c));s->draw_stage=6;}
 if(s->draw_stage==6){if(!s->fields[0x1470+0x78])TRY(frame_trans(s,0x1470,c));s->draw_stage=7;}
 if(s->draw_stage==7){if(!s->fields[0x1520+0x78]&&u32(s->fields+0x15bc)!=0xffff)TRY(frame_trans(s,0x1520,c));s->draw_stage=8;}
 if(s->draw_stage==8){if(!s->fields[0x15c0+0x78]){for(unsigned i=0;i<8;i++)if(s->fields[0x18fc+i]!=255)return frame_stop(s,0x13e260);}s->draw_stage=9;}
 if(s->draw_stage==9){if(!s->fields[0x1cb0+0x78]&&s->fields[0x1d29]&&s->fields[0x1d29]!=6)TRY(frame_trans(s,(s->fields[0x1da8]||s->fields[0x1da9])?0x1d50:0x1cb0,c));s->draw_stage=10;}
 if(s->draw_stage==10){
  /* 13E6E0 draws its base only for a nonzero original stage, then the
   * auxiliary indicator when enabled. Keep those submissions separate. */
  if(s->fields[0x1910+0x78]||(u32(w+0x584)&8)||(u32(w+0x58c)&0x80000000u))s->draw_stage=12;
  else{if(w[0x5b1])TRY(frame_trans(s,0x1910,c));s->draw_stage=11;}
 }
 if(s->draw_stage==11){if(u32(s->fields+0x19a0))TRY(frame_trans(s,0x19c0,c));s->draw_stage=12;}
 if(s->draw_stage==12){if(!s->fields[0x1ae0+0x78]){TRY(frame_trans(s,0x1ae0,c));s->draw_stage=13;}else s->draw_stage=14;}
 if(s->draw_stage==13){
  const unsigned o=0x1ae0,particle=o+0xb0;
  gh_id_entry *entry;
  TRY(work(s,particle,0,0,&entry));
  while(s->money_draw_index<16){
   const unsigned i=s->money_draw_index;
   if(s->fields[o+0x1b0+i]==1){
    if(!s->money_draw_moved){
     if(!entry->source)return frame_stop(s,0x143998);
     const volatile float y=frame_number(entry->source+0xc)+frame_number(s->fields+o+0x100+4*i);
     if(!isfinite(y))return frame_stop(s,0x143998);
     entry->pos_y=y;
     entry->color_base=(entry->color_base&0xffffffu)|(uint32_t)s->fields[o+0x1a0+i]<<24;
     entry->seed=u32(s->fields+o+0x140+4*i);
     TRY(frame_move_base(s,particle,c));
     s->money_draw_moved=1;
    }
    TRY(frame_trans(s,particle,c));
    s->money_draw_moved=0;
   }
   ++s->money_draw_index;
  }
  s->money_draw_index=0;s->draw_stage=14;
 }
 if(s->draw_stage!=14)return frame_stop(s,0x1410a8);s->draw_stage=0;return GH_ID_OK;
}

gh_id_error gh_game_cockpit_get_system_menu(gh_game_cockpit*s,gh_cockpit_system_menu_view*out){
 if(!s||!out||!s->ready)return GH_ID_ARGUMENT;
 *out=(gh_cockpit_system_menu_view){base(s,0x3a0),s->fields+0x3a0+0x90,0x30};return GH_ID_OK;
}

gh_id_error gh_game_cockpit_get_tutorial(gh_game_cockpit*s,gh_cockpit_tutorial_view*out){
 if(!s||!out||!s->ready)return GH_ID_ARGUMENT;
 *out=(gh_cockpit_tutorial_view){base(s,0x1a20),s->manager,u32(s->fields+0x1a20+0xb4),
 (uint16_t)(s->fields[0x1a20+0xac]|(unsigned)s->fields[0x1a20+0xad]<<8),
 u32(s->fields+0x1a20+0xb0)!=0,s->fields[0x1a20+0xb8]};return GH_ID_OK;
}
gh_id_error gh_game_cockpit_tutorial_select_001471a8(gh_game_cockpit *s,uint16_t message)
{
 if(!s||!s->ready)return GH_ID_ARGUMENT;
 const unsigned o=0x1a20;
 if(!u32(s->fields+o+0xb0))return GH_ID_OK;
 gh_id_entry *icons[2];
 TRY(work(s,o,5,o+0xa4,&icons[0]));
 TRY(work(s,o,6,o+0xa8,&icons[1]));
 w16(s,o+0xac,message);
 s->fields[o+0xb8]=1;
 icons[0]->flags|=0x08000000;
 icons[1]->flags|=0x08000000;
 return GH_ID_OK;
}

gh_id_error gh_game_cockpit_tutorial_request_close(gh_game_cockpit *s)
{
 if(!s||!s->ready)return GH_ID_ARGUMENT;
 uint8_t *state=s->fields+0x1ad8;
 if(*state==2||*state==3)*state=4;
 return GH_ID_OK;
}

/* 1471F0's tutorial-specific state writes. The caller then performs the
 * actual Base.Move exactly once through its shared post consumer. */
gh_id_error gh_game_cockpit_tutorial_move_001471f0(gh_game_cockpit *s)
{
 if(!s||!s->ready)return GH_ID_ARGUMENT;
 const unsigned o=0x1a20;
 uint8_t *state=s->fields+o+0xb8;
 if(!u32(s->fields+o+0xb0)||!*state||*state>5)return GH_ID_OK;
 gh_id_entry *entry[7];
 for(unsigned i=0;i<7;i++)TRY(work(s,o,(int)i,o+0x90+i*4,&entry[i]));
 if(*state==1){
  TRY(restart(s,o));
  base(s,o)->playing=1;
  *state=2;
 }
 const uint16_t message=(uint16_t)(s->fields[o+0xac]|(unsigned)s->fields[o+0xad]<<8);
 switch(*state){
 case 2:
  if(!entry[0]->source)return GH_ID_ARGUMENT;
  entry[0]->scale_x=add(entry[0]->scale_x,0.1f);
  entry[0]->scale_y=add(entry[0]->scale_y,0.1f);
  if(frame_number(entry[0]->source+0x28)<entry[0]->scale_x){
   entry[0]->scale_x=frame_number(entry[0]->source+0x28);
   entry[0]->scale_y=frame_number(entry[0]->source+0x2c);
   entry[1]->message=entry[2]->message=message;
   *state=3;
  }
  break;
 case 3:
  entry[1]->flags&=~0x08000000u;
  entry[2]->flags&=~0x08000000u;
  if(message>=0x2000&&message<=0x2005){
   entry[3]->message=entry[4]->message=(uint16_t)(message+6);
   if(message==0x2000)entry[5]->flags&=~0x08000000u;
   if(message==0x2004)entry[6]->flags&=~0x08000000u;
  }
  break;
 case 4:
  entry[1]->flags|=0x08000000u;
  entry[2]->flags|=0x08000000u;
  entry[0]->scale_x=add(entry[0]->scale_x,-0.1f);
  entry[0]->scale_y=add(entry[0]->scale_y,-0.1f);
  if(entry[0]->scale_x<0){
   entry[0]->scale_x=entry[0]->scale_y=0;
   *state=5;
  }
  break;
 case 5:
  *state=0;
  w16(s,o+0xac,0xffff);
  break;
 }
 return GH_ID_OK;
}

gh_id_error gh_game_cockpit_tutorial_mark_resource(gh_game_cockpit*s,uint32_t job){
 if(!s||!s->ready||!job)return GH_ID_ARGUMENT;
 w32(s,0x1a20+0xb4,job);w32(s,0x1a20+0xb0,1);return GH_ID_OK;
}
gh_id_error gh_game_cockpit_tutorial_begin_base(gh_game_cockpit*s){
 if(!s||!s->ready)return GH_ID_ARGUMENT;gh_id_base*b=base(s,0x1a20);
 if(b->owns_run)return GH_ID_BUSY;
 if(s->owned_count>=BASES)return GH_ID_CAPACITY;
 int original;gh_id_error e=gh_id_base_initialize_002a9ea0(s->runtime,b,0x1d,0,rnd,s->random,&original);
 if(b->owns_run)s->owned[s->owned_count++]=b;
 if(e){s->frontier=b->first_unported?b->first_unported:0x2a9ea0;return e;}
 if(original!=1){s->frontier=0x2a9ea0;return GH_ID_NOT_FOUND;}return GH_ID_OK;
}
gh_id_error gh_game_cockpit_tutorial_finish_00147028(gh_game_cockpit*s){
 if(!s||!s->ready)return GH_ID_ARGUMENT;unsigned o=0x1a20;
 TRY(restart(s,o));base(s,o)->playing=1;
 gh_id_entry*entries[7];for(unsigned i=0;i<7;i++)TRY(work(s,o,(int)i,o+0x90+i*4,&entries[i]));
 entries[0]->scale_x=0;entries[0]->scale_y=0;
 entries[1]->flags|=0x8000000;entries[2]->flags|=0x8000000;
 entries[3]->message=0x200c;entries[4]->message=0x200c;
 w16(s,o+0xac,0xffff);s->fields[o+0xb8]=0;return GH_ID_OK;
}
static void forget_tutorial_links(gh_game_cockpit*s,gh_id_base*b){
 for(unsigned i=0;i<s->owned_count;)if(s->owned[i]==b){memmove(s->owned+i,s->owned+i+1,(s->owned_count-i-1)*sizeof(*s->owned));s->owned_count--;}else i++;
 for(unsigned i=0;i<s->ref_count;)if(s->refs[i].offset>=0x1a20+0x90&&s->refs[i].offset<0x1a20+0xac){memmove(s->refs+i,s->refs+i+1,(s->ref_count-i-1)*sizeof(*s->refs));s->ref_count--;}else i++;
 w32(s,0x1a20+0xb0,0);w16(s,0x1a20+0xac,0xffff);s->fields[0x1a20+0xb8]=0;
}


gh_id_error gh_game_cockpit_tutorial_detach(gh_game_cockpit*s){
 if(!s||!s->ready)return GH_ID_ARGUMENT;gh_id_base*b=base(s,0x1a20);
 if(b->owns_run){int original,freed;gh_id_error e=gh_id_base_release_002aa078(s->runtime,b,&original,&freed);if(e)return e;(void)original;(void)freed;}
 forget_tutorial_links(s,b);return GH_ID_OK;
}

gh_id_error gh_game_cockpit_load_map_heat_001434a8(gh_game_cockpit *s,gh_core_save_view save,const uint8_t heat[0x18])
{
 if(!s||!s->ready||!save.bytes||save.size<GH_CORE_SAVE_BYTES||!heat)return GH_ID_ARGUMENT;
 s->frontier=0;
 if(u32(s->fields+0x460+0x80)!=0x41e620){s->frontier=0x1434a8;return GH_ID_UNSUPPORTED;}
 return room_heat_reset_00141ce8(s,save,heat);
}

gh_id_error gh_game_cockpit_room_quit_00141628(gh_game_cockpit*s,gh_core_save_view save,const uint8_t heat[0x18]){
 if(!s||!s->ready||!save.bytes||save.size<GH_CORE_SAVE_BYTES||!heat)return GH_ID_ARGUMENT;s->frontier=0;
 /*13E400,13C930,13F510 then13E908,147188,1434A8->Heat141CE8. */
 TRY(release_ticket(s,1));
 TRY(release_middle_boss(s,1));
 TRY(release_boss(s,1));
 w32(s,0x1910+0x90,0);unsigned o=0x1dc0;w32(s,o+0xb8,0);w32(s,o+0xa4,0x3f800000);w32(s,o+0x94,0);w32(s,o+0x9c,0);w32(s,o+0xa0,0);
 o=0x1e90;for(unsigned i=0;i<5;i++){w32(s,o+0x260-4*i,0);w32(s,o+0x2d0-4*i,0x3f800000);w32(s,o+0xb8-4*i,0);}s->fields[o+0x384]=0;w32(s,o+0xa0,0);s->fields[o+0x358]=0;
 o=0x2220;if(u32(s->fields+o+0x94)){s->frontier=0x2aa078;return GH_ID_UNSUPPORTED;}w32(s,o+0xa0,0);w32(s,o+0xa4,0x3f800000);w32(s,o+0x94,0);w32(s,o+0x9c,0);
 o=0x1a20;
 gh_id_base*tutorial=base(s,o);
 if(u32(s->fields+o+0xb0)||tutorial->owns_run){
  /* Original 147188 clears the active tutorial slot. Its pool rows
   * still exist until 2AD108; retire the native typed views here. */
  gh_id_error e=gh_id_base_detach_for_compaction(s->runtime,tutorial);
  if(e){s->frontier=0x147188;return e;}
  forget_tutorial_links(s,tutorial);
 }
 if(u32(s->fields+0x460+0x80)!=0x41e620){s->frontier=0x1434a8;return GH_ID_UNSUPPORTED;}
 TRY(room_heat_reset_00141ce8(s,save,heat));s->gameplay_bound=0;s->radar_player=NULL;s->hud_cold_known=7;s->gameplay_index=s->radar_move_stage=s->radar_move_index=s->heat_move_stage=s->widget_step=0;s->life_level_sound=0;s->gameplay_error=GH_ID_OK;s->gameplay_error_frontier=0;s->room_begun=s->room_ready=0;s->radar_draw_pass=s->radar_draw_index=s->radar_arrow_moved=0;s->update_stage=s->draw_stage=s->radar_stage=s->heat_stage=0;return GH_ID_OK;
}

gh_id_error gh_game_cockpit_action_view_001f7680(gh_game_cockpit*s,gh_cockpit_action_view*out){if(!s||!out||!s->ready)return GH_ID_ARGUMENT;*out=(gh_cockpit_action_view){s->fields+0x1414,s->fields+0x1415,s->fields+0x1420,s->fields+0x1424,s->fields+0x1464,s};return GH_ID_OK;}
