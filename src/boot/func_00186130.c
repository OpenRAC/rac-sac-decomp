/* func_00186130 -- 148 bytes.
 *
 * A function of the boot executable at 0x00186130; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls a function for every open stream of a reentrancy record and returns
 * the combined results. The retail code also tests the address of the first
 * block, which is a member of the record and is never null.
 *
 * Follows newlib/libc/stdio/fwalk.c of newlib, whose notice is kept below. This is
 * not an unchanged vendor file.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/_fwalk.c.
 */

/*
 * Copyright (c) 1990 The Regents of the University of California.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms are permitted
 * provided that the above copyright notice and this paragraph are
 * duplicated in all such forms and that any documentation,
 * advertising materials, and other materials related to such
 * distribution and use acknowledge that the software was developed
 * by the University of California, Berkeley.  The name of the
 * University may not be used to endorse or promote products derived
 * from this software without specific prior written permission.
 * THIS SOFTWARE IS PROVIDED ``AS IS'' AND WITHOUT ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, WITHOUT LIMITATION, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
 */

struct _FILE {
    unsigned char pad_0[0xC];
    short _flags;                 /* 0x0C */
    unsigned char pad_e[0x4A];
};

struct _glue {
    struct _glue *_next;          /* 0x00 */
    int _niobs;                   /* 0x04 */
    struct _FILE *_iobs;          /* 0x08 */
};

struct _reent {
    unsigned char pad_0[0x1D8];
    struct _glue __sglue;         /* 0x1D8 */
};

int func_00186130(struct _reent *ptr, int (*function)(struct _FILE *))
{
    struct _FILE *fp;
    int n, ret;
    struct _glue *g;

    ret = 0;
    for (g = &ptr->__sglue; g != 0; g = g->_next)
        for (fp = g->_iobs, n = g->_niobs; --n >= 0; fp++)
            if (fp->_flags != 0)
                ret |= (*function)(fp);
    return ret;
}
