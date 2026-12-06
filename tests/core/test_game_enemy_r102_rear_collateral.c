/* Synthetic registered owners; original ELF supplies the actual direction math.
 * The independent same-tape CPU run supplies real resource/contact evidence. */
#include "game_enemy_damage.h"
#include "game_enemy_entry.h"
#include "game_enemy_factory.h"
#include "game_enemy_row2.h"
#include "game_hitarea_frame.h"
#include "game_hitarea_internal.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d: %s\n",__LINE__,#x);return 1;}}while(0)
static void put(void *p,uint32_t v){memcpy(p,&v,4);}
static void sh(void *p,uint16_t v){memcpy(p,&v,2);}
static uint32_t word(const void *p){uint32_t v;memcpy(&v,p,4);return v;}
static int bind_entry(gh_enemy_actor *a,gh_game_init_state *init,gh_boot_work *work,
 gh_room_pools *pools,unsigned slot,unsigned dep,unsigned stamp,unsigned appearance){
 gh_enemy_entry *e=&a->entry;e->object.view.bytes=calloc(1,GH_EM202_BYTES);C(e->object.view.bytes);
 C(!gh_enemy202_construct_00201fa0(e->object.view.bytes,GH_EM202_BYTES,&e->object.view));
 uint8_t *p=e->object.view.bytes;sh(p+0x2fe,0x202);put(p+0x564,dep);sh(p+0x640,stamp);p[0x1650]=appearance;
 e->request.object_kind=0x202;e->request.dependency_kind=dep;e->request.entry_number=stamp;e->request.appearance=appearance;
 e->b.init=init;e->b.work=work;e->b.pools=pools;e->slot=(int)slot;e->handle=slot+1;e->published=1;
 e->resource.bytes=p;e->resource.size=GH_EM202_BYTES;e->initialize.model.resource=p;
 C(!gh_enemy_model_occurrence_002ddea0(0x202,dep,&e->initialize.model.occurrence));
 gh_actor_model *m=&e->initialize.model.model;m->native_identity=m;m->enemy_entry=e;m->bound=m->parts_ready=1;
 m->root=e->object.view;m->work=work;m->pools=pools;
 init->enemy_actors[slot]=&e->object;init->enemies[slot*20+16]=1;
 pools->objects[slot]=(gh_room_object_binding){.object=&e->object,.owner=e,.kind=GH_ROOM_OBJECT_ENEMY,.handle=e->handle};
 C(gh_enemy_entry_model_is_registered(m));return 0;
}
/* Start with the retained Take and registered owners observed in the replay.
 * Vary the retained contact and the producer independently across retries. */
static int registered_charge_take(gh_enemy_actor *receiver,gh_enemy_actor *sender,
 gh_game_init_state *init,gh_boot_work *work,gh_room_pools *pools,
 const uint8_t *elf,size_t elf_bytes)
{
 gh_hitarea_object *body=&receiver->hitareas.units[0],*give=&sender->hitareas.units[5];
 uint32_t pc=0;int original=0;
 C(!gh_hitarea_object_create_001fe0e8(init,&sender->entry.object.view,0,give,&original,&pc)&&original);
 sender->hitareas.created[5]=1;
 gh_title_player_view *give_owner=NULL;
 C(!gh_hitarea_object_actor(give,&give_owner)&&give_owner==&sender->entry.object.view&&give->group==1);
 gh_game_title_player player={0};uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};
 C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player.view));
 sh(player_bytes+0x2fe,0x100);
 uint8_t *p=receiver->entry.object.view.bytes,*q=sender->entry.object.view.bytes;
 gh_title_player_view forged=sender->entry.object.view;
 unsigned passes=0,rejected=0;
 for(unsigned trial=0;trial<19;++trial){
  receiver->entry.request.appearance=0;p[0x1650]=0;
  work->room=0x102;receiver->entry.request.entry_number=16;sender->entry.request.entry_number=2;
  sh(p+0x640,16);sh(q+0x640,2);
  receiver->entry.b.init=init;receiver->entry.b.work=work;
  receiver->entry.b.boot_elf=elf;receiver->entry.b.boot_elf_bytes=elf_bytes;
  sender->entry.published=1;sender->entry.initialize.model.model.native_identity=&sender->entry.initialize.model.model;
  pools->objects[1].owner=&sender->entry;
  put(p+0x2f4,0x00011500);sh(p+0x54a,53);sh(p+0x548,56);
  put(p+0x54c,0);put(p+0x16d0,0x04200002);put(p+0x16d4,0x08000400);sh(p+0x3ac,0x0800);
  put(p+0x17a4,0);put(p+0x17a8,0);put(p+0x17b4,0);put(p+0x17ac,0);
  put(q+0x2f4,0x00031a00);q[0x1650]=5;sender->entry.request.appearance=5;
  sender->entry.request.flags=0x10000000u;
  receiver->entry.request.flags=0x10000000u;
  sender->entry.resource.kind=0x202;
  memset(p+0x17b9,1,5);
  C(sender->entry.slot==1&&sender->entry.handle==2&&
    sender->entry.request.object_kind==0x202&&sender->entry.request.dependency_kind==0x20a&&
    sender->entry.request.entry_number==2&&word(q+0x564)==0x20a&&
    receiver->entry.request.dependency_kind==0x200&&receiver->entry.request.entry_number==16&&
    gh_enemy_entry_model_is_registered(&sender->entry.initialize.model.model)&&
    gh_enemy_entry_model_is_registered(&receiver->entry.initialize.model.model)&&
    give->state==init&&body->state==init&&give_owner!=&player.view);
  init->heat[0x10]=0;
  put(body->bytes+0x40,UINT32_MAX);sh(body->bytes+0x44,0);sh(body->bytes+0x46,0x2f);
  put(body->bytes+0x4c,20);put(body->bytes+0x60,3);
  put(give->bytes+0x40,UINT32_MAX);sh(give->bytes+0x44,0);sh(give->bytes+0x46,0x2f);
  put(give->bytes+0x4c,20);
  C(!gh_hitarea_object_set_active_001fd668(give,1,&pc));
  init->hitarea_native->last_hit_actors[body->index]=&sender->entry.object.view;
  if(trial==1)pools->objects[1].owner=NULL;
  /* The Take owns the published hit parameters. A later producer update
   * must not change the retained contact consumed by 20A178. */
  if(trial==2)put(body->bytes+0x4c,21);
  if(trial==5){
   sh(give->bytes+0x46,7);put(give->bytes+0x4c,99);
   put(give->bytes+0x40,0);sh(give->bytes+0x44,1);
   C(!gh_hitarea_object_set_active_001fd668(give,0,&pc));
  }
  if(trial==3)init->hitarea_native->last_hit_actors[body->index]=&forged;
  if(trial==4)sender->entry.published=0;
  /* Retry8904 is already in short hurt, with no attack SEQ/status bit.
   * The ordinary live parent does not require the preceding1500 motion. */
  if(trial>=6){
   put(p+0x2f4,0x00010001);sh(p+0x54a,59);sh(p+0x548,74);
   sh(p+0x3ac,0);put(p+0x16d4,0x08000000);
  }
  if(trial==7){
   work->room=0x105;receiver->entry.request.entry_number=42;sender->entry.request.entry_number=43;
   sh(p+0x640,42);sh(q+0x640,43);
  }
  if(trial==8)sh(p+0x3ac,0x100);
  if(trial==9)sh(p+0x3ac,8);
  if(trial==10)put(p+0x16d0,0x04a00002);
  if(trial==11)put(p+0x16d4,0x08000040);
  if(trial==12)put(p+0x2f4,0x00011601);
  if(trial==13){
   receiver->entry.request.appearance=5;p[0x1650]=5;
   put(p+0x2f4,0x00010500);put(p+0x16d0,0x04200402);
  }
  if(trial>=14){
   put(p+0x2f4,trial==14?0x00010001:0x00030401);sh(p+0x54a,29);
   sh(p+0x3ac,4);put(p+0x16d0,0x04201002);put(p+0x17ac,59);
  }
  if(trial==16)put(p+0x16d0,0x04200002);
  if(trial==17)pools->objects[1].owner=NULL;
  if(trial==18)put(body->bytes+0x4c,21);
  gh_game_mt_seed_0030f2b0(&init->random,123);
  const gh_game_mt before=init->random;
  gh_game_mt expected=before;uint32_t draw=0;
  C(!gh_game_mt_next_0030f348(&expected,&draw));
  gh_enemy202_hit_call call={0};
  uint8_t before_actor[GH_EM202_BYTES];memcpy(before_actor,p,sizeof(before_actor));
  const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,receiver,&player.view,1,&pc);
  if(trial==14||trial==15){
   C(!status&&call.phase==5&&!call.reacted&&call.effect==0x2f&&p[0x54a]==29&&
     word(p+0x2f4)==(trial==14?0x00010001u:0x00030401u)&&word(p+0x17ac)==59&&
     !word(p+0x17a4)&&!word(p+0x17a8)&&!word(p+0x17b4)&&
     !memcmp(&before,&init->random,sizeof(before)));
   uint8_t completed[GH_EM202_BYTES];memcpy(completed,p,sizeof(completed));
   C(!gh_enemy202_hit_0020a178(&call,receiver,&player.view,1,&pc)&&
     !memcmp(completed,p,sizeof(completed))&&!memcmp(&before,&init->random,sizeof(before)));
   ++passes;
  }else if(!trial||(trial>=5&&trial<=7)||trial==13){
   C(!status&&call.phase==5&&call.reacted&&call.effect==0x2f&&
     p[0x54a]==(trial>=6?39:33)&&word(p+0x17ac)==(trial>=6?59u:53u)&&word(p+0x17a4)==20&&
     word(p+0x17a8)==20&&word(p+0x17b4)==20&&
     p[0x2f4]==1&&p[0x2f5]==3&&!p[0x2f6]&&!p[0x2f7]&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   uint8_t completed[GH_EM202_BYTES];memcpy(completed,p,sizeof(completed));
   gh_game_mt after=init->random;
   C(!gh_enemy202_hit_0020a178(&call,receiver,&player.view,1,&pc)&&
     !memcmp(completed,p,sizeof(completed))&&!memcmp(&after,&init->random,sizeof(after)));
   ++passes;
  }else{
   C(status&&!call.reacted&&p[0x54a]==(trial>=14?29:trial>=6?59:53)&&!word(p+0x17a4)&&!word(p+0x17a8)&&
     !memcmp(before_actor,p,sizeof(before_actor))&&!memcmp(&before,&init->random,sizeof(before)));
   ++rejected;
  }
 }
 pools->objects[1].owner=&sender->entry;sender->entry.published=1;
 work->room=0x102;receiver->entry.request.entry_number=16;sender->entry.request.entry_number=2;
 sh(p+0x640,16);sh(q+0x640,2);
 receiver->entry.request.appearance=0;p[0x1650]=0;
 printf("PASS registered charge Take2F: %u original damage/01:03 and retry paths; %u source/retained-Take/reaction guards\n",passes,rejected);
 return 0;
}
/* t3160 reverses t3159's direction: recoil EM00 publishes body2E to
 * the charging EM0A. The receiver's behavior1000 declines before damage/MT. */
static int registered_reverse_body_no_reaction(gh_enemy_actor *source,gh_enemy_actor *target,
 gh_game_init_state *init,gh_boot_work *work,gh_room_pools *pools)
{
 uint32_t pc=0;int original=0;
 gh_hitarea_object *body=&target->hitareas.units[0],*give=&source->hitareas.units[5];
 C(!gh_hitarea_object_create_001fe218(init,&target->entry.object.view,1,body,&original,&pc)&&original);
 target->hitareas.created[0]=1;
 C(!gh_hitarea_object_create_001fe0e8(init,&source->entry.object.view,0,give,&original,&pc)&&original);
 source->hitareas.created[5]=1;
 gh_title_player_view *owner=NULL;
 C(!gh_hitarea_object_actor(give,&owner)&&owner==&source->entry.object.view&&give->group==1);
 gh_game_title_player player={0};uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};
 C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player.view));
 uint8_t *p=target->entry.object.view.bytes,*q=source->entry.object.view.bytes;
 gh_title_player_view forged=source->entry.object.view;
 for(unsigned trial=0;trial<13;++trial){
  source->entry.request.entry_number=16;source->entry.request.appearance=0;
  sh(q+0x640,16);q[0x1650]=0;work->room=0x102;
  source->entry.published=target->entry.published=1;
  pools->objects[0].owner=&source->entry;pools->objects[1].owner=&target->entry;
  source->entry.resource.kind=target->entry.resource.kind=0x202;
  source->entry.request.flags=target->entry.request.flags=0x10000000u;
  target->entry.b.init=source->entry.b.init=init;
  target->entry.b.work=source->entry.b.work=work;
  put(q+0x2f4,0x00010301);sh(q+0x54a,33);sh(q+0x3ac,5);
  put(q+0x16d0,0x04201002);put(q+0x16d4,0x08000000);
  put(p+0x2f4,0x00031a00);sh(p+0x54a,148);sh(p+0x3ac,0x09c1);
  put(p+0x16d0,0x04301002);put(p+0x16d4,0x08000000);
  put(p+0x770,0);put(p+0x54c,0);put(p+0x17cc,0);
  put(p+0x1740,0);put(p+0x1734,0);sh(p+0x17ca,trial==1?1:0);
  const uint8_t selectors[5]={0,0,1,0,1};memcpy(p+0x17b9,selectors,5);
  put(p+0x17ac,148);put(p+0x17a4,7);put(p+0x17a8,9);put(p+0x17b4,11);
  put(body->bytes+0x40,UINT32_MAX);sh(body->bytes+0x44,0);sh(body->bytes+0x46,0x2e);
  put(body->bytes+0x4c,10);put(body->bytes+0x60,3);
  put(give->bytes+0x40,UINT32_MAX);sh(give->bytes+0x44,0);sh(give->bytes+0x46,0x2e);put(give->bytes+0x4c,10);
  C(!gh_hitarea_object_set_active_001fd668(give,1,&pc));
  C(gh_enemy_entry_model_is_registered(&source->entry.initialize.model.model)&&
    gh_enemy_entry_model_is_registered(&target->entry.initialize.model.model));
  init->hitarea_native->last_hit_actors[body->index]=&source->entry.object.view;
  if(trial==2)pools->objects[0].owner=NULL;
  if(trial==3)init->hitarea_native->last_hit_actors[body->index]=&forged;
  if(trial==4)put(p+0x16d0,0x04300002); /* no proof of the reacting branch */
  if(trial==5)put(body->bytes+0x4c,11);
  if(trial==6)source->entry.published=0;
  if(trial>=7){
   source->entry.request.entry_number=11;source->entry.request.appearance=5;
   source->entry.request.flags=0;
   sh(q+0x640,11);q[0x1650]=5;sh(q+0x54a,54);
   put(p+0x16d0,0x04301202); /* actual8908 charged receiver */
   if(trial==8)work->room=0x105;
   if(trial==9){
    sh(give->bytes+0x46,7);put(give->bytes+0x4c,99);
    C(!gh_hitarea_object_set_active_001fd668(give,0,&pc));
   }
  }
  if(trial>=10){
   put(q+0x2f4,0x00030401);sh(q+0x54a,44);
   put(body->bytes+0x4c,1);put(give->bytes+0x4c,1);
  }
  if(trial==11)put(p+0x16d0,0x04300202);
  if(trial==12)put(body->bytes+0x4c,2);
  gh_game_mt_seed_0030f2b0(&init->random,123);const gh_game_mt before=init->random;
  gh_enemy202_hit_call call={0};
  gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,target,&player.view,1,&pc);
  if(trial<2||(trial>=7&&trial<=10)){
   C(!status&&call.phase==5&&!call.reacted&&call.effect==0x2e&&
     p[0x54a]==148&&word(p+0x2f4)==0x00031a00&&
     p[0x17ca]==10&&p[0x17ca+1]==0&&
     p[0x3ac]==0xc1&&p[0x3ad]==(trial==1?8:9)&&word(p+0x16d4)==0x08000000);
   uint8_t completed[GH_EM202_BYTES];memcpy(completed,p,sizeof(completed));
   C(!gh_enemy202_hit_0020a178(&call,target,&player.view,1,&pc)&&
     !memcmp(completed,p,sizeof(completed)));
  }else C(status&&!call.reacted&&call.phase==0&&p[0x54a]==148);
  C(!memcmp(&before,&init->random,sizeof(before))&&word(p+0x17ac)==148&&
    word(p+0x17a4)==7&&word(p+0x17a8)==9&&word(p+0x17b4)==11);
 }
 pools->objects[0].owner=&source->entry;source->entry.published=1;
 source->entry.request.entry_number=16;source->entry.request.appearance=0;
 sh(q+0x640,16);q[0x1650]=0;work->room=0x102;
 puts("PASS registered reverse body2E: behavior1000 preserves HP/MT/action, normalizes SEQ/timer, retry; provenance/unproved-reaction guards");
 return 0;
}
/* A distinct t3160 receiver, not the protected EM0A above. The registered
 * recoil EM00/stamp16 supplies a retained Give2E10 to EM00/stamp11/app5.
 * Synthetic registry + real retained parameters; not a factory/replay proof. */
static int registered_stamp11_body_reaction(gh_enemy_actor *source,
 gh_game_init_state *init,gh_boot_work *work,gh_room_pools *pools)
{
 gh_enemy_actor *target=calloc(1,sizeof(*target));C(target);
 C(!bind_entry(target,init,work,pools,2,0x200,11,5));
 target->entry.request.flags=0x10000000u;
 target->entry.resource.kind=source->entry.resource.kind=0x202;
 source->entry.request.flags=0x10000000u;
 gh_hitarea_object *body=&target->hitareas.units[0],*give=&source->hitareas.units[5];
 uint32_t pc=0;int original=0;
 C(!gh_hitarea_object_create_001fe218(init,&target->entry.object.view,1,body,&original,&pc)&&original);
 target->hitareas.created[0]=1;
 C(source->hitareas.created[5]);
 gh_title_player_view *owner=NULL;
 C(!gh_hitarea_object_actor(give,&owner)&&owner==&source->entry.object.view&&give->group==1);
 gh_game_title_player player={0};uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};
 C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player.view));
 sh(player_bytes+0x2fe,0x100);
 uint8_t *p=target->entry.object.view.bytes,*q=source->entry.object.view.bytes;
 gh_actor_model *tm=&target->entry.initialize.model.model,*sm=&source->entry.initialize.model.model;
 gh_title_player_view forged=source->entry.object.view;
 unsigned passed=0,rejected=0;
 for(unsigned trial=0;trial<9;trial++){
  source->entry.published=target->entry.published=1;
  sm->native_identity=sm;tm->native_identity=tm;
  pools->objects[0].owner=&source->entry;pools->objects[2].owner=&target->entry;
  put(q+0x2f4,0x00010301);sh(q+0x54a,33);sh(q+0x3ac,5);
  put(q+0x16d0,0x04201002);put(q+0x16d4,0x08000000);
  put(q+0x17b4,20);put(q+0x17ac,53);
  put(p+0x2f4,0);sh(p+0x548,74);sh(p+0x54a,74);sh(p+0x3ac,0);
  put(p+0x16d0,0x04200402);put(p+0x16d4,0x08000000);
  put(p+0x770,0);put(p+0x54c,0);put(p+0x17cc,0);put(p+0x1740,0);put(p+0x1734,0);
  sh(p+0x17ca,0);memset(p+0x17b9,1,5);
  put(p+0x17ac,0);put(p+0x17a4,0);put(p+0x17a8,0);put(p+0x17b4,0);
  put(p+0x5b4,0);put(p+0x5b8,0);
  put(body->bytes+0x40,UINT32_MAX);sh(body->bytes+0x44,0);sh(body->bytes+0x46,0x2e);
  put(body->bytes+0x4c,10);put(body->bytes+0x60,3);
  put(give->bytes+0x40,UINT32_MAX);sh(give->bytes+0x44,0);sh(give->bytes+0x46,0x2e);put(give->bytes+0x4c,10);
  C(!gh_hitarea_object_set_active_001fd668(give,1,&pc));
  C(gh_enemy_entry_model_is_registered(tm)&&gh_enemy_entry_model_is_registered(sm));
  init->hitarea_native->last_hit_actors[body->index]=&source->entry.object.view;
  init->heat[0x10]=0;put(player_bytes+0x5fc,0);
  if(trial==1)pools->objects[0].owner=NULL;
  if(trial==2)pools->objects[2].owner=NULL;
  if(trial==3)put(body->bytes+0x4c,11);
  if(trial==4)source->entry.published=0;
  if(trial==5)target->entry.published=0;
  if(trial==6)sm->native_identity=NULL;
  if(trial==7)init->hitarea_native->last_hit_actors[body->index]=&forged;
  if(trial==8)put(body->bytes+0x40,0);
  gh_game_mt_seed_0030f2b0(&init->random,123);const gh_game_mt before=init->random;
  gh_game_mt expected=before;uint32_t cac8,stun;
  uint8_t before_receiver[GH_EM202_BYTES];memcpy(before_receiver,p,sizeof(before_receiver));
  gh_enemy202_hit_call call={0};
  gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,target,&player.view,1,&pc);
  if(!trial){
   C(!gh_game_mt_next_0030f348(&expected,&cac8));
   C(!status&&!pc&&call.phase==5&&call.reacted&&call.effect==0x2e&&
     p[0x54a]==64&&word(p+0x17ac)==74&&word(p+0x17a4)==10&&
     word(p+0x17a8)==10&&word(p+0x17b4)==10&&word(p+0x2f4)==0x00001101&&
     p[0x17ca]==10&&!p[0x17ca+1]&&!word(p+0x5b4)&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   uint8_t complete[GH_EM202_BYTES];memcpy(complete,p,sizeof(complete));
   C(!gh_enemy202_hit_0020a178(&call,target,&player.view,1,&pc)&&
     !memcmp(complete,p,sizeof(complete))&&!memcmp(&expected,&init->random,sizeof(expected)));
   /* Explicit original post-Take call, separate from CAC8. The caller
    * owns the post stage; do not invent idempotence for a standalone call. */
   C(!gh_game_mt_next_0030f348(&expected,&stun));
   C(!gh_enemy202_hit_stun_0028ed28(target,&pc)&&!pc&&
     word(p+0x5b4)==(15u<<(stun&1u))&&word(p+0x5b8)==0x42b40000&&
     p[0x54a]==64&&word(p+0x2f4)==0x00001101&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   ++passed;
  }else{
   C(status&&!call.reacted&&call.phase==0&&
     !memcmp(before_receiver,p,sizeof(before_receiver))&&!memcmp(&before,&init->random,sizeof(before)));
   ++rejected;
  }
 }
 pools->objects[0].owner=&source->entry;source->entry.published=1;sm->native_identity=sm;
 init->enemy_actors[2]=NULL;init->enemies[2*20+16]=0;
 pools->objects[2]=(gh_room_object_binding){0};
 free(p);free(target);
 printf("PASS R102 stamp11 body2E: %u HP74->64/0111, one CAC8 MT + one explicit post stun MT and retained-call retry; %u owner/model/Take negatives\n",passed,rejected);
 return 0;
}
int main(int argc,char **argv){
 C(argc==2);FILE *f=fopen(argv[1],"rb");C(f);C(!fseek(f,0,SEEK_END));long n=ftell(f);C(n>0);rewind(f);
 uint8_t *elf=malloc((size_t)n);C(elf&&fread(elf,1,(size_t)n,f)==(size_t)n);fclose(f);
 gh_enemy_actor *receiver=calloc(1,sizeof(*receiver)),*sender=calloc(1,sizeof(*sender));
 gh_game_init_state *init=calloc(1,sizeof(*init));gh_boot_work *work=calloc(1,sizeof(*work));C(receiver&&sender&&init&&work);
 gh_room_object_binding objects[3]={0};gh_room_pools pools={.initialized=1,.objects=objects,.object_slots=3,.object_capacity=3};work->room=0x102;
 C(!bind_entry(receiver,init,work,&pools,0,0x200,16,0));C(!bind_entry(sender,init,work,&pools,1,0x20a,2,5));
 receiver->entry.b.boot_elf=elf;receiver->entry.b.boot_elf_bytes=(size_t)n;
 uint32_t pc=0;int original=0;C(!gh_hitarea_objects_construct_001fde00(init,&pc));
 gh_hitarea_object *body=&receiver->hitareas.units[0];
 C(!gh_hitarea_object_create_001fe218(init,&receiver->entry.object.view,1,body,&original,&pc)&&original);
 receiver->hitareas.created[0]=1;init->hitarea_native->last_hit_actors[body->index]=&sender->entry.object.view;
 gh_game_title_player player={0};uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};
 C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player.view));
 uint8_t *p=receiver->entry.object.view.bytes,*q=sender->entry.object.view.bytes;
 unsigned passes=0,failures=0;
 for(unsigned bad=0;bad<17;bad++){
  put(p+0x2f4,0x01016900);put(p+0x16d0,0x04202402);put(p+0x16d4,0x08000000);sh(p+0x3ac,0xc0);
  sh(p+0x54a,47);sh(p+0x548,74);put(p+0x17ac,57);p[0x17bc]=1;put(p+0x104,3214677526u);
  put(p+0x760,986871808u);put(p+0x173c,1107066366u);put(p+0x54c,0x41700000);
  put(q+0x2f4,0x00031900);q[0x1650]=5;sender->entry.request.appearance=5;
  const uint32_t rp[3]={1090938764u,1025758992u,3252374438u},sp[3]={1090824762u,1025758992u,3253005738u};
  memcpy(receiver->entry.object.view.alias_f0,rp,12);memcpy(sender->entry.object.view.alias_f0,sp,12);
  put(body->bytes+0x40,UINT32_MAX);sh(body->bytes+0x44,0);sh(body->bytes+0x46,0x2e);put(body->bytes+0x4c,10);put(body->bytes+0x60,3);
  init->heat[0x10]=0;put(player_bytes+0x5fc,0);objects[1].owner=&sender->entry;
  receiver->entry.b.boot_elf=elf;receiver->entry.b.boot_elf_bytes=(size_t)n;
  receiver->entry.b.init=init;player.view.bytes=player_bytes;player.view.size=sizeof(player_bytes);
  init->hitarea_native->last_hit_actors[body->index]=&sender->entry.object.view;
  const gh_title_player_view *current_player=&player.view;
  sender->entry.initialize.model.model.native_identity=&sender->entry.initialize.model.model;
  if(bad==1){float front[3]={7.2f,0.04f,-26.97f};memcpy(sender->entry.object.view.alias_f0,front,12);}
  if(bad==2)objects[1].owner=NULL;
  if(bad==3)sender->entry.initialize.model.model.native_identity=NULL;
  if(bad==4)put(body->bytes+0x4c,11);
  if(bad==5)sh(p+0x3ac,0xc8);
  if(bad==6)put(p+0x16d4,0x08080000);
  if(bad==7)put(p+0x2f4,0x00016900);
  if(bad==8)init->heat[0x10]=1;
  if(bad==9)put(q+0x2f4,0x00021900);
  if(bad==10)sh(body->bytes+0x44,1);
  if(bad==11)put(player_bytes+0x5fc,1);
  if(bad==12)current_player=NULL;
  if(bad==13)player.view.size=0x5ff;
  if(bad==14)receiver->entry.b.boot_elf=NULL;
  if(bad==15)receiver->entry.b.init=NULL;
  if(bad==16)init->hitarea_native->last_hit_actors[body->index]=&player.view;
  gh_game_mt_seed_0030f2b0(&init->random,123);gh_game_mt expected=init->random;uint32_t draw=0;
  const gh_game_mt before=init->random;uint8_t receiver_before[GH_EM202_BYTES];memcpy(receiver_before,p,sizeof(receiver_before));
  gh_enemy202_hit_call call={.phase=2,.effect=0x2e};
  const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,receiver,current_player,1,&pc);
  if(!bad){
   C(!gh_game_mt_next_0030f348(&expected,&draw));
   C(!status&&call.phase==5&&call.reacted&&word(p+0x2f4)==0x00001101&&
     !memcmp(&expected,&init->random,sizeof(expected))&&word(p+0x17ac)==57&&p[0x54a]==47&&
     word(p+0x173c)==1107066366u&&word(p+0x54c)==0x41700000);passes++;
   uint8_t completed[GH_EM202_BYTES];memcpy(completed,p,sizeof(completed));
   C(!gh_enemy202_hit_0020a178(&call,receiver,current_player,1,&pc)&&
     !memcmp(completed,p,sizeof(completed))&&!memcmp(&expected,&init->random,sizeof(expected)));
  }else{C(status&&call.phase==2&&!call.reacted&&
     !memcmp(receiver_before,p,sizeof(receiver_before))&&!memcmp(&before,&init->random,sizeof(before)));failures++;}
 }
 printf("PASS R102 rear body: %u ordinary response, one MT and retry; %u front/owner/model/parameter/state guards\n",passes,failures);
 C(!registered_charge_take(receiver,sender,init,work,&pools,elf,(size_t)n));
 C(!registered_reverse_body_no_reaction(receiver,sender,init,work,&pools));
 C(!registered_stamp11_body_reaction(receiver,init,work,&pools));
 gh_hitarea_detach_after_pool_reset(init);free(p);free(q);free(receiver);free(sender);free(init);free(work);free(elf);return 0;
}
