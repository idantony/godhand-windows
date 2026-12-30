/* CORE7C consumer contract only; real PCM is covered by default-counter tests. */
static gh_actor_motion_status transform_normal_counter_cue(void *context,
 const gh_motion_sound_request *r,uint32_t *handle,uint32_t *pc)
{
 gh_enemy_entry *e=context;
 TM_CHECK(r->model==&e->initialize.model.model&&r->actor==&e->object.view&&
  !r->bank&&r->program==0x7c&&!r->part&&!r->other_actor&&!r->argument7&&!r->argument8);
 *handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
}
/* Genuine registered factory/model, body shape and PL00 Give/Take ledger. */
static void transform_normal_combo_packet(gh_enemy_entry *e,gh_enemy_devil_finish *finish,
 const gh_enemy_actor_bindings *b,unsigned base_power,unsigned program,gh_actor_motion *motion)
{
 gh_game_init_state *init=e->b.init,*saved_init=malloc(sizeof(*init));TM_CHECK(saved_init);*saved_init=*init;
 uint8_t *a=e->object.view.bytes,saved[GH_EM202_BYTES];memcpy(saved,a,sizeof(saved));
 const gh_object_view resource=e->resource;const gh_core_save_view old_save=e->b.save;
 uint8_t save[GH_CORE_SAVE_BYTES]={0};e->b.save=(gh_core_save_view){save,sizeof(save)};
 gh_hitarea_object *body=&finish->hitareas.units[0];uint8_t body_saved[0x70];TM_CHECK(body->size<=sizeof(body_saved));memcpy(body_saved,body->bytes,body->size);
 _Alignas(16) uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_game_title_player player={0};
 TM_CHECK(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player.view));
 /* Component continuation after PL00 Init's original type publication. */
 memcpy(player_bytes+0x2fe,&(uint16_t){0x100},2);
 tf_put(player_bytes+0x548,0x00640064);tf_put(player_bytes+0x2f4,0x00010b00);tf_put(player_bytes+0x15f4,0x500);
 memcpy(player.view.alias_f0,e->object.view.alias_f0,16);
 const uint8_t *record,*center;gh_collision_pair_shape shape;uint32_t pc=0;
 TM_CHECK(!gh_hitarea_node_at(body,0,&record,&shape)&&!gh_collision_pair_shape_position(&shape,&center));
 float matrix[16];memcpy(matrix,b->shapes.math->identity,64);memcpy(matrix+12,center,12);
 gh_hitarea_object give={0};int present,index;const uint32_t zero[3]={0};
 TM_CHECK(!gh_hitarea_object_create_001fe0e8(init,&player.view,0,&give,&present,&pc)&&present&&
   !gh_hitarea_object_set_excluded_actor(&give,&player.view)&&
   !gh_hitarea_add_sphere_001fdaf0(&give,&b->shapes,(const uint8_t*)matrix,zero,0x3f000000,&index,&pc));
 tf_put(give.bytes+0x40,0);tf_put(give.bytes+0x44,0x00070000u|program);tf_put(give.bytes+0x4c,base_power);
 tf_put(a+0x54c,0);
 tf_put(a+0x250,word(a+0x250)&~0x8000u);tf_put(player_bytes+0x250,word(player_bytes+0x250)&~0x8000u);
 uint32_t pause[2];TM_CHECK(!gh_hitarea_pause_words_from_elf(e->b.boot_elf,e->b.boot_elf_bytes,pause));
 gh_hitarea_frame ledger={0};const gh_hitarea_frame_bindings lb={b->actors,e->b.boot_elf,e->b.boot_elf_bytes,&player.view,pause};
 TM_CHECK(!gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
   !gh_hitarea_frame_resume_bound_001fdfd8(init,e->b.work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&pc));
 const gh_title_player_view *source=NULL;
 TM_CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player.view&&
   (word(body->bytes+0x44)&0xffffu)==program&&body->bytes[0x46]==7&&word(body->bytes+0x4c)==base_power&&word(body->bytes+0x60)==3);
 uint8_t packet[0x70];memcpy(packet,body->bytes,body->size);
 const size_t threshold_offset=0x3bf160-0xff000;TM_CHECK(e->b.boot_elf_bytes>=threshold_offset+20);
 transform_standing_lethal_checks(e,finish,&player.view,base_power,1,save,(const uint8_t*)e->b.boot_elf+threshold_offset);
 /* Each packet above is published by the real collision ledger, never fabricated. */
 const gh_actor_motion saved_motion=*motion;
 for(unsigned previous=0;previous<8;++previous)for(unsigned selector=0;selector<3;++selector)
 for(unsigned vector=0;vector<7;++vector){
  /* Reuse the three real ledgers for both wait/exit pairs. The existing
   * selector matrix below includes a paused wall probe and counter retries. */
  if(previous>=2&&selector)continue;
  memcpy(a,saved,sizeof(saved));memcpy(body->bytes,packet,body->size);memset(save,0,sizeof(save));
  tf_put(a+0x548,0x014a014a);tf_put(a+0x54c,0);tf_put(a+0x770,0);tf_put(a+0x1740,0);tf_put(a+0x1734,0);tf_put(a+0x17cc,0);
  tf_put(a+0x16d0,0x04200102);tf_put(a+0x16d4,0x08100000);tf_put(a+0x2f4,previous?0x00010101:0x00010001);
  memset(a+0x3ac,0,2);memset(a+0x17ca,0,2);a[0x17bc]=(uint8_t)selector;a[0x17ba]=0;
  a[0x17bb]=(uint8_t)(vector!=0);a[0x17bf]=(uint8_t)(vector>=5?100:0);a[0x17c1]=0;
  tf_put(a+0x760,(vector==1||vector==6)?0x40000000:0);tf_put(a+0x5a8,0x3f800000);
  tf_put(player_bytes+0x2f4,0x00010b00);tf_put(player_bytes+0x5fc,0);tf_put(player_bytes+0x15f4,0x500);
  tf_put(init->heat,0);tf_put(init->heat+4,0x42a00000);tf_put(init->heat+8,0);tf_put(init->heat+12,0x42f00000);init->heat[0x10]=0;
  if(previous>=2){
   const unsigned step=(previous-2)%3+1,side=previous>=5;
   const size_t row=(step==3?0x1d40:0x1ce8)+8*side;
   tf_put(a+0x2f4,step==3?0x00020e01:0x0e01);tf_put(a+0x17b4,80);
   a[0x17c3]=(uint8_t)side;memcpy(a+0x3ac,&(uint16_t){side?0:0x200},2);
   gh_actor_motion_call bind={0};
   TM_CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,motion,&motion->b,
    word(resource.bytes+row),word(resource.bytes+row+4),0,3,side?2:0,1)&&
    !gh_actor_motion_call_step_002a8578(&bind));
   a[0x2f6]=(uint8_t)step;memset(a+0x3ac,0,2);
   TM_CHECK(gh_actor_motion_bound_transform_wait(motion));
   if(!vector){
    const gh_actor_motion bound=*motion;const gh_game_mt initial=init->random;
    /* 20B524 replaces the live state. Only the issued call continues
     * to describe the exact outgoing pair and mirror. */
    const uint32_t action = word(a + 0x2f4);
    tf_put(a + 0x2f4, 0x0701);
    a[0x17c3] ^= 1;
    TM_CHECK(!gh_actor_motion_bound_transform_wait(motion) &&
             gh_actor_motion_interrupted_transform_wait(motion));
    tf_put(a + 0x2f4, action);
    a[0x17c3] = (uint8_t)side;
    for (unsigned bad = 0; bad < 9; ++bad) {
      if (bad == 0)
        a[0x2f6] = step == 3 ? 1 : 3;
      if (bad == 1)
        a[0x2f7] = 1;
      if (bad == 2)
        a[0x2f6] = 0;
      if (bad == 3)
        motion->original_call.release_previous = 0;
      if (bad == 4)
        motion->original_call.candidate_offset++;
      if (bad == 5)
        motion->b.borrowed_resource_handle = 1;
      if (bad == 6)
        a[0x17c3] ^= 1;
      if (bad == 7)
        motion->original_call.flags ^= 2;
      if (bad == 8)
        e->resource.source.generation++;
      TM_CHECK(gh_actor_motion_interrupted_transform_wait(motion) == (bad < 3 || bad == 6));
      gh_enemy202_hit_call denied = {0};
      uint8_t before[GH_EM202_BYTES];
      memcpy(before, a, sizeof(before));
      TM_CHECK(
          !gh_actor_motion_bound_transform_wait(motion) &&
          gh_enemy_devil_hit_0020a178(&denied, e, &finish->hitareas, b->actors, &player.view, 1, &pc) &&
          !denied.phase && !memcmp(a, before, sizeof(before)) &&
          !memcmp(&initial, &init->random, sizeof(initial)));
      *motion = bound;
      e->resource = resource;
      a[0x2f6] = (uint8_t)step;
      a[0x2f7] = 0;
      a[0x17c3] = (uint8_t)side;
    }
   }
  }
  /* The CD00 zero-rate vector applies at Take, after the positive-rate bind. */
  if(vector==2)tf_put(a+0x5a8,0);
  /* Seed search is bounded, and checks the ordered original draws rather than
   * relying on a particular host MT index. CD00 draws only facing/rate eligible. */
  gh_game_mt expected={0};uint32_t draw=0;int counter=0,found=0;
  for(unsigned seed=0;seed<1024;++seed){
   gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
   if(selector==1)TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   counter=0;
   if(vector!=2){TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));counter=(draw&7u)==3;}
   if(counter!=(vector==4))continue;
   if(!counter&&a[0x17bb]){
    TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    if(vector>=5){TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));if(draw&3u)continue;}
   }
   found=1;break;
  }
  TM_CHECK(found);
  gh_game_mt original=init->random;
  uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));
  if(!previous&&!selector&&!vector){
   for(unsigned bad=0;bad<5;++bad){
    memcpy(a,before,sizeof(before));memcpy(body->bytes,packet,body->size);e->resource=resource;
    if(bad==0)tf_put(body->bytes+0x4c,program==10?4:6);
    if(bad==1)tf_put(body->bytes+0x44,program==10?0x00070064:0x0007000a);
    if(bad==2)tf_put(body->bytes+0x60,1);
    if(bad==3)e->resource.source.generation++;
    if(bad==4)a[0x17ba]=3;
    uint8_t denied_actor[GH_EM202_BYTES];memcpy(denied_actor,a,sizeof(denied_actor));gh_enemy202_hit_call denied={0};
    TM_CHECK(gh_enemy_devil_hit_0020a178(&denied,e,&finish->hitareas,NULL,&player.view,1,&pc)&&
     !denied.phase&&!memcmp(a,denied_actor,sizeof(denied_actor))&&!memcmp(&original,&init->random,sizeof(original)));
   }
   memcpy(a,before,sizeof(before));memcpy(body->bytes,packet,body->size);e->resource=resource;
  }
  TM_CHECK(e->initialize.model.model.motion_owner==motion&&motion&&motion->b.model==&e->initialize.model.model&&motion->b.resource==e->resource.bytes&&motion->b.work==e->b.work);
  const gh_motion_sound_consumer old_sound=motion->b.sound;void *old_context=motion->b.sound_context;
  if(vector==5)motion->b.sound=NULL;
  gh_enemy202_hit_call call={0};
  if(vector==5)TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw)); /* own220 timer */
  const uint32_t timer_draw=draw;
  gh_actor_motion_status status=gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,NULL,&player.view,1,&pc);
  fprintf(stderr,"TRANSFORM_NORMAL power%u program%u previous%u selector%u vector%u status%u pc%08X phase%u state%08X hp%u MT%u/%u\n",
   base_power,program,previous,selector,vector,status,pc,call.phase,word(a+0x2f4),death_half(a+0x54a),init->random.index,expected.index);
  TM_CHECK(!memcmp(&expected,&init->random,sizeof(expected))&&word(a+0x17b4)==base_power);
  if(counter){
   TM_CHECK(!status&&call.phase==5&&!call.reacted&&word(a+0x2f4)==0x01001200&&death_half(a+0x54a)==330);
  }else if(vector==5){
   TM_CHECK(status&&pc==0x2cba48&&call.phase==15&&call.counter.phase==1&&!call.reacted&&
    death_half(a+0x54a)==330&&a[0x17bf]==100&&word(a+0x2f4)==0x01006900);
   fenv_t env;TM_CHECK(!feholdexcept(&env)&&!fesetround(FE_TOWARDZERO));
   const uint32_t unit_bits=gh_frame_unit_bits_0030f518_word(timer_draw);float unit;memcpy(&unit,&unit_bits,4);
   volatile float delta=unit*4.0f;volatile float duration=10.0f+delta;
   uint32_t timer_bits;memcpy(&timer_bits,(const void*)&duration,4);TM_CHECK(!fesetenv(&env)&&word(a+0x173c)==timer_bits);
   uint8_t paused[GH_EM202_BYTES];memcpy(paused,a,sizeof(paused));
   TM_CHECK(gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,b->actors,&player.view,1,&pc)&&
    pc==0x2cba48&&!memcmp(paused,a,sizeof(paused))&&!memcmp(&expected,&init->random,sizeof(expected)));
   const uint8_t *motion_resource=motion->b.resource;motion->b.resource=NULL;
   TM_CHECK(gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,b->actors,&player.view,1,&pc)&&
    !memcmp(paused,a,sizeof(paused))&&!memcmp(&expected,&init->random,sizeof(expected)));motion->b.resource=motion_resource;
   const gh_object_source_witness witness=e->resource.source;e->resource.source.generation++;
   TM_CHECK(gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,b->actors,&player.view,1,&pc)&&
    !memcmp(paused,a,sizeof(paused))&&!memcmp(&expected,&init->random,sizeof(expected)));e->resource.source=witness;
   motion->b.sound=transform_normal_counter_cue;motion->b.sound_context=e;
   TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   TM_CHECK(!gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,b->actors,&player.view,1,&pc)&&
    call.phase==5&&!call.reacted&&call.counter.phase==2&&word(a+0x2f4)==0x01006900&&
    death_half(a+0x54a)==330&&a[0x17bf]==draw%3&&word(a+0x17c4)==UINT32_MAX&&!death_half(a+0x17c8)&&
    !memcmp(&expected,&init->random,sizeof(expected)));
   memcpy(paused,a,sizeof(paused));
   TM_CHECK(!gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,b->actors,&player.view,1,&pc)&&
    !memcmp(paused,a,sizeof(paused))&&!memcmp(&expected,&init->random,sizeof(expected)));
  }else{
   TM_CHECK(!status&&!pc&&call.phase==5&&call.reacted&&word(a+0x2f4)==1&&
    death_half(a+0x54a)==330-base_power&&a[0x17bf]==(vector>=5?100:(vector!=0)));
   uint8_t paused[GH_EM202_BYTES];memcpy(paused,a,sizeof(paused));
   TM_CHECK(!gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,NULL,&player.view,1,&pc)&&
    !memcmp(paused,a,sizeof(paused))&&!memcmp(&expected,&init->random,sizeof(expected)));
   TM_CHECK(!gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,b->actors,&player.view,1,&pc)&&
    call.phase==5&&call.reacted&&word(a+0x2f4)==1&&death_half(a+0x54a)==330-base_power&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  }
  motion->b.sound=old_sound;motion->b.sound_context=old_context;
  if(previous>=2)*motion=saved_motion;
 }
 /* A second contact during the same 69 reaction has a separate timer
  * branch. Use the original collision record even after a skill change. */
 float saved_xyz[3];memcpy(saved_xyz,e->object.view.alias_f0,12);
 for(unsigned rank=1;rank<=2;rank++)
 for(unsigned variant=0;variant<2;++variant)
 for(unsigned selector=0;selector<4;++selector)for(unsigned test=0;test<7;++test){
  memcpy(a,saved,sizeof(saved));memcpy(body->bytes,packet,body->size);memset(save,0,sizeof(save));
  tf_put(a+0x548,0x014a014a);tf_put(a+0x54c,0);tf_put(a+0x770,0);tf_put(a+0x1740,0);tf_put(a+0x1734,0);tf_put(a+0x17cc,0);
  tf_put(a+0x16d0,0x04202502);tf_put(a+0x16d4,0x08100000);tf_put(a+0x2f4,test==6?0x02016900u:0x00016900u|(variant<<24));
  memset(a+0x3ac,0,2);memset(a+0x17ca,0,2);a[0x17bc]=(uint8_t)selector;a[0x17ba]=0;a[0x17bd]=1;
  tf_put(a+0x104,0);tf_put(a+0x760,test==3?0x3fc90fdb:0x3f000000);
  /* Expired variant2 now shares original20B1E8. The unverified positive
   * timer variant2 still refuses before publication. */
  tf_put(a+0x173c,test==2||test==6?0x3f800000:test==1?0:test==5?0x7fc00000:0xbf000000);
  memcpy(e->object.view.alias_f0,(float[]){0,0,0},12);
  memcpy(player.view.alias_f0,(float[]){0,0,test==4?-1:1},12);
  tf_put(player_bytes+0x5fc,0);tf_put(player_bytes+0x5e8,4);
  init->heat[0x10]=0;tf_put(init->heat+4,0);tf_put(init->heat+12,0x42f00000);
  gh_game_mt_seed_0030f2b0(&init->random,3);gh_game_mt expected=init->random;
  uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));
  gh_enemy202_hit_call call={0};const gh_actor_motion_bindings previous=motion->b;motion->b.sound=NULL;
  gh_actor_motion_status status=gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,NULL,&player.view,rank,&pc);
  if(test>=3){
   TM_CHECK(status&&!call.phase&&!memcmp(before,a,sizeof(before))&&!word(init->heat+4));
  }else if(test==2){
   uint32_t draw;
   if(selector==1)TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   TM_CHECK(status&&pc==0x2cba48&&call.phase==15&&call.counter.phase==1&&
      word(a+0x173c)==0x3f800000&&word(a+0x2f4)==0x01006900&&!memcmp(&expected,&init->random,sizeof(expected)));
   motion->b.sound=transform_normal_counter_cue;motion->b.sound_context=e;
   TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&
    !gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,NULL,&player.view,rank,&pc)&&
    !call.reacted&&call.phase==5&&a[0x17bf]==draw%3&&word(a+0x173c)==0x3f800000);
  }else{
   TM_CHECK(!status&&call.phase==5&&call.reacted&&word(a+0x2f4)==0x6f00&&word(a+0x17b4)==base_power);
  }
  TM_CHECK(death_half(a+0x54a)==330&&!memcmp(&expected,&init->random,sizeof(expected)));
  motion->b=previous;
 }
 memcpy(e->object.view.alias_f0,saved_xyz,12);
 TM_CHECK(!gh_hitarea_shapes_abort_object(&give,&pc)&&!gh_hitarea_object_release_empty_001fe278(&give,&pc));
 TM_CHECK(!gh_hitarea_forget_actor_native(init,&player.view));
 memcpy(a,saved,sizeof(saved));memcpy(body->bytes,body_saved,body->size);e->resource=resource;e->b.save=old_save;*init=*saved_init;free(saved_init);
}
static void transform_normal_combo_component(gh_enemy_entry *e,gh_enemy_devil_finish *finish,const gh_enemy_actor_bindings *b,gh_actor_motion *motion)
{
 transform_normal_combo_packet(e,finish,b,3,100,motion);
 transform_normal_combo_packet(e,finish,b,4,100,motion);
 transform_normal_combo_packet(e,finish,b,6,10,motion);
 puts("PASS registered own220 ordinary Give7: real three-packet ledger, chained states, 257E90 wait steps 1..3 both pairs, CD00 dodge and D140 decline/real own220 callee timer and CORE7C retry, exact ordered MT and ray retry");
}
