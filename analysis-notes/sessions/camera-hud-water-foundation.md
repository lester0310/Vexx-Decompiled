# Camera, HUD and water range: initial foundation

The symbol map contains 379 functions totaling 119,196 bytes in
`0x8020860C..0x802257A8`. The range also contains allocator, animation and
level routines, so its subsystem title is an inventory label rather than proof
of ownership for every function.

The first source slice covers five routines:

| Address | Recovered behavior |
| --- | --- |
| `0x80208828` | Move each component toward its target by at most `rate * delta`; ownership remains unknown. |
| `0x80213BB0` | Enable a relative vector, retain its original length and parameters, and normalize it. |
| `0x80213D3C` | Enable and normalize the relative look-at vector. |
| `0x80215498` | Disable and zero the relative vector. |
| `0x802154BC` | Disable and zero the relative look-at vector and copy the previous look-at value. |

The normalization threshold (`1e-7`), small-vector scale (`1e6`) and fallback
directions come from `0x8028A8F4..0x8028A910`; halt zero constants are at
`0x8028A9F4` and `0x8028A9F8`. The camera structure is a partial layout based
on these functions' offsets, not a complete class definition. The two source
files compile under ProDG and are included in the native component archive;
they have not been compared for byte matching or integrated into the DOL.

`CHUD::Update` at `0x80208F28` checks a byte at `0x2e`, walks a container at
`0x268`, and dispatches each element's virtual update. `CHUD::AddSprite` at
`0x80208FE4` skips null and passes a pointer to the container insertion helper.
The container and virtual layout need further recovery before implementing those
methods. Water mesh routines are also outstanding.
