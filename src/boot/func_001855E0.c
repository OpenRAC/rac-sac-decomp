/* func_001855E0 -- 268 bytes.
 *
 * A function of the boot executable at 0x001855E0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes the buffered output of a stream through its write function. A null
 * stream flushes every open stream. Marks the stream with the error flag and
 * returns -1 when a write fails, otherwise returns 0.
 *
 * Follows newlib/libc/stdio/fflush.c of newlib, whose notice is kept below. This is
 * not an unchanged vendor file.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/fflush.c.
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

struct _reent {
  int _errno;
  FILE *_stdin;
  FILE *_stdout;
  FILE *_stderr;
  int _inc;
  char _emergency[25];
  int _current_category;
  const char *_current_locale;
  int __sdidinit;
};

extern struct _reent *D_001CF8E4;
extern void func_001858A0 (struct _reent *);
extern int func_00186130 (struct _reent *, int (*) (FILE *));

#define _REENT D_001CF8E4
#define CHECK_INIT(fp) \
  do \
    { \
      if ((fp)->_data == 0) \
	(fp)->_data = _REENT; \
      if (!(fp)->_data->__sdidinit) \
	func_001858A0 ((fp)->_data); \
    } \
  while (0)

#define NULL ((void *) 0)
#define __SLBF 0x0001
#define __SNBF 0x0002
#define __SWR  0x0008
#define __SERR 0x0040
#define EOF (-1)

int
func_001855E0 (FILE *fp)
{
  unsigned char *p;
  int n, t;

  if (fp == NULL)
    return func_00186130 (_REENT, func_001855E0);

  CHECK_INIT (fp);

  t = fp->_flags;
  if ((t & __SWR) == 0 || (p = fp->_bf._base) == NULL)
    return 0;
  n = fp->_p - p;		/* write this much */

  /*
   * Set these immediately to avoid problems with longjmp
   * and to allow exchange buffering (via setvbuf) in user
   * write function.
   */
  fp->_p = p;
  fp->_w = t & (__SLBF | __SNBF) ? 0 : fp->_bf._size;

  while (n > 0)
    {
      t = (*fp->_write) (fp->_cookie, (char *) p, n);
      if (t <= 0)
	{
	  fp->_flags |= __SERR;
	  return EOF;
	}
      p += t;
      n -= t;
    }
  return 0;
}
