# Actor vector and initializer results

## fn_801b63fc

Commit ba6c98f passed 141/141 instructions, zero assembly, and the retail DOL SHA-1. A pointer to the stack vector preserves the Y and Z reloads. Copying the position pointer after the subtractions keeps both component loads on r30 while r28 retains the position for the later call. Reusing the scalar pointer for the threshold permits the address setup before the call and the load afterward.

## fn_801ae968

The 288-byte source build verifies 61/72 with the first mismatch at 0x44. The previous saved candidate matched 60/72. A shared integer zero, a volatile read of the first fill value, and a volatile write at 0x594 restore the size and improve the store order. The remaining differences involve the first three float loads, the flag store, and the placement of the stack fill value. The unit remains NonMatching.
