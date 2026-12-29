/* Actual R100 factory receiver and PL00 skill13 parameters through the
 * native Give producer, collision pairs and published Take ledger. */
static int verify_registered_square_lethal(const gh_enemy_actor_bindings *b,gh_enemy_actor *enemy,
 gh_game_title_player *player,const gh_hitarea_object give[5],gh_hitarea_frame *ledger,
 const gh_hitarea_frame_bindings *lb,const gh_room_state *room,const uint8_t *elf,size_t elf_size,
 const gh_scene_nearcheck *navigation,const gh_object_opacity_environment *opacity)
{
 gh_game_init_state *init=enemy->entry.b.init;gh_actor_model *model=&enemy->entry.initialize.model.model;
 uint8_t *p=enemy->entry.object.view.bytes,*pl=player->view.bytes;
 uint8_t saved[0x1978],saved_player[GH_TITLE_PLAYER_BYTES],saved_body[0x70],gives[5][0x70],geometry[5][GH_COLLISION_RECORD_BYTES];
 gh_hitarea_object *body=&enemy->hitareas.units[0];const gh_actor_motion motion=enemy->motion.motion;
 const gh_object_view resource=enemy->entry.resource;gh_actor_model *identity=model->native_identity;
 const uint8_t published=enemy->entry.published;uint8_t heat[sizeof(init->heat)];
 const struct gh_motion_ik_globals *blend=model->blend_globals;
 const struct gh_actor_motion *motion_owner=model->motion_owner;
 uint8_t *parts=malloc(model->part_count*0x220);CHECK(parts);
 for(unsigned i=0;i<model->part_count;i++)memcpy(parts+i*0x220,model->parts[i].bytes,0x220);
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
 const int md4=enemy->entry.request.dependency_kind==0x202;
 CHECK(!md4||enemy->entry.initialize.model.occurrence==4);
 if(md4){
  const uint32_t mt=word(resource.bytes+0x3ac),seq=word(resource.bytes+0x3b0);
  const gh_actor_motion_bindings *binding=&enemy->motion.motion.b;
  memcpy(p+0x2f4,&(uint32_t){0x7000},4);memset(p+0x6ec,0,4);
  for(unsigned mirror=0;mirror<2;++mirror){
   p[0x17c3]=(uint8_t)mirror;
   CHECK(gh_actor_motion_parameters_supported(binding,mt,seq,0x40000000,2,2*mirror)&&
     gh_actor_motion_seek_start_for_motion(binding,mt,seq,0x40000000,2,2*mirror)&&
     !gh_actor_motion_parameters_supported(binding,mt,seq+4,0x40000000,2,2*mirror)&&
     !gh_actor_motion_parameters_supported(binding,mt+4,seq,0x40000000,2,2*mirror)&&
     !gh_actor_motion_parameters_supported(binding,mt,seq,0x40000000,3,2*mirror)&&
     !gh_actor_motion_parameters_supported(binding,mt,seq,0x40000000,2,2*!mirror)&&
     !gh_actor_motion_parameters_supported(binding,mt,seq,0x3f800000,2,2*mirror));
   gh_actor_motion_bindings stale=*binding;stale.resource_bytes--;
   CHECK(!gh_actor_motion_parameters_supported(&stale,mt,seq,0x40000000,2,2*mirror));
  }
  for(unsigned level=1;level<=2;level++)for(size_t row=0x370;row<=0x388;row+=8)
  for(unsigned pursuing=0;pursuing<=1;pursuing++){
   if(!pursuing&&row<0x380)continue;
   memcpy(p,saved,sizeof(saved));enemy->motion.motion=motion;
   model->blend_globals=blend;model->motion_owner=motion_owner;
   for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+i*0x220,0x220);
   /* Use the live hitarea owner and MD4 invocation, substituting the
    * retained Give12 parameters for the preceding Square contact. */
   gh_actor_motion *m=&enemy->motion.motion;
   memcpy(pl+0x5e8,&(uint32_t){29},4);memset(init->heat+4,0,4);init->heat[0x10]=0;
   memcpy(p+0x2f4,&(uint32_t){0x0102},4);memset(p+0x54a,0,6);
   memcpy(p+0x16d0,&(uint32_t){pursuing?0x24200002:0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
   memcpy(p+0x1644,&(uint32_t){0x04000000},4);memset(p+0x17a4,0,12);
   memcpy(p+0x17b4,&(uint32_t){12},4);memset(p+0x770,0,4);memset(p+0x1734,0,4);
   memset(p+0x1740,0,4);memset(p+0x6ec,0,4);p[0x17c3]=0;
   gh_actor_motion_call land={0};
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&land,m,&m->b,
     word(resource.bytes+row),word(resource.bytes+row+4),0,5,0,1)&&
     !gh_actor_motion_call_step_002a8578(&land)&&land.complete);
   const float sample=pursuing?16:15;
   p[0x2f6]=1;memcpy(p+0x430,&sample,4);memcpy(p+0x444,&(float){1},4);
   memcpy(p+0x3a8,&(float){1},4);int ended;
   CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
     death_half(p+0x3ac)==(row>=0x380?0x208:8)&&m->sequence_time==sample&&word(p+0x430)==(pursuing?0x41880000u:0x41800000u));
   const gh_actor_motion issued=*m;uint8_t landed[sizeof(saved)],before[sizeof(saved)];
   memcpy(landed,p,sizeof(landed));
   for(unsigned bad=pursuing?10:13;;--bad){
    *m=issued;memcpy(p,landed,sizeof(landed));init->random=random;
    memcpy(body->bytes+0x46,&(uint16_t){0x12},2);memcpy(body->bytes+0x4c,&(uint32_t){bad==1?11:12},4);
    if(bad==2)m->original_call.release_previous=0;
    if(bad==3)m->sequence_time++;
    if(bad==4)m->original_call.candidate_offset++;
    if(bad==5)m->b.borrowed_resource_handle=1;
    if(bad==6)p[0x3ad]^=2;
    /* SEQ208 permits both pursuit states. A different behavior bit,
     * a live weapon or a stale resource must reject before debit. */
    if (bad == 7)
      p[0x16d3] ^= row < 0x380 ? 0x20 : 0x04;
    if (bad == 11)
      p[0x6f0] = 1;
    if (bad == 12)
      p[0x708] = 1;
    if (bad == 13)
      ++enemy->entry.resource.source.generation;
    if(bad==10)m->sequence_offset=m->original_call.candidate_offset=word(resource.bytes+(row^8u)+4);
    gh_title_player_view copy=player->view;
    memcpy(before,p,sizeof(before));gh_game_mt expected=random;uint32_t draw;
    gh_enemy202_hit_call hit={0};
    gh_actor_motion_status rc=gh_enemy202_hit_0020a178(&hit,enemy,bad==8?&copy:&player->view,bad==9?3:level,&pc);
    if(bad==13)enemy->entry.resource=resource;
    if(bad){
     CHECK(rc&&pc&&!hit.phase&&!memcmp(p,before,sizeof(before))&&!memcmp(&init->random,&expected,sizeof(expected)));
     continue;
    }
    if(rc)fprintf(stderr,"MD4 landed Give12 status%d pc%08X phase%u\n",rc,pc,hit.phase);
    CHECK(!rc&&!pc&&hit.phase==5&&hit.reacted&&!death_half(p+0x54a)&&word(p+0x2f4)==0x0701&&
      !word(p+0x17ac)&&word(p+0x17a4)==12&&word(p+0x17a8)==12&&word(p+0x17b4)==12&&
      !gh_game_mt_next_0030f348(&expected,&draw)&&!memcmp(&expected,&init->random,sizeof(expected)));
    memcpy(before,p,sizeof(before));
    CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player->view,level,&pc)&&!memcmp(before,p,sizeof(before))&&
      !memcmp(&expected,&init->random,sizeof(expected))&&word(room->active+0x1610)==defeats);
    break;
   }
  }
  memcpy(pl+0x5e8,&(uint32_t){13},4);
 }
 const int md0=enemy->entry.request.dependency_kind==0x200;
 for(unsigned rank=1;rank<=((md0||md4)?2u:1u);rank++)
 for(unsigned pose=0;pose<2;pose++)for(unsigned test=0;test<(md4?17u:13u);test++){
  if(rank==2&&md4&&(test==11||test==12||test>=15))continue;
  const int live=md4&&(test==11||test==12);
  const int orthogonal=md4?test>=13:test>=11;
  memcpy(p,saved,sizeof(saved));memcpy(body->bytes,take,sizeof(take));enemy->motion.motion=motion;
  enemy->entry.resource=resource;enemy->entry.published=published;model->native_identity=identity;
  model->blend_globals=blend;model->motion_owner=motion_owner;
  for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+i*0x220,0x220);
  init->random=random;memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;memset(init->heat+4,0,4);
  memcpy(p+0x2f4,&(uint32_t){pose?0x00011500:0x00010000},4);
  const uint16_t hp=live?74:test==1?6:rank==2?2:1;
  memcpy(p+0x54a,&hp,2);memset(p+0x54c,0,4);memset(p+0x3ac,0,2);
  memcpy(p+0x16d0,&(uint32_t){0x04200402},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
  memset(p+0x770,0,4);memset(p+0x1734,0,4);memset(p+0x1740,0,4);memset(p+0x17ca,0,2);
  p[0x17b9]=enemy->entry.request.dependency_kind==0x200?1:0;p[0x17ba]=p[0x17bb]=p[0x17bc]=p[0x17bd]=1;
  if(live||orthogonal)memcpy(p+0x3ac,&(uint16_t){test&1u?0x80:0x880},2);
  if(rank==2&&pose)memcpy(p+0x16d4,&(uint32_t){0x08000400},4);
  if(live){memset(p+0x17cc,0,4);p[0x17bf]=0;p[0x17c1]=0;}
  if(test==2)model->native_identity=NULL;
  if(test==3)enemy->entry.resource.file_extent_known=0;
  if(test==4)memcpy(body->bytes+0x4c,&(uint32_t){5},4);
  if(test==5)memcpy(body->bytes+0x40,&(uint32_t){1},4);
  if(test==6)memcpy(body->bytes+0x60,&(uint32_t){1},4);
  if(test==7)memcpy(p+0x3ac,&(uint16_t){8},2);
  if(test==8)memcpy(p+0x16d0,&(uint32_t){word(p+0x16d0)|0x20u},4);
  if(test==9)memcpy(p+0x16d4,&(uint32_t){word(p+0x16d4)|0x40u},4);
  if(md4&&test>=15){
   /* Published Give07 in 6900. CAC8's check precedes kind 1 and the
    * separate B1C0 reset. The expired arm does neither. */
   const float timer=test==15?15.0f:0.0f;
   const uint8_t *boot=enemy->entry.b.boot_elf;const size_t boot_size=enemy->entry.b.boot_elf_bytes;
   enemy->entry.b.boot_elf=elf;enemy->entry.b.boot_elf_bytes=elf_size;
   memcpy(p+0x54a,&(uint16_t){47},2);memset(p+0x3ac,0,2);memset(p+0x760,0,4);
   memcpy(p+0x2f4,&(uint32_t){0x01016900},4);memcpy(p+0x173c,&timer,4);
   memcpy(p+0x16d0,&(uint32_t){0x04202402},4);memset(p+0x104,0,4);
   memcpy(enemy->entry.object.view.alias_f0,(float[3]){0},12);
   memcpy(player->view.alias_f0,(float[3]){0,0,pose?-1:1},12);
   opening_counter_sound cue={.model=model,.actor=&enemy->entry.object.view};
   enemy->motion.motion.b.sound=opening_counter_cue;enemy->motion.motion.b.sound_context=&cue;
   gh_enemy202_hit_call retry={0};gh_game_mt expected=random;uint32_t draw;
   const gh_actor_motion_status rc=gh_enemy202_hit_0020a178(&retry,enemy,&player->view,2,&pc);
   if(pose){
    CHECK(rc&&pc==0x20b05c&&!cue.attempts&&death_half(p+0x54a)==41);
   }else if(timer>0){
    CHECK(rc&&pc==0x2cba48&&cue.attempts==1&&death_half(p+0x54a)==47&&word(p+0x2f4)==0x01006900&&
     !gh_game_mt_next_0030f348(&expected,&draw)&&!memcmp(&expected,&init->random,sizeof(expected)));
    CHECK(!gh_enemy202_hit_0020a178(&retry,enemy,&player->view,2,&pc)&&!pc&&retry.phase==5&&cue.attempts==2&&
     !gh_game_mt_next_0030f348(&expected,&draw)&&p[0x17bf]==draw%3&&word(p+0x17c4)==UINT32_MAX&&!death_half(p+0x17c8));
   }else CHECK(!rc&&!pc&&retry.phase==5&&retry.reacted&&!cue.attempts&&word(p+0x2f4)==0x6f00&&death_half(p+0x54a)==47);
   CHECK(!memcmp(&expected,&init->random,sizeof(expected))&&!memcmp(p+0x173c,&timer,4)&&word(room->active+0x1610)==defeats);
   enemy->entry.b.boot_elf=boot;enemy->entry.b.boot_elf_bytes=boot_size;
   memcpy(player->view.alias_f0,xyz,12);continue;
  }
  gh_title_player_view copied=player->view;const gh_title_player_view *consumer=test==10?&copied:&player->view;
  gh_enemy202_hit_call call={0};const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,consumer,rank,&pc);
  if(test>=2&&test<=10){CHECK(status&&word(p+0x2f4)!=(uint32_t)2&&!memcmp(&random,&init->random,sizeof(random)));continue;}
  if(live){
   if(status)fprintf(stderr,"MD4 live Square pose%u test%u status%d pc%08X phase%u\n",pose,test,status,pc,call.phase);
   gh_game_mt expected=random;uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!status&&!pc&&call.phase==5&&call.reacted&&death_half(p+0x54a)==68&&word(p+0x17ac)==74&&
     word(p+0x17b4)==6&&word(p+0x2f4)==1&&p[0x17bf]==1&&!memcmp(&expected,&init->random,sizeof(expected))&&
     word(room->active+0x1610)==defeats);
   uint8_t after[sizeof(saved)];memcpy(after,p,sizeof(saved));
   CHECK(!gh_enemy202_hit_0020a178(&call,enemy,consumer,1,&pc)&&!memcmp(after,p,sizeof(saved))&&!memcmp(&expected,&init->random,sizeof(expected)));
   const uint32_t old_stun=word(p+0x5b4);
   CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(p+0x5b4)==old_stun+10&&word(p+0x5b8)==0x42b40000&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   call.phase=9;for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!gh_enemy202_impact_00271810(&call,enemy,consumer,&pc)&&!pc&&call.phase==10&&
     call.impact.bank==0x58&&call.impact.index==0x10&&!memcmp(&expected,&init->random,sizeof(expected)));
   const gh_enemy202_hit_call impact=call;
   CHECK(!gh_enemy202_impact_00271810(&call,enemy,consumer,&pc)&&!memcmp(&impact,&call,sizeof(impact))&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   enemy->motion.motion.b.sound=record_stamp19_attack_sound;enemy->motion.motion.b.sound_context=enemy;
   memset(pl+0x698,0,4); /* Explicit original NULL auxiliary fixture branch. */
   /* The published hit can outlive its producer position. Exercise the
    * actual frontal branch on known room street terrain, not the factory's
    * initial part-center staging point (which selected the rear branch). */
   memcpy(enemy->entry.object.view.alias_f0,(float[]){-12,0,-20},12);
   memcpy(player->view.alias_f0,(float[]){-12,0,-19},12);memset(p+0x104,0,4);
   gh_enemy202_move move={0};
   CHECK(!gh_enemy202_move_bind_navigation(&move,navigation)&&!gh_enemy202_move_bind_opacity(&move,opacity)&&
     !gh_enemy202_move_bind_player_aux_698(&move,NULL));
   move.stage=8;
   uint32_t select;CHECK(!gh_game_mt_next_0030f348(&expected,&select));
   const gh_actor_motion_status moved=gh_enemy202_move_00208be0(&move,enemy,consumer,elf,elf_size);
   if(moved)fprintf(stderr,"MD4 Square Move pose%u test%u status%d pc%08X phase%u\n",pose,test,moved,move.frontier,move.state1_phase);
   CHECK(!moved&&move.original_returned&&move.pending_ai_pc==0x24c3c8&&p[0x2f6]==1&&
     move.reaction_resource_offset==((select&1u)?0x774u:0x77cu)&&move.substate67_motion.complete&&
     move.substate67_motion.release_previous&&move.substate67_motion.blend_frames==2&&
     !move.substate67_motion.start_frame_bits&&!move.substate67_motion.flags&&
     enemy->motion.motion.motion.offset==word(resource.bytes+move.reaction_resource_offset)&&
     enemy->motion.motion.sequence_offset==word(resource.bytes+move.reaction_resource_offset+4)&&
     word(p+0x430)==0x3f800000&&death_half(p+0x54a)==68&&!memcmp(&expected,&init->random,sizeof(expected)));
   continue;
  }
  if(status)fprintf(stderr,"registered Square lethal dep%X pose%u test%u status%d pc%08X phase%u\n",word(p+0x564),pose,test,status,pc,call.phase);
  CHECK(!status&&!pc&&call.phase==5&&call.reacted&&word(p+0x2f4)==2&&!death_half(p+0x54a)&&
    word(p+0x17ac)==hp&&word(p+0x17b4)==6&&!memcmp(&random,&init->random,sizeof(random))&&
    word(room->active+0x1610)==defeats);
  uint8_t after[sizeof(saved)];memcpy(after,p,sizeof(saved));
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,consumer,rank,&pc)&&!memcmp(after,p,sizeof(saved))&&
    !memcmp(&random,&init->random,sizeof(random))&&word(room->active+0x1610)==defeats);
 }
 memcpy(p,saved,sizeof(saved));memcpy(pl,saved_player,sizeof(saved_player));memcpy(body->bytes,saved_body,body->size);
 for(unsigned i=0;i<5;i++){memcpy(give[i].bytes,gives[i],give[i].size);memcpy(shapes[i].record,geometry[i],sizeof(geometry[i]));}
 enemy->motion.motion=motion;enemy->entry.resource=resource;enemy->entry.published=published;model->native_identity=identity;
 model->blend_globals=blend;model->motion_owner=motion_owner;
 for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+i*0x220,0x220);free(parts);
 init->random=random;memcpy(init->heat,heat,sizeof(heat));
 printf("PASS real registered dep%X PL00 skill13 Give7/6 ledger, HP1/6->0 SEQ0/80/880 ->original20BB9C state2 without probes/MT/early room credit,2 poses/retry and9 owner/resource/payload/SEQ/status/source negatives\n",word(p+0x564));
 if(md4)puts("PASS real MD4 Give7/6 SEQ80/880 live HP74->68, two probeMT, stun+10/noMT, impact58:10/threeMT/retry, original24C3C8 registered774/77C C1+bit8 fullMove pose/root/camera and one selectMT; no early room credit");
 return 0;
}
