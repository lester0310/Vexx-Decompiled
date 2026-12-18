# Timer resets and candidate selection, December 14, 2026

## fn_801b0d64 · 94/94 · 2f7078d

The [80/94 version](../units/fn_801B0D64/2026-12-12-near-match.md) put the three arguments to max at stack offsets 16, 20 and 24. Removing the separate padding shrank the frame to 56 bytes. Expanding the resets in the caller and using the first three elements of one five-float array kept the 64-byte frame and moved those arguments to offsets 8, 12 and 16. The last two words are padding.

Volatile writes keep each duration store ahead of the corresponding stack write. That reached 92/94. Declaring the ignored link result as int, following fn_8016ec40, restored the order of the r4 and r3 argument moves. This is a scheduling choice. The caller does not establish the original return type.

## fn_8019fe00 · 97/97 · 59553f1

Explicit position pointers at offset 72 and three scalar differences before the vector stores reproduce the opening calculation. The squared length sums Y and X before adding Z. The negated less-than test follows the retail branch on unordered inputs as well. Initializing the index before the best pointer and loading the candidate separately inside each branch left two reversed indexed loads at 95/97.

After each angle call, reloading the winning pointer through a six-entry array member emits the base register first. Reading through the raw pointer before each call retains the opposite order.

## Verification

Both units passed relocation-aware verification and asmcheck with zero assembly instructions. Each linked DOL passed retail SHA-1 `8b48e23a123a4a5509f5ee924bda11bfc780b76e`. The report and dashboard were regenerated after each promotion.
