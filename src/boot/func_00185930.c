/* func_00185930 -- 220 bytes.
 *
 * A function of the boot executable at 0x00185930; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Opens a file as a stream: translates the mode string, takes a free stream
 * slot, opens the file and fills in the descriptor, the flags and the standard
 * read, write, seek and close functions. A stream opened for appending is moved
 * to its end. Returns null when a step fails.
 *
 * Follows newlib/libc/stdio/fopen.c of newlib, whose notice is kept below.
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

extern int func_0018F188 (struct _reent *, const char *, int *);
extern FILE *func_001857C0 (struct _reent *);
extern int func_0018F008 (struct _reent *, const char *, int, int);
extern int func_00186848 (void *, char *, int);
extern int func_001868B0 (void *, const char *, int);
extern long func_00186930 (void *, long, int);
extern int func_00186998 (void *);
extern int func_00185C18 (FILE *, long, int);

#define NULL ((void *) 0)
#define __SAPP 0x0100
#define SEEK_END 2

FILE *
func_00185930 (struct _reent *ptr, const char *file, const char *mode)
{
  FILE *fp;
  int f;
  int flags, oflags;

  if ((flags = func_0018F188 (ptr, mode, &oflags)) == 0)
    return NULL;
  if ((fp = func_001857C0 (ptr)) == NULL)
    return NULL;

  if ((f = func_0018F008 (fp->_data, file, oflags, 0666)) < 0)
    {
      fp->_flags = 0;		/* release */
      return NULL;
    }

  fp->_file = f;
  fp->_flags = flags;
  fp->_cookie = (void *) fp;
  fp->_read = func_00186848;
  fp->_write = func_001868B0;
  fp->_seek = func_00186930;
  fp->_close = func_00186998;

  if (fp->_flags & __SAPP)
    func_00185C18 (fp, 0, SEEK_END);

  return fp;
}
