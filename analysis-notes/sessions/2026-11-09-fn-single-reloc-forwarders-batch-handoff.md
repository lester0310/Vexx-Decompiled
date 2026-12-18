# Single-Relocation Forwarding Routines Batch Matching Handoff (2026-11-09)

## Overview

Promoted 36 verified single-relocation forwarding and delegating routines across Span Area 1:
- **32 Bytes, 1 Relocation (12 routines)**: `fn_8015cf0c`, `fn_8015eeb8`, `fn_8015eed8`, `fn_8015eef8`, `fn_8015fbb0`, `fn_80164128`, `fn_80194060`, `fn_80194c80`, `fn_8019a3f4`, `fn_8019a414`, `fn_8019e930`, `fn_801ac348`
- **36 Bytes, 1 Relocation (16 routines)**: `fn_80196948`, `fn_801aa404`, `fn_801aa46c`, `fn_801aa4d4`, `fn_801aa64c`, `fn_801aa6b4`, `fn_801aaa34`, `fn_801aab2c`, `fn_801ac0c8`, `fn_801aca04`, `fn_801aca28`, `fn_801acb5c`, `fn_801b44c8`, `fn_801b52e0`, `fn_801b542c`, `fn_801b5988`
- **40 Bytes, 1 Relocation (1 routine)**: `fn_80198170`
- **44 Bytes, 1 Relocation (6 routines)**: `fn_8015d644`, `fn_80164024`, `fn_80195fbc`, `fn_80195fe8`, `fn_8019bff8`, `fn_8019ef5c`
- **64 Bytes, 1 Relocation (1 routine)**: `fn_80193fe8`

Total: 36 routines, 1,376 bytes.

All 36 routines are written in pure ISO C++98 without inline assembly, matching retail text instructions and relocation targets byte-for-byte.

## Verification Details

- **Compiler**: SN Systems ProDG 3.9.3 (GCC 2.95.3, C++98)
- **Relocations**: Exactly 1 `R_PPC_REL24` relocation across each compiled object, matching retail symbol names and offsets.
- **Byte Parity**: 100% byte-exact instruction sequence match against the retail GameCube binary for every unit (`Exact opcode match: 100%`).
- **Whole-source build**: `ninja all_source` builds 206 targets with zero errors.
- **Retail DOL parity**: `sha1sum -c config/GJXP51/build.sha1` confirms exact SHA-1 match (`8b48e23a123a4a5509f5ee924bda11bfc780b76e`).
- **Empty leaf unit verification**: `python3 analysis-notes/runs/evidence-data/verify-empty-leaf-units.py` passes 73/73.
- **Assembly audit**: `python3 tools/asmcheck.py --all` confirms 0 new inline assembly instructions added.

## Promoted Units Table

| Unit | Address | Symbol | Size | Target Symbol | Behavior Summary |
|---|---|---|---|---|---|
| `fn_8015cf0c.cpp` | `0x8015CF0C` | `fn_8015CF0C` | 32 B | `fn_8015CB8C` | Forwarding call passing self pointer |
| `fn_8015d644.cpp` | `0x8015D644` | `fn_8015D644` | 44 B | `fn_8015D49C` | Forwarding call with argument setup |
| `fn_8015eeb8.cpp` | `0x8015EEB8` | `fn_8015EEB8` | 32 B | `Update__6CActorFf` | Forward to `CActor::Update(float)` |
| `fn_8015eed8.cpp` | `0x8015EED8` | `fn_8015EED8` | 32 B | `fn_800C812C` | Forward to actor cleanup helper |
| `fn_8015eef8.cpp` | `0x8015EEF8` | `fn_8015EEF8` | 32 B | `fn_800C8F28` | Forward to actor collision dispatcher |
| `fn_8015fbb0.cpp` | `0x8015FBB0` | `fn_8015FBB0` | 32 B | `fn_80057698` | Forwarding wrapper call |
| `fn_80164024.cpp` | `0x80164024` | `fn_80164024` | 44 B | `fn_80163ED4` | Forwarding call with parameter staging |
| `fn_80164128.cpp` | `0x80164128` | `fn_80164128` | 32 B | `Update__6CActorFf` | Forward to `CActor::Update(float)` |
| `fn_80193fe8.cpp` | `0x80193FE8` | `fn_80193FE8` | 64 B | `AddPublicSetting__6CActorFQ26CActor17PublicSettingType` | Public setting registration forwarder |
| `fn_80194060.cpp` | `0x80194060` | `fn_80194060` | 32 B | `fn_8017E934` | Forwarding call passing self pointer |
| `fn_80194c80.cpp` | `0x80194C80` | `fn_80194C80` | 32 B | `fn_80197A34` | State transition forwarder |
| `fn_80195fbc.cpp` | `0x80195FBC` | `fn_80195FBC` | 44 B | `fn_80181688` | Forwarding call with argument staging |
| `fn_80195fe8.cpp` | `0x80195FE8` | `fn_80195FE8` | 44 B | `fn_80181688` | Forwarding call with argument staging |
| `fn_80196948.cpp` | `0x80196948` | `fn_80196948` | 36 B | `fn_801978E4` | Camera / player helper forwarder |
| `fn_80198170.cpp` | `0x80198170` | `fn_80198170` | 40 B | `fn_801981A4` | Subsystem dispatch forwarder |
| `fn_8019a3f4.cpp` | `0x8019A3F4` | `fn_8019A3F4` | 32 B | `fn_800BCCFC` | Actor state helper forwarder |
| `fn_8019a414.cpp` | `0x8019A414` | `fn_8019A414` | 32 B | `fn_801931F0` | Actor state helper forwarder |
| `fn_8019bff8.cpp` | `0x8019BFF8` | `fn_8019BFF8` | 44 B | `fn_8019B648` | Global reset forwarder |
| `fn_8019e930.cpp` | `0x8019E930` | `fn_8019E930` | 32 B | `fn_8019B77C` | End-of-state forwarder |
| `fn_8019ef5c.cpp` | `0x8019EF5C` | `fn_8019EF5C` | 44 B | `fn_8019E710` | Global state clear forwarder |
| `fn_801aa404.cpp` | `0x801AA404` | `fn_801AA404` | 36 B | `fn_800D6450` | Mode 5 forwarder |
| `fn_801aa46c.cpp` | `0x801AA46C` | `fn_801AA46C` | 36 B | `fn_800D6450` | Mode 7 forwarder |
| `fn_801aa4d4.cpp` | `0x801AA4D4` | `fn_801AA4D4` | 36 B | `fn_800D6450` | Mode 6 forwarder |
| `fn_801aa64c.cpp` | `0x801AA64C` | `fn_801AA64C` | 36 B | `fn_800D6450` | Mode 8 forwarder |
| `fn_801aa6b4.cpp` | `0x801AA6B4` | `fn_801AA6B4` | 36 B | `fn_800D6450` | Mode 9 forwarder |
| `fn_801aaa34.cpp` | `0x801AAA34` | `fn_801AAA34` | 36 B | `fn_800D6450` | Mode 2 forwarder |
| `fn_801aab2c.cpp` | `0x801AAB2C` | `fn_801AAB2C` | 36 B | `fn_800D6450` | Mode 1 forwarder |
| `fn_801ac0c8.cpp` | `0x801AC0C8` | `fn_801AC0C8` | 36 B | `link__t8safe_ptr1Z6CActorP6CActor` | Forward to `safe_ptr<CActor>::link` |
| `fn_801ac348.cpp` | `0x801AC348` | `fn_801AC348` | 32 B | `fn_800CBFD4` | Wrapper forwarder |
| `fn_801aca04.cpp` | `0x801ACA04` | `fn_801ACA04` | 36 B | `__opP6CActor__Ct8safe_ptr1Z6CActor` | Forward to `safe_ptr<CActor>::operator CActor*` |
| `fn_801aca28.cpp` | `0x801ACA28` | `fn_801ACA28` | 36 B | `__opP6CActor__Ct8safe_ptr1Z6CActor` | Forward to `safe_ptr<CActor>::operator CActor*` |
| `fn_801acb5c.cpp` | `0x801ACB5C` | `fn_801ACB5C` | 36 B | `fn_8011A308` | Mode 1 forwarder |
| `fn_801b44c8.cpp` | `0x801B44C8` | `fn_801B44C8` | 36 B | `SetCollides__6CActorFi` | Forward to `CActor::SetCollides(int)` |
| `fn_801b52e0.cpp` | `0x801B52E0` | `fn_801B52E0` | 36 B | `SetCollides__6CActorFi` | Forward to `CActor::SetCollides(int)` |
| `fn_801b542c.cpp` | `0x801B542C` | `fn_801B542C` | 36 B | `SetCollides__6CActorFi` | Forward to `CActor::SetCollides(int)` |
| `fn_801b5988.cpp` | `0x801B5988` | `fn_801B5988` | 36 B | `SetCollides__6CActorFi` | Forward to `CActor::SetCollides(int)` |
