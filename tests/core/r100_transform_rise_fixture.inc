/* Exercise 27079C after 212E78 has restored the player camera, while
 * the original 1D78 call and unconsumed 212F40 flag are still present. */
static int check_r100_rise_selector(const gh_enemy_ems_live *live,const uint8_t *elf,size_t elf_size)
{
 gh_enemy_entry *e=live->devil_entry;gh_actor_motion *m=live->devil_motion;
 uint8_t *a=e->object.view.bytes;
 CHECK(word(a+0x2f4)==0x30400&&a[0x616]&&a[0x436]&&word(a+0x430)==0x435c0000);
 gh_game_init_state *init=e->b.init;
 const gh_game_mt initial=init->random;const uint8_t heat=init->heat[0x10];
 const gh_core_save_view save=e->b.save;
 uint8_t *old=malloc(e->object.view.size),score[0x1e]={0};CHECK(old);
 memcpy(old,a,e->object.view.size);e->b.save=(gh_core_save_view){score,sizeof(score)};
 static const struct {uint32_t distance;uint16_t score;uint8_t hot,slow,contact;uint32_t next;} cases[]={
   {1088074686,1000,0,0,0,0},{1088074686,3000,0,0,0,0x01001200},
   {0x410fffff,4000,0,0,0,0x01001200},{0x41100000,4000,1,1,0,0},
   {1088074686,3000,1,0,0,0x6b00},{1088074686,3000,0,1,0,0x6b00},
   {0x41100000,1000,0,0,1,0x6b00}};
 for(unsigned i=0;i<sizeof(cases)/sizeof(*cases);++i){
  memcpy(a,old,e->object.view.size);memcpy(score+0x1c,&cases[i].score,2);
  init->heat[0x10]=cases[i].hot;a[0x1864]=cases[i].contact;
  memset(a+0x16c0,0,4);memset(a+0x1734,0,4);memset(a+0x16ec,0,4);memset(a+0x760,0,4);
  memcpy(a+0x618,&cases[i].distance,4);memcpy(a+0x5a8,&(float){cases[i].slow?0.5f:1},4);
  gh_enemy202_move s={.runtime={.entry=e,.motion=m},.elf=elf,.elf_bytes=elf_size};
  CHECK(!gh_enemy_devil_choose_rise_002705d8(&s)&&word(a+0x2f4)==cases[i].next&&
      !a[0x1864]&&a[0x616]&&word(a+0x430)==0x435c0000&&!memcmp(&initial,&init->random,sizeof(initial)));
 }
 memcpy(a,old,e->object.view.size);free(old);
 init->heat[0x10]=heat;e->b.save=save;
 puts("PASS R100 212F38 after camera restore, exact 9.0 boundary, rank, Heat, slow, hit, no extra draw");
 return 0;
}
