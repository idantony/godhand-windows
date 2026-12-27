#include "game_esp_trail_draw.h"
#include "game_scene_at_geometry.h"
#include "../assets/static_mesh_vu_numeric.h"
#include <fenv.h>
#include <math.h>
#include <string.h>
static uint32_t word(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static float num(const void*p){float n;memcpy(&n,p,4);return n;}
static float add(float a,float b){volatile float n=a+b;return n;}
static float mul(float a,float b){volatile float n=a*b;return n;}
static float divf(float a,float b){volatile float n=a/b;return n;}
static gh_effect_status reject(uint32_t *f,uint32_t pc,gh_effect_status s){*f=pc;return s;}
/* 3C3560 from SLUS_215.03, verified read-only cubic basis; multiplication
 * and Horner evaluation follow 2D4DC8 and 2D4EF8. */
static void centre(const float *history,unsigned index,unsigned stride,float out[3]){
 if(stride==1){memcpy(out,history+4*index,12);return;}
 static const float basis[16]={
  1,-0x1.d55556p+0f,1,-0x1.555556p-3f, 0,3,-2.5f,.5f,
  0,-1.5f,2,-.5f, 0,0x1.555556p-2f,-.5f,0x1.555556p-3f};
 unsigned base=index/stride;
 float t=divf((float)(index%stride),(float)stride);
 if(base){base--;t=add(t,1);}
 for(unsigned axis=0;axis<3;axis++){
  float coeff[4];
  for(unsigned k=0;k<4;k++){
   float n=mul(basis[k],history[4*base+axis]);
   for(unsigned j=1;j<4;j++)n=add(n,mul(basis[4*j+k],history[4*(base+j)+axis]));
   coeff[k]=n;
  }
  out[axis]=add(mul(add(mul(add(mul(coeff[3],t),coeff[2]),t),coeff[1]),t),coeff[0]);
 }
}
static int norm(float x[3]){
 float s=add(add(mul(x[0],x[0]),mul(x[1],x[1])),mul(x[2],x[2]));
 if(!isfinite(s)||s<0)return 0;
 if(s==0){x[0]=x[1]=x[2]=0;return 1;}
 volatile float r=sqrtf(s);
 float q;
 if(!gh_static_vu_reciprocal(r,&q))return 0;
 for(unsigned k=0;k<3;k++)x[k]=mul(x[k],q);
 return 1;
}
static int xyz(const float view[16],const float p[3],float out[4]){
 return !gh_scene_at_apply_world_001508d8(view,p,out);
}
static gh_effect_status prepare(const gh_effects_trans_bindings*b,unsigned slot,
 const gh_effect_esp_view*v,unsigned batch,gh_effect_trans_packet*out,uint32_t*f){
 if(!b||!v||!out||!v->payload)return GH_EFFECT_ARGUMENT;
 const uint8_t *p=v->payload;
 const int packet_edges=v->type==0x24;
 const int two_edges=v->type==0x20||packet_edges;
 const int devil=v->type==0x1f;
 if((v->type!=9&&!two_edges&&!devil)||!v->initialized||!gh_effect_esp_trail_is_bound(b->storage.effects,v)||
    v->payload_size!=0x400||word(p+0xf0)!=(packet_edges?0x44f6d8u:two_edges?0x44f4f8u:devil?0x44f448u:0x44e8c8u))
  return reject(f,0x2ec398,GH_EFFECT_ARGUMENT);
 if(word(p+0x11c)&0x800000u){*out=(gh_effect_trans_packet){0};return GH_EFFECT_OK;}
 const unsigned stride=word(p+0x2e4);
 const uint32_t pc=stride==1?0x2ec398:0x2edf70,flags=word(p+0x11c),mode=word(p+0x2e0);
 /* EV03's EL46 uses the same 2ECF70 single-step 1x2 atlas as
  * EV09 and EV6C, with just two samples. The trail binding above
  * verifies the mounted EST 14, original row and actor part. */
 const int short_chain =
     devil && stride == 1 &&
     (((word(p + 0x23a) == 0x00060006u || word(p + 0x23a) == 0x000c0006u) && p[0x249] == 4) ||
      (word(p + 0x23a) == 0x000e0006u && p[0x249] == 2 && v->record.bytes[0xbe] == 32));
 const int atlas_ribbon=((v->type==9&&stride>1)||short_chain)&&mode==1;
 const gh_display_state*d=b->display;
 if(!d||!d->initialized||!b->camera||!b->init||!b->camera->constructed||
    b->camera->identity!=b->init->active_camera||b->camera->policy!=GH_CAMERA_NATIVE_BINARY32_REFERENCE||
    b->cvt_policy!=GH_FRAME_CHOP_REFERENCE||b->policy!=GH_STATIC_BINARY32_REFERENCE)
  return reject(f,0x147528,GH_EFFECT_UNSUPPORTED);
 if(!stride||(two_edges?(packet_edges?(mode!=12u&&mode!=13u):(mode!=4u&&mode!=5u)):(!atlas_ribbon&&(mode&~2u)))||!v->target120_known_null||word(p+0x120)||word(p+0x114)||
    !(flags&0x1000000u)||(int8_t)p[0x101]>2)
  return reject(f,pc,GH_EFFECT_UNSUPPORTED);
 const float *history=NULL,*other_history=NULL;
 unsigned count=0;
 if(gh_effect_create_esp_trail_view_edges(b->storage.effects,slot,v->serial,&history,&other_history,&count)||
    count<2||count>120||(stride!=1&&((count-1)/stride?((count-1)/stride+2):3)>=count))
  return reject(f,0x2edea0,GH_EFFECT_UNSUPPORTED);
 const uint8_t *cached=NULL;size_t cached_bytes=0;unsigned cached_stride=0;
 if(packet_edges&&(gh_effect_create_esp_trail_packet_view(b->storage.effects,slot,v->serial,0,
    &cached,&cached_bytes,&cached_stride)||cached_stride!=0x60||
    cached_bytes!=0xf0+(size_t)count*0x60))return reject(f,pc,GH_EFFECT_ARGUMENT);
 const unsigned batches=(count-2)/GH_EFFECT_TRANS_QUAD_CAPACITY+1;
 if(batch>=batches)return reject(f,pc,GH_EFFECT_ARGUMENT);
 /* The original GIF draws one connected strip. Submit the later chunks
  * first because equal-depth OT entries execute in reverse insertion order. */
 const unsigned begin=1+(batches-1-batch)*GH_EFFECT_TRANS_QUAD_CAPACITY;
 const unsigned end=begin+GH_EFFECT_TRANS_QUAD_CAPACITY;
 float camera[16],eye[3],points[120][3],other_points[120][3];
 memcpy(camera,b->camera->fields,64);memcpy(eye,b->camera->fields+0x210,12);
 for(unsigned i=0;i<count;i++){
  centre(history,i,stride,points[i]);
  if(other_history)centre(other_history,i,stride,other_points[i]);
 }
 const float bias=num(p+0x254);
 float head[3],direction[3],projected[4];
 for(unsigned j=0;j<3;j++){head[j]=history[j];direction[j]=add(head[j],-eye[j]);}
 if(!isfinite(bias))return reject(f,pc,GH_EFFECT_UNSUPPORTED);
 if(bias!=0){
  if(!norm(direction))return reject(f,0x101e28,GH_EFFECT_UNSUPPORTED);
  for(unsigned j=0;j<3;j++)head[j]=add(head[j],mul(direction[j],bias));
 }
 if(!xyz(camera,head,projected))return reject(f,0x30a2b0,GH_EFFECT_UNSUPPORTED);
 const float divisor=projected[3];
 float q;
 if(!gh_static_vu_reciprocal(divisor,&q)||divisor>=2147483520.0f)
  return reject(f,0x30a468,GH_EFFECT_UNSUPPORTED);
 const gh_stage_material *material=NULL;
 gh_effect_status status=gh_effect_sprite_material_00151398(b->textures,v->texture,1,&material,f);
 if(status)return status;
 uint32_t colour=0;
 for(unsigned j=0;j<4;j++){
  float c=mul(num(p+0x188+4*j),128);
  if(!isfinite(c))return reject(f,pc,GH_EFFECT_UNSUPPORTED);
  if(c<0)c=0;else if(c>255)c=255;
  if(j==3&&p[0x24c])c=mul(c,divf((float)((int)p[0x24c]-(int)p[0x24d]),p[0x24c]));
  if(c<0||c>255)return reject(f,pc,GH_EFFECT_UNSUPPORTED);
  colour|=(uint32_t)c<<(8*j);
 }
 const float first_width=num(p+0x24),last_width=num(p+0x20);
 float width=first_width,step=divf(add(last_width,-first_width),(float)count);
 if(mode&2)step=add(step,step);
 float u=flags&0x10000000u?-1:1,v_step=flags&0x08000000u?1:-1;
 if(devil)v_step=-v_step; /* 2F5788 seeds signed V before the shared Draw. */
 float u_origin=0,v_origin=0;
 /* Original2ECF70 uses integer texture dimensions / atlas columns and
  * rows, then frame modulo/division. A8:15 owns the real16x2 variant. */
 const int r202_atlas = v->type == 9 && stride == 2 && mode == 1 && word(p + 0x23a) == 0x1500a8u &&
                        p[0x245] == 16 && p[0x246] == 2 &&
                        gh_effect_registered_object_esp_is_bound(b->storage.effects, v);
 if ((packet_edges && (mode & 1)) || r202_atlas) {
   const int frame = (int8_t)p[0x244];
   const unsigned cols = p[0x245], rows = p[0x246];
   if (!cols || !rows || frame < 0 || (unsigned)frame >= cols * rows || !material->width ||
       !material->height)
     return reject(f, pc, GH_EFFECT_UNSUPPORTED);
   u = divf((float)(material->width / cols), (float)material->width);
   v_step = divf((float)(material->height / rows), (float)material->height);
   u_origin = mul((float)((unsigned)frame % cols), u);
   v_origin = mul((float)((unsigned)frame / cols), v_step);
   const float offset = mul(num(p + 0x2d8), v_step);
   if (flags & 0x10000000u) {
     u_origin = add(u_origin, u);
     u = -u;
   }
   if (flags & 0x08000000u) {
     v_origin = add(v_origin, v_step);
     v_step = -v_step;
   }
   v_origin = add(offset, v_origin);
 } else if ((two_edges && (mode & 1)) || atlas_ribbon) {
   const int frame = (int8_t)p[0x244];
   if (p[0x245] != 1 || p[0x246] != 2 || frame < 0 || frame >= 2 || !material->height ||
       material->height % 2 || word(p + 0x2d8) || word(p + 0x2d4) != 0x3f800000u)
     return reject(f, pc, GH_EFFECT_UNSUPPORTED);
   /* Both 2ECF70 and 2EEB44 read the current cell. */
   u_origin = flags & 0x10000000u ? 1.0f : 0.0f;
   v_origin = mul((float)frame, 0.5f);
   v_step = 0.5f;
   if (flags & 0x08000000u) {
     v_origin = add(v_origin, v_step);
     v_step = -v_step;
   }
 }
 unsigned kick_history=6;
 gh_effect_trans_vertex prior[2]={0};
 gh_effect_trans_packet packet={0};
 packet.original_callee=pc;packet.slot=slot;packet.serial=v->serial;
 packet.kind=GH_EFFECT_PASS_SPRITE;packet.source=GH_EFFECT_SURFACE_MATERIAL;
 packet.destination=GH_EFFECT_SURFACE_SCENE_COLOR;packet.prim=packet_edges?0x5c:0x54;
 packet.writes_tex0=1;packet.tex0=material->source_tex0;packet.material=material;
 packet.inherited_sampler=1;packet.writes_clamp=1;
 packet.frame_mask=(word(v->record.bytes+4)&0x1000u)?0:0xff000000u;
 packet.test=(flags&0x1000u)?0x3000d:0x5000d;
 packet.zbuf=UINT64_C(0xa0000f8)|((flags&0x80000u)?0:UINT64_C(1)<<32);
 packet.restores_scene_target=1;packet.restore_zbuf=0xa0000f8;
 static const uint64_t alpha[]={0x8000000044,0x8000000048,0x80000000a1,0x8000000041,0x8000000049,0x8000000068,0x8000000009,0x8000000046,0x80000000a4,0x8000000042,0x8000000006};
 if(p[0x247]>10)return reject(f,0x3002b0,GH_EFFECT_UNSUPPORTED);
 packet.alpha=alpha[p[0x247]];
 unsigned bank=2;
 unsigned depth=divisor>970?1020u:(unsigned)(divisor<1?1:(int)divisor)+50u;
 if(flags&0x2000u){bank=3;depth=flags&0x4000u?1:2;}
 else if(flags&0x4000u){bank=3;depth=5;}
 packet.order=(gh_ui_order_group){.bank=bank,.depth=depth,
  .identity=((uint64_t)v->serial<<32)|((uint64_t)slot<<8)|batch};
 for(unsigned i=0;i<count;i++){
  if(i){width=add(width,(mode&2)&&i>=count/2?-step:step);if((mode&2)&&i>=count/2&&width<0)width=0;}
  const float *point=points[i],*next=points[i?i:1],*prev=points[i?i-1:0];
  float normal[3];
  if(!two_edges){
   float tangent[3],ray[3];
   for(unsigned j=0;j<3;j++){tangent[j]=add(next[j],-prev[j]);ray[j]=add(point[j],-eye[j]);}
   for(unsigned j=0;j<3;j++){unsigned k=(j+1)%3,l=(j+2)%3;normal[j]=add(mul(ray[k],tangent[l]),-mul(ray[l],tangent[k]));}
   if(!norm(normal)||!isfinite(width))return reject(f,0x30a370,GH_EFFECT_UNSUPPORTED);
  }
  float texture_v_step=divf(mul(v_step,(float)i),(float)(count-1));
  if(packet_edges)texture_v_step=mul(texture_v_step,num(p+0x2d4));
  const float texture_v=(two_edges||atlas_ribbon)?add(v_origin,texture_v_step):texture_v_step;
  gh_effect_trans_quad segment={0};
  for(unsigned side=0;side<2;side++){
   float corner[3],clip[4];
   if(two_edges)memcpy(corner,side?other_points[i]:point,12);
   else for(unsigned j=0;j<3;j++)corner[j]=add(point[j],mul(side?width:-width,normal[j]));
   if(!xyz(camera,corner,clip))return reject(f,0x30a2b0,GH_EFFECT_UNSUPPORTED);
   int32_t fixed[3];
   for(unsigned j=0;j<3;j++)if(!gh_static_vu_ftoi4(mul(clip[j],q),fixed+j))
    return reject(f,0x30a570,GH_EFFECT_UNSUPPORTED);
   int32_t x=fixed[0]>>4,y=fixed[1]>>4;
   if(fixed[2]<0||x<0x400-d->screen_width/2||x>0xc00+d->screen_width-d->screen_width/2||
      y<d->gs_y_origin-0x400||y>d->gs_y_origin+d->screen_lines+0x400)kick_history|=1;
   uint32_t vertex_colour=colour;
   if(packet_edges){
    const uint8_t *rgba=cached+0xb0+(size_t)i*0x60+side*0x30;
    /* Init owns the per-vertex RGBA ramp; Draw only changes ST/XYZ. */
    if(word(rgba+4)!=0x3f800000u||word(rgba+8)!=1||word(rgba+12))
     return reject(f,pc,GH_EFFECT_UNSUPPORTED);
    vertex_colour=word(rgba);
   }
   float vertex_s=side?add(u_origin,u):u_origin,vertex_t=texture_v;
   if(packet_edges&&!(mode&1)){
    const uint8_t *st=cached+0xa0+(size_t)i*0x60+side*0x30;
    if(word(st+8)!=2||word(st+12))return reject(f,pc,GH_EFFECT_UNSUPPORTED);
    vertex_s=num(st);vertex_t=num(st+4);
   }
   if(!isfinite(vertex_s)||!isfinite(vertex_t))return reject(f,pc,GH_EFFECT_UNSUPPORTED);
   const gh_effect_trans_vertex current={.x12_4=fixed[0],.y12_4=fixed[1],.z=(uint32_t)fixed[2]>>4,
    .rgba=vertex_colour,.q=1,.s=vertex_s,.t=vertex_t};
   if(!(kick_history&7u)&&i){
    unsigned k=segment.vertex_count;
    segment.vertices[k]=prior[side?1:0];segment.vertices[k+1]=prior[side?0:1];
    segment.vertices[k+2]=current;segment.vertex_count+=3;
   }
   prior[0]=prior[1];prior[1]=current;
   kick_history=(kick_history&0x7fu)<<1;
  }
  if(segment.vertex_count&&i>=begin&&i<end)packet.quads[packet.quad_count++]=segment;
 }
 *out=packet;
 return GH_EFFECT_OK;
}
gh_effect_status gh_esp09_draw_002ec398(const gh_effects_trans_bindings*b,unsigned slot,
 const gh_effect_esp_view*v,unsigned batch,gh_effect_trans_packet*out,uint32_t*f){
 if(!f)return GH_EFFECT_ARGUMENT;
 *f=0;
 fenv_t env;
 if(feholdexcept(&env))return reject(f,0x2ec398,GH_EFFECT_UNSUPPORTED);
 if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return reject(f,0x2ec398,GH_EFFECT_UNSUPPORTED);}
 gh_effect_status s=prepare(b,slot,v,batch,out,f);
 if(fesetenv(&env))return reject(f,0x2ec398,GH_EFFECT_UNSUPPORTED);
 return s;
}
