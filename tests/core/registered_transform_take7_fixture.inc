/* Genuine registered factory/model, body shape and PL00 Give/Take ledger. */
static void transform_punch_packet(gh_enemy_entry *e,gh_enemy_devil_finish *finish,
 const gh_enemy_actor_bindings *b,unsigned base_power,unsigned program,int normal)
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
 tf_put(player_bytes+0x548,0x00640064);tf_put(player_bytes+0x2f4,0x00010b00);tf_put(player_bytes+0x15f4,0x510);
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
 const uint8_t *thresholds=(const uint8_t*)e->b.boot_elf+threshold_offset;
 for(unsigned attack=0;attack<3;++attack)for(unsigned amplified=0;amplified<2;++amplified)
 for(unsigned selector=0;selector<3;++selector){
  if(normal&&!amplified)continue;
  memcpy(a,saved,sizeof(saved));memcpy(body->bytes,packet,body->size);memset(save,0,sizeof(save));
  tf_put(a+0x548,0x014a014a);tf_put(a+0x54c,0);tf_put(a+0x770,0);tf_put(a+0x1740,0);tf_put(a+0x1734,0);tf_put(a+0x17cc,0);
  tf_put(a+0x16d0,0x04200102);tf_put(a+0x16d4,0x08100400);
  tf_put(a+0x2f4,attack==2?0x00010001:attack?0x00016b00:0x00011500);
  tf_put(player_bytes+0x2f4,normal?0x00010600u:attack==2?0x0b00:0x00010b00);
  tf_put(player_bytes+0x5e8,normal?29u:13u);tf_put(player_bytes+0x15f4,normal?0x500u:0x510u);
  tf_put(a+0x5b4,0);tf_put(a+0x5b8,0);
  const uint16_t seq=amplified?0x940:0;memcpy(a+0x3ac,&seq,2);memset(a+0x17ca,0,2);a[0x17bc]=(uint8_t)selector;
  tf_put(init->heat,0x42f00000);tf_put(init->heat+4,0x42a00000);tf_put(init->heat+8,0);tf_put(init->heat+12,0x42f00000);init->heat[0x10]=(uint8_t)!normal;
  tf_put(init->enemies+0x514,0);gh_game_mt_seed_0030f2b0(&init->random,7);gh_game_mt expected=init->random;uint32_t draw;
  if(selector==1)TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  /* Original28FCB0 uses1.5 for the authored receiver622==1, otherwise2. */
  const unsigned power=base_power*(amplified?2u:1u);
  const uint16_t hp=(uint16_t)(330u-(normal?power:a[0x622]==1?(3u*power+1u)/2u:2u*power));
  const uint32_t reaction=amplified?0x101:1;
  gh_enemy202_hit_call call={0};
  if(!attack&&!amplified&&!selector){
   uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));
   for(unsigned bad=0;bad<5;++bad){
    memcpy(body->bytes,packet,body->size);e->resource=resource;
    if(bad==0)tf_put(body->bytes+0x4c,7);if(bad==1)tf_put(body->bytes+0x40,1);
    if(bad==2)tf_put(body->bytes+0x44,program==10?0x00070064:0x0007000a);if(bad==3)e->resource.source.generation++;
    if(bad==4)tf_put(player_bytes+0x15f4,0x500);
    gh_enemy202_hit_call denied={0};
    TM_CHECK(gh_enemy_devil_hit_0020a178(&denied,e,&finish->hitareas,b->actors,&player.view,1,&pc)&&
      !denied.phase&&!memcmp(before,a,sizeof(before))&&!memcmp(&expected,&init->random,sizeof(expected)));
    tf_put(player_bytes+0x15f4,0x510);
   }
   memcpy(body->bytes,packet,body->size);e->resource=resource;
  }
  if(normal&&!attack&&!selector){
   uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));
   for(unsigned bad=0;bad<5;++bad){
    memcpy(body->bytes,packet,body->size);memcpy(a,before,sizeof(before));
    if(bad==0)tf_put(body->bytes+0x4c,5);if(bad==1)tf_put(body->bytes+0x44,0x0007000a);
    if(bad==2)tf_put(body->bytes+0x60,1);
    if(bad==3){const uint16_t closed=0x848;memcpy(a+0x3ac,&closed,2);}
    if(bad==4)tf_put(a+0x16d4,word(a+0x16d4)|0x40000u);
    uint8_t denied_actor[GH_EM202_BYTES];memcpy(denied_actor,a,sizeof(denied_actor));
    gh_enemy202_hit_call denied={0};
    TM_CHECK(gh_enemy_devil_hit_0020a178(&denied,e,&finish->hitareas,b->actors,&player.view,1,&pc)&&
     !denied.phase&&!memcmp(denied_actor,a,sizeof(denied_actor))&&!memcmp(&expected,&init->random,sizeof(expected)));
   }
   memcpy(body->bytes,packet,body->size);memcpy(a,before,sizeof(before));
  }
  /* Exact lethal boundary, both original622 multipliers and the
   * clear17CA -> forced100 order, before any actor/Heat/MT effects. */
  if(!attack&&!selector){
   uint8_t original[GH_EM202_BYTES];memcpy(original,a,sizeof(original));
   gh_game_init_state *initial=malloc(sizeof(*initial));TM_CHECK(initial);*initial=*init;
   for(unsigned variant=0;variant<2;++variant)for(unsigned mode=0;mode<(normal?1u:3u);++mode){
    memcpy(a,original,sizeof(original));*init=*initial;a[0x622]=(uint8_t)variant;
    if(mode){memcpy(a+0x17ca,&(uint16_t){1},2);}
    if(mode==2)tf_put(a+0x16d0,word(a+0x16d0)|0x40000u);
    const unsigned amp=mode==2?1u:mode==1?0u:amplified;
    const unsigned raw=base_power*(amp?2u:1u);
    const unsigned damage=normal?raw:variant==1?(3u*raw+1u)/2u:2u*raw;
    for(unsigned alive=0;alive<2;++alive){
     memcpy(a+0x54a,&(uint16_t){(uint16_t)(damage+alive)},2);
     uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));
     gh_game_init_state *before_init=malloc(sizeof(*before_init));TM_CHECK(before_init);*before_init=*init;
     gh_enemy202_hit_call edge={0};
     const gh_actor_motion_status result=gh_enemy_devil_hit_0020a178(&edge,e,&finish->hitareas,NULL,&player.view,1,&pc);
     if(!alive)TM_CHECK(result&&!edge.phase&&!memcmp(before,a,sizeof(before))&&!memcmp(before_init,init,sizeof(*init)));
     else TM_CHECK(result&&pc==0x131e10&&edge.phase==17&&death_half(a+0x54a)==1);
     memcpy(a,before,sizeof(before));*init=*before_init;free(before_init);
    }
   }
   memcpy(a,original,sizeof(original));*init=*initial;free(initial);
  }
  /* Missing geometry pauses after the original damage and counter draw. */
  const gh_actor_motion_status first=gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,NULL,&player.view,1,&pc);
  fprintf(stderr,"TRANSFORM_TAKE attack%u amp%u selector%u status%u pc%08X phase%u hp%u/%u MT%u/%u heat%u state%X seq%X flags%X/%X\n",
    attack,amplified,selector,first,pc,call.phase,death_half(a+0x54a),hp,init->random.index,expected.index,
    init->heat[0x10],word(a+0x2f4),death_half(a+0x3ac),word(a+0x16d0),word(a+0x16d4));
  TM_CHECK(first&&
    pc==0x131e10&&call.phase==17&&death_half(a+0x54a)==hp&&!memcmp(&expected,&init->random,sizeof(expected)));
  uint8_t paused[GH_EM202_BYTES];memcpy(paused,a,sizeof(paused));
  TM_CHECK(gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,NULL,&player.view,1,&pc)&&
    !memcmp(paused,a,sizeof(paused))&&!memcmp(&expected,&init->random,sizeof(expected)));
  const gh_object_source_witness witness=e->resource.source;e->resource.source.generation++;
  TM_CHECK(gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,b->actors,&player.view,1,&pc)&&
    !memcmp(paused,a,sizeof(paused))&&!memcmp(&expected,&init->random,sizeof(expected)));e->resource.source=witness;
  TM_CHECK(!gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,b->actors,&player.view,1,&pc)&&
    call.reacted&&call.phase==5&&word(a+0x2f4)==reaction&&death_half(a+0x54a)==hp&&
    word(a+0x17b4)==power&&!memcmp(&expected,&init->random,sizeof(expected)));
  for(unsigned i=0;i<3;++i)TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw)); /* fixed5 stun, impact XYZ only */
  TM_CHECK(!gh_enemy_devil_take_post_00208be0(&call,e,&finish->hitareas,&player.view,thresholds,&pc)&&
    call.phase==10&&call.impact.bank==(amplified?0x58u:0u)&&call.impact.index==(amplified?0x12u:0x40u)&&
    call.impact.heat_after_critical==amplified&&word(a+0x2f4)==reaction&&death_half(a+0x54a)==hp&&
    word(a+0x5b4)==(amplified?15u:5u)&&death_half(save+0x1c)==(amplified?28u:6u)&&
    !memcmp(&expected,&init->random,sizeof(expected)));
 }
 TM_CHECK(!gh_hitarea_shapes_abort_object(&give,&pc)&&!gh_hitarea_object_release_empty_001fe278(&give,&pc));
 TM_CHECK(!gh_hitarea_forget_actor_native(init,&player.view));
 memcpy(a,saved,sizeof(saved));memcpy(body->bytes,body_saved,body->size);e->resource=resource;e->b.save=old_save;*init=*saved_init;free(saved_init);
}
static void transform_exhaustion_take_component(gh_enemy_entry *,gh_enemy_devil_finish *,const gh_enemy_actor_bindings *);
static void transform_triangle_take_component(gh_enemy_entry *,gh_enemy_devil_finish *,const gh_enemy_actor_bindings *);
static void transform_heat_take_component(gh_enemy_entry *e,gh_enemy_devil_finish *finish,
 const gh_enemy_actor_bindings *b)
{
 transform_triangle_take_component(e,finish,b);
 transform_exhaustion_take_component(e,finish,b);
 transform_punch_packet(e,finish,b,6,10,0);
 transform_punch_packet(e,finish,b,3,100,0);
 transform_punch_packet(e,finish,b,4,100,0);
 transform_punch_packet(e,finish,b,4,100,1);
 puts("PASS registered own220 PL00 Give7/6, 7/3, 7/4: attack, recovery, chained reaction, SEQ100, selectors0/1/2, ray retry, source refusal and post stun/impact MT");
}

/* Real Heat exhaustion Give2A: isolated from the Give7 matrix above. */
static void transform_exhaustion_take_component(gh_enemy_entry *e,gh_enemy_devil_finish *finish,
 const gh_enemy_actor_bindings *b)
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
 tf_put(player_bytes+0x548,0x00640064);tf_put(player_bytes+0x2f4,0x00010b00);tf_put(player_bytes+0x15f4,0x510);
 memcpy(player.view.alias_f0,e->object.view.alias_f0,16);
 const uint8_t *record,*center;gh_collision_pair_shape shape;uint32_t pc=0;
 TM_CHECK(!gh_hitarea_node_at(body,0,&record,&shape)&&!gh_collision_pair_shape_position(&shape,&center));
 float matrix[16];memcpy(matrix,b->shapes.math->identity,64);memcpy(matrix+12,center,12);
 gh_hitarea_object give={0};int present,index;const uint32_t zero[3]={0};
 TM_CHECK(!gh_hitarea_object_create_001fe0e8(init,&player.view,0,&give,&present,&pc)&&present&&
   !gh_hitarea_object_set_excluded_actor(&give,&player.view)&&
   !gh_hitarea_add_sphere_001fdaf0(&give,&b->shapes,(const uint8_t*)matrix,zero,0x3f000000,&index,&pc));
 tf_put(give.bytes+0x40,0);tf_put(give.bytes+0x44,0x002a000au);tf_put(give.bytes+0x4c,5);
 tf_put(a+0x54c,0);
 tf_put(a+0x250,word(a+0x250)&~0x8000u);tf_put(player_bytes+0x250,word(player_bytes+0x250)&~0x8000u);
 uint32_t pause[2];TM_CHECK(!gh_hitarea_pause_words_from_elf(e->b.boot_elf,e->b.boot_elf_bytes,pause));
 gh_hitarea_frame ledger={0};const gh_hitarea_frame_bindings lb={b->actors,e->b.boot_elf,e->b.boot_elf_bytes,&player.view,pause};
 TM_CHECK(!gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
   !gh_hitarea_frame_resume_bound_001fdfd8(init,e->b.work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&pc));
 const gh_title_player_view *source=NULL;
 TM_CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player.view&&
   (word(body->bytes+0x44)&0xffffu)==10&&body->bytes[0x46]==0x2a&&word(body->bytes+0x4c)==5&&word(body->bytes+0x60)==3);
 uint8_t packet[0x70];memcpy(packet,body->bytes,body->size);

 const size_t threshold_offset=0x3bf160-0xff000;TM_CHECK(e->b.boot_elf_bytes>=threshold_offset+20);
 const uint8_t *thresholds=(const uint8_t*)e->b.boot_elf+threshold_offset;
 for(unsigned sample=0;sample<2;++sample)for(unsigned selector=0;selector<3;++selector){
  memcpy(a,saved,sizeof(saved));memcpy(body->bytes,packet,body->size);memset(save,0,sizeof(save));
  const uint16_t initial_hp=sample?299:217;
  tf_put(a+0x548,(uint32_t)initial_hp<<16|initial_hp);tf_put(a+0x54c,0);tf_put(a+0x770,0);
  tf_put(a+0x1740,0);tf_put(a+0x1734,0);tf_put(a+0x17cc,0);tf_put(a+0x5b4,0);tf_put(a+0x5b8,0);
  tf_put(a+0x16d0,0x04200102);tf_put(a+0x16d4,0x08100000);tf_put(a+0x2f4,0x00010001);
  memset(a+0x3ac,0,2);memset(a+0x17ca,0,2);a[0x17bc]=(uint8_t)selector;
  tf_put(a+0x16e8,37);tf_put(a+0x16ec,0);
  tf_put(player_bytes+0x2f4,0x00010900);tf_put(player_bytes+0x15f4,0x10);
  player_bytes[0x1684]=1;tf_put(player_bytes+0x5fc,0);
  tf_put(init->heat,0);tf_put(init->heat+4,0x42a00000);tf_put(init->heat+8,0);tf_put(init->heat+12,0x42f00000);init->heat[0x10]=0;
  gh_game_mt_seed_0030f2b0(&init->random,7);gh_game_mt expected=init->random;uint32_t draw;
  if(selector==1)TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));
  for(unsigned bad=0;bad<4;++bad){
   memcpy(body->bytes,packet,body->size);e->resource=resource;
   if(bad==0)tf_put(body->bytes+0x4c,6);
   if(bad==1)tf_put(body->bytes+0x60,1);
   if(bad==2)e->resource.source.generation++;
   if(bad==3)player_bytes[0x1684]=0;
   gh_enemy202_hit_call denied={0};gh_game_mt unchanged=init->random;
   TM_CHECK(gh_enemy_devil_hit_0020a178(&denied,e,&finish->hitareas,NULL,&player.view,1,&pc)&&
    !denied.phase&&!memcmp(a,before,sizeof(before))&&!memcmp(&unchanged,&init->random,sizeof(unchanged)));
   player_bytes[0x1684]=1;
  }
  memcpy(body->bytes,packet,body->size);e->resource=resource;
  gh_enemy202_hit_call call={0};
  TM_CHECK(!gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,NULL,&player.view,1,&pc)&&
   call.phase==5&&call.reacted&&word(a+0x2f4)==0x101&&death_half(a+0x54a)==initial_hp-5&&
   word(a+0x17b4)==5&&word(a+0x16e8)==37&&!word(a+0x16ec)&&!word(init->heat)&&
   !memcmp(&expected,&init->random,sizeof(expected)));
  TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));const unsigned stun=8u<<(draw&1u);
  for(unsigned i=0;i<3;++i)TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  TM_CHECK(!gh_enemy_devil_take_post_00208be0(&call,e,&finish->hitareas,&player.view,thresholds,&pc)&&
   call.phase==10&&call.impact.bank==0x58&&call.impact.index==0x10&&
   /* Rank 1 scales the original 16 points by 1.5 at 1FA280. */
   death_half(a+0x54a)==initial_hp-5&&word(a+0x5b4)==stun&&death_half(save+0x1c)==24&&
   !memcmp(&expected,&init->random,sizeof(expected)));
 }
 TM_CHECK(!gh_hitarea_shapes_abort_object(&give,&pc)&&!gh_hitarea_object_release_empty_001fe278(&give,&pc));
 TM_CHECK(!gh_hitarea_forget_actor_native(init,&player.view));
 memcpy(a,saved,sizeof(saved));memcpy(body->bytes,body_saved,body->size);e->resource=resource;e->b.save=old_save;*init=*saved_init;free(saved_init);
}
/* Genuine ordinary triangle packet; heading makes both directional counters decline. */
static void transform_triangle_take_component(gh_enemy_entry *e,gh_enemy_devil_finish *finish,
 const gh_enemy_actor_bindings *b)
{
 const uint32_t original_room=e->b.work->room;e->b.work->room=0x102;
 gh_game_init_state *init=e->b.init,*saved_init=malloc(sizeof(*init));TM_CHECK(saved_init);*saved_init=*init;
 uint8_t *a=e->object.view.bytes,saved[GH_EM202_BYTES];memcpy(saved,a,sizeof(saved));
 const gh_object_view resource=e->resource;const gh_core_save_view old_save=e->b.save;
 uint8_t save[GH_CORE_SAVE_BYTES]={0};e->b.save=(gh_core_save_view){save,sizeof(save)};
 gh_hitarea_object *body=&finish->hitareas.units[0];uint8_t body_saved[0x70];TM_CHECK(body->size<=sizeof(body_saved));memcpy(body_saved,body->bytes,body->size);
 _Alignas(16) uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_game_title_player player={0};
 TM_CHECK(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player.view));
 /* Component continuation after PL00 Init's original type publication. */
 memcpy(player_bytes+0x2fe,&(uint16_t){0x100},2);
 tf_put(player_bytes+0x548,0x00640064);tf_put(player_bytes+0x2f4,0x00010b00);tf_put(player_bytes+0x15f4,0x510);
 memcpy(player.view.alias_f0,e->object.view.alias_f0,16);
 const uint8_t *record,*center;gh_collision_pair_shape shape;uint32_t pc=0;
 TM_CHECK(!gh_hitarea_node_at(body,0,&record,&shape)&&!gh_collision_pair_shape_position(&shape,&center));
 float matrix[16];memcpy(matrix,b->shapes.math->identity,64);memcpy(matrix+12,center,12);
 gh_hitarea_object give={0};int present,index;const uint32_t zero[3]={0};
 TM_CHECK(!gh_hitarea_object_create_001fe0e8(init,&player.view,0,&give,&present,&pc)&&present&&
   !gh_hitarea_object_set_excluded_actor(&give,&player.view)&&
   !gh_hitarea_add_sphere_001fdaf0(&give,&b->shapes,(const uint8_t*)matrix,zero,0x3f000000,&index,&pc));
 tf_put(give.bytes+0x40,0);tf_put(give.bytes+0x44,0x0012000au);tf_put(give.bytes+0x4c,12);
 tf_put(a+0x54c,0);
 tf_put(a+0x250,word(a+0x250)&~0x8000u);tf_put(player_bytes+0x250,word(player_bytes+0x250)&~0x8000u);
 uint32_t pause[2];TM_CHECK(!gh_hitarea_pause_words_from_elf(e->b.boot_elf,e->b.boot_elf_bytes,pause));
 gh_hitarea_frame ledger={0};const gh_hitarea_frame_bindings lb={b->actors,e->b.boot_elf,e->b.boot_elf_bytes,&player.view,pause};
 TM_CHECK(!gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
   !gh_hitarea_frame_resume_bound_001fdfd8(init,e->b.work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&pc));
 const gh_title_player_view *source=NULL;
 TM_CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player.view&&
   (word(body->bytes+0x44)&0xffffu)==10&&body->bytes[0x46]==0x12&&word(body->bytes+0x4c)==12&&word(body->bytes+0x60)==3);
 uint8_t packet[0x70];memcpy(packet,body->bytes,body->size);

 const size_t threshold_offset=0x3bf160-0xff000;TM_CHECK(e->b.boot_elf_bytes>=threshold_offset+20);
 const uint8_t *thresholds=(const uint8_t*)e->b.boot_elf+threshold_offset;
 for(unsigned sample=0;sample<2;++sample)for(unsigned selector=0;selector<3;++selector){
  memcpy(a,saved,sizeof(saved));memcpy(body->bytes,packet,body->size);memset(save,0,sizeof(save));
  const uint16_t initial_hp=sample?13:330;
  tf_put(a+0x548,(uint32_t)initial_hp<<16|initial_hp);tf_put(a+0x54c,0);tf_put(a+0x770,0);
  tf_put(a+0x1740,0);tf_put(a+0x1734,0);tf_put(a+0x17cc,0);tf_put(a+0x5b4,0);tf_put(a+0x5b8,0);
  tf_put(a+0x16d0,0x04200102);tf_put(a+0x16d4,0x08100000);tf_put(a+0x2f4,0x00010001);
  memset(a+0x3ac,0,2);memset(a+0x17ca,0,2);a[0x17bc]=(uint8_t)selector;a[0x17bd]=(uint8_t)selector;
  tf_put(a+0x760,0x40400000);tf_put(a+0x5a8,0x3f800000);a[0x17bb]=1;a[0x17bf]=0;
  tf_put(a+0x16e8,37);tf_put(a+0x16ec,0);
  tf_put(player_bytes+0x2f4,0x00010b00);tf_put(player_bytes+0x15f4,0x520);
  player_bytes[0x1684]=1;tf_put(player_bytes+0x5fc,0);
  tf_put(init->heat,0);tf_put(init->heat+4,0x42a00000);tf_put(init->heat+8,0);tf_put(init->heat+12,0x42f00000);init->heat[0x10]=0;
  gh_game_mt_seed_0030f2b0(&init->random,7);gh_game_mt expected=init->random;uint32_t draw;
  if(selector==1)TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));
  for(unsigned bad=0;bad<4;++bad){
   memcpy(body->bytes,packet,body->size);e->resource=resource;
   if(bad==0)tf_put(body->bytes+0x4c,11);
   if(bad==1)tf_put(body->bytes+0x60,1);
   if(bad==2)e->resource.source.generation++;
   if(bad==3)memcpy(a+0x54a,&(uint16_t){12},2);
   uint8_t denied_actor[GH_EM202_BYTES];memcpy(denied_actor,a,sizeof(denied_actor));
   gh_enemy202_hit_call denied={0};gh_game_mt unchanged=init->random;
   TM_CHECK(gh_enemy_devil_hit_0020a178(&denied,e,&finish->hitareas,NULL,&player.view,1,&pc)&&
    !denied.phase&&!memcmp(a,denied_actor,sizeof(before))&&!memcmp(&unchanged,&init->random,sizeof(unchanged)));
   memcpy(a,before,sizeof(before));
  }
  memcpy(body->bytes,packet,body->size);e->resource=resource;
  /* Original CD00 own220 counter restores HP and selects1200/p1. */
  if(!sample&&!selector){
   gh_game_init_state *counter_init=malloc(sizeof(*counter_init));TM_CHECK(counter_init);*counter_init=*init;
   uint8_t counter_actor[GH_EM202_BYTES];memcpy(counter_actor,a,sizeof(counter_actor));
   unsigned found=0;
   for(unsigned seed=1;seed<40&&!found;++seed){
    gh_game_mt_seed_0030f2b0(&init->random,seed);gh_game_mt counter_expected=init->random;
    TM_CHECK(!gh_game_mt_next_0030f348(&counter_expected,&draw));if((draw&7u)!=3)continue;
    tf_put(a+0x760,0);gh_enemy202_hit_call counter={0};
    TM_CHECK(!gh_enemy_devil_hit_0020a178(&counter,e,&finish->hitareas,NULL,&player.view,1,&pc)&&
      counter.phase==5&&word(a+0x2f4)==0x01001200&&death_half(a+0x54a)==initial_hp&&
      !memcmp(&counter_expected,&init->random,sizeof(counter_expected)));found=1;
   }
   TM_CHECK(found);memcpy(a,counter_actor,sizeof(counter_actor));*init=*counter_init;free(counter_init);
  }
  gh_enemy202_hit_call call={0};
  TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw)); /* D140 threshold */
  const gh_actor_motion_status tri_status=gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,NULL,&player.view,1,&pc);
  fprintf(stderr,"TRI status%u pc%X phase%u hp%u rng%u/%u bb%u bc%u resistance%X\n",tri_status,pc,call.phase,death_half(a+0x54a),init->random.index,expected.index,a[0x17bb],a[0x17bc],word(a+0x17cc));
  TM_CHECK(tri_status&&
   pc==0x131e10&&call.phase==4&&death_half(a+0x54a)==initial_hp-12&&
   !memcmp(&expected,&init->random,sizeof(expected)));
  uint8_t paused[GH_EM202_BYTES];memcpy(paused,a,sizeof(paused));
  TM_CHECK(gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,NULL,&player.view,1,&pc)&&
   !memcmp(paused,a,sizeof(paused))&&!memcmp(&expected,&init->random,sizeof(expected)));
  TM_CHECK(!gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,b->actors,&player.view,1,&pc)&&
   call.phase==5&&call.reacted&&word(a+0x2f4)==0x101&&death_half(a+0x54a)==initial_hp-12&&
   word(a+0x17b4)==12&&word(a+0x16e8)==37&&!word(a+0x16ec)&&
   !memcmp(&expected,&init->random,sizeof(expected)));
  TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));const unsigned stun=8u<<(draw&1u);
  for(unsigned i=0;i<3;++i)TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  const gh_actor_motion_status post=gh_enemy_devil_take_post_00208be0(&call,e,&finish->hitareas,&player.view,thresholds,&pc);
  fprintf(stderr,"TRIPOST status%u pc%X phase%u bank%X index%X stun%u/%u rank%u rng%u/%u manager%u\n",post,pc,call.phase,call.impact.bank,call.impact.index,word(a+0x5b4),stun,death_half(save+0x1c),init->random.index,expected.index,word(init->enemies+0x514));
  TM_CHECK(!post&&
   call.phase==10&&call.impact.bank==0x58&&call.impact.index==0x10&&
   death_half(a+0x54a)==initial_hp-12&&word(a+0x5b4)==stun&&death_half(save+0x1c)==24&&
   !memcmp(&expected,&init->random,sizeof(expected)));
 }
 TM_CHECK(!gh_hitarea_shapes_abort_object(&give,&pc)&&!gh_hitarea_object_release_empty_001fe278(&give,&pc));
 TM_CHECK(!gh_hitarea_forget_actor_native(init,&player.view));
 memcpy(a,saved,sizeof(saved));memcpy(body->bytes,body_saved,body->size);e->resource=resource;e->b.save=old_save;*init=*saved_init;free(saved_init);e->b.work->room=original_room;
}
