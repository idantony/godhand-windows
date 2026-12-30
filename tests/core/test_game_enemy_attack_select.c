#include "game_enemy_move.h"
#include "game_enemy_recovery_rows.h"
#include "game_enemy_high_attack.h"
#include <fenv.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
#include "r200_attack15_vectors.h"

/* A file-backed PT_LOAD keeps this test independent of a disc. Only
 * explicitly mapped branches can succeed. */
static uint8_t dispatch_elf[0x400];
static void dispatch_word(uint32_t address, uint32_t value)
{
  const size_t offset = 0x80u + address - 0x437150u;
  C(offset <= sizeof(dispatch_elf) - 4);
  memcpy(dispatch_elf + offset, &value, 4);
}
static void init_dispatch(void)
{
  memcpy(dispatch_elf, "\177ELF\1\1", 6);
  dispatch_elf[18] = 8;
  dispatch_elf[28] = 52;
  dispatch_elf[42] = 32;
  dispatch_elf[44] = 1;
  const uint32_t ph[] = {1, 0x80, 0x437150, 0, sizeof(dispatch_elf) - 0x80};
  memcpy(dispatch_elf + 52, ph, sizeof(ph));
  dispatch_word(0x4371e4, 0x21a654);
  dispatch_word(0x4371e8, 0x21a654);
  dispatch_word(0x437350 + 4, 0x21a908);
  dispatch_word(0x437350 + 4 * 0x27, 0x21a8a4);
  dispatch_word(0x437350 + 4 * 0x28, 0x21a908);
}
#include "recovery_26f120_fixture.inc"
static void check_default_dispatch_failure(void)
{
  gh_game_mt mt, before;
  uint32_t pc;
  gh_enemy_attack_selection got, prior;
  memset(&got, 0x5a, sizeof(got));
  memcpy(&prior, &got, sizeof(got));
  gh_game_mt_seed_0030f2b0(&mt, 0);
  before = mt;
  /* Seed zero takes the alternate. A missing primary, alternate or
   * five-way entry must leave the borrowed stream and result untouched. */
  for (unsigned i = 0; i < 3; i++) {
    if (i == 1)
      dispatch_word(0x437150 + 4 * (0x23a - 0x202), 0x21a654);
    if (i == 2)
      dispatch_word(0x437350 + 4 * 0x3a, 0x21aa28);
    C(gh_enemy_attack_select_0021a654(dispatch_elf, sizeof(dispatch_elf), &mt, NULL, 0x23a, 1, 5, 0, &got,
                                      &pc) == GH_ACTOR_MOTION_UNSUPPORTED);
    C(pc == (i == 0 ? 0x21a628u : i == 1 ? 0x21a89cu : 0x21aa60u));
    C(!memcmp(&before, &mt, sizeof(mt)) && !memcmp(&got, &prior, sizeof(got)));
  }
  /* Change the alternate target alone. A dependency whitelist cannot
   * distinguish these two calls. */
  dispatch_word(0x437350, 0x21ac0c);
  C(!gh_enemy_attack_select_0021a654(dispatch_elf, sizeof(dispatch_elf), &mt, NULL, 0x200, 1, 5, 0, &got,
                                     &pc) &&
    got.row == 0x150);
  mt = before;
  dispatch_word(0x437350, 0x21a8a4);
  C(!gh_enemy_attack_select_0021a654(dispatch_elf, sizeof(dispatch_elf), &mt, NULL, 0x200, 1, 5, 0, &got,
                                     &pc) &&
    got.row == 0x21c);
}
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
            C(!gh_enemy_attack_select_0021a654(dispatch_elf,sizeof(dispatch_elf),&mt, NULL, 0x227, 1, 4,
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

/* 437150 / 21B1C8 / 21B5C4. Test the dispatcher and the held call
 * separately. The latter can outlive a change to Heat. */
static void unarmed_selector(void)
{
  static const unsigned deps[] = {0x202, 0x203, 0x216, 0x22a, 0x24b};
  static const unsigned near_rows[2][3] = {{0x6a4, 0x6a4, 0x6b0}, {0x6f4, 0x6a4, 0x6b0}};
  static const unsigned far_rows[2][3] = {{0x69c, 0x69c, 0x69c}, {0x69c, 0x69c, 0x6dc}};
  unsigned extended = 0, ordinary = 0;
  for (unsigned j = 0; j < 5; ++j)
    for (unsigned heat = 1; heat <= 5; ++heat)
      for (unsigned far = 0; far < 2; ++far)
        for (unsigned seed = 0; seed < 12; ++seed) {
          const unsigned dep = deps[j];
          gh_game_mt mt, expected;
          gh_game_mt_seed_0030f2b0(&mt, seed);
          expected = mt;
          gh_enemy_attack_selection got;
          uint32_t pc = ~0u, draw = 0;
          if (j < 3 || far)
            C(!gh_game_mt_next_0030f348(&expected, &draw));
          unsigned row = j >= 3 ? (!far       ? 0x6f4
                                   : draw & 1 ? 0x69c
                                              : 0x6dc)
                                : (far ? far_rows : near_rows)[heat > 1][draw % 3];
          if (dep == 0x216 && far) {
            C(!gh_game_mt_next_0030f348(&expected, &draw));
            if (draw & 1) {
              row = 0x6d0;
              ++extended;
            } else
              ++ordinary;
          }
          C(!gh_enemy_unarmed_attack_select_0021b1c8(&mt, dep, heat, 0x4038f5c2u + far, &got, &pc));
          C(!pc && !memcmp(&mt, &expected, sizeof(mt)) && got.row == row && got.shape == (far ? 0 : 2));
          C(got.power == (row == 0x6b0 ? 60 : row == 0x69c ? 30 : 20));
          C(got.kind == (got.power == 20 ? 0x37 : 0x3e) && !got.timed && got.speed_bits == 0x3f800000u);
          C(got.tracking == (row == 0x6d0 ? 140 : got.power == 20 ? 15 : 50));
          const gh_md1_attack_row *r = gh_md1_attack_at(row, gh_md1_attack_family(dep));
          C(r && gh_md1_sequence_delta(r, heat) == (heat == 5 && row != 0x6b0 && row != 0x69c ? 8 : 4));
        }
  C(extended && ordinary);
  uint8_t data[0x700] = {0};
  const uint32_t words[] = {0x1100, 0x2400, 0x2500};
  memcpy(data + 0x6d0, words, sizeof(words));
  for (unsigned j = 0; j < 5; ++j)
    for (unsigned col = 1; col <= 2; ++col) {
      size_t at = ~(size_t)0;
      const gh_md1_attack_set set = gh_md1_attack_family(deps[j]);
      const gh_md1_attack_row *r = gh_md1_issued_attack(data, sizeof(data), words[0], words[col], set, &at);
      if (deps[j] != 0x216) {
        C(!r && at == ~(size_t)0);
        continue;
      }
      C(r && r->row == 0x6d0 && r->frames == 181 && r->intervals == 10 && at == 0x6d0 + 4 * col);
      C(!gh_md1_issued_attack(data, at + 3, words[0], words[col], set, NULL));
    }
  /* A forbidden alias cannot hide the allowed row on the short dispatcher. */
  memcpy(data + 0x6a4, words, sizeof(words));
  memcpy(data + 0x6dc, words, sizeof(words));
  const gh_md1_attack_row *r =
      gh_md1_issued_attack(data, sizeof(data), words[0], words[2], GH_MD1_SHORT, NULL);
  C(r && r->row == 0x6dc && !gh_md1_attack_at(0x6b0, GH_MD1_SHORT));
  memcpy(data + 0x69c, words, sizeof(words));
  C(!gh_md1_attack_pair(data, 0x6a8, words[0], words[2]));
  gh_game_mt mt, initial;
  gh_game_mt_seed_0030f2b0(&mt, 9);
  initial = mt;
  gh_enemy_attack_selection out, prior;
  memset(&out, 0xa5, sizeof(out));
  memcpy(&prior, &out, sizeof(prior));
  uint32_t pc;
  C(gh_enemy_unarmed_attack_select_0021b1c8(&mt, 0x217, 2, 0, &out, &pc) && pc == 0x21b1c8);
  C(gh_enemy_unarmed_attack_select_0021b1c8(&mt, 0x24b, 0, 0, &out, &pc) && pc == 0x21b5c4);
  C(gh_enemy_unarmed_attack_select_0021b1c8(&mt, 0x216, 2, 0x7fc00000, &out, &pc));
  C(!memcmp(&mt, &initial, sizeof(mt)) && !memcmp(&out, &prior, sizeof(out)));
}

static void issued_sequence_columns(void)
{
  /* A later Heat change cannot replace the column handed to 21F658.
   * EM52 uses the high bits for the effect group. EM79 can select +12. */
  const unsigned cold = gh_melee_heat_column(1), hot = gh_melee_heat_column(5);
  C(gh_melee_sequence_word(0x8e4, cold) == 0x8e8);
  C(gh_melee_sequence_word(0x8e4, hot) == 0x8ec);
  C(gh_melee_sequence_word(0x257c, 0x60 | cold) == 0x2580);
  C(gh_melee_sequence_word(0x908, 12) == 0x914);
  C(!gh_melee_sequence_word(0x8e4, 0x40) && !gh_melee_sequence_word(0x8e4, 0xff));
  C(!gh_melee_sequence_word(0, 4) && !gh_melee_sequence_word(0x8e5, 4));
  C(!gh_melee_sequence_word(0xfff8, 8));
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
static void high_attack_directory(void)
{
  uint8_t data[0x1170] = {0};
  const uint16_t rows[] = {0x1134, 0x114c, 0x1158, 0x1164};
  C(GH_HIGH_ATTACK_COUNT == 4);
  for (unsigned i = 0; i < 4; ++i) {
    const unsigned row = rows[i];
    const uint32_t pair[] = {1, 10 + i, 20 + i};
    memcpy(data + row, pair, sizeof(pair));
    C(gh_high_attack_rows[i] == row);
    C(gh_high_attack_row(data, row + 12, 1, 10 + i) == row);
    C(gh_high_attack_row(data, row + 12, 1, 20 + i) == row);
    C(!gh_high_attack_row(data, row + 11, 1, 10 + i));
    C(!gh_high_attack_row(data, sizeof(data), 2, 20 + i));
  }
  memcpy(data + rows[3], data + rows[1], 12);
  C(gh_high_attack_row(data, sizeof(data), 1, 21) == rows[1]);
  C(!gh_high_attack_row(data, sizeof(data), 1, 23));
  C(!gh_high_attack_row(NULL, sizeof(data), 1, 10));
}

int main(void)
{
 high_attack_directory();
 init_dispatch();
 check_default_dispatch_failure();
 boss_pair_draw_boundary();
 issued_sequence_columns();
 charge_sequence_rows();
 recovery_26f120_fixture();
 em27_distance_draw_boundary();
 unarmed_selector();
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 const int saved=fegetround();unsigned retries=0,unchanged_far227=0;
 for(unsigned mode=0;mode<4;mode++){
  C(!fesetround(modes[mode]));
  for(size_t i=0;i<sizeof(vectors)/sizeof(*vectors);i++){
   const struct vector *v=&vectors[i];
   gh_game_mt mt,reference;gh_game_mt_seed_0030f2b0(&mt,v->seed);reference=mt;
   gh_frame_random frame={.auxiliary_word=v->aux,.lcg={.word=0x76543210},.policy=GH_FRAME_CHOP_REFERENCE};
   gh_enemy_attack_selection result={0};uint32_t pc=0xffffffff;
   C(!gh_enemy_attack_select_0021a654(dispatch_elf,sizeof(dispatch_elf),&mt,&frame,v->dep,v->heat,v->rank,v->dist,&result,&pc)&&!pc);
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
     C(!gh_enemy_attack_select_0021a654(dispatch_elf,sizeof(dispatch_elf),&plain, &pf, 0x201, v->heat, v->rank, v->dist, &pr, &pp) && !pp);
     matches(&pr, v);
     C(!memcmp(&plain, &mt, sizeof(mt)) && pf.auxiliary_word == v->final_aux && pf.lcg.word == 0x76543210);
     if (v->byte_draws) {
       gh_game_mt_seed_0030f2b0(&plain, v->seed);
       const gh_game_mt before_mt = plain;
       memset(&pr, 0xa5, sizeof(pr));
       const gh_enemy_attack_selection before_result = pr;
       C(gh_enemy_attack_select_0021a654(dispatch_elf,sizeof(dispatch_elf),&plain, NULL, 0x201, v->heat, v->rank, v->dist, &pr, &pp) ==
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
    C(gh_enemy_attack_select_0021a654(dispatch_elf, sizeof(dispatch_elf), &mt, NULL, v->dep, v->heat,
                                      v->rank, v->dist, &result, &pc) == GH_ACTOR_MOTION_ARGUMENT &&
      pc == 0x31cef8);
    C(!memcmp(&mt,&reference,sizeof(mt))&&!memcmp(&result,&before,sizeof(result)));
    frame.policy=0;gh_frame_random invalid_frame=frame;
    C(gh_enemy_attack_select_0021a654(dispatch_elf, sizeof(dispatch_elf), &mt, &frame, v->dep, v->heat,
                                      v->rank, v->dist, &result, &pc) == GH_ACTOR_MOTION_ARGUMENT &&
      pc == 0x31cef8);
    C(!memcmp(&mt,&reference,sizeof(mt))&&!memcmp(&frame,&invalid_frame,sizeof(frame))&&!memcmp(&result,&before,sizeof(result)));
    frame=before_frame;
    C(!gh_enemy_attack_select_0021a654(dispatch_elf,sizeof(dispatch_elf),&mt,&frame,v->dep,v->heat,v->rank,v->dist,&result,&pc)&&!pc);
    matches(&result,v);C(frame.auxiliary_word==v->final_aux);retries++;
   }
  }
 }
 C(retries&&unchanged_far227);C(!fesetround(saved));
 printf("PASS 1920 original branch vectors x4 FEnv; exact MT/byte stream consumption; %u binding retries; %u existing far227 vectors\n",retries,unchanged_far227);
 return 0;
}
