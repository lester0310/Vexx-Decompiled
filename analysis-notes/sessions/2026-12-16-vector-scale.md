# Vector scaling matches, December 16, 2026

Both units passed strict instruction and relocation verification, zero-assembly checks and the linked retail DOL SHA-1 check.

## fn_801ba544 (128/128, bbd08c4)

Keep the direction vector in the outer scope. Access X directly, compute Y and Z through the vector pointer and store both products together. Taking the addresses of zero, 3.5 and 10 before normalization lets the call setup reuse r9 for all three loads. This closed the last seven instruction differences.

## fn_801b6630 (115/115, 3e1a6eb)

Take the scale and upper random bound addresses before the normalization branch. Use the scale pointer for multiplication and the upper bound symbol directly in the random call. With the scale pointer alone the trial matched 105/115. Passing the bound via the pointer moved the f2 load early and matched 112/115. Keeping the address declaration but passing the symbol directly matched 115/115. The address expression generates no extra instructions. Simplifying the angle temporary changed the branch sequence.
