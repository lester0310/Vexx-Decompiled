# Frame-class regional investigation — 2026-11-11

**Question:** does the +8 frame delta track an address region? If so, ~25
reconstructed functions blocked in Waves 9–10 could be promoted without further
work.

Method: parse every `.text` range in `config/GJXP51/splits.txt`, intersect with
the two runs that showed the delta, and check which of those units are currently
`Matching`.

## Result: the region theory is disproved

### Run 1 — `0x801A4778` to `0x801A6110`

- 73 units in the run
- **63 are currently `Matching`**

Matching units sit directly between the blocked ones:

| Address | Unit | Status |
| --- | --- | --- |
| `0x801A4778` | `fn_801a4778` | blocked (frame +8) |
| `0x801A4808` | `fn_801a4808` | **Matching** |
| `0x801A4814` | `fn_801a4814` | blocked (frame +8) |
| `0x801A48A4` | `fn_801a48a4` | **Matching** |
| `0x801A48F8` | `fn_801a48f8` | **Matching** |
| `0x801A494C` | `fn_801a494c` | **Matching** |
| `0x801A49BC` | `fn_801a49bc` | blocked (frame +8) |
| `0x801A4A48` | `fn_801a4a48` | blocked (frame +8) |
| `0x801A4AD4` | `fn_801a4ad4` | **Matching** |
| `0x801A4B44` | `fn_801a4b44` | **Matching** |

A blocked function is immediately followed by a matching one at the next
address, repeatedly. No regional build difference can produce that.

### Run 2 — `0x801A9DE4` to `0x801AA0EC`

- 6 units in the run
- **2 are `Matching`: `fn_801a9f88` and `fn_801a9ff4`**

Those two sit *inside* the five-function cluster, between `fn_801a9efc` and
`fn_801aa060`. The cluster is therefore not uniform even at its own addresses.

## Conclusion

The +8 frame delta is a **per-function** compiler allocation artifact, not a
region or translation-unit property. The original closure stands.

No further work on this class. The ~25 blocked reconstructions remain blocked;
they cannot be promoted without a different compiler build.

Wave 11 proceeds with the remaining 75 zero-match units at `<= 200 B`,
selected by matched-instruction count as in Waves 9–10.
