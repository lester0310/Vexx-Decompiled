# Wave 6 candidate queue — 2026-11-11

Selection rule: `NonMatching`, one function, `total_code <= 120`, fuzzy < 20%,
excluding everything blocked in Waves 1–5.

Pool size: **39 untried units**. Wave 6 takes the first 30 in five batches;
nine stay in reserve.

| Batch | Units |
| --- | --- |
| W6-A | `fn_801a7740`, `fn_801a91d0`, `fn_801ac468`, `fn_801b0ab8`, `fn_801b0b20`, `fn_801b3b6c` |
| W6-B | `fn_801673d4`, `fn_80194668`, `fn_8019938c`, `fn_801a530c`, `fn_801a8158`, `fn_801a8d04` |
| W6-C | `fn_801a9328`, `fn_801b01d0`, `fn_801b4138`, `fn_80195a54`, `fn_801995ac`, `fn_801a4300` |
| W6-D | `fn_801a494c`, `fn_801a97e0`, `fn_801ab274`, `fn_801ac20c`, `fn_801b55cc`, `player_action_value` |
| W6-E | `fn_80167468`, `fn_80197574`, `fn_80198adc`, `fn_80198e40`, `fn_801a9394`, `fn_801a9850` |

Reserve: `fn_801b38b8`, `fn_801b42ac`, `cgamematerial_apply2`,
`fn_801630b4`, `fn_80197ef4`, `fn_801a76c8`, `fn_801a9250`, `fn_801a9510`,
`fn_801b4ed4`.

## Excluded for Wave 6

- Redundant `mr` / bool materialization — locked.
- Named-constant / constant-pool class (11 units) — closed by the Wave 5
  follow-up probe; see `compiler-blockers-2026-11-11.md`.
- Frame-size cluster: `fn_801a92c8`, `fn_801ac764`, `fn_801ac7c4`,
  `fn_801991e4`, `fn_80189190`.
- Scheduling/store-order: `fn_80166f64`, `fn_801983f4`, `fn_80194550`,
  `actor_damaged`.
- Unconfirmed vtable slot: `fn_80195cac`.
