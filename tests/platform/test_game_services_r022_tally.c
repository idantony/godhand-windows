#include "../../src/platform/game_services.c"
#define C(x) do{if(!(x)){fprintf(stderr,"R022 line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t *load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
typedef struct{unsigned calls,draws,fail_se,fail_draw;uint32_t last;} observer;
static gh_r020_status sound_probe(void*p,uint32_t bank,uint32_t program,uint32_t*frontier)
{observer*o=p;C(!bank&&(program==0x161||program==0x15e));o->calls++;o->last=program;if(o->fail_se){o->fail_se--;*frontier=0x2cb8a0;return GH_R020_UNSUPPORTED;}return GH_R020_OK;}
static gh_r020_status draw_probe(void*p,const gh_id_base*base,const gh_id_draw_job*job,uint32_t*frontier)
{observer*o=p;C(base&&base->initialized&&job->entry==base->entries+job->entry_index&&job->consumer_address>=0x2aaef0&&job->consumer_address<=0x2ab360);if(o->fail_draw){o->fail_draw--;*frontier=job->consumer_address;return GH_R020_UNSUPPORTED;}o->draws++;return GH_R020_OK;}
static void put_half(uint8_t*p,uint16_t n){memcpy(p,&n,2);}
int main(int argc,char**argv)
{
 C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));
 size_t ln,n;uint8_t *language=load(d,"etc/core_usa.bin",&ln),*raw=load(d,"id/local/US/idallclear_US.idd",&n);gh_bundle pack;gh_bundle_entry lang;
 gh_id_state*manager=calloc(1,sizeof(*manager));gh_id_runtime*runtime=NULL;
 C(manager&&!gh_bundle_open(language,ln,&pack)&&!gh_id_find_language_data(&pack,&lang)&&!gh_id_system_init_002acc70(manager,&lang));
 gh_bundle_entry idd={0};idd.bytes=raw;idd.size=n;
 C(!gh_id_set_data_002accf8(manager,0x1a,&idd)&&!gh_id_runtime_create(manager,1,&runtime));
 gh_game_services*s=calloc(1,sizeof(*s));gh_boot_work work={0};gh_game_init_state*init=malloc(sizeof(*init));uint8_t *save=calloc(1,GH_CORE_SAVE_BYTES);C(s&&init&&save);gh_game_init_state_initialize(init);gh_game_mt_seed_0030f2b0(&init->random,123);
 work.room=0x22;uint16_t screen=0;observer observed={0};s->b.work=&work;s->b.init=init;s->b.save=(gh_core_save_view){save,GH_CORE_SAVE_BYTES};s->b.id=manager;s->b.runtime=&runtime;s->b.screen_state_5cae40=&screen;
 s->b.title_callbacks.context=&observed;s->b.title_callbacks.program_se=sound_probe;s->b.title_callbacks.draw_entry=draw_probe;
 int original,freed;gh_id_error made=gh_id_base_initialize_002a9ea0(runtime,&s->results_base,0x1a,0,room_results_random,&init->random,&original);
 fprintf(stderr,"R022 real ID Init%d original%d count%u PC%X\n",made,original,s->results_base.entry_count,s->results_base.first_unported);
 C(!made&&original&&s->results_base.entry_count>=26);
 s->results_base.playing=1;for(unsigned i=0;i<26;i++)C(!gh_id_base_get_work_002aa410(runtime,&s->results_base,i,s->results_entries+i,&original)&&!original);
 for(unsigned i=1;i<=5;i++)s->results_entries[i]->pos_x+=532;
 /* State0 uses stage ticks once even when the first visible submission pauses. */
 s->prepare.global_0061a994=90;w32(save+0xbbc,108000+1800+30);init->world_time=108000+1800+30+90;
 observed.fail_draw=1;uint32_t pc=0;
 C(room_all_clear_move(s,&pc)==GH_SCENE_UNSUPPORTED&&s->results_state==1&&s->all_clear_tail_stage==4&&u32(save+0xbbc)==109920&&s->results_base.frame==1);
 C(!room_all_clear_move(s,&pc)&&s->results_base.frame==1&&u32(save+0xbbc)==109920&&screen==15&&observed.draws);
 /* Natural total-time counting uses real WorldTime, one unit per Move. */
 unsigned ticks=0;while(s->results_state==1&&ticks++<200)C(!room_all_clear_move(s,&pc));
 C(s->results_state==2&&s->results_entries[6]->seed==4&&s->results_entries[7]->seed==1&&s->results_entries[8]->seed==1);
 put_half(save+0xbb8,7);put_half(save+0xbb6,3);
 while(s->results_state==2&&ticks++<240)C(!room_all_clear_move(s,&pc));C(s->results_state==3&&s->results_entries[9]->seed==7);
 while(s->results_state==3&&ticks++<280)C(!room_all_clear_move(s,&pc));C(s->results_state==4&&s->results_entries[10]->seed==3);
 const uint16_t kills[]={6,4,3,0,2};for(unsigned i=0;i<5;i++)put_half(save+0xbac+2*i,kills[i]);
 while(s->results_state==4&&ticks++<400)C(!room_all_clear_move(s,&pc));
 C(s->results_state==5&&s->results_entries[12]->seed==6&&s->results_entries[13]->seed==4&&s->results_entries[14]->seed==3&&s->results_entries[15]->seed==2&&s->results_entries[11]->seed==22);
 /* Gold display never awards money. The heading and two wait phases require Cross. */
 w32(save+0x20,12345);s->results_entries[17]->seed=12345;
 while((s->results_state==5&&s->results_phase!=3)&&ticks++<450)C(!room_all_clear_move(s,&pc));
 C(s->results_state==5&&s->results_phase==3&&u32(save+0x20)==12345);
 observed.fail_se=1;w32((uint8_t*)&work+0x1a0,0x10000000);
 C(room_all_clear_move(s,&pc)==GH_SCENE_UNSUPPORTED&&s->results_phase==3&&pc==0x2cb8a0);
 C(!room_all_clear_move(s,&pc)&&s->results_phase==4&&u32(save+0x20)==12345);
 w32((uint8_t*)&work+0x1a0,0);C(!room_all_clear_move(s,&pc)&&s->results_state==6);
 /* Fast forward is the original Cross branch; a failed sound resumes after
  * the once-only +5 tally prefix and publishes the final cumulative value. */
 s->results_state=2;s->results_phase=2;s->all_clear_tail_stage=0;s->results_entries[9]->seed=0;w32((uint8_t*)&work+0x1a0,0x10000000);observed.fail_se=1;
 C(room_all_clear_move(s,&pc)==GH_SCENE_UNSUPPORTED&&s->results_entries[9]->seed==5&&s->all_clear_tail_stage==1);
 C(!room_all_clear_move(s,&pc)&&s->results_state==3&&!s->results_phase&&s->results_entries[9]->seed==7);
 w32((uint8_t*)&work+0x1a0,0);
 /* Natural zero-kill denominator has the original fptoui(NaN)==0 result. */
 memset(save+0xbac,0,10);C(room_all_clear_average(s)==0);put_half(save+0xbac,65535);put_half(save+0xbae,1);C(room_all_clear_average(s)==65535);
 C(!gh_id_base_release_002aa078(runtime,&s->results_base,&original,&freed)&&freed&&!gh_id_runtime_destroy(runtime));
 free(save);free(init);free(s);free(manager);free(raw);free(language);gh_disc_close(d);
 puts("PASS actual R02226-ID tally/time/continue/NPC/kills/average/Gold/ID Move/visible submission observer and sound/draw retry; reached parent-owned Get");return 0;
}
