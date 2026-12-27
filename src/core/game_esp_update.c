#include "game_esp_update.h"
#include "game_effect_em6a.h"
#include "game_effect_r702.h"
#include "sdk_rotation_trig.h"
#include "game_effect_r704_attack.h"
#include "game_effect_event_ev14.h"
#include "game_effect_event_curve.h"
#include "game_esp14.h"
#include "game_esp03.h"
#include "game_effects_frame.h"
#include "game_actor_matrix.h"
#include "game_ray_query.h"
#include "game_actor_two_bone.h"
#include "id_layout_rotation.h"
#include <string.h>
#include <math.h>
#include <fenv.h>
static uint32_t w(const void*p){uint32_t n;memcpy(&n,p,4);return n;}

static void put(void*p,uint32_t n){memcpy(p,&n,4);}
static float rf(const void*p){float n;memcpy(&n,p,4);return n;}
static void sf(void*p,float n){memcpy(p,&n,4);}
static int sh(const uint8_t*p){uint16_t u=(uint16_t)(p[0]|(unsigned)p[1]<<8);int16_t n;memcpy(&n,&u,2);return n;}
static unsigned uh(const uint8_t*p){return (unsigned)(p[0]|(unsigned)p[1]<<8);}
static void half(uint8_t*p,int n){uint16_t u=(uint16_t)n;p[0]=(uint8_t)u;p[1]=(uint8_t)(u>>8);}
static float add(float a,float b){volatile float n=a+b;return n;}
static float mul(float a,float b){volatile float n=a*b;return n;}
static float divide(float a,float b){volatile float n=a/b;return n;}
static gh_effect_status stop(gh_esp_update_call*c,uint32_t f,gh_effect_status s){c->frontier=f;return s;}
/* EE CVT.W.S here chops finite in-range values; keep the float clock
 * separate from the integer frame fields used for the subsequent dispatch. */
/* 2E2800 first calls the ordinary2FBED0. The observed registered ESP02s
 * use mode2/response0: segment currentWorld-postBaseVelocity -> currentWorld,
 * original131E10 mask3/flags24, offset hit by normal*.1, then pause. No secondary
 * EST is emitted on response0. Mode 0 uses a cached floor instead. */
/* Original2E2C50 caches the first successful vertical floor query. The
 * later2E28F0 uses current world position and localY scale after base Move. */
static gh_effect_status update_02_floor(gh_esp_update_call*c,const gh_effect_esp_view*view)
{
 gh_game_effects*effects=c->b.storage.effects;uint8_t*p=view->payload;
 if(!c->esp02_stage){
  const uint32_t flags=w(p+0x2cc);
  if(flags&1u){if(flags&4u){p[0x24c]=p[0x2d5]?p[0x2d5]:30;put(p+0x2cc,flags&~4u);}c->esp02_stage=6;}
  else if(flags&2u)c->esp02_stage=12;
  else{
   uint32_t pc=0;gh_effect_status s=gh_effect_node_world_position_native(effects,0,c->slot,c->serial,c->esp02_to,c->b.policy,&pc);
   if(s)return stop(c,pc?pc:0x2b6160,s);
   memcpy(c->esp02_from,c->esp02_to,16);c->esp02_from[1]=add(c->esp02_from[1],1);c->esp02_to[1]=add(c->esp02_to[1],-11);
   if(!isfinite(c->esp02_from[1])||!isfinite(c->esp02_to[1]))return stop(c,0x2e2c50,GH_EFFECT_UNSUPPORTED);
   c->esp02_stage=10;
  }
 }
 if(c->esp02_stage==10){
  gh_game_scene_tables*actors=view->scene_actors;if(!actors)return stop(c,0x131e10,GH_EFFECT_UNSUPPORTED);
  if(c->esp02_actors&&c->esp02_actors!=actors)return stop(c,0x131e10,GH_EFFECT_ARGUMENT);c->esp02_actors=actors;
  gh_scene_ray_request request={.mask=2,.flags=0,.hit_position=c->esp02_position,.hit_normal=c->esp02_normal,.segmented=1};
  memcpy(request.from,c->esp02_from,16);memcpy(request.to,c->esp02_to,16);int hit=0;uint32_t pc=0;
  gh_scene_ray_status s=gh_scene_ray_query_00131e10(actors,&request,&hit,&pc);
  if(s)return stop(c,pc?pc:0x131e10,s==GH_RAY_BOUNDS?GH_EFFECT_BOUNDS:s==GH_RAY_ARGUMENT?GH_EFFECT_ARGUMENT:GH_EFFECT_UNSUPPORTED);
  c->esp02_hit=(uint8_t)(hit!=0);
  if(hit){if(!isfinite(c->esp02_position[1]))return stop(c,0x2e2d04,GH_EFFECT_UNSUPPORTED);sf(p+0x2d0,c->esp02_position[1]);put(p+0x2cc,w(p+0x2cc)|2u);c->esp02_stage=12;}
  else c->esp02_stage=6;
 }
 if(c->esp02_stage==12){
  uint32_t pc=0;gh_effect_status s=gh_effect_node_world_position_native(effects,0,c->slot,c->serial,c->esp02_to,c->b.policy,&pc);
  if(s)return stop(c,pc?pc:0x2b6160,s);
  const float scale=rf(p+0x24),ground=rf(p+0x2d0),radius=mul(scale,.5f),bottom=add(c->esp02_to[1],-radius);
  if(!isfinite(scale)||!isfinite(ground)||!isfinite(bottom))return stop(c,0x2e28f0,GH_EFFECT_UNSUPPORTED);
  memcpy(c->esp02_from,c->esp02_to,16);
  if(bottom<ground){
   const float friction=rf(p+0x2b0),restitution=rf(p+0x2b4);
   float velocity[3]={mul(rf(p+0x124),friction),mul(rf(p+0x128),-restitution),mul(rf(p+0x12c),friction)};
   const float length2=add(add(mul(velocity[0],velocity[0]),mul(velocity[1],velocity[1])),mul(velocity[2],velocity[2]));
   const float speed=sqrtf(length2);c->esp02_from[1]=add(ground,radius);
   if(!isfinite(friction)||!isfinite(restitution)||!isfinite(speed)||!isfinite(c->esp02_from[1]))return stop(c,0x2e2b60,GH_EFFECT_UNSUPPORTED);
   memcpy(p+0x124,velocity,12);
   if(speed<.1f){put(p+0x2cc,w(p+0x2cc)|1u);memset(p+0x124,0,12);memset(p+0x134,0,12);memset(p+0x178,0,12);}
  }
  c->esp02_stage=14;
 }
 if(c->esp02_stage==14){
  /* These original BF0 records detached in2FCB88. Unknown parent inverses
   * remain precise147568, after the already committed bounce prefix. */
  if(view->parent_emitter>=0)return stop(c,0x147568,GH_EFFECT_UNSUPPORTED);
  uint32_t pc=0;gh_effect_status s=gh_effect_node_set_position_native(effects,0,c->slot,c->serial,c->esp02_from,&pc);
  if(s)return stop(c,pc?pc:0x2b5fc8,s);c->esp02_stage=6;
 }
 return GH_EFFECT_OK;
}

static gh_effect_status update_02(gh_esp_update_call*c)
{
 gh_game_effects*effects=c->b.storage.effects;gh_effect_esp_view view={0};
 if(gh_effect_create_esp_at(effects,c->slot,&view)||view.serial!=c->serial||!view.initialized||
    view.type!=2||(!gh_effect_attack_esp_is_bound(effects,&view)&&!gh_effect_event_esp02_is_bound(effects,&view)))return stop(c,0x2e2800,GH_EFFECT_UNSUPPORTED);
 uint8_t*payload=view.payload;
 if(!w(payload+0x2c4))return update_02_floor(c,&view);
 if(!c->esp02_stage){
  const uint32_t flags=w(payload+0x2cc);
  if(flags&1u){
   if(flags&4u){payload[0x24c]=payload[0x2d5]?payload[0x2d5]:30;put(payload+0x2cc,flags&~4u);}
   c->esp02_stage=6;
  }else{
   uint32_t frontier=0;gh_effect_status status=gh_effect_node_world_position_native(effects,0,c->slot,c->serial,c->esp02_to,c->b.policy,&frontier);
   if(status)return stop(c,frontier?frontier:0x2b6160,status);
   unsigned equal=1;for(unsigned axis=0;axis<3;axis++){
    const float velocity=rf(payload+0x124+4*axis);if(!isfinite(velocity))return stop(c,0x2e2e44,GH_EFFECT_UNSUPPORTED);
    c->esp02_from[axis]=add(c->esp02_to[axis],-velocity);if(!isfinite(c->esp02_from[axis]))return stop(c,0x2e2e7c,GH_EFFECT_UNSUPPORTED);
    if(c->esp02_from[axis]!=c->esp02_to[axis])equal=0;
    c->esp02_position[axis]=c->esp02_normal[axis]=0;
   }
   c->esp02_from[3]=c->esp02_to[3]=c->esp02_position[3]=c->esp02_normal[3]=1;
   c->esp02_stage=(uint8_t)(equal?6:2);
  }
 }
 if(c->esp02_stage==2){
  gh_game_scene_tables*actors=view.scene_actors;
  if(!actors)return stop(c,0x131e10,GH_EFFECT_UNSUPPORTED);
  if(c->esp02_actors&&c->esp02_actors!=actors)return stop(c,0x131e10,GH_EFFECT_ARGUMENT);
  c->esp02_actors=actors;
  gh_scene_ray_request request={.mask=3,.flags=0x24,.hit_position=c->esp02_position,.hit_normal=c->esp02_normal,.segmented=1};
  memcpy(request.from,c->esp02_from,16);memcpy(request.to,c->esp02_to,16);int hit=0;uint32_t frontier=0;
  const gh_scene_ray_status status=gh_scene_ray_query_00131e10(actors,&request,&hit,&frontier);
  if(status)return stop(c,frontier?frontier:0x131e10,status==GH_RAY_BOUNDS?GH_EFFECT_BOUNDS:status==GH_RAY_ARGUMENT?GH_EFFECT_ARGUMENT:GH_EFFECT_UNSUPPORTED);
  c->esp02_hit=(uint8_t)(hit!=0);c->esp02_stage=(uint8_t)(hit?3:6);
 }
 if(c->esp02_stage==3){
  for(unsigned axis=0;axis<3;axis++){
   c->esp02_from[axis]=add(c->esp02_position[axis],mul(c->esp02_normal[axis],0.1f));
   if(!isfinite(c->esp02_from[axis]))return stop(c,0x2e2f88,GH_EFFECT_UNSUPPORTED);
  }
  c->esp02_stage=4;
 }
 if(c->esp02_stage==4){
  /* Original2B5FC8's parentless branch uses identity. The real2FCB88 has
   * detached these BF=0 rows in the completed base call. Do not manufacture
   * detachment or substitute transpose for an unknown parent inverse. */
  if(view.parent_emitter>=0)return stop(c,0x147568,GH_EFFECT_UNSUPPORTED);
  uint32_t frontier=0;gh_effect_status status=gh_effect_node_set_position_native(effects,0,c->slot,c->serial,c->esp02_from,&frontier);
  if(status)return stop(c,frontier?frontier:0x2b5fc8,status);c->esp02_stage=5;
 }
 if(c->esp02_stage==5){
  uint32_t frontier=0;gh_effect_status status=gh_effect_create_esp_pause_002fbe50(effects,c->slot,c->serial,&frontier);
  if(status)return stop(c,frontier?frontier:0x2fbe50,status);c->retired=1;c->esp02_stage=6;
 }
 return GH_EFFECT_OK;
}

static int integer(float x,int*out)
{
 if(!isfinite(x)||x < -2147483648.0f||x>=2147483648.0f)return 0;
 *out=(int)x;
 return 1;
}
static int same(const gh_esp_update_bindings*a,const gh_esp_update_bindings*b){return a->storage.effects==b->storage.effects&&a->storage.esp==b->storage.esp&&a->storage.emitters==b->storage.emitters&&a->storage.esp_bytes==b->storage.esp_bytes&&a->storage.emitter_bytes==b->storage.emitter_bytes&&a->work==b->work&&a->globals==b->globals&&a->atan_coeff==b->atan_coeff&&a->policy==b->policy&&a->random==b->random&&a->camera==b->camera&&a->active_camera==b->active_camera&&a->display==b->display;}
static int scaled(const gh_esp_update_call*c,const uint8_t*p,const uint8_t*r){return (!(w(r+4)&0x2000u)&&(w(p+0x11c)&0x100u))||(w((const uint8_t*)c->b.work+0x5e4)&0x20000u);}
/* 2FA350 increments the chopped centiframe base if the conversion
 * changed it, then adds the chopped product of the two live rates. */
static int advance(gh_esp_update_call*c,float old,int scale,float*out)
{
 if(!isfinite(old))return 0;
 if(!scale){*out=add(old,1);return isfinite(*out);}
 const float hundred=mul(old,100);
 const float speed=mul(mul(rf(&c->b.globals->factor_741dc0),
                         rf((const uint8_t*)c->b.work+0x574)),100);
 int whole,delta;
 if(!integer(hundred,&whole)||!integer(speed,&delta))return 0;
 const uint32_t total=(uint32_t)whole+(hundred!=(float)whole)+(uint32_t)delta;
 int32_t frame;
 memcpy(&frame,&total,sizeof(frame));
 *out=divide((float)frame,100);
 return isfinite(*out);
}
static gh_effect_status retire(gh_esp_update_call*c){uint32_t f;gh_effect_status s=gh_effect_create_esp_pause_002fbe50(c->b.storage.effects,c->slot,c->serial,&f);if(s)return stop(c,f?f:0x2fbe50,s);c->retired=1;c->stage=15;return GH_EFFECT_OK;}

/* 2FD378 keeps the integrated scale and the sinusoid's output separate. */
static gh_effect_status move_scale_mode2(gh_esp_update_call *call, uint8_t *payload,
 const uint8_t *record)
{
 const unsigned axes=(record[1]&0x80u)?1:2;
 float scale[3]={0,0,rf(payload+0x28)}, integrated[2], velocity[2];
 int phase[2];
 for(unsigned axis=0;axis<axes;axis++){
    const unsigned field=axis*4, halfword=axis*2;
    const float previous_velocity=rf(payload+0x14c+field);
    integrated[axis]=add(rf(payload+0x144+field),previous_velocity);
    velocity[axis]=mul(previous_velocity,rf(payload+0x154+field));
    scale[axis]=integrated[axis];
    phase[axis]=sh(payload+0x164+halfword);
    const int increment=sh(payload+0x160+halfword);
    if(increment){
        const uint16_t phase_bits=(uint16_t)(phase[axis]+increment);
        int16_t signed_phase;
        memcpy(&signed_phase,&phase_bits,sizeof(signed_phase));
        phase[axis]=signed_phase;
        if(phase[axis]>0x400)phase[axis]-=0x800;
        if(phase[axis]<-0x400)phase[axis]+=0x800;
        float sine, cosine;
        if(gh_id_sincos_reference(mul((float)phase[axis],0x1.921fb6p-9f),&sine,&cosine))
            return stop(call,0x1f7ef0,GH_EFFECT_UNSUPPORTED);
        const float amplitude=mul((float)sh(payload+0x15c+halfword),0x1.47ae14p-7f);
        scale[axis]=add(scale[axis],mul(amplitude,sine));
    }
    if(!isfinite(velocity[axis]))return stop(call,0x2fd078,GH_EFFECT_UNSUPPORTED);
 }
 if(axes==1)scale[1]=scale[0];
 uint32_t frontier;
 gh_effect_status status=gh_effect_node_set_scale_native(call->b.storage.effects,0,call->slot,
    call->serial,scale,&frontier);
 if(status)return stop(call,frontier,status);
 for(unsigned axis=0;axis<axes;axis++){
    sf(payload+0x144+axis*4,integrated[axis]);
    sf(payload+0x14c+axis*4,velocity[axis]);
    half(payload+0x164+axis*2,phase[axis]);
 }
 return GH_EFFECT_OK;
}
static int key_curve(const uint8_t*p,unsigned base,unsigned channels,int length,float threshold_bias,float *out){
 float time=rf(p+0x234);
 if(!length||!isfinite(time)||time<0.0f||time>=2147483648.0f)return 0;
 unsigned stride=(channels+1)*4;
 for(unsigned key=0;key<3;key++){
    const uint8_t *first=p+base+key*stride,*next=first+stride;
    float begin=rf(first),end=rf(next);
    float threshold=add(mul(end,(float)length),threshold_bias);
    if(!isfinite(threshold)||threshold<-2147483648.0f||threshold>=2147483648.0f)return 0;
    if((int32_t)time>(int32_t)threshold)continue;
    if(!isfinite(begin)||end==begin)return 0;
    float ratio=divide(add(divide(time,(float)length),-begin),add(end,-begin));
    float remaining=add(1.0f,-ratio);
    for(unsigned j=0;j<channels;j++)
       out[j]=add(mul(rf(first+4+j*4),remaining),mul(rf(next+4+j*4),ratio));
    return 1;
 }
 for(unsigned j=0;j<channels;j++)out[j]=1.0f;
 return 1;
}

static gh_effect_status colour(gh_esp_update_call*c,uint8_t*p,const uint8_t*r){
  if (p[0x187] == 1) {
    const uint32_t fade = w(r + 0x2c0), hold = w(r + 0x2c4);
    /* 2FC6E4 loads the timer with LH. Both comparisons use SLTU,
    * including after the signed halfword wraps on a long-lived ESP. */
    const uint32_t elapsed = (uint32_t)sh(p + 0x22e);
    if (fade < elapsed) {
      if (elapsed < fade + hold)
        return GH_EFFECT_OK;
      float rgba[4];
      for (unsigned j = 0; j < 4; j++) {
        rgba[j] = scaled(c, p, r) ? add(rf(p + 0x188 + j * 4),
                                        -mul(mul(rf(p + 0x1c8 + j * 4), rf(&c->b.globals->factor_741dc0)),
                                             rf((const uint8_t *)c->b.work + 0x574)))
                                  : mul(rf(p + 0x188 + j * 4), rf(p + 0x1a8 + j * 4));
        if (rgba[j] > 1)
          rgba[j] = 1;
        if (!isfinite(rgba[j]))
          return stop(c, 0x2fc1a0, GH_EFFECT_UNSUPPORTED);
      }
      if (rgba[3] < 0.005f) {
        memcpy(p + 0x188, rgba, 16);
        return retire(c);
      }
      memcpy(p + 0x188, rgba, 16);
      if (!(w(r + 4) & 0x2000u))
        for (unsigned j = 0; j < 4; j++)
          sf(p + 0x1c8 + j * 4, add(rgba[j], -mul(rgba[j], rf(p + 0x1a8 + j * 4))));
      return GH_EFFECT_OK;
    }
    if (fade) {
      /* 2FC91C converts the upper half of the unsigned range by
      * preserving the low bit across the shift, then doubling. */
      const float duration = fade > INT32_MAX ? mul((float)((fade >> 1) | (fade & 1u)), 2.0f) : (float)fade;
      float progress = divide(rf(p + 0x234), duration);
      if (progress > 1)
        progress = 1;
      float alpha = mul(rf(p + 0x1a4), progress);
      if (!isfinite(alpha))
        return stop(c, 0x2fc1a0, GH_EFFECT_UNSUPPORTED);
      sf(p + 0x194, alpha);
    }
    return GH_EFFECT_OK;
  }
  if (p[0x187] != 0)
    return stop(c, 0x2fc1a0, GH_EFFECT_UNSUPPORTED);
  int length = sh(p + 0x238);
  if (length < 0)
    return GH_EFFECT_OK;
  float rgba[4];
  if (rf(p + 0x1b8) == 1)
    memcpy(rgba, p + 0x1bc, 12);
  else if (rf(p + 0x208) > 0)
    memcpy(rgba, p + 0x1f8, 12);
  else if (!key_curve(p, 0x1b8, 3, length, 0.0001f, rgba))
    return stop(c, 0x2fc1a0, GH_EFFECT_UNSUPPORTED);
  if (rf(p + 0x198) == 1.0f)
    rgba[3] = rf(p + 0x19c);
  else if (!key_curve(p, 0x198, 1, length, 0.0001f, rgba + 3))
    return stop(c, 0x2fc644, GH_EFFECT_UNSUPPORTED);
  for (unsigned j = 0; j < 4; j++)
    if (!isfinite(rgba[j]))
      return stop(c, 0x2fc1a0, GH_EFFECT_UNSUPPORTED);
  if (p[0x186] & 1)
    for (unsigned j = 0; j < 4; j++)
      rgba[j] = mul(mul(rgba[j], (float)p[0x20c + j]), 0.003921568859368563f);
  memcpy(p + 0x188, rgba, 16);
  (void)r;
  return GH_EFFECT_OK;
}
/* 2F12B8 uses the post-Move local position, not GetWorldPosition. */
static gh_effect_status update_13(gh_esp_update_call*c,const uint8_t*p){
 const gh_esp_update_bindings*b=&c->b;
 gh_effect_view est;
 gh_effect_status status=gh_effect_est_at_00306030(b->storage.effects,w(p+0x2b0),w(p+0x2b4)+1u,&est);
 if(status||!est.bytes)return stop(c,0x306030,status?status:GH_EFFECT_UNSUPPORTED);
 if(w(est.bytes)!=0x545345u)return stop(c,0x2f1328,GH_EFFECT_UNSUPPORTED);
 const gh_game_pl_camera*camera=b->camera;
 const gh_display_state*d=b->display;
 if(!camera||!b->active_camera||camera->identity!=b->active_camera||!camera->constructed||
    camera->policy!=GH_CAMERA_NATIVE_BINARY32_REFERENCE||!d||!d->initialized)
    return stop(c,0x30a2b0,GH_EFFECT_ARGUMENT);
 if(d->screen_width!=512||d->screen_lines!=448||d->gs_y_origin!=1824||rf(p+0x4c)!=1.0f)
    return stop(c,0x2f1408,GH_EFFECT_UNSUPPORTED);
 float matrix[16],position[3],projection[4];
 memcpy(matrix,camera->fields,sizeof(matrix));
 memcpy(position,p+0x40,sizeof(position));
 if(gh_scene_at_apply_world_001508d8(matrix,position,projection)||projection[3]==0.0f)
    return stop(c,0x30a2b0,GH_EFFECT_UNSUPPORTED);
 float inverse=divide(1.0f,projection[3]);
 for(unsigned j=0;j<4;j++)projection[j]=mul(projection[j],inverse);
 if(!isfinite(projection[2])||projection[2]<-2147483648.0f||projection[2]>=2147483648.0f)
    return stop(c,0x2f140c,GH_EFFECT_UNSUPPORTED);
 uint16_t depth=(uint16_t)(int32_t)projection[2];
 if(depth<0xfff1u)depth=(uint16_t)(depth+5);
 float screen[]={add(projection[0],(float)(d->screen_width/2-2048)),
    add(projection[1],-1824.0f),projection[3]};
 for(unsigned j=0;j<3;j++)if(!isfinite(screen[j]))return stop(c,0x2f1470,GH_EFFECT_UNSUPPORTED);
 gh_effects_frame_globals*g=b->globals;
 float intensity=rf(&g->flare_intensity_3c3bb4);
 if(!isfinite(intensity))return stop(c,0x2f14cc,GH_EFFECT_UNSUPPORTED);
 if(!g->flare_hold_3c3bb0)intensity=add(intensity,-0.05f);
 memcpy(g->flare_position_61b660,screen,sizeof(screen));
 g->flare_active_61b670=1;
 g->flare_depth_61b672=depth;
 if(intensity>=0.0f){
    memcpy(&g->flare_intensity_3c3bb4,&intensity,sizeof(intensity));
    c->stage=17;
    return stop(c,0x2fab88,GH_EFFECT_UNSUPPORTED);
 }
 g->flare_intensity_3c3bb4=0;
 return GH_EFFECT_OK;
}
/* 2E9C30 calls common Move, then 138470 projects world XYZ to display pixels. */
static gh_effect_status update_07(gh_esp_update_call *c,uint8_t *p)
{
 const gh_esp_update_bindings *b=&c->b;
 const gh_game_pl_camera *camera=b->camera;
 const gh_display_state *display=b->display;
 if(!camera||!camera->constructed||camera->identity!=b->active_camera||
    camera->policy!=GH_CAMERA_NATIVE_BINARY32_REFERENCE||!display||!display->initialized||
    display->screen_width<2||display->screen_lines<2)
    return stop(c,0x138470,GH_EFFECT_ARGUMENT);
 float matrix[16],position[4],clip[4];
 uint32_t frontier=0;
 gh_effect_status status=gh_effect_node_world_position_native(b->storage.effects,0,c->slot,c->serial,
    position,b->policy,&frontier);
 if(status)return stop(c,frontier?frontier:0x2b6160,status);
 memcpy(matrix,camera->fields,sizeof(matrix));
 if(gh_scene_at_apply_world_001508d8(matrix,position,clip)||clip[3]==0)
    return stop(c,0x138470,GH_EFFECT_UNSUPPORTED);
 const int size[]={display->screen_width,display->screen_lines};
 for(unsigned axis=0;axis<2;++axis){
    float coordinate=add(divide(clip[axis],clip[3]),(float)(size[axis]/2-2048));
    if(!isfinite(coordinate))return stop(c,0x138470,GH_EFFECT_UNSUPPORTED);
    if(coordinate<=0)coordinate=1.0f;
    if(coordinate>=(float)size[axis])coordinate=(float)(size[axis]-1);
    clip[axis]=coordinate;
 }
 sf(p+0x2c0,clip[0]);
 sf(p+0x2c4,clip[1]);
 b->globals->distortion_ready_61b644=1;
 return GH_EFFECT_OK;
}

/* EV07 uses the original world-oriented, one-shot ESP10 child (2EFD20).
 * The other ESP10 orientation/raycast branches retain their frontier. */
static gh_effect_status update_10(gh_esp_update_call *c,const gh_effect_esp_view *v)
{
 const gh_esp_update_bindings *b=&c->b;
 const uint8_t *p=v->payload;
 const uint32_t tag=w(p+0x23a);
 const int r704=gh_effect_r704_esp10_bound(b->storage.effects,v);
 const int cut_tag = tag == 0x000d0006u || tag == 0x00070006u || tag == 0x000b0006u || tag == 0x000e0006u ||
                     gh_effect_event_ev24_esp10_bound(b->storage.effects, v) ||
                     gh_effect_event_ev6c_esp10_bound(b->storage.effects, v) ||
                     gh_effect_event_world_esp10_bound(b->storage.effects, v);
 if(w(p+0x2b0)!=UINT32_MAX||w(p+0x2b4)!=1||w(p+0x2b8)||uh(p+0x2bc)||
    p[0x2be]||p[0x2bf]||p[0x2c0]||w(p+0x104)!=(r704?0u:cut_tag?6u:2u)||(!r704&&!cut_tag&&tag!=0x00020001u&&tag!=0x00010001u)||
    (!r704&&!gh_effect_event_part_is_bound(v->record,v->actor,v->selector)&&!gh_effect_event_world_esp10_bound(b->storage.effects,v)))
  return stop(c,0x2efd20,GH_EFFECT_UNSUPPORTED);
 if(!c->nested.active){
  float world[16],rotation[3],color[4];
  uint32_t frontier=0;
  gh_effect_status status=gh_effect_node_world_matrix_native(b->storage.effects,0,c->slot,c->serial,
     world,b->policy,&frontier);
  if(status)return stop(c,frontier?frontier:0x2b61b0,status);
  /* EV6C's four authenticated rows set197=1:2EFF54 deliberately
   * leaves EFF_PARAM rotation at its initialized zero. The normalized
   * Euler temporary is unused on this original branch. */
  const int ev24=gh_effect_event_ev24_esp10_bound(b->storage.effects,v);
  if (ev24 || gh_effect_event_ev6c_esp10_bound(b->storage.effects, v))
    memset(rotation, 0, sizeof(rotation));
  else if (!b->atan_coeff ||
           gh_actor_matrix_extract_euler_00147c88(world, b->atan_coeff, rotation, b->policy, &frontier))
    return stop(c, frontier ? frontier : 0x147c88, GH_EFFECT_UNSUPPORTED);
  memcpy(color,p+0x188,sizeof(color));
  status = (ev24 || gh_effect_event_ev28_esp10_bound(b->storage.effects, v))
               ? gh_effect_create_r004_nested_002effec(&c->nested, b->storage.effects, c->slot, c->serial,
                                                       world + 12, rotation, color,
                                                       mul(rf(p + 0x2c4), rf(p + 0x20)))
           : r704 ? gh_effect_create_r704_esp10_nested(&c->nested, b->storage.effects, c->slot, c->serial,
                                                       world + 12, rotation, color,
                                                       mul(rf(p + 0x2c4), rf(p + 0x20)))
                  : gh_effect_create_ev07_nested_002effec(&c->nested, tag, world + 12, rotation, color,
                                                          mul(rf(p + 0x2c4), rf(p + 0x20)));
  if(status)return stop(c,0x2effec,status);
 }
 const gh_effect_create_bindings nested={.storage=b->storage,.work=b->work,.random=b->random,
   .model=r704?c->nested.configuration_model:NULL,.atan_coeff=b->atan_coeff};
 gh_effect_status status=gh_game_effect_create_00306528(&c->nested,&nested);
 if(status)return stop(c,c->nested.frontier?c->nested.frontier:0x306528,status);
 if(!c->nested.complete)return stop(c,0x306528,GH_EFFECT_ARGUMENT);
 uint32_t frontier=0;
 status=gh_effect_create_esp_pause_002fbe50(b->storage.effects,c->slot,c->serial,&frontier);
 if(status)return stop(c,frontier?frontier:0x2fbe50,status);
 c->stage=1;
 return GH_EFFECT_OK;
}

#include "game_esp25_move.inc"

static gh_effect_status body(gh_esp_update_call*c,const gh_esp_update_bindings*b,unsigned slot,uint32_t serial){
 if(!c||!b||!b->work||!b->globals||!b->globals->initialized||!b->storage.effects||!b->storage.esp||!b->storage.emitters||b->storage.esp_bytes<0x100180||b->storage.emitter_bytes<0x26060)return GH_EFFECT_ARGUMENT;if(c->identity&&(c->identity!=c||c->slot!=slot||c->serial!=serial||!same(&c->b,b)))return stop(c,0x2fbed0,GH_EFFECT_ARGUMENT);if(b->policy!=GH_STATIC_BINARY32_REFERENCE)return stop(c,0x2fbed0,GH_EFFECT_UNSUPPORTED);c->frontier=0;if(c->complete)return GH_EFFECT_OK;
 gh_effect_esp_view v;if(gh_effect_create_esp_at(b->storage.effects,slot,&v)||v.serial!=serial||!v.initialized||v.globals!=b->globals||v.payload!=b->storage.esp+(size_t)slot*0x400||v.payload_size!=0x400||v.record.size!=0x2f0)return stop(c,0x2fbed0,GH_EFFECT_ARGUMENT);uint8_t*p=v.payload;const uint8_t*r=v.record.bytes;uint32_t vtable=v.type==0?0x44fad0u:v.type==3?GH_ESP03_VTABLE:v.type==4?GH_ESP04_VTABLE:v.type==5?0x44e640u:v.type==6?0x44e6d8u:v.type==7?0x44e770u:v.type==8?0x44e820u:v.type==9?0x44e8c8u:v.type==0x12?0x44eb70u:v.type==0x13?0x44ec68u:v.type==0x14?GH_ESP14_VTABLE:v.type==0x15?0x44ef08u:v.type==0x16?0x44efa0u:v.type==0x18?0x44f078u:v.type==0x1a?0x44f270u:v.type==0x1f?0x44f448u:v.type==0x20?0x44f4f8u:v.type==0x24?0x44f6d8u:0;
 if(v.type==1)vtable=0x44e090u;
 if(v.type==2)vtable=0x44e238u;
 if(v.type==0x10)vtable=0x44eab8u;
 if(v.type==0x26)vtable=0x44f880u;
 if(v.type==0x25)vtable=0x44f7d0u;
 if(!vtable||w(p+0xf0)!=vtable)return stop(c,0x2fbed0,GH_EFFECT_UNSUPPORTED);
 if(v.type==0x25&&!gh_effect_r700_esp25_bound(b->storage.effects,&v))return stop(c,0x2f8570,GH_EFFECT_UNSUPPORTED);
 const int event_floor=v.type==2&&gh_effect_event_esp02_is_bound(b->storage.effects,&v);
 if(v.type==2&&((!event_floor&&!gh_effect_attack_esp_is_bound(b->storage.effects,&v))||w(p+0x2c4)!=(event_floor?0u:2u)||w(p+0x2c8)||p[0x2d4]||
    (w(p+0x2cc)&~(event_floor?7u:5u))))return stop(c,0x2e2800,GH_EFFECT_UNSUPPORTED);
 /* 2F01B8 calls the base Move before three optional oscillations. */
 const int oscillate=v.type==0x12&&(rf(p+0x2c8)!=0.0f||rf(p+0x2cc)!=0.0f||rf(p+0x2dc)!=0.0f);
 if(oscillate&&!gh_effect_event_ev14_warp_bound(b->storage.effects,&v))
    return stop(c,0x2f01b8,GH_EFFECT_UNSUPPORTED);
 if(!c->identity&&v.type==0x26){
  uint32_t pc=0;gh_effect_status anchored=gh_effect_create_esp26_anchor_002f9dc8(b->storage.effects,slot,serial,&pc);
  if(anchored)return stop(c,pc?pc:0x2f9dc8,anchored);
 }
 if(!c->identity){
  if(v.type==8){
   if((v.actor||v.selector||v.parent_emitter!=-1||!gh_effect_esp08_screen_row(v.record))&&
      !gh_effect_event_esp08_is_bound(b->storage.effects,&v))
    return stop(c,0x2ea9f0,GH_EFFECT_UNSUPPORTED);
   /* 2EA9F0 advances both authored UV phases before shared 2FBED0. */
   float phase[2];
   for(unsigned i=0;i<2;i++){
    float value=add(rf(p+0x2b8+i*4),rf(p+0x2c0+i*4));
    if(!isfinite(value))return stop(c,0x2ea9f0,GH_EFFECT_UNSUPPORTED);
    if(value>2) value=add(value,-2);
    if(value< -2) value=add(value,2);
    phase[i]=value;
   }
   memcpy(p+0x2b8,phase,sizeof(phase));
  }
  c->identity=c;c->b=*b;c->slot=slot;c->serial=serial;c->stage=v.type==0x10?18:1;
 }
 if(c->stage==18){gh_effect_status status=update_10(c,&v);if(status)return status;}
 if(c->stage==1){
   if (((v.actor || v.selector) && !gh_esp14_nested_sprite_is_bound(v.record, v.actor, v.selector) &&
        !(gh_effect_event_part_is_bound(v.record, v.actor, v.selector) ||
          gh_effect_event_without_part_is_bound(v.record, v.actor, v.selector) ||
          gh_effect_r101_door_break_part_is_bound(v.record, v.actor, v.selector) ||
          gh_effect_r200_catapult_part_is_bound(v.record, v.actor, v.selector)) &&
        !gh_effect_attack_esp_is_bound(b->storage.effects, &v) &&
        !gh_effect_knockdown_esp_is_bound(b->storage.effects, &v) &&
        !gh_effect_player_attachment_esp_is_bound(b->storage.effects, &v) &&
        !gh_effect_r700_esp25_bound(b->storage.effects, &v) &&
        !gh_effect_devil_esp_is_bound(b->storage.effects, &v) &&
        !gh_effect_enemy_light_esp_is_bound(b->storage.effects, &v) &&
        (!gh_effect_emad_esp_is_bound(b->storage.effects, &v) &&
         !((gh_effect_em03_esp_is_bound(b->storage.effects, &v) ||
            (gh_effect_r500_drinking_esp_is_bound(b->storage.effects, &v) ||
             gh_effect_em6a_entry_esp_is_bound(b->storage.effects, &v))) ||
           gh_effect_registered_object_esp_is_bound(b->storage.effects, &v)))) ||
       w(p + 0x114))
     return stop(c, 0x2fbed0, GH_EFFECT_UNSUPPORTED);
   if (v.parent_emitter >= 0 &&
       ((v.actor && (w(v.actor->bytes + 0x250) & 0x80000000u)) ||
        (!v.actor && v.retired_actor.valid && (v.retired_actor.flags & 0x80000000u) &&
         ((w(p + 0x23a) == 0x30058 && gh_effect_devil_esp_is_bound(b->storage.effects, &v)) ||
          ((w(p + 0x23a) == 0xb0058 || w(p + 0x23a) == 0xc0058 || w(p + 0x23a) == 0x6d0058) &&
           gh_effect_enemy_light_esp_is_bound(b->storage.effects, &v)))))) {
     uint32_t f = 0;
     gh_effect_status status = gh_effect_create_esp_pause_002fbe50(b->storage.effects, slot, serial, &f);
     if (status)
       return stop(c, f ? f : 0x2fbe50, status);
     /* 2FBED0 still invokes 2FBFB0 after actor-triggered pause. */
   }
  if(v.parent_emitter>=0){gh_effect_emitter_view parent;
   if(gh_effect_create_emitter_at(b->storage.effects,(unsigned)v.parent_emitter,&parent)||
      parent.serial!=v.parent_serial)return stop(c,0x2b5e50,GH_EFFECT_ARGUMENT);
  }
  if(!c->retired)c->stage=2;
 }
 if(c->stage==2){float time;int n;if(!advance(c,rf(p+0x228),scaled(c,p,r),&time)||!integer(time,&n))return stop(c,0x2fa350,GH_EFFECT_UNSUPPORTED);sf(p+0x228,time);half(p+0x224,n);c->stage=3;}
 if(c->stage==3){if(uh(p+0x22c)&&uh(p+0x224)>=uh(p+0x22c)){gh_effect_status status=retire(c);if(status)return status;}else c->stage=4;}
 if(c->stage==4){if(p[0x24c]){float time;int n;if(!advance(c,rf(p+0x250),scaled(c,p,r),&time)||!integer(time,&n))return stop(c,0x2fcac8,GH_EFFECT_UNSUPPORTED);sf(p+0x250,time);p[0x24d]=(uint8_t)n;c->stage=5;}else c->stage=6;}
 if(c->stage==5){if(p[0x24d]>=p[0x24c]){gh_effect_status status=retire(c);if(status)return status;}else c->stage=6;}
 if(c->stage==6){int length=sh(p+0x238);if(length>0&&sh(p+0x22e)>=length){if(!(w(p+0x11c)&0x800u)){gh_effect_status status=retire(c);if(status)return status;}else half(p+0x22e,(w(p+0x11c)&0x400u)?0:length);}if(!c->retired){float time;int n;if(!advance(c,rf(p+0x234),scaled(c,p,r),&time)||!integer(time,&n))return stop(c,0x2fc9a8,GH_EFFECT_UNSUPPORTED);sf(p+0x234,time);half(p+0x22e,n);c->stage=7;}}
 if(c->stage==7){gh_effect_status s=colour(c,p,r);if(s)return s;if(!c->retired)c->stage=8;}
 if(c->stage==8){if(w(p+0x11c)&0x4000000u){float time;int n;if(!advance(c,rf(p+0x240),scaled(c,p,r),&time)||!integer(time,&n))return stop(c,0x2fcf88,GH_EFFECT_UNSUPPORTED);uint8_t frame=p[0x244];if((int8_t)p[0x23f]<=(int8_t)(uint8_t)n){time=0;uint8_t next=(uint8_t)(frame+1);if((int8_t)p[0x2a0]<=(int8_t)next)next=(w(p+0x11c)&0x2000000u)?0:frame;frame=next;}sf(p+0x240,time);p[0x244]=frame;}c->stage=9;}
 /* The same issued ESP14 curve certificate used by301648 Init also
  * authorizes the inherited2FD078 Move. Preserve its canonical slot,
  * source generation and original curve math across emitter retirement. */
 const int event_scale =
     gh_effect_ev40_ev5c_esp14_scale_is_bound(b->storage.effects, &v) ||
     gh_effect_event_ev14_warp_bound(b->storage.effects, &v) ||
     (v.type == 0 && uh(p + 0x23a) == 6 &&
      (gh_effect_event_part_is_bound(v.record, v.actor, v.selector) ||
       gh_effect_event_without_part_is_bound(v.record, v.actor, v.selector) ||
       (!v.actor && !v.selector &&
        gh_effect_event_curve_bound(b->storage.effects, w(p + 0x23a), w(p + 0x10c), v.record)) ||
       (uh(p + 0x23c) == 7 && r[0xbe] == 10 &&
        gh_effect_r101_door_break_part_is_bound(v.record, v.actor, v.selector))));
 const int roulette_scale=((v.type==0&&w(p+0x23a)==0x00390000u&&r[0xbe]==0)||
    (v.type==0x15&&w(p+0x23a)==0x00240000u&&r[0xbe]==10&&w(r)==0x1ebe4010u))&&
    gh_effect_player_attachment_esp_is_bound(b->storage.effects,&v);
 if(c->stage==9&&(v.type==8||event_scale||roulette_scale)&&p[0x140]==1&&(w(p+0x11c)&0x400000u)){
  float factor;
  if(!key_curve(p,0x14c,1,sh(p+0x238),0,&factor))return stop(c,0x2fd078,GH_EFFECT_UNSUPPORTED);
  float scale[3]={mul(rf(p+0x144),factor),mul(rf(p+0x148),factor),rf(p+0x28)};
  if(r[1]&0x80u)scale[1]=scale[0];
  uint32_t frontier;
  gh_effect_status status=gh_effect_node_set_scale_native(b->storage.effects,0,slot,serial,scale,&frontier);
  if(status)return stop(c,frontier?frontier:0x2fd078,status);
  c->stage=10;
 }
 if(c->stage==9){
  if(p[0x140]!=2||(w(p+0x11c)&0x400000u))return stop(c,0x2fd078,GH_EFFECT_UNSUPPORTED);
  if(!scaled(c,p,r)||sh(p+0x22e)!=sh(p+0x230)){
   gh_effect_status status=move_scale_mode2(c,p,r);
   if(status)return status;
  }
  c->stage=10;
 }
 if(c->stage==10){float angle[4]={rf(p+0x30),rf(p+0x34),rf(p+0x38),1},out[4]={0,0,0,1};float factor=scaled(c,p,r)?mul(rf(&b->globals->factor_741dc0),rf((const uint8_t*)b->work+0x574)):1;for(unsigned j=0;j<3;j++)angle[j]=add(angle[j],mul(rf(p+0x178+j*4),factor));uint32_t f;if(gh_actor_euler_adjust_001f7da0(angle,out,b->policy,&f))return stop(c,f?f:0x1f7da0,GH_EFFECT_UNSUPPORTED);gh_effect_status status=gh_effect_node_set_euler_native(b->storage.effects,0,slot,serial,out,&f);if(status)return stop(c,f,status);c->stage=11;}
 if(c->stage==11){float factor=scaled(c,p,r)?mul(rf(&b->globals->factor_741dc0),rf((const uint8_t*)b->work+0x574)):1;
  if(w(r+4)&0x200000u){uint32_t f=0;gh_effect_status status=gh_esp14_position_move_002fd610(b->storage.effects,slot,&v,scaled(c,p,r),factor,b->policy,&f);if(status)return stop(c,f?f:0x2fd610,status);c->stage=12;}
  else {float position[3];for(unsigned j=0;j<3;j++)position[j]=add(rf(p+0x40+j*4),mul(rf(p+0x124+j*4),factor));uint32_t f;gh_effect_status status=gh_effect_node_set_position_native(b->storage.effects,0,slot,serial,position,&f);if(status)return stop(c,f,status);c->stage=12;}}
 if(c->stage==12){if(!(scaled(c,p,r)&&sh(p+0x230)==sh(p+0x22e))){float velocity[3];for(unsigned j=0;j<3;j++){velocity[j]=add(rf(p+0x124+j*4),rf(p+0x134+j*4));if(!isfinite(velocity[j]))return stop(c,0x2fc124,GH_EFFECT_UNSUPPORTED);}memcpy(p+0x124,velocity,12);}c->stage=13;}
 if(c->stage==13){if(!(!(w(r+4)&0x2000u)&&(w(p+0x11c)&0x100u)&&sh(p+0x230)==sh(p+0x22e))){float velocity[3];for(unsigned j=0;j<3;j++){velocity[j]=mul(rf(p+0x124+j*4),rf(p+0x130));if(!isfinite(velocity[j]))return stop(c,0x2fdd10,GH_EFFECT_UNSUPPORTED);}memcpy(p+0x124,velocity,12);}c->stage=14;}
 if(c->stage==14){uint32_t f;gh_effect_status status=gh_effect_node_detach_update_002fcb88(&c->detach,b->storage.effects,slot,serial,b->atan_coeff,b->policy,&f);if(status)return stop(c,f,status);if(!c->detach.complete)return stop(c,0x2fcb88,GH_EFFECT_ARGUMENT);half(p+0x230,sh(p+0x22e));c->stage=15;}
 if(c->stage==15){uint32_t flags=w(p+0x11c);if(w(r+4)&0x800u)flags=b->globals->region_active_741db8?flags&~0x800000u:flags|0x800000u;if(w(r+4)&0x400u)flags=b->globals->region_active_741db8?flags|0x800000u:flags&~0x800000u;put(p+0x11c,flags);c->stage=16;}
 if(c->stage==16&&v.type==2){gh_effect_status status=update_02(c);if(status)return status;}
 if(c->stage==16&&v.type==3){
  uint32_t pc=0;
  gh_effect_status status=gh_effect_create_esp_heat_aura_move_002e4280(b->storage.effects,
     slot,serial,b->policy,&pc);
  if(status)return stop(c,pc?pc:0x2e4280,status);
 }
 if(c->stage==16&&v.type==7){
    gh_effect_status status=update_07(c,p);
    if(status)return status;
 }
 if(c->stage==16&&v.type==0x1f){
  uint32_t pc=0;
  gh_effect_status status=gh_effect_create_esp_devil_trail_move_002f5bf8(b->storage.effects,slot,serial,
     b->work,b->policy,&pc);
  if(status)return stop(c,pc?pc:0x2f5bf8,status);
 }
 if (c->stage == 16 && v.type == 0x25) {
   uint32_t pc = 0;
   gh_effect_status status = gh_esp25_move_002f8570(b, &v, &pc);
   if (status)
     return stop(c, pc ? pc : 0x2f8570, status);
 }
 if(c->stage==16&&v.type==0x24){
  uint32_t pc=0;
  gh_effect_status status=gh_effect_create_esp24_move_002f7918(b->storage.effects,slot,serial,b->policy,&pc);
  if(status)return stop(c,pc?pc:0x2f7918,status);
 }
 if(c->stage==16&&v.type==0x20){
    uint32_t pc=0;
    gh_effect_status status=gh_effect_create_esp_trail_edges_002f6740(b->storage.effects,slot,serial,
       b->policy,&pc);
    if(status)return stop(c,pc?pc:0x2f6740,status);
 }
 if(c->stage==16&&v.type==9){
    uint32_t pc=0;
    if(rf(p+0x2dc)!=0.0f||(w(p+0x11c)&0x1000000u)==0)
      return stop(c,0x2ec310,GH_EFFECT_UNSUPPORTED);
    float position[4];
    gh_effect_status status=gh_effect_node_world_position_native(b->storage.effects,0,slot,serial,
      position,b->policy,&pc);
    if(status)return stop(c,pc?pc:0x2b6160,status);
    status=gh_effect_create_esp_trail_sample_002ec218(b->storage.effects,slot,serial,position,&pc);
    if(status)return stop(c,pc?pc:0x2ec218,status);
 }
 if(c->stage==16&&v.type==0x18){
    const int horizontal=sh(p+0x2b0),vertical=sh(p+0x2b2);
    if(horizontal<-1||vertical<-1)return stop(c,0x2f40c0,GH_EFFECT_UNSUPPORTED);
    if(horizontal==-1||vertical==-1){
       gh_game_pl_camera *camera=b->camera;
       const float radius=rf(p+0x2b8);
       if(!camera||!camera->constructed||camera->identity!=b->active_camera||
          camera->policy!=GH_CAMERA_NATIVE_BINARY32_REFERENCE)
          return stop(c,0x2f3e68,GH_EFFECT_ARGUMENT);
       if(!isfinite(radius)||radius<0)return stop(c,0x2f3e68,GH_EFFECT_UNSUPPORTED);
       int refresh=0;const int axis[2]={horizontal,vertical};const unsigned offset[2]={0x278,0x264};
       for(unsigned i=0;i<2;i++)if(axis[i]==-1){
          int near=0;uint32_t pc=0;
          gh_effect_status status=gh_esp18_shake_range_002f3e68(b->storage.effects,slot,serial,camera,
             radius,b->policy,&near,&pc);
          if(status)return stop(c,pc?pc:0x2f3e68,status);
          if(near){const uint8_t previous=camera->fields[offset[i]];camera->fields[offset[i]]=2;refresh|=previous!=1;}
       }
       /* Original2F414C shares this dirty flag: either axis can request
        * reloading both continuous axes, even when the other was already1. */
       if(refresh){
          if(horizontal==-1)memcpy(camera->fields+0x268,r+0x13c,16);
          if(vertical==-1)memcpy(camera->fields+0x254,r+0x14c,16);
       }
    }else if(!c->retired){
       uint32_t pc=0;
       gh_effect_status status=gh_effect_create_esp_pause_002fbe50(b->storage.effects,slot,serial,&pc);
       if(status)return stop(c,pc?pc:0x2fbe50,status);
       c->retired=1;
    }
 }
 if(c->stage==17)return stop(c,0x2fab88,GH_EFFECT_UNSUPPORTED);
 if(c->stage==16&&v.type==0x13){
    gh_effect_status status=update_13(c,p);
    if(status)return status;
 }
 if(oscillate){
    /* 2F01B8 samples the current angle, then advances it once. The
     * second and third axes use the original scalar cosine path. */
    const unsigned amplitude[]={0x2b0,0x2b4,0x2d0},output[]={0x2b8,0x2bc,0x2d4};
    const unsigned phase[]={0x2c0,0x2c4,0x2d8},step[]={0x2c8,0x2cc,0x2dc};
    float next[3],value[3];
    for(unsigned i=0;i<3;i++){
       const float speed=rf(p+step[i]),angle=rf(p+phase[i]);
       if(!speed)continue;
       float wave,unused;
       if(i?gh_id_cos_reference_001f7fb8(angle,&wave):gh_id_sincos_reference(angle,&wave,&unused))
          return stop(c,i?0x1f7fb8:0x1f7ef0,GH_EFFECT_UNSUPPORTED);
       value[i]=mul(rf(p+amplitude[i]),wave);
       if(!isfinite(value[i])||gh_id_angle_reference_001f7d48(add(angle,speed),&next[i]))
          return stop(c,0x1f7d48,GH_EFFECT_UNSUPPORTED);
    }
    for(unsigned i=0;i<3;i++)if(rf(p+step[i])){
       sf(p+output[i],value[i]);sf(p+phase[i],next[i]);
    }
 }
 c->complete=1;
 return GH_EFFECT_OK;
}
gh_effect_status gh_game_esp_update_002fbed0(gh_esp_update_call*c,const gh_esp_update_bindings*b,unsigned slot,uint32_t serial){fenv_t env;if(feholdexcept(&env))return GH_EFFECT_UNSUPPORTED;if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_EFFECT_UNSUPPORTED;}gh_effect_status s=body(c,b,slot,serial);if(fesetenv(&env))return GH_EFFECT_UNSUPPORTED;return s;}
