static void check_unbound_scale_suffix(void)
{
 uint8_t actor[GH_TITLE_PLAYER_BYTES]={0},part[0x160]={0},data[8+6*12]={'m','t','b','3',2,0,6,0};
 gh_boot_work work={0};gh_actor_model model={.root={.bytes=actor,.size=sizeof(actor)},.work=&work,.part_count=1};
 model.parts[0].bytes=part;model.parts[0].alias_d0=part+0xd0;
 gh_actor_motion m={.bound=1,.complete=1,.b={.model=&model,.work=&work,.resource=data,.resource_bytes=sizeof(data)}};
 wr(data+8,0xff);wr(data+16,0x3f800000);wr(data+20,0);wr(data+28,0x3f000000);
 for(unsigned i=0;i<3;i++){wr(data+32+12*i,2u|((6u+i)<<8));wr(data+40+12*i,0x3fc00000);}
 wr(data+68,0x7f);C(!gh_motion_open_mtb3(data,sizeof(data),0,&m.motion));uint32_t pc=0;
 C(!gh_actor_motion_sample_00158328(&m,GH_STATIC_BINARY32_REFERENCE,&pc)&&rd(actor+0x310)==0x3f800000&&rd(part+0xd0)==0x3f000000);
 for(unsigned i=2;i<5;i++)C(!m.caches[i].first_value&&!m.caches[i].next_key);
 uint8_t valid[sizeof(data)],raw[sizeof(actor)],pose[sizeof(part)];gh_motion_cache caches[255];
 memcpy(valid,data,sizeof(valid));memcpy(raw,actor,sizeof(raw));memcpy(pose,part,sizeof(pose));memcpy(caches,m.caches,sizeof(caches));
 for(unsigned trial=0;trial<8;trial++){
  memcpy(data,valid,sizeof(data));
  switch(trial){
   case 0:wr(data+32,0x0502);break; /* unbound rotation remains unsupported */
   case 1:wr(data+32,0x0902);break; /* malformed channel */
   case 2:wr(data+32,0x0680);break; /* outside original signed suffix domain */
   case 3:wr(data+44,0x0602);break; /* duplicate channel */
   case 4:wr(data+44,0x0601);break; /* smaller/unordered part */
   case 5:wr(data+44,0x07ff);break; /* root after unbound suffix */
   case 6:wr(data+32,0x00011602);wr(data+40,UINT32_MAX);break; /* out-of-buffer key data */
   default:wr(data+64,0x7fc00000);break; /* nonfinite unbound constant */
  }
  C(gh_actor_motion_sample_00158328(&m,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x158328);
  C(!memcmp(raw,actor,sizeof(raw))&&!memcmp(pose,part,sizeof(pose))&&!memcmp(caches,m.caches,sizeof(caches)));
 }
 puts("PASS shared unboundscale suffix: unused valid channels ignored/cache untouched, 8 malformed/order/channel/part/key-bounds/nonfinite negatives retain pose/caches");
}
