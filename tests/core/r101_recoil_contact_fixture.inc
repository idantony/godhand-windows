#include "game_actor_motion_md1_recoil.h"

/* Use the actual Give emitted by 2501C0 after the 24F638 recoil. Only
 * the collision ledger hand-off is supplied by this isolated fixture.
 * Advance the real sender through its next B-slot reset on a separate
 * pool so the parent fixture keeps its own contact records. */
static int check_r101_recoil_contact(gh_enemy_actor *sender,gh_enemy_actor *receiver,
 gh_game_title_player *player)
{
 CHECK(receiver&&receiver!=sender);
 gh_enemy_entry *entry=&receiver->entry;
 const gh_test_placement prior=gh_test_placement_save(entry);
 gh_game_init_state *init=entry->b.init;gh_actor_motion *m=&receiver->motion.motion;
 const gh_actor_motion old=*m;const gh_game_mt saved_mt=init->random;
 const gh_actor_motion *prior_owner=entry->initialize.model.model.motion_owner;
 const gh_hitarea_object *give=&sender->hitareas.units[5],*take=&receiver->hitareas.units[0];
 gh_title_player_view *owner=NULL,*source=&sender->entry.object.view;
 CHECK(sender->hitareas.created[5]&&!gh_hitarea_object_actor(give,&owner)&&owner==source&&
    word(give->bytes+0x40)==UINT32_MAX&&word(give->bytes+0x44)==0x002e0000&&
    word(give->bytes+0x4c)==10&&word(source->bytes+0x2f4)==0x10301&&
    gh_actor_motion_bound_md1_recoil(&sender->motion.motion));
 CHECK(receiver->hitareas.created[0]&&take->size>=0x64&&entry->request.dependency_kind==0x200&&
   entry->b.work->room==0x101&&entry->object.view.size>=0x1944);
 gh_title_player_view **link=&init->hitarea_native->last_hit_actors[take->index],*saved_link=*link,copy=*source;
 uint8_t *p=entry->object.view.bytes,*score=entry->b.save.bytes+0x1c;
 uint8_t saved[0x1944],packet[0x64];memcpy(saved,p,sizeof(saved));memcpy(packet,take->bytes,sizeof(packet));
 const uint32_t saved_score=word(score);const int retries=init->continue_count;
 const uint8_t *r=entry->resource.bytes,*elf=sender->entry.b.boot_elf;
 const size_t elf_size=sender->entry.b.boot_elf_bytes;
 *link=source;memcpy(take->bytes+0x40,give->bytes+0x40,16);memcpy(take->bytes+0x60,&(uint32_t){3},4);
 gh_game_mt contact;uint32_t draw,pc;
 gh_game_mt_seed_0030f2b0(&contact,0xd8a9523du);
 for(unsigned j=0;j<3*624+554;j++)CHECK(!gh_game_mt_next_0030f348(&contact,&draw));
 CHECK(contact.index==554&&contact.words[0]==3020111919u);
 const uint32_t published=word(source->bytes+0x54c);
 gh_game_init_state *pool=calloc(1,sizeof(*pool));CHECK(pool);gh_game_init_state_initialize(pool);
 gh_hitarea_object source_take={0};gh_hitarea_frame frame={0};int live=0;
 CHECK(published==0x40400000u&&entry->b.work->canonical_rate574==1.0f&&
    !gh_hitarea_objects_construct_001fde00(pool,&pc)&&!gh_game_object_pool_reset_001fdea8(pool)&&
    !gh_hitarea_object_create_001fe218(pool,source,0,&source_take,&live,&pc)&&live&&
    !gh_hitarea_frame_resume_001fdfd8(pool,entry->b.work,entry->b.work->canonical_rate574,
      GH_STATIC_BINARY32_REFERENCE,&frame,&pc)&&word(source->bytes+0x54c)==0x40000000u&&
    !gh_hitarea_object_release_empty_001fe278(&source_take,&pc)&&!gh_game_object_pool_release_001fdfa8(pool,&pc));
 free(pool);
 init->continue_count=0;entry->request.entry_number=12;entry->request.appearance=4;
 /* This fixture reuses a live receiver for a different placement. Keep
  * the request captured by Initialize consistent with the staged actor. */
 for(unsigned row=0x3c4;row<=0x3ec;row+=8)for(unsigned mirror=0;mirror<2;mirror++){
  memcpy(p,saved,sizeof(saved));*m=old;m->sequence_valid=0;entry->initialize.model.model.motion_owner=m;
  memcpy(score,&(uint32_t){0x010003e8u},4);init->random=contact;
  p[0x1650]=4;memcpy(p+0x640,&(uint16_t){12},2);p[0x17c3]=(uint8_t)mirror;
  memcpy(p+0x2f4,&(uint32_t){0x6c00},4);memcpy(p+0x570,&(uint32_t){65535},4);
  CHECK(gh_test_placement_bind(entry));
  gh_actor_motion_call bind={0};
  entry->entry_room ^= 1;
  CHECK(!gh_actor_motion_parameters_supported(&m->b, word(r + row), word(r + row + 4), 0, 10, 2 * mirror));
  entry->entry_room ^= 1;
  entry->initialize.request.appearance ^= 1;
  CHECK(!gh_actor_motion_parameters_supported(&m->b, word(r + row), word(r + row + 4), 0, 10, 2 * mirror));
  entry->initialize.request.appearance ^= 1;
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r+row),word(r+row+4),0,10,2*mirror,1)&&
    !gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  p[0x2f6]=1;memcpy(p+0x548,&(uint32_t){0x004a004a},4);memset(p+0x54c,0,4);
  memset(p+0x3ac,0,2);memcpy(p+0x16d0,&(uint32_t){0x04200402},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
  memset(p+0x17a4,0,20);memset(p+0x17b4,0,4);memset(p+0x1734,0,4);memset(p+0x1740,0,4);
  memset(p+0x17cc,0,4);memset(p+0x5b4,0,4);memset(p+0x16e8,0,4);
  m->sequence_time=row==0x3e4?47.0f:2.0f;
  memcpy(p+0x41c,&m->sequence_time,4);memcpy(p+0x430,&(float){m->sequence_time+1},4);
  if(row==0x3e4)for(unsigned bad=0;bad<19;bad++){
   gh_enemy202_hit_call rejected={0};
   static const unsigned offsets[]={0x40,0x44,0x4c,0x60};
   uint8_t *change=bad<4?take->bytes+offsets[bad]:bad==4?p+0x2f5:bad==5?p+0x3ac:
      bad==6?p+0x17c3:bad==7?source->bytes+0x2f5:bad==8?source->bytes+0x54c:NULL;
   if(change)*change^=1;
   if(bad==9)*link=&copy;
   if(bad==10)entry->resource.source.generation++;
   if(bad==11)sender->entry.resource.source.generation++;
   if(bad==12)m->original_call.candidate_offset++;
   if(bad==13)sender->motion.motion.original_call.release_previous=0;
   if(bad==14)m->sequence_time++;
   if(bad==16)memcpy(source->bytes+0x54c,&published,4);
   if(bad==17)memcpy(source->bytes+0x54c,&(float){1},4);
   if(bad==18)memcpy(source->bytes+0x5a8,&(float){.5f},4);
   for(unsigned retry=0;retry<2;retry++)
    CHECK(gh_enemy202_hit_0020a178(&rejected,receiver,&player->view,bad==15?1:2,&pc)&&pc==0x20a178&&
       !rejected.phase&&word(p+0x548)==0x004a004a&&!memcmp(&init->random,&contact,sizeof(contact)));
   if(change)*change^=1;
   if(bad==9)*link=source;
   if(bad==10)entry->resource.source.generation--;
   if(bad==11)sender->entry.resource.source.generation--;
   if(bad==12)m->original_call.candidate_offset--;
   if(bad==13)sender->motion.motion.original_call.release_previous=1;
   if(bad==14)m->sequence_time--;
   if(bad==16||bad==17)memcpy(source->bytes+0x54c,&(float){2},4);
   if(bad==18)memcpy(source->bytes+0x5a8,&(float){1},4);
  }
  gh_game_mt expected=contact;
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&draw==2621279923u&&
        !gh_game_mt_next_0030f348(&expected,&draw)&&draw==2947429301u);
  for(unsigned j=0;j<3;j++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  gh_enemy202_move move={.stage=2};
  for(unsigned retry=0;retry<2;retry++){
   const int status=gh_enemy202_move_00208be0(&move,receiver,&player->view,elf,elf_size);
   if(move.frontier!=0x306838)fprintf(stderr,"R101 body row%X mirror%u status%d pc%X phase%u state%X flags%X/%X\n",
     row,mirror,status,move.frontier,move.damage.phase,word(p+0x2f4),word(source->bytes+0x16d0),word(p+0x16d0));
   CHECK(status&&move.frontier==0x306838&&move.damage.phase==10&&move.damage.reacted&&
      move.damage.effect==0x2e&&word(p+0x2f4)==0x1101&&word(p+0x17ac)==74&&
      word(p+0x17b4)==10&&(word(p+0x548)>>16)==64&&word(p+0x54c)==0x41700000u&&
      !word(p+0x16e8)&&word(p+0x5b4)==30&&word(p+0x5b8)==0x42b40000u&&
      death_half(score)==1019&&move.damage.impact.bank==0x58&&move.damage.impact.index==0x10&&
      !memcmp(&expected,&init->random,sizeof(expected)));
  }
  sender->motion.motion.original_call.candidate_offset++;
  CHECK(gh_enemy202_move_00208be0(&move,receiver,&player->view,elf,elf_size)&&move.frontier==0x20a178&&
    (word(p+0x548)>>16)==64&&!memcmp(&expected,&init->random,sizeof(expected)));
  sender->motion.motion.original_call.candidate_offset--;
 }
 memcpy(source->bytes+0x54c,&published,4);
 init->continue_count=retries;init->random=saved_mt;memcpy(score,&saved_score,4);*link=saved_link;
 memcpy(take->bytes,packet,sizeof(packet));memcpy(p,saved,sizeof(saved));gh_test_placement_restore(entry,&prior);
 *m=old;entry->initialize.model.model.motion_owner=prior_owner;
 puts("PASS R101 MD1 2501C0 Give2E/10 and 1FD448 cooldown 3->2 -> 6C MD0 74->64, six rows, both mirrors, 1101 stun and impact retry");
 return 0;
}
