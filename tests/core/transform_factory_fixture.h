/* Component requests use observed R102 call vectors, never stock actor writes. */
#include "game_enemy_entry_tail.h"
static uint32_t tf_word(const void*p){uint32_t v;memcpy(&v,p,4);return v;}
static void tf_put(void*p,uint32_t v){memcpy(p,&v,4);}
typedef void (*gh_transform_factory_fixture_hook)(gh_enemy_devil_entry *,gh_enemy_entry_tail *,void *);
static void check_transform_factory_vectors(gh_disc*disc,const gh_enemy_entry_bindings*input,
 gh_transform_factory_fixture_hook hook,void*hook_context,int final_source_replaced_pinned,int include_escape,
 gh_transform_factory_fixture_hook street_hook,gh_transform_factory_fixture_hook landing_hook)
{
 gh_enemy_entry_bindings b=*input;const uint16_t old_room=b.work->room;b.work->room=0x102;
 size_t rn,pn,cn;uint8_t*room=load(disc,"st1/r102.dat",&rn),*parent_data=load(disc,"em/em00.dat",&pn),*child_data=load(disc,"em/em20.dat",&cn);
 gh_bundle room_bundle;C(!gh_bundle_open(room,rn,&room_bundle));gh_room_pools pools={0};C(!gh_game_room_pools_initialize_002a5d80(&pools,&room_bundle,b.room_heap));b.pools=&pools;
 gh_stage_slots slots={0};gh_game_objects*objects;C(!gh_game_objects_create(&slots,1,&objects)&&!gh_stage_slots_reset(&slots,b.room_heap));b.room_objects=objects;
 int added;C(!gh_game_objects_add_pinned_001fece0(objects,0x202,parent_data,pn,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x202,parent_data,pn));
 C(!gh_game_objects_add_pinned_001fece0(objects,0x220,child_data,cn,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x220,child_data,cn));
 for(unsigned i=0;i<slots.count;++i)if(tf_word(slots.records+i*0x5c+0x20)==0x220)tf_put(slots.records+i*0x5c+4,0); /* Exercise owning refs, not pinned negative refcount. */
 gh_enemy_entry parent={0};gh_enemy_request pr={.object_kind=0x202,.dependency_kind=0x200,.entry_number=11};int original;
 C(gh_enemy_entry_002905d0(&parent,&b,&pr,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&parent.frontier==0x28ebf0&&gh_enemy_entry_model_is_registered(&parent.initialize.model.model));
 static const uint32_t xyz[][3]={{1096189145u,1025758992u,3255374249u},{1097144376u,1025758992u,3255458687u},
    {1098366313u,1025758992u,3251870597u}};
 static const uint32_t yaw[]={3218722170u,1075511445u,3212460728u},flags[]={0,0x02000000,0x01000000};
 C(!include_escape||!final_source_replaced_pinned);
 for(unsigned vector=0;vector<(include_escape?3u:2u);++vector){
  memcpy(parent.object.view.alias_f0,xyz[vector],12);tf_put(parent.object.view.bytes+0x104,yaw[vector]);
  gh_enemy_request request={.object_kind=0x220,.dependency_kind=0x220,.entry_number=0xff,.flags=flags[vector],.yaw_bits=yaw[vector]};memcpy(request.position_xyz,xyz[vector],12);
  const gh_game_mt random=b.init->random;const uint32_t count=tf_word(b.init->enemies+0x508);const uint8_t serial=*b.factory_serial;
  gh_enemy_devil_entry call={0};C(gh_enemy_devil_entry_002905d0(&call,&b,&request,&parent)==GH_ACTOR_MODEL_UNSUPPORTED&&call.entry.frontier==0x28ebf0);
  gh_enemy_entry*child=&call.entry;const uint32_t handle=child->handle,child_parts=child->initialize.model.model.part_count;gh_object_view resource;C(!gh_game_objects_find(objects,0x220,&resource)&&resource.use_count==1);
  C(child->published&&child->stage==8&&child->initialize.stage==3&&child->initialize.model.model.ready&&child->initialize.model.occurrence==0&&
   gh_enemy_entry_model_is_registered(&child->initialize.model.model)&&gh_enemy_entry_is_registered_transform(child)&&child->initialize.entry_parent==&parent.object.view&&gh_enemy_devil_entry_parent_view(&call)==&parent.object.view&&
   child->resource.bytes==child_data&&child->resource.file_extent==cn&&tf_word(child->object.view.bytes+0x1644)==flags[vector]&&
   !memcmp(child->object.view.bytes+0x1630,xyz[vector],12)&&tf_word(child->object.view.bytes+0x1640)==yaw[vector]&&
   tf_word(b.init->enemies+0x508)==count+1&&*b.factory_serial==(uint8_t)(serial+1)&&!memcmp(&random,&b.init->random,sizeof(random)));
  C(gh_enemy_devil_entry_002905d0(&call,&b,&request,&parent)==GH_ACTOR_MODEL_UNSUPPORTED&&child->handle==handle&&tf_word(b.init->enemies+0x508)==count+1&&*b.factory_serial==(uint8_t)(serial+1));
  const gh_object_source_witness witness=child->resource.source;child->resource.source.generation++;
  C(!gh_enemy_entry_is_registered_transform(child));child->resource.source=witness;
  const gh_enemy_devil_entry*transform_owner=child->transform_owner;child->transform_owner=NULL;
  C(!gh_enemy_entry_is_registered_transform(child));child->transform_owner=transform_owner;
  C(gh_enemy_entry_is_registered_transform(child));
  gh_enemy_request changed=request;changed.yaw_bits^=1;C(gh_enemy_devil_entry_002905d0(&call,&b,&changed,&parent)==GH_ACTOR_MODEL_BUSY);
  gh_enemy_entry other={0};C(gh_enemy_devil_entry_002905d0(&call,&b,&request,&other)==GH_ACTOR_MODEL_BUSY);
  const uint8_t published=parent.published;parent.published=0;C(!gh_enemy_devil_entry_parent_view(&call)&&gh_enemy_devil_entry_002905d0(&call,&b,&request,&parent)==GH_ACTOR_MODEL_UNSUPPORTED);parent.published=published;
  C(gh_enemy_devil_entry_002905d0(&call,&b,&request,&parent)==GH_ACTOR_MODEL_UNSUPPORTED&&child->handle==handle);
  gh_enemy_entry_tail tail={0};C(gh_enemy_devil_continue_002022d0(&tail,&call,NULL)==GH_ACTOR_MODEL_UNSUPPORTED&&tail.frontier==0x2abbe8&&tail.base.entry_parent==&parent.object.view&&
   !memcmp(child->object.view.alias_f0,xyz[vector],12)&&tf_word(child->object.view.bytes+0x104)==yaw[vector]&&!memcmp(&random,&b.init->random,sizeof(random)));
  if(hook)hook(&call,&tail,hook_context);
  /* A foreign manager occupant prevents rollback; it is never removed. */
  const int slot=child->slot;gh_game_title_player foreign={0};b.init->enemy_actors[slot]=&foreign;
  C(gh_enemy_devil_entry_abort_prefix(&call)==GH_ACTOR_MODEL_BUSY&&child->published);b.init->enemy_actors[slot]=&child->object;
  C(!gh_enemy_devil_entry_abort_prefix(&call)&&!call.bound&&!call.parent&&!call.entry.stage&&tf_word(b.init->enemies+0x508)==count);
  C(!gh_game_objects_find(objects,0x220,&resource)&&resource.use_count==(final_source_replaced_pinned&&vector==1?-100:0)&&!gh_enemy_devil_entry_abort_prefix(&call));
  fprintf(stderr,"TRANSFORM_FACTORY vector%u flags%08X own220 bytes%zu childHandle%u parentHandle%u MD0 parts%u prefix28EBF0 rollback_once prefixMTunchanged\n",vector,flags[vector],cn,handle,parent.handle,(unsigned)child_parts);
 }
 /* A different manager/work does not authorize the parent. */
 gh_enemy_devil_entry refused={0};gh_enemy_request request={.object_kind=0x220,.dependency_kind=0x220,.entry_number=0xff};gh_boot_work alien=*b.work;gh_enemy_entry_bindings wrong=b;wrong.work=&alien;
 C(gh_enemy_devil_entry_002905d0(&refused,&wrong,&request,&parent)==GH_ACTOR_MODEL_UNSUPPORTED&&!refused.entry.stage);C(!gh_enemy_devil_entry_abort_prefix(&refused));
 /* Original CreateObj NULL from the existing allocation inhibit is complete, cached, and leaves no child. */
 const uint32_t old_inhibit=tf_word((uint8_t*)b.work+0x594);tf_put((uint8_t*)b.work+0x594,old_inhibit|0x100000);
 const uint32_t count=tf_word(b.init->enemies+0x508);const uint8_t serial=*b.factory_serial;
 C(!gh_enemy_devil_entry_002905d0(&refused,&b,&request,&parent)&&refused.original_null&&!gh_enemy_devil_entry_parent_view(&refused)&&!refused.entry.stage&&tf_word(b.init->enemies+0x508)==count&&*b.factory_serial==serial);
 tf_put((uint8_t*)b.work+0x594,old_inhibit);
 C(!gh_enemy_devil_entry_002905d0(&refused,&b,&request,&parent)&&refused.original_null&&*b.factory_serial==serial);C(!gh_enemy_devil_entry_abort_prefix(&refused));
 /* Missing resource is a host pending/error, never an original NULL. Adding the real holder resumes the SAME cursor. */
 gh_stage_slots waiting_slots={0};gh_game_objects*waiting;C(!gh_game_objects_create(&waiting_slots,1,&waiting)&&!gh_stage_slots_reset(&waiting_slots,b.room_heap));gh_enemy_entry_bindings wait_b=b;wait_b.room_objects=waiting;
 C(gh_enemy_devil_entry_002905d0(&refused,&wait_b,&request,&parent)!=GH_ACTOR_MODEL_OK&&!refused.original_null&&!refused.entry.published&&*b.factory_serial==serial);
 C(!gh_game_objects_add_pinned_001fece0(waiting,0x220,child_data,cn,&added)&&added&&!gh_game_objects_set_file_extent(waiting,0x220,child_data,cn));
 C(gh_enemy_devil_entry_002905d0(&refused,&wait_b,&request,&parent)==GH_ACTOR_MODEL_UNSUPPORTED&&refused.entry.frontier==0x28ebf0&&refused.entry.published&&*b.factory_serial==(uint8_t)(serial+1));
 C(!gh_enemy_devil_entry_abort_prefix(&refused));gh_game_objects_destroy(waiting);
 /* A valid bundle with absent MD reproduces model-setup return0 and releases only this published child. */
 uint8_t*no_md=malloc(cn);C(no_md);memcpy(no_md,child_data,cn);const uint32_t entries=tf_word(no_md);unsigned changed=0;
 for(unsigned i=0;i<entries;++i){uint8_t*tag=no_md+4+4*entries+4*i;if(!memcmp(tag,"MD\0",3)){memcpy(tag,"NO\0\0",4);++changed;}}
 C(changed);gh_stage_slots failed_slots={0};gh_game_objects*failed;C(!gh_game_objects_create(&failed_slots,1,&failed)&&!gh_stage_slots_reset(&failed_slots,b.room_heap));
 C(!gh_game_objects_add_pinned_001fece0(failed,0x220,no_md,cn,&added)&&added&&!gh_game_objects_set_file_extent(failed,0x220,no_md,cn));wait_b.room_objects=failed;
 C(!gh_enemy_devil_entry_002905d0(&refused,&wait_b,&request,&parent)&&refused.original_null&&!gh_enemy_devil_entry_parent_view(&refused)&&!refused.entry.stage&&tf_word(b.init->enemies+0x508)==count&&b.init->enemy_actors[parent.slot]==&parent.object);
 C(!gh_enemy_devil_entry_002905d0(&refused,&wait_b,&request,&parent));C(!gh_enemy_devil_entry_abort_prefix(&refused));gh_game_objects_destroy(failed);free(no_md);
 /* Genuine unlink + same native entry address recreated with a new handle cannot renew an old parent alias. */
 C(gh_enemy_devil_entry_002905d0(&refused,&b,&request,&parent)==GH_ACTOR_MODEL_UNSUPPORTED);const uint32_t old_handle=parent.handle;
 C(!gh_enemy_entry_abort_prefix(&parent)&&!gh_enemy_devil_entry_parent_view(&refused)&&
  !gh_enemy_entry_is_registered_transform(&refused.entry)&&gh_enemy_entry_has_registered_transform_resource(&refused.entry));
 C(gh_enemy_entry_002905d0(&parent,&b,&pr,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&parent.handle!=old_handle&&gh_enemy_entry_model_is_registered(&parent.initialize.model.model));
 C(!gh_enemy_devil_entry_parent_view(&refused)&&gh_enemy_entry_has_registered_transform_resource(&refused.entry)&&gh_enemy_devil_entry_002905d0(&refused,&b,&request,&parent)==GH_ACTOR_MODEL_UNSUPPORTED);
 C(!gh_enemy_devil_entry_abort_prefix(&refused)&&gh_enemy_entry_model_is_registered(&parent.initialize.model.model));C(!gh_enemy_entry_abort_prefix(&parent));
 /* The factory parent contract also accepts a genuine registered ownMD2, without a parent-type/room row list. */
 size_t md2_bytes;uint8_t*md2=load(disc,"em/em02.dat",&md2_bytes);gh_stage_slots md2_slots={0};gh_game_objects*md2_objects;
 C(!gh_game_objects_create(&md2_slots,1,&md2_objects)&&!gh_stage_slots_reset(&md2_slots,b.room_heap));
 C(!gh_game_objects_add_pinned_001fece0(md2_objects,0x202,md2,md2_bytes,&added)&&added&&!gh_game_objects_set_file_extent(md2_objects,0x202,md2,md2_bytes));
 C(!gh_game_objects_add_pinned_001fece0(md2_objects,0x220,child_data,cn,&added)&&added&&!gh_game_objects_set_file_extent(md2_objects,0x220,child_data,cn));
 b.room_objects=md2_objects;b.work->room=0x101;pr=(gh_enemy_request){.object_kind=0x202,.dependency_kind=0x20a,.entry_number=7,.appearance=1,.flags=0x08000000};
 C(gh_enemy_entry_002905d0(&parent,&b,&pr,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&gh_enemy_entry_model_is_registered(&parent.initialize.model.model));
 C(gh_enemy_devil_entry_002905d0(&refused,&b,&request,&parent)==GH_ACTOR_MODEL_UNSUPPORTED&&refused.entry.frontier==0x28ebf0&&gh_enemy_entry_is_registered_transform(&refused.entry)&&gh_enemy_devil_entry_parent_view(&refused)==&parent.object.view);
 C(!gh_enemy_devil_entry_abort_prefix(&refused));
 if(street_hook)for(unsigned fall=0;fall<2;fall++){
  /* 251A90 and 253DE8 enter 2600E0 with different origin flags. */
  const uint32_t pos[]={3246867098u,0,3256377509u};
  request.dependency_kind=0x221;request.flags=fall?0x02000000:0x01000000;request.yaw_bits=3201504336u;
  memcpy(request.position_xyz,pos,12);memcpy(parent.object.view.alias_f0,pos,12);
  tf_put(parent.object.view.bytes+0x104,request.yaw_bits);
  gh_enemy_devil_entry street={0};gh_enemy_entry_tail tail={0};
  C(gh_enemy_devil_entry_002905d0(&street,&b,&request,&parent)==GH_ACTOR_MODEL_UNSUPPORTED&&
    street.entry.frontier==0x28ebf0&&street.entry.initialize.model.occurrence==1&&
    gh_enemy_entry_is_registered_transform(&street.entry));
  street.entry.initialize.model.occurrence=0;
  C(!gh_enemy_entry_has_registered_transform_resource(&street.entry));
  street.entry.initialize.model.occurrence=1;
  C(gh_enemy_devil_continue_002022d0(&tail,&street,NULL)==GH_ACTOR_MODEL_UNSUPPORTED&&tail.frontier==0x2abbe8);
  uint8_t *root=street.entry.object.view.bytes;
  C(gh_enemy_entry_r101_devil_matches(&street.entry,root)&&
    !gh_enemy_entry_r101_devil_matches(&street.entry,parent.object.view.bytes));
  tf_put(root+0x1644,request.flags^0x03000000u);
  C(!gh_enemy_entry_r101_devil_matches(&street.entry,root));
  street.entry.request.flags^=0x03000000u;
  C(!gh_enemy_entry_r101_devil_matches(&street.entry,root));
  street.entry.request.flags=request.flags;
  tf_put(root+0x1644,request.flags);
  const uint32_t stamp=tf_word(root+0x640);
  tf_put(root+0x640,7);C(!gh_enemy_entry_r101_devil_matches(&street.entry,root));
  tf_put(root+0x640,stamp);
  C(gh_enemy_entry_r101_devil_matches(&street.entry,root));
  if(!fall)street_hook(&street,&tail,hook_context);
  else if(landing_hook)landing_hook(&street,&tail,hook_context);
  C(!gh_enemy_devil_entry_abort_prefix(&street));
 }
 C(!gh_enemy_entry_abort_prefix(&parent));gh_game_objects_destroy(md2_objects);free(md2);
 gh_game_objects_destroy(objects);C(!gh_game_room_pools_release(&pools));free(room);free(parent_data);free(child_data);b.work->room=old_room;
 puts("PASS own220 factory observedflags0/02000000/actual-current-vectors, typed parent alias, originalNULL vs pending, foreign-preserving rollback and genuine-unlink generation rejection; component SE-disabled, not a completed spawn");
}

static void check_transform_factory_with_hook_policy(gh_disc*disc,const gh_enemy_entry_bindings*input,
 gh_transform_factory_fixture_hook hook,void*hook_context,int final_source_replaced_pinned)
{check_transform_factory_vectors(disc,input,hook,hook_context,final_source_replaced_pinned,0,NULL,NULL);}
static void check_transform_factory_with_hook(gh_disc*disc,const gh_enemy_entry_bindings*input,
 gh_transform_factory_fixture_hook hook,void*hook_context)
{check_transform_factory_with_hook_policy(disc,input,hook,hook_context,0);}
static void check_transform_factory(gh_disc*disc,const gh_enemy_entry_bindings*input)
{check_transform_factory_with_hook(disc,input,NULL,NULL);}
