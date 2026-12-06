#include "game_collision_solid_units.h"
static gh_actor_motion_status short_release_probe(void *opaque,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *frontier)
{
 landing_release_probe *p=opaque;
 C(actor->bytes==p->actor->bytes&&kind==0&&!mode);++p->attempts;
 if(p->reject){*frontier=0x306200;return GH_ACTOR_MOTION_UNSUPPORTED;}
 ++p->accepted;return GH_ACTOR_MOTION_OK;
}
/* Independent published plain factory MD0, original 236190's own row518. */
static void registered_em00_short_rows(const uint8_t *elf,size_t elf_bytes,
 const uint8_t *resource,size_t bytes,gh_enemy_actor *enemy,const gh_title_player_view *player,
 const uint8_t *baseline)
{
 gh_enemy_entry *entry=&enemy->entry;gh_actor_model *model=&entry->initialize.model.model;
 gh_boot_work *work=entry->b.work;uint8_t *raw=model->root.bytes;
 const gh_enemy_request request=entry->request;const gh_object_view original=entry->resource;
 const gh_model_view script=model->script;const uint32_t handle=entry->handle;
 gh_game_collision_solids solids={0};gh_collision_solid_unit *unit=NULL;uint32_t pc=0;
 C(!gh_collision_solid_create_unit_001346f8(&solids,entry->b.room_heap,&entry->object.view,1,0x3f800000,&unit,&pc)&&unit);
 enemy->b.solids=&solids;gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 for(unsigned bad=0;bad<10;++bad){
  memcpy(raw,baseline,GH_EM202_BYTES);entry->request=request;entry->resource=original;
  entry->published=1;entry->handle=handle;model->native_identity=model;model->script=script;
  word_at(raw+0x2f4,0x4d00);word_at(raw+0x16c4,0);word_at(raw+0x548,0x004a004a);
  word_at(raw+0x6ec,0);work->room=bad?0x100:0x101;
  landing_release_probe release={.actor=&model->root,.reject=1};
  enemy->motion.motion=(gh_actor_motion){.b={.model=model,.work=work,.resource=resource,
    .resource_bytes=bytes,.ik_globals=&ik,.effect=short_release_probe,.context=&release},.bound=1,.complete=1};
  model->motion_owner=&enemy->motion.motion;enemy->b.canonical_rate=NULL;
  switch(bad){
   case 1:raw[0x2f6]=2;break;
   case 2:raw[0x2f7]=1;break;
   case 3:word_at(raw+0x6ec,1);break;
   case 4:entry->published=0;break;
   case 5:entry->resource.file_extent--;break;
   case 6:entry->request.dependency_flags=1;break;
   case 7:model->native_identity=NULL;raw[0x640]=20;entry->request.entry_number=20;break;
   case 8:model->script.bytes++;raw[0x640]=20;entry->request.entry_number=20;break;
   case 9:entry->handle^=0x10000u;raw[0x640]=20;entry->request.entry_number=20;break;
  }
  const gh_game_mt random=entry->b.init->random;gh_enemy202_move move={.stage=10,.pending_ai_pc=0x236190};
  C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK);
  if(bad){
   const uint32_t rejection=bad==4?0:0x236190;
   if(move.frontier!=rejection||release.attempts||move.substate67_motion.active)fprintf(stderr,"SHORT bad%u pc%X attempts%u call%u\n",bad,move.frontier,release.attempts,move.substate67_motion.active);
   C(move.frontier==rejection&&!release.attempts&&!move.substate67_motion.active);
  }
  else{
   gh_actor_motion_call *call=&move.substate67_motion;
   C(move.frontier==0x306200&&call->pending&&call->release_previous&&release.attempts==1&&
     call->motion_offset==read_word(resource+0x518)&&call->candidate_offset==read_word(resource+0x51c)&&
     !call->start_frame_bits&&!call->blend_frames&&!call->flags);
   C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&move.frontier==0x306200&&release.attempts==2);
   release.reject=0;
   C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
     move.frontier==0x157c18&&call->complete&&raw[0x2f6]==1&&raw[0x56e]==14);
   uint8_t paused[GH_EM202_BYTES];memcpy(paused,raw,sizeof(paused));const unsigned attempts=release.attempts;
   C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
     move.frontier==0x157c18&&release.attempts==attempts&&!memcmp(paused,raw,sizeof(paused)));
  }
  C(!memcmp(&random,&entry->b.init->random,sizeof(random))&&read_word(raw+0x548)==0x004a004a);
 }
 memcpy(raw,baseline,GH_EM202_BYTES);entry->request=request;entry->resource=original;
 entry->published=1;entry->handle=handle;model->native_identity=model;model->script=script;
 C(!gh_collision_solid_release_unit_001347e8(&solids,&entry->object.view,&pc)&&gh_collision_solid_units_empty(&solids));
 enemy->b.solids=NULL;
 puts("PASS canonical plain MD0 short hold518/51C start0blend0C1, actual unit/release/sampler retries, home0 and9 guards, unchanged HP/fullMT");
}
