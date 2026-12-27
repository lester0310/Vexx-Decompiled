// Vexx (GJXP51) - C runtime: pure virtual handler and exception context
// Range: 0x80153F40 - 0x8015402C (236 bytes, 5 functions)
// A C unit, because it is C in the library: the C++ front end has no built-in memset.
// From GCC 2.95.3, libgcc2.c (L_pure and L_eh), as SN published it; licence in libgcc.h. The linker removed the other
// functions of L_eh. Unlike the libgcc_* units, this code matches with the stock compiler. The library was built with
// small data; the section attributes give the same addressing under -G0.

#define SMALL_DATA __attribute__((section(".sdata")))
#define SMALL_BSS __attribute__((section(".sbss")))

void abort(void) __attribute__((__noreturn__));  // abort
void* memset(void*, int, unsigned int);

// From eh-common.h.
typedef struct eh_context {
    void* handler_label;
    void** dynamic_handler_chain;
    void* info;         // language dependent part
    void* table_index;  // address of the exception table entry to rethrow from
} eh_context;

void __default_terminate(void) __attribute__((__noreturn__));
void __terminate(void);
eh_context* eh_context_initialize(void);
eh_context* eh_context_static(void);

// 0x80153F40 (32 bytes): __pure_virtual, the virtual table entry of a pure virtual function
// Name from the official library, identified by use; not in the PS2 symbols.
void __pure_virtual(void) { __terminate(); }

// 0x80153F60 (16 bytes): __default_terminate
// Name from the official library, identified by use; not in the PS2 symbols.
void __default_terminate(void) { abort(); }

// __terminate_func
void (*lbl_80320268)(void) SMALL_DATA = __default_terminate;

// 0x80153F70 (40 bytes): __terminate
// Name from the official library, identified by use; not in the PS2 symbols.
void __terminate(void) { (*lbl_80320268)(); }

// get_eh_context: returns the current exception context
eh_context* (*lbl_8032026C)(void) SMALL_DATA = &eh_context_initialize;

// 0x80153F98 (48 bytes): eh_context_initialize. Called once: it replaces itself in the function pointer.
// Name from the official library, identified by use; not in the PS2 symbols.
eh_context* eh_context_initialize(void) {
    lbl_8032026C = &eh_context_static;
    return (*lbl_8032026C)();
}

// 0x80153FC8 (100 bytes): eh_context_static
// Name from the official library, identified by use; not in the PS2 symbols.
eh_context* eh_context_static(void) {
    static eh_context eh;
    static int initialized SMALL_BSS;
    static void* top_elt[2] SMALL_BSS;
    if (!initialized) {
        initialized = 1;
        memset(&eh, 0, sizeof eh);
        eh.dynamic_handler_chain = top_elt;
    }
    return &eh;
}

// INFERRED: nothing reads it; retail leaves room for it here
int lbl_803206D8[2] SMALL_BSS;
