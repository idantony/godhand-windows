#include "enemy_test_placement.h"
#include "frame_state.h"

/* 292620 skips the direct spawn for 9C1. Stop at the native factory
 * boundary to check both outcomes of the final currency override. */
static void check_r105_indirect_reward(gh_enemy_actor *enemy,gh_title_player_view *player,
 gh_room_state *room,const uint8_t *elf,size_t elf_bytes)
{
 gh_game_init_state *init=enemy->entry.b.init;
 uint8_t *a=enemy->entry.object.view.bytes;
 C(gh_enemy_entry_has_exchange_item(&enemy->entry)&&word(a+0x560)==0x9c1&&!(word(a+0x548)>>16));
 put(a+0x2f4,0x202);put(init->enemies+0x5a8,0);
 for(unsigned currency=0;currency<=1;currency++){
  put(a+0x16d4,0x08000000);put(init->enemies+0x534,31);
  gh_game_mt expected;uint32_t draw;
  for(unsigned seed=0;;seed++){
   C(seed<1024);
   gh_game_mt_seed_0030f2b0(&init->random,seed);
   expected=init->random;
   C(!gh_game_mt_next_0030f348(&expected,&draw));
   const uint32_t pick=gh_frame_unit_bits_0030f518_word(draw);
   if(pick<0x3f59999a||pick>=0x3f666666)continue; /* 3E2, no subdraw */
   C(!gh_game_mt_next_0030f348(&expected,&draw));
   if((gh_frame_unit_bits_0030f518_word(draw)>=0x3f400000)==currency)break;
  }
  const uint16_t kind=currency?0x3c3:0x3e2;
  gh_enemy202_move move={.stage=8,.death_phase=1,.dispatch_pc=0x25e600,
     .pending_ai_pc=0x25f1f0,.death_fade_phase=4};
  C(!gh_enemy202_move_bind_room_state(&move,room));
  for(unsigned attempt=0;attempt<2;attempt++){
   const int status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes);
   if(move.frontier!=0x30fa98)fprintf(stderr,"R105 indirect reward pc%X phase%u item%X\n",
       move.frontier,move.death_fade_phase,move.death_item);
   C(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x30fa98&&
     move.death_drop_registered&&move.death_item==kind&&move.death_drop.selected_kind==kind&&
     gh_enemy202_move_has_selected_fallback_drop(&move,enemy,kind)&&
     !gh_enemy202_move_has_selected_currency_drop(&move,enemy,kind)&&
     !memcmp(&expected,&init->random,sizeof(expected))&&word(init->enemies+0x534)==31);
  }
  for(unsigned bad=0;bad<3;bad++){
   if(!bad)put(a+0x560,0x3c3);
   if(bad==1)enemy->entry.resource.source.generation++;
   if(bad==2)enemy->entry.published=0;
   C(!gh_enemy202_move_has_selected_fallback_drop(&move,enemy,kind));
   C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)&&
     !memcmp(&expected,&init->random,sizeof(expected))&&move.death_item==kind);
   put(a+0x560,0x9c1);enemy->entry.published=1;
   if(bad==1)enemy->entry.resource.source.generation--;
  }
 }
 puts("PASS R105 indirect 9C1 selection, override, stale owner and retry without redraw");
}

/* Reuse the issued landing motion. 20B630 always rolls and 20B65C
 * adds one more draw at ranks 3..5 before the saved HP check. */
static void check_ground_retake_behavior(gh_enemy_actor *enemy,gh_title_player_view *player,
 unsigned rank,unsigned offset,unsigned frame,unsigned mirror,unsigned prior,gh_game_mt *random,int turned)
{
 gh_game_init_state *init=enemy->entry.b.init;
 uint8_t *a=enemy->entry.object.view.bytes;
 gh_actor_motion *m=&enemy->motion.motion;
 const gh_object_view *resource=&enemy->entry.resource;
 gh_game_mt expected=*random;
 uint32_t pc=0,draw;
 put(a+0x2f4,0x102);a[0x17c3]=(uint8_t)mirror;put(a+0x570,0xffff);
 gh_actor_motion_call death={0};
 int bind=gh_actor_motion_call_open_parameters_002a8578(&death,m,&m->b,word(resource->bytes+offset),
   word(resource->bytes+offset+4),0,5,2u*mirror,1);
 if(!bind)bind=gh_actor_motion_call_step_002a8578(&death);
 if(bind)fprintf(stderr,"RETAKE_BIND row%X side%u pc%X status%d\n",offset,mirror,death.frontier,bind);
 C(!bind&&death.complete);
 const int fall=offset==0x5e0;
 const int md1=enemy->entry.request.dependency_kind==0x203;
 const int late=enemy->entry.request.dependency_kind==0x200&&enemy->entry.request.entry_number&&word(a+0x564)==0x200;
 const int md4=enemy->entry.request.dependency_kind==0x202;
 put(a+0x2f4,fall?0x102:0x10102);put(a+0x3ac,fall?0x218:0x208);put(a+0x54c,0);
 const int street=enemy->entry.b.work->room==0x101;
 put(a+0x16d0,street?0x04200002:(late||md4)?(turned?0x24200102:0x24200002):fall?0x04201102:md1&&turned?0x04200102:0x04200002);put(a+0x16d4,0x08000000);
 m->sequence_time=(float)frame;memcpy(a+0x41c,&m->sequence_time,4);
 memcpy(a+0x430,&(float){(float)(frame+1)},4);
 put(a+0x17ac,prior);put(a+0x17b4,12);
 const unsigned points=word(a+0x16e8);
 gh_enemy202_hit_call landed={0};
 a[0x17c3]^=1;
 C(gh_enemy202_hit_0020a178(&landed,enemy,player,rank,&pc)&&pc==0x20a178&&!landed.phase&&
   !memcmp(&expected,&init->random,sizeof(expected)));
 a[0x17c3]^=1;
 m->original_call.candidate_offset+=4;
 C(gh_enemy202_hit_0020a178(&landed,enemy,player,rank,&pc)&&pc==0x20a178&&!landed.phase&&
   !memcmp(&expected,&init->random,sizeof(expected)));
 m->original_call.candidate_offset-=4;
 if(street&&md4&&rank>=4){
  C(gh_enemy202_hit_0020a178(&landed,enemy,player,6,&pc)&&pc==0x20a178&&!landed.phase&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  enemy->entry.b.work->room=0x105;
  C(gh_enemy202_hit_0020a178(&landed,enemy,player,rank,&pc)&&pc==0x20a178&&!landed.phase&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  enemy->entry.b.work->room=0x101;
 }
 if(street||(md1&&(enemy->entry.b.work->room==0x102||
    (enemy->entry.b.work->room==0x105&&prior&&!turned)))){
  /* A dangling attachment cannot authorize an unarmed retry. */
  put(a+0x708,1);
  C(gh_enemy202_hit_0020a178(&landed,enemy,player,rank,&pc)&&pc==0x20a178&&!landed.phase&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  put(a+0x708,0);
 }
 if(street||md1||md4||offset==0xb44||(offset==0x380&&enemy->entry.request.dependency_kind==0x200&&word(a+0x564)==0x200)){
  put(a+0x17ac,13);
  C(gh_enemy202_hit_0020a178(&landed,enemy,player,rank,&pc)&&pc==0x20a178&&!landed.phase&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  put(a+0x17ac,prior);
 }
 C(!gh_game_mt_next_0030f348(&expected,&draw));
 if(rank>=3)C(!gh_game_mt_next_0030f348(&expected,&draw));
 const int res=gh_enemy202_hit_0020a178(&landed,enemy,player,rank,&pc);
 if(res)fprintf(stderr,"CARD_FALL landed result%d pc%X phase%u\n",res,pc,landed.phase);
 C(!res&&landed.phase==5&&landed.reacted&&word(a+0x2f4)==0x701&&!word(a+0x17ac)&&word(a+0x16e8)==points&&
   !(word(a+0x548)>>16)&&word(a+0x17b4)==12&&!memcmp(&expected,&init->random,sizeof(expected)));
 if(late){
  memcpy(a+0x17ca,&(uint16_t){9},2);a[0x17b0]=14;
  C(gh_enemy_em00_unarmed_knockdown(enemy,player));
  put(a+0x17ac,1);C(!gh_enemy_em00_unarmed_knockdown(enemy,player));put(a+0x17ac,0);
 }
 if(md1){
  memcpy(a+0x17ca,&(uint16_t){9},2);a[0x17b0]=14;
  C(gh_enemy_em03_unarmed_knockdown(enemy,player));
  put(a+0x17ac,prior?prior:1);C(!gh_enemy_em03_unarmed_knockdown(enemy,player));put(a+0x17ac,0);
 }
 *random=expected;
}

static void check_r105_ground_retake(gh_enemy_actor *enemy,gh_title_player_view *player,
 unsigned rank,unsigned offset,unsigned frame,unsigned mirror,unsigned prior,gh_game_mt *random)
{
 check_ground_retake_behavior(enemy,player,rank,offset,frame,mirror,prior,random,rank==2);
}

/* Isolate the original R105 EM00/03 guard or the exchanged EM27 combo. */
enum {
  CASE_6B = 0x6b,
  CASE_INDIRECT = 0x100,
  CASE_MIRROR = 0x200,
  CASE_OBSCURED = 0x400,
  CASE_RANK2 = 0x800,
  CASE_DIM = 0x1000,
  CASE_PLACED = 0x2000,
  CASE_HEAT = 0x4000,
  CASE_MD2_FIFTH = 0x8000,
  CASE_EXHAUST = 0x10000,
  CASE_REINFORCEMENT = 0x20000,
  CASE_RANK3 = 0x40000,
  CASE_STREET = 0x80000,
  CASE_ACTIVATION = 0x100000,
  CASE_PENDING_CRITICAL = 0x200000
};
typedef struct { unsigned row,frame,power,counter; } r105_contact_case;
static void check_r105_combo(gh_disc *disc,gh_enemy_actor_bindings *b,gh_room_state *room,const gh_bundle *bundle,
 const uint8_t *elf,size_t elfBytes,r105_contact_case contact)
{
 const int pending_critical=(contact.counter&CASE_PENDING_CRITICAL)!=0;
 const int activation=(contact.counter&CASE_ACTIVATION)!=0;
 const int indirect=(contact.counter&CASE_INDIRECT)!=0;
 const int mirror=(contact.counter&CASE_MIRROR)!=0;
 const int obscured=(contact.counter&CASE_OBSCURED)!=0;
 const int street_md0_guard=contact.row==0x39c&&(contact.counter&CASE_STREET);
 const int street_heat_kick=(contact.counter&(CASE_STREET|CASE_HEAT))==(CASE_STREET|CASE_HEAT);
 const int street_expiry=contact.row==0x19c&&(contact.counter&CASE_STREET)&&(contact.counter&CASE_EXHAUST);
 const unsigned rank=street_md0_guard||street_heat_kick||street_expiry?5u:contact.counter&CASE_RANK3?3u:contact.counter&CASE_RANK2?2u:1u;
 const int dim=(contact.counter&CASE_DIM)!=0,placed_entry=(contact.counter&CASE_PLACED)!=0;
 const int hot_combo=!street_heat_kick&&(contact.counter&CASE_HEAT)&&contact.row<0x600;
 const int md2_heat=!street_heat_kick&&(contact.counter&CASE_HEAT)&&!hot_combo;
 const int md2_fifth=(contact.counter&CASE_MD2_FIFTH)!=0;
 const int expiry=(contact.counter&CASE_EXHAUST)&&contact.row<0x800;
 const int md1_expiry=expiry&&(contact.row==0x69c||contact.row==0x6dc);
 const int md2_exhaust=(contact.counter&CASE_EXHAUST)&&!expiry;
 const int reinforcement=(contact.counter&CASE_REINFORCEMENT)!=0;
 const int street_test=(contact.counter&CASE_STREET)!=0;
 contact.counter &= ~(CASE_PENDING_CRITICAL | CASE_ACTIVATION | CASE_STREET | CASE_RANK3 |
                      CASE_REINFORCEMENT | CASE_EXHAUST | CASE_MD2_FIFTH | CASE_HEAT | CASE_INDIRECT |
                      CASE_MIRROR | CASE_OBSCURED | CASE_RANK2 | CASE_DIM | CASE_PLACED);
 const unsigned row=contact.row,power=contact.power,frame=contact.frame;
 const unsigned counter=contact.counter==CASE_6B?0:contact.counter;
 const int early_stun=contact.counter==5&&(row==0x2e0||row==0x2e8);
 const int landed=row==0x5e8,rising=row==0x358||row==0x368;
 const int recovered=rising&&row==0x368&&frame==3;
 const int pressure=rising&&row==0x358&&frame==3&&!mirror;
 const int stunned=row==0x5f0||early_stun||landed||(rising&&!recovered),evading=row==0xec;
 const int second=row!=0x138,guard=row==0x39c||row==0x7c4,grab=row==0x50c;
 const int turn=row==0xdc||row==0xe4||row==0x67c||row==0x684,triangle=power==12,recoil=row==0x2e0||row==0x2e8;
 const int mirrored_recoil=recoil&&!reinforcement&&(mirror||(counter>=3&&counter<=6)),escape=row==0x518;
 const int md2_recoil=row==0x9b0||row==0x9c0||row==0x9d0||row==0x9d8;
 const int mirrored_critical=mirror&&triangle&&row==0x8e4&&frame==15;
 const int mirrored_finish=mirror&&triangle&&!mirrored_critical&&(row==0x8cc||row==0x8e4||row==0x924);
 const int md2_finish=(mirrored_finish||md2_recoil||row==0x918||row==0x8d8)&&!md2_heat&&!md2_exhaust&&triangle;
 const int late_dodge=placed_entry&&reinforcement&&(recoil||row==0x19c||row==0x1ac||row==0xb8)&&counter==6;
 const int secondary_evade=late_dodge&&row==0x2e8;
 const int projectile=power==20,md0_projectile=projectile&&(row==0x1b8||row==0x3c4||(row==0x5e0&&placed_entry));
 const int exchanged_shot=projectile&&street_test&&row==0x98;
 const int md4_side=projectile&&(row==0x66c||row==0x674);
 const int md4_walk=md4_side||(projectile&&(row==0x648||row==0x658)),md2_chase=projectile&&row==0x838;
 const int md4_attack=projectile&&row==0x6c4;
 const int md4_front=projectile&&(row==0x784||row==0x78c);
 const int md4_projectile=md4_attack||md4_front||md4_walk||(projectile&&(turn||row==0x69c)),falling_shot=projectile&&(row==0x5e0||row==0xabc);
 const int airborne=power==10&&row==0x69c;
 const int late_guard=reinforcement&&((row==0x7c4&&rank==2&&triangle&&!counter)||(projectile&&!md0_projectile&&!md4_projectile)||airborne);
 const int late_md0_guard=reinforcement&&row==0x39c&&triangle;
 const int leap=reinforcement&&row==0x1b8&&triangle;
 const int late_md0=reinforcement&&(late_md0_guard||leap||(row==0x18c&&triangle&&rank==2)||md0_projectile);
 const int md4_idle=row==0x648;
 const int md4_impact=triangle&&(row==0x5f8||row==0x600);
 const int md4_capture=reinforcement&&triangle&&(row==0x67c||row==0x684);
 const int md4_partner=reinforcement&&triangle&&row==0x1c0;
 const int md4_recovery=reinforcement&&triangle&&(md4_impact||md4_partner||row==0x660||row==0x658||(row>=0x3c4&&row<=0x3ec));
 const int md4_guard=reinforcement&&triangle&&row==0x7c4&&rank==1;
 const int md4_swing=md4_capture||md4_guard||md4_recovery||md4_projectile||md4_idle||(row==0x6f4&&!projectile)||(row==0x6a4&&!projectile)||row==0x6b0||(!md1_expiry&&(row==0x6dc||(row==0x69c&&!airborne)));
 const int md2_idle=row==0x828||row==0x830;
 const int md2_turn=row==0x85c||row==0x864;
 const int md2_step=md2_turn||row==0x84c||row==0x854;
 const int md2_landing=row==0xabc||row==0xac4;
 const int md2_grab=row==0xc5c;
 const int md2_kick=mirrored_finish||md2_step||md2_grab||md2_chase||md2_landing||row==0x8e4||row==0x8cc||row==0x8d8||md2_idle||row==0x930||row==0x93c||row==0x918||row==0xb2c||md2_recoil;
 const int lethal_grab=grab&&triangle&&!dim&&(frame==14||frame==15);
 const int lethal_attack=row==0x144&&triangle&&frame==26;
 const int lethal_recoil=triangle&&recoil&&rank==2&&counter==7;
 const int lethal_kick=lethal_grab||lethal_attack||lethal_recoil;
 const int stride=row==0xcc||row==0xd4,tail=row==0x138&&frame>=64;
 const int late_combo=row==0x138&&(frame==53||frame==54);
 const int gave=tail||late_combo;
 const int counter_end=row==0x3a4,grab_end=grab&&frame>=28&&!activation;
 const int short_give=row==0x6b8&&!triangle;
 const int flipping=row==0x618||row==0x620;
 const int recovery=row>=0x3c4&&row<=0x3ec,waiting=stride||row==0x98||row==0xb0||recovery||counter_end;
 const int incoming_6b=recovery&&contact.counter==CASE_6B;
 /* HP before this hit and the previous Take ledger are independent.
  * The counter restores HP while leaving the last power available. */
 typedef struct {uint32_t state,hp,prior_hp,prior_power,skill;} interrupted;
 interrupted sample={0x11500,318,322,4,10};
 if(!second)sample=(interrupted){0x11600,322,0,0,4};
 if(triangle)sample=frame==13?(interrupted){sample.state,306,306,12,29}:(interrupted){sample.state,318,318,6,29};
 if(grab)sample=triangle?(interrupted){0x14b00,219,219,12,29}:(interrupted){0x14b00,301,307,6,4};
 if(dim&&triangle)sample=grab?(interrupted){0x14b00,64,76,12,29}:(interrupted){0x11600,81,81,12,29};
 if(lethal_grab)sample=(interrupted){0x14b00,frame==14?3:12,frame==14?15:24,12,29};
 if(row==0x98)sample=triangle?(interrupted){0x10000,171,171,12,29}:(interrupted){0x10000,315,318,3,4};
 if(row==0x98&&rank==2&&power==4)sample=(interrupted){frame==6?0x1500:0x1600,300,303,3,4};
 if(stride)sample=(interrupted){row==0xcc?0x10900:0x01010900,291,291,4,29};
 if(tail)sample=(interrupted){0x11600,294,294,4,0};
 if(late_combo)sample=(interrupted){0x11600,288,292,4,0};
 if(row==0x144)sample=lethal_attack?(interrupted){0x11500,1,13,12,29}:(interrupted){0x11500,287,287,6,0};
 if(row==0xb0)sample=triangle?(interrupted){0x30000,322,0,0,29}:(interrupted){0x30000,311,311,4,0};
 if((row==0xb0||row==0x98)&&rank==2&&triangle)
  sample=frame==3?(interrupted){row==0xb0?0x30000:0x10000,96,96,4,29}:
                  (interrupted){row==0xb0?0x1600:0x1500,187,199,12,29};
 if(recovery)sample=triangle?(interrupted){0x16c00,219,231,12,29}:(interrupted){0x16c00,297,297,6,4};
 if(incoming_6b)sample=(interrupted){0x16b00,322,0,0,10};
 if(indirect&&row==0x1ac&&power==3&&frame==25)sample=(interrupted){0x11500,309,312,3,0};
 if(turn)sample=triangle?(interrupted){0x01010800,198,210,12,29}:(interrupted){0x01010800,318,318,6,4};
 if(recoil)sample=triangle?(interrupted){0x10101,171,183,12,29}:(interrupted){0x10101,303,309,6,4};
 if(row==0x6b8)sample=(interrupted){0x11500,168,218,12,29};
 if(counter_end)sample=(interrupted){0,96,96,4,0};
 if(flipping)sample=(interrupted){0x11401,24,36,12,0};
 if(grab_end)sample=(interrupted){0x14b00,235,239,4,0};
 if(short_give)sample=(interrupted){0x11500,235,239,4,0};
 if(recoil&&frame==55)sample=(interrupted){0x10101,186,198,12,4};
 if(row==0x138&&counter)sample=(interrupted){0x11600,219,231,12,29};
 if(stunned)sample=early_stun?(interrupted){0x10101,181,193,12,29}:(interrupted){0x10f01,219,231,12,29};
 const int stun_punch=row==0x5f0&&!triangle;
 if(stun_punch)sample=(interrupted){0x10f01,21,24,3,power==3?0:power==4?4:10};
 const int lethal_stun=stun_punch&&frame==2&&power==4;
 if(lethal_stun)sample=(interrupted){0x10f01,4,7,3,4};
 const int finish_attack=rank==2&&power==3&&((row==0x138&&frame==1)||(row==0x144&&frame==8));
 if(finish_attack)sample=second?(interrupted){0x11500,3,7,4,0}:(interrupted){0x11600,1,7,6,0};
 if(evading)sample=(interrupted){0x01010a00,243,255,12,29};
 if(lethal_recoil)sample=mirror?(interrupted){0x10101,4,16,12,29}:(interrupted){0x10101,12,24,12,29};
 const int short_flinch=(hot_combo||expiry)&&(row==0x2d0||row==0x2d8);
 const int hot_kick=placed_entry&&triangle&&!counter&&!reinforcement&&(row==0x12c||row==0x19c);
 const int placed_step=placed_entry&&stride&&counter==6;
 const int placed_swing=placed_entry&&(row==0x19c||row==0xb8||placed_step||(late_dodge&&row==0x1ac));
 const int placed_dodge=placed_entry&&(recoil||placed_swing),placed_finish=placed_entry&&!late_dodge&&(row==0x1ac||row==0x144);
 if(placed_finish)sample=row==0x144?(interrupted){0x11500,14,26,12,29}:(interrupted){0x11500,2,14,12,29};
 if(placed_dodge)sample=placed_swing?(interrupted){0x11500,50,62,12,29}:(interrupted){0x10101,62,74,12,29};
 if(placed_step)sample=(interrupted){row==0xcc?0x10900:0x01010900,70,74,12,29};
 if(late_dodge&&placed_swing)sample=(interrupted){row==0xb8?0x10700:0x11500,(row==0xb8||row==0x1ac)?74:54,0,0,29};
 if(late_md0||md4_swing)sample=(interrupted){0x11500,74,0,0,29};
 if(md4_recovery)sample=(interrupted){row==0x660?0x10600:row==0x658?0x10700:0x16c00,38,38,12,29};
 if(md4_recovery&&row==0x660&&frame==28)sample=(interrupted){0,62,74,12,29};
 if(md4_capture)sample=(interrupted){0x1800,74,0,0,29};
 if(md2_kick)sample=(interrupted){row==0x828?0x10000:row==0x830?0x10500:0x11500,148,0,0,triangle?29:0};
 if(md2_recoil)sample=(interrupted){0x10101,triangle?124:136,148,triangle?12:6,triangle?29:10};
 if(row==0x9b0)sample=(interrupted){0x10001,120,128,4,13};
 if(row==0x9c0)sample=(interrupted){0x10001,128,136,4,10};
 const int early_md2=row==0x8e4&&frame==11&&triangle&&!md2_heat;
 const int late_md2=row==0x930&&frame==45&&triangle&&!md2_heat;
 const int counter_attack=row==0x8e4&&md2_fifth&&!md2_heat&&triangle&&!early_md2;
 if(counter_attack)sample=(interrupted){0x11500,52,76,12,29};
 if(md2_exhaust)sample=mirror?(interrupted){0x10101,4,28,12,29}:(interrupted){0x10101,28,52,12,29};
 if(md2_finish)sample=(interrupted){0x10101,11,23,12,29};
 if(md2_grab)sample=(interrupted){0x14b00,148,0,0,triangle?29:10};
 if(md2_step)sample=(interrupted){0x101,64,76,12,29};
 if(md2_landing)sample=(interrupted){0x10701,76,124,24,29};
 if(md2_landing&&triangle&&!md2_heat)sample=(interrupted){0xd01,100,112,12,29};
 if(row==0xb2c)sample=(interrupted){0x11401,md2_fifth?76:100,md2_fifth?124:148,24,29};
 if(row==0x8d8)sample=(interrupted){0x11500,4,28,24,29};
 if(mirrored_finish)sample=(interrupted){0x11500,4,16,12,29};
 if(row==0x918)sample=(interrupted){0x11500,3,15,12,29};
 if(landed)sample=(interrupted){0xd01,141,153,12,29};
 if(rising)sample=(interrupted){0x10d01,117,129,12,29};
 const int giving=md2_heat&&((row==0x930&&frame==42)||(row==0x8e4&&frame==16));
 if(row==0x8e4&&giving)sample=(interrupted){0x11500,124,148,12,29};
 if(airborne)sample=(interrupted){0x11500,74,0,0,0};
 if(leap)sample=(interrupted){0x14200,74,0,0,29};
 if(md4_partner)sample=(interrupted){0x16500,74,0,0,29};
 if(md4_impact)sample=(interrupted){0x11101,18,38,20,29};
 if(projectile){
  if(falling_shot)sample=(interrupted){0x10701,0,0,12,0};
  else if(exchanged_shot)sample=(interrupted){0x10000,322,0,0,0};
  else if(md0_projectile)sample=(interrupted){recovery?0x16c00:0x14200,74,0,0,0};
  else if(md2_idle)sample=(interrupted){0x10000,124,148,12,0};
  else if(md2_chase)sample=(interrupted){0x10700,28,52,24,0};
  else if(md4_attack)sample=(interrupted){0x11600,38,38,12,0};
  else if(md4_front)sample=(interrupted){0x10101,50,62,12,0};
  /* 2147D0 executes both sides with mirror zero. Keep the selector
   * that actually issued each paired motion before interrupting it. */
  else if(md4_side)sample=(interrupted){row==0x66c?0x10900:0x1010900,34,54,20,0};
  else if(turn)sample=(interrupted){0x1010800,54,74,20,0};
  else if(md4_projectile)sample=(interrupted){md4_idle?0x10000:md4_walk?0x10700:0x11500,74,0,0,0};
  else sample=(interrupted){0x11500,50,50,12,0};
 }
 if(hot_combo){
  sample=(interrupted){grab?0x14b00:0x11500,290,295,5,0};
  if(short_flinch)sample=(interrupted){0x10001,250,256,3,4};
  if(recoil)sample=frame==74?(interrupted){0x10101,290,295,5,4}:(interrupted){0x10101,278,290,6,4};
 }
 if(hot_kick)sample=(interrupted){0x11500,row==0x12c?53:69,0,0,29};
 if(expiry)sample=md1_expiry?(interrupted){0x11500,74,0,0,4}:
    grab?(interrupted){0x14b00,268,276,4,13}:(interrupted){0x10001,262,270,4,13};
 if(street_expiry)sample=(interrupted){0x11500,26,50,12,4};
 if(activation)sample=(interrupted){row==0x98?0x1500:grab?0x14b00:0x11600,295,301,6,13};
 const uint32_t behavior=leap?0x24200002:early_md2?0x00200002:late_md2?0x04200002:street_expiry?0x04300002:mirrored_finish?0x04200002:md2_grab?(rank==1?0x04a00102:0x04a00002):falling_shot?(md0_projectile?0x24201102:0x04201102):md4_projectile?(md4_walk?0x24200502:0x24200102):
    md2_chase?0x04200502:md0_projectile?(recovery?0x24200502:0x24200102):(counter_attack||row==0x8d8)?0x04200102:
    projectile?((md2_idle||exchanged_shot)?0x04200502:0x04200102):late_dodge?0x24200102:md2_landing?0x04201002:
    (late_md0||md4_impact)?0x24200102:md4_partner?0x24200002:md4_recovery?(row==0x660||street_test?0x24200402:0x24200502):md4_swing?0x24200002:(md2_exhaust||(md2_finish&&!md2_fifth))?0x04200202:
    (giving||short_give)?0x04300002:md2_idle?0x04200602:
    (row==0x8e4||row==0x930||row==0x93c||row==0xb2c)&&!(md2_fifth&&(md2_heat||row==0x8e4))?0x04200202:
    dim?0x04200802:landed?0x04201082:incoming_6b?0x04008400:stunned?0x04200082:
    waiting?(obscured?0x04000402:0x04200402):0x04200002;
 const uint32_t status_bits=(leap||activation||grab_end||short_flinch||(hot_combo&&recoil))?0x08000000:(md4_attack||md4_recovery||md4_front||md4_walk||md2_chase||md0_projectile||falling_shot)?0x08000000:
    md2_finish&&md2_recoil&&!md2_fifth?0x08000001:(md2_landing||md2_idle||md2_recoil||row==0xb2c)?0x08000000:
    turn||(rank==2&&recoil&&!stunned)?0x08000001:(flipping||stunned||rising||evading||waiting||gave||recoil)?0x08000000:0x08000400;
 const uint32_t hp=sample.hp,action=sample.state,saved_hp=sample.prior_hp,saved_power=sample.prior_power;
 C(room->active[8]>=3&&room->active[12+2*24+0x13]==2);
 const int exchanged_guard=guard&&counter;
 const int placed=street_expiry||((row==0x150||placed_finish||hot_kick||(street_heat_kick&&!md4_swing))&&triangle);
 const int md1_punch=row==0x7c4&&power==3&&rank==2;
 const unsigned stamp=md1_expiry||md1_punch?1:late_guard?6:(late_md0||late_dodge)?7:md4_swing?8:md2_fifth?5:md2_kick?3:(placed||placed_dodge)?0:guard&&triangle&&!exchanged_guard?(row==0x7c4):2;
 /* EMS physical rows are packed. The two AT0 actors use stamps 3
  * and 5, so a stamp is not an array index. */
 unsigned physical=0;
 while(physical<room->active[8]&&room->active[12+physical*24+0x13]!=stamp)physical++;
 C(physical<room->active[8]);
 room->active[8]=(uint8_t)(physical+1);
 unsigned first=physical;
 if(airborne){
  first=0;
  while(first<physical&&room->active[12+first*24+0x13]!=3)first++;
  C(first<physical);
 }
 gh_em_resource_prefix prefix={.stage=5,.prefix_complete=1,.page=room->active,.spawn_cursor=first};
 gh_enemy_ems_bindings eb={.actor=*b};
 gh_enemy_ems *owner=NULL;
 uint32_t pc=0,handle=0;
 int detail=0;
 const unsigned expected_item=indirect?0x9c1:0x3c3;
 if(indirect)gh_game_mt_seed_0030f2b0(&b->entry.init->random,3);
 const int status=gh_enemy_ems_spawn_00294ca0(&owner,&prefix,room,&eb,&pc,&detail);
 if(status)fprintf(stderr,"R105 spawn %d pc%08X detail%d stage%u\n",status,pc,detail,prefix.stage);
 C(!status&&owner&&prefix.stage==9);
 gh_game_title_player *actor=NULL;
 if(late_md0||late_dodge||md4_swing){
  gh_enemy_ems_set_call set={0};
  C(!gh_enemy_ems_set_002952d0(owner,&set,stamp,&actor,&pc)&&actor&&set.index==physical);
 }
 C(!gh_enemy_manager_get_00290868(b->entry.init,stamp,&actor)&&actor&&
   !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&handle);
 gh_enemy_ems_live live;
 C(!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202&&live.model&&live.physical_row==physical);
 gh_enemy_actor *enemy=live.enemy202;
 uint8_t *a=actor->view.bytes;
 if(late_md0||late_dodge){
  C(enemy->entry.request.flags==0x50100000u&&word(a+0x1644)==enemy->entry.request.flags&&
    !gh_actor_motion_registered_md0_wave_counter(&enemy->motion.motion.b));
  C(!gh_enemy_clear_set_flags_002736f8(&actor->view,room,&pc)&&word(a+0x1644)==0x40100000u&&
    word(room->active+12+physical*24+8)==0x40100000u&&
    gh_actor_motion_registered_md0_wave_counter(&enemy->motion.motion.b));
 }
 if(stamp<2||late_md0||late_dodge||late_guard)C(gh_enemy_entry_model_is_default_counter(live.model)&&word(a+0x564)==(stamp==1||late_guard?0x203:0x200)&&
    enemy->entry.initialize.model.occurrence==(stamp==1||late_guard?1:0)&&!enemy->timers.held&&
    !enemy->entry.request.dependency_flags&&enemy->hitareas.created[0]);
 else if(md4_swing)C(gh_enemy_entry_model_has_registered_resource(live.model)&&word(a+0x564)==0x202&&
    enemy->entry.initialize.model.occurrence==4&&!enemy->timers.held&&!enemy->timers.loose);
 else if(md2_kick)C(gh_enemy_entry_model_has_registered_resource(live.model)&&word(a+0x564)==0x20a&&
    enemy->entry.initialize.model.occurrence==2&&!enemy->entry.request.dependency_flags&&enemy->hitareas.created[0]);
 else C(gh_enemy_entry_model_has_registered_resource(live.model)&&word(a+0x564)==0x227&&
   enemy->entry.request.dependency_kind==0x200&&enemy->entry.request.dependency_flags==1&&
   !enemy->entry.request.appearance&&word(a+0x560)==expected_item&&
   gh_enemy_entry_has_exchange_item(&enemy->entry)&&enemy->hitareas.created[0]);
 if(stamp==2&&contact.row==0x50c&&contact.frame==4&&contact.power==12){
  C(!verify_registered_unarmed_take(owner,b,elf,elfBytes,stamp,2,40,0x3f,
     UINT32_MAX,0,0x3fc00000,60,80));
  C(!verify_registered_unarmed_take(owner,b,elf,elfBytes,stamp,2,30,0x3e,
     UINT32_MAX,0,0x3fc00000,45,85));
 }
 gh_title_player_view player;
 uint8_t *pl=calloc(1,GH_TITLE_PLAYER_BYTES);
 C(pl&&!gh_title_player_construct_00107e40(pl,GH_TITLE_PLAYER_BYTES,&player));
 put(pl+0x548,0x00640064);put(pl+0x2fc,0x01000000);put(pl+0x2f4,0x10b00);
 put(pl+0x5e8,power==6?13:power==3?0:sample.skill);put(pl+0x15f4,0x520);put(pl+0x5fc,0);put(pl+0x250,word(pl+0x250)&~0x8000u);
 const float target[4]={1000,0,1000,1},source[4]={1000,0,1001,1};
 memcpy(actor->view.alias_f0,target,16);memcpy(player.alias_f0,source,16);
 put(a+0x250,word(a+0x250)&~0x8000u);put(a+0x54c,0);
 if(md4_idle&&!projectile){
  gh_actor_motion *motion=&enemy->motion.motion;
  const uint8_t *r=motion->b.resource;
  turn_release_probe release={0};stamp9_6b_sound_probe cue={0};
  motion->b.effect=turn_release;motion->b.context=&release;
  motion->b.sound=stamp9_6b_record_sound;motion->b.sound_context=&cue;
  gh_actor_motion_call idle={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&idle,motion,&motion->b,word(r+row),
    word(r+row+4),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&idle)&&idle.complete);
  C(frame<motion->motion.frames);
  motion->sequence_time=(float)frame;memcpy(a+0x41c,&motion->sequence_time,4);
  put(a+0x2f4,0x1500);put(a+0x16c4,2);put(a+0x16d0,0x24200102);put(a+0x16d4,0x08000000);
  put(a+0x618,frame==3?1091186692:1091105484);put(a+0x5a8,0x3f800000);put(a+0x760,0);
  put(a+0x104,0);put(a+0x3ac,0);put(a+0x6ec,0);a[0x17c3]=0;
  const gh_game_mt before=b->entry.init->random;
  gh_game_mt expected=before;uint32_t draw;
  C(!gh_game_mt_next_0030f348(&expected,&draw));
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x21a538};
  motion->original_call.candidate_offset++;
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes)&&move.frontier==0x21a538&&
    !move.substate67_motion.active&&!memcmp(&before,&b->entry.init->random,sizeof(before)));
  motion->original_call.candidate_offset--;
  a[0x570]=65;a[0x571]=1;put(a+0x574,2);release.pause=1;
  int rc=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes);
  if(move.frontier!=0x306200)fprintf(stderr,"MD4 idle release %X stage%u row%X\n",move.frontier,move.substate67_stage,(unsigned)move.reaction_resource_offset);
  C(rc&&move.frontier==0x306200&&!move.substate67_motion.complete&&
    !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  release.pause=0;
  rc=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes);
  if(move.frontier!=0x26ef60)fprintf(stderr,"MD4 idle attack %X stage%u row%X\n",move.frontier,move.substate67_stage,(unsigned)move.reaction_resource_offset);
  C(rc&&move.frontier==0x26ef60&&word(a+0x2f4)==0x11500&&move.substate67_motion.complete&&
    motion->motion.offset==word(r+0x69c)&&motion->sequence_offset==word(r+0x6a0)&&
    !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  free(pl);C(!gh_enemy_ems_release_native(&owner,&pc));return;
 }
 int take_released=0;
 gh_hitarea_object give[5],take,saved=enemy->hitareas.units[0];
 gh_hitarea_frame_bindings lb;uint32_t pause[2];float matrices[2][16];
 uint8_t raw[0x630]={0};
 gh_title_player_view om={0};
 if(projectile){
  C(!gh_om3be_construct_001b8ff8(raw,sizeof(raw),&om));
  put(raw+0x2fc,0x03be0000);put(raw+0x610,3);
  memcpy(om.alias_f0,source,16);
 }
 gh_actor_motion *air=NULL;
 gh_title_player_view *secondary=projectile?&om:NULL;
 if(airborne){
  gh_game_title_player *body_actor=NULL;
  gh_enemy_ems_live body_live;
  uint32_t body_handle;
  C(!gh_enemy_manager_get_00290868(b->entry.init,3,&body_actor)&&body_actor&&
    !gh_enemy_ems_handle_for_actor(owner,body_actor,&body_handle)&&
    !gh_enemy_ems_live_at(owner,body_handle,&body_live)&&body_live.enemy202);
  secondary=&body_actor->view;
  air=&body_live.enemy202->motion.motion;
  uint8_t *q=secondary->bytes;
  memcpy(secondary->alias_f0,source,16);
  put(q+0x250,word(q+0x250)&~0x8000u);
  put(q+0x2f4,0x10301);put(q+0x548,148);put(q+0x17ac,4);put(q+0x17b4,5);
  put(q+0x16d0,0x04201202);put(q+0x54c,0x40000000);q[0x17c3]=0;
  gh_actor_motion_call fly={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&fly,air,&air->b,word(air->b.resource+0x9f8),
    word(air->b.resource+0x9fc),0,2,0,1)&&!gh_actor_motion_call_step_002a8578(&fly)&&
    fly.complete&&gh_actor_motion_bound_md2_exhaustion(air));
 }
 publish_em27_strike(enemy,actor,secondary,&player,elf,elfBytes,power,give,&take,matrices,&lb,pause);
 enemy->hitareas.units[0]=take;
 gh_actor_motion *m=&enemy->motion.motion;
 gh_actor_motion_call call={0};
 const gh_object_view *resource=&enemy->entry.resource;
 uint16_t flags[256];
 const int street_strike=md4_swing&&(row==0x6a4||row==0x6dc||row==0x6f4)&&street_test;
 const unsigned seq_row=row+(row==0x6b8||street_strike||street_expiry||(street_heat_kick&&!md4_swing)?8:4);
 const unsigned span=test_attack_intervals(resource->bytes,resource->file_extent,row,seq_row,flags,sizeof(flags)/sizeof(*flags));
 if(span<=frame)fprintf(stderr,"R105 hit row%X sample%u span%u\n",row,frame,span);
 C(span>frame&&((turn||short_flinch)?span==11:span>14)&&span<=sizeof(flags)/sizeof(*flags));
 if(row==0x144)C(flags[frame]==(lethal_attack?0x40:frame<18?0x840:0x940));
 if(row==0x1ac)C(flags[frame]==(frame>=25&&frame<=27?0x900:frame>=10&&frame<=30?0x800:0));
 if(row==0x138)C(flags[frame]==(activation?0xc0:tail?0:(frame==13||late_combo)?0x9c0:0x8c0));
 if(short_give)C(flags[frame]==0xdc2);
 if(grab)C(flags[frame]==(frame>=44?0x10:grab_end?0:hot_combo?0x900:frame<10?0:0x800));
 if(recoil&&frame==37)C(flags[frame]==0x10);
 if(guard)C(flags[frame]==(stamp==1||late_guard||md4_guard?0:0xc0));
 if(rising)C(flags[frame]==0x208);
 else if(landed)C(flags[frame]==0x218);
 else if(flipping||waiting||turn||stunned||evading)C(!flags[frame]);
 if(gave)put(a+0x5fc,1);
 put(a+0x2f4,action);put(a+0x570,0xffff);a[0x17c3]=(uint8_t)(row==0xac4||mirrored_critical||mirrored_finish||md2_step||row==0xb2c||(md2_recoil&&mirror)||mirrored_recoil||(mirror&&(flipping||turn||guard||grab||landed||rising||row==0x138))||(lethal_grab&&frame==14));put(a+0x5a8,0x3f800000);
 C(!gh_actor_motion_call_open_parameters_002a8578(&call,m,&m->b,word(resource->bytes+row),
   word(resource->bytes+seq_row),0,(leap||(md0_projectile&&!recovery)||falling_shot)?5:escape?0:(md4_front||recoil||md2_recoil||short_flinch)?2:rising?10:(landed||md2_landing)?5:(flipping||md4_impact||guard||stunned||evading||row==0xb2c)?3:(turn||md2_turn)?5:10,
   evading?0x40:a[0x17c3]?2:0,!escape&&!incoming_6b)&&!gh_actor_motion_call_step_002a8578(&call)&&call.complete);
 put(a+0x548,(hp<<16)|((hot_kick||md1_expiry||late_md0||md4_swing||airborne)?74:md2_kick?148:322));put(a+0x54c,0);put(a+0x16d0,behavior);put(a+0x16d4,status_bits);
 put(a+0x6ec,0);put(a+0x760,1008042240u);put(a+0x104,1065792187u);
 put(a+0x1734,0);put(a+0x1740,0);put(a+0x17cc,stunned?0x42ea0000:0);put(a+0x17ac,saved_hp);put(a+0x17b4,saved_power);
 put(a+0x3ac,flags[frame]);m->sequence_time=(float)frame;
 memcpy(a+0x41c,&m->sequence_time,4);memcpy(a+0x430,&(float){(float)(frame+1)},4);
 if (pending_critical) {
   /* Drive a registered MD4 through 21A538 and keep its real issued
   * directory across the two branches of the incoming Give07. */
   gh_game_init_state *init = b->entry.init;
   C(row == 0x69c && frame == 59 && power == 4 && rank == 1 && md4_swing &&
     gh_enemy_actor_active(&enemy->entry) && !enemy->timers.held && !enemy->timers.loose);
   uint8_t *score = enemy->entry.b.save.bytes + 0x1c;
   const uint32_t old_score = word(score);
   memcpy(score, &(uint16_t){0}, 2);
   init->heat[0x10] = 0;
   put(a + 0x2f4, 0x1500);
   put(a + 0x16c4, 0);
   put(a + 0x618, 0x40800000);
   put(a + 0x16d0, 0x04200002);
   put(a + 0x16d4, 0x08000400);
   put(a + 0x548, 0x004a004a);
   put(a + 0x17ac, 0);
   put(a + 0x17b4, 0);
   /* Rank one selects 69C at distance squared four. */
   gh_game_mt_seed_0030f2b0(&init->random, 1);
   stamp9_6b_sound_probe voice = {0};
   m->b.sound = stamp9_6b_record_sound;
   m->b.sound_context = &voice;
   const float *rate = enemy->b.canonical_rate;
   enemy->b.canonical_rate = NULL;
   gh_enemy202_move attack = {.stage = 10, .pending_ai_pc = 0x21a538, .substate67_stage = 160};
   const int opened = gh_enemy202_move_00208be0(&attack, enemy, &player, elf, elfBytes);
   if (attack.frontier != 0x157c18)
     fprintf(stderr, "MD4_CRITICAL open rc%d pc%X stage%u row%X\n", opened, attack.frontier,
             attack.substate67_stage, attack.reaction_resource_offset);
   C(opened && attack.frontier == 0x157c18 && attack.substate67_motion.complete &&
     attack.reaction_resource_offset == row && m->original_call.melee.dependency == 0x202 &&
     m->original_call.melee.motion_row == row && m->original_call.melee.sequence_row == row + 4);
   enemy->b.canonical_rate = rate;
   for (unsigned tick = 0; tick <= 59; ++tick) {
     int ended = 0;
     uint32_t sample_pc = 0;
     C(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &sample_pc) && !ended);
   }
   C(m->sequence_time == 59 && word(a + 0x41c) == 0x426c0000 && word(a + 0x430) == 0x42700000 &&
     (word(a + 0x3ac) & 0xffffu) == 0x980 && word(a + 0x2f4) == 0x11500 &&
     m->motion.offset == word(resource->bytes + row) &&
     m->sequence_offset == word(resource->bytes + row + 4));
   put(a + 0x16d0, 0x04200002);
   put(a + 0x16d4, 0x08000400);
   put(a + 0x548, 0x004a004a);
   put(a + 0x17ac, 0);
   put(a + 0x17b4, 0);
   memcpy(a + 0x17ca, &(uint16_t){0}, 2);
   const gh_game_mt before = init->random;
   const gh_actor_motion issued = *m;
   uint8_t *baseline = malloc(actor->view.size);
   C(baseline);
   memcpy(baseline, a, actor->view.size);
   for (unsigned bad = 0; bad < 2; ++bad) {
     gh_enemy202_hit_call invalid = {0};
     if (!bad)
       ++m->original_call.candidate_offset;
     else
       put(a + 0x3ac, word(a + 0x3ac) ^ 0x100u);
     C(gh_enemy202_hit_0020a178(&invalid, enemy, &player, 1, &pc) && !invalid.phase &&
       word(a + 0x548) == 0x004a004a && !word(a + 0x17ac) && !word(a + 0x17b4) &&
       !memcmp(&before, &init->random, sizeof(before)));
     *m = issued;
     memcpy(a, baseline, actor->view.size);
   }
   uint8_t heat[sizeof(init->heat)];
   memcpy(heat, init->heat, sizeof(heat));
   for (unsigned timed = 0; timed < 2; ++timed) {
     *m = issued;
     memcpy(a, baseline, actor->view.size);
     init->random = before;
     memcpy(init->heat, heat, sizeof(heat));
     memcpy(a + 0x17ca, &(uint16_t){timed ? 9 : 0}, 2);
     gh_enemy202_hit_call hit = {0};
     const int result = gh_enemy202_hit_0020a178(&hit, enemy, &player, 1, &pc);
     if (result)
       fprintf(stderr, "MD4_CRITICAL timer%u rc%d pc%X phase%u HP%u power%u\n", timed ? 9 : 0, result, pc,
               hit.phase, word(a + 0x548) >> 16, word(a + 0x17b4));
     C(!result && hit.phase == 5 && hit.reacted && word(a + 0x17ac) == 74);
     if (!timed)
       C((word(a + 0x548) >> 16) == 66 && word(a + 0x17b4) == 8);
     else
       C(hit.cleared_amplification && word(a + 0x17b4) == power && (word(a + 0x548) >> 16) == 74 - power);
     const uint32_t hp = word(a + 0x548), stored = word(a + 0x17b4);
     const gh_game_mt completed = init->random;
     C(!gh_enemy202_hit_0020a178(&hit, enemy, &player, 1, &pc) && word(a + 0x548) == hp &&
       word(a + 0x17b4) == stored && !memcmp(&completed, &init->random, sizeof(completed)));
   }
   put(score, old_score);
   free(baseline);
   puts(
       "PASS MD4 active21A538 realSEQ980 sample59 Give07 power4: zero17CA double8 HP74->66, nonzero timer original branch, staleSEQ rejects and completed-hit retry");
   goto release_contact;
 }
 if(counter_end){a[0x436]=1;put(a+0x430,word(a+0x41c));}
 if(stunned||evading)put(a+0x104,0);
 if(evading){
  put(a+0x41c,1076258401u);put(a+0x430,1081710994u);
  memcpy(&m->sequence_time,a+0x41c,4);
 }
 const float sample_time=m->sequence_time;
 if(hot_combo){
  gh_game_init_state *init=b->entry.init;
  const uint8_t previous=init->heat[0x10];init->heat[0x10]=1;
  put(pl+0x15f4,0x510);put(a+0x16e8,0);put(a+0x16ec,0);put(a+0x5b4,0);
  const unsigned critical=(flags[frame]&0x100u)!=0,stored=power*(1+critical);
  gh_game_mt expected=init->random;
  uint32_t draw;
  for(unsigned fault=0;fault<3;fault++){
   gh_enemy202_hit_call invalid={0};
   if(!fault)m->original_call.candidate_offset+=4;
   if(fault==1)put(pl+0x15f4,0x500);
   if(fault==2)a[0x622]=1;
   C(gh_enemy202_hit_0020a178(&invalid,enemy,&player,rank,&pc)&&!invalid.phase&&
     (word(a+0x548)>>16)==hp&&!memcmp(&expected,&init->random,sizeof(expected)));
   if(!fault)m->original_call.candidate_offset-=4;
   put(pl+0x15f4,0x510);a[0x622]=0;
  }
  gh_enemy202_hit_call hit={0};
  const int result=gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc);
  if(result)fprintf(stderr,"Heat EM27 row%X original%X phase%u state%X\n",row,pc,hit.phase,word(a+0x2f4));
  C(!result&&hit.reacted&&hit.phase==5&&word(a+0x2f4)==(critical?0x101u:1u)&&
    word(a+0x17ac)==hp&&word(a+0x17b4)==stored&&(word(a+0x548)>>16)==hp-stored*2);
  C(!memcmp(&expected,&init->random,sizeof(expected))&&word(a+0x16e8)==5);
  C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&(word(a+0x548)>>16)==hp-stored*2);
  put(a+0x17ac,hp-stored);
  C(gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&pc==0x208f34&&!word(a+0x5b4));
  put(a+0x17ac,hp);
  C(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(a+0x5b4)==(critical?24u:8u));
  hit.phase=9;
  for(unsigned i=0;i<3;i++)C(!gh_game_mt_next_0030f348(&expected,&draw));
  C(!gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&hit.phase==10&&
    hit.impact.bank==(critical?0x58:0)&&hit.impact.heat_after_critical==critical&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  put(a+0x16d4,0x08000000);
  C(critical?gh_enemy_r105_strong_square_post(enemy,&player):gh_enemy_r105_combo_sample(enemy));
  init->heat[0x10]=0;
  C(!gh_enemy_front_combo_debit(&enemy->entry,hp,hp-stored*2,stored,0)&&
     gh_enemy_front_combo_debit(&enemy->entry,hp,hp-stored*2,stored,1)&&
    !gh_enemy_front_combo_debit(&enemy->entry,hp-1,hp-stored*2,stored,1));
  init->heat[0x10]=previous;
  goto release_contact;
 }
 if(hot_kick){
  gh_game_init_state *init=b->entry.init;
  const uint8_t previous=init->heat[0x10];init->heat[0x10]=1;
  put(pl+0x15f4,0x510);pl[0x1684]=1;
  memset(a+0x17b9,1,5);put(a+0x16e8,0);put(a+0x16ec,0);put(a+0x5b4,0);
  C(flags[frame]==(row==0x12c?0x940:0x900));
  gh_game_mt expected=init->random;uint32_t draw;
  for(unsigned bad=0;bad<3;bad++){
   gh_enemy202_hit_call invalid={0};
   if(!bad)m->original_call.candidate_offset+=4;
   if(bad==1)a[0x17bb]=2;
   if(bad==2)put(pl+0x15f4,0x500);
   C(gh_enemy202_hit_0020a178(&invalid,enemy,&player,rank,&pc)&&!invalid.phase&&
     (word(a+0x548)>>16)==hp&&!memcmp(&expected,&init->random,sizeof(expected)));
   if(!bad)m->original_call.candidate_offset-=4;
   a[0x17bb]=1;put(pl+0x15f4,0x510);
  }
  gh_enemy202_hit_call hit={0};
  C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&hit.reacted&&hit.phase==5&&
    word(a+0x2f4)==0x701&&word(a+0x17b4)==24&&word(a+0x17ac)==hp&&(word(a+0x548)>>16)==hp-48);
  a[0x17b0]=15; /* 208BE0 phase 5, before rank points and stun. */
  expected=init->random;
  C(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&
    word(a+0x5b4)==3u*(15u<<(draw&1u))&&!memcmp(&expected,&init->random,sizeof(expected)));
  hit.phase=9;a[0x538]=1;init->enemies[0x538]=0;
  for(unsigned i=0;i<3;i++)C(!gh_game_mt_next_0030f348(&expected,&draw));
  C(!gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&hit.phase==10&&hit.impact.bank==0x58&&
    hit.impact.index==0x12&&hit.impact.heat_after_critical&&!memcmp(&expected,&init->random,sizeof(expected)));
  C(gh_enemy_em00_critical_post(m->b.model));
  C(!arena_critical_voice(enemy,disc,elf,elfBytes));
  put(a+0x17ac,hp-24);C(!gh_enemy_em00_critical_post(m->b.model));put(a+0x17ac,hp);
  put(a+0x16d4,0x08000000);a[0x17b0]=14;a[0x17ca]=9;
  C(gh_enemy_em00_unarmed_knockdown(enemy,&player));
  put(a+0x17ac,hp-1);C(!gh_enemy_em00_unarmed_knockdown(enemy,&player));
  init->heat[0x10]=previous;
  goto release_contact;
 }
 if(activation||expiry){
  gh_game_init_state *init=b->entry.init;
  const uint8_t previous=init->heat[0x10];init->heat[0x10]=(uint8_t)activation;
  const unsigned saved_room=b->entry.work->room;
  if(street_expiry){
   b->entry.work->room=0x101;put(a+0x548,(hp<<16)|74);put(a+0x16c4,1);memset(a+0x17b9,1,5);
   put(a+0x41c,0x41866665);put(a+0x430,0x418ffffe);
   memcpy(&m->sequence_time,a+0x41c,4);m->sequence_window=1.2f;
   C(flags[frame]==0x802);
  }
  put(pl+0x2f4,expiry?0x10900:0x10800);put(pl+0x15f4,0x10);pl[0x1684]=1;
  for(unsigned i=0;i<2;++i){
   put(pl+0x1660+i*4,0x17);put(pl+0x1668+i*4,5);put(pl+0x1670+i*4,0x2a);put(pl+0x1678+i*4,0);
  }
  put(pl+0x1680,0xa000a);put(take.bytes+0x44,0x2a000a);put(take.bytes+0x4c,5);
  put(a+0x16e8,0);put(a+0x16ec,0);put(a+0x5b4,0);
  gh_game_mt expected=init->random;uint32_t draw;
  for(unsigned bad=0;bad<6;bad++){
   gh_enemy202_hit_call invalid={0};
   if(!bad)m->original_call.release_previous=0;
   if(bad==1)put(pl+0x166c,10);
   if(bad==2){if(activation)put(a+0x560,0);else put(pl+0x1674,0);}
   if(bad==3)put(a+0x3ac,flags[frame]^0x100);
   if (bad == 4) {
     if (md1_expiry)
       put(a + 0x41c, word(a + 0x41c) ^ 1u);
     else
       put(a + 0x2f4, street_expiry ? 0x11600 : 0x11500);
   }
   if(bad==5)m->original_call.candidate_offset+=4;
   C(gh_enemy202_hit_0020a178(&invalid,enemy,&player,rank,&pc)&&!invalid.phase&&
     (word(a+0x548)>>16)==hp&&!word(a+0x16e8)&&!memcmp(&init->random,&expected,sizeof(expected)));
   if(bad==4&&md1_expiry)memcpy(a+0x41c,&m->sequence_time,4);
   m->original_call.release_previous=1;put(pl+0x166c,5);put(pl+0x1674,0x2a);
   if(activation)put(a+0x560,expected_item);
   put(a+0x3ac,flags[frame]);put(a+0x2f4,action);m->original_call.candidate_offset=m->sequence_offset;
  }
  gh_enemy202_hit_call wave={0};
  if(md1_expiry||street_expiry)C(!gh_game_mt_next_0030f348(&expected,&draw));
  if (md1_expiry) {
    /* The action can change before Take consumes the completed sample.
     * Compare the full result with the original action below. */
    const size_t bytes = enemy->entry.object.view.size;
    uint8_t *snapshot = malloc(bytes);
    C(snapshot);
    uint8_t debit[sizeof(enemy->take_debit)];
    memcpy(debit, &enemy->take_debit, sizeof(debit));
    const gh_game_mt before = init->random;
    memcpy(snapshot, a, bytes);
    put(a + 0x2f4, 0x11600);
    gh_enemy202_hit_call other = {0};
    for (unsigned retry = 0; retry < 2; ++retry)
      C(!gh_enemy202_hit_0020a178(&other, enemy, &player, rank, &pc) && !pc && other.phase == 5 &&
        other.reacted && other.effect == 0x2a && word(a + 0x2f4) == 0x101 && word(a + 0x17ac) == hp &&
        (word(a + 0x548) >> 16) == hp - 5 && word(a + 0x17b4) == 5 && !word(a + 0x16e8) &&
        !memcmp(&expected, &init->random, sizeof(expected)));
    memcpy(a, snapshot, bytes);
    free(snapshot);
    memcpy(&enemy->take_debit, debit, sizeof(debit));
    init->random = before;
  }
  for(unsigned retry=0;retry<2;retry++){
   int rc=gh_enemy202_hit_0020a178(&wave,enemy,&player,rank,&pc);
   if(rc)fprintf(stderr,"wave row%X status%d pc%X phase%u\n",row,rc,pc,wave.phase);
   C(!rc&&wave.phase==5&&wave.reacted&&word(a+0x2f4)==0x101&&
     (activation?gh_enemy_em27_activation_take(enemy,a,&player):gh_enemy_heat_exhaustion_post(enemy,a,&player))&&
     word(a+0x17ac)==hp&&(word(a+0x548)>>16)==hp-5&&word(a+0x17b4)==5&&
     word(a+0x16e8)==(md1_expiry?0u:5u)&&!memcmp(&init->random,&expected,sizeof(expected)));
  }
  C(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  wave.phase=9;
  for(unsigned i=0;i<3;i++)C(!gh_game_mt_next_0030f348(&expected,&draw));
  C(!gh_enemy202_impact_00271810(&wave,enemy,&player,&pc)&&wave.phase==10&&
    wave.impact.bank==(activation?0:0x58)&&wave.impact.index==(activation?0x40:0x10)&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  if(street_expiry)puts("PASS R101 Heat expiration on alternate MD0 19C attack with one Take roll and one pressure increment");
  b->entry.work->room=saved_room;
  init->heat[0x10]=previous;
  goto release_contact;
 }
 if(airborne){
  gh_enemy202_hit_call collision={0};
  gh_game_mt prior=b->entry.init->random,expected=prior;
  uint32_t roll;
  put(a+0x16c4,0);
  C(gh_game_mt_next_0030f348(&expected,&roll)==0);
  for(unsigned bad=0;bad<3;bad++){
   if(!bad)air->original_call.candidate_offset++;
   if(bad==1)m->original_call.motion_offset++;
   if(bad==2)put(secondary->bytes+0x17ac,6);
   C(gh_enemy202_hit_0020a178(&collision,enemy,&player,rank,&pc)&&pc==0x20a178&&
     !collision.phase&&(word(a+0x548)>>16)==74&&!memcmp(&prior,&b->entry.init->random,sizeof(prior)));
   air->original_call.candidate_offset=air->sequence_offset;m->original_call.motion_offset=m->motion.offset;
   put(secondary->bytes+0x17ac,4);
  }
  int rc=gh_enemy202_hit_0020a178(&collision,enemy,&player,rank,&pc);
  if(rc)fprintf(stderr,"MD2 collision %X phase%u flags%X %X selector%u\n",pc,collision.phase,word(a+0x16d0),word(a+0x16d4),a[0x17bc]);
  C(!rc&&collision.phase==5&&collision.reacted&&collision.effect==0x2e&&word(a+0x2f4)==0x1101&&
    word(a+0x17ac)==74&&(word(a+0x548)>>16)==64&&word(a+0x17b4)==10&&
    gh_enemy_registered_body_collateral_take(enemy)&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  goto release_contact;
 }
 if(projectile){
  const gh_game_mt before=b->entry.init->random;
  gh_game_mt expected=before;
  gh_enemy202_hit_call shot={0};
  const unsigned draws=md2_idle||md2_chase||falling_shot||exchanged_shot?0:1;
  const unsigned shot_room=b->entry.work->room;
  if(exchanged_shot){
   /* Keep the published MD0 and TXE0 item from the EMS fixture. */
   C(indirect&&rank==2&&a[0x17bc]==2&&a[0x17bd]==2&&!gh_enemy_devil_projectile_take(enemy));
   b->entry.work->room=0x102;
   put(a+0x16e8,0);put(a+0x16ec,0);
   put(a+0x560,0x3c3);C(!gh_enemy_devil_projectile_take(enemy));put(a+0x560,0x9c1);
   a[0x17bc]=1;C(!gh_enemy_devil_projectile_take(enemy));a[0x17bc]=2;
  }
  if(falling_shot)a[0x17ca]=4;
  uint32_t draw;
  if(draws)C(!gh_game_mt_next_0030f348(&expected,&draw));
  C(gh_enemy_devil_projectile_take(enemy));
  if (md4_side) {
    a[0x2f7] ^= 1;
    C(gh_enemy202_hit_0020a178(&shot, enemy, &player, rank, &pc) && pc == 0x20a178 && !shot.phase &&
      (word(a + 0x548) >> 16) == hp && !memcmp(&before, &b->entry.init->random, sizeof(before)));
    a[0x2f7] ^= 1;
  }
  /* In particular 828 and 838 have identical empty tracks and status. */
  put(a+0x2f4,action==0x10700?0x10000:0x10700);
  C(gh_enemy202_hit_0020a178(&shot,enemy,&player,rank,&pc)&&pc==0x20a178&&!shot.phase&&
    (word(a+0x548)>>16)==hp&&!memcmp(&before,&b->entry.init->random,sizeof(before)));
  put(a+0x2f4,action);
  for(unsigned bad=0;bad<4;bad++){
   if(bad==0)put(raw+0x610,0x2c);
   if(bad==1)m->original_call.candidate_offset++;
   if(bad==2)put(take.bytes+0x4c,21);
   if(bad==3)put(take.bytes+0x40,0);
   C(!gh_enemy_devil_projectile_take(enemy));
   C(gh_enemy202_hit_0020a178(&shot,enemy,&player,rank,&pc)&&pc==0x20a178&&!shot.phase&&
     word(a+0x2f4)==action&&(word(a+0x548)>>16)==hp&&!memcmp(&before,&b->entry.init->random,sizeof(before)));
   put(raw+0x610,3);m->original_call.candidate_offset=m->sequence_offset;
   put(take.bytes+0x4c,20);put(take.bytes+0x40,UINT32_MAX);
  }
  pc=0;
  int res=gh_enemy202_hit_0020a178(&shot,enemy,&player,rank,&pc);
  if(res)fprintf(stderr,"OM3BE %X shot %d pc%08X phase%u\n",row,res,pc,shot.phase);
  if(falling_shot){
   C(!res&&shot.phase==5&&!shot.reacted&&shot.effect==0x2e&&word(a+0x2f4)==action&&
     a[0x17ca]==10&&!word(a+0x17ac)&&!(word(a+0x548)>>16)&&word(a+0x17b4)==12&&
     !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   goto release_contact;
  }
  C(!res&&shot.phase==5&&shot.reacted&&shot.effect==0x2e&&word(a+0x2f4)==0x1101&&
    word(a+0x17ac)==hp&&(word(a+0x548)>>16)==hp-20&&word(a+0x17b4)==20&&
    !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  if(exchanged_shot){
   C(word(a+0x16e8)==20&&gh_enemy_devil_projectile_take(enemy));
   b->entry.work->room=shot_room;
  }
  if(md2_idle){
   /* The ordinary guard timer expires on sample 15 before B74 ends.
    * The positive override selects 13 without a draw at 262AA8. */
   gh_actor_motion_call guard_call={0};
   put(a+0x2f4,0x01006900);put(a+0x16d0,0x04202502);put(a+0x16d4,0x08000000);
   put(a+0x16c4,2);put(a+0x16c0,0x3f800000);put(a+0x173c,0);put(a+0x1734,0);
   put(a+0x600,0);put(a+0x618,1085287028);put(a+0x760,0);
   C(!gh_actor_motion_call_open_parameters_002a8578(&guard_call,m,&m->b,word(resource->bytes+0xb74),
      word(resource->bytes+0xb78),0,3,0,1)&&!gh_actor_motion_call_step_002a8578(&guard_call)&&guard_call.complete);
   put(a+0x2f4,0x01016900);put(a+0x430,0x41700000);
   int ended=0;
   C(!gh_actor_motion_step_00157c18(m,*b->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
     !ended&&!a[0x436]&&m->sequence_time==15);
   for(unsigned bad=0;bad<3;bad++){
    gh_enemy202_move reject={.stage=10,.pending_ai_pc=0x23afd8,.substate67_stage=109};
    if(bad==0)put(a+0x600,0x3f800000);
    if(bad==1)put(a+0x173c,0x3f800000);
    if(bad==2)m->original_call.candidate_offset++;
    C(gh_enemy202_move_00208be0(&reject,enemy,&player,elf,elfBytes)&&reject.frontier==0x262aa8&&
      word(a+0x2f4)==0x01016900&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
    put(a+0x600,0);put(a+0x173c,0);m->original_call.candidate_offset=m->sequence_offset;
   }
   gh_enemy202_move decide={.stage=10,.pending_ai_pc=0x23afd8,.substate67_stage=109};
   const int result=gh_enemy202_move_00208be0(&decide,enemy,&player,elf,elfBytes);
   if(decide.frontier!=0x26ef60)fprintf(stderr,"B74 decision pc%X state%X phase%u\n",decide.frontier,word(a+0x2f4),decide.substate67_stage);
   C(result&&decide.frontier==0x26ef60&&word(a+0x2f4)==0x1300&&
     !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   puts("PASS R105 B74 dispatch on both expired timers before the end of the guard");
  }
  if(md2_chase){
   gh_actor_motion_call windup={0};
   put(a+0x2f4,0x1a00);put(a+0x548,(28u<<16)|148);put(a+0x16d0,0x04200102);put(a+0x16d4,0x08000400);
   put(a+0x444,0x3f800000);put(a+0x3a8,0x3f800000);put(a+0x570,0xffff);a[0x17c3]=0;
   C(!gh_actor_motion_call_open_parameters_002a8578(&windup,m,&m->b,word(resource->bytes+0x950),
     word(resource->bytes+0x954),0,10,0,0)&&!gh_actor_motion_call_step_002a8578(&windup)&&windup.complete);
   put(a+0x2f4,0x11a00);
   C(!check_r103_md2_strike_voice(enemy,disc,0x950,0)&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  }
  goto release_contact;
 }
 if(escape){
  C(span==96&&!flags[19]&&flags[20]==0x10&&flags[24]==0x10&&!flags[25]);
  const gh_game_mt prior=b->entry.init->random;
  const gh_object_view *borrowed=NULL;
  put(a+0x2f4,0x01001d01);put(a+0x568,0);put(pl+0x2f4,0x10a01);
  for(unsigned bad=0;bad<9;bad++){
   switch(bad){
    case 0:put(a+0x568,1);break;
    case 1:m->original_call.release_previous=1;break;
    case 2:m->original_call.candidate_offset++;break;
    case 3:m->original_call.complete=0;break;
    case 4:case 5:m->sequence_time=bad==4?19.f:25.f;memcpy(a+0x41c,&m->sequence_time,4);break;
    case 6:put(a+0x3ac,0);break;
    case 7:put(pl+0x2f4,0x3900);break;
    case 8:m->b.borrowed_resource_handle=handle;break;
   }
   C(!gh_enemy_ems_begin_em27_escape(owner,handle,&actor->view,&player));
   put(a+0x568,0);m->original_call.release_previous=0;m->original_call.candidate_offset=m->sequence_offset;
   m->original_call.complete=1;m->sequence_time=sample_time;memcpy(a+0x41c,&sample_time,4);
   put(a+0x3ac,0x10);put(pl+0x2f4,0x10a01);m->b.borrowed_resource_handle=0;
  }
  C(gh_enemy_ems_begin_em27_escape(owner,handle,&actor->view,&player));
  put(pl+0x2f4,0x3900);
  C(gh_enemy_ems_begin_em27_escape(owner,handle,&actor->view,&player));
  gh_object_view stale=*resource;stale.source.generation++;
  gh_title_player_view copy=actor->view;
  C(!gh_enemy_ems_r105_escape(owner,handle,&player,&actor->view,&stale)&&
    !gh_enemy_ems_r105_escape(owner,handle+1,&player,&actor->view,resource)&&
    !gh_enemy_ems_r105_escape(owner,handle,&player,&copy,resource)&&
    gh_enemy_ems_r105_escape(owner,handle,&player,&actor->view,resource));
  put(pl+0x2f4,0x13900);put(pl+0x56c,0);
  C(gh_enemy_ems_em27_escape_motion(owner,handle,&player,&borrowed)==1&&borrowed->bytes==resource->bytes);
  /* Player 117600 borrows EM02's 538/53C. SEQ record two emits CORE 29. */
  gh_actor_model receiving={.root=player,.work=b->entry.work,.bound=1,.parts_ready=1};
  receiving.native_identity=&receiving;
  gh_actor_motion motion={.b={.model=&receiving,.resource=resource->bytes,.resource_bytes=resource->size,
    .work=receiving.work,.borrowed_resource_owner=live.model,.borrowed_resource_entry=&enemy->entry,
    .borrowed_resource_pools=enemy->entry.b.pools,.borrowed_resource_handle=handle},
    .bound=1,.complete=1,.sequence_valid=1,.sequence_stage=1,.sequence_pending=4,.sequence_index=2,
    .sequence_offset=word(resource->bytes+0x53c)};
  receiving.motion_owner=&motion;
  C(!gh_motion_open_mtb3(resource->bytes,resource->size,word(resource->bytes+0x538),&motion.motion));
  motion.original_call=(gh_actor_motion_invocation){.model=&receiving,.work=receiving.work,
    .resource=resource->bytes,.resource_bytes=resource->size,.motion_offset=motion.motion.offset,
    .candidate_offset=motion.sequence_offset,.complete=1,.release_previous=1};
  const uint8_t *seq=resource->bytes+motion.sequence_offset;
  const uint8_t *cue=seq+(word(seq+12)&0xffff)+24;
  C((word(seq+12)>>16)>2&&(word(cue)>>16)==0x29);
  motion.pending_sound=(gh_motion_sound_request){.model=&receiving,.actor=&receiving.root,
     .program=0x29,.sequence_owner=&motion,.sequence_record_index=2};
  memcpy(motion.pending_sound.sequence_record,cue,12);motion.sequence_source_flags=cue[6];
  gh_sequence_sound_proof proof;
  C(gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof)&&proof.source_program==0x29);
  motion.original_call.release_previous=0;C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));
  motion.original_call.release_previous=1;motion.b.borrowed_resource_handle++;
  C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));
  motion.b.borrowed_resource_handle=handle;motion.pending_sound.sequence_record[2]++;
  C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));
  motion.sequence_index=motion.pending_sound.sequence_record_index=1;
  motion.pending_sound.program=0xc8;
  C(word(cue-12)==0x00c80020u);
  memcpy(motion.pending_sound.sequence_record,cue-12,12);motion.sequence_source_flags=cue[-6];
  C(gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof)&&proof.record_index==1&&
    !proof.source_bank&&proof.source_program==0xc8&&!proof.source_flags&&!proof.variations);
  motion.pending_sound.program=0x29;C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));
  /* From the actual hold, 25BCC0 previews 50 damage before committing
   * either the surviving or lethal counter. */
  const unsigned prior_hp=frame==20?75:40;
  put(a+0x548,(prior_hp<<16)|322);put(pl+0x2fc,0x01000000);
  turn_release_probe release={.pause=1};m->b.effect=turn_release;m->b.context=&release;
  a[0x570]=65;a[0x571]=1;put(a+0x574,2);
  m->original_call.release_previous=1;
  gh_enemy202_move denied={.stage=8,.dispatch_pc=0x24c0f0};
  C(gh_enemy202_move_00208be0(&denied,enemy,&player,elf,elfBytes)&&denied.frontier==0x24c0f0&&!release.sentinel_calls);
  m->original_call.release_previous=0;
  gh_enemy202_move reaction={.stage=8,.dispatch_pc=0x24c0f0};
  const int start=gh_enemy202_move_00208be0(&reaction,enemy,&player,elf,elfBytes);
  if(reaction.frontier!=0x306200)fprintf(stderr,"CARD_FALL escape start %d pc%X stage%u phase%u\n",
    start,reaction.frontier,reaction.substate67_stage,reaction.state1_phase);
  C(start&&reaction.frontier==0x306200&&release.sentinel_calls==1&&(word(a+0x548)>>16)==prior_hp);
  reaction.substate67_motion.flags=2;
  C(gh_enemy202_move_00208be0(&reaction,enemy,&player,elf,elfBytes)&&reaction.frontier==0x25bcc0&&release.sentinel_calls==1);
  reaction.substate67_motion.flags=0;
  release.pause=0;
  const int resumed=gh_enemy202_move_00208be0(&reaction,enemy,&player,elf,elfBytes);
  if(reaction.frontier!=0x26ef60)fprintf(stderr,"CARD_FALL escape resume %d pc%X stage%u phase%u state%X\n",
    resumed,reaction.frontier,reaction.substate67_stage,reaction.state1_phase,word(a+0x2f4));
  C(resumed&&reaction.frontier==0x26ef60&&release.sentinel_calls==2&&(word(a+0x548)>>16)==prior_hp&&
    word(a+0x2f4)==0x01011d01u&&m->motion.offset==word(resource->bytes+(prior_hp>50?0x528:0x530))&&
    word(a+0x5f4)==1&&m->original_call.release_previous);
  gh_enemy_ems_end_em27_escape(owner,&player);
  C(!gh_enemy_ems_em27_escape_motion(owner,handle,&player,&borrowed)&&!borrowed&&
    !gh_enemy_ems_r105_escape(owner,handle,&player,&actor->view,resource)&&
    !memcmp(&prior,&b->entry.init->random,sizeof(prior)));
  if(prior_hp>50){
   /* Complete the issued counter at its final sample. +5F4 has
    * already paid the strike. 274FE8 draws at short range before
    * 2740D8 consumes an independent mirror word. */
   C(m->motion.frames==96&&m->sequence_valid);
   put(a+0x548,((prior_hp-50)<<16)|322);put(a+0x5f4,0);
   put(a+0x54c,0);put(a+0x1734,0);put(a+0x17cc,0);put(a+0x430,0x42be0000);
   const int rise=counter==1;
   put(a+0x618,0x3f800000);a[0x17c1]=(uint8_t)!rise;
   if(rise)put(a+0x54c,0x40400000);
   gh_game_mt chosen=prior;uint32_t choice;
   if(!rise)C(!gh_game_mt_next_0030f348(&chosen,&choice)&&(choice&3));
   put(a+0x16d0,0x04200002);put(a+0x16d4,0x08000000);
   gh_enemy202_move finish={.stage=8,.dispatch_pc=0x24c0f0,.player_aux_698_known=1};
   const int ended=gh_enemy202_move_00208be0(&finish,enemy,&player,elf,elfBytes);
   if(finish.frontier!=0x26ef60)fprintf(stderr,"escape end pc%X state%X sample%f flags%X\n",
      finish.frontier,word(a+0x2f4),m->sequence_time,word(a+0x3ac));
   if(rise){
    C(ended&&finish.frontier==0x26ef60&&word(a+0x2f4)==0xd01&&a[0x436]&&
      m->sequence_time==95&&word(a+0x54c)==0x40400000&&
      !memcmp(&chosen,&b->entry.init->random,sizeof(chosen)));
    put(a+0x5f4,1);
    gh_enemy202_move reject={.stage=8,.dispatch_pc=0x24c0f0,.player_aux_698_known=1};
    C(gh_enemy202_move_00208be0(&reject,enemy,&player,elf,elfBytes)&&reject.frontier==0x24c0f0);
    put(a+0x5f4,0);
    gh_enemy202_move rise_move={.stage=8,.dispatch_pc=0x24c0f0,.player_aux_698_known=1};
    release.pause=1;a[0x570]=65;a[0x571]=1;put(a+0x574,2);
    C(gh_enemy202_move_00208be0(&rise_move,enemy,&player,elf,elfBytes)&&rise_move.frontier==0x306200&&
      release.sentinel_calls==3&&!memcmp(&chosen,&b->entry.init->random,sizeof(chosen)));
    rise_move.substate67_motion.flags^=2;
    C(gh_enemy202_move_00208be0(&rise_move,enemy,&player,elf,elfBytes)&&rise_move.frontier==0x257948&&
      release.sentinel_calls==3);
    rise_move.substate67_motion.flags^=2;
    release.pause=0;
    int result=gh_enemy202_move_00208be0(&rise_move,enemy,&player,elf,elfBytes);
    if(rise_move.frontier!=0x26ef60)fprintf(stderr,"ordinary rise %d pc%X state%X phase%u sub%u release%u row%zX blend%u flags%u rng%u/%u\n",
      result,rise_move.frontier,word(a+0x2f4),rise_move.state1_phase,rise_move.substate67_stage,release.sentinel_calls,
      m->motion.offset,m->original_call.blend_frames,m->original_call.flags,chosen.index,b->entry.init->random.index);
    C(result&&rise_move.frontier==0x26ef60&&
      release.sentinel_calls==4&&word(a+0x2f4)==0x10d01&&m->motion.offset==word(resource->bytes+0x368)&&
      m->original_call.blend_frames==10&&!m->original_call.flags&&(word(a+0x548)>>16)==prior_hp-50&&
      !memcmp(&chosen,&b->entry.init->random,sizeof(chosen)));
    puts("PASS R105 escape counter into ordinary getup, no mirror draw and one release");
    goto release_contact;
   }
   C(ended&&finish.frontier==0x26ef60&&word(a+0x2f4)==0x1401&&a[0x436]&&
      m->sequence_time==95&&(word(a+0x3ac)&0xffff)==0x208&&word(a+0x54c)==0x40a00000&&
      !memcmp(&chosen,&b->entry.init->random,sizeof(chosen)));
   /* Retire the fixture's spare receiver before the next real
    * collision pass. Only the original body decrements the cooldown. */
   enemy->hitareas.units[0]=saved;
   C(!gh_hitarea_shapes_abort_object(&take,&pc)&&!gh_hitarea_object_release_empty_001fe278(&take,&pc));
   take_released=1;
   for(unsigned i=0;i<5;i++)C(!gh_hitarea_object_set_active_001fd668(&give[i],0,&pc));
   C(!gh_collision_pairs_step_002b9d58(enemy->b.shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc));
   put(b->entry.init->object_pool+0xacd0,0);
   gh_hitarea_frame next_frame={0};
   C(!gh_frame_counter_advance(b->entry.work));
   const int cleared=gh_hitarea_frame_resume_bound_001fdfd8(b->entry.init,b->entry.work,1,
       GH_STATIC_BINARY32_REFERENCE,&next_frame,&lb,&pc);
   if(cleared||word(a+0x54c)!=0x40800000)fprintf(stderr,"flip cooldown %X frame%d pc%X speed%X work%X rate%f\n",
      word(a+0x54c),cleared,pc,word(a+0x5a8),word((const uint8_t*)b->entry.work+0x5d8),*b->canonical_rate);
   C(!cleared&&word(a+0x54c)==0x40800000);
   for(unsigned bad=0;bad<7;bad++){
    if(bad==0)a[0x436]=0;
    if(bad==1)put(a+0x5f4,1);
    if(bad==2)put(a+0x568,1);
    if(bad==3)m->original_call.candidate_offset+=4;
    if(bad==4)put(a+0x430,0x42bc0000);
    if(bad==5)put(a+0x54c,0x40c00000);
    if(bad==6)put(a+0x54c,0);
    gh_enemy202_move reject={.stage=8,.dispatch_pc=0x24c0f0,.player_aux_698_known=1};
    C(gh_enemy202_move_00208be0(&reject,enemy,&player,elf,elfBytes)&&reject.frontier==0x24c0f0&&
      word(a+0x2f4)==0x1401&&!memcmp(&chosen,&b->entry.init->random,sizeof(chosen)));
    a[0x436]=1;put(a+0x5f4,0);put(a+0x568,0);m->original_call.candidate_offset=m->sequence_offset;
    put(a+0x430,0x42be0000);put(a+0x54c,0x40800000);
   }
   gh_game_mt expected=chosen;uint32_t draw;
   C(!gh_game_mt_next_0030f348(&expected,&draw));
   gh_enemy202_move flip={.stage=8,.dispatch_pc=0x24c0f0,.player_aux_698_known=1};
   release.pause=1;a[0x570]=65;a[0x571]=1;put(a+0x574,2);
   C(gh_enemy202_move_00208be0(&flip,enemy,&player,elf,elfBytes)&&flip.frontier==0x306200&&
      release.sentinel_calls==3&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   release.pause=0;
   C(gh_enemy202_move_00208be0(&flip,enemy,&player,elf,elfBytes)&&flip.frontier==0x26ef60&&
      release.sentinel_calls==4&&word(a+0x2f4)==0x11401&&m->motion.offset==word(resource->bytes+0x618)&&
      m->original_call.flags==2u*(draw&1u)&&(word(a+0x548)>>16)==prior_hp-50&&
      !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   puts("PASS R105 escape counter end to flip, paid damage, one mirror draw and release retry");
  }
  printf("PASS R105 exchanged short hold 518 frame %u, live 538 and timer-zero borrow\n",frame);
  goto release_contact;
 }
 if(street_heat_kick){
  gh_game_init_state *init=b->entry.init;
  const unsigned previous_room=b->entry.work->room,prior=row==0x6f4?2:row==0x6a4?26:74;
  const unsigned remaining=prior>24?prior-24:0;
  const uint8_t previous_heat=init->heat[0x10];
  b->entry.work->room=0x101;init->heat[0x10]=1;put(pl+0x15f4,0x510);
  put(a+0x548,(prior<<16)|74);put(a+0x2f4,0x11500);put(a+0x16c4,1);
  put(a+0x16d0,0x04200002);put(a+0x16d4,0x08000400);put(a+0x5b4,0);
  put(a+0x17ac,prior==74?0:prior+24);put(a+0x17b4,prior==74?0:12);
  memset(a+0x17b9,1,5);a[0x17b9]=!md4_swing;
  C(flags[frame]==(row==0x69c?0x80:row==0x6a4?0x8c0:row==0x6f4?0x800:row==0x12c?0x840:0));
  gh_game_mt expected=init->random;
  for(unsigned fault=0;fault<4;fault++){
   gh_enemy202_hit_call invalid={0};
   if(!fault)m->original_call.candidate_offset+=4;
   if(fault==1)put(pl+0x15f4,0x500);
   if(fault==2)a[0x622]=1;
   if(fault==3)a[0x17c3]=1;
   C(gh_enemy202_hit_0020a178(&invalid,enemy,&player,rank,&pc)&&pc==0x20a178&&!invalid.phase&&
     word(a+0x548)==((prior<<16)|74)&&!memcmp(&init->random,&expected,sizeof(expected)));
   if(!fault)m->original_call.candidate_offset-=4;
   put(pl+0x15f4,0x510);a[0x622]=0;a[0x17c3]=0;
  }
  gh_enemy202_hit_call hit={0};
  int rc=gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc);
  if(rc||!hit.reacted)fprintf(stderr,"R101 Heat row%X pc%X phase%u hp%u flags%X\n",
    row,pc,hit.phase,word(a+0x548)>>16,flags[frame]);
  C(!rc&&hit.phase==5&&hit.reacted&&word(a+0x17ac)==prior&&word(a+0x17b4)==12&&
    word(a+0x548)==((remaining<<16)|74)&&word(a+0x2f4)==(remaining?0x101:0x701));
  expected=init->random;
  C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&word(a+0x548)==((remaining<<16)|74)&&
    !memcmp(&init->random,&expected,sizeof(expected)));
  if(md4_swing){
   C(gh_enemy_md4_heat_debit(enemy)&&gh_enemy_md4_interrupted_sample(enemy));
   put(a+0x17ac,remaining?prior-1:25);
   C(!gh_enemy_md4_heat_debit(enemy)&&gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&pc==0x208f34);
   put(a+0x17ac,prior);
  }
  a[0x17b0]=15;
  C(!gh_enemy202_hit_stun_0028ed28(enemy,&pc));
  hit.phase=9;a[0x538]=1;init->enemies[0x538]=0;
  C(!gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&hit.phase==10);
  if(md4_swing&&remaining){
   put(a+0x104,0);put(a+0x16d4,0x08000000);
   turn_release_probe release={0};m->b.effect=turn_release;m->b.context=&release;
   stamp9_6b_sound_probe cue={.pause=1};m->b.sound=stamp9_6b_record_sound;m->b.sound_context=&cue;
   gh_enemy202_move response={.stage=8};
   uint32_t draw;expected=init->random;
   C(!gh_game_mt_next_0030f348(&expected,&draw));
   for(unsigned retry=0;retry<2;retry++){
    rc=gh_enemy202_move_00208be0(&response,enemy,&player,elf,elfBytes);
    C(rc&&response.frontier==0x2cba48&&response.state1_phase==8&&response.substate67_motion.complete&&
      m->motion.offset==word(resource->bytes+0x784+8*(draw&1))&&!memcmp(&expected,&init->random,sizeof(expected)));
   }
  }
  b->entry.work->room=previous_room;init->heat[0x10]=previous_heat;
  printf("PASS R101 rank 5 Heat kick %X/%X HP %u to %u retained 12\n",row,seq_row,prior,remaining);
  goto release_contact;
 }
 if(street_strike){
  const unsigned room_before=b->entry.work->room;
  b->entry.work->room=0x101;
  put(a+0x2f4,0x11500);put(a+0x16d0,0x04200002);put(a+0x16d4,0x08000400);
  put(a+0x548,38u<<16|74);put(a+0x17ac,38);put(a+0x17b4,12);
  if(row==0x6a4){
   put(a+0x41c,0x41e40000);put(a+0x430,0x41f00000);m->sequence_time=28.5f;
   C(flags[28]==0x8c0&&flags[30]==0x9c0);
  }else if(row==0x6dc){
   C(span==81&&flags[13]==0x800&&!flags[51]);
   put(a+0x41c,0x424c0000);put(a+0x430,0x42500000);put(a+0x3ac,flags[51]);
   m->sequence_time=51.0f;m->sequence_window=1.0f;
   C(gh_enemy_md4_interrupted_sample(enemy));
   put(a+0x3ac,flags[13]);
   put(a+0x41c,0x4157fffc);put(a+0x430,0x416ffffc);
   memcpy(&m->sequence_time,a+0x41c,4);
  }else{
   C(span==64&&flags[2]==0);
   put(a+0x41c,0x403ffffc);put(a+0x430,0x408ffffd);
   memcpy(&m->sequence_time,a+0x41c,4);
  }
  m->sequence_window=1.5f;
  C(gh_enemy_md4_interrupted_sample(enemy));
  put(a+0x3ac,row==0x6a4?flags[30]:flags[frame]^0x10u);
  C(!gh_enemy_md4_interrupted_sample(enemy));put(a+0x3ac,flags[frame]);
  a[0x17c3]^=1;C(!gh_enemy_md4_interrupted_sample(enemy));a[0x17c3]^=1;
  put(a+0x2f4,0x101);put(a+0x17ac,50);C(gh_enemy_md4_interrupted_sample(enemy));
  put(a+0x17ac,38);C(!gh_enemy_md4_interrupted_sample(enemy));
  put(a+0x2f4,0x11500);
  m->original_call.candidate_offset++;C(!gh_enemy_md4_interrupted_sample(enemy));m->original_call.candidate_offset--;
  put(a+0x2f4,0x7000);put(a+0x16d4,0x08000000);
  C(gh_enemy_md4_interrupted_sample(enemy));
  put(a+0x17ac,50);C(!gh_enemy_md4_interrupted_sample(enemy));put(a+0x17ac,38);
  turn_release_probe release={.pause=1};m->b.effect=turn_release;m->b.context=&release;
  memcpy(a+0x570,&(uint16_t){321},2);put(a+0x574,2);
  gh_enemy202_move response={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x23e6b0};
  const gh_game_mt expected=b->entry.init->random;
  int rc=gh_enemy202_move_00208be0(&response,enemy,&player,elf,elfBytes);
  if(response.frontier!=0x306200)fprintf(stderr,"street counter pc%X rc%d stage%u\n",response.frontier,rc,response.substate67_stage);
  C(rc&&response.frontier==0x306200&&release.sentinel_calls==1&&response.reaction_resource_offset==0x3ac&&
    !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  release.pause=0;
  rc=gh_enemy202_move_00208be0(&response,enemy,&player,elf,elfBytes);
  C(rc&&response.frontier==0x26ef60&&release.sentinel_calls==2&&m->motion.offset==word(resource->bytes+0x3ac)&&
     !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  b->entry.work->room=room_before;
  printf("PASS R101 %X/%X fractional interruption, debit, refund to fixed 3AC and release retry without a draw\n",row,seq_row);
  goto release_contact;
 }
 if(md4_swing&&!md4_guard){
  if(md4_capture){
   /* The selector has changed to 18, but 214298's turn is still bound. */
   put(a+0x16c4,2);put(a+0x16d4,0x08000000);put(a+0x104,0);
   put(a+0x430,word(a+0x41c));m->step_dt=1;
   const gh_game_mt random=b->entry.init->random;
   gh_enemy202_move grab={.stage=10,.pending_ai_pc=0x223470};
   a[0x436]=0;
   C(gh_enemy202_move_00208be0(&grab,enemy,&player,elf,elfBytes)&&grab.frontier==0x223470&&
     !grab.substate67_motion.active&&!memcmp(&random,&b->entry.init->random,sizeof(random)));
   a[0x436]=1;
   const int rc=gh_enemy202_move_00208be0(&grab,enemy,&player,elf,elfBytes);
   if(grab.frontier!=0x26ef60)fprintf(stderr,"MD4 capture pc%X stage%u\n",grab.frontier,grab.substate67_stage);
   C(rc&&grab.frontier==0x26ef60&&word(a+0x2f4)==0x11800&&
     m->motion.offset==word(resource->bytes+0x6e8)&&m->sequence_offset==word(resource->bytes+0x6ec)&&
     m->original_call.complete&&m->blend_frames==3&&!memcmp(&random,&b->entry.init->random,sizeof(random)));
   m->sequence_time=row==0x67c?6:4;
   memcpy(a+0x41c,&m->sequence_time,4);memcpy(a+0x430,&(float){m->sequence_time+1},4);
   put(a+0x3ac,0);
   C(gh_enemy_md4_interrupted_sample(enemy));
  }
  if(md4_partner){
   C(!flags[frame]&&span==51&&m->original_call.blend_frames==10);
   a[0x17c3]^=1;C(!gh_enemy_md4_interrupted_sample(enemy));a[0x17c3]^=1;
   put(a+0x3ac,0x10);C(!gh_enemy_md4_interrupted_sample(enemy));put(a+0x3ac,0);
  }
  if(md4_recovery){
   const uint32_t stale=row==0x658?0x16c00:0x10700;
   put(a+0x2f4,stale);
   C(!gh_enemy_md4_interrupted_sample(enemy));
   put(a+0x2f4,action);
   C(gh_enemy_md4_interrupted_sample(enemy));
  }
  put(a+0x16c4,2);put(a+0x760,1071649694);put(a+0x104,1078174153);
  gh_game_mt before=b->entry.init->random;
  gh_enemy202_hit_call hit={0};
  m->original_call.candidate_offset+=4;
  C(gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&pc==0x20a178&&!hit.phase&&
    word(a+0x548)==((hp<<16)|74u)&&!memcmp(&before,&b->entry.init->random,sizeof(before)));
  m->original_call.candidate_offset-=4;
  int rc=gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc);
  if(rc||!hit.reacted)fprintf(stderr,"MD4 kick row%X pc%X rc%d phase%u state%X hp%u mode%x selectors%u/%u/%u/%u/%u\n",
    row,pc,rc,hit.phase,word(a+0x2f4),word(a+0x548)>>16,word(a+0x16c4),a[0x17b9],a[0x17ba],a[0x17bb],a[0x17bc],a[0x17bd]);
  C(!rc&&hit.phase==5&&hit.reacted&&word(a+0x17ac)==hp&&word(a+0x17b4)==12&&(word(a+0x548)>>16)==hp-12);
  C(word(a+0x2f4)==0x101&&gh_enemy_md4_interrupted_sample(enemy));
  put(a+0x104,0);put(a+0x16d4,0x08000000);
  gh_game_mt expected=b->entry.init->random;uint32_t draw;
  turn_release_probe release={0};m->b.effect=turn_release;m->b.context=&release;
  stamp9_6b_sound_probe cue={.pause=1};m->b.sound=stamp9_6b_record_sound;m->b.sound_context=&cue;
  gh_enemy202_move response={.stage=8};
  m->original_call.candidate_offset++;
  C(gh_enemy202_move_00208be0(&response,enemy,&player,elf,elfBytes)&&response.frontier==0x24c0f0&&
   !response.state1_phase&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  m->original_call.candidate_offset--;
  C(!gh_game_mt_next_0030f348(&expected,&draw));
  for(unsigned retry=0;retry<2;retry++){
   rc=gh_enemy202_move_00208be0(&response,enemy,&player,elf,elfBytes);
   if(response.frontier!=0x2cba48)fprintf(stderr,"MD4 hurt row%X pc%X phase%u state%X\n",row,response.frontier,response.state1_phase,word(a+0x2f4));
   C(rc&&response.frontier==0x2cba48&&response.state1_phase==8&&response.substate67_motion.complete&&
     m->motion.offset==word(resource->bytes+0x784+8*(draw&1))&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  }
  if(row==0x660){
   /* After 24DA80's wait, 262AA8 may choose 18 instead of 15. */
   cue.pause=0;put(a+0x2f4,0x1800);put(a+0x16d0,0x24200002);
   m->sequence_time=45;put(a+0x41c,0x42340000);put(a+0x430,0x42380000);
   gh_enemy202_move capture={.stage=10,.pending_ai_pc=0x223470};
   put(a+0x3ac,0);
   C(gh_enemy202_move_00208be0(&capture,enemy,&player,elf,elfBytes)&&capture.frontier==0x223470&&
     !capture.substate67_motion.active&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   put(a+0x3ac,0x10);
   rc=gh_enemy202_move_00208be0(&capture,enemy,&player,elf,elfBytes);
   if(capture.frontier!=0x26ef60)fprintf(stderr,"MD4 front grab pc%X\n",capture.frontier);
   C(rc&&capture.frontier==0x26ef60&&capture.substate67_motion.complete&&
     m->motion.offset==word(resource->bytes+0x6e8)&&m->original_call.blend_frames==3&&
     !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  }
  if(md4_capture||md4_recovery)goto release_contact;
  if(row==0x6f4&&counter==1){
   /* The unarmed MD4 can restart melee on the live front reaction. */
   cue.pause=0;put(a+0x2f4,0x1500);put(a+0x16d0,0x24200102);put(a+0x16d4,0x08000000);
   put(a+0x3ac,0);m->sequence_time=20;put(a+0x41c,0x41a00000);put(a+0x430,0x41a80000);
   gh_enemy202_move follow={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x21a538};
   m->original_call.candidate_offset++;
   C(gh_enemy202_move_00208be0(&follow,enemy,&player,elf,elfBytes)&&follow.frontier==0x21a538&&
     !follow.substate67_stage&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   m->original_call.candidate_offset--;
   rc=gh_enemy202_move_00208be0(&follow,enemy,&player,elf,elfBytes);
   if(follow.frontier!=0x26ef60)fprintf(stderr,"MD4 front melee pc%X stage%u\n",follow.frontier,follow.substate67_stage);
   C(rc&&follow.frontier==0x26ef60&&m->original_call.complete&&m->original_call.release_previous);
   puts("PASS R105 MD4 front reaction to melee rejects a stale SEQ before release");
   goto release_contact;
  }
  /* The second published contact comes after the hit timer expires. */
  put(a+0x54c,0);put(a+0x16d0,0x24200002);put(a+0x16d4,0x08000000);
  put(a+0x2f4,0x10101);put(a+0x16c4,1);put(a+0x760,1072723883);put(a+0x104,1058865866);
  const int late_recoil=row==0x6f4||row==0x6a4;
  m->sequence_time=late_recoil?48.f:2.f;
  memcpy(a+0x41c,&m->sequence_time,4);
  memcpy(a+0x430,&(float){m->sequence_time+1.f},4);
  put(a+0x3ac,late_recoil?0:0x10);
  C(!gh_enemy_md4_interrupted_sample(enemy));
  put(a+0x3ac,late_recoil?0x10:0);
  if(late_recoil)put(a+0x16d0,0x24200102);
  C(gh_enemy_md4_interrupted_sample(enemy));
  gh_enemy202_hit_call next={0};
  m->original_call.candidate_offset++;
  C(gh_enemy202_hit_0020a178(&next,enemy,&player,rank,&pc)&&pc==0x20a178&&!next.phase&&
    word(a+0x548)==0x3e004a&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  m->original_call.candidate_offset--;
  if(row==0x6a4){
   put(a+0x548,0x6004a);put(a+0x17ac,18);
   rc=gh_enemy202_hit_0020a178(&next,enemy,&player,rank,&pc);
   C(!rc&&next.phase==5&&next.reacted&&word(a+0x17ac)==6&&word(a+0x17b4)==12&&word(a+0x548)==74&&
     word(a+0x2f4)==0x701);
   expected=b->entry.init->random;
   release=(turn_release_probe){.pause=1};memcpy(a+0x570,&(uint16_t){321},2);put(a+0x574,2);
   gh_enemy202_move fall={.stage=8,.dispatch_pc=0x24c0f0};
   put(a+0x17ac,13);
   C(gh_enemy202_move_00208be0(&fall,enemy,&player,elf,elfBytes)&&fall.frontier==0x24c0f0&&!fall.state1_phase);
   put(a+0x17ac,6);m->original_call.flags^=2;
   C(gh_enemy202_move_00208be0(&fall,enemy,&player,elf,elfBytes)&&fall.frontier==0x24c0f0&&!fall.state1_phase);
   m->original_call.flags^=2;
   rc=gh_enemy202_move_00208be0(&fall,enemy,&player,elf,elfBytes);
   if(fall.frontier!=0x306200)fprintf(stderr,"MD4 fall%X phase%u rc%d\n",fall.frontier,fall.state1_phase,rc);
   C(rc&&fall.frontier==0x306200&&fall.reaction_resource_offset==0x5e0&&fall.state1_phase==7&&release.sentinel_calls==1);
   release.pause=0;
   C(gh_enemy202_move_00208be0(&fall,enemy,&player,elf,elfBytes)&&fall.state1_phase==8&&
     release.sentinel_calls==2&&m->motion.offset==word(resource->bytes+0x5e0)&&
     !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   put(a+0x2f4,0x10701);put(a+0x3ac,4);put(a+0x54c,0);
   C(enemy->entry.request.flags==0x50100000u&&word(a+0x1644)==0x50100000u&&
     !gh_enemy_clear_set_flags_002736f8(&actor->view,room,&pc)&&word(a+0x1644)==0x40100000u);
   put(a+0x16c4,2);put(a+0x16d0,0x24201102);put(a+0x16d4,0x08000000);
   m->sequence_time=2;put(a+0x41c,0x40000000);put(a+0x430,0x40400000);
   gh_enemy202_hit_call repeat={0};
   const unsigned score=word(a+0x16e8);
   C(gh_enemy_md4_interrupted_sample(enemy));put(a+0x16d0,0x24201002);
   put(a+0x1644,0x50100000);C(!gh_enemy_md4_interrupted_sample(enemy));put(a+0x1644,0x40100000);
   C(gh_enemy_md4_interrupted_sample(enemy));
   for(unsigned bad=0;bad<3;bad++){
    if(bad==0)m->original_call.candidate_offset++;
    if(bad==1)put(a+0x17ac,13);
    if(bad==2){m->sequence_time=13;put(a+0x41c,0x41500000);}
    C(gh_enemy202_hit_0020a178(&repeat,enemy,&player,rank,&pc)&&pc==0x20a178&&!repeat.phase&&
      !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
    if(bad==0)m->original_call.candidate_offset--;
    if(bad==1)put(a+0x17ac,6);
    if(bad==2){m->sequence_time=2;put(a+0x41c,0x40000000);}
   }
   rc=gh_enemy202_hit_0020a178(&repeat,enemy,&player,rank,&pc);
   if(rc)fprintf(stderr,"MD4 retake pc%X phase%u rc%d\n",pc,repeat.phase,rc);
   C(!rc&&repeat.phase==5&&repeat.reacted&&word(a+0x2f4)==0x10701&&word(a+0x548)==74&&
     !word(a+0x17ac)&&word(a+0x17b4)==12&&word(a+0x16e8)==score&&
     !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   const unsigned original_room=enemy->entry.b.work->room;
   enemy->entry.b.work->room=0x101;
   check_r105_ground_retake(enemy,&player,3,0x380,9,0,2,&expected);
   check_r105_ground_retake(enemy,&player,4,0x380,12,0,0,&expected);
   /* The R101 follow-up after 2 -> 0 HP still belongs to row 388. */
   check_r105_ground_retake(enemy,&player,5,0x388,12,0,2,&expected);
   C(gh_enemy_md4_interrupted_sample(enemy));
   enemy->entry.b.work->room=original_room;
   put(a+0x16c4,2);
   check_ground_retake_behavior(enemy,&player,rank,0x380,17,0,2,&expected,0);
   C(gh_enemy_md4_interrupted_sample(enemy));
   check_r105_ground_retake(enemy,&player,rank,0x388,16,0,0,&expected);
   C(gh_enemy_md4_interrupted_sample(enemy));
   put(a+0x17ac,1);C(!gh_enemy_md4_interrupted_sample(enemy));put(a+0x17ac,0);
   release=(turn_release_probe){.pause=1};memcpy(a+0x570,&(uint16_t){321},2);put(a+0x574,2);
   gh_enemy202_move restart={.stage=8,.dispatch_pc=0x24c0f0};
   C(gh_enemy202_move_00208be0(&restart,enemy,&player,elf,elfBytes)&&restart.frontier==0x306200&&
     restart.reaction_resource_offset==0x5e0&&restart.state1_phase==7&&release.sentinel_calls==1&&
     !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   release.pause=0;
   C(gh_enemy202_move_00208be0(&restart,enemy,&player,elf,elfBytes)&&restart.state1_phase==8&&
     release.sentinel_calls==2&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   goto release_contact;
  }
  rc=gh_enemy202_hit_0020a178(&next,enemy,&player,rank,&pc);
  if(rc||!next.reacted)fprintf(stderr,"MD4 repeat row%X pc%X rc%d phase%u state%X hp%u\n",
    row,pc,rc,next.phase,word(a+0x2f4),word(a+0x548)>>16);
  C(!rc&&next.phase==5&&next.reacted&&word(a+0x17ac)==62&&word(a+0x17b4)==12&&(word(a+0x548)>>16)==50);
  /* The alternate blocked Take refunds damage and publishes 7000.
   * 23E7F0 does not consume a clip-selection draw, even on retry. */
  put(a+0x2f4,0x7000);put(a+0x548,0x3e004a);put(a+0x54c,0x40000000);
  gh_enemy202_move dodge={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x23e6b0};
  expected=b->entry.init->random;
  m->original_call.candidate_offset++;
  C(gh_enemy202_move_00208be0(&dodge,enemy,&player,elf,elfBytes)&&dodge.frontier==0x23e6b0&&
    !dodge.substate67_stage&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  m->original_call.candidate_offset--;
  release=(turn_release_probe){.pause=1};memcpy(a+0x570,&(uint16_t){321},2);put(a+0x574,2);
  rc=gh_enemy202_move_00208be0(&dodge,enemy,&player,elf,elfBytes);
  if(dodge.frontier!=0x306200)fprintf(stderr,"MD4 counter bind %X rc%d stage%u\n",dodge.frontier,rc,dodge.substate67_stage);
  C(rc&&dodge.frontier==0x306200&&release.sentinel_calls==1&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  dodge.substate67_motion.flags^=2;
  C(gh_enemy202_move_00208be0(&dodge,enemy,&player,elf,elfBytes)&&dodge.frontier==0x23eca4&&release.sentinel_calls==1);
  dodge.substate67_motion.flags^=2;release.pause=0;
  rc=gh_enemy202_move_00208be0(&dodge,enemy,&player,elf,elfBytes);
  if(dodge.frontier!=0x26ef60)fprintf(stderr,"MD4 counter sample %X rc%d stage%u\n",dodge.frontier,rc,dodge.substate67_stage);
  C(rc&&dodge.frontier==0x26ef60&&release.sentinel_calls==2&&word(a+0x2f4)==0x17000&&
    m->original_call.complete&&m->motion.offset==word(resource->bytes+0x3ac)&&m->sequence_time==2&&
    !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  /* Both exits require the sampled frame of the original dodge. */
  const int chain=late_recoil;
  m->sequence_time=10;put(a+0x41c,0x41200000);put(a+0x430,0x41300000);put(a+0x3ac,0x10);
  put(a+0x2f4,chain?0x1600:0x1500);put(a+0x16d0,0x24200102);put(a+0x16d4,0x08000000);
  gh_enemy202_move follow={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=chain?0x21fd50:0x21a538};
  m->original_call.start_frame_bits=0;
  rc=gh_enemy202_move_00208be0(&follow,enemy,&player,elf,elfBytes);
  if(!rc||follow.frontier!=follow.pending_ai_pc||follow.substate67_stage)fprintf(stderr,"MD4 exit denied chain%d rc%d pc%X ai%X stage%u\n",chain,rc,follow.frontier,follow.pending_ai_pc,follow.substate67_stage);
  C(rc&&follow.frontier==follow.pending_ai_pc&&!follow.substate67_stage&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  m->original_call.start_frame_bits=0x40000000;
  rc=gh_enemy202_move_00208be0(&follow,enemy,&player,elf,elfBytes);
  if(follow.frontier!=0x26ef60)fprintf(stderr,"MD4 exit chain%d rc%d pc%X stage%u row%X\n",chain,rc,follow.frontier,follow.substate67_stage,follow.reaction_resource_offset);
  C(rc&&follow.frontier==0x26ef60&&m->original_call.complete&&m->original_call.release_previous);
  if(chain)C(m->motion.offset==word(resource->bytes+0x6c4)&&m->sequence_offset==word(resource->bytes+0x6c8)&&
    !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  goto release_contact;
 }
 if(md2_finish){
  gh_game_init_state *init=b->entry.init;
  gh_game_mt expected=init->random;uint32_t draw;
  gh_enemy202_hit_call hit={0};
  put(a+0x17cc,0);put(a+0x5b4,0);
  m->original_call.candidate_offset+=4;
  int result=gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc);
  if(pc!=0x20a7e0)fprintf(stderr,"MD2 depleted pc%X phase%u hp%u\n",pc,hit.phase,word(a+0x548)>>16);
  C(result&&pc==0x20a7e0&&hit.phase==3&&!(word(a+0x548)>>16)&&word(a+0x17ac)==hp&&word(a+0x17b4)==12&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  m->original_call.candidate_offset-=4;
  C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&hit.phase==5&&hit.reacted&&
    word(a+0x2f4)==0x701&&word(a+0x17ac)==hp&&!memcmp(&expected,&init->random,sizeof(expected)));
  C(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&
    word(a+0x5b4)==(15u<<(draw&1u))&&!memcmp(&expected,&init->random,sizeof(expected)));
  for(unsigned i=0;i<3;++i)C(!gh_game_mt_next_0030f348(&expected,&draw));
  hit.phase=9;
  C(!gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&hit.phase==10&&hit.impact.bank==0x58&&
    hit.impact.index==0x10&&!memcmp(&expected,&init->random,sizeof(expected)));
  if(row==0x8d8){
   /* This is a live attack interrupt. The grounded fixture below
    * starts from recoil and injects a later 0xB44 pose. */
   C(word(a+0x2f4)==0x701&&word(a+0x17ac)==4);
   puts("PASS R105 MD2 interrupted before counter with one lethal kick and one impact");
   goto release_contact;
  }
  if(md2_fifth||mirrored_finish){
   a[0x17ca]=0;a[0x17b0]=0;put(a+0x16ec,0);
   turn_release_probe release={0};
   if(mirrored_finish){m->b.effect=turn_release;m->b.context=&release;}
   if(md2_fifth)check_r105_ground_retake(enemy,&player,rank,0xb44,12,0,11,&expected);
   if(mirrored_finish&&row==0x8cc)
    check_r105_ground_retake(enemy,&player,rank,0xb44,19,1,4,&expected);
   /* A second contact during the new fall preserves the phase
    * and does not repeat the roll from the grounded arm. */
   gh_actor_motion_call fall={0};
   const size_t landing=mirrored_finish?0xac4:0xabc;
   C(!gh_actor_motion_call_open_parameters_002a8578(&fall,m,&m->b,word(resource->bytes+landing),
     word(resource->bytes+landing+4),0,5,mirrored_finish?2:0,1)&&!gh_actor_motion_call_step_002a8578(&fall)&&fall.complete);
   put(a+0x16d4,0x08000000);
   m->sequence_time=2;put(a+0x41c,0x40000000);put(a+0x430,0x40400000);put(a+0x3ac,4);
   put(a+0x2f4,0x10701);put(a+0x16d0,0x04201002);put(a+0x54c,0);
   gh_enemy202_hit_call again={0};
   m->original_call.candidate_offset+=4;
   C(gh_enemy202_hit_0020a178(&again,enemy,&player,rank,&pc)&&pc==0x20a178&&!again.phase);
   m->original_call.candidate_offset-=4;
   C(!gh_enemy202_hit_0020a178(&again,enemy,&player,rank,&pc)&&again.phase==5&&again.reacted&&
     word(a+0x2f4)==0x10701&&!word(a+0x17ac)&&!memcmp(&expected,&init->random,sizeof(expected)));
  }else{
   gh_actor_motion_call fall={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&fall,m,&m->b,word(resource->bytes+0xabc),
     word(resource->bytes+0xac0),0,5,0,1)&&!gh_actor_motion_call_step_002a8578(&fall)&&fall.complete);
   m->sequence_time=35;put(a+0x41c,0x420c0000);put(a+0x430,0x42100000);put(a+0x3ac,0x218);
   put(a+0x2f4,0x10701);put(a+0x16d0,0x04201202);put(a+0x16d4,0x08000001);
   uint8_t *score=enemy->entry.b.save.bytes+0x1c;
   memcpy(score,&(uint16_t){1000},2);
   init->enemies[0x53e]=0;
   gh_enemy202_move landing={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x253de8,.state1_phase=13};
   C(!gh_game_mt_next_0030f348(&expected,&draw));
   for(unsigned retry=0;retry<2;retry++){
    int rc=gh_enemy202_move_00208be0(&landing,enemy,&player,elf,elfBytes);
    if(!rc||landing.frontier!=0x2905d0)fprintf(stderr,"MD2 transform pc%X rc%d phase%u wait%u\n",
      landing.frontier,rc,landing.state1_phase,init->enemies[0x53e]);
    C(rc&&landing.frontier==0x2905d0&&landing.transform_submit_stage==1&&
      landing.pending_transform_resource==0x220&&landing.death_transform_request.object_kind==0x220&&
      landing.death_transform_request.flags==0x02000000&&init->enemies[0x53e]==7&&
      !memcmp(&expected,&init->random,sizeof(expected)));
   }
  }
  puts("PASS R105 MD2 depleted recoil retries the dead-HP dispatch without reapplying the kick");
  goto release_contact;
 }
 if(md2_exhaust){
  gh_game_init_state *init=b->entry.init;
  init->heat[0x10]=0;put(pl+0x2f4,0x10900);put(pl+0x15f4,0x10);pl[0x1684]=1;
  for(unsigned i=0;i<2;++i){
   put(pl+0x1660+i*4,0x17);put(pl+0x1668+i*4,5);put(pl+0x1670+i*4,0x2a);put(pl+0x1678+i*4,0);
  }
  put(pl+0x1680,0xa000a);
  put(take.bytes+0x44,0x2a000a);put(take.bytes+0x4c,5);
  put(a+0x5b4,0);put(a+0x17cc,0);
  gh_game_mt expected=init->random;uint32_t draw;
  gh_enemy202_hit_call hit={0};
  put(pl+0x166c,12);
  C(gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&pc==0x20a178&&!hit.phase&&
    word(a+0x17ac)==saved_hp&&!memcmp(&expected,&init->random,sizeof(expected)));
  put(pl+0x166c,5);
  if(a[0x17bc]==1)C(!gh_game_mt_next_0030f348(&expected,&draw));
  const int result=gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc);
  if(result)fprintf(stderr,"MD2 exhaust pc%X phase%u state%X selector%u\n",pc,hit.phase,word(a+0x2f4),a[0x17bc]);
  C(!result&&hit.phase==5&&hit.reacted&&hit.effect==0x2a&&word(a+0x2f4)==(hp<=5?0x301u:0x101u)&&
    word(a+0x17ac)==hp&&(word(a+0x548)>>16)==(hp<=5?0u:hp-5)&&word(a+0x17b4)==5&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  C(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&
    word(a+0x5b4)==(15u<<(draw&1u))&&!memcmp(&expected,&init->random,sizeof(expected)));
  for(unsigned j=0;j<3;j++)C(!gh_game_mt_next_0030f348(&expected,&draw));
  hit.phase=9;
  C(!gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&hit.phase==10&&hit.impact.bank==0x58&&
    hit.impact.index==0x10&&!memcmp(&expected,&init->random,sizeof(expected)));
  if(hp<=5){
   hit.phase=12;
   gh_enemy202_move launch={.stage=8,.damage=hit};
   C(gh_enemy_md2_exhaustion_launch(enemy,&player));
   m->original_call.candidate_offset++;
   C(gh_enemy202_move_00208be0(&launch,enemy,&player,elf,elfBytes)&&launch.frontier==0x24c0f0&&
     !launch.state1_phase&&!memcmp(&expected,&init->random,sizeof(expected)));
   m->original_call.candidate_offset--;
   C(gh_enemy202_move_00208be0(&launch,enemy,&player,elf,elfBytes)&&
     launch.pending_ai_pc==0x24f638&&launch.state1_phase>=7&&word(a+0x5c8)==0xbf000000&&
     !memcmp(&expected,&init->random,sizeof(expected)));
  }
  puts("PASS R105 MD2 Heat exhaustion replaces the previous kick with centered Give2A");
  goto release_contact;
 }
 if(row==0x930&&!md2_heat&&!late_md2){
  C(flags[36]==0x900&&flags[frame]==0x901);
  const gh_game_mt expected=b->entry.init->random;
  put(a+0x1870,12);put(a+0x1874,15);put(a+0x1878,0x37);put(a+0x187c,UINT32_MAX);put(a+0x1880,0);
  put(a+0x114,0x3f800000);put(a+0x76c,0x3f800000);put(a+0x16ec,0);
  gh_enemy202_move area={.enemy=enemy,.pending_ai_pc=0x21a538,
    .runtime={&enemy->entry,&enemy->b,&enemy->nodes,&enemy->hitareas,m,&enemy->timers}};
  m->original_call.candidate_offset+=4;
  C(gh_enemy_attack_area_00260b30(&area)&&area.frontier==0x260b30);
  m->original_call.candidate_offset-=4;
  m->sequence_time=36;memcpy(a+0x41c,&m->sequence_time,4);
  C(gh_enemy_attack_area_00260b30(&area)&&area.frontier==0x260b30);
  m->sequence_time=sample_time;memcpy(a+0x41c,&m->sequence_time,4);
  const int result=gh_enemy_attack_area_00260b30(&area);
  if(result)fprintf(stderr,"MD2 long kick pc%X status%d\n",area.frontier,result);
  C(!result&&word(enemy->hitareas.units[4].bytes+0x4c)==15&&
    (word(enemy->hitareas.units[4].bytes+0x44)>>16)==0x37&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  puts("PASS R105 MD2 row 930 long kick validates the sampled Give before publishing");
  goto release_contact;
 }
 if(md2_step){
  /* The published kick has set 0101, while 214298 or 2147D0 owns the
   * sampled side. The subsequent 8E4 uses the same mirror bit. */
  gh_game_init_state *init=b->entry.init;
  uint8_t *score=enemy->entry.b.save.bytes+0x1c;
  const uint32_t old_score=word(score);
  memcpy(score,&(uint16_t){1000},2);init->heat[0x10]=0;
  gh_game_mt expected=init->random;uint32_t draw;
  put(a+0x104,0);put(a+0x16d4,0x08000000);
  turn_release_probe release={0};m->b.effect=turn_release;m->b.context=&release;
  stamp9_6b_sound_probe cue={.pause=1};m->b.sound=stamp9_6b_record_sound;m->b.sound_context=&cue;
  C(m->original_call.flags==2&&!flags[frame]);
  gh_enemy202_move stale={.stage=8},move={.stage=8};
  m->blend_frames=m->original_call.blend_frames=md2_turn?10:5;
  C(gh_enemy202_move_00208be0(&stale,enemy,&player,elf,elfBytes)&&stale.frontier==0x24c0f0&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  m->blend_frames=m->original_call.blend_frames=md2_turn?5:10;
  stale=(gh_enemy202_move){.stage=8};
  m->original_call.flags=0;
  C(gh_enemy202_move_00208be0(&stale,enemy,&player,elf,elfBytes)&&stale.frontier==0x24c0f0&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  m->original_call.flags=2;
  C(!gh_game_mt_next_0030f348(&expected,&draw));
  const int rc=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes);
  C(rc&&move.frontier==0x2cba48&&cue.calls==1&&m->motion.offset==word(resource->bytes+(draw&1?0x9d0:0x9d8))&&
    m->original_call.flags==2&&!memcmp(&expected,&init->random,sizeof(expected)));
  gh_actor_motion_call strike={0};
  put(a+0x2f4,0x11500);
  C(!gh_actor_motion_call_open_parameters_002a8578(&strike,m,&m->b,word(resource->bytes+0x8e4),
    word(resource->bytes+0x8e8),0,10,2,1)&&!gh_actor_motion_call_step_002a8578(&strike)&&strike.complete);
  const uint8_t *record=gh_effect_registered_md2_attack_record(live.model,&actor->view,0);
  C(record&&!word(record)&&word(record+4)==0x58000000&&word(record+8)==0x0007ff20);
  a[0x17c3]=0;C(!gh_effect_registered_md2_attack_record(live.model,&actor->view,0));a[0x17c3]=1;
  m->original_call.flags=0;C(!gh_effect_registered_md2_attack_record(live.model,&actor->view,0));
  m->original_call.flags=2;C(gh_effect_registered_md2_attack_record(live.model,&actor->view,0)==record);
  /* On either side of frame 61 the same 8E4 can be interrupted.
   * A mask from the other interval must not authenticate the hit. */
  const unsigned recovery=md2_fifth?61:59;
  put(a+0x2f4,0x101);put(a+0x104,0);
  put(a+0x548,(40u<<16)|148);put(a+0x17ac,52);
  m->sequence_time=(float)recovery;memcpy(a+0x41c,&m->sequence_time,4);
  memcpy(a+0x430,&(float){(float)(recovery+1)},4);
  put(a+0x3ac,md2_fifth?0:0x10);
  stale=(gh_enemy202_move){.stage=8};move=(gh_enemy202_move){.stage=8};
  C(gh_enemy202_move_00208be0(&stale,enemy,&player,elf,elfBytes)&&stale.frontier==0x24c0f0&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  put(a+0x3ac,md2_fifth?0x10:0);
  C(!gh_game_mt_next_0030f348(&expected,&draw));
  cue=(stamp9_6b_sound_probe){.pause=1};
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes)&&move.frontier==0x2cba48&&
    cue.calls==1&&m->motion.offset==word(resource->bytes+(draw&1?0x9d0:0x9d8))&&
    m->original_call.flags==2&&!memcmp(&expected,&init->random,sizeof(expected)));
  uint32_t delay;
  C(!gh_game_mt_next_0030f348(&expected,&delay)&&!gh_game_mt_next_0030f348(&expected,&draw));
  cue.pause=0;put(a+0x17cc,0x43160000);put(a+0x16d0,0x04200082);
  int result=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes);
  if(move.frontier!=0x26ef60)fprintf(stderr,"MD2 front stun pc%X phase%u state%X\n",move.frontier,move.state1_phase,word(a+0x2f4));
  C(result&&move.frontier==0x26ef60&&word(a+0x2f4)==0x10101&&
    word(a+0x5f4)==delay%45+44&&word(a+0x600)==0x41600000&&!memcmp(&expected,&init->random,sizeof(expected)));
  put(a+0x2f4,0x701);put(a+0x17ac,40);put(a+0x548,(28u<<16)|148);
  gh_game_effects *fx=b->entry.effects;
  const gh_effect_create_bindings effects={.storage={.effects=fx,.esp=fx->esp_storage,
    .esp_bytes=fx->esp_storage_bytes,.emitters=fx->emitter_storage,.emitter_bytes=fx->emitter_storage_bytes,
    .actor_match=gh_effect_create_actor_match,.context=fx},.work=b->entry.work,
    .random=&init->random,.model=live.model,.atan_coeff=b->atan_coeff};
  gh_enemy202_move fall={.stage=8};
  C(!gh_enemy202_move_bind_impact(&fall,&effects));
  cue.pause=1;
  result=gh_enemy202_move_00208be0(&fall,enemy,&player,elf,elfBytes);
  if(fall.frontier!=0x2cba48)fprintf(stderr,"MD2 stagger fall pc%X phase%u\n",fall.frontier,fall.state1_phase);
  const gh_effect_create_call *effect=&fall.death_effect_create;
  C(result&&fall.frontier==0x2cba48&&effect->complete&&effect->request.index==0x30&&effect->slot>=5&&
    m->motion.offset==word(resource->bytes+0xac4)&&m->sequence_offset==word(resource->bytes+0xac8)&&
    m->flags==2&&m->blend_frames==5);
  gh_effect_view est;C(!gh_effect_est_at_00306030(fx,0x58,0x30,&est));
  a[0x17c3]=0;
  for(unsigned i=0;i<6;i++){
   gh_effect_emitter_view v;
   C(!gh_effect_create_emitter_at(fx,effect->slot-5+i,&v)&&v.record.bytes==est.bytes+16+i*0x2f0&&
     v.model==live.model&&gh_effect_knockdown_emitter_is_bound(&v));
   v.part=live.model->parts;C(!gh_effect_knockdown_emitter_is_bound(&v));
  }
  a[0x17c3]=1;
  put(a+0x2f4,0x10701);put(a+0x16d0,0x04201082);
  put(a+0x54c,0);put(a+0x3ac,0x218);m->sequence_time=52;
  put(a+0x41c,0x42500000);put(a+0x430,0x42540000);
  expected=init->random;gh_enemy202_hit_call kick={0};
  m->original_call.flags=0;
  C(gh_enemy202_hit_0020a178(&kick,enemy,&player,rank,&pc)&&!kick.phase&&
    (word(a+0x548)>>16)==28&&!memcmp(&expected,&init->random,sizeof(expected)));
  m->original_call.flags=2;
  C(!gh_game_mt_next_0030f348(&expected,&draw));
  C(!gh_enemy202_hit_0020a178(&kick,enemy,&player,rank,&pc)&&kick.reacted&&kick.phase==5&&
    word(a+0x2f4)==0x701&&word(a+0x17ac)==28&&(word(a+0x548)>>16)==16&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  put(a+0x2f4,0xd01);put(a+0x16d0,0x04200082);
  m->sequence_time=54;put(a+0x41c,0x42580000);put(a+0x430,0x42580000);
  C(gh_actor_motion_registered_em0a_recover(&m->b));
  m->original_call.flags=0;C(!gh_actor_motion_registered_em0a_recover(&m->b));m->original_call.flags=2;
  gh_enemy202_move rise={.stage=8};
  C(!gh_game_mt_next_0030f348(&expected,&draw));
  result=gh_enemy202_move_00208be0(&rise,enemy,&player,elf,elfBytes);
  if(rise.frontier!=0x26ef60)fprintf(stderr,"MD2 mirrored get-up pc%X state%X\n",rise.frontier,word(a+0x2f4));
  C(result&&rise.frontier==0x26ef60&&word(a+0x2f4)==0x10d01&&m->original_call.flags==2&&
    m->motion.offset==word(resource->bytes+(draw&1?0xb04:0xb14))&&!memcmp(&expected,&init->random,sizeof(expected)));
  if(md2_turn){
   /* 20B630 can select 0701 on the first SEQ208 sample with
    * only four HP remaining. The bound get-up outlives the selector. */
   m->sequence_time=0;put(a+0x41c,0);put(a+0x430,0x3f800000);
   put(a+0x3ac,0x208);put(a+0x2f4,0x701);put(a+0x548,148);put(a+0x17ac,4);
   put(a+0x17b4,12);put(a+0x17cc,0);
   gh_enemy202_move invalid={.stage=8},lethal={.stage=8};
   m->original_call.candidate_offset+=4;
   C(gh_enemy202_move_00208be0(&invalid,enemy,&player,elf,elfBytes)&&invalid.frontier==0x24c0f0&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   m->original_call.candidate_offset-=4;
   C(!gh_enemy202_move_bind_impact(&lethal,&effects));
   cue.pause=1;
   result=gh_enemy202_move_00208be0(&lethal,enemy,&player,elf,elfBytes);
   if(lethal.frontier!=0x2cba48)fprintf(stderr,"MD2 lethal rise pc%X state%X phase%u\n",lethal.frontier,word(a+0x2f4),lethal.state1_phase);
   C(result&&lethal.frontier==0x2cba48&&m->motion.offset==word(resource->bytes+0xac4)&&
     m->sequence_offset==word(resource->bytes+0xac8)&&m->flags==2&&m->blend_frames==5);
   put(score,old_score);
   puts("PASS R105 mirrored MD2 turn and lethal get-up interruption");
   goto release_contact;
  }
  m->sequence_time=draw&1?65:63;
  memcpy(a+0x41c,&m->sequence_time,4);memcpy(a+0x430,&(float){m->sequence_time+1},4);
  put(a+0x16c4,2);put(a+0x16c0,0x3f800000);put(a+0x3ac,0x10);put(a+0x618,1085847480);
  put(a+0x17cc,0);put(a+0x16d0,0x04200002);
  gh_enemy202_move marker={.stage=8};
  result=gh_enemy202_move_00208be0(&marker,enemy,&player,elf,elfBytes);
  if(marker.frontier!=0x26ef60||word(a+0x2f4)!=0x1300)
    fprintf(stderr,"MD2 mirror marker pc%X state%X\n",marker.frontier,word(a+0x2f4));
  C(result&&marker.frontier==0x26ef60&&word(a+0x2f4)==0x1300&&!memcmp(&expected,&init->random,sizeof(expected)));
  put(score,old_score);
  puts("PASS R105 mirrored MD2 locomotion, attack, stun, knockdown, attached effects and get-up");
  goto release_contact;
 }
 if(md2_landing&&triangle&&!md2_heat){
  /* ABC ends with SEQ218. A new Give12 can arrive on the very
   * first sample of the get-up selected by 257AC4. */
  gh_game_init_state *init=b->entry.init;
  const uint32_t old_score=word(enemy->entry.b.save.bytes+0x1c);
  memcpy(enemy->entry.b.save.bytes+0x1c,&(uint16_t){1000},2);
  init->heat[0x10]=0;put(a+0x16d0,0x04200002);
  C(rank==2&&flags[frame]==0x218&&frame==54);
  gh_game_mt expected=init->random;uint32_t draw;
  gh_enemy202_move stale={.stage=8},rise={.stage=8};
  put(a+0x17ac,hp+11);
  C(gh_enemy202_move_00208be0(&stale,enemy,&player,elf,elfBytes)&&stale.frontier==0x24c0f0&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  put(a+0x17ac,saved_hp);
  C(!gh_game_mt_next_0030f348(&expected,&draw));
  const size_t selected=draw&1?0xb04:0xb14;
  int rc=gh_enemy202_move_00208be0(&rise,enemy,&player,elf,elfBytes);
  if(rise.frontier!=0x26ef60)fprintf(stderr,"MD2 get-up pc%X state%X\n",rise.frontier,word(a+0x2f4));
  C(rc&&rise.frontier==0x26ef60&&word(a+0x2f4)==0x10d01&&
    m->motion.offset==word(resource->bytes+selected)&&m->sequence_offset==word(resource->bytes+selected+4)&&
    !m->sequence_time&&(word(a+0x3ac)&0xffffu)==0x208&&!memcmp(&expected,&init->random,sizeof(expected)));
  gh_enemy202_hit_call hit={0};
  m->original_call.candidate_offset+=4;
  C(gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&!hit.phase&&
    !memcmp(&expected,&init->random,sizeof(expected))&&(word(a+0x548)>>16)==hp);
  m->original_call.candidate_offset-=4;
  C(!gh_game_mt_next_0030f348(&expected,&draw));
  rc=gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc);
  if(rc||!hit.reacted)fprintf(stderr,"MD2 take pc%X state%X phase%u draw%X\n",pc,word(a+0x2f4),hit.phase,draw);
  C(!rc&&hit.phase==5&&hit.reacted&&word(a+0x2f4)==0x701&&word(a+0x17ac)==hp&&
    (word(a+0x548)>>16)==hp-12&&!memcmp(&expected,&init->random,sizeof(expected)));
  gh_enemy202_move bad={.stage=8},fall={.stage=8};
  put(a+0x41c,0x3f800000);
  C(gh_enemy202_move_00208be0(&bad,enemy,&player,elf,elfBytes)&&bad.frontier==0x24c0f0&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  put(a+0x41c,0);
  C(gh_enemy202_move_00208be0(&fall,enemy,&player,elf,elfBytes)&&fall.frontier==0x2a8608&&
    fall.state1_phase==8&&m->motion.offset==word(resource->bytes+row)&&
    m->sequence_offset==word(resource->bytes+row+4)&&m->original_call.blend_frames==5&&
    m->original_call.flags==(row==0xac4?2u:0u)&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  C(gh_enemy202_move_00208be0(&fall,enemy,&player,elf,elfBytes)&&fall.frontier==0x2a8608&&
    fall.state1_phase==8&&(word(a+0x548)>>16)==hp-12&&!memcmp(&expected,&init->random,sizeof(expected)));
  put(enemy->entry.b.save.bytes+0x1c,old_score);
  puts("PASS R105 MD2 get-up interrupted by a grounded kick, one roll and one debit");
  goto release_contact;
 }
 if(md2_heat){
  const int critical=(flags[frame]&0x100u)!=0;
  const unsigned stored=power*(critical?2u:1u);
  gh_game_init_state *init=b->entry.init;
  init->heat[0x10]=1;put(pl+0x15f4,0x510);
  gh_enemy202_hit_call hit={0};
  gh_game_mt expected=init->random;
  if(md2_landing){
   m->original_call.candidate_offset+=4;
   C(gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&pc==0x20a178&&!hit.phase&&
     !memcmp(&expected,&init->random,sizeof(expected))&&(word(a+0x548)>>16)==hp);
   m->original_call.candidate_offset-=4;
   uint32_t roll;C(!gh_game_mt_next_0030f348(&expected,&roll));
  }
  const int result=gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc);
  if(result)fprintf(stderr,"MD2 Heat row%X pc%X phase%u state%X\n",row,pc,hit.phase,word(a+0x2f4));
  const unsigned expected_action = md2_landing && (flags[frame] & 4u) ? 0x10701u :
      triangle ? (critical || md2_landing ? 0x701u : 0x101u) : (critical ? 0x101u : 1u);
  C(!result&&hit.phase==5&&hit.reacted&&word(a+0x2f4)==expected_action&&
    word(a+0x17ac)==hp&&(word(a+0x548)>>16)==hp-stored*2&&word(a+0x17b4)==stored);
  if(md2_landing)C(!memcmp(&expected,&init->random,sizeof(expected)));
  else expected=init->random;
  uint32_t stun_draw=0;
  if(triangle)C(!gh_game_mt_next_0030f348(&expected,&stun_draw));
  const unsigned increment=(triangle?15u<<(stun_draw&1u):10u)*(critical?3u:1u);
  put(a+0x5b4,0);put(a+0x17cc,0);
  C(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(a+0x5b4)==increment&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  hit.phase=9;
  m->original_call.candidate_offset+=4;
  C(!gh_enemy_md2_heat_reaction(enemy,&player)&&gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&hit.phase==9);
  m->original_call.candidate_offset-=4;
  put(a+0x17ac,hp-1);C(!gh_enemy_md2_heat_reaction(enemy,&player));put(a+0x17ac,hp);
  C(gh_enemy_md2_heat_reaction(enemy,&player)&&!memcmp(&expected,&init->random,sizeof(expected)));
  uint32_t draw;
  for(unsigned i=0;i<3;i++)C(!gh_game_mt_next_0030f348(&expected,&draw));
  a[0x538]=1;init->enemies[0x538]=0;
  C(!gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&hit.phase==10&&
    hit.impact.bank==(critical?0x58:0)&&hit.impact.index==(critical?0x12:0x40)&&
    hit.impact.heat_after_critical==critical&&!memcmp(&expected,&init->random,sizeof(expected)));
  C(!gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
  if(md2_landing){
   /* The Move prologue cleared bit 1000 after 20B630. It did not
    * replace the ABC sample which owned the prior Take. */
   put(a+0x16d0,0x04200002);
   C(gh_enemy_md2_heat_reaction(enemy,&player));
   m->original_call.candidate_offset+=4;
   C(!gh_enemy_md2_heat_reaction(enemy,&player));
   m->original_call.candidate_offset-=4;
   if(frame==44){
    put(a+0x2f4,0xd01);put(a+0x3ac,0x218);put(a+0x17cc,0);
    m->sequence_time=54;put(a+0x41c,0x42580000);put(a+0x430,0x425c0000);
    stamp9_6b_sound_probe cue={.pause=1};m->b.sound=stamp9_6b_record_sound;m->b.sound_context=&cue;
    gh_enemy202_move rise={.stage=8};
    C(!gh_game_mt_next_0030f348(&expected,&draw));
    const int rc=gh_enemy202_move_00208be0(&rise,enemy,&player,elf,elfBytes);
    const size_t rise_row=draw&1?0xb04:0xb14;
    C(rc&&rise.frontier==0x26ef60&&!cue.calls&&word(a+0x2f4)==0x10d01&&
      m->motion.offset==word(resource->bytes+rise_row)&&m->sequence_offset==word(resource->bytes+rise_row+4)&&
      m->original_call.blend_frames==10&&m->original_call.release_previous&&
      !memcmp(&expected,&init->random,sizeof(expected)));
    gh_actor_motion_call recovery={0};
    C(!gh_actor_motion_call_open_parameters_002a8578(&recovery,m,&m->b,word(resource->bytes+0xb14),
      word(resource->bytes+0xb18),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&recovery));
    m->sequence_time=62;put(a+0x41c,0x42780000);put(a+0x430,0x427c0000);
    put(a+0x16c4,2);put(a+0x16c0,0x3f800000);put(a+0x3ac,0);put(a+0x618,1085847480);
    gh_enemy202_move marker={.stage=8};
    const int end=gh_enemy202_move_00208be0(&marker,enemy,&player,elf,elfBytes);
    if(marker.frontier!=0x26ef60||word(a+0x2f4)!=0x1300)
     fprintf(stderr,"MD2 rise marker pc%X flags%X state%X stage%u\n",marker.frontier,word(a+0x3ac),word(a+0x2f4),marker.substate67_stage);
    C(end&&marker.frontier==0x26ef60&&word(a+0x2f4)==0x1300&&
      !memcmp(&expected,&init->random,sizeof(expected)));
   }
  }
  if(triangle&&critical&&(row==0x930||row==0x8e4)){
   const uint32_t old_score=word(enemy->entry.b.save.bytes+0x1c);
   memcpy(enemy->entry.b.save.bytes+0x1c,&(uint16_t){1000},2);
   turn_release_probe release={0};
   m->b.effect=turn_release;m->b.context=&release;
   gh_actor_motion_call fall={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&fall,m,&m->b,word(resource->bytes+0xabc),
     word(resource->bytes+0xac0),0,5,0,1)&&!gh_actor_motion_call_step_002a8578(&fall)&&fall.complete);
   put(a+0x16d4,0x08000000);put(a+0x5f0,0);put(a+0x17cc,0);put(a+0x104,0);
   m->sequence_time=12;put(a+0x41c,0x41400000);put(a+0x430,0x41500000);put(a+0x3ac,0x20c);
   put(a+0x2f4,0x1401);put(a+0x54c,0x40a00000);
   gh_enemy202_move stale={.stage=8};
   put(a+0x17ac,hp-1);
   C(gh_enemy202_move_00208be0(&stale,enemy,&player,elf,elfBytes)&&stale.frontier==0x24c0f0&&
      !memcmp(&expected,&init->random,sizeof(expected)));
   put(a+0x17ac,hp);
   gh_enemy202_move move={.stage=8};
   C(!gh_game_mt_next_0030f348(&expected,&draw));
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes)&&move.frontier==0x26ef60&&
      m->motion.offset==word(resource->bytes+0xb2c)&&m->sequence_offset==word(resource->bytes+0xb30)&&
      m->blend_frames==3&&m->flags==2*(draw&1u)&&!memcmp(&expected,&init->random,sizeof(expected)));
   put(enemy->entry.b.save.bytes+0x1c,old_score);
  }
  if(row==0xb2c||(md2_recoil&&mirror)){
   put(a+0x104,0);put(a+0x16d4,0x08000000);put(a+0x17cc,0);
   turn_release_probe release={0};m->b.effect=turn_release;m->b.context=&release;
   stamp9_6b_sound_probe cue={.pause=1};m->b.sound=stamp9_6b_record_sound;m->b.sound_context=&cue;
   gh_enemy202_move stale={.stage=8},move={.stage=8};
   m->original_call.flags=0;
   C(gh_enemy202_move_00208be0(&stale,enemy,&player,elf,elfBytes)&&stale.frontier==0x24c0f0&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   m->original_call.flags=2;
   C(!gh_game_mt_next_0030f348(&expected,&draw));
   const int rc=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes);
   if(move.frontier!=0x2cba48)fprintf(stderr,"MD2 mirror pc%X phase%u rc%d\n",move.frontier,move.state1_phase,rc);
   C(rc&&move.frontier==0x2cba48&&cue.calls==1&&m->motion.offset==word(resource->bytes+(draw&1?0x9d0:0x9d8))&&
      m->original_call.flags==2&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
  puts("PASS R105 Heat retained power, scaled loss, stun, impact ownership and retry");
  goto release_contact;
 }
 if(md2_grab){
  C(flags[frame]==(frame<=5?0:frame==27?0x900:0x800));
  if(frame==27)memcpy(a+0x17ca,&(uint16_t){7},2);
  const gh_game_mt prior=b->entry.init->random;
  gh_enemy202_hit_call hit={0};
  a[0x1700]=(uint8_t)(frame==15);
  m->original_call.candidate_offset+=4;
  int rc=gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc);
  if(pc!=0x20a7e0)fprintf(stderr,"C5C stale %X phase%u hp%u\n",pc,hit.phase,word(a+0x548)>>16);
  C(rc&&pc==0x20a7e0&&hit.phase==3&&(word(a+0x548)>>16)==148-power);
  m->original_call.candidate_offset-=4;
  C(hit.cleared_amplification==(frame==27));
  if(frame==27){
   hit.cleared_amplification=0;
   C(gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&pc==0x20a7e0&&
     hit.phase==3&&word(a+0x17ac)==148&&!memcmp(&prior,&b->entry.init->random,sizeof(prior)));
   hit.cleared_amplification=1;
  }
  rc=gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc);
  C(!rc&&hit.phase==5&&hit.reacted&&word(a+0x2f4)==0x14b00&&
    word(a+0x17ac)==148&&(word(a+0x548)>>16)==148-power&&word(a+0x17b4)==power&&
    word(a+0x16fc)==(frame==15?0x3e860a92u:0xbe860a92u)&&a[0x1700]==1+(frame==15)&&
    !memcmp(&prior,&b->entry.init->random,sizeof(prior)));
  goto release_contact;
 }
 if(md2_kick){
  if(early_md2||late_md2||mirrored_critical)put(a+0x16c4,2);
  if(late_md2)C(flags[36]==0x900&&flags[37]==0x901&&flags[frame]==0x100);
  else C(flags[frame]==0x8900&&flags[9]==0x8800&&flags[16]==(row==0x8e4?0x8901:0x8800));
  const gh_game_mt prior=b->entry.init->random;
  gh_enemy202_hit_call hit={0};
  m->original_call.candidate_offset+=4;
  /* The stale call stops after the base Heat step. Retry from phase
   * two to avoid charging that step again. */
  C(gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&pc==0x20a4e8&&hit.phase==2&&
    !memcmp(&prior,&b->entry.init->random,sizeof(prior))&&(word(a+0x548)>>16)==hp);
  m->original_call.candidate_offset-=4;
  const int result=gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc);
  if(result)fprintf(stderr,"R105 MD2 timing %u pc%X phase%u state%X\n",power,pc,hit.phase,word(a+0x2f4));
  C(!result&&hit.phase==5&&hit.reacted&&word(a+0x2f4)==(triangle?0x701u:0x101u)&&
    word(a+0x17ac)==hp&&(word(a+0x548)>>16)==hp-2*power&&word(a+0x17b4)==2*power);
  if(late_md2||early_md2||mirrored_critical){
   gh_game_mt after=b->entry.init->random;
   uint32_t stun,noise;
   C(!gh_game_mt_next_0030f348(&after,&stun));put(a+0x5b4,0);
   if(late_md2){
    m->original_call.candidate_offset+=4;
    C(gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&pc==0x208f34&&!word(a+0x5b4));
    m->original_call.candidate_offset-=4;
   }
   C(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(a+0x5b4)==3u*(15u<<(stun&1u))&&
     !memcmp(&after,&b->entry.init->random,sizeof(after)));
   for(unsigned j=0;j<3;j++)C(!gh_game_mt_next_0030f348(&after,&noise));
   hit.phase=9;
   C(!gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&hit.phase==10&&hit.impact.bank==0x58&&
     !memcmp(&after,&b->entry.init->random,sizeof(after)));
  }
  if(triangle){
   gh_effect_view est={0};
   C(!gh_effect_est_at_00306030(enemy->entry.b.effects,0x58,2,&est)&&est.size==0x300);
   uint8_t payload[0x260]={0};
   put(payload+0x18c,0x20058);put(payload+0x110,UINT32_MAX);
   gh_effect_emitter_view dust={.actor=&actor->view,.selector=&actor->view,.model=live.model,
      .part=live.model->parts,.record={est.bytes+16,0x2f0},.payload=payload,.payload_size=sizeof(payload),.initialized=1};
   C(gh_effect_stamp19_death_part_is_bound(&dust));
   dust.part++;C(!gh_effect_stamp19_death_part_is_bound(&dust));dust.part--;
   dust.record.bytes=est.bytes;C(!gh_effect_stamp19_death_part_is_bound(&dust));dust.record.bytes+=16;
   enemy->entry.published=0;C(!gh_effect_stamp19_death_part_is_bound(&dust));enemy->entry.published=1;
   C(gh_effect_stamp19_death_part_is_bound(&dust));
  }
  gh_game_mt expected=b->entry.init->random;uint32_t draw;
  uint8_t *score=enemy->entry.b.save.bytes+0x1c;
  const uint32_t old_score=word(score);
  memcpy(score,&(uint16_t){1000},2);
  turn_release_probe release={0};
  m->b.effect=turn_release;m->b.context=&release;
  stamp9_6b_sound_probe cue={0};
  m->b.sound=stamp9_6b_record_sound;m->b.sound_context=&cue;
  put(a+0x16d4,0x08000000);put(a+0x5f0,0);put(a+0x17cc,0);put(a+0x104,0);
  if(mirrored_critical){
   gh_enemy202_move rejected={.stage=8},fall={.stage=8};
   m->original_call.flags^=2;
   C(gh_enemy202_move_00208be0(&rejected,enemy,&player,elf,elfBytes)&&rejected.frontier==0x24c0f0&&
     !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   m->original_call.flags^=2;
   for(unsigned retry=0;retry<2;retry++){
    C(gh_enemy202_move_00208be0(&fall,enemy,&player,elf,elfBytes)&&fall.frontier==0x2a8608&&
      fall.state1_phase==8&&fall.reaction_resource_offset==0xac4&&m->original_call.blend_frames==5&&
      m->original_call.flags==2&&m->motion.offset==word(resource->bytes+0xac4)&&
      m->sequence_offset==word(resource->bytes+0xac8)&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   }
   put(score,old_score);
   puts("PASS R105 mirrored critical kick selects AC4 and resumes at the effect request");
   goto release_contact;
  }
  if(triangle){
   gh_actor_motion_call fall={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&fall,m,&m->b,word(resource->bytes+0xabc),
     word(resource->bytes+0xac0),0,5,0,1)&&!gh_actor_motion_call_step_002a8578(&fall)&&fall.complete);
   m->sequence_time=12;put(a+0x41c,0x41400000);put(a+0x430,0x41500000);put(a+0x3ac,0x20c);
   put(a+0x2f4,0x1401);
   if(counter_attack){
    C((word(a+0x548)>>16)==28&&word(a+0x17ac)==52&&word(a+0x17b4)==24);
    put(a+0x17ac,51);
    gh_enemy202_move invalid={.stage=8};
    C(gh_enemy202_move_00208be0(&invalid,enemy,&player,elf,elfBytes)&&invalid.frontier==0x24c0f0&&
      !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
    put(a+0x17ac,52);
   }else{put(a+0x548,(112u<<16)|148);put(a+0x17ac,124);put(a+0x17b4,12);}
   put(a+0x54c,0x40a00000);
  }
  m->original_call.blend_frames++;
  gh_enemy202_move stale={.stage=8};
  C(gh_enemy202_move_00208be0(&stale,enemy,&player,elf,elfBytes)&&stale.frontier==0x24c0f0&&
    !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  m->original_call.blend_frames--;
  gh_enemy202_move move={.stage=8};
  C(!gh_game_mt_next_0030f348(&expected,&draw));
  if(!triangle){
   cue.pause=1;
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes)&&move.frontier==0x2cba48&&
     cue.calls==1&&m->motion.offset==word(resource->bytes+(draw&1?0x9d0:0x9d8))&&
     !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   cue.pause=0;
   uint32_t delay,short_wait;
   C(!gh_game_mt_next_0030f348(&expected,&delay)&&!gh_game_mt_next_0030f348(&expected,&short_wait));
  }
  const int response=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes);
  if(move.frontier!=0x26ef60)fprintf(stderr,"MD2 reply row%X rc%d pc%X stage%u state%X selector%u\n",
     row,response,move.frontier,move.substate67_stage,word(a+0x2f4),a[0x17b8]);
  C(response&&move.frontier==0x26ef60&&m->original_call.complete&&m->original_call.release_previous);
  if(triangle)C(m->motion.offset==word(resource->bytes+0xb2c)&&m->sequence_offset==word(resource->bytes+0xb30)&&
      m->blend_frames==3&&m->flags==2*(draw&1u)&&a[0x17c3]==(draw&1u));
  else C(cue.calls==2);
  C(!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  if(triangle){
   /* The two AT0 foes choose different kicks with the previous mirror
    * retained. Neither fixed row consumes another random draw. */
   const int reverse=stamp==5;
   const unsigned kick=reverse?0x8fc:0x8f0;
   put(a+0x2f4,reverse?0x4400:0x4500);a[0x17c3]=1;
   gh_enemy202_move attack={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=reverse?0x231ac0:0x232500};
   const int status=gh_enemy202_move_00208be0(&attack,enemy,&player,elf,elfBytes);
   if(attack.frontier!=0x26ef60)fprintf(stderr,"MD2 follow %X pc%X stage%u state%X\n",row,attack.frontier,attack.substate67_stage,word(a+0x2f4));
   C(status&&attack.frontier==0x26ef60&&attack.reaction_resource_offset==kick&&
     m->original_call.complete&&m->original_call.release_previous&&m->blend_frames==(reverse?3:10)&&
     m->flags==2&&m->motion.offset==word(resource->bytes+kick)&&m->sequence_offset==word(resource->bytes+kick+4));
   for(unsigned off=0x1870;off<=0x1884;off+=0x14)
    C(word(a+off)==(reverse?0:0x29)&&word(a+off+4)==20&&word(a+off+8)==(reverse?0x3e:0x42));
   if(!reverse)C(!check_r103_md2_strike_voice(enemy,disc,kick,1));
   C(!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  }
  put(score,old_score);
  goto release_contact;
 }
 if(leap){
  /* 20B960 tests bit 20 before trying a standing counter. SEQ100
   * doubles the debit and also vetoes the recovery draw at 20DA18. */
  gh_game_mt expected;uint32_t draw;
  const int recover=frame==19;
  const unsigned debit=frame==23?24:12;
  C(flags[frame]==(debit==24?0x920:frame==9?0x20:0x820)&&a[0x17b8]==1);
  put(a+0x16c4,2);put(a+0x17cc,0);put(a+0x1740,0);put(a+0x1734,0);
  for(unsigned seed=1;;seed++){
   C(seed<256);gh_game_mt_seed_0030f2b0(&b->entry.init->random,seed);
   expected=b->entry.init->random;
   if(debit==24)break;
   C(!gh_game_mt_next_0030f348(&expected,&draw));if((draw%6==0)==recover)break;
  }
  gh_enemy202_hit_call hit={0};
  const int rc=gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc);
  if(rc||hit.phase!=5)fprintf(stderr,"leader frame%u rc%d pc%X phase%u hp%u flags%X\n",
     frame,rc,pc,hit.phase,word(a+0x548)>>16,word(a+0x3ac));
  C(!rc&&hit.phase==5&&hit.reacted==!recover&&word(a+0x2f4)==(recover?0x901:0x701)&&
    word(a+0x17ac)==74&&word(a+0x17b4)==debit&&(word(a+0x548)>>16)==(recover?74:74-debit)&&
    !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  if(!recover){
   a[0x17b0]=14;put(a+0x17ca,9);
   C(gh_enemy_em00_unarmed_knockdown(enemy,&player));
   put(a+0x17ac,73);C(!gh_enemy_em00_unarmed_knockdown(enemy,&player));put(a+0x17ac,74);
   m->original_call.candidate_offset+=4;C(!gh_enemy_em00_unarmed_knockdown(enemy,&player));
   m->original_call.candidate_offset-=4;
  }
  if(!recover){
   /* The next Give12 arrives during 5E0. Force both outcomes of
    * selector one with a lethal debit, plus an ordinary live debit. */
   const unsigned prior=frame==23?50:2;
   const int refund=frame==9;
   gh_actor_motion_call fall={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&fall,m,&m->b,word(resource->bytes+0x5e0),
     word(resource->bytes+0x5e4),0,5,0,1)&&!gh_actor_motion_call_step_002a8578(&fall)&&fall.complete);
   m->sequence_time=2;put(a+0x41c,0x40000000);put(a+0x430,0x40400000);put(a+0x3ac,4);
   put(a+0x2f4,0x10701);put(a+0x16d0,0x24201002);put(a+0x16d4,0x08000000);
   put(a+0x548,(prior<<16)|74);put(a+0x17ac,prior+debit);put(a+0x54c,0);a[0x17ca]=0;a[0x17b0]=0;
   for(unsigned seed=1;;seed++){
    C(seed<256);gh_game_mt_seed_0030f2b0(&b->entry.init->random,seed);
    expected=b->entry.init->random;
    C(!gh_game_mt_next_0030f348(&expected,&draw));if((draw%6==0)==refund)break;
   }
   gh_enemy202_hit_call again={0};
   gh_game_mt before=b->entry.init->random;
   m->original_call.candidate_offset+=4;
   C(gh_enemy202_hit_0020a178(&again,enemy,&player,rank,&pc)&&pc==0x20a7e0&&again.phase==3&&
     !memcmp(&before,&b->entry.init->random,sizeof(before)));
   m->original_call.candidate_offset-=4;
   C(!gh_enemy202_hit_0020a178(&again,enemy,&player,rank,&pc)&&again.phase==5&&again.reacted==!refund&&
     word(a+0x17ac)==prior&&word(a+0x17b4)==12&&word(a+0x2f4)==(refund?0x901:0x10701)&&
     (word(a+0x548)>>16)==(refund?prior:prior>12?prior-12:0)&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  }
  puts("PASS R105 formation leader airborne Triangle, fall recovery and critical loss");
  goto release_contact;
 }
 if(late_md0&&!late_md0_guard){
  gh_enemy202_hit_call hit={0};
  C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&hit.reacted&&hit.phase==5&&
    word(a+0x2f4)==0x701&&word(a+0x17b4)==24&&word(a+0x17ac)==74&&(word(a+0x548)>>16)==50);
  put(a+0x16d4,0x08000000);a[0x17b0]=14;a[0x17ca]=9;
  C(gh_enemy_em00_unarmed_knockdown(enemy,&player));
  const uint32_t prior_mode=word(a+0x16c4);
  put(a+0x16d0,0x24200002);put(a+0x16c4,2);
  C(gh_enemy_em00_unarmed_knockdown(enemy,&player));
  /* The retained SEQ100 debit and issued attack own 253DE8 even
   * after the AI mode changes; pursuit does not require mode2. */
  const gh_game_mt before_recovery = b->entry.init->random;
  put(a + 0x16c4, 0);
  C(gh_enemy_em00_unarmed_knockdown(enemy, &player));
  C(word(a + 0x17ac) == 74 && word(a + 0x17b4) == 24 && (word(a + 0x548) >> 16) == 50 &&
    !memcmp(&before_recovery, &b->entry.init->random, sizeof(before_recovery)));
  put(a + 0x17ac, 73);
  C(!gh_enemy_em00_unarmed_knockdown(enemy, &player));
  put(a + 0x17ac, 74);
  put(a + 0x16c4, 2);
  m->original_call.release_previous=0;C(!gh_enemy_em00_unarmed_knockdown(enemy,&player));
  m->original_call.release_previous=1;
  const gh_actor_motion saved_attack=*m;
  const uint32_t saved_frame=word(a+0x41c),saved_flags=word(a+0x3ac);
  if(street_test&&frame==13){
   /* Keep the actual registered MD0 owner and interrupted 50C sequence
    * through the amplified CORE01 request and the next motion. */
   const unsigned prior_room=b->entry.work->room;
   const uint32_t old_cursor=word(a+0x430);
   b->entry.work->room=0x101;
   put(a+0x16d0,0x04200002);
   gh_actor_motion_call grab={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&grab,m,&m->b,word(resource->bytes+0x50c),
     word(resource->bytes+0x510),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&grab)&&grab.complete);
   m->sequence_time=20;put(a+0x41c,0x41a00000);put(a+0x430,0x41a80000);
   put(a+0x3ac,0x900);a[0x17b0]=15;a[0x17ca]=10;
   C(gh_enemy_em00_critical_post(m->b.model));
   m->original_call.candidate_offset+=4;C(!gh_enemy_em00_critical_post(m->b.model));
   m->original_call.candidate_offset-=4;
   put(a+0x17ac,73);C(!gh_enemy_em00_critical_post(m->b.model));put(a+0x17ac,74);
   C(!arena_critical_voice(enemy,disc,elf,elfBytes));
   a[0x17b0]=14;a[0x17ca]=9;
   C(gh_enemy_em00_unarmed_knockdown(enemy,&player));
   /* 21F658 selects 194 at rank five. Sample the actual opening of
    * SEQ100 and retain it through the critical cue and timer tick. */
   gh_actor_motion_call short_attack={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&short_attack,m,&m->b,word(resource->bytes+0x18c),
     word(resource->bytes+0x194),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&short_attack)&&short_attack.complete);
   int ended=0;put(a+0x430,0x41500000);
   C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
     m->sequence_time==13&&(word(a+0x3ac)&0xffff)==0x900);
   a[0x17b0]=15;a[0x17ca]=10;
   C(gh_enemy_em00_critical_post(m->b.model));
   m->original_call.candidate_offset++;C(!gh_enemy_em00_critical_post(m->b.model));m->original_call.candidate_offset--;
   a[0x17c3]=1;C(!gh_enemy_em00_critical_post(m->b.model));a[0x17c3]=0;
   C(!arena_critical_voice(enemy,disc,elf,elfBytes));
   a[0x17b0]=14;a[0x17ca]=9;
   C(gh_enemy_em00_unarmed_knockdown(enemy,&player));
   *m=saved_attack;put(a+0x41c,saved_frame);put(a+0x3ac,saved_flags);put(a+0x430,old_cursor);
   put(a+0x16d0,0x24200002);b->entry.work->room=prior_room;
  }
  gh_actor_motion_call second_attack={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&second_attack,m,&m->b,word(resource->bytes+0x150),
    word(resource->bytes+0x154),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&second_attack));
  m->sequence_time=20;put(a+0x41c,0x41a00000);put(a+0x3ac,0x180);
  C(gh_enemy_em00_unarmed_knockdown(enemy,&player));
  put(a+0x3ac,0x900);C(!gh_enemy_em00_unarmed_knockdown(enemy,&player));
  *m=saved_attack;put(a+0x41c,saved_frame);put(a+0x3ac,saved_flags);
  put(a+0x16d0,0x24200102);put(a+0x16c4,prior_mode);
  m->original_call.candidate_offset+=4;
  C(!gh_enemy_em00_unarmed_knockdown(enemy,&player));
  m->original_call.candidate_offset-=4;
  gh_actor_motion_call fall={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&fall,m,&m->b,word(resource->bytes+0x5e0),
    word(resource->bytes+0x5e4),0,5,0,1)&&!gh_actor_motion_call_step_002a8578(&fall)&&fall.complete);
  m->sequence_time=2;put(a+0x41c,0x40000000);put(a+0x430,0x40400000);put(a+0x3ac,4);
  put(a+0x2f4,0x10701);put(a+0x16d0,0x24201102);put(a+0x16d4,0x08000000);
  put(a+0x54c,0);put(a+0x16ec,0);a[0x17ca]=0;a[0x17b0]=0;
  /* Select a real stream which declines the airborne recovery so
   * that the landing and both outcomes of 20B630 are exercised. */
  gh_game_mt expected;uint32_t draw;
  for(unsigned seed=1;;seed++){
   C(seed<100);
   gh_game_mt_seed_0030f2b0(&b->entry.init->random,seed);
   expected=b->entry.init->random;
   C(!gh_game_mt_next_0030f348(&expected,&draw));
   if(!(draw%6))continue;
   C(!gh_game_mt_next_0030f348(&expected,&draw));
   int predicted=!(draw&7);
   if(street_test){
    C(!gh_game_mt_next_0030f348(&expected,&draw));
    predicted|=draw%3u==0;
   }
   if(frame==15||predicted==(frame==14))break;
  }
  expected=b->entry.init->random;
  const unsigned fall_rank=street_test&&frame==13?5:frame==15||street_test?3:rank;
  const unsigned fall_room=b->entry.work->room;
  if(street_test){b->entry.work->room=0x101;put(a+0x16d0,0x04201002);}
  if(frame==15&&!street_test){put(a+0x16d0,0x24201002);put(a+0x16c4,2);}
  gh_enemy202_hit_call again={0};
  m->original_call.candidate_offset+=4;
  C(gh_enemy202_hit_0020a178(&again,enemy,&player,fall_rank,&pc)&&pc==0x20a7e0&&again.phase==3&&
    (word(a+0x548)>>16)==38&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  m->original_call.candidate_offset-=4;
  C(!gh_game_mt_next_0030f348(&expected,&draw));
  C(!gh_enemy202_hit_0020a178(&again,enemy,&player,fall_rank,&pc)&&again.phase==5&&
    again.reacted==!!(draw%6)&&word(a+0x2f4)==(draw%6?0x10701u:0x901u)&&
    (word(a+0x548)>>16)==(draw%6?38:50)&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  C(draw%6);
  if(street_test&&frame!=15){b->entry.work->room=fall_room;put(a+0x16d0,0x24201102);}
  if(frame==15)put(a+0x16c4,prior_mode);
  if(frame==15){
   m->sequence_time=13;put(a+0x41c,0x41500000);put(a+0x430,0x41600000);put(a+0x3ac,0x20c);
   put(a+0x2f4,0x1401);put(a+0x16d0,street_test?0x04200002:0x24200102);put(a+0x16d4,0x08000000);
   put(a+0x54c,0x40a00000);put(a+0x5f0,0);put(a+0x17cc,0);
   turn_release_probe release={0};m->b.effect=turn_release;m->b.context=&release;
   gh_enemy202_move stale={.stage=8},move={.stage=8};
   put(a+0x17ac,49);
   C(gh_enemy202_move_00208be0(&stale,enemy,&player,elf,elfBytes)&&stale.frontier==0x24c0f0&&
     !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   put(a+0x17ac,50);
   C(!gh_game_mt_next_0030f348(&expected,&draw));
   const int rc=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes);
   if(move.frontier!=0x26ef60)fprintf(stderr,"MD0 flip pc%X rc%d phase%u\n",move.frontier,rc,move.state1_phase);
   C(rc&&move.frontier==0x26ef60&&m->motion.offset==word(resource->bytes+0x618)&&
     m->original_call.flags==2*(draw&1)&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   C(word(a+0x17ac)==50&&(word(a+0x548)>>16)==38&&word(a+0x17b4)==12);
   printf("PASS R%X MD0 direct landing flip retains the airborne HP debit\n",b->entry.work->room);
   b->entry.work->room=fall_room;
  }else{
   gh_actor_motion_call rise={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&rise,m,&m->b,word(resource->bytes+0x368),
     word(resource->bytes+0x36c),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&rise)&&rise.complete);
   m->sequence_time=3;put(a+0x41c,0x40400000);put(a+0x430,0x40800000);put(a+0x3ac,0x208);
   put(a+0x2f4,0x10d01);put(a+0x16d0,0x24200102);put(a+0x16d4,0x08000000);
   put(a+0x54c,0);put(a+0x17cc,0);put(a+0x16ec,0);a[0x17ca]=0;a[0x17b0]=0;
   const int recover=frame==14;
   C(!gh_game_mt_next_0030f348(&expected,&draw));
   int predicted=!(draw&7);
   if(street_test){
    b->entry.work->room=0x101;
    put(a+0x16d0,0x04200002);
    C(!gh_game_mt_next_0030f348(&expected,&draw));
    predicted|=draw%3u==0;
   }
   C(predicted==recover);
   gh_enemy202_hit_call landed={0};
   const int rc=gh_enemy202_hit_0020a178(&landed,enemy,&player,fall_rank,&pc);
   if(rc)fprintf(stderr,"MD0 rise pc%X rc%d phase%u\n",pc,rc,landed.phase);
   C(!rc&&landed.phase==5&&landed.reacted==!recover&&word(a+0x2f4)==(recover?0x1401u:0x701u)&&
     (word(a+0x548)>>16)==(recover?38:26)&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   C(gh_enemy_unarmed_rise_flip(enemy,&player)==recover);
   if(street_test){
    b->entry.work->room=fall_room;
    puts("PASS MD0 street grab, airborne contact and two rise rolls");
   }else puts("PASS MD0 reinforcement rise checks retained HP and one counter roll");
  }
  put(a+0x548,74);put(a+0x16ec,0);a[0x17ca]=0;a[0x17b0]=0;
  expected=b->entry.init->random;
  put(a+0x16c4,2);
  check_ground_retake_behavior(enemy,&player,rank,0x388,20,0,2,&expected,0);
  check_r105_ground_retake(enemy,&player,rank,0x380,16,0,0,&expected);
  const unsigned original_room=enemy->entry.b.work->room;
  enemy->entry.b.work->room=0x101;
  check_r105_ground_retake(enemy,&player,3,0x388,13,0,2,&expected);
  enemy->entry.b.work->room=original_room;
  goto release_contact;
 }
 if(placed){
  /* 271D5C follows the actual doubled 20A4CC hit, not an independent
   * hand-authored critical cue. Play with the audio fixture muted. */
  const uint32_t before=placed_finish?hp:74;
  put(a+0x548,(before<<16)|74u);
  if(!placed_finish){put(a+0x17ac,0);put(a+0x17b4,0);}
  C(flags[frame]==(row==0x144?0x940:placed_finish?0x900:0x180)&&word(a+0x2f4)==0x11500);
  gh_enemy202_hit_call hit={0};
  const int result=gh_enemy202_hit_0020a178(&hit,enemy,&player,1,&pc);
  if(result)fprintf(stderr,"placed MD0 kick pc%X phase%u state%X\n",pc,hit.phase,word(a+0x2f4));
  C(!result&&hit.reacted&&hit.phase==5&&word(a+0x2f4)==0x701&&word(a+0x17b4)==24&&
    word(a+0x17ac)==before&&(word(a+0x548)>>16)==(placed_finish?0:50));
  a[0x17b0]=15;
  if(row==0x144)b->entry.work->room=0x102;
  C(gh_enemy_em00_critical_post(m->b.model));
  put(a+0x17ac,0);C(!gh_enemy_em00_critical_post(m->b.model));
  put(a+0x17ac,25);C(!gh_enemy_em00_critical_post(m->b.model));
  put(a+0x17ac,before);
  m->original_call.candidate_offset+=4;C(!gh_enemy_em00_critical_post(m->b.model));
  m->original_call.candidate_offset-=4;
  a[0x17b0]--;C(!gh_enemy_em00_critical_post(m->b.model));a[0x17b0]++;
  C(!arena_critical_voice(enemy,disc,elf,elfBytes));
  if(row==0x144){b->entry.work->room=0x105;goto release_contact;}
  if(placed_finish){
   gh_game_mt expected=b->entry.init->random;
   a[0x17ca]=0;a[0x17b0]=0;put(a+0x16ec,0);
   if(frame==26)check_r105_ground_retake(enemy,&player,rank,0x380,14,0,2,&expected);
   else check_r105_ground_retake(enemy,&player,rank,0x388,16,0,0,&expected);
   a[0x17b0]=14;a[0x17ca]=9;
   C(gh_enemy_em00_unarmed_knockdown(enemy,&player));
  }
  goto release_contact;
 }
 if((stamp<2&&!placed_dodge)||late_md0_guard||late_guard||md4_guard||exchanged_guard){
  const int lethal=stamp==1&&frame==27;
  const int street_guard=row==0x7c4&&rank==2&&!late_guard;
  const int placed_md0_guard=rank==2&&!stamp&&row==0x39c;
  const unsigned guard_room=enemy->entry.b.work->room;
  if(street_md0_guard)enemy->entry.b.work->room=0x101;
  const uint32_t before=placed_md0_guard?50:late_md0_guard?14:md1_punch?45:street_md0_guard?(frame==2?50:26):md4_guard?14:rank==3?50:street_guard?26:late_guard?50:exchanged_guard?(triangle?171:counter==4?power:counter==5?1:259):lethal?9:stamp?33:26;
  const uint32_t timer=placed_md0_guard?0x40856bc0:street_md0_guard?0x41400000:md4_guard?(frame==2?0x4132f82cu:0x4162f82cu):rank==3?1075024728u:street_guard?1105881780u:exchanged_guard?(triangle?1096737564:1083703224):lethal?1097123948:stamp?1109076522:1096818092;
  const int side_zero=exchanged_guard&&!triangle&&frame==11;
  put(a+0x2f4,street_md0_guard||(stamp&&!late_md0_guard&&!lethal&&!side_zero&&(!md4_guard||frame==2))?0x01016900:0x00016900);
  put(a+0x548,(before<<16)|(exchanged_guard?322:74));put(a+0x16d0,late_md0_guard?0x24202402:md4_guard?0x24202502:late_guard?0x04202502:
      !stamp&&frame==18?0x04202602:0x04202402);
  if(md4_guard){put(a+0x17ac,frame==2?14:26);put(a+0x17b4,12);put(a+0x16c4,2);}
  if(exchanged_guard){put(a+0x17ac,before);put(a+0x17b4,triangle?12:3);}
  put(a+0x16d4,0x08000000);put(a+0x173c,timer);put(a+0x760,lethal?1054474568:stamp?1011735040:1024967040);
  put(a+0x104,0);
  gh_game_mt expected=b->entry.init->random;uint32_t draw;
  stamp9_6b_sound_probe sound={.pause=1};
  m->b.sound=stamp9_6b_record_sound;m->b.sound_context=&sound;
  gh_enemy202_hit_call hit={0};
  if((placed_md0_guard&&frame==3)||(late_guard&&row==0x7c4&&(frame==3||frame==4))){
   /* Both MD0 and MD1 leave the loop through 3A4 with bit 2000 set.
    * The expired timer refunds the kick before the 3BC deflection. */
   const unsigned exiting_hp=placed_md0_guard?26:52;
   gh_actor_motion_call exit_call={0},deflect={0};
   put(a+0x2f4,0x01026900);
   C(!gh_actor_motion_call_open_parameters_002a8578(&exit_call,m,&m->b,word(resource->bytes+0x3a4),
      word(resource->bytes+0x3a8),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&exit_call)&&exit_call.complete);
   put(a+0x2f4,0x01036900);put(a+0x548,(exiting_hp<<16)|74);put(a+0x173c,placed_md0_guard?0xbf0859c0:3210263168u);
   put(a+0x3ac,0);m->sequence_time=placed_md0_guard?3:2;
   put(a+0x41c,placed_md0_guard?0x40400000:0x40000000);put(a+0x430,placed_md0_guard?0x40800000:0x40400000);
   m->original_call.candidate_offset++;
   C(gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&!sound.calls&&
     !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   m->original_call.candidate_offset--;
   const int damage=gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc);
   if(damage)fprintf(stderr,"MD%u exit Take pc%X phase%u hp%u\n",!placed_md0_guard,pc,hit.phase,word(a+0x548)>>16);
   C(!damage&&hit.phase==5&&hit.reacted&&!sound.calls&&word(a+0x2f4)==0x6f00&&
     word(a+0x17ac)==exiting_hp&&word(a+0x17b4)==12&&(word(a+0x548)>>16)==exiting_hp&&
     !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   if(placed_md0_guard){
    C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&!sound.calls&&
      (word(a+0x548)>>16)==exiting_hp&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
    goto release_contact;
   }
   C(!gh_actor_motion_call_open_parameters_002a8578(&deflect,m,&m->b,word(resource->bytes+0x3bc),
      word(resource->bytes+0x3c0),0,1,0,1)&&!gh_actor_motion_call_step_002a8578(&deflect)&&deflect.complete);
   put(a+0x2f4,0x16f00);put(a+0x16d0,0x04200402);put(a+0x430,0x41200000);
   int ended=0;
   C(!gh_actor_motion_step_00157c18(m,*b->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
     !ended&&m->sequence_time==10&&(word(a+0x3ac)&0xffff)==0x10);
   if(frame==4){
    /* Keep the real 3BC call and take the rank-two 23DCC0 exit. */
    uint8_t *score=enemy->entry.b.save.bytes+0x1c;
    const uint32_t old_score=word(score);
    memcpy(score,&(uint16_t){1000},2);
    for(unsigned seed=0;;seed++){
     C(seed<128);
     gh_game_mt_seed_0030f2b0(&b->entry.init->random,seed);
     expected=b->entry.init->random;
     C(!gh_game_mt_next_0030f348(&expected,&draw));
     if(!(draw&3))continue;
     C(!gh_game_mt_next_0030f348(&expected,&draw));
     if(draw%6==0)break;
    }
    put(a+0x16dc,100);put(a+0x17c8,0);put(a+0x16c4,0);
    gh_enemy202_move decide={.stage=10,.pending_ai_pc=0x23d7d0,.substate67_stage=107};
    int rc=gh_enemy202_move_00208be0(&decide,enemy,&player,elf,elfBytes);
    if(decide.frontier!=0x26ef60)fprintf(stderr,"MD1 guard decision pc%X stage%u state%X\n",decide.frontier,decide.substate67_stage,word(a+0x2f4));
    C(rc&&decide.frontier==0x26ef60&&word(a+0x2f4)==0x01000a00&&
      !word(a+0x16dc)&&(word(a+0x17c8)>>16)==30&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
    put(a+0x16d0,0x04200002);put(a+0x618,0x41340000);put(a+0x17cc,0);
    turn_release_probe release={.pause=1};
    m->b.effect=turn_release;m->b.context=&release;
    memcpy(a+0x570,&(uint16_t){321},2);put(a+0x574,2);
    gh_enemy202_move evade={.stage=10,.pending_ai_pc=0x214de0};
    m->original_call.candidate_offset++;
    C(gh_enemy202_move_00208be0(&evade,enemy,&player,elf,elfBytes)&&evade.frontier==0x214de0&&!release.sentinel_calls);
    m->original_call.candidate_offset--;
    rc=gh_enemy202_move_00208be0(&evade,enemy,&player,elf,elfBytes);
    gh_actor_motion_call *call=&evade.substate67_motion;
    if(evade.frontier!=0x306200)fprintf(stderr,"MD1 evade bind pc%X stage%u\n",evade.frontier,evade.substate67_stage);
    C(rc&&evade.frontier==0x306200&&release.sentinel_calls==1&&!call->start_frame_bits&&call->blend_frames==3&&
      call->flags==0x40&&call->candidate_offset==word(resource->bytes+0xf0));
    call->candidate_offset++;
    C(gh_enemy202_move_00208be0(&evade,enemy,&player,elf,elfBytes)&&evade.frontier==0x214de0&&release.sentinel_calls==1);
    call->candidate_offset--;release.pause=0;
    rc=gh_enemy202_move_00208be0(&evade,enemy,&player,elf,elfBytes);
    if(evade.frontier!=0x26ef60)fprintf(stderr,"MD1 evade retry pc%X stage%u\n",evade.frontier,evade.substate67_stage);
    C(rc&&evade.frontier==0x26ef60&&word(a+0x2f4)==0x01010a00&&release.sentinel_calls==2&&
      m->sequence_time==0&&m->motion.offset==word(resource->bytes+0xec)&&
      !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
    for(unsigned step=0;step<30&&word(a+0x2f4)==0x01010a00u;step++){
     gh_enemy202_move next={.stage=10,.pending_ai_pc=0x214de0};
     rc=gh_enemy202_move_00208be0(&next,enemy,&player,elf,elfBytes);
     if(next.frontier==0x2cba48){
      C(sound.calls==1&&sound.pause&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
      sound.pause=0;
      rc=gh_enemy202_move_00208be0(&next,enemy,&player,elf,elfBytes);
      C(sound.calls==2);
     }
     if(next.frontier!=0x26ef60)fprintf(stderr,"MD1 step%u pc%X stage%u state%X\n",step,next.frontier,next.substate67_stage,word(a+0x2f4));
     C(rc&&next.frontier==0x26ef60&&release.sentinel_calls==2);
     if(word(a+0x2f4)==0x01010a00u)C(!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
    }
    C(sound.calls>=2&&word(a+0x2f4)!=0x01010a00u&&(word(a+0x3ac)&0x10));
    put(score,old_score);
    puts("PASS R105 guard to variant-one EC/F0 evade, stale sample, retry and SEQ10 choice");
    goto release_contact;
   }
   put(a+0x2f4,0x1500);put(a+0x16d0,0x04200102);
   gh_enemy202_move follow={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x21a538};
   m->original_call.release_previous=0;
   C(gh_enemy202_move_00208be0(&follow,enemy,&player,elf,elfBytes)&&follow.frontier==0x21a538&&
     !follow.substate67_stage&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   m->original_call.release_previous=1;
   const int result=gh_enemy202_move_00208be0(&follow,enemy,&player,elf,elfBytes);
   if(follow.frontier!=0x26ef60)fprintf(stderr,"MD1 exit melee pc%X stage%u mode%u\n",follow.frontier,follow.substate67_stage,word(a+0x16c4));
   C(result&&follow.frontier==0x26ef60&&m->original_call.complete&&m->original_call.release_previous);
   puts("PASS R105 MD1 exiting guard restores the kick once and reaches melee from 3BC");
   goto release_contact;
  }
  if(exchanged_guard&&triangle&&counter>1){
   /* The zero crossing and the negative sample both take 20B1E8.
    * There is no 7C sound or counter reset, even on a repeated call. */
   const uint32_t expired=counter==2?0:3184428928u;
   put(a+0x173c,expired);put(a+0x2f4,counter==2?0x01016900:0x16900);
   put(a+0x548,(147u<<16)|322u);put(a+0x17ac,159);
   C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,1,&pc)&&hit.reacted&&hit.phase==5&&
     word(a+0x2f4)==0x6f00&&word(a+0x17ac)==147&&word(a+0x17b4)==12&&
     word(a+0x548)>>16==147&&word(a+0x173c)==expired&&!sound.calls&&
     !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,1,&pc)&&!sound.calls&&
     !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   put(a+0x5b4,0);
   C(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&
     word(a+0x5b4)==(12u<<(draw&1))&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   hit.phase=9;
   for(unsigned axis=0;axis<3;axis++)C(!gh_game_mt_next_0030f348(&expected,&draw));
   C(!gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&hit.phase==10&&
     hit.impact.bank==0x58&&hit.impact.index==0x10&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   goto release_contact;
  }
  put(a+0x16e8,0);put(a+0x16ec,0);
  if(exchanged_guard||md4_guard||street_md0_guard||placed_md0_guard){
   put(a+0x173c,0x7fc00000);
   C(gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&!hit.phase&&
     (word(a+0x548)>>16)==before&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   put(a+0x173c,timer);
  }
  const int rc=gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc);
  if(pc!=0x2cba48)fprintf(stderr,"R105 hit MD%u guard rc%d pc%X phase%u flags%X hp%u owner%u\n",
   stamp,rc,pc,hit.phase,word(a+0x3ac),word(a+0x548)>>16,enemy->entry.request.object_kind);
  if(!exchanged_guard)C(!gh_game_mt_next_0030f348(&expected,&draw));
  uint32_t retained_timer=timer;
  if(rank>=3){
   C(!gh_game_mt_next_0030f348(&expected,&draw));
   if((float)(draw>>1)*0x1p-31f<=0.5f)retained_timer=0;
  }
  C(rc&&pc==0x2cba48&&sound.calls==1&&sound.program==0x7c&&!sound.bank&&
    word(a+0x2f4)==0x01006900&&word(a+0x17ac)==before&&word(a+0x17b4)==power&&
    word(a+0x548)>>16==before&&word(a+0x173c)==retained_timer&&
    !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  /* The reinforcing MD1 has pressure selector 1 (rank 3+).
   * Only the exchanged EM27 uses selector 2 in these rank-two cases. */
  if(rank==2)C(a[0x17bd]==(late_guard||late_md0_guard||placed_md0_guard||street_guard?1:2));
  const unsigned pressure=rank>=3?20u:rank==2&&a[0x17bd]==2?(triangle?20u:5u):0u;
  C(word(a+0x16e8)==pressure);
  put(a+0x17b4,power+1);
  C(gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&pc==0x274238&&sound.calls==1&&
    !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  put(a+0x17b4,power);
  m->original_call.release_previous=0;
  C(gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&pc==0x274238&&sound.calls==1);
  m->original_call.release_previous=1;sound.pause=0;
  C(!gh_game_mt_next_0030f348(&expected,&draw));
  C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&!hit.reacted&&hit.phase==5&&
    sound.calls==2&&a[0x17bf]==draw%3&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  C(word(a+0x16e8)==pressure);
  if(street_md0_guard||late_md0_guard||placed_md0_guard){
   C(word(a+0x548)>>16==before&&word(a+0x17ac)==before);
   enemy->entry.b.work->room=guard_room;
   goto release_contact;
  }
  if(md4_guard&&frame==2){
   /* The next 23B39C selection keeps the issued guard until 21F658. */
   put(a+0x2f4,0x1500);put(a+0x16d0,0x24200102);put(a+0x16d4,0x08000000);
   put(a+0x173c,0);put(a+0x600,0);m->sequence_time=25;
   put(a+0x41c,0x41c80000);put(a+0x430,0x41d00000);
   for(unsigned bad=0;bad<3;bad++){
    gh_enemy202_move stale={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x21a538};
    if(!bad)m->original_call.candidate_offset++;
    if(bad==1)put(a+0x173c,0x3f800000);
    if(bad==2)put(a+0x600,0x3f800000);
    C(gh_enemy202_move_00208be0(&stale,enemy,&player,elf,elfBytes)&&stale.frontier==0x21a538&&
      !stale.substate67_stage&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
    if(!bad)m->original_call.candidate_offset--;
    put(a+0x173c,0);put(a+0x600,0);
   }
   gh_enemy202_move attack={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x21a538};
   C(gh_enemy202_move_00208be0(&attack,enemy,&player,elf,elfBytes)&&attack.frontier==0x26ef60&&
     m->original_call.complete&&m->original_call.release_previous);
   puts("PASS R105 MD4 resumed guard releases to melee only after both timers expire");
   goto release_contact;
  }
  if(late_guard){
   /* After the defeat, another kick can replace saved HP with zero.
    * The completed fall owns the landing when the manager is busy. */
   gh_actor_motion_call down={0};put(a+0x570,0xffff);
   put(a+0x2f4,0x10701);put(a+0x16d0,0x04201102);put(a+0x16d4,0x08000000);
   put(a+0x548,74);put(a+0x17ac,0);put(a+0x17b4,12);a[0x17c3]=0;
   C(!gh_actor_motion_call_open_parameters_002a8578(&down,m,&m->b,word(resource->bytes+0x5e0),
      word(resource->bytes+0x5e4),0,5,0,1)&&!gh_actor_motion_call_step_002a8578(&down)&&down.complete);
   put(a+0x3ac,0x208);m->sequence_time=33;put(a+0x41c,0x42040000);put(a+0x430,0x42080000);
   gh_game_init_state *init=b->entry.init;init->enemies[0x53e]=6;
   gh_enemy202_move landed={.stage=8,.dispatch_pc=0x24c0f0};
   const int ended=gh_enemy202_move_00208be0(&landed,enemy,&player,elf,elfBytes);
   if(landed.frontier!=0x26ef60)fprintf(stderr,"MD1 landing wait %X phase%u state%X wait%u\n",landed.frontier,landed.state1_phase,word(a+0x2f4),init->enemies[0x53e]);
   C(ended&&landed.frontier==0x26ef60&&word(a+0x2f4)==0x102&&init->enemies[0x53e]==5&&
      !landed.pending_transform_resource&&!memcmp(&expected,&init->random,sizeof(expected)));
   check_r105_ground_retake(enemy,&player,rank,0x5e0,34,0,4,&expected);
   check_ground_retake_behavior(enemy,&player,2,0x380,17,0,2,&expected,0);
   check_ground_retake_behavior(enemy,&player,2,0x388,17,0,2,&expected,0);
   check_r105_ground_retake(enemy,&player,rank,0x380,13,0,4,&expected);
   check_r105_ground_retake(enemy,&player,rank,0x388,13,0,4,&expected);
   check_r105_ground_retake(enemy,&player,3,0x380,16,0,0,&expected);
   /* R102's unarmed MD1 retains both the 100 behavior bit and two
    * pre-lethal HP until the next Give12 reaches the sampled 380. */
   const gh_test_placement prior=gh_test_placement_save(&enemy->entry);
   enemy->entry.b.work->room=0x102;
   check_r105_ground_retake(enemy,&player,2,0x380,13,0,2,&expected);
   check_ground_retake_behavior(enemy,&player,2,0x380,13,0,8,&expected,0);
   check_ground_retake_behavior(enemy,&player,3,0x388,13,0,8,&expected,0);
   /* Rebind this registered unarmed MD1 to the issued 69C windup.
    * Use the same real Give12 with three boost ticks remaining. */
   gh_actor_motion_call kick={0};
   enemy->entry.request.entry_number=8;enemy->entry.request.appearance=0;
   memcpy(a+0x640,&(uint16_t){8},2);a[0x1650]=0;
   C(gh_test_placement_bind(&enemy->entry));
   put(a+0x2f4,0x1500);put(a+0x548,(74u<<16)|74);put(a+0x16d0,0x04200002);
   put(a+0x16d4,0x08000400);put(a+0x17ac,0);put(a+0x17b4,0);put(a+0x17cc,0);
   put(a+0x54c,0);put(a+0x173c,0);put(a+0x1740,0);put(a+0x1734,0);
   put(a+0x16e8,0);put(a+0x16ec,0);a[0x17c3]=0;put(a+0x17ca,0);
   put(pl+0x5fc,3);put(pl+0x5e8,29);init->enemies[0x53e]=0;
   C(!gh_actor_motion_call_open_parameters_002a8578(&kick,m,&m->b,word(resource->bytes+0x69c),
     word(resource->bytes+0x6a0),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&kick)&&kick.complete);
   put(a+0x2f4,0x11500);put(a+0x3ac,0x80);m->sequence_time=22;
   memcpy(a+0x41c,&m->sequence_time,4);memcpy(a+0x430,&(float){23},4);
   for(int bad=3;bad>=0;bad--){
    if(bad==1)m->original_call.candidate_offset+=4;
    if(bad==2)put(pl+0x5fc,601);
    if(bad==3)a[0x41c]^=1;
    gh_enemy202_hit_call boost={0};
    int result=gh_enemy202_hit_0020a178(&boost,enemy,&player,2,&pc);
    if(bad){
     C(result&&!boost.phase&&(word(a+0x548)>>16)==74&&!memcmp(&expected,&init->random,sizeof(expected)));
     if(bad==1)m->original_call.candidate_offset-=4;
     if(bad==2)put(pl+0x5fc,3);
     if(bad==3)a[0x41c]^=1;
     continue;
    }
    if(result)fprintf(stderr,"boosted MD1 status%d pc%X phase%u\n",result,pc,boost.phase);
    C(!result&&boost.reacted&&boost.phase==5&&word(a+0x2f4)==0x101&&
      word(a+0x17ac)==74&&word(a+0x17b4)==12&&(word(a+0x548)>>16)==56);
    boost.phase=9;a[0x538]=1;init->enemies[0x538]=0;
    result=gh_enemy202_impact_00271810(&boost,enemy,&player,&pc);
    if(result||boost.impact.index!=0x40)fprintf(stderr,"boosted MD1 impact status%d pc%X phase%u bank%u index%u manager%u flags%X\n",
      result,pc,boost.phase,boost.impact.bank,boost.impact.index,word(init->enemies+0x514),word(a+0x3ac));
    C(!result&&boost.phase==10&&
      !boost.impact.bank&&boost.impact.index==0x40);
    expected=init->random;
    C(!gh_enemy202_impact_00271810(&boost,enemy,&player,&pc)&&(word(a+0x548)>>16)==56&&
      !memcmp(&expected,&init->random,sizeof(expected)));
   }
   put(pl+0x5fc,0);
   gh_test_placement_restore(&enemy->entry,&prior);
  }
  printf("PASS R105 stamp %u %X sampled guard restores power %u, retains timer, retries 7C and resets once\n",stamp,row,power);
  goto release_contact;
 }
 if(guard){
  /* The third Square meets the sampled guard after its timer elapsed.
   * The next sample at +430 must not replace the last one at +41C. */
  put(a+0x2f4,0x01016900);put(a+0x548,(318u<<16)|322);put(a+0x16d0,0x04202402);
  put(a+0x16d4,0x08000000);put(a+0x173c,0xbf800000);put(a+0x17ac,318);put(a+0x17b4,4);
  put(a+0x16e8,0);put(a+0x16ec,0);
  if(row==0x39c&&(word(a+0x3ac)&0xffffu)==0xc0)
   C(gh_enemy_guard_issued_row(&enemy->entry,m,m->flags)==0x39c&&
     gh_enemy_guard_sampled(&enemy->entry,m,a,m->flags,1,0xc0));
  const gh_game_mt initial=b->entry.init->random;
  for(unsigned bad=0;bad<5;bad++){
   gh_enemy202_hit_call invalid={0};
   if(!bad)put(a+0x3ac,0);
   if(bad==1)m->original_call.blend_frames=10;
   if(bad==2)put(a+0x173c,0x7fc00000);
   if(bad==3)put(take.bytes+0x44,0x70064);
   if(bad==4)put(a+0x41c,0x41a00000);
   C(gh_enemy202_hit_0020a178(&invalid,enemy,&player,rank,&pc)&&!invalid.phase&&
     (word(a+0x548)>>16)==318&&word(a+0x2f4)==0x01016900&&!word(a+0x16e8)&&
     !memcmp(&initial,&b->entry.init->random,sizeof(initial)));
   put(a+0x3ac,0xc0);m->original_call.blend_frames=3;put(a+0x173c,0xbf800000);
   put(take.bytes+0x44,0x7000a);memcpy(a+0x41c,&m->sequence_time,4);
  }
  gh_enemy202_hit_call deflection={0};
  const int stopped=gh_enemy202_hit_0020a178(&deflection,enemy,&player,rank,&pc);
  if(stopped)fprintf(stderr,"R105 hit guard status%d phase%u pc%X hp%u state%X\n",
      stopped,deflection.phase,pc,word(a+0x548)>>16,word(a+0x2f4));
  C(!stopped&&deflection.phase==5&&deflection.reacted&&word(a+0x2f4)==0x6f00&&
    (word(a+0x548)>>16)==318&&word(a+0x17ac)==318&&word(a+0x17b4)==6&&
    !memcmp(&initial,&b->entry.init->random,sizeof(initial)));
  C(word(a+0x16e8)==(rank==2?5u:0u));
  deflection.phase=8;
  put(a+0x5b4,0);put(a+0x17ac,312);
  C(gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&pc==0x208f34&&!word(a+0x5b4));
  put(a+0x17ac,318);put(a+0x17b4,4);
  C(gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&pc==0x208f34&&!word(a+0x5b4));
  put(a+0x17b4,6);
  C(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(a+0x5b4)==(word(a+0x564)==0x227?8u:10u)&&
    word(a+0x5b8)==0x42b40000&&!memcmp(&initial,&b->entry.init->random,sizeof(initial)));
  deflection.phase=9;
  a[0x2f6]=1;
  C(gh_enemy202_impact_00271810(&deflection,enemy,&player,&pc)&&pc==0x271810&&deflection.phase==9);
  a[0x2f6]=0;
  gh_game_mt after=initial;
  uint32_t draw;
  for(unsigned axis=0;axis<3;axis++)C(!gh_game_mt_next_0030f348(&after,&draw));
  C(!gh_enemy202_impact_00271810(&deflection,enemy,&player,&pc)&&deflection.phase==10&&
    deflection.impact.bank==0x58&&deflection.impact.index==0x10&&
    !memcmp(&after,&b->entry.init->random,sizeof(after)));
  puts("PASS R105 EM27 counter deflects the third Give07, with retained stun and three impact draws");
  /* The authentic 23D860 guard row reaches its interrupt on sample 10.
   * Hold the decision there to vary the draws without replaying the room. */
  turn_release_probe released={0};
  m->b.effect=turn_release;m->b.context=&released;
  gh_actor_motion_call guard_call={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&guard_call,m,&m->b,
    word(resource->bytes+0x3bc),word(resource->bytes+0x3c0),0,1,mirror?2:0,1)&&
    !gh_actor_motion_call_step_002a8578(&guard_call)&&guard_call.complete);
  put(a+0x2f4,0x16f00);put(a+0x16d0,0x04200402);put(a+0x16d4,0x08000000);
  put(a+0x618,0x3fc00000);put(a+0x760,0);put(a+0x5f0,0);put(a+0x430,0x41200000);
  int ended=0;
  C(!gh_actor_motion_step_00157c18(m,*b->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
    !ended&&m->sequence_time==10&&(word(a+0x3ac)&0xffff)==0x10);
  for(unsigned bad=0;bad<5;bad++){
   gh_enemy202_move invalid={.stage=10,.pending_ai_pc=0x23d7d0,.substate67_stage=107};
   if(!bad)m->original_call.candidate_offset+=4;
   if(bad==1)put(a+0x41c,0);
   if(bad==2)m->b.borrowed_resource_handle=1;
   if(bad==3)enemy->entry.request.appearance=4;
   if(bad==4)a[0x17b9]=1;
   C(gh_enemy202_move_00208be0(&invalid,enemy,&player,elf,elfBytes)&&invalid.frontier==0x26ee40&&
     word(a+0x2f4)==0x16f00&&!memcmp(&after,&b->entry.init->random,sizeof(after)));
   m->original_call.candidate_offset=m->sequence_offset;put(a+0x41c,0x41200000);
   m->b.borrowed_resource_handle=0;enemy->entry.request.appearance=0;a[0x17b9]=2;
  }
  for(unsigned test=0;test<4;test++){
   /* The forced roll can take the rear step before the grab roll. */
   uint32_t dodge,back,attack;
   for(unsigned seed=0;;seed++){
    C(seed<1024);
    gh_game_mt_seed_0030f2b0(&b->entry.init->random,seed);
    after=b->entry.init->random;
    C(!gh_game_mt_next_0030f348(&after,&dodge));
    if(((dodge&3)==0)!=(test>=2))continue;
    if(test>=2){
     C(!gh_game_mt_next_0030f348(&after,&back));
     if(((back&3)==1)!=(test==3))continue;
     if(test==3)break;
    }
    C(!gh_game_mt_next_0030f348(&after,&attack));
    if(((attack&7)==0)==(test==1))break;
   }
   put(a+0x2f4,0x16f00);put(a+0x16dc,100);put(a+0x17c8,0);
   gh_enemy202_move decide={.stage=10,.pending_ai_pc=0x23d7d0,.substate67_stage=107};
   const int decided=gh_enemy202_move_00208be0(&decide,enemy,&player,elf,elfBytes);
   if(decide.frontier!=0x26ef60)fprintf(stderr,"R105 hit decide %u status%d pc%X stage%u state%X selector%u\n",
        test,decided,decide.frontier,decide.substate67_stage,word(a+0x2f4),a[0x17b9]);
   C(decided&&decide.frontier==0x26ef60&&word(a+0x2f4)==(test==3?0x01000a00u:test==1?0x4b00u:0x1500u)&&
     (word(a+0x17c8)>>16)==30&&!word(a+0x16dc)&&!memcmp(&after,&b->entry.init->random,sizeof(after)));
  }
  puts("PASS R105 EM27 3BC deflection to melee, grab and forced rear step");
  goto release_contact;
 }
 /* The transition must reject an incorrect bind before charging Heat,
  * drawing a reaction roll or modifying HP. */
 if(rank==2&&triangle&&counter==6){
  gh_game_init_state *init=b->entry.init;
  if(placed_dodge){
   if(late_dodge&&row==0x1ac){put(a+0x16c4,2);put(a+0x16d0,0x24200002);}
   put(a+0x548,(hp<<16)|74);put(a+0x16d4,0x08000000);
   put(a+0x444,0x3f800000);put(a+0x3a8,0x3f800000);memcpy(a+0x430,&sample_time,4);
   int ended=0;
   C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&m->sequence_time==sample_time);
  }
  uint8_t *score=enemy->entry.b.save.bytes+0x1c;
  const unsigned old_score=word(score);
  memcpy(score,&(uint16_t){1000},2);
  put(a+0x16e8,0);put(a+0x16ec,0);a[0x17bf]=0;
  uint32_t draw;
  gh_game_mt expected;
  for(unsigned seed=0;;seed++){
   C(seed<128);gh_game_mt_seed_0030f2b0(&init->random,seed);
   expected=init->random;C(!gh_game_mt_next_0030f348(&expected,&draw));
   if(placed_dodge)C(!gh_game_mt_next_0030f348(&expected,&draw));
   if(secondary_evade){
    if(!(draw&3u))continue;
    C(!gh_game_mt_next_0030f348(&expected,&draw));
    if((draw&31u)==3)break;
   }else if(!(draw&3u))break;
  }
  gh_enemy202_move dodge={.stage=10,.pending_ai_pc=0x20fa64};
  C(!gh_enemy202_hit_0020a178(&dodge.damage,enemy,&player,rank,&pc)&&
    dodge.damage.phase==5&&!dodge.damage.reacted&&word(a+0x2f4)==(secondary_evade?0xa00:0x7000)&&
    word(a+0x17ac)==hp&&(word(a+0x548)>>16)==hp&&word(a+0x17b4)==12&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  /* Move clears the turn bit before dispatching the selected response. */
  if(placed_step||row==0x98||row==0xb0)put(a+0x16d0,word(a+0x16d0)&~0x400u);
  put(a+0x16d4,0x08000000);
  if(placed_dodge){
   if(placed_swing){
    C(gh_enemy_em00_attack_counter_sample(enemy,a));
    put(a+0x3ac,flags[frame]^0x800);C(!gh_enemy_em00_attack_counter_sample(enemy,a));put(a+0x3ac,flags[frame]);
    put(a+0x430,0);C(!gh_enemy_em00_attack_counter_sample(enemy,a));memcpy(a+0x430,&(float){sample_time+1},4);
   }
   gh_enemy202_move bad=dodge;m->original_call.flags^=2;
   C(gh_enemy202_move_00208be0(&bad,enemy,&player,elf,elfBytes)&&bad.frontier==(secondary_evade?0x214de0:0x23e6b0)&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   m->original_call.flags^=2;
  }else{
   C(gh_enemy_em27_counter_sample(enemy,a));
   m->original_call.flags^=2;C(!gh_enemy_em27_counter_sample(enemy,a));m->original_call.flags^=2;
  }
  turn_release_probe release={.pause=1};
  m->b.effect=turn_release;m->b.context=&release;
  memcpy(a+0x570,&(uint16_t){321},2);put(a+0x574,2);
  int result=gh_enemy202_move_00208be0(&dodge,enemy,&player,elf,elfBytes);
  if(secondary_evade){
   gh_actor_motion_call *call=&dodge.substate67_motion;
   if(dodge.frontier!=0x306200)fprintf(stderr,"counter0A start pc%X stage%u\n",dodge.frontier,dodge.substate67_stage);
   C(result&&dodge.frontier==0x306200&&call->start_frame_bits==0x40a00000&&call->flags==0x40&&
     call->blend_frames==3&&call->motion_offset==word(resource->bytes+0xec)&&release.sentinel_calls==1&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   call->candidate_offset++;
   C(gh_enemy202_move_00208be0(&dodge,enemy,&player,elf,elfBytes)&&dodge.frontier==0x214de0&&release.sentinel_calls==1);
   call->candidate_offset--;release.pause=0;
   result=gh_enemy202_move_00208be0(&dodge,enemy,&player,elf,elfBytes);
   if(dodge.frontier!=0x26ef60)fprintf(stderr,"counter0A retry pc%X stage%u\n",dodge.frontier,dodge.substate67_stage);
   C(result&&dodge.frontier==0x26ef60&&release.sentinel_calls==2&&word(a+0x2f4)==0x10a00&&
     m->original_call.complete&&m->sequence_offset==word(resource->bytes+0xf0)&&m->sequence_time==5);
   put(score,old_score);
   goto release_contact;
  }
  if(dodge.frontier!=0x306200)fprintf(stderr,"counter70 start pc%X ai%X stage%u selector%u\n",dodge.frontier,dodge.pending_ai_pc,dodge.substate67_stage,a[0x17b8]);
  C(result&&dodge.frontier==0x306200&&dodge.reaction_resource_offset==0x3ac&&release.sentinel_calls==1&&
    !gh_game_mt_next_0030f348(&expected,&draw)&&!memcmp(&expected,&init->random,sizeof(expected)));
  dodge.substate67_motion.flags^=2;
  C(gh_enemy202_move_00208be0(&dodge,enemy,&player,elf,elfBytes)&&dodge.frontier==0x23eca4&&release.sentinel_calls==1);
  dodge.substate67_motion.flags^=2;release.pause=0;
  result=gh_enemy202_move_00208be0(&dodge,enemy,&player,elf,elfBytes);
  if(dodge.frontier!=0x26ef60)fprintf(stderr,"counter70 resumed pc%X stage%u sample%f\n",dodge.frontier,dodge.substate67_stage,m->sequence_time);
  C(result&&dodge.frontier==0x26ef60&&release.sentinel_calls==2&&word(a+0x2f4)==0x17000&&
    m->original_call.complete&&m->motion.offset==word(resource->bytes+0x3ac)&&
    m->original_call.flags==2u*a[0x17c3]&&m->sequence_time==2&&!memcmp(&expected,&init->random,sizeof(expected)));
  if(late_dodge){
   m->sequence_time=10;put(a+0x41c,0x41200000);put(a+0x430,0x41300000);put(a+0x3ac,0x10);
   put(a+0x2f4,0x1600);put(a+0x16d0,0x24200102);put(a+0x16d4,0x08000000);
   gh_enemy202_move combo={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x21fd50};
   const int rc=gh_enemy202_move_00208be0(&combo,enemy,&player,elf,elfBytes);
   if(combo.frontier!=0x26ef60)fprintf(stderr,"MD0 combo rc%d pc%X stage%u\n",rc,combo.frontier,combo.substate67_stage);
   C(rc&&combo.frontier==0x26ef60&&m->motion.offset==word(resource->bytes+0x138)&&
     m->sequence_offset==word(resource->bytes+0x13c)&&m->original_call.release_previous&&
     !memcmp(&expected,&init->random,sizeof(expected)));
  }
  put(score,old_score);
  if(placed_dodge&&row==0x19c&&!late_dodge){
   /* The R102 stride precedes the attack bind. A Take refund does
    * not replace the last sampled motion or the saved HP. */
   gh_actor_motion_call stride_call={0};
   gh_enemy_entry *e=&enemy->entry;
   e->b.work->room=0x102;e->request.entry_number=3;e->request.appearance=1;
   memcpy(a+0x640,&(uint16_t){3},2);a[0x1650]=1;a[0x17c3]=0;
   put(a+0x2f4,0x10600);put(a+0x16d0,0x04200002);put(a+0x16d4,0x08000000);
   C(!gh_actor_motion_call_open_parameters_002a8578(&stride_call,m,&m->b,
     word(resource->bytes+0xc0),word(resource->bytes+0xc4),0,10,0,1)&&
     !gh_actor_motion_call_step_002a8578(&stride_call)&&stride_call.complete);
   int end=0;
   memcpy(a+0x430,&(float){4},4);
   C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&end,&pc)&&!end);
   put(a+0x2f4,0x7000);
   C(gh_enemy_em00_attack_counter_sample(enemy,a));
   m->original_call.candidate_offset=word(resource->bytes+0xc8);
   C(!gh_enemy_em00_attack_counter_sample(enemy,a));
   m->original_call.candidate_offset=word(resource->bytes+0xc4);
   put(a+0x17ac,hp-1);C(!gh_enemy_em00_attack_counter_sample(enemy,a));put(a+0x17ac,hp);
   a[0x17c3]=1;C(!gh_enemy_em00_attack_counter_sample(enemy,a));a[0x17c3]=0;
   e->request.entry_number=0;e->request.appearance=0;
   memcpy(a+0x640,&(uint16_t){0},2);a[0x1650]=0;e->b.work->room=0x105;
  }
  puts("PASS R105 20D398 dodge from the interrupted sample and one 3AC draw on retry");
  goto release_contact;
 }
 if(rank==2){
  /* Give12 probes D7A8 before CEC4. Give07 goes straight to CEC4.
   * Choose misses so D140 consumes the last word. */
  uint32_t first,second_roll;
  for(unsigned seed=0;;seed++){
   C(seed<128);gh_game_mt_seed_0030f2b0(&b->entry.init->random,seed);
   gh_game_mt trial=b->entry.init->random;
   C(!gh_game_mt_next_0030f348(&trial,&first)&&!gh_game_mt_next_0030f348(&trial,&second_roll));
   if(recovered?((first&1u)==(unsigned)!counter):triangle?((first&3u)&&(second_roll&15u)!=3):(first&15u)!=3)break;
  }
  put(a+0x16e8,0);put(a+0x16ec,0);a[0x17bf]=0;
 }
 const gh_game_mt before=b->entry.init->random;
 if(dim){
  gh_enemy202_hit_call invalid={0};
  C(gh_enemy202_hit_0020a178(&invalid,enemy,&player,rank,&pc)&&!invalid.phase&&
    !word(a+0x16e8)&&(word(a+0x548)>>16)==hp&&!memcmp(&before,&b->entry.init->random,sizeof(before)));
  if(!triangle&&(late_combo||recoil||row==0x144)){
   put(a+0x16ec,301);
   C(gh_enemy202_hit_0020a178(&invalid,enemy,&player,rank,&pc)&&!invalid.phase&&
     !word(a+0x16e8)&&(word(a+0x548)>>16)==hp&&!memcmp(&before,&b->entry.init->random,sizeof(before)));
  }
  put(a+0x16ec,late_combo?300:recoil?1:46);
 }
 const size_t sequence=m->sequence_offset;
 if(rank==2&&recoil){
  gh_enemy202_hit_call invalid={0};
  m->original_call.flags^=2;
  C(gh_enemy202_hit_0020a178(&invalid,enemy,&player,rank,&pc)&&!invalid.phase&&
    (word(a+0x548)>>16)==hp&&!word(a+0x16e8)&&!memcmp(&before,&b->entry.init->random,sizeof(before)));
  m->original_call.flags^=2;
  if(triangle){
   put(a+0x3ac,flags[frame]^0x10u);
   C(gh_enemy202_hit_0020a178(&invalid,enemy,&player,rank,&pc)&&!invalid.phase&&
     (word(a+0x548)>>16)==hp&&!memcmp(&before,&b->entry.init->random,sizeof(before)));
   put(a+0x3ac,flags[frame]);
  }
 }
 for(unsigned bad=0;(!recoil||!triangle)&&bad<(grab||recoil?11u:counter_end?9u:8u);bad++){
  if(incoming_6b&&bad==0)m->original_call.release_previous=1;
  else if(bad==0)m->sequence_offset+=4;
  if(bad==1)enemy->entry.published=0;
  if(bad==2)put(a+0x560,indirect?0x3c3:incoming_6b?0x9c1:0x3e3);
  if(bad==3&&(waiting||turn||stunned||rising))put(a+0x3ac,0x800);
  if(bad==3&&!waiting&&!turn&&!stunned&&!rising){
   unsigned other=14;
   if(flags[other]==flags[frame])for(other=0;other<span&&flags[other]==flags[frame];other++){}
   C(other<span);
   m->sequence_time=(float)other;memcpy(a+0x41c,&m->sequence_time,4);
  }
  if(bad==4)put(take.bytes+0x4c,triangle?11:12);
  if(bad==5)put(a+0x6ec,1);
  if(bad==6){if(gave)put(a+0x5fc,0);else put(a+0x16d4,(flipping||waiting||grab_end||stunned||rising||evading||recoil)?0x08000400:0x08000000);}
  if(bad==7)put(a+0x16d0,obscured?behavior^0x1000u:waiting?0x04200002:0x04200402);
  if(recoil){
   if(bad==8)a[0x17c3]^=1;
   if(bad==9)put(a+0x17ac,saved_hp+1);
   if(bad==10)put(a+0x17b4,4);
  }else if(bad==8&&counter_end)a[0x436]=0;
  else if(bad>=8){
   const unsigned t=bad==8?20:bad==9?25:27;
   put(a+0x3ac,flags[t]);m->sequence_time=(float)t;memcpy(a+0x41c,&m->sequence_time,4);
  }
  gh_enemy202_hit_call rejected={0};
  C(gh_enemy202_hit_0020a178(&rejected,enemy,&player,rank,&pc)&&!rejected.phase&&
    word(a+0x2f4)==action&&(word(a+0x548)>>16)==hp&&word(a+0x17ac)==saved_hp+(recoil&&bad==9)&&
    word(a+0x17b4)==(recoil&&bad==10?4u:saved_power)&&!memcmp(&before,&b->entry.init->random,sizeof(before)));
  if(incoming_6b)m->original_call.release_previous=0;
  if(counter_end)a[0x436]=1;
  if(recoil){
   a[0x17c3]=(uint8_t)mirrored_recoil;
   put(a+0x17ac,saved_hp);put(a+0x17b4,saved_power);
  }
  m->sequence_offset=sequence;enemy->entry.published=1;put(a+0x560,expected_item);put(a+0x3ac,flags[frame]);
  m->sequence_time=sample_time;memcpy(a+0x41c,&m->sequence_time,4);
  put(take.bytes+0x4c,power);put(a+0x6ec,0);if(gave)put(a+0x5fc,1);
  put(a+0x16d4,status_bits);put(a+0x16d0,behavior);
 }
 gh_enemy202_hit_call hit={0};
 if(recovered&&counter){
  gh_game_mt expected=before;uint32_t draw;
  C(!gh_game_mt_next_0030f348(&expected,&draw)&&!(draw&1));
  C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&hit.phase==5&&!hit.reacted&&
    word(a+0x2f4)==0x1401&&(word(a+0x548)>>16)==hp&&word(a+0x16e8)==20&&
    gh_enemy_r105_rise_flip(enemy,&player)&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  goto release_contact;
 }
 if(triangle&&(!counter||early_stun||lethal_recoil)){
  C(gh_enemy_em27_triangle_take(enemy,a));
  const unsigned amplified=(flags[frame]&0x100u)!=0;
  const unsigned damage=power*(1+amplified),state=(amplified||stunned||rising||lethal_kick)?0x701:0x101;
  const unsigned remaining=lethal_kick?0:hp-damage;
  gh_game_mt expected=before;
  uint32_t draw;
  if(!amplified&&!stunned&&!rising&&!lethal_kick)C(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw));
  if(landed||rising||(rank==2&&!stunned&&!amplified&&!lethal_kick))C(!gh_game_mt_next_0030f348(&expected,&draw));
  stamp9_6b_sound_probe pressure_sound={.pause=1};
  if(pressure){
   put(a+0x16e8,190);m->b.sound=stamp9_6b_record_sound;m->b.sound_context=&pressure_sound;
   C(gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&pc==0x2cba48&&
     !pressure_sound.bank&&pressure_sound.program==0xf7&&pressure_sound.calls==1&&
     word(a+0x16e8)==210&&!word(a+0x16ec)&&(word(a+0x548)>>16)==remaining);
   hit.pressure_sound.program++;
   C(gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&pc==0x2cba48&&pressure_sound.calls==1);
   hit.pressure_sound.program--;pressure_sound.pause=2;
   C(gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&pc==0x2cba48&&
     pressure_sound.bank==1&&pressure_sound.program==(int16_t)(word(a+0x424)+0x14)&&
     pressure_sound.calls==3&&word(a+0x16e8)==210&&!word(a+0x16ec)&&
     !memcmp(&before,&b->entry.init->random,sizeof(before)));
   pressure_sound.pause=0;
  }
  const int result=gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc);
  if(pressure)C(pressure_sound.calls==4&&word(a+0x16ec)==150&&!hit.pressure_sound.model);
  if(result||word(a+0x2f4)!=state||memcmp(&expected,&b->entry.init->random,sizeof(expected)))
   fprintf(stderr,"R105 hit triangle result%d pc%X phase%u state%X HP%u mt%u/%u\n",result,pc,
     hit.phase,word(a+0x2f4),word(a+0x548)>>16,b->entry.init->random.index,expected.index);
  C(!result&&hit.phase==5&&word(a+0x2f4)==state&&(word(a+0x548)>>16)==remaining&&
    word(a+0x17ac)==hp&&word(a+0x17b4)==damage&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&(word(a+0x548)>>16)==remaining&&
    (rank!=2||word(a+0x16e8)==((pressure||dim)?0u:20u))&&
    !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  if(amplified){
   C(gh_enemy_em27_critical_post(m->b.model));
   put(a+0x17b4,power);
   C(!gh_enemy_em27_critical_post(m->b.model)&&gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&pc==0x208f34);
   put(a+0x17b4,damage);
   m->original_call.candidate_offset+=4;
   C(!gh_enemy_em27_critical_post(m->b.model));
   m->original_call.candidate_offset-=4;
  }
  hit.phase=8;
  put(a+0x5b4,0);
  C(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&
    word(a+0x5b4)==(stunned?0:(12u<<(draw&1))*(amplified?3u:1u))&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  hit.phase=9;
  for(unsigned axis=0;axis<3;axis++)C(!gh_game_mt_next_0030f348(&expected,&draw));
  C(!gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&hit.phase==10&&hit.impact.bank==0x58&&
    hit.impact.index==(amplified?(b->entry.init->enemies[0x538]?0:0x12):0x10)&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  if(lethal_kick){
   C(gh_enemy_r105_kick_fall(enemy));
   put(a+0x17ac,13);C(!gh_enemy_r105_kick_fall(enemy));put(a+0x17ac,hp);
   m->original_call.flags^=2;C(!gh_enemy_r105_kick_fall(enemy));m->original_call.flags^=2;
   put(a+0x16d4,0x08000000);a[0x570]=65;a[0x571]=1;put(a+0x574,2);
   turn_release_probe release={.pause=1};
   m->b.effect=turn_release;m->b.context=&release;
   gh_enemy202_move fall={.stage=8,.dispatch_pc=0x24c0f0};
   C(gh_enemy202_move_00208be0(&fall,enemy,&player,elf,elfBytes)&&fall.frontier==0x306200&&
     fall.reaction_resource_offset==(a[0x17c3]?0x5e8u:0x5e0u)&&fall.state1_phase==7&&release.sentinel_calls==1);
   release.pause=0;
   C(gh_enemy202_move_00208be0(&fall,enemy,&player,elf,elfBytes)&&fall.state1_phase==8&&
     release.sentinel_calls==2&&!(word(a+0x548)>>16)&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   put(a+0x2f4,0x10701);put(a+0x3ac,4);put(a+0x54c,0);
   put(a+0x16d0,0x04201002);put(a+0x16d4,0x08000000);
   m->sequence_time=2;memcpy(a+0x41c,&m->sequence_time,4);put(a+0x430,0x40400000);
   for(unsigned bad=0;bad<5;bad++){
    if(!bad)m->original_call.flags^=2;
    if(bad==1)put(a+0x17ac,13);
    if(bad==2)put(a+0x3ac,0x20c);
    if(bad==3)put(a+0x41c,0x41500000);
    if(bad==4)put(a+0x16d0,0x04200002);
    gh_enemy202_hit_call rejected={0};
    C(gh_enemy202_hit_0020a178(&rejected,enemy,&player,rank,&pc)&&pc==0x20a178&&!rejected.phase&&
      !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
    m->original_call.flags=m->flags;put(a+0x17ac,hp);put(a+0x3ac,4);put(a+0x16d0,0x04201002);
    memcpy(a+0x41c,&m->sequence_time,4);
   }
   gh_enemy202_hit_call follow={0};
   const int rc=gh_enemy202_hit_0020a178(&follow,enemy,&player,rank,&pc);
   if(rc)fprintf(stderr,"CARD_FALL lethal follow %d pc%X phase%u\n",rc,pc,follow.phase);
   C(!rc&&follow.phase==5&&follow.reacted&&word(a+0x2f4)==0x10701&&!(word(a+0x548)>>16)&&
     !word(a+0x17ac)&&word(a+0x17b4)==12&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   gh_enemy202_move next={.stage=8,.dispatch_pc=0x24c0f0};
   C(gh_enemy202_move_00208be0(&next,enemy,&player,elf,elfBytes)&&next.frontier==0x26ef60&&
     m->sequence_time==3&&release.sentinel_calls==2);
   if(lethal_attack||lethal_recoil){
    check_r105_ground_retake(enemy,&player,rank,lethal_recoil?0x388:0x380,
      lethal_recoil?12:16,mirror,lethal_recoil?hp:0,&expected);
    C(gh_enemy_r105_kick_fall(enemy));
   }
   if(indirect){
    check_r105_indirect_reward(enemy,&player,room,elf,elfBytes);
    goto release_contact;
   }
   /* The real producer is exercised by check_registered_mapped_drop;
     * a hand-built cursor must not claim its currency. */
   gh_enemy202_move fade = {.enemy = enemy,
                            .runtime = {.entry = &enemy->entry},
                            .stage = 8,
                            .dispatch_pc = 0x25e600,
                            .pending_ai_pc = 0x25f1f0,
                            .death_fade_phase = 16,
                            .death_item = 0x3c3};
   put(a + 0x2f4, 0x202);
   put(a + 0x16d4, 0x08000002);
   put(a + 0x560, 0x3c3);
   C(!gh_enemy202_move_has_selected_currency_drop(&fade, enemy, 0x3c3));
   C(!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   goto release_contact;
  }
  if(stunned){
   C(gh_enemy_r105_kick_fall(enemy)&&!gh_enemy_em27_critical_post(m->b.model));
   if(landed){
    a[0x17c3]^=1;C(!gh_enemy_r105_kick_fall(enemy));a[0x17c3]^=1;
    put(a+0x3ac,0x208);C(!gh_enemy_r105_kick_fall(enemy));put(a+0x3ac,0x218);
    put(a+0x16d0,0x04200082);C(gh_enemy_r105_kick_fall(enemy));
   }else if(rising){
    put(a+0x3ac,8);C(!gh_enemy_r105_kick_fall(enemy));put(a+0x3ac,0x208);
    m->original_call.flags^=2;C(!gh_enemy_r105_kick_fall(enemy));m->original_call.flags^=2;
   }else if(early_stun){
    a[0x17c3]^=1;C(!gh_enemy_r105_kick_fall(enemy));a[0x17c3]^=1;
    put(a+0x3ac,0x10);C(!gh_enemy_r105_kick_fall(enemy));put(a+0x3ac,0);
   }else{
    check_card_fall_path(disc,enemy,&player,elf,elfBytes,0,1);
    check_card_fall_path(disc,enemy,&player,elf,elfBytes,0,2);
   }
   put(a+0x17cc,0);C(!gh_enemy_r105_kick_fall(enemy));put(a+0x17cc,0x42ea0000);
   m->original_call.candidate_offset+=4;C(!gh_enemy_r105_kick_fall(enemy));m->original_call.candidate_offset-=4;
  }
  if(amplified&&row==0x138)check_card_fall_pair(disc,enemy,&player,elf,elfBytes);
  if(!amplified&&row==0x138){
   put(a+0x104,0);put(a+0x16d4,0x08000000);
   stamp9_6b_sound_probe sound={0};turn_release_probe release={0};
   m->b.effect=turn_release;m->b.context=&release;
   m->b.sound=stamp9_6b_record_sound;m->b.sound_context=&sound;
   /* Exercise 24E338 with a positive wait at the actual clip end. */
   for(unsigned seed=0;;seed++){
    C(seed<64);
    gh_game_mt_seed_0030f2b0(&b->entry.init->random,seed);
    expected=b->entry.init->random;
    for(unsigned i=0;i<3;i++)C(!gh_game_mt_next_0030f348(&expected,&draw));
    if(draw%3)break;
   }
   for(unsigned tick=0;tick<80;tick++){
    a[0x434]&=(uint8_t)~8u;
    gh_enemy202_move move={.stage=8,.damage=hit};
    const unsigned wait=word(a+0x5f4);
    int rc=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes);
    if(move.frontier!=0x26ef60)fprintf(stderr,"R105 hit end tick%u pc%X phase%u state%X wait%u\n",tick,move.frontier,move.state1_phase,word(a+0x2f4),wait);
    C(rc&&move.frontier==0x26ef60);
    if(word(a+0x2f4)!=0x10101){
     C(tick&&a[0x436]&&wait&&!a[0x2f7]&&word(a+0x5f4)==wait-1);
     break;
    }
    C(tick<79);
   }
   puts("PASS R105 EM27 24E330 consumes wait on the final frame after 2705D8");
   static const struct {unsigned row,seq,index,frame,side;} effects[]={
    {0x19c,0x1a0,0x2b,0,0},{0x144,0x148,0x2c,0,1},{0x6b8,0x6c0,0x31,1,0}};
   for(unsigned i=0;i<sizeof(effects)/sizeof(*effects);i++){
    gh_actor_motion_call attack_call={0};
    put(a+0x2f4,0x11500);a[0x17c3]=(uint8_t)effects[i].side;
    C(!gh_actor_motion_call_open_parameters_002a8578(&attack_call,m,&m->b,
      word(resource->bytes+effects[i].row),word(resource->bytes+effects[i].seq),0,10,2*effects[i].side,1)&&
      !gh_actor_motion_call_step_002a8578(&attack_call)&&attack_call.complete);
    const gh_effect_create_request req={.bank=0x58,.index=effects[i].index,.actor=&actor->view,.selector=-1};
    int ended=0;
    for(unsigned f=0;f<3;f++){
     C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
     if(effects[i].frame)C(gh_effect_registered_em27_long_source(live.model,&actor->view));
     gh_effect_create_call effect={0};
     if(f!=effects[i].frame){
      C(!gh_effect_registered_em27_long_record(live.model,&actor->view)&&
        gh_effect_create_actor_sequence_model_0014fb48(&effect,&req,word(a+0x114),live.model)==GH_EFFECT_UNSUPPORTED);
      continue;
     }
     if(effects[i].frame){
      C(gh_effect_registered_em27_long_record(live.model,&actor->view));
      /* Keep the registered slot but change the placement together with
       * its request. A mismatched stamp or stale source must fail. */
      gh_enemy_entry *entry=&enemy->entry;
      entry->b.work->room=0x102;
      C(!gh_effect_registered_em27_long_record(live.model,&actor->view));
      entry->request.entry_number=4;memcpy(a+0x640,&(uint16_t){4},2);
      C(!gh_enemy_entry_model_is_r105_em27(live.model)&&gh_enemy_entry_model_is_placed_em27(live.model));
      ++entry->resource.source.generation;
      C(!gh_effect_registered_em27_long_record(live.model,&actor->view));
      --entry->resource.source.generation;
      gh_effect_create_call street={0};
      m->original_call.candidate_offset-=4;
      C(gh_effect_create_actor_sequence_model_0014fb48(&street,&req,word(a+0x114),live.model)==GH_EFFECT_UNSUPPORTED);
      m->original_call.candidate_offset+=4;
      C(gh_effect_registered_em27_long_record(live.model,&actor->view)&&
        !gh_effect_create_actor_sequence_model_0014fb48(&street,&req,word(a+0x114),live.model)&&street.active);
      entry->request.entry_number=2;memcpy(a+0x640,&(uint16_t){2},2);entry->b.work->room=0x105;
     }
     else{
      const uint8_t *record=gh_effect_registered_em27_short_record(live.model,&actor->view);
      C(record&&record[8]==req.index);
     }
     m->original_call.candidate_offset+=4;
     C(gh_effect_create_actor_sequence_model_0014fb48(&effect,&req,word(a+0x114),live.model)==GH_EFFECT_UNSUPPORTED);
     m->original_call.candidate_offset-=4;
     C(!gh_effect_create_actor_sequence_model_0014fb48(&effect,&req,word(a+0x114),live.model)&&
       effect.active&&effect.configuration_model==live.model);
    }
    if(effects[i].frame){
     gh_enemy_entry *entry=&enemy->entry;
     entry->b.work->room=0x102;entry->request.entry_number=4;memcpy(a+0x640,&(uint16_t){4},2);
     uint8_t *score=entry->b.save.bytes+0x1c;
     const uint32_t saved_score=word(score),saved_player=word(pl+0x15f4);
     memcpy(score,&(uint16_t){3000},2);put(pl+0x15f4,0x1000);
     for(unsigned tick=0;!(word(a+0x3ac)&0x10u);tick++)
      C(tick<176&&!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
     gh_enemy202_move follow={.stage=10,.substate67_stage=166,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x21a538};
     put(a+0x5f4,0);
     m->original_call.candidate_offset-=4;
     int rejected=gh_enemy202_move_00208be0(&follow,enemy,&player,elf,elfBytes);
     if(follow.frontier!=0x21f8f8)fprintf(stderr,"EM27 late stale pc%X stage%u action%X dep%X skin%u flags%X\n",follow.frontier,follow.substate67_stage,word(a+0x2f4),word(a+0x564),a[0x1650],word(a+0x3ac));
     C(rejected&&follow.frontier==0x21f8f8);
     m->original_call.candidate_offset+=4;
     put(a+0x3ac,word(a+0x3ac)^0x20u);
     C(gh_enemy202_move_00208be0(&follow,enemy,&player,elf,elfBytes)&&follow.frontier==0x21f8f8);
     put(a+0x3ac,word(a+0x3ac)^0x20u);
     int rc=gh_enemy202_move_00208be0(&follow,enemy,&player,elf,elfBytes);
     if(follow.frontier!=0x26ef60)fprintf(stderr,"EM27 late pc%X stage%u action%X\n",follow.frontier,follow.substate67_stage,word(a+0x2f4));
     C(rc&&follow.frontier==0x26ef60&&word(a+0x2f4)==0x6c00);
     put(score,saved_score);put(pl+0x15f4,saved_player);
     entry->request.entry_number=2;memcpy(a+0x640,&(uint16_t){2},2);entry->b.work->room=0x105;
    }
   }
   puts("PASS R105 EM27 attacks issue 58:2B, 2C and 31 only at their authored frames");
  }
  if(recovery){
   put(a+0x104,0);put(a+0x5b4,201);
   stamp9_6b_sound_probe sound={.pause=1};
   turn_release_probe release={0};
   m->b.effect=turn_release;m->b.context=&release;
   m->b.sound=stamp9_6b_record_sound;m->b.sound_context=&sound;
   gh_enemy202_move move={.stage=8,.damage=hit};
   uint32_t roll,delay;
   C(!gh_game_mt_next_0030f348(&expected,&roll));
   int rc=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes);
   if(move.frontier!=0x2cba48)fprintf(stderr,"R105 hit stun open pc%X phase%u state%X\n",move.frontier,move.state1_phase,word(a+0x2f4));
   C(rc&&move.frontier==0x2cba48&&move.state1_phase==8&&sound.calls==1&&
     move.wait_resource.owner&&move.reaction_resource_offset==0x2e0+(roll&1)*8&&
     !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   move.wait_resource.generation++;
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes)&&move.frontier==0x24da80&&
     sound.calls==1&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   move.wait_resource.generation--;
   sound.pause=0;
   C(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&delay)&&
     !gh_game_mt_next_0030f348(&expected,&draw));
   rc=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes);
   if(move.frontier!=0x26ef60)fprintf(stderr,"R105 hit stun resume pc%X phase%u state%X\n",move.frontier,move.state1_phase,word(a+0x2f4));
   C(rc&&move.frontier==0x26ef60&&word(a+0x2f4)==0x10101&&sound.program==0x8c&&
     word(a+0x17cc)==0x43160000u&&word(a+0x600)==0x41600000&&word(a+0x5f4)==delay%45+59&&
     !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   gh_effect_create_call fx={0};
   C(!gh_effect_create_registered_card_stun_part4_00306900(&fx,&actor->view,live.model));
   /* This fixture has no opacity service. Reproduce the attachment
    * marker set by 268508, then run the subsequent stage-8 calls
    * with the normal pre-Move timer sweep already applied. */
   put(a+0x16d0,word(a+0x16d0)|0x80u);
   for(unsigned tick=1;tick<=165;tick++){
    a[0x434]&=(uint8_t)~8u;
    put(a+0x16d0,word(a+0x16d0)&0x77288b82u);
    if(tick<=150)memcpy(a+0x17cc,&(float){150-tick},4);
    if(tick==165)memcpy(a+0x16a0,player.alias_f0,12);
    gh_enemy202_move frame={.stage=8,.dispatch_pc=0x24c0f0,.player_aux_698_known=1};
    if(tick==15||tick==151){
     release=(turn_release_probe){.pause=1};
     memcpy(a+0x570,&(uint16_t){321},2);put(a+0x574,2);
     C(gh_enemy202_move_00208be0(&frame,enemy,&player,elf,elfBytes)&&
       frame.frontier==0x306200&&release.sentinel_calls==1);
     frame.wait_resource.generation++;
     C(gh_enemy202_move_00208be0(&frame,enemy,&player,elf,elfBytes)&&
       frame.frontier==0x2580b8&&release.sentinel_calls==1);
     frame.wait_resource.generation--;
     frame.substate67_motion.flags^=2;
     C(gh_enemy202_move_00208be0(&frame,enemy,&player,elf,elfBytes)&&
       frame.frontier==0x2580b8&&release.sentinel_calls==1);
     frame.substate67_motion.flags^=2;release.pause=0;
    }
    rc=gh_enemy202_move_00208be0(&frame,enemy,&player,elf,elfBytes);
    const size_t clip=tick<15?move.reaction_resource_offset:tick<151?0x5f0:0x98;
    if(frame.frontier!=0x26ef60)fprintf(stderr,"R105 stun tick%u pc%X phase%u state%X status%d\n",
      tick,frame.frontier,frame.state1_phase,word(a+0x2f4),rc);
    C(rc&&frame.frontier==0x26ef60&&m->original_call.complete&&m->original_call.release_previous&&
      m->motion.offset==word(resource->bytes+clip)&&m->sequence_offset==word(resource->bytes+clip+4)&&
      m->blend_frames==(tick<15?2:tick<151?3:10));
    C(word(a+0x2f4)==(tick<14?0x10101u:tick==14?0xf01u:tick<150?0x10f01u:tick==150?0x80f01u:tick<165?0x90f01u:0u));
    if(tick==15||tick==151)C(release.sentinel_calls==2);
    if(tick<165)C(!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   }
   puts("PASS R105 EM27 front stun, release retries, 5F0 loop and 98 recovery through idle");
  }
  puts("PASS R105 EM27 attack recovery interrupted by published skill 29 Give12, HP, stun and impact");
  goto release_contact;
 }
 if(counter){
  /* CD00 misses, D140 rolls threshold 4, D30C selects counter variant 1. */
  gh_game_mt expected;
  uint32_t probe,threshold,retry,delay,reset;
  C((second||triangle)&&a[0x17c1]);
  a[0x17bf]=3;
  for(unsigned seed=0;;seed++){
   C(seed<1024);
   gh_game_mt_seed_0030f2b0(&b->entry.init->random,seed);
   expected=b->entry.init->random;
   C(!gh_game_mt_next_0030f348(&expected,&probe)&&
     !gh_game_mt_next_0030f348(&expected,&threshold)&&!gh_game_mt_next_0030f348(&expected,&retry));
   if((probe&31)!=3&&(threshold&3)==1&&!(retry&3))break;
  }
  C(!gh_enemy_counter_delay_00274238(GH_COUNTER_TIMER_EM27,1,&expected,&delay,&pc));
  stamp9_6b_sound_probe sound={.pause=1};
  m->b.sound=stamp9_6b_record_sound;m->b.sound_context=&sound;
  if(mirrored_recoil&&counter==4){
   /* The selected counter must still be backed by the same mirror bit. */
   a[0x17c3]=0;
   C(gh_enemy202_hit_0020a178(&hit,enemy,&player,1,&pc)&&pc==0x274238&&!sound.calls);
   goto release_contact;
  }
  const int paused=gh_enemy202_hit_0020a178(&hit,enemy,&player,1,&pc);
  if(pc!=0x2cba48)fprintf(stderr,"R105 hit counter status%d pc%X phase%u count%u state%X rng%u expected%u\n",
    paused,pc,hit.phase,a[0x17bf],word(a+0x2f4),b->entry.init->random.index,expected.index);
  C(paused&&pc==0x2cba48&&hit.phase==18&&a[0x17bf]==4&&word(a+0x2f4)==0x1006900&&
    (word(a+0x548)>>16)==hp&&word(a+0x17b4)==power&&word(a+0x173c)==delay&&
    sound.calls==1&&!sound.bank&&sound.program==0x7c&&
    !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  sound.pause=0;
  C(!gh_game_mt_next_0030f348(&expected,&reset));
  C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,1,&pc)&&hit.phase==5&&!hit.reacted&&
    word(a+0x17c4)==UINT32_MAX&&!(word(a+0x17c8)&0xffff)&&a[0x17bf]==reset%3&&
    sound.calls==2&&(word(a+0x548)>>16)==hp&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  put(a+0x16d4,0x08000000);
  a[0x17c3]=(uint8_t)(counter>=2);
  turn_release_probe release={0};
  m->b.effect=turn_release;m->b.context=&release;
  for(unsigned bad=0;bad<3;bad++){
   gh_enemy202_move reject={.stage=10,.pending_ai_pc=0x23afd8};
   if(!bad)enemy->entry.request.appearance=4;
   if(bad==1)a[0x2f7]=2;
   if(bad==2)put(a+0x6ec,1);
   C(gh_enemy202_move_00208be0(&reject,enemy,&player,elf,elfBytes)&&
     reject.frontier==0x23afd8&&!reject.substate67_motion.active&&
     !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
   enemy->entry.request.appearance=0;a[0x2f7]=1;put(a+0x6ec,0);
  }
  /* Exercise the zero-impulse recovery and the variant-one counter.
   * 23AFD8 receives a fresh 6900 and does not read the old Take. */
  const int from_recovery=recoil&&counter==2;
  if(from_recovery)a[0x2f7]=0;
  for(unsigned step=0;step<4;step++){
   if(step==2)a[0x2f6]=2;
   gh_enemy202_move frame={.stage=10,.pending_ai_pc=0x23afd8};
   const int status=gh_enemy202_move_00208be0(&frame,enemy,&player,elf,elfBytes);
   const size_t clip=step<2?0x39c:0x3a4;
   if(step<2)C(from_recovery?!word(a+0x604):(word(a+0x604)&0x80000000u));
   if(!step)C(!gh_game_mt_next_0030f348(&expected,&probe)&&!gh_game_mt_next_0030f348(&expected,&retry));
   if(frame.frontier!=0x26ef60)fprintf(stderr,"R105 hit step%u pc%X stage%u state%X status%d\n",
     step,frame.frontier,frame.substate67_stage,word(a+0x2f4),status);
   C(status&&frame.frontier==0x26ef60&&a[0x2f6]==(step<2?1:3)&&
     m->motion.offset==word(resource->bytes+clip)&&m->sequence_offset==word(resource->bytes+clip+4)&&
     m->original_call.blend_frames==(step<2?3:10)&&m->original_call.release_previous&&
     m->original_call.flags==(counter>=2?2:0)&&
     !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  }
  puts("PASS R105 EM27 restores HP, waits on 7C and advances both counter motions");
  goto release_contact;
 }
 const int result=gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc);
 if(result)fprintf(stderr,"R105 hit result=%d pc%08X phase%u state%X hp%u old%u damage%u\n",
   result,pc,hit.phase,word(a+0x2f4),word(a+0x548)>>16,word(a+0x17ac),word(a+0x17b4));
 const int critical=(flags[frame]&0x100u)!=0;
 const unsigned actual=power*(critical?2:1);
 const int strong=stun_punch||critical;
 const unsigned lost=finish_attack?hp:actual;
 const int dead=lethal_stun||finish_attack;
 C(!result&&hit.phase==5&&word(a+0x2f4)==(dead?2u:strong?0x101u:1u)&&(word(a+0x548)>>16)==hp-lost&&
   word(a+0x17ac)==hp&&word(a+0x17b4)==actual);
 C(word(a+0x560)==expected_item&&gh_enemy_entry_has_exchange_item(&enemy->entry));
 const gh_game_mt after=b->entry.init->random;
 if(rank==2){
  /* 20CD60 and 20D210 both exit before drawing on SEQ100. */
  gh_game_mt miss=before;uint32_t draw;
  if(!strong&&!dead)C(!gh_game_mt_next_0030f348(&miss,&draw)&&!gh_game_mt_next_0030f348(&miss,&draw));
  C(word(a+0x16e8)==(dim?0u:5u)&&!memcmp(&miss,&after,sizeof(miss)));
  if(dim)C(word(a+0x16ec)==(late_combo?300u:recoil?1u:46u));
 }
 C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&(word(a+0x548)>>16)==hp-lost&&
   !memcmp(&after,&b->entry.init->random,sizeof(after)));
 /* 208F34 and 271810 still read the old motion after state 1 wins. */
 hit.phase=8;
 put(a+0x5b4,0);put(a+0x17ac,321);
 C(gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&pc==0x208f34&&!word(a+0x5b4));
 put(a+0x17ac,hp);put(a+0x17b4,power==3?4:3);
 C(gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&pc==0x208f34&&!word(a+0x5b4));
 put(a+0x17b4,actual);
 C(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(a+0x5b4)==(stun_punch?0u:critical?24u:8u)&&(stun_punch||word(a+0x5b8)==0x42b40000));
 hit.phase=9;
 m->sequence_offset+=4;
 C(gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&pc==(critical?0x271cf8:0x271810)&&hit.phase==9);
 m->sequence_offset=sequence;
 const int impact=gh_enemy202_impact_00271810(&hit,enemy,&player,&pc);
 if(impact)fprintf(stderr,"R105 hit impact=%d pc%08X phase%u\n",impact,pc,hit.phase);
 gh_game_mt expected=after;
 uint32_t noise;
 for(unsigned axis=0;axis<3;axis++)C(!gh_game_mt_next_0030f348(&expected,&noise));
 C(!impact&&hit.phase==10&&hit.impact.bank==0x58&&
   hit.impact.index==(critical?(b->entry.init->enemies[0x538]?0:0x12):0x10)&&
   !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
 printf("PASS R105 exchanged EM27 row %X sample %u, Give07 power %u, repeat, retained stun and impact\n",row,frame,power);
 const int square_stun=rank==2&&mirror&&row==0x138&&power==4;
 if(square_stun){put(a+0x5b4,201);memcpy(a+0x568,&(uint16_t){1},2);}
 if(critical||square_stun)put(a+0x104,0);
 if(!short_give)put(a+0x16d4,0x08000000);
 stamp9_6b_sound_probe sound={.pause=1};
 turn_release_probe release={0};
 m->b.effect=turn_release;m->b.context=&release;
 m->b.sound=stamp9_6b_record_sound;m->b.sound_context=&sound;
 if(dead){
  gh_enemy202_move death={.stage=8,.damage=hit};
  uint32_t draw;
  C(!gh_game_mt_next_0030f348(&expected,&draw));
  const unsigned clip=(draw&1u)?0x340:0x338;
  int rc=gh_enemy202_move_00208be0(&death,enemy,&player,elf,elfBytes);
  if(death.frontier!=0x2cba48)fprintf(stderr,"R105 death status%d pc%X phase%u state%X\n",rc,death.frontier,death.death_phase,word(a+0x2f4));
  C(rc&&death.frontier==0x2cba48&&death.death_phase==4&&sound.calls==1&&
    word(a+0x2f4)==2&&m->motion.offset==word(resource->bytes+clip)&&
    m->sequence_offset==word(resource->bytes+clip+4)&&m->original_call.blend_frames==5&&
    !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  C(gh_enemy202_move_00208be0(&death,enemy,&player,elf,elfBytes)&&death.frontier==0x2cba48&&
    sound.calls==2&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  sound.pause=0;
  rc=gh_enemy202_move_00208be0(&death,enemy,&player,elf,elfBytes);
  if(death.frontier!=0x26ef60)fprintf(stderr,"R105 resume status%d pc%X phase%u state%X\n",rc,death.frontier,death.death_phase,word(a+0x2f4));
  C(rc&&death.frontier==0x26ef60&&word(a+0x2f4)==0x10002&&sound.calls==3&&
    !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  int ended=0;
  m->original_call.flags^=2;
  C(gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&pc==0x157c18);
  m->original_call.flags^=2;
  C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
  const gh_effect_create_bindings fx={.work=b->entry.work,.random=&b->entry.init->random,.atan_coeff=b->atan_coeff};
  C(!verify_registered_ground_retirement(disc,bundle,enemy,&player,&fx,elf,elfBytes));
  puts("PASS R105 lethal punch, one death selection across voice retries and bound death sample");
  goto release_contact;
 }
 for(unsigned bad=0;bad<3;bad++){
  gh_enemy202_move invalid={.stage=8,.damage=hit};
  if(!bad)m->sequence_offset+=4;
  if(bad==1)put(a+0x17ac,321);
  if(bad==2)enemy->entry.published=0;
  const int rejected=gh_enemy202_move_00208be0(&invalid,enemy,&player,elf,elfBytes);
  /* An unpublished owner is rejected before dispatch. */
  C((bad==2?(rejected==GH_ACTOR_MOTION_ARGUMENT&&!invalid.frontier):
     (rejected==GH_ACTOR_MOTION_UNSUPPORTED&&invalid.frontier==0x24c0f0))&&
    !invalid.state1_phase&&!sound.calls&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  m->sequence_offset=sequence;put(a+0x17ac,hp);enemy->entry.published=1;
 }
 /* Keep the live Give on 6B8 until 2090C4 clears it in the real timer pass. */
 gh_enemy202_move move={.stage=short_give?3:8,.damage=hit};
 uint32_t roll;C(!gh_game_mt_next_0030f348(&expected,&roll));
 if(tail){
  put(a+0x104,0);memcpy(player.alias_f0,(float[]){1000,0,999,1},16);
  int rc=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes);
  if(move.frontier!=0x2cba48)fprintf(stderr,"R105 rear status%d pc%X phase%u state%X\n",rc,move.frontier,move.state1_phase,word(a+0x2f4));
  C(rc&&move.frontier==0x2cba48&&move.state1_phase==32&&sound.calls==1&&
    word(a+0x2f4)==0x20001&&m->motion.offset==word(resource->bytes+0x540)&&
    m->sequence_offset==word(resource->bytes+0x544)&&m->original_call.flags==0x40&&
    m->original_call.start_frame_bits==((roll&3)?0x41200000u:0)&&
    m->original_call.blend_frames==2&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  m->original_call.release_previous=0;
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes)&&sound.calls==1&&
    !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  m->original_call.release_previous=1;
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes)&&move.frontier==0x2cba48&&
    sound.calls==2&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  sound.pause=0;
  C(!gh_game_mt_next_0030f348(&expected,&roll)&&!gh_game_mt_next_0030f348(&expected,&roll));
  rc=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes);
  if(move.frontier!=0x26ef60)fprintf(stderr,"R105 rear resume %d pc%X phase%u state%X\n",rc,move.frontier,move.state1_phase,word(a+0x2f4));
  C(rc&&move.frontier==0x26ef60&&word(a+0x2f4)==0x30001&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  puts("PASS R105 EM27 rear Square after 138, 540/544 start draw and retained voice");
  goto release_contact;
 }
 const int moved=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes);
 if(short_give)C(word(a+0x16d0)==0x04200002&&word(a+0x16d4)==0x08000000);
 if(!moved||move.frontier!=0x2cba48)fprintf(stderr,"R105 hit move=%d pc%08X state%X phase%u row%X sound%u call%u\n",
   moved,move.frontier,word(a+0x2f4),move.state1_phase,move.reaction_resource_offset,
   sound.calls,move.substate67_motion.complete);
 C(moved&&move.frontier==0x2cba48&&move.state1_phase==8&&sound.calls==1&&
   move.reaction_resource_offset==(strong?0x2e0+(roll&1)*8:((roll&1)?0x2d0:0x2d8))&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
 C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes)&&move.frontier==0x2cba48&&sound.calls==2&&
   !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
 sound.pause=0;
 const int resumed=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes);
 if(strong){
  uint32_t delay,short_wait;
  C(!gh_game_mt_next_0030f348(&expected,&delay)&&!gh_game_mt_next_0030f348(&expected,&short_wait));
  if(move.frontier!=0x26ef60)fprintf(stderr,"R105 hit strong move pc%X phase%u state%X\n",move.frontier,move.state1_phase,word(a+0x2f4));
  C(resumed&&move.frontier==0x26ef60&&word(a+0x2f4)==0x10101&&word(a+0x430)==0x3f800000&&
    m->original_call.blend_frames==2&&m->original_call.release_previous&&
    !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  if(stun_punch)C(!(word(a+0x568)&0xffff)&&word(a+0x17cc)==0x42ea0000);
  puts("PASS R105 EM27 strong front clip resumes the voice once");
  goto release_contact;
 }
 /* With no opacity service the fixture stops after the sampled frame. */
 C(resumed&&move.frontier==0x26ef60&&move.state1_phase==18&&
   word(a+0x2f4)==0x10001&&word(a+0x430)==0x3f800000);
 if(square_stun){
  uint32_t draw;
  C(!gh_game_mt_next_0030f348(&expected,&draw)&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  C(word(a+0x17cc)==0x43160000&&word(a+0x600)==0x40800000&&m->original_call.flags==2);
  gh_effect_create_call fx={0};
  put(a+0x17ac,hp+1);
  C(gh_effect_create_registered_card_stun_part4_00306900(&fx,&actor->view,live.model)==GH_EFFECT_UNSUPPORTED);
  put(a+0x17ac,hp);
  C(!gh_effect_create_registered_card_stun_part4_00306900(&fx,&actor->view,live.model));
  put(a+0x16d0,word(a+0x16d0)|0x80u);
  for(unsigned tick=1;tick<=6;tick++){
   a[0x434]&=(uint8_t)~8u;
   put(a+0x16d0,word(a+0x16d0)&0x77288b82u);
   memcpy(a+0x17cc,&(float){150-tick},4);
   gh_enemy202_move next={.stage=8,.dispatch_pc=0x24c0f0,.player_aux_698_known=1};
   if(tick==5){
    gh_enemy202_move invalid=next;
    m->original_call.flags^=2;
    C(gh_enemy202_move_00208be0(&invalid,enemy,&player,elf,elfBytes)&&
      word(a+0x2f4)==0xf01&&!invalid.substate67_motion.active);
    m->original_call.flags^=2;
   }
   const int rc=gh_enemy202_move_00208be0(&next,enemy,&player,elf,elfBytes);
   if(next.frontier!=0x26ef60)fprintf(stderr,"Square stun tick%u pc%X state%X\n",tick,next.frontier,word(a+0x2f4));
   C(rc&&next.frontier==0x26ef60&&word(a+0x2f4)==(tick<4?0x10001u:tick==4?0xf01u:0x10f01u)&&
     !memcmp(&expected,&b->entry.init->random,sizeof(expected))&&m->original_call.flags==2);
  }
  C(m->motion.offset==word(resource->bytes+0x5f0)&&m->blend_frames==3&&(word(a+0x568)&0xffff)==1);
  puts("PASS R105 EM27 mirrored Square stun through 24CD88 countdown and 5F0");
 }
 /* Mode 6 shares the C0/C8 pair with mode 8, then returns home. */
 put(a+0x2f4,0x1300);put(a+0x16c4,6);put(a+0x16d0,0x04200000);put(a+0x16d4,0x08000000);
 put(a+0x16c0,0x42b40000);put(a+0x6ec,0);a[0x17c3]=0;
 C(gh_enemy_entry_model_is_r105_em27(live.model));
 const float destination[4]={1000,0,1010,1};
 memcpy(a+0x16a0,destination,16);memcpy(a+0x16b0,destination,16);put(a+0x104,0);
 for(unsigned bad=0;bad<3;bad++){
  gh_enemy202_move rejected={.stage=8,.pending_ai_pc=0x218c48};
  if(!bad)put(a+0x6ec,1);
  if(bad==1)a[0x2f6]=1;
  if(bad==2)enemy->entry.request.appearance=4;
  C(gh_enemy202_move_00208be0(&rejected,enemy,&player,elf,elfBytes)&&
    rejected.frontier==0x218c48&&!rejected.substate67_motion.active&&
    !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  put(a+0x6ec,0);a[0x2f6]=0;enemy->entry.request.appearance=0;
 }
 gh_enemy202_move home={.stage=8,.pending_ai_pc=0x218c48};
 int walked=gh_enemy202_move_00208be0(&home,enemy,&player,elf,elfBytes);
 const gh_actor_motion_call *walk=&home.substate67_motion;
 C(walked&&home.frontier==0x26ef60&&walk->complete&&walk->release_previous&&
   walk->motion_offset==word(resource->bytes+0xc0)&&
   walk->candidate_offset==word(resource->bytes+0xc8)&&walk->blend_frames==10&&
   !walk->flags&&word(a+0x2f4)==0x11300);
 put(a+0x2f4,0x300);put(a+0x16c0,0);put(a+0x16ec,0);
 const float far_player[4]={1000,0,1032,1};
 memcpy(player.alias_f0,far_player,16);put(a+0x618,0x44800000);put(a+0x104,0);
 gh_enemy202_move idle={.stage=8,.pending_ai_pc=0x2112f0};
 int waited=gh_enemy202_move_00208be0(&idle,enemy,&player,elf,elfBytes);
 C(waited&&idle.frontier==0x26ef60&&idle.substate67_motion.complete&&idle.substate67_motion.motion_offset==word(resource->bytes+0x98)&&
   idle.substate67_motion.candidate_offset==word(resource->bytes+0x9c)&&word(a+0x2f4)==0x10300);
 puts("PASS R105 MD0 frontal sample, release retry, mode 6 C0/C8 return and 98/9C idle");
release_contact:
 enemy->hitareas.units[0]=saved;
 for(unsigned i=0;i<(triangle?5u:1u);i++)
  C(!gh_hitarea_shapes_abort_object(&give[i],&pc)&&!gh_hitarea_object_release_empty_001fe278(&give[i],&pc));
 if(!take_released)C(!gh_hitarea_shapes_abort_object(&take,&pc)&&!gh_hitarea_object_release_empty_001fe278(&take,&pc));
 free(pl);
 C(!gh_enemy_ems_release_native(&owner,&pc));
}
