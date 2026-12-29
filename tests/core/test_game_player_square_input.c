#include "../../src/core/game_player_square_input.h"
#include "../../src/platform/disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(expr) do { if(!(expr)){fprintf(stderr,"line %d: %s\n",__LINE__,#expr);return 1;} } while(0)
static uint32_t word(const void *p){uint32_t v;memcpy(&v,p,4);return v;}
static void put(void *p,uint32_t v){memcpy(p,&v,4);}

int main(int argc,char **argv)
{
    gh_disc *disc;
    C(argc==2&&!gh_disc_open(argv[1],&disc));
    uint8_t descriptors[16],combo[24];
    C(!gh_disc_read_boot_elf(disc,0x3bd0f0-0xff000+11*8,descriptors,sizeof(descriptors)));
    C(word(descriptors)==0xffff0000&&word(descriptors+4)==0x10d3a8&&
      word(descriptors+8)==0xffff0000&&word(descriptors+12)==0x10de70);
    C(!gh_disc_read_boot_elf(disc,0x41d1a0-0xff000,combo,sizeof(combo)));
    C(word(combo)==0x12c034&&word(combo+12)==0x12c078);
    gh_disc_close(disc);

    uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0},save_bytes[GH_CORE_SAVE_BYTES];
    gh_title_player_view player;
    gh_boot_work work={0};
    gh_game_init_state *init=calloc(1,sizeof(*init));
    gh_core_save_view save={save_bytes,sizeof(save_bytes)};
    C(init&&!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
    C(!gh_core_save_system_init(save)&&!gh_core_save_game_init(save,&work));
    C(word(save_bytes+0x1d0)==4&&word(save_bytes+0x1b0)==0);
    player_bytes[0x621]=3;
    put(player_bytes+0x2f4,0x03020100);
    int result;
    uint32_t frontier;
    C(!gh_player_square_input_00123fc8(&player,save,init,0,&result,&frontier)&&result==1&&
      !frontier&&word(player_bytes+0x2f4)==0x00000b00&&!word(player_bytes+0x5e0)&&
      player_bytes[0x621]==3);
    put(player_bytes+0x2f4,0x03020100);
    put(player_bytes+0x5e0,4);
    C(!gh_player_square_input_00123fc8(&player,save,init,1,&result,&frontier)&&result==0&&
      word(player_bytes+0x2f4)==0x03020100);
    init->heat[0x10]=1;
    C(!gh_player_square_input_00123fc8(&player,save,init,1,&result,&frontier)&&result==1&&
      word(player_bytes+0x2f4)==0x00000b00);
    init->heat[0x10]=0;
    put(player_bytes+0x5e0,0x00020003);
    C(!gh_player_square_input_00123fc8(&player,save,init,1,&result,&frontier)&&result==1&&
      !word(player_bytes+0x5e0));

    player_bytes[0x61f]=1;
    put(player_bytes+0x608,0x4016cbe4); /* Exact 135-degree boundary is neutral. */
    put(player_bytes+0x15f4,0x8000);
    C(!gh_player_square_input_00123fc8(&player,save,init,0,&result,&frontier)&&result==1&&
      word(player_bytes+0x2f4)==0x00000c00);
    put(player_bytes+0x608,0x4016cbe5);
    C(!gh_player_square_input_00123fc8(&player,save,init,0,&result,&frontier)&&result==1&&
      word(player_bytes+0x2f4)==0x00000b00&&word(player_bytes+0x5e0)==0x00030000);
    C(!gh_player_square_input_00123fc8(&player, save, init, 1, &result, &frontier) && result == 1);
    put(player_bytes + 0x5e0, 0x00030001);
    C(!gh_player_square_input_00123fc8(&player, save, init, 1, &result, &frontier) && result == 0 &&
      word(player_bytes + 0x5e0) == 0x00030001);
    player_bytes[0x3ac]=0x20;
    C(!gh_player_square_input_00123fc8(&player,save,init,1,&result,&frontier)&&result==1&&
      word(player_bytes+0x5e0)==0x00030000);
    /* Same signed 12C0B4 exhaustion gate for both Square sets. */
    for (unsigned back = 0; back < 2; ++back)
      for (unsigned cancel = 0; cancel < 2; ++cancel)
        for (unsigned heat = 0; heat < 2; ++heat)
          for (unsigned slot = 0; slot < 6; ++slot) {
            const unsigned set = back ? 3u : 0u, limit = back ? 1u : 4u;
            put(player_bytes + 0x608, back ? 0x4016cbe5u : 0x4016cbe4u);
            put(player_bytes + 0x15f4, 0);
            put(player_bytes + 0x5e0, (set << 16) | slot);
            put(player_bytes + 0x2f4, 0x10100u);
            player_bytes[0x3ac] = (uint8_t)(cancel ? 0x20 : 0);
            init->heat[0x10] = (uint8_t)heat;
            C(!gh_player_square_input_00123fc8(&player, save, init, 1, &result, &frontier) && !frontier);
            const int blocked = slot >= limit && !cancel && (back || !heat);
            C(result == !blocked && word(player_bytes + 0x2f4) == (blocked ? 0x10100u : 0xb00u));
            C(word(player_bytes + 0x5e0) == ((set << 16) | ((back && !blocked) ? 0 : slot)));
          }
    init->heat[0x10] = 0;
    /* Back Triangle precedes all neutral Triangle special branches. */
    C(word(combo + 16) == 0x12c084 && word(save_bytes + 0x21c) == 84 && word(save_bytes + 0x240) == 85);
    for (unsigned mode = 0; mode < 2; ++mode)
      for (unsigned back = 0; back < 2; ++back)
        for (unsigned current = 0; current < 2; ++current)
          for (unsigned full = 0; full < 2; ++full)
            for (unsigned cancel = 0; cancel < 2; ++cancel) {
              const unsigned set = back ? 4u : 1u;
              memset(player_bytes, 0, sizeof(player_bytes));
              player_bytes[0x622] = 2;
              player_bytes[0x61f] = 1;
              put(player_bytes + 0x608, back ? 0x4016cbe5u : 0x4016cbe4u);
              put(player_bytes + 0x15f4, back ? 0x38000 : 0);
              put(player_bytes + 0x2f4, 0x00010b00);
              const uint32_t prior = ((current ? set : 0u) << 16) | full;
              put(player_bytes + 0x5e0, prior);
              player_bytes[0x3ac] = (uint8_t)(cancel ? 0x20u : 0);
              C(!gh_player_triangle_input_00123f44(&player, save, (int)mode, &result, &frontier) &&
                !frontier);
              const int blocked = mode && current && full && !cancel;
              C(result == !blocked && word(player_bytes + 0x2f4) == (blocked ? 0x00010b00u : 0x00000b00u) &&
                word(player_bytes + 0x5e0) == (blocked ? prior : set << 16));
            }
    player_bytes[0x3ac] = 0;
    put(player_bytes + 0x5e0, 0x40001);
    C(gh_player_triangle_input_00123f44(&player, (gh_core_save_view){save_bytes, 0x263}, 1, &result,
                                        &frontier) == GH_PLAYER_FRAME_ARGUMENT &&
      frontier == 0x1fb830 && word(player_bytes + 0x5e0) == 0x40001);
    /* Original Circle branch, shared by idle and interruptible callers. */
    for(unsigned mode=0;mode<2;++mode)for(unsigned back=0;back<2;++back)
    for(unsigned current=0;current<2;++current)for(unsigned exhausted=0;exhausted<2;++exhausted)
    for(unsigned cancel=0;cancel<2;++cancel){
        const unsigned set=back?5u:2u;
        memset(player_bytes,0,sizeof(player_bytes));player_bytes[0x623]=3;player_bytes[0x61f]=(uint8_t)back;
        put(player_bytes+0x608,back?0x4016cbe5u:0);put(player_bytes+0x2f4,0x00010b00);
        put(player_bytes+0x5e0,((current?set:0u)<<16)|(exhausted?4u:1u));
        put(save_bytes+0x1d0+set*0x24,4);player_bytes[0x3ac]=(uint8_t)(0x10u|(cancel?0x20u:0u));
        const uint32_t before=word(player_bytes+0x5e0);
        C(!gh_player_circle_input_00123de4(&player,save,(int)mode,&result,&frontier)&&!frontier);
        const int blocked=mode&&current&&exhausted&&!cancel;
        C(result==!blocked&&word(player_bytes+0x2f4)==(blocked?0x00010b00u:0x00000b00u)&&
          word(player_bytes+0x5e0)==(blocked?before:set<<16));
    }
    for(unsigned maximum=0;maximum<2;++maximum){
        memset(player_bytes,0,sizeof(player_bytes));player_bytes[0x623]=3;player_bytes[0x3ac]=0x10;
        put(player_bytes+0x5e0,0x00020000);put(player_bytes+0x2f4,0x00010b00);
        put(save_bytes+0x218,maximum?0xffffffffu:0);
        C(!gh_player_circle_input_00123de4(&player,save,1,&result,&frontier)&&!result&&
          word(player_bytes+0x2f4)==0x00010b00&&word(player_bytes+0x5e0)==0x00020000);
    }
    memset(player_bytes,0,sizeof(player_bytes));player_bytes[0x623]=3;
    put(player_bytes+0x15f4,0x8000);put(player_bytes+0x5e0,0x00020004);
    C(!gh_player_circle_input_00123de4(&player,(gh_core_save_view){0},1,&result,&frontier)&&result&&
      word(player_bytes+0x2f4)==0x02000c00&&word(player_bytes+0x5e0)==0x00020004);
    player_bytes[0x61f]=1;put(player_bytes+0x608,0x7fc00000);
    C(gh_player_circle_input_00123de4(&player,save,1,&result,&frontier)==GH_PLAYER_FRAME_NUMERIC&&frontier==0x123de4);
    put(player_bytes+0x608,0x4016cbe4);put(player_bytes+0x15f4,0);put(player_bytes+0x5e0,0x00020001);
    C(gh_player_circle_input_00123de4(&player,(gh_core_save_view){save_bytes,0x21b},1,&result,&frontier)==
      GH_PLAYER_FRAME_ARGUMENT&&frontier==0x1fb830);
    C(gh_player_circle_input_00123de4(&player,save,2,&result,&frontier)==GH_PLAYER_FRAME_ARGUMENT);
    player_bytes[0x623]=0;C(gh_player_circle_input_00123de4(&player,save,1,&result,&frontier)==GH_PLAYER_FRAME_ARGUMENT);
    puts("PASS shared original Circle mode0/1, set2/set5, exact exhausted+SEQ20 gate, mode8000, threshold and malformed bindings");
    free(init);
    puts("PASS actual ISO mode table and Move dispatch, NewGame Square combo0, heat/caller gates, backwards boundary and alternate state");
    return 0;
}
