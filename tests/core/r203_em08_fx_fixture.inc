/* Complete the actual first chase batch on MD1 and exercise the same
 * ESP0/1A factories and original mode2 drain used by the EM0B owner. */
static void verify_r203_em08_first_batch(gh_enemy_actor*e,const gh_enemy_actor_bindings*b,
 gh_title_player_view*player,const void*elf,size_t elf_size,gh_game_mt*expected,const gh_enemy202_move*move)
{
 gh_actor_model*model=&e->entry.initialize.model.model;uint8_t*p=e->entry.object.view.bytes;
 gh_game_effects*effects=b->entry.effects;gh_game_init_state*init=b->entry.init;
 C(move->original_returned&&move->death_effect_cursor==2&&move->death_effect_create.complete&&
   move->death_effect_create.request.bank==0x58&&move->death_effect_create.request.index==0x23&&p[0x2f6]==3);
 gh_effect_release_bindings storage={effects,effects->esp_storage,effects->emitter_storage,effects->esp_storage_bytes,effects->emitter_storage_bytes,gh_effect_create_actor_match,effects};
 unsigned counts[2]={0},slots[4],count=0;uint32_t serials[4];
 for(unsigned i=0;i<256;i++){
  gh_effect_emitter_view v={0};if(gh_effect_create_emitter_at(effects,i,&v)||v.actor!=&e->entry.object.view)continue;
  const uint32_t tag=word(v.payload+0x18c);if(tag!=0x000c0063u&&tag!=0x00230058u)continue;
  C(count<4&&gh_effect_em00_attack_emitter_is_bound(&v)&&v.model==model);slots[count]=i;serials[count++]=v.serial;counts[tag==0x00230058u]++;
  if(!v.record.bytes[0x28e]){uint32_t raw;C(!gh_game_mt_next_0030f348(expected,&raw));}
 }
 C(count==4&&counts[0]==3&&counts[1]==1&&!memcmp(expected,&init->random,sizeof(*expected)));
 const uint32_t state=word(p+0x2f4),hp=word(p+0x548);put(p+0x2f4,0);put(p+0x548,hp&65535u);
 for(unsigned i=0;i<4;i++){
  gh_effect_emitter_view v={0};C(!gh_effect_create_emitter_at(effects,slots[i],&v)&&v.serial==serials[i]&&gh_effect_em00_attack_emitter_is_bound(&v));
  const uint8_t*resource=e->entry.resource.bytes;e->entry.resource.bytes=resource+16;C(!gh_effect_em00_attack_emitter_is_bound(&v));e->entry.resource.bytes=resource;
  C(gh_effect_em00_attack_emitter_is_bound(&v));
 }
 gh_game_pl_camera camera={0};gh_game_camera*prior=init->active_camera;uint32_t pc=0;
 C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=camera.identity;
 float from[3],target[3];memcpy(target,e->entry.object.view.alias_f0,12);for(unsigned k=0;k<3;k++)from[k]=target[k];from[1]+=2;from[2]+=5;
 memcpy(camera.fields+0x200,from,12);memcpy(camera.fields+0x210,target,12);
 gh_effects_frame_globals*globals=&r203_test_fx_globals;gh_display_state display={0};gh_game_scene_aux profile={0};uint32_t clock=0;
 C(globals->initialized&&!gh_display_state_from_elf(&display,elf,elf_size)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));
 const gh_camera_projection_display screen={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};C(!gh_game_camera_project_00138740(&camera,&screen,&pc));
 gh_effects_frame_bindings update={.storage=storage,.work=b->entry.work,.init=init,.current_player=player,.globals=globals,.profile=&profile,
   .clock=r203_evade_clock,.clock_context=&clock,.atan_coeff=b->atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.actors=b->actors,.camera=&camera,.display=&display};
 unsigned types=0;
 for(unsigned i=0;i<4;i++){
  gh_effect_emitter_view v={0};C(!gh_effect_create_emitter_at(effects,slots[i],&v));gh_esp_create_call call={0};C(!gh_esp_create_begin_00300e30(&call,slots[i],v.serial));
  gh_esp_create_bindings create={.storage=storage,.random=&init->random,.work=b->entry.work,.policy=GH_STATIC_BINARY32_REFERENCE,.globals=globals,.camera=&camera,
    .active_camera=init->active_camera,.actors=b->actors,.atan_coeff=b->atan_coeff};
  const gh_effect_status result=gh_game_esp_create_00300e30(&call,&create);if(result)fprintf(stderr,"EM08 batch ESP%u e%d pc%X\n",v.record.bytes[0x133],result,call.frontier);
  C(!result&&call.complete);gh_effect_esp_view child={0};C(!gh_effect_create_esp_at(effects,call.slot,&child)&&child.initialized&&gh_effect_attack_esp_is_bound(effects,&child));types|=1u<<child.type;
  if(!v.record.bytes[0x28e]){uint32_t raw;C(!gh_game_mt_next_0030f348(expected,&raw));}
  C(!memcmp(expected,&init->random,sizeof(*expected)));
 }
 C((types&((1u<<0)|(1u<<0x12)|(1u<<0x1a)))==((1u<<0)|(1u<<0x12)|(1u<<0x1a)));
 /* The wind-up also owns original kind5 pressure emitters. Retire that
  * independent native lane before asserting a draw-free batch drain. */
 unsigned released=0;C(!gh_game_effect_release_00306200(&storage,&e->entry.object.view,5,2,&pc,&released));
 C(!gh_game_effect_release_00306200(&storage,&e->entry.object.view,0,2,&pc,&released));
 uint32_t known[1024]={0};for(unsigned i=0;i<1024;i++){gh_effect_esp_view v={0};if(!gh_effect_create_esp_at(effects,i,&v))known[i]=v.serial;}
 gh_game_effects_frame frame={0};unsigned age=0,births=0;int refs=1;
 for(;age<180&&refs;age++){
  const gh_effect_status result=gh_game_effects_frame_update_0030f228(&frame,&update);
  if(result)fprintf(stderr,"EM08 batch drain age%u e%d pc%X\n",age,result,frame.frontier);C(!result);
  for(unsigned i=0;i<1024;i++){gh_effect_esp_view v={0};if(!gh_effect_create_esp_at(effects,i,&v)&&known[i]!=v.serial){known[i]=v.serial;births++;if(!v.record.bytes[0x28e]){uint32_t raw;C(!gh_game_mt_next_0030f348(expected,&raw));}}}
  C(!memcmp(expected,&init->random,sizeof(*expected))&&!gh_effect_create_actor_has_live_refs(effects,&e->entry.object.view,&refs));
 }
 if(refs){for(unsigned i=0;i<256;i++){gh_effect_emitter_view v={0};if(!gh_effect_create_emitter_at(effects,i,&v)&&v.actor==&e->entry.object.view)fprintf(stderr,"EM08 remains E%u tag%X kind%X flags%X\n",i,word(v.payload+0x18c),word(v.payload+0x110),word(v.payload+0x114));}}
 C(!refs);fprintf(stderr,"EM08 batch retired age%u companionBirths%u\n",age,births);
 put(p+0x548,hp);put(p+0x2f4,state);init->active_camera=prior;
 puts("PASS EM08 real63:C+58:23 firstbatch:4 emitters/ESP00+12+1A realInit/exact birth MT/HP0+replacedAI lifetime/resource drift denial/native mode2 drain");
}
