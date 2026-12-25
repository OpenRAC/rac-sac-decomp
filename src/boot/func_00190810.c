/* func_00190810 -- 108 bytes.
 *
 * A function of the boot executable at 0x00190810; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns ten to the power of a whole number. Powers below 24 come from a table,
 * larger ones are multiplied up from 1.
 *
 * Follows _mprec_log10 of newlib/libc/stdlib/mprec.c, whose notice is kept below.
 * This is not an unchanged vendor file.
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

extern const double D_00205418[]; /* the powers of ten from 0 to 23 */

double func_00190810(int dig)
{
    double v = 1.0;

    if (dig < 24)
        return D_00205418[dig];
    while (dig > 0) {
        v *= 10;
        dig--;
    }
    return v;
}
