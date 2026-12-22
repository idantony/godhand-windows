#include "registered_fragment_break_fixture.inc"
int main(int argc, char **argv)
{
  /* Original R803 OMS0: OM81, nine parts and the disabled attack sphere.
   * Share the R703 chair's real-resource break/retirement retry fixture. */
  const gh_fragment_break_fixture_config cfg = {"st8/r803.dat", "om/om81.dat", 0x803, 0x381, 0, 9,
                                                0x1b2478,       0x1b22a8,      1};
  return gh_run_fragment_break_fixture(argc, argv, &cfg);
}
