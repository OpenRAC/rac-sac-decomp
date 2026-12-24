/* func_00186368 -- 100 bytes.
 *
 * A function of the boot executable at 0x00186368; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Formats its arguments to the standard output stream and returns the number
 * of characters. Points the stream at the current library state first. It
 * follows newlib libc/stdio/printf.c, whose notice is below.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/printf.c.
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

struct _reent;
struct _FILE {
    unsigned char pad_0[0x54];
    struct _reent *_data;         /* 0x54 */
};

struct _reent {
    unsigned char pad_0[8];
    struct _FILE *_stdout;        /* 0x08 */
};

extern struct _reent *D_001CF8E4[];
extern int func_0018A2F0(struct _FILE *fp, const char *fmt, void *ap);

int func_00186368(const char *fmt, ...)
{
    char *ap = (char *)__builtin_next_arg(fmt) - 0x38;

    D_001CF8E4[0]->_stdout->_data = D_001CF8E4[0];
    return func_0018A2F0(D_001CF8E4[0]->_stdout, fmt, ap);
}
