// Vexx (GJXP51) - SN Systems start-up code (0x80003100 - 0x800032A0): the first code that runs
//
// SN Systems library code (libsn), not game code. The file name is INFERRED.
//
// ASM EXCEPTION (docs/asm-exceptions.md): the original is hand-written assembly. It sets the stack pointer, the bases of the small data (r2, r13) and
// the machine state register, for which there is no C++. A port leaves this file out: its own C runtime starts the program and calls main.

extern "C" {

int read(int file, void* buffer, int size);
void __mod2i();
void* sbrk(int size);

char lbl_8028B1A0[] = "Waiting for SN Debugger...\n";

// Nothing reads these. INFERRED: they make the linker keep the three library functions (the last three words are 0)
extern void* const lbl_8028B1C0[6] __attribute__((section(".data"), aligned(8))) = {(void*)read, (void*)__mod2i, (void*)sbrk, 0, 0, 0};

// The functions that `exit` calls, up to a 0. The list is empty.
void (*lbl_8028B1D8[2])(void) = {0, 0};

}

// 0x80003100, __start: set up the registers, connect to the debugger if there is one, start the operating system and call main.
//
//     __init_hardware();
//     memset(...);  // twice, meant to clear .bss and .sbss
//     *(int*)0x80000044 = 0;
//     debugger = the boot data (address at 0x800000F4) has 2 or more at offset 12;
//     if (debugger) SNDebugInit(kind);
//     argc, argv = InitArgumentsFromBI2();
//     DBInit(); OSInit();
//     if (debugger) { OSReport("Waiting for SN Debugger..."); continue below in single-step mode, which gives control to the debugger; }
//     exit(main(argc, argv));
//
// Bug of the original: the arguments of both memset calls are one register too far (r4, r5, r6 for r3, r4, r5). The size is 0 then, and nothing is cleared.
asm(
    ".section .init,\"ax\"\n"
    ".align 2\n"
    ".globl __start\n"
    ".type __start,@function\n"
    "__start:\n"
    "lis 1,_stack_addr@h\n"
    "ori 1,1,_stack_addr@l\n"
    "lis 2,_SDA2_BASE_@h\n"
    "ori 2,2,_SDA2_BASE_@l\n"
    "lis 13,_SDA_BASE_@h\n"
    "ori 13,13,_SDA_BASE_@l\n"
    "bl __init_hardware\n"
    "li 0,-1\n"
    "stwu 1,-8(1)\n"
    "stw 0,4(1)\n"
    "stw 0,0(1)\n"
    "lis 4,lbl_802D34C0@ha\n"
    "addi 4,4,lbl_802D34C0@l\n"
    "li 5,0\n"
    "lis 6,_e_bss@ha\n"
    "addi 6,6,_e_bss@l\n"
    "subf 6,4,6\n"
    "bl memset\n"
    "lis 4,lbl_80320280@ha\n"
    "addi 4,4,lbl_80320280@l\n"
    "li 5,0\n"
    "lis 6,_stack_end@ha\n"
    "addi 6,6,_stack_end@l\n"
    "subf 6,4,6\n"
    "bl memset\n"
    "li 4,0\n"
    "lis 5,0x8000\n"
    "stw 4,0x44(5)\n"
    "li 29,0\n"
    "lis 6,0x8000\n"
    "addi 6,6,0xF4\n"
    "lwz 6,0(6)\n"
    "cmpwi 6,0\n"
    "beq .Lstart_nodebugger\n"
    "lwz 3,0xC(6)\n"
    "cmplwi 3,2\n"
    "blt .Lstart_nodebugger\n"
    "bl SNDebugInit\n"
    "li 29,1\n"
    ".Lstart_nodebugger:\n"
    "bl InitArgumentsFromBI2\n"
    "mr 30,3\n"
    "mr 31,4\n"
    "bl DBInit\n"
    "bl OSInit\n"
    "cmpwi 29,0\n"
    "beq .Lstart_main\n"
    "lis 3,lbl_8028B1A0@h\n"
    "ori 3,3,lbl_8028B1A0@l\n"
    "bl OSReport\n"
    "mfmsr 5\n"
    "ori 4,5,0x8000\n"
    "xori 4,4,0x8000\n"
    "mtmsr 4\n"
    "sync\n"
    "ori 5,5,0x200\n"
    "mtspr 27,5\n"
    "lis 4,.Lstart_main@h\n"
    "ori 4,4,.Lstart_main@l\n"
    "mtspr 26,4\n"
    "rfi\n"
    ".Lstart_main:\n"
    "mr 3,30\n"
    "mr 4,31\n"
    "bl main\n"
    "b exit\n"
    ".size __start,.-__start\n"
);

// 0x80003200, InitArgumentsFromBI2: the arguments of main from the boot data. Returns argc in r3 and argv in r4, 0 and 0 when there are none.
// It turns the offsets in argv into addresses and lowers the end of the free memory (0x80000034) to argv.
// Name INFERRED (not recovered): describes what the code does.
asm(
    ".globl InitArgumentsFromBI2\n"
    ".type InitArgumentsFromBI2,@function\n"
    "InitArgumentsFromBI2:\n"
    "lis 6,0x8000\n"
    "addi 6,6,0xF4\n"
    "lwz 5,0(6)\n"
    "cmpwi 5,0\n"
    "bne .Largs_found\n"
    ".Largs_none:\n"
    "li 3,0\n"
    "li 4,0\n"
    "blr\n"
    ".Largs_found:\n"
    "lwz 6,8(5)\n"
    "cmpwi 6,0\n"
    "beq .Largs_none\n"
    "add 6,5,6\n"
    "lwz 3,0(6)\n"
    "cmpwi 3,0\n"
    "beq .Largs_none\n"
    "addi 4,6,4\n"
    "mtctr 3\n"
    ".Largs_loop:\n"
    "addi 6,6,4\n"
    "lwz 7,0(6)\n"
    "add 7,7,5\n"
    "stw 7,0(6)\n"
    "bdnz .Largs_loop\n"
    "lis 5,0x8000\n"
    "addi 5,5,0x34\n"
    "rlwinm 7,4,0,0,26\n"
    "stw 7,0(5)\n"
    "blr\n"
    ".size InitArgumentsFromBI2,.-InitArgumentsFromBI2\n"
);

// 0x8000326C, __init_hardware: turn on floating point, then the paired singles and the caches
// Name from the official library, identified by use; not in the PS2 symbols.
asm(
    ".globl __init_hardware\n"
    ".type __init_hardware,@function\n"
    "__init_hardware:\n"
    "mfmsr 0\n"
    "ori 0,0,0x2000\n"
    "mtmsr 0\n"
    "mflr 31\n"
    "bl __OSPSInit\n"
    "bl __OSCacheInit\n"
    "mtlr 31\n"
    "blr\n"
    ".size __init_hardware,.-__init_hardware\n"
    ".align 5\n"  // .text starts at a multiple of 32
    ".text\n"
);
