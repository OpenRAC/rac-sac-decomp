/* func_001866B0 -- 120 bytes.
 *
 * A function of the boot executable at 0x001866B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Prints formatted text into a string for a given reentrancy record. Sets up a
 * string stream with the largest possible size, passes it to the formatter with
 * the saved argument registers and terminates the string.
 *
 * Follows newlib/libc/stdio/sprintf.c of newlib, whose notice is kept below.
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

struct __sbuf {
  unsigned char *_base;
  int _size;
};

typedef struct __sFILE {
  unsigned char *_p;
  int _r;
  int _w;
  short _flags;
  short _file;
  struct __sbuf _bf;
  int _lbfsize;
  void *_cookie;
  int (*_read) (void *, char *, int);
  int (*_write) (void *, const char *, int);
  long (*_seek) (void *, long, int);
  int (*_close) (void *);
  struct __sbuf _ub;
  unsigned char *_up;
  int _ur;
  unsigned char _ubuf[3];
  unsigned char _nbuf[1];
  struct __sbuf _lb;
  int _blksize;
  int _offset;
  struct _reent *_data;
} FILE;

#define va_start(ap, last) (ap = ((char *) __builtin_next_arg (last) - 0x28))

#define __SWR  0x0008
#define __SSTR 0x0200
#define INT_MAX 0x7FFFFFFF

extern int func_0018A2F0 (FILE *, const char *, void *);

int
func_001866B0 (struct _reent *ptr, char *str, const char *fmt, ...)
{
  int ret;
  char *ap;
  FILE f;

  f._flags = __SWR | __SSTR;
  f._bf._base = f._p = (unsigned char *) str;
  f._bf._size = f._w = INT_MAX;
  f._data = ptr;
  va_start (ap, fmt);
  ret = func_0018A2F0 (&f, fmt, ap);
  *f._p = 0;
  return ret;
}
