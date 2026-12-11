/* MAIN-20A7E0 exact3469 tuple on the genuine MD2/PL00 Give12 ledger.
 * Both partial and fresh invocations are components, not replay HP repair. */
static int check_md2_zero_impulse_counter_triangle(gh_enemy_actor *enemy,gh_game_title_player *player,
 const uint8_t *elf,size_t elf_size)
{
 gh_enemy_entry *entry=&enemy->entry;gh_actor_motion *motion=&enemy->motion.motion;uint8_t *a=entry->object.view.bytes,*p=player->view.bytes;
 gh_hitarea_object *body=&enemy->hitareas.units[0];const gh_title_player_view *source=NULL;
 CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view&&death_half(body->bytes+0x46)==0x12&&word(body->bytes+0x4c)==12&&death_half(body->bytes+0x44)==10&&word(body->bytes+0x60)==3);
 const size_t bytes=entry->object.view.size;uint8_t *saved=malloc(bytes),*pl=malloc(player->view.size);CHECK(saved&&pl);memcpy(saved,a,bytes);memcpy(pl,p,player->view.size);
 const gh_actor_motion original=*motion;const gh_object_view resource=entry->resource;const gh_game_mt random=entry->b.init->random;const uint16_t room=entry->b.work->room;
 uint8_t packet[0x70];CHECK(body->size<=sizeof(packet));memcpy(packet,body->bytes,body->size);uint8_t heat[sizeof(entry->b.init->heat)];memcpy(heat,entry->b.init->heat,sizeof(heat));
 const void *old_elf=entry->b.boot_elf;const size_t old_size=entry->b.boot_elf_bytes;entry->b.boot_elf=elf;entry->b.boot_elf_bytes=elf_size;
 for(unsigned fresh=0;fresh<2;++fresh)for(unsigned test=0;test<8;++test){
  memcpy(a,saved,bytes);memcpy(p,pl,player->view.size);memcpy(body->bytes,packet,body->size);*motion=original;entry->resource=resource;
  entry->b.work->room=test==1?0x102:0x100;memcpy(entry->b.init->heat,heat,sizeof(heat));entry->b.init->heat[0x10]=0;memset(p+0x5fc,0,4);
  /* The real report's integer fields, including zero impulse and selectors. */
  memcpy(a+0x2f4,&(uint32_t){0x00016900},4);memcpy(a+0x548,&(uint32_t){(fresh?64u:52u)<<16|74u},4);memset(a+0x54c,0,4);
  memcpy(a+0x16d0,&(uint32_t){69215234},4);memcpy(a+0x16d4,&(uint32_t){134217728},4);memset(a+0x3ac,0,2);
  memcpy(a+0x173c,&(uint32_t){1097311788},4);memcpy(a+0x760,&(uint32_t){1021295504},4);memcpy(a+0x104,&(uint32_t){1040900494},4);
  memcpy(entry->object.view.alias_f0,(uint32_t[]){1078774356,0,1103271532},12);memcpy(player->view.alias_f0,(uint32_t[]){1079579959,0,1103884085},12);
  memcpy(p+0x2f4,&(uint32_t){68352},4);memcpy(p+0x54a,&(uint16_t){69},2);memcpy(p+0x5e8,&(uint32_t){29},4);memcpy(p+0x15f4,&(uint32_t){1312},4);memcpy(a+0x560,&(uint32_t){65535},4);
  memset(a+0x604,0,4);memset(a+0x17b9,0,4);a[0x17bb]=a[0x17bd]=1;memcpy(a+0x17ac,&(uint32_t){64},4);memcpy(a+0x17b4,&(uint32_t){12},4);
  memset(a+0x770,0,4);memset(a+0x1734,0,4);memset(a+0x1740,0,4);memset(a+0x17cc,0,4);memset(a+0x17ca,0,2);
  em0a_recover_cue cue={.model=motion->b.model,.actor=&entry->object.view,.blocked=1};motion->b.sound=em0a_recover_sound;motion->b.sound_context=&cue;
  if(test==2)motion->b.resource=NULL;if(test==3)memcpy(body->bytes+0x4c,&(uint32_t){11},4);
  if(test==4)memcpy(body->bytes+0x60,&(uint32_t){1},4);if(test==5)a[0x2f7]=2;
  if(test==6)memcpy(a+0x173c,&(uint32_t){0x7fc00000},4);if(test==7)a[0x17bc]=1;
  gh_game_mt_seed_0030f2b0(&entry->b.init->random,123);gh_game_mt expected=entry->b.init->random;uint32_t draw;
  if(test==7)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  gh_enemy202_hit_call hit={.phase=(uint8_t)(fresh?0:3),.effect=0x12};uint32_t pc=0;
  gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,&player->view,1,&pc);
  fprintf(stderr,"MD2_ZERO_COUNTER fresh%u test%u status%u pc%X phase%u HP%u state%X MT%u/%u\n",fresh,test,status,pc,hit.phase,death_half(a+0x54a),word(a+0x2f4),entry->b.init->random.index,expected.index);
  if(test==0||test==1||test==7){
   CHECK(status&&pc==0x2cba48&&hit.phase==42&&!hit.reacted&&cue.calls==1&&death_half(a+0x54a)==64&&word(a+0x2f4)==0x01006900&&word(a+0x173c)==1097311788&&!memcmp(&expected,&entry->b.init->random,sizeof(expected)));
   const gh_actor_motion_bindings pending=motion->b;motion->b.resource=NULL;
   CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player->view,1,&pc)&&pc==0x274238&&cue.calls==1&&death_half(a+0x54a)==64&&!memcmp(&expected,&entry->b.init->random,sizeof(expected)));motion->b=pending;
   CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player->view,1,&pc)&&pc==0x2cba48&&cue.calls==2&&!memcmp(&expected,&entry->b.init->random,sizeof(expected)));
   cue.blocked=0;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player->view,1,&pc)&&hit.phase==5&&!hit.reacted&&cue.calls==3&&death_half(a+0x54a)==64&&a[0x17bf]==draw%3&&word(a+0x17c4)==UINT32_MAX&&!death_half(a+0x17c8)&&!memcmp(&expected,&entry->b.init->random,sizeof(expected)));
   CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player->view,1,&pc)&&cue.calls==3&&!memcmp(&expected,&entry->b.init->random,sizeof(expected)));
  }else CHECK(status&&word(a+0x2f4)!=0x01006900&&!cue.calls);
 }
 memcpy(a,saved,bytes);memcpy(p,pl,player->view.size);memcpy(body->bytes,packet,body->size);*motion=original;entry->resource=resource;entry->b.work->room=room;entry->b.init->random=random;memcpy(entry->b.init->heat,heat,sizeof(heat));entry->b.boot_elf=old_elf;entry->b.boot_elf_bytes=old_size;free(saved);free(pl);
 puts("PASS MAIN3469 MD2 zero-impulse Triangle exact fields: fresh/partial, selector0 zero probe MT plus one reset MT, sound retry, HP64 restore, cross-room and retained refusals");return 0;
}
