# Geometry

- **Source:** `src/game/Geometry.cpp`. INFERRED: the file name, from the class.
- **Range:** `.text` 0x800FA318-0x800FADE0; `.rodata` 0x8026AB80-0x8026AC24
- **Status:** Matching

## Attempts
- 2026-12-26: real class (`CGeometry` in `actor_components.hpp`); the method table (0x802AF3B8, 120 bytes) comes from our source. All functions exact, no exception. `LoadResources` must be a member that returns the handle by value, constructed in `m_file`: a constructor of the handle that calls it gives 8 bytes more stack. Names from the PS2 build: `fn_800FA318` LoadFinished, `fn_800FA820` LoadIsDoneCallback(void*), `fn_800FA840` AnimationsLoadedCallback. Corrected: the bone override function has no matrix argument; the last part of the symbol is its return type.
