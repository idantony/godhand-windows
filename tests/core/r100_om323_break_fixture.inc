/* OM22.DAT, OM23.DAT and both R100 placements retain their original nodes and both hitareas. */
typedef struct {
 gh_actor_model *model;
 uint64_t key;
 unsigned sounds,collisions,effects,removed;
} plank_probe;

static gh_actor_motion_status plank_test_sound(void *context,const gh_motion_sound_request *r,
 uint32_t *handle,uint32_t *pc)
{
 plank_probe *probe=context;
 C(r->model==probe->model&&r->actor->bytes==probe->model->root.bytes&&r->bank==2&&r->program==4);
 C(probe->collisions==(probe->sounds<2?0u:2u));
 if(++probe->sounds&1u){*pc=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;}
 *pc=0;*handle=probe->sounds;return GH_ACTOR_MOTION_OK;
}

static gh_object_step_status plank_test_collision(void *context,uint64_t key,uint32_t *pc)
{
 plank_probe *probe=context;
 C(probe->key==key&&probe->sounds==2);
 if(++probe->collisions==1){*pc=0x1331b8;return GH_OBJSTEP_UNSUPPORTED;}
 *pc=0;return GH_OBJSTEP_OK;
}

static gh_object_step_status plank_test_effect(void *context,const gh_actor_model *model,
 const uint32_t origin[3],uint32_t yaw,uint32_t *pc)
{
 plank_probe *probe=context;
 C(model==probe->model&&probe->collisions==2&&probe->sounds==2&&!probe->effects);
 C(!origin[0]&&!origin[1]&&!origin[2]&&!yaw);
 gh_effect_create_call call={0};
 C(w(model->root.bytes+0x5f0)==1&&!gh_effect_create_om307_break_begin_00306838(&call,w(model->root.bytes+0x5ec)));
 ++probe->effects;*pc=0;return GH_OBJSTEP_OK;
}

static gh_object_step_status plank_test_remove(void *context,gh_actor_model *model,uint32_t *pc)
{
 plank_probe *probe=context;
 C(model==probe->model&&probe->sounds==4&&!probe->removed);
 ++probe->removed;*pc=0;return GH_OBJSTEP_OK;
}

typedef struct {
 gh_om300_retire_bindings bindings;
 gh_om300_full_retirement state;
 uint32_t destructor;
 unsigned calls;
} plank_retirement;

static gh_object_step_status plank_resolve(void *context,uint32_t handle,gh_title_player_view *view,uint32_t *pc)
{
 plank_retirement *r=context;
 *pc=0;
 return gh_om_factory_object_view(r->bindings.factory,handle,view)?GH_OBJSTEP_CALLEE:GH_OBJSTEP_OK;
}

static gh_object_step_status plank_destroy(void *context,const gh_object_trans_request *q,
 const gh_boot_work *work,uint32_t *pc)
{
 plank_retirement *r=context;
 C(work==r->bindings.factory->bindings.work&&q->kind==GH_OBJECT_TRANS_DESTROY&&q->argument==3&&
   !q->this_delta&&q->original_entry==r->destructor&&
   gh_om_fragment_destroy_descriptor(r->bindings.factory,q->handle,&q->actor,q->original_entry,q->original_vtable));
 ++r->calls;
 gh_room_pool_status status=gh_om_destroy_detached_mode3(&r->state,&r->bindings,q->handle,&q->actor,q->original_entry);
 *pc=r->state.frontier;
 return status?GH_OBJSTEP_CALLEE:GH_OBJSTEP_OK;
}

static void plank_break_fixture(unsigned kind,gh_om_factory *factory,gh_boot_work *work,gh_game_init_state *init,
 gh_game_collision_solids *solids,gh_game_scene_tables *tables,const void *elf,size_t elf_size)
{
 gh_om_object *o=NULL;
 for(unsigned i=0;i<factory->count;++i)if(factory->objects[i].source.type==kind)o=factory->objects+i;
 C(o&&o->registered&&!o->runtime_created);
 gh_om_plank_state *owner=(gh_om_plank_state *)o->initialization;
 uint8_t *p=o->view.bytes;
 const uint8_t *node;gh_collision_pair_shape give,take;
 C(owner->a_created&&owner->common.hitarea_created);
 C(!gh_hitarea_node_at(&owner->box_a,0,&node,&give)&&!(w(give.record)&2));
 C(!gh_hitarea_node_at(&owner->common.hitarea,0,&node,&take)&&(w(take.record)&2));
 C(owner->box_a.bytes[0x46]==0x53&&w(owner->box_a.bytes+0x4c)==10);
 uint32_t pc=0;
 gh_camera_envelope envelope={0};
 C(!gh_game_camera_envelope_from_elf(&envelope,elf,elf_size,&pc));
 const float rate=1;
 const uint16_t room=work->room;
 const uint32_t old_rate=w((uint8_t *)work+0x574),old_enemy_rate=w(init->enemies+0x548);
 const gh_game_mt prior=init->random;
 work->room=0x100;
 put((uint8_t *)work+0x574,0x3f800000);put(init->enemies+0x548,0x3f800000);
 gh_game_mt_seed_0030f2b0(&init->random,42);
 gh_game_mt expected=init->random;
 plank_probe probe={.model=&owner->common.model,.key=(uint64_t)w(p+0x544)<<32|w(p+0x540)};
 const gh_object_move_request request={.handle=o->handle,.original_entry=move_entry(kind),.actor=o->view};
 const gh_om_frame_runtime bindings={.init=init,.canonical_rate=&rate,.solids=solids,.context=&probe,
    .break_effect=plank_test_effect,.break_sound=plank_test_sound,.break_collision=plank_test_collision,
    .remove_sound=plank_test_remove,.fragment_atan_coeff=envelope.atan_coeff};
 gh_om_frame_state move={0};
 C(!gh_om_frame_bind_runtime(&move,&bindings));
 put(p+0x2f4,2);put(p+0x5b0,w(p+0x5b0)|1u);
 p[0x9da]=1;
 C(gh_om_frame_move(&move,factory,&request,work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&
   pc==next_entry(kind)&&!probe.sounds&&!memcmp(&expected,&init->random,sizeof(expected)));
 p[0x9da]=0;
 const uint32_t vtable=w(p+0x214);
 put(p+0x214,kind==0x322?0x424f28:0x424e18);
 C(gh_om_frame_move(&move,factory,&request,work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&
   !probe.sounds&&!memcmp(&expected,&init->random,sizeof(expected)));
 put(p+0x214,vtable);
 const uint32_t stops[]={0x2cba48,0x1331b8,0x2cba48};
 for(unsigned i=0;i<3;i++){
  gh_object_step_status st=gh_om_frame_move(&move,factory,&request,work,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(st!=GH_OBJSTEP_UNSUPPORTED||pc!=stops[i])
   fprintf(stderr,"OM%X call%u status%u pc%08X part%u flags%X item%X effect%X bank%X phase%u\n",
    kind,i,st,pc,p[0x2b4],w(p+0x5b0),w(p+0x560),w(p+0x5ec),w(p+0x5f0),move.special_phase);
  C(st==GH_OBJSTEP_UNSUPPORTED&&pc==stops[i]&&!move.complete);
  for(unsigned j=0;j<(i==0?0u:i==1?18u:3u);j++){uint32_t draw;C(!gh_game_mt_next_0030f348(&expected,&draw));}
  C(!memcmp(&expected,&init->random,sizeof(expected)));
  C((w(take.record)&2)==(i?0u:2u)&&!(w(give.record)&2));
 }
 for(unsigned t=1;t<=61;t++){
  if(t>1)C(!gh_om_frame_next_call(&move));
  gh_object_step_status status=gh_om_frame_move(&move,factory,&request,work,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(status)fprintf(stderr,"OM%X tick%u status%u pc%08X phase%u\n",kind,t,status,pc,move.special_phase);
  C(!status&&move.complete&&!pc&&probe.sounds==4&&probe.collisions==2);
  if(t==19)for(unsigned i=0;i<30;i++){uint32_t draw;C(!gh_game_mt_next_0030f348(&expected,&draw));}
  C(!memcmp(&expected,&init->random,sizeof(expected)));
  C(w(p+0x9d0)==(t<19?0x80000000u:0xc0000000u));
  C(w(p+0x2f4)==(t<18?0x102u:t==18?0x202u:t<44?0x302u:t<59?0x402u:t==59?0x502u:3u));
  C((w(give.record)&2)==(t<44?2u:0u)&&!(w(take.record)&2));
  C(probe.removed==(unsigned)(t==61)&&probe.effects==(unsigned)(w(p+0x5ec)!=0));
  if(t==1||t==19)for(unsigned i=0;i<10;i++){
   const uint8_t *record=p+0x610+i*0x60;
   C(record[0x54]==(i<3||i==9||(t==19&&i<8)));
   if(record[0x54])C(!memcmp(record,probe.model->parts[i].bytes+0xb0,12)&&w(record+0x58)==0xbca3d70a);
  }
  const uint32_t timer=w(p+0x9d4);
  C(!gh_om_frame_move(&move,factory,&request,work,GH_STATIC_BINARY32_REFERENCE,&pc)&&
     w(p+0x9d4)==timer&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 C(!w(p+0x24c)&&(w(p+0x250)&0x80000000u));
 const uint32_t effect=w(p+0x5ec),handle=o->handle,entry=kind==0x322?0x1960e0:0x197708;
 C(gh_om_fragment_destroy_descriptor(factory,handle,&o->view,entry,vtable));
 C(!gh_om_fragment_destroy_descriptor(factory,handle,&o->view,kind==0x322?0x197708:0x1960e0,vtable));
 C(!gh_om_fragment_destroy_descriptor(factory,handle,&o->view,entry,kind==0x322?0x424f28:0x424e18));
 put(p+0x9d0,0x80000000);
 C(!gh_om_fragment_destroy_descriptor(factory,handle,&o->view,entry,vtable));
 put(p+0x9d0,0xc0000000);
 work->room=0x101;
 C(!gh_om_fragment_destroy_descriptor(factory,handle,&o->view,entry,vtable));
 work->room=0x100;
 gh_collision_scroll_mutation scroll={0};
 plank_retirement retirement={.bindings={.factory=factory,.tables=tables,.solids=solids,.scroll=&scroll},.destructor=entry};
 gh_game_object_step step={0};
 C(!gh_game_object_step_construct_002c53a8(&step,init));
 step.live_objects=(gh_object_move_bindings){.resolve=plank_resolve,.context=&retirement,.elf=elf,.elf_bytes=elf_size};
 step.live_bound=1;
 const gh_object_trans_bindings trans={.invoke=plank_destroy,.context=&retirement};
 C(!gh_game_object_step_bind_trans(&step,&trans));
 gh_room_pools *pools=factory->bindings.pools;
 const unsigned count=pools->vectors[0].count;
 int erased=0;
 /* 30F650 marks two successive passes before calling the destructor. */
 for(unsigned pass=0;pass<2;pass++){
  C(!gh_object_live_trans_one_0030f650(&step,pools,work,handle,&erased,&pc)&&!erased&&!pc&&
    !retirement.calls&&o->registered&&pools->vectors[0].count==count&&
    (w(p+0x250)&0xe0000000u)==(pass?0xe0000000u:0xc0000000u));
 }
 const gh_object_step_status status=gh_object_live_trans_one_0030f650(&step,pools,work,handle,&erased,&pc);
 if(status||!erased)fprintf(stderr,"OM%X Trans status%u pc%X prefix%u stage%u\n",kind,status,pc,
    retirement.state.prefix.stage,retirement.state.stage);
 C(!status&&erased&&!pc&&retirement.calls==1&&retirement.state.stage==5&&!o->registered&&!o->view.bytes&&
   pools->vectors[0].count==count-1&&!memcmp(&expected,&init->random,sizeof(expected)));
 void *lookup=NULL;
 C(gh_room_object_lookup(pools,handle,GH_ROOM_OBJECT_OM,factory,&lookup)==GH_POOL_BOUNDS);
 work->room=room;init->random=prior;
 put((uint8_t *)work+0x574,old_rate);put(init->enemies+0x548,old_enemy_rate);
 printf("PASS R100 OM%X both 2:4 calls, 51 draws, 3+5 fragments, 53/10 through tick43, removal tick61, Trans destructor %X, effect %u\n",kind,entry,effect);
}
