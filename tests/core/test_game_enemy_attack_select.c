#include "game_enemy_move.h"
#include <fenv.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
#include "r200_attack15_vectors.h"
#include "recovery_26f120_fixture.inc"
static void matches(const gh_enemy_attack_selection *s,const struct vector *v)
{
 C(s->row==v->row&&s->power==v->power&&s->shape==v->shape&&s->kind==v->kind&&
   s->tracking==v->tracking&&s->timed==v->timed&&s->speed_bits==v->speed);
}
/* 21AC98 branches directly to 21F5A0 for distance <= 4.0. */
static void em27_distance_draw_boundary(void)
{
    static const uint32_t distances[] = {0x407fffff, 0x40800000, 0x40800001};
    for (unsigned seed = 0; seed < 8; ++seed) {
        for (unsigned i = 0; i < 3; ++i) {
            gh_game_mt mt, expected;
            gh_enemy_attack_selection result;
            uint32_t frontier = 0, ignored;
            gh_game_mt_seed_0030f2b0(&mt, seed);
            expected = mt;
            C(!gh_enemy_attack_select_0021a654(&mt, NULL, 0x227, 1, 4,
                                               distances[i], &result, &frontier));
            C(!frontier);
            /* Base + alternate; far adds far-row + EM27 variant. */
            const unsigned draws = i == 2 ? 4 : 2;
            for (unsigned n = 0; n < draws; ++n)
                C(!gh_game_mt_next_0030f348(&expected, &ignored));
            C(!memcmp(&mt, &expected, sizeof(mt)));
        }
    }
}

static void charge_sequence_rows(void)
{
 /* User ELF: 2241B4/2241D0, 438440 jump table, 224420, 2248D8. */
 static const unsigned phases[]={0,2,4};
 static const size_t motion[]={0x950,0x95c,0x96c};
 static const size_t em0a_sequence[]={0x960,0x960,0x964,0x964,0x968};
 static const unsigned ignored_heat[]={0,6,~0u};
 for(unsigned dep_index=0;dep_index<3;++dep_index){
  const unsigned dep=dep_index==2?0x251:dep_index?0x250:0x20a;
  for(unsigned phase=0;phase<3;++phase){
   for(unsigned heat=1;heat<=5;++heat){
    size_t m=0xa5a5,s=0x5a5a;
    const size_t expected=phase==0?(dep_index?0x958:0x954):
        phase==2?0x970:dep_index?0x968:em0a_sequence[heat-1];
    C(gh_enemy_charge_sequence_00224090(dep,phases[phase],heat,&m,&s)==0);
    C(m==motion[phase]&&s==expected);
   }
   for(unsigned i=0;i<sizeof(ignored_heat)/sizeof(*ignored_heat);++i){
    size_t m=0xa5a5,s=0x5a5a;
    const int rejected=!dep_index&&phase==1;
    C(gh_enemy_charge_sequence_00224090(dep,phases[phase],ignored_heat[i],&m,&s)==
        (rejected?-1:0));
    if(rejected)C(m==0xa5a5&&s==0x5a5a);
    else C(m==motion[phase]&&s==(phase==0?(dep_index?0x958:0x954):
        phase==2?0x970:0x968));
   }
  }
 }
 /* EM60 has its own motion/sequence pairs independent of heat. */
 static const size_t boss_motion[] = {0x3104, 0x310c, 0x3114};
 for (unsigned phase = 0; phase < 3; ++phase) {
   for (unsigned heat = 0; heat <= 6; ++heat) {
     size_t m = 0xa5a5, s = 0x5a5a;
     C(gh_enemy_charge_sequence_00224090(0x260, phases[phase], heat, &m, &s) == 0);
     C(m == boss_motion[phase] && s == boss_motion[phase] + 4);
   }
 }
 static const unsigned invalid_deps[] = {0, 0x209, 0x20b, 0x245, 0x24f, 0x252, 0x25f, 0x261, ~0u};
 for(unsigned i=0;i<sizeof(invalid_deps)/sizeof(*invalid_deps);++i){
  size_t m=0xa5a5,s=0x5a5a;
  C(gh_enemy_charge_sequence_00224090(invalid_deps[i],2,1,&m,&s)==-1);
  C(m==0xa5a5&&s==0x5a5a);
 }
 static const unsigned invalid_phases[]={1,3,5,6,~0u};
 for(unsigned dep_index=0;dep_index<4;++dep_index)
  for(unsigned i=0;i<sizeof(invalid_phases)/sizeof(*invalid_phases);++i){
   size_t m=0xa5a5,s=0x5a5a;
   C(gh_enemy_charge_sequence_00224090(dep_index==3?0x260:dep_index==2?0x251:dep_index?0x250:0x20a,
       invalid_phases[i],1,&m,&s)==-1);
   C(m==0xa5a5&&s==0x5a5a);
  }
}

static void boss_pair_draw_boundary(void)
{
 for(unsigned seed=0;seed<256;seed++){
  gh_game_mt mt,expected;gh_game_mt_seed_0030f2b0(&mt,seed);expected=mt;
  int thrust=17;C(!gh_enemy_boss_pair_thrust_0022fae0(&mt,0,&thrust)&&thrust==1);
  C(!memcmp(&mt,&expected,sizeof(mt)));
  uint32_t draw;C(!gh_game_mt_next_0030f348(&expected,&draw));
  C(!gh_enemy_boss_pair_thrust_0022fae0(&mt,1,&thrust)&&thrust==(draw>=UINT32_C(0xc0000000)));
  C(!memcmp(&mt,&expected,sizeof(mt)));
  thrust=17;C(gh_enemy_boss_pair_thrust_0022fae0(&mt,2,&thrust)==GH_ACTOR_MOTION_ARGUMENT&&thrust==17);
  C(!memcmp(&mt,&expected,sizeof(mt)));
 }
 int thrust=0;C(!gh_enemy_boss_pair_thrust_0022fae0(NULL,0,&thrust)&&thrust==1);
 C(gh_enemy_boss_pair_thrust_0022fae0(NULL,1,&thrust)==GH_ACTOR_MOTION_ARGUMENT);
 puts("PASS original boss pair variant0 no MT, variant1 one unit draw vs integer threshold, unknown variant unchanged x256 seeds");
}
int main(void)
{
 boss_pair_draw_boundary();
 charge_sequence_rows();
 recovery_26f120_fixture();
 em27_distance_draw_boundary();
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 const int saved=fegetround();unsigned retries=0,unchanged_far227=0;
 for(unsigned mode=0;mode<4;mode++){
  C(!fesetround(modes[mode]));
  for(size_t i=0;i<sizeof(vectors)/sizeof(*vectors);i++){
   const struct vector *v=&vectors[i];
   gh_game_mt mt,reference;gh_game_mt_seed_0030f2b0(&mt,v->seed);reference=mt;
   gh_frame_random frame={.auxiliary_word=v->aux,.lcg={.word=0x76543210},.policy=GH_FRAME_CHOP_REFERENCE};
   gh_enemy_attack_selection result={0};uint32_t pc=0xffffffff;
   C(!gh_enemy_attack_select_0021a654(&mt,&frame,v->dep,v->heat,v->rank,v->dist,&result,&pc)&&!pc);
   matches(&result,v);
   /*201 underflow and2284371E8 share21A654. Their437354/4373F0
    * alternate entries both point21A908, so reuse the original228 vectors. */
   if (v->dep == 0x228) {
     gh_game_mt plain;
     gh_game_mt_seed_0030f2b0(&plain, v->seed);
     gh_frame_random pf = {
         .auxiliary_word = v->aux, .lcg = {.word = 0x76543210}, .policy = GH_FRAME_CHOP_REFERENCE};
     gh_enemy_attack_selection pr = {0};
     uint32_t pp = 0xffffffffu;
     C(!gh_enemy_attack_select_0021a654(&plain, &pf, 0x201, v->heat, v->rank, v->dist, &pr, &pp) && !pp);
     matches(&pr, v);
     C(!memcmp(&plain, &mt, sizeof(mt)) && pf.auxiliary_word == v->final_aux && pf.lcg.word == 0x76543210);
     if (v->byte_draws) {
       gh_game_mt_seed_0030f2b0(&plain, v->seed);
       const gh_game_mt before_mt = plain;
       memset(&pr, 0xa5, sizeof(pr));
       const gh_enemy_attack_selection before_result = pr;
       C(gh_enemy_attack_select_0021a654(&plain, NULL, 0x201, v->heat, v->rank, v->dist, &pr, &pp) ==
             GH_ACTOR_MOTION_ARGUMENT &&
         pp == 0x31cef8);
       C(!memcmp(&plain, &before_mt, sizeof(plain)) && !memcmp(&pr, &before_result, sizeof(pr)));
     }
   }
   for(unsigned draw=0;draw<v->draws;draw++){uint32_t ignored;C(!gh_game_mt_next_0030f348(&reference,&ignored));}
   C(!memcmp(&mt,&reference,sizeof(mt))&&frame.auxiliary_word==v->final_aux&&
     frame.lcg.word==0x76543210&&frame.policy==GH_FRAME_CHOP_REFERENCE&&fegetround()==modes[mode]);
   if(v->dep==0x227&&v->dist>0x40800000)unchanged_far227++;
   if(v->byte_draws){
    gh_game_mt_seed_0030f2b0(&mt,v->seed);reference=mt;
    frame.auxiliary_word=v->aux;gh_frame_random before_frame=frame;
    memset(&result,0xa5,sizeof(result));gh_enemy_attack_selection before=result;
    C(gh_enemy_attack_select_0021a654(&mt,NULL,v->dep,v->heat,v->rank,v->dist,&result,&pc)==GH_ACTOR_MOTION_ARGUMENT&&pc==0x31cef8);
    C(!memcmp(&mt,&reference,sizeof(mt))&&!memcmp(&result,&before,sizeof(result)));
    frame.policy=0;gh_frame_random invalid_frame=frame;
    C(gh_enemy_attack_select_0021a654(&mt,&frame,v->dep,v->heat,v->rank,v->dist,&result,&pc)==GH_ACTOR_MOTION_ARGUMENT&&pc==0x31cef8);
    C(!memcmp(&mt,&reference,sizeof(mt))&&!memcmp(&frame,&invalid_frame,sizeof(frame))&&!memcmp(&result,&before,sizeof(result)));
    frame=before_frame;
    C(!gh_enemy_attack_select_0021a654(&mt,&frame,v->dep,v->heat,v->rank,v->dist,&result,&pc)&&!pc);
    matches(&result,v);C(frame.auxiliary_word==v->final_aux);retries++;
   }
  }
 }
 C(retries&&unchanged_far227);C(!fesetround(saved));
 printf("PASS 1920 original branch vectors x4 FEnv; exact MT/byte stream consumption; %u binding retries; %u existing far227 vectors\n",retries,unchanged_far227);
 return 0;
}
