#include "game_effects_trans.h"
#include "game_effect_em6a.h"
#include "game_effect_r704_attack.h"
#include "game_effect_event_ev14.h"
#include "game_esp_trail_draw.h"
#include "game_esp08_strip.h"
#include "../assets/static_mesh_vu_numeric.h"
#include "game_esp14.h"
#include "game_esp03.h"
#include "game_effect_node.h"
#include "game_actor_matrix.h"
#include "id_layout_rotation.h"
#include "game_scene_at_geometry.h"
#include "game_ray_query.h"
#include <string.h>
#include <math.h>
#include <fenv.h>
static uint32_t word(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static float number(const void*p){float n;memcpy(&n,p,4);return n;}
static float multiply(float a,float b){volatile float n=a*b;return n;}
static gh_effect_status fail(gh_game_effects_trans*s,uint32_t f,gh_effect_status e){s->frontier=f;return e;}
static int same(const gh_effects_trans_bindings*a,const gh_effects_trans_bindings*b){return a->storage.effects==b->storage.effects&&a->storage.esp==b->storage.esp&&a->storage.emitters==b->storage.emitters&&a->storage.esp_bytes==b->storage.esp_bytes&&a->storage.emitter_bytes==b->storage.emitter_bytes&&a->work==b->work&&a->globals==b->globals&&a->display==b->display&&a->policy==b->policy&&a->cvt_policy==b->cvt_policy&&a->model_effect==b->model_effect&&(a->scene_tables==b->scene_tables||(!a->scene_tables&&b->scene_tables))&&(a->camera==b->camera||(!a->camera&&b->camera))&&(a->init==b->init||(!a->init&&b->init))&&(a->textures==b->textures||(!a->textures&&b->textures))&&((a->emit==b->emit&&a->context==b->context)||(!a->emit&&b->emit));}
static int cvt_byte(float x,uint8_t*out){if(!isfinite(x)||x < -2147483648.0f||x>=2147483648.0f)return 0;*out=(uint8_t)(int32_t)x;return 1;}
static void vertex(gh_effect_trans_vertex*v,int x,int y,unsigned u,unsigned t,uint32_t rgba,uint32_t z){*v=(gh_effect_trans_vertex){.x12_4=x,.y12_4=y,.z=z,.u12_4=(uint16_t)u,.v12_4=(uint16_t)t,.rgba=rgba,.q=1};}
static void quad(gh_effect_trans_quad*q,int x0,int y0,int x1,int y1,unsigned u0,unsigned v0,unsigned u1,unsigned v1,uint32_t rgba){q->vertex_count=4;vertex(q->vertices,x0,y0,u0,v0,rgba,0);vertex(q->vertices+1,x1,y0,u1,v0,rgba,0);vertex(q->vertices+2,x0,y1,u0,v1,rgba,0);vertex(q->vertices+3,x1,y1,u1,v1,rgba,0);}
static gh_effect_status packet_type6(gh_game_effects_trans*s,const gh_effect_esp_view*v){
 const gh_display_state*d=s->b.display;if(!d||!d->initialized)return fail(s,0x2e9808,GH_EFFECT_ARGUMENT);int width=d->screen_width,height=d->screen_lines;if(width<=0||height<=0||width>2048||height>2048)return fail(s,0x2e9808,GH_EFFECT_UNSUPPORTED);if(s->b.policy!=GH_STATIC_BINARY32_REFERENCE)return fail(s,0x2e8318,GH_EFFECT_UNSUPPORTED);
 unsigned stage=s->call_stage;gh_effect_trans_packet p={0};p.order=(gh_ui_order_group){.bank=4,.depth=12,.identity=((uint64_t)v->serial<<32)|((uint64_t)s->esp_index<<8)|stage};p.slot=s->esp_index;p.serial=v->serial;p.inherited_sampler=1;p.restores_scene_target=1;p.texture_flush_after=1;p.restore_zbuf=UINT64_C(0x3a0000f8);p.zbuf=UINT64_C(0x13a0000f8);p.test=0x30000;p.alpha=UINT64_C(0x8000000044);p.prim=0x15c;p.quad_count=1;int x=(2048-width/2)*16,y=(2048-height/2)*16;
 if(stage<3){p.original_callee=0x2e9808;p.kind=GH_EFFECT_PASS_CLEAR;p.destination=stage==0?GH_EFFECT_SURFACE_3B00:stage==1?GH_EFFECT_SURFACE_3A00:GH_EFFECT_SURFACE_3900;p.prim=6;p.quads[0].vertex_count=2;vertex(p.quads[0].vertices,x,y,0,0,0,0xffff);vertex(p.quads[0].vertices+1,x+128*16,y+128*16,0,0,0,0xffff);}
 else if(stage==3){p.original_callee=0x2e8b38;p.order.depth=11;p.kind=GH_EFFECT_PASS_DOWNSAMPLE;p.source=GH_EFFECT_SURFACE_SCENE_COLOR;p.destination=GH_EFFECT_SURFACE_3900;p.writes_tex0=1;p.tex0=UINT64_C(0x2000000664020e00);p.alpha=UINT64_C(0x8000000048);p.test=0x3080d;quad(p.quads,x,y,x+127*16,y+112*16,8,8,(unsigned)width*16+8,(unsigned)height*16+8,0x80808080u);}
 else if(stage==4||stage==5){p.original_callee=0x2e83d8;p.order.depth=10;p.kind=GH_EFFECT_PASS_GAUSSIAN;p.writes_tex0=1;p.alpha=UINT64_C(0x8000000068);p.quad_count=25;int horizontal=stage==5;p.source=horizontal?GH_EFFECT_SURFACE_3900:GH_EFFECT_SURFACE_3A00;p.destination=horizontal?GH_EFFECT_SURFACE_3A00:GH_EFFECT_SURFACE_3B00;p.tex0=UINT64_C(0x20000005dc008000)|(horizontal?0x3900u:0x3a00u);if(s->b.cvt_policy!=GH_FRAME_CHOP_REFERENCE)return fail(s,0x2e8600,GH_EFFECT_UNSUPPORTED);for(unsigned i=0;i<25;i++){int32_t offset;memcpy(&offset,s->b.globals->gaussian_offsets_61b540+i,4);int limit=horizontal?127:112;if(offset<=-limit||offset>=limit)return fail(s,0x2e83d8,GH_EFFECT_UNSUPPORTED);uint8_t weight;if(!cvt_byte(multiply(number(s->b.globals->gaussian_weights_61b5c0+i),256),&weight))return fail(s,0x2e8600,GH_EFFECT_UNSUPPORTED);uint32_t rgba=(uint32_t)weight*0x10101u|0x80000000u;int dest_begin=offset<0?0:offset,dest_end=offset<0?limit+offset:limit;unsigned source_begin=(unsigned)(offset<0?-offset:0)*16+8,source_end=(unsigned)(offset<0?limit:limit-offset)*16+8;if(horizontal)quad(p.quads+i,x+dest_begin*16,y,x+dest_end*16,y+112*16,source_begin,8,source_end,112*16+8,rgba);else quad(p.quads+i,x,y+dest_begin*16,x+127*16,y+dest_end*16,8,source_begin,127*16+8,source_end,rgba);}}
 else if(stage==6){p.original_callee=0x2e8ee8;p.order.depth=9;p.kind=GH_EFFECT_PASS_COMPOSITE;p.source=GH_EFFECT_SURFACE_3B00;p.destination=GH_EFFECT_SURFACE_SCENE_COLOR;p.frame_mask=0xff000000u;p.writes_tex0=1;p.tex0=UINT64_C(0x20000005dc008000)|0x3b00u;p.alpha=UINT64_C(0x8000000068);p.test=0x3000a;if(word(v->payload+0x2b0))return fail(s,0x2e8ee8,GH_EFFECT_UNSUPPORTED);if(s->b.cvt_policy!=GH_FRAME_CHOP_REFERENCE)return fail(s,0x2e8ee8,GH_EFFECT_UNSUPPORTED);uint8_t colour;if(!cvt_byte(multiply(number(v->payload+0x194),128),&colour))return fail(s,0x2e8ee8,GH_EFFECT_UNSUPPORTED);uint32_t rgba=(uint32_t)colour*0x10101u|0x80000000u;quad(p.quads,x,y,x+width*16,y+height*16,8,8,127*16+8,112*16+8,rgba);}
 else return fail(s,0x2e8318,GH_EFFECT_ARGUMENT);s->packet=p;s->pending=1;return GH_EFFECT_OK;
}
static float add(float a,float b){volatile float n=a+b;return n;}
static float divide(float a,float b){volatile float n=a/b;return n;}
static unsigned half(const uint8_t*p){return p[0]|(unsigned)p[1]<<8;}
/* 2FE8A0 projects the original screen-space sprite with Q=1. */
static gh_effect_status project_screen_sprite(gh_game_effects_trans*s,const gh_effect_esp_view*v){
 const gh_display_state*d=s->b.display;
 if(!d||!d->initialized)return fail(s,0x2fe8a0,GH_EFFECT_ARGUMENT);
 if(d->screen_width<=0||d->screen_width>2048||d->screen_lines<=0||d->screen_lines>2048||
    d->gs_y_origin<0||d->gs_y_origin>2048||s->b.cvt_policy!=GH_FRAME_CHOP_REFERENCE||
    v->parent_emitter!=-1)return fail(s,0x2fe8a0,GH_EFFECT_UNSUPPORTED);
 float matrix[16];
 uint32_t pc=0;
 gh_effect_status status=gh_effect_node_world_matrix_native(s->b.storage.effects,0,s->esp_index,
    v->serial,matrix,s->b.policy,&pc);
 if(status)return fail(s,pc?pc:0x2b6328,status);
 const uint8_t*p=v->payload;
 float aspect=number(p+0x210),ax=number(p+0x214),ay=number(p+0x218);
 float left=multiply(-ax,aspect),right=multiply(add(1,-ax),aspect),top=-ay,bottom=add(1,-ay);
 const float points[4][3]={{left,top,0},{right,top,0},{left,bottom,0},{right,bottom,0}};
 int32_t x0=(2048-d->screen_width/2)*16,y0=d->gs_y_origin*16;
 int32_t x1=x0+d->screen_width*16,y1=y0+d->screen_lines*16;
 unsigned outside[4]={0};
 gh_effect_sprite_projection result={.original_depth=1};
 for(unsigned i=0;i<4;++i)s->b.globals->sprite_uv_q_61b7a8[i]=1.0f;
 for(unsigned i=0;i<4;i++){
    float out[4];
    if(gh_scene_at_apply_world_001508d8(matrix,points[i],out))return fail(s,0x30a2b0,GH_EFFECT_UNSUPPORTED);
    float x=multiply(out[0],16),y=multiply(out[1],16);
    if(!isfinite(x)||!isfinite(y)||x<-65536.0f||x>=65536.0f||y<-65536.0f||y>=65536.0f)
       return fail(s,0x2fe9c0,GH_EFFECT_UNSUPPORTED);
    int32_t gx=(int32_t)x+x0,gy=(int32_t)y+y0;
    if(gx<0xa0||gx>0xff60||gy<0xa0||gy>0xff60){s->sprite=result;return GH_EFFECT_OK;}
    result.xyz_fixed4[i][0]=gx;
    result.xyz_fixed4[i][1]=gy;
    result.xyz_fixed4[i][2]=0xfff00;
    result.q[i]=1;
    outside[0]+=gx<x0;
    outside[1]+=gx>x1;
    outside[2]+=gy<y0;
    outside[3]+=gy>y1;
 }
 result.visible=outside[0]!=4&&outside[1]!=4&&outside[2]!=4&&outside[3]!=4;
 s->sprite=result;
 return GH_EFFECT_OK;
}
static gh_effect_status packet_sprite(gh_game_effects_trans*s,const gh_effect_esp_view*v){
 const uint8_t*p=v->payload;uint32_t flags=word(p+0x11c);
 if(v->type==2&&!gh_effect_attack_esp_is_bound(s->b.storage.effects,v)&&
    !gh_effect_event_esp02_is_bound(s->b.storage.effects,v))return fail(s,0x2e28d0,GH_EFFECT_UNSUPPORTED);
 if(v->type==0x16&&!gh_effect_esp_type16_copies(s->b.storage.effects,v))return fail(s,0x2f34b0,GH_EFFECT_UNSUPPORTED);
 const int gradient=v->type==1;
 const int grenade_gradient=gradient&&word(p+0x23a)==0x00060058u;
 if(grenade_gradient&&(v->actor||v->selector||word(v->record.bytes+4)!=0x00c00000u))
  return fail(s,0x2e1730,GH_EFFECT_UNSUPPORTED);
 const uint32_t vtable=gradient?0x44e090u:v->type==0x15?0x44ef08u:v->type==0x16?0x44efa0u:v->type==0x1a?0x44f270u:v->type==0x26?0x44f880u:v->type==2?0x44e238u:0x44fad0u;
 if(word(p+0xf0)!=vtable)return fail(s,0x2feb18,GH_EFFECT_UNSUPPORTED);
 if(!s->call_stage){
  const uint32_t actor_flags=v->retired_actor.valid?v->retired_actor.flags:
      v->actor?word(v->actor->bytes+0x250):0;
  if((actor_flags&2u)&&!(flags&0x80u)){
   s->call_stage=3;return GH_EFFECT_OK;
  }
  if(grenade_gradient?(flags&0x800000u)!=0:!gradient&&v->type!=0x16&&number(p+0x194)<0.001f){s->call_stage=3;return GH_EFFECT_OK;}if(!v->target120_known_null||word(p+0x120))return fail(s,v->type==0x16?0x2f3524:0x2fec38,GH_EFFECT_UNSUPPORTED);gh_effect_status status;
 if(!(flags&0x1000000u)){if(v->type&&v->type!=0x16&&(!gradient||grenade_gradient))return fail(s,0x2fe8a0,GH_EFFECT_UNSUPPORTED);status=project_screen_sprite(s,v);if(status)return status;}
 else {gh_effect_sprite_camera camera={s->b.camera,s->b.init,s->b.display,s->b.policy,s->b.cvt_policy};uint32_t f=0;
  status=gh_effect_sprite_project_track_uv_002fe0d8(s->b.storage.effects,s->esp_index,v->serial,
    &camera,&s->sprite,s->b.globals->sprite_uv_q_61b7a8,&f);if(status)return fail(s,f,status);}
 if(!s->sprite.visible){s->call_stage=3;return GH_EFFECT_OK;}int depth=s->sprite.original_depth;unsigned near=p[0x24a],fade=p[0x24b],far=half(p+0x276);float factor=1;if(near){if(depth<(int)(near*2)){s->call_stage=3;return GH_EFFECT_OK;}if(depth<(int)((near+fade)*2)){if(!fade)return fail(s,0x2fee20,GH_EFFECT_UNSUPPORTED);factor=divide((float)(depth-(int)(near*2)),(float)(fade*2));}}if(far){if((int)(far*2)<depth){s->call_stage=3;return GH_EFFECT_OK;}if((int)((int)far-(int)fade)*2<depth){if(!fade)return fail(s,0x2fee70,GH_EFFECT_UNSUPPORTED);factor=divide(fabsf((float)(depth-(int)(far*2))),(float)(fade*2));}}if(p[0x24c]){if(p[0x24d]>p[0x24c])return fail(s,0x2feea0,GH_EFFECT_UNSUPPORTED);factor=multiply(factor,divide((float)(p[0x24c]-p[0x24d]),(float)p[0x24c]));}if(!isfinite(factor))return fail(s,0x2fec38,GH_EFFECT_UNSUPPORTED);s->sprite_fade=factor;s->call_stage=1;}
 if(s->call_stage==1){unsigned mode=(int8_t)p[0x101]<3?1:2;uint32_t f=0;gh_effect_status status=gh_effect_sprite_material_00151398(s->b.textures,v->texture,mode,&s->sprite_material,&f);if(status)return fail(s,f,status);s->call_stage=2;}
 if(s->call_stage==2&&!s->pending){const gh_stage_material*m=s->sprite_material;unsigned columns=p[0x245],rows=p[0x246];if(!columns||!rows||!m||!m->width||!m->height)return fail(s,0x2fef78,GH_EFFECT_UNSUPPORTED);float du=divide((float)(m->width/columns),(float)m->width),dv=divide((float)(m->height/rows),(float)m->height);int frame=(int8_t)p[0x244];float u=multiply((float)(frame%(int)columns),du),t=multiply((float)(frame/(int)columns),dv);if(flags&0x10000000u){u=add(u,du);du=-du;}if(flags&0x8000000u){t=add(t,dv);dv=-dv;}if(s->b.cvt_policy!=GH_FRAME_CHOP_REFERENCE)return fail(s,0x2ff1f0,GH_EFFECT_UNSUPPORTED);uint32_t rgba=0;for(unsigned j=0;j<4;j++){float colour=multiply(number(p+0x188+j*4),128);if(!isfinite(colour))return fail(s,0x2ff1f0,GH_EFFECT_UNSUPPORTED);if(colour<0)colour=0;if(colour>255)colour=255;if(j==3){
  if(v->actor||v->retired_actor.valid){uint32_t frontier=0;gh_effect_status status=gh_effect_actor_sprite_alpha_002fec38(s->b.storage.effects,v,
     colour,s->sprite_fade,&colour,&frontier);if(status)return fail(s,frontier?frontier:0x2fec38,status);}
  else colour=multiply(colour,s->sprite_fade);
 }uint8_t value;if(!cvt_byte(colour,&value))return fail(s,0x2ff1f0,GH_EFFECT_UNSUPPORTED);rgba|=(uint32_t)value<<(j*8);}
 uint32_t vertex_rgba[4]={rgba,rgba,rgba,rgba};
 if(gradient){
  /* 2E2028 scales each packed RGB by the corresponding authored vertex weight. */
  for(unsigned vertex=0;vertex<4;++vertex){
   const float weight=number(p+0x2b0+4*vertex);
   const unsigned channels=word(p+0x2c0)?4:3;
   vertex_rgba[vertex]=channels==3?rgba&0xff000000u:0;
   for(unsigned channel=0;channel<channels;++channel){
    uint8_t shade;
    if(!cvt_byte(multiply((float)((rgba>>(8*channel))&255u),weight),&shade))
     return fail(s,0x2e2028,GH_EFFECT_UNSUPPORTED);
    vertex_rgba[vertex]|=(uint32_t)shade<<(8*channel);
   }
  }
 }
 gh_effect_trans_packet packet={0};packet.original_callee=gradient?0x2e1a08:v->type==0x16?0x2f34b0:0x2fec38;packet.slot=s->esp_index;packet.serial=v->serial;packet.kind=GH_EFFECT_PASS_SPRITE;packet.source=GH_EFFECT_SURFACE_MATERIAL;packet.destination=GH_EFFECT_SURFACE_SCENE_COLOR;packet.prim=gradient&&!grenade_gradient?0x5c:0x54;packet.writes_tex0=1;packet.tex0=m->source_tex0;packet.inherited_sampler=1;packet.writes_clamp=1;packet.clamp=0;packet.material=m;packet.frame_mask=(word(v->record.bytes+4)&0x1000u)?0:0xff000000u;int cls=(int8_t)p[0x101];packet.test=((flags&0x1000u)||(cls==4&&v->type!=0x16)?0x30000u:0x50000u)|0xdu;packet.zbuf=UINT64_C(0x3a0000f8)|((flags&0x80000u)?0:UINT64_C(1)<<32);static const uint64_t alpha[]={0x8000000044,0x8000000048,0x80000000a1,0x8000000041,0x8000000049,0x8000000068,0x8000000009,0x8000000046,0x80000000a4,0x8000000042,0x8000000006};if(p[0x247]>10)return fail(s,0x2d9f68,GH_EFFECT_UNSUPPORTED);packet.alpha=alpha[p[0x247]];packet.restores_scene_target=1;packet.restore_zbuf=0x3a0000f8;packet.quad_count=1;packet.quads[0].vertex_count=4;const float uv[4][2]={{u,t},{add(u,du),t},{u,add(t,dv)},{add(u,du),add(t,dv)}};for(unsigned k=0;k<4;k++){gh_effect_trans_vertex*out=packet.quads[0].vertices+k;out->x12_4=s->sprite.xyz_fixed4[k][0];out->y12_4=s->sprite.xyz_fixed4[k][1];/* 2FF54C: LW, DSRA 4, DSLL 32. Keep the entire upper word of XYZ2. */
 const uint32_t fixed_z=(uint32_t)s->sprite.xyz_fixed4[k][2];
 out->z=fixed_z>>4;
 if(packet.original_callee==0x2fec38&&(fixed_z&0x80000000u))out->z|=0xf0000000u;
 out->rgba=vertex_rgba[k];out->q=s->sprite.q[k];out->s=multiply(uv[k][0],out->q);out->t=multiply(uv[k][1],out->q);}
 uint32_t bank=2;int depth=s->sprite.original_depth;if(!(flags&0x1000000u)){bank=4;switch(cls){case -2:depth=12;break;case -1:depth=11;break;case 0:depth=10;break;case 1:depth=9;break;case 2:depth=8;break;case 3:bank=6;depth=7;break;case 4:bank=6;depth=3;break;default:return fail(s,0x2ff748,GH_EFFECT_UNSUPPORTED);}}else {if(depth>1020)depth=1020;if(depth<0)depth=0;}if(flags&0x2000u){bank=3;depth=flags&0x4000u?1:2;}else if(flags&0x4000u){bank=3;depth=5;}if(cls>2){if(cls==3){bank=6;depth=7;}else if(cls==4){bank=6;depth=3;}}if(depth==0)return fail(s,0x14ff00,GH_EFFECT_UNSUPPORTED);packet.order=(gh_ui_order_group){.bank=bank,.depth=(uint32_t)depth,.identity=((uint64_t)v->serial<<32)|((uint64_t)s->esp_index<<8)|s->sprite_instance};s->packet=packet;s->pending=1;}
 return GH_EFFECT_OK;
}
/* Original2F9E80: foot world position, segmented ground ray, temporary alpha,
 * then the existing2FEB18 sprite path. No new renderer or material domain. */
static gh_effect_status shadow_002f9e80(gh_game_effects_trans *s,const gh_effect_esp_view *v)
{
 if(!s->shadow_prepared){
  float position[3];uint32_t pc=0;
  gh_effect_status e=gh_effect_create_esp26_draw_source_002f9e80(s->b.storage.effects,s->esp_index,v->serial,position,&pc);
  if(e)return fail(s,pc?pc:0x2f9e80,e);
  if(!s->b.scene_tables)return fail(s,0x131e10,GH_EFFECT_ARGUMENT);
  float hit_position[4]={0,0,0,1};
  gh_scene_ray_request ray={.mask=2,.segmented=1,.hit_position=hit_position};
  memcpy(ray.from,position,12);memcpy(ray.to,position,12);ray.from[3]=ray.to[3]=1;
  ray.from[1]=add(ray.from[1],1);
  ray.to[1]=add(ray.to[1],-add(number(v->payload+0x2b0),1));
  int hit=0;
  gh_scene_ray_status traced=gh_scene_ray_query_00131e10(s->b.scene_tables,&ray,&hit,&pc);
  if(traced)return fail(s,pc?pc:0x131e10,GH_EFFECT_UNSUPPORTED);
  if(hit==1)hit_position[1]=add(hit_position[1],number(v->record.bytes+0x140));
  e=gh_effect_node_set_position_native(s->b.storage.effects,0,s->esp_index,v->serial,hit_position,&pc);
  if(e)return fail(s,pc?pc:0x2b6288,e);
  float height=add(position[1],-hit_position[1]),near=number(v->payload+0x2b8);
  s->shadow_factor=height<near?0.9f:add(1,-divide(add(height,-near),number(v->payload+0x2bc)));
  if(!isfinite(s->shadow_factor))return fail(s,0x2f9fd8,GH_EFFECT_UNSUPPORTED);
  s->shadow_alpha=number(v->payload+0x194);s->shadow_prepared=1;
 }
 if(!s->pending){
  const float current=number(v->payload+0x194),scaled=multiply(s->shadow_alpha,s->shadow_factor);
  memcpy(v->payload+0x194,&scaled,4);
  gh_effect_status e=packet_sprite(s,v);
  memcpy(v->payload+0x194,&current,4);
  if(e)return e;
 }
 if(s->pending){
  if(!s->b.emit)return fail(s,0x2f9e80,GH_EFFECT_UNSUPPORTED);
  gh_effect_status e=s->b.emit(s->b.context,&s->packet);
  if(e)return fail(s,0x2f9e80,e);
  s->pending=0;s->enqueued++;
 }
 s->shadow_prepared=0;s->serial=s->call_stage=0;s->sprite_material=NULL;return GH_EFFECT_OK;
}

/* Original 2F2A00, mode0. Each copy rotates the live displacement from the
 * initial local position and adds its own deterministic vertical variation. */
static gh_effect_status draw_sprite_copies_002f2a00(gh_game_effects_trans *s,const gh_effect_esp_view *v)
{
 uint8_t *p=v->payload;
 const unsigned count=gh_effect_esp_type15_copies(s->b.storage.effects,v);
 if (word(p + 0x2b0) == 1) {
   /*Original2F2DF8..2F2F64: local position minus EST148, then
   *advance2*EST148/count before each sprite. No random draw occurs. */
   if (!count || count != word(v->record.bytes + 0x18c) || word(p + 0xf0) != 0x44ef08u || word(p + 0x2b4) ||
       word(p + 0x2b8) != count || p[0x2d0] ||
       (!gh_effect_r704_native_esp_is_bound(s->b.storage.effects, v) &&
        !gh_effect_r704_37e_copies15_is_bound(s->b.storage.effects, v) &&
        !gh_effect_r301_em70_projectile_copies15_is_bound(s->b.storage.effects,v)))
     return fail(s, 0x2f2df8, GH_EFFECT_UNSUPPORTED);
   float original[3], point[3], step[3];
   memcpy(original, p + 0x40, 12);
   const float inverse = divide(1.0f, (float)count);
   for (unsigned axis = 0; axis < 3; axis++) {
     const float extent = number(p + 0x2e0 + axis * 4);
     point[axis] = add(original[axis], -extent);
     step[axis] = multiply(multiply(extent, 2.0f), inverse);
     if (!isfinite(point[axis]) || !isfinite(step[axis]))
       return fail(s, 0x2f2df8, GH_EFFECT_UNSUPPORTED);
   }
   for (unsigned i = 0; i < count; i++) {
     for (unsigned axis = 0; axis < 3; axis++)
       point[axis] = add(point[axis], step[axis]);
     if (i < s->sprite_instance)
       continue;
     if (!s->pending) {
       uint32_t pc = 0;
       gh_effect_status status =
           gh_effect_node_set_position_native(s->b.storage.effects, 0, s->esp_index, v->serial, point, &pc);
       if (status)
         return fail(s, pc ? pc : 0x2b6288, status);
       status = packet_sprite(s, v);
       const gh_effect_status restored = gh_effect_node_set_position_native(
           s->b.storage.effects, 0, s->esp_index, v->serial, original, &pc);
       if (status)
         return status;
       if (restored)
         return fail(s, pc ? pc : 0x2b6288, restored);
     }
     if (s->pending) {
       if (!s->b.emit)
         return fail(s, s->packet.original_callee, GH_EFFECT_UNSUPPORTED);
       const gh_effect_status status = s->b.emit(s->b.context, &s->packet);
       if (status)
         return fail(s, s->packet.original_callee, status);
       s->pending = 0;
       s->enqueued++;
     }
     s->sprite_instance = i + 1;
     s->call_stage = 0;
     s->sprite_material = NULL;
   }
   s->sprite_instance = 0;
   return GH_EFFECT_OK;
 }
 if(!count||word(p+0xf0)!=0x44ef08u||word(p+0x2b0)||word(p+0x2b4)||
    word(p+0x2b8)!=count||p[0x2d0])
  return fail(s,0x2f2a00,GH_EFFECT_UNSUPPORTED);
 const float angle_step=divide(6.2831855f,(float)count);
 float origin[3],original_position[3],displacement[3];
 memcpy(origin,p+0x2c0,sizeof(origin));
 memcpy(original_position,p+0x40,sizeof(original_position));
 for(unsigned axis=0;axis<3;axis++)displacement[axis]=add(original_position[axis],-origin[axis]);
 uint32_t seed=word(p+0x2d4);
 float yaw=0;
 for(unsigned i=0;i<count;i++){
  const float angles[3]={0,yaw,0};
  seed=seed*UINT32_C(0x19660d)+UINT32_C(0x3c6ef35f);
  const uint32_t bits=(seed&0x007fffffu)|0x3f800000u;
  const float sample=number(&bits);
  const float variation=add(add(multiply(sample,2.0f),-2.0f),-1.0f);
  if(gh_id_angle_reference_001f7d48(add(yaw,angle_step),&yaw))return fail(s,0x1f7d48,GH_EFFECT_UNSUPPORTED);
  if(i<s->sprite_instance)continue;
  if(!s->pending){
   float rotation[16],point[4];
   uint32_t pc=0;
   if(gh_actor_matrix_rotation_00147728(angles,0,rotation,s->b.policy,&pc))
    return fail(s,pc?pc:0x147728,GH_EFFECT_UNSUPPORTED);
   rotation[13]=multiply(number(p+0x2d8),variation);
   if(gh_scene_at_apply_world_001508d8(rotation,displacement,point))
    return fail(s,0x30a2b0,GH_EFFECT_UNSUPPORTED);
   for(unsigned axis=0;axis<3;axis++)point[axis]=add(origin[axis],point[axis]);
   gh_effect_status status=gh_effect_node_set_position_native(s->b.storage.effects,0,s->esp_index,v->serial,point,&pc);
   if(status)return fail(s,pc?pc:0x2b6288,status);
   status=packet_sprite(s,v);
   const gh_effect_status restored=gh_effect_node_set_position_native(s->b.storage.effects,0,
      s->esp_index,v->serial,original_position,&pc);
   if(status)return status;
   if(restored)return fail(s,pc?pc:0x2b6288,restored);
  }
  if(s->pending){
   if(!s->b.emit)return fail(s,s->packet.original_callee,GH_EFFECT_UNSUPPORTED);
   const gh_effect_status status=s->b.emit(s->b.context,&s->packet);
   if(status)return fail(s,s->packet.original_callee,status);
   s->pending=0;s->enqueued++;
  }
  s->sprite_instance=i+1;s->call_stage=0;s->sprite_material=NULL;
 }
 s->sprite_instance=0;
 return GH_EFFECT_OK;
}

/* Original2F3090: three31D108 local-LCG draws per copy, followed by
 * camera-relative signed16 wrapping and2F34B0's ordinary sprite packet.
 * It never changes the published seed or the global EE random stream. */
static gh_effect_status draw_sprite_copies_002f3090(gh_game_effects_trans*s,const gh_effect_esp_view*v)
{
 const uint8_t*p=v->payload;const unsigned count=gh_effect_esp_type16_copies(s->b.storage.effects,v);
 if(!count)return fail(s,0x2f3090,GH_EFFECT_UNSUPPORTED);
 const gh_game_pl_camera*camera=s->b.camera;
 if(!camera||!s->b.init||!camera->constructed||camera->identity!=s->b.init->active_camera||
    camera->policy!=GH_CAMERA_NATIVE_BINARY32_REFERENCE)return fail(s,0x147528,GH_EFFECT_ARGUMENT);
 if(s->b.policy!=GH_STATIC_BINARY32_REFERENCE||s->b.cvt_policy!=GH_FRAME_CHOP_REFERENCE)
  return fail(s,0x2f3398,GH_EFFECT_UNSUPPORTED);
 const float scale=multiply(number(p+0x2b8),.01f),inverse=divide(1,scale);
 if(!(scale>0)||!isfinite(scale)||!isfinite(inverse))return fail(s,0x2f3124,GH_EFFECT_UNSUPPORTED);
 float origin[3],eye[3],direction[3],center[3];memcpy(origin,p+0x40,12);
 for(unsigned j=0;j<3;j++){
  eye[j]=multiply(number(camera->fields+0x210+j*4),10);
  direction[j]=add(multiply(number(camera->fields+0x200+j*4),10),-eye[j]);
  if(!isfinite(origin[j])||!isfinite(eye[j])||!isfinite(direction[j]))return fail(s,0x2f3090,GH_EFFECT_UNSUPPORTED);
 }
 const float squared=add(add(multiply(direction[0],direction[0]),multiply(direction[1],direction[1])),multiply(direction[2],direction[2]));
 volatile float length=sqrtf(squared);
 if(!isfinite(length))return fail(s,0x101e28,GH_EFFECT_UNSUPPORTED);
 for(unsigned j=0;j<3;j++){
  const float normalized=length>0?multiply(direction[j],divide(1,length)):0;
  center[j]=add(eye[j],multiply(multiply(normalized,scale),100000));
 }
 uint32_t seed=word(p+0x2b4);
 for(unsigned i=0;i<count;i++){
  float point[3];
  for(unsigned j=0;j<3;j++){
   seed=seed*UINT32_C(0x19660d)+UINT32_C(0x3c6ef35f);
   const uint32_t bits=(seed&0x7fffffu)|0x3f800000u;
   const float random=add(add(add(number(&bits),number(&bits)),-2),-1);
   float offset=multiply(random,65535);
   offset=multiply(add(add(offset,multiply(origin[j],10)),-center[j]),inverse);
   if(!isfinite(offset)||offset < -2147483648.0f||offset>=2147483648.0f)return fail(s,0x2f3398,GH_EFFECT_UNSUPPORTED);
   const uint16_t low=(uint16_t)(uint32_t)(int32_t)offset;
   const int32_t wrapped=low>=0x8000u?(int32_t)low-0x10000:(int32_t)low;
   point[j]=multiply(add(multiply((float)wrapped,scale),center[j]),.1f);
  }
  if(i<s->sprite_instance)continue;
  if(!s->pending){
   uint32_t pc=0;gh_effect_status e=gh_effect_node_set_position_native(s->b.storage.effects,0,s->esp_index,v->serial,point,&pc);
   if(e)return fail(s,pc?pc:0x2b6288,e);
   e=packet_sprite(s,v);
   const gh_effect_status restored=gh_effect_node_set_position_native(s->b.storage.effects,0,s->esp_index,v->serial,origin,&pc);
   if(e)return e;if(restored)return fail(s,pc?pc:0x2b6288,restored);
  }
  if(s->pending){
   if(!s->b.emit)return fail(s,0x2f34b0,GH_EFFECT_UNSUPPORTED);
   gh_effect_status e=s->b.emit(s->b.context,&s->packet);if(e)return fail(s,0x2f34b0,e);
   s->pending=0;s->enqueued++;
  }
  s->sprite_instance=i+1;s->call_stage=0;s->sprite_material=NULL;
 }
 s->sprite_instance=0;return GH_EFFECT_OK;
}

/* 2EAF70 shares the strip loop between screen and world ESP08 rows. */
static gh_effect_status packet_type8(gh_game_effects_trans *s,const gh_effect_esp_view *v)
{
 const uint8_t *p=v->payload;
 uint32_t flags=word(p+0x11c);
 const int authored=gh_effect_event_esp08_is_bound(s->b.storage.effects,v);
 /* R806 rows 5..7 and EV8A share the -4 screen attachment. Their
  * registered records retain authored UV rates and alpha. */
 const int screen=authored&&!v->actor&&!v->selector&&v->record.bytes[0xbe]==0xfc;
 const int world=authored&&!screen;
 if(word(p+0xf0)!=0x44e820u||(!authored&&(!gh_effect_esp08_screen_row(v->record)||v->actor||v->selector||
    v->parent_emitter!=-1)))return fail(s,0x2eaf70,GH_EFFECT_UNSUPPORTED);
 if(flags&0x800200u)return GH_EFFECT_OK;
 const unsigned side=authored?2u+v->record.bytes[0x18c]:(gh_effect_esp08_grid_row(v->record)?4u:2u);
 const unsigned edge=word(p+0x2cc);
 const int free_world=world&&!v->actor&&!v->selector&&v->record.bytes[0xbe]==0xff;
 /* Original2EB030 takes the complete camera/world basis when bits31/30/29
  * are clear; EV25 EL16's authored -2 row uses this path, not billboard.
  * Its record and registered event owner were authenticated above. */
 /* EV33 mixes full-basis and billboard sprites on the same root.
  * 2EB030 tests the live ESP flags after the orientation update. */
 const int root_world=world&&v->actor&&v->record.bytes[0xbe]==0xfe&&!(flags&0xe0000000u);
 if((world?((flags&0xe1006000u)!=((free_world||root_world)?0x01000000u:0xe1000000u)):(flags&0x01006000u)!=0)||
    !v->target120_known_null||word(p+0x120)||(!authored&&number(p+0x254)!=0)||
    word(p+0x2c8)!=side||side<2||(side>6&&!(world&&(side==10||side==12||side==13)))||edge>3||edge!=(authored?v->record.bytes[0x18f]:0u)||p[0x101]||p[0x247]!=(authored?v->record.bytes[0x129]:0u)||p[0x247]>10||
    p[0x24a]||p[0x24c]||half(p+0x276)!=(authored?half(v->record.bytes+0x2ca):(side==4?0x8000:0))||s->b.cvt_policy!=GH_FRAME_CHOP_REFERENCE)
  return fail(s,0x2eaf70,GH_EFFECT_UNSUPPORTED);
 const gh_display_state *d=s->b.display;
 if(!d||!d->initialized||d->screen_width!=512||d->screen_lines!=448||d->gs_y_origin!=1824)
  return fail(s,0x2eab18,GH_EFFECT_UNSUPPORTED);

 const gh_stage_material *m;
 uint32_t frontier=0;
 gh_effect_status status=gh_effect_sprite_material_00151398(s->b.textures,v->texture,1,&m,&frontier);
 if(status)return fail(s,frontier?frontier:0x151398,status);
 unsigned columns=p[0x245],rows=p[0x246];
 if(!m||!m->width||!m->height||!columns||!rows)return fail(s,0x2eb354,GH_EFFECT_UNSUPPORTED);
 float du=divide((float)(m->width/columns),(float)m->width);
 float dv=divide((float)(m->height/rows),(float)m->height);
 int frame=(int8_t)p[0x244];
 float u=multiply((float)(frame%(int)columns),du),t=multiply((float)(frame/(int)columns),dv);
 float anchor_x=number(p+0x214),anchor_y=number(p+0x218);
 if(flags&0x10000000u){u=add(u,du);du=-du;anchor_x=add(1,-anchor_x);}
 if(flags&0x08000000u){t=add(t,dv);dv=-dv;anchor_y=add(1,-anchor_y);}
 float width=multiply(number(p+0x210),10);
 float right=multiply(width,anchor_x),bottom=multiply(10,anchor_y);
 float left=multiply(-width,add(1,-anchor_x)),top=multiply(-10,add(1,-anchor_y));

 uint32_t rgba=0;
 for(unsigned i=0;i<4;i++){
  float component=multiply(number(p+0x188+i*4),128);
  if(!isfinite(component))return fail(s,0x2eb5f0,GH_EFFECT_UNSUPPORTED);
  if(component<0)component=0;
  if(component>255)component=255;
  rgba|=(uint32_t)(uint8_t)component<<(i*8);
 }
 float matrix[16];int32_t depth_delta=0;unsigned order_bank=4,order_depth=10;
 if(world){
  const gh_effect_sprite_camera camera={s->b.camera,s->b.init,d,s->b.policy,s->b.cvt_policy};
  gh_effect_sprite_projection center={0};
  status=gh_effect_sprite_world_project(s->b.storage.effects,s->esp_index,v->serial,&camera,
     matrix,&center,&depth_delta,NULL,&frontier);
  if(status)return fail(s,frontier?frontier:0x2eabf0,status);
  if(!center.visible)return GH_EFFECT_OK;
  const unsigned far=half(p+0x276);
  if(far&&center.original_depth>(int)(2u*far))return GH_EFFECT_OK;
  if(center.original_depth<=0)return fail(s,0x14ff00,GH_EFFECT_UNSUPPORTED);
  order_bank=2;order_depth=center.original_depth>1020?1020u:(unsigned)center.original_depth;
 }else{
  status=gh_effect_node_world_matrix_native(s->b.storage.effects,0,s->esp_index,
     v->serial,matrix,s->b.policy,&frontier);
  if(status)return fail(s,frontier?frontier:0x2b61b0,status);
  /* Original2EAB18 screen arm; world uses2EB014..2EB1E4 above. */
  matrix[0]=multiply(matrix[0],-.1f);matrix[5]=multiply(matrix[5],-.1f);
  matrix[12]=add(matrix[12],(float)(2048-d->screen_width/2));
  matrix[13]=add(matrix[13],(float)d->gs_y_origin);
  matrix[14]=65535;
 }
 /* 2EB7B0 calls3002B0: use the same original eleven-entry ALPHA table
  * as sprites/trails. EL16 root uses mode3 (0x41), not mode1 (0x48). */
 static const uint64_t atlas_alpha[]={0x8000000044,0x8000000048,0x80000000a1,0x8000000041,0x8000000049,0x8000000068,0x8000000009,0x8000000046,0x80000000a4,0x8000000042,0x8000000006};
 const unsigned width_cells=side-1;
 const gh_esp08_batch batch=gh_esp08_strip_batch(side,s->call_stage);
 if(!batch.rows)return fail(s,0x2eaf70,GH_EFFECT_ARGUMENT);
 gh_effect_trans_packet packet={
  .order={.bank=order_bank,.depth=order_depth,.identity=((uint64_t)v->serial<<32)|((uint64_t)s->esp_index<<8)|s->call_stage},
  .original_callee=0x2eaf70,.slot=s->esp_index,.serial=v->serial,
  .kind=GH_EFFECT_PASS_SPRITE,.source=GH_EFFECT_SURFACE_MATERIAL,.destination=GH_EFFECT_SURFACE_SCENE_COLOR,
  .prim=edge?0x5c:0x54,.alpha=atlas_alpha[p[0x247]],.test=(flags&0x1000u)?0x3000d:0x5000d,
  .zbuf=UINT64_C(0x3a0000f8)|((flags&0x80000u)?0:UINT64_C(1)<<32),
  .tex0=m->source_tex0,.writes_tex0=1,.inherited_sampler=1,.quad_count=batch.rows*width_cells,
  .restore_zbuf=0x3a0000f8,.writes_clamp=1,.inherits_scene_target=1,.material=m
 };
 /* Each authored column advances two vertices in a triangle strip. Each
  * cell reuses the adjacent column with the original diagonal and winding. */
 for(unsigned cell=0;cell<packet.quad_count;cell++){
  gh_effect_trans_quad *quad=&packet.quads[cell];
  unsigned rejected=0;
  const unsigned row=batch.first+cell/width_cells,column=cell%width_cells;
  for(unsigned i=0;i<4;i++){
  float x=divide((float)(column+(i>>1)),(float)(side-1));
  float y=divide((float)(row+(i&1)),(float)(side-1));
  float local[3]={add(right,multiply(add(left,-right),x)),add(bottom,multiply(add(top,-bottom),y)),0};
  float xyzw[4];
  if(gh_scene_at_apply_world_001508d8(matrix,local,xyzw)||xyzw[3]==0)return fail(s,0x2eae44,GH_EFFECT_UNSUPPORTED);
  float q;
  if(world){if(!gh_static_vu_reciprocal(xyzw[3],&q))return fail(s,0x30a4e8,GH_EFFECT_UNSUPPORTED);}
  else q=divide(1,xyzw[3]);
  int32_t xyz[3];
  for(unsigned j=0;j<3;j++){
   if(world){if(!gh_static_vu_ftoi4(multiply(xyzw[j],q),xyz+j))return fail(s,0x30a570,GH_EFFECT_UNSUPPORTED);}
   else{float fixed=multiply(multiply(xyzw[j],q),16);
    if(!isfinite(fixed)||fixed< -2147483648.0f||fixed>=2147483648.0f)return fail(s,0x30a570,GH_EFFECT_UNSUPPORTED);
    xyz[j]=(int32_t)fixed;}
  }
  if(world){uint32_t z=(uint32_t)xyz[2]+(uint32_t)depth_delta;memcpy(xyz+2,&z,4);}
  /* 2EAEAC..2EAF38 returns visibility to the strip writer. */
  if(xyz[2]<0||xyz[0]<(1024-d->screen_width/2)*16||
     xyz[0]>(3072+d->screen_width-d->screen_width/2)*16+15||
     xyz[1]<(d->gs_y_origin-1024)*16||
     xyz[1]>(d->gs_y_origin+d->screen_lines+1024)*16+15){
   rejected|=1u<<i;
   continue;
  }
  gh_effect_trans_vertex *out=quad->vertices+i;
  const uint32_t color=gh_esp08_grid_color(rgba,side,edge,column+(i>>1),row+(i&1));
  vertex(out,xyz[0],xyz[1],0,0,color,(uint32_t)xyz[2]>>4);
  out->q=q;
  out->s=multiply(add(add(u,multiply(multiply(du,x),number(p+0x2b0))),number(p+0x2b8)),q);
  out->t=multiply(add(add(t,multiply(multiply(dv,y),number(p+0x2b4))),number(p+0x2bc)),q);
  if(!isfinite(out->s)||!isfinite(out->t))return fail(s,0x2eba2c,GH_EFFECT_UNSUPPORTED);
  }
  gh_esp08_cell_triangles(quad,rejected);
 }
 s->packet=packet;s->pending=1;
 return GH_EFFECT_OK;
}

static gh_effect_status warp_coordinates(gh_game_effects_trans*s,const gh_effect_esp_view*v,
    gh_effect_trans_quad*fan,uint32_t center_rgba,uint32_t edge_rgba)
{
 const uint8_t*p=v->payload;
 const gh_display_state*d=s->b.display;
 float matrix[16];
 uint32_t pc=0;
 gh_effect_status status=gh_effect_node_world_matrix_native(s->b.storage.effects,0,s->esp_index,
    v->serial,matrix,s->b.policy,&pc);
 if(status)return fail(s,pc?pc:0x2b6328,status);
 float aspect=number(p+0x210),anchor_x=number(p+0x214),anchor_y=number(p+0x218);
 float left=multiply(-anchor_x,aspect),right=multiply(add(1,-anchor_x),aspect);
 float top=-anchor_y,bottom=add(1,-anchor_y);
 const float points[5][3]={{left,top,0},{right,top,0},{left,bottom,0},{right,bottom,0},{0,0,0}};
 const unsigned sequence[]={4,0,1,3,2,0};
 int origin_x=(2048-d->screen_width/2)*16,origin_y=d->gs_y_origin*16;
 float offset=number(p+0x2d4);
 if(!isfinite(offset))return fail(s,0x2f07ac,GH_EFFECT_UNSUPPORTED);

 for(unsigned i=0;i<6;i++){
    unsigned k=sequence[i];
    float transformed[4];
    if(gh_scene_at_apply_world_001508d8(matrix,points[k],transformed))
       return fail(s,0x30a2b0,GH_EFFECT_UNSUPPORTED);
    float x=multiply(transformed[0],16),y=multiply(transformed[1],16);
    if(!isfinite(x)||!isfinite(y)||x<-65536.0f||x>=65536.0f||y<-65536.0f||y>=65536.0f)
       return fail(s,0x2fe9c0,GH_EFFECT_UNSUPPORTED);
    int32_t gs_x=(int32_t)x+origin_x,gs_y=(int32_t)y+origin_y;
    if(gs_x<0xa0||gs_x>0xff60||gs_y<0xa0||gs_y>0xff60)
       return fail(s,0x2feab8,GH_EFFECT_UNSUPPORTED);

    float sx=(float)(gs_x/16-2048+d->screen_width/2);
    float sy=(float)(gs_y/16-2048+d->screen_lines/2);
    float ds=k==4?number(p+0x2b8):(k==0||k==2?offset:-offset);
    float dt=k==4?number(p+0x2bc):(k==0||k==1?offset:-offset);
    if(!isfinite(ds)||!isfinite(dt))return fail(s,0x2f07ac,GH_EFFECT_UNSUPPORTED);
    gh_effect_trans_vertex*out=fan->vertices+i;
    vertex(out,gs_x,gs_y,0,0,i?edge_rgba:center_rgba,0xfff0);
    out->s=add(add(ds,divide(sx,512)),0.001953125f);
    out->t=add(add(dt,divide(sy,512)),0.001953125f);
 }
 fan->vertex_count=6;
 return GH_EFFECT_OK;
}

static gh_effect_status warp_projected_coordinates(gh_game_effects_trans *s,
    const gh_effect_esp_view *v,gh_effect_trans_quad *fan,uint32_t center_rgba,uint32_t edge_rgba)
{
 const gh_display_state *d=s->b.display;
 const unsigned sequence[]={4,0,1,3,2,0};
 const float offset=number(v->payload+0x2d4);
 const int x_origin=2048-d->screen_width/2,y_origin=2048-d->screen_lines/2;
 if(!isfinite(offset))return fail(s,0x2f07ac,GH_EFFECT_UNSUPPORTED);
 for(unsigned i=0;i<6;++i){
    const unsigned corner=sequence[i];
    const int32_t *xyz=i?s->sprite.xyz_fixed4[corner]:s->sprite.center_fixed4;
    const float q=i?s->sprite.q[corner]:s->sprite.center_q;
    const float ds=i?(corner==0||corner==2?offset:-offset):number(v->payload+0x2b8);
    const float dt=i?(corner==0||corner==1?offset:-offset):number(v->payload+0x2bc);
    if(!isfinite(ds)||!isfinite(dt)||!isfinite(q)||q<=0)
       return fail(s,0x2f07ac,GH_EFFECT_UNSUPPORTED);
    gh_effect_trans_vertex *out=fan->vertices+i;
    vertex(out,xyz[0],xyz[1],0,0,i?edge_rgba:center_rgba,(uint32_t)xyz[2]>>4);
    out->q=q;
    out->s=multiply(add(add(ds,divide((float)(xyz[0]/16-x_origin),512)),0.001953125f),q);
    out->t=multiply(add(add(dt,divide((float)(xyz[1]/16-y_origin),512)),0.001953125f),q);
 }
 fan->vertex_count=6;
 return GH_EFFECT_OK;
}

static const uint64_t warp_alpha[]={0x8000000044,0x8000000048,0x80000000a1,0x8000000041,0x8000000049,
       0x8000000068,0x8000000009,0x8000000046,0x80000000a4,0x8000000042,0x8000000006};

static void warp_capture(gh_effect_trans_packet *packet,const gh_display_state *d)
{
 packet->original_callee=0x2fa620;
    packet->kind=GH_EFFECT_PASS_SCENE_CAPTURE;
    packet->source=GH_EFFECT_SURFACE_SCENE_COLOR;
    packet->destination=GH_EFFECT_SURFACE_3C00;
    packet->prim=0x116;
    packet->test=0x30000;
    packet->tex0=UINT64_C(0x2000000664020e00);
    packet->alpha=UINT64_C(0x8000000044);
    packet->texture_flush_after=1;
    packet->quad_count=8;
    int x=(2048-d->screen_width/2)*16,y=(2048-d->screen_lines/2)*16;
    for(unsigned i=0;i<8;i++){
       gh_effect_trans_quad*q=packet->quads+i;
       q->vertex_count=2;
       vertex(q->vertices,x+(int)i*32*16,y,i*64*16+8,4,0x80808080,0xffff);
       /* 2FA898..2FA8D0 adds half the line count to 2048 and
        * subtracts it again for XYZ. UV still spans all 448 lines. */
       vertex(q->vertices+1,x+(int)(i+1)*32*16,2048*16,
          (i+1)*64*16+8,(unsigned)d->screen_lines*16+4,0x80808080,0xffff);
    }
}

/* 2E9D48 draws a screen-sized fan and then prepends a 2FA620 capture.
 * Original OT traversal therefore samples display base0 first, then the
 * freshly captured scratch surface for each earlier-enqueued fan. */
static gh_effect_status packet_type7(gh_game_effects_trans *s,const gh_effect_esp_view *v)
{
 const gh_display_state *d=s->b.display;
 const uint8_t *p=v->payload;
 const uint32_t flags=word(p+0x11c);
 const int cls=(int8_t)p[0x101];
 if(!d||!d->initialized||d->screen_width!=512||d->screen_lines!=448||d->gs_y_origin!=1824||
    s->b.work->mode!=0||s->b.policy!=GH_STATIC_BINARY32_REFERENCE||
    s->b.cvt_policy!=GH_FRAME_CHOP_REFERENCE||
    !gh_effect_esp_type7_record_bound(s->b.storage.effects,v)||!v->target120_known_null||
    word(p+0x120)||p[0x2ce]>6||p[0x2ce]!=v->record.bytes[0x170]+1u||p[0x247]>10||
    (flags&0x01000000u)||cls<-2||cls>4)
    return fail(s,0x2e9d48,GH_EFFECT_UNSUPPORTED);

 unsigned bank=4,depth=(unsigned)(10-cls);
 if(flags&0x2000u){bank=3;depth=flags&0x4000u?1:2;}
 else if(flags&0x4000u){bank=3;depth=5;}
 if(cls>2){bank=6;depth=cls==3?7:3;}
 gh_effect_trans_packet packet={0};
 packet.order=(gh_ui_order_group){.bank=bank,.depth=depth,
    .identity=((uint64_t)v->serial<<32)|((uint64_t)s->esp_index<<8)|s->call_stage};
 packet.slot=s->esp_index;
 packet.serial=v->serial;
 packet.writes_tex0=packet.inherited_sampler=packet.restores_scene_target=1;
 packet.frame_mask=0xff000000;
 if(s->call_stage&1){
    packet.zbuf=UINT64_C(0x13a0000f8);
    packet.restore_zbuf=0x3a0000f8;
    warp_capture(&packet,d);
 }else{
    const int base0=s->call_stage==2u*(p[0x2ce]-1u);
    packet.original_callee=0x2e9d48;
    packet.kind=GH_EFFECT_PASS_SCENE_WARP;
    packet.source=base0?GH_EFFECT_SURFACE_DISPLAY_BASE0:GH_EFFECT_SURFACE_3C00;
    packet.destination=GH_EFFECT_SURFACE_SCENE_COLOR;
    packet.prim=0x5d;
    packet.test=0x5000c;
    packet.tex0=base0?UINT64_C(0x2000000664120000):UINT64_C(0x2000000620113c00);
    packet.writes_texa=packet.writes_clamp=packet.texture_flush_after=1;
    packet.texa=0x80;
    packet.alpha=warp_alpha[p[0x247]];
    packet.zbuf=UINT64_C(0x3a0000f8)|((flags&0x80000u)?0:UINT64_C(1)<<32);
    packet.quad_count=1;

    uint32_t rgba=0;
    for(unsigned j=0;j<4;++j){
       float channel=multiply(number(p+0x188+j*4),128);
       if(!isfinite(channel))return fail(s,0x2e9d48,GH_EFFECT_UNSUPPORTED);
       if(channel<0)channel=0;
       if(channel>255)channel=255;
       rgba|=(uint32_t)channel<<(j*8);
    }
    const float center_x=number(p+0x2c0),center_y=number(p+0x2c4),radius=number(p+0x2b4);
    /* 2E9D48 uses constant vertex Z even when Move has written a depth
     * into +2C8. The GS scissor clips centers outside the view rectangle. */
    const float fixed_x=multiply(center_x,16),fixed_y=multiply(center_y,16);
    if(!isfinite(fixed_x)||!isfinite(fixed_y)||!isfinite(radius)||
       fixed_x<=-65536||fixed_x>=65536||fixed_y<=-65536||fixed_y>=65536)
       return fail(s,0x2e9d48,GH_EFFECT_UNSUPPORTED);
    const int x=1792*16,y=1824*16;
    const int32_t cx=x+(int32_t)fixed_x,cy=y+(int32_t)fixed_y;
    if((uint32_t)cx>UINT16_MAX||(uint32_t)cy>UINT16_MAX)
       return fail(s,0x2e9d48,GH_EFFECT_UNSUPPORTED);
    gh_effect_trans_quad *fan=packet.quads;
    fan->vertex_count=6;
    vertex(fan->vertices,cx,cy,0,0,rgba,0xfff0);
    fan->vertices[0].s=add(divide((float)(cx/16-x/16),512),0.001953125f);
    fan->vertices[0].t=add(divide((float)(cy/16-y/16),512),0.001953125f);
    static const unsigned corners[]={0,1,3,2,0};
    for(unsigned i=0;i<5;++i){
       const unsigned k=corners[i];
       const unsigned sx=(k&1)?512:0,sy=(k&2)?448:0;
       gh_effect_trans_vertex *point=fan->vertices+i+1;
       vertex(point,x+(int)sx*16,y+(int)sy*16,0,0,rgba,0xfff0);
       point->s=add(add((k&1)?-radius:radius,divide((float)sx,512)),0.001953125f);
       point->t=add(add((k&2)?-radius:radius,divide((float)sy,512)),0.001953125f);
    }
 }
 s->packet=packet;
 s->pending=1;
 return GH_EFFECT_OK;
}

static gh_effect_status packet_type12(gh_game_effects_trans*s,const gh_effect_esp_view*v)
{
  const int r703_ambient=gh_effect_r703_ambient_esp12_is_bound(s->b.storage.effects,v);
  /* 290770/2908C0 can end the carrier before its original world-space
   *ESP12. The stored native display values replace that freed pointer;
   *the existing storage/serial/EST certificate still owns this particle. */
  const int retired_attack12 = v && v->type == 0x12 && v->retired_actor.valid && !v->actor &&
                               !v->selector && v->parent_emitter == -1 && !v->parent_serial &&
                               v->previous == -1 && v->next == -1 && v->target120_known_null &&
                               gh_effect_attack_esp_is_bound(s->b.storage.effects, v);
  const int issued_world12=v&&v->type==0x12&&!v->actor&&!v->selector&&
    v->parent_emitter==-1&&!v->parent_serial&&
    gh_effect_ev40_ev5c_issued_child_is_bound(s->b.storage.effects,v);
  /* Original EV6F bank6:4 free ESP12 uses the authored mask2 without
  * a parent actor. Authenticate its actual registered EST before drawing. */
  int ev6f_free = 0;
  if (v && !v->actor && !v->selector && v->parent_emitter == -1 && v->record.bytes &&
      v->record.size == 0x2f0 && word(v->payload + 0x23a) == 0x40006u) {
    gh_effect_view est;
    if (!gh_effect_est_at_00306030(s->b.storage.effects, 6, 4, &est) && est.bytes && est.size >= 16) {
      for (unsigned i = 0; i < word(est.bytes + 4) && 16 + (size_t)(i + 1) * 0x2f0 <= est.size; i++)
        if (v->record.bytes == est.bytes + 16 + (size_t)i * 0x2f0) {
          uint32_t hash = 2166136261u;
          for (size_t j = 0; j < 0x2f0; j++)
            hash = (hash ^ v->record.bytes[j]) * 16777619u;
          ev6f_free = hash == 0x29abf944u;
        }
    }
  }

 const uint8_t*p=v->payload;
 const gh_display_state*d=s->b.display;
 const uint32_t flags=word(p+0x11c);
 const int projected=(flags&0x1000000u)!=0;
 const unsigned far=half(p+0x276);
 if(!d||!d->initialized)return fail(s,0x2f02b8,GH_EFFECT_ARGUMENT);
 if(d->screen_width!=512||d->screen_lines!=448||d->gs_y_origin!=1824||
    s->b.policy!=GH_STATIC_BINARY32_REFERENCE||s->b.cvt_policy!=GH_FRAME_CHOP_REFERENCE||
    word(p+0xf0)!=0x44eb70u||!v->target120_known_null||word(p+0x120)||
    p[0x24a]||(far&&(!projected||p[0x24b]))||p[0x24c]||
    (p[0x2e0]&&!(ev6f_free&&word(p+0x2e0)==2u)&&
     !(word(p+0x2e0)==0x5001u&&gh_effect_event_ev14_warp_bound(s->b.storage.effects,v))))
    return fail(s,0x2f02b8,GH_EFFECT_UNSUPPORTED);
 if(projected){
    const int event=gh_effect_event_attached_child_is_bound(s->b.storage.effects,v);
    const int world_warp=gh_effect_event_ev14_warp_bound(s->b.storage.effects,v);
    if (p[0x2e2] != ((world_warp || event || r703_ambient) ? v->record.bytes[0x18e] : 0) ||
        (!v->actor && !world_warp && !retired_attack12 && !r703_ambient) ||
        (!event && !world_warp && !r703_ambient && !gh_effect_attack_esp_is_bound(s->b.storage.effects, v) &&
         !gh_effect_player_attachment_esp_is_bound(s->b.storage.effects, v) &&
         !gh_effect_devil_esp_is_bound(s->b.storage.effects, v)))
      return fail(s, 0x2f02b8, GH_EFFECT_UNSUPPORTED);
    const uint32_t actor_flags=retired_attack12?v->retired_actor.flags:
        v->actor?word(v->actor->bytes+0x250):0;
    if((v->actor||retired_attack12)&&!(flags&0x80u)&&(actor_flags&2u))return GH_EFFECT_OK;
    const gh_effect_sprite_camera camera={s->b.camera,s->b.init,d,s->b.policy,s->b.cvt_policy};
    uint32_t frontier=0;
    gh_effect_status status=gh_effect_sprite_project_track_uv_002fe0d8(s->b.storage.effects,s->esp_index,
       v->serial,&camera,&s->sprite,s->b.globals->sprite_uv_q_61b7a8,&frontier);
    if(status)return fail(s,frontier,status);
    /* 2F03E8 uses original projected depth and doubles the far limit. */
    if(!s->sprite.visible||(far&&s->sprite.original_depth>(int)(far*2u)))return GH_EFFECT_OK;
 }else if((v->parent_emitter!=-1&&!r703_ambient)||(p[0x2e2]!=1&&
    !(p[0x2e2]==0&&(ev6f_free||issued_world12||gh_effect_event_ev14_warp_bound(s->b.storage.effects,v))))){
    return fail(s,0x2f02b8,GH_EFFECT_UNSUPPORTED);
 }

 int cls=(int8_t)p[0x101];
 if(cls<-2||cls>4||p[0x247]>10)return fail(s,0x2ff8a0,GH_EFFECT_UNSUPPORTED);
 unsigned bank=4,depth=(unsigned)(10-cls);
 if(projected){
    bank=2;
    if(s->sprite.original_depth<=0)return fail(s,0x14ff00,GH_EFFECT_UNSUPPORTED);
    depth=s->sprite.original_depth>1020?1020u:(unsigned)s->sprite.original_depth;
 }
 if(flags&0x2000u){bank=3;depth=flags&0x4000u?1:2;}
 else if(flags&0x4000u){bank=3;depth=5;}
 if(cls>2){bank=6;depth=cls==3?7:3;}

 gh_effect_trans_packet packet={0};
 packet.order=(gh_ui_order_group){.bank=bank,.depth=depth,
    .identity=((uint64_t)v->serial<<32)|((uint64_t)s->esp_index<<8)|s->call_stage};
 packet.slot=s->esp_index;
 packet.serial=v->serial;
 packet.writes_tex0=packet.inherited_sampler=packet.restores_scene_target=1;
 packet.frame_mask=0xff000000;
 packet.restore_zbuf=0x3a0000f8;
 packet.zbuf=UINT64_C(0x13a0000f8);
 if(s->call_stage==0){
    packet.original_callee=0x2f02b8;
    packet.kind=GH_EFFECT_PASS_SCENE_WARP;
    /* 2F0E04 selects the sampler independently from 2F0354's
     * coordinate path. 2F10C0 also selects the 2FF8A0 capture. */
    const int capture=p[0x2e2]==1;
    packet.source=capture?GH_EFFECT_SURFACE_3C00:GH_EFFECT_SURFACE_DISPLAY_BASE0;
    packet.destination=GH_EFFECT_SURFACE_SCENE_COLOR;
    packet.prim=0x5d;
    packet.test=0x5000c;
    packet.tex0=capture?UINT64_C(0x2000000620113c00):UINT64_C(0x2000000664120000);
    packet.writes_texa=1;
    packet.texa=0x80;
    packet.alpha=warp_alpha[p[0x247]];
    packet.quad_count=1;
    packet.zbuf=UINT64_C(0x3a0000f8)|((flags&0x80000u)?0:UINT64_C(1)<<32);
    uint8_t colour[3];
    for(unsigned j=0;j<3;j++){
       float value=multiply(number(p+0x188+j*4),128);
       if(!isfinite(value))return fail(s,0x2f02b8,GH_EFFECT_UNSUPPORTED);
       if(value<0)value=0;
       if(value>255)value=255;
       if(!cvt_byte(value,colour+j))return fail(s,0x2f02b8,GH_EFFECT_UNSUPPORTED);
    }
    uint8_t center_alpha_byte,edge_alpha;
    float center_alpha=multiply(number(p+0x194),128);
    if(center_alpha<0)center_alpha=0;
    if(center_alpha>255)center_alpha=255;
    if(projected&&(v->actor||v->retired_actor.valid)){
       uint32_t frontier=0;
       gh_effect_status status=gh_effect_actor_sprite_alpha_002fec38(s->b.storage.effects,v,
          center_alpha,1,&center_alpha,&frontier);
       if(status)return fail(s,frontier,status);
    }
    if(!cvt_byte(center_alpha,&center_alpha_byte))return fail(s,0x2f02b8,GH_EFFECT_UNSUPPORTED);
    if(!cvt_byte(multiply(multiply(center_alpha,(float)p[0x2e1]),0.003921568859368563f),
        &edge_alpha))return fail(s,0x2f02b8,GH_EFFECT_UNSUPPORTED);
    uint32_t rgb=colour[0]|(uint32_t)colour[1]<<8|(uint32_t)colour[2]<<16;
    /* 2F0EB0 uses the literal +2E1 alpha at the center in mode 1.
     * 2F0FF4 selects the full vertex alpha on the outer ring in modes 1/2. */
    const uint32_t center = rgb | (uint32_t)(p[0x2e0] == 1 ? p[0x2e1] : center_alpha_byte) << 24;
    const uint32_t edge = rgb | (uint32_t)(p[0x2e0] ? center_alpha_byte : edge_alpha) << 24;
    gh_effect_status status=projected?warp_projected_coordinates(s,v,packet.quads,center,edge):
       warp_coordinates(s,v,packet.quads,center,edge);
    if(status)return status;
 }else{
    warp_capture(&packet,d);
 }
 s->packet=packet;
 s->pending=1;
 return GH_EFFECT_OK;
}

#include "game_esp25_draw.inc"

gh_effect_status gh_effects_trans_begin_002fb310(gh_game_effects_trans*s){if(!s)return GH_EFFECT_ARGUMENT;if(s->identity&&(s->identity!=s||!s->complete))return GH_EFFECT_ARGUMENT;*s=(gh_game_effects_trans){.identity=s};return GH_EFFECT_OK;}
static gh_effect_status body(gh_game_effects_trans*s,const gh_effects_trans_bindings*b){
 if(!s||!b||!b->work)return GH_EFFECT_ARGUMENT;if(s->identity&&s->identity!=s)return GH_EFFECT_ARGUMENT;if(s->bound&&!same(&s->b,b))return fail(s,0x2fb310,GH_EFFECT_ARGUMENT);if(s->bound&&!s->b.emit&&b->emit){s->b.emit=b->emit;s->b.context=b->context;}if(s->bound){if(!s->b.camera)s->b.camera=b->camera;if(!s->b.init)s->b.init=b->init;if(!s->b.textures)s->b.textures=b->textures;if(!s->b.scene_tables)s->b.scene_tables=b->scene_tables;}s->frontier=0;if(s->complete)return GH_EFFECT_OK;if(!s->bound){s->identity=s;s->b=*b;s->bound=1;}if(!s->entered){s->gate_10000=word((const uint8_t*)b->work+0x5e4)&0x10000u;if((word((const uint8_t*)b->work+0x5e0)&0x10000000u)||(word((const uint8_t*)b->work+0x58c)&0x400u)){s->complete=1;return GH_EFFECT_OK;}s->entered=1;}
 if(!b->storage.effects||!b->storage.effects->ready||!b->storage.esp||b->storage.esp_bytes<0x100180||!b->globals||!b->globals->initialized)return fail(s,0x2fb310,GH_EFFECT_ARGUMENT);uint8_t*base=b->storage.esp;
 for(;s->esp_index<1024;s->esp_index++){unsigned index=s->esp_index,offset=(index>>5)*4;uint32_t mask=0x80000000u>>(index&31);if(!(word(base+0x100000+offset)&mask)||(word(base+0x100080+offset)&mask)||(word(base+0x100100+offset)&mask)){if(s->serial)return fail(s,0x2fb310,GH_EFFECT_ARGUMENT);continue;}gh_effect_esp_view v;if(gh_effect_create_esp_at(b->storage.effects,index,&v)||!v.initialized||v.payload!=base+(size_t)index*0x400||v.globals!=b->globals)return fail(s,0x2fb310,GH_EFFECT_UNSUPPORTED);if(s->serial&&s->serial!=v.serial)return fail(s,0x2fb310,GH_EFFECT_ARGUMENT);if(((v.actor||v.selector)&&!gh_esp14_nested_sprite_is_bound(v.record,v.actor,v.selector)&&
    !(gh_effect_event_part_is_bound(v.record,v.actor,v.selector)||gh_effect_event_without_part_is_bound(v.record,v.actor,v.selector)||gh_effect_r101_door_break_part_is_bound(v.record,v.actor,v.selector)||
      gh_effect_r200_catapult_part_is_bound(v.record,v.actor,v.selector))&&
    !gh_effect_attack_esp_is_bound(b->storage.effects,&v)&&
    !gh_effect_knockdown_esp_is_bound(b->storage.effects,&v)&&!gh_effect_player_attachment_esp_is_bound(b->storage.effects,&v)&&!gh_effect_devil_esp_is_bound(b->storage.effects,&v)&&
    !gh_effect_enemy_light_esp_is_bound(b->storage.effects,&v)&&(!gh_effect_emad_esp_is_bound(b->storage.effects,&v)&&!((gh_effect_em03_esp_is_bound(b->storage.effects,&v)||(gh_effect_r500_drinking_esp_is_bound(b->storage.effects,&v)||gh_effect_em6a_entry_esp_is_bound(b->storage.effects,&v)))||gh_effect_registered_object_esp_is_bound(b->storage.effects,&v))))||
    word(v.payload+0x114))return fail(s,0x2fb310,GH_EFFECT_UNSUPPORTED);
 if(!s->serial&&v.actor&&(word(v.actor->bytes+0x250)&0x8000u))continue;uint32_t flags=word((const uint8_t*)b->work+0x5e4),config=word(v.payload+0x104);if(!s->serial&&s->gate_10000&&!(config&2u)&&!((config&0x40u)?(flags&0x4000000u)!=0:(v.actor!=NULL||v.retired_actor.valid)))continue;if(!s->serial)s->serial=v.serial;
 if(v.type!=0x16&&!s->call_stage&&!s->pending&&(word(v.payload+0x11c)&0x800000u)){s->serial=s->call_stage=0;continue;}
 if(v.type==4||v.type==0x14){
   const uint32_t trans_pc=v.type==4?0x2e6af8:0x2f2758;
   const gh_esp14_provider *provider=b->model_effect;
   if(!provider||!provider->trans)return fail(s,trans_pc,GH_EFFECT_UNSUPPORTED);
   uint32_t frontier=0;
   gh_effect_status status=provider->trans(provider->context,&v,index,&frontier);
   if(status)return fail(s,frontier?frontier:trans_pc,status);
   s->serial=s->call_stage=0;
   continue;
 }if(v.type==3){
   if(!s->pending){
      const gh_esp03_active_state *aura=gh_effect_create_esp_heat_aura_state(b->storage.effects,index,v.serial);
      if(!aura)return fail(s,0x2e4e70,GH_EFFECT_UNSUPPORTED);
      uint32_t frontier=0;
      gh_effect_status status=gh_esp03_draw_002e4e70(aura,&s->b,index,&v,&s->packet,&frontier);
      if(status)return fail(s,frontier?frontier:0x2e4e70,status);
      s->pending=s->packet.triangle_vertices!=0;
   }
   if(s->pending){
      if(!b->emit)return fail(s,0x2e4e70,GH_EFFECT_UNSUPPORTED);
      gh_effect_status status=b->emit(b->context,&s->packet);
      if(status)return fail(s,0x2e4e70,status);
      s->pending=0;s->enqueued++;
   }
   s->serial=s->call_stage=0;continue;
 }if(v.type==7){
    if(word(v.payload+0xf0)!=0x44e770u)return fail(s,0x2e9d48,GH_EFFECT_UNSUPPORTED);
    if(b->globals->distortion_ready_61b644&&(int8_t)v.payload[0x2ce]>0){
       while(s->call_stage<2u*v.payload[0x2ce]){
          if(!s->pending){gh_effect_status status=packet_type7(s,&v);if(status)return status;}
          if(!b->emit)return fail(s,s->packet.original_callee,GH_EFFECT_UNSUPPORTED);
          gh_effect_status status=b->emit(b->context,&s->packet);
          if(status)return fail(s,s->packet.original_callee,status);
          s->pending=0;s->enqueued++;s->call_stage++;
       }
    }
    s->serial=s->call_stage=0;continue;
 }if(v.type==9||v.type==0x1f||v.type==0x20||v.type==0x24){
   if(!s->pending&&v.type==0x20&&v.actor&&(word(v.actor->bytes+0x250)&2u)&&!(word(v.payload+0x11c)&0x80u)){
     s->serial=s->call_stage=0;
     continue;
   }
   const unsigned count=v.payload[0x249];
   if(count<2)return fail(s,0x2edea0,GH_EFFECT_UNSUPPORTED);
   const unsigned batches=(count-2)/GH_EFFECT_TRANS_QUAD_CAPACITY+1;
   while(s->call_stage<batches){
      if(!s->pending){
         uint32_t frontier=0;
         gh_effect_status status=gh_esp09_draw_002ec398(&s->b,index,&v,s->call_stage,&s->packet,&frontier);
         if(status)return fail(s,frontier?frontier:0x2ec398,status);
         s->pending=1;
      }
      if(!b->emit)return fail(s,s->packet.original_callee,GH_EFFECT_UNSUPPORTED);
      gh_effect_status status=b->emit(b->context,&s->packet);
      if(status)return fail(s,s->packet.original_callee,status);
      s->pending=0;s->enqueued++;s->call_stage++;
   }
   s->serial=s->call_stage=0;continue;
 }
 if (v.type == 0x25) {
   if (!s->pending) {
     gh_effect_status e = esp25_packet(s, &v);
     if (e)
       return e;
   }
   if (s->pending) {
     if (!b->emit)
       return fail(s, 0x2f8f30, GH_EFFECT_UNSUPPORTED);
     gh_effect_status e = b->emit(b->context, &s->packet);
     if (e)
       return fail(s, 0x2f8f30, e);
     s->pending = 0;
     s->enqueued++;
   }
   s->serial = s->call_stage = 0;
   continue;
 }
 if(v.type==0x26){gh_effect_status e=shadow_002f9e80(s,&v);if(e)return e;continue;}
 if(v.type==0x16){
  gh_effect_status status=draw_sprite_copies_002f3090(s,&v);if(status)return status;
  s->serial=s->call_stage=0;continue;
 }
 if(v.type==0x15){
  const gh_effect_status status=draw_sprite_copies_002f2a00(s,&v);
  if(status)return status;
  s->serial=0;
  continue;
 }
 if(v.type==8){
  do{
   if(!s->pending){gh_effect_status status=packet_type8(s,&v);if(status)return status;}
   if(!s->pending)break;
   if(!b->emit)return fail(s,s->packet.original_callee,GH_EFFECT_UNSUPPORTED);
   gh_effect_status status=b->emit(b->context,&s->packet);
   if(status)return fail(s,s->packet.original_callee,status);
   s->pending=0;s->enqueued++;s->call_stage++;
   if(!gh_esp08_strip_batch(word(v.payload+0x2c8),s->call_stage).rows)break;
  }while(1);
  s->serial=s->call_stage=0;
  continue;
 }
 if (v.type == 0x1a || v.type == 0 || v.type == 1 || v.type == 2) {
   gh_effect_status status = packet_sprite(s, &v);
   if (status)
     return status;
   if (s->pending) {
     if (!b->emit)
       return fail(s, s->packet.original_callee, GH_EFFECT_UNSUPPORTED);
     status = b->emit(b->context, &s->packet);
     if (status)
       return fail(s, s->packet.original_callee, status);
     s->pending = 0;
     s->enqueued++;
   }
   s->serial = s->call_stage = 0;
   s->sprite_material = NULL;
   continue;
 }
 if ((v.type == 0x10 && word(v.payload + 0xf0) == 0x44eab8u) || /*VT+2C=2F0058, real no-op Trans.*/
     (v.type == 0x13 && word(v.payload + 0xf0) == 0x44ec68u) ||
     (v.type == 0x18 && word(v.payload + 0xf0) == 0x44f078u)) {
   s->serial = s->call_stage = 0;
   continue;
 }
 if(v.type==5&&word(v.payload+0xf0)==0x44e640u&&
     !v.payload[0x2cb]&&gh_effect_enemy_light_esp_is_bound(b->storage.effects,&v)){
  s->serial=s->call_stage=0;continue;
 }
 if(v.type==0x12){
   const unsigned calls=v.payload[0x2e2]==1?2:1;
   while(s->call_stage<calls){
     if(!s->pending){gh_effect_status status=packet_type12(s,&v);if(status)return status;}
     if(!s->pending)break;
     if(!b->emit)return fail(s,s->packet.original_callee,GH_EFFECT_UNSUPPORTED);
     gh_effect_status status=b->emit(b->context,&s->packet);
     if(status)return fail(s,s->packet.original_callee,status);
     s->pending=0;s->enqueued++;s->call_stage++;
   }
   s->serial=s->call_stage=0;
   continue;
 }if(v.type!=6||word(v.payload+0xf0)!=0x44e6d8u)return fail(s,0x2fb310,GH_EFFECT_UNSUPPORTED);
 while(s->call_stage<7){if(!s->pending){gh_effect_status status=packet_type6(s,&v);if(status)return status;}if(!b->emit)return fail(s,s->packet.original_callee,GH_EFFECT_UNSUPPORTED);gh_effect_status status=b->emit(b->context,&s->packet);if(status)return fail(s,s->packet.original_callee,status);s->pending=0;s->enqueued++;s->call_stage++;}s->serial=s->call_stage=0;
 }s->complete=1;return GH_EFFECT_OK;
}
gh_effect_status gh_game_effects_trans_002fb310(gh_game_effects_trans*s,const gh_effects_trans_bindings*b){fenv_t env;if(feholdexcept(&env))return GH_EFFECT_UNSUPPORTED;if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_EFFECT_UNSUPPORTED;}gh_effect_status result=body(s,b);if(fesetenv(&env))return GH_EFFECT_UNSUPPORTED;return result;}
