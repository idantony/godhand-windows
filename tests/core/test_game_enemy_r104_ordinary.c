/* Authored component fixtures for the recovered R104 contact. Not a gameplay
 * save, captured RAM image, or a claim of original PS2 execution. */
#include "game_enemy_damage.h"
#include "game_hitarea_internal.h"
#include "se_voice.h"
#include "disc.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"line%d: %s\n",__LINE__,#x); exit(1); } } while (0)
static uint32_t word(const void *p) { uint32_t v; memcpy(&v,p,4); return v; }
static uint16_t half(const void *p) { uint16_t v; memcpy(&v,p,2); return v; }
static void put(void *p,uint32_t v) { memcpy(p,&v,4); }
static void put_half(void *p,uint16_t v) { memcpy(p,&v,2); }
static uint8_t *read_disc(gh_disc *disc,const char *path,size_t *size) {
    size_t index; gh_disc_entry entry;
    CHECK(!gh_disc_find(disc,path,&index));
    CHECK(!gh_disc_entry_at(disc,index,&entry));
    *size=(size_t)entry.size;
    uint8_t *bytes=malloc(*size);
    CHECK(bytes && !gh_disc_read(disc,index,0,bytes,*size));
    return bytes;
}
static uint32_t elf_word(const uint8_t *elf,size_t size,uint32_t address) {
    CHECK(size>=52 && !memcmp(elf,"\177ELF",4));
    uint32_t table=word(elf+28); unsigned stride=half(elf+42),count=half(elf+44);
    CHECK(stride>=32 && table<=size && count<=(size-table)/stride);
    for(unsigned i=0;i<count;i++) {
        const uint8_t *p=elf+table+(size_t)i*stride;
        uint32_t offset=word(p+4),base=word(p+8),extent=word(p+16);
        if(word(p)==1 && address>=base && address-base<=extent && extent-(address-base)>=4) {
            CHECK(offset<=size && extent<=size-offset);
            return word(elf+offset+address-base);
        }
    }
    CHECK(0); return 0;
}
typedef struct {
    gh_enemy_actor enemy;
    gh_game_init_state init;
    gh_boot_work work;
    gh_title_player_view player;
    uint8_t actor[0x1980],player_bytes[GH_TITLE_PLAYER_BYTES],save[GH_CORE_SAVE_BYTES];
} fixture;
/* Fixtures borrow the original switch tables loaded by main. */
static const uint8_t *boot_elf;
static size_t boot_elf_size;

static fixture *create_fixture(uint32_t power) {
    fixture *f=calloc(1,sizeof(*f)); CHECK(f);
    f->work.room=0x104;
    f->save[0x1f]=1;
    put(f->init.heat,0x42f00000);
    put(f->init.heat+12,0x42f00000);
    gh_game_mt_seed_0030f2b0(&f->init.random,1);
    put(f->actor+0x214,0x4479c8);
    put_half(f->actor+0x2fe,0x203);
    put(f->actor+0x564,0x250);
    put(f->actor+0x1644,0x80000);
    put(f->actor+0x2f4,0x00011500);
    put(f->actor+0x3ac,0x10);
    put_half(f->actor+0x548,1000);
    put_half(f->actor+0x54a,1000);
    put(f->actor+0x16d0,0x24200002);
    put(f->actor+0x16d4,0x08001400);
    put(f->actor+0x5a8,0x3f800000);
    put(f->actor+0x760,0x3f800000);
    f->actor[0x17b9]=2; f->actor[0x17ba]=2;
    f->actor[0x17bb]=1; f->actor[0x17bc]=2;
    f->actor[0x17bd]=2; f->actor[0x17c1]=1;
    put_half(f->player_bytes+0x2fe,0x100);
    f->player=(gh_title_player_view){.bytes=f->player_bytes,.size=sizeof(f->player_bytes)};
    f->enemy.entry.object.view=(gh_title_player_view){.bytes=f->actor,.size=sizeof(f->actor),.original_vtable214=0x4479c8};
    f->enemy.entry.b.init=&f->init;
    f->enemy.entry.b.boot_elf = boot_elf;
    f->enemy.entry.b.boot_elf_bytes = boot_elf_size;
    f->enemy.entry.b.work=&f->work;
    f->enemy.entry.b.save=(gh_core_save_view){f->save,sizeof(f->save)};
    f->enemy.entry.request=(gh_enemy_request){.object_kind=0x203,.dependency_kind=0x250,.flags=0x80000};
    uint32_t frontier; int original;
    CHECK(!gh_hitarea_objects_construct_001fde00(&f->init,&frontier));
    gh_hitarea_object *take=&f->enemy.hitareas.units[0];
    CHECK(!gh_hitarea_object_create_001fe218(&f->init,&f->enemy.entry.object.view,0,take,&original,&frontier));
    CHECK(original && take->group==2);
    /* Explicit component setup of a published contact, not a fresh pairer test. */
    put(take->bytes+0x40,0);
    put_half(take->bytes+0x44,100);
    put_half(take->bytes+0x46,7);
    put(take->bytes+0x4c,power);
    put(take->bytes+0x60,3);
    f->init.hitarea_native->last_hit_actors[take->index]=&f->player;
    f->enemy.hitareas.created[0]=1;
    return f;
}
static void destroy_fixture(fixture *f) { free(f->init.hitarea_native); free(f); }
static void check_hit(uint32_t power,int pause) {
    fixture *f=create_fixture(power); gh_enemy202_hit_call call={0}; uint32_t frontier;
    gh_game_mt expected=f->init.random; uint32_t ignored;
    CHECK(!gh_game_mt_next_0030f348(&expected,&ignored));
    CHECK(!gh_game_mt_next_0030f348(&expected,&ignored));
    if(pause) {
        f->enemy.entry.b.save.size=16;
        CHECK(gh_enemy202_hit_0020a178(&call,&f->enemy,&f->player,1,&frontier)!=0);
        CHECK(frontier==0x2a9978 && call.phase==1);
        CHECK(half(f->actor+0x54a)==1000 && !word(f->init.heat+4));
        f->enemy.entry.b.save.size=sizeof(f->save);
    }
    CHECK(!gh_enemy202_hit_0020a178(&call,&f->enemy,&f->player,1,&frontier));
    CHECK(!frontier && call.reacted && call.phase==5);
    CHECK(half(f->actor+0x54a)==997 && word(f->actor+0x2f4)==1);
    CHECK(word(f->actor+0x17ac)==1000 && word(f->actor+0x17a4)==3);
    CHECK(word(f->actor+0x17a8)==3 && word(f->actor+0x17b4)==3);
    CHECK(half(f->actor+0x17ca)==10 && word(f->actor+0x54c)==0x40400000);
    CHECK(f->actor[0x17bf]==1 && word(f->actor+0x17c4)==1 && half(f->actor+0x17c8)==0x2a);
    CHECK(word(f->init.heat+4)==0x3f4ccccd && word(f->init.heat+8)==0x3f4ccccd);
    CHECK(!memcmp(&expected,&f->init.random,sizeof(expected)));
    uint8_t before[sizeof(f->actor)],heat[24]; memcpy(before,f->actor,sizeof(before)); memcpy(heat,f->init.heat,24);
    CHECK(!gh_enemy202_hit_0020a178(&call,&f->enemy,&f->player,1,&frontier));
    CHECK(!memcmp(before,f->actor,sizeof(before)) && !memcmp(heat,f->init.heat,24));
    CHECK(!memcmp(&expected,&f->init.random,sizeof(expected)));
    destroy_fixture(f);
}
static void rejected_hit(uint32_t power,unsigned mode) {
    fixture *f=create_fixture(power); unsigned rank=1;
    switch(mode) {
    case 0:f->actor[0x17ba]=1;break;
    case 1:put(f->actor+0x564,0x251);break;
    case 2:put(f->enemy.hitareas.units[0].bytes+0x4c,4);break;
    case 3:rank=2;break;
    case 4:f->init.hitarea_native->last_hit_actors[f->enemy.hitareas.units[0].index]=NULL;break;
    case 5:put(f->actor+0x3ac,0x11);break;
    case 6:f->enemy.entry.request.flags^=1;break;
    case 7:put(f->actor+0x770,0x7fc00000);break;
    }
    uint8_t before[sizeof(f->actor)]; memcpy(before,f->actor,sizeof(before));
    gh_game_mt mt=f->init.random; gh_enemy202_hit_call call={0}; uint32_t frontier;
    CHECK(gh_enemy202_hit_0020a178(&call,&f->enemy,&f->player,rank,&frontier)!=0);
    CHECK(frontier==0x20a178 && !call.phase);
    CHECK(!memcmp(before,f->actor,sizeof(before)) && !memcmp(&mt,&f->init.random,sizeof(mt)));
    CHECK(!word(f->init.heat+4)); destroy_fixture(f);
}
static gh_actor_motion_status accept_counter_cue(void *context,const gh_motion_sound_request *request,
    uint32_t *handle,uint32_t *frontier) {
    fixture *f=context;
    CHECK(request->model==f->enemy.motion.motion.b.model && request->actor==&f->enemy.entry.object.view);
    CHECK(!request->bank && request->program==0x7c);
    *handle=1; *frontier=0;
    return GH_ACTOR_MOTION_OK;
}

static void check_threshold_counter(uint32_t power,int roll_succeeds,int facing) {
    fixture *f=create_fixture(power);
    f->actor[0x17bf]=95;
    if(!facing)put(f->actor+0x760,0x40000000);
    gh_game_mt expected;
    uint32_t earlier,threshold,counter;
    /* Select fixtures for both outcomes of the original third draw, keeping
     * the earlier 20CD00 counter inactive. The actual call uses the same seed. */
    for(unsigned seed=1;;++seed) {
        CHECK(seed<1000);
        gh_game_mt_seed_0030f2b0(&f->init.random,seed);
        expected=f->init.random;
        CHECK(!gh_game_mt_next_0030f348(&expected,&earlier));
        CHECK(!gh_game_mt_next_0030f348(&expected,&threshold));
        CHECK(!gh_game_mt_next_0030f348(&expected,&counter));
        if((earlier&31)!=3 && (!(counter&3))==roll_succeeds)break;
    }
    gh_enemy202_hit_call call={0}; uint32_t frontier;
    gh_actor_motion_status result=gh_enemy202_hit_0020a178(&call,&f->enemy,&f->player,1,&frontier);
    if(!roll_succeeds||!facing) {
        CHECK(!result && !frontier && call.reacted && call.phase==5);
        CHECK(half(f->actor+0x54a)==997 && f->actor[0x17bf]==96);
        CHECK(word(f->actor+0x2f4)==1 && !memcmp(&expected,&f->init.random,sizeof(expected)));
    } else {
        uint32_t jitter,reset;
        CHECK(!gh_game_mt_next_0030f348(&expected,&jitter));
        CHECK(result && frontier==0x2cba48 && call.phase==18);
        CHECK(!memcmp(&expected,&f->init.random,sizeof(expected)));
        CHECK(half(f->actor+0x54a)==1000 && word(f->actor+0x2f4)==0x01006900u);
        CHECK(word(f->actor+0x173c)>=0x41200000u && word(f->actor+0x173c)<0x41600000u);
        uint8_t actor[sizeof(f->actor)];memcpy(actor,f->actor,sizeof(actor));
        CHECK(gh_enemy202_hit_0020a178(&call,&f->enemy,&f->player,1,&frontier)!=0 && frontier==0x2cba48);
        CHECK(!memcmp(actor,f->actor,sizeof(actor)) && !memcmp(&expected,&f->init.random,sizeof(expected)));
        f->enemy.motion.motion.b.model=&f->enemy.entry.initialize.model.model;
        f->enemy.motion.motion.b.sound_context=f;
        f->enemy.motion.motion.b.sound=accept_counter_cue;
        CHECK(!gh_game_mt_next_0030f348(&expected,&reset));
        CHECK(!gh_enemy202_hit_0020a178(&call,&f->enemy,&f->player,1,&frontier));
        CHECK(!frontier && call.phase==5 && !memcmp(&expected,&f->init.random,sizeof(expected)));
        CHECK(f->actor[0x17bf]==reset%3 && word(f->actor+0x17c4)==UINT32_MAX && !half(f->actor+0x17c8));
    }
    CHECK(word(f->actor+0x17a4)==3 && word(f->init.heat+4)==0x3f4ccccd);
    destroy_fixture(f);
}
static void check_existing_amplified(uint32_t power) {
    fixture *f=create_fixture(power);put(f->actor+0x3ac,0x110);
    gh_game_mt mt=f->init.random;gh_enemy202_hit_call call={0};uint32_t frontier;
    CHECK(!gh_enemy202_hit_0020a178(&call,&f->enemy,&f->player,1,&frontier));
    CHECK(!frontier && call.reacted && half(f->actor+0x54a)==994);
    CHECK(word(f->actor+0x2f4)==0x101 && !memcmp(&mt,&f->init.random,sizeof(mt)));
    destroy_fixture(f);
}
typedef struct {gh_game_mt mt;unsigned draws;int fail;} sound_context;
static gh_voice_status next_word(void *p,uint32_t *word_out,uint32_t *frontier) {
    sound_context *c=p; c->draws++; *frontier=0;
    return gh_game_mt_next_0030f348(&c->mt,word_out)?GH_VOICE_ARGUMENT:GH_VOICE_OK;
}
static gh_voice_status environment(void *p,const float position[4],int check_seh,gh_se_attached_environment *out,uint32_t *frontier) {
    sound_context *c=p; (void)position; (void)check_seh;
    if(c->fail) {*frontier=0x2cf058;return GH_VOICE_UNSUPPORTED;}
    *out=(gh_se_attached_environment){.gain64_bits=0x3f800000,.se_level_q8=0x5a00,.output_mode=1};
    for(unsigned i=0;i<4;i++)out->listener_matrix_d0[5*i]=1;
    *frontier=0; return GH_VOICE_OK;
}
static void check_sound(gh_audio_registry *registry,uint32_t power,unsigned seed) {
    fixture *f=create_fixture(power); gh_actor_model model={0};
    gh_enemy202_hit_call hit={0};uint32_t hit_frontier;
    CHECK(!gh_enemy202_hit_0020a178(&hit,&f->enemy,&f->player,1,&hit_frontier));
    CHECK(hit.reacted && half(f->actor+0x54a)==997);
    model.work=&f->work; model.native_identity=&model; model.bound=1; model.parts_ready=1;
    model.root=f->enemy.entry.object.view; model.root.alias_f0=f->actor+0xb0;
    put(model.root.alias_f0+12,0x3f800000);
    gh_se_mix mix; CHECK(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE));
    /* Pending PCM tests use an output identity; no output API is entered. */
    max_align_t unused_output={0}; gh_se_voice_engine *voices;
    CHECK(!gh_se_voice_create(registry,(gh_audio_output *)&unused_output,&mix,&voices));
    sound_context context={.fail=1}; gh_game_mt_seed_0030f2b0(&context.mt,seed);
    gh_game_mt expected=context.mt;uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    int key=0;uint32_t handle=0;
    for(unsigned retry=0;retry<2;retry++) {
        CHECK(gh_se_voice_request_attached(voices,&model,&key,&model,-1,1,0x2a,0,0,environment,&context,next_word,&context,&handle)==GH_VOICE_UNSUPPORTED);
        CHECK(gh_se_voice_frontier(voices)==0x2cf058 && !handle && context.draws==1);
        CHECK(gh_se_voice_attached_reservations(voices)==1 && !gh_se_voice_active_nodes(voices));
        CHECK(model.sound_borrowers==1 && !memcmp(&expected,&context.mt,sizeof(expected)));
    }
    context.fail=0;
    CHECK(!gh_se_voice_request_attached(voices,&model,&key,&model,-1,1,0x2a,0,0,environment,&context,next_word,&context,&handle));
    gh_se_voice_info info; CHECK(handle && !gh_se_voice_query(voices,handle,&info));
    CHECK(info.pending && !info.native_voice && info.bank==1 && info.program==0x2a+(int)(draw&1));
    CHECK(info.sample_slot==30+(draw&1) && info.rate==16000);
    CHECK(gh_se_voice_active_nodes(voices)==1 && !gh_se_voice_attached_reservations(voices));
    CHECK(context.draws==1 && model.sound_borrowers==1);
    CHECK(half(f->actor+0x54a)==997);
    gh_game_mt_seed_0030f2b0(&context.mt,seed); context.draws=0;
    int duplicate_key=0; uint32_t duplicate=99;
    CHECK(!gh_se_voice_request_attached(voices,&model,&duplicate_key,&model,-1,1,0x2a,0,0,environment,&context,next_word,&context,&duplicate));
    CHECK(!duplicate && context.draws==1 && gh_se_voice_active_nodes(voices)==1);
    CHECK(!gh_se_voice_attached_reservations(voices) && model.sound_borrowers==1);
    uint32_t wrong_bank=0; int wrong_key=0;
    CHECK(gh_se_voice_request_attached(voices,&model,&wrong_key,&model,-1,2,0x2a,0,0,environment,&context,next_word,&context,&wrong_bank)==GH_VOICE_UNSUPPORTED);
    CHECK(gh_se_voice_frontier(voices)==0x2cbf78 && !wrong_bank);
    CHECK(!gh_se_voice_abort_attached_owner(voices,&model) && !model.sound_borrowers);
    /* A fresh request with a wrong owner identity must retain the strict gate. */
    put(f->actor+0x564,0x251);handle=0;
    CHECK(gh_se_voice_request_attached(voices,&model,&key,&model,-1,1,0x2a,0,0,environment,&context,next_word,&context,&handle)==GH_VOICE_UNSUPPORTED);
    CHECK(gh_se_voice_frontier(voices)==0x2cbf78 && !handle);
    CHECK(!gh_se_voice_abort_attached_owner(voices,&model));
    gh_se_voice_destroy(voices); destroy_fixture(f);
}
static void set_second_contact(fixture *f,unsigned parity,unsigned hp) {
    put(f->actor+0x2f4,0x00014500);put(f->actor+0x3ac,0);
    put(f->actor+0x16d0,0x24a00002);f->actor[0x1700]=(uint8_t)parity;
    put_half(f->actor+0x54a,(uint16_t)hp);
}
static void check_second_contact(uint32_t power,unsigned parity,unsigned hp,int pause) {
    fixture *f=create_fixture(power);set_second_contact(f,parity,hp);
    gh_game_mt mt=f->init.random;gh_enemy202_hit_call call={0};uint32_t frontier;
    if(pause){f->enemy.entry.b.save.size=16;
        CHECK(gh_enemy202_hit_0020a178(&call,&f->enemy,&f->player,1,&frontier)!=0);
        CHECK(frontier==0x2a9978 && call.phase==1 && half(f->actor+0x54a)==hp);
        f->enemy.entry.b.save.size=sizeof(f->save);
    }
    CHECK(!gh_enemy202_hit_0020a178(&call,&f->enemy,&f->player,1,&frontier));
    CHECK(!frontier && call.reacted && call.phase==5);
    CHECK(half(f->actor+0x54a)==hp-3 && word(f->actor+0x2f4)==0x14500);
    CHECK(word(f->actor+0x16fc)==(parity&1?0x3e860a92u:0xbe860a92u));
    CHECK(f->actor[0x1700]==(uint8_t)(parity+1));
    CHECK(word(f->actor+0x17ac)==hp && word(f->actor+0x17b4)==3);
    CHECK(word(f->actor+0x17c4)==1 && half(f->actor+0x17c8)==0x2a);
    CHECK(word(f->init.heat+4)==0x3f4ccccd && !memcmp(&mt,&f->init.random,sizeof(mt)));
    uint8_t before[sizeof(f->actor)],heat[24];memcpy(before,f->actor,sizeof(before));memcpy(heat,f->init.heat,24);
    CHECK(!gh_enemy202_hit_0020a178(&call,&f->enemy,&f->player,1,&frontier));
    CHECK(!memcmp(before,f->actor,sizeof(before)) && !memcmp(heat,f->init.heat,24));
    CHECK(!memcmp(&mt,&f->init.random,sizeof(mt)));
    CHECK(!gh_enemy202_hit_stun_0028ed28(&f->enemy,&frontier));
    CHECK(word(f->actor+0x5b4)==5 && !memcmp(&mt,&f->init.random,sizeof(mt)));
    /* Exercise28ED28 on the same genuine fixed Give07. ADDU wraps
     * before the signed lower clamp and the100000 upper clamp. */
    const uint32_t stun_inputs[] = {99996u, 0x7fffffffu, 0xfffffffdu, 0xfffffff0u};
    const uint32_t stun_expected[] = {100000u, 0u, 2u, 0u};
    for (unsigned bound = 0; bound < 4; bound++) {
      put(f->actor + 0x5b4, stun_inputs[bound]);
      put(f->actor + 0x5b8, 0x3f800000u);
      CHECK(!gh_enemy202_hit_stun_0028ed28(&f->enemy, &frontier) &&
            word(f->actor + 0x5b4) == stun_expected[bound] && word(f->actor + 0x5b8) == 0x42b40000u &&
            !memcmp(&mt, &f->init.random, sizeof(mt)));
    }
    put(f->actor + 0x5b4, 5u);
    put(f->actor + 0x5b8, 0x42b40000u);
    f->enemy.entry.object.view.alias_f0=f->actor+0xb0;put(f->actor+0xbc,0x3f800000);
    put(f->enemy.hitareas.units[0].bytes+0x20,0x3f800000);
    call.phase=9;
    gh_actor_motion_status impact=gh_enemy202_impact_00271810(&call,&f->enemy,&f->player,&frontier);
    if(impact)fprintf(stderr,"second impact status%d pc%08x\n",impact,frontier);
    CHECK(!impact && !frontier && call.phase==10);
    gh_game_mt impact_mt=mt;uint32_t ignored;
    for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&impact_mt,&ignored));
    CHECK(!memcmp(&impact_mt,&f->init.random,sizeof(impact_mt)));
    CHECK(!gh_enemy202_impact_00271810(&call,&f->enemy,&f->player,&frontier));
    CHECK(!memcmp(&impact_mt,&f->init.random,sizeof(impact_mt)));
    CHECK(word(f->actor+0x2f4)==0x14500 && half(f->actor+0x54a)==hp-3);
    destroy_fixture(f);
}
static void rejected_second_contact(uint32_t power,unsigned mode) {
    fixture *f=create_fixture(power);set_second_contact(f,0,997);unsigned rank=1;
    switch(mode){
    case 0:put(f->actor+0x2f4,0x00014400);break;
    case 1:f->actor[0x2f6]=0;break;
    case 2:f->actor[0x2f7]=1;break;
    case 3:put(f->actor+0x3ac,1);break;
    case 4:put(f->actor+0x16d0,0x24200002);break;
    case 5:put(f->actor+0x16d0,0x24a02002);break;
    case 6:put(f->actor+0x16d4,0x08081400);break;
    case 7:put(f->actor+0x1740,0x3f800000);break;
    case 8:put_half(f->enemy.hitareas.units[0].bytes+0x46,0x12);break;
    case 9:put(f->enemy.hitareas.units[0].bytes+0x4c,4);break;
    case 10:rank=2;break;
    case 11:f->enemy.entry.request.flags^=1;break;
    }
    uint8_t before[sizeof(f->actor)];memcpy(before,f->actor,sizeof(before));
    gh_game_mt mt=f->init.random;gh_enemy202_hit_call call={0};uint32_t frontier;
    CHECK(gh_enemy202_hit_0020a178(&call,&f->enemy,&f->player,rank,&frontier)!=0);
    CHECK(frontier==0x20a178 && !call.phase);
    CHECK(!memcmp(before,f->actor,sizeof(before)) && !memcmp(&mt,&f->init.random,sizeof(mt)));
    CHECK(!word(f->init.heat+4));destroy_fixture(f);
}
static void check_existing_brace(uint32_t power) {
    fixture *f=create_fixture(power);set_second_contact(f,1,777);put(f->actor+0x2f4,0x00012100);
    gh_game_mt mt=f->init.random;gh_enemy202_hit_call call={0};uint32_t frontier;
    CHECK(!gh_enemy202_hit_0020a178(&call,&f->enemy,&f->player,1,&frontier));
    CHECK(call.reacted && word(f->actor+0x2f4)==0x12100 && half(f->actor+0x54a)==774);
    CHECK(word(f->actor+0x16fc)==0x3e860a92 && f->actor[0x1700]==2);
    CHECK(!memcmp(&mt,&f->init.random,sizeof(mt)));destroy_fixture(f);
}
int main(int argc,char **argv) {
    CHECK(argc==2);gh_disc *disc;CHECK(!gh_disc_open(argv[1],&disc));
    size_t elf_size=(size_t)gh_disc_boot_elf_size(disc),ses_size;
    uint8_t *elf=malloc(elf_size);CHECK(elf && !gh_disc_read_boot_elf(disc,0,elf,elf_size));
    boot_elf = elf;
    boot_elf_size = elf_size;
    uint32_t power=elf_word(elf,elf_size,0x3bc7d0);CHECK(power==3);
    CHECK(elf_word(elf,elf_size,0x4479c8+0xa8)==0 && elf_word(elf,elf_size,0x4479c8+0xac)==0x28fb88);
    check_hit(power,0);check_hit(power,1);
    check_second_contact(power,0,997,0);check_second_contact(power,1,777,1);
    check_second_contact(power,255,997,0);check_existing_brace(power);
    for(unsigned i=0;i<12;i++)rejected_second_contact(power,i);
    check_threshold_counter(power,0,1);check_threshold_counter(power,1,0);
    check_threshold_counter(power,1,1);check_existing_amplified(power);
    for(unsigned i=0;i<8;i++)rejected_hit(power,i);
    uint8_t *ses=read_disc(disc,"se/em50.ses",&ses_size);gh_audio_registry *registry;
    CHECK(!gh_audio_registry_create(&registry));gh_audio_token bank;
    CHECK(!gh_audio_commit_se(registry,1,ses,ses_size,&bank) && gh_audio_token_complete(registry,bank));
    CHECK(!gh_audio_commit_se(registry,2,ses,ses_size,&bank) && gh_audio_token_complete(registry,bank));
    check_sound(registry,power,0);check_sound(registry,power,1);
    gh_audio_registry_destroy(registry);gh_disc_close(disc);free(ses);free(elf);
    puts("PASS R104 ordinary Take, exact Heat/counters/MT and retry; EM50 variants pending PCM and owner rejection (no device)");
    return 0;
}
