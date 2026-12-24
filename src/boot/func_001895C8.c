/* func_001895C8 -- 44 bytes.
 *
 * A function of the boot executable at 0x001895C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts a string to a double with func_001886D0 and the current library
 * state. It follows newlib libc/stdlib/strtod.c, by David M. Gay, whose notice
 * is below.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/strtod.c.
 */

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
 * WARRANTY.  IN PARTICULAR, NEITHER THE AUTHOR NOR AT&T MAKES ANY
 * REPRESENTATION OR WARRANTY OF ANY KIND CONCERNING THE MERCHANTABILITY
 * OF THIS SOFTWARE OR ITS FITNESS FOR ANY PARTICULAR PURPOSE.
 *
 ***************************************************************/

struct _reent;

extern struct _reent *D_001CF8E4;
extern double func_001886D0(struct _reent *ptr, const char *str, char **endptr);

double func_001895C8(const char *str, char **endptr) {
    return func_001886D0(D_001CF8E4, str, endptr);
}
