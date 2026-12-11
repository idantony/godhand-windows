/* R102 t9711: SEQ50, buffered Triangle3, expired first-link5E0, no stick.
 * Exercise the actual registered enemy scan and continuation, no route edits. */
typedef struct {uint32_t handle;gh_title_player_view view;} r102_close_resolver;
static gh_player_target_status r102_close_resolve(void *context,uint32_t handle,gh_title_player_view *view,uint32_t *pc)
{
 r102_close_resolver *resolver=context;
 if(handle!=resolver->handle){*pc=0x291510;return GH_PLAYER_TARGET_UNSUPPORTED;}
 *view=resolver->view;return GH_PLAYER_TARGET_OK;
}
static void r102_square_triangle_target_fixture(const gh_player_square_frame_bindings *original)
{
 const gh_player_frame_bindings *old=original->frame;
 uint8_t saved[GH_TITLE_PLAYER_BYTES];memcpy(saved,old->player->view.bytes,sizeof(saved));
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);
 for(unsigned i=0;i<64;i++)memcpy(init->enemies+i*20+12,&(uint32_t){UINT32_MAX},4);
 gh_boot_work work=*old->work;work.room=0x102;
 gh_player_frame_bindings frame=*old;frame.work=&work;frame.init=init;
 gh_player_target_bindings targets=*original->target_bindings;
 gh_player_target target={0};
 gh_game_action_buttons buttons={0};gh_game_action_buttons_reset_001f72c0(&buttons);
 gh_player_square_frame_bindings bindings=*original;
 bindings.frame=&frame;bindings.target_bindings=&targets;bindings.target_640=&target;bindings.action_buttons=&buttons;
 gh_game_title_player enemy={0};uint8_t raw_enemy[GH_EM202_BYTES]={0};uint32_t handle,pc;
 C(!gh_enemy202_construct_00201fa0(raw_enemy,sizeof(raw_enemy),&enemy.view));
 memcpy(raw_enemy+0x2fe,&(uint16_t){0x202},2);memcpy(raw_enemy+0x564,&(uint32_t){0x200},4);
 memcpy(raw_enemy+0x54a,&(uint16_t){74},2);memcpy(raw_enemy+0x3ac,&(uint16_t){8},2);
 C(!gh_room_object_register(targets.pools,&enemy,init,GH_ROOM_OBJECT_ENEMY,9,&handle));
 C(!gh_enemy_manager_insert_00290048(init,2,&enemy,0x202,&pc));
 r102_close_resolver resolver={handle,enemy.view};targets.context=&resolver;targets.resolve=r102_close_resolve;
 const gh_game_mt before_random=init->random;
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 for(unsigned rounding=0;rounding<4;rounding++)for(unsigned variant=0;variant<6;variant++){
  static const int16_t rooms[]={0x100,0x102,0x104,0x105};work.room=rooms[rounding];
  uint8_t *p=frame.player->view.bytes;memcpy(p,saved,sizeof(saved));
  memcpy(p+0x2f4,&(uint32_t){0x00010b00},4);memcpy(p+0x3ac,&(uint16_t){0x50},2);
  memcpy(p+0x5e0,&(uint32_t){0x00010000},4);memset(p+0x640,0,4);p[0x648]=0;
  memset(p+0x61e,0,10);p[0x622]=3;p[0x61f]=variant==1;
  memset(p+0x608,0,8);memcpy(p+0x15f4,&(uint32_t){0x420},4);memset(p+0x698,0,12);
  memcpy(p+0x104,&(float){0},4);memcpy(frame.player->view.alias_f0,&(float[3]){1000000,0,1000000},12);
  memcpy(enemy.view.alias_f0,&(float[3]){1000000,0,1000001},12);
  target=(gh_player_target){0};
  gh_player_square_frame call={.stage=15};
  if(variant==2){p[0x624]=3;}
  if(variant==3){bindings.target_bindings=NULL;}
  if(variant==4){enemy.view.original_vtable214=0xffffffffu;}
  if(variant==5){memcpy(p+0x3ac,&(uint16_t){0},2);p[0x61f]=0;}
  fenv_t env;C(!fegetenv(&env)&&!fesetround(modes[rounding]));
  const int exceptions=fetestexcept(FE_ALL_EXCEPT);
  const gh_player_frame_status status=gh_game_player_square_frame_0010d3a8(&call,&bindings);
  C(fegetround()==modes[rounding]&&fetestexcept(FE_ALL_EXCEPT)==exceptions&&
    !memcmp(&before_random,&init->random,sizeof(before_random)));
  C(!fesetenv(&env));
  if(variant<2){
   if(status||!target.handle)fprintf(stderr,"R102 close room%X variant%u status%d pc%08X stage%u input%d target%u state%08X\n",work.room,variant,status,call.frontier,call.stage,call.input_result,target.handle,word(p+0x2f4));
   C(!status&&call.stage==17&&call.input_result&&target.handle==handle&&word(p+0x640)==handle);
   C(p[0x2f5]==(variant?14:0x0b));
  }else if(variant==5){C(!status&&call.stage==17&&!call.input_result&&!target.handle&&p[0x622]==3);}
  else{
   C(status==GH_PLAYER_FRAME_UNSUPPORTED&&call.stage==15&&!target.handle);
   C(call.frontier==(variant==2?0x123ba8:variant==3?0x129cc8:0x29117c));
  }
  bindings.target_bindings=&targets;enemy.view.original_vtable214=0x4479c8;
 }
 C(!gh_room_object_unregister(targets.pools,handle,init));
 memcpy(old->player->view.bytes,saved,sizeof(saved));free(init);
 puts("PASS R102 expired first-link Triangle: registered close scan/ordinary combo and directional close action, SEQ gate, unsupported buffer/target/virtual,4FEnv and unchanged MT");
}
