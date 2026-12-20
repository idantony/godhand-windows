#include "game_collision_scroll.h"
#include "../platform/disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL %d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t w(const uint8_t*p){uint32_t v;memcpy(&v,p,4);return v;}
static void test_r205_layers(gh_disc *disc)
{
 size_t index;gh_disc_entry file;
 C(!gh_disc_find(disc,"st2/r205.dat",&index)&&!gh_disc_entry_at(disc,index,&file));
 uint8_t *room=malloc((size_t)file.size);
 C(room&&!gh_disc_read(disc,index,0,room,(size_t)file.size));
 gh_bundle bundle;gh_game_scene_tables s={0};gh_collision_scroll_mutation m={0};
 C(!gh_bundle_open(room,(size_t)file.size,&bundle)&&!gh_scene_actors_0012e670(&s,&bundle));
 const gh_scene_table_view before=s.actor_links[4].view,materials=s.actor_links[1].view;
 uint32_t changed=0;
 C(!gh_collision_scroll_set_layer_enabled_00133330(&s,&m,3,0,&changed)&&!changed&&!m.owned);
 s.actor_links[1].view.size=16;
 C(gh_collision_scroll_set_layer_enabled_00133330(&s,&m,2,1,&changed)==GH_TABLE_BOUNDS&&!changed&&!m.owned);
 s.actor_links[1].view=materials;
 C(!gh_collision_scroll_set_layer_enabled_00133330(&s,&m,2,1,&changed)&&changed==12&&m.owned);
 const uint8_t *owner=m.owned;
 C(!gh_collision_scroll_set_layer_enabled_00133330(&s,&m,1,0,&changed)&&changed==26&&m.owned==owner);
 C(s.actor_links[4].view.bytes==owner&&owner!=before.bytes);
 for(unsigned i=0;i<306;i++){
  const uint8_t *row=before.bytes+20*i;
  const unsigned layer=materials.bytes[(row[12]+256u*row[13])*16+13];
  const uint32_t old=w(row+16);
  C(!memcmp(row,owner+i*20,16));
  C(w(owner+i*20+16)==(layer==1?old|2u:layer==2?old&~2u:old));
 }
 C(!gh_collision_scroll_mutation_release(&m)&&s.actor_links[4].view.bytes==before.bytes);
 C(!gh_scene_actors_reset_0012e800(&s));free(room);
}
int main(int argc,char**argv){gh_disc*d;size_t i;gh_disc_entry e;C(argc==2&&!gh_disc_open(argv[1],&d)&&!gh_disc_find(d,"st1/r100.dat",&i)&&!gh_disc_entry_at(d,i,&e));uint8_t*p=malloc((size_t)e.size),*original=malloc((size_t)e.size);C(p&&original&&!gh_disc_read(d,i,0,p,(size_t)e.size));memcpy(original,p,(size_t)e.size);gh_bundle b;C(!gh_bundle_open(p,(size_t)e.size,&b));gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&b));gh_collision_scroll_mutation m={0};uint32_t changed=1;gh_scene_table_view before=tables.actor_links[4].view;
 C(!gh_collision_scroll_set_enabled_001332d0(&tables,&m,"notfound",0,&changed)&&!changed&&!m.owned);
 C(!gh_collision_scroll_set_enabled_001332d0(&tables,&m,"H03_Jfl2",0,&changed)&&changed==12&&m.owned&&tables.actor_links[4].view.bytes==m.owned&&m.original.bytes==before.bytes);
 for(unsigned n=0;n<680;n++){uint32_t old=w(before.bytes+n*20+16),now=w(tables.actor_links[4].view.bytes+n*20+16);C(now==(n>=385&&n<397?old|2u:old));}
 C(!gh_collision_scroll_set_enabled_001332d0(&tables,&m,"H03_Jfl3",0,&changed)&&changed==12);for(unsigned n=397;n<409;n++)C(w(tables.actor_links[4].view.bytes+n*20+16)&2);
 C(!gh_collision_scroll_set_enabled_001332d0(&tables,&m,"H03_Jfl2",1,&changed)&&changed==12);for(unsigned n=385;n<397;n++)C(!(w(tables.actor_links[4].view.bytes+n*20+16)&2));
 /* BC0's post-event H03_gt collision operation uses this same live view. */
 const gh_scene_table_view names=tables.actor_links[0].view;
 unsigned start=0,count=0,matches=0;
 for(size_t n=0;n<names.size/20;n++){
  const uint8_t *record=names.bytes+n*20;
  if(memcmp(record+12,"H03_gt",7))continue;
  start=record[8]|(unsigned)record[9]<<8;
  count=record[10]|(unsigned)record[11]<<8;
  matches++;
 }
 C(matches==1&&count&&start+count<=680);
 printf("R100 H03_gt starts at triangle %u and spans %u\n",start,count);
 uint8_t *owner=m.owned;
 C(!gh_collision_scroll_set_enabled_001332d0(&tables,&m,"H03_gt",0,&changed)&&changed==count&&m.owned==owner);
 for(unsigned n=0;n<680;n++){
  uint32_t old=w(before.bytes+n*20+16),now=w(m.owned+n*20+16);
  C(now==(n>=start&&n<start+count?old|2u:n>=397&&n<409?old|2u:old));
 }
 C(!gh_collision_scroll_set_enabled_001332d0(&tables,&m,"H03_gt",1,&changed)&&changed==count&&m.owned==owner);
 C(!memcmp(p,original,(size_t)e.size)&&!gh_collision_scroll_mutation_release(&m)&&tables.actor_links[4].view.bytes==before.bytes);
 C(!gh_collision_scroll_set_enabled_001332d0(&tables,&m,"H03_Jfl2",0,&changed)&&!gh_scene_actors_reset_0012e800(&tables)&&!gh_collision_scroll_mutation_release(&m)&&!tables.actor_links[4].view.bytes);free(original);free(p);test_r205_layers(d);gh_disc_close(d);puts("PASS realR100168namedgroups/680triangles exacttwo12triangle toggles, sharedcanonicalview notshadow, immutableasset and safe nativeborrow release/reset");return 0;}
