/* Real ESP factories, direct original entry testing from registered emitters.
 * Missing ESP14 provider remains an honest stopped Init and native abort. */
static void r203_attack_probe_initializers(const gh_effects_frame_bindings*u,const gh_actor_model*model,unsigned*types)
{
 gh_game_mt expected=u->init->random;unsigned tried=0;
 for(unsigned i=0;i<256;i++){
  gh_effect_emitter_view v={0};if(gh_effect_create_emitter_at(u->storage.effects,i,&v)||v.actor!=&model->enemy_entry->object.view)continue;
  const unsigned type=v.record.bytes[0x133];if(type>31||(tried&(1u<<type)))continue;tried|=1u<<type;
  gh_esp_create_call call={0};C(!gh_esp_create_begin_00300e30(&call,i,v.serial));
  const gh_esp_create_bindings b={.storage=u->storage,.random=&u->init->random,.work=u->work,.policy=u->policy,.globals=u->globals,.camera=u->camera,.active_camera=u->init->active_camera,.actors=u->actors,.atan_coeff=u->atan_coeff};
  gh_effect_status status=gh_game_esp_create_00300e30(&call,&b);
  if(!v.record.bytes[0x28e]){uint32_t raw;C(!gh_game_mt_next_0030f348(&expected,&raw));}
  if(type==0x14){
   if(status!=GH_EFFECT_UNSUPPORTED||call.frontier!=0x2f1d58)fprintf(stderr,"R203 ESP14 Init status%d pc%X stage%u\n",status,call.frontier,call.stage);
   C(status==GH_EFFECT_UNSUPPORTED&&call.frontier==0x2f1d58&&call.allocated&&!call.complete);
   gh_effect_esp_view held={0};C(!gh_effect_create_esp_at(u->storage.effects,call.slot,&held)&&gh_effect_model_esp_actor_is_bound(u->storage.effects,&held));
   uint64_t esp=hash(u->storage.esp,0x100180),emitters=hash(u->storage.emitters,0x26060);
   C(gh_game_esp_create_00300e30(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x2f1d58&&esp==hash(u->storage.esp,0x100180)&&emitters==hash(u->storage.emitters,0x26060)&&!memcmp(&expected,&u->init->random,sizeof(expected)));
   C(!gh_effect_create_esp_abort_native(u->storage.effects,call.slot,call.serial));
  }else{
   if(status)fprintf(stderr,"R203 direct ESP%X Init status%d pc%X stage%u\n",type,status,call.frontier,call.stage);
   C(!status&&call.complete);gh_effect_esp_view child={0};C(!gh_effect_create_esp_at(u->storage.effects,call.slot,&child)&&child.initialized&&child.type==type&&gh_effect_attack_esp_is_bound(u->storage.effects,&child));*types|=1u<<type;
  }
  C(!memcmp(&expected,&u->init->random,sizeof(expected)));
 }
}
static void r203_attack_stop_cold(const gh_effects_frame_bindings*u,const gh_title_player_view*actor)
{
 uint32_t pc=0;unsigned slot=0;C(!gh_game_effect_release_00306200(&u->storage,actor,0,2,&pc,&slot));
 const gh_game_mt mt=u->init->random;gh_game_effects_frame fx={0};int refs=1;
 for(unsigned n=0;n<4&&refs;n++){
  gh_effect_status status=gh_game_effects_frame_update_0030f228(&fx,u);if(status)fprintf(stderr,"R203 effect stop frame%u e%d pc%X\n",n,status,fx.frontier);C(!status&&!memcmp(&mt,&u->init->random,sizeof(mt))&&!gh_effect_create_actor_has_live_refs(u->storage.effects,actor,&refs));
 }
 C(!refs);
}
