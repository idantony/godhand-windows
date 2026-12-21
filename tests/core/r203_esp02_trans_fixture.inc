#pragma clang diagnostic push
#pragma clang diagnostic error "-Wshadow"
#include "game_effects_trans.h"
typedef struct{gh_effect_trans_packet saved;uint32_t slot,serial;unsigned calls,allow;}r203_esp02_draw_probe;
static gh_effect_status r203_esp02_packet(void*opaque,const gh_effect_trans_packet*packet)
{
 r203_esp02_draw_probe*probe=opaque;C(packet&&packet->slot==probe->slot&&packet->serial==probe->serial&&packet->original_callee==0x2fec38&&packet->kind==GH_EFFECT_PASS_SPRITE&&packet->source==GH_EFFECT_SURFACE_MATERIAL&&packet->quad_count==1&&packet->quads[0].vertex_count==4&&packet->prim==0x54&&packet->material&&packet->writes_tex0&&packet->tex0==packet->material->source_tex0&&packet->order.depth&&packet->frame_mask==0xff000000u);
 for(unsigned vertex=0;vertex<4;vertex++)C(isfinite(packet->quads[0].vertices[vertex].q)&&packet->quads[0].vertices[vertex].q>0&&isfinite(packet->quads[0].vertices[vertex].s)&&isfinite(packet->quads[0].vertices[vertex].t));
 if(!probe->calls)probe->saved=*packet;else C(!memcmp(&probe->saved,packet,sizeof(*packet)));probe->calls++;
 return probe->allow?GH_EFFECT_OK:GH_EFFECT_UNSUPPORTED;
}
static void verify_r203_esp02_draw(const gh_effects_frame_bindings*frame,const gh_actor_model*model,unsigned slot,uint32_t serial)
{
 gh_effect_esp_view particle={0};gh_game_effects*effects=frame->storage.effects;C(!gh_effect_create_esp_at(effects,slot,&particle)&&particle.type==2&&particle.initialized&&gh_effect_attack_esp_is_bound(effects,&particle));
 gh_game_pl_camera*camera=frame->camera;const gh_game_pl_camera saved=*camera;const gh_game_mt before=frame->init->random;uint32_t pc=0;float point[4]={0};
 C(!gh_effect_node_world_position_native(effects,0,slot,serial,point,frame->policy,&pc));memcpy(camera->fields+0x200,point,12);memcpy(camera->fields+0x210,point,12);
 float eye[3]={point[0],point[1]+1,point[2]+3};memcpy(camera->fields+0x210,eye,12);
 const gh_camera_projection_display screen={&frame->display->screen_width,&frame->display->screen_height_bits,&frame->display->pixel_aspect_bits,&frame->display->initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};C(!gh_game_camera_project_00138740(camera,&screen,&pc));
 gh_stage_textures*textures=NULL;C(!gh_stage_textures_create(&textures));r203_esp02_draw_probe probe={.slot=slot,.serial=serial};
 gh_effects_trans_bindings bindings={.storage=frame->storage,.work=frame->work,.globals=frame->globals,.display=frame->display,.policy=GH_STATIC_BINARY32_REFERENCE,.cvt_policy=GH_FRAME_CHOP_REFERENCE,.context=&probe,.camera=camera,.init=frame->init,.textures=textures,.scene_tables=frame->actors};
 const uint32_t vtable=word(particle.payload+0xf0);put(particle.payload+0xf0,0x44fad0);gh_game_effects_trans denied={0};C(gh_game_effects_trans_002fb310(&denied,&bindings)==GH_EFFECT_UNSUPPORTED&&denied.frontier==0x2feb18);put(particle.payload+0xf0,vtable);
 /* Set the original actor-hidden branch as a controlled component input.
  * Its Draw must cull cleanly. The visible branch is another controlled
  * input; restore the exact actor flags before returning to native Move. */
 uint8_t*root=model->root.bytes;const uint32_t actor_flags=word(root+0x250);gh_game_effects_trans hidden={0};
 C(!(word(particle.payload+0x11c)&0x80u));put(root+0x250,actor_flags|2u);C(!gh_game_effects_trans_002fb310(&hidden,&bindings)&&hidden.complete&&!hidden.enqueued&&!probe.calls);
 put(root+0x250,actor_flags&~2u);
 gh_game_effects_trans trans={0};gh_effect_status status=gh_game_effects_trans_002fb310(&trans,&bindings);
 if(status!=GH_EFFECT_UNSUPPORTED||trans.frontier!=0x2fec38||!trans.pending)fprintf(stderr,"ESP02 Draw status%d pc%X pending%u stage%u alpha%X flags%X\n",status,trans.frontier,trans.pending,trans.call_stage,word(particle.payload+0x194),word(particle.payload+0x11c));
 C(status==GH_EFFECT_UNSUPPORTED&&trans.frontier==0x2fec38&&trans.pending&&!probe.calls&&!memcmp(&before,&frame->init->random,sizeof(before)));
 const uint64_t esp_hash=hash(frame->storage.esp,0x100180),emitter_hash=hash(frame->storage.emitters,0x26060);gh_enemy_entry*entry=(gh_enemy_entry*)model->enemy_entry;entry->resource.source.generation++;
 C(gh_game_effects_trans_002fb310(&trans,&bindings)==GH_EFFECT_UNSUPPORTED&&trans.frontier==0x2fb310&&!probe.calls);entry->resource.source.generation--;
 C(gh_game_effects_trans_002fb310(&trans,&bindings)==GH_EFFECT_UNSUPPORTED&&trans.frontier==0x2fec38&&esp_hash==hash(frame->storage.esp,0x100180)&&emitter_hash==hash(frame->storage.emitters,0x26060));
 bindings.emit=r203_esp02_packet;C(gh_game_effects_trans_002fb310(&trans,&bindings)==GH_EFFECT_UNSUPPORTED&&trans.frontier==0x2fec38&&probe.calls==1&&trans.pending);
 C(gh_game_effects_trans_002fb310(&trans,&bindings)==GH_EFFECT_UNSUPPORTED&&probe.calls==2&&trans.pending&&!memcmp(&before,&frame->init->random,sizeof(before)));
 probe.allow=1;C(!gh_game_effects_trans_002fb310(&trans,&bindings)&&trans.complete&&trans.enqueued==1&&probe.calls==3&&!trans.pending&&esp_hash==hash(frame->storage.esp,0x100180)&&emitter_hash==hash(frame->storage.emitters,0x26060)&&!memcmp(&before,&frame->init->random,sizeof(before)));
 put(root+0x250,actor_flags);gh_stage_textures_destroy(textures);*camera=saved;puts("PASS realR203 ESP02 Trans2E28D0->2FEB18/actualTSmaterial/quad+UV+alpha/order/source-generation+VTnegative/missingEmit+samePacket retry/MT0");
}
#pragma clang diagnostic pop
