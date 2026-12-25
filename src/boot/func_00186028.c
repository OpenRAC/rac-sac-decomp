/* func_00186028 -- 260 bytes.
 *
 * A function of the boot executable at 0x00186028; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the position of a stream: the known or queried file offset, less what
 * is still unread in the buffers, or plus what is still unwritten. A stream
 * without a seek function sets the error number to 29 and gives -1.
 *
 * Follows newlib/libc/stdio/ftell.c of newlib, whose notice is kept below.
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
#define HASUB(fp) ((fp)->_ub._base != NULL)
#define __SRD  0x0004
#define __SWR  0x0008
#define __SOFF 0x1000
#define SEEK_CUR 1
#define ESPIPE 29

long
func_00186028 (FILE *fp)
{
  long pos;

  /* Ensure stdio is set up.  */

  CHECK_INIT (fp);

  if (fp->_seek == NULL)
    {
      fp->_data->_errno = ESPIPE;
      return -1L;
    }

  /* Find offset of underlying I/O object, then
     adjust for buffered bytes.  */

  func_001855E0 (fp);		/* may adjust seek offset on append stream */
  if (fp->_flags & __SOFF)
    pos = fp->_offset;
  else
    {
      pos = (*fp->_seek) (fp->_cookie, 0L, SEEK_CUR);
      if (pos == -1L)
	return pos;
    }
  if (fp->_flags & __SRD)
    {
      /*
       * Reading.  Any unread characters (including
       * those from ungetc) cause the position to be
       * smaller than that in the underlying object.
       */
      pos -= fp->_r;
      if (HASUB (fp))
	pos -= fp->_ur;
    }
  else if (fp->_flags & __SWR && fp->_p != NULL)
    {
      /*
       * Writing.  Any buffered characters cause the
       * position to be greater than that in the
       * underlying object.
       */
      pos += fp->_p - fp->_bf._base;
    }

  return pos;
}
