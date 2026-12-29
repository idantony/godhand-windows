/* Actual registered EM20, real authored attack clips, effects and HitAreas.
 * The sound callback tests only the native consumer/retry contract, not PCM. */
typedef struct {const gh_enemy_entry *entry;unsigned calls,completed;const gh_motion_sound_request *pending;} transform_attack_sound_probe;
static gh_actor_motion_status transform_attack_sound(void *opaque,const gh_motion_sound_request *r,
 uint32_t *handle,uint32_t *pc)
{
 transform_attack_sound_probe *p=opaque;
 TM_CHECK(r->actor&&r->actor->bytes==p->entry->object.view.bytes&&r->model==&p->entry->initialize.model.model&&r->sequence_owner);
 ++p->calls;
 if(!p->pending){p->pending=r;*pc=0x2cba48;*handle=0;return GH_ACTOR_MOTION_CALLEE;}
 TM_CHECK(p->pending==r);p->pending=NULL;++p->completed;*pc=0;*handle=1;return GH_ACTOR_MOTION_OK;
}
/* Complete the actual, still queued 21E760 trails. Leave the earlier
 * spawn group to its separate fixture, as in the shockwave checks. */
static void street_attack_trails(gh_enemy_entry *e,const gh_effect_create_bindings *fx,unsigned index)
{
 gh_game_effects *owner=fx->storage.effects;
 const uint32_t tag=(index<<16)|0x58u;
 unsigned first=256;
 for(unsigned i=0;i<256;++i){
  gh_effect_emitter_view v;
  if(gh_effect_create_emitter_at(owner,i,&v)||word(v.payload+0x18c)!=tag||
     (word(v.payload+0x114)&0x40000000u))continue;
  TM_CHECK(v.part==fx->model->parts+29&&gh_effect_devil_emitter_is_bound(owner,&v));
  first=i;break;
 }
 TM_CHECK(first<256&&!gh_effect_create_bind_trail_pools(owner,e->b.pools));
 gh_effects_frame_globals globals={0};gh_game_scene_aux profile={0};uint32_t ticks=0;
 const uint32_t old_speed=word((uint8_t*)e->b.work+0x574);
 TM_CHECK(!gh_effects_frame_globals_from_elf(&globals,e->b.boot_elf,e->b.boot_elf_bytes)&&
   !gh_effects_frame_set_speed_00292f38(&globals,e->b.init,&globals.canonical_ratio_754c48,0x3f800000));
 tf_put((uint8_t*)e->b.work+0x574,0x3f800000);
 const gh_effects_frame_bindings fb={.storage=fx->storage,.work=e->b.work,.init=e->b.init,
   .globals=&globals,.profile=&profile,.clock=rise_clock,.clock_context=&ticks,
   .atan_coeff=fx->atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE};
 uint8_t *part=fx->model->parts[29].bytes;
 uint8_t saved[64];memcpy(saved,part+0x80,64);
 const float matrix[16]={1,0,0,0,0,1,0,0,0,0,1,0,7,8,9,1};
 memcpy(part+0x80,matrix,64);
 unsigned seen=0,moved=0,alive=0;
 for(unsigned step=0;step<128;++step){
  /* No room ambience or player-region refresh in this component. */
  gh_game_effects_frame frame={.emitter_index=first,.region_stage=4};
  gh_effect_status status=gh_game_effects_frame_update_0030f228(&frame,&fb);
  if(status)fprintf(stderr,"STREET_TRAIL %X step%u pc%08X status%u emitter%u/%u esp%u/%u\n",
    index,step,frame.frontier,status,frame.emitter_index,frame.emitter_stage,frame.esp_index,frame.esp_stage);
  TM_CHECK(!status);
  alive=0;
  for(unsigned slot=0;slot<1024;++slot){
   gh_effect_esp_view v;
   if(gh_effect_create_esp_at(owner,slot,&v)||v.type!=0x24||word(v.payload+0x23a)!=tag)continue;
   TM_CHECK(v.initialized&&gh_effect_esp_trail_is_bound(owner,&v)&&gh_effect_devil_esp_is_bound(owner,&v));
   gh_effect_esp_view stale=v;stale.serial++;
   TM_CHECK(!gh_effect_esp_trail_is_bound(owner,&stale));
   const float *a,*b;unsigned count;
   TM_CHECK(!gh_effect_create_esp_trail_view_edges(owner,slot,v.serial,&a,&b,&count)&&b&&count==25);
   for(unsigned k=0;k<2;k++){
    const uint8_t *packet;size_t size;unsigned stride;
    TM_CHECK(!gh_effect_create_esp_trail_packet_view(owner,slot,v.serial,k,&packet,&size,&stride)&&
      stride==0x60&&size==0xf0+25*0x60&&word(packet+0xb8)==1&&word(packet+0xe8)==1);
   }
   unsigned second=(word(v.record.bytes)==0x1e1e8010u);
   float edge=(index<=0x3a&&second)?0.8f:0.9f;
   /* The emitter rotates the local X offset before part 29 translates it. */
   const float x=a[0]-b[0],y=a[1]-b[1],z=a[2]-b[2];
   TM_CHECK(fabsf(x*x+y*y+z*z-edge*edge)<0.0001f);
   if(a[0]==8&&a[4]==7&&fabsf(b[0]-b[4]-1.0f)<0.0001f)moved|=1u<<second;
   seen|=1u<<second;++alive;
  }
  if(seen==3)tf_put(part+0xb0,0x41000000);
  if(step>=64&&!alive)break;
 }
 TM_CHECK(seen==3&&moved==3&&!alive);
 memcpy(part+0x80,saved,64);tf_put((uint8_t*)e->b.work+0x574,old_speed);
 printf("PASS street 58:%02X part29 paired 25-sample trails, double buffers, both edges, movement and expiry\n",index);
}
static uint32_t transform_expected_power(const uint8_t *p, uint32_t base)
{
  const unsigned quarters = word(p + 0x564) == 0x221 ? 5u : word(p + 0x564) == 0x222 ? 6u : 4u;
  return base * quarters / 4u;
}

static void transform_attack_component(gh_enemy_entry *e,gh_actor_motion *motion,
 gh_enemy_devil_finish *finish,const gh_enemy_actor_bindings *b,const gh_effect_create_bindings *effects)
{
 gh_effect_create_bindings active_effects=*effects;
 active_effects.storage.actor_match=gh_effect_create_actor_match;
 active_effects.storage.context=active_effects.storage.effects;effects=&active_effects;
 uint8_t *a=e->object.view.bytes,saved[GH_EM202_BYTES];memcpy(saved,a,sizeof(saved));
 const gh_game_mt random=e->b.init->random;const gh_core_save_view saved_save=e->b.save;
 const int16_t room=e->b.work->room;
 const uint8_t grab_count=e->b.init->enemies[0x53c],second_count=e->b.init->enemies[0x53d];e->b.init->enemies[0x53c]=1;
 uint8_t save[0x20]={0};e->b.save=(gh_core_save_view){save,sizeof(save)};
 _Alignas(16) uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};tf_put(player_bytes+0x548,0x00640064);
 gh_title_player_view player={.bytes=player_bytes,.size=sizeof(player_bytes),.alias_f0=player_bytes+0xf0};
 memcpy(player.alias_f0,e->object.view.alias_f0,16);
 const gh_enemy_move_actor runtime={e,b,&finish->nodes,&finish->hitareas,motion,&finish->timers};
 const gh_actor_motion_bindings previous=motion->b;
 const gh_actor_motion saved_motion=*motion;
 original_motion_release_fixture release={effects,&e->object.view,0,0,0};
 transform_attack_sound_probe sound={.entry=e};
 motion->b.effect=original_motion_release;motion->b.context=&release;
 motion->b.sound=transform_attack_sound;motion->b.sound_context=&sound;
 gh_game_pl_camera camera={0};gh_game_camera *saved_camera=e->b.init->active_camera;
 TM_CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&e->b.init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 e->b.init->active_camera=camera.identity;
 float eye[4];memcpy(eye,e->object.view.alias_f0,16);eye[1]+=4;eye[3]=1;
 float target[4];memcpy(target,eye,16);target[2]+=3;
 memcpy(camera.fields+0x210,eye,16);memcpy(camera.fields+0x200,target,16);
 gh_object_opacity_environment opacity={e->b.init,&camera,&player,1};
 const uint32_t root_flags=word((uint8_t*)e->b.work+0x5e4);
 tf_put((uint8_t*)e->b.work+0x5e4,root_flags&~0x20000000u);
 const int street=e->request.dependency_kind==0x221;
 transform_chase_component(&runtime,&player,effects,&opacity);
 unsigned truncated=0,contact_variants=0;
 unsigned frames=0,pauses=0,mirror_frames[2]={0},mirror_pauses[2]={0};
 static const int16_t rooms[]={0x100,0x102,0x104};
 for(unsigned mirror=0;mirror<2;++mirror)for(unsigned rr=0;rr<(street?2u:3u);++rr)for(unsigned high=0;high<2;++high)for(unsigned far=0;far<2;++far){
  memcpy(a,saved,sizeof(saved));e->b.work->room=street?0x101:rooms[rr];
  const uint16_t score=high?5000:0;memcpy(save+0x1c,&score,2);
  tf_put(a+0x2f4,0x1500);a[0x17c3]=(uint8_t)mirror;
  tf_put(a+0x618,far?0x40833333u:0x40800000u); /* 4.1 and inclusive4.0 */
  tf_put(a+0x16c0,0);tf_put(a+0x1734,0);tf_put(a+0x738,0);
  tf_put(a+0x16ec,street&&mirror?300:0);tf_put(a+0x760,0);tf_put(a+0x768,0);tf_put(a+0x5a8,0x3f800000);
  e->b.init->random=random;unsigned count=0;
  gh_game_mt expected=random;
  if(street){
   a[0x17c3]=(uint8_t)!mirror;
   tf_put(a+0x16d0,(word(a+0x16d0)&~0x10000000u)|(mirror<<28));
   uint32_t draw;
   for(unsigned seed=1;;seed++){
    TM_CHECK(seed<=128);
    gh_game_mt_seed_0030f2b0(&e->b.init->random,seed);expected=e->b.init->random;
    TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    if((draw&1u)==rr)break;
   }
   /* Starting +16EC also emits the 58:07 and 58:0F timer effects. */
   if(mirror)for(unsigned i=0;i<2;++i)TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   /* 39/3A carry four particle rows without a fixed seed. */
   if(!far&&rr)for(unsigned i=0;i<4;++i)TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  }
  if(!street&&!rr&&!high&&!far){
   const gh_object_view resource=e->resource;const gh_enemy_devil_entry *owner=e->transform_owner;
   const gh_actor_motion bound=*motion;uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));
   for(unsigned bad=0;bad<8;++bad){
    e->resource=resource;e->transform_owner=owner;*motion=bound;memcpy(a,before,sizeof(before));
    if(bad==0)e->resource.source.generation++;
    if(bad==1)e->transform_owner=NULL;
    if(bad==2)motion->b.borrowed_resource_handle=1;
    if(bad==3)motion->b.model->motion_owner=NULL;
    if(bad==4)a[0x2f7]=1;
    if(bad==5)a[0x2f6]=2;
    if(bad==6)tf_put(a+0x6ec,1);
    if(bad==7)e->resource.file_extent=0;
    uint8_t refused[GH_EM202_BYTES];memcpy(refused,a,sizeof(refused));const gh_actor_motion rejected=*motion;
    gh_enemy202_move move={.stage=10,.pending_ai_pc=0x21a538,.impact_bindings=*effects,
     .player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
    TM_CHECK(gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
     !memcmp(refused,a,sizeof(refused))&&!memcmp(&rejected,motion,sizeof(rejected))&&
     !memcmp(&random,&e->b.init->random,sizeof(random)));
    bound.b.model->motion_owner=motion;
   }
   e->resource=resource;e->transform_owner=owner;*motion=bound;memcpy(a,before,sizeof(before));
  }
  do{
   gh_enemy202_move move={.stage=10,.pending_ai_pc=0x21a538,.impact_bindings=*effects,
    .player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
   TM_CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
   if(!street&&!truncated)player.size=0x15f7;
   gh_actor_motion_status status=gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
   if(status==GH_ACTOR_MOTION_CALLEE&&move.frontier==0x2cba48){
    const uint32_t sample=word(a+0x430),tracking=word(a+0x5f0);const gh_game_mt paused=e->b.init->random;
    status=gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
    /* The pending frame finishes after its sound returns; its tracking
     * prefix must not execute again. Finishing may advance sample/FX. */
    TM_CHECK(word(a+0x5f0)==tracking);
    (void)sample;(void)paused;
    ++pauses;++mirror_pauses[mirror];
   }
   if(status==GH_ACTOR_MOTION_BOUNDS&&move.frontier==0x12c530){
    const uint32_t sample=word(a+0x430);const gh_game_mt held=e->b.init->random;
    TM_CHECK(!truncated&&gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)==GH_ACTOR_MOTION_BOUNDS&&
     move.frontier==0x12c530&&word(a+0x430)==sample&&!memcmp(&held,&e->b.init->random,sizeof(held)));
    truncated=1;player.size=sizeof(player_bytes);
    status=gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
   }
   if(status)fprintf(stderr,"TRANSFORM_ATTACK room%X high%u far%u frame%u status%u pc%08X stage%u state%08X sample%08X\n",e->b.work->room,high,far,count,status,move.frontier,move.substate67_stage,word(a+0x2f4),word(a+0x430));
   TM_CHECK(!status&&move.original_returned&&!move.enemy);
   const size_t row=street?(far?(rr?0x1c28:0x1cc4):(rr?0x1cb8:0x1c30)):(far?0x1c44:0x1c30);
   const size_t seq=row+(high&&row!=0x1c28&&row!=0x1c44?8:4);
   TM_CHECK(motion->motion.offset==word(e->resource.bytes+row)&&motion->sequence_offset==word(e->resource.bytes+seq)&&
    motion->original_call.complete&&motion->original_call.release_previous&&motion->original_call.blend_frames==10&&
    !motion->original_call.start_frame_bits&&motion->original_call.flags==2u*mirror&&motion->flags==2u*mirror);
   if(street&&(death_half(a+0x3ac)&3u)){
    /* The published box carries the 260B30 increase. The two attack
     * parameters still contain the original base power. */
    const uint8_t *give=finish->hitareas.units[4].bytes;
    /* 260B30 adds the bonus to 50 before multiplying by +76C.
     * Truncate the resulting positive power once. */
    const uint32_t base = mirror ? 75u : 50u;
    TM_CHECK(word(give + 0x4c) == transform_expected_power(a, base) && word(give + 0x44) == 0x003e00f0u &&
             !word(give + 0x40) && word(a + 0x1874) == 50 && word(a + 0x1888) == 50);
    contact_variants|=1u<<(mirror*8+rr*4+high*2+far);
   }
   if(street&&!count){
    unsigned index;
    TM_CHECK(gh_actor_motion_street_melee(motion,&index)&&index==
      (far?(rr?0u:0xa1u+high):(rr?0x39u+high:0xaeu+high)));
    for(unsigned k=0;k<2;k++){
     const uint8_t *record=a+0x1870+k*0x14;
     TM_CHECK(!word(record)&&word(record+4)==50&&word(record+8)==0x3e&&
       !word(record+12)&&(word(record+16)&0xffff)==0xf0);
    }
    motion->original_call.candidate_offset++;
    TM_CHECK(!gh_actor_motion_street_melee(motion,&index));
    motion->original_call.candidate_offset--;
   }
   if(!street&&!count)TM_CHECK(word(a+0x1870)==(far?13u:0u)&&word(a+0x1874)==40&&word(a+0x1878)==0x3e);
   if(!street&&!rr&&!high&&!far&&!count){
    const gh_actor_motion bound=*motion;uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));
    /* The constructor independently authenticates C1, even in room100;
     * an admitted actor/model alone must not allocate its attack effects. */
    a[0x2f6]=0;motion->original_call.release_previous=0;
    uint8_t bitmap[32];memcpy(bitmap,effects->storage.emitters+0x26000,32);
    gh_effect_create_call effect={0};const gh_effect_create_request request={
     .bank=0x58,.index=0x4c,.actor=&e->object.view,.mode=0,.selector=-1};
    TM_CHECK(!gh_effect_create_actor_sequence_0014fb48(&effect,&request,0x3f800000u)&&
     gh_game_effect_create_00306528(&effect,effects)==GH_EFFECT_UNSUPPORTED&&effect.frontier==0x3066d0&&
     !memcmp(bitmap,effects->storage.emitters+0x26000,32)&&!memcmp(&random,&e->b.init->random,sizeof(random)));
    *motion=bound;memcpy(a,before,sizeof(before));
    for(unsigned bad=0;bad<7;++bad){
     *motion=bound;
     if(bad==0)motion->original_call.release_previous=0;
     if(bad==1)motion->original_call.start_frame_bits=0x40000000u;
     if(bad==2)motion->original_call.blend_frames=3;
     if(bad==3)motion->original_call.candidate_offset++;
     if(bad==4)motion->sequence_offset++;
     if(bad==5)motion->original_call.flags^=2u;
     if(bad==6)motion->flags^=2u;
     const gh_actor_motion refused=*motion;
     gh_enemy202_move bad_move={.stage=10,.pending_ai_pc=0x21a538,.impact_bindings=*effects,
      .player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
     TM_CHECK(gh_enemy_devil_move_00208be0(&bad_move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
      !memcmp(before,a,sizeof(before))&&!memcmp(&refused,motion,sizeof(refused))&&
      !memcmp(&random,&e->b.init->random,sizeof(random)));
    }
    *motion=bound;
    /* Let a real next frame reach the absent-camera boundary, then resume
     * its completed sample/root prefix with the genuine active camera. */
    gh_enemy202_move paused={.stage=10,.pending_ai_pc=0x21a538,.impact_bindings=*effects,
     .player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
    TM_CHECK(gh_enemy_devil_move_00208be0(&paused,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
     paused.frontier==0x26ef60&&paused.substate67_stage==8&&paused.wait_resource.owner);
    const gh_actor_motion pending=*motion;memcpy(before,a,sizeof(before));
    const gh_object_source_witness witness=paused.wait_resource;paused.wait_resource.generation++;
    for(unsigned retry=0;retry<2;++retry)TM_CHECK(gh_enemy_devil_move_00208be0(&paused,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
     !memcmp(before,a,sizeof(before))&&!memcmp(&pending,motion,sizeof(pending))&&!memcmp(&random,&e->b.init->random,sizeof(random)));
    paused.wait_resource=witness;TM_CHECK(!gh_enemy202_move_bind_opacity(&paused,&opacity));
    const uint32_t sample=word(a+0x430),tracking=word(a+0x5f0);
    TM_CHECK(!gh_enemy_devil_move_00208be0(&paused,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&paused.original_returned&&
     word(a+0x430)==sample&&word(a+0x5f0)==tracking&&!memcmp(&random,&e->b.init->random,sizeof(random)));
    ++frames;++mirror_frames[mirror];
   }
   ++count;++frames;++mirror_frames[mirror];
  }while(a[0x2f5]==0x15&&count<200);
  const uint32_t next=high?0x01001200u:0;
  if(word(a+0x2f4)!=next)fprintf(stderr,"ATTACK_NEXT %X/%X heat10%u\n",word(a+0x2f4),next,e->b.init->heat[0x10]);
  TM_CHECK((street||truncated)&&count>1&&count<200&&word(a+0x2f4)==next&&!sound.pending);
  if(memcmp(&expected,&e->b.init->random,sizeof(expected)))fprintf(stderr,"ATTACK_MT room%X high%u far%u index%u/%u base%u\n",e->b.work->room,high,far,e->b.init->random.index,expected.index,random.index);
  TM_CHECK(!memcmp(&expected,&e->b.init->random,sizeof(expected)));
  if(street&&!far&&!mirror)street_attack_trails(e,effects,rr?0x39+high:0xaeu+high);
  gh_actor_motion_call end={0};gh_actor_motion_status release_status=gh_actor_motion_call_open_release_002a84a8(&end,motion,original_motion_release,&release);
  if(!release_status)release_status=gh_actor_motion_call_release_step_002a84a8(&end);
  if(release_status)fprintf(stderr,"ATTACK_RELEASE room%X high%u far%u status%u pc%08X kind%X mode%X\n",e->b.work->room,high,far,release_status,end.frontier,death_half(a+0x570),word(a+0x574));
  TM_CHECK(!release_status);
 }
 {
  if(street)TM_CHECK(contact_variants==0xffff);
  TM_CHECK(mirror_frames[0]&&mirror_frames[0]==mirror_frames[1]&&mirror_pauses[0]==mirror_pauses[1]);
  TM_CHECK(sound.completed&&sound.calls==2*sound.completed&&pauses==sound.completed);
  printf("PASS registered %s close4/far4.1 levels1/5 mirrors0/1: %u complete native frames, %u SEQ sound retry contracts, real effects/Give/bodyfinish, no wrapper\n",
    street?"own221 R101 four melee clips":"own220 attack rooms100/102/104",frames,pauses);
 }
 /* Follow selector 16 on the same registered actor, including the
  * transition between the three authored effect groups. */
 const unsigned routes=street?2u:!e->request.flags?10u:8u;
 for(unsigned route=0;route<routes;route++){
  const int recoil=route==2||route==3,deflect=route>=8,guard=route>=4&&!deflect;
  const unsigned mirror=route&1u;
  memcpy(a,saved,sizeof(saved));e->b.work->room=street?0x101:deflect||(!e->request.flags&&route<2)?0x102:0x105;
  tf_put(save+0x1c,street?5000:1000);tf_put(a+0x6ec,0);tf_put(a+0x570,0xffff);a[0x17c3]=(uint8_t)mirror;
  tf_put(a+0x2f4,0);tf_put(a+0x5a8,0x3f800000);tf_put(a+0x618,0x40000000);tf_put(a+0x17cc,0);
  gh_actor_motion_call previous_call={0};
  if(deflect)tf_put(a+0x2f4,0x6f00);
  const unsigned prior_row=deflect?0x1d60:guard?(route<6?0x1d50:0x1d58):recoil?0x1d08:0x1bc0;
  if(guard)tf_put(a+0x2f4,route<6?0x6900:0x26900);
  if(recoil)tf_put(a+0x2f4,0x101);
  TM_CHECK(!gh_actor_motion_call_open_parameters_002a8578(&previous_call,motion,&motion->b,
   word(e->resource.bytes+prior_row),word(e->resource.bytes+prior_row+4),0,deflect?1:recoil?2:prior_row==0x1d50?3:10,mirror*2,1)&&
   !gh_actor_motion_call_step_002a8578(&previous_call)&&previous_call.complete);
  if(recoil||guard||deflect){
   motion->sequence_time=deflect?10.f:guard?3.f:mirror?45.f:20.f;
   memcpy(a+0x41c,&motion->sequence_time,4);memcpy(a+0x430,&(float){motion->sequence_time+1.f},4);
   tf_put(a+0x3ac,deflect||(recoil&&mirror)?0x10:0);tf_put(a+0x2f4,0x1600);
   gh_enemy202_move bad={.stage=10,.pending_ai_pc=0x21fd50,.impact_bindings=*effects,
     .player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
   TM_CHECK(!gh_enemy202_move_bind_opacity(&bad,&opacity));
   gh_game_mt unchanged=e->b.init->random;motion->original_call.candidate_offset++;
   TM_CHECK(gh_enemy_devil_move_00208be0(&bad,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
     bad.frontier==0x21fd50&&!bad.substate67_stage&&word(a+0x2f4)==0x1600&&
     !memcmp(&unchanged,&e->b.init->random,sizeof(unchanged)));
   motion->original_call.candidate_offset--;
   if(deflect){
    tf_put(a+0x3ac,0);
    gh_enemy202_move early={.stage=10,.pending_ai_pc=0x21fd50,.impact_bindings=*effects,
      .player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
    TM_CHECK(!gh_enemy202_move_bind_opacity(&early,&opacity));
    TM_CHECK(gh_enemy_devil_move_00208be0(&early,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
      early.frontier==0x21fd50&&!early.substate67_stage&&!memcmp(&unchanged,&e->b.init->random,sizeof(unchanged)));
    tf_put(a+0x3ac,0x10);
   }
  }
  tf_put(a+0x2f4,0x1600);e->b.init->enemies[0x53c]=e->b.init->enemies[0x53d]=0;
  e->b.init->random=random;
  if(street){
   for(unsigned bad=0;bad<3;bad++){
    gh_enemy202_move denied={.stage=10,.pending_ai_pc=0x21fd50,.impact_bindings=*effects,
     .player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
    if(!bad)tf_put(a+0x1644,0);
    if(bad==1)motion->original_call.candidate_offset++;
    if(bad==2)e->resource.source.generation++;
    TM_CHECK(gh_enemy_devil_move_00208be0(&denied,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
      !denied.substate67_stage&&word(a+0x2f4)==0x1600&&!memcmp(&e->b.init->random,&random,sizeof(random)));
    if(!bad)tf_put(a+0x1644,e->request.flags);
    if(bad==1)motion->original_call.candidate_offset--;
    if(bad==2)e->resource.source.generation--;
   }
  }
  unsigned stages=0,transitions=0,swings=0;
  for(unsigned tick=0;tick<300&&(word(a+0x2f4)&0xffffu)==0x1600;tick++){
   gh_enemy202_move combo={.stage=10,.pending_ai_pc=0x21fd50,.impact_bindings=*effects,
    .player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
   TM_CHECK(!gh_enemy202_move_bind_opacity(&combo,&opacity));
   /* Phase 4 chooses one or two passes of 1C90. Capture the draw
    * before binding and check it again after any paused audio cues. */
   const int choose=street&&a[0x2f6]==4;
   gh_game_mt selected;uint32_t draw;
   if(choose){
    selected=e->b.init->random;
    TM_CHECK(!swings&&!gh_game_mt_next_0030f348(&selected,&draw));
    swings=1u+(draw&1u);
   }
   gh_actor_motion_status rc=gh_enemy_devil_move_00208be0(&combo,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
   /* The finisher may publish two distinct cues on one sample. */
   for(unsigned retry=0;rc==GH_ACTOR_MOTION_CALLEE&&combo.frontier==0x2cba48;retry++){
    const unsigned completed=sound.completed;
    const uint32_t tracking=word(a+0x5f0);
    TM_CHECK(retry<4&&sound.pending);
    rc=gh_enemy_devil_move_00208be0(&combo,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
    TM_CHECK(sound.completed==completed+1&&word(a+0x5f0)==tracking);
   }
   if(rc)fprintf(stderr,"combo FX mirror%u tick%u pc%X stage%u state%X rc%u\n",mirror,tick,combo.frontier,combo.substate67_stage,word(a+0x2f4),rc);
   TM_CHECK(!rc&&combo.original_returned&&motion->original_call.complete);
   if(choose)TM_CHECK(a[0x2f6]==5&&death_half(a+0x568)==swings&&
     !memcmp(&selected,&e->b.init->random,sizeof(selected)));
   if(street&&(a[0x2f6]==4||a[0x2f6]==6)){
    /* The phase is changed before the last 260B30 call. Only the
     * first transition keeps the light Give active on this sample. */
    const int first=a[0x2f6]==4;
    const size_t row=first?0x1c7c:0x1c90;
    TM_CHECK(motion->motion.offset==word(e->resource.bytes+row)&&
      motion->sequence_offset==word(e->resource.bytes+row+8)&&
      tick==(first?19u:20u+12u*swings)&&
      word((const uint8_t*)&motion->sequence_time)==(first?0x41e3fffeu:swings==2?0x418ffff8u:0x418ffffcu)&&
      (first||(swings&&!death_half(a+0x568)))&&word(a+0x5f4)&&
      (death_half(a+0x3ac)&3u)==(unsigned)first);
    if(first){
     const uint8_t *give=finish->hitareas.units[4].bytes;
     TM_CHECK(word(give+0x4c)==transform_expected_power(a,5)&&!word(give+0x40)&&word(give+0x44)==0x003d00f0u);
    }
    transitions|=first?1u:2u;
   }
   if(a[0x2f6]==3||a[0x2f6]==5||a[0x2f6]==7){
    const unsigned phase=(a[0x2f6]-3)/2;
    const size_t row=0x1c7c+phase*0x14;
    TM_CHECK(motion->motion.offset==word(e->resource.bytes+row)&&
      motion->sequence_offset==word(e->resource.bytes+row+(street?8:4)));
    if(!tick)for(unsigned k=0;k<2;k++){
     const uint8_t *record=a+0x1870+0x14*k;
     TM_CHECK(!word(record)&&word(record+4)==(k?10:5)&&word(record+8)==0x3d+k&&
       word(record+12)==(street?0:UINT32_MAX)&&(word(record+16)&0xffff)==(street?0xf0:0));
    }
    if(!(stages&(1u<<phase))){
     uint8_t bitmap[32];memcpy(bitmap,effects->storage.emitters+0x26000,32);
     gh_effect_create_call fx={0};const gh_effect_create_request request={
      .bank=0x58,.index=(street?0x49:0x35)+phase,.actor=&e->object.view,.mode=0,.selector=-1};
     motion->original_call.candidate_offset++;
     if(street){
      TM_CHECK(gh_effect_create_actor_sequence_0014fb48(&fx,&request,word(a+0x114))==GH_EFFECT_UNSUPPORTED&&
        gh_effect_create_actor_sequence_model_0014fb48(&fx,&request,word(a+0x114),effects->model)==GH_EFFECT_UNSUPPORTED);
     }else{
      TM_CHECK(!gh_effect_create_actor_sequence_0014fb48(&fx,&request,0x3f800000u)&&
        gh_game_effect_create_00306528(&fx,effects)==GH_EFFECT_UNSUPPORTED&&fx.frontier==0x3066d0);
     }
     TM_CHECK(!memcmp(bitmap,effects->storage.emitters+0x26000,32));
     motion->original_call.candidate_offset--;
     if(street){
      tf_put(a+0x1644,e->request.flags^0x03000000u);
      TM_CHECK(gh_effect_create_actor_sequence_model_0014fb48(&fx,&request,word(a+0x114),effects->model)==GH_EFFECT_UNSUPPORTED&&
        !memcmp(bitmap,effects->storage.emitters+0x26000,32));
      tf_put(a+0x1644,e->request.flags);
     }
    }
    stages|=1u<<phase;
   }
  }
  TM_CHECK(stages==7&&word(a+0x2f4)==0x1001200u&&!sound.pending);
  if(street)TM_CHECK(transitions==3);
  gh_actor_motion_call done={0};
  TM_CHECK(!gh_actor_motion_call_open_release_002a84a8(&done,motion,original_motion_release,&release)&&
     !gh_actor_motion_call_release_step_002a84a8(&done));
 }
 if(street){
  TM_CHECK(sound.completed&&sound.calls==2*sound.completed);
  puts("PASS R101 alternate 221 rank-five combo, mirrored clips, both F0 attack records and SEQ retries");
 }
 /* All attack-owned effects have been released through the real service.
  * Restore the isolated fixture's genuine initial binding and actor image. */
 *motion=saved_motion;motion->b=previous;e->b.init->active_camera=saved_camera;tf_put((uint8_t*)e->b.work+0x5e4,root_flags);
 memcpy(a,saved,sizeof(saved));e->b.work->room=room;e->b.save=saved_save;e->b.init->random=random;
 e->b.init->enemies[0x53c]=grab_count;e->b.init->enemies[0x53d]=second_count;
}
