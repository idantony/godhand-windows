/* A real transform resource and a factory-created OM3BE. Place its attack
 * box at a registered body for this component only; the production replay
 * supplies the actual trajectory, timer and collision. */
static void transform_shockwave_component(gh_disc *disc,gh_enemy_entry *e,
 gh_enemy_devil_finish *finish,const gh_enemy_actor_bindings *b)
{
 gh_game_init_state *init=e->b.init,*prior=malloc(sizeof(*prior));TM_CHECK(prior);*prior=*init;
 struct gh_hitarea_native *prior_native=malloc(sizeof(*prior_native));
 TM_CHECK(prior_native&&init->hitarea_native);*prior_native=*init->hitarea_native;
 uint8_t *a=e->object.view.bytes,saved[GH_EM202_BYTES],packet[0x70];memcpy(saved,a,sizeof(saved));
 const gh_boot_work work=*e->b.work;const gh_core_save_view old_save=e->b.save;
 gh_hitarea_object *body=&finish->hitareas.units[0];TM_CHECK(body->size<=sizeof(packet));
 memcpy(packet,body->bytes,body->size);
 uint8_t save[GH_CORE_SAVE_BYTES]={0};e->b.save=(gh_core_save_view){save,sizeof(save)};
 _Alignas(16) uint8_t pl[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player={0};
 TM_CHECK(!gh_title_player_construct_00107e40(pl,sizeof(pl),&player));
 memcpy(pl+0x2fe,&(uint16_t){0x100},2);tf_put(pl+0x5fc,0);tf_put(pl+0x2f4,0x12300);
 e->b.work->room=0x100;
 size_t n,rn;uint8_t *data=load(disc,"om/ombe.dat",&n),*page=load(disc,"st1/r100.dat",&rn);
 gh_room_state room={.active=page,.size=rn};
 gh_stage_slots slots={0};gh_game_objects *objects;int ok=0;
 TM_CHECK(data&&page&&!gh_game_objects_create(&slots,0,&objects)&&!gh_stage_slots_reset(&slots,NULL)&&
  !gh_game_objects_add_pinned_001fece0(objects,0x3be,data,n,&ok)&&ok&&
  !gh_game_objects_set_file_extent(objects,0x3be,data,n));
 gh_om_initializer_bindings ib={.work=e->b.work,.packet_heap=e->b.packet_heap,.fog_rgb=e->b.fog_rgb,
  .init=init,.shapes=&b->shapes,.player=&player};
 uint8_t serial=0;gh_om_factory factory={0};
 gh_om_factory_bindings fb={.pools=e->b.pools,.work=e->b.work,.room_state=&room,.objects=objects,
  .room_objects=objects,.factory_serial=&serial,.initializer=&ib};
 gh_om_runtime_create create={0};gh_om_object *object=NULL;
 TM_CHECK(!gh_om_factory_bind(&factory,&fb,1)&&
  !gh_om_factory_create_0030fa98(&factory,&create,0x3be,0xffff,&object)&&object&&
  !gh_om_factory_initialize_runtime_3be(&factory,object));
 gh_om3be_state *shot=(gh_om3be_state *)object->initialization;
 const uint8_t *node,*center;gh_collision_pair_shape sphere;uint32_t pc=0;
 TM_CHECK(!gh_hitarea_node_at(body,0,&node,&sphere)&&!gh_collision_pair_shape_position(&sphere,&center));
 float origin[3];memcpy(origin,center,12);origin[1]+=1.5f;
 gh_collision_pair_shape box;
 TM_CHECK(!gh_om3be_launch_roulette_001bb548(shot,&player,origin,(float[]){0,0,1},1)&&
  shot->attack_created&&!gh_hitarea_object_set_active_001fd668(&shot->attack,1,&pc)&&
  !gh_hitarea_object_set_mode_001fd988(&shot->attack,0,&pc)&&
  !gh_hitarea_node_at(&shot->attack,0,&node,&box)&&
  !gh_collision_pair_shape_offset_002bb258(&box,(float[]){0,-1.5f,0},&pc)&&
  !gh_collision_pair_box_size_002baaa8(&box,(float[]){.7f,3,2},&pc));
 tf_put(shot->attack.bytes+0x44,0x270000);tf_put(shot->attack.bytes+0x4c,80);
 tf_put(a+0x250,word(a+0x250)&~0x8000u);tf_put(a+0x54c,0);
 uint32_t pause[2];TM_CHECK(!gh_hitarea_pause_words_from_elf(e->b.boot_elf,e->b.boot_elf_bytes,pause));
 gh_hitarea_frame ledger={0};gh_hitarea_frame_bindings lb={b->actors,e->b.boot_elf,e->b.boot_elf_bytes,&player,pause};
 TM_CHECK(!gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
  !gh_hitarea_frame_resume_bound_001fdfd8(init,e->b.work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&pc));
 const gh_title_player_view *source=NULL;
 TM_CHECK(!gh_hitarea_object_last_hit_actor(body,&source));
 if(source!=&object->view)fprintf(stderr,"OM3BE source match %d flags %x/%x contact %x/%x/%x\n",
  source!=NULL,word(a+0x250),word(object->view.bytes+0x250),word(body->bytes+0x44),
  word(body->bytes+0x4c),word(body->bytes+0x60));
 TM_CHECK(source==&object->view&&
  word(body->bytes+0x44)==0x270000&&word(body->bytes+0x4c)==80&&word(body->bytes+0x60)==3);
 const size_t offset=0x3bf160-0xff000;TM_CHECK(e->b.boot_elf_bytes>=offset+20);
 const uint8_t *thresholds=(const uint8_t*)e->b.boot_elf+offset;
 const gh_object_view resource=e->resource;
 for(unsigned test=0;test<14;++test){
  tf_put(a+0x548,0x00d0014a);tf_put(a+0x54c,0);tf_put(a+0x770,0);tf_put(a+0x1734,0);
  tf_put(a+0x1740,0);tf_put(a+0x17cc,0);tf_put(a+0x16d0,0x04200502);tf_put(a+0x16d4,0x08100000);
  tf_put(a+0x2f4,0x10000);tf_put(a+0x17a4,13);tf_put(a+0x17a8,17);tf_put(a+0x5b4,0);
  memset(a+0x3ac,0,2);memset(save,0,sizeof(save));memset(init->heat,0,sizeof(init->heat));
  save[0x1f]=test==11; /* 2A9978 scales the three points by 1.25 on easy. */
  tf_put(init->heat,0x42f00000);tf_put(init->heat+4,0x42a00000);tf_put(init->heat+12,0x42f00000);
  tf_put(init->enemies+0x514,test==11?1:0);gh_game_mt_seed_0030f2b0(&init->random,7+test);
  gh_game_mt expected=init->random;gh_enemy202_hit_call call={0};
  gh_title_player_view copy=player;
  if(test==1)e->resource.source.generation++;
  if(test==2)shot->stage=8;
  if(test==3)tf_put(shot->attack.bytes+0x4c,79);
  if(test==4)tf_put(body->bytes+0x60,1);
  if(test==5)tf_put(a+0x548,0x0050014a);
  if(test==6)tf_put(a+0x1734,0x3f800000);
  if(test==7)object->registered=0;
  if(test==9)tf_put(a+0x54c,0x3f800000);
  if(test==12)tf_put(a+0x17cc,0x3f800000);
  if(test==13){tf_put(a+0x770,0x3f800000);tf_put(a+0x54c,0x3f800000);}
  uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));
  gh_actor_motion_status result=gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,NULL,
      test==8?&copy:&player,1,&pc);
  TM_CHECK(!memcmp(&expected,&init->random,sizeof(expected)));
  if((test&&test<10)||test==13){
   TM_CHECK((test==9?!result:result!=0)&&!call.phase&&!call.reacted&&
    !memcmp(a,before,sizeof(before))&&word(init->heat+4)==0x42a00000);
   e->resource=resource;shot->stage=9;tf_put(shot->attack.bytes+0x4c,80);tf_put(body->bytes+0x60,3);
   object->registered=1;continue;
  }
  TM_CHECK(!result&&call.phase==5&&call.reacted&&call.effect==0x27&&death_half(a+0x54a)==128&&
   word(a+0x17ac)==208&&word(a+0x17b4)==80&&word(a+0x17a4)==93&&word(a+0x17a8)==97&&
   word(a+0x2f4)==0x301&&word(a+0x54c)==0x41700000&&
   word(init->heat+4)==(test==11?0x42a60000:0x42a78000));
  TM_CHECK(!gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,NULL,&player,1,&pc)&&
   word(a+0x17a4)==93&&death_half(a+0x54a)==128);
  shot->stage=8;
  TM_CHECK(gh_enemy_devil_take_post_00208be0(&call,e,&finish->hitareas,&player,thresholds,&pc)&&
   call.phase==5&&!memcmp(&expected,&init->random,sizeof(expected)));
  shot->stage=9;
  uint32_t draw;TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  const uint32_t stun=test==12?0:8u<<(draw&1u);
  if(test==10){
   uint32_t x=word(body->bytes+0x20);tf_put(body->bytes+0x20,0x7fc00000);
   TM_CHECK(gh_enemy_devil_take_post_00208be0(&call,e,&finish->hitareas,&player,thresholds,&pc)&&
    pc==0x271518&&call.phase==9&&!memcmp(&expected,&init->random,sizeof(expected)));
   tf_put(body->bytes+0x20,x);
  }
  for(unsigned i=0;i<3;++i)TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  for(unsigned i=0;i<2;++i)TM_CHECK(!gh_enemy_devil_take_post_00208be0(&call,e,&finish->hitareas,&player,thresholds,&pc)&&
   call.phase==10&&word(a+0x5b4)==stun&&death_half(save+0x1c)==24&&call.impact.bank==(test==11?0:0x58)&&
   call.impact.index==(test==11?0xc:0x10)&&!memcmp(&expected,&init->random,sizeof(expected)));
  memcpy(before,a,sizeof(before));
  for(unsigned phase=10;phase<=11;++phase){
   call.phase=phase;
   TM_CHECK(!gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,NULL,&player,1,&pc)&&
    call.phase==phase&&!memcmp(before,a,sizeof(before))&&!memcmp(&expected,&init->random,sizeof(expected))&&
    death_half(save+0x1c)==24);
  }
 }
 TM_CHECK(!gh_hitarea_forget_actor_native(init,&player)&&!gh_om_factory_release(&factory));
 gh_game_objects_destroy(objects);free(data);free(page);
 memcpy(a,saved,sizeof(saved));memcpy(body->bytes,packet,body->size);*init=*prior;free(prior);
 *init->hitarea_native=*prior_native;free(prior_native);
 *e->b.work=work;e->b.save=old_save;
 puts("PASS registered OM3BE/2C -> own220: Give27/80, 0301, stun+impact MT, retry and owner guards");
}
