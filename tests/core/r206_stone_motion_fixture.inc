#include "game_hitarea_internal.h"
/* Actual R206 st_1/st_2 in the existing real model/terrain/solid fixture.
 * Component inputs exercise original movement flags, never puzzle flags. */
static void check_r206_stone_motion(gh_om_factory*factory,gh_om_object*o,gh_boot_work*work,
 const gh_object_move_request*q,const gh_object_opacity_environment*environment,
 const gh_om_frame_runtime*runtime)
{
#ifdef GH_TEST_R206_STONE_VOICE
 gh_om_frame_runtime audio_runtime=*runtime;audio_runtime.context=&r206_voice;audio_runtime.break_sound=r206_voice_sound;audio_runtime.origin_sound=r206_voice_origin;runtime=&audio_runtime;
#endif
 uint8_t*p=o->view.bytes,raw[0x630],take[0x64];C(o->view.size==sizeof(raw));
 gh_om35ef_state*state=(gh_om35ef_state*)o->initialization;gh_hitarea_object*body=&state->common.hitarea;
 C(body->size>=sizeof(take)&&body->state==runtime->init);
 memcpy(raw,p,sizeof(raw));memcpy(take,body->bytes,sizeof(take));const gh_game_mt mt=runtime->init->random;
 const gh_title_player_view*old_source=runtime->init->hitarea_native->last_hit_actors[body->index];
 /* The steady grounded object retains falling velocity even after snapping Y.
  * A new impulse replaces all three components, so old -Y never contaminates it. */
 for(unsigned moving=0;moving<2;moving++){
  memcpy(p,raw,sizeof(raw));memset(p+0x610,0,12);p[0x2f4]=p[0x2f5]=p[0x2f6]=p[0x2f7]=p[0x624]=0;p[0x625]=(uint8_t)moving;
  const float initial=.24f;memcpy(p+0x618,&initial,4);if(!moving)memset(p+0x618,0,4);
  gh_om_frame_state frame={0};C(!gh_om_frame_bind_environment(&frame,environment)&&!gh_om_frame_bind_runtime(&frame,runtime));
  float expected_z=moving?initial:0,expected_y=0;unsigned advances=0;const float before_z=*(const float*)(p+0xb8);
  for(unsigned tick=0;tick<20;tick++){
   if(tick)C(!gh_om_frame_next_call(&frame));
   volatile float y;
   if(expected_z>=.03f&&moving){volatile float next=expected_z*.7f;expected_z=next;y=expected_y*.7f;++advances;}else y=expected_y;
   y=y-.02f;expected_y=y;
   uint32_t pc=0;gh_object_step_status e=gh_om_frame_move(&frame,factory,q,work,GH_STATIC_BINARY32_REFERENCE,&pc);
   if(e)fprintf(stderr,"35E motion move%u tick%u e%d pc%X physics%u action%u\n",moving,tick,e,pc,frame.om35e.phase,frame.om35e.action_stage);
   C(!e&&frame.complete&&frame.om35e.phase==3&&!memcmp(p+0x614,&expected_y,4)&&!memcmp(p+0x618,&expected_z,4));
   C(frame.om35e.floor.complete&&frame.om35e.floor.hit&&!memcmp(p+0xb4,frame.om35e.floor_position+1,4));
   C(!memcmp(&mt,&runtime->init->random,sizeof(mt)));
  }
  float after_z;memcpy(&after_z,p+0xb8,4);C(!p[0x625]&&(!moving||advances==6)&&(!moving||after_z>before_z));
 }
 /* A real native floor ray lands a launched receiver below the floor.
  * HitArea and half-XZ velocity publish once before the two origin cues. */
 memcpy(p,raw,sizeof(raw));memcpy(body->bytes,take,sizeof(take));memset(body->bytes+0x60,0,4);memset(p+0x610,0,12);
 p[0x2f4]=p[0x2f5]=p[0x2f6]=p[0x2f7]=0;p[0x624]=1;p[0x625]=0;
 float below;memcpy(&below,p+0xb4,4);below-=.1f;memcpy(p+0xb4,&below,4);
 uint32_t floor_pc=0;C(!gh_hitarea_object_set_active_001fd668(body,0,&floor_pc));
 gh_om_frame_state land={0};C(!gh_om_frame_bind_environment(&land,environment)&&!gh_om_frame_bind_runtime(&land,runtime));
 C(gh_om_frame_move(&land,factory,q,work,GH_STATIC_BINARY32_REFERENCE,&floor_pc)==GH_OBJSTEP_UNSUPPORTED&&floor_pc==0x2cb8a0&&land.om35e.phase==5&&!p[0x624]&&(w(body->bytes)&1u));
 C(land.om35e.floor.complete&&land.om35e.floor.hit&&gh_om35e_origin_request(&state->common.model,0x91)&&!gh_om35e_origin_request(&state->common.model,0x92)&&gh_om35e_origin_source(factory,0x91)==&state->common.model);
 uint8_t landing[0x630];memcpy(landing,p,sizeof(landing));const gh_game_mt landing_mt=runtime->init->random;
 C(gh_om_frame_move(&land,factory,q,work,GH_STATIC_BINARY32_REFERENCE,&floor_pc)==GH_OBJSTEP_UNSUPPORTED&&floor_pc==0x2cb8a0&&!memcmp(landing,p,sizeof(landing))&&!memcmp(&landing_mt,&runtime->init->random,sizeof(landing_mt)));
#ifdef GH_TEST_R206_STONE_VOICE
 r206_voice_resume(&land,factory,q,work);
#endif
 state->pending_frame=NULL;
 /* Original airborne-still branch: Work210 bit0 lifts .01, signed timer
  * decrements; a due CORE1:1 request remains a genuine factory frontier. */
 memcpy(p,raw,sizeof(raw));memcpy(body->bytes,take,sizeof(take));memset(body->bytes+0x60,0,4);memset(p+0x610,0,12);
 p[0x2f4]=p[0x2f5]=p[0x2f6]=p[0x2f7]=0;p[0x624]=1;p[0x625]=0;const uint16_t one=1;memcpy(p+0x622,&one,2);
 float above;memcpy(&above,p+0xb4,4);above+=3;memcpy(p+0xb4,&above,4);memcpy(p+0x494,&above,4);
 const uint32_t serial=w((const uint8_t*)work+0x210),odd=serial|1u;memcpy((uint8_t*)work+0x210,&odd,4);
 gh_om_frame_state hover={0};C(!gh_om_frame_bind_environment(&hover,environment)&&!gh_om_frame_bind_runtime(&hover,runtime));
 C(!gh_om_frame_move(&hover,factory,q,work,GH_STATIC_BINARY32_REFERENCE,&floor_pc)&&hover.complete&&r206_half(p+0x622)==0);
 float lifted;memcpy(&lifted,p+0xb4,4);volatile float expected_lift=above+.01f;C(lifted==expected_lift);
 C(!gh_om_frame_next_call(&hover)&&gh_om_frame_move(&hover,factory,q,work,GH_STATIC_BINARY32_REFERENCE,&floor_pc)==GH_OBJSTEP_UNSUPPORTED&&floor_pc==0x306528&&hover.om35e.phase==8);
 C(hover.activation_effect.active&&!hover.activation_effect.complete&&hover.activation_effect.request.bank==1&&hover.activation_effect.request.index==1&&hover.activation_effect.request.actor==&o->view&&hover.activation_effect.request.mode==-1&&hover.activation_effect.request.selector==-1);
 memcpy(landing,p,sizeof(landing));C(gh_om_frame_move(&hover,factory,q,work,GH_STATIC_BINARY32_REFERENCE,&floor_pc)==GH_OBJSTEP_UNSUPPORTED&&floor_pc==0x306528&&!memcmp(landing,p,sizeof(landing))&&!memcmp(&mt,&runtime->init->random,sizeof(mt)));
 memcpy((uint8_t*)work+0x210,&serial,4);
 /* Real Take/owner ledger: Give07/power3 computes the authentic +Z3 force,
  * clamps HP back to 1000 and waits for its first genuine 2:2D provider. */
 memcpy(p,raw,sizeof(raw));memcpy(body->bytes,take,sizeof(take));p[0x2f4]=p[0x2f5]=p[0x2f6]=p[0x2f7]=0;
 uint32_t flags=w(p+0x5b8)&~(2u|0x800u);memcpy(p+0x5b8,&flags,4);memset(p+0x5b4,0,4);
 const uint32_t packet=0x70064,power=3,active=1;memcpy(body->bytes+0x44,&packet,4);memcpy(body->bytes+0x4c,&power,4);memcpy(body->bytes+0x60,&active,4);
 const float direction[3]={0,0,1};memcpy(body->bytes+0x10,direction,12);runtime->init->hitarea_native->last_hit_actors[body->index]=(gh_title_player_view*)environment->current_player;
 gh_om_frame_state hit={0};C(!gh_om_frame_bind_environment(&hit,environment)&&!gh_om_frame_bind_runtime(&hit,runtime));uint32_t pc=0;
 C(gh_om_frame_move(&hit,factory,q,work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x2cba48&&hit.om35e.action_stage==1&&!hit.complete);
 C(r206_half(p+0x54a)==1000&&w(p+0x54c)==0x40a00000&&w(p+0x5c0)==0&&w(p+0x5c4)==0&&w(p+0x5c8)==0x40400000&&hit.break_sound.bank==2&&hit.break_sound.program==0x2d);
 C(gh_om35e_sound_request(&state->common.model,&hit.break_sound));
 gh_motion_sound_request copied=hit.break_sound;C(!gh_om35e_sound_request(&state->common.model,&copied));
 const uint64_t generation=o->resource.source.generation;o->resource.source.generation++;
 C(!gh_om35e_sound_request(&state->common.model,&hit.break_sound));o->resource.source.generation=generation;
 uint8_t paused[0x630];memcpy(paused,p,sizeof(paused));const gh_game_mt paused_mt=runtime->init->random;
 C(gh_om_frame_move(&hit,factory,q,work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x2cba48&&!memcmp(paused,p,sizeof(paused))&&!memcmp(&paused_mt,&runtime->init->random,sizeof(paused_mt)));
#ifdef GH_TEST_R206_STONE_VOICE
 r206_voice_resume(&hit,factory,q,work);
#endif
 state->pending_frame=NULL;
 /* Original0980 entered from its saved substate1: test the real force
  * conversion and the next genuine 2:30 call for the observed Give07. */
 for(unsigned launch=0;launch<1;launch++){
  memcpy(p,raw,sizeof(raw));memcpy(body->bytes,take,sizeof(take));memset(body->bytes+0x60,0,4);
  p[0x2f4]=0;p[0x2f5]=1;p[0x2f6]=p[0x2f7]=0;p[0x624]=0;memcpy(p+0x5c0,(const float[3]){0,0,3},12);
  const uint32_t classified=launch?4u:0u;memcpy(p+0x5b4,&classified,4);
  gh_om_frame_state force={0};C(!gh_om_frame_bind_environment(&force,environment)&&!gh_om_frame_bind_runtime(&force,runtime));
  const gh_object_step_status moved=gh_om_frame_move(&force,factory,q,work,GH_STATIC_BINARY32_REFERENCE,&pc);
  C(moved==GH_OBJSTEP_UNSUPPORTED&&pc==0x2cba48&&force.om35e.action_stage==3&&force.break_sound.program==0x30&&p[0x625]==1&&p[0x624]==launch);
  const float expected[3]={0,launch?.024f:0,launch?.024f:.24f};C(!memcmp(expected,p+0x610,12)&&gh_om35e_sound_request(&state->common.model,&force.break_sound));
  p[0x610]^=1;C(!gh_om35e_sound_request(&state->common.model,&force.break_sound));p[0x610]^=1;
  memcpy(paused,p,sizeof(paused));C(gh_om_frame_move(&force,factory,q,work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x2cba48&&!memcmp(paused,p,sizeof(paused))&&!memcmp(&mt,&runtime->init->random,sizeof(mt)));
#ifdef GH_TEST_R206_STONE_VOICE
  r206_voice_resume(&force,factory,q,work);
#endif
  state->pending_frame=NULL;
 }
 memcpy(p,raw,sizeof(raw));memcpy(body->bytes,take,sizeof(take));runtime->init->hitarea_native->last_hit_actors[body->index]=(gh_title_player_view*)old_source;
 C(!gh_hitarea_object_set_active_001fd668(body,1,&pc)&&!memcmp(&mt,&runtime->init->random,sizeof(mt)));
 puts("PASS R206 actual35E original moving/damp/settle/groundedYaccumulation/realterrain/landing91+hoverFXfrontier/trueTake2D+savedforce30/strictproducer/pauseMTstable");
}
