#include "registered_transform_expired_counter_fixture.inc"

/* Reuse the REAL Give/Take ledger retained by each caller below. This owns
 * only independent actor/manager snapshots, never invents a last-hit source. */
static void transform_standing_lethal_checks(gh_enemy_entry *e,gh_enemy_devil_finish *finish,
 const gh_title_player_view *player,unsigned base_power,int normal,uint8_t *save,
 const uint8_t *thresholds)
{
 gh_game_init_state *init=e->b.init,*initial=malloc(sizeof(*initial));TM_CHECK(initial);*initial=*init;
 uint8_t *a=e->object.view.bytes,original[GH_EM202_BYTES],saved_player[GH_TITLE_PLAYER_BYTES];
 memcpy(original,a,sizeof(original));memcpy(saved_player,player->bytes,sizeof(saved_player));
 gh_hitarea_object *body=&finish->hitareas.units[0];uint8_t packet[0x70];memcpy(packet,body->bytes,body->size);
 const gh_object_view resource=e->resource;const gh_boot_work work=*e->b.work;
 uint8_t old_save[GH_CORE_SAVE_BYTES];memcpy(old_save,save,sizeof(old_save));
 for(unsigned multiplier=0;multiplier<2;++multiplier)for(unsigned mode=0;mode<4;++mode)
 for(unsigned selector=0;selector<3;++selector)for(unsigned negative=0;negative<13;++negative){
  const int heat_critical=negative>=11;
  if(heat_critical&&(normal||mode!=1))continue;
  memcpy(a,original,sizeof(original));memcpy(player->bytes,saved_player,sizeof(saved_player));
  memcpy(body->bytes,packet,body->size);*init=*initial;e->resource=resource;*e->b.work=work;
  e->b.work->room=heat_critical?0x100:0x102;memset(save,0,GH_CORE_SAVE_BYTES);
  const unsigned amplified=mode==1||mode==3;const unsigned raw=base_power*(amplified?2u:1u);
  const unsigned damage=normal?raw:multiplier?(3u*raw+1u)/2u:2u*raw;
  const int special=negative==3||negative==10||heat_critical;
  const unsigned hp=negative==1?0u:negative==2?damage+1u:heat_critical?(negative==11?raw+1u:damage):
    special&&damage>5?5u:damage;
  tf_put(a+0x548,(hp<<16)|330u);a[0x622]=(uint8_t)multiplier;
  tf_put(a+0x54c,0);tf_put(a+0x770,0);tf_put(a+0x1740,0);tf_put(a+0x1734,0);tf_put(a+0x17cc,0);
  tf_put(a+0x16d0,0x04200102);tf_put(a+0x16d4,0x08000000);tf_put(a+0x2f4,0x00010001);
  tf_put(a+0x5b4,0);tf_put(a+0x5b8,0);tf_put(a+0x17a4,13);tf_put(a+0x17a8,17);a[0x17b0]=0;
  memcpy(a+0x3ac,&(uint16_t){mode?0x100u:0u},2);memcpy(a+0x17ca,&(uint16_t){mode>=2?1u:0u},2);
  if(mode==3)tf_put(a+0x16d0,word(a+0x16d0)|0x40000u);
  a[0x17bc]=(uint8_t)selector;a[0x17ba]=0;
  tf_put(player->bytes+0x2f4,0x00010b00);tf_put(player->bytes+0x5fc,0);tf_put(player->bytes+0x15f4,normal?0x500u:0x510u);
  tf_put(init->heat,0x42f00000);tf_put(init->heat+4,0x42a00000);tf_put(init->heat+8,0);tf_put(init->heat+12,0x42f00000);init->heat[0x10]=(uint8_t)!normal;
  tf_put(init->enemies+0x514,0);gh_game_mt_seed_0030f2b0(&init->random,19);gh_game_mt expected=init->random;
  if(special){
   tf_put(a+0x16d4,0x08100400u);tf_put(a+0x2f4,0x00011500u);
   memcpy(a+0x3ac,&(uint16_t){(uint16_t)(death_half(a+0x3ac)|0x840u|(negative==10?8u:0u))},2);
  }
  if(negative==4)memcpy(a+0x3ac,&(uint16_t){8},2);
  if(negative==5){tf_put(a+0x2f4,0x00016900);tf_put(a+0x16d0,word(a+0x16d0)|0x2000u);}
  if(negative==6)e->resource.source.generation++;
  if(negative==7)tf_put(body->bytes+0x60,1);
  if(negative==8)tf_put(body->bytes+0x4c,5);
  if(negative==9)tf_put(body->bytes+0x44,base_power==6?0x00070064u:0x0007000au);
  uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));
  const gh_boot_work before_work=*e->b.work;uint8_t manager[sizeof(init->enemies)];memcpy(manager,init->enemies,sizeof(manager));
  uint8_t before_heat[sizeof(init->heat)];memcpy(before_heat,init->heat,sizeof(before_heat));
  gh_enemy202_hit_call call={0};uint32_t pc=0;
  const gh_actor_motion_status result=gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,NULL,player,1,&pc);
  if(negative&&negative!=2&&negative!=3&&!heat_critical){
   TM_CHECK(result&&!call.phase&&!memcmp(a,before,sizeof(before))&&!memcmp(&expected,&init->random,sizeof(expected))&&
    !memcmp(init->heat,before_heat,sizeof(before_heat))&&!death_half(save+0x1c)&&
    !memcmp(init->enemies,manager,sizeof(manager))&&!memcmp(e->b.work,&before_work,sizeof(before_work)));
   continue;
  }
  if(negative==2){
   /* Adjacent nonlethal case still needs its original wall/counter path. */
   TM_CHECK(death_half(a+0x54a)==1&&word(a+0x2f4)!=2);continue;
  }
  const unsigned death=special?0x0202u:2u;
  TM_CHECK(!result&&!pc&&call.reacted&&call.phase==5&&!death_half(a+0x54a)&&word(a+0x2f4)==death&&
   word(a+0x17ac)==hp&&word(a+0x17b4)==raw&&word(a+0x17a4)==13+raw&&word(a+0x17a8)==17+raw&&
   !memcmp(&expected,&init->random,sizeof(expected)));
  if(heat_critical)TM_CHECK(hp>raw&&!gh_enemy_transform_lethal_critical_post(&e->initialize.model.model));
  uint8_t completed[GH_EM202_BYTES];memcpy(completed,a,sizeof(completed));
  uint8_t take_heat[sizeof(init->heat)];memcpy(take_heat,init->heat,sizeof(take_heat));
  for(unsigned retry=0;retry<2;++retry)TM_CHECK(!gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,NULL,player,1,&pc)&&
   !memcmp(a,completed,sizeof(completed))&&!memcmp(&expected,&init->random,sizeof(expected))&&
   !memcmp(init->heat,take_heat,sizeof(take_heat)));
  /* Source certification is checked again even for a retained completed hit. */
  e->resource.source.generation++;
  TM_CHECK(gh_enemy_devil_take_post_00208be0(&call,e,&finish->hitareas,player,thresholds,&pc)&&call.phase==5&&
   !memcmp(a,completed,sizeof(completed))&&!memcmp(&expected,&init->random,sizeof(expected)));
  e->resource=resource;
  uint32_t draw;for(unsigned i=0;i<3;++i)TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  TM_CHECK(!gh_enemy_devil_take_post_00208be0(&call,e,&finish->hitareas,player,thresholds,&pc)&&call.phase==10&&
   call.impact.bank==(mode==3?0u:amplified||normal?0x58u:0u)&&
   call.impact.index==(mode==3?0x40u:amplified?0x12u:normal?0x10u:0x40u)&&
   call.impact.heat_after_critical==(amplified&&mode!=3)&&!death_half(a+0x54a)&&word(a+0x2f4)==death&&
   word(a+0x5b4)==(amplified?15u:5u)&&death_half(save+0x1c)==(amplified?28u:6u)&&
   !memcmp(&expected,&init->random,sizeof(expected))&&
   !memcmp(init->enemies,manager,sizeof(manager))&&!memcmp(e->b.work,&before_work,sizeof(before_work)));
  TM_CHECK(gh_enemy_transform_lethal_critical_post(&e->initialize.model.model)==(special&&mode==1));
  memcpy(completed,a,sizeof(completed));const gh_enemy202_hit_call posted=call;
  uint8_t completed_save[GH_CORE_SAVE_BYTES];memcpy(completed_save,save,sizeof(completed_save));
  uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));
  for(unsigned retry=0;retry<2;++retry)TM_CHECK(!gh_enemy_devil_take_post_00208be0(&call,e,&finish->hitareas,player,thresholds,&pc)&&
   !memcmp(&call,&posted,sizeof(call))&&!memcmp(a,completed,sizeof(completed))&&!memcmp(save,completed_save,sizeof(completed_save))&&
   !memcmp(init->heat,heat,sizeof(heat))&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 memcpy(a,original,sizeof(original));memcpy(player->bytes,saved_player,sizeof(saved_player));memcpy(body->bytes,packet,body->size);
 e->resource=resource;*e->b.work=work;memcpy(save,old_save,sizeof(old_save));*init=*initial;free(initial);
 printf("PASS registered own220 lethal Give7/%u %s: two622 multipliers, SEQ100/17CA clear/forced100, three selectors; zero TakeMT/dead 0002 or 0202, score/stun+3 impactMT once, post reentry and SEQ8/old-source/packet refusals; no room/death-count writes\n",base_power,normal?"ordinary":"Heat");
}

/* Genuine registered factory/model, body shape and PL00 Give/Take ledger. */
/* Give7 -> 20D50C does not read rank. For 220 the first live decision
 * uses 20D0B8, then the rank table at 4322A0. Use the original ledger. */
static void transform_plain_punch_checks(gh_enemy_entry *e,gh_enemy_devil_finish *finish,
 const gh_enemy_actor_bindings *b,const gh_title_player_view *player,unsigned power,
 uint8_t *save,const uint8_t *thresholds)
{
 gh_game_init_state *init=e->b.init,*initial=malloc(sizeof(*initial));TM_CHECK(initial);*initial=*init;
 uint8_t *a=e->object.view.bytes,saved[GH_EM202_BYTES],pl[GH_TITLE_PLAYER_BYTES],card[GH_CORE_SAVE_BYTES];
 memcpy(saved,a,sizeof(saved));memcpy(pl,player->bytes,sizeof(pl));memcpy(card,save,sizeof(card));
 const gh_boot_work work=*e->b.work;
 for(unsigned rank=1;rank<=5;rank++)for(unsigned mode=0;mode<5;mode++){
  memcpy(a,saved,sizeof(saved));*init=*initial;*e->b.work=work;memset(save,0,sizeof(card));
  tf_put(a+0x548,(259u<<16)|330u);tf_put(a+0x54c,0);tf_put(a+0x770,0);tf_put(a+0x1740,0);
  tf_put(a+0x1734,0);tf_put(a+0x17cc,0);tf_put(a+0x16d0,0x04200102);tf_put(a+0x16d4,0x08100000);
  tf_put(a+0x2f4,0x00010101);tf_put(a+0x760,0x3e800000);tf_put(a+0x5a8,0x3f800000);
  tf_put(a+0x5b4,0);tf_put(a+0x5b8,0);memset(a+0x3ac,0,2);memset(a+0x17ca,0,2);
  a[0x17b9]=3;a[0x17ba]=mode==2?3:0;a[0x17bb]=1;a[0x17bc]=0;a[0x17bf]=0;a[0x17c1]=0;
  tf_put(player->bytes+0x2f4,0x00010b00);tf_put(player->bytes+0x15f4,0x520);tf_put(player->bytes+0x5fc,0);
  tf_put(init->heat,0x42f00000);tf_put(init->heat+4,0x42a00000);tf_put(init->heat+8,0);tf_put(init->heat+12,0x42f00000);
  init->heat[0x10]=0;tf_put(init->enemies+0x514,0);
  if(mode==3)tf_put(a+0x16d4,word(a+0x16d4)|0x40000u);
  if(mode==4)tf_put(a+0x5a8,0x7fc00000);
  gh_game_mt expected;uint32_t draw=0,pc=0;
  for(unsigned seed=0;seed<128;seed++){
   gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
   TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   if(((draw&7u)==3u)==(mode==1))break;
  }
  TM_CHECK(((draw&7u)==3u)==(mode==1));
  gh_enemy202_hit_call hit={0};
  if(mode>=2){
   uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));const gh_game_mt rng=init->random;
   TM_CHECK(gh_enemy_devil_hit_0020a178(&hit,e,&finish->hitareas,b->actors,player,rank,&pc)&&
    pc==0x20d398&&!hit.phase&&!memcmp(a,before,sizeof(before))&&!memcmp(&rng,&init->random,sizeof(rng)));
   continue;
  }
  const gh_actor_motion_status first=gh_enemy_devil_hit_0020a178(&hit,e,&finish->hitareas,NULL,player,rank,&pc);
  if(!mode){
   TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw)); /* rank threshold, one hit cannot reach it */
   TM_CHECK(!first&&!pc&&hit.phase==5&&hit.reacted&&a[0x17bf]==1&&death_half(a+0x54a)==259-power&&
    !memcmp(&expected,&init->random,sizeof(expected)));
   TM_CHECK(!gh_enemy_devil_hit_0020a178(&hit,e,&finish->hitareas,NULL,player,rank,&pc)&&hit.phase==5&&
    death_half(a+0x54a)==259-power&&a[0x17bf]==1&&!memcmp(&expected,&init->random,sizeof(expected)));
   TM_CHECK(!gh_enemy_devil_hit_0020a178(&hit,e,&finish->hitareas,b->actors,player,rank,&pc)&&
    hit.reacted&&word(a+0x2f4)==1&&death_half(a+0x54a)==259-power);
  }else TM_CHECK(!first&&!hit.reacted&&word(a+0x2f4)==0x01001200&&death_half(a+0x54a)==259&&
    !a[0x17bf]&&word(a+0x17c4)==UINT32_MAX&&!death_half(a+0x17c8));
  TM_CHECK(hit.phase==5&&word(a+0x17ac)==259&&word(a+0x17b4)==power&&
   !memcmp(&expected,&init->random,sizeof(expected)));
  for(unsigned axis=0;axis<3;axis++)TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  TM_CHECK(!gh_enemy_devil_take_post_00208be0(&hit,e,&finish->hitareas,player,thresholds,&pc)&&
   hit.phase==10&&hit.impact.bank==0x58&&hit.impact.index==0x10&&word(a+0x5b4)==5&&
   death_half(save+0x1c)==6&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 memcpy(a,saved,sizeof(saved));memcpy(player->bytes,pl,sizeof(pl));memcpy(save,card,sizeof(card));
 *e->b.work=work;*init=*initial;free(initial);
}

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
 if(!normal)transform_plain_punch_checks(e,finish,b,&player.view,base_power,save,thresholds);
 transform_standing_lethal_checks(e,finish,&player.view,base_power,normal,save,thresholds);
 if(normal&&base_power==4)transform_expired_counter_checks(e,finish,&player.view,thresholds);
 if(normal&&base_power==4){
  /* A real 25825C stun loop at frame 22. The resistance timer denies
   * the counter draw. A second call must leave the first damage intact. */
  gh_actor_model *model=&e->initialize.model.model;
  const gh_actor_motion *prior=model->motion_owner;TM_CHECK(prior);
  gh_game_init_state *paused=malloc(sizeof(*paused));TM_CHECK(paused);*paused=*init;
  for(unsigned mirror=0;mirror<2;mirror++){
   *init=*paused;memcpy(a,saved,sizeof(saved));memcpy(body->bytes,packet,body->size);
   gh_actor_motion stun=*prior;model->motion_owner=&stun;
   tf_put(a+0x2f4,0xf01);a[0x17c3]=(uint8_t)mirror;tf_put(a+0x6ec,0);
   gh_actor_motion_call start={0};
   TM_CHECK(!gh_actor_motion_call_open_parameters_002a8578(&start,&stun,&stun.b,
     word(resource.bytes+0x5f0),word(resource.bytes+0x5f4),0,3,2*mirror,1)&&
     !gh_actor_motion_call_step_002a8578(&start)&&start.complete);
   tf_put(a+0x2f4,0x10f01);tf_put(a+0x548,(141u<<16)|330u);tf_put(a+0x54c,0);
   tf_put(a+0x16d0,0x04200182);tf_put(a+0x16d4,0x08100000);
   tf_put(a+0x770,0);tf_put(a+0x1740,0);tf_put(a+0x1734,0);tf_put(a+0x17cc,0x42480000);
   tf_put(a+0x3ac,0);a[0x17ba]=a[0x17bc]=0;
   stun.sequence_time=22;tf_put(a+0x41c,0x41b00000);tf_put(a+0x430,0x41b80000);
   init->heat[0x10]=0;tf_put(init->heat+4,0x42a00000);tf_put(init->heat+12,0x42f00000);
   tf_put(player_bytes+0x15f4,0x520);tf_put(player_bytes+0x5fc,0);
   gh_enemy202_hit_call punch={0};const gh_game_mt rng=init->random;
   uint8_t snapshot[GH_EM202_BYTES];memcpy(snapshot,a,sizeof(snapshot));
   for(unsigned bad=0;bad<6;bad++){
    if(!bad)stun.original_call.candidate_offset++;
    if(bad==1)a[0x17c3]^=1;
    if(bad==2)tf_put(a+0x17cc,0);
    if(bad==3)a[0x16d0]&=0x7f;
    if(bad==4)tf_put(a+0x41c,0);
    if(bad==5)tf_put(a+0x2f4,0x80f01);
    uint8_t refused[GH_EM202_BYTES];memcpy(refused,a,sizeof(refused));
    TM_CHECK(gh_enemy_devil_hit_0020a178(&punch,e,&finish->hitareas,NULL,&player.view,1,&pc)&&
      pc==0x20a394&&!punch.phase&&!memcmp(a,refused,sizeof(refused))&&!memcmp(&rng,&init->random,sizeof(rng)));
    if(!bad)stun.original_call.candidate_offset--;
    memcpy(a,snapshot,sizeof(snapshot));
   }
   for(unsigned retry=0;retry<2;retry++){
    TM_CHECK(!gh_enemy_devil_hit_0020a178(&punch,e,&finish->hitareas,NULL,&player.view,1,&pc)&&
      !pc&&punch.phase==5&&punch.reacted&&word(a+0x2f4)==0x101&&
      death_half(a+0x54a)==137&&word(a+0x17ac)==141&&word(a+0x17b4)==4&&
      !memcmp(&rng,&init->random,sizeof(rng)));
   }
   model->motion_owner=prior;
  }
  memcpy(a,saved,sizeof(saved));*init=*paused;free(paused);
 }
 for(unsigned attack=0;attack<(normal?3u:6u);++attack)for(unsigned amplified=0;amplified<2;++amplified)
 for(unsigned selector=0;selector<3;++selector){
  if(normal&&!amplified)continue;
  memcpy(a,saved,sizeof(saved));memcpy(body->bytes,packet,body->size);memset(save,0,sizeof(save));
  tf_put(a+0x548,0x014a014a);tf_put(a+0x54c,0);tf_put(a+0x770,0);tf_put(a+0x1740,0);tf_put(a+0x1734,0);tf_put(a+0x17cc,0);
  tf_put(a+0x16d0,0x04200102);tf_put(a+0x16d4,0x08100400);
  tf_put(a+0x2f4,attack==2?0x00010001:attack?0x00016b00:0x00011500);
  tf_put(player_bytes+0x2f4,normal?0x00010600u:attack==2?0x0b00:0x00010b00);
  tf_put(player_bytes+0x5e8,normal?29u:13u);tf_put(player_bytes+0x15f4,normal?0x500u:0x510u);
  tf_put(a+0x5b4,0);tf_put(a+0x5b8,0);
  if(attack==3){
   tf_put(a+0x2f4,0x31600);tf_put(a+0x16d0,0x04300102);tf_put(a+0x16d4,0x08100000);
   tf_put(player_bytes+0x2f4,0x10001);tf_put(player_bytes+0x15f4,0x10);
  }
  if(attack>=4){
   tf_put(a+0x16d0,0x04200502);tf_put(a+0x16d4,0x08100000);
   tf_put(player_bytes+0x2f4,attack==4?0x01000600:0x02010600);
   tf_put(player_bytes+0x15f4,0x410);
  }
  const uint16_t seq=attack==3?(amplified?0x9c1:0x8c1):amplified?0x940:0;
  memcpy(a+0x3ac,&seq,2);memset(a+0x17ca,0,2);a[0x17bc]=(uint8_t)selector;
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
   * clear17CA -> forced100 order. Dep220 omits the wall probe. */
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
     if(!alive)TM_CHECK(!result&&!pc&&edge.phase==5&&edge.reacted&&word(a+0x2f4)==0x0202&&
      !death_half(a+0x54a)&&word(a+0x17ac)==damage&&word(a+0x17b4)==raw&&
      !memcmp(&before_init->random,&init->random,sizeof(init->random)));
     else TM_CHECK(!result&&!pc&&edge.phase==5&&edge.reacted&&death_half(a+0x54a)==1&&
       word(a+0x17ac)==damage+1&&word(a+0x17b4)==raw);
     memcpy(a,before,sizeof(before));*init=*before_init;free(before_init);
    }
   }
   memcpy(a,original,sizeof(original));*init=*initial;free(initial);
  }
  /* 43D8D0 selects 24C028 with no scene dependency, including on retry. */
  const gh_actor_motion_status first=gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,NULL,&player.view,1,&pc);
  fprintf(stderr,"TRANSFORM_TAKE attack%u amp%u selector%u status%u pc%08X phase%u hp%u/%u MT%u/%u heat%u state%X seq%X flags%X/%X\n",
    attack,amplified,selector,first,pc,call.phase,death_half(a+0x54a),hp,init->random.index,expected.index,
    init->heat[0x10],word(a+0x2f4),death_half(a+0x3ac),word(a+0x16d0),word(a+0x16d4));
  TM_CHECK(!first&&!pc&&call.phase==5&&call.reacted&&death_half(a+0x54a)==hp&&
    word(a+0x2f4)==reaction&&!memcmp(&expected,&init->random,sizeof(expected)));
  uint8_t paused[GH_EM202_BYTES];memcpy(paused,a,sizeof(paused));
  /* Re-entry and post-Take still own this punch when PL00 returns to idle. */
  if(attack==5)tf_put(player_bytes+0x2f4,0x10000);
  TM_CHECK(!gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,NULL,&player.view,1,&pc)&&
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
static void transform_triangle_take_component(gh_enemy_entry *,gh_enemy_devil_finish *,const gh_enemy_actor_bindings *,const gh_effect_create_bindings *);
static void transform_heat_take_component(gh_enemy_entry *e,gh_enemy_devil_finish *finish,
 const gh_enemy_actor_bindings *b, const gh_effect_create_bindings *effects)
{
 transform_triangle_take_component(e,finish,b,effects);
 transform_exhaustion_take_component(e,finish,b);
 transform_punch_packet(e,finish,b,6,10,0);
 transform_punch_packet(e,finish,b,3,100,0);
 transform_punch_packet(e,finish,b,4,100,0);
 transform_punch_packet(e,finish,b,4,100,1);
 puts("PASS registered own220 PL00 Give7/6, 7/3, 7/4: attack, recovery, chained reaction, SEQ100, selectors0/1/2, ray retry, source refusal and post stun/impact MT");
}

/* Heat exhaustion and the recovery kick both reach the inactive Give2A branch. */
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
 for(unsigned sample=0;sample<4;++sample)for(unsigned selector=0;selector<3;++selector){
  const int wake=sample==3;
  const unsigned power=wake?10:5;
  tf_put(packet+0x4c,power);
  memcpy(a,saved,sizeof(saved));memcpy(body->bytes,packet,body->size);memset(save,0,sizeof(save));
  const uint16_t initial_hp=sample==2?330:sample?299:217;
  tf_put(a+0x548,(uint32_t)initial_hp<<16|initial_hp);tf_put(a+0x54c,0);tf_put(a+0x770,0);
  tf_put(a+0x1740,0);tf_put(a+0x1734,0);tf_put(a+0x17cc,0);tf_put(a+0x5b4,0);tf_put(a+0x5b8,0);
  tf_put(a+0x16d0,sample==2?0x0c200502:0x04200102);tf_put(a+0x16d4,0x08100000);
  /* east91: the authentic Give2A interrupts EM20's1200/phase6. */
  tf_put(a+0x2f4,sample==2?0x00061200:0x00010001);
  memset(a+0x3ac,0,2);memset(a+0x17ca,0,2);a[0x17bc]=(uint8_t)selector;
  tf_put(a+0x16e8,37);tf_put(a+0x16ec,0);
  tf_put(player_bytes+0x2f4,0x00010900);tf_put(player_bytes+0x15f4,0x10);
  player_bytes[0x1684]=1;tf_put(player_bytes+0x5fc,0);
  if(wake){
   /* Retain the actual registered contact and substitute the two 11B2E8
    * parameters for the recovery sample, before any damage is applied. */
   tf_put(a+0x2f4,0x11500);tf_put(a+0x16d4,0x08100400);
   tf_put(player_bytes+0x2f4,0x01010401);tf_put(player_bytes+0x15f4,0x20);
   player_bytes[0x1684]=0;
   for(unsigned side=0;side<2;side++){
    tf_put(player_bytes+0x1660+4*side,0x17);tf_put(player_bytes+0x1668+4*side,10);
    tf_put(player_bytes+0x1670+4*side,0x2a);tf_put(player_bytes+0x1678+4*side,0);
   }
   tf_put(player_bytes+0x1680,0x000a000a);
  }
  tf_put(init->heat,0);tf_put(init->heat+4,0x42a00000);tf_put(init->heat+8,0);tf_put(init->heat+12,0x42f00000);init->heat[0x10]=0;
  gh_game_mt_seed_0030f2b0(&init->random,7);gh_game_mt expected=init->random;uint32_t draw;
  if(selector==1)TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));
  if(!sample&&!selector&&gh_enemy_entry_standing_transform(e)){
   /* The activation packet interrupts 21F5A4 before the attack ends.
    * Use the same live source, target and Give2A/5 as the exhaustion tests. */
   const uint16_t room=e->b.work->room;e->b.work->room=0x102;
   gh_game_init_state *active=malloc(sizeof(*active));TM_CHECK(active);*active=*init;
   gh_actor_model *model=&e->initialize.model.model;
   const gh_actor_motion *previous=model->motion_owner;TM_CHECK(previous);
   gh_actor_motion live=*previous;model->motion_owner=&live;
   tf_put(a+0x2f4,0x1500);tf_put(a+0x548,(194u<<16)|330);a[0x17c3]=0;
   tf_put(a+0x16d4,0x08100400);a[0x17b9]=3;a[0x17ba]=0;a[0x17bd]=1;
   gh_actor_motion_call open={0};
   TM_CHECK(!gh_actor_motion_call_open_parameters_002a8578(&open,&live,&live.b,
     word(resource.bytes+0x1c30),word(resource.bytes+0x1c34),0,10,0,1)&&
     !gh_actor_motion_call_step_002a8578(&open)&&open.complete);
   tf_put(a+0x2f4,0x11500);tf_put(a+0x3ac,0x40);live.sequence_time=18;
   memcpy(a+0x41c,&live.sequence_time,4);memcpy(a+0x430,&(float){19.f},4);
   tf_put(player_bytes+0x2f4,0x10800);init->heat[0x10]=1;
   gh_enemy202_hit_call wave={0};gh_game_mt prior=init->random;
   for(unsigned bad=0;bad<3;bad++){
    if(!bad)live.original_call.candidate_offset++;
    if(bad==1)player_bytes[0x1684]=0;
    if(bad==2)tf_put(body->bytes+0x4c,6);
    TM_CHECK(gh_enemy_devil_hit_0020a178(&wave,e,&finish->hitareas,NULL,&player.view,2,&pc)&&
     !wave.phase&&death_half(a+0x54a)==194&&!memcmp(&prior,&init->random,sizeof(prior)));
    live.original_call.candidate_offset=live.sequence_offset;player_bytes[0x1684]=1;tf_put(body->bytes+0x4c,5);
   }
   TM_CHECK(!gh_enemy_devil_hit_0020a178(&wave,e,&finish->hitareas,NULL,&player.view,2,&pc)&&
     wave.phase==5&&wave.reacted&&word(a+0x2f4)==0x101&&death_half(a+0x54a)==189&&
     word(a+0x17b4)==5&&!memcmp(&prior,&init->random,sizeof(prior)));
   TM_CHECK(!gh_enemy_devil_hit_0020a178(&wave,e,&finish->hitareas,NULL,&player.view,2,&pc)&&
     death_half(a+0x54a)==189&&!memcmp(&prior,&init->random,sizeof(prior)));
   model->motion_owner=previous;e->b.work->room=room;*init=*active;free(active);
   tf_put(player_bytes+0x2f4,0x10900);memcpy(a,before,sizeof(before));memset(save,0,sizeof(save));
  }
  static const unsigned corrupt[]={0x1660,0x1664,0x1668,0x166c,0x1670,0x1674,0x1678,0x167c,0x1680,0x1682,0x15f4,0x2f7};
  for(unsigned bad=0;bad<10+(wake?sizeof(corrupt)/sizeof(*corrupt):0);++bad){
   memcpy(a,before,sizeof(before));memcpy(body->bytes,packet,body->size);e->resource=resource;
   if(bad>=10)player_bytes[corrupt[bad-10]]^=1;
   if(bad==0)tf_put(body->bytes+0x4c,6);
   if(bad==1)tf_put(body->bytes+0x60,1);
   if(bad==2)e->resource.source.generation++;
   if(bad==3)player_bytes[0x1684]^=1;
   if(bad==4)memcpy(a+0x54a,&(uint16_t){(uint16_t)power},2);
   if(bad==5)memcpy(a+0x3ac,&(uint16_t){0x100},2);
   if(bad==6)tf_put(a+0x16d4,word(a+0x16d4)|0x40000u);
   if(bad==7)memcpy(a+0x3ac,&(uint16_t){8},2);
   if(bad==8)memcpy(a+0x54a,&(uint16_t){0},2);
   if(bad==9)init->heat[0x10]=1;
   uint8_t denied_actor[GH_EM202_BYTES];memcpy(denied_actor,a,sizeof(denied_actor));
   gh_enemy202_hit_call denied={0};gh_game_mt unchanged=init->random;
   TM_CHECK(gh_enemy_devil_hit_0020a178(&denied,e,&finish->hitareas,NULL,&player.view,1,&pc)&&
    !denied.phase&&!memcmp(a,denied_actor,sizeof(before))&&!memcmp(&unchanged,&init->random,sizeof(unchanged)));
   if(bad>=10)player_bytes[corrupt[bad-10]]^=1;
   player_bytes[0x1684]=(uint8_t)!wake;init->heat[0x10]=0;
  }
  memcpy(a,before,sizeof(before));memcpy(body->bytes,packet,body->size);e->resource=resource;
  gh_enemy202_hit_call call={0};
  TM_CHECK(!gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,NULL,&player.view,1,&pc)&&
   call.phase==5&&call.reacted&&word(a+0x2f4)==0x101&&death_half(a+0x54a)==initial_hp-power&&
   word(a+0x17b4)==power&&word(a+0x16e8)==37&&!word(a+0x16ec)&&!word(init->heat)&&
   !memcmp(&expected,&init->random,sizeof(expected)));
  TM_CHECK(!gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,NULL,&player.view,1,&pc)&&
   death_half(a+0x54a)==initial_hp-power&&!memcmp(&expected,&init->random,sizeof(expected)));
  TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));const unsigned stun=8u<<(draw&1u);
  for(unsigned i=0;i<3;++i)TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  TM_CHECK(!gh_enemy_devil_take_post_00208be0(&call,e,&finish->hitareas,&player.view,thresholds,&pc)&&
   call.phase==10&&call.impact.bank==0x58&&call.impact.index==0x10&&
   /* Rank 1 scales the original 16 points by 1.5 at 1FA280. */
   death_half(a+0x54a)==initial_hp-power&&word(a+0x5b4)==stun&&death_half(save+0x1c)==24&&
   !memcmp(&expected,&init->random,sizeof(expected)));
 }
 TM_CHECK(!gh_hitarea_shapes_abort_object(&give,&pc)&&!gh_hitarea_object_release_empty_001fe278(&give,&pc));
 TM_CHECK(!gh_hitarea_forget_actor_native(init,&player.view));
 memcpy(a,saved,sizeof(saved));memcpy(body->bytes,body_saved,body->size);e->resource=resource;e->b.save=old_save;*init=*saved_init;free(saved_init);
}
/* Genuine ordinary triangle packet; heading makes both directional counters decline. */
/* Refuse each direct cue once. The previous C1, mirror draw and accepted
 * cue are observable across the two different stops in 2557F8. */
static gh_actor_motion_status transform_air_cue(void *opaque,const gh_motion_sound_request *r,
 uint32_t *handle,uint32_t *pc)
{
 unsigned *calls=opaque;
 TM_CHECK(*calls<4&&r->model&&r->actor==&r->model->enemy_entry->object.view&&
    r->bank==(*calls<2?1:0)&&r->program==(*calls<2?4:0xf6));
 *handle=0;*pc=0x2cba48;
 if(!((*calls)++&1))return GH_ACTOR_MOTION_CALLEE;
 *handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
}

static void transform_air_checks_once(gh_enemy_move_actor runtime,const gh_title_player_view *player)
{
 gh_enemy_entry *e=runtime.entry;gh_game_init_state *init=e->b.init;
 gh_actor_model *model=&e->initialize.model.model;uint8_t *a=e->object.view.bytes;
 uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));
 const gh_game_mt saved=init->random;gh_game_mt next=saved;
 gh_actor_motion lift=*runtime.motion;unsigned calls=0;uint32_t draw;
 lift.b.sound=transform_air_cue;lift.b.sound_context=&calls;
 const gh_actor_motion *old=model->motion_owner;model->motion_owner=&lift;runtime.motion=&lift;
 gh_enemy202_move move={.stage=8,.devil_selector=transform_reaction_unused_selector};
 lift.original_call.candidate_offset++;
 TM_CHECK(gh_enemy_devil_move_00208be0(&move,&runtime,player,e->b.boot_elf,e->b.boot_elf_bytes)&&
    move.frontier==0x24c0f0&&!move.state1_phase&&!calls&&!memcmp(&next,&init->random,sizeof(next)));
 lift.original_call.candidate_offset--;
 /* A different appearance does not excuse a mismatched raw receipt
  * or an illegal registered request. Both stop before the mirror MT. */
 const uint32_t native_flags = word(a + 0x1644), dependency_flags = e->request.dependency_flags;
 tf_put(a + 0x1644, native_flags ^ 1u);
 TM_CHECK(gh_enemy_devil_move_00208be0(&move, &runtime, player, e->b.boot_elf, e->b.boot_elf_bytes) &&
          move.frontier == 0x24c0f0 && !move.state1_phase && !calls &&
          !memcmp(&next, &init->random, sizeof(next)));
 tf_put(a + 0x1644, native_flags);
 e->request.dependency_flags = dependency_flags ^ 1u;
 TM_CHECK(gh_enemy_devil_move_00208be0(&move, &runtime, player, e->b.boot_elf, e->b.boot_elf_bytes) &&
          move.frontier == 0x24c0f0 && !move.state1_phase && !calls &&
          !memcmp(&next, &init->random, sizeof(next)));
 e->request.dependency_flags = dependency_flags;
 TM_CHECK(!gh_game_mt_next_0030f348(&next,&draw));
 for(unsigned retry=0;retry<2;retry++){
  int rc=gh_enemy_devil_move_00208be0(&move,&runtime,player,e->b.boot_elf,e->b.boot_elf_bytes);
  if(move.frontier!=0x2cba48)fprintf(stderr,"air%u rc%d pc%X stage%u calls%u\n",retry,rc,move.frontier,move.state1_phase,calls);
  TM_CHECK(rc==GH_ACTOR_MOTION_CALLEE&&move.frontier==0x2cba48&&calls==1+2*retry&&
     gh_actor_motion_bound_transform_air(&lift,0)&&!gh_actor_motion_bound_transform_air(&lift,1)&&
     lift.motion.offset==word(e->resource.bytes+0x1d10)&&lift.flags==2u*(draw&1)&&
     !memcmp(&next,&init->random,sizeof(next)));
  e->resource.source.generation++;
  TM_CHECK(gh_enemy_devil_move_00208be0(&move,&runtime,player,e->b.boot_elf,e->b.boot_elf_bytes)&&
     calls==1+2*retry&&!memcmp(&next,&init->random,sizeof(next)));
  e->resource.source.generation--;
 }
 TM_CHECK(!gh_game_mt_next_0030f348(&next,&draw));
 (void)gh_enemy_devil_move_00208be0(&move,&runtime,player,e->b.boot_elf,e->b.boot_elf_bytes);
 TM_CHECK(calls==4&&word(a+0x2f4)==0x010901&&word(a+0x16ec)==150&&
    !word(a+0x16e8)&&!word(a+0x16dc)&&!memcmp(&next,&init->random,sizeof(next)));
 /* Simulate the floor ray's transition. 255D70 must use 5D8, not lift+8. */
 tf_put(a+0x2f4,0x020901);
 gh_enemy202_move land={.stage=8,.devil_selector=transform_reaction_unused_selector};
 for(unsigned retry=0;retry<2;retry++){
  int rc=gh_enemy_devil_move_00208be0(&land,&runtime,player,e->b.boot_elf,e->b.boot_elf_bytes);
  TM_CHECK(rc&&land.frontier==0x306528&&land.death_effect_create.active&&
     land.death_effect_create.configuration_death_part_zero==3&&
     gh_actor_motion_bound_transform_air(&lift,1)&&lift.motion.offset==word(e->resource.bytes+0x5d8)&&
     !memcmp(&next,&init->random,sizeof(next)));
 }
 model->motion_owner=old;init->random=saved;memcpy(a,before,sizeof(before));
}

/* This is a callee-input invariance check on the existing real registered
 * resource and completed Give12 refund. It does not claim to replay a new
 * constructor:00400000 is the original opening child request, while the
 * surrounding fixture supplies the alternate waiting child. */
static void transform_air_checks(gh_enemy_move_actor runtime, const gh_title_player_view *player)
{
  gh_enemy_entry *e = runtime.entry;
  uint8_t *p = e->object.view.bytes;
  const uint32_t flags = e->request.flags, native_flags = word(p + 0x1644);
  const uint16_t room = e->b.work->room;
  transform_air_checks_once(runtime, player);
  e->request.flags = 0x00400000u;
  e->b.work->room = 0x100;
  tf_put(p + 0x1644, e->request.flags);
  TM_CHECK(gh_enemy_entry_has_registered_transform_resource(e));
  transform_air_checks_once(runtime, player);
  e->request.flags = flags;
  e->b.work->room = room;
  tf_put(p + 0x1644, native_flags);
  puts(
      "PASS shared2557F8 real fall refund across standing/wait appearance inputs, bad request/appearance and epoch refusals, cue retry and exact mirror MT");
}

static void transform_triangle_take_component(gh_enemy_entry *e,gh_enemy_devil_finish *finish,
 const gh_enemy_actor_bindings *b, const gh_effect_create_bindings *effects)
{
 const uint32_t original_room=e->b.work->room;
 const int street=e->request.dependency_kind==0x221;
 if(!street)e->b.work->room=0x102;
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
 if(street){
  gh_actor_model *model=&e->initialize.model.model;
  const gh_actor_motion *prior=model->motion_owner;
  const int alternate=e->request.flags==0x01000000u;
  TM_CHECK(prior&&prior->motion.offset==word(resource.bytes+(alternate?0x1cf0:0x1ce8)));
  gh_actor_motion exit_clip=*prior;model->motion_owner=&exit_clip;
  tf_put(init->heat,0);tf_put(init->heat+4,0x42a00000);tf_put(init->heat+8,0);tf_put(init->heat+12,0x42f00000);
  const gh_game_mt before=init->random;
  if(alternate){
   gh_actor_motion_call start={0};
   tf_put(a+0x2f4,0x20e01);a[0x17c3]=0;
   TM_CHECK(!gh_actor_motion_call_open_parameters_002a8578(&start,&exit_clip,&exit_clip.b,
     word(resource.bytes+0x1d48),word(resource.bytes+0x1d4c),0,3,0,1)&&
     !gh_actor_motion_call_step_002a8578(&start)&&start.complete&&exit_clip.motion.frames==31);
   exit_clip.sequence_time=30.f;exit_clip.sequence_window=1.f;
   memcpy(a+0x41c,&exit_clip.sequence_time,4);memcpy(a+0x430,&exit_clip.sequence_time,4);
   a[0x436]=1;tf_put(a+0x2f4,0x6b00);tf_put(a+0x548,0x014a014a);
   tf_put(a+0x54c,0);tf_put(a+0x770,0);tf_put(a+0x1740,0);tf_put(a+0x1734,0);tf_put(a+0x17cc,0);
   tf_put(a+0x16d0,0x04000102);tf_put(a+0x16d4,0x100000);
   tf_put(a+0x16e8,0);tf_put(a+0x16ec,0);memset(a+0x3ac,0,2);memset(a+0x17ca,0,2);
   a[0x622]=1;
   init->heat[0x10]=1;
   for(unsigned bad=0;bad<5;bad++){
    if(!bad)e->resource.source.generation++;
    if(bad==1)tf_put(body->bytes+0x4c,11);
    if(bad==2)a[0x436]=0;
    if(bad==3)exit_clip.original_call.blend_frames=4;
    if(bad==4)tf_put(a+0x564,0x220);
    gh_enemy202_hit_call denied={0};
    TM_CHECK(gh_enemy_devil_hit_0020a178(&denied,e,&finish->hitareas,NULL,&player.view,5,&pc)&&
     !denied.phase&&death_half(a+0x54a)==330&&!memcmp(&before,&init->random,sizeof(before)));
    e->resource=resource;memcpy(body->bytes,packet,body->size);a[0x436]=1;
    exit_clip.original_call.blend_frames=3;tf_put(a+0x564,0x221);
   }
   gh_enemy202_hit_call call={0};
   for(unsigned repeat=0;repeat<2;repeat++){
    TM_CHECK(!gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,NULL,&player.view,5,&pc)&&
      call.phase==5&&call.reacted&&word(a+0x2f4)==0x101&&word(a+0x17ac)==330&&
      word(a+0x17b4)==12&&death_half(a+0x54a)==312&&word(a+0x16e8)==20&&
      !memcmp(&before,&init->random,sizeof(before)));
   }
  }
  /* Counter-hit during both combo attacks and close/far 21E760 strikes.
   * Re-enter the same completed contact without rolling or paying twice. */
  init->heat[0x10]=0;
  tf_put(player_bytes+0x15f4,0x520);
  for(unsigned strike=0;strike<6;strike++)for(unsigned fall_mirror=0;fall_mirror<(strike<3?2u:1u);fall_mirror++){
   const int second=strike==1,melee=strike>=2,jump=strike>=3,air=strike>=4;
   memcpy(a,saved,sizeof(saved));exit_clip=*prior;
   tf_put(a+0x770,0);tf_put(a+0x1740,0);tf_put(a+0x1734,0);tf_put(a+0x17cc,0);
   tf_put(a+0x16ec,jump?75:0);tf_put(a+0x570,0xffff);
   const unsigned row=jump?0x1c28:melee?0x1c30:second?0x1c90:0x1c7c;
   const uint32_t blend=melee?10:second?2:5;
   tf_put(a+0x2f4,melee?0x1500:second?0x41600:0x21600);
   tf_put(a+0x548,(312u<<16)|330);tf_put(a+0x54c,0);memset(a+0x17ca,0,2);
   tf_put(a+0x16d0,0x04200102);tf_put(a+0x16d4,0x08100400);
   tf_put(a+0x16e8,20);tf_put(a+0x5a8,0x3f800000);a[0x17c3]=(uint8_t)fall_mirror;
   gh_actor_motion_call bind={0};
   gh_actor_motion_status rc=gh_actor_motion_call_open_parameters_002a8578(&bind,&exit_clip,&exit_clip.b,
    word(resource.bytes+row),word(resource.bytes+row+(jump?4:8)),0,blend,2u*fall_mirror,1);
   if(!rc)rc=gh_actor_motion_call_step_002a8578(&bind);
   if(rc)fprintf(stderr,"child strike row%X status%u pc%X\n",row,rc,bind.frontier);
   TM_CHECK(!rc&&bind.complete);
   tf_put(a+0x2f4,melee?0x11500:second?0x51600:0x31600);
   /* The sample at 7.5 is standing even when the next time is 8.
    * At 8 both the half and full update window enter 20BA3C. */
   exit_clip.sequence_window=jump&&strike!=5?.5f:1.f;
   exit_clip.sequence_time=air?8.f:jump?7.5f:melee?10.f:12.f;
   const float next_time=exit_clip.sequence_time+exit_clip.sequence_window;
   memcpy(a+0x41c,&exit_clip.sequence_time,4);memcpy(a+0x430,&next_time,4);
   memcpy(a+0x3ac,&(uint16_t){air?0x924:jump?0x900:melee?0x940:0x9c0},2);
   for(unsigned bad=0;bad<3;++bad){
    if(!bad)exit_clip.original_call.candidate_offset++;
    if(bad==1)a[0x3ac]^=1;
    if(bad==2)tf_put(a+0x1644,0);
    gh_enemy202_hit_call denied={0};
    TM_CHECK(gh_enemy_devil_hit_0020a178(&denied,e,&finish->hitareas,NULL,&player.view,5,&pc)&&
     !denied.phase&&death_half(a+0x54a)==312&&!memcmp(&before,&init->random,sizeof(before)));
    if(!bad)exit_clip.original_call.candidate_offset--;
    if(bad==1)a[0x3ac]^=1;
    if(bad==2)tf_put(a+0x1644,e->request.flags);
   }
   gh_enemy202_hit_call critical={0};
   for(unsigned repeat=0;repeat<2;repeat++){
    TM_CHECK(!gh_enemy_devil_hit_0020a178(&critical,e,&finish->hitareas,NULL,&player.view,5,&pc)&&
      critical.phase==5&&critical.reacted&&word(a+0x2f4)==0x701&&word(a+0x17ac)==312&&
      word(a+0x17b4)==24&&death_half(a+0x54a)==288&&word(a+0x16e8)==(jump?20u:40u)&&
      word(a+0x16ec)==(jump?75u:0u)&&
      !memcmp(&before,&init->random,sizeof(before)));
   }
   TM_CHECK(gh_enemy_transform_critical_fall(model));
   exit_clip.original_call.candidate_offset++;
   TM_CHECK(!gh_enemy_transform_critical_fall(model));
   exit_clip.original_call.candidate_offset--;
   TM_CHECK(gh_enemy_transform_takeoff_hit(model)==air);
   {
    tf_put(a+0x16d4,0x08100000u);
    TM_CHECK(gh_enemy_transform_takeoff_hit(model)==air);
    TM_CHECK(gh_enemy_transform_critical_fall(model));
    exit_clip.original_call.candidate_offset++;
    TM_CHECK(!gh_enemy_transform_takeoff_hit(model));
    TM_CHECK(!gh_enemy_transform_critical_fall(model));
    exit_clip.original_call.candidate_offset--;
    tf_put(a+0x1644,e->request.flags^0x03000000u);
    TM_CHECK(!gh_enemy_transform_takeoff_hit(model));
    tf_put(a+0x1644,e->request.flags);
    original_motion_release_fixture release = {effects, &e->object.view, 0, 0, 0};
    exit_clip.b.effect = original_motion_release;
    exit_clip.b.context = &release;
    gh_enemy202_move fall={.stage=8,.devil_selector=transform_reaction_unused_selector};
    const gh_enemy_move_actor runtime={e,b,&finish->nodes,&finish->hitareas,&exit_clip,&finish->timers};
    /* Real paid Take/C1, both mirrors: corrupting its source call must
     * still stop before the replacement binds or any new MT is drawn. */
    exit_clip.original_call.candidate_offset++;
    TM_CHECK(
        gh_enemy_devil_move_00208be0(&fall, &runtime, &player.view, e->b.boot_elf, e->b.boot_elf_bytes) &&
        fall.frontier == 0x24c0f0 && !fall.state1_phase && !memcmp(&before, &init->random, sizeof(before)));
    exit_clip.original_call.candidate_offset--;
    fall = (gh_enemy202_move){.stage = 8, .devil_selector = transform_reaction_unused_selector};
    for(unsigned retry=0;retry<2;retry++){
     TM_CHECK(gh_enemy_devil_move_00208be0(&fall,&runtime,&player.view,e->b.boot_elf,e->b.boot_elf_bytes)&&
      fall.frontier==0x2a8608&&fall.state1_phase==8&&fall.substate67_motion.complete&&
      fall.reaction_resource_offset==(fall_mirror?0x5e8u:0x5e0u)&&
      fall.substate67_motion.flags==2u*fall_mirror&&fall.substate67_motion.release_previous&&
      gh_actor_motion_bound_transform_fall(&exit_clip)&&!memcmp(&before,&init->random,sizeof(before)));
    }
    if (!air)
      continue;
    tf_put(a+0x2f4,0x1401);tf_put(a+0x3ac,0x1020c);
    gh_effect_create_call dust={0};
    gh_effect_create_request root={.actor=&e->object.view,.bank=0x58,.index=2,.mode=-1,.selector=-1};
    tf_put(a+0x17ac,311);
    TM_CHECK(gh_effect_create_transform_part0_00306900(&dust,&root,model)==GH_EFFECT_UNSUPPORTED&&!dust.active);
    tf_put(a+0x17ac,312);
    TM_CHECK(!gh_effect_create_transform_part0_00306900(&dust,&root,model)&&dust.configuration_death_part_zero==3);
   }
  }
  /* 20D5D0 precedes CD00. Select separate draws for a refund, an
   * ordinary recoil, and a refund at the second probe. */
  static const struct {unsigned row,delta,blend,enter,active;float sample;} ordinary[]={
   {0x1d08,4,2,0x101,0x10101,2.f},
   {0x1cb8,8,10,0x1500,0x11500,0.f},
   {0x1cc4,8,10,0x1500,0x11500,0.f},
   {0x1c30,8,10,0x1500,0x11500,24.f},
   {0x1d90,4,10,0x4b00,0x14b00,57.f},
   /* All four 21867C landings, the last sample before a grab,
    * idle recovery, and both 6B variants use the same Take. */
   {0x1bf0,4,2,  0x41200,  0x51200,2.f},
   {0x1c00,4,2,0x1041200,0x1051200,2.f},
   {0x1c10,4,2,0x2041200,0x2051200,2.f},
   {0x1c20,4,2,0x3041200,0x3051200,2.f},
   {0x1bf0,4,2,0x41200,0x4b00,5.f},
   {0x1bc0,4,10,0x61200,0x71200,3.f},
   {0x1d68,4,10,0x6b00,0x16b00,2.f},
   {0x1d70,4,10,0x6b00,0x16b00,2.f},
   {0x1d08,4,2,0x101,0x6900,20.f}
  };
  for(unsigned test=0;test<sizeof(ordinary)/sizeof(*ordinary);++test){
   unsigned covered=0;
   for(unsigned seed=1;seed<=128&&covered!=7;seed++){
    gh_game_mt initial,expected;uint32_t draw;
    gh_game_mt_seed_0030f2b0(&initial,seed);expected=initial;
    TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    unsigned outcome=1;
    if(gh_frame_unit_bits_0030f518_word(draw)>=0x3e4ccccdu){
     TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
     outcome=(draw&7u)==3u?4u:2u;
     if(outcome==2)TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    }
    if(covered&outcome)continue;
    memcpy(a,saved,sizeof(saved));exit_clip=*prior;
    tf_put(a+0x2f4,ordinary[test].enter);tf_put(a+0x570,0xffff);a[0x17c3]=0;
    tf_put(a+0x548,(288u<<16)|330);tf_put(a+0x54c,0);tf_put(a+0x770,0);
    tf_put(a+0x16d0,0x04200102);tf_put(a+0x16d4,0x08100000);
    tf_put(a+0x1740,0);tf_put(a+0x1734,0);tf_put(a+0x17cc,0);tf_put(a+0x760,0);
    tf_put(a+0x17ac,312);tf_put(a+0x17b4,24);a[0x17bf]=a[0x17c1]=0;
    tf_put(a+0x5a8,0x3f800000);tf_put(a+0x16e8,20);tf_put(a+0x16ec,0);
    const unsigned row=ordinary[test].row;
    if(ordinary[test].enter==0x1500)tf_put(a+0x16d4,0x08100400);
    gh_actor_motion_call recoil={0};
    TM_CHECK(!gh_actor_motion_call_open_parameters_002a8578(&recoil,&exit_clip,&exit_clip.b,
      word(resource.bytes+row),word(resource.bytes+row+ordinary[test].delta),0,ordinary[test].blend,0,1)&&
      !gh_actor_motion_call_step_002a8578(&recoil)&&recoil.complete);
    exit_clip.sequence_time=ordinary[test].sample;exit_clip.sequence_window=1.f;
    const float following=exit_clip.sequence_time+1.f;
    memcpy(a+0x41c,&exit_clip.sequence_time,4);memcpy(a+0x430,&following,4);
    tf_put(a+0x2f4,ordinary[test].active);memset(a+0x3ac,0,2);
    const int guard=ordinary[test].active==0x6900;
    if(guard){tf_put(a+0x17ac,300);tf_put(a+0x17b4,12);}
    memcpy(a+0x17ca,&(uint16_t){row==0x1d08&&!guard?7:0},2);
    init->random=initial;
    exit_clip.original_call.candidate_offset++;
    gh_enemy202_hit_call bad_pair={0};
    TM_CHECK(gh_enemy_devil_hit_0020a178(&bad_pair,e,&finish->hitareas,NULL,&player.view,5,&pc)&&
      pc==0x20a394&&!bad_pair.phase&&death_half(a+0x54a)==288&&!memcmp(&initial,&init->random,sizeof(initial)));
    exit_clip.original_call.candidate_offset--;
    gh_enemy202_hit_call follow={0};
    for(unsigned repeat=0;repeat<2;repeat++){
     TM_CHECK(!gh_enemy_devil_hit_0020a178(&follow,e,&finish->hitareas,NULL,&player.view,5,&pc)&&
       follow.phase==5&&follow.reacted==(outcome==2)&&word(a+0x2f4)==(outcome==2?0x101:0x01001200)&&
       word(a+0x17ac)==288&&word(a+0x17b4)==12&&death_half(a+0x54a)==(outcome==2?276:288)&&
       word(a+0x54c)==0x40400000&&!memcmp(&expected,&init->random,sizeof(expected)));
    }
    covered|=outcome;
   }
   TM_CHECK(covered==7);
  }
  model->motion_owner=prior;
 }else for(unsigned sample=0;sample<3;++sample)for(unsigned selector=0;selector<3;++selector){
  memcpy(a,saved,sizeof(saved));memcpy(body->bytes,packet,body->size);memset(save,0,sizeof(save));
  const int opening=sample==2;
  e->b.work->room=opening?0x100:0x102;
  const uint16_t initial_hp=opening?316:sample?13:330;
  tf_put(a+0x548,(uint32_t)initial_hp<<16|initial_hp);tf_put(a+0x54c,0);tf_put(a+0x770,0);
  tf_put(a+0x1740,0);tf_put(a+0x1734,0);tf_put(a+0x17cc,0);tf_put(a+0x5b4,0);tf_put(a+0x5b8,0);
  tf_put(a+0x16d0,opening?0x04200502:0x04200102);tf_put(a+0x16d4,0x08100000);
  tf_put(a+0x2f4,opening?0x00016b00:0x00010001);
  memset(a+0x3ac,0,2);memset(a+0x17ca,0,2);a[0x17bc]=(uint8_t)selector;a[0x17bd]=(uint8_t)selector;
  tf_put(a+0x760,0x40400000);tf_put(a+0x5a8,0x3f800000);a[0x17bb]=1;a[0x17bf]=0;
  if(opening)a[0x17b9]=3;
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
  if(!sample&&!selector&&(!e->request.flags||e->request.flags==0x02000000u)){
   const int standing=!e->request.flags;
   gh_actor_model *model=&e->initialize.model.model;
   const gh_actor_motion *prior=model->motion_owner;
   TM_CHECK(prior&&prior->motion.offset==word(resource.bytes+(standing?0x1bc0:0x1ce8)));
   gh_game_init_state *paused=malloc(sizeof(*paused));TM_CHECK(paused);*paused=*init;
   /* 21F5A4 can be interrupted inside or after the amplified window.
    * Compare the front-facing 23566C recovery to both counter draws. */
   /* The bytes at 2F6 change from bind phase to sample phase. Landing
    * ORs the old and new mirror bits for variants 0 and 1. */
   static const struct {
    unsigned bind,row,mirror,flags,blend,seq,time;
   } cases[]={
    {0x1500,0x1c44,0,0,10,0x940,15},{0x1500,0x1c44,1,2,10,0,30},
    {0x4b00,0x1d90,0,0,10,16,0},{0x1500,0x1c44,1,2,10,0x940,15},
    {0x101,0x1d08,0,0,2,0,2},{0x101,0x1d08,1,2,2,0x10,39},
    {0x61200,0x1bc0,0,0,10,0,13},{0x61200,0x1bc0,1,2,10,0,13},
    {0x6b00,0x1d68,0,0,10,0,32},{0x6b00,0x1d68,1,2,10,0,32},
    {0x6b00,0x1d70,0,0,10,0,32},{0x6b00,0x1d70,1,2,10,0,32},
    {0x41200,0x1bf0,0,2,2,0,2},{0x41200,0x1bf0,1,2,2,0,2},
    {0x1041200,0x1c00,0,0,2,0,2},{0x1041200,0x1c00,0,2,2,0,2},
    {0x2041200,0x1c10,0,0,2,0,2},{0x2041200,0x1c20,1,2,2,0,2},
    {0x3041200,0x1c20,0,0,2,0,2},{0x3041200,0x1c10,1,2,2,0,2},
    {0x1500,0x1c30,0,0,10,0x940,6},{0x1500,0x1c30,1,2,10,0x940,6},
    {0x1500,0x1c30,0,0,10,0,24},{0x1500,0x1c44,1,2,10,0,48},{0x101,0x1d08,1,2,2,0,2},
    {0x101,0x1d08,0,0,2,0,20},{0x101,0x1d08,0,0,2,0x10,52},
    {0x41200,0x1bf0,0,2,2,0,5},{0x1041200,0x1c00,1,2,2,0,5},
    {0x2041200,0x1c10,0,0,2,0,5},{0x3041200,0x1c10,1,2,2,0,5}
   };
   const uint32_t prior_flags=e->request.flags;
   for(unsigned sample_kind=0;sample_kind<sizeof(cases)/sizeof(*cases);sample_kind++)
   for(unsigned strike_rank=2;strike_rank>0;--strike_rank)
   for(unsigned opening=0;opening<2;opening++){
    /* 25E790's strike, 1D08 retake and the transition to grab. */
    if(standing!=(sample_kind>=sizeof(cases)/sizeof(*cases)-8))continue;
    const int retake=opening&&cases[sample_kind].row==0x1d08;
    if(strike_rank==1&&!retake&&cases[sample_kind].seq!=0x940)continue;
    if(opening&&(standing||strike_rank!=1||(!retake&&cases[sample_kind].bind!=0x1500)))continue;
    const int cooldown=sample_kind==3&&strike_rank==2;
    gh_actor_motion attack=*prior;model->motion_owner=&attack;
    const unsigned row=cases[sample_kind].row,mirror=cases[sample_kind].mirror;
    const int grab=row==0x1d90,finish_kick=retake||(row==0x1c30&&!opening),recoil=row==0x1d08;
    const int critical=(cases[sample_kind].seq&0x100u)&&!cooldown;
    const unsigned hp=retake?(mirror?7u:4u):opening?243u:standing?(recoil?295u:307u):finish_kick?(critical?(mirror?24u:18u):12u):recoil?(mirror?318u:306u):330u;
    *init=*paused;memcpy(a,before,sizeof(before));memset(save,0,sizeof(save));
    tf_put(a+0x2f4,cases[sample_kind].bind);a[0x17c3]=(uint8_t)mirror;
    /* Compare the nonlethal opening strike to the next contact in
     * the 1D08 recoil. The observed HP pairs are 28/4 and 19/7. */
    e->request.flags=opening?0x400000u:prior_flags;
    if(opening)tf_put(a+0x1644,e->request.flags);
    if(standing||finish_kick||opening)tf_put(a+0x548,(hp<<16)|330);
    tf_put(a+0x16d4,(row==0x1c30||grab||row==0x1c44)?0x08100400:0x08100000);a[0x17b9]=3;a[0x17ba]=0;a[0x17bd]=1;
    gh_actor_motion_call start={0};
    TM_CHECK(!gh_actor_motion_call_open_parameters_002a8578(&start,&attack,&attack.b,
      word(resource.bytes+row),word(resource.bytes+row+4),0,cases[sample_kind].blend,cases[sample_kind].flags,1)&&
      !gh_actor_motion_call_step_002a8578(&start)&&start.complete);
    const int terminal=standing&&cases[sample_kind].time==5;
    const int guard_entry=standing&&recoil&&cases[sample_kind].time>=20;
    tf_put(a+0x2f4,terminal?0x4b00:cases[sample_kind].bind+0x10000);
    tf_put(a+0x3ac,retake?0:cases[sample_kind].seq);
    attack.sequence_time=retake?2.f:(float)cases[sample_kind].time;
    if(retake){
     tf_put(a+0x17ac,mirror?19u:28u);tf_put(a+0x17b4,mirror?12u:24u);
     memcpy(a+0x17ca,&(uint16_t){7},2);
    }else if(recoil){
     tf_put(a+0x548,(hp<<16)|330);tf_put(a+0x17ac,standing?307:330);tf_put(a+0x17b4,(standing?307:330)-hp);
     memcpy(a+0x17ca,&(uint16_t){7},2);
    }
    memcpy(a+0x41c,&attack.sequence_time,4);memcpy(a+0x430,&(float){attack.sequence_time+1.f},4);
    if(cooldown)memcpy(a+0x17ca,&(uint16_t){1},2);
    if(guard_entry){
     tf_put(a+0x2f4,0x6900);tf_put(a+0x760,0);
     memcpy(a+0x17ca,&(uint16_t){0},2);
    }
    if(grab)tf_put(a+0x760,0);
    gh_game_mt next=init->random;
    gh_enemy202_hit_call kick={0};
    attack.original_call.candidate_offset++;
    TM_CHECK(gh_enemy_devil_hit_0020a178(&kick,e,&finish->hitareas,NULL,&player.view,strike_rank,&pc)&&
       pc==0x20a394&&!kick.phase&&death_half(a+0x54a)==hp&&!memcmp(&next,&init->random,sizeof(next)));
    attack.original_call.candidate_offset--;
    if(retake){
     for(unsigned wrong=0;wrong<3;wrong++){
      const size_t field=wrong==0?0x17ac:wrong==1?0x17b4:0x1644;
      a[field]^=1;
      TM_CHECK(gh_enemy_devil_hit_0020a178(&kick,e,&finish->hitareas,NULL,&player.view,strike_rank,&pc)&&
       !kick.phase&&death_half(a+0x54a)==hp&&!memcmp(&next,&init->random,sizeof(next)));
      a[field]^=1;
     }
    }
    if(terminal){
     attack.sequence_time=4;memcpy(a+0x41c,&attack.sequence_time,4);
     TM_CHECK(gh_enemy_devil_hit_0020a178(&kick,e,&finish->hitareas,NULL,&player.view,strike_rank,&pc)&&
       pc==0x20a394&&!kick.phase&&death_half(a+0x54a)==hp&&!memcmp(&next,&init->random,sizeof(next)));
     attack.sequence_time=5;memcpy(a+0x41c,&attack.sequence_time,4);
    }
    if(guard_entry){
     for(unsigned bad=0;bad<3;bad++){
      tf_put(a+0x17ac,hp+(bad==0?11:12));tf_put(a+0x17b4,bad==1?11:12);
      tf_put(a+0x2f4,bad==2?0x16900:0x6900);
      TM_CHECK(gh_enemy_devil_hit_0020a178(&kick,e,&finish->hitareas,NULL,&player.view,strike_rank,&pc)&&
       pc==0x20a394&&!kick.phase&&death_half(a+0x54a)==hp&&!memcmp(&next,&init->random,sizeof(next)));
     }
     tf_put(a+0x2f4,0x6900);
    }
    if(grab||guard_entry){
     /* Exercise D398 success independently of CD00. */
     unsigned found=0;
     for(unsigned seed=1;seed<=128&&!found;seed++){
      gh_game_mt_seed_0030f2b0(&init->random,seed);next=init->random;
      TM_CHECK(!gh_game_mt_next_0030f348(&next,&draw));
      if(gh_frame_unit_bits_0030f518_word(draw)>=0x3e4ccccdu)continue;
      TM_CHECK(!gh_enemy_devil_hit_0020a178(&kick,e,&finish->hitareas,NULL,&player.view,strike_rank,&pc)&&
        kick.phase==5&&!kick.reacted&&word(a+0x2f4)==0x01001200&&death_half(a+0x54a)==hp&&
        word(a+0x54c)==0x40400000&&!memcmp(&next,&init->random,sizeof(next)));found=1;
     }
     TM_CHECK(found);continue;
    }
    if(!critical&&!finish_kick)TM_CHECK(!gh_game_mt_next_0030f348(&next,&draw));
    unsigned power=critical?24:12;
    if(finish_kick){
     TM_CHECK(!gh_enemy_devil_hit_0020a178(&kick,e,&finish->hitareas,NULL,&player.view,strike_rank,&pc)&&
       kick.phase==5&&kick.reacted&&word(a+0x2f4)==0x202&&!death_half(a+0x54a)&&
       word(a+0x17b4)==power&&word(a+0x17ac)==hp&&!memcmp(&next,&init->random,sizeof(next)));
     TM_CHECK(gh_enemy_transform_lethal_critical_post(model)==critical);
    }
    /* 20BF04 keeps the amplified arm through 20BFFC. A cooldown
     * clears the bit before payment and leaves the ordinary recoil. */
    const unsigned reaction = finish_kick ? 0x202u : critical ? 0x701u : 0x101u;
    for(unsigned retry=0;!finish_kick&&retry<2;retry++){
     int rc=gh_enemy_devil_hit_0020a178(&kick,e,&finish->hitareas,NULL,&player.view,strike_rank,&pc);
     if(rc||pc)fprintf(stderr,"EM20 strike%u rc%d pc%X phase%u hp%u\n",sample_kind,rc,pc,kick.phase,death_half(a+0x54a));
     TM_CHECK(!rc&&!pc&&kick.phase==5&&kick.reacted&&word(a+0x2f4)==reaction&&word(a+0x17b4)==power&&word(a+0x17ac)==hp&&death_half(a+0x54a)==hp-power&&
       !memcmp(&next,&init->random,sizeof(next)));
    }
    TM_CHECK(!gh_enemy_devil_hit_0020a178(&kick,e,&finish->hitareas,b->actors,&player.view,strike_rank,&pc)&&
       kick.phase==5&&kick.reacted&&word(a+0x2f4)==reaction&&!memcmp(&next,&init->random,sizeof(next)));
    TM_CHECK(gh_enemy_transform_critical_fall(model)==(critical&&!finish_kick));
    TM_CHECK(!gh_game_mt_next_0030f348(&next,&draw));
    unsigned stun=(8u<<(draw&1))*(critical?3u:1u);
    for(unsigned i=0;i<3;i++)TM_CHECK(!gh_game_mt_next_0030f348(&next,&draw));
    int post=gh_enemy_devil_take_post_00208be0(&kick,e,&finish->hitareas,&player.view,thresholds,&pc);
    if(post)fprintf(stderr,"EM20 post%u pc%X phase%u\n",sample_kind,pc,kick.phase);
    TM_CHECK(!post&&kick.phase==10&&kick.impact.bank==0x58&&kick.impact.index==(critical?0x12u:0x10u)&&
      kick.impact.heat_after_critical==critical&&word(a+0x5b4)==stun&&!memcmp(&next,&init->random,sizeof(next)));
    e->request.flags=prior_flags;
   }
   model->motion_owner=prior;*init=*paused;free(paused);memcpy(a,before,sizeof(before));memset(save,0,sizeof(save));
  }
  if(!sample&&!selector&&e->request.flags==0x02000000u){
   gh_actor_model *model=&e->initialize.model.model;
   const gh_actor_motion *prior=model->motion_owner;
   gh_game_init_state *paused=malloc(sizeof(*paused));TM_CHECK(paused);*paused=*init;
   gh_actor_motion wait=*prior;model->motion_owner=&wait;
   tf_put(a+0x2f4,0x0e01);tf_put(a+0x3ac,0x208);a[0x17c3]=0;
   gh_actor_motion_call bind={0};
   TM_CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,&wait,&wait.b,
     word(resource.bytes+0x1ce8),word(resource.bytes+0x1cec),0,3,0,1)&&
     !gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
   /* Wait and turn retain the same 1CE8. Both must reject a stale
    * invocation, then consume the same draw for the same contact. */
   unsigned seen;
   for (unsigned phase = 1; phase <= 2; phase++) {
     seen = 0;
     for (unsigned seed = 1; seed <= 64 && seen != 3; seed++) {
       *init = *paused;
       memcpy(a, before, sizeof(before));
       memset(save, 0, sizeof(save));
       tf_put(a + 0x2f4, 0xe01u | (phase << 16));
       tf_put(a + 0x16d0, 0x04000102);
       tf_put(a + 0x16d4, 0x100000);
       tf_put(a + 0x3ac, 0x208);
       a[0x17c3] = 0;
       a[0x17bc] = 1;
       a[0x17bd] = 1;
       wait.sequence_time = 12;
       tf_put(a + 0x41c, 0x41400000);
       tf_put(a + 0x430, 0x41500000);
       gh_game_mt_seed_0030f2b0(&init->random, seed);
       gh_game_mt next = init->random;
       gh_enemy202_hit_call kick = {0};
       wait.original_call.candidate_offset++;
       TM_CHECK(gh_enemy_devil_hit_0020a178(&kick, e, &finish->hitareas, NULL, &player.view, 2, &pc) &&
                pc == 0x20a394 && !kick.phase && death_half(a + 0x54a) == 330 &&
                !memcmp(&next, &init->random, sizeof(next)));
       wait.original_call.candidate_offset--;
       TM_CHECK(!gh_game_mt_next_0030f348(&next, &draw));
       const int recover = !(draw & 7u);
       seen |= recover ? 2u : 1u;
       const int rc = gh_enemy_devil_hit_0020a178(&kick, e, &finish->hitareas, NULL, &player.view, 2, &pc);
       if (rc)
         fprintf(stderr, "Grounded transform pc%X phase%u motion%u\n", pc, kick.phase,
                 gh_actor_motion_bound_transform_wait(&wait));
       TM_CHECK(!rc && kick.phase == 5 && kick.reacted == !recover &&
                word(a + 0x2f4) == (recover ? 0x1401u : 0x701u) &&
                death_half(a + 0x54a) == (recover ? 330 : 318) && word(a + 0x17ac) == 330 &&
                word(a + 0x17b4) == 12 && !memcmp(&next, &init->random, sizeof(next)));
     }
     TM_CHECK(seen == 3);
   }
   /* Resume through the genuine 5E0 C1 up to the unbound EST service. */
   tf_put(a+0x2f4,0x701);tf_put(a+0x548,(318u<<16)|330);
   tf_put(a+0x17ac,330);tf_put(a+0x17b4,12);tf_put(a+0x570,0xffff);
   const gh_enemy_move_actor runtime={e,b,&finish->nodes,&finish->hitareas,&wait,&finish->timers};
   gh_enemy202_move fall={.stage=8,.devil_selector=transform_reaction_unused_selector};
   const gh_game_mt keep=init->random;
   wait.original_call.candidate_offset++;
   TM_CHECK(gh_enemy_devil_move_00208be0(&fall,&runtime,&player.view,e->b.boot_elf,e->b.boot_elf_bytes)&&
     fall.frontier==0x24c0f0&&!fall.state1_phase&&!memcmp(&keep,&init->random,sizeof(keep)));
   wait.original_call.candidate_offset--;
   for(unsigned retry=0;retry<2;retry++){
    int rc=gh_enemy_devil_move_00208be0(&fall,&runtime,&player.view,e->b.boot_elf,e->b.boot_elf_bytes);
    if(fall.frontier!=0x2a8608)fprintf(stderr,"Devil fall pc%X phase%u rc%u\n",fall.frontier,fall.state1_phase,rc);
    TM_CHECK(rc&&fall.frontier==0x2a8608&&fall.state1_phase==8&&fall.substate67_motion.complete&&
      wait.motion.offset==word(resource.bytes+0x5e0)&&wait.sequence_offset==word(resource.bytes+0x5e4)&&
      !memcmp(&keep,&init->random,sizeof(keep)));
   }
   /* 5E0 sample 2 keeps phase one on a miss. At sample 13
    * both interval bits are set. 20B528 selects the ground counter,
    * then 20B798 keeps the current 0701 phase while SEQ4 is set. */
   for(unsigned ground=0;ground<2;++ground){
    seen=0;
    for(unsigned seed=1;seed<=80&&seen!=3;seed++){
     *init=*paused;memcpy(a,before,sizeof(before));memset(save,0,sizeof(save));
     tf_put(a+0x2f4,0x10701);tf_put(a+0x16d0,0x04001102);tf_put(a+0x16d4,0x100000);
     tf_put(a+0x548,(318u<<16)|330);tf_put(a+0x17ac,330);tf_put(a+0x17b4,12);
     tf_put(a+0x3ac,ground?0x20c:4);a[0x17c3]=0;a[0x17b8]=1;
     wait.sequence_time=ground?13:2;memcpy(a+0x41c,&wait.sequence_time,4);
     gh_game_mt_seed_0030f2b0(&init->random,seed);gh_game_mt next=init->random;
     if (!ground && seed == 1) {
       /* The live 5E0 fall's SEQ4 normally reaches the air counter.
       * A lethal Give12 reaches 20B91C first, without drawing. */
       gh_game_init_state *checkpoint = malloc(sizeof(*checkpoint));
       TM_CHECK(checkpoint);
       *checkpoint = *init;
       uint8_t actor_copy[GH_EM202_BYTES], save_copy[GH_CORE_SAVE_BYTES];
       memcpy(actor_copy, a, sizeof(actor_copy));
       memcpy(save_copy, save, sizeof(save_copy));
       tf_put(a + 0x548, (6u << 16) | 330);
       uint8_t pending_actor[GH_EM202_BYTES];
       memcpy(pending_actor, a, sizeof(pending_actor));
       gh_enemy202_hit_call denied = {0};
       wait.original_call.candidate_offset++;
       TM_CHECK(gh_enemy_devil_hit_0020a178(&denied, e, &finish->hitareas, NULL, &player.view, 2, &pc) &&
                pc == 0x20a394 && !denied.phase && !memcmp(a, pending_actor, sizeof(pending_actor)) &&
                !memcmp(&next, &init->random, sizeof(next)));
       wait.original_call.candidate_offset--;
       gh_enemy202_hit_call lethal = {0};
       for (unsigned retry = 0; retry < 2; retry++)
         TM_CHECK(!gh_enemy_devil_hit_0020a178(&lethal, e, &finish->hitareas, NULL, &player.view, 2, &pc) &&
                  lethal.phase == 5 && lethal.reacted && word(a + 0x2f4) == 0x202 &&
                  !death_half(a + 0x54a) && word(a + 0x17ac) == 6 && word(a + 0x17b4) == 12 &&
                  !memcmp(&next, &init->random, sizeof(next)));
       *init = *checkpoint;
       free(checkpoint);
       memcpy(a, actor_copy, sizeof(actor_copy));
       memcpy(save, save_copy, sizeof(save_copy));
     }
     TM_CHECK(!gh_game_mt_next_0030f348(&next,&draw));
     const int recover=ground?!(draw&7u):draw%6u==0;seen|=recover?2u:1u;
     gh_enemy202_hit_call kick={0};
     TM_CHECK(!gh_enemy_devil_hit_0020a178(&kick,e,&finish->hitareas,NULL,&player.view,2,&pc)&&
       kick.phase==5&&kick.reacted==!recover&&word(a+0x17ac)==318&&word(a+0x17b4)==12&&
       word(a+0x2f4)==(recover?(ground?0x1401u:0x901u):0x10701u)&&
       death_half(a+0x54a)==(recover?318:306)&&!memcmp(&next,&init->random,sizeof(next)));
     if(recover&&!ground)transform_air_checks(runtime,&player.view);
    }
    TM_CHECK(seen==3);
   }
   /* 253DE8 queues SEQ 58:02 on the same sample as a 1401 recovery.
    * With no effect pool the second attempt must stop at the same call. */
   tf_put(a+0x2f4,0x1401);tf_put(a+0x3ac,0x1020c);
   tf_put(a+0x3b0,0x258);tf_put(a+0x3b4,UINT32_MAX);tf_put(a+0x3b8,0x100);
   fall.state1_phase=14;fall.substate67_stage=9;
   TM_CHECK(gh_actor_motion_bound_transform_fall(&wait));
   gh_effect_create_call root_fx={0};
   const gh_effect_create_request root_request={.actor=&e->object.view,.bank=0x58,.index=2,.mode=-1,.selector=-1};
   wait.original_call.candidate_offset++;
   TM_CHECK(gh_effect_create_transform_part0_00306900(&root_fx,&root_request,model)==GH_EFFECT_UNSUPPORTED&&!root_fx.active);
   TM_CHECK(!gh_actor_motion_bound_transform_fall(&wait));
   wait.original_call.candidate_offset--;
   TM_CHECK(!gh_effect_create_transform_part0_00306900(&root_fx,&root_request,model)&&
      root_fx.active&&root_fx.configuration_death_part_zero==3);
   const gh_game_mt saved=init->random;
   for(unsigned retry=0;retry<2;++retry){
    int rc=gh_enemy_devil_move_00208be0(&fall,&runtime,&player.view,e->b.boot_elf,e->b.boot_elf_bytes);
    if(fall.frontier!=0x306528)fprintf(stderr,"Devil root pc%X phase%u rc%u\n",fall.frontier,fall.state1_phase,rc);
    TM_CHECK(rc==GH_ACTOR_MOTION_UNSUPPORTED&&!fall.death_effect_create.active&&
      fall.frontier==0x306528&&!fall.death_effect_cursor&&
      !memcmp(&saved,&init->random,sizeof(saved)));
   }
   /* 259DB8 resolves both orientation tests to the same EM20 row. */
   const gh_actor_motion grounded=wait;
   /* The ordinary fall tail enters 0E01 without a flip. Check that
    * stale samples stop before either of the random wait draws. */
   for(unsigned wait_power=12;wait_power<=24;wait_power+=12){
   wait=grounded;*init=*paused;memcpy(a,before,sizeof(before));
   tf_put(a+0x2f4,0xe01);tf_put(a+0x16d0,0x04000102);tf_put(a+0x16d4,0x100000);
   tf_put(a+0x548,((318u-wait_power)<<16)|330);tf_put(a+0x17ac,318);tf_put(a+0x17b4,wait_power);a[0x17c3]=0;
   tf_put(a+0x3ac,0x218);tf_put(a+0x430,0x42400000);
   float suspended=NAN;
   gh_enemy_actor_bindings paused_bindings=*b;paused_bindings.canonical_rate=&suspended;
   gh_enemy_move_actor idle_rt=runtime;idle_rt.bindings=&paused_bindings;
   gh_game_mt idle_rng=init->random;
   wait.sequence_time=13;tf_put(a+0x41c,0x41500000);
   gh_enemy202_move idle={.stage=8,.devil_selector=transform_reaction_unused_selector};
   TM_CHECK(gh_enemy_devil_move_00208be0(&idle,&idle_rt,&player.view,e->b.boot_elf,e->b.boot_elf_bytes)&&
     idle.frontier==0x24c0f0&&!memcmp(&idle_rng,&init->random,sizeof(idle_rng)));
   wait.sequence_time=47;tf_put(a+0x41c,0x423c0000);
   TM_CHECK(!gh_game_mt_next_0030f348(&idle_rng,&draw));
   uint32_t delay=5;
   if(!(draw&1)){TM_CHECK(!gh_game_mt_next_0030f348(&idle_rng,&draw));delay=30+draw%90;}
   for(unsigned retry=0;retry<2;retry++)
    TM_CHECK(gh_enemy_devil_move_00208be0(&idle,&idle_rt,&player.view,e->b.boot_elf,e->b.boot_elf_bytes)&&
     idle.frontier==0x157c18&&word(a+0x2f4)==0x10e01&&wait.motion.offset==word(resource.bytes+0x1ce8)&&
     word(a+0x5f0)==delay&&!memcmp(&idle_rng,&init->random,sizeof(idle_rng)));
   }
   for(unsigned face=0;face<2;++face){
    wait=grounded;*init=*paused;memcpy(a,before,sizeof(before));
    tf_put(a+0x2f4,0x1401);tf_put(a+0x3ac,face?0x20c:0xc);
    tf_put(a+0x16d0,0x04000102);tf_put(a+0x16d4,0x100000);
    tf_put(a+0x548,(306u<<16)|330);tf_put(a+0x17ac,318);tf_put(a+0x17b4,12);
    tf_put(a+0x570,0xffff);a[0x17c3]=0;a[0x17c1]=face;
    gh_enemy202_move flip={.stage=8,.devil_selector=transform_reaction_unused_selector};
    gh_game_mt expected=init->random;
    wait.original_call.blend_frames++;
    TM_CHECK(gh_enemy_devil_move_00208be0(&flip,&runtime,&player.view,e->b.boot_elf,e->b.boot_elf_bytes)&&
      flip.frontier==0x24c0f0&&!flip.state1_phase&&!memcmp(&expected,&init->random,sizeof(expected)));
    wait.original_call.blend_frames--;
    TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    int rc=gh_enemy_devil_move_00208be0(&flip,&runtime,&player.view,e->b.boot_elf,e->b.boot_elf_bytes);
    if(flip.frontier!=0x26ef60)fprintf(stderr,"Devil flip pc%X phase%u stage%u rc%u mt%u/%u\n",
      flip.frontier,flip.state1_phase,flip.substate67_stage,rc,init->random.index,expected.index);
    TM_CHECK(rc&&flip.frontier==0x26ef60&&word(a+0x2f4)==0x11401&&
      wait.motion.offset==word(resource.bytes+0x618)&&wait.sequence_offset==word(resource.bytes+0x61c)&&
      wait.original_call.flags==2u*(draw&1u)&&word(a+0x600)==(face?0x3fc00000u:0x3f800000u)&&
      !memcmp(&expected,&init->random,sizeof(expected)));
   }
   model->motion_owner=prior;*init=*paused;free(paused);memcpy(a,before,sizeof(before));memset(save,0,sizeof(save));
  }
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
  TM_CHECK(!tri_status&&!pc&&call.phase==5&&call.reacted&&word(a+0x2f4)==0x101&&
   death_half(a+0x54a)==initial_hp-12&&
   !memcmp(&expected,&init->random,sizeof(expected)));
  uint8_t paused[GH_EM202_BYTES];memcpy(paused,a,sizeof(paused));
  TM_CHECK(!gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,NULL,&player.view,1,&pc)&&
   !memcmp(paused,a,sizeof(paused))&&!memcmp(&expected,&init->random,sizeof(expected)));
  TM_CHECK(!gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,b->actors,&player.view,1,&pc)&&
   call.phase==5&&call.reacted&&word(a+0x2f4)==0x101&&death_half(a+0x54a)==initial_hp-12&&
   word(a+0x17b4)==12&&word(a+0x16e8)==37&&!word(a+0x16ec)&&
   !memcmp(&expected,&init->random,sizeof(expected)));
  TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));const unsigned stun=8u<<(draw&1u);
  for(unsigned i=0;i<3;++i)TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  if(opening){
   gh_game_mt unchanged=init->random;
   memcpy(paused,a,sizeof(paused));e->resource.source.generation++;
   TM_CHECK(gh_enemy_devil_take_post_00208be0(&call,e,&finish->hitareas,&player.view,thresholds,&pc)&&
    pc==0x208be0&&call.phase==5&&!memcmp(paused,a,sizeof(paused))&&
    !memcmp(&unchanged,&init->random,sizeof(unchanged)));
   e->resource=resource;
  }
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
