/* func_00185748 -- 116 bytes.
 *
 * A function of the boot executable at 0x00185748; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates a block of n stream records with its header for a reentrancy
 * record, clears the streams and returns the block, or 0 when there is no
 * memory.
 *
 * Follows __sfmoreglue in newlib/libc/stdio/findfp.c of newlib, whose notice
 * is kept below. This is not an unchanged vendor file.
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

typedef struct {
  unsigned char pad_0[0x58];
} FILE;

struct _glue {
  struct _glue *_next;
  int _niobs;
  FILE *_iobs;
};

#define NULL ((void *) 0)

extern void *func_001848AC (void *dest, int value, unsigned int size);
extern void *func_0018C860 (struct _reent *, unsigned int);

struct _glue *
func_00185748 (struct _reent *d, int n)
{
  struct _glue *g;
  FILE *p;

  g = (struct _glue *) func_0018C860 (d, sizeof (*g) + n * sizeof (FILE));
  if (g == NULL)
    return NULL;
  p = (FILE *) (g + 1);
  g->_next = NULL;
  g->_niobs = n;
  g->_iobs = p;
  func_001848AC (p, 0, n * sizeof (FILE));
  return g;
}
