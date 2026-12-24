/* func_00185B00 -- 276 bytes.
 *
 * A function of the boot executable at 0x00185B00; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads count elements of the given size from a stream: copies what is
 * buffered and refills the buffer until the request is met. Returns the
 * number of whole elements read.
 *
 * Follows newlib/libc/stdio/fread.c of newlib, whose notice is kept below. This is
 * not an unchanged vendor file.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/fread.c.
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

typedef unsigned int size_t;

typedef struct __sFILE {
  unsigned char *_p;
  int _r;
} FILE;

extern void func_00185AD0(void *, const void *, size_t);
extern int func_001864A0(FILE *);

size_t
func_00185B00 (void *buf, size_t size, size_t count, FILE *fp)
{
  size_t resid;
  char *p;
  int r;
  size_t total;

  if ((resid = count * size) == 0)
    return 0;
  if (fp->_r < 0)
    fp->_r = 0;
  total = resid;
  p = buf;
  while (resid > (r = fp->_r))
    {
      (void) func_00185AD0 ((void *) p, (void *) fp->_p, (size_t) r);
      fp->_p += r;
      /* fp->_r = 0 ... done in func_001864A0 */
      p += r;
      resid -= r;
      if (func_001864A0 (fp))
	{
	  /* no more input: return partial result */
	  return (total - resid) / size;
	}
    }
  (void) func_00185AD0 ((void *) p, (void *) fp->_p, resid);
  fp->_r -= resid;
  fp->_p += resid;
  return count;
}
