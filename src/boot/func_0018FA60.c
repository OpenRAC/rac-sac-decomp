/* func_0018FA60 -- 308 bytes.
 *
 * A function of the boot executable at 0x0018FA60; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts a string of decimal digits to a big integer: the smallest fitting
 * block is taken, the value of the first nine digits is stored, and every
 * further digit is multiplied in. The decimal point is skipped. It follows
 * s2b of newlib libc/stdlib/mprec.c, by David M. Gay.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/_s2b.c.
 */

struct _reent;

typedef struct _Bigint {
  struct _Bigint *_next;
  int _k;
  int _maxwds;
  int _sign;
  int _wds;
  unsigned int _x[1];
} Bigint;

extern Bigint *func_0018F878 (struct _reent *, int);
extern Bigint *func_0018F958 (struct _reent *, Bigint *, int, int);

Bigint *
func_0018FA60 (struct _reent *ptr, const char *s, int nd0, int nd, unsigned int y)
{
  Bigint *b;
  int i, k;
  int x, y9;

  x = (nd + 8) / 9;
  for (k = 0, y9 = 1; x > y9; y9 <<= 1, k++)
    ;
  b = func_0018F878 (ptr, k);
  b->_x[0] = y;
  b->_wds = 1;
  i = 9;
  if (9 < nd0)
    {
      s += 9;
      do
	b = func_0018F958 (ptr, b, 10, *s++ - '0');
      while (++i < nd0);
      s++;
    }
  else
    s += 10;
  for (; i < nd; i++)
    b = func_0018F958 (ptr, b, 10, *s++ - '0');
  return b;
}

/* Upstream permission notice (also indexed in THIRD_PARTY_NOTICES.md): */
/****************************************************************
 *
 * The author of this software is David M. Gay.
 *
 * Copyright (c) 1991 by AT&T.
 *
 * Permission to use, copy, modify, and distribute this software for any
 * purpose without fee is hereby granted, provided that this entire notice
 * is included in all copies of any software which is or includes a copy
 * or modification of this software and in all copies of the supporting
 * documentation for such software.
 *
 * THIS SOFTWARE IS BEING PROVIDED "AS IS", WITHOUT ANY EXPRESS OR IMPLIED
 * WARRANTY. IN PARTICULAR, NEITHER THE AUTHOR NOR AT&T MAKES ANY
 * REPRESENTATION OR WARRANTY OF ANY KIND CONCERNING THE MERCHANTABILITY
 * OF THIS SOFTWARE OR ITS FITNESS FOR ANY PARTICULAR PURPOSE.
 *
 ***************************************************************/
