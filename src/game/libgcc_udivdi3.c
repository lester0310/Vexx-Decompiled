/* __udivdi3: __udivdi3. From GCC 2.95.3, libgcc2.c (L_udivdi3); licence in libgcc.h. */

#include "libgcc_divide.h"

// Name from the official library, identified by use; not in the PS2 symbols.
UDItype
__udivdi3 (UDItype n, UDItype d)
{
  return __udivmoddi4 (n, d, (UDItype *) 0);
}
