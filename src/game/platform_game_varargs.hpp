#ifndef PLATFORM_GAME_VARARGS_HPP
#define PLATFORM_GAME_VARARGS_HPP

// System V PowerPC variable-argument state used by the SN compiler.
struct PlatformVaState {
    unsigned char gpr;
    unsigned char fpr;
    char* overflow;
    char* saved;
};
typedef PlatformVaState PlatformVaList[1];

#define platform_va_start(list, last) \
    ((void)__builtin_next_arg(last), (list)[0] = *(PlatformVaState*)__builtin_saveregs())
#define platform_va_end(list) ((void)0)

#endif
