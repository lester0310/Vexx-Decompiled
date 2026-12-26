// Vexx (GJXP51) - C runtime: errno
// Owns .sbss 0x80320830-0x80320834. A C file, because it is C in the library (newlib). In C, a variable without a value is a
// common symbol, and the linker puts those behind all other small variables; retail has it there.
int lbl_80320830;  // errno
