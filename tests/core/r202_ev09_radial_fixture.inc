/* Real EV09 roster and registered EST6/7/13/18. Stop requests isolate
 * radial attachments, short chains and the EL10 nested effect. */
typedef struct{gh_event_actor_factory*actors;unsigned count;int wrong;} ev09_fx_actors;
static gh_effect_status ev09_fx_actor(void*opaque,uint16_t kind,uint8_t code,const gh_title_player_view**actor,const gh_actor_model**model,uint32_t*pc)
{
 ev09_fx_actors*c=opaque;*pc=0;*actor=NULL;*model=NULL;
 for (unsigned i = 0; i < c->count; i++)
   if (c->actors[i].kind == kind && !code) {
     unsigned n = c->wrong == 1 && kind == 0x610 ? 0 : i;
     *actor = &c->actors[n].object.view;
     *model = &c->actors[c->wrong == 2 && kind == 0x610 ? 0 : n].model;
     return GH_EFFECT_OK;
   }
 return GH_EFFECT_UNSUPPORTED;
}
static uint32_t ev09_fx_clock(void*p){return ++*(uint32_t*)p;}
static int ev09_fx_empty(const uint8_t*p,unsigned words){for(unsigned i=0;i<words;i++)if(word(p+4*i))return 0;return 1;}
static void check_ev09_radial_components(gh_game_effects*effects,gh_event_actor_factory*actors,unsigned count,
 gh_boot_work*work,const gh_bundle*room,const uint8_t*elf,size_t elf_bytes,
 gh_event_actor_play*play,const gh_event_actor_play_bindings*bindings,gh_event_component_view env,const gh_event_data_prefix*data)
{
 const float old_rate=work->canonical_rate574;work->canonical_rate574=1;
 const uint32_t old_flags=word((uint8_t*)work+0x5e4);put_word((uint8_t*)work+0x5e4,0x20000000u);
 gh_game_init_state*init=calloc(1,sizeof(*init));CHECK(init);gh_game_init_state_initialize(init);gh_game_mt_seed_0030f2b0(&init->random,123);
 gh_effects_frame_globals globals={0};CHECK(!gh_effects_frame_globals_from_elf(&globals,elf,elf_bytes));
 gh_game_scene_tables scene={0};CHECK(!gh_scene_actors_0012e670(&scene,room));
 gh_camera_envelope envelope={0};uint32_t pc=0;CHECK(!gh_game_camera_envelope_from_elf(&envelope,elf,elf_bytes,&pc));
 const gh_effect_release_bindings storage={.effects=effects,.esp=effects->esp_storage,.esp_bytes=effects->esp_storage_bytes,.emitters=effects->emitter_storage,.emitter_bytes=effects->emitter_storage_bytes};
 ev09_fx_actors lookup={actors,count,0};const gh_effect_create_bindings producer={.storage=storage,.work=work,.random=&init->random,.event_actor=ev09_fx_actor,.event_actor_context=&lookup,.atan_coeff=envelope.atan_coeff};
 gh_display_state display={0};gh_game_motion_camera camera={0};
 CHECK(!gh_display_state_from_elf(&display,elf,elf_bytes)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));
 CHECK(!gh_game_motion_camera_construct_00138be8(&camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE)&&!gh_event_camera_init_play_00004bd8((gh_event_components*)data->components,init,&camera,&pc));
 const gh_camera_projection_display cd={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
 gh_game_scene_aux profile={0};uint32_t clock=0;
 const gh_effects_frame_bindings update={.storage=storage,.work=work,.init=init,.globals=&globals,.profile=&profile,.clock=ev09_fx_clock,.clock_context=&clock,.atan_coeff=envelope.atan_coeff,.actors=&scene,.camera=&camera.camera,.display=&display,.policy=GH_STATIC_BINARY32_REFERENCE};
 const unsigned cuts[]={6,13,18,7},want[]={22,17,32,4};
 for(unsigned trial=0;trial<4;trial++){
  const unsigned cut=cuts[trial];put_word(env.bytes+0x10,cut-1);put_word(env.bytes+0x14,0);
  gh_game_event_status pose=gh_event_actor_play_move_000014c8(play,bindings,&pc);if(pose)fprintf(stderr,"EV09 cut%u ActorPlay%d pc%X\n",cut,pose,pc);CHECK(!pose);
  const gh_game_mt entry_mt=init->random;gh_effect_create_call create={0};CHECK(!gh_effect_create_event_cut_begin_002fa158(&create,cut-1));
  if(!trial){
   lookup.wrong=1;CHECK(gh_game_effect_create_00306528(&create,&producer)==GH_EFFECT_UNSUPPORTED&&create.frontier==0x304db0&&create.row==2&&create.stage==1);
   const gh_game_mt before=init->random;uint8_t saved[0x26060];memcpy(saved,storage.emitters,sizeof(saved));
   CHECK(gh_game_effect_create_00306528(&create,&producer)==GH_EFFECT_UNSUPPORTED&&create.frontier==0x304db0&&!memcmp(saved,storage.emitters,sizeof(saved))&&!memcmp(&before,&init->random,sizeof(before)));
   /* Keep the EL600-for-EL610 negative above. Also reject the real
    * EL610 view paired with a different registered EL600 model, without
    * consuming RNG or modifying an emitter during the rejected retry. */
   lookup.wrong = 2;
   /* Unlike wrong=1's source-kind mismatch, this root/model mismatch
    * is rejected earlier by resolve_event_actor at297C50, before allocate.
    * Require that precise failure, its actual foreign binding, and a
    * repeated rejection with the same emitter pool and RNG state. */
   CHECK(gh_game_effect_create_00306528(&create, &producer) == GH_EFFECT_ARGUMENT &&
         create.frontier == 0x297c50 && create.row == 2 && create.stage == 1 &&
         create.event_row_actor == &actors[3].object.view && create.event_row_model == &actors[0].model &&
         create.event_row_model->root.bytes != create.event_row_actor->bytes &&
         !memcmp(saved, storage.emitters, sizeof(saved)) &&
         !memcmp(&before, &init->random, sizeof(before)));
   CHECK(gh_game_effect_create_00306528(&create, &producer) == GH_EFFECT_ARGUMENT &&
         create.frontier == 0x297c50 && create.row == 2 && create.stage == 1 &&
         create.event_row_actor == &actors[3].object.view && create.event_row_model == &actors[0].model &&
         !memcmp(saved, storage.emitters, sizeof(saved)) &&
         !memcmp(&before, &init->random, sizeof(before)));
   lookup.wrong=0;gh_effect_view group;CHECK(!gh_effect_est_at_00306030(effects,6,cut,&group));uint8_t*r=(uint8_t*)group.bytes+16+2*0x2f0;r[0x248]^=1;
   CHECK(gh_game_effect_create_00306528(&create,&producer)==GH_EFFECT_UNSUPPORTED&&create.frontier==0x304db0&&create.row==2&&!memcmp(saved,storage.emitters,sizeof(saved))&&!memcmp(&before,&init->random,sizeof(before)));r[0x248]^=1;
  }
  gh_effect_status created=gh_game_effect_create_00306528(&create,&producer);
  if(created)fprintf(stderr,"EV09 cut%u create%d pc%X row%u stage%u\n",cut,created,create.frontier,create.row,create.stage);CHECK(!created&&create.complete&&create.row==create.count);
  /* The first emitter creates the native effect owner. */
  CHECK(!gh_effect_create_bind_trail_pools(effects,actors[3].model.pools));
  gh_event_camera_cut camera_cut;gh_event_camera_track track={.apply_motion=1};
  CHECK(!gh_event_camera_cut_at(data,cut-1,&camera_cut)&&camera_cut.primary&&!gh_motion_open_mtb3(data->data,data->bytes,camera_cut.primary_offset,&track.track));
  gh_game_mt expected=entry_mt;for(unsigned i=0;i<create.count;i++)if(!create.est.bytes[16+i*0x2f0+0x28e]&&!create.est.bytes[16+i*0x2f0+0x136]){uint32_t raw;CHECK(!gh_game_mt_next_0030f348(&expected,&raw));}CHECK(!memcmp(&expected,&init->random,sizeof(expected)));
  unsigned radial=0,chains=0,nested=0;
  for(unsigned i=0;i<256;i++){
   gh_effect_emitter_view v;if(gh_effect_create_emitter_at(effects,i,&v))continue;
   if(gh_effect_event_radial_emitter_is_bound(effects,&v)){++radial;CHECK(v.actor==&actors[3].object.view&&word(v.payload+0xf0)==0x44fc98&&word(v.payload+0x110)==0x24ff+cut);
    gh_effect_emitter_view wrong=v;uint8_t copied[0x2f0];memcpy(copied,v.record.bytes,sizeof(copied));wrong.record.bytes=copied;CHECK(!gh_effect_event_radial_emitter_is_bound(effects,&wrong));wrong=v;wrong.serial++;CHECK(!gh_effect_event_radial_emitter_is_bound(effects,&wrong));effects->event_registered_41c=0;CHECK(!gh_effect_event_radial_emitter_is_bound(effects,&v));effects->event_registered_41c=1;
   }
   else if(!trial&&v.record.bytes[0x133]==0x1f)++chains;
   else if(trial==3&&v.record.bytes[0x133]==0x10)++nested;
   else { /* Original302918 stop request, before unrelated child factories. */put_word(v.payload+0x114,word(v.payload+0x114)|0x40000000u);}
  }
  CHECK(radial==(trial==3?0:2)&&chains==(trial?0:2)&&nested==(trial==3));
  unsigned born=0,seen[1024]={0},frames=0,link_steps=0,child=0,parents=0;int done=0;
  uint8_t parent_pose[64];const gh_actor_part*part24=NULL;
  if(!trial){CHECK(!gh_actor_model_part_at(&actors[3].model,24,&part24));memcpy(parent_pose,part24->bytes+0x80,64);for(unsigned col=0;col<3;col++)for(unsigned row=0;row<3;row++){float value;memcpy(&value,part24->bytes+0x80+16*col+4*row,4);value*=(float)(col+2);memcpy(part24->bytes+0x80+16*col+4*row,&value,4);}}
  for(unsigned tick=0;tick<260&&!done;tick++){
   track.frame=(float)(tick<track.track.frames?tick:track.track.frames-1);CHECK(!gh_game_motion_camera_set_001390b8(&camera,&track)&&!gh_game_motion_camera_move_00138600(&camera,init,work,&cd,&pc));
   gh_game_effects_frame frame={0};

   if(!trial&&tick==5){
    const gh_game_mt before=init->random;float clocks[2];unsigned k=0;
    for(unsigned i=0;i<256;i++){gh_effect_emitter_view v;if(!gh_effect_create_emitter_at(effects,i,&v)&&gh_effect_event_radial_emitter_is_bound(effects,&v))memcpy(clocks+k++,v.payload+0x180,4);}CHECK(k==2);
    actors[3].resource.source.generation++;gh_effect_status bad=gh_game_effects_frame_update_0030f228(&frame,&update);CHECK(bad==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x3041b8&&!memcmp(&before,&init->random,sizeof(before)));actors[3].resource.source.generation--;
    k=0;for(unsigned i=0;i<256;i++){gh_effect_emitter_view v;if(!gh_effect_create_emitter_at(effects,i,&v)&&gh_effect_event_radial_emitter_is_bound(effects,&v)){CHECK(!memcmp(clocks+k,v.payload+0x180,4));++k;}}
   }
   if(!trial&&tick==93){
    uint8_t matrix[64];memcpy(matrix,part24->bytes+0x80,64);memset(part24->bytes+0x80,0,12);const gh_game_mt before=init->random;
    CHECK(gh_game_effects_frame_update_0030f228(&frame,&update)==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x147a08&&!memcmp(&before,&init->random,sizeof(before)));
    CHECK(gh_game_effects_frame_update_0030f228(&frame,&update)==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x147a08&&!memcmp(&before,&init->random,sizeof(before)));memcpy(part24->bytes+0x80,matrix,64);
   }
   gh_effect_status moved=gh_game_effects_frame_update_0030f228(&frame,&update);
   if(moved)fprintf(stderr,"EV09 cut%u tick%u FX%d pc%X emitter%u stage%u ESP%u/%u born%u\n",cut,tick,moved,frame.frontier,frame.emitter_index,frame.emitter_stage,frame.esp_call.slot,frame.esp_call.stage,born);
   CHECK(!moved);
   for(unsigned i=0;i<1024;i++){
    gh_effect_esp_view v;if(gh_effect_create_esp_at(effects,i,&v))continue;
    if(v.type==0x1f){
     const float *points=NULL,*other=NULL;unsigned length=0;
     CHECK(!trial&&v.initialized&&gh_effect_esp_trail_is_bound(effects,&v));
     CHECK(!gh_effect_create_esp_trail_view_edges(effects,i,v.serial,&points,&other,&length));
     CHECK(length==4&&points&&!other&&v.payload[0x245]==1&&v.payload[0x246]==2);
     for(unsigned j=0;j<16;j++)CHECK(isfinite(points[j]));
     gh_effect_esp_view wrong=v;wrong.record.bytes+=4;
     CHECK(!gh_effect_esp_trail_is_bound(effects,&wrong));
     ++link_steps;
    }
    if(v.serial==seen[i])continue;
    seen[i]=v.serial;++born;
    CHECK(v.initialized&&(v.type==0||v.type==7||v.type==0x1a||v.type==0x1f||v.type==0x10));
    /* Each ESP10 starts an independently seeded nested group 1 emitter. */
    if(trial==3&&v.type==0x10){++parents;uint32_t raw;CHECK(!gh_game_mt_next_0030f348(&expected,&raw));}
    if(trial==3&&v.type==0){CHECK(v.record.bytes==create.est.bytes+16+0x2f0);++child;}
    if(!v.record.bytes[0x28e]){uint32_t raw;CHECK(!gh_game_mt_next_0030f348(&expected,&raw));}
   }
   /* The two persistent chains live until the cut sweep. The other
    * six radial rows have already naturally finished by frame 185. */
   if((!trial&&tick==185)||(trial==3&&tick==4)){unsigned next=0;CHECK(!gh_game_effect_sweep_003062a8(&storage,&next,6,-1,0,&pc));}
   CHECK(!memcmp(&expected,&init->random,sizeof(expected)));frames=tick+1;
   if(!trial&&tick==92)for(unsigned i=0;i<256;i++){gh_effect_emitter_view v;if(!gh_effect_create_emitter_at(effects,i,&v)&&gh_effect_event_radial_emitter_is_bound(effects,&v))for(unsigned col=0;col<3;col++){float basis[3];memcpy(basis,v.payload+0xb0+16*col,12);CHECK(fabsf(basis[0]*basis[0]+basis[1]*basis[1]+basis[2]*basis[2]-1)<.00001f);}}
   done=ev09_fx_empty(storage.emitters+0x26000,8)&&ev09_fx_empty(storage.esp+0x100000,32);
  }
  fprintf(stderr,"EV09 effects cut%u born%u expected%u done%d frames%u\n",cut,born,want[trial],done,frames);CHECK(done&&born==want[trial]);CHECK((trial||link_steps>2)&&parents==(trial==3?2u:0u)&&child==parents);if(!trial)memcpy(part24->bytes+0x80,parent_pose,64);
 }
 CHECK(!gh_effect_create_begin_native_shutdown(effects));gh_effect_create_forget_on_owner_destroy(effects);
 CHECK(!gh_scene_actors_reset_0012e800(&scene));free(init);work->canonical_rate574=old_rate;put_word((uint8_t*)work+0x5e4,old_flags);
 puts("PASS EV09 real radial particles, EL3B/EL30 four-point chains, EL10 nested sprite and cut sweeps");
}
