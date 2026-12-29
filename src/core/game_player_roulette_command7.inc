#include "game_player_attack_recent.h"
/* Radial pays on entry. The other profiles pay on first retained
 * contact. A bind-first clip charges after motion admission, so a rejected
 * provider cannot debit stock again or publish the charge prematurely. */
static void roulette_attack_sides(uint8_t *p, const gh_player_reel_attack *a)
{
  for (unsigned side = 0; side < 2; ++side) {
    put(p + 0x1668 + side * 4, a->power);
    put(p + 0x1660 + side * 4, a->shape);
    put(p + 0x1670 + side * 4, a->effect);
    put(p + 0x1678 + side * 4, 0);
    sh(p + 0x1680 + side * 2, a->flags);
  }
}

static gh_player_frame_status roulette_attack(gh_game_player_frame *s, const gh_player_reel_attack *a)
{
 enum {RECENT=1,CONSUME,SELECT,CHARGE,BIND,RATE,CAMERA,SAMPLE,RELEASE,RELEASE_FLAGS,
       EXIT_CAMERA,ROTATE,TRANSLATE,GIVE,ATTACK_RATE,VOICE,INPUT,FACE,PRE_GIVE_RATE,FINISH,PREPARE_CHARGE};
 const int radial=a->radial;
 const gh_player_frame_bindings *b=&s->b;gh_title_player_view *actor=&b->player->view;
 uint8_t *p=actor->bytes;uint32_t pc=0;
 if(!b->model||b->model->root.bytes!=p||!p||actor->size<=0x1684||
    actor->original_vtable214!=0x41d220||w(p+0x214)!=0x41d220||half(p+0x2fe)!=0x100||
    (!s->hurt_phase&&(p[0x2f7]||half(p+0x2f4)!=(uint16_t)(a->action<<8))))
  return fail(s,s->state_entry,GH_PLAYER_FRAME_UNSUPPORTED);
 if(!s->hurt_phase){
  put(p+0x54c,0x41f00000);uint8_t *enemies=b->init->enemies;
  if((int32_t)w(enemies+0x514)<2)put(enemies+0x514,2);
  if(a->bind_first)enemies[0x53c]=2;
  if((int8_t)enemies[0x538]<2)enemies[0x538]=2;
  put(p+0x15f4,w(p+0x15f4)|0x200u);s->hurt_phase=radial?SELECT:RECENT;
 }
 if(s->hurt_phase==RECENT){
  if(p[0x2f6]&&!p[0x649]){
   if(!b->give_binding_known||b->give_present_mask!=31||!b->give_objects)return fail(s,0x10b2e8,GH_PLAYER_FRAME_UNSUPPORTED);
   int hit;gh_hitarea_status status=gh_player_attack_recent_any_0010b2e8(actor,b->give_objects,&hit,&pc);
   if(status)return fail(s,pc?pc:0x10b2e8,GH_PLAYER_FRAME_UNSUPPORTED);
   if(hit){p[0x649]=1;s->hurt_phase=CONSUME;}else s->hurt_phase=SELECT;
  }else s->hurt_phase=SELECT;
 }
consume_slot:
 if(s->hurt_phase==CONSUME){
  if(!(w((const uint8_t*)b->work+0x58c)&0x80000u)){
   if(!b->save.bytes||b->save.size<0xae)return fail(s,0x1fac00,GH_PLAYER_FRAME_ARGUMENT);
   /* 1FAC00 shifts six slots per call. Both calls are synchronous. */
   memmove(b->save.bytes+0xa8,b->save.bytes+0xa8+a->cost,6-a->cost);
   memset(b->save.bytes + 0xae - a->cost, 0, a->cost);
  }
  if(radial)p[0x1684]=1;
  s->hurt_phase=radial?BIND:SELECT;
 }
 if(s->hurt_phase==SELECT){
  if(!p[0x2f6]){
   /* 124E58 clears only the selected target640 and timer648. The distinct
    * target644 owner remains live until the original 12CC00 frame tail. */
   if(!radial){
    put(p+0x640,0);p[0x648]=0;
    sh(p+0x5e0,0);sh(p+0x5e2,0);
    roulette_attack_sides(p,a);
    p[0x1684]=1;
   }
   s->hurt_phase=a->bind_first?BIND:PREPARE_CHARGE;
  }else s->hurt_phase=p[0x2f6]==1?CAMERA:radial?PRE_GIVE_RATE:GIVE;
 }
prepare_charge:
  if (s->hurt_phase == PREPARE_CHARGE) {
    s->pending_effect = (gh_player_frame_effect_request){0};
    if (w(p + 0x15f4) & 0x20u) {
      if (!b->save.bytes || b->save.size <= 0xae)
        return fail(s, 0x1fc0a8, GH_PLAYER_FRAME_ARGUMENT);
      const unsigned type = b->save.bytes[0xae];
      s->pending_effect = (gh_player_frame_effect_request){
          .actor = actor, .kind = type < 8 && (type & 1) ? 0x75 : 0x19, .mode = UINT32_MAX, .selector = -1};
      put(p + 0x15f4, w(p + 0x15f4) & ~0x20u);
    }
    s->hurt_phase = CHARGE;
  }
  if (s->hurt_phase == CHARGE) {
    if (s->pending_effect.actor) {
      if (!b->effect_create)
        return fail(s, 0x306528, GH_PLAYER_FRAME_UNSUPPORTED);
      const gh_player_frame_status status = b->effect_create(b->effect_context, &s->pending_effect, &pc);
      if (status)
        return fail(s, pc ? pc : 0x306528, status);
      s->pending_effect = (gh_player_frame_effect_request){0};
    }
    p[0x649] = 0;
    if (radial) {
      sh(p + 0x5e0, 0);
      sh(p + 0x5e2, 0);
      put(p + 0x640, 0);
      p[0x648] = 0;
      roulette_attack_sides(p, a);
      s->hurt_phase = CONSUME;
      goto consume_slot;
    }
    s->hurt_phase = a->bind_first ? RATE : BIND;
  }
  if (s->hurt_phase == BIND) {
    const unsigned offset = a->offset;
    if (!b->initialize_motion || !b->resource || b->resource_bytes < offset + 8 || !b->rate)
      return fail(s, 0x2a8578, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_player_motion_request request = {.player = b->player,
                                              .model = b->model,
                                              .work = b->work,
                                              .resource = b->resource,
                                              .resource_bytes = b->resource_bytes,
                                              .rate = b->rate,
                                              .motion_offset = w(b->resource + offset),
                                              .sequence_candidate_offset = w(b->resource + offset + 4),
                                              .blend_frames = 3,
                                              .release_previous_sequence = 1};
    const gh_player_init_status status = b->initialize_motion(b->motion_context, &request, &pc);
    if (status)
      return fail(s, pc ? pc : 0x2a8578,
                  status == GH_PLAYER_INIT_UNSUPPORTED ? GH_PLAYER_FRAME_UNSUPPORTED
                                                       : GH_PLAYER_FRAME_CALLEE);
    if (a->bind_first) {
      s->hurt_phase = PREPARE_CHARGE;
      goto prepare_charge;
    }
    if (radial) {
      ++p[0x2f6];
      s->hurt_phase = CAMERA;
    } else
      s->hurt_phase = RATE;
  }
  if (s->hurt_phase == RATE) {
    if (!b->roulette_time_scale)
      return fail(s, 0x292f38, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_player_frame_status status = b->roulette_time_scale(b->effect_context, a->initial_rate, &pc);
    if (status)
      return fail(s, pc ? pc : 0x292f38, status);
    p[0x2f6]++;
    s->hurt_phase = CAMERA;
  }
  if (s->hurt_phase == CAMERA) {
    if (!b->grab_camera)
      return fail(s, 0x124ec0, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_player_frame_status status = b->grab_camera(b->motion_context, b->model, &pc);
    if (status)
      return fail(s, pc ? pc : 0x124ec0, status);
    put(p + 0x15f4, w(p + 0x15f4) | 2u); /* 124F3C..124F4C, after the real camera bind. */
    s->hurt_phase = radial ? FACE : SAMPLE;
  }
  if (s->hurt_phase == FACE) {
    /* 124E68 returns for the target cleared at 10F274. */
    if (w(p + 0x640))
      return fail(s, 0x124e68, GH_PLAYER_FRAME_UNSUPPORTED);
    s->hurt_phase = SAMPLE;
  }
  if (s->hurt_phase == SAMPLE) {
    if (!b->advance_motion)
      return fail(s, 0x157c18, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_player_motion_request request = {.player = b->player,
                                              .model = b->model,
                                              .work = b->work,
                                              .resource = b->resource,
                                              .resource_bytes = b->resource_bytes,
                                              .rate = b->rate};
    int ended;
    const gh_player_frame_status status = b->advance_motion(b->motion_context, &request, &ended, &pc);
    if (status)
      return fail(s, pc ? pc : 0x157c18, status);
    s->hurt_phase = ended ? RELEASE : ROTATE;
  }
release_attack:
 if(s->hurt_phase==RELEASE){
  if(!s->pending_effect.actor&&!(w(p+0x15f4)&0x10u)){
   if(!b->save.bytes||b->save.size<=0xae)return fail(s,0x1fc0a8,GH_PLAYER_FRAME_ARGUMENT);
   const unsigned type=b->save.bytes[0xae];
   s->pending_effect=(gh_player_frame_effect_request){.actor=actor,.kind=type<8&&(type&1)?0x74:0x2e,.mode=UINT32_MAX,.selector=-1};
   put(p+0x15f4,w(p+0x15f4)|0x20u);
  }
  if(s->pending_effect.actor){
   if(!b->effect_create)return fail(s,0x306528,GH_PLAYER_FRAME_UNSUPPORTED);
   const gh_player_frame_status status=b->effect_create(b->effect_context,&s->pending_effect,&pc);
   if(status)return fail(s,pc?pc:0x306528,status);
   s->pending_effect=(gh_player_frame_effect_request){0};
  }
  s->hurt_phase=RELEASE_FLAGS;
 }
 if(s->hurt_phase==RELEASE_FLAGS){
  if(!b->roulette_stop_sound)return fail(s,0x1296d8,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_frame_status status=b->roulette_stop_sound(b->effect_context,0,&pc);
  if(status)return fail(s,pc?pc:0x1296d8,status);
  if(radial&&!s->input_result)memset(p+0x2f4,0,4);
  s->hurt_phase=EXIT_CAMERA;
 }
 if(s->hurt_phase==EXIT_CAMERA){
  const gh_player_frame_status status=roulette_restore_camera(s);if(status)return status;
  if(s->input_result)return GH_PLAYER_FRAME_OK;
  if(!radial)memset(p+0x2f4,0,4);
  s->hurt_phase=ROTATE;
 }
 if(s->hurt_phase==ROTATE){
  if(gh_player_root_rotation_0014f9f0(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=TRANSLATE;
 }
 if(s->hurt_phase==TRANSLATE){
  if(gh_player_root_translation_0014f928(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=radial?PRE_GIVE_RATE:GIVE;
 }
attack_rate:
 if(s->hurt_phase==PRE_GIVE_RATE||s->hurt_phase==ATTACK_RATE){
  if(half(p+0x3ac)&0x100u){
   if(!b->roulette_time_scale)return fail(s,0x292f38,GH_PLAYER_FRAME_UNSUPPORTED);
   const gh_player_frame_status status=b->roulette_time_scale(b->effect_context,a->contact_rate,&pc);
   if(status)return fail(s,pc?pc:0x292f38,status);
  }
  s->hurt_phase=radial?GIVE:VOICE;
 }
 if(s->hurt_phase==GIVE){
  if(!b->give_binding_known||b->give_present_mask!=31||!b->give_objects)return fail(s,0x10a438,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_hitarea_status status=gh_player_attack_hitarea_0010a438(actor,b->give_objects,&pc);
  if(status)return fail(s,pc?pc:0x10a438,GH_PLAYER_FRAME_UNSUPPORTED);
  s->hurt_phase=radial?INPUT:ATTACK_RATE;
  if(!radial)goto attack_rate;
 }
stop_voice:
 if(s->hurt_phase==VOICE){
  if(half(p+0x3ac)&1u){
   if(!b->roulette_stop_sound)return fail(s,0x2cbba0,GH_PLAYER_FRAME_UNSUPPORTED);
   const gh_player_frame_status status=b->roulette_stop_sound(b->effect_context,w(p+0x161c),&pc);
   if(status)return fail(s,pc?pc:0x2cbba0,status);
   put(p+0x161c,0);
  }
  s->hurt_phase=radial?FINISH:INPUT;
 }
 if(s->hurt_phase==INPUT){
  if(!b->idle_input||!b->idle_input_bindings)return fail(s,0x123938,GH_PLAYER_FRAME_UNSUPPORTED);
  if(!s->input_started){const gh_player_frame_status status=gh_player_idle_input_begin(b->idle_input);
   if(status)return fail(s,0x123938,status);s->input_started=1;}
  const gh_player_frame_status status=gh_game_player_dodge_input_00123938(b->idle_input,b->idle_input_bindings,&s->input_result);
  if(status)return fail(s,b->idle_input->frontier?b->idle_input->frontier:0x123938,status);
  if(s->input_result){s->hurt_phase=RELEASE;goto release_attack;}
  if(radial){s->hurt_phase=VOICE;goto stop_voice;}
  s->hurt_phase=FINISH;
 }
 if(s->hurt_phase==FINISH){
  put(p+0x674,0x3d4ccccd);sh(p+0x3ac,half(p+0x3ac)|0x800u);
 }
 return GH_PLAYER_FRAME_OK;
}
