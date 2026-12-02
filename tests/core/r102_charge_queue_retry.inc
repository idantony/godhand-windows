#include "game_enemy_move.h"

/* Suspend the second request after the first has allocated its emitter. */
static void check_r102_charge_queue_retry(gh_enemy_actor *enemy,const gh_effect_create_bindings *bindings)
{
 gh_enemy_entry *entry=&enemy->entry;
 uint8_t *actor=entry->object.view.bytes;
 const gh_object_view *resource=&entry->resource;
 const size_t size=resource->file_extent;
 const uint8_t *data=resource->bytes;
 C(size>=0x968&&size<=resource->size&&resource->file_extent_known);
 gh_actor_motion *motion=&enemy->motion.motion;
 *motion=(gh_actor_motion){.bound=1,.complete=1,.sequence_valid=1,.sequence_offset=w(data+0x960),
   .b={.model=&entry->initialize.model.model,.resource=data,.resource_bytes=size,.work=entry->b.work}};
 C(!gh_motion_open_mtb3(data,size,w(data+0x95c),&motion->motion));
 C(motion->sequence_offset<=size-0x20);
 const uint8_t *seq=data+motion->sequence_offset;
 const unsigned offset=seq[0x14]|((unsigned)seq[0x15]<<8);
 C(!memcmp(seq,"SEQ\0",4)&&seq[0x16]==2&&!seq[0x17]&&offset<=size-motion->sequence_offset-24);
 actor[0x3ae]=2;actor[0x3af]=0;
 for(unsigned i=0;i<2;i++){
  const uint8_t *record=seq+offset+i*12;
  uint8_t *queued=actor+0x3b0+i*12;
  queued[0]=record[7];queued[1]=record[8];put(queued+4,w(record));
  queued[8]=record[9];queued[9]=record[10];
 }
 C(actor[0x3b1]==0x1b&&actor[0x3bd]==0x23&&!actor[0x436]);
 enemy->b.entry=entry->b;
 gh_enemy202_move move={.runtime={.entry=entry,.motion=motion,.bindings=&enemy->b},.enemy=enemy,
     .pending_ai_pc=0x224090,.impact_bindings=*bindings};
 gh_game_effects *effects=bindings->storage.effects;
 gh_effect_emitter_view first,second;
 gh_game_mt before=*bindings->random;
 /* The wrong bound resource must reject even a correctly shaped queue. */
 motion->b.resource=NULL;
 C(gh_enemy_sequence_effects_0014fb48(&move)==GH_ACTOR_MOTION_UNSUPPORTED&&
   move.frontier==0x14fb48&&!move.death_effect_cursor&&!memcmp(&before,bindings->random,sizeof(before)));
 motion->b.resource=data;
 uint8_t *shake_flags=actor+0x3b0+12+9;
 *shake_flags=5;
 C(gh_enemy_sequence_effects_0014fb48(&move)==GH_ACTOR_MOTION_UNSUPPORTED&&
   move.frontier==0x14fb48&&move.death_effect_cursor==1);
 const unsigned first_slot=move.death_effect_create.slot;
 C(!gh_effect_create_emitter_at(effects,first_slot,&first)&&first.initialized&&
   w(first.payload+0x18c)==0x001b0058u);
 uint8_t mask[32];
 memcpy(mask,bindings->storage.emitters+0x26000,sizeof(mask));
 before=*bindings->random;
 *shake_flags=7;
 move.impact_bindings.work=NULL;
 for(unsigned retry=0;retry<2;retry++){
  C(gh_enemy_sequence_effects_0014fb48(&move)!=GH_ACTOR_MOTION_OK&&move.frontier==0x306528&&
    move.death_effect_cursor==1&&move.death_effect_create.active&&!move.death_effect_create.complete&&
    move.death_effect_create.request.index==0x23);
  C(!memcmp(mask,bindings->storage.emitters+0x26000,sizeof(mask))&&
    !memcmp(&before,bindings->random,sizeof(before)));
 }
 move.impact_bindings.work=bindings->work;
 C(!gh_enemy_sequence_effects_0014fb48(&move)&&move.death_effect_cursor==2&&
   first_slot!=move.death_effect_create.slot);
 gh_effect_emitter_view retained;
 C(!gh_effect_create_emitter_at(effects,first_slot,&retained)&&first.serial==retained.serial&&
   first.record.bytes==retained.record.bytes);
 C(!gh_effect_create_emitter_at(effects,move.death_effect_create.slot,&second)&&second.initialized&&
   w(second.payload+0x18c)==0x00230058u);
 before=*bindings->random;
 memcpy(mask,bindings->storage.emitters+0x26000,sizeof(mask));
 C(!gh_enemy_sequence_effects_0014fb48(&move)&&move.death_effect_cursor==2&&
   !memcmp(mask,bindings->storage.emitters+0x26000,sizeof(mask))&&
   !memcmp(&before,bindings->random,sizeof(before)));
 puts("PASS R102 charge cursor 0/1/2, one retained emitter through two suspended shake retries");
}
