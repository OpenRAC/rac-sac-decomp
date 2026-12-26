/* func_0018F188 -- 168 bytes.
 *
 * A function of the boot executable at 0x0018F188; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * __sflags of newlib: turns the mode of fopen() into the flags of the stream, which it returns, and
 * the flags for open(). An unknown mode gives 0 and an error number.
 *
 * The tests for "b" and "t" come from newlib. This system defines neither O_BINARY nor O_TEXT, so
 * their bodies are empty and the compiler removes both tests. The retail code shows them only by the
 * registers of the flags: behind the switch the first argument still has its own.
 *
 * Follows newlib/libc/stdio/flags.c; newlib's notice is kept below. This is not an unchanged vendor
 * file.
 */

/*
 * Copyright (c) 1990 Regents of the University of California.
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
 * WARRANTIES OF MERCHANTIBILITY AND FITNESS FOR A PARTICULAR PURPOSE.
 */

struct _reent {
    int _errno;
};

#define EINVAL 22

#define O_RDONLY 0x0000
#define O_WRONLY 0x0001
#define O_RDWR 0x0002
#define O_APPEND 0x0008
#define O_CREAT 0x0200
#define O_TRUNC 0x0400

#define __SRD 0x0004
#define __SWR 0x0008
#define __SRW 0x0010
#define __SAPP 0x0100

int func_0018F188(struct _reent *ptr, char *mode, int *optr)
{
    int ret, m, o;

    switch (mode[0]) {
    case 'r':
        ret = __SRD;
        m = O_RDONLY;
        o = 0;
        break;
    case 'w':
        ret = __SWR;
        m = O_WRONLY;
        o = O_CREAT | O_TRUNC;
        break;
    case 'a':
        ret = __SWR | __SAPP;
        m = O_WRONLY;
        o = O_CREAT | O_APPEND;
        break;
    default:
        ptr->_errno = EINVAL;
        return 0;
    }
    if (mode[1] == '+' || mode[2] == '+') {
        ret = __SRW;
        m = O_RDWR;
    }
    if (mode[1] == 'b' || mode[2] == 'b') {
#ifdef O_BINARY
        m |= O_BINARY;
#endif
    } else if (mode[1] == 't' || mode[2] == 't') {
#ifdef O_TEXT
        m |= O_TEXT;
#endif
    }
    *optr = m | o;
    return ret;
}
