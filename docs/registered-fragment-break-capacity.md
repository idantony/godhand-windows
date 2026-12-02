# Parameterized registered fragment break

R101's actual tick2361 source is registered placed OM303, OMS row1, original OM03 resource, ten records at actor+620. It is not OM338. The original ELF (SHA256 3192ce89412d028a428970d3fcf58a56514878810e7e0608f2684966b10a3b95) was checked against full private instruction reports for 1C3540, 1C3090 and 1C2DA0; function-context verified every reported instruction byte.

1C3540 and 1C2DA0 bound their loops by signed actor60C and unsigned resource part-count2B4. Record stride is60 hex: position00, Euler10, velocity20, spin30, scale40, matrix50, active54, gravity58. 1C3090's default branch draws signed-X, unit-Y, signed-Z, then three signed spin components. OM303 and OM338 share this branch. Height attenuation applies only to403..405; the previous host implementation applied it to all admitted fragments. This patch removes that erroneous attenuation from the supported default path. Type320's distinct scales and403..405 remain unsupported here.

The shared native implementation now admits the original ten-record303 and six-record305/338 capacities, verifies storage extent and resource part count, and uses the original minimum count. It retains phase continuation, sample order and timed Give/fade behavior. Existing effect7, attached room SES, and completed destructor paths now borrow the registered canonical303/338 factory model without a room whitelist. Old narrow OM338 borrow APIs retain their type restriction. Unknown kinds/counts, configured-item drops and unsupported formats still stop.

Focused tests pass for the old real R102 six-piece OM338 and R101 OMS row1/OM03 ten-piece instance. The ten-piece test verifies exactly60 MT draws, each piece's three spin samples in order, invalid count rejection without MT, paused effect/sound/collision retries, four-frame Give,45-frame fade/remove, and full registered destruction with empty heap. The existing first-damage suite also passes.

An independent archived CPU executable on the same R101 tape matches all2360 input records and states625..2360 (1736 records). Tick2361 crosses1C2DA0 and completes normally; Gene remains79 HP, zero key cards and three save files unchanged. Tick2362 stops at2FBE50 on a different enemy (stamp13/runtime203). This proves actual break initialization, not a full ordinary-replay lifetime; the full fade/destruction result is the directed resource-backed test.

Private evidence is excluded from Git:
- .work/verification/r101-fragment-parameterized-8bcb4b6-dec02/summary.json
- .work/verification/r101-fragment-parameterize-final3.json
