/* Genuine EMS EM0A resource, PL00 collision ledger and authored deflect C1.
 * Sound callback checks the consumer/retry contract; no PCM claim. */
typedef struct {const gh_enemy_entry *entry;unsigned calls;int blocked;} em0a_deflect_probe;
static gh_actor_motion_status em0a_deflect_sound(void *context,const gh_motion_sound_request *r,uint32_t *handle,uint32_t *pc)
{
 em0a_deflect_probe *p=context;
 CHECK(r->model==&p->entry->initialize.model.model&&r->actor==&p->entry->object.view&&r->bank==0&&r->program==0xf6);
 ++p->calls;*handle=0;*pc=p->blocked?0x2cba48:0;
 return p->blocked?GH_ACTOR_MOTION_CALLEE:GH_ACTOR_MOTION_OK;
}
static int verify_registered_em0a_deflect(gh_enemy_ems *owner,const gh_enemy_actor_bindings *b,
 const uint8_t *elf,size_t elf_size,const gh_effect_create_bindings *effects,const void *core,size_t core_size,const gh_bundle *room)
{
 gh_game_effects *fx=calloc(1,sizeof(*fx));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);CHECK(fx&&esp&&emit);
 CHECK(!gh_game_effects_initialize_00305a68(fx,esp,0x100180,emit,0x26060,core,core_size,room));
 gh_effect_create_bindings private_effects=*effects;private_effects.storage=(gh_effect_release_bindings){.effects=fx,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060};effects=&private_effects;
 gh_game_title_player *actor=NULL;uint32_t handle,pc=0;gh_enemy_ems_live live={0};
 CHECK(!gh_enemy_manager_get_00290868(b->entry.init,0,&actor)&&actor&&
  !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;gh_actor_motion *motion=&enemy->motion.motion;
 uint8_t *a=actor->view.bytes,*saved=malloc(actor->view.size);CHECK(saved);memcpy(saved,a,actor->view.size);
 const gh_actor_motion saved_motion=*motion;const gh_object_view resource=entry->resource;
 gh_game_init_state *init=entry->b.init;gh_title_player_view *old_source=init->hitarea_native->last_hit_actors[enemy->hitareas.units[0].index];gh_game_init_state *saved_init=malloc(sizeof(*init));CHECK(saved_init);*saved_init=*init;
 const gh_core_save_view old_save=entry->b.save,old_actor_save=enemy->b.entry.save;
 uint8_t save[GH_CORE_SAVE_BYTES]={0};entry->b.save=enemy->b.entry.save=(gh_core_save_view){save,sizeof(save)};
 const void *old_elf=entry->b.boot_elf;const size_t old_elf_size=entry->b.boot_elf_bytes;entry->b.boot_elf=elf;entry->b.boot_elf_bytes=elf_size;
 gh_hitarea_object *body=&enemy->hitareas.units[0],*give=&enemy->hitareas.units[3];
 uint8_t old_body[0x70],old_give[0x70];CHECK(body->size<=sizeof(old_body)&&give->size<=sizeof(old_give));memcpy(old_body,body->bytes,body->size);memcpy(old_give,give->bytes,give->size);
 _Alignas(16) uint8_t pb[GH_TITLE_PLAYER_BYTES]={0};gh_game_title_player player={0};
 CHECK(!gh_title_player_construct_00107e40(pb,sizeof(pb),&player.view));memcpy(pb+0x2fe,&(uint16_t){0x100},2);tf_put(pb+0x548,0x00640064);
 memcpy(player.view.alias_f0,actor->view.alias_f0,16);
 const uint8_t *record,*center;gh_collision_pair_shape shape;CHECK(!gh_hitarea_node_at(body,0,&record,&shape)&&!gh_collision_pair_shape_position(&shape,&center));
 const uint8_t *give_record;gh_collision_pair_shape give_shape;CHECK(!gh_hitarea_node_at(give,0,&give_record,&give_shape));
 const uint8_t *scalar_record=give_shape.record+0xe0;const uint32_t old_scalar=word(scalar_record+(word(scalar_record)==0?0x110:0x114));
 float matrix[16];memcpy(matrix,b->shapes.math->identity,64);memcpy(matrix+12,center,12);const uint32_t zero[3]={0};int present,index;
 gh_hitarea_object contact={0};CHECK(!gh_hitarea_object_create_001fe0e8(init,&player.view,0,&contact,&present,&pc)&&present&&
  !gh_hitarea_object_set_excluded_actor(&contact,&player.view)&&!gh_hitarea_add_sphere_001fdaf0(&contact,&b->shapes,(uint8_t*)matrix,zero,0x3f000000,&index,&pc));
 tf_put(contact.bytes+0x44,0x00070064);tf_put(contact.bytes+0x4c,4);tf_put(a+0x54c,0);tf_put(a+0x250,word(a+0x250)&~0x8000u);
 uint32_t pause[2];CHECK(!gh_hitarea_pause_words_from_elf(elf,elf_size,pause));gh_hitarea_frame ledger={0};const gh_hitarea_frame_bindings lb={b->actors,elf,elf_size,&player.view,pause};
 CHECK(!gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&!gh_hitarea_frame_resume_bound_001fdfd8(init,entry->b.work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&pc));
 const gh_title_player_view *source=NULL;CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player.view);
 uint8_t packet[0x70];memcpy(packet,body->bytes,body->size);
 em0a_deflect_probe cue={.entry=entry,.blocked=1};motion->b.sound=em0a_deflect_sound;motion->b.sound_context=&cue;
 for(unsigned mirror=0;mirror<2;++mirror){
  memcpy(a,saved,actor->view.size);memcpy(body->bytes,packet,body->size);tf_put(a+0x2f4,0x6f00);a[0x17c3]=(uint8_t)mirror;a[0x2b4]=(uint8_t)(mirror?0:5);
  tf_put(a+0x6ec,0);tf_put(a+0x6f0,0);tf_put(a+0x708,0);tf_put(a+0x5a8,0x3f800000);tf_put(a+0x1704,0x7fc00000);
  tf_put(a+0x16d0,0x04200402);tf_put(a+0x16d4,0x08000000);memset(a+0x3ac,0,4);cue.blocked=1;
  gh_game_mt_seed_0030f2b0(&init->random,7);gh_game_mt original=init->random;
  if(!mirror){gh_effect_view impact;CHECK(!gh_effect_est_at_00306030(fx,0x58,0x11,&impact)&&impact.size>=16);
   const uint32_t rows=word(impact.bytes+4);CHECK(rows&&rows<=(impact.size-16)/0x2f0);uint32_t draw;
   for(unsigned i=0;i<rows;++i)if(!impact.bytes[16+i*0x2f0+0x28e])CHECK(!gh_game_mt_next_0030f348(&original,&draw));
  }
  gh_enemy202_move call={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x23d7d0,.impact_bindings=*effects};
  CHECK(gh_enemy202_move_00208be0(&call,enemy,&player.view,elf,elf_size)&&call.frontier==0x2cba48&&call.substate67_stage==103&&
   motion->original_call.complete&&motion->original_call.release_previous&&!motion->original_call.start_frame_bits&&motion->original_call.blend_frames==1&&
   motion->motion.offset==word(resource.bytes+0xb64)&&motion->sequence_offset==word(resource.bytes+0xb68)&&motion->flags==2u*mirror&&!memcmp(&original,&init->random,sizeof(original)));
  uint8_t *paused=malloc(actor->view.size);CHECK(paused);memcpy(paused,a,actor->view.size);
  CHECK(gh_enemy202_move_00208be0(&call,enemy,&player.view,elf,elf_size)&&call.frontier==0x2cba48&&!memcmp(paused,a,actor->view.size)&&!memcmp(&original,&init->random,sizeof(original)));
  free(paused);cue.blocked=0;
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&call,enemy,&player.view,elf,elf_size);
  CHECK(status&&call.frontier==0x26ea50&&call.substate67_stage==5&&a[0x2f6]==1&&word(a+0x5f0)==9&&
   death_half(give->bytes+0x46)==0x49&&!word(give->bytes+0x4c)&&word(give->bytes+0x40)==UINT32_MAX&&!death_half(give->bytes+0x44)&&!memcmp(&original,&init->random,sizeof(original)));
  const gh_actor_motion bound=*motion;
  uint8_t *phase1=malloc(actor->view.size);CHECK(phase1);memcpy(phase1,a,actor->view.size);
  for(unsigned bad=0;bad<10;++bad){
   memcpy(a,phase1,actor->view.size);*motion=bound;entry->resource=resource;enemy->timers.room_weapon_handle=0;
   if(bad==0)entry->resource.file_extent_known=0;if(bad==1)motion->b.resource=NULL;if(bad==2)motion->b.borrowed_resource_handle=1;
   if(bad==3)motion->original_call.release_previous=0;if(bad==4)motion->original_call.blend_frames=2;
   if(bad==5)motion->sequence_offset++;if(bad==6)a[0x2f7]=1;if(bad==7)a[0x2f6]=2;
   if(bad==8)tf_put(a+0x6ec,1);if(bad==9)enemy->timers.room_weapon_handle=1;
   uint8_t *before=malloc(actor->view.size);CHECK(before);memcpy(before,a,actor->view.size);
   gh_enemy202_move denied={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x23d7d0};
   gh_actor_motion_status refusal=gh_enemy202_move_00208be0(&denied,enemy,&player.view,elf,elf_size);
   fprintf(stderr,"EM0A_DEFLECT_DENY bad%u status%u pc%X stage%u unchanged%d MT%d\n",bad,refusal,denied.frontier,denied.substate67_stage,!memcmp(before,a,actor->view.size),!memcmp(&original,&init->random,sizeof(original)));
   CHECK(refusal&&!denied.substate67_stage&&
    !memcmp(before,a,actor->view.size)&&!memcmp(&original,&init->random,sizeof(original)));free(before);
  }
  enemy->timers.room_weapon_handle=0;entry->resource=resource;*motion=bound;
  for(unsigned vector=0;vector<5;++vector){
   memcpy(a,phase1,actor->view.size);tf_put(a+0x2f4,0x00016f00);tf_put(a+0x16d0,0x04200402);tf_put(a+0x16d4,0x08000000);
   tf_put(a+0x760,0);a[0x17b9]=0;tf_put(a+0x618,vector?0x40833333:0x40800000);tf_put(a+0x1704,0x7fc00000);
   unsigned selected=vector==0?0x4500:vector==2||vector==4?0x4b00:0x1500;
   if(vector==4){float xyz[3];memcpy(xyz,actor->view.alias_f0,12);xyz[1]+=.2f;memcpy(player.view.alias_f0,xyz,12);selected=0x1500;}
   else memcpy(player.view.alias_f0,actor->view.alias_f0,12);
   gh_game_mt expected={0};uint32_t first=0,second=0;int found=0;
   for(unsigned seed=0;seed<1024;++seed){gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
    CHECK(!gh_game_mt_next_0030f348(&expected,&first));if((!(first&3u))!=(vector<=2))continue;
    if(vector){CHECK(!gh_game_mt_next_0030f348(&expected,&second));if((!(second&7u))!=(vector==2||vector==4))continue;}
    found=1;break;
   }CHECK(found);
   call=(gh_enemy202_move){.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x23d7d0,.substate67_stage=107,.impact_bindings=*effects};
   status=gh_enemy202_move_00208be0(&call,enemy,&player.view,elf,elf_size);
   fprintf(stderr,"EM0A_DEFLECT mirror%u vector%u status%u pc%X stage%u state%X MT%u/%u\n",mirror,vector,status,call.frontier,call.substate67_stage,word(a+0x2f4),init->random.index,expected.index);
   CHECK(status&&call.frontier==0x26ea50&&call.substate67_stage==5&&word(a+0x2f4)==selected&&death_half(a+0x17ca)==30&&!word(a+0x16dc)&&!memcmp(&expected,&init->random,sizeof(expected)));
   uint8_t *before=malloc(actor->view.size);CHECK(before);memcpy(before,a,actor->view.size);
   CHECK(gh_enemy202_move_00208be0(&call,enemy,&player.view,elf,elf_size)&&call.frontier==0x26ea50&&
    !memcmp(before,a,actor->view.size)&&!memcmp(&expected,&init->random,sizeof(expected)));free(before);
  }
  free(phase1);
 }
 CHECK(!gh_hitarea_shapes_abort_object(&contact,&pc)&&!gh_hitarea_object_release_empty_001fe278(&contact,&pc)&&!gh_hitarea_forget_actor_native(init,&player.view));
 gh_effect_create_forget_on_owner_destroy(fx);free(emit);free(esp);free(fx);
 *motion=saved_motion;entry->resource=resource;entry->b.save=old_save;enemy->b.entry.save=old_actor_save;entry->b.boot_elf=old_elf;entry->b.boot_elf_bytes=old_elf_size;
 memcpy(a,saved,actor->view.size);memcpy(body->bytes,old_body,body->size);memcpy(give->bytes,old_give,give->size);CHECK(!gh_hitarea_object_set_node_scalar_001fd7b0(give,(int16_t)death_half(a+0x684),old_scalar,&pc));init->hitarea_native->last_hit_actors[body->index]=old_source;*init=*saved_init;free(saved_init);free(saved);
 puts("PASS registered EM0A deflect: real PL00 ledger, b64 C1 mirrors, real positioned58:11 Impact/EST MT, F6 exact-once retry, Give49/turn, ten identity refuses and forced45/fallback15/4B/height ordered MT");
 return 0;
}
