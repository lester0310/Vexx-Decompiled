# StartTimer promotion

Commit ef22134 matches all 88 instructions of CVexxCountdownLinkEvent::StartTimer under stock ProDG. The assembly check counted zero instructions and the linked DOL passed the retail SHA-1 check.

The working copy already returned the actor and extracted bit 1. An explicit if/else restored the direction branch, two floats of padding restored the 48-byte frame, and a while loop over the actor fields reproduced the initial test and repeated decrement.

The remaining 86/88 build moved f31 to f2 before setting r5. Passing the direction immediately after the actor pointer in the declaration and call of fn_801E6F30 restored the retail order. The parameter names and original source signature remain inferred.
