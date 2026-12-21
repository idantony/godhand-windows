/* Original2477F0 is a persistent entrance wait, not an animation-ended AI
 * choice. The room/event changes the selector separately. */
static gh_actor_motion_status advance_r401_wait_002477f0(gh_enemy202_move *s,uint8_t *p)
{
 enum {BIND=110,SAMPLE,ROTATE,TRANSLATE};
 gh_enemy_actor *e=s->enemy;gh_actor_motion *m=e?&e->motion.motion:NULL;uint32_t pc=0;
 if(!m||s->runtime.entry!=&e->entry||s->runtime.motion!=m||!e->b.canonical_rate||
    !gh_r401_wait_binding(&m->b)||m->b.model->root.bytes!=p||(word(p+0x2f4)&0xff00ffffu)!=0x9600u||p[0x2f6]>1||p[0x17c3]>1)
  return stop(s,0x2477f0,GH_ACTOR_MOTION_UNSUPPORTED);
 put(p+0x54c,0x40400000u);put(p+0x16d0,word(p+0x16d0)|0x20000u);
 if(!s->substate67_stage)s->substate67_stage=p[0x2f6]?SAMPLE:BIND;
 if(s->substate67_stage==BIND){gh_actor_motion_call *c=&s->substate67_motion;
  if(!c->active){gh_actor_motion_status x=gh_actor_motion_call_open_parameters_002a8578(c,m,&m->b,
    word(m->b.resource+0x23f8),word(m->b.resource+0x23fc),0,0,(uint16_t)(2u*p[0x17c3]),1);
   if(x)return stop(s,c->frontier?c->frontier:0x2a8578,x);}
  gh_actor_motion_status x=gh_actor_motion_call_step_002a8578(c);
  if(x)return stop(s,c->frontier?c->frontier:0x2a8578,x);
  ++p[0x2f6];s->substate67_stage=SAMPLE;
 }
 if(s->substate67_stage==SAMPLE){
  if(!gh_actor_motion_bound_r401_wait(m))return stop(s,0x2477f0,GH_ACTOR_MOTION_UNSUPPORTED);
  int ended;gh_actor_motion_status x=gh_actor_motion_step_00157c18(m,*e->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
  if(x)return stop(s,pc?pc:0x157c18,x);s->substate67_stage=ROTATE;
 }
 if(s->substate67_stage==ROTATE){
  if(gh_player_root_rotation_scaled_0014f9f0(&e->entry.object.view,e->entry.b.work,1,GH_STATIC_BINARY32_REFERENCE,&pc))
   return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
  s->substate67_stage=TRANSLATE;
 }
 if(s->substate67_stage==TRANSLATE){
  if(gh_player_root_translation_0014f928(&e->entry.object.view,e->entry.b.work,GH_STATIC_BINARY32_REFERENCE,&pc))
   return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
  s->substate67_stage=5;
 }
 return advance_state0_tail(s,p);
}
