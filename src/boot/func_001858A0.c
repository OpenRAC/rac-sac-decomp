/* func_001858A0 -- 140 bytes.
 *
 * A function of the boot executable at 0x001858A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Prepares a reentrancy record for stream input and output: installs the
 * cleanup hook, marks the record initialised and sets up the three standard
 * streams.
 *
 * Follows newlib/libc/stdio/findfp.c of newlib, whose notice is kept below. This is
 * not an unchanged vendor file.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/__sinit.c.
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
    unsigned char pad_0[0x58];
};

struct _glue {
    struct _glue *_next;
    int _niobs;
    struct _FILE *_iobs;
};

struct _reent {
    unsigned char pad_0[0x38];
    int __sdidinit;                         /* 0x38 */
    void (*__cleanup)(struct _reent *);     /* 0x3C */
    unsigned char pad_40[0x198];
    struct _glue __sglue;                   /* 0x1D8 */
    struct _FILE __sf[3];                   /* 0x1E4 */
};

extern void func_00185A40(struct _reent *ptr);
extern void func_001856F0(struct _FILE *fp, int flags, int file, struct _reent *data);

void func_001858A0(struct _reent *s)
{
    s->__cleanup = func_00185A40;
    s->__sdidinit = 1;
    func_001856F0(&s->__sf[0], 4, 0, s);
    func_001856F0(&s->__sf[1], 9, 1, s);
    func_001856F0(&s->__sf[2], 10, 2, s);
    s->__sglue._next = 0;
    s->__sglue._niobs = 3;
    s->__sglue._iobs = &s->__sf[0];
}
