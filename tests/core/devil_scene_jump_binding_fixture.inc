#include "scene_at_units.h"
#include "game_scene_at_jump.h"
/* Binding observation uses the real published EMS Devil, not a cast enemy202. */
static int check_devil_scene_jump_binding(gh_disc *disc,gh_enemy_ems *owner,uint32_t handle,gh_enemy_entry *ordinary,const void *elf,size_t elf_bytes)
{
 gh_enemy_ems_live live;CHECK(!gh_enemy_ems_live_at(owner,handle,&live)&&live.devil&&live.devil_entry&&live.model);
 CHECK(live.move202&&!live.enemy202); /* Same shared Move owner must be exposed. */
 gh_enemy202_move *move=live.move202,*saved=malloc(sizeof(*saved));CHECK(saved);*saved=*move;
 CHECK(!move->stage&&!move->original_returned); /* No hand-set scene/Move cursor. */
 const gh_game_mt random=live.init->random;uint8_t *actor=malloc(live.actor->view.size);CHECK(actor);memcpy(actor,live.actor->view.bytes,live.actor->view.size);
 size_t size=0;uint8_t *bytes=load(disc,"st1/r102.dat",&size);CHECK(bytes);gh_bundle room;CHECK(!gh_bundle_open(bytes,size,&room));
 gh_heap *heap;CHECK(!gh_heap_create(65536,&heap));gh_scene_at_manager at={0};
 CHECK(!gh_scene_at_initialize_units_002c0f90(&at,&room,heap,0x102,1)&&at.ready&&gh_scene_at_native_unit_count(&at));
 CHECK(!gh_enemy_ems_devil_bind_scene_jump(owner,handle,&at,&room)&&move->scene_jump_at==&at&&move->scene_jump_room.bytes==room.bytes&&!move->stage);
 gh_enemy202_move *captured=malloc(sizeof(*captured));CHECK(captured);*captured=*move;
 for(unsigned i=0;i<3;++i)CHECK(!gh_enemy_ems_devil_bind_scene_jump(owner,handle,&at,&room)&&!memcmp(captured,move,sizeof(*move)));
 CHECK(gh_enemy_ems_devil_bind_scene_jump(owner,0x7fffffffu,&at,&room)==GH_ACTOR_MOTION_ARGUMENT&&!memcmp(captured,move,sizeof(*move)));
 gh_scene_at_manager unavailable={0};CHECK(gh_enemy_ems_devil_bind_scene_jump(owner,handle,&unavailable,&room)==GH_ACTOR_MOTION_ARGUMENT&&!memcmp(captured,move,sizeof(*move)));
 uint8_t *other_bytes=malloc(size);CHECK(other_bytes);memcpy(other_bytes,bytes,size);gh_bundle other_room;CHECK(!gh_bundle_open(other_bytes,size,&other_room));
 CHECK(gh_enemy_ems_devil_bind_scene_jump(owner,handle,&at,&other_room)==GH_ACTOR_MOTION_BUSY&&!memcmp(captured,move,sizeof(*move)));
 gh_scene_at_manager other_at={0};CHECK(!gh_scene_at_initialize_units_002c0f90(&other_at,&other_room,heap,0x102,1));
 CHECK(gh_enemy_ems_devil_bind_scene_jump(owner,handle,&other_at,&room)==GH_ACTOR_MOTION_BUSY&&!memcmp(captured,move,sizeof(*move)));
 gh_at_native_unit unit;CHECK(!gh_scene_at_first_unit_002c30c0(&at,&unit));unsigned candidates=0,found_count=0;
 while(unit.bytes){
  if(unit.bytes[0x35]==1&&unit.bytes[0x7a]==1){
   const uint8_t *shape=unit.bytes+4;float point[3]={0,0,0},floor,height;memcpy(&floor,shape+4,4);memcpy(&height,shape+8,4);point[1]=floor+height*.5f;
   if(shape[1]==1){for(unsigned j=0;j<4;++j){float x,z;memcpy(&x,shape+0x10+j*8,4);memcpy(&z,shape+0x14+j*8,4);point[0]+=x*.25f;point[2]+=z*.25f;}}
   else{memcpy(point,shape+0x10,4);memcpy(point+2,shape+0x14,4);}
   float position[3]={77,88,99},yaw=123;int found=0;uint32_t pc=0;++candidates;
   CHECK(!gh_scene_at_find_jump_002c2b58(move->scene_jump_at,&move->scene_jump_room,0x102,point,position,&yaw,&found,&pc)&&!pc);
   if(found){
    ++found_count;float again[3]={0},again_yaw=0;int again_found=0;
    CHECK(!gh_scene_at_find_jump_002c2b58(move->scene_jump_at,&move->scene_jump_room,0x102,point,again,&again_yaw,&again_found,&pc)&&again_found&&!memcmp(position,again,12)&&!memcmp(&yaw,&again_yaw,4));
    /* Actual24BDA0 invocation, not a synthetic Move/scene cursor. */
    uint8_t *raw=live.actor->view.bytes;gh_boot_work *work=live.devil_entry->b.work;
    const int16_t saved_room=work->room;const uint32_t clock=word((uint8_t*)work+0x210),mismatch=clock^1u;
    work->room=0x102;memcpy(raw+0x17d0,&mismatch,4);memcpy(live.actor->view.alias_f0,point,12);memcpy(raw+0x490,point,12);memcpy(raw+0x104,&yaw,4);
    float target[3]={point[0]+sinf(yaw)*5,point[1],point[2]+cosf(yaw)*5};memcpy(raw+0x16a0,target,12);
    const gh_actor_motion_status selected=gh_enemy_door_jump_0024bda0(move,live.devil_entry,elf,elf_bytes);
    fprintf(stderr,"DEVIL_AT102 leaf status%u pc%X state%X yaw%X target%g/%g\n",selected,move->frontier,word(raw+0x2f4),word((uint8_t*)&yaw),target[0]-point[0],target[2]-point[2]);
    CHECK(!selected&&word(raw+0x2f4)==0x7400&&!memcmp(raw+0x6d0,position,12)&&!memcmp(raw+0x6e0,&yaw,4)&&!move->stage);
    CHECK(ordinary&&ordinary->request.dependency_kind==0x200&&word(ordinary->object.view.bytes+0x564)==0x200&&gh_enemy_entry_model_is_registered(&ordinary->initialize.model.model));
    uint8_t *plain=malloc(ordinary->object.view.size);CHECK(plain);memcpy(plain,ordinary->object.view.bytes,ordinary->object.view.size);
    const int16_t plain_room=ordinary->b.work->room;ordinary->b.work->room=0x102;memcpy(ordinary->object.view.bytes+0x17d0,&mismatch,4);
    uint8_t *negative=malloc(ordinary->object.view.size);CHECK(negative);memcpy(negative,ordinary->object.view.bytes,ordinary->object.view.size);
    CHECK(!gh_enemy_door_jump_0024bda0(move,ordinary,elf,elf_bytes)&&!memcmp(negative,ordinary->object.view.bytes,ordinary->object.view.size));
    memcpy(ordinary->object.view.bytes,plain,ordinary->object.view.size);ordinary->b.work->room=plain_room;free(negative);free(plain);
    work->room=0x100;uint8_t *early=malloc(live.actor->view.size);CHECK(early);memcpy(early,raw,live.actor->view.size);
    const uint8_t ready=at.ready;at.ready=0;CHECK(!gh_enemy_door_jump_0024bda0(move,live.devil_entry,NULL,0)&&!memcmp(early,raw,live.actor->view.size));at.ready=ready;free(early);
    memcpy(raw,actor,live.actor->view.size);work->room=saved_room;
    fprintf(stderr,"DEVIL_AT102 original unit%u JMP%u positive position%08X/%08X/%08X yaw%08X\n",unit.handle,unit.bytes[0x79],word((uint8_t*)position),word((uint8_t*)position+4),word((uint8_t*)position+8),word((uint8_t*)&yaw));
   }
  }
  CHECK(!gh_scene_at_next_unit_002c30c8(&at,unit,&unit));
 }
 fprintf(stderr,"DEVIL_AT102 units%zu candidates%u positive%u same-native-Move binding\n",gh_scene_at_native_unit_count(&at),candidates,found_count);
 CHECK(candidates&&found_count);
 CHECK(!memcmp(&random,&live.init->random,sizeof(random))&&!memcmp(actor,live.actor->view.bytes,live.actor->view.size)&&!move->stage);
 *move=*saved; /* Close this isolated binding scope before releasing its AT owner. */
 CHECK(!gh_scene_at_units_release(&other_at)&&!gh_scene_at_units_release(&at)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 free(other_bytes);free(bytes);free(captured);free(actor);free(saved);
 puts("PASS genuine EMS Devil scene binding: actual R102 AT/JMP positive, same-owner retry, foreign handle/unready manager/different bundle+manager refusals, unchanged actor/fullMT; no hand-set scene cursor or frame advancement");
 return 0;
}
