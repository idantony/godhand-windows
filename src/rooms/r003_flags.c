#include "r003_flags.h"
#include "r100_scripts.h"
#include "../core/id_layout_rotation.h"
#include "../core/game_om_frame.h"
#include "../core/game_actor_matrix.h"
#include "../core/game_om041c.h"
#include "../core/game_scene_at_geometry.h"

#include <fenv.h>
#include <math.h>
#include <string.h>

enum {FLAG_COUNT=6};

static float add(float a,float b){volatile float v=a+b;return v;}
static float mul(float a,float b){volatile float v=a*b;return v;}

typedef struct {
    const gh_om_factory *factory;
    gh_r100_om_scalar_view other_view;
    void *other_context;
    const gh_om_object *matched_owner;
} flag_lookup;

static gh_r100_init_status object_view(void *context,uint32_t handle,gh_r100_om_view *out,uint32_t *frontier)
{
    flag_lookup *lookup=context;
    lookup->matched_owner=NULL;
    const gh_om_factory *factory=lookup->factory;
    void *found=NULL;
    if(gh_room_object_lookup(factory->bindings.pools,handle,GH_ROOM_OBJECT_OM,factory,&found)){
        *frontier=0x14fd98;
        if(!lookup->other_view)return GH_R100_INIT_BOUNDS;
        /* SearchOM checks the real kind before reading an OM name. */
        return lookup->other_view(lookup->other_context,handle,out,frontier);
    }
    const gh_om_object *object=found;
    lookup->matched_owner=object;
    *out=(gh_r100_om_view){object->view.bytes,object->view.size,object};
    return GH_R100_INIT_OK;
}

static int random_range(gh_game_mt *mt,float low,float high,float *out)
{
    uint32_t draw;
    if(gh_game_mt_next_0030f348(mt,&draw))return 0;
    uint32_t bits=gh_frame_jitter_bits_0031d020_word(draw);
    float jitter;
    memcpy(&jitter,&bits,4);
    const float half=mul(add(high,-low),0.5f);
    *out=add(add(mul(half,jitter),low),half);
    return 1;
}

static uint32_t move_flag(gh_om041c_state *flag,unsigned index,gh_game_mt *mt,gh_frame_random *random,
    float wind[3])
{
    const gh_title_player_view *view=&flag->common.model.root;
    float offset[3]={0,0,0.2f},angles[3],position[3],rotation[16],rotated[4];
    if(!random_range(mt,-0.5f,0.5f,offset)||!random_range(mt,0,1,offset+1))return 0x31d050;
    memcpy(angles,view->bytes+0x100,12);
    memcpy(position,view->alias_f0,12);
    uint32_t pc=0;
    if(gh_actor_matrix_rotation_00147728(angles,0,rotation,GH_STATIC_BINARY32_REFERENCE,&pc))
        return pc?pc:0x150830;
    if(gh_scene_at_apply_world_001508d8(rotation,offset,rotated))return 0x150830;

    uint8_t gust;
    const float direction[3]={0,0,-1};
    if(gh_frame_random_byte_0031cef8(random,&gust))return 0x31cef8;
    if(gust<8){
        float center[3],strength;
        if(fesetround(FE_TONEAREST))return 0x150830;
        for(unsigned j=0;j<3;j++)center[j]=add(position[j],rotated[j]);
        if(fesetround(FE_TOWARDZERO))return 0x150830;
        if(!random_range(mt,0.05f,0.15f,&strength))return 0x31d050;
        if(gh_om041c_add_wind_002ae218(flag,center,direction,0.7f,strength))
            return flag->frontier?flag->frontier:0x2ae218;
    }

    float strength=add(wind[0],-mul((float)index,0.5f));
    if(wind[1]<=strength)strength=add(add(wind[1],wind[1]),-strength);
    if(strength<0)strength=0;
    if(strength>wind[1])strength=wind[1];
    if(gh_om041c_add_wind_002ae218(flag,position,direction,3.0f,strength))
        return flag->frontier?flag->frontier:0x2ae218;
    wind[0]=add(wind[0],wind[2]);
    /* REL+AD0 is the original signed integer 6. F13 still holds 0.5
     * at REL+6C4, making the first reset range [0.2,0.5]. */
    if(add(add(wind[1],wind[1]),(float)FLAG_COUNT*0.5f)<wind[0]){
        wind[0]=0;
        if(!random_range(mt,0.2f,0.5f,wind+1)||!random_range(mt,0.0001f,0.05f,wind+2))
            return 0x31d050;
    }
    return 0;
}

gh_r003_status gh_room_move_flag_wind(gh_boot_work *work,void *wind_words,
    const gh_om_factory *factory,gh_game_mt *mt,gh_frame_random *random,
    gh_r100_om_scalar_view other_view,void *other_context,uint32_t relative,uint32_t *frontier)
{
    if(!frontier)return GH_R003_ARGUMENT;
    *frontier=relative;
    if(!work||!wind_words||!factory||!factory->bound||!mt||!random||
       factory->bindings.work!=work||random->policy!=GH_FRAME_CHOP_REFERENCE)
        return GH_R003_ARGUMENT;
    static const char *const names[FLAG_COUNT]={"om030","om031","om032","om033","om034","om035"};
    gh_om041c_state *flags[FLAG_COUNT]={0};
    flag_lookup lookup={.factory=factory,.other_view=other_view,.other_context=other_context};
    for(unsigned i=0;i<FLAG_COUNT;i++){
        gh_r100_om_view found;
        if(gh_r100_find_om_0014fd98(factory->bindings.pools,object_view,&lookup,names[i],&found,frontier))
            return GH_R003_CALLEE;
        if(!found.identity)continue;
        /* SearchOM returns immediately at the matching resolver visit. */
        const gh_om_object *object=lookup.matched_owner;
        if(!object||found.identity!=object||object->source.type!=0x41c||object->stage!=7||!object->initialization){
            *frontier=0x2ae218;
            return GH_R003_UNSUPPORTED;
        }
        flags[i]=(gh_om041c_state *)object->initialization;
        if(!flags[i]->initialized||flags[i]->common.object!=object){
            *frontier=0x2ae218;
            return GH_R003_ARGUMENT;
        }
    }
    float wind[3];
    memcpy(wind,wind_words,sizeof(wind));
    for(unsigned i=0;i<3;i++)if(!isfinite(wind[i])||wind[i]<0){
        *frontier=relative;
        return GH_R003_UNSUPPORTED;
    }
    fenv_t saved;
    if(fegetenv(&saved)||fesetround(FE_TOWARDZERO)){
        *frontier=relative;
        return GH_R003_UNSUPPORTED;
    }
    uint32_t pc=0;
    for(unsigned i=0;i<FLAG_COUNT&&!pc;i++)if(flags[i]){
        pc=move_flag(flags[i],i,mt,random,wind);
        memcpy(wind_words,wind,sizeof(wind));
    }
    if(fesetenv(&saved)&&!pc)pc=relative;
    *frontier=pc;
    return pc?GH_R003_CALLEE:GH_R003_OK;
}


gh_r003_status gh_r003_move_flags_000003d8(gh_r003_event *room,const gh_om_factory *factory,
    gh_game_mt *mt,gh_frame_random *random,gh_r100_om_scalar_view other_view,void *other_context,
    uint32_t *frontier)
{
    if(!frontier)return GH_R003_ARGUMENT;
    *frontier=0x3d8;
    if(!room||!room->initialized)return GH_R003_ARGUMENT;
    return gh_room_move_flag_wind(room->bindings.play.work,room->work.pointer,
        factory,mt,random,other_view,other_context,0x3d8,frontier);
}

static uint32_t r203_word(const uint8_t*p){uint32_t v;memcpy(&v,p,4);return v;}
/* Original R203 REL620, called by Move268. Four scalar words are the
 * room Init1A8 allocation: timer,phase,speed,amplitude (only first8 initialized). */
gh_r003_status gh_r203_move_flag_wind_00000620(gh_boot_work *work,void *wind_words,
 const gh_om_factory *factory,gh_game_mt *mt,gh_r100_om_scalar_view other_view,
 void *other_context,uint32_t *frontier)
{
 if(!frontier)return GH_R003_ARGUMENT;*frontier=0x620;
 if(!work||work->room!=0x203||!wind_words||!factory||!factory->bound||
    factory->bindings.work!=work||!mt)return GH_R003_ARGUMENT;
 flag_lookup lookup={.factory=factory,.other_view=other_view,.other_context=other_context};
 gh_r100_om_view found={0};
 if(gh_r100_find_om_0014fd98(factory->bindings.pools,object_view,&lookup,"flag_01",&found,frontier))return GH_R003_CALLEE;
 if(!found.identity){*frontier=0;return GH_R003_OK;} /* Original6A4: no timer/MT change. */
 const gh_om_object*o=lookup.matched_owner;
 if(!o||found.identity!=o||o->runtime_created||o->source.type!=0x40c||o->stage!=7||!o->initialization||
    o->view.size!=GH_OM40C_BYTES||o->view.bytes[0x2fe]!=0x0c||o->view.bytes[0x2ff]!=4||o->view.original_vtable214!=0x420ca0||
    r203_word(o->view.bytes+0x214)!=0x420ca0||!o->resource_manager||
    gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent)){
  *frontier=0x2ae218;return GH_R003_UNSUPPORTED;
 }
 gh_om041c_state*flag=(gh_om041c_state*)o->initialization;
 if(!flag->initialized||flag->common.object!=o||gh_om_registered_model_owner(&flag->common.model,NULL)!=o){*frontier=0x2ae218;return GH_R003_ARGUMENT;}
 float state[4];memcpy(state,wind_words,sizeof(state));
 if((r203_word((const uint8_t*)state)&0x7f800000u)==0x7f800000u)return GH_R003_UNSUPPORTED;
 fenv_t saved;if(fegetenv(&saved)||fesetround(FE_TOWARDZERO))return GH_R003_UNSUPPORTED;
 uint32_t pc=0;
 if(state[0]>0){
  /* Original854 subtracts binary32(1/30), not canonicalRate or a Move count. */
  state[0]=add(state[0],-0x1.111112p-5f);
  if(state[0]<=0){
   state[1]=0;
   if(!random_range(mt,0.003f,0.01f,state+2)||!random_range(mt,0.1f,0.32f,state+3))pc=0x31d050;
  }
 }else{
  if(!isfinite(state[1])||state[1]<0||state[1]>1||!isfinite(state[2])||state[2]<0.003f||state[2]>0.01f||
     !isfinite(state[3])||state[3]<0.1f||state[3]>0.32f){pc=0x620;goto finish;}
  float local[3]={add(mul(state[1],6.0f),-3.0f),2.5f,-0.2f};
  float angles[3],rotation[16],center[4],direction[4];uint32_t at=0;
  memcpy(angles,o->view.bytes+0x100,12);const float forward[3]={0,0,1};
  if(gh_actor_matrix_rotation_00147728(angles,0,rotation,GH_STATIC_BINARY32_REFERENCE,&at)||
     gh_scene_at_apply_world_001508d8(rotation,local,center)||
     gh_scene_at_apply_world_001508d8(rotation,forward,direction)){pc=at?at:0x150830;goto finish;}
  if(fesetround(FE_TONEAREST)){pc=0x150830;goto finish;}
  for(unsigned i=0;i<3;++i){float position;memcpy(&position,o->view.alias_f0+4*i,4);center[i]=add(center[i],position);}
  if(fesetround(FE_TOWARDZERO)){pc=0x150830;goto finish;}
  float cosine;const float theta=add(mul(state[1],0x1.921fb6p+2f),-0x1.921fb6p+1f);
  if(gh_id_cos_reference_001f7fb8(theta,&cosine)){pc=0x1f7fb8;goto finish;}
  float strength=mul(state[3],cosine);if(strength<0)strength=0;
  if(gh_om041c_add_wind_002ae218(flag,center,direction,1.7f,strength)){pc=flag->frontier?flag->frontier:0x2ae218;goto finish;}
  state[1]=add(state[1],state[2]);
  if(state[1]>=1&&!random_range(mt,1.0f,6.0f,state))pc=0x31d050;
 }
finish:
 if(fesetenv(&saved)&&!pc)pc=0x620;
 if(!pc)memcpy(wind_words,state,sizeof(state));
 *frontier=pc;return pc?GH_R003_UNSUPPORTED:GH_R003_OK;
}
