#include "game_actor_sequence.h"

/* 144, 19C and 6B0 release one SEQ effect before the actor slot at +570. */
typedef struct {landing_release_probe *sentinel;unsigned trails;} partner_release_probe;
static gh_actor_motion_status partner_release(void *opaque,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *pc)
{
 partner_release_probe *probe=opaque;
 if(kind)return landing_release(probe->sentinel,actor,kind,mode,pc);
 C(actor==probe->sentinel->actor&&mode==2&&!probe->trails);
 ++probe->trails;*pc=0;return GH_ACTOR_MOTION_OK;
}

/* 26EC60 overwrites the selected partner's state, retaining its current
 * motion until 2311A8. Bind each predecessor on the real factory model. */
static void r101_linked_partner_row(const uint8_t *elf,size_t elf_bytes,gh_enemy_actor *enemy,
 const gh_title_player_view *player,const gh_motion_ik_globals *ik,unsigned row,unsigned delta)
{
 gh_enemy_entry *e=&enemy->entry;
 gh_actor_model *model=&e->initialize.model.model;uint8_t *p=model->root.bytes;
 gh_actor_motion *m=&enemy->motion.motion;const uint8_t *r=e->resource.bytes;
 const unsigned swing=row==0x474||row==0x4a4,combo=row==0x4cc||row==0x4e0;
 const unsigned melee=row>=0x69c&&row<=0x6f4;
 const unsigned md1=swing||combo||row==0x4b8||melee,attack=row<0x300||row==0x50c||melee;
 C(gh_enemy_entry_model_has_registered_resource(model)&&e->initialize.model.occurrence==md1&&
   read_word(r+0x3e4)==0x206840&&read_word(r+0x3e8)==0x2092c0&&
   read_word(r+0x4b8)==0x232240&&read_word(r+0x4bc)==0x233880&&
   read_word(r+0x474)==0x228400&&read_word(r+0x478)==0x22b140&&
   read_word(r+0x4a4)==0x230140&&read_word(r+0x4a8)==0x232040&&
   read_word(r+0x4cc)==0x2346c0&&read_word(r+0x4d0)==0x235dc0&&
   read_word(r+0x4e0)==2318272&&read_word(r+0x4e4)==2326720&&
   read_word(r+0x1c0)==1757760&&read_word(r+0x1c4)==1764032);
 const gh_game_mt before=e->b.init->random;
 landing_release_probe release={.actor=&model->root,.reject=1};
 partner_release_probe effects={.sentinel=&release};
 death_voice_probe voice={.model=model,.actor=&e->object.view,.reject=1};
 *m=(gh_actor_motion){.bound=1,.complete=1,.b={.model=model,.work=e->b.work,
  .resource=r,.resource_bytes=e->resource.file_extent,.ik_globals=ik,
  .effect=partner_release,.context=&effects,.sound=death_voice,.sound_context=&voice}};
 model->motion_owner=m;word_at(p+0x2f4,swing?0x4700:row==0x4cc?0x41600:combo?0x61600:attack?0x11500:md1?0x600:0x6c00);p[0x17c3]=0;
 enemy->b.canonical_rate=NULL;word_at(p+0x570,0xffff);
 word_at(p+0x548,0x004a004a);word_at(p+0x54c,0);word_at(p+0x5a8,0x3f800000);
 word_at(p+0x16d0,0x04200002);word_at(p+0x16d4,0x08000000);
 gh_actor_motion_call old={0};
 C(!gh_actor_motion_call_open_parameters_002a8578(&old,m,&m->b,read_word(r+row),
   read_word(r+row+delta),0,swing?3:combo?2:10,0,1)&&!gh_actor_motion_call_step_002a8578(&old));
 if(swing){
  /* The interrupted sweep retained 38.499985 at +41C and 39 at +430.
   * Exercise the other 233738 choice during its active 900 interval. */
  uint32_t pc=0;
  word_at(p+0x2f4,0x14700);word_at(p+0x16d0,0x04200202);
  word_at(p+0x430,row==0x474?0x4219fffc:0x41880000);
  C(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    read_word(p+0x41c)==read_word(p+0x430)&&(read_word(p+0x3ac)&0xffff)==(row==0x474?0:0x900));
  word_at(p+0x430,row==0x474?0x421c0000:0x41900000);
 }
 if(row==0x6dc&&delta==8){
  /* The new R101 group interrupts the rank-five SEQ mid-swing. */
  uint32_t pc=0;
  death_voice_probe swing_voice={.model=model,.actor=&model->root,.program=6};
  m->b.sound_context=&swing_voice;
  word_at(p+0x444,0x3f800000);word_at(p+0x3a8,0x3f800000);
  word_at(p+0x430,0x4127fffc);
  C(!gh_actor_motion_sequence_002c7fd0(m,1.5f,GH_STATIC_BINARY32_REFERENCE,&pc));
  C(swing_voice.attempts==1&&swing_voice.accepted==1);
  C(read_word(p+0x41c)==0x4127fffc&&(read_word(p+0x3ac)&0xffff)==0x800);
  m->b.sound_context=&voice;
  word_at(p+0x430,0x413ffffc);
 }
 if(row==0x4cc){
  /* The partner was in 1600 phase 5 with a live Give sample. */
  uint32_t pc=0;
  word_at(p+0x2f4,0x51600);word_at(p+0x430,0x41100000);
  C(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    read_word(p+0x41c)==0x41100000&&(read_word(p+0x3ac)&0xffff)==0x900);
  word_at(p+0x430,0x41200000);
 }
 if(row==0xb0||row==0x50c){
  uint32_t pc=0;
  C(e->request.appearance==6&&(row==0xb0||m->motion.frames==61));
  word_at(p+0x430,0x3f800000);
  C(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    read_word(p+0x41c)==0x3f800000);
  word_at(p+0x430,0x40000000);
 }
 if(row==0xc0){
  uint32_t pc=0;
  C(e->request.appearance==6&&m->motion.frames==36);
  word_at(p+0x430,0x41300000);
  C(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    read_word(p+0x41c)==0x41300000&&!read_word(p+0x3ac));
  word_at(p+0x430,0x41400000);
 }
 if(row==0x138){
  const float sample=21.599998f;
  uint32_t pc=0;
  C(e->request.appearance==6&&m->motion.frames==96&&delta==8);
  memcpy(p+0x430,&sample,4);
  C(!gh_actor_motion_sequence_002c7fd0(m,1.2f,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    (read_word(p+0x3ac)&0xffff)==0x9c0);
 }
 /* Retain the interrupted 1AC/1B0 sample from the cold start. */
 if(row==0x1ac&&delta==4){
  C(m->motion.offset==0x1a98c0&&m->sequence_offset==0x1ab340);
  m->sequence_time=39;word_at(p+0x41c,0x421c0000);word_at(p+0x430,0x42200000);word_at(p+0x3ac,0);
 }
 word_at(p+0x2f4,0x6500);word_at(p+0x570,7);word_at(p+0x574,2);
 for(unsigned bad=0;bad<(attack||swing||combo?20u:16u);bad++){
  gh_enemy202_move denied={.stage=10,.pending_ai_pc=0x2311a8};
  const gh_actor_motion saved=*m;const gh_object_view resource=e->resource;
  const gh_enemy_request request=e->request;
  switch(bad){
  case 0:e->published=0;break;
  case 1:e->request.entry_number++;break;
  case 2:e->resource.source.owner=NULL;break;
  case 3:m->original_call.release_previous^=1;break;
  case 4:m->original_call.candidate_offset++;break;
  case 5:m->motion.offset=m->original_call.motion_offset=read_word(r+(row==0x4cc?0x4e0:0x4cc));break;
  case 6:m->b.borrowed_resource_handle=1;break;
  case 7:p[0x2f6]=1;break;
  case 8:p[0x2f7]=1;break;
  case 9:word_at(p+0x2f4,0x1600);break;
  case 10:p[0x17c3]=1;break;
  case 11:e->request.flags^=1;break;
  case 12:p[0x2f6]=2;break;
  case 13:m->original_call.blend_frames=m->blend_frames=5;break;
  case 14:e->request.appearance^=1;break;
  case 15:{
   const unsigned foreign=md1?0x3e4:0x4b8;
   m->motion.offset=m->original_call.motion_offset=read_word(r+foreign);
   m->sequence_offset=m->original_call.candidate_offset=read_word(r+foreign+4);
   m->blend_frames=m->original_call.blend_frames=10;m->original_call.release_previous=1;
   break;
  }
  case 16:
   if(row==0xc0||row==0xb0)m->sequence_time=m->motion.frames;
   else m->original_call.candidate_offset=m->sequence_offset=read_word(r+row+12);
   break;
  case 17:m->sequence_valid=0;break;
  case 18:word_at(p+0x6ec,1);break;
  case 19:m->original_call.candidate_offset=m->sequence_offset=
    read_word(r+(combo?(row==0x4cc?0x4e4:0x4d0):swing?(row==0x474?0x4a8:0x478):row==0x1ac?0x130:0x1b0));break;
  }
  int rc=gh_enemy202_move_00208be0(&denied,enemy,player,elf,elf_bytes);
  if(!rc||denied.substate67_motion.active||voice.attempts||release.attempts||effects.trails)
   fprintf(stderr,"partner guard stamp%u row%X+%u trial%u pc%X active%u voice%u release%u trail%u\n",
    request.entry_number,row,delta,bad,denied.frontier,denied.substate67_motion.active,
    voice.attempts,release.attempts,effects.trails);
  C(rc&&!denied.substate67_motion.active&&!voice.attempts&&!release.attempts&&!effects.trails);
  if(bad==18)word_at(p+0x6ec,0);
  *m=saved;e->request=request;e->resource=resource;e->published=1;p[0x17c3]=0;word_at(p+0x2f4,0x6500);
 }
 gh_enemy202_move move={.stage=10,.pending_ai_pc=0x2311a8};
 gh_actor_motion_call *call=&move.substate67_motion;
 C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes));
 if(move.frontier!=0x306200)fprintf(stderr,"partner row%X+%X pc%X stage%u\n",row,delta,move.frontier,move.substate67_stage);
 const unsigned trails=row==0x144||row==0x19c||row==0x6b0;
 C(effects.trails==trails);
 C(move.frontier==0x306200&&release.attempts==1&&!voice.attempts&&call->release_previous&&
   call->motion_offset==read_word(r+0x1c0)&&call->candidate_offset==read_word(r+0x1c4)&&
   !call->start_frame_bits&&call->blend_frames==10&&!call->flags);
 call->candidate_offset++;
 C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)&&move.frontier==0x2311a8&&release.attempts==1);
 call->candidate_offset--;call->next.borrowed_resource_snapshot_known=1;
 C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)&&move.frontier==0x2311a8&&release.attempts==1);
 call->next.borrowed_resource_snapshot_known=0;release.reject=0;
 C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)&&move.frontier==0x2cba48&&
   call->complete&&release.accepted==1&&effects.trails==trails&&
   voice.attempts==1&&!p[0x2f6]&&!read_word(p+0x54c));
 m->original_call.release_previous=0;
 C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)&&move.frontier==0x2311a8&&voice.attempts==1);
 m->original_call.release_previous=1;p[0x2f6]=1;
 C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)&&move.frontier==0x2311a8&&voice.attempts==1);
 p[0x2f6]=0;voice.reject=0;
 C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)&&move.frontier==0x157c18&&
   read_word(p+0x2f4)==0x16500&&read_word(p+0x54c)==0x40000000&&voice.accepted==1);
 move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x2311a8};
 C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)&&move.frontier==0x157c18&&
   !move.substate67_motion.active&&voice.attempts==2&&release.attempts==2&&
   read_word(p+0x548)==0x004a004a&&!memcmp(&before,&e->b.init->random,sizeof(before)));
 e->b.work->canonical_rate574=1;enemy->b.canonical_rate=&e->b.work->canonical_rate574;
 word_at((uint8_t *)e->b.work+0x55c,0x3f800000);
 word_at(p+0x16c0,0x41200000);
 C(m->motion.frames==51);
 for(unsigned frame=1;frame<=51;frame++){
  move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x2311a8};
  C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes));
  if(move.frontier!=0x2db6b0)fprintf(stderr,"partner frame%u pc%X stage%u state%X sample%X\n",
    frame,move.frontier,move.substate67_stage,read_word(p+0x2f4),read_word(p+0x430));
  C(move.frontier==0x2db6b0&&read_word(p+0x2f4)==(frame==51?0x1300u:0x16500u));
  const uint32_t sample=read_word(p+0x430);
  const float expected=(float)(frame<51?frame:50);
  C(!memcmp(&expected,&sample,sizeof(sample)));
  C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)&&move.frontier==0x2db6b0&&
    read_word(p+0x430)==sample&&voice.attempts==2&&release.attempts==2&&
    !memcmp(&before,&e->b.init->random,sizeof(before)));
 }
}

static void r101_linked_partner(const uint8_t *elf,size_t elf_bytes,gh_enemy_actor *enemy,
 const gh_title_player_view *player,const gh_motion_ik_globals *ik)
{
 if(enemy->entry.request.dependency_kind==0x203){
  r101_linked_partner_row(elf,elf_bytes,enemy,player,ik,0x4cc,4);
  r101_linked_partner_row(elf,elf_bytes,enemy,player,ik,0x4e0,4);
  r101_linked_partner_row(elf,elf_bytes,enemy,player,ik,0x4b8,4);
  r101_linked_partner_row(elf,elf_bytes,enemy,player,ik,0x474,4);
  r101_linked_partner_row(elf,elf_bytes,enemy,player,ik,0x4a4,4);
  static const uint16_t rows[]={0x69c,0x6a4,0x6b0,0x6dc,0x6f4};
  for(unsigned i=0;i<sizeof(rows)/sizeof(*rows);i++){
   unsigned row=rows[i];
   r101_linked_partner_row(elf,elf_bytes,enemy,player,ik,row,4);
   if(row==0x6a4||row==0x6dc||row==0x6f4)
    r101_linked_partner_row(elf,elf_bytes,enemy,player,ik,row,8);
  }
  puts("PASS R101 MD1 linked partner 2311A8 with combo, approach, sweep and eight melee pairs");
 }else{
  for(unsigned row=0x3c4;row<=0x3ec;row+=8)
   r101_linked_partner_row(elf,elf_bytes,enemy,player,ik,row,4);
  static const uint16_t attacks[]={0x1ac,0x12c,0x144,0x150,0x18c,0x19c,0x21c};
  for(unsigned i=0;i<sizeof(attacks)/sizeof(*attacks);i++)
   for(unsigned delta=4;delta<=8;delta+=4)
    r101_linked_partner_row(elf,elf_bytes,enemy,player,ik,attacks[i],delta);
  puts("PASS R101 MD0 linked partner 2311A8: six 23C6A4 rows and 14 21A654 pairs, full response, release and voice retry");
 }
}
