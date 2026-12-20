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

/* Original R507 CF0. Source names are REL1558; V0011's ELF export names
 * 3BD8C0, borrowed from the SAME mutable motion-IK globals. This is a task
 * interval, not another frame loop or RNG. Cursor resumes an actual callee. */
static const char*const r507_laundry_names[8]={"Lndry001","Lndry002","Lndry003","Lndry004","Lndry005","Lndry006","Lndry007","Lndry008"};
static uint32_t r507_owner(const gh_om_factory*f,const gh_om_object*o)
{
 if(!o||!o->registered||o->runtime_created||o->stage!=7||o->source.type!=0x430||!o->initialization||
    o->view.size!=GH_OL30_BYTES||o->view.original_vtable214!=0x422a80||r203_word(o->view.bytes+0x214)!=0x422a80||
    o->view.bytes[0x2fe]!=0x30||o->view.bytes[0x2ff]!=4||!o->resource_manager||!o->resource.file_extent_known||
    gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))return 0x2ae218;
 const gh_om041c_state*c=(const gh_om041c_state*)o->initialization;const gh_om_factory*owner=NULL;
 if(!c->initialized||c->common.object!=o||gh_om_registered_model_owner(&c->common.model,&owner)!=o||owner!=f)return 0x2ae218;
 return 0;
}
static uint32_t r507_find(gh_r507_wind*s,gh_r100_om_scalar_view other,void*context,const gh_om_object**out)
{
 *out=NULL;
 if(s->pending){void*found=NULL;
  if(gh_room_object_lookup(s->factory->bindings.pools,s->pending_handle,GH_ROOM_OBJECT_OM,s->factory,&found)||found!=s->pending)return 0x14fd98;
  const gh_om_object*o=found;
  if(r507_owner(s->factory,o)||o->resource.bytes!=s->pending_resource.bytes||o->resource.file_extent!=s->pending_resource.file_extent||
     gh_game_objects_validate_source(o->resource_manager,&s->pending_resource.source,s->pending_resource.bytes,s->pending_resource.file_extent))return 0x2ae218;
  *out=o;return 0;
 }
 flag_lookup lookup={.factory=s->factory,.other_view=other,.other_context=context};gh_r100_om_view found={0};uint32_t pc=0;
 if(gh_r100_find_om_0014fd98(s->factory->bindings.pools,object_view,&lookup,r507_laundry_names[s->cursor],&found,&pc))return pc?pc:0x14fd98;
 if(!found.identity)return 0;
 const gh_om_object*o=lookup.matched_owner;
 if(!o||found.identity!=o||r507_owner(s->factory,o))return 0x2ae218;
 s->pending=o;s->pending_handle=o->handle;s->pending_resource=o->resource;*out=o;return 0;
}
static void r507_next(gh_r507_wind*s){s->pending=NULL;s->pending_handle=0;s->pending_resource=(gh_object_view){0};++s->cursor;}
static uint32_t r507_seed(gh_game_mt*mt,float row[12])
{
 if(!random_range(mt,-1.8f,1.8f,row)||!random_range(mt,-.2f,.5f,row+1)||
    !random_range(mt,-.18f,.18f,row+4)||!random_range(mt,-.02f,.05f,row+5)||
    !random_range(mt,.05f,.45f,row+8))return 0x31d050;
 row[2]=.5f;row[6]=0;row[9]=30;return 0;
}
static uint32_t r507_update_words(gh_r507_wind*s,int initial)
{
 uint8_t words[0x180];memcpy(words,(uint8_t*)s->room_work+0x10,sizeof(words));gh_game_mt mt=*s->random;
 for(unsigned i=0;i<8;i++){
  float row[12];memcpy(row,words+0x30*i,sizeof(row));
  if(!initial){
   for(unsigned n=0;n<3;n++)if(!isfinite(row[n])||!isfinite(row[4+n]))return 0xcf0;
   if(!isfinite(row[8])||row[8]<.05f||row[8]>.45f||!isfinite(row[9])||row[9]<0||row[9]>30)return 0xcf0;
   if(fesetround(FE_TONEAREST))return 0xcf0;
   for(unsigned n=0;n<3;n++)row[n]=add(row[n],row[4+n]);
   if(fesetround(FE_TOWARDZERO))return 0xcf0;
   row[9]=add(row[9],-1);
  }
  if(initial||row[9]<=0){uint32_t pc=r507_seed(&mt,row);if(pc)return pc;}
  memcpy(words+0x30*i,row,sizeof(row));
 }
 memcpy((uint8_t*)s->room_work+0x10,words,sizeof(words));*s->random=mt;return 0;
}
static uint32_t r507_apply(gh_r507_wind*s,const gh_om_object*o,const gh_motion_ik_globals*g)
{
 if(!g||!g->initialized)return 0x150830;
 for(unsigned n=0;n<3;n++)if(!isfinite(g->default_axis[n]))return 0x150830;
 if(s->globals&&s->globals!=g)return 0x150830;s->globals=g;
 float row[12],rotation[16],angles[3],offset[4],direction[4],center[3];uint32_t pc=0;
 memcpy(row,(uint8_t*)s->room_work+0x10+0x30*s->cursor,sizeof(row));memcpy(angles,o->view.bytes+0x100,12);
 if(gh_actor_matrix_rotation_00147728(angles,0,rotation,GH_STATIC_BINARY32_REFERENCE,&pc)||
    gh_scene_at_apply_world_001508d8(rotation,row,offset)||
    gh_scene_at_apply_world_001508d8(rotation,g->default_axis,direction))return pc?pc:0x150830;
 float dot=mul(direction[0],g->default_axis[0]);dot=add(dot,mul(direction[1],g->default_axis[1]));dot=add(dot,mul(direction[2],g->default_axis[2]));
 if(dot<0)for(unsigned n=0;n<3;n++)direction[n]=-direction[n];
 if(fesetround(FE_TONEAREST))return 0x150830;
 for(unsigned n=0;n<3;n++){float position;memcpy(&position,o->view.alias_f0+4*n,4);center[n]=add(position,offset[n]);}
 if(fesetround(FE_TOWARDZERO))return 0x150830;
 gh_om041c_state*c=(gh_om041c_state*)o->initialization;
 if(gh_om041c_add_wind_002ae218(c,center,direction,.7f,row[8]))return c->frontier?c->frontier:0x2ae218;
 return 0;
}
gh_r003_status gh_r507_move_wind_00000cf0(gh_r507_wind*s,gh_boot_work*work,void*words,size_t bytes,
 const gh_om_factory*f,gh_game_mt*mt,const gh_motion_ik_globals*g,gh_r100_om_scalar_view other,void*context,uint32_t*frontier)
{
 if(!frontier)return GH_R003_ARGUMENT;*frontier=0xcf0;
 if(!s||!work||work->room!=0x507||!words||bytes<0x190||!f||!f->bound||f->bindings.work!=work||!mt)return GH_R003_ARGUMENT;
 if(!s->stage){s->native_identity=s;s->work=work;s->factory=f;s->objects=f->objects;s->random=mt;s->room_work=words;s->room_bytes=bytes;s->stage=1;}
 if(s->native_identity!=s||s->work!=work||s->factory!=f||s->objects!=f->objects||s->random!=mt||s->room_work!=words||s->room_bytes!=bytes||s->stage>4||s->cursor>8)return GH_R003_ARGUMENT;
 fenv_t saved;if(fegetenv(&saved)||fesetround(FE_TOWARDZERO))return GH_R003_UNSUPPORTED;uint32_t pc=0;
 if(s->stage==1){
  while(s->cursor<8){const gh_om_object*o;pc=r507_find(s,other,context,&o);if(pc)goto finish;
   if(o){gh_om041c_state*c=(gh_om041c_state*)o->initialization;
    if(gh_ol30_reset_pose_00182ff8(c)){pc=c->frontier?c->frontier:0x182ff8;goto finish;}}
   r507_next(s);
  }
  s->stage=2;s->cursor=0;
 }
 if(s->stage==2){pc=r507_update_words(s,1);if(pc)goto finish;s->stage=3;}
 if(s->stage==3){pc=r507_update_words(s,0);if(pc)goto finish;s->stage=4;s->cursor=0;}
 while(s->cursor<8){const gh_om_object*o;pc=r507_find(s,other,context,&o);if(pc)goto finish;
  if(o){pc=r507_apply(s,o,g);if(pc)goto finish;}
  r507_next(s);
 }
 s->stage=3;s->cursor=0;
finish:
 if(fesetenv(&saved)&&!pc)pc=0xcf0;*frontier=pc;return pc?GH_R003_UNSUPPORTED:GH_R003_OK;
}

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
