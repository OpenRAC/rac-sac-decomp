/* func_00185528 -- 180 bytes.
 *
 * A function of the boot executable at 0x00185528; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Closes a stream: writes out what it still buffers, calls its close function
 * and marks it free. Returns 0 for a null or unopened stream, otherwise the
 * result of the flush, or -1 when the close function fails.
 *
 * Follows newlib/libc/stdio/fclose.c of newlib, whose notice is kept below,
 * without the release of buffers. This is not an unchanged vendor file.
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
extern int func_001855E0 (FILE *);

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
#define __SWR  0x0008
#define EOF (-1)

int
func_00185528 (FILE *fp)
{
  int r;

  if (fp == NULL)
    return (0);			/* on NULL */

  CHECK_INIT (fp);

  if (fp->_flags == 0)		/* not open! */
    return (0);
  r = fp->_flags & __SWR ? func_001855E0 (fp) : 0;
  if (fp->_close != NULL && (*fp->_close) (fp->_cookie) < 0)
    r = EOF;
  fp->_flags = 0;		/* release this FILE for reuse */
  return (r);
}
