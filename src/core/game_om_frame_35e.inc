/* Original OM35E 1B0540: move/damp, gravity, then wall/floor queries.
 * 624 marks the launched phase; 625 marks residual horizontal movement.
 * Neither flag means the switch puzzle has completed. */
static gh_object_step_status om35e_physics_001b0540(gh_om_frame_state*s,gh_static_transform_policy policy,uint32_t*f)
{
 gh_om_init_state*c=common(s);uint8_t*p=s->object->view.bytes;uint32_t pc=0;
 if(policy!=GH_STATIC_BINARY32_REFERENCE)return fail(s,0x1b0540,f,GH_OBJSTEP_UNSUPPORTED);
 if(!s->om35e.phase){
  float v[3],position[3];memcpy(v,p+0x610,12);memcpy(position,s->object->view.alias_f0,12);
  for(unsigned i=0;i<3;i++)if(!isfinite(v[i])||!isfinite(position[i]))return fail(s,0x1b0540,f,GH_OBJSTEP_UNSUPPORTED);
  const float horizontal=sqrtf(add(mul(v[0],v[0]),mul(v[2],v[2])));
  if(!isfinite(horizontal))return fail(s,0x1f7e28,f,GH_OBJSTEP_UNSUPPORTED);
  if(horizontal<0x1.eb851ep-6f)p[0x625]=0; /* 3CF5C28F = .03 */
  if(p[0x625]==1||p[0x624]==1){
   const float damp=p[0x624]==1?0x1.e66666p-1f:0x1.666666p-1f;
   for(unsigned i=0;i<3;i++){position[i]=add(position[i],v[i]);v[i]=mul(v[i],damp);}
   memcpy(s->object->view.alias_f0,position,12);memcpy(p+0x610,v,12);
  }
  v[1]=add(v[1],-0x1.47ae14p-6f);memcpy(p+0x614,v+1,4);s->om35e.phase=1;
 }
 const gh_player_terrain_bindings terrain={.tables=s->runtime.scene_tables,.actor=&s->object->view,
  .sphere_query=gh_terrain_sphere_query_001321d8,.sphere_context=&s->om35e.sphere};
 if(s->om35e.phase==1){
  int hit=0;s->om35e.sphere.work=s->factory->bindings.work;
  if(gh_player_terrain_wall_00132da0(&s->om35e.wall,&terrain,2.2f,0,s->om35e.wall_position,NULL,0,NULL,&hit,&pc))return fail(s,pc?pc:0x132da0,f,GH_OBJSTEP_UNSUPPORTED);
  if(hit){memcpy(s->object->view.alias_f0,s->om35e.wall_position,4);memcpy(s->object->view.alias_f0+8,s->om35e.wall_position+2,4);}
  s->om35e.phase=2;
 }
 if(s->om35e.phase==2){
  int hit=0;if(gh_player_terrain_floor_001329c0(&s->om35e.floor,&terrain,10,s->om35e.floor_position,NULL,NULL,&hit,&pc))return fail(s,pc?pc:0x1329c0,f,GH_OBJSTEP_UNSUPPORTED);
  s->om35e.phase=4;
 }
 if(s->om35e.phase==4){
  if(s->om35e.floor.hit){
   if(p[0x624]!=1)memcpy(s->object->view.alias_f0+4,s->om35e.floor_position+1,4);
   else if(number(s->object->view.alias_f0+4)<s->om35e.floor_position[1]){
    float vx=mul(number(p+0x610),.5f),vz=mul(number(p+0x618),.5f);memcpy(p+0x610,&vx,4);memcpy(p+0x618,&vz,4);
    p[0x624]=0;sh(p+0x622,0);
    s->om35e.phase=9;

   }
  }
  if(s->om35e.phase==4)s->om35e.phase=7;
 }
 if(s->om35e.phase==9){
  if(c->hitarea_created&&gh_hitarea_object_set_active_001fd668(&c->hitarea,1,&pc))return fail(s,pc?pc:0x1fd668,f,GH_OBJSTEP_UNSUPPORTED);
  s->om35e.phase=5;
 }
 if(s->om35e.phase==5||s->om35e.phase==6){
  while(s->om35e.phase<=6){
   ((gh_om35ef_state*)s->object->initialization)->pending_frame=s;
   if(!s->runtime.origin_sound)return fail(s,0x2cb8a0,f,GH_OBJSTEP_UNSUPPORTED);
   gh_object_step_status e=s->runtime.origin_sound(s->runtime.context,2,s->om35e.phase==5?0x91:0x92,&pc);
   if(e)return fail(s,pc?pc:0x2cb8a0,f,e);((gh_om35ef_state*)s->object->initialization)->pending_frame=NULL;++s->om35e.phase;
  }
 }
 if(s->om35e.phase==7){
  /* LD620 maskFFFF00000000 compares the exact two bytes 624=1/625=0. */
  if(p[0x624]==1&&!p[0x625]){
   const unsigned odd=word((const uint8_t*)s->factory->bindings.work+0x210)&1u;
   const float y=add(number(s->object->view.alias_f0+4),mul((float)odd,0x1.47ae14p-7f));memcpy(s->object->view.alias_f0+4,&y,4);
   if((int16_t)half(p+0x622)>0)sh(p+0x622,(uint16_t)(half(p+0x622)-1u));
   else {const gh_effect_create_request request={1,1,&s->object->view,-1,-1};
    if(gh_effect_create_begin(&s->activation_effect,&request))return fail(s,0x306528,f,GH_OBJSTEP_UNSUPPORTED);s->om35e.phase=8;}
  }
  if(s->om35e.phase==7)s->om35e.phase=3;
 }
 if(s->om35e.phase==8){
  if(!s->runtime.create_effect)return fail(s,0x306528,f,GH_OBJSTEP_UNSUPPORTED);
  gh_object_step_status e=s->runtime.create_effect(s->runtime.context,&s->activation_effect,&c->model,&pc);
  if(e)return fail(s,pc?pc:0x306528,f,e);sh(p+0x622,10);s->om35e.phase=3;
 }
 return GH_OBJSTEP_OK;
}

/* Preserve the two real actor-attached bank2 sound calls. Their pending key
 * stays the same frame object; a refusal never repeats damage or impulse. */
static gh_object_step_status om35e_sound(gh_om_frame_state*s,unsigned program,uint32_t*f)
{
 gh_om_init_state*c=common(s);uint32_t pc=0,handle=0;
 if(!s->break_sound.model)s->break_sound=(gh_motion_sound_request){.model=&c->model,.actor=&s->object->view,.bank=2,.program=(int16_t)program};
 if(s->break_sound.model!=&c->model||s->break_sound.actor!=&s->object->view||s->break_sound.bank!=2||s->break_sound.program!=(int16_t)program)return fail(s,0x2cba48,f,GH_OBJSTEP_ARGUMENT);
 ((gh_om35ef_state*)s->object->initialization)->pending_frame=s;
 if(!s->runtime.break_sound)return fail(s,0x2cba48,f,GH_OBJSTEP_UNSUPPORTED);
 gh_actor_motion_status e=s->runtime.break_sound(s->runtime.context,&s->break_sound,&handle,&pc);
 if(e)return fail(s,pc?pc:0x2cba48,f,e==GH_ACTOR_MOTION_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE);
 ((gh_om35ef_state*)s->object->initialization)->pending_frame=NULL;
 s->break_sound=(gh_motion_sound_request){0};return GH_OBJSTEP_OK;
}
static gh_object_step_status om35e_cold_001b0838(gh_om_frame_state*s,gh_static_transform_policy policy,uint32_t*f)
{
 gh_om_init_state*c=common(s);uint8_t*p=s->object->view.bytes;uint32_t pc=0;
 if(!s->runtime_bound||!s->runtime.init||!s->runtime.scene_tables)return fail(s,0x1b0838,f,GH_OBJSTEP_ARGUMENT);
 if(!s->om35e.action_stage){
  const gh_hitarea_object*unit=c->hitarea_created?&c->hitarea:NULL;
  if(unit&&unit->state!=s->runtime.init)return fail(s,0x1b7380,f,GH_OBJSTEP_ARGUMENT);
  int hit=0;const uint8_t*heat=unit?unit->state->heat+0x10:NULL;
  gh_om_damage_status e=gh_om_check_damage_001b7380(&s->damage_calls[0],&s->object->view,unit,heat,policy,&hit,&pc);
  if(e)return fail(s,pc?pc:0x1b7380,f,e==GH_OM_DAMAGE_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE);
  if(hit){const int maximum=(int16_t)half(p+0x548);sh(p+0x54a,(uint16_t)(maximum>1000?1000:maximum));put(p+0x54c,0x40a00000);s->om35e.action_stage=1;}
  else s->om35e.action_stage=2;
 }
 if(s->om35e.action_stage==1){
  gh_object_step_status e=om35e_sound(s,0x2d,f);if(e)return e;
  p[0x2f5]=1;p[0x2f6]=p[0x2f7]=0;s->om35e.action_stage=2;
 }
 if(s->om35e.action_stage==2){
  if(p[0x2f5]==1){
   if(!p[0x2f6]){
    float v[3];for(unsigned i=0;i<3;i++){v[i]=mul(number(p+0x5c0+i*4),0x1.47ae14p-4f);if(!isfinite(v[i]))return fail(s,0x1b09b0,f,GH_OBJSTEP_UNSUPPORTED);}
    if(word(p+0x5b4)&4u){
     const float length=sqrtf(add(add(mul(v[0],v[0]),mul(v[1],v[1])),mul(v[2],v[2])));
     if(!isfinite(length))return fail(s,0x1f7e28,f,GH_OBJSTEP_UNSUPPORTED);
     v[1]=mul(length,.1f);v[0]=mul(v[0],.1f);v[2]=mul(v[2],.1f);p[0x624]=1;
     if(c->hitarea_created&&gh_hitarea_object_set_active_001fd668(&c->hitarea,0,&pc))return fail(s,pc?pc:0x1fd668,f,GH_OBJSTEP_UNSUPPORTED);
    }
    memcpy(p+0x610,v,12);sh(p+0x622,0);p[0x625]=1;s->om35e.action_stage=3;
   }else if(p[0x2f6]==1){p[0x2f5]=p[0x2f6]=p[0x2f7]=0;s->om35e.action_stage=4;}
   else s->om35e.action_stage=4; /* Original0980 default returns. */
  }else if(p[0x2f5])return fail(s,0x1b08c8,f,GH_OBJSTEP_UNSUPPORTED);
  else s->om35e.action_stage=4; /* Original0978 is JR RA/NOP. */
 }
 if(s->om35e.action_stage==3){
  gh_object_step_status e=om35e_sound(s,0x30,f);if(e)return e;
  p[0x2f5]=p[0x2f6]=p[0x2f7]=0;s->om35e.action_stage=4;
 }
 if(s->om35e.action_stage==4){gh_object_step_status e=om35e_physics_001b0540(s,policy,f);if(e)return e;s->om35e.action_stage=5;}
 if(s->om35e.action_stage==5){gh_object_step_status e=r201_object_prompt(s,6.25f,f);if(e)return e;s->om35e.action_stage=6;}
 return GH_OBJSTEP_OK;
}

static const gh_om_frame_state *om35e_pending_frame(const gh_actor_model*m)
{
 const gh_om_factory*factory=NULL;const gh_om_object*o=gh_om35ef_registered_owner(m,&factory);
 if(!o||o->source.type!=0x35e)return NULL;
 const gh_om_frame_state*f=((const gh_om35ef_state*)o->initialization)->pending_frame;
 if(!f||!f->bound||f->complete||f->factory!=factory||f->object!=o||f->handle!=o->handle||f->entry!=0x1b0468||f->phase!=1||!f->runtime_bound||f->runtime.init!=o->initialization->bindings->init)return NULL;
 return f;
}
int gh_om35e_sound_request(const gh_actor_model*m,const gh_motion_sound_request*q)
{
 const gh_om_frame_state*f=om35e_pending_frame(m);
 if(!f||q!=&f->break_sound||q->model!=m||q->actor!=&f->object->view||q->bank!=2||q->part||q->other_actor||q->argument7||q->argument8||q->sequence_owner)return 0;
 const uint8_t*p=m->root.bytes;
 if(q->program==0x2d)return f->om35e.action_stage==1&&f->damage_calls[0].phase==4&&f->damage_calls[0].original_hit&&word(p+0x54c)==0x40a00000;
 if(q->program!=0x30||f->om35e.action_stage!=3||p[0x2f5]!=1||p[0x2f6]||p[0x625]!=1||half(p+0x622))return 0;
 fenv_t saved;if(feholdexcept(&saved))return 0;if(fesetround(FE_TONEAREST)){(void)fesetenv(&saved);return 0;}
 float v[3];for(unsigned i=0;i<3;i++)v[i]=mul(number(p+0x5c0+i*4),0x1.47ae14p-4f);
 if(word(p+0x5b4)&4u){const float length=sqrtf(add(add(mul(v[0],v[0]),mul(v[1],v[1])),mul(v[2],v[2])));v[1]=mul(length,.1f);v[0]=mul(v[0],.1f);v[2]=mul(v[2],.1f);if(p[0x624]!=1){(void)fesetenv(&saved);return 0;}}
 const int same=!memcmp(v,p+0x610,12);if(fesetenv(&saved))return 0;return same;
}
int gh_om35e_origin_request(const gh_actor_model*m,int program)
{
 const gh_om_frame_state*f=om35e_pending_frame(m);
 return f&&f->om35e.action_stage==4&&f->om35e.phase==(program==0x91?5u:program==0x92?6u:255u)&&!m->root.bytes[0x624]&&f->om35e.floor.hit;
}
const gh_actor_model *gh_om35e_origin_source(const gh_om_factory*factory,int program)
{
 if(!factory)return NULL;const gh_actor_model*out=NULL;
 for(size_t i=0;i<factory->capacity;i++){
  const gh_om_object*o=factory->objects+i;if(!o->registered||!o->initialization||o->source.type!=0x35e)continue;
  const gh_actor_model*m=&o->initialization->model;if(!gh_om35e_origin_request(m,program))continue;
  if(out)return NULL;out=m;
 }return out;
}
