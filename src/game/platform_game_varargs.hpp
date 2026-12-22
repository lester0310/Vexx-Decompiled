#ifndef PLATFORM_GAME_VARARGS_HPP
#define PLATFORM_GAME_VARARGS_HPP

// System V PowerPC variable-argument state, shared by both compilers.
struct PlatformVaState {
    unsigned char gpr;
    unsigned char fpr;
    char* overflow;
    char* saved;
};
typedef PlatformVaState PlatformVaList[1];

#ifdef __MWERKS__
#define platform_va_start(list, last) ((void)(last), __builtin_va_info(&(list)))
#else
#define platform_va_start(list, last) \
    ((void)__builtin_next_arg(last), (list)[0] = *(PlatformVaState*)__builtin_saveregs())
#endif
#define platform_va_end(list) ((void)0)

#endif
