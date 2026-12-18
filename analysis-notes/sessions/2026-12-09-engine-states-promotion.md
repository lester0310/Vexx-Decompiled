# engine_states promotion — 2026-12-09

Third completed unit in the requested five-of-ten goal. All eleven routines match, totaling 492/492 instructions and 1,968 text bytes. Recovered render wrappers, state mask preservation, fog setup, component scaling, and cached color-state updates from retail disassembly.

## Source and ownership details

- Inline state-property getters returning a const int reference restore index/base allocation for the fog setup.
- Mask packed color components before shifting, rather than masking only the shifted result. This retains retail rlwinm operands.
- Expand color-byte short circuits directly at their use; an inline helper returning their boolean result materializes an extra flag. The cached-color routine matches 136/136 after direct conditions. The observed third update copies color1 into cache1 after sending color2; retain that retail behavior.
- The component switch contains a no-op case16. It restores the retail binary-search switch tree rooted at8; without it GCC roots at7 and emits two fewer instructions. Cases0..15 each write the corresponding byte.
- The fog-mode lookup table is read-only. Declaring it const drops its alias dependency and schedules the two float loads before the mode load, matching the last three instructions in fn_80013E98.
- The unit owns .rodata 0x80258C40..0x80258C9C. Compiler literals plus a 72-byte externally linked constant tail reproduce this range exactly, including the retail debug path and halt string. Strict relocation verification checks the matching owned pool; no verifier relaxation was used.

## Gates

Stock ProDG3.9.3 and unchanged flags: every function OK (1,4,3,13,17,25,18,11,75,189,136 instructions), asmcheck0, DOL SHA1 8b48e23a123a4a5509f5ee924bda11bfc780b76e OK. Report/dashboard regenerated.

Applied candidate: /tmp/opencode/cands/engine_states_final0/engine_states.cpp. Original source and splits backups are in /tmp/vexx-ten. Unrelated modifications preserved.
