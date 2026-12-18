# Pitch and turn in fn_8016f868

Commit `0a7c92f` passed strict verification at 279/279. The rebuilt DOL passed the retail SHA-1 check, asmcheck found zero assembly instructions and the dashboard was regenerated.

The second rotation starts at stack offset 24. Passing it through an inline BuildAngles wrapper keeps the address out of r30. Loading the pitch bounds, input and conversion factors separately gives ProDG the retail load order. A single-pass loop around the subtraction places it before the argument move for fn_80196C08.

The branch at 0x1D8 jumps to the store at 0x1F4. Both input paths write the turn value, including zero when the stick is centered. Assign the temporary in each path and reload the limit after the join. This preserves both references to lbl_8027A20C without adding a literal.

The branch at 0x304 joins the fallback at 0x364. An else attached to the outer test incorrectly skipped fn_80178A20 when the inner time check failed. The strict verifier caught both target differences.

The object uses the same SetAnimationMultiplier spelling fixup as fn_8016c50c. The full rebuild verified that the link resolves to CActor::SetAnimationMultiplier.
