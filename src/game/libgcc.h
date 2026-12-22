/* Copyright (C) 1989, 92-98, 1999 Free Software Foundation, Inc.

This file is part of GNU CC.

GNU CC is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2, or (at your option)
any later version.

GNU CC is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with GNU CC; see the file COPYING.  If not, write to
the Free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.  */

/* As a special exception, if you link this library with other files,
   some of which are compiled with GCC, to produce an executable,
   this library does not by itself cause the resulting executable
   to be covered by the GNU General Public License.
   This exception does not however invalidate any other reasons why
   the executable file might be covered by the GNU General Public License.  */

/* Shared declarations of the libgcc units, from GCC 2.95.3's libgcc2.c as SN Systems published it.
   See analysis-notes/sessions/2026-12-22-older-library-compiler.md. */
#ifndef GAME_LIBGCC_H
#define GAME_LIBGCC_H

/* The library names, given as the symbols the project uses. */
#define __ashldi3             fn_8003E394
#define __ashrdi3             fn_8003E3D4
#define __divdi3              fn_8003E414
#define __lshrdi3             fn_8003EA00
#define __moddi3              fn_8003EA40
#define __udivdi3             fn_8003EF84
#define __umoddi3             fn_8003F49C
#define __do_global_ctors     fn_8003E2D0
#define __main                fn_8003E360

#define BITS_PER_UNIT 8

typedef unsigned int UQItype	__attribute__ ((mode (QI)));
typedef 	 int SItype	__attribute__ ((mode (SI)));
typedef unsigned int USItype	__attribute__ ((mode (SI)));
typedef		 int DItype	__attribute__ ((mode (DI)));
typedef unsigned int UDItype	__attribute__ ((mode (DI)));

typedef 	float SFtype	__attribute__ ((mode (SF)));
typedef		float DFtype	__attribute__ ((mode (DF)));

typedef int word_type	__attribute__ ((mode (__word__)));

#define SI_TYPE_SIZE (sizeof (SItype) * BITS_PER_UNIT)

/* The two halves of a DItype. */
struct DIstruct {SItype high, low;};

typedef union
{
  struct DIstruct s;
  DItype ll;
} DIunion;

#endif
