/* func_00187690 -- 156 bytes.
 *
 * A function of the boot executable at 0x00187690; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores a function pointer in the next free slot of the exit list of the
 * current reentrancy record. When the block of 32 slots is full it allocates a
 * new one and links it in front of the list. Returns 0, or -1 when the
 * allocation fails.
 *
 * Follows newlib/libc/stdlib/atexit.c of newlib, whose notice is kept below. This is
 * not an unchanged vendor file.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/atexit.c.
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

struct _atexit {
    struct _atexit *_next;        /* 0x00 */
    int _ind;                     /* 0x04 */
    void (*_fns[32])(void);       /* 0x08 */
};

struct _reent {
    unsigned char pad_0[0x148];
    struct _atexit *_atexit;      /* 0x148 */
    struct _atexit _atexit0;      /* 0x14C */
};

/* The current reentrancy record. The retail code reads the pointer again after the store to
 * the new block; it is declared as the member of an object for that reason. */
extern struct { struct _reent *value; } D_001CF8E4;
extern void *func_001877D8(unsigned int n);

int func_00187690(void (*fn)(void))
{
    struct _atexit *p;

    if ((p = D_001CF8E4.value->_atexit) == 0)
        D_001CF8E4.value->_atexit = p = &D_001CF8E4.value->_atexit0;
    if (p->_ind >= 32) {
        if ((p = func_001877D8(sizeof *p)) == 0)
            return -1;
        p->_ind = 0;
        p->_next = D_001CF8E4.value->_atexit;
        D_001CF8E4.value->_atexit = p;
    }
    p->_fns[p->_ind++] = fn;
    return 0;
}
