/* func_001861C8 -- 136 bytes.
 *
 * A function of the boot executable at 0x001861C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes a number of objects of one size to a stream as a single block and
 * returns how many were written completely.
 *
 * Follows newlib/libc/stdio/fwrite.c of newlib, whose notice is kept below.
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

struct __siov {
  const void *iov_base;
  unsigned int iov_len;
};

struct __suio {
  struct __siov *uio_iov;
  int uio_iovcnt;
  unsigned int uio_resid;
};

extern int func_0018F230 (FILE *, struct __suio *);

/*
 * Write `count' objects (each size `size') from memory to the given file.
 * Return the number of whole objects written.
 */

unsigned int
func_001861C8 (const void *buf, unsigned int size, unsigned int count, FILE *fp)
{
  unsigned int n;
  struct __suio uio;
  struct __siov iov;

  iov.iov_base = buf;
  uio.uio_resid = iov.iov_len = n = count * size;
  uio.uio_iov = &iov;
  uio.uio_iovcnt = 1;

  /*
   * The usual case is success (__sfvwrite returns 0);
   * skip the divide if this happens, since divides are
   * generally slow and since this occurs whenever size==0.
   */

  if (func_0018F230 (fp, &uio) == 0)
    return count;
  return (n - uio.uio_resid) / size;
}
