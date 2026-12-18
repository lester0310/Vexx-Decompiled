# `CPlayerObject::FirstPersonOff`

- Target: `0x80196A20`, 12 bytes
- Retail instructions: `li r0,1; stw r0,0xD80(r3); blr`
- PS2 symbol: `FirstPersonOff__13CPlayerObjectFv`
- Source: `src/game/cplayerobject_firstpersonoff.cpp`
- Recovered behavior: set the player field at offset `0xD80` to `1`.

The source uses the PS2 method spelling with explicit C linkage. Keep the unit
`NonMatching` until the ProDG object is checked against the 12 retail bytes.
