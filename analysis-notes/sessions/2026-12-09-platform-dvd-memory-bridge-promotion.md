# platform_dvd_memory_bridge promotion — 2026-12-09

Second promotion toward the five-of-ten recovery goal. All 15 former stubs were recovered from retail disassembly, totaling 401/401 instructions and 1,604 text bytes under stock ProDG 3.9.3, unchanged flags.

The implementation covers time/state-pair selection, file operation state initialization, asynchronous close/status handling, device mapping, block reset, formatted device paths, bounded cache copies, error translation and owned-buffer replacement. Pair() value initialization reproduces the two-word zero assignment using ISO C++98.

## Source mechanisms

- A shared status result across switch arms avoids premature r4 copies; preserve case-zero's existing result rather than introducing another zero return.
- Typed 44-byte reset slots grouped into four-slot blocks reproduce the indexed word stores and 27-instruction loop. Byte-offset casts alone folded the stores into a different sequence.
- In fn_8000ADB0, reuse tmp for the size equality and later zero, take its address, and read the zero through that pointer for the +80 store. Place the +52=1 assignment last in source. This preserves the source-level scalar lifetime while the scheduler emits retail's first li/store sequence. All pointers and temporaries are initialized. No assembly or register pins.

The project's local decomp-permuter found the initializer source. Removed its unused pointer assignment and verified the simplified complete unit again. Search artifacts: /tmp/vexx-ten/permuter-dvd-init/output-0-1. Applied ISO candidate: /tmp/opencode/cands/platform_dvd_memory_bridge_iso2/platform_dvd_memory_bridge.cpp.

## Gates

- verify_unit --all: every one of the 15 symbols OK; 401/401 total
- asmcheck: 0 assembly instructions
- DOL SHA-1: 8b48e23a123a4a5509f5ee924bda11bfc780b76e, OK
- report/dashboard regenerated

Other ongoing requested-unit work and unrelated modifications remain outside this promotion commit.
