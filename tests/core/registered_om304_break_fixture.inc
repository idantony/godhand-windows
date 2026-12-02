typedef struct {unsigned effects,sounds,collisions;uint64_t key;} om304_break_probe;
static gh_object_step_status om304_break_effect(void *context,const gh_actor_model *model,
 const uint32_t position[3],uint32_t yaw,uint32_t *frontier)
{
 om304_break_probe *probe=context;C(gh_om304_break_factory(model)&&position&&!yaw);
 if(++probe->effects==1){*frontier=0x306838;return GH_OBJSTEP_CALLEE;}
 return GH_OBJSTEP_OK;
}
static gh_actor_motion_status om304_break_sound(void *context,const gh_motion_sound_request *request,
 uint32_t *handle,uint32_t *frontier)
{
 om304_break_probe *probe=context;
 C(request->bank==2&&!request->program&&gh_om304_break_factory(request->model));*handle=0;
 if(++probe->sounds==1){*frontier=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 return GH_ACTOR_MOTION_OK;
}
static gh_object_step_status om304_break_collision(void *context,uint64_t key,uint32_t *frontier)
{
 om304_break_probe *probe=context;C(key==probe->key);
 if(++probe->collisions==1){*frontier=0x1331b8;return GH_OBJSTEP_CALLEE;}
 return GH_OBJSTEP_OK;
}
static void check_registered_om304_break(gh_om_factory *factory,gh_om_object *object,
 gh_boot_work *work,gh_game_init_state *init,const uint8_t *elf,size_t elf_bytes)
{
 gh_om304_state *state=(gh_om304_state *)object->initialization;
 gh_actor_model *model=&state->common.model;uint8_t *raw=object->view.bytes;
 C(!gh_om304_break_factory(model));raw[0x2f4]=2;
 C(gh_om304_break_factory(model)==factory);
 const int16_t old_room=work->room;
 work->room=0x101;C(gh_om304_break_factory(model)==factory);work->room=0x100;
 gh_actor_model copy=*model;C(!gh_om304_break_factory(&copy));
 const uint32_t table=w(raw+0x214);const gh_om_placement_record source=object->source;
 const size_t size=object->view.size;uint8_t *segments=state->segments;
 for(unsigned bad=0;bad<11;++bad){
  switch(bad){
   case 0:model->native_identity=NULL;break;
   case 1:object->registered=0;break;
   case 2:object->stage=6;break;
   case 3:object->source.bytes=NULL;break;
   case 4:object->runtime_created=1;break;
   case 5:object->source.type=0x305;break;
   case 6:object->view.size--;break;
   case 7:memcpy(raw+0x214,&(const uint32_t){0x423230},4);break;
   case 8:raw[0x2f4]=1;break;
   case 9:state->segments++;break;
   case 10:model->parts_ready=0;break;
  }
  C(!gh_om304_break_factory(model));
  model->native_identity=model;object->registered=1;object->stage=7;object->source=source;
  object->runtime_created=0;object->view.size=size;memcpy(raw+0x214,&table,4);
  raw[0x2f4]=2;state->segments=segments;model->parts_ready=1;
 }
 C(w(raw+0x560)==0xffff); /* Original unconfigured304 does not draw loot. */
 gh_camera_envelope envelope={0};uint32_t frontier=0;
 C(!gh_game_camera_envelope_from_elf(&envelope,elf,elf_bytes,&frontier));
 gh_game_collision_solids solids={0};const float rate=1;
 om304_break_probe probe={.key=(uint64_t)w(raw+0x544)<<32|w(raw+0x540)};
 gh_om_frame_runtime runtime={.init=init,.canonical_rate=&rate,.solids=&solids,.context=&probe,
  .break_effect=om304_break_effect,.break_sound=om304_break_sound,.break_collision=om304_break_collision,
  .fragment_atan_coeff=envelope.atan_coeff};
 gh_object_opacity_environment environment={.init=init};gh_om_frame_state frame={0};
 C(!gh_om_frame_bind_runtime(&frame,&runtime)&&!gh_om_frame_bind_environment(&frame,&environment));
 const gh_object_move_request request={.handle=object->handle,.original_entry=0x187fe8,.actor=object->view};
 gh_game_mt_seed_0030f2b0(&init->random,42);const gh_game_mt before=init->random;
 C(gh_om_frame_move(&frame,factory,&request,work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_CALLEE&&frontier==0x306838);
 C(!memcmp(&before,&init->random,sizeof(before)));
 C(gh_om_frame_move(&frame,factory,&request,work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_CALLEE&&frontier==0x2cba48);
 C(!memcmp(&before,&init->random,sizeof(before)));
 gh_game_mt expected=before;uint32_t ignored;for(unsigned i=0;i<36;i++)C(!gh_game_mt_next_0030f348(&expected,&ignored));
 C(gh_om_frame_move(&frame,factory,&request,work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_CALLEE&&frontier==0x1331b8);
 C(!memcmp(&expected,&init->random,sizeof(expected)));
 for(unsigned i=0;i<6;i++)C(segments[i*0x60+0x54]==1);
 const gh_object_step_status ready=gh_om_frame_move(&frame,factory,&request,work,GH_STATIC_BINARY32_REFERENCE,&frontier);
 if(ready)fprintf(stderr,"OM304 resumed status%u pc%08X phase%u\n",ready,frontier,frame.phase);
 const uint8_t *give_node;gh_collision_pair_shape give;
 C(!gh_hitarea_node_at(&state->sphere_unit,0,&give_node,&give));
 C(!ready&&frame.complete&&
   raw[0x2f5]==1&&(w(raw+0x600)&0xffffu)==29&&(w(give.record)&2u)&&
   (w(give_node+0x30)&0xffffu)==1);
 C(probe.effects==2&&probe.sounds==2&&probe.collisions==2);
 C(!gh_om_frame_move(&frame,factory,&request,work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&
   (w(raw+0x600)&0xffffu)==29&&!memcmp(&expected,&init->random,sizeof(expected)));
 unsigned visits=1;
 while(raw[0x2f4]==2&&visits<48){
  C(!gh_om_frame_next_call(&frame));
  C(!gh_om_frame_move(&frame,factory,&request,work,GH_STATIC_BINARY32_REFERENCE,&frontier));
  visits++;
 }
 C(visits==46&&raw[0x2f4]==3&&probe.effects==2&&probe.sounds==2&&probe.collisions==2&&
   !memcmp(&expected,&init->random,sizeof(expected)));
 C(gh_om304_break_factory(model)==factory);work->room=old_room;
 puts("PASS registered realR100 OMS/OM04 six-piece break:11 foreign guards, CORE7/SE2:0 and collision retries once,36 originalMT, native Give sphere,30+15 timers/fade and no loot substitution");
}
