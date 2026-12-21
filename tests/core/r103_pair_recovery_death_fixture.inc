/* Real12717: 6C recovery remains on C1 after the next 4B selector.
 * Own EMS actor and hitarea publisher; the seam begins after Take committed. */
static int check_twin_pair_recovery_death(gh_enemy_actor *enemy,gh_title_player_view *player,
 gh_disc *disc,const void *elf,size_t elf_size,const gh_effect_create_bindings *effects)
{
 gh_enemy_entry *e=&enemy->entry;gh_actor_motion *m=&enemy->motion.motion;
 uint8_t *p=e->object.view.bytes;const size_t n=e->object.view.size;
 uint8_t *saved=malloc(n),*base=malloc(n);CHECK(saved&&base);memcpy(saved,p,n);
 const gh_actor_motion old=*m;const gh_object_view resource=e->resource;
 const gh_game_mt random=e->b.init->random;const unsigned mirror=p[0x17c3];uint32_t pc=0;
 memcpy(p+0x2f4,&(uint32_t){0x701},4);memcpy(p+0x548,&(uint16_t){621},2);memset(p+0x54a,0,2);
 memcpy(p+0x17ac,&(uint32_t){12},4);memcpy(p+0x17b4,&(uint32_t){12},4);
 memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08001000},4);
 memset(p+0x16ec,0,4);p[0x17b0]=14;memcpy(p+0x17ca,&(uint16_t){9},2);
 gh_actor_motion_call call={0};int ended=0;
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&call,m,&m->b,word(resource.bytes+0x1a98),
  word(resource.bytes+0x1a9c),0,10,2u*mirror,1)&&!gh_actor_motion_call_step_002a8578(&call)&&call.complete);
 memcpy(p+0x430,&(float){28},4);memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
 CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
  m->sequence_time==28&&!(word(p+0x3ac)&0xffffu)&&word(p+0x430)==0x41e80000u);
 const gh_actor_motion sampled=*m;memcpy(base,p,n);
 for(unsigned bad=0;bad<9;bad++){
  if(!bad)p[0x3ac]=1;
  if(bad==1)p[0x436]=1;
  if(bad==2)m->original_call.release_previous=0;
  if(bad==3)++e->resource.source.generation;
  if(bad==4)memcpy(p+0x430,&(float){30},4);
  if(bad==5)++m->original_call.candidate_offset;
  if(bad==6)memcpy(p+0x17ac,&(uint32_t){13},4);
  if(bad==7)memcpy(p+0x17b4,&(uint32_t){13},4);
  if(bad==8)m->step_dt=2;
  gh_enemy202_move reject={.stage=8,.player_aux_698_known=1};
  CHECK(gh_enemy202_move_00208be0(&reject,enemy,player,elf,elf_size)&&reject.frontier==0x24c0f0&&
   !reject.state1_phase&&!memcmp(&random,&e->b.init->random,sizeof(random)));
  memcpy(p,base,n);*m=sampled;e->resource=resource;
 }
 memcpy(p+0x54c,&(float){3},4);
 m->b.effect=r103_md2_release;m->b.context=effects->storage.effects;
 CHECK(!em14_knockdown(enemy,player,disc,elf,elf_size,effects));
 memcpy(p,saved,n);*m=old;e->resource=resource;e->b.init->random=random;
 free(base);free(saved);puts("PASS twin retained1A98 lethal12: nine refusals, real fall/root58:2/death and corpse retry");return 0;
}
