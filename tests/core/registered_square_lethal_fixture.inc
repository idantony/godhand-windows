/* Actual R100 factory receiver and PL00 skill13 parameters through the
 * native Give producer, collision pairs and published Take ledger. */
static int verify_registered_square_lethal(const gh_enemy_actor_bindings *b,gh_enemy_actor *enemy,
 gh_game_title_player *player,const gh_hitarea_object give[5],gh_hitarea_frame *ledger,
 const gh_hitarea_frame_bindings *lb,const gh_room_state *room,const uint8_t *elf,size_t elf_size)
{
 gh_game_init_state *init=enemy->entry.b.init;gh_actor_model *model=&enemy->entry.initialize.model.model;
 uint8_t *p=enemy->entry.object.view.bytes,*pl=player->view.bytes;
 uint8_t saved[0x1978],saved_player[GH_TITLE_PLAYER_BYTES],saved_body[0x70],gives[5][0x70],geometry[5][GH_COLLISION_RECORD_BYTES];
 gh_hitarea_object *body=&enemy->hitareas.units[0];const gh_actor_motion motion=enemy->motion.motion;
 const gh_object_view resource=enemy->entry.resource;gh_actor_model *identity=model->native_identity;
 const uint8_t published=enemy->entry.published;uint8_t heat[sizeof(init->heat)];
 const gh_game_mt random=init->random;const uint32_t defeats=word(room->active+0x1610);
 CHECK(body->size<=sizeof(saved_body));memcpy(saved,p,sizeof(saved));memcpy(saved_player,pl,sizeof(saved_player));
 memcpy(saved_body,body->bytes,body->size);memcpy(heat,init->heat,sizeof(heat));
 const uint8_t *node,*center;gh_collision_pair_shape sphere,shapes[5];uint32_t pc=0;
 CHECK(!gh_hitarea_node_at(body,0,&node,&sphere)&&!gh_collision_pair_shape_position(&sphere,&center));
 for(unsigned i=0;i<5;i++){
  CHECK(give[i].size<=sizeof(gives[i])&&!gh_hitarea_node_at(&give[i],0,&node,&shapes[i]));
  memcpy(gives[i],give[i].bytes,give[i].size);memcpy(geometry[i],shapes[i].record,sizeof(geometry[i]));
  CHECK(!gh_hitarea_object_set_active_001fd668(&give[i],0,&pc));
 }
 float matrix[16]={0},xyz[3];for(unsigned i=0;i<4;i++)matrix[5*i]=1;
 memcpy(xyz,center,12);xyz[1]-=.75f;memcpy(matrix+12,xyz,12);
 memcpy(pl+0x80,matrix,64);memcpy(player->view.alias_f0,xyz,12);memset(pl+0x100,0,12);
 memcpy(pl+0x2f4,&(uint32_t){0x00010b00},4);memcpy(pl+0x5e8,&(uint32_t){13},4);
 pl[0x3ac]=2;memcpy(pl+0x1610,&(float){1},4);memset(pl+0x5fc,0,4);
 const size_t parameter=0x3bc7d0-0xff000+13*0x14;CHECK(parameter+4<=elf_size&&word(elf+parameter)==6);
 for(unsigned i=0;i<2;i++){
  memcpy(pl+0x1660+4*i,&(uint32_t){1},4);memcpy(pl+0x1668+4*i,elf+parameter,4);
  memcpy(pl+0x1670+4*i,&(uint32_t){7},4);memset(pl+0x1678+4*i,0,4);memcpy(pl+0x1680+2*i,&(uint16_t){10},2);
 }
 memcpy(p+0x250,&(uint32_t){word(p+0x250)&~0x8000u},4);memset(p+0x54c,0,4);
 CHECK(!gh_hitarea_frame_resume_bound_001fdfd8(init,enemy->entry.b.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc)&&
   !gh_hitarea_object_set_active_001fd668(body,1,&pc)&&!gh_player_attack_hitarea_0010a438(&player->view,give,&pc)&&
   !gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
   !gh_hitarea_frame_resume_bound_001fdfd8(init,enemy->entry.b.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
 const gh_title_player_view *source=NULL;CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view&&
   body->bytes[0x46]==7&&word(body->bytes+0x4c)==6&&!word(body->bytes+0x40)&&
   (word(body->bytes+0x44)&0xffffu)==10&&word(body->bytes+0x60)==3);
 uint8_t take[0x64];memcpy(take,body->bytes,sizeof(take));
 for(unsigned pose=0;pose<2;pose++)for(unsigned test=0;test<11;test++){
  memcpy(p,saved,sizeof(saved));memcpy(body->bytes,take,sizeof(take));enemy->motion.motion=motion;
  enemy->entry.resource=resource;enemy->entry.published=published;model->native_identity=identity;
  init->random=random;memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;memset(init->heat+4,0,4);
  memcpy(p+0x2f4,&(uint32_t){pose?0x00011500:0x00010000},4);
  memcpy(p+0x54a,&(uint16_t){test==1?6:1},2);memset(p+0x54c,0,4);memset(p+0x3ac,0,2);
  memcpy(p+0x16d0,&(uint32_t){0x04200402},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
  memset(p+0x770,0,4);memset(p+0x1734,0,4);memset(p+0x1740,0,4);memset(p+0x17ca,0,2);
  p[0x17b9]=enemy->entry.request.dependency_kind==0x203?0:1;p[0x17ba]=p[0x17bb]=p[0x17bc]=p[0x17bd]=1;
  if(test==2)model->native_identity=NULL;
  if(test==3)enemy->entry.resource.file_extent_known=0;
  if(test==4)memcpy(body->bytes+0x4c,&(uint32_t){5},4);
  if(test==5)memcpy(body->bytes+0x40,&(uint32_t){1},4);
  if(test==6)memcpy(body->bytes+0x60,&(uint32_t){1},4);
  if(test==7)memcpy(p+0x3ac,&(uint16_t){8},2);
  if(test==8)memcpy(p+0x16d0,&(uint32_t){word(p+0x16d0)|0x20u},4);
  if(test==9)memcpy(p+0x16d4,&(uint32_t){word(p+0x16d4)|0x40u},4);
  gh_title_player_view copied=player->view;const gh_title_player_view *consumer=test==10?&copied:&player->view;
  gh_enemy202_hit_call call={0};const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,consumer,1,&pc);
  if(test>=2){CHECK(status&&word(p+0x2f4)!=(uint32_t)2&&!memcmp(&random,&init->random,sizeof(random)));continue;}
  if(status)fprintf(stderr,"registered Square lethal dep%X pose%u test%u status%d pc%08X phase%u\n",word(p+0x564),pose,test,status,pc,call.phase);
  CHECK(!status&&!pc&&call.phase==5&&call.reacted&&word(p+0x2f4)==2&&!death_half(p+0x54a)&&
    word(p+0x17ac)==(test==1?6u:1u)&&word(p+0x17b4)==6&&!memcmp(&random,&init->random,sizeof(random))&&
    word(room->active+0x1610)==defeats);
  uint8_t after[sizeof(saved)];memcpy(after,p,sizeof(saved));
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,consumer,1,&pc)&&!memcmp(after,p,sizeof(saved))&&
    !memcmp(&random,&init->random,sizeof(random))&&word(room->active+0x1610)==defeats);
 }
 memcpy(p,saved,sizeof(saved));memcpy(pl,saved_player,sizeof(saved_player));memcpy(body->bytes,saved_body,body->size);
 for(unsigned i=0;i<5;i++){memcpy(give[i].bytes,gives[i],give[i].size);memcpy(shapes[i].record,geometry[i],sizeof(geometry[i]));}
 enemy->motion.motion=motion;enemy->entry.resource=resource;enemy->entry.published=published;model->native_identity=identity;
 init->random=random;memcpy(init->heat,heat,sizeof(heat));
 printf("PASS real registered dep%X PL00 skill13 Give7/6 ledger, HP1/6->0 ->original20BB9C state2 without probes/MT/early room credit,2 poses/retry and9 owner/resource/payload/SEQ/status/source negatives\n",word(p+0x564));
 return 0;
}
