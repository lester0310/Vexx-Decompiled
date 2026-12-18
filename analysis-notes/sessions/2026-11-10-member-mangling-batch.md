# Member-function mangling mismatches (eight-unit batch)

- Date: 2026-11-10
- Units:
  `fn_8016368C`, `fn_801A2E40`, `fn_80197F6C`, `fn_8019BF50`,
  `fn_8017E854`, `fn_8017A2EC`, `fn_80163548`, `fn_8017FF0C`

## Root cause

The ProDG 3.9.3 compiler emits a member-function mangling that differs from
the retail symbol table:

| retail | compiler |
| --- | --- |
| `Setup__6CActorFv` | `Setup__6CActor` |
| `Player__6CLevelCFi` | `Player__C6CLeveli` |
| `Player__11CJinxedGameCFv` | `Player__C11CJinxedGame` |
| `NarrateLink__5CGameFP6CActorPCce` | `NarrateLink__5CGameP6CActorPCce` |
| `FollowBehavior__13CJinxedCameraCFv` | `FollowBehavior__C13CJinxedCamera` |

The compiler omits the `F` parameter marker and writes the `const` qualifier
as a `C` prefix instead of after the class name. No compiler flag changes this
(`-fnew-abi`, `-fno-new-abi`, `-fname-mangling-version-0/1`,
`-fsquangle`, `-fno-squangle` all produce the same spelling).

Some retail names are also stored fully demangled (`CSoundInfo::Parse`,
`CPlayerObject::EndAttack`, `CPlayerObject::AttemptToHandleMightyGauntlets`).

## Fix

Follow the existing repository convention: declare the retail symbol as an
`extern "C"` free function and call it directly, e.g.

```cpp
void Setup__6CActorFv(void*);
void* Player__6CLevelCFi(void*, int);
void NarrateLink__5CGameFP6CActorPCce(void*, CActor*, const char*, ...);
unsigned int FollowBehavior__13CJinxedCameraCFv(void*);
void __pp__Q210CActorTree18CConstDeepIteratorFv(void*);
```

Names that are not valid C identifiers (`<`, `>`, `::`) cannot be declared or
assembled directly, so the compiler-emitted spelling is bound to the retail
address with a `PROVIDE` entry in `config/GJXP51/ldscript.ld`:

```
PROVIDE (__cl__Ct8safe_ptr1Z6CActor = 0x8023F414);
PROVIDE (EndAttack__13CPlayerObject = 0x80197478);
PROVIDE (AttemptToHandleMightyGauntlets__13CPlayerObject = 0x80180578);
PROVIDE (Parse__10CSoundInfoPv = 0x8007E83C);
```

`fn_8017E854` needed no alias: the retail name
`__pp__Q210CActorTree18CConstDeepIteratorFv` is a valid identifier, so the
loop was rewritten to call it explicitly instead of `operator++`.

## Verification

For every unit: instruction count identical, `.text` size identical, all
differing bytes inside relocation fields, and external relocations identical
(apart from the aliased spellings above).

- ObjDiff: all eight units `complete: true`, fuzzy `100.0%`.
- `asmcheck`: 0 asm instructions in all eight sources.
- `ninja build/GJXP51/main.dol` with all eight promoted, then
  `sha1sum -c config/GJXP51/build.sha1`: `build/GJXP51/main.dol: OK`
  (retail SHA-1 `8b48e23a123a4a5509f5ee924bda11bfc780b76e`).

| unit | size | matched |
| --- | --- | --- |
| `fn_8016368C` | 172 | 172 |
| `fn_801A2E40` | 172 | 172 |
| `fn_80197F6C` | 176 | 176 |
| `fn_8019BF50` | 168 | 168 |
| `fn_8017E854` | 224 | 224 |
| `fn_8017A2EC` | 248 | 248 |
| `fn_80163548` | 252 | 252 |
| `fn_8017FF0C` | 276 | 276 |
