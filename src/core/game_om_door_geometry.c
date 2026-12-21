/* Original1BD228 readable nativecaller, noquery/geometryupdateack.*/
#include "game_om_door_geometry.h"
#include "id_layout_rotation.h"
#include <string.h>
#include <math.h>
#include <fenv.h>
static uint32_t w(const uint8_t*p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static unsigned h(const uint8_t*p){return p[0]|(unsigned)p[1]<<8;}static float add(float a,float b){volatile float n=a+b;return n;}static float mul(float a,float b){volatile float n=a*b;return n;}
gh_scene_placement_status gh_om_door_shared_from_elf(gh_om_door_shared*s,const void*data,size_t n){if(!s||!data)return GH_PLACE_ARGUMENT;if(s->initialized)return GH_PLACE_BUSY;const uint8_t*b=data;if(n<52||memcmp(b,"\177ELF\1\1\1",7)||h(b+18)!=8)return GH_PLACE_BOUNDS;size_t ph=w(b+28);unsigned stride=h(b+42),count=h(b+44);if(stride<32||count>128||ph>n||(size_t)count*stride>n-ph)return GH_PLACE_BOUNDS;const uint8_t*source=NULL;for(unsigned i=0;i<count;i++){const uint8_t*p=b+ph+(size_t)i*stride;uint32_t base=w(p+8),files=w(p+16),off=w(p+4);if(w(p)!=1||base>0x429290||(uint64_t)0x429290+96>(uint64_t)base+files)continue;if(off>n||files>n-off||source)return GH_PLACE_BOUNDS;source=b+off+0x429290-base;}if(!source)return GH_PLACE_BOUNDS;const uint8_t*ranges=NULL;for(unsigned i=0;i<count;i++){const uint8_t*p=b+ph+(size_t)i*stride;uint32_t base=w(p+8),files=w(p+16),off=w(p+4);if(w(p)!=1||base>0x4236c0||(uint64_t)0x4236c0+12>(uint64_t)base+files)continue;if(off>n||files>n-off||ranges)return GH_PLACE_BOUNDS;ranges=b+off+0x4236c0-base;}if(!ranges)return GH_PLACE_BOUNDS;const uint8_t*ranges322=NULL;for(unsigned i=0;i<count;i++){const uint8_t*p=b+ph+(size_t)i*stride;uint32_t base=w(p+8),files=w(p+16),off=w(p+4);if(w(p)!=1||base>0x424ed0||(uint64_t)0x424ed0+8>(uint64_t)base+files)continue;if(off>n||files>n-off||ranges322)return GH_PLACE_BOUNDS;ranges322=b+off+0x424ed0-base;}if(!ranges322)return GH_PLACE_BOUNDS;const uint8_t*ranges323=NULL;for(unsigned i=0;i<count;i++){const uint8_t*p=b+ph+(size_t)i*stride;uint32_t base=w(p+8),files=w(p+16),off=w(p+4);if(w(p)!=1||base>0x424fe0||(uint64_t)0x424fe0+8>(uint64_t)base+files)continue;if(off>n||files>n-off||ranges323)return GH_PLACE_BOUNDS;ranges323=b+off+0x424fe0-base;}if(!ranges323)return GH_PLACE_BOUNDS;const uint8_t*ranges346=NULL;for(unsigned i=0;i<count;i++){const uint8_t*p=b+ph+(size_t)i*stride;uint32_t base=w(p+8),files=w(p+16),off=w(p+4);if(w(p)!=1||base>0x426f30||(uint64_t)0x426f30+12>(uint64_t)base+files)continue;if(off>n||files>n-off||ranges346)return GH_PLACE_BOUNDS;ranges346=b+off+0x426f30-base;}if(!ranges346)return GH_PLACE_BOUNDS;memcpy(s->ranges346,ranges346,12);s->ranges346_initialized=1;memcpy(s->ranges323,ranges323,8);s->ranges323_initialized=1;memcpy(s->ranges322,ranges322,8);s->ranges322_initialized=1;memcpy(s->attributes,source,96);memcpy(s->ranges307,ranges,12);s->ranges307_initialized=1;s->initialized=1;return GH_PLACE_OK;}
gh_scene_placement_status gh_om_door_geometry_001bd228(gh_om_door_geometry*s,gh_om_object*o,gh_scene_dynamic_owner*owner,const gh_om_door_shared*shared,gh_static_transform_policy policy){if(!s||!o||!owner||!owner->bound||!shared||!shared->initialized||!o->view.bytes||o->view.size<0x648)return GH_PLACE_ARGUMENT;if(s->object&&(s->object!=o||s->owner!=owner))return GH_PLACE_BUSY;if(s->complete)return GH_PLACE_OK;if(policy!=GH_STATIC_BINARY32_REFERENCE){s->frontier=0x1bd228;return GH_PLACE_UNSUPPORTED;}float size[3],dimensions[3],offset[3]={0,0,0},rotation[3]={0,0,0};memcpy(size,o->view.bytes+0x610,12);for(unsigned j=0;j<3;j++)if(!isfinite(size[j])){s->frontier=0x1bd228;return GH_PLACE_UNSUPPORTED;}fenv_t saved;if(fegetenv(&saved)||fesetround(FE_TONEAREST)){s->frontier=0x1bd228;return GH_PLACE_UNSUPPORTED;}for(unsigned k=0;k<3;k++)dimensions[k]=add(size[k],.1f);offset[0]=mul(size[0],-.5f);offset[1]=mul(size[1],.5f);if(fesetenv(&saved)){s->frontier=0x1bd228;return GH_PLACE_UNSUPPORTED;}struct gh_scene_dynamic_box*box=NULL;int original=0;gh_scene_dynamic_status e=gh_scene_dynamic_box_create_0012ead8(owner,&o->view,o->view.bytes+0x80,offset,rotation,dimensions,shared->attributes,&box,&original);if(e){s->frontier=owner->frontier?owner->frontier:0x12ead8;return e==GH_DYNAMIC_MEMORY?GH_PLACE_MEMORY:GH_PLACE_UNSUPPORTED;}s->object=o;s->owner=owner;s->box=box;if(box&&gh_scene_dynamic_box_bind_slot(owner,box,&s->box)){if(gh_scene_dynamic_box_abort(owner,box))return GH_PLACE_BUSY;memset(s,0,sizeof(*s));return GH_PLACE_UNSUPPORTED;}uint32_t zero=0;memcpy(o->view.bytes+0x644,&zero,4);s->complete=1;s->frontier=0;return GH_PLACE_OK;}
gh_scene_placement_status gh_om_door_geometry_abort(gh_om_door_geometry*s){if(!s)return GH_PLACE_ARGUMENT;if(s->box){gh_scene_dynamic_status e=gh_scene_dynamic_box_abort(s->owner,s->box);if(e)return GH_PLACE_BUSY;}memset(s,0,sizeof(*s));return GH_PLACE_OK;}

static int initialized_door(const gh_om_door_geometry *state)
{
    return state&&state->complete&&state->object&&state->owner&&
           state->object->view.bytes&&state->object->view.size>=0x648&&
           (state->object->source.type==0x300||state->object->source.type==0x30f||state->object->source.type==0x314||state->object->source.type==0x354||state->object->source.type==0x420||state->object->source.type==0x42d||state->object->source.type==0x423||state->object->source.type==0x428||
            state->object->source.type==0x313||state->object->source.type==0x331||state->object->source.type==0x333);
}

gh_scene_placement_status gh_om_door_set_lock_001bd178(gh_om_door_geometry *state,int on)
{
    if(!initialized_door(state))return GH_PLACE_ARGUMENT;
    uint8_t *field=state->object->view.bytes+0x620;
    uint32_t flags=w(field);
    flags=on==1?flags|2u:flags&~2u;
    memcpy(field,&flags,4);
    return GH_PLACE_OK;
}

gh_scene_placement_status gh_om_door_release_collision_001bd3f0(gh_om_door_geometry *state)
{
    if(!initialized_door(state))return GH_PLACE_ARGUMENT;
    uint8_t *field=state->object->view.bytes+0x644;
    if(w(field))return GH_PLACE_UNSUPPORTED; /* Original pointer has a typed host representation. */
    if(!state->box)return GH_PLACE_OK;
    gh_scene_dynamic_box_view box;
    if(gh_scene_dynamic_box_view_at(state->owner,state->box,&box)||
       box.size!=0x190||box.actor!=&state->object->view||w(box.bytes+0x5c)!=0x41d558)
        return GH_PLACE_UNSUPPORTED;
    /* 12EC58 selects the 12DC88 deleting destructor (mode 3) for
       this box. The native owner uses the same unlink/free primitive. */
    if(gh_scene_dynamic_box_abort(state->owner,state->box))return GH_PLACE_BUSY;
    state->box=NULL;
    return GH_PLACE_OK;
}

gh_scene_placement_status gh_om_door_set_close_001bd120(gh_om_door_geometry *state)
{
    if(!initialized_door(state))return GH_PLACE_ARGUMENT;
    uint8_t *p=state->object->view.bytes;
    uint32_t flags=w(p+0x620);
    if((flags&3u)==1u&&p[0x2f4]<2){
        flags&=~1u;
        memcpy(p+0x620,&flags,sizeof(flags));
        p[0x2f4]=0;p[0x2f5]=2;p[0x2f6]=0;p[0x2f7]=0;
    }
    return GH_PLACE_OK;
}

gh_scene_placement_status gh_om_door_set_open_001bcfb0(gh_om_door_geometry *state,
    int direction,int immediate)
{
    if(!initialized_door(state))return GH_PLACE_ARGUMENT;
    uint8_t *p=state->object->view.bytes;
    uint32_t flags=w(p+0x620);
    if((flags&3)||p[0x2f4]>1)return GH_PLACE_OK;
    float yaw,target;
    memcpy(&yaw,p+0x104,sizeof(yaw));
    if(direction==0||direction==1){
        const uint32_t magnitude_bits=state->object->source.type==0x354?0x3fc90fdbu:0x3fdf66f3u;
        float magnitude;
        memcpy(&magnitude,&magnitude_bits,sizeof(magnitude));
        if(!isfinite(yaw))return GH_PLACE_UNSUPPORTED;
        fenv_t env;
        if(fegetenv(&env)||fesetround(FE_TONEAREST))return GH_PLACE_UNSUPPORTED;
        float rotated=add(yaw,direction?magnitude:-magnitude);
        gh_id_error status=gh_id_angle_reference_001f7d48(rotated,&target);
        if(fesetenv(&env)||status)return GH_PLACE_UNSUPPORTED;
    }else memcpy(&target,p+0x640,sizeof(target));
    memcpy(p+0x638,&yaw,sizeof(yaw));
    if(direction==0||direction==1)memcpy(p+0x640,&target,sizeof(target));
    flags|=1;
    memcpy(p+0x620,&flags,sizeof(flags));
    if(immediate)memcpy(p+0x104,&target,sizeof(target));
    else{
        p[0x2f4]=0;
        p[0x2f5]=1;
        p[0x2f6]=0;
        p[0x2f7]=0;
    }
    return GH_PLACE_OK;
}

gh_scene_placement_status gh_om_door_rebuild_collision_001bd228(gh_om_door_geometry *state,
    const gh_om_door_shared *shared,gh_static_transform_policy policy)
{
    if(!initialized_door(state))return GH_PLACE_ARGUMENT;
    if(state->box||w(state->object->view.bytes+0x644))return GH_PLACE_UNSUPPORTED;
    state->complete=0;
    gh_scene_placement_status status=gh_om_door_geometry_001bd228(state,state->object,
        state->owner,shared,policy);
    if(status)state->complete=1;
    return status;
}
