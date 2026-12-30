#include "game_player_frame.h"
#include "game_player_attack_recent.h"
#include "game_player_frame_tail.h"
/* Real PL00 factory/model/shape owners and original PL00 resource. Motion,
 * camera, rate, effect and stop callbacks are explicit caller-test seams. */
typedef struct {const uint8_t *resource;size_t bytes;unsigned effects,binds,rates,cameras,samples,stops;
 unsigned block,ended;uint32_t last_stop,expected_rate;uint16_t sample_flags;int last_effect;} command7_frame_probe;
static gh_player_init_status command7_begin(void *opaque,const gh_player_motion_request *r,uint32_t *pc){
 command7_frame_probe *p=opaque;++p->binds;
 const unsigned action=r->player->view.bytes[0x2f5];
 const unsigned offset=action==0x17?(r->player->view.bytes[0x2f7]?0x4bc:0x494):action==0x19?0xc8:action==0x1a?0x19c:action==0x1b?0x614:0x218;
 C(r->resource == p->resource && r->resource_bytes == p->bytes &&
   r->motion_offset == w(p->resource + offset) &&
   r->sequence_candidate_offset == w(p->resource + offset + 4) &&
   r->blend_frames == (action == 0x17 ? 0 : 3) && !r->start_frame_bits && !r->flags &&
   r->release_previous_sequence == 1);
 *pc=0x2a8578;return p->block==2?GH_PLAYER_INIT_UNSUPPORTED:GH_PLAYER_INIT_OK;
}
static gh_player_frame_status command7_effect(void *opaque,const gh_player_frame_effect_request *r,uint32_t *pc){
 command7_frame_probe *p=opaque;++p->effects;p->last_effect=r->kind;
 C(!r->parameter_bits&&!r->argument3&&r->mode==UINT32_MAX&&r->selector==-1);
 *pc=0x306528;return p->block==1?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_OK;
}
static gh_player_frame_status command7_rate(void *opaque,uint32_t bits,uint32_t *pc){
 command7_frame_probe *p=opaque;++p->rates;C(bits==(p->expected_rate?p->expected_rate:0x3dcccccdu));*pc=0x292f38;
 return p->block==3?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_OK;
}
static gh_player_frame_status command7_camera(void *opaque,const gh_actor_model *model,uint32_t *pc){
 command7_frame_probe *p=opaque;++p->cameras;C(model&&model->root.bytes);*pc=0x124ec0;
 return p->block==4?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_OK;
}
static gh_player_frame_status command7_sample(void *opaque,const gh_player_motion_request *r,int *ended,uint32_t *pc){
 command7_frame_probe *p=opaque;++p->samples;*pc=0x157c18;
 if(p->block==5)return GH_PLAYER_FRAME_UNSUPPORTED;
 *ended=p->ended;uint16_t flags=p->ended?0:p->sample_flags?p->sample_flags:1;memcpy(r->player->view.bytes+0x3ac,&flags,2);
 return GH_PLAYER_FRAME_OK;
}
static gh_player_frame_status command7_stop(void *opaque,uint32_t handle,uint32_t *pc){
 command7_frame_probe *p=opaque;++p->stops;p->last_stop=handle;*pc=0x2cbba0;
 return p->block==6?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_OK;
}
static gh_player_frame_status command7_exit(void *opaque,const gh_player_frame_bindings *b,uint32_t *pc){
 (void)opaque;C(b->player&&!(w(b->player->view.bytes+0x15f4)&2u));*pc=0;return GH_PLAYER_FRAME_OK;
}
static gh_player_frame_status command7_checked_step(gh_game_player_frame *frame,const gh_player_frame_bindings *bindings){
 static unsigned round;const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 fenv_t saved;C(!fegetenv(&saved));const int mode=modes[round++%4];
 C(!fesetround(mode)&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
 gh_player_frame_status status=gh_game_player_frame_00108ab0(frame,bindings);
 C(fegetround()==mode&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO&&!fesetenv(&saved));return status;
}
/* Original115F60/1160A0 share the placed-motion prefix and camera loop.
 * Use the existing real PL00 owner supplied by the enclosing ISO fixture. */
typedef struct {
  const uint8_t *resource;
  size_t bytes;
  unsigned row, block, ended;
  unsigned binds, cameras, samples, exits;
} placed_frame_probe;
static gh_player_init_status placed_frame_begin(void *opaque, const gh_player_motion_request *r,
                                                uint32_t *pc)
{
  placed_frame_probe *p = opaque;
  ++p->binds;
  C(r->resource == p->resource && r->resource_bytes == p->bytes &&
    r->motion_offset == w(p->resource + p->row) &&
    r->sequence_candidate_offset == w(p->resource + p->row + 4) && !r->start_frame_bits &&
    !r->blend_frames && !r->flags && r->release_previous_sequence == 1);
  *pc = 0x2a8578;
  return p->block == 1 ? GH_PLAYER_INIT_UNSUPPORTED : GH_PLAYER_INIT_OK;
}
static gh_player_frame_status placed_frame_camera(void *opaque, const gh_actor_model *model, uint32_t *pc)
{
  placed_frame_probe *p = opaque;
  ++p->cameras;
  C(model && model->root.bytes);
  *pc = 0x124ec0;
  return p->block == 2 ? GH_PLAYER_FRAME_UNSUPPORTED : GH_PLAYER_FRAME_OK;
}
static gh_player_frame_status placed_frame_sample(void *opaque, const gh_player_motion_request *r,
                                                  int *ended, uint32_t *pc)
{
  placed_frame_probe *p = opaque;
  ++p->samples;
  C(p->cameras && !p->exits && r->rate);
  *pc = 0x157c18;
  if (p->block == 3)
    return GH_PLAYER_FRAME_UNSUPPORTED;
  *ended = p->ended;
  return GH_PLAYER_FRAME_OK;
}
static gh_player_frame_status placed_frame_exit(void *opaque, const gh_player_frame_bindings *b,
                                                uint32_t *pc)
{
  placed_frame_probe *p = opaque;
  ++p->exits;
  C(p->samples && b->player && (w(b->player->view.bytes + 0x15f4) & 2u));
  *pc = 0x124f60;
  if (p->block == 4)
    return GH_PLAYER_FRAME_UNSUPPORTED;
  /* Actual124F60 clears camera ownership inside the service. */
  put(b->player->view.bytes + 0x15f4, w(b->player->view.bytes + 0x15f4) & ~2u);
  *pc = 0;
  return GH_PLAYER_FRAME_OK;
}
static void check_placed_script_frame(gh_game_title_player *player, gh_actor_model *model,
                                      gh_game_init_state *init, gh_boot_work *work, gh_core_save_view save,
                                      const uint8_t *resource, size_t bytes, const uint8_t *elf,
                                      size_t elf_size)
{
  uint8_t raw[GH_TITLE_PLAYER_BYTES], old_alias[12];
  gh_boot_work old_work = *work;
  memcpy(raw, player->view.bytes, sizeof(raw));
  memcpy(old_alias, player->view.alias_f0, 12);
  const gh_game_mt random = init->random;
  uint8_t *p = player->view.bytes;
  float rate = 1;
  for (unsigned action = 0x34; action <= 0x35; action++)
    for (unsigned initial = 0; initial < 2; initial++) {
      memcpy(p, raw, sizeof(raw));
      memcpy(player->view.alias_f0, old_alias, 12);
      *work = old_work;
      placed_frame_probe probe = {.resource = resource,
                                  .bytes = bytes,
                                  .row = action == 0x34 ? 0x8b8 : 0x954,
                                  .block = initial ? 2 : 1,
                                  .ended = 1};
      C(bytes >= probe.row + 8);
      gh_player_frame_bindings b = {.player = player,
                                    .model = model,
                                    .init = init,
                                    .work = work,
                                    .save = save,
                                    .resource = resource,
                                    .resource_bytes = bytes,
                                    .rate = &rate,
                                    .elf = elf,
                                    .elf_bytes = elf_size,
                                    .initialize_motion = placed_frame_begin,
                                    .advance_motion = placed_frame_sample,
                                    .motion_context = &probe,
                                    .grab_camera = placed_frame_camera,
                                    .damage_camera_exit = placed_frame_exit,
                                    .damage_context = &probe};
      put(p + 0x2f4, (action << 8) | (initial << 16));
      put(p + 0x15f4, 0);
      put(p + 0x660, 0x41200000);
      put(p + 0x668, 0x41f00000);
      put(p + 0x670, 0x3f000000);
      put(player->view.alias_f0, 0x3f800000);
      put(player->view.alias_f0 + 4, 0x40e00000);
      put(player->view.alias_f0 + 8, 0x40000000);
      put(p + 0x104, 0);
      memset(p + 0x330, 0, 16);
      memset(p + 0x360, 0, 16);
      put(p + 0x364, 0x3e800000);
      memset(p + 0x1644, 0xa5, 20);
      p[0x5e0] = p[0x5e2] = 9;
      put(p + 0x640, 123);
      p[0x648] = 7;
      put((uint8_t *)work + 0x5e4, 0);
      gh_game_player_frame frame = {.b = b, .bound = 1, .stage = 14, .state_entry = 0x10b6b0};
      C(command7_checked_step(&frame, &b) == GH_PLAYER_FRAME_UNSUPPORTED &&
        frame.state_entry == (action == 0x34 ? 0x115f60u : 0x1160a0u) &&
        frame.frontier == (initial ? 0x124ec0u : 0x2a8578u) && w(p + 0x54c) == 0x40a00000);
      if (!initial) {
        C(probe.binds == 1 && !probe.cameras && !p[0x2f6] && !w(p + 0x640) && !p[0x648] && !p[0x5e0] &&
          !p[0x5e2]);
        for (unsigned i = 0; i < 5; i++)
          C(!w(p + 0x1644 + i * 4));
        C(w(player->view.alias_f0) == 0x41200000 && w(player->view.alias_f0 + 4) == 0x40e00000 &&
          w(player->view.alias_f0 + 8) == 0x41f00000 && !memcmp(p + 0x490, player->view.alias_f0, 12) &&
          w(p + 0x104) == 0x3f000000);
        /* A suspended bind must not replay placement from a subsequently changed destination. */
        put(p + 0x660, 0x42b40000);
        probe.block = 2;
        C(command7_checked_step(&frame, &b) == GH_PLAYER_FRAME_UNSUPPORTED && frame.frontier == 0x124ec0 &&
          probe.binds == 2 && probe.cameras == 1 && p[0x2f6] == 1 &&
          w(player->view.alias_f0) == 0x41200000);
      } else
        C(!probe.binds && probe.cameras == 1 && p[0x2f6] == 1 && w(p + 0x640) == 123 && p[0x648] == 7);
      probe.block = 3;
      C(command7_checked_step(&frame, &b) == GH_PLAYER_FRAME_UNSUPPORTED && frame.frontier == 0x157c18 &&
        probe.cameras == 2 && probe.samples == 1 && (w(p + 0x15f4) & 2u));
      probe.block = 4;
      C(command7_checked_step(&frame, &b) == GH_PLAYER_FRAME_UNSUPPORTED && frame.frontier == 0x124f60 &&
        probe.cameras == 2 && probe.samples == 2 && probe.exits == 1 && p[0x2f5] == action &&
        p[0x2f6] == 1);
      probe.block = 0;
      C(command7_checked_step(&frame, &b) == GH_PLAYER_FRAME_UNSUPPORTED && frame.frontier == 0x1fd610 &&
        frame.stage == 16 && probe.cameras == 2 && probe.samples == 2 && probe.exits == 2 &&
        !w(p + 0x2f4) && !(w(p + 0x15f4) & 2u) && w(p + 0x104) == (initial ? 0x3e800000u : 0x3f400000u) &&
        !memcmp(&random, &init->random, sizeof(random)));
      C(command7_checked_step(&frame, &b) == GH_PLAYER_FRAME_UNSUPPORTED && frame.frontier == 0x1fd610 &&
        probe.cameras == 2 && probe.samples == 2 && probe.exits == 2 &&
        probe.binds == (initial ? 0u : 2u) && !w(p + 0x2f4));
    }
  memcpy(p, raw, sizeof(raw));
  memcpy(player->view.alias_f0, old_alias, 12);
  *work = old_work;
}

static void check_command7_frame(gh_game_title_player *player,gh_actor_model *model,gh_game_init_state *init,
 gh_boot_work *work,gh_core_save_view save,const uint8_t *resource,size_t bytes,gh_hitarea_object give[5],
 const uint8_t *elf,size_t elf_size,gh_hitarea_object *target,gh_collision_pairs *pairs)
{
 uint8_t raw[GH_TITLE_PLAYER_BYTES],saved_save[GH_CORE_SAVE_BYTES],manager[sizeof(init->enemies)],heat[sizeof(init->heat)];
 memcpy(raw,player->view.bytes,sizeof(raw));memcpy(saved_save,save.bytes,sizeof(saved_save));
 memcpy(manager,init->enemies,sizeof(manager));memcpy(heat,init->heat,sizeof(heat));gh_game_mt random=init->random;gh_boot_work old_work=*work;
 command7_frame_probe probe={.resource=resource,.bytes=bytes,.block=1};
 gh_player_tail_target_slot slot={.known=1,.view=&player->view,.expected_guest_token=123};float rate=1;
 gh_player_frame_bindings b={.player=player,.model=model,.init=init,.work=work,.save=save,
  .resource=resource,.resource_bytes=bytes,.rate=&rate,.target_644=&slot,
  .initialize_motion=command7_begin,.advance_motion=command7_sample,.motion_context=&probe,
  .effect_create=command7_effect,.effect_context=&probe,.roulette_time_scale=command7_rate,
  .grab_camera=command7_camera,.damage_camera_exit=command7_exit,.roulette_stop_sound=command7_stop,
  .give_binding_known=1,.give_present_mask=31,.give_objects=give};
 uint8_t *p = player->view.bytes;
 /* Both rear prompts enter the same real class-zero dispatch and return
  * to the common Take tail. Suspend the bind, camera, sample and slowdown
  * separately. No pending stage may repeat a completed rank award. */
 for (unsigned variant = 0; variant < 2; ++variant) {
   gh_player_frame_bindings strike = b;
   strike.elf = elf;
   strike.elf_bytes = elf_size;
   probe = (command7_frame_probe){.resource = resource,
                                  .bytes = bytes,
                                  .block = 2,
                                  .sample_flags = 0x101,
                                  .expected_rate = 0x3d4ccccd};
   put(p + 0x2f4, 0x1700u | (variant << 24));
   put(p + 0x15f4, 0);
   put(p + 0x1610, 0x3f800000);
   memset(p + 0x100, 0, 12);
   memset(p + 0x330, 0, 16);
   memset(p + 0x360, 0, 16);
   put(save.bytes + 0x1c, 0);
   put(save.bytes + 0x14, 0);
   put((uint8_t *)work + 0x5e4, 0);
   gh_game_player_frame turn = {.b = strike, .bound = 1, .stage = 14, .state_entry = 0x10b6b0};
   C(command7_checked_step(&turn, &strike) == GH_PLAYER_FRAME_UNSUPPORTED && turn.frontier == 0x2a8578 &&
     turn.state_entry == 0x111010 && probe.binds == 1 && !probe.cameras && !p[0x2f6]);
   probe.block = 4;
   C(command7_checked_step(&turn, &strike) == GH_PLAYER_FRAME_UNSUPPORTED && turn.frontier == 0x124ec0 &&
     probe.binds == 2 && probe.cameras == 1 && p[0x2f6] == 1 && w(p + 0x54c) == 0x41700000);
   const uint32_t reward = w(save.bytes + 0x1c);
   C((reward & 0xffffu) > 0 && w(p + 0x1660) == 37 + variant && w(p + 0x1664) == 37 + variant);
   probe.block = 5;
   C(command7_checked_step(&turn, &strike) == GH_PLAYER_FRAME_UNSUPPORTED && turn.frontier == 0x157c18 &&
     probe.cameras == 2 && probe.samples == 1);
   probe.block = 3;
   C(command7_checked_step(&turn, &strike) == GH_PLAYER_FRAME_UNSUPPORTED && turn.frontier == 0x292f38 &&
     probe.samples == 2 && probe.rates == 1 && w(give[variant ? 4 : 1].bytes + 0x4c) == 50);
   probe.block = 0;
   C(command7_checked_step(&turn, &strike) == GH_PLAYER_FRAME_UNSUPPORTED && turn.frontier == 0x1fd610 &&
     turn.stage == 16 && probe.binds == 2 && probe.cameras == 2 && probe.samples == 2 && probe.rates == 2 &&
     w(save.bytes + 0x1c) == reward && !memcmp(&random, &init->random, sizeof(random)));
   uint32_t reset = 0;
   for (unsigned i = 0; i < 5; ++i)
     C(!gh_hitarea_object_set_active_001fd668(give + i, 0, &reset));
   memcpy(p, raw, sizeof(raw));
   memcpy(save.bytes, saved_save, sizeof(saved_save));
   *work = old_work;
 }
 probe = (command7_frame_probe){.resource = resource, .bytes = bytes, .block = 1};
 work->room = 0x103;
 put(p + 0x2f4, 0x2000);
 put(p + 0x15f4, 0x20);
 put(p+0x640,123);put(p+0x644,123);p[0x648]=90;p[0x649]=7;put(p+0x161c,99);put(p+0x1610,0x3f800000);
 memset(p+0x100,0,12);memset(p+0x330,0,16);memset(p+0x360,0,16);save.bytes[0xae]=0;
 for(unsigned i=0;i<6;++i)save.bytes[0xa8+i]=(uint8_t)(i+1);
 memset(init->enemies+0x514,0,4);init->enemies[0x538]=255;init->enemies[0x53c]=77;
 gh_game_player_frame frame={.b=b,.bound=1,.stage=15,.state_entry=0x112318};
 C(command7_checked_step(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x306528&&
  !w(p+0x640)&&!p[0x648]&&w(p+0x644)==123&&slot.known&&slot.view==&player->view&&slot.expected_guest_token==123&&
  w(p+0x54c)==0x41f00000&&w(init->enemies+0x514)==2&&init->enemies[0x538]==2&&init->enemies[0x53c]==77&&
  w(p+0x1660)==0x16&&w(p+0x1664)==0x16&&w(p+0x1668)==50&&w(p+0x166c)==50&&
  w(p+0x1670)==0x22&&w(p+0x1674)==0x22&&p[0x1680]==10&&p[0x1682]==10&&p[0x1684]==1&&
  !(w(p+0x15f4)&0x20)&&probe.last_effect==0x19&&save.bytes[0xa8]==1);
 /* Compose the real 12CC00 consumer with the retained raw644/typed owner.
  * A mismatched token still fails; an unavailable effect service retries
  * without losing the owner. Only successful tail cleanup clears both. */
 gh_game_player_frame_tail tail={0};float previous[3];memcpy(previous,player->view.alias_f0,12);
 gh_player_frame_tail_bindings tb={.player=player,.work=work,.init=init,.save=save,
  .save_binding_known=1,.previous_world_position=previous,.target_644=&slot,
  .auxiliary_bindings_known=1,.policy=GH_STATIC_BINARY32_REFERENCE};
 slot.expected_guest_token=124;
 C(gh_game_player_frame_tail_001097e0(&tail,&tb)==GH_PLAYER_TAIL_UNSUPPORTED&&tail.frontier==0x12cc00&&w(p+0x644)==123);
 slot.expected_guest_token=123;
 C(gh_game_player_frame_tail_001097e0(&tail,&tb)==GH_PLAYER_TAIL_ARGUMENT&&tail.frontier==0x306168&&slot.view==&player->view&&w(p+0x644)==123);
 gh_game_effects tail_effects={.ready=1};uint8_t *tail_esp=calloc(1,0x100180),*tail_emitters=calloc(1,0x26060);C(tail_esp&&tail_emitters);
 gh_effect_release_bindings tail_release={.effects=&tail_effects,.esp=tail_esp,.esp_bytes=0x100180,.emitters=tail_emitters,.emitter_bytes=0x26060};tb.effects=&tail_release;
 /* A pending tail binds its dependency identity; retry readiness in place. */
 tail=(gh_game_player_frame_tail){0};put(p+0x698,0);put(p+0x6a0,0);tail_effects.ready=0;
 C(gh_game_player_frame_tail_001097e0(&tail,&tb)==GH_PLAYER_TAIL_ARGUMENT&&tail.frontier==0x306168&&slot.view==&player->view&&w(p+0x644)==123);
 tail_effects.ready=1;
 C(!gh_game_player_frame_tail_001097e0(&tail,&tb)&&tail.complete&&!w(p+0x644)&&!slot.view&&!slot.expected_guest_token&&slot.known);
 C(!gh_game_player_frame_tail_001097e0(&tail,&tb));free(tail_esp);free(tail_emitters);
 C(command7_checked_step(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&probe.effects==2&&!probe.binds);
 probe.block=2;C(command7_checked_step(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x2a8578&&probe.effects==3&&!p[0x649]);
 C(command7_checked_step(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&probe.binds==2&&probe.effects==3);
 probe.block=3;C(command7_checked_step(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x292f38&&!p[0x2f6]);
 probe.block=4;C(command7_checked_step(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x124ec0&&p[0x2f6]==1);
 probe.block=5;C(command7_checked_step(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x157c18&&(w(p+0x15f4)&2u));
 probe.block=6;C(command7_checked_step(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x2cbba0&&w(p+0x161c)==99);
 const unsigned samples=probe.samples;probe.block=0;
 C(command7_checked_step(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x123938&&
  !w(p+0x161c)&&probe.samples==samples&&probe.last_stop==99&&save.bytes[0xa8]==1&&p[0x2f6]==1);
 const uint8_t *node;gh_collision_pair_shape cylinder;C(!gh_hitarea_node_at(give+1,0,&node,&cylinder));
 C(w(give[1].bytes+0x44)==0x0022000a&&!w(give[1].bytes+0x40)&&w(give[1].bytes+0x4c)==50&&
  w(cylinder.record+0x134)==0x3f666666&&w(cylinder.record+0x138)==0x3f000000&&w(cylinder.record+0x1f4)==0x3e99999a);
 /* The new shape is admitted only with the recovered command7 payload.
  * Rejections precede any Give or collider mutation. Both sides are real. */
 uint8_t configured[GH_TITLE_PLAYER_BYTES],give_bytes[5][0x50];memcpy(configured,p,sizeof(configured));
 for(unsigned i=0;i<5;++i)memcpy(give_bytes[i],give[i].bytes,0x50);
 for(unsigned fault=0;fault<7;++fault){
  memcpy(p,configured,sizeof(configured));
  if(fault==0)put(p+0x1668,51);if(fault==1)put(p+0x1670,0x23);
  if(fault==2)put(p+0x1678,1);if(fault==3)p[0x1680]=100;
  if(fault==4)p[0x1684]=0;if(fault==5)put(p+0x2f4,0x01012000);
  if(fault==6){uint16_t kind=0x101;memcpy(p+0x2fe,&kind,2);}
  uint32_t rejected_pc=0;C(gh_player_attack_hitarea_0010a438(&player->view,give,&rejected_pc)&&rejected_pc==0x10a608);
  for(unsigned i=0;i<5;++i)C(!memcmp(give[i].bytes,give_bytes[i],0x50));
 }
 memcpy(p,configured,sizeof(configured));uint16_t right=2;memcpy(p+0x3ac,&right,2);uint32_t right_pc;
 C(!gh_player_attack_hitarea_0010a438(&player->view,give,&right_pc)&&w(give[1].bytes+0x4c)==50);
 memcpy(p,configured,sizeof(configured));
 /* Publish this exact new Give through the actual native collision path,
  * not by assigning Take bytes or last-hit actor metadata. */
 uint32_t pc=0,pause[2];C(!gh_hitarea_pause_words_from_elf(elf,elf_size,pause));
 gh_game_scene_tables tables={0};gh_hitarea_frame ledger={0};
 gh_hitarea_frame_bindings lb={.tables=&tables,.boot_elf=elf,.boot_elf_size=elf_size,
  .current_player=&player->view,.player_pause_words=pause};
 put((uint8_t*)work+0xac,0);put((uint8_t*)work+0xb0,0);C(!gh_frame_counter_advance(work));
 C(!gh_collision_pairs_step_002b9d58(pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
  !gh_hitarea_frame_resume_bound_001fdfd8(init,work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&pc));
 const gh_title_player_view *published_source=NULL;
 C(!gh_hitarea_object_last_hit_actor(target,&published_source)&&published_source==&player->view&&
  w(target->bytes+0x44)==0x0022000a&&!w(target->bytes+0x40)&&w(target->bytes+0x4c)==50&&w(target->bytes+0x60)==3);

 /* Existing production ledger's real retained victim: argument1 accepts any
  * non-NULL identity, even where argument0 deliberately filters dependency. */
 const gh_title_player_view *victim=NULL;C(!gh_hitarea_object_last_hit_actor(give+1,&victim)&&victim);
 uint32_t dependency=w(victim->bytes+0x564);put(victim->bytes+0x564,0x2a2);int hit;
 C(!gh_player_attack_recent_0010b2e8(&player->view,give,&hit,&pc)&&!hit);
 C(!gh_player_attack_recent_any_0010b2e8(&player->view,give,&hit,&pc)&&hit);put(victim->bytes+0x564,dependency);
 frame=(gh_game_player_frame){.b=b,.bound=1,.stage=15,.state_entry=0x112318};probe.block=4;
 C(command7_checked_step(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x124ec0&&p[0x649]==1&&save.bytes[0xa8]==2);
 C(command7_checked_step(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&save.bytes[0xa8]==2);
 /* Ended motion releases original CORE2E and returns idle without consuming a
  * second reel. A retained old sound is not spuriously stopped by release. */
 probe.block=0;probe.ended=1;put(p+0x15f4,0);put(p+0x161c,88);
 C(command7_checked_step(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x123938&&
  !w(p+0x2f4)&&probe.last_effect==0x2e&&probe.last_stop==0&&w(p+0x161c)==88&&save.bytes[0xa8]==2);
 /* Original Work58C bit80000 suppresses only the stock shift. */
 put(p+0x2f4,0x00012000);p[0x649]=0;probe.block=4;
 put((uint8_t*)work+0x58c,w((uint8_t*)work+0x58c)|0x80000u);
 frame=(gh_game_player_frame){.b=b,.bound=1,.stage=15,.state_entry=0x112318};
 C(command7_checked_step(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x124ec0&&p[0x649]==1&&save.bytes[0xa8]==2);
 /* Original phases beyond1 go directly to Give/input, without advancing
  * the animation or replaying the initialization prefix. */
 put(p+0x2f4,0x00022000);p[0x649]=1;{uint16_t active=2;memcpy(p+0x3ac,&active,2);}probe.block=0;const unsigned old_samples=probe.samples;
 frame=(gh_game_player_frame){.b=b,.bound=1,.stage=15,.state_entry=0x112318};
 C(command7_checked_step(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x123938&&probe.samples==old_samples);
 /* Odd styles select CORE75, not CORE19. The effect seam deliberately
  * declines; the native producer must independently implement its profile. */
 put(p+0x2f4,0x2000);put(p+0x15f4,0x20);save.bytes[0xae]=1;probe.block=1;
 frame=(gh_game_player_frame){.b=b,.bound=1,.stage=15,.state_entry=0x112318};
 C(command7_checked_step(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x306528&&probe.last_effect==0x75);
 const unsigned old_effects=probe.effects;
 for(unsigned fault=0;fault<4;++fault){
  put(p+0x2f4,fault==0?0x01002000: fault==1?0x00012001: fault==2?0x2100:0x2000);
  if(fault==3)p[0x214]^=1;
  uint8_t snapshot[GH_TITLE_PLAYER_BYTES];memcpy(snapshot,p,sizeof(snapshot));
  frame=(gh_game_player_frame){.b=b,.bound=1,.stage=15,.state_entry=0x112318};
  C(command7_checked_step(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x112318&&
   !memcmp(snapshot,p,sizeof(snapshot))&&probe.effects==old_effects);
  if (fault == 3)
    p[0x214] ^= 1;
 }
 /* 111210 and 1114B0 share the bind-first path. Keep their real PL00
  * resources and Give owners and interrupt each side of the charge. */
 for (unsigned alt = 0; alt < 2; alt++) {
   work->room = alt ? 0x103 : 0x100;
   const uint32_t entry = alt ? 0x1114b0 : 0x111210;
   const unsigned power = alt ? 700 : 400;
   probe = (command7_frame_probe){.resource = resource,
                                  .bytes = bytes,
                                  .block = 2,
                                  .sample_flags = 0x101,
                                  .expected_rate = alt ? 0x3e4ccccd : 0x3dcccccd};
   put(p + 0x2f4, alt ? 0x1b00 : 0x1a00);
   put(p + 0x15f4, 0x20);
   put(p + 0x640, 123);
   p[0x648] = 90;
   p[0x649] = 7;
   put(p + 0x161c, 99);
   put(p + 0x1610, 0x3f800000);
   save.bytes[0xae] = 0;
   put((uint8_t *)work + 0x58c, w((uint8_t *)work + 0x58c) & ~0x80000u);
   for (unsigned i = 0; i < 6; i++)
     save.bytes[0xa8 + i] = (uint8_t)(i + 1);
   frame = (gh_game_player_frame){.b = b, .bound = 1, .stage = 15, .state_entry = entry};
   C(command7_checked_step(&frame, &b) == GH_PLAYER_FRAME_UNSUPPORTED && frame.frontier == 0x2a8578 &&
     !probe.effects && p[0x649] == 7 && !w(p + 0x640) && !p[0x648] && init->enemies[0x53c] == 2);
   probe.block = 1;
   C(command7_checked_step(&frame, &b) == GH_PLAYER_FRAME_UNSUPPORTED && frame.frontier == 0x306528 &&
     probe.binds == 2 && probe.effects == 1 && probe.last_effect == 0x19 && p[0x649] == 7);
   probe.block = 4;
   C(command7_checked_step(&frame, &b) == GH_PLAYER_FRAME_UNSUPPORTED && frame.frontier == 0x124ec0 &&
     probe.binds == 2 && probe.effects == 2 && probe.rates == 1 && !p[0x649] && p[0x2f6] == 1 &&
     save.bytes[0xa8] == 1);
   probe.expected_rate = alt ? 0x3d4ccccd : 0x3dcccccd;
   probe.block = 6;
   C(command7_checked_step(&frame, &b) == GH_PLAYER_FRAME_UNSUPPORTED && frame.frontier == 0x2cbba0 &&
     probe.rates == 2 && probe.samples == 1 && probe.last_stop == 99 && save.bytes[0xa8] == 1);
   gh_collision_pair_shape hit_shape;
   const unsigned area = alt ? 4 : 1;
   C(!gh_hitarea_node_at(give + area, 0, &node, &hit_shape));
   C(w(give[area].bytes + 0x44) == 0x001e0123 && w(give[area].bytes + 0x4c) == power);
   if (alt)
     C(w(hit_shape.record + 0x138) == 0x3f800000 && w(hit_shape.record + 0x1f0) == 0x40000000 &&
       w(hit_shape.record + 0x1f4) == 0x400ccccd && w(hit_shape.record + 0x1f8) == 0x40000000);
   else
     C(w(hit_shape.record + 0x1f4) == 0x3f800000);
   probe.block = 0;
   C(command7_checked_step(&frame, &b) == GH_PLAYER_FRAME_UNSUPPORTED && frame.frontier == 0x123938 &&
     probe.samples == 1 && probe.rates == 2 && !w(p + 0x161c));
   /* The preceding collision published a retained victim. Contact takes
   * two slots exactly once, including a camera retry on the next tick. */
   C(!gh_player_attack_recent_any_0010b2e8(&player->view, give, &hit, &pc) && hit);
   frame = (gh_game_player_frame){.b = b, .bound = 1, .stage = 15, .state_entry = entry};
   probe.block = 4;
   for (unsigned retry = 0; retry < 2; retry++) {
     C(command7_checked_step(&frame, &b) == GH_PLAYER_FRAME_UNSUPPORTED && frame.frontier == 0x124ec0 &&
       p[0x649] == 1 && save.bytes[0xa8] == 3 && save.bytes[0xab] == 6 && !save.bytes[0xac] &&
       !save.bytes[0xad]);
   }
   put(p + 0x1668, power + 1);
   C(gh_player_attack_hitarea_0010a438(&player->view, give, &pc) == GH_HITAREA_UNSUPPORTED &&
     pc == 0x10a608);
 }
 /* 10F1F0 clears the target only after the charge callback. Stock is
  * spent before binding, with no repeated debit on a provider retry. */
 work->room=0x103;put((uint8_t*)work+0x58c,w((uint8_t*)work+0x58c)&~0x80000u);
 probe=(command7_frame_probe){.resource=resource,.bytes=bytes,.block=1};
 put(p+0x2f4,0x1900);put(p+0x15f4,0x20);put(p+0x640,123);p[0x648]=90;
 put(p+0x161c,88);put(p+0x1610,0x3f800000);p[0x649]=5;
 save.bytes[0xae]=0;for(unsigned i=0;i<6;++i)save.bytes[0xa8+i]=(uint8_t)(i+1);
 frame=(gh_game_player_frame){.b=b,.bound=1,.stage=15,.state_entry=0x10f1f0};
 C(command7_checked_step(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x306528&&
   w(p+0x640)==123&&p[0x648]==90&&save.bytes[0xa8]==1&&probe.last_effect==0x19);
 probe.block=2;
 for(unsigned retry=0;retry<2;retry++){
  C(command7_checked_step(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x2a8578&&
   !w(p+0x640)&&!p[0x648]&&!p[0x649]&&save.bytes[0xa8]==2&&save.bytes[0xac]==6&&!save.bytes[0xad]&&
   p[0x1684]==1&&w(p+0x1680)==0x01230123&&w(p+0x1668)==90&&w(p+0x166c)==90&&
   w(p+0x1660)==14&&w(p+0x1664)==14&&w(p+0x1670)==28&&w(p+0x1674)==28);
 }
 probe.block=4;
 C(command7_checked_step(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x124ec0&&
   !probe.rates&&p[0x2f6]==1);
 probe.block=0;
 C(command7_checked_step(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x123938&&
   !probe.stops&&w(p+0x161c)==88&&probe.samples==1&&save.bytes[0xa8]==2);
 gh_collision_pair_shape radial;
 C(!gh_hitarea_node_at(give,0,&node,&radial)&&w(radial.record+0x1f4)==0x40c00000&&
   w(give[0].bytes+0x44)==0x001c0123&&w(give[0].bytes+0x4c)==90&&
   !w(give[0].bytes+0x10)&&!w(give[0].bytes+0x14)&&!w(give[0].bytes+0x18));
 for(unsigned side=0;side<2;++side){
  p[0x3ac]=(uint8_t)(1u<<side);
  C(!gh_player_attack_hitarea_0010a438(&player->view,give,&pc));
  put(p+0x1668+4*side,91);
  C(gh_player_attack_hitarea_0010a438(&player->view,give,&pc)==GH_HITAREA_UNSUPPORTED&&pc==0x10a608);
  put(p+0x1668+4*side,90);
 }
 put(p+0x2f4,0x01001900);
 frame=(gh_game_player_frame){.b=b,.bound=1,.stage=15,.state_entry=0x10f1f0};
 C(command7_checked_step(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x10f1f0&&
   save.bytes[0xa8]==2);
 C(!memcmp(&random,&init->random,sizeof(random)));
 for(unsigned i=0;i<5;++i)C(!gh_hitarea_object_set_active_001fd668(give+i,0,&pc));
 memcpy(player->view.bytes,raw,sizeof(raw));memcpy(save.bytes,saved_save,sizeof(saved_save));
 memcpy(init->enemies,manager,sizeof(manager));memcpy(init->heat,heat,sizeof(heat));*work=old_work;
 puts("PASS command7 112318 caller with real PL00 factory/model/Give owners: original218/21C blend3, charge/rate/camera/sample/stop retries, native16h cylinder, argument1 hit stock-once, ended release; motion/camera/effect callbacks are test seams");
}
