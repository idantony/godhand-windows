#define main original_skin_blend_test
#include "test_skinned_mesh_blend.c"
#undef main
#include "skinned_mesh_transform2.h"
int main(int argc,char**argv){
 C(argc==2);gh_disc *disc;C(!gh_disc_open(argv[1],&disc));size_t index;gh_disc_entry entry;C(!gh_disc_find(disc,"pl/pl00.dat",&index)&&!gh_disc_entry_at(disc,index,&entry));uint8_t *bytes=malloc((size_t)entry.size);C(bytes&&!gh_disc_read(disc,index,0,bytes,(size_t)entry.size));gh_disc_close(disc);
 gh_bundle bundle;gh_bundle_entry md;gh_model_view model;C(!gh_bundle_open(bytes,(size_t)entry.size,&bundle)&&!gh_bundle_find(&bundle,"MD",0,&md)&&!gh_model_open_scr(md.bytes,md.size,&model));
 float palette[42][16]={0};for(unsigned i=0;i<42;i++){palette[i][0]=1+(float)i/64;palette[i][5]=.5f+(float)i/128;palette[i][10]=1.5f;palette[i][1]=-.125f;palette[i][4]=.25f;palette[i][6]=.0625f;palette[i][8]=-.03125f;palette[i][12]=(float)i/16;palette[i][13]=-(float)i/32;palette[i][14]=.125f;palette[i][15]=1;}
 gh_skinned_program2_inputs in={.palette=(uint8_t*)palette,.palette_bytes=sizeof(palette),.part_count=42,.fog=64};for(unsigned k=0;k<4;k++){in.screen[k*5]=1;in.normal_light[k*5]=1;in.light_color[k*5]=.25f;}in.clip[15]=1;in.normal_light[12]=.5f;in.normal_light[13]=.7f;in.normal_light[14]=.9f;in.normal_light[15]=.8f;in.light_color[12]=.1f;in.light_color[13]=.2f;in.light_color[14]=.3f;in.light_color[15]=.5f;in.uv[0]=.125f;in.uv[1]=-.25f;
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};uint64_t reference=0;size_t vertices=0,triangles=0;
 for(unsigned mode=0;mode<4;mode++) {C(!fesetround(modes[mode]));uint64_t h=0;for(size_t mesh=0;mesh<model.mesh_count;mesh++){size_t stream_count;C(!gh_skinned_mesh_stream_count(&model,mesh,&stream_count));for(size_t stream=0;stream<stream_count;stream++){gh_skinned_mesh_stream s;size_t batches;C(!gh_skinned_mesh_stream_at(&model,mesh,stream,&s)&&!gh_skinned_mesh_batch_count(&s,&batches));for(size_t b=0;b<batches;b++){
  gh_static_gs_vertex out[26];uint32_t indices[72];gh_static_geometry_result result;gh_static_transform_frontier frontier;C(!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));int flags=fetestexcept(FE_ALL_EXCEPT);C(!gh_skinned_transform_program2_batch(&s,b,&in,GH_STATIC_BINARY32_REFERENCE,out,26,indices,72,&result,&frontier));C(fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==flags&&result.primitive==0x7c);
  h=hash(h,out,result.vertices*sizeof(*out));h=hash(h,indices,result.triangles*3*sizeof(*indices));
  if(!mode){vertices+=result.vertices;triangles+=result.triangles;for(size_t v=0;v<result.vertices;v++){gh_skinned_mesh_vertex raw;C(!gh_skinned_mesh_vertex_at(&s,b*24+v,&raw));long double position[3],normal[3];oracle(&raw,palette,position,normal);for(unsigned k=0;k<3;k++)C(llabs((long long)out[v].xyz_fixed4[k]-(long long)(position[k]*16))<=1);for(unsigned k=0;k<2;k++){long double uv=(long double)raw.uv[k]/4096+in.uv[k];C(fabsl(out[v].stq[k]-uv)<.000001L);}C(out[v].stq[2]==1&&out[v].fog_fixed4==1024);for(unsigned k=0;k<4;k++){long double n=normal[k<3?k:0];if(n<0)n=0;long double light=k==3?.5L:n*.25L+in.light_color[12+k];long double color=raw.color[k]*in.normal_light[12+k]*light;if(color>255)color=255;C(llabs((long long)out[v].rgba[k]-(long long)color)<=1);}}}
 }}}if(!mode)reference=h;else C(h==reference);}
 C(vertices>3000&&!fesetround(FE_TONEAREST));gh_skinned_mesh_stream s;C(!gh_skinned_mesh_stream_at(&model,0,0,&s));gh_static_gs_vertex out[26],before[26];memset(out,0xa5,sizeof(out));memcpy(before,out,sizeof(out));uint32_t indices[72];gh_static_geometry_result result;gh_static_transform_frontier frontier;in.screen[15]=0x1p-140f;C(gh_skinned_transform_program2_batch(&s,0,&in,GH_STATIC_BINARY32_REFERENCE,out,26,indices,72,&result,&frontier)==GH_STATIC_UNSUPPORTED&&frontier.vu_byte_pc==0x290&&!memcmp(out,before,sizeof(out)));in.screen[15]=1;in.part_count=1;in.palette_bytes=64;C(gh_skinned_transform_program2_batch(&s,0,&in,GH_STATIC_BINARY32_REFERENCE,out,26,indices,72,&result,&frontier)==GH_STATIC_BOUNDS&&frontier.vu_byte_pc==0x148&&!memcmp(out,before,sizeof(out)));
 in.part_count=42;
 in.palette_bytes=sizeof(palette);
 gh_skinned_mesh_vertex first;
 C(!gh_skinned_mesh_vertex_at(&s,0,&first)&&first.color[3]>0);
 in.light_color[15]=1.0f;
 in.normal_light[15]=-.5f/first.color[3];
 C(!gh_skinned_transform_program2_batch(&s,0,&in,GH_STATIC_BINARY32_REFERENCE,out,26,indices,72,&result,&frontier));
 C(out[0].rgba[3]==0);
 in.normal_light[15]=-1.5f/first.color[3];
 C(!gh_skinned_transform_program2_batch(&s,0,&in,GH_STATIC_BINARY32_REFERENCE,out,26,indices,72,&result,&frontier));
 C(out[0].rgba[3]==255);
 /* Controlled palette on an actual PL00 stream. A zero normal reflects
  * the entire view back. Neither texture offsets nor perspective W enter STQ. */
 float flat[42][16] = {0};
 gh_skinned_program2_inputs env = in;
 env.palette = (const uint8_t *)flat;
 env.screen[15] = 4;
 env.uv[0] = NAN;
 env.uv[1] = NAN;
 env.normal_light[15] = 256.0f;
 const float eye[3] = {3, -4, 0};
 const float zero[3] = {0};
 for (unsigned m = 0; m < 4; m++) {
   C(!fesetround(modes[m]));
   C(!feclearexcept(FE_ALL_EXCEPT) && !feraiseexcept(FE_DIVBYZERO));
   C(!gh_skinned_transform_program32_batch(&s, 0, &env, eye, GH_STATIC_BINARY32_REFERENCE, out, 26, indices,
                                           72, &result, &frontier));
   C(fegetround() == modes[m] && fetestexcept(FE_ALL_EXCEPT) == FE_DIVBYZERO);
   C(result.vertices > 0 && out[0].rgba[3] == 128);
   for (size_t i = 0; i < result.vertices; i++)
     C(fabsf(out[i].stq[0] - .2f) < .000001f && fabsf(out[i].stq[1] + .9f) < .000001f &&
       out[i].stq[2] == 1);
 }
 C(!fesetround(FE_TONEAREST));
 memcpy(before, out, sizeof(out));
 C(gh_skinned_transform_program32_batch(&s, 0, &env, zero, GH_STATIC_BINARY32_REFERENCE, out, 26, indices,
                                        72, &result, &frontier) == GH_STATIC_UNSUPPORTED &&
   frontier.vu_byte_pc == 0x4b8 && !memcmp(out, before, sizeof(out)));
 C(gh_skinned_transform_program32_batch(&s, 0, &env, NULL, GH_STATIC_BINARY32_REFERENCE, out, 26, indices,
                                        72, &result, &frontier) == GH_STATIC_ARGUMENT);
 env.normal_light[15] = -1;
 C(!gh_skinned_transform_program32_batch(&s, 0, &env, eye, GH_STATIC_BINARY32_REFERENCE, out, 26, indices,
                                         72, &result, &frontier) &&
   !out[0].rgba[3]);
 puts(
     "PASS program32 reflected STQ, finite eye and zero-length handling, alpha bounds and four rounding modes");
 free(bytes);printf("PASS actual PL00 %zu batch vertices/%zu triangles, program2 skin+light/STQ/XYZF2/fog/ADC, vertex-first longdouble oracle, fourFEnv/atomic errors; explicit numeric pose only, no GPU/frame claim\n",vertices,triangles);return 0;
}
