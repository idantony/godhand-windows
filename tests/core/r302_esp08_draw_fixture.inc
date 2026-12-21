typedef struct {unsigned count,attempts,fail_left;gh_effect_trans_packet packet;} world08_draw_capture;
static gh_effect_status world08_draw_emit(void*context,const gh_effect_trans_packet*p)
{
 world08_draw_capture*c=context;c->attempts++;
 if(c->fail_left){c->fail_left--;return GH_EFFECT_UNSUPPORTED;}
 CHECK(!c->count);c->packet=*p;c->count++;return GH_EFFECT_OK;
}
static void check_event_world08_draw(const gh_effect_release_bindings*storage,gh_boot_work*work,
 gh_effects_frame_globals*globals,const gh_display_state*display,gh_game_pl_camera*camera,
 gh_game_init_state*init,const gh_effect_esp_view*atlas,unsigned slot)
{
 const gh_game_mt random=init->random;uint8_t payload[0x400];memcpy(payload,atlas->payload,sizeof(payload));
 gh_effects_trans_bindings tb={.storage=*storage,.work=work,.globals=globals,.display=display,.camera=camera,.init=init,
  .policy=GH_STATIC_BINARY32_REFERENCE,.cvt_policy=GH_FRAME_CHOP_REFERENCE};
 gh_game_effects_trans rejected={0};CHECK(!gh_effects_trans_begin_002fb310(&rejected));storage->effects->event_registered_41c=0;
 for(unsigned retry=0;retry<2;retry++)CHECK(gh_game_effects_trans_002fb310(&rejected,&tb)==GH_EFFECT_UNSUPPORTED&&rejected.frontier==0x2eaf70&&!rejected.enqueued&&!memcmp(&random,&init->random,sizeof(random)));
 storage->effects->event_registered_41c=1;
 const uint32_t flags=word(atlas->payload+0x11c);put_word(atlas->payload+0x11c,flags&~0x40000000u);
 gh_game_effects_trans bad_axis={0};
 CHECK(gh_game_effects_trans_002fb310(&bad_axis,&tb)==GH_EFFECT_UNSUPPORTED&&bad_axis.frontier==0x2eaf70&&!bad_axis.enqueued);put_word(atlas->payload+0x11c,flags);
 gh_game_effects_trans call={0};CHECK(!gh_effects_trans_begin_002fb310(&call));
 gh_effect_status first=gh_game_effects_trans_002fb310(&call,&tb);
 CHECK(first==GH_EFFECT_ARGUMENT&&call.frontier==0x151398&&!call.enqueued);
 gh_stage_textures*materials=NULL;CHECK(!gh_stage_textures_create(&materials));tb.textures=materials;
 const uint8_t constructed=camera->constructed;camera->constructed=0;
 CHECK(gh_game_effects_trans_002fb310(&call,&tb)==GH_EFFECT_ARGUMENT&&call.frontier==0x147528&&!call.enqueued);camera->constructed=constructed;
 CHECK(!memcmp(&random,&init->random,sizeof(random))&&!memcmp(payload,atlas->payload,sizeof(payload)));
 world08_draw_capture output={.fail_left=2};tb.emit=world08_draw_emit;tb.context=&output;
 gh_effect_status status=gh_game_effects_trans_002fb310(&call,&tb);
 if(!status){CHECK(call.complete&&!call.enqueued&&!output.count);fprintf(stderr,"WORLD08 genuinely center-clipped slot%u\n",slot);gh_stage_textures_destroy(materials);return;}
 CHECK(status==GH_EFFECT_UNSUPPORTED&&call.frontier==0x2eaf70&&call.pending&&!call.enqueued&&output.attempts==1);
 memcpy(payload,atlas->payload,sizeof(payload)); /* Original CNode cache is now prepared. */
 const gh_effect_trans_packet pending=call.packet;
 CHECK(gh_game_effects_trans_002fb310(&call,&tb)==status&&call.frontier==0x2eaf70&&call.pending&&!call.enqueued&&output.attempts==2&&!memcmp(&pending,&call.packet,sizeof(pending)));
 gh_game_effects_trans copied=call;CHECK(gh_game_effects_trans_002fb310(&copied,&tb)==GH_EFFECT_ARGUMENT);
 CHECK(!gh_game_effects_trans_002fb310(&call,&tb)&&call.complete&&call.enqueued==1&&output.count==1&&output.attempts==3&&!memcmp(&pending,&output.packet,sizeof(pending)));
 const gh_effect_trans_packet*p=&output.packet;
 CHECK(p->original_callee==0x2eaf70&&p->slot==slot&&p->serial==atlas->serial&&p->order.bank==2&&p->order.depth>0&&p->order.depth<=1020&&p->prim==0x54&&p->quad_count==9&&p->material&&p->tex0==p->material->source_tex0&&p->alpha==UINT64_C(0x8000000048));
 CHECK(p->test==0x5000d&&p->zbuf==UINT64_C(0x13a0000f8)&&p->writes_clamp&&!p->clamp&&p->writes_tex0&&p->inherited_sampler&&p->inherits_scene_target&&p->restore_zbuf==0x3a0000f8);
 for(unsigned k=0;k<9;k++){
  const gh_effect_trans_quad*q=p->quads+k;CHECK(q->vertex_count==4);
  for(unsigned j=0;j<4;j++){const gh_effect_trans_vertex*v=q->vertices+j;CHECK(isfinite(v->q)&&v->q>0&&isfinite(v->s)&&isfinite(v->t)&&v->z>0&&v->z!=65535);}
  if(k%3<2){CHECK(!memcmp(q->vertices+2,p->quads[k+1].vertices,sizeof(*q->vertices))&&!memcmp(q->vertices+3,p->quads[k+1].vertices+1,sizeof(*q->vertices)));}
  if(k<6){CHECK(!memcmp(q->vertices+1,p->quads[k+3].vertices,sizeof(*q->vertices))&&!memcmp(q->vertices+3,p->quads[k+3].vertices+2,sizeof(*q->vertices)));}
 }
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 for(unsigned i=0;i<4;i++){
  world08_draw_capture again={0};tb.context=&again;gh_game_effects_trans retry={0};CHECK(!gh_effects_trans_begin_002fb310(&retry));
  CHECK(!fesetround(modes[i])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
  CHECK(!gh_game_effects_trans_002fb310(&retry,&tb)&&retry.complete&&again.count==1&&!memcmp(&output.packet,&again.packet,sizeof(output.packet))&&fegetround()==modes[i]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);
 }
 CHECK(!fesetround(FE_TONEAREST));
 CHECK(!memcmp(&random,&init->random,sizeof(random))&&!memcmp(payload,atlas->payload,sizeof(payload)));
 fprintf(stderr,"PASS WORLD08 nativepacket slot%u bank%u depth%u cells%u q%g z%u realmaterial%ux%u,failed emit/retry/copy/FEnv\n",slot,p->order.bank,p->order.depth,p->quad_count,(double)p->quads[0].vertices[0].q,p->quads[0].vertices[0].z,p->material->width,p->material->height);
 gh_stage_textures_destroy(materials);
}
