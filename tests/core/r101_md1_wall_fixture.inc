/* Reuse the actual 558 C1 on the R101 collision mesh at its frame-one
 * edge. Only the pose comes from the recording, never the ray result. */
static int check_r101_md1_wall(gh_disc *disc,gh_enemy_actor *enemy,gh_game_title_player *player,
 const gh_effect_create_bindings *effects,gh_enemy_weapon_init *held)
{
 gh_enemy_entry *entry=&enemy->entry;uint8_t *p=entry->object.view.bytes;
 gh_actor_motion *m=&enemy->motion.motion;const gh_actor_motion original=*m;
 gh_game_scene_tables *saved_actors=enemy->b.actors,actors={0};
 const gh_game_mt before=entry->b.init->random;
 uint8_t saved[0x1944];memcpy(saved,p,sizeof(saved));
 size_t size;uint8_t *data=load(disc,"st1/r101.dat",&size);gh_bundle room;
 CHECK(data&&!gh_bundle_open(data,size,&room)&&!gh_scene_actors_0012e670(&actors,&room));
 enemy->b.actors=&actors;
 uint8_t *work=(uint8_t *)entry->b.work;const uint32_t flags=word(work+0x5e4);
 memcpy(work+0x5e4,&(uint32_t){flags&~0x20000000u},4);
 const uint32_t xyz[]={3217209447u,0,3243206822u};
 /* 951->952 displacement is the 0.5 flight delta at scale 1.08. */
 memcpy(p+0x110,(float[3]){1.08f,1.08f,1.08f},12);
 memcpy(entry->object.view.alias_f0,xyz,12);memcpy(p+0x490,xyz,12);
 memcpy(p+0x104,&(uint32_t){3192380288u},4);
 p[0x17ca]--;p[0x17b0]--;p[0x16d1]&=~0x10u;
 const uint8_t *elf=entry->b.boot_elf;size_t n=entry->b.boot_elf_bytes;
 gh_enemy202_move step={.stage=8,.impact_bindings=*effects};
 held->attach_stage=4;
 CHECK(gh_enemy202_move_00208be0(&step,enemy,&player->view,elf,n)&&step.frontier==0x24c0f0&&
    !actors.ray.native_queries&&death_half(p+0x54a)==54);
 held->attach_stage=5;
 const int status=gh_enemy202_move_00208be0(&step,enemy,&player->view,elf,n);
 CHECK(!status&&step.original_returned&&word(p+0x2f4)==0x20401&&
    !memcmp(entry->object.view.alias_f0,(uint32_t[3]){3216330944u,0,3243762303u},12)&&
    death_half(p+0x54a)==44&&actors.ray.native_queries&&!memcmp(&before,&entry->b.init->random,sizeof(before)));
 CHECK(!gh_enemy202_move_00208be0(&step,enemy,&player->view,elf,n)&&death_half(p+0x54a)==44);
 puts("PASS R101 271EB0 real wall, VT+AC once, 54->44, 0401p2 retained 558 C1 and no MT");
 gh_scene_ray_triangle_state_release(&actors);free(data);
 *m=original;memcpy(p,saved,sizeof(saved));enemy->b.actors=saved_actors;memcpy(work+0x5e4,&flags,4);
 return 0;
}
