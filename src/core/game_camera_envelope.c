#include "game_camera_envelope.h"
#include "game_enemy_entry.h"
#include "game_enemy_placement_flags.h"
#include "game_enemy_em1f_clone.h"
#include "game_enemy_row2.h"
#include "game_enemy_r600_wave_identity.h"
#include "game_actor_motion_r205_carriers.h"
#include "sdk_rotation_trig.h"
#include "id_layout_rotation.h"
#include <string.h>
#include <math.h>
#include <fenv.h>
static uint32_t word(const uint8_t*p){uint32_t v;memcpy(&v,p,4);return v;}
static float number(const uint8_t*p){float v;memcpy(&v,p,4);return v;}
static float bits(uint32_t n){float x;memcpy(&x,&n,4);return x;}
static void put(uint8_t*p,uint32_t n){memcpy(p,&n,4);}
static void store(uint8_t*p,float v){memcpy(p,&v,4);}
static float add(float a,float b){volatile float v=a+b;return v;}
static float mul(float a,float b){volatile float v=a*b;return v;}
static float divide(float a,float b){volatile float v=a/b;return v;}
/* The EE flushes a subnormal arithmetic result to signed zero. During a
 * long R804 hold, pitch +410 decays below FLT_MIN and otherwise feeds a
 * host-only denormal to 1F7D48. Keep the host FP mode and other lanes intact. */
static float camera_result(float x)
{
 uint32_t raw;memcpy(&raw,&x,4);
 return (raw&0x7f800000u)?x:bits(raw&0x80000000u);
}
static float blend(float a,float b,float w)
{
 float old=camera_result(mul(a,w));
 float target=camera_result(mul(b,camera_result(add(1,-w))));
 return camera_result(add(old,target));
}
static gh_camera_status fail(uint32_t*f,uint32_t pc,gh_camera_status e){if(f)*f=pc;return e;}
static int read_elf(const uint8_t*b,size_t n,uint32_t va,void*out,size_t size){if(!b||n<52||memcmp(b,"\177ELF\1\1\1",7)||b[18]!=8||b[19])return 0;size_t table=word(b+28);unsigned step=b[42]|(unsigned)b[43]<<8,count=b[44]|(unsigned)b[45]<<8;if(step<32||count>128||table>n||(size_t)step*count>n-table)return 0;unsigned found=0;for(unsigned i=0;i<count;i++){const uint8_t*p=b+table+(size_t)i*step;if(word(p)!=1)continue;uint32_t off=word(p+4),base=word(p+8),files=word(p+16),mem=word(p+20);if(files>mem||off>n||files>n-off||(uint64_t)base+mem>UINT64_C(0x100000000))return 0;if(base<=va&&(uint64_t)va+size<=(uint64_t)base+files){if(found++)return 0;memcpy(out,b+off+(va-base),size);}}return found==1;}
gh_camera_status gh_game_camera_envelope_from_elf(gh_camera_envelope*s,const void*raw,size_t n,uint32_t*f){if(f)*f=0;if(!s||!raw)return GH_CAMERA_ARGUMENT;if(s->loaded)return GH_CAMERA_BUSY;gh_camera_envelope e={0};const uint8_t*b=raw;
 if(!read_elf(b,n,0x3bd540,&e.mode,4)||!read_elf(b,n,0x3bd548,e.offset,sizeof(e.offset))||!read_elf(b,n,0x3bd5f0,e.angle,sizeof(e.angle))||!read_elf(b,n,0x3bd698,e.distance,sizeof(e.distance))||!read_elf(b,n,0x3bd544,&e.smoothing,4)||!read_elf(b,n,0x3bd6d0,&e.low_offset,4)||!read_elf(b,n,0x3bd6d4,&e.high_offset,4)||!read_elf(b,n,0x42c350,e.atan_coeff,sizeof(e.atan_coeff)))return fail(f,0x139ff8,GH_CAMERA_ARGUMENT);
 for(unsigned i=0;i<14;i++){for(unsigned j=0;j<3;j++)if(!isfinite(e.offset[i][j])||!isfinite(e.angle[i][j]))return GH_CAMERA_NUMERIC;if(!isfinite(e.distance[i]))return GH_CAMERA_NUMERIC;}for(unsigned i=0;i<8;i++)if(!isfinite(e.atan_coeff[i]))return GH_CAMERA_NUMERIC;
 if(!isfinite(e.smoothing)||!isfinite(e.low_offset)||!isfinite(e.high_offset))return GH_CAMERA_NUMERIC;e.loaded=1;*s=e;return GH_CAMERA_OK;
}
gh_camera_status gh_game_camera_envelope_bind_model(gh_camera_envelope*s,const gh_actor_model*m){if(!s||!s->loaded)return GH_CAMERA_ARGUMENT;s->player_model=m;return GH_CAMERA_OK;}
/* Actual1F8180 bounded native reference, coefficients borrowed from42C350.
 * Neither libc atan nor a generic look-at replacement is used. */
static float atan_original(const gh_camera_envelope*s,float y,float x){float ay=fabsf(y),ax=fabsf(x),pi=bits(0x40490fdb);if(ax<bits(0x3727c5ac))return ay<bits(0x3727c5ac)?0:(y<0?bits(0xbfc90fdb):bits(0x3fc90fdb));if(ay<bits(0x3727c5ac))return x<0?(y<0?-pi:pi):0;float r=divide(add(ay,-ax),add(ay,ax)),r2=mul(r,r),p=r,result=mul(r,s->atan_coeff[0]);for(unsigned i=1;i<8;i++){p=mul(p,r2);result=add(result,mul(p,s->atan_coeff[i]));}result=add(result,bits(0x3f490fdb));return x<0?(y<0?add(result,-pi):add(pi,-result)):(y<0?-result:result);}
static gh_camera_status aim(const gh_camera_envelope*s,gh_game_pl_camera*c,uint32_t*f){float d[3];for(unsigned i=0;i<3;i++){d[i]=add(number(c->fields+0x210+i*4),-number(c->fields+0x200+i*4));if(!isfinite(d[i]))return fail(f,0x138358,GH_CAMERA_NUMERIC);}float yaw=(d[0]==0&&d[2]==0)?0:atan_original(s,d[0],d[2]),sn,cs;uint32_t rotation_frontier; if(gh_sdk_rotation_sincos_reference_0030a5d0(-yaw,&sn,&cs,GH_STATIC_BINARY32_REFERENCE,&rotation_frontier))return fail(f,0x30a7b8,GH_CAMERA_UNSUPPORTED);
 /* 138358 uses actual MtxInitRotY then30A2B0, including explicit zero terms. */
 float ry=add(add(add(mul(0,d[0]),mul(1,d[1])),mul(0,d[2])),0),rz=add(add(add(mul(-sn,d[0]),mul(0,d[1])),mul(cs,d[2])),0);float pitch=(ry==0&&rz==0)?0:-atan_original(s,ry,rz);if(!isfinite(pitch)||!isfinite(yaw))return fail(f,0x1f8180,GH_CAMERA_NUMERIC);store(c->fields+0x220,pitch);store(c->fields+0x224,yaw);put(c->fields+0x228,0);return GH_CAMERA_OK;}
static gh_camera_status resolve_target(const gh_player_target_bindings *binding,
 const gh_title_player_view *player,uint32_t handle,gh_title_player_view *target,
 uint32_t entry,uint32_t *f)
{
 if(!binding||binding->player!=player||!binding->resolve)
  return fail(f,entry,GH_CAMERA_UNSUPPORTED);
 uint32_t pc=0;
 gh_player_target_status status=binding->resolve(binding->context,handle,target,&pc);
 if(status)return fail(f,pc?pc:entry,GH_CAMERA_UNSUPPORTED);
 if(!target->bytes||target->size<0x568)return fail(f,entry,GH_CAMERA_UNSUPPORTED);
 return GH_CAMERA_OK;
}

/* The scene resolver has looked up the live handle. EM20 and the
 * balcony EM04s share cEm::GetTargetPos. Check the actual +68
 * descriptor before allowing its +1680 scratch write. */
static int enemy_camera_method(const gh_player_target_bindings *targets,
 const gh_title_player_view *target)
{
 const uint8_t *p=target->bytes;
 if(target->size<0x168c||target->original_vtable214!=0x4479c8||
    word(p+0x214)!=target->original_vtable214)return 0;
 uint32_t method[2];
 return read_elf(targets->elf,targets->elf_bytes,target->original_vtable214+0x68,
                 method,sizeof(method))&&method[0]==0&&method[1]==0x275978;
}

/* 260054 children retain the registered220 model for dependencies
 *220/221/222. Follow the child's own live handle and resource generation;
 *the parent EMS actor may already have retired after the transformation. */
static int registered_transform_camera_target(const gh_player_target_bindings *targets,
                                              const gh_title_player_view *target,
                                              const gh_actor_model *player, uint32_t handle)
{
  const gh_room_pools *pools = targets ? targets->pools : NULL;
  if (!pools || !pools->initialized || !pools->objects || pools->object_slots > pools->object_capacity ||
      !player || !player->work || player->pools != pools || !target || !target->bytes ||
      target->size < 0x168c || !handle || !enemy_camera_method(targets, target))
    return 0;
  for (size_t i = 0; i < pools->object_slots; i++) {
    const gh_room_object_binding *row = pools->objects + i;
    if (row->kind != GH_ROOM_OBJECT_ENEMY || row->handle != handle || !row->object || !row->owner)
      continue;
    const gh_enemy_entry *e = row->owner;
    const gh_game_title_player *object = row->object;
    if (object != &e->object || e->handle != handle || e->b.pools != pools || e->b.work != player->work ||
        (targets->init && e->b.init != targets->init) || object->view.bytes != target->bytes ||
        object->view.size != target->size || object->view.alias_f0 != target->alias_f0 ||
        object->view.original_vtable214 != target->original_vtable214)
      return 0;
    const uint8_t *p = target->bytes;
    const gh_actor_model *m = &e->initialize.model.model;
    return gh_enemy_entry_has_registered_transform_resource(e) &&
           gh_enemy220_transform_request(&e->request, player->work->room) && m->root.bytes == p &&
           m->enemy_entry == e && m->work == player->work && m->pools == pools &&
           word(p + 0x214) == 0x4479c8 && (word(p + 0x2fc) >> 16) == 0x220 &&
           word(p + 0x564) == e->request.dependency_kind && word(p + 0x1644) == e->request.flags &&
           word(p + 0x1648) == e->request.dependency_kind &&
           word(p + 0x164c) == e->request.dependency_flags && (word(p + 0x640) & 0xffffu) == 0xff &&
           !p[0x1650] && p[0x1651] == 0xff;
  }
  return 0;
}

/* 2022D0 copies the placement into 1634..1651. Recover the same
 * identity used by the cEm00 factory and verify the actual +68 method
 * before following an additional enemy class. */
/*260890 children have dynamic stampFF/appearance18..22, not an EMS
 * placement. Resolve the actual native owner before following214+68.
 * A scalar copy returned by the resolver retains that canonical view. */
static int em1f_camera_target(const gh_player_target_bindings *targets, const gh_title_player_view *target,
                              const gh_actor_model *player)
{
  const gh_room_pools *pools = targets ? targets->pools : NULL;
  if (!pools || !pools->initialized || !pools->objects || pools->object_slots > pools->object_capacity ||
      !player || !player->work || (player->work->room != 0x703 && player->work->room != 0x803) || player->pools != pools || !target ||
      !target->bytes)
    return 0;
  for (size_t i = 0; i < pools->object_slots; i++) {
    const gh_room_object_binding *row = pools->objects + i;
    if (row->kind != GH_ROOM_OBJECT_ENEMY || !row->object || !row->owner || !row->handle)
      continue;
    const gh_game_title_player *object = row->object;
    if (object->view.bytes != target->bytes)
      continue;
    const gh_enemy_entry *e = row->owner;
    if (object != &e->object || e->handle != row->handle || e->b.pools != pools ||
        e->b.work != player->work || (targets->init && e->b.init != targets->init) ||
        target->size != object->view.size || target->alias_f0 != object->view.alias_f0 ||
        target->original_vtable214 != object->view.original_vtable214)
      return 0;
    const gh_actor_model *model = &e->initialize.model.model;
    if (player->work->room == 0x803) {
      const uint8_t *p = target->bytes;
      return model->root.bytes == p && model->enemy_entry == e && model->work == player->work &&
             gh_enemy_entry_model_has_registered_resource(model) &&
             gh_enemy_mixed_is_cem00_entry(&e->request, 0x803) &&
             gh_enemy_mixed_matches_runtime(&e->request, 0x803, word(p + 0x564)) &&
             word(p + 0x1644) == e->request.flags && word(p + 0x1648) == e->request.dependency_kind &&
             word(p + 0x164c) == e->request.dependency_flags && p[0x1650] == e->request.appearance &&
             p[0x1651] == e->request.entry_number &&
             (word(p + 0x640) & 0xffffu) == e->request.entry_number &&
             (word(p + 0x2fc) >> 16) == e->request.object_kind;
    }
    return model->root.bytes == target->bytes &&
           (gh_enemy_entry_is_em1f_primary(e) || gh_enemy_entry_model_is_em1f_clone(model));
  }
  return 0;
}

/* Original2082C0 exchanges only native564 for these EM01 carriers.
 * Camera13A73C still calls4479C8+68 ->275978 on the same live actor.
 * Keep the resolved handle, canonical registry/model and resource generation. */
static int r205_carrier_camera_target(const gh_player_target_bindings *targets,
                                      const gh_title_player_view *target, const gh_actor_model *player,
                                      uint32_t handle)
{
  const gh_room_pools *pools = targets ? targets->pools : NULL;
  if (!player || !player->work || player->work->room != 0x205 || !pools || !pools->initialized ||
      !pools->objects || pools->object_slots > pools->object_capacity || player->pools != pools ||
      !handle || !target || !target->bytes || !enemy_camera_method(targets, target))
    return 0;
  for (size_t i = 0; i < pools->object_slots; i++) {
    const gh_room_object_binding *row = pools->objects + i;
    if (row->kind != GH_ROOM_OBJECT_ENEMY || row->handle != handle || !row->owner || !row->object)
      continue;
    const gh_enemy_entry *e = row->owner;
    const gh_game_title_player *object = row->object;
    const gh_actor_model *m = &e->initialize.model.model;
    return object == &e->object && e->handle == handle && e->b.pools == pools &&
           e->b.work == player->work && (!targets->init || e->b.init == targets->init) &&
           object->view.bytes == target->bytes && object->view.size == target->size &&
           object->view.alias_f0 == target->alias_f0 &&
           object->view.original_vtable214 == target->original_vtable214 &&
           m->root.bytes == target->bytes && m->root.alias_f0 == target->alias_f0 && m->enemy_entry == e &&
           m->work == player->work && m->pools == pools && m->motion_owner &&
           m->motion_owner->b.model == m && gh_r205_carrier_resource(&m->motion_owner->b);
  }
  return 0;
}

/* Physical EM0B keeps its authored EMS dependency at1648 while
 * 2082C0 may exchange live564 (204->22B,21E->22F). The original
 * 4479C8+68 still calls275978, independently of that texture selection. */
static int r300_em0b_camera_target(const gh_player_target_bindings *targets,
                                   const gh_title_player_view *target, const gh_actor_model *player,
                                   uint32_t handle)
{
  const gh_room_pools *pools = targets ? targets->pools : NULL;
  if (!player || !player->work || player->work->room != 0x300 || !pools || !pools->initialized ||
      !pools->objects || pools->object_slots > pools->object_capacity || player->pools != pools ||
      !handle || !target || !target->bytes || !enemy_camera_method(targets, target))
    return 0;
  for (size_t i = 0; i < pools->object_slots; i++) {
    const gh_room_object_binding *row = pools->objects + i;
    if (row->kind != GH_ROOM_OBJECT_ENEMY || row->handle != handle || !row->owner || !row->object)
      continue;
    const gh_enemy_entry *e = row->owner;
    const gh_game_title_player *o = row->object;
    const gh_actor_model *m = &e->initialize.model.model;
    const uint8_t *p = target->bytes;
    uint32_t runtime = e->request.dependency_kind;
    unsigned txe = 0;
    if (e->request.dependency_flags &&
        !gh_enemy_texture_exchange_selection_002082c0(runtime, e->request.dependency_flags, &txe, &runtime))
      return 0;
    return o == &e->object && e->handle == handle && e->b.pools == pools && e->b.work == player->work &&
           (!targets->init || e->b.init == targets->init) && o->view.bytes == p &&
           o->view.size == target->size && o->view.alias_f0 == target->alias_f0 &&
           o->view.original_vtable214 == target->original_vtable214 && m->root.bytes == p &&
           m->root.alias_f0 == target->alias_f0 && m->enemy_entry == e && m->work == player->work &&
           m->pools == pools && gh_enemy_stage3_is_cem00_entry(&e->request, 0x300) &&
           e->request.object_kind == 0x20b && e->resource.kind == 0x20b &&
           e->resource.file_extent == 5366464u && gh_enemy_entry_model_has_registered_resource(m) &&
           word(p + 0x564) == runtime && word(p + 0x1648) == e->request.dependency_kind &&
           word(p + 0x164c) == e->request.dependency_flags && p[0x1650] == e->request.appearance &&
           p[0x1651] == e->request.entry_number && (word(p + 0x640) & 0xffffu) == e->request.entry_number;
  }
  return 0;
}

/* R301 EM70 retains physical270 and its original EMS identity while
 * TXE changes live564 (270 ->271/272/273, 202 ->229). The +68 method
 * remains the actual4479C8 virtual275978. Resolve its generation-bearing
 * handle and own registered MD before taking the ordinary target path. */
static int r301_em70_camera_target(const gh_player_target_bindings *targets,
                                   const gh_title_player_view *target, const gh_actor_model *player,
                                   uint32_t handle)
{
  const gh_room_pools *pools = targets ? targets->pools : NULL;
  if (!player || !player->work || player->work->room != 0x301 || !pools || !pools->initialized ||
      !pools->objects || pools->object_slots > pools->object_capacity || player->pools != pools ||
      !handle || !target || !target->bytes || target->size < 0x1978 ||
      !enemy_camera_method(targets, target))
    return 0;
  for (size_t i = 0; i < pools->object_slots; i++) {
    const gh_room_object_binding *row = pools->objects + i;
    if (row->kind != GH_ROOM_OBJECT_ENEMY || row->handle != handle || !row->owner || !row->object)
      continue;
    const gh_enemy_entry *e = row->owner;
    const gh_game_title_player *o = row->object;
    const gh_actor_model *m = &e->initialize.model.model;
    const uint8_t *p = target->bytes;
    return o == &e->object && e->handle == handle && e->b.pools == pools && e->b.work == player->work &&
           (!targets->init || e->b.init == targets->init) && o->view.bytes == p &&
           o->view.size == target->size && o->view.alias_f0 == target->alias_f0 &&
           o->view.original_vtable214 == target->original_vtable214 && m->root.bytes == p &&
           m->root.alias_f0 == target->alias_f0 && m->enemy_entry == e && m->work == player->work &&
           m->pools == pools && m->parts_ready && e->request.object_kind == 0x270 &&
           e->resource.kind == 0x270 && e->resource.file_extent_known &&
           e->resource.file_extent == 5085312u && e->resource.file_extent <= e->resource.size &&
           gh_enemy_mixed_is_cem00_entry(&e->request, 0x301) &&
           gh_enemy_mixed_matches_runtime(&e->request, 0x301, word(p + 0x564)) &&
           gh_enemy_entry_model_has_registered_resource(m) && (word(p + 0x2fc) >> 16) == 0x270 &&
           gh_enemy_placement_flags_match(e->request.flags, word(p + 0x1644)) &&
           word(p + 0x1648) == e->request.dependency_kind &&
           word(p + 0x164c) == e->request.dependency_flags && p[0x1650] == e->request.appearance &&
           p[0x1651] == e->request.entry_number && (word(p + 0x640) & 0xffffu) == e->request.entry_number;
  }
  return 0;
}

static int placed_enemy_target(const gh_player_target_bindings *targets,
 const gh_title_player_view *target,const gh_actor_model *player,unsigned kind)
{
 if(!player||!player->work||!enemy_camera_method(targets,target))return 0;
 /* R8032082C0 installs a live dependency different from the authored
  * EMS. Follow the same275978 virtual only through its retained native
  * registration, own resource and original mixed-family mapping. */
 if (player->work->room == 0x803)
   return em1f_camera_target(targets, target, player);
 if(player->work->room==0x703&&kind==0x21f)
  return em1f_camera_target(targets,target,player);
 const uint8_t *p=target->bytes;
 const gh_enemy_request request={.object_kind=kind,.flags=word(p+0x1644),
    .dependency_kind=word(p+0x1648),.dependency_flags=word(p+0x164c),
    .appearance=p[0x1650],.entry_number=p[0x1651]};
 if ((word(p + 0x640) & 0xffffu) != request.entry_number)
   return 0;
 /* Original 275978 reads the placement even when 2082C0 supplied a
  * different live dependency. Only R702 clears the emergence flag here. */
 if ((player->work->room == 0x702 && kind == 0x21e) || (player->work->room == 0x701 && kind == 0x21d)) {
   gh_enemy_request placement = request;
   if (player->work->room == 0x702)
     placement.flags |= 0x10000000u;
   if (!gh_enemy_stage7_is_cem00_entry(&placement, player->work->room))
     return 0;
   uint32_t runtime = request.dependency_kind;
   unsigned occurrence = 0;
   /* 2082C0 leaves EM24 unchanged even with its EMS exchange bit set. */
   if (request.dependency_flags && runtime != 0x224 &&
       !gh_enemy_texture_exchange_selection_002082c0(runtime, request.dependency_flags, &occurrence, &runtime))
     return 0;
   return word(p + 0x564) == runtime;
 }
 /* Both R600 waves share 275978. The second wave retains its
  * appearance and placement after dismount, including EM01 -> EM28. */
 if (player->work->room == 0x600 && kind == 0x20d &&
     gh_r600_wave_slot(request.entry_number, request.appearance))
   return gh_r600_wave_request(&request) && gh_r600_wave_runtime_matches(&request, word(p + 0x564));
 /* R802 uses this same275978 virtual. Preserve its authored EMS
  * dependency and exchange flags; only +564 holds the live243/24D. */
 const int r200_placement = player->work->room == 0x200 && kind == 0x201;
 if (r200_placement || (player->work->room == 0x802 && kind == 0x23a)) {
   /* EM01 -> EM28 also preserves its EMS identity at +1648. */
   if (r200_placement ? !gh_enemy201_is_r200_entry(&request, 0x200)
                      : !gh_enemy_stage8_is_cem00_entry(&request, 0x802))
     return 0;
   uint32_t runtime = request.dependency_kind;
   unsigned texture = 0;
   if (request.dependency_flags &&
       !gh_enemy_texture_exchange_selection_002082c0(runtime, request.dependency_flags, &texture, &runtime))
     return 0;
   return word(p + 0x564) == runtime;
 }
 if (player->work->room == 0x400 && kind == 0x210)
   return gh_enemy_r400_em10_model(&request, word(p + 0x564), NULL);
 return word(p + 0x564) == request.dependency_kind &&
        (gh_enemy_is_cem00_placement(&request, player->work->room) ||
         gh_enemy203_is_r202_entry(&request, player->work->room));
}

static gh_camera_status finish(gh_camera_envelope*s,gh_camera_follow*follow,
 const gh_player_target_bindings *targets,const gh_game_init_state *init,
 gh_frame_random *random,uint32_t*f){
 if(!s||!s->loaded||!follow||!follow->bound||!follow->camera||!follow->player||!follow->player->bytes||follow->player->size<GH_TITLE_PLAYER_BYTES||follow->stage!=6)return GH_CAMERA_ARGUMENT;
 gh_game_pl_camera*c=follow->camera;const uint8_t*p=follow->player->bytes;uint8_t*b=c->fields;if(c->policy!=GH_CAMERA_NATIVE_BINARY32_REFERENCE)return fail(f,0x139ff8,GH_CAMERA_UNSUPPORTED);if(s->stage&&s->pending!=c)return GH_CAMERA_BUSY;
 if(!s->stage){
  /* The local expanded center/rotated envelopes have no persistent read or
   * outgoing ray consumer in this no-target domain. This omits dead scratch,
   * not a collision hit/miss or an original world operation. */
  if(word(b+0x528)&2)return fail(f,0x13a600,GH_CAMERA_UNSUPPORTED);
  float amount=add(mul(number(b+0x510),15),31);if(amount>45)amount=45;float fov=add(mul(number(b+0x250),bits(0x3f666666)),mul(amount,bits(0x3dcccccd)));if(!isfinite(fov))return fail(f,0x13a6e0,GH_CAMERA_NUMERIC);store(b+0x250,fov);s->pending=c;s->stage=1;
 }
 const uint32_t target_handle=word(p+0x640);
 if(s->stage>1&&s->target_handle!=target_handle)return GH_CAMERA_BUSY;
 const int special=(p[0x2f4]==0&&p[0x2f5]==6)||p[0x2f4]==1;
 const int immediate=special||word(b+0x518);
 const float weight=immediate?0:s->smoothing;
 if(s->stage==1){
  float height=0,part_y=0,player_y=number(follow->player->alias_f0+4);
  int active=0;
  if(target_handle){
   gh_title_player_view target={0};
   gh_camera_status status=resolve_target(targets,follow->player,target_handle,&target,0x13a70c,f);
   if(status)return status;
   if(!(word(target.bytes+0x250)&0xe0000000u)){
    const unsigned kind=(unsigned)target.bytes[0x2fe]|(unsigned)target.bytes[0x2ff]<<8;
    int arena=0;
    if(kind==0x204&&s->player_model&&s->player_model->work&&
       s->player_model->work->room==0x103&&target.size>0x1650){
      const unsigned stamp=word(target.bytes+0x640)&0xffffu;
      const uint32_t dependency=word(target.bytes+0x564);
      const unsigned appearance=target.bytes[0x1650];
      arena=(appearance==24&&((dependency==0x200&&(stamp==2||stamp==3))||
        (dependency==0x20a&&(stamp==4||stamp==5))||
        (dependency==0x203&&(stamp==6||stamp==7))))||
        (appearance==15&&((dependency==0x214&&stamp==0)||(dependency==0x215&&stamp==1)))||
        (appearance==10&&(stamp==8||stamp==9)&&dependency==0x227&&
         word(target.bytes+0x1648)==0x200&&word(target.bytes+0x164c)==1&&
         enemy_camera_method(targets,&target));
    }
    /* Both transformed variants use 275978's F0 copy. The R101
     * rank-five spawn retains its alternate dependency and transform flag. */
    const int registered_devil=kind==0x220&&
        registered_transform_camera_target(targets,&target,s->player_model,target_handle);
    const int devil=registered_devil||(kind==0x220&&enemy_camera_method(targets,&target)&&
        (word(target.bytes+0x640)&0xffffu)==0xff&&
        (word(target.bytes+0x564)==0x220||
         (word(target.bytes+0x564)==0x221&&s->player_model&&s->player_model->work&&
          gh_enemy221_transform_profile(s->player_model->work->room,word(target.bytes+0x1644)))));
    /* The original camera reads 275978 through the same target vtable for EM03. */
    const int r104=kind==0x203&&s->player_model&&s->player_model->work&&
       s->player_model->work->room==0x104&&target.size>0x1651&&
       word(target.bytes+0x564)==0x250&&(word(target.bytes+0x640)&0xffffu)==0&&
       word(target.bytes+0x1644)==0x80000&&!target.bytes[0x1650]&&!target.bytes[0x1651];
    /* R200 cEm01 uses the same 275978 virtual target position. */
    const int r200=kind==0x201&&s->player_model&&s->player_model->work&&
       s->player_model->work->room==0x200&&target.size>=0x168c&&
       ((word(target.bytes+0x564)==0x202&&(word(target.bytes+0x640)&0xffffu)==1)||
        (word(target.bytes+0x564)==0x21a&&!(word(target.bytes+0x640)&0xffffu))||
        (word(target.bytes+0x564)==0x201&&!target.bytes[0x1650]&&
         ((word(target.bytes+0x640)&0xffffu)==6||(word(target.bytes+0x640)&0xffffu)==7)));
    const int r205=kind==0x201&&r205_carrier_camera_target(targets,&target,s->player_model,target_handle);
    const int r300=kind==0x20b&&r300_em0b_camera_target(targets,&target,s->player_model,target_handle);
    const int r301=kind==0x270&&r301_em70_camera_target(targets,&target,s->player_model,target_handle);
    if(target.original_vtable214==0x4479c8&&kind!=0x202&&!arena&&!devil&&!r104&&!r200&&!r205&&!r300&&!r301&&
       !placed_enemy_target(targets,&target,s->player_model,kind))
     return fail(f,0x13a73c,GH_CAMERA_UNSUPPORTED);
    float point[3];
    /* Original13A73C/13A78C call the same target214+68 virtual.
     * Reuse its bounded existing adapter; retain cEm authorization above. */
    gh_player_target position_target={0};position_target.handle=target_handle;
    position_target.view=target;uint32_t position_frontier=0;
    if(gh_player_throw_target_position(targets,&position_target,point,&position_frontier))
     return fail(f,position_frontier==0x124e68?0x13a73c:position_frontier,GH_CAMERA_UNSUPPORTED);
    const float x=add(point[0],-number(follow->player->alias_f0));
    const float z=add(point[2],-number(follow->player->alias_f0+8));
    const float distance=add(mul(x,x),mul(z,z));
    if(!isfinite(distance)||!isfinite(player_y))return fail(f,0x1f7eb0,GH_CAMERA_NUMERIC);
    if(distance<9){
     if(gh_player_throw_target_position(targets,&position_target,point,&position_frontier))
      return fail(f,position_frontier==0x124e68?0x13a78c:position_frontier,GH_CAMERA_UNSUPPORTED);
     height=mul(add(point[1],-player_y),0.5f);
    }
    active=1;
   }
  }
  if(p[0x2b4]){
   /* Original cModel.partNum!=0 -> model.parts[0] -> part F0 world Y.
    * This is an ordinary skeletal-model path, not a carried-object flag. */
   const gh_actor_model*m=s->player_model;const gh_actor_part*part=NULL;
   if(!m||!m->bound||!m->parts_ready||m->root.bytes!=p||m->root.alias_f0!=follow->player->alias_f0||m->part_count!=p[0x2b4]||m->parts_allocated!=m->part_count||gh_actor_model_part_at(m,0,&part)!=GH_ACTOR_MODEL_OK||!part||!part->bytes||part->alias_f0!=part->bytes+0xb0)return fail(f,0x13a7d8,GH_CAMERA_UNSUPPORTED);
   part_y=number(part->alias_f0+4);if(!isfinite(part_y)||!isfinite(player_y))return fail(f,0x13a7f0,GH_CAMERA_NUMERIC);
   float candidate=add(add(part_y,-1.5f),-player_y);if(height<candidate)height=candidate;
  }
  if(!isfinite(height))return fail(f,0x13a7f0,GH_CAMERA_NUMERIC);
  if(height<0)height=0;if(height>3)height=3;store(b+0x510,height);
  if(immediate)put(b+0x51c,0);
  s->target_handle=target_handle;
  s->player_y=player_y;s->part_y=part_y;
  s->stage=active?2:4;
 }
 if(s->stage==2){
  if(!word(b+0x51c)){
   uint8_t draw;
   if(!random||gh_frame_random_byte_0031cef8(random,&draw))
    return fail(f,0x31cef8,GH_CAMERA_UNSUPPORTED);
   s->mode=draw&1u;
  }
  put(b+0x51c,15);
  s->stage=3;
 }
 if(s->stage==3){
  const uint32_t focus_handle=word(p+0x690);
  if(focus_handle){
   gh_title_player_view excluded={0};
   gh_camera_status status=resolve_target(targets,follow->player,focus_handle,&excluded,0x291010,f);
   if(status)return status;
   if(!init||c->identity!=&init->camera)return fail(f,0x291010,GH_CAMERA_UNSUPPORTED);
   uint32_t pc=0;
   gh_player_target other={0};
   gh_player_target_status result=gh_player_enemy_target_excluding_00291010(targets,init,8,
       bits(0x40490fdb),&excluded,&other,&pc);
   if(result)return fail(f,pc?pc:0x291010,GH_CAMERA_UNSUPPORTED);
   if(other.handle&&!s->mode)s->mode=1;
  }else s->mode=0;
  if((p[0x2f4]==0&&p[0x2f5]==0x11)||number(b+0x510)>1)s->mode=1;
  /* 12CA60 uses the same first native player part examined for height. */
  if((word(p+0x15f4)&0x200000u)||(p[0x2b4]&&add(s->player_y,0.8f)>s->part_y)){
   s->mode=9;
   put(b+0x51c,0);
  }
  s->stage=4;
 }
 if(s->stage==4){
  uint32_t flags=word(p+0x15f4);if(flags&0x100000){s->mode=8;put(b+0x51c,15);}if(flags&0x1000000){s->mode=13;put(b+0x51c,15);}if(flags&0x1000){s->mode=4;put(b+0x51c,1);}if(s->mode>13)s->mode=0;
  uint32_t time=word(b+0x51c);float result[7];unsigned offsets[7]={0x400,0x404,0x408,0x410,0x414,0x418,0x420};
  if(time){put(b+0x51c,time-1);for(unsigned i=0;i<3;i++){result[i]=blend(number(b+0x400+i*4),s->offset[s->mode][i],weight);result[i+3]=blend(number(b+0x410+i*4),s->angle[s->mode][i],weight);}result[6]=blend(number(b+0x420),s->distance[s->mode],weight);}
  else{for(unsigned i=0;i<3;i++)result[i]=blend(number(b+0x400+i*4),number(b+0x440+i*4),weight);result[3]=blend(number(b+0x410),number(b+0x450),weight);result[5]=blend(number(b+0x418),number(b+0x458),weight);result[6]=blend(number(b+0x420),number(b+0x460),weight);
   int idle=p[0x2f4]==0&&(p[0x2f5]==0||p[0x2f5]==10),state3=p[0x2f4]==0&&p[0x2f5]==3;float offset=s->low_offset;if(word(p+0x690)&&(idle||state3||special))offset=s->high_offset;result[4]=blend(number(b+0x414),add(number(b+0x454),offset),weight);
  }
  for(unsigned i=0;i<7;i++)if(!isfinite(result[i]))return fail(f,0x13ab80,GH_CAMERA_NUMERIC);for(unsigned i=0;i<7;i++)store(b+offsets[i],result[i]);s->stage=5;
 }
 gh_camera_status e=aim(s,c,f);if(e)return e;follow->stage=0;follow->frontier=0;s->stage=0;s->pending=NULL;s->target_handle=0;return GH_CAMERA_OK;
}
gh_camera_status gh_game_camera_finish_follow_target_00139c88(gh_camera_envelope*s,gh_camera_follow*follow,
 const gh_player_target_bindings *targets,const gh_game_init_state *init,gh_frame_random *random,uint32_t*f){
 if(f)*f=0;fenv_t env;if(feholdexcept(&env))return GH_CAMERA_NUMERIC;
 if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_CAMERA_NUMERIC;}
 gh_camera_status e=finish(s,follow,targets,init,random,f);if(fesetenv(&env))return GH_CAMERA_NUMERIC;return e;
}
gh_camera_status gh_game_camera_finish_follow_00139c88(gh_camera_envelope*s,gh_camera_follow*follow,uint32_t*f){
 return gh_game_camera_finish_follow_target_00139c88(s,follow,NULL,NULL,NULL,f);
}
