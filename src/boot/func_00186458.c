/* func_00186458 -- 40 bytes.
 *
 * A function of the boot executable at 0x00186458; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes a string and a line end to the standard output stream.
 *
 * Follows newlib/libc/stdio/puts.c of newlib, whose notice is kept below.
 * This is not an unchanged vendor file.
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

extern struct _reent *D_001CF8E4;
extern int func_001863D0 (struct _reent *, const char *);

int
func_00186458 (const char *s)
{
  return func_001863D0 (D_001CF8E4, s);
}
