#include "game_actor_sequence.h"
#include "registered_landed_take_fixture.inc"

/* third-roll147: grounded slide. third-roll151: the next contact is
 * sampled at frame 3 of the real EM04 MD2 knockdown. */
static int check_r103_reaction_clip(gh_enemy_ems *owner,const gh_enemy_actor_bindings *bindings,unsigned stamp,int stage,size_t getup)
{
 const int fall=stage!=0,landed=stage==2,airborne=stage==1;
 gh_game_init_state *init=bindings->entry.init;gh_game_title_player *actor=NULL;gh_enemy_ems_live live={0};uint32_t handle,pc=0;
 CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
  !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;gh_actor_motion *m=&enemy->motion.motion;
 const unsigned md=stamp<4?0:stamp<6?2:1;
 const int ordinary=md!=2;
 CHECK(entry->request.object_kind==0x204&&entry->request.dependency_kind==(md==2?0x20a:md?0x203:0x200)&&
  entry->initialize.model.occurrence==md&&gh_enemy_entry_model_has_registered_resource(live.model));
 uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size),*bound=malloc(actor->view.size);gh_actor_motion *old=malloc(sizeof(*old));CHECK(saved&&bound&&old);
 memcpy(saved,p,actor->view.size);*old=*m;const gh_actor_motion *old_owner=live.model->motion_owner;
 gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t packet[0x64];memcpy(packet,body->bytes,sizeof(packet));
 gh_title_player_view *old_source=init->hitarea_native->last_hit_actors[body->index];gh_game_mt random=init->random;
 gh_object_view resource=entry->resource;gh_enemy_request request=entry->request;
 uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));
 uint8_t *parts=ordinary?malloc((size_t)live.model->part_count*0x220):NULL;
 CHECK(entry->b.effects&&(!ordinary||parts));
 if(parts)for(unsigned i=0;i<live.model->part_count;i++)memcpy(parts+i*0x220,live.model->parts[i].bytes,0x220);
 m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
 if(ordinary){
  CHECK(airborne&&!getup);
  memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
 }else{
  memcpy(p+0x2f4,&(uint32_t){0x00071900},4);
  gh_actor_motion_call bind={0};CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,
   word(resource.bytes+0x9a8),word(resource.bytes+0x9ac),0,2,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  CHECK(m->motion.offset==0x35e4c0&&m->sequence_offset==0x35f740);
  memcpy(p+0x430,&(float){14},4);memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
  CHECK(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&(word(p+0x3ac)&0xffffu)==8);
 }
 uint32_t seeds[2]={1,2},high_seeds[2]={0};
 if(fall){
  CHECK(p[0x17b8]==1&&!p[0x17c3]);
  memcpy(p+0x2f4,&(uint32_t){0x0701},4);
  const unsigned row=ordinary?0x5e0:0xabc;
  gh_actor_motion_call next={0};
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&next,m,&m->b,
   word(resource.bytes+row),word(resource.bytes+row+4),0,5,0,1));
  CHECK(!gh_actor_motion_call_step_002a8578(&next)&&next.complete);
  CHECK(m->motion.offset==(ordinary?0x2a1400:0x385e00)&&m->sequence_offset==(ordinary?0x2a2d80:0x387940)&&m->original_call.release_previous);
  p[0x2f6]=1;
  if(ordinary){
   int ended;memcpy(p+0x430,&(float){2},4);
   CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
    !ended&&word(p+0x430)==0x40400000&&(word(p+0x3ac)&0xffffu)==4);
  }else if(airborne){
   int ended=0;memcpy(p+0x430,&(float){2},4);
   CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
    !ended&&m->sequence_time==2&&word(p+0x430)==0x40400000&&(word(p+0x3ac)&0xffffu)==4);
  }else{
   memcpy(p+0x430,&(float){3},4);
   CHECK(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&(word(p+0x3ac)&0xffffu)==4);
  }
  if(landed){
   memcpy(p+0x430,&(float){49},4);
   CHECK(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    (word(p+0x3ac)&0xffffu)==0x218);
  }
  if(getup){
   /* At contact, the previous Step sampled 9 and advanced +430 to 10.
    * Read the flags from the actual C1 pair before publishing the Give. */
   memcpy(p+0x2f4,&(uint32_t){0x0d01},4);
   gh_actor_motion_call rise={0};
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&rise,m,&m->b,
    word(resource.bytes+getup),word(resource.bytes+getup+4),0,10,0,1)&&
    !gh_actor_motion_call_step_002a8578(&rise)&&rise.complete&&m->original_call.release_previous);
   if(getup==0xb14)CHECK(m->motion.offset==0x39c900&&m->sequence_offset==0x39ec00);
   p[0x2f6]=1;memcpy(p+0x430,&(float){9},4);
   int ended;
   CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
    !ended&&word(p+0x430)==0x41200000&&(word(p+0x3ac)&0xffffu)==(getup==0xb0c?8u:0x208u));
  }
  /* 20DB40 or 20B630: select both outcomes independently of the call. */
  unsigned found=0;
  for(unsigned seed=1;seed<=1024&&found!=3;seed++){
   gh_game_mt candidate;uint32_t draw;
   gh_game_mt_seed_0030f2b0(&candidate,seed);CHECK(!gh_game_mt_next_0030f348(&candidate,&draw));
   unsigned recover=landed?!(draw&7u):draw%6u==0;seeds[recover]=seed;found|=1u<<recover;
  }
  CHECK(found==3);
  if(landed&&!getup){
   /* Force a miss on the first roll. Only 20B668 may recover here. */
   for(unsigned seed=1;seed<=1024&&(!high_seeds[0]||!high_seeds[1]);seed++){
    gh_game_mt candidate;uint32_t first,second;
    gh_game_mt_seed_0030f2b0(&candidate,seed);
    CHECK(!gh_game_mt_next_0030f348(&candidate,&first)&&!gh_game_mt_next_0030f348(&candidate,&second));
    if(first&7u)high_seeds[second%3u==0]=seed;
   }
   CHECK(high_seeds[0]&&high_seeds[1]);
  }
 }
 memcpy(bound,p,actor->view.size);gh_actor_motion canonical=*m;
 gh_game_title_player player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x00010b00},4);memcpy(raw+0x5e8,&(uint32_t){29},4);
 for(unsigned rank=1;rank<=(fall&&!getup&&!ordinary?3u:fall?2u:1u);++rank)
 for(unsigned repeat=0;repeat<=(unsigned)((landed&&!getup)||(airborne&&rank==3));++repeat)
 for(unsigned trial=0;trial<(ordinary?25u:getup?24u:rank==3?24u:fall?22u:16u);trial++){
  const unsigned initial_hp=ordinary?50u:repeat?(airborne?11u:4u):getup?28u:landed?124u:fall?136u:148u;
  memcpy(p,bound,actor->view.size);*m=canonical;entry->resource=resource;entry->request=request;entry->published=1;
  memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;live.model->motion_owner=m;
  memcpy(p+0x548,&(uint32_t){(initial_hp<<16)|148u},4);memset(p+0x54c,0,4);
  memcpy(p+0x16d0,&(uint32_t){getup?0x04200082:repeat&&landed?0x04201082:fall?0x04201002:0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
  p[0x17b9]=md==0;p[0x17ba]=p[0x17bc]=ordinary;p[0x17bb]=p[0x17bd]=1;
  memset(p+0x17cc,0,4);memset(p+0x1734,0,4);memset(p+0x1740,0,4);memset(p+0x6ec,0,4);
  memcpy(body->bytes,packet,sizeof(packet));memcpy(body->bytes+0x46,&(uint16_t){0x12},2);memcpy(body->bytes+0x44,&(uint16_t){10},2);
  memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x4c,&(uint32_t){12},4);memcpy(body->bytes+0x60,&(uint32_t){3},4);
  init->hitarea_native->last_hit_actors[body->index]=&player.view;
  if(trial==3)entry->published=0;
  if(trial==4)++entry->resource.source.generation;
  if(trial==5)m->sequence_offset++;
  if(trial==6)m->original_call.release_previous=0;
  if(trial==7)m->blend_frames=3;
  if(trial==8)m->flags=2;
  if(trial==9)memcpy(body->bytes+0x4c,&(uint32_t){11},4);
  if(trial==10)memcpy(body->bytes+0x44,&(uint16_t){11},2);
  if(trial==11)memcpy(body->bytes+0x60,&(uint32_t){1},4);
  if(trial==12)p[0x2f6]=fall?2:5;
  if(trial==13)m->b.resource++;
  if(trial==14)entry->initialize.model.occurrence=md==1?0:1;
  if(trial==16)p[getup?0x17b9:0x17b8]=2;
  if(trial==17)p[0x17c3]=1;
  if(trial==18)m->original_call.blend_frames=2;
  if(trial==19)memcpy(p+0x3ac,&(uint16_t){getup==0xb0c?0x208:8},2);
  if(trial==20)m->motion.offset=m->original_call.motion_offset=word(resource.bytes+(ordinary?0x5e8:0x9a8));
  if(trial==21)m->b.borrowed_resource_handle=1;
  if(rank==3&&trial==22)m->sequence_time+=1;
  if(rank==3&&trial==23)m->sequence_pending=1;
  if(rank!=3&&trial==22)m->sequence_offset=m->original_call.candidate_offset=word(resource.bytes+(ordinary?0x5ec:getup==0xb14?0xb08:0xb18));
  if(rank!=3&&trial==23){if(ordinary)m->sequence_time+=1;else p[0x16d0]^=0x80;}
  if(trial==24){m->sequence_time=34;memcpy(p+0x41c,&m->sequence_time,4);}
  gh_game_mt_seed_0030f2b0(&init->random,(rank==3&&landed?high_seeds:seeds)[trial==1||trial==2||trial==15]);gh_game_mt expected=init->random;uint32_t draw;
  if(trial==2)memcpy(p+0x17cc,&(float){1},4);
  if(trial==15)memcpy(p+0x17cc,&(uint32_t){0x7fc00000},4);
  gh_enemy202_hit_call call={0};gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player.view,rank,&pc);
  if(ordinary&&status&&trial<3)fprintf(stderr,"arena fall %u rank%u pc%08X phase%u\n",stamp,rank,pc,call.phase);
  if(getup&&!trial&&status)fprintf(stderr,"MD2 getup %zX rank%u pc%08X phase%u\n",getup,rank,pc,call.phase);
  if(trial==15&&landed){
   CHECK(status&&pc==0x20a178&&!call.phase&&!memcmp(&expected,&init->random,sizeof(expected))&&
    (word(p+0x548)>>16)==initial_hp);
   memset(p+0x17cc,0,4);status=gh_enemy202_hit_0020a178(&call,enemy,&player.view,rank,&pc);
  }else if(trial==15){
   CHECK(status&&pc==0x26f1d8&&!memcmp(&expected,&init->random,sizeof(expected))&&call.phase==3&&
    (word(p+0x548)>>16)==(initial_hp>12?initial_hp-12:0));
   memset(p+0x17cc,0,4);
   if(ordinary)for(unsigned k=0;k<2;k++){
    const size_t field=k?0x17ac:0x17b4;
    p[field]^=1;
    CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player.view,rank,&pc)&&pc==0x20a7e0&&
     call.phase==3&&(word(p+0x548)>>16)==initial_hp-12&&!memcmp(&expected,&init->random,sizeof(expected)));
    p[field]^=1;
   }
   status=gh_enemy202_hit_0020a178(&call,enemy,&player.view,rank,&pc);
  }
  if(trial>=3&&trial!=15){
   CHECK(status&&pc&&!memcmp(&expected,&init->random,sizeof(expected)));
   if(getup)CHECK(!call.phase&&(word(p+0x548)>>16)==initial_hp);
   entry->initialize.model.occurrence=md;continue;
  }
  if(rank==3&&landed)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  if(!airborne||trial!=2)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  CHECK(!status&&!pc&&call.phase==5&&!memcmp(&expected,&init->random,sizeof(expected)));
  const int recovered=trial==1||trial==15;
  CHECK(word(p+0x2f4)==(airborne?(recovered?0x0901u:0x00010701u):(recovered?0x1401u:0x0701u))&&
   word(p+0x17ac)==initial_hp&&word(p+0x17b4)==12&&(word(p+0x548)>>16)==(recovered?initial_hp:repeat?0u:initial_hp-12)&&
   call.reacted==!recovered&&!memcmp(m,&canonical,sizeof(canonical)));
  if(recovered)CHECK(word(p+0x54c)==(airborne?0x40000000u:0x40a00000u)&&word(p+0x17c4)==UINT32_MAX&&
   !(word(p+0x17c8)&0xffffu)&&!p[airborne?0x1867:0x1866]);
  gh_game_mt done=init->random;CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player.view,rank,&pc)&&!memcmp(&done,&init->random,sizeof(done)));
  if(!recovered){
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
   call.phase=9;for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player.view,&pc)&&call.phase==10&&!memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player.view,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
 }
 if(landed&&!getup){
  puts("PASS MD2 repeated grounded Take, retained get-up bit, HP4 to zero or restored, retry and refusal cases");
  /* The overlap at 12 and the last 208-only sample at 34 can both
   * select 259A88 with the same 253DE8 invocation still bound. */
  const uint32_t old_score=word(entry->b.save.bytes+0x1c);
  memcpy(entry->b.save.bytes+0x1c,&(uint16_t){1000},2);
  memcpy(p,bound,actor->view.size);*m=canonical;entry->resource=resource;
  entry->request=request;entry->published=1;live.model->motion_owner=m;
  unsigned land_sounds=0;m->b.sound=r103_multiclock_sound;m->b.sound_context=&land_sounds;
  for(unsigned i=0;i<4;++i){
   const int late=i&1,critical=i>=2;
   if(i){memcpy(p,bound,actor->view.size);*m=canonical;}
   const unsigned hp=critical?64u:late?4u:76u;
   const unsigned debit=critical?24u:12u;
   if(critical)memcpy(entry->b.save.bytes+0x1c,&(uint16_t){3048},2);
   memcpy(p+0x430,&(float){late?34:12},4);
   CHECK(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    (word(p+0x3ac)&0xffffu)==(late?0x208:0x20c)&&land_sounds);
   memcpy(p+0x430,&(float){late?35:13},4);
   memcpy(p+0x2f4,&(uint32_t){0x1401},4);memcpy(p+0x548,&(uint32_t){(hp<<16)|148u},4);
   memcpy(p+0x17ac,&(uint32_t){hp+debit},4);memcpy(p+0x17b4,&debit,4);
   memcpy(p+0x54c,&(float){5},4);memset(p+0x5f0,0,4);memset(p+0x17cc,0,4);
   memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
   memcpy(bound,p,actor->view.size);canonical=*m;
   for(unsigned bad=0;bad<9;++bad){
    memcpy(p,bound,actor->view.size);*m=canonical;entry->resource=resource;
    if(bad==0)m->original_call.release_previous=0;
    if(bad==1)m->original_call.blend_frames++;
    if(bad==2)entry->resource.source.generation++;
    if(bad==3)m->b.borrowed_resource_handle=1;
    if(bad==4)p[0x5f0]=1;
    if(bad==5)p[0x17ac]++;
    if(bad==6)p[0x17b4]++;
    if(bad==7)memcpy(p+0x3ac,&(uint16_t){0x200},2);
    gh_enemy202_move move={.stage=8};gh_game_mt expected=init->random;
    const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player.view,
     entry->b.boot_elf,entry->b.boot_elf_bytes);
    if(bad<8){
     CHECK(status&&move.frontier==0x24c0f0&&!move.state1_phase&&
      !memcmp(&expected,&init->random,sizeof(expected)));
     continue;
    }
    uint32_t mirror;CHECK(!gh_game_mt_next_0030f348(&expected,&mirror));
    CHECK(status&&move.frontier==0x26ef60&&move.substate67_stage==8);
    const gh_game_camera identity=init->camera;gh_game_camera *active=init->active_camera;
    gh_game_pl_camera camera={0};
    CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
    init->active_camera=camera.identity;
    memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
    gh_object_opacity_environment opacity={init,&camera,&player.view,1};
    CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
    CHECK(!gh_enemy202_move_00208be0(&move,enemy,&player.view,entry->b.boot_elf,entry->b.boot_elf_bytes)&&
     move.original_returned&&word(p+0x2f4)==0x00011401u);
    init->active_camera=active;init->camera=identity;
    CHECK(m->original_call.complete&&m->original_call.release_previous&&m->original_call.blend_frames==3&&
     m->motion.offset==word(resource.bytes+0xb2c)&&m->sequence_offset==word(resource.bytes+0xb30)&&
     p[0x17c3]==(mirror&1)&&m->flags==2*p[0x17c3]&&!memcmp(&expected,&init->random,sizeof(expected)));
   }
  }
  memcpy(entry->b.save.bytes+0x1c,&old_score,4);
  puts("PASS R103 MD2 ABC normal and critical samples 12/34, SEQ20C/208, flip B2C, mirror, camera retry and eight refusals each");
 }
 if(!stage){
  /* The hit lands before the grab's first cue. Use the real C5C call
   * and both sides of the alternating 26A338 rotation. */
  memcpy(p,saved,actor->view.size);*m=canonical;live.model->motion_owner=m;
  entry->resource=resource;entry->request=request;entry->published=1;entry->initialize.model.occurrence=2;
  gh_actor_motion_call bind={0};p[0x17c3]=0;memcpy(p+0x2f4,&(uint32_t){0x4b00},4);
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(resource.bytes+0xc5c),
    word(resource.bytes+0xc60),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  memcpy(p+0x2f4,&(uint32_t){0x00014b00},4);memcpy(p+0x430,&(float){2},4);
  memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
  int grab_end=0;
  CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&grab_end,&pc)&&!grab_end&&
    !(word(p+0x3ac)&0xffffu)&&m->sequence_time==2&&word(p+0x430)==0x40400000u);
  memcpy(p+0x548,&(uint32_t){0x00490094},4);memset(p+0x54c,0,4);
  memcpy(p+0x16d0,&(uint32_t){0x04a00002},4);memcpy(p+0x16d4,&(uint32_t){0x08000400},4);
  p[0x17b9]=p[0x17ba]=p[0x17bc]=0;p[0x17bb]=p[0x17bd]=1;
  memset(p+0x17cc,0,4);memset(p+0x1734,0,4);memset(p+0x1740,0,4);memset(p+0x6ec,0,4);
  memcpy(bound,p,actor->view.size);canonical=*m;
  for(unsigned trial=0;trial<13;++trial){
   memcpy(p,bound,actor->view.size);*m=canonical;entry->resource=resource;
   memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
   const unsigned parity=trial&1,damage=trial==1?3:trial==10||trial==11?6:4;
   const unsigned hp=damage==6?23:73;
   memcpy(raw+0x5e8,&(uint32_t){damage==6?13:damage==3?0:4},4);
   memcpy(p+0x54a,&hp,2);
   p[0x1700]=(uint8_t)parity;memset(p+0x16fc,0,4);
   memcpy(body->bytes,packet,sizeof(packet));memcpy(body->bytes+0x46,&(uint16_t){7},2);
   memcpy(body->bytes+0x44,&(uint16_t){trial==10||trial==12?10:100},2);memset(body->bytes+0x40,0,4);
   memcpy(body->bytes+0x4c,&damage,4);memcpy(body->bytes+0x60,&(uint32_t){3},4);
   init->hitarea_native->last_hit_actors[body->index]=&player.view;
   if(trial==2)++entry->resource.source.generation;
   if(trial==3)m->original_call.release_previous=0;
   if(trial==4)m->original_call.candidate_offset=m->sequence_offset=word(resource.bytes+0xc64);
   if(trial==5)m->original_call.blend_frames=m->blend_frames=3;
   if(trial==6)m->b.borrowed_resource_handle=1;
   if(trial==7)p[0x17c3]=1;
   if(trial==8)body->bytes[0x44]=99;
   const unsigned rank=trial==1?1:trial==9?3:2;
   gh_game_mt expected=init->random;gh_enemy202_hit_call hit={0};
   gh_actor_motion_status result=gh_enemy202_hit_0020a178(&hit,enemy,&player.view,rank,&pc);
   if(trial>=2&&trial!=10){CHECK(result&&!hit.reacted&&!word(p+0x16fc)&&p[0x1700]==parity);continue;}
   if(result)fprintf(stderr,"MD2 grab failed trial%u status%u pc%08x phase%u\n",trial,result,pc,hit.phase);
   CHECK(!result&&hit.reacted&&hit.phase==5&&word(p+0x2f4)==0x00014b00u&&
      (word(p+0x548)>>16)==hp-damage&&word(p+0x17ac)==hp&&word(p+0x17b4)==damage&&
      word(p+0x16fc)==(parity?0x3e860a92u:0xbe860a92u)&&p[0x1700]==parity+1);
   CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player.view,rank,&pc)&&
      p[0x1700]==parity+1&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
  puts("PASS R103 MD2 C5C braced grab, rank1/2 Take 3/4/6, no reset or draw, ten refusals");
 }
 memcpy(p,saved,actor->view.size);*m=*old;live.model->motion_owner=old_owner;entry->resource=resource;entry->request=request;entry->published=1;entry->initialize.model.occurrence=md;
 memcpy(body->bytes,packet,sizeof(packet));init->hitarea_native->last_hit_actors[body->index]=old_source;init->random=random;memcpy(init->heat,heat,sizeof(heat));
 free(old);free(bound);free(saved);
 if(ordinary){
  for(unsigned i=0;i<live.model->part_count;i++)memcpy(live.model->parts[i].bytes,parts+i*0x220,0x220);
  free(parts);
  printf("PASS R103 stamp%u MD%u 5E0 sample2 ranks1/2 HP50 to38 or restored, stagger, ledger retry and 21 refusals\n",stamp,md);
  return 0;
 }
 if(getup){
  printf("PASS R103 MD2 %zX get-up frame10 ranks1/2 HP28 to16 or restored, one draw, retry and 20 refusals\n",getup);
  return 0;
 }
 puts(landed?"PASS R103 MD2 ABC sample49 SEQ218 ranks1/2: Give12 HP124 to112 or restored, grounded draw, preflight retry and 18 refusals":
  fall?"PASS R103 EM04 MD2 slide to ABC/AC0 blend5 SEQ4 ranks 1-3 Give12 136 to 124 and rank 3 lethal 11 to 0, 20DA18 recover/keep fall, stagger bypass, exact retry and 18 refusals":
  "PASS registered R103 MD2 real9A8/9AC start0 blend2 SEQ8: Give12 148to136, original grounded1MT recovery/fall/stun refusal, exact retry and12 ownership/C1/packet refusals");return 0;
}

static gh_actor_motion_status spent_b44_death_cue(void *context,const gh_motion_sound_request *cue,
 uint32_t *voice,uint32_t *pc)
{
 unsigned *calls=context;
 if(cue&&cue->sequence_owner){*voice=0;*pc=0;return GH_ACTOR_MOTION_OK;}
 CHECK(cue&&cue->actor&&cue->model&&!cue->sequence_owner&&cue->bank==1&&
   cue->program==(int16_t)((uint16_t)word(cue->actor->bytes+0x424)+8u));
 ++*calls;*voice=0;*pc=0;return GH_ACTOR_MOTION_OK;
}

/* A genuine 11->0 Take, a later airborne zero-HP Take, then
 * rank 5 Triangle on the real 25ED00 B44/C1. Saved HP must stay zero
 * even when either original grounded-counter roll would recover a live actor. */
static int check_r103_md2_spent_b44(gh_enemy_ems *owner,gh_game_init_state *init)
{
 gh_game_title_player *actor=NULL;gh_enemy_ems_live live={0};uint32_t handle,pc=0;
 CHECK(!gh_enemy_manager_get_00290868(init,4,&actor)&&actor&&
   !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *e=&enemy->entry;gh_actor_motion *m=&enemy->motion.motion;
 gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t *p=actor->view.bytes;
 const size_t n=actor->view.size;uint8_t *saved=malloc(n),*bound=malloc(n),*before=malloc(n);
 uint8_t *parts=malloc((size_t)live.model->part_count*0x220),*save=malloc(e->b.save.size);
 CHECK(saved&&bound&&before&&parts&&save);memcpy(saved,p,n);memcpy(save,e->b.save.bytes,e->b.save.size);
 for(unsigned i=0;i<live.model->part_count;i++)memcpy(parts+i*0x220,live.model->parts[i].bytes,0x220);
 const gh_actor_motion old=*m;const gh_actor_model model=*live.model;const gh_object_view resource=e->resource;
 const gh_game_mt random=init->random;const int continues=init->continue_count;
 const uint8_t deaths=init->enemies[0x53e];uint8_t heat[sizeof(init->heat)],packet[0x64],raw[GH_TITLE_PLAYER_BYTES]={0};
 memcpy(heat,init->heat,sizeof(heat));memcpy(packet,body->bytes,sizeof(packet));
 gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*previous=*source;
 gh_title_player_view player;CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x10b00},4);memcpy(raw+0x5e8,&(uint32_t){29},4);
 *source=&player;memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x44,&(uint32_t){0x0012000a},4);
 memcpy(body->bytes+0x4c,&(uint32_t){12},4);memcpy(body->bytes+0x60,&(uint32_t){3},4);
 init->heat[0x10]=0;init->continue_count=0;memcpy(e->b.save.bytes+0x1c,&(uint16_t){9000},2);e->b.save.bytes[0x1f]=1;
 unsigned rank=0;CHECK(!gh_core_save_game_level_001fa010(e->b.save,e->b.boot_elf,e->b.boot_elf_bytes,&rank)&&rank==5);
 memcpy(p+0x548,&(uint32_t){0x000b0094},4);memcpy(p+0x2f4,&(uint32_t){0x101},4);
 memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
 memset(p+0x54c,0,4);memset(p+0x1734,0,4);memset(p+0x1740,0,4);memset(p+0x17ca,0,2);
 memset(p+0x16e8,0,8);memset(p+0x17a4,0,20);memcpy(p+0x17cc,&(float){12},4);
 p[0x17b9]=p[0x17ba]=p[0x17bc]=p[0x17c3]=0;p[0x17bb]=p[0x17bd]=1;
 m->b.effect=r103_md2_release;m->b.context=e->b.effects;
 unsigned cues=0;m->b.sound=spent_b44_death_cue;m->b.sound_context=&cues;
 gh_actor_motion_call front={0};CHECK(!gh_actor_motion_call_open_parameters_002a8578(&front,m,&m->b,
   word(resource.bytes+0x9d0),word(resource.bytes+0x9d4),0,2,0,1)&&!gh_actor_motion_call_step_002a8578(&front)&&front.complete);
 p[0x2f6]=1;memset(p+0x3ac,0,2);
 gh_enemy202_hit_call lethal={0};CHECK(!gh_enemy202_hit_0020a178(&lethal,enemy,&player,rank,&pc)&&
   lethal.phase==5&&lethal.reacted&&word(p+0x2f4)==0x701&&!(word(p+0x548)>>16)&&
   word(p+0x17ac)==11&&word(p+0x17b4)==12);
 /* Original fall C1 component boundary. Its SEQ4 exposes the separate
  * airborne retake that overwrites the pre-lethal 11 before this landing. */
 memcpy(p+0x16d0,&(uint32_t){0x04201002},4);
 gh_actor_motion_call fall={0};CHECK(!gh_actor_motion_call_open_parameters_002a8578(&fall,m,&m->b,
   word(resource.bytes+0xabc),word(resource.bytes+0xac0),0,5,0,1)&&!gh_actor_motion_call_step_002a8578(&fall)&&fall.complete);
 p[0x2f6]=1;memcpy(p+0x430,&(float){3},4);memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
 int ended=0;CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
   (word(p+0x3ac)&0xffffu)==4);
 memset(p+0x54c,0,4);memset(p+0x17ca,0,2);gh_enemy202_hit_call airborne={0};
 CHECK(!gh_enemy202_hit_0020a178(&airborne,enemy,&player,rank,&pc)&&airborne.phase==5&&airborne.reacted&&
   !word(p+0x17ac)&&word(p+0x17b4)==12&&!(word(p+0x548)>>16)&&word(p+0x2f4)==0x10701);
 /* Enter the original 25ED00 component at its death selector boundary.
  * The actual dependency table and SEQ200 choose B44 without a draw. */
 memcpy(p+0x2f4,&(uint32_t){0x102},4);memcpy(p+0x16d0,&(uint32_t){0x04200002},4);
 memcpy(p+0x3ac,&(uint16_t){0x208},2);cues=0;
 gh_enemy202_move death={.stage=8,.dispatch_pc=0x25e600,.pending_ai_pc=0x25ed00,.death_phase=1,.player_aux_698_known=1};
 /* The camera is outside this component. Stop after the original death cue and first step. */
 CHECK(gh_enemy202_move_00208be0(&death,enemy,&player,e->b.boot_elf,e->b.boot_elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&
   death.frontier==0x26ef60&&death.death_phase==9&&death.substate67_stage==8&&
   death.reaction_resource_offset==0xb44&&cues==1&&word(p+0x2f4)==0x10102&&
   m->original_call.complete&&m->original_call.release_previous&&m->blend_frames==5&&!m->flags&&
   m->motion.offset==word(resource.bytes+0xb44)&&m->sequence_offset==word(resource.bytes+0xb48));
 memcpy(p+0x430,&(float){15},4);
 memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
 CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
   m->motion.frames==61&&m->sequence_time==15&&(word(p+0x3ac)&0xffffu)==0x208&&word(p+0x430)==0x41800000u);
 memset(p+0x54c,0,4);memset(p+0x17ca,0,2);memcpy(p+0x17cc,&(float){12},4);
 memcpy(bound,p,n);const gh_actor_motion issued=*m;const gh_actor_model issued_model=*live.model;
 uint8_t spent_heat[sizeof(heat)];memcpy(spent_heat,init->heat,sizeof(heat));
 const uint32_t prior_sum=word(p+0x17a4),prior_other=word(p+0x17a8);unsigned seeds[2]={0};
 for(unsigned seed=1;seed<1024&&(!seeds[0]||!seeds[1]);seed++){
   gh_game_mt probe;uint32_t first,second;gh_game_mt_seed_0030f2b0(&probe,seed);
   CHECK(!gh_game_mt_next_0030f348(&probe,&first)&&!gh_game_mt_next_0030f348(&probe,&second));
   seeds[!(first&gh_enemy_ground_counter_mask_0020b60c(e->b.boot_elf,e->b.boot_elf_bytes,0x20a))||second%3u==0]=seed;
 }
 CHECK(seeds[0]&&seeds[1]);
 for(unsigned trial=0;trial<27;trial++){
   memcpy(p,bound,n);*m=issued;*live.model=issued_model;live.model->motion_owner=m;e->resource=resource;e->published=1;
   memcpy(init->heat,spent_heat,sizeof(heat));memcpy(body->bytes+0x44,&(uint32_t){0x0012000a},4);
   memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x4c,&(uint32_t){12},4);memcpy(body->bytes+0x60,&(uint32_t){3},4);
   *source=&player;gh_title_player_view clone=player;
   if(trial==3)m->original_call.release_previous=0;if(trial==4)m->original_call.blend_frames++;
   if(trial==5)e->resource.source.generation++;if(trial==6)e->published=0;if(trial==7)m->original_call.candidate_offset++;
   if(trial==8)m->sequence_time++;if(trial==9)m->sequence_pending=1;if(trial==10)m->b.borrowed_resource_handle=1;
   if(trial==11)body->bytes[0x4c]++;if(trial==12)body->bytes[0x44]++;if(trial==13)body->bytes[0x60]=1;
   if(trial==14)*source=&clone;if(trial==15)p[0x17c3]=1;if(trial==16)p[0x16d0]^=0x80;
   if(trial==17)p[0x16d4]|=0x40;if(trial==18)p[0x2f6]=2;if(trial==19)p[0x17ac]=1;
   if(trial==20)p[0x17b4]=24;if(trial==21)memcpy(p+0x17cc,&(uint32_t){0x7fc00000},4);
   if(trial==22)m->motion.offset=m->original_call.motion_offset=word(resource.bytes+0xb3c);
   if(trial==23)p[0x3ad]^=2;if(trial==24)m->step_dt=2;if(trial==25)m->sequence_window=2;
   gh_game_mt_seed_0030f2b0(&init->random,seeds[trial==1]);gh_game_mt expected=init->random;uint32_t draw;
   if(trial==2)init->random.index=626;
   memcpy(before,p,n);gh_enemy202_hit_call hit={0};
   gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,&player,trial==26?4:rank,&pc);
   if(trial>=3){CHECK(status&&pc&&!hit.phase&&!hit.reacted&&!memcmp(p,before,n)&&
      !memcmp(&expected,&init->random,sizeof(expected))&&!memcmp(spent_heat,init->heat,sizeof(heat)));continue;}
   if(trial==2){
     CHECK(status&&pc==0x31cfe0&&hit.phase==3&&!hit.reacted&&init->random.index==626&&
       !word(p+0x17ac)&&word(p+0x17a4)==prior_sum+12&&word(p+0x17a8)==prior_other+12&&!(word(p+0x548)>>16));
     memcpy(before,p,n);m->original_call.release_previous=0;
     CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&pc==0x20a7e0&&hit.phase==3&&
       !memcmp(before,p,n)&&init->random.index==626&&!memcmp(spent_heat,init->heat,sizeof(heat)));
     m->original_call.release_previous=1;p[0x17ac]=1;memcpy(before,p,n);
     CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&pc==0x20a7e0&&hit.phase==3&&
       !memcmp(before,p,n)&&init->random.index==626);p[0x17ac]=0;
     init->random=expected;status=gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc);
   }
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!status&&!pc&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==0x701&&!(word(p+0x548)>>16)&&
     !word(p+0x17ac)&&word(p+0x17b4)==12&&word(p+0x17a4)==prior_sum+12&&word(p+0x17a8)==prior_other+12&&
     !memcmp(&expected,&init->random,sizeof(expected))&&!memcmp(spent_heat,init->heat,sizeof(heat)));
   memcpy(before,p,n);CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&!memcmp(before,p,n)&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   hit.phase=9;for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&hit.phase==10&&hit.impact.bank==0x58&&hit.impact.index==0x10&&
     !gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 CHECK(init->enemies[0x53e]==deaths);
 *source=previous;memcpy(body->bytes,packet,sizeof(packet));memcpy(init->heat,heat,sizeof(heat));init->random=random;init->continue_count=continues;
 memcpy(e->b.save.bytes,save,e->b.save.size);e->resource=resource;e->published=1;memcpy(p,saved,n);*m=old;*live.model=model;
 for(unsigned i=0;i<model.part_count;i++)memcpy(model.parts[i].bytes,parts+i*0x220,0x220);
 free(save);free(parts);free(before);free(bound);free(saved);
 puts("PASS R103 MD2 rank 5 B44 retake after 11 to 0 and airborne hit, two draws without revival, 24 refusals and retry");
 return 0;
}

static int check_r103_md2_reaction_take(gh_enemy_ems *owner,const gh_enemy_actor_bindings *bindings,int stage)
{
 CHECK(!check_r103_reaction_clip(owner,bindings,4,stage,0));
 if(stage==1)for(unsigned stamp=2;stamp<=7;stamp++)
  if(stamp!=4&&stamp!=5)CHECK(!check_r103_reaction_clip(owner,bindings,stamp,stage,0));
 if(stage==2)for(unsigned stamp=2;stamp<=7;stamp++){
  const int md2=stamp==4||stamp==5;
  for(size_t row=md2?0xb44:0x388;row>=(md2?0xb3c:0x370);row-=8)
   CHECK(!check_registered_landed_take(owner,bindings->entry.init,stamp,row));
 }
 if(stage==2)CHECK(!check_r103_md2_spent_b44(owner,bindings->entry.init));
 if(stage==2)for(size_t row=0xb04;row<=0xb14;row+=8)
  CHECK(!check_r103_reaction_clip(owner,bindings,4,stage,row));
 return 0;
}
