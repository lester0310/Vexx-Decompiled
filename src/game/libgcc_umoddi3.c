/* __umoddi3: __umoddi3. From GCC 2.95.3, libgcc2.c (L_umoddi3); licence in libgcc.h. */

#include "libgcc_divide.h"

// Name from the official library, identified by use; not in the PS2 symbols.
UDItype
__umoddi3 (UDItype u, UDItype v)
{
  UDItype w;

  (void) __udivmoddi4 (u, v, &w);

  return w;
}
