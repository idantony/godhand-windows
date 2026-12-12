/* Enter only after the enclosing real factory/26AB20 pickup and home walk.
 * Original 26ADAC retains an OM pointer at6EC; native timers own that borrow.
 * 211524 selects44C/450; both turn signs reach211980's454/458. */
#include "../../src/core/registered_em27_room363.h"
static void exchanged_home_idle(gh_enemy_actor *enemy,gh_om_object *weapon,
 const uint8_t *elf,size_t elf_bytes)
{
 gh_enemy_entry *entry=&enemy->entry;uint8_t *raw=entry->object.view.bytes;
 gh_actor_model *model=&entry->initialize.model.model;
 const size_t bytes=entry->object.view.size;uint8_t *saved=malloc(bytes);C(saved);memcpy(saved,raw,bytes);
 const gh_actor_motion motion=enemy->motion.motion;const gh_enemy_timers timers=enemy->timers;
 const gh_object_view resource=entry->resource,child_resource=weapon->resource;
 const unsigned parent_index=weapon->initialization->model.external_parent_index;
 const gh_game_mt random=entry->b.init->random;const gh_boot_work work=*entry->b.work;
 C(!read_word(raw+0x6ec)&&gh_enemy_timers_room_weapon(&enemy->timers)==weapon&&
   gh_registered_em27_home363(model,&weapon->view)==weapon);
 for(unsigned phase=0;phase<=2;phase+=2)for(unsigned sign=0;sign<(phase?2u:1u);++sign){
  for(unsigned bad=0;bad<=8;++bad){
   memcpy(raw,saved,bytes);enemy->motion.motion=motion;enemy->timers=timers;
   entry->resource=resource;weapon->resource=child_resource;
   weapon->initialization->model.external_parent_index=parent_index;
   word_at(raw+0x2f4,0x300u|(phase<<16));word_at(raw+0x16c4,6);
   word_at(raw+0x618,0x43c80000u);word_at(raw+0x104,0);word_at(raw+0x5a8,0x3f800000u);
   word_at((uint8_t*)entry->b.work+0x55c,0x3f800000u);
   uint8_t player_bytes[0x640]={0};float target[3];memcpy(target,entry->object.view.alias_f0,12);
   target[0]+=sign?-10:10;target[2]+=5;memcpy(player_bytes+0xf0,target,12);
   const gh_title_player_view player={.bytes=player_bytes,.size=sizeof(player_bytes),.alias_f0=player_bytes+0xf0};
   if(bad==1)weapon->resource.source.generation++;
   if(bad==2)enemy->timers.room_weapon_handle++;
   if(bad==3)enemy->timers.room_weapon_stage=4;
   if(bad==4)weapon->initialization->model.external_parent_index=10;
   if(bad==5)entry->resource.source.generation++;
   if(bad==6)enemy->timers.room_weapon_factory=NULL;
   if(bad==7)word_at(raw+0x6ec,1); /* never turn a guest-looking word into a host pointer */
   if(bad==8)raw[0x17c3]=1; /* wrong hand for the actual retained borrow */
   gh_enemy202_move move={.stage=8,.pending_ai_pc=0x2112f0};enemy->b.canonical_rate=NULL;
   const gh_actor_motion_status result=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
   if(bad){
    C(result&&move.frontier==(phase?0x211978u:0x21151cu)&&!move.substate67_motion.active&&
      !memcmp(&motion,&enemy->motion.motion,sizeof(motion))&&!memcmp(&random,&entry->b.init->random,sizeof(random)));
   }else{
    const unsigned row=phase?0x454:0x44c;
    if(move.frontier!=0x157c18)fprintf(stderr,"EM27 HOME idle phase%u sign%u status%u pc%08X stage%u row%X\n",phase,sign,result,move.frontier,move.substate67_stage,row);
    C(result&&move.frontier==0x157c18&&move.substate67_motion.complete&&
      move.substate67_motion.motion_offset==read_word(resource.bytes+row)&&
      move.substate67_motion.candidate_offset==read_word(resource.bytes+row+4)&&
      !move.substate67_motion.start_frame_bits&&move.substate67_motion.blend_frames==10&&
      !move.substate67_motion.flags&&!move.substate67_motion.release_previous&&
      gh_enemy_timers_room_weapon(&enemy->timers)==weapon&&gh_registered_em27_home363(model,&weapon->view)==weapon&&
      model->external_borrowers==1&&!memcmp(&random,&entry->b.init->random,sizeof(random)));
    const gh_actor_motion complete=enemy->motion.motion;uint8_t *paused=malloc(bytes);C(paused);memcpy(paused,raw,bytes);
    C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.frontier==0x157c18&&
      !memcmp(paused,raw,bytes)&&!memcmp(&complete,&enemy->motion.motion,sizeof(complete))&&
      !memcmp(&random,&entry->b.init->random,sizeof(random)));free(paused);
   }
  }
 }
 memcpy(raw,saved,bytes);free(saved);enemy->motion.motion=motion;enemy->timers=timers;
 entry->resource=resource;weapon->resource=child_resource;
 weapon->initialization->model.external_parent_index=parent_index;*entry->b.work=work;
 puts("PASS real OM363 pickup/home idle44C and both turn signs454: retained borrow, original zero-start/blend10/flags0/t1=0 C1, noMT; eight stale/fake-reference rejects and post-C1 retry");
}
