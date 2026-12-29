#include "game_om320.h"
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
/* Reuse the genuine one-record factory/Move/Trans fixture after the
 * original four-mode constructor checks below. Keep its loader local. */
#define load om320_break_fixture_load
#include "registered_fragment_break_fixture.inc"
#undef load

int main(int argc,char**argv){C(argc==3);FILE*ef=fopen(argv[2],"rb");C(ef&&!fseek(ef,0,SEEK_END));long en=ftell(ef);C(en>0&&!fseek(ef,0,SEEK_SET));uint8_t*elf=malloc((size_t)en);C(elf&&fread(elf,1,(size_t)en,ef)==(size_t)en);fclose(ef);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t rn,fn,f3n,f4n,f5n,f7n,fan,fen,f10n,f20n;uint8_t*raw=load(d,"st1/r100.dat",&rn),*file=load(d,"om/om00.dat",&fn);uint8_t*file3=load(d,"om/om03.dat",&f3n);uint8_t*file4=load(d,"om/om04.dat",&f4n);uint8_t*file5=load(d,"om/om05.dat",&f5n);uint8_t*file7=load(d,"om/om07.dat",&f7n);uint8_t*filea=load(d,"om/om0a.dat",&fan);uint8_t*filee=load(d,"om/om0e.dat",&fen);uint8_t*file10=load(d,"om/om10.dat",&f10n);uint8_t*file20=load(d,"om/om20.dat",&f20n);gh_bundle room;gh_bundle_entry oms;C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));gh_om_scene_placements placement={0};int original;C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED);gh_om_placement_record first;C(!gh_om_scene_record_at(&placement,0,&first)&&first.type==0x300&&first.bytes[0x2d]==0);gh_game_prepare prepare={0};uint8_t state=0;C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x100,&state));gh_room_state room_state;C(!gh_room_state_select_002bebc8(&prepare,0x100,0,&room_state));gh_heap*heap;gh_room_pools pools={0};C(!gh_heap_create(16*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));size_t baseline=gh_heap_used(heap);gh_stage_slots gs={0},rs={0};gh_game_objects*global,*local;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));int added;C(!gh_game_objects_add_pinned_001fece0(global,0x300,file,fn,&added)&&!gh_game_objects_set_file_extent(global,0x300,file,fn));C(!gh_game_objects_add_pinned_001fece0(global,0x303,file3,f3n,&added)&&!gh_game_objects_set_file_extent(global,0x303,file3,f3n));C(!gh_game_objects_add_pinned_001fece0(global,0x304,file4,f4n,&added)&&!gh_game_objects_set_file_extent(global,0x304,file4,f4n));C(!gh_game_objects_add_pinned_001fece0(global,0x305,file5,f5n,&added)&&!gh_game_objects_set_file_extent(global,0x305,file5,f5n));C(!gh_game_objects_add_pinned_001fece0(global,0x307,file7,f7n,&added)&&!gh_game_objects_set_file_extent(global,0x307,file7,f7n));C(!gh_game_objects_add_pinned_001fece0(global,0x30a,filea,fan,&added)&&!gh_game_objects_set_file_extent(global,0x30a,filea,fan));C(!gh_game_objects_add_pinned_001fece0(global,0x30e,filee,fen,&added)&&!gh_game_objects_set_file_extent(global,0x30e,filee,fen));C(!gh_game_objects_add_pinned_001fece0(global,0x310,file10,f10n,&added)&&!gh_game_objects_set_file_extent(global,0x310,file10,f10n));C(!gh_game_objects_add_pinned_001fece0(global,0x320,file20,f20n,&added)&&!gh_game_objects_set_file_extent(global,0x320,file20,f20n));gh_boot_work work={0};uint8_t serial=0;uint32_t fog=0x123456;gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&init};const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};gh_game_math_globals math={0};C(!gh_game_math_globals_from_elf(&math,elf,(size_t)en)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));baseline=gh_heap_used(heap);gh_game_init_state*hitstate=malloc(sizeof(*hitstate));C(hitstate);gh_game_init_state_initialize(hitstate);uint32_t frontier;C(!gh_hitarea_objects_construct_001fde00(hitstate,&frontier)&&!gh_game_object_pool_reset_001fdea8(hitstate));gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};uint8_t foreign_raw[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view foreign_actor;C(!gh_title_player_construct_00107e40(foreign_raw,sizeof(foreign_raw),&foreign_actor));gh_hitarea_object foreign_unit;int nonnull;C(!gh_hitarea_object_create_001fe218(hitstate,&foreign_actor,0,&foreign_unit,&nonnull,&frontier)&&nonnull);uint32_t zero[3]={0};int index;C(!gh_hitarea_add_sphere_001fdaf0(&foreign_unit,&shapes,foreign_raw+0x80,zero,0x3e800000,&index,&frontier)&&index==0);const uint8_t*foreign_node;gh_collision_pair_shape foreign_shape;C(!gh_hitarea_node_at(&foreign_unit,0,&foreign_node,&foreign_shape));gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));gh_om_door_shared shared={0};C(!gh_om_door_shared_from_elf(&shared,elf,(size_t)en));

 _Alignas(16)uint8_t constructor[0x800];memset(constructor,0xa5,sizeof(constructor));gh_title_player_view constructed;C(gh_om320_construct_00195c20(constructor,sizeof(constructor)-1,&constructed)==GH_PLACE_BOUNDS&&constructor[0]==0xa5);C(!gh_om320_construct_00195c20(constructor,sizeof(constructor),&constructed)&&w(constructor+0x214)==0x424c30&&w(constructor+0x610)==0xa5a5a5a5);for(unsigned i=0;i<5;i++){uint8_t*r=constructor+0x620+i*0x60;for(unsigned j=0;j<5;j++)C(!w(r+j*16)&&w(r+j*16+12)==0x3f800000);C(!r[0x54]&&r[0x55]==0xa5&&w(r+0x50)==0xa5a5a5a5);}
 for(unsigned mode=0;mode<4;mode++){init.player=NULL;init.init=hitstate;init.shapes=&shapes;init.dynamic=&dynamic;init.door_shared=&shared;gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,69));gh_object_resource_bindings resources={0};factory.bindings.resources=&resources;C(!fesetround(modes[mode])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
 for(unsigned ri=0;ri<47;ri++){gh_om_placement_record record;C(!gh_om_scene_record_at(&placement,ri,&record));gh_scene_placement_status status=gh_om_factory_create_record(&factory,&record,&original);if(ri==44){C(status==GH_PLACE_UNSUPPORTED&&factory.frontier==0x2db6b0&&factory.count==44&&!original);/* ExplicitQA scalar fixture in SAMEcanonicalforeignplayer object, notproductiondefault. */uint32_t factor=(mode&1)?0x3fb33333:0x3fa00000;memcpy(foreign_raw+0x600,&factor,4);init.player=&foreign_actor;status=gh_om_factory_create_record(&factory,&record,&original);}if(status)fprintf(stderr,"record%u class%X status%d frontier%X detail%u\n",ri,record.type,status,factory.frontier,factory.detail);C(!status&&original&&factory.count==ri+1);}
 C(tables.pending_actor_count==3&&pools.blocks[0].used_count==326&&pools.blocks[1].used_count==94);
 C(fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);for(unsigned ri=45;ri<47;ri++){gh_om_object*o=factory.objects+ri;gh_om320_state*state320=(gh_om320_state*)o->initialization;uint8_t*p=o->view.bytes;C(o->source.type==0x320&&o->allocation.bytes==0x800&&state320->stage==5&&state320->common.model.ready&&state320->common.model.part_count==5&&state320->common.model.script.mesh_count==2&&state320->segments==p+0x620&&p[0x60c]==5&&(w(p+0x5f6)&0xffff)==10&&w(p+0x5ec)==7&&(w(p+0x610)&0xffff)==30&&!memcmp(p+0x490,o->source.bytes,12)&&!memcmp(o->view.alias_f0,o->source.bytes,12));C(!state320->sphere_created&&state320->common.hitarea_created&&state320->common.hitarea.group==2&&state320->common.hitarea.bytes[0x48]==2&&(w(state320->common.hitarea.bytes)&1));const uint8_t*node;gh_collision_pair_shape box;C(!gh_hitarea_node_at(&state320->common.hitarea,0,&node,&box)&&w(box.record+0x1f0)==0x40a66666&&w(box.record+0x1f4)==0x3f4ccccd&&w(box.record+0x1f8)==0x4019999a&&w(box.record+0x120)==0&&w(box.record+0x124)==0xbecccccd);for(unsigned part=1;part<5;part++)C((w(state320->common.model.parts[part].bytes+0x154)&0x18)==0x18);
 float pos[3],angle[3];memcpy(pos,o->view.alias_f0,12);memcpy(angle,p+0x100,12);for(unsigned part=0;part<5;part++){long double point[3]={0};int current=(int)part;unsigned depth=0;while(current>=0){C(depth++<5);float local[3];memcpy(local,state320->common.model.parts[current].alias_d0,12);for(unsigned k=0;k<3;k++)point[k]+=local[k];current=state320->common.model.parts[current].parent;}for(unsigned axis=0;axis<3;axis++){unsigned i=(axis+1)%3,j=(axis+2)%3;long double x=point[i],y=point[j];point[i]=cosl(angle[axis])*x-sinl(angle[axis])*y;point[j]=sinl(angle[axis])*x+cosl(angle[axis])*y;}float actual[3];memcpy(actual,state320->common.model.parts[part].alias_f0,12);for(unsigned k=0;k<3;k++)C(fabsl((long double)actual[k]-(point[k]+pos[k]))<.0001L);}
 }
 gh_om_placement_record next;C(!gh_om_scene_record_at(&placement,47,&next)&&next.type==0x322&&gh_om_factory_create_record(&factory,&next,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1fe8a0&&factory.count==47);C(!gh_om_factory_release(&factory)&&!pools.blocks[0].used_count&&!pools.blocks[1].used_count&&!pools.vectors[0].count&&!pools.arenas[2].live_allocations&&gh_heap_used(heap)==baseline&&!tables.pending_actor_head&&!tables.pending_actor_count&&foreign_unit.bytes[0x4a]&&w(foreign_shape.record)==3);}
 /* Numeric leaf is deliberately boundedPCSX2-defaultChopZeroREFERENCE,
 nothardwareproof. Fourcallerroundingmodes mustnotchange111 vsnearest112. */
 for(unsigned m=0;m<4;m++){C(!fesetround(modes[m])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));int32_t value=777;uint32_t pc=0;C(!gh_om310_damage_rz_reference(0x3fb33333,&value,&pc)&&value==111&&!pc);C(!gh_om310_damage_rz_reference(0xbfb33333,&value,&pc)&&value==-111);C(!gh_om310_damage_rz_reference(0x3fa00000,&value,&pc)&&value==100);C(!gh_om310_damage_rz_reference(0x3f800000,&value,&pc)&&value==80);value=777;C(gh_om310_damage_rz_reference(0x49800000,&value,&pc)==GH_PLACE_UNSUPPORTED&&pc==0x18f218&&value==777);C(gh_om310_damage_rz_reference(0x7fc00000,&value,&pc)==GH_PLACE_UNSUPPORTED&&value==777);C(fegetround()==modes[m]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);}
 C(!fesetround(FE_TONEAREST));float factor;uint32_t bits=0x3fb33333;memcpy(&factor,&bits,4);volatile float nearest=factor*80.0f;C((int)nearest==112);
 C(!gh_hitarea_shapes_abort_object(&foreign_unit, &frontier) &&
   !gh_hitarea_object_release_empty_001fe278(&foreign_unit, &frontier) &&
   !gh_game_object_pool_release_001fdfa8(hitstate, &frontier));
 free(hitstate);
 C(!gh_scene_dynamic_release(&dynamic) && !gh_scene_actors_reset_0012e800(&tables) &&
   !gh_collision_pairs_release(&pairs));
 C(!fesetround(FE_TONEAREST));
 gh_game_objects_destroy(local);
 gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&pools) && !gh_heap_used(heap) && !gh_heap_destroy(heap));
 free(file20);
 free(file10);
 free(filee);
 free(filea);
 free(file7);
 free(file5);
 free(file4);
 free(file3);
 free(elf);
 free(file);
 free(raw);
 gh_disc_close(d);
 const gh_fragment_break_fixture_config roof0 = {.room_asset = "st1/r100.dat",
                                                 .object_asset = "om/om20.dat",
                                                 .room = 0x100,
                                                 .kind = 0x320,
                                                 .row = 45,
                                                 .count = 5,
                                                 .move = 0x195e58,
                                                 .destructor = 0x195ca8,
                                                 .sphere = 0};
 gh_fragment_break_fixture_config roof1 = roof0;
 roof1.row = 46;
 C(!gh_run_fragment_break_fixture(argc, argv, &roof0));
 C(!gh_run_fragment_break_fixture(argc, argv, &roof1));
 puts(
     "PASS actualR100 first47OMS incltwo320,realOM20 5parts/2nodes/shared1C28A0/BboxnegativeY/5F6counter10/realposthierarchy-doubleoracle/4FEnv/scopedforeigncleanup; nextclass322realmissingresource1FE8A0");
 return 0;
}
