/* Golden records captured from the unchanged R105 step_timed_gate native
 * implementation at4c21dc5, before extracting it. This is a host regression
 * baseline, not an EE hardware capture. Includes complete MT state per visit. */
static uint64_t sub_hash(uint64_t h,const void *p,size_t n)
{const uint8_t *s=p;while(n--)h=(h^*s++)*UINT64_C(1099511628211);return h;}
static void sub_put(void *p,uint32_t v){memcpy(p,&v,4);}
static float sub_add(float a,float b){volatile float v=a+b;return v;}
static void sub_apply_reference(float position[3],const float value[3],int relative)
{
 fenv_t saved;C(!fegetenv(&saved)&&!fesetround(FE_TONEAREST));
 for(unsigned i=0;i<3;i++){const float d=relative?value[i]:sub_add(value[i],-position[i]);position[i]=sub_add(position[i],d);}
 C(!fesetenv(&saved));
}
static void check_sub_legacy_math(void)
{
 static const uint64_t expected[2][3]={{UINT64_C(0x1d050c8dc66da07d),UINT64_C(0x88e04878be595c3e),UINT64_C(0x8269364a60ff5b5b)},
 {UINT64_C(0x4ab0749cdee70e85),UINT64_C(0x77e7c5f578410851),UINT64_C(0xba1528f9b2ca5d78)}};
 static const unsigned visits[]={61,120,31};
 for(unsigned reverse=0;reverse<2;reverse++)for(unsigned speed=0;speed<3;speed++){
  uint8_t record[0x170]={0};float position[3]={0};const uint32_t original=0xbf69e9c3,raised=0x40a2c2c8;
  gh_game_mt random={0};gh_game_mt_seed_0030f2b0(&random,123);
  for(unsigned o=0x50;o<=0x120;o+=16)sub_put(record+o+12,0x3f800000);
  record[1]=(uint8_t)reverse;record[3]=9;sub_put(record+0x30,0x42700000);sub_put(record+0x74,original);sub_put(record+0x94,0x40c00000);
  sub_put(record+0xb4,reverse?original:raised);sub_put(record+0xd4,reverse?raised:original);memcpy(position+1,record+0xd4,4);
  for(unsigned o=0x130;o<=0x13c;o+=4)sub_put(record+o,0x3e4ccccd);
  const uint32_t vibration[]={0x41000000,0x41000000,0x40000000,0x3f000000,0x40000000};memcpy(record+0x140,vibration,20);
  uint64_t hash=UINT64_C(14695981039346656037);unsigned steps=0;int moving=1;
  while(moving&&steps<200){
   gh_om_sub_output output;uint32_t frontier=0;
   C(!gh_om_sub_step_001c3fc0(record,sizeof(record),1,speed==0?1:speed==1?.5f:2,&random,&output,&frontier)&&!frontier);
   for(unsigned i=0;i<output.count;i++)sub_apply_reference(position,output.value[i],output.relative[i]);
   moving=output.moving;steps++;hash=sub_hash(hash,record,0x158);hash=sub_hash(hash,position,12);hash=sub_hash(hash,&random,sizeof(random));
  }
  C(steps==visits[speed]&&hash==expected[reverse][speed]&&w((uint8_t *)(position+1))==(reverse?original:raised));
 }
 puts("PASS extracted R105 reverse0/1 and rates1/.5/2: old complete record/position/MT goldens unchanged");
}
static void check_sub_part0(gh_actor_model *model)
{
 C(model&&model->part_count>1&&model->part_count<=255);
 /* The constructor changes local anchors after Init. A real waiting frame
  * has already refreshed these; establish that same baseline in this fixture. */
 C(!gh_actor_model_update_hierarchy_00149eb8(model,GH_STATIC_BINARY32_REFERENCE));
 check_sub_legacy_math();
 fenv_t env;C(!fegetenv(&env));
 float saved[255][3],world[255][3],root[3];
 for(unsigned i=0;i<model->part_count;i++){memcpy(saved[i],model->parts[i].alias_d0,12);memcpy(world[i],model->parts[i].alias_f0,12);}
 memcpy(root,model->root.alias_f0,12);
 uint8_t record[GH_OM_SUB_BYTES]={0};gh_om_sub_binding binding={0};uint32_t frontier=0;
 gh_game_mt random={0};gh_game_mt_seed_0030f2b0(&random,123);gh_game_mt expected=random;
 const float offset[3]={0,2.4f,0};
 C(!gh_om_sub_init_position_001c6898(&binding,record,sizeof(record),model,0,80,offset,.2f,0,&frontier)&&!frontier&&binding.stage==2&&binding.part==model->parts);
 C(!memcmp(saved[0],model->parts[0].alias_d0,12)&&!memcmp(root,model->root.alias_f0,12));
 uint8_t initialized[GH_OM_SUB_BYTES];memcpy(initialized,record,sizeof(record));
 C(!gh_om_sub_init_position_001c6898(&binding,record,sizeof(record),model,0,80,offset,.2f,0,&frontier)&&!memcmp(initialized,record,sizeof(record)));
 C(gh_om_sub_init_position_001c6898(&binding,record,sizeof(record),model,1,80,offset,.2f,0,&frontier)==GH_ACTOR_MOTION_BUSY);
 C(!gh_om_sub_vibration_001c7d50(record,sizeof(record),0,5,0,2,4,&frontier)&&record[3]==9);
 C(!memcmp(&random,&expected,sizeof(random)));
 unsigned visits=0;int moving=1;
 while(moving&&visits<100){
  gh_om_sub_output output;uint32_t ignored;
  C(!gh_game_mt_next_0030f348(&expected,&ignored)&&!gh_game_mt_next_0030f348(&expected,&ignored));
  C(!gh_om_sub_step_001c3fc0(record,sizeof(record),1,1,&random,&output,&frontier)&&!frontier);
  C(!memcmp(&random,&expected,sizeof(random))&&!w(record+0x3c)&&!w(record+0x100)&&!w(record+0x104)&&!w(record+0x108));
  for(unsigned i=0;i<output.count;i++)C(!gh_om_sub_apply_translation(&binding,output.value[i],output.relative[i],0,&frontier));
  C(!gh_actor_model_update_hierarchy_00149eb8(model,GH_STATIC_BINARY32_REFERENCE));
  C(!memcmp(root,model->root.alias_f0,12));
  for(unsigned i=0;i<model->part_count;i++)for(unsigned axis=0;axis<3;axis++){float value;memcpy(&value,model->parts[i].alias_f0+axis*4,4);C(isfinite(value));}
  moving=output.moving;visits++;
 }
 C(visits==81&&record[0]==7&&w(model->parts[0].alias_d0+4)==w(record+0xb4));
 unsigned children=0,frozen=0;
 for(unsigned i=1;i<model->part_count;i++){
  C(!memcmp(saved[i],model->parts[i].alias_d0,12));
  if(!model->parts[i].parent_is_model&&model->parts[i].parent==0){
   if(w(model->parts[i].bytes+0x154)&16u){C(!memcmp(world[i],model->parts[i].alias_f0,12));frozen++;}
   else{float y;memcpy(&y,model->parts[i].alias_f0+4,4);C(fabsf((y-world[i][1])-2.4f)<.00001f);children++;}
  }
 }
 C(children&&frozen);
 const gh_game_mt once=random;uint8_t snapshot[GH_OM_SUB_BYTES];memcpy(snapshot,record,sizeof(record));
 gh_om_sub_binding invalid={0};C(gh_om_sub_init_position_001c6898(&invalid,record,sizeof(record),model,model->part_count,80,offset,.2f,0,&frontier)!=GH_ACTOR_MOTION_OK);
 C(!memcmp(snapshot,record,sizeof(record))&&!memcmp(&once,&random,sizeof(random)));
 gh_om_sub_binding unknown_mount={0};sub_put(record+0x0c,1);
 C(gh_om_sub_init_position_001c6898(&unknown_mount,record,sizeof(record),model,0,80,offset,.2f,0,&frontier)==GH_ACTOR_MOTION_UNSUPPORTED&&frontier==0x1c7310&&!unknown_mount.stage);
 C(gh_om_sub_apply_translation(&binding,offset,1,1,&frontier)==GH_ACTOR_MOTION_UNSUPPORTED&&frontier==0x1c7310);
 sub_put(record+0x0c,0);C(!memcmp(snapshot,record,sizeof(record))&&!memcmp(&once,&random,sizeof(random)));
 const gh_actor_model *identity=model->native_identity;model->native_identity=NULL;
 C(gh_om_sub_apply_translation(&binding,offset,1,1,&frontier)==GH_ACTOR_MOTION_ARGUMENT);model->native_identity=(gh_actor_model *)identity;
 C(!memcmp(snapshot,record,sizeof(record))&&!memcmp(&once,&random,sizeof(random)));
 for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].alias_d0,saved[i],12);
 C(!gh_actor_model_update_hierarchy_00149eb8(model,GH_STATIC_BINARY32_REFERENCE));C(!fesetenv(&env));
 puts("PASS actual OM35D part0/80/zero-deceleration: child hierarchy, fixedroot, two MT per visit including completion, initretry and invalid owner/part boundaries");
}
