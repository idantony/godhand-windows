/* Native contract fixture: real registered EM0A resource and collision ledger,
 * with explicit test poses. This is not a room replay or a gate completion. */
#include "r102_registered_fall_fixture.h"
#include "r102_ordinary_long_kick_fixture.inc"
#include "r102_square_stun_fixture.h"
#include "md2_death_fixture.h"
#include "md2_square_lethal_fixture.h"
#include "entry_em0a_fixture.h"
#include "registered_md2_mirror_fixture.h"
#include "registered_md2_fall_counter_fixture.inc"
#include "registered_md2_getup_fixture.inc"
#include "registered_md2_front_stun_fixture.inc"
#include "md2_dead_triangle_fixture.inc"
#include "registered_md2_stunned_fall_fixture.inc"
#include "registered_md2_stun_move_fixture.inc"
#include "registered_md2_square_first_frame_fixture.inc"
#include "md2_zero_impulse_counter_triangle_fixture.inc"
#include "r102_em0a_lethal_fixture.inc"
/* Keep the factory actor and the published PL00 Give12. Bind each
 * issued attack and ask the original Step to sample its actual SEQ. */
static int check_gate_md2_interruption(gh_enemy_actor *enemy,gh_game_title_player *player)
{
 gh_enemy_entry *entry=&enemy->entry;
 gh_actor_model *model=&entry->initialize.model.model;
 gh_game_init_state *init=entry->b.init;
 gh_actor_motion *m=&enemy->motion.motion;
 const gh_actor_motion original=*m;
 const gh_actor_model old_model=*model;
 const gh_game_mt random=init->random;
 const uint8_t *r=entry->resource.bytes;
 gh_hitarea_object *body=&enemy->hitareas.units[0];
 uint8_t *p=entry->object.view.bytes,packet[0x64],heat[sizeof(init->heat)];
 const size_t bytes=entry->object.view.size;
 uint8_t *saved=malloc(bytes),*parts=malloc(0x220u*model->parts_allocated);
 CHECK(saved&&parts&&body->size>=sizeof(packet)&&entry->resource.file_extent>=0xc64);
 memcpy(saved,p,bytes);memcpy(packet,body->bytes,sizeof(packet));memcpy(heat,init->heat,sizeof(heat));
 for(unsigned i=0;i<model->parts_allocated;i++)memcpy(parts+0x220*i,model->parts[i].bytes,0x220);
 static const struct {unsigned row,state,blend,mirror,seq;float t;unsigned rank,hp;} cases[]={
  {0x8e4,0x1500,10,0,0x8900,15,2,124},{0x8e4,0x1500,10,0,0x900,22,2,124},
  {0x8e4,0x1500,10,0,0x4900,26,2,124},{0xc5c,0x4b00,10,0,0x900,27,2,124},
  {0x8fc,0x4400,3,1,0x900,13,2,124}, /* Existing rank2 mirrored first critical sample. */
  {0x8fc,0x4400,3,0,0x900,16,3,16},{0x8fc,0x4400,3,1,0x900,16,3,16},
  {0x8fc,0x4400,3,0,0x900,16,3,124},{0x8fc,0x4400,3,1,0x900,16,3,124},
  {0x924,0x1500,10,0,0x900,20,2,124},{0x924,0x1500,10,1,0x900,20,2,124},
  {0x924,0x1500,10,0,0x900,22,2,124},{0x924,0x1500,10,1,0x900,22,2,124},
  {0x924,0x1500,10,0,0x900,23,2,124},{0x924,0x1500,10,1,0x900,23,2,124},
  {0x924,0x1500,10,0,0x900,24,2,124},{0x924,0x1500,10,1,0x900,24,2,124}
 };
 for(unsigned i=0;i<sizeof(cases)/sizeof(*cases);++i){
  const unsigned row=cases[i].row,rank=cases[i].rank,hp=cases[i].hp;
  const unsigned remaining=hp>24?hp-24:0;
  *m=original;*model=old_model;memcpy(p,saved,bytes);memcpy(body->bytes,packet,sizeof(packet));
  memcpy(init->heat,heat,sizeof(heat));init->random=random;
  memcpy(p+0x54a,&(uint16_t){(uint16_t)hp},2);
  memset(p+0x16e8,0,8);
  registered_md2_getup_release release={.actor=&model->root};
  m->b.effect=registered_md2_getup_release_probe;m->b.context=&release;
  close_sample_cue cue={.actor=model};
  if(row==0x924){m->b.sound=close_sample_sound;m->b.sound_context=&cue;}
  memcpy(p+0x2f4,&cases[i].state,4);p[0x17c3]=(uint8_t)cases[i].mirror;
  memcpy(p+0x16d0,&(uint32_t){row==0xc5c?0x04a00002:0x04200002},4);
  gh_actor_motion_call call={0};
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&call,m,&m->b,word(r+row),word(r+row+4),
        0,cases[i].blend,2*cases[i].mirror,1)&&!gh_actor_motion_call_step_002a8578(&call)&&call.complete);
  p[0x2f6]=1;memcpy(p+0x430,&cases[i].t,4);
  memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
  int ended=0;uint32_t pc=0;
  const gh_actor_motion_status step=gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
  if(step||death_half(p+0x3ac)!=cases[i].seq||m->sequence_time!=cases[i].t)
   fprintf(stderr,"gate MD2 row %X time %.2f step%u pc%08X sample%.2f flags%04X\n",
      row,(double)cases[i].t,step,pc,(double)m->sequence_time,death_half(p+0x3ac));
  CHECK(!step&&!ended&&death_half(p+0x3ac)==cases[i].seq&&m->sequence_time==cases[i].t);
  if(row==0x924){
   CHECK(m->motion.offset==0x30fcc0&&m->sequence_offset==0x3114c0&&m->motion.frames==71);
   CHECK(cue.calls==(cases[i].t>=23?1u:0u));
   if(cue.calls){
    /* Authored CORE170 at24 is an EM0A footstep. Original2C85A4
     * remaps it to local bank1/program(+424+11), before transport. */
    if(cases[i].t==23)CHECK(!cue.bank&&cue.program==133);
    else CHECK(cue.bank==1&&cue.program==(int16_t)(death_half(p+0x424)+0x11u));
   }
  }
  const gh_actor_motion active=*m;
  for(int bad=4;bad>=0;--bad){
   *m=active;memcpy(p+0x41c,&m->sequence_time,4);
   if(bad==1)m->original_call.candidate_offset+=4;
   if(bad==2){m->sequence_time=0;memcpy(p+0x41c,&m->sequence_time,4);}
   if(bad==3)p[0x41c]^=1;
   gh_enemy202_hit_call hit={0};
   if(bad==4)p[0x17c3]^=1;
   const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,&player->view,rank,&pc);
   if(bad==4)p[0x17c3]^=1;
   if(bad){
    CHECK(status&&!hit.phase&&!hit.reacted&&death_half(p+0x54a)==hp&&
      !memcmp(&random,&init->random,sizeof(random))&&!memcmp(heat,init->heat,sizeof(heat)));
   }else{
    if(status)fprintf(stderr,"gate MD2 row %X pc%08X phase%u\n",row,pc,hit.phase);
    CHECK(!status&&hit.reacted&&hit.phase==5&&death_half(p+0x54a)==remaining&&word(p+0x17b4)==24&&
       word(p+0x17ac)==hp&&word(p+0x2f4)==0x701&&word(init->heat+4)==0x40c00000);
    CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player->view,rank,&pc)&&death_half(p+0x54a)==remaining&&
       !memcmp(&random,&init->random,sizeof(random)));
    if(row==0x924||(row==0x8fc&&rank==3)){
     /* 208F34 consumes the retained doubled Give12 after the action
      * changed to0701; its single draw belongs only to stun. */
     gh_game_mt expected=random;uint32_t draw;
     CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
     CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(p+0x5b4)==(15u<<(draw&1u))*3u&&
       word(p+0x17ac)==hp&&word(p+0x17b4)==24&&death_half(p+0x54a)==remaining&&
       !memcmp(&expected,&init->random,sizeof(expected)));
     if(row==0x8fc){
      for(unsigned n=0;n<3;n++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
      hit.phase=9;CHECK(!gh_enemy202_impact_00271810(&hit,enemy,&player->view,&pc)&&hit.phase==10&&
        !memcmp(&expected,&init->random,sizeof(expected)));
      CHECK(!gh_enemy202_impact_00271810(&hit,enemy,&player->view,&pc)&&
        !memcmp(&expected,&init->random,sizeof(expected)));
     }
    }
   }
  }
 }
 /* The registered MD2/body ledger reaches Take phase3 after HP76->64.
  * The outgoing B74 is still sampled although4B was selected. These
  * are explicit continuation inputs, not a replay or a second damage call. */
 {
  uint8_t player_xyz[12];memcpy(player_xyz,player->view.alias_f0,12);
  const uint32_t boost=word(player->view.bytes+0x5fc);
  for(unsigned side=0;side<2;++side)
  for(unsigned expired=0;expired<2;expired++){
   *m=original;*model=old_model;memcpy(p,saved,bytes);memcpy(body->bytes,packet,sizeof(packet));
   memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;init->random=random;
   registered_md2_getup_release release={.actor=&model->root};
   m->b.effect=registered_md2_getup_release_probe;m->b.context=&release;
   memcpy(p+0x2f4,&(uint32_t){0x1016900},4);p[0x17c3]=(uint8_t)side;
   memcpy(p+0x570,&(uint32_t){0xffff},4);
   gh_actor_motion_call guard={0};
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&guard,m,&m->b,word(r+0xb74),
     word(r+0xb78),0,3,2u*side,1)&&!gh_actor_motion_call_step_002a8578(&guard)&&guard.complete);
   memcpy(p+0x430,&(float){1},4);memcpy(p+0x41c,&(float){0},4);
   memcpy(p+0x3a8,&(float){1},4);memcpy(p+0x444,&(float){1},4);
   int ended;uint32_t pc=0;
   CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
     !death_half(p+0x3ac)&&m->sequence_time==1&&m->motion.frames==24);
   memcpy(p+0x2f4,&(uint32_t){0x4b00},4);memcpy(p+0x54a,&(uint16_t){64},2);
   memcpy(p+0x17ac,&(uint32_t){76},4);memcpy(p+0x17b4,&(uint32_t){12},4);
   memcpy(p+0x16d0,&(uint32_t){0x04202402},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
   memset(p+0x17b9,0,4);p[0x17bb]=p[0x17bd]=1;
   memcpy(p+0x173c,&(uint32_t){expired?0xbf20cc40u:0},4);
   memcpy(p+0x760,&(float){.1f},4);memset(p+0x104,0,4);
   memcpy(enemy->entry.object.view.alias_f0,(float[]){0,0,0},12);
   memcpy(player->view.alias_f0,(float[]){0,0,1},12);memset(player->view.bytes+0x5fc,0,4);
   const gh_actor_motion active=*m;uint8_t snapshot[GH_EM202_BYTES];memcpy(snapshot,p,sizeof(snapshot));
   for(unsigned bad=0;bad<12;bad++){
    *m=active;memcpy(p,snapshot,sizeof(snapshot));memcpy(body->bytes,packet,sizeof(packet));init->random=random;
    if(bad==1)m->original_call.candidate_offset+=4;
    if(bad==2)m->original_call.release_previous=0;
    if(bad==3)m->b.borrowed_resource_handle=1;
    if(bad==4)memcpy(p+0x17ac,&(uint32_t){77},4);
    if(bad==5)memcpy(p+0x173c,&(float){1},4);
    if(bad==6)memcpy(p+0x760,&(float){2},4);
    gh_title_player_view impostor=player->view;
    const gh_title_player_view *consumer=bad==7?&impostor:&player->view;
    if(bad==8)p[0x2f7]=1;
    if(bad==9)p[0x3ac]=1;
    if(bad==10)p[0x41c]^=1;
    if(bad==11)p[0x17c3]^=1;
    gh_enemy202_hit_call hit={.phase=3,.effect=0x12};
    const gh_actor_motion_status rc=gh_enemy202_hit_0020a178(&hit,enemy,consumer,2,&pc);
    if(bad){
     CHECK(rc&&!hit.reacted&&death_half(p+0x54a)==64&&word(p+0x2f4)!=0x6f00&&
       !memcmp(&random,&init->random,sizeof(random)));
    }else{
     CHECK(!rc&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==0x6f00&&
       death_half(p+0x54a)==76&&word(p+0x17ac)==76&&word(p+0x17b4)==12&&
       !memcmp(&random,&init->random,sizeof(random)));
     CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,consumer,2,&pc)&&death_half(p+0x54a)==76&&
       word(p+0x2f4)==0x6f00&&!memcmp(&random,&init->random,sizeof(random)));
    }
   }
  }
  memcpy(player->view.alias_f0,player_xyz,12);memcpy(player->view.bytes+0x5fc,&boost,4);
  puts(
      "PASS actual MD2 B74 guard-to-grab phase3: zero/negative timer, Give12 refund76,6F without MT, both mirrors and eleven owner/contact/timer/side/cursor exclusions");
 }
 *m=original;*model=old_model;memcpy(p,saved,bytes);memcpy(body->bytes,packet,sizeof(packet));
 for(unsigned i=0;i<model->parts_allocated;i++)memcpy(model->parts[i].bytes,parts+0x220*i,0x220);
 memcpy(init->heat,heat,sizeof(heat));init->random=random;free(parts);free(saved);
 puts("PASS gate MD2 sampled interruption, 924 critical boundaries and mirrored samples, retained stun and stable retries");
 return 0;
}

static int check_md2_amplified_profile(const gh_enemy_actor_bindings *bindings,
 gh_game_title_player *player,const gh_hitarea_object give[5],gh_hitarea_frame *ledger,
 const gh_hitarea_frame_bindings *lb,const uint8_t *elf,size_t elf_size,const gh_room_state *room_state,unsigned r100,
 gh_disc *disc,const gh_bundle *room_bundle,const gh_scene_nearcheck *navigation)
{
 gh_enemy_actor_bindings b=*bindings;gh_game_init_state *init=b.entry.init;
 const uint16_t room=b.entry.work->room;const gh_game_mt rng=init->random;
 uint8_t heat[sizeof(init->heat)],saved_player[GH_TITLE_PLAYER_BYTES],saved_give[5][0x50];
 memcpy(heat,init->heat,sizeof(heat));memcpy(saved_player,player->view.bytes,sizeof(saved_player));
 for(unsigned i=0;i<5;++i)memcpy(saved_give[i],give[i].bytes,0x50);
 const uint32_t manager=word(init->enemies+0x514),work590=word((uint8_t*)b.entry.work+0x590);
 const uint8_t manager538=init->enemies[0x538];b.entry.work->room=r100?0x100:0x102;
 b.entry.boot_elf=elf;b.entry.boot_elf_bytes=elf_size;
 if(!r100)CHECK(!check_md2_death_fixture(&b,player,give,ledger,lb,elf,elf_size));
 if(!r100)CHECK(!check_md2_square_lethal_fixture(&b,player,give,ledger,lb,elf,elf_size));
 gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));CHECK(enemy);
 gh_enemy_request req={.object_kind=0x202,.dependency_kind=0x20a,.entry_number=r100?0:2,
  .appearance=r100?3:5,.flags=r100?0x04000000:0x10000000,.position_xyz={0x447a0000,0,0x447a0000}};
 gh_game_title_player *original=NULL;gh_actor_motion_status status=gh_enemy_actor_enter_002905d0(enemy,&b,&req,0,0,&original);
 if(status)fprintf(stderr,"R102 amplified factory status%d pc%08X stage%u\n",status,enemy->frontier,enemy->stage);
 CHECK(!status&&original==&enemy->entry.object&&enemy->hitareas.created[0]&&
  gh_actor_motion_registered_em0a_resource(&enemy->motion.motion.b));
 if(!r100)CHECK(!check_r102_ordinary_stamp19_long_kick(&b,&req));
 if(r100)CHECK(!check_registered_parent_drop_retry(enemy,&player->view,elf,elf_size,room_state));
 if(!r100)CHECK(!check_r102_square_stun_fixture(enemy,player,elf,elf_size));
 if(!r100)CHECK(!check_entry_em0a_fixture(enemy,player,elf,elf_size));
 CHECK(!check_registered_md2_mirror_backend(enemy));
 uint8_t *e=enemy->entry.object.view.bytes,*p=player->view.bytes;
 gh_hitarea_object *body=&enemy->hitareas.units[0];uint32_t pc=0;
 uint8_t *saved=malloc(enemy->entry.object.view.size);CHECK(saved);memcpy(saved,e,enemy->entry.object.view.size);
 uint8_t *fall_state=malloc(enemy->entry.object.view.size);CHECK(fall_state);
 uint8_t fall_player[GH_TITLE_PLAYER_BYTES],fall_body[0x64];gh_game_mt fall_random={0};
 const gh_actor_motion_bindings motion=enemy->motion.motion.b;
 const uint8_t published_flag=enemy->entry.published;const uint32_t handle=enemy->entry.handle;
 /* First keep the original Triangle and Square. Repeat the published
  * Square ledger across all combo powers with the live 4B00 behavior. */
 for(unsigned square=0;square<8;++square){
  const unsigned power=square==4||square==7?6:square==3||square==6?4:square?3:12;
  const unsigned program=square&&power!=6?100:10;
  const int grabbed=square>=5;
  const unsigned behavior=grabbed?0x04200102u:square>=2?0x04a00102u:0x04200002u;
  memcpy(e,saved,enemy->entry.object.view.size);memcpy(p,saved_player,sizeof(saved_player));
  const uint8_t *node,*center;gh_collision_pair_shape shape;
  CHECK(!gh_hitarea_node_at(body,0,&node,&shape)&&!gh_collision_pair_shape_position(&shape,&center));
  float xyz[3];memcpy(xyz,center,12);xyz[1]-=.75f;
  float matrix[16]={0};for(unsigned i=0;i<4;++i)matrix[i*5]=1;
  memcpy(p+0x80,matrix,64);memcpy(p+0xb0,xyz,12);memcpy(player->view.alias_f0,xyz,12);
  memset(p+0x100,0,12);p[0x3ac]=square?2:1;memcpy(p+0x1610,&(float){1},4);
  memcpy(p+0x5e8,&(uint32_t){power==6?13:power==4?4:square?0:29},4);memcpy(p+0x2f4,&(uint32_t){0x00010b00},4);memset(p+0x5fc,0,4);
  for(unsigned i=0;i<2;++i){memcpy(p+0x1660+4*i,&(uint32_t){1},4);
   memcpy(p+0x1668+4*i,&power,4);memcpy(p+0x1670+4*i,&(uint32_t){square?7:0x12},4);
   memset(p+0x1678+4*i,0,4);memcpy(p+0x1680+2*i,&(uint16_t){program},2);}
  memset(e+0x54c,0,4);CHECK(!gh_hitarea_object_set_active_001fd668(body,1,&pc));
  CHECK(!gh_player_attack_hitarea_0010a438(&player->view,give,&pc)&&
   !gh_collision_pairs_step_002b9d58(b.shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
   !gh_hitarea_frame_resume_bound_001fdfd8(init,b.entry.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
  const gh_title_player_view *source=NULL;
  if(gh_hitarea_object_last_hit_actor(body,&source)||source!=&player->view)
   fprintf(stderr,"R102 amplified collision source mismatch effect%u flags%u\n",death_half(body->bytes+0x46),word(body->bytes+0x60));
  CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view&&
   death_half(body->bytes+0x46)==(square?7:0x12)&&word(body->bytes+0x4c)==power&&
   !word(body->bytes+0x40)&&death_half(body->bytes+0x44)==program&&word(body->bytes+0x60)==3);
  uint8_t published[0x64];memcpy(published,body->bytes,sizeof(published));
  if(!r100&&!square)CHECK(!check_r102_em0a_rank2_lethal(enemy,player,elf,elf_size));
  if(square>=2&&square<=4){
   CHECK(!check_registered_md2_square_first_frame(enemy,player,elf,elf_size,room_state,disc,room_bundle,navigation,power,program,1,0));
   if(!r100&&power==3)CHECK(!check_registered_md2_square_first_frame(enemy,player,elf,elf_size,room_state,disc,room_bundle,navigation,power,program,2,0));
   if(power==3)CHECK(!check_registered_md2_square_first_frame(enemy,player,elf,elf_size,room_state,disc,room_bundle,navigation,power,program,0,0));
   if(power==4)for(unsigned repeat=1;repeat<=2;++repeat)
    CHECK(!check_registered_md2_square_first_frame(enemy,player,elf,elf_size,room_state,disc,room_bundle,navigation,power,program,0,repeat));
  }
  if(square<=1){
   /* Keep the actual factory's registered receiver and the just-published
    * Give/pair/Take. HP/pose are explicit fixture inputs, not a replay. */
   CHECK(room_state&&room_state->active&&room_state->size>=0x1614);
   const uint32_t defeats=word(room_state->active+0x1610);
   for(unsigned pose=0;pose<(square?2u:3u);++pose)for(unsigned bad=0;bad<3;++bad){
    memcpy(e,saved,enemy->entry.object.view.size);memcpy(body->bytes,published,sizeof(published));
    enemy->motion.motion.b=motion;enemy->entry.published=published_flag;enemy->entry.handle=handle;
    memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;memset(init->heat+4,0,4);init->random=rng;
    const uint16_t initial_hp=square?1:pose==0?2:pose==1?10:12;
    const uint32_t reaction=square?2:0x701;
    memcpy(e+0x2f4,&(uint32_t){square?(pose?0x00011500:0x00014b00):(pose==1?0x00016c00:0x00010101)},4);
    memcpy(e+0x54a,&initial_hp,2);memset(e+0x54c,0,4);memset(e+0x3ac,0,2);memset(e+0x17ca,0,2);
    memcpy(e+0x16d0,&(uint32_t){square?0x04a00002:pose==1?0x04200502:0x04200102},4);
    memcpy(e+0x16d4,&(uint32_t){square?0x08000400:0x08000000},4);
    memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);
    memset(e+0x17b9,0,4);e[0x17bb]=e[0x17bd]=1;memset(e+0x17a4,0,8);
    memset(p+0x5fc,0,4);memset(init->enemies+0x514,0,4);
    if(bad==1)enemy->motion.motion.b.resource=NULL; /* Wrong registered resource owner. */
    gh_title_player_view counterfeit=player->view;
    const gh_title_player_view *consumer=bad==2?&counterfeit:&player->view;
    gh_enemy202_hit_call lethal={0};
    status=gh_enemy202_hit_0020a178(&lethal,enemy,consumer,1,&pc);
    if(!bad){
     CHECK(!status&&!pc&&lethal.phase==5&&lethal.reacted&&
      !death_half(e+0x54a)&&word(e+0x2f4)==reaction&&word(e+0x17ac)==initial_hp&&word(e+0x17b4)==power&&
      !memcmp(&init->random,&rng,sizeof(rng)));
    }else CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&word(e+0x2f4)!=reaction);
    /* A Take chooses a reaction; the later original death lifecycle owns
     * room accounting. A completed/rejected retry must not invent a kill. */
    CHECK(word(room_state->active+0x1610)==defeats);
    const uint32_t state=word(e+0x2f4),hp=word(e+0x548);const gh_game_mt after=init->random;
    const gh_actor_motion_status again=gh_enemy202_hit_0020a178(&lethal,enemy,consumer,1,&pc);
    CHECK((bad?again==GH_ACTOR_MOTION_UNSUPPORTED:again==GH_ACTOR_MOTION_OK)&&
     word(e+0x2f4)==state&&word(e+0x548)==hp&&word(room_state->active+0x1610)==defeats&&
     !memcmp(&after,&init->random,sizeof(after)));
   }
   enemy->motion.motion.b=motion;
   puts("PASS registered MD2 lethal Take, Square to 02/00 or Triangle to 01/07, no early room count, stable retry and bad resource/source boundaries");
  }
  const gh_actor_motion before_md2_sample=enemy->motion.motion;
  for(unsigned test=0;test<12;++test){
   memcpy(e,saved,enemy->entry.object.view.size);memcpy(body->bytes,published,sizeof(published));
   enemy->motion.motion.b=motion;enemy->entry.published=published_flag;enemy->entry.handle=handle;
   memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;memset(init->heat+4,0,4);init->random=rng;
   memcpy(e+0x2f4,&(uint32_t){grabbed?0x4c00:square?0x00014b00:0x00011500},4);
   if(grabbed)memcpy(p+0x2f4,&(uint32_t){0x00010801},4);
   memcpy(e+0x54a,&(uint16_t){square?130:r100?148:124},2);memset(e+0x54c,0,4);
   memcpy(e+0x3ac,&(uint16_t){(r100&&!square?0x8000u:0u)|(grabbed?0x901u:0x900u)},2);memset(e+0x17ca,0,2);
   memcpy(e+0x16d0,&behavior,4);memcpy(e+0x16d4,&(uint32_t){0x08000400},4);
   memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);
   memset(e+0x17b9,0,4);e[0x17bb]=e[0x17bd]=1;memset(e+0x17a4,0,8);memset(e+0x5b4,0,4);
   memcpy(e+0x760,&(float){.25f},4);memset(init->enemies+0x514,0,4);
   if(!test&&!r100&&!square){
    CHECK(!check_gate_md2_interruption(enemy,player));
    CHECK(!check_registered_md2_rank3_ground(enemy,player));
   }
   /* Issue and sample the authored MD2 clip before testing its SEQ100.
    * The two positive attempts share this exact retained C1. */
   registered_md2_getup_release md2_release = {.actor = &enemy->entry.initialize.model.model.root};
   if (!square && test < 2) {
     gh_actor_motion *m = &enemy->motion.motion;
     const uint8_t *r = enemy->entry.resource.bytes;
     m->b.effect = registered_md2_getup_release_probe;
     m->b.context = &md2_release;
     memcpy(e + 0x2f4, &(uint32_t){0x1500}, 4);
     e[0x17c3] = 0;
     gh_actor_motion_call issued = {0};
     CHECK(!gh_actor_motion_call_open_parameters_002a8578(&issued, m, &m->b, word(r + 0x8e4),
                                                          word(r + 0x8e8), 0, 10, 0, 1) &&
           !gh_actor_motion_call_step_002a8578(&issued) && issued.complete);
     e[0x2f6] = 1;
     const float sample = r100 ? 15.0f : 22.0f;
     memcpy(e + 0x430, &sample, 4);
     memcpy(e + 0x444, &(float){1}, 4);
     memcpy(e + 0x3a8, &(float){1}, 4);
     int ended = 0;
     uint32_t sample_pc = 0;
     CHECK(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &sample_pc) &&
           !ended && death_half(e + 0x3ac) == (r100 ? 0x8900 : 0x900) && m->sequence_time == sample);
   }
   if(test==2)enemy->entry.published=0;
   if(test==3)enemy->entry.handle++;
   if(test==4)enemy->motion.motion.b.resource=NULL;
   if(test==5)memcpy(e+0x2f4,&(uint32_t){grabbed?0x00014c00:square?0x00024b00:0x00021500},4);
   if(test==6)memcpy(body->bytes+0x4c,&(uint32_t){square?(program==100?6:4):11},4);
   if(test==7)body->fallback=1;
   if(test==8)memcpy(body->bytes+0x44,&(uint16_t){99},2);
   if(test==9)enemy->motion.motion.b.resource_bytes--;
   if(test==11)memcpy(body->bytes+0x60,&(uint32_t){1},4);
   gh_game_scene_tables *actors=enemy->b.actors;if(test==1)enemy->b.actors=NULL;
   const uint16_t hp=death_half(e+0x54a);const unsigned damage=power*2;
   gh_enemy202_hit_call call={.phase=test>=2?2:0,.effect=square?0:0x12};
   gh_title_player_view counterfeit=player->view;
   status=gh_enemy202_hit_0020a178(&call,enemy,test==10?&counterfeit:&player->view,1,&pc);
   body->fallback=0;
   if(test>=2){CHECK(status&&death_half(e+0x54a)==hp&&!word(init->heat+4)&&!memcmp(&rng,&init->random,sizeof(rng)));}
   else{
    if(test==1){CHECK(status&&pc==0x131e10&&call.phase==4&&death_half(e+0x54a)==hp-damage&&
      !memcmp(&rng,&init->random,sizeof(rng)));
     const uint32_t gain=word(init->heat+4);CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&
      pc==0x131e10&&word(init->heat+4)==gain&&death_half(e+0x54a)==hp-damage&&!memcmp(&rng,&init->random,sizeof(rng)));
     enemy->b.actors=actors;status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc);}
    if(status)fprintf(stderr,"R102 amplified reaction square%u status%d pc%08X phase%u\n",square,status,pc,call.phase);
    /* Original Heat accumulation uses EE chop-to-zero: 0.8 + 4 is 40999999. */
    CHECK(!status&&!pc&&call.reacted&&call.phase==5&&death_half(e+0x54a)==hp-damage&&
     word(e+0x16d0)==(behavior&~0x800000u)&&
     word(init->heat+4)==(square?0x40999999u:0x40c00000u)&&word(e+0x17b4)==damage&&word(e+0x2f4)==(square?0x101u:0x701u)&&!memcmp(&rng,&init->random,sizeof(rng)));
    const uint32_t gain=word(init->heat+4);CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&
     death_half(e+0x54a)==hp-damage&&word(init->heat+4)==gain&&!memcmp(&rng,&init->random,sizeof(rng)));
    gh_game_mt expected=rng;uint32_t draw=0;if(!square)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    if(r100&&square){
     /* A valid hit cannot be reused on a mismatched pre-hit HP snapshot. */
     e[0x17ac]^=1;
     CHECK(gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&pc==0x208f34&&!word(e+0x5b4)&&
      !memcmp(&rng,&init->random,sizeof(rng)));
     e[0x17ac]^=1;
    }
    CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(e+0x5b4)==(square?30u:(15u<<(draw&1u))*3u)&&
     !memcmp(&expected,&init->random,sizeof(expected)));
    const gh_game_mt post=expected;
    for(int active=-1;active<=1;++active)for(unsigned critical=0;critical<3;++critical){
     init->random=post;expected=post;for(unsigned i=0;i<3;++i)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
     memcpy(init->enemies+0x514,&(int32_t){active},4);
     memcpy((uint8_t*)b.entry.work+0x590,&(uint32_t){critical==2?0x800u:0},4);
     init->enemies[0x538]=(uint8_t)(critical==1);e[0x538]=(uint8_t)(critical!=1);
     gh_enemy202_hit_call impact=call;impact.phase=9;
     CHECK(!gh_enemy202_impact_00271810(&impact,enemy,&player->view,&pc)&&impact.phase==10&&
      impact.impact.bank==(active>0||critical==2?0:0x58)&&
      impact.impact.index==(active>0?0xc:critical==2?0x40:critical==1?0:0x12)&&
      impact.impact.heat_after_critical==(active<=0&&critical!=2)&&
      impact.impact.scale==1&&impact.impact.mode==-1&&!memcmp(&expected,&init->random,sizeof(expected)));
     CHECK(!gh_enemy202_impact_00271810(&impact,enemy,&player->view,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
    }
    memset(init->enemies+0x514,0,4);
    if(!square&&test==1){
     memcpy(fall_state,e,enemy->entry.object.view.size);memcpy(fall_player,p,sizeof(fall_player));
     memcpy(fall_body,body->bytes,sizeof(fall_body));fall_random=init->random;
    }
   }
   enemy->b.actors=actors;
   if(!square)enemy->motion.motion=before_md2_sample;
  }
 }
 /* Bind last: the real clip changes original SEQ flags used by later damage
  * cases. Restore the separately captured actual Triangle result first. */
 enemy->motion.motion.b=motion;enemy->entry.published=published_flag;enemy->entry.handle=handle;
 memcpy(e,fall_state,enemy->entry.object.view.size);memcpy(p,fall_player,sizeof(fall_player));
 memcpy(body->bytes,fall_body,sizeof(fall_body));init->random=fall_random;
 CHECK(!check_r102_registered_fall_entry(enemy,player,elf,elf_size,room_bundle));
 CHECK(!check_registered_md2_fall_counter(enemy,player));
 CHECK(!check_md2_dead_triangle_fixture(enemy,player,elf,elf_size,room_state,disc,room_bundle,navigation));
 CHECK(!check_md2_zero_impulse_counter_triangle(enemy,player,elf,elf_size));
 CHECK(!check_registered_md2_stunned_fall(enemy,player,elf,elf_size,room_state,disc,room_bundle,navigation,17,0x9d0));
 CHECK(!check_registered_md2_stunned_fall(enemy,player,elf,elf_size,room_state,disc,room_bundle,navigation,30,0x9d0));
 CHECK(!check_registered_md2_stunned_fall(enemy,player,elf,elf_size,room_state,disc,room_bundle,navigation,27,0x9d0));
 CHECK(!check_registered_md2_stunned_fall(enemy,player,elf,elf_size,room_state,disc,room_bundle,navigation,27,0x9d8));
 CHECK(!check_registered_md2_stunned_fall(enemy,player,elf,elf_size,room_state,disc,room_bundle,navigation,40,0xadc));
 CHECK(!check_registered_md2_stunned_fall(enemy,player,elf,elf_size,room_state,disc,room_bundle,navigation,40,0x9d8));
 CHECK(!check_registered_md2_getup(enemy,player,elf,elf_size));
 for(size_t row=0x9b0;row<=0x9c0;row+=8)CHECK(!check_registered_md2_stun_move(enemy,player,elf,elf_size,room_state,disc,room_bundle,navigation,row));
 /* Run the shared counter helper through real camera/ground/root tails.
  * Only the already-tested C1 release transport is a component probe. */
 {
  gh_game_pl_camera camera={0};gh_game_camera *active=init->active_camera;
  const gh_game_camera camera_state=init->camera;
  CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
  init->active_camera=camera.identity;
  float eye[4];memcpy(eye,enemy->entry.object.view.alias_f0,16);eye[1]+=4;eye[3]=1;
  float target[4];memcpy(target,eye,16);target[2]+=3;
  memcpy(camera.fields+0x210,eye,16);memcpy(camera.fields+0x200,target,16);
  gh_object_opacity_environment opacity={init,&camera,&player->view,1};
  const gh_actor_motion_bindings original_bindings=enemy->motion.motion.b;
  registered_md2_getup_release release={.actor=&enemy->entry.initialize.model.model.root};
  enemy->motion.motion.b.effect=registered_md2_getup_release_probe;enemy->motion.motion.b.context=&release;
  CHECK(!check_registered_counter_move(enemy,player,elf,elf_size,&opacity,navigation));
  CHECK(!check_registered_md2_front_stun(enemy,player,elf,elf_size,&opacity,navigation,room_bundle,disc));
  enemy->motion.motion.b=original_bindings;init->active_camera=active;init->camera=camera_state;
 }
 free(fall_state);
 memcpy(e,saved,enemy->entry.object.view.size);free(saved);
 CHECK(!gh_enemy_actor_shutdown_native(enemy));free(enemy);
 b.entry.work->room=room;memcpy((uint8_t*)b.entry.work+0x590,&work590,4);
 memcpy(init->enemies+0x514,&manager,4);init->enemies[0x538]=manager538;
 memcpy(init->heat,heat,sizeof(heat));init->random=rng;memcpy(player->view.bytes,saved_player,sizeof(saved_player));
 for(unsigned i=0;i<5;++i)memcpy(give[i].bytes,saved_give[i],0x50);
 printf("PASS registered MD2 amplified profile room%03X entry%u appearance%u SEQ%04X: real ledger, 10 refusal cases, wall retry, exact HP/Heat/fullMT, original stun/critical cursor\n",r100?0x100:0x102,req.entry_number,req.appearance,r100?0x8900:0x900);return 0;
}

#include "registered_em27_triangle_fixture.inc"
#include "registered_em27_room363_attack_fixture.inc"
#include "registered_room363_triangle_fixture.inc"

static int check_r102_amplified_fixture(const gh_enemy_actor_bindings *bindings,
 gh_game_title_player *player,const gh_hitarea_object give[5],gh_hitarea_frame *ledger,
 const gh_hitarea_frame_bindings *lb,const uint8_t *elf,size_t elf_size,const gh_room_state *room_state,
 gh_disc *disc,const gh_bundle *room_bundle,const gh_scene_nearcheck *navigation)
{
 CHECK(!check_registered_room363_triangle(bindings,player,give,ledger,lb,elf,elf_size,disc));
 for(unsigned rank=0;rank<2;rank++)for(unsigned mirror=0;mirror<2;mirror++)
  CHECK(!check_registered_em27_room363_attack(bindings,player,give,ledger,lb,elf,elf_size,disc,rank?4000u:0u,mirror));
 CHECK(!check_registered_em27_triangle(bindings,player,give,ledger,lb,elf,elf_size,disc));
 CHECK(!check_md2_amplified_profile(bindings,player,give,ledger,lb,elf,elf_size,room_state,0,disc,room_bundle,navigation));
 CHECK(!check_md2_amplified_profile(bindings,player,give,ledger,lb,elf,elf_size,room_state,1,disc,room_bundle,navigation));
 return 0;
}
