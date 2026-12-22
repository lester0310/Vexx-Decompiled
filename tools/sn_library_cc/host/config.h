/* Host configuration for macOS and Linux, 64-bit. Replaces SN's Windows one.
   The compiler was a 32-bit program: its "wide" integers must stay 32 bits, or constants fold differently.  */
#define HOST_BITS_PER_WIDE_INT 32
#define HOST_WIDE_INT int
#include "auto-host.h"
#include "gansidecl.h"
#include "i386/xm-linux.h"
#include "hwint.h"
#ifndef POSIX
#define POSIX
#endif
#ifndef BSTRING
#define BSTRING
#endif
