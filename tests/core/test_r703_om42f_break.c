#include "registered_fragment_break_fixture.inc"
int main(int argc, char **argv)
{
  /* R703 OMS8 is authored chair, native OL2F/OM42F, eight parts. */
  const gh_fragment_break_fixture_config cfg = {"st7/r703.dat", "ol/ol2f.dat", 0x703, 0x42f, 8, 8,
                                                0x182818,       0x182668,      1};
  return gh_run_fragment_break_fixture(argc, argv, &cfg);
}
