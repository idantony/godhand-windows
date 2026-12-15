/* Shared by the registered EM04 twins, MD2 clips and EM02 recoil. Keep the actual
 * registry, DVD jobs and bank resolver alive until all PCM is released. */
typedef struct {
 gh_audio_registry *registry;gh_audio_output *output;
 gh_se_mix mix;gh_sound_control control;gh_se_voice_engine *voices;
 gh_heap *heap;gh_dvd_jobs jobs;gh_enemy_se_banks *banks;
} r103_md2_voice_rig;

static int r103_md2_voice_open(r103_md2_voice_rig *rig,gh_disc *disc,const gh_actor_model *model)
{
 int32_t native;gh_dvd_jobs_init(&rig->jobs,disc);
 CHECK(!gh_audio_registry_create(&rig->registry)&&!gh_audio_startup_load(rig->registry,disc)&&
  !gh_sound_control_from_startup(&rig->control,disc,rig->registry)&&!gh_heap_create(8*1024*1024,&rig->heap)&&
  !gh_audio_output_create(&rig->output,&native)&&!gh_audio_output_set_gain(rig->output,0)&&
  !gh_se_mix_boot_defaults_002c9e78(&rig->mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
  !gh_se_voice_create(rig->registry,rig->output,&rig->mix,&rig->voices)&&
  !gh_se_voice_bind_pitch_reference(rig->voices,disc));
 const gh_enemy_se_bindings binding={.control=&rig->control,.registry=rig->registry,.disc=disc,
  .dvd=&rig->jobs,.default_heap=rig->heap,.room_heap=rig->heap,.voices=rig->voices};
 CHECK(!gh_enemy_se_banks_from_startup(&binding,&rig->banks));
 gh_boot_work loading=*model->work;memset((uint8_t *)&loading+0x5e4,0,4);
 const int twin=word(model->root.bytes+0x564)==0x215;
 const int dependencies[]={twin?0x214:0x200,0x203,0x20a};int32_t bank=-1;
 for(unsigned i=0;i<(twin?1u:3u);i++){
  int ready=0;
  CHECK(!gh_enemy_se_request_002cb278(rig->banks,&loading,dependencies[i],&bank)&&bank>0);
  for(unsigned n=0;n<32&&!ready;n++)CHECK(!gh_dvd_pump(&rig->jobs)&&
   !gh_enemy_se_banks_update_002cf440(rig->banks)&&!gh_enemy_se_ready_002cb778(rig->banks,bank,&ready));
  CHECK(ready);
 }
 CHECK(bank==(twin?1:8));return 0;
}

static int r103_md2_voice_close(r103_md2_voice_rig *rig)
{
 CHECK(!gh_enemy_se_banks_destroy(rig->banks)&&!gh_heap_used(rig->heap)&&!gh_heap_destroy(rig->heap));
 gh_se_voice_destroy(rig->voices);gh_audio_output_destroy(rig->output);gh_audio_registry_destroy(rig->registry);
 return 0;
}
