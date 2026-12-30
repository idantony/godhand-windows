#include "scene_at_units.h"
#include "scene_at_units_r606.h"
#include "game_scene_at_geometry.h"
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#include <math.h>
typedef struct {
  gh_at_native_unit view;
  gh_at_link next;
  gh_r207_allocation owned;
  uint32_t door_entry, door_argument;
  uint8_t linked;
  void *parent_context;
  gh_at_parent_matrix parent_matrix;
} node;
struct gh_scene_at_units {gh_heap*heap;const void*source;node*nodes;size_t count,capacity;uint8_t*copies[4];uint32_t phase,jump_index,jump_slot,pending_handle;uint16_t room;uint8_t reference;};
static uint16_t h(const uint8_t*p){return (uint16_t)(p[0]|(unsigned)p[1]<<8);}
static uint32_t w(const uint8_t*p){return (uint32_t)h(p)|(uint32_t)h(p+2)<<16;}
static void wh(uint8_t*p,uint16_t v){p[0]=(uint8_t)v;p[1]=(uint8_t)(v>>8);}
static void ww(uint8_t*p,uint32_t v){for(unsigned i=0;i<4;i++)p[i]=(uint8_t)(v>>(i*8));}
static gh_scene_at_status fail(gh_scene_at_manager*s,uint32_t pc,int detail,gh_scene_at_status e){s->frontier=pc;s->detail=detail;return e;}
static node*resolve(struct gh_scene_at_units*t,uint32_t handle){return handle&&handle<=t->count?&t->nodes[handle-1]:NULL;}
static int own(gh_scene_at_manager*s,gh_at_native_unit v){node*n=s&&s->native_units?resolve(s->native_units,v.handle):NULL;return n&&n->view.bytes==v.bytes&&v.size==0x9c;}
static node*next_node(gh_scene_at_manager*s,gh_at_link link){for(unsigned guard=0;guard<17;guard++){if(link.kind==GH_AT_LINK_END)return NULL;if(link.kind==GH_AT_LINK_UNIT)return resolve(s->native_units,link.index);if(link.kind!=GH_AT_LINK_SLOT||link.index>=16)return NULL;link=s->heads[link.index];}return NULL;}
static void insert(gh_scene_at_manager*s,node*n,unsigned group){n->next=s->heads[group];s->heads[group]=(gh_at_link){GH_AT_LINK_UNIT,n->view.handle};n->linked=1;/* raw+0 cannot contain hostpointer */ww(n->view.bytes,0);}
gh_scene_at_status gh_scene_at_get_jump_002c2ae0(gh_scene_at_manager*s,uint32_t index,gh_at_native_unit*out){
 if(!s||!out||!s->native_units)return GH_AT_ARGUMENT;*out=(gh_at_native_unit){0};node*n=next_node(s,(gh_at_link){GH_AT_LINK_SLOT,15});size_t guard=0;
 while(n){if(++guard>s->native_units->count)return GH_AT_BOUNDS;uint8_t*p=n->view.bytes;if(p[0x35]==1&&p[0x79]==index){*out=n->view;return GH_AT_OK;}n=next_node(s,n->next);}return GH_AT_OK;
}
static gh_scene_at_status reset_units(gh_scene_at_manager*s){node*n=next_node(s,(gh_at_link){GH_AT_LINK_SLOT,15});size_t guard=0;while(n){if(++guard>s->native_units->count)return GH_AT_BOUNDS;uint8_t*p=n->view.bytes;switch(p[0x35]){
 case 1:if(!(p[0x3b]&8)){if(p[0x7a]==1){p[0x3b]=0;p[0x3a]=0x31;p[0x39]=0;}else{p[0x3b]=(p[0x3b]&0x80)|8;p[0x3a]=0x20;p[0x39]=4;}}else if(p[0x7a]==1){p[0x3b]=0;p[0x3a]=0x31;p[0x39]=0;}break;
 case 4:if(!(p[0x3b]&8)){if(h(p+0x64))return fail(s,0x31ce38,0,GH_AT_UNSUPPORTED);p[0x3b]=(p[0x3b]&0x80)|8;p[0x3a]=2;p[0x39]=1;ww(p+0x68,0);}break;
 case 5:p[0x3b]=1;break;case 8:p[0x3b]=0x31;break;
 case 9:if(p[5]==1&&(p[0x34]&1))return fail(s,0x2c0e20,0,GH_AT_UNSUPPORTED);break;
 case 10:if(!(p[0x3b]&8)){p[0x3b]=(p[0x3b]&0x80)|8;p[0x3a]=2;p[0x39]=4;}break;
 case 11:break;default:break;}
 n=next_node(s,n->next);}return GH_AT_OK;}
static void wf(uint8_t*p,float f){uint32_t bits;memcpy(&bits,&f,4);ww(p,bits);}
static gh_scene_at_status jump_box(gh_scene_at_manager*s,node*n,const uint8_t*r){
 if(!s->native_units->reference)return fail(s,0x1f88a8,0,GH_AT_UNSUPPORTED);
 fenv_t old;if(feholdexcept(&old))return fail(s,0x1f88a8,0,GH_AT_UNSUPPORTED);if(fesetround(FE_TONEAREST)){(void)fesetenv(&old);return fail(s,0x1f88a8,0,GH_AT_UNSUPPORTED);}
 uint32_t bits=0x3c23d70a;float factor;memcpy(&factor,&bits,4);volatile float x=(float)(int16_t)h(r+12)*factor,y=(float)(int16_t)h(r+14)*factor,z=(float)(int16_t)h(r+16)*factor;
 uint8_t*p=n->view.bytes;memset(p,0,0x9c);p[0x35]=1;p[0x3b]=2;p[0x38]=3;p[0x3a]=0x31;wh(p+0x36,0xffff);p[0x34]=3;p[0x39]=8;p[0x54]=0x31;
 int angle=(int16_t)(uint16_t)(h(r+18)+180);if(angle>180)angle=(int16_t)(uint16_t)(angle-360);p[0x45]=(uint8_t)(angle/2);p[0x46]=0x28;
 p[4]=1;p[5]=1;wf(p+8,y);wf(p+12,3.0f);wf(p+16,1.5f);volatile float xm=x-1.5f,xp=x+1.5f,zm=z-1.5f,zp=z+1.5f;wf(p+20,xm);wf(p+24,zm);wf(p+28,xm);wf(p+32,zp);wf(p+36,xp);wf(p+40,zp);wf(p+44,xp);wf(p+48,zm);
 if(fesetenv(&old))return fail(s,0x1f88a8,0,GH_AT_UNSUPPORTED);return GH_AT_OK;
}
gh_scene_at_status gh_scene_at_initialize_units_002c0f90(gh_scene_at_manager*s,const gh_bundle*b,gh_heap*heap,uint16_t room,int reference){
 if(!s||!b||!heap||(reference!=0&&reference!=1))return GH_AT_ARGUMENT;
 struct gh_scene_at_units*t=s->native_units;
 if(!t){t=calloc(1,sizeof(*t));if(!t)return GH_AT_BOUNDS;t->heap=heap;t->source=b->bytes;t->room=room;t->reference=(uint8_t)reference;s->native_units=t;s->ready=0;s->frontier=0;s->detail=0;
   static const char *names[] = {"SCA", "MEH", "SCI", "SCL"};
   size_t count = room == 1                                         ? 18
                  : room == 0x603                                   ? 13
                  : (room == 0x103 || room == 0x600)                ? 10
                  : room == 0x303 || room == 0x501 || room == 0x604 ? 9
                                                                    : 8;
   s->units[0] = (gh_at_unit_view){0};
   s->units[1] = (gh_at_unit_view){0};
   for (unsigned g = 0; g < 16; g++)
     s->heads[g] = (gh_at_link){g ? GH_AT_LINK_SLOT : GH_AT_LINK_END, g ? g - 1 : 0};
   for (unsigned g = 0; g < 4; g++) {
     gh_bundle_entry e = {0};
     gh_bundle_error be = gh_bundle_find(b, names[g], 0, &e);
     if (be && be != GH_BUNDLE_NOT_FOUND)
       return fail(s, 0x31ccf0, g, GH_AT_BOUNDS);
     s->headers[g] = e;
     if (!e.bytes || e.size < 8 || h(e.bytes + 4) != 0x100)
       continue;
     unsigned n = h(e.bytes + 6);
     if (e.size < 16 || (size_t)n > (e.size - 16) / 0x9c)
       return fail(s, 0x2c0f90, g, GH_AT_BOUNDS);
     count += n;
   }
  t->nodes=calloc(count,sizeof(*t->nodes));if(!t->nodes)return GH_AT_BOUNDS;t->capacity=count;
  for(unsigned g=0;g<4;g++){gh_bundle_entry e=s->headers[g];if(!e.bytes||e.size<8||h(e.bytes+4)!=0x100)continue;unsigned count_g=h(e.bytes+6);if(count_g){t->copies[g]=malloc((size_t)count_g*0x9c);if(!t->copies[g])return GH_AT_BOUNDS;memcpy(t->copies[g],e.bytes+16,(size_t)count_g*0x9c);}s->units[g]=(gh_at_unit_view){t->copies[g],(size_t)count_g*0x9c,(uint16_t)count_g};size_t base=t->count;for(unsigned i=0;i<count_g;i++){node*n=&t->nodes[t->count++];n->view=(gh_at_native_unit){t->copies[g]+(size_t)i*0x9c,0x9c,(uint32_t)t->count};if(g)wh(n->view.bytes+0x36,(uint16_t)(h(n->view.bytes+0x36)+g*0x80));if(n->view.bytes[0x39]>=16)return fail(s,0x2c3040,i,GH_AT_BOUNDS);}
   for(unsigned k=0;k<count_g;k++){unsigned i=g==1?k:count_g-1-k;node*n=&t->nodes[base+i];insert(s,n,n->view.bytes[0x39]);}}
  for(unsigned i=0;i<8;i++)s->jump_slots[i]=(gh_at_unit_view){0};t->phase=1;
 }
 if(t->source!=b->bytes||t->heap!=heap||t->room!=room)return GH_AT_ARGUMENT;if(!t->phase)return fail(s,s->frontier?s->frontier:0x2c0f90,s->detail,GH_AT_BOUNDS);t->reference=(uint8_t)reference;
 if(t->phase==1){gh_bundle_entry jump={0};gh_bundle_error be=gh_bundle_find(b,"JMP",0,&jump);if(be&&be!=GH_BUNDLE_NOT_FOUND)return fail(s,0x31ccf0,be,GH_AT_BOUNDS);if(jump.bytes){if(jump.size<4||w(jump.bytes)>(jump.size-4)/20)return fail(s,0x2c12c8,0,GH_AT_BOUNDS);
  while(t->jump_index<w(jump.bytes)&&t->jump_slot<8){uint32_t i=t->jump_index;gh_at_native_unit existing;gh_scene_at_status e=gh_scene_at_get_jump_002c2ae0(s,i,&existing);if(e)return e;if(!existing.bytes){node*n=t->pending_handle?resolve(t,t->pending_handle):NULL;if(!n){if(t->count==t->capacity)return GH_AT_BOUNDS;n=&t->nodes[t->count];if(gh_heap_allocate(heap,0x9c,16,&n->owned))return fail(s,0x30f550,i,GH_AT_BOUNDS);n->view=(gh_at_native_unit){n->owned.pointer,0x9c,(uint32_t)t->count+1};t->count++;t->pending_handle=n->view.handle;s->jump_slots[t->jump_slot]=(gh_at_unit_view){n->view.bytes,0x9c,1};}
   const uint8_t*r=jump.bytes+4+(size_t)i*20;if(h(r+8)!=room||r[10]!=i){e=jump_box(s,n,r);if(e)return e;n->view.bytes[0x79]=(uint8_t)i;insert(s,n,4);t->jump_slot++;}t->pending_handle=0;
  }t->jump_index++;}}
  t->phase=2;
 }
 if(t->phase==2){gh_scene_at_status e=reset_units(s);if(e)return e;t->phase=3;s->field60=s->field68=s->field6c=s->field70=0;s->field64=0;s->ready=1;s->frontier=0;}
 return GH_AT_OK;
}
gh_scene_at_status gh_scene_at_set_enabled(gh_scene_at_manager*s,gh_at_native_unit v,int enabled,int*original){if(!s||!original)return GH_AT_ARGUMENT;*original=0;if(!s->headers[0].bytes||!v.bytes)return GH_AT_OK;if(!own(s,v))return GH_AT_ARGUMENT;if(v.bytes[0x35]==9)return fail(s,enabled?0x2c0e20:0x2c0e60,0,GH_AT_UNSUPPORTED);if(enabled)v.bytes[0x34]|=1;else v.bytes[0x34]&=0xfe;*original=1;return GH_AT_OK;}
gh_scene_at_status gh_scene_at_set_jump_info_002c2750(gh_scene_at_manager*s,gh_at_native_unit v,uint8_t state,uint32_t fn,uint32_t arg,uint8_t trigger){if(!s)return GH_AT_ARGUMENT;if(!v.bytes)return GH_AT_OK;if(!own(s,v))return GH_AT_ARGUMENT;uint8_t*p=v.bytes;if(trigger){if(!p[0x4e])p[0x4e]=p[0x3b];p[0x3b]=trigger;}ww(p+0x40,arg);p[0x44]=state;ww(p+0x3c,fn);return GH_AT_OK;}
gh_scene_at_status gh_scene_at_reset_unit_002c2808(gh_scene_at_manager *s,gh_at_native_unit unit)
{
 if(!s)return GH_AT_ARGUMENT;
 if(!unit.bytes)return GH_AT_OK;
 if(!own(s,unit))return GH_AT_ARGUMENT;
 uint8_t *p=unit.bytes;
 if(p[0x4e]){
  p[0x3b]=p[0x4e];
  p[0x4e]=0;
 }
 ww(p+0x3c,0);
 p[0x44]=0;
 return GH_AT_OK;
}
gh_scene_at_status gh_scene_at_set_door_func_002c2728(gh_scene_at_manager *s,gh_at_native_unit unit,
 uint32_t entry,uint32_t argument)
{
 if(!s)return GH_AT_ARGUMENT;
 if(!unit.bytes)return GH_AT_OK;
 if(!own(s,unit))return GH_AT_ARGUMENT;
 if(unit.bytes[0x35]==1){
  node *n=resolve(s->native_units,unit.handle);
  n->door_entry=entry;n->door_argument=argument;
 }
 return GH_AT_OK;
}

gh_scene_at_status gh_scene_at_door_func(gh_scene_at_manager *s,gh_at_native_unit unit,
 uint32_t *entry,uint32_t *argument)
{
 if(!s||!entry||!argument)return GH_AT_ARGUMENT;
 if(unit.bytes&&!own(s,unit))return GH_AT_ARGUMENT;
 const node *n=unit.bytes?resolve(s->native_units,unit.handle):NULL;
 *entry=n?n->door_entry:0;*argument=n?n->door_argument:0;
 return GH_AT_OK;
}

gh_scene_at_status gh_scene_at_units_release(gh_scene_at_manager*s){if(!s)return GH_AT_ARGUMENT;struct gh_scene_at_units*t=s->native_units;if(!t)return GH_AT_OK;for(size_t i=0;i<t->count;i++){
 if(t->nodes[i].owned.pointer&&gh_heap_release(t->heap,t->nodes[i].owned))return GH_AT_BOUNDS;
 t->nodes[i].owned=(gh_r207_allocation){0};
 }for(unsigned i=0;i<4;i++)free(t->copies[i]);free(t->nodes);free(t);s->native_units=NULL;s->ready=0;for(unsigned i=0;i<4;i++)s->units[i]=(gh_at_unit_view){0};for(unsigned i=0;i<8;i++)s->jump_slots[i]=(gh_at_unit_view){0};return GH_AT_OK;}
gh_scene_at_status gh_scene_at_quit_002c1270(gh_scene_at_manager *s,uint32_t *frontier)
{
 if(!frontier)return GH_AT_ARGUMENT;
 *frontier=0x2c1270;
 if(!s)return GH_AT_ARGUMENT;
 struct gh_scene_at_units *units=s->native_units;
 node *slots[8]={0};
 for(unsigned i=0;i<8;++i){
  const gh_at_unit_view *view=&s->jump_slots[i];
  if(!view->bytes)continue;
  *frontier=0x30f5a0;
  if(!units||view->size!=0x9c||view->count!=1)return GH_AT_UNSUPPORTED;
  for(size_t j=0;j<units->count;++j){
   node *candidate=&units->nodes[j];
   if(candidate->view.bytes!=view->bytes||candidate->owned.pointer!=view->bytes)continue;
   slots[i]=candidate;
   break;
  }
  if(!slots[i])return GH_AT_UNSUPPORTED;
  for(unsigned j=0;j<i;++j)if(slots[j]==slots[i])return GH_AT_UNSUPPORTED;
 }
 s->ready=0;
 for(unsigned i=0;i<8;++i){
  node *owned=slots[i];
  if(!owned)continue;
  *frontier=0x2a9680;
  if(gh_heap_release(units->heap,owned->owned))return GH_AT_BOUNDS;
  owned->owned=(gh_r207_allocation){0};
  owned->view.bytes=NULL;
  s->jump_slots[i]=(gh_at_unit_view){0};
 }
 *frontier=0x2c1270;
 gh_scene_at_status status=gh_scene_at_units_release(s);
 if(!status)*frontier=0;
 return status;
}

/* Strict typed traversal of the SAME original tagged unit lists. */
static gh_scene_at_status walk_checked(gh_scene_at_manager*s,gh_at_link link,gh_at_native_unit*out){
 *out=(gh_at_native_unit){0};for(unsigned depth=0;depth<17;depth++){
  if(link.kind==GH_AT_LINK_END)return GH_AT_OK;
  if(link.kind==GH_AT_LINK_SLOT){if(link.index>=16)return GH_AT_BOUNDS;link=s->heads[link.index];continue;}
  if(link.kind!=GH_AT_LINK_UNIT||!s->native_units)return GH_AT_BOUNDS;node*n=resolve(s->native_units,link.index);if(!n||!n->linked||!n->view.bytes||n->view.size!=0x9c)return GH_AT_BOUNDS;*out=n->view;return GH_AT_OK;
 }return GH_AT_BOUNDS;
}
gh_scene_at_status gh_scene_at_first_unit_002c30c0(gh_scene_at_manager*s,gh_at_native_unit*out){if(!s||!out||!s->ready)return GH_AT_ARGUMENT;return walk_checked(s,(gh_at_link){GH_AT_LINK_SLOT,15},out);}
gh_scene_at_status gh_scene_at_next_unit_002c30c8(gh_scene_at_manager*s,gh_at_native_unit current,gh_at_native_unit*out){if(!s||!out||!own(s,current))return GH_AT_ARGUMENT;node*n=resolve(s->native_units,current.handle);return walk_checked(s,n->next,out);}
int gh_scene_at_owns_room(const gh_scene_at_manager *s, uint16_t room, const gh_bundle *bundle)
{
  return s && s->ready && s->native_units && s->native_units->room == room && bundle && bundle->bytes &&
         s->native_units->source == bundle->bytes;
}

int gh_scene_at_unit_linked(const gh_scene_at_manager *s, uint16_t room, gh_at_native_unit unit)
{
  struct gh_scene_at_units *t = s ? s->native_units : NULL;
  if (!t || !s->ready || t->room != room || !unit.bytes || unit.size != 0x9c)
    return 0;
  const node *n = resolve(t, unit.handle);
  return n && n->linked && n->view.bytes == unit.bytes && n->view.size == unit.size;
}

size_t gh_scene_at_native_unit_count(const gh_scene_at_manager*s){return s&&s->native_units?s->native_units->count:0;}

/* R103 REL1000 and R303 REL0760 supply the same 2x2 message area
 * parameters. Transfer the room allocation only after validating all rows. */
static gh_scene_at_status add_message_areas_at(gh_scene_at_manager *s,uint16_t room,
 gh_r207_allocation memory,const float positions[][3],gh_at_native_unit *output,
 unsigned count,uint16_t first,unsigned offset)
{
 if(!s||!s->ready||!s->native_units||!memory.pointer||!memory.owner||!positions||!output)
  return GH_AT_ARGUMENT;
 struct gh_scene_at_units *units=s->native_units;
 size_t bytes=0;
 if (units->room != room || !units->reference || units->count > units->capacity ||
     units->capacity - units->count < count || count > (room == 0x603 ? 5u : 2u) ||
     gh_heap_allocation_bytes(units->heap, memory, &bytes) ||
     (room == 1
          ? (bytes != 0x628 || count != 1 || offset < 0x10 || offset > 0x58c || (offset - 0x10) % 0x9c)
          : (bytes != count * 0x9cu + offset || (offset && (room != 0x604 || offset != 4 || count != 1 ||
                                                            (first != 0x1000 && first != 0x1001))))))
   return fail(s, 0x2c2f90, 0, GH_AT_UNSUPPORTED);

 for(size_t i=0;i<units->count;++i)if(units->nodes[i].owned.pointer==memory.pointer||
    units->nodes[i].view.bytes==(uint8_t*)memory.pointer+offset)
  return fail(s,0x2c2f90,0,GH_AT_UNSUPPORTED);
 uint8_t records[5][0x9c]={{0}};
 fenv_t prior;
 if(feholdexcept(&prior))return fail(s,0x1f88a8,0,GH_AT_BOUNDS);
 if(fesetround(FE_TONEAREST)){
  (void)fesetenv(&prior);
  return fail(s,0x1f88a8,0,GH_AT_BOUNDS);
 }
 int finite=1;
 for(unsigned i=0;i<count;++i){
  uint8_t *row=records[i];
  const float *position=positions[i];
  float half = 1.0f;
  if (room == 1)
    half = offset == 0xac ? 2.5f : offset == 0x31c ? 2.0f : offset == 0x58c ? 2.25f : 1.0f;
  volatile float left = position[0] - half, right = position[0] + half;
  volatile float near = position[2] - half, far = position[2] + half;
  finite&=isfinite(left)&&isfinite(right)&&isfinite(near)&&isfinite(far)&&isfinite(position[1]);
  row[4]=1;
  row[5]=1;
  wf(row+8,position[1]);
  wf(row+12,2.0f);
  wf(row+16,half);
  wf(row+20,left);wf(row+24,near);
  wf(row+28,left);wf(row+32,far);
  wf(row+36,right);wf(row+40,far);
  wf(row+44,right);wf(row+48,near);
  row[0x34]=3;
  row[0x35]=4;
  wh(row+0x36,0xffff);
  row[0x38]=1;
  row[0x39]=room==1 && (offset==0x148 || offset==0x1e4 || offset==0x280 || offset==0x4f0) ? 5 : 1;
  row[0x3a]=room==1 ? 0x0e : 2;
  row[0x3b]=8;
  wh(row+0x4c,0xffff);
  row[0x54]=0x31;
  wh(row+0x5e,(uint16_t)(first+i));
 }
 if(fesetenv(&prior)||!finite)return fail(s,0x1f88a8,0,GH_AT_BOUNDS);

 memcpy((uint8_t*)memory.pointer+offset,records,count*0x9cu);
 for(unsigned i=0;i<count;++i){
  node *entry=&units->nodes[units->count++];
  if(!i&&!offset)entry->owned=memory;
  entry->view=(gh_at_native_unit){(uint8_t *)memory.pointer+offset+i*0x9c,0x9c,(uint32_t)units->count};
  insert(s,entry,entry->view.bytes[0x39]);
  output[i]=entry->view;
 }
 return GH_AT_OK;
}

/* R001 10D8 and 13B8 build ten talk volumes inside the room's own
 * work allocation. Disabled actors keep their original empty slots. */
gh_scene_at_status gh_scene_at_add_r001_message_002c2f90(gh_scene_at_manager *s, gh_r207_allocation memory,
                                                         unsigned index, const float position[3],
                                                         int cleared, gh_at_native_unit *out)
{
  if (index >= 10 || !position || (cleared != 0 && cleared != 1))
    return GH_AT_ARGUMENT;
  uint16_t message = (uint16_t)(index == 0   ? 0x1005
                                : index == 9 ? 0x1002
                                             : 0x100b + (index - 1) * 2 + cleared);
  float xyz[1][3];
  memcpy(xyz[0], position, sizeof(xyz[0]));
  return add_message_areas_at(s, 1, memory, xyz, out, 1, message, 0x10 + index * 0x9c);
}

static gh_scene_at_status add_message_areas(gh_scene_at_manager *s, uint16_t room,
                                            gh_r207_allocation memory, const float positions[][3],
                                            gh_at_native_unit *output, unsigned count, uint16_t first)
{
  return add_message_areas_at(s, room, memory, positions, output, count, first, 0);
}

/* R604 RELA70..ADC borrows work+4; only room teardown owns the A0 allocation. */
gh_scene_at_status gh_scene_at_add_r604_message_002c2f90(gh_scene_at_manager *s, gh_r207_allocation memory,
                                                         const float position[3], int used,
                                                         gh_at_native_unit *out)
{
  if (!position || (used != 0 && used != 1))
    return GH_AT_ARGUMENT;
  float xyz[1][3];
  memcpy(xyz, position, sizeof(xyz));
  return add_message_areas_at(s, 0x604, memory, xyz, out, 1, (uint16_t)(0x1000 + used), 4);
}

gh_scene_at_status gh_scene_at_add_r103_messages_002c2f90(gh_scene_at_manager *s,
 gh_r207_allocation memory,const float positions[2][3],gh_at_native_unit output[2])
{
 return add_message_areas(s,0x103,memory,positions,output,2,0x1000);
}

gh_scene_at_status gh_scene_at_add_r303_message_002c2f90(gh_scene_at_manager *s,
 gh_r207_allocation memory,const float position[3],gh_at_native_unit *output)
{
 if(!position)return GH_AT_ARGUMENT;
 float xyz[1][3];memcpy(xyz,position,sizeof(xyz));
 return add_message_areas(s,0x303,memory,xyz,output,1,0x1003);
}

gh_scene_at_status gh_scene_at_add_r603_messages_002c2f90(gh_scene_at_manager*s,
 gh_r207_allocation memory,const float positions[5][3],gh_at_native_unit output[5])
{return add_message_areas(s,0x603,memory,positions,output,5,0x1002);}

gh_scene_at_status gh_scene_at_add_r501_villager_002c2f90(gh_scene_at_manager *s, gh_r207_allocation memory,
                                                          const float position[3], gh_at_native_unit *out)
{
  if (!position)
    return GH_AT_ARGUMENT;
  float xyz[1][3];
  memcpy(xyz, position, sizeof(xyz));
  gh_scene_at_status status = add_message_areas(s, 0x501, memory, xyz, out, 1, 0x1005);
  if (!status) {
    out->bytes[0x38] = 1;
    out->bytes[0x3a] = 14;
  }
  return status;
}
static int r501_villager_area(gh_scene_at_manager *s, gh_at_native_unit v)
{
  return s && s->native_units && s->native_units->room == 0x501 && own(s, v) && v.bytes[0x35] == 4 &&
         v.bytes[0x3a] == 14 && h(v.bytes + 0x5e) == 0x1005;
}
gh_scene_at_status gh_scene_at_move_r501_villager_002c0da8(gh_scene_at_manager *s, gh_at_native_unit v,
                                                           const float position[3])
{
  if (!position || !r501_villager_area(s, v) || !resolve(s->native_units, v.handle)->linked)
    return GH_AT_ARGUMENT;
  float p[3];
  memcpy(p, position, sizeof(p));
  fenv_t prior;
  if (feholdexcept(&prior))
    return GH_AT_BOUNDS;
  if (fesetround(FE_TONEAREST)) {
    (void)fesetenv(&prior);
    return GH_AT_BOUNDS;
  }
  volatile float left = p[0] - 1, right = p[0] + 1, near = p[2] - 1, far = p[2] + 1;
  int finite = isfinite(left) && isfinite(right) && isfinite(near) && isfinite(far) && isfinite(p[1]);
  if (fesetenv(&prior) || !finite)
    return GH_AT_BOUNDS;
  uint8_t *row = v.bytes;
  wf(row + 8, p[1]);
  wf(row + 20, left);
  wf(row + 24, near);
  wf(row + 28, left);
  wf(row + 32, far);
  wf(row + 36, right);
  wf(row + 40, far);
  wf(row + 44, right);
  wf(row + 48, near);
  return GH_AT_OK;
}
gh_scene_at_status gh_scene_at_unlink_r501_villager_002c2fd8(gh_scene_at_manager *s, gh_at_native_unit v)
{
  if (!r501_villager_area(s, v))
    return GH_AT_ARGUMENT;
  node *n = resolve(s->native_units, v.handle);
  if (!n->linked)
    return GH_AT_OK;
  gh_at_link *link = &s->heads[1];
  size_t visited = 0;
  while (link->kind == GH_AT_LINK_UNIT) {
    if (++visited > s->native_units->count)
      return GH_AT_BOUNDS;
    node *current = resolve(s->native_units, link->index);
    if (!current || !current->linked)
      return GH_AT_BOUNDS;
    if (current == n) {
      *link = n->next;
      n->linked = 0;
      n->next = (gh_at_link){GH_AT_LINK_END, 0};
      return GH_AT_OK;
    }
    link = &current->next;
  }
  return GH_AT_BOUNDS;
}

/* REL0500/0588/0974: actual work+0/9C/138 units, never independent
 * allocations. Their manager links borrow the room's original1D4 owner. */
gh_scene_at_status gh_scene_at_add_r506_room_area_002c2f90(gh_scene_at_manager *s,
                                                           gh_r207_allocation memory, unsigned index,
                                                           const float position[3], gh_at_native_unit *out)
{
  if (!s || !s->ready || !s->native_units || !memory.pointer || !position || !out || index > 2)
    return GH_AT_ARGUMENT;
  struct gh_scene_at_units *t = s->native_units;
  size_t bytes = 0;
  if (t->room != 0x506 || !t->reference || t->count >= t->capacity ||
      gh_heap_allocation_bytes(t->heap, memory, &bytes) || bytes != 0x1d4)
    return GH_AT_UNSUPPORTED;
  uint8_t *p = (uint8_t *)memory.pointer + index * 0x9c;
  for (size_t i = 0; i < t->count; i++)
    if (t->nodes[i].view.bytes == p)
      return GH_AT_UNSUPPORTED;
  fenv_t prior;
  if (feholdexcept(&prior))
    return GH_AT_BOUNDS;
  if (fesetround(FE_TONEAREST)) {
    (void)fesetenv(&prior);
    return GH_AT_BOUNDS;
  }
  volatile float l = position[0] - 1, r = position[0] + 1, n = position[2] - 1, f = position[2] + 1;
  int finite = isfinite(l) && isfinite(r) && isfinite(n) && isfinite(f) && isfinite(position[1]);
  if (fesetenv(&prior) || !finite)
    return GH_AT_BOUNDS;
  memset(p, 0, 0x9c);
  p[4] = p[5] = 1;
  wf(p + 8, position[1]);
  wf(p + 12, 2);
  wf(p + 16, 1);
  wf(p + 20, l);
  wf(p + 24, n);
  wf(p + 28, l);
  wf(p + 32, f);
  wf(p + 36, r);
  wf(p + 40, f);
  wf(p + 44, r);
  wf(p + 48, n);
  p[0x34] = 3;
  p[0x35] = 4;
  wh(p + 0x36, 0xffff);
  p[0x38] = p[0x39] = 1;
  p[0x3a] = 2;
  p[0x3b] = 8;
  wh(p + 0x4c, 0xffff);
  p[0x54] = 0x31;
  wh(p + 0x5e, (uint16_t)(0x1003 + index));
  if (!index) {
    ww(p + 0x3c, 0x720);
    p[0x44] = 0xff;
  }
  node *entry = &t->nodes[t->count++];
  entry->view = (gh_at_native_unit){p, 0x9c, (uint32_t)t->count};
  insert(s, entry, 1);
  *out = entry->view;
  return GH_AT_OK;
}
gh_scene_at_status gh_scene_at_unlink_r506_room_area_002c2fd8(gh_scene_at_manager *s, gh_at_native_unit v)
{
  if (!s || !s->native_units || s->native_units->room != 0x506 || !own(s, v) || v.bytes[0x35] != 4 ||
      h(v.bytes + 0x5e) < 0x1003 || h(v.bytes + 0x5e) > 0x1005)
    return GH_AT_ARGUMENT;
  node *n = resolve(s->native_units, v.handle);
  if (!n->linked)
    return GH_AT_OK;
  gh_at_link *link = &s->heads[1];
  size_t guard = 0;
  while (link->kind == GH_AT_LINK_UNIT) {
    if (++guard > s->native_units->count)
      return GH_AT_BOUNDS;
    node *current = resolve(s->native_units, link->index);
    if (!current || !current->linked)
      return GH_AT_BOUNDS;
    if (current == n) {
      *link = n->next;
      n->linked = 0;
      n->next = (gh_at_link){GH_AT_LINK_END, 0};
      return GH_AT_OK;
    }
    link = &current->next;
  }
  return GH_AT_BOUNDS;
}
gh_scene_at_status gh_scene_at_add_boss_message_002c2f90(gh_scene_at_manager *s,
 uint16_t room,gh_r207_allocation memory,const float position[3],gh_at_native_unit *output)
{
 if(!position)return GH_AT_ARGUMENT;
 if(room!=0x605&&room!=0x803&&room!=0x804&&room!=0x805)return GH_AT_UNSUPPORTED;
 float xyz[1][3];memcpy(xyz,position,sizeof(xyz));
 return add_message_areas(s,room,memory,xyz,output,1,room==0x605?0x1001:0x1000);
}

/* R606 REL1428: ZeroVec area2x2, kind4/hit1/trigger8/action14;
 * addUnitData(priority1,GetEm(14),part=-1) binds the actor root. */
gh_scene_at_status
gh_scene_at_add_r606_hm_message_002c2f90(gh_scene_at_manager *s, gh_r207_allocation memory,
                                         const gh_title_player_view *actor, uint32_t handle, void *context,
                                         gh_at_parent_matrix resolve, gh_at_native_unit *out)
{
  if (!s || !s->ready || !s->native_units || !out || !memory.pointer || !memory.owner || !actor ||
      !actor->bytes || actor->size < 0x642 || !handle || !context || !resolve)
    return GH_AT_ARGUMENT;
  struct gh_scene_at_units *t = s->native_units;
  size_t bytes = 0;
  if (t->room != 0x606 || !t->reference || t->count >= t->capacity ||
      gh_heap_allocation_bytes(t->heap, memory, &bytes) || bytes != 0x32c ||
      h(actor->bytes + 0x2fe) != 0x2a2 || h(actor->bytes + 0x640) != 14)
    return fail(s, 0x2c2f90, 0, GH_AT_UNSUPPORTED);
  uint8_t *p = (uint8_t *)memory.pointer + 8;
  for (size_t i = 0; i < t->count; i++)
    if (t->nodes[i].view.bytes == p)
      return fail(s, 0x2c2f90, 0, GH_AT_UNSUPPORTED);
  memset(p, 0, 0x9c);
  p[4] = 1;
  p[5] = 1;
  wf(p + 12, 2);
  wf(p + 16, 1);
  wf(p + 20, -1);
  wf(p + 24, -1);
  wf(p + 28, -1);
  wf(p + 32, 1);
  wf(p + 36, 1);
  wf(p + 40, 1);
  wf(p + 44, 1);
  wf(p + 48, -1);
  p[0x34] = 3;
  p[0x35] = 4;
  wh(p + 0x36, 0xffff);
  p[0x38] = 1;
  p[0x39] = 1;
  p[0x3a] = 14;
  p[0x3b] = 8;
  ww(p + 0x48, handle);
  wh(p + 0x4c, 0xffff);
  p[0x54] = 0x31;
  wh(p + 0x5e, 0x1002);
  node *n = &t->nodes[t->count++];
  memset(n, 0, sizeof(*n));
  n->parent_context = context;
  n->parent_matrix = resolve;
  n->view = (gh_at_native_unit){p, 0x9c, (uint32_t)t->count};
  insert(s, n, 1);
  *out = n->view;
  return GH_AT_OK;
}

/*R600 REL2340: two borrowed A4-byte blocks inside the real150 work.
 * Their local9C message follows EMA8 stampF/10, not an allocated copy.*/
gh_scene_at_status gh_scene_at_add_r600_civilian_002c2f90(gh_scene_at_manager *s, gh_r207_allocation memory,
                                                          unsigned index, const gh_title_player_view *actor,
                                                          uint32_t handle, void *context,
                                                          gh_at_parent_matrix parent,
                                                          gh_at_native_unit *out)
{
  if (!s || !s->ready || !s->native_units || !out || !memory.pointer || !memory.owner || index > 1 ||
      !context || !parent || (actor ? (!actor->bytes || actor->size < 0x642 || !handle) : handle != 0))
    return GH_AT_ARGUMENT;
  struct gh_scene_at_units *t = s->native_units;
  size_t bytes = 0;
  if (t->room != 0x600 || !t->reference || gh_heap_allocation_bytes(t->heap, memory, &bytes) ||
      bytes != 0x150)
    return fail(s, 0x2c2f90, 0, GH_AT_UNSUPPORTED);
  uint8_t *block = (uint8_t *)memory.pointer + index * 0xa4, *p = block + 8;
  const unsigned stamp = 15 + index, message = h(block + 4);
  if (w(block) != stamp || (index ? (message != 0x1004 && message != 0x1005) : message != 0x1004) ||
      w(block + 4) != message ||
      (actor && (actor->original_vtable214 != 0x448ca0 || w(actor->bytes + 0x214) != 0x448ca0 ||
                 h(actor->bytes + 0x2fe) != 0x2a8 || w(actor->bytes + 0x564) != 0x2a2 + index ||
                 h(actor->bytes + 0x640) != stamp)))
    return fail(s, 0x2c2f90, 0, GH_AT_UNSUPPORTED);
  for (size_t i = 0; i < t->count; ++i)
    if (t->nodes[i].view.bytes == p) {
      node *n = t->nodes + i;
      if (!n->linked || n->view.size != 0x9c || w(p + 0x48) != handle || h(p + 0x5e) != message ||
          n->parent_context != (handle ? context : NULL) || n->parent_matrix != (handle ? parent : NULL))
        return GH_AT_ARGUMENT;
      *out = n->view;
      return GH_AT_OK;
    }
  if (t->count >= t->capacity)
    return fail(s, 0x2c2f90, 0, GH_AT_BOUNDS);
  memset(p, 0, 0x9c);
  p[4] = p[5] = 1;
  wf(p + 12, 2);
  wf(p + 16, 2);
  static const float xz[] = {-2, -2, -2, 2, 2, 2, 2, -2};
  for (unsigned i = 0; i < 8; ++i)
    wf(p + 20 + 4 * i, xz[i]);
  p[0x34] = 3;
  p[0x35] = 4;
  wh(p + 0x36, 0xffff);
  p[0x38] = p[0x39] = 1;
  p[0x3a] = 14;
  p[0x3b] = 8;
  ww(p + 0x48, handle);
  wh(p + 0x4c, 0xffff);
  p[0x54] = 0x31;
  wh(p + 0x5e, (uint16_t)message);
  node *n = &t->nodes[t->count++];
  memset(n, 0, sizeof(*n));
  n->parent_context = handle ? context : NULL;
  n->parent_matrix = handle ? parent : NULL;
  n->view = (gh_at_native_unit){p, 0x9c, (uint32_t)t->count};
  insert(s, n, 1);
  *out = n->view;
  return GH_AT_OK;
}

#include "scene_at_units_r205.inc"

/* 2C1D68 copies the local shape, then applies the current root matrix
 * to its four XZ vertices. Y comes from the first transformed point. */
gh_scene_at_status gh_scene_at_attached_shape_002c1d68(gh_scene_at_manager *s, gh_at_native_unit u,
                                                       uint8_t out[0x30])
{
  if (!s || !s->native_units || !out || !u.bytes || u.size < 0x50 || !u.handle ||
      u.handle > s->native_units->count)
    return GH_AT_ARGUMENT;
  const node *n = &s->native_units->nodes[u.handle - 1];
  const uint8_t *p = u.bytes;
  if (n->view.bytes != p || n->view.size != u.size || !n->linked || !n->parent_matrix || !w(p + 0x48) ||
      h(p + 0x4c) != 0xffff || (p[0x34] & 0x30) || p[5] != 1)
    return GH_AT_UNSUPPORTED;
  float matrix[16], point[3], world[4];
  gh_scene_at_status st = n->parent_matrix(n->parent_context, w(p + 0x48), matrix);
  if (st)
    return st;
  memcpy(out, p + 4, 0x30);
  memcpy(point + 1, p + 8, 4);
  for (size_t i = 0; i < 4; i++) {
    memcpy(point, p + 0x14 + i * 8, 4);
    memcpy(point + 2, p + 0x18 + i * 8, 4);
    st = gh_scene_at_apply_world_001508d8(matrix, point, world);
    if (st)
      return st;
    if (!i)
      memcpy(out + 4, world + 1, 4);
    memcpy(out + 0x10 + i * 8, world, 4);
    memcpy(out + 0x14 + i * 8, world + 2, 4);
  }
  return GH_AT_OK;
}

gh_scene_at_status gh_scene_at_find_region(gh_scene_at_manager *s, const float point[3],
                                          unsigned kind, gh_at_native_unit *match, uint32_t *pc)
{
  if (pc)
    *pc = 0;
  if (!s || !s->ready || !point || !match || kind < 11 || kind > 13)
    return GH_AT_ARGUMENT;
  *match = (gh_at_native_unit){0};
  gh_at_native_unit unit;
  if (pc)
    *pc = 0x2c30c0;
  gh_scene_at_status e = gh_scene_at_first_unit_002c30c0(s, &unit);
  if (e)
    return e;
  size_t remaining = gh_scene_at_native_unit_count(s);
  while (unit.bytes) {
    if (pc)
      *pc = 0x2c30c8;
    if (!remaining-- || unit.size != 0x9c)
      return GH_AT_BOUNDS;
    const uint8_t *p = unit.bytes;
    if (p[0x35] == kind && (kind == 13 || (p[0x34] & 1u))) {
      if (w(p + 0x48)) {
        if (pc)
          *pc = 0x2c1d68;
        return GH_AT_UNSUPPORTED;
      }
      int inside;
      e = gh_scene_at_region_contains_001f83e8(p + 4, point, &inside);
      if (e) {
        if (pc)
          *pc = 0x1f83e8;
        return e;
      }
      if (inside) {
        *match = unit;
        break;
      }
    }
    e = gh_scene_at_next_unit_002c30c8(s, unit, &unit);
    if (e)
      return e;
  }
  if (pc)
    *pc = 0;
  return GH_AT_OK;
}

gh_scene_at_status gh_scene_at_type12_region_002c2638(gh_scene_at_manager *s, const float point[3],
                                                      float center[3], uint32_t *parameter, int *hit,
                                                      uint32_t *pc)
{
  if (pc)
    *pc = 0x2c2638;
  if (!s || !s->ready || !point || !hit)
    return GH_AT_ARGUMENT;
  *hit = 0;
  gh_at_native_unit unit;
  gh_scene_at_status e = gh_scene_at_find_region(s, point, 12, &unit, pc);
  if (e || !unit.bytes)
    return e;
  if (center) {
    float xyz[3];
    e = gh_scene_at_center_002c0e78(unit, xyz);
    if (e) {
      if (pc)
        *pc = 0x2c0e78;
      return e;
    }
    memcpy(center, xyz, sizeof(xyz));
  }
  if (parameter)
    memcpy(parameter, unit.bytes + 0x10, 4);
  *hit = 1;
  return GH_AT_OK;
}

gh_scene_at_status gh_scene_at_type13_region_002c2568(gh_scene_at_manager *s, const float point[3],
                                                      float output[3], int *hit, uint32_t *pc)
{
  if (pc)
    *pc = 0x2c2568;
  if (!s || !s->ready || !point || !hit)
    return GH_AT_ARGUMENT;
  *hit = 0;
  gh_at_native_unit unit;
  gh_scene_at_status e = gh_scene_at_find_region(s, point, 13, &unit, pc);
  if (e || !unit.bytes)
    return e;
  if (output)
    memcpy(output, unit.bytes + 0x5c, 12);
  *hit = 1;
  return GH_AT_OK;
}

static float center_scalar(const void *p)
{
 float value;
 memcpy(&value,p,4);
 return value;
}

static float center_add(float a,float b)
{
 volatile float value=a+b;
 return value;
}

gh_scene_at_status gh_scene_at_center_002c0e78(gh_at_native_unit unit,float destination[3])
{
 if(!destination)return GH_AT_ARGUMENT;
 if(!unit.bytes)return GH_AT_OK;
 if(unit.size<0x35)return GH_AT_BOUNDS;
 if(!(unit.bytes[0x34]&1u))return GH_AT_OK;
 const uint8_t *shape=unit.bytes+4;
 fenv_t env;
 if(feholdexcept(&env))return GH_AT_UNSUPPORTED;
 if(fesetround(FE_TOWARDZERO)){
  (void)fesetenv(&env);
  return GH_AT_UNSUPPORTED;
 }
 if(shape[1]==1||shape[1]==2){
  destination[0]=center_scalar(shape+0x10);
  destination[1]=center_scalar(shape+4);
  destination[2]=center_scalar(shape+0x14);
  if(shape[1]==1){
   for(unsigned k=1;k<4;k++){
    destination[0]=center_add(destination[0],center_scalar(shape+0x10+k*8));
    destination[2]=center_add(destination[2],center_scalar(shape+0x14+k*8));
   }
   volatile float x=destination[0]*0.25f,z=destination[2]*0.25f;
   destination[0]=x;
   destination[2]=z;
  }
 }
 destination[1]=center_add(destination[1],0.4f);
 if(fesetenv(&env)||!isfinite(destination[0])||!isfinite(destination[1])||!isfinite(destination[2]))
  return GH_AT_UNSUPPORTED;
 return GH_AT_OK;
}

/* 2C2A48 narrows the id before the manager walk. Unlike a missing
 * unit, a disabled unit is still present. Its center call is a no-op. */
gh_scene_at_status gh_scene_at_center_by_id_002c2a48(gh_scene_at_manager *manager, uint32_t id,
                                                     float destination[3], gh_at_presence presence)
{
  if (!manager || !manager->ready || !destination ||
      (presence != GH_AT_OPTIONAL && presence != GH_AT_REQUIRED))
    return GH_AT_ARGUMENT;
  gh_at_native_unit unit = {0};
  if (manager->native_units) {
    const gh_scene_at_status status = gh_scene_at_find_id_002c3118(manager, (uint16_t)id, &unit);
    if (status)
      return status;
  }
  if (!unit.bytes)
    return presence == GH_AT_REQUIRED ? GH_AT_UNSUPPORTED : GH_AT_OK;
  return gh_scene_at_center_002c0e78(unit, destination);
}

gh_scene_at_status gh_scene_at_find_id_002c3118(gh_scene_at_manager *manager,
 uint32_t id,gh_at_native_unit *unit)
{
 if(!manager||!manager->ready||!unit)return GH_AT_ARGUMENT;
 *unit=(gh_at_native_unit){0};
 if(id==0xfffffu)return GH_AT_OK;
 gh_scene_at_status status=gh_scene_at_first_unit_002c30c0(manager,unit);
 size_t visited=0;
 const size_t limit=gh_scene_at_native_unit_count(manager);
 while(!status&&unit->bytes){
  if(++visited>limit)return GH_AT_BOUNDS;
  if(h(unit->bytes+0x36)==id)return GH_AT_OK;
  status=gh_scene_at_next_unit_002c30c8(manager,*unit,unit);
 }
 return status;
}
