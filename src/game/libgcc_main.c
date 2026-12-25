/* __do_global_ctors: __do_global_ctors, __main: __main. From GCC 2.95.3, libgcc2.c (L__main); licence in libgcc.h. */

#include "libgcc.h"

typedef void (*func_ptr) (void);

/* The constructors: a count (or -1 for "not known"), the functions, then zero. */
extern func_ptr lbl_80256F40[];

/* Run all the global constructors on entry to the program.  */
// Name from the official library, identified by use; not in the PS2 symbols.
void
__do_global_ctors ()
{
  unsigned long nptrs = (unsigned long) lbl_80256F40[0];
  unsigned i;

  if (nptrs == (unsigned long)-1)
    for (nptrs = 0; lbl_80256F40[nptrs + 1] != 0; nptrs++);
  for (i = nptrs; i >= 1; i--)
    lbl_80256F40[i] ();
}

/* Called automatically at the start of `main'.  */
// Name from the official library, identified by use; not in the PS2 symbols.
void
__main ()
{
  /* Support recursive calls to `main': run initializers just once.  */
  static int initialized;

  if (! initialized)
    {
      initialized = 1;
      __do_global_ctors ();
    }
}
