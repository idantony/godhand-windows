/* Explicit component ready pose from actual18740; no replay HP writes. */
static int check_md2_square_lethal_fixture(const gh_enemy_actor_bindings *bindings,
 gh_game_title_player *player,const gh_hitarea_object give[5],gh_hitarea_frame *ledger,
 const gh_hitarea_frame_bindings *lb,const uint8_t *elf,size_t elf_size)
{
 gh_enemy_actor_bindings b=*bindings;gh_game_init_state *init=b.entry.init;
 const uint16_t room=b.entry.work->room;const gh_game_mt random=init->random;
 uint8_t saved_player[GH_TITLE_PLAYER_BYTES],saved_give[5][0x50],heat[sizeof(init->heat)];
 memcpy(saved_player,player->view.bytes,sizeof(saved_player));memcpy(heat,init->heat,sizeof(heat));
 for(unsigned i=0;i<5;++i)memcpy(saved_give[i],give[i].bytes,0x50);
 b.entry.work->room=0x101;b.entry.boot_elf=elf;b.entry.boot_elf_bytes=elf_size;
 gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));CHECK(enemy);
 const gh_enemy_request request={.object_kind=0x202,.dependency_kind=0x20a,.entry_number=7,
  .appearance=1,.flags=0x08000000,.position_xyz={0x447a0000,0,0x447a0000}};
 gh_game_title_player *actor=NULL;
 gh_actor_motion_status status=gh_enemy_actor_enter_002905d0(enemy,&b,&request,0,0,&actor);
 CHECK(!status&&actor==&enemy->entry.object&&gh_actor_motion_registered_em0a_resource(&enemy->motion.motion.b));
 uint8_t *e=actor->view.bytes,*p=player->view.bytes;gh_hitarea_object *body=&enemy->hitareas.units[0];
 uint8_t *saved=malloc(actor->view.size);CHECK(saved);memcpy(saved,e,actor->view.size);
 const gh_game_mt factory_random=init->random;
 for(unsigned test=0;test<27;++test){
  const unsigned back=test==1;
  memcpy(e,saved,actor->view.size);memcpy(p,saved_player,sizeof(saved_player));init->random=factory_random;
  memcpy(e+0x2f4,&(uint32_t){0x00010100},4);memcpy(e+0x54a,&(uint16_t){1},2);
  memset(e+0x54c,0,4);memset(e+0x3ac,0,2);memset(e+0x17ca,0,2);
  memcpy(e+0x16d0,&(uint32_t){0x04008600},4);memcpy(e+0x16d4,&(uint32_t){0},4);
  const uint8_t *node,*center;gh_collision_pair_shape shape;uint32_t pc=0;
  CHECK(!gh_hitarea_node_at(body,0,&node,&shape)&&!gh_collision_pair_shape_position(&shape,&center));
  float xyz[3];memcpy(xyz,center,12);xyz[1]-=.75f;
  float matrix[16]={0};for(unsigned i=0;i<4;++i)matrix[i*5]=1;
  memcpy(p+0x80,matrix,64);memcpy(p+0xb0,xyz,12);memcpy(player->view.alias_f0,xyz,12);
  memset(p+0x100,0,12);p[0x3ac]=2;memcpy(p+0x1610,&(float){1},4);
  memset(p+0x5e8,0,4);memcpy(p+0x2f4,&(uint32_t){0x00010b00},4);memset(p+0x5fc,0,4);
  for(unsigned i=0;i<2;++i){memcpy(p+0x1660+4*i,&(uint32_t){1},4);
   memcpy(p+0x1668+4*i,&(uint32_t){3},4);memcpy(p+0x1670+4*i,&(uint32_t){7},4);
   memset(p+0x1678+4*i,0,4);memcpy(p+0x1680+2*i,&(uint16_t){100},2);}
  CHECK(!gh_hitarea_object_set_active_001fd668(body,1,&pc)&&
   !gh_player_attack_hitarea_0010a438(&player->view,give,&pc)&&
   !gh_collision_pairs_step_002b9d58(b.shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
   !gh_hitarea_frame_resume_bound_001fdfd8(init,b.entry.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
  const gh_title_player_view *source=NULL;
  fprintf(stderr,"MD2_CONTACT effect%u power%u bank%u program%u flags%u active%u\n",
   death_half(body->bytes+0x46),word(body->bytes+0x4c),word(body->bytes+0x40),death_half(body->bytes+0x44),word(body->bytes+0x60),body->bytes[0x2c]);
  CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view&&
   death_half(body->bytes+0x46)==7&&word(body->bytes+0x4c)==3&&
   !word(body->bytes+0x40)&&death_half(body->bytes+0x44)==100&&word(body->bytes+0x60)==3);
  memcpy(e+0x2f4,&(uint32_t){0x00010100},4);memcpy(e+0x54a,&(uint16_t){1},2);
  memset(e+0x54c,0,4);memset(e+0x3ac,0,2);memset(e+0x17ca,0,2);
  memcpy(e+0x16d0,&(uint32_t){0x04008600},4);memcpy(e+0x16d4,&(uint32_t){0},4);
  memset(e+0x16c4,0,4);memcpy(e+0x560,&(uint32_t){0x3e3},4);
  memcpy(e+0x1644,&(uint32_t){0x08000000},4);memset(e+0x53e,0,2);memset(e+0x173c,0,4);
  memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);
  memset(e+0x17b9,0,11);e[0x17bb]=e[0x17bd]=1;memset(e+0x17a4,0,8);
  memcpy(e+0x104,&(uint32_t){back?0x40490fdbu:0},4);
  memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;memset(init->heat+4,0,4);
  const gh_actor_motion_bindings saved_motion=enemy->motion.motion.b;
  const uint8_t published=enemy->entry.published;const size_t extent=enemy->entry.resource.file_extent;
  const uint32_t source_vtable=player->view.original_vtable214;
  if(test==20)b.entry.work->room=0x103;
  if(test==21)memset(e+0x560,0,4);
  if(test==2)e[0x2f5]=0x15;if(test==3)e[0x2f5]=0x4b;
  if(test==4)e[0x3ac]=4;if(test==5)e[0x3ac]=8;if(test==6)e[0x3ad]=1;
  if(test==7)memcpy(e+0x16d4,&(uint32_t){0x40},4);
  if(test==8)memcpy(e+0x16d4,&(uint32_t){0x100000},4);
  if(test==9)memcpy(e+0x16d0,&(uint32_t){0x04008620},4);
  if(test==10)memcpy(e+0x2f4,&(uint32_t){0x00011601},4);
  if(test==11)enemy->entry.published=0;
  if(test==12)--enemy->entry.resource.file_extent;
  if(test==13)enemy->motion.motion.b.resource++;
  if(test==14)player->view.original_vtable214=0;
  if(test==15)memcpy(body->bytes+0x4c,&(uint32_t){4},4);
  if(test==16)memcpy(body->bytes+0x44,&(uint16_t){10},2);
  if(test==17)memcpy(body->bytes+0x60,&(uint32_t){1},4);
  if(test==18)memcpy(body->bytes+0x40,&(uint32_t){1},4);
  if(test==19)e[0x17bd]=2;
  if(test==24)enemy->entry.request.dependency_flags=1;
  if(test==25)memcpy(body->bytes+0x46,&(uint16_t){0x2f},2);
  if(test==26)memcpy(e+0x54a,&(uint16_t){4},2);
  const gh_game_mt before=init->random;
  gh_enemy202_hit_call hit={0};status=gh_enemy202_hit_0020a178(&hit,enemy,&player->view,test==22?0:test==23?2:1,&pc);
  fprintf(stderr,"MD2_LETHAL test%u status%u pc%08X phase%u HP%u state%08X behavior%08X MT%u->%u\n",
   test,status,pc,hit.phase,death_half(e+0x54a),word(e+0x2f4),word(e+0x16d0),before.index,init->random.index);
  if(test<4||test==20||test==21){
   CHECK(!status&&hit.reacted&&hit.phase==5&&!death_half(e+0x54a)&&word(e+0x2f4)==2&&
    word(e+0x17ac)==1&&word(e+0x17b4)==3&&(word(e+0x16d0)&0x200));
   CHECK(!memcmp(&before,&init->random,sizeof(before)));
   CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player->view,1,&pc)&&!memcmp(&before,&init->random,sizeof(before)));
  }else CHECK(status||word(e+0x2f4)!=2);
  b.entry.work->room=0x101;enemy->entry.request.entry_number=7;enemy->entry.request.dependency_flags=0;
  enemy->entry.published=published;enemy->entry.resource.file_extent=extent;
  enemy->motion.motion.b=saved_motion;player->view.original_vtable214=source_vtable;
  memcpy(body->bytes+0x4c,&(uint32_t){3},4);memcpy(body->bytes+0x44,&(uint16_t){100},2);
  memcpy(body->bytes+0x60,&(uint32_t){3},4);memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x46,&(uint16_t){7},2);

 }
 memcpy(e,saved,actor->view.size);
 free(saved);
 CHECK(!gh_enemy_actor_shutdown_native(enemy));free(enemy);
 b.entry.work->room=room;memcpy(player->view.bytes,saved_player,sizeof(saved_player));memcpy(init->heat,heat,sizeof(heat));
 for(unsigned i=0;i<5;++i)memcpy(give[i].bytes,saved_give[i],0x50);init->random=random;
 puts("PASS canonical ownMD2 real Square HP1->0 original20BB80 SEQ0 state0200, preserved0200, zeroMT/retry and typed/Take/specialbranch refusals");
 return 0;
}
