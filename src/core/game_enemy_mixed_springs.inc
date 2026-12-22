#include "sdk_rotation_trig.h"
#include <fenv.h>
#include <math.h>
/* Actual2DF860:270..274 rotate(.02,.02,-.02) by the actor Y angle
 * before104010. Same singleSDKY147988/order as the established wind body. */
static gh_cloth_status rotate_mixed_spring_bias(uint8_t *p, uint8_t *config,
                                                gh_static_transform_policy policy, uint32_t *frontier)
{
  float yaw;
  memcpy(&yaw, p + 0x104, 4);
  float sine, cosine;
  uint32_t pc = 0;
  fenv_t env;
  if (feholdexcept(&env))
    return GH_CLOTH_NUMERIC;
  gh_cloth_status status = GH_CLOTH_OK;
  if (fesetround(FE_TONEAREST) ||
      gh_sdk_rotation_sincos_reference_0030a5d0(yaw, &sine, &cosine, policy, &pc))
    status = GH_CLOTH_UNSUPPORTED;
  float out[3] = {0};
  if (!status) {
    const float matrix[16] = {cosine, 0, -sine, 0, 0, 1, 0, 0, sine, 0, cosine, 0, 0, 0, 0, 1};
    const float source[4] = {.02f, .02f, -.02f, 1};
    for (unsigned row = 0; row < 3; row++) {
      volatile float n = matrix[row] * source[0];
      volatile float t = matrix[4 + row] * source[1];
      n = n + t;
      t = matrix[8 + row] * source[2];
      n = n + t;
      t = matrix[12 + row] * source[3];
      n = n + t;
      out[row] = n;
      if (!isfinite(out[row]))
        status = GH_CLOTH_NUMERIC;
    }
  }
  if (fesetenv(&env))
    status = GH_CLOTH_NUMERIC;
  if (status) {
    *frontier = pc ? pc : 0x147988;
    return status;
  }
  memcpy(config + 0x60, out, 12);
  return GH_CLOTH_OK;
}
