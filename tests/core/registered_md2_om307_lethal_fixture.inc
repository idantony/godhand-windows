/* sidestep55: the registered MD2 front-stun owner receives the real OM307 A box. */
static int check_registered_md2_om307_lethal(gh_enemy_actor *enemy,gh_om_object *om,
 gh_om307_state *state,const gh_enemy_actor_bindings *b,gh_game_title_player *player,
 gh_hitarea_frame *ledger,const gh_hitarea_frame_bindings *lb,const uint8_t *elf,size_t elf_size,const gh_bundle *room_bundle,gh_disc *disc)
{
 gh_game_init_state *init=b->entry.init;uint8_t *e=enemy->entry.object.view.bytes;
 const size_t bytes=enemy->entry.object.view.size;uint8_t *saved=malloc(bytes),*before=malloc(bytes);CHECK(saved&&before);memcpy(saved,e,bytes);
 gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t old_body[0x64],old_matrix[64],old_position[12],heat[sizeof(init->heat)],score[4];
 memcpy(old_body,body->bytes,sizeof(old_body));memcpy(old_position,om->view.alias_f0,12);memcpy(heat,init->heat,sizeof(heat));memcpy(score,b->entry.save.bytes+0x1c,4);
 gh_title_player_view *old_source=init->hitarea_native->last_hit_actors[body->index];
 const gh_object_view resource=enemy->entry.resource;const unsigned published_flag=enemy->entry.published,om_stage=state->stage;
 const gh_game_mt random=init->random;const uint32_t boost=word(player->view.bytes+0x5fc),room=b->entry.work->room;
 const uint8_t *old_elf=enemy->entry.b.boot_elf;const size_t old_elf_size=enemy->entry.b.boot_elf_bytes;
 uint8_t *matrix=state->common.model.parts[2].bytes+0x80;memcpy(old_matrix,matrix,64);
 const uint8_t *node,*center;gh_collision_pair_shape shape;uint32_t pc=0;
 CHECK(!gh_hitarea_node_at(body,0,&node,&shape)&&!gh_collision_pair_shape_position(&shape,&center));const uint32_t old_shape=word(shape.record);
 memcpy(om->view.alias_f0,center,12);memset(matrix,0,64);for(unsigned i=0;i<4;i++)memcpy(matrix+i*20,&(float){1},4);memcpy(matrix+0x30,center,12);
 memcpy(e+0x54a,&(uint16_t){5},2);memset(e+0x54c,0,4);memset(body->bytes+0x60,0,4);memcpy(e+0x250,&(uint32_t){word(e+0x250)&~0x8000u},4);
 CHECK(!gh_hitarea_object_set_active_001fd668(body,1,&pc)&&
  !gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
  !gh_hitarea_frame_resume_bound_001fdfd8(init,b->entry.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
 const gh_title_player_view *source=NULL;CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&om->view&&
  death_half(body->bytes+0x46)==0x53&&word(body->bytes+0x4c)==10&&word(body->bytes+0x40)==UINT32_MAX&&!death_half(body->bytes+0x44)&&word(body->bytes+0x60)==3);
 uint8_t published[0x64];memcpy(published,body->bytes,sizeof(published));
 enemy->entry.b.boot_elf=elf;enemy->entry.b.boot_elf_bytes=elf_size;
 const uint32_t initial_om=word(om->view.bytes+0x2f4);
 for(unsigned test=0;test<27;test++){
  memcpy(e,saved,bytes);memcpy(body->bytes,published,sizeof(published));enemy->entry.resource=resource;enemy->entry.published=published_flag;state->stage=om_stage;
  const uint16_t hp=test>=20?6:test==1?1:test==2?10:test==3?11:test==4?0:5;
  const int negative=test>=4&&test!=20;const uint32_t timer=test==1||test>=20?0:1109393408u;
  memcpy(e+0x2f4,&(uint32_t){0x00010101u},4);memcpy(e+0x54a,&hp,2);memset(e+0x54c,0,4);memset(e+0x3ac,0,2);
  memcpy(e+0x16d0,&(uint32_t){0x04200082},4);memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
  memset(e+0x770,0,4);memset(e+0x1740,0,4);memset(e+0x1734,0,4);memcpy(e+0x173c,&(uint32_t){3202619648u},4);memcpy(e+0x17cc,&timer,4);
  memcpy(e+0x17ac,&(uint32_t){8},4);memset(e+0x17b4,0,4);memcpy(e+0x17a4,&(uint32_t){100},4);memcpy(e+0x17a8,&(uint32_t){200},4);
  memset(e+0x17bc,0,1);e[0x17bd]=1;memset(e+0x5b4,0,8);memcpy(e+0x16e8,&(uint32_t){77},4);memset(e+0x16ec,0,4);
  memset(init->heat,0,sizeof(init->heat));memset(player->view.bytes+0x5fc,0,4);memset((uint8_t*)b->entry.save.bytes+0x1c,0,4);
  gh_game_mt_seed_0030f2b0(&init->random,12);gh_game_mt expected=init->random;
  if(test>=20){
   memcpy(om->view.bytes+0x2f4,&(uint32_t){test==21?0x402u:0x302u},4);
   memcpy(e+0x2f4,&(uint32_t){test==22?0x00020a01u:0x00030a01u},4);
   memcpy(e+0x16d0,&(uint32_t){test==23?0x04200002u:0x04210002u},4);
   memcpy(e+0x17ac,&(uint32_t){test==24?17u:16u},4);
   memcpy(e+0x17b4,&(uint32_t){test==25?9u:10u},4);
   if(test==26)memcpy(e+0x54c,&(float){1},4);
  }
  if(test==5)memcpy(e+0x2f4,&(uint32_t){0x00011500},4);
  if(test==6)memcpy(e+0x16d0,&(uint32_t){0x04200002},4);
  if(test==7)memcpy(e+0x16d4,&(uint32_t){0x08000400},4);
  if(test==8)memcpy(e+0x3ac,&(uint16_t){0x10},2);
  if(test==9)enemy->entry.resource.source.generation++;
  if(test==10)enemy->entry.published=0;
  if(test==11)state->stage=7;
  if(test==12)memcpy(body->bytes+0x4c,&(uint32_t){9},4);
  if(test==13)memcpy(body->bytes+0x60,&(uint32_t){1},4);
  if(test==14)e[0x17bc]=1;
  if(test==15)init->heat[0x10]=1;
  if(test==16)memcpy(player->view.bytes+0x5fc,&(uint32_t){1},4);
  if(test==17)memcpy(e+0x1740,&(float){1},4);
  if(test==18)memcpy(e+0x1734,&(float){1},4);
  if(test==19)memcpy(e+0x770,&(float){1},4);
  memcpy(before,e,bytes);gh_enemy202_hit_call call={0};gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc);
  fprintf(stderr,"MD2 OM307 fatal test%u HP%u status%u pc%08X phase%u state%08X MT%u/%u\n",test,hp,status,pc,call.phase,word(e+0x2f4),expected.index,init->random.index);
  /* An active hit cooldown exits before environment_hit without reacting. */
  if(test==26){CHECK(!status&&!pc&&!call.phase&&!call.reacted&&!memcmp(e,before,bytes)&&!memcmp(&expected,&init->random,sizeof(expected)));continue;}
  if(negative){CHECK(status&&pc==0x20a178&&!memcmp(e,before,bytes)&&!memcmp(&expected,&init->random,sizeof(expected)));continue;}
  CHECK(!status&&!pc&&call.phase==5&&call.reacted&&call.effect==0x53&&word(e+0x2f4)==0x0a01&&death_half(e+0x54a)==(hp>10?hp-10:0)&&
   word(e+0x17ac)==hp&&word(e+0x17b4)==10&&word(e+0x17a4)==110&&word(e+0x17a8)==210&&word(e+0x54c)==0x40400000u&&
   word(e+0x17cc)==timer&&word(e+0x16e8)==77&&!memcmp(&expected,&init->random,sizeof(expected)));
  if(test==0)CHECK(!check_registered_md2_om307_zero_retake(enemy,om,state,player,lb,ledger));
  if(test==0||test==3)CHECK(!check_registered_md2_om307_fall(enemy,player,elf,elf_size,room_bundle,disc,12));
  if(test==0)CHECK(!check_registered_md2_om307_fall(enemy,player,elf,elf_size,room_bundle,disc,13));
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&word(e+0x17a4)==110&&!memcmp(&expected,&init->random,sizeof(expected)));
  uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));const unsigned stun=timer?0:15u<<(draw&1u);
  for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  gh_enemy202_move move={.stage=2,.damage=call};status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  CHECK(status&&move.frontier==0x306838&&move.damage.phase==10&&move.damage.impact.bank==0x58&&move.damage.impact.index==0x10&&
   death_half(b->entry.save.bytes+0x1c)==24&&word(e+0x5b4)==stun&&word(e+0x17cc)==timer&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&move.frontier==0x306838&&word(e+0x17a4)==110&&
   death_half(b->entry.save.bytes+0x1c)==24&&word(e+0x5b4)==stun&&!memcmp(&expected,&init->random,sizeof(expected)));
  if(hp<=10)for(unsigned cursor=5;cursor<=13;cursor++){
   gh_enemy202_hit_call retained=move.damage;retained.phase=(uint8_t)cursor;memcpy(before,e,bytes);
   status=gh_enemy202_hit_0020a178(&retained,enemy,&player->view,1,&pc);
   CHECK((cursor==13?status&&pc==0x20a178:!status&&!pc)&&!memcmp(before,e,bytes)&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
 }
 enemy->entry.resource=resource;enemy->entry.published=published_flag;state->stage=om_stage;
 memcpy(e,saved,bytes);memcpy(body->bytes,old_body,sizeof(old_body));init->hitarea_native->last_hit_actors[body->index]=old_source;
 memcpy(om->view.bytes+0x2f4,&initial_om,4);
 memcpy(matrix,old_matrix,64);memcpy(om->view.alias_f0,old_position,12);memcpy(shape.record,&old_shape,4);
 memcpy(init->heat,heat,sizeof(heat));memcpy((uint8_t*)b->entry.save.bytes+0x1c,score,4);memcpy(player->view.bytes+0x5fc,&boost,4);
 init->random=random;b->entry.work->room=room;enemy->entry.b.boot_elf=old_elf;enemy->entry.b.boot_elf_bytes=old_elf_size;free(before);free(saved);
 puts("PASS real OM307 box Give53/10 -> registered MD2 front-stun HP1/5/10 lethal and11 alive: original A01, cooldown3, zero TakeMT, retained lethal retry, score24, existing timer/no-timer stun1+impact3MT and repeated A01 16->6->0 with 21 fresh/identity/domain refusals and active cooldown return; post5..12 retained, foreign13 rejected");return 0;
}
