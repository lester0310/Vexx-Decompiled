# Isolated constant ownership retest — 2026-11-17

## Findings

In `/tmp/vexx-rodata-audit` (a separate copy), assigned `.rodata` 0x80276530–0x80276538 to `fn_80161d70` and 0x8027DC00–0x8027DC08 to `fn_801a02d0`. With retail objects linked, the DOL SHA-1 passed. With both current sources marked Matching and linked simultaneously, the full DOL again matched retail SHA-1: `8b48e23a123a4a5509f5ee924bda11bfc780b76e`. The project build produced `.rodata` bytes `4330000080000000` in both candidate objects, equal to the split retail sections and the bytes at both addresses in the retail-matching DOL. `asmcheck` returned zero instructions for both.

Strict verifier still reports 46/48 and 68/70 because it distinguishes local `.rodata` from the retail named symbols. With `--allow-section-symbols` the isolated pairs report `OK fn_801A02D0 48/48` and `OK fn_80161D70 70/70`. That option itself does not validate constant bytes or linked placement; the independently built exact DOL hash provides the linked-byte evidence for this combined build. Production `configure.py` and `splits.txt` were not changed, and both units remain NonMatching there; the required strict verifier gate has not passed.

## Compiler discrepancy

The current agent's separately compiled `/tmp/opencode/try/*.argon_audit.o` objects contain `.rodata` `0000000080000000`, whereas the isolated Ninja project build objects contain `4330000080000000`. Both have no `.rodata` relocation to supply the missing first word. This discrepancy deserves separate investigation: the agent compilation and its resulting objects cannot be assumed equivalent to the canonical Ninja build. The matching linked result above uses the canonical build objects, not the agent's temporary objects.

## `fn_8019a1c0` follow-up

Current source below; retail/candidate detailed assembly comparison is in [the rescue brief](../units/fn_8019A1C0/rescue-brief.md) and [the run report](../runs/agent-runs/2026-11-17_134445.md). Baseline 51/56. The 0x5c–0x74 gap is allocation of `thisOffset`, `isNull`, and the `subfic` scratch, as recorded in the rescue brief. Liveness claims are compiler-stage hypotheses, not facts that can be inferred solely from the final assembly.

```cpp
// NONMATCHING: 51/56 instructions (residual BB4 local-alloc r0/r11 swap and r7 subfic scratch)
extern "C" {
void* Player__6CLevelCFi(void* level, int index);
void* fn_800D00AC(void* player, int value);
void fn_800D5830(void* self, void* object, int a, float b, int c, int d);

typedef void (*Callback)(void*, int, int, int*, float*, int*, int*);

int fn_8019A1C0(void* self) {
    char* p = static_cast<char*>(self);
    int result = 0;
    void* player = Player__6CLevelCFi(*reinterpret_cast<void**>(p + 0x58), 0);
    if (player != 0) {
        char* obj = *reinterpret_cast<char**>(p + 0x144);
        int value = 0;
        if (obj != 0) {
            value = *reinterpret_cast<int*>(obj + 0);
        }

        void* sub = fn_800D00AC(player, value);
        if (sub != 0) {
            char* vtable =
                *reinterpret_cast<char**>(static_cast<char*>(player) + 0x260);
            int a = 0;
            char* obj2 = *reinterpret_cast<char**>(p + 0x144);
            int thisOffset = *reinterpret_cast<short*>(vtable + 0x288);
            char* descriptor = vtable + 0x288;
            int isNull = obj2 == 0;
            obj = obj2;
            void* adjThis = static_cast<char*>(player) + thisOffset;
            if (!isNull) {
                a = *reinterpret_cast<int*>(obj + 4);
            }
            int b = 0;
            obj = reinterpret_cast<char*>(b);
            if (!isNull) {
                b = *reinterpret_cast<int*>(obj2 + 0);
            }
            obj = reinterpret_cast<char*>(a);

            Callback callback =
                *reinterpret_cast<Callback*>(descriptor + 4);

            int out1;
            float out2;
            int out3;
            int out4;
            result = 1;
            callback(adjThis, a, b,
                     &out1, &out2, &out3, &out4);

            fn_800D5830(self, sub, out1, out2, out3, out4);
        }
    }
    return result;
}
}

```
