#define main original_skin_blend_test
#include "test_skinned_mesh_blend.c"
#undef main
#include "skinned_mesh_transform30.h"
int main(int argc,char**argv){
 C(argc==2);gh_disc *disc;C(!gh_disc_open(argv[1],&disc));size_t index;gh_disc_entry entry;C(!gh_disc_find(disc,"pl/pl00.dat",&index)&&!gh_disc_entry_at(disc,index,&entry));uint8_t *bytes=malloc((size_t)entry.size);C(bytes&&!gh_disc_read(disc,index,0,bytes,(size_t)entry.size));gh_disc_close(disc);
 gh_bundle bundle;gh_bundle_entry md;gh_model_view model;C(!gh_bundle_open(bytes,(size_t)entry.size,&bundle)&&!gh_bundle_find(&bundle,"MD",0,&md)&&!gh_model_open_scr(md.bytes,md.size,&model));
 float palette[42][16]={0};for(unsigned i=0;i<42;i++){palette[i][0]=1+(float)i/64;palette[i][5]=.5f+(float)i/128;palette[i][10]=1.5f;palette[i][1]=-.125f;palette[i][4]=.25f;palette[i][6]=.0625f;palette[i][8]=-.03125f;palette[i][12]=(float)i/16;palette[i][13]=-(float)i/32;palette[i][14]=.125f;palette[i][15]=1;}
 gh_skinned_program2_inputs in={.palette=(uint8_t*)palette,.palette_bytes=sizeof(palette),.part_count=42,.fog=64};for(unsigned k=0;k<4;k++){in.screen[k*5]=1;in.normal_light[k*5]=1;in.light_color[k*5]=.25f;}in.clip[15]=1;in.normal_light[12]=.5f;in.normal_light[13]=.7f;in.normal_light[14]=.9f;in.normal_light[15]=.8f;in.light_color[12]=.1f;in.light_color[13]=.2f;in.light_color[14]=.3f;in.light_color[15]=.5f;in.uv[0]=.125f;in.uv[1]=-.25f;
 gh_skinned_program30_inputs spec={.base=in,.half_vector={.25f,.5f,.75f},.squarings=3};
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};uint64_t reference=0;size_t vertices=0,triangles=0;
 for(unsigned mode=0;mode<4;mode++) {C(!fesetround(modes[mode]));uint64_t h=0;for(size_t mesh=0;mesh<model.mesh_count;mesh++){size_t stream_count;C(!gh_skinned_mesh_stream_count(&model,mesh,&stream_count));for(size_t stream=0;stream<stream_count;stream++){gh_skinned_mesh_stream s;size_t batches;C(!gh_skinned_mesh_stream_at(&model,mesh,stream,&s)&&!gh_skinned_mesh_batch_count(&s,&batches));for(size_t b=0;b<batches;b++){
  gh_static_gs_vertex out[26];uint32_t indices[72];gh_static_geometry_result result;gh_static_transform_frontier frontier;C(!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));int flags=fetestexcept(FE_ALL_EXCEPT);C(!gh_skinned_transform_program30_batch(&s,b,&spec,GH_STATIC_BINARY32_REFERENCE,out,26,indices,72,&result,&frontier));C(fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==flags&&result.primitive==0x7c);
  h=hash(h,out,result.vertices*sizeof(*out));h=hash(h,indices,result.triangles*3*sizeof(*indices));
  if(!mode){vertices+=result.vertices;triangles+=result.triangles;for(size_t v=0;v<result.vertices;v++){gh_skinned_mesh_vertex raw;C(!gh_skinned_mesh_vertex_at(&s,b*24+v,&raw));long double position[3],normal[3];oracle(&raw,palette,position,normal);for(unsigned k=0;k<3;k++)C(llabs((long long)out[v].xyz_fixed4[k]-(long long)(position[k]*16))<=1);for(unsigned k=0;k<2;k++){long double uv=(long double)raw.uv[k]/4096+in.uv[k];C(fabsl(out[v].stq[k]-uv)<.000001L);}C(out[v].stq[2]==1&&out[v].fog_fixed4==1024);for(unsigned k=0;k<4;k++){long double n=normal[k<3?k:0];if(n<0)n=0;long double light=k==3?.5L:n*.25L+in.light_color[12+k];long double color=raw.color[k]*in.normal_light[12+k]*light;if(k==3){long double shine=0;for(unsigned axis=0;axis<3;axis++)shine+=normal[axis]*spec.half_vector[axis];if(shine<0)shine=0;if(shine>1)shine=1;for(unsigned power=0;power<spec.squarings;power++)shine*=shine;color*=shine;}if(color>255)color=255;C(llabs((long long)out[v].rgba[k]-(long long)color)<=1);}}}
 }}}if(!mode)reference=h;else C(h==reference);}
 C(vertices>3000&&!fesetround(FE_TONEAREST));gh_skinned_mesh_stream s;C(!gh_skinned_mesh_stream_at(&model,0,0,&s));gh_skinned_mesh_vertex first_raw;C(!gh_skinned_mesh_vertex_at(&s,0,&first_raw)&&first_raw.color[3]);float unit_palette[42][16]={0};for(unsigned i=0;i<42;i++)for(unsigned k=0;k<4;k++)unit_palette[i][k*5]=1;gh_skinned_program30_inputs quant=spec;quant.base.palette=(uint8_t*)unit_palette;quant.base.palette_bytes=sizeof(unit_palette);quant.base.normal_light[15]=1.5f/(float)first_raw.color[3];quant.base.light_color[15]=1;quant.squarings=1;gh_skinned_blend_result blended;uint32_t fp;C(!gh_skinned_mesh_blend_program2(&first_raw,unit_palette,42,GH_STATIC_BINARY32_REFERENCE,&blended,&fp));float norm=0;for(unsigned k=0;k<3;k++)norm+=blended.normal[k]*blended.normal[k];C(norm>0);for(unsigned k=0;k<3;k++)quant.half_vector[k]=blended.normal[k]*(sqrtf(.75f)/norm);
 gh_static_gs_vertex highlighted[26];uint32_t hi[72];gh_static_geometry_result hr;gh_static_transform_frontier hf;C(!gh_skinned_transform_program30_batch(&s,0,&quant,GH_STATIC_BINARY32_REFERENCE,highlighted,26,hi,72,&hr,&hf)&&highlighted[0].rgba[3]==1);C((uint32_t)(1.0f*.75f)==0);/* truncating1.5 BEFORE highlight would give0, proving actual float ordering */
 /* Original VU3C8 is upper-only MINI, followed by signed FTOI0 at3D0.
  * A negative fractional highlight truncates toward zero and packs low8;
  * a finite negative overflow saturates to INT32_MIN before packing. */
 quant.base.normal_light[15] = -1.5f / (float)first_raw.color[3];
 C(!gh_skinned_transform_program30_batch(&s, 0, &quant, GH_STATIC_BINARY32_REFERENCE, highlighted, 26, hi,
                                         72, &hr, &hf) &&
   highlighted[0].rgba[3] == 255);
 quant.base.normal_light[15] = -0x1p40f / (float)first_raw.color[3];
 C(!gh_skinned_transform_program30_batch(&s, 0, &quant, GH_STATIC_BINARY32_REFERENCE, highlighted, 26, hi,
                                         72, &hr, &hf) &&
   highlighted[0].rgba[3] == 0);
 quant.base.normal_light[15] = 1024.0f / (float)first_raw.color[3];
 C(!gh_skinned_transform_program30_batch(&s, 0, &quant, GH_STATIC_BINARY32_REFERENCE, highlighted, 26, hi,
                                         72, &hr, &hf) &&
   highlighted[0].rgba[3] == 255);
 gh_static_gs_vertex out[26],before[26];memset(out,0xa5,sizeof(out));memcpy(before,out,sizeof(out));uint32_t indices[72];gh_static_geometry_result result;gh_static_transform_frontier frontier;spec.base.screen[15]=0x1p-140f;C(gh_skinned_transform_program30_batch(&s,0,&spec,GH_STATIC_BINARY32_REFERENCE,out,26,indices,72,&result,&frontier)==GH_STATIC_UNSUPPORTED&&frontier.vu_byte_pc==0x280&&!memcmp(out,before,sizeof(out)));spec.base.screen[15]=1;spec.squarings=0;C(gh_skinned_transform_program30_batch(&s,0,&spec,GH_STATIC_BINARY32_REFERENCE,out,26,indices,72,&result,&frontier)==GH_STATIC_UNSUPPORTED&&frontier.vu_byte_pc==0x3a8&&!memcmp(out,before,sizeof(out)));spec.squarings=3;spec.base.part_count=1;spec.base.palette_bytes=64;C(gh_skinned_transform_program30_batch(&s,0,&spec,GH_STATIC_BINARY32_REFERENCE,out,26,indices,72,&result,&frontier)==GH_STATIC_BOUNDS&&frontier.vu_byte_pc==0x148&&!memcmp(out,before,sizeof(out)));
 free(bytes);printf("PASS actual PL00 %zu batch vertices/%zu triangles, program30 actual repeated-square highlight alpha + shared skin/light/STQ/XYZF2/fog/ADC, vertex-first longdouble oracle, fourFEnv/atomic errors; explicit numeric pose only, no GPU/frame claim\n",vertices,triangles);return 0;
}
