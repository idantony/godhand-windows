#include "registered_md2_zero_hp_move_fixture.inc"
/* Same real PL00 Give12 ledger, three independently bound zero-HP clips.
 * Explicit component state; no death manager, room accounting or replay writes. */
static int check_md2_dead_triangle_fixture(gh_enemy_actor *enemy,gh_game_title_player *player,
 const uint8_t *elf,size_t elf_size,const gh_room_state *room,gh_disc *disc,
 const gh_bundle *room_bundle,const gh_scene_nearcheck *navigation)
{
 gh_enemy_entry *entry=&enemy->entry;gh_actor_motion *motion=&enemy->motion.motion;gh_game_init_state *init=entry->b.init;
 uint8_t *a=entry->object.view.bytes;gh_hitarea_object *body=&enemy->hitareas.units[0];const gh_title_player_view *source=NULL;
 CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view&&death_half(body->bytes+0x46)==0x12&&word(body->bytes+0x4c)==12&&death_half(body->bytes+0x44)==10&&word(body->bytes+0x60)==3);
 uint8_t *saved=malloc(entry->object.view.size),*parts=malloc((size_t)motion->b.model->part_count*0x220);gh_game_init_state *saved_init=malloc(sizeof(*init));CHECK(saved&&parts&&saved_init);
 memcpy(saved,a,entry->object.view.size);*saved_init=*init;const gh_actor_motion original=*motion;
 for(unsigned i=0;i<motion->b.model->part_count;++i)memcpy(parts+(size_t)i*0x220,motion->b.model->parts[i].bytes,0x220);
 uint8_t packet[0x70];CHECK(body->size<=sizeof(packet));memcpy(packet,body->bytes,body->size);
 const gh_core_save_view old_save=entry->b.save;uint8_t save[GH_CORE_SAVE_BYTES]={0};entry->b.save=(gh_core_save_view){save,sizeof(save)};
 const uint32_t defeats=word(room->active+0x1610);const uint8_t count=init->enemies[0x53e];
 r102_square_stun_probe release={motion->b.model,&entry->object.view,0,0};
 for(unsigned arm=0;arm<3;++arm){
  memcpy(a,saved,entry->object.view.size);*motion=original;motion->b.effect=r102_square_stun_effect;motion->b.context=&release;
  for(unsigned i=0;i<motion->b.model->part_count;++i)memcpy(motion->b.model->parts[i].bytes,parts+(size_t)i*0x220,0x220);
  const size_t row=arm==0?0xabc:arm==1?0xb44:0xb3c;
  memcpy(a+0x2f4,&(uint32_t){arm?0x00010102:0x00010701},4);memset(a+0x3ac,0,2);
  gh_actor_motion_call bind={0};CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,motion,&motion->b,word(entry->resource.bytes+row),word(entry->resource.bytes+row+4),0,5,0,1)&&!gh_actor_motion_call_step_002a8578(&bind));
  const gh_actor_motion bound=*motion;
  for(unsigned timer=0;timer<2;++timer)for(unsigned bad=0;bad<18;++bad){
   memcpy(a,saved,entry->object.view.size);memcpy(body->bytes,packet,body->size);*motion=bound;*init=*saved_init;memset(save,0,sizeof(save));
   memcpy(a+0x2f4,&(uint32_t){arm?0x00010102:0x00010701},4);memset(a+0x54a,0,2);memset(a+0x54c,0,4);
   memcpy(a+0x3ac,&(uint16_t){arm==0?4:arm==1?0x208:8},2);memset(a+0x17ca,0,2);
   memcpy(a+0x16d0,&(uint32_t){0x04201102},4);memcpy(a+0x16d4,&(uint32_t){0x08000000},4);
   memset(a+0x770,0,4);memset(a+0x1740,0,4);memset(a+0x1734,0,4);memcpy(a+0x17cc,&(uint32_t){timer?0x40000000:0},4);
   memset(a+0x5b4,0,8);memset(a+0x17a4,0,8);memset(init->enemies+0x514,0,4);init->heat[0x10]=0;memset(init->heat+4,0,4);
   gh_game_mt_seed_0030f2b0(&init->random,7);const gh_game_mt before=init->random;
   gh_title_player_view fake=player->view;const gh_title_player_view *consumer=bad==5?&fake:&player->view;
   const uint32_t boost=word(player->view.bytes+0x5fc);
   if(bad==1)motion->b.resource=NULL;if(bad==2)motion->original_call.release_previous=0;if(bad==3)motion->original_call.blend_frames=3;
   if(bad==4)motion->original_call.motion_offset++;if(bad==6)a[0x3ad]|=1;if(bad==7)a[0x2f7]=1;if(bad==8)a[0x2f6]=2;
   if(bad==9)motion->b.resource_bytes--;if(bad==10)memcpy(body->bytes+0x60,&(uint32_t){1},4);
   if(bad==11)memcpy(body->bytes+0x44,&(uint16_t){100},2);if(bad==12)memcpy(body->bytes+0x4c,&(uint32_t){11},4);
   if(bad==13)memcpy(a+0x54c,&(uint32_t){0x3f800000},4);if(bad==14)a[0x16d0]|=0x20;if(bad==15)a[0x16d4]|=0x40;
   if(bad==17)init->heat[0x10]=1;
   uint8_t *pre=malloc(entry->object.view.size);CHECK(pre);memcpy(pre,a,entry->object.view.size);
   gh_enemy202_hit_call hit={0};uint32_t pc=0;gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,consumer,bad==16?2:1,&pc);
   if(bad){if((bad==13?status:!status)||hit.phase||memcmp(pre,a,entry->object.view.size)||memcmp(&before,&init->random,sizeof(before)))fprintf(stderr,"MD2_DEAD_DENY arm%u timer%u bad%u status%u pc%X phase%u same%d MTsame%d\n",arm,timer,bad,status,pc,hit.phase,!memcmp(pre,a,entry->object.view.size),!memcmp(&before,&init->random,sizeof(before)));CHECK((bad==13?!status:status)&&!hit.phase&&!memcmp(pre,a,entry->object.view.size)&&!memcmp(&before,&init->random,sizeof(before)));}
   else{
    gh_game_mt expected=before;uint32_t draw;if(arm)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    const uint32_t state=arm?0x701:0x00010701;
    fprintf(stderr,"MD2_DEAD arm%u timer%u status%u pc%X phase%u state%X MT%u/%u\n",arm,timer,status,pc,hit.phase,word(a+0x2f4),init->random.index,expected.index);
    CHECK(!status&&hit.reacted&&hit.phase==5&&!death_half(a+0x54a)&&word(a+0x2f4)==state&&!word(a+0x17ac)&&word(a+0x17b4)==12&&word(a+0x17a4)==12&&word(a+0x17a8)==12&&!word(init->heat+4)&&!memcmp(&expected,&init->random,sizeof(expected)));
    memcpy(pre,a,entry->object.view.size);CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player->view,1,&pc)&&!memcmp(pre,a,entry->object.view.size)&&!memcmp(&expected,&init->random,sizeof(expected)));
    CHECK(!gh_game_mt_next_0030f348(&expected,&draw));const unsigned stun=15u<<(draw&1u);
    CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(a+0x5b4)==(timer?0:stun)&&!memcmp(&expected,&init->random,sizeof(expected)));
    CHECK(elf_size>0x3bf160-0xff000+20&&!gh_enemy202_hit_rank_001fa280(enemy,elf+0x3bf160-0xff000,&pc)&&death_half(save+0x1c)==6);
    for(unsigned i=0;i<3;++i)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));hit.phase=9;
    CHECK(!gh_enemy202_impact_00271810(&hit,enemy,&player->view,&pc)&&hit.phase==10&&hit.impact.bank==0x58&&hit.impact.index==0x10&&!memcmp(&expected,&init->random,sizeof(expected)));
    CHECK(!gh_enemy202_impact_00271810(&hit,enemy,&player->view,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
    if(arm&&!timer)CHECK(!check_registered_md2_zero_hp_move(enemy,player,elf,elf_size,room,disc,room_bundle,navigation,arm));
   }
   CHECK(word(room->active+0x1610)==defeats&&init->enemies[0x53e]==count&&word(player->view.bytes+0x5fc)==boost);free(pre);
  }
 }
 memcpy(a,saved,entry->object.view.size);memcpy(body->bytes,packet,body->size);*motion=original;*init=*saved_init;entry->b.save=old_save;
 for(unsigned i=0;i<motion->b.model->part_count;++i)memcpy(motion->b.model->parts[i].bytes,parts+(size_t)i*0x220,0x220);
 free(parts);free(saved_init);free(saved);puts("PASS MD2 dead Give12: real ledger and ABC/B44/B3C C1, SEQ4 preserves0701 zero MT; SEQ8 one MT restarts0701; stun/rank/impact MT and 17 preflight refusals, no room count");return 0;
}
