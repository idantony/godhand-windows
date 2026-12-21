#include "game_effect_node.h"
#include "game_esp_create.h"
#include "game_effects_frame.h"
#include "game_camera_envelope.h"
#include "game_actor_two_bone.h"
#include "game_effect_sprite.h"
#include "game_effects_trans.h"
#include "game_camera_projection.h"
#include "game_ray_static.h"
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t w(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static void put(void*p,uint32_t n){memcpy(p,&n,4);}
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
static gh_effect_esp_view view(gh_game_effects*e,unsigned i){gh_effect_esp_view v;C(!gh_effect_create_esp_at(e,i,&v));return v;}
static gh_effect_emitter_view emitter(gh_game_effects*e,unsigned i){gh_effect_emitter_view v;C(!gh_effect_create_emitter_at(e,i,&v));return v;}
typedef struct {unsigned slot;uint32_t serial;} created;
static created make(gh_esp_create_bindings*b,unsigned source){gh_effect_emitter_view v=emitter(b->storage.effects,source);gh_esp_create_call c={0};C(!gh_esp_create_begin_00300e30(&c,source,v.serial));C(!gh_game_esp_create_00300e30(&c,b)&&c.complete);return (created){c.slot,c.serial};}
static float value(const void*p){float n;memcpy(&n,p,4);return n;}
static void apply_double(double out[4],const uint8_t*m,const double*v){for(unsigned row=0;row<4;row++){out[row]=0;for(unsigned col=0;col<4;col++)out[row]+=(double)value(m+4*(col*4+row))*v[col];}}
typedef struct {gh_effect_trans_packet packet;unsigned calls,reject;} capture;
static gh_effect_status capture_emit(void*ctx,const gh_effect_trans_packet*p){capture*c=ctx;if(c->reject){c->reject--;return GH_EFFECT_UNSUPPORTED;}c->packet=*p;c->calls++;return GH_EFFECT_OK;}
int main(int argc,char**argv){C(argc==3);FILE*file=fopen(argv[2],"rb");C(file&&!fseek(file,0,SEEK_END));long bytes=ftell(file);C(bytes>0&&!fseek(file,0,SEEK_SET));uint8_t*elf=malloc((size_t)bytes);C(elf&&fread(elf,1,(size_t)bytes,file)==(size_t)bytes);fclose(file);gh_effects_frame_globals globals={0};gh_camera_envelope envelope={0};uint32_t f;C(!gh_effects_frame_globals_from_elf(&globals,elf,(size_t)bytes)&&!gh_game_camera_envelope_from_elf(&envelope,elf,(size_t)bytes,&f));
 gh_disc*disc;C(!gh_disc_open(argv[1],&disc));size_t cn,rn;uint8_t*core=load(disc,"etc/core.dat",&cn),*roombytes=load(disc,"st1/r100.dat",&rn);gh_bundle room;C(!gh_bundle_open(roombytes,rn,&room));gh_game_effects*e=calloc(1,sizeof(*e));uint8_t*esp=calloc(1,0x100180),*emit=calloc(1,0x26060);C(e&&esp&&emit&&!gh_game_effects_initialize_00305a68(e,esp,0x100180,emit,0x26060,core,cn,&room));gh_boot_work work={0};gh_game_mt random;gh_game_mt_seed_0030f2b0(&random,123);gh_effect_release_bindings storage={.effects=e,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060};gh_effect_create_bindings producer={.storage=storage,.work=&work,.random=&random};for(unsigned i=0;i<2;i++){gh_effect_create_call c={0};C(!gh_effect_create_ambient_begin_00305e88(&c,0)&&!gh_game_effect_create_00306528(&c,&producer)&&c.complete);}C(emitter(e,0).first_esp_child==-1&&emitter(e,1).first_esp_child==-1);
gh_game_scene_tables actors={0};C(!gh_scene_actors_0012e670(&actors,&room));gh_effect_create_call group={0};C(!gh_effect_create_ambient_begin_00305e88(&group,1)&&!gh_game_effect_create_00306528(&group,&producer)&&group.complete);gh_esp_create_bindings b={.storage=storage,.random=&random,.work=&work,.policy=GH_STATIC_BINARY32_REFERENCE,.globals=&globals,.actors=&actors,.atan_coeff=envelope.atan_coeff};static gh_game_init_state init;gh_game_init_state_initialize(&init);init.active_camera=&init.camera;gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&init.camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));gh_display_state display={0};C(!gh_display_state_from_elf(&display,elf,(size_t)bytes)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));gh_effect_sprite_camera config={.camera=&camera,.init=&init,.display=&display,.policy=GH_STATIC_BINARY32_REFERENCE,.cvt_policy=GH_FRAME_CHOP_REFERENCE};gh_camera_projection_display projection_display={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};gh_game_pl_camera unprojected=camera;C(!gh_game_camera_project_00138740(&camera,&projection_display,&f));gh_stage_textures*textures;C(!gh_stage_textures_create(&textures)&&!gh_stage_core_textures(textures,core,cn));/* Native TIM2 cache keys include the record pool. Direct channel
 * textures below retain the single registered VRAM identity. */
{
 C(cn>=0x4f200+8320&&!memcmp(core+0x4f200,"TIM2",4));
 gh_effect_view picture={.bytes=core+0x4f200,.size=8320};
 const gh_stage_material *a,*other,*repeat;
 C(!gh_effect_sprite_material_00151398(textures,picture,1,&a,&f));
 C(!gh_effect_sprite_material_00151398(textures,picture,2,&other,&f));
 C(!gh_effect_sprite_material_00151398(textures,picture,2,&repeat,&f)&&repeat==other);
 C(a!=other&&a->cache_pool==1&&other->cache_pool==2&&other->record_mode==2&&
   a->cache_id!=other->cache_id&&a->source==other->source&&a->rgba_bytes==other->rgba_bytes);
 C(!memcmp(a->rgba_gs,other->rgba_gs,a->rgba_bytes));
 C(!gh_stage_texture_forget_source_range(textures,picture.bytes,picture.size));
}
gh_stage_texture_cursor old_cursor;C(!gh_stage_texture_cursor_get(textures,&old_cursor));const gh_stage_material*first_material=NULL;gh_effect_view first_source={0};uint64_t material_id=0;const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};for(unsigned row=2;row<5;row++){created particle=make(&b,row);gh_effect_esp_view v=view(e,particle.slot);gh_effect_sprite_projection projected;config.camera=&unprojected;C(gh_effect_sprite_project_002fe0d8(e,particle.slot,particle.serial,&config,&projected,&f)==GH_EFFECT_UNSUPPORTED&&f==0x138740);config.camera=&camera;gh_effect_sprite_projection baseline={0};C(!gh_effect_sprite_project_002fe0d8(e,particle.slot,particle.serial,&config,&baseline,&f));printf("source%u withcold-testcamera visible%u depth%d\n",row,baseline.visible,baseline.original_depth);const float camera_target_fixture[]={0,0,0};C(!gh_effect_node_set_position_native(e,0,particle.slot,particle.serial,camera_target_fixture,&f)&&!gh_effect_sprite_project_002fe0d8(e,particle.slot,particle.serial,&config,&baseline,&f)&&baseline.visible);for(unsigned mode=0;mode<4;mode++){C(!fesetround(modes[mode])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));C(!gh_effect_sprite_project_002fe0d8(e,particle.slot,particle.serial,&config,&projected,&f)&&!memcmp(&baseline,&projected,sizeof(baseline))&&fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);}C(!fesetround(FE_TONEAREST));
/* Independent binary64 geometric oracle on actual nativecamera/localmatrix;
 * finite binary32 order may differ by <=2 GS subpixels, not hardwareclaim. */
double world[4]={value(v.payload+0xb0+48),value(v.payload+0xb0+52),value(v.payload+0xb0+56),1},camera_position[4];apply_double(camera_position,camera.fields+0x140,world);float aspect=value(v.payload+0x210),ax=value(v.payload+0x214),ay=value(v.payload+0x218);uint32_t flags=w(v.payload+0x11c);if(flags&0x10000000u)ax=1-ax;if(flags&0x8000000u)ay=1-ay;double points[4][4]={{aspect*ax,ay,0,1},{-aspect*(1-ax),ay,0,1},{aspect*ax,-(1-ay),0,1},{-aspect*(1-ax),-(1-ay),0,1}};for(unsigned k=0;k<4;k++){double position[4],clip[4];apply_double(position,v.payload+0x50,points[k]);for(unsigned j=0;j<3;j++)position[j]+=camera_position[j]-value(v.payload+0x50+48+j*4);position[3]=1;apply_double(clip,camera.fields+0x100,position);for(unsigned j=0;j<3;j++)C(fabs((double)baseline.xyz_fixed4[k][j]-trunc(clip[j]/clip[3]*16))<=2);C(fabs((double)baseline.q[k]-1/clip[3])<0.000001);}C(abs(baseline.original_depth-((int)(camera_position[2]*10)+50))<=1);
if(row==2){
 /* Fixed pixel dimensions around a projected anchor. Under a quarter turn
  * the corners swap axes, with the same Q and depth at all four vertices. */
 uint8_t saved_node[32],saved_shape[12];
 memcpy(saved_node,v.payload+0x20,sizeof(saved_node));memcpy(saved_shape,v.payload+0x210,12);
 const float geometry[8]={32,12,1,1,0,0,1.57079632679f,0},shape[3]={3,.25f,.75f};
 memcpy(v.payload+0x20,geometry,sizeof(geometry));memcpy(v.payload+0x210,shape,12);
 for(unsigned flip=0;flip<4;flip++){
  put(v.payload+0x11c,(flags&~0x18000000u)|0x200u|(flip<<27));
  gh_effect_sprite_projection screen={0};float scratch[4]={0};
  C(!gh_effect_sprite_project_track_uv_002fe0d8(e,particle.slot,particle.serial,&config,&screen,scratch,&f));
  C(screen.visible&&screen.center_q==baseline.center_q);
  for(unsigned k=0;k<4;k++){
   const int dx=(k&2?-12:0)+(flip&1?3:9),dy=(k&1?32:0)-(flip&2?24:8);
   C(abs(screen.xyz_fixed4[k][0]-baseline.center_fixed4[0]-16*dx)<=1);
   C(abs(screen.xyz_fixed4[k][1]-baseline.center_fixed4[1]-16*dy)<=1);
   C(screen.xyz_fixed4[k][2]==baseline.center_fixed4[2]);
   C(screen.q[k]==screen.center_q&&scratch[k]==screen.q[k]);
  }
 }
 memcpy(v.payload+0x20,saved_node,sizeof(saved_node));memcpy(v.payload+0x210,saved_shape,12);
 put(v.payload+0x11c,flags);
}
if(row==2){uint32_t original_flags=w(v.payload+0x11c);put(v.payload+0x11c,original_flags&~0x40000000u);gh_effect_sprite_projection world_aligned;C(!gh_effect_sprite_project_002fe0d8(e,particle.slot,particle.serial,&config,&world_aligned,&f)&&world_aligned.visible);for(unsigned k=0;k<4;k++){double world_point[4],clip[4];apply_double(world_point,v.payload+0xb0,points[k]);apply_double(clip,camera.fields,world_point);for(unsigned j=0;j<3;j++)C(fabs((double)world_aligned.xyz_fixed4[k][j]-trunc(clip[j]/clip[3]*16))<=2);}put(v.payload+0x11c,original_flags&~0x80000000u);
const float angles[]={.2f,.45f,-.1f},changed_yaw=1.1f;
float saved_angles[3];
memcpy(saved_angles,camera.fields+0x220,sizeof(saved_angles));
memcpy(camera.fields+0x220,angles,sizeof(angles));
gh_effect_sprite_projection billboard={0},same_billboard={0};
C(!gh_effect_sprite_project_002fe0d8(e,particle.slot,particle.serial,&config,&billboard,&f)&&billboard.visible);
C(memcmp(&billboard,&baseline,sizeof(billboard))!=0);
memcpy(camera.fields+0x224,&changed_yaw,4);
C(!gh_effect_sprite_project_002fe0d8(e,particle.slot,particle.serial,&config,&same_billboard,&f)&&
  !memcmp(&billboard,&same_billboard,sizeof(billboard)));
for(unsigned k=0;k<4;k++){
 double pitch=angles[0],roll=angles[2];
 double x=points[k][0]*cos(roll)-points[k][1]*sin(roll);
 double y=points[k][0]*sin(roll)+points[k][1]*cos(roll);
 double input[4]={x,y*cos(pitch),y*sin(pitch),1},position[4],clip[4];
 apply_double(position,v.payload+0x50,input);
 for(unsigned j=0;j<3;j++)position[j]+=camera_position[j]-value(v.payload+0x50+48+j*4);
 position[3]=1;
 apply_double(clip,camera.fields+0x100,position);
 for(unsigned j=0;j<3;j++)C(fabs((double)billboard.xyz_fixed4[k][j]-trunc(clip[j]/clip[3]*16))<=2);
 C(fabs((double)billboard.q[k]-1/clip[3])<.000001);
}
memcpy(camera.fields+0x220,saved_angles,sizeof(saved_angles));
put(v.payload+0x11c,original_flags);}
const gh_stage_material*material;C(!gh_effect_sprite_material_00151398(textures,v.texture,1,&material,&f)&&material&&material->source==v.texture.bytes&&material->width==256&&material->height==256&&material->psm==19&&material->rgba_bytes==262144);if(!first_material){first_material=material;first_source=v.texture;material_id=material->cache_id;C((uintptr_t)first_source.bytes>=(uintptr_t)core&&(uintptr_t)first_source.bytes-(uintptr_t)core<cn&&first_source.size<=cn-((uintptr_t)first_source.bytes-(uintptr_t)core));}else C(first_material==material&&material_id==material->cache_id);gh_stage_texture_cursor now;C(!gh_stage_texture_cursor_get(textures,&now)&&now.count==old_cursor.count+1);C(!gh_effect_sprite_material_00151398(textures,v.texture,2,&material,&f)&&material==first_material);
C(!gh_stage_texture_cursor_get(textures,&now)&&now.count==old_cursor.count+1);
C(gh_effect_sprite_material_00151398(textures,v.texture,3,&material,&f)==GH_EFFECT_UNSUPPORTED&&f==0x151398);gh_effect_view truncated=v.texture;truncated.size=47;C(gh_effect_sprite_material_00151398(textures,truncated,1,&material,&f)==GH_EFFECT_BOUNDS&&f==0x151688);
/* Originalfirstupdate is consumed before Trans: actualcolourmode1 has
 * fade15, so row0 alpha .3/15 quantizes toGS2, not opaque nativealpha. */
gh_esp_update_bindings update_bind={.storage=storage,.work=&work,.globals=&globals,.atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE};gh_esp_update_call first_update={0};C(!gh_game_esp_update_002fbed0(&first_update,&update_bind,particle.slot,particle.serial)&&first_update.complete&&!first_update.retired);C(!gh_effect_sprite_project_002fe0d8(e,particle.slot,particle.serial,&config,&baseline,&f)&&baseline.visible);
C(v.target120_known_null&&!w(v.payload+0x120));gh_effects_trans_bindings tb={.storage=storage,.work=&work,.globals=&globals,.display=&display,.policy=GH_STATIC_BINARY32_REFERENCE,.cvt_policy=GH_FRAME_CHOP_REFERENCE,.camera=&camera,.init=&init};gh_game_effects_trans trans={0};C(!gh_effects_trans_begin_002fb310(&trans));C(gh_game_effects_trans_002fb310(&trans,&tb)==GH_EFFECT_ARGUMENT&&trans.frontier==0x151398&&trans.call_stage==1);tb.textures=textures;C(gh_game_effects_trans_002fb310(&trans,&tb)==GH_EFFECT_UNSUPPORTED&&trans.frontier==0x2fec38&&trans.pending);gh_effect_trans_packet pending=trans.packet;const float moved_after_packet[]={100,100,100};C(!gh_effect_node_set_position_native(e,0,particle.slot,particle.serial,moved_after_packet,&f));capture output={.reject=1};tb.emit=capture_emit;tb.context=&output;C(gh_game_effects_trans_002fb310(&trans,&tb)==GH_EFFECT_UNSUPPORTED&&trans.pending&&!output.calls&&!memcmp(&pending,&trans.packet,sizeof(pending)));C(!gh_game_effects_trans_002fb310(&trans,&tb)&&trans.complete&&trans.enqueued==1&&output.calls==1&&!memcmp(&pending,&output.packet,sizeof(pending)));const gh_effect_trans_packet*draw=&output.packet;C(draw->kind==GH_EFFECT_PASS_SPRITE&&draw->source==GH_EFFECT_SURFACE_MATERIAL&&draw->prim==0x54&&draw->material==first_material&&draw->writes_tex0&&draw->tex0==first_material->source_tex0&&draw->writes_clamp&&!draw->clamp&&draw->inherited_sampler&&draw->restores_scene_target&&!draw->texture_flush_after&&draw->order.bank==2&&draw->order.depth==(uint32_t)baseline.original_depth);if(row==2)C(draw->quads[0].vertices[0].rgba==0x02667980u&&draw->alpha==UINT64_C(0x8000000044));C(draw->test==0x5000d&&draw->frame_mask==0xff000000u&&draw->zbuf==UINT64_C(0x13a0000f8));for(unsigned k=0;k<4;k++)C(draw->quads[0].vertices[k].x12_4==baseline.xyz_fixed4[k][0]&&draw->quads[0].vertices[k].y12_4==baseline.xyz_fixed4[k][1]&&draw->quads[0].vertices[k].z==((uint32_t)baseline.xyz_fixed4[k][2]>>4)&&draw->quads[0].vertices[k].q==baseline.q[k]);C(draw->quads[0].vertices[0].s==0&&draw->quads[0].vertices[0].t==0&&draw->quads[0].vertices[3].s==draw->quads[0].vertices[3].q&&draw->quads[0].vertices[3].t==draw->quads[0].vertices[3].q);C(!gh_effect_node_set_position_native(e,0,particle.slot,particle.serial,camera_target_fixture,&f));
const float far_outside[]={100000,0,20};
put(v.payload+0x254,0x3f800000);
C(!gh_effect_node_set_position_native(e,0,particle.slot,particle.serial,far_outside,&f));
C(!gh_effect_sprite_project_002fe0d8(e,particle.slot,particle.serial,&config,&projected,&f)&&!projected.visible);
C(!gh_effect_node_set_position_native(e,0,particle.slot,particle.serial,camera_target_fixture,&f));
C(!gh_effect_sprite_project_002fe0d8(e,particle.slot,particle.serial,&config,&projected,&f)&&projected.visible);
double shifted[4]={0,0,0,1},ray[3],length_squared=0,shifted_view[4],shifted_clip[4];
for(unsigned axis=0;axis<3;axis++){
    shifted[axis]=value(v.payload+0xb0+48+4*axis);
    ray[axis]=shifted[axis]-value(camera.fields+0x210+4*axis);
    length_squared+=ray[axis]*ray[axis];
}
C(length_squared>0);
for(unsigned axis=0;axis<3;axis++)shifted[axis]+=ray[axis]/sqrt(length_squared);
apply_double(shifted_view,camera.fields+0x140,shifted);
apply_double(shifted_clip,camera.fields+0x100,shifted_view);
C(abs(projected.original_depth-((int)(shifted_clip[3]*10)+50))<=1);
put(v.payload+0x254,0x7fc00000);
gh_effect_sprite_projection sentinel;
memset(&sentinel,0xa5,sizeof(sentinel));projected=sentinel;
C(gh_effect_sprite_project_002fe0d8(e,particle.slot,particle.serial,&config,&projected,&f)==GH_EFFECT_UNSUPPORTED&&f==0x2fde60&&!memcmp(&sentinel,&projected,sizeof(projected)));
C(!gh_effect_create_esp_abort_native(e,particle.slot,particle.serial));}
/* An unresolvedtarget cannot be converted to knownNULL by zeroing its
 * removed guesttoken. The producer's typed provenance remainsunknown. */
gh_effect_emitter_view source_unknown=emitter(e,2);put(source_unknown.payload+0x218,1);created unknown=make(&b,2);put(source_unknown.payload+0x218,0);gh_effect_esp_view unresolved=view(e,unknown.slot);C(!unresolved.target120_known_null&&w(unresolved.payload+0x120)==1);put(unresolved.payload+0x120,0);const float centered[]={0,0,0};C(!gh_effect_node_set_position_native(e,0,unknown.slot,unknown.serial,centered,&f));capture no_target={0};gh_effects_trans_bindings guarded={.storage=storage,.work=&work,.globals=&globals,.display=&display,.policy=GH_STATIC_BINARY32_REFERENCE,.cvt_policy=GH_FRAME_CHOP_REFERENCE,.camera=&camera,.init=&init,.textures=textures,.emit=capture_emit,.context=&no_target};gh_game_effects_trans guarded_call={0};C(!gh_effects_trans_begin_002fb310(&guarded_call));C(gh_game_effects_trans_002fb310(&guarded_call,&guarded)==GH_EFFECT_UNSUPPORTED&&guarded_call.frontier==0x2fec38&&!no_target.calls&&!guarded_call.enqueued);C(!gh_effect_create_esp_abort_native(e,unknown.slot,unknown.serial));
C(!gh_stage_texture_forget_source_range(textures,roombytes,rn));const gh_stage_material*after_room;C(!gh_effect_sprite_material_00151398(textures,first_source,1,&after_room,&f)&&after_room==first_material&&after_room->cache_id==material_id);gh_stage_channel retained;C(!gh_stage_texture_channel(textures,0,&retained)&&retained.source);C(!gh_stage_texture_forget_source_range(textures,first_source.bytes,first_source.size));C(gh_stage_texture_channel(textures,old_cursor.next_channel,&retained)==GH_STAGE_UNAVAILABLE);C(!gh_stage_texture_channel(textures,0,&retained)&&retained.source);gh_stage_textures_destroy(textures);gh_scene_ray_triangle_state_release(&actors);gh_effect_create_forget_on_owner_destroy(e);gh_disc_close(disc);free(e);free(esp);free(emit);free(core);free(roombytes);free(elf);puts("PASS actualR100 three1A projectedquads/canonicalcamera fourFEnv +independentdouble geometry and 147B60 pitch/roll with yaw cleared, outsideclip/unsupportedatomic, SAME existingtextureowner shared256x256PSMT8 material; noGPUclaim");return 0;}
