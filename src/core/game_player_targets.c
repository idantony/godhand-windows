#include "game_player_targets.h"
#include "game_player_pickup.h"
#include "game_om359.h"
#include "game_om31f.h"
#include "game_om35ef.h"
#include "game_scene_at_geometry.h"
#include "game_camera.h"
#include "game_actor_inverse.h"
#include "game_action_button_set.h"
#include <string.h>
#include <math.h>
#include <fenv.h>
static uint32_t w(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static unsigned half(const uint8_t*p){return p[0]|(unsigned)p[1]<<8;}
static float number(uint32_t n){float f;memcpy(&f,&n,4);return f;}
static float add(float a,float b){volatile float n=a+b;return n;}
static float sub(float a,float b){volatile float n=a-b;return n;}
static float mul(float a,float b){volatile float n=a*b;return n;}
static float divide(float a,float b){volatile float n=a/b;return n;}
static gh_player_target_status fail(uint32_t*f,uint32_t pc,gh_player_target_status e){if(f)*f=pc;return e;}
static const uint8_t*elf_span(const void*image,size_t n,uint32_t address,size_t bytes){const uint8_t*p=image;if(!p||n<52||memcmp(p,"\177ELF\1\1\1",7)||half(p+18)!=8||half(p+42)!=32)return NULL;uint32_t ph=w(p+28);unsigned count=half(p+44);if(count>128||ph>n||(size_t)count*32>n-ph)return NULL;for(unsigned i=0;i<count;i++){const uint8_t*h=p+ph+i*32;uint32_t base=w(h+8),size=w(h+16),off=w(h+4);if(w(h)!=1||address<base||(uint64_t)address+bytes>(uint64_t)base+size)continue;uint64_t o=(uint64_t)off+address-base;if(o>n||bytes>n-o)return NULL;return p+(size_t)o;}return NULL;}
static int constants(const void*elf,size_t size,float*t){const uint8_t*p=elf_span(elf,size,0x45ea08,76);if(!p)return 0;for(unsigned i=0;i<19;i++){t[i]=number(w(p+i*4));if(!isfinite(t[i]))return 0;}return 1;}
/* Actual SDK3A1648 float atan. Coefficients are read from original image. */
static float atan_sdk(float input,const float*t){uint32_t bits;memcpy(&bits,&input,4);uint32_t magnitude=bits&0x7fffffffu;if(magnitude>0x7f800000)return add(input,input);if(magnitude>0x507fffff)return bits&0x80000000u?sub(-t[3],t[7]):add(t[3],t[7]);float x=input;int id=-1;if(magnitude<0x3ee00000){if(magnitude<=0x30ffffff)return input;}else{x=fabsf(x);if(magnitude<0x3f980000){if(magnitude<0x3f300000){id=0;x=divide(sub(add(x,x),1),add(x,2));}else{id=1;x=divide(sub(x,1),add(x,1));}}else if(magnitude<0x401c0000){id=2;x=divide(sub(x,1.5f),add(mul(x,1.5f),1));}else{id=3;x=divide(-1,x);}}
 float z=mul(x,x),q=mul(z,z),even=t[18];for(int i=16;i>=8;i-=2)even=add(t[i],mul(q,even));even=mul(z,even);float odd=t[17];for(int i=15;i>=9;i-=2)odd=add(t[i],mul(q,odd));odd=mul(q,odd);float sum=add(even,odd);if(id<0)return sub(x,mul(x,sum));float result=sub(t[id],sub(sub(mul(x,sum),t[id+4]),x));return bits&0x80000000u?-result:result;
}
static gh_player_target_status angle(const float *table, const float *from, const float *to,
                                    float heading, float limit, int coincident_is_zero, float *out)
{
    if (!isfinite(heading) || !isfinite(limit) || limit < 0) return GH_PLAYER_TARGET_NUMERIC;
    for (unsigned k = 0; k < 3; k++)
        if (!isfinite(from[k]) || !isfinite(to[k])) return GH_PLAYER_TARGET_NUMERIC;
    const float x = sub(to[0], from[0]), z = sub(to[2], from[2]);
    if (!isfinite(x) || !isfinite(z)) return GH_PLAYER_TARGET_NUMERIC;
    if (coincident_is_zero && x == 0 && z == 0) {
        *out = 0;
        return GH_PLAYER_TARGET_OK;
    }
    float bearing;
    if (z == 0) bearing = number(x <= 0 ? 0xbfc90fdb : 0x3fc90fdb);
    else {
        bearing = atan_sdk(divide(x, z), table);
        if (z < 0) bearing = sub(bearing, number(0x40490fdb));
    }
    float delta = sub(bearing, heading);
    if (delta > number(0x40490fdb)) delta = sub(delta, number(0x40c90fdb));
    if (delta < number(0xc0490fdb)) delta = add(delta, number(0x40c90fdb));
    const float sign = delta > 0 ? 1 : -1;
    const float absolute = delta > 0 ? delta : -delta;
    const float result = mul(absolute <= limit ? absolute : limit, sign);
    if (!isfinite(result)) return GH_PLAYER_TARGET_NUMERIC;
    *out = result;
    return GH_PLAYER_TARGET_OK;
}

static gh_player_target_status read_angle(const void *elf, size_t size, const float *from,
                                        const float *to, float heading, float limit,
                                        int coincident_is_zero, float *out, uint32_t *frontier)
{
    if (frontier) *frontier = 0;
    if (!from || !to || !out) return GH_PLAYER_TARGET_ARGUMENT;
    float table[19];
    if (!constants(elf, size, table)) return fail(frontier, 0x3a1648, GH_PLAYER_TARGET_ARGUMENT);
    fenv_t env;
    if (feholdexcept(&env)) return GH_PLAYER_TARGET_NUMERIC;
    if (fesetround(FE_TONEAREST)) {
        (void)fesetenv(&env);
        return GH_PLAYER_TARGET_NUMERIC;
    }
    float value;
    gh_player_target_status status = angle(table, from, to, heading, limit, coincident_is_zero, &value);
    if (fesetenv(&env)) return GH_PLAYER_TARGET_NUMERIC;
    if (status) return fail(frontier, coincident_is_zero ? 0x2da038 : 0x2da2d0, status);
    *out = value;
    return GH_PLAYER_TARGET_OK;
}

gh_player_target_status gh_player_target_angle_002da038(const void *elf, size_t size,
    const float *from, const float *to, float heading, float limit, float *out, uint32_t *frontier)
{
    return read_angle(elf, size, from, to, heading, limit, 1, out, frontier);
}

gh_player_target_status gh_player_target_inside_arc_002da2d0(const void *elf, size_t size,
    const float *from, const float *to, float heading, float limit, int *inside, uint32_t *frontier)
{
    if (!inside) return fail(frontier, 0x2da2d0, GH_PLAYER_TARGET_ARGUMENT);
    float delta;
    gh_player_target_status status = read_angle(elf, size, from, to, heading, limit, 0, &delta, frontier);
    if (!status) *inside = fabsf(delta) < limit;
    return status;
}
static int point(const gh_title_player_view*v,float*out){if(!v->bytes||!v->alias_f0||(uintptr_t)v->alias_f0<(uintptr_t)v->bytes||(uintptr_t)v->alias_f0-(uintptr_t)v->bytes>v->size||12>v->size-((uintptr_t)v->alias_f0-(uintptr_t)v->bytes))return 0;memcpy(out,v->alias_f0,12);for(unsigned k=0;k<3;k++)if(!isfinite(out[k]))return 0;return 1;}
/* The three target consumers use the same +68 position virtual. 359
 * returns a height-clamped point on the active shape of the selected arm. */
static gh_player_target_status object_target_position(const gh_player_target_bindings *b,
 uint32_t handle,const gh_title_player_view *view,float position[3],uint32_t call_pc,uint32_t *frontier)
{
 const uint8_t *method=elf_span(b->elf,b->elf_bytes,view->original_vtable214+0x68,8);
 if(!method||half(method))return fail(frontier,call_pc,GH_PLAYER_TARGET_UNSUPPORTED);
 const int press=w(method+4)==0x195850&&view->original_vtable214==0x424b68;
 const int lever=w(method+4)==0x1a50f8&&view->original_vtable214==0x427230;
 if((lever||press||(w(method+4)==0x1aa058&&view->original_vtable214==0x427cf0))&&b->pools&&handle){
  for(size_t i=0;i<b->pools->object_slots;i++){
   const gh_room_object_binding *slot=b->pools->objects+i;
   if(slot->handle!=handle||slot->kind!=GH_ROOM_OBJECT_OM||!slot->object||!slot->owner)continue;
   gh_om_object *arm=slot->object;
   if(arm->view.bytes!=view->bytes||arm->view.size!=view->size||arm->view.alias_f0!=view->alias_f0||
      arm->handle!=handle||!arm->initialization)break;
   if(lever){
    const gh_om_factory *owner=NULL;
    if(gh_om34f_registered_owner(&arm->initialization->model,&owner)!=arm||owner!=slot->owner)break;
    float point34f[3];memcpy(point34f,view->bytes+0x780,12);
    for(unsigned j=0;j<3;j++)if(!isfinite(point34f[j]))return fail(frontier,0x1a50f8,GH_PLAYER_TARGET_NUMERIC);
    memcpy(position,point34f,12);
    return GH_PLAYER_TARGET_OK;
   }
   if(press?arm->source.type!=0x31f:arm->runtime_kind!=0x359)break;
   if(press){
    gh_om_init_state *state=arm->initialization;
    const gh_om_factory *owner=NULL;
    if(gh_om31f_registered_owner(&state->model,&owner)!=arm||owner!=slot->owner)break;
    if(gh_om31f_target_position_00195850(state,b->player,position))
     return fail(frontier,state->frontier?state->frontier:0x195850,GH_PLAYER_TARGET_UNSUPPORTED);
    return GH_PLAYER_TARGET_OK;
   }
   gh_om359_state *state=(gh_om359_state *)arm->initialization;
   const gh_om_factory *owner=NULL;
   if(gh_om359_registered_owner(&state->common.model,&owner)!=arm||owner!=slot->owner)break;
   if(gh_om359_target_position_001aa058(state,b->player,position))
    return fail(frontier,state->common.frontier?state->common.frontier:0x1aa058,GH_PLAYER_TARGET_UNSUPPORTED);
   return GH_PLAYER_TARGET_OK;
  }
  return fail(frontier,w(method+4),GH_PLAYER_TARGET_UNSUPPORTED);
 }
 const uint8_t *data=elf_span(b->elf,b->elf_bytes,view->original_vtable214+0x80,8);
 if(w(method+4)!=0x2a93a8||!data||half(data)||w(data+4)!=0x2a9458)
  return fail(frontier,call_pc,GH_PLAYER_TARGET_UNSUPPORTED);
 return point(view,position)?GH_PLAYER_TARGET_OK:
    fail(frontier,call_pc==0x124e68?0x2a93a8:0x2a9458,GH_PLAYER_TARGET_ARGUMENT);
}
static float distance(const float*a,const float*b){float x=sub(a[0],b[0]),y=sub(a[1],b[1]),z=sub(a[2],b[2]);return add(add(mul(x,x),mul(y,y)),mul(z,z));}
/* 12A6B4 indexes the 87-entry jump table before 1D07E0 reads
 * availability. A skipped item is different from an unknown branch. */
gh_pickup_branch gh_player_pickup_kind_0012a610(const gh_player_target_bindings *b, unsigned kind)
{
  if (kind < 0x361 || kind - 0x361 >= 0x57)
    return GH_PICKUP_SKIP;
  const uint8_t *slot = elf_span(b->elf, b->elf_bytes, 0x41cec0u + 4u * (kind - 0x361), 4);
  if (!slot)
    return GH_PICKUP_UNKNOWN;
  switch (w(slot)) {
  case 0x12a6dc:
    return GH_PICKUP_TEST;
  case 0x12a8a4:
    return GH_PICKUP_SKIP;
  default:
    return GH_PICKUP_UNKNOWN;
  }
}

static gh_player_target_status query(const gh_player_target_bindings*b,int kind,gh_player_target*out,uint32_t*f){const gh_room_vector*v=NULL;if(!b->pools||gh_room_registry_view(b->pools,0x754c58,&v)||!v||v->count>v->capacity||(v->count&&!v->allocation.pointer))return fail(f,0x129cc8,GH_PLAYER_TARGET_ARGUMENT);gh_player_target selected={0};if(!v->count){*out=selected;return GH_PLAYER_TARGET_OK;}if(!b->resolve)return fail(f,kind==0?0x12a610:kind==1?0x12b328:0x129cc8,GH_PLAYER_TARGET_UNSUPPORTED);float origin[4],matrix[16],local[3]={0,0,kind==1?.8f:0},player_point[3],table[19];for(unsigned k=0;k<16;k++){matrix[k]=number(w(b->player->bytes+0x80+k*4));if(!isfinite(matrix[k]))return fail(f,0x30a2b0,GH_PLAYER_TARGET_NUMERIC);}if(!point(b->player,player_point))return fail(f,0x2db6b0,GH_PLAYER_TARGET_ARGUMENT);if(gh_scene_at_apply_world_001508d8(matrix,local,origin))return fail(f,0x30a2b0,GH_PLAYER_TARGET_NUMERIC);int have_constants=0;float nearest=2.25f;
 for(uint32_t i=0;i<v->count;i++){uint32_t handle=w((const uint8_t*)v->allocation.pointer+i*4);gh_title_player_view candidate={0};gh_player_target_status e=b->resolve(b->context,handle,&candidate,f);if(e)return e;if(!candidate.bytes||candidate.size<0x300)return fail(f,kind==0?0x12a610:kind==1?0x12b328:0x129cc8,GH_PLAYER_TARGET_ARGUMENT);uint32_t flags=w(candidate.bytes+0x250);if(flags&0x80008000u)continue;unsigned id=half(candidate.bytes+0x2fe);if(id<0x300||id>=0x500)continue;
  if(kind==2){
   if(id!=0x364)continue;
   if(candidate.size!=0x680||candidate.original_vtable214!=0x4282f0)
    return fail(f,0x1b1620,GH_PLAYER_TARGET_ARGUMENT);
   if(w(candidate.bytes+0x600))continue;
   if(b->player->size<0x6a4)return fail(f,0x129cc8,GH_PLAYER_TARGET_ARGUMENT);
   if(w(b->player->bytes+0x6a0))break;
   float inverse[16],position[3],relative[4];
   uint32_t pc=0;
   if(gh_actor_matrix_inverse_00147568(matrix,inverse,GH_STATIC_BINARY32_REFERENCE,&pc))
    return fail(f,pc?pc:0x147568,GH_PLAYER_TARGET_NUMERIC);
   if(!point(&candidate,position)||gh_scene_at_apply_world_001508d8(inverse,position,relative))
    return fail(f,0x30a2b0,GH_PLAYER_TARGET_NUMERIC);
   if(relative[0]>=-0.5f&&relative[0]<=0.5f&&relative[1]>=-0.5f&&relative[1]<=1.5f&&
      relative[2]>=-0.5f&&relative[2]<=2.0f){
    const uint8_t *player=b->player->bytes;
    if(b->player->size<0x15f8||!b->init)return fail(f,0x2dba00,GH_PLAYER_TARGET_ARGUMENT);
    if((int16_t)half(player+0x54a)>0&&!(w(player+0x15f4)&0x400000u)&&
       (int32_t)w(b->init->enemies+0x514)<1&&!b->init->enemies[0x53c]){
     if(!b->actions)return fail(f,0x2dba00,GH_PLAYER_TARGET_UNSUPPORTED);
     const gh_action_set_request request={.priority=11,.life=3,.callback_id=0x2dba88};
     int emitted;
     unsigned slot;
     if(gh_action_button_set_001f7858(b->actions,&request,&emitted,&slot,&pc))
      return fail(f,pc?pc:0x1f7858,GH_PLAYER_TARGET_UNSUPPORTED);
    }
    break;
   }
   continue;
  }
  if (kind == 0) {
    const gh_pickup_branch branch = gh_player_pickup_kind_0012a610(b, id);
    if (branch == GH_PICKUP_SKIP)
      continue;
    if (branch != GH_PICKUP_TEST)
      return fail(f, 0x12a6d4, GH_PLAYER_TARGET_UNSUPPORTED);
    if (candidate.size < 0x666)
      return fail(f, 0x1d07e0, GH_PLAYER_TARGET_ARGUMENT);
    if (!candidate.bytes[0x664])
      continue;
  } else {
    if (candidate.size < 0x5b4)
      return fail(f, 0x1b79d0, GH_PLAYER_TARGET_ARGUMENT);
    if (!(w(candidate.bytes + 0x5b0) & 8) || b->player->bytes[0x2f4] != 0)
      continue;
  }
  float target[3];if(!point(&candidate,target))return fail(f,0x1f7eb0,GH_PLAYER_TARGET_ARGUMENT);float squared=distance(origin,target);if(!isfinite(squared))return fail(f,0x1f7eb0,GH_PLAYER_TARGET_NUMERIC);if(squared>(kind==0?4:nearest))continue;float height=kind==0?sub(target[1],player_point[1]):fabsf(sub(player_point[1],target[1]));int lifted=kind==0&&candidate.bytes[0x665];if(lifted)height=sub(height,1);if(kind==0?(height>1.7f||height<-.5f):(height>.5f))continue;
  if(kind==1||lifted){if(!have_constants){if(!constants(b->elf,b->elf_bytes,table))return fail(f,0x3a1648,GH_PLAYER_TARGET_ARGUMENT);have_constants=1;}float delta;e=angle(table,player_point,target,number(w(b->player->bytes+0x104)),number(0x40490fdb),1,&delta);if(e)return fail(f,0x2da038,e);if(fabsf(delta)>(kind==0?number(0x3f060a92):number(0x3f860a92)))continue;}
  if(!b->actors)return fail(f,0x131e10,GH_PLAYER_TARGET_ARGUMENT);gh_scene_ray_request ray={.mask=7,.flags=kind==0?0x18:0x10};if(kind==0)memcpy(ray.from,player_point,12);else memcpy(ray.from,b->player->bytes+0x490,12);memcpy(ray.to,target,12);ray.from[1]=add(ray.from[1],.5f);ray.to[1]=add(ray.to[1],.5f);ray.from[3]=ray.to[3]=1;int hit;gh_scene_ray_status r=gh_scene_ray_query_00131e10(b->actors,&ray,&hit,f);if(r)return r==GH_RAY_UNSUPPORTED?GH_PLAYER_TARGET_UNSUPPORTED:GH_PLAYER_TARGET_CALLEE;if(hit)continue;selected=(gh_player_target){handle,candidate};if(kind==0){*out=selected;return GH_PLAYER_TARGET_OK;}nearest=squared;
 }*out=selected;return GH_PLAYER_TARGET_OK;}
/* Same original2DDAB0 leaf, independent of the caller's C++ class. */
gh_player_target_status gh_ground_weapon_from_002ddab0(const gh_player_target_bindings *b,
                                                       const float origin[3], float max_range_sq,
                                                       int pickup, gh_player_target *found, float target[3],
                                                       uint32_t *frontier)
{
  if (frontier)
    *frontier = 0;
  const gh_room_vector *registry;
  if (!b || !origin || !found || !target || !frontier || !b->pools || !b->resolve ||
      !isfinite(max_range_sq) || max_range_sq < 0 || (pickup != 0 && pickup != 1) ||
      gh_room_registry_view(b->pools, 0x754c58, &registry) || registry->count > registry->capacity ||
      (registry->count && !registry->allocation.pointer))
    return fail(frontier, 0x2ddab0, GH_PLAYER_TARGET_ARGUMENT);
  for (unsigned k = 0; k < 3; k++)
    if (!isfinite(origin[k]))
      return fail(frontier, 0x2ddab0, GH_PLAYER_TARGET_NUMERIC);
  *found = (gh_player_target){0};
  for (uint32_t i = 0; i < registry->count; i++) {
    const uint32_t handle = w((const uint8_t *)registry->allocation.pointer + i * 4);
    gh_title_player_view view = {0};
    uint32_t pc = 0;
    if (b->resolve(b->context, handle, &view, &pc))
      return fail(frontier, pc ? pc : 0x2ddab0, GH_PLAYER_TARGET_UNSUPPORTED);
    if (!view.bytes || view.size < 0x300)
      return fail(frontier, 0x2ddab0, GH_PLAYER_TARGET_NUMERIC);
    uint8_t *object = view.bytes;
    const unsigned kind = half(object + 0x2fe);
    if (w(object + 0x250) & 0x80008000u)
      continue;
    if (kind != 0x361 && kind != 0x362 && kind != 0x363 && kind != 0x368 && kind != 0x379 &&
        kind != 0x380 && kind != 0x3af && kind != 0x3b7)
      continue;
    if (view.size < 0x670)
      return fail(frontier, 0x1d07e0, GH_PLAYER_TARGET_NUMERIC);
    if (!object[0x664])
      continue;
    if (!pickup) {
      const float timer = number(w(object + 0x66c));
      if (!isfinite(timer))
        return fail(frontier, 0x1d0ae0, GH_PLAYER_TARGET_NUMERIC);
      if (timer > 0)
        continue;
    }
    if (!point(&view, target))
      return fail(frontier, 0x1f7eb0, GH_PLAYER_TARGET_NUMERIC);
    fenv_t env;
    if (feholdexcept(&env))
      return fail(frontier, 0x1f7eb0, GH_PLAYER_TARGET_CALLEE);
    if (fesetround(FE_TOWARDZERO)) {
      (void)fesetenv(&env);
      return fail(frontier, 0x1f7eb0, GH_PLAYER_TARGET_CALLEE);
    }
    const float x = sub(origin[0], target[0]), z = sub(origin[2], target[2]);
    const float range = add(mul(x, x), mul(z, z)), height = sub(origin[1], target[1]);
    gh_scene_ray_request ray = {.mask = 7,
                                .segmented = 1,
                                .from = {origin[0], add(origin[1], .5f), origin[2], 1},
                                .to = {target[0], add(target[1], .5f), target[2], 1}};
    if (fesetenv(&env) || !isfinite(range) || !isfinite(height))
      return fail(frontier, 0x1f7eb0, GH_PLAYER_TARGET_CALLEE);
    if (range > max_range_sq || height < -.5f || height > 1.7f)
      continue;
    int hit;
    if (gh_scene_ray_query_00131e10(b->actors, &ray, &hit, &pc))
      return fail(frontier, pc ? pc : 0x131e10, GH_PLAYER_TARGET_UNSUPPORTED);
    if (!hit) {
      found->handle = handle;
      found->view = view;
      return GH_PLAYER_TARGET_OK;
    }
  }
  return GH_PLAYER_TARGET_OK;
}

static gh_player_target_status enter_query(const gh_player_target_bindings*b,int kind,gh_player_target*out,uint32_t*f){if(f)*f=0;if(!b||!out||!b->player||!b->player->bytes||b->player->size<0x4a0)return GH_PLAYER_TARGET_ARGUMENT;fenv_t env;if(feholdexcept(&env))return GH_PLAYER_TARGET_NUMERIC;if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_PLAYER_TARGET_NUMERIC;}gh_player_target result;gh_player_target_status e=query(b,kind,&result,f);if(fesetenv(&env))return GH_PLAYER_TARGET_NUMERIC;if(!e)*out=result;return e;}
gh_player_target_status gh_player_pickup_target_0012a610(const gh_player_target_bindings*b,gh_player_target*out,uint32_t*f){return enter_query(b,0,out,f);}
gh_player_target_status gh_player_interact_target_0012b328(const gh_player_target_bindings*b,gh_player_target*out,uint32_t*f){return enter_query(b,1,out,f);}
gh_player_target_status gh_player_small_object_gate_00129cc8(const gh_player_target_bindings*b,uint32_t*f){gh_player_target unused;return enter_query(b,2,&unused,f);}

/* 447BA0/447D48 +6C call 2A93A8 -> +84 (2A9458, alias F0).
 * Their +E4 is 28FE50 (false), not the 26F318 downed-state check. */
int gh_enemy_target_is_3031(const gh_title_player_view *view)
{
  if (!view || !view->bytes || (view->size != 0x1570 && view->size != 0x15b0))
    return 0;
  unsigned kind = half(view->bytes + 0x2fe);
  return ((kind == 0x230 && view->size == 0x1570 && view->original_vtable214 == 0x447ba0) ||
          ((kind == 0x231 || kind == 0x232) && view->size == 0x15b0 && view->original_vtable214 == 0x447d48)) &&
         w(view->bytes + 0x214) == view->original_vtable214 && w(view->bytes + 0x564) == kind;
}

gh_player_target_status gh_enemy_target_position_00275978(const gh_title_player_view *view,float out[3])
{
 if(!view||!out||view->original_vtable214!=0x4479c8||view->size<0x168c)
  return GH_PLAYER_TARGET_UNSUPPORTED;
 if(!point(view,out))return GH_PLAYER_TARGET_ARGUMENT;
 if(view->bytes+0x1680!=view->alias_f0)memcpy(view->bytes+0x1680,out,12);
 unsigned kind=w(view->bytes+0x564);
 if(kind==0x264||kind==0x265||kind==0x26a)return GH_PLAYER_TARGET_UNSUPPORTED;
 return GH_PLAYER_TARGET_OK;
}

/* EM64 compares the horizontal squared distance to parts 4 and 37.
 * Keep the root height. Strict OLT selects part 4 when distances tie. */
gh_player_target_status gh_enemy_target_position_bound(const gh_player_target_bindings *b,
 const gh_title_player_view *view,float out[3])
{
 if(gh_enemy_target_is_3031(view))
  return out && point(view,out) ? GH_PLAYER_TARGET_OK : GH_PLAYER_TARGET_ARGUMENT;
 if(!b||!b->enemy_joint||!view||!view->bytes||view->size<0x168c||!out||
    view->original_vtable214!=0x4479c8||
    (w(view->bytes+0x564)!=0x264&&w(view->bytes+0x564)!=0x265&&w(view->bytes+0x564)!=0x26a))
  return gh_enemy_target_position_00275978(view,out);
 float player[3],selected[3];
 if(!b->player||!point(b->player,player)||!point(view,selected))return GH_PLAYER_TARGET_ARGUMENT;
 /* 275AC0: EM65 takes part 2 in X/Z and preserves the actor root Y.
  * A linked 744 actor has a separate part-3 comparison at 275B20;
  * retain that frontier until its typed owner can be resolved. */
 if (w(view->bytes + 0x564) == 0x265) {
   if (w(view->bytes + 0x744))
     return GH_PLAYER_TARGET_UNSUPPORTED;
   if (view->bytes[0x2b4] > 2) {
     float joint[3];
     gh_player_target_status status = b->enemy_joint(b->context, view, 2, joint);
     if (status)
       return status;
     if (!isfinite(joint[0]) || !isfinite(joint[2]) || !isfinite(selected[1]))
       return GH_PLAYER_TARGET_NUMERIC;
     selected[0] = joint[0];
     selected[2] = joint[2];
   }
   memcpy(view->bytes + 0x1680, selected, sizeof(selected));
   memcpy(out, selected, sizeof(selected));
   return GH_PLAYER_TARGET_OK;
 }
 /* 275BAC uses the head, then any flagged arm targets in order.
  * The later valid point replaces the earlier one regardless of distance. */
 if(w(view->bytes+0x564)==0x26a){
  if(view->size<0x16d4)return GH_PLAYER_TARGET_ARGUMENT;
  const uint32_t flags=w(view->bytes+0x16d0);
  const unsigned count=view->bytes[0x2b4];
  unsigned index=count>16?16:0;
  if((flags&0x1000000u)&&count>9)index=9;
  if((flags&0x2000000u)&&count>14)index=14;
  if(index){
   gh_player_target_status status=b->enemy_joint(b->context,view,index,selected);
   if(status)return status;
   selected[1]=player[1];
   if(!isfinite(selected[0])||!isfinite(selected[2]))return GH_PLAYER_TARGET_NUMERIC;
  }
  memcpy(view->bytes+0x1680,selected,sizeof(selected));
  memcpy(out,selected,sizeof(selected));
  return GH_PLAYER_TARGET_OK;
 }
 float best=number(w(view->bytes+0x618));
 for(unsigned i=0;i<2;++i){
  const unsigned index=i?37:4;
  if(view->bytes[0x2b4]<=index)continue;
  float joint[3];
  gh_player_target_status status=b->enemy_joint(b->context,view,index,joint);
  if(status)return status;
  const float dx=sub(player[0],joint[0]),dz=sub(player[2],joint[2]);
  const float d=add(mul(dx,dx),mul(dz,dz));
  if(!isfinite(d)||!isfinite(joint[1]))return GH_PLAYER_TARGET_NUMERIC;
  if(!i||d<best){selected[0]=joint[0];selected[2]=joint[2];best=d;}
 }
 memcpy(view->bytes+0x1680,selected,sizeof(selected));
 memcpy(out,selected,sizeof(selected));
 return GH_PLAYER_TARGET_OK;
}

static int om_class_001b7a78(unsigned id,uint32_t item)
{
 if(item==0x9c3)return 0;
 if(item!=0xffff)return 1;
 return (id>=0x301&&id<=0x302)||(id>=0x309&&id<=0x30c)||id==0x325||
  (id>=0x32a&&id<=0x32c)||(id>=0x32e&&id<=0x32f)||id==0x332||id==0x33d||
  (id>=0x33f&&id<=0x345)||(id>=0x347&&id<=0x348)||(id>=0x400&&id<=0x402)||
  (id>=0x410&&id<=0x411)||(id>=0x418&&id<=0x41a)||id==0x41f||id==0x42e;
}

int gh_player_target_object_eligible_001b79e0(const gh_title_player_view *view)
{
 if(!view||!view->bytes||view->size<0x5bc)return 0;
 const uint8_t *p=view->bytes;
 const uint32_t flags=w(p+0x5b8);
 if((w(p+0x5b0)&2u)||(flags&0x2000u))return 0;
 const unsigned kind=half(p+0x2fe);
 return (flags&0x100u)||(om_class_001b7a78(kind,w(p+0x560))&&
  !(kind>=0x3da&&kind<=0x3dd)&&kind!=0x3ea);
}

/* 291010 and 125B84 both cast at Y+1. The latter must also test the
 * other winding, including after a hit. The second pass owns ray scratch. */
static gh_player_target_status target_visibility(gh_game_scene_tables *actors, const float from[3],
                                                 const float to[3], uint32_t flags, int reverse,
                                                 int *blocked, uint32_t *f)
{
  if (!actors)
    return fail(f, 0x131e10, GH_PLAYER_TARGET_ARGUMENT);
  gh_scene_ray_request ray = {.mask = 7, .flags = flags, .segmented = 1};
  memcpy(ray.from, from, 12);
  memcpy(ray.to, to, 12);
  ray.from[1] = add(from[1], 1);
  ray.to[1] = add(to[1], 1);
  ray.from[3] = ray.to[3] = 1;
  int found = 0;
  for (unsigned pass = 0; pass <= (unsigned)reverse; ++pass) {
    if (pass) {
      float tmp[4];
      memcpy(tmp, ray.from, sizeof tmp);
      memcpy(ray.from, ray.to, sizeof tmp);
      memcpy(ray.to, tmp, sizeof tmp);
    }
    int hit = 0;
    gh_scene_ray_status result = gh_scene_ray_query_00131e10(actors, &ray, &hit, f);
    if (result)
      return result == GH_RAY_UNSUPPORTED ? GH_PLAYER_TARGET_UNSUPPORTED : GH_PLAYER_TARGET_CALLEE;
    found |= !!hit;
  }
  *blocked = found;
  return GH_PLAYER_TARGET_OK;
}

gh_player_target_status gh_player_roulette_obstructed_00125b84(const gh_player_target_bindings *b,
                                                               const gh_player_target *target, int *blocked,
                                                               uint32_t *f)
{
  if (f)
    *f = 0;
  if (!b || !target || !blocked)
    return fail(f, 0x125b84, GH_PLAYER_TARGET_ARGUMENT);
  if (!target->handle) {
    *blocked = 0;
    return GH_PLAYER_TARGET_OK;
  }
  float from[3], to[3];
  if (!b->player || !point(b->player, from))
    return fail(f, 0x125bb4, GH_PLAYER_TARGET_ARGUMENT);
  /* 125BF0 calls GetPosition again, including the original scratch stores. */
  gh_player_target_status status = gh_player_throw_target_position(b, target, to, f);
  if (status)
    return status;
  return target_visibility(b->actors, from, to, 0x24, 1, blocked, f);
}

static gh_player_target_status consider_focus(const gh_player_target_bindings *b,
 const float origin[3],const float candidate[3],float heading,float range,float max_height,
 float cone_scale,int check_visibility,float *cone,int *accepted,uint32_t *f)
{
 *accepted=0;
 const float x=sub(origin[0],candidate[0]),z=sub(origin[2],candidate[2]);
 const float squared=add(mul(x,x),mul(z,z));
 const float height=fabsf(sub(origin[1],candidate[1]));
 if(!isfinite(squared)||!isfinite(height))return fail(f,0x1f7eb0,GH_PLAYER_TARGET_NUMERIC);
 if(squared>mul(range,range)||height>max_height)return GH_PLAYER_TARGET_OK;

 float turn;
 gh_player_target_status status=gh_player_target_angle_002da038(b->elf,b->elf_bytes,
  origin,candidate,heading,number(0x40490fdb),&turn,f);
 if(status)return status;
 turn=fabsf(turn);
 if(turn>mul(*cone,cone_scale))return GH_PLAYER_TARGET_OK;

 if(check_visibility){
  int hit;
  status=target_visibility(b->actors,origin,candidate,0x13c,0,&hit,f);
  if(status)return status;
  if(hit)return GH_PLAYER_TARGET_OK;
 }
 *cone=turn;
 *accepted=1;
 return GH_PLAYER_TARGET_OK;
}

enum focus_mode { FOCUS_ORDINARY, FOCUS_FALLBACK, FOCUS_THROW, FOCUS_DROP_NEARBY, FOCUS_ROULETTE, FOCUS_ENTRY_WAIT, FOCUS_SWITCH };

static gh_player_target_status enemy_focus(const gh_player_target_bindings *b,
 const gh_game_init_state *init,const float origin[3],float heading,float range,float cone,
 enum focus_mode mode,const gh_title_player_view *exclude,gh_player_target *selected,uint32_t *f)
{
 unsigned cursor=UINT8_MAX;
 if(init->enemy_top){
  for(unsigned i=0;i<64;i++)if(init->enemy_top==init->enemies+i*20){cursor=i;break;}
  if(cursor==UINT8_MAX)return fail(f,0x2910c0,GH_PLAYER_TARGET_ARGUMENT);
 }else if(w(init->enemies+0x500))return fail(f,0x2910c0,GH_PLAYER_TARGET_ARGUMENT);
 uint64_t visited=0;
 const gh_game_title_player *selected_enemy=NULL;
 while(cursor!=UINT8_MAX){
  if(cursor>=64||(visited&(UINT64_C(1)<<cursor)))return fail(f,0x291100,GH_PLAYER_TARGET_ARGUMENT);
  visited|=UINT64_C(1)<<cursor;
  const gh_game_title_player *actor=init->enemy_actors[cursor];
  if(!actor||!actor->view.bytes||actor->view.size<0x618||init->enemies[cursor*20+16]!=1)
   return fail(f,0x291100,GH_PLAYER_TARGET_ARGUMENT);
  cursor=init->enemy_next[cursor];
  const gh_title_player_view *view=&actor->view;
  if(exclude&&view->bytes==exclude->bytes)continue;
  const uint8_t *p=view->bytes;
  const unsigned kind=half(p+0x2fe);
  if(kind<0x200||kind>=0x280||(mode!=FOCUS_FALLBACK&&p[0x617]))continue;
  const int root_only=gh_enemy_target_is_3031(view);
  if(!root_only && view->original_vtable214!=0x4479c8)return fail(f,0x29117c,GH_PLAYER_TARGET_UNSUPPORTED);
  if(mode!=FOCUS_FALLBACK&&(int16_t)half(p+0x54a)<1&&(root_only||mode==FOCUS_THROW||mode==FOCUS_ROULETTE||!(half(p+0x3ac)&4u)))continue;

  const unsigned dependency=w(p+0x564);
  const int extended=dependency==0x260||dependency==0x264||dependency==0x265||dependency==0x26a;
  if(mode==FOCUS_DROP_NEARBY&&extended)continue;
  float candidate[3];
  gh_player_target_status status=gh_enemy_target_position_bound(b,view,candidate);
  if(status)return fail(f,0x275978,status);
  const int ignores_height=p[0x2f4]==1||(p[0x2f4]==2&&p[0x2f5]!=2);
  /* Original291378 mode4 bypasses angular/visibility selection,
   * while2913E4 rejects virtual positions with positiveX. The manager
   * insertion order therefore remains authoritative for this arm. */
  if (mode == FOCUS_SWITCH) {
    const float dx = sub(candidate[0], origin[0]), dz = sub(candidate[2], origin[2]);
    const float squared = add(mul(dx, dx), mul(dz, dz));
    const float radius = add(range, dependency == 0x26a ? 8 : extended ? 4 : 0);
    if (!isfinite(squared) || !isfinite(radius))
      return fail(f, 0x1f7eb0, GH_PLAYER_TARGET_NUMERIC);
    if (squared > mul(radius, radius) || (!ignores_height && fabsf(sub(candidate[1], origin[1])) > 1.5f) ||
        candidate[0] > 0)
      continue;
    selected_enemy = actor;
    continue;
  }
  if(mode==FOCUS_THROW||mode==FOCUS_ENTRY_WAIT){
   float dy=fabsf(sub(candidate[1],origin[1]));
   if(dy>3.5f)continue;
   if(dy>1){
    float dx=sub(candidate[0],origin[0]),dz=sub(candidate[2],origin[2]);
    float pitch;
    if(gh_game_angle_001f8180(dy,sqrtf(add(mul(dx,dx),mul(dz,dz))),&pitch,
        GH_CAMERA_NATIVE_BINARY32_REFERENCE,f))
     return fail(f,0x1f8180,GH_PLAYER_TARGET_NUMERIC);
    if(pitch>number(0x3e860a92))continue;
   }
  }
  int accepted;
  status=consider_focus(b,origin,candidate,heading,add(range,dependency==0x26a?8:extended?4:0),
   mode==FOCUS_THROW||mode==FOCUS_ENTRY_WAIT||ignores_height?INFINITY:1.5f,1,
   mode!=FOCUS_DROP_NEARBY&&!extended,&cone,&accepted,f);
  if(status)return status;
  if(accepted)selected_enemy=actor;
 }

 const gh_room_vector *registry;
 if(gh_room_registry_view(b->pools,0x754c58,&registry)||registry->count>registry->capacity||
    (registry->count&&!registry->allocation.pointer))return fail(f,0x291510,GH_PLAYER_TARGET_ARGUMENT);
 if(registry->count&&!b->resolve)return fail(f,0x291510,GH_PLAYER_TARGET_UNSUPPORTED);
 for(uint32_t i=0;i<registry->count;i++){
  const uint32_t handle=w((const uint8_t*)registry->allocation.pointer+i*4);
  gh_title_player_view view={0};
  gh_player_target_status status=b->resolve(b->context,handle,&view,f);
  if(status)return status;
  if(!view.bytes||view.size<0x300)return fail(f,0x291518,GH_PLAYER_TARGET_ARGUMENT);
  if(exclude&&view.bytes==exclude->bytes)continue;
  const uint8_t *p=view.bytes;
  const unsigned kind=half(p+0x2fe);
  if((w(p+0x250)&0x80008000u)||kind<0x300||kind>=0x500)continue;
  if(view.size<0x5bc)return fail(f,0x1b79e0,GH_PLAYER_TARGET_ARGUMENT);
  const uint32_t flags=w(p+0x5b8);
  if((mode!=FOCUS_FALLBACK&&!(flags&0x1000u))||(w(p+0x5b0)&4u)||!gh_player_target_object_eligible_001b79e0(&view))continue;

  float candidate[3];
  status=object_target_position(b,handle,&view,candidate,0x2915ac,f);
  if(status)return status;
  const int wide=(flags&0x400u)!=0;
  if (mode == FOCUS_SWITCH) {
    const float dx = sub(candidate[0], origin[0]), dz = sub(candidate[2], origin[2]);
    const float radius = wide ? add(range, range) : range;
    const float squared = add(mul(dx, dx), mul(dz, dz));
    if (!isfinite(squared) || !isfinite(radius))
      return fail(f, 0x1f7eb0, GH_PLAYER_TARGET_NUMERIC);
    if (squared > mul(radius, radius) || fabsf(sub(candidate[1], origin[1])) > (wide ? 1.5f : 1.0f))
      continue;
    /* Original2915DC's object cone follows the original f20/f22
    * continuation. Do not silently replace it by the enemy-only arm. */
    return fail(f, 0x2915dc, GH_PLAYER_TARGET_UNSUPPORTED);
  }
  int accepted;
  status=consider_focus(b,origin,candidate,heading,wide?add(range,range):range,
   wide?1.5f:1,wide?1.25f:1,mode!=FOCUS_DROP_NEARBY&&!(flags&0x80u),&cone,&accepted,f);
  if(status)return status;
  if(accepted){*selected=(gh_player_target){handle,view};selected_enemy=NULL;}
 }
 if(selected_enemy){
  for(size_t i=0;i<b->pools->object_slots;i++){
   const gh_room_object_binding *binding=b->pools->objects+i;
   if(binding->object==selected_enemy){
    *selected=(gh_player_target){binding->handle,selected_enemy->view};
    return GH_PLAYER_TARGET_OK;
   }
  }
  return fail(f,0x2917a0,GH_PLAYER_TARGET_ARGUMENT);
 }
 return GH_PLAYER_TARGET_OK;
}

static gh_player_target_status focus_from(const gh_player_target_bindings *b,
 const gh_game_init_state *init,const float origin[3],float heading,float range,float cone,
 enum focus_mode mode,const gh_title_player_view *exclude,gh_player_target *out,uint32_t *f)
{
 if(f)*f=0;
 if(!b||!init||!out||!origin||!b->pools||(exclude&&!exclude->bytes))
  return fail(f,0x291010,GH_PLAYER_TARGET_ARGUMENT);
 if(!isfinite(range)||range<0||!isfinite(cone)||cone<0)
  return fail(f,0x291010,GH_PLAYER_TARGET_NUMERIC);
 if(!isfinite(heading))return fail(f,0x2da038,GH_PLAYER_TARGET_NUMERIC);
 for(unsigned i=0;i<3;i++)if(!isfinite(origin[i]))return fail(f,0x1f7eb0,GH_PLAYER_TARGET_NUMERIC);
 fenv_t env;
 if(feholdexcept(&env))return fail(f,0x291010,GH_PLAYER_TARGET_NUMERIC);
 if(fesetround(FE_TOWARDZERO)){
  (void)fesetenv(&env);
  return fail(f,0x291010,GH_PLAYER_TARGET_NUMERIC);
 }
 gh_player_target selected={0};
 gh_player_target_status result=enemy_focus(b,init,origin,heading,range,cone,mode,exclude,&selected,f);
 if(fesetenv(&env))return fail(f,0x291010,GH_PLAYER_TARGET_NUMERIC);
 if(!result)*out=selected;
 return result;
}

static gh_player_target_status focus(const gh_player_target_bindings *b,
 const gh_game_init_state *init,float range,float cone,enum focus_mode mode,const gh_title_player_view *exclude,
 gh_player_target *out,uint32_t *f)
{
 if(!b||!b->player||b->player->size<0x108)return fail(f,0x291010,GH_PLAYER_TARGET_ARGUMENT);
 float origin[3];
 if(!point(b->player,origin))return fail(f,0x2db6b0,GH_PLAYER_TARGET_ARGUMENT);
 return focus_from(b,init,origin,number(w(b->player->bytes+0x104)),range,cone,mode,exclude,out,f);
}

gh_player_target_status gh_enemy_target_from_00291010(const gh_player_target_bindings *b,
 const gh_game_init_state *init,const float origin[3],float yaw,float range,float cone,
 const gh_title_player_view *exclude,gh_player_target *out,uint32_t *f)
{
 return focus_from(b,init,origin,yaw,range,cone,0,exclude,out,f);
}

gh_player_target_status gh_enemy_switch_target_00291010(const gh_player_target_bindings *b,
                                                        const gh_game_init_state *init,
                                                        const float origin[3], float yaw, float range,
                                                        float cone, gh_player_target *out,
                                                        uint32_t *frontier)
{
  return focus_from(b, init, origin, yaw, range, cone, FOCUS_SWITCH, NULL, out, frontier);
}

gh_player_target_status gh_enemy_entry_target_00291010(const gh_player_target_bindings *b,
 const gh_game_init_state *init,const float origin[3],float yaw,float range,float cone,
 const gh_title_player_view *exclude,gh_player_target *out,uint32_t *frontier)
{
 return focus_from(b,init,origin,yaw,range,cone,FOCUS_ENTRY_WAIT,exclude,out,frontier);
}

gh_player_target_status gh_death_drop_target_00291010(const gh_player_target_bindings *b,
 const gh_game_init_state *init,const float origin[3],gh_player_target *out,uint32_t *f)
{
 return focus_from(b,init,origin,0,25,number(0x40490fdb),FOCUS_DROP_NEARBY,NULL,out,f);
}

gh_player_target_status gh_player_enemy_target_00291010(const gh_player_target_bindings *b,
 const gh_game_init_state *init,float range,float cone,gh_player_target *out,uint32_t *f)
{
 return focus(b,init,range,cone,0,NULL,out,f);
}

gh_player_target_status gh_player_enemy_target_excluding_00291010(const gh_player_target_bindings *b,
 const gh_game_init_state *init,float range,float cone,const gh_title_player_view *exclude,
 gh_player_target *out,uint32_t *f)
{
 if(!exclude||!exclude->bytes)return fail(f,0x291010,GH_PLAYER_TARGET_ARGUMENT);
 return focus(b,init,range,cone,0,exclude,out,f);
}

static void attack_target_clear(const gh_title_player_view *player,gh_player_target *current)
{
 const uint32_t zero=0;
 player->bytes[0x648]=0;
 memcpy(player->bytes+0x640,&zero,4);
 *current=(gh_player_target){0};
}

static gh_player_target_status keep_attack_target(const gh_player_target_bindings *b,
 const gh_game_init_state *init,gh_player_target *current,int check_geometry,uint32_t *f)
{
 const gh_title_player_view *player=b->player;
 if((int8_t)player->bytes[0x648]<1){
  attack_target_clear(player,current);
  return GH_PLAYER_TARGET_OK;
 }
 if(!current->handle)
  return w(player->bytes+0x640)?fail(f,0x124c30,GH_PLAYER_TARGET_UNSUPPORTED):GH_PLAYER_TARGET_OK;

 gh_title_player_view *target=&current->view;
 if(!target->bytes||target->size<0x300||w(player->bytes+0x640)!=current->handle)
  return fail(f,0x124c30,GH_PLAYER_TARGET_ARGUMENT);
 unsigned kind=half(target->bytes+0x2fe);
 if(kind>=0x200&&kind<0x300){
  int member=0;
  unsigned cursor=UINT8_MAX;
  if(init->enemy_top){
   for(unsigned i=0;i<64;i++)if(init->enemy_top==init->enemies+i*20){cursor=i;break;}
   if(cursor==UINT8_MAX)return fail(f,0x2909b8,GH_PLAYER_TARGET_ARGUMENT);
  }
  uint64_t visited=0;
  while(cursor!=UINT8_MAX){
   if(cursor>=64||(visited&(UINT64_C(1)<<cursor)))return fail(f,0x2909b8,GH_PLAYER_TARGET_ARGUMENT);
   visited|=UINT64_C(1)<<cursor;
   const gh_game_title_player *entry=init->enemy_actors[cursor];
   if(entry&&entry->view.bytes==target->bytes&&init->enemies[cursor*20+16]==1){member=1;break;}
   cursor=init->enemy_next[cursor];
  }
  if(!member){attack_target_clear(player,current);return GH_PLAYER_TARGET_OK;}
  if(target->size<0x618)return fail(f,0x124c30,GH_PLAYER_TARGET_ARGUMENT);
  if(target->bytes[0x617]){attack_target_clear(player,current);return GH_PLAYER_TARGET_OK;}
  if((int16_t)half(target->bytes+0x54a)<1){
   const int root_only=gh_enemy_target_is_3031(target);
   if(!root_only && target->original_vtable214!=0x4479c8)return fail(f,0x124ca8,GH_PLAYER_TARGET_UNSUPPORTED);
   if(root_only || !(half(target->bytes+0x3ac)&4)){
    attack_target_clear(player,current);
    return GH_PLAYER_TARGET_OK;
   }
  }
 }
 if(kind>=0x300&&kind<0x500&&
    ((w(target->bytes+0x250)&0x80008000u)||!gh_player_target_object_eligible_001b79e0(target))){
  attack_target_clear(player,current);
  return GH_PLAYER_TARGET_OK;
 }
 if(!check_geometry)return GH_PLAYER_TARGET_OK;

 float origin[3],position[3];
 if(!point(player,origin))return fail(f,0x124d34,GH_PLAYER_TARGET_ARGUMENT);
 if(target->original_vtable214==0x4479c8 || gh_enemy_target_is_3031(target)){
  gh_player_target_status status=gh_enemy_target_position_bound(b,target,position);
  if(status)return fail(f,0x275978,status);
 }else{
  gh_player_target_status status=object_target_position(b,current->handle,target,position,0x124d60,f);
  if(status)return status;
 }
 float x=sub(origin[0],position[0]),z=sub(origin[2],position[2]);
 float squared=add(mul(x,x),mul(z,z));
 if(!isfinite(squared))return fail(f,0x1f7eb0,GH_PLAYER_TARGET_NUMERIC);
 if(squared>.25f){
  float yaw;
  gh_player_target_status status=gh_player_target_angle_002da038(b->elf,b->elf_bytes,
   origin,position,number(w(player->bytes+0x104)),number(0x40490fdb),&yaw,f);
  if(status)return status;
  if(fabsf(yaw)>number(0x3fc90fdb)){
   attack_target_clear(player,current);
   return GH_PLAYER_TARGET_OK;
  }
 }
 if(squared>36)attack_target_clear(player,current);
 return GH_PLAYER_TARGET_OK;
}

gh_player_target_status gh_player_check_attack_target_00124c30(const gh_player_target_bindings *b,
 const gh_game_init_state *init,uint32_t *f)
{
 if(f)*f=0;
 if(!b||!init||!b->player||!b->player->bytes||b->player->size<0x649)
  return fail(f,0x124c30,GH_PLAYER_TARGET_ARGUMENT);
 gh_player_target current={0};
 if((int8_t)b->player->bytes[0x648]>0){
  current.handle=w(b->player->bytes+0x640);
  if(current.handle){
   if(!b->resolve)return fail(f,0x124c30,GH_PLAYER_TARGET_UNSUPPORTED);
   gh_player_target_status status=b->resolve(b->context,current.handle,&current.view,f);
   if(status)return status;
  }
 }
 return keep_attack_target(b,init,&current,0,f);
}

static gh_player_target_status attack_target_00124540(const gh_player_target_bindings *b,
 const gh_game_init_state *init,gh_player_target *current,unsigned mode,uint32_t *f)
{
 if(f)*f=0;
 if(!b||!init||!current||!b->player||!b->player->bytes||b->player->size<0x649)
  return fail(f,0x124540,GH_PLAYER_TARGET_ARGUMENT);
 fenv_t environment;
 if(feholdexcept(&environment))return fail(f,0x124540,GH_PLAYER_TARGET_NUMERIC);
 if(fesetround(FE_TOWARDZERO)){
  (void)fesetenv(&environment);
  return fail(f,0x124540,GH_PLAYER_TARGET_NUMERIC);
 }
 gh_player_target_status status=keep_attack_target(b,init,current,1,f);
 if(fesetenv(&environment))return fail(f,0x124540,GH_PLAYER_TARGET_NUMERIC);
 if(status)return status;
 if(!current->handle){
  static const struct attack_probe {float range;uint32_t cone;int fallback;} ordinary[]={
   {2,0x3fc90fdb,0},{4,0x3f060a92,0},{6,0x3f060a92,0},{4,0x4016cbe4,0},
   {3,0x3f860a92,1}};
  static const struct attack_probe special[]={
   {2,0x3f060a92,1},{4,0x3f060a92,1},{4,0x40490fdb,1}};
  static const struct attack_probe lateral[]={
   {2,0x3f060a92,0},{4,0x3f060a92,0},{4,0x4016cbe4,0}};
  static const struct attack_probe thrown[]={
   {3,0x3f490fdb,FOCUS_THROW},{6,0x3f490fdb,FOCUS_THROW},
   {9,0x3f490fdb,FOCUS_THROW},{12,0x3f490fdb,FOCUS_THROW},{20,0x3f060a92,FOCUS_THROW}};
  static const struct attack_probe roulette[]={
   {2,0x3f490fdb,FOCUS_ROULETTE},{4,0x40490fdb,FOCUS_ROULETTE},
   {30,0x40490fdb,FOCUS_ROULETTE}};
  const int dodge=mode==5;
  const int alternate=w(b->player->bytes+0x5d8)==4;
  const struct attack_probe *probes=mode==3?roulette:mode==4?thrown:dodge?lateral:alternate?special:ordinary;
  const size_t count=mode==3?sizeof(roulette)/sizeof(*roulette):
   mode==4?sizeof(thrown)/sizeof(*thrown):dodge?sizeof(lateral)/sizeof(*lateral):
   alternate?sizeof(special)/sizeof(*special):sizeof(ordinary)/sizeof(*ordinary);
  for(size_t i=0;i<count&&!current->handle;i++){
   status=focus(b,init,probes[i].range,number(probes[i].cone),probes[i].fallback,NULL,current,f);
   if(status)return status;
  }
 }
 if(current->handle){
  memcpy(b->player->bytes+0x640,&current->handle,4);
  b->player->bytes[0x648]=20;
 }
 return GH_PLAYER_TARGET_OK;
}

gh_player_target_status gh_player_attack_target_00124540(const gh_player_target_bindings *b,
 const gh_game_init_state *init,gh_player_target *current,uint32_t *f)
{
 return attack_target_00124540(b,init,current,0,f);
}

gh_player_target_status gh_player_roulette_target_00124540(const gh_player_target_bindings *b,
 const gh_game_init_state *init,gh_player_target *current,uint32_t *f)
{
 return attack_target_00124540(b,init,current,3,f);
}

gh_player_target_status gh_player_dodge_target_00124540(const gh_player_target_bindings *b,
 const gh_game_init_state *init,gh_player_target *current,uint32_t *f)
{
 return attack_target_00124540(b,init,current,5,f);
}


gh_player_target_status gh_player_throw_target_position(const gh_player_target_bindings *b,
 const gh_player_target *target,float position[3],uint32_t *frontier)
{
 if(!b||!target||!target->view.bytes||!position)
  return fail(frontier,0x124e68,GH_PLAYER_TARGET_ARGUMENT);
 const gh_title_player_view *view=&target->view;
 if(view->original_vtable214==0x4479c8 || gh_enemy_target_is_3031(view)){
  const gh_player_target_status status=gh_enemy_target_position_bound(b,view,position);
  return status?fail(frontier,0x275978,status):GH_PLAYER_TARGET_OK;
 }
 return object_target_position(b,target->handle,view,position,0x124e68,frontier);
}

gh_player_target_status gh_player_throw_target_00124540(const gh_player_target_bindings *b,
 const gh_game_init_state *init,gh_player_target *current,uint32_t *f)
{
 return attack_target_00124540(b,init,current,4,f);
}
