# engine_audio_containers_suite

- 2026-12-24: new unit, 0x8024ACFC - 0x8024F6EC, 202 functions. It was the last part of `engine_audio_render_context_suite`, which was divided because the
  simple particles in the middle (`simple_particle.cpp`) need `-mps-float` and other types. Earlier history: `units/engine_audio_render_context_suite/index.md`.
  Open: `fn_8024CB50` and `fn_8024E92C` (11 each), `fn_8024F5F8` (11, copy of the empty member at 8).
