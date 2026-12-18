# Direction copy in fn_801ad754

Commit ab564d7 passed full verification at 219/219 instructions, with zero assembly and the retail DOL SHA-1. The report and dashboard were regenerated.

The direction is copied into a temporary for a dot product. When the dot product is nonzero, the temporary is copied back before interpolation. Writing just Y and Z on the return path gave 217/219 with r11 in the earlier X load and store. Restoring X as well gave r6 in both places. ProDG removed the redundant X store on the return path. The resulting machine code still contains only the Y and Z transfers there.

The zero used in both comparisons is read from the same constant after the optional direction override. Reusing the earlier initializer directly lost the f30 copy.
