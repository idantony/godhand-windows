/* Authored boundary fixture: genuine R104203/250 EntryEm, original wall mesh,
 * original A08 C1 and native2508D8. No recorded RAM or synthetic ray result. */
#include "game_actor_motion_r104_wall.h"
#include "game_camera.h"
#include "game_hitarea_internal.h"
#include "menu_state.h"
#include "id_base.h"
#include "game_cockpit.h"
#include "game_math_globals.h"
#include "game_camera_envelope.h"
#include <math.h>

typedef struct {gh_actor_model *model;unsigned impact,landing;} r104_wall_cues;
static gh_actor_motion_status r104_wall_sound(void *context,const gh_motion_sound_request *q,
 uint32_t *handle,uint32_t *frontier)
{
 r104_wall_cues *v=context;
 C(q->model==v->model&&q->actor==&v->model->root&&!q->bank&&
   q->sequence_owner==v->model->motion_owner&&gh_actor_motion_bound_r104_wall(q->sequence_owner));
 C(q->program==7||q->program==0xb4);
 if(q->program==7)v->impact++;else v->landing++;
 *handle=0;*frontier=0;return GH_ACTOR_MOTION_OK;
}
static unsigned r104_wall_short(const uint8_t *p)
{return p[0]|(unsigned)p[1]<<8;}
static void r104_wall_spring_mt(gh_game_mt *mt,const uint8_t *p)
{
 uint32_t ignored;const uint32_t flags=rd(p+0x183c);
 if(rd(p+0x17e0)&&!(flags&0x40u))C(!gh_game_mt_next_0030f348(mt,&ignored));
 if(rd(p+0x17e0)&&(flags&0x400u))C(!gh_game_mt_next_0030f348(mt,&ignored));
}
static void r104_wall_put_half(uint8_t *p,unsigned v)
{p[0]=(uint8_t)v;p[1]=(uint8_t)(v>>8);}

#include "r104_square_dead_fixture.inc"
#include "r104_short_square_fixture.inc"
static void check_r104_wall(gh_disc *disc,gh_enemy_actor *old,const gh_title_player_view *player,
 const gh_actor_motion_bindings *unused,bridge *previous,const gh_bundle *room,
 const uint8_t *elf,size_t en)
{
 (void)unused;
 gh_enemy_entry_bindings eb=old->entry.b;
 C(!gh_enemy_entry_abort_prefix(&old->entry));memset(old,0,sizeof(*old));
 gh_game_init_state *init=eb.init;gh_boot_work *work=eb.work;
 uint32_t pc=0;C(!gh_hitarea_objects_construct_001fde00(init,&pc));
 C(!gh_core_save_system_init(eb.save));
 gh_game_math_globals math={0};C(!gh_game_math_globals_from_elf(&math,elf,en)&&
   !gh_game_math_static_initialize_003079c8(&math,work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,eb.room_heap)&&
   !gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_scene_tables actors={0};C(!gh_scene_actors_0012e670(&actors,room));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 gh_motion_ik_globals ik={0};gh_enemy_node_names names={0};
 C(!gh_motion_ik_globals_from_elf(&ik,elf,en)&&!gh_enemy_node_names_from_elf(&names,elf,en));
 size_t cn;uint8_t *core=load(disc,"etc/core_usa.bin",&cn);gh_bundle cb;gh_bundle_entry idd;
 C(!gh_bundle_open(core,cn,&cb)&&!gh_id_find_language_data(&cb,&idd));
 gh_id_state *ids=calloc(1,sizeof(*ids));gh_id_runtime *runtime;gh_game_cockpit *cockpit;
 C(ids&&!gh_id_system_init_002acc70(ids,&idd)&&!gh_id_runtime_create(ids,1,&runtime)&&
   !gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST)&&
   !gh_game_cockpit_create(runtime,ids,&init->random,&cockpit)&&
   !gh_game_cockpit_initialize_00140c88(cockpit,eb.save));
 bridge release={.effects=previous->effects};
 eb.boot_elf=elf;eb.boot_elf_bytes=en;
 gh_camera_envelope envelope={0};C(!gh_game_camera_envelope_from_elf(&envelope,elf,en,&pc));
 gh_effect_create_bindings fx={.storage=release.effects,.work=work,.random=&init->random,.atan_coeff=envelope.atan_coeff};
 fx.storage.actor_match=gh_effect_create_actor_match;fx.storage.context=fx.storage.effects;
 float rate=1;
 gh_enemy_actor_bindings b={.entry=eb,.cockpit=cockpit,.ik=&ik,.actors=&actors,
   .canonical_rate=&rate,.atan_coeff=envelope.atan_coeff,.spawn_effect=&fx,.effect=release_effect,.effect_context=&release,.solids=&solids,
   .default_heap=eb.room_heap,.node_names=&names,.shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE},
   .numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE};
 const gh_enemy_request request={.object_kind=0x203,.dependency_kind=0x250,.flags=0x80000};
 gh_game_title_player *published=NULL;
 C(!gh_enemy_actor_enter_002905d0(old,&b,&request,0,0,&published)&&
   published==&old->entry.object&&old->final.complete&&old->entry.published);
 gh_enemy_actor *enemy=old;gh_enemy_entry *e=&enemy->entry;
 gh_actor_model *model=&e->initialize.model.model;gh_actor_motion *m=&enemy->motion.motion;
 uint8_t *p=e->object.view.bytes;const uint8_t *data=e->resource.bytes;
 C(model->part_count==42&&gh_enemy_entry_model_has_registered_resource(model)&&
   rd(data+0xa08)==0x172380&&rd(data+0xa0c)==0x173100);
 gh_game_pl_camera camera={0};gh_game_camera *saved_camera=init->active_camera;
 const gh_game_camera saved_identity=init->camera;
 C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 memcpy(camera.fields+0x210,(float[]){0,5,5,1},16);memcpy(camera.fields+0x200,(float[]){0,1,0,1},16);
 gh_object_opacity_environment opacity={init,&camera,player,1};
 fx.model=model;
 wr((uint8_t *)work+0x5e4,0);wr((uint8_t *)work+0x55c,0x3f800000);
 const size_t bytes=e->object.view.size;uint8_t *saved=malloc(bytes);C(saved);memcpy(saved,p,bytes);
 gh_actor_motion original=*m;
 /* The actual qa6690 ray: attributes10, not the bit2 rebound arm. */
 gh_scene_ray_report report={0};int hit=0;
 gh_scene_ray_request ray={.mask=1,.flags=0x124,.segmented=1,.report_limit=1,.native_reports=&report,
   .from={-12.614265f,.8f,-2.521889f,1},.to={-13.702090f,.8f,-3.511958f,1}};
 C(!gh_scene_ray_query_00131e10(&actors,&ray,&hit,&pc)&&hit&&report.attributes&&
   report.attribute_bytes>=8&&rd(report.attributes+4)==0x10);
 /* Solve the original271EB0 side-offset construction for an unscaled
  * component pose on this same triangle. The query itself stays native. */
 const double dx=ray.to[0]-ray.from[0],dz=ray.to[2]-ray.from[2],q=dx*dx+dz*dz;
 const double a=sqrt(q-.09),ux=(a*dx-.3*dz)/q,uz=(.3*dx+a*dz)/q,d=a-.7;
 const float prior[3]={ray.from[0],0,ray.from[2]};
 const float now[3]={(float)(prior[0]+d*ux),0,(float)(prior[2]+d*uz)};
 gh_cloth_templates tables={0};gh_cloth_runtime_globals globals={0};gh_player_shared_vector pivot={0};
 C(enemy->tail.springs_ready&&enemy->tail.spring_records.pointer&&
   !gh_cloth_templates_from_elf(&tables,elf,en)&&!gh_cloth_templates_initialize_00100fb8(&tables,1,0xffff)&&
   !gh_cloth_runtime_from_elf(&globals,elf,en)&&!gh_cloth_runtime_initialize_00107de0(&globals,1,0xffff)&&
   !gh_player_shared_vector_from_elf(&pivot,elf,en));
 const gh_cloth_step_bindings cloth={.templates=&tables,.globals=&globals,.random=&init->random,
   .actors=&actors,.matrix_policy=GH_STATIC_BINARY32_REFERENCE,.random_policy=GH_FRAME_CHOP_REFERENCE};
 /* Both the original wave and critical Give19 can drive 2721C4.
  * The wall costs 10 independently of the retained 80 or 20. */
 const struct {
   unsigned saved, face, mirror, close, power;
 } cases[] = {{60, 0, 0, 0, 80}, {1144, 0, 0, 0, 80}, {60, 1, 1, 0, 80},  {1144, 1, 1, 0, 80},
              {85, 0, 0, 0, 80}, {1144, 0, 0, 1, 80}, {880, 0, 0, 0, 20}, {880, 1, 1, 0, 20}};
 for(unsigned trial=0;trial<sizeof(cases)/sizeof(*cases);trial++){
  memcpy(p,saved,bytes);*m=original;model->motion_owner=m;
  const unsigned power=cases[trial].power, prior_hp=cases[trial].saved;
  const unsigned hp=prior_hp>power?prior_hp-power:0,expected=hp>10?hp-10:0;
  r104_wall_put_half(p+0x548,1200);r104_wall_put_half(p+0x54a,hp);
  wr(p+0x17ac,prior_hp);wr(p+0x17b4,power);wr(p+0x2f4,0x301);p[0x17c3]=(uint8_t)cases[trial].mirror;
  wr(p+0x16d0,0x24201002);wr(p+0x16d4,0x08001000);wr(p+0x1644,0x80000);
  wr(p+0x5a8,0x3f800000);wr(p+0x17cc,0);wr(p+0x1734,0);wr(p+0x618,cases[trial].close?0x3f800000:0x42440000);
  memcpy(p+0x110,(float[]){1,1,1},12);memcpy(e->object.view.alias_f0,now,12);memcpy(p+0x490,prior,12);
  const float yaw=(float)atan2(ux,uz)+(cases[trial].face?0.f:3.1415927f);memcpy(p+0x104,&yaw,4);
  gh_actor_motion_bindings mb=original.b;mb.sound=NULL;mb.sound_context=NULL;
  mb.effect=release_effect;mb.context=&release;
  gh_actor_motion_call flight={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&flight,m,&mb,rd(data+0xa08),rd(data+0xa0c),0,2,2*p[0x17c3],1)&&
    !gh_actor_motion_call_step_002a8578(&flight)&&flight.complete);
  p[0x2f6]=1;wr(p+0x430,1093203393);wr(p+0x41c,1091945102);
  C(gh_actor_motion_r104_wave_wall_contact(m));
  gh_game_mt_seed_0030f2b0(&init->random,123);const gh_game_mt mt=init->random;
  const uint32_t retained_a4=rd(p+0x17a4),retained_a8=rd(p+0x17a8);
  for(unsigned bad=0;bad<5;bad++){
   gh_enemy202_move denied={.stage=8,.pending_ai_pc=0x24f638,.state1_phase=21,.impact_bindings=fx};
   C(!gh_enemy202_move_bind_opacity(&denied,&opacity));
   if(bad==0)++e->resource.source.generation;
   if(bad==1)m->original_call.release_previous=0;
   if(bad==2)m->sequence_offset^=1;
   if(bad==3)wr(p+0x17b4,79);
   if(bad==4)wr(p+0x17ac,1201);
   for(unsigned retry=0;retry<2;retry++)C(gh_enemy202_move_00208be0(&denied,enemy,player,elf,en)&&
     r104_wall_short(p+0x54a)==hp&&rd(p+0x2f4)==0x10301&&!memcmp(&mt,&init->random,sizeof(mt)));
   if(bad==0)--e->resource.source.generation;
   if(bad==1)m->original_call.release_previous=1;
   if(bad==2)m->sequence_offset^=1;
   if(bad==3)wr(p+0x17b4,power);
   if(bad==4)wr(p+0x17ac,prior_hp);
  }
  gh_enemy202_move collision={.stage=8,.pending_ai_pc=0x24f638,.state1_phase=21,.impact_bindings=fx};
  C(!gh_enemy202_move_bind_opacity(&collision,&opacity)&&!gh_enemy204_move_bind_springs(&collision,&cloth,&pivot));
  gh_game_mt expected_mt=mt;r104_wall_spring_mt(&expected_mt,p);
  gh_actor_motion_status wall_rc=gh_enemy202_move_00208be0(&collision,enemy,player,elf,en);
  C(!wall_rc&&collision.original_returned&&
    rd(p+0x2f4)==(0x20401u|(cases[trial].face<<24))&&r104_wall_short(p+0x54a)==expected&&
    rd(p+0x17ac)==prior_hp&&rd(p+0x17b4)==power&&rd(p+0x17a4)==retained_a4&&rd(p+0x17a8)==retained_a8&&
    !memcmp(&expected_mt,&init->random,sizeof(expected_mt))&&gh_actor_motion_bound_r104_wall(m));
  C(!gh_enemy202_move_00208be0(&collision,enemy,player,elf,en)&&r104_wall_short(p+0x54a)==expected);
  r104_wall_cues cues={.model=model};m->b.sound=r104_wall_sound;m->b.sound_context=&cues;
  unsigned frames=0,packets=0;gh_game_mt final_mt=expected_mt;
  while(r104_wall_short(p+0x2f4)==0x401&&frames++<100){
   const unsigned phase=p[0x2f6];memcpy(p+0x490,e->object.view.alias_f0,12);p[0x16d1]&=~0x10u;
   if(phase==5&&cases[trial].close&&expected&&r104_wall_short(p+0x56e)){
    float sample;memcpy(&sample,p+0x430,4);
    if(sample>=(p[0x2f7]?28.f:8.f)){uint32_t draw;C(!gh_game_mt_next_0030f348(&final_mt,&draw));
     C(draw&3u);}
   }
   r104_wall_spring_mt(&final_mt,p);
   gh_enemy202_move move={.stage=8,.impact_bindings=fx};C(!gh_enemy202_move_bind_opacity(&move,&opacity)&&!gh_enemy204_move_bind_springs(&move,&cloth,&pivot));
   if(phase==2||phase==4){
    const size_t row=(p[0x2f7]?0xa50u:0xa30u)+(phase==4?8u:0u);
    C(gh_actor_motion_parameters_supported(&m->b,rd(data+row),rd(data+row+4),0,3,2*p[0x17c3]));
    C(!gh_actor_motion_parameters_supported(&m->b,rd(data+0x578),rd(data+0x57c),0,3,2*p[0x17c3])&&
      !gh_actor_motion_parameters_supported(&m->b,rd(data+row),rd(data+row+4),1,3,2*p[0x17c3])&&
      !gh_actor_motion_parameters_supported(&m->b,rd(data+row),rd(data+row+4),0,2,2*p[0x17c3]));
    /* Real306200 suspension retains row and release parameters. */
    p[0x570]=p[0x571]=0;wr(p+0x574,2);release.block0=1;
   }
   gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,player,elf,en);
   if((phase==2||phase==4)&&status&&move.frontier==0x306200){
    const uint32_t sample=rd(p+0x430);move.substate67_motion.release_previous=0;
    C(gh_enemy202_move_00208be0(&move,enemy,player,elf,en)&&(move.frontier==0x2508d8||move.frontier==0x24c0f0)&&rd(p+0x430)==sample);
    move.substate67_motion.release_previous=1;
    status=gh_enemy202_move_00208be0(&move,enemy,player,elf,en);
   }
   if(status)fprintf(stderr,"R104 wall trial%u frame%u state%X phase%u pc%X stage%u\n",trial,frames,rd(p+0x2f4),move.state1_phase,move.frontier,move.substate67_stage);
   C(!status&&move.original_returned&&r104_wall_short(p+0x54a)==expected&&
     rd(p+0x17ac)==prior_hp&&rd(p+0x17b4)==power&&
     !memcmp(&final_mt,&init->random,sizeof(final_mt)));
   if(move.death_effect_cursor){C(move.death_effect_cursor==1&&move.death_effect_create.complete&&
      move.death_effect_create.configuration_death_part_zero==3);packets++;}
   if(phase==2&&!p[0x17c3]){
    /* 251614's bit8 is accepted only with this exact registered C1.
     * Each failed fresh sample must precede all actor and MT writes. */
    uint8_t *unchanged=malloc(bytes);C(unchanged);memcpy(unchanged,p,bytes);
    for(unsigned bad=0;bad<4;bad++){
     if(bad==0)m->original_call.release_previous=0;
     if(bad==1)++m->original_call.blend_frames;
     if(bad==2)wr(p+0x17b4,79);
     if(bad==3)++e->resource.source.generation;
     for(unsigned retry=0;retry<2;retry++){
      int ended=99;uint32_t rejected_pc=0;uint8_t rejected[0x1980];memcpy(rejected,p,bytes);
      C(gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&rejected_pc)&&
        rejected_pc==0x157c18&&!ended&&!memcmp(rejected,p,bytes)&&
        !memcmp(&final_mt,&init->random,sizeof(final_mt)));
     }
     if(bad==0)m->original_call.release_previous=1;
     if(bad==1)--m->original_call.blend_frames;
     if(bad==2)wr(p+0x17b4,power);
     if(bad==3)--e->resource.source.generation;
     C(!memcmp(unchanged,p,bytes));
    }
    free(unchanged);
   }
   C(!gh_enemy202_move_00208be0(&move,enemy,player,elf,en)&&r104_wall_short(p+0x54a)==expected);
  }
  C(frames<100&&cues.impact==1&&cues.landing==1&&packets==2&&
    rd(p+0x2f4)==(expected?(cases[trial].close?0x1401u:0xd01u):0x0102u)&&
    !memcmp(&final_mt,&init->random,sizeof(final_mt)));
 }
 check_r104_square_dead(enemy,player,elf,en);
 check_r104_short_square(enemy,player);
 check_r104_live_square_table(enemy,player);
 /* Full native actor: a real23A950 sample must choose, finish its common
  * tail, and let the original mode table run the resulting next action.
  * Escape is a finite chooser input, not a forced next action or PC. */
 {
   uint8_t *restore = malloc(bytes);
   C(restore);
   memcpy(restore, p, bytes);
   const gh_actor_motion restore_motion = *m;
   const gh_game_mt restore_mt = init->random;
   const bridge restore_release = release;
   memcpy(p, saved, bytes);
   *m = original;
   model->motion_owner = m;
   wr(p + 0x2f4, 0x01006600);
   p[0x17c3] = 0;
   wr(p + 0x6ec, 0);
   wr(p + 0x16d0, 0x24200002);
   wr(p + 0x16d4, 0x08001000);
   wr(p + 0x1704, 0);
   wr(p + 0x738, 0);
   wr(p + 0x16c0, 0x3f800000);
   wr(p + 0x1734, 0);
   wr(p + 0x5a8, 0x3f800000);
   em03_66_sound_probe through_sound = {.model = model};
   gh_actor_motion_bindings through_bind = original.b;
   through_bind.effect = release_effect;
   through_bind.context = &release;
   through_bind.sound = em03_66_sound;
   through_bind.sound_context = &through_sound;
   gh_actor_motion_call opening = {0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&opening, m, &through_bind, rd(data + 0xc20),
                                                    rd(data + 0xc24), 0, 3, 0, 1) &&
     !gh_actor_motion_call_step_002a8578(&opening) && opening.complete);
   p[0x2f6] = 1;
   int ended = 0;
   for (unsigned frame = 0; frame < 160 && !ended; ++frame) {
     uint32_t sample_pc = 0;
     C(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &sample_pc));
   }
   C(ended && gh_actor_motion_ended_sample(m));
   /* The selector consumes no MT here. The ordinary pose tail advances
   * the cloth spring exactly once according to its live flags. */
   gh_game_mt choice_mt = init->random;
   r104_wall_spring_mt(&choice_mt, p);
   const unsigned sounds = through_sound.calls;
   const uint32_t endpoint = rd(p + 0x430);
   gh_enemy202_move through = {.stage = 10,
                               .pending_ai_pc = 0x23a950,
                               .substate67_stage = 203,
                               .impact_bindings = fx,
                               .reaction_resource_offset = 0xc20,
                               .substate67_phase = 4};
   C(!gh_enemy202_move_bind_opacity(&through, &opacity) &&
     !gh_enemy204_move_bind_springs(&through, &cloth, &pivot));
   gh_actor_motion_status through_rc = gh_enemy202_move_00208be0(&through, enemy, player, elf, en);
   if (through_rc || !through.original_returned)
     fprintf(stderr, "R10466_THROUGH choose rc%u pc%X stage%u state%X body%u endpoint%X/%X\n", through_rc,
             through.frontier, through.substate67_stage, rd(p + 0x2f4), enemy->hitareas.created[0],
             rd(p + 0x430), endpoint);
   C(!through_rc && through.original_returned && rd(p + 0x2f4) == 0x1300 && rd(p + 0x430) == endpoint &&
     through_sound.calls == sounds && !memcmp(&choice_mt, &init->random, sizeof(choice_mt)));
   /*20FA64 reads3BF1C8 from the ELF using the action actually chosen.
   * This starts at the mode-dispatch seam, not a fabricated218C48 PC. */
   gh_enemy202_move next = {.stage = 10, .pending_ai_pc = 0x20fa64, .impact_bindings = fx};
   C(!gh_enemy202_move_bind_opacity(&next, &opacity) &&
     !gh_enemy204_move_bind_springs(&next, &cloth, &pivot));
   gh_actor_motion_status next_rc = gh_enemy202_move_00208be0(&next, enemy, player, elf, en);
   if (next_rc || !next.original_returned)
     fprintf(stderr, "R10466_THROUGH next rc%u pc%X ai%X stage%u state%X mode%u dep%X mot%zX seq%zX\n",
             next_rc, next.frontier, next.pending_ai_pc, next.substate67_stage, rd(p + 0x2f4),
             rd(p + 0x16c4), rd(p + 0x564), m->motion.offset, m->sequence_offset);
   C(!next_rc && next.original_returned && m->motion.offset == rd(data + 0x1908) &&
     m->sequence_offset == rd(data + 0x190c) && m->original_call.complete &&
     m->original_call.release_previous && m->original_call.motion_offset == m->motion.offset &&
     m->original_call.candidate_offset == m->sequence_offset && !m->original_call.start_frame_bits &&
     m->original_call.blend_frames == 10 && !m->original_call.flags);
   /* A later Move has no temporary binding. An unrelated sequence or
   * release flag cannot stand in for the walk just issued by 2193B0. */
   const gh_actor_motion_invocation walking = m->original_call;
   const gh_game_mt after_walk = init->random;
   const uint32_t state_after = rd(p + 0x2f4), mode_after = rd(p + 0x16c4);
   for (unsigned bad = 0; bad < 2; ++bad) {
     wr(p + 0x2f4, 0x11300);
     wr(p + 0x16c4, 0);
     if (bad)
       m->original_call.release_previous = 0;
     else
       m->original_call.candidate_offset++;
     gh_enemy202_move stale = {.stage = 10, .pending_ai_pc = 0x218c48, .impact_bindings = fx};
     C(gh_enemy202_move_00208be0(&stale, enemy, player, elf, en) && stale.frontier == 0x218c48 &&
       !stale.substate67_motion.active && !memcmp(&after_walk, &init->random, sizeof(after_walk)));
     m->original_call = walking;
   }
   wr(p + 0x2f4, state_after);
   wr(p + 0x16c4, mode_after);
   memcpy(p, restore, bytes);
   *m = restore_motion;
   model->motion_owner = m;
   init->random = restore_mt;
   release = restore_release;
   free(restore);
 }
 free(saved);init->camera=saved_identity;init->active_camera=saved_camera;
 gh_actor_motion_call retire={0};
 C(!gh_actor_motion_call_open_release_002a84a8(&retire,m,release_effect,&release)&&
   !gh_actor_motion_call_release_step_002a84a8(&retire));
 /* Host fixture teardown cancels pending ESTs before real owner retirement. */
 gh_effect_create_forget_on_owner_destroy(fx.storage.effects);
 C(!gh_enemy_actor_shutdown_native(enemy)&&!model->enemy_entry);
 C(!gh_collision_pairs_release(&pairs));gh_scene_ray_triangle_state_release(&actors);
 free(init->hitarea_native);init->hitarea_native=NULL;
 C(!gh_game_cockpit_destroy(cockpit)&&!gh_id_runtime_destroy(runtime));free(ids);free(core);
 puts("PASS real R104 A08 wall: 60->0 and1144->1064 then1054, ten-pointVT+AC once; A30/A50+A38/A58 C1/releases/58:1+2/CORE7+B4, zeroHP death and close flip, wrong-resource/ledger/args/retry refusals");
}
