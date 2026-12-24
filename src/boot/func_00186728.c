/* func_00186728 -- 136 bytes.
 *
 * A function of the boot executable at 0x00186728; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Formats its arguments into a string: sets up a stream in memory, hands it
 * to the formatter with the saved argument registers and terminates the string.
 * The short routine behind it is the read function of a string stream, which
 * always reports the end of the input.
 *
 * The first routine follows newlib/libc/stdio/sprintf.c; newlib's notice is
 * kept below. This is not an unchanged vendor file.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sprintf.c.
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

#define va_start(ap, last) (ap = ((char *)__builtin_next_arg(last) - 0x30))

struct _reent;
struct _FILE {
    unsigned char *_p;                          /* 0x00 */
    int _r;                                     /* 0x04 */
    int _w;                                     /* 0x08 */
    short _flags;                               /* 0x0C */
    short _file;                                /* 0x0E */
    struct { unsigned char *_base; int _size; } _bf;  /* 0x10 */
    unsigned char _pad[0x3C];                   /* 0x18 */
    struct _reent *_data;                       /* 0x54 */
};

extern struct _reent *D_001CF8E4;
extern int func_0018A2F0(struct _FILE *fp, const char *fmt, void *ap);

int func_00186728(char *str, const char *fmt, ...) {
    struct _FILE f;
    char *ap;
    int ret;

    f._flags = 0x208;                          /* __SWR | __SSTR */
    f._bf._base = f._p = (unsigned char *)str;
    f._bf._size = f._w = 0x7FFFFFFF;           /* INT_MAX */
    f._data = D_001CF8E4;
    va_start(ap, fmt);
    ret = func_0018A2F0(&f, fmt, ap);
    *f._p = 0;
    return ret;
}

int func_001867A8(void *cookie, char *buf, int n)
{
    return 0;
}
