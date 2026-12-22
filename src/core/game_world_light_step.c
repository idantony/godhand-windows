#include "game_world_light_step.h"
#include "game_scene_at_geometry.h"
#include "frame_state.h"
#include "game_om_frame.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <fenv.h>
static uint32_t word(const uint8_t*p){uint32_t v;memcpy(&v,p,4);return v;}
static void put(uint8_t*p,uint32_t v){memcpy(p,&v,4);}
static float scalar(const uint8_t*p){float v;memcpy(&v,p,4);return v;}
static float mul(float a,float b){volatile float r=a*b;return r;}
static float add(float a,float b){volatile float r=a+b;return r;}
static gh_light_status fail(gh_game_world_light*s,uint32_t pc,int detail,gh_light_status e){s->frontier=pc;s->detail=detail;return e;}
typedef struct {uint8_t *bytes;uint32_t flags;uint8_t write_flags,write_area,area;} model_plan;
typedef struct {uint32_t area,cached_area,cached_row;const uint8_t *fog;} fog_plan;

const uint8_t *gh_game_world_light_wave_002d9018(const gh_game_world_light *s,int32_t index)
{
 if(!s||index < -1)return NULL;
 if(index>=GH_WORLD_LIGHT_WAVE_SLOTS)index=GH_WORLD_LIGHT_WAVE_SLOTS-1;
 /* 2D9018 uses signed SLTI, so -1 is not clamped to slot47. */
 return s->scalar+(index<0?0x7080-GH_WORLD_LIGHT_WAVE_BYTES:
                          0x7080+(size_t)index*GH_WORLD_LIGHT_WAVE_BYTES);
}

typedef struct {
 uint8_t wave[GH_WORLD_LIGHT_WAVE_SLOTS][GH_WORLD_LIGHT_WAVE_BYTES];
 uint8_t changed[GH_WORLD_LIGHT_WAVE_SLOTS];
 gh_game_mt rng;
 int draws;
} wave_plan;

static uint16_t half(const uint8_t *p)
{
 return (uint16_t)(p[0] | (unsigned)p[1] << 8);
}

static float half_float(const uint8_t *p)
{
 uint32_t bits=gh_om_half_bits_00156488(half(p));
 return scalar((const uint8_t *)&bits);
}

static void put_float(uint8_t *p,float value)
{
 memcpy(p,&value,sizeof(value));
}

static float divide(float a,float b)
{
 const volatile float value=a/b;
 return value;
}

/* 2D7C5C visits only the first 48 live records. The wave scratch is
 * indexed by dense record position, so erasing a light leaves its phase. */
static gh_light_status animate_waves(gh_game_world_light *s,size_t count,
 const gh_light_move_bindings *bindings,wave_plan *plan)
{
 for(unsigned i=0;i<count&&i<GH_WORLD_LIGHT_WAVE_SLOTS;i++){
  const uint8_t *light=s->scalar+0x80+(size_t)i*0x70;
  if(!(word(light+0x58)&0x100000u))continue;
  uint8_t *wave=plan->wave[i];
  memcpy(wave,gh_game_world_light_wave_002d9018(s,i),GH_WORLD_LIGHT_WAVE_BYTES);
  float rate,amount;
  if(light[0x60]==1){
   rate=scalar(wave+4);
   amount=scalar(wave+12);
   rate=add(rate,mul(add(scalar(wave),-rate),.05f));
   amount=add(amount,mul(add(scalar(wave+8),-amount),.05f));
   --wave[0x12];
   if(!wave[0x12]){
    if(!bindings||!bindings->world_random)return fail(s,0x31d020,(int)i,GH_LIGHT_UNSUPPORTED);
    if(!plan->draws)plan->rng=*bindings->world_random;
    uint32_t first,second;
    if(gh_game_mt_next_0030f348(&plan->rng,&first)||gh_game_mt_next_0030f348(&plan->rng,&second))
     return fail(s,0x31d020,(int)i,GH_LIGHT_UNSUPPORTED);
    first=gh_frame_jitter_bits_0031d020_word(first);
    second=gh_frame_jitter_bits_0031d020_word(second);
    const float next_rate=add(half_float(light+0x5c),
     mul(scalar((const uint8_t *)&first),half_float(light+0x62)));
    const float next_amount=divide(add((float)half(light+0x5e),
     mul(scalar((const uint8_t *)&second),(float)light[0x61])),100.0f);
    put_float(wave,next_rate);
    put_float(wave+8,next_amount);
    wave[0x12]=20;
    plan->draws=1;
   }
  }else{
   rate=half_float(light+0x5c);
   amount=divide((float)half(light+0x5e),100.0f);
  }
  put_float(wave+4,rate);
  put_float(wave+12,amount);
  /* Preserve the original separate subtract and add around the turn. */
  const float radians=add(add(mul(rate,0x1.1df46ap-6f),-0x1.921fb6p+1f),0x1.921fb6p+1f);
  const float phase=mul(divide(radians,0x1.921fb6p+2f),256);
  if(!isfinite(amount)||!isfinite(phase)||phase < -0x1p31f||phase >= 0x1p31f)
   return fail(s,0x2d7dec,(int)i,GH_LIGHT_UNSUPPORTED);
  wave[0x10]=(uint8_t)(wave[0x10]+(uint32_t)(int32_t)phase);
  plan->changed[i]=1;
 }
 return GH_LIGHT_OK;
}


static gh_light_status fog_region(gh_game_world_light *s,const gh_light_move_bindings *b,fog_plan *plan)
{
 const uint8_t *p=s->scalar;
 *plan=(fog_plan){.cached_area=word(p+0x16128),.cached_row=word(p+0x1612c)};
 if(!s->area.bytes)return GH_LIGHT_OK;
 if(!b||!b->player||!b->player->bytes||b->player->size<0xbc)
  return fail(s,0x2db6b0,0,GH_LIGHT_UNSUPPORTED);
 const uint8_t *areas=s->area.bytes;
 if(s->area.size<16||word(areas)>(s->area.size-16)/0x50)
  return fail(s,0x1f83e8,0,GH_LIGHT_BOUNDS);
 float point[3];
 memcpy(point,b->player->bytes+0xb0,sizeof(point));
 point[1]=add(point[1],.5f);
 /* FAR uses the first matching volume in authored order. */
 uint32_t area_count=word(areas);
 for(uint32_t i=0;i<area_count;i++){
  const uint8_t *area=areas+16+(size_t)i*0x50;
  int inside;
  gh_scene_at_status status=gh_scene_at_region_contains_001f83e8(area+0x20,point,&inside);
  if(status)return fail(s,0x1f83e8,(int)i,status==GH_AT_BOUNDS?GH_LIGHT_BOUNDS:GH_LIGHT_UNSUPPORTED);
  if(inside){plan->area=area[2];break;}
 }

 /* 2D76B0 keeps FAR area selection but skips fog lookup during a blend. */
 if(word(p+0x16284)&0x10u)return GH_LIGHT_OK;
 /* 2D8EB0 takes the active LI33 preset's 16-byte fog rows, whose ID
  * is the last word. Guest +16100 pointers are borrowed native slots. */
 uint32_t preset=word(p+0x16288);
 if(preset>=8)return fail(s,0x2d8eb0,(int)preset,GH_LIGHT_BOUNDS);
 const gh_bundle_entry *fog=&s->slots[preset];
 if(!fog->bytes)return GH_LIGHT_OK;
 if(fog->size<4||word(fog->bytes)>(fog->size-4)/16)
  return fail(s,0x2d8eb0,(int)preset,GH_LIGHT_BOUNDS);
 uint32_t fog_count=word(fog->bytes);
 if(!fog_count)return GH_LIGHT_OK;
 if(!plan->area){plan->cached_area=0;return GH_LIGHT_OK;}
 const uint8_t *rows=fog->bytes+4;
 if(plan->cached_area==plan->area){
  if(plan->cached_row>=fog_count)return fail(s,0x2d8eb0,(int)plan->cached_row,GH_LIGHT_BOUNDS);
  plan->fog=rows+(size_t)plan->cached_row*16;
  return GH_LIGHT_OK;
 }
 plan->cached_area=plan->area;
 for(uint32_t i=0;i<fog_count;i++){
  const uint8_t *row=rows+(size_t)i*16;
  if(word(row+12)==plan->area){plan->cached_row=i;plan->fog=row;break;}
 }
 return GH_LIGHT_OK;
}
int gh_game_world_light_class_002d74b8(uint16_t kind){return (kind>=0x100&&kind<=0x600)||kind==0xff01||kind==0xff02;}
static gh_light_status models(gh_game_world_light*s,const gh_room_vector*v,const gh_light_move_bindings*b,model_plan*plans){
 for(uint32_t i=0;i<v->count;i++){
  if(!b||!b->actor_view)return fail(s,0x2d74b8,(int)i,GH_LIGHT_UNSUPPORTED);
  uint32_t pc=0;gh_title_player_view view={0};gh_light_status e=b->actor_view(b->context,word((const uint8_t*)v->allocation.pointer+(size_t)i*4),&view,&pc);
  if(e)return fail(s,pc?pc:0x2d74b8,(int)i,e);
  if(!view.bytes||view.size<0x300)return fail(s,0x2d74b8,(int)i,GH_LIGHT_BOUNDS);
  uint8_t*p=view.bytes;uint16_t kind;memcpy(&kind,p+0x2fe,2);uint32_t flags=word(p+0x250);
  if(!gh_game_world_light_class_002d74b8(kind)||(flags&0x80008000u))continue;
  model_plan*q=plans+i;q->bytes=p;q->flags=flags|0x200000u;q->write_flags=1;
  if(flags&0x80000u)continue;
  /* Actual 2C3190: absent pointer68 means every group is visible. A
     positive guest token requires a separately recovered typed mask owner. */
  if(!b->scene_at||b->scene_at->field68)return fail(s,0x2c3190,(int)i,GH_LIGHT_UNSUPPORTED);
  q->write_area=1;q->area=0;
  if(!s->table.bytes)continue;
  if(kind>=0x500&&kind<=0x5ff)continue;
  if(view.size<0x4ac)return fail(s,0x2d7560,(int)i,GH_LIGHT_BOUNDS);
  if(word(p+0x4a8)&0x10000000u)continue;
  const uint8_t*table=s->table.bytes;size_t n=s->table.size;
  if(n<16||word(table)>(n-16)/0x50)return fail(s,0x1f83e8,(int)i,GH_LIGHT_BOUNDS);
  float point[3];memcpy(point,p+0xb0,12);point[1]=add(point[1],.5f);
  for(uint32_t j=word(table);j;j--){const uint8_t*r=table+16+(size_t)(j-1)*0x50;int inside;
   gh_scene_at_status ae=gh_scene_at_region_contains_001f83e8(r+0x20,point,&inside);
   if(ae)return fail(s,0x1f83e8,(int)i,ae==GH_AT_BOUNDS?GH_LIGHT_BOUNDS:GH_LIGHT_UNSUPPORTED);
   /* Original reverse traversal does not break: lower-index match wins. */
   if(inside)q->area=r[2];
  }
 }
 return GH_LIGHT_OK;
}

gh_light_status gh_game_set_background_0030e5c0(gh_boot_work*work,unsigned mode,uint8_t r,uint8_t g,uint8_t b){
 if(!work)return GH_LIGHT_ARGUMENT;if(mode>1)return GH_LIGHT_OK;
 uint8_t*p=(uint8_t*)work;uint64_t a,c;memcpy(&a,p+0x3e0,8);memcpy(&c,p+0x270,8);
 uint64_t bits=mode?0x16u:0x10u;a=(a&UINT64_C(0xffffffffffff8000))|bits;c=(c&UINT64_C(0xffffffffffff8000))|bits;
 if(mode)put(p+0x60c,(uint32_t)r|(uint32_t)g<<8|(uint32_t)b<<16);
 memcpy(p+0x3e0,&a,8);memcpy(p+0x270,&c,8);return GH_LIGHT_OK;
}

gh_light_status gh_game_world_light_restore_002d8e18(gh_game_world_light *s,const gh_boot_work *work,int16_t frames)
{
 if(!s||!s->constructed||!s->ready||!work)return GH_LIGHT_ARGUMENT;
 uint8_t *p=s->scalar;
 const uint32_t flags=word(p+0x16284);
 if(flags&0x10u)return GH_LIGHT_OK;
 if(word((const uint8_t *)work+0x5e4)&0x20000000u)frames=0;
 if(frames<0)return fail(s,0x2d8e18,frames,GH_LIGHT_UNSUPPORTED);
 p[0x16168]=0;
 put(p+0x16280,(uint32_t)frames<<16);
 put_float(p+0x1616c,frames?0.0f:1.0f);
 put(p+0x16284,(flags|0x10u)&~0x20u);
 return GH_LIGHT_OK;
}

typedef struct {
 float weight,channels[3][3];
 uint8_t rgb[3];
 uint16_t next;
} light_blend;

/* 2D7BBC uses the old counter for the quotient. 2D8C60 blends from
 * the current value each frame, with a separate integer RGB delta. */
static gh_light_status plan_blend(gh_game_world_light *s,light_blend *out)
{
 const uint8_t *p=s->scalar,*target=p+0x15d00;
 const int elapsed=(int16_t)half(p+0x16280),duration=(int16_t)half(p+0x16282);
 if(p[0x16168]||elapsed<0||duration<0||elapsed>duration)
  return fail(s,0x2d8c60,p[0x16168],GH_LIGHT_UNSUPPORTED);
 out->weight=duration?divide((float)elapsed,(float)duration):scalar(p+0x1616c);
 if(!isfinite(out->weight)||(!duration&&out->weight!=1.0f))
  return fail(s,0x2d8c60,duration,GH_LIGHT_UNSUPPORTED);
 out->next=(uint16_t)(elapsed+(duration!=0));
 for(unsigned i=0;i<3;i++){
  for(unsigned j=0;j<3;j++){
   const unsigned offset=i*16+j*4;
   const float value=scalar(p+0x30+offset);
   out->channels[i][j]=add(value,mul(add(scalar(target+offset),-value),out->weight));
   if(!isfinite(out->channels[i][j]))return fail(s,0x2d8c60,(int)offset,GH_LIGHT_UNSUPPORTED);
  }
  const int delta=(int)target[0x30+i]-(int)p[i];
  out->rgb[i]=(uint8_t)(p[i]+(int)mul((float)delta,out->weight));
 }
 return GH_LIGHT_OK;
}

static void apply_blend(uint8_t *p,const light_blend *blend)
{
 memcpy(p+0x16280,&blend->next,2);
 put_float(p+0x1616c,blend->weight);
 for(unsigned i=0;i<3;i++)memcpy(p+0x30+i*16,blend->channels[i],12);
 memcpy(p,blend->rgb,3);
}

gh_light_status gh_game_world_light_move_native_002d7560(gh_game_world_light*s,gh_boot_work*work,const gh_room_pools*pools,const gh_light_move_bindings*b,gh_camera_numeric_policy policy){
 if(!s||!s->constructed||!work)return GH_LIGHT_ARGUMENT;s->frontier=0;s->detail=0;
 uint8_t*p=s->scalar;const uint8_t*w=(const uint8_t*)work;
 if((word(w+0x5d8)&0x4000u)||(word(w+0x5e0)&0x80000u))return GH_LIGHT_OK;
 if(!s->ready)return GH_LIGHT_ARGUMENT;
 if(policy!=GH_CAMERA_NATIVE_BINARY32_REFERENCE)return fail(s,0x2d7560,0,GH_LIGHT_UNSUPPORTED);

 const int fading=(word(p+0x16284)&0x10u)!=0;
 const gh_room_vector*objects;gh_room_pool_status ps=gh_room_registry_view(pools,0x754c58,&objects);
 if(ps)return fail(s,0x2d7560,ps,GH_LIGHT_ARGUMENT);
 if(objects->count&&(!b||!b->actor_view))return fail(s,0x2d74b8,0,GH_LIGHT_UNSUPPORTED);
 for(unsigned i=0;i<256;i++)if(word(p+0x80+i*0x70+4))return fail(s,0x2d7560,(int)i,GH_LIGHT_UNSUPPORTED);
 size_t count=word(p+0x78);if(count>256)return fail(s,0x2d8ff8,0,GH_LIGHT_BOUNDS);
 /* Prepare fog and model writes before committing the supported invocation. */
 model_plan*plans=objects->count?calloc(objects->count,sizeof(*plans)):NULL;
 if(objects->count&&!plans)return fail(s,0x2d7560,0,GH_LIGHT_MEMORY);
 float target[5]={scalar(p+0x10),scalar(p+0x14),(float)p[4],(float)p[5],(float)p[6]},next[5];
 fenv_t saved;if(feholdexcept(&saved)){free(plans);return fail(s,0x2d7560,0,GH_LIGHT_UNSUPPORTED);}if(fesetround(FE_TONEAREST)){fesetenv(&saved);free(plans);return fail(s,0x2d7560,0,GH_LIGHT_UNSUPPORTED);}
 fog_plan fog;
 wave_plan wave;
 memset(wave.changed,0,sizeof(wave.changed));
 wave.draws=0;
 gh_light_status status=fog_region(s,b,&fog);
 if(!status)status=models(s,objects,b,plans);
 light_blend blend={0};
 gh_game_world_light *selected=NULL;
 if(!status&&fading)status=plan_blend(s,&blend);
 if(!status&&fading&&blend.weight>=1.0f){
  /* Only the final tick needs speculative dense records. Their waves
   * consume the same world MT, after the original select and filter. */
  if(!b||!b->filters||!b->filters->ready)status=fail(s,0x2a2818,0,GH_LIGHT_UNSUPPORTED);
  else if(!(selected=malloc(sizeof(*selected))))status=fail(s,0x2d8408,0,GH_LIGHT_MEMORY);
  else{
   *selected=*s;
   apply_blend(selected->scalar,&blend);
   status=gh_game_world_light_select_002d8408(selected,0,b->parts);
   count=word(selected->scalar+0x78);
  }
 }
 if(!status)status=animate_waves(selected?selected:s,count,b,&wave);
 if(status){
  if(selected)fail(s,selected->frontier?selected->frontier:0x2d8408,selected->detail,status);
  (void)fesetenv(&saved);free(selected);free(plans);return status;
 }
 if(fog.fog){
  target[0]=scalar(fog.fog+4);target[1]=scalar(fog.fog+8);
  for(unsigned i=0;i<3;i++)target[2+i]=(float)fog.fog[i];
 }
 int valid=1;if(!fading)for(unsigned i=0;i<5;i++){next[i]=add(mul(scalar(p+0x16150+4*i),.96f),mul(target[i],.04f));if(!isfinite(next[i]))valid=0;}
 int restore=fesetenv(&saved);if(!valid||restore){free(selected);free(plans);return fail(s,0x2d7560,0,GH_LIGHT_UNSUPPORTED);}
 /* 30E5C0 samples the pre-blend bytes. No host writes before preflight. */
 const uint8_t red=p[0],green=p[1],blue=p[2];
 if(selected){
  if(gh_scene_filter_select_002a2818(b->filters,0,NULL)){
   free(selected);free(plans);return fail(s,0x2a2818,0,GH_LIGHT_UNSUPPORTED);
  }
  *s=*selected;free(selected);
  put(p+0x16284,word(p+0x16284)&~0x10u);
 }else if(fading)apply_blend(p,&blend);
 put(p+0x16124,fog.area);put(p+0x16128,fog.cached_area);put(p+0x1612c,fog.cached_row);
 if(!fading)memcpy(p+0x16150,next,sizeof(next));
 put(p+0x16138,255);put(p+0x16134,0);put(p+0x16140,255);put(p+0x1613c,255);
 for(uint32_t i=0;i<objects->count;i++){model_plan*q=plans+i;if(q->write_flags)put(q->bytes+0x250,q->flags);if(q->write_area)q->bytes[0x2cc]=q->area;}free(plans);
 for(unsigned i=0;i<count&&i<GH_WORLD_LIGHT_WAVE_SLOTS;i++)
  if(wave.changed[i])memcpy(p+0x7080+(size_t)i*GH_WORLD_LIGHT_WAVE_BYTES,
   wave.wave[i],GH_WORLD_LIGHT_WAVE_BYTES);
 if(wave.draws)*b->world_random=wave.rng;
 gh_game_set_background_0030e5c0(work,1,red,green,blue);
 put(p+0x16144,word(p+0x16138));put(p+0x16148,word(p+0x1613c));put(p+0x1614c,word(p+0x16140));
 return GH_LIGHT_OK;
}
gh_light_status gh_game_world_light_move_002d7560(gh_game_world_light*s,gh_boot_work*w,const gh_room_pools*p,gh_camera_numeric_policy policy){return gh_game_world_light_move_native_002d7560(s,w,p,NULL,policy);}
