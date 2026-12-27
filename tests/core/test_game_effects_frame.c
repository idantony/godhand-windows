#include "game_effects_frame.h"
#include "game_actor_two_bone.h"
#include "game_camera_envelope.h"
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
static uint32_t clock_word(void*raw){uint32_t*p=raw;*p+=3;return *p;}
#include "ssd_radial_fixture.inc"
#include "r702_ssd_fixture.inc"
int main(int argc,char**argv){C(argc==3);FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long en=ftell(f);C(en>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)en);C(elf&&fread(elf,1,(size_t)en,f)==(size_t)en);fclose(f);gh_effects_frame_globals globals={0};C(!gh_effects_frame_globals_from_elf(&globals,elf,(size_t)en)&&globals.initialized&&!globals.factor_741dc0&&!globals.region_mask_741db0&&!globals.region_active_741db8&&!globals.emitter_count_3c3bc0);C(gh_effects_frame_globals_from_elf(&globals,elf,(size_t)en)==GH_EFFECT_UNSUPPORTED);
 gh_camera_envelope envelope={0};uint32_t frontier;C(!gh_game_camera_envelope_from_elf(&envelope,elf,(size_t)en,&frontier));const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};for(unsigned mode=0;mode<4;mode++){float matrix[16]={0},out[4]={9,9,9,123};for(unsigned j=0;j<4;j++)matrix[j*5]=1;float before[16];memcpy(before,matrix,64);C(!fesetround(modes[mode])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));C(!gh_actor_matrix_extract_euler_00147c88(matrix,envelope.atan_coeff,out,GH_STATIC_BINARY32_REFERENCE,&frontier));C(!memcmp(before,matrix,64)&&w(out)==0&&w(out+1)==0x80000000&&w(out+2)==0&&out[3]==123);C(fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);matrix[0]=0;out[0]=9;C(gh_actor_matrix_extract_euler_00147c88(matrix,envelope.atan_coeff,out,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_ACTOR_MOTION_UNSUPPORTED&&frontier==0x148160&&out[0]==9);}
 C(!fesetround(FE_TONEAREST));gh_disc*d;C(!gh_disc_open(argv[1],&d));check_ssd_radial(d,elf,(size_t)en);check_r702_ssd(d,elf,(size_t)en);size_t core_n,room_n,pl_n;uint8_t*core=load(d,"etc/core.dat",&core_n),*roombytes=load(d,"st1/r100.dat",&room_n),*pl=load(d,"pl/pl00.dat",&pl_n);gh_bundle room,model_bundle;gh_bundle_entry md,tm;C(!gh_bundle_open(roombytes,room_n,&room)&&!gh_bundle_open(pl,pl_n,&model_bundle)&&!gh_bundle_find(&model_bundle,"MD",0,&md)&&!gh_bundle_find(&model_bundle,"TM3",0,&tm));gh_game_effects*effects=calloc(1,sizeof(*effects));uint8_t*esp=calloc(1,0x100180),*emit=calloc(1,0x26060);C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_n,&room));C(effects->ssd.bytes&&effects->ear.bytes&&w(effects->ear.bytes)==2);
 gh_game_init_state*init=calloc(1,sizeof(*init));C(init);gh_boot_work work={0};uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));gh_game_scene_aux profile={0};uint32_t clock=10;gh_effects_frame_bindings b={.storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060},.work=&work,.init=init,.current_player=&player,.globals=&globals,.profile=&profile,.clock=clock_word,.clock_context=&clock,.atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE};gh_game_effects_frame call={0};
 /* A truly empty bitmap still requests real R100 ambient. A private malformed
  * first type demonstrates that the original pending call cannot be swallowed
  * after414 is marked. Repair resumes SAME EST, pool and RNG. */
 gh_effect_view original_ssd=effects->ssd;uint8_t*private_ssd=malloc(original_ssd.size);C(private_ssd);memcpy(private_ssd,original_ssd.bytes,original_ssd.size);effects->ssd=(gh_effect_view){private_ssd,original_ssd.size};size_t est_base=16+w(private_ssd+20),first_est=est_base+16+w(private_ssd+est_base+16);C(w(private_ssd+first_est)==0x545345&&w(private_ssd+first_est+4)==1);uint8_t type=private_ssd[first_est+16+0x128];C(!type);private_ssd[first_est+16+0x128]=1;gh_game_mt_seed_0030f2b0(&init->random,123);gh_game_mt expected_mt=init->random;
 C(gh_game_effects_frame_update_0030f228(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x304d70&&call.stage==2&&call.ambient_pending==1&&call.ambient_started&&call.ambient_index==0&&effects->field414==1&&!globals.factor_741dc0&&clock==13&&!globals.emitter_count_3c3bc0&&!w(emit+0x26000));uint32_t mask=globals.region_mask_741db0;gh_game_effects_frame copied=call;C(gh_game_effects_frame_update_0030f228(&copied,&b)==GH_EFFECT_ARGUMENT);for(unsigned i=0;i<3;i++)C(gh_game_effects_frame_update_0030f228(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x304d70&&effects->field414==1&&globals.region_mask_741db0==mask&&clock==13&&!memcmp(&expected_mt,&init->random,sizeof(expected_mt)));
 private_ssd[first_est+16+0x128]=0;put(private_ssd+first_est+16+0x230,0x3f800000);C(gh_game_effects_frame_update_0030f228(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x30a370&&call.ambient_call.stage==3&&w(emit+0x26000)==0x80000000);gh_game_mt after_alloc=init->random;uint32_t allocated_seed=w(emit+0x220);for(unsigned retry=0;retry<3;retry++)C(gh_game_effects_frame_update_0030f228(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x30a370&&!memcmp(&after_alloc,&init->random,sizeof(after_alloc))&&w(emit+0x220)==allocated_seed&&w(emit+0x26000)==0x80000000);put(private_ssd+first_est+16+0x230,0);C(!gh_game_effects_frame_update_0030f228(&call,&b)&&!call.stage&&globals.factor_741dc0==0x3f800000);gh_effect_emitter_view ambient;C(!gh_effect_create_emitter_at(effects,0,&ambient)&&ambient.initialized&&!ambient.actor&&!ambient.selector&&!ambient.model&&!ambient.part&&ambient.payload==emit&&ambient.record.bytes==private_ssd+first_est+16);C(w(emit+0x118)==0x40&&w(emit+0x110)==0x2200&&emit[0x18c]==3&&!emit[0x18d]&&!emit[0x18e]&&!ambient.draw_padding215_known);unsigned ambient_rows=0;for(unsigned i=0;i<256;i++)if(w(emit+0x26000+(i>>5)*4)&(0x80000000u>>(i&31))){gh_effect_emitter_view v;C(!gh_effect_create_emitter_at(effects,i,&v)&&v.initialized&&w(v.payload+0x118)==0x40&&!v.actor);uint32_t seed=v.record.bytes[0x28e];if(!seed)C(!gh_game_mt_next_0030f348(&expected_mt,&seed));C(w(v.payload+0x220)==seed);ambient_rows++;}C(ambient_rows>=1&&!memcmp(&expected_mt,&init->random,sizeof(expected_mt)));
 /* Bank3 must not inherit the non-bank3 Work5E4bit40 config|2 mutation. */
 put((uint8_t*)&work+0x5e4,0x40);gh_effect_create_bindings ambient_bind={.storage=b.storage,.work=&work,.random=&init->random};gh_effect_create_call ambient_direct={0};C(!gh_effect_create_ambient_begin_00305e88(&ambient_direct,0)&&!gh_game_effect_create_00306528(&ambient_direct,&ambient_bind)&&ambient_direct.complete&&ambient_direct.original_return==1);C(!gh_effect_create_emitter_at(effects,ambient_rows,&ambient)&&w(ambient.payload+0x118)==0x40);put((uint8_t*)&work+0x5e4,0);
 gh_effect_create_request unverified={.bank=3,.index=0,.mode=0x2200,.selector=-1};gh_effect_create_call rejected={0};C(!gh_effect_create_begin(&rejected,&unverified)&&gh_game_effect_create_00306528(&rejected,&ambient_bind)==GH_EFFECT_UNSUPPORTED&&rejected.frontier==0x305fb0);
 /* Next original frame reaches real matrix/timer/count, then exactly the
  * first unported ESP allocator. Error retry must not advance time again. */
 /* Keep other real created emitters paused for this single-source init
  * fixture; actual boot must use its own complete original bitmap state. */
 for(unsigned i=1;i<=ambient_rows;i++){unsigned off=(i>>5)*4;put(emit+0x26020+off,w(emit+0x26020+off)|(0x80000000u>>(i&31)));}
 uint16_t image_bank=(uint16_t)(private_ssd[first_est+16+0x28c]|(unsigned)private_ssd[first_est+16+0x28d]<<8);private_ssd[first_est+16+0x28c]=0x48;private_ssd[first_est+16+0x28d]=0;gh_game_mt before_particle=init->random,after_particle=init->random;uint32_t particle_seed;C(!gh_game_mt_next_0030f348(&after_particle,&particle_seed));
 private_ssd[first_est+16+0x133]=0x11;C(gh_game_effects_frame_update_0030f228(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x2faca8&&call.emitter_stage==5&&call.esp_call.stage==0&&!w(esp+0x100000)&&!memcmp(&before_particle,&init->random,sizeof(before_particle)));for(unsigned retry=0;retry<3;retry++)C(gh_game_effects_frame_update_0030f228(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x2faca8&&!w(esp+0x100000)&&!memcmp(&before_particle,&init->random,sizeof(before_particle)));private_ssd[first_est+16+0x133]=6;
 C(gh_game_effects_frame_update_0030f228(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x3060b0&&call.emitter_stage==5&&call.emitter_spawn_count==1&&call.esp_started&&call.esp_call.stage==3&&w(esp+0x100000)==0x80000000&&w(emit+0x180)==0x3f800000&&w(emit+0x228)==0x3f800000&&w(emit+0x30)==0&&w(emit+0x34)==0x80000000&&w(emit+0x38)==0&&w(emit+0x114)==0x800000&&w(emit+0x220)==particle_seed&&!memcmp(&after_particle,&init->random,sizeof(after_particle))&&memcmp(&before_particle,&after_particle,sizeof(after_particle)));
 gh_effect_esp_view particle;C(!gh_effect_create_esp_at(effects,0,&particle)&&particle.type==6&&!particle.initialized&&particle.payload==esp&&particle.payload_size==0x400&&particle.record.bytes==private_ssd+first_est+16&&!particle.actor&&!particle.selector&&particle.emitter_serial==call.emitter_serial&&particle.serial==call.esp_call.serial&&w(esp+0xf0)==0x44e6d8&&esp[0x102]==6&&w(esp+0x11c)==0x6000000&&w(esp+0x188)==0x3f800000&&w(esp+0x194)==0x3f800000&&w(esp+0x28c)==0x3f800000&&w(esp+0x29c)==0x3f800000&&w(esp+0x104)==0x40&&w(esp+0x220)==particle_seed&&!w(esp+0x110)&&w(esp+0x10c)==0x2200);
 uint8_t retained[0x260],retained_esp[0x400];memcpy(retained,emit,sizeof(retained));memcpy(retained_esp,esp,sizeof(retained_esp));gh_esp_create_call copied_particle=call.esp_call;gh_esp_create_bindings particle_bind={.storage=b.storage,.random=&init->random,.work=&work,.policy=GH_STATIC_BINARY32_REFERENCE,.globals=&globals};C(gh_game_esp_create_00300e30(&copied_particle,&particle_bind)==GH_EFFECT_ARGUMENT);
 for (unsigned fm = 0; fm < 4; fm++) {
   C(!fesetround(modes[fm]) && !feclearexcept(FE_ALL_EXCEPT) && !feraiseexcept(FE_DIVBYZERO));
   C(gh_game_effects_frame_update_0030f228(&call, &b) == GH_EFFECT_UNSUPPORTED &&
     call.frontier == 0x3060b0 && call.emitter_spawn_count == 1 &&
     !memcmp(retained, emit, sizeof(retained)) && !memcmp(retained_esp, esp, sizeof(retained_esp)) &&
     !memcmp(&after_particle, &init->random, sizeof(after_particle)));
   C(fegetround() == modes[fm] && fetestexcept(FE_ALL_EXCEPT) == FE_DIVBYZERO);
 }
 C(!fesetround(FE_TONEAREST)); /* Original1F7EF0 has no +/-pi guard: a large authored signed phase
  * step is not itself malformed. Finish this same real constructor,
  * then inject a genuine nonfinite scale-velocity multiplier. This
  * fixture reaches2FD378 at Update stage9 before any radial wave;
  * retain its atomic-retry and no-extra-RNG negative case. */
 private_ssd[first_est + 16 + 0x3c] = 0xff;
 private_ssd[first_est + 16 + 0x3d] = 0x7f;
 private_ssd[first_est + 16 + 0x28c] = (uint8_t)image_bank;
 private_ssd[first_est + 16 + 0x28d] = (uint8_t)(image_bank >> 8);
 C(!gh_game_esp_create_00300e30(&call.esp_call, &call.esp_call.b) && call.esp_call.complete &&
   call.esp_call.stage == 12);
 put(esp + 0x154, 0x7fc00000u);
 C(gh_game_effects_frame_update_0030f228(&call, &b) == GH_EFFECT_UNSUPPORTED && call.frontier == 0x2fd078 &&
   call.esp_update.stage == 9 && call.esp_call.complete && call.esp_call.stage == 12);
 uint32_t local_seed = particle_seed * UINT32_C(0x19660d) + UINT32_C(0x3c6ef35f);
 local_seed = local_seed * UINT32_C(0x19660d) + UINT32_C(0x3c6ef35f);
 for (unsigned draw = 0; draw < 16; draw++)
   local_seed = local_seed * UINT32_C(0x19660d) + UINT32_C(0x3c6ef35f);
 C(call.emitter.record.bytes[0x291] == 1 && call.emitter.record.bytes[0x292] == 1);
 C(w(esp + 0x220) == local_seed && w(emit + 0x220) == particle_seed && w(emit + 0x1e8) == 0x40 &&
   w(esp + 0x11c) == 0xe7000000 && w(esp + 0x20) == 0x3f800000 && w(esp + 0x24) == 0x3f800000 &&
   w(esp + 0x28) == 0x3f800000 && w(esp + 0x144) == 0x3f800000 && w(esp + 0x148) == 0x3f800000 &&
   !memcmp(&after_particle, &init->random, sizeof(after_particle)));
 memcpy(retained_esp, esp, sizeof(retained_esp));
 for (unsigned fm = 0; fm < 4; fm++) {
   C(!fesetround(modes[fm]));
   C(gh_game_effects_frame_update_0030f228(&call, &b) == GH_EFFECT_UNSUPPORTED &&
     call.frontier == 0x2fd078 && call.esp_update.stage == 9 && call.esp_call.complete &&
     call.esp_call.stage == 12 && !memcmp(retained_esp, esp, sizeof(retained_esp)) &&
     w(esp + 0x220) == local_seed);
 }
 C(!fesetround(FE_TONEAREST));
 C(w(esp + 0x124) == 0 && w(esp + 0x128) == 0 && w(esp + 0x12c) == 0 && w(esp + 0x130) == 0x3f800000 &&
   w(esp + 0x138) == 0 && !esp[0x187] && w(esp + 0x2b0) == w(call.emitter.record.bytes + 0x16c) &&
   w(esp + 0x2b4) == w(call.emitter.record.bytes + 0x13c) &&
   w(esp + 0x2b8) == w(call.emitter.record.bytes + 0x140) && w(esp + 0x2bc) >= 1 && w(esp + 0x2bc) <= 32);
 const uint32_t kernel_golden[25] = {0x3d25c4a6u, 0x3d24f0feu, 0x3d227c58u, 0x3d1e7954u, 0x3d1905f6u,
                                     0x3d124a36u, 0x3d0a7611u, 0x3d01bf5bu, 0x3cf0beaau, 0x3cdd2085u,
                                     0x3cc91641u, 0x3cb50b22u, 0x3ca16044u, 0x3c8e69f3u, 0x3c78dbc6u,
                                     0x3c5744a6u, 0x3c385be2u, 0x3c1c5117u, 0x3c0338a1u, 0x3bda1df5u,
                                     0x3bb37968u, 0x3b92354eu, 0x3b6bd88fu, 0x3b3c53aau, 0x3b14e2bcu};
 C(w(esp + 0x2bc) == 25 && w(esp + 0x2b4) == 0x41200000 && w(esp + 0x2b8) == 0x3f800000);
 for (unsigned g = 0; g < 32; g++) {
   int32_t offset = g ? ((g & 1) ? (int32_t)((g - 1) / 2) : -(int32_t)(g / 2)) : 0;
   C(globals.gaussian_weights_61b5c0[g] == (g < 25 ? kernel_golden[g] : 0));
   C(globals.gaussian_offsets_61b540[g] == (g < 25 ? (uint32_t)offset : 0));
 }
 C(call.esp_count == 1 && call.esp_stage == 1);
 uint32_t kernel_first = globals.gaussian_weights_61b5c0[0];
 globals.gaussian_weights_61b5c0[0] = 0x3f123456u;
 C(gh_game_effects_frame_update_0030f228(&call, &b) == GH_EFFECT_UNSUPPORTED && call.frontier == 0x2fd078 &&
   call.esp_update.stage == 9 && call.esp_count == 1 && globals.gaussian_weights_61b5c0[0] == 0x3f123456u);
 globals.gaussian_weights_61b5c0[0] = kernel_first;
 C(!gh_effect_create_esp_at(effects, 0, &particle) && particle.initialized &&
   particle.globals == &globals && particle.texture.bytes && particle.texture.size &&
   particle.secondary_texture.bytes == particle.texture.bytes);
 gh_esp_create_call full_pool = {0};
 C(!gh_esp_create_begin_00300e30(&full_pool, 0, call.emitter_serial));
 for (unsigned word = 0; word < 32; word++)
   put(esp + 0x100000 + word * 4, 0xffffffffu);
 C(!gh_game_esp_create_00300e30(&full_pool, &particle_bind) && full_pool.complete && !full_pool.allocated &&
   !memcmp(&after_particle, &init->random, sizeof(after_particle)));
 for (unsigned word = 0; word < 32; word++)
   put(esp + 0x100000 + word * 4, word ? 0 : 0x80000000u);
 int actor_match = 0;
 uint32_t actor_frontier = 0;
 C(!gh_effect_create_actor_match(effects, 0, 0, NULL, &actor_match, &actor_frontier) && actor_match &&
   !actor_frontier);
 C(!gh_effect_create_actor_match(effects, 0, 0, &player, &actor_match, &actor_frontier) && !actor_match);
 gh_effect_release_bindings esp_release = b.storage;
 esp_release.actor_match = gh_effect_create_actor_match;
 esp_release.context = effects;
 unsigned released_slot; /* Authored ambient 306200 mode 1 sends this live type-6 child to 2FBE50. */
 C(!gh_game_effect_release_00306200(&esp_release,NULL,0x2200,1,&actor_frontier,&released_slot)&&
   !actor_frontier&&released_slot==0&&w(esp+0x100000)==0x80000000u&&
   w(esp+0x100080)==0x80000000u&&!w(esp+0x100100));
 C(!gh_effect_create_esp_at(effects,0,&particle)&&particle.initialized&&particle.parent_emitter==-1&&
   particle.previous==-1&&particle.next==-1);
 C(gh_effect_create_esp_abort_partial(effects,0,particle.serial+1)==GH_EFFECT_ARGUMENT&&w(esp+0x100000)==0x80000000);C(gh_effect_create_esp_abort_partial(effects,0,particle.serial)==GH_EFFECT_ARGUMENT);C(!gh_effect_create_esp_abort_native(effects,0,particle.serial)&&!w(esp+0x100000)&&gh_effect_create_esp_at(effects,0,&particle)==GH_EFFECT_UNSUPPORTED);
 /* Independent binary32 golden: nonzero local variations really consume
  * two original31D108 calls, even when original source uses zero variations. */
 uint8_t original_seed_byte=private_ssd[first_est+16+0x28e];put(private_ssd+first_est+16+0x20,0x3e800000);put(private_ssd+first_est+16+0x24,0x3f000000);private_ssd[first_est+16+0x28e]=1;gh_game_mt no_mt=init->random;for(unsigned fm=0;fm<4;fm++){put(emit+0x220,0x12345678);gh_esp_create_call variation={0};C(!gh_esp_create_begin_00300e30(&variation,0,call.emitter_serial)&&!fesetround(modes[fm]));C(!gh_game_esp_create_00300e30(&variation,&particle_bind)&&!variation.frontier&&variation.complete&&variation.stage==12&&!memcmp(&no_mt,&init->random,sizeof(no_mt))&&w(emit+0x220)==0x75432777&&w(esp+0x220)==0x995e6351&&w(esp+0x144)==0x3f705e6a&&w(esp+0x148)==0x3f9bfac1&&w(esp+0x20)==0x3f705e6a&&w(esp+0x24)==0x3f9bfac1&&fegetround()==modes[fm]);C(!gh_effect_create_esp_abort_native(effects,variation.slot,variation.serial));}C(!fesetround(FE_TONEAREST));put(private_ssd+first_est+16+0x170,100);gh_esp_create_call clamped={0};C(!gh_esp_create_begin_00300e30(&clamped,0,call.emitter_serial)&&!gh_game_esp_create_00300e30(&clamped,&particle_bind)&&clamped.complete&&w(esp+0x2bc)==32);uint32_t all_weights[32],all_offsets[32];memcpy(all_weights,globals.gaussian_weights_61b5c0,sizeof(all_weights));memcpy(all_offsets,globals.gaussian_offsets_61b540,sizeof(all_offsets));C(globals.gaussian_offsets_61b540[31]==15&&!gh_effect_create_esp_abort_native(effects,clamped.slot,clamped.serial));put(private_ssd+first_est+16+0x170,0);put(private_ssd+first_est+16+0x13c,0x3dcccccd);gh_esp_create_call narrow_gaussian={0};C(!gh_esp_create_begin_00300e30(&narrow_gaussian,0,call.emitter_serial));C(gh_game_esp_create_00300e30(&narrow_gaussian,&particle_bind)==GH_EFFECT_UNSUPPORTED&&narrow_gaussian.frontier==0x3a1c78&&narrow_gaussian.stage==11&&!memcmp(all_weights,globals.gaussian_weights_61b5c0,sizeof(all_weights))&&!memcmp(all_offsets,globals.gaussian_offsets_61b540,sizeof(all_offsets)));uint8_t gaussian_pending[0x400];memcpy(gaussian_pending,esp,sizeof(gaussian_pending));for(unsigned retry=0;retry<3;retry++)C(gh_game_esp_create_00300e30(&narrow_gaussian,&particle_bind)==GH_EFFECT_UNSUPPORTED&&narrow_gaussian.frontier==0x3a1c78&&!memcmp(gaussian_pending,esp,sizeof(gaussian_pending))&&!memcmp(all_weights,globals.gaussian_weights_61b5c0,sizeof(all_weights)));put(esp+0x2b4,0x41200000);C(!gh_game_esp_create_00300e30(&narrow_gaussian,&particle_bind)&&narrow_gaussian.complete);for(unsigned g=25;g<32;g++)C(globals.gaussian_weights_61b5c0[g]==all_weights[g]&&globals.gaussian_offsets_61b540[g]==all_offsets[g]);C(!gh_effect_create_esp_abort_native(effects,narrow_gaussian.slot,narrow_gaussian.serial));put(private_ssd+first_est+16+0x13c,0x41200000);gh_effects_frame_globals foreign_globals=globals;gh_esp_create_bindings foreign_global_bind=particle_bind;foreign_global_bind.globals=&foreign_globals;gh_esp_create_call foreign_global_call={0};C(!gh_esp_create_begin_00300e30(&foreign_global_call,0,call.emitter_serial));gh_game_mt before_foreign_global=init->random;C(gh_game_esp_create_00300e30(&foreign_global_call,&foreign_global_bind)==GH_EFFECT_ARGUMENT&&foreign_global_call.frontier==0x2e8038&&!foreign_global_call.stage&&!w(esp+0x100000)&&!memcmp(&before_foreign_global,&init->random,sizeof(before_foreign_global)));
C(!fesetround(FE_TONEAREST));put(private_ssd+first_est+16+0x94,0x3f800000);put(emit+0x220,0x12345678);gh_esp_create_call positive_direction={0};C(!gh_esp_create_begin_00300e30(&positive_direction,0,call.emitter_serial));C(gh_game_esp_create_00300e30(&positive_direction,&particle_bind)==GH_EFFECT_UNSUPPORTED&&positive_direction.frontier==0x101e28&&positive_direction.stage==7&&w(esp+0x220)==0x67549a54);uint8_t direction_pending[0x400];memcpy(direction_pending,esp,sizeof(direction_pending));for(unsigned retry=0;retry<3;retry++)C(gh_game_esp_create_00300e30(&positive_direction,&particle_bind)==GH_EFFECT_UNSUPPORTED&&positive_direction.frontier==0x101e28&&!memcmp(direction_pending,esp,sizeof(direction_pending)));put(private_ssd+first_est+16+0x94,0);C(!gh_game_esp_create_00300e30(&positive_direction,&particle_bind)&&positive_direction.complete&&positive_direction.stage==12&&w(esp+0x220)==0x995e6351);C(!gh_effect_create_esp_abort_native(effects,positive_direction.slot,positive_direction.serial));C(!fesetround(FE_TONEAREST));put(private_ssd+first_est+16+0x20,0);put(private_ssd+first_est+16+0x24,0);private_ssd[first_est+16+0x28e]=original_seed_byte;
gh_esp_create_call no_reference={0};gh_esp_create_bindings no_reference_bind=particle_bind;no_reference_bind.policy=0;C(!gh_esp_create_begin_00300e30(&no_reference,0,call.emitter_serial));gh_game_mt reference_guard_mt=init->random;C(gh_game_esp_create_00300e30(&no_reference,&no_reference_bind)==GH_EFFECT_UNSUPPORTED&&no_reference.frontier==0x300ef8&&!no_reference.stage&&!w(esp+0x100000)&&!memcmp(&reference_guard_mt,&init->random,sizeof(reference_guard_mt)));
 /* Explicit fixture cancellation; do not pretend the blocked call returned.
  * With the original source count set0, its real no-emission path completes. */
 call=(gh_game_effects_frame){0};profile.effect_stage=0;for(unsigned i=0;i<=ambient_rows;i++){gh_effect_emitter_view v;C(!gh_effect_create_emitter_at(effects,i,&v));((uint8_t*)v.record.bytes)[0xbc]=0;}
 C(!gh_game_effects_frame_update_0030f228(&call,&b)&&!call.stage&&w(emit+0x180)==0x40000000&&w(emit+0x228)==0x40000000&&globals.factor_741dc0==0x3f800000);
 /* Exercise the original scaled clock through the real initialized R100
  * emitter. Two half rates yield 25 centiframes, 2.125 quantizes to 213. */
 uint8_t *clock_source=private_ssd+first_est+16;
 uint8_t old_period=clock_source[0xbd],old_variation=clock_source[0x137];
 uint32_t old_interval=w(emit+0x17c),old_flags=w(emit+0x114),old_lifetime=w(emit+0x188);
 clock_source[0xbd]=3;clock_source[0x137]=0;
 put((uint8_t*)&work+0x5e4,0x20000);put((uint8_t*)&work+0x574,0x3f000000);
 globals.factor_741dc0=0x3f000000;
 put(emit+0x114,old_flags&~0x40000000u);put(emit+0x188,(old_lifetime&0xffff0000u)|4u);
 put(emit+0x180,0x40080000);put(emit+0x17c,0x40200000);
 C(!gh_game_effects_frame_update_0030f228(&call,&b)&&!call.stage);
 const float expected_clock=2.38f,expected_quarter=2.25f;
 C(w(emit+0x180)==w(&expected_clock)&&w(emit+0x228)==w(&expected_quarter)&&w(emit+0x17c)==w(&expected_quarter));
 clock_source[0xbd]=old_period;clock_source[0x137]=old_variation;
 put(emit+0x114,old_flags);put(emit+0x188,old_lifetime);
 put(emit+0x17c,old_interval);put((uint8_t*)&work+0x5e4,0);put((uint8_t*)&work+0x574,0);
 for(unsigned i=0;i<8;i++)put(emit+0x26020+i*4,w(emit+0x26000+i*4));C(!gh_game_effects_frame_update_0030f228(&call,&b));C(!gh_game_effects_frame_update_0030f228(&call,&b)&&!w(emit+0x26000));
 /* Independent source-state fixture disables ambient groups; this tests
  * empty emitter/ESP/pool completion, not a claim about the actual first run. */
 call=(gh_game_effects_frame){0};profile=(gh_game_scene_aux){0};effects->field414=0;effects->cached408=0;globals.factor_741dc0=0;C(!gh_game_effects_frame_update_0030f228(&call,&b)&&!call.stage&&globals.factor_741dc0==0x3f800000&&!profile.effect_count_3c3bb8&&!globals.emitter_count_3c3bc0&&profile.effect_profile_752d00==0xfffffffdu);uint32_t ratio=0;C(!gh_effects_frame_set_speed_00292f38(&globals,init,&ratio,0x3e800000)&&globals.factor_741dc0==0x3e800000&&ratio==0x3e800000&&w(init->enemies+0x548)==0x3e800000);
 /* Original outer suppression reads no FX owner or factor, and still clocks. */
 put((uint8_t*)&work+0x5d8,0x10000000);gh_effects_frame_bindings suppressed=b;suppressed.globals=NULL;suppressed.storage=(gh_effect_release_bindings){0};uint32_t keep=globals.factor_741dc0;C(!gh_game_effects_frame_update_0030f228(&call,&suppressed)&&globals.factor_741dc0==keep);put((uint8_t*)&work+0x5d8,0);
 /* Do not interpret unresolved pool handles or active ESP as empty. */
 effects->pool_words[5]=0x1234;C(gh_game_effects_frame_update_0030f228(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x306e38&&call.pool_index==5);effects->pool_words[5]=0;put(esp+0x100000,0x80000000);C(gh_game_effects_frame_update_0030f228(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x2fb2b0&&w(esp+0x100000)==0x80000000);put(esp+0x100000,0);C(!gh_game_effects_frame_update_0030f228(&call,&b));
 /* Actual 2E/21 producer metadata on SAME parent32 parts/slot buffer. */
 gh_heap*heap;gh_room_pools pools={0};C(!gh_heap_create(16*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));gh_actor_model model={0};int original;C(gh_actor_model_initialize_00149738(&model,&player,&work,&pools,&md,&tm,0,0,GH_STATIC_BINARY32_REFERENCE,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&model.parts_ready&&model.part_count==32);gh_game_mt_seed_0030f2b0(&init->random,123);gh_effect_create_bindings create={.storage=b.storage,.work=&work,.random=&init->random,.model=&model};gh_effect_create_request request={.bank=0,.index=0x2e,.actor=&player,.mode=-1,.selector=-1};gh_effect_create_call creator={0};C(!gh_effect_create_begin(&creator,&request)&&!gh_game_effect_create_00306528(&creator,&create)&&creator.complete&&creator.row==11);gh_effect_emitter_view view;C(!gh_effect_create_emitter_at(effects,0,&view)&&view.payload==emit&&view.payload_size==0x260&&view.serial&&view.part==model.parts+9);
 /* Paused -> hidden in one frame, typed virtual dtor -> clear active next.
  * It is not an unconditional bitmap reset, and pause/hidden remain set. */
 put(emit+0x26020,w(emit+0x26000));C(!gh_game_effects_frame_update_0030f228(&call,&b)&&w(emit+0x26000)==0xffe00000&&w(emit+0x26040)==0xffe00000&&w(emit+0xf0)==0x44fd58);C(!gh_game_effects_frame_update_0030f228(&call,&b)&&!w(emit+0x26000)&&w(emit+0x26020)==0xffe00000&&w(emit+0x26040)==0xffe00000&&w(emit+0xf0)==0x44b310);
 /* Use the registered PL00 kind and Heat phase from the 123460 request. */
 work.room=0x103;
 put(player_bytes+0x2fc,(w(player_bytes+0x2fc)&0xffffu)|0x01000000u);
 player_bytes[0x5f2]=3;
 request.index=0x21;
 request.mode=3;
 C(!gh_effect_create_begin(&creator,&request));
 C(!gh_game_effect_create_00306528(&creator,&create)&&creator.complete&&creator.row==10);
 C(!gh_effect_create_emitter_at(effects,0,&view)&&view.payload==emit&&view.serial>11);
 /* Pause at the original type-3 allocation until the room's pool is bound. */
 C(gh_game_effects_frame_update_0030f228(&call,&b)==GH_EFFECT_ARGUMENT&&
   call.frontier==0x2e35c0&&call.emitter_index==5&&call.emitter_count==6&&call.emitter_stage==5);
 gh_game_mt mt=init->random;
 const uint32_t flags=w(emit+5*0x260+0x114),active=w(esp+0x100000);
 for(unsigned i=0;i<3;i++)
  C(gh_game_effects_frame_update_0030f228(&call,&b)==GH_EFFECT_ARGUMENT&&
    call.frontier==0x2e35c0&&call.emitter_count==6&&w(esp+0x100000)==active&&
    w(emit+5*0x260+0x114)==flags&&!memcmp(&mt,&init->random,sizeof(mt)));
 C(!gh_effect_create_bind_trail_pools(effects,&pools));
 C(!gh_game_effects_frame_update_0030f228(&call,&b)&&!call.stage);
 C(!gh_effect_create_esp_at(effects,5,&particle)&&particle.type==3&&particle.initialized&&particle.actor==&player);
 /* Host cancellation/destruction only, no claim of original positive dtor. */
 gh_effect_create_forget_on_owner_destroy(effects);C(!gh_actor_model_release(&model)&&!gh_game_room_pools_release(&pools)&&!gh_heap_destroy(heap));free(init);free(effects);free(esp);free(emit);free(pl);free(roombytes);free(core);free(private_ssd);free(elf);gh_disc_close(d);puts("PASS actualR100 SSD ambientbank3 ownedregistration+config40/MT/retry; parentless matrix+timers+count+type6 ctor/MT/texture source whole type6 Init/Gaussian->explicitnonzerooscillation1F7EF0, zero-direction/colour, fourFEnv retry, explicit sourcecount0 completion, generic unverifiedconfig strict; explicit empty/gated frame, EAR/query +3global speed fields, pool/ESP strict, real2E/21 samepayload/serial, paused->hidden->typed dtor, no retry replay; pureEuler4FEnv; NOT actualfirstframeFXcreation proof");return 0;}
