#pragma clang diagnostic push
#pragma clang diagnostic error "-Wshadow"
#include "r203_esp02_trans_fixture.inc"
/* Original ESP02 integration/query from an actual registered EST63 row.
 * Every mutation negative restores the same native owner; no forged slots. */
static void verify_r203_esp02_move(const gh_effects_frame_bindings*frame,const gh_actor_model*model)
{
 gh_game_effects*effects=frame->storage.effects;unsigned source=256;gh_effect_emitter_view emitter={0};
 for(unsigned index=0;index<256;index++)if(!gh_effect_create_emitter_at(effects,index,&emitter)&&emitter.actor==&model->enemy_entry->object.view&&emitter.record.bytes[0x133]==2){source=index;break;}
 C(source<256&&!emitter.record.bytes[0xbf]&&word(emitter.record.bytes+0x16c)==2&&!word(emitter.record.bytes+0x170));
 const gh_game_mt before=frame->init->random;gh_esp_create_call creation={0};C(!gh_esp_create_begin_00300e30(&creation,source,emitter.serial));
 const gh_esp_create_bindings create={.storage=frame->storage,.random=&frame->init->random,.work=frame->work,.policy=frame->policy,.globals=frame->globals,.camera=frame->camera,.active_camera=frame->init->active_camera,.atan_coeff=frame->atan_coeff};
 C(!gh_game_esp_create_00300e30(&creation,&create)&&creation.complete);gh_effect_esp_view view={0};C(!gh_effect_create_esp_at(effects,creation.slot,&view)&&view.type==2&&view.initialized&&view.parent_emitter==(int32_t)source);
 const gh_esp_update_bindings update={.storage=frame->storage,.work=frame->work,.globals=frame->globals,.atan_coeff=frame->atan_coeff,.policy=frame->policy,.random=&frame->init->random,.camera=frame->camera,.active_camera=frame->init->active_camera,.display=frame->display};
 uint8_t*payload=view.payload;
 for(unsigned bad=0;bad<4;bad++){
  const uint32_t mode=word(payload+0x2c4),response=word(payload+0x2c8),flags=word(payload+0x2cc);const uint8_t option=payload[0x2d4];
  if(!bad)put(payload+0x2c4,0);if(bad==1)put(payload+0x2c8,1);if(bad==2)payload[0x2d4]=1;if(bad==3)put(payload+0x2cc,8);
  const uint64_t frozen=hash(frame->storage.esp,0x100180);gh_esp_update_call refused={0};
  C(gh_game_esp_update_002fbed0(&refused,&update,creation.slot,creation.serial)==GH_EFFECT_UNSUPPORTED&&refused.frontier==0x2e2800&&!refused.identity&&frozen==hash(frame->storage.esp,0x100180)&&!memcmp(&before,&frame->init->random,sizeof(before)));
  put(payload+0x2c4,mode);put(payload+0x2c8,response);put(payload+0x2cc,flags);payload[0x2d4]=option;
 }
 gh_esp_update_call pending={0};
 C(gh_game_esp_update_002fbed0(&pending,&update,creation.slot,creation.serial)==GH_EFFECT_UNSUPPORTED&&pending.frontier==0x131e10&&pending.stage==16&&pending.esp02_stage==2);
 C(!gh_effect_create_esp_at(effects,creation.slot,&view)&&view.parent_emitter==-1&&pending.detach.complete&&(word(payload+0x224)&0xffffu)==1);
 for(unsigned axis=0;axis<3;axis++){volatile float previous=pending.esp02_to[axis]-field(payload+0x124+4*axis);C(!memcmp(pending.esp02_from+axis,(const void*)&previous,4));}
 const uint64_t frozen_esp=hash(frame->storage.esp,0x100180),frozen_emitters=hash(frame->storage.emitters,0x26060);
 C(gh_game_esp_update_002fbed0(&pending,&update,creation.slot,creation.serial)==GH_EFFECT_UNSUPPORTED&&pending.frontier==0x131e10&&frozen_esp==hash(frame->storage.esp,0x100180)&&frozen_emitters==hash(frame->storage.emitters,0x26060)&&!memcmp(&before,&frame->init->random,sizeof(before)));
 gh_enemy_entry*entry=(gh_enemy_entry*)model->enemy_entry;entry->resource.source.generation++;
 C(gh_game_esp_update_002fbed0(&pending,&update,creation.slot,creation.serial)==GH_EFFECT_UNSUPPORTED&&pending.frontier==0x2e2800&&frozen_esp==hash(frame->storage.esp,0x100180)&&!memcmp(&before,&frame->init->random,sizeof(before)));entry->resource.source.generation--;
 C(frame->actors&&frame->actors->akg.bytes&&frame->actors->actors_ready&&!gh_effect_create_bind_frame_actors(effects,frame->actors));
 gh_game_scene_tables replacement=*frame->actors;C(gh_effect_create_bind_frame_actors(effects,&replacement)==GH_EFFECT_ARGUMENT);
 gh_effect_status status=gh_game_esp_update_002fbed0(&pending,&update,creation.slot,creation.serial);if(status)fprintf(stderr,"ESP02 missing geometry resumed status%d pc%X stage%u/%u\n",status,pending.frontier,pending.stage,pending.esp02_stage);
 C(!status&&pending.complete&&pending.esp02_stage==6&&!pending.esp02_hit&&!memcmp(&before,&frame->init->random,sizeof(before)));
 C(frame->actors->ray.mask174==3&&frame->actors->ray.flags178==0x24&&!frame->actors->ray.hit_kind180);
 verify_r203_esp02_draw(frame,model,creation.slot,creation.serial);
 unsigned misses=1,hits=0,age=1;
 for(;age<100;age++){
  gh_esp_update_call next={0};status=gh_game_esp_update_002fbed0(&next,&update,creation.slot,creation.serial);if(status)fprintf(stderr,"ESP02 native age%u e%d pc%X phase%u\n",age,status,next.frontier,next.esp02_stage);C(!status&&next.complete&&!memcmp(&before,&frame->init->random,sizeof(before)));
  if(next.esp02_hit){
   C(next.retired&&!memcmp(payload+0x40,next.esp02_from,12)&&
    (word(frame->storage.esp+0x100080+(creation.slot>>5)*4)&(UINT32_C(0x80000000)>>(creation.slot&31))));
   C(!gh_effect_create_esp_at(effects,creation.slot,&view)&&view.parent_emitter==-1&&view.emitter_slot==source&&view.emitter_serial==emitter.serial);hits++;break;
  }
  if(next.retired)break;misses++;
 }
 C(misses>1&&hits==1);fprintf(stderr,"PASS ESP02 trueR203 miss%u thenhit age%u/mask3flags24/nativeDetach/hitNormalOffset/nativePause/mainMT0/missinggeometry+mode+generation retries\n",misses,age);
}

/* Use the already genuine13-emitter melee producer and each retained ESP02,
 * without replaying admission or inventing an EST row. */
static void verify_r203_esp02_melee_samples(const gh_effects_frame_bindings*frame,const gh_actor_model*model,unsigned member)
{
 gh_game_effects*effects=frame->storage.effects;const gh_game_mt before=frame->init->random;
 const gh_esp_update_bindings bindings={.storage=frame->storage,.work=frame->work,.globals=frame->globals,.atan_coeff=frame->atan_coeff,.policy=frame->policy,.random=&frame->init->random,.camera=frame->camera,.active_camera=frame->init->active_camera,.display=frame->display};
 unsigned samples=0,misses=0,hits=0;
 for(unsigned slot=0;slot<1024;slot++){
  gh_effect_esp_view particle={0};if(gh_effect_create_esp_at(effects,slot,&particle)||particle.actor!=&model->enemy_entry->object.view||particle.type!=2)continue;
  C(particle.initialized&&gh_effect_attack_esp_is_bound(effects,&particle)&&word(particle.payload+0x2c4)==2&&!word(particle.payload+0x2c8));samples++;
  for(unsigned age=0;age<32;age++){
   gh_esp_update_call call={0};gh_effect_status status=gh_game_esp_update_002fbed0(&call,&bindings,slot,particle.serial);
   if(status)fprintf(stderr,"ESP02 melee%u slot%u age%u status%d pc%X\n",member,slot,age,status,call.frontier);
   C(!status&&call.complete&&!memcmp(&before,&frame->init->random,sizeof(before)));
   if(call.esp02_stage){C(frame->actors->ray.mask174==3&&frame->actors->ray.flags178==0x24);if(call.esp02_hit){C(call.retired&&!memcmp(particle.payload+0x40,call.esp02_from,12));hits++;break;}misses++;}
   if(call.retired)break;
  }
 }
 if(!(samples&&hits))fprintf(stderr,"ESP02 melee%u samples%u miss%u hit%u\n",member,samples,misses,hits);
 C(samples&&hits);fprintf(stderr,"PASS ESP02 true melee63:%u nativeSamples%u airMiss%u collisionPause%u mainMT0\n",member,samples,misses,hits);
}

#pragma clang diagnostic pop
