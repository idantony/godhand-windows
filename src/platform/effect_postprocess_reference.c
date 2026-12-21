#include "effect_postprocess_reference.h"
#include "native_effect_sprite.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <math.h>
#include <fenv.h>

static int64_t floor_div(int64_t a,int64_t b){int64_t q=a/b,r=a%b;return q-(r<0);}
static int surface_valid(const gh_effect_post_surface*s){
 if(!s||!s->rgba||!s->width||!s->height||s->width>2048||s->height>2048||s->stride<(size_t)s->width*4)return 0;
 return s->height-1<=SIZE_MAX/s->stride&&(size_t)(s->height-1)*s->stride<=s->bytes&&(size_t)s->width*4<=s->bytes-(size_t)(s->height-1)*s->stride;
}
static gh_effect_post_status sampler(const gh_effect_post_sampler*s,int*linear){
 if(!s||!s->known||s->policy!=GH_EFFECT_SAMPLE_NATIVE_SEPARABLE_4BIT||s->clamp)return GH_EFFECT_POST_UNSUPPORTED;
 unsigned mag=(unsigned)(s->tex1>>5)&1,min=(unsigned)(s->tex1>>6)&7;
 if(((s->tex1>>2)&7)||(mag?!(min==1||min==4||min==5):!(min==0||min==2||min==3)))return GH_EFFECT_POST_UNSUPPORTED;
 *linear=(int)mag;return GH_EFFECT_POST_OK;
}
static gh_effect_post_status texel(const gh_effect_post_surface*s,unsigned w,unsigned h,int64_t x,int64_t y,uint8_t c[4]){
 x%=w;y%=h;if(x<0)x+=w;if(y<0)y+=h;
 if((uint64_t)x>=s->width||(uint64_t)y>=s->height)return GH_EFFECT_POST_BOUNDS;
 memcpy(c,s->rgba+(size_t)y*s->stride+(size_t)x*4,4);return GH_EFFECT_POST_OK;
}
gh_effect_post_status gh_effect_post_sample(const gh_effect_post_surface*s,uint32_t w,uint32_t h,
 const gh_effect_post_sampler*state,int64_t u,int64_t v,uint8_t out[4]){
 if(!surface_valid(s)||!out||!w||!h||w>1024||h>1024||(w&(w-1))||(h&(h-1))||u<INT32_MIN||u>INT32_MAX||v<INT32_MIN||v>INT32_MAX)return GH_EFFECT_POST_ARGUMENT;
 int linear;gh_effect_post_status e=sampler(state,&linear);if(e)return e;
 uint8_t result[4];if(!linear){e=texel(s,w,h,floor_div(u,16),floor_div(v,16),result);if(e)return e;}
 else{
  u-=8;v-=8;int64_t x=floor_div(u,16),y=floor_div(v,16);unsigned fx=(unsigned)(u-x*16),fy=(unsigned)(v-y*16);
  uint8_t rows[2][4];for(unsigned row=0;row<(fy?2u:1u);row++){
   uint8_t left[4],right[4];e=texel(s,w,h,x,y+row,left);if(e)return e;
   if(fx){e=texel(s,w,h,x+1,y+row,right);if(e)return e;}
   for(unsigned k=0;k<4;k++)rows[row][k]=(uint8_t)(fx?((unsigned)left[k]*(16-fx)+(unsigned)right[k]*fx)/16:left[k]);
  }
  for(unsigned k=0;k<4;k++)result[k]=(uint8_t)(fy?((unsigned)rows[0][k]*(16-fy)+(unsigned)rows[1][k]*fy)/16:rows[0][k]);
 }
 memcpy(out,result,4);return GH_EFFECT_POST_OK;
}
typedef struct {int64_t x0,y0,x1,y1;int64_t u0,v0,u1,v1;uint32_t rgba;} rectangle;
static int rect(const gh_effect_trans_quad*q,int clear,rectangle*r){
 if(q->vertex_count!=(clear?2:4))return 0;
 const gh_effect_trans_vertex*a=q->vertices,*d=q->vertices+(clear?1:3);
 *r=(rectangle){a->x12_4,a->y12_4,d->x12_4,d->y12_4,a->u12_4,a->v12_4,d->u12_4,d->v12_4,a->rgba};
 if(r->x1<=r->x0||r->y1<=r->y0)return 0;
 for(unsigned i=0;i<q->vertex_count;i++){
  uint32_t qbits;memcpy(&qbits,&q->vertices[i].q,4);
  if(qbits!=0x3f800000u||q->vertices[i].rgba!=r->rgba||q->vertices[i].z!=(clear?0xffffu:0u))return 0;
 }
 if(!clear){const gh_effect_trans_vertex*b=a+1,*c=a+2;if(b->x12_4!=d->x12_4||b->y12_4!=a->y12_4||c->x12_4!=a->x12_4||c->y12_4!=d->y12_4||b->u12_4!=d->u12_4||b->v12_4!=a->v12_4||c->u12_4!=a->u12_4||c->v12_4!=d->v12_4)return 0;}
 return 1;
}
static int known_packet(const gh_effect_trans_packet*p){
 if(p->zbuf!=UINT64_C(0x13a0000f8)||!p->restores_scene_target||!p->texture_flush_after||p->restore_frame_mask||p->restore_zbuf!=UINT64_C(0x3a0000f8)||p->quad_count>25||!p->quad_count)return 0;
 if(p->kind==GH_EFFECT_PASS_CLEAR)return p->original_callee==0x2e9808&&p->prim==6&&p->quad_count==1&&!p->frame_mask&&!p->writes_tex0&&p->alpha==UINT64_C(0x8000000044)&&p->test==0x30000&&p->destination>=GH_EFFECT_SURFACE_3900&&p->destination<=GH_EFFECT_SURFACE_3B00;
 if(p->prim!=0x15c||!p->writes_tex0||!p->inherited_sampler)return 0;
 if(p->kind==GH_EFFECT_PASS_DOWNSAMPLE)return p->original_callee==0x2e8b38&&p->source==GH_EFFECT_SURFACE_SCENE_COLOR&&p->destination==GH_EFFECT_SURFACE_3900&&p->tex0==UINT64_C(0x2000000664020e00)&&p->alpha==UINT64_C(0x8000000048)&&p->test==0x3080d&&!p->frame_mask&&p->quad_count==1;
 if(p->kind==GH_EFFECT_PASS_GAUSSIAN)return p->original_callee==0x2e83d8&&p->alpha==UINT64_C(0x8000000068)&&p->test==0x30000&&!p->frame_mask&&p->quad_count==25&&((p->source==GH_EFFECT_SURFACE_3900&&p->destination==GH_EFFECT_SURFACE_3A00&&p->tex0==(UINT64_C(0x20000005dc008000)|0x3900u))||(p->source==GH_EFFECT_SURFACE_3A00&&p->destination==GH_EFFECT_SURFACE_3B00&&p->tex0==(UINT64_C(0x20000005dc008000)|0x3a00u)));
 if(p->kind==GH_EFFECT_PASS_COMPOSITE)return p->original_callee==0x2e8ee8&&p->source==GH_EFFECT_SURFACE_3B00&&p->destination==GH_EFFECT_SURFACE_SCENE_COLOR&&p->tex0==(UINT64_C(0x20000005dc008000)|0x3b00u)&&p->alpha==UINT64_C(0x8000000068)&&p->test==0x3000a&&p->frame_mask==0xff000000u&&p->quad_count==1;
 return 0;
}
static int alpha_pass(uint64_t t,unsigned a){if(!(t&1))return 1;unsigned r=(unsigned)(t>>4)&255;switch((t>>1)&7){case 0:return 0;case 1:return 1;case 2:return a<r;case 3:return a<=r;case 4:return a==r;case 5:return a>=r;case 6:return a>r;default:return a!=r;}}
static int select_color(unsigned selector,int s,int d){return selector==0?s:selector==1?d:0;}
/* The 25 taps from 2E83D8 have 1:1 UV slopes. At a texel center
 * both filters fetch exactly one texel. ALPHA=68 adds the truncated
 * modulated RGB with FIX=128 and overwrites alpha on every tap. */
static unsigned add_weighted(unsigned dst,unsigned src,unsigned weight){
 unsigned sum=dst+((src*weight)>>7);
 return sum<255?sum:255;
}
static int centered_gaussian(const rectangle *r,const gh_effect_post_context *c,
 const gh_effect_post_surface *src,const gh_effect_post_surface *dst,
 uint8_t *copy,gh_effect_post_receipt *receipt){
 const int64_t x=r->x0-c->xy_offset_x16,y=r->y0-c->xy_offset_y16;
 if(x<0||y<0||x%16||y%16||r->u0%16!=8||r->v0%16!=8||
    (r->x1-r->x0)%16||(r->y1-r->y0)%16)return 0;
 const unsigned left=(unsigned)(x/16),top=(unsigned)(y/16);
 const unsigned width=(unsigned)((r->x1-r->x0)/16),height=(unsigned)((r->y1-r->y0)/16);
 const unsigned u=(unsigned)(r->u0/16),v=(unsigned)(r->v0/16),weight=r->rgba&255;
 if(left+width>dst->width||top+height>dst->height||u+width>src->width||v+height>src->height)
  return 0;
 for(unsigned row=0;row<height;++row){
  const uint8_t *restrict in=src->rgba+(size_t)(v+row)*src->stride+u*4;
  uint8_t *restrict out=copy+((size_t)(top+row)*dst->width+left)*4;
  for(unsigned i=0;i<width*4;i+=4){
   for(unsigned k=0;k<3;++k)out[i+k]=(uint8_t)add_weighted(out[i+k],in[i+k],weight);
   out[i+3]=in[i+3];
  }
 }
 receipt->covered_fragments+=width*height;
 receipt->color_writes+=width*height;
 return 1;
}
/* The full 2E8EE8 composite starts at UV=(8,8) and expands 127x112
 * to 512x448. Precompute horizontal texels once. The two four-bit
 * filter stages truncate separately, including before modulation. */
static unsigned mix16(unsigned a,unsigned b,unsigned f){
 return (a*(16-f)+b*f)>>4;
}
static int composite_scene(const rectangle *r,const gh_effect_post_context *c,
 const gh_effect_post_surface *src,const gh_effect_post_surface *dst,
 int linear,uint8_t *copy,gh_effect_post_receipt *receipt){
 if(r->x0!=c->xy_offset_x16||r->y0!=c->xy_offset_y16||dst->width!=512||
    dst->height!=448||src->width<128||src->height<113)return 0;
 const unsigned weight=r->rgba&255;
 unsigned column[512],frac[512];
 for(unsigned x=0;x<512;++x){
  const unsigned u=(x*127*16)/512+(linear?0:8);
  column[x]=(u>>4)*4;frac[x]=u&15;
 }
 for(unsigned y=0;y<448;++y){
  const unsigned v=y*4+(linear?0:8),fy=v&15;
  const uint8_t *a=src->rgba+(v>>4)*src->stride;
  uint8_t *out=copy+512*4*y;
  if(linear){
   const uint8_t *b=a+src->stride;
   for(unsigned x=0;x<512;++x){
    for(unsigned k=0;k<3;++k){
     const unsigned at=column[x]+k;
     unsigned color=frac[x]?mix16(a[at],a[at+4],frac[x]):a[at];
     if(fy){
      unsigned lower=frac[x]?mix16(b[at],b[at+4],frac[x]):b[at];
      color=mix16(color,lower,fy);
     }
     out[4*x+k]=(uint8_t)add_weighted(out[4*x+k],color,weight);
    }
   }
  }else{
   for(unsigned x=0;x<512;++x)
    for(unsigned k=0;k<3;++k)
     out[4*x+k]=(uint8_t)add_weighted(out[4*x+k],a[column[x]+k],weight);
  }
 }
 receipt->covered_fragments+=512*448;
 receipt->color_writes+=512*448;
 return 1;
}
static int overlap(const gh_effect_post_surface*a,const gh_effect_post_surface*b){uintptr_t x=(uintptr_t)a->rgba,y=(uintptr_t)b->rgba;return x<=y?y-x<a->bytes:x-y<b->bytes;}
gh_effect_post_status gh_effect_postprocess_apply(const gh_effect_trans_packet*p,const gh_effect_post_sampler*state,
 gh_effect_post_context*c,gh_effect_post_receipt*out,uint32_t*f){
 uint32_t local=0;if(!f)f=&local;*f=0;
 if(!p||!c||!out)return GH_EFFECT_POST_ARGUMENT;
 *f=p->original_callee;
 if(!known_packet(p)||c->frame_psm||c->colclamp!=1||c->dthe||c->fba||c->visible_width!=512||c->visible_height!=448||c->xy_offset_x16>65535||c->xy_offset_y16>65535)return GH_EFFECT_POST_UNSUPPORTED;
 if((unsigned)p->destination>=4)return GH_EFFECT_POST_ARGUMENT;
 gh_effect_post_surface*dst=c->surfaces+p->destination;const gh_effect_post_surface*src=NULL;
 if(!surface_valid(dst))return GH_EFFECT_POST_BOUNDS;
 unsigned tw=0,th=0;if(p->kind!=GH_EFFECT_PASS_CLEAR){
  if((unsigned)p->source>=4)return GH_EFFECT_POST_ARGUMENT;src=c->surfaces+p->source;
  if(!surface_valid(src))return GH_EFFECT_POST_BOUNDS;
  if(overlap(src,dst))return GH_EFFECT_POST_UNSUPPORTED;
  int ignored;gh_effect_post_status e=sampler(state,&ignored);if(e)return e;
  tw=1u<<((p->tex0>>26)&15);th=1u<<((p->tex0>>30)&15);
 }
 rectangle rectangles[25];for(unsigned q=0;q<p->quad_count;q++){
  rectangle*r=rectangles+q;if(!rect(p->quads+q,p->kind==GH_EFFECT_PASS_CLEAR,r))return GH_EFFECT_POST_UNSUPPORTED;
  int64_t width=r->x1-r->x0,height=r->y1-r->y0;
  if(p->kind==GH_EFFECT_PASS_CLEAR){if(width!=128*16||height!=128*16||r->rgba)return GH_EFFECT_POST_UNSUPPORTED;}
  else{
   if((r->rgba>>24)!=128||((r->rgba>>8)&255)!=(r->rgba&255)||((r->rgba>>16)&255)!=(r->rgba&255))return GH_EFFECT_POST_UNSUPPORTED;
   if(p->kind==GH_EFFECT_PASS_DOWNSAMPLE){if(width!=127*16||height!=112*16||r->u0!=8||r->v0!=8||r->u1!=512*16+8||r->v1!=448*16+8||r->rgba!=0x80808080u)return GH_EFFECT_POST_UNSUPPORTED;}
   else if(p->kind==GH_EFFECT_PASS_COMPOSITE){if(width!=512*16||height!=448*16||r->u0!=8||r->v0!=8||r->u1!=127*16+8||r->v1!=112*16+8)return GH_EFFECT_POST_UNSUPPORTED;}
   else if(width>127*16||height>112*16||r->u0<8||r->v0<8||r->u1>127*16+8||r->v1>112*16+8||r->u1-r->u0!=width||r->v1-r->v0!=height)return GH_EFFECT_POST_UNSUPPORTED;
  }
 }
 size_t row_bytes=(size_t)dst->width*4,n=row_bytes*dst->height;uint8_t*copy=malloc(n);if(!copy)return GH_EFFECT_POST_MEMORY;
 for(unsigned y=0;y<dst->height;y++)memcpy(copy+(size_t)y*row_bytes,dst->rgba+(size_t)y*dst->stride,row_bytes);
 gh_effect_post_receipt receipt={.quads=p->quad_count,.destination=p->destination,.restores_scene_target=p->restores_scene_target,.texture_flush_after=p->texture_flush_after,.restore_frame_mask=p->restore_frame_mask,.restore_zbuf=p->restore_zbuf};
 gh_effect_post_status status=GH_EFFECT_POST_OK;
 for(unsigned q=0;q<p->quad_count;q++){
  const rectangle*r=rectangles+q;
  if(p->kind==GH_EFFECT_PASS_COMPOSITE&&composite_scene(r,c,src,dst,!!(state->tex1&32),copy,&receipt))continue;
  if(p->kind==GH_EFFECT_PASS_GAUSSIAN&&centered_gaussian(r,c,src,dst,copy,&receipt))continue;
  for(unsigned y=0;y<dst->height;y++)for(unsigned x=0;x<dst->width;x++){
   int64_t px=(int64_t)x*16+c->xy_offset_x16,py=(int64_t)y*16+c->xy_offset_y16;
   if(px<r->x0||px>=r->x1||py<r->y0||py>=r->y1)continue;
   receipt.covered_fragments++;uint8_t source[4];
   if(src){
    int64_t u=floor_div(r->u0*(r->x1-r->x0)+(r->u1-r->u0)*(px-r->x0),r->x1-r->x0);
    int64_t v=floor_div(r->v0*(r->y1-r->y0)+(r->v1-r->v0)*(py-r->y0),r->y1-r->y0);
    status=gh_effect_post_sample(src,tw,th,state,u,v,source);if(status)goto done;
    for(unsigned k=0;k<4;k++){unsigned value=(unsigned)source[k]*((r->rgba>>(k*8))&255)/128;source[k]=(uint8_t)(value>255?255:value);}
   }else for(unsigned k=0;k<4;k++)source[k]=(uint8_t)(r->rgba>>(k*8));
   if(!alpha_pass(p->test,source[3]))continue; /* actual packets useAFAIL_KEEP */
   uint8_t*pixel=copy+(size_t)y*row_bytes+(size_t)x*4,new_color[4];memcpy(new_color,source,4);
   if(p->prim&64){
    unsigned a=(unsigned)p->alpha&3,b=(unsigned)(p->alpha>>2)&3,cs=(unsigned)(p->alpha>>4)&3,d=(unsigned)(p->alpha>>6)&3;
    int factor=cs==0?source[3]:cs==1?pixel[3]:(int)(p->alpha>>32)&255;
    for(unsigned k=0;k<3;k++){
     int64_t difference=select_color(a,source[k],pixel[k])-select_color(b,source[k],pixel[k]);
     int64_t color=floor_div(difference*factor,128)+select_color(d,source[k],pixel[k]);
     new_color[k]=(uint8_t)(color<0?0:color>255?255:color);
    }
   }
   for(unsigned k=0;k<4;k++){unsigned mask=(p->frame_mask>>(k*8))&255;pixel[k]=(uint8_t)((new_color[k]&~mask)|(pixel[k]&mask));}
   receipt.color_writes++;
  }
 }
done:
 if(!status){for(unsigned y=0;y<dst->height;y++)memcpy(dst->rgba+(size_t)y*dst->stride,copy+(size_t)y*row_bytes,row_bytes);*out=receipt;*f=0;}
 free(copy);return status;
}

gh_effect_post_status gh_effect_postprocess_capture_scene(const gh_effect_trans_packet *p,
 const gh_effect_post_sampler *state,const gh_effect_post_surface *scene,
 gh_effect_post_surface *capture,uint32_t x_origin,uint32_t y_origin,
 const uint32_t wrapped_row[256],int *first_row_known)
{
 if(!p||!first_row_known||!surface_valid(scene)||!surface_valid(capture))return GH_EFFECT_POST_ARGUMENT;
 if(p->kind!=GH_EFFECT_PASS_SCENE_CAPTURE||p->original_callee!=0x2fa620||
    p->source!=GH_EFFECT_SURFACE_SCENE_COLOR||p->destination!=GH_EFFECT_SURFACE_3C00||
    p->quad_count!=8||p->prim!=0x116||p->test!=0x30000||
    p->tex0!=UINT64_C(0x2000000664020e00)||p->alpha!=UINT64_C(0x8000000044)||
    p->zbuf!=UINT64_C(0x13a0000f8)||p->frame_mask!=0xff000000u||
    !p->writes_tex0||p->writes_texa||p->writes_clamp||!p->inherited_sampler||!p->texture_flush_after||
    !p->restores_scene_target||p->restore_frame_mask||p->restore_zbuf!=0x3a0000f8||
    x_origin!=28672||y_origin!=29184||overlap(scene,capture))
  return GH_EFFECT_POST_UNSUPPORTED;
 if(scene->width!=512||scene->height!=448||capture->width!=256||capture->height!=224)
  return GH_EFFECT_POST_BOUNDS;
 for(unsigned strip=0;strip<8;strip++){
  const gh_effect_trans_quad *quad=p->quads+strip;
  if(quad->vertex_count!=2)return GH_EFFECT_POST_UNSUPPORTED;
  for(unsigned end=0;end<2;end++){
   const gh_effect_trans_vertex *vertex=quad->vertices+end;
   if(vertex->x12_4!=(int32_t)(x_origin+(strip+end)*512)||
      vertex->y12_4!=(int32_t)(y_origin+end*3584)||
      vertex->u12_4!=(strip+end)*1024+8||vertex->v12_4!=end*7168+4||
      vertex->rgba!=0x80808080u||vertex->z!=0xffffu||vertex->q!=1)
    return GH_EFFECT_POST_UNSUPPORTED;
  }
 }
 int linear;
 gh_effect_post_status status=sampler(state,&linear);
 if(status)return status;
 uint8_t boundary[4];
 unsigned first_y=linear?1u:0u;
 status=gh_effect_post_sample(scene,512,512,state,8,first_y*32+4,boundary);
 if(status)return status;
 status=gh_effect_post_sample(scene,512,512,state,255*32+8,223*32+4,boundary);
 if(status)return status;
 if(linear&&wrapped_row){
  // U=x*32+8 selects one column; V=4 interpolates wrapped row511 and row0.
  for(unsigned x=0;x<256;++x){
   const uint8_t *current=scene->rgba+x*8;
   uint8_t *target=capture->rgba+x*4;
   for(unsigned channel=0;channel<3;++channel){
    const unsigned wrapped=(wrapped_row[x]>>(channel*8))&255u;
    target[channel]=(uint8_t)((wrapped+3u*current[channel])/4u);
   }
  }
 }
 /* The 512x448 source covers a 256x224 rectangle. Both UV
  * increments are two pixels, with the original half/quarter offsets. */
 for(unsigned y=first_y;y<capture->height;y++){
  for(unsigned x=0;x<256;x++){
   uint8_t rgba[4];
   status=gh_effect_post_sample(scene,512,512,state,x*32+8,y*32+4,rgba);
   if(status)return status;
   memcpy(capture->rgba+(size_t)y*capture->stride+x*4,rgba,3);
  }
 }
 *first_row_known=!first_y||wrapped_row!=NULL;
 return GH_EFFECT_POST_OK;
}


typedef struct {int32_t x,y;float t,alpha;} warp_sample_vertex;
static int64_t warp_edge(warp_sample_vertex a,warp_sample_vertex b,int32_t x,int32_t y){
 return (int64_t)(b.x-a.x)*(y-a.y)-(int64_t)(b.y-a.y)*(x-a.x);
}
static int warp_inclusive(warp_sample_vertex a,warp_sample_vertex b){
 return b.y<a.y||(b.y==a.y&&b.x>a.x);
}
static float warp_interpolate(float a,float b,float c,float wb,float wc){
 volatile float x=(b-a)*wb,y=(c-a)*wc,value=a+x;
 value=value+y;
 return value;
}
static gh_effect_post_status warp_known(const gh_effect_trans_packet*p,const gh_effect_post_sampler*state,
 unsigned width,unsigned height,unsigned ox,unsigned oy,int first_known,int tail_known){
 if(!p||!width||!height||width>2048||height>2048||ox>65535||oy>65535||
    (first_known!=0&&first_known!=1)||(tail_known!=0&&tail_known!=1))
    return GH_EFFECT_POST_ARGUMENT;
 const int display=p->source==GH_EFFECT_SURFACE_DISPLAY_BASE0;
 if(p->kind!=GH_EFFECT_PASS_SCENE_WARP||p->quad_count!=1||
    p->quads[0].vertex_count!=6||p->prim!=0x5d||p->test!=0x5000c||
    !p->writes_texa||p->texa!=0x80||
    (display?(p->original_callee!=0x2e9d48||p->tex0!=UINT64_C(0x2000000664120000)):
      ((p->original_callee!=0x2f02b8&&p->original_callee!=0x2e9d48)||
       p->source!=GH_EFFECT_SURFACE_3C00||p->tex0!=UINT64_C(0x2000000620113c00))))
    return GH_EFFECT_POST_UNSUPPORTED;
 int linear;
 gh_effect_post_status status=sampler(state,&linear);
 if(status)return status;
 warp_sample_vertex vertices[6];
 const unsigned texture_rows=display?512:256;
 const unsigned first_row=display||first_known?0:1;
 const unsigned available_rows=tail_known?texture_rows:(display?448:224);
 int safely_inside=1,all_alpha_zero=1;
 for(unsigned i=0;i<6;i++){
    const gh_effect_trans_vertex*v=p->quads[0].vertices+i;
    float normalized_s=v->s,normalized_t=v->t;
    if(!display&&p->original_callee==0x2f02b8){
       if(!gh_native_capture_warp_stq(v->s,v->t,v->q,p->quads[0].vertices[0].q,&normalized_s,&normalized_t))return GH_EFFECT_POST_UNSUPPORTED;
    }else if(v->q!=1||!isfinite(v->t)||fabsf(v->t)>16.0f)return GH_EFFECT_POST_UNSUPPORTED;
    if(normalized_t<(float)(first_row+1)/texture_rows||normalized_t>(float)(available_rows-1)/texture_rows)safely_inside=0;
    if(v->rgba>>24)all_alpha_zero=0;
    vertices[i]=(warp_sample_vertex){(int32_t)((uint32_t)v->x12_4&65535u)-(int32_t)ox,
       (int32_t)((uint32_t)v->y12_4&65535u)-(int32_t)oy,normalized_t,(float)(v->rgba>>24)};
 }
 if(available_rows-first_row==texture_rows||safely_inside)return GH_EFFECT_POST_OK;
 const int zero_alpha_inert=p->alpha==UINT64_C(0x8000000044)&&p->frame_mask==0xff000000u&&
    (p->zbuf>>32)==1;
 if(zero_alpha_inert&&all_alpha_zero)return GH_EFFECT_POST_OK;
 for(unsigned triangle=0;triangle<4;triangle++){
    warp_sample_vertex a=vertices[0],b=vertices[triangle+1],c=vertices[triangle+2];
    int64_t area=warp_edge(a,b,c.x,c.y);
    if(!area)continue;
    if(area<0){warp_sample_vertex temp=b;b=c;c=temp;area=-area;}
    int32_t minx=a.x,maxx=a.x,miny=a.y,maxy=a.y;
    const warp_sample_vertex points[]={b,c};
    for(unsigned k=0;k<2;k++){
       if(points[k].x<minx)minx=points[k].x;
       if(points[k].x>maxx)maxx=points[k].x;
       if(points[k].y<miny)miny=points[k].y;
       if(points[k].y>maxy)maxy=points[k].y;
    }
    int32_t left=(int32_t)-floor_div(-minx,16),top=(int32_t)-floor_div(-miny,16);
    int32_t right=(int32_t)floor_div(maxx,16),bottom=(int32_t)floor_div(maxy,16);
    if(left<0)left=0;
    if(top<0)top=0;
    if(right>=(int32_t)width)right=(int32_t)width-1;
    if(bottom>=(int32_t)height)bottom=(int32_t)height-1;
    for(int32_t y=top;y<=bottom;y++)for(int32_t x=left;x<=right;x++){
       int64_t e0=warp_edge(b,c,x*16,y*16),e1=warp_edge(c,a,x*16,y*16),e2=warp_edge(a,b,x*16,y*16);
       if(e0<0||e1<0||e2<0||(!e0&&!warp_inclusive(b,c))||
          (!e1&&!warp_inclusive(c,a))||(!e2&&!warp_inclusive(a,b)))continue;
       volatile float wb=(float)e1/(float)area,wc=(float)e2/(float)area;
       if(zero_alpha_inert&&(int32_t)warp_interpolate(a.alpha,b.alpha,c.alpha,wb,wc)==0)continue;
       float t=warp_interpolate(a.t,b.t,c.t,wb,wc);
       volatile float scaled=t*(float)texture_rows;
       volatile float fixed=scaled*65536.0f;
       int64_t v=(int32_t)fixed;
       if(linear)v-=32768;
       unsigned mask=texture_rows-1;
       unsigned row=(unsigned)floor_div(v,65536)&mask;
       if(row<first_row||row>=available_rows)return GH_EFFECT_POST_BOUNDS;
       if(linear&&(floor_div(v,4096)&15)){
          unsigned next=(row+1)&mask;
          if(next<first_row||next>=available_rows)return GH_EFFECT_POST_BOUNDS;
       }
    }
 }
 return GH_EFFECT_POST_OK;
}

gh_effect_post_status gh_effect_postprocess_warp_source_known(const gh_effect_trans_packet*p,
 const gh_effect_post_sampler*state,uint32_t width,uint32_t height,uint32_t ox,uint32_t oy,
 int first_known,int tail_known){
 fenv_t env;
 if(feholdexcept(&env))return GH_EFFECT_POST_UNSUPPORTED;
 if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_EFFECT_POST_UNSUPPORTED;}
 gh_effect_post_status status=warp_known(p,state,width,height,ox,oy,first_known,tail_known);
 return fesetenv(&env)?GH_EFFECT_POST_UNSUPPORTED:status;
}
