/* Real factory/ledger recipient from r102_amplified_fixture.h. No game replay. */
static int check_r102_registered_fall_entry(gh_enemy_actor *enemy,
 gh_game_title_player *player,const uint8_t *elf,size_t elf_size)
{
 uint8_t *p=enemy->entry.object.view.bytes;
 gh_actor_motion *motion=&enemy->motion.motion;
 gh_hitarea_object *body=&enemy->hitareas.units[0];
 const gh_game_mt random=enemy->entry.b.init->random;
 CHECK(word(p+0x2f4)==0x701&&word(p+0x17b4)==24&&
   gh_enemy_em0a_triangle_take(enemy,p));
 const uint32_t initial_hp=death_half(p+0x54a);
 for(unsigned bad=0;bad<4;++bad){
  const gh_actor_motion_bindings saved=motion->b;
  if(bad==0)p[0x17c3]=1;
  if(bad==1)memcpy(body->bytes+0x4c,&(uint32_t){11},4);
  if(bad==2)motion->b.resource_bytes--;
  if(bad==3)memcpy(p+0x17b4,&(uint32_t){23},4);
  gh_enemy202_move move={.stage=8};
  CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&
    move.frontier==0x24c0f0&&!move.state1_phase);
  motion->b=saved;p[0x17c3]=0;
  memcpy(body->bytes+0x4c,&(uint32_t){12},4);
  memcpy(p+0x17b4,&(uint32_t){24},4);
  CHECK(death_half(p+0x54a)==initial_hp&&
    !memcmp(&random,&enemy->entry.b.init->random,sizeof(random)));
 }
 gh_enemy202_move move={.stage=8};
 gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
 fprintf(stderr,"R102_FALL_ENTRY status%u pc%08X phase%u row%zX bound%u complete%u\n",
   status,move.frontier,move.state1_phase,(size_t)move.reaction_resource_offset,motion->bound,motion->complete);
 /* Deliberately no effect storage: verify the complete original bind before
  * stopping at its real next service, rather than inventing effect success. */
 CHECK(status&&move.frontier==0x2a8608&&move.state1_phase==8&&
   move.pending_ai_pc==0x253de8&&move.reaction_resource_offset==0xabc&&
   motion->bound&&motion->complete&&motion->sequence_valid&&
   motion->motion.bytes==enemy->entry.resource.bytes&&
   motion->motion.offset==word(enemy->entry.resource.bytes+0xabc)&&
   motion->sequence_offset==word(enemy->entry.resource.bytes+0xac0)&&
   death_half(p+0x54a)==initial_hp&&
   !memcmp(&random,&enemy->entry.b.init->random,sizeof(random)));
 CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&
   move.frontier==0x2a8608&&move.state1_phase==8&&
   death_half(p+0x54a)==initial_hp&&
   !memcmp(&random,&enemy->entry.b.init->random,sizeof(random)));
 /* The clip's completed continuation owns the suffix after the four-frame
  * Give expires. It must not assume the old room-specific successor zeros. */
 p[0x2f6]=1;memset(body->bytes+0x4c,0,4);
 gh_enemy202_move tail={.stage=8,.dispatch_pc=0x24c0f0,
   .pending_ai_pc=0x253de8,.state1_phase=15};
 for(unsigned retry=0;retry<2;++retry)
  CHECK(gh_enemy202_move_00208be0(&tail,enemy,&player->view,elf,elf_size)&&
    tail.frontier==0x274e98&&tail.state1_phase==15&&
    death_half(p+0x54a)==initial_hp&&
    !memcmp(&random,&enemy->entry.b.init->random,sizeof(random)));
 memcpy(body->bytes+0x4c,&(uint32_t){12},4);p[0x2f6]=0;
 puts("PASS real registered R102 amplified0701: four rejected contracts, originalABC bind, no repeated HP/RNG on effect-boundary retry");
 return 0;
}
