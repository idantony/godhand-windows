/* Original cOmSub position1/9 and angular2/A numeric service. Public MIT SubInit/cOmSub
 * wrappers and the existing verified R1051C3FC0 path; original zero-ramp
 * guards1C4418/4510. No actor lookup, invented trajectory or device work. */
#include "game_om_sub.h"
#include "game_title_player.h"
#include "game_actor_matrix.h"
#include "game_actor_light_normalize.h"
#include <math.h>
#include <fenv.h>
#include <string.h>
static uint32_t word(const void*p){uint32_t v;memcpy(&v,p,4);return v;}
static void put_word(void*p,uint32_t v){memcpy(p,&v,4);}
static float gate_float(const void*p){float v;memcpy(&v,p,4);return v;}
static float gate_vector_add(float a,float b){volatile float v=a+b;return v;}
static float gate_vector_mul(float a,float b){volatile float v=a*b;return v;}
static float gate_vector_div(float a,float b){volatile float v=a/b;return v;}
static int gate_round(fenv_t *saved){if(fegetenv(saved))return 0;if(!fesetround(FE_TONEAREST))return 1;(void)fesetenv(saved);return 0;}

gh_actor_motion_status gh_om_sub_reverse_001c7ca0(uint8_t *work,size_t bytes,int reverse,float initial[3],uint32_t *frontier)
{
 if(!work||bytes<GH_OM_SUB_BYTES||!initial||!frontier||(reverse!=0&&reverse!=1))return GH_ACTOR_MOTION_ARGUMENT;
 *frontier=0x1c7138;
 float base[3],raised[3],angles[3],turned[3],offset[3],rotation[3];
 memcpy(base,work+0x70,12);memcpy(angles,work+0x80,12);memcpy(offset,work+0x90,12);memcpy(rotation,work+0xa0,12);
 for(unsigned i=0;i<3;i++)if(!isfinite(base[i])||!isfinite(angles[i])||!isfinite(offset[i])||!isfinite(rotation[i]))return GH_ACTOR_MOTION_UNSUPPORTED;
 fenv_t saved;if(!gate_round(&saved))return GH_ACTOR_MOTION_UNSUPPORTED;
 for(unsigned i=0;i<3;i++){raised[i]=gate_vector_add(base[i],offset[i]);turned[i]=gate_vector_add(angles[i],rotation[i]);}
 if(fesetenv(&saved))return GH_ACTOR_MOTION_UNSUPPORTED;
 memcpy(work+0xb0,reverse?base:raised,12);memcpy(work+0xd0,reverse?raised:base,12);
 memcpy(work+0xc0,reverse?angles:turned,12);memcpy(work+0xe0,reverse?turned:angles,12);
 work[0]=0;work[1]=(uint8_t)reverse;
 put_word(work+0x130,word(work+(reverse?0x13c:0x138)));put_word(work+0x134,word(work+(reverse?0x138:0x13c)));
 memcpy(initial,reverse?raised:base,12);*frontier=0;return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_om_sub_step_001c3fc0(uint8_t *work,size_t bytes,float enemy_rate,float canonical_rate,
 gh_game_mt *random,gh_om_sub_output *output,uint32_t *frontier)
{
 if(!work||bytes<GH_OM_SUB_BYTES||!random||!output||!frontier)return GH_ACTOR_MOTION_ARGUMENT;
 *output=(gh_om_sub_output){0};*frontier=0x1c3fc0;
 const float in=gate_float(work+0x130),out=gate_float(work+0x134);
 const int rotation=(work[3]&3u)==2;
 if(work[2]||(work[3]!=1&&work[3]!=9&&work[3]!=2&&work[3]!=10)||work[0]>7||!isfinite(in)||!isfinite(out)||in<0||out<0||(double)in+(double)out>=1||
    !isfinite(gate_float(work+0x30))||gate_float(work+0x30)<=0)return GH_ACTOR_MOTION_UNSUPPORTED;
    float elapsed=gate_float(work+0x2c);
    const float total=gate_float(work+0x30);
    if(!isfinite(elapsed)||!isfinite(total)||!isfinite(enemy_rate)||enemy_rate<=0||
       !isfinite(canonical_rate)||canonical_rate<0)
        return GH_ACTOR_MOTION_UNSUPPORTED;
    fenv_t saved;
    if(!gate_round(&saved))return GH_ACTOR_MOTION_UNSUPPORTED;
    elapsed=gate_vector_add(elapsed,gate_vector_mul(enemy_rate,canonical_rate));
    if(!isfinite(elapsed)){
        (void)fesetenv(&saved);
        return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    float vibration=0,angular_vibration[3]={0};
    float direction[4]={0};
    if(rotation&&(work[3]&8u)){
        float raw[3];memcpy(raw,work+0xa0,12);
        /* 1C6E48 ->101E28/1F7DF8 length, reciprocal and XYZ products
         * have the same binary32 normalization as the shared30A370 leaf. */
        if(gh_actor_light_normalize_0030a370(raw,direction,GH_STATIC_BINARY32_REFERENCE,frontier)){
            (void)fesetenv(&saved);return GH_ACTOR_MOTION_UNSUPPORTED;
        }
    }
    if(work[3]&8u){
        uint32_t raw,angular;
        if(gh_game_mt_next_0030f348(random,&raw)||gh_game_mt_next_0030f348(random,&angular)){
            (void)fesetenv(&saved);
            *frontier=0x31d020;
            return GH_ACTOR_MOTION_CALLEE;
        }
        const uint32_t jitter_bits=gh_frame_jitter_bits_0031d020_word(raw);
        const float amp=gate_float(work+(elapsed<=gate_float(work+0x140)?0x148:
            elapsed>gate_vector_add(total,-gate_float(work+0x144))?0x150:0x14c));
        vibration=gate_vector_mul(0.01f,gate_vector_mul(gate_float(&jitter_bits),amp));
        if(rotation){
            const uint32_t bits=gh_frame_jitter_bits_0031d020_word(angular),radians=0x3c8efa35u;
            const float amplitude=gate_vector_mul(gate_float(&bits),amp);
            for(unsigned i=0;i<3;i++)angular_vibration[i]=gate_vector_mul(
                gate_vector_mul(direction[i],gate_float(&radians)),amplitude);
        }
    }
    float start[3],base[3],extra[3]={0,vibration,0};
    memcpy(start,work+0xd0,sizeof(start));
    memcpy(base,work+0xb0,sizeof(base));
    if(rotation)memcpy(extra,angular_vibration,12);
    float accel=gate_float(work+0x34),coast=gate_float(work+0x38),decel=gate_float(work+0x3c);
    if(!work[0]){
        /* The same in/out values were validated above. */
        const float sum=gate_vector_add(in,out);
        const float rem=gate_vector_add(1,-sum);
        const float ratio=gate_vector_div(rem,gate_vector_add(rem,gate_vector_mul(sum,0.5f)));
        accel=gate_vector_mul(total,in);
        decel=gate_vector_mul(total,out);
        coast=gate_vector_add(total,-gate_vector_add(accel,decel));
        memcpy(work+0x34,&accel,4);
        memcpy(work+0x38,&coast,4);
        memcpy(work+0x3c,&decel,4);
        for(unsigned lane=0;lane<(rotation?2u:1u);lane++)for(unsigned i=0;i<3;++i){
            const float from=lane?gate_float(work+0xe0+i*4):start[i];
            const float to=lane?gate_float(work+0xc0+i*4):base[i];
            const float distance=gate_vector_add(to,-from);
            const float middle=gate_vector_mul(distance,ratio);
            const float ramp=gate_vector_add(distance,-middle);
            const float first=sum>0?gate_vector_mul(ramp,gate_vector_div(in,sum)):0;
            const float last=gate_vector_add(ramp,-first);
            const float acceleration=accel>0?gate_vector_mul(first,gate_vector_div(2,gate_vector_mul(accel,accel))):0;
            const float braking=decel>0?gate_vector_mul(last,gate_vector_div(-2,gate_vector_mul(decel,decel))):0;
            const float velocity=coast>0?gate_vector_mul(middle,gate_vector_div(1,coast)):0;
            memcpy(work+(lane?0x110:0xf0)+i*4,&acceleration,4);
            memcpy(work+(lane?0x120:0x100)+i*4,&braking,4);
            memcpy(work+(lane?0x60:0x50)+i*4,&velocity,4);
        }
        elapsed=1;
        work[0]=1;
    }
    if(rotation){memcpy(start,work+0xe0,12);memcpy(base,work+0xc0,12);}
    memcpy(work+0x2c,&elapsed,4);
    const float coast_end=gate_vector_add(accel,coast);
    if(work[0]==7){
        output->moving=0;
        if(fesetenv(&saved))return GH_ACTOR_MOTION_UNSUPPORTED;*frontier=0;return GH_ACTOR_MOTION_OK;
    }
    if(elapsed>gate_vector_add(coast_end,decel)){
        work[0]=7;
        if(fesetenv(&saved))return GH_ACTOR_MOTION_UNSUPPORTED;
        output->count=1;output->moving=0;memcpy(output->value[0],base,12);
        *frontier=0;return GH_ACTOR_MOTION_OK;
    }
    work[0]=(uint8_t)(elapsed<=accel?1:elapsed<=coast_end?3:5);
    const float ramp_elapsed=work[0]==1?elapsed:accel;
    const float ramp_sq=gate_vector_mul(gate_vector_mul(ramp_elapsed,ramp_elapsed),0.5f);
    for(unsigned i=0;i<3;++i){
        const float acceleration=gate_float(work+(rotation?0x110:0xf0)+i*4);
        const float velocity=gate_float(work+(rotation?0x60:0x50)+i*4);
        float shift=gate_vector_mul(acceleration,ramp_sq);
        if(work[0]==3)
            shift=gate_vector_add(shift,gate_vector_mul(velocity,gate_vector_add(elapsed,-accel)));
        else if(work[0]==5){
            const float time=gate_vector_add(elapsed,-coast_end);
            shift=gate_vector_add(shift,gate_vector_mul(velocity,coast));
            shift=gate_vector_add(shift,gate_vector_mul(velocity,time));
            const float braking=gate_float(work+(rotation?0x120:0x100)+i*4);
            shift=gate_vector_add(shift,gate_vector_mul(braking,gate_vector_mul(gate_vector_mul(time,time),0.5f)));
        }
        extra[i]=gate_vector_add(shift,extra[i]);
    }
    if(fesetenv(&saved))return GH_ACTOR_MOTION_UNSUPPORTED;
    output->count=2;output->relative[1]=1;output->moving=1;
    memcpy(output->value[0],start,12);memcpy(output->value[1],extra,12);
    *frontier=0;return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status sub_target(gh_om_sub_binding *s,uint32_t *frontier)
{
 gh_actor_model *m=s->model;
 if(!m||m->native_identity!=m||!m->bound||!m->parts_ready||!m->ready||
    m->root.bytes!=s->root_identity||m->root.size<0x114)return GH_ACTOR_MOTION_ARGUMENT;
 if(s->part_index>=0){
  const gh_actor_part *part=NULL;
  if(gh_actor_model_part_at(m,(unsigned)s->part_index,&part)||part!=s->part||
     !part||!part->bytes||part->alias_d0!=s->position||part->bytes+0x100!=s->angles){
   *frontier=0x14bfe0;return GH_ACTOR_MOTION_UNSUPPORTED;
  }
 }else if(s->part_index!=-1||m->root.alias_f0!=s->position||m->root.bytes+0x100!=s->angles)
  return GH_ACTOR_MOTION_ARGUMENT;
 return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_om_sub_apply_translation(gh_om_sub_binding *s,const float value[3],
 int relative,int refresh,uint32_t *frontier)
{
 if(!s||!value||!frontier||(relative!=0&&relative!=1))return GH_ACTOR_MOTION_ARGUMENT;
 *frontier=0x1c7310;gh_actor_motion_status status=sub_target(s,frontier);if(status)return status;
 /* Unknown guest mount words are not native object references. The R105
  * adapter keeps its existing typed mounted actors outside this binding. */
 if(!s->record||s->record_bytes<GH_OM_SUB_BYTES)return GH_ACTOR_MOTION_ARGUMENT;
 for(unsigned offset=0x0c;offset<=0x28;offset+=4)if(word(s->record+offset))return GH_ACTOR_MOTION_UNSUPPORTED;
 float position[3];memcpy(position,s->position,12);
 for(unsigned i=0;i<3;i++)if(!isfinite(position[i])||!isfinite(value[i]))return GH_ACTOR_MOTION_UNSUPPORTED;
 fenv_t saved;if(!gate_round(&saved))return GH_ACTOR_MOTION_UNSUPPORTED;
 for(unsigned i=0;i<3;i++){
  const float delta=relative?value[i]:gate_vector_add(value[i],-position[i]);
  position[i]=gate_vector_add(position[i],delta);
 }
 if(fesetenv(&saved))return GH_ACTOR_MOTION_UNSUPPORTED;
 memcpy(s->position,position,12);
 if(refresh&&gh_actor_model_update_hierarchy_00149eb8(s->model,GH_STATIC_BINARY32_REFERENCE)){
  *frontier=s->model->frontier?s->model->frontier:0x149eb8;return GH_ACTOR_MOTION_CALLEE;
 }
 *frontier=0;return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status sub_init(gh_om_sub_binding *s,uint8_t *record,size_t bytes,
 gh_actor_model *model,int32_t part_index,unsigned count,const float offset[3],float in,float out,unsigned mode,uint32_t *frontier)
{
 if(!s||!record||bytes<GH_OM_SUB_BYTES||!model||!offset||!frontier||!count||count>0x1000000u||
    !isfinite(in)||!isfinite(out)||in<0||out<0||(double)in+(double)out>=1)return GH_ACTOR_MOTION_ARGUMENT;
 for(unsigned i=0;i<3;i++)if(!isfinite(offset[i]))return GH_ACTOR_MOTION_ARGUMENT;
 *frontier=0x1c6898;
 if(s->stage){
  if(s->model!=model||s->record!=record||s->record_bytes!=bytes||s->part_index!=part_index||s->count!=count||
     (record[3]&3u)!=mode||memcmp(s->offset_bits,offset,12)||memcmp(s->ramp_bits,&in,4)||memcmp(s->ramp_bits+1,&out,4))return GH_ACTOR_MOTION_BUSY;
  if(s->stage==2){*frontier=0;return GH_ACTOR_MOTION_OK;}
 }else{
  for(unsigned field=0x0c;field<=0x28;field+=4)if(word(record+field)){
   *frontier=0x1c7310;return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  if(model->native_identity!=model||!model->bound||!model->parts_ready||!model->ready||
     !model->root.bytes||model->root.size<0x114)return GH_ACTOR_MOTION_ARGUMENT;
  gh_om_sub_binding binding={.model=model,.root_identity=model->root.bytes,.record=record,
    .record_bytes=bytes,.part_index=part_index,.count=count};
  if(part_index>=0){
   if(gh_actor_model_part_at(model,(unsigned)part_index,&binding.part)||!binding.part||!binding.part->bytes){
    *frontier=0x14bfe0;return GH_ACTOR_MOTION_UNSUPPORTED;
   }
   binding.position=binding.part->alias_d0;binding.angles=binding.part->bytes+0x100;
  }else if(part_index==-1){binding.position=model->root.alias_f0;binding.angles=model->root.bytes+0x100;}
  else return GH_ACTOR_MOTION_ARGUMENT;
  if(!binding.position||sub_target(&binding,frontier))return GH_ACTOR_MOTION_ARGUMENT;
  float base[3],angles[3];memcpy(base,binding.position,12);memcpy(angles,binding.angles,12);
  for(unsigned i=0;i<3;i++)if(!isfinite(base[i])||!isfinite(angles[i]))return GH_ACTOR_MOTION_UNSUPPORTED;
  memcpy(binding.offset_bits,offset,12);memcpy(binding.ramp_bits,&in,4);memcpy(binding.ramp_bits+1,&out,4);
  /* MIT cOmSub_initMove1_pos/001C6968/SubInit_init. Opaque references+4/+8
   * and+40 are represented by binding, not truncated native addresses. */
  memcpy(record+0x70,base,12);memcpy(record+0x80,angles,12);
  memcpy(record+0x90,mode==2?base:offset,12);memcpy(record+0xa0,mode==2?offset:angles,12);
  record[0]=0;record[2]=0;record[3]=(uint8_t)mode;
  const float total=(float)count;memcpy(record+0x30,&total,4);
  memcpy(record+0x130,&in,4);memcpy(record+0x134,&out,4);
  memcpy(record+0x138,&in,4);memcpy(record+0x13c,&out,4);
  gh_actor_motion_status status=gh_om_sub_reverse_001c7ca0(record,bytes,0,binding.initial,frontier);
  if(status)return status;
  binding.stage=1;*s=binding;
 }
 gh_actor_motion_status status=mode==2?
  gh_om_sub_apply_rotation(s,(const float*)(const void*)(record+0xe0),0,1,frontier):
  gh_om_sub_apply_translation(s,s->initial,0,1,frontier);
 if(!status)s->stage=2;
 return status;
}

/* 1C7310/1C77D8 angular lane: form desired-current, add to current,
 * wrap XYZ by1F7DA0, then1C762C/1C7AF4 refresh the owning model. */
gh_actor_motion_status gh_om_sub_apply_rotation(gh_om_sub_binding *s,const float value[3],int relative,int refresh,uint32_t *pc)
{
 if(!s||!value||!pc||(relative!=0&&relative!=1))return GH_ACTOR_MOTION_ARGUMENT;
 *pc=0x1c7310;gh_actor_motion_status e=sub_target(s,pc);if(e)return e;
 if(!s->record||s->record_bytes<GH_OM_SUB_BYTES)return GH_ACTOR_MOTION_ARGUMENT;
 for(unsigned o=0xc;o<=0x28;o+=4)if(word(s->record+o))return GH_ACTOR_MOTION_UNSUPPORTED;
 float old[4],next[4],wrapped[4];memcpy(old,s->angles,16);memcpy(next,old,16);
 for(unsigned i=0;i<3;i++)if(!isfinite(old[i])||!isfinite(value[i]))return GH_ACTOR_MOTION_UNSUPPORTED;
 fenv_t env;if(!gate_round(&env))return GH_ACTOR_MOTION_UNSUPPORTED;
 for(unsigned i=0;i<3;i++){float delta=relative?value[i]:gate_vector_add(value[i],-old[i]);next[i]=gate_vector_add(old[i],delta);}
 if(fesetenv(&env))return GH_ACTOR_MOTION_UNSUPPORTED;
 if(gh_actor_euler_adjust_001f7da0(next,wrapped,GH_STATIC_BINARY32_REFERENCE,pc))return GH_ACTOR_MOTION_UNSUPPORTED;
 memcpy(s->angles,wrapped,12);
 if(refresh&&gh_actor_model_update_hierarchy_00149eb8(s->model,GH_STATIC_BINARY32_REFERENCE)){
  /* The numeric result remains pending. Restore the Euler publication so
   * retrying a relative output cannot accumulate it twice. Matrix writes
   * remain unfinished until the same hierarchy call returns completely. */
  memcpy(s->angles,old,12);*pc=s->model->frontier?s->model->frontier:0x149eb8;return GH_ACTOR_MOTION_CALLEE;
 }
 *pc=0;return GH_ACTOR_MOTION_OK;
}
/* Same original1C3F38 position lane. Numeric output/MT are retained when
 * the following hierarchy refresh cannot complete; never evaluate twice. */

/* Original SubInit2/1C6B68 root binding, limited to its verified floor-50,
 * bounce0 contract. Init may be called again for a reflected cannonball. */
gh_actor_motion_status gh_om_sub_ballistic_init_parameters_001c6b68(gh_om_sub_binding *s, uint8_t *r,
                                                                    size_t n, gh_actor_model *m,
                                                                    const float velocity[3], float fall,
                                                                    float boundary, float bounce,
                                                                    uint32_t *pc)
{
  if (!s || !r || n < GH_OM_SUB_BYTES || !m || !velocity || !pc || !isfinite(fall) || !isfinite(boundary) ||
      !isfinite(bounce))
    return GH_ACTOR_MOTION_ARGUMENT;
  *pc = 0x1c6b68;
  gh_om_sub_binding b = {.model = m,
                         .root_identity = m->root.bytes,
                         .record = r,
                         .record_bytes = n,
                         .position = m->root.alias_f0,
                         .angles = m->root.bytes ? m->root.bytes + 0x100 : NULL,
                         .part_index = -1,
                         .count = 8,
                         .stage = 2};
  if (sub_target(&b, pc))
    return GH_ACTOR_MOTION_ARGUMENT;
  for (unsigned k = 0; k < 3; k++)
    if (!isfinite(velocity[k]) || !isfinite(gate_float(b.position + 4 * k)) ||
        !isfinite(gate_float(b.angles + 4 * k)))
      return GH_ACTOR_MOTION_ARGUMENT;
  for (unsigned k = 0xc; k <= 0x28; k += 4)
    if (word(r + k))
      return GH_ACTOR_MOTION_UNSUPPORTED;
  if (r[1])
    return GH_ACTOR_MOTION_UNSUPPORTED;
  memcpy(r + 0x70, b.position, 12);
  memcpy(r + 0x80, b.angles, 12);
  memcpy(r + 0x50, velocity, 12);
  memset(r + 0x90, 0, 12);
  memcpy(r + 0x94, &boundary, 4);
  memset(r + 0xf0, 0, 12);
  memcpy(r + 0xf4, &fall, 4);
  memcpy(r + 0x154, &bounce, 4);
  memcpy(r + 0xd0, r + 0x70, 12);
  memcpy(r + 0xe0, r + 0x80, 12);
  memcpy(r + 0xb0, r + 0x70, 12);
  memcpy(r + 0xc0, r + 0x80, 12);
  fenv_t env;
  if (!gate_round(&env))
    return GH_ACTOR_MOTION_UNSUPPORTED;
  float floor = gate_vector_add(gate_float(r + 0x74), boundary);
  memcpy(r + 0xb4, &floor, 4);
  if (fesetenv(&env))
    return GH_ACTOR_MOTION_UNSUPPORTED;
  r[0] = 0;
  r[2] = 2;
  r[3] = 0x10;
  *s = b;
  *pc = 0;
  return GH_ACTOR_MOTION_OK;
}
/* Original OM3B2 SetMove fixes the generic SubInit2 boundary/bounce. */
gh_actor_motion_status gh_om_sub_ballistic_init_001c6b68(gh_om_sub_binding *s, uint8_t *r, size_t n,
                                                         gh_actor_model *m, const float velocity[3],
                                                         float fall, uint32_t *pc)
{
  return gh_om_sub_ballistic_init_parameters_001c6b68(s, r, n, m, velocity, fall, -50.0f, 0.0f, pc);
}

gh_actor_motion_status gh_om_sub_ballistic_move_001c3f38(gh_om_sub_binding *s,
                                                         gh_om_sub_rotation_call *call, float enemy_rate,
                                                         float rate, int *moving, uint32_t *pc)
{
  if (!s || !call || !moving || !pc || s->stage != 2 || !s->record || s->record_bytes < GH_OM_SUB_BYTES ||
      !isfinite(enemy_rate) || enemy_rate <= 0 || !isfinite(rate) || rate < 0)
    return GH_ACTOR_MOTION_ARGUMENT;
  *pc = 0x1c5f48;
  gh_actor_motion_status e = sub_target(s, pc);
  if (e)
    return e;
  uint8_t *r = s->record;
  if (r[1] || r[2] != 2 || r[3] != 0x10 || r[0] > 3 || word(r + 0x90) || word(r + 0x98) ||
      !isfinite(gate_float(r + 0x94)) || !isfinite(gate_float(r + 0xb4)) ||
      !isfinite(gate_float(r + 0xf4)) || !isfinite(gate_float(r + 0x154)))
    return GH_ACTOR_MOTION_UNSUPPORTED;
  if (call->pending) {
    if (call->native_identity != call || call->binding != s || call->flags != 0x10 ||
        call->output.count != 1 || call->output.relative[0] != 1 || call->applied > 1)
      return GH_ACTOR_MOTION_ARGUMENT;
  } else {
    call->output = (gh_om_sub_output){0};
    float target[3] = {0}, before[3];
    memcpy(before, s->position, 12);
    for (unsigned k = 0; k < 3; k++)
      if (!isfinite(before[k]) || !isfinite(gate_float(r + 0x50 + 4 * k)))
        return GH_ACTOR_MOTION_UNSUPPORTED;
    fenv_t env;
    if (!gate_round(&env))
      return GH_ACTOR_MOTION_UNSUPPORTED;
    float elapsed = gate_vector_add(gate_float(r + 0x2c), 1.0f);
    memcpy(r + 0x2c, &elapsed, 4);
    if (!r[0]) {
      r[0] = 1;
      put_word(r + 0x2c, 0x3f800000u);
    }
    if (r[0] == 1) {
      const float step = gate_vector_mul(enemy_rate, rate);
      for (unsigned k = 0; k < 3; k++) {
        float v = gate_vector_add(gate_float(r + 0x50 + 4 * k),
                                  gate_vector_mul(gate_float(r + 0xf0 + 4 * k), step));
        memcpy(r + 0x50 + 4 * k, &v, 4);
        target[k] = gate_vector_mul(v, step);
      }
      const float floor = gate_float(r + 0xb4), fall = gate_float(r + 0xf4),
                  next_y = gate_vector_add(before[1], target[1]);
      if ((fall > 0 && !(next_y < floor)) || (fall <= 0 && !(floor < next_y))) {
        /* 1C6474 clamps the current crossing displacement before1C662C
     * multiplies velocity by -bounce. Strict abs(fall)<abs(new velocity)
     * retains state1; otherwise original2->3 fixes the final boundary. */
        const float old_velocity = gate_float(r + 0x54);
        target[1] =
            gate_vector_add(target[1], -gate_vector_add(gate_vector_add(before[1], old_velocity), -floor));
        const float bounced = gate_vector_mul(old_velocity, -gate_float(r + 0x154));
        memcpy(r + 0x54, &bounced, 4);
        if (!(fabsf(fall) < fabsf(bounced))) {
          target[1] = gate_vector_add(floor, -before[1]);
          r[0] = 3;
        }
      }
    }
    if (fesetenv(&env))
      return GH_ACTOR_MOTION_UNSUPPORTED;
    call->output.count = 1;
    call->output.relative[0] = 1;
    call->output.moving = (uint8_t)(r[0] == 1);
    memcpy(call->output.value[0], target, 12);
    call->native_identity = call;
    call->binding = s;
    call->flags = 0x10;
    call->pending = 1;
    call->applied = 0;
  }
  if (!call->applied) {
    e = gh_om_sub_apply_translation(s, call->output.value[0], 1, 0, pc);
    if (e)
      return e;
    call->applied = 1;
  }
  if (gh_actor_model_update_hierarchy_00149eb8(s->model, GH_STATIC_BINARY32_REFERENCE)) {
    *pc = s->model->frontier ? s->model->frontier : 0x149eb8;
    return GH_ACTOR_MOTION_CALLEE;
  }
  *moving = call->output.moving;
  *call = (gh_om_sub_rotation_call){0};
  *pc = 0;
  return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_om_sub_position_move_001c3f38(gh_om_sub_binding *s,gh_om_sub_rotation_call *call,
 float enemy_rate,float rate,gh_game_mt *random,int *moving,uint32_t *pc)
{
 if(!s||!call||!random||!moving||!pc||s->stage!=2||!s->record||s->record_bytes<GH_OM_SUB_BYTES)return GH_ACTOR_MOTION_ARGUMENT;
 *pc=0x1c3f38;gh_actor_motion_status e=sub_target(s,pc);if(e)return e;
 if(s->record[2]||(s->record[3]!=1&&s->record[3]!=9))return GH_ACTOR_MOTION_UNSUPPORTED;
 if(call->pending){if(call->native_identity!=call||call->binding!=s||call->flags!=s->record[3]||!call->output.count||call->output.count>2||call->applied>call->output.count||call->output.relative[0]||(call->output.count==2?(!call->output.moving||call->output.relative[1]!=1):call->output.moving))return GH_ACTOR_MOTION_ARGUMENT;}
 else{e=gh_om_sub_step_001c3fc0(s->record,s->record_bytes,enemy_rate,rate,random,&call->output,pc);if(e)return e;
  call->native_identity=call;call->binding=s;call->flags=s->record[3];call->pending=1;call->applied=0;}
 while(call->applied<call->output.count){unsigned i=call->applied;e=gh_om_sub_apply_translation(s,call->output.value[i],call->output.relative[i],0,pc);if(e)return e;call->applied++;}
 if(call->output.count&&gh_actor_model_update_hierarchy_00149eb8(s->model,GH_STATIC_BINARY32_REFERENCE)){*pc=s->model->frontier?s->model->frontier:0x149eb8;return GH_ACTOR_MOTION_CALLEE;}
 *moving=call->output.moving;*call=(gh_om_sub_rotation_call){0};*pc=0;return GH_ACTOR_MOTION_OK;
}
gh_actor_motion_status gh_om_sub_rotation_move_001c3f38(gh_om_sub_binding *s,gh_om_sub_rotation_call *call,
 float enemy_rate,float canonical_rate,gh_game_mt *random,int *moving,uint32_t *pc)
{
 if(!s||!call||!random||!moving||!pc||s->stage!=2||!s->record||s->record_bytes<GH_OM_SUB_BYTES)return GH_ACTOR_MOTION_ARGUMENT;
 *pc=0x1c3f38;gh_actor_motion_status e=sub_target(s,pc);if(e)return e;
 if(s->record[2]||(s->record[3]!=2&&s->record[3]!=10))return GH_ACTOR_MOTION_UNSUPPORTED;
 for(unsigned o=0xc;o<=0x28;o+=4)if(word(s->record+o)){*pc=0x1c7310;return GH_ACTOR_MOTION_UNSUPPORTED;}
 if(call->pending){if(call->native_identity!=call||call->binding!=s||call->flags!=s->record[3]||
    !call->output.count||call->output.count>2||call->applied>=call->output.count||call->output.relative[0]||
    (call->output.count==2?(!call->output.moving||call->output.relative[1]!=1):call->output.moving))return GH_ACTOR_MOTION_ARGUMENT;}
 else{
  e=gh_om_sub_step_001c3fc0(s->record,s->record_bytes,enemy_rate,canonical_rate,random,&call->output,pc);if(e)return e;
  call->native_identity=call;call->binding=s;call->flags=s->record[3];call->pending=1;call->applied=0;
 }
 while(call->applied<call->output.count){
  unsigned i=call->applied;e=gh_om_sub_apply_rotation(s,call->output.value[i],call->output.relative[i],1,pc);if(e)return e;
  call->applied++;
 }
 *moving=call->output.moving;*call=(gh_om_sub_rotation_call){0};*pc=0;return GH_ACTOR_MOTION_OK;
}
gh_actor_motion_status gh_om_sub_init_position_001c6898(gh_om_sub_binding *s,uint8_t *record,size_t bytes,
 gh_actor_model *model,int32_t part,unsigned count,const float offset[3],float in,float out,uint32_t *pc)
{return sub_init(s,record,bytes,model,part,count,offset,in,out,1,pc);}
gh_actor_motion_status gh_om_sub_init_rotation_001c6988(gh_om_sub_binding *s,uint8_t *record,size_t bytes,
 gh_actor_model *model,int32_t part,unsigned count,const float offset[3],float in,float out,uint32_t *pc)
{return sub_init(s,record,bytes,model,part,count,offset,in,out,2,pc);}

static gh_actor_motion_status scroll_target(const gh_om_sub_scroll_binding*s,gh_title_player_view*v,uint32_t*pc){
 const gh_scene_mesh_object*o=NULL;if(!s||!s->meshes||s->meshes->scp.bytes!=s->scp_identity||gh_scene_meshes_registered_root(s->meshes,s->handle,&o,v)||v->bytes!=s->root_identity||(word(v->bytes+0x250)&0x80000000u)){*pc=0x1c7310;return GH_ACTOR_MOTION_ARGUMENT;}
 return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status scroll_translation(gh_om_sub_scroll_binding*s,const float value[3],int relative,uint32_t*pc){
 gh_title_player_view v;gh_actor_motion_status e=scroll_target(s,&v,pc);if(e)return e;
 for(unsigned o=0x0c;o<=0x28;o+=4)if(word(s->record+o)){*pc=0x1c7310;return GH_ACTOR_MOTION_UNSUPPORTED;}
 float position[3];memcpy(position,v.alias_f0,12);for(unsigned i=0;i<3;i++)if(!isfinite(position[i])||!isfinite(value[i]))return GH_ACTOR_MOTION_UNSUPPORTED;
 fenv_t env;if(!gate_round(&env))return GH_ACTOR_MOTION_UNSUPPORTED;
 for(unsigned i=0;i<3;i++){const float delta=relative?value[i]:gate_vector_add(value[i],-position[i]);position[i]=gate_vector_add(position[i],delta);}
 if(fesetenv(&env))return GH_ACTOR_MOTION_UNSUPPORTED;float saved_matrix[16];memcpy(saved_matrix,v.bytes+0x80,64);memcpy(v.alias_f0,position,12);
 if(gh_scene_meshes_root_refresh_00149eb8(s->meshes,s->handle,pc)){memcpy(v.bytes+0x80,saved_matrix,64);return GH_ACTOR_MOTION_CALLEE;}return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status scroll_rotation(gh_om_sub_scroll_binding*s,const float value[3],int relative,uint32_t*pc){
 gh_title_player_view v;gh_actor_motion_status e=scroll_target(s,&v,pc);if(e)return e;
 for(unsigned k=0xc;k<=0x28;k+=4)if(word(s->record+k)){*pc=0x1c7310;return GH_ACTOR_MOTION_UNSUPPORTED;}
 float old[4],next[4],wrapped[4];memcpy(old,v.bytes+0x100,16);memcpy(next,old,16);
 for(unsigned i=0;i<3;i++)if(!isfinite(old[i])||!isfinite(value[i]))return GH_ACTOR_MOTION_UNSUPPORTED;
 fenv_t env;if(!gate_round(&env))return GH_ACTOR_MOTION_UNSUPPORTED;
 for(unsigned i=0;i<3;i++){const float delta=relative?value[i]:gate_vector_add(value[i],-old[i]);next[i]=gate_vector_add(old[i],delta);}
 if(fesetenv(&env))return GH_ACTOR_MOTION_UNSUPPORTED;
 if(gh_actor_euler_adjust_001f7da0(next,wrapped,GH_STATIC_BINARY32_REFERENCE,pc))return GH_ACTOR_MOTION_UNSUPPORTED;
 memcpy(v.bytes+0x100,wrapped,12);
 if(gh_scene_meshes_root_refresh_00149eb8(s->meshes,s->handle,pc)){memcpy(v.bytes+0x100,old,12);return GH_ACTOR_MOTION_CALLEE;}
 return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status scroll_init(gh_om_sub_scroll_binding*s,uint8_t*record,size_t bytes,const gh_scene_meshes*meshes,uint32_t handle,unsigned count,const float offset[3],float in,float out,unsigned mode,uint32_t*pc){
 if(!s||!record||bytes<GH_OM_SUB_BYTES||!meshes||!offset||!pc||!count||count>0x1000000u||!isfinite(in)||!isfinite(out)||in<0||out<0||(double)in+(double)out>=1)return GH_ACTOR_MOTION_ARGUMENT;
 for(unsigned i=0;i<3;i++)if(!isfinite(offset[i]))return GH_ACTOR_MOTION_ARGUMENT;*pc=mode==2?0x1c6988:0x1c6898;
 if(s->stage){if(s->meshes!=meshes||s->handle!=handle||s->record!=record||s->record_bytes!=bytes||s->count!=count||(record[3]&3u)!=mode||memcmp(s->offset_bits,offset,12)||memcmp(s->ramp_bits,&in,4)||memcmp(s->ramp_bits+1,&out,4))return GH_ACTOR_MOTION_BUSY;gh_title_player_view v;gh_actor_motion_status e=scroll_target(s,&v,pc);if(e)return e;if(s->stage==2){*pc=0;return GH_ACTOR_MOTION_OK;}}
 else{
  const gh_scene_mesh_object*o=NULL;gh_title_player_view v;if(gh_scene_meshes_registered_root(meshes,handle,&o,&v)||(word(v.bytes+0x250)&0x80000000u))return GH_ACTOR_MOTION_ARGUMENT;
  for(unsigned k=0x0c;k<=0x28;k+=4)if(word(record+k)){*pc=0x1c7310;return GH_ACTOR_MOTION_UNSUPPORTED;}
  float base[3],angles[3];memcpy(base,v.alias_f0,12);memcpy(angles,v.bytes+0x100,12);for(unsigned k=0;k<3;k++)if(!isfinite(base[k])||!isfinite(angles[k]))return GH_ACTOR_MOTION_UNSUPPORTED;
  *s=(gh_om_sub_scroll_binding){.meshes=meshes,.root_identity=v.bytes,.scp_identity=meshes->scp.bytes,.handle=handle,.record=record,.record_bytes=bytes,.count=count};memcpy(s->offset_bits,offset,12);memcpy(s->ramp_bits,&in,4);memcpy(s->ramp_bits+1,&out,4);
  memcpy(record+0x70,base,12);memcpy(record+0x80,angles,12);memcpy(record+0x90,mode==2?base:offset,12);memcpy(record+0xa0,mode==2?offset:angles,12);record[0]=record[2]=0;record[3]=(uint8_t)mode;
  const float total=(float)count;memcpy(record+0x30,&total,4);memcpy(record+0x130,&in,4);memcpy(record+0x134,&out,4);memcpy(record+0x138,&in,4);memcpy(record+0x13c,&out,4);
  float initial[3];gh_actor_motion_status e=gh_om_sub_reverse_001c7ca0(record,bytes,0,initial,pc);if(e)return e;s->stage=1;
 }
 float initial[3];memcpy(initial,s->record+(mode==2?0xe0:0xd0),12);gh_actor_motion_status e=mode==2?scroll_rotation(s,initial,0,pc):scroll_translation(s,initial,0,pc);if(!e)s->stage=2;return e;
}
gh_actor_motion_status gh_om_sub_scroll_init_position_001c6898(gh_om_sub_scroll_binding*s,uint8_t*r,size_t n,const gh_scene_meshes*m,uint32_t h,unsigned count,const float offset[3],float in,float out,uint32_t*pc){return scroll_init(s,r,n,m,h,count,offset,in,out,1,pc);}
gh_actor_motion_status gh_om_sub_scroll_init_rotation_001c6988(gh_om_sub_scroll_binding*s,uint8_t*r,size_t n,const gh_scene_meshes*m,uint32_t h,unsigned count,const float offset[3],float in,float out,uint32_t*pc){return scroll_init(s,r,n,m,h,count,offset,in,out,2,pc);}
gh_actor_motion_status gh_om_sub_scroll_reverse_position_001c7ca0(gh_om_sub_scroll_binding*s,int reverse,uint32_t*pc){
 if(!s||!pc||s->stage!=2||s->pending||!s->record||(s->record[3]&3u)!=1)return GH_ACTOR_MOTION_ARGUMENT;
 gh_title_player_view v;gh_actor_motion_status e=scroll_target(s,&v,pc);if(e)return e;
 float initial[3];e=gh_om_sub_reverse_001c7ca0(s->record,s->record_bytes,reverse,initial,pc);if(e)return e;
 return scroll_translation(s,initial,0,pc);
}
gh_actor_motion_status gh_om_sub_scroll_reverse_rotation_001c7ca0(gh_om_sub_scroll_binding*s,int reverse,uint32_t*pc){
 if(!s||!pc||s->stage!=2||!s->record||(s->record[3]&3u)!=2)return GH_ACTOR_MOTION_ARGUMENT;
 gh_title_player_view v;gh_actor_motion_status e=scroll_target(s,&v,pc);if(e)return e;
 float initial[3];e=gh_om_sub_reverse_001c7ca0(s->record,s->record_bytes,reverse,initial,pc);if(e)return e;
 return scroll_rotation(s,(const float*)(const void*)(s->record+0xe0),0,pc);
}
/* 1C7310 passes the primary delta to every mount. Keep both binary32
 * additions (absolute reset and relative vibration) but draw MT only once. */
gh_actor_motion_status gh_om_sub_scroll_ride_001c3f38(gh_om_sub_scroll_binding *s,
                                                      const gh_title_player_view *player,
                                                      const gh_title_player_view *child,
                                                      const uint32_t followers[5], float rate,
                                                      gh_game_mt *random, int *moving, uint32_t *pc)
{
  if (!s || s->stage != 2 || !s->record || s->record_bytes < GH_OM_SUB_BYTES || !player || !player->bytes ||
      !player->alias_f0 || !followers || !moving || !random || !pc)
    return GH_ACTOR_MOTION_ARGUMENT;
  *pc = 0x1c7310;
  if ((s->record[3] & 3u) != 1 || (s->pending && s->pending != 2))
    return GH_ACTOR_MOTION_UNSUPPORTED;
  for (unsigned k = 0xc; k <= 0x28; k += 4)
    if (word(s->record + k))
      return GH_ACTOR_MOTION_UNSUPPORTED;
  gh_title_player_view roots[6];
  gh_actor_motion_status status = scroll_target(s, roots, pc);
  if (status)
    return status;
  for (unsigned i = 1; i < 6; ++i) {
    const gh_scene_mesh_object *obj = NULL;
    if (gh_scene_meshes_registered_root(s->meshes, followers[i - 1], &obj, roots + i) ||
        (word(roots[i].bytes + 0x250) & 0x80000000u))
      return GH_ACTOR_MOTION_ARGUMENT;
    for (unsigned j = 0; j < i; ++j)
      if (roots[i].bytes == roots[j].bytes)
        return GH_ACTOR_MOTION_ARGUMENT;
  }
  float pos[7][3];
  for (unsigned i = 0; i < 7; ++i) {
    if (i < 6 && player->bytes == roots[i].bytes)
      return GH_ACTOR_MOTION_ARGUMENT;
    memcpy(pos[i], i < 6 ? roots[i].alias_f0 : player->alias_f0, 12);
    for (unsigned k = 0; k < 3; ++k)
      if (!isfinite(pos[i][k]))
        return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  if (!s->pending) {
    status = gh_om_sub_step_001c3fc0(s->record, s->record_bytes, 1, rate, random, &s->output, pc);
    if (status)
      return status;
    s->pending = 2;
  }
  if (s->output.count) {
    *pc = 0x1c7310;
    fenv_t env;
    if (!gate_round(&env))
      return GH_ACTOR_MOTION_UNSUPPORTED;
    for (unsigned n = 0; n < s->output.count; ++n) {
      for (unsigned axis = 0; axis < 3; ++axis) {
        const float value = s->output.value[n][axis];
        const float delta = s->output.relative[n] ? value : gate_vector_add(value, -pos[0][axis]);
        for (unsigned i = 0; i < 7; ++i)
          pos[i][axis] = gate_vector_add(pos[i][axis], delta);
      }
    }
    if (fesetenv(&env))
      return GH_ACTOR_MOTION_UNSUPPORTED;
    for (unsigned i = 0; i < 7; ++i)
      for (unsigned axis = 0; axis < 3; ++axis)
        if (!isfinite(pos[i][axis]))
          return GH_ACTOR_MOTION_UNSUPPORTED;

    /* Preserve each mesh's matrix (including F0), scale cache and flags
    * so a rejected placement can retry the pending output intact. */
    struct {
      uint8_t matrix[64], scale[12];
      uint32_t flags;
    } saved[6];
    unsigned changed = 0;
    uint32_t xyz[3];
    memcpy(xyz, pos[6], sizeof(xyz));
    for (unsigned i = 0; i < 6; ++i) {
      uint8_t *p = roots[i].bytes;
      memcpy(saved[i].matrix, p + 0x80, 64);
      memcpy(saved[i].scale, p + 0x120, 12);
      saved[i].flags = word(p + 0x250);
      ++changed;
      memcpy(roots[i].alias_f0, pos[i], 12);
      if (gh_scene_meshes_root_refresh_00149eb8(s->meshes, i ? followers[i - 1] : s->handle, pc)) {
        if (!*pc)
          *pc = 0x149eb8;
        goto rollback;
      }
    }
    if (gh_title_player_set_script_position_0012ce60(player, child, xyz)) {
      *pc = 0x12ce60;
      goto rollback;
    }
    goto complete;
  rollback:
    for (unsigned i = 0; i < changed; ++i) {
      uint8_t *p = roots[i].bytes;
      memcpy(p + 0x80, saved[i].matrix, 64);
      memcpy(p + 0x120, saved[i].scale, 12);
      put_word(p + 0x250, saved[i].flags);
    }
    return GH_ACTOR_MOTION_CALLEE;
  }
complete:
  *moving = s->output.moving;
  s->pending = s->applied = 0;
  *pc = 0;
  return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_om_sub_scroll_move_001c3f38(gh_om_sub_scroll_binding*s,float rate,gh_game_mt*random,int*moving,uint32_t*pc){
  if (!s || s->stage != 2 || s->pending > 1 || !random || !moving || !pc)
    return GH_ACTOR_MOTION_ARGUMENT;
  gh_title_player_view v;
  gh_actor_motion_status e = scroll_target(s, &v, pc);
  if (e)
    return e;
  if (!s->pending) {
    e = gh_om_sub_step_001c3fc0(s->record, s->record_bytes, 1, rate, random, &s->output, pc);
    if (e)
      return e;
    s->pending = 1;
    s->applied = 0;
  }
 while(s->applied<s->output.count){e=(s->record[3]&3u)==2?scroll_rotation(s,s->output.value[s->applied],s->output.relative[s->applied],pc):scroll_translation(s,s->output.value[s->applied],s->output.relative[s->applied],pc);if(e)return e;s->applied++;}
 *moving=s->output.moving;s->pending=s->applied=0;*pc=0;return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_om_sub_vibration_001c7d50(uint8_t *record,size_t bytes,int first,int last,
 float a,float b,float c,uint32_t *frontier)
{
 if(!record||bytes<GH_OM_SUB_BYTES||!frontier||first<0||last<0||first>0x1000000||last>0x1000000||
    !isfinite(a)||!isfinite(b)||!isfinite(c))return GH_ACTOR_MOTION_ARGUMENT;
 const float start=(float)first,end=(float)last;
 record[3]|=8u;memcpy(record+0x140,&start,4);memcpy(record+0x144,&end,4);
 memcpy(record+0x148,&a,4);memcpy(record+0x14c,&b,4);memcpy(record+0x150,&c,4);
 *frontier=0;return GH_ACTOR_MOTION_OK;
}
