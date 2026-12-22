/* fn_8003EF84: __udivdi3. From GCC 2.95.3, libgcc2.c (L_udivdi3); licence in libgcc.h. */

#include "libgcc_divide.h"

UDItype
__udivdi3 (UDItype n, UDItype d)
{
  return __udivmoddi4 (n, d, (UDItype *) 0);
}
