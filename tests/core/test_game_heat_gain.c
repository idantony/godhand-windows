#include "game_init.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#include <errno.h>
#include <math.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t r32(const uint8_t*b,size_t o){uint32_t v;memcpy(&v,b+o,4);return v;}
static void w32(uint8_t*b,size_t o,uint32_t v){memcpy(b+o,&v,4);}
static float rf(const uint8_t*b,size_t o){float v;memcpy(&v,b+o,4);return v;}
#include "heat_full_gain_fixture.inc"
int main(void){check_heat_full_gain();return 0;}
