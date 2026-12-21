#include "disc.h"
#include "game_effects_trans.h"
#include "game_event_actor_factory.h"
#include "game_event_link.h"
#include "game_event_effect_play.h"
#include "game_effect_node.h"
#include "game_actor_matrix.h"
#include "game_camera_envelope.h"
#include "display_state.h"
#include "game_motion_camera.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define C(x) do{if(!(x)){fprintf(stderr,"R602 line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t word(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static void put(void*p,uint32_t n){memcpy(p,&n,4);}
static uint8_t*load(gh_disc*d,const char*name,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,name,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
/* Reuse the exact original REL reset-pose leaf for the actual EL15 cut;
 * the component then supplies a controlled nonzero root transform. */
#define word ev25_play_word
#define put ev25_play_put
#define gh_event_actor_play_init_00001468 ev25_private_play_init
#define gh_event_actor_play_move_000014c8 ev25_private_play_move
#include "game_event_actor_play.c"
#undef gh_event_actor_play_move_000014c8
#undef gh_event_actor_play_init_00001468
#undef put
#undef word
static gh_effect_status actor_resolve(void*context,uint16_t kind,uint8_t code,const gh_title_player_view**view,const gh_actor_model**model,uint32_t*pc){
 gh_event_actor_factory**a=context;for(unsigned i=0;i<2;i++)if(a[i]->kind==kind&&!code){gh_title_player_view check; if(gh_event_actor_factory_view(a[i],a[i]->handle,&check)){if(pc)*pc=0x303f94;return GH_EFFECT_UNSUPPORTED;}*view=&a[i]->object.view;*model=&a[i]->model;return GH_EFFECT_OK;}if(pc)*pc=0x303f94;return GH_EFFECT_UNSUPPORTED;}
typedef struct {unsigned count,atlas25,atlas16,attempts,fail_left,warps;gh_effect_trans_packet pending;} draw_capture;
static gh_effect_status draw_emit(void*context,const gh_effect_trans_packet*p){draw_capture*c=context;
 if(p->original_callee==0x2eaf70){C(p->quad_count<=25);for(unsigned i=0;i<p->quad_count;i++)for(unsigned j=0;j<p->quads[i].vertex_count;j++){C(isfinite(p->quads[i].vertices[j].q)&&p->quads[i].vertices[j].q>0);}
  if(p->quad_count==16){if(c->fail_left){if(c->fail_left==2)c->pending=*p;else C(!memcmp(&c->pending,p,sizeof(*p)));c->fail_left--;c->attempts++;return GH_EFFECT_UNSUPPORTED;}if(c->attempts==2){C(!memcmp(&c->pending,p,sizeof(*p)));c->attempts++;}c->atlas16++;}else c->atlas25++;
 }if(p->original_callee==0x2f02b8){C(p->source==GH_EFFECT_SURFACE_DISPLAY_BASE0&&p->kind==GH_EFFECT_PASS_SCENE_WARP&&p->quad_count==1&&p->quads[0].vertex_count==6);c->warps++;}C(p->original_callee!=0x2fa620);c->count++;return GH_EFFECT_OK;}
static uint32_t tick(void*p){return ++*(uint32_t*)p;}
static int run_case(const char*iso,unsigned index){gh_disc*d;C(!gh_disc_open(iso,&d));size_t en=(size_t)gh_disc_boot_elf_size(d),rn,cn,an,bn;uint8_t *elf=malloc(en),*rd=load(d,"st6/r602.dat",&rn),*core=load(d,"etc/core.dat",&cn),*el15=load(d,"el/el15.dat",&an),*el16=load(d,"el/el16.dat",&bn);C(elf&&!gh_disc_read_boot_elf(d,0,elf,en));
 gh_bundle room;C(!gh_bundle_open(rd,rn,&room));gh_heap*heap;gh_room_pools pools={0};C(!gh_heap_create(64*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_boot_work work={.room=0x602,.phase569=2,.canonical_rate574=1};put((uint8_t*)&work+0x5e4,0x20000000u);
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,d);gh_game_event event={0};gh_game_event_config config={0};C(!gh_game_event_from_elf(&event,elf,en)&&!gh_game_event_config_from_elf(&config,elf,en)&&!gh_game_event_init_environment_002975f8(&event,&config,0x25,elf,en));event.fields.data_number=0x25;
 gh_event_module module={0};C(!gh_game_event_module_begin_00297378(&module,&event,&work,&dvd,heap));int ready=0;for(unsigned i=0;i<100&&!ready;i++)C(!gh_dvd_pump(&dvd)&&!gh_game_event_module_poll_00297428(&module,&ready));C(ready);
 gh_event_link link={0};C(!gh_game_event_link_002be890(&link,&module,elf,en)&&!gh_event_components_construct_00297680(&link.components,0x25));
 gh_event_resource resource={0};C(!gh_game_event_resource_begin_00297540(&resource,&event,&dvd,heap));ready=0;for(unsigned i=0;i<1024&&!ready;i++)C(!gh_dvd_pump(&dvd)&&!gh_game_event_resource_poll_002975d0(&resource,&ready));C(ready&&resource.file_bytes==1303152);
 gh_event_data_prefix data={0};uint32_t pc=0;C(!gh_event_data_bind_prefix_002977e8(&data,&link.components,&resource,&pc)&&!gh_event_actor_cuts_bind_00297864(&data,&pc));const uint8_t*info=data.data+word(data.data+8)+3*8;C(!memcmp(info,"el15\0",5));
 gh_stage_slots gs={0},rs={0};gh_game_objects*global,*objects;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&!gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));int added=0;C(!gh_game_objects_add_pinned_001fece0(global,0x615,el15,an,&added)&&added&&!gh_game_objects_set_file_extent(global,0x615,el15,an));
 C(!gh_game_objects_add_pinned_001fece0(global,0x616,el16,bn,&added)&&added&&!gh_game_objects_set_file_extent(global,0x616,el16,bn));
 gh_task_record32 records[4]={{0}};gh_task_manager manager={.records=records,.capacity=4,.count=4,.current_index=-1};gh_task_threads*threads;C(!gh_task_threads_create(&manager,&threads));
 uint8_t serial=0;uint32_t fog=0;gh_event_actor_factory actor={0};gh_event_actor_factory_bindings fb={.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,.factory_serial=&serial,.resources={.dvd=&dvd,.heap=heap,.threads=threads},.packet_heap=heap,.fog_rgb=&fog};C(!gh_event_actor_factory_bind(&actor,&fb));gh_event_actor_create_request q={.info=info,.data=&data,.actor_index=3,.source_kind=0x615,.create_kind=0x615,.resource_kind=0x615,.create_argument=0xffff};int present=0;uint32_t handle=0;C(!gh_event_actor_factory_run(&actor,&q,&present,&pc)&&present&&!gh_event_actor_factory_initialize(&actor,&q,&handle,&pc)&&handle&&actor.model.ready);
 gh_event_actor_factory actor2={0};C(!gh_event_actor_factory_bind(&actor2,&fb));gh_event_actor_create_request q2=q;q2.info=data.data+word(data.data+8)+4*8;q2.actor_index=4;q2.source_kind=q2.create_kind=q2.resource_kind=0x616;C(!memcmp(q2.info,"el16",4)&&!gh_event_actor_factory_run(&actor2,&q2,&present,&pc)&&present&&!gh_event_actor_factory_initialize(&actor2,&q2,&handle,&pc)&&handle&&actor2.model.ready);
 gh_event_actor_factory *owners[2]={&actor,&actor2};for(unsigned i=0;i<2;i++){const uint8_t *cut_row=data.data+data.actor_cut_table+((3u+i)*data.camera_count+(index-1))*0x1c;(void)reset_pose(&owners[i]->model,cut_row,1);C(index!=16||!(word(owners[i]->object.view.bytes+0x250)&0x8000u));}
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t*esp=calloc(1,0x100180),*emit=calloc(1,0x26060);C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&room));gh_effect_view est={0};const size_t eff=word(data.data+0x1c);C(eff<data.bytes&&!gh_game_effects_register_event_002fa0b0(effects,data.data+eff,data.bytes-eff));C(!gh_effect_est_at_00306030(effects,6,index,&est)&&word(est.bytes+4)==(index==16?11u:2u));
 for(unsigned i=2;index==16&&i<11;i++){if(i==3)continue;gh_effect_view row={est.bytes+16+i*0x2f0,0x2f0};C(i>=7?gh_effect_event_actor_root_is_bound(row,&actor2.object.view,NULL):gh_effect_event_part_is_bound(row,&actor2.object.view,NULL));C(!gh_effect_event_actor_root_is_bound(row,&actor.object.view,NULL)&&!gh_effect_event_part_is_bound(row,&actor.object.view,NULL));}
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);gh_game_mt_seed_0030f2b0(&init->random,123);gh_camera_envelope camera={0};C(!gh_game_camera_envelope_from_elf(&camera,elf,en,&pc));
 const gh_effect_create_bindings creation={.storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects},.work=&work,.random=&init->random,.event_actor=actor_resolve,.event_actor_context=owners,.atan_coeff=camera.atan_coeff};gh_effect_create_call call={0};C(!gh_effect_create_event_cut_begin_002fa158(&call,index-1));const gh_game_mt initial_mt=init->random;
 if(index==16){uint8_t*r=(uint8_t*)est.bytes+16+8*0x2f0;r[0x248]^=1;C(gh_game_effect_create_00306528(&call,&creation)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x304db0&&call.row==8&&call.stage==1);const gh_game_mt before=init->random;uint8_t saved[0x26060];memcpy(saved,emit,sizeof(saved));
  for(unsigned retry=0;retry<2;retry++)C(gh_game_effect_create_00306528(&call,&creation)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x304db0&&!memcmp(&before,&init->random,sizeof(before))&&!memcmp(saved,emit,sizeof(saved)));r[0x248]^=1;
  actor2.resource.source.generation++;C(gh_game_effect_create_00306528(&call,&creation)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x304db0&&!memcmp(&before,&init->random,sizeof(before))&&!memcmp(saved,emit,sizeof(saved)));actor2.resource.source.generation--;
  effects->event_registered_41c=0;C(gh_game_effect_create_00306528(&call,&creation)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x304db0&&!memcmp(&before,&init->random,sizeof(before))&&!memcmp(saved,emit,sizeof(saved)));effects->event_registered_41c=1;
 }
 gh_effect_status status=gh_game_effect_create_00306528(&call,&creation);if(status)fprintf(stderr,"create%u pc%X row%u\n",status,call.frontier,call.row);C(!status&&call.complete&&call.count==(index==16?11u:2u));
 gh_game_mt expected=initial_mt;for(unsigned i=0;i<call.count;i++)if(!est.bytes[16+i*0x2f0+0x28e]){uint32_t raw;C(!gh_game_mt_next_0030f348(&expected,&raw));}C(!memcmp(&expected,&init->random,sizeof(expected)));
 C(!gh_effect_create_bind_trail_pools(effects,&pools));gh_display_state display={0};gh_game_motion_camera event_camera={0};C(!gh_display_state_from_elf(&display,elf,en)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));C(!gh_game_motion_camera_construct_00138be8(&event_camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE)&&!gh_event_camera_init_play_00004bd8(&link.components,init,&event_camera,&pc));gh_game_scene_tables scene={0};C(!gh_scene_actors_0012e670(&scene,&room));
 gh_effects_frame_globals globals={0};gh_game_scene_aux profile={0};uint32_t clock=0;C(!gh_effects_frame_globals_from_elf(&globals,elf,en));const gh_effects_frame_bindings update={.storage=creation.storage,.work=&work,.init=init,.globals=&globals,.profile=&profile,.clock=tick,.clock_context=&clock,.atan_coeff=camera.atan_coeff,.actors=&scene,.camera=&event_camera.camera,.display=&display,.policy=GH_STATIC_BINARY32_REFERENCE};unsigned complete=0,boundary=0,born=0,seen[1024]={0},trails=0,atlas=0;draw_capture draws={0};
 gh_stage_textures*textures=NULL;C(!gh_stage_textures_create(&textures));
 const gh_camera_projection_display cd={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};gh_event_camera_cut camera_cut;gh_event_camera_track track={.apply_motion=1};C(!gh_event_camera_cut_at(&data,index-1,&camera_cut)&&camera_cut.primary&&!gh_motion_open_mtb3(data.data,data.bytes,camera_cut.primary_offset,&track.track));
 const gh_effects_trans_bindings trans={.storage=creation.storage,.work=&work,.globals=&globals,.display=&display,.camera=&event_camera.camera,.init=init,.textures=textures,.emit=draw_emit,.context=&draws,.policy=GH_STATIC_BINARY32_REFERENCE,.cvt_policy=GH_FRAME_CHOP_REFERENCE};
 for(unsigned frame=0;frame<180;frame++){track.frame=(float)(frame<track.track.frames?frame:track.track.frames-1);C(!gh_game_motion_camera_set_001390b8(&event_camera,&track)&&!gh_game_motion_camera_move_00138600(&event_camera,init,&work,&cd,&pc));gh_game_effects_frame step={0};status=gh_game_effects_frame_update_0030f228(&step,&update);if(status){boundary=step.frontier;fprintf(stderr,"nextFX frame%u status%u PC%X emitter%u ESP%u stage%u\n",frame,status,boundary,step.emitter_index,step.esp_call.slot,step.stage);const gh_game_mt paused=init->random;C(gh_game_effects_frame_update_0030f228(&step,&update)==status&&step.frontier==boundary&&!memcmp(&paused,&init->random,sizeof(paused)));break;}complete++;
  if(frame<180){
 /* Keep the real cut camera path above; independently aim the same native
  * camera at the actual born atlas to exercise packets that it would cull
  * with this component's intentionally fixed actor pose. */
 uint8_t saved_camera[sizeof(event_camera.camera.fields)];memcpy(saved_camera,event_camera.camera.fields,sizeof(saved_camera));
 for(unsigned k=0;k<1024;k++){gh_effect_esp_view v;if(gh_effect_create_esp_at(effects,k,&v)||v.type!=8)continue;float target[4];C(!gh_effect_node_world_position_native(effects,0,k,v.serial,target,GH_STATIC_BINARY32_REFERENCE,&pc));float eye[3]={target[0],target[1],target[2]-20};memcpy(event_camera.camera.fields+0x200,target,12);memcpy(event_camera.camera.fields+0x210,eye,12);C(!gh_game_camera_project_00138740(&event_camera.camera,&cd,&pc));break;}
 gh_game_effects_trans call={0};C(!gh_effects_trans_begin_002fb310(&call));
 gh_effect_status ds=gh_game_effects_trans_002fb310(&call,&trans);while(ds&&call.pending&&call.frontier==0x2eaf70&&draws.attempts<=2){const gh_game_mt paused=init->random;const gh_effect_trans_packet pending=call.packet;ds=gh_game_effects_trans_002fb310(&call,&trans);C(!memcmp(&paused,&init->random,sizeof(paused)));if(ds)C(call.pending&&!memcmp(&pending,&call.packet,sizeof(pending)));}if(ds)fprintf(stderr,"DRAW frame%u status%u pc%X slot%u\n",frame,ds,call.frontier,call.esp_index);C(!ds&&call.complete);memcpy(event_camera.camera.fields,saved_camera,sizeof(saved_camera));}
  for(unsigned slot=0;slot<1024;slot++){gh_effect_esp_view v={0};if(gh_effect_create_esp_at(effects,slot,&v))continue;if(seen[slot]!=v.serial){seen[slot]=v.serial;born++;}if(v.type==8){C(gh_effect_event_esp08_is_bound(effects,&v));gh_effect_esp_view bad=v;bad.serial++;C(!gh_effect_event_esp08_is_bound(effects,&bad));bad=v;bad.actor=&actor.object.view;C(!gh_effect_event_esp08_is_bound(effects,&bad));effects->event_registered_41c=0;C(!gh_effect_event_esp08_is_bound(effects,&v));effects->event_registered_41c=1;bad=v;bad.record.size--;C(!gh_effect_event_esp08_is_bound(effects,&bad));atlas++;}if(v.type==0x15){C(gh_effect_event_ev25_copies15_bound(effects,&v)&&gh_effect_esp_type15_copies(effects,&v)==13);gh_effect_esp_view bad=v;bad.serial++;C(!gh_effect_event_ev25_copies15_bound(effects,&bad));}if(v.type==0x20){C(gh_effect_esp_trail_is_bound(effects,&v));gh_effect_esp_view bad=v;bad.serial++;C(!gh_effect_esp_trail_is_bound(effects,&bad));effects->event_registered_41c=0;C(!gh_effect_esp_trail_is_bound(effects,&v));effects->event_registered_41c=1;}if(v.type==9){C(gh_effect_esp_trail_is_bound(effects,&v));trails++;}}
 }
 fprintf(stderr,"EV25 EST%u complete%u born%u atlas%u trails%u boundary%X\n",index,complete,born,atlas,trails,boundary);C(complete==180&&!boundary&&born==(index==16?726u:2u)&&(index!=16||atlas==473));fprintf(stderr,"DRAW totals%u atlas25=%u atlas16=%u same-packet retries%u warps=%u\n",draws.count,draws.atlas25,draws.atlas16,draws.attempts,draws.warps);
 /* The next original cut begins with3062A8(flags4,all banks). It pauses
  * native children and marks emitters; actual subsequent FX passes own frees. */
 unsigned next_esp=0;const gh_game_mt before_stop=init->random;C(!gh_game_effect_sweep_003062a8(&creation.storage,&next_esp,4,-1,0,&pc)&&!memcmp(&before_stop,&init->random,sizeof(before_stop)));
 unsigned drain=0;for(;drain<600;drain++){unsigned live=0;for(unsigned j=0;j<8;j++)live|=word(emit+0x26000+j*4);for(unsigned j=0;j<32;j++)live|=word(esp+0x100000+j*4);if(!live)break;gh_game_effects_frame step={0};status=gh_game_effects_frame_update_0030f228(&step,&update);if(status)fprintf(stderr,"drain%u status%u PC%X\n",drain,status,step.frontier);C(!status);}
 C(drain<600);fprintf(stderr,"PASS original next-cut sweep and native drain%u all masks zero\n",drain);
 C(!gh_effect_create_begin_native_shutdown(effects)&&!gh_event_actor_factory_abort(&actor)&&!gh_event_actor_factory_abort(&actor2));free(effects);free(esp);free(emit);free(init);C(!gh_task_threads_destroy(threads));gh_game_objects_destroy(objects);gh_game_objects_destroy(global);C(!gh_game_event_resource_abort(&resource)&&!gh_game_event_module_abort(&module)&&!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));gh_stage_textures_destroy(textures);free(el16);free(el15);free(core);free(rd);free(elf);gh_disc_close(d);return 0;}

int main(int argc,char**argv){C(argc==2);C(!run_case(argv[1],16));C(!run_case(argv[1],17));return 0;}
