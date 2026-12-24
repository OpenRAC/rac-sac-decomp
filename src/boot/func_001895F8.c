/* func_001895F8 -- 36 bytes.
 *
 * A function of the boot executable at 0x001895F8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts a string to a float: converts it to a double with func_001895C8 and
 * rounds the result to single precision with func_00114C20. It follows the
 * float wrapper of newlib libc/stdlib/strtod.c, by David M. Gay, whose notice is
 * below.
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

extern double func_001895C8(const char *str, char **endptr);
extern float func_00114C20(double value);

float func_001895F8(const char *str, char **endptr)
{
    return func_00114C20(func_001895C8(str, endptr));
}
