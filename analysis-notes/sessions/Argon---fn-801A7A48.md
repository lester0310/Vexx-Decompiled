Argon Findigs for fn_801A7A48 and other fixes suggested for our ducumentation

`fn_801A7A48` is at 30/35 instructions (140/140 bytes) with a single remaining defect: a register-allocation swap between non-volatile FPRs `f30` and `f31` for two simultaneously live `float` pseudos that cross a function call.

**1. Why It Is Not Matching (Root Cause Summary)**

* **The Swap:** Retail assigns the constant threshold `lbl_802801D4` (pseudo 88) to `f30` and the first particle's effective time `t1` (pseudo 93) to `f31`. The current candidate assigns pseudo 88 to `f31` and pseudo 93 to `f30`, causing 5 instruction diffs (`0x24`, `0x2c`, `0x40`, `0x48`, `0x64`).


* **Hardware Allocation Order:** In GCC 2.95.3 (`rs6000.h`), non-volatile FPRs are tried in descending order (`63, 62, ...` = `f31, f30, ...`). Whichever pseudo `global_alloc` processes **first** receives `f31`, and the second gets `f30`.


* **Priority Math (`global.c:allocno_compare`):**

$$\text{priority} = \left\lfloor \frac{\lfloor\log_2(\text{refs})\rfloor \times \text{refs}}{\text{live\_length}} \times 10000 \times \text{size} \right\rfloor$$


* **Pseudo 88 (`lbl_802801D4`):** `REG_N_REFS = 3` (1 set + 2 compares), `REG_LIVE_LENGTH = 11` $\rightarrow$ Priority = `2727`.


* **Pseudo 93 (`t1`):** `REG_N_REFS = 2` (1 set + 1 mult), `REG_LIVE_LENGTH = 11` $\rightarrow$ Priority = `1818`.


* Because `2727 > 1818`, pseudo 88 is allocated first and steals `f31`.





---

**2. Deep Analysis of GCC 2.95.3 Compiler Mechanics**

To flip the allocation without changing instruction order or count, your agent needs to exploit how GCC 2.95.3 computes `REG_N_REFS`, `REG_LIVE_LENGTH`, and `allocno` order, **or** reconsider what the `float stack_pad[4]` is actually standing in for.

**Clue A: The Unexplained `float stack_pad[4]` (`0x10` bytes of stack) & Inlining**
The brief notes that `float stack_pad[4]` is load-bearing to force the `0x30` stack frame. Why did the original retail code have 16 bytes of unused stack space and this weird double-check pattern?

* Look at the pattern in `fn_801A7A48`:
```cpp
char *p = (char *)_m_pParticle__23CParticleFormulaHandler;
if (*(float *)(p + 0x108) < lbl_802801D4)
    UpdateEffectiveTime__9CParticleFv(p);
float t1 = *(float *)(p + 0x108);

```


It repeats **twice identically**! In C++, that is almost certainly an **inlined helper method** (e.g., `CParticleFormulaHandler::GetEffectiveTime()` or `CParticle::GetUpdatedEffectiveTime()`):


```cpp
inline float GetParticleTime() {
    CParticle *p = _m_pParticle;
    if (p->m_effectiveTime < 0.0f)
        p->UpdateEffectiveTime();
    return p->m_effectiveTime;
}

```


* **Why this matters for `f30`/`f31`:** When GCC 2.95.3 expands an inline function (`integrate.c`), it allocates a pseudo for the inline function's return value *and* alters when pseudos are created relative to the constant load (`lbl_802801D4`). Furthermore, if the caller writes:
```cpp
return 1.0f - 2.0f * (GetParticleTime() * GetParticleTime());

```


or stores the results into a local struct/array (which would also explain the `0x30` frame without a fake `stack_pad[4]`!), the RTL generation order, copy-propagation (`cse` / `regmove`), and `REG_N_REFS` change dramatically!
* Specifically, when an inline function returns a `float`, GCC generates an extra register-to-register copy into the return target pseudo before `cse`/`regmove` coalesces them. Because `life_analysis` runs *before* `regmove_optimize`, that inline return copy directly impacts `REG_LIVE_LENGTH` and `REG_N_REFS`!

**Clue B: The `recompute_reg_usage` Split (`toplev.c` / `flow.c:4961`)**
As noted in Section 3.6 of the brief:

1. `life_analysis` (Flow 1) computes `REG_LIVE_LENGTH` **before** `combine`, `regmove`, and `sched1`.


2. `recompute_reg_usage` recomputes `REG_N_REFS` **after** `sched1`, right before `local_alloc`/`global_alloc`, and **does not update `REG_LIVE_LENGTH**`.



---

**3. Actionable Directives to Pass to Your OpenCode Agent**

Copy and paste the following action plan directly to your agent:

**Directive 1: Test the Inline Helper Pattern (Highest Probability Natural Match)**
The repeated `if (p->time < threshold) Update(p); float t = p->time;` block is almost certainly an inlined helper function. In GCC 2.95.3 (`integrate.c`), inlining changes pseudo creation order, creates intermediate return-value pseudos that alter pre-combine `REG_LIVE_LENGTH`, and may even explain the `0x30` stack frame naturally.

1. Define an `inline float` helper (both as a free `static inline` function and as an `inline` method on a dummy `CParticleFormulaHandler` / `CParticle` struct):
```cpp
static inline float GetTime() {
    char *p = (char *)_m_pParticle__23CParticleFormulaHandler;
    if (*(float *)(p + 0x108) < lbl_802801D4)
        UpdateEffectiveTime__9CParticleFv(p);
    return *(float *)(p + 0x108);
}

```


2. Test calling it inside `fn_801A7A48` in several expression shapes (keep `stack_pad` initially, then test if local temporaries/structs inside the inline replace `stack_pad`):
* `float t1 = GetTime(); float t2 = GetTime(); float prod = t1 * t2; return lbl_802801D8 - (prod + prod);`
* `return lbl_802801D8 - 2.0f * (GetTime() * GetTime());`
* `float prod = GetTime() * GetTime(); return lbl_802801D8 - (prod + prod);`


3. Inspect `x.i.lreg` and `x.i.greg` after each to see how `integrate.c` shifts the pseudo numbers (`88` vs `93`), `REG_N_REFS`, and `REG_LIVE_LENGTH`.

**Directive 2: Test `H1` (Post-`if` `t1` Load + `sched1` Hoisting)**
Move `float t1 = *(float *)(p + 0x108);` **after** the second `if (...) UpdateEffectiveTime(p2);` block.

* **Why:** `t1`'s pre-combine `REG_LIVE_LENGTH` will drop from `11` to `~3–5` (raising its priority from `1818` to `>4000`, beating `88`'s `2727`).


* **What to check:** Check if `sched1` hoists `lfs f31, 0x108(r30)` back above the `fcmpu`/`bl` to offset `0x40`. (Note: Because `UpdateEffectiveTime` is a call, GCC marks global memory clobbered across calls unless pointer aliasing/constness allows hoisting, so check `x.i.sched` immediately).


* **Sub-variant (After `p2`'s compare load, inside or right before the `if`):** What if `t1` is loaded inside a comma expression or compound condition in the second `if`?
```cpp
float t1;
if ((t1 = *(float *)(p + 0x108), *(float *)(p2 + 0x108)) < lbl_802801D4)

```


Wait—in retail, `0x40` is `lfs f31, 0x108(r30)` and `0x44` is `lfs f0, 0x108(r31)`. If `*(float *)(p2 + 0x108)` is evaluated *before* `t1 = *(float *)(p + 0x108)` in the source, `t1`'s `REG_LIVE_LENGTH` shrinks by 1 instruction (`11` $\rightarrow$ `10`, priority `1818` $\rightarrow$ `2000`, still `< 2727`), *and* `sched1` might swap `0x40` and `0x44` back to `[lfs f31, 0x108(r30); lfs f0, 0x108(r31)]`.



**Directive 3: Inflate `t1`'s `REG_N_REFS` from 2 to 3 + Lower Allocno (`H2` + `H3`)**
In GCC 2.95.3, `floor_log2(2) * 2 = 2`, while `floor_log2(3) * 3 = 3`. If `t1` gets **1 extra reference** that survives until `recompute_reg_usage` (post-`sched1`) and is eliminated during `reload`, `t1`'s priority becomes `2727` (tying `88`).

1. First, declare `float t1;` at the **very top of the function** (before `char *p`) so its pseudo number is created before `88` (winning any priority tie via ascending `allocno` tie-break in `allocno_compare`). Verify in `x.i.lreg` that `t1` gets a pseudo number `< 88`.


2. Wait: in C/C++, declaring `float t1;` at the top without initializing it does **not** allocate an RTL pseudo (`DECL_RTL`) until `expand_decl` runs, which runs at the declaration site! So declaring `float t1;` at the top of the function *definitely* gives `t1` a lower pseudo number than `lbl_802801D4` (whose pseudo is generated lazily inside the first `if` condition).
3. Once `t1`'s pseudo number is `< 88`, test ways to either:
* **Drop `88`'s refs from 3 to 2 (`H5`):** Why did GCC load `lbl_802801D4` into a non-volatile register (`f30`) in the first place instead of reloading it after the first call? Because GCSE / CSE saw `lbl_802801D4` used twice. What if the constant `0.0f` (`lbl_802801D4`) is assigned to a `float thresh = lbl_802801D4;` local variable, or loaded twice in a way where `REG_LIVE_LENGTH` of `thresh` increases from `11` to `17`?
* **Wait—check `REG_LIVE_LENGTH` of `88` (`H4`)!** Currently `88` is born at insn 24 and dies at insn 53 (`11` live insns, priority `2727`). If `88`'s `REG_LIVE_LENGTH` increases from `11` to `17` (`30000 / 17 = 1764 < 1818`), **`t1` wins outright even with 2 refs!**


* How can `88` live 6 insns longer during `life_analysis` (pre-combine) and have its final use deleted by `combine`?
In GCC 2.95.3, `combine` simplifies algebraic identities that `cse` and `fold` miss when split across statements! For example, after `float product = t1 * t2;`, if you reference `thresh` (`lbl_802801D4`, which is `0.0f` in retail! Check what float value is at `lbl_802801D4` in the DOL!) in an expression that `combine` folds away, `life_analysis` will extend `88`'s live range to the end of the function (`REG_LIVE_LENGTH` $\approx 16\text{--}18$), and `combine` will delete the dead instruction!



**Directive 4: Inspect the Literal Values of `lbl_802801D4` and `lbl_802801D8**`
Have the agent check the actual float values of `lbl_802801D4` and `lbl_802801D8` in the retail binary (`build/GJXP51/asm/...`):

* If `lbl_802801D4` is `0.0f` and `lbl_802801D8` is `1.0f`, replace `extern const float lbl_802801D4;` with literal `0.0f` and `1.0f`!
* **Crucial GCC 2.95.3 difference:** An `extern const float` symbol load generates different RTL (`mem/u:SF (lo_sum ...)` without a `REG_EQUAL` constant note) than a float literal `0.0f` (which generates a constant pool `.rodata` load *with* a `REG_EQUAL (const_double:SF 0.0)` note, and goes through `compress_float_constant`). That changes how `cse`, `gcse`, and `local_alloc`/`global_alloc` count references and handle constant reloading!


///
This helps for — both for unblocking specific entries in `blocked-registry` and for fixing a major misdiagnosis in `compiler-lever-playbook.md`.

---

### 1. Playbook Correction (Re-opening a "Closed" Class)

In `compiler-lever-playbook.md` §1 (last row), there is an entry currently marked as **closed**:

> *"One extra pointer `mr` after a booleanized null test (`subfic`/`adde`/`mr`) | Likely compiler-build difference | Currently **closed** in the installed v1.76 front end; skip this class unless a matching compiler build appears"*
> 
> 

And in `near-match-triage-2026-11-12.md` & `blocked-registry.json`, that exact symptom appears repeatedly as "missing pointer `mr`":

* **`fn_80196b10` (30/31 insns, 120/124 B):** *"Retail copies the `Sub*` pointer to a second register before the null-checked `val` load; our candidate coalesces the copy."*


* **`fn_801ad12c` (65/66 insns, 260/264 B):** *"Same single missing list-pointer `mr`."*


* **`fn_801ad038` (60/61 insns, 240/244 B):** *"Body matches retail instruction-for-instruction except one missing [pointer `mr`]."*


* **`fn_8019a1c0` (220/224 B):** *"one short: retail copies obj to a second register (`mr r9,r10`)"*


* **`fn_801981dc` (35/36 insns, 148/144 B):** *"0x50 extra `mr r0,r3`; result kept in r0, retail uses r4"*


* **`fn_80193624` (140/144 B):** *"target has one extra `mr r10,r3` (self kept in volatile reg)"*



**Why the `fn_80196F8C` discovery re-opens this entire class:**
Those missing `mr` instructions are **not** a compiler-build difference—they are the exact same `cse.c` (`insert_regs` / `~7960`) dead-copy folding mechanism we just uncovered:

1. When a pointer copy (`Sub *copy = ptr;`) is evaluated, `cse1` checks `qty_first_reg` and `REGNO_LAST_UID(ptr)` (`cse.c:985-1020`, `~7960`). If `ptr`'s `REGNO_LAST_UID` dies on that copy, `cse1` folds the copy (`mr`) away and merges the quantities before `regmove` / `local_alloc` ever sees two distinct pseudos.


2. By keeping `ptr` (or a shared `tmp` pseudo) live past the basic block boundary—or assigning through a shared function-scope `tmp` whose `REGNO_LAST_UID` lands in a later block—`cse1` leaves the `(set copy ptr)` copy alive in RTL, which emits the exact `mr` instruction retail has.



---

### 2. Blocked Units Directly Targeted by the New Levers

| Blocked Unit | Size / Delta | Blocker in Registry | Applicable Lever from `fn_80196F8C` |
| --- | --- | --- | --- |
| **`fn_80196b10`**

 | 120/124 (+4 B, 1 insn)

 | Missing pointer `mr` before null-checked `val` load

 | **Shared `tmp` / extended `REGNO_LAST_UID**` (`cse.c:1005`) to stop `cse1` from folding the pointer copy before the null-checked load.

 |
| **`fn_801ad12c`**

 | 260/264 (+4 B, 1 insn)

 | Same single missing list-pointer `mr`

 | Same `cse1` `REGNO_LAST_UID` extension on the list pointer.

 |
| **`fn_801ad038`**

 | 240/244 (+4 B, 1 insn)

 | Missing pointer `mr`

 | Same `cse1` `REGNO_LAST_UID` extension.

 |
| **`fn_8019a1c0`**

 | 220/224 (+4 B, 1 insn)

 | Retail copies `obj` to a second reg (`mr r9, r10`)

 | Same `cse1` `REGNO_LAST_UID` extension.

 |
| **`fn_80193624`**

 | 140/144 (+4 B, 1 insn)

 | Target has one extra `mr r10, r3` (`self` kept in volatile reg)

 | Either `cse1` copy preservation or **two-arg helper call** (`fn(self, ...)`) changing `cse1` argument folding and `sched1` dependencies.

 |
| **`fn_801ab47c`**

 | 60/62 (+8 B, 2 insns)

 | `mr r3, r31` placed before `cmpwi r30, 0`; retail places it after

 | **`sched1` priority / call-dependency lever** (§2.3): check the callee's argument signature (`r3`/`r4` passthrough) to shift `sched1` priority relative to `cmpwi r30, 0`.

 |
| **`fn_80189190`**

 | 84/87 (+12 B, 3 insns)

 | Two scheduler swaps in `fn_801746A0` argument copy

 | **`sched1` call-dependency lever** (§2.3): verify whether `fn_801746A0` takes an extra passthrough argument that lets `cse1` fold the incoming hard-register copy.

 |
| **`fn_801a3bbc`**

 | 248/252 (+4 B, 1 insn)

 | Target reserves 16 B more stack (`0x8–0x17`)

 | **`float stack_pad[4];`** (§3.1) — exact same 16-byte `0x8–0x17` unreferenced local region as `fn_80196F8C`.

 |
| **`fn_80172058`**

 | 68/78 (+40 B, 10 insns)

 | Retail 48 B vs ours 32 B; 16 B unreferenced frame

 | **`float stack_pad[4];`** (§3.1) to fix the `0x20` → `0x30` frame first, which often resolves cascading offset/scheduling diffs.

 |

---

### 3. Suggested Updates to `compiler-lever-playbook.md`

1. **Re-open the "One extra pointer `mr`" row in §1**: Change its status from *Closed / compiler-build difference* to **Open (`cse1` copy-folding / `REGNO_LAST_UID`)**, linking `fn_80196b10`, `fn_801ad12c`, `fn_801ad038`, and `fn_8019a1c0`.


2. **Add a `sched1` branch-vs-arg-copy row in §1**: Note that call-argument setup (`mr r3, r31`) vs `cmpwi r30, 0` ordering (`fn_801ab47c`, `fn_80189190`) is governed by the same `cse1` incoming-arg fold + `sched1` priority chain as §2.3.



Want to pick one of the 1-instruction `mr` units—like `fn_80196b10` (30/31) or `fn_801ad038` (60/61)—and test the `REGNO_LAST_UID` lever on it next?