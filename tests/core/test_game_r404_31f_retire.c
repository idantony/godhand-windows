#include "game_om309.h"
#include "game_scene_at_geometry.h"
#include "game_om30a.h"
#include "game_om_frame.h"
#include "game_om300_retire.h"
#include "game_object_live_trans.h"
#include "game_om041c.h"
#include "r003_flags.h"
#include "id_layout_rotation.h"
#include "game_om35d.h"
#include "game_om35a.h"
#include "game_om35ef.h"
#include "game_om359.h"
#include "game_player_targets.h"
#include "game_esp_create.h"
#include "game_effects_frame.h"
#include "game_camera_envelope.h"
#include "game_om324.h"
#include "game_om310.h"
#include "game_actor_model_nodes.h"
#include <math.h>
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint32_t w(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}
#include "r404_31f_fixture.inc"
int main(int argc,char**argv){C(argc==3);gh_disc *disc;C(!gh_disc_open(argv[1],&disc));FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long n=ftell(f);C(n>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)n);C(elf&&fread(elf,1,(size_t)n,f)==(size_t)n);fclose(f);check_r404_31f(disc,elf,(size_t)n);free(elf);gh_disc_close(disc);return 0;}
