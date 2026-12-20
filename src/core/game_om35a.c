/* Original315EB0/1ABD40/1ABE80; base cOm with native hitarea/scene owners. */
#include "game_om35a.h"
#include "game_om_base.h"
#include "game_om_frame.h"
#include "game_actor_model_nodes.h"
#include <string.h>
#include <math.h>
#include <fenv.h>
static uint32_t rd(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}
static void wr(uint8_t*p,unsigned off,uint32_t n){memcpy(p+off,&n,4);}
static unsigned h(const uint8_t*p){return p[0]|(unsigned)p[1]<<8;}
static int sh(const uint8_t*p){return (int16_t)h(p);}
static float val(const uint8_t*p){float n;memcpy(&n,p,4);return n;}
static float add(float a,float b){volatile float n=a+b;return n;}
static float mul(float a,float b){volatile float n=a*b;return n;}
static float divf(float a,float b){volatile float n=a/b;return n;}
static void wf(uint8_t*p,unsigned o,float v){memcpy(p+o,&v,4);}
static void wh(uint8_t*p,unsigned o,uint16_t v){memcpy(p+o,&v,2);}
static gh_scene_placement_status fail(gh_om35a_state*s,uint32_t pc,gh_scene_placement_status e){s->common.frontier=pc;return e;}
static const uint8_t *attributes(const gh_om_initializer_bindings*b)
{
 const uint8_t *e=b->elf;size_t n=b->elf_bytes;if(!e||n<52||memcmp(e,"\177ELF\1\1\1",7))return NULL;
 size_t ph=rd(e+28);unsigned stride=h(e+42),count=h(e+44);if(stride<32||ph>n||count>(n-ph)/stride)return NULL;
 const uint8_t *out=NULL;for(unsigned i=0;i<count;i++){const uint8_t*p=e+ph+(size_t)i*stride;
  uint32_t v=rd(p+8),z=rd(p+16),o=rd(p+4);if(rd(p)!=1||v>0x427dc0||(uint64_t)0x427dc0+96>(uint64_t)v+z)continue;
  if(o>n||z>n-o||out)return NULL;out=e+o+0x427dc0-v;}
 return out;
}
static int valid(const gh_om35a_state*s)
{
 const gh_om_object *o=s?s->common.object:NULL;
 if(!o||o->runtime_created||o->source.type!=0x35a||!o->view.bytes||o->view.alias_f0!=o->view.bytes+0xb0||o->view.size!=0x7a0||
    o->view.original_vtable214!=0x427e60||rd(o->view.bytes+0x214)!=0x427e60||h(o->view.bytes+0x2fe)!=0x35a||
    !o->registered||s->common.model.native_identity!=&s->common.model||s->common.model.root.bytes!=o->view.bytes||
    !s->common.model.ready||!o->resource_manager||gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))return 0;
 const gh_om_factory *factory=NULL;
 return gh_om_registered_model_owner(&s->common.model,&factory)==o&&factory&&factory->bindings.work==s->common.bindings->work;
}
gh_scene_placement_status gh_om35a_construct_001abd40(void *memory,size_t bytes,gh_title_player_view *out)
{
 if(!memory||!out)return GH_PLACE_ARGUMENT;if(bytes<0x7a0)return GH_PLACE_BOUNDS;
 gh_scene_placement_status e=gh_om_base_construct_001b6e90(memory,bytes,out);if(e)return e;
 uint8_t*p=memory;wr(p,0x214,0x427e60);out->original_vtable214=0x427e60;
 for(unsigned off=0x680;off<=0x750;off+=16){memset(p+off,0,12);wr(p,off+12,0x3f800000);}
 p[0x630]=p[0x631]=p[0x632]=0;wr(p,0x76c,0);wr(p,0x634,0);wr(p,0x638,0);
 for(unsigned off=0x660;off<=0x66c;off+=4)wr(p,off,0);
 for(unsigned off=0x760;off<=0x768;off+=4)wr(p,off,0);
 memset(p+0x63c,0,32);return GH_PLACE_OK;
}
gh_scene_placement_status gh_om35a_initialize_001abe80(gh_om35a_state*s,gh_om_object*o,const gh_om_initializer_bindings*b,int*out)
{
 if(!s||!o||!b||!out||o->source.type!=0x35a)return GH_PLACE_ARGUMENT;*out=0;
 int original=0;gh_scene_placement_status e=gh_om_common_initialize_001b6fb8(&s->common,o,b,&original);
 if(e||!original)return e?e:fail(s,0x1b6fb8,GH_PLACE_UNSUPPORTED);
 uint8_t*p=o->view.bytes;uint32_t pc=0;const gh_actor_part *root;
 if(!b->init||!b->shapes||!b->dynamic||!attributes(b))return fail(s,0x1fe218,GH_PLACE_UNSUPPORTED);
 if(gh_actor_model_part_at(&s->common.model,0,&root))return fail(s,0x14bfe0,GH_PLACE_BOUNDS);
 if(!s->stage){int present=0;
  if(gh_hitarea_object_create_001fe218(b->init,&o->view,1,&s->common.hitarea,&present,&pc))return fail(s,pc?pc:0x1fe218,GH_PLACE_UNSUPPORTED);
  s->common.hitarea_created=(uint8_t)present;wr(p,0x624,0);s->stage=1;}
 if(s->stage==1){if(s->common.hitarea_created){const uint32_t center[]={0,0x3f000000,0};int index;
   if(gh_hitarea_add_sphere_001fdaf0(&s->common.hitarea,b->shapes,root->bytes+0x80,center,0x3f333333,&index,&pc))return fail(s,pc?pc:0x1fdaf0,GH_PLACE_UNSUPPORTED);
   wr(s->common.hitarea.bytes,0,rd(s->common.hitarea.bytes)|1u);
   if(gh_hitarea_object_set_active_001fd668(&s->common.hitarea,0,&pc))return fail(s,pc?pc:0x1fd668,GH_PLACE_UNSUPPORTED);
  }s->stage=2;}
 if(s->stage==2){static const uint32_t factors[]={0x3f800000,0x3fb33333,0x3fe66667,0x40133333,0x402ccccd,0x40466666,0x40666666,0x40800000};
  const unsigned difficulty=((const uint8_t*)b->work)[0x5b1];uint32_t bits=difficulty>=1&&difficulty<=8?factors[difficulty-1]:0x3f800000;
  /* Positive exact significand product then chop. No callerFEnv cast. */
  const uint64_t product=(uint64_t)((bits&0x7fffffu)|0x800000u)*80u;
  const uint16_t hp=(uint16_t)(product>>(150u-(bits>>23)));wh(p,0x548,hp);wh(p,0x54a,hp);
  int present=0;if(gh_hitarea_object_create_001fe0e8(b->init,&o->view,2,&s->attack,&present,&pc))return fail(s,pc?pc:0x1fe0e8,GH_PLACE_UNSUPPORTED);
  s->attack_created=(uint8_t)(present&&!s->attack.fallback);wr(p,0x628,0);s->stage=3;}
 if(s->stage==3){if(s->attack.bytes){const uint32_t center[]={0,0x3ecccccd,0x3f333333},rotation[]={0,0,0},extent[]={0x40133333,0x3ecccccd,0x3fb33333};int index;
   if(gh_hitarea_add_box_001fd9d8(&s->attack,b->shapes,root->bytes+0x80,center,rotation,extent,&index,&pc))return fail(s,pc?pc:0x1fd9d8,GH_PLACE_UNSUPPORTED);
   wh(s->attack.bytes,0x46,0x37);wr(s->attack.bytes,0x4c,20);
   if(gh_hitarea_object_set_active_001fd668(&s->attack,0,&pc))return fail(s,pc?pc:0x1fd668,GH_PLACE_UNSUPPORTED);
  }s->stage=4;}
 if(s->stage==4){const float offset[]={0,1.5f,0},rotation[]={0,0,0};float extent[3];const uint32_t extent_bits[]={0x40a33333,0x40466666,0x3f333334};memcpy(extent,extent_bits,12);
  struct gh_scene_dynamic_box *box=NULL;int present=0;
  if(gh_scene_dynamic_box_create_0012ead8(b->dynamic,&o->view,p+0x80,offset,rotation,extent,attributes(b),&box,&present))return fail(s,b->dynamic->frontier?b->dynamic->frontier:0x12ead8,GH_PLACE_UNSUPPORTED);
  gh_om_door_geometry *g=&s->common.geometry_state;g->owner=b->dynamic;g->object=o;g->box=box;
  if(box&&gh_scene_dynamic_box_bind_slot(b->dynamic,box,&g->box))return fail(s,0x12ead8,GH_PLACE_UNSUPPORTED);
  g->complete=1;wr(p,0x5b8,rd(p+0x5b8)|0x188u);wr(p,0x790,0x40466666);wr(p,0x604,0);wr(p,0x608,1);
  /* The placement setter invokes1ADA88 with zero unless authored2C==1. */
  wr(p,0x600,o->source.bytes[0x2c]==1);p[0x60e]=0;wh(p,0x610,0);wr(p,0x5a0,rd(p+0x5a0)|0x10u);s->stage=5;}
 s->common.frontier=0;*out=1;return GH_PLACE_OK;
}
static gh_scene_placement_status layer(gh_om35a_state*s,unsigned selected,int hidden,float alpha,const float *rgb)
{
 for(unsigned i=0;i<s->common.model.script.mesh_count;i++){const gh_actor_node_packets *node;
  if(gh_actor_model_packet_at(&s->common.model,i,&node))return fail(s,0x14b6f8,GH_PLACE_BOUNDS);
  if(node->node[0x40c]!=selected)continue;
  if(hidden>=0)wr(node->node,0x380,hidden?rd(node->node+0x380)|1u:rd(node->node+0x380)&~1u);
  if(alpha>=0)wf(node->node,0x3ac,alpha);if(rgb)memcpy(node->node+0x3a0,rgb,12);
 }return GH_PLACE_OK;
}
static gh_scene_placement_status display(gh_om35a_state*s)
{
 uint8_t*p=s->common.object->view.bytes;unsigned mode=rd(p+0x608);float f=val(p+0x604);if(mode>2||!isfinite(f))return fail(s,0x1ac370,GH_PLACE_UNSUPPORTED);
 if(mode){for(unsigned i=1;i<=5;i++){gh_scene_placement_status e=layer(s,i,i<3,-1,NULL);if(e)return e;}
  f=add(f,mode==1?.05f:.02f);if(f>=1){f=1;p[0x60c]=(uint8_t)(mode==1);wr(p,0x608,0);
   if(mode==1&&s->common.hitarea_created){uint32_t pc=0;if(gh_hitarea_object_set_active_001fd668(&s->common.hitarea,1,&pc))return fail(s,pc?pc:0x1fd668,GH_PLACE_UNSUPPORTED);}}
  wf(p,0x604,f);gh_scene_placement_status e=layer(s,1,-1,mode==1?add(1,-f):f,NULL);if(e)return e;e=layer(s,2,-1,mode==1?f:add(1,-f),NULL);if(e)return e;
 }else{
  unsigned selected=1;if(p[0x60c])selected=sh(p+0x54a)<=0?5:rd(p+0x618)<20?2:rd(p+0x618)<40?3:4;
  for(unsigned i=1;i<=5;i++){gh_scene_placement_status e=layer(s,i,i==selected,-1,NULL);if(e)return e;}
  if(selected==5){const float rgb[]={.8f,.2f,.2f};gh_scene_placement_status e=layer(s,5,-1,-1,rgb);if(e)return e;}
 }
 const int hp=sh(p+0x54a),maximum=sh(p+0x548);if(!maximum)return fail(s,0x1ac6ec,GH_PLACE_UNSUPPORTED);
 float ratio=divf((float)hp,(float)maximum),rgb[3];if(ratio>=.7f){float y=add(mul(divf(add(1,-ratio),.3f),.8f),.2f);rgb[0]=.2f;rgb[1]=y;rgb[2]=add(1,-y);}else{float x=add(mul(divf(add(.7f,-ratio),.7f),.8f),.2f);rgb[0]=x;rgb[1]=add(1,-x);rgb[2]=.2f;}
 for(unsigned i=2;i<=4;i++){gh_scene_placement_status e=layer(s,i,-1,-1,rgb);if(e)return e;}return GH_PLACE_OK;
}
gh_scene_placement_status gh_om35a_wait_001ac980(gh_om35a_state*s,gh_game_init_state*init,uint8_t*phase,uint32_t*frontier)
{
 if(!s||!init||!phase||!frontier||s->stage!=5||s->common.bindings->init!=init)return GH_PLACE_ARGUMENT;
 *frontier=0;uint8_t*p=s->common.object->view.bytes;
 if(!*phase){
  if(sh(p+0x610)>0)return (*frontier=0x1ac908),GH_PLACE_UNSUPPORTED;
  if(p[0x2f4]==3&&p[0x60d]==1){
   for(unsigned i=1;i<3&&i<s->common.model.part_count;i++){
    uint8_t *part=s->common.model.parts[i].bytes;
    if(rd(part+0x104)){wr(part,0x104,0);wr(p,0x5b8,rd(p+0x5b8)|0x10u);}
   }*phase=3;return GH_PLACE_OK;
  }
  if(p[0x2f4]||p[0x2f5]||rd(p+0x618)>=41)return (*frontier=0x1acb50),GH_PLACE_UNSUPPORTED;
  *phase=1;}
 if(*phase==1){int remaining=(int8_t)(uint8_t)(p[0x621]-1u);p[0x621]=(uint8_t)remaining;
  if(remaining<=0){p[0x621]=5;int hp=sh(p+0x54a)+1,max=sh(p+0x548);wh(p,0x54a,(uint16_t)(hp<max?hp:max));}*phase=2;}
 if(*phase==2){if(!p[0x60d]&&s->common.hitarea_created&&(rd(s->common.hitarea.bytes+0x60)&1u))return (*frontier=0x1aca7c),GH_PLACE_UNSUPPORTED;
  gh_scene_placement_status e=display(s);if(e){*frontier=s->common.frontier;return e;}*phase=3;}
 return GH_PLACE_OK;
}
gh_scene_placement_status gh_om35a_set_face_001adae8(gh_om35a_state*s,int show)
{
 if(!valid(s)||s->stage!=5)return GH_PLACE_ARGUMENT;uint8_t*p=s->common.object->view.bytes;wr(p,0x604,0);wr(p,0x608,show?1:2);
 if(!show&&s->common.hitarea_created){uint32_t pc=0;if(gh_hitarea_object_set_active_001fd668(&s->common.hitarea,0,&pc))return fail(s,pc?pc:0x1fd668,GH_PLACE_UNSUPPORTED);}return GH_PLACE_OK;
}
gh_scene_placement_status gh_om35a_set_mode_001ada88(gh_om35a_state*s,int mode)
{
 if(!valid(s)||s->stage!=5||(mode!=0&&mode!=1))return GH_PLACE_ARGUMENT;uint8_t*p=s->common.object->view.bytes;
 if(rd(p+0x600)!=(uint32_t)mode&&p[0x60d]==1){
  gh_scene_placement_status e=gh_om35a_set_fix(s,0);if(e)return e;
  wr(p,0x600,(uint32_t)mode);return gh_om35a_set_fix(s,1);
 }wr(p,0x600,(uint32_t)mode);return GH_PLACE_OK;
}
gh_scene_placement_status gh_om35a_set_fix(gh_om35a_state*s,int open)
{
 if(!valid(s)||s->stage!=5)return GH_PLACE_ARGUMENT;uint8_t*p=s->common.object->view.bytes;if((p[0x60d]==1)==!!open)return GH_PLACE_OK;
 float y=val(s->common.object->view.alias_f0+4),step=val(p+0x790);if(rd(p+0x600))step=-step;if(!open)step=-step;
 fenv_t saved;if(feholdexcept(&saved))return fail(s,0x1b7e50,GH_PLACE_UNSUPPORTED);
 if(fesetround(FE_TONEAREST)){(void)fesetenv(&saved);return fail(s,0x1b7e50,GH_PLACE_UNSUPPORTED);}
 y=add(y,step);if(fesetenv(&saved))return fail(s,0x1b7e50,GH_PLACE_UNSUPPORTED);
 if(!isfinite(y))return fail(s,open?0x1ad918:0x1ad9c8,GH_PLACE_UNSUPPORTED);
 wf(s->common.object->view.alias_f0,4,y);memmove(p+0x490,s->common.object->view.alias_f0,12);wr(p,0x5b8,open?rd(p+0x5b8)&~0x100u:rd(p+0x5b8)|0x100u);
 p[0x60d]=(uint8_t)!!open;wr(p,0x2f4,open?3:0);wr(p,0x5b8,rd(p+0x5b8)|0x10u);return GH_PLACE_OK;
}
gh_scene_placement_status gh_om35a_abort(gh_om35a_state*s)
{
 if(!s)return GH_PLACE_ARGUMENT;uint32_t pc=0;if(s->attack_created){if(gh_hitarea_shapes_abort_object(&s->attack,&pc)||gh_hitarea_object_release_empty_001fe278(&s->attack,&pc))return fail(s,pc?pc:0x1fe148,GH_PLACE_UNSUPPORTED);s->attack_created=0;}
 return gh_om_initialize_abort(&s->common);
}
