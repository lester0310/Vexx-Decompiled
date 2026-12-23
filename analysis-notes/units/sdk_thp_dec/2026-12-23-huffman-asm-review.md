# Huffman functions in assembly: to be double-checked

**Status: open review.** The project owner approved `fn_8021F4EC`, `fn_8021FB68` and `fn_80220210` as whole assembly functions on
2026-12-23, on the condition that they are documented for a later double check. When it is done, write the result and date here.

| Function | Address | Block | Asm instructions | Verified |
|---|---|---|---:|---|
| `fn_8021F4EC` | `0x8021F4EC` | Y | 415 of 415 | `verify_unit` 415/415 |
| `fn_8021FB68` | `0x8021FB68` | U | 426 of 426 | `verify_unit` 426/426 |
| `fn_80220210` | `0x80220210` | V | 426 of 426 | `verify_unit` 426/426 |

## What is certain and what is not

- **Certain:** the code and relocations equal retail. The bodies were generated from the retail disassembly, so nothing in them is a guess.
- **Certain:** retail has instructions that no C++ form we tried gives (next section).
- **Not certain: that the original was assembly from start to end.** Most of the code is ordinary integer code. The original may have been C with
  asm blocks: U and V have `clrlwi.` where Y has `andi.`, and `clrlwi.` is what the compiler gives for `symbol & 15`. An older candidate for Y was
  exact with 375 of 415 instructions in asm. The best such candidate for U still differed in 106 of 426.

## Signs of assembly

| Sign | Where (labels in the source) | C++ forms tried |
|---|---|---|
| dead load of 20, overwritten before use | Y: `L50`, `L160`, `L394`, `L4f0`. U and V: `L4c`, `L15c`, `L394`, `L4a4` | 5, never kept |
| `subfc.` whose carry is not used | Y: `L298` and `L5b8`. U: `L294` only. V: none, it has `subf.` | 9; only an artificial 64-bit subtraction gives it |
| `andi.` with 15 | Y: `L5b8` | 10, always `clrlwi` |

`lwzu`, `rlwimi`, `rlwnm`, `cntlzw` and `dcbz` prove nothing: the compiler gives them from C++ or intrinsics.

Without asm, Y has 438 instructions for retail's 415, with 4 in the right place (471 with shifts instead of `__rlwnm`). U and V were **not** built
without asm.

## What the code does

Each function reads one 8x8 block: `f(THPFileInfo* info, THPCoeff* block)`. `cnt` is the next bit of `currByte`, from 1; 33 means the word is used up.

| Step | Y | U and V |
|---|---|---|
| DC symbol: quick table, `cnt` up to 28 | entry | entry |
| DC symbol: code longer than five bits | `L50` | `L4c` |
| DC symbol near the end of the word; `cnt` 32; `cnt` 33; code over two words | `Lf4`; `L134`; `L1b0`; `L214` | `Lf0`; `L130`; `L1ac`; `L210` |
| DC difference: read the bits; from two words; sign extension | `L298`; `L2e4`; `L310` | `L294`; `L2e0`; `L30c` |
| Add to `predDC`, store coefficient 0, start of the AC loop | `L334` | `L330` |
| AC symbol, same cases as DC | `L36c`, `L394`, `L430`, `L4d0`, `L46c`, `L53c` | `L358`, `L394`, `L438`, `L478`, `L4f4`, `L558` |
| Split into run (high 4 bits) and size (low 4 bits), read the value | `L5b8`, `L5ec`, `L610` | `L5dc`, `L61c`, `L648` |
| Store through `jpegNaturalOrder` | `L630` | `L668` |
| Size 0: run 15 skips 16 coefficients, any other run ends the block | `L648` | `L680` |

**Y differs from U and V in structure:** Y keeps `cnt` and `currByte` in `r6` and `r0` over the AC loop and writes them back at `L660`. U and V load and
store them for every symbol.

**V differs from U in five instructions:** the two table variables (`vDCTab`, `vACTab`), the load and store of `predDC` (1680 for 1674), and
`subf.` for `subfc.` at `L294`.

Offsets in `THPFileInfo`: 1668, 1674, 1680 `components[0..2].predDC`; 1692 `file`; 1696 `currByte`; 1700 `cnt`.
In `THPHuffmanTab`: 0 `quick`, 32 `increment`, 64 `values`, 68 `maxCode`, 140 `valPtr`.

## Checklist

- [ ] Run the commands below again.
- [ ] Decide whether a C++ function with smaller asm blocks is worth more work, first for Y (375 of 415 is already exact).
- [ ] Look for another compiler version or C++ form that gives the dead `li`, `subfc.` and `andi.`. Only GC/1.2.5 was used for the tests above.
- [ ] Build U and V without asm and record the result.
- [ ] Test the C++ draft below against the assembly with real THP frames.

```bash
python3 tools/verify_unit.py game/sdk_thp_dec --all
```

```bash
python3 tools/asmcheck.py game/sdk_thp_dec
```

```bash
build/binutils/powerpc-eabi-objdump -dr -M broadway --disassemble=fn_8021F4EC build/GJXP51/obj/game/sdk_thp_dec.o
```

## For a port

A port must replace the three functions with C++; they run for every block of every video frame. They call nothing, use `dcbz` only to clear the block
(four cache lines, 128 bytes), and read the file as big-endian 32-bit words. This draft for Y is **not tested for correct decoding**. U and V need the
same code with their own tables and `components[1]` or `components[2]`. `ROT(x, n, b)` is `__rlwnm(x, n, b, 31)`.

```cpp
static inline s32 DecodeSymbol(THPFileInfo* info, THPHuffmanTab* tab) {
    u32 cnt = info->cnt;
    u32 currByte = info->currByte;
    s32 length, code, symbol, limit;
    s32* maxCode;
    if ((s32)cnt <= 28) {
        code = ROT(currByte, cnt + 4, 27);
        symbol = tab->quick[code];
        if (symbol != 255) {
            info->cnt = cnt + tab->increment[code];
            return symbol;
        }
        cnt += 5;
        length = 5;
        maxCode = &tab->maxCode[5];
        do {
            code <<= 1;
            if (cnt == 33) {
                info->file += 4;
                currByte = *(u32*)info->file;
                info->currByte = currByte;
                code |= currByte >> 31;
                cnt = 1;
            } else {
                code |= ROT(currByte, cnt, 31);
            }
            cnt++;
            limit = *++maxCode;
            length++;
        } while (code > limit);
        info->cnt = cnt;
        return tab->values[tab->valPtr[length] + code];
    }
    if (cnt == 33) {
        info->file += 4;
        currByte = *(u32*)info->file;
        info->currByte = currByte;
        code = currByte >> 27;
        symbol = tab->quick[code];
        if (symbol != 255) {
            info->cnt = tab->increment[code] + 1;
            return symbol;
        }
        length = 5;
        do {
            code = currByte >> (31 - length);
            length++;
        } while (code > tab->maxCode[length]);
        info->cnt = length + 1;
        return tab->values[tab->valPtr[length] + code];
    }
    code = ROT(currByte, cnt + 4, 27);
    if (cnt == 32) {
        info->file += 4;
        currByte = *(u32*)info->file;
        info->currByte = currByte;
        code = (code & 16) | (currByte >> 28);
        symbol = tab->quick[code];
        info->cnt = tab->increment[code];
        if (symbol != 255)
            return symbol;
        currByte = ((u32)code << 27) | ((currByte >> 1) & 0x7FFFFFFF);
        length = 5;
        maxCode = &tab->maxCode[5];
        do {
            code = currByte >> (31 - length);
            length++;
        } while (code > *++maxCode);
        info->cnt = length;
        return tab->values[tab->valPtr[length] + code];
    }
    symbol = tab->quick[code];
    if (symbol != 255 && (s32)(cnt + tab->increment[code]) <= 33) {
        info->cnt = cnt + tab->increment[code];
        return symbol;
    }
    code = currByte & ~(-1 << (33 - cnt));
    length = 33 - cnt;
    maxCode = &tab->maxCode[length];
    info->file += 4;
    currByte = *(u32*)info->file;
    info->currByte = currByte;
    code = (code << 1) | (currByte >> 31);
    limit = *++maxCode;
    length++;
    cnt = 2;
    while (code > limit) {
        code = (code << 1) + ROT(currByte, cnt, 31);
        length++;
        limit = *++maxCode;
        cnt++;
    }
    info->cnt = cnt;
    return tab->values[tab->valPtr[length] + code];
}

static inline s32 Receive(THPFileInfo* info, s32 bits) {
    u32 cnt = info->cnt;
    u32 currByte = info->currByte;
    s32 left = 33 - cnt;
    s32 value;
    if (bits > left) {
        value = currByte << (cnt - 1);
        info->file += 4;
        currByte = *(u32*)info->file;
        info->currByte = currByte;
        value = (u32)(value + (currByte >> left)) >> (32 - bits);
        info->cnt = bits - left + 1;
    } else {
        info->cnt = cnt + bits;
        value = (currByte << (cnt - 1)) >> (32 - bits);
    }
    if (__cntlzw(value) > 32 - bits)
        value += (-1 << bits) + 1;
    return value;
}
void fn_8021F4EC(THPFileInfo* info, THPCoeff* block) {
    s32 value, k, symbol;
    __dcbz(block, 0);
    value = DecodeSymbol(info, yDCTab);
    __dcbz(block, 32);
    __dcbz(block, 64);
    if (value)
        value = Receive(info, value);
    __dcbz(block, 96);
    block[0] = info->components[0].predDC += value;
    for (k = 1; k < 64; k++) {
        symbol = DecodeSymbol(info, yACTab);
        s32 bits = symbol & 15;
        symbol >>= 4;
        if (bits) {
            k += symbol;
            block[jpegNaturalOrder[k]] = Receive(info, bits);
        } else {
            if (symbol != 15)
                break;
            k += 15;
        }
    }
}
```
