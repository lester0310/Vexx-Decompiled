// Runtime functions under CodeWarrior's names (0x800048A0 - 0x80004904)
//
// SN Systems library code (libsn), not game code. CodeWarrior-built code (the Dolphin SDK) calls these for float
// conversion and 64-bit maths. SN's versions convert the number here, or jump into libgcc.
//
// ASM EXCEPTION (docs/asm-exceptions.md): the original is one assembly file. A port does not need it: the comment on
// each function gives the C++ meaning.

extern "C" {

extern const double lbl_80257100 = 0.0; // INFERRED: nothing reads it, and that it is a number is a guess (8 bytes of 0)
extern const double lbl_80257108 = 2147483648.0; // 2^31

}

// 0x800048A0, __cvt_fp2unsigned: return (unsigned int)value;
// fctiwz converts to a signed number, so 2^31 is subtracted from larger values first and the top bit is set after.
// Name from the official library, identified by use; not in the PS2 symbols.
asm(
    ".text\n"
    ".align 2\n"
    ".globl __cvt_fp2unsigned\n"
    ".type __cvt_fp2unsigned,@function\n"
    "__cvt_fp2unsigned:\n"
    "stwu 1,-16(1)\n"
    "lis 9,lbl_80257108@ha\n"
    "addi 9,9,lbl_80257108@l\n"
    "lfd 0,0(9)\n"
    "fcmpu 0,1,0\n"
    "cror 3,2,1\n"
    "bc 12,3,.Lcvt_large\n"
    "fctiwz 0,1\n"
    "stfd 0,8(1)\n"
    "lwz 3,12(1)\n"
    "b .Lcvt_done\n"
    ".Lcvt_large:\n"
    "fsub 0,1,0\n"
    "fctiwz 13,0\n"
    "stfd 13,8(1)\n"
    "lwz 3,12(1)\n"
    "xoris 3,3,0x8000\n"
    ".Lcvt_done:\n"
    "addi 1,1,16\n"
    "blr\n"
    ".size __cvt_fp2unsigned,.-__cvt_fp2unsigned\n"
);

// 0x800048E8, __shr2u: unsigned 64-bit value >> shift (libgcc __lshrdi3)
// Name from the official library, identified by use; not in the PS2 symbols.
asm(
    ".globl __shr2u\n"
    ".type __shr2u,@function\n"
    "__shr2u:\n"
    "b __lshrdi3\n"
    ".size __shr2u,.-__shr2u\n"
);

// 0x800048EC, __div2i: signed 64-bit a / b (libgcc __divdi3)
// Name from the official library, identified by use; not in the PS2 symbols.
asm(
    ".globl __div2i\n"
    ".type __div2i,@function\n"
    "__div2i:\n"
    "b __divdi3\n"
    ".size __div2i,.-__div2i\n"
);

// 0x800048F0, __shl2i: 64-bit value << shift (libgcc __ashldi3)
// Name from the official library, identified by use; not in the PS2 symbols.
asm(
    ".globl __shl2i\n"
    ".type __shl2i,@function\n"
    "__shl2i:\n"
    "b __ashldi3\n"
    ".size __shl2i,.-__shl2i\n"
);

// 0x800048F4, __mod2i: signed 64-bit a % b (libgcc __moddi3)
// Name from the official library, identified by use; not in the PS2 symbols.
asm(
    ".globl __mod2i\n"
    ".type __mod2i,@function\n"
    "__mod2i:\n"
    "b __moddi3\n"
    ".size __mod2i,.-__mod2i\n"
);

// 0x800048F8, __shr2i: signed 64-bit value >> shift (libgcc __ashrdi3)
// Name from the official library, identified by use; not in the PS2 symbols.
asm(
    ".globl __shr2i\n"
    ".type __shr2i,@function\n"
    "__shr2i:\n"
    "b __ashrdi3\n"
    ".size __shr2i,.-__shr2i\n"
);

// 0x800048FC, __div2u: unsigned 64-bit a / b (libgcc __udivdi3)
// Name from the official library, identified by use; not in the PS2 symbols.
asm(
    ".globl __div2u\n"
    ".type __div2u,@function\n"
    "__div2u:\n"
    "b __udivdi3\n"
    ".size __div2u,.-__div2u\n"
);

// 0x80004900, __mod2u: unsigned 64-bit a % b (libgcc __umoddi3)
// Name from the official library, identified by use; not in the PS2 symbols.
asm(
    ".globl __mod2u\n"
    ".type __mod2u,@function\n"
    "__mod2u:\n"
    "b __umoddi3\n"
    ".size __mod2u,.-__mod2u\n"
);
