/* Component poses on the real factory's registered MD2 and acquired DAT. */
static int check_entry_em0a_fixture(gh_enemy_actor *enemy,
 gh_game_title_player *player,const uint8_t *elf,size_t elf_size)
{
 gh_enemy_entry *entry=&enemy->entry;gh_actor_motion *motion=&enemy->motion.motion;
 gh_actor_model *model=&entry->initialize.model.model;uint8_t *p=entry->object.view.bytes;
 const size_t bytes=entry->object.view.size;uint8_t *saved=malloc(bytes);CHECK(saved);
 memcpy(saved,p,bytes);const gh_actor_motion original=*motion;const gh_actor_model original_model=*model;
 const gh_enemy_request request=entry->request;const gh_game_mt random=entry->b.init->random;
 uint8_t *parts=malloc((size_t)model->part_count*0x220);CHECK(parts);
 for(unsigned i=0;i<model->part_count;++i)memcpy(parts+(size_t)i*0x220,model->parts[i].bytes,0x220);
 const unsigned appearances[]={0,1,5};
 for(unsigned a=0;a<3;++a)for(unsigned phase=0;phase<=2;phase+=2)for(unsigned mirror=0;mirror<2;++mirror){
  memcpy(p,saved,bytes);*model=original_model;*motion=original;entry->request=request;
  for(unsigned i=0;i<model->part_count;++i)memcpy(model->parts[i].bytes,parts+(size_t)i*0x220,0x220);
  entry->b.init->random=random;entry->request.appearance=p[0x1650]=(uint8_t)appearances[a];
  p[0x17c3]=(uint8_t)mirror;memcpy(p+0x2f4,&(uint32_t){0x100u|(phase<<16)},4);
  memset(p+0x16c0,0,4);memset(p+0x16ec,0,4);memset(p+0x24c,0,4);
  memset(p+0x1644,0,4);memset(p+0x16d0,0,8);
  memcpy(p+0x618,&(uint32_t){0x42c80000},4);
  memcpy(p+0x17d0,&(uint32_t){word((const uint8_t *)entry->b.work+0x210)^1u},4);
  motion->b.effect=r102_square_stun_effect;r102_square_stun_probe probe={model,&entry->object.view,0,0};
  motion->b.context=&probe;motion->b.sound=r102_square_stun_sound;motion->b.sound_context=&probe;
  const unsigned row=phase?(a?0xbe0:0x414):(a?0xbd8:0x828);
  const uint32_t hp=word(p+0x548);
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x20fbb8};
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  if(mirror){
   CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x157568&&
    !move.substate67_motion.complete&&word(p+0x548)==hp&&
    !memcmp(&random,&entry->b.init->random,sizeof(random)));
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)==status&&
    move.frontier==0x157568&&!memcmp(&random,&entry->b.init->random,sizeof(random)));
   continue; /* Existing MD2 mirror backend frontier, not a gameplay prohibition. */
  }
  if(!move.substate67_motion.complete)fprintf(stderr,"ENTRY_EM0A app%u phase%u mirror%u status%d pc%08X cursor%u\n",appearances[a],phase,mirror,status,move.frontier,move.substate67_stage);
  CHECK(move.substate67_motion.complete&&move.substate67_motion.release_previous==1&&
   !move.substate67_motion.start_frame_bits&&move.substate67_motion.blend_frames==(phase?10u:0u)&&
   move.substate67_motion.flags==(mirror?2u:0u)&&motion->motion.offset==word(entry->resource.bytes+row)&&
   motion->sequence_offset==word(entry->resource.bytes+row+4)&&word(p+0x548)==hp&&
   !memcmp(&random,&entry->b.init->random,sizeof(random)));
  CHECK(status==GH_ACTOR_MOTION_OK||move.frontier!=0x20fbb8);
  if(!phase)CHECK(word(p+0x5f0)==29&&p[0x2f6]==1);
 }
 for(unsigned bad=0;bad<6;++bad){
  memcpy(p,saved,bytes);*model=original_model;*motion=original;entry->request=request;
  entry->request.appearance=p[0x1650]=0;memcpy(p+0x2f4,&(uint32_t){0x100},4);
  if(bad==0)model->native_identity=NULL;
  if(bad==1)motion->b.resource_bytes--;
  if(bad==2)motion->b.resource++;
  if(bad==3)memcpy(p+0x6ec,&(uint32_t){1},4);
  if(bad==4)p[0x17c3]=2;
  if(bad==5)p[0x1650]=1;
  const uint32_t state=word(p+0x2f4),flags=word(p+0x16d0);
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x20fbb8};
  CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)!=GH_ACTOR_MOTION_OK&&
   !move.substate67_motion.active&&word(p+0x2f4)==state&&word(p+0x16d0)==flags&&
   !memcmp(&random,&entry->b.init->random,sizeof(random)));
 }
 memcpy(p,saved,bytes);*model=original_model;*motion=original;entry->request=request;
 for(unsigned i=0;i<model->part_count;++i)memcpy(model->parts[i].bytes,parts+(size_t)i*0x220,0x220);
 entry->b.init->random=random;free(parts);free(saved);
 puts("PASS real registered EM0A entry appearances0/1/5, original own rows828/BD8/414/BE0, start0 blend0/10 C1, retained explicit MD2 mirror backend frontier, unchanged HP/fullMT, stale owner/resource/held/mirror/request-appearance negatives");
 return 0;
}
