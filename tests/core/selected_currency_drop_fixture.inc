/* Same genuine registered ordinary factory/resource; no OM success spy. */
static int check_selected_currency_drop(gh_enemy_actor *enemy)
{
 gh_enemy_entry *e=&enemy->entry;uint8_t *p=e->object.view.bytes;
 uint8_t *saved=malloc(e->object.view.size);CHECK(saved);memcpy(saved,p,e->object.view.size);
 const gh_object_view resource=e->resource;gh_actor_model *m=&e->initialize.model.model;
 const gh_model_view script=m->script;const gh_game_mt mt=e->b.init->random;
 const int16_t room=e->b.work->room;
 for(unsigned area=0;area<2;++area)for(unsigned bad=0;bad<13;++bad){
  memcpy(p,saved,e->object.view.size);e->resource=resource;m->script=script;m->native_identity=m;e->published=1;
  e->b.work->room=area?0x100:0x102;
  memcpy(p+0x2f4,&(uint32_t){0x0202},4);memset(p+0x54a,0,2);
  memcpy(p+0x16d4,&(uint32_t){2},4);memcpy(p+0x560,&(uint32_t){0xffff},4);
  gh_enemy202_move call={.enemy=enemy,.runtime={.entry=e},.stage=8,.dispatch_pc=0x25e600,
    .pending_ai_pc=0x25f1f0,.death_fade_phase=7,.death_item=0x3c4};
  uint16_t kind=0x3c4;
  if(bad==1)call.enemy=NULL;if(bad==2)call.runtime.entry=NULL;
  if(bad==3)call.pending_ai_pc=0x25fe30;if(bad==4)call.death_fade_phase=13;
  if(bad==5)kind=0x3c1;if(bad==6)call.death_drop.selected_kind=0x3c1;
  if(bad==7)p[0x54a]=1;if(bad==8)p[0x2f5]=1;
  if(bad==9)e->resource.source.generation++;if(bad==10)m->script.bytes++;
  if(bad==11)m->native_identity=NULL;if(bad==12)e->published=0;
  CHECK(gh_enemy202_move_has_selected_currency_drop(&call,enemy,kind)==!bad);
  CHECK(!memcmp(&mt,&e->b.init->random,sizeof(mt)));
 }
 memcpy(p,saved,e->object.view.size);e->resource=resource;m->script=script;m->native_identity=m;e->published=1;e->b.work->room=room;free(saved);
 return 0;
}
