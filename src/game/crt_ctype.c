// Vexx (GJXP51) - C runtime: the kinds of the characters (newlib's ctype_.c)
// Owns .rodata 0x80258EE0-0x80259008. The file name is INFERRED from newlib.
#define _U 1     // capital letter
#define _L 2     // small letter
#define _N 4     // digit
#define _S 8     // white space
#define _P 16    // punctuation
#define _C 32    // control character
#define _X 64    // hexadecimal digit
#define _B 128   // blank

// The first entry is for EOF (-1); the characters from 128 on have no kind.
const char _ctype_[1 + 256] = {
    0,
    _C, _C, _C, _C, _C, _C, _C, _C,
    _C, _C | _S, _C | _S, _C | _S, _C | _S, _C | _S, _C, _C,
    _C, _C, _C, _C, _C, _C, _C, _C,
    _C, _C, _C, _C, _C, _C, _C, _C,
    _S | _B, _P, _P, _P, _P, _P, _P, _P,
    _P, _P, _P, _P, _P, _P, _P, _P,
    _N, _N, _N, _N, _N, _N, _N, _N,
    _N, _N, _P, _P, _P, _P, _P, _P,
    _P, _U | _X, _U | _X, _U | _X, _U | _X, _U | _X, _U | _X, _U,
    _U, _U, _U, _U, _U, _U, _U, _U,
    _U, _U, _U, _U, _U, _U, _U, _U,
    _U, _U, _U, _P, _P, _P, _P, _P,
    _P, _L | _X, _L | _X, _L | _X, _L | _X, _L | _X, _L | _X, _L,
    _L, _L, _L, _L, _L, _L, _L, _L,
    _L, _L, _L, _L, _L, _L, _L, _L,
    _L, _L, _L, _P, _P, _P, _P, _C,
};

// INFERRED: nothing reads these. They stand between this file and libgcc; the two numbers (2 to the power of -32 and 31) fit conversions of libgcc that the original
// linker removed.
const int lbl_80258FE8[4] __attribute__((aligned(8))) = {0, 0, 0, 0};
const double lbl_80258FF8 = 2.3283064365386962890625e-10;
const double lbl_80259000 = 2147483648.0;
