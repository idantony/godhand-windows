/* Real factory MD2 and original entry rows; explicit appearance poses.
 * Only C1 effect cleanup is mocked; pose/sample/root mirror math is native. */
static void md2_mirror_fixture_put(uint8_t *p,uint32_t v){memcpy(p,&v,4);}
static int check_registered_md2_mirror_backend(gh_enemy_actor *enemy)
{
 gh_actor_motion *current=&enemy->motion.motion;
 gh_actor_model *model=current->b.model;uint8_t *p=model->root.bytes;
 const gh_actor_motion saved=*current;const gh_game_mt random=enemy->entry.b.init->random;
 const gh_enemy_request request=enemy->entry.request;
 const unsigned appearances[]={0,1,5};
 r102_square_stun_probe probe={model,&enemy->entry.object.view,0,0};
 uint8_t *actor=malloc(model->root.size),*parts=malloc(model->part_count*0x220);
 CHECK(actor&&parts);memcpy(actor,p,model->root.size);
 for(unsigned i=0;i<model->part_count;++i)memcpy(parts+i*0x220,model->parts[i].bytes,0x220);
 static const size_t rows[]={0x828,0xbd8,0x414,0xbe0};
 static const unsigned blends[]={0,2,3,5,10};
 unsigned binds=0;uint32_t unmirrored[6];
 for(unsigned appearance=0;appearance<3;++appearance)for(unsigned row=0;row<4;++row)for(unsigned blend=0;blend<5;++blend)for(unsigned candidate=0;candidate<4;++candidate)for(unsigned mirror=0;mirror<2;++mirror){
  memcpy(p,actor,model->root.size);*current=saved;model->motion_owner=current;
  current->b.effect=r102_square_stun_effect;current->b.context=&probe;
  enemy->entry.request.appearance=p[0x1650]=(uint8_t)appearances[appearance];
  for(unsigned i=0;i<model->part_count;++i)memcpy(model->parts[i].bytes,parts+i*0x220,0x220);
  /* Backend capability is independent of the later AI state and276468 source.
   * No SEQ dispatch is bypassed: this checks bind plus real pose sampling only. */
  md2_mirror_fixture_put(p+0x2f4,0x0302fe00);p[0x17c3]=0;
  const size_t mtb=word(current->b.resource+rows[row]),original_seq=word(current->b.resource+rows[row]+4);
  const size_t seq=candidate==0?original_seq:candidate==1?original_seq+4:candidate==2?mtb:SIZE_MAX;
  gh_actor_motion_call call={0};uint32_t pc=0;
  CHECK(gh_actor_motion_parameters_supported(&current->b,mtb,seq,0,blends[blend],mirror?2u:0u));
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&call,current,&current->b,mtb,seq,0,blends[blend],mirror?2u:0u,1));
  gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(&call);
  if(status)fprintf(stderr,"BACKEND row%zx blend%u mirror%u status%d pc%08X stage%u\n",rows[row],blends[blend],mirror,status,call.frontier,call.stage);
  CHECK(!status&&call.complete&&call.release_previous&&current->sequence_valid==(candidate==0)&&current->flags==(mirror?2u:0u));
  CHECK(!gh_actor_motion_sample_00158328(current,GH_STATIC_BINARY32_REFERENCE,&pc)&&!pc);
  for(unsigned j=0;j<6;++j){
   const uint32_t value=word(p+(j<3?0x310+j*4:0x340+(j-3)*4));
   if(!mirror)unmirrored[j]=value;
   else CHECK(value==(unmirrored[j]^((j==0||j==4||j==5)?0x80000000u:0u)));
  }
  CHECK(word(p+0x548)==word(actor+0x548)&&!memcmp(&random,&enemy->entry.b.init->random,sizeof(random)));
  gh_actor_motion after=*current;
  CHECK(!gh_actor_motion_call_step_002a8578(&call)&&!memcmp(&after,current,sizeof(after)));++binds;
 }
 memcpy(p,actor,model->root.size);*current=saved;model->motion_owner=current;
 for(unsigned i=0;i<model->part_count;++i)memcpy(model->parts[i].bytes,parts+i*0x220,0x220);
 const size_t mtb=word(current->b.resource+0x828),seq=word(current->b.resource+0x82c);
 enemy->entry.request=request;
 for(unsigned bad=0;bad<20;++bad){
  gh_actor_motion_bindings b=current->b;gh_boot_work other=*b.work;
  const unsigned published=enemy->entry.published;const uint32_t handle=enemy->entry.handle;const size_t extent=enemy->entry.resource.file_extent;
  const gh_model_view script=model->script;const uint32_t part_count=model->part_count;const int16_t link=model->parts[0].mirror;
  const uint8_t self=model->parts[0].mirror_is_self;
  if(bad==0)b.resource++;if(bad==1)b.work=&other;if(bad==2)enemy->entry.published=0;
  if(bad==3)enemy->entry.resource.file_extent--;if(bad==4)model->script.bytes++;
  if(bad==10)model->part_count=256;
  const unsigned occurrence=enemy->entry.initialize.model.occurrence;
  const uint32_t runtime=word(p+0x564);
  if(bad==11)enemy->entry.initialize.model.occurrence=0;
  if(bad==12)md2_mirror_fixture_put(p+0x564,0x227);
  if(bad==13)b.borrowed_resource_owner=model;
  if(bad==14)b.borrowed_resource_entry=&enemy->entry;
  if(bad==15)b.borrowed_resource_pools=enemy->entry.b.pools;
  if(bad==16)b.borrowed_resource_handle=enemy->entry.handle;
  if(bad==17)enemy->entry.request.dependency_kind=0x200;
  if(bad==8)enemy->entry.handle++;if(bad==9)model->script.size--;
  if(bad==5){model->parts[0].mirror_is_self=0;model->parts[0].mirror=(int16_t)model->part_count;}
  CHECK(!gh_actor_motion_parameters_supported(&b,mtb+(bad==18?4:0),bad==6?b.resource_bytes-3:seq,0,3,bad==7?6:bad==19?0x42:2));
  enemy->entry.published=published;enemy->entry.handle=handle;enemy->entry.resource.file_extent=extent;model->script=script;model->part_count=part_count;
  enemy->entry.initialize.model.occurrence=occurrence;md2_mirror_fixture_put(p+0x564,runtime);enemy->entry.request=request;
  model->parts[0].mirror=link;model->parts[0].mirror_is_self=self;
 }
 CHECK(!gh_actor_motion_parameters_supported(&current->b,mtb,seq,0x3f800000u,3,2));
 enemy->entry.request=request;free(actor);free(parts);
 printf("PASS registered own-resource MD2 mirror/NULL-alias backend %u real bind/sample+root reflection vectors, original C1/retry, AI-independent flags2 only,21 owner/resource/MD/part/candidate/borrowed/flags/start rejects, unchangedMT\n",binds);
 return 0;
}
