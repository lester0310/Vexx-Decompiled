# engine_audio_containers_suite

- 2026-12-24: new unit, 0x8024ACFC - 0x8024F6EC, 202 functions. It was the last part of `engine_audio_render_context_suite`, which was divided because the
  simple particles in the middle (`simple_particle.cpp`) need `-mps-float` and other types. Earlier history: `units/engine_audio_render_context_suite/index.md`.
  Open: `fn_8024CB50` and `fn_8024E92C` (11 each), `fn_8024F5F8` (11, copy of the empty member at 8).
- 2026-12-24: 200 of 202 exact (199 before). `fn_8024F5F8`: `Init` assigns the empty member from its by-value parameter; that copies its byte through the stack.
  Open: `fn_8024CB50` and `fn_8024E92C` (45 instructions, 11 different: `first` and `count` have r6 and r7 swapped). About 25 forms of `erase` tried on `fn_8024CB50`. Best, not applied: the body of
  `x_vector.hpp` `erase(index, count)` written out, with `unsigned int count = 1;` declared inside `if (index < length)` just before `tail`: 4 different, registers right, but `li r7,1` comes
  after the length test instead of before it. With `count` declared before the test the registers swap back. Best idea: a form that keeps the 1 in a second variable until the test.
- 2026-12-24 (match/sounds2): **202 of 202**, 0 of 9 constants differ, 0 wrong calls. `fn_8024CB50`, `fn_8024E92C`: `erase` in `x_vector.hpp` has no `tail` variable; it writes `length - index` twice. The 47 units that include the header keep their counts.
  `fn_8024CE78`, `fn_8024EDFC` and `fn_8024F230` called the wrong function and are corrected.
- 2026-12-24 (match/linkup): **complete**, `Object(Matching, ...)`, 202/202, main.dol SHA-1 OK. The nine floats of `fn_8024CF68`-`fn_8024CFF4` (0x802727D4-0x802727F8) stand with an earlier file, so the unit reads them by label.
