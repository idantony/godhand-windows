#include "game_enemy_counter_timer.h"
static gh_actor_motion_status room363_counter_sound(void *,const gh_motion_sound_request *,uint32_t *,uint32_t *);

/* The caller's stamp4 comes directly from the
 * real R102 EMS200/TXE0 factory BEFORE any pickup. Pose inputs are explicit;
 * native C1/MOT/SEQ sampling and Give/Take collision publication remain real. */
static gh_actor_motion_status fresh_turn_cue(void *ctx,const gh_motion_sound_request *r,
 uint32_t *handle,uint32_t *pc)
{
 unsigned *count=ctx;
 CHECK(!*count&&r->bank==0&&r->program==170&&r->model&&r->actor&&
   r->actor->bytes==r->model->root.bytes);
 ++*count;*handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
}
static int check_fresh_east_unarmed(gh_enemy_actor *enemy,gh_game_title_player *player,
 const gh_hitarea_object give[5],gh_hitarea_frame *ledger,const gh_hitarea_frame_bindings *lb)
{
 typedef struct {unsigned row,column,blend,action,behavior,status,frame,flags;} vector;
 static const vector cases[]={
  {0x6b8,8,10,0x11500,0x04200002,0x08000400,26,0xc0},
  {0x6b8,8,10,0x11500,0x04200002,0x08000400,52,0x8c0},
  {0x138,4,10,0x11600,0x04200002,0x08000400,1,0x8c0},
  {0x2e0,4,2,0x10101,0x04000002,0x08000000,2,0},
  {0xdc,4,5,0x01000800,0x04200002,0x08000001,0,0},
  {0xdc,4,5,0x01010800,0x04200002,0x08000001,2,0},
  {0xdc,4,5,0x01010800,0x04200002,0x08000001,5,0},
  {0xe4,4,5,0x01010800,0x04200002,0x08000001,2,0},
  {0x98,4,10,0x10000,0x04000402,0x08000000,4,0}
 };
 uint8_t *e=enemy->entry.object.view.bytes,*p=player->view.bytes;gh_game_init_state *init=enemy->entry.b.init;
 CHECK(!word(e+0x16c4)&&!enemy->timers.held&&!enemy->timers.room_weapon_factory&&
  !enemy->timers.room_weapon_handle&&!enemy->timers.room_weapon_stage&&!enemy->timers.room_weapon_drop_stage&&
  gh_enemy_entry_model_is_placed_em27(&enemy->entry.initialize.model.model)&&word(e+0x564)==0x227);
 const size_t bytes=enemy->entry.object.view.size;uint8_t *base=malloc(bytes),*before=malloc(bytes);CHECK(base&&before);
 memcpy(base,e,bytes);uint8_t saved_player[GH_TITLE_PLAYER_BYTES],saved_give[5][0x50],saved_heat[sizeof(init->heat)];
 memcpy(saved_player,p,sizeof(saved_player));memcpy(saved_heat,init->heat,sizeof(saved_heat));
 for(unsigned i=0;i<5;i++)memcpy(saved_give[i],give[i].bytes,0x50);
 gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t saved_body[0x64];memcpy(saved_body,body->bytes,sizeof(saved_body));
 const gh_actor_motion saved_motion=enemy->motion.motion;const gh_enemy_timers saved_timers=enemy->timers;
 const gh_object_view resource=enemy->entry.resource;const gh_enemy_request request=enemy->entry.request;
 const gh_game_mt saved_rng=init->random;const uint16_t saved_rank=death_half(enemy->entry.b.save.bytes+0x1c);
 for(unsigned rank=2;rank<=3;rank++)for(unsigned mirror=0;mirror<2;mirror++){
  uint16_t prior_hp=0;
  memcpy(enemy->entry.b.save.bytes+0x1c,&(uint16_t){rank==2?1000:3000},2);
  for(unsigned n=0;n<sizeof(cases)/sizeof(cases[0]);n++){
   const vector *v=&cases[n];
   /* For 2E0, preserve the HP/ledger produced by the immediately preceding
    * real Give12 on138. Do not fabricate the322/12 ->310 prior hit. */
   if(n!=3){
    memcpy(e,base,bytes);enemy->motion.motion=saved_motion;
    memcpy(e+0x54a,&(uint16_t){322},2);
   }else CHECK(death_half(e+0x54a)==310&&word(e+0x17ac)==322&&word(e+0x17b4)==12&&prior_hp==310);
   memcpy(p,saved_player,sizeof(saved_player));enemy->timers=saved_timers;
   e[0x17c3]=(uint8_t)mirror;memcpy(e+0x2f4,&v->action,4);
   memcpy(e+0x16d0,&v->behavior,4);memcpy(e+0x16d4,&v->status,4);
   /* A turn can leave its low status bit set for the next recoil. */
   if(v->row==0x2e0&&rank==3){
    memcpy(e+0x16d0,&(uint32_t){0x04200002},4);e[0x16d4]=(uint8_t)mirror;
   }
   memset(e+0x54c,0,4);memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);
   memset(e+0x17cc,0,4);memset(e+0x17ca,0,2);memset(e+0x5b4,0,8);memset(e+0x16dc,0,20);
   memcpy(e+0x760,&(float){.25f},4);memcpy(e+0x5a8,&(float){1},4);
   e[0x17b9]=e[0x17ba]=e[0x17bc]=e[0x17bd]=2;e[0x17bb]=1;e[0x17bf]=e[0x17c1]=0;
   init->heat[0x10]=0;memset(init->heat+4,0,4);
   gh_actor_motion *m=&enemy->motion.motion;gh_actor_motion_call bind={0};uint32_t pc=0;int ended=0;
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,
    word(resource.bytes+v->row),word(resource.bytes+v->row+v->column),0,v->blend,2u*mirror,1)&&
    !gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
   memcpy(e+0x3a8,&(float){1},4);memcpy(e+0x430,&(float){(float)v->frame},4);
   unsigned cues=0;m->b.sound=fresh_turn_cue;m->b.sound_context=&cues;
   const gh_actor_motion_status step=gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
   if(step||m->sequence_time!=v->frame||death_half(e+0x3ac)!=v->flags)
    fprintf(stderr,"fresh sample n%u row%X pc%X time%g flags%X\n",n,v->row,pc,m->sequence_time,death_half(e+0x3ac));
   CHECK(!step&&!ended&&cues==(v->row==0xdc&&v->frame==5));
   CHECK(m->sequence_time==v->frame&&death_half(e+0x3ac)==v->flags);
   const uint8_t *node,*center;gh_collision_pair_shape shape;
   CHECK(!gh_hitarea_node_at(body,0,&node,&shape)&&!gh_collision_pair_shape_position(&shape,&center));
   float xyz[3],matrix[16]={0};memcpy(xyz,center,12);xyz[1]-=.75f;
   for(unsigned i=0;i<4;i++)matrix[i*5]=1;
   memcpy(p+0x80,matrix,64);memcpy(p+0xb0,xyz,12);memcpy(player->view.alias_f0,xyz,12);memset(p+0x100,0,12);
   CHECK(!gh_hitarea_object_set_active_001fd668(body,1,&pc)&&!gh_player_attack_hitarea_0010a438(&player->view,give,&pc)&&
    !gh_collision_pairs_step_002b9d58(enemy->b.shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    !gh_hitarea_frame_resume_bound_001fdfd8(init,enemy->entry.b.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
   const gh_title_player_view *source=NULL;CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view&&
    death_half(body->bytes+0x46)==0x12&&word(body->bytes+0x4c)==12&&death_half(body->bytes+0x44)==10&&word(body->bytes+0x60)==3);
   gh_game_mt expected;uint32_t a=0,b=0,c=0;unsigned seed;
   for(seed=0;seed<100;seed++){
    gh_game_mt_seed_0030f2b0(&expected,seed);
    CHECK(!gh_game_mt_next_0030f348(&expected,&a)&&!gh_game_mt_next_0030f348(&expected,&b)&&!gh_game_mt_next_0030f348(&expected,&c));
    if((a&3u)&&(b&15u)!=3)break;
   }
   CHECK(seed<100);gh_game_mt_seed_0030f2b0(&init->random,seed);const gh_game_mt initial=init->random;
   const gh_actor_motion sampled=*m;const uint16_t hp=death_half(e+0x54a);memcpy(before,e,bytes);
   if(v->row==0x2e0||v->row==0x98){
    /* A frontal D140 roll can select 20D348. Force the two earlier
     * selector draws to decline, then compare through the 7C retry. */
    uint8_t heat_before[sizeof(init->heat)];memcpy(heat_before,init->heat,sizeof(heat_before));
    unsigned calls=0;e[0x17bf]=2;e[0x17c1]=1;
    m->b.sound=room363_counter_sound;m->b.sound_context=&calls;
    gh_game_mt counter;uint32_t draw,delay;
    for(unsigned attempt=1;;attempt++){
     CHECK(attempt<1024);gh_game_mt_seed_0030f2b0(&init->random,attempt);counter=init->random;
     CHECK(!gh_game_mt_next_0030f348(&counter,&draw));if(!(draw&3))continue;
     CHECK(!gh_game_mt_next_0030f348(&counter,&draw));if((draw&15)==3)continue;
     CHECK(!gh_game_mt_next_0030f348(&counter,&draw));if(draw&3)continue;
     CHECK(!gh_game_mt_next_0030f348(&counter,&draw));if(!(draw&3))break;
    }
    CHECK(!gh_enemy_counter_delay_00274238(GH_COUNTER_TIMER_EM27,rank,&counter,&delay,&pc));
    gh_enemy202_hit_call take={0};
    const int stopped=gh_enemy202_hit_0020a178(&take,enemy,&player->view,rank,&pc);
    if(pc!=0x2cba48)fprintf(stderr,"fresh counter row%X rank%u pc%X phase%u hp%u state%X\n",
      v->row,rank,pc,take.phase,death_half(e+0x54a),word(e+0x2f4));
    CHECK(stopped&&pc==0x2cba48&&calls==1&&death_half(e+0x54a)==hp&&word(e+0x17ac)==hp&&
     word(e+0x2f4)==0x1006900&&word(e+0x173c)==delay&&!memcmp(&counter,&init->random,sizeof(counter)));
    CHECK(gh_enemy_em27_pre_pickup_reply(enemy,e));
    CHECK(!gh_enemy_em27_pre_pickup_reply(NULL,e)&&!gh_enemy_em27_pre_pickup_reply(enemy,NULL));
    e[0x16c4]=8;CHECK(!gh_enemy_em27_pre_pickup_reply(enemy,e));e[0x16c4]=0;
    e[0x17ac]^=1;CHECK(!gh_enemy_em27_pre_pickup_reply(enemy,e));e[0x17ac]^=1;
    for(unsigned fault=0;fault<3;fault++){
     if(!fault)take.pressure_sound.program++;
     if(fault==1)m->original_call.candidate_offset+=4;
     if(fault==2)enemy->timers.room_weapon_drop_stage=1;
     if(fault)CHECK(!gh_enemy_em27_pre_pickup_reply(enemy,e));
     CHECK(gh_enemy202_hit_0020a178(&take,enemy,&player->view,rank,&pc)&&pc==0x274238&&calls==1&&
       !memcmp(&counter,&init->random,sizeof(counter)));
     if(!fault)take.pressure_sound.program--;
     if(fault==1)m->original_call.candidate_offset-=4;
     if(fault==2)enemy->timers=saved_timers;
    }
    CHECK(!gh_game_mt_next_0030f348(&counter,&draw));
    CHECK(!gh_enemy202_hit_0020a178(&take,enemy,&player->view,rank,&pc)&&!pc&&calls==2&&
      take.phase==5&&!take.reacted&&e[0x17bf]==draw%3&&death_half(e+0x54a)==hp&&
      !memcmp(&init->random,&counter,sizeof(counter)));
    memcpy(init->heat,heat_before,sizeof(heat_before));init->random=initial;
   }
   for(unsigned bad=0;bad<9;bad++){
    memcpy(e,before,bytes);*m=sampled;enemy->entry.resource=resource;enemy->entry.request=request;enemy->timers=saved_timers;
    if(bad==0)memcpy(e+0x16c4,&(uint32_t){7},4);
    if(bad==1)enemy->timers.room_weapon_handle=1;
    if(bad==2)enemy->timers.room_weapon_drop_stage=1;
    if(bad==3)enemy->entry.resource.source.generation++;
    if(bad==4)enemy->entry.request.dependency_flags=0;
    if(bad==5)e[0x17c3]=2;
    if(bad==6)m->original_call.candidate_offset++;
    if(bad==7)m->sequence_time+=1;
    if(bad==8)m->sequence_pending=1;
    uint8_t *denied=malloc(bytes);CHECK(denied);memcpy(denied,e,bytes);
    gh_enemy202_hit_call call={0};const int denied_status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,rank,&pc);
    if(!denied_status||memcmp(denied,e,bytes))fprintf(stderr,"fresh n%u bad%u phase%u pc%X\n",n,bad,call.phase,pc);
    CHECK(denied_status&&
     !memcmp(denied,e,bytes)&&!memcmp(&initial,&init->random,sizeof(initial))&&!word(init->heat+4));free(denied);
   }
   memcpy(e,before,bytes);*m=sampled;enemy->entry.resource=resource;enemy->entry.request=request;enemy->timers=saved_timers;
   gh_enemy202_hit_call call={0};const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,rank,&pc);
   if(status)fprintf(stderr,"fresh east vector%u rank%u side%u pc%X phase%u flags%X\n",n,rank,mirror,pc,call.phase,death_half(e+0x3ac));
   CHECK(!status&&call.phase==5&&call.reacted&&word(e+0x2f4)==0x101&&death_half(e+0x54a)==hp-12&&
    word(e+0x17ac)==hp&&word(e+0x17b4)==12&&word(e+0x16e8)==20&&e[0x17bf]==1&&
    !memcmp(&expected,&init->random,sizeof(expected)));
   prior_hp=death_half(e+0x54a);memcpy(before,e,bytes);
   CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,rank,&pc)&&!memcmp(before,e,bytes)&&!memcmp(&expected,&init->random,sizeof(expected)));
   uint32_t stun_draw;CHECK(!gh_game_mt_next_0030f348(&expected,&stun_draw));
   CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(e+0x5b4)==(12u<<(stun_draw&1u))&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  }
 }
 memcpy(e,base,bytes);memcpy(p,saved_player,sizeof(saved_player));enemy->motion.motion=saved_motion;enemy->timers=saved_timers;
 enemy->entry.resource=resource;enemy->entry.request=request;memcpy(body->bytes,saved_body,sizeof(saved_body));
 memcpy(init->heat,saved_heat,sizeof(saved_heat));init->random=saved_rng;memcpy(enemy->entry.b.save.bytes+0x1c,&saved_rank,2);
 for(unsigned i=0;i<5;i++)memcpy(give[i].bytes,saved_give[i],0x50);
 free(base);free(before);puts("PASS fresh R102 TXE0 home0: actual6B8/6C0 C0+8C0,138/13C, real prior-hit2E0, DC/E4 blend5; ranks2/3 both mirrors, collision Take+stun exactMT, completed retries and9 exclusions");return 0;
}

#include "registered_em27_exhaustion_fixture.inc"
#include "registered_em27_heat_square_fixture.inc"
/* R102 stamp4: original 0200/TXE0 factory -> registered MD0/0227.
 * Pose/HP are explicit component inputs; Give/Take comes from real collision. */
static int check_registered_em27_triangle(const gh_enemy_actor_bindings *bindings,
 gh_game_title_player *player,const gh_hitarea_object give[5],gh_hitarea_frame *ledger,
 const gh_hitarea_frame_bindings *lb,const uint8_t *elf,size_t elf_size,gh_disc *disc)
{
 gh_enemy_actor_bindings b=*bindings;gh_game_init_state *init=b.entry.init;
 const uint16_t old_room=b.entry.work->room;const gh_game_mt saved_rng=init->random;
 uint8_t heat[sizeof(init->heat)],manager[sizeof(init->enemies)],saved_player[GH_TITLE_PLAYER_BYTES],saved_give[5][0x50];
 memcpy(heat,init->heat,sizeof(heat));memcpy(manager,init->enemies,sizeof(manager));
 memcpy(saved_player,player->view.bytes,sizeof(saved_player));for(unsigned i=0;i<5;i++)memcpy(saved_give[i],give[i].bytes,0x50);
 b.entry.work->room=0x102;b.entry.boot_elf=elf;b.entry.boot_elf_bytes=elf_size;
 size_t room_bytes;uint8_t *room_data=load(disc,"st1/r102.dat",&room_bytes);CHECK(room_data);
 gh_bundle room_bundle;gh_bundle_entry ems;gh_game_prepare prepare={0};gh_room_state room;
 uint8_t game_state=0,stop_flag=1;int loaded=0;gh_em_scene_placements placements={.stop_flag=&stop_flag};
 CHECK(!gh_bundle_open(room_data,room_bytes,&room_bundle)&&!gh_bundle_find(&room_bundle,"EMS",0,&ems)&&
  !gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x102,&game_state)&&
  !gh_room_state_select_002bebc8(&prepare,0x102,0,&room)&&
  !gh_em_scene_load_native_00294b98(&placements,&room,&ems,b.entry.work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 gh_enemy_request request={0};uint32_t pc=0;unsigned row;
 for(row=0;row<64;row++){int spawn=0;int16_t hp=0;
  CHECK(!gh_enemy_request_from_room_00294ca0(&room,row,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&request,&spawn,&hp,&pc));
  if(spawn&&request.entry_number==4)break;
 }
 CHECK(row<64&&request.object_kind==0x202&&request.dependency_kind==0x200&&(request.dependency_flags&1u)&&!request.appearance);
 gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));CHECK(enemy);gh_game_title_player *original=NULL;
 gh_actor_motion_status status=gh_enemy_actor_enter_002905d0(enemy,&b,&request,0,0,&original);
 if(status)fprintf(stderr,"EM27 Give12 factory status%u pc%08X stage%u row%u flags%08X depflags%X\n",status,enemy->frontier,enemy->stage,row,request.flags,request.dependency_flags);
 CHECK(!status&&original==&enemy->entry.object&&enemy->entry.published&&enemy->hitareas.created[0]&&
  enemy->entry.initialize.model.occurrence==0&&word(enemy->entry.object.view.bytes+0x564)==0x227&&
  gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model));
 uint8_t *e=enemy->entry.object.view.bytes,*p=player->view.bytes;gh_hitarea_object *body=&enemy->hitareas.units[0];
 const size_t bytes=enemy->entry.object.view.size;uint8_t *base=malloc(bytes),*before=malloc(bytes);CHECK(base&&before);memcpy(base,e,bytes);
 const gh_actor_motion_bindings motion=enemy->motion.motion.b;const gh_object_view resource=enemy->entry.resource;
 const uint8_t *node,*center;gh_collision_pair_shape shape;CHECK(!gh_hitarea_node_at(body,0,&node,&shape)&&!gh_collision_pair_shape_position(&shape,&center));
 float xyz[3],matrix[16]={0};memcpy(xyz,center,12);xyz[1]-=.75f;for(unsigned i=0;i<4;i++)matrix[i*5]=1;
 memcpy(p+0x80,matrix,64);memcpy(p+0xb0,xyz,12);memcpy(player->view.alias_f0,xyz,12);memset(p+0x100,0,12);
 memcpy(p+0x2f4,&(uint32_t){0x00010b00},4);memcpy(p+0x5e8,&(uint32_t){29},4);memset(p+0x5fc,0,4);memset(p+0x15f4,0,4);
 memcpy(p+0x3ac,&(uint16_t){1},2);memcpy(p+0x1610,&(float){1},4);
 for(unsigned i=0;i<2;i++){memcpy(p+0x1660+4*i,&(uint32_t){1},4);memcpy(p+0x1668+4*i,&(uint32_t){12},4);
  memcpy(p+0x1670+4*i,&(uint32_t){0x12},4);memset(p+0x1678+4*i,0,4);memcpy(p+0x1680+2*i,&(uint16_t){10},2);}
 memset(e+0x54c,0,4);CHECK(!gh_hitarea_object_set_active_001fd668(body,1,&pc)&&
  !gh_player_attack_hitarea_0010a438(&player->view,give,&pc)&&
  !gh_collision_pairs_step_002b9d58(b.shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
  !gh_hitarea_frame_resume_bound_001fdfd8(init,b.entry.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
 const gh_title_player_view *source=NULL;CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view&&
  death_half(body->bytes+0x46)==0x12&&word(body->bytes+0x4c)==12&&!word(body->bytes+0x40)&&death_half(body->bytes+0x44)==10&&word(body->bytes+0x60)==3);
 uint8_t published[0x64];memcpy(published,body->bytes,sizeof(published));
 CHECK(!check_fresh_east_unarmed(enemy,player,give,ledger,lb));
 for(unsigned test=0;test<11;test++){
  memcpy(e,base,bytes);memcpy(body->bytes,published,sizeof(published));enemy->entry.published=1;enemy->entry.resource=resource;enemy->motion.motion.b=motion;
  memcpy(init->heat,heat,sizeof(heat));memset(init->heat+4,0,4);init->heat[0x10]=0;memset(init->enemies+0x514,0,4);
  memcpy(e+0x54a,&(uint16_t){322},2);memcpy(e+0x2f4,&(uint32_t){0x00010700},4);memset(e+0x54c,0,4);memset(e+0x3ac,0,2);
  memcpy(e+0x16d0,&(uint32_t){0x04200502},4);memcpy(e+0x16d4,&(uint32_t){0x08000000},4);memcpy(e+0x16c4,&(uint32_t){2},4);
  memset(e+0x6ec,0,4);memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);memset(e+0x17ca,0,2);
  memset(e+0x17a4,0,12);memset(e+0x5b4,0,8);memcpy(e+0x760,&(float){.25f},4);memcpy(e+0x5a8,&(float){1},4);
  e[0x17b9]=e[0x17ba]=e[0x17bc]=e[0x17bd]=2;e[0x17bb]=1;e[0x17bf]=e[0x17c1]=0;
  gh_game_mt_seed_0030f2b0(&init->random,7);const gh_game_mt initial=init->random;
  if(test==1)memcpy(body->bytes+0x4c,&(uint32_t){11},4);
  if(test==2)memcpy(body->bytes+0x44,&(uint16_t){100},2);
  if(test==3)memcpy(body->bytes+0x60,&(uint32_t){1},4);
  if(test==4)enemy->entry.published=0;
  if(test==5)enemy->entry.resource.source.generation++;
  if(test==6)enemy->motion.motion.b.resource=NULL;
  if(test==7)e[0x17b9]=1;
  if(test==8)e[0x17bd]=1;
  gh_title_player_view counterfeit=player->view;const gh_title_player_view *consumer=test==9?&counterfeit:&player->view;
  gh_game_scene_tables *actors=enemy->b.actors;if(test==10)enemy->b.actors=NULL;
  memcpy(before,e,bytes);gh_enemy202_hit_call call={0};status=gh_enemy202_hit_0020a178(&call,enemy,consumer,1,&pc);
  fprintf(stderr,"EM27 Give12 test%u status%u pc%08X phase%u HP%u state%08X MT%u->%u heat%08X\n",test,status,pc,call.phase,death_half(e+0x54a),word(e+0x2f4),initial.index,init->random.index,word(init->heat+4));
  if(test>0&&test<10){CHECK(status&&!memcmp(before,e,bytes)&&!word(init->heat+4)&&!memcmp(&initial,&init->random,sizeof(initial)));continue;}
  gh_game_mt expected=initial;uint32_t draw=0;CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&((draw&31u)!=3));
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  if(test==10){
   CHECK(status&&pc==0x131e10&&call.phase==4&&death_half(e+0x54a)==310&&word(init->heat+4)==0x40000000u&&!memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&pc==0x131e10&&call.phase==4&&death_half(e+0x54a)==310&&
    word(init->heat+4)==0x40000000u&&!memcmp(&expected,&init->random,sizeof(expected)));
   enemy->b.actors=actors;status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc);
  }
  CHECK(!status&&!pc&&call.phase==5&&call.reacted&&death_half(e+0x54a)==310&&word(e+0x17ac)==322&&word(e+0x17b4)==12&&
   word(e+0x2f4)==0x101&&e[0x17bf]==1&&word(init->heat+4)==0x40000000u&&!memcmp(&expected,&init->random,sizeof(expected)));
  const uint32_t heat_gain=word(init->heat+4);CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&
   death_half(e+0x54a)==310&&word(init->heat+4)==heat_gain&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw));const unsigned stun=12u<<(draw&1u);
  CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(e+0x5b4)==stun&&word(e+0x5b8)==0x42b40000u&&!memcmp(&expected,&init->random,sizeof(expected)));
  for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));call.phase=9;
  CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player->view,&pc)&&call.phase==10&&call.impact.bank==0x58&&call.impact.index==0x10&&
   call.impact.scale==1&&call.impact.mode==-1&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player->view,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 CHECK(!check_registered_em27_heat_square(enemy,player,give,ledger,lb,base,bytes,0));
 CHECK(!check_registered_em27_exhaustion(enemy,player,give,ledger,lb,base,bytes,NULL,NULL,NULL));
 enemy->entry.published=1;enemy->entry.resource=resource;enemy->motion.motion.b=motion;memcpy(e,base,bytes);
 /* R102's exchanged MD0 keeps the 41C pair even when a different
  * street roster changes the serial at 23F118. Exercise both mirrors. */
 gh_actor_motion *idle=&enemy->motion.motion;
 const size_t clip=word(resource.bytes+0x41c),sequence=word(resource.bytes+0x420);
 const uint32_t starts[]={0,0x41a00000u,0x42700000u};
 CHECK(gh_state71_start_bits(0x80000000u)==starts[2]);
 for(unsigned side=0;side<2;side++)for(unsigned serial=0;serial<3;serial++){
  memcpy(e+0x2f4,&(uint32_t){0x7100},4);memcpy(e+0x17d0,&serial,4);
  e[0x17c3]=(uint8_t)side;memset(e+0x568,0,2);
  const uint32_t start=starts[serial];
  const uint16_t flags=(uint16_t)(side*2);
  if(serial){
   CHECK(gh_actor_motion_seek_start_for_motion(&motion,clip,sequence,start,10,flags));
   for(unsigned bad=0;bad<9;bad++){
    gh_actor_motion_call nope={0};
    gh_actor_motion_bindings candidate=motion;
    if(!bad)enemy->entry.resource.source.generation++;
    if(bad==1)candidate.borrowed_resource_handle=1;
    if(bad==2)e[0x2f6]=1;
    if(bad==3)e[0x568]=1;
    const gh_actor_motion_status deny=gh_actor_motion_call_open_parameters_002a8578(
     &nope,idle,&candidate,clip+(bad==4),sequence+(bad==5),bad==6?starts[3-serial]:start,
     bad==7?5:10,bad==8?flags^2:flags,1);
    CHECK(deny==GH_ACTOR_MOTION_UNSUPPORTED&&nope.frontier==0x157568&&!nope.active&&idle->complete);
    enemy->entry.resource=resource;e[0x2f6]=e[0x568]=0;
   }
  }
  gh_actor_motion_call call={0};
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&call,idle,&motion,clip,sequence,start,10,flags,1));
  const gh_actor_motion_status result=gh_actor_motion_call_step_002a8578(&call);
  if(result)fprintf(stderr,"sampled EM27 idle serial%u mirror%u status%u pc%X\n",serial,side,result,call.frontier);
  CHECK(!result&&call.complete&&idle->original_call.complete&&idle->start_frame_bits==start&&
    idle->motion.offset==clip&&idle->sequence_offset==sequence&&idle->flags==flags&&idle->blend_frames==10);
 }
 CHECK(!gh_enemy_actor_shutdown_native(enemy));free(enemy);free(base);free(before);free(room_data);
 b.entry.work->room=old_room;memcpy(init->heat,heat,sizeof(heat));memcpy(init->enemies,manager,sizeof(manager));init->random=saved_rng;
 memcpy(player->view.bytes,saved_player,sizeof(saved_player));for(unsigned i=0;i<5;i++)memcpy(give[i].bytes,saved_give[i],0x50);
 puts("PASS actual R102 stamp4 EMS0200/TXE0 registered MD0/227 skill29 Give12 published collision: HP322to310, selectors2/2/2/1, exact2+1+3MT, stun/58:10, geometry pause/retry and completed retry and9 ledger/source refusals");return 0;
}
